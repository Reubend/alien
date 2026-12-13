// [Alien pure view (go) | 193 fns, 0 structs | 0 effectful]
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

// Reject invalid uniqueness prefixes like !i64 (only vec/map/typed-vecs allowed)
func xanValidBangTypeP(sym any) any {
	s := stringDowncase(alStr(sym))
	if ((alLen(s) > 0) && (alAt(s, 0) == 33)) {
		return alAnd((alLen(s) > 1), func() any { return xanBangBaseP(alSub(s, 1, alLen(s))) })
	} else {
		return true
	}
}

// Return true if a resolved type expression carries a top-level '!' uniqueness sigil.
func xanTypeIsUniqueP(ty any) any {
	return alOr(
		alAnd(symbolp(ty), func() any { return xanSymBangP(ty) }),
		func() any {
			return alAnd(
				pairp(ty),
				func() any {
					return alAnd(symbolp(alHead(ty)), func() any { return xanSymBangP(alHead(ty)) })
				},
			)
		},
	)
}

// Construct (? inner) while collapsing nested (? (? T)) into (? T).
func xanCollapseOptType(inner any) any {
	if (pairp(inner) &&
		alTruthy(xanProperListP(inner)) &&
		(xanProperListLen(inner) == 2) &&
		symbolp(alHead(inner)) &&
		alEqual(stringDowncase(alStr(alHead(inner))), "?")) {
		return inner
	} else {
		return []any{alSym("?"), inner}
	}
}

// Canonicalize built-in primitive type synonym symbols (fixnum -> i64, integer -> int, number -> num, string -> str,
// etc.) for structural deduplication. Wave-T11 keeps `int` apart from `i64`: `int` is the exact unbounded integer.
func xanCanonPrimSym(s any) any {
	low := stringDowncase(alStr(s))
	if alEqual(low, "fixnum") {
		return alSym("i64")
	} else if alEqual(low, "integer") {
		return alSym("int")
	} else if alEqual(low, "number") {
		return alSym("num")
	} else if alEqual(low, "float") {
		return alSym("f64")
	} else if alEqual(low, "boolean") {
		return alSym("bool")
	} else if alEqual(low, "string") {
		return alSym("str")
	} else if alEqual(low, "symbol") {
		return alSym("sym")
	} else if alEqual(low, "vector") {
		return alSym("vec")
	} else if alEqual(low, "function") {
		return alSym("fn")
	} else if alEqual(low, "val") {
		return alSym("any")
	} else {
		return s
	}
}

// Recursively canonicalize primitive type synonyms across a list of type expressions.
func xanCanonPrimTypeList(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xanCanonPrimTypeList(alTail(xs), alCons(xanCanonPrimTypeExpr(alHead(xs)), acc))
	}
}

// Recursively canonicalize built-in primitive type synonyms inside a type expression for union member deduplication.
func xanCanonPrimTypeExpr(ty any) any {
	if ((ty == nil) || alEq(ty, true)) {
		return ty
	} else if symbolp(ty) {
		return xanCanonPrimSym(ty)
	} else if (pairp(ty) && alTruthy(xanProperListP(ty)) && symbolp(alHead(ty))) {
		hd := alHead(ty)
		hs := stringDowncase(alStr(hd))
		n := xanProperListLen(ty)
		if alEq(hd, alSym("quote")) {
			return ty
		} else if (alEq(hd, alSym("__xan_nom")) || alEqual(hs, "struct")) {
			return ty
		} else if (alEqual(hs, "fn") && ((n == 3) || (n == 4)) && alTruthy(xanProperListP(alHead(alTail(ty))))) {
			ps := xanCanonPrimTypeList(alHead(alTail(ty)), nil)
			rt := xanCanonPrimTypeExpr(nth(2, ty))
			if (n == 4) {
				return []any{alSym("fn"), ps, rt, nth(3, ty)}
			} else {
				return []any{alSym("fn"), ps, rt}
			}
		} else {
			return alCons(xanCanonPrimSym(hd), xanCanonPrimTypeList(alTail(ty), nil))
		}
	} else {
		return ty
	}
}

// Return true if a type expression equals an element already present in a list.
func xanTypeMemberP(ty any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(ty, alHead(xs)) {
		return true
	} else {
		return xanTypeMemberP(ty, alTail(xs))
	}
}

// Flatten nested (or ...), extract nil and (? T) nullability, reject !unique members, and deduplicate union members.
func xanFlattenOrTypes(xs any, hasNil any, acc any) any {
	if (xs == nil) {
		return alCons(true, alCons(hasNil, reverse(acc)))
	} else {
		m := alHead(xs)
		if (m == nil) {
			return xanFlattenOrTypes(alTail(xs), true, acc)
		} else if alTruthy(xanTypeIsUniqueP(m)) {
			return alCons(nil, alCat("Unique '!' type is not allowed inside (or ...) union: ", alStr(m)))
		} else if (pairp(m) &&
			alTruthy(xanProperListP(m)) &&
			symbolp(alHead(m)) &&
			alEqual(stringDowncase(alStr(alHead(m))), "or")) {
			return xanFlattenOrTypes(append(alTail(m), alTail(xs)), hasNil, acc)
		} else if (pairp(m) &&
			alTruthy(xanProperListP(m)) &&
			(xanProperListLen(m) == 2) &&
			symbolp(alHead(m)) &&
			alEqual(stringDowncase(alStr(alHead(m))), "?")) {
			return xanFlattenOrTypes(alCons(alHead(alTail(m)), alTail(xs)), true, acc)
		} else {
			cm := xanCanonPrimTypeExpr(m)
			if alTruthy(xanTypeMemberP(cm, acc)) {
				return xanFlattenOrTypes(alTail(xs), hasNil, acc)
			} else {
				return xanFlattenOrTypes(alTail(xs), hasNil, alCons(cm, acc))
			}
		}
	}
}

// Normalize a union's member type list: flatten nested (or ...), dedupe members, collapse (or T nil) -> (? T) and (or T T) -> T.
func xanNormalizeOrType(args any) any {
	return xanLetOk(
		(fr(xanFlattenOrTypes(args, nil, nil)))(),
		func() any {
			hasNil := alHead(fr)
			ms := alTail(fr)
			if (ms == nil) {
				return alCons(nil, "Union type (or ...) must contain at least one non-nil type")
			} else if (alTail(ms) == nil) {
				if alTruthy(hasNil) {
					return alCons(true, xanCollapseOptType(alHead(ms)))
				} else {
					return alCons(true, alHead(ms))
				}
			} else {
				u := alCons(alSym("or"), ms)
				if alTruthy(hasNil) {
					return alCons(true, xanCollapseOptType(u))
				} else {
					return alCons(true, u)
				}
			}
		}(),
	)
}

// Validate (or ...) syntactic arguments: each is either nil or a non-unique type expression, with at least one non-nil member.
func xanOrTypeArgsP(xs any, tmap any, tparams any, epSet any, allowNom any, seenNonnull any) any {
	if (xs == nil) {
		return seenNonnull
	} else if pairp(xs) {
		a := alHead(xs)
		if (a == nil) {
			return xanOrTypeArgsP(alTail(xs), tmap, tparams, epSet, allowNom, seenNonnull)
		} else if alTruthy(xanTypeExprPIn(a, tmap, tparams, epSet, true, allowNom, nil)) {
			return xanOrTypeArgsP(alTail(xs), tmap, tparams, epSet, allowNom, true)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Return true if any element in a list of type expressions mentions future or (future T) directly or via struct/data fields.
func xanTypeListMentionsFutureP(xs any, smap any, dmap any, visited any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(xanTypeMentionsFutureP(alHead(xs), smap, dmap, visited)) {
		return true
	} else {
		return xanTypeListMentionsFutureP(alTail(xs), smap, dmap, visited)
	}
}

// Return true if any (field-name . field-type) spec mentions future or (future T) directly or transitively.
func xanFieldsMentionFutureP(fspecs any, smap any, dmap any, visited any) any {
	if (fspecs == nil) {
		return nil
	} else if alTruthy(xanTypeMentionsFutureP(alTail(alHead(fspecs)), smap, dmap, visited)) {
		return true
	} else {
		return xanFieldsMentionFutureP(alTail(fspecs), smap, dmap, visited)
	}
}

// Return true if any ADT variant field spec mentions future or (future T) directly or transitively.
func xanVariantsMentionFutureP(vs any, smap any, dmap any, visited any) any {
	if (vs == nil) {
		return nil
	} else if alTruthy(xanFieldsMentionFutureP(alTail(alHead(vs)), smap, dmap, visited)) {
		return true
	} else {
		return xanVariantsMentionFutureP(alTail(vs), smap, dmap, visited)
	}
}

// Return true if a resolved type expression mentions future or (future T) directly or through referenced struct/data fields.
func xanTypeMentionsFutureP(ty any, smap any, dmap any, visited any) any {
	if symbolp(ty) {
		if alEqual(stringDowncase(alStr(ty)), "future") {
			return true
		} else if ((!(smap == nil)) && alHas(smap, ty) && (!(alHas(visited, ty)))) {
			return xanFieldsMentionFutureP(alAt(alGet(smap, ty), 1), smap, dmap, alPut(visited, ty, true))
		} else if ((!(dmap == nil)) && alHas(dmap, ty) && (!(alHas(visited, ty)))) {
			return xanVariantsMentionFutureP(alAt(alGet(dmap, ty), 1), smap, dmap, alPut(visited, ty, true))
		} else {
			return nil
		}
	} else if (pairp(ty) && alTruthy(xanProperListP(ty)) && symbolp(alHead(ty))) {
		hd := alHead(ty)
		s := stringDowncase(alStr(hd))
		if alEqual(s, "future") {
			return true
		} else if (alEq(hd, alSym("__xan_ref")) && (xanProperListLen(ty) >= 4)) {
			return xanTypeMentionsFutureP(alHead(alTail(ty)), smap, dmap, visited)
		} else if ((alEq(hd, alSym("__xan_nom")) || alEqual(s, "struct")) &&
			(xanProperListLen(ty) == 2) &&
			symbolp(alHead(alTail(ty)))) {
			return xanTypeMentionsFutureP(alHead(alTail(ty)), smap, dmap, visited)
		} else if (alEqual(s, "fn") &&
			((xanProperListLen(ty) == 3) || (xanProperListLen(ty) == 4)) &&
			alTruthy(xanProperListP(alHead(alTail(ty))))) {
			return alOr(
				xanTypeListMentionsFutureP(alHead(alTail(ty)), smap, dmap, visited),
				func() any {
					return xanTypeMentionsFutureP(nth(2, ty), smap, dmap, visited)
				},
			)
		} else if ((!(smap == nil)) && alHas(smap, hd)) {
			return alOr(
				xanTypeListMentionsFutureP(alTail(ty), smap, dmap, visited),
				func() any {
					return alAnd(
						(!(alHas(visited, hd))),
						func() any {
							return xanFieldsMentionFutureP(alAt(alGet(smap, hd), 1), smap, dmap, alPut(visited, hd, true))
						},
					)
				},
			)
		} else if ((!(dmap == nil)) && alHas(dmap, hd)) {
			return alOr(
				xanTypeListMentionsFutureP(alTail(ty), smap, dmap, visited),
				func() any {
					return alAnd(
						(!(alHas(visited, hd))),
						func() any {
							return xanVariantsMentionFutureP(alAt(alGet(dmap, hd), 1), smap, dmap, alPut(visited, hd, true))
						},
					)
				},
			)
		} else {
			return xanTypeListMentionsFutureP(alTail(ty), smap, dmap, visited)
		}
	} else {
		return nil
	}
}

// Validate that every type argument in a parameterized type list is a well-formed type expression.
func xanTypeExprListP(xs any, tmap any, tparams any, epSet any, intarg any, allowNom any, allowVal any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		return alAnd(
			xanTypeExprPIn(alHead(xs), tmap, tparams, epSet, intarg, allowNom, allowVal),
			func() any {
				return xanTypeExprListP(alTail(xs), tmap, tparams, epSet, intarg, allowNom, allowVal)
			},
		)
	} else {
		return nil
	}
}

// Check syntactic well-formedness and arity of a type expression, enforcing top-level-only '!', effect scope, and return-only (values ...).
func xanTypeExprPIn(expr any, tmap any, tparams any, epSet any, intarg any, allowNom any, allowVal any) any {
	if symbolp(expr) {
		if ((expr == nil) || alEq(expr, true)) {
			return nil
		} else if alTruthy(xanSymBangP(expr)) {
			return alAnd((intarg == nil), func() any { return xanValidBangTypeP(expr) })
		} else {
			return alOr(
				((!(tparams == nil)) && alHas(tparams, expr)),
				func() any {
					return alOr(
						xanKnownPrimTypeP(expr),
						func() any {
							return ((!(tmap == nil)) && alHas(tmap, expr) && (xanTmapArity(tmap, expr) == 0))
						},
					)
				},
			)
		}
	} else if (pairp(expr) &&
		alTruthy(xanProperListP(expr)) &&
		symbolp(alHead(expr)) &&
		(!(alHead(expr) == nil)) &&
		(!(alEq(alHead(expr), true)))) {
		hd := alHead(expr)
		args := alTail(expr)
		s := stringDowncase(alStr(hd))
		bs := xanUnbangTypeStr(hd)
		n := xanProperListLen(args)
		if (alEq(hd, alSym("quote")) && (n == 1)) {
			return alAnd((intarg == nil), func() any { return xanT12SymlitP(expr) })
		} else if alEq(hd, alSym("__xan_ref")) {
			return alAnd(
				allowNom,
				func() any {
					return alAnd(
						(n >= 3),
						func() any {
							return xanTypeExprPIn(alHead(args), tmap, tparams, epSet, intarg, allowNom, nil)
						},
					)
				},
			)
		} else if (alTruthy(allowNom) && alEq(hd, alSym("__xan_nom"))) {
			return alAnd(
				(n == 1),
				func() any {
					return alAnd(
						xanNameSymP(alHead(args)),
						func() any {
							return ((!(tmap == nil)) && alHas(tmap, alHead(args)) && (xanTmapArity(tmap, alHead(args)) == 0))
						},
					)
				},
			)
		} else if alTruthy(xanSymBangP(hd)) {
			if (!(intarg == nil)) {
				return nil
			} else if alEqual(s, "!vec") {
				return alAnd(
					alOr(
						(n == 1),
						func() any {
							return alAnd((n == 2), func() any { return xanT12TylenSlotP(alHead(alTail(args)), tparams) })
						},
					),
					func() any {
						return xanTypeExprPIn(alHead(args), tmap, tparams, epSet, true, allowNom, nil)
					},
				)
			} else if alEqual(s, "!map") {
				return alAnd(
					(n == 2),
					func() any {
						return xanTypeExprListP(args, tmap, tparams, epSet, true, allowNom, nil)
					},
				)
			} else if alTruthy(xanPackedVecBaseP(bs)) {
				return alAnd((n == 1), func() any { return xanT12TylenSlotP(alHead(args), tparams) })
			} else {
				return nil
			}
		} else if alTruthy(xanPackedVecBaseP(s)) {
			return alAnd((n == 1), func() any { return xanT12TylenSlotP(alHead(args), tparams) })
		} else if alEqual(s, "vec") {
			return alAnd(
				alOr(
					(n == 1),
					func() any {
						return alAnd((n == 2), func() any { return xanT12TylenSlotP(alHead(alTail(args)), tparams) })
					},
				),
				func() any {
					return xanTypeExprPIn(alHead(args), tmap, tparams, epSet, true, allowNom, nil)
				},
			)
		} else if (alEqual(s, "list") ||
			alEqual(s, "pvec") ||
			alEqual(s, "?") ||
			alEqual(s, "future") ||
			alEqual(s, "pid")) {
			return alAnd(
				(n == 1),
				func() any {
					return xanTypeExprPIn(alHead(args), tmap, tparams, epSet, true, allowNom, nil)
				},
			)
		} else if alEqual(s, "or") {
			return alAnd(
				(n >= 2),
				func() any {
					return alAnd(
						xanT12OrSymlitsOkP(args, (intarg == nil)),
						func() any {
							return xanOrTypeArgsP(
								xanT12DropQuoted(args, nil),
								tmap,
								tparams,
								epSet,
								allowNom,
								xanT12AnyQuotedP(args),
							)
						},
					)
				},
			)
		} else if (alEqual(s, "map") || alEqual(s, "pair")) {
			return alAnd(
				(n == 2),
				func() any {
					return xanTypeExprListP(args, tmap, tparams, epSet, true, allowNom, nil)
				},
			)
		} else if alEqual(s, "tuple") {
			return alAnd(
				(n >= 1),
				func() any {
					return xanTypeExprListP(args, tmap, tparams, epSet, true, allowNom, nil)
				},
			)
		} else if alEqual(s, "values") {
			return alAnd(
				allowVal,
				func() any {
					return alAnd(
						(n >= 1),
						func() any {
							return xanTypeExprListP(args, tmap, tparams, epSet, true, allowNom, nil)
						},
					)
				},
			)
		} else if alEqual(s, "struct") {
			return alAnd(
				(n == 1),
				func() any {
					return alAnd(
						xanNameSymP(alHead(args)),
						func() any {
							return ((!alTruthy(xanSymBangP(alHead(args)))) &&
								(!(tmap == nil)) &&
								alHas(tmap, alHead(args)) &&
								(xanTmapArity(tmap, alHead(args)) == 0))
						},
					)
				},
			)
		} else if alEqual(s, "fn") {
			return alAnd(
				((n == 2) || (n == 3)),
				func() any {
					return alAnd(
						xanProperListP(alHead(args)),
						func() any {
							return alAnd(
								xanTypeExprListP(alHead(args), tmap, tparams, epSet, true, allowNom, nil),
								func() any {
									return alAnd(
										xanTypeExprPIn(alHead(alTail(args)), tmap, tparams, epSet, true, allowNom, true),
										func() any {
											return alOr((n == 2), func() any { return xanValidFnEffP(nth(2, args), epSet) })
										},
									)
								},
							)
						},
					)
				},
			)
		} else if ((!(tmap == nil)) && alHas(tmap, hd) && (xanTmapArity(tmap, hd) > 0)) {
			return alAnd(
				(n == xanTmapArity(tmap, hd)),
				func() any {
					return xanTypeArgsP(
						args,
						xanTmapEpflags(tmap, hd),
						tmap,
						tparams,
						epSet,
						allowNom,
						alAnd((intarg == nil), func() any { return xanTmapDataP(tmap, hd) }),
					)
				},
			)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Validate the arguments of a declared parameterized type, checking effect binder positions as effects
// (an in-scope !e, a concrete capability, a capability list, or nil for pure), admitting closed singleton symbol
// unions directly as top-level `data` type arguments when `allow-data-arg` is true, and all others as nested types.
func xanTypeArgsP(args any, flags any, tmap any, tparams any, epSet any, allowNom any, allowDataArg any) any {
	if (args == nil) {
		return true
	} else if (!pairp(args)) {
		return nil
	} else if (pairp(flags) && alTruthy(alHead(flags))) {
		return alAnd(
			xanValidFnEffP(alHead(args), epSet),
			func() any {
				return xanTypeArgsP(alTail(args), alTail(flags), tmap, tparams, epSet, allowNom, allowDataArg)
			},
		)
	} else {
		return alAnd(
			alOr(
				alAnd(allowDataArg, func() any { return xanT12ClosedSymsetTypeP(alHead(args)) }),
				func() any {
					return xanTypeExprPIn(alHead(args), tmap, tparams, epSet, true, allowNom, nil)
				},
			),
			func() any {
				return xanTypeArgsP(
					alTail(args),
					func() any { if pairp(flags) { return alTail(flags) }; return nil }(),
					tmap,
					tparams,
					epSet,
					allowNom,
					allowDataArg,
				)
			},
		)
	}
}

// Check whether a raw top-level syntactic type expression is well-formed (forbidding internal __xan_nom wrappers).
func xanTypeExprP(expr any, tmap any, tparams any, epSet any, allowVal any) any {
	return xanTypeExprPIn(expr, tmap, tparams, epSet, nil, nil, allowVal)
}

// Check whether an alias-expanded type expression is well-formed, permitting internal __xan_nom nominal wrappers.
func xanTypeExprExpandedP(expr any, tmap any, tparams any, epSet any, allowVal any) any {
	return xanTypeExprPIn(expr, tmap, tparams, epSet, nil, true, allowVal)
}

// Canonicalize type expression into internal kind representation:
// 'int | 'float | 'bool | 'null | 'str | 'sym | 'slice | 'pid | (cons 'pid msg-k) | 'i64vec | 'i32vec | 'u8vec | 'f32vec | 'f64vec
// | 'vec | (cons 'vec ek) | 'pvec | (cons 'pvec ek) | 'map | (cons 'map (cons kk vk))
// | 'pair | (cons 'pair (cons ak bk)) | 'fn | (cons 'fn (cons aks rk))
// | (cons 'fn-eff (cons eff-list (cons aks rk))) | (cons 'opt inner) | (cons 'union member-ks)
// | (cons 'tuple elem-ks) | (cons 'values slot-ks)
// | 'list | (cons 'list elem-k) | (cons 'struct (cons sname args))
// | (cons 'data (cons dname args)) | (cons 'tparam sym) | 'any
// Canonicalize a list of type argument expressions into internal semantic kinds with intarg context.
func xanTypeKindListIn(xs any, smap any, dmap any, tpBind any, intarg any, acc any) any {
	if (xs == nil) {
		return alCons(true, reverse(acc))
	} else {
		k := xanTypeKindIn(alHead(xs), smap, dmap, tpBind, intarg)
		if (k == nil) {
			return alCons(nil, nil)
		} else {
			return xanTypeKindListIn(alTail(xs), smap, dmap, tpBind, intarg, alCons(k, acc))
		}
	}
}

// Flatten and deduplicate union member kinds, pulling nullability into has-nil so (? T) and (or T nil) share one canonical form.
func xanFlattenUnionKinds(ks any, hasNil any, acc any) any {
	if (ks == nil) {
		return alCons(hasNil, reverse(acc))
	} else {
		k := alHead(ks)
		if alEq(k, alSym("null")) {
			return xanFlattenUnionKinds(alTail(ks), true, acc)
		} else if (pairp(k) && alEq(alHead(k), alSym("opt"))) {
			return xanFlattenUnionKinds(alCons(alTail(k), alTail(ks)), true, acc)
		} else if (pairp(k) && alEq(alHead(k), alSym("union"))) {
			return xanFlattenUnionKinds(append(alTail(k), alTail(ks)), hasNil, acc)
		} else if alTruthy(xanTypeMemberP(k, acc)) {
			return xanFlattenUnionKinds(alTail(ks), hasNil, acc)
		} else {
			return xanFlattenUnionKinds(alTail(ks), hasNil, alCons(k, acc))
		}
	}
}

// Build a canonical union, optional, or collapsed singleton semantic kind from a non-empty list of member kinds.
func xanMakeUnionKind(ks any) any {
	fr := xanFlattenUnionKinds(ks, nil, nil)
	hasNil := alHead(fr)
	ms := xanT12MergeSymsets(alTail(fr))
	if (ms == nil) {
		if alTruthy(hasNil) {
			return alSym("null")
		} else {
			return nil
		}
	} else if (alTail(ms) == nil) {
		if alTruthy(hasNil) {
			return alCons(alSym("opt"), alHead(ms))
		} else {
			return alHead(ms)
		}
	} else {
		u := alCons(alSym("union"), ms)
		if alTruthy(hasNil) {
			return alCons(alSym("opt"), u)
		} else {
			return u
		}
	}
}

// Canonicalize raw (or ...) member expressions (permitting nil members) into internal kinds for union formation.
func xanOrMemberKindsIn(xs any, smap any, dmap any, tpBind any, acc any) any {
	if (xs == nil) {
		return alCons(true, reverse(acc))
	} else {
		x := alHead(xs)
		if (x == nil) {
			return xanOrMemberKindsIn(alTail(xs), smap, dmap, tpBind, alCons(alSym("null"), acc))
		} else if alTruthy(xanT12SymlitP(x)) {
			return xanOrMemberKindsIn(
				alTail(xs),
				smap,
				dmap,
				tpBind,
				alCons(alCons(alSym("symset"), []any{xanT12SymlitName(x)}), acc),
			)
		} else {
			k := xanTypeKindIn(x, smap, dmap, tpBind, true)
			if (k == nil) {
				return alCons(nil, nil)
			} else {
				return xanOrMemberKindsIn(alTail(xs), smap, dmap, tpBind, alCons(k, acc))
			}
		}
	}
}

// Canonicalize a bare type NAME: a bound type parameter, a '!'-unique container, a builtin scalar or container,
// or a 0-arity declared struct or data type. A user declaration of `num`/`number` shadows the numeric builtin.
// local
func xanTypeKindName(expr any, smap any, dmap any) any {
	s := stringDowncase(alStr(expr))
	if ((alEqual(s, "num") || alEqual(s, "number")) &&
		(!(smap == nil)) &&
		alHas(smap, expr) &&
		(xanProperListLen(alAt(alGet(smap, expr), 0)) == 0)) {
		return alCons(alSym("struct"), alCons(expr, nil))
	} else if ((alEqual(s, "num") || alEqual(s, "number")) &&
		(!(dmap == nil)) &&
		alHas(dmap, expr) &&
		(xanProperListLen(alAt(alGet(dmap, expr), 0)) == 0)) {
		return alCons(alSym("data"), alCons(expr, nil))
	} else if (alEqual(s, "i64") || alEqual(s, "fixnum")) {
		return alSym("int")
	} else if (alEqual(s, "int") || alEqual(s, "integer")) {
		return alSym("exint")
	} else if (alEqual(s, "num") || alEqual(s, "number")) {
		return alSym("num")
	} else if (alEqual(s, "f64") || alEqual(s, "float")) {
		return alSym("float")
	} else if (alEqual(s, "bool") || alEqual(s, "boolean")) {
		return alSym("bool")
	} else if (alEqual(s, "str") || alEqual(s, "string")) {
		return alSym("str")
	} else if (alEqual(s, "sym") || alEqual(s, "symbol")) {
		return alSym("sym")
	} else if alEqual(s, "slice") {
		return alSym("slice")
	} else if alEqual(s, "strbuf") {
		return alSym("strbuf")
	} else if alEqual(s, "ext-bytes") {
		return alSym("ext-bytes")
	} else if alEqual(s, "mut-bytes") {
		return alSym("mut-bytes")
	} else if alEqual(s, "pid") {
		return alSym("pid")
	} else if alEqual(s, "i64-vec") {
		return alSym("i64vec")
	} else if alEqual(s, "i32-vec") {
		return alSym("i32vec")
	} else if alEqual(s, "u8-vec") {
		return alSym("u8vec")
	} else if alEqual(s, "f32-vec") {
		return alSym("f32vec")
	} else if alEqual(s, "f64-vec") {
		return alSym("f64vec")
	} else if (alEqual(s, "vec") || alEqual(s, "vector")) {
		return alSym("vec")
	} else if alEqual(s, "pvec") {
		return alSym("pvec")
	} else if alEqual(s, "map") {
		return alSym("map")
	} else if alEqual(s, "list") {
		return alSym("list")
	} else if alEqual(s, "pair") {
		return alSym("pair")
	} else if (alEqual(s, "fn") || alEqual(s, "function")) {
		return alSym("fn")
	} else if (alEqual(s, "any") || alEqual(s, "val")) {
		return alSym("any")
	} else if alEqual(s, "future") {
		return nil
	} else if ((!(smap == nil)) && alHas(smap, expr) && (xanProperListLen(alAt(alGet(smap, expr), 0)) == 0)) {
		return alCons(alSym("struct"), alCons(expr, nil))
	} else if ((!(dmap == nil)) && alHas(dmap, expr) && (xanProperListLen(alAt(alGet(dmap, expr), 0)) == 0)) {
		return alCons(alSym("data"), alCons(expr, nil))
	} else {
		return nil
	}
}

// Canonicalize a symbolic type expression, resolving a bound type parameter and the top-level-only '!' sigil
// before falling back to the ordinary type-name table. A refined or closed-symbol-union type parameter strips to
// its runtime base at top-level field position and fails closed inside unchecked nested containers (`intarg` true).
// local
func xanTypeKindSym(expr any, smap any, dmap any, tpBind any, intarg any) any {
	if ((!(tpBind == nil)) && alHas(tpBind, expr)) {
		k := alGet(tpBind, expr)
		if alTruthy(xanT12RefKP(k)) {
			if alTruthy(intarg) {
				return nil
			} else {
				return xanT12RefKBase(k)
			}
		} else if (alTruthy(intarg) && alTruthy(xanT12SymsetKP(k))) {
			return nil
		} else {
			return k
		}
	} else if alTruthy(xanSymBangP(expr)) {
		if (alTruthy(intarg) || (!alTruthy(xanValidBangTypeP(expr)))) {
			return nil
		} else {
			s := xanUnbangTypeStr(expr)
			if alEqual(s, "vec") {
				return alSym("vec")
			} else if alEqual(s, "map") {
				return alSym("map")
			} else if alEqual(s, "strbuf") {
				return alSym("strbuf")
			} else {
				return xanPackedVecKind(s)
			}
		}
	} else {
		return xanTypeKindName(expr, smap, dmap)
	}
}

// Canonicalize a validated type expression into internal kind representation while enforcing top-level-only '!'.
func xanTypeKindIn(expr any, smap any, dmap any, tpBind any, intarg any) any {
	if (expr == nil) {
		return nil
	} else if symbolp(expr) {
		return xanTypeKindSym(expr, smap, dmap, tpBind, intarg)
	} else if (pairp(expr) && alTruthy(xanProperListP(expr)) && symbolp(alHead(expr))) {
		hd := alHead(expr)
		args := alTail(expr)
		s := stringDowncase(alStr(hd))
		n := xanProperListLen(args)
		if (alEq(hd, alSym("quote")) && (n == 1) && (intarg == nil) && alTruthy(xanT12SymlitP(expr))) {
			return alCons(alSym("symset"), []any{xanT12SymlitName(expr)})
		} else if (alEq(hd, alSym("__xan_ref")) && (n >= 3)) {
			if alTruthy(intarg) {
				return nil
			} else {
				return xanTypeKindIn(alHead(args), smap, dmap, tpBind, intarg)
			}
		} else if (alEq(hd, alSym("__xan_nom")) && (n == 1) && symbolp(alHead(args))) {
			nm := alHead(args)
			if ((!(smap == nil)) && alHas(smap, nm) && (xanProperListLen(alAt(alGet(smap, nm), 0)) == 0)) {
				return alCons(alSym("struct"), alCons(nm, nil))
			} else if ((!(dmap == nil)) && alHas(dmap, nm) && (xanProperListLen(alAt(alGet(dmap, nm), 0)) == 0)) {
				return alCons(alSym("data"), alCons(nm, nil))
			} else {
				return nil
			}
		} else if alTruthy(xanSymBangP(hd)) {
			if (!(intarg == nil)) {
				return nil
			} else if (alEqual(s, "!vec") &&
				((n == 1) || ((n == 2) && alTruthy(xanT12TylenSlotKP(alHead(alTail(args))))))) {
				ek := xanT18TypeKindContainerElem(alHead(args), smap, dmap, tpBind, intarg)
				if (ek == nil) {
					return nil
				} else {
					return alCons(alSym("vec"), ek)
				}
			} else if (alEqual(s, "!map") && (n == 2)) {
				kk := xanTypeKindIn(nth(0, args), smap, dmap, tpBind, true)
				vk := xanT18TypeKindContainerElem(nth(1, args), smap, dmap, tpBind, intarg)
				if ((kk == nil) || (vk == nil)) {
					return nil
				} else {
					return alCons(alSym("map"), alCons(kk, vk))
				}
			} else if (alTruthy(xanPackedVecBaseP(xanUnbangTypeStr(hd))) &&
				(n == 1) &&
				alTruthy(xanT12TylenSlotKP(alHead(args)))) {
				return xanPackedVecKind(xanUnbangTypeStr(hd))
			} else {
				return nil
			}
		} else if (alTruthy(xanPackedVecBaseP(s)) && (n == 1) && alTruthy(xanT12TylenSlotKP(alHead(args)))) {
			return xanPackedVecKind(s)
		} else if (alEqual(s, "?") && (n == 1)) {
			ik := xanTypeKindIn(alHead(args), smap, dmap, tpBind, true)
			if (ik == nil) {
				return nil
			} else if (pairp(ik) && alEq(alHead(ik), alSym("opt"))) {
				return ik
			} else {
				return alCons(alSym("opt"), ik)
			}
		} else if (alEqual(s, "or") && (n >= 2)) {
			kr := xanOrMemberKindsIn(args, smap, dmap, tpBind, nil)
			if (alHead(kr) == nil) {
				return nil
			} else {
				uk := xanMakeUnionKind(alTail(kr))
				if alEq(uk, alSym("null")) {
					return nil
				} else {
					return uk
				}
			}
		} else if (alEqual(s, "pid") && (n == 1)) {
			mk := xanTypeKindIn(alHead(args), smap, dmap, tpBind, true)
			if (mk == nil) {
				return nil
			} else {
				return alCons(alSym("pid"), mk)
			}
		} else if (alEqual(s, "tuple") && (n >= 1)) {
			kr := xanTypeKindListIn(args, smap, dmap, tpBind, true, nil)
			if (alHead(kr) == nil) {
				return nil
			} else {
				return alCons(alSym("tuple"), alTail(kr))
			}
		} else if (alEqual(s, "values") && (n >= 1)) {
			kr := xanTypeKindListIn(args, smap, dmap, tpBind, true, nil)
			if (alHead(kr) == nil) {
				return nil
			} else {
				return alCons(alSym("values"), alTail(kr))
			}
		} else if alEqual(s, "future") {
			return nil
		} else if (alEqual(s, "list") && (n == 1)) {
			ek := xanT18TypeKindContainerElem(alHead(args), smap, dmap, tpBind, intarg)
			if (ek == nil) {
				return nil
			} else {
				return alCons(alSym("list"), ek)
			}
		} else if (alEqual(s, "vec") &&
			((n == 1) || ((n == 2) && alTruthy(xanT12TylenSlotKP(alHead(alTail(args))))))) {
			ek := xanT18TypeKindContainerElem(alHead(args), smap, dmap, tpBind, intarg)
			if (ek == nil) {
				return nil
			} else {
				return alCons(alSym("vec"), ek)
			}
		} else if (alEqual(s, "pvec") && (n == 1)) {
			ek := xanT18TypeKindContainerElem(alHead(args), smap, dmap, tpBind, intarg)
			if (ek == nil) {
				return nil
			} else {
				return alCons(alSym("pvec"), ek)
			}
		} else if (alEqual(s, "map") && (n == 2)) {
			kk := xanTypeKindIn(nth(0, args), smap, dmap, tpBind, true)
			vk := xanT18TypeKindContainerElem(nth(1, args), smap, dmap, tpBind, intarg)
			if ((kk == nil) || (vk == nil)) {
				return nil
			} else {
				return alCons(alSym("map"), alCons(kk, vk))
			}
		} else if (alEqual(s, "pair") && (n == 2)) {
			ak := xanTypeKindIn(nth(0, args), smap, dmap, tpBind, true)
			bk := xanTypeKindIn(nth(1, args), smap, dmap, tpBind, true)
			if ((ak == nil) || (bk == nil)) {
				return nil
			} else {
				return alCons(alSym("pair"), alCons(ak, bk))
			}
		} else if (alEqual(s, "fn") && ((n == 2) || (n == 3)) && alTruthy(xanProperListP(alHead(args)))) {
			akr := xanTypeKindListIn(alHead(args), smap, dmap, tpBind, true, nil)
			rk := xanTypeKindIn(alHead(alTail(args)), smap, dmap, tpBind, true)
			er := func() any { if (n == 3) { return xanNormFnEffBound(nth(2, args), tpBind) }; return alCons(true, nil) }()
			if ((alHead(akr) == nil) || (rk == nil) || (alHead(er) == nil)) {
				return nil
			} else {
				enorm := alTail(er)
				if (enorm == nil) {
					return alCons(alSym("fn"), alCons(alTail(akr), rk))
				} else {
					return alCons(alSym("fn-eff"), alCons(enorm, alCons(alTail(akr), rk)))
				}
			}
		} else if (alEqual(s, "struct") &&
			(n == 1) &&
			symbolp(alHead(args)) &&
			(!(smap == nil)) &&
			alHas(smap, alHead(args)) &&
			(xanProperListLen(alAt(alGet(smap, alHead(args)), 0)) == 0)) {
			return alCons(alSym("struct"), alCons(alHead(args), nil))
		} else if ((!(smap == nil)) &&
			alHas(smap, hd) &&
			(n > 0) &&
			(n == xanProperListLen(alAt(alGet(smap, hd), 0)))) {
			kr := xanTypeKindArgsIn(
				args,
				xanTparamEpflags(alAt(alGet(smap, hd), 0)),
				smap,
				dmap,
				tpBind,
				nil,
				nil,
			)
			if (alHead(kr) == nil) {
				return nil
			} else {
				return alCons(alSym("struct"), alCons(hd, alTail(kr)))
			}
		} else if ((!(dmap == nil)) &&
			alHas(dmap, hd) &&
			(n > 0) &&
			(n == xanProperListLen(alAt(alGet(dmap, hd), 0)))) {
			kr := xanTypeKindArgsIn(
				args,
				xanTparamEpflags(alAt(alGet(dmap, hd), 0)),
				smap,
				dmap,
				tpBind,
				(intarg == nil),
				nil,
			)
			if (alHead(kr) == nil) {
				return nil
			} else {
				return alCons(alSym("data"), alCons(hd, alTail(kr)))
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Canonicalize a declared type's arguments, turning effect binder positions into opaque `(eff . names)` kinds,
// preserving refined and closed-symbol-union arguments on top-level `data` types (`allow-data-arg`), and keeping
// ordinary value arguments as plain kinds.
func xanTypeKindArgsIn(args any, flags any, smap any, dmap any, tpBind any, allowDataArg any, acc any) any {
	if (args == nil) {
		return alCons(true, reverse(acc))
	} else if (pairp(flags) && alTruthy(alHead(flags))) {
		er := xanNormFnEffBound(alHead(args), tpBind)
		if (alHead(er) == nil) {
			return alCons(nil, nil)
		} else {
			return xanTypeKindArgsIn(
				alTail(args),
				alTail(flags),
				smap,
				dmap,
				tpBind,
				allowDataArg,
				alCons(alCons(alSym("eff"), alTail(er)), acc),
			)
		}
	} else {
		a := alHead(args)
		k := func() any {
			if (alTruthy(allowDataArg) && symbolp(a) && (!(tpBind == nil)) && alHas(tpBind, a)) {
				return alGet(tpBind, a)
			} else if (alTruthy(allowDataArg) && (!(xanT12FtyRef(a) == nil))) {
				bk := xanTypeKindIn(alHead(alTail(a)), smap, dmap, tpBind, nil)
				ref := xanT12FtyRef(a)
				if (bk == nil) {
					return nil
				} else {
					return xanT12RefKMake(bk, alAt(ref, 0), alAt(ref, 1))
				}
			} else if (alTruthy(allowDataArg) && alTruthy(xanT12ClosedSymsetTypeP(a))) {
				return xanT12SymsetKind(xanT12ClosedSymsetNames(a))
			} else {
				return xanTypeKindIn(a, smap, dmap, tpBind, true)
			}
		}()
		if (k == nil) {
			return alCons(nil, nil)
		} else {
			return xanTypeKindArgsIn(
				alTail(args),
				func() any { if pairp(flags) { return alTail(flags) }; return nil }(),
				smap,
				dmap,
				tpBind,
				allowDataArg,
				alCons(k, acc),
			)
		}
	}
}

// Map a packed vector base name to its internal semantic kind.
func xanPackedVecKind(s any) any {
	if alEqual(s, "i64-vec") {
		return alSym("i64vec")
	} else if alEqual(s, "i32-vec") {
		return alSym("i32vec")
	} else if alEqual(s, "u8-vec") {
		return alSym("u8vec")
	} else if alEqual(s, "f32-vec") {
		return alSym("f32vec")
	} else if alEqual(s, "f64-vec") {
		return alSym("f64vec")
	} else {
		return nil
	}
}

// Normalize one effect token under the active type-parameter bindings: a bound effect parameter contributes the
// effects it was instantiated with, an unbound one keeps its own name, and a non-effect binding fails closed.
func xanNormFnEffTok(c any, tpBind any, acc any) any {
	if ((!(tpBind == nil)) && alHas(tpBind, c)) {
		k := alGet(tpBind, c)
		if (pairp(k) && alEq(alHead(k), alSym("eff"))) {
			return alCons(true, xanNormFnEffList(alTail(k), acc))
		} else {
			return alCons(nil, nil)
		}
	} else {
		return alCons(true, xanInsertStrSorted(stringDowncase(alStr(c)), acc))
	}
}

// Fold a validated effect-token list into a canonical effect-name list, resolving bound effect parameters.
func xanNormFnEffBoundList(xs any, tpBind any, acc any) any {
	if (xs == nil) {
		return alCons(true, acc)
	} else {
		r := xanNormFnEffTok(alHead(xs), tpBind, acc)
		if (alHead(r) == nil) {
			return alCons(nil, nil)
		} else {
			return xanNormFnEffBoundList(alTail(xs), tpBind, alTail(r))
		}
	}
}

// Canonicalize a (fn ...) effect annotation while substituting instantiated effect parameters, returning
// (ok . effect-names) so an effect parameter bound to a non-effect kind leaves the whole type unmodelled.
func xanNormFnEffBound(eff any, tpBind any) any {
	if (eff == nil) {
		return alCons(true, nil)
	} else if symbolp(eff) {
		if alEqual(stringDowncase(alStr(eff)), "!pure") {
			return alCons(true, nil)
		} else {
			return xanNormFnEffTok(eff, tpBind, nil)
		}
	} else if pairp(eff) {
		return xanNormFnEffBoundList(eff, tpBind, nil)
	} else {
		return alCons(true, nil)
	}
}

// Canonicalize a validated top-level syntactic type expression into the verifier's internal kind representation.
func xanTypeKind(expr any, smap any, dmap any, tpBind any) any {
	return xanTypeKindIn(expr, smap, dmap, tpBind, nil)
}

// Return true if a semantic kind represents any tagged vector type ('vec or (vec . elem)), excluding pvec.
func xanVecKindP(k any) any {
	return (alEq(k, alSym("vec")) || (pairp(k) && alEq(alHead(k), alSym("vec"))))
}

// Return true if a semantic kind represents any list type ('list, 'empty-list, or (list . elem)).
func xanListKindP(k any) any {
	return (alEq(k, alSym("list")) ||
		alEq(k, alSym("empty-list")) ||
		(pairp(k) && alEq(alHead(k), alSym("list"))))
}

// Return true if a semantic kind represents a nullable (? T) type.
func xanOptKindP(k any) any {
	return (pairp(k) && alEq(alHead(k), alSym("opt")))
}

// Return true if a semantic kind represents a bare or parameterized pid type ('pid or (pid . M)).
func xanPidKindP(k any) any {
	return (alEq(k, alSym("pid")) || (pairp(k) && alEq(alHead(k), alSym("pid"))))
}

// Return true if a semantic kind represents a normalized union (union k1 k2 ...) type.
func xanUnionKindP(k any) any {
	return (pairp(k) && alEq(alHead(k), alSym("union")))
}

// Return true if any member kind in a list is 'bool or recursively contains a top-level 'bool alternative.
func xanKindListHasBoolP(ks any) any {
	if (ks == nil) {
		return nil
	} else if alTruthy(xanBoolOrOptBoolP(alHead(ks))) {
		return true
	} else {
		return xanKindListHasBoolP(alTail(ks))
	}
}

// True for an exact-integer semantic kind. Wave-T11 splits the two integer kinds: `int` is the fix61-bounded
// `i64` boundary kind and `exint` is the source type `int`, an exact unbounded mathematical integer. They
// reason identically; they differ only at a runtime boundary, where only `int` assumes or discharges fix61.
func xanIntKP(k any) any {
	return (alEq(k, alSym("int")) || alEq(k, alSym("exint")))
}

// True for the numeric union kind of the source type `num`, which widens from `i64`, `int` and `f64`. No
// arithmetic is modelled over it: a `num` operand may be a float, so every numeric op on one fails closed.
func xanNumKP(k any) any {
	return alEq(k, alSym("num"))
}

// Return true if any member kind in a list is 'int or contains 'int as a union/nullable alternative.
func xanKindListHasIntP(ks any) any {
	if (ks == nil) {
		return nil
	} else if (alEq(alHead(ks), alSym("int")) || alTruthy(xanKindOptOrUnionHasIntP(alHead(ks)))) {
		return true
	} else {
		return xanKindListHasIntP(alTail(ks))
	}
}

// Return true if a nullable (? ...) or union (union ...) kind admits 'int values requiring fix61 bounds at boundaries.
func xanKindOptOrUnionHasIntP(k any) any {
	if alTruthy(xanOptKindP(k)) {
		return alOr(alEq(alTail(k), alSym("int")), func() any { return xanKindOptOrUnionHasIntP(alTail(k)) })
	} else if alTruthy(xanUnionKindP(k)) {
		return xanKindListHasIntP(alTail(k))
	} else {
		return nil
	}
}

// Return true if a semantic kind represents a fixed-arity (tuple T1 ... TN) type.
func xanTupleKindP(k any) any {
	return (pairp(k) && alEq(alHead(k), alSym("tuple")))
}

// Return true if a semantic kind represents a multi-value (values T1 ... TN) return type.
func xanValuesKindP(k any) any {
	return (pairp(k) && alEq(alHead(k), alSym("values")))
}

// Return true if any semantic kind in a list is 'any or nests 'any inside a compound type.
func xanKindHasAnyListP(ks any) any {
	if (ks == nil) {
		return nil
	} else if alTruthy(xanKindHasAnyP(alHead(ks))) {
		return true
	} else {
		return xanKindHasAnyListP(alTail(ks))
	}
}

// Return true if a semantic kind is 'any or nests 'any inside a container, pair, fn, opt, union, pid, tuple, values, struct, or data kind.
func xanKindHasAnyP(k any) any {
	if alEq(k, alSym("any")) {
		return true
	} else if (!pairp(k)) {
		return nil
	} else {
		tag := alHead(k)
		if (alEq(tag, alSym("list")) ||
			alEq(tag, alSym("vec")) ||
			alEq(tag, alSym("pvec")) ||
			alEq(tag, alSym("opt")) ||
			alEq(tag, alSym("pid"))) {
			return xanKindHasAnyP(alTail(k))
		} else if (alEq(tag, alSym("tuple")) || alEq(tag, alSym("values")) || alEq(tag, alSym("union"))) {
			return xanKindHasAnyListP(alTail(k))
		} else if (alEq(tag, alSym("map")) || alEq(tag, alSym("pair"))) {
			return alOr(xanKindHasAnyP(alHead(alTail(k))), func() any { return xanKindHasAnyP(alTail(alTail(k))) })
		} else if alEq(tag, alSym("fn")) {
			return alOr(
				xanKindHasAnyListP(alHead(alTail(k))),
				func() any {
					return xanKindHasAnyP(alTail(alTail(k)))
				},
			)
		} else if alEq(tag, alSym("fn-eff")) {
			return alOr(
				xanKindHasAnyListP(alHead(alTail(alTail(k)))),
				func() any {
					return xanKindHasAnyP(alTail(alTail(alTail(k))))
				},
			)
		} else if alEq(tag, alSym("ref")) {
			return xanKindHasAnyP(alHead(alTail(k)))
		} else if (alEq(tag, alSym("struct")) || alEq(tag, alSym("data"))) {
			return xanKindHasAnyListP(alTail(alTail(k)))
		} else {
			return nil
		}
	}
}

// Pointwise strict semantic kind compatibility over two equal-length lists of kinds.
func xanKindListCompatP(as any, es any) any {
	if ((as == nil) && (es == nil)) {
		return true
	} else if ((as == nil) || (es == nil)) {
		return nil
	} else if alTruthy(xanKindCompatP(alHead(as), alHead(es))) {
		return xanKindListCompatP(alTail(as), alTail(es))
	} else {
		return nil
	}
}

// Return true if every member kind in actual-members is compatible with expected.
func xanKindAllCompatP(actualMembers any, expected any) any {
	if (actualMembers == nil) {
		return true
	} else if alTruthy(xanKindCompatP(alHead(actualMembers), expected)) {
		return xanKindAllCompatP(alTail(actualMembers), expected)
	} else {
		return nil
	}
}

// Return true if actual is compatible with at least one member kind in expected-members.
func xanKindAnyCompatP(actual any, expectedMembers any) any {
	if (expectedMembers == nil) {
		return nil
	} else if alTruthy(xanKindCompatP(actual, alHead(expectedMembers))) {
		return true
	} else {
		return xanKindAnyCompatP(actual, alTail(expectedMembers))
	}
}

// Check strict semantic kind compatibility (rejecting any/nested-any, supporting null, (? T), (or ...), (pid M), (tuple ...), (values ...), and pure->eff fn).
func xanKindCompatP(actual any, expected any) any {
	if (alTruthy(xanKindHasAnyP(expected)) || alTruthy(xanKindHasAnyP(actual))) {
		return nil
	} else if alEqual(actual, expected) {
		return true
	} else if (alEq(actual, alSym("int")) && alEq(expected, alSym("exint"))) {
		return true
	} else if (alEq(expected, alSym("num")) && (alTruthy(xanIntKP(actual)) || alEq(actual, alSym("float")))) {
		return true
	} else if (alTruthy(xanT12SymsetKP(actual)) && alEq(expected, alSym("sym"))) {
		return true
	} else if (alTruthy(xanT12SymsetKP(actual)) && alTruthy(xanT12SymsetKP(expected))) {
		return xanT12NamesSubsetP(alTail(actual), alTail(expected))
	} else if alTruthy(xanUnionKindP(actual)) {
		return xanKindAllCompatP(alTail(actual), expected)
	} else if (alTruthy(xanOptKindP(actual)) && alTruthy(xanUnionKindP(expected))) {
		return alAnd(
			xanKindCompatP(alTail(actual), expected),
			func() any {
				return xanKindCompatP(alSym("null"), expected)
			},
		)
	} else if alTruthy(xanUnionKindP(expected)) {
		return xanKindAnyCompatP(actual, alTail(expected))
	} else if (pairp(actual) &&
		alEq(alHead(actual), alSym("pid")) &&
		pairp(expected) &&
		alEq(alHead(expected), alSym("pid"))) {
		return alAnd(
			xanKindCompatP(alTail(actual), alTail(expected)),
			func() any {
				return xanKindCompatP(alTail(expected), alTail(actual))
			},
		)
	} else if (alEq(actual, alSym("empty-list")) && alTruthy(xanListKindP(expected))) {
		return true
	} else if (alEq(actual, alSym("null")) &&
		(alEq(expected, alSym("bool")) ||
			alTruthy(xanListKindP(expected)) ||
			alTruthy(xanOptKindP(expected)))) {
		return true
	} else if (alTruthy(xanOptKindP(expected)) && alTruthy(xanOptKindP(actual))) {
		return xanKindCompatP(alTail(actual), alTail(expected))
	} else if (alTruthy(xanOptKindP(expected)) && (!alTruthy(xanOptKindP(actual)))) {
		return xanKindCompatP(actual, alTail(expected))
	} else if (alTruthy(xanTupleKindP(actual)) && alTruthy(xanTupleKindP(expected))) {
		return xanKindListCompatP(alTail(actual), alTail(expected))
	} else if (alTruthy(xanValuesKindP(actual)) && alTruthy(xanValuesKindP(expected))) {
		return xanKindListCompatP(alTail(actual), alTail(expected))
	} else if (alTruthy(xanValuesKindP(actual)) && (xanProperListLen(alTail(actual)) == 1)) {
		return xanKindCompatP(alHead(alTail(actual)), expected)
	} else if (alTruthy(xanValuesKindP(expected)) && (xanProperListLen(alTail(expected)) == 1)) {
		return xanKindCompatP(actual, alHead(alTail(expected)))
	} else if (pairp(actual) &&
		alEq(alHead(actual), alSym("fn")) &&
		pairp(expected) &&
		alEq(alHead(expected), alSym("fn-eff"))) {
		return alEqual(alTail(actual), alTail(alTail(expected)))
	} else if alTruthy(xanT18ContainerWidenCompatP(actual, expected)) {
		return true
	} else {
		return nil
	}
}

// True for an unvalidated (utd . K) kind.
func xanUtdP(k any) any {
	return (pairp(k) && alEq(alHead(k), alSym("utd")))
}

// Strip a top-level unvalidated wrapper, leaving validated kinds unchanged.
func xanStripUtd(k any) any {
	if alTruthy(xanUtdP(k)) {
		return alTail(k)
	} else {
		return k
	}
}

// Kind of a value read from an unchecked position; opaque type parameters and 'any are left unchanged.
func xanUtdKind(k any) any {
	if ((k == nil) || alEq(k, alSym("any")) || alTruthy(xanUtdP(k))) {
		return k
	} else if (pairp(k) && alEq(alHead(k), alSym("tparam"))) {
		return k
	} else {
		return alCons(alSym("utd"), k)
	}
}

// True for an unvalidated int, which may hold a BigInt, a float, nil or any other value at runtime.
func xanUtdIntP(k any) any {
	return alAnd(xanUtdP(k), func() any { return xanIntKP(alTail(k)) })
}

// True for a canonical bool, literal nil, or unvalidated bool, usable only in truthiness positions.
func xanBoolishKindP(k any) any {
	return alOr(
		alEq(k, alSym("bool")),
		func() any {
			return alOr(
				alEq(k, alSym("null")),
				func() any {
					return alAnd(xanUtdP(k), func() any { return alEq(alTail(k), alSym("bool")) })
				},
			)
		},
	)
}

// True for bool, (? bool), or any union/nullable containing bool, none of which are canonicalized at runtime boundaries (V-04).
func xanBoolOrOptBoolP(k any) any {
	if alEq(k, alSym("bool")) {
		return true
	} else if alTruthy(xanOptKindP(k)) {
		return xanBoolOrOptBoolP(alTail(k))
	} else if alTruthy(xanUnionKindP(k)) {
		return xanKindListHasBoolP(alTail(k))
	} else {
		return nil
	}
}

// Unwrap a 1-arg (values T) kind to T while leaving multi-value (values T1 T2 ...) and non-values kinds intact.
func xanUnwrapSingleVal(k any) any {
	if (alTruthy(xanValuesKindP(k)) && (xanProperListLen(alTail(k)) == 1)) {
		return alHead(alTail(k))
	} else {
		return k
	}
}

// True for a multi-value (values T1 T2 ...) kind with 2 or more slots.
func xanMultiValuesKindP(k any) any {
	return alAnd(xanValuesKindP(k), func() any { return (xanProperListLen(alTail(k)) >= 2) })
}

// Pointwise runtime-guarded kind compatibility across equal-length lists of slot kinds.
func xanKindGuardListCompatP(as any, es any, allowBool any) any {
	if ((as == nil) && (es == nil)) {
		return true
	} else if ((as == nil) || (es == nil)) {
		return nil
	} else if alTruthy(xanKindGuardCompatP(alHead(as), alHead(es), allowBool)) {
		return xanKindGuardListCompatP(alTail(as), alTail(es), allowBool)
	} else {
		return nil
	}
}

// Kind compatibility at a runtime-checked boundary (call arg, ctor/updater field, result): the guard re-validates
// the top-level shape, so (utd . K) passes where K is expected; unvalidated bool/(? bool) pass only with allow-bool,
// and unvalidated tuples or non-bool values into (? T) fail closed to prevent V-01/V-02/V-05 laundering.
func xanKindGuardCompatP(actual any, expected any, allowBool any) any {
	if alTruthy(xanKindCompatP(actual, expected)) {
		return true
	} else if (alTruthy(xanValuesKindP(actual)) && alTruthy(xanValuesKindP(expected))) {
		return xanKindGuardListCompatP(alTail(actual), alTail(expected), allowBool)
	} else if (alTruthy(xanValuesKindP(actual)) && (xanProperListLen(alTail(actual)) == 1)) {
		return xanKindGuardCompatP(alHead(alTail(actual)), expected, allowBool)
	} else if (alTruthy(xanValuesKindP(expected)) && (xanProperListLen(alTail(expected)) == 1)) {
		return xanKindGuardCompatP(actual, alHead(alTail(expected)), allowBool)
	} else if (alTruthy(xanUtdP(actual)) && (!alTruthy(xanUtdP(expected)))) {
		inner := alTail(actual)
		if alTruthy(xanT18RefContainerKindP(expected)) {
			return nil
		} else if alTruthy(xanTupleKindP(inner)) {
			return nil
		} else if alTruthy(xanOptKindP(expected)) {
			return alAnd(
				allowBool,
				func() any {
					return alAnd(
						xanBoolOrOptBoolP(expected),
						func() any {
							return alAnd(
								alOr(alEq(inner, alSym("bool")), func() any { return xanBoolOrOptBoolP(inner) }),
								func() any {
									return xanKindCompatP(inner, expected)
								},
							)
						},
					)
				},
			)
		} else if alTruthy(xanUnionKindP(expected)) {
			return alAnd(
				allowBool,
				func() any {
					return alAnd(
						xanBoolOrOptBoolP(expected),
						func() any {
							return alAnd(
								alOr(alEq(inner, alSym("bool")), func() any { return xanBoolOrOptBoolP(inner) }),
								func() any {
									return xanKindCompatP(inner, expected)
								},
							)
						},
					)
				},
			)
		} else {
			return alAnd(
				alOr(allowBool, func() any { return (!(alEq(inner, alSym("bool")))) }),
				func() any {
					return xanKindCompatP(inner, expected)
				},
			)
		}
	} else {
		return nil
	}
}

// Reject a reserved or already-declared struct/data/type name (case-insensitively), then validate its type parameters.
// local
func xanCheckTypeDecl(tn any, tps any, tlow any, tmap any, seenLow any, ctx any) any {
	if (alTruthy(xanSymBangP(tn)) ||
		alTruthy(xanHasSlashP(alStr(tn))) ||
		alTruthy(xanReservedOpP(tn)) ||
		alTruthy(xanDeclReservedTypeNameP(tlow))) {
		return alCons(nil, alCat("Cannot redefine reserved type/op '", alStr(tn), "'"))
	} else if (alHas(tmap, tn) || alHas(seenLow, tlow)) {
		return alCons(nil, alCat("Duplicate type declaration '", alStr(tn), "'"))
	} else {
		return xanValidateTparams(tps, ctx)
	}
}

// First pass: collect type arities (tmap: sym -> arity) and raw type aliases (amap: sym -> (vec tparams target)),
// rejecting case-insensitive duplicate type names across struct, data, and type declarations.
func xanCollectTypeArities(forms any, tmap any, amap any, anames any, seenLow any) any {
	if (forms == nil) {
		return alCons(true, []any{tmap, amap, reverse(anames)})
	} else {
		f := alHead(forms)
		if (pairp(f) && alTruthy(xanProperListP(f)) && symbolp(alHead(f))) {
			hd := alHead(f)
			if (alEq(hd, alSym("struct")) || alEq(hd, alSym("defstruct")) || alEq(hd, alSym("data"))) {
				if (xanProperListLen(f) < 2) {
					return alCons(nil, alCat("Malformed ", alStr(hd), " declaration"))
				} else {
					hdr := xanParseTypeHeader(alHead(alTail(f)))
					if (hdr == nil) {
						return xanErrCat("Malformed header in ", alStr(hd))
					} else {
						tn := alHead(hdr)
						tps := alTail(hdr)
						tlow := stringDowncase(alStr(tn))
						return xanLetOk(
							(_tc(xanCheckTypeDecl(tn, tps, tlow, tmap, seenLow, alCat(alStr(hd), " ", alStr(tn)))))(),
							xanCollectTypeArities(
								alTail(forms),
								alPut(tmap, tn, func() any { if alEq(hd, alSym("data")) { return xanTmapEntryData(tps) }; return xanTmapEntry(tps) }()),
								amap,
								anames,
								alPut(seenLow, tlow, true),
							),
						)
					}
				}
			} else if alEq(hd, alSym("type")) {
				if (!(xanProperListLen(f) == 3)) {
					return alCons(nil, "Malformed type alias declaration")
				} else {
					hdr := xanParseTypeHeader(alHead(alTail(f)))
					if (hdr == nil) {
						return alCons(nil, "Malformed header in type alias")
					} else {
						tn := alHead(hdr)
						tps := alTail(hdr)
						tlow := stringDowncase(alStr(tn))
						return xanLetOk(
							(_tc(xanCheckTypeDecl(tn, tps, tlow, tmap, seenLow, alCat("type ", alStr(tn)))))(),
							xanCollectTypeArities(
								alTail(forms),
								alPut(tmap, tn, xanTmapEntry(tps)),
								alPut(amap, tn, []any{tps, nth(2, f)}),
								alCons(tn, anames),
								alPut(seenLow, tlow, true),
							),
						)
					}
				}
			} else {
				return xanCollectTypeArities(alTail(forms), tmap, amap, anames, seenLow)
			}
		} else {
			return xanCollectTypeArities(alTail(forms), tmap, amap, anames, seenLow)
		}
	}
}

// Tail-recursively count AST nodes in a type expression up to a cap to prevent exponential alias blowup.
func xanTypeNodeCountLoop(stk any, cnt any, cap_2 any) any {
	if (cnt > cap_2) {
		return cnt
	} else if (stk == nil) {
		return cnt
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if pairp(e) {
			return xanTypeNodeCountLoop(alCons(alHead(e), alCons(alTail(e), rem)), alWrap((cnt + 1)), cap_2)
		} else {
			return xanTypeNodeCountLoop(rem, alWrap((cnt + 1)), cap_2)
		}
	}
}

// Return true if a type expression stays within the 2048-node expansion size bound.
func xanTypeSizeOkP(ty any) any {
	return (xanTypeNodeCountLoop([]any{ty}, 0, 2048) <= 2048)
}

// Substitute formal type parameters across a list of type expressions.
func xanSubstTypeList(xs any, subst any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xanSubstTypeList(alTail(xs), subst, alCons(xanSubstType(alHead(xs), subst), acc))
	}
}

// Substitute effect parameters inside a (fn ... eff) annotation, splicing a capability list and dropping a pure
// argument (`()` or `!pure`), so instantiating an effect-parameterized alias rewrites !e to its actual effects.
func xanSubstEffList(xs any, subst any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		e := alHead(xs)
		r := func() any { if symbolp(e) { return alMapGetOr(subst, e, e) }; return e }()
		if ((r == nil) || (symbolp(r) && alEqual(stringDowncase(alStr(r)), "!pure"))) {
			return xanSubstEffList(alTail(xs), subst, acc)
		} else if (pairp(r) && alTruthy(xanProperListP(r))) {
			return xanSubstEffList(alTail(xs), subst, xanRevAppend(r, acc))
		} else {
			return xanSubstEffList(alTail(xs), subst, alCons(r, acc))
		}
	}
}

// Substitute effect parameters in a function type's effect annotation (a bare token or a capability list).
func xanSubstEff(eff any, subst any) any {
	if (eff == nil) {
		return nil
	} else if symbolp(eff) {
		return alMapGetOr(subst, eff, eff)
	} else if (pairp(eff) && alTruthy(xanProperListP(eff))) {
		return xanSubstEffList(eff, subst, nil)
	} else {
		return eff
	}
}

// Capture-avoiding substitution of type parameter bindings into a normalized alias target expression.
func xanSubstType(ty any, subst any) any {
	if symbolp(ty) {
		return alMapGetOr(subst, ty, ty)
	} else if (pairp(ty) && alTruthy(xanProperListP(ty)) && symbolp(alHead(ty))) {
		hd := alHead(ty)
		hs := stringDowncase(alStr(hd))
		n := xanProperListLen(ty)
		if alEq(hd, alSym("quote")) {
			return ty
		} else if (alEq(hd, alSym("__xan_nom")) || alEqual(hs, "struct")) {
			return ty
		} else if (alTruthy(xanSymBangP(hd)) &&
			(!(alEqual(hs, "!vec"))) &&
			(!(alEqual(hs, "!map"))) &&
			(!alTruthy(xanPackedVecBaseP(xanUnbangTypeStr(hd))))) {
			return xanSubstEff(ty, subst)
		} else if (alEqual(hs, "?") && (n == 2)) {
			return xanCollapseOptType(xanSubstType(alHead(alTail(ty)), subst))
		} else if (alEqual(hs, "or") && (n >= 3)) {
			sargs := xanSubstTypeList(alTail(ty), subst, nil)
			nr := xanNormalizeOrType(sargs)
			if alTruthy(alHead(nr)) {
				return alTail(nr)
			} else {
				return alCons(alSym("or"), sargs)
			}
		} else if (alEqual(hs, "fn") && ((n == 3) || (n == 4)) && alTruthy(xanProperListP(alHead(alTail(ty))))) {
			ps := xanSubstTypeList(alHead(alTail(ty)), subst, nil)
			rt := xanSubstType(nth(2, ty), subst)
			if (n == 4) {
				return []any{alSym("fn"), ps, rt, xanSubstEff(nth(3, ty), subst)}
			} else {
				return []any{alSym("fn"), ps, rt}
			}
		} else {
			return alCons(hd, xanSubstTypeList(alTail(ty), subst, nil))
		}
	} else {
		return ty
	}
}

// Normalize a list of type argument expressions against the alias DAG during cycle detection.
func xanNormTypeExprList(xs any, tmap any, amap any, tpSet any, visiting any, normMap any, acc any) any {
	if (xs == nil) {
		return alCons(true, alCons(reverse(acc), normMap))
	} else {
		return xanLetOk(
			(r(xanNormTypeExpr(alHead(xs), tmap, amap, tpSet, visiting, normMap)))(),
			xanNormTypeExprList(alTail(xs), tmap, amap, tpSet, visiting, alTail(r), alCons(alHead(r), acc)),
		)
	}
}

// Expand a nullary use of a normalized alias record (vec tparams target), rejecting a missing type argument list.
// local
func xanAliasNullary(an any, narec any) any {
	atps := alAt(narec, 0)
	if (!(atps == nil)) {
		return alCons(nil, alCat("Type alias '", alStr(an), "' expects ", alStr(xanProperListLen(atps)), " type argument(s)"))
	} else {
		return alCons(true, alAt(narec, 1))
	}
}

// Instantiate a normalized parameterized alias record with expanded arguments, enforcing arity and the size cap.
// local
func xanAliasInstantiate(an any, narec any, expArgs any) any {
	atps := alAt(narec, 0)
	if (!(xanProperListLen(expArgs) == xanProperListLen(atps))) {
		return alCons(nil, alCat("Type alias '", alStr(an), "' arity mismatch"))
	} else {
		inst := xanSubstType(alAt(narec, 1), xanBindTparams(atps, expArgs, map[any]any{}))
		if (!alTruthy(xanTypeSizeOkP(inst))) {
			return alCons(nil, alCat("Type alias expansion size limit exceeded for '", alStr(an), "'"))
		} else {
			return alCons(true, inst)
		}
	}
}

// Unwrap a (__xan_nom T) nominal marker to T so (struct T) names the struct itself; other types pass through.
// local
func xanStripNom(ty any) any {
	if (pairp(ty) && (xanProperListLen(ty) == 2) && alEq(alHead(ty), alSym("__xan_nom"))) {
		return alHead(alTail(ty))
	} else {
		return ty
	}
}

// Expand all type alias references within a type expression while detecting alias cycles via DFS,
// wrapping 0-arity nominal struct/data references in (__xan_nom S) so outer type parameters never capture them.
func xanNormTypeExpr(ty any, tmap any, amap any, tpSet any, visiting any, normMap any) any {
	if symbolp(ty) {
		if ((!(tpSet == nil)) && alHas(tpSet, ty)) {
			return alCons(true, alCons(ty, normMap))
		} else if alHas(amap, ty) {
			return xanLetOk(
				(nm1(xanNormOneAlias(ty, tmap, amap, visiting, normMap)))(anorm(xanAliasNullary(ty, alGet(nm1, ty)))),
				alCons(true, alCons(anorm, nm1)),
			)
		} else if ((!(tmap == nil)) && alHas(tmap, ty) && (xanTmapArity(tmap, ty) == 0)) {
			return alCons(true, alCons([]any{alSym("__xan_nom"), ty}, normMap))
		} else {
			return alCons(true, alCons(ty, normMap))
		}
	} else if (pairp(ty) && alTruthy(xanProperListP(ty)) && symbolp(alHead(ty))) {
		hd := alHead(ty)
		hs := stringDowncase(alStr(hd))
		args := alTail(ty)
		n := xanProperListLen(ty)
		if alEq(hd, alSym("quote")) {
			return alCons(true, alCons(ty, normMap))
		} else if (alEqual(hs, "?") && (n == 2)) {
			return xanLetOk(
				(ir(xanNormTypeExpr(alHead(args), tmap, amap, tpSet, visiting, normMap)))(),
				alCons(true, alCons(xanCollapseOptType(alHead(ir)), alTail(ir))),
			)
		} else if (alEqual(hs, "or") && (n >= 3)) {
			return xanLetOk(
				(ar(xanNormTypeExprList(args, tmap, amap, tpSet, visiting, normMap, nil)))(nr(xanNormalizeOrType(alHead(ar)))),
				alCons(true, alCons(nr, alTail(ar))),
			)
		} else if (alEqual(hs, "fn") && ((n == 3) || (n == 4)) && alTruthy(xanProperListP(alHead(args)))) {
			return xanLetOk(
				(pr(xanNormTypeExprList(alHead(args), tmap, amap, tpSet, visiting, normMap, nil)))(rr(xanNormTypeExpr(alHead(alTail(args)), tmap, amap, tpSet, visiting, alTail(pr)))),
				alCons(true, alCons(func() any { if (n == 4) { return []any{alSym("fn"), alHead(pr), alHead(rr), nth(3, ty)} }; return []any{alSym("fn"), alHead(pr), alHead(rr)} }(), alTail(rr))),
			)
		} else if (alEqual(hs, "struct") && (n == 2) && symbolp(alHead(args))) {
			return xanLetOk(
				(sr(xanNormTypeExpr(alHead(args), tmap, amap, nil, visiting, normMap)))(),
				alCons(true, alCons([]any{alSym("struct"), xanStripNom(alHead(sr))}, alTail(sr))),
			)
		} else if alHas(amap, hd) {
			return xanLetOk(
				(nm1(xanNormOneAlias(hd, tmap, amap, visiting, normMap)))(
					ar(xanNormTypeExprList(args, tmap, amap, tpSet, visiting, nm1, nil)),
					inst(xanAliasInstantiate(hd, alGet(alTail(ar), hd), alHead(ar))),
				),
				alCons(true, alCons(inst, alTail(ar))),
			)
		} else {
			return xanLetOk(
				(ar(xanNormTypeExprList(args, tmap, amap, tpSet, visiting, normMap, nil)))(),
				alCons(true, alCons(alCons(hd, alHead(ar)), alTail(ar))),
			)
		}
	} else {
		return alCons(true, alCons(ty, normMap))
	}
}

// Normalize one type alias via memoized DFS, rejecting direct, mutual, parameterized, and nested cycles.
func xanNormOneAlias(an any, tmap any, amap any, visiting any, normMap any) any {
	if alHas(visiting, an) {
		return alCons(nil, alCat("Cyclic type alias involving '", alStr(an), "'"))
	} else if alHas(normMap, an) {
		return alCons(true, normMap)
	} else {
		arec := alGet(amap, an)
		tps := alAt(arec, 0)
		target := alAt(arec, 1)
		tpSet := xanModBindSyms(tps, map[any]any{})
		return xanLetOk(
			(er(xanNormTypeExpr(target, tmap, amap, tpSet, alPut(visiting, an, true), normMap)))(),
			func() any {
				ntgt := alHead(er)
				nm1 := alTail(er)
				if (!alTruthy(xanTypeSizeOkP(ntgt))) {
					return alCons(nil, alCat("Type alias expansion size limit exceeded for '", alStr(an), "'"))
				} else if (!(alTruthy(xanTypeExprExpandedP(ntgt, tmap, tpSet, tpSet, true)))) {
					return alCons(nil, alCat("Invalid expanded target type in type alias '", alStr(an), "': ", alStr(ntgt)))
				} else {
					return alCons(true, alPut(nm1, an, []any{tps, ntgt}))
				}
			}(),
		)
	}
}

// Verify syntactic well-formedness and arity of every declared type alias target before DAG normalization.
func xanCheckAliasTargets(anames any, tmap any, amap any) any {
	if (anames == nil) {
		return alCons(true, nil)
	} else {
		an := alHead(anames)
		arec := alGet(amap, an)
		tps := alAt(arec, 0)
		target := alAt(arec, 1)
		tpSet := xanModBindSyms(tps, map[any]any{})
		if (!(alTruthy(xanTypeExprP(target, tmap, tpSet, tpSet, true)))) {
			return alCons(nil, alCat("Invalid target type in type alias '", alStr(an), "': ", alStr(target)))
		} else {
			return xanCheckAliasTargets(alTail(anames), tmap, amap)
		}
	}
}

// Normalize all declared type aliases into an alias-free DAG map, rejecting any cycle.
func xanNormAllAliases(anames any, tmap any, amap any, normMap any) any {
	if (anames == nil) {
		return alCons(true, normMap)
	} else {
		return xanLetOk(
			(nm1(xanNormOneAlias(alHead(anames), tmap, amap, map[any]any{}, normMap)))(),
			xanNormAllAliases(alTail(anames), tmap, amap, nm1),
		)
	}
}

// Validate all type alias targets, reject all cycles, and return the normalized alias-expansion map.
func xanValidateAndNormAliases(anames any, tmap any, amap any) any {
	if (anames == nil) {
		return alCons(true, map[any]any{})
	} else {
		return xanLetOk(
			(_chk(xanCheckAliasTargets(anames, tmap, amap)))(),
			xanNormAllAliases(anames, tmap, amap, map[any]any{}),
		)
	}
}

// Expand normalized type aliases across a list of type expressions.
func xanExpandTypeList(xs any, normAmap any, tpSet any, acc any) any {
	if (xs == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xanLetOk(
			(r(xanExpandType(alHead(xs), normAmap, tpSet)))(),
			xanExpandTypeList(alTail(xs), normAmap, tpSet, alCons(r, acc)),
		)
	}
}

// Expand all normalized type aliases in a type expression with capture-avoiding substitution and size cap.
func xanExpandType(ty any, normAmap any, tpSet any) any {
	if symbolp(ty) {
		if ((!(tpSet == nil)) && alHas(tpSet, ty)) {
			return alCons(true, ty)
		} else if alHas(normAmap, ty) {
			return xanAliasNullary(ty, alGet(normAmap, ty))
		} else {
			return alCons(true, ty)
		}
	} else if (pairp(ty) && alTruthy(xanProperListP(ty)) && symbolp(alHead(ty))) {
		hd := alHead(ty)
		hs := stringDowncase(alStr(hd))
		args := alTail(ty)
		n := xanProperListLen(ty)
		if alEq(hd, alSym("__xan_nom")) {
			return alCons(true, ty)
		} else if alEq(hd, alSym("quote")) {
			return alCons(true, ty)
		} else if (alEqual(hs, "?") && (n == 2)) {
			return xanLetOk(
				(ir(xanExpandType(alHead(args), normAmap, tpSet)))(),
				alCons(true, xanCollapseOptType(ir)),
			)
		} else if (alEqual(hs, "or") && (n >= 3)) {
			return xanLetOk(
				(eargs(xanExpandTypeList(args, normAmap, tpSet, nil)))(nr(xanNormalizeOrType(eargs))),
				alCons(true, nr),
			)
		} else if (alEqual(hs, "fn") && ((n == 3) || (n == 4)) && alTruthy(xanProperListP(alHead(args)))) {
			return xanLetOk(
				(pr(xanExpandTypeList(alHead(args), normAmap, tpSet, nil)))(rr(xanExpandType(alHead(alTail(args)), normAmap, tpSet))),
				alCons(true, func() any { if (n == 4) { return []any{alSym("fn"), pr, rr, nth(3, ty)} }; return []any{alSym("fn"), pr, rr} }()),
			)
		} else if (alEqual(hs, "struct") && (n == 2) && symbolp(alHead(args))) {
			return xanLetOk(
				(sr(xanExpandType(alHead(args), normAmap, nil)))(),
				alCons(true, []any{alSym("struct"), xanStripNom(sr)}),
			)
		} else if alHas(normAmap, hd) {
			return xanLetOk(
				(expArgs(xanExpandTypeList(args, normAmap, tpSet, nil)))(),
				xanAliasInstantiate(hd, alGet(normAmap, hd), expArgs),
			)
		} else {
			return xanLetOk(
				(expArgs(xanExpandTypeList(args, normAmap, tpSet, nil)))(),
				alCons(true, alCons(hd, expArgs)),
			)
		}
	} else {
		return alCons(true, ty)
	}
}

// Return true if a type expression is a length-indexed vector form such as (i64-vec N), (!u8-vec N) or (vec T N).
// The index is today's literal or, since Wave-T12, a length VARIABLE bound by the enclosing generic header.
func xanTylenIndexedP(ty any, tpSet any) any {
	return alAnd(
		pairp(ty),
		func() any {
			return alAnd(
				xanProperListP(ty),
				func() any {
					return alAnd(
						symbolp(alHead(ty)),
						func() any {
							return func() any {
								bs := xanUnbangTypeStr(alHead(ty))
								n := xanProperListLen(alTail(ty))
								return alOr(
									alAnd(
										alEqual(bs, "vec"),
										func() any {
											return alAnd((n == 2), func() any { return xanT12TylenSlotP(nth(2, ty), tpSet) })
										},
									),
									func() any {
										return alAnd(
											xanPackedVecBaseP(bs),
											func() any {
												return alAnd((n == 1), func() any { return xanT12TylenSlotP(alHead(alTail(ty)), tpSet) })
											},
										)
									},
								)
							}()
						},
					)
				},
			)
		},
	)
}

// Walk every cons cell of a type expression looking for a length index the verifier would not discharge.
func xanTylenFreeLoop(stk any, tpSet any) any {
	if (stk == nil) {
		return true
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (!pairp(e)) {
			return xanTylenFreeLoop(rem, tpSet)
		} else if (alEq(alHead(e), alSym("__xan_ref")) && pairp(alTail(e))) {
			return xanTylenFreeLoop(alCons(alHead(alTail(e)), rem), tpSet)
		} else if alTruthy(xanTylenIndexedP(e, tpSet)) {
			return nil
		} else {
			return xanTylenFreeLoop(alCons(alHead(e), alCons(alTail(e), rem)), tpSet)
		}
	}
}

// Recognize a length index whose base carries no modelled length builtin, which today is exactly the float-lane
// packed vectors (`(f64-vec N)`, `(f32-vec N)`, and their `!`-unique spellings). The verifier models no float lanes,
// so such an index can never become a checked obligation and must fail closed instead of passing vacuously.
// A SYMBOLIC index on a float lane is a well-formed annotation that simply contributes nothing (Wave-T12 #5),
// so only a LITERAL index on an unmodelled lane keeps today's hard rejection and its exact message.
func xanTylenUnmodelledP(ty any, tpSet any) any {
	return alAnd(
		xanTylenIndexedP(ty, tpSet),
		func() any {
			return alAnd(
				xanT12TylenLiteralIndexP(ty),
				func() any {
					return (xanTylenLenOp(xanUnbangTypeStr(alHead(ty))) == nil)
				},
			)
		},
	)
}

// Walk every cons cell of a type expression looking for a length index on unmodelled float lanes, so the rejection
// names its real cause instead of the generic unchecked-index message.
func xanTylenUnmodelledLoop(stk any, tpSet any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (!pairp(e)) {
			return xanTylenUnmodelledLoop(rem, tpSet)
		} else if (alEq(alHead(e), alSym("__xan_ref")) && pairp(alTail(e))) {
			return xanTylenUnmodelledLoop(alCons(alHead(alTail(e)), rem), tpSet)
		} else if alTruthy(xanTylenUnmodelledP(e, tpSet)) {
			return true
		} else {
			return xanTylenUnmodelledLoop(alCons(alHead(e), alCons(alTail(e), rem)), tpSet)
		}
	}
}

// True when a type expression nowhere carries a length index the verifier cannot model.
func xanTylenModelledOkP(ty any, tpSet any) any {
	return (xanTylenUnmodelledLoop([]any{ty}, tpSet) == nil)
}

// Enforce that a length index appears only where the verifier turns it into a checked obligation: the top level of
// a parameter type (implicit requires) or of a def return type (implicit ensures), and only on a base whose length
// the verifier models. Everywhere else it fails closed, so no field, variant, binder, nested annotation or
// unmodelled float lane can assert a length nothing proves. In an effectful signature the index is inert:
// effectful bodies raise no VCs and pure code cannot call them, so nothing assumes it.
func xanTylenPosOkP(ty any, allowTop any, tpSet any) any {
	if (alTruthy(allowTop) &&
		alTruthy(xanTylenIndexedP(ty, tpSet)) &&
		(!(alTruthy(xanTylenUnmodelledP(ty, tpSet))))) {
		return xanTylenFreeLoop([]any{alTail(ty)}, tpSet)
	} else {
		return xanTylenFreeLoop([]any{ty}, tpSet)
	}
}

// Admit an expanded type only if every length index is on a modelled base and sits where the caller discharges it.
// local
func xanCheckTylenExp(exp any, ctx any, allowLen any, tpSet any) any {
	if (!(alTruthy(xanTylenModelledOkP(exp, tpSet)))) {
		return alCons(nil, alCat("Unmodelled float-lane length index in ", ctx, ": ", alStr(exp)))
	} else if (!(alTruthy(xanTylenPosOkP(exp, allowLen, tpSet)))) {
		return alCons(nil, alCat("Unchecked vector length index in ", ctx, ": ", alStr(exp)))
	} else {
		return alCons(true, exp)
	}
}

// Validate a raw value-position type expression (forbidding top-level (values ...)), expand aliases, and re-validate,
// admitting a top-level length index only where the caller discharges it.
func xanResolveTypeExprIn(ty any, tmap any, normAmap any, tpSet any, epSet any, ctx any, allowLen any) any {
	if (!(alTruthy(xanTypeExprP(ty, tmap, tpSet, epSet, nil)))) {
		diag := xanT21cDiagnoseBadVecLen(ty, tpSet)
		return alCons(nil, func() any { if (!(diag == nil)) { return diag }; return alCat("Invalid type in ", ctx, ": ", alStr(ty)) }())
	} else {
		return xanLetOk(
			(_rf(xanT12CheckRefinePosIn(ty, tmap, normAmap, tpSet, ctx, allowLen)))(exp(xanT12ExpandType(ty, tmap, normAmap, tpSet, allowLen))),
			func() any { if (!(alTruthy(xanTypeExprExpandedP(exp, tmap, tpSet, epSet, nil)))) { return alCons(nil, alCat("Invalid expanded type in ", ctx, ": ", alStr(exp))) }; return xanCheckTylenExp(exp, ctx, allowLen, tpSet) }(),
		)
	}
}

// Validate a value-position type expression, rejecting every length index because nothing discharges it here.
func xanResolveTypeExpr(ty any, tmap any, normAmap any, tpSet any, epSet any, ctx any) any {
	return xanResolveTypeExprIn(ty, tmap, normAmap, tpSet, epSet, ctx, nil)
}

// Validate a function parameter type, where a top-level length index becomes an implicit requires.
func xanResolveParamTypeExpr(ty any, tmap any, normAmap any, tpSet any, epSet any, ctx any) any {
	return xanResolveTypeExprIn(ty, tmap, normAmap, tpSet, epSet, ctx, true)
}

// Validate a raw return-position type expression (permitting top-level (values ...)), expand aliases, and re-validate,
// admitting a top-level length index only where the caller discharges it.
func xanResolveRetTypeExprIn(ty any, tmap any, normAmap any, tpSet any, epSet any, ctx any, allowLen any) any {
	if (!(alTruthy(xanTypeExprP(ty, tmap, tpSet, epSet, true)))) {
		diag := xanT21cDiagnoseBadVecLen(ty, tpSet)
		return alCons(nil, func() any { if (!(diag == nil)) { return diag }; return alCat("Invalid return type in ", ctx, ": ", alStr(ty)) }())
	} else {
		return xanLetOk(
			(_rf(xanT12CheckRefinePosIn(ty, tmap, normAmap, tpSet, ctx, allowLen)))(exp(xanT12ExpandType(ty, tmap, normAmap, tpSet, allowLen))),
			func() any { if (!(alTruthy(xanTypeExprExpandedP(exp, tmap, tpSet, epSet, true)))) { return alCons(nil, alCat("Invalid expanded return type in ", ctx, ": ", alStr(exp))) }; return xanCheckTylenExp(exp, ctx, allowLen, tpSet) }(),
		)
	}
}

// Validate a return-position type expression, rejecting every length index because nothing discharges it here.
func xanResolveRetTypeExpr(ty any, tmap any, normAmap any, tpSet any, epSet any, ctx any) any {
	return xanResolveRetTypeExprIn(ty, tmap, normAmap, tpSet, epSet, ctx, nil)
}

// Validate a def/defun return type, where a top-level length index becomes an implicit ensures on result.
func xanResolveDefRetTypeExpr(ty any, tmap any, normAmap any, tpSet any, epSet any, ctx any) any {
	return xanResolveRetTypeExprIn(ty, tmap, normAmap, tpSet, epSet, ctx, true)
}

// Verify that a list of binder/parameter/type-param symbols contains only valid, non-duplicate identifiers.
func xanCheckUniqueSyms(syms any, seen any, ctx any) any {
	if (syms == nil) {
		return alCons(true, nil)
	} else {
		s := alHead(syms)
		if ((!symbolp(s)) || (s == nil) || alEq(s, true)) {
			return alCons(nil, alCat("Invalid binder in ", ctx, ": ", alStr(s)))
		} else if alHas(seen, s) {
			return alCons(nil, alCat("Duplicate binder '", alStr(s), "' in ", ctx))
		} else {
			return xanCheckUniqueSyms(alTail(syms), alPut(seen, s, true), ctx)
		}
	}
}

// Parse and validate (name type) field specifications for a struct or ADT variant, expanding type aliases.
func xanParseFieldSpecs(fs any, tmap any, normAmap any, tpSet any, ctx any, seen any, acc any) any {
	if (fs == nil) {
		return alCons(true, reverse(acc))
	} else {
		f := alHead(fs)
		if (!(pairp(f) && (xanProperListLen(f) == 2) && alTruthy(xanNameSymP(alHead(f))))) {
			return xanErrCat("Malformed field spec in ", ctx)
		} else {
			fnm := alHead(f)
			fty := alHead(alTail(f))
			if alHas(seen, fnm) {
				return alCons(nil, alCat("Duplicate field '", alStr(fnm), "' in ", ctx))
			} else {
				return xanLetOk(
					(ef(xanT12ResolveFieldType(fty, tmap, normAmap, tpSet, ctx)))(),
					xanParseFieldSpecs(
						alTail(fs),
						tmap,
						normAmap,
						tpSet,
						ctx,
						alPut(seen, fnm, true),
						alCons(alCons(fnm, ef), acc),
					),
				)
			}
		}
	}
}

// Parse ADT variant declarations, checking uniqueness, builtin shadowing, and alias-expanded field types.
func xanParseDataVariants(dname any, vs any, tmap any, normAmap any, tpSet any, vmap any, acc any) any {
	if (vs == nil) {
		return alCons(true, alCons(reverse(acc), vmap))
	} else {
		v := alHead(vs)
		if alTruthy(xanNameSymP(v)) {
			if alTruthy(xanReservedOpP(v)) {
				return alCons(nil, alCat("Data variant cannot shadow builtin '", alStr(v), "'"))
			} else if alHas(vmap, v) {
				return alCons(nil, alCat("Duplicate data variant '", alStr(v), "'"))
			} else {
				vrec := []any{dname, v, nil}
				return xanParseDataVariants(
					dname,
					alTail(vs),
					tmap,
					normAmap,
					tpSet,
					alPut(vmap, v, vrec),
					alCons(alCons(v, nil), acc),
				)
			}
		} else if (pairp(v) &&
			alTruthy(xanProperListP(v)) &&
			symbolp(alHead(v)) &&
			(!(alHead(v) == nil)) &&
			(!(alEq(alHead(v), true)))) {
			vn := alHead(v)
			if alTruthy(xanReservedOpP(vn)) {
				return alCons(nil, alCat("Data variant cannot shadow builtin '", alStr(vn), "'"))
			} else if alHas(vmap, vn) {
				return alCons(nil, alCat("Duplicate data variant '", alStr(vn), "'"))
			} else {
				return xanLetOk(
					(fr(
						xanParseFieldSpecs(
							alTail(v),
							tmap,
							normAmap,
							tpSet,
							alCat("variant ", alStr(vn)),
							map[any]any{},
							nil,
						),
					))(),
					func() any {
						vrec := []any{dname, vn, fr}
						return xanParseDataVariants(
							dname,
							alTail(vs),
							tmap,
							normAmap,
							tpSet,
							alPut(vmap, vn, vrec),
							alCons(alCons(vn, fr), acc),
						)
					}(),
				)
			}
		} else {
			return xanErrCat("Malformed variant in data ", alStr(dname))
		}
	}
}

// Detect cyclic struct definitions (struct A -> struct B -> struct A), respecting bound type parameters and __xan_nom refs.
func xanTypeStructRefs(ty any, smap any, tpSet any, acc any) any {
	if symbolp(ty) {
		if (((tpSet == nil) || (!(alHas(tpSet, ty)))) && alHas(smap, ty)) {
			return alCons(ty, acc)
		} else {
			return acc
		}
	} else if (pairp(ty) && alTruthy(xanProperListP(ty))) {
		hd := alHead(ty)
		if alEq(hd, alSym("__xan_ref")) {
			return xanTypeStructRefs(xanT12FtyBase(ty), smap, tpSet, acc)
		} else if (symbolp(hd) && (alEq(hd, alSym("__xan_nom")) || alEqual(stringDowncase(alStr(hd)), "struct"))) {
			return xanTypeStructRefsList(alTail(ty), smap, nil, acc)
		} else if (symbolp(hd) &&
			alEqual(stringDowncase(alStr(hd)), "fn") &&
			((xanProperListLen(ty) == 3) || (xanProperListLen(ty) == 4)) &&
			alTruthy(xanProperListP(alHead(alTail(ty))))) {
			return xanTypeStructRefs(
				nth(2, ty),
				smap,
				tpSet,
				xanTypeStructRefsList(alHead(alTail(ty)), smap, tpSet, acc),
			)
		} else {
			acc1 := func() any { if (symbolp(hd) && alHas(smap, hd)) { return alCons(hd, acc) }; return acc }()
			return xanTypeStructRefsList(alTail(ty), smap, tpSet, acc1)
		}
	} else {
		return acc
	}
}

// Collect struct names referenced across a list of type expressions for cycle detection.
func xanTypeStructRefsList(xs any, smap any, tpSet any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xanTypeStructRefsList(alTail(xs), smap, tpSet, xanTypeStructRefs(alHead(xs), smap, tpSet, acc))
	}
}

// Collect all struct names referenced in a struct's field types.
func xanStructFieldsRefs(fields any, smap any, tpSet any, acc any) any {
	if (fields == nil) {
		return acc
	} else {
		return xanStructFieldsRefs(
			alTail(fields),
			smap,
			tpSet,
			xanTypeStructRefs(alTail(alHead(fields)), smap, tpSet, acc),
		)
	}
}

// DFS cycle detector rejecting mutually recursive or self-referential struct definitions.
func xanCheckStructCycleDfs(sn any, smap any, visiting any, visited any) any {
	if alHas(visiting, sn) {
		return alCons(nil, alCat("Cyclic struct definition involving '", alStr(sn), "'"))
	} else if alHas(visited, sn) {
		return alCons(true, visited)
	} else {
		srec := alGet(smap, sn)
		tpSet := xanModBindSyms(alAt(srec, 0), map[any]any{})
		refs := xanStructFieldsRefs(alAt(srec, 1), smap, tpSet, nil)
		return xanCheckStructCycleRefs(refs, smap, alPut(visiting, sn, true), visited, sn)
	}
}

// Traverse outgoing struct-type reference edges during struct cycle DFS.
func xanCheckStructCycleRefs(refs any, smap any, visiting any, visited any, cur any) any {
	if (refs == nil) {
		return alCons(true, alPut(visited, cur, true))
	} else {
		return xanLetOk(
			(r(xanCheckStructCycleDfs(alHead(refs), smap, visiting, visited)))(),
			xanCheckStructCycleRefs(alTail(refs), smap, visiting, r, cur),
		)
	}
}

// Verify that no struct definition in the program participates in a value-type cycle.
func xanCheckAllStructCycles(snames any, smap any, visited any) any {
	if (snames == nil) {
		return alCons(true, nil)
	} else {
		return xanLetOk(
			(r(xanCheckStructCycleDfs(alHead(snames), smap, map[any]any{}, visited)))(),
			xanCheckAllStructCycles(alTail(snames), smap, r),
		)
	}
}

// Parse a single trailing &rest parameter (bare xs, typed (xs (list T)), or refined (xs (list T) pred)) for def/defun.
func xanParseRestParam(tail any, tmap any, normAmap any, tpSet any, epSet any, ctx any, seen any, names any, types any, hasT any, reqs any) any {
	if ((tail == nil) || (!pairp(tail)) || (!(alTail(tail) == nil))) {
		return alCons(nil, alCat("Malformed &rest parameter in ", ctx, ": expected exactly one trailing parameter"))
	} else {
		p := alHead(tail)
		if symbolp(p) {
			if ((p == nil) || alEq(p, true) || alTruthy(xanRestKwP(p))) {
				return xanErrCat("Invalid &rest parameter name in ", ctx)
			} else if alHas(seen, p) {
				return alCons(nil, alCat("Duplicate parameter '", alStr(p), "' in ", ctx))
			} else {
				return alCons(true, []any{reverse(alCons(p, names)), reverse(alCons(nil, types)), hasT, reverse(reqs), true})
			}
		} else if (pairp(p) &&
			((xanProperListLen(p) == 2) || (xanProperListLen(p) == 3)) &&
			alTruthy(xanNameSymP(alHead(p))) &&
			(!alTruthy(xanRestKwP(alHead(p))))) {
			pn := alHead(p)
			pt := alHead(alTail(p))
			if alHas(seen, pn) {
				return alCons(nil, alCat("Duplicate parameter '", alStr(pn), "' in ", ctx))
			} else {
				return xanLetOk(
					(ept(xanResolveTypeExpr(pt, tmap, normAmap, tpSet, epSet, ctx)))(),
					func() any {
						if (!alTruthy(xanRestTypeValidP(ept))) {
							return alCons(nil, alCat("Invalid &rest parameter type for '", alStr(pn), "' in ", ctx, ": expected list or (list T), got ", alStr(ept)))
						} else {
							nreqs := func() any { if (xanProperListLen(p) == 3) { return alCons(nth(2, p), reqs) }; return reqs }()
							return alCons(true, []any{reverse(alCons(pn, names)), reverse(alCons(ept, types)), true, reverse(nreqs), true})
						}
					}(),
				)
			}
		} else {
			return xanErrCat("Malformed &rest parameter spec in ", ctx)
		}
	}
}

// Parse parameters (with optional inline type, inline refinement, and trailing &rest), expanding type aliases.
// Returns (cons t (vec pnames ptypes has-typed inline-reqs has-rest))
func xanParseParams(ps any, tmap any, normAmap any, tpSet any, epSet any, ctx any, seen any, names any, types any, hasT any, reqs any) any {
	if (ps == nil) {
		return alCons(true, []any{reverse(names), reverse(types), hasT, reverse(reqs), nil})
	} else if (!pairp(ps)) {
		return xanErrCat("Malformed parameter list in ", ctx)
	} else {
		p := alHead(ps)
		if alTruthy(xanRestKwP(p)) {
			return xanParseRestParam(alTail(ps), tmap, normAmap, tpSet, epSet, ctx, seen, names, types, hasT, reqs)
		} else if symbolp(p) {
			if ((p == nil) || alEq(p, true)) {
				return xanErrCat("Invalid parameter name in ", ctx)
			} else if alHas(seen, p) {
				return alCons(nil, alCat("Duplicate parameter '", alStr(p), "' in ", ctx))
			} else {
				return xanParseParams(
					alTail(ps),
					tmap,
					normAmap,
					tpSet,
					epSet,
					ctx,
					alPut(seen, p, true),
					alCons(p, names),
					alCons(nil, types),
					hasT,
					reqs,
				)
			}
		} else if (pairp(p) &&
			((xanProperListLen(p) == 2) || (xanProperListLen(p) == 3)) &&
			alTruthy(xanNameSymP(alHead(p))) &&
			(!alTruthy(xanRestKwP(alHead(p))))) {
			pn := alHead(p)
			pt := alHead(alTail(p))
			if alHas(seen, pn) {
				return alCons(nil, alCat("Duplicate parameter '", alStr(pn), "' in ", ctx))
			} else {
				return xanLetOk(
					(ept(xanResolveParamTypeExpr(pt, tmap, normAmap, tpSet, epSet, ctx)))(),
					func() any {
						nreqs := func() any { if (xanProperListLen(p) == 3) { return alCons(nth(2, p), reqs) }; return reqs }()
						return xanParseParams(
							alTail(ps),
							tmap,
							normAmap,
							tpSet,
							epSet,
							ctx,
							alPut(seen, pn, true),
							alCons(pn, names),
							alCons(ept, types),
							true,
							nreqs,
						)
					}(),
				)
			}
		} else {
			return xanErrCat("Malformed parameter spec in ", ctx)
		}
	}
}

// Resolve annotations now, retaining them on binders for the symbolic RHS check.
func xanNormLetBinds(binds any, tmap any, normAmap any, tpSet any, epSet any, ctx any, acc any) any {
	if (binds == nil) {
		return alCons(true, reverse(acc))
	} else if (!pairp(binds)) {
		return xanErrCat("Malformed let bindings in ", ctx)
	} else {
		b := alHead(binds)
		lp := func() any { if (pairp(b) && (xanProperListLen(b) == 2)) { return xanLetLhsParts(alHead(b)) }; return nil }()
		if (lp == nil) {
			return xanErrCat("Malformed let binding in ", ctx)
		} else {
			return xanLetOk(
				(nlhs(
					func() any {
						if symbolp(alHead(b)) {
							return alCons(true, alHead(lp))
						} else {
							return xanLetOk(
								(ty(xanResolveTypeExpr(alTail(lp), tmap, normAmap, tpSet, epSet, ctx)))(),
								alCons(true, []any{alHead(lp), ty}),
							)
						}
					}(),
				))(nrhs(xanNormLetExpr(alHead(alTail(b)), tmap, normAmap, tpSet, epSet, ctx))),
				xanNormLetBinds(
					alTail(binds),
					tmap,
					normAmap,
					tpSet,
					epSet,
					ctx,
					alCons([]any{nlhs, nrhs}, acc),
				),
			)
		}
	}
}

// Resolve annotations on typed let/let*/par-let bindings across a list of expressions.
func xanNormLetList(xs any, tmap any, normAmap any, tpSet any, epSet any, ctx any, acc any) any {
	if (xs == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xanLetOk(
			(r(xanNormLetExpr(alHead(xs), tmap, normAmap, tpSet, epSet, ctx)))(),
			xanNormLetList(alTail(xs), tmap, normAmap, tpSet, epSet, ctx, alCons(r, acc)),
		)
	}
}

// Resolve annotations on typed let bindings inside cond clauses.
func xanNormLetCond(cls any, tmap any, normAmap any, tpSet any, epSet any, ctx any, acc any) any {
	if (cls == nil) {
		return alCons(true, reverse(acc))
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xanProperListP(cl))) {
			return xanLetOk(
				(r(xanNormLetList(cl, tmap, normAmap, tpSet, epSet, ctx, nil)))(),
				xanNormLetCond(alTail(cls), tmap, normAmap, tpSet, epSet, ctx, alCons(r, acc)),
			)
		} else {
			return xanNormLetCond(alTail(cls), tmap, normAmap, tpSet, epSet, ctx, alCons(cl, acc))
		}
	}
}

// Resolve annotations on typed let bindings inside case clause bodies while preserving literal keys.
func xanNormLetCase(cls any, tmap any, normAmap any, tpSet any, epSet any, ctx any, acc any) any {
	if (cls == nil) {
		return alCons(true, reverse(acc))
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xanProperListP(cl)) && pairp(alTail(cl))) {
			return xanLetOk(
				(r(xanNormLetList(alTail(cl), tmap, normAmap, tpSet, epSet, ctx, nil)))(),
				xanNormLetCase(
					alTail(cls),
					tmap,
					normAmap,
					tpSet,
					epSet,
					ctx,
					alCons(alCons(alHead(cl), r), acc),
				),
			)
		} else {
			return xanNormLetCase(alTail(cls), tmap, normAmap, tpSet, epSet, ctx, alCons(cl, acc))
		}
	}
}

// Resolve annotations on typed let bindings inside match :when guards and clause bodies while preserving patterns.
func xanNormLetMatch(cls any, tmap any, normAmap any, tpSet any, epSet any, ctx any, acc any) any {
	if (cls == nil) {
		return alCons(true, reverse(acc))
	} else {
		cl := alHead(cls)
		sr := xanSplitMatchClause(cl)
		if (alAt(sr, 0) == nil) {
			return xanNormLetMatch(alTail(cls), tmap, normAmap, tpSet, epSet, ctx, alCons(cl, acc))
		} else {
			return xanLetOk(
				(ng(func() any { if alTruthy(alAt(sr, 2)) { return xanNormLetExpr(alAt(sr, 3), tmap, normAmap, tpSet, epSet, ctx) }; return alCons(true, nil) }()))(nb(xanNormLetList(alAt(sr, 4), tmap, normAmap, tpSet, epSet, ctx, nil))),
				func() any {
					ncl := func() any { if alTruthy(alAt(sr, 2)) { return alCons(alAt(sr, 1), alCons(alSym(":when"), alCons(ng, nb))) }; return alCons(alAt(sr, 1), nb) }()
					return xanNormLetMatch(alTail(cls), tmap, normAmap, tpSet, epSet, ctx, alCons(ncl, acc))
				}(),
			)
		}
	}
}

// Recursively resolve typed let/let*/par-let binding annotations in an expression, skipping quotes/patterns.
func xanNormLetExpr(expr any, tmap any, normAmap any, tpSet any, epSet any, ctx any) any {
	if (!(pairp(expr) && alTruthy(xanProperListP(expr)))) {
		return alCons(true, expr)
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (!symbolp(hd)) {
			return xanNormLetList(expr, tmap, normAmap, tpSet, epSet, ctx, nil)
		} else if (alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit")) || alEq(hd, alSym("__xan_float"))) {
			return alCons(true, expr)
		} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("par-let")) || alEq(hd, alSym("let*"))) &&
			pairp(args)) {
			return xanLetOk(
				(nb(xanNormLetBinds(alHead(args), tmap, normAmap, tpSet, epSet, ctx, nil)))(nbody(xanNormLetList(alTail(args), tmap, normAmap, tpSet, epSet, ctx, nil))),
				alCons(true, alCons(hd, alCons(nb, nbody))),
			)
		} else if ((alEq(hd, alSym("bind")) || alEq(hd, alSym("mv-let"))) && pairp(args) && pairp(alTail(args))) {
			return xanLetOk(
				(np(xanNormLetExpr(alHead(alTail(args)), tmap, normAmap, tpSet, epSet, ctx)))(nbody(xanNormLetList(alTail(alTail(args)), tmap, normAmap, tpSet, epSet, ctx, nil))),
				alCons(true, alCons(hd, alCons(alHead(args), alCons(np, nbody)))),
			)
		} else if (alEq(hd, alSym("cond")) && pairp(args)) {
			return xanLetOk(
				(nc(xanNormLetCond(args, tmap, normAmap, tpSet, epSet, ctx, nil)))(),
				alCons(true, alCons(hd, nc)),
			)
		} else if (alEq(hd, alSym("case")) && pairp(args)) {
			return xanLetOk(
				(ns(xanNormLetExpr(alHead(args), tmap, normAmap, tpSet, epSet, ctx)))(nc(xanNormLetCase(alTail(args), tmap, normAmap, tpSet, epSet, ctx, nil))),
				alCons(true, alCons(hd, alCons(ns, nc))),
			)
		} else if (alEq(hd, alSym("match")) && pairp(args)) {
			return xanLetOk(
				(ns(xanNormLetExpr(alHead(args), tmap, normAmap, tpSet, epSet, ctx)))(nc(xanNormLetMatch(alTail(args), tmap, normAmap, tpSet, epSet, ctx, nil))),
				alCons(true, alCons(hd, alCons(ns, nc))),
			)
		} else if (alEq(hd, alSym("lambda")) && pairp(args)) {
			if (pairp(alTail(args)) &&
				alTruthy(xanArrowSymP(alHead(alTail(args)))) &&
				pairp(alTail(alTail(args)))) {
				return xanLetOk(
					(nbody(xanNormLetList(alTail(alTail(alTail(args))), tmap, normAmap, tpSet, epSet, ctx, nil)))(),
					alCons(true, alCons(hd, alCons(alHead(args), alCons(alHead(alTail(args)), alCons(nth(2, args), nbody))))),
				)
			} else {
				return xanLetOk(
					(nbody(xanNormLetList(alTail(args), tmap, normAmap, tpSet, epSet, ctx, nil)))(),
					alCons(true, alCons(hd, alCons(alHead(args), nbody))),
				)
			}
		} else {
			return xanLetOk(
				(na(xanNormLetList(args, tmap, normAmap, tpSet, epSet, ctx, nil)))(),
				alCons(true, alCons(hd, na)),
			)
		}
	}
}

// Parse contract clauses (requires / ensures / decreases) before function body
func xanParseClauses(rest any, reqs any, ens any, decs any) any {
	if (rest == nil) {
		return []any{reverse(reqs), reverse(ens), reverse(decs), nil}
	} else {
		f := alHead(rest)
		if (pairp(f) && alTruthy(xanProperListP(f)) && symbolp(alHead(f))) {
			if alEq(alHead(f), alSym("requires")) {
				return xanParseClauses(alTail(rest), xanRevAppend(alTail(f), reqs), ens, decs)
			} else if alEq(alHead(f), alSym("ensures")) {
				return xanParseClauses(alTail(rest), reqs, xanRevAppend(alTail(f), ens), decs)
			} else if alEq(alHead(f), alSym("decreases")) {
				return xanParseClauses(alTail(rest), reqs, ens, xanRevAppend(alTail(f), decs))
			} else {
				return []any{reverse(reqs), reverse(ens), reverse(decs), rest}
			}
		} else {
			return []any{reverse(reqs), reverse(ens), reverse(decs), rest}
		}
	}
}

// Explicit-stack mirror of the compiler's xa-ret-mentions-result-loop: does an unquoted `result` symbol occur
// anywhere in a form, call heads included (quote and __xa_vec_lit subforms skipped)?
func xanCcRetMentionsResultLoop(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if symbolp(e) {
			if alEqual(stringDowncase(alStr(e)), "result") {
				return true
			} else {
				return xanCcRetMentionsResultLoop(rem)
			}
		} else if pairp(e) {
			hd := alHead(e)
			if (symbolp(hd) &&
				(alEqual(stringDowncase(alStr(hd)), "quote") || alEqual(alStr(hd), "__xa_vec_lit"))) {
				return xanCcRetMentionsResultLoop(rem)
			} else {
				return xanCcRetMentionsResultLoop(alCons(alHead(e), alCons(alTail(e), rem)))
			}
		} else {
			return xanCcRetMentionsResultLoop(rem)
		}
	}
}

// Mirror of the compiler's xa-ret-pred-head-p (second return-spec item starts with a refinement predicate).
func xanCcRetPredHeadP(p0 any) any {
	return alAnd(
		pairp(p0),
		func() any {
			return alAnd(
				symbolp(alHead(p0)),
				func() any {
					return func() any {
						s := stringDowncase(alStr(alHead(p0)))
						return (alEqual(s, "=") ||
							alEqual(s, "<") ||
							alEqual(s, ">") ||
							alEqual(s, "<=") ||
							alEqual(s, ">=") ||
							alEqual(s, "fx=") ||
							alEqual(s, "fx<") ||
							alEqual(s, "fx>") ||
							alEqual(s, "fx<=") ||
							alEqual(s, "fx>=") ||
							alEqual(s, "f64=") ||
							alEqual(s, "f64<") ||
							alEqual(s, "f64>") ||
							alEqual(s, "and") ||
							alEqual(s, "or") ||
							alEqual(s, "not") ||
							alEqual(s, "eq") ||
							alEqual(s, "equal") ||
							alEqual(s, "null") ||
							alEqual(s, "pairp") ||
							alEqual(s, "vecp") ||
							alEqual(s, "pvecp") ||
							alEqual(s, "mapp") ||
							alEqual(s, "numberp") ||
							alEqual(s, "stringp") ||
							alEqual(s, "symbolp"))
					}()
				},
			)
		},
	)
}

// Decide exactly like the compiler's return splitter whether `(T0 P0)` is a refinement (type T0 plus runtime
// ensures P0), so no contract the compiler emits is dropped (e.g. `(list (fail result))`, V-03).
func xanCcRetSplitP(rawret any, tmap any, tpSet any, epSet any) any {
	if (!(pairp(rawret) && (xanProperListLen(rawret) == 2) && pairp(alHead(alTail(rawret))))) {
		return nil
	} else {
		t0 := alHead(rawret)
		p0 := alHead(alTail(rawret))
		ment := alAnd(
			(!(alHas(tpSet, alSym("result")))),
			func() any {
				return xanCcRetMentionsResultLoop([]any{p0})
			},
		)
		if (!symbolp(t0)) {
			return true
		} else {
			ts := stringDowncase(alStr(t0))
			if (alEqual(ts, "values") ||
				alEqual(ts, "fn") ||
				alEqual(ts, "struct") ||
				alEqual(ts, "?") ||
				alEqual(ts, "or") ||
				alEqual(ts, "tuple")) {
				return nil
			} else if ((!(tmap == nil)) && alHas(tmap, t0)) {
				if (xanTmapArity(tmap, t0) > 0) {
					return ment
				} else {
					return true
				}
			} else if (alEqual(ts, "list") ||
				alEqual(ts, "vec") ||
				alEqual(ts, "pvec") ||
				alEqual(ts, "!vec") ||
				alEqual(ts, "future") ||
				alEqual(ts, "pid")) {
				if ((!alTruthy(ment)) &&
					symbolp(alHead(p0)) &&
					alEqual(stringDowncase(alStr(alHead(p0))), "or") &&
					alTruthy(xanTypeExprP(p0, tmap, tpSet, epSet, nil))) {
					return nil
				} else {
					return alOr(ment, func() any { return xanCcRetPredHeadP(p0) })
				}
			} else if alTruthy(xanPackedVecBaseP(xanUnbangTypeStr(t0))) {
				return alOr(ment, func() any { return xanCcRetPredHeadP(p0) })
			} else {
				return true
			}
		}
	}
}

// Build the implicit length invariant contributed by a length-indexed vector type, or nil when the type carries
// no length or its element lanes are unmodelled floats (f32-vec/f64-vec stay fail-closed).
func xanTylenFact(ty any, subj any) any {
	if (!(pairp(ty) && alTruthy(xanProperListP(ty)) && symbolp(alHead(ty)))) {
		return nil
	} else {
		hd := alHead(ty)
		bs := xanUnbangTypeStr(hd)
		n := xanProperListLen(alTail(ty))
		if (alEqual(bs, "vec") && (n == 2) && alTruthy(xanTylenLitP(nth(2, ty)))) {
			return []any{alSym("="), []any{alSym("vec-len"), subj}, nth(2, ty)}
		} else if (alTruthy(xanPackedVecBaseP(bs)) && (n == 1) && alTruthy(xanTylenLitP(alHead(alTail(ty))))) {
			op := xanTylenLenOp(bs)
			if (op == nil) {
				return nil
			} else {
				return []any{alSym("="), []any{op, subj}, alHead(alTail(ty))}
			}
		} else {
			return nil
		}
	}
}

// Collect, in parameter order, the implicit length invariants a function's length-indexed parameter types assume.
func xanTylenParamFacts(names any, types any, acc any) any {
	if ((names == nil) || (types == nil)) {
		return reverse(acc)
	} else {
		f := xanTylenFact(alHead(types), alHead(names))
		return xanTylenParamFacts(
			alTail(names),
			alTail(types),
			func() any { if (f == nil) { return acc }; return alCons(f, acc) }(),
		)
	}
}

// Build the proof obligation a length-indexed return type adds, so the length is checked rather than assumed.
func xanTylenRetEns(ty any) any {
	f := xanTylenFact(ty, alSym("result"))
	if (f == nil) {
		return nil
	} else {
		return []any{f}
	}
}

// Parse a plain or polymorphic def/defun/def-/defun-local form ->
// (cons t (vec nm pnames ptypes ret-ty cap-mode cap-spec reqs ens decs body fn-tparams fn-eparams has-rest))
func xanParseDefun(f any, tmap any, normAmap any) any {
	if (xanProperListLen(f) < 4) {
		return alCons(nil, "Malformed def/defun form")
	} else {
		hdr := xanParseDefHeader(alHead(alTail(f)))
		ps := nth(2, f)
		if (hdr == nil) {
			return alCons(nil, "Invalid function header")
		} else if alTruthy(xanReservedOpP(alHead(hdr))) {
			return alCons(nil, alCat("Cannot redefine builtin/special op '", alStr(alHead(hdr)), "'"))
		} else if (!alTruthy(xanProperListP(ps))) {
			return xanErrCat("Malformed parameter list in ", alStr(alHead(hdr)))
		} else {
			nm := alHead(hdr)
			rawPs := alTail(hdr)
			return xanLetOk(
				(sp(xanSplitDefParams(rawPs, alCat("function ", alStr(nm)))))(),
				func() any {
					tps := alHead(sp)
					eps := alTail(sp)
					tpSet := xanModBindSyms(tps, map[any]any{})
					epSet := xanModBindSyms(eps, map[any]any{})
					return xanLetOk(
						(pv(xanParseParams(ps, tmap, normAmap, tpSet, epSet, alStr(nm), map[any]any{}, nil, nil, nil, nil)))(),
						func() any {
							pnames := alAt(pv, 0)
							ptypes := alAt(pv, 1)
							ireqs := alAt(pv, 3)
							hasRest := alAt(pv, 4)
							rest0 := alTail(alTail(alTail(f)))
							hasRet := alAnd(
								pairp(rest0),
								func() any {
									return alAnd(xanArrowSymP(alHead(rest0)), func() any { return pairp(alTail(rest0)) })
								},
							)
							retSpec := func() any { if alTruthy(hasRet) { return alHead(alTail(rest0)) }; return nil }()
							retIsRef := alAnd(hasRet, func() any { return xanCcRetSplitP(retSpec, tmap, tpSet, epSet) })
							rawRetTy := func() any { if alTruthy(hasRet) { return func() any { if alTruthy(retIsRef) { return alHead(retSpec) }; return retSpec }() }; return nil }()
							iens := func() any { if alTruthy(retIsRef) { return []any{alHead(alTail(retSpec))} }; return nil }()
							return xanLetOk(
								(_amb(func() any { if (alTruthy(retIsRef) && alTruthy(xanTypeExprP(retSpec, tmap, tpSet, epSet, true))) { return alCons(nil, alCat("Ambiguous return spec in ", alStr(nm), ": the compiler treats it as a refinement because it mentions `result`", " (rename the `result`/`Result` type or alias)")) }; return alCons(true, nil) }()))(
									retTy(
										func() any {
											if alTruthy(hasRet) {
												return xanResolveDefRetTypeExpr(
													rawRetTy,
													tmap,
													normAmap,
													tpSet,
													epSet,
													alCat("return type of ", alStr(nm)),
												)
											} else {
												return alCons(true, nil)
											}
										}(),
									),
								),
								func() any {
									rest1 := func() any { if alTruthy(hasRet) { return alTail(alTail(rest0)) }; return rest0 }()
									hasCap := alAnd(
										pairp(rest1),
										func() any {
											return alAnd(xanCapFormP(alHead(rest1)), func() any { return pairp(alTail(rest1)) })
										},
									)
									cinfo := func() any { if alTruthy(hasCap) { return xanParseFnCapSpec(alHead(rest1), epSet) }; return []any{alSym("pure"), nil, ""} }()
									if (!(alAt(cinfo, 1) == nil)) {
										return alCons(nil, alAt(cinfo, 1))
									} else {
										return xanLetOk(
											(vlr(xanT12VlenSigFacts(pnames, ptypes, retTy, tps, alStr(nm))))(
												rfp(xanT12RefineParamFactsIn(ps, normAmap, tpSet, alStr(nm), nil)),
												rfr(xanT12RefineRetEnsIn(rawRetTy, normAmap, tpSet, alStr(nm))),
											),
											func() any {
												rest2 := func() any { if alTruthy(hasCap) { return alTail(rest1) }; return rest1 }()
												pureP := alEq(alAt(cinfo, 0), alSym("pure"))
												lreqs := func() any { if alTruthy(pureP) { return xanAppendFast(xanT12ImplicitParamFacts(pnames, ptypes), xanAppendFast(alHead(vlr), rfp)) }; return nil }()
												lens := xanAppendFast(
													func() any { if alTruthy(pureP) { return xanAppendFast(xanT12ImplicitRetEns(retTy), alTail(vlr)) }; return nil }(),
													rfr,
												)
												clv := xanParseClauses(
													rest2,
													reverse(xanAppendFast(lreqs, ireqs)),
													reverse(xanAppendFast(iens, lens)),
													nil,
												)
												reqs := alAt(clv, 0)
												ens := alAt(clv, 1)
												decs := alAt(clv, 2)
												body := alAt(clv, 3)
												if (body == nil) {
													return alCons(nil, alCat("Empty function body in ", alStr(nm)))
												} else {
													return xanLetOk(
														(reqs1(xanNormLetList(reqs, tmap, normAmap, tpSet, epSet, alStr(nm), nil)))(
															ens1(xanNormLetList(ens, tmap, normAmap, tpSet, epSet, alStr(nm), nil)),
															decs1(xanNormLetList(decs, tmap, normAmap, tpSet, epSet, alStr(nm), nil)),
															body1(xanNormLetList(body, tmap, normAmap, tpSet, epSet, alStr(nm), nil)),
														),
														alCons(true, []any{
															nm,
															pnames,
															ptypes,
															retTy,
															alAt(cinfo, 0),
															alAt(cinfo, 2),
															reqs1,
															ens1,
															decs1,
															body1,
															tps,
															eps,
															hasRest,
														}),
													)
												}
											}(),
										)
									}
								}(),
							)
						}(),
					)
				}(),
			)
		}
	}
}

// Collect all declarations: structs, datas, defuns, laws
// Returns (cons t (vec smap snames dmap vmap defuns dmap-fns laws effects allowed))
// Generate module-flattened constructor aliases (mod__make-S) when a struct name contains '__'.
func xanStructMakeSymsLoop(nstr any, i any, n any, acc any) any {
	if (alWrap((i + 1)) >= n) {
		return acc
	} else if ((alAt(nstr, i) == 95) && (alAt(nstr, alWrap((i + 1))) == 95)) {
		cand := alSym(alCat(alSub(nstr, 0, i), "__make-", alSub(nstr, alWrap((i + 2)), n)))
		return xanStructMakeSymsLoop(nstr, alWrap((i + 1)), n, alCons(cand, acc))
	} else {
		return xanStructMakeSymsLoop(nstr, alWrap((i + 1)), n, acc)
	}
}

// Return all valid make-S constructor symbol spellings for a struct (plain and module-flattened).
func xanStructMakeSyms(sn any) any {
	nstr := stringDowncase(alStr(sn))
	mk1 := alSym(alCat("make-", nstr))
	return alCons(mk1, xanStructMakeSymsLoop(nstr, 0, alLen(nstr), nil))
}

// Collect generated accessor (S-f) and functional updater (S-with-f) symbols for a struct's fields.
func xanStructFieldOpSyms(nstr any, fields any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else {
		fn := stringDowncase(alStr(alHead(alHead(fields))))
		return xanStructFieldOpSyms(
			nstr,
			alTail(fields),
			alCons(alSym(alCat(nstr, "-with-", fn)), alCons(alSym(alCat(nstr, "-", fn)), acc)),
		)
	}
}

// Collect all auto-generated predicate, constructor, accessor, and updater symbols for a struct.
func xanStructOpSyms(sn any, fields any) any {
	nstr := stringDowncase(alStr(sn))
	mks := xanStructMakeSyms(sn)
	pr := alSym(alCat(nstr, "-p"))
	return xanAppendFast(alCons(pr, mks), xanStructFieldOpSyms(nstr, fields, nil))
}

// Collect generated field accessor (V-f) symbols for one ADT variant.
func xanDataVarFieldOpSyms(vstr any, fspecs any, acc any) any {
	if (fspecs == nil) {
		return reverse(acc)
	} else {
		fn := stringDowncase(alStr(alHead(alHead(fspecs))))
		return xanDataVarFieldOpSyms(vstr, alTail(fspecs), alCons(alSym(alCat(vstr, "-", fn)), acc))
	}
}

// Collect constructor, predicate, and field-accessor symbols for all variants of an ADT.
func xanDataVarOpSyms(vars any, acc any) any {
	if (vars == nil) {
		return acc
	} else {
		v := alHead(vars)
		vn := alHead(v)
		vstr := stringDowncase(alStr(vn))
		fops := xanDataVarFieldOpSyms(vstr, alTail(v), nil)
		return xanDataVarOpSyms(
			alTail(vars),
			xanAppendFast(acc, alCons(vn, alCons(alSym(alCat(vstr, "-p")), fops))),
		)
	}
}

// Collect all auto-generated predicate, constructor, and accessor symbols for a data declaration.
func xanDataOpSyms(dname any, vars any) any {
	return alCons(alSym(alCat(stringDowncase(alStr(dname)), "-p")), xanDataVarOpSyms(vars, nil))
}

// Reserve generated struct/ADT operator symbols, failing closed on builtin or user-definition collisions.
func xanClaimOpSyms(ops any, used any, allowed any, ctx any) any {
	if (ops == nil) {
		return alCons(true, alCons(used, allowed))
	} else {
		op := alHead(ops)
		if alTruthy(xanReservedOpP(op)) {
			return alCons(nil, alCat("Name collision in ", ctx, ": generated op '", alStr(op), "' collides with reserved/builtin op"))
		} else if alHas(used, op) {
			return alCons(nil, alCat("Name collision in ", ctx, ": generated op '", alStr(op), "' collides with existing definition"))
		} else {
			return xanClaimOpSyms(alTail(ops), alPut(used, op, true), alPut(allowed, op, true), ctx)
		}
	}
}

// Collect and validate all top-level struct, data, type, defun, and law declarations and check struct acyclicity.
func xanCollectDecls(forms any, tmap any, normAmap any, smap any, snames any, dmap any, vmap any, defuns any, fnmap any, laws any, effects any, allowed any, used any) any {
	if (forms == nil) {
		return xanLetOk(
			(cr(xanCheckAllStructCycles(reverse(snames), smap, map[any]any{})))(),
			alCons(true, []any{
				smap,
				reverse(snames),
				dmap,
				vmap,
				reverse(defuns),
				fnmap,
				reverse(laws),
				effects,
				allowed,
			}),
		)
	} else {
		f := alHead(forms)
		if ((!pairp(f)) || (!alTruthy(xanProperListP(f))) || (!symbolp(alHead(f)))) {
			return alCons(nil, "Unsupported non-list top-level form in verified program")
		} else {
			hd := alHead(f)
			if (alEq(hd, alSym("struct")) || alEq(hd, alSym("defstruct"))) {
				hdr := xanParseTypeHeader(alHead(alTail(f)))
				sn := alHead(hdr)
				tps := alTail(hdr)
				tchk := xanValidateTparams(tps, alCat("struct ", alStr(sn)))
				if (alHas(smap, sn) || alHas(dmap, sn)) {
					return alCons(nil, alCat("Duplicate type definition '", alStr(sn), "'"))
				} else if (alHead(tchk) == nil) {
					return tchk
				} else {
					tpSet := xanModBindSyms(tps, map[any]any{})
					return xanLetOk(
						(fr(
							xanParseFieldSpecs(
								alTail(alTail(f)),
								tmap,
								normAmap,
								tpSet,
								alCat("struct ", alStr(sn)),
								map[any]any{},
								nil,
							),
						))(cl(xanClaimOpSyms(xanStructOpSyms(sn, fr), used, allowed, alCat("struct ", alStr(sn))))),
						func() any {
							srec := []any{tps, fr}
							return xanCollectDecls(
								alTail(forms),
								tmap,
								normAmap,
								alPut(smap, sn, srec),
								alCons(sn, snames),
								dmap,
								vmap,
								defuns,
								fnmap,
								laws,
								effects,
								alTail(cl),
								alHead(cl),
							)
						}(),
					)
				}
			} else if alEq(hd, alSym("data")) {
				hdr := xanParseTypeHeader(alHead(alTail(f)))
				dn := alHead(hdr)
				tps := alTail(hdr)
				tchk := xanValidateTparams(tps, alCat("data ", alStr(dn)))
				if (alHas(smap, dn) || alHas(dmap, dn)) {
					return alCons(nil, alCat("Duplicate type definition '", alStr(dn), "'"))
				} else if (alHead(tchk) == nil) {
					return tchk
				} else {
					tpSet := xanModBindSyms(tps, map[any]any{})
					return xanLetOk(
						(vr(xanParseDataVariants(dn, alTail(alTail(f)), tmap, normAmap, tpSet, vmap, nil)))(),
						func() any {
							vlist := alHead(vr)
							vmap1 := alTail(vr)
							drec := []any{tps, vlist}
							if (vlist == nil) {
								return alCons(nil, alCat("Data type '", alStr(dn), "' must have at least one variant"))
							} else {
								return xanLetOk(
									(cl(xanClaimOpSyms(xanDataOpSyms(dn, vlist), used, allowed, alCat("data ", alStr(dn)))))(),
									xanCollectDecls(
										alTail(forms),
										tmap,
										normAmap,
										smap,
										snames,
										alPut(dmap, dn, drec),
										vmap1,
										defuns,
										fnmap,
										laws,
										effects,
										alTail(cl),
										alHead(cl),
									),
								)
							}
						}(),
					)
				}
			} else if alEq(hd, alSym("type")) {
				return xanCollectDecls(
					alTail(forms),
					tmap,
					normAmap,
					smap,
					snames,
					dmap,
					vmap,
					defuns,
					fnmap,
					laws,
					effects,
					allowed,
					used,
				)
			} else if alTruthy(xanDefHeadP(hd)) {
				return xanLetOk(
					(d(xanParseDefun(f, tmap, normAmap)))(),
					func() any {
						nm := alAt(d, 0)
						capMode := alAt(d, 4)
						if (alHas(fnmap, nm) || alHas(used, nm)) {
							return alCons(nil, alCat("Name collision: function '", alStr(nm), "' collides with existing function or struct/data op"))
						} else if (alEq(capMode, alSym("effect")) &&
							((!(alAt(d, 6) == nil)) || (!(alAt(d, 7) == nil)) || (!(alAt(d, 8) == nil)))) {
							return alCons(nil, alCat("Verification error in ", alStr(nm), ": effectful function cannot have requires/ensures/decreases contracts"))
						} else {
							eff1 := func() any { if alEq(capMode, alSym("effect")) { return alPut(effects, nm, alAt(d, 5)) }; return effects }()
							all1 := func() any { if alEq(capMode, alSym("pure")) { return alPut(allowed, nm, true) }; return allowed }()
							return xanCollectDecls(
								alTail(forms),
								tmap,
								normAmap,
								smap,
								snames,
								dmap,
								vmap,
								alCons(d, defuns),
								alPut(fnmap, nm, d),
								laws,
								eff1,
								all1,
								alPut(used, nm, true),
							)
						}
					}(),
				)
			} else if (alEq(hd, alSym("law")) || alEq(hd, alSym("bidi-law")) || alEq(hd, alSym("verify-theorem"))) {
				if (!alTruthy(xanLawFormValidP(f))) {
					return alCons(nil, "Malformed law/verify-theorem form")
				} else {
					lctx := alCat("law ", alStr(alHead(alTail(f))))
					return xanLetOk(
						(vchk(xanCheckUniqueSyms(nth(2, f), map[any]any{}, lctx)))(
							nlhs(xanNormLetExpr(nth(3, f), tmap, normAmap, map[any]any{}, map[any]any{}, lctx)),
							nrhs(xanNormLetExpr(nth(4, f), tmap, normAmap, map[any]any{}, map[any]any{}, lctx)),
						),
						func() any {
							nf := []any{alHead(f), alHead(alTail(f)), nth(2, f), nlhs, nrhs}
							return xanCollectDecls(
								alTail(forms),
								tmap,
								normAmap,
								smap,
								snames,
								dmap,
								vmap,
								defuns,
								fnmap,
								alCons(nf, laws),
								effects,
								allowed,
								used,
							)
						}(),
					)
				}
			} else if (alEq(hd, alSym("export")) || alEq(hd, alSym("export-c"))) {
				return xanCollectDecls(
					alTail(forms),
					tmap,
					normAmap,
					smap,
					snames,
					dmap,
					vmap,
					defuns,
					fnmap,
					laws,
					effects,
					allowed,
					used,
				)
			} else if alEq(hd, alSym("extern-c")) {
				eff1 := func() any { if (pairp(alTail(f)) && symbolp(alHead(alTail(f)))) { return alPut(effects, alHead(alTail(f)), "!ffi") }; return effects }()
				return xanCollectDecls(
					alTail(forms),
					tmap,
					normAmap,
					smap,
					snames,
					dmap,
					vmap,
					defuns,
					fnmap,
					laws,
					eff1,
					allowed,
					used,
				)
			} else {
				return alCons(nil, alCat("Unsupported top-level form (", alStr(hd), ") in verified program"))
			}
		}
	}
}

// Static Purity + Lexical Shadowing + Duplicate Binder + Match Exhaustiveness Auditor
// Validate match pattern structure, arities, and (or ...) branch consistency while detecting duplicate binders.
func xanPatCollectVars(pat any, vmap any, smap any, seen any, ctx any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || stringp(pat)) {
		return alCons(true, seen)
	} else if symbolp(pat) {
		if (alEq(pat, alSym("_")) || (alHas(vmap, pat) && (alAt(alGet(vmap, pat), 2) == nil))) {
			return alCons(true, seen)
		} else if alHas(seen, pat) {
			return alCons(nil, alCat("Match error: duplicate pattern variable '", alStr(pat), "' in ", ctx))
		} else {
			return alCons(true, alPut(seen, pat, true))
		}
	} else if (pairp(pat) && alTruthy(xanProperListP(pat)) && symbolp(alHead(pat))) {
		hd := alHead(pat)
		if (alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit")) || alEq(hd, alSym("__xan_float"))) {
			return alCons(true, seen)
		} else if alTruthy(xanT18aPatHeadP(hd)) {
			return xanPatCollectVarsList(alTail(pat), vmap, smap, seen, ctx)
		} else if alEq(hd, alSym("or")) {
			if (alTail(pat) == nil) {
				return xanErrCat("Match error: empty (or) pattern in ", ctx)
			} else {
				return xanPatCheckOrAlts(alTail(pat), vmap, smap, seen, ctx, nil)
			}
		} else if alEq(hd, alSym("cons")) {
			if (!(xanProperListLen(alTail(pat)) == 2)) {
				return xanErrCat("Match error: cons pattern expects 2 args in ", ctx)
			} else {
				return xanPatCollectVarsList(alTail(pat), vmap, smap, seen, ctx)
			}
		} else if alHas(vmap, hd) {
			nf := xanProperListLen(alAt(alGet(vmap, hd), 2))
			if (!(xanProperListLen(alTail(pat)) == nf)) {
				return alCons(nil, alCat("Match error: variant '", alStr(hd), "' expects ", alStr(nf), " fields in ", ctx))
			} else {
				return xanPatCollectVarsList(alTail(pat), vmap, smap, seen, ctx)
			}
		} else if alHas(smap, hd) {
			nf := xanProperListLen(alAt(alGet(smap, hd), 1))
			if (!(xanProperListLen(alTail(pat)) == nf)) {
				return alCons(nil, alCat("Match error: struct '", alStr(hd), "' expects ", alStr(nf), " fields in ", ctx))
			} else {
				return xanPatCollectVarsList(alTail(pat), vmap, smap, seen, ctx)
			}
		} else {
			return alCons(nil, alCat("Match error: unknown pattern constructor '", alStr(hd), "' in ", ctx))
		}
	} else {
		return xanErrCat("Match error: invalid pattern in ", ctx)
	}
}

// Validate a sequence of nested match sub-patterns while accumulating bound variables.
func xanPatCollectVarsList(ps any, vmap any, smap any, seen any, ctx any) any {
	if (ps == nil) {
		return alCons(true, seen)
	} else {
		return xanLetOk(
			(r(xanPatCollectVars(alHead(ps), vmap, smap, seen, ctx)))(),
			xanPatCollectVarsList(alTail(ps), vmap, smap, r, ctx),
		)
	}
}

// Check that every key in a list is present in a comparison map.
func xanMapSameKeysLoop[K any, V any](ks []K, m2 map[K]V) bool {
	return xanListAllP(
		func(x any) any {
			return alHas(m2, x)
		},
		ks,
	)
}

// Extract the list of variables bound by a match pattern (excluding wildcards, literals, and nullary ADTs).
func xanPatVarList(pat any, vmap any, acc any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || stringp(pat)) {
		return acc
	} else if symbolp(pat) {
		if (alEq(pat, alSym("_")) || (alHas(vmap, pat) && (alAt(alGet(vmap, pat), 2) == nil))) {
			return acc
		} else {
			return alCons(pat, acc)
		}
	} else if (pairp(pat) && alTruthy(xanProperListP(pat)) && symbolp(alHead(pat))) {
		if (alEq(alHead(pat), alSym("quote")) ||
			alEq(alHead(pat), alSym("__xa_vec_lit")) ||
			alEq(alHead(pat), alSym("__xan_float"))) {
			return acc
		} else if alEq(alHead(pat), alSym("or")) {
			if pairp(alTail(pat)) {
				return xanPatVarList(alHead(alTail(pat)), vmap, acc)
			} else {
				return acc
			}
		} else {
			return xanPatVarListLoop(alTail(pat), vmap, acc)
		}
	} else {
		return acc
	}
}

// Collect pattern-bound variables across a list of sub-patterns.
func xanPatVarListLoop(ps any, vmap any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		return xanPatVarListLoop(alTail(ps), vmap, xanPatVarList(alHead(ps), vmap, acc))
	}
}

// Verify that every branch of an (or ...) pattern binds the exact same set of pattern variables.
func xanPatCheckOrAlts(alts any, vmap any, smap any, outerSeen any, ctx any, refInfo any) any {
	if (alts == nil) {
		return alCons(true, func() any { if (refInfo == nil) { return outerSeen }; return alTail(refInfo) }())
	} else {
		return xanLetOk(
			(r(xanPatCollectVars(alHead(alts), vmap, smap, outerSeen, ctx)))(),
			func() any {
				altVars := xanPatVarList(alHead(alts), vmap, nil)
				altMap := r
				if (refInfo == nil) {
					return xanPatCheckOrAlts(alTail(alts), vmap, smap, outerSeen, ctx, alCons(altVars, altMap))
				} else {
					refVars := alHead(refInfo)
					refMap := alTail(refInfo)
					if (alTruthy(xanMapSameKeysLoop(refVars, altMap)) && alTruthy(xanMapSameKeysLoop(altVars, refMap))) {
						return xanPatCheckOrAlts(alTail(alts), vmap, smap, outerSeen, ctx, refInfo)
					} else {
						return alCons(nil, alCat("Match error: (or ...) alternatives bind different variables in ", ctx))
					}
				}
			}(),
		)
	}
}

// Return true if a match pattern always succeeds (wildcard or a variable that is not a nullary ADT constructor).
func xanPatIrrefutableP(pat any, vmap any) any {
	if alEq(pat, alSym("_")) {
		return true
	} else if alEq(pat, alSym("__xt18a_end")) {
		return nil
	} else if alTruthy(xanNameSymP(pat)) {
		return (!(alHas(vmap, pat) && (alAt(alGet(vmap, pat), 2) == nil)))
	} else {
		return nil
	}
}

// Return the owning ADT name if a pattern matches a declared ADT constructor, else nil.
func xanPatAdtType(pat any, vmap any) any {
	if (symbolp(pat) && alHas(vmap, pat) && (alAt(alGet(vmap, pat), 2) == nil)) {
		return alAt(alGet(vmap, pat), 0)
	} else if (pairp(pat) &&
		alTruthy(xanProperListP(pat)) &&
		symbolp(alHead(pat)) &&
		alHas(vmap, alHead(pat))) {
		return alAt(alGet(vmap, alHead(pat)), 0)
	} else {
		return nil
	}
}

// Return the constructor name if a pattern unconditionally covers that variant (nullary or all-irrefutable subpats).
func xanPatTopCtorCovered(pat any, vmap any) any {
	if (symbolp(pat) && alHas(vmap, pat) && (alAt(alGet(vmap, pat), 2) == nil)) {
		return pat
	} else if (pairp(pat) &&
		alTruthy(xanProperListP(pat)) &&
		symbolp(alHead(pat)) &&
		alHas(vmap, alHead(pat))) {
		if alTruthy(xanAllIrrefPatsP(alTail(pat), vmap)) {
			return alHead(pat)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Check that every sub-pattern in a constructor pattern is irrefutable.
func xanAllIrrefPatsP(ps any, vmap any) any {
	if (ps == nil) {
		return true
	} else {
		return alAnd(
			xanPatIrrefutableP(alHead(ps), vmap),
			func() any {
				return xanAllIrrefPatsP(alTail(ps), vmap)
			},
		)
	}
}

// Distribute nested `(or ...)` patterns inside constructor arguments into a list of flat patterns (bounded by cap).
func xanDistPatOr(pat any, cap_2 any) any {
	if (cap_2 <= 0) {
		return []any{pat}
	} else if (pairp(pat) && alTruthy(xanProperListP(pat)) && alEq(alHead(pat), alSym("or"))) {
		return xanDistPatOrAlts(alTail(pat), cap_2, nil)
	} else if (pairp(pat) &&
		alTruthy(xanProperListP(pat)) &&
		symbolp(alHead(pat)) &&
		(!(alEq(alHead(pat), alSym("quote"))))) {
		argLists := xanDistPatArgs(alTail(pat), cap_2)
		return xanWrapCtorArgLists(alHead(pat), argLists, nil)
	} else {
		return []any{pat}
	}
}

// Flatten alternatives of an `(or ...)` pattern for nested exhaustiveness distribution.
func xanDistPatOrAlts(alts any, cap_2 any, acc any) any {
	if ((alts == nil) || (cap_2 <= 0)) {
		return reverse(acc)
	} else {
		xs := xanDistPatOr(alHead(alts), cap_2)
		n := xanProperListLen(xs)
		return xanDistPatOrAlts(alTail(alts), alWrap((cap_2 - n)), xanRevAppend(xs, acc))
	}
}

// Cartesian-expand constructor argument lists that may contain nested `(or ...)` patterns, bounded by cap.
func xanDistPatArgs(args any, cap_2 any) any {
	if (args == nil) {
		return []any{nil}
	} else {
		heads := xanDistPatOr(alHead(args), cap_2)
		tails := xanDistPatArgs(alTail(args), cap_2)
		return xanCartConsPats(heads, tails, cap_2, nil)
	}
}

// Prepend each head pattern onto every tail pattern list up to cap total combinations.
func xanCartConsPats(heads any, tails any, cap_2 any, acc any) any {
	if ((heads == nil) || (cap_2 <= 0)) {
		return reverse(acc)
	} else {
		row := xanConsEachTail(alHead(heads), tails, cap_2, nil)
		n := xanProperListLen(row)
		return xanCartConsPats(alTail(heads), tails, alWrap((cap_2 - n)), xanRevAppend(row, acc))
	}
}

// Prepend one head pattern onto each tail list up to cap entries.
func xanConsEachTail(h any, tails any, cap_2 any, acc any) any {
	if ((tails == nil) || (cap_2 <= 0)) {
		return reverse(acc)
	} else {
		return xanConsEachTail(h, alTail(tails), alWrap((cap_2 - 1)), alCons(alCons(h, alHead(tails)), acc))
	}
}

// Wrap each expanded constructor argument list back with its constructor head symbol.
func xanWrapCtorArgLists(hd any, argLists any, acc any) any {
	if (argLists == nil) {
		return reverse(acc)
	} else {
		return xanWrapCtorArgLists(hd, alTail(argLists), alCons(alCons(hd, alHead(argLists)), acc))
	}
}

// Push each distributed pattern as a coverage item into acc.
func xanPushOrItems(pats any, hasg any, fromOr any, acc any) any {
	if (pats == nil) {
		return acc
	} else {
		return xanPushOrItems(alTail(pats), hasg, fromOr, alCons([]any{alHead(pats), hasg, fromOr}, acc))
	}
}

// Flatten top-level and nested (or ...) match patterns into individual (pat has-guard from-or) coverage items.
func xanExpandOrItems(pat any, hasg any, fromOr any, acc any) any {
	if (pairp(pat) && alTruthy(xanProperListP(pat)) && alEq(alHead(pat), alSym("or"))) {
		return xanExpandOrAlts(alTail(pat), hasg, acc)
	} else {
		dpats := xanDistPatOr(pat, 64)
		return xanPushOrItems(dpats, hasg, alOr(fromOr, func() any { return (!(alTail(dpats) == nil)) }), acc)
	}
}

// Flatten each alternative of an (or ...) pattern into the coverage item list.
func xanExpandOrAlts(alts any, hasg any, acc any) any {
	if (alts == nil) {
		return acc
	} else {
		return xanExpandOrAlts(alTail(alts), hasg, xanExpandOrItems(alHead(alts), hasg, true, acc))
	}
}

// Expand all clauses of a match expression into a flat list of coverage items for exhaustiveness checking.
func xanExpandMatchClauses(cls any, acc any) any {
	if (cls == nil) {
		return alCons(true, reverse(acc))
	} else {
		sr := xanSplitMatchClause(alHead(cls))
		if (alAt(sr, 0) == nil) {
			return alCons(nil, "Match error: malformed match clause")
		} else {
			return xanExpandMatchClauses(
				alTail(cls),
				xanExpandOrItems(alAt(sr, 1), xanT18aRealGuardP(alAt(sr, 2), alAt(sr, 3)), nil, acc),
			)
		}
	}
}

// Return true if every variant of an ADT is present in the covered-variant map.
func xanAllVariantsCovP(vlist any, covMap any) any {
	if (vlist == nil) {
		return true
	} else if alHas(covMap, alHead(alHead(vlist))) {
		return xanAllVariantsCovP(alTail(vlist), covMap)
	} else {
		return nil
	}
}

// Return true if any pattern item in a match expression references an ADT constructor.
func xanItemsHasAdtP(items any, vmap any) any {
	if (items == nil) {
		return nil
	} else if (!(xanPatAdtType(alAt(alHead(items), 0), vmap) == nil)) {
		return true
	} else {
		return xanItemsHasAdtP(alTail(items), vmap)
	}
}

// Classify a literal match pattern as 'bool_true (t/'t), 'bool_false (nil/'nil), or nil.
func xanPatBoolLit(pat any) any {
	if alEq(pat, true) {
		return alSym("bool_true")
	} else if (pat == nil) {
		return alSym("bool_false")
	} else if (pairp(pat) && (xanProperListLen(pat) == 2) && alEq(alHead(pat), alSym("quote"))) {
		if alEq(alHead(alTail(pat)), true) {
			return alSym("bool_true")
		} else if (alHead(alTail(pat)) == nil) {
			return alSym("bool_false")
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Recursive nested-ADT exhaustiveness checker over unguarded pattern matrix
// Filter expanded match coverage items down to unguarded patterns for nested-ADT exhaustiveness analysis.
func xanUnguardedPats(items any, acc any) any {
	if (items == nil) {
		return reverse(acc)
	} else {
		it := alHead(items)
		if alTruthy(alAt(it, 1)) {
			return xanUnguardedPats(alTail(items), acc)
		} else {
			return xanUnguardedPats(alTail(items), alCons(alAt(it, 0), acc))
		}
	}
}

// Recursively verify whether a column of unguarded patterns exhausts an ADT (up to nesting depth 12).
func xanPatListExhaustiveP(pats any, dmap any, vmap any, depth any) any {
	if ((depth > 12) || (pats == nil)) {
		return nil
	} else if alTruthy(xanAnyIrrefInPatsP(pats, vmap, (depth == 0))) {
		return true
	} else {
		dname := xanFirstAdtInPats(pats, vmap)
		if ((dname == nil) || (!(alHas(dmap, dname)))) {
			return nil
		} else {
			return xanAllVariantsNestedCovP(alAt(alGet(dmap, dname), 1), pats, dmap, vmap, depth)
		}
	}
}

// Return true if any pattern in a column is irrefutable (or top-level t wildcard).
func xanAnyIrrefInPatsP(pats any, vmap any, allowTWild any) any {
	if (pats == nil) {
		return nil
	} else {
		p := alHead(pats)
		if (alTruthy(xanPatIrrefutableP(p, vmap)) || (alTruthy(allowTWild) && alEq(p, true))) {
			return true
		} else {
			return xanAnyIrrefInPatsP(alTail(pats), vmap, allowTWild)
		}
	}
}

// Find the first ADT type referenced in a pattern column to split nested exhaustiveness by constructor.
func xanFirstAdtInPats(pats any, vmap any) any {
	if (pats == nil) {
		return nil
	} else {
		a := xanPatAdtType(alHead(pats), vmap)
		if (!(a == nil)) {
			return a
		} else {
			return xanFirstAdtInPats(alTail(pats), vmap)
		}
	}
}

// Specialize a pattern column to the sub-pattern rows matching one ADT variant constructor.
func xanCollectCtorSubpats(vn any, nf any, pats any, acc any) any {
	if (pats == nil) {
		return reverse(acc)
	} else {
		p := alHead(pats)
		if ((nf == 0) && alEq(p, vn)) {
			return xanCollectCtorSubpats(vn, nf, alTail(pats), alCons(nil, acc))
		} else if (pairp(p) && alEq(alHead(p), vn) && (xanProperListLen(alTail(p)) == nf)) {
			return xanCollectCtorSubpats(vn, nf, alTail(pats), alCons(alTail(p), acc))
		} else {
			return xanCollectCtorSubpats(vn, nf, alTail(pats), acc)
		}
	}
}

// Specialize a multi-column pattern matrix on column-0 ADT constructor `vn` (arity `nf`).
func xanSpecRowsCtor(vn any, nf any, rows any, vmap any, acc any) any {
	if (rows == nil) {
		return reverse(acc)
	} else {
		row := alHead(rows)
		p0 := alHead(row)
		rest := alTail(row)
		if ((nf == 0) && alEq(p0, vn)) {
			return xanSpecRowsCtor(vn, nf, alTail(rows), vmap, alCons(rest, acc))
		} else if (pairp(p0) && alEq(alHead(p0), vn) && (xanProperListLen(alTail(p0)) == nf)) {
			return xanSpecRowsCtor(vn, nf, alTail(rows), vmap, alCons(xanAppendFast(alTail(p0), rest), acc))
		} else if alTruthy(xanPatIrrefutableP(p0, vmap)) {
			return xanSpecRowsCtor(
				vn,
				nf,
				alTail(rows),
				vmap,
				alCons(xanAppendFast(xanRepeatKind(nf, alSym("_"), nil), rest), acc),
			)
		} else {
			return xanSpecRowsCtor(vn, nf, alTail(rows), vmap, acc)
		}
	}
}

// Keep only matrix rows whose column-0 pattern is irrefutable, dropping column 0.
func xanFilterIrrefCol0(rows any, vmap any, acc any) any {
	if (rows == nil) {
		return reverse(acc)
	} else {
		row := alHead(rows)
		if alTruthy(xanPatIrrefutableP(alHead(row), vmap)) {
			return xanFilterIrrefCol0(alTail(rows), vmap, alCons(alTail(row), acc))
		} else {
			return xanFilterIrrefCol0(alTail(rows), vmap, acc)
		}
	}
}

// Verify that every variant of an ADT has an exhaustive specialized sub-pattern matrix.
func xanAllVariantsRowsCovP(vlist any, rows any, dmap any, vmap any, depth any) any {
	if (vlist == nil) {
		return true
	} else {
		v := alHead(vlist)
		vn := alHead(v)
		nf := xanProperListLen(alTail(v))
		srows := xanSpecRowsCtor(vn, nf, rows, vmap, nil)
		if alTruthy(xanSubpatRowsExhaustiveP(srows, dmap, vmap, alWrap((depth + 1)))) {
			return xanAllVariantsRowsCovP(alTail(vlist), rows, dmap, vmap, depth)
		} else {
			return nil
		}
	}
}

// Check whether specialized sub-pattern rows for one ADT constructor are exhaustive (supports multi-column nested ADTs).
func xanSubpatRowsExhaustiveP(rows any, dmap any, vmap any, depth any) any {
	if ((depth > 12) || (rows == nil)) {
		return nil
	} else if (alHead(rows) == nil) {
		return true
	} else if (alTail(alHead(rows)) == nil) {
		return xanPatListExhaustiveP(xanMapCar(rows, nil), dmap, vmap, alWrap((depth + 1)))
	} else if alTruthy(xanAnyAllIrrefRowP(rows, vmap)) {
		return true
	} else {
		col0 := xanMapCar(rows, nil)
		dname := xanFirstAdtInPats(col0, vmap)
		if ((!(dname == nil)) && alHas(dmap, dname)) {
			return xanAllVariantsRowsCovP(alAt(alGet(dmap, dname), 1), rows, dmap, vmap, depth)
		} else {
			return xanSubpatRowsExhaustiveP(xanFilterIrrefCol0(rows, vmap, nil), dmap, vmap, alWrap((depth + 1)))
		}
	}
}

// Extract the first element from each sub-pattern row for single-field nested ADT recursion.
func xanMapCar(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xanMapCar(alTail(xs), alCons(alHead(alHead(xs)), acc))
	}
}

// Check whether at least one multi-field constructor row has exclusively irrefutable field patterns.
func xanAnyAllIrrefRowP(rows any, vmap any) any {
	if (rows == nil) {
		return nil
	} else if alTruthy(xanAllIrrefPatsP(alHead(rows), vmap)) {
		return true
	} else {
		return xanAnyAllIrrefRowP(alTail(rows), vmap)
	}
}

// Verify that every variant of an ADT has exhaustive specialized sub-pattern rows.
func xanAllVariantsNestedCovP(vlist any, pats any, dmap any, vmap any, depth any) any {
	if (vlist == nil) {
		return true
	} else {
		v := alHead(vlist)
		vn := alHead(v)
		nf := xanProperListLen(alTail(v))
		rows := xanCollectCtorSubpats(vn, nf, pats, nil)
		if alTruthy(xanSubpatRowsExhaustiveP(rows, dmap, vmap, depth)) {
			return xanAllVariantsNestedCovP(alTail(vlist), pats, dmap, vmap, depth)
		} else {
			return nil
		}
	}
}

// Entrypoint for static match exhaustiveness auditing over ADT, Bool, and guarded match arms.
func xanCheckMatchExhaust(items any, hasAdt any, covWild any, ungBt any, ungBf any, sawGuard any, prevCov any, adtTy any, mixedAdt any, ungAdts any, onlyBool any, dmap any, vmap any, ctx any) any {
	return xanCheckMatchExhaustLoop(
		items,
		items,
		hasAdt,
		covWild,
		ungBt,
		ungBf,
		sawGuard,
		prevCov,
		adtTy,
		mixedAdt,
		ungAdts,
		onlyBool,
		dmap,
		vmap,
		ctx,
	)
}

// Walk expanded match items enforcing guard fallbacks, forbidding t in (or ...), and checking ADT/Bool coverage.
func xanCheckMatchExhaustLoop(allItems any, items any, hasAdt any, covWild any, ungBt any, ungBf any, sawGuard any, prevCov any, adtTy any, mixedAdt any, ungAdts any, onlyBool any, dmap any, vmap any, ctx any) any {
	if (items == nil) {
		adtCov := alAnd(
			(!(adtTy == nil)),
			func() any {
				return alAnd(
					(!alTruthy(mixedAdt)),
					func() any {
						return alAnd(
							alHas(dmap, adtTy),
							func() any {
								return alOr(
									xanAllVariantsCovP(alAt(alGet(dmap, adtTy), 1), ungAdts),
									func() any {
										return xanPatListExhaustiveP(xanUnguardedPats(allItems, nil), dmap, vmap, 0)
									},
								)
							},
						)
					},
				)
			},
		)
		boolCov := alAnd(onlyBool, func() any { return alAnd(ungBt, func() any { return ungBf }) })
		if (alTruthy(sawGuard) && (!alTruthy(covWild)) && (!alTruthy(adtCov)) && (!alTruthy(boolCov))) {
			return alCons(nil, alCat("Match error in ", ctx, ": non-exhaustive match (guarded arm requires unguarded fallback)"))
		} else if (alTruthy(hasAdt) && (!alTruthy(covWild)) && (!alTruthy(adtCov))) {
			return alCons(nil, alCat("Match error in ", ctx, ": non-exhaustive ADT match"))
		} else if (alTruthy(onlyBool) &&
			(alTruthy(ungBt) || alTruthy(ungBf)) &&
			(!alTruthy(covWild)) &&
			(!alTruthy(boolCov))) {
			return alCons(nil, alCat("Match error in ", ctx, ": non-exhaustive Bool match"))
		} else {
			return alCons(true, nil)
		}
	} else {
		it := alHead(items)
		pat := alAt(it, 0)
		hasg := alAt(it, 1)
		fromOr := alAt(it, 2)
		isOrTe := alAnd(fromOr, func() any { return alEq(pat, true) })
		if (alTruthy(hasAdt) && alTruthy(isOrTe)) {
			return alCons(nil, alCat("Match error in ", ctx, ": t inside (or ...) is not an ADT wildcard"))
		} else {
			isLast := (alTail(items) == nil)
			irref := func() any { if alTruthy(isOrTe) { return nil }; return xanPatIrrefutableP(pat, vmap) }()
			atp := xanPatAdtType(pat, vmap)
			nadt := func() any { if (adtTy == nil) { return atp }; return adtTy }()
			nmixed := alOr(
				mixedAdt,
				func() any {
					return ((!(adtTy == nil)) && (!(atp == nil)) && (!(alEq(adtTy, atp))))
				},
			)
			adtDone := alAnd(
				(!(nadt == nil)),
				func() any {
					return alAnd(
						(!alTruthy(nmixed)),
						func() any {
							return alAnd(
								alHas(dmap, nadt),
								func() any {
									return xanAllVariantsCovP(alAt(alGet(dmap, nadt), 1), ungAdts)
								},
							)
						},
					)
				},
			)
			nowPrev := alOr(
				prevCov,
				func() any {
					return alOr(
						covWild,
						func() any {
							return alOr(
								adtDone,
								func() any {
									return alAnd(onlyBool, func() any { return alAnd(ungBt, func() any { return ungBf }) })
								},
							)
						},
					)
				},
			)
			if alTruthy(hasg) {
				if (alTruthy(isLast) && (!alTruthy(nowPrev))) {
					return alCons(nil, alCat("Match error in ", ctx, ": non-exhaustive match (guarded arm requires unguarded fallback)"))
				} else {
					nb := alAnd(
						onlyBool,
						func() any {
							return alOr(irref, func() any { return (!(xanPatBoolLit(pat) == nil)) })
						},
					)
					return xanCheckMatchExhaustLoop(
						allItems,
						alTail(items),
						hasAdt,
						covWild,
						ungBt,
						ungBf,
						true,
						nowPrev,
						nadt,
						nmixed,
						ungAdts,
						nb,
						dmap,
						vmap,
						ctx,
					)
				}
			} else {
				isWc := alOr(
					irref,
					func() any {
						return alAnd(hasAdt, func() any { return ((!alTruthy(fromOr)) && alEq(pat, true)) })
					},
				)
				bl := xanPatBoolLit(pat)
				nbt := alOr(ungBt, func() any { return alEq(bl, alSym("bool_true")) })
				nbf := alOr(ungBf, func() any { return alEq(bl, alSym("bool_false")) })
				cv := xanPatTopCtorCovered(pat, vmap)
				nuadts := func() any { if (cv == nil) { return ungAdts }; return alPut(ungAdts, cv, true) }()
				nb := alAnd(onlyBool, func() any { return alOr(isWc, func() any { return (!(bl == nil)) }) })
				return xanCheckMatchExhaustLoop(
					allItems,
					alTail(items),
					hasAdt,
					alOr(covWild, func() any { return isWc }),
					nbt,
					nbf,
					sawGuard,
					nowPrev,
					nadt,
					nmixed,
					nuadts,
					nb,
					dmap,
					vmap,
					ctx,
				)
			}
		}
	}
}

// Pure expression auditor: purity, value leaks, binder uniqueness, typed bind/lambda validation, builtin shadow, match exhaustiveness
// Validate typed binder/lambda parameter specs against tmap/norm-amap/tp-set/ep-set, rejecting unique '!' types (even via aliases).
func xanAuditTypedSpecs(pspecs any, tctx any, role any, ctx any) any {
	if (pspecs == nil) {
		return alCons(true, nil)
	} else {
		sp := alHead(pspecs)
		if (!(alTruthy(alAt(sp, 1)))) {
			return xanAuditTypedSpecs(alTail(pspecs), tctx, role, ctx)
		} else {
			return xanLetOk(
				(exp(
					xanResolveTypeExpr(
						alAt(sp, 2),
						alAt(tctx, 0),
						alAt(tctx, 1),
						alAt(tctx, 2),
						alAt(tctx, 3),
						alCat(role, " '", alStr(alAt(sp, 0)), "' in ", ctx),
					),
				))(),
				func() any { if alTruthy(xanTypeIsUniqueP(exp)) { return alCons(nil, alCat("Unique '!' type is forbidden in ", role, " '", alStr(alAt(sp, 0)), "' in ", ctx, ": ", alStr(exp))) }; return xanAuditTypedSpecs(alTail(pspecs), tctx, role, ctx) }(),
			)
		}
	}
}

// Validate a typed &rest lambda parameter spec against tctx, enforcing list / (list T) shape and non-unique elements.
func xanAuditRestSpec(hasRest any, rsp any, tctx any, ctx any) any {
	if ((!alTruthy(hasRest)) || (rsp == nil) || (!(alTruthy(alAt(rsp, 1))))) {
		return alCons(true, nil)
	} else {
		return xanLetOk(
			(exp(
				xanResolveTypeExpr(
					alAt(rsp, 2),
					alAt(tctx, 0),
					alAt(tctx, 1),
					alAt(tctx, 2),
					alAt(tctx, 3),
					alCat("&rest lambda parameter '", alStr(alAt(rsp, 0)), "' in ", ctx),
				),
			))(),
			func() any {
				if alTruthy(xanTypeIsUniqueP(exp)) {
					return alCons(nil, alCat("Unique '!' type is forbidden in &rest lambda parameter '", alStr(alAt(rsp, 0)), "' in ", ctx, ": ", alStr(exp)))
				} else if (!alTruthy(xanRestTypeValidP(exp))) {
					return alCons(nil, alCat("Invalid &rest lambda parameter type for '", alStr(alAt(rsp, 0)), "' in ", ctx, ": expected list or (list T), got ", alStr(exp)))
				} else {
					return alCons(true, nil)
				}
			}(),
		)
	}
}

// Split a lambda and audit its parameter, &rest, and return annotations (no unique '!' return), yielding the split vec.
// local
func xanAuditLambdaSig(expr any, tctx any, ctx any) any {
	return xanLetOk(
		(lv(xanSplitLambda(expr, ctx)))(
			_pt(xanAuditTypedSpecs(alAt(lv, 1), tctx, "lambda parameter", ctx)),
			_rst(xanAuditRestSpec(alAt(lv, 6), alAt(lv, 7), tctx, ctx)),
			_rt(
				func() any {
					if alTruthy(alAt(lv, 3)) {
						return xanLetOk(
							(rexp(
								xanResolveRetTypeExpr(
									alAt(lv, 4),
									alAt(tctx, 0),
									alAt(tctx, 1),
									alAt(tctx, 2),
									alAt(tctx, 3),
									alCat("lambda return type in ", ctx),
								),
							))(),
							func() any { if alTruthy(xanTypeIsUniqueP(rexp)) { return alCons(nil, alCat("Unique '!' type is forbidden in lambda return type in ", ctx, ": ", alStr(rexp))) }; return alCons(true, rexp) }(),
						)
					} else {
						return alCons(true, nil)
					}
				}(),
			),
		),
		alCons(true, lv),
	)
}

// Validate embedded typed bind/mv-let, let annotations, and lambda annotations inside let/let*/par-let bindings of effectful bodies.
func xanAuditEffLetBinds(binds any, bnd any, seqP any, tctx any, ctx any) any {
	if (!pairp(binds)) {
		return alCons(true, bnd)
	} else {
		b := alHead(binds)
		lp := func() any { if (pairp(b) && (xanProperListLen(b) == 2)) { return xanLetLhsParts(alHead(b)) }; return nil }()
		if (!(lp == nil)) {
			nm := alHead(lp)
			return xanLetOk(
				(_t(
					func() any {
						if (alTail(lp) == nil) {
							return alCons(true, nil)
						} else {
							return xanResolveTypeExpr(
								alTail(lp),
								alAt(tctx, 0),
								alAt(tctx, 1),
								alAt(tctx, 2),
								alAt(tctx, 3),
								alCat("let binder '", alStr(nm), "' in ", ctx),
							)
						}
					}(),
				))(_r(xanAuditEffExpr(alHead(alTail(b)), bnd, tctx, ctx))),
				func() any {
					nbnd := alPut(bnd, nm, true)
					if alTruthy(seqP) {
						return xanAuditEffLetBinds(alTail(binds), nbnd, true, tctx, ctx)
					} else {
						return xanLetOk(
							(rr(xanAuditEffLetBinds(alTail(binds), bnd, nil, tctx, ctx)))(),
							alCons(true, alPut(rr, nm, true)),
						)
					}
				}(),
			)
		} else {
			return xanAuditEffLetBinds(alTail(binds), bnd, seqP, tctx, ctx)
		}
	}
}

// Validate embedded typed bind/mv-let and lambda annotations across match clauses of effectful bodies.
func xanAuditEffMatch(cls any, bnd any, tctx any, ctx any) any {
	if (!pairp(cls)) {
		return alCons(true, nil)
	} else {
		sr := xanSplitMatchClause(alHead(cls))
		if (alAt(sr, 0) == nil) {
			return xanAuditEffMatch(alTail(cls), bnd, tctx, ctx)
		} else {
			abnd := xanThreadPatBind(alAt(sr, 1), bnd)
			return xanLetOk(
				(_gr(func() any { if alTruthy(alAt(sr, 2)) { return xanAuditEffExpr(alAt(sr, 3), abnd, tctx, ctx) }; return alCons(true, nil) }()))(_br(xanAuditEffExprList(alAt(sr, 4), abnd, tctx, ctx))),
				xanAuditEffMatch(alTail(cls), bnd, tctx, ctx),
			)
		}
	}
}

// Validate embedded typed bind/mv-let and lambda annotations across case branch bodies of effectful functions.
func xanAuditEffCase(cls any, bnd any, tctx any, ctx any) any {
	if (!pairp(cls)) {
		return alCons(true, nil)
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xanProperListP(cl)) && pairp(alTail(cl))) {
			return xanLetOk(
				(_r(xanAuditEffExprList(alTail(cl), bnd, tctx, ctx)))(),
				xanAuditEffCase(alTail(cls), bnd, tctx, ctx),
			)
		} else {
			return xanAuditEffCase(alTail(cls), bnd, tctx, ctx)
		}
	}
}

// Validate embedded typed bind/mv-let and lambda annotations across cond clauses of effectful functions.
func xanAuditEffCond(cls any, bnd any, tctx any, ctx any) any {
	if (!pairp(cls)) {
		return alCons(true, nil)
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xanProperListP(cl))) {
			return xanLetOk(
				(_r(xanAuditEffExprList(cl, bnd, tctx, ctx)))(),
				xanAuditEffCond(alTail(cls), bnd, tctx, ctx),
			)
		} else {
			return xanAuditEffCond(alTail(cls), bnd, tctx, ctx)
		}
	}
}

// Validate type annotations inside bind/mv-let and lambda forms within effectful function bodies without restricting effects.
func xanAuditEffExprList(xs any, bnd any, tctx any, ctx any) any {
	if (xs == nil) {
		return alCons(true, nil)
	} else {
		return xanLetOk(
			(_r(xanAuditEffExpr(alHead(xs), bnd, tctx, ctx)))(),
			xanAuditEffExprList(alTail(xs), bnd, tctx, ctx),
		)
	}
}

// Walk an effectful expression solely to validate embedded typed bind/mv-let and lambda annotations.
func xanAuditEffExpr(expr any, bnd any, tctx any, ctx any) any {
	if ((!pairp(expr)) || (!alTruthy(xanProperListP(expr)))) {
		return alCons(true, nil)
	} else {
		hd := alHead(expr)
		if (!symbolp(hd)) {
			return xanAuditEffExprList(expr, bnd, tctx, ctx)
		} else if (alEq(hd, alSym("quote")) ||
			alEq(hd, alSym("__xa_vec_lit")) ||
			alEq(hd, alSym("__xan_float")) ||
			alHas(bnd, hd)) {
			if alHas(bnd, hd) {
				return xanAuditEffExprList(alTail(expr), bnd, tctx, ctx)
			} else {
				return alCons(true, nil)
			}
		} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("par-let")) || alEq(hd, alSym("let*"))) &&
			(xanProperListLen(expr) >= 3)) {
			return xanLetOk(
				(nbnd(xanAuditEffLetBinds(alHead(alTail(expr)), bnd, alEq(hd, alSym("let*")), tctx, ctx)))(),
				xanAuditEffExprList(alTail(alTail(expr)), nbnd, tctx, ctx),
			)
		} else if alEq(hd, alSym("cond")) {
			return xanAuditEffCond(alTail(expr), bnd, tctx, ctx)
		} else if (alEq(hd, alSym("case")) && (xanProperListLen(expr) >= 2)) {
			return xanLetOk(
				(_dk(xanCaseValidateClauses(alTail(alTail(expr)), nil, nil)))(_sr(xanAuditEffExpr(alHead(alTail(expr)), bnd, tctx, ctx))),
				xanAuditEffCase(alTail(alTail(expr)), bnd, tctx, ctx),
			)
		} else if (alEq(hd, alSym("match")) && (xanProperListLen(expr) >= 2)) {
			return xanLetOk(
				(_sr(xanAuditEffExpr(alHead(alTail(expr)), bnd, tctx, ctx)))(),
				xanAuditEffMatch(alTail(alTail(expr)), bnd, tctx, ctx),
			)
		} else if (alEq(hd, alSym("bind")) || alEq(hd, alSym("mv-let"))) {
			if (xanProperListLen(expr) < 4) {
				return alCons(nil, alCat("Malformed ", alStr(hd), " in ", ctx))
			} else {
				return xanLetOk(
					(bv(xanParseBindSpecs(alHead(alTail(expr)), alCat(alStr(hd), " in ", ctx))))(
						_bt(xanAuditTypedSpecs(alAt(bv, 1), tctx, alCat(alStr(hd), " binder"), ctx)),
						_pr(xanAuditEffExpr(nth(2, expr), bnd, tctx, ctx)),
					),
					xanAuditEffExprList(alTail(alTail(alTail(expr))), xanModBindSyms(alAt(bv, 0), bnd), tctx, ctx),
				)
			}
		} else if alEq(hd, alSym("lambda")) {
			return xanLetOk(
				(lv(xanAuditLambdaSig(expr, tctx, ctx)))(),
				xanAuditEffExprList(alAt(lv, 5), xanModBindSyms(alAt(lv, 0), bnd), tctx, ctx),
			)
		} else {
			return xanAuditEffExprList(alTail(expr), bnd, tctx, ctx)
		}
	}
}

// Audit let/par-let/let* bindings for purity, well-formedness, and duplicate parallel binders.
func xanAuditLetBinds(binds any, bnd any, seqP any, seen any, ctx any, allowed any, effects any, dmap any, smap any, vmap any, tctx any) any {
	if (binds == nil) {
		return alCons(true, bnd)
	} else if (!pairp(binds)) {
		return xanErrCat("Malformed let bindings in ", ctx)
	} else {
		b := alHead(binds)
		lp := func() any { if (pairp(b) && (xanProperListLen(b) == 2)) { return xanLetLhsParts(alHead(b)) }; return nil }()
		if (lp == nil) {
			return xanErrCat("Malformed let binding in ", ctx)
		} else {
			nm := alHead(lp)
			if ((!alTruthy(seqP)) && alHas(seen, nm)) {
				return alCons(nil, alCat("Duplicate binder '", alStr(nm), "' in parallel let/par-let in ", ctx))
			} else {
				return xanLetOk(
					(vr(
						xanAuditExpr(
							alHead(alTail(b)),
							func() any { if alTruthy(seqP) { return bnd }; return bnd }(),
							ctx,
							allowed,
							effects,
							dmap,
							smap,
							vmap,
							tctx,
						),
					))(),
					func() any {
						nbnd := alPut(bnd, nm, true)
						if alTruthy(seqP) {
							return xanAuditLetBinds(alTail(binds), nbnd, true, seen, ctx, allowed, effects, dmap, smap, vmap, tctx)
						} else {
							return xanLetOk(
								(rr(
									xanAuditLetBinds(
										alTail(binds),
										bnd,
										nil,
										alPut(seen, nm, true),
										ctx,
										allowed,
										effects,
										dmap,
										smap,
										vmap,
										tctx,
									),
								))(),
								alCons(true, alPut(rr, nm, true)),
							)
						}
					}(),
				)
			}
		}
	}
}

// Run the static purity, hygiene, and exhaustiveness audit over every expression in a list.
func xanAuditExprList(xs any, bnd any, ctx any, allowed any, effects any, dmap any, smap any, vmap any, tctx any) any {
	if (xs == nil) {
		return alCons(true, nil)
	} else {
		return xanLetOk(
			(r(xanAuditExpr(alHead(xs), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
			xanAuditExprList(alTail(xs), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx),
		)
	}
}

// Audit cond clauses, rejecting unbound 'else (Alien cond uses t) and auditing tests/bodies.
func xanAuditCondClauses(cls any, bnd any, ctx any, allowed any, effects any, dmap any, smap any, vmap any, tctx any) any {
	if (cls == nil) {
		return alCons(true, nil)
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xanProperListP(cl)) && (xanProperListLen(cl) >= 2))) {
			return xanErrCat("Malformed cond clause in ", ctx)
		} else if (alEq(alHead(cl), alSym("else")) && (!(alHas(bnd, alSym("else"))))) {
			return alCons(nil, alCat("Invalid cond clause in ", ctx, ": cond uses t, not unbound else"))
		} else {
			return xanLetOk(
				(r(xanAuditExprList(cl, bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
				xanAuditCondClauses(alTail(cls), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx),
			)
		}
	}
}

// Audit case branch bodies for purity and hygiene.
func xanAuditCaseClauses(cls any, bnd any, ctx any, allowed any, effects any, dmap any, smap any, vmap any, tctx any) any {
	if (cls == nil) {
		return alCons(true, nil)
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xanProperListP(cl)) && (xanProperListLen(cl) >= 2))) {
			return xanErrCat("Malformed case clause in ", ctx)
		} else {
			return xanLetOk(
				(r(xanAuditExprList(alTail(cl), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)))(),
				xanAuditCaseClauses(alTail(cls), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx),
			)
		}
	}
}

// Audit match clause patterns, :when guards, and bodies with pattern variables in scope.
func xanAuditMatchClauses(cls any, bnd any, ctx any, allowed any, effects any, dmap any, smap any, vmap any, tctx any) any {
	if (cls == nil) {
		return alCons(true, nil)
	} else {
		sr := xanSplitMatchClause(alHead(cls))
		if (alAt(sr, 0) == nil) {
			return xanErrCat("Match error: malformed match clause in ", ctx)
		} else {
			return xanLetOk(
				(pr(xanPatCollectVars(alAt(sr, 1), vmap, smap, map[any]any{}, ctx)))(),
				func() any {
					pvars := xanPatVarList(alAt(sr, 1), vmap, nil)
					abnd := xanModBindSyms(pvars, bnd)
					return xanLetOk(
						(gr(func() any { if alTruthy(alAt(sr, 2)) { return xanAuditExpr(alAt(sr, 3), abnd, ctx, allowed, effects, dmap, smap, vmap, tctx) }; return alCons(true, nil) }()))(br(xanAuditExprList(alAt(sr, 4), abnd, ctx, allowed, effects, dmap, smap, vmap, tctx))),
						xanAuditMatchClauses(alTail(cls), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx),
					)
				}(),
			)
		}
	}
}

// Static purity and hygiene auditor rejecting impure ops, effectful/special value leaks, local-var calls, and non-exhaustive matches.
func xanAuditExpr(expr any, bnd any, ctx any, allowed any, effects any, dmap any, smap any, vmap any, tctx any) any {
	if vecp(expr) {
		return alCons(true, nil)
	} else if (!pairp(expr)) {
		if (alTruthy(xanNameSymP(expr)) && (!(alHas(bnd, expr)))) {
			if (alTruthy(xanImpureOpP(expr)) || alHas(effects, expr)) {
				return alCons(nil, alCat("Purity violation in ", ctx, ": effectful op/function cannot be used as value: ", alStr(expr)))
			} else if alTruthy(xanSpecialHeadP(expr)) {
				return alCons(nil, alCat("Purity violation in ", ctx, ": special form cannot be used as bare value: ", alStr(expr)))
			} else if (alHas(vmap, expr) || alHas(allowed, expr)) {
				return alCons(true, nil)
			} else {
				return alCons(true, nil)
			}
		} else {
			return alCons(true, nil)
		}
	} else if (!alTruthy(xanProperListP(expr))) {
		return xanErrCat("Improper call form in ", ctx)
	} else {
		hd := alHead(expr)
		if (!symbolp(hd)) {
			return alCons(nil, alCat("Purity violation in ", ctx, ": non-symbol call head"))
		} else if (alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit")) || alEq(hd, alSym("__xan_float"))) {
			return alCons(true, nil)
		} else if alTruthy(xanT18aExprHeadP(hd)) {
			return xanAuditExprList(alTail(expr), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
		} else if alTruthy(xanImpureOpP(hd)) {
			return alCons(nil, alCat("Purity violation in ", ctx, ": forbidden impure form (", alStr(hd), " ...)"))
		} else if alHas(bnd, hd) {
			return alCons(nil, alCat("Hygiene violation in ", ctx, ": cannot call local variable '", alStr(hd), "' in call-head position"))
		} else if (alEq(hd, alSym("let")) || alEq(hd, alSym("par-let")) || alEq(hd, alSym("let*"))) {
			if (xanProperListLen(expr) < 3) {
				return alCons(nil, alCat("Malformed ", alStr(hd), " in ", ctx))
			} else {
				return xanLetOk(
					(br(
						xanAuditLetBinds(
							alHead(alTail(expr)),
							bnd,
							alEq(hd, alSym("let*")),
							map[any]any{},
							ctx,
							allowed,
							effects,
							dmap,
							smap,
							vmap,
							tctx,
						),
					))(),
					xanAuditExprList(alTail(alTail(expr)), br, ctx, allowed, effects, dmap, smap, vmap, tctx),
				)
			}
		} else if (alEq(hd, alSym("bind")) || alEq(hd, alSym("mv-let"))) {
			if (xanProperListLen(expr) < 4) {
				return alCons(nil, alCat("Malformed ", alStr(hd), " in ", ctx))
			} else {
				return xanLetOk(
					(bv(xanParseBindSpecs(alHead(alTail(expr)), alCat(alStr(hd), " in ", ctx))))(_bt(xanAuditTypedSpecs(alAt(bv, 1), tctx, alCat(alStr(hd), " binder"), ctx))),
					func() any {
						prod := nth(2, expr)
						return xanLetOk(
							(pr(func() any { if (pairp(prod) && alEq(alHead(prod), alSym("values")) && alTruthy(xanProperListP(prod))) { return func() any { if (alTail(prod) == nil) { return alCons(nil, alCat("Malformed (values) in ", ctx, ": requires at least 1 argument")) }; return xanAuditExprList(alTail(prod), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx) }() }; return xanAuditExpr(prod, bnd, ctx, allowed, effects, dmap, smap, vmap, tctx) }()))(),
							func() any {
								nbnd := xanModBindSyms(alAt(bv, 0), bnd)
								return xanAuditExprList(
									alTail(alTail(alTail(expr))),
									nbnd,
									ctx,
									allowed,
									effects,
									dmap,
									smap,
									vmap,
									tctx,
								)
							}(),
						)
					}(),
				)
			}
		} else if alEq(hd, alSym("lambda")) {
			return xanLetOk(
				(lv(xanAuditLambdaSig(expr, tctx, ctx)))(),
				func() any {
					if alTruthy(alAt(lv, 6)) {
						return alCons(nil, alCat("Verification error in ", ctx, ": variadic &rest lambda is not modeled in pure verification (fails closed)"))
					} else {
						nbnd := xanModBindSyms(alAt(lv, 0), bnd)
						return xanAuditExprList(alAt(lv, 5), nbnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
					}
				}(),
			)
		} else if alEq(hd, alSym("values")) {
			if (xanProperListLen(alTail(expr)) < 1) {
				return alCons(nil, alCat("Malformed (values) in ", ctx, ": requires at least 1 argument"))
			} else {
				return xanAuditExprList(alTail(expr), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
			}
		} else if alEq(hd, alSym("cond")) {
			return xanAuditCondClauses(alTail(expr), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
		} else if alEq(hd, alSym("case")) {
			if (xanProperListLen(expr) < 2) {
				return xanErrCat("Malformed case in ", ctx)
			} else {
				return xanLetOk(
					(dk(xanCaseValidateClauses(alTail(alTail(expr)), nil, nil)))(sr(xanAuditExpr(alHead(alTail(expr)), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx))),
					xanAuditCaseClauses(alTail(alTail(expr)), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx),
				)
			}
		} else if alEq(hd, alSym("match")) {
			if (xanProperListLen(expr) < 2) {
				return xanErrCat("Malformed match in ", ctx)
			} else {
				return xanLetOk(
					(sr(xanAuditExpr(alHead(alTail(expr)), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)))(items(xanExpandMatchClauses(alTail(alTail(expr)), nil))),
					func() any {
						hasAdt := xanItemsHasAdtP(items, vmap)
						return xanLetOk(
							(exr(
								func() any {
									if alTruthy(xanT18aTypedClsP(alTail(alTail(expr)))) {
										return alCons(true, nil)
									} else {
										return xanCheckMatchExhaust(
											items,
											hasAdt,
											nil,
											nil,
											nil,
											nil,
											nil,
											nil,
											nil,
											map[any]any{},
											true,
											dmap,
											vmap,
											ctx,
										)
									}
								}(),
							))(),
							xanAuditMatchClauses(alTail(alTail(expr)), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx),
						)
					}(),
				)
			}
		} else if alHas(effects, hd) {
			return alCons(nil, alCat("Purity violation in ", ctx, ": pure code cannot call effectful function ", alStr(hd)))
		} else if (alEq(hd, alSym("ffi-callback")) && (!(alHas(bnd, hd)))) {
			return alCons(nil, alCat("Purity violation in ", ctx, ": ffi-callback is an opaque !ffi effect (static C callback address) and is not modeled in pure verification; annotate the function !ffi"))
		} else if (alEq(hd, alSym("__xan_nt_bool_id")) ||
			alTruthy(xanPureSpecialP(hd)) ||
			alTruthy(xanPureBuiltinP(hd)) ||
			alHas(allowed, hd)) {
			return xanAuditExprList(alTail(expr), bnd, ctx, allowed, effects, dmap, smap, vmap, tctx)
		} else {
			return alCons(nil, alCat("Purity/verification error in ", ctx, ": disallowed or unknown op (", alStr(hd), " ...)"))
		}
	}
}

// Call Graph & Recursion / Mutual-Cycle Analysis
// Collect user-defined function calls within an expression for call-graph and recursion analysis.
func xanCollectCallsExpr(expr any, fnmap any, bnd any, acc any) any {
	if (!pairp(expr)) {
		return acc
	} else if (!alTruthy(xanProperListP(expr))) {
		return acc
	} else {
		hd := alHead(expr)
		if (alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit")) || alEq(hd, alSym("__xan_float"))) {
			return acc
		} else if (alEq(hd, alSym("let")) || alEq(hd, alSym("par-let")) || alEq(hd, alSym("let*"))) {
			bs := alHead(alTail(expr))
			a1 := xanCollectCallsBinds(bs, fnmap, bnd, alEq(hd, alSym("let*")), acc)
			nb := xanBindLetNames(bs, bnd)
			return xanCollectCallsList(alTail(alTail(expr)), fnmap, nb, a1)
		} else if (alEq(hd, alSym("bind")) || alEq(hd, alSym("mv-let"))) {
			a1 := xanCollectCallsExpr(nth(2, expr), fnmap, bnd, acc)
			nb := xanModBindSyms(xanExtractBinderNames(alHead(alTail(expr)), nil), bnd)
			return xanCollectCallsList(alTail(alTail(alTail(expr))), fnmap, nb, a1)
		} else if alEq(hd, alSym("lambda")) {
			nb := xanModBindSyms(xanExtractBinderNames(alHead(alTail(expr)), nil), bnd)
			lrest := alTail(alTail(expr))
			lbody := func() any { if (pairp(lrest) && alTruthy(xanArrowSymP(alHead(lrest))) && pairp(alTail(lrest))) { return alTail(alTail(lrest)) }; return lrest }()
			return xanCollectCallsList(lbody, fnmap, nb, acc)
		} else if alEq(hd, alSym("cond")) {
			return xanCollectCallsCond(alTail(expr), fnmap, bnd, acc)
		} else if alEq(hd, alSym("case")) {
			return xanCollectCallsCase(
				alTail(alTail(expr)),
				fnmap,
				bnd,
				xanCollectCallsExpr(alHead(alTail(expr)), fnmap, bnd, acc),
			)
		} else if alEq(hd, alSym("match")) {
			return xanCollectCallsMatch(
				alTail(alTail(expr)),
				fnmap,
				bnd,
				xanCollectCallsExpr(alHead(alTail(expr)), fnmap, bnd, acc),
			)
		} else {
			a1 := func() any { if (symbolp(hd) && (!(alHas(bnd, hd))) && alHas(fnmap, hd)) { return alCons(hd, acc) }; return acc }()
			return xanCollectCallsList(alTail(expr), fnmap, bnd, a1)
		}
	}
}

// Add all variable names from a let binding list into the lexical shadow map during call collection.
func xanBindLetNames(bs any, bnd any) any {
	if (bs == nil) {
		return bnd
	} else {
		return xanBindLetNames(alTail(bs), alPut(bnd, alHead(xanLetLhsParts(alHead(alHead(bs)))), true))
	}
}

// Collect user function calls inside let/let*/par-let binding RHS expressions.
func xanCollectCallsBinds(bs any, fnmap any, bnd any, seqP any, acc any) any {
	if (bs == nil) {
		return acc
	} else {
		b := alHead(bs)
		a1 := xanCollectCallsExpr(alHead(alTail(b)), fnmap, bnd, acc)
		nb := func() any { if alTruthy(seqP) { return alPut(bnd, alHead(xanLetLhsParts(alHead(b))), true) }; return bnd }()
		return xanCollectCallsBinds(alTail(bs), fnmap, nb, seqP, a1)
	}
}

// Collect user function calls across a list of expressions.
func xanCollectCallsList(xs any, fnmap any, bnd any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xanCollectCallsList(alTail(xs), fnmap, bnd, xanCollectCallsExpr(alHead(xs), fnmap, bnd, acc))
	}
}

// Collect user function calls across all cond clause tests and bodies.
func xanCollectCallsCond(cls any, fnmap any, bnd any, acc any) any {
	if (cls == nil) {
		return acc
	} else {
		return xanCollectCallsCond(alTail(cls), fnmap, bnd, xanCollectCallsList(alHead(cls), fnmap, bnd, acc))
	}
}

// Collect user function calls across all case branch bodies.
func xanCollectCallsCase(cls any, fnmap any, bnd any, acc any) any {
	if (cls == nil) {
		return acc
	} else {
		return xanCollectCallsCase(
			alTail(cls),
			fnmap,
			bnd,
			xanCollectCallsList(alTail(alHead(cls)), fnmap, bnd, acc),
		)
	}
}

// Collect user function calls across match :when guards and bodies.
func xanCollectCallsMatch(cls any, fnmap any, bnd any, acc any) any {
	if (cls == nil) {
		return acc
	} else {
		sr := xanSplitMatchClause(alHead(cls))
		__th_1 := func() any { if alTruthy(alAt(sr, 2)) { return xanCollectCallsExpr(alAt(sr, 3), fnmap, bnd, acc) }; return acc }()
		__th_2 := xanCollectCallsList(alAt(sr, 4), fnmap, bnd, __th_1)
		return xanCollectCallsMatch(alTail(cls), fnmap, bnd, __th_2)
	}
}

// Deduplicate a list of callee symbols while preserving order.
func xanDedupSyms(xs any, seen any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if alHas(seen, alHead(xs)) {
		return xanDedupSyms(alTail(xs), seen, acc)
	} else {
		return xanDedupSyms(alTail(xs), alPut(seen, alHead(xs), true), alCons(alHead(xs), acc))
	}
}

// The purity audit already rejected calls from pure functions into effectful
// functions. Verification also skips effectful bodies, so their edges cannot
// affect pure recursion or contract checks.
func xanBuildCg(defuns any, fnmap any, cg any) any {
	if (defuns == nil) {
		return cg
	} else {
		d := alHead(defuns)
		if alEq(alAt(d, 4), alSym("effect")) {
			return xanBuildCg(alTail(defuns), fnmap, cg)
		} else {
			nm := alAt(d, 0)
			bnd := xanModBindSyms(alAt(d, 1), map[any]any{})
			reqs := alAt(d, 6)
			ens := alAt(d, 7)
			decs := alAt(d, 8)
			c0 := xanCollectCallsList(alAt(d, 9), fnmap, bnd, nil)
			c1 := func() any { if (reqs == nil) { return c0 }; return xanCollectCallsList(reqs, fnmap, bnd, c0) }()
			c2 := func() any { if (ens == nil) { return c1 }; return xanCollectCallsList(ens, fnmap, alPut(bnd, alSym("result"), true), c1) }()
			c3 := func() any { if (decs == nil) { return c2 }; return xanCollectCallsList(decs, fnmap, bnd, c2) }()
			cs := func() any { if (alTail(c3) == nil) { return c3 }; return xanDedupSyms(c3, map[any]any{}, nil) }()
			return xanBuildCg(
				alTail(defuns),
				fnmap,
				func() any { if (cs == nil) { return cg }; return alPut(cg, nm, cs) }(),
			)
		}
	}
}

// Gabow's path-based SCC pass uses an explicit DFS stack with pending
// edge lists and function-name finish markers. The active path holds vertices
// awaiting a component and candidates holds possible component roots.
func xanCgTrimRoots(candidates any, preorder any) any {
	if (cdar(candidates) > preorder) {
		return xanCgTrimRoots(alTail(candidates), preorder)
	} else {
		return candidates
	}
}

// Pop an entire multi-node SCC off Gabow's active stack and classify every member as 'mutual.
func xanCgClose(active any, root any, seen any) any {
	fn := caar(active)
	rest := alTail(active)
	newSeen := alPut(seen, fn, alSym("mutual"))
	if alEq(fn, root) {
		return alCons(rest, newSeen)
	} else {
		return xanCgClose(rest, root, newSeen)
	}
}

// Skip Gabow DFS when a function's outgoing edges all point to leaf functions with no outgoing edges.
func xanCgNonterminalEdgeP(edges any, cg any) any {
	return alAnd(
		(!(edges == nil)),
		func() any {
			return alOr(alHas(cg, alHead(edges)), func() any { return xanCgNonterminalEdgeP(alTail(edges), cg) })
		},
	)
}

// A positive preorder is live only within this scan. Finished vertices
// remain memoized as 'acyclic, 'self, or 'mutual for subsequent roots.
func xanCgScan(stack any, cg any, seen any, active any, candidates any, preorder any) any {
	if (stack == nil) {
		return seen
	} else if (alHead(stack) == nil) {
		return xanCgScan(alTail(stack), cg, seen, active, candidates, preorder)
	} else if symbolp(alHead(stack)) {
		fn := alHead(stack)
		if (!(alEq(fn, caar(candidates)))) {
			return xanCgScan(alTail(stack), cg, seen, active, candidates, preorder)
		} else if alEq(fn, caar(active)) {
			return xanCgScan(
				alTail(stack),
				cg,
				alPut(seen, fn, func() any { if alTruthy(member(fn, alGet(cg, fn))) { return alSym("self") }; return alSym("acyclic") }()),
				alTail(active),
				alTail(candidates),
				preorder,
			)
		} else {
			closed := xanCgClose(active, fn, seen)
			return xanCgScan(alTail(stack), cg, alTail(closed), alHead(closed), alTail(candidates), preorder)
		}
	} else {
		edges := alHead(stack)
		fn := alHead(edges)
		rest := alCons(alTail(edges), alTail(stack))
		index := alGet(seen, fn)
		if numberp(index) {
			return xanCgScan(rest, cg, seen, active, xanCgTrimRoots(candidates, index), preorder)
		} else if (index == nil) {
			outgoing := alGet(cg, fn)
			if (outgoing == nil) {
				return xanCgScan(rest, cg, seen, active, candidates, preorder)
			} else {
				entry := alCons(fn, preorder)
				return xanCgScan(
					alCons(outgoing, alCons(fn, rest)),
					cg,
					alPut(seen, fn, preorder),
					alCons(entry, active),
					alCons(entry, candidates),
					alWrap((preorder + 1)),
				)
			}
		} else {
			return xanCgScan(rest, cg, seen, active, candidates, preorder)
		}
	}
}

// Launch Gabow's path-based SCC scan from one unvisited call-graph root function.
func xanCgScanRoot(fn any, outgoing any, cg any, seen any) any {
	if (!(alTruthy(xanCgNonterminalEdgeP(outgoing, cg)))) {
		return seen
	} else {
		entry := alCons(fn, 1)
		return xanCgScan([]any{outgoing, fn}, cg, alPut(seen, fn, 1), []any{entry}, []any{entry}, 2)
	}
}

// Valid typed signatures always have a return annotation. Untyped functions
// are classified on demand when verification reaches them in source order.
func xanCgScanTyped(defuns any, cg any, seen any) any {
	if (defuns == nil) {
		return seen
	} else {
		d := alHead(defuns)
		fn := alAt(d, 0)
		next := func() any { if (alEq(alAt(d, 4), alSym("effect")) || (alAt(d, 3) == nil) || alHas(seen, fn)) { return seen }; return xanCgScanRoot(fn, alGet(cg, fn), cg, seen) }()
		return xanCgScanTyped(alTail(defuns), cg, next)
	}
}

