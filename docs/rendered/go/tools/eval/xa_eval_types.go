// [Alien pure view (go) | 196 fns, 0 structs | 1 effectful]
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

// Parses a (type Alias ...) or (type (Alias tp1 ...) ...) header into #(name arity tparams), rejecting reserved or invalid names.
func xaeParseTypeAliasHdr(hdr any) any {
	if (symbolp(hdr) && (!(hdr == nil))) {
		raw := alStr(hdr)
		_sp := xaeT15ChkNoLeadSpace(raw)
		low := stringDowncase(raw)
		if ((alLen(raw) == 0) ||
			alTruthy(xaeSymBangP(hdr)) ||
			alTruthy(xaeUserTypeNameClashP(hdr)) ||
			alTruthy(xaeT15KwSymP(low))) {
			return xaeRaise(alCat("Type error: invalid type alias name ", raw))
		} else {
			return []any{low, 0, nil}
		}
	} else if pairp(hdr) {
		if (xaeProperListLenLoop(hdr, 0) < 0) {
			return xaeRaise("Type error: malformed type alias header")
		} else if ((!symbolp(alHead(hdr))) || (alHead(hdr) == nil)) {
			return xaeRaise("Type error: invalid type alias header")
		} else {
			raw := alStr(alHead(hdr))
			_sp := xaeT15ChkNoLeadSpace(raw)
			low := stringDowncase(raw)
			if ((alLen(raw) == 0) ||
				alTruthy(xaeSymBangP(alHead(hdr))) ||
				alTruthy(xaeUserTypeNameClashP(alHead(hdr))) ||
				alTruthy(xaeT15KwSymP(low))) {
				return xaeRaise(alCat("Type error: invalid type alias name ", raw))
			} else if (!pairp(alTail(hdr))) {
				return xaeRaise(alCat("Type error: generic ", low, " expects at least 1 type parameter"))
			} else {
				tps := xaeParseTparamsLoop(alTail(hdr), low, map[any]any{}, nil)
				return []any{low, xaeProperListLenLoop(tps, 0), tps}
			}
		}
	} else {
		return xaeRaise("Type error: invalid type alias header")
	}
}

// Scans for the rightmost '/' in a qualified name to separate module prefix from local type name.
func xaeSplitModPrefixLoop(s string, i int64, last int64) XaeStrPair {
	if (i >= alLen(s)) {
		if (last < 0) {
			return alCons("", s)
		} else {
			return alCons(alSub(s, 0, alWrap((last + 1))), alSub(s, alWrap((last + 1)), alLen(s)))
		}
	} else {
		return xaeSplitModPrefixLoop(
			s,
			alWrap((i + 1)),
			func() any { if (alAt(s, i) == 47) { return i }; return last }(),
		)
	}
}

// Splits a possibly module-qualified type name into (prefix-with-slash . base-name).
func xaeSplitModPrefix(s string) XaeStrPair {
	return xaeSplitModPrefixLoop(s, 0, -1)
}

// Queries the registered generic type-parameter arity for a declared struct, data type, or type alias.
func xaeLookupTdeclArity(nm string, smap XaeSymMap) any {
	hit := alGet(smap, alSym(alCat("__typ_decl:", nm)))
	if (!(hit == nil)) {
		return hit
	} else {
		return nil
	}
}

// Queries the ordered formal parameter list (value type vars and `!e` effect vars) of a declared generic type.
func xaeLookupTdeclParams(nm string, smap XaeSymMap) any {
	return alGet(smap, alSym(alCat("__typ_params:", nm)))
}

// Looks up a registered type alias record #(tparams rhs) by lowercase name, skipping symbol interning when no aliases exist.
func xaeLookupAlias(nm string, smap XaeSymMap) any {
	if (alGet(smap, alSym("__xae_has_alias")) == nil) {
		return nil
	} else {
		return alGet(smap, alSym(alCat("__typ_alias:", nm)))
	}
}

// Collects all alias names referenced across a list of type expressions for cycle detection.
func xaeAliasRefsList(xs any, tpset XaeStrSet, smap XaeSymMap, acc XaeStrList) XaeStrList {
	if (!pairp(xs)) {
		return acc
	} else {
		return xaeAliasRefsList(alTail(xs), tpset, smap, xaeAliasRefsLoop(alHead(xs), tpset, smap, acc))
	}
}

// Walks a type expression collecting every referenced type alias name while ignoring bound type parameters.
// A Wave-T12 singleton contributes nothing and a refinement contributes only its base: the binder is a local
// binding and the predicates are ordinary value expressions, so neither names a type.
func xaeAliasRefsLoop(texpr any, tpset XaeStrSet, smap XaeSymMap, acc XaeStrList) XaeStrList {
	if (texpr == nil) {
		return acc
	} else if symbolp(texpr) {
		if alTruthy(xaeSymBangP(texpr)) {
			return acc
		} else {
			s := stringDowncase(alStr(texpr))
			if (alHas(tpset, s) || (xaeLookupAlias(s, smap) == nil)) {
				return acc
			} else {
				return alCons(s, acc)
			}
		}
	} else if alTruthy(xaeT12QuoteTypeP(texpr)) {
		return acc
	} else if alTruthy(xaeT18bDynFormP(texpr)) {
		return xaeT18bAliasRefsDyn(texpr, tpset, smap, acc)
	} else if alTruthy(xaeT15RecordFormP(texpr)) {
		return xaeT15AliasRefsRecord(texpr, tpset, smap, acc)
	} else if alTruthy(xaeT12RefineP(texpr, smap, tpset)) {
		return xaeAliasRefsLoop(alHead(texpr), tpset, smap, acc)
	} else if (pairp(texpr) &&
		(xaeProperListLenLoop(texpr, 0) >= 0) &&
		symbolp(alHead(texpr)) &&
		(!(alHead(texpr) == nil))) {
		hd := alHead(texpr)
		hs := stringDowncase(alStr(hd))
		args := alTail(texpr)
		acc1 := func() any { if (alTruthy(xaeSymBangP(hd)) || (xaeLookupAlias(hs, smap) == nil)) { return acc }; return alCons(hs, acc) }()
		if ((alEqual(hs, "fn") || alEqual(hs, "function")) &&
			pairp(args) &&
			pairp(alTail(args)) &&
			((alTail(alTail(args)) == nil) || (alTail(alTail(alTail(args))) == nil))) {
			return xaeAliasRefsLoop(
				alHead(alTail(args)),
				tpset,
				smap,
				xaeAliasRefsList(alHead(args), tpset, smap, acc1),
			)
		} else {
			return xaeAliasRefsList(args, tpset, smap, acc1)
		}
	} else if pairp(texpr) {
		return xaeAliasRefsLoop(alTail(texpr), tpset, smap, xaeAliasRefsLoop(alHead(texpr), tpset, smap, acc))
	} else {
		return acc
	}
}

// Runs DFS cycle detection over a list of alias dependency names, threading the completed-node set.
func xaeAliasCheckDfsList(refs XaeStrList, visiting XaeStrSet, done XaeStrSet, smap XaeSymMap) XaeStrSet {
	if (refs == nil) {
		return done
	} else {
		return xaeAliasCheckDfsList(
			alTail(refs),
			visiting,
			xaeAliasCheckDfs(alHead(refs), visiting, done, smap),
			smap,
		)
	}
}

// Detects direct or mutual cycles in type alias definitions via DFS and raises a Type error on cycles.
func xaeAliasCheckDfs(nm string, visiting XaeStrSet, done XaeStrSet, smap XaeSymMap) XaeStrSet {
	if alHas(visiting, nm) {
		return xaeRaise(alCat("Type error: cyclic type alias ", nm))
	} else if alHas(done, nm) {
		return done
	} else {
		arec := xaeLookupAlias(nm, smap)
		if (arec == nil) {
			return alNarrow[XaeStrSet](alPut(done, nm, true))
		} else {
			tpset := xaeTparamSet(alAt(arec, 0), map[any]any{})
			rhs := alAt(arec, 1)
			refs := xaeAliasRefsLoop(rhs, tpset, smap, nil)
			done1 := xaeAliasCheckDfsList(refs, alPut(visiting, nm, true), done, smap)
			return alNarrow[XaeStrSet](alPut(done1, nm, true))
		}
	}
}

// Checks all registered type alias names in a batch for direct or mutual dependency cycles.
func xaeAliasCheckAll(names XaeStrList, done XaeStrSet, smap XaeSymMap) XaeStrSet {
	if (names == nil) {
		return done
	} else {
		return xaeAliasCheckAll(
			alTail(names),
			xaeAliasCheckDfs(alHead(names), map[any]any{}, done, smap),
			smap,
		)
	}
}

// True when a closed union's member list has a non-nil member: `nil` only spells nullability, so the
// all-nil `(or nil nil)` names no type and is rejected exactly as the compiler rejects it.
func xaeUnionHasNonnilP(xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if (!(alHead(xs) == nil)) {
		return true
	} else {
		return xaeUnionHasNonnilP(alTail(xs))
	}
}

// Non-nil members of a closed union's member list, in order: a `nil` member only marks the union nullable, so a
// type-shape test checks the other members alone (`(or nil i64)` is a type, exactly as in the compiler).
func xaeUnionNonnilMembers(xs any, acc any) []any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else if (alHead(xs) == nil) {
		return xaeUnionNonnilMembers(alTail(xs), acc)
	} else {
		return xaeUnionNonnilMembers(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Validates closed-union members: the nullable `nil` member is allowed, every other member is an ordinary
// type argument (so a !unique member is rejected like any other nested uniqueness annotation).
func xaeValidateUnionMembers(xs any, smap any, tpset any, effset any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		if (alHead(xs) == nil) {
			_ = true
		} else {
			xaeValidateTypeExpr(alHead(xs), smap, tpset, effset, true, nil)
		}
		return xaeValidateUnionMembers(alTail(xs), smap, tpset, effset)
	} else {
		return xaeRaise("Type error: malformed type argument list")
	}
}

// Shape-only closed-union member check for the !-annotation pass, keeping the nullable `nil` member legal.
func xaeValidateUnionMembersShape(xs any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		if (alHead(xs) == nil) {
			_ = true
		} else {
			xaeValidateTypeExprBangsIn(alHead(xs), nil, nil)
		}
		return xaeValidateUnionMembersShape(alTail(xs))
	} else {
		return xaeRaise("Type error: malformed type argument list")
	}
}

// Validates every element of a type argument list against declared types, arities, and in-scope type/effect parameters (forbidding nested (values ...)).
func xaeValidateTypeList(xs any, smap any, tpset any, effset any, intarg any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		xaeValidateTypeExpr(alHead(xs), smap, tpset, effset, intarg, nil)
		return xaeValidateTypeList(alTail(xs), smap, tpset, effset, intarg)
	} else {
		return xaeRaise("Type error: malformed type argument list")
	}
}

// Strictly validates a surface type expression: !-uniqueness, return-only (values ...), builtin/user/alias arities, fn/eff types, and scoped type params.
func xaeValidateTypeExpr(texpr any, smap any, tpset any, effset any, intarg any, allowVal any) any {
	if (texpr == nil) {
		if alTruthy(intarg) {
			return xaeRaise("Type error: invalid type argument nil")
		} else {
			return true
		}
	} else if symbolp(texpr) {
		s := stringDowncase(alStr(texpr))
		if alTruthy(xaeSymBangP(texpr)) {
			if ((alLen(s) > 1) && alHas(smap, alSym(alCat("__nt_erased:", alSub(s, 1, alLen(s)))))) {
				return xaeT21aValidateQualSym(nil, alSub(s, 1, alLen(s)), smap, intarg)
			} else if alTruthy(intarg) {
				return xaeRaise("Type error: uniqueness annotation ! is only allowed at top level")
			} else if alEqual(s, "!record") {
				return xaeRaise("Type error: !record must be applied as (!record (:k T) ...)")
			} else {
				xaeCheckBangType(texpr)
				return true
			}
		} else if (alTruthy(xaeT21aSymAmpP(texpr)) &&
			alHas(smap, alSym(alCat("__nt_erased:", alSub(s, 1, alLen(s)))))) {
			return xaeT21aValidateQualSym(true, alSub(s, 1, alLen(s)), smap, intarg)
		} else if alTruthy(xaeAtomicTypeSymP(texpr)) {
			if (alTruthy(intarg) && (alEqual(s, "t") || alEqual(s, "nil") || alEqual(s, "_"))) {
				return xaeRaise(alCat("Type error: invalid type argument ", s))
			} else {
				return true
			}
		} else if alTruthy(xaeKnownTypeSymP(texpr)) {
			return xaeRaise(alCat("Type error: invalid type expression ", s))
		} else if alHas(tpset, s) {
			return true
		} else {
			ar := xaeLookupTdeclArity(s, smap)
			if (ar == nil) {
				return xaeRaise(alCat("Type error: unknown type ", s))
			} else if (ar == 0) {
				return true
			} else {
				return xaeRaise(alCat("Type error: type ", s, " expects ", alStr(ar), func() any { if (ar == 1) { return " type argument, got 0" }; return " type arguments, got 0" }()))
			}
		}
	} else if pairp(texpr) {
		if (!((xaeProperListLenLoop(texpr, 0) >= 0) && symbolp(alHead(texpr)) && (!(alHead(texpr) == nil)))) {
			return xaeRaise(alCat("Type error: invalid type expression ", xaeFormatSexp(texpr)))
		} else {
			hd := alHead(texpr)
			args := alTail(texpr)
			rawH := stringDowncase(alStr(hd))
			isb := xaeSymBangP(hd)
			isa := xaeT21aSymAmpP(hd)
			isQnt := alAnd(
				alOr(isb, func() any { return isa }),
				func() any {
					return ((alLen(rawH) > 1) && alHas(smap, alSym(alCat("__nt_erased:", alSub(rawH, 1, alLen(rawH))))))
				},
			)
			s := func() any {
				if alTruthy(isQnt) {
					return alSub(rawH, 1, alLen(rawH))
				} else if alTruthy(isb) {
					return xaeCheckBangType(hd)
				} else {
					return rawH
				}
			}()
			n := xaeProperListLenLoop(args, 0)
			if alTruthy(isQnt) {
				return xaeT21aValidateQualApp(isa, s, args, smap, tpset, effset, intarg)
			} else if alTruthy(xaeT12QuoteTypeP(texpr)) {
				xaeT12ChkSingleton(texpr)
				return true
			} else if alTruthy(xaeT15RecordHeadP(s)) {
				return xaeT15ValidateRecord(texpr, smap, tpset, effset, intarg, isb, 0)
			} else if alTruthy(xaeT12RefineP(texpr, smap, tpset)) {
				return xaeT12ValidateRefine(texpr, smap, tpset, effset)
			} else if (alTruthy(isb) && alTruthy(intarg)) {
				return xaeRaise("Type error: uniqueness annotation ! is only allowed at top level")
			} else if (alTruthy(isb) && alEqual(s, "vec")) {
				if (n == 1) {
					return xaeValidateTypeExpr(alHead(args), smap, tpset, effset, true, nil)
				} else if alTruthy(xaeVecLenFormP(args, n, "!vec")) {
					xaeT21ChkLenScope(alHead(alTail(args)), tpset, texpr)
					return xaeValidateTypeExpr(alHead(args), smap, tpset, effset, true, nil)
				} else {
					return xaeRaise("Type error: !vec expects 1 type argument")
				}
			} else if (alTruthy(isb) && alEqual(s, "map")) {
				if (!(n == 2)) {
					return xaeRaise("Type error: !map expects 2 type arguments")
				} else {
					return xaeValidateTypeList(args, smap, tpset, effset, true)
				}
			} else if (alTruthy(isb) && alTruthy(xaeTypedVecHeadP(s))) {
				if alTruthy(xaeTypedVecLenFormP(args, n, alCat("!", s))) {
					return xaeT21ChkLenScope(alHead(args), tpset, texpr)
				} else {
					return xaeRaise(alCat("Type error: uniqueness annotation !", s, " cannot be parameterized"))
				}
			} else if alTruthy(isb) {
				return xaeRaise(alCat("Type error: uniqueness annotation !", s, " cannot be parameterized"))
			} else if alEqual(s, "vec") {
				if (n == 1) {
					return xaeValidateTypeExpr(alHead(args), smap, tpset, effset, true, nil)
				} else if alTruthy(xaeVecLenFormP(args, n, "vec")) {
					xaeT21ChkLenScope(alHead(alTail(args)), tpset, texpr)
					return xaeValidateTypeExpr(alHead(args), smap, tpset, effset, true, nil)
				} else {
					return xaeRaise("Type error: vec expects 1 type argument")
				}
			} else if alTruthy(xaeTypedVecHeadP(s)) {
				if alTruthy(xaeTypedVecLenFormP(args, n, s)) {
					return xaeT21ChkLenScope(alHead(args), tpset, texpr)
				} else {
					return xaeRaise(alCat("Type error: type ", s, " expects 0 type arguments, got ", alStr(n)))
				}
			} else if (alEqual(s, "list") || alEqual(s, "pvec") || alEqual(s, "?") || alEqual(s, "future")) {
				if (!(n == 1)) {
					return xaeRaise(alCat("Type error: ", s, " expects 1 type argument"))
				} else {
					return xaeValidateTypeExpr(alHead(args), smap, tpset, effset, true, nil)
				}
			} else if (alEqual(s, "map") || alEqual(s, "pair")) {
				if (!(n == 2)) {
					return xaeRaise(alCat("Type error: ", s, " expects 2 type arguments"))
				} else {
					return xaeValidateTypeList(args, smap, tpset, effset, true)
				}
			} else if alEqual(s, "pid") {
				if (!(n == 1)) {
					return xaeRaise("Type error: pid expects 1 type argument")
				} else {
					return xaeValidateTypeExpr(alHead(args), smap, tpset, effset, true, nil)
				}
			} else if alEqual(s, "or") {
				if (n < 2) {
					return xaeRaise("Type error: or expects at least 2 type arguments")
				} else if (!alTruthy(xaeUnionHasNonnilP(args))) {
					return xaeRaise("Type error: union type or cannot contain only nil")
				} else {
					return xaeValidateUnionMembers(args, smap, tpset, effset)
				}
			} else if alEqual(s, "values") {
				if (!alTruthy(allowVal)) {
					return xaeRaise(alCat("Type error: (values ...) is only allowed as a return type, got ", xaeFormatSexp(texpr)))
				} else if (n < 1) {
					return xaeRaise("Type error: values expects at least 1 type argument")
				} else {
					return xaeValidateTypeList(args, smap, tpset, effset, true)
				}
			} else if alEqual(s, "tuple") {
				if (n < 1) {
					return xaeRaise("Type error: tuple expects at least 1 type argument")
				} else {
					return xaeValidateTypeList(args, smap, tpset, effset, true)
				}
			} else if alEqual(s, "struct") {
				if ((!(n == 1)) || (!symbolp(alHead(args))) || (alHead(args) == nil)) {
					return xaeRaise("Type error: invalid struct type specifier")
				} else {
					return true
				}
			} else if alEqual(s, "dyn") {
				return xaeT18bValidateDynType(args, smap, tpset, effset)
			} else if (alEqual(s, "fn") || alEqual(s, "function")) {
				if (((!(n == 2)) && (!(n == 3))) || (xaeProperListLenLoop(alHead(args), 0) < 0)) {
					return xaeRaise(alCat("Type error: invalid ", s, " type specifier"))
				} else {
					xaeValidateTypeList(alHead(args), smap, tpset, effset, true)
					xaeValidateTypeExpr(alHead(alTail(args)), smap, tpset, effset, true, true)
					if (n == 3) {
						return xaeValidateFnEff(nth(2, args), effset)
					} else {
						return true
					}
				}
			} else {
				ar := xaeLookupTdeclArity(s, smap)
				if (!(ar == nil)) {
					if (!(n == ar)) {
						return xaeRaise(alCat("Type error: type ", s, " expects ", alStr(ar), func() any { if (ar == 1) { return " type argument, got " }; return " type arguments, got " }(), alStr(n)))
					} else {
						return xaeValidateTargListPos(
							args,
							xaeLookupTdeclParams(s, smap),
							(!(xaeLookupAlias(s, smap) == nil)),
							s,
							smap,
							tpset,
							effset,
						)
					}
				} else if alTruthy(xaeT15AssocProjValidP(s, args, smap, tpset, effset)) {
					return true
				} else if alTruthy(xaeKnownTypeSymP(hd)) {
					return xaeRaise(alCat("Type error: type ", s, " expects 0 type arguments, got ", alStr(n)))
				} else {
					return xaeRaise(alCat("Type error: unknown parameterized type ", s))
				}
			}
		}
	} else {
		return xaeRaise(alCat("Type error: invalid type expression ", xaeFormatSexp(texpr)))
	}
}

// Builds a simultaneous type-parameter substitution map pairing each formal tparam string with (expanded-type . node-size).
func xaeBindTparamSub(tps any, args any, szs any, acc any) any {
	if ((tps == nil) || (args == nil)) {
		return acc
	} else {
		return xaeBindTparamSub(
			alTail(tps),
			alTail(args),
			alTail(szs),
			alPut(acc, alHead(tps), alCons(alHead(args), alHead(szs))),
		)
	}
}

// Expands all type aliases across a list of type expressions while threading expanded node sizes and the shared budget.
func xaeExpandTypeListIn(xs any, smap any, tpset any, submap any, visiting any, budget any, eacc any, szacc any, totSz any) (any, any, any, any) {
	if (xs == nil) {
		return reverse(eacc), reverse(szacc), totSz, budget
	} else {
		et, sz, b1 := xaeExpandTypeIn(alHead(xs), smap, tpset, submap, visiting, budget)
		return xaeExpandTypeListIn(
			alTail(xs),
			smap,
			tpset,
			submap,
			visiting,
			b1,
			alCons(et, eacc),
			alCons(sz, szacc),
			alWrap((totSz + sz)),
		)
	}
}

// Substitutes effect parameters across a parenthesized effect list, splicing substituted lists and dropping `()` / `!pure`.
func xaeSubstEffList(xs any, submap any, acc any) any {
	if (xs == nil) {
		if (acc == nil) {
			return nil
		} else {
			return reverse(acc)
		}
	} else {
		sv := xaeSubstEff(alHead(xs), submap)
		if ((sv == nil) || (symbolp(sv) && alEqual(stringDowncase(alStr(sv)), "!pure"))) {
			return xaeSubstEffList(alTail(xs), submap, acc)
		} else if (pairp(sv) && (xaeProperListLenLoop(sv, 0) >= 0)) {
			return xaeSubstEffList(alTail(xs), submap, xaeRevAppend(reverse(sv), acc))
		} else {
			return xaeSubstEffList(alTail(xs), submap, alCons(sv, acc))
		}
	}
}

// Substitutes effect arguments for declared effect parameters inside a `(fn (A ...) R eff)` effect clause or effect list,
// flattening nested capability lists and dropping pure identities (`()`, `!pure`).
func xaeSubstEff(eff any, submap any) any {
	if (eff == nil) {
		return nil
	} else if (symbolp(eff) && alTruthy(xaeSymBangP(eff))) {
		s := stringDowncase(alStr(eff))
		if alHas(submap, s) {
			return alHead(alGet(submap, s))
		} else {
			return eff
		}
	} else if (pairp(eff) && (xaeProperListLenLoop(eff, 0) >= 0)) {
		return xaeSubstEffList(eff, submap, nil)
	} else {
		return eff
	}
}

// True for one effect item the compiler's xa-fn-eff-syntax-p accepts: `!x` with no `/`, naming a capability, an
// effect variable or (only when pure-ok) `!pure`, but never a `!vec`-style container sigil.
func xaeAliasEffItemOkP(x any, pureOk bool) bool {
	return (symbolp(x) &&
		(!(x == nil)) &&
		alTruthy(func() any {
			raw := alStr(x)
			n := alLen(raw)
			return alAnd(
				(n > 1),
				func() any {
					return alAnd(
						(alAt(raw, 0) == 33),
						func() any {
							return alAnd(
								(stringFind(raw, "/", 0) < 0),
								func() any {
									return func() any {
										low := stringDowncase(alSub(raw, 1, n))
										if alEqual(low, "pure") {
											return pureOk
										} else {
											return alOr(xaeCapNameValidP(low), func() any { return (!alTruthy(xaeTypeFbipBaseP(low))) })
										}
									}()
								},
							)
						},
					)
				},
			)
		}()))
}

// True when every element of an effect list is a non-`!pure` effect item (shape of `(!io !e)`).
func xaeAliasEffListOkP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else {
		return (alTruthy(xaeAliasEffItemOkP(alHead(xs), nil)) && alTruthy(xaeAliasEffListOkP(alTail(xs))))
	}
}

// Mirror of the compiler's xa-fn-eff-syntax-p: `()`, `!pure`, `!cap`, `!e`, or a proper list of `!cap`/`!e`.
func xaeAliasEffSyntaxP(eff any) bool {
	if (eff == nil) {
		return true
	} else if symbolp(eff) {
		return xaeAliasEffItemOkP(eff, true)
	} else if pairp(eff) {
		return xaeAliasEffListOkP(eff)
	} else {
		return nil
	}
}

// Substitutes a `(fn (A ...) R eff)` effect clause during alias expansion and, like the compiler's xa-ta-sub-eff,
// rejects a substituted clause that is no longer effect syntax: `(Wrap2 !pure)` with
// `(type (Wrap2 !e) (Handler (!io !e)))` leaves `(!io !pure)`, and `(Handler i64)` leaves `i64`.
func xaeSubstFnEff(eff any, submap any) any {
	se := xaeSubstEff(eff, submap)
	if (alEqual(se, eff) || alTruthy(xaeAliasEffSyntaxP(se))) {
		return se
	} else {
		return xaeRaise("Type error: a type alias effect parameter needs an effect argument")
	}
}

// Substitutes effect parameters element by element inside an effect-list type argument such as `(!io !e)`, keeping
// each bound value verbatim (no splicing and no `!pure` dropping), exactly as the compiler expands alias arguments.
func xaeSubstEffElems(xs any, submap any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		x := alHead(xs)
		k := func() any { if (symbolp(x) && (!(x == nil)) && alTruthy(xaeSymBangP(x))) { return stringDowncase(alStr(x)) }; return "" }()
		return xaeSubstEffElems(
			alTail(xs),
			submap,
			alCons(func() any { if ((alLen(k) > 0) && alHas(submap, k)) { return alHead(alGet(submap, k)) }; return x }(), acc),
		)
	}
}

// Hygienically expands type aliases with simultaneous substitution, cycle detection, and a shared 4096-node budget.
// A form whose argument list (or `fn` parameter list) is not a proper list is left unexpanded for the caller's
// validation to report, so an unvalidated annotation such as `(fn i64 str)` never crashes the walker.
func xaeExpandTypeIn(texpr any, smap any, tpset any, submap any, visiting any, budget any) any {
	if (budget <= 0) {
		return xaeRaise("Type error: type alias expansion limit exceeded")
	} else {
		b0 := alWrap((budget - 1))
		if (texpr == nil) {
			return alValues(nil, 1, b0)
		} else if symbolp(texpr) {
			if alTruthy(xaeSymBangP(texpr)) {
				bs := stringDowncase(alStr(texpr))
				if alHas(submap, bs) {
					ent := alGet(submap, bs)
					sz := alTail(ent)
					if (budget < sz) {
						return xaeRaise("Type error: type alias expansion limit exceeded")
					} else {
						return alValues(alHead(ent), sz, alWrap((budget - sz)))
					}
				} else {
					return alValues(texpr, 1, b0)
				}
			} else {
				s := stringDowncase(alStr(texpr))
				if alHas(submap, s) {
					ent := alGet(submap, s)
					sz := alTail(ent)
					if (budget < sz) {
						return xaeRaise("Type error: type alias expansion limit exceeded")
					} else {
						return alValues(alHead(ent), sz, alWrap((budget - sz)))
					}
				} else if alHas(tpset, s) {
					return alValues(texpr, 1, b0)
				} else {
					arec := xaeLookupAlias(s, smap)
					if (arec == nil) {
						return alValues(texpr, 1, b0)
					} else {
						tps := alAt(arec, 0)
						rhs := alAt(arec, 1)
						if (!(tps == nil)) {
							want := xaeProperListLenLoop(tps, 0)
							return xaeRaise(alCat("Type error: type ", s, " expects ", alStr(want), func() any { if (want == 1) { return " type argument, got 0" }; return " type arguments, got 0" }()))
						} else if alHas(visiting, s) {
							return xaeRaise(alCat("Type error: cyclic type alias ", s))
						} else {
							return xaeExpandTypeIn(rhs, smap, map[any]any{}, map[any]any{}, alPut(visiting, s, true), b0)
						}
					}
				}
			}
		} else if (pairp(texpr) && symbolp(alHead(texpr)) && (!(alHead(texpr) == nil))) {
			hd := alHead(texpr)
			args := alTail(texpr)
			hs := stringDowncase(alStr(hd))
			if (xaeProperListLenLoop(args, 0) < 0) {
				return alValues(texpr, 1, b0)
			} else if alTruthy(xaeT12QuoteTypeP(texpr)) {
				return alValues(texpr, 1, b0)
			} else if alTruthy(xaeT15RecordFormP(texpr)) {
				return xaeT15ExpandRecordIn(texpr, smap, tpset, submap, visiting, b0)
			} else if alTruthy(xaeT12RefineP(texpr, smap, tpset)) {
				eb, bsz, b1 := xaeExpandTypeIn(alHead(texpr), smap, tpset, submap, visiting, b0)
				return alValues(xaeT12RefineMerge(eb, alHead(alTail(texpr)), alTail(alTail(texpr)), smap, tpset), alWrap((bsz + 1)), b1)
			} else if (alEqual(hs, "fn") || alEqual(hs, "function")) {
				if (!(pairp(args) && (xaeProperListLenLoop(alHead(args), 0) >= 0))) {
					return alValues(texpr, 1, b0)
				} else if (pairp(alTail(args)) && (alTail(alTail(args)) == nil)) {
					eparams, _, psz, b1 := xaeExpandTypeListIn(alHead(args), smap, tpset, submap, visiting, b0, nil, nil, 0)
					eret, rsz, b2 := xaeExpandTypeIn(alHead(alTail(args)), smap, tpset, submap, visiting, b1)
					return alValues([]any{hd, eparams, eret}, alWrap((1 + alWrap((psz + rsz)))), b2)
				} else if (pairp(alTail(args)) && pairp(alTail(alTail(args))) && (alTail(alTail(alTail(args))) == nil)) {
					eparams, _, psz, b1 := xaeExpandTypeListIn(alHead(args), smap, tpset, submap, visiting, b0, nil, nil, 0)
					eret, rsz, b2 := xaeExpandTypeIn(alHead(alTail(args)), smap, tpset, submap, visiting, b1)
					return alValues([]any{hd, eparams, eret, xaeSubstFnEff(nth(2, args), submap)}, alWrap((2 + alWrap((psz + rsz)))), b2)
				} else {
					return alValues(texpr, 1, b0)
				}
			} else if alEqual(hs, "?") {
				if (pairp(args) && (alTail(args) == nil)) {
					et, esz, b1 := xaeExpandTypeIn(alHead(args), smap, tpset, submap, visiting, b0)
					if (pairp(et) && symbolp(alHead(et)) && alEqual(stringDowncase(alStr(alHead(et))), "?")) {
						return alValues(et, esz, b1)
					} else {
						return alValues([]any{hd, et}, alWrap((1 + esz)), b1)
					}
				} else {
					return alValues(texpr, 1, b0)
				}
			} else if alEqual(hs, "struct") {
				if (pairp(args) && (alTail(args) == nil) && symbolp(alHead(args))) {
					et, esz, b1 := xaeExpandTypeIn(alHead(args), smap, tpset, submap, visiting, b0)
					return alValues(func() any { if symbolp(et) { return []any{hd, et} }; return et }(), alWrap((1 + esz)), b1)
				} else {
					return alValues(texpr, 1, b0)
				}
			} else if alEqual(hs, "dyn") {
				return xaeT18bExpandDynIn(texpr, smap, tpset, submap, visiting, b0)
			} else if (alTruthy(xaeEffArgShapeP(hd)) && (!(alTruthy(xaeT21aQualNtHeadP(hd, smap))))) {
				se := xaeSubstEffElems(texpr, submap, nil)
				sz := func() any { if pairp(se) { return alWrap((1 + xaeProperListLenLoop(se, 0))) }; return 1 }()
				if (budget < sz) {
					return xaeRaise("Type error: type alias expansion limit exceeded")
				} else {
					return alValues(se, sz, alWrap((budget - sz)))
				}
			} else {
				arec := func() any { if alTruthy(xaeSymBangP(hd)) { return nil }; return xaeLookupAlias(hs, smap) }()
				if (arec == nil) {
					eargs, _, asz, b1 := xaeExpandTypeListIn(args, smap, tpset, submap, visiting, b0, nil, nil, 0)
					return alValues(alCons(hd, eargs), alWrap((1 + asz)), b1)
				} else {
					tps := alAt(arec, 0)
					rhs := alAt(arec, 1)
					want := xaeProperListLenLoop(tps, 0)
					got := xaeProperListLenLoop(args, 0)
					if (!(want == got)) {
						return xaeRaise(alCat("Type error: type ", hs, " expects ", alStr(want), func() any { if (want == 1) { return " type argument, got " }; return " type arguments, got " }(), alStr(got)))
					} else {
						eargs, eszs, _, b1 := xaeExpandTypeListIn(args, smap, tpset, submap, visiting, b0, nil, nil, 0)
						if alHas(visiting, hs) {
							return xaeRaise(alCat("Type error: cyclic type alias ", hs))
						} else {
							return xaeExpandTypeIn(
								rhs,
								smap,
								map[any]any{},
								xaeBindTparamSub(tps, eargs, eszs, map[any]any{}),
								alPut(visiting, hs, true),
								b1,
							)
						}
					}
				}
			}
		} else {
			return alValues(texpr, 1, b0)
		}
	}
}

// Entry point expanding all type aliases in a type expression under a bounded 4096-node expansion budget.
func xaeExpandType(texpr any, smap any, tpset any, submap any, visiting any) any {
	et, _, _ := xaeExpandTypeIn(texpr, smap, tpset, submap, visiting, 4096)
	return et
}

// Validates a surface type expression, expands all type aliases, and re-validates the expanded target type with `allow-val`.
// The written annotation alone is also checked for a refinement binder naming a type parameter (`xae-t12-chk-binder-tp-own`).
func xaeValidateAndExpandTypeOpts(texpr any, smap any, tpset any, effset any, allowVal any) any {
	xaeT12ChkBinderTpOwn(texpr, smap, tpset)
	xaeValidateTypeExpr(texpr, smap, tpset, effset, nil, allowVal)
	et := xaeExpandType(texpr, smap, tpset, map[any]any{}, map[any]any{})
	xaeValidateTypeExpr(et, smap, tpset, effset, nil, allowVal)
	return et
}

// Validates and expands a non-return surface type expression (forbidding top-level or nested `(values ...)`).
func xaeValidateAndExpandType(texpr any, smap any, tpset any, effset any) any {
	return xaeValidateAndExpandTypeOpts(texpr, smap, tpset, effset, nil)
}

// Validates and expands a return-position or type-alias RHS type expression (allowing top-level `(values ...)`).
func xaeValidateAndExpandRetType(texpr any, smap any, tpset any, effset any) any {
	return xaeValidateAndExpandTypeOpts(texpr, smap, tpset, effset, true)
}

// Rejects an alias-expanded top-level `(values ...)` type in a parameter, binding, binder, or field annotation (a slot
// holds exactly one value) with the compiler's `xa-chk-not-values-type` message; returns `et` otherwise.
func xaeChkNotValuesType(et any) any {
	if (pairp(et) && symbolp(alHead(et)) && alEqual(stringDowncase(alStr(alHead(et))), "values")) {
		return xaeRaise(alCat("Type error: (values ...) is only allowed as a return type, got ", xaeFormatSexp(et)))
	} else {
		return et
	}
}

// Validates and expands a lambda/bind parameter type annotation while rejecting top-level ! uniqueness and `(values ...)`.
func xaeValidateTypeNobang(texpr any, smap any, tpset any, effset any) any {
	if alTruthy(xaeTypeHasTopBangP(texpr)) {
		return xaeRaise("Type error: uniqueness annotation ! is not supported in lambda/bind")
	} else {
		et := xaeValidateAndExpandType(texpr, smap, tpset, effset)
		if alTruthy(xaeTypeHasTopBangP(et)) {
			return xaeRaise("Type error: uniqueness annotation ! is not supported in lambda/bind")
		} else {
			return et
		}
	}
}

// Validates and expands a lambda return type annotation (allowing `(values ...)`, rejecting top-level ! uniqueness).
func xaeValidateRetTypeNobang(texpr any, smap any, tpset any, effset any) any {
	if alTruthy(xaeTypeHasTopBangP(texpr)) {
		return xaeRaise("Type error: uniqueness annotation ! is not supported in lambda/bind")
	} else {
		et := xaeValidateAndExpandRetType(texpr, smap, tpset, effset)
		if alTruthy(xaeTypeHasTopBangP(et)) {
			return xaeRaise("Type error: uniqueness annotation ! is not supported in lambda/bind")
		} else {
			return et
		}
	}
}

// Walks elements of a quasiquoted vector literal to validate typed annotations inside depth-0 unquote holes.
func xaeValidateQqVecTypes(v any, i any, n any, depth any, smap any, tpset any, effset any) any {
	if (i >= n) {
		return true
	} else {
		xaeValidateQqTypes(alAt(v, i), depth, smap, tpset, effset)
		return xaeValidateQqVecTypes(v, alWrap((i + 1)), n, depth, smap, tpset, effset)
	}
}

// Walks quasiquote templates (lists and vectors) to validate typed annotations inside depth-0 unquote holes.
func xaeValidateQqTypes(form any, depth any, smap any, tpset any, effset any) any {
	if vecp(form) {
		return xaeValidateQqVecTypes(form, 0, alLen(form), depth, smap, tpset, effset)
	} else if (!pairp(form)) {
		return true
	} else {
		hd := alHead(form)
		tl := alTail(form)
		if (symbolp(hd) &&
			alTruthy(func() any {
				hn := stringDowncase(alStr(hd))
				return (alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing"))
			}()) &&
			pairp(tl) &&
			(alTail(tl) == nil)) {
			if (depth == 0) {
				return xaeValidateExprTypes(alHead(tl), smap, tpset, effset)
			} else {
				return xaeValidateQqTypes(alHead(tl), alWrap((depth - 1)), smap, tpset, effset)
			}
		} else if (symbolp(hd) &&
			alEqual(stringDowncase(alStr(hd)), "quasiquote") &&
			pairp(tl) &&
			(alTail(tl) == nil)) {
			return xaeValidateQqTypes(alHead(tl), alWrap((depth + 1)), smap, tpset, effset)
		} else {
			xaeValidateQqTypes(hd, depth, smap, tpset, effset)
			return xaeValidateQqTypes(tl, depth, smap, tpset, effset)
		}
	}
}

// Validates typed annotations across both test and body expressions of every cond clause.
func xaeValidateCondTypes(cls any, smap any, tpset any, effset any) any {
	if (!pairp(cls)) {
		return true
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			xaeValidateExprsTypes(cl, smap, tpset, effset)
		} else {
			xaeValidateExprTypes(cl, smap, tpset, effset)
		}
		return xaeValidateCondTypes(alTail(cls), smap, tpset, effset)
	}
}

// Validates type annotations and initializer expressions across a let/let*/par-let binding list.
func xaeValidateLetBndsTypes(bnds any, smap any, tpset any, effset any) any {
	if (!pairp(bnds)) {
		return true
	} else {
		b := alHead(bnds)
		if (pairp(b) && pairp(alTail(b)) && (alTail(alTail(b)) == nil)) {
			lhs := alHead(b)
			if (pairp(lhs) && symbolp(alHead(lhs)) && pairp(alTail(lhs)) && (alTail(alTail(lhs)) == nil)) {
				xaeChkNotValuesType(xaeValidateAndExpandType(alHead(alTail(lhs)), smap, tpset, effset))
			} else {
				_ = true
			}
			xaeValidateExprTypes(alHead(alTail(b)), smap, tpset, effset)
		} else {
			_ = true
		}
		return xaeValidateLetBndsTypes(alTail(bnds), smap, tpset, effset)
	}
}

// Validates typed annotations inside case clause bodies while skipping literal datum keys.
func xaeValidateCaseTypes(cls any, smap any, tpset any, effset any) any {
	if (!pairp(cls)) {
		return true
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			xaeValidateExprsTypes(alTail(cl), smap, tpset, effset)
		} else {
			_ = true
		}
		return xaeValidateCaseTypes(alTail(cls), smap, tpset, effset)
	}
}

// Validates typed annotations inside match/recv-match guards, bodies, and :after timeouts while skipping patterns.
func xaeValidateMatchTypes(cls any, isrecv any, smap any, tpset any, effset any) any {
	if (!pairp(cls)) {
		return true
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			pat := alHead(cl)
			rem := alTail(cl)
			if (alTruthy(isrecv) &&
				pairp(pat) &&
				symbolp(alHead(pat)) &&
				alEqual(stringDowncase(alStr(alHead(pat))), ":after") &&
				pairp(alTail(pat))) {
				xaeValidateExprTypes(alHead(alTail(pat)), smap, tpset, effset)
				xaeValidateExprsTypes(rem, smap, tpset, effset)
			} else if (pairp(rem) &&
				symbolp(alHead(rem)) &&
				alEqual(stringDowncase(alStr(alHead(rem))), ":when") &&
				pairp(alTail(rem))) {
				xaeT18WalkPatDflts(
					pat,
					func(e any) any {
						return xaeValidateExprTypes(e, smap, tpset, effset)
					},
				)
				xaeValidateExprsTypes(alTail(rem), smap, tpset, effset)
			} else {
				xaeT18WalkPatDflts(
					pat,
					func(e any) any {
						return xaeValidateExprTypes(e, smap, tpset, effset)
					},
				)
				xaeValidateExprsTypes(rem, smap, tpset, effset)
			}
		} else {
			_ = true
		}
		return xaeValidateMatchTypes(alTail(cls), isrecv, smap, tpset, effset)
	}
}

// Recursively validates typed annotations across a list of expressions under the active function tpset and effset.
func xaeValidateExprsTypes(exprs any, smap any, tpset any, effset any) any {
	if (!pairp(exprs)) {
		return true
	} else {
		xaeValidateExprTypes(alHead(exprs), smap, tpset, effset)
		return xaeValidateExprsTypes(alTail(exprs), smap, tpset, effset)
	}
}

// Walks an expression tree to enforce scoped type/effect parameter and alias validation on nested let/lambda/bind forms.
func xaeValidateExprTypes(expr any, smap any, tpset any, effset any) any {
	if (!pairp(expr)) {
		return true
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (!symbolp(hd)) {
			return xaeValidateExprsTypes(expr, smap, tpset, effset)
		} else {
			hn := stringDowncase(alStr(hd))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return true
			} else if alEqual(hn, "quasiquote") {
				if (pairp(args) && (alTail(args) == nil)) {
					return xaeValidateQqTypes(alHead(args), 0, smap, tpset, effset)
				} else {
					return true
				}
			} else if (alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) {
				if pairp(args) {
					xaeValidateLetBndsTypes(alHead(args), smap, tpset, effset)
					return xaeValidateExprsTypes(alTail(args), smap, tpset, effset)
				} else {
					return true
				}
			} else if alEqual(hn, "lambda") {
				if pairp(args) {
					_ps := xaeParseLambdaBindParams(alHead(args), "lambda", smap, tpset, effset)
					_pp := xaeT12eValidateLamPreds(alHead(args), smap, tpset, effset)
					after := alTail(args)
					hasRet := (pairp(after) && symbolp(alHead(after)) && alEqual(stringDowncase(alStr(alHead(after))), "->"))
					if alTruthy(hasRet) {
						if (pairp(alTail(after)) && pairp(alTail(alTail(after)))) {
							rr := xaeT12eSplitLamRet(alHead(alTail(after)), smap, tpset)
							xaeValidateRetTypeNobang(alHead(rr), smap, tpset, effset)
							xaeCheckRetValuesArity(alHead(rr), smap, tpset)
							if (alTail(rr) == nil) {
								_ = true
							} else {
								xaeValidateExprTypes(alTail(rr), smap, tpset, effset)
							}
							return xaeValidateExprsTypes(alTail(alTail(after)), smap, tpset, effset)
						} else {
							return xaeRaise("lambda -> requires return type and body")
						}
					} else {
						return xaeValidateExprsTypes(after, smap, tpset, effset)
					}
				} else {
					return true
				}
			} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
				if pairp(args) {
					xaeParseLambdaBindParams(alHead(args), hn, smap, tpset, effset)
					return xaeValidateExprsTypes(alTail(args), smap, tpset, effset)
				} else {
					return true
				}
			} else if alEqual(hn, "values") {
				if (xaeProperListLenLoop(args, 0) > 8) {
					return xaeRaise("values: more than 8 return values not supported")
				} else {
					return xaeValidateExprsTypes(args, smap, tpset, effset)
				}
			} else if alEqual(hn, "case") {
				if pairp(args) {
					xaeValidateExprTypes(alHead(args), smap, tpset, effset)
					return xaeValidateCaseTypes(alTail(args), smap, tpset, effset)
				} else {
					return true
				}
			} else if alEqual(hn, "cond") {
				return xaeValidateCondTypes(args, smap, tpset, effset)
			} else if alEqual(hn, "match") {
				if pairp(args) {
					xaeValidateExprTypes(alHead(args), smap, tpset, effset)
					return xaeValidateMatchTypes(alTail(args), nil, smap, tpset, effset)
				} else {
					return true
				}
			} else if alEqual(hn, "recv-match") {
				return xaeValidateMatchTypes(args, true, smap, tpset, effset)
			} else if (alEqual(hn, "if-some") || alEqual(hn, "when-some")) {
				return xaeT18ValidateSomeTypes(hn, args, smap, tpset, effset)
			} else if (alEqual(hn, "if-match") || alEqual(hn, "when-match")) {
				return xaeT18ValidateIfmatchTypes(hn, args, smap, tpset, effset)
			} else if alEqual(hn, "pack-dyn") {
				return xaeT18bValidatePackDynExpr(args, smap, tpset, effset)
			} else if (alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "defun-local") ||
				alEqual(hn, "struct") ||
				alEqual(hn, "defstruct") ||
				alEqual(hn, "data") ||
				alEqual(hn, "trait") ||
				alEqual(hn, "impl") ||
				alEqual(hn, "export")) {
				return true
			} else {
				return xaeValidateExprsTypes(args, smap, tpset, effset)
			}
		}
	}
}

// Validates typed annotations in top-level expressions (descending into top-level progn) using empty tpset and effset.
func xaeValidateTopTypes(forms any, smap any) any {
	if (forms == nil) {
		return true
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			(!(alHead(f) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "progn") &&
			alTruthy(xaeProperListP(f))) {
			xaeValidateTopTypes(alTail(f), smap)
		} else if (pairp(f) &&
			symbolp(alHead(f)) &&
			(!(alHead(f) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "type")) {
			_ = true
		} else {
			xaeValidateExprTypes(f, smap, map[any]any{}, map[any]any{})
		}
		return xaeValidateTopTypes(alTail(forms), smap)
	}
}

// Lowercases a type symbol and strips any leading '!' uniqueness sigil.
func xaeUnbangTypeStr(sym any) any {
	s := stringDowncase(alStr(sym))
	if ((alLen(s) > 1) && (alAt(s, 0) == 33)) {
		return alSub(s, 1, alLen(s))
	} else {
		return s
	}
}

// Checks that every element of a list is a well-formed type expression.
func xaeTypeExprListP(xs any, smap any, tpset any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && alTruthy(xaeTypeExprP(alHead(xs), smap, tpset))) {
		return xaeTypeExprListP(alTail(xs), smap, tpset)
	} else {
		return nil
	}
}

// Recognizes valid type expressions so return-type refinements (T pred) are not confused with parameterized types.
func xaeTypeExprP(expr any, smap any, tpset any) any {
	if symbolp(expr) {
		s := func() any { if alTruthy(xaeT21aSymAmpP(expr)) { return alSub(stringDowncase(alStr(expr)), 1, alLen(alStr(expr))) }; return xaeUnbangTypeStr(expr) }()
		return alOr(
			xaeAtomicTypeSymP(expr),
			func() any {
				return alOr(
					alAnd(xaeSymBangP(expr), func() any { return xaeTypeFbipBaseP(s) }),
					func() any {
						return alOr(
							alHas(tpset, stringDowncase(alStr(expr))),
							func() any {
								return func() any {
									ar := xaeLookupTdeclArity(s, smap)
									return ((!(ar == nil)) && (ar == 0))
								}()
							},
						)
					},
				)
			},
		)
	} else if (pairp(expr) &&
		(xaeProperListLenLoop(expr, 0) >= 0) &&
		symbolp(alHead(expr)) &&
		(!(alHead(expr) == nil)) &&
		(!(alEq(alHead(expr), true)))) {
		hd := alHead(expr)
		args := alTail(expr)
		rawS := stringDowncase(alStr(hd))
		isBang := xaeSymBangP(hd)
		s := xaeUnbangTypeStr(hd)
		n := xaeProperListLenLoop(args, 0)
		if alTruthy(xaeT12QuoteTypeP(expr)) {
			return (!(xaeT12SingletonName(expr) == nil))
		} else if alTruthy(xaeT15RecordHeadP(s)) {
			return xaeT15RecordTypeExprP(expr, smap, tpset)
		} else if alTruthy(xaeT12RefineP(expr, smap, tpset)) {
			return xaeTypeExprP(alHead(expr), smap, tpset)
		} else if (alTruthy(isBang) && alEqual(s, "vec")) {
			return alAnd(
				alOr(
					(n == 1),
					func() any {
						return alAnd((n == 2), func() any { return xaeVecLenOkP(alHead(alTail(args))) })
					},
				),
				func() any {
					return xaeTypeExprP(alHead(args), smap, tpset)
				},
			)
		} else if (alTruthy(isBang) && alEqual(s, "map")) {
			return alAnd((n == 2), func() any { return xaeTypeExprListP(args, smap, tpset) })
		} else if (alTruthy(isBang) && alTruthy(xaeTypedVecHeadP(s))) {
			return alAnd((n == 1), func() any { return xaeVecLenOkP(alHead(args)) })
		} else if ((alTruthy(isBang) || alTruthy(xaeT21aSymAmpP(hd))) && alTruthy(xaeT21aQualNtHeadP(hd, smap))) {
			nt := alSub(rawS, 1, alLen(rawS))
			ar := xaeLookupTdeclArity(nt, smap)
			return alAnd(
				(!(ar == nil)),
				func() any {
					return alAnd(
						(ar > 0),
						func() any {
							return alAnd((n == ar), func() any { return xaeTargListP(args, smap, tpset) })
						},
					)
				},
			)
		} else if alTruthy(isBang) {
			return nil
		} else if alEqual(s, "vec") {
			return alAnd(
				alOr(
					(n == 1),
					func() any {
						return alAnd((n == 2), func() any { return xaeVecLenOkP(alHead(alTail(args))) })
					},
				),
				func() any {
					return xaeTypeExprP(alHead(args), smap, tpset)
				},
			)
		} else if alTruthy(xaeTypedVecHeadP(s)) {
			return alAnd((n == 1), func() any { return xaeVecLenOkP(alHead(args)) })
		} else if (alEqual(s, "list") || alEqual(s, "pvec") || alEqual(s, "?") || alEqual(s, "future")) {
			return alAnd((n == 1), func() any { return xaeTypeExprP(alHead(args), smap, tpset) })
		} else if (alEqual(s, "map") || alEqual(s, "pair")) {
			return alAnd((n == 2), func() any { return xaeTypeExprListP(args, smap, tpset) })
		} else if alEqual(s, "pid") {
			return alAnd((n == 1), func() any { return xaeTypeExprP(alHead(args), smap, tpset) })
		} else if alEqual(s, "or") {
			return alAnd(
				(n >= 2),
				func() any {
					return alAnd(
						xaeUnionHasNonnilP(args),
						func() any {
							return xaeTypeExprListP(xaeUnionNonnilMembers(args, nil), smap, tpset)
						},
					)
				},
			)
		} else if (alEqual(s, "values") || alEqual(s, "tuple")) {
			return alAnd((n >= 1), func() any { return xaeTypeExprListP(args, smap, tpset) })
		} else if alEqual(s, "struct") {
			return alAnd((n == 1), func() any { return xaeTypeExprP(alHead(args), smap, tpset) })
		} else if alEqual(s, "dyn") {
			return xaeT18bDynTypeExprP(args, smap, tpset)
		} else if (alEqual(s, "fn") || alEqual(s, "function")) {
			return alAnd(
				alOr(
					(n == 2),
					func() any {
						return alAnd((n == 3), func() any { return xaeFnEffShapeP(nth(2, args)) })
					},
				),
				func() any {
					return alAnd(
						(xaeProperListLenLoop(alHead(args), 0) >= 0),
						func() any {
							return alAnd(
								xaeTypeExprListP(alHead(args), smap, tpset),
								func() any {
									return xaeTypeExprP(alHead(alTail(args)), smap, tpset)
								},
							)
						},
					)
				},
			)
		} else {
			ar := xaeLookupTdeclArity(rawS, smap)
			return alOr(
				alAnd(
					(!(ar == nil)),
					func() any {
						return alAnd(
							(ar > 0),
							func() any {
								return alAnd((n == ar), func() any { return xaeTargListP(args, smap, tpset) })
							},
						)
					},
				),
				func() any {
					return xaeT15AssocProjShapeP(rawS, args, smap, tpset)
				},
			)
		}
	} else {
		return nil
	}
}

// Shape check for the arguments of a user-declared parameterized type, allowing effect arguments
// (`!io`, `!pure`, `!e`, and on aliases `()` / `(!io !fs)`) in effect-parameter positions.
func xaeTargListP(xs any, smap any, tpset any) bool {
	if (xs == nil) {
		return true
	} else if (pairp(xs) &&
		((alHead(xs) == nil) ||
			alTruthy(xaeEffArgShapeP(alHead(xs))) ||
			alTruthy(xaeEffListShapeP(alHead(xs))) ||
			alTruthy(xaeTypeExprP(alHead(xs), smap, tpset)))) {
		return xaeTargListP(alTail(xs), smap, tpset)
	} else {
		return nil
	}
}

// Explicit-stack walk checking whether a return-annotation subform contains an unquoted reference to result.
func xaeRetMentionsResultLoop(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		expr := alHead(stk)
		rem := alTail(stk)
		if (symbolp(expr) && (!(expr == nil))) {
			if alEqual(stringDowncase(alStr(expr)), "result") {
				return true
			} else {
				return xaeRetMentionsResultLoop(rem)
			}
		} else if pairp(expr) {
			hd := alHead(expr)
			if (symbolp(hd) &&
				(!(hd == nil)) &&
				alTruthy(func() any {
					hn := stringDowncase(alStr(hd))
					return (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit"))
				}())) {
				return xaeRetMentionsResultLoop(rem)
			} else {
				return xaeRetMentionsResultLoop(alCons(hd, alCons(alTail(expr), rem)))
			}
		} else {
			return xaeRetMentionsResultLoop(rem)
		}
	}
}

// Detects whether a return-annotation subform mentions result, distinguishing refinement predicates from type args.
func xaeRetMentionsResultP(expr any) any {
	return xaeRetMentionsResultLoop([]any{expr})
}

// Recognizes known refinement predicate head operators to distinguish (list (= x 999)) from invalid (vec (Bogus)).
func xaeRetPredHeadP(p0 any) any {
	return alAnd(
		pairp(p0),
		func() any {
			return alAnd(
				symbolp(alHead(p0)),
				func() any {
					return alAnd(
						(!(alHead(p0) == nil)),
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
									alEqual(s, "f64<=") ||
									alEqual(s, "f64>=") ||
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
		},
	)
}

// True when a form is headed by the symbol `or`, which spells both a closed union type and a predicate disjunction.
func xaeOrHeadP(p0 any) bool {
	return (pairp(p0) &&
		symbolp(alHead(p0)) &&
		(!(alHead(p0) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(p0))), "or"))
}

// True when every member of a closed union's member list reads as a union member type: `nil` (nullability), a
// nested closed union per `xae-or-type-expr-p`, or a well-formed type expression.
func xaeOrMembersTypeP(xs any, smap any, tpset any) bool {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else if (alHead(xs) == nil) {
		return xaeOrMembersTypeP(alTail(xs), smap, tpset)
	} else if alTruthy(xaeOrHeadP(alHead(xs))) {
		return (alTruthy(xaeOrTypeExprP(alHead(xs), smap, tpset)) &&
			alTruthy(xaeOrMembersTypeP(alTail(xs), smap, tpset)))
	} else if alTruthy(xaeTypeExprP(alHead(xs), smap, tpset)) {
		return xaeOrMembersTypeP(alTail(xs), smap, tpset)
	} else {
		return nil
	}
}

// True for a closed-union type expression, so a `-> (list (or i64 str))` annotation is never mistaken for a
// `(T pred)` return refinement just because `or` also heads refinement predicates. As in the compiler, `nil` members
// count, so an all-`nil` union such as `(or nil nil)` reads as a union type and type validation rejects it.
func xaeOrTypeExprP(p0 any, smap any, tpset any) bool {
	return (alTruthy(xaeOrHeadP(p0)) &&
		(xaeProperListLenLoop(alTail(p0), 0) >= 2) &&
		alTruthy(xaeOrMembersTypeP(alTail(p0), smap, tpset)))
}

// Separates a declared return type from an optional refinement predicate attached to a -> annotation: a Wave-T12
// refinement (an alias such as `Port` or an inline `(i64 r (>= r 0))`) first, then the pre-T12 `(T pred)` shape,
// whose refined alias base contributes its own predicates too.
func xaeSplitRetRefinement(rawret any, smap any, tpset any) any {
	t12 := xaeT12RetRefine(rawret, smap, tpset)
	if (t12 == nil) {
		return xaeT12RetAlias2(xaeSplitRetRefinementTp(rawret, smap, tpset), smap, tpset)
	} else {
		return t12
	}
}

// Separates a declared return type from an optional refinement predicate (T pred) attached to -> annotations. A quoted
// datum is a singleton type, never a predicate, as the compiler's `xa-split-ret-refinement-tp` reads it, and neither is
// an element type reaching a refinement spec (`xae-t12-ctr-spec-p`), even one reading `result`.
func xaeSplitRetRefinementTp(rawret any, smap any, tpset any) any {
	if (pairp(rawret) && (xaeProperListLenLoop(rawret, 0) == 2)) {
		t0 := alHead(rawret)
		p0 := alHead(alTail(rawret))
		resTp := alHas(tpset, "result")
		resTy := func() any {
			ar := xaeLookupTdeclArity("result", smap)
			return ((!(ar == nil)) && (ar == 0))
		}()
		t0NonAtomic := alAnd(
			symbolp(t0),
			func() any {
				return alAnd(
					(!(t0 == nil)),
					func() any {
						return func() any {
							ts := stringDowncase(alStr(t0))
							return (alEqual(ts, "values") ||
								alEqual(ts, "fn") ||
								alEqual(ts, "function") ||
								alEqual(ts, "struct") ||
								alEqual(ts, "?") ||
								alEqual(ts, "tuple"))
						}()
					},
				)
			},
		)
		hasRes := alAnd((!alTruthy(resTp)), func() any { return xaeRetMentionsResultP(p0) })
		if ((!alTruthy(resTp)) &&
			(!alTruthy(resTy)) &&
			(!alTruthy(t0NonAtomic)) &&
			alEq(p0, alSym("result"))) {
			return alCons(t0, p0)
		} else if ((!pairp(p0)) || alTruthy(xaeT12QuoteTypeP(p0))) {
			return alCons(rawret, nil)
		} else if (symbolp(t0) && (!(t0 == nil))) {
			ts := stringDowncase(alStr(t0))
			if (alEqual(ts, "values") ||
				alEqual(ts, "fn") ||
				alEqual(ts, "function") ||
				alEqual(ts, "struct") ||
				alEqual(ts, "?") ||
				alEqual(ts, "tuple")) {
				return alCons(rawret, nil)
			} else if (alEqual(ts, "list") ||
				alEqual(ts, "vec") ||
				alEqual(ts, "pvec") ||
				alEqual(ts, "!vec") ||
				alEqual(ts, "map") ||
				alEqual(ts, "!map") ||
				alEqual(ts, "pair") ||
				alEqual(ts, "future")) {
				if ((alTruthy(hasRes) ||
						(alTruthy(xaeRetPredHeadP(p0)) && (!(alTruthy(xaeOrTypeExprP(p0, smap, tpset)))))) &&
					(!(alTruthy(xaeT12CtrSpecP(rawret, smap, tpset))))) {
					return alCons(t0, p0)
				} else {
					return alCons(rawret, nil)
				}
			} else {
				ar := xaeLookupTdeclArity(ts, smap)
				if ((!(ar == nil)) && (ar > 0)) {
					if ((ar == 1) && (!alTruthy(hasRes)) && alTruthy(xaeTypeExprP(p0, smap, tpset))) {
						return alCons(rawret, nil)
					} else if alTruthy(hasRes) {
						return alCons(t0, p0)
					} else {
						return alCons(rawret, nil)
					}
				} else if alTruthy(xaeTypeExprP(rawret, smap, tpset)) {
					return alCons(rawret, nil)
				} else {
					return alCons(t0, p0)
				}
			}
		} else {
			return alCons(t0, p0)
		}
	} else {
		return alCons(rawret, nil)
	}
}

// Validates lowercase capability names against Alien's supported capability set.
func xaeCapNameValidP(low any) any {
	return (alEqual(low, "io") ||
		alEqual(low, "fs-ro") ||
		alEqual(low, "fs-rw") ||
		alEqual(low, "fs") ||
		alEqual(low, "net") ||
		alEqual(low, "exec") ||
		alEqual(low, "actors") ||
		alEqual(low, "jit") ||
		alEqual(low, "try") ||
		alEqual(low, "dyn") ||
		alEqual(low, "ffi"))
}

// Validates a single !cap or declared !e annotation on a def header, rejecting the removed !pure annotation.
func xaeCheckOneCap(sym any, effset any) any {
	if (!symbolp(sym)) {
		return xaeRaise(alCat("Unknown capability annotation: ", xaeFormatSexp(sym)))
	} else {
		raw := alStr(sym)
		if ((alLen(raw) < 2) || (!(alAt(raw, 0) == 33))) {
			return xaeRaise(alCat("Unknown capability annotation: ", raw))
		} else {
			lowFull := stringDowncase(raw)
			low := alSub(lowFull, 1, alLen(lowFull))
			if alEqual(low, "pure") {
				return xaeRaise("Capability error: functions are pure by default; !pure is removed")
			} else if alTruthy(xaeCapNameValidP(low)) {
				return low
			} else if alHas(effset, lowFull) {
				return lowFull
			} else {
				return xaeRaise(alCat("Unknown capability annotation: ", raw))
			}
		}
	}
}

// Validates every capability or declared effect-variable symbol inside a parenthesized (!cap1 !e ...) clause.
func xaeCheckCapListLoop(xs any, effset any) any {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return xaeRaise("Unknown capability annotation: invalid capability list")
	} else {
		xaeCheckOneCap(alHead(xs), effset)
		return xaeCheckCapListLoop(alTail(xs), effset)
	}
}

// Validates either a single capability/effect-var symbol or a list of them on a function definition.
func xaeCheckCapSpec(c0 any, effset any) any {
	if symbolp(c0) {
		xaeCheckOneCap(c0, effset)
		return true
	} else if pairp(c0) {
		return xaeCheckCapListLoop(c0, effset)
	} else {
		return xaeRaise("Unknown capability annotation: invalid capability spec")
	}
}

// Consumes and validates an optional capability/effect-var specification immediately before a function's contracts/body.
func xaeSplitDefunCap(rest any, effset any) any {
	if (pairp(rest) && pairp(alTail(rest))) {
		c0 := alHead(rest)
		if (alTruthy(xaeSymBangP(c0)) || (pairp(c0) && alTruthy(xaeSymBangP(alHead(c0))))) {
			xaeCheckCapSpec(c0, effset)
			return alTail(rest)
		} else {
			return rest
		}
	} else {
		return rest
	}
}

// Tail-recursively prepends reversed list elements onto a target list.
func xaeRevAppend[A any](rxs []A, tail []A) []A {
	if (rxs == nil) {
		return tail
	} else {
		return xaeRevAppend(alTail(rxs), alCons(alHead(rxs), tail))
	}
}

// Peels leading (requires ...), (ensures ...), and (decreases ...) clauses off a function body.
func xaeSplitContractsLoop(forms any, reqsRev any, ensRev any, decsRev any) any {
	if (pairp(forms) && pairp(alTail(forms)) && pairp(alHead(forms)) && symbolp(alHead(alHead(forms)))) {
		hd := stringDowncase(alStr(alHead(alHead(forms))))
		tail := alTail(alHead(forms))
		if (alEqual(hd, "requires") || alEqual(hd, "ensures") || alEqual(hd, "decreases")) {
			if (!alTruthy(xaeProperListP(tail))) {
				return xaeRaise("Malformed expression: improper argument list")
			} else if alEqual(hd, "requires") {
				return xaeSplitContractsLoop(alTail(forms), xaeRevAppend(tail, reqsRev), ensRev, decsRev)
			} else if alEqual(hd, "ensures") {
				return xaeSplitContractsLoop(alTail(forms), reqsRev, xaeRevAppend(tail, ensRev), decsRev)
			} else {
				return xaeSplitContractsLoop(alTail(forms), reqsRev, ensRev, xaeRevAppend(tail, decsRev))
			}
		} else {
			return []any{reverse(reqsRev), reverse(ensRev), reverse(decsRev), forms}
		}
	} else {
		return []any{reverse(reqsRev), reverse(ensRev), reverse(decsRev), forms}
	}
}

// Recognizes the &rest marker that introduces a function's rest parameter in a def/def-/lambda parameter list.
func xaeRestMarkerP(x any) bool {
	return (symbolp(x) && (!(x == nil)) && alEqual(stringDowncase(alStr(x)), "&rest"))
}

// Checks whether an alias-expanded type expression is a list type, the only annotation a typed &rest binder accepts.
func xaeListTypeP(texpr any) bool {
	if symbolp(texpr) {
		return ((!(texpr == nil)) && alEqual(stringDowncase(alStr(texpr)), "list"))
	} else if (pairp(texpr) && symbolp(alHead(texpr)) && (!(alHead(texpr) == nil))) {
		return (alEqual(stringDowncase(alStr(alHead(texpr))), "list") &&
			pairp(alTail(texpr)) &&
			(alTail(alTail(texpr)) == nil))
	} else {
		return nil
	}
}

// Validates a typed &rest binder's annotation: !unique is rejected outright and the expanded type must stay a list type,
// so the collected rest arguments always keep their (list T) representation.
func xaeValidateRestType(texpr any, nm any, who string, smap any, tpset any, effset any) any {
	if alTruthy(xaeTypeHasTopBangP(texpr)) {
		return xaeRaise(alCat("Type error: &rest parameter ", alStr(nm), " in ", who, " cannot be a !unique type"))
	} else {
		et := xaeValidateAndExpandType(texpr, smap, tpset, effset)
		if alTruthy(xaeListTypeP(et)) {
			return et
		} else {
			return xaeRaise(alCat("Type error: &rest parameter annotation must be a list type (", alStr(nm), " in ", who, ")"))
		}
	}
}

// Extracts the single binder that must close a parameter list after &rest, validating a typed
// (xs (list T)) annotation plus, where the caller admits inline refinements as AOT does, a trailing
// (xs (list T) pred) predicate; returns the binder name and that predicate (nil when unrefined).
func xaeParseRestBinder(xs any, who string, smap any, tpset any, effset any, allowPred any) any {
	if ((!pairp(xs)) || (!(alTail(xs) == nil))) {
		return xaeRaise(alCat("Invalid &rest parameter in ", who, ": &rest expects exactly one trailing parameter"))
	} else {
		p := alHead(xs)
		if (symbolp(p) && (!(p == nil)) && (!alTruthy(xaeRestMarkerP(p)))) {
			return alValues(p, nil)
		} else if (pairp(p) &&
			symbolp(alHead(p)) &&
			(!(alHead(p) == nil)) &&
			pairp(alTail(p)) &&
			(alTail(alTail(p)) == nil) &&
			(!alTruthy(xaeRestMarkerP(alHead(p))))) {
			xaeValidateRestType(alHead(alTail(p)), alHead(p), who, smap, tpset, effset)
			return alValues(alHead(p), nil)
		} else if (alTruthy(allowPred) &&
			pairp(p) &&
			symbolp(alHead(p)) &&
			(!(alHead(p) == nil)) &&
			pairp(alTail(p)) &&
			pairp(alTail(alTail(p))) &&
			(alTail(alTail(alTail(p))) == nil) &&
			(!alTruthy(xaeRestMarkerP(alHead(p))))) {
			xaeValidateRestType(alHead(alTail(p)), alHead(p), who, smap, tpset, effset)
			return alValues(alHead(p), nth(2, p))
		} else {
			return xaeRaise(alCat("Invalid &rest parameter in ", who, ": expects symbol or (name (list T))", func() any { if alTruthy(allowPred) { return " or (name (list T) pred)" }; return "" }()))
		}
	}
}

// Strips type annotations from parameter or field declarations while validating and expanding types in scope.
func xaeStripParamTypesLoop(xs any, who string, smap XaeSymMap, tpset XaeStrSet, acc XaeSymList) XaeSymList {
	if (xs == nil) {
		return reverse(acc)
	} else if pairp(xs) {
		p := alHead(xs)
		if symbolp(p) {
			return xaeStripParamTypesLoop(alTail(xs), who, smap, tpset, alCons(p, acc))
		} else if (pairp(p) && symbolp(alHead(p)) && pairp(alTail(p)) && (alTail(alTail(p)) == nil)) {
			xaeChkNotValuesType(xaeValidateAndExpandType(alHead(alTail(p)), smap, tpset, tpset))
			return xaeStripParamTypesLoop(alTail(xs), who, smap, tpset, alCons(alHead(p), acc))
		} else {
			return xaeRaise(alCat(who, " expects symbol or (name type), got ", xaeFormatSexp(p)))
		}
	} else {
		return xaeRaise(alCat(who, " expects proper list"))
	}
}

// Extracts bare parameter/field symbol names from an optionally typed declaration list.
func xaeStripParamTypes(xs any, who string, smap XaeSymMap, tpset XaeStrSet) XaeSymList {
	return xaeStripParamTypesLoop(xs, who, smap, tpset, nil)
}

// Parses def parameters of shape x, (x T), or refined (x T pred), validating types/effects and collecting inline requires;
// returns #(params reqs rest-idx) where rest-idx is the 0-based fixed-param count or -1 when non-variadic.
func xaeParseParamsWithReqsLoop(xs any, who any, smap any, tpset any, effset any, pacc any, racc any, idx int64) any {
	if (xs == nil) {
		return []any{reverse(pacc), reverse(racc), -1}
	} else if pairp(xs) {
		p := alHead(xs)
		if alTruthy(xaeRestMarkerP(p)) {
			rnm, rpred := xaeParseRestBinder(alTail(xs), who, smap, tpset, effset, true)
			return []any{
				reverse(alCons(rnm, pacc)),
				reverse(func() any { if (rpred == nil) { return racc }; return alCons(rpred, racc) }()),
				idx,
			}
		} else if symbolp(p) {
			return xaeParseParamsWithReqsLoop(
				alTail(xs),
				who,
				smap,
				tpset,
				effset,
				alCons(p, pacc),
				racc,
				alWrap((idx + 1)),
			)
		} else if (pairp(p) && symbolp(alHead(p)) && pairp(alTail(p)) && (alTail(alTail(p)) == nil)) {
			xaeChkNotValuesType(xaeValidateAndExpandType(alHead(alTail(p)), smap, tpset, effset))
			return xaeParseParamsWithReqsLoop(
				alTail(xs),
				who,
				smap,
				tpset,
				effset,
				alCons(alHead(p), pacc),
				xaeRevAppend(xaeT12PredsFor(alHead(alTail(p)), smap, tpset, alHead(p)), racc),
				alWrap((idx + 1)),
			)
		} else if (pairp(p) &&
			symbolp(alHead(p)) &&
			pairp(alTail(p)) &&
			pairp(alTail(alTail(p))) &&
			(alTail(alTail(alTail(p))) == nil)) {
			xaeChkNotValuesType(xaeValidateAndExpandType(alHead(alTail(p)), smap, tpset, effset))
			return xaeParseParamsWithReqsLoop(
				alTail(xs),
				who,
				smap,
				tpset,
				effset,
				alCons(alHead(p), pacc),
				alCons(nth(2, p), xaeRevAppend(xaeT12PredsFor(alHead(alTail(p)), smap, tpset, alHead(p)), racc)),
				alWrap((idx + 1)),
			)
		} else if (pairp(p) && (!alTruthy(xaeProperListP(p)))) {
			return xaeRaise("Malformed expression: improper argument list")
		} else {
			return xaeRaise("Invalid parameter specification")
		}
	} else {
		return xaeRaise("Malformed argument list")
	}
}

// Parses lambda/bind/mv-let binders (bare non-nil symbol or (var Type)), rejecting duplicates, malformed entries, and ! unique types;
// returns (params . rest-idx) where rest-idx is the fixed-param count before &rest or -1 when non-variadic.
func xaeParseLambdaBindParamsLoop(xs any, who any, smap any, tpset any, effset any, seen any, acc any, idx int64) any {
	if (xs == nil) {
		return alCons(reverse(acc), -1)
	} else if pairp(xs) {
		p := alHead(xs)
		if (alTruthy(xaeRestMarkerP(p)) && alEqual(who, "lambda")) {
			rnm, _ := xaeParseRestBinder(alTail(xs), who, smap, tpset, effset, nil)
			nm := rnm
			key := stringDowncase(alStr(nm))
			if alHas(seen, key) {
				return xaeRaise(alCat("Duplicate parameter ", alStr(nm), " in ", who))
			} else {
				return alCons(reverse(alCons(nm, acc)), idx)
			}
		} else if (symbolp(p) && (!(p == nil))) {
			key := stringDowncase(alStr(p))
			if alHas(seen, key) {
				return xaeRaise(alCat("Duplicate ", func() any { if alEqual(who, "lambda") { return "parameter " }; return "variable " }(), alStr(p), " in ", who))
			} else {
				return xaeParseLambdaBindParamsLoop(
					alTail(xs),
					who,
					smap,
					tpset,
					effset,
					alPut(seen, key, true),
					alCons(p, acc),
					alWrap((idx + 1)),
				)
			}
		} else if (pairp(p) &&
			symbolp(alHead(p)) &&
			(!(alHead(p) == nil)) &&
			pairp(alTail(p)) &&
			((alTail(alTail(p)) == nil) ||
				(alEqual(who, "lambda") &&
					pairp(alTail(alTail(p))) &&
					(alTail(alTail(alTail(p))) == nil) &&
					pairp(nth(2, p))))) {
			nm := alHead(p)
			key := stringDowncase(alStr(nm))
			if alHas(seen, key) {
				return xaeRaise(alCat("Duplicate ", func() any { if alEqual(who, "lambda") { return "parameter " }; return "variable " }(), alStr(nm), " in ", who))
			} else {
				xaeChkNotValuesType(xaeValidateTypeNobang(alHead(alTail(p)), smap, tpset, effset))
				return xaeParseLambdaBindParamsLoop(
					alTail(xs),
					who,
					smap,
					tpset,
					effset,
					alPut(seen, key, true),
					alCons(nm, acc),
					alWrap((idx + 1)),
				)
			}
		} else {
			return xaeRaise(alCat(who, " expects symbol or (name type), got ", xaeFormatSexp(p)))
		}
	} else {
		return xaeRaise(alCat(who, " expects proper list"))
	}
}

// Extracts validated bare binder symbol names plus the &rest fixed-param count (-1 when non-variadic) from a lambda param list.
func xaeParseLambdaParamsRest(xs any, who any, smap any, tpset any, effset any) any {
	return xaeParseLambdaBindParamsLoop(xs, who, smap, tpset, effset, map[any]any{}, nil, 0)
}

// Extracts validated bare binder symbol names from a lambda, bind, or mv-let parameter list.
func xaeParseLambdaBindParams(xs any, who any, smap any, tpset any, effset any) any {
	return alHead(xaeParseLambdaParamsRest(xs, who, smap, tpset, effset))
}

// Extracts parameter names, inline refinement predicates, and &rest fixed-param count from a function parameter list.
func xaeParseParamsWithReqs(xs any, who any, smap any, tpset any, effset any) any {
	return xaeParseParamsWithReqsLoop(xs, who, smap, tpset, effset, nil, nil, 0)
}

// Runtime type descriptors (mirror of the compiler's normalised types):
//   0 any / 1 i64 (fixnum) / "i64raw" (raw all-i64 struct field: any int64)
//   "int" exact integer (fixnum or BigInt) / "num" any number (fixnum, BigInt or f64)
//   "f64" "bool" "str" "sym" "slice" "f64-vec" "i64-vec" "f32-vec" "i32-vec"
//   "u8-vec" "vec" "pvec" "map" "pid" "pair" "list" "fn" "future" "strbuf"
//   "tup:<N>" fixed-length tuple / "opt:<inner>" nullable type
//   (name-sym . dtype-key-sym)  struct / data type reference
// Constructs the (name-sym . __dtype:name) runtime type descriptor pair for struct/ADT checks.
func xaeStructPt(s string) struct{ Head AlSym; Tail AlSym } {
	return struct{ Head AlSym; Tail AlSym }{Head: alSym(s), Tail: alSym(alCat("__dtype:", s))}
}

// Normalizes a lowercase atomic type name into the evaluator's compact runtime type descriptor.
func xaeNormSymType(s any) any {
	if (alEqual(s, "any") || alEqual(s, "t") || alEqual(s, "nil") || alEqual(s, "_")) {
		return 0
	} else if (alEqual(s, "i64") || alEqual(s, "fixnum")) {
		return 1
	} else if alEqual(s, "int") {
		return "int"
	} else if (alEqual(s, "num") || alEqual(s, "number")) {
		return "num"
	} else if (alEqual(s, "f64") || alEqual(s, "float")) {
		return "f64"
	} else if (alEqual(s, "bool") || alEqual(s, "boolean")) {
		return "bool"
	} else if (alEqual(s, "str") || alEqual(s, "string")) {
		return "str"
	} else if (alEqual(s, "sym") || alEqual(s, "symbol")) {
		return "sym"
	} else if (alEqual(s, "slice") ||
		alEqual(s, "strbuf") ||
		alEqual(s, "f64-vec") ||
		alEqual(s, "i64-vec") ||
		alEqual(s, "f32-vec") ||
		alEqual(s, "i32-vec") ||
		alEqual(s, "u8-vec")) {
		return s
	} else if (alEqual(s, "vec") || alEqual(s, "vector")) {
		return "vec"
	} else if (alEqual(s, "pvec") ||
		alEqual(s, "map") ||
		alEqual(s, "pid") ||
		alEqual(s, "pair") ||
		alEqual(s, "list") ||
		alEqual(s, "future")) {
		return s
	} else if (alEqual(s, "fn") || alEqual(s, "function")) {
		return "fn"
	} else {
		return xaeStructPt(s)
	}
}

// Normalizes an atomic type name in a program's declaration scope. An explicit user `struct` or `data`
// declaration named `num` or `number` shadows the Wave-T11 numeric builtin, exactly as a `(type Num i64)`
// alias already does and as the compiler and `lib/semver.aln` expect; every other name is unaffected.
func xaeNormSymTypeIn(s string, smap any) any {
	if alHas(smap, alSym(alCat("__nt_erased:", s))) {
		return alGet(smap, alSym(alCat("__nt_erased:", s)))
	} else if ((alEqual(s, "num") || alEqual(s, "number")) &&
		(!(alGet(smap, alSym(alCat("__typ_decl:", s))) == nil))) {
		return xaeStructPt(s)
	} else {
		return xaeNormSymType(s)
	}
}

// Checks whether a runtime descriptor value is a string starting with the given prefix (zero substring allocation).
func xaeStrPfxP(s any, pfx string) bool {
	return (stringp(s) && alTruthy(stringEqAt(s, 0, pfx)))
}

// Recovers the inner runtime descriptor of an "opt:<inner>" nullable descriptor, mirroring xae-type-ok-p's decoding.
func xaeOptInnerPt(pt string) any {
	inS := alSub(pt, 4, alLen(pt))
	if alEqual(inS, "i64") {
		return 1
	} else if ((alLen(inS) > 7) && alEqual(alSub(inS, 0, 7), "struct:")) {
		return xaeStructPt(alSub(inS, 7, alLen(inS)))
	} else {
		return inS
	}
}

// Recognizes a closed-union (or m ...) runtime descriptor, distinct from (name . __dtype:name) struct pairs.
func xaeOrPtP(pt any) bool {
	return (pairp(pt) && alEq(alHead(pt), alSym("or")) && pairp(alTail(pt)))
}

// Recognizes a nullable closed-union (opt or m ...) runtime descriptor.
func xaeOptPtP(pt any) bool {
	return (pairp(pt) && alEq(alHead(pt), alSym("opt")) && pairp(alTail(pt)))
}

// Recognizes either union descriptor flavour so diagnostics can print a readable expected type.
func xaeUnionPtP(pt any) bool {
	return (alTruthy(xaeOrPtP(pt)) || alTruthy(xaeOptPtP(pt)))
}

// Tests membership of a normalized descriptor in a member list by value equality (union deduplication).
func xaePtMemberP(pt any, xs any) bool {
	return (pairp(xs) && (alEqual(pt, alHead(xs)) || alTruthy(xaePtMemberP(pt, alTail(xs)))))
}

// Map-backed O(N) union descriptor deduplication preserving first-occurrence declaration order.
// local
func xaePtDedupSeen(xs any, seen any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		x := alHead(xs)
		if alHas(seen, x) {
			return xaePtDedupSeen(alTail(xs), seen, acc)
		} else {
			return xaePtDedupSeen(alTail(xs), alPut(seen, x, true), alCons(x, acc))
		}
	}
}

// Seed a deduplication map from an initial reversed accumulator list.
// local
func xaePtSeedSeen(xs any, seen any) any {
	if (xs == nil) {
		return seen
	} else {
		return xaePtSeedSeen(alTail(xs), alPut(seen, alHead(xs), true))
	}
}

// Deduplicates union member descriptors while preserving their declaration order.
func xaePtDedup(xs any, acc any) any {
	return xaePtDedupSeen(xs, xaePtSeedSeen(acc, map[any]any{}), acc)
}

// Detects a union member that imposes no runtime check, which makes the whole union unchecked.
func xaePtsAnyTrivialP(pts any) bool {
	return (pairp(pts) &&
		(alTruthy(xaePtTrivialP(alHead(pts))) || alTruthy(xaePtsAnyTrivialP(alTail(pts)))))
}

// Normalizes a (? T) inner descriptor into the union member list, reporting the hoisted nullability separately.
func xaeUnionAddMember(nt any, opt any, acc any) any {
	if alTruthy(xaeOrPtP(nt)) {
		return alCons(opt, xaeRevAppend(alTail(nt), acc))
	} else if alTruthy(xaeOptPtP(nt)) {
		return alCons(true, xaeRevAppend(alTail(alTail(nt)), acc))
	} else if (stringp(nt) && alTruthy(xaeStrPfxP(nt, "opt:"))) {
		return alCons(true, alCons(xaeOptInnerPt(nt), acc))
	} else {
		return alCons(opt, alCons(nt, acc))
	}
}

// Normalizes every closed-union member, flattening nested unions and hoisting nil/(? T) members into one optional flag.
func xaeNormUnionMembers(ms any, tpset any, smap any, opt any, acc any) any {
	if (ms == nil) {
		return alCons(opt, reverse(acc))
	} else {
		m := alHead(ms)
		if ((m == nil) || (symbolp(m) && alEqual(stringDowncase(alStr(m)), "nil"))) {
			return xaeNormUnionMembers(alTail(ms), tpset, smap, true, acc)
		} else {
			pr := xaeUnionAddMember(xaeNormType(m, tpset, smap), opt, acc)
			return xaeNormUnionMembers(alTail(ms), tpset, smap, alHead(pr), alTail(pr))
		}
	}
}

// Builds the runtime descriptor of a closed union: an unchecked 0 when any member is unchecked, the bare member when
// one survives deduplication, and an (or ...) / nullable (opt or ...) descriptor otherwise.
func xaeNormUnionType(ms any, tpset any, smap any) any {
	pr := xaeNormUnionMembers(ms, tpset, smap, nil, nil)
	opt := alHead(pr)
	mems := xaePtDedup(alTail(pr), nil)
	if (mems == nil) {
		return 0
	} else if alTruthy(xaePtsAnyTrivialP(mems)) {
		return 0
	} else if (alTail(mems) == nil) {
		if alTruthy(opt) {
			return xaeNormOptType(alHead(mems))
		} else {
			return alHead(mems)
		}
	} else if alTruthy(opt) {
		return alCons(alSym("opt"), alCons(alSym("or"), mems))
	} else {
		return alCons(alSym("or"), mems)
	}
}

// Normalizes the inner runtime descriptor of an optional (? T) type, collapsing nested optionals and preserving nil-compatible types.
func xaeNormOptType(inner any) any {
	if (alEqual(inner, 0) || alEqual(inner, "bool") || alEqual(inner, "list")) {
		return inner
	} else if alEqual(inner, 1) {
		return "opt:i64"
	} else if alTruthy(xaeStrPfxP(inner, "opt:")) {
		return inner
	} else if stringp(inner) {
		return alCat("opt:", inner)
	} else if alTruthy(xaeOrPtP(inner)) {
		return alCons(alSym("opt"), inner)
	} else if alTruthy(xaeOptPtP(inner)) {
		return inner
	} else if pairp(inner) {
		return alCat("opt:struct:", alStr(alHead(inner)))
	} else {
		return 0
	}
}

// Normalizes a surface type expression (expanding aliases, stripping !, and erasing generic type params) into a runtime descriptor.
func xaeNormType(typ0 any, tpset any, smap any) any {
	typ := xaeExpandType(typ0, smap, tpset, map[any]any{}, map[any]any{})
	if (typ == nil) {
		return 0
	} else if symbolp(typ) {
		s := stringDowncase(alStr(typ))
		if ((alLen(s) > 1) &&
			((alAt(s, 0) == 33) ||
				((alAt(s, 0) == 38) && alHas(smap, alSym(alCat("__nt_erased:", alSub(s, 1, alLen(s)))))))) {
			return xaeNormSymTypeIn(alSub(s, 1, alLen(s)), smap)
		} else if alHas(tpset, s) {
			return 0
		} else {
			return xaeNormSymTypeIn(s, smap)
		}
	} else if (pairp(typ) && symbolp(alHead(typ))) {
		hs := xaeUnbangTypeStr(alHead(typ))
		if alTruthy(xaeT12QuoteTypeP(typ)) {
			return xaeT12SingletonPt(typ)
		} else if alEqual(hs, "record") {
			return xaeT15NormRecord(typ, tpset, smap)
		} else if alTruthy(xaeT12RefineP(typ, smap, tpset)) {
			return xaeNormType(alHead(typ), tpset, smap)
		} else if alEqual(hs, "vec") {
			as := alTail(typ)
			if (!(xaeProperListLenLoop(as, 0) == 2)) {
				return "vec"
			} else if pairp(alHead(alTail(as))) {
				return xaeT21NormVecLen("vec", alHead(alTail(as)))
			} else if alTruthy(xaeT12LenSymP(alHead(alTail(as)))) {
				return xaeT12LenvarPt("vec", alHead(alTail(as)))
			} else if alTruthy(xaeVecLenOkP(alHead(alTail(as)))) {
				return alCat("vecn:", alStr(alHead(alTail(as))))
			} else {
				return "vec"
			}
		} else if alTruthy(xaeTypedVecHeadP(hs)) {
			as := alTail(typ)
			if (!(xaeProperListLenLoop(as, 0) == 1)) {
				return hs
			} else if pairp(alHead(as)) {
				return xaeT21NormVecLen(hs, alHead(as))
			} else if alTruthy(xaeT12LenSymP(alHead(as))) {
				return xaeT12LenvarPt(hs, alHead(as))
			} else if alTruthy(xaeVecLenOkP(alHead(as))) {
				return alCat(xaeTypedVecPfx(hs), alStr(alHead(as)))
			} else {
				return hs
			}
		} else if (alEqual(hs, "pvec") ||
			alEqual(hs, "list") ||
			alEqual(hs, "map") ||
			alEqual(hs, "pair") ||
			alEqual(hs, "future")) {
			return hs
		} else if alEqual(hs, "pid") {
			return "pid"
		} else if alEqual(hs, "or") {
			return xaeNormUnionType(alTail(typ), tpset, smap)
		} else if (alEqual(hs, "fn") || alEqual(hs, "function")) {
			return "fn"
		} else if alEqual(hs, "values") {
			return 0
		} else if alEqual(hs, "tuple") {
			n := xaeProperListLenLoop(alTail(typ), 0)
			if (n >= 1) {
				return alCat("tup:", alStr(n))
			} else {
				return 0
			}
		} else if alEqual(hs, "?") {
			return xaeNormOptType(func() any { if pairp(alTail(typ)) { return xaeNormType(alHead(alTail(typ)), tpset, smap) }; return 0 }())
		} else if (alEqual(hs, "struct") && pairp(alTail(typ)) && symbolp(alHead(alTail(typ)))) {
			return xaeStructPt(stringDowncase(alStr(alHead(alTail(typ)))))
		} else if alEqual(hs, "dyn") {
			return xaeT18bNormDyn(typ, smap)
		} else if alHas(smap, alSym(alCat("__nt_erased:", hs))) {
			return alGet(smap, alSym(alCat("__nt_erased:", hs)))
		} else if (alTruthy(xaeT21aSymAmpP(alHead(typ))) &&
			alHas(smap, alSym(alCat("__nt_erased:", alSub(hs, 1, alLen(hs)))))) {
			return alGet(smap, alSym(alCat("__nt_erased:", alSub(hs, 1, alLen(hs)))))
		} else {
			return xaeStructPt(hs)
		}
	} else {
		return 0
	}
}

// Return-type marker of a declared `-> T`: the normalised type, or "any" for a declared type that needs no check
// (any/t/nil/bool-like) so the function still truncates its result to ONE value like the compiled modes do;
// `-> (values ...)` declares multiple results and keeps them (marker nil).
// Recognizes a (values ...) return-type annotation so multiple return values are not truncated.
func xaeValuesTypeP(typ any) any {
	return (pairp(typ) && symbolp(alHead(typ)) && alEqual(stringDowncase(alStr(alHead(typ))), "values"))
}

// Produces the return-type check marker for a def -> annotation, truncating 1-slot (values T) and preserving multi-slot values.
func xaeRetMarker(typ0 any, tpset any, smap any) any {
	typ := xaeExpandType(typ0, smap, tpset, map[any]any{}, map[any]any{})
	if alTruthy(xaeValuesTypeP(typ)) {
		slots := alTail(typ)
		if (pairp(slots) && (alTail(slots) == nil)) {
			return "any"
		} else {
			return nil
		}
	} else {
		nt := xaeNormType(typ, tpset, smap)
		if alEqual(nt, 0) {
			return "any"
		} else {
			return nt
		}
	}
}

// Normalizes a list of surface return types into runtime descriptors for multi-value lambda return slot checks.
func xaeNormTypesList(ts any, tpset any, smap any, acc any) any {
	if (ts == nil) {
		return reverse(acc)
	} else {
		return xaeNormTypesList(alTail(ts), tpset, smap, alCons(xaeNormType(alHead(ts), tpset, smap), acc))
	}
}

// Produces the return-type check marker for a lambda -> annotation, matching 74277df AOT: plain normalized type
// (or "any" for truncation) on single -> T and 1-slot (values T), and (mv pt0 ...) on guarded 2+-slot (values ...).
func xaeLamRetMarker(typ0 any, tpset any, smap any) any {
	typ := xaeExpandType(typ0, smap, tpset, map[any]any{}, map[any]any{})
	if alTruthy(xaeValuesTypeP(typ)) {
		slots := alTail(typ)
		if (!pairp(slots)) {
			return nil
		} else if (alTail(slots) == nil) {
			nt := xaeNormType(alHead(slots), tpset, smap)
			if alEqual(nt, 0) {
				return "any"
			} else {
				return nt
			}
		} else {
			pts := xaeNormTypesList(slots, tpset, smap, nil)
			if alTruthy(xaeListAllP(xaePtTrivialP, pts)) {
				return nil
			} else {
				return alCons(alSym("mv"), pts)
			}
		}
	} else {
		nt := xaeNormType(typ, tpset, smap)
		if alEqual(nt, 0) {
			return "any"
		} else {
			return nt
		}
	}
}

// Checks whether an integer fits in signed 64-bit two's-complement raw i64 range.
func xaeFix64p(v any) any {
	return (numberp(v) && (!f64p(v)) && (v >= -9223372036854775808) && (v <= 9223372036854775807))
}

// Parses an unsigned decimal integer suffix starting at index i in s, returning -1 on non-digits or fixnum overflow.
func xaeParseUintLoop(s string, i int64, n int64, acc int64) int64 {
	if (i >= n) {
		return acc
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			d := alWrap((c - 48))
			if ((acc > 115292150460684697) || ((acc == 115292150460684697) && (d > 5))) {
				return -1
			} else {
				return xaeParseUintLoop(s, alWrap((i + 1)), n, alWrap((alWrap((acc * 10)) + d)))
			}
		} else {
			return -1
		}
	}
}

// Returns the raw-struct kind ('raw-i64 or 'raw-f64) for a struct tag symbol in smap, or nil for boxed structs and other values.
func xaeRawStructKind(tag any, smap any) any {
	if symbolp(tag) {
		return alGet(smap, alSym(alCat("__raw_tag:", alStr(tag))))
	} else {
		return nil
	}
}

// Checks whether every field slot [i..nf] of a raw-i64 or raw-f64 struct vector satisfies its unboxed field representation.
func xaeRawStructFieldsOkP(v []any, i int64, nf int64, rkind AlSym) bool {
	if (i > nf) {
		return true
	} else if alEq(rkind, alSym("raw-i64")) {
		return (alTruthy(xaeFix64p(alAt(v, i))) &&
			alTruthy(xaeRawStructFieldsOkP(v, alWrap((i + 1)), nf, rkind)))
	} else if alEq(rkind, alSym("raw-f64")) {
		return (f64p(alAt(v, i)) && alTruthy(xaeRawStructFieldsOkP(v, alWrap((i + 1)), nf, rkind)))
	} else {
		return true
	}
}

// Succeeds when a value satisfies at least one member of a closed union, mirroring the compiled union guard.
func xaeUnionOkP(ms any, v any, smap any) bool {
	return (pairp(ms) &&
		(alTruthy(xaeTypeOkP(alHead(ms), v, smap)) || alTruthy(xaeUnionOkP(alTail(ms), v, smap))))
}

// Collect rendered union member names in O(N) time for `xae-union-name`.
// local
func xaeUnionNameParts(ms any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		return xaeUnionNameParts(alTail(ms), alCons(xaeTypeExpectedName(alHead(ms)), acc))
	}
}

// Joins union member names with " | " so a failed union guard can name every accepted alternative.
func xaeUnionName(ms any, acc string) string {
	joined := stringJoin(xaeUnionNameParts(ms, nil), " | ")
	if alEqual(acc, "") {
		return joined
	} else if alEqual(joined, "") {
		return acc
	} else {
		return alCat(acc, " | ", joined)
	}
}

// Renders a normalized runtime descriptor as the readable type name used in union type-error diagnostics
// ("i64 | str", "(? (i64 | str))"), falling back to the descriptor's own spelling for atomic types.
func xaeTypeExpectedName(pt any) string {
	if (pt == nil) {
		return "any"
	} else if alEqual(pt, 0) {
		return "any"
	} else if alEqual(pt, 1) {
		return "i64"
	} else if alEqual(pt, "i64raw") {
		return "i64"
	} else if alTruthy(xaeOrPtP(pt)) {
		return xaeUnionName(alTail(pt), "")
	} else if alTruthy(xaeOptPtP(pt)) {
		return alCat("(? (", xaeTypeExpectedName(alTail(pt)), "))")
	} else if pairp(pt) {
		return alStr(alHead(pt))
	} else if alTruthy(xaeT21VlinPtP(pt)) {
		return xaeT21VlinPtName(pt)
	} else if alTruthy(xaeStrPfxP(pt, "vecn:")) {
		return alCat("(vec _ ", alSub(pt, 5, alLen(pt)), ")")
	} else if alTruthy(xaeStrPfxP(pt, "f64vn:")) {
		return alCat("(f64-vec ", alSub(pt, 6, alLen(pt)), ")")
	} else if alTruthy(xaeStrPfxP(pt, "i64vn:")) {
		return alCat("(i64-vec ", alSub(pt, 6, alLen(pt)), ")")
	} else if alTruthy(xaeStrPfxP(pt, "f32vn:")) {
		return alCat("(f32-vec ", alSub(pt, 6, alLen(pt)), ")")
	} else if alTruthy(xaeStrPfxP(pt, "i32vn:")) {
		return alCat("(i32-vec ", alSub(pt, 6, alLen(pt)), ")")
	} else if alTruthy(xaeStrPfxP(pt, "u8vn:")) {
		return alCat("(u8-vec ", alSub(pt, 5, alLen(pt)), ")")
	} else if alTruthy(xaeStrPfxP(pt, "opt:")) {
		return alCat("(? ", xaeTypeExpectedName(xaeOptInnerPt(pt)), ")")
	} else if alTruthy(xaeStrPfxP(pt, "tup:")) {
		return alCat("(tuple ", alSub(pt, 4, alLen(pt)), ")")
	} else if alTruthy(xaeStrPfxP(pt, "sym:")) {
		return alCat("'", alSub(pt, 4, alLen(pt)))
	} else if alTruthy(xaeStrPfxP(pt, "rec:")) {
		return alSub(pt, 4, alLen(pt))
	} else if alTruthy(xaeStrPfxP(pt, "dyn:")) {
		return alCat("(dyn ", alSub(pt, 4, alLen(pt)), ")")
	} else if alTruthy(xaeT12LenvarPtP(pt)) {
		return xaeT12LenvarName(pt)
	} else if stringp(pt) {
		return pt
	} else {
		return "any"
	}
}

// Evaluates a normalized runtime type guard against a value, matching AOT struct, ADT, tuple, future, optional, and i64 checks.
func xaeTypeOkP(pt any, v any, smap any) any {
	if alTruthy(xaeT21RetPtP(pt)) {
		return xaeT21RetOkP(pt, v)
	} else if alEqual(pt, 0) {
		return true
	} else if alEqual(pt, "any") {
		return true
	} else if alEqual(pt, 1) {
		return alAnd(numberp(v), func() any { return xaeFix61p(v) })
	} else if alEqual(pt, "int") {
		return (numberp(v) && (!f64p(v)))
	} else if alEqual(pt, "num") {
		return (f64p(v) || numberp(v))
	} else if alTruthy(xaeOrPtP(pt)) {
		return xaeUnionOkP(alTail(pt), v, smap)
	} else if alTruthy(xaeOptPtP(pt)) {
		return alOr((v == nil), func() any { return xaeTypeOkP(alTail(pt), v, smap) })
	} else if pairp(pt) {
		st := alGet(smap, alHead(pt))
		if ((!(st == nil)) && symbolp(alHead(st))) {
			rk := xaeRawStructKind(alHead(st), smap)
			if (rk == nil) {
				return alAnd(
					xaePlainVecP(v),
					func() any {
						return ((alLen(v) == alWrap((alTail(st) + 1))) && alEq(alAt(v, 0), alHead(st)))
					},
				)
			} else {
				return alAnd(
					xaeRawStructP(v),
					func() any {
						return alAnd(
							alEq(xaeRawStructRkind(v), rk),
							func() any {
								return func() any {
									iv := xaeRawStructInner(v)
									return alAnd(
										(alLen(iv) == alWrap((alTail(st) + 1))),
										func() any {
											return alAnd(
												alEq(alAt(iv, 0), alHead(st)),
												func() any {
													return xaeRawStructFieldsOkP(iv, 1, alTail(st), rk)
												},
											)
										},
									)
								}()
							},
						)
					},
				)
			}
		} else {
			dt := alGet(smap, alTail(pt))
			if (dt == nil) {
				return true
			} else {
				return alAnd(
					xaePlainVecP(v),
					func() any {
						return alAnd(
							(alLen(v) >= 1),
							func() any {
								return func() any {
									tg := alAt(v, 0)
									return alAnd(
										numberp(tg),
										func() any {
											return alAnd(
												xaeFix61p(tg),
												func() any {
													return ((tg >= alHead(dt)) && (tg < alWrap((alHead(dt) + alTail(dt)))))
												},
											)
										},
									)
								}()
							},
						)
					},
				)
			}
		}
	} else if alEqual(pt, "f64") {
		return f64p(v)
	} else if alEqual(pt, "str") {
		return stringp(v)
	} else if alEqual(pt, "sym") {
		return symbolp(v)
	} else if alEqual(pt, "bool") {
		return true
	} else if alEqual(pt, "list") {
		return ((v == nil) || pairp(v))
	} else if alEqual(pt, "pair") {
		return pairp(v)
	} else if alEqual(pt, "fn") {
		return alAnd(functionp(v), func() any { return (!alTruthy(xaeFuturep(v))) })
	} else if alEqual(pt, "future") {
		return xaeFuturep(v)
	} else if alEqual(pt, "vec") {
		return xaeVecp(v)
	} else if alEqual(pt, "pvec") {
		return alAnd(xaePlainVecP(v), func() any { return pvecp(v) })
	} else if alEqual(pt, "map") {
		return xaeMapp(v)
	} else if alEqual(pt, "slice") {
		return slicep(v)
	} else if alEqual(pt, "pid") {
		return pidp(v)
	} else if alEqual(pt, "i64-vec") {
		return i64Vecp(v)
	} else if alEqual(pt, "f32-vec") {
		return f32Vecp(v)
	} else if alEqual(pt, "i32-vec") {
		return i32Vecp(v)
	} else if alEqual(pt, "u8-vec") {
		return u8Vecp(v)
	} else if alEqual(pt, "strbuf") {
		return strbufp(v)
	} else if alEqual(pt, "f64-vec") {
		return f64Vecp(v)
	} else if alEqual(pt, "i64raw") {
		return xaeFix64p(v)
	} else if alTruthy(xaeT21VlinPtP(pt)) {
		return xaeT21VlinKindOkP(pt, v)
	} else if alTruthy(xaeStrPfxP(pt, "vecn:")) {
		n := xaeParseUintLoop(pt, 5, alLen(pt), 0)
		return alAnd(
			(n >= 0),
			func() any {
				return alAnd(xaePlainVecP(v), func() any { return (alLen(v) == n) })
			},
		)
	} else if alTruthy(xaeStrPfxP(pt, "f64vn:")) {
		n := xaeParseUintLoop(pt, 6, alLen(pt), 0)
		return ((n >= 0) && f64Vecp(v) && (alLen(v) == n))
	} else if alTruthy(xaeStrPfxP(pt, "i64vn:")) {
		n := xaeParseUintLoop(pt, 6, alLen(pt), 0)
		return ((n >= 0) && i64Vecp(v) && (alLen(v) == n))
	} else if alTruthy(xaeStrPfxP(pt, "f32vn:")) {
		n := xaeParseUintLoop(pt, 6, alLen(pt), 0)
		return ((n >= 0) && f32Vecp(v) && (alLen(v) == n))
	} else if alTruthy(xaeStrPfxP(pt, "i32vn:")) {
		n := xaeParseUintLoop(pt, 6, alLen(pt), 0)
		return ((n >= 0) && i32Vecp(v) && (alLen(v) == n))
	} else if alTruthy(xaeStrPfxP(pt, "u8vn:")) {
		n := xaeParseUintLoop(pt, 5, alLen(pt), 0)
		return ((n >= 0) && u8Vecp(v) && (alLen(v) == n))
	} else if alTruthy(xaeStrPfxP(pt, "sym:")) {
		return xaeT12SingletonOkP(pt, v)
	} else if alTruthy(xaeStrPfxP(pt, "rec:")) {
		return xaeT15RecOkP(pt, v, smap)
	} else if alTruthy(xaeStrPfxP(pt, "dyn:")) {
		return xaeT18bDynOkP(pt, v, smap)
	} else if alTruthy(xaeT12LenvarPtP(pt)) {
		return xaeTypeOkP(xaeT12LenvarHead(pt), v, smap)
	} else if (stringp(pt) && (alLen(pt) > 4) && alEqual(alSub(pt, 0, 4), "tup:")) {
		tn := xaeParseUintLoop(pt, 4, alLen(pt), 0)
		return alAnd(
			(tn >= 1),
			func() any {
				return alAnd(xaePlainVecP(v), func() any { return (alLen(v) == tn) })
			},
		)
	} else if (stringp(pt) && (alLen(pt) > 4) && alEqual(alSub(pt, 0, 4), "opt:")) {
		if (v == nil) {
			return true
		} else {
			inS := alSub(pt, 4, alLen(pt))
			if alEqual(inS, "i64") {
				return xaeTypeOkP(1, v, smap)
			} else if ((alLen(inS) > 7) && alEqual(alSub(inS, 0, 7), "struct:")) {
				return xaeTypeOkP(xaeStructPt(alSub(inS, 7, alLen(inS))), v, smap)
			} else {
				return xaeTypeOkP(inS, v, smap)
			}
		}
	} else {
		return true
	}
}

// Recognizes the Wave-T12 descriptors (singleton symbol literals and length-indexed vectors) whose guard failure
// names the expected and the actual type, like a union, instead of the bare "Runtime type error".
func xaeT12NamedPtP(pt any) bool {
	return (alTruthy(xaeStrPfxP(pt, "sym:")) || alTruthy(xaeT12LenvarPtP(pt)))
}

// Recognizes the Wave-T11 exact-numeric descriptors (int, num and their nullable forms), whose guard failures report
// "Type error: expected <name>, got <name>" like a union instead of the bare "Runtime type error".
func xaeExactNumPtP(pt any) bool {
	return (alEqual(pt, "int") || alEqual(pt, "num") || alEqual(pt, "opt:int") || alEqual(pt, "opt:num"))
}

// Checks all typed call arguments against parameter descriptors, fast-pathing `any` (0) and `i64` (1) inline.
func xaeCheckPtypes(pts any, vals any, smap any, cname any) any {
	if ((pts == nil) || (vals == nil)) {
		return true
	} else {
		pt := alHead(pts)
		v := alHead(vals)
		if (alEq(pt, 0) || (alEq(pt, 1) && alTruthy(fixnump(v))) || alTruthy(xaeTypeOkP(pt, v, smap))) {
			return xaeCheckPtypes(alTail(pts), alTail(vals), smap, cname)
		} else if alEqual(pt, 1) {
			if (numberp(v) && (!f64p(v))) {
				return xaeRaise("i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)")
			} else {
				return xaeRaise(alCat("Type error: expected i64, got ", xaeTypeName(v)))
			}
		} else if alEqual(pt, "i64raw") {
			if (numberp(v) && (!f64p(v))) {
				return xaeRaise("i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)")
			} else {
				return xaeRaise(alCat("Type error: expected i64, got ", xaeTypeName(v)))
			}
		} else if (alTruthy(xaeUnionPtP(pt)) || alTruthy(xaeExactNumPtP(pt)) || alTruthy(xaeT12NamedPtP(pt))) {
			return xaeRaise(alCat("Type error: expected ", xaeTypeExpectedName(pt), ", got ", xaeTypeName(v)))
		} else {
			return xaeRaise("Runtime type error")
		}
	}
}

// Checks a typed lambda's arguments: any failure raises compiled code's newline-free
// "Type error: lambda parameter <name> failed runtime type check".
func xaeCheckLamPtypes(names any, pts any, vals any, smap any) any {
	if ((pts == nil) || (vals == nil) || (!pairp(names))) {
		return true
	} else if alTruthy(xaeTypeOkP(alHead(pts), alHead(vals), smap)) {
		return xaeCheckLamPtypes(alTail(names), alTail(pts), alTail(vals), smap)
	} else {
		return xaeRaiseNonl(alCat("Type error: lambda parameter ", alStr(alHead(names)), " failed runtime type check"))
	}
}

// Compiled lambdas support at most 8 return values: reject a lambda's `-> (values ...)` return type (after alias expansion)
// with more slots at load time like the compiler, also in code that never runs (a def's declared type is not limited).
func xaeCheckRetValuesArity(typ any, smap any, tpset any) any {
	x := xaeExpandType(typ, smap, tpset, map[any]any{}, map[any]any{})
	if (alTruthy(xaeValuesTypeP(x)) && (xaeProperListLenLoop(alTail(x), 0) > 8)) {
		return xaeRaise("values: more than 8 return values not supported")
	} else {
		return true
	}
}

// Recognizes a multi-value lambda return descriptor (mv pt0 pt1 ...), distinct from (struct-name . __dtype:name) pairs.
func xaeMvPtP(pt any) bool {
	return (pairp(pt) && alEq(alHead(pt), alSym("mv")) && pairp(alTail(pt)))
}

// Recognizes a lambda single `-> T` return descriptor, whose AOT failure wording omits the expected/got detail.
func xaeLamPtP(pt any) bool {
	return (pairp(pt) && alEq(alHead(pt), xaeLamRetTag))
}

// Validates each slot of a multi-value lambda return, padding missing slots with nil and truncating extras to declared arity.
func xaeCheckMvSlots(pts any, mvals any, idx int64, smap any, acc any) any {
	if (pts == nil) {
		return reverse(acc)
	} else {
		v := func() any { if pairp(mvals) { return alHead(mvals) }; return nil }()
		rest := func() any { if pairp(mvals) { return alTail(mvals) }; return nil }()
		if alTruthy(xaeTypeOkP(alHead(pts), v, smap)) {
			return xaeCheckMvSlots(alTail(pts), rest, alWrap((idx + 1)), smap, alCons(v, acc))
		} else {
			return xaeRaiseNonl(alCat("Type error: lambda return slot ", alStr(idx), " failed runtime type check"))
		}
	}
}

// Checks a function's return value against all accumulated tail-chain return-type descriptors, preserving multi-values unless truncated by a return marker.
func xaeCheckRets(pend any, v any, smap any, cname any) any {
	if (pend == nil) {
		return v
	} else {
		pt := alHead(pend)
		if alTruthy(xaeMvPtP(pt)) {
			mvals := func() any { if alTruthy(xaeMvp(v)) { return alTail(v) }; return []any{v} }()
			trunc := xaeCheckMvSlots(alTail(pt), mvals, 0, smap, nil)
			nv := func() any { if (alTail(trunc) == nil) { return alHead(trunc) }; return alCons(xaeMvSentinel, trunc) }()
			return xaeCheckRets(alTail(pend), nv, smap, cname)
		} else if alTruthy(xaeLamPtP(pt)) {
			sv := xaeSingle(v)
			if alTruthy(xaeTypeOkP(alTail(pt), sv, smap)) {
				return xaeCheckRets(alTail(pend), sv, smap, cname)
			} else {
				return xaeRaiseNonl("Type error: lambda return failed runtime type check")
			}
		} else {
			sv := xaeSingle(v)
			if alTruthy(xaeTypeOkP(pt, sv, smap)) {
				return xaeCheckRets(alTail(pend), sv, smap, cname)
			} else if (alEqual(pt, 1) || alEqual(pt, "opt:i64")) {
				if (numberp(sv) && (!f64p(sv))) {
					return xaeRaise("i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)")
				} else {
					return xaeRaise(alCat("Type error: expected i64, got ", xaeTypeName(sv)))
				}
			} else if alEqual(pt, "i64raw") {
				if (numberp(sv) && (!f64p(sv))) {
					return xaeRaise("i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)")
				} else {
					return xaeRaise(alCat("Type error: expected i64, got ", xaeTypeName(sv)))
				}
			} else if (alTruthy(xaeUnionPtP(pt)) || alTruthy(xaeExactNumPtP(pt)) || alTruthy(xaeT12NamedPtP(pt))) {
				return xaeRaise(alCat("Type error: expected ", xaeTypeExpectedName(pt), ", got ", xaeTypeName(sv)))
			} else {
				return xaeRaise("Runtime type error")
			}
		}
	}
}

// Identifies type descriptors (nil, any/0, bool) that impose no runtime representation check.
func xaePtTrivialP(pt any) bool {
	return ((pt == nil) || alEqual(pt, 0) || alEqual(pt, "bool"))
}

// Removes existing occurrences of `pt` from a tail frame's pending return-type list for move-to-front dedup.
func xaePtRemove(pt any, xs []any, acc []any) []any {
	if (xs == nil) {
		return reverse(acc)
	} else if alEqual(pt, alHead(xs)) {
		return xaePtRemove(pt, alTail(xs), acc)
	} else {
		return xaePtRemove(pt, alTail(xs), alCons(alHead(xs), acc))
	}
}

// Typed return with tail-call preservation using explicit unboxed depth `d` so self-tail loops avoid genv copies,
// moving each tail return type to the front (deduplicated) to preserve exact inner-to-outer error ordering.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalSeqRtD(body any, lenv any, cgenv any, rt any, cname any, d int64) any {
	cur := alAt(cgenv, 10)
	if ((!(cur == nil)) && (alHead(cur) == d)) {
		ps := alTail(cur)
		g1 := func() any { if (pairp(ps) && (alEq(rt, alHead(ps)) || alEqual(rt, alHead(ps)))) { return cgenv }; return xaeGenvWithChk(cgenv, alCons(d, alCons(rt, xaePtRemove(rt, ps, nil)))) }()
		if (pairp(body) && (alTail(body) == nil)) {
			return xaeEvalRawD(alHead(body), lenv, g1, d)
		} else {
			return xaeEvalSeqD(body, lenv, g1, d)
		}
	} else if alTruthy(xaeDepthLimitM(d, cgenv)) {
		return xaeRaise("Maximum recursion depth exceeded")
	} else {
		nd := alWrap((d + 1))
		g1 := xaeGenvWithChk(cgenv, alCons(nd, []any{rt}))
		res, ng := func() any { if (pairp(body) && (alTail(body) == nil)) { return xaeEvalRawD(alHead(body), lenv, g1, nd) }; return xaeEvalSeqD(body, lenv, g1, nd) }()
		pendPair := alAt(ng, 10)
		pend := func() any { if (pairp(pendPair) && (alHead(pendPair) == nd)) { return alTail(pendPair) }; return []any{rt} }()
		ng1 := func() any { if alEq(ng, g1) { return cgenv }; return xaeGenvWithChk(ng, cur) }()
		res1 := func() any { if (pairp(pend) && (alTail(pend) == nil) && alEq(alHead(pend), 1) && alTruthy(fixnump(res))) { return res }; return xaeCheckRets(pend, res, alAt(ng1, 5), cname) }()
		return alValues(res1, ng1)
	}
}

// Normalizes a `&rest` binder's annotation to the packed-list runtime descriptor: `0` when unannotated and
// gradual, else `"list"`. Elements are not checked one by one: a non-rest `(list T)` parameter is guarded
// the same way in both engines, so checking rest elements here would make `alien-eval` reject gradual
// programs that compile and run. The annotation is still expanded so an invalid one is rejected.
func xaeNormRestPtype(rp any, tpset any, smap any) any {
	if (pairp(rp) && pairp(alTail(rp))) {
		_et := xaeExpandType(alHead(alTail(rp)), smap, tpset, map[any]any{}, map[any]any{})
		return "list"
	} else {
		return 0
	}
}

// Extracts normalized runtime type descriptors for each parameter in a function signature, mapping a &rest binder's
// annotation onto the packed-list slot so descriptors stay aligned with the parsed binder names.
func xaeParamsPtypes(xs any, tpset any, smap any) any {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xaeRestMarkerP(alHead(xs))) {
		if pairp(alTail(xs)) {
			return []any{xaeNormRestPtype(alHead(alTail(xs)), tpset, smap)}
		} else {
			return nil
		}
	} else {
		return alCons(func() any { if (pairp(alHead(xs)) && pairp(alTail(alHead(xs)))) { return xaeNormType(alHead(alTail(alHead(xs))), tpset, smap) }; return 0 }(), xaeParamsPtypes(alTail(xs), tpset, smap))
	}
}

// Checks whether every parameter type descriptor is untyped (0) so call-time type checks can be skipped.
func xaeAllTrivialP(pts []any) bool {
	return xaeListAllP(
		func(pt any) any {
			return alEqual(pt, 0)
		},
		pts,
	)
}

// Heuristic distinguishing a single typed struct field (f T) from a list of untyped field names.
func xaeFieldTexprP(texpr any, tpset any, smap any) any {
	if alTruthy(xaeKnownTypeSymP(texpr)) {
		return true
	} else if alTruthy(xaeSymBangP(texpr)) {
		xaeCheckBangType(texpr)
		return true
	} else if symbolp(texpr) {
		low := stringDowncase(alStr(texpr))
		return ((stringFind(low, "/", 0) >= 0) ||
			alHas(tpset, low) ||
			(!(alGet(smap, texpr) == nil)) ||
			(!(alGet(smap, alSym(low)) == nil)) ||
			(!(alGet(smap, alSym(alCat("__typ_decl:", low))) == nil)))
	} else if (pairp(texpr) && (xaeProperListLenLoop(texpr, 0) >= 0) && symbolp(alHead(texpr))) {
		return true
	} else {
		return nil
	}
}

// Recognizes nullary builtin/scalar value type names eligible for bare-field auto-promotion,
// excluding form-head keywords and compound-only type constructors (`?`, `tuple`, `or`, `record`, `dyn`).
func xaePromotableBuiltinP(sp any) bool {
	return (alTruthy(xaeAtomicTypeSymP(sp)) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(sp))
			return ((!(alEqual(s, "t"))) && (!(alEqual(s, "nil"))) && (!(alEqual(s, "_"))))
		}()))
}

// Auto-promotes a bare-symbol field spec whose name is a 0-arity declared type (struct, data, newtype, or
// type alias), an in-scope value generic type parameter, or a nullary builtin value type to `(<low> <Type>)`,
// preserving any improper tail verbatim so malformed field lists stay rejected by `xae-validate-fields`.
func xaeRewriteFieldsTypePromote(fields any, smap any, tpset any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else if (!pairp(fields)) {
		return xaeRevOnto(acc, fields)
	} else {
		sp := alHead(fields)
		bare := (symbolp(sp) && (!(sp == nil)) && (!(alEq(sp, true))))
		if (bare == nil) {
			return xaeRewriteFieldsTypePromote(alTail(fields), smap, tpset, alCons(sp, acc))
		} else {
			fnm := stringDowncase(alStr(sp))
			ar := xaeLookupTdeclArity(fnm, smap)
			prom := func() any {
				if (!(ar == nil)) {
					return (ar == 0)
				} else if (alHas(tpset, fnm) && (alLen(fnm) > 0) && (!(alAt(fnm, 0) == 33))) {
					return true
				} else {
					return xaePromotableBuiltinP(sp)
				}
			}()
			return xaeRewriteFieldsTypePromote(
				alTail(fields),
				smap,
				tpset,
				alCons(func() any { if alTruthy(prom) { return []any{alSym(fnm), sp} }; return sp }(), acc),
			)
		}
	}
}

// Auto-promotes bare-symbol field specs across every ADT variant list in `vs`, preserving improper tails.
func xaePromoteDataVariants(vs any, smap any, tpset any, acc any) any {
	if (vs == nil) {
		return reverse(acc)
	} else if (!pairp(vs)) {
		return xaeRevOnto(acc, vs)
	} else if pairp(alHead(vs)) {
		return xaePromoteDataVariants(
			alTail(vs),
			smap,
			tpset,
			alCons(alCons(alHead(alHead(vs)), xaeRewriteFieldsTypePromote(alTail(alHead(vs)), smap, tpset, nil)), acc),
		)
	} else {
		return xaePromoteDataVariants(alTail(vs), smap, tpset, alCons(alHead(vs), acc))
	}
}

// Normalizes both (struct S (f1 f2)) and (struct S f1 f2) field-list syntaxes into a uniform field list,
// auto-promoting bare 0-arity declared/builtin/type-param field specs to typed `(name Type)` pairs.
func xaeDefstructRawFields(r2 any, tpset any, smap any) any {
	raw := func() any {
		if (!pairp(r2)) {
			return r2
		} else if alTruthy(xaeT21aCarrierR2P(r2)) {
			return xaeT21aUnwrapCarrierR2(r2)
		} else if ((alTail(r2) == nil) && ((alHead(r2) == nil) || pairp(alHead(r2)))) {
			f0 := alHead(r2)
			if (f0 == nil) {
				return nil
			} else if (symbolp(alHead(f0)) &&
				pairp(alTail(f0)) &&
				(alTail(alTail(f0)) == nil) &&
				alTruthy(xaeFieldTexprP(alHead(alTail(f0)), tpset, smap))) {
				return []any{f0}
			} else {
				return f0
			}
		} else {
			return r2
		}
	}()
	return xaeRewriteFieldsTypePromote(raw, smap, tpset, nil)
}

// Extracts normalized runtime type descriptors for each declared struct or ADT variant field.
func xaeFieldPts(rawFields any, tpset any, smap any) any {
	if pairp(rawFields) {
		return alCons(func() any { if (pairp(alHead(rawFields)) && pairp(alTail(alHead(rawFields)))) { return xaeNormType(alHead(alTail(alHead(rawFields))), tpset, smap) }; return 0 }(), xaeFieldPts(alTail(rawFields), tpset, smap))
	} else {
		return nil
	}
}

// Detects unboxed all-i64 structs (1..6 fields, non-generic) whose fields accept full 64-bit raw i64s in AOT.
func xaeAllI64PtsP(pts []any) bool {
	return xaeListAllP(
		func(pt any) any {
			return alEqual(pt, 1)
		},
		pts,
	)
}

// Detects unboxed all-f64 structs (1..6 fields, non-generic) matching AOT's xa-raw-f64-struct-p.
func xaeAllF64PtsP(pts []any) bool {
	return xaeListAllP(
		func(pt any) any {
			return alEqual(pt, "f64")
		},
		pts,
	)
}

// Replaces fixnum-i64 descriptors with "i64raw" descriptors for unboxed all-i64 struct constructors and updaters.
func xaeRawI64Pts(pts []any) XaeStrList {
	return xaeListMapAcc(
		func(_p any) any {
			return "i64raw"
		},
		pts,
		nil,
	)
}

// Returns nil when all parameter descriptors are trivial so closures omit unnecessary runtime type checks.
func xaeOptPts(pts []any) []any {
	if alTruthy(xaeAllTrivialP(pts)) {
		return nil
	} else {
		return pts
	}
}

// Extracts lowercase symbol strings from a generic struct/data tparam list without raising on malformed items.
func xaeCollectSymStrs(xs any, acc XaeStrList) XaeStrList {
	if (!pairp(xs)) {
		return acc
	} else if (symbolp(alHead(xs)) && (!(alHead(xs) == nil))) {
		return xaeCollectSymStrs(alTail(xs), alCons(stringDowncase(alStr(alHead(xs))), acc))
	} else {
		return xaeCollectSymStrs(alTail(xs), acc)
	}
}

// Keeps only value type-parameter strings (excluding `!e` effect parameters) for the implicit `__all_tparams` scope.
func xaeFilterValTparams(tps XaeStrList, acc XaeStrList) XaeStrList {
	if (tps == nil) {
		return reverse(acc)
	} else {
		return xaeFilterValTparams(
			alTail(tps),
			func() any { if alTruthy(xaeTparamIsEffP(alHead(tps))) { return acc }; return alCons(alHead(tps), acc) }(),
		)
	}
}

// Records generic struct/data value type-parameter strings in smap under '__all_tparams (matching the compiler's implicit scope).
func xaeSmapAddAllTparams(smap XaeSymMap, tps XaeStrList) XaeSymMap {
	vtps := xaeFilterValTparams(tps, nil)
	if (vtps == nil) {
		return smap
	} else {
		cur := alMapGetOr(smap, alSym("__all_tparams"), map[any]any{})
		return alNarrow[XaeSymMap](alPut(smap, alSym("__all_tparams"), xaeTparamSet(vtps, cur)))
	}
}

// The implicit type-parameter scope of a definition without a generic header: every generic struct and ADT parameter
// (`__all_tparams`). A name the program also declares as a nullary type (struct, ADT, newtype or alias) keeps its
// declared meaning outside its own header in type-name positions, as in the compiler (`xa-all-tparams-type-p`), so it
// stays in scope only as a vector length or record row variable, under its `xae-lr-key`.
func xaeImplicitTpset(smap XaeSymMap) XaeStrSet {
	all := alMapGetOr(smap, alSym("__all_tparams"), map[any]any{})
	return xaeImplicitTpsetLoop(mapKeys(all), smap, all)
}

// Moves each name of `ks` that `smap` declares as a nullary type from `acc` to its `xae-lr-key`.
func xaeImplicitTpsetLoop(ks any, smap XaeSymMap, acc XaeStrSet) XaeStrSet {
	if (ks == nil) {
		return acc
	} else if alEqual(alGet(smap, alSym(alCat("__typ_decl:", alHead(ks)))), 0) {
		return xaeImplicitTpsetLoop(
			alTail(ks),
			smap,
			alPut(alDel(acc, alHead(ks)), xaeLrKey(alHead(ks)), true),
		)
	} else {
		return xaeImplicitTpsetLoop(alTail(ks), smap, acc)
	}
}

// `tpset` key of an implicit parameter that a declared nullary type shadows in type-name positions
// (`xae-implicit-tpset`); no type name can spell it, and only the length and row variable checks read it.
func xaeLrKey(nm string) string {
	return alCat(" lr:", nm)
}

// True when `nm` is in scope under `tpset` as a vector length or record row variable: a header or implicit
// parameter, including one a declared nullary type shadows in type-name positions.
func xaeLrTpP(tpset any, nm string) bool {
	return (alHas(tpset, nm) || alHas(tpset, xaeLrKey(nm)))
}

// Builds a lookup set map from a list of keys to erase generic type parameters during normalization.
func xaeTparamSet[K any](tps []K, acc map[K]bool) map[K]bool {
	if (tps == nil) {
		return acc
	} else {
		return xaeTparamSet(alTail(tps), alPut(acc, alHead(tps), true))
	}
}

// Rejects top-level definitions and struct/data-generated bindings that would hijack private stdlib twins or the
// `__xat_` namespace the monomorphizer reserves for impl helpers and specializations: like the compiler, any name
// containing `__xat_` is refused (specialization names `<fn>__xat_<type>` included) with its diagnostic.
func xaeChkReservedName(nm AlSym) bool {
	low := stringDowncase(alStr(nm))
	if (stringFind(low, "__xat_", 0) >= 0) {
		return xaeRaise(alCat("Trait error: forbidden internal compiler name ", low, ": the __xat_ prefix is reserved for trait lowering"))
	} else {
		__xar_case_k := alSym(low)
		switch __xar_case_k {
		case alSym("xa-pvec-ok-p"), alSym("xa-pvec-len"), alSym("xa-pvec-ref"), alSym("xa-std-parse-lisp-try"):
			return xaeRaise(alCat("Reserved internal name: ", alStr(nm)))
		default:
			return true
		}
	}
}

// Defines typed struct-field accessor (S-f) and functional updater (S-with-f) closures in global scope;
// `fupds` carries each field's declared refinement invariants, rewritten onto the updater's `__xa_snv` parameter, and
// `tsc` is the generic struct's type scope those invariants are checked under (`xae-t12-tscope`).
func xaeDefstructFieldsLoop(nstr any, fields any, idx any, genv any, pts any, cpts any, rawi64 any, fupds any, tsc any) any {
	if (fields == nil) {
		return genv
	} else {
		fstr := alStr(alHead(fields))
		accsym := alSym(alCat(nstr, "-", fstr))
		updsym := alSym(alCat(nstr, "-with-", fstr))
		_ra := xaeChkReservedName(accsym)
		_ru := xaeChkReservedName(updsym)
		stpt := xaeStructPt(nstr)
		g1 := xaeEnvDefineGlobal(
			accsym,
			xaeMakeCloT(
				[]any{alSym("v")},
				[]any{[]any{alSym("__xae_b_vec-ref"), alSym("v"), idx}},
				nil,
				genv,
				alStr(accsym),
				nil,
				nil,
				nil,
				[]any{stpt},
				func() any { if alTruthy(rawi64) { return "i64raw" }; return alHead(pts) }(),
			),
			genv,
		)
		g2 := xaeEnvDefineGlobal(
			updsym,
			xaeMakeCloT(
				[]any{alSym("__xa_sv"), alSym("__xa_snv")},
				[]any{[]any{alSym("__xae_b_vec-set"), alSym("__xa_sv"), idx, alSym("__xa_snv")}},
				tsc,
				g1,
				alStr(updsym),
				func() any { if pairp(fupds) { return alHead(fupds) }; return nil }(),
				nil,
				nil,
				[]any{stpt, alHead(cpts)},
				nil,
			),
			g1,
		)
		return xaeDefstructFieldsLoop(
			nstr,
			alTail(fields),
			alWrap((idx + 1)),
			g2,
			alTail(pts),
			alTail(cpts),
			rawi64,
			func() any { if pairp(fupds) { return alTail(fupds) }; return nil }(),
			tsc,
		)
	}
}

// Mirrors the compiler's xa-mac-validate-fields with identical messages: every struct/variant field spec is a bare
// symbol or a 2-element proper (field type) list with a symbol name, and field names are unique case-insensitively.
func xaeValidateFields(fields any, pfx string, ctx string, seen XaeStrSet) bool {
	if (fields == nil) {
		return true
	} else if (!pairp(fields)) {
		return xaeRaise(alCat(pfx, ": malformed field list in ", ctx))
	} else {
		sp := alHead(fields)
		if (!(symbolp(sp) ||
			(pairp(sp) && symbolp(alHead(sp)) && pairp(alTail(sp)) && (alTail(alTail(sp)) == nil)))) {
			return xaeRaise(alCat(pfx, ": invalid field specification in ", ctx))
		} else {
			fnm := stringDowncase(alStr(func() any { if pairp(sp) { return alHead(sp) }; return sp }()))
			if alHas(seen, fnm) {
				return xaeRaise(alCat(pfx, ": duplicate field name ", fnm, " in ", ctx))
			} else {
				return xaeValidateFields(alTail(fields), pfx, ctx, alPut(seen, fnm, true))
			}
		}
	}
}

// Mirrors the compiler's struct header checks: a struct may reuse neither an evaluated data type's name nor an earlier
// struct's (the `__typ_decl:` prescan entries exist for every declaration, so evaluation-only markers are used).
func xaeChkStructRedecl(nstr string, smap any) bool {
	if (!(alGet(smap, alSym(alCat("__dtype:", nstr))) == nil)) {
		return xaeRaise(alCat("Struct error: type ", nstr, " conflicts with existing data type"))
	} else if (!(alGet(smap, alSym(alCat("__stype:", nstr))) == nil)) {
		return xaeRaise(alCat("Struct error: duplicate struct type ", nstr))
	} else {
		return true
	}
}

// Evaluates (struct/defstruct ...), registering metadata and binding constructor, predicate, accessors, and updaters.
func xaeEvalDefstruct(args any, genv any) any {
	if (!pairp(args)) {
		return xaeRaise("defstruct requires struct name")
	} else if alTruthy(xaeT21aCarrierArgsP(args)) {
		return xaeT21aEvalNewtype(args, genv)
	} else {
		hinfo := xaeParseTypeHdr(alHead(args), "Struct error")
		nstr := alAt(hinfo, 0)
		_dchk := xaeChkStructRedecl(nstr, xaeGenvStructs(genv))
		_pchk := func() any { if alTruthy(xaeProperListP(args)) { return true }; return xaeRaise("Struct error: malformed struct form") }()
		ntparams := alAt(hinfo, 1)
		tparams := alAt(hinfo, 2)
		tpset := xaeTparamSet(tparams, map[any]any{})
		sname := alSym(nstr)
		smap := xaeGenvStructs(genv)
		smap0 := xaeSmapAddAllTparams(
			alPut(alPut(smap, alSym(alCat("__typ_decl:", nstr)), ntparams), alSym(alCat("__typ_params:", nstr)), tparams),
			tparams,
		)
		r2 := alTail(args)
		rawFields := xaeDefstructRawFields(r2, tpset, smap0)
		_fchk := xaeValidateFields(rawFields, "Struct error", nstr, map[any]any{})
		fields := xaeStripParamTypes(rawFields, "defstruct", smap0, tpset)
		nf := xaeProperListLenLoop(fields, 0)
		pts := xaeFieldPts(rawFields, tpset, smap0)
		freqs := xaeT12FieldReqs(rawFields, fields, smap0, tpset)
		fupds := xaeT12FieldUpdReqs(rawFields, smap0, tpset)
		rawi64 := alAnd(
			(ntparams == 0),
			func() any {
				return alAnd(
					(nf >= 1),
					func() any {
						return alAnd((nf <= 6), func() any { return xaeAllI64PtsP(pts) })
					},
				)
			},
		)
		rawf64 := alAnd(
			(ntparams == 0),
			func() any {
				return alAnd(
					(nf >= 1),
					func() any {
						return alAnd((nf <= 6), func() any { return xaeAllF64PtsP(pts) })
					},
				)
			},
		)
		cpts := func() any { if alTruthy(rawi64) { return xaeRawI64Pts(pts) }; return pts }()
		tag := alSym(alCat("__struct_", nstr))
		rawKind := func() any {
			if alTruthy(rawi64) {
				return alSym("raw-i64")
			} else if alTruthy(rawf64) {
				return alSym("raw-f64")
			} else {
				return nil
			}
		}()
		mp := xaeSplitModPrefix(nstr)
		mksym := alSym(alCat(alHead(mp), "make-", alTail(mp)))
		predsym := alSym(alCat(nstr, "-p"))
		_rm := xaeChkReservedName(mksym)
		_rp := xaeChkReservedName(predsym)
		smap1a := alPut(alPut(alPut(smap0, sname, alCons(tag, nf)), alSym(alCat("__raw_tag:", alStr(tag))), rawKind), alSym(alCat("__stype:", nstr)), true)
		smap1 := func() any {
			if (ntparams == 0) {
				return smap1a
			} else {
				return xaeEvarRegister(
					alPut(smap1a, alSym(alCat("__gslots:", nstr)), []any{alSym("struct"), xaeGslotDescs(rawFields, tparams, nil)}),
					nstr,
					tparams,
					xaeFieldTypes(rawFields, nil),
				)
			}
		}()
		g1 := func() any {
			g0 := xaeGenvWithStructs(genv, smap1)
			if (rawKind == nil) {
				return g0
			} else {
				return alPut(g0, 17, nil)
			}
		}()
		g2 := xaeEnvDefineGlobal(
			mksym,
			func() any {
				if (rawKind == nil) {
					return xaeMakeCloT(
						fields,
						[]any{alCons(alSym("__xae_b_vec"), alCons([]any{alSym("quote"), tag}, fields))},
						xaeT12Tscope(tpset),
						g1,
						alStr(mksym),
						freqs,
						nil,
						nil,
						xaeOptPts(cpts),
						nil,
					)
				} else {
					return xaeMakeRawCtor(fields, tag, rawKind, xaeOptPts(cpts), g1, alStr(mksym), freqs)
				}
			}(),
			g1,
		)
		g3 := xaeEnvDefineGlobal(
			predsym,
			xaeMakeClo(
				[]any{alSym("v")},
				[]any{
					func() any {
						if alEq(rawKind, alSym("raw-f64")) {
							return []any{alSym("__xae_b_raw-f64-struct-p"), alSym("v"), nf, []any{alSym("quote"), tag}}
						} else if alEq(rawKind, alSym("raw-i64")) {
							return []any{alSym("__xae_b_raw-i64-struct-p"), alSym("v"), nf, []any{alSym("quote"), tag}}
						} else {
							return []any{
								alSym("and"),
								[]any{alSym("__xae_b_plain-vec-p"), alSym("v")},
								[]any{
									alSym("and"),
									[]any{alSym("__xae_b_fx="), []any{alSym("__xae_b_vec-len"), alSym("v")}, alWrap((nf + 1))},
									[]any{
										alSym("__xae_b_eq"),
										[]any{alSym("__xae_b_vec-ref"), alSym("v"), 0},
										[]any{alSym("quote"), tag},
									},
								},
							}
						}
					}(),
				},
				nil,
				g2,
				alStr(predsym),
			),
			g2,
		)
		g4 := xaeDefstructFieldsLoop(nstr, fields, 1, g3, pts, cpts, rawi64, fupds, xaeT12Tscope(tpset))
		return alValues(sname, g4)
	}
}

// Index of a string in a list of strings, or -1.
func xaeStrIndex(s string, xs any, i int64) int64 {
	if (!pairp(xs)) {
		return -1
	} else if alEqual(alHead(xs), s) {
		return i
	} else {
		return xaeStrIndex(s, alTail(xs), alWrap((i + 1)))
	}
}

// Slot descriptor of one generic struct/variant field for parameterized-impl element checks: the header index k of a
// bare type parameter; (list . d) / (vec . d) / (pvec . d) / (map . d) for an element (map: value) of descriptor d;
// (opt . d) for `(? T)`; (pair d1 . d2); (tup d ...); or -1 for a field no constraint reaches. A `(fn ...)` field
// holds no inspectable element, so it is deliberately -1 (as are unions and nested user types).
func xaeGslotDesc(texpr any, tparams any) any {
	if (symbolp(texpr) && (!(texpr == nil))) {
		return xaeStrIndex(stringDowncase(alStr(texpr)), tparams, 0)
	} else if (pairp(texpr) &&
		alTruthy(xaeProperListP(texpr)) &&
		symbolp(alHead(texpr)) &&
		(!(alHead(texpr) == nil))) {
		h := xaeUnbangTypeStr(alHead(texpr))
		as := alTail(texpr)
		if ((alEqual(h, "list") || alEqual(h, "vec") || alEqual(h, "pvec")) && pairp(as)) {
			return xaeGslotWrap(alSym(h), xaeGslotDesc(alHead(as), tparams))
		} else if (alEqual(h, "map") && pairp(as) && pairp(alTail(as))) {
			return xaeGslotWrap(alSym("map"), xaeGslotDesc(alHead(alTail(as)), tparams))
		} else if (alEqual(h, "?") && pairp(as)) {
			return xaeGslotWrap(alSym("opt"), xaeGslotDesc(alHead(as), tparams))
		} else if (alEqual(h, "pair") && pairp(as) && pairp(alTail(as))) {
			d1 := xaeGslotDesc(alHead(as), tparams)
			d2 := xaeGslotDesc(alHead(alTail(as)), tparams)
			if (alEqual(d1, -1) && alEqual(d2, -1)) {
				return -1
			} else {
				return alCons(alSym("pair"), alCons(d1, d2))
			}
		} else if alEqual(h, "tuple") {
			ds := xaeGslotDescsOf(as, tparams, nil)
			if alTruthy(xaeListAllP(
				func(d any) any {
					return alEqual(d, -1)
				},
				ds,
			)) {
				return -1
			} else {
				return alCons(alSym("tup"), ds)
			}
		} else {
			return -1
		}
	} else {
		return -1
	}
}

// Wraps an element descriptor in a container descriptor, or -1 when the element is unconstrained.
func xaeGslotWrap(kind AlSym, d any) any {
	if alEqual(d, -1) {
		return -1
	} else {
		return alCons(kind, d)
	}
}

// Descriptors of a list of type expressions.
func xaeGslotDescsOf(ts any, tparams any, acc any) any {
	if (!pairp(ts)) {
		return reverse(acc)
	} else {
		return xaeGslotDescsOf(alTail(ts), tparams, alCons(xaeGslotDesc(alHead(ts), tparams), acc))
	}
}

// Slot descriptors of every declared field in order (an untyped field gets -1).
func xaeGslotDescs(fields any, tparams any, acc any) any {
	if (!pairp(fields)) {
		return reverse(acc)
	} else {
		return xaeGslotDescs(
			alTail(fields),
			tparams,
			alCons(func() any { if (pairp(alHead(fields)) && pairp(alTail(alHead(fields)))) { return xaeGslotDesc(alHead(alTail(alHead(fields))), tparams) }; return -1 }(), acc),
		)
	}
}

// Per-variant slot descriptors of a generic data declaration, in variant (tag) order.
func xaeGslotVariants(vs any, tparams any, acc any) any {
	if (!pairp(vs)) {
		return reverse(acc)
	} else {
		return xaeGslotVariants(
			alTail(vs),
			tparams,
			alCons(func() any { if pairp(alHead(vs)) { return xaeGslotDescs(alTail(alHead(vs)), tparams, nil) }; return nil }(), acc),
		)
	}
}

// Computes the polynomial rolling hash over an ADT type name matching the compiler's variant tag base.
func xaeDataHashLoop(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaeDataHashLoop(s, alWrap((i + 1)), n, alMod(((acc * 31) + alAt(s, i)), 100000))
	}
}

// Allocates an ADT base tag exactly like the compiler's xa-data-alloc-base-loop: the slot 1000 + 64 * hash, linearly
// probing to the next slot when an earlier data type owns it, so colliding names evaluate with the compiled tags.
func xaeDataAllocBaseLoop(h any, cnt any, smap any) any {
	if (cnt >= 100000) {
		return xaeRaise("Data error: exhausted ADT tag space")
	} else {
		base := (1000 + (h * 64))
		if (alGet(smap, alSym(alCat("__data_base:", alStr(base)))) == nil) {
			return base
		} else {
			return xaeDataAllocBaseLoop(alMod((h + 1), 100000), alWrap((cnt + 1)), smap)
		}
	}
}

// Derives an ADT's deterministic integer base tag (1000 + hash*64, reserving a 64-tag slot per type) in declaration
// order against the data types already evaluated in `smap`.
func xaeDataBaseTag(tlow any, smap any) any {
	return xaeDataAllocBaseLoop(xaeDataHashLoop(tlow, 0, alLen(tlow), 7), 0, smap)
}

// Defines variant-checked field accessor closures (V-f) for one ADT variant in global scope.
func xaeDataFieldsLoop(vlow any, fields any, idx any, nf any, vtag any, genv any, pts any, tpt any) any {
	if (fields == nil) {
		return genv
	} else {
		fstr := stringDowncase(alStr(alHead(fields)))
		accsym := alSym(alCat(vlow, "-", fstr))
		_ra := xaeChkReservedName(accsym)
		chk := []any{
			alSym("and"),
			[]any{alSym("__xae_b_vecp"), alSym("v")},
			[]any{
				alSym("and"),
				[]any{alSym("__xae_b_fx="), []any{alSym("__xae_b_vec-len"), alSym("v")}, alWrap((nf + 1))},
				[]any{alSym("__xae_b_eq"), []any{alSym("__xae_b_vec-ref"), alSym("v"), 0}, vtag},
			},
		}
		body := []any{
			alSym("if"),
			chk,
			[]any{alSym("__xae_b_vec-ref"), alSym("v"), idx},
			[]any{alSym("__xa_b_error"), alCat("ADT accessor tag mismatch: ", vlow, "-", fstr)},
		}
		g1 := xaeEnvDefineGlobal(
			accsym,
			xaeMakeCloT(
				[]any{alSym("v")},
				[]any{body},
				nil,
				genv,
				alStr(accsym),
				nil,
				nil,
				nil,
				[]any{tpt},
				alHead(pts),
			),
			genv,
		)
		return xaeDataFieldsLoop(vlow, alTail(fields), alWrap((idx + 1)), nf, vtag, g1, alTail(pts), tpt)
	}
}

// Mirrors the compiler's per-variant `data` checks in declaration order (malformed variant list, 64-variant cap, variant
// spec shape, reserved nil/t/_ names, field specs) with identical messages, before duplicate-variant checks.
func xaeDataPrecheckLoop(tstr string, variants any, k int64) bool {
	if (variants == nil) {
		return true
	} else if (!pairp(variants)) {
		return xaeRaise(alCat("Data error: malformed data declaration in ", tstr))
	} else if (k >= 64) {
		return xaeRaise(alCat("Data error: too many variants (max 64) in ", tstr))
	} else {
		v := alHead(variants)
		if (!(symbolp(v) || (pairp(v) && alTruthy(xaeProperListP(v)) && symbolp(alHead(v))))) {
			return xaeRaise(alCat("Data error: invalid variant spec in ", tstr))
		} else {
			vlow := stringDowncase(alStr(func() any { if symbolp(v) { return v }; return alHead(v) }()))
			if (alEqual(vlow, "nil") ||
				alEqual(vlow, "t") ||
				alEqual(vlow, "_") ||
				alEqual(vlow, "record") ||
				alEqual(vlow, ":")) {
				return xaeRaise(alCat("Data error: reserved variant name ", vlow))
			} else {
				xaeValidateFields(
					func() any { if pairp(v) { return alTail(v) }; return nil }(),
					"Data error",
					alCat(tstr, "/", vlow),
					map[any]any{},
				)
				return xaeDataPrecheckLoop(tstr, alTail(variants), alWrap((k + 1)))
			}
		}
	}
}

// Validates ADT variant declarations up front (max 64 variants, unique names, valid field types) before mutating genv.
func xaeDataValidateLoop(tstr any, variants any, k any, smap any, seen any, acc any, tpset any) any {
	if (variants == nil) {
		return reverse(acc)
	} else if (!pairp(variants)) {
		return xaeRaise("data: malformed variant list")
	} else if (k >= 64) {
		return xaeRaise(alCat("Data error: too many variants (max 64) in ", tstr))
	} else {
		v := alHead(variants)
		if (!(symbolp(v) || (pairp(v) && symbolp(alHead(v))))) {
			return xaeRaise(alCat("data: malformed variant ", xaeFormatSexp(v)))
		} else {
			vsymRaw := func() any { if symbolp(v) { return v }; return alHead(v) }()
			vlow := stringDowncase(alStr(vsymRaw))
			vsym := alSym(vlow)
			if (alHas(seen, vlow) || (!(alGet(smap, alSym(alCat("__dvar:", vlow))) == nil))) {
				return xaeRaise(alCat("Data error: duplicate variant name ", vlow))
			} else {
				rawFields := func() any { if pairp(v) { return alTail(v) }; return nil }()
				fields := xaeStripParamTypes(rawFields, "data", smap, tpset)
				return xaeDataValidateLoop(
					tstr,
					alTail(variants),
					alWrap((k + 1)),
					smap,
					alPut(seen, vlow, true),
					alCons([]any{
						vsym,
						fields,
						xaeFieldPts(rawFields, tpset, smap),
						xaeT12FieldReqs(rawFields, fields, smap, tpset),
					}, acc),
					tpset,
				)
			}
		}
	}
}

// Registers each validated ADT variant tag and defines its constructor, variant predicate, and field accessors; `tsc`
// is the generic ADT's type scope its constructors check field invariants under (`xae-t12-tscope`).
func xaeDataCommitLoop(vspecs any, baseTag any, k any, genv any, aritiesRev any, tpt any, tsc any) (any, any) {
	if (vspecs == nil) {
		return reverse(aritiesRev), genv
	} else {
		spec := alHead(vspecs)
		vsymRaw := alAt(spec, 0)
		vlow := stringDowncase(alStr(vsymRaw))
		vsym := alSym(vlow)
		fields := alAt(spec, 1)
		fpts := alAt(spec, 2)
		nf := xaeProperListLenLoop(fields, 0)
		vtag := (baseTag + k)
		vpredsym := alSym(alCat(vlow, "-p"))
		_rv := xaeChkReservedName(vsym)
		_rp := xaeChkReservedName(vpredsym)
		g1 := xaeGenvWithStructs(
			genv,
			alPut(alPut(xaeGenvStructs(genv), alSym(alCat("__dvar:", vlow)), alCons(vtag, nf)), alSym(alCat("__dvar_dt:", vlow)), alHead(tpt)),
		)
		ctorBody := func() any { if (nf == 0) { return []any{vtag} }; return alCons(alSym("__xae_b_vec"), alCons(vtag, fields)) }()
		g2 := xaeEnvDefineGlobal(
			vsym,
			xaeMakeCloT(
				fields,
				[]any{ctorBody},
				tsc,
				g1,
				vlow,
				alAt(spec, 3),
				nil,
				nil,
				xaeOptPts(fpts),
				nil,
			),
			g1,
		)
		g3 := xaeEnvDefineGlobal(
			vpredsym,
			xaeMakeClo(
				[]any{alSym("v")},
				[]any{
					[]any{
						alSym("and"),
						[]any{alSym("__xae_b_vecp"), alSym("v")},
						[]any{
							alSym("and"),
							[]any{alSym("__xae_b_fx="), []any{alSym("__xae_b_vec-len"), alSym("v")}, alWrap((nf + 1))},
							[]any{alSym("__xae_b_eq"), []any{alSym("__xae_b_vec-ref"), alSym("v"), 0}, vtag},
						},
					},
				},
				nil,
				g2,
				alStr(vpredsym),
			),
			g2,
		)
		g4 := xaeDataFieldsLoop(vlow, fields, 1, nf, vtag, g3, fpts, tpt)
		return xaeDataCommitLoop(
			alTail(vspecs),
			baseTag,
			alWrap((k + 1)),
			g4,
			alCons(nf, aritiesRev),
			tpt,
			tsc,
		)
	}
}

// Evaluates (data ...), rejecting a duplicate type, allocating its tag base as the compiler does, and defining the type
// predicate plus all variants.
func xaeEvalData(args any, genv any) (any, any) {
	if (!pairp(args)) {
		return xaeRaise("data requires type name")
	} else {
		hinfo := xaeParseTypeHdr(alHead(args), "Data error")
		tlow := alAt(hinfo, 0)
		ntparams := alAt(hinfo, 1)
		tname := alSym(tlow)
		smap := xaeGenvStructs(genv)
		baseTag := xaeDataBaseTag(tlow, smap)
		bkey := alSym(alCat("__data_base:", alStr(baseTag)))
		bhit := alGet(smap, alSym(alCat("__dtype:", tlow)))
		if (!(bhit == nil)) {
			return xaeRaise(alCat("Data error: duplicate data type ", tlow))
		} else {
			_sclash := func() any { if (alGet(smap, alSym(alCat("__stype:", tlow))) == nil) { return true }; return xaeRaise(alCat("Data error: type ", tlow, " conflicts with existing struct type")) }()
			tpredsym := alSym(alCat(tlow, "-p"))
			_rtp := xaeChkReservedName(tpredsym)
			smap0 := xaeSmapAddAllTparams(
				alPut(alPut(smap, alSym(alCat("__typ_decl:", tlow)), ntparams), alSym(alCat("__typ_params:", tlow)), alAt(hinfo, 2)),
				alAt(hinfo, 2),
			)
			tpset := xaeTparamSet(alAt(hinfo, 2), map[any]any{})
			_vchk := xaeDataPrecheckLoop(tlow, alTail(args), 0)
			pvars := xaePromoteDataVariants(alTail(args), smap0, tpset, nil)
			vspecs := xaeDataValidateLoop(tlow, pvars, 0, smap0, map[any]any{}, nil, tpset)
			smapd := alPut(alPut(smap0, bkey, tlow), alSym(alCat("__dtype:", tlow)), alCons(baseTag, xaeProperListLenLoop(vspecs, 0)))
			g1 := xaeGenvWithStructs(
				genv,
				func() any {
					if (ntparams == 0) {
						return smapd
					} else {
						return xaeEvarRegister(
							alPut(smapd, alSym(alCat("__gslots:", tlow)), []any{alSym("data"), xaeGslotVariants(pvars, alAt(hinfo, 2), nil)}),
							tlow,
							alAt(hinfo, 2),
							xaeVariantFieldTypes(pvars, nil),
						)
					}
				}(),
			)
			arities, g2 := xaeDataCommitLoop(
	vspecs,
	baseTag,
	0,
	g1,
	nil,
	xaeStructPt(tlow),
	xaeT12Tscope(xaeTparamSet(alAt(hinfo, 2), map[any]any{})),
)
			nv := xaeProperListLenLoop(arities, 0)
			g3 := func() any {
				if (nv == 0) {
					return xaeEnvDefineGlobal(
						tpredsym,
						xaeMakeClo([]any{alSym("v")}, []any{nil}, nil, g2, alStr(tpredsym)),
						g2,
					)
				} else {
					return xaeEnvDefineGlobal(
						tpredsym,
						xaeMakeClo(
							[]any{alSym("v")},
							[]any{
								[]any{
									alSym("and"),
									[]any{alSym("__xae_b_vecp"), alSym("v")},
									[]any{
										alSym("and"),
										[]any{alSym("__xae_b_fx>="), []any{alSym("__xae_b_vec-len"), alSym("v")}, 1},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("tg"), []any{alSym("__xae_b_vec-ref"), alSym("v"), 0}}},
											[]any{
												alSym("and"),
												[]any{alSym("__xae_b_numberp"), alSym("tg")},
												[]any{
													alSym("and"),
													[]any{alSym("__xae_b_>="), alSym("tg"), baseTag},
													[]any{alSym("__xae_b_<"), alSym("tg"), alWrap((baseTag + nv))},
												},
											},
										},
									},
								},
							},
							nil,
							g2,
							alStr(tpredsym),
						),
						g2,
					)
				}
			}()
			return tname, g3
		}
	}
}

// Evaluates a (type Alias Target) or (type (Alias T ...) Target) declaration as a no-op returning nil after validation.
func xaeEvalType(args any, genv any) any {
	if (!(xaeProperListLenLoop(args, 0) == 2)) {
		return xaeRaise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))")
	} else {
		hinfo := xaeParseTypeAliasHdr(alHead(args))
		aname := alAt(hinfo, 0)
		ntparams := alAt(hinfo, 1)
		tparams := alAt(hinfo, 2)
		rhs := alHead(alTail(args))
		smap := xaeGenvStructs(genv)
		prev := xaeLookupAlias(aname, smap)
		decl := xaeLookupTdeclArity(aname, smap)
		if ((!(prev == nil)) && alEqual(alAt(prev, 0), tparams) && alEqual(alAt(prev, 1), rhs)) {
			return alValues(nil, genv)
		} else if (!(prev == nil)) {
			return xaeRaise(alCat("Type error: duplicate type alias ", aname))
		} else if (!(decl == nil)) {
			return xaeRaise(alCat("Type error: duplicate type definition ", aname))
		} else {
			smap1 := alPut(alPut(alPut(alPut(smap, alSym("__xae_has_alias"), true), alSym(alCat("__typ_decl:", aname)), ntparams), alSym(alCat("__typ_params:", aname)), tparams), alSym(alCat("__typ_alias:", aname)), []any{tparams, rhs})
			_cyc := xaeAliasCheckDfs(aname, map[any]any{}, map[any]any{}, smap1)
			_val := xaeValidateAndExpandRetType(
				rhs,
				smap1,
				xaeTparamSet(tparams, map[any]any{}),
				xaeTparamSet(tparams, map[any]any{}),
			)
			return alValues(nil, xaeGenvWithStructs(genv, smap1))
		}
	}
}

// Substitutes type variables in `submap` and reduces concrete associated-type projections `(Assoc T ...)`.
func xaeT15SubstAndProj(texpr any, submap any, ctx any, depth int64) any {
	if (depth > 16) {
		return texpr
	} else if (symbolp(texpr) && (!(texpr == nil))) {
		low := stringDowncase(alStr(texpr))
		if alHas(submap, low) {
			return alGet(submap, low)
		} else {
			return texpr
		}
	} else if (pairp(texpr) &&
		alTruthy(xaeProperListP(texpr)) &&
		symbolp(alHead(texpr)) &&
		(!(alHead(texpr) == nil))) {
		h := stringDowncase(alStr(alHead(texpr)))
		if alEqual(h, "quote") {
			return texpr
		} else if alTruthy(xaeT15RecordHeadP(h)) {
			return alCons(alHead(texpr), xaeT15SubstProjRecArgs(alTail(texpr), submap, ctx, depth, nil))
		} else if (!(xaeT15LookupAssoc(h, alAt(ctx, 0)) == nil)) {
			sargs := xaeT15SubstProjList(alTail(texpr), submap, ctx, depth, nil)
			res := xaeT15EvalAssocProj(h, sargs, ctx)
			if (res == nil) {
				return alCons(alHead(texpr), sargs)
			} else {
				return xaeT15SubstAndProj(res, map[any]any{}, ctx, alWrap((depth + 1)))
			}
		} else {
			return alCons(alHead(texpr), xaeT15SubstProjList(alTail(texpr), submap, ctx, depth, nil))
		}
	} else if pairp(texpr) {
		return alCons(xaeT15SubstAndProj(alHead(texpr), submap, ctx, depth), xaeT15SubstAndProj(alTail(texpr), submap, ctx, depth))
	} else {
		return texpr
	}
}

// Applies `xae-t15-subst-and-proj` element-wise over a list of type expressions.
func xaeT15SubstProjList(xs any, submap any, ctx any, depth int64, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xaeT15SubstProjList(
			alTail(xs),
			submap,
			ctx,
			depth,
			alCons(xaeT15SubstAndProj(alHead(xs), submap, ctx, depth), acc),
		)
	}
}

// Applies `xae-t15-subst-and-proj` to field types of `(record ...)` / `(!record ...)` while keeping keys and `&open`.
// local
func xaeT15SubstProjRecArgs(args any, submap any, ctx any, depth int64, acc any) any {
	if (!pairp(args)) {
		return reverse(acc)
	} else {
		a := alHead(args)
		if (pairp(a) &&
			alTruthy(xaeProperListP(a)) &&
			symbolp(alHead(a)) &&
			(!(alHead(a) == nil)) &&
			alTruthy(xaeT15KwSymP(stringDowncase(alStr(alHead(a)))))) {
			n := xaeProperListLenLoop(a, 0)
			if (n == 2) {
				return xaeT15SubstProjRecArgs(
					alTail(args),
					submap,
					ctx,
					depth,
					alCons([]any{alHead(a), xaeT15SubstAndProj(alHead(alTail(a)), submap, ctx, depth)}, acc),
				)
			} else if ((n == 3) &&
				symbolp(alHead(alTail(a))) &&
				alEqual(stringDowncase(alStr(alHead(alTail(a)))), ":opt")) {
				return xaeT15SubstProjRecArgs(
					alTail(args),
					submap,
					ctx,
					depth,
					alCons([]any{alHead(a), alHead(alTail(a)), xaeT15SubstAndProj(nth(2, a), submap, ctx, depth)}, acc),
				)
			} else {
				return xaeT15SubstProjRecArgs(alTail(args), submap, ctx, depth, alCons(a, acc))
			}
		} else {
			return xaeT15SubstProjRecArgs(alTail(args), submap, ctx, depth, alCons(a, acc))
		}
	}
}

// Raw surface type of a quoted datum, matching the native monomorphizer (`xa-tr-quote-ty`).
// local
func xaeT15QuoteRawTy(args any) any {
	if (!pairp(args)) {
		return nil
	} else {
		q := alHead(args)
		if (q == nil) {
			return nil
		} else if alEq(q, true) {
			return alSym("bool")
		} else if stringp(q) {
			return alSym("str")
		} else if f64p(q) {
			return alSym("f64")
		} else if numberp(q) {
			if alTruthy(xaeFix61p(q)) {
				return alSym("i64")
			} else {
				return nil
			}
		} else if symbolp(q) {
			return alSym("sym")
		} else {
			return nil
		}
	}
}

// The shared non-nil raw type of every element in `args`, or nil when empty, any element is untyped, or two disagree.
// local
func xaeT15UniformRawTy(args any, env any, ctx any, first any) any {
	if (!pairp(args)) {
		return first
	} else {
		ty := xaeT15InferRawTy(alHead(args), env, ctx)
		if (ty == nil) {
			return nil
		} else if (first == nil) {
			return xaeT15UniformRawTy(alTail(args), env, ctx, ty)
		} else if alEqual(xaeT15TyNormStr(ty), xaeT15TyNormStr(first)) {
			return xaeT15UniformRawTy(alTail(args), env, ctx, first)
		} else {
			return nil
		}
	}
}

// True when every argument in a non-empty list infers the scalar raw type `want`.
// local
func xaeT15AllRawTyP(args any, env any, ctx any, want string) bool {
	if (!pairp(args)) {
		return true
	} else {
		ty := xaeT15InferRawTy(alHead(args), env, ctx)
		if ((!(ty == nil)) && alEqual(xaeT15TyNormStr(ty), want)) {
			return xaeT15AllRawTyP(alTail(args), env, ctx, want)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Extends raw-type `env` across `let`/`let*`/`par-let` bindings for expression type inference.
// local
func xaeT15InferLetEnv(bnds any, outer any, cur any, isStar bool, ctx any) any {
	if (!pairp(bnds)) {
		return cur
	} else {
		b := alHead(bnds)
		rhsEnv := func() any { if alTruthy(isStar) { return cur }; return outer }()
		if (!(pairp(b) && pairp(alTail(b)))) {
			return xaeT15InferLetEnv(alTail(bnds), outer, cur, isStar, ctx)
		} else {
			lhs := alHead(b)
			rhs := alHead(alTail(b))
			if (pairp(lhs) && symbolp(alHead(lhs)) && pairp(alTail(lhs))) {
				return xaeT15InferLetEnv(
					alTail(bnds),
					outer,
					alPut(cur, stringDowncase(alStr(alHead(lhs))), alHead(alTail(lhs))),
					isStar,
					ctx,
				)
			} else {
				vn := func() any { if (symbolp(lhs) && (!(lhs == nil))) { return stringDowncase(alStr(lhs)) }; return "" }()
				return xaeT15InferLetEnv(
					alTail(bnds),
					outer,
					func() any { if alEqual(vn, "") { return cur }; return alPut(cur, vn, xaeT15InferRawTy(rhs, rhsEnv, ctx)) }(),
					isStar,
					ctx,
				)
			}
		}
	}
}

// Infers the raw surface type of the last expression in a non-empty sequence.
// local
func xaeT15InferSeqRawTy(es any, env any, ctx any) any {
	if (!pairp(es)) {
		return nil
	} else if (alTail(es) == nil) {
		return xaeT15InferRawTy(alHead(es), env, ctx)
	} else {
		return xaeT15InferSeqRawTy(alTail(es), env, ctx)
	}
}

// Extracts raw field types from an ADT variant's `(field Type)` specs for pattern type binding.
// local
func xaeT15DataVftys(fs any, acc any) any {
	if (!pairp(fs)) {
		return reverse(acc)
	} else {
		fld := alHead(fs)
		return xaeT15DataVftys(
			alTail(fs),
			alCons(func() any { if (pairp(fld) && pairp(alTail(fld))) { return alHead(alTail(fld)) }; return nil }(), acc),
		)
	}
}

// Registers ADT variant constructors and field types from plain or generic `(data ...)` forms into `smap`.
func xaeT15RegDataForm(f any, smap any) any {
	if (!pairp(alTail(f))) {
		return smap
	} else {
		hdr := alHead(alTail(f))
		if (symbolp(hdr) && (!(hdr == nil))) {
			return xaeT15RegDataVs(alTail(alTail(f)), stringDowncase(alStr(hdr)), nil, smap)
		} else if (pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) {
			hi := xaeParseTypeHdr(hdr, "Data error")
			return xaeT15RegDataVs(alTail(alTail(f)), alAt(hi, 0), alAt(hi, 2), smap)
		} else {
			return smap
		}
	}
}

// Registers each variant of an ADT (plain or generic with type params `tps`) into `smap`.
// local
func xaeT15RegDataVs(vs any, dn string, tps any, smap any) any {
	if (!pairp(vs)) {
		return smap
	} else {
		v := alHead(vs)
		vsym := func() any {
			if (pairp(v) && symbolp(alHead(v)) && (!(alHead(v) == nil))) {
				return alHead(v)
			} else if (symbolp(v) && (!(v == nil))) {
				return v
			} else {
				return nil
			}
		}()
		sm2 := func() any {
			if (vsym == nil) {
				return smap
			} else {
				vn := stringDowncase(alStr(vsym))
				ftys := func() any {
					if pairp(v) {
						return xaeT15DataVftys(
							xaeRewriteFieldsTypePromote(alTail(v), smap, xaeTparamSet(tps, map[any]any{}), nil),
							nil,
						)
					} else {
						return nil
					}
				}()
				if (tps == nil) {
					return alPut(alPut(smap, alSym(alCat("__t15_ctor:", vn)), alSym(dn)), alSym(alCat("__t15_vftys:", vn)), ftys)
				} else {
					return alPut(smap, alSym(alCat("__t15_gvftys:", vn)), []any{dn, tps, ftys})
				}
			}
		}()
		return xaeT15RegDataVs(alTail(vs), dn, tps, sm2)
	}
}

// Unwraps an option surface type `(? T)` (expanding non-generic aliases up to 8 hops) to `T`, else nil.
func xaeT15UnwrapOptTy(ty any, smap any, d int64) any {
	if ((ty == nil) || (d > 8)) {
		return nil
	} else if (symbolp(ty) && (!(ty == nil))) {
		a := xaeLookupAlias(stringDowncase(alStr(ty)), smap)
		if (vecp(a) && (!(pairp(alAt(a, 0))))) {
			return xaeT15UnwrapOptTy(alAt(a, 1), smap, alWrap((d + 1)))
		} else {
			return nil
		}
	} else if (pairp(ty) &&
		alTruthy(xaeProperListP(ty)) &&
		symbolp(alHead(ty)) &&
		alEqual(stringDowncase(alStr(alHead(ty))), "?") &&
		pairp(alTail(ty)) &&
		(alTail(alTail(ty)) == nil)) {
		return alHead(alTail(ty))
	} else {
		return nil
	}
}

// Sequentially binds `if-some`/`when-some` variables in `env` to their declared type or unwrapped `(? T)` element type.
func xaeT15BindSomeEnv(spec any, env any, ctx any) any {
	if (!pairp(spec)) {
		return env
	} else {
		single := ((symbolp(alHead(spec)) && (!(alHead(spec) == nil))) ||
			(pairp(alHead(spec)) &&
				symbolp(alHead(alHead(spec))) &&
				pairp(alTail(alHead(spec))) &&
				(alTail(alTail(alHead(spec))) == nil) &&
				pairp(alTail(spec)) &&
				(alTail(alTail(spec)) == nil)))
		bs := func() any { if alTruthy(single) { return []any{spec} }; return spec }()
		return xaeT15BindSomeLoop(bs, env, ctx)
	}
}

// Binds each `(lhs rhs)` entry of an `if-some`/`when-some` binding list into `env`.
// local
func xaeT15BindSomeLoop(bs any, env any, ctx any) any {
	if (!pairp(bs)) {
		return env
	} else {
		b := alHead(bs)
		if (!(pairp(b) && pairp(alTail(b)))) {
			return xaeT15BindSomeLoop(alTail(bs), env, ctx)
		} else {
			lhs := alHead(b)
			rhs := alHead(alTail(b))
			if (pairp(lhs) && symbolp(alHead(lhs)) && (!(alHead(lhs) == nil)) && pairp(alTail(lhs))) {
				return xaeT15BindSomeLoop(
					alTail(bs),
					alPut(env, stringDowncase(alStr(alHead(lhs))), alHead(alTail(lhs))),
					ctx,
				)
			} else if (symbolp(lhs) && (!(lhs == nil))) {
				rty := xaeT15InferRawTy(rhs, env, ctx)
				uty := xaeT15UnwrapOptTy(rty, alAt(ctx, 0), 0)
				return xaeT15BindSomeLoop(alTail(bs), alPut(env, stringDowncase(alStr(lhs)), uty), ctx)
			} else {
				return xaeT15BindSomeLoop(alTail(bs), env, ctx)
			}
		}
	}
}

// Instantiates the field types of ADT constructor `hn` against scrutinee type `scr-ty`, or nil when unknown.
// local
func xaeT15MatchVariantFtys(hn string, scrTy any, smap any) any {
	plain := alGet(smap, alSym(alCat("__t15_vftys:", hn)))
	if (!(plain == nil)) {
		return plain
	} else {
		gv := alGet(smap, alSym(alCat("__t15_gvftys:", hn)))
		if ((gv == nil) || (!(pairp(scrTy) && alTruthy(xaeProperListP(scrTy)) && symbolp(alHead(scrTy))))) {
			return nil
		} else {
			tps := alAt(gv, 1)
			if (alEqual(stringDowncase(alStr(alHead(scrTy))), alAt(gv, 0)) &&
				(xaeProperListLenLoop(tps, 0) == xaeProperListLenLoop(alTail(scrTy), 0))) {
				return xaeT15SubstList(alAt(gv, 2), xaeT21nZip(tps, alTail(scrTy), map[any]any{}), nil)
			} else {
				return nil
			}
		}
	}
}

// Maps `xae-t15-subst-many` over a list of raw field type expressions.
// local
func xaeT15SubstList(ts any, bm any, acc any) any {
	if (!pairp(ts)) {
		return reverse(acc)
	} else {
		return xaeT15SubstList(
			alTail(ts),
			bm,
			alCons(func() any { if (alHead(ts) == nil) { return nil }; return xaeT15SubstMany(alHead(ts), bm) }(), acc),
		)
	}
}

// Zips sub-patterns `pats` with field types `ftys`, extending `env` with typed pattern bindings.
// local
func xaeT15BindPatZip(pats any, ftys any, env any, smap any) any {
	if ((!pairp(pats)) || (!pairp(ftys))) {
		return env
	} else {
		return xaeT15BindPatZip(
			alTail(pats),
			alTail(ftys),
			xaeT15BindPatTy(alHead(pats), alHead(ftys), env, smap),
			smap,
		)
	}
}

// Binds every sub-pattern in `pats` against one uniform element type `ety`.
// local
func xaeT15BindPatAll(pats any, ety any, env any, smap any) any {
	if (!pairp(pats)) {
		return env
	} else {
		return xaeT15BindPatAll(alTail(pats), ety, xaeT15BindPatTy(alHead(pats), ety, env, smap), smap)
	}
}

// Binds pattern variables in `pat` against raw scrutinee type `scr-ty` after shadowing outer names.
func xaeT15BindPatEnv(pat any, scrTy any, env any, ctx any) any {
	env0 := xaeT15ShadowPatVars(pat, env)
	return xaeT15BindPatTy(pat, scrTy, env0, alAt(ctx, 0))
}

// Walks pattern `pat` against `scr-ty`, populating typed variable entries in `env`.
// local
func xaeT15BindPatTy(pat any, scrTy any, env any, smap any) any {
	if (symbolp(pat) && (!(pat == nil))) {
		s := stringDowncase(alStr(pat))
		if (alEqual(s, "_") ||
			alEqual(s, "t") ||
			alEqual(s, "nil") ||
			((alLen(s) > 0) && (alAt(s, 0) == 58)) ||
			(!(alGet(smap, alSym(alCat("__t15_ctor:", s))) == nil)) ||
			(!(alGet(smap, alSym(alCat("__dvar:", s))) == nil))) {
			return env
		} else {
			return alPut(env, s, scrTy)
		}
	} else if (!(pairp(pat) && alTruthy(xaeProperListP(pat)) && symbolp(alHead(pat)) && (!(alHead(pat) == nil)))) {
		return env
	} else {
		hn := stringDowncase(alStr(alHead(pat)))
		ps := alTail(pat)
		if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit") || alEqual(hn, "or")) {
			return env
		} else if (alEqual(hn, ":") && pairp(ps) && pairp(alTail(ps))) {
			return xaeT15BindPatTy(alHead(ps), alHead(alTail(ps)), env, smap)
		} else if (alEqual(hn, "cons") &&
			pairp(ps) &&
			pairp(alTail(ps)) &&
			(alTail(alTail(ps)) == nil) &&
			pairp(scrTy) &&
			alTruthy(xaeProperListP(scrTy)) &&
			symbolp(alHead(scrTy))) {
			sh := stringDowncase(alStr(alHead(scrTy)))
			if (alEqual(sh, "pair") && pairp(alTail(scrTy)) && pairp(alTail(alTail(scrTy)))) {
				return xaeT15BindPatTy(
					alHead(alTail(ps)),
					nth(2, scrTy),
					xaeT15BindPatTy(alHead(ps), alHead(alTail(scrTy)), env, smap),
					smap,
				)
			} else if (alEqual(sh, "list") && pairp(alTail(scrTy))) {
				return xaeT15BindPatTy(
					alHead(alTail(ps)),
					scrTy,
					xaeT15BindPatTy(alHead(ps), alHead(alTail(scrTy)), env, smap),
					smap,
				)
			} else {
				return env
			}
		} else if ((alEqual(hn, "list") || alEqual(hn, "vec")) &&
			pairp(scrTy) &&
			alTruthy(xaeProperListP(scrTy)) &&
			symbolp(alHead(scrTy)) &&
			pairp(alTail(scrTy))) {
			sh := stringDowncase(alStr(alHead(scrTy)))
			if (alEqual(sh, hn) || (alEqual(hn, "vec") && alEqual(sh, "pvec"))) {
				return xaeT15BindPatAll(ps, alHead(alTail(scrTy)), env, smap)
			} else {
				return env
			}
		} else {
			ftys := xaeT15MatchVariantFtys(hn, scrTy, smap)
			if (!(ftys == nil)) {
				return xaeT15BindPatZip(ps, ftys, env, smap)
			} else {
				return env
			}
		}
	}
}

// True when `test` is an unshadowed `t` or `else` default `cond` clause test.
// local
func xaeT15CondDefaultP(test any, env any) bool {
	return (symbolp(test) &&
		(!(test == nil)) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(test))
			return ((alEqual(s, "t") || alEqual(s, "else")) && (!(alHas(env, s))))
		}()))
}

// Infers the shared raw surface type of an exhaustive `cond` whose clauses all agree on one non-nil type.
// local
func xaeT15InferCondRawTy(cls any, env any, ctx any, first any) any {
	if (!pairp(cls)) {
		return nil
	} else {
		cl := alHead(cls)
		rem := alTail(cls)
		if (!(pairp(cl) && alTruthy(xaeProperListP(cl)) && pairp(alTail(cl)))) {
			return nil
		} else {
			ty := xaeT15InferSeqRawTy(alTail(cl), env, ctx)
			if (ty == nil) {
				return nil
			} else if ((!(first == nil)) && (!(alEqual(xaeT15TyNormStr(ty), xaeT15TyNormStr(first))))) {
				return nil
			} else if (rem == nil) {
				if alTruthy(xaeT15CondDefaultP(alHead(cl), env)) {
					return ty
				} else {
					return nil
				}
			} else {
				return xaeT15InferCondRawTy(
					rem,
					env,
					ctx,
					func() any { if (first == nil) { return ty }; return first }(),
				)
			}
		}
	}
}

// Extracts the body expression list of a `match` clause `(pat [:when guard] body...)`.
// local
func xaeT15MatchClBody(cl any) any {
	rest := alTail(cl)
	if (pairp(rest) &&
		symbolp(alHead(rest)) &&
		(!(alHead(rest) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(rest))), ":when") &&
		pairp(alTail(rest))) {
		return alTail(alTail(rest))
	} else {
		return rest
	}
}

// Infers the shared raw surface type of a `match` whose clauses all agree on one non-nil type.
// local
func xaeT15InferMatchRawTy(scrTy any, cls any, env any, ctx any, first any) any {
	if (!pairp(cls)) {
		return first
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xaeProperListP(cl)) && pairp(alTail(cl)))) {
			return nil
		} else {
			env2 := xaeT15BindPatEnv(alHead(cl), scrTy, env, ctx)
			ty := xaeT15InferSeqRawTy(xaeT15MatchClBody(cl), env2, ctx)
			if (ty == nil) {
				return nil
			} else if ((!(first == nil)) && (!(alEqual(xaeT15TyNormStr(ty), xaeT15TyNormStr(first))))) {
				return nil
			} else {
				return xaeT15InferMatchRawTy(
					scrTy,
					alTail(cls),
					env,
					ctx,
					func() any { if (first == nil) { return ty }; return first }(),
				)
			}
		}
	}
}

// Joins two branch raw surface types when both are non-nil and canonically equal.
// local
func xaeT15JoinRawTy(t1 any, t2 any) any {
	if ((!(t1 == nil)) && (!(t2 == nil)) && alEqual(xaeT15TyNormStr(t1), xaeT15TyNormStr(t2))) {
		return t1
	} else {
		return nil
	}
}

// Binds `bind`/`mv-let` variables into `env`, preferring explicit `(x T)` annotations over positional `ptys`.
// local
func xaeT15InferBindEnv(ps any, ptys any, env any) any {
	if (!pairp(ps)) {
		return env
	} else {
		p := alHead(ps)
		pty := func() any { if pairp(ptys) { return alHead(ptys) }; return nil }()
		return xaeT15InferBindEnv(
			alTail(ps),
			func() any { if pairp(ptys) { return alTail(ptys) }; return nil }(),
			func() any {
				if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
					return alPut(env, stringDowncase(alStr(alHead(p))), func() any { if pairp(alTail(p)) { return alHead(alTail(p)) }; return pty }())
				} else if (symbolp(p) && (!(p == nil))) {
					return alPut(env, stringDowncase(alStr(p)), pty)
				} else {
					return env
				}
			}(),
		)
	}
}

// Infers a conservative raw surface type for a call form, matching the native monomorphizer (no untyped `cons`/`map`/empty `list`).
// local
func xaeT15InferCallRawTy(h string, args any, env any, ctx any) any {
	if alEqual(h, "quote") {
		return xaeT15QuoteRawTy(args)
	} else if (alEqual(h, "pack-dyn") && pairp(args)) {
		return []any{alSym("dyn"), alHead(args)}
	} else if alEqual(h, "__xa_vec_lit") {
		return alSym("vec")
	} else if (alEqual(h, "let") || alEqual(h, "let*") || alEqual(h, "par-let")) {
		if pairp(args) {
			return xaeT15InferSeqRawTy(
				alTail(args),
				xaeT15InferLetEnv(alHead(args), env, env, alEqual(h, "let*"), ctx),
				ctx,
			)
		} else {
			return nil
		}
	} else if (alEqual(h, "bind") || alEqual(h, "mv-let")) {
		if (pairp(args) && pairp(alTail(args))) {
			pty := xaeT15InferRawTy(alHead(alTail(args)), env, ctx)
			ptys := func() any {
				if (pty == nil) {
					return nil
				} else if (pairp(pty) &&
					alTruthy(xaeProperListP(pty)) &&
					symbolp(alHead(pty)) &&
					alEqual(stringDowncase(alStr(alHead(pty))), "values")) {
					return alTail(pty)
				} else {
					return []any{pty}
				}
			}()
			env2 := xaeT15InferBindEnv(alHead(args), ptys, env)
			return xaeT15InferSeqRawTy(alTail(alTail(args)), env2, ctx)
		} else {
			return nil
		}
	} else if (alEqual(h, "progn") || alEqual(h, "with-arena") || alEqual(h, "catch-return")) {
		return xaeT15InferSeqRawTy(args, env, ctx)
	} else if alEqual(h, "if") {
		if (xaeProperListLenLoop(args, 0) == 3) {
			return xaeT15JoinRawTy(
				xaeT15InferRawTy(alHead(alTail(args)), env, ctx),
				xaeT15InferRawTy(nth(2, args), env, ctx),
			)
		} else {
			return nil
		}
	} else if alEqual(h, "cond") {
		return xaeT15InferCondRawTy(args, env, ctx, nil)
	} else if (alEqual(h, "match") && pairp(args) && pairp(alTail(args))) {
		return xaeT15InferMatchRawTy(xaeT15InferRawTy(alHead(args), env, ctx), alTail(args), env, ctx, nil)
	} else if (alEqual(h, "if-some") && (xaeProperListLenLoop(args, 0) == 3)) {
		env2 := xaeT15BindSomeEnv(alHead(args), env, ctx)
		return xaeT15JoinRawTy(
			xaeT15InferRawTy(alHead(alTail(args)), env2, ctx),
			xaeT15InferRawTy(nth(2, args), env, ctx),
		)
	} else if (alEqual(h, "when-some") && pairp(args) && pairp(alTail(args))) {
		tb := xaeT15InferSeqRawTy(alTail(args), xaeT15BindSomeEnv(alHead(args), env, ctx), ctx)
		if (tb == nil) {
			return nil
		} else if (!(xaeT15UnwrapOptTy(tb, alAt(ctx, 0), 0) == nil)) {
			return tb
		} else {
			return []any{alSym("?"), tb}
		}
	} else if (alEqual(h, "if-match") && (xaeProperListLenLoop(args, 0) == 4)) {
		scrTy := xaeT15InferRawTy(alHead(alTail(args)), env, ctx)
		env2 := xaeT15BindPatEnv(alHead(args), scrTy, env, ctx)
		return xaeT15JoinRawTy(
			xaeT15InferRawTy(nth(2, args), env2, ctx),
			xaeT15InferRawTy(nth(3, args), env, ctx),
		)
	} else if (alEqual(h, "when-match") && pairp(args) && pairp(alTail(args)) && pairp(alTail(alTail(args)))) {
		scrTy := xaeT15InferRawTy(alHead(alTail(args)), env, ctx)
		tb := xaeT15InferSeqRawTy(alTail(alTail(args)), xaeT15BindPatEnv(alHead(args), scrTy, env, ctx), ctx)
		if (tb == nil) {
			return nil
		} else if (!(xaeT15UnwrapOptTy(tb, alAt(ctx, 0), 0) == nil)) {
			return tb
		} else {
			return []any{alSym("?"), tb}
		}
	} else if (alEqual(h, "funcall") &&
		pairp(args) &&
		pairp(alHead(args)) &&
		symbolp(alHead(alHead(args))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(args)))), "lambda") &&
		pairp(alTail(alHead(args))) &&
		alTruthy(xaeReturnArrowP(alTail(alTail(alHead(args)))))) {
		return alHead(alTail(alTail(alTail(alHead(args)))))
	} else if alHas(env, h) {
		return nil
	} else {
		smap := alAt(ctx, 0)
		sig := alGet(alAt(ctx, 4), h)
		msig := func() any { if (sig == nil) { return alGet(alAt(ctx, 3), h) }; return nil }()
		if (!(sig == nil)) {
			if (alAt(sig, 1) == nil) {
				return alAt(sig, 3)
			} else {
				tps := alAt(sig, 1)
				tpset := xaeTparamSet(tps, map[any]any{})
				atys := xaeT15InferArgTys(args, env, ctx, nil)
				ok, b1 := xaeT15MatchTyList(alAt(sig, 2), atys, tpset, smap, map[any]any{})
				if (alTruthy(ok) && (!(alAt(sig, 3) == nil)) && alTruthy(xaeT15AllTpsBoundP(tps, b1))) {
					return xaeT15SubstAndProj(alAt(sig, 3), b1, ctx, 0)
				} else {
					return nil
				}
			}
		} else if (!(msig == nil)) {
			trec := alGet(alAt(ctx, 1), alAt(msig, 0))
			tps := func() any { if (trec == nil) { return nil }; return alAt(trec, 1) }()
			tpset := xaeTparamSet(tps, map[any]any{})
			atys := xaeT15InferArgTys(args, env, ctx, nil)
			ok, b1 := xaeT15MatchTyList(alAt(msig, 2), atys, tpset, smap, map[any]any{})
			if (alTruthy(ok) && (!(alAt(msig, 3) == nil)) && alTruthy(xaeT15AllTpsBoundP(tps, b1))) {
				return xaeT15SubstAndProj(alAt(msig, 3), b1, ctx, 0)
			} else {
				return nil
			}
		} else if (!(alGet(smap, alSym(alCat("__t15_ctor:", h))) == nil)) {
			return alGet(smap, alSym(alCat("__t15_ctor:", h)))
		} else if (!(alGet(smap, alSym(alCat("__t15_gctor:", h))) == nil)) {
			return xaeT18bInferT15Gctor(alGet(smap, alSym(alCat("__t15_gctor:", h))), args, env, ctx)
		} else if (pairp(alMapGetOr(smap, alSym("__nt_names"), nil)) &&
			(!(xaeT21nHelperTy(h, args, env, ctx) == nil))) {
			return xaeT21nHelperTy(h, args, env, ctx)
		} else if ((alLen(h) > 5) &&
			alEqual(alSub(h, 0, 5), "make-") &&
			(!(alGet(smap, alSym(alCat("__stype:", alSub(h, 5, alLen(h))))) == nil)) &&
			alEqual(alGet(smap, alSym(alCat("__typ_decl:", alSub(h, 5, alLen(h))))), 0)) {
			return alSym(alSub(h, 5, alLen(h)))
		} else if alTruthy(func() any {
			own := xaeXatDvarOwner(alSym(h), smap)
			return ((!(alEqual(own, ""))) && alEqual(alGet(smap, alSym(alCat("__typ_decl:", own))), 0))
		}()) {
			return alSym(xaeXatDvarOwner(alSym(h), smap))
		} else if alTruthy(xaeT15rRawHookP(h, smap)) {
			return xaeT15rRawHook(h, args, env, ctx)
		} else if (alEqual(h, "get") || alEqual(h, "map-get") || alEqual(h, "get-or") || alEqual(h, "map-get-or")) {
			return xaeT15rMapRecRead(h, args, env, ctx)
		} else if alEqual(h, "list") {
			u := xaeT15UniformRawTy(args, env, ctx, nil)
			if (u == nil) {
				return nil
			} else {
				return []any{alSym("list"), u}
			}
		} else if alEqual(h, "vec") {
			u := xaeT15UniformRawTy(args, env, ctx, nil)
			if (u == nil) {
				return nil
			} else {
				return []any{alSym("vec"), u}
			}
		} else if (alEqual(h, "len") ||
			alEqual(h, "fx+") ||
			alEqual(h, "fx-") ||
			alEqual(h, "fx*") ||
			alEqual(h, "fx/") ||
			alEqual(h, "string-find") ||
			alEqual(h, "int") ||
			alEqual(h, "byte")) {
			return alSym("i64")
		} else if (alEqual(h, "cat") ||
			alEqual(h, "str") ||
			alEqual(h, "sub") ||
			alEqual(h, "string-downcase") ||
			alEqual(h, "string-upcase") ||
			alEqual(h, "format-sexp")) {
			return alSym("str")
		} else if alEqual(h, "sym") {
			return alSym("sym")
		} else if (alEqual(h, "f64+") ||
			alEqual(h, "f64-") ||
			alEqual(h, "f64*") ||
			alEqual(h, "f64/") ||
			alEqual(h, "float")) {
			return alSym("f64")
		} else if (alEqual(h, "null") ||
			alEqual(h, "pairp") ||
			alEqual(h, "vecp") ||
			alEqual(h, "mapp") ||
			alEqual(h, "numberp") ||
			alEqual(h, "stringp") ||
			alEqual(h, "symbolp") ||
			alEqual(h, "f64p") ||
			alEqual(h, "not") ||
			alEqual(h, "equal") ||
			alEqual(h, "eq") ||
			alEqual(h, "<") ||
			alEqual(h, ">") ||
			alEqual(h, "<=") ||
			alEqual(h, ">=") ||
			alEqual(h, "=") ||
			alEqual(h, "fx<") ||
			alEqual(h, "fx>") ||
			alEqual(h, "fx<=") ||
			alEqual(h, "fx>=") ||
			alEqual(h, "fx=") ||
			alEqual(h, "f64<") ||
			alEqual(h, "f64>") ||
			alEqual(h, "f64=")) {
			return alSym("bool")
		} else if ((alEqual(h, "+") || alEqual(h, "-") || alEqual(h, "*")) && pairp(args)) {
			if alTruthy(xaeT15AllRawTyP(args, env, ctx, "i64")) {
				return alSym("i64")
			} else if alTruthy(xaeT15AllRawTyP(args, env, ctx, "f64")) {
				return alSym("f64")
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Infers a conservative raw surface type for an expression during trait and generic resolution.
func xaeT15InferRawTy(e any, env any, ctx any) any {
	if (e == nil) {
		return nil
	} else if alEq(e, true) {
		return alSym("bool")
	} else if stringp(e) {
		return alSym("str")
	} else if f64p(e) {
		return alSym("f64")
	} else if numberp(e) {
		if alTruthy(xaeFix61p(e)) {
			return alSym("i64")
		} else if ((e >= -9223372036854775808) && (e <= 9223372036854775807)) {
			return nil
		} else {
			return alSym("int")
		}
	} else if symbolp(e) {
		return alMapGetOr(env, stringDowncase(alStr(e)), nil)
	} else if (pairp(e) && alTruthy(xaeProperListP(e)) && symbolp(alHead(e)) && (!(alHead(e) == nil))) {
		return xaeT15InferCallRawTy(stringDowncase(alStr(alHead(e))), alTail(e), env, ctx)
	} else {
		return nil
	}
}

// Builds a lowercase key -> field-type map from parsed record fields for order-independent matching.
// local
func xaeT15RecFmapRaw(flds any, acc any) any {
	if (!pairp(flds)) {
		return acc
	} else {
		return xaeT15RecFmapRaw(alTail(flds), alPut(acc, alAt(alHead(flds), 0), alAt(alHead(flds), 2)))
	}
}

// Matches each field of parsed pattern record `pfs` against actual record field map `afm`.
// local
func xaeT15MatchRecFields(pfs any, afm any, tpset any, smap any, binds any) (any, any) {
	if (!pairp(pfs)) {
		return true, binds
	} else {
		pf := alHead(pfs)
		k := alAt(pf, 0)
		pt := alAt(pf, 2)
		if alHas(afm, k) {
			ok, b2 := xaeT15MatchTy(pt, alGet(afm, k), tpset, smap, binds)
			if alTruthy(ok) {
				return xaeT15MatchRecFields(alTail(pfs), afm, tpset, smap, b2)
			} else {
				return nil, binds
			}
		} else if alTruthy(alAt(pf, 1)) {
			return xaeT15MatchRecFields(alTail(pfs), afm, tpset, smap, binds)
		} else {
			return nil, binds
		}
	}
}

// Expands non-variable, non-projection surface types for matching (stripping refinement wrappers to their base).
// local
func xaeT15MatchNorm(ty any, tpset any, smap any) any {
	et := func() any {
		if ((ty == nil) ||
			(symbolp(ty) && (!(ty == nil)) && alHas(tpset, stringDowncase(alStr(ty)))) ||
			(pairp(ty) &&
				symbolp(alHead(ty)) &&
				(!(alHead(ty) == nil)) &&
				(!(xaeT15LookupAssoc(stringDowncase(alStr(alHead(ty))), smap) == nil)))) {
			return ty
		} else {
			return xaeExpandType(ty, smap, tpset, map[any]any{}, map[any]any{})
		}
	}()
	if alTruthy(xaeT12RefineP(et, smap, tpset)) {
		return alHead(et)
	} else {
		return et
	}
}

// Checked type-pattern matcher binding variables in `tpset` (skipping projections and matching records by key).
func xaeT15MatchTy(pat any, act any, tpset any, smap any, binds any) any {
	if ((act == nil) || (symbolp(act) && alEqual(stringDowncase(alStr(act)), "any"))) {
		return alValues(true, binds)
	} else if (pairp(pat) &&
		symbolp(alHead(pat)) &&
		(!(alHead(pat) == nil)) &&
		(!(xaeT15LookupAssoc(stringDowncase(alStr(alHead(pat))), smap) == nil))) {
		return alValues(true, binds)
	} else if (symbolp(pat) && (!(pat == nil)) && alHas(tpset, stringDowncase(alStr(pat)))) {
		pl := stringDowncase(alStr(pat))
		if alHas(binds, pl) {
			if alEqual(xaeT15TyNormStr(alGet(binds, pl)), xaeT15TyNormStr(act)) {
				return alValues(true, binds)
			} else {
				return alValues(nil, binds)
			}
		} else {
			return alValues(true, alPut(binds, pl, act))
		}
	} else {
		p := xaeT15MatchNorm(pat, tpset, smap)
		a := xaeT15MatchNorm(act, map[any]any{}, smap)
		if (symbolp(p) && (!(p == nil))) {
			pl := stringDowncase(alStr(p))
			if (alEqual(pl, "any") || (symbolp(a) && alEqual(pl, stringDowncase(alStr(a))))) {
				return alValues(true, binds)
			} else {
				return alValues(nil, binds)
			}
		} else if (alTruthy(xaeT15RecordFormP(p)) && alTruthy(xaeT15RecordFormP(a))) {
			pr := xaeT15ParseRecord(p)
			ar := xaeT15ParseRecord(a)
			return xaeT15MatchRecFields(
				alAt(pr, 1),
				xaeT15RecFmapRaw(alAt(ar, 1), map[any]any{}),
				tpset,
				smap,
				binds,
			)
		} else if (pairp(p) &&
			pairp(a) &&
			alTruthy(xaeProperListP(p)) &&
			alTruthy(xaeProperListP(a)) &&
			(xaeProperListLenLoop(p, 0) == xaeProperListLenLoop(a, 0)) &&
			symbolp(alHead(p)) &&
			symbolp(alHead(a)) &&
			alEqual(stringDowncase(alStr(alHead(p))), stringDowncase(alStr(alHead(a))))) {
			return xaeT15MatchTyList(alTail(p), alTail(a), tpset, smap, binds)
		} else {
			return alValues(nil, binds)
		}
	}
}

// Matches two lists of surface types element-wise.
func xaeT15MatchTyList(ps any, as any, tpset any, smap any, binds any) (any, any) {
	if (!pairp(ps)) {
		return true, binds
	} else {
		ok, b2 := xaeT15MatchTy(alHead(ps), alHead(as), tpset, smap, binds)
		if alTruthy(ok) {
			return xaeT15MatchTyList(alTail(ps), alTail(as), tpset, smap, b2)
		} else {
			return nil, binds
		}
	}
}

// Strips `!` uniqueness annotations from a surface type so a runtime guard lambda passes validation cleanly.
func xaeT15StripBangTy(texpr any) any {
	if (symbolp(texpr) && (!(texpr == nil)) && alTruthy(xaeSymBangP(texpr))) {
		s := stringDowncase(alStr(texpr))
		if (alTruthy(xaeCapNameValidP(alSub(s, 1, alLen(s)))) || alEqual(s, "!pure")) {
			return texpr
		} else {
			return alSym(alSub(s, 1, alLen(s)))
		}
	} else if (pairp(texpr) && symbolp(alHead(texpr)) && (!(alHead(texpr) == nil))) {
		h := stringDowncase(alStr(alHead(texpr)))
		if alEqual(h, "quote") {
			return texpr
		} else if alEqual(h, "!") {
			if pairp(alTail(texpr)) {
				return xaeT15StripBangTy(alHead(alTail(texpr)))
			} else {
				return texpr
			}
		} else {
			return alCons(xaeT15StripBangTy(alHead(texpr)), xaeT15StripBangList(alTail(texpr), nil))
		}
	} else if pairp(texpr) {
		return alCons(xaeT15StripBangTy(alHead(texpr)), xaeT15StripBangTy(alTail(texpr)))
	} else {
		return texpr
	}
}

// Maps `xae-t15-strip-bang-ty` over a list.
// local
func xaeT15StripBangList(xs any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xaeT15StripBangList(alTail(xs), alCons(xaeT15StripBangTy(alHead(xs)), acc))
	}
}

// True when `texpr` still mentions an unbound variable of `tpset` or an unreduced associated-type projection.
func xaeT15HasOpenTyP(texpr any, tpset any, smap any) bool {
	if (symbolp(texpr) && (!(texpr == nil))) {
		return alHas(tpset, stringDowncase(alStr(texpr)))
	} else if (pairp(texpr) && symbolp(alHead(texpr)) && (!(alHead(texpr) == nil))) {
		h := stringDowncase(alStr(alHead(texpr)))
		if alEqual(h, "quote") {
			return nil
		} else if (!(xaeT15LookupAssoc(h, smap) == nil)) {
			return true
		} else {
			return xaeT15ListHasOpenTyP(alTail(texpr), tpset, smap)
		}
	} else if pairp(texpr) {
		return (alTruthy(xaeT15HasOpenTyP(alHead(texpr), tpset, smap)) ||
			alTruthy(xaeT15HasOpenTyP(alTail(texpr), tpset, smap)))
	} else {
		return nil
	}
}

// Checks `xae-t15-has-open-ty-p` across a list of type expressions.
// local
func xaeT15ListHasOpenTyP(xs any, tpset any, smap any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xaeT15HasOpenTyP(alHead(xs), tpset, smap)) {
		return true
	} else {
		return xaeT15ListHasOpenTyP(alTail(xs), tpset, smap)
	}
}

// True when `texpr` contains an associated-type projection or a record referencing a type variable in `tpset`.
func xaeT15NeedsGuardTyP(texpr any, tpset any, smap any) bool {
	if (pairp(texpr) && symbolp(alHead(texpr)) && (!(alHead(texpr) == nil))) {
		h := stringDowncase(alStr(alHead(texpr)))
		if alEqual(h, "quote") {
			return nil
		} else if (!(xaeT15LookupAssoc(h, smap) == nil)) {
			return true
		} else if alTruthy(xaeT15RecordHeadP(h)) {
			return xaeT15HasOpenTyP(texpr, tpset, smap)
		} else {
			return xaeT15ListNeedsGuardP(alTail(texpr), tpset, smap)
		}
	} else if pairp(texpr) {
		return (alTruthy(xaeT15NeedsGuardTyP(alHead(texpr), tpset, smap)) ||
			alTruthy(xaeT15NeedsGuardTyP(alTail(texpr), tpset, smap)))
	} else {
		return nil
	}
}

// Checks `xae-t15-needs-guard-ty-p` across a list of parameter types.
func xaeT15ListNeedsGuardP(xs any, tpset any, smap any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xaeT15NeedsGuardTyP(alHead(xs), tpset, smap)) {
		return true
	} else {
		return xaeT15ListNeedsGuardP(alTail(xs), tpset, smap)
	}
}

