// [Alien pure view (go) | 282 fns, 0 structs | 0 effectful]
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
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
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
func alList(xs ...any) []any { return xs }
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
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }

// Short-circuiting Result binder `(cons ok val)` local to this shard, so it depends on no tool's macro.
// macro
func xat21LetOk(bnds any, body ...any) any {
	if (bnds == nil) {
		if (alTail(body) == nil) {
			return alHead(body)
		} else {
			return alQuasiquote(alList(alSym("progn"), alUnquoteSplice(body)))
		}
	} else {
		b := alHead(bnds)
		return alQuasiquote(alList(alSym("let"), alList(alList(alSym("res#"), alUnquote(nth(1, b)))), alList(alSym("if"), alList(alSym("null"), alList(alSym("car"), alSym("res#"))), alSym("res#"), alList(alSym("let"), alList(alList(alUnquote(alHead(b)), alList(alSym("cdr"), alSym("res#")))), alList(alSym("xat21-let-ok"), alUnquote(alTail(bnds)), alUnquoteSplice(body))))))
	}
}

// Canonical lowercase spelling of a symbol or type, the key of every table in this shard.
func xat21Lc(x any) any {
	return stringDowncase(func() any { if symbolp(x) { return alStr(x) }; return formatSexp(x) }())
}

// Length of a proper list, or -1 for an improper one.
func xat21PlenLoop(xs any, n int64) int64 {
	if (xs == nil) {
		return n
	} else if pairp(xs) {
		return xat21PlenLoop(alTail(xs), alWrap((n + 1)))
	} else {
		return -1
	}
}

// Length of a proper list, or -1.
func xat21Plen(xs any) int64 {
	return xat21PlenLoop(xs, 0)
}

// True for a proper list (nil included).
func xat21PlistP(xs any) bool {
	return (xat21Plen(xs) >= 0)
}

// True for a non-nil symbol other than `t`.
func xat21NameP(x any) bool {
	return (symbolp(x) && (!(x == nil)) && (!(alEq(x, true))))
}

// True when `x` is the symbol spelled `name` (case-insensitively).
func xat21Is(x any, name string) bool {
	return (alTruthy(xat21NameP(x)) && alEqual(xat21Lc(x), name))
}

// True when a form is a proper list headed by the symbol spelled `name`.
func xat21FormP(f any, name string) bool {
	return (pairp(f) && alTruthy(xat21PlistP(f)) && alTruthy(xat21Is(alHead(f), name)))
}

// True for a `def`-family head.
func xat21DefHeadP(h any) bool {
	return (alTruthy(xat21Is(h, "def")) ||
		alTruthy(xat21Is(h, "defun")) ||
		alTruthy(xat21Is(h, "def-")) ||
		alTruthy(xat21Is(h, "defun-local")))
}

// True for an effect symbol `!e` / `!io` (never the unique sigil `!T` of a type: those are lists or longer names
// the caller never passes here).
func xat21EffSymP(x any) bool {
	return (alTruthy(xat21NameP(x)) && alTruthy(stringEqAt(xat21Lc(x), 0, "!")))
}

// True for an effect clause: an effect symbol or a non-empty proper list of them.
func xat21EffClauseP(x any) bool {
	if alTruthy(xat21EffSymP(x)) {
		return true
	} else if (pairp(x) && alTruthy(xat21PlistP(x))) {
		return xat21AllEffP(x)
	} else {
		return nil
	}
}

// True when every element of a proper list is an effect symbol.
func xat21AllEffP(xs any) bool {
	if (xs == nil) {
		return true
	} else if alTruthy(xat21EffSymP(alHead(xs))) {
		return xat21AllEffP(alTail(xs))
	} else {
		return nil
	}
}

// True when an effect clause names only `!pure`.
func xat21PureClauseP(x any) bool {
	if (x == nil) {
		return true
	} else if alTruthy(xat21EffSymP(x)) {
		return alEqual(xat21Lc(x), "!pure")
	} else if pairp(x) {
		return (alTruthy(xat21PureClauseP(alHead(x))) && alTruthy(xat21PureClauseP(alTail(x))))
	} else {
		return nil
	}
}

// Append two proper lists.
func xat21App(a any, b any) any {
	if (a == nil) {
		return b
	} else {
		return append(a, b)
	}
}

// Membership of a string in a list of strings.
func xat21SmemP(s string, xs any) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(s, alHead(xs)) {
		return true
	} else {
		return xat21SmemP(s, alTail(xs))
	}
}

// Add a string to a list unless present, keeping first-seen order (the list is built reversed).
func xat21Sadd(s string, xs any) any {
	if alTruthy(xat21SmemP(s, xs)) {
		return xs
	} else {
		return alCons(s, xs)
	}
}

// Hex digit of a nibble.
func xat21Hex(v int64) string {
	return alSub("0123456789abcdef", v, alWrap((v + 1)))
}

// Injective z-encoding loop: `[a-y0-9]` kept, every other byte (`z` included) written `z` plus two hex digits.
func xat21ZencLoop(s string, i int64, n int64, acc string) string {
	if (i >= n) {
		return acc
	} else {
		c := alAt(s, i)
		return xat21ZencLoop(
			s,
			alWrap((i + 1)),
			n,
			alCat(acc, func() any { if (((c >= 97) && (c <= 121)) || ((c >= 48) && (c <= 57))) { return alSub(s, i, alWrap((i + 1))) }; return alCat("z", xat21Hex(alWrap(alDiv(c, 16))), xat21Hex(alMod(c, 16))) }()),
		)
	}
}

// Module-qualified z-encoding of a lowercased name or type key (`a/Point` and `b/Point` never collide).
func xat21Zenc(s string) string {
	return xat21ZencLoop(s, 0, alLen(s), "")
}

// Leading clauses `(requires ...)` / `(ensures ...)` / `(decreases ...)` of a body, as a list.
func xat21Contracts(body any, acc any) any {
	if (pairp(body) &&
		pairp(alHead(body)) &&
		(alTruthy(xat21Is(alHead(alHead(body)), "requires")) ||
			alTruthy(xat21Is(alHead(alHead(body)), "ensures")) ||
			alTruthy(xat21Is(alHead(alHead(body)), "decreases")))) {
		return xat21Contracts(alTail(body), alCons(alHead(body), acc))
	} else {
		return reverse(acc)
	}
}

// Requires/ensures clauses only (a wrapper re-states them; termination stays with the impl).
func xat21ReqEns(cs any, acc any) any {
	if (cs == nil) {
		return reverse(acc)
	} else if alTruthy(xat21Is(alHead(alHead(cs)), "decreases")) {
		return xat21ReqEns(alTail(cs), acc)
	} else {
		return xat21ReqEns(alTail(cs), alCons(alHead(cs), acc))
	}
}

// True when a contract list carries a `decreases` clause.
func xat21HasDecreasesP(cs any) bool {
	if (cs == nil) {
		return nil
	} else if alTruthy(xat21Is(alHead(alHead(cs)), "decreases")) {
		return true
	} else {
		return xat21HasDecreasesP(alTail(cs))
	}
}

// Split a `def` form `(def name params [-> R] [effects] body...)` into `(vec name params ret effects body)`.
func xat21SplitDef(f any) any {
	nm := func() any { if pairp(nth(1, f)) { return alHead(nth(1, f)) }; return nth(1, f) }()
	r0 := alTail(alTail(alTail(f)))
	hasRet := alAnd(
		pairp(r0),
		func() any {
			return alAnd(xat21Is(alHead(r0), "->"), func() any { return pairp(alTail(r0)) })
		},
	)
	ret := func() any { if alTruthy(hasRet) { return alHead(alTail(r0)) }; return nil }()
	r1 := func() any { if alTruthy(hasRet) { return alTail(alTail(r0)) }; return r0 }()
	hasEff := alAnd(
		pairp(r1),
		func() any {
			return alAnd(pairp(alTail(r1)), func() any { return xat21EffClauseP(alHead(r1)) })
		},
	)
	eff := func() any { if alTruthy(hasEff) { return alHead(r1) }; return nil }()
	body := func() any { if alTruthy(hasEff) { return alTail(r1) }; return r1 }()
	return []any{nm, nth(2, f), ret, eff, body}
}

// Header type variables of a generic def `(def (name a b :where ...) ...)`: the symbols before any keyword,
// effect variables excluded.
func xat21HdrTvs(hdr any, acc any) any {
	if (!pairp(hdr)) {
		return reverse(acc)
	} else if (alTruthy(xat21NameP(alHead(hdr))) && alTruthy(stringEqAt(xat21Lc(alHead(hdr)), 0, ":"))) {
		return reverse(acc)
	} else if alTruthy(xat21EffSymP(alHead(hdr))) {
		return xat21HdrTvs(alTail(hdr), acc)
	} else if alTruthy(xat21NameP(alHead(hdr))) {
		return xat21HdrTvs(alTail(hdr), alCons(xat21Lc(alHead(hdr)), acc))
	} else if (pairp(alHead(hdr)) && alTruthy(xat21NameP(alHead(alHead(hdr))))) {
		return xat21HdrTvs(alTail(hdr), alCons(xat21Lc(alHead(alHead(hdr))), acc))
	} else {
		return xat21HdrTvs(alTail(hdr), acc)
	}
}

// Name and type of one parameter spec: `x`, `(x T)` or `(x T pred)`; `(cons name type-or-nil)`.
func xat21Param(p any) any {
	if alTruthy(xat21NameP(p)) {
		return alCons(p, nil)
	} else if (pairp(p) && alTruthy(xat21NameP(alHead(p))) && pairp(alTail(p))) {
		return alCons(alHead(p), alHead(alTail(p)))
	} else if (pairp(p) && alTruthy(xat21NameP(alHead(p)))) {
		return alCons(alHead(p), nil)
	} else {
		return alCons(nil, nil)
	}
}

// Symbols mentioned anywhere in a tree (quoted data included: freshness must avoid every spelling).
func xat21SymsLoop(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else if pairp(alHead(stk)) {
		return xat21SymsLoop(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), acc)
	} else if alTruthy(xat21NameP(alHead(stk))) {
		return xat21SymsLoop(alTail(stk), alPut(acc, xat21Lc(alHead(stk)), true))
	} else {
		return xat21SymsLoop(alTail(stk), acc)
	}
}

// Set (map) of every lowercased symbol spelling in a tree.
func xat21Syms(tree any) any {
	return xat21SymsLoop([]any{tree}, map[any]any{})
}

// Fresh name `<base><k>` absent from a symbol set.
func xat21Fresh(base string, used any, k int64) string {
	s := alCat(base, alStr(k))
	if alHas(used, s) {
		return xat21Fresh(base, used, alWrap((k + 1)))
	} else {
		return s
	}
}

// Method record of a trait signature item `(m params -> R [effects] contracts...)`:
// `(vec name params ret effects contracts default-p)`.
func xat21ParseSig(it any) any {
	r0 := alTail(alTail(it))
	hasRet := alAnd(
		pairp(r0),
		func() any {
			return alAnd(xat21Is(alHead(r0), "->"), func() any { return pairp(alTail(r0)) })
		},
	)
	ret := func() any { if alTruthy(hasRet) { return alHead(alTail(r0)) }; return nil }()
	r1 := func() any { if alTruthy(hasRet) { return alTail(alTail(r0)) }; return r0 }()
	hasEff := alAnd(pairp(r1), func() any { return xat21EffClauseP(alHead(r1)) })
	eff := func() any { if alTruthy(hasEff) { return alHead(r1) }; return nil }()
	cs := func() any { if alTruthy(hasEff) { return alTail(r1) }; return r1 }()
	return []any{alHead(it), nth(1, it), ret, eff, xat21Contracts(cs, nil), nil}
}

// Method record of a trait default method `(def m params ...)`.
func xat21ParseDefault(it any) any {
	sd := xat21SplitDef(it)
	return []any{
		alAt(sd, 0),
		alAt(sd, 1),
		alAt(sd, 2),
		alAt(sd, 3),
		xat21Contracts(alAt(sd, 4), nil),
		true,
	}
}

// Walk trait items, accumulating `(vec supers methods assocs)`; `in-super` consumes super specs after `:super`.
func xat21TraitItems(its any, inSuper any, sups any, ms any, asc any) any {
	if (!pairp(its)) {
		return []any{reverse(sups), reverse(ms), reverse(asc)}
	} else {
		it := alHead(its)
		if alTruthy(xat21Is(it, ":super")) {
			return xat21TraitItems(alTail(its), true, sups, ms, asc)
		} else if (pairp(it) && alTruthy(xat21Is(alHead(it), ":type")) && pairp(alTail(it))) {
			return xat21TraitItems(alTail(its), nil, sups, ms, alCons(xat21Lc(alHead(alTail(it))), asc))
		} else if (pairp(it) && alTruthy(xat21DefHeadP(alHead(it)))) {
			return xat21TraitItems(alTail(its), nil, sups, alCons(xat21ParseDefault(it), ms), asc)
		} else if (alTruthy(inSuper) &&
			pairp(it) &&
			alTruthy(xat21NameP(alHead(it))) &&
			pairp(alTail(it)) &&
			alTruthy(xat21NameP(alHead(alTail(it))))) {
			return xat21TraitItems(alTail(its), true, alCons(xat21Lc(alHead(it)), sups), ms, asc)
		} else if (pairp(it) &&
			alTruthy(xat21NameP(alHead(it))) &&
			pairp(alTail(it)) &&
			alTruthy(xat21PlistP(alHead(alTail(it))))) {
			return xat21TraitItems(alTail(its), nil, sups, alCons(xat21ParseSig(it), ms), asc)
		} else {
			return xat21TraitItems(alTail(its), nil, sups, ms, asc)
		}
	}
}

// Trait record `(vec name tvar-lc effect-params supers methods assocs form)` of `(trait (Name a !e ...) ...)`.
func xat21ParseTrait(f any) any {
	hdr := nth(1, f)
	r := xat21TraitItems(alTail(alTail(f)), nil, nil, nil, nil)
	return []any{
		alHead(hdr),
		xat21Lc(alHead(alTail(hdr))),
		xat21EffsOf(alTail(alTail(hdr)), nil),
		alAt(r, 0),
		alAt(r, 1),
		alAt(r, 2),
		f,
	}
}

// Lowercased effect symbols of a header tail.
func xat21EffsOf(xs any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else if alTruthy(xat21EffSymP(alHead(xs))) {
		return xat21EffsOf(alTail(xs), alCons(xat21Lc(alHead(xs)), acc))
	} else {
		return xat21EffsOf(alTail(xs), acc)
	}
}

// Impl items: `(cons assoc-map method-defs)`.
func xat21ImplItems(its any, am any, ds any) any {
	if (!pairp(its)) {
		return alCons(am, reverse(ds))
	} else if (pairp(alHead(its)) &&
		alTruthy(xat21Is(alHead(alHead(its)), ":type")) &&
		(xat21Plen(alHead(its)) >= 3)) {
		return xat21ImplItems(alTail(its), alPut(am, xat21Lc(nth(1, alHead(its))), nth(2, alHead(its))), ds)
	} else if (pairp(alHead(its)) && alTruthy(xat21DefHeadP(alHead(alHead(its))))) {
		return xat21ImplItems(alTail(its), am, alCons(alHead(its), ds))
	} else {
		return xat21ImplItems(alTail(its), am, ds)
	}
}

// True when an impl method definition declares a non-pure effect clause.
func xat21DefsImpureP(ds any) bool {
	if (ds == nil) {
		return nil
	} else if (!(alTruthy(xat21PureClauseP(alAt(xat21SplitDef(alHead(ds)), 3))))) {
		return true
	} else {
		return xat21DefsImpureP(alTail(ds))
	}
}

// Impl record `(vec trait-lc type type-key effect-args assoc-map defs pimpl-p form impure-p)`, or nil when the
// form names no known trait. A parameterized impl `(impl (a :where ...) (T (Bx a)) ...)` is flagged pimpl.
func xat21ParseImpl(f any, traits any) any {
	h1 := nth(1, f)
	conc := alAnd(
		pairp(h1),
		func() any {
			return alAnd(xat21NameP(alHead(h1)), func() any { return alHas(traits, xat21Lc(alHead(h1))) })
		},
	)
	hdr := func() any { if alTruthy(conc) { return h1 }; return nth(2, f) }()
	its := func() any { if alTruthy(conc) { return alTail(alTail(f)) }; return alTail(alTail(alTail(f))) }()
	if (!(pairp(hdr) &&
		alTruthy(xat21NameP(alHead(hdr))) &&
		alHas(traits, xat21Lc(alHead(hdr))) &&
		pairp(alTail(hdr)))) {
		return nil
	} else {
		ia := xat21ImplItems(its, map[any]any{}, nil)
		effs := alTail(alTail(hdr))
		return []any{
			xat21Lc(alHead(hdr)),
			alHead(alTail(hdr)),
			xat21Lc(alHead(alTail(hdr))),
			effs,
			alHead(ia),
			alTail(ia),
			(!alTruthy(conc)),
			f,
			alOr((!alTruthy(xat21PureClauseP(effs))), func() any { return xat21DefsImpureP(alTail(ia)) }),
		}
	}
}

// Name and type parameters of a declaration header `Name` or `(Name a ...)`.
func xat21DeclHdr(h any) any {
	if pairp(h) {
		return alCons(alHead(h), xat21HdrTvs(alTail(h), nil))
	} else {
		return alCons(h, nil)
	}
}

// Field types of struct fields (`(f T)` or a bare `f`, typed `any`).
func xat21FieldTys(fs any, acc any) any {
	if (!pairp(fs)) {
		return reverse(acc)
	} else if (pairp(alHead(fs)) && pairp(alTail(alHead(fs)))) {
		return xat21FieldTys(alTail(fs), alCons(alHead(alTail(alHead(fs))), acc))
	} else if alTruthy(xat21NameP(alHead(fs))) {
		return xat21FieldTys(alTail(fs), alCons(alSym("any"), acc))
	} else {
		return xat21FieldTys(alTail(fs), acc)
	}
}

// Variant table of a `data` declaration: ctor-lc -> field types.
func xat21Variants(vs any, acc any) any {
	if (!pairp(vs)) {
		return acc
	} else if alTruthy(xat21NameP(alHead(vs))) {
		return xat21Variants(alTail(vs), alPut(acc, xat21Lc(alHead(vs)), nil))
	} else if (pairp(alHead(vs)) && alTruthy(xat21NameP(alHead(alHead(vs))))) {
		return xat21Variants(
			alTail(vs),
			alPut(acc, xat21Lc(alHead(alHead(vs))), xat21FieldTys(alTail(alHead(vs)), nil)),
		)
	} else {
		return xat21Variants(alTail(vs), acc)
	}
}

// Candidate maker names of a struct: `make-S`, plus `<q>/make-<s>` and `<q>__make-<s>` at every qualifier split,
// covering both module flatteners (`m/S` in alien-lean, `m__S` in alien-verify). A user def of the same name wins in
// `xat21-tyof-call`, so a candidate never overrides a declared return type.
func xat21MakerNames(nlc string, i int64, acc any) any {
	if (i >= alLen(nlc)) {
		return acc
	} else if (alAt(nlc, i) == 47) {
		return xat21MakerNames(
			nlc,
			alWrap((i + 1)),
			alCons(alCat(alSub(nlc, 0, alWrap((i + 1))), "make-", alSub(nlc, alWrap((i + 1)), alLen(nlc))), acc),
		)
	} else if (alTruthy(stringEqAt(nlc, i, "__")) && (i > 0) && (alWrap((i + 2)) < alLen(nlc))) {
		return xat21MakerNames(
			nlc,
			alWrap((i + 1)),
			alCons(alCat(alSub(nlc, 0, alWrap((i + 2))), "make-", alSub(nlc, alWrap((i + 2)), alLen(nlc))), acc),
		)
	} else {
		return xat21MakerNames(nlc, alWrap((i + 1)), acc)
	}
}

// Register maker candidates.
func xat21AddMakers(ns any, nlc any, acc any) any {
	if (ns == nil) {
		return acc
	} else {
		return xat21AddMakers(alTail(ns), nlc, alPut(acc, alHead(ns), nlc))
	}
}

// Index of the last `/` in a string, or -1.
func xat21LastSlash(s string, i int64, last int64) int64 {
	if (i >= alLen(s)) {
		return last
	} else if (alAt(s, i) == 47) {
		return xat21LastSlash(s, alWrap((i + 1)), i)
	} else {
		return xat21LastSlash(s, alWrap((i + 1)), last)
	}
}

// Fresh empty declaration table:
// 0 traits, 1 impls (list), 2 structs, 3 datas, 4 aliases, 5 defs, 6 makers, 7 ctors, 8 method->trait,
// 9 nominal aliases (Wave-T21 newtypes over a scalar, kept as their own type keys).
func xat21EmptySt() any {
	return []any{
		map[any]any{},
		nil,
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
	}
}

// Register one trait and its method names.
func xat21AddTrait(st any, f any) any {
	tr := xat21ParseTrait(f)
	tlc := xat21Lc(alAt(tr, 0))
	return alPut(alPut(st, 0, alPut(alAt(st, 0), tlc, tr)), 8, xat21AddMnames(alAt(tr, 4), tlc, alAt(st, 8)))
}

// Map each method name of a trait to the trait.
func xat21AddMnames(ms any, tlc any, acc any) any {
	if (ms == nil) {
		return acc
	} else {
		return xat21AddMnames(alTail(ms), tlc, alPut(acc, xat21Lc(alAt(alHead(ms), 0)), tlc))
	}
}

// Register one struct, data or alias declaration.
func xat21AddType(st any, f any) any {
	hd := xat21DeclHdr(nth(1, f))
	nlc := xat21Lc(alHead(hd))
	if (alTruthy(xat21Is(alHead(f), "struct")) || alTruthy(xat21Is(alHead(f), "defstruct"))) {
		return alPut(alPut(st, 2, alPut(alAt(st, 2), nlc, []any{alHead(hd), alTail(hd), xat21FieldTys(alTail(alTail(f)), nil)})), 6, xat21AddMakers(xat21MakerNames(nlc, 0, []any{alCat("make-", nlc)}), nlc, alAt(st, 6)))
	} else if alTruthy(xat21Is(alHead(f), "data")) {
		vm := xat21Variants(alTail(alTail(f)), map[any]any{})
		return alPut(alPut(st, 3, alPut(alAt(st, 3), nlc, []any{alHead(hd), alTail(hd), vm})), 7, xat21AddCtors(mapKeys(vm), nlc, alAt(st, 7)))
	} else {
		return alPut(st, 4, alPut(alAt(st, 4), nlc, []any{alHead(hd), alTail(hd), nth(2, f)}))
	}
}

// Map every constructor of a data type to the type.
func xat21AddCtors(ks any, nlc any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xat21AddCtors(alTail(ks), nlc, alPut(acc, alHead(ks), nlc))
	}
}

// Register one top-level def: `(vec name tvars params ret)`.
func xat21AddDef(st any, f any) any {
	sd := xat21SplitDef(f)
	tvs := func() any { if pairp(nth(1, f)) { return xat21HdrTvs(alTail(nth(1, f)), nil) }; return nil }()
	if alTruthy(xat21NameP(alAt(sd, 0))) {
		return alPut(st, 5, alPut(alAt(st, 5), xat21Lc(alAt(sd, 0)), []any{alAt(sd, 0), tvs, alAt(sd, 1), alAt(sd, 2)}))
	} else {
		return st
	}
}

// First pass: traits and types (impls need the trait table).
func xat21CollectA(forms any, st any) any {
	if (forms == nil) {
		return st
	} else {
		f := alHead(forms)
		return xat21CollectA(
			alTail(forms),
			func() any {
				if (!(pairp(f) && alTruthy(xat21PlistP(f)) && pairp(alTail(f)))) {
					return st
				} else if (alTruthy(xat21Is(alHead(f), "trait")) &&
					pairp(nth(1, f)) &&
					alTruthy(xat21NameP(alHead(nth(1, f))))) {
					return xat21AddTrait(st, f)
				} else if (alTruthy(xat21Is(alHead(f), "struct")) ||
					alTruthy(xat21Is(alHead(f), "defstruct")) ||
					alTruthy(xat21Is(alHead(f), "data")) ||
					(alTruthy(xat21Is(alHead(f), "type")) && (xat21Plen(f) == 3))) {
					return xat21AddType(st, f)
				} else if alTruthy(xat21DefHeadP(alHead(f))) {
					return xat21AddDef(st, f)
				} else {
					return st
				}
			}(),
		)
	}
}

// Second pass: impls.
func xat21CollectB(forms any, st any) any {
	if (forms == nil) {
		return alPut(st, 1, reverse(alAt(st, 1)))
	} else {
		f := alHead(forms)
		ir := func() any { if alTruthy(xat21FormP(f, "impl")) { return xat21ParseImpl(f, alAt(st, 0)) }; return nil }()
		return xat21CollectB(
			alTail(forms),
			func() any { if (ir == nil) { return st }; return alPut(st, 1, alCons(ir, alAt(st, 1))) }(),
		)
	}
}

// Declaration table of a flattened program.
func xat21Collect(forms any) any {
	return xat21CollectNt(forms, map[any]any{})
}

// Declaration table of a flattened program whose 0-arity aliases named in `nts` are nominal newtypes: they keep
// their own type key (never expanded to the base) and count as ground, so dispatch matches the compiler's.
func xat21CollectNt(forms any, nts any) any {
	return xat21CollectB(forms, xat21CollectA(forms, alPut(xat21EmptySt(), 9, nts)))
}

// Base of an inline-refined spelling: `(T pred)` and `(T b pred ...)` read as `T`; anything else unchanged.
func xat21Unrefine(ty any) any {
	if (!(pairp(ty) &&
		alTruthy(xat21PlistP(ty)) &&
		alTruthy(xat21NameP(alHead(ty))) &&
		pairp(alTail(ty)))) {
		return ty
	} else if ((xat21Plen(ty) == 2) &&
		pairp(alHead(alTail(ty))) &&
		alTruthy(xat21NameP(alHead(alHead(alTail(ty))))) &&
		(!alTruthy(xat21TypeHeadP(alHead(alHead(alTail(ty))))))) {
		return alHead(ty)
	} else if ((xat21Plen(ty) >= 3) && alTruthy(xat21NameP(alHead(alTail(ty)))) && pairp(nth(2, ty))) {
		return alHead(ty)
	} else {
		return ty
	}
}

// Container and type-constructor heads, which never start a refinement.
func xat21TypeHeadP(h any) bool {
	s := xat21Lc(h)
	return (alEqual(s, "list") ||
		alEqual(s, "vec") ||
		alEqual(s, "map") ||
		alEqual(s, "pvec") ||
		alEqual(s, "set") ||
		alEqual(s, "?") ||
		alEqual(s, "or") ||
		alEqual(s, "fn") ||
		alEqual(s, "dyn") ||
		alEqual(s, "record") ||
		alEqual(s, "tuple") ||
		alEqual(s, "values") ||
		alEqual(s, "pair") ||
		alEqual(s, "i64-vec") ||
		alEqual(s, "f64-vec") ||
		alEqual(s, "u8-vec") ||
		alEqual(s, "and"))
}

// Normalize a type: expand 0-arity aliases (refined aliases to their base), recursively, with bounded fuel.
func xat21NormTy(ty any, st any, fuel int64) any {
	if (fuel <= 0) {
		return ty
	} else if alTruthy(xat21NameP(ty)) {
		a := alMapGetOr(alAt(st, 4), xat21Lc(ty), nil)
		if ((!(a == nil)) && (alAt(a, 1) == nil) && (!(alHas(alAt(st, 9), xat21Lc(ty))))) {
			return xat21NormTy(xat21Unrefine(alAt(a, 2)), st, alWrap((fuel - 1)))
		} else {
			return ty
		}
	} else if (pairp(ty) &&
		alTruthy(xat21PlistP(ty)) &&
		alTruthy(xat21NameP(alHead(ty))) &&
		alHas(alAt(st, 4), xat21Lc(alHead(ty))) &&
		(!(alAt(alGet(alAt(st, 4), xat21Lc(alHead(ty))), 1) == nil))) {
		a := alGet(alAt(st, 4), xat21Lc(alHead(ty)))
		return xat21NormTy(
			xat21SubstTy(xat21Unrefine(alAt(a, 2)), xat21ZipSm(alAt(a, 1), alTail(ty), map[any]any{})),
			st,
			alWrap((fuel - 1)),
		)
	} else if (pairp(ty) && alTruthy(xat21PlistP(ty)) && (!(alTruthy(xat21Is(alHead(ty), "dyn"))))) {
		return xat21NormList(ty, st, alWrap((fuel - 1)), nil)
	} else {
		return ty
	}
}

// Normalize every element of a type list.
func xat21NormList(xs any, st any, fuel int64, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xat21NormList(alTail(xs), st, fuel, alCons(xat21NormTy(alHead(xs), st, fuel), acc))
	}
}

// Canonical key of a type after alias normalization.
func xat21TyKey(ty any, st any) string {
	return xat21Lc(xat21NormTy(ty, st, 16))
}

// First symbol of a type that is a type variable in `tvs` (a map of lowercased names), or nil.
func xat21TyTvar(ty any, tvs any) any {
	if alTruthy(xat21NameP(ty)) {
		if alHas(tvs, xat21Lc(ty)) {
			return xat21Lc(ty)
		} else {
			return nil
		}
	} else if pairp(ty) {
		a := xat21TyTvar(alHead(ty), tvs)
		if (a == nil) {
			return xat21TyTvar(alTail(ty), tvs)
		} else {
			return a
		}
	} else {
		return nil
	}
}

// Map of a list of lowercased names.
func xat21SetOf(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xat21SetOf(alTail(xs), alPut(acc, alHead(xs), true))
	}
}

// Substitute type variables (lowercased keys of `sm`) in a type.
func xat21SubstTy(ty any, sm any) any {
	if alTruthy(xat21NameP(ty)) {
		return alMapGetOr(sm, xat21Lc(ty), ty)
	} else if pairp(ty) {
		return alCons(xat21SubstTy(alHead(ty), sm), xat21SubstTy(alTail(ty), sm))
	} else {
		return ty
	}
}

// Zip type parameters with arguments into a substitution map.
func xat21ZipSm(ps any, as any, acc any) any {
	if ((ps == nil) || (!pairp(as))) {
		return acc
	} else {
		return xat21ZipSm(alTail(ps), alTail(as), alPut(acc, alHead(ps), alHead(as)))
	}
}

// D5 scan: the first of "dyn", "fn" or "any" a packed type mentions through its fields, elements, aliases and
// nested declarations (bounded), or nil.
func xat21TyBad(ty any, st any, seen any, fuel int64) any {
	if (fuel <= 0) {
		return "any"
	} else if (ty == nil) {
		return nil
	} else if alTruthy(xat21NameP(ty)) {
		return xat21NameBad(xat21Lc(ty), nil, st, seen, fuel)
	} else if (!pairp(ty)) {
		return nil
	} else if alTruthy(xat21Is(alHead(ty), "dyn")) {
		return "dyn"
	} else if alTruthy(xat21Is(alHead(ty), "fn")) {
		return "fn"
	} else if (alTruthy(xat21NameP(alHead(ty))) &&
		(alHas(alAt(st, 2), xat21Lc(alHead(ty))) ||
			alHas(alAt(st, 3), xat21Lc(alHead(ty))) ||
			alHas(alAt(st, 4), xat21Lc(alHead(ty))))) {
		a := xat21ListBad(alTail(ty), st, seen, fuel)
		if (a == nil) {
			return xat21NameBad(xat21Lc(alHead(ty)), alTail(ty), st, seen, fuel)
		} else {
			return a
		}
	} else {
		return xat21ListBad(ty, st, seen, fuel)
	}
}

// D5 scan of a list of types.
func xat21ListBad(xs any, st any, seen any, fuel int64) any {
	if (!pairp(xs)) {
		return nil
	} else {
		a := xat21TyBad(alHead(xs), st, seen, alWrap((fuel - 1)))
		if (a == nil) {
			return xat21ListBad(alTail(xs), st, seen, fuel)
		} else {
			return a
		}
	}
}

// D5 scan of a declared name applied to `args`: struct fields, data variant fields and alias targets.
func xat21NameBad(nlc string, args any, st any, seen any, fuel int64) any {
	if alEqual(nlc, "any") {
		return "any"
	} else if alEqual(nlc, "fn") {
		return "fn"
	} else if alHas(seen, nlc) {
		return nil
	} else if alHas(alAt(st, 2), nlc) {
		s := alGet(alAt(st, 2), nlc)
		return xat21ListBad(
			xat21SubstTy(alAt(s, 2), xat21ZipSm(alAt(s, 1), args, map[any]any{})),
			st,
			alPut(seen, nlc, true),
			alWrap((fuel - 1)),
		)
	} else if alHas(alAt(st, 3), nlc) {
		d := alGet(alAt(st, 3), nlc)
		return xat21VarsBad(
			mapKeys(alAt(d, 2)),
			alAt(d, 2),
			xat21ZipSm(alAt(d, 1), args, map[any]any{}),
			st,
			alPut(seen, nlc, true),
			alWrap((fuel - 1)),
		)
	} else if alHas(alAt(st, 4), nlc) {
		a := alGet(alAt(st, 4), nlc)
		return xat21TyBad(
			xat21SubstTy(xat21Unrefine(alAt(a, 2)), xat21ZipSm(alAt(a, 1), args, map[any]any{})),
			st,
			alPut(seen, nlc, true),
			alWrap((fuel - 1)),
		)
	} else {
		return nil
	}
}

// D5 scan of data variants.
func xat21VarsBad(ks any, vm any, sm any, st any, seen any, fuel int64) any {
	if (ks == nil) {
		return nil
	} else {
		a := xat21ListBad(xat21SubstTy(alGet(vm, alHead(ks)), sm), st, seen, fuel)
		if (a == nil) {
			return xat21VarsBad(alTail(ks), vm, sm, st, seen, fuel)
		} else {
			return a
		}
	}
}

// Supertrait closure of a trait in depth-first pre-order with first-visit de-duplication (Wave-T18 B8).
func xat21Closure(stk any, st any, acc any) any {
	if (stk == nil) {
		return reverse(acc)
	} else if alTruthy(xat21SmemP(alHead(stk), acc)) {
		return xat21Closure(alTail(stk), st, acc)
	} else {
		tr := alMapGetOr(alAt(st, 0), alHead(stk), nil)
		return xat21Closure(
			xat21App(func() any { if (tr == nil) { return nil }; return alAt(tr, 3) }(), alTail(stk)),
			st,
			alCons(alHead(stk), acc),
		)
	}
}

// Associated-type names of a trait closure, in walk order.
func xat21ClosureAssocs(tls any, st any, acc any) any {
	if (tls == nil) {
		return reverse(acc)
	} else {
		tr := alMapGetOr(alAt(st, 0), alHead(tls), nil)
		return xat21ClosureAssocs(
			alTail(tls),
			st,
			func() any { if (tr == nil) { return acc }; return xat21App(reverse(alAt(tr, 5)), acc) }(),
		)
	}
}

// Parse a dyn spec `T` or `(T E ... (= (A) Ty) ...)` into `(vec trait-lc effects assoc-map)`.
func xat21Spec(spec any) any {
	if pairp(spec) {
		return []any{
			xat21Lc(alHead(spec)),
			xat21SpecEffs(alTail(spec), nil),
			xat21SpecAssocs(alTail(spec), map[any]any{}),
		}
	} else {
		return []any{xat21Lc(spec), nil, map[any]any{}}
	}
}

// Effect arguments of a dyn spec tail, one per effect parameter and kept raw: every tail element that is not an
// associated-type binding `(= (A) T)`, so a nested effect list such as `((!fs))` is never dropped.
func xat21SpecEffs(xs any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else if (pairp(alHead(xs)) && alTruthy(xat21Is(alHead(alHead(xs)), "="))) {
		return xat21SpecEffs(alTail(xs), acc)
	} else {
		return xat21SpecEffs(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Concrete effect names the variance filter understands (`!pure` included).
func xat21KnownEffectP(s string) bool {
	return (alEqual(s, "!pure") ||
		alEqual(s, "!io") ||
		alEqual(s, "!fs") ||
		alEqual(s, "!fs-ro") ||
		alEqual(s, "!fs-rw") ||
		alEqual(s, "!net") ||
		alEqual(s, "!exec") ||
		alEqual(s, "!actors") ||
		alEqual(s, "!jit") ||
		alEqual(s, "!try") ||
		alEqual(s, "!dyn") ||
		alEqual(s, "!ffi"))
}

// True when an effect argument is provably `!pure`: absent, or (nested lists of) `!pure` only. An effect variable,
// an unknown name or any other shape is not provably pure, so the variance filter then excludes nothing.
func xat21ProvablyPureP(x any) bool {
	if (x == nil) {
		return true
	} else if alTruthy(xat21NameP(x)) {
		return alEqual(xat21Lc(x), "!pure")
	} else if stringp(x) {
		return alEqual(x, "!pure")
	} else if pairp(x) {
		return (alTruthy(xat21ProvablyPureP(alHead(x))) && alTruthy(xat21ProvablyPureP(alTail(x))))
	} else {
		return nil
	}
}

// True when an impl effect argument names a concrete non-pure effect (anywhere in a nested list).
func xat21ConcreteEffectP(x any) bool {
	if (x == nil) {
		return nil
	} else if alTruthy(xat21NameP(x)) {
		return (alTruthy(xat21KnownEffectP(xat21Lc(x))) && (!(alEqual(xat21Lc(x), "!pure"))))
	} else if pairp(x) {
		return (alTruthy(xat21ConcreteEffectP(alHead(x))) || alTruthy(xat21ConcreteEffectP(alTail(x))))
	} else {
		return nil
	}
}

// Associated-type bindings `(= (A) Ty)` of a dyn spec tail.
func xat21SpecAssocs(xs any, acc any) any {
	if (!pairp(xs)) {
		return acc
	} else if (pairp(alHead(xs)) &&
		alTruthy(xat21Is(alHead(alHead(xs)), "=")) &&
		(xat21Plen(alHead(xs)) == 3)) {
		a := nth(1, alHead(xs))
		return xat21SpecAssocs(
			alTail(xs),
			alPut(acc, xat21Lc(func() any { if pairp(a) { return alHead(a) }; return a }()), nth(2, alHead(xs))),
		)
	} else {
		return xat21SpecAssocs(alTail(xs), acc)
	}
}

// Canonical associated-type key of a binding map over a trait's closure assocs (declaration order).
func xat21Akey(names any, am any, st any, acc string) string {
	if (names == nil) {
		return acc
	} else {
		return xat21Akey(
			alTail(names),
			am,
			st,
			func() any { if alHas(am, alHead(names)) { return alCat(acc, ";", alHead(names), "=", xat21TyKey(alGet(am, alHead(names)), st)) }; return acc }(),
		)
	}
}

// Group key `trait|assocs` of a parsed spec.
func xat21Gkey(sp any, st any) string {
	return alCat(alAt(sp, 0), "|", xat21Akey(
		xat21ClosureAssocs(xat21Closure([]any{alAt(sp, 0)}, st, nil), st, nil),
		alAt(sp, 2),
		st,
		"",
	))
}

// Bind one name to a type (nil = unknown) in a scope map.
func xat21EnvBind(env any, nm any, ty any) any {
	if alTruthy(xat21NameP(nm)) {
		return alPut(env, xat21Lc(nm), []any{ty})
	} else {
		return env
	}
}

// Type stored for a declared parameter or binder type: a `(vec 'tp a)` marker for a type variable in scope.
func xat21DeclTy(ty any, tvs any) any {
	if (ty == nil) {
		return nil
	} else if (alTruthy(xat21NameP(ty)) && alHas(tvs, xat21Lc(ty))) {
		return []any{alSym("tp"), xat21Lc(ty)}
	} else {
		return xat21Unrefine(ty)
	}
}

// Scope of a parameter list.
func xat21ParamEnv(ps any, env any, tvs any) any {
	if (!pairp(ps)) {
		return env
	} else {
		p := xat21Param(alHead(ps))
		return xat21ParamEnv(alTail(ps), xat21EnvBind(env, alHead(p), xat21DeclTy(alTail(p), tvs)), tvs)
	}
}

// Forget every variable a `match` pattern binds, typing `(: v T)` binders with `T` and skipping constructor heads.
func xat21PatEnv(pat any, env any, tvs any, st any) any {
	if (pairp(pat) &&
		alTruthy(xat21Is(alHead(pat), ":")) &&
		(xat21Plen(pat) == 3) &&
		alTruthy(xat21NameP(nth(1, pat)))) {
		return xat21EnvBind(env, nth(1, pat), xat21DeclTy(nth(2, pat), tvs))
	} else if (pairp(pat) && alTruthy(xat21Is(alHead(pat), "quote"))) {
		return env
	} else if (pairp(pat) && alTruthy(xat21NameP(alHead(pat)))) {
		return xat21PatListEnv(alTail(pat), env, tvs, st)
	} else if pairp(pat) {
		return xat21PatEnv(alTail(pat), xat21PatEnv(alHead(pat), env, tvs, st), tvs, st)
	} else if (alTruthy(xat21NameP(pat)) &&
		(!(alEqual(xat21Lc(pat), "_"))) &&
		(!(alHas(alAt(st, 7), xat21Lc(pat))))) {
		return xat21EnvBind(env, pat, nil)
	} else {
		return env
	}
}

// Bind variables across sub-patterns of a compound `match` pattern.
func xat21PatListEnv(ps any, env any, tvs any, st any) any {
	if (!pairp(ps)) {
		return env
	} else {
		return xat21PatListEnv(alTail(ps), xat21PatEnv(alHead(ps), env, tvs, st), tvs, st)
	}
}

// Bind every name of an `mv-let` / `bind` binder list (with optional `(: v T)` or `(v T)` annotations).
func xat21VarsEnv(vs any, env any, tvs any) any {
	if (!pairp(vs)) {
		return env
	} else if (pairp(alHead(vs)) &&
		alTruthy(xat21Is(alHead(alHead(vs)), ":")) &&
		(xat21Plen(alHead(vs)) == 3) &&
		alTruthy(xat21NameP(nth(1, alHead(vs))))) {
		return xat21VarsEnv(
			alTail(vs),
			xat21EnvBind(env, nth(1, alHead(vs)), xat21DeclTy(nth(2, alHead(vs)), tvs)),
			tvs,
		)
	} else if (pairp(alHead(vs)) && alTruthy(xat21NameP(alHead(alHead(vs)))) && pairp(alTail(alHead(vs)))) {
		return xat21VarsEnv(
			alTail(vs),
			xat21EnvBind(env, alHead(alHead(vs)), xat21DeclTy(alHead(alTail(alHead(vs))), tvs)),
			tvs,
		)
	} else if alTruthy(xat21NameP(alHead(vs))) {
		return xat21VarsEnv(alTail(vs), xat21EnvBind(env, alHead(vs), nil), tvs)
	} else {
		return xat21VarsEnv(alTail(vs), env, tvs)
	}
}

// Element type of a `(list T)`, `(vec T)` or `(pvec T)` type, or nil.
func xat21ElemTy(ty any) any {
	if (pairp(ty) &&
		(xat21Plen(ty) == 2) &&
		(alTruthy(xat21Is(alHead(ty), "list")) ||
			alTruthy(xat21Is(alHead(ty), "vec")) ||
			alTruthy(xat21Is(alHead(ty), "pvec")))) {
		return alHead(alTail(ty))
	} else {
		return nil
	}
}

// Infer type parameters of a generic constructor from argument types: `(S T1 ...)`, or a `(vec 'tp a)` marker
// naming the first parameter left unresolved.
func xat21GenApp(nm any, tps any, ftys any, args any, env any, cx any) any {
	sm := xat21InferTps(ftys, args, env, cx, map[any]any{})
	return xat21GenAppLoop(nm, tps, sm, nil)
}

// Build the instance type or the unresolved marker.
func xat21GenAppLoop(nm any, tps any, sm any, acc any) any {
	if (tps == nil) {
		return alCons(nm, reverse(acc))
	} else if alHas(sm, alHead(tps)) {
		return xat21GenAppLoop(nm, alTail(tps), sm, alCons(alGet(sm, alHead(tps)), acc))
	} else {
		return []any{alSym("tp-unres"), alHead(tps)}
	}
}

// Bind a field type that is exactly a type parameter to the argument's concrete type.
func xat21InferTps(ftys any, args any, env any, cx any, sm any) any {
	if ((!pairp(ftys)) || (!pairp(args))) {
		return sm
	} else {
		at1 := xat21Tyof(alHead(args), env, cx)
		return xat21InferTps(
			alTail(ftys),
			alTail(args),
			env,
			cx,
			func() any {
				if (alTruthy(xat21NameP(alHead(ftys))) &&
					(!(at1 == nil)) &&
					(!vecp(at1)) &&
					(!(alHas(sm, xat21Lc(alHead(ftys)))))) {
					return alPut(sm, xat21Lc(alHead(ftys)), at1)
				} else {
					return sm
				}
			}(),
		)
	}
}

// Static type of an expression, nil when unknown, or a `(vec 'tp a)` marker for a type variable.
func xat21Tyof(e any, env any, cx any) any {
	st := alAt(cx, 0)
	if alTruthy(integerp(e)) {
		return alSym("i64")
	} else if stringp(e) {
		return alSym("str")
	} else if alEq(e, true) {
		return alSym("bool")
	} else if alTruthy(xat21NameP(e)) {
		b := alMapGetOr(env, xat21Lc(e), nil)
		if (!(b == nil)) {
			return alHead(b)
		} else if alHas(alAt(st, 7), xat21Lc(e)) {
			return xat21CtorTy(xat21Lc(e), nil, env, cx)
		} else {
			return nil
		}
	} else if (!(pairp(e) && alTruthy(xat21PlistP(e)) && alTruthy(xat21NameP(alHead(e))))) {
		return nil
	} else {
		return xat21TyofCall(e, env, cx)
	}
}

// Static type of a call form (see `xat21-tyof`).
func xat21TyofCall(e any, env any, cx any) any {
	st := alAt(cx, 0)
	h := xat21Lc(alHead(e))
	lhs := func() any { if alTruthy(xat21SpecialHeadP(alHead(e))) { return nil }; return alMapGetOr(env, h, nil) }()
	if (!(lhs == nil)) {
		return nil
	} else if (alEqual(h, "pack-dyn") && pairp(alTail(e))) {
		return []any{alSym("dyn"), alHead(alTail(e))}
	} else if alHas(alAt(st, 5), h) {
		d := alGet(alAt(st, 5), h)
		if ((alAt(d, 3) == nil) ||
			(!(xat21TyTvar(alAt(d, 3), xat21SetOf(alAt(d, 1), map[any]any{})) == nil))) {
			return nil
		} else {
			return xat21Unrefine(alAt(d, 3))
		}
	} else if alHas(alAt(st, 6), h) {
		s := alGet(alAt(st, 2), alGet(alAt(st, 6), h))
		if (alAt(s, 1) == nil) {
			return alAt(s, 0)
		} else {
			return xat21GenApp(alAt(s, 0), alAt(s, 1), alAt(s, 2), alTail(e), env, cx)
		}
	} else if alHas(alAt(st, 7), h) {
		return xat21CtorTy(h, alTail(e), env, cx)
	} else if (alEqual(h, "car") || alEqual(h, "first")) {
		return xat21ElemTy(xat21Tyof(nth(1, e), env, cx))
	} else if alEqual(h, "nth") {
		return xat21ElemTy(xat21Tyof(nth(2, e), env, cx))
	} else if alEqual(h, "cdr") {
		t1 := xat21Tyof(nth(1, e), env, cx)
		if (xat21ElemTy(t1) == nil) {
			return nil
		} else {
			return t1
		}
	} else if alEqual(h, "progn") {
		return xat21Tyof(xat21Last(alTail(e)), env, cx)
	} else if ((alEqual(h, "let") || alEqual(h, "let*")) && pairp(alTail(e))) {
		return xat21Tyof(
			xat21Last(alTail(alTail(e))),
			alHead(xat21BindsEnv(alHead(alTail(e)), env, cx, alEqual(h, "let*"), nil)),
			cx,
		)
	} else if (alEqual(h, "if") && (xat21Plen(e) == 4)) {
		a := xat21Tyof(nth(2, e), env, cx)
		b := xat21Tyof(nth(3, e), env, cx)
		if ((!(a == nil)) && (!vecp(a)) && (!(b == nil)) && alEqual(xat21TyKey(a, st), xat21TyKey(b, st))) {
			return a
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Last element of a proper list.
func xat21Last(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return xat21Last(alTail(xs))
	}
}

// Type of a data constructor application (generic data types infer their parameters).
func xat21CtorTy(clc string, args any, env any, cx any) any {
	st := alAt(cx, 0)
	d := alGet(alAt(st, 3), alGet(alAt(st, 7), clc))
	if (alAt(d, 1) == nil) {
		return alAt(d, 0)
	} else {
		return xat21GenApp(alAt(d, 0), alAt(d, 1), alGet(alAt(d, 2), clc), args, env, cx)
	}
}

// Extend a scope with `let` bindings; `seq` threads earlier binders into later initializers (`let*`).
// Returns `(cons env' inner-env-for-inits)` where the second is unused by callers that walk separately.
func xat21BindsEnv(bs any, env any, cx any, seq any, acc any) any {
	if (!pairp(bs)) {
		return alCons(xat21BindAll(reverse(acc), env), nil)
	} else {
		b := alHead(bs)
		nm := func() any {
			if (pairp(b) && pairp(alHead(b))) {
				return alHead(alHead(b))
			} else if pairp(b) {
				return alHead(b)
			} else {
				return b
			}
		}()
		dty := func() any { if (pairp(b) && pairp(alHead(b)) && pairp(alTail(alHead(b)))) { return alHead(alTail(alHead(b))) }; return nil }()
		srcEnv := func() any { if alTruthy(seq) { return xat21BindAll(reverse(acc), env) }; return env }()
		ty := func() any { if (dty == nil) { return func() any { if (pairp(b) && pairp(alTail(b))) { return xat21Tyof(nth(1, b), srcEnv, cx) }; return nil }() }; return xat21DeclTy(dty, alAt(cx, 2)) }()
		return xat21BindsEnv(alTail(bs), env, cx, seq, alCons(alCons(nm, ty), acc))
	}
}

// Apply `(name . type)` pairs to a scope in order.
func xat21BindAll(ps any, env any) any {
	if (ps == nil) {
		return env
	} else {
		return xat21BindAll(alTail(ps), xat21EnvBind(env, alHead(alHead(ps)), alTail(alHead(ps))))
	}
}

// Walk a list of expressions under one scope.
func xat21WalkList(es any, env any, cx any, acc any, out any) any {
	if (es == nil) {
		return alCons(reverse(out), acc)
	} else if (!pairp(es)) {
		return alCons(xat21App(reverse(out), es), acc)
	} else {
		r := xat21Walk(alHead(es), env, cx, acc)
		return xat21WalkList(alTail(es), env, cx, alTail(r), alCons(alHead(r), out))
	}
}

// Walk `let` / `let*` / `par-let`: initializers in the outer (or threaded) scope, bodies in the extended one.
func xat21WalkLet(e any, env any, cx any, acc any) any {
	seq := xat21Is(alHead(e), "let*")
	be := xat21BindsEnv(alHead(alTail(e)), env, cx, seq, nil)
	ri := xat21WalkBinds(alHead(alTail(e)), env, cx, acc, seq, nil)
	rb := xat21WalkList(alTail(alTail(e)), alHead(be), cx, alTail(ri), nil)
	return alCons(alCons(alHead(e), alCons(alHead(ri), alHead(rb))), alTail(rb))
}

// Walk binding initializers, threading the scope for `let*`.
func xat21WalkBinds(bs any, env any, cx any, acc any, seq any, out any) any {
	if (!pairp(bs)) {
		return alCons(reverse(out), acc)
	} else {
		b := alHead(bs)
		if (pairp(b) && pairp(alTail(b))) {
			r := xat21Walk(nth(1, b), env, cx, acc)
			env2 := func() any { if alTruthy(seq) { return alHead(xat21BindsEnv([]any{b}, env, cx, nil, nil)) }; return env }()
			return xat21WalkBinds(
				alTail(bs),
				env2,
				cx,
				alTail(r),
				seq,
				alCons(alCons(alHead(b), alCons(alHead(r), alTail(alTail(b)))), out),
			)
		} else {
			return xat21WalkBinds(alTail(bs), env, cx, acc, seq, alCons(b, out))
		}
	}
}

// Walk `mv-let` / `bind`: `(head (vars) init body...)`, vars unknown-typed in the body.
func xat21WalkMv(e any, env any, cx any, acc any) any {
	ri := xat21Walk(nth(2, e), env, cx, acc)
	env2 := xat21VarsEnv(nth(1, e), env, alAt(cx, 2))
	rb := xat21WalkList(alTail(alTail(alTail(e))), env2, cx, alTail(ri), nil)
	return alCons(alCons(alHead(e), alCons(nth(1, e), alCons(alHead(ri), alHead(rb)))), alTail(rb))
}

// Walk `lambda`: typed or untyped parameters shadow the enclosing scope.
func xat21WalkLambda(e any, env any, cx any, acc any) any {
	penv := xat21ParamEnv(alHead(alTail(e)), env, alAt(cx, 2))
	rp := xat21WalkParams(alHead(alTail(e)), penv, cx, acc, nil)
	rb := xat21WalkList(alTail(alTail(e)), penv, cx, alTail(rp), nil)
	return alCons(alCons(alHead(e), alCons(alHead(rp), alHead(rb))), alTail(rb))
}

// Walk the predicates of `(x T pred ...)` parameter specs (code under the parameter scope: a pack site may hide in
// a parameter refinement), keeping names and types as written.
func xat21WalkParams(ps any, env any, cx any, acc any, out any) any {
	if (!pairp(ps)) {
		return alCons(xat21App(reverse(out), ps), acc)
	} else if (pairp(alHead(ps)) && alTruthy(xat21PlistP(alHead(ps))) && (xat21Plen(alHead(ps)) >= 3)) {
		r := xat21WalkList(alTail(alTail(alHead(ps))), env, cx, acc, nil)
		return xat21WalkParams(
			alTail(ps),
			env,
			cx,
			alTail(r),
			alCons(alCons(alHead(alHead(ps)), alCons(alHead(alTail(alHead(ps))), alHead(r))), out),
		)
	} else {
		return xat21WalkParams(alTail(ps), env, cx, acc, alCons(alHead(ps), out))
	}
}

// Walk `match`-family clauses: pattern variables shadow; `(: v T)` binders carry `T`.
func xat21WalkClauses(cs any, env any, cx any, acc any, out any) any {
	if (!pairp(cs)) {
		return alCons(reverse(out), acc)
	} else if (!(pairp(alHead(cs)) && alTruthy(xat21PlistP(alHead(cs))))) {
		return xat21WalkClauses(alTail(cs), env, cx, acc, alCons(alHead(cs), out))
	} else {
		rb := xat21WalkList(
			alTail(alHead(cs)),
			xat21PatEnv(alHead(alHead(cs)), env, alAt(cx, 2), alAt(cx, 0)),
			cx,
			acc,
			nil,
		)
		return xat21WalkClauses(
			alTail(cs),
			env,
			cx,
			alTail(rb),
			alCons(alCons(alHead(alHead(cs)), alHead(rb)), out),
		)
	}
}

// Walk `case` clauses: keys are data, bodies are code.
func xat21WalkCase(cs any, env any, cx any, acc any, out any) any {
	if (!pairp(cs)) {
		return alCons(reverse(out), acc)
	} else if (!pairp(alHead(cs))) {
		return xat21WalkCase(alTail(cs), env, cx, acc, alCons(alHead(cs), out))
	} else {
		rb := xat21WalkList(alTail(alHead(cs)), env, cx, acc, nil)
		return xat21WalkCase(
			alTail(cs),
			env,
			cx,
			alTail(rb),
			alCons(alCons(alHead(alHead(cs)), alHead(rb)), out),
		)
	}
}

// Add a site or factor record to the accumulator.
func xat21AccSite(acc any, s any) any {
	return []any{alCons(s, alAt(acc, 0)), alAt(acc, 1)}
}

func xat21AccFactor(acc any, f any) any {
	return []any{alAt(acc, 0), alCons(f, alAt(acc, 1))}
}

// Walk one expression.
func xat21Walk(e any, env any, cx any, acc any) any {
	if (!(pairp(e) && alTruthy(xat21PlistP(e)))) {
		return alCons(e, acc)
	} else if (!alTruthy(xat21NameP(alHead(e)))) {
		return xat21WalkList(e, env, cx, acc, nil)
	} else if alTruthy(xat21SpecialHeadP(alHead(e))) {
		return xat21WalkForm(e, env, cx, acc)
	} else if alHas(env, xat21Lc(alHead(e))) {
		return xat21WalkList(e, env, cx, acc, nil)
	} else {
		return xat21WalkForm(e, env, cx, acc)
	}
}

// Special forms the compiler keeps special even when a local binder takes their name (a parameter named `let` or
// `pack-dyn` does not turn `(let ...)` or `(pack-dyn ...)` into a call), so the walk never lets a binder shadow them.
func xat21SpecialHeadP(h any) bool {
	s := xat21Lc(h)
	return (alEqual(s, "quote") ||
		alEqual(s, "pack-dyn") ||
		alEqual(s, "let") ||
		alEqual(s, "let*") ||
		alEqual(s, "par-let") ||
		alEqual(s, "mv-let") ||
		alEqual(s, "bind") ||
		alEqual(s, "lambda") ||
		alEqual(s, "match") ||
		alEqual(s, "recv-match") ||
		alEqual(s, "case") ||
		alEqual(s, "progn") ||
		alEqual(s, "if") ||
		alEqual(s, "cond") ||
		alEqual(s, "and") ||
		alEqual(s, "or"))
}

// Walk a form headed by a symbol that is not a local binder.
func xat21WalkForm(e any, env any, cx any, acc any) any {
	h := xat21Lc(alHead(e))
	if alEqual(h, "quote") {
		return alCons(e, acc)
	} else if (alEqual(h, "pack-dyn") && (xat21Plen(e) == 3)) {
		return xat21WalkPack(e, env, cx, acc)
	} else if ((alEqual(h, "let") || alEqual(h, "let*") || alEqual(h, "par-let")) &&
		(xat21Plen(e) >= 2) &&
		alTruthy(xat21PlistP(alHead(alTail(e))))) {
		return xat21WalkLet(e, env, cx, acc)
	} else if ((alEqual(h, "mv-let") || alEqual(h, "bind")) && (xat21Plen(e) >= 3)) {
		return xat21WalkMv(e, env, cx, acc)
	} else if (alEqual(h, "lambda") && (xat21Plen(e) >= 2)) {
		return xat21WalkLambda(e, env, cx, acc)
	} else if ((alEqual(h, "match") || alEqual(h, "recv-match")) && (xat21Plen(e) >= 2)) {
		rs := xat21Walk(alHead(alTail(e)), env, cx, acc)
		rc := xat21WalkClauses(alTail(alTail(e)), env, cx, alTail(rs), nil)
		return alCons(alCons(alHead(e), alCons(alHead(rs), alHead(rc))), alTail(rc))
	} else if (alEqual(h, "case") && (xat21Plen(e) >= 2)) {
		rs := xat21Walk(alHead(alTail(e)), env, cx, acc)
		rc := xat21WalkCase(alTail(alTail(e)), env, cx, alTail(rs), nil)
		return alCons(alCons(alHead(e), alCons(alHead(rs), alHead(rc))), alTail(rc))
	} else if (alHas(alAt(alAt(cx, 0), 8), h) && pairp(alTail(e))) {
		r := xat21WalkList(
			alTail(e),
			env,
			cx,
			xat21AccFactor(
				acc,
				[]any{alAt(cx, 1), alGet(alAt(alAt(cx, 0), 8), h), xat21Tyof(alHead(alTail(e)), env, cx)},
			),
			nil,
		)
		return alCons(alCons(alHead(e), alHead(r)), alTail(r))
	} else {
		r := xat21WalkList(alTail(e), env, cx, acc, nil)
		return alCons(alCons(alHead(e), alHead(r)), alTail(r))
	}
}

// Resolve one pack site: its group, kind (`conc` or `tparam`), concrete type key or type variable, or a
// D1/D2/D5 diagnostic, and rewrite it through the table when the group is generated.
func xat21WalkPack(e any, env any, cx any, acc any) any {
	st := alAt(cx, 0)
	rx := xat21Walk(nth(2, e), env, cx, acc)
	sp := xat21Spec(nth(1, e))
	gk := xat21Gkey(sp, st)
	ty := xat21Tyof(nth(2, e), env, cx)
	site := xat21SiteOf(e, sp, gk, ty, cx)
	g := alMapGetOr(alAt(cx, 3), gk, nil)
	out := func() any {
		if ((g == nil) || (!(alAt(site, 5) == nil))) {
			return []any{alHead(e), nth(1, e), alHead(rx)}
		} else if alEq(alAt(site, 2), alSym("tparam")) {
			return []any{alAt(g, 2), alHead(rx)}
		} else {
			c := alMapGetOr(alAt(g, 1), alAt(site, 3), nil)
			if (c == nil) {
				return []any{alHead(e), nth(1, e), alHead(rx)}
			} else {
				return []any{c, alHead(rx)}
			}
		}
	}()
	return alCons(out, xat21AccSite(alTail(rx), site))
}

// Site record `(vec group trait kind value ctx error type)`.
func xat21SiteOf(e any, sp any, gk any, ty any, cx any) any {
	st := alAt(cx, 0)
	txt := alCat("(pack-dyn ", formatSexp(nth(1, e)), " ...)")
	ctx := alAt(cx, 1)
	nty := func() any { if ((ty == nil) || vecp(ty)) { return ty }; return xat21NormTy(ty, st, 16) }()
	tv := func() any { if ((nty == nil) || vecp(nty)) { return nil }; return xat21TyTvar(nty, alAt(cx, 2)) }()
	if (nty == nil) {
		return []any{gk, alAt(sp, 0), alSym("err"), nil, ctx, xat21MsgD1(txt, ctx), nil, txt}
	} else if (vecp(nty) && alEq(alAt(nty, 0), alSym("tp")) && alHas(alAt(cx, 2), alAt(nty, 1))) {
		return []any{gk, alAt(sp, 0), alSym("tparam"), alAt(nty, 1), ctx, nil, nil, txt}
	} else if vecp(nty) {
		return []any{gk, alAt(sp, 0), alSym("err"), nil, ctx, xat21MsgD2(txt, ctx, alAt(nty, 1)), nil, txt}
	} else if (!(tv == nil)) {
		return []any{gk, alAt(sp, 0), alSym("err"), nil, ctx, xat21MsgD2(txt, ctx, tv), nil, txt}
	} else if (!(xat21TyBadDyn(nty) == nil)) {
		return []any{
			gk,
			alAt(sp, 0),
			alSym("err"),
			nil,
			ctx,
			xat21MsgD5(alAt(sp, 0), xat21Lc(nty), "dyn"),
			nil,
			txt,
		}
	} else {
		return []any{gk, alAt(sp, 0), alSym("conc"), xat21Lc(nty), ctx, nil, nty, txt}
	}
}

// True when a type mentions `(dyn ...)` syntactically (packing a dyn value).
func xat21TyBadDyn(ty any) any {
	if (!pairp(ty)) {
		return nil
	} else if alTruthy(xat21Is(alHead(ty), "dyn")) {
		return true
	} else {
		return alOr(xat21TyBadDyn(alHead(ty)), func() any { return xat21TyBadDyn(alTail(ty)) })
	}
}

// D1: the packed operand's concrete type is not statically determined.
func xat21MsgD1(txt string, ctx string) string {
	return alCat("Unmodelled dyn pack site: cannot determine the concrete type packed at ", txt, " in ", ctx)
}

// D2: a type parameter is left unresolved (or the instance set has no match).
func xat21MsgD2(txt string, ctx string, a string) string {
	return alCat("Unmodelled dyn pack site: ", txt, " in ", ctx, " leaves type parameter ", a, " unresolved within the instance budget")
}

// D3: a reached `(dyn T)` has an empty closed set.
func xat21MsgD3(tn string, ctx string) string {
	return alCat("Unmodelled dyn value: (dyn ", tn, ") has no pack site in the verified program (needed by ", ctx, ")")
}

// D4: a packed type's method is impure.
func xat21MsgD4(tn string, ty string, m string) string {
	return alCat("Unmodelled dyn value: (dyn ", tn, ") packs ", ty, ", whose method ", m, " is impure")
}

// D5: a packed type contains a dyn, fn or any value.
func xat21MsgD5(tn string, ty string, what string) string {
	return alCat("Unmodelled dyn value: (dyn ", tn, ") packs ", ty, ", which contains a ", what, " value")
}

// D6: an exported trait in a partial program.
func xat21MsgD6(tn string) string {
	return alCat("Unmodelled dyn value: (dyn ", tn, ") is exported and the verified input is not a whole program, so its pack sites are not closed")
}

// D7: a precompiled unit may pack the trait.
func xat21MsgD7(tn string, u string) string {
	return alCat("Unmodelled dyn value: (dyn ", tn, ") may be packed by precompiled unit ", u)
}

// D8: recursion through a dispatcher without a measure on every member.
func xat21MsgD8(f string, tn string) string {
	return alCat("Unmodelled dyn recursion: ", f, " reaches itself through (dyn ", tn, ") with no termination measure")
}

// D9: case-split budget or instance cap exceeded.
func xat21MsgD9(tn string, ctx string, n int64) string {
	return alCat("Unmodelled dyn value: (dyn ", tn, ") in ", ctx, " exceeds the closed-world budget (", alStr(n), " cases)")
}

// Closed-world budgets: case splits per context (D9) and packed types per trait (instance fixpoint cap).
func xat21SplitCap() int64 {
	return 256
}

func xat21InstCap() int64 {
	return 64
}

// Module information of the pre-flattening program: `(vec exported-traits module-names imports meta-forms)`,
// exported traits as qualified lowercase `m/t` names.
func xat21ModInfo(forms any, ex any, mods any, imps any, metas any) any {
	if (!pairp(forms)) {
		return []any{ex, mods, imps, metas}
	} else {
		f := alHead(forms)
		if (alTruthy(xat21FormP(f, "module")) &&
			pairp(alTail(f)) &&
			alTruthy(xat21NameP(alHead(alTail(f))))) {
			r := xat21ModInfo(alTail(alTail(f)), nil, nil, imps, metas)
			return xat21ModInfo(
				alTail(forms),
				xat21App(
					xat21ModExports(
						xat21Lc(alHead(alTail(f))),
						alTail(alTail(f)),
						xat21ModTraits(alTail(alTail(f)), nil),
					),
					ex,
				),
				alCons(xat21Lc(alHead(alTail(f))), mods),
				alAt(r, 2),
				alAt(r, 3),
			)
		} else if (alTruthy(xat21FormP(f, "import")) &&
			pairp(alTail(f)) &&
			alTruthy(xat21NameP(alHead(alTail(f))))) {
			return xat21ModInfo(alTail(forms), ex, mods, alCons(xat21Lc(alHead(alTail(f))), imps), metas)
		} else if (alTruthy(xat21FormP(f, "__xa_impl_meta")) || alTruthy(xat21FormP(f, "__xa_impl_meta2"))) {
			return xat21ModInfo(alTail(forms), ex, mods, imps, alCons(f, metas))
		} else {
			return xat21ModInfo(alTail(forms), ex, mods, imps, metas)
		}
	}
}

// Lowercased base names of the traits a module body declares.
func xat21ModTraits(body any, acc any) any {
	if (!pairp(body)) {
		return acc
	} else if (alTruthy(xat21FormP(alHead(body), "trait")) && pairp(nth(1, alHead(body)))) {
		return xat21ModTraits(alTail(body), alCons(xat21Lc(alHead(nth(1, alHead(body)))), acc))
	} else {
		return xat21ModTraits(alTail(body), acc)
	}
}

// Qualified names of the module's traits listed in its `(export ...)` clauses.
func xat21ModExports(m string, body any, trs any) any {
	if (!pairp(body)) {
		return nil
	} else if alTruthy(xat21FormP(alHead(body), "export")) {
		return xat21App(xat21ExpHits(m, alTail(alHead(body)), trs, nil), xat21ModExports(m, alTail(body), trs))
	} else {
		return xat21ModExports(m, alTail(body), trs)
	}
}

// Exported names that are traits of the module.
func xat21ExpHits(m string, xs any, trs any, acc any) any {
	if (!pairp(xs)) {
		return acc
	} else if (alTruthy(xat21NameP(alHead(xs))) && alTruthy(xat21SmemP(xat21Lc(alHead(xs)), trs))) {
		return xat21ExpHits(
			m,
			alTail(xs),
			trs,
			alCons(alCat(m, "/", xat21Lc(alHead(xs))), alCons(alCat(m, "__", xat21Lc(alHead(xs))), acc)),
		)
	} else {
		return xat21ExpHits(m, alTail(xs), trs, acc)
	}
}

// True when the flattened program defines `main` or `xa-cli-main` (a whole program).
func xat21WholeP(forms any) bool {
	if (forms == nil) {
		return nil
	} else if (pairp(alHead(forms)) &&
		alTruthy(xat21DefHeadP(alHead(alHead(forms)))) &&
		pairp(alTail(alHead(forms))) &&
		(alTruthy(xat21Is(nth(1, alHead(forms)), "main")) ||
			alTruthy(xat21Is(nth(1, alHead(forms)), "xa-cli-main")))) {
		return true
	} else {
		return xat21WholeP(alTail(forms))
	}
}

// Base name of a qualified trait name (`m/t` -> `t`).
func xat21Base(s string) string {
	i := xat21LastSlash(s, 0, -1)
	if (i < 0) {
		return s
	} else {
		return alSub(s, alWrap((i + 1)), alLen(s))
	}
}

// Unit label of an impl metadata record: its first symbol or string, or `unknown`.
func xat21MetaUnit(f any) string {
	if (pairp(alTail(f)) && stringp(alHead(alTail(f)))) {
		return alHead(alTail(f))
	} else if (pairp(alTail(f)) && alTruthy(xat21NameP(alHead(alTail(f))))) {
		return xat21Lc(alHead(alTail(f)))
	} else {
		return "unknown"
	}
}

// D7 (impl records): the first metadata record mentioning the trait's name.
func xat21MetaHit(tn string, metas any) any {
	if (metas == nil) {
		return nil
	} else if alTruthy(func() any {
		ss := xat21Syms(alHead(metas))
		return alOr(
			alHas(ss, tn),
			func() any {
				return alOr(
					alHas(ss, xat21Base(tn)),
					func() any {
						return xat21StrMentionP([]any{alHead(metas)}, xat21Base(tn))
					},
				)
			},
		)
	}()) {
		return xat21MetaUnit(alHead(metas))
	} else {
		return xat21MetaHit(tn, alTail(metas))
	}
}

// True when a string literal in a tree mentions a name (impl records may carry names as strings).
func xat21StrMentionP(stk any, nm string) bool {
	if (stk == nil) {
		return nil
	} else if pairp(alHead(stk)) {
		return xat21StrMentionP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), nm)
	} else if (stringp(alHead(stk)) && (stringFind(stringDowncase(alHead(stk)), nm, 0) >= 0)) {
		return true
	} else {
		return xat21StrMentionP(alTail(stk), nm)
	}
}

// First import of a module the input does not define (a precompiled unit), or nil.
func xat21ExtImport(imps any, mods any) any {
	if (imps == nil) {
		return nil
	} else if alTruthy(xat21SmemP(alHead(imps), mods)) {
		return xat21ExtImport(alTail(imps), mods)
	} else {
		return alHead(imps)
	}
}

// D6 / D7 for one trait: nil when closed, else the diagnostic.
func xat21ClosedErr(tn string, mi any, whole any) any {
	exported := xat21SmemP(tn, alAt(mi, 0))
	mh := xat21MetaHit(tn, alAt(mi, 3))
	if (!(mh == nil)) {
		return xat21MsgD7(tn, mh)
	} else if (alTruthy(exported) && (!alTruthy(whole))) {
		return xat21MsgD6(tn)
	} else if (alTruthy(exported) && (!(xat21ExtImport(alAt(mi, 2), alAt(mi, 1)) == nil))) {
		return xat21MsgD7(tn, xat21ExtImport(alAt(mi, 2), alAt(mi, 1)))
	} else {
		return nil
	}
}

// Occurrences `(vec group trait ctx effects assoc-map)` of every `(dyn spec)` and `(pack-dyn spec ...)` in a tree.
func xat21Occ(stk any, ctx string, st any, acc any) any {
	if (stk == nil) {
		return acc
	} else if (!(pairp(alHead(stk)) && alTruthy(xat21PlistP(alHead(stk))))) {
		return xat21Occ(alTail(stk), ctx, st, acc)
	} else if alTruthy(xat21Is(alHead(alHead(stk)), "quote")) {
		return xat21Occ(alTail(stk), ctx, st, acc)
	} else if ((alTruthy(xat21Is(alHead(alHead(stk)), "dyn")) && (xat21Plen(alHead(stk)) == 2)) ||
		(alTruthy(xat21Is(alHead(alHead(stk)), "pack-dyn")) && (xat21Plen(alHead(stk)) == 3))) {
		sp := xat21Spec(nth(1, alHead(stk)))
		return xat21Occ(
			xat21App(alTail(alTail(alHead(stk))), alTail(stk)),
			ctx,
			st,
			alCons([]any{xat21Gkey(sp, st), alAt(sp, 0), ctx, alAt(sp, 1), alAt(sp, 2)}, acc),
		)
	} else {
		return xat21Occ(xat21App(alHead(stk), alTail(stk)), ctx, st, acc)
	}
}

// True when a parameter list mentions a `dyn` type (a law quantifying over dyn keeps the Wave-T18 message).
func xat21ParamsDynP(ps any) bool {
	return (!(xat21Occ([]any{ps}, "", xat21EmptySt(), nil) == nil))
}

// Walk a def-like form `(head name params tail...)`: the tail is walked under the parameter scope.
func xat21WalkDef(f any, st any, ctx string, tvs any, table any, acc any) any {
	cx := []any{st, ctx, tvs, table}
	penv := xat21ParamEnv(nth(2, f), map[any]any{}, tvs)
	rp := xat21WalkParams(nth(2, f), penv, cx, acc, nil)
	r := xat21WalkList(alTail(alTail(alTail(f))), penv, cx, alTail(rp), nil)
	return alCons(alCons(alHead(f), alCons(nth(1, f), alCons(alHead(rp), alHead(r)))), alTail(r))
}

// Walk the defs of an impl body (type variables of a parameterized impl header in scope).
func xat21WalkImplItems(its any, st any, ctx string, tvs any, table any, acc any, out any) any {
	if (!pairp(its)) {
		return alCons(reverse(out), acc)
	} else if (pairp(alHead(its)) &&
		alTruthy(xat21DefHeadP(alHead(alHead(its)))) &&
		(xat21Plen(alHead(its)) >= 3)) {
		r := xat21WalkDef(alHead(its), st, ctx, tvs, table, acc)
		return xat21WalkImplItems(alTail(its), st, ctx, tvs, table, alTail(r), alCons(alHead(r), out))
	} else if (pairp(alHead(its)) &&
		alTruthy(xat21NameP(alHead(alHead(its)))) &&
		pairp(alTail(alHead(its))) &&
		alTruthy(xat21PlistP(alHead(alTail(alHead(its)))))) {
		penv := xat21ParamEnv(alHead(alTail(alHead(its))), map[any]any{}, tvs)
		rp := xat21WalkParams(alHead(alTail(alHead(its))), penv, []any{st, ctx, tvs, table}, acc, nil)
		r := xat21WalkList(alTail(alTail(alHead(its))), penv, []any{st, ctx, tvs, table}, alTail(rp), nil)
		return xat21WalkImplItems(
			alTail(its),
			st,
			ctx,
			tvs,
			table,
			alTail(r),
			alCons(alCons(alHead(alHead(its)), alCons(alHead(rp), alHead(r))), out),
		)
	} else {
		return xat21WalkImplItems(alTail(its), st, ctx, tvs, table, acc, alCons(alHead(its), out))
	}
}

// Walk one impl form.
func xat21WalkImpl(f any, st any, table any, acc any) any {
	ir := xat21ParseImpl(f, alAt(st, 0))
	conc := ((!(ir == nil)) && (!(alTruthy(alAt(ir, 6)))))
	nhead := func() any { if alTruthy(conc) { return 2 }; return 3 }()
	tvs := func() any { if ((ir == nil) || alTruthy(conc)) { return map[any]any{} }; return xat21SetOf(xat21HdrTvs(nth(1, f), nil), map[any]any{}) }()
	ctx := func() any { if (ir == nil) { return "impl" }; return alCat("impl ", alAt(ir, 0), " for ", alAt(ir, 2)) }()
	r := xat21WalkImplItems(xat21Drop(f, nhead), st, ctx, tvs, table, acc, nil)
	return alCons(xat21App(xat21Take(f, nhead, nil), alHead(r)), alTail(r))
}

// First `n` elements of a list.
func xat21Take(xs any, n int64, acc any) any {
	if ((n <= 0) || (!pairp(xs))) {
		return reverse(acc)
	} else {
		return xat21Take(alTail(xs), alWrap((n - 1)), alCons(alHead(xs), acc))
	}
}

// List without its first `n` elements.
func xat21Drop(xs any, n int64) any {
	if ((n <= 0) || (!pairp(xs))) {
		return xs
	} else {
		return xat21Drop(alTail(xs), alWrap((n - 1)))
	}
}

// Walk the default methods of a trait (its type variable in scope).
func xat21WalkTrait(f any, st any, table any, acc any) any {
	hdr := nth(1, f)
	tvs := xat21SetOf([]any{xat21Lc(alHead(alTail(hdr)))}, map[any]any{})
	r := xat21WalkImplItems(
		alTail(alTail(f)),
		st,
		alCat("trait ", xat21Lc(alHead(hdr))),
		tvs,
		table,
		acc,
		nil,
	)
	return alCons(alCons(alHead(f), alCons(hdr, alHead(r))), alTail(r))
}

// Walk one top-level form: `(vec new-form acc skipped-p occurrences)`. Unreached effect-only defs are kept as
// written (Wave-T18 scrubs them later) but their pack sites still join the closed set; a law over a dyn
// parameter is kept so the Wave-T18 message reports it.
func xat21WalkTop(f any, st any, reach any, table any, acc any) any {
	if (!(pairp(f) && alTruthy(xat21PlistP(f)) && alTruthy(xat21NameP(alHead(f))))) {
		return []any{f, acc, nil, nil}
	} else if (alTruthy(xat21DefHeadP(alHead(f))) && (xat21Plen(f) >= 3)) {
		nm := func() any { if pairp(nth(1, f)) { return alHead(nth(1, f)) }; return nth(1, f) }()
		lc := xat21Lc(nm)
		tvs := func() any { if pairp(nth(1, f)) { return xat21SetOf(xat21HdrTvs(alTail(nth(1, f)), nil), map[any]any{}) }; return map[any]any{} }()
		r := xat21WalkDef(f, st, alCat("defun ", lc), tvs, table, acc)
		reached := ((reach == nil) || alHas(reach, lc))
		if alTruthy(reached) {
			return []any{alHead(r), alTail(r), nil, xat21Occ([]any{f}, alCat("defun ", lc), st, nil)}
		} else {
			return []any{f, []any{alAt(alTail(r), 0), alAt(acc, 1)}, true, nil}
		}
	} else if alTruthy(xat21Is(alHead(f), "impl")) {
		r := xat21WalkImpl(f, st, table, acc)
		ir := xat21ParseImpl(f, alAt(st, 0))
		ctx := func() any { if (ir == nil) { return "impl" }; return alCat("impl ", alAt(ir, 0), " for ", alAt(ir, 2)) }()
		return []any{alHead(r), alTail(r), nil, xat21Occ([]any{f}, ctx, st, nil)}
	} else if (alTruthy(xat21Is(alHead(f), "trait")) && pairp(nth(1, f)) && pairp(alTail(nth(1, f)))) {
		r := xat21WalkTrait(f, st, table, acc)
		return []any{
			alHead(r),
			alTail(r),
			nil,
			xat21Occ([]any{f}, alCat("trait ", xat21Lc(alHead(nth(1, f)))), st, nil),
		}
	} else if ((alTruthy(xat21Is(alHead(f), "law")) ||
			alTruthy(xat21Is(alHead(f), "bidi-law")) ||
			alTruthy(xat21Is(alHead(f), "verify-theorem"))) &&
		(xat21Plen(f) >= 3)) {
		if alTruthy(xat21ParamsDynP(nth(2, f))) {
			return []any{f, acc, true, nil}
		} else {
			r := xat21WalkDef(f, st, alCat("law ", xat21Lc(nth(1, f))), map[any]any{}, table, acc)
			return []any{alHead(r), alTail(r), nil, xat21Occ([]any{f}, alCat("law ", xat21Lc(nth(1, f))), st, nil)}
		}
	} else if (alTruthy(xat21Is(alHead(f), "struct")) ||
		alTruthy(xat21Is(alHead(f), "defstruct")) ||
		alTruthy(xat21Is(alHead(f), "data")) ||
		alTruthy(xat21Is(alHead(f), "type"))) {
		ctx := alCat("type ", xat21Lc(func() any { if pairp(nth(1, f)) { return alHead(nth(1, f)) }; return nth(1, f) }()))
		r := xat21WalkList(alTail(f), map[any]any{}, []any{st, ctx, map[any]any{}, table}, acc, nil)
		return []any{alCons(alHead(f), alHead(r)), alTail(r), nil, xat21Occ([]any{f}, ctx, st, nil)}
	} else {
		r := xat21Walk(f, map[any]any{}, []any{st, "top-level", map[any]any{}, table}, acc)
		return []any{alHead(r), alTail(r), nil, xat21Occ([]any{f}, "top-level", st, nil)}
	}
}

// Walk every form: `(vec new-forms acc skipped-flags occurrences)` in source order.
func xat21WalkAll(forms any, st any, reach any, table any, acc any, out any, skips any, occs any) any {
	if (forms == nil) {
		return []any{reverse(out), acc, reverse(skips), occs}
	} else {
		r := xat21WalkTop(alHead(forms), st, reach, table, acc)
		return xat21WalkAll(
			alTail(forms),
			st,
			reach,
			table,
			alAt(r, 1),
			alCons(alAt(r, 0), out),
			alCons(alAt(r, 2), skips),
			xat21App(reverse(alAt(r, 3)), occs),
		)
	}
}

// Replace every `(dyn spec)` outside quoted data by its generated ADT name (groups absent from the table stay).
func xat21RwDyn(e any, st any, table any) any {
	if (!pairp(e)) {
		return e
	} else if (!alTruthy(xat21PlistP(e))) {
		return e
	} else if alTruthy(xat21Is(alHead(e), "quote")) {
		return e
	} else if (alTruthy(xat21Is(alHead(e), "dyn")) && (xat21Plen(e) == 2)) {
		g := alMapGetOr(table, xat21Gkey(xat21Spec(nth(1, e)), st), nil)
		if (g == nil) {
			return e
		} else {
			return alAt(g, 0)
		}
	} else {
		return xat21RwDynList(e, st, table, nil)
	}
}

// `xat21-rw-dyn` over a list.
func xat21RwDynList(xs any, st any, table any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xat21RwDynList(alTail(xs), st, table, alCons(xat21RwDyn(alHead(xs), st, table), acc))
	}
}

// Groups of reached occurrences: group key -> `(vec trait first-ctx effect-lists assoc-map)`.
func xat21Groups(occs any, acc any) any {
	if (occs == nil) {
		return acc
	} else {
		o := alHead(occs)
		g := alMapGetOr(acc, alAt(o, 0), nil)
		return xat21Groups(
			alTail(occs),
			alPut(acc, alAt(o, 0), func() any { if (g == nil) { return []any{alAt(o, 1), alAt(o, 2), []any{alAt(o, 3)}, alAt(o, 4)} }; return []any{alAt(g, 0), alAt(g, 1), alCons(alAt(o, 3), alAt(g, 2)), alAt(g, 3)} }()),
		)
	}
}

// Concrete impls of a trait (`pimpl` false), in source order.
func xat21ImplsOf(tn string, irs any, acc any) any {
	if (irs == nil) {
		return reverse(acc)
	} else if (alEqual(alAt(alHead(irs), 0), tn) && (!(alTruthy(alAt(alHead(irs), 6))))) {
		return xat21ImplsOf(tn, alTail(irs), alCons(alHead(irs), acc))
	} else {
		return xat21ImplsOf(tn, alTail(irs), acc)
	}
}

// True when a trait has a parameterized impl.
func xat21HasPimplP(tn string, irs any) bool {
	if (irs == nil) {
		return nil
	} else if (alEqual(alAt(alHead(irs), 0), tn) && alTruthy(alAt(alHead(irs), 6))) {
		return true
	} else {
		return xat21HasPimplP(tn, alTail(irs))
	}
}

// One-way match of a parameterized impl type pattern against a concrete type: a substitution map or nil.
func xat21PatMatch(pat any, ty any, tvs any, sm any) any {
	if (sm == nil) {
		return nil
	} else if (alTruthy(xat21NameP(pat)) && alHas(tvs, xat21Lc(pat))) {
		b := alMapGetOr(sm, xat21Lc(pat), nil)
		if (b == nil) {
			return alPut(sm, xat21Lc(pat), ty)
		} else if alEqual(xat21Lc(b), xat21Lc(ty)) {
			return sm
		} else {
			return nil
		}
	} else if (pairp(pat) && pairp(ty)) {
		return xat21PatMatch(alTail(pat), alTail(ty), tvs, xat21PatMatch(alHead(pat), alHead(ty), tvs, sm))
	} else if ((pat == nil) && (ty == nil)) {
		return sm
	} else if (alTruthy(xat21NameP(pat)) && alTruthy(xat21NameP(ty)) && alEqual(xat21Lc(pat), xat21Lc(ty))) {
		return sm
	} else {
		return nil
	}
}

// Impl serving trait `tn` at concrete type `ty` (key `ck`): an exact concrete impl, else a matching
// parameterized impl (its instance), else nil.
func xat21FindImpl(tn string, ck string, ty any, st any, irs any) any {
	if (irs == nil) {
		return nil
	} else if (!(alEqual(alAt(alHead(irs), 0), tn))) {
		return xat21FindImpl(tn, ck, ty, st, alTail(irs))
	} else if ((!(alTruthy(alAt(alHead(irs), 6)))) && alEqual(xat21TyKey(alAt(alHead(irs), 1), st), ck)) {
		return alHead(irs)
	} else if (alTruthy(alAt(alHead(irs), 6)) &&
		(!(xat21PatMatch(
			alAt(alHead(irs), 1),
			ty,
			xat21SetOf(xat21HdrTvs(nth(1, alAt(alHead(irs), 7)), nil), map[any]any{}),
			alPut(map[any]any{}, "", true),
		) == nil))) {
		return alHead(irs)
	} else {
		return xat21FindImpl(tn, ck, ty, st, alTail(irs))
	}
}

// Associated-type filter (O-M2): drop an impl only when one of its bindings provably differs from the group's.
func xat21AssocOkP(ks any, am any, ir any, st any) bool {
	if (ks == nil) {
		return true
	} else if alTruthy(alAt(ir, 6)) {
		return true
	} else if (!(alHas(alAt(ir, 4), alHead(ks)))) {
		return xat21AssocOkP(alTail(ks), am, ir, st)
	} else if ((!(alEqual(xat21TyKey(alGet(alAt(ir, 4), alHead(ks)), st), xat21TyKey(alGet(am, alHead(ks)), st)))) &&
		alTruthy(xat21GroundP(xat21NormTy(alGet(alAt(ir, 4), alHead(ks)), st, 16), st)) &&
		alTruthy(xat21GroundP(xat21NormTy(alGet(am, alHead(ks)), st, 16), st))) {
		return nil
	} else {
		return xat21AssocOkP(alTail(ks), am, ir, st)
	}
}

// True when a normalized type mentions only builtin scalar names, container heads and declared struct / data names,
// so two such types with different keys are provably different (no alias, type variable or unknown name left).
func xat21GroundP(ty any, st any) bool {
	if (ty == nil) {
		return true
	} else if alTruthy(integerp(ty)) {
		return true
	} else if alTruthy(xat21NameP(ty)) {
		s := xat21Lc(ty)
		return (alEqual(s, "i64") ||
			alEqual(s, "int") ||
			alEqual(s, "str") ||
			alEqual(s, "bool") ||
			alEqual(s, "sym") ||
			alEqual(s, "f64") ||
			alEqual(s, "num") ||
			alEqual(s, "any") ||
			alTruthy(xat21TypeHeadP(ty)) ||
			alHas(alAt(st, 2), s) ||
			alHas(alAt(st, 3), s) ||
			alHas(alAt(st, 9), s))
	} else if pairp(ty) {
		return (alTruthy(xat21GroundP(alHead(ty), st)) && alTruthy(xat21GroundP(alTail(ty), st)))
	} else {
		return nil
	}
}

// True when effect parameter `e` of a trait is covariant: it occurs in no method parameter or return type.
func xat21CovariantP(e string, tr any) bool {
	return xat21CovLoop(e, alAt(tr, 4))
}

// Covariance scan over method records.
func xat21CovLoop(e string, ms any) bool {
	if (ms == nil) {
		return true
	} else if alTruthy(func() any {
		ss := xat21Syms([]any{alAt(alHead(ms), 1), alAt(alHead(ms), 2)})
		return alHas(ss, e)
	}()) {
		return nil
	} else {
		return xat21CovLoop(e, alTail(ms))
	}
}

// Effect-variance filter (Wave-T18 rule B10), applied only where it is provable: an impl with a concrete non-pure
// effect argument at a covariant parameter can never be packed into a `dyn` type whose argument there is `!pure`.
// Every other combination (effect variables, the `!fs` lattice, nested lists) keeps the impl (a larger closed set).
func xat21VarianceOkP(ps any, ia any, oa any, tr any, ir any) bool {
	if (ps == nil) {
		return true
	} else if (alTruthy(xat21CovariantP(alHead(ps), tr)) &&
		(!(alTruthy(alAt(ir, 6)))) &&
		alTruthy(xat21ProvablyPureP(func() any { if pairp(oa) { return alHead(oa) }; return nil }())) &&
		alTruthy(xat21ConcreteEffectP(func() any { if pairp(ia) { return alHead(ia) }; return nil }()))) {
		return nil
	} else {
		return xat21VarianceOkP(
			alTail(ps),
			func() any { if pairp(ia) { return alTail(ia) }; return nil }(),
			func() any { if pairp(oa) { return alTail(oa) }; return nil }(),
			tr,
			ir,
		)
	}
}

// True when some occurrence of the group admits the impl by variance.
func xat21AnyOccOkP(effls any, tr any, ir any) bool {
	if (effls == nil) {
		return nil
	} else if alTruthy(xat21VarianceOkP(alAt(tr, 2), alAt(ir, 3), alHead(effls), tr, ir)) {
		return true
	} else {
		return xat21AnyOccOkP(alTail(effls), tr, ir)
	}
}

// Add a variant `(vec type-key type impl)` unless already present.
func xat21AddVariant(vs any, ck any, ty any, ir any) any {
	if alTruthy(xat21HasVariantP(vs, ck)) {
		return vs
	} else {
		return alCons([]any{ck, ty, ir}, vs)
	}
}

// True when a variant list holds a type key.
func xat21HasVariantP(vs any, ck string) bool {
	if (vs == nil) {
		return nil
	} else if alEqual(alAt(alHead(vs), 0), ck) {
		return true
	} else {
		return xat21HasVariantP(alTail(vs), ck)
	}
}

// Variants of a group from the concrete and type-parameter sites of its trait:
// `(cons t (cons variants tparam-p))` or `(cons nil err)` (site diagnostics D1/D2/D5 first).
func xat21VariantsOf(sites any, tn any, g any, st any, vs any, tp any) any {
	if (sites == nil) {
		return alCons(true, alCons(reverse(vs), tp))
	} else {
		s := alHead(sites)
		tr := alGet(alAt(st, 0), tn)
		if (!(alEqual(alAt(s, 1), tn))) {
			return xat21VariantsOf(alTail(sites), tn, g, st, vs, tp)
		} else if (!(alAt(s, 5) == nil)) {
			return alCons(nil, alAt(s, 5))
		} else if alEq(alAt(s, 2), alSym("tparam")) {
			if alTruthy(xat21HasPimplP(tn, alAt(st, 1))) {
				return alCons(nil, xat21MsgD2(alAt(s, 7), alAt(s, 4), alAt(s, 3)))
			} else {
				return xat21VariantsOf(
					alTail(sites),
					tn,
					g,
					st,
					xat21AddImpls(xat21ImplsOf(tn, alAt(st, 1), nil), g, tr, st, vs),
					true,
				)
			}
		} else {
			ir := xat21FindImpl(tn, alAt(s, 3), alAt(s, 6), st, alAt(st, 1))
			if (ir == nil) {
				return alCons(nil, xat21MsgD2(alAt(s, 7), alAt(s, 4), alAt(s, 3)))
			} else if (alTruthy(xat21AssocOkP(mapKeys(alAt(g, 3)), alAt(g, 3), ir, st)) &&
				alTruthy(xat21AnyOccOkP(alAt(g, 2), tr, ir))) {
				return xat21VariantsOf(alTail(sites), tn, g, st, xat21AddVariant(vs, alAt(s, 3), alAt(s, 6), ir), tp)
			} else {
				return xat21VariantsOf(alTail(sites), tn, g, st, vs, tp)
			}
		}
	}
}

// Add every concrete impl of the trait that passes the filters (a pack at a type parameter, O-H2).
func xat21AddImpls(irs any, g any, tr any, st any, vs any) any {
	if (irs == nil) {
		return vs
	} else if (alTruthy(xat21AssocOkP(mapKeys(alAt(g, 3)), alAt(g, 3), alHead(irs), st)) &&
		alTruthy(xat21AnyOccOkP(alAt(g, 2), tr, alHead(irs)))) {
		return xat21AddImpls(
			alTail(irs),
			g,
			tr,
			st,
			xat21AddVariant(vs, xat21TyKey(alAt(alHead(irs), 1), st), alAt(alHead(irs), 1), alHead(irs)),
		)
	} else {
		return xat21AddImpls(alTail(irs), g, tr, st, vs)
	}
}

// Name of the first impure method of an impl (for D4), falling back to the trait's first method.
func xat21ImpureMethod(ir any, tr any) string {
	d := xat21FirstEffDef(alAt(ir, 5))
	if (!(d == nil)) {
		return xat21Lc(d)
	} else if pairp(alAt(tr, 4)) {
		return xat21Lc(alAt(alHead(alAt(tr, 4)), 0))
	} else {
		return "?"
	}
}

// Name of the first impl def declaring a non-pure effect clause, or nil.
func xat21FirstEffDef(ds any) any {
	if (ds == nil) {
		return nil
	} else if (!(alTruthy(xat21PureClauseP(alAt(xat21SplitDef(alHead(ds)), 3))))) {
		return alAt(xat21SplitDef(alHead(ds)), 0)
	} else {
		return xat21FirstEffDef(alTail(ds))
	}
}

// D4 / D5 over the variants of one group: nil when every variant is pure and dyn/fn/any-free.
func xat21VariantErr(tn string, vs any, st any) any {
	if (vs == nil) {
		return nil
	} else if alTruthy(alAt(alAt(alHead(vs), 2), 8)) {
		return xat21MsgD4(
			tn,
			alAt(alHead(vs), 0),
			xat21ImpureMethod(alAt(alHead(vs), 2), alGet(alAt(st, 0), tn)),
		)
	} else if (!(xat21TyBad(alAt(alHead(vs), 1), st, map[any]any{}, 24) == nil)) {
		return xat21MsgD5(tn, alAt(alHead(vs), 0), xat21TyBad(alAt(alHead(vs), 1), st, map[any]any{}, 24))
	} else {
		return xat21VariantErr(tn, alTail(vs), st)
	}
}

// Check one group: `(cons t (cons variants tparam-p))` or `(cons nil diagnostic)`, in rule order
// site diagnostics, D6/D7, D3, D9 (instance cap), D4, D5.
func xat21CheckGroup(g any, sites any, st any, mi any, whole any) any {
	tn := alAt(g, 0)
	if (!(alHas(alAt(st, 0), tn))) {
		return alCons(nil, xat21MsgD3(tn, alAt(g, 1)))
	} else {
		return xat21LetOk(
			(vr(xat21VariantsOf(reverse(sites), tn, g, st, nil, nil)))(),
			func() any {
				vs := alHead(vr)
				ce := xat21ClosedErr(tn, mi, whole)
				if (!(ce == nil)) {
					return alCons(nil, ce)
				} else if (vs == nil) {
					return alCons(nil, xat21MsgD3(tn, alAt(g, 1)))
				} else if (xat21Plen(vs) > xat21InstCap()) {
					return alCons(nil, xat21MsgD9(tn, alAt(g, 1), xat21Plen(vs)))
				} else if (!(xat21VariantErr(tn, vs, st) == nil)) {
					return alCons(nil, xat21VariantErr(tn, vs, st))
				} else {
					return alCons(true, vr)
				}
			}(),
		)
	}
}

// Data type name of a group: `__xa_dyn_<trait>` plus `_<assoc-key>` when associated types are bound, each part
// module-qualified and z-encoded (z-encoding never emits `_`, so the separator keeps the name injective).
func xat21Dname(gk string) string {
	return alCat("__xa_dyn_", xat21Gpart(gk))
}

// Encoded group part `<trait>` or `<trait>_<assoc-key>`.
func xat21Gpart(gk string) string {
	i := stringFind(gk, "|", 0)
	tn := func() any { if (i < 0) { return gk }; return alSub(gk, 0, i) }()
	ak := func() any { if (i < 0) { return "" }; return alSub(gk, alWrap((i + 1)), alLen(gk)) }()
	if (alLen(ak) == 0) {
		return xat21Zenc(tn)
	} else {
		return alCat(xat21Zenc(tn), "_", xat21Zenc(ak))
	}
}

// Variant constructor of one packed type in a group.
func xat21Cname(gk string, ck string) AlSym {
	return alSym(alCat("__xa_dync_", xat21Gpart(gk), "__", xat21Zenc(ck)))
}

// Receiver wrapper name for one (group, packed type, trait, method).
func xat21Wname(gk string, ck string, tn string, m string) AlSym {
	return alSym(alCat("__xa_dynw_", xat21Gpart(gk), "__", xat21Zenc(ck), "__", xat21Zenc(tn), "__", xat21Zenc(m)))
}

// Constructor table `type-key -> ctor` of a variant list.
func xat21CtorMap(gk string, vs any, acc any) any {
	if (vs == nil) {
		return acc
	} else {
		return xat21CtorMap(
			gk,
			alTail(vs),
			alPut(acc, alAt(alHead(vs), 0), xat21Cname(gk, alAt(alHead(vs), 0))),
		)
	}
}

// `(data D (ctor (__xa_self C)) ...)`.
func xat21GenData(gk string, vs any) any {
	return alCons(alSym("data"), alCons(alSym(xat21Dname(gk)), xat21GenVars(gk, vs, nil)))
}

// Variant specs of the generated data type.
func xat21GenVars(gk string, vs any, acc any) any {
	if (vs == nil) {
		return reverse(acc)
	} else {
		return xat21GenVars(
			gk,
			alTail(vs),
			alCons([]any{xat21Cname(gk, alAt(alHead(vs), 0)), []any{alSym("__xa_self"), alAt(alHead(vs), 1)}}, acc),
		)
	}
}

// Substitute associated types in a method type: a bare `A` or `(A tv)` becomes its binding.
func xat21AssocSubst(ty any, am any) any {
	if (alTruthy(xat21NameP(ty)) && alHas(am, xat21Lc(ty))) {
		return alGet(am, xat21Lc(ty))
	} else if (pairp(ty) &&
		(xat21Plen(ty) == 2) &&
		alTruthy(xat21NameP(alHead(ty))) &&
		alHas(am, xat21Lc(alHead(ty))) &&
		alTruthy(xat21NameP(alHead(alTail(ty))))) {
		return alGet(am, xat21Lc(alHead(ty)))
	} else if pairp(ty) {
		return alCons(xat21AssocSubst(alHead(ty), am), xat21AssocSubst(alTail(ty), am))
	} else {
		return ty
	}
}

// Parameter list with the receiver retyped to `rty` and the rest assoc-substituted.
func xat21SubParams(ps any, rty any, am any, first any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		pr := xat21Param(p)
		return xat21SubParams(
			alTail(ps),
			rty,
			am,
			nil,
			alCons(func() any {
				if alTruthy(first) {
					return []any{alHead(pr), rty}
				} else if pairp(p) {
					return alCons(alHead(p), xat21AssocSubst(alTail(p), am))
				} else {
					return p
				}
			}(), acc),
		)
	}
}

// Argument names of a parameter list.
func xat21ArgNames(ps any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		return xat21ArgNames(alTail(ps), alCons(alHead(xat21Param(alHead(ps))), acc))
	}
}

// Merge two assoc maps, the first winning.
func xat21AmMerge(a any, b any) any {
	return xat21AmMergeLoop(mapKeys(a), a, b)
}

func xat21AmMergeLoop(ks any, a any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xat21AmMergeLoop(alTail(ks), a, alPut(acc, alHead(ks), alGet(a, alHead(ks))))
	}
}

// Assoc bindings a packed type supplies for trait `u`, merged over the group's.
func xat21VarAm(v any, u string, gam any, st any) any {
	ir := xat21FindImpl(u, alAt(v, 0), alAt(v, 1), st, alAt(st, 1))
	return xat21AmMerge(func() any { if (ir == nil) { return map[any]any{} }; return alAt(ir, 4) }(), gam)
}

// `(def name params [-> R] [contracts] body)`.
func xat21MkDef(nm any, ps any, ret any, cs any, body any) any {
	return alCons(alSym("def"), alCons(nm, alCons(ps, xat21App(
		func() any { if (ret == nil) { return nil }; return []any{alSym("->"), ret} }(),
		xat21App(cs, []any{body}),
	))))
}

// Receiver wrappers of one method across a group's variants.
func xat21GenWrappers(gk string, vs any, u string, mr any, gam any, st any, acc any) any {
	if (vs == nil) {
		return acc
	} else {
		v := alHead(vs)
		am := xat21VarAm(v, u, gam, st)
		ps := xat21SubParams(alAt(mr, 1), alAt(v, 1), am, true, nil)
		w := xat21MkDef(
			xat21Wname(gk, alAt(v, 0), u, xat21Lc(alAt(mr, 0))),
			ps,
			xat21AssocSubst(alAt(mr, 2), am),
			xat21ReqEns(alAt(mr, 4), nil),
			alCons(alAt(mr, 0), xat21ArgNames(ps, nil)),
		)
		return xat21GenWrappers(gk, alTail(vs), u, mr, gam, st, alCons(w, acc))
	}
}

// Match clauses of a dispatcher: one arm per variant calling its wrapper on the receiver.
func xat21GenArms(gk string, vs any, u string, mr any, rest any, acc any) any {
	if (vs == nil) {
		return reverse(acc)
	} else {
		v := alHead(vs)
		return xat21GenArms(
			gk,
			alTail(vs),
			u,
			mr,
			rest,
			alCons([]any{
				[]any{xat21Cname(gk, alAt(v, 0)), alSym("__xa_r")},
				alCons(xat21Wname(gk, alAt(v, 0), u, xat21Lc(alAt(mr, 0))), alCons(alSym("__xa_r"), rest)),
			}, acc),
		)
	}
}

// Dispatcher def of one method: a total `match` over the closed set.
func xat21GenDispatch(gk string, vs any, u string, mr any, gam any, dsym any) any {
	ps := xat21SubParams(alAt(mr, 1), dsym, gam, true, nil)
	names := xat21ArgNames(ps, nil)
	return xat21MkDef(
		alAt(mr, 0),
		ps,
		xat21AssocSubst(alAt(mr, 2), gam),
		nil,
		alCons(alSym("match"), alCons(alHead(names), xat21GenArms(gk, vs, u, mr, alTail(names), nil))),
	)
}

// `(:type A T)` items an impl of trait `u` for the data type carries.
func xat21GenAssocItems(as any, gam any, vs any, u any, st any, acc any) any {
	if (as == nil) {
		return reverse(acc)
	} else {
		b := func() any {
			if alHas(gam, alHead(as)) {
				return alGet(gam, alHead(as))
			} else if (vs == nil) {
				return nil
			} else {
				return alMapGetOr(xat21VarAm(alHead(vs), u, map[any]any{}, st), alHead(as), nil)
			}
		}()
		return xat21GenAssocItems(
			alTail(as),
			gam,
			vs,
			u,
			st,
			func() any { if (b == nil) { return acc }; return alCons([]any{alSym(":type"), alSym(alHead(as)), b}, acc) }(),
		)
	}
}

// Dispatchers and wrappers for every method of one trait of the closure: `(cons impl-form wrappers)`.
func xat21GenTraitImpl(gk string, vs any, u string, gam any, dsym any, pk any, st any) any {
	tr := alGet(alAt(st, 0), u)
	ms := alAt(tr, 4)
	ws := xat21GenAllWrappers(gk, vs, u, ms, gam, st, nil)
	ds := xat21GenAllDispatch(gk, vs, u, ms, gam, dsym, nil)
	pkd := func() any { if (pk == nil) { return nil }; return []any{xat21MkDef(pk, []any{[]any{alSym("__xa_v"), dsym}}, dsym, nil, alSym("__xa_v"))} }()
	its := xat21App(xat21GenAssocItems(alAt(tr, 5), gam, vs, u, st, nil), xat21App(ds, pkd))
	return alCons(alCons(alSym("impl"), alCons([]any{alAt(tr, 0), dsym}, its)), ws)
}

// Wrappers of every method.
func xat21GenAllWrappers(gk string, vs any, u string, ms any, gam any, st any, acc any) any {
	if (ms == nil) {
		return acc
	} else {
		return xat21GenAllWrappers(
			gk,
			vs,
			u,
			alTail(ms),
			gam,
			st,
			xat21GenWrappers(gk, vs, u, alHead(ms), gam, st, acc),
		)
	}
}

// Dispatchers of every method.
func xat21GenAllDispatch(gk string, vs any, u string, ms any, gam any, dsym any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		return xat21GenAllDispatch(
			gk,
			vs,
			u,
			alTail(ms),
			gam,
			dsym,
			alCons(xat21GenDispatch(gk, vs, u, alHead(ms), gam, dsym), acc),
		)
	}
}

// Generated forms of one group: `(vec data-form impls wrappers)`; the packer goes on the group trait's impl.
func xat21GenGroup(gk string, g any, vs any, pk any, st any) any {
	dsym := alSym(xat21Dname(gk))
	return xat21GenClosure(
		gk,
		vs,
		xat21Closure([]any{alAt(g, 0)}, st, nil),
		alAt(g, 3),
		dsym,
		pk,
		alAt(g, 0),
		st,
		[]any{xat21GenData(gk, vs), nil, nil},
	)
}

// Walk the supertrait closure generating one impl per trait.
func xat21GenClosure(gk string, vs any, tls any, gam any, dsym any, pk any, tn string, st any, acc any) any {
	if (tls == nil) {
		return acc
	} else {
		r := xat21GenTraitImpl(
			gk,
			vs,
			alHead(tls),
			gam,
			dsym,
			func() any { if alEqual(alHead(tls), tn) { return pk }; return nil }(),
			st,
		)
		return xat21GenClosure(
			gk,
			vs,
			alTail(tls),
			gam,
			dsym,
			pk,
			tn,
			st,
			[]any{alAt(acc, 0), alCons(alHead(r), alAt(acc, 1)), xat21App(alTail(r), alAt(acc, 2))},
		)
	}
}

// True when a trait has a type-parameter pack site.
func xat21TparamSiteP(tn string, sites any) any {
	if (sites == nil) {
		return nil
	} else if (alEqual(alAt(alHead(sites), 1), tn) && alEq(alAt(alHead(sites), 2), alSym("tparam"))) {
		return alHead(sites)
	} else {
		return xat21TparamSiteP(tn, alTail(sites))
	}
}

// Concrete impl of the trait missing from the variants (a type-parameter pack must cover every impl), or nil.
func xat21UncoveredImpl(irs any, vs any, st any) any {
	if (irs == nil) {
		return nil
	} else if alTruthy(xat21HasVariantP(vs, xat21TyKey(alAt(alHead(irs), 1), st))) {
		return xat21UncoveredImpl(alTail(irs), vs, st)
	} else {
		return alHead(irs)
	}
}

// Build the rewrite table over all groups: `(cons t (vec table gens pk-map))` or the first diagnostic.
// table: group key -> `(vec data-sym ctor-map packer size closure)`; pk-map: trait -> `(vec packer data-sym ctor-map)`.
func xat21BuildTable(gks any, groups any, sites any, st any, mi any, whole any, used any, table any, gens any, pkm any) any {
	if (gks == nil) {
		return alCons(true, []any{table, reverse(gens), pkm})
	} else {
		gk := alHead(gks)
		g := alGet(groups, gk)
		tn := alAt(g, 0)
		return xat21LetOk(
			(vr(xat21CheckGroup(g, sites, st, mi, whole)))(),
			func() any {
				vs := alHead(vr)
				tps := xat21TparamSiteP(tn, sites)
				unc := func() any { if (tps == nil) { return nil }; return xat21UncoveredImpl(xat21ImplsOf(tn, alAt(st, 1), nil), vs, st) }()
				pk := func() any { if (tps == nil) { return nil }; return alSym(xat21Fresh(alCat("xadynpack-", xat21Zenc(tn), "-"), used, 0)) }()
				cm := xat21CtorMap(gk, vs, map[any]any{})
				dsym := alSym(xat21Dname(gk))
				if (!(unc == nil)) {
					return alCons(nil, xat21MsgD2(alAt(tps, 7), alAt(tps, 4), alAt(tps, 3)))
				} else if ((!(tps == nil)) && alHas(pkm, tn)) {
					return alCons(nil, xat21MsgD2(alAt(tps, 7), alAt(tps, 4), alAt(tps, 3)))
				} else {
					return xat21BuildTable(
						alTail(gks),
						groups,
						sites,
						st,
						mi,
						whole,
						func() any { if (pk == nil) { return used }; return alPut(used, alStr(pk), true) }(),
						alPut(table, gk, []any{dsym, cm, pk, xat21Plen(vs), xat21Closure([]any{tn}, st, nil)}),
						alCons(xat21GenGroup(gk, g, vs, pk, st), gens),
						func() any { if (pk == nil) { return pkm }; return alPut(pkm, tn, []any{pk, dsym, cm}) }(),
					)
				}
			}(),
		)
	}
}

// Add the packer signature to a trait form and packer defs to its concrete impls.
func xat21WirePk(f any, st any, pkm any) any {
	if (alTruthy(xat21FormP(f, "trait")) && pairp(nth(1, f)) && alHas(pkm, xat21Lc(alHead(nth(1, f))))) {
		p := alGet(pkm, xat21Lc(alHead(nth(1, f))))
		return xat21App(
			f,
			[]any{
				[]any{
					alAt(p, 0),
					[]any{[]any{alSym("__xa_v"), alHead(alTail(nth(1, f)))}},
					alSym("->"),
					alAt(p, 1),
				},
			},
		)
	} else if alTruthy(xat21FormP(f, "impl")) {
		ir := xat21ParseImpl(f, alAt(st, 0))
		if ((ir == nil) || alTruthy(alAt(ir, 6)) || (!(alHas(pkm, alAt(ir, 0))))) {
			return f
		} else {
			p := alGet(pkm, alAt(ir, 0))
			c := alMapGetOr(alAt(p, 2), xat21TyKey(alAt(ir, 1), st), nil)
			return xat21App(
				f,
				[]any{
					xat21MkDef(
						alAt(p, 0),
						[]any{[]any{alSym("__xa_v"), alAt(ir, 1)}},
						alAt(p, 1),
						nil,
						[]any{c, alSym("__xa_v")},
					),
				},
			)
		}
	} else {
		return f
	}
}

// Rewrite pass output: dyn types replaced and packers wired, skipped forms untouched.
func xat21FinishForms(fs any, skips any, st any, table any, pkm any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else {
		return xat21FinishForms(
			alTail(fs),
			alTail(skips),
			st,
			table,
			pkm,
			alCons(func() any { if alTruthy(alHead(skips)) { return alHead(fs) }; return xat21WirePk(xat21RwDyn(alHead(fs), st, table), st, pkm) }(), acc),
		)
	}
}

// Call-graph node index of a program: `(cons nodes targets)`. nodes: label -> `(vec body user-p decreases-p)`;
// targets: symbol -> labels it may call (a trait method name reaches every impl and default of that method).
func xat21CgIndex(forms any, st any, nodes any, tg any) any {
	if (forms == nil) {
		return alCons(nodes, tg)
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			alTruthy(xat21DefHeadP(alHead(f))) &&
			(xat21Plen(f) >= 3) &&
			alTruthy(xat21NameP(func() any { if pairp(nth(1, f)) { return alHead(nth(1, f)) }; return nth(1, f) }()))) {
			sd := xat21SplitDef(f)
			lc := xat21Lc(alAt(sd, 0))
			lb := alCat("def:", lc)
			return xat21CgIndex(
				alTail(forms),
				st,
				alPut(nodes, lb, []any{
					alAt(sd, 4),
					(!(alTruthy(stringEqAt(lc, 0, "__xa_dyn")))),
					xat21HasDecreasesP(xat21Contracts(alAt(sd, 4), nil)),
				}),
				alPut(tg, lc, []any{lb}),
			)
		} else if alTruthy(xat21FormP(f, "impl")) {
			ir := xat21ParseImpl(f, alAt(st, 0))
			if (ir == nil) {
				return xat21CgIndex(alTail(forms), st, nodes, tg)
			} else {
				r := xat21CgMethods(
					alAt(ir, 5),
					alCat("m:", alAt(ir, 0), "|", alAt(ir, 2), "|"),
					(!(alTruthy(stringEqAt(alAt(ir, 2), 0, "__xa_dyn")))),
					alGet(alAt(st, 0), alAt(ir, 0)),
					nodes,
					tg,
				)
				return xat21CgIndex(alTail(forms), st, alHead(r), alTail(r))
			}
		} else if (alTruthy(xat21FormP(f, "trait")) && pairp(nth(1, f))) {
			r := xat21CgMethods(
				xat21TraitDefaults(alTail(alTail(f)), nil),
				alCat("dm:", xat21Lc(alHead(nth(1, f))), "|"),
				true,
				alMapGetOr(alAt(st, 0), xat21Lc(alHead(nth(1, f))), nil),
				nodes,
				tg,
			)
			return xat21CgIndex(alTail(forms), st, alHead(r), alTail(r))
		} else {
			return xat21CgIndex(alTail(forms), st, nodes, tg)
		}
	}
}

// Default method defs of trait items.
func xat21TraitDefaults(its any, acc any) any {
	if (!pairp(its)) {
		return reverse(acc)
	} else if (pairp(alHead(its)) && alTruthy(xat21DefHeadP(alHead(alHead(its))))) {
		return xat21TraitDefaults(alTail(its), alCons(alHead(its), acc))
	} else {
		return xat21TraitDefaults(alTail(its), acc)
	}
}

// Register method nodes; a method counts as measured when its def or the trait signature has `decreases`.
func xat21CgMethods(ds any, pfx string, user any, tr any, nodes any, tg any) any {
	if (ds == nil) {
		return alCons(nodes, tg)
	} else {
		sd := xat21SplitDef(alHead(ds))
		mlc := xat21Lc(alAt(sd, 0))
		lb := alCat(pfx, mlc)
		dec := alOr(
			xat21HasDecreasesP(xat21Contracts(alAt(sd, 4), nil)),
			func() any {
				return xat21SigDecP(tr, mlc)
			},
		)
		return xat21CgMethods(
			alTail(ds),
			pfx,
			user,
			tr,
			alPut(nodes, lb, []any{alAt(sd, 4), user, dec}),
			alPut(tg, mlc, alCons(lb, alMapGetOr(tg, mlc, nil))),
		)
	}
}

// True when the trait signature of a method carries `decreases`.
func xat21SigDecP(tr any, mlc string) bool {
	if (tr == nil) {
		return nil
	} else {
		return xat21SigDecLoop(alAt(tr, 4), mlc)
	}
}

func xat21SigDecLoop(ms any, mlc string) bool {
	if (ms == nil) {
		return nil
	} else if alEqual(xat21Lc(alAt(alHead(ms), 0)), mlc) {
		return xat21HasDecreasesP(alAt(alHead(ms), 4))
	} else {
		return xat21SigDecLoop(alTail(ms), mlc)
	}
}

// Successor labels of a node.
func xat21Succ(lb string, idx any) any {
	n := alMapGetOr(alHead(idx), lb, nil)
	if (n == nil) {
		return nil
	} else {
		return xat21SuccLoop(mapKeys(xat21Syms(alAt(n, 0))), alTail(idx), nil)
	}
}

func xat21SuccLoop(ks any, tg any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xat21SuccLoop(alTail(ks), tg, xat21App(alMapGetOr(tg, alHead(ks), nil), acc))
	}
}

// Reachable labels from a stack (excluding nothing; `seen` is the visited set).
func xat21Bfs(stk any, idx any, seen any) any {
	if (stk == nil) {
		return seen
	} else if alHas(seen, alHead(stk)) {
		return xat21Bfs(alTail(stk), idx, seen)
	} else {
		return xat21Bfs(
			xat21App(xat21Succ(alHead(stk), idx), alTail(stk)),
			idx,
			alPut(seen, alHead(stk), true),
		)
	}
}

// D8: for every dispatcher on a cycle, every user member of its cycle needs a `decreases` clause.
func xat21ChkD8(lbs any, idx any) any {
	if (lbs == nil) {
		return alCons(true, nil)
	} else if (!(alTruthy(stringEqAt(alHead(lbs), 0, "m:")) && (stringFind(alHead(lbs), "|__xa_dyn", 0) >= 0))) {
		return xat21ChkD8(alTail(lbs), idx)
	} else {
		fwd := xat21Bfs(xat21Succ(alHead(lbs), idx), idx, map[any]any{})
		if (!(alHas(fwd, alHead(lbs)))) {
			return xat21ChkD8(alTail(lbs), idx)
		} else {
			bad := xat21D8Member(mapKeys(fwd), alHead(lbs), idx)
			if (bad == nil) {
				return xat21ChkD8(alTail(lbs), idx)
			} else {
				return alCons(nil, xat21MsgD8(bad, xat21LabelTrait(alHead(lbs))))
			}
		}
	}
}

// First unmeasured user member of the cycle through `disp`, by display name, or nil.
func xat21D8Member(ls any, disp string, idx any) any {
	if (ls == nil) {
		return nil
	} else if alTruthy(func() any {
		n := alMapGetOr(alHead(idx), alHead(ls), nil)
		return alAnd(
			(!(n == nil)),
			func() any {
				return alAnd(
					alAt(n, 1),
					func() any {
						return ((!(alTruthy(alAt(n, 2)))) &&
							alHas(xat21Bfs(xat21Succ(alHead(ls), idx), idx, map[any]any{}), disp))
					},
				)
			},
		)
	}()) {
		return xat21LabelName(alHead(ls))
	} else {
		return xat21D8Member(alTail(ls), disp, idx)
	}
}

// Display name of a node label (`def:f` -> `f`, `m:t|c|m` -> `m`).
func xat21LabelName(lb string) string {
	i := xat21LastBar(lb, 0, -1)
	if (i >= 0) {
		return alSub(lb, alWrap((i + 1)), alLen(lb))
	} else {
		return alSub(lb, alWrap((stringFind(lb, ":", 0) + 1)), alLen(lb))
	}
}

// Index of the last `|`.
func xat21LastBar(s string, i int64, last int64) int64 {
	if (i >= alLen(s)) {
		return last
	} else if (alAt(s, i) == 124) {
		return xat21LastBar(s, alWrap((i + 1)), i)
	} else {
		return xat21LastBar(s, alWrap((i + 1)), last)
	}
}

// Trait of a method label `m:t|c|m`.
func xat21LabelTrait(lb string) string {
	return alSub(lb, 2, stringFind(lb, "|", 0))
}

// Closed-set size a dispatch factor may split on: its own group, or the largest group whose closure holds the
// method's trait when the receiver type is unknown; 0 for a statically known non-dyn receiver.
func xat21FactorSize(f any, table any, st any) any {
	raw := func() any { if ((alAt(f, 2) == nil) || vecp(alAt(f, 2))) { return alAt(f, 2) }; return xat21NormTy(alAt(f, 2), st, 16) }()
	ty := func() any {
		uq := xat21Unq(raw)
		if (uq == nil) {
			return raw
		} else {
			return uq
		}
	}()
	if (pairp(ty) && alTruthy(xat21Is(alHead(ty), "dyn"))) {
		g := alMapGetOr(table, xat21Gkey(xat21Spec(alHead(alTail(ty))), st), nil)
		if (g == nil) {
			return 0
		} else {
			return alAt(g, 3)
		}
	} else if (ty == nil) {
		return xat21MaxSize(mapKeys(table), table, alAt(f, 1), 0)
	} else {
		return 0
	}
}

// Largest group size whose supertrait closure contains a trait.
func xat21MaxSize(ks any, table any, tn string, m int64) int64 {
	if (ks == nil) {
		return m
	} else {
		g := alGet(table, alHead(ks))
		return xat21MaxSize(
			alTail(ks),
			table,
			tn,
			func() any { if (alTruthy(xat21SmemP(tn, alAt(g, 4))) && (alAt(g, 3) > m)) { return alAt(g, 3) }; return m }(),
		)
	}
}

// D9: the product of dispatch splits within one context stays within the case-split budget.
func xat21ChkD9(fs any, table any, st any, prods any) any {
	if (fs == nil) {
		return alCons(true, nil)
	} else {
		f := alHead(fs)
		n := xat21FactorSize(f, table, st)
		if (n <= 1) {
			return xat21ChkD9(alTail(fs), table, st, prods)
		} else {
			p := alWrap((alMapGetOr(prods, alAt(f, 0), 1) * n))
			if (p > xat21SplitCap()) {
				return alCons(nil, xat21MsgD9(alAt(f, 1), alAt(f, 0), p))
			} else {
				return xat21ChkD9(alTail(fs), table, st, alPut(prods, alAt(f, 0), p))
			}
		}
	}
}

// True when any `dyn` or `pack-dyn` form occurs outside quoted data.
func xat21HasDynP(stk any) bool {
	if (stk == nil) {
		return nil
	} else if (!pairp(alHead(stk))) {
		return xat21HasDynP(alTail(stk))
	} else if alTruthy(xat21Is(alHead(alHead(stk)), "quote")) {
		return xat21HasDynP(alTail(stk))
	} else if (alTruthy(xat21Is(alHead(alHead(stk)), "dyn")) ||
		alTruthy(xat21Is(alHead(alHead(stk)), "pack-dyn"))) {
		return true
	} else {
		return xat21HasDynP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))))
	}
}

// Generated forms flattened: data types first, then the rewritten program, then wrappers and impls.
func xat21GenForms(gens any, datas any, rest any) any {
	if (gens == nil) {
		return alCons(reverse(datas), rest)
	} else {
		return xat21GenForms(
			alTail(gens),
			alCons(alAt(alHead(gens), 0), datas),
			xat21App(alAt(alHead(gens), 2), xat21App(reverse(alAt(alHead(gens), 1)), rest)),
		)
	}
}

// Closed-world `dyn` elimination over a module-flattened, thread-expanded program. `pre` is the program before
// module flattening (exports, imports and impl records for D6/D7); `reach` maps the lowercased names of reached
// defs (nil: every def is reached). Returns `(cons t forms)` or `(cons nil diagnostic)`; a program with no reached
// `dyn` is returned unchanged so the Wave-T18 checks keep their messages for unmodelled shapes.
func xat21DynDesugar(forms any, pre any, reach any) any {
	return xat21DynDesugarNt(forms, pre, reach, map[any]any{})
}

// `xat21-dyn-desugar` with the nominal newtype aliases `nts` (lowercased names) kept as distinct packed types.
func xat21DynDesugarNt(forms any, pre any, reach any, nts any) any {
	if (!alTruthy(xat21HasDynP([]any{forms}))) {
		return alCons(true, forms)
	} else {
		st := xat21CollectNt(forms, nts)
		w1 := xat21WalkAll(forms, st, reach, map[any]any{}, []any{nil, nil}, nil, nil, nil)
		if (alAt(w1, 3) == nil) {
			return alCons(true, forms)
		} else {
			return xat21LetOk(
				(tab(
					xat21BuildTable(
						mapKeys(xat21Groups(alAt(w1, 3), map[any]any{})),
						xat21Groups(alAt(w1, 3), map[any]any{}),
						alAt(alAt(w1, 1), 0),
						st,
						xat21ModInfo(pre, nil, nil, nil, nil),
						xat21WholeP(forms),
						xat21Syms(forms),
						map[any]any{},
						nil,
						map[any]any{},
					),
				))(_d9(xat21ChkD9(alAt(alAt(w1, 1), 1), alAt(tab, 0), st, map[any]any{}))),
				func() any {
					w2 := xat21WalkAll(forms, st, reach, alAt(tab, 0), []any{nil, nil}, nil, nil, nil)
					body := xat21FinishForms(alAt(w2, 0), alAt(w2, 2), st, alAt(tab, 0), alAt(tab, 2), nil)
					gf := xat21GenForms(alAt(tab, 1), nil, nil)
					out := xat21App(alHead(gf), xat21App(body, xat21RwDynList(alTail(gf), st, alAt(tab, 0), nil)))
					idx := xat21CgIndex(out, xat21CollectNt(out, nts), map[any]any{}, map[any]any{})
					return xat21LetOk((_d8(xat21ChkD8(mapKeys(alHead(idx)), idx)))(), alCons(true, out))
				}(),
			)
		}
	}
}

// `alien-verify` entry (Section 5.1): closed-world dyn elimination before the Wave-T18 pass; `nts` names the Wave-T21
// newtypes over a scalar, which `alien-verify` models as 0-arity aliases but packs as their own nominal types.
func xanT21DynDesugar(forms any, pre any, reach any, nts any) any {
	return xat21DynDesugarNt(forms, pre, reach, nts)
}

// R1: an inline refinement type in a position that is not modelled.
func xat21MsgR1(ty any, ctx string) string {
	return alCat("Unmodelled refinement: inline refinement type ", formatSexp(ty), " nested inside ", ctx, " is not supported; declare a (type ...) alias")
}

// R2: a lambda outside `(funcall (lambda ...) args)`.
func xat21MsgR2(ctx string) string {
	return alCat("Unmodelled refinement predicate in ", ctx, ": a lambda is supported only as (funcall (lambda ...) args)")
}

// R3: an impure or unmodelled operation in a predicate.
func xat21MsgR3(ctx string, op any) string {
	return alCat("Unmodelled refinement predicate in ", ctx, ": ", xat21Lc(op), " is not a pure modelled operation")
}

// Free name in an inline refinement predicate (the binder-only rule's message, widened to the inline scope).
func xat21MsgFree(ctx string, n any) string {
	return alCat("Refinement predicate in ", ctx, " uses the free name '", xat21Lc(n), "'; an inline refinement may mention only its binder, the parameters, result and its own let-bound names")
}

// Reserved binder spelling.
func xat21MsgReserved(b any) string {
	return alCat("Invalid binder ", xat21Lc(b), ": the __xa_ prefix is reserved")
}

// Duplicate binder in a predicate `let` or `lambda`.
func xat21MsgDup(what string, nm any, form string, ctx string) string {
	return alCat("Duplicate ", what, " ", xat21Lc(nm), " in ", form, " in ", ctx)
}

// True for a user binder spelled with the reserved `__xa_` prefix.
func xat21ReservedP(b any) bool {
	return (alTruthy(xat21NameP(b)) && alTruthy(stringEqAt(xat21Lc(b), 0, "__xa_")))
}

// True for a binder name the compiler refuses with "Forbidden internal compiler op" (a refinement binder, a `let`,
// `let*` or `par-let` name, a lambda, `mv-let` or `bind` binder, a pattern variable): a reserved name, or `quote`,
// which it cannot bind, so both tools would otherwise verify a program that never builds.
func xat21PredBinderBadP(b any) bool {
	return (alTruthy(xat21ReservedP(b)) || (alTruthy(xat21NameP(b)) && alEqual(xat21Lc(b), "quote")))
}

// Refusal text for xat21-pred-binder-bad-p.
func xat21MsgPredBinder(b any) string {
	if alTruthy(xat21ReservedP(b)) {
		return xat21MsgReserved(b)
	} else {
		return "Invalid binder quote: the compiler cannot bind the name of the quote form"
	}
}

// True for a two-element `(quote x)` form, which the compiler's declaration check reads as a quoted type.
func xat21QuoteFormP(x any) bool {
	return (pairp(x) &&
		alTruthy(xat21Is(alHead(x), "quote")) &&
		pairp(alTail(x)) &&
		(alTail(alTail(x)) == nil))
}

// True when the symbol `quote` occurs in a declaration (a parameter spec or a return type) outside a two-element
// `(quote x)` form: the compiler refuses it there, while a plain `(quote T)` parameter passes as a quoted type.
func xat21DeclQuoteP(d any) bool {
	if alTruthy(xat21NameP(d)) {
		return xat21Is(d, "quote")
	} else if ((!pairp(d)) || alTruthy(xat21QuoteFormP(d))) {
		return nil
	} else {
		return xat21DeclQuoteListP(d)
	}
}

// `xat21-decl-quote-p` over each element of a list (a dotted tail included); a tail such as the `(quote 0)` of
// `(> quote 0)` is never read as a quoted form.
func xat21DeclQuoteListP(xs any) bool {
	if pairp(xs) {
		return (alTruthy(xat21DeclQuoteP(alHead(xs))) || alTruthy(xat21DeclQuoteListP(alTail(xs))))
	} else {
		return xat21DeclQuoteP(xs)
	}
}

// Refusal text for a signature that uses `quote` where the compiler's declaration check refuses it.
func xat21MsgDeclQuote(ctx string) string {
	return alCat("Invalid quote in the signature of ", ctx, ": the compiler refuses the quote symbol in a parameter or return type")
}

// Declared parameterized type names (lowercased) of a program, modules included.
func xat21ParamTypes(forms any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else if (pairp(alHead(forms)) && alTruthy(xat21Is(alHead(alHead(forms)), "module"))) {
		return xat21ParamTypes(alTail(forms), xat21ParamTypes(alTail(alTail(alHead(forms))), acc))
	} else if (pairp(alHead(forms)) &&
		pairp(alTail(alHead(forms))) &&
		pairp(nth(1, alHead(forms))) &&
		(alTruthy(xat21Is(alHead(alHead(forms)), "struct")) ||
			alTruthy(xat21Is(alHead(alHead(forms)), "defstruct")) ||
			alTruthy(xat21Is(alHead(alHead(forms)), "data")) ||
			alTruthy(xat21Is(alHead(alHead(forms)), "type"))) &&
		alTruthy(xat21NameP(alHead(nth(1, alHead(forms)))))) {
		return xat21ParamTypes(alTail(forms), alPut(acc, xat21Lc(alHead(nth(1, alHead(forms)))), true))
	} else {
		return xat21ParamTypes(alTail(forms), acc)
	}
}

// Builtin and syntax type names a refinement binder may not take.
func xat21BuiltinTyP(x any) bool {
	s := xat21Lc(x)
	return (alTruthy(xat21TypeHeadP(x)) ||
		alEqual(s, "i64") ||
		alEqual(s, "int") ||
		alEqual(s, "num") ||
		alEqual(s, "number") ||
		alEqual(s, "f64") ||
		alEqual(s, "str") ||
		alEqual(s, "bool") ||
		alEqual(s, "sym") ||
		alEqual(s, "any") ||
		alEqual(s, "fixnum") ||
		alEqual(s, "nil") ||
		alEqual(s, "t"))
}

// True for the inline refinement shape `(T b p1 ... pk)`: an atomic base (never a container head or a declared
// parameterized type), a binder symbol that is not a type name, and one or more predicate lists.
func xat21RefineShapeP(ty any, ptys any) bool {
	return (pairp(ty) &&
		alTruthy(xat21PlistP(ty)) &&
		(xat21Plen(ty) >= 3) &&
		alTruthy(xat21NameP(alHead(ty))) &&
		(!alTruthy(xat21TypeHeadP(alHead(ty)))) &&
		(!(alHas(ptys, xat21Lc(alHead(ty))))) &&
		(!(alHas(ptys, xat21Base(xat21Lc(alHead(ty)))))) &&
		(!(alTruthy(stringEqAt(xat21Lc(alHead(ty)), 0, "!")))) &&
		alTruthy(xat21NameP(alHead(alTail(ty)))) &&
		(!alTruthy(xat21BuiltinTyP(alHead(alTail(ty))))) &&
		alTruthy(xat21AllListsP(alTail(alTail(ty)))))
}

// True when every element is a non-empty proper list.
func xat21AllListsP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (pairp(alHead(xs)) && alTruthy(xat21PlistP(alHead(xs)))) {
		return xat21AllListsP(alTail(xs))
	} else {
		return nil
	}
}

// First inline refinement nested anywhere inside a type (below its top), or nil.
func xat21NestedRefine(ty any, ptys any) any {
	if (!pairp(ty)) {
		return nil
	} else if (!alTruthy(xat21PlistP(ty))) {
		return nil
	} else {
		return xat21NestedList(alTail(ty), ptys)
	}
}

func xat21NestedList(xs any, ptys any) any {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xat21RefineShapeP(alHead(xs), ptys)) {
		return alHead(xs)
	} else {
		a := xat21NestedRefine(alHead(xs), ptys)
		if (a == nil) {
			return xat21NestedList(alTail(xs), ptys)
		} else {
			return a
		}
	}
}

// Heads a refinement predicate may never use (effects, mutation, dynamic calls): R3.
func xat21ImpureHeadP(h any) bool {
	s := xat21Lc(h)
	return (alEqual(s, "setq") ||
		alEqual(s, "set!") ||
		alEqual(s, "while") ||
		alEqual(s, "funcall") ||
		alEqual(s, "apply") ||
		alEqual(s, "print") ||
		alEqual(s, "println") ||
		alEqual(s, "prin1") ||
		alEqual(s, "write-file") ||
		alEqual(s, "read-file") ||
		alEqual(s, "sys-exec") ||
		alEqual(s, "spawn") ||
		alEqual(s, "send") ||
		alEqual(s, "recv") ||
		alEqual(s, "future") ||
		alEqual(s, "await") ||
		alEqual(s, "defvar") ||
		alEqual(s, "error") ||
		alEqual(s, "xa-try") ||
		alEqual(s, "vec-set!") ||
		alEqual(s, "put!") ||
		alEqual(s, "push!"))
}

// Binding builtins outside the Section 5.5 predicate grammar: the renamer never freshens their binders, so a
// substituted subject or a renamed `let` name could land inside one and read the wrong binding (R3).
func xat21BinderHeadP(h any) bool {
	s := xat21Lc(h)
	return (alEqual(s, "if-some") ||
		alEqual(s, "when-some") ||
		alEqual(s, "if-match") ||
		alEqual(s, "when-match") ||
		alEqual(s, "recv-match"))
}

// Kind test of a typed lambda parameter (the compiler's parameter guard), or nil for an unsupported type (R2).
func xat21KindTest(ty any, v any) any {
	s := func() any { if alTruthy(xat21NameP(ty)) { return xat21Lc(ty) }; return "" }()
	if (alEqual(s, "i64") || alEqual(s, "fixnum")) {
		return []any{alSym("fixnump"), v}
	} else if alEqual(s, "int") {
		return []any{alSym("integerp"), v}
	} else if (alEqual(s, "num") || alEqual(s, "number")) {
		return []any{alSym("numberp"), v}
	} else if alEqual(s, "str") {
		return []any{alSym("stringp"), v}
	} else if alEqual(s, "sym") {
		return []any{alSym("symbolp"), v}
	} else if alEqual(s, "any") {
		return true
	} else {
		return nil
	}
}

// Rename/reduce state: `(vec used counter param-types)` (param-types: lowercased parameter -> type key, used to
// drop a kind test the parameter guard already established); results are `(cons t (cons expr state))` or `(cons nil msg)`.
func xat21FreshSym(rs any) any {
	s := xat21Fresh("__xa_rf", alAt(rs, 0), alAt(rs, 1))
	return alCons(alSym(s), []any{alPut(alAt(rs, 0), s, true), alWrap((alAt(rs, 1) + 1)), alAt(rs, 2)})
}

// Beta-reduce, rename and purity-check a predicate under renaming map `ren` (lowercased old -> new symbol).
func xat21Rp(e any, ren any, rs any, ctx string) any {
	if alTruthy(xat21NameP(e)) {
		return alCons(true, alCons(alMapGetOr(ren, xat21Lc(e), e), rs))
	} else if (!(pairp(e) && alTruthy(xat21PlistP(e)))) {
		return alCons(true, alCons(e, rs))
	} else if alTruthy(xat21Is(alHead(e), "quote")) {
		return alCons(true, alCons(e, rs))
	} else if pairp(alHead(e)) {
		if alTruthy(xat21FormP(alHead(e), "lambda")) {
			return alCons(nil, xat21MsgR2(ctx))
		} else {
			return xat21RpList(e, ren, rs, ctx, nil)
		}
	} else if alTruthy(xat21Is(alHead(e), "lambda")) {
		return alCons(nil, xat21MsgR2(ctx))
	} else if (alTruthy(xat21Is(alHead(e), "funcall")) &&
		pairp(alTail(e)) &&
		alTruthy(xat21FormP(alHead(alTail(e)), "lambda"))) {
		return xat21RpBeta(e, ren, rs, ctx)
	} else if alTruthy(xat21ImpureHeadP(alHead(e))) {
		return alCons(nil, xat21MsgR3(ctx, alHead(e)))
	} else if ((alTruthy(xat21Is(alHead(e), "let")) || alTruthy(xat21Is(alHead(e), "let*"))) &&
		(xat21Plen(e) >= 3) &&
		alTruthy(xat21PlistP(alHead(alTail(e))))) {
		return xat21RpLet(e, ren, rs, ctx)
	} else if (alTruthy(xat21Is(alHead(e), "par-let")) ||
		alTruthy(xat21Is(alHead(e), "mv-let")) ||
		alTruthy(xat21Is(alHead(e), "bind")) ||
		alTruthy(xat21Is(alHead(e), "match")) ||
		alTruthy(xat21Is(alHead(e), "case")) ||
		alTruthy(xat21BinderHeadP(alHead(e)))) {
		return alCons(nil, xat21MsgR3(ctx, alHead(e)))
	} else if alTruthy(xat21Is(alHead(e), "cond")) {
		return xat21RpCond(alTail(e), ren, rs, ctx, nil)
	} else {
		return xat21LetOk(
			(r(xat21RpList(alTail(e), ren, rs, ctx, nil)))(),
			func() any {
				hd := func() any { if (alTruthy(xat21NameP(alHead(e))) && (!alTruthy(xat21SpecialHeadP(alHead(e))))) { return alMapGetOr(ren, xat21Lc(alHead(e)), alHead(e)) }; return alHead(e) }()
				return alCons(true, alCons(alCons(hd, alHead(r)), alTail(r)))
			}(),
		)
	}
}

// `xat21-rp` over a list.
func xat21RpList(es any, ren any, rs any, ctx string, acc any) any {
	if (es == nil) {
		return alCons(true, alCons(reverse(acc), rs))
	} else {
		return xat21LetOk(
			(r(xat21Rp(alHead(es), ren, rs, ctx)))(),
			xat21RpList(alTail(es), ren, alTail(r), ctx, alCons(alHead(r), acc)),
		)
	}
}

// `cond` clauses: every clause element, its test included, is a value position (renamed like any other).
func xat21RpCond(cs any, ren any, rs any, ctx string, acc any) any {
	if (cs == nil) {
		return alCons(true, alCons(alCons(alSym("cond"), reverse(acc)), rs))
	} else if (pairp(alHead(cs)) && alTruthy(xat21PlistP(alHead(cs)))) {
		return xat21LetOk(
			(r(xat21RpList(alHead(cs), ren, rs, ctx, nil)))(),
			xat21RpCond(alTail(cs), ren, alTail(r), ctx, alCons(alHead(r), acc)),
		)
	} else {
		return alCons(nil, xat21MsgR3(ctx, alSym("cond")))
	}
}

// Rename `let` / `let*` binders: initializers under the outer (let) or growing (let*) map, bodies under the new one.
func xat21RpLet(e any, ren any, rs any, ctx string) any {
	return xat21LetOk(
		(bs(
			xat21RpBinds(
				alHead(alTail(e)),
				ren,
				ren,
				rs,
				ctx,
				xat21Is(alHead(e), "let*"),
				map[any]any{},
				nil,
			),
		))(),
		func() any {
			ren2 := alAt(bs, 1)
			rs2 := alAt(bs, 2)
			return xat21LetOk(
				(body(xat21RpList(alTail(alTail(e)), ren2, rs2, ctx, nil)))(),
				alCons(true, alCons(alCons(alHead(e), alCons(alAt(bs, 0), alHead(body))), alTail(body))),
			)
		}(),
	)
}

// Binding list renaming: `(cons t (vec binds new-map state))`.
func xat21RpBinds(bs any, ren0 any, ren any, rs any, ctx string, seq any, seen any, acc any) any {
	if (bs == nil) {
		return alCons(true, []any{reverse(acc), ren, rs})
	} else {
		b := alHead(bs)
		nm := func() any {
			if (pairp(b) && pairp(alHead(b))) {
				return alHead(alHead(b))
			} else if pairp(b) {
				return alHead(b)
			} else {
				return b
			}
		}()
		if (!(pairp(b) && alTruthy(xat21NameP(nm)) && pairp(alTail(b)))) {
			return alCons(nil, xat21MsgR3(ctx, alSym("let")))
		} else if alTruthy(xat21PredBinderBadP(nm)) {
			return alCons(nil, xat21MsgPredBinder(nm))
		} else if ((!alTruthy(seq)) && alHas(seen, xat21Lc(nm))) {
			return alCons(nil, xat21MsgDup("binding", nm, "let", ctx))
		} else if (pairp(alHead(b)) &&
			pairp(alTail(alHead(b))) &&
			alTruthy(xat21RefineShapeP(alHead(alTail(alHead(b))), map[any]any{}))) {
			return alCons(nil, xat21MsgR1(alHead(alTail(alHead(b))), ctx))
		} else {
			return xat21LetOk(
				(iv(xat21Rp(nth(1, b), func() any { if alTruthy(seq) { return ren }; return ren0 }(), rs, ctx)))(),
				func() any {
					fr := xat21FreshSym(alTail(iv))
					nb := func() any { if pairp(alHead(b)) { return []any{alCons(alHead(fr), alTail(alHead(b))), alHead(iv)} }; return []any{alHead(fr), alHead(iv)} }()
					return xat21RpBinds(
						alTail(bs),
						ren0,
						alPut(ren, xat21Lc(nm), alHead(fr)),
						alTail(fr),
						ctx,
						seq,
						alPut(seen, xat21Lc(nm), true),
						alCons(nb, acc),
					)
				}(),
			)
		}
	}
}

// Reduce `(funcall (lambda (p ...) body...) a ...)` to `let`, typed parameters keeping their kind test (R2 for
// arity mismatch, `&rest`, a return annotation, a refined or unsupported parameter type).
func xat21RpBeta(e any, ren any, rs any, ctx string) any {
	lam := alHead(alTail(e))
	ps := nth(1, lam)
	args := alTail(alTail(e))
	body := alTail(alTail(lam))
	if ((!alTruthy(xat21PlistP(ps))) ||
		(!(xat21Plen(ps) == xat21Plen(args))) ||
		(body == nil) ||
		(pairp(body) && alTruthy(xat21Is(alHead(body), "->")))) {
		return alCons(nil, xat21MsgR2(ctx))
	} else {
		return xat21LetOk(
			(ra(xat21RpList(args, ren, rs, ctx, nil)))(bs(xat21BetaBinds(ps, alHead(ra), nil, nil, ctx, alAt(alTail(ra), 2), map[any]any{}))),
			xat21RpBetaBind(
				alHead(bs),
				xat21AndTests(
					alTail(bs),
					func() any { if (alTail(body) == nil) { return alHead(body) }; return alCons(alSym("progn"), body) }(),
				),
				ren,
				alTail(ra),
				ctx,
				nil,
			),
		)
	}
}

// Bind the already-renamed arguments of a reduced lambda to fresh names (the arguments are never walked twice) and
// rename, reduce and check the body under the extended map: `(cons t (cons (let ...) rs))`.
func xat21RpBetaBind(binds any, body any, ren any, rs any, ctx string, acc any) any {
	if (binds == nil) {
		return xat21LetOk(
			(rb(xat21Rp(body, ren, rs, ctx)))(),
			alCons(true, alCons([]any{alSym("let"), reverse(acc), alHead(rb)}, alTail(rb))),
		)
	} else {
		fr := xat21FreshSym(rs)
		return xat21RpBetaBind(
			alTail(binds),
			body,
			alPut(ren, xat21Lc(alHead(alHead(binds))), alHead(fr)),
			alTail(fr),
			ctx,
			alCons([]any{alHead(fr), alHead(alTail(alHead(binds)))}, acc),
		)
	}
}

// Let bindings and kind tests of a reduced lambda: `(cons t (cons binds tests))`.
func xat21BetaBinds(ps any, args any, bs any, ts any, ctx string, pts any, seen any) any {
	if (ps == nil) {
		return alCons(true, alCons(reverse(bs), reverse(ts)))
	} else {
		p := alHead(ps)
		nm := func() any { if (pairp(p) && (xat21Plen(p) == 2)) { return alHead(p) }; return p }()
		ty := func() any { if (pairp(p) && (xat21Plen(p) == 2)) { return alHead(alTail(p)) }; return nil }()
		if ((!alTruthy(xat21NameP(nm))) || alTruthy(xat21Is(nm, "&rest"))) {
			return alCons(nil, xat21MsgR2(ctx))
		} else if alTruthy(xat21PredBinderBadP(nm)) {
			return alCons(nil, xat21MsgPredBinder(nm))
		} else if alHas(seen, xat21Lc(nm)) {
			return alCons(nil, xat21MsgDup("parameter", nm, "lambda", ctx))
		} else if (!pairp(p)) {
			return xat21BetaBinds(
				alTail(ps),
				alTail(args),
				alCons([]any{nm, alHead(args)}, bs),
				ts,
				ctx,
				pts,
				alPut(seen, xat21Lc(nm), true),
			)
		} else if (!(xat21KindTest(ty, nm) == nil)) {
			return xat21BetaBinds(
				alTail(ps),
				alTail(args),
				alCons([]any{nm, alHead(args)}, bs),
				func() any {
					k := xat21KindTest(ty, nm)
					if (alEq(k, true) || alTruthy(xat21GuardedP(alHead(args), ty, pts))) {
						return ts
					} else {
						return alCons(k, ts)
					}
				}(),
				ctx,
				pts,
				alPut(seen, xat21Lc(nm), true),
			)
		} else {
			return alCons(nil, xat21MsgR2(ctx))
		}
	}
}

// `(and tests... body)` or `body` alone.
func xat21AndTests(ts any, body any) any {
	if (ts == nil) {
		return body
	} else {
		return alCons(alSym("and"), xat21App(ts, []any{body}))
	}
}

// Scope-aware free-name scan (Section 5.5 rule 1): the first symbol in a value position (never a call head,
// never quoted data, never a keyword) that is neither in `bound` nor bound by an enclosing predicate `let` /
// `let*` (whose initializers are checked outside their own binding), or nil.
func xat21PredFree(e any, bound any) any {
	if alTruthy(xat21NameP(e)) {
		if (alHas(bound, xat21Lc(e)) || alTruthy(stringEqAt(xat21Lc(e), 0, ":"))) {
			return nil
		} else {
			return e
		}
	} else if (!(pairp(e) && alTruthy(xat21PlistP(e)))) {
		return nil
	} else if alTruthy(xat21Is(alHead(e), "quote")) {
		return nil
	} else if ((alTruthy(xat21Is(alHead(e), "let")) || alTruthy(xat21Is(alHead(e), "let*"))) &&
		(xat21Plen(e) >= 3) &&
		alTruthy(xat21PlistP(alHead(alTail(e))))) {
		return xat21PredFreeLet(alHead(alTail(e)), alTail(alTail(e)), bound, bound, xat21Is(alHead(e), "let*"))
	} else if alTruthy(xat21Is(alHead(e), "cond")) {
		return xat21PredFreeCond(alTail(e), bound)
	} else if pairp(alHead(e)) {
		return xat21PredFreeList(e, bound)
	} else {
		return xat21PredFreeList(alTail(e), bound)
	}
}

// Free-name scan over a list.
func xat21PredFreeList(xs any, bound any) any {
	if (!pairp(xs)) {
		return nil
	} else {
		a := xat21PredFree(alHead(xs), bound)
		if (a == nil) {
			return xat21PredFreeList(alTail(xs), bound)
		} else {
			return a
		}
	}
}

// Free-name scan over `cond` clauses: clause tests and bodies are all value positions.
func xat21PredFreeCond(cs any, bound any) any {
	if (!pairp(cs)) {
		return nil
	} else if (pairp(alHead(cs)) && alTruthy(xat21PlistP(alHead(cs)))) {
		a := xat21PredFreeList(alHead(cs), bound)
		if (a == nil) {
			return xat21PredFreeCond(alTail(cs), bound)
		} else {
			return a
		}
	} else {
		a := xat21PredFree(alHead(cs), bound)
		if (a == nil) {
			return xat21PredFreeCond(alTail(cs), bound)
		} else {
			return a
		}
	}
}

// Free-name scan of a `let` / `let*`.
func xat21PredFreeLet(bs any, body any, outer any, bound any, seq any) any {
	if (bs == nil) {
		return xat21PredFreeList(body, bound)
	} else {
		b := alHead(bs)
		nm := func() any {
			if (pairp(b) && pairp(alHead(b))) {
				return alHead(alHead(b))
			} else if pairp(b) {
				return alHead(b)
			} else {
				return b
			}
		}()
		a := func() any { if (pairp(b) && pairp(alTail(b))) { return xat21PredFree(nth(1, b), func() any { if alTruthy(seq) { return bound }; return outer }()) }; return nil }()
		if (!(a == nil)) {
			return a
		} else {
			return xat21PredFreeLet(alTail(bs), body, outer, xat21EnvBindSet(bound, nm), seq)
		}
	}
}

// Add a name to a bound set.
func xat21EnvBindSet(bound any, nm any) any {
	if alTruthy(xat21NameP(nm)) {
		return alPut(bound, xat21Lc(nm), true)
	} else {
		return bound
	}
}

// Delegation target of the binder-only alias / field checks: the first free name of a predicate list closed over
// `binders` (a list of symbols), with predicate-local `let` names bound in their bodies.
func xat21PredFreeBad(preds any, binders any) any {
	return xat21PredFreeList(preds, xat21NamesSet(binders, map[any]any{}))
}

func xat21NamesSet(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xat21NamesSet(alTail(xs), xat21EnvBindSet(acc, alHead(xs)))
	}
}

// Substitute a symbol in value positions of an expression, preserving special-form heads, quotes, and let/let* shadowing.
func xat21SubstSym(e any, from any, to_2 any) any {
	if (alTruthy(xat21NameP(e)) && alEqual(xat21Lc(e), xat21Lc(from))) {
		return to_2
	} else if (!(pairp(e) && alTruthy(xat21PlistP(e)))) {
		return e
	} else if alTruthy(xat21Is(alHead(e), "quote")) {
		return e
	} else if ((alTruthy(xat21Is(alHead(e), "let")) || alTruthy(xat21Is(alHead(e), "let*"))) &&
		(xat21Plen(e) >= 3) &&
		alTruthy(xat21PlistP(alHead(alTail(e))))) {
		isStar := xat21Is(alHead(e), "let*")
		br := xat21SubstBinds(alHead(alTail(e)), from, to_2, isStar, nil, nil)
		nbs := alHead(br)
		shad := alTail(br)
		nbody := func() any { if alTruthy(shad) { return alTail(alTail(e)) }; return xat21SubstList(alTail(alTail(e)), from, to_2, nil) }()
		return alCons(alHead(e), alCons(nbs, nbody))
	} else if alTruthy(xat21Is(alHead(e), "cond")) {
		return alCons(alHead(e), xat21SubstCond(alTail(e), from, to_2, nil))
	} else if (alTruthy(xat21NameP(alHead(e))) && alTruthy(xat21SpecialHeadP(alHead(e)))) {
		return alCons(alHead(e), xat21SubstList(alTail(e), from, to_2, nil))
	} else {
		return xat21SubstList(e, from, to_2, nil)
	}
}

// Value-position substitution over `cond` clauses: every clause element (test included) is a value expression.
func xat21SubstCond(cs any, from any, to_2 any, acc any) any {
	if (cs == nil) {
		return reverse(acc)
	} else if (pairp(alHead(cs)) && alTruthy(xat21PlistP(alHead(cs)))) {
		return xat21SubstCond(alTail(cs), from, to_2, alCons(xat21SubstList(alHead(cs), from, to_2, nil), acc))
	} else {
		return xat21SubstCond(alTail(cs), from, to_2, alCons(xat21SubstSym(alHead(cs), from, to_2), acc))
	}
}

// Value-position substitution over a list of expressions.
func xat21SubstList(xs any, from any, to_2 any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xat21SubstList(alTail(xs), from, to_2, alCons(xat21SubstSym(alHead(xs), from, to_2), acc))
	}
}

// Binder symbol name of a `let` / `let*` entry (`x` or `(x T)`), or nil.
func xat21BindLhsName(lhs any) any {
	if alTruthy(xat21NameP(lhs)) {
		return lhs
	} else if (pairp(lhs) && alTruthy(xat21NameP(alHead(lhs)))) {
		return alHead(lhs)
	} else {
		return nil
	}
}

// Value-position substitution over `let` / `let*` binding initializers, stopping when `let*` shadows `from`.
// Returns `(cons rewritten-binds shadowed-p)`.
func xat21SubstBinds(bs any, from any, to_2 any, isStar any, shad any, acc any) any {
	if (bs == nil) {
		return alCons(reverse(acc), shad)
	} else {
		b := alHead(bs)
		nb := func() any { if (pairp(b) && pairp(alTail(b)) && (!(alTruthy(isStar) && alTruthy(shad)))) { return alCons(alHead(b), alCons(xat21SubstSym(nth(1, b), from, to_2), alTail(alTail(b)))) }; return b }()
		bn := func() any { if pairp(b) { return xat21BindLhsName(alHead(b)) }; return nil }()
		nshad := alOr(shad, func() any { return ((!(bn == nil)) && alEqual(xat21Lc(bn), xat21Lc(from))) })
		return xat21SubstBinds(alTail(bs), from, to_2, isStar, nshad, alCons(nb, acc))
	}
}

// Rename, reduce and substitute an inline refinement's predicates into one conjunction: `(cons t (cons q rs))`.
func xat21RfConj(preds any, binder any, subj any, base any, rs any, ctx string) any {
	return xat21LetOk(
		(r(xat21RpList(preds, map[any]any{}, xat21RsWith(rs, xat21Lc(binder), base), ctx, nil)))(),
		func() any {
			ps := xat21SubstList(alHead(r), binder, subj, nil)
			return alCons(true, alCons(func() any { if (alTail(ps) == nil) { return alHead(ps) }; return alCons(alSym("and"), ps) }(), []any{alAt(alTail(r), 0), alAt(alTail(r), 1), alAt(rs, 2)}))
		}(),
	)
}

// State with one name's static type (lowercased) set in the parameter-type map, or removed when the type is not a
// plain name, so a stale outer type never vouches for a kind test.
func xat21RsWith(rs any, nm string, ty any) any {
	m := func() any { if (alAt(rs, 2) == nil) { return map[any]any{} }; return alAt(rs, 2) }()
	return []any{
		alAt(rs, 0),
		alAt(rs, 1),
		func() any { if alTruthy(xat21NameP(ty)) { return alPut(m, nm, xat21Lc(ty)) }; return alDel(m, nm) }(),
	}
}

// Rewrite one parameter spec: inline / nullable inline refinements to the binder form, binder-form predicates
// renamed and reduced (a refused binder-form name rejected); R1 for a refinement nested below a container.
// `(cons t (cons spec rs))`.
func xat21RfParam(p any, ptys any, bound any, rs any, ctx string) any {
	nm := alHead(xat21Param(p))
	if alTruthy(xat21ReservedP(nm)) {
		return alCons(nil, xat21MsgReserved(nm))
	} else if (!(pairp(p) && pairp(alTail(p)))) {
		return alCons(true, alCons(p, rs))
	} else if ((alTail(alTail(p)) == nil) && alTruthy(xat21RefineShapeP(alHead(alTail(p)), ptys))) {
		return xat21RfChecked(
			nm,
			alHead(alHead(alTail(p))),
			alTail(alTail(alHead(alTail(p)))),
			alHead(alTail(alHead(alTail(p)))),
			nil,
			ptys,
			bound,
			rs,
			ctx,
		)
	} else if ((alTail(alTail(p)) == nil) &&
		pairp(alHead(alTail(p))) &&
		alTruthy(xat21Is(alHead(alHead(alTail(p))), "?")) &&
		(xat21Plen(alHead(alTail(p))) == 2) &&
		alTruthy(xat21RefineShapeP(nth(1, alHead(alTail(p))), ptys))) {
		ty := nth(1, alHead(alTail(p)))
		return xat21RfChecked(
			nm,
			[]any{alSym("?"), alHead(ty)},
			alTail(alTail(ty)),
			alHead(alTail(ty)),
			true,
			ptys,
			bound,
			rs,
			ctx,
		)
	} else if (!(xat21NestedRefine(alHead(alTail(p)), ptys) == nil)) {
		return alCons(nil, xat21MsgR1(xat21NestedRefine(alHead(alTail(p)), ptys), ctx))
	} else if (pairp(alTail(alTail(p))) && alTruthy(xat21PredBinderBadP(nm))) {
		return alCons(nil, xat21MsgPredBinder(nm))
	} else if pairp(alTail(alTail(p))) {
		return xat21LetOk(
			(r(xat21RpList(alTail(alTail(p)), map[any]any{}, rs, ctx, nil)))(),
			alCons(true, alCons(alCons(alHead(p), alCons(alHead(alTail(p)), alHead(r))), alTail(r))),
		)
	} else {
		return alCons(true, alCons(p, rs))
	}
}

// Build `(x T q)` (or the nullable form), checking reserved binders and predicate scope.
func xat21RfChecked(nm any, base any, preds any, binder any, nullable any, ptys any, bound any, rs any, ctx string) any {
	if alTruthy(xat21PredBinderBadP(binder)) {
		return alCons(nil, xat21MsgPredBinder(binder))
	} else {
		return xat21LetOk(
			(c(
				xat21RfConj(
					preds,
					binder,
					nm,
					func() any { if pairp(base) { return nil }; return base }(),
					rs,
					ctx,
				),
			))(),
			func() any {
				free := xat21PredFree(alHead(c), bound)
				if (!(free == nil)) {
					return alCons(nil, xat21MsgFree(ctx, free))
				} else {
					return alCons(true, alCons([]any{
						nm,
						base,
						func() any { if alTruthy(nullable) { return []any{alSym("or"), []any{alSym("null"), nm}, alHead(c)} }; return alHead(c) }(),
					}, alTail(c)))
				}
			}(),
		)
	}
}

// Rewrite a parameter list.
func xat21RfParams(ps any, ptys any, bound any, rs any, ctx string, acc any) any {
	if (!pairp(ps)) {
		return alCons(true, alCons(xat21App(reverse(acc), ps), rs))
	} else {
		return xat21LetOk(
			(r(xat21RfParam(alHead(ps), ptys, bound, rs, ctx)))(),
			xat21RfParams(alTail(ps), ptys, bound, alTail(r), ctx, alCons(alHead(r), acc)),
		)
	}
}

// Rewrite a return type: `(T r p ...)` to `(T q)` with `r := result`; `(T pred)` predicates renamed; R1 nested.
func xat21RfRet(rt any, ptys any, bound any, rs any, ctx string) any {
	if alTruthy(xat21RefineShapeP(rt, ptys)) {
		if alTruthy(xat21PredBinderBadP(alHead(alTail(rt)))) {
			return alCons(nil, xat21MsgPredBinder(alHead(alTail(rt))))
		} else {
			return xat21LetOk(
				(c(xat21RfConj(alTail(alTail(rt)), alHead(alTail(rt)), alSym("result"), alHead(rt), rs, ctx)))(),
				func() any {
					free := xat21PredFree(alHead(c), alPut(bound, "result", true))
					if (!(free == nil)) {
						return alCons(nil, xat21MsgFree(ctx, free))
					} else {
						return alCons(true, alCons([]any{alHead(rt), alHead(c)}, alTail(c)))
					}
				}(),
			)
		}
	} else if (pairp(rt) &&
		(xat21Plen(rt) == 2) &&
		alTruthy(xat21NameP(alHead(rt))) &&
		(!alTruthy(xat21TypeHeadP(alHead(rt)))) &&
		(!(alHas(ptys, xat21Lc(alHead(rt))))) &&
		pairp(alHead(alTail(rt))) &&
		alTruthy(xat21NameP(alHead(alHead(alTail(rt))))) &&
		(!alTruthy(xat21TypeHeadP(alHead(alHead(alTail(rt))))))) {
		return xat21LetOk(
			(r(xat21Rp(alHead(alTail(rt)), map[any]any{}, rs, ctx)))(),
			alCons(true, alCons([]any{alHead(rt), alHead(r)}, alTail(r))),
		)
	} else if (!(xat21NestedRefine(rt, ptys) == nil)) {
		return alCons(nil, xat21MsgR1(xat21NestedRefine(rt, ptys), ctx))
	} else if alTruthy(xat21RefineShapeP(xat21Unq(rt), ptys)) {
		return alCons(nil, xat21MsgR1(rt, ctx))
	} else {
		return alCons(true, alCons(rt, rs))
	}
}

// Inner type of a nullable `(? T)`, else nil.
func xat21Unq(ty any) any {
	if (pairp(ty) && alTruthy(xat21Is(alHead(ty), "?")) && (xat21Plen(ty) == 2)) {
		return alHead(alTail(ty))
	} else {
		return nil
	}
}

// Body scan: reserved binders, refined `let` / `lambda` / `match` annotations (R1).
func xat21RfScan(stk any, ptys any, ctx string) any {
	if (stk == nil) {
		return nil
	} else if (!(pairp(alHead(stk)) && alTruthy(xat21PlistP(alHead(stk))))) {
		return xat21RfScan(alTail(stk), ptys, ctx)
	} else if alTruthy(xat21Is(alHead(alHead(stk)), "quote")) {
		return xat21RfScan(alTail(stk), ptys, ctx)
	} else {
		e := alHead(stk)
		bad := func() any {
			if ((alTruthy(xat21Is(alHead(e), "let")) ||
					alTruthy(xat21Is(alHead(e), "let*")) ||
					alTruthy(xat21Is(alHead(e), "par-let"))) &&
				pairp(alTail(e)) &&
				alTruthy(xat21PlistP(alHead(alTail(e))))) {
				return xat21BindsBad(alHead(alTail(e)), ptys, ctx)
			} else if (alTruthy(xat21Is(alHead(e), "lambda")) &&
				pairp(alTail(e)) &&
				alTruthy(xat21PlistP(alHead(alTail(e))))) {
				return xat21ParamsBad(alHead(alTail(e)), ptys, ctx)
			} else if ((alTruthy(xat21Is(alHead(e), "mv-let")) || alTruthy(xat21Is(alHead(e), "bind"))) &&
				pairp(alTail(e)) &&
				alTruthy(xat21PlistP(alHead(alTail(e))))) {
				return xat21ParamsBad(alHead(alTail(e)), ptys, ctx)
			} else if ((alTruthy(xat21Is(alHead(e), "match")) || alTruthy(xat21Is(alHead(e), "recv-match"))) &&
				(xat21Plen(e) >= 2)) {
				return xat21ClausesBad(alTail(alTail(e)), ptys, ctx)
			} else {
				return nil
			}
		}()
		if (!(bad == nil)) {
			return bad
		} else {
			return xat21RfScan(xat21App(e, alTail(stk)), ptys, ctx)
		}
	}
}

// Reserved or refined binders in `match` / `recv-match` clause patterns.
func xat21ClausesBad(cs any, ptys any, ctx string) any {
	if (!pairp(cs)) {
		return nil
	} else if (pairp(alHead(cs)) && alTruthy(xat21PlistP(alHead(cs)))) {
		b := xat21PatBad(alHead(alHead(cs)), ptys, ctx)
		if (!(b == nil)) {
			return b
		} else {
			return xat21ClausesBad(alTail(cs), ptys, ctx)
		}
	} else {
		return xat21ClausesBad(alTail(cs), ptys, ctx)
	}
}

// Refused (reserved or `quote`) or refined binders in one `match` pattern.
func xat21PatBad(pat any, ptys any, ctx string) any {
	if (pairp(pat) &&
		alTruthy(xat21Is(alHead(pat), ":")) &&
		(xat21Plen(pat) == 3) &&
		alTruthy(xat21NameP(nth(1, pat)))) {
		ty := nth(2, pat)
		if alTruthy(xat21PredBinderBadP(nth(1, pat))) {
			return xat21MsgPredBinder(nth(1, pat))
		} else if (alTruthy(xat21RefineShapeP(ty, ptys)) || (!(xat21NestedRefine(ty, ptys) == nil))) {
			return xat21MsgR1(ty, ctx)
		} else {
			return nil
		}
	} else if (pairp(pat) && alTruthy(xat21Is(alHead(pat), "quote"))) {
		return nil
	} else if (pairp(pat) && alTruthy(xat21NameP(alHead(pat)))) {
		return xat21PatListBad(alTail(pat), ptys, ctx)
	} else if pairp(pat) {
		a := xat21PatBad(alHead(pat), ptys, ctx)
		if (!(a == nil)) {
			return a
		} else {
			return xat21PatBad(alTail(pat), ptys, ctx)
		}
	} else if alTruthy(xat21PredBinderBadP(pat)) {
		return xat21MsgPredBinder(pat)
	} else {
		return nil
	}
}

// Scan sub-patterns of a compound `match` pattern.
func xat21PatListBad(ps any, ptys any, ctx string) any {
	if (!pairp(ps)) {
		return nil
	} else {
		a := xat21PatBad(alHead(ps), ptys, ctx)
		if (!(a == nil)) {
			return a
		} else {
			return xat21PatListBad(alTail(ps), ptys, ctx)
		}
	}
}

// Refused (reserved or `quote`) or refined `let` / `let*` / `par-let` binders: the compiler refuses such a name
// plain or typed.
func xat21BindsBad(bs any, ptys any, ctx string) any {
	if (!pairp(bs)) {
		return nil
	} else {
		b := alHead(bs)
		nm := func() any {
			if (pairp(b) && pairp(alHead(b))) {
				return alHead(alHead(b))
			} else if pairp(b) {
				return alHead(b)
			} else {
				return b
			}
		}()
		ty := func() any { if (pairp(b) && pairp(alHead(b)) && pairp(alTail(alHead(b)))) { return alHead(alTail(alHead(b))) }; return nil }()
		if alTruthy(xat21PredBinderBadP(nm)) {
			return xat21MsgPredBinder(nm)
		} else if ((!(ty == nil)) &&
			(alTruthy(xat21RefineShapeP(ty, ptys)) || (!(xat21NestedRefine(ty, ptys) == nil)))) {
			return xat21MsgR1(ty, ctx)
		} else {
			return xat21BindsBad(alTail(bs), ptys, ctx)
		}
	}
}

// Refused or refined lambda / `mv-let` / `bind` binders; a two-element `(quote T)` binder passes, as the compiler
// reads it as a quoted type.
func xat21ParamsBad(ps any, ptys any, ctx string) any {
	if (!pairp(ps)) {
		return nil
	} else {
		p := xat21Param(alHead(ps))
		if (alTruthy(xat21PredBinderBadP(alHead(p))) && (!alTruthy(xat21QuoteFormP(alHead(ps))))) {
			return xat21MsgPredBinder(alHead(p))
		} else if ((!(alTail(p) == nil)) &&
			(alTruthy(xat21RefineShapeP(alTail(p), ptys)) || (!(xat21NestedRefine(alTail(p), ptys) == nil)))) {
			return xat21MsgR1(alTail(p), ctx)
		} else {
			return xat21ParamsBad(alTail(ps), ptys, ctx)
		}
	}
}

// Names of a parameter list as a bound set.
func xat21ParamSet(ps any, acc any) any {
	if (!pairp(ps)) {
		return acc
	} else {
		return xat21ParamSet(alTail(ps), xat21EnvBindSet(acc, alHead(xat21Param(alHead(ps)))))
	}
}

// Rewrite a def-like form `(head name params [-> R] tail...)` (also trait signatures `(m params -> R ...)`, where
// `off` is 1 instead of 2): parameters, return type, the compiler's `quote` declaration check and a body scan.
func xat21RfDef(f any, off int64, ptys any, rs0 any) any {
	nm := nth(alWrap((off - 1)), f)
	ctx := xat21Lc(func() any { if pairp(nm) { return alHead(nm) }; return nm }())
	ps := nth(off, f)
	rest := xat21Drop(f, alWrap((off + 1)))
	rt := func() any { if (pairp(rest) && alTruthy(xat21Is(alHead(rest), "->")) && pairp(alTail(rest))) { return alHead(alTail(rest)) }; return nil }()
	rs := []any{
		alAt(rs0, 0),
		alAt(rs0, 1),
		func() any { if alTruthy(xat21PlistP(ps)) { return xat21ParamTypesMap(ps, map[any]any{}) }; return nil }(),
	}
	bound := xat21ParamSet(ps, map[any]any{})
	if (!alTruthy(xat21PlistP(ps))) {
		return alCons(true, alCons(f, rs))
	} else {
		return xat21LetOk(
			(pr(xat21RfParams(ps, ptys, bound, rs, ctx, nil)))(
				rr(
					func() any {
						if (pairp(rest) && alTruthy(xat21Is(alHead(rest), "->")) && pairp(alTail(rest))) {
							return xat21RfRet(
								alHead(alTail(rest)),
								ptys,
								bound,
								xat21RsWith(alTail(pr), "result", xat21Unrefine(rt)),
								ctx,
							)
						} else {
							return alCons(true, alCons(nil, alTail(pr)))
						}
					}(),
				),
			),
			func() any {
				bad := func() any { if (alTruthy(xat21DeclQuoteListP(ps)) || alTruthy(xat21DeclQuoteP(rt))) { return xat21MsgDeclQuote(ctx) }; return xat21RfScan([]any{rest}, ptys, ctx) }()
				rest2 := func() any { if (pairp(rest) && alTruthy(xat21Is(alHead(rest), "->")) && pairp(alTail(rest))) { return alCons(alSym("->"), alCons(alHead(rr), alTail(alTail(rest)))) }; return rest }()
				if (!(bad == nil)) {
					return alCons(nil, bad)
				} else {
					return alCons(true, alCons(xat21App(xat21Take(f, off, nil), alCons(alHead(pr), rest2)), alTail(rr)))
				}
			}(),
		)
	}
}

// Rename the predicates of a refinement-shaped type in a declaration (aliases, fields), keeping its binder.
func xat21RfDeclTy(ty any, ptys any, rs any, ctx string) any {
	if (!(alTruthy(xat21RefineShapeP(ty, ptys)))) {
		return alCons(true, alCons(ty, rs))
	} else if alTruthy(xat21PredBinderBadP(alHead(alTail(ty)))) {
		return alCons(nil, xat21MsgPredBinder(alHead(alTail(ty))))
	} else {
		return xat21LetOk(
			(r(xat21RpList(alTail(alTail(ty)), map[any]any{}, rs, ctx, nil)))(),
			alCons(true, alCons(alCons(alHead(ty), alCons(alHead(alTail(ty)), alHead(r))), alTail(r))),
		)
	}
}

// Rename field refinements of a struct field list or a data variant's fields.
func xat21RfFields(fs any, ptys any, rs any, ctx string, acc any) any {
	if (!pairp(fs)) {
		return alCons(true, alCons(xat21App(reverse(acc), fs), rs))
	} else if (pairp(alHead(fs)) && (xat21Plen(alHead(fs)) == 2)) {
		return xat21LetOk(
			(r(xat21RfDeclTy(alHead(alTail(alHead(fs))), ptys, rs, ctx)))(),
			xat21RfFields(
				alTail(fs),
				ptys,
				alTail(r),
				ctx,
				alCons([]any{alHead(alHead(fs)), alHead(r)}, acc),
			),
		)
	} else {
		return xat21RfFields(alTail(fs), ptys, rs, ctx, alCons(alHead(fs), acc))
	}
}

// Rename field refinements of every data variant.
func xat21RfVariants(vs any, ptys any, rs any, ctx string, acc any) any {
	if (!pairp(vs)) {
		return alCons(true, alCons(xat21App(reverse(acc), vs), rs))
	} else if (pairp(alHead(vs)) && alTruthy(xat21NameP(alHead(alHead(vs))))) {
		return xat21LetOk(
			(r(xat21RfFields(alTail(alHead(vs)), ptys, rs, ctx, nil)))(),
			xat21RfVariants(
				alTail(vs),
				ptys,
				alTail(r),
				ctx,
				alCons(alCons(alHead(alHead(vs)), alHead(r)), acc),
			),
		)
	} else {
		return xat21RfVariants(alTail(vs), ptys, rs, ctx, alCons(alHead(vs), acc))
	}
}

// Rewrite trait or impl items: defs, and (traits) method signatures.
func xat21RfItems(its any, ptys any, rs any, sigOk any, acc any) any {
	if (!pairp(its)) {
		return alCons(true, alCons(xat21App(reverse(acc), its), rs))
	} else if (pairp(alHead(its)) &&
		alTruthy(xat21DefHeadP(alHead(alHead(its)))) &&
		(xat21Plen(alHead(its)) >= 3)) {
		return xat21LetOk(
			(r(xat21RfDef(alHead(its), 2, ptys, rs)))(),
			xat21RfItems(alTail(its), ptys, alTail(r), sigOk, alCons(alHead(r), acc)),
		)
	} else if (alTruthy(sigOk) &&
		pairp(alHead(its)) &&
		alTruthy(xat21NameP(alHead(alHead(its)))) &&
		pairp(alTail(alHead(its))) &&
		alTruthy(xat21PlistP(alHead(alTail(alHead(its))))) &&
		(!(alTruthy(stringEqAt(xat21Lc(alHead(alHead(its))), 0, ":"))))) {
		return xat21LetOk(
			(r(xat21RfDef(alHead(its), 1, ptys, rs)))(),
			xat21RfItems(alTail(its), ptys, alTail(r), sigOk, alCons(alHead(r), acc)),
		)
	} else {
		return xat21RfItems(alTail(its), ptys, rs, sigOk, alCons(alHead(its), acc))
	}
}

// Rewrite one top-level or module form.
func xat21RfForm(f any, ptys any, rs any) any {
	if (!(pairp(f) && alTruthy(xat21PlistP(f)) && alTruthy(xat21NameP(alHead(f))) && pairp(alTail(f)))) {
		return alCons(true, alCons(f, rs))
	} else if alTruthy(xat21Is(alHead(f), "module")) {
		return xat21LetOk(
			(r(xat21RfForms(alTail(alTail(f)), ptys, rs, nil)))(),
			alCons(true, alCons(alCons(alHead(f), alCons(alHead(alTail(f)), alHead(r))), alTail(r))),
		)
	} else if (alTruthy(xat21DefHeadP(alHead(f))) && (xat21Plen(f) >= 3)) {
		return xat21RfDef(f, 2, ptys, rs)
	} else if alTruthy(xat21Is(alHead(f), "trait")) {
		return xat21LetOk(
			(r(xat21RfItems(alTail(alTail(f)), ptys, rs, true, nil)))(),
			alCons(true, alCons(alCons(alHead(f), alCons(alHead(alTail(f)), alHead(r))), alTail(r))),
		)
	} else if alTruthy(xat21Is(alHead(f), "impl")) {
		return xat21LetOk(
			(r(xat21RfItems(alTail(f), ptys, rs, nil, nil)))(),
			alCons(true, alCons(alCons(alHead(f), alHead(r)), alTail(r))),
		)
	} else if (alTruthy(xat21Is(alHead(f), "type")) && (xat21Plen(f) == 3)) {
		return xat21LetOk(
			(r(
				xat21RfDeclTy(
					nth(2, f),
					ptys,
					rs,
					alCat("type ", xat21Lc(func() any { if pairp(nth(1, f)) { return alHead(nth(1, f)) }; return nth(1, f) }())),
				),
			))(),
			alCons(true, alCons([]any{alHead(f), nth(1, f), alHead(r)}, alTail(r))),
		)
	} else if (alTruthy(xat21Is(alHead(f), "struct")) || alTruthy(xat21Is(alHead(f), "defstruct"))) {
		return xat21LetOk(
			(r(xat21RfFields(alTail(alTail(f)), ptys, rs, "struct", nil)))(),
			alCons(true, alCons(alCons(alHead(f), alCons(alHead(alTail(f)), alHead(r))), alTail(r))),
		)
	} else if alTruthy(xat21Is(alHead(f), "data")) {
		return xat21LetOk(
			(r(xat21RfVariants(alTail(alTail(f)), ptys, rs, "data", nil)))(),
			alCons(true, alCons(alCons(alHead(f), alCons(alHead(alTail(f)), alHead(r))), alTail(r))),
		)
	} else {
		bad := xat21RfScan([]any{f}, ptys, "top-level")
		if (bad == nil) {
			return alCons(true, alCons(f, rs))
		} else {
			return alCons(nil, bad)
		}
	}
}

// Rewrite a form list.
func xat21RfForms(fs any, ptys any, rs any, acc any) any {
	if (!pairp(fs)) {
		return alCons(true, alCons(reverse(acc), rs))
	} else {
		return xat21LetOk(
			(r(xat21RfForm(alHead(fs), ptys, rs)))(),
			xat21RfForms(alTail(fs), ptys, alTail(r), alCons(alHead(r), acc)),
		)
	}
}

// Refinement front end over a raw program (modules included): `(cons t forms)` or `(cons nil diagnostic)`.
func xat21RefineDesugar(forms any) any {
	return xat21LetOk(
		(r(xat21RfForms(forms, xat21ParamTypes(forms, map[any]any{}), []any{xat21Syms(forms), 0, nil}, nil)))(),
		alCons(true, alHead(r)),
	)
}

// `alien-verify` entry for Sections 5.4 and 5.5.
func xanT21RefineDesugar(forms any) any {
	return xat21RefineDesugar(forms)
}

// `alien-verify` delegation target of the binder-only free-name checks (Section 5.5 rule 1).
func xanT21PredFree(preds any, binder any) any {
	return xat21PredFreeBad(preds, []any{binder})
}

// True when a lambda argument is a parameter whose own declared type is exactly the lambda parameter's type, so
// the parameter guard already established the kind test.
func xat21GuardedP(a any, ty any, pts any) bool {
	return (alTruthy(xat21NameP(a)) &&
		(!(pts == nil)) &&
		alHas(pts, xat21Lc(a)) &&
		alTruthy(xat21NameP(ty)) &&
		alEqual(alGet(pts, xat21Lc(a)), xat21Lc(ty)))
}

// Parameter type map of a parameter list, for `xat21-guarded-p` (a return predicate adds `result` separately).
func xat21ParamTypesMap(ps any, acc any) any {
	if (!pairp(ps)) {
		return acc
	} else {
		p := xat21Param(alHead(ps))
		return xat21ParamTypesMap(
			alTail(ps),
			func() any { if (alTruthy(xat21NameP(alHead(p))) && alTruthy(xat21NameP(alTail(p)))) { return alPut(acc, xat21Lc(alHead(p)), xat21Lc(alTail(p))) }; return acc }(),
		)
	}
}

// Closed-world dyn and refinement programs that must verify: `(vec name source)`.
func xat21StGood() any {
	return []any{
		[]any{
			"t21_d4_variance_ok",
			"(trait (Source s !e) (read-key ((x s) (k str)) -> i64 !e)) (struct Mem (v i64)) (struct Disk (v i64)) (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 1)) (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0))) (def run ((d (dyn Source))) -> i64 (ensures (>= result 1)) (read-key d \"k\")) (def io-shell ((d Disk)) -> i64 !fs (progn (read-key (pack-dyn (Source !fs) d) \"k\") 0)) (def main () -> i64 (run (pack-dyn Source (make-Mem 1))))",
		},
		[]any{
			"t21_eff_refined_ret",
			"(trait (Source s !e) (read-key ((x s)) -> i64 !e)) (struct Mem (v i64)) (impl (Source Mem) (def read-key ((x Mem)) -> i64 2)) (def run ((d (dyn Source))) -> (i64 (>= result 1)) (read-key d)) (def main () -> i64 (run (pack-dyn Source (make-Mem 1))))",
		},
		[]any{
			"t21_pos_assoc",
			"(trait (Seq c) (:type Elem) (first ((x c)) -> (Elem c))) (struct Nums (n i64)) (struct Ones (n i64)) (impl (Seq Nums) (:type Elem i64) (def first ((x Nums)) -> i64 5)) (impl (Seq Ones) (:type Elem i64) (def first ((x Ones)) -> i64 1)) (def head2 ((d (dyn (Seq (= (Elem) i64))))) -> (i64 (>= result 1)) (first d)) (def main () -> i64 (+ (head2 (pack-dyn (Seq (= (Elem) i64)) (make-Nums 4))) (head2 (pack-dyn (Seq (= (Elem) i64)) (make-Ones 4)))))",
		},
		[]any{
			"t21_dyn_closed_ok",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))",
		},
		[]any{
			"t21_pos_dead_pack",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
		},
		[]any{
			"t21_pos_default",
			"(trait (Greet s) (who ((x s)) -> i64) (def hello ((x s)) -> i64 (if (> (who x) 1) 12 11))) (struct P (n i64)) (struct Q (n i64)) (impl (Greet P) (def who ((x P)) -> i64 1)) (impl (Greet Q) (def who ((x Q)) -> i64 2) (def hello ((x Q)) -> i64 30)) (def hi ((g (dyn Greet))) -> (i64 (>= result 11)) (hello g)) (def main () -> i64 (hi (pack-dyn Greet (make-Q 1)))) (def dead () -> i64 (hi (pack-dyn Greet (make-P 1))))",
		},
		[]any{
			"t21_pos_generic_pack",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def (wrap a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (wrap (make-One 3))))",
		},
		[]any{
			"t21_pos_module",
			"(module a (export Get get-val Pt make-Pt) (trait (Get s) (get-val ((x s)) -> i64)) (struct Pt (v i64)) (impl (Get Pt) (def get-val ((x Pt)) -> i64 1))) (module b (export Pt make-Pt) (import a :as aa) (struct Pt (v i64)) (impl (aa/Get Pt) (def get-val ((x Pt)) -> i64 2))) (import a) (import b :as bb) (def run ((d (dyn a/Get))) -> (i64 (>= result 1)) (a/get-val d)) (def main () -> i64 (+ (run (pack-dyn a/Get (a/make-Pt 1))) (run (pack-dyn a/Get (bb/make-Pt 1)))))",
		},
		[]any{
			"t21_pos_offset",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 (if (> (One-v x) 0) 1 0))) (impl (Get Two) (def get-val ((x Two)) -> i64 (if (> (Two-v x) 0) 1 0))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d)) (def main () -> (list i64) (list (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))",
		},
		[]any{
			"t21_pos_super",
			"(trait (Named s) (nm ((x s)) -> i64)) (trait (Shape s) :super (Named s) (area ((x s)) -> i64)) (struct Sq (w i64)) (struct Ci (r i64)) (impl (Named Sq) (def nm ((x Sq)) -> i64 1)) (impl (Named Ci) (def nm ((x Ci)) -> i64 2)) (impl (Shape Sq) (def area ((x Sq)) -> i64 4)) (impl (Shape Ci) (def area ((x Ci)) -> i64 3)) (def show ((d (dyn Shape))) -> (i64 (>= result 4)) (+ (nm d) (area d))) (def main () -> i64 (+ (show (pack-dyn Shape (make-Sq 4))) (show (pack-dyn Shape (make-Ci 1)))))",
		},
		[]any{
			"t21_rf_pos_beta_let_arg",
			"(def f ((x i64 (funcall (lambda (q) (> q 0)) (let ((y x)) (+ y 1))))) -> (i64 (>= result 0)) x)",
		},
		[]any{
			"t21_rf_pos_capture",
			"(type Small (i64 x (let ((y 5)) (< x y)))) (def f ((y Small)) -> (i64 (< result 5)) y)",
		},
		[]any{
			"t21_rf_pos_inline",
			"(def half ((x (i64 p (and (> p 0) (< p 1000))))) -> (i64 r (>= r 0)) (/ x 2))",
		},
		[]any{
			"t21_rf_pos_lambda",
			"(def g ((x i64 (funcall (lambda (q) (> q 0)) x))) -> (i64 (> result 0)) x)",
		},
		[]any{
			"t21_rf_pos_lambda_typed",
			"(def g ((x i64 (funcall (lambda ((q i64)) (> q 0)) x))) -> (i64 (> result 0)) x)",
		},
		[]any{
			"t21_rf_pos_let_alias",
			"(type Pos (i64 x (let ((y (- x 1))) (>= y 0)))) (def f ((a Pos)) -> (i64 (> result 0)) a)",
		},
		[]any{
			"t21_rf_pos_mod_param_type",
			"(module m (export MyPair make-MyPair MyPair-a) (struct (MyPair a b) (a a) (b b))) (import m) (struct Foo (v i64)) (def f ((p (m/MyPair Foo (list i64)))) -> (i64 (>= result 0)) 1)",
		},
		[]any{
			"t21_rf_pos_params",
			"(def sub2 ((a (i64 q (and (> q 0) (< q 1000)))) (b (i64 p (and (< p a) (> p 0))))) -> (i64 r (> r 0)) (- a b))",
		},
		[]any{
			"t21_pos_cross_dyn",
			"(trait (Get a) (get-val ((x a)) -> i64 (ensures (>= result 1)))) (trait (Use a) (use-it ((x a) (g (dyn Get))) -> i64 (ensures (>= result 1)))) (struct One (v i64)) (struct U1 (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Use U1) (def use-it ((x U1) (g (dyn Get))) -> i64 (get-val g))) (def run ((u (dyn Use)) (g (dyn Get))) -> (i64 (>= result 1)) (use-it u g)) (def main () -> i64 (run (pack-dyn Use (make-U1 0)) (pack-dyn Get (make-One 1))))",
		},
		[]any{
			"t21_pos_match_ctor_pack",
			"(trait (Get a) (get-val ((x a)) -> i64)) (data Opt (Non) (Som (v i64))) (impl (Get Opt) (def get-val ((x Opt)) -> i64 (match x ((Som v) 1) (Non 0)))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d)) (def f ((o Opt)) -> i64 (match o ((Som v) (run (pack-dyn Get (Som 1)))) (Non 0))) (def main () -> i64 (f (Som 1)))",
		},
		[]any{
			"t21_rf_pos_callhead_let",
			"(def f ((x (i64 let (let ((y let)) (> y 0))))) -> (i64 (> result 0)) x)",
		},
		[]any{
			"t21_rf_pos_callhead_if",
			"(def f ((x (i64 if (if (> if 0) t nil)))) -> (i64 (> result 0)) x)",
		},
		[]any{
			"t21_rf_pos_quote_param",
			"(def f ((quote i64)) -> (i64 (> result 0)) (requires (> quote 0)) quote)",
		},
		[]any{
			"t21_rf_pos_quote_param_inline",
			"(def f ((quote (i64 v (> v 0)))) -> (i64 (> result 0)) quote)",
		},
	}
}

// Kernel negatives `(vec name source spec witness)`: the false contract must be refuted at theorem `spec`; a
// non-nil `witness` is a Lean proposition (the claim's negation on a concrete packed value) proved by `decide`.
func xat21StRefuted() any {
	return []any{
		[]any{
			"t21_neg_alias_pred_pack",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (type Sneaky (i64 x (> (run (pack-dyn Get (make-Two 0))) x))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
			"run_spec",
			"¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
		},
		[]any{
			"t21_neg_assoc_palias",
			"(type (Id a) a) (trait (Seq c) (:type Elem) (first ((x c)) -> (Elem c))) (struct One (v i64)) (struct Two (v i64)) (impl (Seq One) (:type Elem i64) (def first ((x One)) -> i64 1)) (impl (Seq Two) (:type Elem (Id i64)) (def first ((x Two)) -> (Id i64) 2)) (def run ((d (dyn (Seq (= (Elem) i64))))) -> (i64 (= result 1)) (first d)) (def main () -> i64 (+ (run (pack-dyn (Seq (= (Elem) i64)) (make-One 0))) (run (pack-dyn (Seq (= (Elem) i64)) (make-Two 0)))))",
			"run_spec",
			nil,
		},
		[]any{
			"t21_neg_dyn_const",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))",
			"run_spec",
			"¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
		},
		[]any{
			"t21_neg_eff_refined_ret",
			"(trait (Source s !e) (read-key ((x s)) -> i64 !e)) (struct Mem (v i64)) (impl (Source Mem) (def read-key ((x Mem)) -> i64 2)) (def run ((d (dyn Source))) -> (i64 (>= result 3)) (read-key d)) (def main () -> i64 (run (pack-dyn Source (make-Mem 1))))",
			"run_spec",
			"¬ (run_typed (XaDynSource.__xa_dync_source__mem (Mem.mk 1)) ≥ 3)",
		},
		[]any{
			"t21_neg_dyn_dead_pack",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def dead () -> i64 (run (pack-dyn Get (make-Two 0)))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
			"run_spec",
			"¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
		},
		[]any{
			"t21_neg_default",
			"(trait (Greet s) (who ((x s)) -> i64) (def hello ((x s)) -> i64 (if (> (who x) 1) 12 11))) (struct P (n i64)) (struct Q (n i64)) (impl (Greet P) (def who ((x P)) -> i64 1)) (impl (Greet Q) (def who ((x Q)) -> i64 2) (def hello ((x Q)) -> i64 30)) (def hi ((g (dyn Greet))) -> (i64 (<= result 20)) (hello g)) (def main () -> i64 (hi (pack-dyn Greet (make-Q 1)))) (def dead () -> i64 (hi (pack-dyn Greet (make-P 1))))",
			"hi_spec",
			"¬ (hi_typed (XaDynGreet.__xa_dync_greet__q (Q.mk 1)) ≤ 20)",
		},
		[]any{
			"t21_neg_dyn_default_method_pack",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (trait (Mk a) (mk ((x a)) -> i64) (def mk2 ((x a)) -> i64 (get-val (pack-dyn Get (make-Two 0))))) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (Mk One) (def mk ((x One)) -> i64 0)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
			"run_spec",
			"¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
		},
		[]any{
			"t21_neg_dyn_generic_pack",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def (wrap a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (wrap (make-One 3))))",
			"run_spec",
			"¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
		},
		[]any{
			"t21_neg_dyn_impl_body_pack",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (trait (Mk a) (mk ((x a)) -> i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (Mk One) (def mk ((x One)) -> i64 (get-val (pack-dyn Get (make-Two 0))))) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
			"run_spec",
			"¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
		},
		[]any{
			"t21_neg_module",
			"(module a (export Get get-val Pt make-Pt) (trait (Get s) (get-val ((x s)) -> i64)) (struct Pt (v i64)) (impl (Get Pt) (def get-val ((x Pt)) -> i64 1))) (module b (export Pt make-Pt) (import a :as aa) (struct Pt (v i64)) (impl (aa/Get Pt) (def get-val ((x Pt)) -> i64 2))) (import a) (import b :as bb) (def run ((d (dyn a/Get))) -> (i64 (= result 1)) (a/get-val d)) (def main () -> i64 (+ (run (pack-dyn a/Get (a/make-Pt 1))) (run (pack-dyn a/Get (bb/make-Pt 1)))))",
			"run_spec",
			nil,
		},
		[]any{
			"t21_neg_dyn_offset",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 (if (> (One-v x) 0) 1 0))) (impl (Get Two) (def get-val ((x Two)) -> i64 (if (> (Two-v x) 0) 1 -1))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d)) (def main () -> (list i64) (list (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))",
			"run_spec",
			"¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) ≥ 0)",
		},
		[]any{
			"t21_neg_shadow_lambda",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def hide ((x One)) -> i64 !io (funcall (lambda ((x Two)) -> i64 (run (pack-dyn Get x))) (make-Two 0))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
			"run_spec",
			"¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
		},
		[]any{
			"t21_neg_dyn_shadow_let",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def hide ((x One)) -> i64 (let ((x (make-Two 0))) (run (pack-dyn Get x)))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
			"run_spec",
			"¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
		},
		[]any{
			"t21_neg_shadow_letstar",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def hide ((y i64)) -> i64 (let* ((x (make-One 1)) (x (make-Two 1))) (run (pack-dyn Get x)))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
			"run_spec",
			"¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
		},
		[]any{
			"t21_neg_super",
			"(trait (Named s) (nm ((x s)) -> i64)) (trait (Shape s) :super (Named s) (area ((x s)) -> i64)) (struct Sq (w i64)) (struct Ci (r i64)) (impl (Named Sq) (def nm ((x Sq)) -> i64 1)) (impl (Named Ci) (def nm ((x Ci)) -> i64 2)) (impl (Shape Sq) (def area ((x Sq)) -> i64 4)) (impl (Shape Ci) (def area ((x Ci)) -> i64 3)) (def show ((d (dyn Shape))) -> (i64 (= result 6)) (+ (nm d) (area d))) (def main () -> i64 (+ (show (pack-dyn Shape (make-Sq 4))) (show (pack-dyn Shape (make-Ci 1)))))",
			"show_v_spec",
			"¬ (show_v_typed (XaDynShape.__xa_dync_shape__sq (Sq.mk 4)) = 6)",
		},
		[]any{
			"t21_neg_dyn_two_values",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d1 (dyn Get)) (d2 (dyn Get))) -> (i64 (= result 0)) (- (get-val d1) (get-val d2))) (def main () -> i64 (run (pack-dyn Get (make-One 3)) (pack-dyn Get (make-Two 0))))",
			"run_spec",
			"¬ (run_typed (XaDynGet.__xa_dync_get__one (One.mk 0)) (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 0)",
		},
		[]any{
			"t21_neg_refine_capture",
			"(type Small (i64 x (let ((y 5)) (< x y)))) (def f ((y Small)) -> (i64 (> result 100)) y)",
			"f_spec",
			"¬ (f_typed 0 (by decide) > 100)",
		},
		[]any{
			"t21_rf_neg_inline",
			"(def half ((x (i64 p (and (> p 0) (< p 1000))))) -> (i64 r (>= r 10)) (/ x 2))",
			"half_spec",
			"¬ (half_typed 1 (by decide) ≥ 10)",
		},
		[]any{
			"t21_rf_neg_lambda",
			"(def g ((x i64 (funcall (lambda (q) (> q 0)) x))) -> (i64 (> result 1)) x)",
			"g_spec",
			"¬ (g_typed 1 (by decide) > 1)",
		},
		[]any{
			"t21_rf_neg_lambda_typed",
			"(def g ((x i64 (funcall (lambda ((q i64)) (> q 0)) x))) -> (i64 (> result 1)) x)",
			"g_spec",
			"¬ (g_typed 1 (by decide) > 1)",
		},
		[]any{
			"t21_rf_neg_let_alias",
			"(type Pos (i64 x (let ((y (- x 1))) (>= y 0)))) (def f ((a Pos)) -> (i64 (> result 1)) a)",
			"f_spec",
			"¬ (f_typed 1 (by decide) > 1)",
		},
		[]any{
			"t21_neg_default_self_dyn",
			"(trait (Get a) (get-val ((x a)) -> i64) (def as-dyn ((x a)) -> (dyn Get) (pack-dyn Get x))) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (as-dyn (make-One 1))))",
			"run_spec",
			"¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
		},
		[]any{
			"t21_neg_bind_typed_shadow",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def f ((a One)) -> i64 (bind ((a Two) (n i64)) (values (make-Two 0) 0) (run (pack-dyn Get a)))) (def main () -> i64 (+ (run (pack-dyn Get (make-One 1))) (f (make-One 1))))",
			"run_spec",
			"¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)",
		},
	}
}

// Fail-closed programs `(vec name source expected-substring)` (D1 to D9, R1 to R3, reserved binders, free names).
func xat21StBad() any {
	return []any{
		[]any{
			"t21_d1_match_shadow",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (data Opt (Non) (Som (v Two))) (def hide ((o Opt) (x One)) -> i64 (match o ((Som x) (run (pack-dyn Get x))) (_ 0))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
			"cannot determine the concrete type",
		},
		[]any{
			"t21_d1_untyped",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def mk (x) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
			"Unmodelled dyn pack site: cannot determine the concrete type packed at (pack-dyn get ...) in defun mk",
		},
		[]any{
			"t21_d2_generic_struct",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct (Bx a) (v a)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (a :where (Get a)) (Get (Bx a)) (def get-val ((x (Bx a))) -> i64 (get-val (Bx-v x)))) (def (mk a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get (make-Bx x))) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
			"leaves type parameter a unresolved within the instance budget",
		},
		[]any{
			"t21_d2_pimpl_tparam",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct (Bx a) (v a)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (a :where (Get a)) (Get (Bx a)) (def get-val ((x (Bx a))) -> i64 (get-val (Bx-v x)))) (def (wrap a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (wrap (make-One 3))))",
			"leaves type parameter a unresolved within the instance budget",
		},
		[]any{
			"t21_d3_nopack",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d))",
			"Unmodelled dyn value: (dyn get) has no pack site in the verified program (needed by defun run)",
		},
		[]any{
			"t21_d4_impure",
			"(trait (Source s !e) (read-key ((x s) (k str)) -> i64 !e)) (struct Mem (v i64)) (struct Disk (v i64)) (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 1)) (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0))) (def run ((d (dyn (Source !fs)))) -> i64 !fs (read-key d \"k\")) (def pure-run ((d (dyn (Source !fs)))) -> (i64 (>= result 0)) 0) (def main () -> i64 !fs (+ (run (pack-dyn (Source !fs) (make-Disk 1))) (run (pack-dyn (Source !fs) (make-Mem 1)))))",
			"Unmodelled dyn value: (dyn source) packs disk, whose method read-key is impure",
		},
		[]any{
			"t21_d4_nested_effect_list",
			"(trait (Tag s) (tag ((x s)) -> i64)) (trait (Source s !e) :super (Tag s) (read-key ((x s) (k str)) -> i64 !e)) (struct Mem (v i64)) (struct Disk (v i64)) (impl (Tag Mem) (def tag ((x Mem)) -> i64 1)) (impl (Tag Disk) (def tag ((x Disk)) -> i64 2)) (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 1)) (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 2))) (def run ((d (dyn (Source ((!fs)))))) -> (i64 (= result 1)) (tag d)) (def main () -> i64 !io (+ (run (pack-dyn (Source ((!fs))) (make-Mem 1))) (run (pack-dyn (Source ((!fs))) (make-Disk 1)))))",
			"Unmodelled dyn value: (dyn source) packs disk, whose method read-key is impure",
		},
		[]any{
			"t21_d5_any_field",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct ABox (f any)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get ABox) (def get-val ((x ABox)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-ABox 1)))))",
			"which contains a any value",
		},
		[]any{
			"t21_d5_fn_field",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct FBox (f (fn (i64) i64))) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get FBox) (def get-val ((x FBox)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-FBox (lambda ((v i64)) -> i64 v))))))",
			"Unmodelled dyn value: (dyn get) packs fbox, which contains a fn value",
		},
		[]any{
			"t21_d6_exported",
			"(module a (export Get get-val Pt make-Pt) (trait (Get s) (get-val ((x s)) -> i64)) (struct Pt (v i64)) (impl (Get Pt) (def get-val ((x Pt)) -> i64 1))) (import a) (def run ((d (dyn a/Get))) -> (i64 (>= result 1)) (a/get-val d)) (def lib-use () -> i64 (run (pack-dyn a/Get (a/make-Pt 1))))",
			"is exported and the verified input is not a whole program, so its pack sites are not closed",
		},
		[]any{
			"t21_d7_meta",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (__xa_impl_meta \"other_unit\" get three) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
			"Unmodelled dyn value: (dyn get) may be packed by precompiled unit",
		},
		[]any{
			"t21_d8_rec",
			"(trait (Get a) (get-val ((x a) (n i64)) -> i64)) (struct One (v i64)) (def walk ((n i64)) -> i64 (if (<= n 0) 0 (get-val (pack-dyn Get (make-One 1)) (- n 1)))) (impl (Get One) (def get-val ((x One) (n i64)) -> i64 (walk n))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d 3)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
			"Unmodelled dyn recursion: walk reaches itself through (dyn get) with no termination measure",
		},
		[]any{
			"t21_d9_budget",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (+ (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d))) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 3)))))",
			"exceeds the closed-world budget (512 cases)",
		},
		[]any{
			"t21_thread_bad_pack_dyn",
			"(def f ((x i64)) -> i64 (ensures (= result x)) (->> x (pack-dyn Foo)))",
			"Invalid ->> step:",
		},
		[]any{
			"t21_thread_bad_if_some",
			"(def f ((x (? i64))) -> i64 (->> x (if-some (v 1) v)))",
			"Invalid ->> step:",
		},
		[]any{
			"t21_law_dyn",
			"(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (law lget ((d (dyn Get))) (get-val d) (get-val d)) (def bad ((d (dyn Get))) -> i64 0) (def main () -> i64 (bad (pack-dyn Get (make-One 3))))",
			"(dyn get) in law lget",
		},
		[]any{"t21_rf_free", "(def f ((x (i64 p (> p z)))) -> i64 x)", "uses the free name 'z'"},
		[]any{
			"t21_rf_r1_container",
			"(def f ((xs (list (i64 p (> p 0))))) -> i64 0)",
			"Unmodelled refinement: inline refinement type",
		},
		[]any{
			"t21_rf_r1_let",
			"(def f ((x i64)) -> i64 (let (((y (i64 p (> p 0))) x)) y))",
			"Unmodelled refinement: inline refinement type",
		},
		[]any{
			"t21_rf_r2",
			"(def f ((x i64 (let ((g (lambda (q) q))) (> x 0)))) -> i64 x)",
			"a lambda is supported only as (funcall (lambda ...) args)",
		},
		[]any{
			"t21_rf_r3",
			"(def f ((x i64 (let ((y 1)) (setq y 2) (> x y)))) -> i64 x)",
			"setq is not a pure modelled operation",
		},
		[]any{
			"t21_rf_r3_if_some",
			"(def f ((o (? i64)) (x (i64 b (if-some (x o) (< b x) t)))) -> (i64 (= result 0)) (if (null o) 0 1))",
			"if-some is not a pure modelled operation",
		},
		[]any{
			"t21_rf_r3_when_some_let",
			"(def g ((o (? i64)) (x i64 (let ((y 100)) (or (null o) (when-some (y o) (< x y)))))) -> (i64 (< result 100)) (if (null o) 0 x))",
			"when-some is not a pure modelled operation",
		},
		[]any{
			"t21_rf_r3_if_match",
			"(data Opt (Som (v i64)) (Non)) (def f ((o Opt) (x (i64 b (if-match (Som x) o (< b x) t)))) -> (i64 (= result 0)) (match o ((Som v) 1) (_ 0)))",
			"if-match is not a pure modelled operation",
		},
		[]any{
			"t21_rf_reserved",
			"(def f ((x i64)) -> i64 (let ((__xa_q x)) __xa_q))",
			"Invalid binder __xa_q: the __xa_ prefix is reserved",
		},
		[]any{
			"t21_rf_reserved_inline",
			"(def f ((x (i64 __xa_p (> __xa_p 0)))) -> i64 x)",
			"Invalid binder __xa_p: the __xa_ prefix is reserved",
		},
		[]any{
			"t21_rf_reserved_type",
			"(type Bad (i64 __xa_v (> __xa_v 0))) (def f ((x Bad)) -> i64 x)",
			"Invalid binder __xa_v: the __xa_ prefix is reserved",
		},
		[]any{
			"t21_rf_reserved_match",
			"(data Opt (Non) (Som (v i64))) (def f ((o Opt)) -> i64 (match o ((Som __xa_v) __xa_v) (_ 0)))",
			"Invalid binder __xa_v: the __xa_ prefix is reserved",
		},
		[]any{
			"t21_rf_dup_let",
			"(def f ((x i64 (let ((y x) (y 5)) (> y 0)))) -> i64 x)",
			"Duplicate binding y in let",
		},
		[]any{
			"t21_rf_dup_lambda",
			"(def f ((x i64 (funcall (lambda (q q) (> q 0)) x 5))) -> i64 x)",
			"Duplicate parameter q in lambda",
		},
		[]any{
			"t21_rf_free_cond",
			"(def f ((x (i64 p (cond (z (> p 0)) (t (> p 1)))))) -> i64 x)",
			"uses the free name 'z'",
		},
		[]any{
			"t21_rf_quote_binder",
			"(def f ((x (i64 quote (> quote 0)))) -> (i64 (> result 0)) x)",
			"Invalid binder quote: the compiler cannot bind the name of the quote form",
		},
		[]any{
			"t21_rf_quote_let",
			"(def f ((x (i64 p (let ((QUOTE (> p 0))) quote)))) -> (i64 (> result 0)) x)",
			"Invalid binder quote: the compiler cannot bind the name of the quote form",
		},
		[]any{
			"t21_rf_quote_ret",
			"(def f ((x i64)) -> (i64 quote (> quote 0)) (if (> x 0) x 1))",
			"Invalid binder quote: the compiler cannot bind the name of the quote form",
		},
		[]any{
			"t21_rf_quote_lambda",
			"(def f ((x (i64 p (funcall (lambda (quote) (> quote 0)) p)))) -> (i64 (> result 0)) x)",
			"Invalid binder quote: the compiler cannot bind the name of the quote form",
		},
		xat21StQbind(
			"t21_rf_quote_requires_let",
			"(def f ((x i64)) -> (i64 (> result 0)) (requires (let ((quote (> x 0))) quote)) x)",
		),
		xat21StQbind(
			"t21_rf_quote_requires_let_uc",
			"(def f ((x i64)) -> (i64 (> result 0)) (requires (let ((QUOTE (> x 0))) quote)) x)",
		),
		xat21StQbind(
			"t21_rf_quote_ensures_let",
			"(def f ((x i64)) -> i64 (ensures (let ((quote (> result 0))) quote)) (if (> x 0) x 1))",
		),
		xat21StQbind(
			"t21_rf_quote_ensures_letstar",
			"(def f ((x i64)) -> i64 (ensures (let* ((a (> result 0)) (quote a)) quote)) (if (> x 0) x 1))",
		),
		xat21StQbind(
			"t21_rf_quote_decreases_let",
			"(def f ((n i64)) -> i64 (requires (>= n 0)) (decreases (let ((quote n)) quote)) (if (= n 0) 0 (f (- n 1))))",
		),
		xat21StQbind(
			"t21_rf_quote_body_let",
			"(def f ((x i64)) -> (i64 (> result 0)) (let ((quote 1)) (if (> x 0) x quote)))",
		),
		xat21StQbind(
			"t21_rf_quote_body_letstar",
			"(def f ((x i64)) -> (i64 (> result 0)) (let* ((quote 1)) (if (> x 0) x quote)))",
		),
		xat21StQbind(
			"t21_rf_quote_body_parlet",
			"(def f ((x i64)) -> (i64 (> result 0)) (par-let ((quote 1)) (if (> x 0) x quote)))",
		),
		xat21StQbind(
			"t21_rf_quote_body_typed_let",
			"(def f ((x i64)) -> (i64 (> result 0)) (let (((quote i64) 1)) (if (> x 0) x quote)))",
		),
		xat21StQbind(
			"t21_rf_quote_param_binder",
			"(def f ((quote i64 (> quote 0))) -> (i64 (> result 0)) quote)",
		),
		xat21StQbind(
			"t21_rf_quote_param_binder_uc",
			"(def f ((QUOTE i64 (> quote 0))) -> (i64 (> result 0)) quote)",
		),
		xat21StQbind(
			"t21_rf_quote_mv_let",
			"(def f ((x i64)) -> (i64 (> result 0)) (mv-let (quote b) (values 1 2) (if (> x 0) x quote)))",
		),
		xat21StQbind(
			"t21_rf_quote_bind",
			"(def f ((x i64)) -> (i64 (> result 0)) (bind (quote b) (values 1 2) (if (> x 0) x quote)))",
		),
		xat21StQbind(
			"t21_rf_quote_match",
			"(data Opt (Non) (Som (v i64))) (def f ((o Opt)) -> (i64 (>= result 0)) (match o ((Som quote) (if (> quote 0) quote 0)) (_ 0)))",
		),
		[]any{
			"t21_rf_quote_sig_param_pred",
			"(def f ((quote i64) (y i64 (> y quote))) -> (i64 (> result 0)) (requires (> quote 0)) y)",
			"Invalid quote in the signature of f: the compiler refuses the quote symbol in a parameter or return type",
		},
		[]any{
			"t21_rf_quote_sig_inline_pred",
			"(def f ((quote i64) (y (i64 v (> v quote)))) -> (i64 (> result 0)) (requires (> quote 0)) y)",
			"Invalid quote in the signature of f: the compiler refuses the quote symbol in a parameter or return type",
		},
		[]any{
			"t21_rf_quote_sig_ret_pred",
			"(def f ((quote i64)) -> (i64 (>= result quote)) quote)",
			"Invalid quote in the signature of f: the compiler refuses the quote symbol in a parameter or return type",
		},
	}
}

// Fail-closed case `(vec name source text)` expecting the exact refused `quote` binder diagnostic.
func xat21StQbind(name string, src string) any {
	return []any{name, src, "Invalid binder quote: the compiler cannot bind the name of the quote form"}
}

