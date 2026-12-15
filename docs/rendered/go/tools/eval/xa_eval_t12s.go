// [Alien pure view (go) | 127 fns, 0 structs | 0 effectful]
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
func alValues(xs ...any) []any { return xs }

// Lowercase name of a non-nil symbol, or nil for every other value.
func xaeT12sNm(x any) any {
	if (symbolp(x) && (!(x == nil))) {
		return stringDowncase(alStr(x))
	} else {
		return nil
	}
}

// Lowercase head name of a form whose head is a non-nil symbol, else nil.
func xaeT12sHd(e any) any {
	if pairp(e) {
		return xaeT12sNm(alHead(e))
	} else {
		return nil
	}
}

// Tag of a static type record (`sym`, `syms`, `vn`, `bare`, `pid`, `lst`), or nil for an unknown type.
func xaeT12sTag(s any) any {
	if vecp(s) {
		return alAt(s, 0)
	} else {
		return nil
	}
}

// Wraps a known inner type in a `pid` / `lst` record; an unknown inner type leaves the whole type unknown.
func xaeT12sWrap(tag any, inner any) any {
	if (inner == nil) {
		return nil
	} else {
		return []any{tag, inner}
	}
}

// Seed a string membership map from a list of lowercase member names for O(N) set queries.
// local
func xaeT12sStrSet(xs any, m any) any {
	if (!pairp(xs)) {
		return m
	} else {
		return xaeT12sStrSet(alTail(xs), alPut(m, alHead(xs), true))
	}
}

// Map-backed O(N) helper for `xae-t12s-uniq`.
// local
func xaeT12sUniqSeen(ms any, seen any, acc any) any {
	if (!pairp(ms)) {
		return reverse(acc)
	} else if alHas(seen, alHead(ms)) {
		return xaeT12sUniqSeen(alTail(ms), seen, acc)
	} else {
		return xaeT12sUniqSeen(alTail(ms), alPut(seen, alHead(ms), true), alCons(alHead(ms), acc))
	}
}

// Drops repeated member names from a singleton member list, keeping first occurrences in order.
func xaeT12sUniq(ms any, acc any) any {
	return xaeT12sUniqSeen(ms, xaeT12sStrSet(acc, map[any]any{}), acc)
}

// Map-backed O(N) subset loop for `xae-t12s-subset-p`.
// local
func xaeT12sSubsetMapP(a any, bset any) bool {
	if (!pairp(a)) {
		return true
	} else if alHas(bset, alHead(a)) {
		return xaeT12sSubsetMapP(alTail(a), bset)
	} else {
		return nil
	}
}

// True when every member of `a` is also a member of `b`.
func xaeT12sSubsetP(a any, b any) bool {
	if (!pairp(a)) {
		return true
	} else {
		return xaeT12sSubsetMapP(a, xaeT12sStrSet(b, map[any]any{}))
	}
}

// Length slot of a declared length-indexed type: an integer literal stays a count, a header parameter becomes its
// lowercase name (a rigid length inside its own definition, a flexible one at a call site), anything else nil.
func xaeT12sLenSlot(x any, tpset any) any {
	if (numberp(x) && (!f64p(x)) && (x >= 0) && (x <= 1048576)) {
		return x
	} else if (alTruthy(xaeT12LenSymP(x)) && alHas(tpset, stringDowncase(alStr(x)))) {
		return stringDowncase(alStr(x))
	} else {
		return nil
	}
}

// Length-indexed vector record #(vn kind elem-display len elem-type) for a declared `(vec T L)` / `(f64-vec L)`,
// or nil when the length is unusable.
func xaeT12sVnSty(kind string, edisp any, lx any, tpset any, esty any) any {
	l := xaeT12sLenSlot(lx, tpset)
	if (l == nil) {
		return nil
	} else {
		return []any{alSym("vn"), kind, edisp, l, esty}
	}
}

// Static type of an annotation: `sym`, a closed singleton set, a length-indexed or unindexed vector, a typed
// actor handle or a typed list, after resolving its outer alias layers; every other annotation is unknown (nil).
func xaeT12sEtySty(te any, smap any, tpset any) any {
	et := xaeT12sResolve(te, smap, tpset, 32)
	nm := xaeT12sNm(et)
	if (!(nm == nil)) {
		if (alEqual(nm, "sym") || alEqual(nm, "symbol")) {
			return []any{alSym("sym")}
		} else if alEqual(nm, "vec") {
			return []any{alSym("bare"), "vec", "vec"}
		} else if alTruthy(xaeTypedVecHeadP(nm)) {
			return []any{alSym("bare"), nm, nm}
		} else {
			return nil
		}
	} else if alTruthy(xaeT12QuoteTypeP(et)) {
		s := xaeT12SingletonName(et)
		if (s == nil) {
			return nil
		} else {
			return []any{alSym("syms"), []any{s}}
		}
	} else if (!(pairp(et) && alTruthy(xaeCaseProperP(et)))) {
		return nil
	} else {
		return xaeT12sEtyApp(et, xaeT12sHd(et), smap, tpset)
	}
}

// Static type of a type constructor application (the parameterized half of `xae-t12s-ety-sty`).
func xaeT12sEtyApp(et any, hd any, smap any, tpset any) any {
	args := alTail(et)
	n := xaeProperListLenLoop(alTail(et), 0)
	if (hd == nil) {
		return nil
	} else if alEqual(hd, "or") {
		ms := xaeT12SingletonMembers(xaeT12sResolveAll(args, smap, tpset, nil), nil)
		if (ms == nil) {
			return nil
		} else {
			return []any{alSym("syms"), xaeT12sUniq(ms, nil)}
		}
	} else if (alEqual(hd, "vec") && (n == 2)) {
		return xaeT12sVnSty(
			"vec",
			alCons(alSym("raw"), alHead(args)),
			alHead(alTail(args)),
			tpset,
			xaeT12sEtySty(alHead(args), smap, tpset),
		)
	} else if (alEqual(hd, "vec") && (n == 1)) {
		return []any{
			alSym("bare"),
			alCons(alSym("vec"), alHead(args)),
			"vec",
			xaeT12sEtySty(alHead(args), smap, tpset),
		}
	} else if (alTruthy(xaeTypedVecHeadP(hd)) && (n == 1)) {
		return xaeT12sVnSty(hd, nil, alHead(args), tpset, nil)
	} else if (alEqual(hd, "pid") && (n == 1)) {
		return xaeT12sWrap(alSym("pid"), xaeT12sEtySty(alHead(args), smap, tpset))
	} else if (alEqual(hd, "list") && (n == 1)) {
		return xaeT12sWrap(alSym("lst"), xaeT12sEtySty(alHead(args), smap, tpset))
	} else {
		return xaeT12eAppSty(et, hd, smap, tpset)
	}
}

// Substitutes alias type parameters (lowercase name -> argument) throughout an alias body, leaving quoted
// singletons untouched.
func xaeT12sSubst(e any, sub any) any {
	if symbolp(e) {
		k := xaeT12sNm(e)
		if ((!(k == nil)) && alHas(sub, k)) {
			return alGet(sub, k)
		} else {
			return e
		}
	} else if alTruthy(xaeT12QuoteTypeP(e)) {
		return e
	} else if pairp(e) {
		return alCons(xaeT12sSubst(alHead(e), sub), xaeT12sSubst(alTail(e), sub))
	} else {
		return e
	}
}

// Pairs alias type parameter names with the arguments of one alias application.
func xaeT12sSubMap(tps any, args any, acc any) any {
	if ((!pairp(tps)) || (!pairp(args))) {
		return acc
	} else {
		return xaeT12sSubMap(alTail(tps), alTail(args), alPut(acc, alHead(tps), alHead(args)))
	}
}

// Resolves the outer alias layers of an annotation WITHOUT ever raising: an alias applied to the wrong number of
// arguments, or a chain deeper than `depth` (a cycle), yields nil so the annotation stays unknown and the
// evaluator's own validation reports it in its usual order. Non-alias heads are returned unchanged.
func xaeT12sResolve(te any, smap any, tpset any, depth int64) any {
	if (depth <= 0) {
		return nil
	} else if symbolp(te) {
		s := xaeT12sNm(te)
		if ((s == nil) || alHas(tpset, s) || alTruthy(xaeSymBangP(te))) {
			return te
		} else {
			arec := xaeLookupAlias(s, smap)
			if (arec == nil) {
				return te
			} else if (!(alAt(arec, 0) == nil)) {
				return nil
			} else {
				return xaeT12sResolve(alAt(arec, 1), smap, tpset, alWrap((depth - 1)))
			}
		}
	} else if (pairp(te) &&
		alTruthy(xaeT12sNm(alHead(te))) &&
		alTruthy(xaeCaseProperP(te)) &&
		(!alTruthy(xaeSymBangP(alHead(te))))) {
		s := xaeT12sNm(alHead(te))
		arec := func() any { if alHas(tpset, s) { return nil }; return xaeLookupAlias(s, smap) }()
		if (arec == nil) {
			return te
		} else if (!(xaeProperListLenLoop(alAt(arec, 0), 0) == xaeProperListLenLoop(alTail(te), 0))) {
			return nil
		} else {
			return xaeT12sResolve(
				xaeT12sSubst(alAt(arec, 1), xaeT12sSubMap(alAt(arec, 0), alTail(te), map[any]any{})),
				smap,
				tpset,
				alWrap((depth - 1)),
			)
		}
	} else {
		return te
	}
}

// Resolves every member of a type list (an unresolvable member stays nil, so the list is not all singletons).
func xaeT12sResolveAll(xs any, smap any, tpset any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xaeT12sResolveAll(
			alTail(xs),
			smap,
			tpset,
			alCons(xaeT12sResolve(alHead(xs), smap, tpset, 32), acc),
		)
	}
}

// Static type of a surface annotation in a declaration scope (`tpset` holds the header's type parameters).
func xaeT12sDeclSty(texpr any, smap any, tpset any) any {
	return xaeT12sEtySty(texpr, smap, tpset)
}

// Tail-recursively push reversed elements of XS onto STK with space separators for O(N) O(1)-stack formatting.
// local
func xaeT12sFmtPushRev(rxs any, stk any) any {
	if (!pairp(rxs)) {
		return stk
	} else {
		s1 := alCons(alCons(1, alHead(rxs)), stk)
		s2 := func() any { if pairp(alTail(rxs)) { return alCons(alCons(0, " "), s1) }; return s1 }()
		return xaeT12sFmtPushRev(alTail(rxs), s2)
	}
}

// Iterative O(N) chunk builder for `xae-t12s-fmt`: work items are `(0 . literal-str)` or `(1 . type-expr)`.
// local
func xaeT12sFmtWork(stk any, acc any) string {
	if (!pairp(stk)) {
		return bytesConcat(reverse(acc))
	} else {
		item := alHead(stk)
		rem := alTail(stk)
		if (alHead(item) == 0) {
			return xaeT12sFmtWork(rem, alCons(alTail(item), acc))
		} else {
			t0 := alTail(item)
			if alTruthy(xaeT12QuoteTypeP(t0)) {
				return xaeT12sFmtWork(rem, alCons(stringDowncase(xaeFormatSexp(alHead(alTail(t0)))), alCons("'", acc)))
			} else if symbolp(t0) {
				s := func() any {
					if (t0 == nil) {
						return "nil"
					} else {
						d := stringDowncase(alStr(t0))
						if alEqual(d, "!pure") {
							return "()"
						} else {
							return d
						}
					}
				}()
				return xaeT12sFmtWork(rem, alCons(s, acc))
			} else if (!(pairp(t0) && alTruthy(xaeCaseProperP(t0)))) {
				return xaeT12sFmtWork(rem, alCons(stringDowncase(xaeFormatSexp(t0)), acc))
			} else if (alEqual(xaeT12sHd(t0), "fn") &&
				(xaeProperListLenLoop(t0, 0) == 4) &&
				alTruthy(xaeT12sPureEffP(nth(3, t0)))) {
				return xaeT12sFmtWork(
					xaeT12sFmtPushRev(
						[]any{nth(2, t0), alHead(alTail(t0)), alHead(t0)},
						alCons(alCons(0, ")"), rem),
					),
					alCons("(", acc),
				)
			} else {
				return xaeT12sFmtWork(xaeT12sFmtPushRev(reverse(t0), alCons(alCons(0, ")"), rem)), alCons("(", acc))
			}
		}
	}
}

// Space-separated display of a list of type expressions.
func xaeT12sFmtList(xs any, acc string) string {
	joined := xaeT12sFmtWork(xaeT12sFmtPushRev(reverse(xs), nil), nil)
	if alEqual(acc, "") {
		return joined
	} else if alEqual(joined, "") {
		return acc
	} else {
		return alCat(acc, " ", joined)
	}
}

// True for an effect clause that constrains nothing (`!pure` or `()`), which the compiler's display omits.
func xaeT12sPureEffP(x any) bool {
	return ((x == nil) || alEqual(xaeT12sNm(x), "!pure"))
}

// Compiler-style display of a type expression: lowercase names, `'s` singletons, `()` for a `!pure` effect
// argument and no effect clause on a pure `fn` type, so diagnostics read like the compiler's.
func xaeT12sFmt(t0 any) string {
	return xaeT12sFmtWork([]any{alCons(1, t0)}, nil)
}

// Lazily format a `'bare` display slot (string or deferred `(vec . elem-ast)`).
// local
func xaeT12sBareDisp(d any) string {
	if stringp(d) {
		return d
	} else {
		return alCat("(vec ", xaeT12sFmt(alTail(d)), ")")
	}
}

// Lazily format a `'vn` element display slot (nil, string, or deferred `(raw . elem-ast)`).
// local
func xaeT12sVnEdisp(d any) any {
	if (d == nil) {
		return nil
	} else if stringp(d) {
		return d
	} else {
		return xaeT12sFmt(alTail(d))
	}
}

// Display of one length slot: a count, a rigid parameter name, or `_` for an unbound flexible one.
func xaeT12sLenDisp(l any) string {
	if (l == nil) {
		return "_"
	} else if stringp(l) {
		return l
	} else {
		return alStr(l)
	}
}

// Display of a length-indexed vector type with an explicit length slot.
func xaeT12sVnDisp(s any, l any) string {
	ed := xaeT12sVnEdisp(alAt(s, 2))
	if (ed == nil) {
		return alCat("(", alAt(s, 1), " ", xaeT12sLenDisp(l), ")")
	} else {
		return alCat("(", alAt(s, 1), " ", ed, " ", xaeT12sLenDisp(l), ")")
	}
}

// Display of a closed singleton member list: `'get` for one member, `(or 'get 'post)` for several.
func xaeT12sSymsDisp(ms any) string {
	if (alTail(ms) == nil) {
		return alCat("'", alHead(ms))
	} else {
		return alCat("(or", xaeT12sSymsJoin(ms, ""), ")")
	}
}

// Collect ` 'member` chunks in O(N) time for `xae-t12s-syms-join`.
// local
func xaeT12sSymsParts(ms any, acc any) any {
	if (!pairp(ms)) {
		return reverse(acc)
	} else {
		return xaeT12sSymsParts(alTail(ms), alCons(alHead(ms), alCons(" '", acc)))
	}
}

// Appends ` 'member` for every singleton member.
func xaeT12sSymsJoin(ms any, acc string) string {
	if (!pairp(ms)) {
		return acc
	} else {
		return alCat(acc, bytesConcat(xaeT12sSymsParts(ms, nil)))
	}
}

// Compiler-style display of a static type record.
func xaeT12sDisp(s any) string {
	tg := xaeT12sTag(s)
	if alEq(tg, alSym("sym")) {
		return "sym"
	} else if alEq(tg, alSym("syms")) {
		return xaeT12sSymsDisp(alAt(s, 1))
	} else if alEq(tg, alSym("vn")) {
		return xaeT12sVnDisp(s, alAt(s, 3))
	} else if alEq(tg, alSym("bare")) {
		return xaeT12sBareDisp(alAt(s, 1))
	} else if alEq(tg, alSym("pid")) {
		return alCat("(pid ", xaeT12sDisp(alAt(s, 1)), ")")
	} else if alEq(tg, alSym("lst")) {
		return alCat("(list ", xaeT12sDisp(alAt(s, 1)), ")")
	} else {
		return "any"
	}
}

// Display of the source type when it cannot flow into closed singleton members `tms`, or nil when it flows (or
// is unknown): a plain `sym` never narrows to a singleton, and a set with an extra member is refused whole.
func xaeT12sSymBad(tms any, s any) any {
	tg := xaeT12sTag(s)
	if alEq(tg, alSym("sym")) {
		return "sym"
	} else if (alEq(tg, alSym("syms")) && (!(alTruthy(xaeT12sSubsetP(alAt(s, 1), tms))))) {
		return xaeT12sDisp(s)
	} else {
		return nil
	}
}

// Join of two branch types: equal types stay, two singleton sets form their union, a singleton set and `sym`
// widen to `sym`, and two nominal effect types of one struct (or two function references) union their effect lower
// bounds, as the compiler's covariant effect join does; every other pairing is unknown.
func xaeT12sJoin(a any, b any) any {
	ta := xaeT12sTag(a)
	tb := xaeT12sTag(b)
	if ((ta == nil) || (tb == nil)) {
		return nil
	} else if alEqual(a, b) {
		return a
	} else if (alEq(ta, alSym("bare")) &&
		alEq(tb, alSym("bare")) &&
		alEqual(alAt(a, 2), alAt(b, 2)) &&
		alEqual(xaeT12sBareDisp(alAt(a, 1)), xaeT12sBareDisp(alAt(b, 1)))) {
		return a
	} else if (alEq(ta, alSym("syms")) && alEq(tb, alSym("syms"))) {
		return []any{alSym("syms"), xaeT12sUniq(append(alAt(a, 1), alAt(b, 1)), nil)}
	} else if (alEq(ta, alSym("syms")) && alEq(tb, alSym("sym"))) {
		return b
	} else if (alEq(ta, alSym("sym")) && alEq(tb, alSym("syms"))) {
		return a
	} else if (alEq(ta, alSym("nom")) && alEq(tb, alSym("nom")) && alEqual(alAt(a, 1), alAt(b, 1))) {
		return []any{alSym("nom"), alAt(a, 1), xaeT12eUnion(alAt(a, 2), alAt(b, 2))}
	} else if (alEq(ta, alSym("fnref")) && alEq(tb, alSym("fnref"))) {
		return []any{alSym("fnref"), xaeT12eUnion(alAt(a, 1), alAt(b, 1))}
	} else {
		return nil
	}
}

// True when a type mentions a header length parameter by name (as opposed to a literal count) anywhere.
func xaeT12sHasVarP(s any) bool {
	tg := xaeT12sTag(s)
	if alEq(tg, alSym("vn")) {
		return stringp(alAt(s, 3))
	} else if (alEq(tg, alSym("pid")) || alEq(tg, alSym("lst"))) {
		return xaeT12sHasVarP(alAt(s, 1))
	} else {
		return nil
	}
}

// Length-mismatch clause the compiler appends to an argument error (`length mismatch: n vs 2` when a rigid
// parameter is involved, `vector length mismatch: expected 2, got 3` for two counts).
func xaeT12sLenMsg(want any, got any) string {
	if (stringp(want) || stringp(got)) {
		return alCat("length mismatch: ", xaeT12sLenDisp(want), " vs ", xaeT12sLenDisp(got))
	} else {
		return alCat("vector length mismatch: expected ", xaeT12sLenDisp(want), ", got ", xaeT12sLenDisp(got))
	}
}

// Flow of one argument type `s` into length-indexed parameter `p` under the call's flexible length bindings.
// Returns (values error-text-or-nil bindings): an unindexed vector of the same kind is refused, and a length
// that disagrees with the parameter's literal or already-bound flexible length is a mismatch.
func xaeT12sVnArg(p any, s any, binds any) any {
	tg := xaeT12sTag(s)
	pl := alAt(p, 3)
	if (alEq(tg, alSym("bare")) && alEqual(alAt(s, 2), alAt(p, 1))) {
		return alValues(alCat("expected ", xaeT12sVnDisp(p, func() any { if stringp(pl) { return alGet(binds, pl) }; return pl }()), ", got ", xaeT12sBareDisp(alAt(s, 1))), binds)
	} else if (alEq(tg, alSym("vn")) && alEqual(alAt(s, 1), alAt(p, 1))) {
		cur := func() any { if stringp(pl) { return alGet(binds, pl) }; return pl }()
		sl := alAt(s, 3)
		if (cur == nil) {
			return alValues(nil, alPut(binds, pl, sl))
		} else if alEqual(cur, sl) {
			return alValues(nil, binds)
		} else {
			return alValues(alCat("expected ", xaeT12sVnDisp(p, cur), ", got ", xaeT12sDisp(s), "; ", xaeT12sLenMsg(cur, sl)), binds)
		}
	} else {
		return alValues(nil, binds)
	}
}

// Error text when a returned type `s` cannot flow into declared return type `r`, else nil. Inside its own
// definition a length parameter is rigid, so only the identical length (or count) is accepted.
func xaeT12sRetBad(r any, s any) any {
	tr := xaeT12sTag(r)
	ts := xaeT12sTag(s)
	if alEq(tr, alSym("syms")) {
		bad := xaeT12sSymBad(alAt(r, 1), s)
		if (bad == nil) {
			return nil
		} else {
			return alCat("expected ", xaeT12sDisp(r), ", got ", bad)
		}
	} else if (!(alEq(tr, alSym("vn")))) {
		return nil
	} else if (alEq(ts, alSym("bare")) && alEqual(alAt(s, 2), alAt(r, 1))) {
		return alCat("expected ", xaeT12sDisp(r), ", got ", xaeT12sBareDisp(alAt(s, 1)))
	} else if (alEq(ts, alSym("vn")) &&
		alEqual(alAt(s, 1), alAt(r, 1)) &&
		(!(alEqual(alAt(s, 3), alAt(r, 3))))) {
		return alCat("expected ", xaeT12sDisp(r), ", got ", xaeT12sDisp(s))
	} else {
		return nil
	}
}

// True when a parameter list is not a fixed positional list (an `&rest`-style marker or a dotted tail), so
// positional argument checks are skipped for it.
func xaeT12sVariadicP(ps any) bool {
	if (ps == nil) {
		return nil
	} else if (!pairp(ps)) {
		return true
	} else if (symbolp(alHead(ps)) &&
		(!(alHead(ps) == nil)) &&
		(alLen(alStr(alHead(ps))) > 0) &&
		(alAt(alStr(alHead(ps)), 0) == 38)) {
		return true
	} else {
		return xaeT12sVariadicP(alTail(ps))
	}
}

// Static types of a parameter list's annotations in positional order (nil for an untyped parameter).
func xaeT12sParamStys(ps any, smap any, tpset any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xaeT12sParamStys(
			alTail(ps),
			smap,
			tpset,
			alCons(func() any { if (pairp(p) && pairp(alTail(p))) { return xaeT12sDeclSty(alHead(alTail(p)), smap, tpset) }; return nil }(), acc),
		)
	}
}

// Declared return annotation following `->` at the head of a definition tail, or nil.
func xaeT12sRetTexpr(rest any) any {
	if (pairp(rest) && alEqual(xaeT12sNm(alHead(rest)), "->") && pairp(alTail(rest))) {
		return alHead(alTail(rest))
	} else {
		return nil
	}
}

// Static type of a declared return annotation. The evaluator reads a 2-element `(T pred)` whose second element
// is a predicate (it mentions `result` or has a predicate head) as a return contract, not a type application,
// so such an annotation is left unknown here; nil when absent.
func xaeT12sRetSty(rt any, smap any, tpset any) any {
	if ((rt == nil) || alTruthy(xaeT12sRetContractP(rt))) {
		return nil
	} else {
		return xaeT12sDeclSty(rt, smap, tpset)
	}
}

// True for a 2-element return annotation the evaluator reads as a `(T pred)` return contract.
func xaeT12sRetContractP(rt any) bool {
	return (pairp(rt) &&
		(xaeProperListLenLoop(rt, 0) == 2) &&
		(alEqual(xaeT12sNm(alHead(alTail(rt))), "result") ||
			(pairp(alHead(alTail(rt))) &&
				(alTruthy(xaeRetMentionsResultP(alHead(alTail(rt)))) ||
					alTruthy(xaeRetPredHeadP(alHead(alTail(rt))))))))
}

// Signature record #(tpset param-types return-type arity raw-param-annotations) of one top-level definition, or
// `dup` for a definition whose parameter list is not positional.
func xaeT12sSig(f any, smap any) any {
	hinfo := xaeParseFnHdr(alHead(alTail(f)))
	tpset := alAt(hinfo, 2)
	ps := nth(2, f)
	rt := xaeT12sRetTexpr(alTail(alTail(alTail(f))))
	if alTruthy(xaeT12sVariadicP(ps)) {
		return alSym("dup")
	} else {
		return []any{
			tpset,
			xaeT12sParamStys(ps, smap, tpset, nil),
			xaeT12sRetSty(rt, smap, tpset),
			xaeProperListLenLoop(ps, 0),
			xaeT12RawParamTys(ps, nil),
		}
	}
}

// True for the four function definition heads.
func xaeT12sDefHeadP(hn any) bool {
	return (alEqual(hn, "def") ||
		alEqual(hn, "def-") ||
		alEqual(hn, "defun") ||
		alEqual(hn, "defun-local"))
}

// Name a definition form binds, or nil when its header is malformed.
func xaeT12sDefName(f any) any {
	if (pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
		h := alHead(alTail(f))
		if alTruthy(xaeT12sNm(h)) {
			return xaeT12sNm(h)
		} else if pairp(h) {
			return xaeT12sNm(alHead(h))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Counts every definition name anywhere in the program (nested bodies, `impl` blocks and data included), so a
// name bound more than once is never checked against one of its signatures.
func xaeT12sCountDefs(stk any, acc any) any {
	if (!pairp(stk)) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (!pairp(x)) {
			return xaeT12sCountDefs(rem, acc)
		} else if (alTruthy(xaeT12sDefHeadP(xaeT12sHd(x))) && (!(xaeT12sDefName(x) == nil))) {
			nm := xaeT12sDefName(x)
			return xaeT12sCountDefs(alCons(alTail(x), rem), alPut(acc, nm, alWrap((1 + alMapGetOr(acc, nm, 0)))))
		} else if (alEqual(xaeT12sHd(x), "data") && pairp(alTail(x))) {
			return xaeT12sCountDefs(rem, xaeT12sCountVariants(alTail(alTail(x)), acc))
		} else {
			return xaeT12sCountDefs(alCons(alHead(x), alCons(alTail(x), rem)), acc)
		}
	}
}

// Counts the constructor name of every variant of a `data` form like a definition, so a struct constructor
// signature never stands in for a same-named ADT constructor.
func xaeT12sCountVariants(vs any, acc any) any {
	if (!pairp(vs)) {
		return acc
	} else {
		nm := func() any { if pairp(alHead(vs)) { return xaeT12sNm(alHead(alHead(vs))) }; return xaeT12sNm(alHead(vs)) }()
		return xaeT12sCountVariants(
			alTail(vs),
			func() any { if (nm == nil) { return acc }; return alPut(acc, nm, alWrap((1 + alMapGetOr(acc, nm, 0)))) }(),
		)
	}
}

// Collects the signature of every top-level definition (inside `progn`, `module` and `__xa_mod_top` wrappers).
func xaeT12sCollect(forms any, smap any, counts any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		hn := xaeT12sHd(f)
		if ((alEqual(hn, "progn") || alEqual(hn, "module")) && alTruthy(xaeCaseProperP(f))) {
			return xaeT12sCollect(alTail(forms), smap, counts, xaeT12sCollect(alTail(f), smap, counts, acc))
		} else if (alEqual(hn, "__xa_mod_top") && (xaeProperListLenLoop(f, 0) >= 3)) {
			return xaeT12sCollect(alTail(forms), smap, counts, xaeT12sCollect([]any{nth(2, f)}, smap, counts, acc))
		} else if (alTruthy(xaeT12sDefHeadP(hn)) && (!(xaeT12sDefName(f) == nil))) {
			nm := xaeT12sDefName(f)
			return xaeT12sCollect(
				alTail(forms),
				smap,
				counts,
				alPut(acc, nm, func() any { if (alMapGetOr(counts, nm, 0) > 1) { return alSym("dup") }; return xaeT12sSig(f, smap) }()),
			)
		} else {
			return xaeT12sCollect(alTail(forms), smap, counts, acc)
		}
	}
}

// Context record: #(enclosing-function-name-or-nil tpset fsigs smap def-counts effmap). A nil name (top-level code) disables checks.
func xaeT12sCxFn(cx any) any {
	return alAt(cx, 0)
}

// Header type parameters in scope.
func xaeT12sCxTps(cx any) any {
	return alAt(cx, 1)
}

// Collected top-level signatures.
func xaeT12sCxSigs(cx any) any {
	return alAt(cx, 2)
}

// Declaration map for alias expansion.
func xaeT12sCxSmap(cx any) any {
	return alAt(cx, 3)
}

// Definition name -> number of definitions of that name anywhere in the program.
func xaeT12sCxCounts(cx any) any {
	return alAt(cx, 4)
}

// Top-level function name -> lower bound on the effects its body performs (`xa_eval_t12e.aln`).
func xaeT12sCxEffmap(cx any) any {
	return alAt(cx, 5)
}

// Usable signature of an unshadowed call head with `argc` arguments, or nil.
func xaeT12sCallSig(hn any, args any, env any, cx any) any {
	if alHas(env, hn) {
		return nil
	} else {
		sig := alGet(xaeT12sCxSigs(cx), hn)
		if (vecp(sig) && (alAt(sig, 3) == xaeProperListLenLoop(args, 0))) {
			return sig
		} else {
			return nil
		}
	}
}

// True when an unshadowed builtin head is in effect: no local binding and no user definition of that name.
func xaeT12sBiP(hn any, env any, cx any) bool {
	return ((!(alHas(env, hn))) && (!(alHas(xaeT12sCxSigs(cx), hn))))
}

// Element count of a literal list argument (`nil`, `'(...)`, an unshadowed `(list ...)`), mirroring the
// compiler's `xa-gtyp-lit-list-len`, or nil.
func xaeT12sLitListLen(x any, env any, cx any) any {
	if (x == nil) {
		return 0
	} else if (!pairp(x)) {
		return nil
	} else if alTruthy(xaeT12QuoteTypeP(x)) {
		q := alHead(alTail(x))
		if (q == nil) {
			return 0
		} else if (pairp(q) && alTruthy(xaeCaseProperP(q))) {
			return xaeProperListLenLoop(q, 0)
		} else {
			return nil
		}
	} else if (alEqual(xaeT12sHd(x), "list") &&
		alTruthy(xaeCaseProperP(x)) &&
		alTruthy(xaeT12sBiP("list", env, cx))) {
		return xaeProperListLenLoop(alTail(x), 0)
	} else {
		return nil
	}
}

// Packed kind constructed by a 1-argument `<kind>-from-list`, or nil.
func xaeT12sFromlistKind(hn string) any {
	n := alLen(hn)
	if ((n > 10) &&
		alEqual(alSub(hn, alWrap((n - 10)), n), "-from-list") &&
		alTruthy(xaeTypedVecHeadP(alSub(hn, 0, alWrap((n - 10)))))) {
		return alSub(hn, 0, alWrap((n - 10)))
	} else {
		return nil
	}
}

// Packed kind constructed by a 2-argument `<kind>-make`, or nil.
func xaeT12sMakeKind(hn string) any {
	n := alLen(hn)
	if ((n > 5) &&
		alEqual(alSub(hn, alWrap((n - 5)), n), "-make") &&
		alTruthy(xaeTypedVecHeadP(alSub(hn, 0, alWrap((n - 5)))))) {
		return alSub(hn, 0, alWrap((n - 5)))
	} else {
		return nil
	}
}

// Packed kind of a length-preserving elementwise builtin, whose result has its first argument's length.
func xaeT12sKeeplenKind(hn string) any {
	if (alEqual(hn, "f64-vec-add") || alEqual(hn, "f64-vec-mul") || alEqual(hn, "f64-vec-scale")) {
		return "f64-vec"
	} else if (alEqual(hn, "f32-vec-add") || alEqual(hn, "f32-vec-scale")) {
		return "f32-vec"
	} else if alEqual(hn, "i32-vec-add") {
		return "i32-vec"
	} else {
		return nil
	}
}

// Type of a packed-vector builtin result: a literal length infers `(kind N)`, a non-literal one the unindexed
// kind, and an elementwise op keeps its first argument's length; nil for every other call.
func xaeT12sPackedSty(hn any, args any, env any, cx any) any {
	n := xaeProperListLenLoop(args, 0)
	fk := xaeT12sFromlistKind(hn)
	mk := xaeT12sMakeKind(hn)
	kk := xaeT12sKeeplenKind(hn)
	if ((!(fk == nil)) && (n == 1)) {
		l := xaeT12sLitListLen(alHead(args), env, cx)
		if ((!(l == nil)) && (l <= 1048576)) {
			return []any{alSym("vn"), fk, nil, l}
		} else {
			return []any{alSym("bare"), fk, fk}
		}
	} else if ((!(mk == nil)) && (n == 2)) {
		l := alHead(args)
		if (numberp(l) && (!f64p(l)) && (l >= 0) && (l <= 1048576)) {
			return []any{alSym("vn"), mk, nil, l}
		} else if alTruthy(xaeT21MaybeLenExprP(l)) {
			return nil
		} else {
			return []any{alSym("bare"), mk, mk}
		}
	} else if ((!(kk == nil)) && (n == 2)) {
		s0 := xaeT12sSty(alHead(args), env, cx)
		if (alEq(xaeT12sTag(s0), alSym("vn")) && alEqual(alAt(s0, 1), kk)) {
			return []any{alSym("vn"), kk, nil, alAt(s0, 3)}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Flexible length bindings a call establishes, ignoring mismatches (the walker reports those).
func xaeT12sCallBinds(pstys any, args any, env any, cx any, binds any) any {
	if ((!pairp(pstys)) || (!pairp(args))) {
		return binds
	} else {
		p := alHead(pstys)
		if alEq(xaeT12sTag(p), alSym("vn")) {
			_, b2 := xaeT12sVnArg(p, xaeT12sSty(alHead(args), env, cx), binds)
			return xaeT12sCallBinds(alTail(pstys), alTail(args), env, cx, b2)
		} else {
			return xaeT12sCallBinds(alTail(pstys), alTail(args), env, cx, binds)
		}
	}
}

// Result type of a call to a user definition: its declared return type, with a returned length parameter
// resolved through the call's bindings; a type that still mentions a parameter is unknown, and so is a declared
// `any` result (the compiler types such a call from the definition's body, not as gradual `any`).
func xaeT12sCallRet(sig any, args any, env any, cx any) any {
	r := alAt(sig, 2)
	if alEq(xaeT12sTag(r), alSym("any")) {
		return nil
	} else if (!alTruthy(xaeT12sHasVarP(r))) {
		return r
	} else if (alEq(xaeT12sTag(r), alSym("vn")) && stringp(alAt(r, 3))) {
		l := alGet(xaeT12sCallBinds(alAt(sig, 1), args, env, cx, map[any]any{}), alAt(r, 3))
		if (l == nil) {
			return nil
		} else {
			return []any{alSym("vn"), alAt(r, 1), alAt(r, 2), l}
		}
	} else {
		return nil
	}
}

// Common element type of a homogeneous `(list ...)` literal, or nil when any element differs or is unknown: the
// compiler keeps a heterogeneous literal's element types positionally, so `car` of one is its FIRST element's
// type, never a join of all of them.
func xaeT12sJoinAll(xs any, env any, cx any, acc any) any {
	if (!pairp(xs)) {
		return acc
	} else if alEqual(acc, xaeT12sSty(alHead(xs), env, cx)) {
		return xaeT12sJoinAll(alTail(xs), env, cx, acc)
	} else {
		return nil
	}
}

// Last element of a non-empty proper list.
func xaeT12sLast(xs any) any {
	if pairp(alTail(xs)) {
		return xaeT12sLast(alTail(xs))
	} else {
		return alHead(xs)
	}
}

// Static type of a compound expression with an unshadowed symbol head.
func xaeT12sStyForm(hn string, args any, env any, cx any) any {
	sig := xaeT12sCallSig(hn, args, env, cx)
	if (!(sig == nil)) {
		return xaeT12sCallRet(sig, args, env, cx)
	} else if alHas(xaeT12sCxSigs(cx), hn) {
		return nil
	} else if alEqual(hn, "if") {
		if (pairp(args) && pairp(alTail(args)) && pairp(alTail(alTail(args)))) {
			return xaeT12sJoin(
				xaeT12sSty(alHead(alTail(args)), xaeT12sNarrow(alHead(args), true, env, cx), cx),
				xaeT12sSty(nth(2, args), xaeT12sNarrow(alHead(args), nil, env, cx), cx),
			)
		} else {
			return nil
		}
	} else if alEqual(hn, "progn") {
		if pairp(args) {
			return xaeT12sSty(xaeT12sLast(args), env, cx)
		} else {
			return nil
		}
	} else if alEqual(hn, "cond") {
		return xaeT12sCondSty(args, env, cx, nil)
	} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
		if (pairp(args) && pairp(alTail(args))) {
			return xaeT12sSty(xaeT12sLast(alTail(args)), xaeT12sLetEnv(hn, alHead(args), env, cx), cx)
		} else {
			return nil
		}
	} else if (alEqual(hn, "list") && pairp(args)) {
		l := xaeT12sWrap(
			alSym("lst"),
			xaeT12sJoinAll(alTail(args), env, cx, xaeT12sSty(alHead(args), env, cx)),
		)
		if (l == nil) {
			return xaeT12eLitSty(hn, args, env, cx)
		} else {
			return l
		}
	} else if (alEqual(hn, "car") && pairp(args) && (alTail(args) == nil)) {
		s := xaeT12sSty(alHead(args), env, cx)
		if alEq(xaeT12sTag(s), alSym("lst")) {
			return alAt(s, 1)
		} else {
			return nil
		}
	} else if alEqual(hn, "lambda") {
		return xaeT12eLambdaSty(args, env, cx)
	} else if alEqual(hn, "vec") {
		return xaeT12eLitSty(hn, args, env, cx)
	} else {
		c := xaeT12eCtorSty(hn, args, env, cx)
		if (c == nil) {
			return xaeT12sPackedSty(hn, args, env, cx)
		} else {
			return c
		}
	}
}

// True for a `cond` test that always holds: an unshadowed `t` or `else`, or a number or string literal.
func xaeT12sUncondP(c any, env any) bool {
	return (numberp(c) ||
		stringp(c) ||
		((alEq(c, true) || alEqual(xaeT12sNm(c), "t") || alEqual(xaeT12sNm(c), "else")) &&
			(!(alHas(env, xaeT12sNm(c))))))
}

// Join of the returned arms of a `cond` up to its first unconditional clause, narrowing each arm by its test and
// later arms by the negation of earlier ones; unknown when no unconditional clause ends it (the value may be nil).
func xaeT12sCondSty(cls any, env any, cx any, acc any) any {
	if (!pairp(cls)) {
		return nil
	} else if (!(pairp(alHead(cls)) && pairp(alTail(alHead(cls))))) {
		return nil
	} else {
		cl := alHead(cls)
		s := xaeT12sSty(xaeT12sLast(alTail(cl)), xaeT12sNarrow(alHead(cl), true, env, cx), cx)
		j := func() any { if (acc == nil) { return s }; return xaeT12sJoin(acc, s) }()
		if (j == nil) {
			return nil
		} else if alTruthy(xaeT12sUncondP(alHead(cl), env)) {
			return j
		} else {
			return xaeT12sCondSty(alTail(cls), xaeT12sNarrow(alHead(cl), nil, env, cx), cx, j)
		}
	}
}

// Static type of an expression under scope `env` (lowercase name -> type or nil), or nil when unknown.
func xaeT12sSty(e any, env any, cx any) any {
	if symbolp(e) {
		if (e == nil) {
			return nil
		} else if alHas(env, stringDowncase(alStr(e))) {
			return alGet(env, stringDowncase(alStr(e)))
		} else {
			return xaeT12eSymSty(stringDowncase(alStr(e)), cx)
		}
	} else if (!pairp(e)) {
		return nil
	} else if (alTruthy(xaeT12QuoteTypeP(e)) && (!(alHas(env, "quote")))) {
		s := xaeT12SingletonName(e)
		if (s == nil) {
			return nil
		} else {
			return []any{alSym("syms"), []any{s}}
		}
	} else {
		hn := xaeT12sHd(e)
		if ((hn == nil) || alHas(env, hn)) {
			return nil
		} else {
			return xaeT12sStyForm(hn, alTail(e), env, cx)
		}
	}
}

// Forgets the static type of every scoped name an expression mentions (names it never binds are left alone),
// the conservative fallback for a test this audit does not model: the compiler may narrow those names there.
func xaeT12sDropMentioned(stk any, env any) any {
	if ((!pairp(stk)) || (alLen(env) == 0)) {
		return env
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			k := xaeT12sNm(x)
			return xaeT12sDropMentioned(
				rem,
				func() any { if ((!(k == nil)) && (!(alGet(env, k) == nil))) { return alPut(env, k, nil) }; return env }(),
			)
		} else if pairp(x) {
			return xaeT12sDropMentioned(alCons(alHead(x), alCons(alTail(x), rem)), env)
		} else if vecp(x) {
			return xaeT12sDropMentioned(append(xaeVecToList(x, 0, alLen(x), nil), rem), env)
		} else {
			return xaeT12sDropMentioned(rem, env)
		}
	}
}

// Marks a scope as possibly unreachable: the compiler may prove a branch dead (its narrowed local becomes the
// bottom type) and then accepts anything there, so every check under a marked scope is skipped. The key is a
// string no source symbol can spell.
func xaeT12sDead(env any) any {
	return alPut(env, " dead", true)
}

// True when a scope is marked possibly unreachable.
func xaeT12sDeadP(env any) bool {
	return alHas(env, " dead")
}

// True when an expression mentions any name bound in the local scope (a parameter or binder of any type).
func xaeT12sMentionsLocalP(stk any, env any) bool {
	if ((!pairp(stk)) || (alLen(env) == 0)) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			if ((!(x == nil)) && alHas(env, stringDowncase(alStr(x)))) {
				return true
			} else {
				return xaeT12sMentionsLocalP(rem, env)
			}
		} else if pairp(x) {
			return xaeT12sMentionsLocalP(alCons(alHead(x), alCons(alTail(x), rem)), env)
		} else if vecp(x) {
			return xaeT12sMentionsLocalP(append(xaeVecToList(x, 0, alLen(x), nil), rem), env)
		} else {
			return xaeT12sMentionsLocalP(rem, env)
		}
	}
}

// Narrowing of a local through `(eq x 's)` / `(equal x 's)`, mirroring the compiler's `xa-sym-narrow-eq`: the
// true branch keeps only `'s`, the false branch drops it from a closed set, and a plain `sym` becomes `'s` on the
// true branch only. A branch the test proves unreachable is marked dead, as is either branch of a test on a local
// whose type this audit does not track (a nullable or otherwise unmodeled closed set may make it dead).
func xaeT12sNarrowEq(c any, pol bool, env any) any {
	pr := xaeT12EqPair(alTail(c))
	if (pr == nil) {
		if alTruthy(xaeT12sMentionsLocalP([]any{c}, env)) {
			return xaeT12sDead(env)
		} else {
			return env
		}
	} else if (!(alHas(env, alHead(pr)))) {
		return env
	} else {
		k := alHead(pr)
		nm := alTail(pr)
		ty := alGet(env, k)
		tg := xaeT12sTag(ty)
		if (ty == nil) {
			return xaeT12sDead(env)
		} else if alEq(tg, alSym("sym")) {
			if alTruthy(pol) {
				return alPut(env, k, []any{alSym("syms"), []any{nm}})
			} else {
				return env
			}
		} else if (alEq(tg, alSym("syms")) && alTruthy(pol)) {
			if alTruthy(xaeT12MemP(nm, alAt(ty, 1))) {
				return alPut(env, k, []any{alSym("syms"), []any{nm}})
			} else {
				return xaeT12sDead(env)
			}
		} else if alEq(tg, alSym("syms")) {
			rest := xaeT12DropMem(nm, alAt(ty, 1), nil)
			if (rest == nil) {
				return xaeT12sDead(env)
			} else {
				return alPut(env, k, []any{alSym("syms"), rest})
			}
		} else {
			return alPut(env, k, nil)
		}
	}
}

// Comparison builtins: their result says nothing about any argument's type, so the compiler never narrows on them.
func xaeT12sCmpHeadP(hn string) bool {
	return (alEqual(hn, "<") ||
		alEqual(hn, ">") ||
		alEqual(hn, "<=") ||
		alEqual(hn, ">=") ||
		alEqual(hn, "=") ||
		alEqual(hn, "fx<") ||
		alEqual(hn, "fx>") ||
		alEqual(hn, "fx<=") ||
		alEqual(hn, "fx>=") ||
		alEqual(hn, "fx=") ||
		alEqual(hn, "f64<") ||
		alEqual(hn, "f64>") ||
		alEqual(hn, "f64<=") ||
		alEqual(hn, "f64>=") ||
		alEqual(hn, "f64="))
}

// True for a test the compiler cannot narrow on: a comparison, or a call to a local or user-defined function
// (only builtin type predicates, `null`, equality and generated struct/ADT predicates narrow).
func xaeT12sInertTestP(hn string, env any, cx any) bool {
	return (alHas(env, hn) || alHas(xaeT12sCxSigs(cx), hn) || alTruthy(xaeT12sCmpHeadP(hn)))
}

// Collect the proper prefix of `cs` in reverse order into `acc` without crashing on improper lists.
// local
func xaeT12sRevPrefix(cs any, acc any) any {
	if (!pairp(cs)) {
		return acc
	} else {
		return xaeT12sRevPrefix(alTail(cs), alCons(alHead(cs), acc))
	}
}

// Push reversed operand list `rcs` onto `stk` tagged with polarity `pol`.
// local
func xaeT12sPushPol(rcs any, pol bool, stk any) any {
	if (rcs == nil) {
		return stk
	} else {
		return xaeT12sPushPol(alTail(rcs), pol, alCons(alCons(alHead(rcs), pol), stk))
	}
}

// Explicit-stack worker narrowing a branch scope across `eq`/`equal`, `not`, `and`, `or`, and inert/constant tests.
// local
func xaeT12sNarrowWork(stk any, env any, cx any) any {
	if ((stk == nil) || alTruthy(xaeT12sDeadP(env))) {
		return env
	} else {
		c := alHead(alHead(stk))
		pol := alTail(alHead(stk))
		rest := alTail(stk)
		hn := xaeT12sHd(c)
		if (c == nil) {
			return xaeT12sNarrowWork(
				rest,
				func() any { if alTruthy(pol) { return xaeT12sDead(env) }; return env }(),
				cx,
			)
		} else if symbolp(c) {
			return xaeT12sNarrowWork(
				rest,
				func() any {
					if alHas(env, stringDowncase(alStr(c))) {
						return xaeT12sDropMentioned([]any{c}, env)
					} else if alTruthy(pol) {
						return env
					} else {
						return xaeT12sDead(env)
					}
				}(),
				cx,
			)
		} else if (!pairp(c)) {
			return xaeT12sNarrowWork(
				rest,
				func() any { if alTruthy(pol) { return env }; return xaeT12sDead(env) }(),
				cx,
			)
		} else if (hn == nil) {
			return xaeT12sNarrowWork(rest, xaeT12sDead(env), cx)
		} else if alTruthy(xaeT12sInertTestP(hn, env, cx)) {
			return xaeT12sNarrowWork(rest, xaeT12sDropMentioned([]any{c}, env), cx)
		} else if (alEqual(hn, "eq") || alEqual(hn, "equal")) {
			return xaeT12sNarrowWork(rest, xaeT12sNarrowEq(c, pol, env), cx)
		} else if (alEqual(hn, "not") && pairp(alTail(c)) && (alTail(alTail(c)) == nil)) {
			return xaeT12sNarrowWork(alCons(alCons(alHead(alTail(c)), (!alTruthy(pol))), rest), env, cx)
		} else if (alEqual(hn, "and") && alTruthy(pol)) {
			return xaeT12sNarrowWork(xaeT12sPushPol(xaeT12sRevPrefix(alTail(c), nil), true, rest), env, cx)
		} else if (alEqual(hn, "or") && (!alTruthy(pol))) {
			return xaeT12sNarrowWork(xaeT12sPushPol(xaeT12sRevPrefix(alTail(c), nil), nil, rest), env, cx)
		} else if alTruthy(xaeT12sMentionsLocalP([]any{c}, env)) {
			return xaeT12sNarrowWork(rest, xaeT12sDead(env), cx)
		} else {
			return xaeT12sNarrowWork(rest, env, cx)
		}
	}
}

// Scope of one branch of a test. `eq`/`equal` against a quoted symbol, `not`, a conjunction on its true branch
// and a disjunction on its false branch are modeled; an inert test forgets the names it mentions; any other test
// (a type predicate, `null`, a struct predicate, ...) that mentions a local may prove the branch dead, so the
// branch is marked dead. A constant test marks its never-taken branch dead.
func xaeT12sNarrow(c any, pol bool, env any, cx any) any {
	if alTruthy(xaeT12sDeadP(env)) {
		return env
	} else {
		return xaeT12sNarrowWork([]any{alCons(c, pol)}, env, cx)
	}
}

// Binds one parameter or typed binder: a bare name is unknown, `(x T ...)` takes its declared type.
func xaeT12sBindParam(p any, env any, cx any) any {
	if alTruthy(xaeT12sNm(p)) {
		return alPut(env, xaeT12sNm(p), nil)
	} else if (pairp(p) && alTruthy(xaeT12sNm(alHead(p))) && pairp(alTail(p))) {
		return alPut(env, xaeT12sNm(alHead(p)), xaeT12sDeclSty(alHead(alTail(p)), xaeT12sCxSmap(cx), xaeT12sCxTps(cx)))
	} else {
		return env
	}
}

// Scope of a definition's parameters: as `xae-t12s-bind-params`, except that a parameter of a positional parameter
// list that is untyped or declared `any` is gradual `any` (the compiler types it so; a `let` binder or a return
// annotated `any` keeps its initializer's type instead), which the effect-claim checks rely on.
func xaeT12sBindDefParams(ps any, env any, cx any) any {
	if alTruthy(xaeT12sVariadicP(ps)) {
		return xaeT12sBindParams(ps, env, cx)
	} else {
		return xaeT12sBindDefLoop(ps, env, cx)
	}
}

// Worker of `xae-t12s-bind-def-params`.
func xaeT12sBindDefLoop(ps any, env any, cx any) any {
	if (!pairp(ps)) {
		return env
	} else if alTruthy(xaeT12sNm(alHead(ps))) {
		return xaeT12sBindDefLoop(alTail(ps), alPut(env, xaeT12sNm(alHead(ps)), []any{alSym("any")}), cx)
	} else if (pairp(alHead(ps)) &&
		alTruthy(xaeT12sNm(alHead(alHead(ps)))) &&
		pairp(alTail(alHead(ps))) &&
		alEqual(xaeT12sNm(xaeT12sResolve(alHead(alTail(alHead(ps))), xaeT12sCxSmap(cx), xaeT12sCxTps(cx), 32)), "any")) {
		return xaeT12sBindDefLoop(
			alTail(ps),
			alPut(env, xaeT12sNm(alHead(alHead(ps))), []any{alSym("any")}),
			cx,
		)
	} else {
		return xaeT12sBindDefLoop(alTail(ps), xaeT12sBindParam(alHead(ps), env, cx), cx)
	}
}

// Extends a scope with every entry of a parameter or binder list.
func xaeT12sBindParams(ps any, env any, cx any) any {
	if (!pairp(ps)) {
		return env
	} else {
		return xaeT12sBindParams(alTail(ps), xaeT12sBindParam(alHead(ps), env, cx), cx)
	}
}

// Type one `let` / `let*` binding gives its name: the declared type when annotated, else the initializer's
// inferred type (the compiler infers an unannotated `let` binder from its initializer).
func xaeT12sBndTy(b any, ienv any, cx any) any {
	lhs := alHead(b)
	if pairp(lhs) {
		if pairp(alTail(lhs)) {
			return xaeT12sDeclSty(alHead(alTail(lhs)), xaeT12sCxSmap(cx), xaeT12sCxTps(cx))
		} else {
			return nil
		}
	} else if pairp(alTail(b)) {
		return xaeT12sSty(alHead(alTail(b)), ienv, cx)
	} else {
		return nil
	}
}

// Name a `let` binding introduces, or nil.
func xaeT12sBndName(b any) any {
	if (!pairp(b)) {
		return xaeT12sNm(b)
	} else if pairp(alHead(b)) {
		return xaeT12sNm(alHead(alHead(b)))
	} else {
		return xaeT12sNm(alHead(b))
	}
}

// Scope after a `let` (parallel: initializers see `env0`) or `let*` (sequential) binding list.
func xaeT12sLetEnv(hn any, bnds any, env any, cx any) any {
	return xaeT12sLetEnvLoop(alEqual(hn, "let*"), bnds, env, env, cx)
}

// Accumulates `let` / `let*` bindings into `env`, typing each initializer in `env0` or the growing scope.
func xaeT12sLetEnvLoop(seq bool, bnds any, env0 any, env any, cx any) any {
	if (!pairp(bnds)) {
		return env
	} else {
		b := alHead(bnds)
		nm := xaeT12sBndName(b)
		return xaeT12sLetEnvLoop(
			seq,
			alTail(bnds),
			env0,
			func() any { if (nm == nil) { return env }; return alPut(env, nm, func() any { if pairp(b) { return xaeT12sBndTy(b, func() any { if alTruthy(seq) { return env }; return env0 }(), cx) }; return nil }()) }(),
			cx,
		)
	}
}

// Binds every symbol of a `match` pattern as an unknown local, so a pattern variable never resolves to an outer
// binding or a top-level definition of the same name.
func xaeT12sBindAllSyms(stk any, env any) any {
	if (!pairp(stk)) {
		return env
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			return xaeT12sBindAllSyms(
				rem,
				func() any { if (x == nil) { return env }; return alPut(env, stringDowncase(alStr(x)), nil) }(),
			)
		} else if pairp(x) {
			return xaeT12sBindAllSyms(alCons(alHead(x), alCons(alTail(x), rem)), env)
		} else if vecp(x) {
			return xaeT12sBindAllSyms(append(xaeVecToList(x, 0, alLen(x), nil), rem), env)
		} else {
			return xaeT12sBindAllSyms(rem, env)
		}
	}
}

// Raises the compiler's `Type error in <fn>: <what>` diagnostic.
func xaeT12sFail(cx any, what string) any {
	return xaeRaise(alCat("Type error in ", xaeT12sCxFn(cx), ": ", what))
}

// Checks each argument of a call to a user definition against its parameter's singleton or length-indexed
// type, threading the call's flexible length bindings left to right, and against its effect claims.
func xaeT12sChkArgs(callee any, pstys any, ptes any, tps any, args any, env any, cx any, binds any) any {
	if ((!pairp(pstys)) || (!pairp(args))) {
		return true
	} else {
		p := alHead(pstys)
		tg := xaeT12sTag(p)
		s := xaeT12sSty(alHead(args), env, cx)
		if alEq(tg, alSym("syms")) {
			bad := xaeT12sSymBad(alAt(p, 1), s)
			if (bad == nil) {
				xaeT12eChkArg(
					callee,
					func() any { if pairp(ptes) { return alHead(ptes) }; return nil }(),
					tps,
					s,
					cx,
				)
				return xaeT12sChkArgs(
					callee,
					alTail(pstys),
					func() any { if pairp(ptes) { return alTail(ptes) }; return nil }(),
					tps,
					alTail(args),
					env,
					cx,
					binds,
				)
			} else {
				return xaeT12sFail(cx, alCat("argument to ", callee, " expected ", xaeT12sDisp(p), ", got ", bad))
			}
		} else if alEq(tg, alSym("vn")) {
			err, b2 := xaeT12sVnArg(p, s, binds)
			if (err == nil) {
				xaeT12eChkArg(
					callee,
					func() any { if pairp(ptes) { return alHead(ptes) }; return nil }(),
					tps,
					s,
					cx,
				)
				return xaeT12sChkArgs(
					callee,
					alTail(pstys),
					func() any { if pairp(ptes) { return alTail(ptes) }; return nil }(),
					tps,
					alTail(args),
					env,
					cx,
					b2,
				)
			} else {
				return xaeT12sFail(cx, alCat("argument to ", callee, " ", err))
			}
		} else {
			xaeT12eChkArg(
				callee,
				func() any { if pairp(ptes) { return alHead(ptes) }; return nil }(),
				tps,
				s,
				cx,
			)
			return xaeT12sChkArgs(
				callee,
				alTail(pstys),
				func() any { if pairp(ptes) { return alTail(ptes) }; return nil }(),
				tps,
				alTail(args),
				env,
				cx,
				binds,
			)
		}
	}
}

// Checks `(send p msg)` on a typed actor handle: the protocol of `(pid T)` is invariant, so a message outside
// a singleton protocol is refused wherever the handle came from.
func xaeT12sChkSend(args any, env any, cx any) any {
	ps := xaeT12sSty(alHead(args), env, cx)
	if (alEq(xaeT12sTag(ps), alSym("pid")) && alEq(xaeT12sTag(alAt(ps, 1)), alSym("syms"))) {
		bad := xaeT12sSymBad(alAt(alAt(ps, 1), 1), xaeT12sSty(alHead(alTail(args)), env, cx))
		if (bad == nil) {
			return true
		} else {
			return xaeT12sFail(cx, alCat("argument to send expected ", xaeT12sDisp(alAt(ps, 1)), ", got ", bad))
		}
	} else {
		return true
	}
}

// Checks one call inside a definition body (top-level code is left to evaluation).
func xaeT12sChkCall(hn string, args any, env any, cx any) any {
	if ((xaeT12sCxFn(cx) == nil) || alTruthy(xaeT12sDeadP(env))) {
		return true
	} else {
		sig := xaeT12sCallSig(hn, args, env, cx)
		if (!(sig == nil)) {
			return xaeT12sChkArgs(hn, alAt(sig, 1), alAt(sig, 4), alAt(sig, 0), args, env, cx, map[any]any{})
		} else if (alEqual(hn, "send") &&
			alTruthy(xaeT12sBiP(hn, env, cx)) &&
			(xaeProperListLenLoop(args, 0) == 2)) {
			return xaeT12sChkSend(args, env, cx)
		} else if (alEqual(hn, "funcall") && alTruthy(xaeT12sBiP(hn, env, cx)) && pairp(args)) {
			return xaeT12eChkFuncall("funcall", alHead(args), alTail(args), env, cx)
		} else if (alEqual(hn, "apply") &&
			alTruthy(xaeT12sBiP(hn, env, cx)) &&
			pairp(args) &&
			pairp(alTail(args))) {
			return xaeT12eChkApply(alHead(args), alTail(args), env, cx)
		} else {
			return true
		}
	}
}

// Checks a typed `let` / `let*` binder against its initializer: a closed singleton set, and the effect claims.
func xaeT12sChkBnd(b any, ienv any, cx any) any {
	if ((!(xaeT12sCxFn(cx) == nil)) &&
		(!alTruthy(xaeT12sDeadP(ienv))) &&
		pairp(b) &&
		pairp(alHead(b)) &&
		pairp(alTail(alHead(b))) &&
		pairp(alTail(b))) {
		d := xaeT12sDeclSty(alHead(alTail(alHead(b))), xaeT12sCxSmap(cx), xaeT12sCxTps(cx))
		s := xaeT12sSty(alHead(alTail(b)), ienv, cx)
		bad := func() any { if alEq(xaeT12sTag(d), alSym("syms")) { return xaeT12sSymBad(alAt(d, 1), s) }; return nil }()
		ebad := func() any { if (bad == nil) { return xaeT12eFlowBad(alHead(alTail(alHead(b))), xaeT12sCxTps(cx), s, cx, nil) }; return nil }()
		if (!(bad == nil)) {
			return xaeT12sFail(cx, alCat("let binding expected ", xaeT12sDisp(d), ", got ", bad))
		} else if (!(ebad == nil)) {
			return xaeT12sFail(cx, alCat("let binding ", ebad))
		} else {
			return true
		}
	} else {
		return true
	}
}

// Checks every returned arm of a definition body against its declared return type, descending through `if`,
// `cond`, `progn`, `let` and `let*` tails with the same narrowing the walker applies.
func xaeT12sChkTail(e any, env any, cx any, r any) any {
	hn := xaeT12sHd(e)
	if ((hn == nil) || alHas(env, hn)) {
		return xaeT12sChkRetOne(e, env, cx, r)
	} else if alEqual(hn, "if") {
		if (pairp(alTail(e)) && pairp(alTail(alTail(e)))) {
			xaeT12sChkTail(nth(2, e), xaeT12sNarrow(alHead(alTail(e)), true, env, cx), cx, r)
			if pairp(alTail(alTail(alTail(e)))) {
				return xaeT12sChkTail(nth(3, e), xaeT12sNarrow(alHead(alTail(e)), nil, env, cx), cx, r)
			} else {
				return true
			}
		} else {
			return true
		}
	} else if alEqual(hn, "progn") {
		if pairp(alTail(e)) {
			return xaeT12sChkTail(xaeT12sLast(alTail(e)), env, cx, r)
		} else {
			return true
		}
	} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
		if (pairp(alTail(e)) && pairp(alTail(alTail(e)))) {
			return xaeT12sChkTail(
				xaeT12sLast(alTail(alTail(e))),
				xaeT12sLetEnv(hn, alHead(alTail(e)), env, cx),
				cx,
				r,
			)
		} else {
			return true
		}
	} else if alEqual(hn, "cond") {
		return xaeT12sChkCondTails(alTail(e), env, cx, r)
	} else {
		return xaeT12sChkRetOne(e, env, cx, r)
	}
}

// Checks the returned arm of each `cond` clause, narrowing later clauses by the negation of earlier tests.
func xaeT12sChkCondTails(cls any, env any, cx any, r any) any {
	if (!pairp(cls)) {
		return true
	} else {
		cl := alHead(cls)
		if (pairp(cl) && pairp(alTail(cl))) {
			xaeT12sChkTail(xaeT12sLast(alTail(cl)), xaeT12sNarrow(alHead(cl), true, env, cx), cx, r)
			return xaeT12sChkCondTails(alTail(cls), xaeT12sNarrow(alHead(cl), nil, env, cx), cx, r)
		} else {
			return xaeT12sChkCondTails(
				alTail(cls),
				func() any { if pairp(cl) { return xaeT12sNarrow(alHead(cl), nil, env, cx) }; return env }(),
				cx,
				r,
			)
		}
	}
}

// Checks one returned expression against the declared return record #(type annotation).
func xaeT12sChkRetOne(e any, env any, cx any, r any) any {
	if alTruthy(xaeT12sDeadP(env)) {
		return true
	} else {
		s := xaeT12sSty(e, env, cx)
		bad := func() any { if (alAt(r, 0) == nil) { return nil }; return xaeT12sRetBad(alAt(r, 0), s) }()
		ebad := func() any { if (bad == nil) { return xaeT12eFlowBad(alAt(r, 1), xaeT12sCxTps(cx), s, cx, nil) }; return nil }()
		if (!(bad == nil)) {
			return xaeT12sFail(cx, alCat("return ", bad))
		} else if (!(ebad == nil)) {
			return xaeT12sFail(cx, alCat("return ", ebad))
		} else {
			return true
		}
	}
}

// Parses a length-indexed vector type `(vec T L)` / `(!vec T L)` / `(f64-vec L)` into #(kind elem len), mirroring
// the compiler's `xa-vecn-parse` (the length still unvalidated), or nil.
func xaeT12sVecnParse(typ any) any {
	if (!(pairp(typ) && alTruthy(xaeT12sNm(alHead(typ))) && alTruthy(xaeCaseProperP(typ)))) {
		return nil
	} else {
		raw := xaeT12sNm(alHead(typ))
		kind := func() any { if ((alLen(raw) > 1) && (alAt(raw, 0) == 33)) { return alSub(raw, 1, alLen(raw)) }; return raw }()
		args := alTail(typ)
		n := xaeProperListLenLoop(args, 0)
		if (alEqual(kind, "vec") && (n == 2) && alTruthy(xaeT12sLenArgP(alHead(alTail(args))))) {
			return []any{kind, alHead(args), alHead(alTail(args))}
		} else if (alTruthy(xaeTypedVecHeadP(kind)) && (n == 1) && alTruthy(xaeT12sLenArgP(alHead(args)))) {
			return []any{kind, nil, alHead(args)}
		} else {
			return nil
		}
	}
}

// True for an integer literal, a plausible length parameter name, or a compound length form.
func xaeT12sLenArgP(x any) bool {
	return (pairp(x) || (numberp(x) && (!f64p(x))) || alTruthy(xaeT12LenSymP(x)))
}

// Pushes a list of type arguments onto the role-scan worklist, all in value-type position.
func xaeT12sRolesPushArgs(xs any, rem any) any {
	if (!pairp(xs)) {
		return rem
	} else {
		return xaeT12sRolesPushArgs(alTail(xs), alCons(alCons(alHead(xs), nil), rem))
	}
}

// Pushes the value type of each `(key T)` field of a record type (an `&open` row variable plays neither role).
func xaeT12sRecRolesPush(items any, rem any) any {
	if (!pairp(items)) {
		return rem
	} else if alEqual(xaeT12sNm(alHead(items)), "&open") {
		return rem
	} else if (pairp(alHead(items)) &&
		alTruthy(xaeCaseProperP(alHead(items))) &&
		pairp(alTail(alHead(items)))) {
		return xaeT12sRecRolesPush(alTail(items), alCons(alCons(xaeT12sLast(alHead(items)), nil), rem))
	} else {
		return xaeT12sRecRolesPush(alTail(items), rem)
	}
}

// Pushes the type arguments of one type expression, tagging a vector length slot, mirroring the compiler's
// `xa-vecn-roles-push`: a `(fn ...)` parameter list is a list of types, not a constructor application.
func xaeT12sRolesPush(typ any, rem any) any {
	pr := xaeT12sVecnParse(typ)
	hn := xaeT12sHd(typ)
	if (!(pr == nil)) {
		l := alAt(pr, 2)
		rem1 := func() any { if pairp(l) { return xaeT21RolesPushLen(l, rem) }; return alCons(alCons(l, true), rem) }()
		if (alAt(pr, 1) == nil) {
			return rem1
		} else {
			return alCons(alCons(alAt(pr, 1), nil), rem1)
		}
	} else if (!(pairp(typ) && alTruthy(xaeCaseProperP(typ)))) {
		return rem
	} else if (alEqual(hn, "record") || alEqual(hn, "!record")) {
		return xaeT12sRecRolesPush(alTail(typ), rem)
	} else if (alEqual(hn, "fn") && pairp(alTail(typ))) {
		return xaeT12sRolesPushArgs(alHead(alTail(typ)), xaeT12sRolesPushArgs(alTail(alTail(typ)), rem))
	} else if symbolp(alHead(typ)) {
		return xaeT12sRolesPushArgs(alTail(typ), rem)
	} else {
		return xaeT12sRolesPushArgs(typ, rem)
	}
}

// Worklist walk collecting the header parameters used as vector lengths (in discovery order) and as value
// types; returns (values lens vals).
func xaeT12sRolesLoop(stk any, tpset any, lens any, vals any) (any, any) {
	if (!pairp(stk)) {
		return reverse(lens), vals
	} else {
		it := alHead(stk)
		typ := alHead(it)
		rem := alTail(stk)
		if (alTruthy(alTail(it)) && symbolp(typ)) {
			if (alTruthy(xaeT12LenSymP(typ)) && alHas(tpset, stringDowncase(alStr(typ)))) {
				return xaeT12sRolesLoop(rem, tpset, alCons(stringDowncase(alStr(typ)), lens), vals)
			} else {
				return xaeT12sRolesLoop(rem, tpset, lens, vals)
			}
		} else if symbolp(typ) {
			s := xaeT12sNm(typ)
			if ((!(s == nil)) && alHas(tpset, s)) {
				return xaeT12sRolesLoop(rem, tpset, lens, alPut(vals, s, true))
			} else {
				return xaeT12sRolesLoop(rem, tpset, lens, vals)
			}
		} else if (pairp(typ) && alTruthy(xaeCaseProperP(typ))) {
			return xaeT12sRolesLoop(xaeT12sRolesPush(typ, rem), tpset, lens, vals)
		} else {
			return xaeT12sRolesLoop(rem, tpset, lens, vals)
		}
	}
}

// Signature type annotations in role-scan form: every typed parameter, then every `-> T` in the definition tail.
func xaeT12sSigTypes(ps any, rest any, acc any) any {
	if pairp(ps) {
		return xaeT12sSigTypes(
			alTail(ps),
			rest,
			func() any { if (pairp(alHead(ps)) && alTruthy(xaeCaseProperP(alHead(ps))) && pairp(alTail(alHead(ps)))) { return alCons(alCons(alHead(alTail(alHead(ps))), nil), acc) }; return acc }(),
		)
	} else if (!pairp(rest)) {
		return acc
	} else if (alEqual(xaeT12sNm(alHead(rest)), "->") && pairp(alTail(rest))) {
		return xaeT12sSigTypes(nil, alTail(alTail(rest)), alCons(alCons(alHead(alTail(rest)), nil), acc))
	} else {
		return xaeT12sSigTypes(nil, alTail(rest), acc)
	}
}

// Rejects a generic header that uses one parameter as BOTH a vector length and a value type, mirroring the
// compiler's `xa-vecn-chk-sig-roles`: no instantiation could satisfy both roles.
func xaeT12sChkRoles(fname string, tpset any, ps any, rest any) any {
	if (alLen(tpset) == 0) {
		return true
	} else {
		lens, vals := xaeT12sRolesLoop(xaeT12sSigTypes(ps, rest, nil), tpset, nil, map[any]any{})
		bad := xaeT12HyFirstHit(lens, vals)
		if (bad == nil) {
			return true
		} else {
			return xaeRaise(alCat("Type error in ", fname, ": parameter ", bad, " is used both as a vector length and as a value type; use two separate parameters"))
		}
	}
}

// Walks a list of expressions.
func xaeT12sWalkList(xs any, env any, cx any) any {
	if (!pairp(xs)) {
		return true
	} else {
		xaeT12sWalk(alHead(xs), env, cx)
		return xaeT12sWalkList(alTail(xs), env, cx)
	}
}

// Body of a definition or `lambda` tail without its leading `-> RetType` annotation.
func xaeT12sBody(rest any) any {
	if (pairp(rest) && alEqual(xaeT12sNm(alHead(rest)), "->") && pairp(alTail(rest))) {
		return alTail(alTail(rest))
	} else {
		return rest
	}
}

// Audits one definition: the header role check, every body form under the typed-parameter scope, and the
// returned arms against the declared return type. A name defined more than once is audited under a dead scope,
// since only one of its bodies is the program's (the compiler checks the definition that survives).
func xaeT12sWalkDef(args any, env any, cx any) any {
	if (!(pairp(args) && pairp(alTail(args)))) {
		return true
	} else {
		hinfo := xaeParseFnHdr(alHead(args))
		fname := alStr(alAt(hinfo, 0))
		tpset := alAt(hinfo, 2)
		_rc := func() any { if (pairp(alHead(args)) && pairp(alTail(alTail(args)))) { return xaeT12sChkRoles(fname, tpset, alHead(alTail(args)), alTail(alTail(args))) }; return true }()
		_dc := xaeT12cChkDef(
			fname,
			alHead(alTail(args)),
			alTail(alTail(args)),
			alAt(hinfo, 4),
			alOr(
				(!(xaeT12sRetTexpr(alTail(alTail(args))) == nil)),
				func() any {
					return xaeCapsTypedParamsP(alHead(alTail(args)))
				},
			),
			cx,
		)
		cx2 := []any{
			fname,
			tpset,
			xaeT12sCxSigs(cx),
			xaeT12sCxSmap(cx),
			xaeT12sCxCounts(cx),
			xaeT12sCxEffmap(cx),
		}
		env1 := xaeT12sBindDefParams(alHead(alTail(args)), env, cx2)
		env2 := func() any { if (alMapGetOr(xaeT12sCxCounts(cx), stringDowncase(fname), 0) > 1) { return xaeT12sDead(env1) }; return env1 }()
		rt := xaeT12sRetTexpr(alTail(alTail(args)))
		body := xaeT12sBody(alTail(alTail(args)))
		xaeT12sWalkList(body, env2, cx2)
		if ((!(rt == nil)) && pairp(body) && (!alTruthy(xaeT12sRetContractP(rt)))) {
			return xaeT12sChkTail(
				xaeT12sLast(body),
				env2,
				cx2,
				[]any{xaeT12sRetSty(rt, xaeT12sCxSmap(cx2), tpset), rt},
			)
		} else {
			return true
		}
	}
}

// Audits a `lambda` body under its binders (the enclosing definition's type parameters stay in scope).
func xaeT12sWalkLambda(args any, env any, cx any) any {
	if (!pairp(args)) {
		return true
	} else {
		return xaeT12sWalkList(xaeT12sBody(alTail(args)), xaeT12sBindParams(alHead(args), env, cx), cx)
	}
}

// Walks each binding's initializer, checking typed singleton binders, in parallel or sequential scope.
func xaeT12sWalkBnds(bnds any, seq bool, env0 any, env any, cx any) any {
	if (!pairp(bnds)) {
		return true
	} else {
		b := alHead(bnds)
		ienv := func() any { if alTruthy(seq) { return env }; return env0 }()
		if pairp(b) {
			xaeT12sWalkList(alTail(b), ienv, cx)
		} else {
			_ = true
		}
		xaeT12sChkBnd(b, ienv, cx)
		return xaeT12sWalkBnds(
			alTail(bnds),
			seq,
			env0,
			func() any { if alTruthy(seq) { return xaeT12sLetEnvLoop(true, []any{b}, env0, env, cx) }; return env }(),
			cx,
		)
	}
}

// Audits `let` / `let*`: initializers, then the body under the binders' declared or inferred types.
func xaeT12sWalkLet(hn string, args any, env any, cx any) any {
	if (!pairp(args)) {
		return true
	} else {
		xaeT12sWalkBnds(alHead(args), alEqual(hn, "let*"), env, env, cx)
		return xaeT12sWalkList(alTail(args), xaeT12sLetEnv(hn, alHead(args), env, cx), cx)
	}
}

// Audits `par-let`: initializers in the outer scope, the body with only the binders' declared types.
func xaeT12sWalkParLet(args any, env any, cx any) any {
	if (!pairp(args)) {
		return true
	} else {
		xaeT12sWalkBnds(alHead(args), nil, env, env, cx)
		return xaeT12sWalkList(alTail(args), xaeT12sParEnv(alHead(args), env, cx), cx)
	}
}

// Scope after a `par-let` binding list: annotated binders keep their declared type, the rest are unknown.
func xaeT12sParEnv(bnds any, env any, cx any) any {
	if (!pairp(bnds)) {
		return env
	} else {
		return xaeT12sParEnv(
			alTail(bnds),
			func() any { if pairp(alHead(bnds)) { return xaeT12sBindParam(alHead(alHead(bnds)), env, cx) }; return env }(),
			cx,
		)
	}
}

// Audits `bind` / `mv-let`: the producer in the outer scope, the body under the binders.
func xaeT12sWalkBind(args any, env any, cx any) any {
	if (!(pairp(args) && pairp(alTail(args)))) {
		return true
	} else {
		xaeT12sWalk(alHead(alTail(args)), env, cx)
		return xaeT12sWalkList(alTail(alTail(args)), xaeT12sBindParams(alHead(args), env, cx), cx)
	}
}

// True when `e` is an unshadowed, non-inert `and` (for `pol = t`) or `or` (for `pol = nil`) short-circuit form.
// local
func xaeT12sScMatchP(e any, pol bool, env any, cx any) bool {
	hn := xaeT12sHd(e)
	return ((!(hn == nil)) &&
		alEqual(hn, func() any { if alTruthy(pol) { return "and" }; return "or" }()) &&
		(!(alTruthy(xaeT12sInertTestP(hn, env, cx)))))
}

// Audits `e` and returns its `pol`-narrowed scope in one O(N) pass without re-traversing nested `and`/`or`.
// local
func xaeT12sWalkNarrow(e any, pol bool, env any, cx any) any {
	if alTruthy(xaeT12sScMatchP(e, pol, env, cx)) {
		return xaeT12sWalkScEnv(alTail(e), pol, env, cx, true)
	} else {
		xaeT12sWalk(e, env, cx)
		return xaeT12sNarrow(e, pol, env, cx)
	}
}

// Walks short-circuit `and`/`or` operands once, computing the final narrowed scope only when `need-env` is true.
// local
func xaeT12sWalkScEnv(args any, pol bool, env any, cx any, needEnv bool) any {
	if (!pairp(args)) {
		return env
	} else if (!pairp(alTail(args))) {
		if alTruthy(needEnv) {
			return xaeT12sWalkNarrow(alHead(args), pol, env, cx)
		} else {
			xaeT12sWalk(alHead(args), env, cx)
			return env
		}
	} else {
		return xaeT12sWalkScEnv(alTail(args), pol, xaeT12sWalkNarrow(alHead(args), pol, env, cx), cx, needEnv)
	}
}

// Audits `if` with narrowing on both branches without re-traversing nested `and`/`or` tests.
func xaeT12sWalkIf(args any, env any, cx any) any {
	if (!pairp(args)) {
		return true
	} else {
		c := alHead(args)
		hasT := pairp(alTail(args))
		hasF := pairp(alTail(alTail(args)))
		mT := alAnd(hasT, func() any { return xaeT12sScMatchP(c, true, env, cx) })
		mF := alAnd(
			(!alTruthy(mT)),
			func() any {
				return alAnd(hasF, func() any { return xaeT12sScMatchP(c, nil, env, cx) })
			},
		)
		if alTruthy(mT) {
			et := xaeT12sWalkNarrow(c, true, env, cx)
			xaeT12sWalk(alHead(alTail(args)), et, cx)
			if alTruthy(hasF) {
				return xaeT12sWalkList(alTail(alTail(args)), xaeT12sNarrow(c, nil, env, cx), cx)
			} else {
				return true
			}
		} else if alTruthy(mF) {
			ef := xaeT12sWalkNarrow(c, nil, env, cx)
			if alTruthy(hasT) {
				xaeT12sWalk(alHead(alTail(args)), xaeT12sNarrow(c, true, env, cx), cx)
			} else {
				_ = true
			}
			return xaeT12sWalkList(alTail(alTail(args)), ef, cx)
		} else {
			xaeT12sWalk(c, env, cx)
			if alTruthy(hasT) {
				xaeT12sWalk(alHead(alTail(args)), xaeT12sNarrow(c, true, env, cx), cx)
			} else {
				_ = true
			}
			if alTruthy(hasF) {
				return xaeT12sWalkList(alTail(alTail(args)), xaeT12sNarrow(c, nil, env, cx), cx)
			} else {
				return true
			}
		}
	}
}

// Audits `cond` clauses, narrowing each body by its test and later clauses by earlier tests' negation in O(N).
func xaeT12sWalkCond(cls any, env any, cx any) any {
	if (!pairp(cls)) {
		return true
	} else {
		cl := alHead(cls)
		more := pairp(alTail(cls))
		if (!pairp(cl)) {
			return xaeT12sWalkCond(alTail(cls), env, cx)
		} else {
			test := alHead(cl)
			hasB := pairp(alTail(cl))
			mT := alAnd(hasB, func() any { return xaeT12sScMatchP(test, true, env, cx) })
			mF := alAnd(
				(!alTruthy(mT)),
				func() any {
					return alAnd(more, func() any { return xaeT12sScMatchP(test, nil, env, cx) })
				},
			)
			if alTruthy(mT) {
				et := xaeT12sWalkNarrow(test, true, env, cx)
				xaeT12sWalkList(alTail(cl), et, cx)
				if alTruthy(more) {
					return xaeT12sWalkCond(alTail(cls), xaeT12sNarrow(test, nil, env, cx), cx)
				} else {
					return true
				}
			} else if alTruthy(mF) {
				ef := xaeT12sWalkNarrow(test, nil, env, cx)
				if alTruthy(hasB) {
					xaeT12sWalkList(alTail(cl), xaeT12sNarrow(test, true, env, cx), cx)
				} else {
					_ = true
				}
				return xaeT12sWalkCond(alTail(cls), ef, cx)
			} else {
				xaeT12sWalk(test, env, cx)
				if alTruthy(hasB) {
					xaeT12sWalkList(alTail(cl), xaeT12sNarrow(test, true, env, cx), cx)
				} else {
					_ = true
				}
				if alTruthy(more) {
					return xaeT12sWalkCond(alTail(cls), xaeT12sNarrow(test, nil, env, cx), cx)
				} else {
					return true
				}
			}
		}
	}
}

// Audits short-circuit `and` / `or` operands, narrowing each by the operands before it.
func xaeT12sWalkSc(args any, pol bool, env any, cx any) any {
	xaeT12sWalkScEnv(args, pol, env, cx, nil)
	return true
}

// Audits `case`: arm bodies forget the scrutinee's names (the compiler may narrow them per arm).
func xaeT12sWalkCase(args any, env any, cx any) any {
	if (!pairp(args)) {
		return true
	} else {
		xaeT12sWalk(alHead(args), env, cx)
		return xaeT12sWalkArms(alTail(args), xaeT12sDropMentioned([]any{alHead(args)}, env), cx, nil)
	}
}

// Walks the bodies of `case` / `match` clauses; with `pats`, each clause's pattern symbols are bound unknown.
func xaeT12sWalkArms(cls any, env any, cx any, pats bool) any {
	if (!pairp(cls)) {
		return true
	} else {
		if pairp(alHead(cls)) {
			xaeT12sWalkList(
				alTail(alHead(cls)),
				func() any { if alTruthy(pats) { return xaeT12sBindAllSyms([]any{alHead(alHead(cls))}, env) }; return env }(),
				cx,
			)
		} else {
			_ = true
		}
		return xaeT12sWalkArms(alTail(cls), env, cx, pats)
	}
}

// Audits `match` / `recv-match`: the scrutinee, then each arm under its pattern binders. Patterns, ADT tags and
// `:when` guards narrow (and may prove an arm dead, or narrow a later arm by a failed guard) in ways this audit
// does not model, so the arms are walked under a scope marked dead: nested definitions keep their role check.
func xaeT12sWalkMatch(hn string, args any, env any, cx any) any {
	if alEqual(hn, "recv-match") {
		return xaeT12sWalkArms(args, xaeT12sDead(env), cx, true)
	} else if (!pairp(args)) {
		return true
	} else {
		xaeT12sWalk(alHead(args), env, cx)
		return xaeT12sWalkArms(alTail(args), xaeT12sDead(env), cx, true)
	}
}

// Forms whose operands are data, declarations or constructs this audit does not model; they are not walked.
func xaeT12sOpaqueP(hn string) bool {
	return (alEqual(hn, "quote") ||
		alEqual(hn, "quasiquote") ||
		alEqual(hn, "__xa_vec_lit") ||
		alEqual(hn, "->>") ||
		alEqual(hn, "struct") ||
		alEqual(hn, "defstruct") ||
		alEqual(hn, "data") ||
		alEqual(hn, "type") ||
		alEqual(hn, "trait") ||
		alEqual(hn, "impl") ||
		alEqual(hn, "export") ||
		alEqual(hn, "import") ||
		alEqual(hn, "defmacro") ||
		alEqual(hn, "extern-c") ||
		alEqual(hn, "export-c"))
}

// Dispatches one compound form with a symbol head.
func xaeT12sWalkForm(hn string, args any, env any, cx any) any {
	if alEqual(hn, "impl") {
		return xaeT12cChkImpl(args, cx)
	} else if alTruthy(xaeT12sOpaqueP(hn)) {
		return true
	} else if alTruthy(xaeT12sDefHeadP(hn)) {
		return xaeT12sWalkDef(args, env, cx)
	} else if alEqual(hn, "lambda") {
		return xaeT12sWalkLambda(args, env, cx)
	} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
		return xaeT12sWalkLet(hn, args, env, cx)
	} else if alEqual(hn, "par-let") {
		return xaeT12sWalkParLet(args, env, cx)
	} else if (alEqual(hn, "bind") || alEqual(hn, "mv-let")) {
		return xaeT12sWalkBind(args, env, cx)
	} else if alEqual(hn, "if") {
		return xaeT12sWalkIf(args, env, cx)
	} else if alEqual(hn, "cond") {
		return xaeT12sWalkCond(args, env, cx)
	} else if (alEqual(hn, "and") && (!(alHas(env, "and")))) {
		return xaeT12sWalkSc(args, true, env, cx)
	} else if (alEqual(hn, "or") && (!(alHas(env, "or")))) {
		return xaeT12sWalkSc(args, nil, env, cx)
	} else if alEqual(hn, "case") {
		return xaeT12sWalkCase(args, env, cx)
	} else if (alEqual(hn, "match") || alEqual(hn, "recv-match")) {
		return xaeT12sWalkMatch(hn, args, env, cx)
	} else {
		xaeT12sWalkList(args, env, cx)
		return xaeT12sChkCall(hn, args, env, cx)
	}
}

// Walks one expression for the static singleton and length checks.
func xaeT12sWalk(e any, env any, cx any) any {
	if (!pairp(e)) {
		return true
	} else if (xaeT12sHd(e) == nil) {
		return xaeT12sWalkList(e, env, cx)
	} else {
		return xaeT12sWalkForm(xaeT12sHd(e), alTail(e), env, cx)
	}
}

// Runs the static singleton-symbol and length-variable checks over a whole expanded program.
func xaeT12sProgram(forms any, smap0 any) any {
	counts := xaeT12sCountDefs([]any{forms}, map[any]any{})
	structs := xaeT12eCollectStructs(forms, map[any]any{})
	smap := alPut(smap0, xaeT12eSkey(), structs)
	sigs0 := xaeT12sCollect(forms, smap, counts, map[any]any{})
	sigs := xaeT12eCtorSigs(mapKeys(structs), smap, counts, sigs0)
	cx0 := []any{nil, map[any]any{}, sigs, smap, counts, map[any]any{}}
	effmap := xaeT12eEffmap(xaeT12eTopDefs(forms, nil), cx0, map[any]any{}, 16)
	return xaeT12sWalkList(forms, map[any]any{}, []any{nil, map[any]any{}, sigs, smap, counts, effmap})
}

