// [Alien pure view (go) | 204 fns, 0 structs | 0 effectful]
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

// True when symbol `x` is a concrete builtin capability token (`!io`, `!fs`, ..., `!ffi`).
// local
func xanT18bCapTokP(x any) bool {
	return (symbolp(x) &&
		(!(x == nil)) &&
		alTruthy(func() any {
			s := alStr(x)
			return alAnd(
				(alLen(s) > 1),
				func() any {
					return alAnd(
						(alAt(s, 0) == 33),
						func() any {
							return xanCapNameValidP(stringDowncase(alSub(s, 1, alLen(s))))
						},
					)
				},
			)
		}()))
}

// True when symbol `x` is the explicit empty effect token `!pure`.
// local
func xanT18bPureTokP(x any) bool {
	return (symbolp(x) && (!(x == nil)) && alEqual(stringDowncase(alStr(x)), "!pure"))
}

// True when `x` is a syntactically valid effect argument: `()`, `!pure`, `!cap`, `!e`, or a list of effect args.
func xanT18bEffArgP(x any) bool {
	if (x == nil) {
		return true
	} else if symbolp(x) {
		return (alTruthy(xanT18bPureTokP(x)) || alTruthy(xanT18bCapTokP(x)) || alTruthy(xanEffVarP(x)))
	} else if (pairp(x) && alTruthy(xanProperListP(x))) {
		return xanT18bEffArgListP(x)
	} else {
		return nil
	}
}

// True when every element of list `xs` is an effect argument.
// local
func xanT18bEffArgListP(xs any) bool {
	if (xs == nil) {
		return true
	} else if alTruthy(xanT18bEffArgP(alHead(xs))) {
		return xanT18bEffArgListP(alTail(xs))
	} else {
		return nil
	}
}

// Insert string `s` into sorted deduplicated list `xs` in ascending lexicographic order.
// local
func xanT18bInsStr(s string, xs any) any {
	if (xs == nil) {
		return []any{s}
	} else if alEqual(s, alHead(xs)) {
		return xs
	} else if alTruthy(xanT15StrLt(s, alHead(xs), 0)) {
		return alCons(s, xs)
	} else {
		return alCons(alHead(xs), xanT18bInsStr(s, alTail(xs)))
	}
}

// Sort and deduplicate a list of lowercase effect strings.
// local
func xanT18bSortStrs(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xanT18bSortStrs(alTail(xs), xanT18bInsStr(alHead(xs), acc))
	}
}

// Flatten an effect spec under substitution map `em` (`"!e" -> list-of-strs`), allowing symbolic vars in `eps`.
// local
func xanT18bEffFlat(e any, em any, eps any, acc any) any {
	if (e == nil) {
		return alCons(true, acc)
	} else if symbolp(e) {
		low := stringDowncase(alStr(e))
		if alEqual(low, "!pure") {
			return alCons(true, acc)
		} else if alTruthy(xanT18bCapTokP(e)) {
			return alCons(true, alCons(low, acc))
		} else if (alTruthy(xanEffVarP(e)) && alHas(em, low)) {
			return alCons(true, xanAppendFast(alGet(em, low), acc))
		} else if (alTruthy(xanEffVarP(e)) && (!(member(low, eps) == nil))) {
			return alCons(true, alCons(low, acc))
		} else if alTruthy(xanEffVarP(e)) {
			return alCons(nil, low)
		} else {
			return alCons(nil, low)
		}
	} else if (pairp(e) && alTruthy(xanProperListP(e))) {
		return xanT18bEffFlatList(e, em, eps, acc)
	} else {
		return alCons(nil, formatSexp(e))
	}
}

// Flatten every element of a list effect spec.
// local
func xanT18bEffFlatList(xs any, em any, eps any, acc any) any {
	if (xs == nil) {
		return alCons(true, acc)
	} else {
		r := xanT18bEffFlat(alHead(xs), em, eps, acc)
		if (alHead(r) == nil) {
			return r
		} else {
			return xanT18bEffFlatList(alTail(xs), em, eps, alTail(r))
		}
	}
}

// Normalize an effect spec to a sorted deduplicated list of lowercase effect strings (`nil` means `!pure`).
func xanT18bEffNorm(e any, em any, eps any) any {
	r := xanT18bEffFlat(e, em, eps, nil)
	if (alHead(r) == nil) {
		return r
	} else {
		return alCons(true, xanT18bSortStrs(alTail(r), nil))
	}
}

// Format a normalized effect list (`nil` -> `"!pure"`, single -> `"!fs"`, multiple -> `"(!fs !io)"`).
func xanT18bEffFmt(eff any) string {
	if (eff == nil) {
		return "!pure"
	} else if (alTail(eff) == nil) {
		return alHead(eff)
	} else {
		return alCat("(", xanT18bJoinSp(eff, ""), ")")
	}
}

// Join a list of strings with single spaces.
// local
func xanT18bJoinSp(xs any, acc string) string {
	if (xs == nil) {
		return acc
	} else if (alLen(acc) == 0) {
		return xanT18bJoinSp(alTail(xs), alHead(xs))
	} else {
		return xanT18bJoinSp(alTail(xs), alCat(acc, " ", alHead(xs)))
	}
}

// Convert a normalized effect list back into an AST capability clause (nil for pure, symbol, or list).
// local
func xanT18bEffToAst(eff any) any {
	if (eff == nil) {
		return nil
	} else if (alTail(eff) == nil) {
		return alSym(alHead(eff))
	} else {
		return xanT18bSyms(eff)
	}
}

// Convert a list of strings into symbols.
// local
func xanT18bSyms(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else {
		return alCons(alSym(alHead(xs)), xanT18bSyms(alTail(xs)))
	}
}

// True when single capability string `c` is covered by normalized effect list `b` (`!fs` subsumes `!fs-ro`/`!fs-rw`).
// local
func xanT18bCapInP(c string, b any) bool {
	return ((!(member(c, b) == nil)) ||
		((alEqual(c, "!fs-ro") || alEqual(c, "!fs-rw")) && (!(member("!fs", b) == nil))))
}

// True when normalized effect list `a` is a subset of normalized effect list `b`.
func xanT18bEffSubsetP(a any, b any) bool {
	if (a == nil) {
		return true
	} else if alTruthy(xanT18bCapInP(alHead(a), b)) {
		return xanT18bEffSubsetP(alTail(a), b)
	} else {
		return nil
	}
}

// Union two normalized effect lists into a sorted deduplicated list.
func xanT18bEffUnion(a any, b any) any {
	return xanT18bSortStrs(xanAppendFast(a, b), nil)
}

// Check variance-directed effect satisfaction: covariant (`actual <= req`), contravariant (`req <= actual`), invariant (`=`).
func xanT18bEffCompatP(var_ any, actual any, req any) bool {
	if alEq(var_, alSym("co")) {
		return xanT18bEffSubsetP(actual, req)
	} else if alEq(var_, alSym("contra")) {
		return xanT18bEffSubsetP(req, actual)
	} else {
		return alEqual(actual, req)
	}
}

// Human-readable variance name for Section 3.2 rule 12 diagnostics.
// local
func xanT18bVarName(v any) string {
	if alEq(v, alSym("co")) {
		return "covariant"
	} else if alEq(v, alSym("contra")) {
		return "contravariant"
	} else {
		return "invariant"
	}
}

// First effect variable occurring anywhere inside an effect arg `e`, or nil if concrete.
// local
func xanT18bFirstEvar(e any) any {
	if (e == nil) {
		return nil
	} else if alTruthy(xanEffVarP(e)) {
		return stringDowncase(alStr(e))
	} else if pairp(e) {
		h := xanT18bFirstEvar(alHead(e))
		if (h == nil) {
			return xanT18bFirstEvar(alTail(e))
		} else {
			return h
		}
	} else {
		return nil
	}
}

// True when symbol `x` spells `name` case-insensitively.
// local
func xanT18bIs(x any, name string) bool {
	return (symbolp(x) && (!(x == nil)) && alEqual(stringDowncase(alStr(x)), name))
}

// True when any symbol in `xs` starts with `!` or is a `(!e ...)` list.
// local
func xanT18bHdrHasBangP(xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xanSymBangP(alHead(xs))) {
		return true
	} else if (pairp(alHead(xs)) && alTruthy(xanSymBangP(alHead(alHead(xs))))) {
		return true
	} else {
		return xanT18bHdrHasBangP(alTail(xs))
	}
}

// True when any list headed by `dyn` or `pack-dyn` occurs outside quoted data.
// local
func xanT18bHasDynP(stk any) bool {
	if (stk == nil) {
		return nil
	} else if (!pairp(alHead(stk))) {
		return xanT18bHasDynP(alTail(stk))
	} else if alEq(alHead(alHead(stk)), alSym("quote")) {
		return xanT18bHasDynP(alTail(stk))
	} else if (alTruthy(xanT18bIs(alHead(alHead(stk)), "dyn")) ||
		alTruthy(xanT18bIs(alHead(alHead(stk)), "pack-dyn"))) {
		return true
	} else {
		return xanT18bHasDynP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))))
	}
}

// True when any trait method (in any trait) carries an effect variable `!e` in its signature.
// local
func xanT18bTraitHasEvarP(ms any) bool {
	if (!pairp(ms)) {
		return nil
	} else if (!pairp(alHead(ms))) {
		return xanT18bTraitHasEvarP(alTail(ms))
	} else if (!(xanT18bFirstEvarUnquoted([]any{alHead(ms)}) == nil)) {
		return true
	} else {
		return xanT18bTraitHasEvarP(alTail(ms))
	}
}

// First effect variable occurring anywhere in a form worklist outside `quote`.
// local
func xanT18bFirstEvarUnquoted(stk any) any {
	if (stk == nil) {
		return nil
	} else if alTruthy(xanEffVarP(alHead(stk))) {
		return stringDowncase(alStr(alHead(stk)))
	} else if (!pairp(alHead(stk))) {
		return xanT18bFirstEvarUnquoted(alTail(stk))
	} else if alEq(alHead(alHead(stk)), alSym("quote")) {
		return xanT18bFirstEvarUnquoted(alTail(stk))
	} else {
		return xanT18bFirstEvarUnquoted(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))))
	}
}

// Fast presence check: true when a program uses Wave-T18B effect traits, `dyn`/`pack-dyn`, or pimpl `:where`.
func xanT18bPresentP(forms any) bool {
	if (forms == nil) {
		return nil
	} else if alTruthy(xanT18bHasDynP([]any{alHead(forms)})) {
		return true
	} else if (pairp(alHead(forms)) &&
		alEq(alHead(alHead(forms)), alSym("trait")) &&
		pairp(alTail(alHead(forms))) &&
		pairp(alHead(alTail(alHead(forms)))) &&
		(alTruthy(xanT18bHdrHasBangP(alTail(alHead(alTail(alHead(forms)))))) ||
			alTruthy(xanT18bTraitHasEvarP(alTail(alTail(alHead(forms))))))) {
		return true
	} else if (alTruthy(xanT15PimplP(alHead(forms))) &&
		pairp(alHead(alTail(alHead(forms)))) &&
		(!(member(alSym(":where"), alHead(alTail(alHead(forms)))) == nil))) {
		return true
	} else {
		return xanT18bPresentP(alTail(forms))
	}
}

// First symbol in `stk` containing substring `needle`, or nil.
// local
func xanT18bFindSym(stk any, needle string) any {
	if (stk == nil) {
		return nil
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		(stringFind(stringDowncase(alStr(alHead(stk))), needle, 0) >= 0)) {
		return alHead(stk)
	} else if pairp(alHead(stk)) {
		return xanT18bFindSym(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), needle)
	} else {
		return xanT18bFindSym(alTail(stk), needle)
	}
}

// Extract the lowercased trait name from a `(dyn spec)` or `(pack-dyn spec expr)` specification.
func xanT18bDynTraitOf(spec any) string {
	if (symbolp(spec) && (!(spec == nil))) {
		return stringDowncase(alStr(spec))
	} else if (pairp(spec) && symbolp(alHead(spec)) && (!(alHead(spec) == nil))) {
		return stringDowncase(alStr(alHead(spec)))
	} else {
		return "unknown"
	}
}

// Scan a type expression for `(dyn spec)` or a type name recorded in `dyn-types`, returning the trait name or nil.
// local
func xanT18bDynInType(ty any, dynTypes any) any {
	if (ty == nil) {
		return nil
	} else if symbolp(ty) {
		return alMapGetOr(dynTypes, stringDowncase(alStr(ty)), nil)
	} else if (!pairp(ty)) {
		return nil
	} else if alEq(alHead(ty), alSym("quote")) {
		return nil
	} else if (alTruthy(xanT18bIs(alHead(ty), "dyn")) && pairp(alTail(ty))) {
		return xanT18bDynTraitOf(alHead(alTail(ty)))
	} else if (symbolp(alHead(ty)) && alHas(dynTypes, stringDowncase(alStr(alHead(ty))))) {
		return alGet(dynTypes, stringDowncase(alStr(alHead(ty))))
	} else {
		a := xanT18bDynInType(alHead(ty), dynTypes)
		if (a == nil) {
			return xanT18bDynInType(alTail(ty), dynTypes)
		} else {
			return a
		}
	}
}

// One pass collecting type aliases, structs, and data types that mention `(dyn ...)` or an already-marked dyn type.
// local
func xanT18bDynTypesPass(forms any, dts any) any {
	if (forms == nil) {
		return dts
	} else {
		f := alHead(forms)
		return xanT18bDynTypesPass(
			alTail(forms),
			func() any {
				if (!(pairp(f) && alTruthy(xanProperListP(f)) && pairp(alTail(f)))) {
					return dts
				} else if (alEq(alHead(f), alSym("type")) && (xanProperListLen(f) == 3)) {
					nm := stringDowncase(alStr(func() any { if pairp(alHead(alTail(f))) { return alHead(alHead(alTail(f))) }; return alHead(alTail(f)) }()))
					hit := xanT18bDynInType(nth(2, f), dts)
					if ((!(hit == nil)) && (!(alHas(dts, nm)))) {
						return alPut(dts, nm, hit)
					} else {
						return dts
					}
				} else if (alEq(alHead(f), alSym("struct")) ||
					alEq(alHead(f), alSym("defstruct")) ||
					alEq(alHead(f), alSym("data"))) {
					nm := stringDowncase(alStr(func() any { if pairp(alHead(alTail(f))) { return alHead(alHead(alTail(f))) }; return alHead(alTail(f)) }()))
					hit := xanT18bDynInType(alTail(alTail(f)), dts)
					if ((!(hit == nil)) && (!(alHas(dts, nm)))) {
						return alPut(alPut(dts, nm, hit), alCat("make-", nm), hit)
					} else {
						return dts
					}
				} else {
					return dts
				}
			}(),
		)
	}
}

// Fixpoint map of every type alias, struct, or data name that carries a `(dyn ...)` value (bounded).
// local
func xanT18bCollectDynTypes(forms any, dts any, fuel int64) any {
	if (fuel <= 0) {
		return dts
	} else {
		dts2 := xanT18bDynTypesPass(forms, dts)
		if (alLen(dts2) == alLen(dts)) {
			return dts2
		} else {
			return xanT18bCollectDynTypes(forms, dts2, alWrap((fuel - 1)))
		}
	}
}

// First `(dyn <t>)` or `(pack-dyn <t> ...)` or dyn-carrying type reference in a worklist (skipping `quote`).
// local
func xanT18bFindDynWork(stk any, dts any) any {
	if (stk == nil) {
		return nil
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		alHas(dts, stringDowncase(alStr(alHead(stk))))) {
		return alGet(dts, stringDowncase(alStr(alHead(stk))))
	} else if (!pairp(alHead(stk))) {
		return xanT18bFindDynWork(alTail(stk), dts)
	} else if alEq(alHead(alHead(stk)), alSym("quote")) {
		return xanT18bFindDynWork(alTail(stk), dts)
	} else if ((alTruthy(xanT18bIs(alHead(alHead(stk)), "dyn")) ||
			alTruthy(xanT18bIs(alHead(alHead(stk)), "pack-dyn"))) &&
		pairp(alTail(alHead(stk)))) {
		return xanT18bDynTraitOf(alHead(alTail(alHead(stk))))
	} else {
		return xanT18bFindDynWork(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), dts)
	}
}

// Partition a trait header parameter list into `(cons type-param-syms eff-param-strs)` per Section 3.2 rule 1.
// local
func xanT18bSplitTraitHdr(ps any, tn string, tps any, eps any, seen map[string]bool) any {
	if (ps == nil) {
		return alCons(true, alCons(reverse(tps), reverse(eps)))
	} else if (pairp(alHead(ps)) && alTruthy(xanSymBangP(alHead(alHead(ps))))) {
		return alCons(nil, alCat("Trait error: effect parameter ", stringDowncase(alStr(alHead(alHead(ps)))), " of trait ", tn, " cannot carry trait constraints"))
	} else if alTruthy(xanSymBangP(alHead(ps))) {
		low := stringDowncase(alStr(alHead(ps)))
		if (!alTruthy(xanEffVarP(alHead(ps)))) {
			return alCons(nil, alCat("Trait error: invalid effect parameter ", low, " in the header of trait ", tn))
		} else if alHas(seen, low) {
			return alCons(nil, alCat("Trait error: trait ", tn, " declares effect parameter ", low, " twice"))
		} else {
			return xanT18bSplitTraitHdr(alTail(ps), tn, tps, alCons(low, eps), alPut(seen, low, true))
		}
	} else {
		return xanT18bSplitTraitHdr(alTail(ps), tn, alCons(alHead(ps), tps), eps, seen)
	}
}

// Extract the optional effect clause directly after `-> R` in a method tail, returning `(cons eff-raw rest)`.
// local
func xanT18bMethodEffTail(rest any) any {
	after := func() any { if (pairp(rest) && alTruthy(xanArrowSymP(alHead(rest))) && pairp(alTail(rest))) { return alTail(alTail(rest)) }; return rest }()
	if (pairp(after) && alTruthy(xanT18bMethodCapP(alHead(after)))) {
		return alCons(alHead(after), alTail(after))
	} else {
		return alCons(nil, after)
	}
}

// True when `x` is a method effect clause (`!pure`, `!cap`, `!e`, or non-empty list of effect tokens, never a contract).
// local
func xanT18bMethodCapP(x any) bool {
	if symbolp(x) {
		return ((!(x == nil)) &&
			(alTruthy(xanT18bPureTokP(x)) || alTruthy(xanT18bCapTokP(x)) || alTruthy(xanEffVarP(x))))
	} else if (pairp(x) && alTruthy(xanProperListP(x)) && alTruthy(xanSymBangP(alHead(x)))) {
		return xanT18bEffArgListP(x)
	} else {
		return nil
	}
}

// First undeclared effect variable inside a `(fn (...) R eff)` type or nested type expression, or nil.
// local
func xanT18bUndeclInType(ty any, eps any) any {
	if (!pairp(ty)) {
		return nil
	} else if alEq(alHead(ty), alSym("quote")) {
		return nil
	} else if ((alTruthy(xanT18bIs(alHead(ty), "fn")) || alTruthy(xanT18bIs(alHead(ty), "function"))) &&
		alTruthy(xanProperListP(ty)) &&
		(xanProperListLen(ty) == 4)) {
		ev := xanT18bFirstUndeclEff(nth(3, ty), eps)
		if (!(ev == nil)) {
			return ev
		} else {
			p := xanT18bUndeclInList(alHead(alTail(ty)), eps)
			if (!(p == nil)) {
				return p
			} else {
				return xanT18bUndeclInType(nth(2, ty), eps)
			}
		}
	} else {
		return xanT18bUndeclInList(alTail(ty), eps)
	}
}

// Scan a list of types for an undeclared effect variable.
// local
func xanT18bUndeclInList(xs any, eps any) any {
	if (!pairp(xs)) {
		return nil
	} else {
		r := xanT18bUndeclInType(alHead(xs), eps)
		if (!(r == nil)) {
			return r
		} else {
			return xanT18bUndeclInList(alTail(xs), eps)
		}
	}
}

// First effect variable in effect spec `e` that is not in `eps`, or nil.
// local
func xanT18bFirstUndeclEff(e any, eps any) any {
	if (e == nil) {
		return nil
	} else if alTruthy(xanEffVarP(e)) {
		low := stringDowncase(alStr(e))
		if (member(low, eps) == nil) {
			return low
		} else {
			return nil
		}
	} else if pairp(e) {
		a := xanT18bFirstUndeclEff(alHead(e), eps)
		if (!(a == nil)) {
			return a
		} else {
			return xanT18bFirstUndeclEff(alTail(e), eps)
		}
	} else {
		return nil
	}
}

// Parse a trait method spec or default def into `#(name params ret eff-raw rest default-form)`.
// local
func xanT18bParseMethod(m any) any {
	isDef := xanDefHeadP(alHead(m))
	nm := func() any { if alTruthy(isDef) { return alHead(alTail(m)) }; return alHead(m) }()
	ps := func() any { if alTruthy(isDef) { return nth(2, m) }; return alHead(alTail(m)) }()
	rest := func() any { if alTruthy(isDef) { return alTail(alTail(alTail(m))) }; return alTail(alTail(m)) }()
	rt := func() any { if (pairp(rest) && alTruthy(xanArrowSymP(alHead(rest))) && pairp(alTail(rest))) { return alHead(alTail(rest)) }; return nil }()
	et := xanT18bMethodEffTail(rest)
	return []any{
		stringDowncase(alStr(nm)),
		ps,
		rt,
		alHead(et),
		alTail(et),
		func() any { if alTruthy(isDef) { return m }; return nil }(),
	}
}

// Check every method of a trait for undeclared effect variables (Section 3.2 rule 2, all traits).
// local
func xanT18bChkMethodEffs(ms any, eps any, tn string) any {
	if (ms == nil) {
		return alCons(true, nil)
	} else {
		m := alHead(ms)
		mn := alAt(m, 0)
		ptys := xanT18bParamTys(alAt(m, 1), nil)
		bad := alOr(
			xanT18bFirstUndeclEff(alAt(m, 3), eps),
			func() any {
				return alOr(xanT18bUndeclInList(ptys, eps), func() any { return xanT18bUndeclInType(alAt(m, 2), eps) })
			},
		)
		if (!(bad == nil)) {
			return alCons(nil, alCat("Trait error: undeclared effect variable ", bad, " in method ", mn, " of trait ", tn))
		} else {
			return xanT18bChkMethodEffs(alTail(ms), eps, tn)
		}
	}
}

// Extract declared parameter types from a parameter list (nil for untyped parameters).
// local
func xanT18bParamTys(ps any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xanT18bParamTys(
			alTail(ps),
			alCons(func() any { if (pairp(p) && pairp(alTail(p))) { return alHead(alTail(p)) }; return nil }(), acc),
		)
	}
}

// Record polarity occurrences (`pos` = t for positive, nil for negative) of effect vars in an effect spec.
// local
func xanT18bPolEff(e any, pos bool, eps any, pmap any) any {
	if (e == nil) {
		return pmap
	} else if alTruthy(xanEffVarP(e)) {
		low := stringDowncase(alStr(e))
		if (member(low, eps) == nil) {
			return pmap
		} else {
			cur := alMapGetOr(pmap, low, 0)
			bit := func() any { if alTruthy(pos) { return 1 }; return 2 }()
			return alPut(pmap, low, func() any {
				if (cur == 0) {
					return bit
				} else if (cur == bit) {
					return cur
				} else {
					return 3
				}
			}())
		}
	} else if pairp(e) {
		return xanT18bPolEff(alTail(e), pos, eps, xanT18bPolEff(alHead(e), pos, eps, pmap))
	} else {
		return pmap
	}
}

// Record polarity occurrences of effect vars inside a type expression (`fn` flips polarity for params).
// local
func xanT18bPolType(ty any, pos bool, eps any, pmap any) any {
	if (!pairp(ty)) {
		return pmap
	} else if alEq(alHead(ty), alSym("quote")) {
		return pmap
	} else if ((alTruthy(xanT18bIs(alHead(ty), "fn")) || alTruthy(xanT18bIs(alHead(ty), "function"))) &&
		alTruthy(xanProperListP(ty)) &&
		(xanProperListLen(ty) >= 3)) {
		m1 := xanT18bPolList(alHead(alTail(ty)), (!alTruthy(pos)), eps, pmap)
		m2 := xanT18bPolType(nth(2, ty), pos, eps, m1)
		if (xanProperListLen(ty) >= 4) {
			return xanT18bPolEff(nth(3, ty), pos, eps, m2)
		} else {
			return m2
		}
	} else {
		return xanT18bPolList(alTail(ty), pos, eps, pmap)
	}
}

// Apply `xan-t18b-pol-type` across a list of types.
// local
func xanT18bPolList(xs any, pos bool, eps any, pmap any) any {
	if (!pairp(xs)) {
		return pmap
	} else {
		return xanT18bPolList(alTail(xs), pos, eps, xanT18bPolType(alHead(xs), pos, eps, pmap))
	}
}

// Accumulate polarity occurrences across all trait methods (params negative, return and method effect positive).
// local
func xanT18bPolMethods(ms any, eps any, pmap any) any {
	if (ms == nil) {
		return pmap
	} else {
		m := alHead(ms)
		ptys := xanT18bParamTys(alAt(m, 1), nil)
		__th_1 := pmap
		__th_2 := xanT18bPolList(ptys, nil, eps, __th_1)
		__th_3 := xanT18bPolType(alAt(m, 2), true, eps, __th_2)
		__th_4 := xanT18bPolEff(alAt(m, 3), true, eps, __th_3)
		return xanT18bPolMethods(alTail(ms), eps, __th_4)
	}
}

// Validate that every effect parameter is used (Rule 4) and convert polarity masks into `'co`/`'contra`/`'inv` (Rule 5).
// local
func xanT18bBuildVarmap(eps any, pmap any, tn string, acc any) any {
	if (eps == nil) {
		return alCons(true, acc)
	} else {
		ep := alHead(eps)
		bits := alMapGetOr(pmap, ep, 0)
		if (bits == 0) {
			return alCons(nil, alCat("Trait error: effect parameter ", ep, " of trait ", tn, " is not used by any method"))
		} else if (bits == 1) {
			return xanT18bBuildVarmap(alTail(eps), pmap, tn, alPut(acc, ep, alSym("co")))
		} else if (bits == 2) {
			return xanT18bBuildVarmap(alTail(eps), pmap, tn, alPut(acc, ep, alSym("contra")))
		} else {
			return xanT18bBuildVarmap(alTail(eps), pmap, tn, alPut(acc, ep, alSym("inv")))
		}
	}
}

// Parse a trait body into `#(assocs methods supers)`.
// local
func xanT18bTraitBody(ms any, assocs any, methods any, supers any) any {
	if (!pairp(ms)) {
		return alCons(true, []any{assocs, reverse(methods), supers})
	} else if alTruthy(xanT18bIs(alHead(ms), ":super")) {
		if (!pairp(alTail(ms))) {
			return alCons(nil, "Trait error: :super needs a supertrait")
		} else {
			sv := alHead(alTail(ms))
			return xanT18bTraitBody(
				alTail(alTail(ms)),
				assocs,
				methods,
				func() any {
					if (pairp(sv) && pairp(alHead(sv))) {
						return sv
					} else if pairp(sv) {
						return []any{sv}
					} else {
						return []any{[]any{sv}}
					}
				}(),
			)
		}
	} else if (pairp(alHead(ms)) && alTruthy(xanT18bIs(alHead(alHead(ms)), ":type"))) {
		d := alHead(ms)
		if (!(pairp(alTail(d)) && symbolp(alHead(alTail(d))) && (!(alHead(alTail(d)) == nil)))) {
			return alCons(nil, "Trait error: malformed associated type")
		} else if alTruthy(xanT15SpaceSymP(alHead(alTail(d)))) {
			return alCons(nil, alCat("Type error: type name |", alStr(alHead(alTail(d))), "| is reserved: names may not start with a space"))
		} else if alHas(assocs, alStr(alHead(alTail(d)))) {
			return alCons(nil, alCat("Trait error: associated type ", alStr(alHead(alTail(d))), " declared twice"))
		} else {
			return xanT18bTraitBody(
				alTail(ms),
				alPut(assocs, alStr(alHead(alTail(d))), xanT18bStrs(alTail(alTail(d)))),
				methods,
				supers,
			)
		}
	} else if (pairp(alHead(ms)) && symbolp(alHead(alHead(ms))) && alTruthy(xanProperListP(alHead(ms)))) {
		return xanT18bTraitBody(alTail(ms), assocs, alCons(xanT18bParseMethod(alHead(ms)), methods), supers)
	} else {
		return alCons(nil, "Trait error: malformed trait entry")
	}
}

// Convert a list of symbols into strings.
// local
func xanT18bStrs(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else {
		return alCons(alStr(alHead(xs)), xanT18bStrs(alTail(xs)))
	}
}

// True when symbol string `v` occurs in type `ty` outside associated-type projections.
// local
func xanT18bMentionsP(ty any, v string, assocs any) bool {
	if (symbolp(ty) && (!(ty == nil))) {
		return alEqual(alStr(ty), v)
	} else if (!pairp(ty)) {
		return nil
	} else if (symbolp(alHead(ty)) && alHas(assocs, alStr(alHead(ty)))) {
		return nil
	} else {
		return xanT18bMentionsListP(alTail(ty), v, assocs)
	}
}

// Apply `xan-t18b-mentions-p` across a list of types.
// local
func xanT18bMentionsListP(xs any, v string, assocs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xanT18bMentionsP(alHead(xs), v, assocs)) {
		return true
	} else {
		return xanT18bMentionsListP(alTail(xs), v, assocs)
	}
}

// Validate that every method has a non-reserved name and mentions every trait type parameter.
// local
func xanT18bChkMethods(ms any, tps any, assocs any, tn string) any {
	if (ms == nil) {
		return alCons(true, nil)
	} else if alTruthy(xanT9cReservedNameP(alSym(alAt(alHead(ms), 0)))) {
		return alCons(nil, alCat("Trait error: method name ", alAt(alHead(ms), 0), " is reserved"))
	} else {
		miss := xanT18bFirstUnmentioned(tps, alHead(ms), assocs)
		if (miss == nil) {
			return xanT18bChkMethods(alTail(ms), tps, assocs, tn)
		} else {
			return alCons(nil, alCat("Trait error: method ", alAt(alHead(ms), 0), " of trait ", tn, " does not mention type parameter ", miss))
		}
	}
}

// First trait type parameter never mentioned by method `m`.
// local
func xanT18bFirstUnmentioned(tps any, m any, assocs any) any {
	if (tps == nil) {
		return nil
	} else if (alTruthy(xanT18bMentionsListP(xanT18bParamTys(alAt(m, 1), nil), alHead(tps), assocs)) ||
		alTruthy(xanT18bMentionsP(alAt(m, 2), alHead(tps), assocs))) {
		return xanT18bFirstUnmentioned(alTail(tps), m, assocs)
	} else {
		return alHead(tps)
	}
}

// Register all method names of trait `tn` into `mmap`, rejecting cross-trait clashes.
// local
func xanT18bRegMethods(ms any, tn string, mmap any) any {
	if (ms == nil) {
		return alCons(true, mmap)
	} else {
		mn := alAt(alHead(ms), 0)
		if alHas(mmap, mn) {
			return alCons(nil, alCat("Trait error: method ", mn, " is declared by traits ", alGet(mmap, mn), " and ", tn))
		} else {
			return xanT18bRegMethods(alTail(ms), tn, alPut(mmap, mn, tn))
		}
	}
}

// Register all associated type names of trait `tn` into `amap`, rejecting cross-trait clashes.
// local
func xanT18bRegAssocs(ks any, tn string, amap any) any {
	if (ks == nil) {
		return alCons(true, amap)
	} else {
		an := alHead(ks)
		if alHas(amap, an) {
			return alCons(nil, alCat("Trait error: associated type ", an, " is declared by traits ", alGet(amap, an), " and ", tn))
		} else {
			return xanT18bRegAssocs(alTail(ks), tn, alPut(amap, an, tn))
		}
	}
}

// Validate one `(trait ...)` form: checks Rule 2 on every trait and registers effect-parameterized traits in `st`.
// Context `st` = `#(etraits mmap insts pimpls gens other-impls assocs sigs)`.
// local
func xanT18bAddTrait(f any, st any) any {
	hdr := alHead(alTail(f))
	tn := stringDowncase(alStr(alHead(hdr)))
	return xanLetOk(
		(sp(xanT18bSplitTraitHdr(alTail(hdr), tn, nil, nil, map[any]any{})))(body(xanT18bTraitBody(alTail(alTail(f)), map[any]any{}, nil, nil))),
		func() any {
			tps := alHead(sp)
			eps := alTail(sp)
			assocs := alAt(body, 0)
			methods := alAt(body, 1)
			supers := alAt(body, 2)
			return xanLetOk(
				(_me(xanT18bChkMethodEffs(methods, eps, tn)))(),
				func() any {
					if (eps == nil) {
						return alCons(true, st)
					} else if (tps == nil) {
						return alCons(nil, alCat("Trait error: trait ", tn, " needs at least one type parameter"))
					} else {
						tpStrs := xanT18bStrs(tps)
						return xanLetOk(
							(_dup(func() any { if alHas(alAt(st, 0), tn) { return alCons(nil, alCat("Trait error: duplicate trait ", tn)) }; return alCons(true, nil) }()))(
								_ms(xanT18bChkMethods(methods, tpStrs, assocs, tn)),
								vm(xanT18bBuildVarmap(eps, xanT18bPolMethods(methods, eps, map[any]any{}), tn, map[any]any{})),
								mm2(xanT18bRegMethods(methods, tn, alAt(st, 1))),
								am2(xanT18bRegAssocs(mapKeys(assocs), tn, alAt(st, 6))),
							),
							func() any {
								trec := []any{tn, tpStrs, eps, vm, assocs, methods, supers}
								return alCons(true, []any{
									alPut(alAt(st, 0), tn, trec),
									mm2,
									alAt(st, 2),
									alAt(st, 3),
									alAt(st, 4),
									alAt(st, 5),
									am2,
									alAt(st, 7),
								})
							}(),
						)
					}
				}(),
			)
		}(),
	)
}

// Collect all traits in `forms`, validating Rule 2 on every trait and indexing effect-parameterized traits.
// local
func xanT18bCollectTraits(forms any, st any) any {
	if (forms == nil) {
		return alCons(true, st)
	} else if (pairp(alHead(forms)) &&
		alEq(alHead(alHead(forms)), alSym("trait")) &&
		alTruthy(xanProperListP(alHead(forms))) &&
		pairp(alTail(alHead(forms))) &&
		pairp(alHead(alTail(alHead(forms)))) &&
		symbolp(alHead(alHead(alTail(alHead(forms)))))) {
		return xanLetOk((st2(xanT18bAddTrait(alHead(forms), st)))(), xanT18bCollectTraits(alTail(forms), st2))
	} else {
		return xanT18bCollectTraits(alTail(forms), st)
	}
}

// Reject shorthand `(a Trait)` constraints when `Trait` is an effect-parameterized trait (Section 3.2 rule 10).
// local
func xanT18bChkShorthandList(ps any, etraits any, ctx string) any {
	if (!pairp(ps)) {
		return alCons(true, nil)
	} else if alEq(alHead(ps), alSym(":where")) {
		return alCons(true, nil)
	} else if (pairp(alHead(ps)) &&
		alTruthy(xanProperListP(alHead(ps))) &&
		(xanProperListLen(alHead(ps)) >= 2) &&
		symbolp(alHead(alHead(ps)))) {
		bad := xanT18bFirstEtrait(alTail(alHead(ps)), etraits)
		if (!(bad == nil)) {
			return alCons(nil, alCat("Type error: constraint (", alStr(alHead(alHead(ps))), " ", bad, ") in ", ctx, " must give the effect arguments of trait ", bad, "; write :where (", bad, " ", alStr(alHead(alHead(ps))), " !e)"))
		} else {
			return xanT18bChkShorthandList(alTail(ps), etraits, ctx)
		}
	} else {
		return xanT18bChkShorthandList(alTail(ps), etraits, ctx)
	}
}

// First symbol in `ts` naming an effect-parameterized trait in `etraits`, or nil.
// local
func xanT18bFirstEtrait(ts any, etraits any) any {
	if (!pairp(ts)) {
		return nil
	} else if (symbolp(alHead(ts)) && alHas(etraits, stringDowncase(alStr(alHead(ts))))) {
		return stringDowncase(alStr(alHead(ts)))
	} else {
		return xanT18bFirstEtrait(alTail(ts), etraits)
	}
}

// Check every constrained generic and parameterized impl header in `forms` against Rule 10 shorthand.
// local
func xanT18bChkAllShorthand(forms any, etraits any) any {
	if (forms == nil) {
		return alCons(true, nil)
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			alTruthy(xanDefHeadP(alHead(f))) &&
			pairp(alTail(f)) &&
			pairp(alHead(alTail(f))) &&
			alTruthy(xanProperListP(alHead(alTail(f))))) {
			return xanLetOk(
				_r(
					xanT18bChkShorthandList(
						alTail(alHead(alTail(f))),
						etraits,
						stringDowncase(alStr(alHead(alHead(alTail(f))))),
					),
				)(),
				xanT18bChkAllShorthand(alTail(forms), etraits),
			)
		} else if (alTruthy(xanT15PimplP(f)) && pairp(alHead(alTail(f)))) {
			return xanLetOk(
				(_r(
					xanT18bChkShorthandList(
						alHead(alTail(f)),
						etraits,
						alCat("impl of ", stringDowncase(alStr(alHead(nth(2, f))))),
					),
				))(),
				xanT18bChkAllShorthand(alTail(forms), etraits),
			)
		} else {
			return xanT18bChkAllShorthand(alTail(forms), etraits)
		}
	}
}

// Split impl head args `(T1 ... Tn [E1 ... Ek])` into `(cons types effs)` given `n` type params and `m` effect params.
// local
func xanT18bSplitImplArgs(raw any, n int64, m int64, tn string) any {
	lenR := xanProperListLen(raw)
	if (lenR < n) {
		return alCons(nil, alCat("Type error: trait ", tn, " expects ", alStr(n), " type arguments, got ", alStr(lenR)))
	} else if (lenR > alWrap((n + m))) {
		return alCons(nil, alCat("Impl error: too many effect arguments for trait ", tn, " (expected at most ", alStr(m), ")"))
	} else {
		tys := xanT15Taken(raw, n)
		effs := xanT15Dropn(raw, n)
		if (!alTruthy(xanT18bEffArgListP(effs))) {
			return alCons(nil, alCat("Impl error: invalid effect argument in impl of trait ", tn))
		} else {
			return alCons(true, alCons(tys, xanT18bPadEffs(effs, m)))
		}
	}
}

// Pad an effect argument list to length `m` with `nil` (`!pure`).
// local
func xanT18bPadEffs(es any, m int64) any {
	if (m <= 0) {
		return nil
	} else if pairp(es) {
		return alCons(alHead(es), xanT18bPadEffs(alTail(es), alWrap((m - 1))))
	} else {
		return alCons(nil, xanT18bPadEffs(nil, alWrap((m - 1))))
	}
}

// Normalize a list of effect args under `em` and allowed `eps`, failing if any effect var is disallowed.
// local
func xanT18bNormEffList(es any, em any, eps any, acc any) any {
	if (es == nil) {
		return alCons(true, reverse(acc))
	} else {
		r := xanT18bEffNorm(alHead(es), em, eps)
		if (alHead(r) == nil) {
			return r
		} else {
			return xanT18bNormEffList(alTail(es), em, eps, alCons(alTail(r), acc))
		}
	}
}

// Extract the declared effect clause from an impl member `def` form, returning `(cons ok norm-eff)`.
// local
func xanT18bDefEff(d any, em any, eps any) any {
	rest0 := alTail(alTail(alTail(d)))
	rest1 := func() any { if (pairp(rest0) && alTruthy(xanArrowSymP(alHead(rest0))) && pairp(alTail(rest0))) { return alTail(alTail(rest0)) }; return rest0 }()
	rawEff := func() any { if (pairp(rest1) && alTruthy(xanT18bMethodCapP(alHead(rest1))) && pairp(alTail(rest1))) { return alHead(rest1) }; return nil }()
	return xanT18bEffNorm(rawEff, em, eps)
}

// Check that every impl method's declared effect clause matches `norm(sigma(trait_method_eff))` (Rule 8).
// local
func xanT18bChkImplEffs(ms any, defs any, em any, eps any, tn string, ty string) any {
	if (ms == nil) {
		return alCons(true, nil)
	} else {
		m := alHead(ms)
		mn := alAt(m, 0)
		d := alMapGetOr(defs, mn, nil)
		if (d == nil) {
			return xanT18bChkImplEffs(alTail(ms), defs, em, eps, tn, ty)
		} else {
			exp := xanT18bEffNorm(alAt(m, 3), em, eps)
			got := xanT18bDefEff(d, em, eps)
			if ((alHead(exp) == nil) || (alHead(got) == nil) || (!(alEqual(alTail(exp), alTail(got))))) {
				return alCons(nil, alCat("Impl error: method ", mn, " of trait ", tn, " for ", ty, " declares effects that differ from the trait"))
			} else {
				return xanT18bChkImplEffs(alTail(ms), defs, em, eps, tn, ty)
			}
		}
	}
}

// Find the first impure `(ep . eff)` binding of a concrete instance (or method with concrete cap), or nil if all pure.
// local
func xanT18bImpureInfo(tr any, ty string, normEffs any) any {
	hit := xanT18bFirstImpureEp(alAt(tr, 2), normEffs)
	if (!(hit == nil)) {
		return []any{alAt(tr, 0), ty, alHead(hit), xanT18bEffFmt(alTail(hit))}
	} else {
		mhit := xanT18bFirstImpureMethod(alAt(tr, 5), xanT15ZipMap(alAt(tr, 2), normEffs, map[any]any{}))
		if (mhit == nil) {
			return nil
		} else {
			return []any{alAt(tr, 0), ty, alHead(alAt(tr, 2)), xanT18bEffFmt(mhit)}
		}
	}
}

// First `(ep . eff)` pair where `eff` is non-empty, or nil.
// local
func xanT18bFirstImpureEp(eps any, effs any) any {
	if ((eps == nil) || (effs == nil)) {
		return nil
	} else if (!(alHead(effs) == nil)) {
		return alCons(alHead(eps), alHead(effs))
	} else {
		return xanT18bFirstImpureEp(alTail(eps), alTail(effs))
	}
}

// First method whose normalized substituted effect is non-empty, or nil.
// local
func xanT18bFirstImpureMethod(ms any, em any) any {
	if (ms == nil) {
		return nil
	} else {
		r := xanT18bEffNorm(alAt(alHead(ms), 3), em, nil)
		if (alTruthy(alHead(r)) && (!(alTail(r) == nil))) {
			return alTail(r)
		} else {
			return xanT18bFirstImpureMethod(alTail(ms), em)
		}
	}
}

// Format a concrete type tuple as space-separated canonical keys.
// local
func xanT18bTupleText(tup any) string {
	if (tup == nil) {
		return ""
	} else if (alTail(tup) == nil) {
		return formatSexp(alHead(tup))
	} else {
		return alCat(formatSexp(alHead(tup)), " ", xanT18bTupleText(alTail(tup)))
	}
}

// Substitute effect map `em` (`"!e" -> norm-cap-list`) inside `(fn (...) R eff)` annotations of type `ty`.
// local
func xanT18bSubstEffTy(ty any, em any) any {
	if (!pairp(ty)) {
		return ty
	} else if alEq(alHead(ty), alSym("quote")) {
		return ty
	} else if ((alTruthy(xanT18bIs(alHead(ty), "fn")) || alTruthy(xanT18bIs(alHead(ty), "function"))) &&
		alTruthy(xanProperListP(ty)) &&
		(xanProperListLen(ty) == 4)) {
		ps := xanT18bSubstEffTyList(alHead(alTail(ty)), em)
		rt := xanT18bSubstEffTy(nth(2, ty), em)
		nr := xanT18bEffNorm(nth(3, ty), em, nil)
		ne := func() any { if alTruthy(alHead(nr)) { return func() any { if (alTail(nr) == nil) { return alSym("!pure") }; return xanT18bEffToAst(alTail(nr)) }() }; return nth(3, ty) }()
		return []any{alHead(ty), ps, rt, ne}
	} else {
		return alCons(xanT18bSubstEffTy(alHead(ty), em), xanT18bSubstEffTyList(alTail(ty), em))
	}
}

// Apply `xan-t18b-subst-eff-ty` across a list of types.
// local
func xanT18bSubstEffTyList(xs any, em any) any {
	if (!pairp(xs)) {
		return xs
	} else {
		return alCons(xanT18bSubstEffTy(alHead(xs), em), xanT18bSubstEffTyList(alTail(xs), em))
	}
}

// Substitute type bindings `bm` and effect bindings `em` in def `d`, updating its capability clause cleanly.
// local
func xanT18bSubstDef(d any, bm any, em any) any {
	d1 := xanT15MapAnnots(
		d,
		func(ty any) any {
			return xanT18bSubstEffTy(xanT15Tsubst(ty, bm), em)
		},
	)
	rest0 := alTail(alTail(alTail(d1)))
	hasRet := alAnd(
		pairp(rest0),
		func() any {
			return alAnd(xanArrowSymP(alHead(rest0)), func() any { return pairp(alTail(rest0)) })
		},
	)
	rest1 := func() any { if alTruthy(hasRet) { return alTail(alTail(rest0)) }; return rest0 }()
	hasCap := alAnd(
		pairp(rest1),
		func() any {
			return alAnd(xanT18bMethodCapP(alHead(rest1)), func() any { return pairp(alTail(rest1)) })
		},
	)
	body := func() any { if alTruthy(hasCap) { return alTail(rest1) }; return rest1 }()
	nr := func() any { if alTruthy(hasCap) { return xanT18bEffNorm(alHead(rest1), em, nil) }; return alCons(true, nil) }()
	ncap := func() any { if (alTruthy(hasCap) && alTruthy(alHead(nr)) && (!(alTail(nr) == nil))) { return xanT18bEffToAst(alTail(nr)) }; return nil }()
	tail1 := func() any { if (ncap == nil) { return body }; return alCons(ncap, body) }()
	tail2 := func() any { if alTruthy(hasRet) { return alCons(alHead(rest0), alCons(alHead(alTail(rest0)), tail1)) }; return tail1 }()
	return alCons(alHead(d1), alCons(alHead(alTail(d1)), alCons(nth(2, d1), tail2)))
}

// Split impl member forms into `#(defs binds)`.
// local
func xanT18bImplMembers(ms any, defs any, binds any, tn string) any {
	if (!pairp(ms)) {
		return alCons(true, []any{defs, binds})
	} else if (pairp(alHead(ms)) &&
		alTruthy(xanDefHeadP(alHead(alHead(ms)))) &&
		pairp(alTail(alHead(ms))) &&
		symbolp(alHead(alTail(alHead(ms))))) {
		mn := stringDowncase(alStr(alHead(alTail(alHead(ms)))))
		if alHas(defs, mn) {
			return alCons(nil, alCat("Impl error: method ", mn, " defined twice in an impl of ", tn))
		} else {
			return xanT18bImplMembers(alTail(ms), alPut(defs, mn, alHead(ms)), binds, tn)
		}
	} else if (pairp(alHead(ms)) &&
		alTruthy(xanT18bIs(alHead(alHead(ms)), ":type")) &&
		(xanProperListLen(alHead(ms)) == 3) &&
		symbolp(alHead(alTail(alHead(ms))))) {
		an := alStr(alHead(alTail(alHead(ms))))
		if alHas(binds, an) {
			return alCons(nil, alCat("Impl error: associated type ", an, " bound twice in an impl of ", tn))
		} else {
			return xanT18bImplMembers(alTail(ms), defs, alPut(binds, an, nth(2, alHead(ms))), tn)
		}
	} else {
		return alCons(nil, alCat("Impl error: malformed impl member in an impl of ", tn))
	}
}

// Check impl completeness: all methods defined or defaulted, no unknown methods, all associated types bound.
// local
func xanT18bChkImplComplete(tr any, defs any, binds any, what string) any {
	miss := xanT18bMissingMethod(alAt(tr, 5), defs)
	unk := xanT18bUnknownKey(mapKeys(defs), xanT18bMset(alAt(tr, 5), map[any]any{}))
	unb := xanT18bUnknownKey(mapKeys(alAt(tr, 4)), binds)
	stray := xanT18bUnknownKey(mapKeys(binds), alAt(tr, 4))
	if (!(miss == nil)) {
		return alCons(nil, alCat("Impl error: impl of trait ", alAt(tr, 0), " for ", what, " does not define method ", miss))
	} else if (!(unk == nil)) {
		return alCons(nil, alCat("Impl error: ", unk, " is not a method of trait ", alAt(tr, 0)))
	} else if (!(unb == nil)) {
		return alCons(nil, alCat("Impl error: impl of trait ", alAt(tr, 0), " for ", what, " does not bind associated type ", unb))
	} else if (!(stray == nil)) {
		return alCons(nil, alCat("Impl error: ", stray, " is not an associated type of trait ", alAt(tr, 0)))
	} else {
		return alCons(true, nil)
	}
}

// First method with neither an impl def nor a default body.
// local
func xanT18bMissingMethod(ms any, defs any) any {
	if (ms == nil) {
		return nil
	} else if (alHas(defs, alAt(alHead(ms), 0)) || (!(alAt(alHead(ms), 5) == nil))) {
		return xanT18bMissingMethod(alTail(ms), defs)
	} else {
		return alAt(alHead(ms), 0)
	}
}

// Method names as a lookup map.
// local
func xanT18bMset(ms any, acc any) any {
	if (ms == nil) {
		return acc
	} else {
		return xanT18bMset(alTail(ms), alPut(acc, alAt(alHead(ms), 0), true))
	}
}

// First key in `ks` absent from map `m`.
// local
func xanT18bUnknownKey(ks any, m any) any {
	if (ks == nil) {
		return nil
	} else if alHas(m, alHead(ks)) {
		return xanT18bUnknownKey(alTail(ks), m)
	} else {
		return alHead(ks)
	}
}

// Parse and register one concrete impl of an effect-parameterized trait.
// local
func xanT18bAddCimpl(f any, st any) any {
	head := alHead(alTail(f))
	tn := stringDowncase(alStr(alHead(head)))
	tr := alGet(alAt(st, 0), tn)
	return xanLetOk(
		(sp(
			xanT18bSplitImplArgs(
				alTail(head),
				xanProperListLen(alAt(tr, 1)),
				xanProperListLen(alAt(tr, 2)),
				tn,
			),
		))(),
		func() any {
			tup := alHead(sp)
			effRaw := alTail(sp)
			ty := xanT18bTupleText(tup)
			ev := xanT18bFirstEvar(effRaw)
			if (!(ev == nil)) {
				return alCons(nil, alCat("Impl error: concrete impl of trait ", tn, " for ", ty, " cannot use effect variable ", ev))
			} else {
				return xanLetOk(
					(ne(xanT18bNormEffList(effRaw, map[any]any{}, nil, nil)))(
						mb(xanT18bImplMembers(alTail(alTail(f)), map[any]any{}, map[any]any{}, tn)),
						_c(xanT18bChkImplComplete(tr, alAt(mb, 0), alAt(mb, 1), ty)),
						_e(
							xanT18bChkImplEffs(
								alAt(tr, 5),
								alAt(mb, 0),
								xanT15ZipMap(alAt(tr, 2), ne, map[any]any{}),
								nil,
								tn,
								ty,
							),
						),
					),
					func() any {
						imp := xanT18bImpureInfo(tr, ty, ne)
						inst := []any{tn, tup, ne, alAt(mb, 0), alAt(mb, 1), alSym("concrete"), (imp == nil), imp}
						return alCons(true, []any{
							alAt(st, 0),
							alAt(st, 1),
							alPut(alAt(st, 2), tn, xanAppendFast(alMapGetOr(alAt(st, 2), tn, nil), []any{inst})),
							alAt(st, 3),
							alAt(st, 4),
							alAt(st, 5),
							alAt(st, 6),
							alAt(st, 7),
						})
					}(),
				)
			}
		}(),
	)
}

// Split a parameterized impl parameter list `(iparam ... [:where c ...])` into `#(tdecls ieps wcs)`.
// local
func xanT18bParsePimplHdr(ps any, tdecls any, ieps any) any {
	if (!pairp(ps)) {
		return alCons(true, []any{reverse(tdecls), reverse(ieps), nil})
	} else if alEq(alHead(ps), alSym(":where")) {
		if (alTail(ps) == nil) {
			return alCons(nil, "Type error: :where needs at least one constraint")
		} else {
			return alCons(true, []any{reverse(tdecls), reverse(ieps), alTail(ps)})
		}
	} else if alTruthy(xanSymBangP(alHead(ps))) {
		if alTruthy(xanEffVarP(alHead(ps))) {
			return xanT18bParsePimplHdr(alTail(ps), tdecls, alCons(stringDowncase(alStr(alHead(ps))), ieps))
		} else {
			return alCons(nil, alCat("Impl error: invalid effect parameter ", stringDowncase(alStr(alHead(ps)))))
		}
	} else if pairp(alHead(ps)) {
		return xanT18bParsePimplHdr(alTail(ps), alCons(xanT18bStrs(alHead(ps)), tdecls), ieps)
	} else {
		return xanT18bParsePimplHdr(alTail(ps), alCons([]any{alStr(alHead(ps))}, tdecls), ieps)
	}
}

// First impl effect parameter in `ieps` not occurring in effect position of any `:where` constraint in `wcs`.
// local
func xanT18bUndeterminedIep(ieps any, wcs any, etraits any) any {
	if (ieps == nil) {
		return nil
	} else if alTruthy(xanT18bIepInWhereP(alHead(ieps), wcs, etraits)) {
		return xanT18bUndeterminedIep(alTail(ieps), wcs, etraits)
	} else {
		return alHead(ieps)
	}
}

// True when effect var `ep` appears in the effect argument position of at least one trait constraint in `wcs`.
// local
func xanT18bIepInWhereP(ep string, wcs any, etraits any) bool {
	if (!pairp(wcs)) {
		return nil
	} else {
		c := alHead(wcs)
		if (pairp(c) && symbolp(alHead(c)) && alHas(etraits, stringDowncase(alStr(alHead(c))))) {
			tr := alGet(etraits, stringDowncase(alStr(alHead(c))))
			ea := xanT15Dropn(alTail(c), xanProperListLen(alAt(tr, 1)))
			if alTruthy(xanT18bEffMentionsP(ea, ep)) {
				return true
			} else {
				return xanT18bIepInWhereP(ep, alTail(wcs), etraits)
			}
		} else {
			return xanT18bIepInWhereP(ep, alTail(wcs), etraits)
		}
	}
}

// True when effect var string `ep` occurs inside effect list/atom `e`.
// local
func xanT18bEffMentionsP(e any, ep string) bool {
	if (e == nil) {
		return nil
	} else if symbolp(e) {
		return alEqual(stringDowncase(alStr(e)), ep)
	} else if pairp(e) {
		return (alTruthy(xanT18bEffMentionsP(alHead(e), ep)) || alTruthy(xanT18bEffMentionsP(alTail(e), ep)))
	} else {
		return nil
	}
}

// Parse and register one parameterized impl of an effect-parameterized trait.
// local
func xanT18bAddPimpl(f any, st any) any {
	head := nth(2, f)
	tn := stringDowncase(alStr(alHead(head)))
	tr := alGet(alAt(st, 0), tn)
	return xanLetOk(
		(ph(xanT18bParsePimplHdr(alHead(alTail(f)), nil, nil)))(
			sp(
				xanT18bSplitImplArgs(
					alTail(head),
					xanProperListLen(alAt(tr, 1)),
					xanProperListLen(alAt(tr, 2)),
					tn,
				),
			),
			mb(xanT18bImplMembers(xanT15Dropn(f, 3), map[any]any{}, map[any]any{}, tn)),
		),
		func() any {
			tdecls := alAt(ph, 0)
			ieps := alAt(ph, 1)
			wcs := alAt(ph, 2)
			pats := alHead(sp)
			peffs := alTail(sp)
			undet := xanT18bUndeterminedIep(ieps, wcs, alAt(st, 0))
			if (!(undet == nil)) {
				return alCons(nil, alCat("Impl error: effect parameter ", undet, " of impl of trait ", tn, " is not determined by a :where constraint"))
			} else {
				return xanLetOk(
					(ne(xanT18bNormEffList(peffs, map[any]any{}, ieps, nil)))(
						_c(xanT18bChkImplComplete(tr, alAt(mb, 0), alAt(mb, 1), xanT18bTupleText(pats))),
						_e(
							xanT18bChkImplEffs(
								alAt(tr, 5),
								alAt(mb, 0),
								xanT15ZipMap(alAt(tr, 2), ne, map[any]any{}),
								ieps,
								tn,
								xanT18bTupleText(pats),
							),
						),
					),
					func() any {
						pi := []any{tn, tdecls, ieps, wcs, pats, peffs, alAt(mb, 0), alAt(mb, 1)}
						return alCons(true, []any{
							alAt(st, 0),
							alAt(st, 1),
							alAt(st, 2),
							alPut(alAt(st, 3), tn, alCons(pi, alMapGetOr(alAt(st, 3), tn, nil))),
							alAt(st, 4),
							alAt(st, 5),
							alAt(st, 6),
							alAt(st, 7),
						})
					}(),
				)
			}
		}(),
	)
}

// True when `f` is an `(impl ...)` targeting a trait in `etraits`.
// local
func xanT18bImplOfEtraitP(f any, etraits any) bool {
	return (pairp(f) &&
		alEq(alHead(f), alSym("impl")) &&
		alTruthy(xanProperListP(f)) &&
		(xanProperListLen(f) >= 2) &&
		alTruthy(func() any {
			h := func() any { if alTruthy(xanT15PimplP(f)) { return nth(2, f) }; return alHead(alTail(f)) }()
			return (pairp(h) && symbolp(alHead(h)) && alHas(etraits, stringDowncase(alStr(alHead(h)))))
		}()))
}

// Collect all impls of effect-parameterized traits and index non-effect concrete impls for mixed constraints.
// local
func xanT18bCollectImpls(forms any, st any) any {
	if (forms == nil) {
		return alCons(true, st)
	} else if alTruthy(xanT18bImplOfEtraitP(alHead(forms), alAt(st, 0))) {
		return xanLetOk(
			(st2(func() any { if alTruthy(xanT15PimplP(alHead(forms))) { return xanT18bAddPimpl(alHead(forms), st) }; return xanT18bAddCimpl(alHead(forms), st) }()))(),
			xanT18bCollectImpls(alTail(forms), st2),
		)
	} else if (pairp(alHead(forms)) &&
		alEq(alHead(alHead(forms)), alSym("impl")) &&
		alTruthy(xanProperListP(alHead(forms))) &&
		(!alTruthy(xanT15PimplP(alHead(forms)))) &&
		pairp(alHead(alTail(alHead(forms)))) &&
		symbolp(alHead(alHead(alTail(alHead(forms))))) &&
		pairp(alTail(alHead(alTail(alHead(forms)))))) {
		h := alHead(alTail(alHead(forms)))
		tn := stringDowncase(alStr(alHead(h)))
		k := formatSexp(alTail(h))
		return xanT18bCollectImpls(
			alTail(forms),
			[]any{
				alAt(st, 0),
				alAt(st, 1),
				alAt(st, 2),
				alAt(st, 3),
				alAt(st, 4),
				alPut(alAt(st, 5), tn, alCons(k, alMapGetOr(alAt(st, 5), tn, nil))),
				alAt(st, 6),
				alAt(st, 7),
			},
		)
	} else {
		return xanT18bCollectImpls(alTail(forms), st)
	}
}

// First elements of a list of lists.
// local
func xanT18bMapCar(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else {
		return alCons(alHead(alHead(xs)), xanT18bMapCar(alTail(xs)))
	}
}

// Two impl target patterns unify (ignoring effect arguments, per Rule 11).
// local
func xanT18bUnifyPos(p any, q any, vp any, vq any) bool {
	if (symbolp(p) && (!(p == nil)) && (!(member(alStr(p), vp) == nil))) {
		return true
	} else if (symbolp(q) && (!(q == nil)) && (!(member(alStr(q), vq) == nil))) {
		return true
	} else if (pairp(p) &&
		pairp(q) &&
		alEq(alHead(p), alHead(q)) &&
		(xanProperListLen(p) == xanProperListLen(q))) {
		return xanT18bUnifyList(alTail(p), alTail(q), vp, vq)
	} else {
		return alEqual(formatSexp(p), formatSexp(q))
	}
}

// Apply `xan-t18b-unify-pos` across equal-length pattern lists.
// local
func xanT18bUnifyList(ps any, qs any, vp any, vq any) bool {
	if (!pairp(ps)) {
		return true
	} else if alTruthy(xanT18bUnifyPos(alHead(ps), alHead(qs), vp, vq)) {
		return xanT18bUnifyList(alTail(ps), alTail(qs), vp, vq)
	} else {
		return nil
	}
}

// Coherence check (Rule 11): no two impls of one effect trait may have unifying target tuples (effects excluded).
// local
func xanT18bChkOverlap(tns any, st any) any {
	if (tns == nil) {
		return alCons(true, nil)
	} else {
		tn := alHead(tns)
		cPats := xanT18bInstPats(alMapGetOr(alAt(st, 2), tn, nil), nil)
		pPats := xanT18bPimplPats(alMapGetOr(alAt(st, 3), tn, nil), nil)
		bad := xanT18bFirstOverlap(xanAppendFast(cPats, pPats))
		if (bad == nil) {
			return xanT18bChkOverlap(alTail(tns), st)
		} else {
			return alCons(nil, alCat("Impl error: overlapping impls of trait ", tn, " for ", bad))
		}
	}
}

// Extract `(tuple . nil)` pairs for concrete instances.
// local
func xanT18bInstPats(is any, acc any) any {
	if (is == nil) {
		return acc
	} else if alEq(alAt(alHead(is), 5), alSym("concrete")) {
		return xanT18bInstPats(alTail(is), alCons(alCons(alAt(alHead(is), 1), nil), acc))
	} else {
		return xanT18bInstPats(alTail(is), acc)
	}
}

// Extract `(pats . vars)` pairs for parameterized impls.
// local
func xanT18bPimplPats(pis any, acc any) any {
	if (pis == nil) {
		return acc
	} else {
		return xanT18bPimplPats(
			alTail(pis),
			alCons(alCons(alAt(alHead(pis), 4), xanT18bMapCar(alAt(alHead(pis), 1))), acc),
		)
	}
}

// First overlapping pair of `(pats . vars)` entries, formatted as `(<t1>) and (<t2>)`.
// local
func xanT18bFirstOverlap(pats any) any {
	if (pats == nil) {
		return nil
	} else {
		hit := xanT18bOverlapWith(alHead(pats), alTail(pats))
		if (hit == nil) {
			return xanT18bFirstOverlap(alTail(pats))
		} else {
			return hit
		}
	}
}

// Check one pattern against all later patterns.
// local
func xanT18bOverlapWith(p any, qs any) any {
	if (qs == nil) {
		return nil
	} else if alTruthy(xanT18bUnifyList(alHead(p), alHead(alHead(qs)), alTail(p), alTail(alHead(qs)))) {
		return alCat("(", xanT18bTupleText(alHead(p)), ") and (", xanT18bTupleText(alHead(alHead(qs))), ")")
	} else {
		return xanT18bOverlapWith(p, alTail(qs))
	}
}

// Look up an instance of effect trait `tn` at exact concrete type tuple `tup`, or nil.
func xanT18bFindInst(tn string, tup any, st any) any {
	return xanT18bFindInstLoop(alMapGetOr(alAt(st, 2), tn, nil), formatSexp(tup))
}

// Loop helper of `xan-t18b-find-inst`.
// local
func xanT18bFindInstLoop(is any, k string) any {
	if (is == nil) {
		return nil
	} else if alEqual(formatSexp(alAt(alHead(is), 1)), k) {
		return alHead(is)
	} else {
		return xanT18bFindInstLoop(alTail(is), k)
	}
}

// Check whether a concrete tuple `tup` satisfies plain trait `tn` in `other-impls`.
// local
func xanT18bOtherImplP(tn string, tup any, st any) bool {
	return (!(member(formatSexp(tup), alMapGetOr(alAt(st, 5), tn, nil)) == nil))
}

// True when every variable in `vars` is bound in `bm`.
// local
func xanT18bAllBound(vars any, bm any) bool {
	if (vars == nil) {
		return true
	} else if alHas(bm, alHead(vars)) {
		return xanT18bAllBound(alTail(vars), bm)
	} else {
		return nil
	}
}

// Substitute `bm` across a list of types.
// local
func xanT18bTsubstList(xs any, bm any) any {
	if (!pairp(xs)) {
		return xs
	} else {
		return alCons(xanT15Tsubst(alHead(xs), bm), xanT18bTsubstList(alTail(xs), bm))
	}
}

// Bind or variance-check effect arguments `eas` against concrete instance effects `ieffs` of trait `tr`.
// Returns `(cons ok updated-em)` or `(cons nil (vec tn ty-text ep actual-str req-str var-name))`.
// local
func xanT18bMatchEffArgs(eas any, ieffs any, eps any, varmap any, em any, iepSet any, tn string, ty string) any {
	if ((eas == nil) || (ieffs == nil) || (eps == nil)) {
		return alCons(true, em)
	} else {
		ea := alHead(eas)
		actual := alHead(ieffs)
		ep := alHead(eps)
		if (alTruthy(xanEffVarP(ea)) && (!(member(stringDowncase(alStr(ea)), iepSet) == nil))) {
			ev := stringDowncase(alStr(ea))
			u := xanT18bEffUnion(alMapGetOr(em, ev, nil), actual)
			return xanT18bMatchEffArgs(
				alTail(eas),
				alTail(ieffs),
				alTail(eps),
				varmap,
				alPut(em, ev, u),
				iepSet,
				tn,
				ty,
			)
		} else {
			nr := xanT18bEffNorm(ea, map[any]any{}, nil)
			if (alTruthy(alHead(nr)) && alTruthy(xanT18bEffCompatP(alGet(varmap, ep), actual, alTail(nr)))) {
				return xanT18bMatchEffArgs(alTail(eas), alTail(ieffs), alTail(eps), varmap, em, iepSet, tn, ty)
			} else {
				return alCons(nil, []any{
					tn,
					ty,
					ep,
					xanT18bEffFmt(actual),
					xanT18bEffFmt(func() any { if alTruthy(alHead(nr)) { return alTail(nr) }; return nil }()),
					xanT18bVarName(alGet(varmap, ep)),
				})
			}
		}
	}
}

// Check shorthand bounds `tdecls` and `:where` constraints `wcs` of a parameterized impl under `bm`, returning `(cons ok em)`.
// local
func xanT18bPimplCheckCs(wcs any, bm any, em any, ieps any, st any) any {
	if (wcs == nil) {
		return alCons(true, em)
	} else {
		c := alHead(wcs)
		if (!(pairp(c) && symbolp(alHead(c)))) {
			return alCons(nil, nil)
		} else if alHas(alAt(st, 0), stringDowncase(alStr(alHead(c)))) {
			tn2 := stringDowncase(alStr(alHead(c)))
			tr2 := alGet(alAt(st, 0), tn2)
			n2 := xanProperListLen(alAt(tr2, 1))
			m2 := xanProperListLen(alAt(tr2, 2))
			tup2 := xanT18bTsubstList(xanT15Taken(alTail(c), n2), bm)
			ea2 := xanT18bPadEffs(xanT15Dropn(alTail(c), n2), m2)
			inst2 := xanT18bFindInst(tn2, tup2, st)
			if (inst2 == nil) {
				return alCons(nil, nil)
			} else {
				mr := xanT18bMatchEffArgs(
					ea2,
					alAt(inst2, 2),
					alAt(tr2, 2),
					alAt(tr2, 3),
					em,
					ieps,
					tn2,
					xanT18bTupleText(tup2),
				)
				if (alHead(mr) == nil) {
					return alCons(nil, nil)
				} else {
					return xanT18bPimplCheckCs(alTail(wcs), bm, alTail(mr), ieps, st)
				}
			}
		} else {
			tn2 := stringDowncase(alStr(alHead(c)))
			tup2 := xanT18bTsubstList(alTail(c), bm)
			if alTruthy(xanT18bOtherImplP(tn2, tup2, st)) {
				return xanT18bPimplCheckCs(alTail(wcs), bm, em, ieps, st)
			} else {
				return alCons(nil, nil)
			}
		}
	}
}

// Check legacy single-parameter shorthand bounds in `tdecls`.
// local
func xanT18bPimplShorthandOk(tdecls any, bm any, st any) bool {
	if (tdecls == nil) {
		return true
	} else if alTruthy(xanT18bHasAllOther(alTail(alHead(tdecls)), alGet(bm, alHead(alHead(tdecls))), st)) {
		return xanT18bPimplShorthandOk(alTail(tdecls), bm, st)
	} else {
		return nil
	}
}

// True when type `ty` implements every plain trait in `trs`.
// local
func xanT18bHasAllOther(trs any, ty any, st any) bool {
	if (trs == nil) {
		return true
	} else if alTruthy(xanT18bOtherImplP(stringDowncase(alHead(trs)), []any{ty}, st)) {
		return xanT18bHasAllOther(alTail(trs), ty, st)
	} else {
		return nil
	}
}

// Try instantiating parameterized impl `pi` at concrete tuple `tup`; returns concrete instance vec or nil.
// local
func xanT18bPimplTry(pi any, tup any, st any) any {
	vars := xanT18bMapCar(alAt(pi, 1))
	m := xanT15MatchList(alAt(pi, 4), tup, vars, map[any]any{}, map[any]any{})
	if ((alHead(m) == nil) ||
		(!(alTruthy(xanT18bAllBound(vars, alTail(m))))) ||
		(!(alTruthy(xanT18bPimplShorthandOk(alAt(pi, 1), alTail(m), st))))) {
		return nil
	} else {
		cr := xanT18bPimplCheckCs(alAt(pi, 3), alTail(m), map[any]any{}, alAt(pi, 2), st)
		if (alHead(cr) == nil) {
			return nil
		} else {
			em := alTail(cr)
			nr := xanT18bNormEffList(alAt(pi, 5), em, nil, nil)
			if (alHead(nr) == nil) {
				return nil
			} else {
				tr := alGet(alAt(st, 0), alAt(pi, 0))
				ty := xanT18bTupleText(tup)
				sdefs := xanT18bSubstDefs(mapKeys(alAt(pi, 6)), alAt(pi, 6), alTail(m), em, map[any]any{})
				sbinds := xanT18bSubstBinds(mapKeys(alAt(pi, 7)), alAt(pi, 7), alTail(m), map[any]any{})
				imp := xanT18bImpureInfo(tr, ty, alTail(nr))
				return []any{alAt(pi, 0), tup, alTail(nr), sdefs, sbinds, alSym("param"), (imp == nil), imp}
			}
		}
	}
}

// Substitute type bindings `bm` and effect bindings `em` into every member def map entry.
// local
func xanT18bSubstDefs(ks any, defs any, bm any, em any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xanT18bSubstDefs(
			alTail(ks),
			defs,
			bm,
			em,
			alPut(acc, alHead(ks), xanT18bSubstDef(alGet(defs, alHead(ks)), bm, em)),
		)
	}
}

// Substitute type bindings `bm` into associated-type binding map entries.
// local
func xanT18bSubstBinds(ks any, binds any, bm any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xanT18bSubstBinds(
			alTail(ks),
			binds,
			bm,
			alPut(acc, alHead(ks), xanT15Tsubst(alGet(binds, alHead(ks)), bm)),
		)
	}
}

// Add instance `inst` to `st` if not already present.
// local
func xanT18bAddInst(inst any, st any) any {
	if ((inst == nil) || (!(xanT18bFindInst(alAt(inst, 0), alAt(inst, 1), st) == nil))) {
		return st
	} else {
		return []any{
			alAt(st, 0),
			alAt(st, 1),
			alPut(alAt(st, 2), alAt(inst, 0), xanAppendFast(alMapGetOr(alAt(st, 2), alAt(inst, 0), nil), []any{inst})),
			alAt(st, 3),
			alAt(st, 4),
			alAt(st, 5),
			alAt(st, 6),
			alAt(st, 7),
		}
	}
}

// Collect closed type annotations from defs and impl targets as demand for parameterized impls.
// local
func xanT18bDemand(forms any, st any, acc any) any {
	if (forms == nil) {
		return xanT18bDemandInsts(mapKeys(alAt(st, 2)), st, acc)
	} else if (pairp(alHead(forms)) &&
		alTruthy(xanDefHeadP(alHead(alHead(forms)))) &&
		alTruthy(xanProperListP(alHead(forms))) &&
		(xanProperListLen(alHead(forms)) >= 4) &&
		symbolp(alHead(alTail(alHead(forms))))) {
		d := alHead(forms)
		rest0 := alTail(alTail(alTail(d)))
		rt := func() any { if (pairp(rest0) && alTruthy(xanArrowSymP(alHead(rest0))) && pairp(alTail(rest0))) { return []any{alHead(alTail(rest0))} }; return nil }()
		return xanT18bDemand(
			alTail(forms),
			st,
			xanT18bSubterms(xanAppendFast(xanT18bParamTys(nth(2, d), nil), rt), acc),
		)
	} else {
		return xanT18bDemand(alTail(forms), st, acc)
	}
}

// Add concrete instance tuple types to the demand list.
// local
func xanT18bDemandInsts(tns any, st any, acc any) any {
	if (tns == nil) {
		return acc
	} else {
		return xanT18bDemandInsts(alTail(tns), st, xanT18bDemandInstList(alGet(alAt(st, 2), alHead(tns)), acc))
	}
}

// Add each instance's tuple types to demand.
// local
func xanT18bDemandInstList(is any, acc any) any {
	if (is == nil) {
		return acc
	} else {
		return xanT18bDemandInstList(alTail(is), xanT18bSubterms(alAt(alHead(is), 1), acc))
	}
}

// Extract key-deduplicated type subterms from a type stack.
// local
func xanT18bSubterms(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else if (pairp(alHead(stk)) && alTruthy(xanProperListP(alHead(stk))) && symbolp(alHead(alHead(stk)))) {
		return xanT18bSubterms(xanAppendFast(alTail(alHead(stk)), alTail(stk)), xanT18bAddTy(alHead(stk), acc))
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		(!alTruthy(xanT15KwP(alHead(stk)))) &&
		(!alTruthy(xanSymBangP(alHead(stk))))) {
		return xanT18bSubterms(alTail(stk), xanT18bAddTy(alHead(stk), acc))
	} else {
		return xanT18bSubterms(alTail(stk), acc)
	}
}

// Add `ty` to `acc` if its key is absent.
// local
func xanT18bAddTy(ty any, acc any) any {
	if alTruthy(xanT18bTyMem(formatSexp(ty), acc)) {
		return acc
	} else {
		return alCons(ty, acc)
	}
}

// True when key `k` matches some type in `tys`.
// local
func xanT18bTyMem(k string, tys any) bool {
	if (tys == nil) {
		return nil
	} else if alEqual(formatSexp(alHead(tys)), k) {
		return true
	} else {
		return xanT18bTyMem(k, alTail(tys))
	}
}

// Run bounded fixpoint instantiation of parameterized impls against demanded types.
// local
func xanT18bInstFix(dem any, st any, fuel int64) any {
	if (fuel <= 0) {
		return st
	} else {
		st2 := xanT18bInstRound(mapKeys(alAt(st, 3)), dem, st)
		if (xanT18bInstCount(mapKeys(alAt(st2, 2)), st2, 0) == xanT18bInstCount(mapKeys(alAt(st, 2)), st, 0)) {
			return st2
		} else {
			return xanT18bInstFix(dem, st2, alWrap((fuel - 1)))
		}
	}
}

// Count total concrete instances in `st`.
// local
func xanT18bInstCount(tns any, st any, n int64) int64 {
	if (tns == nil) {
		return n
	} else {
		return xanT18bInstCount(
			alTail(tns),
			st,
			alWrap((n + xanProperListLen(alGet(alAt(st, 2), alHead(tns))))),
		)
	}
}

// One round trying every parameterized impl over matching demanded tuples.
// local
func xanT18bInstRound(tns any, dem any, st any) any {
	if (tns == nil) {
		return st
	} else {
		return xanT18bInstRound(alTail(tns), dem, xanT18bInstPimpls(alGet(alAt(st, 3), alHead(tns)), dem, st))
	}
}

// Try each parameterized impl in `pis`.
// local
func xanT18bInstPimpls(pis any, dem any, st any) any {
	if (pis == nil) {
		return st
	} else {
		return xanT18bInstPimpls(
			alTail(pis),
			dem,
			xanT18bInstTuples(
				alHead(pis),
				xanT18bPimplCands(alAt(alHead(pis), 4), xanT18bMapCar(alAt(alHead(pis), 1)), dem),
				st,
			),
		)
	}
}

// Candidate tuples for parameterized impl patterns from demanded types.
// local
func xanT18bPimplCands(pats any, vars any, dem any) any {
	if (pats == nil) {
		return []any{nil}
	} else {
		return xanT18bCross(
			xanT18bPosCands(alHead(pats), vars, dem, nil),
			xanT18bPimplCands(alTail(pats), vars, dem),
			nil,
		)
	}
}

// Demanded types matching one pattern position.
// local
func xanT18bPosCands(p any, vars any, dem any, acc any) any {
	if (dem == nil) {
		return acc
	} else if alTruthy(alHead(xanT15Match(p, alHead(dem), vars, map[any]any{}, map[any]any{}))) {
		return xanT18bPosCands(p, vars, alTail(dem), alCons(alHead(dem), acc))
	} else {
		return xanT18bPosCands(p, vars, alTail(dem), acc)
	}
}

// Bounded Cartesian product.
// local
func xanT18bCross(xs any, rest any, acc any) any {
	if ((xs == nil) || (xanProperListLen(acc) > 256)) {
		return acc
	} else {
		return xanT18bCross(alTail(xs), rest, xanAppendFast(xanT18bConsEach(alHead(xs), rest, nil), acc))
	}
}

// Prefix `x` onto each tuple in `ts`.
// local
func xanT18bConsEach(x any, ts any, acc any) any {
	if (ts == nil) {
		return acc
	} else {
		return xanT18bConsEach(x, alTail(ts), alCons(alCons(x, alHead(ts)), acc))
	}
}

// Try `pi` on every candidate tuple in `tuples`.
// local
func xanT18bInstTuples(pi any, tuples any, st any) any {
	if (tuples == nil) {
		return st
	} else {
		return xanT18bInstTuples(
			pi,
			alTail(tuples),
			xanT18bAddInst(xanT18bPimplTry(pi, alHead(tuples), st), st),
		)
	}
}

// Try serving an on-demand missing instance `(tn . tup)` from parameterized impls.
// local
func xanT18bServeNeed(need any, st any) any {
	return xanT18bServeLoop(alMapGetOr(alAt(st, 3), alHead(need), nil), alTail(need), st)
}

// Loop helper of `xan-t18b-serve-need`.
// local
func xanT18bServeLoop(pis any, tup any, st any) any {
	if (pis == nil) {
		return nil
	} else {
		i := xanT18bPimplTry(alHead(pis), tup, st)
		if (i == nil) {
			return xanT18bServeLoop(alTail(pis), tup, st)
		} else {
			return i
		}
	}
}

// Split generic header `(g ... [:where c ...])` into `#(name tvars geps cs)`.
// local
func xanT18bParseGenHdr(hdr any) any {
	g := stringDowncase(alStr(alHead(hdr)))
	sw := xanT15SplitWhere(alTail(hdr), nil)
	return xanT18bSplitGenPre(
		alHead(sw),
		g,
		nil,
		nil,
		func() any { if alEq(alTail(sw), alSym("none")) { return nil }; return alTail(sw) }(),
	)
}

// Partition generic pre-`:where` params into type vars, shorthand constraints, and effect vars.
// local
func xanT18bSplitGenPre(ps any, g string, tvs any, eps any, cs any) any {
	if (!pairp(ps)) {
		return []any{g, reverse(tvs), reverse(eps), cs}
	} else if alTruthy(xanSymBangP(alHead(ps))) {
		return xanT18bSplitGenPre(alTail(ps), g, tvs, alCons(stringDowncase(alStr(alHead(ps))), eps), cs)
	} else if (pairp(alHead(ps)) && symbolp(alHead(alHead(ps)))) {
		return xanT18bSplitGenPre(
			alTail(ps),
			g,
			alCons(alStr(alHead(alHead(ps))), tvs),
			eps,
			xanT18bShorthandCs(alTail(alHead(ps)), alHead(alHead(ps)), cs),
		)
	} else if (symbolp(alHead(ps)) && (!(alHead(ps) == nil))) {
		return xanT18bSplitGenPre(alTail(ps), g, alCons(alStr(alHead(ps)), tvs), eps, cs)
	} else {
		return xanT18bSplitGenPre(alTail(ps), g, tvs, eps, cs)
	}
}

// Expand `(a T1 T2)` into `(T1 a)` and `(T2 a)` constraints.
// local
func xanT18bShorthandCs(trs any, v any, cs any) any {
	if (!pairp(trs)) {
		return cs
	} else {
		return xanT18bShorthandCs(alTail(trs), v, alCons([]any{alHead(trs), v}, cs))
	}
}

// True when constraint list `cs` mentions at least one trait in `etraits`.
// local
func xanT18bCsUsesEtraitP(cs any, etraits any) bool {
	if (!pairp(cs)) {
		return nil
	} else if (pairp(alHead(cs)) &&
		symbolp(alHead(alHead(cs))) &&
		alHas(etraits, stringDowncase(alStr(alHead(alHead(cs)))))) {
		return true
	} else {
		return xanT18bCsUsesEtraitP(alTail(cs), etraits)
	}
}

// Validate every constraint of an effect-trait constrained generic `g`.
// local
func xanT18bChkGenCs(cs any, geps any, st any, g string) any {
	if (cs == nil) {
		return alCons(true, nil)
	} else if (!(pairp(alHead(cs)) && alTruthy(xanProperListP(alHead(cs))) && symbolp(alHead(alHead(cs))))) {
		return alCons(nil, alCat("Type error: malformed constraint in ", g))
	} else if alEq(alHead(alHead(cs)), alSym("=")) {
		if ((xanProperListLen(alHead(cs)) == 3) &&
			pairp(alHead(alTail(alHead(cs)))) &&
			symbolp(alHead(alHead(alTail(alHead(cs))))) &&
			alHas(alAt(st, 6), alStr(alHead(alHead(alTail(alHead(cs))))))) {
			return xanT18bChkGenCs(alTail(cs), geps, st, g)
		} else {
			return alCons(nil, alCat("Type error: malformed equality constraint in ", g))
		}
	} else if alHas(alAt(st, 0), stringDowncase(alStr(alHead(alHead(cs))))) {
		tn := stringDowncase(alStr(alHead(alHead(cs))))
		tr := alGet(alAt(st, 0), tn)
		n := xanProperListLen(alAt(tr, 1))
		m := xanProperListLen(alAt(tr, 2))
		argc := xanProperListLen(alTail(alHead(cs)))
		if ((argc < n) || (argc > alWrap((n + m)))) {
			return alCons(nil, alCat("Type error: trait ", tn, " expects ", alStr(n), " type arguments, got ", alStr(argc)))
		} else {
			ea := xanT15Dropn(alTail(alHead(cs)), n)
			bad := xanT18bFirstUndeclEff(ea, geps)
			if (!(bad == nil)) {
				return alCons(nil, alCat("Type error: undeclared effect variable ", bad, " in :where of ", g))
			} else {
				return xanT18bChkGenCs(alTail(cs), geps, st, g)
			}
		}
	} else {
		return xanT18bChkGenCs(alTail(cs), geps, st, g)
	}
}

// Solve a constraint list over all instances (pure and impure), returning a list of `#(tm em imp)` solutions.
// local
func xanT18bSolveCs(cs any, tvars any, geps any, sols any, st any) any {
	if ((sols == nil) || (cs == nil)) {
		return sols
	} else if (xanProperListLen(sols) > 64) {
		return sols
	} else {
		return xanT18bSolveCs(
			alTail(cs),
			tvars,
			geps,
			xanT18bSolveOne(alHead(cs), tvars, geps, sols, st, nil),
			st,
		)
	}
}

// Extend every partial solution by one constraint `c`.
// local
func xanT18bSolveOne(c any, tvars any, geps any, sols any, st any, acc any) any {
	if (sols == nil) {
		return acc
	} else {
		return xanT18bSolveOne(
			c,
			tvars,
			geps,
			alTail(sols),
			st,
			xanAppendFast(xanT18bExtSol(c, tvars, geps, alHead(sols), st), acc),
		)
	}
}

// All extensions of one partial solution `#(tm em imp)` by constraint `c`.
// local
func xanT18bExtSol(c any, tvars any, geps any, sol any, st any) any {
	tn := stringDowncase(alStr(alHead(c)))
	tm := alAt(sol, 0)
	em := alAt(sol, 1)
	imp := alAt(sol, 2)
	if alEq(alHead(c), alSym("=")) {
		a := xanT18bNormProj(xanT15Tsubst(alHead(alTail(c)), tm), st)
		b := xanT18bNormProj(xanT15Tsubst(nth(2, c), tm), st)
		if (alTruthy(alHead(a)) &&
			alTruthy(alHead(b)) &&
			alEqual(formatSexp(alTail(a)), formatSexp(alTail(b)))) {
			return []any{sol}
		} else {
			return nil
		}
	} else if alHas(alAt(st, 0), tn) {
		tr := alGet(alAt(st, 0), tn)
		n := xanProperListLen(alAt(tr, 1))
		m := xanProperListLen(alAt(tr, 2))
		targs := xanT15Taken(alTail(c), n)
		eargs := xanT18bPadEffs(xanT15Dropn(alTail(c), n), m)
		return xanT18bExtEtrait(
			tr,
			targs,
			eargs,
			tvars,
			geps,
			tm,
			em,
			imp,
			alMapGetOr(alAt(st, 2), tn, nil),
			nil,
		)
	} else {
		tup := xanT18bTsubstList(alTail(c), tm)
		if alTruthy(xanT18bOtherImplP(tn, tup, st)) {
			return []any{sol}
		} else {
			return nil
		}
	}
}

// Extend a solution over every instance of effect trait `tr` matching `targs` and `eargs`.
// local
func xanT18bExtEtrait(tr any, targs any, eargs any, tvars any, geps any, tm any, em any, imp any, is any, acc any) any {
	if (is == nil) {
		return acc
	} else {
		inst := alHead(is)
		m := xanT15MatchList(targs, alAt(inst, 1), tvars, tm, map[any]any{})
		if (alHead(m) == nil) {
			return xanT18bExtEtrait(tr, targs, eargs, tvars, geps, tm, em, imp, alTail(is), acc)
		} else {
			er := xanT18bMatchEffArgs(
				eargs,
				alAt(inst, 2),
				alAt(tr, 2),
				alAt(tr, 3),
				em,
				geps,
				alAt(tr, 0),
				xanT18bTupleText(alAt(inst, 1)),
			)
			if (alHead(er) == nil) {
				return xanT18bExtEtrait(tr, targs, eargs, tvars, geps, tm, em, imp, alTail(is), acc)
			} else {
				imp2 := func() any { if (!(imp == nil)) { return imp }; return alAt(inst, 7) }()
				return xanT18bExtEtrait(
					tr,
					targs,
					eargs,
					tvars,
					geps,
					tm,
					em,
					imp,
					alTail(is),
					alCons([]any{alTail(m), alTail(er), imp2}, acc),
				)
			}
		}
	}
}

// Normalize an associated-type projection `(Assoc T ...)` through the effect-trait instance table.
// local
func xanT18bNormProj(ty any, st any) any {
	if (!pairp(ty)) {
		return alCons(true, ty)
	} else if alEq(alHead(ty), alSym("quote")) {
		return alCons(true, ty)
	} else if (symbolp(alHead(ty)) && alHas(alAt(st, 6), alStr(alHead(ty)))) {
		an := alStr(alHead(ty))
		tn := alGet(alAt(st, 6), an)
		inst := xanT18bFindInst(tn, alTail(ty), st)
		if (inst == nil) {
			return alCons(nil, alCat("Type error: projection (", an, " ", xanT18bTupleText(alTail(ty)), ") has no impl"))
		} else {
			return alCons(true, alMapGetOr(alAt(inst, 4), an, nil))
		}
	} else {
		return alCons(true, ty)
	}
}

// Collect constrained type variables appearing in `cs`.
// local
func xanT18bCsVars(cs any, tvars any, acc any) any {
	if (cs == nil) {
		return acc
	} else {
		return xanT18bCsVars(alTail(cs), tvars, xanT18bVarsIn([]any{alHead(cs)}, tvars, acc))
	}
}

// Collect variables from `tvars` occurring in `stk`.
// local
func xanT18bVarsIn(stk any, tvars any, acc any) any {
	if (stk == nil) {
		return acc
	} else if pairp(alHead(stk)) {
		return xanT18bVarsIn(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), tvars, acc)
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		(!(member(alStr(alHead(stk)), tvars) == nil)) &&
		(member(alStr(alHead(stk)), acc) == nil)) {
		return xanT18bVarsIn(alTail(stk), tvars, alCons(alStr(alHead(stk)), acc))
	} else {
		return xanT18bVarsIn(alTail(stk), tvars, acc)
	}
}

// Deduplicate full solutions and mark each with `pure-p` (checking the generic's own substituted effect clause too).
// local
func xanT18bFinishSols(sols any, cvars any, f any, geps any, acc any, seen any) any {
	if (sols == nil) {
		return reverse(acc)
	} else {
		s := alHead(sols)
		tm := alAt(s, 0)
		em := alAt(s, 1)
		imp := alAt(s, 2)
		if (!(alTruthy(xanT18bAllBound(cvars, tm)))) {
			return xanT18bFinishSols(alTail(sols), cvars, f, geps, acc, seen)
		} else {
			k := formatSexp(xanT18bSolTuple(tm, cvars))
			if alHas(seen, k) {
				return xanT18bFinishSols(alTail(sols), cvars, f, geps, acc, seen)
			} else {
				de := xanT18bDefEff(f, em, nil)
				pureP := alAnd(
					(imp == nil),
					func() any {
						return alAnd(alHead(de), func() any { return (alTail(de) == nil) })
					},
				)
				return xanT18bFinishSols(
					alTail(sols),
					cvars,
					f,
					geps,
					alCons([]any{tm, em, pureP, imp}, acc),
					alPut(seen, k, true),
				)
			}
		}
	}
}

// Tuple of bound types for `cvars` in order.
// local
func xanT18bSolTuple(tm any, cvars any) any {
	if (cvars == nil) {
		return nil
	} else {
		return alCons(alGet(tm, alHead(cvars)), xanT18bSolTuple(tm, alTail(cvars)))
	}
}

// Collect and solve every constrained generic in `forms` whose constraints mention an effect trait.
// local
func xanT18bCollectGens(forms any, st any, gens any) any {
	if (forms == nil) {
		return alCons(true, gens)
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			alTruthy(xanDefHeadP(alHead(f))) &&
			pairp(alTail(f)) &&
			pairp(alHead(alTail(f))) &&
			alTruthy(xanProperListP(alHead(alTail(f))))) {
			gh := xanT18bParseGenHdr(alHead(alTail(f)))
			g := alAt(gh, 0)
			tvars := alAt(gh, 1)
			geps := alAt(gh, 2)
			cs := alAt(gh, 3)
			if (!(alTruthy(xanT18bCsUsesEtraitP(cs, alAt(st, 0))))) {
				return xanT18bCollectGens(alTail(forms), st, gens)
			} else {
				return xanLetOk(
					(_c(xanT18bChkGenCs(cs, geps, st, g)))(),
					func() any {
						cvars := xanT18bCsVars(cs, tvars, nil)
						raw := xanT18bSolveCs(cs, tvars, geps, []any{[]any{map[any]any{}, map[any]any{}, nil}}, st)
						sols := xanT18bFinishSols(raw, cvars, f, geps, nil, map[any]any{})
						return xanT18bCollectGens(alTail(forms), st, alPut(gens, g, []any{g, tvars, geps, cvars, cs, f, sols}))
					}(),
				)
			}
		} else {
			return xanT18bCollectGens(alTail(forms), st, gens)
		}
	}
}

// Register struct constructor (`make-S` and module-flattened `m__make-S`) and field-accessor signatures into `sigs`.
// local
func xanT18bStructSigs(f any, sigs any) any {
	hdr := alHead(alTail(f))
	isP := alAnd(pairp(hdr), func() any { return xanProperListP(hdr) })
	sn := func() any { if alTruthy(isP) { return alHead(hdr) }; return hdr }()
	rawTps := func() any { if alTruthy(isP) { return alTail(hdr) }; return nil }()
	tvs := xanT18bStructTvs(rawTps, nil)
	selfTy := func() any { if alTruthy(isP) { return hdr }; return sn }()
	fs := func() any {
		if (pairp(alTail(alTail(f))) &&
			pairp(alHead(alTail(alTail(f)))) &&
			pairp(alHead(alHead(alTail(alTail(f)))))) {
			return alHead(alTail(alTail(f)))
		} else {
			return alTail(alTail(f))
		}
	}()
	ftys := xanT18bParamTys(fs, nil)
	sstr := stringDowncase(alStr(sn))
	cut := xanT9cLastUu(sstr, 0, 0)
	ctorSig := []any{tvs, ftys, selfTy}
	s1 := alPut(sigs, alCat("make-", sstr), ctorSig)
	s2 := func() any { if (cut > 0) { return alPut(s1, alCat(alSub(sstr, 0, cut), "make-", alSub(sstr, cut, alLen(sstr))), ctorSig) }; return s1 }()
	return xanT18bStructAccSigs(sstr, tvs, selfTy, fs, s2)
}

// Extract type-variable names (excluding effect variables) from a struct header tail.
// local
func xanT18bStructTvs(ps any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else if (symbolp(alHead(ps)) && (!(alHead(ps) == nil)) && (!alTruthy(xanSymBangP(alHead(ps))))) {
		return xanT18bStructTvs(alTail(ps), alCons(alStr(alHead(ps)), acc))
	} else {
		return xanT18bStructTvs(alTail(ps), acc)
	}
}

// Register `struct-field` accessor and `struct-with-field` updater signatures for each field.
// local
func xanT18bStructAccSigs(sstr string, tvs any, selfTy any, fs any, sigs any) any {
	if (!pairp(fs)) {
		return sigs
	} else {
		fl := alHead(fs)
		if (pairp(fl) && symbolp(alHead(fl)) && pairp(alTail(fl))) {
			fn := stringDowncase(alStr(alHead(fl)))
			ft := alHead(alTail(fl))
			s1 := alPut(sigs, alCat(sstr, "-", fn), []any{tvs, []any{selfTy}, ft})
			s2 := alPut(s1, alCat(sstr, "-with-", fn), []any{tvs, []any{selfTy, ft}, selfTy})
			return xanT18bStructAccSigs(sstr, tvs, selfTy, alTail(fs), s2)
		} else {
			return xanT18bStructAccSigs(sstr, tvs, selfTy, alTail(fs), sigs)
		}
	}
}

// Collect plain def and struct constructor/accessor signatures `(tvars ptys ret)` for local type inference.
// local
func xanT18bCollectPsigs(forms any, gens any, sigs any) any {
	if (forms == nil) {
		return sigs
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			(alEq(alHead(f), alSym("struct")) || alEq(alHead(f), alSym("defstruct"))) &&
			alTruthy(xanProperListP(f)) &&
			pairp(alTail(f))) {
			return xanT18bCollectPsigs(alTail(forms), gens, xanT18bStructSigs(f, sigs))
		} else if (pairp(f) &&
			alTruthy(xanDefHeadP(alHead(f))) &&
			alTruthy(xanProperListP(f)) &&
			(xanProperListLen(f) >= 4) &&
			alTruthy(xanProperListP(nth(2, f)))) {
			hdr := alHead(alTail(f))
			nm := func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }()
			low := func() any { if symbolp(nm) { return stringDowncase(alStr(nm)) }; return "" }()
			rest0 := alTail(alTail(alTail(f)))
			rt := func() any { if (pairp(rest0) && alTruthy(xanArrowSymP(alHead(rest0))) && pairp(alTail(rest0))) { return alHead(alTail(rest0)) }; return nil }()
			return xanT18bCollectPsigs(
				alTail(forms),
				gens,
				func() any {
					if (symbolp(nm) && (!(alHas(gens, low)))) {
						return alPut(sigs, low, []any{
							func() any { if pairp(hdr) { return alAt(xanT18bParseGenHdr(hdr), 1) }; return nil }(),
							xanT18bParamTys(nth(2, f), nil),
							rt,
						})
					} else {
						return sigs
					}
				}(),
			)
		} else {
			return xanT18bCollectPsigs(alTail(forms), gens, sigs)
		}
	}
}

// True when def form `f` declares a concrete capability clause (and no contracts).
// local
func xanT18bUncontractedEffDefP(f any) bool {
	if (!(pairp(f) &&
		alTruthy(xanDefHeadP(alHead(f))) &&
		alTruthy(xanProperListP(f)) &&
		(xanProperListLen(f) >= 4))) {
		return nil
	} else {
		rest0 := alTail(alTail(alTail(f)))
		rest1 := func() any { if (pairp(rest0) && alTruthy(xanArrowSymP(alHead(rest0))) && pairp(alTail(rest0))) { return alTail(alTail(rest0)) }; return rest0 }()
		return (pairp(rest1) &&
			alTruthy(xanCapFormP(alHead(rest1))) &&
			pairp(alTail(rest1)) &&
			(!alTruthy(xanT18bHasContractP(alTail(rest1)))))
	}
}

// True when any leading clause of a def body is `requires`, `ensures`, or `decreases`.
// local
func xanT18bHasContractP(xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if (pairp(alHead(xs)) &&
		symbolp(alHead(alHead(xs))) &&
		alTruthy(func() any {
			h := stringDowncase(alStr(alHead(alHead(xs))))
			return (alEqual(h, "requires") || alEqual(h, "ensures") || alEqual(h, "decreases"))
		}())) {
		return true
	} else {
		return nil
	}
}

// Map lowercased top-level def names to their forms and seed requested targets (pure defs, contracted defs, laws, exprs).
// local
func xanT18bReachSeeds(forms any, defs any, seeds any) any {
	if (forms == nil) {
		return alCons(defs, seeds)
	} else {
		f := alHead(forms)
		if (pairp(f) && alTruthy(xanDefHeadP(alHead(f))) && pairp(alTail(f))) {
			hdr := alHead(alTail(f))
			nm := func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }()
			low := func() any { if symbolp(nm) { return stringDowncase(alStr(nm)) }; return "" }()
			defs2 := func() any { if (alLen(low) > 0) { return alPut(defs, low, f) }; return defs }()
			effOnly := xanT18bUncontractedEffDefP(f)
			return xanT18bReachSeeds(
				alTail(forms),
				defs2,
				func() any { if alTruthy(effOnly) { return seeds }; return alCons(f, seeds) }(),
			)
		} else if (pairp(f) &&
			alTruthy(member(alHead(f), []any{alSym("law"), alSym("bidi-law"), alSym("verify-theorem")}))) {
			return xanT18bReachSeeds(alTail(forms), defs, alCons(f, seeds))
		} else if (pairp(f) &&
			(!alTruthy(member(
				alHead(f),
				[]any{
					alSym("trait"),
					alSym("impl"),
					alSym("struct"),
					alSym("defstruct"),
					alSym("data"),
					alSym("type"),
					alSym("export"),
					alSym("export-c"),
					alSym("extern-c"),
				},
			)))) {
			return xanT18bReachSeeds(alTail(forms), defs, alCons(f, seeds))
		} else {
			return xanT18bReachSeeds(alTail(forms), defs, seeds)
		}
	}
}

// Compute conservative transitive call-graph closure of reachable top-level def names from `seeds`.
// local
func xanT18bReachClose(stk any, defs any, reach any) any {
	if (stk == nil) {
		return reach
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if pairp(x) {
			if alEq(alHead(x), alSym("quote")) {
				return xanT18bReachClose(rem, defs, reach)
			} else {
				return xanT18bReachClose(alCons(alHead(x), alCons(alTail(x), rem)), defs, reach)
			}
		} else if (symbolp(x) && (!(x == nil))) {
			low := stringDowncase(alStr(x))
			if (alHas(defs, low) && (!(alHas(reach, low)))) {
				return xanT18bReachClose(alCons(alGet(defs, low), rem), defs, alPut(reach, low, true))
			} else {
				return xanT18bReachClose(rem, defs, reach)
			}
		} else {
			return xanT18bReachClose(rem, defs, reach)
		}
	}
}

// Mark initial seed def names in `reach` and close over symbol references.
// local
func xanT18bComputeReach(forms any) any {
	ds := xanT18bReachSeeds(forms, map[any]any{}, nil)
	defs := alHead(ds)
	seeds := alTail(ds)
	r0 := xanT18bMarkSeedDefs(seeds, map[any]any{})
	return xanT18bReachClose(seeds, defs, r0)
}

// Mark every seed def's lowercased name in `reach`.
// local
func xanT18bMarkSeedDefs(seeds any, reach any) any {
	if (seeds == nil) {
		return reach
	} else {
		f := alHead(seeds)
		return xanT18bMarkSeedDefs(
			alTail(seeds),
			func() any {
				if (pairp(f) && alTruthy(xanDefHeadP(alHead(f))) && pairp(alTail(f))) {
					nm := func() any { if pairp(alHead(alTail(f))) { return alHead(alHead(alTail(f))) }; return alHead(alTail(f)) }()
					if symbolp(nm) {
						return alPut(reach, stringDowncase(alStr(nm)), true)
					} else {
						return reach
					}
				} else {
					return reach
				}
			}(),
		)
	}
}

// Fail closed on any `(dyn <t>)` or `(pack-dyn <t> ...)` in any requested/reachable form (Section 10.1 verify text).
// local
func xanT18bChkReachDyn(forms any, reach any, dts any) any {
	if (forms == nil) {
		return alCons(true, nil)
	} else {
		f := alHead(forms)
		if (pairp(f) && alTruthy(xanDefHeadP(alHead(f))) && pairp(alTail(f))) {
			nm := func() any { if pairp(alHead(alTail(f))) { return alHead(alHead(alTail(f))) }; return alHead(alTail(f)) }()
			low := func() any { if symbolp(nm) { return stringDowncase(alStr(nm)) }; return "" }()
			if (!(alHas(reach, low))) {
				return xanT18bChkReachDyn(alTail(forms), reach, dts)
			} else {
				hit := xanT18bFindDynWork([]any{alTail(alTail(f))}, dts)
				if (!(hit == nil)) {
					return alCons(nil, alCat("Unmodelled dyn value: (dyn ", hit, ") in defun ", low))
				} else {
					return xanT18bChkReachDyn(alTail(forms), reach, dts)
				}
			}
		} else if (pairp(f) &&
			alTruthy(member(alHead(f), []any{alSym("law"), alSym("bidi-law"), alSym("verify-theorem")})) &&
			pairp(alTail(f))) {
			hit := xanT18bFindDynWork([]any{alTail(alTail(f))}, dts)
			if (!(hit == nil)) {
				return alCons(nil, alCat("Unmodelled dyn value: (dyn ", hit, ") in law ", stringDowncase(alStr(alHead(alTail(f))))))
			} else {
				return xanT18bChkReachDyn(alTail(forms), reach, dts)
			}
		} else if (pairp(f) &&
			(!alTruthy(member(
				alHead(f),
				[]any{
					alSym("trait"),
					alSym("impl"),
					alSym("struct"),
					alSym("defstruct"),
					alSym("data"),
					alSym("type"),
					alSym("export"),
					alSym("export-c"),
					alSym("extern-c"),
				},
			)))) {
			hit := xanT18bFindDynWork([]any{f}, dts)
			if (!(hit == nil)) {
				return alCons(nil, alCat("Unmodelled dyn value: (dyn ", hit, ") in top-level"))
			} else {
				return xanT18bChkReachDyn(alTail(forms), reach, dts)
			}
		} else {
			return xanT18bChkReachDyn(alTail(forms), reach, dts)
		}
	}
}

// Lowered name of an effect-trait method at concrete tuple `tup`.
func xanT18bImplName(tn string, tup any, m string) any {
	return alSym(alCat("__xt18_impl_", xanT9cZenc(tn), "_", xanT18bComps(tup), "_", xanT9cZenc(m)))
}

// Lowered name of an effect-trait constrained generic at solution tuple `tup`.
func xanT18bGenInstName(g string, tup any) any {
	return alSym(alCat(g, "__xt18_", func() any { if (tup == nil) { return "unit" }; return xanT18bComps(tup) }()))
}

// Join z-encoded type keys of `tup` with `__`.
// local
func xanT18bComps(tup any) string {
	if (alTail(tup) == nil) {
		return xanT9cZenc(formatSexp(alHead(tup)))
	} else {
		return alCat(xanT9cZenc(formatSexp(alHead(tup))), "__", xanT18bComps(alTail(tup)))
	}
}

// Format the exact Section 3.3 alien-verify diagnostic for an impure trait instance.
// local
func xanT18bImpureErr(info any) string {
	return alCat("Impure trait instance: ", alAt(info, 0), " for ", alAt(info, 1), " binds ", alAt(info, 2), " to ", alAt(info, 3), "; only pure instances are verified")
}

// Walker success/failure records: `#(ok expr ty need)`.
// local
func xanT18bWok(e any, ty any) any {
	return []any{true, e, ty, nil}
}

// local
func xanT18bWbad(msg string, need any) any {
	return []any{nil, msg, nil, need}
}

// Resolve a trait method call to a pure monomorphic impl, failing closed with Section 3.3 text on impure instances.
// local
func xanT18bResMethod(tr any, mrec any, atys any, want any, st any) any {
	tps := alAt(tr, 1)
	ptys := xanT18bParamTys(alAt(mrec, 1), nil)
	m1 := xanT15MatchList(ptys, atys, tps, map[any]any{}, alAt(st, 6))
	m2 := func() any { if (alTruthy(alHead(m1)) && (!(want == nil)) && (!(alAt(mrec, 2) == nil))) { return xanT15Match(alAt(mrec, 2), want, tps, alTail(m1), alAt(st, 6)) }; return m1 }()
	if (alHead(m1) == nil) {
		return xanT18bWbad(
			alCat("Type error: arguments of trait method ", alAt(mrec, 0), " do not match its declared types"),
			nil,
		)
	} else if (alHead(m2) == nil) {
		return xanT18bWbad(
			alCat("Type error: result of trait method ", alAt(mrec, 0), " does not match the expected type"),
			nil,
		)
	} else if (!(alTruthy(xanT18bAllBound(tps, alTail(m2))))) {
		return xanT18bWbad(
			alCat("Type error: cannot determine type parameter of trait ", alAt(tr, 0), " at call to ", alAt(mrec, 0)),
			nil,
		)
	} else {
		tup := xanT18bSolTuple(alTail(m2), tps)
		inst := xanT18bFindInst(alAt(tr, 0), tup, st)
		if (inst == nil) {
			return xanT18bWbad(
				alCat("Type error: types (", xanT18bTupleText(tup), ") do not implement trait ", alAt(tr, 0)),
				alCons(alAt(tr, 0), tup),
			)
		} else if (!(alTruthy(alAt(inst, 6)))) {
			return xanT18bWbad(xanT18bImpureErr(alAt(inst, 7)), nil)
		} else {
			bm := xanT15ZipMap(tps, tup, map[any]any{})
			rt0 := xanT15Tsubst(alAt(mrec, 2), bm)
			nr := xanT18bNormProj(rt0, st)
			return xanT18bWok(
				xanT18bImplName(alAt(tr, 0), tup, alAt(mrec, 0)),
				func() any { if alTruthy(alHead(nr)) { return alTail(nr) }; return nil }(),
			)
		}
	}
}

// Diagnose why concrete binding `bm` failed a constrained generic `gr`: check Rule 12 effect variance first.
// local
func xanT18bGenMissMsg(gr any, bm any, st any) string {
	emiss := xanT18bFirstEffMiss(alAt(gr, 4), alAt(gr, 2), bm, st, alAt(gr, 0))
	if (!(emiss == nil)) {
		return emiss
	} else {
		return alCat("Type error: types (", xanT18bTupleText(xanT18bSolTuple(bm, alAt(gr, 3))), ") do not satisfy the constraints of ", alAt(gr, 0))
	}
}

// First `:where` constraint failing due to effect variance mismatch, formatted per Section 3.2 rule 12.
// local
func xanT18bFirstEffMiss(cs any, geps any, bm any, st any, g string) any {
	if (cs == nil) {
		return nil
	} else {
		c := alHead(cs)
		if (pairp(c) && symbolp(alHead(c)) && alHas(alAt(st, 0), stringDowncase(alStr(alHead(c))))) {
			tn := stringDowncase(alStr(alHead(c)))
			tr := alGet(alAt(st, 0), tn)
			n := xanProperListLen(alAt(tr, 1))
			m := xanProperListLen(alAt(tr, 2))
			tup := xanT18bTsubstList(xanT15Taken(alTail(c), n), bm)
			ea := xanT18bPadEffs(xanT15Dropn(alTail(c), n), m)
			inst := xanT18bFindInst(tn, tup, st)
			if (inst == nil) {
				return xanT18bFirstEffMiss(alTail(cs), geps, bm, st, g)
			} else {
				mr := xanT18bMatchEffArgs(
					ea,
					alAt(inst, 2),
					alAt(tr, 2),
					alAt(tr, 3),
					map[any]any{},
					geps,
					tn,
					xanT18bTupleText(tup),
				)
				if (alHead(mr) == nil) {
					v := alTail(mr)
					return alCat("Type error: impl ", alAt(v, 0), " for ", alAt(v, 1), " has effects ", alAt(v, 3), " incompatible with ", alAt(v, 4), " required by ", g, " (", alAt(v, 5), " effect parameter ", alAt(v, 2), ")")
				} else {
					return xanT18bFirstEffMiss(alTail(cs), geps, bm, st, g)
				}
			}
		} else {
			return xanT18bFirstEffMiss(alTail(cs), geps, bm, st, g)
		}
	}
}

// Find a solution matching tuple key `k` in `sols`.
// local
func xanT18bFindSol(sols any, k string, cvars any) any {
	if (sols == nil) {
		return nil
	} else if alEqual(formatSexp(xanT18bSolTuple(alAt(alHead(sols), 0), cvars)), k) {
		return alHead(sols)
	} else {
		return xanT18bFindSol(alTail(sols), k, cvars)
	}
}

// Resolve a call to an effect-trait constrained generic `gr`, failing closed on impure specializations or variance mismatch.
// local
func xanT18bResGen(gr any, atys any, want any, st any) any {
	f := alAt(gr, 5)
	ptys := xanT18bParamTys(nth(2, f), nil)
	rest0 := alTail(alTail(alTail(f)))
	rt := func() any { if (pairp(rest0) && alTruthy(xanArrowSymP(alHead(rest0))) && pairp(alTail(rest0))) { return alHead(alTail(rest0)) }; return nil }()
	m1 := xanT15MatchList(ptys, atys, alAt(gr, 1), map[any]any{}, alAt(st, 6))
	m2 := func() any { if (alTruthy(alHead(m1)) && (!(want == nil)) && (!(rt == nil))) { return xanT15Match(rt, want, alAt(gr, 1), alTail(m1), alAt(st, 6)) }; return m1 }()
	if (!(alTruthy(alHead(m1)) && alTruthy(alHead(m2)))) {
		return xanT18bWbad(
			alCat("Type error: arguments of ", alAt(gr, 0), " do not match its declared types"),
			nil,
		)
	} else if (!(alTruthy(xanT18bAllBound(alAt(gr, 3), alTail(m2))))) {
		return xanT18bWbad(
			alCat("Type error: cannot determine type parameter of ", alAt(gr, 0), " at this call"),
			nil,
		)
	} else {
		tup := xanT18bSolTuple(alTail(m2), alAt(gr, 3))
		sol := xanT18bFindSol(alAt(gr, 6), formatSexp(tup), alAt(gr, 3))
		if (sol == nil) {
			return xanT18bWbad(xanT18bGenMissMsg(gr, alTail(m2), st), nil)
		} else if (!(alTruthy(alAt(sol, 2)))) {
			return xanT18bWbad(
				func() any { if (alAt(sol, 3) == nil) { return alCat("Impure trait instance: ", alAt(gr, 0), " for ", xanT18bTupleText(tup), " is effectful; only pure instances are verified") }; return xanT18bImpureErr(alAt(sol, 3)) }(),
				nil,
			)
		} else {
			nr := xanT18bNormProj(xanT15Tsubst(rt, alTail(m2)), st)
			return xanT18bWok(
				xanT18bGenInstName(alAt(gr, 0), tup),
				func() any { if alTruthy(alHead(nr)) { return alTail(nr) }; return nil }(),
			)
		}
	}
}

// Rewrite an expression, resolving effect-trait method and generic calls while threading local types.
// local
func xanT18bTw(e any, env any, want any, st any) any {
	if numberp(e) {
		return xanT18bWok(
			e,
			func() any { if alTruthy(xanBigintLitP(e)) { return alSym("int") }; return alSym("i64") }(),
		)
	} else if stringp(e) {
		return xanT18bWok(e, alSym("str"))
	} else if alEq(e, true) {
		return xanT18bWok(e, alSym("bool"))
	} else if symbolp(e) {
		return xanT18bWok(
			e,
			func() any { if ((!(e == nil)) && alHas(env, e) && (!(alEq(alGet(env, e), alSym("none"))))) { return alGet(env, e) }; return nil }(),
		)
	} else if (!(pairp(e) && alTruthy(xanProperListP(e)))) {
		return xanT18bWok(e, nil)
	} else if alEq(alHead(e), alSym("quote")) {
		return xanT18bWok(
			e,
			func() any { if (pairp(alTail(e)) && symbolp(alHead(alTail(e)))) { return alSym("sym") }; return nil }(),
		)
	} else if (!symbolp(alHead(e))) {
		r := xanT18bTwArgs(e, env, st, nil, nil)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT18bWok(alAt(r, 1), nil)
		}
	} else if alHas(env, alHead(e)) {
		return xanT18bTwPlain(e, env, st)
	} else if alTruthy(member(alHead(e), []any{alSym("let"), alSym("let*"), alSym("par-let")})) {
		return xanT18bTwLet(e, env, want, st)
	} else if alTruthy(member(alHead(e), []any{alSym("bind"), alSym("mv-let"), alSym("match"), alSym("case")})) {
		return xanT18bTwScoped(e, env, st)
	} else if alEq(alHead(e), alSym("lambda")) {
		return xanT18bTwLambda(e, env, st)
	} else if alTruthy(member(alHead(e), []any{alSym("if"), alSym("progn"), alSym("when"), alSym("unless")})) {
		return xanT18bTwCtl(e, env, want, st)
	} else if alEq(alHead(e), alSym("cond")) {
		return xanT18bTwCond(e, env, want, st)
	} else {
		return xanT18bTwCall(e, env, want, st)
	}
}

// Rewrite an argument list, returning `#(ok exprs types need)`.
// local
func xanT18bTwArgs(xs any, env any, st any, acc any, tacc any) any {
	if (!pairp(xs)) {
		return []any{true, reverse(acc), reverse(tacc), nil}
	} else {
		r := xanT18bTw(alHead(xs), env, nil, st)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT18bTwArgs(alTail(xs), env, st, alCons(alAt(r, 1), acc), alCons(alAt(r, 2), tacc))
		}
	}
}

// Rewrite a non-trait call and infer builtin return types where known.
// local
func xanT18bTwPlain(e any, env any, st any) any {
	r := xanT18bTwArgs(alTail(e), env, st, nil, nil)
	if (alAt(r, 0) == nil) {
		return r
	} else {
		return xanT18bWok(
			alCons(alHead(e), alAt(r, 1)),
			func() any { if alHas(env, alHead(e)) { return nil }; return xanT18bPlainRet(alHead(e), alAt(r, 2), st) }(),
		)
	}
}

// Return type of a builtin or known plain def / struct constructor or field accessor (instantiating type vars).
// local
func xanT18bPlainRet(hd any, atys any, st any) any {
	s := stringDowncase(alStr(hd))
	if alTruthy(xanT9cBoolOpP(s)) {
		return alSym("bool")
	} else if alTruthy(xanT9cIntOpP(s)) {
		return alSym("i64")
	} else if alTruthy(xanT9cStrOpP(s)) {
		return alSym("str")
	} else if (alEqual(s, "car") && pairp(atys)) {
		return xanT9cCarTy(alHead(atys))
	} else if (alEqual(s, "cdr") && pairp(atys)) {
		return xanT9cCdrTy(alHead(atys))
	} else if alHas(alAt(st, 7), s) {
		sig := alGet(alAt(st, 7), s)
		tvs := alHead(sig)
		ptys := alHead(alTail(sig))
		rt := nth(2, sig)
		if (rt == nil) {
			return nil
		} else if (tvs == nil) {
			return rt
		} else {
			m := xanT15MatchList(ptys, atys, tvs, map[any]any{}, map[any]any{})
			if alTruthy(alHead(m)) {
				return xanT15Tsubst(rt, alTail(m))
			} else {
				return nil
			}
		}
	} else {
		return nil
	}
}

// Rewrite a call form: dispatch effect-trait methods, effect-trait generics, or plain calls.
// local
func xanT18bTwCall(e any, env any, want any, st any) any {
	h := stringDowncase(alStr(alHead(e)))
	if alHas(alAt(st, 1), h) {
		tr := alGet(alAt(st, 0), alGet(alAt(st, 1), h))
		mrec := xanT18bFindMrec(alAt(tr, 5), h)
		r := xanT18bTwArgs(alTail(e), env, st, nil, nil)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			rr := xanT18bResMethod(tr, mrec, alAt(r, 2), want, st)
			if (alAt(rr, 0) == nil) {
				return rr
			} else {
				return xanT18bWok(alCons(alAt(rr, 1), alAt(r, 1)), alAt(rr, 2))
			}
		}
	} else if alHas(alAt(st, 4), h) {
		gr := alGet(alAt(st, 4), h)
		r := xanT18bTwArgs(alTail(e), env, st, nil, nil)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			rr := xanT18bResGen(gr, alAt(r, 2), want, st)
			if (alAt(rr, 0) == nil) {
				return rr
			} else {
				return xanT18bWok(alCons(alAt(rr, 1), alAt(r, 1)), alAt(rr, 2))
			}
		}
	} else {
		return xanT18bTwPlain(e, env, st)
	}
}

// Look up method record `h` in trait method list `ms`.
// local
func xanT18bFindMrec(ms any, h string) any {
	if (ms == nil) {
		return nil
	} else if alEqual(alAt(alHead(ms), 0), h) {
		return alHead(ms)
	} else {
		return xanT18bFindMrec(alTail(ms), h)
	}
}

// Rewrite `let`/`let*`/`par-let`, extending `env` with annotated or inferred binder types.
// local
func xanT18bTwLet(e any, env any, want any, st any) any {
	if (!(pairp(alTail(e)) && alTruthy(xanProperListP(alHead(alTail(e)))))) {
		return xanT18bTwPlain(e, env, st)
	} else {
		br := xanT18bTwBinds(alHead(alTail(e)), env, alEq(alHead(e), alSym("let*")), env, st, nil)
		if (alAt(br, 0) == nil) {
			return br
		} else {
			r := xanT18bTwTails(alTail(alTail(e)), alAt(br, 2), want, st, nil, nil)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT18bWok(alCons(alHead(e), alCons(alAt(br, 1), alAt(r, 1))), alAt(r, 2))
			}
		}
	}
}

// Rewrite let bindings sequentially or in parallel.
// local
func xanT18bTwBinds(bs any, env any, seq bool, outer any, st any, acc any) any {
	if (!pairp(bs)) {
		return []any{true, reverse(acc), env, nil}
	} else {
		b := alHead(bs)
		if (!(pairp(b) && pairp(alTail(b)) && (alTail(alTail(b)) == nil))) {
			return xanT18bTwBinds(alTail(bs), env, seq, outer, st, alCons(b, acc))
		} else {
			typed := pairp(alHead(b))
			nm := func() any { if alTruthy(typed) { return alHead(alHead(b)) }; return alHead(b) }()
			ty := func() any { if alTruthy(typed) { return alHead(alTail(alHead(b))) }; return nil }()
			r := xanT18bTw(
				alHead(alTail(b)),
				func() any { if alTruthy(seq) { return env }; return outer }(),
				ty,
				st,
			)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT18bTwBinds(
					alTail(bs),
					func() any {
						if symbolp(nm) {
							return alPut(env, nm, func() any {
								if alTruthy(typed) {
									return ty
								} else if (alAt(r, 2) == nil) {
									return alSym("none")
								} else {
									return alAt(r, 2)
								}
							}())
						} else {
							return env
						}
					}(),
					seq,
					outer,
					st,
					alCons([]any{alHead(b), alAt(r, 1)}, acc),
				)
			}
		}
	}
}

// Rewrite body forms, passing `want` to the tail expression.
// local
func xanT18bTwTails(xs any, env any, want any, st any, acc any, ty any) any {
	if (!pairp(xs)) {
		return []any{true, reverse(acc), ty, nil}
	} else {
		r := xanT18bTw(
			alHead(xs),
			env,
			func() any { if (alTail(xs) == nil) { return want }; return nil }(),
			st,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT18bTwTails(alTail(xs), env, want, st, alCons(alAt(r, 1), acc), alAt(r, 2))
		}
	}
}

// Rewrite `bind`/`mv-let`/`match`/`case`, shadowing pattern variables.
// local
func xanT18bTwScoped(e any, env any, st any) any {
	if (!(pairp(alTail(e)) && pairp(alTail(alTail(e))))) {
		return xanT18bTwPlain(e, env, st)
	} else {
		bindP := member(alHead(e), []any{alSym("bind"), alSym("mv-let")})
		pr := xanT18bTw(
			func() any { if alTruthy(bindP) { return nth(2, e) }; return alHead(alTail(e)) }(),
			env,
			nil,
			st,
		)
		if (alAt(pr, 0) == nil) {
			return pr
		} else if alTruthy(bindP) {
			r := xanT18bTwTails(
				alTail(alTail(alTail(e))),
				xanT15EnvNone(xanT15PatSyms(alHead(alTail(e)), nil), env),
				nil,
				st,
				nil,
				nil,
			)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT18bWok(alCons(alHead(e), alCons(alHead(alTail(e)), alCons(alAt(pr, 1), alAt(r, 1)))), nil)
			}
		} else {
			r := xanT18bTwArms(alTail(alTail(e)), env, alEq(alHead(e), alSym("match")), st, nil)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT18bWok(alCons(alHead(e), alCons(alAt(pr, 1), alAt(r, 1))), nil)
			}
		}
	}
}

// Rewrite `match`/`case` arms.
// local
func xanT18bTwArms(cls any, env any, pat bool, st any, acc any) any {
	if (!pairp(cls)) {
		return []any{true, reverse(acc), nil, nil}
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xanProperListP(cl)))) {
			return xanT18bWbad("Trait error: malformed match or case clause", nil)
		} else {
			r := xanT18bTwTails(
				alTail(cl),
				func() any { if alTruthy(pat) { return xanT15EnvNone(xanT15PatSyms(alHead(cl), nil), env) }; return env }(),
				nil,
				st,
				nil,
				nil,
			)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT18bTwArms(alTail(cls), env, pat, st, alCons(alCons(alHead(cl), alAt(r, 1)), acc))
			}
		}
	}
}

// Rewrite `lambda` bodies under parameter types.
// local
func xanT18bTwLambda(e any, env any, st any) any {
	if (!(pairp(alTail(e)) && alTruthy(xanProperListP(alHead(alTail(e)))))) {
		return xanT18bTwPlain(e, env, st)
	} else {
		hasRet := alAnd(
			pairp(alTail(alTail(e))),
			func() any {
				return alAnd(xanArrowSymP(nth(2, e)), func() any { return pairp(alTail(alTail(alTail(e)))) })
			},
		)
		head := func() any { if alTruthy(hasRet) { return []any{alSym("lambda"), alHead(alTail(e)), nth(2, e), nth(3, e)} }; return []any{alSym("lambda"), alHead(alTail(e))} }()
		body := func() any { if alTruthy(hasRet) { return alTail(alTail(alTail(alTail(e)))) }; return alTail(alTail(e)) }()
		r := xanT18bTwTails(
			body,
			xanT15ParamEnv(alHead(alTail(e)), env),
			func() any { if alTruthy(hasRet) { return nth(3, e) }; return nil }(),
			st,
			nil,
			nil,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT18bWok(xanAppendFast(head, alAt(r, 1)), nil)
		}
	}
}

// Rewrite `if`/`progn`/`when`/`unless`.
// local
func xanT18bTwCtl(e any, env any, want any, st any) any {
	if alEq(alHead(e), alSym("progn")) {
		r := xanT18bTwTails(alTail(e), env, want, st, nil, nil)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT18bWok(alCons(alSym("progn"), alAt(r, 1)), alAt(r, 2))
		}
	} else if (!pairp(alTail(e))) {
		return xanT18bWok(e, nil)
	} else {
		c := xanT18bTw(alHead(alTail(e)), env, nil, st)
		if (alAt(c, 0) == nil) {
			return c
		} else {
			r := xanT18bTwBranches(alTail(alTail(e)), env, want, st, nil, nil, alEq(alHead(e), alSym("if")))
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT18bWok(alCons(alHead(e), alCons(alAt(c, 1), alAt(r, 1))), alAt(r, 2))
			}
		}
	}
}

// Rewrite `if`/`when`/`unless` branches.
// local
func xanT18bTwBranches(xs any, env any, want any, st any, acc any, tys any, all bool) any {
	if (!pairp(xs)) {
		return []any{
			true,
			reverse(acc),
			func() any { if (alTruthy(all) && pairp(tys) && (!(alHead(tys) == nil))) { return alHead(tys) }; return nil }(),
			nil,
		}
	} else {
		r := xanT18bTw(
			alHead(xs),
			env,
			func() any { if (alTruthy(all) || (alTail(xs) == nil)) { return want }; return nil }(),
			st,
		)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT18bTwBranches(
				alTail(xs),
				env,
				want,
				st,
				alCons(alAt(r, 1), acc),
				alCons(alAt(r, 2), tys),
				all,
			)
		}
	}
}

// Rewrite `cond` clauses.
// local
func xanT18bTwCond(e any, env any, want any, st any) any {
	r := xanT18bTwCls(alTail(e), env, want, st, nil)
	if (alAt(r, 0) == nil) {
		return r
	} else {
		return xanT18bWok(alCons(alSym("cond"), alAt(r, 1)), nil)
	}
}

// Loop helper for `cond` clauses.
// local
func xanT18bTwCls(cls any, env any, want any, st any, acc any) any {
	if (!pairp(cls)) {
		return []any{true, reverse(acc), nil, nil}
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xanProperListP(cl)))) {
			return xanT18bTwCls(alTail(cls), env, want, st, alCons(cl, acc))
		} else {
			r := xanT18bTwTails(cl, env, want, st, nil, nil)
			if (alAt(r, 0) == nil) {
				return r
			} else {
				return xanT18bTwCls(alTail(cls), env, want, st, alCons(alAt(r, 1), acc))
			}
		}
	}
}

// Expected tail type of a declared return: an inline refined scalar return `(T pred)` over a builtin scalar
// contributes its base `T`, since the predicate is a contract and never part of the type a trait method's
// declared result must match (a scalar name takes no type arguments, so no applied type is unwrapped here).
// local
func xanT18bWantRet(rt any) any {
	if (pairp(rt) &&
		alTruthy(xanProperListP(rt)) &&
		(xanProperListLen(rt) == 2) &&
		symbolp(alHead(rt)) &&
		(!(alHead(rt) == nil)) &&
		pairp(alHead(alTail(rt))) &&
		alTruthy(xanT18bScalarTyP(stringDowncase(alStr(alHead(rt)))))) {
		return alHead(rt)
	} else {
		return rt
	}
}

// Builtin scalar type names, the only ones an inline refined return may wrap.
// local
func xanT18bScalarTyP(s string) bool {
	return (alEqual(s, "i64") ||
		alEqual(s, "int") ||
		alEqual(s, "integer") ||
		alEqual(s, "fixnum") ||
		alEqual(s, "num") ||
		alEqual(s, "number") ||
		alEqual(s, "f64") ||
		alEqual(s, "float") ||
		alEqual(s, "bool") ||
		alEqual(s, "boolean") ||
		alEqual(s, "str") ||
		alEqual(s, "string") ||
		alEqual(s, "sym") ||
		alEqual(s, "symbol"))
}

// Rewrite one `def` form under its parameter types.
// local
func xanT18bTwDef(d any, st any) any {
	if (!(alTruthy(xanProperListP(d)) &&
		(xanProperListLen(d) >= 4) &&
		alTruthy(xanProperListP(nth(2, d))))) {
		return xanT18bWok(d, nil)
	} else {
		rest0 := alTail(alTail(alTail(d)))
		hasRet := alAnd(
			pairp(rest0),
			func() any {
				return alAnd(xanArrowSymP(alHead(rest0)), func() any { return pairp(alTail(rest0)) })
			},
		)
		rt := func() any { if alTruthy(hasRet) { return alHead(alTail(rest0)) }; return nil }()
		rest1 := func() any { if alTruthy(hasRet) { return alTail(alTail(rest0)) }; return rest0 }()
		hasCap := alAnd(
			pairp(rest1),
			func() any {
				return alAnd(xanCapFormP(alHead(rest1)), func() any { return pairp(alTail(rest1)) })
			},
		)
		body := func() any { if alTruthy(hasCap) { return alTail(rest1) }; return rest1 }()
		r := xanT18bTwTails(body, xanT15ParamEnv(nth(2, d), map[any]any{}), xanT18bWantRet(rt), st, nil, nil)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			t1 := func() any { if alTruthy(hasCap) { return alCons(alHead(rest1), alAt(r, 1)) }; return alAt(r, 1) }()
			t2 := func() any { if alTruthy(hasRet) { return alCons(alHead(rest0), alCons(rt, t1)) }; return t1 }()
			return xanT18bWok(alCons(alHead(d), alCons(alHead(alTail(d)), alCons(nth(2, d), t2))), nil)
		}
	}
}

// Scrub `(dyn ...)` annotations to `any` and `(pack-dyn ...)` / effect-trait calls in an unreached effectful def.
// local
func xanT18bScrubTy(ty any, dts any) any {
	if (ty == nil) {
		return nil
	} else if symbolp(ty) {
		if alHas(dts, stringDowncase(alStr(ty))) {
			return alSym("any")
		} else {
			return ty
		}
	} else if (!pairp(ty)) {
		return ty
	} else if alEq(alHead(ty), alSym("quote")) {
		return ty
	} else if alTruthy(xanT18bIs(alHead(ty), "dyn")) {
		return alSym("any")
	} else if (symbolp(alHead(ty)) && alHas(dts, stringDowncase(alStr(alHead(ty))))) {
		return alSym("any")
	} else {
		return alCons(xanT18bScrubTy(alHead(ty), dts), xanT18bScrubTyList(alTail(ty), dts))
	}
}

// Scrub a list of type expressions.
// local
func xanT18bScrubTyList(xs any, dts any) any {
	if (!pairp(xs)) {
		return xs
	} else {
		return alCons(xanT18bScrubTy(alHead(xs), dts), xanT18bScrubTyList(alTail(xs), dts))
	}
}

// Scrub an expression inside an unreached effectful def while preserving all non-dyn/non-etrait subexpressions.
// local
func xanT18bScrubExpr(e any, st any, dts any) any {
	if (!(pairp(e) && alTruthy(xanProperListP(e)))) {
		return e
	} else if alEq(alHead(e), alSym("quote")) {
		return e
	} else if (alTruthy(xanT18bIs(alHead(e), "pack-dyn")) && (xanProperListLen(e) == 3)) {
		return []any{alSym("progn"), xanT18bScrubExpr(nth(2, e), st, dts), 0}
	} else if (symbolp(alHead(e)) &&
		(alHas(alAt(st, 1), stringDowncase(alStr(alHead(e)))) ||
			alHas(alAt(st, 4), stringDowncase(alStr(alHead(e)))))) {
		return alCons(alSym("progn"), xanAppendFast(xanT18bScrubExprList(alTail(e), st, dts), []any{0}))
	} else {
		return alCons(alHead(e), xanT18bScrubExprList(alTail(e), st, dts))
	}
}

// Scrub a list of expressions in an unreached effectful def.
// local
func xanT18bScrubExprList(xs any, st any, dts any) any {
	if (!pairp(xs)) {
		return xs
	} else {
		return alCons(xanT18bScrubExpr(alHead(xs), st, dts), xanT18bScrubExprList(alTail(xs), st, dts))
	}
}

// Scrub an unreached effectful def so downstream parsing skips it cleanly without dropping other subexpressions.
// local
func xanT18bScrubEffDef(d any, st any, dts any) any {
	d1 := xanT15MapAnnots(
		d,
		func(ty any) any {
			return xanT18bScrubTy(ty, dts)
		},
	)
	rest0 := alTail(alTail(alTail(d1)))
	hasRet := alAnd(
		pairp(rest0),
		func() any {
			return alAnd(xanArrowSymP(alHead(rest0)), func() any { return pairp(alTail(rest0)) })
		},
	)
	rest1 := func() any { if alTruthy(hasRet) { return alTail(alTail(rest0)) }; return rest0 }()
	hasCap := alAnd(
		pairp(rest1),
		func() any {
			return alAnd(xanCapFormP(alHead(rest1)), func() any { return pairp(alTail(rest1)) })
		},
	)
	body := func() any { if alTruthy(hasCap) { return alTail(rest1) }; return rest1 }()
	sb := xanT18bScrubExprList(body, st, dts)
	t1 := func() any { if alTruthy(hasCap) { return alCons(alHead(rest1), sb) }; return sb }()
	t2 := func() any { if alTruthy(hasRet) { return alCons(alHead(rest0), alCons(alHead(alTail(rest0)), t1)) }; return t1 }()
	return alCons(alHead(d1), alCons(alHead(alTail(d1)), alCons(nth(2, d1), t2)))
}

// Emit monomorphic pure methods for every pure instance of every effect trait.
// local
func xanT18bEmitPureInsts(tns any, st any, acc any) any {
	if (tns == nil) {
		return []any{true, acc, nil, nil}
	} else {
		r := xanT18bEmitInstList(alGet(alAt(st, 2), alHead(tns)), st, acc)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT18bEmitPureInsts(alTail(tns), st, alAt(r, 1))
		}
	}
}

// Emit pure instances of one trait (skipping impure instances: reachable calls to them already fail closed).
// local
func xanT18bEmitInstList(is any, st any, acc any) any {
	if (is == nil) {
		return []any{true, acc, nil, nil}
	} else if (!(alTruthy(alAt(alHead(is), 6)))) {
		return xanT18bEmitInstList(alTail(is), st, acc)
	} else {
		inst := alHead(is)
		tr := alGet(alAt(st, 0), alAt(inst, 0))
		r := xanT18bEmitInstMethods(alAt(tr, 5), tr, inst, st, acc)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT18bEmitInstList(alTail(is), st, alAt(r, 1))
		}
	}
}

// Emit every method of one pure instance, substituting types, associated types, and pure effects.
// local
func xanT18bEmitInstMethods(ms any, tr any, inst any, st any, acc any) any {
	if (ms == nil) {
		return []any{true, acc, nil, nil}
	} else {
		m := alHead(ms)
		own := alMapGetOr(alAt(inst, 3), alAt(m, 0), nil)
		bm0 := func() any { if (own == nil) { return xanT15ZipMap(alAt(tr, 1), alAt(inst, 1), map[any]any{}) }; return map[any]any{} }()
		bm := xanT18bBindAssocs(mapKeys(alAt(tr, 4)), inst, bm0)
		em := xanT15ZipMap(alAt(tr, 2), alAt(inst, 2), map[any]any{})
		d0 := xanT18bSubstDef(func() any { if (own == nil) { return alAt(m, 5) }; return own }(), bm, em)
		d1 := xanT15MapAnnots(
			d0,
			func(ty any) any {
				nr := xanT18bNormProj(ty, st)
				if alTruthy(alHead(nr)) {
					return alTail(nr)
				} else {
					return ty
				}
			},
		)
		d2 := alCons(alHead(d1), alCons(xanT18bImplName(alAt(tr, 0), alAt(inst, 1), alAt(m, 0)), alTail(alTail(d1))))
		r := xanT18bTwDef(d2, st)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT18bEmitInstMethods(alTail(ms), tr, inst, st, alCons(alAt(r, 1), acc))
		}
	}
}

// Bind bare associated type names to an instance's bound types.
// local
func xanT18bBindAssocs(as any, inst any, bm any) any {
	if (as == nil) {
		return bm
	} else {
		return xanT18bBindAssocs(
			alTail(as),
			inst,
			alPut(bm, alHead(as), alMapGetOr(alAt(inst, 4), alHead(as), nil)),
		)
	}
}

// Emit pure specializations of every effect-trait constrained generic.
// local
func xanT18bEmitPureGens(gns any, st any, acc any) any {
	if (gns == nil) {
		return []any{true, acc, nil, nil}
	} else {
		gr := alGet(alAt(st, 4), alHead(gns))
		r := xanT18bEmitGenSols(gr, alAt(gr, 6), st, acc)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT18bEmitPureGens(alTail(gns), st, alAt(r, 1))
		}
	}
}

// Emit pure specializations of one generic `gr`.
// local
func xanT18bEmitGenSols(gr any, sols any, st any, acc any) any {
	if (sols == nil) {
		return []any{true, acc, nil, nil}
	} else if (!(alTruthy(alAt(alHead(sols), 2)))) {
		return xanT18bEmitGenSols(gr, alTail(sols), st, acc)
	} else {
		s := alHead(sols)
		tup := xanT18bSolTuple(alAt(s, 0), alAt(gr, 3))
		nm := xanT18bGenInstName(alAt(gr, 0), tup)
		d0 := xanT18bSubstDef(alAt(gr, 5), alAt(s, 0), alAt(s, 1))
		d1 := xanT15MapAnnots(
			d0,
			func(ty any) any {
				nr := xanT18bNormProj(ty, st)
				if alTruthy(alHead(nr)) {
					return alTail(nr)
				} else {
					return ty
				}
			},
		)
		d2 := alCons(alHead(d1), alCons(nm, alTail(alTail(d1))))
		r := xanT18bTwDef(d2, st)
		if (alAt(r, 0) == nil) {
			return r
		} else {
			return xanT18bEmitGenSols(gr, alTail(sols), st, alCons(alAt(r, 1), acc))
		}
	}
}

// Rewrite all top-level forms: drop consumed effect traits/impls/generics, rewrite reachable defs, scrub unreached eff defs.
// local
func xanT18bEmitForms(forms any, st any, reach any, dts any, acc any) any {
	if (forms == nil) {
		return []any{true, reverse(acc), nil, nil}
	} else {
		f := alHead(forms)
		if (!pairp(f)) {
			return xanT18bEmitForms(alTail(forms), st, reach, dts, alCons(f, acc))
		} else if (alEq(alHead(f), alSym("trait")) &&
			pairp(alTail(f)) &&
			pairp(alHead(alTail(f))) &&
			symbolp(alHead(alHead(alTail(f)))) &&
			alHas(alAt(st, 0), stringDowncase(alStr(alHead(alHead(alTail(f))))))) {
			return xanT18bEmitForms(alTail(forms), st, reach, dts, acc)
		} else if alTruthy(xanT18bImplOfEtraitP(f, alAt(st, 0))) {
			return xanT18bEmitForms(alTail(forms), st, reach, dts, acc)
		} else if (alTruthy(xanDefHeadP(alHead(f))) &&
			pairp(alTail(f)) &&
			pairp(alHead(alTail(f))) &&
			symbolp(alHead(alHead(alTail(f)))) &&
			alHas(alAt(st, 4), stringDowncase(alStr(alHead(alHead(alTail(f))))))) {
			return xanT18bEmitForms(alTail(forms), st, reach, dts, acc)
		} else if (alTruthy(xanDefHeadP(alHead(f))) && pairp(alTail(f))) {
			nm := func() any { if pairp(alHead(alTail(f))) { return alHead(alHead(alTail(f))) }; return alHead(alTail(f)) }()
			low := func() any { if symbolp(nm) { return stringDowncase(alStr(nm)) }; return "" }()
			if (!(alHas(reach, low))) {
				return xanT18bEmitForms(alTail(forms), st, reach, dts, alCons(xanT18bScrubEffDef(f, st, dts), acc))
			} else {
				r := xanT18bTwDef(f, st)
				if (alAt(r, 0) == nil) {
					return r
				} else {
					return xanT18bEmitForms(alTail(forms), st, reach, dts, alCons(alAt(r, 1), acc))
				}
			}
		} else if (alTruthy(member(alHead(f), []any{alSym("law"), alSym("bidi-law"), alSym("verify-theorem")})) &&
			(xanProperListLen(f) == 5)) {
			rl := xanT18bTw(nth(3, f), xanT15ParamEnv(nth(2, f), map[any]any{}), nil, st)
			if (alAt(rl, 0) == nil) {
				return rl
			} else {
				rr := xanT18bTw(nth(4, f), xanT15ParamEnv(nth(2, f), map[any]any{}), nil, st)
				if (alAt(rr, 0) == nil) {
					return rr
				} else {
					return xanT18bEmitForms(
						alTail(forms),
						st,
						reach,
						dts,
						alCons([]any{alHead(f), alHead(alTail(f)), nth(2, f), alAt(rl, 1), alAt(rr, 1)}, acc),
					)
				}
			}
		} else if (alEq(alHead(f), alSym("type")) &&
			pairp(alTail(f)) &&
			(!(xanT18bDynInType(nth(2, f), dts) == nil))) {
			return xanT18bEmitForms(alTail(forms), st, reach, dts, acc)
		} else if (alTruthy(member(alHead(f), []any{alSym("struct"), alSym("defstruct"), alSym("data")})) &&
			pairp(alTail(f)) &&
			(!(xanT18bDynInType(alTail(alTail(f)), dts) == nil))) {
			return xanT18bEmitForms(alTail(forms), st, reach, dts, acc)
		} else {
			return xanT18bEmitForms(alTail(forms), st, reach, dts, alCons(f, acc))
		}
	}
}

// Zero-instance check (Wave-T15 rule -> ok:false): every effect-trait constrained generic must have >= 1 pure instance.
// local
func xanT18bChkZeroGens(gns any, gens any) any {
	if (gns == nil) {
		return alCons(true, nil)
	} else {
		gr := alGet(gens, alHead(gns))
		ps := xanT18bCountPureSols(alAt(gr, 6), 0)
		if (ps == 0) {
			return alCons(nil, alCat("Verification target ", alAt(gr, 0), " has zero checked instances: no pure impl satisfies its constraints"))
		} else {
			return xanT18bChkZeroGens(alTail(gns), gens)
		}
	}
}

// Count pure solutions in `sols`.
// local
func xanT18bCountPureSols(sols any, n int64) int64 {
	if (sols == nil) {
		return n
	} else {
		return xanT18bCountPureSols(
			alTail(sols),
			func() any { if alTruthy(alAt(alHead(sols), 2)) { return alWrap((n + 1)) }; return n }(),
		)
	}
}

// Zero-instance check: every effect-trait default method must be inherited by >= 1 pure instance.
// local
func xanT18bChkZeroDefaults(tns any, st any) any {
	if (tns == nil) {
		return alCons(true, nil)
	} else {
		tr := alGet(alAt(st, 0), alHead(tns))
		is := xanT18bPureInsts(alMapGetOr(alAt(st, 2), alHead(tns), nil), nil)
		bad := xanT18bUnusedDefault(alAt(tr, 5), is)
		if (!(bad == nil)) {
			return alCons(nil, alCat("Verification target default method ", bad, " of trait ", alHead(tns), " has zero checked instances (no pure instance inherits it)"))
		} else {
			return xanT18bChkZeroDefaults(alTail(tns), st)
		}
	}
}

// Filter pure instances of a trait.
// local
func xanT18bPureInsts(is any, acc any) any {
	if (is == nil) {
		return reverse(acc)
	} else if alTruthy(alAt(alHead(is), 6)) {
		return xanT18bPureInsts(alTail(is), alCons(alHead(is), acc))
	} else {
		return xanT18bPureInsts(alTail(is), acc)
	}
}

// First default method not inherited by any pure instance.
// local
func xanT18bUnusedDefault(ms any, is any) any {
	if (ms == nil) {
		return nil
	} else if ((!(alAt(alHead(ms), 5) == nil)) && (!(alTruthy(xanT18bInheritsP(alAt(alHead(ms), 0), is))))) {
		return alAt(alHead(ms), 0)
	} else {
		return xanT18bUnusedDefault(alTail(ms), is)
	}
}

// True when some instance in `is` does not override method `m`.
// local
func xanT18bInheritsP(m string, is any) bool {
	if (is == nil) {
		return nil
	} else if (!(alHas(alAt(alHead(is), 3), m))) {
		return true
	} else {
		return xanT18bInheritsP(m, alTail(is))
	}
}

// Check supertrait obligations on every concrete instance (including effect variance compatibility).
// local
func xanT18bChkAllSupers(tns any, st any) any {
	if (tns == nil) {
		return alCons(true, nil)
	} else {
		return xanLetOk(
			(_r(xanT18bChkInstListSupers(alMapGetOr(alAt(st, 2), alHead(tns), nil), st)))(),
			xanT18bChkAllSupers(alTail(tns), st),
		)
	}
}

// Check supertrait obligations for one trait's instance list.
// local
func xanT18bChkInstListSupers(is any, st any) any {
	if (is == nil) {
		return alCons(true, nil)
	} else {
		inst := alHead(is)
		tr := alGet(alAt(st, 0), alAt(inst, 0))
		return xanLetOk(
			(_s(xanT18bChkInstSupers(alAt(tr, 6), tr, inst, st)))(),
			xanT18bChkInstListSupers(alTail(is), st),
		)
	}
}

// Check every supertrait of instance `inst`.
// local
func xanT18bChkInstSupers(ss any, tr any, inst any, st any) any {
	if (ss == nil) {
		return alCons(true, nil)
	} else {
		sup := stringDowncase(alStr(alHead(alHead(ss))))
		bm := xanT15ZipMap(alAt(tr, 1), alAt(inst, 1), map[any]any{})
		em := xanT15ZipMap(alAt(tr, 2), alAt(inst, 2), map[any]any{})
		if alHas(alAt(st, 0), sup) {
			str0 := alGet(alAt(st, 0), sup)
			n := xanProperListLen(alAt(str0, 1))
			m := xanProperListLen(alAt(str0, 2))
			tup := xanT18bTsubstList(xanT15Taken(alTail(alHead(ss)), n), bm)
			ea := xanT18bPadEffs(xanT15Dropn(alTail(alHead(ss)), n), m)
			sinst := xanT18bFindInst(sup, tup, st)
			if (sinst == nil) {
				return alCons(nil, alCat("Type error: types (", xanT18bTupleText(tup), ") do not implement trait ", sup, " required by the impl of ", alAt(tr, 0), " for (", xanT18bTupleText(alAt(inst, 1)), ")"))
			} else {
				req := xanT18bNormEffList(ea, em, nil, nil)
				ok := alAnd(
					alHead(req),
					func() any {
						return xanT18bSuperEffsOk(alAt(sinst, 2), alTail(req), alAt(str0, 2), alAt(str0, 3))
					},
				)
				if alTruthy(ok) {
					return xanT18bChkInstSupers(alTail(ss), tr, inst, st)
				} else {
					return alCons(nil, alCat("Type error: supertrait ", sup, " for (", xanT18bTupleText(tup), ") has incompatible effects for impl of ", alAt(tr, 0)))
				}
			}
		} else {
			tup := xanT18bTsubstList(alTail(alHead(ss)), bm)
			if alTruthy(xanT18bOtherImplP(sup, tup, st)) {
				return xanT18bChkInstSupers(alTail(ss), tr, inst, st)
			} else {
				return alCons(nil, alCat("Type error: types (", xanT18bTupleText(tup), ") do not implement trait ", sup, " required by the impl of ", alAt(tr, 0), " for (", xanT18bTupleText(alAt(inst, 1)), ")"))
			}
		}
	}
}

// True when every supertrait effect argument satisfies its variance against `req`.
// local
func xanT18bSuperEffsOk(actuals any, reqs any, eps any, varmap any) bool {
	if ((actuals == nil) || (reqs == nil) || (eps == nil)) {
		return true
	} else if alTruthy(xanT18bEffCompatP(alGet(varmap, alHead(eps)), alHead(actuals), alHead(reqs))) {
		return xanT18bSuperEffsOk(alTail(actuals), alTail(reqs), alTail(eps), varmap)
	} else {
		return nil
	}
}

// Zero-instance check: every effect-trait parameterized impl must yield >= 1 pure checked instance.
// local
func xanT18bChkZeroPimpls(tns any, st any) any {
	if (tns == nil) {
		return alCons(true, nil)
	} else {
		tn := alHead(tns)
		pis := alGet(alAt(st, 3), tn)
		pureIs := xanT18bPureInsts(alMapGetOr(alAt(st, 2), tn, nil), nil)
		bad := xanT18bUnusedPimpl(pis, pureIs)
		if (!(bad == nil)) {
			return alCons(nil, alCat("Verification target impl of ", tn, " for (", xanT18bTupleText(alAt(bad, 4)), ") has zero checked instances"))
		} else {
			return xanT18bChkZeroPimpls(alTail(tns), st)
		}
	}
}

// First parameterized impl with no pure generated instance matching its patterns.
// local
func xanT18bUnusedPimpl(pis any, is any) any {
	if (pis == nil) {
		return nil
	} else if alTruthy(xanT18bPimplHasInstP(alHead(pis), is)) {
		return xanT18bUnusedPimpl(alTail(pis), is)
	} else {
		return alHead(pis)
	}
}

// True when some parameterized-origin pure instance in `is` matches `pi`'s patterns.
// local
func xanT18bPimplHasInstP(pi any, is any) bool {
	if (is == nil) {
		return nil
	} else if (alEq(alAt(alHead(is), 5), alSym("param")) &&
		alTruthy(alHead(xanT15MatchList(
			alAt(pi, 4),
			alAt(alHead(is), 1),
			xanT18bMapCar(alAt(pi, 1)),
			map[any]any{},
			map[any]any{},
		)))) {
		return true
	} else {
		return xanT18bPimplHasInstP(pi, alTail(is))
	}
}

// Emission round with bounded on-demand parameterized impl instantiation.
// local
func xanT18bRounds(forms any, st any, reach any, dts any, n int64) any {
	return xanLetOk(
		(_o(xanT18bChkOverlap(mapKeys(alAt(st, 0)), st)))(
			_s(xanT18bChkAllSupers(mapKeys(alAt(st, 0)), st)),
			gens(xanT18bCollectGens(forms, st, map[any]any{})),
		),
		func() any {
			sigs := xanT18bCollectPsigs(forms, gens, map[any]any{})
			st2 := []any{alAt(st, 0), alAt(st, 1), alAt(st, 2), alAt(st, 3), gens, alAt(st, 5), alAt(st, 6), sigs}
			r := xanT18bEmitForms(forms, st2, reach, dts, nil)
			gi := func() any { if alTruthy(alAt(r, 0)) { return xanT18bEmitPureInsts(mapKeys(alAt(st2, 2)), st2, nil) }; return r }()
			gg := func() any { if (alTruthy(alAt(r, 0)) && alTruthy(alAt(gi, 0))) { return xanT18bEmitPureGens(mapKeys(gens), st2, alAt(gi, 1)) }; return gi }()
			if (alTruthy(alAt(r, 0)) && alTruthy(alAt(gi, 0)) && alTruthy(alAt(gg, 0))) {
				return xanLetOk(
					(_zg(xanT18bChkZeroGens(mapKeys(gens), gens)))(
						_zp(xanT18bChkZeroPimpls(mapKeys(alAt(st2, 3)), st2)),
						_zd(xanT18bChkZeroDefaults(mapKeys(alAt(st2, 0)), st2)),
					),
					alCons(true, xanAppendFast(alAt(r, 1), reverse(alAt(gg, 1)))),
				)
			} else if ((!(alAt(gg, 3) == nil)) && (n < 8) && (!(xanT18bServeNeed(alAt(gg, 3), st) == nil))) {
				return xanT18bRounds(
					forms,
					xanT18bAddInst(xanT18bServeNeed(alAt(gg, 3), st), st),
					reach,
					dts,
					alWrap((n + 1)),
				)
			} else {
				return alCons(nil, alAt(gg, 1))
			}
		}(),
	)
}

// Entry point for Wave-T18B proof-tool parity in alien-verify (runs right before xan-t15-desugar).
func xanT18bDesugar(forms any) any {
	if (!alTruthy(xanT18bPresentP(forms))) {
		return alCons(true, forms)
	} else {
		rs := xanT18bFindSym([]any{forms}, "__xt18_")
		re := xanT15RecImplErr(forms)
		if (!(rs == nil)) {
			return alCons(nil, alCat("Trait error: symbol ", alStr(rs), " uses the reserved __xt18_ namespace"))
		} else if (!(re == nil)) {
			return alCons(nil, re)
		} else {
			dts := xanT18bCollectDynTypes(forms, map[any]any{}, 16)
			reach := xanT18bComputeReach(forms)
			return xanLetOk(
				(_dn(xanT18bChkReachDyn(forms, reach, dts)))(
					_al(
						xanT15AliasTargets(
							forms,
							xanT15AliasNames(forms, map[any]any{}),
							xanT15TraitNames(forms, map[any]any{}),
						),
					),
					st1(
						xanT18bCollectTraits(
							forms,
							[]any{
								map[any]any{},
								map[any]any{},
								map[any]any{},
								map[any]any{},
								map[any]any{},
								map[any]any{},
								map[any]any{},
								map[any]any{},
							},
						),
					),
					_sh(xanT18bChkAllShorthand(forms, alAt(st1, 0))),
					st2(xanT18bCollectImpls(forms, st1)),
				),
				func() any {
					if (alLen(alAt(st2, 0)) == 0) {
						r := xanT18bEmitForms(forms, st2, reach, dts, nil)
						if alTruthy(alAt(r, 0)) {
							return alCons(true, alAt(r, 1))
						} else {
							return alCons(nil, alAt(r, 1))
						}
					} else {
						st3 := xanT18bInstFix(xanT18bDemand(forms, st2, nil), st2, 16)
						return xanT18bRounds(forms, st3, reach, dts, 0)
					}
				}(),
			)
		}
	}
}

