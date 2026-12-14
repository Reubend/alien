// [Alien pure view (go) | 237 fns, 0 structs | 0 effectful]
// effects: pmap=1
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
func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }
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

// Registry key of a declared trait record inside the struct/type metadata map.
func xaeTraitKey(nm string) AlSym {
	return alSym(alCat("__trait:", nm))
}

// Registry key mapping one trait method name back to the trait that declares it.
func xaeTraitMKey(nm string) AlSym {
	return alSym(alCat("__trait_m:", nm))
}

// Registry key of the method table of one (trait, concrete type) impl.
func xaeImplKey(tr string, ty string) AlSym {
	return alSym(alCat("__impl:", tr, ":", ty))
}

// Reads a registered trait record #(name tparam methods), or nil when no trait owns the name.
func xaeLookupTrait(nm string, smap any) any {
	return alGet(smap, xaeTraitKey(nm))
}

// Reads the trait that declares a method name, or nil when the symbol is not a trait method.
func xaeTraitOfMethod(nm string, smap any) any {
	return alGet(smap, xaeTraitMKey(nm))
}

// Global binding symbol holding one impl method's closure. The `__xae_b_` prefix is rejected in user source, so
// the binding is unforgeable, and keeping the closure in the binding map (not in the type registry) leaves the
// registry pure data that can cross an OS-thread actor snapshot.
func xaeImplFnSym(tr string, ty string, m string) AlSym {
	return alSym(alCat("__xae_b_impl:", tr, ":", ty, ":", m))
}

// Reads the method-name set of one impl, or nil when the type does not implement the trait.
func xaeLookupImpl(tr string, ty string, smap any) any {
	return alGet(smap, xaeImplKey(tr, ty))
}

// Finds one method record #(name params ret eff self-idx arity) of a trait by lowercase method name.
func xaeTraitMethodRec(ms any, nm string) any {
	if (!pairp(ms)) {
		return nil
	} else if alEqual(alAt(alHead(ms), 0), nm) {
		return alHead(ms)
	} else if alEqual(xaeBaseName(alAt(alHead(ms), 0)), xaeBaseName(nm)) {
		return alHead(ms)
	} else {
		return xaeTraitMethodRec(alTail(ms), nm)
	}
}

// Impl targets are the five primitive type names, the Wave-T11 numeric types int and num, and any struct or data
// type already declared.
func xaeImplTargetOkP(ty string, smap any) bool {
	return (alEqual(ty, "i64") ||
		alEqual(ty, "f64") ||
		alEqual(ty, "str") ||
		alEqual(ty, "sym") ||
		alEqual(ty, "bool") ||
		alEqual(ty, "int") ||
		alEqual(ty, "num") ||
		(!(alGet(smap, alSym(alCat("__stype:", ty))) == nil)) ||
		(!(alGet(smap, alSym(alCat("__dtype:", ty))) == nil)))
}

// Maps a struct tag symbol or ADT variant tag integer back to the declared type name used for impl lookup.
func xaeTraitTagTyname(tg any, smap any) string {
	if symbolp(tg) {
		s := stringDowncase(alStr(tg))
		if ((alLen(s) > 9) && alEqual(alSub(s, 0, 9), "__struct_")) {
			return alSub(s, 9, alLen(s))
		} else {
			return "vec"
		}
	} else if (numberp(tg) && (!f64p(tg)) && alTruthy(xaeFix61p(tg)) && (tg >= 1000)) {
		base := (tg - alMod((tg - 1000), 64))
		nm := alGet(smap, alSym(alCat("__data_base:", alStr(base))))
		if stringp(nm) {
			return nm
		} else {
			return "vec"
		}
	} else {
		return "vec"
	}
}

// Concrete type name a value dispatches on: the five primitives plus the declared struct/data type of a tagged
// instance (a BigInt names int). t and nil dispatch as bool (never as sym), matching the typechecker's view of
// boolean literals. A persistent vector names pvec, never vec, since the compiler types it `(pvec T)`.
func xaeTraitValTyname(v any, smap any) string {
	if (v == nil) {
		return "bool"
	} else if alEq(v, true) {
		return "bool"
	} else if f64p(v) {
		return "f64"
	} else if numberp(v) {
		if alTruthy(xaeFix61p(v)) {
			return "i64"
		} else {
			return "int"
		}
	} else if stringp(v) {
		return "str"
	} else if symbolp(v) {
		return "sym"
	} else if alTruthy(xaeRawStructP(v)) {
		iv := xaeRawStructInner(v)
		if (alLen(iv) >= 1) {
			return xaeTraitTagTyname(alAt(iv, 0), smap)
		} else {
			return xaeTypeName(v)
		}
	} else if (alTruthy(xaePlainVecP(v)) && alTruthy(pvecp(v))) {
		return "pvec"
	} else if alTruthy(xaePlainVecP(v)) {
		if (alLen(v) >= 1) {
			return xaeTraitTagTyname(alAt(v, 0), smap)
		} else {
			return xaeTypeName(v)
		}
	} else {
		return xaeTypeName(v)
	}
}

// Wave-T11 most-specific-impl rule. A value may dispatch to several impl keys; the candidates are listed most
// specific first and the first registered impl wins: an exact i64 or f64 impl beats int, int beats num (a BigInt
// starts at int and falls back to an i64 impl last, whose parameter guard then reports the i64 overflow as before),
// nil is a bool before it is the empty list, and a cons is a list (only when it is a proper list, see
// xae-trait-cand-ok-p) before it is a pair. A persistent vector is only a pvec: as in compiled code, an impl over
// `(vec a)` never answers it.
func xaeTraitValCands(v any, smap any) any {
	if (v == nil) {
		return []any{"bool", "list"}
	} else if alEq(v, true) {
		return []any{"bool"}
	} else if f64p(v) {
		return []any{"f64", "num"}
	} else if numberp(v) {
		if alTruthy(xaeFix61p(v)) {
			return []any{"i64", "int", "num"}
		} else {
			return []any{"int", "num", "i64"}
		}
	} else if stringp(v) {
		return []any{"str"}
	} else if symbolp(v) {
		return []any{"sym"}
	} else if pairp(v) {
		return []any{"list", "pair"}
	} else {
		return []any{xaeTraitValTyname(v, smap)}
	}
}

// Whether candidate key `c` really applies to the value: the list key takes nil and a cons whose cdr is nil or another
// cons (one step, O(1), the same shallow view the `list` parameter guard takes), so a dotted `(cons 1 2)` is a pair.
func xaeTraitCandOkP(c string, v any) bool {
	return ((!(alEqual(c, "list"))) || (!pairp(v)) || (alTail(v) == nil) || pairp(alTail(v)))
}

// First candidate key with a registered impl of the trait that applies to the runtime value, or nil.
func xaeTraitPickImplVal(tr string, cands any, v any, smap any) any {
	if (!pairp(cands)) {
		return nil
	} else if ((!(xaeLookupImpl(tr, alHead(cands), smap) == nil)) &&
		alTruthy(xaeTraitCandOkP(alHead(cands), v))) {
		return alHead(cands)
	} else {
		return xaeTraitPickImplVal(tr, alTail(cands), v, smap)
	}
}

// Static mirror of xae-trait-val-cands: the impl keys a value statically typed `ty` may select, most specific first.
func xaeTraitNameCands(ty string) any {
	if alEqual(ty, "i64") {
		return []any{"i64", "int", "num"}
	} else if alEqual(ty, "int") {
		return []any{"int", "num"}
	} else if alEqual(ty, "f64") {
		return []any{"f64", "num"}
	} else {
		return []any{ty}
	}
}

// First candidate key holding a registered impl of the trait, or nil when none does.
func xaeTraitPickImpl(tr string, cands any, smap any) any {
	if (!pairp(cands)) {
		return nil
	} else if (!(xaeLookupImpl(tr, alHead(cands), smap) == nil)) {
		return alHead(cands)
	} else {
		return xaeTraitPickImpl(tr, alTail(cands), smap)
	}
}

// Impl key a statically typed value selects for a trait under the most-specific rule, or nil.
func xaeTraitResolveName(tr string, ty string, smap any) any {
	return xaeTraitPickImpl(tr, xaeTraitNameCands(ty), smap)
}

// Impl key a runtime value selects for a trait under the most-specific rule, or nil.
func xaeTraitResolveVal(tr string, v any, smap any) any {
	return xaeTraitPickImplVal(tr, xaeTraitValCands(v, smap), v, smap)
}

// Static numeric subtype order of type names (i64 <: int <: num, f64 <: num); any other name is only itself.
func xaeTynameSubP(a string, b string) bool {
	return (alEqual(a, b) ||
		(alEqual(b, "int") && alEqual(a, "i64")) ||
		(alEqual(b, "num") && (alEqual(a, "i64") || alEqual(a, "int") || alEqual(a, "f64"))))
}

// Least upper bound of two type names in that order, or "" when they do not join (i64 and f64 stay a conflict).
func xaeTynameJoin(a string, b string) string {
	if alTruthy(xaeTynameSubP(a, b)) {
		return b
	} else if alTruthy(xaeTynameSubP(b, a)) {
		return a
	} else {
		return ""
	}
}

// Whether a runtime value may stand where a trait signature demands type key `want`. An i64 slot takes any exact
// integer so the impl's own parameter guard still reports a BigInt with the i64 overflow message.
func xaeTraitValFitsP(v any, want string, smap any) bool {
	return ((alTruthy(xaeEffMemberP(want, xaeTraitValCands(v, smap))) && alTruthy(xaeTraitCandOkP(want, v))) ||
		(alEqual(want, "i64") && numberp(v)))
}

// Impl key of one argument for a trait: the impl it selects, else its own runtime type name.
func xaeTraitArgKey(tr string, v any, smap any) string {
	k := xaeTraitResolveVal(tr, v, smap)
	if (k == nil) {
		return xaeTraitValTyname(v, smap)
	} else {
		return k
	}
}

// Joins the impl keys of every argument a trait method declares with the trait's type variable, or "" on conflict.
func xaeTraitJoinKeys(ps any, args any, tp string, tr string, smap any, acc string) string {
	if ((!pairp(ps)) || (!pairp(args))) {
		return acc
	} else {
		p := alHead(ps)
		if (pairp(p) &&
			pairp(alTail(p)) &&
			symbolp(alHead(alTail(p))) &&
			(!(alHead(alTail(p)) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(alTail(p)))), tp)) {
			k := xaeTraitArgKey(tr, alHead(args), smap)
			j := func() any { if alEqual(acc, "") { return k }; return xaeTynameJoin(acc, k) }()
			if alEqual(j, "") {
				return ""
			} else {
				return xaeTraitJoinKeys(alTail(ps), alTail(args), tp, tr, smap, j)
			}
		} else {
			return xaeTraitJoinKeys(alTail(ps), alTail(args), tp, tr, smap, acc)
		}
	}
}

// Wave-T11 order-independent dispatch: the impl is chosen from every argument declared with the trait's type
// variable, joining their keys with the most-specific join of xae-tcon-bind-loop (fixnum with BigInt selects int,
// an int or i64 with an f64 under a num impl selects num). When the keys do not join (or the join has no impl) the
// self argument decides, and the argument checks then report the mismatch. Returns nil when no impl applies.
// Fast trait dispatch helper reusing pre-fetched `trec` to avoid duplicate trait registry lookups and symbol interning.
func xaeTraitDispKeyTrec(trec any, tr string, m string, self int64, argVals any, smap any) any {
	rec := func() any { if (trec == nil) { return nil }; return xaeTraitMethodRec(alAt(trec, 2), m) }()
	j := func() any { if (rec == nil) { return "" }; return xaeTraitJoinKeys(alAt(rec, 1), argVals, alAt(trec, 1), tr, smap, "") }()
	if ((!(alEqual(j, ""))) && (!(xaeLookupImpl(tr, j, smap) == nil))) {
		return j
	} else {
		return xaeTraitResolveVal(tr, nth(self, argVals), smap)
	}
}

// Resolves the concrete impl type name for a trait method call via `xae-lookup-trait` and `xae-trait-disp-key-trec`.
func xaeTraitDispKey(tr string, m string, self int64, argVals any, smap any) any {
	return xaeTraitDispKeyTrec(xaeLookupTrait(tr, smap), tr, m, self, argVals, smap)
}

// Registry key of a parameterized impl's element constraints #(kind position-names position-traits).
func xaeImplParKey(tr string, ty string) AlSym {
	return alSym(alCat("__impl_par:", tr, ":", ty))
}

// Rejects a value at one parameterized-impl position whose type lacks an impl of a constraint trait, then checks the
// selected impl's own element constraints, so `(list (list Point))` is validated down its head elements.
func xaeTraitSatChk(v any, tpn string, traits any, tr string, key string, smap any) bool {
	if (!pairp(traits)) {
		return true
	} else {
		k := xaeTraitResolveVal(alHead(traits), v, smap)
		if (k == nil) {
			return xaeRaise(alCat("Type error: type ", xaeTraitValTyname(v, smap), " does not implement trait ", alHead(traits), " (required by type parameter ", tpn, " of impl ", tr, " for ", key, ")"))
		} else {
			xaeTraitParChk(alHead(traits), k, v, smap)
			return xaeTraitSatChk(v, tpn, alTail(traits), tr, key, smap)
		}
	}
}

// First value of a host map or wrapped nan-map (enumerating its keys), or the unbound sentinel when it is empty.
func xaeMapFirstVal(m any) any {
	ks := mapKeys(func() any { if alTruthy(xaeNanMapP(m)) { return xaeNanMapBase(m) }; return m }())
	if pairp(ks) {
		return alGet(func() any { if alTruthy(xaeNanMapP(m)) { return xaeNanMapBase(m) }; return m }(), alHead(ks))
	} else if (alTruthy(xaeNanMapP(m)) && pairp(xaeNanMapEntries(m))) {
		return alTail(alHead(xaeNanMapEntries(m)))
	} else {
		return xaeUnboundSentinel
	}
}

// Head element a container-shaped slot is probed through (list car, vec/pvec slot 0, first map value), or the unbound
// sentinel for an empty or mis-shaped container.
func xaeTraitDescHead(kind AlSym, x any) any {
	if alEq(kind, alSym("list")) {
		if pairp(x) {
			return alHead(x)
		} else {
			return xaeUnboundSentinel
		}
	} else if alEq(kind, alSym("map")) {
		if alTruthy(xaeMapp(x)) {
			return xaeMapFirstVal(x)
		} else {
			return xaeUnboundSentinel
		}
	} else if alTruthy(pvecp(x)) {
		return alVecGetOr(x, 0, xaeUnboundSentinel)
	} else if (alTruthy(xaePlainVecP(x)) && (alLen(x) > 0)) {
		return alAt(x, 0)
	} else {
		return xaeUnboundSentinel
	}
}

// Checks one slot value against its descriptor (see xae-gslot-desc). Directly typed positions (a bare parameter,
// `(? u)`, the car and cdr of `(pair ...)`, tuple slots) are checked in full; a list/vec/pvec/map-valued position
// probes only its head element (O(1) in its length); a later element is checked when dispatch reaches it.
func xaeTraitDescChk(x any, d any, names any, trss any, tr string, key string, smap any) bool {
	if (numberp(d) && (d >= 0)) {
		return xaeTraitSatChk(x, nth(d, names), nth(d, trss), tr, key, smap)
	} else if (!pairp(d)) {
		return true
	} else if alEq(alHead(d), alSym("opt")) {
		if (x == nil) {
			return true
		} else {
			return xaeTraitDescChk(x, alTail(d), names, trss, tr, key, smap)
		}
	} else if alEq(alHead(d), alSym("pair")) {
		if pairp(x) {
			return (alTruthy(xaeTraitDescChk(alHead(x), alHead(alTail(d)), names, trss, tr, key, smap)) &&
				alTruthy(xaeTraitDescChk(alTail(x), alTail(alTail(d)), names, trss, tr, key, smap)))
		} else {
			return true
		}
	} else if alEq(alHead(d), alSym("tup")) {
		if alTruthy(xaePlainVecP(x)) {
			return xaeTraitTupChk(x, 0, alTail(d), names, trss, tr, key, smap)
		} else {
			return true
		}
	} else {
		h := xaeTraitDescHead(alHead(d), x)
		if alEq(h, xaeUnboundSentinel) {
			return true
		} else {
			return xaeTraitDescChk(h, alTail(d), names, trss, tr, key, smap)
		}
	}
}

// Checks the slots of a tuple value against per-position descriptors.
func xaeTraitTupChk(x any, i int64, ds any, names any, trss any, tr string, key string, smap any) bool {
	if ((!pairp(ds)) || (i >= alLen(x))) {
		return true
	} else {
		return (alTruthy(xaeTraitDescChk(alAt(x, i), alHead(ds), names, trss, tr, key, smap)) &&
			alTruthy(xaeTraitTupChk(x, alWrap((i + 1)), alTail(ds), names, trss, tr, key, smap)))
	}
}

// Checks the field slots of a generic struct/ADT instance from slot i against their descriptors.
func xaeTraitSlotsChk(v any, descs any, i int64, names any, trss any, tr string, key string, smap any) bool {
	if ((!pairp(descs)) || (i >= alLen(v))) {
		return true
	} else {
		return (alTruthy(xaeTraitDescChk(alAt(v, i), alHead(descs), names, trss, tr, key, smap)) &&
			alTruthy(xaeTraitSlotsChk(v, alTail(descs), alWrap((i + 1)), names, trss, tr, key, smap)))
	}
}

// Element-constraint check of a generic struct or ADT value through its `__gslots:` descriptors.
func xaeTraitUserParChk(v any, key string, names any, trss any, tr string, smap any) bool {
	gs := alGet(smap, alSym(alCat("__gslots:", key)))
	if ((gs == nil) || (!alTruthy(xaePlainVecP(v))) || (alLen(v) < 1)) {
		return true
	} else if alEq(alAt(gs, 0), alSym("struct")) {
		return xaeTraitSlotsChk(v, alAt(gs, 1), 1, names, trss, tr, key, smap)
	} else {
		tg := alAt(v, 0)
		dt := alGet(smap, alSym(alCat("__dtype:", key)))
		if (numberp(tg) &&
			(!f64p(tg)) &&
			pairp(dt) &&
			(tg >= alHead(dt)) &&
			(tg < (alHead(dt) + alTail(dt)))) {
			return xaeTraitSlotsChk(v, nth((tg - alHead(dt)), alAt(gs, 1)), 1, names, trss, tr, key, smap)
		} else {
			return true
		}
	}
}

// Validates, for one value a trait dispatches through impl `key`, the element constraints of that impl and of the
// impls the trait's supertraits select for the same value (so a `(Ord (list e))` call also meets the constraints of
// the `(Eq (list e))` impl its supertrait needs). Wave-T11 rule: each dispatch to a parameterized impl checks the
// values in directly typed positions in full and only the first element of each list, vector, pvec or map-valued
// position (recursively through nested parameterized impls), so the check is O(1) in container length; any later
// element of the wrong type is rejected when a trait method is dispatched on it. An empty container is vacuously valid.
func xaeTraitParChk(tr string, key string, v any, smap any) bool {
	par := alGet(smap, xaeImplParKey(tr, key))
	if (par == nil) {
		_ = true
	} else {
		kind := alAt(par, 0)
		names := alAt(par, 1)
		trss := alAt(par, 2)
		if alEqual(kind, "list") {
			xaeTraitDescChk(v, alCons(alSym("list"), 0), names, trss, tr, key, smap)
		} else if (alEqual(kind, "vec") || alEqual(kind, "pvec")) {
			xaeTraitDescChk(v, alCons(alSym("vec"), 0), names, trss, tr, key, smap)
		} else if alEqual(kind, "?") {
			xaeTraitDescChk(v, alCons(alSym("opt"), 0), names, trss, tr, key, smap)
		} else if alEqual(kind, "pair") {
			xaeTraitDescChk(v, alCons(alSym("pair"), alCons(0, 1)), names, trss, tr, key, smap)
		} else {
			xaeTraitUserParChk(v, key, names, trss, tr, smap)
		}
	}
	return xaeTraitSuperParChk(xaeTraitSupersOf(tr, smap), v, smap)
}

// Direct supertraits of a declared trait (nil for an unknown one).
func xaeTraitSupersOf(tr string, smap any) any {
	trec := xaeLookupTrait(tr, smap)
	if (vecp(trec) && (alLen(trec) >= 4)) {
		return alAt(trec, 3)
	} else {
		return nil
	}
}

// Runs the element-constraint check of the impl each supertrait selects for the value (a missing supertrait impl is
// reported by the end-of-program supertrait audit instead).
func xaeTraitSuperParChk(sups any, v any, smap any) bool {
	if (!pairp(sups)) {
		return true
	} else {
		k := xaeTraitResolveVal(alHead(sups), v, smap)
		if (k == nil) {
			_ = true
		} else {
			xaeTraitParChk(alHead(sups), k, v, smap)
		}
		return xaeTraitSuperParChk(alTail(sups), v, smap)
	}
}

// Concrete type one trait method parameter demands at a dispatched call, or "" when the evaluator cannot compare
// it against a runtime value: the trait's own type parameter resolves to the impl target, a bare primitive or
// declared struct/data name stands for itself, and anything else (container, fn type, alias) is left to the
// ordinary parameter guard.
func xaeTraitParamWant(pty any, tp string, ty string, smap any) string {
	if ((!symbolp(pty)) || (pty == nil)) {
		return ""
	} else {
		nm := stringDowncase(alStr(pty))
		if alEqual(nm, tp) {
			return ty
		} else if (!(xaeLookupAlias(nm, smap) == nil)) {
			return ""
		} else if alTruthy(xaeImplTargetOkP(nm, smap)) {
			return nm
		} else {
			return ""
		}
	}
}

// Rejects an argument whose runtime type cannot stand where the trait signature demands at a dispatched call: one
// argument picks the impl, every comparable parameter must then fit the instantiated signature, and every
// argument at the impl's own type is checked against a parameterized impl's element constraints.
func xaeTraitChkArgLoop(ps any, args any, tp string, ty string, tr string, m string, i int64, smap any) bool {
	if ((!pairp(ps)) || (!pairp(args))) {
		return true
	} else {
		p := alHead(ps)
		v := alHead(args)
		want := func() any { if (pairp(p) && pairp(alTail(p))) { return xaeTraitParamWant(alHead(alTail(p)), tp, ty, smap) }; return "" }()
		if alEqual(want, "") {
			return xaeTraitChkArgLoop(alTail(ps), alTail(args), tp, ty, tr, m, alWrap((i + 1)), smap)
		} else if (!(alTruthy(xaeTraitValFitsP(v, want, smap)))) {
			return xaeRaise(alCat("Type error: argument ", alStr(i), " of trait method ", m, " expects ", want, " but got ", xaeTraitValTyname(v, smap)))
		} else {
			if alEqual(want, ty) {
				xaeTraitParChk(tr, ty, v, smap)
			} else {
				_ = true
			}
			return xaeTraitChkArgLoop(alTail(ps), alTail(args), tp, ty, tr, m, alWrap((i + 1)), smap)
		}
	}
}

// Gives a dispatched trait-method call the typechecker's argument-type diagnostic instead of the generic
// parameter guard, so `alien-eval` rejects a mixed-type call with the same message the compiler emits.
// Fast argument-type check reusing pre-fetched `trec` to skip redundant trait table interning.
func xaeTraitChkArgTysTrec(trec any, tr string, m string, ty string, argVals any, smap any) bool {
	if (trec == nil) {
		return true
	} else {
		rec := xaeTraitMethodRec(alAt(trec, 2), m)
		if (rec == nil) {
			return true
		} else {
			return xaeTraitChkArgLoop(alAt(rec, 1), argVals, alAt(trec, 1), ty, tr, m, 1, smap)
		}
	}
}

// Checks dispatched trait-method arguments against the trait signature, delegating to `xae-trait-chk-arg-tys-trec`.
func xaeTraitChkArgTys(tr string, m string, ty string, argVals any, smap any) bool {
	return xaeTraitChkArgTysTrec(xaeLookupTrait(tr, smap), tr, m, ty, argVals, smap)
}

// Wraps a trait method in a dispatcher descriptor closure with pre-interned trait registry key and method symbol.
func xaeMakeTraitDisp(tr string, m string, self int64, ar int64) XaeCallable {
	desc := []any{alSym("xae-trait-disp"), tr, m, self, ar, xaeTraitKey(tr), alSym(m)}
	return func() any {
		return desc
	}
}

// Validates the `(Name a)` header of a trait declaration, returning (values lowercase-name tparam).
func xaeParseTraitHdr(hdr any, smap any) any {
	if ((!pairp(hdr)) ||
		(!alTruthy(xaeProperListP(hdr))) ||
		(!symbolp(alHead(hdr))) ||
		(alHead(hdr) == nil)) {
		return xaeRaise("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...)")
	} else {
		raw := alStr(alHead(hdr))
		_sp := xaeT15ChkNoLeadSpace(raw)
		low := stringDowncase(raw)
		one := ((xaeProperListLenLoop(hdr, 0) == 2) &&
			symbolp(alHead(alTail(hdr))) &&
			(!(alHead(alTail(hdr)) == nil)))
		tplow := func() any { if alTruthy(one) { return stringDowncase(alStr(alHead(alTail(hdr)))) }; return "" }()
		if (!alTruthy(one)) {
			return xaeRaise(alCat("Trait error: trait ", low, " expects exactly 1 type parameter"))
		} else if alTruthy(xaeSymBangP(alHead(alTail(hdr)))) {
			return xaeRaise(alCat("Trait error: effect parameters are not supported in the header of trait ", low))
		} else if alTruthy(xaeKnownTypeSymP(alHead(alTail(hdr)))) {
			return xaeRaise(alCat("Trait error: invalid type parameter ", tplow, " in trait ", low))
		} else if (alTruthy(xaeSymBangP(alHead(hdr))) ||
			alTruthy(xaeUserTypeNameClashP(alSym(xaeBaseName(low)))) ||
			alTruthy(xaeT15KwSymP(xaeBaseName(low))) ||
			(!alTruthy(xaeQualNameOkP(low)))) {
			return xaeRaise(alCat("Trait error: invalid trait name ", low))
		} else if (!(xaeLookupTrait(low, smap) == nil)) {
			return xaeRaise(alCat("Trait error: duplicate trait ", low))
		} else if ((!(alGet(smap, alSym(alCat("__stype:", low))) == nil)) ||
			(!(alGet(smap, alSym(alCat("__dtype:", low))) == nil)) ||
			(!(xaeLookupAlias(low, smap) == nil))) {
			return xaeRaise(alCat("Trait error: trait ", low, " conflicts with an existing type"))
		} else {
			return alValues(low, tplow)
		}
	}
}

// Index of the first parameter declared with the trait's own type parameter (the dispatch position), or -1.
func xaeTraitSelfIdx(ps any, tp string, i int64) int64 {
	if (!pairp(ps)) {
		return -1
	} else if (pairp(alHead(ps)) &&
		pairp(alTail(alHead(ps))) &&
		symbolp(alHead(alTail(alHead(ps)))) &&
		(!(alHead(alTail(alHead(ps))) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(alTail(alHead(ps))))), tp)) {
		return i
	} else {
		return xaeTraitSelfIdx(alTail(ps), tp, alWrap((i + 1)))
	}
}

// Validates every `(name type)` entry of a trait method signature inside the trait's type-parameter scope.
func xaeTraitChkParams(ps any, mlow string, tname string, smap any, tpset any) any {
	if (ps == nil) {
		return true
	} else if (!pairp(ps)) {
		return xaeRaise(alCat("Trait error: malformed parameter list of method ", mlow, " in trait ", tname))
	} else {
		p := alHead(ps)
		if ((!pairp(p)) ||
			(!(xaeProperListLenLoop(p, 0) == 2)) ||
			(!symbolp(alHead(p))) ||
			(alHead(p) == nil)) {
			return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " requires typed parameters ((x a) ...)"))
		} else {
			xaeValidateAndExpandRetType(alHead(alTail(p)), smap, tpset, map[any]any{})
			return xaeTraitChkParams(alTail(ps), mlow, tname, smap, tpset)
		}
	}
}

// Tests whether a datum is a capability clause: a `!cap` symbol or a list headed by one.
func xaeTraitCapFormP(x any) bool {
	return (alTruthy(xaeSymBangP(x)) || (pairp(x) && alTruthy(xaeSymBangP(alHead(x)))))
}

// Validates the `(requires e)` / `(ensures e)` / `(decreases e ...)` clauses that may follow a trait method's return
// type and effect clause, with the compiler's diagnostic for anything else.
func xaeTraitChkContracts(cs any, mlow string, tname string) bool {
	if (!pairp(cs)) {
		return true
	} else if (pairp(alHead(cs)) &&
		alTruthy(xaeProperListP(alHead(cs))) &&
		symbolp(alHead(alHead(cs))) &&
		pairp(alTail(alHead(cs))) &&
		alTruthy(func() any {
			h := stringDowncase(alStr(alHead(alHead(cs))))
			return (alEqual(h, "requires") || alEqual(h, "ensures") || alEqual(h, "decreases"))
		}())) {
		return xaeTraitChkContracts(alTail(cs), mlow, tname)
	} else {
		return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " has a malformed effect clause"))
	}
}

// Parses one `(m ((x a) ...) -> T [!eff] [contracts ...])` trait method signature into
// #(name params ret eff self-idx arity contracts), rejecting duplicates, names another trait already owns, and
// signatures with no dispatchable parameter. Refined parameters and returns are kept at their base types with their
// predicates moved into the contracts every impl inherits (`xae-t12-trait-sig`).
func xaeParseTraitMethod(msig any, tname string, tp string, seen any, smap any) any {
	n := xaeProperListLenLoop(msig, 0)
	if ((!pairp(msig)) || (!symbolp(alHead(msig))) || (alHead(msig) == nil)) {
		return xaeRaise(alCat("Trait error: malformed method signature in trait ", tname))
	} else {
		mraw := alStr(alHead(msig))
		mlow := stringDowncase(mraw)
		params := func() any { if (n >= 2) { return alHead(alTail(msig)) }; return nil }()
		arrow := func() any { if (n >= 3) { return nth(2, msig) }; return nil }()
		ret := func() any { if (n >= 4) { return nth(3, msig) }; return nil }()
		tail := func() any { if (n >= 4) { return alTail(alTail(alTail(alTail(msig)))) }; return nil }()
		hasEff := alAnd(pairp(tail), func() any { return xaeTraitCapFormP(alHead(tail)) })
		eff := func() any { if alTruthy(hasEff) { return alHead(tail) }; return nil }()
		ctrs := func() any { if alTruthy(hasEff) { return alTail(tail) }; return tail }()
		tpset := xaeTparamSet([]any{tp}, map[any]any{})
		owner := xaeTraitOfMethod(mlow, smap)
		if ((alLen(mraw) == 0) || (!alTruthy(xaeQualNameOkP(mlow))) || alTruthy(xaeSymBangP(alHead(msig)))) {
			return xaeRaise(alCat("Trait error: invalid method name ", mlow, " in trait ", tname))
		} else if alHas(seen, mlow) {
			return xaeRaise(alCat("Trait error: duplicate method ", mlow, " in trait ", tname))
		} else if (!(owner == nil)) {
			return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " collides with trait ", owner))
		} else if ((n < 4) || (!symbolp(arrow)) || (!(alEqual(stringDowncase(alStr(arrow)), "->")))) {
			return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " must declare a return type"))
		} else if (xaeProperListLenLoop(params, 0) < 1) {
			return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " requires at least 1 parameter"))
		} else if alTruthy(xaeParamsBindResultP(params)) {
			return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " may not name a parameter result (result names the return value in contracts)"))
		} else {
			_rn := xaeChkReservedName(alSym(mlow))
			_ct := xaeTraitChkContracts(ctrs, mlow, tname)
			_ef := xaeT18bChkMethodEff(eff, map[any]any{}, mlow, tname)
			_uq := xaeTraitChkUnique(params, ret, mlow, tname)
			_pc := xaeTraitChkParams(params, mlow, tname, smap, tpset)
			_rt := xaeValidateAndExpandRetType(
				alHead(xaeSplitRetRefinement(ret, smap, tpset)),
				smap,
				tpset,
				map[any]any{},
			)
			self := xaeTraitSelfIdx(params, tp, 0)
			if (self < 0) {
				return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " must take a parameter of type ", tp))
			} else {
				ds := xaeT12TraitSig(params, ret, ctrs, smap, tpset)
				return []any{mlow, alAt(ds, 0), alAt(ds, 1), eff, self, xaeProperListLenLoop(params, 0), alAt(ds, 2)}
			}
		}
	}
}

// Splits the leading `(requires e)` / `(ensures e)` / `(decreases e ...)` clauses off a default method's body.
func xaeTraitSplitCtrs(xs any, acc any) (any, any) {
	if (pairp(xs) &&
		pairp(alHead(xs)) &&
		symbolp(alHead(alHead(xs))) &&
		(!(alHead(alHead(xs)) == nil)) &&
		alTruthy(func() any {
			h := stringDowncase(alStr(alHead(alHead(xs))))
			return (alEqual(h, "requires") || alEqual(h, "ensures") || alEqual(h, "decreases"))
		}())) {
		return xaeTraitSplitCtrs(alTail(xs), alCons(alHead(xs), acc))
	} else {
		return reverse(acc), xs
	}
}

// Parses a Wave-T11 default method `(def m ((x a) ...) -> R [!eff] [contracts ...] body ...)`: its signature gets
// every check a bodyless one gets, its body is validated in the trait's type scope, and the record gains slot 7
// #(effect-clause-list body) that an impl omitting the method inherits. A capability form right after the return
// type is always the effect clause, so `(def m ((x a)) -> i64 !io)` is a default with no body.
func xaeParseTraitDefault(dform any, tname string, tp string, seen any, smap any) any {
	if ((xaeProperListLenLoop(dform, 0) < 3) ||
		(!symbolp(alHead(alTail(dform)))) ||
		(alHead(alTail(dform)) == nil)) {
		return xaeRaise(alCat("Trait error: default method of trait ", tname, " expects (def <method> ((x a) ...) -> R body ...)"))
	} else {
		after := alTail(alTail(alTail(dform)))
		tail := func() any { if (pairp(after) && pairp(alTail(after))) { return alTail(alTail(after)) }; return nil }()
		hasEff := alAnd(pairp(tail), func() any { return xaeTraitCapFormP(alHead(tail)) })
		effL := func() any { if alTruthy(hasEff) { return []any{alHead(tail)} }; return nil }()
		rest := func() any { if alTruthy(hasEff) { return alTail(tail) }; return tail }()
		ctrs, body := xaeTraitSplitCtrs(rest, nil)
		sig := append(
			[]any{alHead(alTail(dform)), nth(2, dform)},
			append(xaeListHead(after, 2), append(effL, ctrs)),
		)
		rec := xaeParseTraitMethod(sig, tname, tp, seen, smap)
		if (!pairp(body)) {
			return xaeRaise(alCat("Trait error: default method ", alAt(rec, 0), " of trait ", tname, " has no body"))
		} else {
			_bv := xaeValidateExprsTypes(body, smap, xaeTparamSet([]any{tp}, map[any]any{}), map[any]any{})
			return []any{
				alAt(rec, 0),
				alAt(rec, 1),
				alAt(rec, 2),
				alAt(rec, 3),
				alAt(rec, 4),
				alAt(rec, 5),
				alAt(rec, 6),
				[]any{effL, body},
			}
		}
	}
}

// First n elements of a list (fewer when it is shorter).
func xaeListHead(xs any, n int64) any {
	if ((n <= 0) || (!pairp(xs))) {
		return nil
	} else {
		return alCons(alHead(xs), xaeListHead(alTail(xs), alWrap((n - 1))))
	}
}

// Parses every method signature or default method of a trait declaration in order, threading the duplicate set.
func xaeParseTraitMethods(sigs any, tname string, tp string, seen any, smap any, acc any) any {
	if (sigs == nil) {
		return reverse(acc)
	} else if (!pairp(sigs)) {
		return xaeRaise(alCat("Trait error: malformed method list in trait ", tname))
	} else {
		rec := func() any { if (pairp(alHead(sigs)) && alTruthy(xaeImplDefHeadP(alHead(alHead(sigs))))) { return xaeParseTraitDefault(alHead(sigs), tname, tp, seen, smap) }; return xaeParseTraitMethod(alHead(sigs), tname, tp, seen, smap) }()
		return xaeParseTraitMethods(
			alTail(sigs),
			tname,
			tp,
			alPut(seen, alAt(rec, 0), true),
			smap,
			alCons(rec, acc),
		)
	}
}

// Registers each method of a newly declared trait: its owning-trait metadata plus a global dispatcher binding.
func xaeTraitRegisterMethods(ms any, tname string, genv any) any {
	if (ms == nil) {
		return genv
	} else {
		rec := alHead(ms)
		mlow := alAt(rec, 0)
		__th_1 := xaeGenvWithStructs(genv, alPut(xaeGenvStructs(genv), xaeTraitMKey(mlow), tname))
		__th_2 := xaeEnvDefineGlobal(
			alSym(mlow),
			xaeMakeTraitDisp(tname, mlow, alAt(rec, 4), alAt(rec, 5)),
			__th_1,
		)
		return xaeTraitRegisterMethods(alTail(ms), tname, __th_2)
	}
}

// Rejects a trait method that would take over a special form or an existing global binding (a builtin, a
// definition, an FFI import, a struct or ADT helper): its dispatcher would silently replace the binding, the
// capture the compiler refuses with the same diagnostics.
func xaeTraitChkFree(ms any, tname string, genv any) any {
	if (!pairp(ms)) {
		return true
	} else {
		mlow := alAt(alHead(ms), 0)
		mbase := xaeBaseName(mlow)
		v := alMapGetOr(xaeGenvBindings(genv), alSym(mlow), xaeUnboundSentinel)
		bv := alMapGetOr(xaeGenvBindings(genv), alSym(mbase), xaeUnboundSentinel)
		if (alTruthy(xaeMacReservedP(mbase)) ||
			(alTruthy(functionp(bv)) &&
				(!(alEq(bv, xaeUnboundSentinel))) &&
				alEq(alAt(bv(), 0), alSym("xae-builtin"))) ||
			(alTruthy(functionp(v)) &&
				(!(alEq(v, xaeUnboundSentinel))) &&
				alEq(alAt(v(), 0), alSym("xae-builtin")))) {
			return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " may not take the name of a builtin, special form or keyword"))
		} else if (!(alEq(v, xaeUnboundSentinel))) {
			return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " collides with the definition of ", mlow, " in this unit"))
		} else {
			return xaeTraitChkFree(alTail(ms), tname, genv)
		}
	}
}

// Fails closed when a trait method is not owned by the module declaring the trait: module flattening qualifies
// every method of a trait declared inside `(module m ...)` with that module, so a method naming another one
// could only come from a forged flattened form.
func xaeTraitChkMethodMods(ms any, tname string) bool {
	if (!pairp(ms)) {
		return true
	} else if alEqual(xaeNameMod(alAt(alHead(ms), 0)), xaeNameMod(tname)) {
		return xaeTraitChkMethodMods(alTail(ms), tname)
	} else {
		return xaeRaise(alCat("Trait error: method ", alAt(alHead(ms), 0), " of trait ", tname, " is not owned by the module declaring the trait"))
	}
}

// Recognizes the `:super` keyword that introduces a trait's supertrait clause.
func xaeSuperKwP(x any) bool {
	return (symbolp(x) && (!(x == nil)) && alEqual(stringDowncase(alStr(x)), ":super"))
}

// Method items of a trait body with its leading `:super <spec>` clause removed.
func xaeTraitBodyItems(xs any) any {
	if (pairp(xs) && alTruthy(xaeSuperKwP(alHead(xs)))) {
		if pairp(alTail(xs)) {
			return alTail(alTail(xs))
		} else {
			return nil
		}
	} else {
		return xs
	}
}

// Name symbol one trait body item declares: a signature's head, an associated type `(:type Name ...)`,
// or a default `(def m ...)`'s method name, or nil.
func xaeTraitItemHead(m any) any {
	if (!pairp(m)) {
		return nil
	} else if (symbolp(alHead(m)) &&
		(!(alHead(m) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(m))), ":type") &&
		pairp(alTail(m)) &&
		symbolp(alHead(alTail(m))) &&
		(!(alHead(alTail(m)) == nil))) {
		return alHead(alTail(m))
	} else if (alTruthy(xaeImplDefHeadP(alHead(m))) &&
		pairp(alTail(m)) &&
		symbolp(alHead(alTail(m))) &&
		(!(alHead(alTail(m)) == nil))) {
		return alHead(alTail(m))
	} else if symbolp(alHead(m)) {
		return alHead(m)
	} else {
		return nil
	}
}

// Normalizes a `:super` spec, either one `(Eq a)` or a list `((Eq a) (Show a))`, into its list of entries.
func xaeSuperSpecEntries(spec any) any {
	if (pairp(spec) && symbolp(alHead(spec)) && (!(alHead(spec) == nil))) {
		return []any{spec}
	} else if (pairp(spec) && alTruthy(xaeProperListP(spec))) {
		return spec
	} else {
		return nil
	}
}

// Validates each `(Name a)` supertrait entry (applied to the trait's own type parameter, no repeats) and returns the
// lowercase supertrait names in declaration order.
func xaeParseSuperEntries(es any, tname string, tp string, seen any, acc any) any {
	if (!pairp(es)) {
		return reverse(acc)
	} else {
		e := alHead(es)
		if (!(pairp(e) &&
			(xaeProperListLenLoop(e, 0) == 2) &&
			symbolp(alHead(e)) &&
			(!(alHead(e) == nil)) &&
			symbolp(alHead(alTail(e))) &&
			(!(alHead(alTail(e)) == nil)))) {
			return xaeRaise(alCat("Trait error: malformed supertrait ", xaeFormatSexp(e), " in trait ", tname, " (expected (Super ", tp, "))"))
		} else {
			sn := stringDowncase(alStr(alHead(e)))
			if (!(alEqual(stringDowncase(alStr(alHead(alTail(e)))), tp))) {
				return xaeRaise(alCat("Trait error: supertrait ", sn, " of trait ", tname, " must be applied to type parameter ", tp))
			} else if alHas(seen, sn) {
				return xaeRaise(alCat("Trait error: duplicate supertrait ", sn, " in trait ", tname))
			} else {
				return xaeParseSuperEntries(alTail(es), tname, tp, alPut(seen, sn, true), alCons(sn, acc))
			}
		}
	}
}

// Splits a trait body into (values supertrait-names method-items), parsing its optional leading `:super` clause.
func xaeTraitSplitSuper(body any, tname string, tp string) (any, any) {
	if (pairp(body) && alTruthy(xaeSuperKwP(alHead(body)))) {
		if (!pairp(alTail(body))) {
			return xaeRaise(alCat("Trait error: :super of trait ", tname, " names no supertrait"))
		} else {
			es := xaeSuperSpecEntries(alHead(alTail(body)))
			if (es == nil) {
				return xaeRaise(alCat("Trait error: malformed :super clause in trait ", tname))
			} else {
				return xaeParseSuperEntries(es, tname, tp, map[any]any{}, nil), alTail(alTail(body))
			}
		}
	} else {
		return nil, body
	}
}

// Rejects a supertrait naming the trait itself or a trait that is not declared. Declared traits form an acyclic
// graph (each is registered after its supertraits), so a longer cycle is caught by xae-trait-order before any
// trait runs and can only reach here as an undeclared name.
func xaeTraitChkSupers(sups any, tname string, smap any) bool {
	if (!pairp(sups)) {
		return true
	} else if alEqual(alHead(sups), tname) {
		return xaeRaise(alCat("Trait error: supertrait cycle: ", tname, " -> ", tname))
	} else if (xaeLookupTrait(alHead(sups), smap) == nil) {
		return xaeRaise(alCat("Trait error: unknown supertrait ", alHead(sups), " of trait ", tname))
	} else {
		return xaeTraitChkSupers(alTail(sups), tname, smap)
	}
}

// Audits every default method body of a newly registered trait for trait calls on its type parameter: the trait
// itself and its transitive supertraits are granted, any other trait's method is the unconstrained-call error.
func xaeTraitChkDefaults(ms any, tname string, tp string, sups any, smap any) bool {
	if (!pairp(ms)) {
		return true
	} else if ((alLen(alHead(ms)) >= 8) && vecp(alAt(alHead(ms), 7))) {
		xaeTcallChkBody(
			alAt(alAt(alHead(ms), 7), 1),
			alAt(alHead(ms), 1),
			xaeTparamSet([]any{tp}, map[any]any{}),
			[]any{alCons(tp, alCons(tname, sups))},
			smap,
		)
		return xaeTraitChkDefaults(alTail(ms), tname, tp, sups, smap)
	} else {
		return xaeTraitChkDefaults(alTail(ms), tname, tp, sups, smap)
	}
}

// Evaluates a `(trait (Name a) [:super spec] (m ((x a) ...) -> T) (def d ((x a) ...) -> T body) ...)` declaration,
// registering the trait record #(name tparam methods supertraits), its method signatures and default bodies, and
// one dispatcher per method. A trait with supertraits may declare no methods of its own.
func xaeEvalTrait(args any, genv any) any {
	if ((!pairp(args)) || (!alTruthy(xaeProperListP(args)))) {
		return xaeRaise("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...)")
	} else if alTruthy(xaeT18bTraitHasEffP(args)) {
		return xaeT18bEvalTrait(args, genv)
	} else if alTruthy(xaeT15TraitNeedsMpP(args)) {
		return xaeT15EvalTrait(args, genv)
	} else {
		smap := xaeGenvStructs(genv)
		tname, tp := xaeParseTraitHdr(alHead(args), smap)
		sups, items := xaeTraitSplitSuper(alTail(args), tname, tp)
		if ((!pairp(items)) && (sups == nil)) {
			return xaeRaise(alCat("Trait error: trait ", tname, " declares no methods"))
		} else {
			_sp := xaeTraitChkSupers(sups, tname, smap)
			ms := xaeParseTraitMethods(items, tname, tp, map[any]any{}, smap, nil)
			_mm := xaeTraitChkMethodMods(ms, tname)
			_fr := xaeTraitChkFree(ms, tname, genv)
			g1 := xaeGenvWithStructs(
				genv,
				alPut(alPut(smap, alSym("__xat_any_trait"), true), xaeTraitKey(tname), []any{tname, tp, ms, sups}),
			)
			g2 := xaeTraitRegisterMethods(ms, tname, g1)
			_dc := xaeTraitChkDefaults(ms, tname, tp, sups, xaeGenvStructs(g2))
			return alValues(alSym(tname), g2)
		}
	}
}

// Substitutes a trait's type parameter with the impl's concrete type inside a surface type expression.
func xaeSubstTparam(texpr any, tp string, tysym any) any {
	if (symbolp(texpr) && (!(texpr == nil)) && alEqual(stringDowncase(alStr(texpr)), tp)) {
		return tysym
	} else if pairp(texpr) {
		return alCons(xaeSubstTparam(alHead(texpr), tp, tysym), xaeSubstTparam(alTail(texpr), tp, tysym))
	} else {
		return texpr
	}
}

// Flattens a capability specification into the list of effect names it mentions.
func xaeEffNames(c0 any, acc any) any {
	if (c0 == nil) {
		return acc
	} else if symbolp(c0) {
		return alCons(stringDowncase(alStr(c0)), acc)
	} else if pairp(c0) {
		return xaeEffNames(alTail(c0), xaeEffNames(alHead(c0), acc))
	} else {
		return acc
	}
}

// Membership test over flattened effect names.
func xaeEffMemberP(e string, xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alEqual(e, alHead(xs)) {
		return true
	} else {
		return xaeEffMemberP(e, alTail(xs))
	}
}

// Containment test over flattened effect names.
func xaeEffSubsetP(as any, bs any) bool {
	if (!pairp(as)) {
		return true
	} else if (!(alTruthy(xaeEffMemberP(alHead(as), bs)))) {
		return nil
	} else {
		return xaeEffSubsetP(alTail(as), bs)
	}
}

// Compares two capability specifications as sets, so declaration order never decides agreement.
func xaeEffSameP(a any, b any) bool {
	xs := xaeEffNames(a, nil)
	ys := xaeEffNames(b, nil)
	return (alTruthy(xaeEffSubsetP(xs, ys)) && alTruthy(xaeEffSubsetP(ys, xs)))
}

// Effect set of a capability specification or effect type argument: its effect names in source order with `!pure`
// (no effect) dropped, so `!pure`, `()` and an absent clause all denote the empty set.
func xaeEffSet(c0 any) any {
	return xaeEffDropPure(reverse(xaeEffNames(c0, nil)), nil)
}

// Removes `!pure` from a flattened effect-name list.
func xaeEffDropPure(xs any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else if alEqual(alHead(xs), "!pure") {
		return xaeEffDropPure(alTail(xs), acc)
	} else {
		return xaeEffDropPure(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Wave-T11 covariant effects: whether effect argument `a` (a value's) performs no effect outside `b` (the expected
// position's).
func xaeEffSubSpecP(a any, b any) bool {
	return xaeEffSubsetP(xaeEffSet(a), xaeEffSet(b))
}

// Case-insensitive structural identity of two type expressions (the pre-T11 impl signature comparison).
func xaeTySameP(a any, b any) bool {
	return alEqual(stringDowncase(xaeFormatSexp(a)), stringDowncase(xaeFormatSexp(b)))
}

// Pairwise xae-ty-flows-p over two type-argument lists of equal length.
func xaeTyListFlowsP(xs any, ys any, smap any) bool {
	if ((xs == nil) && (ys == nil)) {
		return true
	} else if (pairp(xs) && pairp(ys)) {
		return (alTruthy(xaeTyFlowsP(alHead(xs), alHead(ys), smap)) &&
			alTruthy(xaeTyListFlowsP(alTail(xs), alTail(ys), smap)))
	} else {
		return nil
	}
}

// Registry key of the per-type-parameter variance list of a struct or data type ('co for an effect parameter that
// occurs only in positive positions of its fields, 'inv otherwise; value type parameters are always 'inv).
func xaeEvarKey(nm string) AlSym {
	return alSym(alCat("__eff_var:", nm))
}

// Type-argument lists of one constructor under its variance list `vl`: an effect argument at a 'co position may widen
// (subset), any other effect argument and every value type argument must match exactly.
func xaeTyArgsFlowsP(xs any, ys any, vl any) bool {
	if ((xs == nil) && (ys == nil)) {
		return true
	} else if (pairp(xs) && pairp(ys)) {
		return (alTruthy(func() any {
				if (alTruthy(xaeEffArgShapeP(alHead(xs))) && alTruthy(xaeEffArgShapeP(alHead(ys)))) {
					if (pairp(vl) && alEq(alHead(vl), alSym("co"))) {
						return xaeEffSubSpecP(alHead(xs), alHead(ys))
					} else {
						return alAnd(
							xaeEffSubSpecP(alHead(xs), alHead(ys)),
							func() any {
								return xaeEffSubSpecP(alHead(ys), alHead(xs))
							},
						)
					}
				} else {
					return xaeTySameP(alHead(xs), alHead(ys))
				}
			}()) &&
			alTruthy(xaeTyArgsFlowsP(
				alTail(xs),
				alTail(ys),
				func() any { if pairp(vl) { return alTail(vl) }; return nil }(),
			)))
	} else {
		return nil
	}
}

// Flow check of `(fn (A ...) R [eff])` bodies: parameters are contravariant, the result covariant, and the effect
// clause covariant (an absent clause is the empty effect set).
func xaeFnTyFlowsP(sa any, da any, smap any) bool {
	return (pairp(sa) &&
		pairp(da) &&
		pairp(alTail(sa)) &&
		pairp(alTail(da)) &&
		((alHead(sa) == nil) || pairp(alHead(sa))) &&
		((alHead(da) == nil) || pairp(alHead(da))) &&
		(xaeProperListLenLoop(sa, 0) <= 3) &&
		(xaeProperListLenLoop(da, 0) <= 3) &&
		alTruthy(xaeTyListFlowsP(alHead(da), alHead(sa), smap)) &&
		alTruthy(xaeTyFlowsP(alHead(alTail(sa)), alHead(alTail(da)), smap)) &&
		alTruthy(xaeEffSubSpecP(
			func() any { if pairp(alTail(alTail(sa))) { return alHead(alTail(alTail(sa))) }; return nil }(),
			func() any { if pairp(alTail(alTail(da))) { return alHead(alTail(alTail(da))) }; return nil }(),
		)))
}

// Wave-T11 covariant `!e`: whether a value of type `src` may flow where type `dst` is expected. Types agree by
// case-insensitive structure except that an effect argument may widen (src's effect set a subset of dst's) only at a
// position the declared type's variance marks 'co (its effect parameter occurs only positively, xae-evar-of), and a
// fn type is contravariant in its parameters and covariant in its result and effects; every other effect argument
// and every value type argument stays invariant. A narrower effect set flows into a wider position, never the reverse.
func xaeTyFlowsP(src any, dst any, smap any) bool {
	if (pairp(src) &&
		pairp(dst) &&
		symbolp(alHead(src)) &&
		symbolp(alHead(dst)) &&
		(!(alHead(src) == nil)) &&
		(!(alHead(dst) == nil)) &&
		alTruthy(xaeProperListP(src)) &&
		alTruthy(xaeProperListP(dst)) &&
		alEqual(stringDowncase(alStr(alHead(src))), stringDowncase(alStr(alHead(dst))))) {
		h := stringDowncase(alStr(alHead(src)))
		if (alEqual(h, "fn") || alEqual(h, "function")) {
			return xaeFnTyFlowsP(alTail(src), alTail(dst), smap)
		} else {
			return xaeTyArgsFlowsP(alTail(src), alTail(dst), alGet(smap, xaeEvarKey(h)))
		}
	} else {
		return xaeTySameP(src, dst)
	}
}

// Union of two effect sets as an effect argument: `!pure` when empty, the single effect, or the effect list.
func xaeEffUnionArg(a any, b any) any {
	xs := xaePtDedup(append(xaeEffSet(a), xaeEffSet(b)), nil)
	if (xs == nil) {
		return alSym("!pure")
	} else if (alTail(xs) == nil) {
		return alSym(alHead(xs))
	} else {
		return xaeSymsOf(xs, nil)
	}
}

// Interns a list of effect-name strings as symbols.
func xaeSymsOf(xs any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xaeSymsOf(alTail(xs), alCons(alSym(alHead(xs)), acc))
	}
}

// Joins the type arguments of one constructor under its variance list: effect arguments at 'co positions union
// their sets, every other argument must be identical (equal effect sets for an invariant effect argument);
// returns the marker 'xae-no-join when one argument pair has no join.
func xaeTyListJoin(xs any, ys any, vl any, acc any) any {
	if ((xs == nil) && (ys == nil)) {
		return reverse(acc)
	} else if (pairp(xs) && pairp(ys)) {
		co := (pairp(vl) && alEq(alHead(vl), alSym("co")))
		j := func() any {
			if (alTruthy(xaeEffArgShapeP(alHead(xs))) && alTruthy(xaeEffArgShapeP(alHead(ys)))) {
				if (alTruthy(co) ||
					(alTruthy(xaeEffSubSpecP(alHead(xs), alHead(ys))) &&
						alTruthy(xaeEffSubSpecP(alHead(ys), alHead(xs))))) {
					return xaeEffUnionArg(alHead(xs), alHead(ys))
				} else {
					return alSym("xae-no-join")
				}
			} else if alTruthy(xaeTySameP(alHead(xs), alHead(ys))) {
				return alHead(xs)
			} else {
				return alSym("xae-no-join")
			}
		}()
		if alEq(j, alSym("xae-no-join")) {
			return j
		} else {
			return xaeTyListJoin(
				alTail(xs),
				alTail(ys),
				func() any { if pairp(vl) { return alTail(vl) }; return nil }(),
				alCons(j, acc),
			)
		}
	} else {
		return alSym("xae-no-join")
	}
}

// Wave-T11 join of two effect-parameterized types under covariant `!e`: effect arguments of a shared constructor
// join to the union of their effect sets where the constructor's variance allows it ('co), value type arguments must
// agree (invariant), and anything else (fn types included) joins only when identical. Returns 'xae-no-join when the
// types have no join.
func xaeTyJoin(a any, b any, smap any) any {
	if alTruthy(xaeTySameP(a, b)) {
		return a
	} else if (pairp(a) &&
		pairp(b) &&
		symbolp(alHead(a)) &&
		symbolp(alHead(b)) &&
		(!(alHead(a) == nil)) &&
		(!(alHead(b) == nil)) &&
		alTruthy(xaeProperListP(a)) &&
		alTruthy(xaeProperListP(b)) &&
		alEqual(stringDowncase(alStr(alHead(a))), stringDowncase(alStr(alHead(b)))) &&
		(!(alTruthy(func() any {
			h := stringDowncase(alStr(alHead(a)))
			return (alEqual(h, "fn") || alEqual(h, "function"))
		}())))) {
		js := xaeTyListJoin(
			alTail(a),
			alTail(b),
			alGet(smap, xaeEvarKey(stringDowncase(alStr(alHead(a))))),
			nil,
		)
		if alEq(js, alSym("xae-no-join")) {
			return js
		} else {
			return alCons(alHead(a), js)
		}
	} else {
		return alSym("xae-no-join")
	}
}

// Combines a recorded polarity (0 none, 1 positive, 2 negative, 3 both) with a new occurrence.
func xaeEvarPolOr(old int64, pol int64) int64 {
	if ((old == 0) || (old == pol)) {
		return pol
	} else {
		return 3
	}
}

// Opposite polarity of a contravariant position (both stays both).
func xaeEvarFlip(pol int64) int64 {
	if (pol == 1) {
		return 2
	} else if (pol == 2) {
		return 1
	} else {
		return 3
	}
}

// Records one occurrence of an effect symbol at a polarity when it is one of the declaration's effect parameters.
func xaeEvarMark(x any, pol int64, effps any, acc any) any {
	low := stringDowncase(alStr(x))
	if alHas(effps, low) {
		return alPut(acc, low, xaeEvarPolOr(alMapGetOr(acc, low, 0), pol))
	} else {
		return acc
	}
}

// Walks a list of type expressions at one polarity.
func xaeEvarWalkL(ts any, pol int64, effps any, self string, smap any, acc any) any {
	if (!pairp(ts)) {
		return acc
	} else {
		return xaeEvarWalkL(
			alTail(ts),
			pol,
			effps,
			self,
			smap,
			xaeEvarWalk(alHead(ts), pol, effps, self, smap, acc),
		)
	}
}

// Walks the arguments of a user type application: an effect argument at a 'co position of that type keeps the
// polarity (the declaration being registered, `self`, is assumed covariant: positivity is then checked by its own
// fields), any other effect argument and every value argument occur both ways (invariant).
func xaeEvarWalkArgs(as any, vl any, pol int64, effps any, self string, isself bool, smap any, acc any) any {
	if (!pairp(as)) {
		return acc
	} else {
		p := func() any {
			if (alTruthy(xaeEffArgShapeP(alHead(as))) &&
				(alTruthy(isself) || (pairp(vl) && alEq(alHead(vl), alSym("co"))))) {
				return pol
			} else {
				return 3
			}
		}()
		return xaeEvarWalkArgs(
			alTail(as),
			func() any { if pairp(vl) { return alTail(vl) }; return nil }(),
			pol,
			effps,
			self,
			isself,
			smap,
			xaeEvarWalk(alHead(as), p, effps, self, smap, acc),
		)
	}
}

// Polarity walk of one alias-expanded field type for effect-parameter variance: fn parameters are negative, a fn
// result and effect clause keep the polarity, the mutable vec/map containers are invariant, the other builtin
// constructors keep it, and user type arguments follow that type's own variance.
func xaeEvarWalk(ty any, pol int64, effps any, self string, smap any, acc any) any {
	if alTruthy(xaeSymBangP(ty)) {
		return xaeEvarMark(ty, pol, effps, acc)
	} else if (!pairp(ty)) {
		return acc
	} else if (!alTruthy(xaeProperListP(ty))) {
		return acc
	} else if alTruthy(xaeEffArgShapeP(ty)) {
		return xaeEvarWalkL(ty, pol, effps, self, smap, acc)
	} else if (!(symbolp(alHead(ty)) && (!(alHead(ty) == nil)))) {
		return xaeEvarWalkL(ty, 3, effps, self, smap, acc)
	} else {
		h := xaeUnbangTypeStr(alHead(ty))
		as := alTail(ty)
		if (alEqual(h, "fn") || alEqual(h, "function")) {
			a1 := xaeEvarWalkL(
				func() any { if (pairp(as) && pairp(alHead(as))) { return alHead(as) }; return nil }(),
				xaeEvarFlip(pol),
				effps,
				self,
				smap,
				acc,
			)
			a2 := func() any { if (pairp(as) && pairp(alTail(as))) { return xaeEvarWalk(alHead(alTail(as)), pol, effps, self, smap, a1) }; return a1 }()
			if (pairp(as) && pairp(alTail(as)) && pairp(alTail(alTail(as)))) {
				return xaeEvarWalk(alHead(alTail(alTail(as))), pol, effps, self, smap, a2)
			} else {
				return a2
			}
		} else if (alEqual(h, "vec") || alEqual(h, "map")) {
			return xaeEvarWalkL(as, 3, effps, self, smap, acc)
		} else if alTruthy(xaeBuiltinTypeCtorP(h)) {
			return xaeEvarWalkL(as, pol, effps, self, smap, acc)
		} else {
			return xaeEvarWalkArgs(as, alGet(smap, xaeEvarKey(h)), pol, effps, self, alEqual(h, self), smap, acc)
		}
	}
}

// Variance list of a declaration's type parameters from the polarities recorded for its effect parameters.
func xaeEvarList(tparams any, pols any, acc any) any {
	if (!pairp(tparams)) {
		return reverse(acc)
	} else {
		return xaeEvarList(
			alTail(tparams),
			pols,
			alCons(func() any {
				if ((alLen(alHead(tparams)) > 0) &&
					(alAt(alHead(tparams), 0) == 33) &&
					(alMapGetOr(pols, alHead(tparams), 0) <= 1)) {
					return alSym("co")
				} else {
					return alSym("inv")
				}
			}(), acc),
		)
	}
}

// Registers the variance of a struct/data declaration's effect parameters (nothing for one without any): an effect
// parameter is covariant only when every occurrence in the alias-expanded field types is positive, and invariant as
// soon as one occurrence is negative (a fn parameter) or under a mutable container (conservative, never inferred
// partially).
func xaeEvarRegister(smap any, nm string, tparams any, ftypes any) any {
	effps := xaeEvarEffps(tparams, map[any]any{})
	if (alLen(effps) == 0) {
		return smap
	} else {
		pols := xaeEvarWalkL(
			xaeEvarExpand(ftypes, smap, xaeTparamSet(tparams, map[any]any{}), nil),
			1,
			effps,
			nm,
			smap,
			map[any]any{},
		)
		return alPut(smap, xaeEvarKey(nm), xaeEvarList(tparams, pols, nil))
	}
}

// The `!`-prefixed effect parameters of a declaration header as a set.
func xaeEvarEffps(tparams any, acc any) any {
	if (!pairp(tparams)) {
		return acc
	} else if ((alLen(alHead(tparams)) > 0) && (alAt(alHead(tparams), 0) == 33)) {
		return xaeEvarEffps(alTail(tparams), alPut(acc, alHead(tparams), true))
	} else {
		return xaeEvarEffps(alTail(tparams), acc)
	}
}

// Alias-expands each field type so an alias such as `(Cb !e)` contributes its fn type's polarities.
func xaeEvarExpand(ts any, smap any, tpset any, acc any) any {
	if (!pairp(ts)) {
		return reverse(acc)
	} else {
		return xaeEvarExpand(
			alTail(ts),
			smap,
			tpset,
			alCons(xaeExpandType(alHead(ts), smap, tpset, map[any]any{}, map[any]any{}), acc),
		)
	}
}

// Declared field types of a struct's or variant's raw field list (untyped fields contribute nothing).
func xaeFieldTypes(fields any, acc any) any {
	if (!pairp(fields)) {
		return acc
	} else {
		return xaeFieldTypes(
			alTail(fields),
			func() any { if (pairp(alHead(fields)) && pairp(alTail(alHead(fields)))) { return alCons(alHead(alTail(alHead(fields))), acc) }; return acc }(),
		)
	}
}

// Declared field types of every variant of a data declaration.
func xaeVariantFieldTypes(vs any, acc any) any {
	if (!pairp(vs)) {
		return acc
	} else {
		return xaeVariantFieldTypes(
			alTail(vs),
			func() any { if pairp(alHead(vs)) { return xaeFieldTypes(alTail(alHead(vs)), acc) }; return acc }(),
		)
	}
}

// Reads back the optional capability specification xae-split-defun-cap consumes, without validating it twice.
func xaeDefunCapSpec(rest any) any {
	if (pairp(rest) && pairp(alTail(rest))) {
		c0 := alHead(rest)
		if (alTruthy(xaeSymBangP(c0)) || (pairp(c0) && alTruthy(xaeSymBangP(alHead(c0))))) {
			return c0
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Tests whether a surface type expression mentions a `!` uniqueness annotation anywhere inside it. Any `!` type in a
// type position (`!io` or `!vec` as a whole type, a `(!vec T)` head) counts, as in the compiler; only an effect
// argument of a user-declared type (`(Router !io)`, `(Router (!io !fs))`) and a fn effect clause are not annotations.
func xaeTypeHasUniqueP(texpr any) bool {
	if alTruthy(xaeSymBangP(texpr)) {
		return true
	} else if (!pairp(texpr)) {
		return nil
	} else if (!alTruthy(xaeProperListP(texpr))) {
		return (alTruthy(xaeTypeHasUniqueP(alHead(texpr))) || alTruthy(xaeTypeHasUniqueP(alTail(texpr))))
	} else if alTruthy(xaeSymBangP(alHead(texpr))) {
		return true
	} else if alTruthy(xaeT18bDynFormP(texpr)) {
		return xaeT18bDynHasUniqueP(texpr)
	} else if (symbolp(alHead(texpr)) &&
		(!(alHead(texpr) == nil)) &&
		alTruthy(func() any {
			h := stringDowncase(alStr(alHead(texpr)))
			return (alEqual(h, "fn") || alEqual(h, "function"))
		}())) {
		return (alTruthy(xaeTypeListHasUniqueP(
				func() any { if pairp(alTail(texpr)) { return alHead(alTail(texpr)) }; return nil }(),
				nil,
			)) ||
			(pairp(alTail(texpr)) &&
				pairp(alTail(alTail(texpr))) &&
				alTruthy(xaeTypeHasUniqueP(alHead(alTail(alTail(texpr)))))))
	} else if (symbolp(alHead(texpr)) &&
		(!(alHead(texpr) == nil)) &&
		(!alTruthy(xaeBuiltinTypeCtorP(stringDowncase(alStr(alHead(texpr))))))) {
		return xaeTypeListHasUniqueP(alTail(texpr), true)
	} else {
		return xaeTypeListHasUniqueP(texpr, nil)
	}
}

// Tests whether any `(name type)` entry of a signature parameter list has a uniqueness annotation in its type (a
// malformed entry is checked as a whole, as before).
func xaeParamsHaveUniqueP(ps any) bool {
	if (!pairp(ps)) {
		return xaeTypeHasUniqueP(ps)
	} else if (pairp(alHead(ps)) && symbolp(alHead(alHead(ps))) && pairp(alTail(alHead(ps)))) {
		return (alTruthy(xaeTypeHasUniqueP(alTail(alHead(ps)))) || alTruthy(xaeParamsHaveUniqueP(alTail(ps))))
	} else {
		return (alTruthy(xaeTypeHasUniqueP(alHead(ps))) || alTruthy(xaeParamsHaveUniqueP(alTail(ps))))
	}
}

// Element walk of xae-type-has-unique-p; with `eff-ok` an effect-argument element (a user type's `!e` slot) is skipped.
func xaeTypeListHasUniqueP(xs any, effOk bool) bool {
	if (!pairp(xs)) {
		return xaeTypeHasUniqueP(xs)
	} else if (alTruthy(effOk) && alTruthy(xaeEffArgShapeP(alHead(xs)))) {
		return xaeTypeListHasUniqueP(alTail(xs), effOk)
	} else if alTruthy(xaeTypeHasUniqueP(alHead(xs))) {
		return true
	} else {
		return xaeTypeListHasUniqueP(alTail(xs), effOk)
	}
}

// Rejects a uniqueness annotation in a trait method signature: a trait method is dispatched, so no impl could
// honour the affine ownership transfer the annotation promises.
func xaeTraitChkUnique(params any, ret any, mlow string, tname string) bool {
	if (alTruthy(xaeParamsHaveUniqueP(params)) || alTruthy(xaeTypeHasUniqueP(ret))) {
		return xaeRaise(alCat("Trait error: uniqueness annotation ! is not supported in the signature of method ", mlow, " of trait ", tname))
	} else {
		return true
	}
}

// Recognizes the def spellings accepted for an impl method clause.
func xaeImplDefHeadP(hd any) bool {
	return (symbolp(hd) &&
		(!(hd == nil)) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(hd))
			return (alEqual(s, "def") || alEqual(s, "def-") || alEqual(s, "defun") || alEqual(s, "defun-local"))
		}()))
}

// Rejects an impl method whose parameter count differs from the trait signature.
func xaeImplChkArity(params any, rec any, mlow string, tname string, ty string) any {
	n := xaeProperListLenLoop(params, 0)
	if (n == alAt(rec, 5)) {
		return true
	} else {
		return xaeRaise(alCat("Impl error: method ", mlow, " of trait ", tname, " for ", ty, " has the wrong parameter count (takes ", alStr(n), ", trait declares ", alStr(alAt(rec, 5)), ")"))
	}
}

// Tests whether every list in a worklist of type annotation trees is proper: the alias expander walks nested lists
// with car/cdr, so an unvalidated annotation holding a dotted pair anywhere must not reach it.
func xaeTypeTreeProperP(stk any) bool {
	if (!pairp(stk)) {
		return true
	} else if (!pairp(alHead(stk))) {
		return xaeTypeTreeProperP(alTail(stk))
	} else if (xaeProperListLenLoop(alHead(stk), 0) < 0) {
		return nil
	} else {
		return xaeTypeTreeProperP(append(alHead(stk), alTail(stk)))
	}
}

// Recognizes a `(struct X)` reference, the spelling alias expansion writes for a struct type.
func xaeStructRefTypeP(ty any) bool {
	return (pairp(ty) &&
		symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(ty))), "struct") &&
		pairp(alTail(ty)) &&
		(alTail(alTail(ty)) == nil) &&
		symbolp(alHead(alTail(ty))) &&
		(!(alHead(alTail(ty)) == nil)))
}

// Replaces every `(struct X)` reference inside a type expression with `X`, as the compiler's xa-tr-unstruct does
// before it compares signature types (a dotted tail is kept as it is).
func xaeTypeUnstruct(ty any) any {
	if alTruthy(xaeStructRefTypeP(ty)) {
		return alHead(alTail(ty))
	} else if pairp(ty) {
		return xaeTypeUnstructList(ty, nil)
	} else {
		return ty
	}
}

// Spine walk of xae-type-unstruct over the elements of one type expression.
func xaeTypeUnstructList(xs any, acc any) any {
	if pairp(xs) {
		return xaeTypeUnstructList(alTail(xs), alCons(xaeTypeUnstruct(alHead(xs)), acc))
	} else {
		return xaeRevOnto(acc, xs)
	}
}

// Alias-expanded, struct-unwrapped and refinement-stripped form of one side of an impl signature check, the type the
// compiler's xa-tr-exp-ty gives it after desugaring refinements into contracts, with record fields in canonical key
// order (records are field-order insensitive). A malformed annotation comes back unexpanded (the expander leaves it
// to validation). The variables of `tpset` (a parameterized impl's own) shadow aliases of the same name, as in the
// compiler.
func xaeImplSigType(texpr any, smap any, tpset any) any {
	return xaeT15CanonTy(
		xaeT12Unrefine(
			xaeTypeUnstruct(xaeExpandType(texpr, smap, tpset, map[any]any{}, map[any]any{})),
			smap,
		),
	)
}

// Rejects an impl parameter or return type that is not the trait signature type with the type parameter bound
// to the impl's concrete type. Both sides are compared as the compiler's xa-tr-ty-key compares them, by the
// case-insensitive structure of their alias-expanded, struct-unwrapped forms: aliases and `(struct X)` spellings
// agree, while a different type and a malformed one (`(fn i64 str)`, `(fn i64)`, `(list Bogus 1 2)`, `(1 2)`, an
// annotation holding a dotted pair) never equal the validated trait type and are the compiler's mismatch, reported
// before any later parameter validation. An alias arity error in the annotation is raised by the expansion, as
// in the compiler. `pre` names the offending position and `verb` carries the compiler's wording for it. Wave-T11
// makes positively occurring effect arguments covariant: an impl return may narrow the trait's effects and an impl
// parameter may widen them (xae-ty-flows-p), so only the unsound direction is the mismatch. As in the compiler, the
// trait type is alias-expanded with its own parameter shadowing aliases before the target is substituted, and the
// impl's variables `btp` shadow aliases on the impl side.
func xaeImplChkType(actual any, expected any, pre string, verb string, tname string, ty string, tp string, tysym any, smap any, isRet bool, btp any) any {
	want := xaeImplSigType(
		xaeSubstTparam(
			xaeExpandType(
				xaeT15rStripRefine(expected, smap, alPut(map[any]any{}, tp, true)),
				smap,
				alPut(map[any]any{}, tp, true),
				map[any]any{},
				map[any]any{},
			),
			tp,
			tysym,
		),
		smap,
		btp,
	)
	if (alTruthy(xaeTypeTreeProperP([]any{actual})) &&
		alTruthy(func() any {
			got := xaeImplSigType(xaeT15rStripRefine(actual, smap, btp), smap, btp)
			if alTruthy(isRet) {
				return xaeTyFlowsP(got, want, smap)
			} else {
				return xaeTyFlowsP(want, got, smap)
			}
		}())) {
		return true
	} else {
		return xaeRaise(alCat("Impl error: ", pre, " of trait ", tname, " for ", ty, " ", verb, " ", xaeFormatSexp(want), ", got ", xaeFormatSexp(actual)))
	}
}

// Checks each parameter type of an impl method against the substituted trait signature in declaration order.
// A `(name type pred)` entry is an inline parameter refinement (Wave-T11): its type is checked here and the
// predicate becomes a `requires` of the lowered method, exactly as it does on a plain typed `def`.
func xaeImplChkParamTypes(ps any, sigs any, mlow string, tname string, ty string, tp string, tysym any, smap any, btp any) any {
	if ((!pairp(ps)) || (!pairp(sigs))) {
		return true
	} else if ((!pairp(alHead(ps))) ||
		(!(alTruthy(func() any {
			pn := xaeProperListLenLoop(alHead(ps), 0)
			return ((pn == 2) || ((pn == 3) && pairp(nth(2, alHead(ps)))))
		}()))) ||
		(!symbolp(alHead(alHead(ps)))) ||
		(alHead(alHead(ps)) == nil)) {
		return xaeRaise(alCat("Impl error: method ", mlow, " of trait ", tname, " for ", ty, " requires typed parameters"))
	} else {
		xaeImplChkType(
			alHead(alTail(alHead(ps))),
			alHead(alTail(alHead(sigs))),
			alCat("parameter ", stringDowncase(alStr(alHead(alHead(ps)))), " of method ", mlow),
			"must have type",
			tname,
			ty,
			tp,
			tysym,
			smap,
			nil,
			btp,
		)
		return xaeImplChkParamTypes(alTail(ps), alTail(sigs), mlow, tname, ty, tp, tysym, smap, btp)
	}
}

// Tests whether a parameter list binds the name `result`, the name contracts give the return value: a trait or impl
// method parameter so named would be read by every `ensures` clause instead of the return value.
func xaeParamsBindResultP(ps any) bool {
	if (!pairp(ps)) {
		return nil
	} else if (symbolp(alHead(ps)) &&
		(!(alHead(ps) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(ps))), "result")) {
		return true
	} else if (pairp(alHead(ps)) &&
		symbolp(alHead(alHead(ps))) &&
		(!(alHead(alHead(ps)) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(alHead(ps)))), "result")) {
		return true
	} else {
		return xaeParamsBindResultP(alTail(ps))
	}
}

// Positional `let` bindings carrying a trait method's parameters onto one impl's: `(x n)` binds the trait's name
// `x` to the impl parameter `n` in the same slot. Slots whose names agree, and `result`, need no binding.
func xaeTraitCtrBinds(tps any, ips any, acc any) any {
	if ((!pairp(tps)) || (!pairp(ips))) {
		return reverse(acc)
	} else {
		tq := alHead(tps)
		iq := alHead(ips)
		tn := func() any { if (pairp(tq) && symbolp(alHead(tq)) && (!(alHead(tq) == nil))) { return alHead(tq) }; return nil }()
		in := func() any { if (pairp(iq) && symbolp(alHead(iq)) && (!(alHead(iq) == nil))) { return alHead(iq) }; return nil }()
		return xaeTraitCtrBinds(
			alTail(tps),
			alTail(ips),
			func() any {
				if ((tn == nil) ||
					(in == nil) ||
					alEqual(stringDowncase(alStr(tn)), stringDowncase(alStr(in))) ||
					alEqual(stringDowncase(alStr(tn)), "result")) {
					return acc
				} else {
					return alCons([]any{tn, in}, acc)
				}
			}(),
		)
	}
}

// Wraps each contract predicate in the `let` of `binds` (when there is any).
func xaeTraitWrapPreds(ps any, binds any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		return xaeTraitWrapPreds(
			alTail(ps),
			binds,
			alCons(func() any { if (binds == nil) { return alHead(ps) }; return []any{alSym("let"), binds, alHead(ps)} }(), acc),
		)
	}
}

// The predicates of every `requires` (kind "requires") or `ensures` clause of a trait method, in order, each in
// scope of the trait's parameter names bound to the impl's: capture-free by construction, the meaning the
// compiler and alien-lean's capture-avoiding substitution give the same contract.
func xaeTraitCtrPreds(cs any, kind string, binds any, acc any) any {
	if (!pairp(cs)) {
		return reverse(acc)
	} else if (pairp(alHead(cs)) &&
		symbolp(alHead(alHead(cs))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(cs)))), kind)) {
		return xaeTraitCtrPreds(
			alTail(cs),
			kind,
			binds,
			xaeRevAppend(xaeTraitWrapPreds(alTail(alHead(cs)), binds, nil), acc),
		)
	} else {
		return xaeTraitCtrPreds(alTail(cs), kind, binds, acc)
	}
}

// Rejects an impl whose return does not carry exactly the signature predicate of the trait method's return, as the
// compiler's signature check does: a plain two-element `-> (T pred)` predicate is part of a method signature, never
// carried onto an impl, so an impl declared `-> T` was accepted with the trait's predicate silently dropped, and an impl
// declared `-> (i64 (> result 0))` against a trait's `-> i64` or `-> Even` was accepted though every compiled build
// refuses it. A refinement (`-> Even`, `-> (i64 r (> r 0))`) is an `ensures`, never part of the signature. The trait's
// return is read in the trait's own type scope, where its parameter `a` never names a refined alias `A`.
func xaeImplChkRetPred(rawret any, tret any, mlow string, tname string, ty string, tp string, tysym any, smap any, btp any) any {
	if alEqual(xaeT12SigPred(rawret, smap, btp), xaeT12SigPred(tret, smap, alPut(btp, tp, true))) {
		return true
	} else {
		return xaeRaise(alCat("Impl error: method ", mlow, " of trait ", tname, " for ", ty, " must return ", xaeFormatSexp(xaeSubstTparam(tret, tp, tysym)), ", got ", xaeFormatSexp(rawret)))
	}
}

// The predicate a `->` return keeps in a method signature: that of the plain two-element Wave-T11 `(T pred)` shape,
// nil for a refinement the compiler carries as an `ensures` instead (`xae-t12-trait-ret`) and for any other return.
func xaeT12SigPred(rawret any, smap any, tpset any) any {
	if (xaeT12TraitRet(rawret, smap, tpset) == nil) {
		return alTail(xaeSplitRetRefinementTp(rawret, smap, tpset))
	} else {
		return nil
	}
}

// Rejects an impl method parameter named like a function the trait's carried `requires` / `ensures` clauses call, or
// like any other free name they read, with the compiler's diagnostic (`xa-tr-chk-ctr-capture`): the clauses run inside
// the impl, where that parameter shadows the name, so a trait method refined with `Even` (or written `(requires (even-p
// y))` or `(requires (funcall even-p y))`) reached an impl parameter `even-p` instead. A trait parameter's name is
// exempt: the carried clause rebinds it to the impl argument in its slot.
func xaeTraitChkCtrCapture(cs any, tps any, ips any, mlow string, tname string, ty string, smap any) any {
	tset := xaeT12FvAddNames(tps, map[any]any{})
	iset := xaeT12FvAddNames(ips, map[any]any{})
	hit := xaeTraitCaptureHit(cs, tset, iset, smap, nil)
	vhit := func() any { if (hit == nil) { return xaeTraitCaptureHit(cs, tset, iset, smap, true) }; return nil }()
	if ((hit == nil) && (vhit == nil)) {
		return true
	} else {
		return xaeRaise(alCat("Impl error: a contract of method ", mlow, " of trait ", tname, " carried onto its impl for ", ty, func() any { if (hit == nil) { return " references " }; return " calls " }(), func() any { if (hit == nil) { return vhit }; return hit }(), ", which an impl parameter of the same name shadows there; rename that parameter"))
	}
}

// First function name a `requires` / `ensures` clause of `cs` calls (or, with `refs`, first free name it calls or reads)
// that `iset` binds and `tset` does not, or nil.
func xaeTraitCaptureHit(cs any, tset any, iset any, smap any, refs bool) any {
	if (!pairp(cs)) {
		return nil
	} else if (pairp(alHead(cs)) &&
		symbolp(alHead(alHead(cs))) &&
		(!(alHead(alHead(cs)) == nil)) &&
		alTruthy(func() any {
			h := stringDowncase(alStr(alHead(alHead(cs))))
			return (alEqual(h, "requires") || alEqual(h, "ensures"))
		}())) {
		ns := func() any { if alTruthy(refs) { return xaeT12FreeRefs(alTail(alHead(cs)), smap, map[any]any{}) }; return xaeT12HyHeads(alTail(alHead(cs)), smap, map[any]any{}) }()
		hit := xaeTraitCaptureKey(mapKeys(ns), tset, iset)
		if (hit == nil) {
			return xaeTraitCaptureHit(alTail(cs), tset, iset, smap, refs)
		} else {
			return hit
		}
	} else {
		return xaeTraitCaptureHit(alTail(cs), tset, iset, smap, refs)
	}
}

// First key of `ks` that `iset` binds and `tset` does not, or nil.
func xaeTraitCaptureKey(ks any, tset any, iset any) any {
	if (!pairp(ks)) {
		return nil
	} else if (alHas(iset, alHead(ks)) && (!(alHas(tset, alHead(ks))))) {
		return alHead(ks)
	} else {
		return xaeTraitCaptureKey(alTail(ks), tset, iset)
	}
}

// Builds the closure of one `(def m ((x T) ...) -> R body ...)` impl clause after checking it against the trait
// signature, giving it the same runtime parameter and return guards an ordinary typed def gets. `btp` is the type
// scope of a parameterized impl's type parameters (and a default body's trait parameter). Its declared effects must
// equal the trait method's as a set (compiler parity; covariance applies to effect type arguments only). Its own
// `requires`/`ensures`/`decreases` clauses are split off like a def's, and the trait's contracts (renamed onto the
// impl's parameters) precede them, so `--check-contracts` checks an impl exactly as the compiler does.
func xaeImplBuildMethod(dform any, rec any, tname string, ty string, tysym any, tp string, btp any, genv any) any {
	n := xaeProperListLenLoop(dform, 0)
	if ((n < 4) || (!alTruthy(xaeImplDefHeadP(alHead(dform))))) {
		return xaeRaise(alCat("Impl error: impl of trait ", tname, " for ", ty, " expects (def <method> ((x T) ...) -> R body ...)"))
	} else {
		hdr := alHead(alTail(dform))
		params := nth(2, dform)
		after := alTail(alTail(alTail(dform)))
		mlow := alAt(rec, 0)
		if ((!symbolp(hdr)) || (hdr == nil)) {
			return xaeRaise(alCat("Impl error: impl method of trait ", tname, " for ", ty, " must have a plain name"))
		} else if (!(alEqual(xaeBaseName(stringDowncase(alStr(hdr))), xaeBaseName(mlow)))) {
			return xaeRaise(alCat("Impl error: expected method ", mlow, " of trait ", tname))
		} else if alTruthy(xaeParamsBindResultP(params)) {
			return xaeRaise(alCat("Impl error: method ", mlow, " of trait ", tname, " for ", ty, " may not name a parameter result (result names the return value in contracts)"))
		} else if (!(pairp(after) &&
			symbolp(alHead(after)) &&
			alEqual(stringDowncase(alStr(alHead(after))), "->") &&
			pairp(alTail(after)) &&
			pairp(alTail(alTail(after))))) {
			return xaeRaise(alCat("Impl error: method ", mlow, " of trait ", tname, " for ", ty, " requires a -> return type and a body"))
		} else {
			smap := xaeGenvStructs(genv)
			rawret := alHead(alTail(after))
			rpair := xaeSplitRetRefinement(rawret, smap, btp)
			ret := alHead(rpair)
			rpred := alTail(rpair)
			rem := xaeSplitDefunCap(alTail(alTail(after)), map[any]any{})
			cinfo := xaeSplitContractsLoop(rem, nil, nil, nil)
			body := alAt(cinfo, 3)
			binds := xaeTraitCtrBinds(alAt(rec, 1), params, nil)
			tctrs := func() any { if (alLen(rec) >= 7) { return alAt(rec, 6) }; return nil }()
			_cc := xaeTraitChkCtrCapture(tctrs, alAt(rec, 1), params, mlow, tname, ty, smap)
			treqs := xaeTraitCtrPreds(tctrs, "requires", binds, nil)
			tens := xaeTraitCtrPreds(tctrs, "ensures", binds, nil)
			_ar := xaeImplChkArity(params, rec, mlow, tname, ty)
			_pt := xaeImplChkParamTypes(params, alAt(rec, 1), mlow, tname, ty, tp, tysym, smap, btp)
			_rt := xaeImplChkType(
				ret,
				alHead(xaeSplitRetRefinement(alAt(rec, 2), smap, btp)),
				alCat("method ", mlow),
				"must return",
				tname,
				ty,
				tp,
				tysym,
				smap,
				true,
				btp,
			)
			_r2 := xaeImplChkRetPred(rawret, alAt(rec, 2), mlow, tname, ty, tp, tysym, smap, btp)
			_ec := func() any { if alTruthy(xaeEffSameP(xaeDefunCapSpec(alTail(alTail(after))), alAt(rec, 3))) { return true }; return xaeRaise(alCat("Impl error: method ", mlow, " of trait ", tname, " for ", ty, " declares effects that differ from the trait")) }()
			pinfo := xaeParseParamsWithReqs(params, "impl method", smap, btp, map[any]any{})
			_rv := func() any { if (alAt(pinfo, 2) >= 0) { return xaeRaise(alCat("Impl error: method ", mlow, " of trait ", tname, " cannot take &rest parameters")) }; return true }()
			reqs := append(alAt(pinfo, 1), append(treqs, alAt(cinfo, 0)))
			ens := append(
				tens,
				append(alAt(cinfo, 1), func() any { if (rpred == nil) { return nil }; return []any{rpred} }()),
			)
			decs := alAt(cinfo, 2)
			_bv := xaeValidateExprsTypes(body, smap, btp, map[any]any{})
			_qv := xaeValidateExprsTypes(reqs, smap, btp, map[any]any{})
			_ev := xaeValidateExprsTypes(ens, smap, btp, map[any]any{})
			_dv := xaeValidateExprsTypes(decs, smap, btp, map[any]any{})
			sh0 := xaeXatShadowParams(params, map[any]any{}, btp, smap)
			_au := xaeXatAuditDefParts(body, reqs, ens, decs, sh0, xaeXatDeclTyname(ret, btp, smap), smap, nil)
			return xaeMakeCloTrc(
				alAt(pinfo, 0),
				body,
				func() any { if (alLen(btp) == 0) { return nil }; return []any{alCons(alSym("__xa_tscope"), alCons(btp, map[any]any{}))} }(),
				genv,
				mlow,
				reqs,
				ens,
				decs,
				xaeOptPts(xaeParamsPtypes(params, btp, smap)),
				xaeRetMarker(ret, btp, smap),
				-1,
				xaeCapsSpecMask(xaeDefunCapSpec(alTail(alTail(after))), map[any]any{}, true),
			)
		}
	}
}

// Builds the method-name set of an impl and defines each method closure in the global binding map, rejecting
// unknown method names and duplicate definitions.
func xaeImplMethodsLoop(dfs any, trec any, tname string, ty string, tysym any, tp string, btp any, genv any, acc any) any {
	if (dfs == nil) {
		return alValues(acc, genv)
	} else if (!pairp(dfs)) {
		return xaeRaise(alCat("Impl error: malformed impl of trait ", tname, " for ", ty))
	} else {
		dform := alHead(dfs)
		mraw := func() any {
			if (pairp(dform) &&
				pairp(alTail(dform)) &&
				symbolp(alHead(alTail(dform))) &&
				(!(alHead(alTail(dform)) == nil))) {
				return stringDowncase(alStr(alHead(alTail(dform))))
			} else {
				return ""
			}
		}()
		rec := func() any { if alEqual(mraw, "") { return nil }; return xaeTraitMethodRec(alAt(trec, 2), mraw) }()
		mnm := func() any { if (rec == nil) { return mraw }; return alAt(rec, 0) }()
		if alEqual(mraw, "") {
			return xaeRaise(alCat("Impl error: malformed method clause in impl of trait ", tname, " for ", ty))
		} else if (rec == nil) {
			return xaeRaise(alCat("Impl error: trait ", tname, " has no method ", mraw))
		} else if alHas(acc, alSym(mnm)) {
			return xaeRaise(alCat("Impl error: duplicate method ", mnm, " in impl of trait ", tname, " for ", ty))
		} else {
			clo := xaeImplBuildMethod(dform, rec, tname, ty, tysym, tp, btp, genv)
			return xaeImplMethodsLoop(
				alTail(dfs),
				trec,
				tname,
				ty,
				tysym,
				tp,
				btp,
				xaeEnvDefineGlobal(
					alSym(xaeXatImplName(tname, ty, mnm)),
					clo,
					xaeEnvDefineGlobal(xaeImplFnSym(tname, ty, mnm), clo, genv),
				),
				alPut(acc, alSym(mnm), true),
			)
		}
	}
}

// Substitutes the trait's type parameter inside the type of every `(name type)` parameter (never inside a name).
func xaeSubstParamTypes(ps any, tp string, tysym any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xaeSubstParamTypes(
			alTail(ps),
			tp,
			tysym,
			alCons(func() any { if (pairp(p) && pairp(alTail(p))) { return alCons(alHead(p), alCons(xaeSubstTparam(alHead(alTail(p)), tp, tysym), alTail(alTail(p)))) }; return p }(), acc),
		)
	}
}

// The impl clause a trait's default method stands for at one impl: `(def m <params> -> <ret> [eff] body ...)` with
// the trait's type parameter bound to the impl target in its signature.
func xaeTraitDefaultForm(rec any, tp string, tysym any) any {
	dflt := alAt(rec, 7)
	return append(
		[]any{
			alSym("def"),
			alSym(alAt(rec, 0)),
			xaeSubstParamTypes(alAt(rec, 1), tp, tysym, nil),
			alSym("->"),
			xaeSubstTparam(alAt(rec, 2), tp, tysym),
		},
		append(alAt(dflt, 0), alAt(dflt, 1)),
	)
}

// Inherits every default method an impl omits: each is built as the impl's own clause (same checks, guards and
// published names), and a method the impl defines overrides its default.
func xaeImplFillDefaults(ms any, tname string, ty string, tysym any, tp string, btp any, genv any, tbl any) (any, any) {
	if (!pairp(ms)) {
		return tbl, genv
	} else {
		rec := alHead(ms)
		mnm := alAt(rec, 0)
		if (alHas(tbl, alSym(mnm)) || (alLen(rec) < 8) || (!(vecp(alAt(rec, 7))))) {
			return xaeImplFillDefaults(alTail(ms), tname, ty, tysym, tp, btp, genv, tbl)
		} else {
			clo := xaeImplBuildMethod(
				xaeT21nDefaultForm(rec, tp, tysym, tname, ty, xaeGenvStructs(genv)),
				rec,
				tname,
				ty,
				tysym,
				tp,
				alPut(btp, tp, true),
				genv,
			)
			return xaeImplFillDefaults(
				alTail(ms),
				tname,
				ty,
				tysym,
				tp,
				btp,
				xaeEnvDefineGlobal(
					alSym(xaeXatImplName(tname, ty, mnm)),
					clo,
					xaeEnvDefineGlobal(xaeImplFnSym(tname, ty, mnm), clo, genv),
				),
				alPut(tbl, alSym(mnm), true),
			)
		}
	}
}

// True when every method of a trait carries a default body, so an impl block may define none of them.
func xaeTraitAllDefaultP(ms any) bool {
	if (!pairp(ms)) {
		return true
	} else if ((alLen(alHead(ms)) >= 8) && vecp(alAt(alHead(ms), 7))) {
		return xaeTraitAllDefaultP(alTail(ms))
	} else {
		return nil
	}
}

// Rejects an impl whose target lacks an impl of a direct supertrait (each supertrait impl is itself checked against
// its own supertraits, so the whole chain holds).
func xaeImplChkSupers(sups any, tname string, ty string, smap any) bool {
	if (!pairp(sups)) {
		return true
	} else if (xaeTraitResolveName(alHead(sups), ty, smap) == nil) {
		return xaeRaise(alCat("Impl error: impl of trait ", tname, " for ", ty, " requires an impl of supertrait ", alHead(sups), " for ", ty))
	} else {
		return xaeImplChkSupers(alTail(sups), tname, ty, smap)
	}
}

// Records an impl whose supertraits must have impls once every top-level impl is registered (impls are evaluated in
// source order, so the check is deferred to xae-impl-chk-pending and declaration order never matters).
func xaeImplDeferSupers(sups any, tname string, ty string, smap any) any {
	if (!pairp(sups)) {
		return smap
	} else {
		return alPut(smap, alSym("__xat_pending_sup"), alCons([]any{tname, ty, sups}, alMapGetOr(smap, alSym("__xat_pending_sup"), nil)))
	}
}

// End-of-load supertrait audit over every deferred impl, in source order.
func xaeImplChkPending(ps any, smap any) bool {
	if (!pairp(ps)) {
		return true
	} else {
		xaeImplChkSupers(alAt(alHead(ps), 2), alAt(alHead(ps), 0), alAt(alHead(ps), 1), smap)
		return xaeImplChkPending(alTail(ps), smap)
	}
}

// Picks elements from `xs` at 0-based indices `idxs` in order for index-mapped supertrait obligations.
// local
func xaeT15PickIdxs(xs any, idxs any, acc any) any {
	if (!pairp(idxs)) {
		return reverse(acc)
	} else {
		return xaeT15PickIdxs(xs, alTail(idxs), alCons(xaeListNth(xs, alHead(idxs)), acc))
	}
}

// True when `want` is in `trs` or in the transitive supertraits of any trait in `trs`.
// local
func xaeT15TraitsCoverP(trs any, want string, smap any, depth int64) bool {
	if ((!pairp(trs)) || (depth > 16)) {
		return nil
	} else if alEqual(alHead(trs), want) {
		return true
	} else {
		trec := xaeLookupTrait(alHead(trs), smap)
		sups := func() any { if ((!(trec == nil)) && (alLen(trec) >= 4)) { return alAt(trec, 3) }; return nil }()
		if alTruthy(xaeT15TraitsCoverP(sups, want, smap, alWrap((depth + 1)))) {
			return true
		} else {
			return xaeT15TraitsCoverP(alTail(trs), want, smap, depth)
		}
	}
}

// Expands non-variable type aliases on a single target expression while leaving impl variables intact.
// local
func xaeT15ExpandReqTy(ty any, tpset any, smap any) any {
	if (symbolp(ty) && (!(ty == nil)) && alHas(tpset, stringDowncase(alStr(ty)))) {
		return ty
	} else {
		return xaeExpandType(ty, smap, tpset, map[any]any{}, map[any]any{})
	}
}

// Expands non-variable elements across a target tuple.
// local
func xaeT15ExpandReqTuple(xs any, tpset any, smap any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xaeT15ExpandReqTuple(
			alTail(xs),
			tpset,
			smap,
			alCons(xaeT15ExpandReqTy(alHead(xs), tpset, smap), acc),
		)
	}
}

// True when every element of `xs` is a concrete symbol not in `tpset`.
// local
func xaeT15AllConcSymsP(xs any, tpset any) bool {
	if (!pairp(xs)) {
		return true
	} else if (symbolp(alHead(xs)) &&
		(!(alHead(xs) == nil)) &&
		(!(alHas(tpset, stringDowncase(alStr(alHead(xs))))))) {
		return xaeT15AllConcSymsP(alTail(xs), tpset)
	} else {
		return nil
	}
}

// Binds constructor pattern variables `vars` to argument types `args` in `sub`.
// local
func xaeT15BindPatVars(vars any, args any, sub any) any {
	if ((!pairp(vars)) || (!pairp(args))) {
		return sub
	} else {
		return xaeT15BindPatVars(alTail(vars), alTail(args), alPut(sub, alHead(vars), alHead(args)))
	}
}

// Matches a registered impl pattern tuple `epats` against `req`, returning `(values ok sub)`.
// local
func xaeT15MatchEpats(epats any, req any, tpset any, smap any, sub any) any {
	if ((epats == nil) && (req == nil)) {
		return alValues(true, sub)
	} else if ((epats == nil) || (req == nil)) {
		return alValues(nil, sub)
	} else {
		pat := alHead(epats)
		k := alAt(pat, 0)
		a := xaeT15ExpandReqTy(alHead(req), tpset, smap)
		if alEq(k, alSym("var")) {
			return xaeT15MatchEpats(alTail(epats), alTail(req), tpset, smap, alPut(sub, alAt(pat, 1), a))
		} else if alEq(k, alSym("conc")) {
			if (symbolp(a) &&
				(!(a == nil)) &&
				(!(alHas(tpset, stringDowncase(alStr(a))))) &&
				alEqual(stringDowncase(alStr(a)), alAt(pat, 1))) {
				return xaeT15MatchEpats(alTail(epats), alTail(req), tpset, smap, sub)
			} else {
				return alValues(nil, sub)
			}
		} else if alEq(k, alSym("ctor")) {
			if (pairp(a) &&
				alTruthy(xaeProperListP(a)) &&
				symbolp(alHead(a)) &&
				(!(alHead(a) == nil)) &&
				alEqual(stringDowncase(alStr(alHead(a))), alAt(pat, 1)) &&
				(xaeProperListLenLoop(alTail(a), 0) == xaeProperListLenLoop(alAt(pat, 2), 0))) {
				return xaeT15MatchEpats(
					alTail(epats),
					alTail(req),
					tpset,
					smap,
					xaeT15BindPatVars(alAt(pat, 2), alTail(a), sub),
				)
			} else {
				return alValues(nil, sub)
			}
		} else {
			return alValues(nil, sub)
		}
	}
}

// Checks every trait in `trs` is entailed for single type `ty` under `tpset`/`cns`.
// local
func xaeT15EntailTyTraitsP(trs any, ty any, tpset any, cns any, smap any, depth int64) bool {
	if (!pairp(trs)) {
		return true
	} else if alTruthy(xaeT15EntailTupleP(alHead(trs), []any{ty}, tpset, cns, smap, depth)) {
		return xaeT15EntailTyTraitsP(alTail(trs), ty, tpset, cns, smap, depth)
	} else {
		return nil
	}
}

// Checks every element constraint `(var tr ...)` of a matched parameterized impl against `sub`.
// local
func xaeT15EntailCnsP(ecns any, sub any, tpset any, cns any, smap any, depth int64) bool {
	if (!pairp(ecns)) {
		return true
	} else if alTruthy(xaeT15EntailTyTraitsP(
		alTail(alHead(ecns)),
		alGet(sub, alHead(alHead(ecns))),
		tpset,
		cns,
		smap,
		depth,
	)) {
		return xaeT15EntailCnsP(alTail(ecns), sub, tpset, cns, smap, depth)
	} else {
		return nil
	}
}

// Checks Wave-T11 parameterized impl element trait lists against constructor argument types.
// local
func xaeT15EntailParArgsP(args any, traitsList any, tpset any, cns any, smap any, depth int64) bool {
	if ((!pairp(args)) || (!pairp(traitsList))) {
		return true
	} else if alTruthy(xaeT15EntailTyTraitsP(alHead(traitsList), alHead(args), tpset, cns, smap, depth)) {
		return xaeT15EntailParArgsP(alTail(args), alTail(traitsList), tpset, cns, smap, depth)
	} else {
		return nil
	}
}

// Searches T15 `__impl_pats` entries for a matching impl whose own element constraints hold under `tpset`/`cns`.
// local
func xaeT15EntailPatsLoop(entries any, req any, tpset any, cns any, smap any, depth int64) bool {
	if (!pairp(entries)) {
		return nil
	} else {
		e := alHead(entries)
		ok, sub := xaeT15MatchEpats(alAt(e, 1), req, tpset, smap, map[any]any{})
		if (alTruthy(ok) &&
			alTruthy(xaeT15EntailCnsP(alAt(e, 2), sub, tpset, cns, smap, alWrap((depth + 1))))) {
			return true
		} else {
			return xaeT15EntailPatsLoop(alTail(entries), req, tpset, cns, smap, depth)
		}
	}
}

// Lowercases concrete symbol elements into a list of strings for tuple-key lookup.
// local
func xaeT15ReqSymStrs(xs any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xaeT15ReqSymStrs(alTail(xs), alCons(stringDowncase(alStr(alHead(xs))), acc))
	}
}

// True when target tuple `req` implements trait `tr` under impl variables `tpset` and bounds `cns`.
// local
func xaeT15EntailTupleP(tr string, req any, tpset any, cns any, smap any, depth int64) bool {
	if ((depth > 16) || (!pairp(req))) {
		return nil
	} else if (alTail(req) == nil) {
		ty := xaeT15ExpandReqTy(alHead(req), tpset, smap)
		if (symbolp(ty) && (!(ty == nil)) && alHas(tpset, stringDowncase(alStr(ty)))) {
			return xaeT15TraitsCoverP(xaeTconTraitsOf(cns, stringDowncase(alStr(ty))), tr, smap, 0)
		} else if (symbolp(ty) && (!(ty == nil))) {
			return ((!(xaeTraitResolveName(tr, stringDowncase(alStr(ty)), smap) == nil)) ||
				alTruthy(xaeT15EntailPatsLoop(
					alMapGetOr(smap, alSym(alCat("__impl_pats:", tr)), nil),
					[]any{ty},
					tpset,
					cns,
					smap,
					depth,
				)))
		} else if (pairp(ty) && alTruthy(xaeProperListP(ty)) && symbolp(alHead(ty)) && (!(alHead(ty) == nil))) {
			ctor := stringDowncase(alStr(alHead(ty)))
			par := alGet(smap, xaeImplParKey(tr, ctor))
			if ((!(par == nil)) &&
				(xaeProperListLenLoop(alAt(par, 1), 0) == xaeProperListLenLoop(alTail(ty), 0)) &&
				alTruthy(xaeT15EntailParArgsP(alTail(ty), alAt(par, 2), tpset, cns, smap, alWrap((depth + 1))))) {
				return true
			} else {
				return xaeT15EntailPatsLoop(
					alMapGetOr(smap, alSym(alCat("__impl_pats:", tr)), nil),
					[]any{ty},
					tpset,
					cns,
					smap,
					depth,
				)
			}
		} else {
			return nil
		}
	} else {
		ereq := xaeT15ExpandReqTuple(req, tpset, smap, nil)
		return ((alTruthy(xaeT15AllConcSymsP(ereq, tpset)) &&
				(!(xaeLookupImpl(tr, xaeT15TupleKey(xaeT15ReqSymStrs(ereq, nil)), smap) == nil))) ||
			alTruthy(xaeT15EntailPatsLoop(
				alMapGetOr(smap, alSym(alCat("__impl_pats:", tr)), nil),
				ereq,
				tpset,
				cns,
				smap,
				depth,
			)))
	}
}

// Checks all index-mapped supertrait obligations of one Wave-T15 impl.
// local
func xaeT15ChkPendingSupers(smaps any, tname string, targets any, tpset any, cns any, smap any) bool {
	if (!pairp(smaps)) {
		return true
	} else {
		sm := alHead(smaps)
		slow := alHead(sm)
		req := xaeT15PickIdxs(targets, alTail(sm), nil)
		if alTruthy(xaeT15EntailTupleP(slow, req, tpset, cns, smap, 0)) {
			return xaeT15ChkPendingSupers(alTail(smaps), tname, targets, tpset, cns, smap)
		} else {
			return xaeRaise(alCat("Impl error: ", func() any { if (alTail(req) == nil) { return alCat("type ", xaeFormatSexp(alHead(req))) }; return alCat("types ", xaeFormatSexp(req)) }(), " must implement supertrait ", slow, " required by ", tname))
		}
	}
}

// Checks one associated type's declared trait bounds against the type an impl bound it to.
// local
func xaeT15ChkOneAbound(bnds any, anm string, tname string, key string, bty any, tpset any, cns any, smap any) bool {
	if (!pairp(bnds)) {
		return true
	} else if alTruthy(xaeT15EntailTupleP(alHead(bnds), []any{bty}, tpset, cns, smap, 0)) {
		return xaeT15ChkOneAbound(alTail(bnds), anm, tname, key, bty, tpset, cns, smap)
	} else {
		return xaeRaise(alCat("Impl error: associated type ", anm, " of impl of trait ", tname, " for ", key, " is bound to ", xaeFormatSexp(bty), ", which does not implement its bound ", alHead(bnds)))
	}
}

// Checks all declared associated-type bounds for one Wave-T15 impl.
// local
func xaeT15ChkPendingAbounds(assocs any, tname string, key string, abinds any, tpset any, cns any, smap any) bool {
	if (!pairp(assocs)) {
		return true
	} else {
		a := alHead(assocs)
		anm := alAt(a, 0)
		bnds := alAt(a, 1)
		bty := func() any { if alHas(abinds, anm) { return alGet(abinds, anm) }; return alGet(abinds, xaeBaseName(anm)) }()
		if (pairp(bnds) && (!(bty == nil))) {
			xaeT15ChkOneAbound(bnds, anm, tname, key, bty, tpset, cns, smap)
		} else {
			_ = true
		}
		return xaeT15ChkPendingAbounds(alTail(assocs), tname, key, abinds, tpset, cns, smap)
	}
}

// End-of-load audit verifying index-mapped supertraits and associated-type bounds for every Wave-T15 impl.
func xaeT15ChkPending(ps any, smap any) bool {
	if (!pairp(ps)) {
		return true
	} else {
		p := alHead(ps)
		tname := alAt(p, 0)
		key := alAt(p, 1)
		targets := alAt(p, 2)
		tpset := alAt(p, 3)
		cns := alAt(p, 4)
		abinds := alAt(p, 5)
		trec := alAt(p, 6)
		smaps := func() any { if (alLen(trec) >= 7) { return alAt(trec, 6) }; return nil }()
		assocs := xaeT15TrecAssocs(trec)
		xaeT15ChkPendingSupers(smaps, tname, targets, tpset, cns, smap)
		xaeT15ChkPendingAbounds(assocs, tname, key, abinds, tpset, cns, smap)
		return xaeT15ChkPending(alTail(ps), smap)
	}
}

// Shared tail of plain and parameterized impls: method clauses, inherited defaults, completeness, then registration
// of the method table (and of a parameterized impl's element constraints `par`) plus the deferred supertrait audit.
func xaeImplFinish(dfs any, trec any, tname string, ty string, tysym any, btp any, par any, genv any) (any, any) {
	smap := xaeGenvStructs(genv)
	_nm := func() any { if ((!pairp(dfs)) && (!(alTruthy(xaeTraitAllDefaultP(alAt(trec, 2)))))) { return xaeRaise(alCat("Impl error: impl of trait ", tname, " for ", ty, " defines no methods")) }; return true }()
	tbl, g1 := xaeImplMethodsLoop(dfs, trec, tname, ty, tysym, alAt(trec, 1), btp, genv, map[any]any{})
	tbl2, g2 := xaeImplFillDefaults(alAt(trec, 2), tname, ty, tysym, alAt(trec, 1), btp, g1, tbl)
	_cc := xaeImplChkComplete(alAt(trec, 2), tbl2, tname, ty)
	s2 := xaeImplDeferSupers(
		func() any { if (alLen(trec) >= 4) { return alAt(trec, 3) }; return nil }(),
		tname,
		ty,
		alPut(xaeGenvStructs(g2), xaeImplKey(tname, ty), tbl2),
	)
	return alSym(alCat(tname, "/", ty)), xaeGenvWithStructs(
		g2,
		func() any { if (par == nil) { return s2 }; return alPut(s2, xaeImplParKey(tname, ty), par) }(),
	)
}

// Rejects an impl that omits any method the trait declares.
func xaeImplChkComplete(ms any, tbl any, tname string, ty string) any {
	if (!pairp(ms)) {
		return true
	} else if (!(alHas(tbl, alSym(alAt(alHead(ms), 0))))) {
		return xaeRaise(alCat("Impl error: impl of trait ", tname, " for ", ty, " is missing method ", alAt(alHead(ms), 0)))
	} else {
		return xaeImplChkComplete(alTail(ms), tbl, tname, ty)
	}
}

// Evaluates an `(impl (Trait Type) (def m ...) ...)` declaration: validates the target type, rejects duplicate or
// unknown traits, checks every method against the trait signature, and registers the impl for dispatch. The
// parameterized `(impl ((a Ord) ...) (Trait (Ctor a ...)) ...)` shape is handled by xae-eval-impl-par. A structural
// record target is rejected first, with the compiler's wording, whichever shape the impl has.
func xaeEvalImpl(args any, genv any) any {
	if alTruthy(func() any {
		xaeT15rChkRecTargets(args, xaeGenvStructs(genv))
		return nil
	}()) {
		return nil
	} else if alTruthy(xaeT18bImplNeedsP(args, xaeGenvStructs(genv))) {
		return xaeT18bEvalImpl(args, genv)
	} else if alTruthy(xaeT15ImplNeedsMpP(args, xaeGenvStructs(genv))) {
		return xaeT15EvalImpl(args, genv)
	} else if (alTruthy(xaeImplParFormP(args)) &&
		(!(alTruthy(xaeImplPlainHdrP(alHead(args), xaeGenvStructs(genv)))))) {
		return xaeEvalImplPar(args, genv)
	} else if ((!pairp(args)) ||
		(!alTruthy(xaeProperListP(args))) ||
		(!pairp(alHead(args))) ||
		(!(xaeProperListLenLoop(alHead(args), 0) == 2)) ||
		(!symbolp(alHead(alHead(args)))) ||
		(alHead(alHead(args)) == nil)) {
		return xaeRaise("Impl error: expected (impl (Trait Type) (def method ((x Type) ...) -> R body ...) ...)")
	} else {
		smap := xaeGenvStructs(genv)
		tname := stringDowncase(alStr(alHead(alHead(args))))
		tysym := alHead(alTail(alHead(args)))
		tyok := (symbolp(tysym) && (!(tysym == nil)))
		ty := func() any { if alTruthy(tyok) { return stringDowncase(alStr(tysym)) }; return "" }()
		trec := xaeLookupTrait(tname, smap)
		if (trec == nil) {
			return xaeRaise(alCat("Impl error: unknown trait ", tname))
		} else if (!alTruthy(tyok)) {
			return xaeRaise(alCat("Impl error: invalid target type ", xaeFormatSexp(tysym), " for trait ", tname))
		} else if (!(alTruthy(xaeImplTargetOkP(ty, smap)))) {
			return xaeRaise(alCat("Impl error: invalid target type ", ty, " for trait ", tname))
		} else if (!(xaeLookupImpl(tname, ty, smap) == nil)) {
			return xaeRaise(alCat("Impl error: duplicate impl of trait ", tname, " for ", ty))
		} else {
			return xaeImplFinish(alTail(args), trec, tname, ty, tysym, map[any]any{}, nil, genv)
		}
	}
}

// Recognizes a parameterized impl using the shared Section 2.2 rule: the second element is a proper list
// whose head is a symbol whose base name is none of def/defun/def-/defun-local and is not a keyword.
func xaeImplParFormP(args any) bool {
	return xaeT15ImplParFormP(args)
}

// Recognizes a plain `(KnownTrait Type)` impl header, so a malformed plain impl whose first method clause happens to
// look like a `(Trait (Ctor a))` header still reports the plain impl's own diagnostic.
func xaeImplPlainHdrP(h any, smap any) bool {
	return (pairp(h) &&
		(xaeProperListLenLoop(h, 0) == 2) &&
		symbolp(alHead(h)) &&
		(!(alHead(h) == nil)) &&
		symbolp(alHead(alTail(h))) &&
		(!(alHead(alTail(h)) == nil)) &&
		(!(xaeLookupTrait(stringDowncase(alStr(alHead(h))), smap) == nil)))
}

// Kind and type-argument count of a parameterized impl's type constructor: list, vec, pvec, the option `?` and pair
// are built in (the compiler's `xa-tr-ctor-arity`), any other name must be a declared generic struct or data type;
// (values "" 0) when it is none of them.
func xaeImplParCtor(ctor string, smap any) any {
	if (alEqual(ctor, "list") || alEqual(ctor, "vec") || alEqual(ctor, "pvec") || alEqual(ctor, "?")) {
		return alValues(ctor, 1)
	} else if alEqual(ctor, "pair") {
		return alValues(ctor, 2)
	} else if (((!(alGet(smap, alSym(alCat("__stype:", ctor))) == nil)) ||
			(!(alGet(smap, alSym(alCat("__dtype:", ctor))) == nil))) &&
		numberp(xaeLookupTdeclArity(ctor, smap)) &&
		(xaeLookupTdeclArity(ctor, smap) > 0)) {
		return alValues("user", xaeLookupTdeclArity(ctor, smap))
	} else {
		return alValues("", 0)
	}
}

// Rejects a constraint naming an undeclared trait in a parameterized impl's type-parameter list.
func xaeImplParChkCons(cns any, tname string, key string, smap any) bool {
	if (!pairp(cns)) {
		return true
	} else {
		bad := xaeImplFirstUnknownTrait(alTail(alHead(cns)), smap)
		if (bad == nil) {
			return xaeImplParChkCons(alTail(cns), tname, key, smap)
		} else {
			return xaeRaise(alCat("Impl error: unknown trait ", bad, " in constraint on type parameter ", alHead(alHead(cns)), " of impl ", tname, " for ", key))
		}
	}
}

// First trait of a list that is not declared, or nil.
func xaeImplFirstUnknownTrait(trs any, smap any) any {
	if (!pairp(trs)) {
		return nil
	} else if (xaeLookupTrait(alHead(trs), smap) == nil) {
		return alHead(trs)
	} else {
		return xaeImplFirstUnknownTrait(alTail(trs), smap)
	}
}

// Validates the type arguments of a parameterized impl target, each a distinct impl type parameter (an effect
// argument such as `!e` is erased and binds nothing), returning the per-position parameter names ("" for effects).
func xaeImplParTargs(targs any, tpset any, tname string, key string, seen any, acc any) any {
	if (!pairp(targs)) {
		return reverse(acc)
	} else {
		a := alHead(targs)
		if alTruthy(xaeEffSymShapeP(a)) {
			return xaeImplParTargs(alTail(targs), tpset, tname, key, seen, alCons("", acc))
		} else if (symbolp(a) &&
			(!(a == nil)) &&
			alHas(tpset, stringDowncase(alStr(a))) &&
			(!(alHas(seen, stringDowncase(alStr(a)))))) {
			nm := stringDowncase(alStr(a))
			return xaeImplParTargs(alTail(targs), tpset, tname, key, alPut(seen, nm, true), alCons(nm, acc))
		} else {
			return xaeRaise(alCat("Impl error: type argument ", xaeFormatSexp(a), " of the target of impl ", tname, " for ", key, " must be a distinct type parameter of the impl"))
		}
	}
}

// Rejects a parameterized impl type parameter that its target type never mentions (nothing could bind it).
func xaeImplParChkUsed(tps any, names any, tname string, key string) bool {
	if (!pairp(tps)) {
		return true
	} else if alTruthy(xaeEffMemberP(alHead(tps), names)) {
		return xaeImplParChkUsed(alTail(tps), names, tname, key)
	} else {
		return xaeRaise(alCat("Impl error: type parameter ", alHead(tps), " of impl ", tname, " for ", key, " does not appear in its target type"))
	}
}

// Constraint traits of each target position (nil for an unconstrained parameter or an effect argument).
func xaeImplParTraits(names any, cns any, acc any) any {
	if (!pairp(names)) {
		return reverse(acc)
	} else {
		return xaeImplParTraits(
			alTail(names),
			cns,
			alCons(func() any { if alEqual(alHead(names), "") { return nil }; return xaeTconTraitsOf(cns, alHead(names)) }(), acc),
		)
	}
}

// Evaluates a Wave-T11 parameterized impl `(impl ((a Ord) ...) (Trait (Ctor a ...)) defs ...)`. The impl is keyed by
// its type constructor (list, vec, pair or a generic struct/ADT), so a second impl of the same trait for the same
// constructor (parameterized or not) is the duplicate-impl coherence error. Each dispatch validates the elements
// the constrained positions hold against their traits (xae-trait-par-chk); an empty container is vacuously valid.
func xaeEvalImplPar(args any, genv any) any {
	smap := xaeGenvStructs(genv)
	hdr := alHead(alTail(args))
	tname := stringDowncase(alStr(alHead(hdr)))
	tysym := alHead(alTail(hdr))
	trec := xaeLookupTrait(tname, smap)
	if (trec == nil) {
		return xaeRaise(alCat("Impl error: unknown trait ", tname))
	} else if ((!alTruthy(xaeProperListP(tysym))) || (!symbolp(alHead(tysym))) || (alHead(tysym) == nil)) {
		return xaeRaise(alCat("Impl error: invalid target type ", xaeFormatSexp(tysym), " for trait ", tname))
	} else {
		key := stringDowncase(alStr(alHead(tysym)))
		kind, arity := xaeImplParCtor(key, smap)
		tps, eps, cns, _ := xaeParseFnTparamsLoop(alHead(args), alCat("impl ", tname), map[any]any{}, nil, nil, nil)
		if alEqual(kind, "") {
			return xaeRaise(alCat("Impl error: invalid target type ", xaeFormatSexp(tysym), " for trait ", tname))
		} else if pairp(eps) {
			return xaeRaise(alCat("Impl error: effect parameters are not supported in the type parameters of impl ", tname, " for ", key))
		} else if (tps == nil) {
			return xaeRaise(alCat("Impl error: parameterized impl of trait ", tname, " for ", key, " declares no type parameters"))
		} else if (!(xaeProperListLenLoop(alTail(tysym), 0) == arity)) {
			return xaeRaise(alCat("Impl error: target type ", xaeFormatSexp(tysym), " of impl ", tname, " expects ", alStr(arity), " type arguments"))
		} else if (!(xaeLookupImpl(tname, key, smap) == nil)) {
			return xaeRaise(alCat("Impl error: duplicate impl of trait ", tname, " for ", key))
		} else {
			_cv := xaeImplParChkCons(cns, tname, key, smap)
			tpset := xaeTparamSet(tps, map[any]any{})
			names := xaeImplParTargs(alTail(tysym), tpset, tname, key, map[any]any{}, nil)
			_us := xaeImplParChkUsed(tps, names, tname, key)
			par := []any{kind, names, xaeImplParTraits(names, cns, nil)}
			return xaeImplFinish(alTail(alTail(args)), trec, tname, key, tysym, tpset, par, genv)
		}
	}
}

// Collects the parameter names a constrained generic header declares with exactly one type parameter.
func xaeTconParamsOf(ps any, tp string, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xaeTconParamsOf(
			alTail(ps),
			tp,
			func() any {
				if (pairp(p) &&
					symbolp(alHead(p)) &&
					(!(alHead(p) == nil)) &&
					pairp(alTail(p)) &&
					symbolp(alHead(alTail(p))) &&
					(!(alHead(alTail(p)) == nil)) &&
					alEqual(stringDowncase(alStr(alHead(alTail(p)))), tp)) {
					return alCons(alHead(p), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Builds the runtime spec `((tp (trait ...) (param ...)) ...)` a constrained generic checks on entry, skipping
// constraints whose type parameter types no parameter (nothing observable to check).
func xaeTconSpec(cs any, params any, acc any) any {
	if (!pairp(cs)) {
		return reverse(acc)
	} else {
		c := alHead(cs)
		names := xaeTconParamsOf(params, alHead(c), nil)
		return xaeTconSpec(
			alTail(cs),
			params,
			func() any { if (names == nil) { return acc }; return alCons([]any{alHead(c), alTail(c), names}, acc) }(),
		)
	}
}

// Rejects a constrained generic header naming a trait that is not declared.
func xaeValidateConstraintTraits(traits any, tp string, fname string, smap any) any {
	if (!pairp(traits)) {
		return true
	} else if (xaeLookupTrait(alHead(traits), smap) == nil) {
		return xaeRaise(alCat("Type error: unknown trait ", alHead(traits), " in constraint on type parameter ", tp, " of ", fname))
	} else {
		return xaeValidateConstraintTraits(alTail(traits), tp, fname, smap)
	}
}

// Validates every trait constraint of a def/defun header against the declared traits.
func xaeValidateConstraints(cs any, fname string, smap any) any {
	if (!pairp(cs)) {
		return true
	} else {
		xaeValidateConstraintTraits(alTail(alHead(cs)), alHead(alHead(cs)), fname, smap)
		return xaeValidateConstraints(alTail(cs), fname, smap)
	}
}

// Rejects a constrained generic call whose concrete type implements none of the required traits (an int or num
// impl covers a narrower numeric type under the most-specific-impl rule).
func xaeTconChkTraits(traits any, tp string, ty string, smap any) any {
	if (!pairp(traits)) {
		return true
	} else if (xaeTraitResolveName(alHead(traits), ty, smap) == nil) {
		return xaeRaise(alCat("Type error: type ", ty, " does not implement trait ", alHead(traits), " (required by type parameter ", tp, ")"))
	} else {
		return xaeTconChkTraits(alTail(traits), tp, ty, smap)
	}
}

// Collects the values the calling frame binds to the parameters declared with one constrained type parameter.
func xaeTconArgVals(names any, lenv any, acc any) any {
	if (!pairp(names)) {
		return reverse(acc)
	} else {
		ent := xaeLenvFind(alHead(names), lenv)
		return xaeTconArgVals(
			alTail(names),
			lenv,
			func() any { if (ent == nil) { return acc }; return alCons(alTail(ent), acc) }(),
		)
	}
}

// Type key one argument binds a constrained type parameter to: the impl its first trait selects, else its own
// runtime type name.
func xaeTconBindKey(v any, traits any, smap any) string {
	k := func() any { if pairp(traits) { return xaeTraitResolveVal(alHead(traits), v, smap) }; return nil }()
	if (k == nil) {
		return xaeTraitValTyname(v, smap)
	} else {
		return k
	}
}

// Resolves the single type a constrained type parameter is bound to in this call, joining fixnum and BigInt
// arguments to int and rejecting a call that binds the parameter to two types that do not join.
func xaeTconBindLoop(vals any, traits any, tp string, smap any, found string) string {
	if (!pairp(vals)) {
		return found
	} else {
		k := xaeTconBindKey(alHead(vals), traits, smap)
		j := func() any { if alEqual(found, "") { return k }; return xaeTynameJoin(found, k) }()
		if alEqual(j, "") {
			return xaeRaise(alCat("Type error: type parameter ", tp, " is bound to both ", found, " and ", k, " in the same call"))
		} else {
			return xaeTconBindLoop(alTail(vals), traits, tp, smap, j)
		}
	}
}

// Checks every argument bound to one constrained type parameter against each required trait, including the
// element constraints of a parameterized impl it selects.
func xaeTconValsChk(vals any, traits any, tp string, smap any) bool {
	if (!pairp(vals)) {
		return true
	} else {
		xaeTconValTraitsChk(alHead(vals), traits, tp, smap)
		return xaeTconValsChk(alTail(vals), traits, tp, smap)
	}
}

// Checks one argument against each trait a constrained type parameter requires.
func xaeTconValTraitsChk(v any, traits any, tp string, smap any) bool {
	if (!pairp(traits)) {
		return true
	} else {
		k := xaeTraitResolveVal(alHead(traits), v, smap)
		if (k == nil) {
			return xaeRaise(alCat("Type error: type ", xaeTraitValTyname(v, smap), " does not implement trait ", alHead(traits), " (required by type parameter ", tp, ")"))
		} else {
			xaeTraitParChk(alHead(traits), k, v, smap)
			return xaeTconValTraitsChk(v, alTail(traits), tp, smap)
		}
	}
}

// Checks one constrained type parameter of the calling frame: a consistent binding first, then its traits.
func xaeTconCheckOne(ent any, lenv any, genv any) any {
	smap := xaeGenvStructs(genv)
	vals := xaeTconArgVals(nth(2, ent), lenv, nil)
	_b := xaeTconBindLoop(vals, alHead(alTail(ent)), alHead(ent), smap, "")
	return xaeTconValsChk(vals, alHead(alTail(ent)), alHead(ent), smap)
}

// Verifies every trait constraint of a constrained generic call before its body runs.
func xaeTconCheck(spec any, lenv any, genv any) any {
	if (!pairp(spec)) {
		return true
	} else {
		xaeTconCheckOne(alHead(spec), lenv, genv)
		return xaeTconCheck(alTail(spec), lenv, genv)
	}
}

// Reads the trait list of one type parameter from a parsed constraint list.
func xaeTconTraitsOf(cs any, tp string) any {
	if (!pairp(cs)) {
		return nil
	} else if alEqual(alHead(alHead(cs)), tp) {
		return alTail(alHead(cs))
	} else {
		return xaeTconTraitsOf(alTail(cs), tp)
	}
}

// Tests whether a trait name appears in a constraint's trait list.
func xaeTconHasTraitP(tr string, xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alEqual(alHead(xs), tr) {
		return true
	} else {
		return xaeTconHasTraitP(tr, alTail(xs))
	}
}

// Transitive supertrait closure of a trait list, deduplicated: a `(a Ord)` constraint grants every trait Ord inherits.
func xaeTraitClosure(todo any, smap any, acc any) any {
	if (!pairp(todo)) {
		return reverse(acc)
	} else if alTruthy(xaeEffMemberP(alHead(todo), acc)) {
		return xaeTraitClosure(alTail(todo), smap, acc)
	} else {
		trec := xaeLookupTrait(alHead(todo), smap)
		return xaeTraitClosure(
			append(
				func() any { if (vecp(trec) && (alLen(trec) >= 4)) { return alAt(trec, 3) }; return nil }(),
				alTail(todo),
			),
			smap,
			alCons(alHead(todo), acc),
		)
	}
}

// Maps each parameter whose declared type is a generic type parameter to `(tparam . traits)` for the audit below,
// the traits being the transitive supertrait closure of the declared constraints.
func xaeTcallPmap(ps any, tpset any, cs any, smap any, acc any) any {
	if (!pairp(ps)) {
		return acc
	} else {
		p := alHead(ps)
		return xaeTcallPmap(
			alTail(ps),
			tpset,
			cs,
			smap,
			func() any {
				if (pairp(p) &&
					symbolp(alHead(p)) &&
					(!(alHead(p) == nil)) &&
					pairp(alTail(p)) &&
					symbolp(alHead(alTail(p))) &&
					(!(alHead(alTail(p)) == nil)) &&
					alHas(tpset, stringDowncase(alStr(alHead(alTail(p)))))) {
					tp := stringDowncase(alStr(alHead(alTail(p))))
					return alPut(acc, stringDowncase(alStr(alHead(p))), alCons(tp, xaeTraitClosure(xaeTconTraitsOf(cs, tp), smap, nil)))
				} else {
					return acc
				}
			}(),
		)
	}
}

// Removes let/let*/par-let binder names from the trait-call audit scope.
func xaeTcallDropLet(bnds any, pmap any) any {
	if (!pairp(bnds)) {
		return pmap
	} else {
		b := alHead(bnds)
		return xaeTcallDropLet(
			alTail(bnds),
			func() any {
				if (!pairp(b)) {
					return pmap
				} else if (symbolp(alHead(b)) && (!(alHead(b) == nil))) {
					return alDel(pmap, stringDowncase(alStr(alHead(b))))
				} else if (pairp(alHead(b)) && symbolp(alHead(alHead(b))) && (!(alHead(alHead(b)) == nil))) {
					return alDel(pmap, stringDowncase(alStr(alHead(alHead(b)))))
				} else {
					return pmap
				}
			}(),
		)
	}
}

// Removes lambda/bind/mv-let binder names from the trait-call audit scope.
func xaeTcallDropParams(ps any, pmap any) any {
	if (!pairp(ps)) {
		return pmap
	} else {
		p := alHead(ps)
		return xaeTcallDropParams(
			alTail(ps),
			func() any {
				if (symbolp(p) && (!(p == nil))) {
					return alDel(pmap, stringDowncase(alStr(p)))
				} else if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
					return alDel(pmap, stringDowncase(alStr(alHead(p))))
				} else {
					return pmap
				}
			}(),
		)
	}
}

// Rejects a trait method applied to a value whose declared type is a type parameter the header does not constrain
// with that trait: no instantiation could pick an impl, so the typechecker rejects it and so does the evaluator.
func xaeTcallChkArgs(args any, hn string, tr string, pmap any) any {
	if (!pairp(args)) {
		return true
	} else {
		a := alHead(args)
		ent := func() any { if (symbolp(a) && (!(a == nil))) { return alGet(pmap, stringDowncase(alStr(a))) }; return nil }()
		if ((!(ent == nil)) && (xaeTconHasTraitP(tr, alTail(ent)) == nil)) {
			return xaeRaise(alCat("Type error: type parameter ", alHead(ent), " lacks required trait constraint ", tr))
		} else {
			return xaeTcallChkArgs(alTail(args), hn, tr, pmap)
		}
	}
}

// Audits one call head: only a registered trait method can make its arguments an unconstrained trait call.
func xaeTcallChkCall(hn string, args any, pmap any, smap any) any {
	tr := xaeTraitOfMethod(hn, smap)
	if (tr == nil) {
		return true
	} else {
		return xaeTcallChkArgs(args, hn, tr, pmap)
	}
}

// Walks a list of body forms for unconstrained trait calls.
func xaeTcallWalk(forms any, pmap any, smap any) any {
	if (!pairp(forms)) {
		return true
	} else {
		xaeTcallWalkOne(alHead(forms), pmap, smap)
		return xaeTcallWalk(alTail(forms), pmap, smap)
	}
}

// Walks `let` / `par-let` binding RHS forms under outer `pmap`, then returns `pmap` with bound names dropped.
func xaeTcallWalkLetBnds(bnds any, pmap any, bmap any, isStar any, smap any) any {
	if (!pairp(bnds)) {
		return bmap
	} else {
		b := alHead(bnds)
		rhs := func() any { if (pairp(b) && pairp(alTail(b))) { return alTail(b) }; return nil }()
		_r := func() any { if (rhs == nil) { return true }; return xaeTcallWalk(rhs, func() any { if alTruthy(isStar) { return bmap }; return pmap }(), smap) }()
		nbmap := xaeTcallDropLet([]any{b}, bmap)
		return xaeTcallWalkLetBnds(alTail(bnds), pmap, nbmap, isStar, smap)
	}
}

// Walks `cond` clauses as expression lists rather than calls.
func xaeTcallWalkCond(cls any, pmap any, smap any) any {
	if (!pairp(cls)) {
		return true
	} else {
		if pairp(alHead(cls)) {
			xaeTcallWalk(alHead(cls), pmap, smap)
		} else {
			_ = true
		}
		return xaeTcallWalkCond(alTail(cls), pmap, smap)
	}
}

// Walks `case` clause bodies without mistaking datum keys for calls.
func xaeTcallWalkCase(cls any, pmap any, smap any) any {
	if (!pairp(cls)) {
		return true
	} else {
		if pairp(alHead(cls)) {
			xaeTcallWalk(alTail(alHead(cls)), pmap, smap)
		} else {
			_ = true
		}
		return xaeTcallWalkCase(alTail(cls), pmap, smap)
	}
}

// Removes every pattern-bound variable (skipping quoted data, wildcards, and ADT constructors) from `pmap`.
func xaeTcallDropPatLoop(pat any, pmap any, smap any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || stringp(pat)) {
		return pmap
	} else if symbolp(pat) {
		s := stringDowncase(alStr(pat))
		if (alEqual(s, "_") ||
			alEqual(s, "nil") ||
			alEqual(s, "t") ||
			(!(xaeDvarLookup(pat, smap) == nil))) {
			return pmap
		} else {
			return alDel(pmap, s)
		}
	} else if pairp(pat) {
		if (symbolp(alHead(pat)) &&
			(!(alHead(pat) == nil)) &&
			alTruthy(func() any {
				h := stringDowncase(alStr(alHead(pat)))
				return (alEqual(h, "quote") || alEqual(h, "quasiquote") || alEqual(h, "__xa_vec_lit"))
			}())) {
			return pmap
		} else {
			return xaeTcallDropPatLoop(alTail(pat), xaeTcallDropPatLoop(alHead(pat), pmap, smap), smap)
		}
	} else {
		return pmap
	}
}

// Drops pattern-bound names of a match/recv-match arm (`else` catch-all binds nothing).
func xaeTcallDropPat(pat any, pmap any, smap any) any {
	if (symbolp(pat) && (!(pat == nil)) && alEqual(stringDowncase(alStr(pat)), "else")) {
		return pmap
	} else {
		return xaeTcallDropPatLoop(pat, pmap, smap)
	}
}

// Audits `match` / `recv-match` arms, dropping each clause's pattern binders for its guard and body.
func xaeTcallWalkMatchCls(cls any, isRecv bool, pmap any, smap any) any {
	if (!pairp(cls)) {
		return true
	} else {
		c := alHead(cls)
		if pairp(c) {
			pat := alHead(c)
			crem := alTail(c)
			if (alTruthy(isRecv) &&
				pairp(pat) &&
				symbolp(alHead(pat)) &&
				(!(alHead(pat) == nil)) &&
				alEqual(stringDowncase(alStr(alHead(pat))), ":after")) {
				xaeTcallWalk(alTail(pat), pmap, smap)
				xaeTcallWalk(crem, pmap, smap)
			} else {
				pm2 := xaeTcallDropPat(pat, pmap, smap)
				if (pairp(crem) &&
					symbolp(alHead(crem)) &&
					(!(alHead(crem) == nil)) &&
					alEqual(stringDowncase(alStr(alHead(crem))), ":when") &&
					pairp(alTail(crem))) {
					xaeTcallWalkOne(alHead(alTail(crem)), pm2, smap)
					xaeTcallWalk(alTail(alTail(crem)), pm2, smap)
				} else {
					xaeTcallWalk(crem, pm2, smap)
				}
			}
		} else {
			_ = true
		}
		return xaeTcallWalkMatchCls(alTail(cls), isRecv, pmap, smap)
	}
}

// Audits depth-0 unquote holes inside a quasiquote template for unconstrained trait-method calls.
func xaeTcallWalkQq(q any, depth int64, pmap any, smap any) any {
	if (!pairp(q)) {
		return true
	} else if (symbolp(alHead(q)) && (!(alHead(q) == nil)) && pairp(alTail(q)) && (alTail(alTail(q)) == nil)) {
		hn := stringDowncase(alStr(alHead(q)))
		if (alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing")) {
			if (depth == 0) {
				return xaeTcallWalkOne(alHead(alTail(q)), pmap, smap)
			} else {
				return xaeTcallWalkQq(alHead(alTail(q)), alWrap((depth - 1)), pmap, smap)
			}
		} else if alEqual(hn, "quasiquote") {
			return xaeTcallWalkQq(alHead(alTail(q)), alWrap((depth + 1)), pmap, smap)
		} else {
			xaeTcallWalkQq(alHead(q), depth, pmap, smap)
			return xaeTcallWalkQq(alTail(q), depth, pmap, smap)
		}
	} else {
		xaeTcallWalkQq(alHead(q), depth, pmap, smap)
		return xaeTcallWalkQq(alTail(q), depth, pmap, smap)
	}
}

// Walks one body form, auditing initializers, RHSes, scrutinees, and unquoted quasiquote holes in their true
// lexical scope and dropping names rebound by let/let*/par-let/lambda/bind/mv-let/match/recv-match.
func xaeTcallWalkOne(f any, pmap any, smap any) any {
	if (alLen(pmap) == 0) {
		return true
	} else if (!pairp(f)) {
		return true
	} else if (!alTruthy(xaeProperListP(f))) {
		return true
	} else if (!(symbolp(alHead(f)) && (!(alHead(f) == nil)))) {
		return xaeTcallWalk(f, pmap, smap)
	} else {
		hn := stringDowncase(alStr(alHead(f)))
		rest := alTail(f)
		if alEqual(hn, "quote") {
			return true
		} else if alEqual(hn, "pack-dyn") {
			if (pairp(rest) && pairp(alTail(rest))) {
				return xaeTcallWalkOne(alHead(alTail(rest)), pmap, smap)
			} else {
				return true
			}
		} else if alEqual(hn, "quasiquote") {
			if pairp(rest) {
				return xaeTcallWalkQq(alHead(rest), 0, pmap, smap)
			} else {
				return true
			}
		} else if alEqual(hn, "match") {
			if pairp(rest) {
				xaeTcallWalkOne(alHead(rest), pmap, smap)
				return xaeTcallWalkMatchCls(alTail(rest), nil, pmap, smap)
			} else {
				return true
			}
		} else if alEqual(hn, "recv-match") {
			return xaeTcallWalkMatchCls(rest, true, pmap, smap)
		} else if alEqual(hn, "case") {
			if pairp(rest) {
				xaeTcallWalkOne(alHead(rest), pmap, smap)
				return xaeTcallWalkCase(alTail(rest), pmap, smap)
			} else {
				return true
			}
		} else if alEqual(hn, "cond") {
			return xaeTcallWalkCond(rest, pmap, smap)
		} else if (alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) {
			if pairp(rest) {
				bmap := xaeTcallWalkLetBnds(alHead(rest), pmap, pmap, alEqual(hn, "let*"), smap)
				return xaeTcallWalk(alTail(rest), bmap, smap)
			} else {
				return true
			}
		} else if (alEqual(hn, "bind") || alEqual(hn, "mv-let")) {
			if (pairp(rest) && pairp(alTail(rest))) {
				xaeTcallWalkOne(alHead(alTail(rest)), pmap, smap)
				return xaeTcallWalk(alTail(alTail(rest)), xaeTcallDropParams(alHead(rest), pmap), smap)
			} else {
				return true
			}
		} else if alEqual(hn, "lambda") {
			if pairp(rest) {
				return xaeTcallWalk(alTail(rest), xaeTcallDropParams(alHead(rest), pmap), smap)
			} else {
				return true
			}
		} else {
			xaeTcallChkCall(hn, rest, pmap, smap)
			return xaeTcallWalk(rest, pmap, smap)
		}
	}
}

// Audits a generic def body for trait calls on unconstrained type parameters (a no-op without type parameters).
func xaeTcallChkBody(body any, params any, tpset any, cs any, smap any) any {
	pmap := xaeTcallPmap(params, tpset, cs, smap, map[any]any{})
	if (alLen(pmap) == 0) {
		return true
	} else {
		return xaeTcallWalk(body, pmap, smap)
	}
}

// Rejects a top-level definition that would replace a trait method's dispatcher with an ordinary function, with
// the compiler's diagnostic for the same collision.
func xaeChkNotTraitMethod(nm AlSym, smap any) bool {
	low := stringDowncase(alStr(nm))
	tr := xaeTraitOfMethod(low, smap)
	if (tr == nil) {
		return true
	} else {
		return xaeRaise(alCat("Trait error: method ", low, " of trait ", tr, " collides with the definition of ", low, " in this unit"))
	}
}

// Lowercase hex digit of one nibble, the alphabet of the `z<hh>` byte escape.
func xaeXatHex(v int64) string {
	return alSub("0123456789abcdef", v, alWrap((v + 1)))
}

// Z-encodes one already lowercased name component in O(N) time using chunk accumulation and `bytes-concat`.
// local
func xaeXatSanitizeChunks(s string, i int64, n int64, seg int64, acc any) string {
	if (i >= n) {
		if ((acc == nil) && (seg == 0)) {
			return s
		} else {
			return bytesConcat(reverse(func() any { if (seg < n) { return alCons(alSub(s, seg, n), acc) }; return acc }()))
		}
	} else {
		c := alAt(s, i)
		if ((!(c == 122)) && (((c >= 97) && (c <= 122)) || ((c >= 48) && (c <= 57)))) {
			return xaeXatSanitizeChunks(s, alWrap((i + 1)), n, seg, acc)
		} else {
			acc1 := func() any { if (i > seg) { return alCons(alSub(s, seg, i), acc) }; return acc }()
			esc := func() any { if (c == 122) { return "zz" }; return alCat("z", xaeXatHex(alShr(c, 4)), xaeXatHex((c & 15))) }()
			return xaeXatSanitizeChunks(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons(esc, acc1))
		}
	}
}

// Z-encodes one already lowercased name component, the compiler's shared mangling contract (`xa-tr-zenc`).
func xaeXatSanitizeLoop(s string, i int64, n int64, acc string) string {
	body := xaeXatSanitizeChunks(s, i, n, i, nil)
	if (alLen(acc) == 0) {
		return body
	} else {
		return alCat(acc, body)
	}
}

// Lowercases and z-encodes a trait, type or method component of a generated name.
func xaeXatSanitize(s string) string {
	low := stringDowncase(s)
	return xaeXatSanitizeChunks(low, 0, alLen(low), 0, nil)
}

// Value of one lowercase hex digit of a `z<hh>` escape, or -1 for any other byte.
func xaeXatHexVal(c int64) int64 {
	if ((c >= 48) && (c <= 57)) {
		return alWrap((c - 48))
	} else if ((c >= 97) && (c <= 102)) {
		return alWrap((c - 87))
	} else {
		return -1
	}
}

// Decodes one z-encoded component left to right in O(N) time using chunk accumulation; nil on malformed input.
// local
func xaeXatUnsanitizeChunks(s string, i int64, n int64, seg int64, acc any) any {
	if (i >= n) {
		if ((acc == nil) && (seg == 0)) {
			return s
		} else {
			return bytesConcat(reverse(func() any { if (seg < n) { return alCons(alSub(s, seg, n), acc) }; return acc }()))
		}
	} else if (!(alAt(s, i) == 122)) {
		return xaeXatUnsanitizeChunks(s, alWrap((i + 1)), n, seg, acc)
	} else if ((alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 122)) {
		acc1 := func() any { if (i > seg) { return alCons(alSub(s, seg, i), acc) }; return acc }()
		return xaeXatUnsanitizeChunks(s, alWrap((i + 2)), n, alWrap((i + 2)), alCons("z", acc1))
	} else if (alWrap((i + 2)) >= n) {
		return nil
	} else {
		hi := xaeXatHexVal(alAt(s, alWrap((i + 1))))
		lo := xaeXatHexVal(alAt(s, alWrap((i + 2))))
		if ((hi < 0) || (lo < 0)) {
			return nil
		} else {
			acc1 := func() any { if (i > seg) { return alCons(alSub(s, seg, i), acc) }; return acc }()
			return xaeXatUnsanitizeChunks(
				s,
				alWrap((i + 3)),
				n,
				alWrap((i + 3)),
				alCons(bytesByte(alWrap((alWrap((hi * 16)) + lo))), acc1),
			)
		}
	}
}

// Decodes one z-encoded component left to right, the inverse of `xae-xat-sanitize-loop` (the compiler's
// `xa-tr-zdec-loop`); nil when the component is not a well-formed encoding.
func xaeXatUnsanitizeLoop(s string, i int64, n int64, acc string) any {
	body := xaeXatUnsanitizeChunks(s, i, n, i, nil)
	if (body == nil) {
		return nil
	} else if (alLen(acc) == 0) {
		return body
	} else {
		return alCat(acc, body)
	}
}

// Trait an impl helper `__xat_impl_<trait>_<type>_<method>` implements a method of (`mz2ford` -> `m/ord`), or nil for
// any other name; module privacy checks a helper reference as this trait (the compiler's `xa-tr-helper-trait`).
func xaeXatHelperTrait(nm string) any {
	if ((alLen(nm) > 11) &&
		(alAt(nm, 0) == 95) &&
		(alAt(nm, 4) == 116) &&
		alEqual(alSub(nm, 0, 11), "__xat_impl_")) {
		e := stringFind(nm, "_", 11)
		if (e < 12) {
			return nil
		} else {
			return xaeXatUnsanitizeLoop(alSub(nm, 11, e), 0, alWrap((e - 11)), "")
		}
	} else {
		return nil
	}
}

// Builds the impl helper name `__xat_impl_<trait>_<type>_<method>` an impl method is also bound to. The method
// component is the trait's base name: a trait declared inside `(module m ...)` names its methods `m/cmp` and an
// impl written in another module defines them under its own prefix, while both describe the one method `cmp`
// of the one trait `m/Ord`, whose qualified name already keeps the helper apart from every other trait's.
func xaeXatImplName(tr string, ty string, m string) string {
	return alCat("__xat_impl_", xaeXatSanitize(tr), "_", xaeXatSanitize(ty), "_", xaeXatSanitize(xaeBaseName(m)))
}

// Last start index of `pat` in `s`, or -1: the split point of a `<fn>__xat_<type>` specialization name.
func xaeXatRfindLoop(s string, pat string, i int64, best int64) int64 {
	if (i < 0) {
		return best
	} else {
		return xaeXatRfindLoop(s, pat, stringFind(s, pat, alWrap((i + 1))), i)
	}
}

// Entry point of the reverse search, seeded with the first occurrence.
func xaeXatRfind(s string, pat string) int64 {
	return xaeXatRfindLoop(s, pat, stringFind(s, pat, 0), -1)
}

// Splits a mangled type suffix on `_`, one component per constrained type parameter of the specialization.
func xaeXatSplitUs(s string, i int64, st int64, acc any) any {
	if (i >= alLen(s)) {
		return reverse(alCons(alSub(s, st, i), acc))
	} else if (alAt(s, i) == 95) {
		return xaeXatSplitUs(s, alWrap((i + 1)), alWrap((i + 1)), alCons(alSub(s, st, i), acc))
	} else {
		return xaeXatSplitUs(s, alWrap((i + 1)), st, acc)
	}
}

// Tests that a concrete type implements every trait one constrained type parameter requires.
func xaeXatImplsAllP(traits any, ty string, smap any) bool {
	if (!pairp(traits)) {
		return true
	} else if (xaeTraitResolveName(alHead(traits), ty, smap) == nil) {
		return nil
	} else {
		return xaeXatImplsAllP(alTail(traits), ty, smap)
	}
}

// Tests that the type components of a specialization name match the generic's constraints one for one.
func xaeXatSpecTysOkP(cns any, tys any, smap any) bool {
	if ((!pairp(cns)) && (!pairp(tys))) {
		return true
	} else if ((!pairp(cns)) || (!pairp(tys))) {
		return nil
	} else if (!(alTruthy(xaeXatImplsAllP(alTail(alHead(cns)), alHead(tys), smap)))) {
		return nil
	} else {
		return xaeXatSpecTysOkP(alTail(cns), alTail(tys), smap)
	}
}

// Concrete type one z-encoded component of a specialization name denotes: a primitive or a declared struct or data
// type whose encoded name equals it (the encoding is injective, so at most one does), or nil.
func xaeXatCompType(comp string, smap any) any {
	prim := xaeXatCompPrim(comp, []any{"i64", "f64", "str", "sym", "bool", "int", "num"})
	if (prim == nil) {
		return xaeXatCompDecl(comp, mapKeys(smap))
	} else {
		return prim
	}
}

// Primitive type whose encoded name equals a component, or nil.
func xaeXatCompPrim(comp string, cands any) any {
	if (!pairp(cands)) {
		return nil
	} else if alEqual(xaeXatSanitize(alHead(cands)), comp) {
		return alHead(cands)
	} else {
		return xaeXatCompPrim(comp, alTail(cands))
	}
}

// Declared struct or data type (an `__stype:` / `__dtype:` registry key) whose encoded name equals a component.
func xaeXatCompDecl(comp string, ks any) any {
	if (!pairp(ks)) {
		return nil
	} else {
		k := alStr(alHead(ks))
		ty := func() any { if ((alLen(k) > 8) && (alEqual(alSub(k, 0, 8), "__stype:") || alEqual(alSub(k, 0, 8), "__dtype:"))) { return alSub(k, 8, alLen(k)) }; return nil }()
		if ((!(ty == nil)) && alEqual(xaeXatSanitize(ty), comp)) {
			return ty
		} else {
			return xaeXatCompDecl(comp, alTail(ks))
		}
	}
}

// Concrete types of every component of a specialization suffix, or nil when one denotes no type.
func xaeXatCompTypes(comps any, smap any, acc any) any {
	if (!pairp(comps)) {
		return reverse(acc)
	} else {
		ty := xaeXatCompType(alHead(comps), smap)
		if (ty == nil) {
			return nil
		} else {
			return xaeXatCompTypes(alTail(comps), smap, alCons(ty, acc))
		}
	}
}

// Resolves a `<fn>__xat_<type>...` specialization name to the constrained generic it instantiates, so source
// written against the compiler's naming contract runs unchanged. The last `__xat_` splits the name (z-encoded
// components never contain `_`, so a suffix never holds another marker), and only a name whose components all
// denote types satisfying the generic's constraints resolves; anything else stays an unbound symbol.
func xaeXatSpecLookup(s AlSym, genv []any) any {
	nm := stringDowncase(alStr(s))
	i := xaeXatRfind(nm, "__xat_")
	if (i <= 0) {
		return nil
	} else {
		fnm := alSub(nm, 0, i)
		sfx := alSub(nm, alWrap((i + 6)), alLen(nm))
		smap := xaeGenvStructs(genv)
		cns := alGet(smap, alSym(alCat("__xat_gcons:", fnm)))
		clo := alMapGetOr(xaeGenvBindings(genv), alSym(fnm), xaeUnboundSentinel)
		tys := func() any { if (cns == nil) { return nil }; return xaeXatCompTypes(xaeXatSplitUs(sfx, 0, 0, nil), smap, nil) }()
		if ((cns == nil) ||
			alEq(clo, xaeUnboundSentinel) ||
			(!(alTruthy(xaeXatSpecTysOkP(cns, tys, smap))))) {
			return nil
		} else {
			return clo
		}
	}
}

// Collects the head name of every call form in one expression, leaving quoted data alone.
func xaeXatHeads(f any, acc any) any {
	if (!pairp(f)) {
		return acc
	} else if (!alTruthy(xaeProperListP(f))) {
		return acc
	} else if (!(symbolp(alHead(f)) && (!(alHead(f) == nil)))) {
		return xaeXatHeadsL(f, acc)
	} else {
		hn := stringDowncase(alStr(alHead(f)))
		if (alEqual(hn, "quote") || alEqual(hn, "quasiquote")) {
			return acc
		} else {
			return xaeXatHeadsL(alTail(f), alCons(hn, acc))
		}
	}
}

// Walks a list of forms for call heads.
func xaeXatHeadsL(fs any, acc any) any {
	if (!pairp(fs)) {
		return acc
	} else {
		return xaeXatHeadsL(alTail(fs), xaeXatHeads(alHead(fs), acc))
	}
}

// All call heads of a def body, the raw edge list the specialization-depth audit filters later (a callee defined
// after this def is still an edge, so the list is kept unfiltered).
func xaeXatHeadsAll(body any) any {
	return xaeXatHeadsL(body, nil)
}

// Tests whether the compiler can see a static type for one argument expression. Only a call to a user def that
// declares no return type is opaque; literals, variables, builtins and typed defs all carry a type.
func xaeXatTyKnownP(e any, smap any) bool {
	if (!pairp(e)) {
		return true
	} else if (!alTruthy(xaeProperListP(e))) {
		return true
	} else if (!(symbolp(alHead(e)) && (!(alHead(e) == nil)))) {
		return true
	} else {
		return (alGet(smap, alSym(alCat("__xat_noret:", stringDowncase(alStr(alHead(e)))))) == nil)
	}
}

// Tests whether some argument sitting at a parameter declared with type parameter `tp` has a visible type.
func xaeXatTpInferableP(ps any, args any, tp string, smap any) bool {
	if ((!pairp(ps)) || (!pairp(args))) {
		return nil
	} else if (pairp(alHead(ps)) &&
		pairp(alTail(alHead(ps))) &&
		symbolp(alHead(alTail(alHead(ps)))) &&
		(!(alHead(alTail(alHead(ps))) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(alTail(alHead(ps))))), tp) &&
		alTruthy(xaeXatTyKnownP(alHead(args), smap))) {
		return true
	} else {
		return xaeXatTpInferableP(alTail(ps), alTail(args), tp, smap)
	}
}

// Rejects a call that leaves a constrained type parameter undetermined: with no call-site type to unify against,
// the monomorphizer has no instance to emit, so this is a compile-time error and never a run-time dispatch.
func xaeXatChkCons(cns any, ps any, args any, hn string, smap any) any {
	if (!pairp(cns)) {
		return true
	} else {
		tp := alHead(alHead(cns))
		pos := xaeTconParamsOf(ps, tp, nil)
		if ((pos == nil) || alTruthy(xaeXatTpInferableP(ps, args, tp, smap))) {
			return xaeXatChkCons(alTail(cns), ps, args, hn, smap)
		} else {
			return xaeRaise(alCat("Type error: cannot infer type argument ", tp, " of constrained generic ", hn))
		}
	}
}

// Resolves a declared type expression to a concrete impl target type name (expanding aliases and ignoring active
// type parameters), or "" when the type is generic, container-shaped, unknown, or not well formed. The prescan and
// the audits read unvalidated annotations, so a malformed one (dotted, bad arity) is left to the def's own check.
func xaeXatDeclTyname(texpr any, tpset any, smap any) string {
	if ((texpr == nil) || (!(alTruthy(xaeTypeExprP(texpr, smap, tpset))))) {
		return ""
	} else {
		typ := xaeExpandType(texpr, smap, tpset, map[any]any{}, map[any]any{})
		if (symbolp(typ) && (!(typ == nil))) {
			nm := stringDowncase(alStr(typ))
			if alHas(tpset, nm) {
				return ""
			} else if alEqual(nm, "fixnum") {
				return "i64"
			} else if alEqual(nm, "number") {
				return "num"
			} else if alEqual(nm, "float") {
				return "f64"
			} else if alEqual(nm, "string") {
				return "str"
			} else if alEqual(nm, "symbol") {
				return "sym"
			} else if alEqual(nm, "boolean") {
				return "bool"
			} else if alTruthy(xaeImplTargetOkP(nm, smap)) {
				return nm
			} else if ((xaeLookupAlias(nm, smap) == nil) && alEqual(alGet(smap, alSym(alCat("__typ_decl:", nm))), 0)) {
				return nm
			} else {
				return ""
			}
		} else {
			return ""
		}
	}
}

// Returns the owning ADT type name of a registered variant symbol, or "" when `s` is not an ADT variant.
func xaeXatDvarOwner(s AlSym, smap any) string {
	hit := xaeDvarLookup(s, smap)
	if (hit == nil) {
		return ""
	} else {
		tg := alHead(hit)
		base := func() any { if (numberp(tg) && (!f64p(tg)) && alTruthy(xaeFix61p(tg)) && (tg >= 1000)) { return (tg - alMod((tg - 1000), 64)) }; return -1 }()
		nm := func() any { if (base >= 0) { return alGet(smap, alSym(alCat("__data_base:", alStr(base)))) }; return nil }()
		if stringp(nm) {
			return nm
		} else {
			return ""
		}
	}
}

// Concrete type of a quoted literal datum, matching xa-tr-quote-ty in src/xa_comp_traits.aln.
func xaeXatQuoteTy(args any) string {
	if (!pairp(args)) {
		return ""
	} else {
		q := alHead(args)
		if (q == nil) {
			return ""
		} else if stringp(q) {
			return "str"
		} else if f64p(q) {
			return "f64"
		} else if numberp(q) {
			if alTruthy(xaeFix61p(q)) {
				return "i64"
			} else {
				return ""
			}
		} else if symbolp(q) {
			return "sym"
		} else {
			return ""
		}
	}
}

// Tests whether every inferred type in a non-empty list equals `want`.
func xaeXatAllTyP(tys any, want string) bool {
	if (!pairp(tys)) {
		return true
	} else if alEqual(alHead(tys), want) {
		return xaeXatAllTyP(alTail(tys), want)
	} else {
		return nil
	}
}

// Conservative static return type of an ordinary call: checks user-defined functions first (including
// untyped/forward definitions that shadow builtins), then constructors, ADT variants, and core builtins.
func xaeXatCallRetTy(hn string, atys any, smap any) string {
	fk := alSym(alCat("__xat_fn:", hn))
	if alHas(smap, fk) {
		ret := alGet(smap, fk)
		if stringp(ret) {
			return ret
		} else {
			return ""
		}
	} else if ((alLen(hn) > 5) &&
		alEqual(alSub(hn, 0, 5), "make-") &&
		(!(alGet(smap, alSym(alCat("__stype:", alSub(hn, 5, alLen(hn))))) == nil))) {
		return alSub(hn, 5, alLen(hn))
	} else {
		own := xaeXatDvarOwner(alSym(hn), smap)
		if (!(alEqual(own, ""))) {
			return own
		} else if (alEqual(hn, "len") ||
			alEqual(hn, "fx+") ||
			alEqual(hn, "fx-") ||
			alEqual(hn, "fx*") ||
			alEqual(hn, "fx/") ||
			alEqual(hn, "string-find") ||
			alEqual(hn, "int") ||
			alEqual(hn, "byte")) {
			return "i64"
		} else if (alEqual(hn, "cat") ||
			alEqual(hn, "str") ||
			alEqual(hn, "sub") ||
			alEqual(hn, "string-downcase") ||
			alEqual(hn, "string-upcase") ||
			alEqual(hn, "format-sexp")) {
			return "str"
		} else if alEqual(hn, "sym") {
			return "sym"
		} else if (alEqual(hn, "f64+") ||
			alEqual(hn, "f64-") ||
			alEqual(hn, "f64*") ||
			alEqual(hn, "f64/") ||
			alEqual(hn, "float")) {
			return "f64"
		} else if (alEqual(hn, "null") ||
			alEqual(hn, "pairp") ||
			alEqual(hn, "vecp") ||
			alEqual(hn, "mapp") ||
			alEqual(hn, "numberp") ||
			alEqual(hn, "stringp") ||
			alEqual(hn, "symbolp") ||
			alEqual(hn, "f64p") ||
			alEqual(hn, "not") ||
			alEqual(hn, "equal") ||
			alEqual(hn, "eq") ||
			alEqual(hn, "<") ||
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
			alEqual(hn, "f64=")) {
			return "bool"
		} else if ((alEqual(hn, "+") || alEqual(hn, "-") || alEqual(hn, "*")) && pairp(atys)) {
			if alTruthy(xaeXatAllTyP(atys, "i64")) {
				return "i64"
			} else if alTruthy(xaeXatAllTyP(atys, "f64")) {
				return "f64"
			} else {
				return ""
			}
		} else {
			return ""
		}
	}
}

// Adds the names a def/lambda/bind/mv-let parameter list introduces to the shadow/type map (skipping &rest).
func xaeXatShadowParams(ps any, sh any, tpset any, smap any) any {
	if (!pairp(ps)) {
		return sh
	} else {
		p := alHead(ps)
		return xaeXatShadowParams(
			alTail(ps),
			func() any {
				if alTruthy(xaeRestMarkerP(p)) {
					return sh
				} else if (symbolp(p) && (!(p == nil))) {
					return alPut(sh, stringDowncase(alStr(p)), "")
				} else if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
					ty := func() any { if pairp(alTail(p)) { return xaeXatDeclTyname(alHead(alTail(p)), tpset, smap) }; return "" }()
					return alPut(sh, stringDowncase(alStr(alHead(p))), ty)
				} else {
					return sh
				}
			}(),
			tpset,
			smap,
		)
	}
}

// Pushes every element (and dotted tail) of a sub-pattern list onto the pattern-binder extraction stack.
func xaeXatPatPush(xs any, stk any) any {
	if (xs == nil) {
		return stk
	} else if pairp(xs) {
		return xaeXatPatPush(alTail(xs), alCons(alHead(xs), stk))
	} else {
		return alCons(xs, stk)
	}
}

// Extracts pattern-bound variable names into `sh` (mapped to unknown type "") so match/recv-match binders
// shadow generics, trait methods, and outer typed bindings without treating constructors or literals as binders.
func xaeXatShadowPatLoop(stk any, sh any, smap any) any {
	if (stk == nil) {
		return sh
	} else {
		p := alHead(stk)
		rem := alTail(stk)
		if ((p == nil) || alEq(p, true) || numberp(p) || stringp(p)) {
			return xaeXatShadowPatLoop(rem, sh, smap)
		} else if symbolp(p) {
			s := stringDowncase(alStr(p))
			if (alEqual(s, "_") || alEqual(s, "nil") || alEqual(s, "t") || (!(xaeDvarLookup(p, smap) == nil))) {
				return xaeXatShadowPatLoop(rem, sh, smap)
			} else {
				return xaeXatShadowPatLoop(rem, alPut(sh, s, ""), smap)
			}
		} else if pairp(p) {
			if (symbolp(alHead(p)) &&
				alTruthy(func() any {
					hn := stringDowncase(alStr(alHead(p)))
					return (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit"))
				}())) {
				return xaeXatShadowPatLoop(rem, sh, smap)
			} else {
				return xaeXatShadowPatLoop(xaeXatPatPush(alTail(p), rem), sh, smap)
			}
		} else {
			return xaeXatShadowPatLoop(rem, sh, smap)
		}
	}
}

// Shadowing scope of one match/recv-match arm pattern: a bare top-level `else` catch-all binds nothing.
func xaeXatShadowPat(pat any, sh any, smap any) any {
	if (symbolp(pat) && (!(pat == nil)) && alEqual(stringDowncase(alStr(pat)), "else")) {
		return sh
	} else {
		return xaeXatShadowPatLoop([]any{pat}, sh, smap)
	}
}

// Concrete type one trait parameter or return demands at a statically known dispatch type `dty`, or "".
func xaeXatTraitParamWant(pty any, tp string, dty string, smap any) string {
	if (symbolp(pty) && (!(pty == nil)) && alEqual(stringDowncase(alStr(pty)), tp)) {
		return dty
	} else {
		return xaeXatDeclTyname(pty, map[any]any{}, smap)
	}
}

// Rejects a trait-method call whose statically known arguments disagree with the trait signature at `dty`.
func xaeXatChkTraitArgs(ps any, atys any, tp string, dty string, hn string, i int64, smap any) any {
	if ((!pairp(ps)) || (!pairp(atys))) {
		return true
	} else {
		p := alHead(ps)
		want := func() any { if (pairp(p) && pairp(alTail(p))) { return xaeXatTraitParamWant(alHead(alTail(p)), tp, dty, smap) }; return "" }()
		got := alHead(atys)
		if ((!(alEqual(want, ""))) && (!(alEqual(got, ""))) && (!(alTruthy(xaeTynameSubP(got, want))))) {
			return xaeRaise(alCat("Type error: argument ", alStr(i), " of trait method ", hn, " expects ", want, " but got ", got))
		} else {
			return xaeXatChkTraitArgs(alTail(ps), alTail(atys), tp, dty, hn, alWrap((i + 1)), smap)
		}
	}
}

// Resolves the unique type a constrained generic type parameter is bound to by statically typed args, each argument
// standing for the impl key its type selects under the first constraint trait (as at run time), joined up the
// i64 <: int <: num order; two keys that do not join (i64 and f64 impls both present) are the conflict error.
func xaeXatChkGenTpTy(ps any, atys any, tp string, traits any, smap any, found string) string {
	if ((!pairp(ps)) || (!pairp(atys))) {
		return found
	} else {
		p := alHead(ps)
		matches := (pairp(p) &&
			pairp(alTail(p)) &&
			symbolp(alHead(alTail(p))) &&
			(!(alHead(alTail(p)) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(alTail(p)))), tp))
		got := func() any {
			if (alTruthy(matches) && pairp(traits)) {
				return xaeXatArgKey(alHead(traits), alHead(atys), smap)
			} else if alTruthy(matches) {
				return alHead(atys)
			} else {
				return ""
			}
		}()
		if alEqual(got, "") {
			return xaeXatChkGenTpTy(alTail(ps), alTail(atys), tp, traits, smap, found)
		} else if alEqual(found, "") {
			return xaeXatChkGenTpTy(alTail(ps), alTail(atys), tp, traits, smap, got)
		} else if (!(alEqual(xaeTynameJoin(found, got), ""))) {
			return xaeXatChkGenTpTy(alTail(ps), alTail(atys), tp, traits, smap, xaeTynameJoin(found, got))
		} else {
			return xaeRaise(alCat("Type error: type parameter ", tp, " is bound to both ", found, " and ", got, " in the same call"))
		}
	}
}

// Checks statically known type-parameter bindings of a constrained generic call for conflicts and missing impls.
func xaeXatChkGenImpls(cns any, ps any, atys any, smap any, chkImpls bool) any {
	if (!pairp(cns)) {
		return true
	} else {
		tp := alHead(alHead(cns))
		ty := xaeXatChkGenTpTy(ps, atys, tp, alTail(alHead(cns)), smap, "")
		if (alTruthy(chkImpls) && (!(alEqual(ty, "")))) {
			xaeTconChkTraits(alTail(alHead(cns)), tp, ty, smap)
		} else {
			_ = true
		}
		return xaeXatChkGenImpls(alTail(cns), ps, atys, smap, chkImpls)
	}
}

// Static impl key of one statically typed argument: the impl its type selects, else the type itself ("" unknown).
func xaeXatArgKey(tr string, ty string, smap any) string {
	if alEqual(ty, "") {
		return ""
	} else {
		k := xaeTraitResolveName(tr, ty, smap)
		if (k == nil) {
			return ty
		} else {
			return k
		}
	}
}

// Joins the static impl keys of the arguments declared with the trait's type variable (unknown ones skipped), or ""
// on conflict; the static mirror of xae-trait-join-keys.
func xaeXatJoinKeys(ps any, atys any, tp string, tr string, smap any, acc string) string {
	if ((!pairp(ps)) || (!pairp(atys))) {
		return acc
	} else {
		p := alHead(ps)
		k := func() any {
			if (pairp(p) &&
				pairp(alTail(p)) &&
				symbolp(alHead(alTail(p))) &&
				(!(alHead(alTail(p)) == nil)) &&
				alEqual(stringDowncase(alStr(alHead(alTail(p)))), tp)) {
				return xaeXatArgKey(tr, alHead(atys), smap)
			} else {
				return ""
			}
		}()
		if alEqual(k, "") {
			return xaeXatJoinKeys(alTail(ps), alTail(atys), tp, tr, smap, acc)
		} else if alEqual(acc, "") {
			return xaeXatJoinKeys(alTail(ps), alTail(atys), tp, tr, smap, k)
		} else if alEqual(xaeTynameJoin(acc, k), "") {
			return ""
		} else {
			return xaeXatJoinKeys(alTail(ps), alTail(atys), tp, tr, smap, xaeTynameJoin(acc, k))
		}
	}
}

// Static dispatch type of a trait call, mirroring xae-trait-disp-key: the joined key of the type-variable arguments
// when it joins, else the self argument's static type ("" when unknown).
func xaeXatDispTy(ps any, atys any, tp string, tr string, self int64, got int64, smap any) string {
	j := xaeXatJoinKeys(ps, atys, tp, tr, smap, "")
	if (!(alEqual(j, ""))) {
		return j
	} else if ((self >= 0) && (self < got)) {
		return nth(self, atys)
	} else {
		return ""
	}
}

// Audits one call head: checks unshadowed trait methods (arity, missing impl when `chk-impls`, arg types) and
// constrained generics (arity, inferability, conflicting/missing impls), returning the inferred concrete type.
func xaeXatAuditCall(hn string, args any, atys any, sh any, smap any, chkImpls bool) string {
	if alHas(sh, hn) {
		return ""
	} else {
		tr := xaeTraitOfMethod(hn, smap)
		if (!(tr == nil)) {
			trec := xaeLookupTrait(tr, smap)
			mrec := func() any { if (trec == nil) { return nil }; return xaeTraitMethodRec(alAt(trec, 2), hn) }()
			if (mrec == nil) {
				return ""
			} else {
				ps := alAt(mrec, 1)
				ret := alAt(mrec, 2)
				self := alAt(mrec, 4)
				ar := alAt(mrec, 5)
				tp := alAt(trec, 1)
				got := xaeProperListLenLoop(args, 0)
				if (!(got == ar)) {
					return xaeRaise(alCat("Type error: trait method ", hn, " expects ", alStr(ar), " arguments"))
				} else if alTruthy(xaeT15MpTraitP(trec)) {
					return ""
				} else {
					dty := xaeXatDispTy(ps, atys, tp, tr, self, got, smap)
					if (alTruthy(chkImpls) && (!(alEqual(dty, ""))) && (xaeTraitResolveName(tr, dty, smap) == nil)) {
						xaeRaise(alCat("Type error: type ", dty, " does not implement trait ", tr, " (calling trait method ", hn, ")"))
					} else {
						_ = true
					}
					xaeXatChkTraitArgs(ps, atys, tp, dty, hn, 1, smap)
					return xaeXatTraitParamWant(ret, tp, dty, smap)
				}
			}
		} else {
			cns := alGet(smap, alSym(alCat("__xat_gcons:", hn)))
			if (cns == nil) {
				return xaeXatCallRetTy(hn, atys, smap)
			} else {
				ps := alGet(smap, alSym(alCat("__xat_gparams:", hn)))
				declared := xaeProperListLenLoop(ps, 0)
				got := xaeProperListLenLoop(args, 0)
				if (!(declared == got)) {
					return xaeRaise(alCat("Type error: constrained generic ", hn, " expects ", alStr(declared), " arguments"))
				} else {
					xaeXatChkCons(cns, ps, args, hn, smap)
					xaeXatChkGenImpls(cns, ps, atys, smap, chkImpls)
					ret := alGet(smap, alSym(alCat("__xat_fn:", hn)))
					if stringp(ret) {
						return ret
					} else {
						return ""
					}
				}
			}
		}
	}
}

// Audits a list of call arguments in order, returning their inferred static type names.
func xaeXatAuditArgs(fs any, sh any, smap any, chkImpls bool, acc any) any {
	if (!pairp(fs)) {
		return reverse(acc)
	} else {
		ty := xaeXatAuditForm(alHead(fs), sh, smap, chkImpls)
		return xaeXatAuditArgs(alTail(fs), sh, smap, chkImpls, alCons(ty, acc))
	}
}

// Audits the steps of a `->>` pipeline, including bare-symbol steps, threading the prior expression and type as
// each step's trailing argument.
func xaeXatAuditThread(steps any, curExpr any, curTy string, sh any, smap any, chkImpls bool) string {
	if (!pairp(steps)) {
		return curTy
	} else {
		s := alHead(steps)
		if (symbolp(s) && (!(s == nil))) {
			hn := stringDowncase(alStr(s))
			nt := xaeXatAuditCall(hn, []any{curExpr}, []any{curTy}, sh, smap, chkImpls)
			return xaeXatAuditThread(alTail(steps), []any{s, curExpr}, nt, sh, smap, chkImpls)
		} else if (pairp(s) && alTruthy(xaeProperListP(s)) && symbolp(alHead(s)) && (!(alHead(s) == nil))) {
			hn := stringDowncase(alStr(alHead(s)))
			if (alEqual(hn, "quote") || alEqual(hn, "quasiquote")) {
				return xaeXatAuditThread(alTail(steps), s, "", sh, smap, chkImpls)
			} else {
				atys0 := xaeXatAuditArgs(alTail(s), sh, smap, chkImpls, nil)
				args := append(alTail(s), []any{curExpr})
				atys := append(atys0, []any{curTy})
				nt := xaeXatAuditCall(hn, args, atys, sh, smap, chkImpls)
				return xaeXatAuditThread(alTail(steps), alCons(alHead(s), args), nt, sh, smap, chkImpls)
			}
		} else {
			xaeXatAuditForm(s, sh, smap, chkImpls)
			return xaeXatAuditThread(alTail(steps), s, "", sh, smap, chkImpls)
		}
	}
}

// Audits `case` clause bodies while leaving each clause's literal datum key list alone.
func xaeXatAuditCaseCls(cls any, sh any, smap any, chkImpls bool) any {
	if (!pairp(cls)) {
		return true
	} else {
		if pairp(alHead(cls)) {
			xaeXatAuditSeq(alTail(alHead(cls)), sh, smap, chkImpls)
		} else {
			_ = ""
		}
		return xaeXatAuditCaseCls(alTail(cls), sh, smap, chkImpls)
	}
}

// Audits `cond` clauses as expression lists rather than calls, returning the common type if all arms agree.
func xaeXatAuditCondCls(cls any, sh any, smap any, chkImpls bool, cur string, first bool) string {
	if (!pairp(cls)) {
		if alTruthy(first) {
			return ""
		} else {
			return cur
		}
	} else {
		cl := alHead(cls)
		ty := func() any { if pairp(cl) { return xaeXatAuditSeq(cl, sh, smap, chkImpls) }; return "" }()
		next := func() any {
			if alTruthy(first) {
				return ty
			} else if ((!(alEqual(cur, ""))) && alEqual(cur, ty)) {
				return cur
			} else {
				return ""
			}
		}()
		return xaeXatAuditCondCls(alTail(cls), sh, smap, chkImpls, next, nil)
	}
}

// Audits `match` / `recv-match` arms (including `:when` guards and `recv-match` `(:after ms)` timeouts) with
// per-arm pattern-bound variables shadowing outer generics, trait methods, and typed locals.
func xaeXatAuditMatchCls(cls any, isRecv bool, sh any, smap any, chkImpls bool) any {
	if (!pairp(cls)) {
		return true
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			pat := alHead(cl)
			crem := alTail(cl)
			if (alTruthy(isRecv) &&
				pairp(pat) &&
				symbolp(alHead(pat)) &&
				alEqual(stringDowncase(alStr(alHead(pat))), ":after") &&
				pairp(alTail(pat))) {
				xaeXatAuditForm(alHead(alTail(pat)), sh, smap, chkImpls)
				xaeXatAuditSeq(crem, sh, smap, chkImpls)
			} else {
				sh2 := xaeXatShadowPat(pat, sh, smap)
				if (pairp(crem) &&
					symbolp(alHead(crem)) &&
					alEqual(stringDowncase(alStr(alHead(crem))), ":when") &&
					pairp(alTail(crem))) {
					xaeXatAuditForm(alHead(alTail(crem)), sh2, smap, chkImpls)
					xaeXatAuditSeq(alTail(alTail(crem)), sh2, smap, chkImpls)
				} else {
					xaeXatAuditSeq(crem, sh2, smap, chkImpls)
				}
			}
		} else {
			_ = ""
		}
		return xaeXatAuditMatchCls(alTail(cls), isRecv, sh, smap, chkImpls)
	}
}

// Audits `let` / `par-let` / `let*` bindings: `let` and `par-let` audit every RHS under `outer-sh` before adding
// any new name, while `let*` adds each name sequentially after auditing its own RHS.
func xaeXatAuditLetBnds(bnds any, outerSh any, curSh any, isStar bool, smap any, chkImpls bool) any {
	if (!pairp(bnds)) {
		return curSh
	} else {
		b := alHead(bnds)
		if (!pairp(b)) {
			return xaeXatAuditLetBnds(alTail(bnds), outerSh, curSh, isStar, smap, chkImpls)
		} else {
			lhs := alHead(b)
			nm := func() any {
				if (symbolp(lhs) && (!(lhs == nil))) {
					return stringDowncase(alStr(lhs))
				} else if (pairp(lhs) && symbolp(alHead(lhs)) && (!(alHead(lhs) == nil))) {
					return stringDowncase(alStr(alHead(lhs)))
				} else {
					return ""
				}
			}()
			dty := func() any { if (pairp(lhs) && pairp(alTail(lhs))) { return xaeXatDeclTyname(alHead(alTail(lhs)), map[any]any{}, smap) }; return "" }()
			rhsSh := func() any { if alTruthy(isStar) { return curSh }; return outerSh }()
			rhsTy := func() any { if pairp(alTail(b)) { return xaeXatAuditSeq(alTail(b), rhsSh, smap, chkImpls) }; return "" }()
			vty := func() any { if (!(alEqual(dty, ""))) { return dty }; return rhsTy }()
			nextSh := func() any { if alEqual(nm, "") { return curSh }; return alPut(curSh, nm, vty) }()
			return xaeXatAuditLetBnds(alTail(bnds), outerSh, nextSh, isStar, smap, chkImpls)
		}
	}
}

// Walks depth-0 unquote holes inside a quasiquote template for static trait/generic checks.
func xaeXatAuditQq(q any, depth int64, sh any, smap any, chkImpls bool) any {
	if (!pairp(q)) {
		return true
	} else if (symbolp(alHead(q)) && pairp(alTail(q)) && (alTail(alTail(q)) == nil)) {
		hn := stringDowncase(alStr(alHead(q)))
		if (alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing")) {
			if (depth == 0) {
				xaeXatAuditForm(alHead(alTail(q)), sh, smap, chkImpls)
				return true
			} else {
				return xaeXatAuditQq(alHead(alTail(q)), alWrap((depth - 1)), sh, smap, chkImpls)
			}
		} else if alEqual(hn, "quasiquote") {
			return xaeXatAuditQq(alHead(alTail(q)), alWrap((depth + 1)), sh, smap, chkImpls)
		} else {
			xaeXatAuditQq(alHead(q), depth, sh, smap, chkImpls)
			return xaeXatAuditQq(alTail(q), depth, sh, smap, chkImpls)
		}
	} else {
		xaeXatAuditQq(alHead(q), depth, sh, smap, chkImpls)
		return xaeXatAuditQq(alTail(q), depth, sh, smap, chkImpls)
	}
}

// Walks one body form for static trait/generic checks (bare trait/generic values, wrong arity, arg-type
// mismatches, uninferable generics, and missing impls) while respecting every lexical binding scope.
func xaeXatAuditForm(f any, sh any, smap any, chkImpls bool) string {
	if (f == nil) {
		return ""
	} else if alEq(f, true) {
		return "bool"
	} else if stringp(f) {
		return "str"
	} else if f64p(f) {
		return "f64"
	} else if numberp(f) {
		if alTruthy(xaeFix61p(f)) {
			return "i64"
		} else {
			return ""
		}
	} else if symbolp(f) {
		s := stringDowncase(alStr(f))
		if alHas(sh, s) {
			return alNarrow[string](alMapGetOr(sh, s, ""))
		} else if (!(xaeTraitOfMethod(s, smap) == nil)) {
			return xaeRaise(alCat("Unbound variable: ", alStr(f)))
		} else if (!(alGet(smap, alSym(alCat("__xat_gcons:", s))) == nil)) {
			return xaeRaise(alCat("Unbound variable: ", alStr(f)))
		} else {
			return ""
		}
	} else if (!pairp(f)) {
		return ""
	} else if (!alTruthy(xaeProperListP(f))) {
		return ""
	} else if (!(symbolp(alHead(f)) && (!(alHead(f) == nil)))) {
		xaeXatAuditSeq(f, sh, smap, chkImpls)
		return ""
	} else {
		hn := stringDowncase(alStr(alHead(f)))
		rest := alTail(f)
		if alEqual(hn, "quote") {
			return xaeXatQuoteTy(rest)
		} else if alEqual(hn, "pack-dyn") {
			if (pairp(rest) && pairp(alTail(rest))) {
				xaeXatAuditForm(alHead(alTail(rest)), sh, smap, chkImpls)
			} else {
				_ = ""
			}
			return ""
		} else if (alEqual(hn, "__xa_vec_lit") || alEqual(hn, "ffi-callback")) {
			return ""
		} else if alEqual(hn, "quasiquote") {
			if pairp(rest) {
				xaeXatAuditQq(alHead(rest), 0, sh, smap, chkImpls)
			} else {
				_ = true
			}
			return ""
		} else if alEqual(hn, "match") {
			if pairp(rest) {
				xaeXatAuditForm(alHead(rest), sh, smap, chkImpls)
				xaeXatAuditMatchCls(alTail(rest), nil, sh, smap, chkImpls)
			} else {
				_ = true
			}
			return ""
		} else if alEqual(hn, "recv-match") {
			xaeXatAuditMatchCls(rest, true, sh, smap, chkImpls)
			return ""
		} else if alEqual(hn, "case") {
			if pairp(rest) {
				xaeXatAuditForm(alHead(rest), sh, smap, chkImpls)
				xaeXatAuditCaseCls(alTail(rest), sh, smap, chkImpls)
			} else {
				_ = true
			}
			return ""
		} else if alEqual(hn, "cond") {
			return xaeXatAuditCondCls(rest, sh, smap, chkImpls, "", true)
		} else if (alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) {
			if pairp(rest) {
				sh2 := xaeXatAuditLetBnds(alHead(rest), sh, sh, alEqual(hn, "let*"), smap, chkImpls)
				return xaeXatAuditSeq(alTail(rest), sh2, smap, chkImpls)
			} else {
				return ""
			}
		} else if (alEqual(hn, "bind") || alEqual(hn, "mv-let")) {
			if (pairp(rest) && pairp(alTail(rest))) {
				xaeXatAuditForm(alHead(alTail(rest)), sh, smap, chkImpls)
				return xaeXatAuditSeq(
					alTail(alTail(rest)),
					xaeXatShadowParams(alHead(rest), sh, map[any]any{}, smap),
					smap,
					chkImpls,
				)
			} else {
				return ""
			}
		} else if alEqual(hn, "lambda") {
			if pairp(rest) {
				after := alTail(rest)
				body := func() any {
					if (pairp(after) &&
						symbolp(alHead(after)) &&
						alEqual(stringDowncase(alStr(alHead(after))), "->") &&
						pairp(alTail(after))) {
						return alTail(alTail(after))
					} else {
						return after
					}
				}()
				xaeXatAuditSeq(body, xaeXatShadowParams(alHead(rest), sh, map[any]any{}, smap), smap, chkImpls)
			} else {
				_ = ""
			}
			return ""
		} else if alEqual(hn, "->>") {
			if pairp(rest) {
				t0 := xaeXatAuditForm(alHead(rest), sh, smap, chkImpls)
				return xaeXatAuditThread(alTail(rest), alHead(rest), t0, sh, smap, chkImpls)
			} else {
				return ""
			}
		} else if alEqual(hn, "if") {
			atys := xaeXatAuditArgs(rest, sh, smap, chkImpls, nil)
			if ((xaeProperListLenLoop(atys, 0) == 3) &&
				(!(alEqual(alHead(alTail(atys)), ""))) &&
				alEqual(alHead(alTail(atys)), nth(2, atys))) {
				return alHead(alTail(atys))
			} else {
				return ""
			}
		} else if (alEqual(hn, "progn") || alEqual(hn, "with-arena") || alEqual(hn, "catch-return")) {
			return xaeXatAuditSeq(rest, sh, smap, chkImpls)
		} else if (alEqual(hn, "and") || alEqual(hn, "or")) {
			xaeXatAuditSeq(rest, sh, smap, chkImpls)
			return ""
		} else {
			atys := xaeXatAuditArgs(rest, sh, smap, chkImpls, nil)
			return xaeXatAuditCall(hn, rest, atys, sh, smap, chkImpls)
		}
	}
}

// Walks a sequence of expression forms, returning the inferred static type of the last expression (or "").
func xaeXatAuditSeq(fs any, sh any, smap any, chkImpls bool) string {
	if (!pairp(fs)) {
		return ""
	} else {
		ty := xaeXatAuditForm(alHead(fs), sh, smap, chkImpls)
		if pairp(alTail(fs)) {
			return xaeXatAuditSeq(alTail(fs), sh, smap, chkImpls)
		} else {
			return ty
		}
	}
}

// Audits the body and contract clauses of one def or impl method under its parameter shadow/type map.
func xaeXatAuditDefParts(body any, reqs any, ens any, decs any, sh any, rty string, smap any, chkImpls bool) any {
	xaeXatAuditSeq(reqs, sh, smap, chkImpls)
	xaeXatAuditSeq(decs, sh, smap, chkImpls)
	xaeXatAuditSeq(body, sh, smap, chkImpls)
	if pairp(ens) {
		xaeXatAuditSeq(ens, alPut(sh, "result", rty), smap, chkImpls)
	} else {
		_ = ""
	}
	return true
}

