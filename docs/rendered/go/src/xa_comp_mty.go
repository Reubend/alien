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
func alVecRef(v any, i int64) any { return alAt(v, i) }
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

// Marker spec heads the checker types itself.
func xaMtySpecP(q any) any {
	return alAnd(
		pairp(q),
		func() any {
			return alAnd(
				symbolp(alHead(q)),
				func() any {
					return alAnd(
						(!(alHead(q) == nil)),
						func() any {
							return xaStrIn(
								alStr(alHead(q)),
								"__xa_many",
								"__xa_mty",
								"__xa_msrc",
								"__xa_mexh",
								"__xa_nn",
								"__xa_mdflt",
								"__xa_mfld",
								"__xa_mchk",
								"__xa_mor",
							)
						},
					)
				},
			)
		},
	)
}

// Spec of a Wave-T18 marker `(__xa_uniq nil e nil (quote spec))` given its argument list, else nil.
func xaMtyMarkerSpec(args any) any {
	if (pairp(args) &&
		(alHead(args) == nil) &&
		pairp(alTail(args)) &&
		pairp(alTail(alTail(args))) &&
		(nth(2, args) == nil) &&
		pairp(alTail(alTail(alTail(args)))) &&
		(alTail(alTail(alTail(alTail(args)))) == nil)) {
		q := nth(3, args)
		if (pairp(q) &&
			alEqual(alHead(q), alSym("quote")) &&
			pairp(alTail(q)) &&
			alTruthy(xaMtySpecP(nth(1, q)))) {
			return nth(1, q)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True for a marker whose wrapped code the legacy mono pass types as written (a typed match chain, a field
// default, or an or-pattern binder cascade); the other markers wrap compiler reads the legacy pass leaves unknown.
func xaMtyLegacyInnerP(args any) any {
	spec := xaMtyMarkerSpec(args)
	return alAnd(
		pairp(spec),
		func() any {
			return xaStrIn(alStr(alHead(spec)), "__xa_mexh", "__xa_mdflt", "__xa_mor")
		},
	)
}

// Explicit-stack flattening of a type into its members: `or`, `?` and the two-sided fold union `("u" init ret)` (whose
// value is either side) are spread, `?` adds `"nil"`; `any` is nil.
func xaMtyMembersLoop(stk any, subst any, acc any) any {
	if (stk == nil) {
		return reverse(acc)
	} else {
		d := xaGtypDeref(alHead(stk), subst)
		rem := alTail(stk)
		if (pairp(d) && alEqual(alHead(d), "?")) {
			return xaMtyMembersLoop(alCons(nth(1, d), alCons("nil", rem)), subst, acc)
		} else if (pairp(d) && alEqual(alHead(d), "or") && pairp(nth(1, d))) {
			return xaMtyMembersLoop(xaAppendFast(nth(1, d), rem), subst, acc)
		} else if (pairp(d) && alEqual(alHead(d), "u")) {
			return xaMtyMembersLoop(alCons(nth(1, d), alCons(nth(2, d), rem)), subst, acc)
		} else if alTruthy(xaAirH2lBceMemP(d, acc)) {
			return xaMtyMembersLoop(rem, subst, acc)
		} else {
			return xaMtyMembersLoop(rem, subst, alCons(d, acc))
		}
	}
}

// Members of type `t0`.
func xaMtyMembers(t0 any, subst any) any {
	return xaMtyMembersLoop([]any{t0}, subst, nil)
}

// Nominal (struct or ADT) name a member denotes, else nil.
func xaMtyNom(m any) any {
	if (stringp(m) && alTruthy(xaTypIsStructP(m))) {
		return alSub(m, 7, alLen(m))
	} else if (pairp(m) &&
		alEqual(alHead(m), "g") &&
		stringp(nth(1, m)) &&
		(xaGtrecNameP(nth(1, m)) == nil) &&
		(xaStrIn(nth(1, m), "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future") == nil)) {
		return nth(1, m)
	} else {
		return nil
	}
}

// Variant classes `"D:<variant>"` of an ADT's raw variant list.
func xaMtyVarClasses(rawvars any, acc any) any {
	if (rawvars == nil) {
		return reverse(acc)
	} else {
		v := alHead(rawvars)
		return xaMtyVarClasses(
			alTail(rawvars),
			alCons(alCat("D:", stringDowncase(alStr(func() any { if pairp(v) { return alHead(v) }; return v }()))), acc),
		)
	}
}

// Classes of a nominal: one per variant for an ADT, `"S"` for a struct.
func xaMtyNomClasses(nm any, st0 any) any {
	tm := xaSbGetVal(alCat(" ?typmeta:", nm), st0)
	if (pairp(tm) && alTruthy(nth(3, tm))) {
		return xaMtyVarClasses(nth(2, tm), nil)
	} else {
		return []any{"S"}
	}
}

// Classes a base-type string occupies (`"__unk__"` is an opaque unknown value of any runtime class).
func xaMtyBaseClasses(m any, st0 any) any {
	if alEqual(m, "__unk__") {
		return []any{"ANY"}
	} else if alTruthy(xaNtCodeP(m)) {
		return xaMtyNtClasses(xaNtCodeName(m), st0)
	} else if alTruthy(xaStrIn(m, "i64", "fixnum")) {
		return []any{"FIX"}
	} else if alTruthy(xaStrIn(m, "int", "integer")) {
		return []any{"FIX", "BIG"}
	} else if alTruthy(xaStrIn(m, "num", "number")) {
		return []any{"FIX", "BIG", "F64"}
	} else if alEqual(m, "f64") {
		return []any{"F64"}
	} else if alEqual(m, "str") {
		return []any{"STR"}
	} else if alEqual(m, "sym") {
		return []any{"SYM", "T"}
	} else if alTruthy(xaSymLitP(m)) {
		return []any{alCat("SYM:", xaSymLitName(m))}
	} else if alEqual(m, "bool") {
		return []any{"T", "NIL"}
	} else if alEqual(m, "nil") {
		return []any{"NIL"}
	} else if alEqual(m, "list") {
		return []any{"NIL", "PAIR"}
	} else if alEqual(m, "pair") {
		return []any{"PAIR"}
	} else if alTruthy(xaStrIn(m, "vec", "tuple")) {
		return []any{"VEC"}
	} else if alEqual(m, "pvec") {
		return []any{"PVEC"}
	} else if alEqual(m, "map") {
		return []any{"MAP"}
	} else if alTruthy(xaTypIsStructP(m)) {
		return xaMtyNomClasses(alSub(m, 7, alLen(m)), st0)
	} else {
		return []any{alCat("K:", m)}
	}
}

// Classes of a newtype member: those of its erased base (a newtype has no runtime identity of its own), member by
// member (`xa-nt-members` spreads a nullable or union base), so a newtype over a record is a map.
func xaMtyNtClasses(n any, st0 any) any {
	return xaMtyNtClsLoop(xaNtMembers(xaNteNameCode(n, st0)), st0, nil)
}

// Classes of erased base member codes `cs`; an unknown, parametric or compound member is `"ANY"`.
func xaMtyNtClsLoop(cs any, st0 any, acc any) any {
	if (cs == nil) {
		return acc
	} else {
		s := xaMtyNtBaseStr(alHead(cs))
		return xaMtyNtClsLoop(
			alTail(cs),
			st0,
			func() any { if (s == nil) { return alCons("ANY", acc) }; return xaAppendFast(xaMtyBaseClasses(s, st0), acc) }(),
		)
	}
}

// Base-type string the class and kind tables read for one erased newtype base member (a mono code): `i64` for the
// fixnum code, `map` for a record, `tuple` for a tuple, the kind of a length-indexed vector; nil when unknown,
// parametric, nullable or compound.
func xaMtyNtBaseStr(c any) any {
	if alEqual(c, 1) {
		return "i64"
	} else if (stringp(c) == nil) {
		return nil
	} else if alTruthy(xaTypRecCodeP(c)) {
		return "map"
	} else if alTruthy(xaTypIsTupP(c)) {
		return "tuple"
	} else if alTruthy(xaTypIsVecnP(c)) {
		return xaTypVecnKind(c)
	} else if alTruthy(xaTypIsOptP(c)) {
		return nil
	} else {
		return c
	}
}

// Whether newtype pattern member `n` may accept class `cls`: exactly when its erased base's test does. The base test
// sees the member's runtime value, so a newtype member is read through its own erased base; a base the runtime test
// cannot check (`xa-mty-nt-test-all-p`) passes every value.
func xaMtyNtMayP(n any, m any, cls any, cx any) any {
	c := xaNteNameCode(n, nth(1, cx))
	rm := xaMtyNtRtMember(m, nth(1, cx))
	if alTruthy(xaMtyNtTestAllP(c)) {
		return true
	} else if alEqual(c, 1) {
		return xaMtyStrMayP("i64", rm, cls, cx)
	} else {
		return xaMtyStrMayP(c, rm, cls, cx)
	}
}

// True when the runtime test of a newtype over erased base code `c` (`xa-nt-rep-test`) is `t`: the base has no
// primitive guard and is no struct or ADT (a record, tuple, `bool`, nullable, union or parametric base).
func xaMtyNtTestAllP(c any) any {
	if alEqual(c, 1) {
		return nil
	} else if stringp(c) {
		return ((xaAirLCmodPrimGuardExpr(alSym("v"), c) == nil) && (xaTypIsStructP(c) == nil))
	} else {
		return true
	}
}

// Runtime view of a member for a base test: a newtype member (nominal code or generic term) carries no identity of
// its own, so it reads as its erased base code (`P2` over struct `Pt` reads as `struct:pt`); other members are kept.
func xaMtyNtRtMember(m any, st0 any) any {
	if alTruthy(xaMtyNtMemberP(m, st0)) {
		return xaNteNameCode(func() any { if stringp(m) { return xaNtCodeName(m) }; return nth(1, m) }(), st0)
	} else {
		return m
	}
}

// True when a value of member `m` may carry the runtime identity of struct or ADT `nm`, the member read through its
// runtime view (`xa-mty-nt-rt-member`) with every nullable or union member of it spread (`xa-nt-members`), so a
// newtype over `(? Pt)` or `(or Pt str)` carries `Pt` exactly as one over `Pt` does; an unknown base (`0`, a
// parametric one included) may carry any.
func xaMtyRtNomP(m any, nm any, st0 any) any {
	return xaMtyRtNomLoop(xaNtMembers(xaMtyNtRtMember(m, st0)), nm)
}

// True when some member code of `cs` denotes the struct or ADT `nm` or is unknown.
func xaMtyRtNomLoop(cs any, nm any) any {
	if (cs == nil) {
		return nil
	} else if (alEqual(alHead(cs), 0) || alEqual(xaMtyNom(alHead(cs)), nm)) {
		return true
	} else {
		return xaMtyRtNomLoop(alTail(cs), nm)
	}
}

// True for a newtype member, a nominal code or a generic newtype term: it is erased to its base, so every test of
// that base (a type, struct or variant pattern, a predicate) passes its values as it passes the base's own.
func xaMtyNtMemberP(m any, st0 any) any {
	return alOr(
		xaNtCodeP(m),
		func() any {
			return (pairp(m) &&
				alEqual(alHead(m), "g") &&
				stringp(nth(1, m)) &&
				(!(xaNtRep(nth(1, m), st0) == nil)))
		},
	)
}

// Runtime classes of one member; unknown and parametric members are `"ANY"`.
func xaMtyClasses(m any, st0 any) any {
	if (m == nil) {
		return []any{"ANY"}
	} else if stringp(m) {
		return xaMtyBaseClasses(m, st0)
	} else if (pairp(m) && (alEqual(alHead(m), "g") || alEqual(alHead(m), "m"))) {
		nm := nth(1, m)
		if (!(xaNtRep(nm, st0) == nil)) {
			return xaMtyNtClasses(nm, st0)
		} else if alTruthy(xaGtrecNameP(nm)) {
			return []any{"R"}
		} else if alEqual(nm, "list") {
			return []any{"NIL", "PAIR"}
		} else if alEqual(nm, "pair") {
			return []any{"PAIR"}
		} else if alTruthy(xaStrIn(nm, "vec", "tuple")) {
			return []any{"VEC"}
		} else if alEqual(nm, "pvec") {
			return []any{"PVEC"}
		} else if alEqual(nm, "map") {
			return []any{"MAP"}
		} else if alTruthy(xaStrIn(nm, "pid", "future")) {
			return []any{alCat("K:", nm)}
		} else {
			return xaMtyNomClasses(nm, st0)
		}
	} else if (pairp(m) && alEqual(alHead(m), "h")) {
		if alEqual(nth(1, m), "vec") {
			return []any{"VEC"}
		} else {
			return []any{"NIL", "PAIR"}
		}
	} else if (pairp(m) && alEqual(alHead(m), "vn")) {
		if alEqual(nth(1, m), "vec") {
			return []any{"VEC"}
		} else {
			return []any{alCat("K:", nth(1, m))}
		}
	} else if (pairp(m) && alEqual(alHead(m), "fn")) {
		return []any{"K:fn"}
	} else {
		return []any{"ANY"}
	}
}

// Atoms `(index . class)` of members `ms`.
func xaMtyAtoms(ms any, i any, st0 any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		return xaMtyAtoms(
			alTail(ms),
			(i + 1),
			st0,
			xaAirRtQvalPushElems(xaMtyClasses(alHead(ms), st0), i, acc),
		)
	}
}

// True when an atom list holds an `"ANY"` atom.
func xaMtyHasAnyP(atoms any) any {
	if (atoms == nil) {
		return nil
	} else if alEqual(alTail(alHead(atoms)), "ANY") {
		return true
	} else {
		return xaMtyHasAnyP(alTail(atoms))
	}
}

// True when string `s` starts with `pfx`.
func xaMtyPfxP(s any, pfx any) any {
	return alAnd(
		stringp(s),
		func() any {
			return alAnd((alLen(s) >= alLen(pfx)), func() any { return stringEqAt(s, 0, pfx) })
		},
	)
}

// True when any raw type on worklist `stk` (outside quotes) contains an inline refinement spec `(Base binder pred ...)`.
func xaMtyHasInlineRefP(stk any) any {
	if (stk == nil) {
		return nil
	} else if (pairp(alHead(stk)) == nil) {
		return xaMtyHasInlineRefP(alTail(stk))
	} else if alEqual(xaMpatHn(alHead(stk)), "quote") {
		return xaMtyHasInlineRefP(alTail(stk))
	} else if alTruthy(xaMpatRefineFormP(alHead(stk))) {
		return true
	} else if alTruthy(xaAsmProperListP(alHead(stk))) {
		return xaMtyHasInlineRefP(xaAppendFast(alTail(alHead(stk)), alTail(stk)))
	} else {
		return xaMtyHasInlineRefP(alTail(stk))
	}
}

// Explicit-stack stripper replacing inline refinement specs `(Base binder pred ...)` with `Base` (outside quotes).
func xaMtyStripIrefEval(rt any, kstk any) any {
	if (pairp(rt) == nil) {
		return xaMtyStripIrefCont(rt, kstk)
	} else if alEqual(xaMpatHn(rt), "quote") {
		return xaMtyStripIrefCont(rt, kstk)
	} else if alTruthy(xaMpatRefineFormP(rt)) {
		return xaMtyStripIrefCont(alHead(rt), kstk)
	} else if (alTruthy(xaAsmProperListP(rt)) && pairp(alTail(rt))) {
		return xaMtyStripIrefEval(nth(1, rt), alCons([]any{[]any{alHead(rt)}, alTail(alTail(rt))}, kstk))
	} else {
		return xaMtyStripIrefCont(rt, kstk)
	}
}

// Continuation step of `xa-mty-strip-iref-eval` rebuilding stripped compound raw types.
func xaMtyStripIrefCont(val any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		ndone := alCons(val, nth(0, fr))
		todo := nth(1, fr)
		if pairp(todo) {
			return xaMtyStripIrefEval(alHead(todo), alCons([]any{ndone, alTail(todo)}, alTail(kstk)))
		} else {
			return xaMtyStripIrefCont(reverse(ndone), alTail(kstk))
		}
	}
}

// Evaluates a raw pattern type into `(term . refined-p)`; the expander wraps types naming a refined alias in
// `(__xa_refined T)`, and inline refinement specs `(Base binder pred ...)` strip to `Base` while marking `refined-p`.
func xaMtyTyTerm(rawt any, cx any) any {
	if alEqual(xaMpatHn(rawt), "__xa_refined") {
		return alCons(xaGtypDeref(xaGtypRawEval(nth(1, rawt), nth(2, cx), nth(1, cx), nil), nil), true)
	} else if alTruthy(xaMtyHasInlineRefP([]any{rawt})) {
		return alCons(xaGtypDeref(xaGtypRawEval(xaMtyStripIrefEval(rawt, nil), nth(2, cx), nth(1, cx), nil), nil), true)
	} else {
		return alCons(xaGtypDeref(xaGtypRawEval(rawt, nth(2, cx), nth(1, cx), nil), nil), nil)
	}
}

// True when member `m` is statically a subtype of `tm`. `any` is never a subtype of a narrower type, and neither is a
// member with an `any` hole (`(vec any)`, `(fn (any) i64)`) unless it equals `tm`: gradual unification would accept
// it, but the runtime test checks no element, so the pattern would launder `any` into the narrower type.
func xaMtySubP(m any, tm any, cx any) any {
	if ((tm == nil) || alTruthy(xaGtypEaP(tm))) {
		return true
	} else if ((m == nil) || alTruthy(xaGtypEaP(m)) || alEqual(m, "__unk__")) {
		return nil
	} else if alEqual(m, tm) {
		return true
	} else if alTruthy(xaMtyHolesP([]any{m}, nth(0, cx), 0)) {
		return nil
	} else {
		return (!(alHead(xaGtypUnifyOne(m, tm, nth(3, cx))) == nil))
	}
}

// True when a type term holds an `any` (nil), heterogeneous (`"__het__"`) or unresolved variable slot below its top
// level (a length-indexed vector's element included), or is a bare container (`vec`, `list`, `map`, `fn`, ...)
// whose elements are unknown.
func xaMtyHolesP(stk any, subst any, n any) any {
	if ((stk == nil) || (n > 4096)) {
		return nil
	} else {
		d := xaGtypDeref(alHead(stk), subst)
		rem := alTail(stk)
		if ((n > 0) && (d == nil)) {
			return true
		} else if (pairp(d) &&
			alTruthy(xaStrIn(alHead(d), "g", "h", "m")) &&
			pairp(alTail(d)) &&
			pairp(alTail(alTail(d)))) {
			if (alTruthy(xaAirDualStrMemP(nil, nth(2, d))) || alTruthy(xaAirDualStrMemP("__het__", nth(2, d)))) {
				return true
			} else {
				return xaMtyHolesP(xaAppendFast(nth(2, d), rem), subst, (n + 1))
			}
		} else if (pairp(d) && alEqual(alHead(d), "fn")) {
			if (alTruthy(xaAirDualStrMemP(nil, nth(1, d))) || (nth(2, d) == nil)) {
				return true
			} else {
				return xaMtyHolesP(alCons(nth(2, d), xaAppendFast(nth(1, d), rem)), subst, (n + 1))
			}
		} else if alTruthy(xaGtypVnP(d)) {
			if ((xaGtypDeref(nth(2, d), subst) == nil) || alEqual(nth(2, d), "__het__")) {
				return true
			} else {
				return xaMtyHolesP(alCons(nth(2, d), rem), subst, (n + 1))
			}
		} else if (pairp(d) && alTruthy(xaStrIn(alHead(d), "?", "or", "u"))) {
			return xaMtyHolesP(xaAppendFast(xaMtyMembers(d, subst), rem), subst, (n + 1))
		} else if (pairp(d) && alEqual(alHead(d), "uv")) {
			return true
		} else if (stringp(d) &&
			alTruthy(xaStrIn(d, "vec", "list", "map", "pvec", "pair", "tuple", "fn", "pid", "future"))) {
			return true
		} else {
			return xaMtyHolesP(rem, subst, (n + 1))
		}
	}
}

// True when a type carries an effect claim of either polarity (what a runtime test cannot check).
func xaMtyClaimP(t0 any, subst any) any {
	return alOr(
		xaGtypEffClaimPolP([]any{alCons(t0, true)}, subst, 0),
		func() any {
			return xaGtypEffClaimPolP([]any{alCons(t0, nil)}, subst, 0)
		},
	)
}

// Explicit-stack exactness: passing the emitted test implies membership. Scalars, strict `bool`, singletons,
// `any`, bare containers and monomorphic nominals are exact; records are exact when closed or anonymously open
// with exact fields; parameterized types and row-variable records are not. A nominal's header test still passes a
// plain vector or tuple forging its header, judged member by member (`xa-mty-forge-p`).
func xaMtyExactLoop(stk any, cx any) any {
	if (stk == nil) {
		return true
	} else {
		d := xaGtypDeref(alHead(stk), nth(0, cx))
		rem := alTail(stk)
		if (d == nil) {
			return xaMtyExactLoop(rem, cx)
		} else if (pairp(d) && alTruthy(xaStrIn(alHead(d), "?", "or", "u"))) {
			return xaMtyExactLoop(xaAppendFast(xaMtyMembers(d, nth(0, cx)), rem), cx)
		} else if alTruthy(xaNtCodeP(d)) {
			return nil
		} else if (pairp(d) && alEqual(alHead(d), "g") && (!(xaNtRep(nth(1, d), nth(1, cx)) == nil))) {
			return nil
		} else if stringp(d) {
			if alTruthy(xaTypIsStructP(d)) {
				tm := xaSbGetVal(alCat(" ?typmeta:", alSub(d, 7, alLen(d))), nth(1, cx))
				if ((tm == nil) || alEqual(nth(0, tm), 0)) {
					return xaMtyExactLoop(rem, cx)
				} else {
					return nil
				}
			} else {
				return xaMtyExactLoop(rem, cx)
			}
		} else if (pairp(d) && alEqual(alHead(d), "g") && alTruthy(xaGtrecNameP(nth(1, d)))) {
			fv := xaGtrecFlat(d, nth(0, cx))
			if (xaGtrecFRow(fv) == nil) {
				return xaMtyExactLoop(xaMtyFieldTypes(xaGtrecFFields(fv), rem), cx)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Pushes the types of record fields onto a worklist.
func xaMtyFieldTypes(fs any, rem any) any {
	if (fs == nil) {
		return rem
	} else {
		return xaMtyFieldTypes(alTail(fs), alCons(nth(2, alHead(fs)), rem))
	}
}

// Exactness of a pattern type term (claims make any type inexact).
func xaMtyExactP(tm any, refined any, cx any) any {
	return alAnd(
		(refined == nil),
		func() any {
			return alAnd((xaMtyClaimP(tm, nth(0, cx)) == nil), func() any { return xaMtyExactLoop([]any{tm}, cx) })
		},
	)
}

// Classes the plain-vector predicate `vecp` passes.
func xaMtyVecpClsP(cls any) any {
	return alOr(
		alEqual(cls, "VEC"),
		func() any {
			return alOr(
				alEqual(cls, "S"),
				func() any {
					return alOr(alEqual(cls, "PVEC"), func() any { return xaMtyPfxP(cls, "D:") })
				},
			)
		},
	)
}

// True when a vector member's slot 0 may hold the header of a nominal of header kind `hk` (`xa-mty-hdr-kind`), so a
// forged value of it may hide in it: some member of the slot's type has a runtime class such a header may occupy
// (`xa-mty-hdr-cls-p`), an erased newtype (`Tag0` over `i64`, `(Wrap i64)`, one over `(? i64)`) read through its base
// as `xa-mty-classes` reads it, since its values are the base's own. A newtype member over a vector carries type
// arguments, not slots, so it may hold one.
func xaMtyVecSymP(m any, hk any, cx any) any {
	if (pairp(m) &&
		alEqual(alHead(m), "g") &&
		pairp(nth(2, m)) &&
		(xaMtyNtMemberP(m, nth(1, cx)) == nil)) {
		return xaMtyHdrMemsP(xaMtyMembers(alHead(nth(2, m)), nth(0, cx)), hk, nth(1, cx))
	} else if (pairp(m) && alEqual(alHead(m), "vn") && alEqual(nth(1, m), "vec")) {
		return xaMtyHdrMemsP(xaMtyMembers(nth(2, m), nth(0, cx)), hk, nth(1, cx))
	} else {
		return true
	}
}

// True when some member of `ms` may hold a header of kind `hk`: a heterogeneous slot, or one whose runtime classes may.
func xaMtyHdrMemsP(ms any, hk any, st0 any) any {
	if (ms == nil) {
		return nil
	} else if (alEqual(alHead(ms), "__het__") || alTruthy(xaMtyHdrClsP(xaMtyClasses(alHead(ms), st0), hk))) {
		return true
	} else {
		return xaMtyHdrMemsP(alTail(ms), hk, st0)
	}
}

// True when class list `cs` holds a class a header of kind `hk` may occupy: an unknown value, a symbol (`t` and
// singletons included) for a struct's tag (`"S"`), an integer for an ADT's variant tag (`"D"`), either for `"B"`.
func xaMtyHdrClsP(cs any, hk any) any {
	if (cs == nil) {
		return nil
	} else if (alEqual(alHead(cs), "ANY") ||
		((!(alEqual(hk, "D"))) &&
			(alTruthy(xaStrIn(alHead(cs), "SYM", "T")) || alTruthy(xaMtyPfxP(alHead(cs), "SYM:")))) ||
		((!(alEqual(hk, "S"))) && alTruthy(xaStrIn(alHead(cs), "FIX", "BIG")))) {
		return true
	} else {
		return xaMtyHdrClsP(alTail(cs), hk)
	}
}

// Header kind of nominal `nm`, as its emitted tests compare slot 0 with `eq`: `"S"` for a struct (its tag symbol),
// `"D"` for an ADT (an integer variant tag), `"B"` (both) when the nominal is unknown.
func xaMtyHdrKind(nm any, cx any) any {
	tm := xaSbGetVal(alCat(" ?typmeta:", nm), nth(1, cx))
	if (pairp(tm) == nil) {
		return "B"
	} else if alTruthy(nth(3, tm)) {
		return "D"
	} else {
		return "S"
	}
}

// Nominal predicate inclusion: the nominal's own atoms (a newtype member read through its erased base, as the
// runtime test sees it), plus plain vectors that may hold its header (forgeries).
func xaMtyNomMayP(nm any, m any, cls any, cx any) any {
	return alOr(
		alAnd(alEqual(cls, "VEC"), func() any { return xaMtyVecSymP(m, xaMtyHdrKind(nm, cx), cx) }),
		func() any {
			return alAnd(
				xaMtyRtNomP(m, nm, nth(1, cx)),
				func() any {
					return alOr(alEqual(cls, "S"), func() any { return xaMtyPfxP(cls, "D:") })
				},
			)
		},
	)
}

// Predicate inclusion for a base-type string member `tm` of a pattern type.
func xaMtyStrMayP(tm any, m any, cls any, cx any) any {
	if alTruthy(xaNtCodeP(tm)) {
		return xaMtyNtMayP(xaNtCodeName(tm), m, cls, cx)
	} else if alTruthy(xaStrIn(tm, "i64", "fixnum")) {
		return alEqual(cls, "FIX")
	} else if alTruthy(xaStrIn(tm, "int", "integer")) {
		return xaStrIn(cls, "FIX", "BIG")
	} else if alTruthy(xaStrIn(tm, "num", "number")) {
		return xaStrIn(cls, "FIX", "BIG", "F64")
	} else if alEqual(tm, "f64") {
		return alEqual(cls, "F64")
	} else if alEqual(tm, "str") {
		return alEqual(cls, "STR")
	} else if alEqual(tm, "sym") {
		return alOr(
			alEqual(cls, "SYM"),
			func() any {
				return alOr(alEqual(cls, "T"), func() any { return xaMtyPfxP(cls, "SYM:") })
			},
		)
	} else if alTruthy(xaSymLitP(tm)) {
		return (alEqual(cls, "SYM") || alEqual(cls, alCat("SYM:", xaSymLitName(tm))))
	} else if alEqual(tm, "bool") {
		return xaStrIn(cls, "T", "NIL")
	} else if alEqual(tm, "nil") {
		return alEqual(cls, "NIL")
	} else if alEqual(tm, "list") {
		return xaStrIn(cls, "NIL", "PAIR")
	} else if alEqual(tm, "pair") {
		return alEqual(cls, "PAIR")
	} else if alTruthy(xaStrIn(tm, "vec", "tuple")) {
		return xaMtyVecpClsP(cls)
	} else if alEqual(tm, "pvec") {
		return alEqual(cls, "PVEC")
	} else if alEqual(tm, "map") {
		return xaStrIn(cls, "MAP", "R")
	} else if alTruthy(xaTypIsStructP(tm)) {
		return xaMtyNomMayP(alSub(tm, 7, alLen(tm)), m, cls, cx)
	} else {
		return alEqual(cls, alCat("K:", tm))
	}
}

// True when a record type member `tm` and a record member `m` are provably disjoint: a closed side lacks a key the
// other requires, or a shared key carries two different singleton symbol types.
func xaMtyRecsDisjointP(tm any, m any, cx any) any {
	a := xaGtrecFlat(tm, nth(0, cx))
	b := xaGtrecFlat(m, nth(0, cx))
	return alOr(
		xaMtyLacksReqP(xaGtrecFFields(a), b),
		func() any {
			return alOr(
				xaMtyLacksReqP(xaGtrecFFields(b), a),
				func() any {
					return xaMtySingClashP(xaGtrecFFields(a), xaGtrecFFields(b), nth(0, cx))
				},
			)
		},
	)
}

// True when closed record view `fv` lacks a key that field list `fs` requires.
func xaMtyLacksReqP(fs any, fv any) any {
	if alTruthy(xaGtrecFOpen(fv)) {
		return nil
	} else if (fs == nil) {
		return nil
	} else if (alTruthy(nth(1, alHead(fs))) &&
		(xaAirOptBwHeadGroup(xaGtrecFFields(fv), alHead(alHead(fs))) == nil)) {
		return true
	} else {
		return xaMtyLacksReqP(alTail(fs), fv)
	}
}

// True when some key of `as` and `bs` has two different singleton symbol types.
func xaMtySingClashP(as any, bs any, subst any) any {
	if (as == nil) {
		return nil
	} else {
		f := alHead(as)
		g := xaAirOptBwHeadGroup(bs, alHead(f))
		x := xaGtypDeref(nth(2, f), subst)
		y := func() any { if (g == nil) { return nil }; return xaGtypDeref(nth(2, g), subst) }()
		if (alTruthy(xaSymLitP(x)) && alTruthy(xaSymLitP(y)) && (!(alEqual(x, y)))) {
			return true
		} else {
			return xaMtySingClashP(alTail(as), bs, subst)
		}
	}
}

// Predicate inclusion for one member `tm` of a pattern type against atom `(m . cls)`.
func xaMtyTmMayP(tm any, m any, cls any, cx any) any {
	if alTruthy(xaTrdynMtyOpaqueP(tm, m)) {
		return xaMtyErr(cx, alCat("dyn values are opaque; call a trait method of ", xaTrdynMtyTrait(m)))
	} else if (tm == nil) {
		return true
	} else if alEqual(cls, "ANY") {
		return true
	} else if stringp(tm) {
		return xaMtyStrMayP(tm, m, cls, cx)
	} else if (pairp(tm) && alEqual(alHead(tm), "g")) {
		nm := nth(1, tm)
		if alTruthy(xaGtrecNameP(nm)) {
			return (alEqual(cls, "MAP") || (alEqual(cls, "R") && (xaMtyRecsDisjointP(tm, m, cx) == nil)))
		} else if alEqual(nm, "list") {
			return xaStrIn(cls, "NIL", "PAIR")
		} else if alEqual(nm, "pair") {
			return alEqual(cls, "PAIR")
		} else if alTruthy(xaStrIn(nm, "vec", "tuple")) {
			return xaMtyVecpClsP(cls)
		} else if alEqual(nm, "pvec") {
			return alEqual(cls, "PVEC")
		} else if alEqual(nm, "map") {
			return xaStrIn(cls, "MAP", "R")
		} else if alTruthy(xaStrIn(nm, "pid", "future")) {
			return alEqual(cls, alCat("K:", nm))
		} else if (!(xaNtRep(nm, nth(1, cx)) == nil)) {
			return xaMtyNtMayP(nm, m, cls, cx)
		} else {
			return xaMtyNomMayP(nm, m, cls, cx)
		}
	} else if (pairp(tm) && alEqual(alHead(tm), "vn")) {
		if alEqual(nth(1, tm), "vec") {
			return xaMtyVecpClsP(cls)
		} else {
			return alEqual(cls, alCat("K:", nth(1, tm)))
		}
	} else if (pairp(tm) && alEqual(alHead(tm), "fn")) {
		return alEqual(cls, "K:fn")
	} else {
		return true
	}
}

// True when every value of atom `(m . cls)` passes member `tm`'s test and is a value of `tm` (`ex`: `t` exact,
// `nil` non-refined inexact, `'ref` refined alias or inline refinement). Exactness never covers a newtype member,
// and a refined pattern whose predicate was erased never covers any atom.
func xaMtyTmCoversP(tm any, m any, cls any, ex any, cx any) any {
	if alEq(ex, alSym("ref")) {
		return nil
	} else if (tm == nil) {
		return true
	} else if alEqual(cls, "ANY") {
		return nil
	} else if (xaMtyTmMayP(tm, m, cls, cx) == nil) {
		return nil
	} else if alEqual(cls, "R") {
		return xaMtySubP(m, tm, cx)
	} else if (alEqual(cls, "SYM") && alTruthy(xaSymLitP(tm))) {
		return nil
	} else if (alEqual(cls, "VEC") && (!(xaMtyNom(tm) == nil))) {
		return nil
	} else if (alEqual(cls, "MAP") &&
		pairp(tm) &&
		alEqual(alHead(tm), "g") &&
		alTruthy(xaGtrecNameP(nth(1, tm)))) {
		return nil
	} else {
		return alOr(
			(alEq(ex, true) && (xaMtyNtMemberP(m, nth(1, cx)) == nil)),
			func() any {
				return xaMtySubP(m, tm, cx)
			},
		)
	}
}

// True when some member of `tms` satisfies `xa-mty-tm-may-p`.
func xaMtyTmsMayP(tms any, m any, cls any, cx any) any {
	if (tms == nil) {
		return nil
	} else if alTruthy(xaMtyTmMayP(alHead(tms), m, cls, cx)) {
		return true
	} else {
		return xaMtyTmsMayP(alTail(tms), m, cls, cx)
	}
}

// True when some member of `tms` covers the atom.
func xaMtyTmsCoversP(tms any, m any, cls any, ex any, cx any) any {
	if (tms == nil) {
		return nil
	} else if alTruthy(xaMtyTmCoversP(alHead(tms), m, cls, ex, cx)) {
		return true
	} else {
		return xaMtyTmsCoversP(alTail(tms), m, cls, ex, cx)
	}
}

// `(members . exactness)` of a raw pattern type (`'ref` when refined, else `t`/`nil`).
func xaMtyTyInfo(rawt any, cx any) any {
	tr := xaMtyTyTerm(rawt, cx)
	return alCons(xaMtyMembers(alHead(tr), nth(0, cx)), func() any { if alTruthy(alTail(tr)) { return alSym("ref") }; return xaMtyExactP(alHead(tr), nil, cx) }())
}

// True when a record pattern summary (fields `fs`, closed flag) can never match record member `m`.
func xaMtyPatRecDisjointP(closed any, fs any, m any, cx any) any {
	fv := xaGtrecFlat(m, nth(0, cx))
	return alOr(
		alAnd(closed, func() any { return xaMtyOmitsReqP(xaGtrecFFields(fv), fs) }),
		func() any {
			return xaMtyPatKeyClashP(fs, fv, cx)
		},
	)
}

// True when a closed pattern's field summaries `fs` omit a required key of record fields `rfs`.
func xaMtyOmitsReqP(rfs any, fs any) any {
	if (rfs == nil) {
		return nil
	} else if (alTruthy(nth(1, alHead(rfs))) && (assoc(alHead(alHead(rfs)), fs) == nil)) {
		return true
	} else {
		return xaMtyOmitsReqP(alTail(rfs), fs)
	}
}

// True when a required pattern key is missing from a closed record, or a singleton literal sub-pattern meets a
// different singleton field type.
func xaMtyPatKeyClashP(fs any, fv any, cx any) any {
	if (fs == nil) {
		return nil
	} else {
		pf := alHead(fs)
		rf := xaAirOptBwHeadGroup(xaGtrecFFields(fv), alHead(pf))
		sub := nth(2, pf)
		ft := func() any { if (rf == nil) { return nil }; return xaGtypDeref(nth(2, rf), nth(0, cx)) }()
		if ((rf == nil) && (xaGtrecFOpen(fv) == nil) && alEqual(nth(1, pf), "req")) {
			return true
		} else if (alEqual(alHead(sub), "sym") &&
			alTruthy(xaSymLitP(ft)) &&
			(!(alEqual(ft, alCat("sym:", nth(1, sub)))))) {
			return true
		} else {
			return xaMtyPatKeyClashP(alTail(fs), fv, cx)
		}
	}
}

// Raises a checker diagnostic in the current function.
func xaMtyErr(cx any, msg any) any {
	panic(alCat("Type error in ", alCat(nth(4, cx), alCat(": ", msg))))
}

// Display of a raw pattern type (a refined alias shows its own name).
func xaMtyRawDisp(rawt any) any {
	if (alEqual(xaMpatHn(rawt), "__xa_refined") &&
		pairp(alTail(alTail(rawt))) &&
		stringp(nth(2, rawt))) {
		return nth(2, rawt)
	} else {
		return formatSexp(rawt)
	}
}

// Display of a checker type term.
func xaMtyFmt(t0 any, cx any) any {
	if (t0 == nil) {
		return "any"
	} else {
		return xaGtypFmtEval(t0, nth(0, cx), nil)
	}
}

// Predicate inclusion for a literal pattern of kind `k`.
func xaMtyLitMayP(k any, cls any) any {
	if alEqual(k, "str") {
		return alEqual(cls, "STR")
	} else if alEqual(k, "fix") {
		return alEqual(cls, "FIX")
	} else if alEqual(k, "big") {
		return alEqual(cls, "BIG")
	} else if alEqual(k, "f64") {
		return alEqual(cls, "F64")
	} else if alEqual(k, "vec") {
		return xaMtyVecpClsP(cls)
	} else {
		return true
	}
}

// True when some summary of `ss` may match the atom.
func xaMtySumsMayP(ss any, m any, cls any, cx any) any {
	if (ss == nil) {
		return nil
	} else if alTruthy(xaMtySumMayP(alHead(ss), m, cls, cx)) {
		return true
	} else {
		return xaMtySumsMayP(alTail(ss), m, cls, cx)
	}
}

// True when a value of atom `(m . cls)` may match an arm with summary `s`.
func xaMtySumMayP(s any, m any, cls any, cx any) any {
	k := alHead(s)
	if alEqual(k, "or") {
		return xaMtySumsMayP(nth(1, s), m, cls, cx)
	} else if alEqual(k, "w") {
		return true
	} else if alEqual(cls, "ANY") {
		return true
	} else if alEqual(k, "nil") {
		return alEqual(cls, "NIL")
	} else if alEqual(k, "t") {
		return alEqual(cls, "T")
	} else if alEqual(k, "sym") {
		return (alEqual(cls, "SYM") || alEqual(cls, alCat("SYM:", nth(1, s))))
	} else if alEqual(k, "lit") {
		return xaMtyLitMayP(nth(1, s), cls)
	} else if alEqual(k, "pair") {
		return alEqual(cls, "PAIR")
	} else if alEqual(k, "vec") {
		return xaMtyVecpClsP(cls)
	} else if alEqual(k, "ty") {
		return xaMtyTmsMayP(alHead(xaMtyTyInfo(nth(1, s), cx)), m, cls, cx)
	} else if alEqual(k, "rec") {
		return (alEqual(cls, "MAP") ||
			(alEqual(cls, "R") && (xaMtyPatRecDisjointP(nth(1, s), nth(2, s), m, cx) == nil)))
	} else if alEqual(k, "var") {
		return alOr(
			alAnd(alEqual(cls, "VEC"), func() any { return xaMtyVecSymP(m, "D", cx) }),
			func() any {
				return alAnd(
					alEqual(cls, alCat("D:", nth(2, s))),
					func() any {
						return xaMtyRtNomP(m, nth(1, s), nth(1, cx))
					},
				)
			},
		)
	} else if alEqual(k, "struct") {
		return alOr(
			alAnd(alEqual(cls, "VEC"), func() any { return xaMtyVecSymP(m, "S", cx) }),
			func() any {
				return alAnd(alEqual(cls, "S"), func() any { return xaMtyRtNomP(m, nth(1, s), nth(1, cx)) })
			},
		)
	} else {
		return true
	}
}

// True when some summary of `ss` covers the atom.
func xaMtySumsCoversP(ss any, m any, cls any, cx any) any {
	if (ss == nil) {
		return nil
	} else if alTruthy(xaMtySumCoversP(alHead(ss), m, cls, cx)) {
		return true
	} else {
		return xaMtySumsCoversP(alTail(ss), m, cls, cx)
	}
}

// True when every value of atom `(m . cls)` matches an (unguarded) arm with summary `s`.
func xaMtySumCoversP(s any, m any, cls any, cx any) any {
	k := alHead(s)
	if alEqual(k, "or") {
		return xaMtySumsCoversP(nth(1, s), m, cls, cx)
	} else if alEqual(k, "w") {
		return true
	} else if alEqual(k, "nil") {
		return alEqual(cls, "NIL")
	} else if alEqual(k, "t") {
		return alEqual(cls, "T")
	} else if alEqual(k, "sym") {
		return alEqual(cls, alCat("SYM:", nth(1, s)))
	} else if alEqual(k, "pair") {
		return alAnd(nth(1, s), func() any { return alEqual(cls, "PAIR") })
	} else if alEqual(k, "ty") {
		return alAnd(
			nth(2, s),
			func() any {
				return func() any {
					ti := xaMtyTyInfo(nth(1, s), cx)
					return xaMtyTmsCoversP(alHead(ti), m, cls, alTail(ti), cx)
				}()
			},
		)
	} else if alEqual(k, "rec") {
		return xaMtyRecCoversP(nth(1, s), nth(2, s), m, cls, cx)
	} else if alEqual(k, "var") {
		return alAnd(
			nth(3, s),
			func() any {
				return (alEqual(cls, alCat("D:", nth(2, s))) && alEqual(xaMtyNom(m), nth(1, s)))
			},
		)
	} else if alEqual(k, "struct") {
		return alAnd(nth(2, s), func() any { return (alEqual(cls, "S") && alEqual(xaMtyNom(m), nth(1, s))) })
	} else {
		return nil
	}
}

// True when a record field sub-pattern summary accepts every value of field type `ft`.
func xaMtySubOkP(sub any, ft any, cx any) any {
	d := xaGtypDeref(ft, nth(0, cx))
	if alEqual(alHead(sub), "w") {
		return true
	} else if alEqual(alHead(sub), "sym") {
		return alEqual(d, alCat("sym:", nth(1, sub)))
	} else if alEqual(alHead(sub), "nil") {
		return alEqual(d, "nil")
	} else if alEqual(alHead(sub), "rec") {
		return alAnd(
			xaGtrecTermP(d),
			func() any {
				return xaMtyRecCoversP(nth(1, sub), nth(2, sub), d, "R", cx)
			},
		)
	} else if alEqual(alHead(sub), "ty") {
		return alAnd(nth(2, sub), func() any { return xaMtyTyCoversAllP(nth(1, sub), d, cx) })
	} else {
		return nil
	}
}

// True when type pattern `rawt` covers every atom of type `d` (a nested type pattern on a record field).
func xaMtyTyCoversAllP(rawt any, d any, cx any) any {
	ti := xaMtyTyInfo(rawt, cx)
	ms := xaMtyMembers(d, nth(0, cx))
	return xaMtyCoversAtomsP(xaMtyAtoms(ms, 0, nth(1, cx), nil), ms, alHead(ti), alTail(ti), cx)
}

// True when every atom is covered by some member of `tms`.
func xaMtyCoversAtomsP(atoms any, ms any, tms any, ex any, cx any) any {
	if (atoms == nil) {
		return true
	} else if alTruthy(xaMtyTmsCoversP(tms, nth(alHead(alHead(atoms)), ms), alTail(alHead(atoms)), ex, cx)) {
		return xaMtyCoversAtomsP(alTail(atoms), ms, tms, ex, cx)
	} else {
		return nil
	}
}

// True when every pattern field summary matches every value of record view `fv`.
func xaMtyRecFieldsOkP(fs any, fv any, cx any) any {
	if (fs == nil) {
		return true
	} else {
		pf := alHead(fs)
		mode := nth(1, pf)
		rf := xaAirOptBwHeadGroup(xaGtrecFFields(fv), alHead(pf))
		ok := func() any {
			if (rf == nil) {
				return (alEqual(mode, "dflt") ||
					(alEqual(mode, "opt") &&
						(alEqual(alHead(nth(2, pf)), "w") ||
							(alEqual(alHead(nth(2, pf)), "nil") && (xaGtrecFOpen(fv) == nil)))))
			} else if alTruthy(nth(1, rf)) {
				return xaMtySubOkP(nth(2, pf), nth(2, rf), cx)
			} else if alEqual(mode, "req") {
				return nil
			} else if alEqual(mode, "dflt") {
				return true
			} else {
				return (alEqual(alHead(nth(2, pf)), "w") && true)
			}
		}()
		return alAnd(ok, func() any { return xaMtyRecFieldsOkP(alTail(fs), fv, cx) })
	}
}

// True when every key of record fields `rfs` is listed in pattern fields `fs`.
func xaMtyAllListedP(rfs any, fs any) any {
	if (rfs == nil) {
		return true
	} else if (assoc(alHead(alHead(rfs)), fs) == nil) {
		return nil
	} else {
		return xaMtyAllListedP(alTail(rfs), fs)
	}
}

// Record pattern coverage: a closed pattern listing every key of a closed record, or an open pattern listing only
// keys the record declares, with irrefutable (or the field's singleton) sub-patterns; `(record &open)` covers maps.
func xaMtyRecCoversP(closed any, fs any, m any, cls any, cx any) any {
	if alEqual(cls, "MAP") {
		return ((!alTruthy(closed)) && (fs == nil))
	} else if alEqual(cls, "R") {
		fv := xaGtrecFlat(m, nth(0, cx))
		return alAnd(
			alOr(
				(!alTruthy(closed)),
				func() any {
					return alAnd((xaGtrecFOpen(fv) == nil), func() any { return xaMtyAllListedP(xaGtrecFFields(fv), fs) })
				},
			),
			func() any {
				return xaMtyRecFieldsOkP(fs, fv, cx)
			},
		)
	} else {
		return nil
	}
}

// Atoms of `atoms` not covered by any summary of `sums`.
func xaMtyUncovered(atoms any, sums any, ms any, cx any, acc any) any {
	if (atoms == nil) {
		return reverse(acc)
	} else {
		a := alHead(atoms)
		return xaMtyUncovered(
			alTail(atoms),
			sums,
			ms,
			cx,
			func() any { if alTruthy(xaMtySumsCoversP(sums, nth(alHead(a), ms), alTail(a), cx)) { return acc }; return alCons(a, acc) }(),
		)
	}
}

// True when summary `s` may match some atom of `atoms`.
func xaMtyAnyMayP(s any, atoms any, ms any, cx any) any {
	if (atoms == nil) {
		return nil
	} else if alTruthy(xaMtySumMayP(s, nth(alHead(alHead(atoms)), ms), alTail(alHead(atoms)), cx)) {
		return true
	} else {
		return xaMtyAnyMayP(s, alTail(atoms), ms, cx)
	}
}

// Display of an atom for the exhaustiveness diagnostic.
func xaMtyAtomDisp(a any, ms any, cx any) any {
	cls := alTail(a)
	m := nth(alHead(a), ms)
	if alEqual(cls, "FIX") {
		return "i64"
	} else if alEqual(cls, "BIG") {
		return "int outside i64"
	} else if alEqual(cls, "F64") {
		return "f64"
	} else if alEqual(cls, "STR") {
		return "str"
	} else if alEqual(cls, "SYM") {
		return "sym"
	} else if alEqual(cls, "T") {
		return "t"
	} else if alEqual(cls, "NIL") {
		return "nil"
	} else if alEqual(cls, "PAIR") {
		return "non-empty list"
	} else if alTruthy(xaMtyPfxP(cls, "SYM:")) {
		return alCat("'", alSub(cls, 4, alLen(cls)))
	} else if alTruthy(xaMtyPfxP(cls, "D:")) {
		return alCat("variant ", alCat(alSub(cls, 2, alLen(cls)), alCat(" of ", xaMtyFmt(m, cx))))
	} else {
		return xaMtyFmt(m, cx)
	}
}

// Admissibility (rule 2) of a top-level type pattern against the residual atoms.
func xaMtyChkAdmissible(s any, res any, ms any, st any, cx any) any {
	tr := xaMtyTyTerm(nth(1, s), cx)
	tms := xaMtyMembers(alHead(tr), nth(0, cx))
	ex := func() any { if alTruthy(alTail(tr)) { return alSym("ref") }; return xaMtyExactP(alHead(tr), nil, cx) }()
	return xaMtyAdmLoop(res, tms, alHead(tr), ex, nth(1, s), ms, st, cx)
}

// Walks the residual atoms for `xa-mty-chk-admissible`; an exact pattern decides every member but a newtype one,
// whose erased values pass the test without being values of the pattern type, and a forgery of a nominal member of
// the pattern (`xa-mty-tms-forge-p`).
func xaMtyAdmLoop(res any, tms any, term any, ex any, rawt any, ms any, st any, cx any) any {
	if (res == nil) {
		return true
	} else {
		a := alHead(res)
		m := nth(alHead(a), ms)
		cls := alTail(a)
		if alTruthy(xaMtyAdmBadP(m, cls, tms, term, ex, cx)) {
			return xaMtyErr(
				cx,
				alCat("type pattern ", alCat(xaMtyRawDisp(rawt), alCat(" cannot be decided against ", alCat(xaMtyFmt(st, cx), alCat(": ", alCat(xaMtyFmt(m, cx), alCat(" passes the same runtime test", xaMtyAdmHint(
					m,
					alOr(xaMtyNtMemberP(m, nth(1, cx)), func() any { return xaMtyNtTmsMayP(tms, m, cls, cx) }),
					cx,
				)))))))),
			)
		} else {
			return xaMtyAdmLoop(alTail(res), tms, term, ex, rawt, ms, st, cx)
		}
	}
}

// True when atom `(m . cls)` passes the test of pattern members `tms` (of type `term`, exact when `ex` is `t`,
// refined when `ex` is `'ref`) without being a value of it: an erased refined pattern never decides any passing atom.
func xaMtyAdmBadP(m any, cls any, tms any, term any, ex any, cx any) any {
	return alAnd(
		xaMtyTmsMayP(tms, m, cls, cx),
		func() any {
			return alAnd(
				(alEq(ex, alSym("ref")) || alEqual(cls, "ANY") || (xaMtySubP(m, term, cx) == nil)),
				func() any {
					return alOr(
						(!(alEq(ex, true))),
						func() any {
							return alOr(xaMtyNtMemberP(m, nth(1, cx)), func() any { return xaMtyTmsForgeP(tms, m, cls, cx) })
						},
					)
				},
			)
		},
	)
}

// True when atom `(m . cls)` passes the test of a struct or ADT member of pattern members `tms` as a forgery of it
// (`xa-mty-forge-p`, every variant of an ADT considered), which no exactness of the pattern decides, or the test of a
// record member holding such a field (`xa-mty-rec-fld-bad-p`).
func xaMtyTmsForgeP(tms any, m any, cls any, cx any) any {
	if (tms == nil) {
		return nil
	} else if alTruthy(xaMtyTmForgeP(alHead(tms), m, cls, cx)) {
		return true
	} else {
		return xaMtyTmsForgeP(alTail(tms), m, cls, cx)
	}
}

// `xa-mty-tms-forge-p` for one pattern member `tm` whose test the atom may pass: a nominal (no newtype), or a record.
func xaMtyTmForgeP(tm any, m any, cls any, cx any) any {
	nm := xaMtyNom(tm)
	if alTruthy(xaMtyNtMemberP(tm, nth(1, cx))) {
		return nil
	} else if (xaMtyTmMayP(tm, m, cls, cx) == nil) {
		return nil
	} else if (!(nm == nil)) {
		return xaMtyForgeP(nm, nil, m, cls, cx)
	} else if (pairp(tm) && alEqual(alHead(tm), "g") && alTruthy(xaGtrecNameP(nth(1, tm)))) {
		return xaMtyRecFldBadP(tm, m, cx)
	} else {
		return nil
	}
}

// True when the record type pattern member `tm` (exact, so every field type is) would read a field of member `m` its
// test does not decide: the field's type is not admissible (`xa-mty-adm-bad-p`) against the type `m` gives the key
// (`xa-mty-key-type`), so `(: r (record (:d DO)))` cannot read a forging `(tuple i64 UserId)`, a type parameter or a
// newtype over `DO` under `:d` as a `DO`, exactly as `(record (:d (: d DO)))` cannot.
func xaMtyRecFldBadP(tm any, m any, cx any) any {
	return xaMtyRecFldLoop(xaGtrecFFields(xaGtrecFlat(tm, nth(0, cx))), m, cx)
}

// Worker of `xa-mty-rec-fld-bad-p` over the pattern's fields `(key required type)`.
func xaMtyRecFldLoop(fs any, m any, cx any) any {
	if (fs == nil) {
		return nil
	} else if alTruthy(func() any {
		kt := xaMtyKeyType(m, alHead(alHead(fs)), cx)
		return alAnd(
			(!(alEq(kt, alSym("none")))),
			func() any {
				return xaMtyTypeAdmBadP(nth(2, alHead(fs)), kt, cx)
			},
		)
	}()) {
		return true
	} else {
		return xaMtyRecFldLoop(alTail(fs), m, cx)
	}
}

// Value type member `m` gives key `k` under a record test: a record's declared field type (`'none` when a closed one
// lacks the key or `m` is a length-indexed vector, never a map), a typed map's value type, a rigid member itself, and
// for a key an open record does not declare a rigid unknown (its value may be anything, as `xa-mty-open-field` has
// it, never a gradual `any`), else `any`.
func xaMtyKeyType(m any, k any, cx any) any {
	if (m == nil) {
		return nil
	} else if (pairp(m) && alEqual(alHead(m), "g") && alTruthy(xaGtrecNameP(nth(1, m)))) {
		fv := xaGtrecFlat(m, nth(0, cx))
		rf := xaAirOptBwHeadGroup(xaGtrecFFields(fv), k)
		if (!(rf == nil)) {
			return nth(2, rf)
		} else if alTruthy(xaGtrecFOpen(fv)) {
			return []any{"tp", "__xa_open_key"}
		} else {
			return alSym("none")
		}
	} else if (pairp(m) &&
		alTruthy(xaStrIn(alHead(m), "g", "m")) &&
		alEqual(nth(1, m), "map") &&
		pairp(alTail(nth(2, m)))) {
		if alEqual(xaGtypDeref(nth(1, nth(2, m)), nth(0, cx)), "__het__") {
			return nil
		} else {
			return nth(1, nth(2, m))
		}
	} else if (pairp(m) && alEqual(alHead(m), "vn")) {
		return alSym("none")
	} else if alTruthy(xaMtyRigidP(m)) {
		return m
	} else {
		return nil
	}
}

// True when pattern type `tk` is not admissible against some atom of type `kt` (`xa-mty-adm-bad-p`).
func xaMtyTypeAdmBadP(tk any, kt any, cx any) any {
	ms := xaMtyMembers(kt, nth(0, cx))
	return xaMtyAtomsAdmBadP(
		xaMtyAtoms(ms, 0, nth(1, cx), nil),
		ms,
		xaMtyMembers(tk, nth(0, cx)),
		tk,
		xaMtyExactP(tk, nil, cx),
		cx,
	)
}

// Worker of `xa-mty-type-adm-bad-p` over the atoms of `ms`.
func xaMtyAtomsAdmBadP(atoms any, ms any, tms any, tk any, ex any, cx any) any {
	if (atoms == nil) {
		return nil
	} else if alTruthy(xaMtyAdmBadP(nth(alHead(alHead(atoms)), ms), alTail(alHead(atoms)), tms, tk, ex, cx)) {
		return true
	} else {
		return xaMtyAtomsAdmBadP(alTail(atoms), ms, tms, tk, ex, cx)
	}
}

// Advice closing an admissibility diagnostic for member `m`: a newtype on either side (`nt`) shares its base's
// representation, so no runtime test separates them; a type parameter or a length-indexed vector may hold any
// representation (`xa-mty-rigid-p`); an `any` value may be a vector forging the header; otherwise an earlier arm or an
// element test does.
func xaMtyAdmHint(m any, nt any, cx any) any {
	if alTruthy(nt) {
		return " (a newtype is erased to its base representation, so no runtime test tells them apart)"
	} else if alTruthy(xaMtyRigidP(m)) {
		return " (its values may have any representation, so no runtime test tells them apart)"
	} else if ((m == nil) || alEqual(m, "__unk__")) {
		return " (an any value may be a vector forging its header, so no runtime test decides it; give the value a precise type)"
	} else {
		return alCat(" (match ", alCat(xaMtyFmt(m, cx), " first or test the elements)"))
	}
}

// True when a newtype member of pattern members `tms` may accept atom `(m . cls)`.
func xaMtyNtTmsMayP(tms any, m any, cls any, cx any) any {
	if (tms == nil) {
		return nil
	} else if (alTruthy(xaMtyNtMemberP(alHead(tms), nth(1, cx))) &&
		alTruthy(xaMtyTmMayP(alHead(tms), m, cls, cx))) {
		return true
	} else {
		return xaMtyNtTmsMayP(alTail(tms), m, cls, cx)
	}
}

// Admissibility of a struct, variant or record arm (summary `s`, an `or` of them included) against the residual atoms
// `res`: a newtype member over that nominal (`(or P2 Pt)` for `(Pt a b)`, `(or Sh Shape)` for `(Circle r)`), or over a
// map, record or unknown base for a record arm (`(or FakeRec (record (:f Port)))`), passes the arm's test exactly as
// the base's own values do, so the arm could neither tell them apart nor keep its identity; a plain vector or an
// unknown value forging the nominal's header is refused as a type pattern of that nominal is (`xa-mty-nom-forge-p`).
func xaMtyChkNomAdm(s any, pat any, res any, ms any, st any, cx any) any {
	a := xaMtyNomNtHit([]any{s}, res, ms, cx)
	if (a == nil) {
		return true
	} else {
		m := nth(alHead(a), ms)
		return xaMtyErr(
			cx,
			alCat("pattern ", alCat(formatSexp(pat), alCat(" cannot be decided against ", alCat(xaMtyFmt(st, cx), alCat(": ", alCat(xaMtyFmt(m, cx), alCat(" passes the same runtime test", xaMtyAdmHint(m, xaMtyNtMemberP(m, nth(1, cx)), cx)))))))),
		)
	}
}

// First residual atom a struct, variant or record summary on the worklist `stk` (an `or` spread) cannot decide (a
// newtype member matching through its erased base, or a forgery), else nil; an atom, so an `any` member is a hit too.
func xaMtyNomNtHit(stk any, res any, ms any, cx any) any {
	if (stk == nil) {
		return nil
	} else if (alEqual(alHead(alHead(stk)), "or") && pairp(nth(1, alHead(stk)))) {
		return xaMtyNomNtHit(xaAppendFast(nth(1, alHead(stk)), alTail(stk)), res, ms, cx)
	} else if alTruthy(xaStrIn(alHead(alHead(stk)), "struct", "var", "rec")) {
		a := func() any { if alEqual(alHead(alHead(stk)), "rec") { return xaMtyRecNtAtom(alHead(stk), res, ms, cx) }; return xaMtyNomNtAtom(alHead(stk), res, ms, cx) }()
		if (a == nil) {
			return xaMtyNomNtHit(alTail(stk), res, ms, cx)
		} else {
			return a
		}
	} else {
		return xaMtyNomNtHit(alTail(stk), res, ms, cx)
	}
}

// First atom of `res` with a newtype member that record summary `s` may match (its erased base is a map, a record or
// unknown, `xa-mty-nt-classes`), else nil.
func xaMtyRecNtAtom(s any, res any, ms any, cx any) any {
	if (res == nil) {
		return nil
	} else {
		m := nth(alHead(alHead(res)), ms)
		if (alTruthy(xaMtyNtMemberP(m, nth(1, cx))) &&
			alTruthy(xaMtySumMayP(s, m, alTail(alHead(res)), cx))) {
			return alHead(res)
		} else {
			return xaMtyRecNtAtom(s, alTail(res), ms, cx)
		}
	}
}

// First atom of `res` that struct or variant summary `s` cannot decide: a newtype member whose erased base is the
// nominal of `s` at the atom class `s` tests (`"S"`, or `"D:<variant>"`) or is unknown (an `"ANY"` atom: a parametric
// base, a generic newtype over `(? (D a))` included), or a forgery of the nominal (`xa-mty-nom-forge-p`), else nil.
func xaMtyNomNtAtom(s any, res any, ms any, cx any) any {
	if (res == nil) {
		return nil
	} else {
		m := nth(alHead(alHead(res)), ms)
		cls := alTail(alHead(res))
		if ((alTruthy(xaMtyNtMemberP(m, nth(1, cx))) &&
				(alEqual(cls, "ANY") ||
					(alTruthy(xaMtyRtNomP(m, nth(1, s), nth(1, cx))) &&
						alTruthy(func() any { if alEqual(alHead(s), "var") { return alEqual(cls, alCat("D:", nth(2, s))) }; return alEqual(cls, "S") }())))) ||
			alTruthy(xaMtyNomForgeP(s, m, cls, cx))) {
			return alHead(res)
		} else {
			return xaMtyNomNtAtom(s, alTail(res), ms, cx)
		}
	}
}

// True when atom `(m . cls)` may forge the nominal of struct or variant summary `s` (`xa-mty-forge-p`, for the
// summary's own variant).
func xaMtyNomForgeP(s any, m any, cls any, cx any) any {
	return xaMtyForgeP(
		nth(1, s),
		func() any { if alEqual(alHead(s), "var") { return nth(2, s) }; return nil }(),
		m,
		cls,
		cx,
	)
}

// True when atom `(m . cls)` may pass the header test of struct or ADT `nm` (of its variant `v`, of any variant when
// `v` is nil) without being a value of it, so a pattern of `nm` would type what it reads as the declared fields: a
// plain vector that may hold the header (`xa-mty-vec-sym-p`) when `nm` is inexact (parameterized, or holding a refined
// newtype or an effect claim) or its slots do not soundly fill the fields (`xa-mty-vec-forge-bad-p`; the header test
// checks the tag and the length, never a field, while no plain vector passes the test of a raw unboxed struct,
// `xa-mty-raw-struct-p`), a value of a known type whose classes are unknown (`xa-mty-rigid-p`), or an `any` / `"__unk__"`
// value when no unknown value may be cast to `nm` (`xa-gtyp-eff-cast-bad-p`), when `m` is `"__unk__"` on a boxed nominal,
// or under `--strict-types` when a boxed nominal pattern would type a declared field (`xa-mty-payload-p`). Unboxed raw
// structs are exempt for both `any` and `"__unk__"` because their module-qualified raw tag cannot be forged by a vector.
func xaMtyForgeP(nm any, v any, m any, cls any, cx any) any {
	nt := xaMtyOpenAdt(alCat("struct:", nm), cx)
	if alEqual(cls, "VEC") {
		return alAnd(
			xaMtyVecSymP(m, xaMtyHdrKind(nm, cx), cx),
			func() any {
				return alOr(
					(xaMtyExactP(nt, nil, cx) == nil),
					func() any {
						return alAnd((xaMtyRawStructP(nm, cx) == nil), func() any { return xaMtyVecForgeBadP(nm, v, m, cx) })
					},
				)
			},
		)
	} else if alEqual(cls, "ANY") {
		return alOr(
			xaMtyRigidP(m),
			func() any {
				return alOr(
					(alEqual(m, "__unk__") && (xaMtyRawStructP(nm, cx) == nil)),
					func() any {
						return alOr(
							xaGtypEffCastBadP(nt, nth(0, cx)),
							func() any {
								return alAnd(
									(m == nil),
									func() any {
										return alAnd(
											(xaMtyRawStructP(nm, cx) == nil),
											func() any {
												return alAnd(xaGtypSubstStrictP(nth(0, cx)), func() any { return xaMtyPayloadP(nm, v, cx) })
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
		return nil
	}
}

// True when a pattern of nominal `nm` types a declared field: its variant `v` has one (an unknown variant fails
// closed), some variant has one when `v` is nil, the struct has one; an unknown nominal fails closed.
func xaMtyPayloadP(nm any, v any, cx any) any {
	tm := xaSbGetVal(alCat(" ?typmeta:", nm), nth(1, cx))
	if (pairp(tm) == nil) {
		return true
	} else if alTruthy(nth(3, tm)) {
		return xaMtyVarsPayloadP(nth(2, tm), v)
	} else {
		return pairp(nth(2, tm))
	}
}

// Worker of `xa-mty-payload-p` over an ADT's raw variants `(name T ...)` (a nullary one lists no type).
func xaMtyVarsPayloadP(vs any, v any) any {
	if (vs == nil) {
		return (!(v == nil))
	} else if ((!(v == nil)) &&
		(!(alEqual(stringDowncase(alStr(func() any { if pairp(alHead(vs)) { return alHead(alHead(vs)) }; return alHead(vs) }())), v)))) {
		return xaMtyVarsPayloadP(alTail(vs), v)
	} else if (pairp(alHead(vs)) && pairp(alTail(alHead(vs)))) {
		return true
	} else if (v == nil) {
		return xaMtyVarsPayloadP(alTail(vs), v)
	} else {
		return nil
	}
}

// True when struct `nm` has the unboxed raw `f64` or `i64` representation codegen picks (a monomorphic struct of one to
// six such fields, `xa-typ-all-f64-fields-p`, `xa-typ-all-i64-fields-p`), whose header test no plain vector passes.
func xaMtyRawStructP(nm any, cx any) any {
	rec := xaSbGetVal(alCat("struct:", nm), nth(1, cx))
	return alAnd(
		pairp(rec),
		func() any {
			return alAnd(
				numberp(alHead(rec)),
				func() any {
					return alAnd(
						(alHead(rec) >= 0),
						func() any {
							return alAnd(
								(xaTypStypesGenericP(alCat("struct:", nm), nth(1, cx)) == nil),
								func() any {
									return alOr(xaTypAllF64FieldsP(alTail(rec)), func() any { return xaTypAllI64FieldsP(alTail(rec)) })
								},
							)
						},
					)
				},
			)
		},
	)
}

// True for a member of a known type whose runtime classes are unknown (a rigid type parameter `("tp" a)`, a
// length-indexed vector): unlike `any`, which casts gradually, its values are never values of a nominal, yet any of
// them may pass the nominal's test (a type parameter may stand for a forging tuple, or for the nominal at other type
// arguments). An unbound inference variable is gradual; applications, heterogeneous vectors and functions have
// classes of their own (`xa-mty-classes`).
func xaMtyRigidP(m any) any {
	return (pairp(m) && (!(alTruthy(xaStrIn(alHead(m), "uv", "g", "m", "h", "fn", "vn")))))
}

// True when vector member `m` may pass the header test of a variant `v` of the claim-free monomorphic nominal `nm` (of
// every variant when `v` is nil, of the struct itself) holding slots that do not soundly fill the variant's declared
// fields (`xa-mty-slots-ok-p`), which a pattern of it would read at their declared types; an unknown nominal fails
// closed.
func xaMtyVecForgeBadP(nm any, v any, m any, cx any) any {
	tm := xaSbGetVal(alCat(" ?typmeta:", nm), nth(1, cx))
	if (pairp(tm) == nil) {
		return true
	} else if alTruthy(nth(3, tm)) {
		return xaMtyVarsBadP(nth(2, tm), v, nth(1, tm), m, cx, nil)
	} else {
		return xaMtyFldsBadP(nth(2, tm), nth(1, tm), m, cx)
	}
}

// Worker of `xa-mty-vec-forge-bad-p` over an ADT's raw variants `(name T ...)` (a nullary one lists no type); `hit`
// records that variant `v` was met, so a variant missing from the declaration fails closed.
func xaMtyVarsBadP(vs any, v any, tps any, m any, cx any, hit any) any {
	if (vs == nil) {
		return ((!(v == nil)) && (hit == nil))
	} else if (pairp(alHead(vs)) && ((v == nil) || alEqual(stringDowncase(alStr(alHead(alHead(vs)))), v))) {
		if alTruthy(xaMtyFldsBadP(alTail(alHead(vs)), tps, m, cx)) {
			return true
		} else {
			return xaMtyVarsBadP(alTail(vs), v, tps, m, cx, true)
		}
	} else {
		return xaMtyVarsBadP(alTail(vs), v, tps, m, cx, hit)
	}
}

// True when vector member `m` may hold `n + 1` slots for the `n` raw field types `raws` (declared under parameters
// `tps`, read as the claim tables read declarations) and its slots do not soundly fill them.
func xaMtyFldsBadP(raws any, tps any, m any, cx any) any {
	ss := xaMtyVecSlots(m, xaListLen(raws), cx)
	if alEq(ss, alSym("none")) {
		return nil
	} else if alEq(ss, alSym("bad")) {
		return true
	} else {
		return (xaMtySlotsOkP(ss, xaGtypRawList(raws, xaGtypClaimTmap(tps, nil), nth(1, cx), nil), cx) == nil)
	}
}

// Types of slots 1..`n` of a value of vector member `m` with the `n + 1` slots a header test for `n` fields requires:
// a `(vec T)` repeats `T`, a tuple or a heterogeneous vector gives its own slots (an unknown one, and every slot of a
// bare vector, is `any`); `'none` when no value of `m` has that length (a tuple of another arity), `'bad` for an erased
// newtype, whose base slots are not read here.
func xaMtyVecSlots(m any, n any, cx any) any {
	if alTruthy(xaMtyNtMemberP(m, nth(1, cx))) {
		return alSym("bad")
	} else if (pairp(m) &&
		alTruthy(xaStrIn(alHead(m), "g", "m")) &&
		alEqual(nth(1, m), "vec") &&
		pairp(nth(2, m))) {
		return xaMtyRepN(alHead(nth(2, m)), n, nil)
	} else if (pairp(m) &&
		alTruthy(xaStrIn(alHead(m), "g", "m")) &&
		alEqual(nth(1, m), "tuple") &&
		pairp(nth(2, m))) {
		if alEqual(xaListLen(nth(2, m)), (n + 1)) {
			return alTail(nth(2, m))
		} else {
			return alSym("none")
		}
	} else if (pairp(m) && alEqual(alHead(m), "vn") && alEqual(nth(1, m), "vec")) {
		ln := xaVluDerefLen(nth(3, m), nth(0, cx))
		if (numberp(ln) && (!(alEqual(ln, (n + 1))))) {
			return alSym("none")
		} else {
			return xaMtyRepN(nth(2, m), n, nil)
		}
	} else if (pairp(m) && alEqual(alHead(m), "h")) {
		return xaMtyHetSlots(
			func() any { if pairp(alTail(alTail(m))) { return nth(2, m) }; return nil }(),
			1,
			n,
			nil,
		)
	} else {
		return xaMtyRepN(nil, n, nil)
	}
}

// A list of `n` copies of `x`.
func xaMtyRepN(x any, n any, acc any) any {
	if (n > 0) {
		return xaMtyRepN(x, (n - 1), alCons(x, acc))
	} else {
		return acc
	}
}

// Slots `i`..`n` of heterogeneous slot types `ds` (`any` past its end).
func xaMtyHetSlots(ds any, i any, n any, acc any) any {
	if (i > n) {
		return reverse(acc)
	} else {
		return xaMtyHetSlots(ds, (i + 1), n, alCons(xaNthSafe(i, ds), acc))
	}
}

// True when slot types `ss` soundly fill field types `fs`, position by position (`xa-mty-slot-ok-p`).
func xaMtySlotsOkP(ss any, fs any, cx any) any {
	if ((ss == nil) || (fs == nil)) {
		return true
	} else if alTruthy(xaMtySlotOkP(alHead(ss), alHead(fs), cx)) {
		return xaMtySlotsOkP(alTail(ss), alTail(fs), cx)
	} else {
		return nil
	}
}

// True when every value of slot type `s` is a value of field type `f` (`xa-mty-sub-p`), or, outside `--strict-types`,
// `s` is unknown or holds an `any` hole and unifies with `f` gradually (refused for a field making a claim, as an `any`
// value cast to the nominal itself is).
func xaMtySlotOkP(s any, f any, cx any) any {
	return alOr(
		xaMtySubP(s, f, cx),
		func() any {
			return alAnd(
				(xaGtypSubstStrictP(nth(0, cx)) == nil),
				func() any {
					return alAnd(
						alOr(
							(xaGtypDeref(s, nth(0, cx)) == nil),
							func() any {
								return xaMtyHolesP([]any{s}, nth(0, cx), 0)
							},
						),
						func() any {
							return (!(alHead(xaGtypUnifyOne(s, f, nth(3, cx))) == nil))
						},
					)
				},
			)
		},
	)
}

// Record members of `ms`.
func xaMtyRecMembers(ms any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else if (pairp(alHead(ms)) &&
		alEqual(alHead(alHead(ms)), "g") &&
		alTruthy(xaGtrecNameP(nth(1, alHead(ms))))) {
		return xaMtyRecMembers(alTail(ms), alCons(alHead(ms), acc))
	} else {
		return xaMtyRecMembers(alTail(ms), acc)
	}
}

// Record pattern rules (rule 5) against a scrutinee with exactly one record member `r`: unknown keys and
// `:opt` on a required key.
func xaMtyChkRecSingle(fs any, r any, cx any) any {
	if (fs == nil) {
		return true
	} else {
		pf := alHead(fs)
		fv := xaGtrecFlat(r, nth(0, cx))
		rf := xaAirOptBwHeadGroup(xaGtrecFFields(fv), alHead(pf))
		if ((rf == nil) && (xaGtrecFOpen(fv) == nil)) {
			return xaMtyErr(
				cx,
				alCat("record pattern key ", alCat(alHead(pf), alCat(" is not a key of ", xaMtyFmt(r, cx)))),
			)
		} else if ((!(rf == nil)) && alTruthy(nth(1, rf)) && (!(alEqual(nth(1, pf), "req")))) {
			return xaMtyErr(
				cx,
				alCat("key ", alCat(alHead(pf), alCat(" is required in ", alCat(xaMtyFmt(r, cx), "; drop :opt")))),
			)
		} else {
			return xaMtyChkRecSingle(alTail(fs), r, cx)
		}
	}
}

// Rule 5 for a top-level record arm `i`.
func xaMtyChkRecArm(s any, pat any, i any, atoms any, ms any, st any, cx any) any {
	rms := xaMtyRecMembers(ms, nil)
	if (pairp(rms) &&
		(alTail(rms) == nil) &&
		(xaMtyHasAnyP(atoms) == nil) &&
		alEqual(xaListLen(ms), 1)) {
		return xaMtyChkRecSingle(nth(2, s), alHead(rms), cx)
	} else if (pairp(rms) && (alTail(rms) == nil)) {
		return xaMtyChkRecOptOnly(nth(2, s), alHead(rms), cx)
	} else {
		return true
	}
}

// `:opt` on a key the single record member requires.
func xaMtyChkRecOptOnly(fs any, r any, cx any) any {
	if (fs == nil) {
		return true
	} else {
		pf := alHead(fs)
		rf := xaAirOptBwHeadGroup(xaGtrecFFields(xaGtrecFlat(r, nth(0, cx))), alHead(pf))
		if ((!(rf == nil)) && alTruthy(nth(1, rf)) && (!(alEqual(nth(1, pf), "req")))) {
			return xaMtyErr(
				cx,
				alCat("key ", alCat(alHead(pf), alCat(" is required in ", alCat(xaMtyFmt(r, cx), "; drop :opt")))),
			)
		} else {
			return xaMtyChkRecOptOnly(alTail(fs), r, cx)
		}
	}
}

// Reachability (rule 8) and the never-matching arm diagnostic (rule 5).
func xaMtyChkReach(s any, pat any, i any, res any, atoms any, ms any, st any, cx any) any {
	if alTruthy(xaMtyAnyMayP(s, res, ms, cx)) {
		return true
	} else if (xaMtyAnyMayP(s, atoms, ms, cx) == nil) {
		return xaMtyErr(
			cx,
			alCat("match arm ", alCat(alStr(i), alCat(" (", alCat(formatSexp(pat), alCat(") can never match ", xaMtyFmt(st, cx)))))),
		)
	} else {
		return xaMtyErr(
			cx,
			alCat("unreachable match arm ", alCat(alStr(i), alCat(" (", alCat(formatSexp(pat), "): every value it matches is matched by an earlier arm")))),
		)
	}
}

// Missing variants recorded by the expander's matrix for data type `d`, or `'all` when `d` has no entry.
func xaMtyInfoMissing(d any, info any) any {
	if (info == nil) {
		return alSym("all")
	} else if alEqual(alHead(alHead(info)), d) {
		return nth(2, alHead(info))
	} else {
		return xaMtyInfoMissing(d, alTail(info))
	}
}

// True when an atom list holds a gradual `any` member (plain `any`, explicit `("ea")`, or an unbound inference
// variable) rather than a rigid type parameter `("tp" ...)` or opaque `"__unk__"`.
func xaMtyGradualAnyP(atoms any, ms any) any {
	if (atoms == nil) {
		return nil
	} else if (alEqual(alTail(alHead(atoms)), "ANY") &&
		alTruthy(func() any {
			m := nth(alHead(alHead(atoms)), ms)
			return alOr(
				(m == nil),
				func() any {
					return alOr(xaGtypEaP(m), func() any { return (pairp(m) && alEqual(alHead(m), "uv")) })
				},
			)
		}())) {
		return true
	} else {
		return xaMtyGradualAnyP(alTail(atoms), ms)
	}
}

// Exhaustiveness (rule 7): every residual atom must be covered by the variant matrix, unless a gradual `any` atom
// exists outside `--strict-types` (rigid type parameters `("tp" ...)` and opaque `"__unk__"` always require coverage).
func xaMtyChkExhaust(res any, atoms any, ms any, st any, info any, cx any) any {
	if ((xaGtypSubstStrictP(nth(0, cx)) == nil) && alTruthy(xaMtyGradualAnyP(atoms, ms))) {
		return true
	} else if (res == nil) {
		return true
	} else {
		a := alHead(res)
		cls := alTail(a)
		miss := func() any { if alTruthy(xaMtyPfxP(cls, "D:")) { return xaMtyInfoMissing(xaMtyNom(nth(alHead(a), ms)), info) }; return alSym("all") }()
		if ((!(alEq(miss, alSym("all")))) && (xaAirDualStrMemP(alSub(cls, 2, alLen(cls)), miss) == nil)) {
			return xaMtyChkExhaust(alTail(res), atoms, ms, st, info, cx)
		} else {
			return xaMtyErr(
				cx,
				alCat("non-exhaustive match on ", alCat(xaMtyFmt(st, cx), alCat(": missing ", xaMtyAtomDisp(a, ms, cx)))),
			)
		}
	}
}

// Applies rule 5 (`xa-mty-chk-rec-arm`) to a top-level record summary and every record leaf inside a top-level `or`.
func xaMtyChkRecArms(stk any, pat any, i any, atoms any, ms any, st any, cx any) any {
	if (stk == nil) {
		return true
	} else if (alEqual(alHead(alHead(stk)), "or") && pairp(nth(1, alHead(stk)))) {
		return xaMtyChkRecArms(xaAppendFast(nth(1, alHead(stk)), alTail(stk)), pat, i, atoms, ms, st, cx)
	} else if alEqual(alHead(alHead(stk)), "rec") {
		_ok := xaMtyChkRecArm(alHead(stk), pat, i, atoms, ms, st, cx)
		return xaMtyChkRecArms(alTail(stk), pat, i, atoms, ms, st, cx)
	} else {
		return xaMtyChkRecArms(alTail(stk), pat, i, atoms, ms, st, cx)
	}
}

// Walks the arms of a typed match: admissibility, record rules, reachability, then exhaustiveness.
func xaMtyArmLoop(arms any, i any, res any, atoms any, ms any, st any, info any, cx any) any {
	if (arms == nil) {
		return xaMtyChkExhaust(res, atoms, ms, st, info, cx)
	} else {
		a := alHead(arms)
		pat := nth(0, a)
		s := nth(1, a)
		_adm := func() any { if alEqual(alHead(s), "ty") { return xaMtyChkAdmissible(s, res, ms, st, cx) }; return true }()
		_nom := func() any { if alTruthy(xaStrIn(alHead(s), "struct", "var", "or", "rec")) { return xaMtyChkNomAdm(s, pat, res, ms, st, cx) }; return true }()
		_rec := func() any { if alTruthy(xaStrIn(alHead(s), "rec", "or")) { return xaMtyChkRecArms([]any{s}, pat, i, atoms, ms, st, cx) }; return true }()
		_reach := func() any { if alTruthy(nth(3, a)) { return true }; return xaMtyChkReach(s, pat, i, res, atoms, ms, st, cx) }()
		nres := func() any { if alTruthy(nth(2, a)) { return res }; return xaMtyUncovered(res, []any{s}, ms, cx, nil) }()
		return xaMtyArmLoop(alTail(arms), (i + 1), nres, atoms, ms, st, info, cx)
	}
}

// Analysis of a typed match over scrutinee type `st`.
func xaMtyAnalyze(st any, arms any, info any, cx any) any {
	ms := xaMtyMembers(st, nth(0, cx))
	atoms := xaMtyAtoms(ms, 0, nth(1, cx), nil)
	return xaMtyArmLoop(arms, 1, atoms, atoms, ms, st, info, cx)
}

// First newtype member of type `t0` erased to the struct or ADT named `nm` (its values pass every pattern of `nm`),
// else nil.
func xaMtyNtOverNom(t0 any, nm any, cx any) any {
	return xaMtyNtOverLoop(xaMtyMembers(t0, nth(0, cx)), nm, cx)
}

// Worker of `xa-mty-nt-over-nom` over the members `ms`.
func xaMtyNtOverLoop(ms any, nm any, cx any) any {
	if (ms == nil) {
		return nil
	} else if (alTruthy(xaMtyNtMemberP(alHead(ms), nth(1, cx))) &&
		alTruthy(xaMtyRtNomP(alHead(ms), nm, nth(1, cx)))) {
		return alHead(ms)
	} else {
		return xaMtyNtOverLoop(alTail(ms), nm, cx)
	}
}

// Admissibility of a plain variant `match` arm of data type `nm` over a value of static type `t0` (the legacy match a
// typed one is not, read at its field binders): a newtype over `nm` among the members passes the arm's test like the
// base's own values, so the arm is refused as `xa-mty-chk-nom-adm` refuses one in a typed match.
func xaMtyChkNomMember(t0 any, nm any, cx any) any {
	m := xaMtyNtOverNom(t0, nm, cx)
	if (m == nil) {
		return true
	} else {
		return xaMtyErr(
			cx,
			alCat("a ", alCat(nm, alCat(" variant pattern cannot be decided against ", alCat(xaMtyFmt(t0, cx), alCat(": ", alCat(xaMtyFmt(m, cx), alCat(" passes the same runtime test", xaMtyAdmHint(m, true, cx)))))))),
		)
	}
}

// Resolves an ADT discriminant integer `tagk` to `(adt-name . variant-name)` via `st0`, or nil when unknown.
func xaMtyTagVarInfo(tagk any, st0 any) any {
	dt := xaSbGetVal(alCat("datatag:", alStr(tagk)), st0)
	if (stringp(dt) && alTruthy(xaTypIsStructP(dt))) {
		adt := alSub(dt, 7, alLen(dt))
		dhit := xaSbGetVal(alCat("data:", adt), st0)
		tm := xaSbGetVal(alCat(" ?typmeta:", adt), st0)
		if (pairp(dhit) && numberp(alHead(dhit)) && pairp(tm) && pairp(nth(2, tm))) {
			idx := (tagk - alHead(dhit))
			rvs := nth(2, tm)
			if ((idx >= 0) && (idx < xaListLen(rvs))) {
				v := nth(idx, rvs)
				return alCons(adt, stringDowncase(alStr(func() any { if pairp(v) { return alHead(v) }; return v }())))
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Runs `xa-mty-chk-nom-adm` for a legacy struct/variant pattern when local `vnm` contains opaque `"__unk__"`.
func xaMtyChkLegacyUnkNom(vnm any, sum any, pat any, env any, state any, dyn any) any {
	hit := xaAvlGet(vnm, alHead(env))
	if (hit == nil) {
		return true
	} else {
		st := xaGtypDeref(alTail(hit), alHead(dyn))
		ms := xaMtyMembers(st, alHead(dyn))
		if (xaAirDualStrMemP("__unk__", ms) == nil) {
			return true
		} else {
			cx := xaMtyCx(state, dyn)
			atoms := xaMtyAtoms(ms, 0, nth(1, cx), nil)
			return xaMtyChkNomAdm(sum, pat, atoms, ms, st, cx)
		}
	}
}

// Admissibility check for a legacy `match` boxed-struct or ADT-variant header `and`-test against `"__unk__"`,
// emitting the clean typed-match diagnostic before the lowered `vec-len`/`vec-ref` checks run.
func xaMtyChkLegacyAnd(expr any, env any, state any, dyn any) any {
	spr := xaStructMatchTestPair(expr)
	if (!(spr == nil)) {
		return xaMtyChkLegacyUnkNom(
			alHead(spr),
			[]any{"struct", alTail(spr), true},
			alSym(alTail(spr)),
			env,
			state,
			dyn,
		)
	} else if (alEqual(xaListLen(alTail(expr)), 2) &&
		pairp(nth(1, expr)) &&
		alEqual(xaListLen(alTail(nth(1, expr))), 1) &&
		symbolp(nth(1, nth(1, expr))) &&
		pairp(nth(2, expr)) &&
		symbolp(alHead(nth(2, expr))) &&
		alEqual(alStr(alHead(nth(2, expr))), "and") &&
		alEqual(xaListLen(alTail(nth(2, expr))), 2)) {
		p2b := nth(2, nth(2, expr))
		if (pairp(p2b) &&
			symbolp(alHead(p2b)) &&
			alEqual(alStr(alHead(p2b)), "__xa_b_eq") &&
			alEqual(xaListLen(alTail(p2b)), 2) &&
			numberp(nth(2, p2b))) {
			vi := xaMtyTagVarInfo(nth(2, p2b), alVecRef(state, 3))
			if (vi == nil) {
				return true
			} else {
				return xaMtyChkLegacyUnkNom(
					alStr(nth(1, nth(1, expr))),
					[]any{"var", alHead(vi), alTail(vi), true},
					alSym(alTail(vi)),
					env,
					state,
					dyn,
				)
			}
		} else {
			return true
		}
	} else {
		return true
	}
}

// Tail-recursive arm loop for `xa-mty-chk-legacy-case` checking each numeric ADT tag clause against `"__unk__"`.
func xaMtyChkLegacyCaseArms(cls any, atoms any, ms any, st any, cx any) any {
	if (cls == nil) {
		return true
	} else {
		cl := alHead(cls)
		ks := func() any { if pairp(cl) { return alHead(cl) }; return nil }()
		if (pairp(ks) && (alTail(ks) == nil) && numberp(alHead(ks))) {
			vi := xaMtyTagVarInfo(alHead(ks), nth(1, cx))
			_c := func() any { if (vi == nil) { return true }; return xaMtyChkNomAdm([]any{"var", alHead(vi), alTail(vi), true}, alSym(alTail(vi)), atoms, ms, st, cx) }()
			return xaMtyChkLegacyCaseArms(alTail(cls), atoms, ms, st, cx)
		} else {
			return xaMtyChkLegacyCaseArms(alTail(cls), atoms, ms, st, cx)
		}
	}
}

// Admissibility check for a legacy `match` ADT jump-table `case` against `"__unk__"`, emitting the clean typed-match
// diagnostic before the lowered `vec-len`/`vec-ref` tag probe runs.
func xaMtyChkLegacyCase(scrut any, cls any, env any, state any, dyn any) any {
	if (pairp(scrut) &&
		alEqual(alHead(scrut), alSym("if")) &&
		alEqual(xaListLen(alTail(scrut)), 3) &&
		alEqual(nth(3, scrut), -1)) {
		vref := nth(2, scrut)
		if (pairp(vref) &&
			symbolp(alHead(vref)) &&
			alEqual(alStr(alHead(vref)), "__xa_b_vec-ref") &&
			alEqual(xaListLen(alTail(vref)), 2) &&
			symbolp(nth(1, vref)) &&
			alEqual(nth(2, vref), 0)) {
			hit := xaAvlGet(alStr(nth(1, vref)), alHead(env))
			if (hit == nil) {
				return true
			} else {
				st := xaGtypDeref(alTail(hit), alHead(dyn))
				ms := xaMtyMembers(st, alHead(dyn))
				if (xaAirDualStrMemP("__unk__", ms) == nil) {
					return true
				} else {
					cx := xaMtyCx(state, dyn)
					atoms := xaMtyAtoms(ms, 0, nth(1, cx), nil)
					return xaMtyChkLegacyCaseArms(cls, atoms, ms, st, cx)
				}
			}
		} else {
			return true
		}
	} else {
		return true
	}
}

// Analysis context from the checker state and the current `dyn`.
func xaMtyCx(state any, dyn any) any {
	return []any{alHead(dyn), alVecRef(state, 3), alVecRef(state, 7), dyn, alVecRef(state, 0)}
}

// Distinct member indices of `atoms` whose atom passes `pred` over `(m cls)` (`kind` selects the predicate).
func xaMtyResIdx(atoms any, ms any, tms any, cx any, acc any) any {
	if (atoms == nil) {
		return reverse(acc)
	} else {
		a := alHead(atoms)
		return xaMtyResIdx(
			alTail(atoms),
			ms,
			tms,
			cx,
			func() any {
				if ((xaAirDualStrMemP(alHead(a), acc) == nil) &&
					alTruthy(xaMtyTmsMayP(tms, nth(alHead(a), ms), alTail(a), cx))) {
					return alCons(alHead(a), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Join of candidate types; a `nil` candidate makes the join of the others optional (`str` + `nil` = `(? str)`)
// rather than leaving it to the gradual join.
func xaMtyJoinAll(ts any, dflt any, dyn any) any {
	if alTruthy(xaAirDualStrMemP("nil", ts)) {
		r := xaMtyJoinRaw(xaGtypDropNilLoop(ts, nil), "nil", dyn)
		return alCons(func() any { if alEqual(alHead(r), "nil") { return "nil" }; return xaGtypMkOpt(alHead(r)) }(), alTail(r))
	} else {
		return xaMtyJoinRaw(ts, dflt, dyn)
	}
}

// Joins a list of types into one `(type . dyn)`; an empty list yields `dflt`. The gradual join stands only when it
// keeps every candidate's precision; a lossy one (`xa-mty-join-lossy-p`) gives way to the closed union of the
// candidates, so a later pattern, field read or call still sees each member (a tuple forging a nominal, a type
// parameter, an erased newtype, a field type) instead of an `any` it would admit. When some candidate is already `any`,
// the full gradual fold runs without early bailout so a negative-obligation candidate still keeps its obligation.
func xaMtyJoinRaw(ts any, dflt any, dyn any) any {
	if (ts == nil) {
		return alCons(dflt, dyn)
	} else if (alTail(ts) == nil) {
		return alCons(alHead(ts), dyn)
	} else if alTruthy(xaGtypAnyNilP(ts, alHead(dyn))) {
		return xaMtyJoinFold(ts, dyn, nil)
	} else {
		r := xaMtyJoinFold(ts, dyn, true)
		if alTruthy(xaMtyJoinLossyP(alHead(r), ts, alHead(alTail(r)))) {
			return alCons(xaGtypMkOr(ts), dyn)
		} else {
			return r
		}
	}
}

// Gradual join (`xa-gtyp-join2`) of two or more candidates, left to right; returns `(type . dyn)`. When `bail-p` holds
// (no input candidate is `any`), an `any` or loose partial join (`xa-mty-loose-p`) with candidates left gives `any`, so
// the caller keeps their closed union: a later step can drop the loose mark (an inferred `(vec T 2)` joined with
// `(vec T 3)` or `(vec T)` is a plain `(vec T)`) or wash `any` into a negative-obligation candidate
// (`xa-gtyp-join-any-claim`).
func xaMtyJoinFold(ts any, dyn any, bailP any) any {
	if (alTail(ts) == nil) {
		return alCons(alHead(ts), dyn)
	} else {
		r := xaGtypJoin2(alHead(ts), nth(1, ts), dyn)
		if (alTruthy(bailP) &&
			pairp(alTail(alTail(ts))) &&
			((xaGtypDeref(alHead(r), alHead(alTail(r))) == nil) ||
				alTruthy(xaMtyLooseP(alHead(r), alHead(alTail(r)))))) {
			return alCons(nil, alTail(r))
		} else {
			return xaMtyJoinFold(alCons(alHead(r), alTail(alTail(ts))), alTail(r), bailP)
		}
	}
}

// True when the gradual join `r` of candidates `ts`, none of them `any`, loses precision: `r` is `any`, or is loose
// (`xa-mty-loose-p`: an `any` slot or field, a bare container, an open record tail, an inferred vector index) while
// some candidate is not that same type (`(tuple i64 UserId)` with `DO` is `any`, `(record (:d UserId))` with
// `(record (:d i64))` is `(record (:d any))`, `(vec i64)` with a bare `vec` is `any`, `(vec OrderId 2)` with a bare
// `vec` is the inferred `(vec OrderId 2)` the bare member never promised).
func xaMtyJoinLossyP(r any, ts any, subst any) any {
	if alTruthy(xaGtypAnyNilP(ts, subst)) {
		return nil
	} else if (xaGtypDeref(r, subst) == nil) {
		return true
	} else if (xaMtyLooseP(r, subst) == nil) {
		return nil
	} else {
		return (!(alTruthy(xaMtyAllSameP(ts, xaGtypResolveEval(r, subst, nil), subst))))
	}
}

// True when every candidate of `ts` resolves to the resolved type `rr`.
func xaMtyAllSameP(ts any, rr any, subst any) any {
	if (ts == nil) {
		return true
	} else if alEqual(xaGtypResolveEval(alHead(ts), subst, nil), rr) {
		return xaMtyAllSameP(alTail(ts), rr, subst)
	} else {
		return nil
	}
}

// True when type `t0` is loose: it holds a hole (`xa-mty-holes-p`), an open record or an inferred vector index at any
// depth (`xa-mty-open-or-inf-p`).
func xaMtyLooseP(t0 any, subst any) any {
	return alOr(
		xaMtyHolesP([]any{t0}, subst, 0),
		func() any {
			return xaMtyOpenOrInfP([]any{t0}, subst, 0)
		},
	)
}

// True when a type term holds an open record (an anonymous tail or a row variable) or an inferred length-indexed
// vector (`("vn" kind elem len 'inf)`): a record join with an open side drops into the tail every key one side alone
// declares (`xa-gtrec-join-common`), and a later pattern reads it untyped; a join of `(vec T N)` with its bare kind
// gives the bare side `T` and `N` (`xa-gtyp-join-vn-one`), which no runtime test checks for an erased `T`.
func xaMtyOpenOrInfP(stk any, subst any, n any) any {
	if ((stk == nil) || (n > 4096)) {
		return nil
	} else {
		d := xaGtypDeref(alHead(stk), subst)
		rem := alTail(stk)
		if (alTruthy(xaGtrecTermP(d)) && alTruthy(xaGtrecFOpen(xaGtrecFlat(d, subst)))) {
			return true
		} else if alTruthy(xaGtypVnP(d)) {
			if alTruthy(xaGtypVnInferredP(d)) {
				return true
			} else {
				return xaMtyOpenOrInfP(alCons(nth(2, d), rem), subst, (n + 1))
			}
		} else if (pairp(d) &&
			alTruthy(xaStrIn(alHead(d), "g", "h", "m")) &&
			pairp(alTail(d)) &&
			pairp(alTail(alTail(d))) &&
			pairp(nth(2, d))) {
			return xaMtyOpenOrInfP(xaAppendFast(nth(2, d), rem), subst, (n + 1))
		} else if (pairp(d) && alEqual(alHead(d), "fn") && pairp(alTail(d)) && pairp(alTail(alTail(d)))) {
			return xaMtyOpenOrInfP(alCons(nth(2, d), xaAppendFast(nth(1, d), rem)), subst, (n + 1))
		} else if (pairp(d) && alTruthy(xaStrIn(alHead(d), "?", "or", "u"))) {
			return xaMtyOpenOrInfP(xaAppendFast(xaMtyMembers(d, subst), rem), subst, (n + 1))
		} else {
			return xaMtyOpenOrInfP(rem, subst, (n + 1))
		}
	}
}

// Clips each candidate member to the pattern type: a member already a subtype keeps its type, an opaque `"__unk__"`
// keeps unknown payloads on bare containers/callables/pids, else the type must keep every obligation the member owes.
func xaMtyClip(idxs any, ms any, term any, cx any, acc any) any {
	if (idxs == nil) {
		return reverse(acc)
	} else {
		m := nth(alHead(idxs), ms)
		return xaMtyClip(
			alTail(idxs),
			ms,
			term,
			cx,
			alCons(func() any {
				if (alTruthy(xaMtySubP(m, term, cx)) || alTruthy(xaMtySameAdtP(m, term, cx))) {
					return m
				} else if alEqual(m, "__unk__") {
					return xaMtyClipUnkEval(term, nth(0, cx), nil)
				} else {
					return xaMtyChkWiden(m, term, cx)
				}
			}(), acc),
		)
	}
}

// Explicit-stack specialization of pattern type `t0` when clipping opaque `"__unk__"`: preserves `"__unk__"` inside
// bare containers (`vec`/`tuple`/`pair`/`list`/`map`/`pvec`/`future`), record `any` fields, `fn`, and `pid`.
func xaMtyClipUnkEval(t0 any, subst any, kstk any) any {
	d := xaGtypDeref(t0, subst)
	if (d == nil) {
		return xaMtyClipUnkCont("__unk__", subst, kstk)
	} else if alTruthy(xaStrIn(d, "vec", "tuple")) {
		return xaMtyClipUnkCont([]any{"g", "vec", []any{"__unk__"}}, subst, kstk)
	} else if alEqual(d, "pair") {
		return xaMtyClipUnkCont([]any{"g", "pair", []any{"__unk__", "__unk__"}}, subst, kstk)
	} else if alEqual(d, "list") {
		return xaMtyClipUnkCont([]any{"g", "list", []any{"__unk__"}}, subst, kstk)
	} else if alEqual(d, "map") {
		return xaMtyClipUnkCont([]any{"g", "map", []any{"__unk__", "__unk__"}}, subst, kstk)
	} else if alEqual(d, "pvec") {
		return xaMtyClipUnkCont([]any{"g", "pvec", []any{"__unk__"}}, subst, kstk)
	} else if alEqual(d, "future") {
		return xaMtyClipUnkCont([]any{"g", "future", []any{"__unk__"}}, subst, kstk)
	} else if alTruthy(xaStrIn(d, "fn", "pid")) {
		return xaMtyClipUnkCont("__unk__", subst, kstk)
	} else if (pairp(d) && alEqual(alHead(d), "?") && pairp(alTail(d))) {
		return xaMtyClipUnkEval(nth(1, d), subst, alCons([]any{alSym("opt")}, kstk))
	} else if (pairp(d) && alEqual(alHead(d), "or") && pairp(alTail(d)) && pairp(nth(1, d))) {
		ms := nth(1, d)
		return xaMtyClipUnkEval(alHead(ms), subst, alCons([]any{alSym("or"), nil, alTail(ms)}, kstk))
	} else if alTruthy(xaGtrecTermP(d)) {
		fv := xaGtrecFlat(d, subst)
		fs := xaGtrecFFields(fv)
		if (fs == nil) {
			return xaMtyClipUnkCont(d, subst, kstk)
		} else {
			return xaMtyClipUnkEval(
				nth(2, alHead(fs)),
				subst,
				alCons([]any{alSym("rec"), alHead(fs), nil, alTail(fs), fv}, kstk),
			)
		}
	} else {
		return xaMtyClipUnkCont(d, subst, kstk)
	}
}

// Continuation for `xa-mty-clip-unk-eval` rebuilding optional, union, and record pattern types over `"__unk__"`.
func xaMtyClipUnkCont(val any, subst any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEq(kind, alSym("opt")) {
			return xaMtyClipUnkCont(xaGtypMkOpt(val), subst, rem)
		} else if alEq(kind, alSym("or")) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaMtyClipUnkCont(xaGtypMkOr(reverse(ndone)), subst, rem)
			} else {
				return xaMtyClipUnkEval(alHead(todo), subst, alCons([]any{alSym("or"), ndone, alTail(todo)}, rem))
			}
		} else {
			f0 := nth(1, fr)
			nf := []any{nth(0, f0), nth(1, f0), val}
			ndone := alCons(nf, nth(2, fr))
			todo := nth(3, fr)
			fv := nth(4, fr)
			if (todo == nil) {
				return xaMtyClipUnkCont(xaGtrecMk(reverse(ndone), nth(1, fv), nth(2, fv), nth(3, fv)), subst, rem)
			} else {
				return xaMtyClipUnkEval(
					nth(2, alHead(todo)),
					subst,
					alCons([]any{alSym("rec"), alHead(todo), ndone, alTail(todo), fv}, rem),
				)
			}
		}
	}
}

// Pattern type `term` bound for a known member `m` it does not contain. An exact pattern (`fn`, `vec`, `list`, `map`,
// `(record (:f any))`, ...) widens `m`, so a function inside `m` expecting a refined newtype would then take any value
// (message 18) and a value owing a negative effect obligation would lose it; both are refused.
func xaMtyChkWiden(m any, term any, cx any) any {
	if ((m == nil) || alTruthy(xaGtypEaP(m))) {
		return term
	} else {
		_nt := xaNtGchkRefinedIn(m, term, nth(1, cx), nth(0, cx))
		if (alTruthy(xaGtypEffClaimNegP(m, nth(0, cx))) && (xaGtypEffClaimNegP(term, nth(0, cx)) == nil)) {
			return xaMtyErr(
				cx,
				alCat("type pattern ", alCat(xaMtyFmt(term, cx), alCat(" would widen ", alCat(xaMtyFmt(m, cx), ", dropping the effect obligation it owes (match it at its own type)")))),
			)
		} else {
			return term
		}
	}
}

// True when member `m` applies the parameterized nominal that a bare `"struct:<n>"` pattern type names (the variant
// arm of a `(D T)` member): the bare name unifies with no instance, so the member keeps its own type arguments.
func xaMtySameAdtP(m any, term any, cx any) any {
	d := xaGtypDeref(m, nth(0, cx))
	return (stringp(term) &&
		pairp(d) &&
		alEqual(alHead(d), "g") &&
		pairp(alTail(d)) &&
		stringp(nth(1, d)) &&
		alEqual(term, alCat("struct:", nth(1, d))))
}

// Residual atoms of type `st` after the prior unguarded arm summaries `pri`, with its members: `(atoms . ms)`.
func xaMtyResidual(st any, pri any, cx any) any {
	ms := xaMtyMembers(st, nth(0, cx))
	atoms := xaMtyAtoms(ms, 0, nth(1, cx), nil)
	return alCons(func() any { if (pri == nil) { return atoms }; return xaMtyUncovered(atoms, pri, ms, cx, nil) }(), ms)
}

// Admissibility (rule 2) of a type-pattern marker over the static type `st` of the value it reads (the residual
// after `priors` at the top of an arm, the projection's type when nested); variant narrowing markers carry a fourth
// element and are exempt, since their arm's header test decides them.
func xaMtyChkAdmAt(st any, spec any, cx any) any {
	rs := xaMtyResidual(st, nth(2, spec), cx)
	return xaMtyChkAdmissible([]any{"ty", nth(1, spec), true}, alHead(rs), alTail(rs), st, cx)
}

// Admissibility of a variant or struct pattern inside another pattern, read through the marker `(__xa_mty D nil variant
// V priors)` (`(__xa_mty S nil struct S priors)` for a struct) over the static type `st` of the value it matches: a
// typed match's variant or struct arm rule (`xa-mty-chk-nom-adm`) against the residual after `priors`, which only a
// top-level position carries.
func xaMtyChkVarAt(st any, spec any, cx any) any {
	rs := xaMtyResidual(st, xaNthSafe(5, spec), cx)
	s := func() any { if alEqual(alStr(nth(3, spec)), "struct") { return []any{"struct", alStr(nth(1, spec)), true} }; return []any{"var", alStr(nth(1, spec)), alStr(nth(4, spec)), true} }()
	return xaMtyChkNomAdm(s, nth(4, spec), alHead(rs), alTail(rs), st, cx)
}

// Rule 4 binder type under `(: x T)`: the join of the residual members whose atoms may pass `T`, each clipped to
// `T`; returns `(type . dyn)`.
func xaMtyBinderType(st any, rawt any, pri any, cx any) any {
	tr := xaMtyTyTerm(rawt, cx)
	term := xaMtyOpenAdt(alHead(tr), cx)
	rs := xaMtyResidual(st, pri, cx)
	tms := xaMtyMembers(term, nth(0, cx))
	idxs := xaMtyResIdx(alHead(rs), alTail(rs), tms, cx, nil)
	return xaMtyJoinAll(xaMtyClip(idxs, alTail(rs), term, cx, nil), term, nth(3, cx))
}

// A bare `"struct:<n>"` naming a parameterized ADT with no effect parameter becomes `(n ? ...)`, so an `any` member
// clipped to a variant arm's type still reaches that ADT's accessors; any other type is returned unchanged.
func xaMtyOpenAdt(term any, cx any) any {
	n := func() any { if (stringp(term) && (alLen(term) > 7) && alEqual(alSub(term, 0, 7), "struct:")) { return alSub(term, 7, alLen(term)) }; return "" }()
	tm := func() any { if alEqual(n, "") { return nil }; return xaSbGetVal(alCat(" ?typmeta:", n), nth(1, cx)) }()
	if (pairp(tm) && (nth(0, tm) > 0) && alTruthy(xaMtyNoEffParamsP(nth(1, tm)))) {
		return []any{"g", n, xaMtyNils(nth(0, tm), nil)}
	} else {
		return term
	}
}

// True when no declared parameter name carries the effect `!` prefix.
func xaMtyNoEffParamsP(ps any) any {
	if (ps == nil) {
		return true
	} else if (stringp(alHead(ps)) && (alLen(alHead(ps)) > 0) && alEqual(alAt(alHead(ps), 0), 33)) {
		return nil
	} else {
		return xaMtyNoEffParamsP(alTail(ps))
	}
}

// A list of `n` gradual (`nil`) type arguments.
func xaMtyNils(n any, acc any) any {
	if (n > 0) {
		return xaMtyNils((n - 1), alCons(nil, acc))
	} else {
		return acc
	}
}

// Field type of key `k` (mode `req`, `opt`, `dflt`) contributed by one member, or `'none` when no value of it reaches
// the read (a closed record lacking the key under `req`/`dflt`, a member never a map); under `opt` such a record adds
// `nil`, and an open record lacking the key is refused (`xa-mty-open-field`). A typed or inferred map gives its value
// type; a member a map may hide in without one is `any` or refused.
func xaMtyMemberField(m any, k any, mode any, cx any) any {
	if (m == nil) {
		return nil
	} else if alEqual(m, "__unk__") {
		if alEqual(mode, "opt") {
			return xaGtypMkOpt("__unk__")
		} else {
			return "__unk__"
		}
	} else if (pairp(m) && alEqual(alHead(m), "g") && alTruthy(xaGtrecNameP(nth(1, m)))) {
		fv := xaGtrecFlat(m, nth(0, cx))
		rf := xaAirOptBwHeadGroup(xaGtrecFFields(fv), k)
		if (rf == nil) {
			if alTruthy(xaGtrecFOpen(fv)) {
				return xaMtyOpenField(m, k, cx)
			} else if alEqual(mode, "opt") {
				return "nil"
			} else {
				return alSym("none")
			}
		} else if (alEqual(mode, "opt") && (nth(1, rf) == nil)) {
			return xaGtypMkOpt(nth(2, rf))
		} else {
			return nth(2, rf)
		}
	} else if (pairp(m) &&
		alTruthy(xaStrIn(alHead(m), "g", "m")) &&
		alEqual(nth(1, m), "map") &&
		pairp(alTail(nth(2, m)))) {
		v := nth(1, nth(2, m))
		if alEqual(xaGtypDeref(v, nth(0, cx)), "__het__") {
			return xaMtyUnkField(m, cx)
		} else if alEqual(mode, "opt") {
			return xaGtypMkOpt(v)
		} else {
			return v
		}
	} else if alEqual(m, "map") {
		return nil
	} else if alTruthy(xaMtyNtMemberP(m, nth(1, cx))) {
		return xaMtyNtField(m, cx)
	} else if (pairp(m) && alEqual(alHead(m), "tp")) {
		return xaMtyTpField(m, mode, cx)
	} else if alTruthy(xaMtyMayMapP(m, cx)) {
		return xaMtyUnkField(m, cx)
	} else {
		return alSym("none")
	}
}

// An open record (an anonymous tail or a row variable) gives no type to a key it does not declare, while its values may
// hold that key with any value, so a record pattern reading it is refused, in every mode, as `get` refuses it.
func xaMtyOpenField(m any, k any, cx any) any {
	return xaMtyErr(
		cx,
		alCat("record pattern key ", alCat(k, alCat(" is not a key of ", alCat(xaMtyFmt(m, cx), " (an open record leaves its other keys untyped; declare the key, with :opt when it may be absent)")))),
	)
}

// True when a value of member `m` may pass a record pattern's `mapp` test: a runtime class of it is a map, a record
// or unknown (a length-indexed vector, which `xa-mty-classes` leaves unknown, is always a vector).
func xaMtyMayMapP(m any, cx any) any {
	return alAnd(
		((pairp(m) && alEqual(alHead(m), "vn")) == nil),
		func() any {
			return xaMtyClsMapP(xaMtyClasses(m, nth(1, cx)))
		},
	)
}

// True when class list `cs` holds a map, record or unknown class.
func xaMtyClsMapP(cs any) any {
	if (cs == nil) {
		return nil
	} else if alTruthy(xaStrIn(alHead(cs), "MAP", "R", "ANY")) {
		return true
	} else {
		return xaMtyClsMapP(alTail(cs))
	}
}

// Field type `any` of member `m`, a map whose value type is unknown (a `"__het__"` slot, a type parameter, an unknown
// member); refused when `m` owes a negative effect obligation, as `xa-gtyp-vecref-neg-chk` refuses an `any` element.
func xaMtyUnkField(m any, cx any) any {
	if alTruthy(xaGtypEffClaimNegP(m, nth(0, cx))) {
		return xaMtyErr(
			cx,
			alCat("record pattern cannot type a field of ", alCat(xaMtyFmt(m, cx), ", which holds a value owing an effect obligation (give it a precise record or map type)")),
		)
	} else {
		return nil
	}
}

// Field type a type parameter contributes: none once a predicate refined it to a kind never a map; under
// `--strict-types` the opaque element `get` reads (`<a#v>`, nullable under `opt`); else `any` (`xa-mty-unk-field`).
func xaMtyTpField(m any, mode any, cx any) any {
	rk := xaGtypTpRefKind(m)
	if (stringp(rk) && (!(alEqual(rk, "map")))) {
		return alSym("none")
	} else if alTruthy(xaGtypSubstStrictP(nth(0, cx))) {
		e := xaGtypTpElem(m, "#v")
		if alEqual(mode, "opt") {
			return xaGtypMkOpt(e)
		} else {
			return e
		}
	} else {
		return xaMtyUnkField(m, cx)
	}
}

// A newtype member a record pattern may match (its erased base is a map, a record or unknown) is refused: the pattern
// would read its representation without its accessor, stripping its identity; one never a map contributes nothing.
func xaMtyNtField(m any, cx any) any {
	if alTruthy(xaMtyMayMapP(m, cx)) {
		return xaMtyErr(
			cx,
			alCat("record pattern cannot read a field of ", alCat(xaMtyFmt(m, cx), " (a newtype is erased to its base representation; unwrap it with its accessor first)")),
		)
	} else {
		return alSym("none")
	}
}

// Field types of the residual members (distinct indices) of a record position.
func xaMtyFieldCands(atoms any, ms any, k any, mode any, cx any, seen any, acc any) any {
	if (atoms == nil) {
		return reverse(acc)
	} else {
		i := alHead(alHead(atoms))
		if alTruthy(xaAirDualStrMemP(i, seen)) {
			return xaMtyFieldCands(alTail(atoms), ms, k, mode, cx, seen, acc)
		} else {
			ft := xaMtyMemberField(nth(i, ms), k, mode, cx)
			return xaMtyFieldCands(
				alTail(atoms),
				ms,
				k,
				mode,
				cx,
				alCons(i, seen),
				func() any { if alEq(ft, alSym("none")) { return acc }; return alCons(ft, acc) }(),
			)
		}
	}
}

// Residual atoms of `atoms` that may match the enclosing record pattern summary `rsum`.
func xaMtyFilterRec(atoms any, ms any, rsum any, cx any, acc any) any {
	if (atoms == nil) {
		return reverse(acc)
	} else {
		a := alHead(atoms)
		return xaMtyFilterRec(
			alTail(atoms),
			ms,
			rsum,
			cx,
			func() any { if alTruthy(xaMtySumMayP(rsum, nth(alHead(a), ms), alTail(a), cx)) { return alCons(a, acc) }; return acc }(),
		)
	}
}

// Rule 4 field type over every matching record, map and `any` member the position may hold; returns `(type . dyn)`.
func xaMtyFieldType(st any, k any, mode any, pri any, rsum any, cx any) any {
	rs := xaMtyResidual(st, pri, cx)
	atoms := func() any { if (rsum == nil) { return alHead(rs) }; return xaMtyFilterRec(alHead(rs), alTail(rs), rsum, cx, nil) }()
	return xaMtyJoinAll(
		xaMtyFieldCands(atoms, alTail(rs), alStr(k), stringDowncase(alStr(mode)), cx, nil, nil),
		nil,
		nth(3, cx),
	)
}

// Non-`nil` part of a type (for `__xa_nn`).
func xaMtyNonnil(t0 any, subst any) any {
	d := xaGtypDeref(t0, subst)
	if (pairp(d) && alEqual(alHead(d), "?")) {
		return nth(1, d)
	} else {
		return d
	}
}

// Synchronously types expression `e` in `env`; returns `(type . dyn)`.
func xaMtySync(e any, env any, state any, dyn any) any {
	return xaGtypEval(e, env, nil, state, dyn)
}

// Joins the types of several static descriptors (one per `or` alternative); returns `(type . dyn)`.
func xaMtyMsrc(sdxs any, env any, state any, dyn any, acc any) any {
	if (sdxs == nil) {
		return xaMtyJoinAll(reverse(acc), nil, dyn)
	} else {
		r := xaMtySync(alHead(sdxs), env, state, dyn)
		return xaMtyMsrc(alTail(sdxs), env, state, alTail(r), alCons(alHead(r), acc))
	}
}

// Types a defaulted field's default against the field type (rule 5 default diagnostic, unguarded record-cast ban,
// and message 18: an `any` default never binds as a refined newtype); returns `(type . dyn)`.
func xaMtyEvalDflt(spec any, e any, env any, state any, dyn any) any {
	mr := xaMtySync(nth(1, spec), env, state, dyn)
	fr := xaMtyFieldType(
		alHead(mr),
		nth(2, spec),
		alSym("dflt"),
		nth(3, spec),
		xaNthSafe(4, spec),
		xaMtyCx(state, alTail(mr)),
	)
	exp := alHead(fr)
	dr := xaMtySync(e, env, state, alTail(fr))
	_bc := func() any { if ((exp == nil) || alEqual(alHead(dr), "__err__")) { return true }; return xaGtrecChkBinderCast(alHead(dr), exp, alHead(alTail(dr)), "record pattern default") }()
	_nt := func() any { if (exp == nil) { return true }; return xaNtGchkRefined(alHead(dr), exp, state, alTail(dr)) }()
	if (exp == nil) {
		return dr
	} else if alTruthy(alHead(xaGtypUnifyOne(alHead(dr), exp, alTail(dr)))) {
		return alCons(exp, alTail(dr))
	} else {
		return xaMtyErr(
			xaMtyCx(state, alTail(dr)),
			alCat("record pattern default for ", alCat(alStr(nth(2, spec)), alCat(" expected ", alCat(xaMtyFmt(exp, xaMtyCx(state, alTail(dr))), alCat(", got ", xaMtyFmt(alHead(dr), xaMtyCx(state, alTail(dr)))))))),
		)
	}
}

// Extracts the `nv` binder slot types from one `or`-pattern disjunct result (`'mv` or `'vec`), or `'skip` on bottom.
func xaMtyMorSlots(atyp any, mode any, nv any, subst any) any {
	d := xaGtypDerefRaw(atyp, subst)
	if alEqual(d, "__err__") {
		return alSym("skip")
	} else if alEq(mode, alSym("mv")) {
		if (pairp(d) &&
			alEqual(alHead(d), "values") &&
			pairp(nth(1, d)) &&
			alEqual(xaListLen(alTail(nth(1, d))), nv)) {
			return alTail(nth(1, d))
		} else {
			return xaMtyNils(nv, nil)
		}
	} else if (pairp(d) &&
		alEqual(alHead(d), "h") &&
		alEqual(nth(1, d), "vec") &&
		pairp(nth(2, d)) &&
		alEqual(xaListLen(alTail(nth(2, d))), nv)) {
		return alTail(nth(2, d))
	} else if (pairp(d) &&
		alEqual(alHead(d), "g") &&
		alEqual(nth(1, d), "vec") &&
		pairp(alTail(alTail(alTail(d)))) &&
		pairp(nth(3, d)) &&
		alEqual(xaListLen(alTail(nth(3, d))), nv)) {
		return alTail(nth(3, d))
	} else {
		return xaMtyNils(nv, nil)
	}
}

// Prepends each reachable (non-`"__err__"`) binder slot type onto its per-binder candidate list.
func xaMtyMorAddCols(slots any, cols any, acc any) any {
	if alEq(slots, alSym("skip")) {
		return cols
	} else if (cols == nil) {
		return reverse(acc)
	} else {
		s := alHead(slots)
		c := alHead(cols)
		return xaMtyMorAddCols(
			alTail(slots),
			alTail(cols),
			alCons(func() any { if alEqual(s, "__err__") { return c }; return alCons(s, c) }(), acc),
		)
	}
}

// True when `cur` is the unmatched failure fallback emitted by `xa-mac-or-bind-once`.
func xaMtyMorFailP(cur any, mode any) any {
	if alEq(mode, alSym("vec")) {
		return (cur == nil)
	} else {
		return (pairp(cur) &&
			symbolp(alHead(cur)) &&
			alEqual(alStr(alHead(cur)), "values") &&
			pairp(alTail(cur)) &&
			(nth(1, cur) == nil))
	}
}

// Walks the `if`-cascade of an `or`-pattern binder producer, collecting per-binder types from each reachable disjunct.
func xaMtyMorLoop(cur any, mode any, nv any, env any, state any, dyn any, cols any) any {
	if (pairp(cur) &&
		symbolp(alHead(cur)) &&
		alEqual(alStr(alHead(cur)), "if") &&
		pairp(alTail(cur)) &&
		pairp(alTail(alTail(cur))) &&
		pairp(alTail(alTail(alTail(cur))))) {
		tst := nth(1, cur)
		arm := nth(2, cur)
		rest := nth(3, cur)
		dyn1 := alTail(xaMtySync(tst, env, state, dyn))
		yes := xaGtypF64TestEnv(tst, true, env, state, alHead(dyn1))
		no := xaGtypF64TestEnv(tst, nil, env, state, alHead(dyn1))
		tenv := func() any { if alTruthy(yes) { return xaGtypIfThenEnv(tst, alTail(yes), state, dyn1) }; return nil }()
		eenv := func() any { if alTruthy(no) { return xaGtypIfElseEnv(tst, alTail(no), state, dyn1) }; return nil }()
		ar := func() any { if alTruthy(yes) { return xaMtySync(arm, tenv, state, dyn1) }; return nil }()
		dyn2 := func() any { if alTruthy(yes) { return alTail(ar) }; return dyn1 }()
		cols1 := func() any { if alTruthy(yes) { return xaMtyMorAddCols(xaMtyMorSlots(alHead(ar), mode, nv, alHead(dyn2)), cols, nil) }; return cols }()
		if alTruthy(no) {
			return xaMtyMorLoop(rest, mode, nv, eenv, state, dyn2, cols1)
		} else {
			return alCons(cols1, dyn2)
		}
	} else if alTruthy(xaMtyMorFailP(cur, mode)) {
		return alCons(cols, dyn)
	} else {
		ar := xaMtySync(cur, env, state, dyn)
		cols1 := xaMtyMorAddCols(xaMtyMorSlots(alHead(ar), mode, nv, alHead(alTail(ar))), cols, nil)
		return alCons(cols1, alTail(ar))
	}
}

// Joins per-binder candidate lists with exact closed-union fallback (`xa-mty-join-all`) so incompatible alternatives never wash to `any`.
func xaMtyMorJoinCols(cols any, dyn any, acc any) any {
	if (cols == nil) {
		return alCons(reverse(acc), dyn)
	} else {
		col := alHead(cols)
		if (col == nil) {
			return xaMtyMorJoinCols(alTail(cols), dyn, alCons("__err__", acc))
		} else {
			jr := xaMtyJoinAll(reverse(col), nil, dyn)
			return xaMtyMorJoinCols(alTail(cols), alTail(jr), alCons(alHead(jr), acc))
		}
	}
}

// Types an `(__xa_mor mode nv)` `or`-pattern binder cascade without `nil`-fallback poisoning or `any` erasure.
func xaMtyEvalMor(spec any, e any, env any, state any, dyn any) any {
	mode := nth(1, spec)
	nv := nth(2, spec)
	cr := xaMtyMorLoop(e, mode, nv, env, state, dyn, xaMtyNils(nv, nil))
	jr := xaMtyMorJoinCols(alHead(cr), alTail(cr), nil)
	res := func() any { if alEq(mode, alSym("mv")) { return []any{"values", alCons("bool", alHead(jr))} }; return []any{"?", []any{"g", "tuple", alCons("bool", alHead(jr))}} }()
	return alCons(res, alTail(jr))
}

// Evaluates a Wave-T18 marker for the generic checker (dispatched from `xa-gtyp-eval-uniq` before any ADT field
// marker): binder types come from the spec, never from the wrapped probe read.
func xaMtyEval(spec any, args any, env any, kstk any, state any, dyn any) any {
	hd := alStr(alHead(spec))
	e := nth(1, args)
	if alEqual(hd, "__xa_many") {
		return xaGtypCont(nil, env, kstk, state, dyn)
	} else if alEqual(hd, "__xa_nn") {
		r := xaMtySync(e, env, state, dyn)
		return xaGtypCont(xaMtyNonnil(alHead(r), alHead(alTail(r))), env, kstk, state, alTail(r))
	} else if alEqual(hd, "__xa_mty") {
		r := xaMtySync(e, env, state, dyn)
		cx := xaMtyCx(state, alTail(r))
		_adm := func() any {
			if (pairp(alTail(alTail(alTail(spec)))) == nil) {
				return xaMtyChkAdmAt(alHead(r), spec, cx)
			} else if pairp(alTail(alTail(alTail(alTail(spec))))) {
				return xaMtyChkVarAt(alHead(r), spec, cx)
			} else {
				return true
			}
		}()
		bt := xaMtyBinderType(alHead(r), nth(1, spec), nth(2, spec), cx)
		return xaGtypCont(alHead(bt), env, kstk, state, alTail(bt))
	} else if alEqual(hd, "__xa_msrc") {
		r := xaMtyMsrc(alTail(spec), env, state, dyn, nil)
		return xaGtypCont(alHead(r), env, kstk, state, alTail(r))
	} else if alEqual(hd, "__xa_mor") {
		r := xaMtyEvalMor(spec, e, env, state, dyn)
		return xaGtypCont(alHead(r), env, kstk, state, alTail(r))
	} else if alEqual(hd, "__xa_mfld") {
		r := xaMtySync(nth(1, spec), env, state, dyn)
		ft := xaMtyFieldType(
			alHead(r),
			nth(2, spec),
			nth(3, spec),
			nth(4, spec),
			xaNthSafe(5, spec),
			xaMtyCx(state, alTail(r)),
		)
		return xaGtypCont(alHead(ft), env, kstk, state, alTail(ft))
	} else if alEqual(hd, "__xa_mdflt") {
		r := xaMtyEvalDflt(spec, e, env, state, dyn)
		return xaGtypCont(alHead(r), env, kstk, state, alTail(r))
	} else if alEqual(hd, "__xa_mchk") {
		r := xaMtySync(nth(1, spec), env, state, dyn)
		return xaGtypCont("bool", env, kstk, state, alTail(r))
	} else {
		r := xaMtySync(nth(1, spec), env, state, dyn)
		_a := xaMtyAnalyze(alHead(r), nth(2, spec), nth(3, spec), xaMtyCx(state, alTail(r)))
		return xaGtypEval(e, env, kstk, state, alTail(r))
	}
}

