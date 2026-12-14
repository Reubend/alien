// [Alien pure view (go) | 38 fns, 0 structs | 0 effectful]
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

// Exact head symbol of one metadata text `(<head> ...)`, lowercased, so `__xa_impl_meta` and `__xa_impl_meta2`
// are never confused by a prefix test.
func xalT15MetaHead(m string) string {
	if ((alLen(m) < 2) || (!(alAt(m, 0) == 40))) {
		return ""
	} else {
		return stringDowncase(alSub(m, 1, xalT15HeadEnd(m, 1, alLen(m))))
	}
}

// Index of the first space, newline or closing parenthesis at or after `i`.
func xalT15HeadEnd(m string, i int64, n int64) int64 {
	if (i >= n) {
		return n
	} else if alTruthy(func() any {
		c := alAt(m, i)
		return ((c == 32) || (c == 10) || (c == 9) || (c == 41))
	}()) {
		return i
	} else {
		return xalT15HeadEnd(m, alWrap((i + 1)), n)
	}
}

// Tests whether a datum is a non-empty string.
func xalT15StrP(x any) bool {
	return (stringp(x) && (alLen(x) > 0))
}

// Tests whether a datum is a proper list of non-empty strings.
func xalT15StrsP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else if alTruthy(xalT15StrP(alHead(xs))) {
		return xalT15StrsP(alTail(xs))
	} else {
		return nil
	}
}

// Tests whether every element of a list is a fixnum index below `n`.
func xalT15IdxsP(xs any, n int64) bool {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else if (numberp(alHead(xs)) && (!f64p(alHead(xs))) && (alHead(xs) >= 0) && (alHead(xs) < n)) {
		return xalT15IdxsP(alTail(xs), n)
	} else {
		return nil
	}
}

// Validates the method tuples of a meta2 trait record: name, parameter pairs, return type, effects, contracts.
func xalT15MethodsP(ms any, eparams XalStrlist) bool {
	if (ms == nil) {
		return true
	} else if (!pairp(ms)) {
		return nil
	} else {
		m := alHead(ms)
		return (pairp(m) &&
			alTruthy(xalXifProperListP(m)) &&
			(xalListLen(m) == 5) &&
			alTruthy(xalT15StrP(nth(0, m))) &&
			alTruthy(xalXifTraitParamsP(nth(1, m))) &&
			(!(nth(2, m) == nil)) &&
			alTruthy(xalT18MethodEffsP(nth(3, m), eparams)) &&
			((nth(4, m) == nil) || alTruthy(xalXifTraitCtrsP(nth(4, m)))) &&
			alTruthy(xalT15MethodsP(alTail(ms), eparams)))
	}
}

// Validates the supertrait slot: `("<super>" idx ...)` entries indexing the trait's own parameters.
func xalT15SupersP(ss any, n int64) bool {
	if (ss == nil) {
		return true
	} else if (!pairp(ss)) {
		return nil
	} else {
		e := alHead(ss)
		return (pairp(e) &&
			alTruthy(xalXifProperListP(e)) &&
			alTruthy(xalT15StrP(alHead(e))) &&
			pairp(alTail(e)) &&
			alTruthy(xalT15IdxsP(alTail(e), n)) &&
			alTruthy(xalT15SupersP(alTail(ss), n)))
	}
}

// Validates the associated type slot `(("<assoc>" ("<bound>" ...)) ...)`.
func xalT15AssocsP(as any) bool {
	if (as == nil) {
		return true
	} else if (!pairp(as)) {
		return nil
	} else {
		a := alHead(as)
		return (pairp(a) &&
			alTruthy(xalXifProperListP(a)) &&
			(xalListLen(a) == 2) &&
			alTruthy(xalT15StrP(alHead(a))) &&
			alTruthy(xalT15StrsP(nth(1, a))) &&
			alTruthy(xalT15AssocsP(alTail(as))))
	}
}

// Validates a parsed `__xa_trait_meta2` record (mirrors `xa-trmp-valid-trait2-p` in the compiler; length 8 or 9).
func xalT15Trait2P(f any) bool {
	n := xalListLen(f)
	return (((n == 8) || (n == 9)) &&
		((n == 8) || alTruthy(xalT18TraitEffP(nth(8, f)))) &&
		alTruthy(func() any {
			eps := func() any { if (n == 9) { return nth(1, nth(8, f)) }; return nil }()
			return alAnd(
				xalT15NameP(nth(1, f)),
				func() any {
					return alAnd(
						xalT15StrP(nth(2, f)),
						func() any {
							return alAnd(
								pairp(nth(3, f)),
								func() any {
									return alAnd(
										xalT15StrsP(nth(3, f)),
										func() any {
											return alAnd(
												xalT15DistinctP(nth(3, f), map[any]any{}),
												func() any {
													return alAnd(
														pairp(nth(4, f)),
														func() any {
															return alAnd(
																xalT15MethodsP(nth(4, f), eps),
																func() any {
																	return alAnd(
																		xalT15SupersP(nth(5, f), alWrap((xalListLen(nth(3, f)) + xalListLen(eps)))),
																		func() any {
																			return alAnd(
																				(!(alTruthy(xalT15SelfSuperP(nth(5, f), nth(1, f))))),
																				func() any {
																					return alAnd(xalT15AssocsP(nth(6, f)), func() any { return xalT15StrsP(nth(7, f)) })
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
		}()))
}

// A published trait name: a non-empty string that is neither space-led (reserved) nor a keyword.
func xalT15NameP(s any) bool {
	return (alTruthy(xalT15StrP(s)) && (!(alAt(s, 0) == 32)) && (!(alAt(s, 0) == 58)))
}

// Tests that no string of a list repeats (case-insensitively).
func xalT15DistinctP(xs any, seen XalStrset) bool {
	if (xs == nil) {
		return true
	} else if alHas(seen, stringDowncase(alHead(xs))) {
		return nil
	} else {
		return xalT15DistinctP(alTail(xs), alPut(seen, stringDowncase(alHead(xs)), true))
	}
}

// Tests whether a supertrait slot names the trait itself.
func xalT15SelfSuperP(sm any, tlow string) bool {
	if (sm == nil) {
		return nil
	} else if alEqual(stringDowncase(alHead(alHead(sm))), stringDowncase(tlow)) {
		return true
	} else {
		return xalT15SelfSuperP(alTail(sm), tlow)
	}
}

// Tests whether every declared impl variable occurs in the published patterns.
func xalT15IvarsUsedP(ivs XalStrlist, pats any) bool {
	if (ivs == nil) {
		return true
	} else if alTruthy(xalT15MentionsP([]any{pats}, alHead(ivs))) {
		return xalT15IvarsUsedP(alTail(ivs), pats)
	} else {
		return nil
	}
}

// Explicit-stack test of whether a symbol named `nm` (lowercase) occurs in a list of patterns.
func xalT15MentionsP(stk any, nm string) bool {
	if (stk == nil) {
		return nil
	} else if (symbolp(alHead(stk)) && (!(alHead(stk) == nil))) {
		if alEqual(stringDowncase(alStr(alHead(stk))), nm) {
			return true
		} else {
			return xalT15MentionsP(alTail(stk), nm)
		}
	} else if pairp(alHead(stk)) {
		return xalT15MentionsP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), nm)
	} else {
		return xalT15MentionsP(alTail(stk), nm)
	}
}

// Lowercase variable names of a validated `(("<var>" "<trait>" ...) ...)` slot.
func xalT15IvarNames(es any, acc XalStrlist) XalStrlist {
	if (es == nil) {
		return reverse(acc)
	} else {
		return xalT15IvarNames(alTail(es), alCons(stringDowncase(alHead(alHead(es))), acc))
	}
}

// Validates the variable slot: each entry a non-empty proper list of non-effect, non-keyword strings.
func xalT15IvarsP(es any) bool {
	if (es == nil) {
		return true
	} else if (!pairp(es)) {
		return nil
	} else if (pairp(alHead(es)) && alTruthy(xalT18IvarEntryP(alHead(es)))) {
		return xalT15IvarsP(alTail(es))
	} else {
		return nil
	}
}

// Validates the patterns of an impl record: linear (each variable once), every variable declared, anchored (some
// concrete or constructor position whenever the impl declares variables).
func xalT15PatsP(ps any, ivs XalStrlist, seen XalStrset, anchored any) bool {
	if (ps == nil) {
		return (alTruthy(anchored) || (ivs == nil))
	} else if (!pairp(ps)) {
		return nil
	} else if alTruthy(xalT15StrP(alHead(ps))) {
		return xalT15PatsP(alTail(ps), ivs, seen, true)
	} else if (symbolp(alHead(ps)) && (!(alHead(ps) == nil))) {
		v := stringDowncase(alStr(alHead(ps)))
		return (alTruthy(xalT15MemberP(v, ivs)) &&
			(!(alHas(seen, v))) &&
			alTruthy(xalT15PatsP(alTail(ps), ivs, alPut(seen, v, true), anchored)))
	} else if (pairp(alHead(ps)) &&
		alTruthy(xalXifProperListP(alHead(ps))) &&
		symbolp(alHead(alHead(ps))) &&
		pairp(alTail(alHead(ps)))) {
		r := xalT15CtorVars(alTail(alHead(ps)), ivs, seen)
		return ((!(r == nil)) && alTruthy(xalT15PatsP(alTail(ps), ivs, alTail(r), true)))
	} else {
		return nil
	}
}

// Adds the distinct declared variables of one constructor pattern to `seen`, or nil when one is not a fresh
// declared variable.
func xalT15CtorVars(vs any, ivs XalStrlist, seen XalStrset) any {
	if (vs == nil) {
		return alCons(true, seen)
	} else if (!(symbolp(alHead(vs)) && (!(alHead(vs) == nil)))) {
		return nil
	} else {
		v := stringDowncase(alStr(alHead(vs)))
		if (alHas(seen, v) || (!(alTruthy(xalT15MemberP(v, ivs))))) {
			return nil
		} else {
			return xalT15CtorVars(alTail(vs), ivs, alPut(seen, v, true))
		}
	}
}

// Tests whether a string is in a list.
func xalT15MemberP(s string, xs XalStrlist) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(s, alHead(xs)) {
		return true
	} else {
		return xalT15MemberP(s, alTail(xs))
	}
}

// Validates the binding slot `(("<assoc>" <type>) ...)`.
func xalT15BindsP(bs any) bool {
	if (bs == nil) {
		return true
	} else if (!pairp(bs)) {
		return nil
	} else {
		b := alHead(bs)
		return (pairp(b) &&
			alTruthy(xalXifProperListP(b)) &&
			(xalListLen(b) == 2) &&
			alTruthy(xalT15StrP(alHead(b))) &&
			(!(nth(1, b) == nil)) &&
			alTruthy(xalT15BindsP(alTail(bs))))
	}
}

// Validates a parsed `__xa_impl_meta2` record (mirrors `xa-trmp-valid-impl2-p` in the compiler; length 6 or 7).
func xalT15Impl2P(f any) bool {
	n := xalListLen(f)
	return (((n == 6) || (n == 7)) &&
		alTruthy(xalT15NameP(nth(1, f))) &&
		pairp(nth(2, f)) &&
		alTruthy(xalXifProperListP(nth(2, f))) &&
		alTruthy(xalXifProperListP(nth(4, f))) &&
		alTruthy(xalT15IvarsP(nth(4, f))) &&
		alTruthy(func() any {
			ivs := xalT15IvarNames(nth(4, f), nil)
			return alAnd(
				xalT15PatsP(nth(2, f), ivs, map[any]any{}, nil),
				func() any {
					return alAnd(
						xalT15IvarsUsedP(ivs, nth(2, f)),
						func() any {
							return alAnd(
								xalXifProperListP(nth(3, f)),
								func() any {
									return alAnd(
										xalXifImplMethodsP(nth(3, f)),
										func() any {
											return alAnd(
												xalXifProperListP(nth(5, f)),
												func() any {
													return alAnd(
														xalT15BindsP(nth(5, f)),
														func() any {
															return alOr((n == 6), func() any { return xalT18ImplEffP(nth(6, f), ivs) })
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
		}()))
}

// `xal-xif-valid-meta-p` arm for Wave-T15/T18/T21 heads: meta2 records, newtype metadata, and the feature marker.
func xalXifValidMeta2P(h string, m string, f any) bool {
	if alEqual(h, "__xa_trait_meta2") {
		return (alTruthy(stringEqAt(m, 0, "(__xa_trait_meta2 ")) && alTruthy(xalT15Trait2P(f)))
	} else if alEqual(h, "__xa_impl_meta2") {
		return (alTruthy(stringEqAt(m, 0, "(__xa_impl_meta2 ")) && alTruthy(xalT15Impl2P(f)))
	} else if alEqual(h, "__xa_newtype_meta") {
		return xalT21aMetaP(m, f)
	} else if alEqual(h, "__xa_xif_feat") {
		return xalT18FeatMarkerP(m)
	} else {
		return nil
	}
}

// Member names (`(name . trait)`) one meta2 trait record declares: its methods and its associated types, which
// share one program-wide namespace, so a collision across units is caught like a method collision.
func xalT15Trait2Members(f any, acc []any) []any {
	n := func() any { if pairp(f) { return xalListLen(f) }; return 0 }()
	if (((n == 8) || (n == 9)) && stringp(nth(1, f))) {
		return xalT15AssocNames(nth(6, f), nth(1, f), xalT15AssocNames(nth(4, f), nth(1, f), acc))
	} else {
		return acc
	}
}

// Pairs each associated type name of a record with its trait.
func xalT15AssocNames(as any, tname string, acc []any) []any {
	if (!pairp(as)) {
		return acc
	} else {
		return xalT15AssocNames(
			alTail(as),
			tname,
			func() any { if (pairp(alHead(as)) && stringp(alHead(alHead(as)))) { return alCons(alCons(alHead(alHead(as)), tname), acc) }; return acc }(),
		)
	}
}

// One impl target of a unit: `(vec trait patterns display unit-index)`, or nil for a record that names none.
// A Wave-T11 record contributes its single type (concrete) or constructor (a constructor pattern).
func xalT15ImplTarget(m string, idx int64) any {
	h := xalT15MetaHead(m)
	r := func() any { if (alEqual(h, "__xa_impl_meta") || alEqual(h, "__xa_impl_meta2")) { return tryParseLisp(m) }; return nil }()
	f := func() any { if (alTruthy(r) && alEq(alAt(r, 0), alSym("ok")) && pairp(alAt(r, 1))) { return alHead(alAt(r, 1)) }; return nil }()
	if (!(pairp(f) && (xalListLen(f) >= 3) && stringp(nth(1, f)))) {
		return nil
	} else if alEqual(h, "__xa_impl_meta2") {
		return []any{nth(1, f), nth(2, f), xalT15PatsShow(nth(2, f), nil), idx}
	} else if (!(stringp(nth(2, f)))) {
		return nil
	} else if (xalListLen(f) == 5) {
		return []any{
			nth(1, f),
			[]any{[]any{alSym(nth(2, f)), alSym("__xal_any")}},
			alCat("(", nth(2, f), " ...)"),
			idx,
		}
	} else {
		return []any{nth(1, f), []any{nth(2, f)}, nth(2, f), idx}
	}
}

// Display of a published pattern tuple in diagnostics, `(i64 str)` / `((pair a b) str)`.
func xalT15PatsShow(ps any, acc XalStrlist) string {
	if (!pairp(ps)) {
		return alCat("(", stringJoin(reverse(acc), " "), ")")
	} else {
		return xalT15PatsShow(
			alTail(ps),
			alCons(func() any { if stringp(alHead(ps)) { return alHead(ps) }; return formatSexp(alHead(ps)) }(), acc),
		)
	}
}

// Tests whether two published patterns unify: a variable symbol with anything, two key strings iff equal, two
// constructor patterns iff their heads (and, when known, arities) agree; a key string never unifies with a
// constructor pattern (a concrete impl target is a named type).
func xalT15PatUnifyP(p any, q any) bool {
	if (symbolp(p) || symbolp(q)) {
		return true
	} else if (stringp(p) && stringp(q)) {
		return alEqual(p, q)
	} else if (pairp(p) && pairp(q)) {
		return (alEqual(stringDowncase(alStr(alHead(p))), stringDowncase(alStr(alHead(q)))) &&
			(alEq(xalT15Nth1(p), alSym("__xal_any")) ||
				alEq(xalT15Nth1(q), alSym("__xal_any")) ||
				(xalListLen(p) == xalListLen(q))))
	} else {
		return nil
	}
}

// Second element of a list, or nil.
func xalT15Nth1(x any) any {
	if (pairp(x) && pairp(alTail(x))) {
		return alHead(alTail(x))
	} else {
		return nil
	}
}

// Tests whether two pattern tuples overlap position-wise.
func xalT15OverlapP(ps any, qs any) bool {
	if ((ps == nil) && (qs == nil)) {
		return true
	} else if ((!pairp(ps)) || (!pairp(qs))) {
		return nil
	} else if alTruthy(xalT15PatUnifyP(alHead(ps), alHead(qs))) {
		return xalT15OverlapP(alTail(ps), alTail(qs))
	} else {
		return nil
	}
}

// Compares one target against every earlier target of the same trait from a different unit.
func xalT15OverlapOne(tg any, prev []any, paths XalStrlist) any {
	if (prev == nil) {
		return nil
	} else if (alEqual(alAt(tg, 0), alAt(alHead(prev), 0)) &&
		(!(alAt(tg, 3) == alAt(alHead(prev), 3))) &&
		alTruthy(xalT15OverlapP(alAt(tg, 1), alAt(alHead(prev), 1)))) {
		return alCat("Link error: overlapping impls of trait ", alAt(tg, 0), ": ", alAt(alHead(prev), 2), " in ", nth(alAt(alHead(prev), 3), paths), " and ", alAt(tg, 2), " in ", nth(alAt(tg, 3), paths))
	} else {
		return xalT15OverlapOne(tg, alTail(prev), paths)
	}
}

// Walks every impl record of one unit against the targets collected so far; returns `(error . targets)`.
func xalT15OverlapUnit(ms XalStrlist, idx int64, prev []any, paths XalStrlist) any {
	if (ms == nil) {
		return alCons(nil, prev)
	} else {
		tg := xalT15ImplTarget(alHead(ms), idx)
		if (tg == nil) {
			return xalT15OverlapUnit(alTail(ms), idx, prev, paths)
		} else {
			e := xalT15OverlapOne(tg, prev, paths)
			if alTruthy(e) {
				return alCons(e, prev)
			} else {
				return xalT15OverlapUnit(alTail(ms), idx, alCons(tg, prev), paths)
			}
		}
	}
}

// Manifest-wide coherence: applies the overlap test to every pair of impl records of one trait published by
// different units (concrete vs concrete, concrete vs pattern, pattern vs pattern). Returns an error string or nil.
func xalT15OverlapCheck(i int64, n int64, imap XalIdxvecmap, paths XalStrlist, prev []any) any {
	if (i >= n) {
		return nil
	} else {
		r := xalT15OverlapUnit(alAt(alGet(imap, i), 1), i, prev, paths)
		if alTruthy(alHead(r)) {
			return alHead(r)
		} else {
			return xalT15OverlapCheck(alWrap((i + 1)), n, imap, paths, alTail(r))
		}
	}
}

// Wave-T15 linker checks: well-formed meta2 records and the feature marker accepted, malformed ones (wrong slot
// counts, a non-linear or unanchored pattern, an out-of-range supertrait index, an undeclared variable, a bad
// binding, a capitalized head) rejected; exact head matching; associated types counted as trait members; and the
// manifest-wide overlap pass rejecting concrete vs pattern and pattern vs pattern overlaps across units only.
func xalRunSelfTestT15() *string {
	tr2 := "(__xa_trait_meta2 \"convert\" \"Convert\" (\"a\" \"b\") ((\"convert\" ((\"x\" a)) b nil nil)) () () ())"
	seq2 := "(__xa_trait_meta2 \"seq\" \"Seq\" (\"c\") ((\"seq-len\" ((\"xs\" c)) i64 nil nil)) () ((\"elem\" (\"show\"))) (\"seq-len\"))"
	im2 := "(__xa_impl_meta2 \"convert\" (\"i64\" \"str\") ((\"convert\" \"__xat_impl_convert_i64__str_convert\")) () ())"
	pm2 := "(__xa_impl_meta2 \"convert\" ((pair a b) \"str\") ((\"convert\" \"__xat_bimpl_convert_pair__str_convert\")) ((\"a\" \"show\") (\"b\")) ())"
	bl2 := "(__xa_impl_meta2 \"convert\" (a \"str\") () ((\"a\")) ())"
	sb2 := "(__xa_impl_meta2 \"seq\" ((list a)) () ((\"a\")) ((\"elem\" a)))"
	bad := []any{
		"(__xa_trait_meta2 \"convert\" \"Convert\" (\"a\" \"b\") ((\"convert\" ((\"x\" a)) b nil nil)) ((\"s\" 2)) () ())",
		"(__xa_trait_meta2 \"convert\" \"Convert\" () ((\"convert\" ((\"x\" a)) b nil nil)) () () ())",
		"(__xa_trait_meta2 \"convert\" \"Convert\" (\"a\") ((\"convert\" ((\"x\" a)) b nil)) () () ())",
		"(__xa_impl_meta2 \"convert\" ((pair a a) \"str\") () ((\"a\")) ())",
		"(__xa_impl_meta2 \"convert\" (a b) () ((\"a\") (\"b\")) ())",
		"(__xa_impl_meta2 \"convert\" (z \"str\") () ((\"a\")) ())",
		"(__xa_impl_meta2 \"seq\" ((list a)) () ((\"a\")) ((\"elem\")))",
		"(__XA_IMPL_META2 \"convert\" (\"i64\" \"str\") () () ())",
		"(__xa_xif_feat \"t16\")",
	}
	paths := []any{"a.xao", "b.xao", "c.xao"}
	imap := alPut(alPut(alPut(map[any]any{}, 0, []any{nil, []any{tr2, pm2}}), 1, []any{nil, []any{im2}}), 2, []any{nil, []any{bl2}})
	if (!(alTruthy(xalXifValidMetaP(tr2)) &&
		alTruthy(xalXifValidMetaP(seq2)) &&
		alTruthy(xalXifValidMetaP(im2)) &&
		alTruthy(xalXifValidMetaP(pm2)) &&
		alTruthy(xalXifValidMetaP(bl2)) &&
		alTruthy(xalXifValidMetaP(sb2)) &&
		alTruthy(xalXifValidMetaP("(__xa_xif_feat \"t15\")")))) {
		return "Self-test failed: XIF1 rejected a well-formed Wave-T15 meta2 record or the feature marker"
	} else if alTruthy(xalStAnyValidMetaP(bad)) {
		return "Self-test failed: XIF1 accepted a malformed Wave-T15 meta2 record"
	} else if (!(alEqual(xalT15MetaHead(im2), "__xa_impl_meta2") &&
		alEqual(xalT15MetaHead("(__xa_impl_meta \"ord\" \"i64\" ())"), "__xa_impl_meta") &&
		(xalXifMetaDupKey(im2) == nil))) {
		return "Self-test failed: Wave-T15 exact head matching"
	} else if (!(alEqual(xalXifTraitMethodsOf([]any{seq2}, nil), []any{alCons("elem", "seq"), alCons("seq-len", "seq")}))) {
		return "Self-test failed: associated types are not counted as trait members"
	} else if (!(alTruthy(xalStHasP(
		xalT15OverlapCheck(0, 3, imap, paths, nil),
		"overlapping impls of trait convert: (i64 str) in b.xao",
	)))) {
		return "Self-test failed: a concrete impl overlapping a parameterized impl of another unit was accepted"
	} else if (!(alTruthy(xalStHasP(xalT15OverlapCheck(0, 3, alPut(imap, 1, []any{nil, nil}), paths, nil), "in c.xao")))) {
		return "Self-test failed: two parameterized impls overlapping across units were accepted"
	} else if (!(xalT15OverlapCheck(0, 1, imap, paths, nil) == nil)) {
		return "Self-test failed: impls of one unit were reported by the manifest-wide overlap pass"
	} else if (!(alTruthy(xalT15WhereP(
		[]any{
			[]any{alSym("seq"), alSym("c")},
			[]any{alSym("="), []any{alSym("elem"), alSym("c")}, []any{alSym("f64-vec"), 4}},
		},
	)))) {
		return "Self-test failed: XIF1 rejected a length-indexed vector type in a :where constraint"
	} else if (alTruthy(xalT15WhereP([]any{[]any{alSym("="), []any{alSym("elem"), alSym("c")}, []any{alSym("f64-vec"), -1}}})) ||
		alTruthy(xalT15WhereP([]any{[]any{alSym("="), []any{alSym("elem"), alSym("c")}, []any{alSym("f64-vec"), 1.5}}}))) {
		return "Self-test failed: XIF1 accepted a negative or floating-point literal in a :where constraint"
	} else {
		return nil
	}
}

// A `:where` constraint tail of a published template header (Wave-T15): at least one constraint, each a proper
// list `(Trait T ...)` or `(= (Assoc T ...) T)` of type expressions (mirrors `xa-trmp-tgx-where-p`).
func xalT15WhereP(cs any) bool {
	return (pairp(cs) && alTruthy(xalT15ConsP(cs)))
}

// Each constraint of a `:where` tail.
func xalT15ConsP(cs any) bool {
	if (cs == nil) {
		return true
	} else if (pairp(cs) &&
		pairp(alHead(cs)) &&
		alTruthy(xalXifProperListP(alHead(cs))) &&
		symbolp(alHead(alHead(cs))) &&
		(!(alHead(alHead(cs)) == nil)) &&
		pairp(alTail(alHead(cs))) &&
		alTruthy(xalT15TyxP([]any{alTail(alHead(cs))}))) {
		return xalT15ConsP(alTail(cs))
	} else {
		return nil
	}
}

// Explicit-stack test that a list of type expressions holds only symbols, non-negative integers and proper lists
// (accepting length-indexed vector counts such as `(f64-vec 4)` in `:where` constraints).
func xalT15TyxP(stk any) bool {
	if (stk == nil) {
		return true
	} else if (alHead(stk) == nil) {
		return xalT15TyxP(alTail(stk))
	} else if symbolp(alHead(stk)) {
		return xalT15TyxP(alTail(stk))
	} else if (numberp(alHead(stk)) && (!f64p(alHead(stk))) && (alHead(stk) >= 0)) {
		return xalT15TyxP(alTail(stk))
	} else if (pairp(alHead(stk)) && alTruthy(xalXifProperListP(alHead(stk)))) {
		return xalT15TyxP(xalT15App(alHead(stk), alTail(stk)))
	} else {
		return nil
	}
}

// `xs` followed by `ys`.
func xalT15App(xs any, ys any) any {
	if (xs == nil) {
		return ys
	} else {
		return xalT15AppRev(reverse(xs), ys)
	}
}

// Prepends the reversed list `rx` onto `ys`.
func xalT15AppRev(rx any, ys any) any {
	if (rx == nil) {
		return ys
	} else {
		return xalT15AppRev(alTail(rx), alCons(alHead(rx), ys))
	}
}

