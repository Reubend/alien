// [Alien pure view (go) | 143 fns, 0 structs | 0 effectful]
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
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

// Report a representational gap instead of printing a call or pattern that cannot work.
func xarT18Unsupported(construct string, lang string) any {
	panic(alCat("render: ", construct, " is not supported in ", lang))
}

// Recognize the new binding special forms in syntax and thread-step validation.
func xarT18BindingP(h any) bool {
	return (alEq(h, alSym("if-some")) ||
		alEq(h, alSym("when-some")) ||
		alEq(h, alSym("if-match")) ||
		alEq(h, alSym("when-match")))
}

// Distinguish new pattern heads from ordinary calls and literals.
// local
func xarT18HeadP(p any) bool {
	return (pairp(p) && (alEq(alHead(p), alSym("record")) || alEq(alHead(p), alSym(":"))))
}

// Detect a new pattern even under an existing pattern constructor, excluding quoted data.
// local
func xarT18PatternP(p any) bool {
	return (pairp(p) &&
		(!(alEq(alHead(p), alSym("quote")))) &&
		(alTruthy(xarT18HeadP(p)) || alTruthy(xarT18PatternListP(alTail(p)))))
}

// Scan the children of a legacy compound pattern, never scanning quoted literals.
// local
func xarT18PatternListP(ps any) bool {
	return (pairp(ps) &&
		(alTruthy(xarT18PatternP(alHead(ps))) || alTruthy(xarT18PatternListP(alTail(ps)))))
}

// Select the new lowering only for matches that use the new syntax.
// local
func xarT18ClausesP(cs any) bool {
	return (pairp(cs) &&
		((pairp(alHead(cs)) && alTruthy(xarT18PatternP(caar(cs)))) ||
			alTruthy(xarT18ClausesP(alTail(cs)))))
}

// Check pattern heads, not arbitrary expression subtrees inside a clause.
// local
func xarT18TopP(cs any) bool {
	return (pairp(cs) &&
		((pairp(alHead(cs)) && alTruthy(xarT18HeadP(caar(cs)))) || alTruthy(xarT18TopP(alTail(cs)))))
}

// Index variant owners as well as nominal members so typed matches can mix declarations.
// local
func xarT18Variants(vs any, owner any, index map[any]any, acc any) map[any]any {
	if (!pairp(vs)) {
		return alNarrow[map[any]any](alPut(index, alCat("data:", alStr(owner)), reverse(acc)))
	} else {
		name := func() any { if pairp(alHead(vs)) { return caar(vs) }; return alHead(vs) }()
		return xarT18Variants(
			alTail(vs),
			owner,
			alPut(index, alCat("variant:", alStr(name)), owner),
			alCons(name, acc),
		)
	}
}

// Drop prior declaration keys for a type name when an inner module or generic header shadows it.
// local
func xarT18ClearTypeKeys(acc map[any]any, name AlSym) map[any]any {
	ns := alStr(name)
	return alNarrow[map[any]any](alDel(alDel(alDel(alDel(acc, name), alCat("newtype:", ns)), alCat("struct:", ns)), alCat("data:", ns)))
}

// Keep raw aliases, newtypes, and nominal declarations available before target erasure; parameterized `data`
// and `struct` headers index under their constructor name, while parameterized `type` and `newtype` clear keys.
// local
func xarT18Aliases(forms any, acc map[any]any) map[any]any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		h := func() any { if pairp(f) { return alHead(f) }; return nil }()
		raw := func() any { if (pairp(f) && pairp(alTail(f))) { return alHead(alTail(f)) }; return nil }()
		name := func() any {
			if (pairp(raw) &&
				(!(alEq(h, alSym("type")))) &&
				(!(alEq(h, alSym("newtype")))) &&
				symbolp(alHead(raw))) {
				return alHead(raw)
			} else {
				return raw
			}
		}()
		return xarT18Aliases(
			alTail(forms),
			func() any {
				if (alEq(h, alSym("type")) && symbolp(name) && pairp(alTail(alTail(f)))) {
					return alPut(xarT18ClearTypeKeys(acc, name), name, nth(2, f))
				} else if (alEq(h, alSym("type")) && pairp(raw) && symbolp(alHead(raw))) {
					return xarT18ClearTypeKeys(acc, alHead(raw))
				} else if (alEq(h, alSym("newtype")) && symbolp(name) && pairp(alTail(alTail(f)))) {
					return alPut(xarT18ClearTypeKeys(acc, name), alCat("newtype:", alStr(name)), nth(2, f))
				} else if (alEq(h, alSym("newtype")) && pairp(raw) && symbolp(alHead(raw))) {
					return xarT18ClearTypeKeys(acc, alHead(raw))
				} else if ((alEq(h, alSym("data")) || alEq(h, alSym("deftype"))) && symbolp(name)) {
					return xarT18Variants(alTail(alTail(f)), name, xarT18ClearTypeKeys(acc, name), nil)
				} else if ((alEq(h, alSym("struct")) || alEq(h, alSym("defstruct"))) && symbolp(name)) {
					return alPut(xarT18ClearTypeKeys(acc, name), alCat("struct:", alStr(name)), true)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Detect typed fallthrough even when there is no new explicit pattern head.
// local
func xarT18MixedP(cs any, index map[any]any, owner any, hasNil any) bool {
	if (!pairp(cs)) {
		return (alTruthy(owner) && alTruthy(hasNil))
	} else {
		pat := func() any { if pairp(alHead(cs)) { return caar(cs) }; return alSym("_") }()
		name := func() any { if pairp(pat) { return alHead(pat) }; return pat }()
		hit := func() any { if symbolp(name) { return alGet(index, alCat("variant:", alStr(name))) }; return nil }()
		return ((alTruthy(owner) && alTruthy(hit) && (!(alEq(owner, hit)))) ||
			alTruthy(xarT18MixedP(
				alTail(cs),
				index,
				alOr(owner, func() any { return hit }),
				alOr(hasNil, func() any { return (pat == nil) }),
			)))
	}
}

// Decide the fallthrough independently of whether nested syntax needs a new emitter.
// local
func xarT18TypedP(cs any, index map[any]any) bool {
	return (alTruthy(xarT18TopP(cs)) || alTruthy(xarT18MixedP(cs, index, nil, nil)))
}

// Trigger lowering for new nested patterns and mixed ADT dispatch.
// local
func xarT18MatchP(e any, index map[any]any) bool {
	return (alEq(alHead(e), alSym("match")) &&
		(alTruthy(xarT18ClausesP(alTail(alTail(e)))) ||
			alTruthy(xarT18MixedP(alTail(alTail(e)), index, nil, nil))))
}

// Reserve source spellings when allocating generated bindings.
// local
func xarT18Fresh(used map[any]any) AlSym {
	return alSym(xarT15SkFreshNum("__xar_t18_tmp", alLen(used), used))
}

// Assemble an Alien conditional, eliding only compile-time-constant tests.
// local
func xarT18If(test any, yes any, no any) any {
	if alEq(test, true) {
		return yes
	} else if (test == nil) {
		return no
	} else {
		return []any{alSym("if"), test, yes, no}
	}
}

// Preserve lexical scope with the existing let emitters, without empty host blocks.
// local
func xarT18Let(bs any, body any) any {
	if (bs == nil) {
		return body
	} else {
		return []any{alSym("let"), bs, body}
	}
}

// Preserve multi-expression bodies and their final value.
// local
func xarT18Body(xs any) any {
	if (xs == nil) {
		return nil
	} else if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return alCons(alSym("progn"), xs)
	}
}

// Seal internal forms with a raw map, which the source reader never inserts as an AST argument.
// local
func xarT18Seal(head any, operands any) any {
	return alCons(head, xarAppendFast(operands, []any{map[any]any{}}))
}

// Keep marker operands in the same positions as the target dispatcher expects.
// local
func xarT18Op(head any, operands ...any) any {
	return xarT18Seal(head, operands)
}

// A source spelling alone is never sufficient to identify an internal renderer operation.
// local
func xarT18SealedP(args any) bool {
	return (pairp(args) &&
		alTruthy(func() any { if (alTail(args) == nil) { return mapp(alHead(args)) }; return xarT18SealedP(alTail(args)) }()))
}

// Keep kind checks separate from ordinary user calls and host truthiness.
// local
func xarT18Kind(ty any, v any) any {
	return xarT18Op(alSym("__xar_t18_kind"), ty, v)
}

// Build an ordered nominal union from the target-visible declared variant headers.
// local
func xarT18NominalAny(names any, v any, acc any) any {
	if (names == nil) {
		if (acc == nil) {
			return nil
		} else if (alTail(acc) == nil) {
			return alHead(acc)
		} else {
			return alCons(alSym("or"), reverse(acc))
		}
	} else {
		return xarT18NominalAny(
			alTail(names),
			v,
			alCons(xarT18Op(alSym("__xar_t18_nominal"), alHead(names), v), acc),
		)
	}
}

// Drop a constant true from a structural conjunction without reordering its real tests.
// local
func xarT18RealTests(tests any, acc any) any {
	if (tests == nil) {
		return reverse(acc)
	} else if alEq(alHead(tests), true) {
		return xarT18RealTests(alTail(tests), acc)
	} else {
		return xarT18RealTests(alTail(tests), alCons(alHead(tests), acc))
	}
}

// Combine short-circuit structural tests without emitting unary or redundant logical operators.
// local
func xarT18All(tests any) any {
	xs := xarT18RealTests(tests, nil)
	if (xs == nil) {
		return true
	} else if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return alCons(alSym("and"), xs)
	}
}

// Match a sequence of alternative type predicates, preserving their short-circuit order.
// local
func xarT18TypeAny(ts any, v any, aliases any, seen any, lang string, acc any) any {
	if (ts == nil) {
		if (acc == nil) {
			return nil
		} else if (alTail(acc) == nil) {
			return alHead(acc)
		} else {
			return alCons(alSym("or"), reverse(acc))
		}
	} else {
		return xarT18TypeAny(
			alTail(ts),
			v,
			aliases,
			seen,
			lang,
			alCons(xarT18TypeTest(alHead(ts), v, aliases, seen, lang), acc),
		)
	}
}

// Emit a closed-record size check using presence rather than the truth value of fields.
// local
func xarT18SizeTest(v any, ps any) any {
	return xarT18Seal(alSym("__xar_t18_exact"), alCons(v, ps))
}

// Structural equality must not call a user definition named equal.
// local
func xarT18Equal(a any, b any) any {
	return xarT18Op(alSym("__xar_t18_equal"), a, b)
}

// Validate/translate a record type's fields, only testing present optional fields.
// local
func xarT18RecordType(fs any, v any, aliases any, seen any, lang string, checks any, counts any) any {
	if (!pairp(fs)) {
		return xarT18All(reverse(alCons(xarT18SizeTest(v, counts), checks)))
	} else if alEq(alHead(fs), alSym("&open")) {
		return xarT18All(reverse(checks))
	} else if (!(pairp(alHead(fs)) && pairp(alTail(alHead(fs))))) {
		return xarT18RecordType(alTail(fs), v, aliases, seen, lang, checks, counts)
	} else {
		f := alHead(fs)
		key := []any{alSym("quote"), alHead(f)}
		opt := (alEq(alHead(alTail(f)), alSym(":opt")) && pairp(alTail(alTail(f))))
		has := xarT18Op(alSym("__xar_t18_map_has"), v, key)
		ty := func() any { if alTruthy(opt) { return nth(2, f) }; return alHead(alTail(f)) }()
		test := xarT18TypeTest(ty, xarT18Op(alSym("__xar_t18_map_get"), v, key), aliases, seen, lang)
		return xarT18RecordType(
			alTail(fs),
			v,
			aliases,
			seen,
			lang,
			alCons(func() any { if alTruthy(opt) { return []any{alSym("or"), []any{alSym("not"), has}, test} }; return []any{alSym("and"), has, test} }(), checks),
			alCons(func() any { if alTruthy(opt) { return []any{alSym("if"), has, 1, 0} }; return 1 }(), counts),
		)
	}
}

// True when a normalized primitive type name is provably disjoint from `str`/`string`/`slice` and `bool`/`boolean`.
// local
func xarT18StrDisjointPrimP(nm string) bool {
	return (alEqual(nm, "nil") ||
		alEqual(nm, "i64") ||
		alEqual(nm, "fixnum") ||
		alEqual(nm, "int") ||
		alEqual(nm, "f64") ||
		alEqual(nm, "float") ||
		alEqual(nm, "f32") ||
		alEqual(nm, "num") ||
		alEqual(nm, "number") ||
		alEqual(nm, "sym") ||
		alEqual(nm, "symbol") ||
		alEqual(nm, "i64-vec") ||
		alEqual(nm, "f64-vec") ||
		alEqual(nm, "f32-vec") ||
		alEqual(nm, "i32-vec") ||
		alEqual(nm, "u8-vec") ||
		alEqual(nm, "map") ||
		alEqual(nm, "vec") ||
		alEqual(nm, "vector") ||
		alEqual(nm, "pvec") ||
		alEqual(nm, "list") ||
		alEqual(nm, "pair") ||
		alEqual(nm, "tuple") ||
		alEqual(nm, "fn") ||
		alEqual(nm, "pid") ||
		alEqual(nm, "future"))
}

// True when a compound type head always builds a non-string runtime representation.
// local
func xarT18StrDisjointHeadP(hn string) bool {
	return (alEqual(hn, "record") ||
		alEqual(hn, "map") ||
		alEqual(hn, "vec") ||
		alEqual(hn, "vector") ||
		alEqual(hn, "pvec") ||
		alEqual(hn, "list") ||
		alEqual(hn, "pair") ||
		alEqual(hn, "tuple") ||
		alEqual(hn, "fn") ||
		alEqual(hn, "pid") ||
		alEqual(hn, "future"))
}

// Verify every alternative in a union type is provably disjoint from `str`.
// local
func xarT18StrDisjointAllP(ts any, aliases map[any]any, fuel int64) bool {
	if (ts == nil) {
		return true
	} else if (!pairp(ts)) {
		return nil
	} else if alTruthy(xarT18StrDisjointP(alHead(ts), aliases, fuel)) {
		return xarT18StrDisjointAllP(alTail(ts), aliases, fuel)
	} else {
		return nil
	}
}

// Return `t` only when every runtime value in `raw-ty` provably cannot be a `str`/`string`/`slice`;
// fails closed (`nil`) on `str`, `any`, unknown type variables, fuel exhaustion, or unrecognized forms.
// local
func xarT18StrDisjointP(rawTy any, aliases map[any]any, fuel int64) bool {
	if (fuel <= 0) {
		return nil
	} else if (rawTy == nil) {
		return true
	} else if symbolp(rawTy) {
		ns := alStr(rawTy)
		if alHas(aliases, rawTy) {
			return xarT18StrDisjointP(alGet(aliases, rawTy), aliases, alWrap((fuel - 1)))
		} else if alHas(aliases, alCat("newtype:", ns)) {
			return xarT18StrDisjointP(alGet(aliases, alCat("newtype:", ns)), aliases, alWrap((fuel - 1)))
		} else if (alHas(aliases, alCat("struct:", ns)) || alHas(aliases, alCat("data:", ns))) {
			return true
		} else {
			return xarT18StrDisjointPrimP(xarT18StTyName(rawTy))
		}
	} else if pairp(rawTy) {
		hd := alHead(rawTy)
		if alEq(hd, alSym("quote")) {
			return (pairp(alTail(rawTy)) && (alTail(alTail(rawTy)) == nil) && (!stringp(alHead(alTail(rawTy)))))
		} else if alEq(hd, alSym("?")) {
			return (pairp(alTail(rawTy)) &&
				(alTail(alTail(rawTy)) == nil) &&
				alTruthy(xarT18StrDisjointP(alHead(alTail(rawTy)), aliases, alWrap((fuel - 1)))))
		} else if alEq(hd, alSym("or")) {
			return (pairp(alTail(rawTy)) &&
				alTruthy(xarT18StrDisjointAllP(alTail(rawTy), aliases, alWrap((fuel - 1)))))
		} else if (symbolp(hd) &&
			(alHas(aliases, alCat("struct:", alStr(hd))) || alHas(aliases, alCat("data:", alStr(hd))))) {
			return true
		} else if (symbolp(hd) && alTruthy(xarT18StrDisjointHeadP(xarT18StTyName(hd)))) {
			return true
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when expression `v` has a known static type in `aliases` that is provably disjoint from `str`.
// local
func xarT18ValueStrDisjointP(v any, aliases map[any]any) bool {
	rawTy := xarT18ValueType(v, aliases)
	return ((!(rawTy == nil)) && alTruthy(xarT18StrDisjointP(rawTy, aliases, 24)))
}

// True when Swift or Kotlin tests `sym`/`symbol` on a value whose static type excludes `str`.
// local
func xarT18SkSymDisjointP(ty any, v any, aliases map[any]any, lang string) bool {
	return ((alEqual(lang, "swift") || alEqual(lang, "kotlin")) &&
		alTruthy(xarStrEq2(xarT18StTyName(ty), "sym", "symbol")) &&
		alTruthy(xarT18ValueStrDisjointP(v, aliases)))
}

// Expand aliases and composite predicates before sending runtime kinds to target emitters.
// local
func xarT18TypeTest(ty any, v any, aliases map[any]any, seen map[any]any, lang string) any {
	if alEq(ty, alSym("any")) {
		return true
	} else if (symbolp(ty) && alHas(aliases, ty)) {
		if alHas(seen, ty) {
			return xarT18Unsupported("recursive record type pattern", lang)
		} else {
			return xarT18TypeTest(alGet(aliases, ty), v, aliases, alPut(seen, ty, true), lang)
		}
	} else if (symbolp(ty) && alHas(aliases, alCat("data:", alStr(ty)))) {
		return xarT18NominalAny(alGet(aliases, alCat("data:", alStr(ty))), v, nil)
	} else if (symbolp(ty) && alHas(aliases, alCat("struct:", alStr(ty)))) {
		return xarT18Op(alSym("__xar_t18_nominal"), ty, v)
	} else if (!pairp(ty)) {
		if alTruthy(xarT18SkSymDisjointP(ty, v, aliases, lang)) {
			return xarT18Op(alSym("__xar_t18_sym_kind"), v)
		} else {
			return xarT18Kind(ty, v)
		}
	} else if alEq(alHead(ty), alSym("quote")) {
		return xarT18Equal(v, ty)
	} else if (symbolp(alHead(ty)) && alHas(aliases, alCat("data:", alStr(alHead(ty))))) {
		return xarT18NominalAny(alGet(aliases, alCat("data:", alStr(alHead(ty)))), v, nil)
	} else if (symbolp(alHead(ty)) && alHas(aliases, alCat("struct:", alStr(alHead(ty))))) {
		return xarT18Op(alSym("__xar_t18_nominal"), alHead(ty), v)
	} else if alEq(alHead(ty), alSym("?")) {
		return []any{
			alSym("or"),
			xarT18Kind(nil, v),
			xarT18TypeTest(alHead(alTail(ty)), v, aliases, seen, lang),
		}
	} else if alEq(alHead(ty), alSym("or")) {
		return xarT18TypeAny(alTail(ty), v, aliases, seen, lang, nil)
	} else if alEq(alHead(ty), alSym("record")) {
		return xarT18RecordType(alTail(ty), v, aliases, seen, lang, []any{xarT18Kind(alSym("map"), v)}, nil)
	} else if alEq(alHead(ty), alSym("tuple")) {
		return xarT18Kind(alSym("vec"), v)
	} else if (alEq(alHead(ty), alSym("map")) ||
		alEq(alHead(ty), alSym("vec")) ||
		alEq(alHead(ty), alSym("list")) ||
		alEq(alHead(ty), alSym("fn")) ||
		alEq(alHead(ty), alSym("pid")) ||
		alEq(alHead(ty), alSym("future"))) {
		return xarT18Kind(alHead(ty), v)
	} else {
		return xarT18Unsupported(alCat("type pattern ", formatSexp(ty)), lang)
	}
}

// Narrow a plain binder to a host representation only after the successful predicate.
// local
func xarT18Narrow(ty any, v any) any {
	if (alEq(ty, alSym("i64")) ||
		alEq(ty, alSym("fixnum")) ||
		alEq(ty, alSym("int")) ||
		alEq(ty, alSym("f64")) ||
		alEq(ty, alSym("str"))) {
		return xarT18Op(alSym("__xar_t18_as"), ty, v)
	} else {
		return v
	}
}

// Narrow a typed-pattern binder, emitting the str-disjoint symbol narrow for Swift and Kotlin only on plain binders.
// local
func xarT18NarrowFor(pat any, ty any, v any, aliases map[any]any, lang string) any {
	base := xarT18BaseType(ty, aliases, 24)
	if (symbolp(pat) &&
		(!(pat == nil)) &&
		(!(alEq(pat, true))) &&
		(!(alEq(pat, alSym("_")))) &&
		alTruthy(xarT18SkSymDisjointP(base, v, aliases, lang))) {
		return xarT18Op(alSym("__xar_t18_sym_as"), v)
	} else {
		return xarT18Narrow(ty, v)
	}
}

// Match records and types recursively; each plan carries a pure test and ordered bindings.
// local
func xarT18Plan(p any, v any, aliases any, lang string) any {
	if alEq(p, alSym("_")) {
		return []any{true, nil}
	} else if (p == nil) {
		return []any{xarT18Kind(nil, v), nil}
	} else if alEq(p, true) {
		return []any{xarT18Equal(v, true), nil}
	} else if symbolp(p) {
		return []any{true, []any{[]any{p, v}}}
	} else if (!pairp(p)) {
		return []any{xarT18Equal(v, p), nil}
	} else if alEq(alHead(p), alSym("quote")) {
		return []any{xarT18Equal(v, p), nil}
	} else if alEq(alHead(p), alSym(":")) {
		if (!(xarProperListLen(p) == 3)) {
			panic(alCat("Match error: type pattern expects (: pattern type), got ", formatSexp(p)))
		} else {
			ty := nth(2, p)
			sub := xarT18Plan(
				alHead(alTail(p)),
				xarT18NarrowFor(alHead(alTail(p)), ty, v, aliases, lang),
				aliases,
				lang,
			)
			return []any{
				xarT18All([]any{xarT18TypeTest(ty, v, aliases, map[any]any{}, lang), alAt(sub, 0)}),
				alAt(sub, 1),
			}
		}
	} else if alEq(alHead(p), alSym("record")) {
		return xarT18RecordPlan(
			alTail(p),
			v,
			aliases,
			lang,
			map[any]any{},
			[]any{xarT18Kind(alSym("map"), v)},
			nil,
			nil,
		)
	} else if alEq(alHead(p), alSym("or")) {
		return xarT18OrPlan(alTail(p), v, aliases, lang, nil)
	} else {
		return xarT18Unsupported(alCat("nested pattern ", formatSexp(p)), lang)
	}
}

// A default belongs to the whole arm and has no defined order inside an alternative.
// local
func xarT18DefaultBindsP(bs any) bool {
	return (pairp(bs) && (alTruthy(nth(2, alHead(bs))) || alTruthy(xarT18DefaultBindsP(alTail(bs)))))
}

// Match refutable alternatives that bind nothing; binding alternatives need a selection slot.
// local
func xarT18OrPlan(ps any, v any, aliases any, lang string, ts any) any {
	if (ps == nil) {
		if (ts == nil) {
			panic("Match error: invalid or-pattern")
		} else {
			return []any{alCons(alSym("or"), reverse(ts)), nil}
		}
	} else if (!pairp(ps)) {
		panic("Match error: invalid or-pattern")
	} else {
		p := xarT18Plan(alHead(ps), v, aliases, lang)
		bs := alAt(p, 1)
		if alTruthy(xarT18DefaultBindsP(bs)) {
			panic("Match error: record pattern defaults are not allowed inside an or pattern")
		} else if (!(bs == nil)) {
			return xarT18Unsupported("binding or pattern within a typed arm", lang)
		} else {
			return xarT18OrPlan(alTail(ps), v, aliases, lang, alCons(alAt(p, 0), ts))
		}
	}
}

// Decode a field without treating keys, type expressions, or defaults as pattern binders.
// local
func xarT18Field(f any) any {
	n := xarProperListLen(f)
	k := func() any { if pairp(f) { return alHead(f) }; return nil }()
	ks := func() any { if symbolp(k) { return alStr(k) }; return "" }()
	opt := (pairp(f) && pairp(alTail(f)) && alEq(alHead(alTail(f)), alSym(":opt")))
	if ((!pairp(f)) ||
		(n < 1) ||
		(n > 4) ||
		(alTruthy(opt) && (n < 3)) ||
		((!alTruthy(opt)) && (n > 2))) {
		panic(alCat("Match error: malformed record field pattern ", formatSexp(f), ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"))
	} else if (!((alLen(ks) > 1) && alTruthy(stringEqAt(ks, 0, ":")))) {
		panic(alCat("Match error: record pattern key must be a keyword symbol, got ", formatSexp(k)))
	} else {
		dflt := (n == 4)
		pat := func() any {
			if (n == 1) {
				return alSym(alSub(ks, 1, alLen(ks)))
			} else if alTruthy(opt) {
				return nth(2, f)
			} else {
				return alHead(alTail(f))
			}
		}()
		if (alTruthy(dflt) && (!((pat == nil) || symbolp(pat)))) {
			panic(alCat("Match error: record pattern default for ", ks, " needs a binder or _ (a refutable pattern cannot follow a default)"))
		} else if ((alTruthy(dflt) || (n == 1)) &&
			(alEq(pat, true) || (pat == nil) || (symbolp(pat) && alEqual(alStr(pat), "nil")))) {
			panic(alCat("Match error: record pattern pun ", formatSexp(f), " cannot bind ", func() any { if (pat == nil) { return "nil" }; return alStr(pat) }(), "; write (", ks, " name)"))
		} else {
			return []any{k, pat, opt, dflt, func() any { if alTruthy(dflt) { return nth(3, f) }; return nil }()}
		}
	}
}

// Retain local parameter annotations for native fields that would otherwise erase to host `any`.
// local
func xarT18Parameters(ps any, index map[any]any) map[any]any {
	if (!pairp(ps)) {
		return index
	} else {
		p := alHead(ps)
		return xarT18Parameters(
			alTail(ps),
			func() any {
				if (pairp(p) && symbolp(alHead(p))) {
					return alPut(index, alCat("value:", alStr(alHead(p))), alHead(alTail(p)))
				} else if symbolp(p) {
					return alPut(index, alCat("value:", alStr(p)), nil)
				} else {
					return index
				}
			}(),
		)
	}
}

// Chase raw aliases independently of the types rendered into host signatures.
// local
func xarT18BaseType(ty any, index map[any]any, fuel int64) any {
	if ((fuel > 0) && symbolp(ty) && alHas(index, ty)) {
		return xarT18BaseType(alGet(index, ty), index, alWrap((fuel - 1)))
	} else {
		return ty
	}
}

// Find a declared field type; `any` means that the declaration cannot narrow this key.
// local
func xarT18FieldType(raw any, key any, index map[any]any) any {
	ty := xarT18BaseType(raw, index, 24)
	if (pairp(ty) && alEq(alHead(ty), alSym("record"))) {
		return xarT18FieldTypeLoop(alTail(ty), key)
	} else if (pairp(ty) && alEq(alHead(ty), alSym("map"))) {
		return nth(2, ty)
	} else if (pairp(ty) && alEq(alHead(ty), alSym("?"))) {
		return xarT18FieldType(alHead(alTail(ty)), key, index)
	} else if (pairp(ty) && alEq(alHead(ty), alSym("or"))) {
		return xarT18FieldTypeUnion(alTail(ty), key, index, nil)
	} else {
		return alSym("any")
	}
}

// Search record fields, distinguishing impossible keys in closed records from unknown open rows.
// local
func xarT18FieldTypeLoop(fs any, key any) any {
	if (!pairp(fs)) {
		return nil
	} else if alEq(alHead(fs), alSym("&open")) {
		return alSym("any")
	} else if (!(pairp(alHead(fs)) && pairp(alTail(alHead(fs))))) {
		return alSym("any")
	} else if alEq(caar(fs), key) {
		if (alEq(alHead(alTail(alHead(fs))), alSym(":opt")) && pairp(alTail(alTail(alHead(fs))))) {
			return nth(2, alHead(fs))
		} else {
			return alHead(alTail(alHead(fs)))
		}
	} else {
		return xarT18FieldTypeLoop(alTail(fs), key)
	}
}

// Keep a native field type only when all possible union projections agree on it.
// local
func xarT18FieldTypeUnion(ts any, key any, index map[any]any, hit any) any {
	if (!pairp(ts)) {
		return hit
	} else {
		ty := xarT18FieldType(alHead(ts), key, index)
		if (ty == nil) {
			return xarT18FieldTypeUnion(alTail(ts), key, index, hit)
		} else if ((hit == nil) || alEqual(ty, hit)) {
			return xarT18FieldTypeUnion(alTail(ts), key, index, ty)
		} else {
			return alSym("any")
		}
	}
}

// Recover the raw type of the scrutinee, a narrowed/nonnil wrapper, or a nested record projection.
// local
func xarT18ValueType(v any, index map[any]any) any {
	if symbolp(v) {
		return alGet(index, alCat("value:", alStr(v)))
	} else if (pairp(v) && alEq(alHead(v), alSym("__xar_t18_map_get"))) {
		return xarT18FieldType(xarT18ValueType(alHead(alTail(v)), index), alHead(alTail(nth(2, v))), index)
	} else if (pairp(v) && alEq(alHead(v), alSym("__xar_t18_nonnil"))) {
		inner := xarT18ValueType(alHead(alTail(v)), index)
		if (inner == nil) {
			return nil
		} else {
			return xarT18NonnilType(inner, index)
		}
	} else if (pairp(v) && alEq(alHead(v), alSym("__xar_t18_as"))) {
		return alHead(alTail(v))
	} else if (pairp(v) && alEq(alHead(v), alSym("__xar_t18_sym_as"))) {
		return alSym("sym")
	} else {
		return nil
	}
}

// Use projected scalar types only in hosts that require an explicit narrowing conversion.
// local
func xarT18NativeField(lang string, key any, v any, rhs any, index map[any]any) any {
	if (alEqual(lang, "go") ||
		alEqual(lang, "cpp") ||
		alEqual(lang, "swift") ||
		alEqual(lang, "kotlin")) {
		return xarT18Narrow(
			xarT18BaseType(xarT18FieldType(xarT18ValueType(v, index), key, index), index, 24),
			rhs,
		)
	} else {
		return rhs
	}
}

// Append a field's test and delayed binding, checking closed-map size after all field tests.
// local
func xarT18RecordPlan(fs any, v any, aliases any, lang string, seen any, tests any, counts any, bs any) any {
	if (fs == nil) {
		return []any{xarT18All(reverse(alCons(xarT18SizeTest(v, counts), tests))), reverse(bs)}
	} else if (!pairp(fs)) {
		panic("Match error: malformed record pattern")
	} else if alEq(alHead(fs), alSym("&open")) {
		if (alTail(fs) == nil) {
			return []any{xarT18All(reverse(tests)), reverse(bs)}
		} else {
			panic("Match error: &open must end a record pattern")
		}
	} else {
		f := xarT18Field(alHead(fs))
		k := alAt(f, 0)
		pat := alAt(f, 1)
		opt := alAt(f, 2)
		dflt := alAt(f, 3)
		key := []any{alSym("quote"), k}
		hasKey := xarT18Op(alSym("__xar_t18_map_has"), v, key)
		read := xarT18Op(
			func() any { if (alEqual(lang, "rust") && (alTruthy(dflt) || (!alTruthy(opt)))) { return alSym("__xar_t18_map_get_req") }; return alSym("__xar_t18_map_get") }(),
			v,
			key,
		)
		canNarrow := alOr(
			dflt,
			func() any {
				return ((!alTruthy(opt)) &&
					symbolp(pat) &&
					(!(pat == nil)) &&
					(!(alEq(pat, true))) &&
					(!(alEq(pat, alSym("_")))))
			},
		)
		sub := func() any {
			if alTruthy(dflt) {
				return []any{
					true,
					[]any{
						[]any{
							pat,
							xarT18NativeField(lang, k, v, []any{alSym("if"), hasKey, read, alAt(f, 4)}, aliases),
							true,
						},
					},
				}
			} else if alTruthy(canNarrow) {
				return xarT18Plan(pat, xarT18NativeField(lang, k, v, read, aliases), aliases, lang)
			} else {
				return xarT18Plan(pat, read, aliases, lang)
			}
		}()
		if alHas(seen, k) {
			panic(alCat("Match error: duplicate record pattern key ", formatSexp(k)))
		} else {
			return xarT18RecordPlan(
				alTail(fs),
				v,
				aliases,
				lang,
				alPut(seen, k, true),
				alCons(func() any { if alTruthy(opt) { return alAt(sub, 0) }; return xarT18All([]any{hasKey, alAt(sub, 0)}) }(), tests),
				alCons(func() any { if alTruthy(opt) { return []any{alSym("if"), hasKey, 1, 0} }; return 1 }(), counts),
				xarRevAppend(alAt(sub, 1), bs),
			)
		}
	}
}

// Allocate temporaries for defaults before introducing user binders in guard/body scope.
// local
func xarT18Binds(bs any, used map[any]any, gate any, observe any, outer any, local any) any {
	if (bs == nil) {
		return []any{reverse(outer), reverse(local), used}
	} else {
		b := alHead(bs)
		name := alHead(b)
		rhs := alHead(alTail(b))
		if alTruthy(nth(2, b)) {
			live := alAnd((!(alEq(name, alSym("_")))), func() any { return xarT18UsesP(name, observe) })
			tmp := func() any { if alTruthy(live) { return xarT18Fresh(used) }; return alSym("_") }()
			return xarT18Binds(
				alTail(bs),
				func() any { if alTruthy(live) { return alPut(used, alStr(tmp), true) }; return used }(),
				gate,
				observe,
				alCons([]any{tmp, xarT18If(gate, rhs, nil)}, outer),
				func() any { if alTruthy(live) { return alCons([]any{name, tmp}, local) }; return local }(),
			)
		} else {
			return xarT18Binds(alTail(bs), used, gate, observe, outer, alCons(b, local))
		}
	}
}

// Find a generated source binder use when deciding whether its target needs a declaration.
// local
func xarT18UsesP(x any, e any) bool {
	if alEq(x, e) {
		return true
	} else if (!pairp(e)) {
		return nil
	} else if alEq(alHead(e), alSym("quote")) {
		return nil
	} else {
		return (alTruthy(xarT18UsesP(x, alHead(e))) || alTruthy(xarT18UsesP(x, alTail(e))))
	}
}

// Preserve order and omit dead pattern locals (defaults still evaluate in their own phase).
// local
func xarT18LiveBinds(bs any, e any) any {
	if (bs == nil) {
		return nil
	} else if alTruthy(xarT18UsesP(caar(bs), e)) {
		return alCons(alHead(bs), xarT18LiveBinds(alTail(bs), e))
	} else {
		return xarT18LiveBinds(alTail(bs), e)
	}
}

// Emit one typed arm, with guards running after defaults and fallback outside every user binder.
// local
func xarT18Arm(p any, tst any, body any, guard any, next any, used map[any]any) any {
	if (guard == nil) {
		bs := xarT18Binds(p, used, true, body, nil, nil)
		return xarT18If(tst, xarT18Let(alAt(bs, 0), xarT18Let(xarT18LiveBinds(alAt(bs, 1), body), body)), next)
	} else {
		ok := xarT18Fresh(used)
		bs := xarT18Binds(p, alPut(used, alStr(ok), true), ok, []any{alHead(guard), body}, nil, nil)
		return xarT18Let(
			[]any{[]any{ok, tst}},
			xarT18Let(
				alAt(bs, 0),
				xarT18If(
					[]any{alSym("and"), ok, xarT18Let(xarT18LiveBinds(alAt(bs, 1), alHead(guard)), alHead(guard))},
					xarT18Let(xarT18LiveBinds(alAt(bs, 1), body), body),
					next,
				),
			),
		)
	}
}

// Track the structural prefix, its private temporaries, and the delayed user bindings.
// local
func xarT18ProbeState(gate any, steps any, bs any, used map[any]any) []any {
	return []any{gate, steps, bs, used}
}

// Schedule a structural test behind the previous successful prefix, keeping later probes lazy.
// local
func xarT18ProbeTest(test any, state []any) []any {
	gate := alAt(state, 0)
	return xarT18ProbeState(
		func() any {
			if alEq(test, true) {
				return gate
			} else if alEq(gate, true) {
				return test
			} else {
				return []any{alSym("and"), gate, test}
			}
		}(),
		alAt(state, 1),
		alAt(state, 2),
		alAt(state, 3),
	)
}

// Materialize one temporary in the phase that owns it without introducing a pattern binder.
// local
func xarT18ProbeSlot(rhs any, state []any) (any, any) {
	used := alAt(state, 3)
	tmp := xarT18Fresh(used)
	return tmp, xarT18ProbeState(
		alAt(state, 0),
		alCons([]any{tmp, rhs}, alAt(state, 1)),
		alAt(state, 2),
		alPut(used, alStr(tmp), true),
	)
}

// Cache a gate before its expression is shared by several subsequent structural operations.
// local
func xarT18ProbeGate(state []any) []any {
	gate := alAt(state, 0)
	if (!pairp(gate)) {
		return state
	} else {
		g, s := xarT18ProbeSlot(gate, state)
		return xarT18ProbeState(g, alAt(s, 1), alAt(s, 2), alAt(s, 3))
	}
}

// Save the existing non-record plan's bindings after checking its predicate.
// local
func xarT18ProbePlan(plan []any, state []any) []any {
	s := xarT18ProbeTest(alAt(plan, 0), state)
	return xarT18ProbeState(alAt(s, 0), alAt(s, 1), xarRevAppend(alAt(plan, 1), alAt(s, 2)), alAt(s, 3))
}

// Descend through a type predicate before projecting any structural children of its pattern.
// local
func xarT18ProbePattern(p any, v any, aliases any, lang string, state []any) []any {
	if (pairp(p) && alEq(alHead(p), alSym("record"))) {
		return xarT18ProbeFields(
			alTail(p),
			v,
			aliases,
			lang,
			xarT18ProbeTest(xarT18Kind(alSym("map"), v), state),
			map[any]any{},
			nil,
		)
	} else if (pairp(p) && alEq(alHead(p), alSym(":")) && (xarProperListLen(p) == 3)) {
		ty := nth(2, p)
		return xarT18ProbePattern(
			alHead(alTail(p)),
			xarT18Narrow(ty, v),
			aliases,
			lang,
			xarT18ProbeTest(xarT18TypeTest(ty, v, aliases, map[any]any{}, lang), state),
		)
	} else if (pairp(p) && alTruthy(xarT18KnownNominalP(alHead(p), aliases))) {
		return xarT18ProbeNominal(
			alTail(p),
			alHead(p),
			v,
			0,
			aliases,
			lang,
			xarT18ProbeTest(xarT18Op(alSym("__xar_t18_nominal"), alHead(p), v), state),
		)
	} else if (symbolp(p) && alTruthy(xarT18Owner(p, aliases))) {
		return xarT18ProbeTest(xarT18Op(alSym("__xar_t18_nominal"), p, v), state)
	} else {
		return xarT18ProbePlan(xarT18Plan(p, v, aliases, lang), state)
	}
}

// Only declared structs and variants have a stable target projection.
// local
func xarT18KnownNominalP(h any, index map[any]any) bool {
	return (symbolp(h) && (alHas(index, alCat("struct:", alStr(h))) || alTruthy(xarT18Owner(h, index))))
}

// Descend through nominal fields in source order without executing an outer binder early.
// local
func xarT18ProbeNominal(ps any, name any, v any, i int64, aliases any, lang string, state []any) []any {
	if (!pairp(ps)) {
		return state
	} else {
		return xarT18ProbeNominal(
			alTail(ps),
			name,
			v,
			alWrap((i + 1)),
			aliases,
			lang,
			xarT18ProbePattern(
				alHead(ps),
				xarT18Op(alSym("__xar_t18_field"), name, v, i),
				aliases,
				lang,
				state,
			),
		)
	}
}

// Read each field once. Presence is looked up separately only for a nil read.
// local
func xarT18ProbeField(f any, v any, aliases any, lang string, state []any) (any, any) {
	s := xarT18ProbeGate(state)
	gate := alAt(s, 0)
	key := []any{alSym("quote"), alAt(f, 0)}
	pat := alAt(f, 1)
	read, rs := xarT18ProbeSlot(xarT18If(gate, xarT18Op(alSym("__xar_t18_map_get"), v, key), nil), s)
	present, ps := xarT18ProbeSlot(
	xarT18If(
		gate,
		[]any{alSym("if"), xarT18Kind(nil, read), xarT18Op(alSym("__xar_t18_map_has"), v, key), true},
		nil,
	),
	rs,
)
	return present, func() any {
		if alTruthy(alAt(f, 3)) {
			return xarT18ProbeState(
				gate,
				alAt(ps, 1),
				alCons([]any{pat, []any{alSym("if"), present, read, alAt(f, 4)}, true}, alAt(ps, 2)),
				alAt(ps, 3),
			)
		} else {
			return xarT18ProbePattern(
				pat,
				read,
				aliases,
				lang,
				func() any { if alTruthy(alAt(f, 2)) { return ps }; return xarT18ProbeTest(present, ps) }(),
			)
		}
	}()
}

// Preserve written, depth-first structural order, with exactness checked last for closed records.
// local
func xarT18ProbeFields(fs any, v any, aliases any, lang string, state []any, seen map[any]any, counts any) []any {
	if (fs == nil) {
		return xarT18ProbeTest(xarT18SizeTest(v, counts), state)
	} else if (!pairp(fs)) {
		panic("Match error: malformed record pattern")
	} else if alEq(alHead(fs), alSym("&open")) {
		if (alTail(fs) == nil) {
			return state
		} else {
			panic("Match error: &open must end a record pattern")
		}
	} else {
		f := xarT18Field(alHead(fs))
		k := alAt(f, 0)
		if alHas(seen, k) {
			panic(alCat("Match error: duplicate record pattern key ", formatSexp(k)))
		} else {
			present, next := xarT18ProbeField(f, v, aliases, lang, state)
			return xarT18ProbeFields(
				alTail(fs),
				v,
				aliases,
				lang,
				next,
				alPut(seen, k, true),
				alCons(func() any { if alTruthy(alAt(f, 2)) { return []any{alSym("if"), present, 1, 0} }; return 1 }(), counts),
			)
		}
	}
}

// Scope each structural slot over the next one in its source evaluation order.
// local
func xarT18ProbeWrap(steps any, body any) any {
	if (steps == nil) {
		return body
	} else {
		return xarT18ProbeWrap(alTail(steps), xarT18Let([]any{alHead(steps)}, body))
	}
}

// The universal dynamic views can represent cached values and their nil sentinel directly.
// local
func xarT18CachedP(lang string) bool {
	return (alEqual(lang, "py") || alEqual(lang, "js") || alEqual(lang, "ts") || alEqual(lang, "erl"))
}

// Share the arm implementation across cached and native structural projections.
// local
func xarT18ArmPlan(pat any, v any, body any, guard any, next any, aliases any, used map[any]any, lang string) any {
	if alTruthy(xarT18CachedP(lang)) {
		state := xarT18ProbePattern(pat, v, aliases, lang, xarT18ProbeState(true, nil, nil, used))
		result := xarT18Arm(reverse(alAt(state, 2)), alAt(state, 0), body, guard, next, alAt(state, 3))
		return xarT18ProbeWrap(alAt(state, 1), result)
	} else {
		plan := xarT18Plan(pat, v, aliases, lang)
		return xarT18Arm(alAt(plan, 1), alAt(plan, 0), body, guard, next, used)
	}
}

// Look up the variant owner for either a nullary or an applied pattern.
// local
func xarT18Owner(pat any, index map[any]any) any {
	name := func() any { if pairp(pat) { return alHead(pat) }; return pat }()
	if symbolp(name) {
		return alGet(index, alCat("variant:", alStr(name)))
	} else {
		return nil
	}
}

// Lower the ordered arms into one decision chain on the already bound scrutinee.
// local
func xarT18Arms(cs any, v any, end any, aliases any, used map[any]any, lang string) any {
	if (cs == nil) {
		return end
	} else {
		pat, hasGuard, guard, body := xarSplitMatchClause(alHead(cs))
		next := xarT18Arms(alTail(cs), v, end, aliases, used, lang)
		if ((!alTruthy(xarT18PatternP(pat))) &&
			(alTruthy(xarT18Owner(pat, aliases)) || (pairp(pat) && (!(alEq(alHead(pat), alSym("quote"))))))) {
			if (alTruthy(xarT18Owner(pat, aliases)) && alEqual(lang, "rust")) {
				return xarT18Unsupported("mixed nominal match", lang)
			} else {
				return []any{alSym("match"), v, alHead(cs), []any{alSym("_"), next}}
			}
		} else {
			return xarT18ArmPlan(
				func() any { if alEq(pat, alSym("else")) { return alSym("_") }; return pat }(),
				v,
				xarT18Body(body),
				func() any { if alTruthy(hasGuard) { return []any{guard} }; return nil }(),
				next,
				aliases,
				used,
				lang,
			)
		}
	}
}

// Bind the scrutinee once and distinguish typed fallthrough from an ordinary anonymous match.
// local
func xarT18Match(e any, aliases any, used map[any]any, lang string) any {
	v := xarT18Fresh(used)
	cs := alTail(alTail(e))
	end := func() any { if alTruthy(xarT18TypedP(cs, aliases)) { return func() any { if (alEqual(lang, "py") || alEqual(lang, "erl")) { return xarT18Op(alSym("__xar_t18_failure")) }; return []any{alSym("error"), "Match failure"} }() }; return nil }()
	scrut := alHead(alTail(e))
	index := alPut(aliases, alCat("value:", alStr(v)), xarT18ValueType(scrut, aliases))
	return xarT18Let(
		[]any{[]any{v, scrut}},
		xarT18Arms(cs, v, end, index, alPut(used, alStr(v), true), lang),
	)
}

// Recover the symbol of an optional binder without imposing its static annotation at runtime.
// local
func xarT18SomeName(b any) any {
	x := alHead(b)
	if pairp(x) {
		return alHead(x)
	} else {
		return x
	}
}

// Check binding-list shape before constructing conditional let scopes.
// local
func xarT18SomeBindingsP(bs any) bool {
	if (bs == nil) {
		return true
	} else {
		return (pairp(bs) &&
			pairp(alHead(bs)) &&
			(xarProperListLen(alHead(bs)) == 2) &&
			alTruthy(func() any {
				x := xarT18SomeName(alHead(bs))
				return (symbolp(x) && (!(x == nil)) && (!(alEq(x, true))))
			}()) &&
			((!pairp(caar(bs))) || (xarProperListLen(caar(bs)) == 2)) &&
			alTruthy(xarT18SomeBindingsP(alTail(bs))))
	}
}

// Keep the latest optional binding when a later entry shadows the same source name.
// local
func xarT18SomeShadow(name any, bs any) any {
	if (bs == nil) {
		return nil
	} else if alEq(caar(bs), name) {
		return xarT18SomeShadow(name, alTail(bs))
	} else {
		return alCons(alHead(bs), xarT18SomeShadow(name, alTail(bs)))
	}
}

// Optional binders expose the base type after the nil check, whether or not the binder spells it.
// local
func xarT18NonnilType(ty any, index map[any]any) any {
	base := xarT18BaseType(ty, index, 24)
	if (pairp(base) && alEq(alHead(base), alSym("?"))) {
		return alHead(alTail(base))
	} else {
		return base
	}
}

// Infer only the simple numeric initializer shapes that direct native arithmetic can represent.
// local
func xarT18InitType(e any, index map[any]any) any {
	if alTruthy(fixnump(e)) {
		return alSym("i64")
	} else if f64p(e) {
		return alSym("f64")
	} else if stringp(e) {
		return alSym("str")
	} else if (pairp(e) &&
		(alEq(alHead(e), alSym("+")) || alEq(alHead(e), alSym("-")) || alEq(alHead(e), alSym("*")))) {
		return xarT18ArithType(alTail(e), index, nil)
	} else {
		return xarT18ValueType(e, index)
	}
}

// Native arithmetic needs one concrete representation; do not guess across erased operands.
// local
func xarT18ArithType(es any, index map[any]any, seen any) any {
	if (es == nil) {
		return alOr(seen, func() any { return alSym("i64") })
	} else {
		ty := xarT18NonnilType(xarT18InitType(alHead(es), index), index)
		if ((alEq(ty, alSym("i64")) || alEq(ty, alSym("f64"))) && ((seen == nil) || alEq(ty, seen))) {
			return xarT18ArithType(alTail(es), index, ty)
		} else {
			return nil
		}
	}
}

// Each initializer sees exactly the previously successful names; the one else has outer scope.
// local
func xarT18SomeLoop(bs any, yes any, no any, last any, names any, used map[any]any, index map[any]any, lang string) any {
	if (bs == nil) {
		return xarT18If(xarT18Kind(nil, last), no, xarT18Let(xarT18LiveBinds(names, yes), yes))
	} else {
		b := alHead(bs)
		g := xarT18Fresh(used)
		init := alHead(alTail(b))
		raw := xarT18InitType(init, index)
		rhs0 := xarT18Let(xarT18LiveBinds(names, init), init)
		rawBase := xarT18BaseType(raw, index, 24)
		rustOpt := alAnd(last, func() any { return (alEqual(lang, "rust") && (!(rawBase == nil))) })
		rhs := func() any { if (alTruthy(rustOpt) && (!alTruthy(xarTyOptP(xarCanonOrNilTy(rawBase))))) { return xarT18Op(alSym("__xar_t18_rs_some"), rhs0) }; return rhs0 }()
		val := func() any { if (last == nil) { return rhs }; return xarT18If(xarT18Kind(nil, last), nil, rhs) }()
		name := xarT18SomeName(b)
		ty := func() any { if pairp(alHead(b)) { return alHead(alTail(alHead(b))) }; return xarT18NonnilType(raw, index) }()
		nn := xarT18Op(alSym("__xar_t18_nonnil"), g)
		bound := func() any { if (pairp(alHead(b)) || (alTruthy(last) && alEqual(lang, "go"))) { return xarT18Narrow(ty, nn) }; return nn }()
		if ((alEqual(lang, "go") || alEqual(lang, "swift") || alEqual(lang, "kotlin")) &&
			pairp(init) &&
			(alEq(alHead(init), alSym("+")) ||
				alEq(alHead(init), alSym("-")) ||
				alEq(alHead(init), alSym("*"))) &&
			(raw == nil)) {
			return xarT18Unsupported("optional binding with erased numeric operands", lang)
		} else {
			lhs := func() any {
				if alTruthy(rustOpt) {
					return []any{
						g,
						func() any { if alTruthy(xarTyOptP(xarCanonOrNilTy(rawBase))) { return rawBase }; return []any{alSym("?"), rawBase} }(),
					}
				} else if ((val == nil) && alEqual(lang, "go")) {
					return []any{g, alSym("any")}
				} else {
					return g
				}
			}()
			return xarT18Let(
				[]any{[]any{lhs, val}},
				xarT18SomeLoop(
					alTail(bs),
					yes,
					no,
					g,
					alCons([]any{name, bound}, xarT18SomeShadow(name, names)),
					alPut(used, alStr(g), true),
					alPut(index, alCat("value:", alStr(name)), ty),
					lang,
				),
			)
		}
	}
}

// Translate optional binding and match binding before ordinary renderer analysis.
// local
func xarT18Binding(e any, aliases any, used map[any]any, lang string) any {
	h := alHead(e)
	n := xarProperListLen(e)
	ifP := (alEq(h, alSym("if-match")) || alEq(h, alSym("if-some")))
	if (alEq(h, alSym("if-match")) || alEq(h, alSym("when-match"))) {
		if ((n < 4) || (alTruthy(ifP) && (n > 5))) {
			panic(func() any { if alTruthy(ifP) { return "if-match: expected (if-match pattern expr then [else])" }; return "when-match: expected (when-match pattern expr body ...)" }())
		} else {
			yes := func() any { if alTruthy(ifP) { return nth(3, e) }; return xarT18Body(alTail(alTail(alTail(e)))) }()
			no := func() any { if (alTruthy(ifP) && (n == 5)) { return nth(4, e) }; return nil }()
			m := []any{alSym("match"), nth(2, e), []any{alHead(alTail(e)), yes}, []any{alSym("_"), no}}
			if alTruthy(xarT18ClausesP(alTail(alTail(m)))) {
				return xarT18Match(m, aliases, used, lang)
			} else {
				return m
			}
		}
	} else {
		arg := alHead(alTail(e))
		bs := func() any { if (pairp(arg) && pairp(alHead(arg))) { return arg }; return []any{arg} }()
		if ((n < 3) || (!alTruthy(xarT18SomeBindingsP(bs)))) {
			panic(alCat(alStr(h), ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
		} else if (alTruthy(ifP) && (n > 4)) {
			panic("if-some: expected at most 1 else expression")
		} else {
			return xarT18SomeLoop(
				bs,
				func() any { if alTruthy(ifP) { return nth(2, e) }; return xarT18Body(alTail(alTail(e))) }(),
				func() any { if (alTruthy(ifP) && (n == 4)) { return nth(3, e) }; return nil }(),
				nil,
				nil,
				used,
				aliases,
				lang,
			)
		}
	}
}

// Detect a rewrite opportunity without allocating new list spines for existing programs.
// local
func xarT18PresentP(e any, index map[any]any) bool {
	return (pairp(e) &&
		(!(alEq(alHead(e), alSym("quote")) || alEq(alHead(e), alSym("quasiquote")))) &&
		(alTruthy(xarT18BindingP(alHead(e))) ||
			alTruthy(xarT18MatchP(e, index)) ||
			(alEq(alHead(e), alSym("recv-match")) && alTruthy(xarT18ClausesP(alTail(e)))) ||
			alTruthy(xarT18PresentP(alHead(e), index)) ||
			alTruthy(xarT18PresentP(alTail(e), index))))
}

// Recognize source shadowing before a native record field is assigned a host type.
// local
func xarT18LetTypes(bs any, outer map[any]any, index map[any]any, sequential any) map[any]any {
	if (!pairp(bs)) {
		return index
	} else {
		b := alHead(bs)
		lhs := func() any { if pairp(b) { return alHead(b) }; return b }()
		name := func() any { if pairp(lhs) { return alHead(lhs) }; return lhs }()
		rhs := func() any { if pairp(b) { return alHead(alTail(b)) }; return nil }()
		ty := func() any { if pairp(lhs) { return alHead(alTail(lhs)) }; return xarT18ValueType(rhs, outer) }()
		next := func() any { if symbolp(name) { return alPut(index, alCat("value:", alStr(name)), ty) }; return index }()
		return xarT18LetTypes(
			alTail(bs),
			func() any { if alTruthy(sequential) { return next }; return outer }(),
			next,
			sequential,
		)
	}
}

// Walk an argument or form sequence without interpreting its spine as a call.
// local
func xarT18WalkList(xs any, index map[any]any, used map[any]any, lang string) any {
	if (!pairp(xs)) {
		return xs
	} else {
		hd := xarT18Walk(alHead(xs), index, used, lang)
		tl := xarT18WalkList(alTail(xs), index, used, lang)
		if (alEq(hd, alHead(xs)) && alEq(tl, alTail(xs))) {
			return xs
		} else {
			return alCons(hd, tl)
		}
	}
}

// Only the expression side of a let binder may contain a Wave-T18 call; thread sequential types for let*.
// local
func xarT18WalkBindings(bs any, index map[any]any, used map[any]any, lang string, sequential any) any {
	if (!pairp(bs)) {
		return bs
	} else {
		b := alHead(bs)
		wb := func() any { if pairp(b) { return alCons(alHead(b), xarT18WalkList(alTail(b), index, used, lang)) }; return b }()
		next := func() any { if alTruthy(sequential) { return xarT18LetTypes([]any{b}, index, index, true) }; return index }()
		return alCons(wb, xarT18WalkBindings(alTail(bs), next, used, lang, sequential))
	}
}

// Clear outer type declarations shadowed by a generic function, trait, or parameterized impl's type parameters.
// local
func xarT18ClearTparams(tps any, index map[any]any) map[any]any {
	if ((!pairp(tps)) || alEq(alHead(tps), alSym(":where"))) {
		return index
	} else {
		tp := alHead(tps)
		tn := func() any { if pairp(tp) { return alHead(tp) }; return tp }()
		return xarT18ClearTparams(
			alTail(tps),
			func() any { if (symbolp(tn) && (!(tn == nil)) && (!(alTruthy(stringEqAt(alStr(tn), 0, "!"))))) { return xarT18ClearTypeKeys(index, tn) }; return index }(),
		)
	}
}

// Clear outer value-type bindings shadowed by a list of match sub-patterns, including dotted tails.
// local
func xarT18ClearPatList(ps any, index map[any]any) map[any]any {
	if (ps == nil) {
		return index
	} else if pairp(ps) {
		return xarT18ClearPatList(alTail(ps), xarT18ClearPatBinders(alHead(ps), index))
	} else {
		return xarT18ClearPatBinders(ps, index)
	}
}

// Clear outer value-type bindings shadowed by `(record ...)` pattern fields (puns, required, and optional).
// local
func xarT18ClearRecBinders(fs any, index map[any]any) map[any]any {
	if (!pairp(fs)) {
		return index
	} else {
		f := alHead(fs)
		return xarT18ClearRecBinders(
			alTail(fs),
			func() any {
				if alEq(f, alSym("&open")) {
					return index
				} else if (symbolp(f) && (alLen(alStr(f)) > 1) && alTruthy(stringEqAt(alStr(f), 0, ":"))) {
					return xarT18ClearPatBinders(alSym(alSub(alStr(f), 1, alLen(alStr(f)))), index)
				} else if pairp(f) {
					n := xarProperListLen(f)
					k := alHead(f)
					ks := func() any { if symbolp(k) { return alStr(k) }; return "" }()
					opt := (pairp(alTail(f)) && alEq(alHead(alTail(f)), alSym(":opt")))
					if ((n == 1) && (alLen(ks) > 1) && alTruthy(stringEqAt(ks, 0, ":"))) {
						return xarT18ClearPatBinders(alSym(alSub(ks, 1, alLen(ks))), index)
					} else if (alTruthy(opt) && pairp(alTail(alTail(f)))) {
						return xarT18ClearPatBinders(nth(2, f), index)
					} else if ((!alTruthy(opt)) && pairp(alTail(f))) {
						return xarT18ClearPatBinders(alHead(alTail(f)), index)
					} else {
						return index
					}
				} else {
					return index
				}
			}(),
		)
	}
}

// Clear outer value-type bindings shadowed by any variable binder introduced in match pattern `pat`.
// local
func xarT18ClearPatBinders(pat any, index map[any]any) map[any]any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
		return index
	} else if symbolp(pat) {
		s := alStr(pat)
		if (alEqual(s, "_") ||
			alEqual(s, "else") ||
			alEqual(s, "nil") ||
			alEqual(s, "t") ||
			alEqual(s, "&rest") ||
			alEqual(s, "&open") ||
			alTruthy(stringEqAt(s, 0, ":"))) {
			return index
		} else {
			return alNarrow[map[any]any](alPut(index, alCat("value:", s), nil))
		}
	} else if (!pairp(pat)) {
		return index
	} else if symbolp(alHead(pat)) {
		h := alHead(pat)
		if (alEq(h, alSym("quote")) || alEq(h, alSym("quasiquote"))) {
			return index
		} else if alEq(h, alSym(":")) {
			if pairp(alTail(pat)) {
				return xarT18ClearPatBinders(alHead(alTail(pat)), index)
			} else {
				return index
			}
		} else if alEq(h, alSym("record")) {
			return xarT18ClearRecBinders(alTail(pat), index)
		} else {
			return xarT18ClearPatList(alTail(pat), index)
		}
	} else {
		return xarT18ClearPatList(pat, index)
	}
}

// Walk match/case/recv-match clauses; clear pattern binders before guard/body except for datum `case`.
// local
func xarT18WalkClauses(cs any, index map[any]any, used map[any]any, lang string, bindP bool) any {
	if (!pairp(cs)) {
		return cs
	} else {
		c := alHead(cs)
		return alCons(func() any {
			if pairp(c) {
				inner := func() any { if alTruthy(bindP) { return xarT18ClearPatBinders(alHead(c), index) }; return index }()
				return alCons(alHead(c), xarT18WalkList(alTail(c), inner, used, lang))
			} else {
				return c
			}
		}(), xarT18WalkClauses(alTail(cs), index, used, lang, bindP))
	}
}

// Reattach two fixed syntax fields in front of an already-walked tail.
// local
func xarT18List2(a any, b any, tail any) any {
	return alCons(a, alCons(b, tail))
}

// Reattach a function's head, name and parameter list without interpreting declarations as calls.
// local
func xarT18List3(a any, b any, c any, tail any) any {
	return alCons(a, alCons(b, alCons(c, tail)))
}

// Validate original thread steps before lowering a reserved binding head to an ordinary let.
// local
func xarT18CheckThread(steps any) any {
	if (!pairp(steps)) {
		return true
	} else {
		s := alHead(steps)
		head := func() any { if pairp(s) { return alHead(s) }; return s }()
		if alTruthy(xarT18BindingP(head)) {
			panic(alCat("Invalid ->> step: ", formatSexp(s)))
		} else {
			return xarT18CheckThread(alTail(steps))
		}
	}
}

// Rewrite actual expression positions and preserve untouched quoting, signatures and patterns.
// local
func xarT18Walk(e any, index map[any]any, used map[any]any, lang string) any {
	if (!(alTruthy(xarT18PresentP(e, index)))) {
		return e
	} else {
		h := alHead(e)
		if alTruthy(xarT18BindingP(h)) {
			return xarT18Walk(xarT18Binding(e, index, used, lang), index, used, lang)
		} else if alTruthy(xarT18MatchP(e, index)) {
			return xarT18Walk(xarT18Match(e, index, used, lang), index, used, lang)
		} else if (alEq(h, alSym("recv-match")) && alTruthy(xarT18ClausesP(alTail(e)))) {
			return xarT18Unsupported("Wave-T18 recv-match pattern", lang)
		} else if alEq(h, alSym("->>")) {
			xarT18CheckThread(alTail(alTail(e)))
			return xarT18WalkList(e, index, used, lang)
		} else if alEq(h, alSym("recv-match")) {
			return alCons(h, xarT18WalkClauses(alTail(e), index, used, lang, true))
		} else if alEq(h, alSym("match")) {
			return xarT18List2(
				h,
				xarT18Walk(alHead(alTail(e)), index, used, lang),
				xarT18WalkClauses(alTail(alTail(e)), index, used, lang, true),
			)
		} else if alEq(h, alSym("case")) {
			return xarT18List2(
				h,
				xarT18Walk(alHead(alTail(e)), index, used, lang),
				xarT18WalkClauses(alTail(alTail(e)), index, used, lang, nil),
			)
		} else if alEq(h, alSym("module")) {
			inside := xarT18Aliases(alTail(alTail(e)), index)
			return xarT18List2(h, alHead(alTail(e)), xarT18WalkList(alTail(alTail(e)), inside, used, lang))
		} else if alEq(h, alSym("impl")) {
			if alTruthy(xarT15ParamImplP(e)) {
				scoped := xarT18ClearTparams(xarImplCons(e), index)
				return xarT18List3(
					h,
					alHead(alTail(e)),
					nth(2, e),
					xarT18WalkList(alTail(alTail(alTail(e))), scoped, used, lang),
				)
			} else {
				return xarT18List2(h, alHead(alTail(e)), xarT18WalkList(alTail(alTail(e)), index, used, lang))
			}
		} else if alEq(h, alSym("trait")) {
			hdr := alHead(alTail(e))
			scoped := func() any { if pairp(hdr) { return xarT18ClearTparams(alTail(hdr), index) }; return index }()
			return xarT18List2(h, hdr, xarT18WalkList(alTail(alTail(e)), scoped, used, lang))
		} else if (alEq(h, alSym("type")) ||
			alEq(h, alSym("struct")) ||
			alEq(h, alSym("defstruct")) ||
			alEq(h, alSym("data")) ||
			alEq(h, alSym("newtype")) ||
			alEq(h, alSym("import")) ||
			alEq(h, alSym("export"))) {
			return e
		} else if (alEq(h, alSym("def")) ||
			alEq(h, alSym("def-")) ||
			alEq(h, alSym("defun")) ||
			alEq(h, alSym("defun-local")) ||
			alEq(h, alSym("defmacro"))) {
			hdr := alHead(alTail(e))
			params := nth(2, e)
			scoped := func() any { if pairp(hdr) { return xarT18ClearTparams(alTail(hdr), index) }; return index }()
			return xarT18List3(
				h,
				hdr,
				params,
				xarT18WalkList(alTail(alTail(alTail(e))), xarT18Parameters(params, scoped), used, lang),
			)
		} else if alEq(h, alSym("lambda")) {
			return xarT18List2(
				h,
				alHead(alTail(e)),
				xarT18WalkList(alTail(alTail(e)), xarT18Parameters(alHead(alTail(e)), index), used, lang),
			)
		} else if (alEq(h, alSym("let")) || alEq(h, alSym("let*")) || alEq(h, alSym("par-let"))) {
			bs := alHead(alTail(e))
			star := alEq(h, alSym("let*"))
			inner := xarT18LetTypes(bs, index, index, star)
			return xarT18List2(
				h,
				xarT18WalkBindings(bs, index, used, lang, star),
				xarT18WalkList(alTail(alTail(e)), inner, used, lang),
			)
		} else if (alEq(h, alSym("mv-let")) || alEq(h, alSym("bind"))) {
			return xarT18List3(
				h,
				alHead(alTail(e)),
				xarT18Walk(nth(2, e), index, used, lang),
				xarT18WalkList(
					alTail(alTail(alTail(e))),
					xarT18Parameters(alHead(alTail(e)), index),
					used,
					lang,
				),
			)
		} else {
			return xarT18WalkList(e, index, used, lang)
		}
	}
}

// Lower Wave-T18 forms before the established match and target-specific analyses.
func xarT18Forms(forms any, lang string) any {
	if alEqual(lang, "compact") {
		return forms
	} else {
		index := xarT18Aliases(forms, map[any]any{})
		if (!(alTruthy(xarT18PresentP(forms, index)))) {
			return forms
		} else {
			return xarT18WalkList(forms, index, xarThreadUsedLoop([]any{forms}, map[any]any{}), lang)
		}
	}
}

// Identify internal-only target operations emitted by match lowering.
func xarT18MarkerP(e any) bool {
	return (pairp(e) &&
		alTruthy(func() any {
			h := alHead(e)
			return alAnd(
				(alEq(h, alSym("__xar_t18_kind")) ||
					alEq(h, alSym("__xar_t18_as")) ||
					alEq(h, alSym("__xar_t18_sym_kind")) ||
					alEq(h, alSym("__xar_t18_sym_as")) ||
					alEq(h, alSym("__xar_t18_map_has")) ||
					alEq(h, alSym("__xar_t18_map_get")) ||
					alEq(h, alSym("__xar_t18_map_get_req")) ||
					alEq(h, alSym("__xar_t18_map_size")) ||
					alEq(h, alSym("__xar_t18_failure")) ||
					alEq(h, alSym("__xar_t18_nominal")) ||
					alEq(h, alSym("__xar_t18_field")) ||
					alEq(h, alSym("__xar_t18_equal")) ||
					alEq(h, alSym("__xar_t18_exact")) ||
					alEq(h, alSym("__xar_t18_nonnil")) ||
					alEq(h, alSym("__xar_t18_rs_some"))),
				func() any {
					return xarT18SealedP(alTail(e))
				},
			)
		}()))
}

// Let host condition emitters consume raw predicates without Alien truth conversion.
func xarT18PredicateP(e any) bool {
	return (alTruthy(xarT18MarkerP(e)) &&
		(alEq(alHead(e), alSym("__xar_t18_kind")) ||
			alEq(alHead(e), alSym("__xar_t18_sym_kind")) ||
			alEq(alHead(e), alSym("__xar_t18_map_has")) ||
			alEq(alHead(e), alSym("__xar_t18_nominal")) ||
			alEq(alHead(e), alSym("__xar_t18_equal")) ||
			alEq(alHead(e), alSym("__xar_t18_exact"))))
}

// Dispatch subexpressions through the target's existing lexical and type environment.
func xarT18RenderOperand(expr any, env any, stbl any, lang string) string {
	if alEqual(lang, "go") {
		return xarGoRenderExpr(expr, env, stbl)
	} else if alEqual(lang, "cpp") {
		return xarCppRenderExpr(expr, env, stbl)
	} else if alEqual(lang, "swift") {
		return xarSwRenderExpr(expr, env, stbl)
	} else if alEqual(lang, "kotlin") {
		return xarKtRenderExpr(expr, env, stbl)
	} else if alEqual(lang, "erl") {
		s, _ := xarErlExpr(expr, env, stbl, nil, 0)
		return s
	} else {
		return xarRenderExpr(expr, env, stbl, lang)
	}
}

// Emit Python kind tests, never confusing the host bool subclass with Alien integers.
// local
func xarT18PyKind(ty any, v string) string {
	if (ty == nil) {
		return alCat("(", v, " is None)")
	} else if (alEq(ty, alSym("i64")) || alEq(ty, alSym("fixnum"))) {
		return alCat("(type(", v, ") is int and -(1 << 60) <= ", v, " < (1 << 60))")
	} else if alEq(ty, alSym("int")) {
		return alCat("(type(", v, ") is int)")
	} else if alEq(ty, alSym("f64")) {
		return alCat("(type(", v, ") is float)")
	} else if alEq(ty, alSym("num")) {
		return alCat("(type(", v, ") in (int, float))")
	} else if alEq(ty, alSym("str")) {
		return alCat("(isinstance(", v, ", str))")
	} else if alEq(ty, alSym("bool")) {
		return alCat("(", v, " is True or ", v, " is None)")
	} else if alEq(ty, alSym("sym")) {
		return alCat("(", v, " is True or type(", v, ") is type(sym(\"t\")))")
	} else if alEq(ty, alSym("map")) {
		return alCat("(isinstance(", v, ", dict))")
	} else if alEq(ty, alSym("fn")) {
		return alCat("callable(", v, ")")
	} else {
		return xarT18Unsupported(alCat("type pattern ", formatSexp(ty)), "py")
	}
}

// Emit JS and TS kind tests using their exact BigInt representation.
// local
func xarT18JsKind(ty any, v string, lang string) string {
	if (ty == nil) {
		return alCat("(", v, " === null)")
	} else if (alEq(ty, alSym("i64")) || alEq(ty, alSym("fixnum"))) {
		return alCat("(typeof ", v, " === \"bigint\" && ", v, " >= -(1n << 60n) && ", v, " < (1n << 60n))")
	} else if alEq(ty, alSym("int")) {
		return alCat("(typeof ", v, " === \"bigint\")")
	} else if alEq(ty, alSym("f64")) {
		return alCat("(typeof ", v, " === \"number\")")
	} else if alEq(ty, alSym("num")) {
		return alCat("(typeof ", v, " === \"bigint\" || typeof ", v, " === \"number\")")
	} else if alEq(ty, alSym("str")) {
		return alCat("(typeof ", v, " === \"string\")")
	} else if alEq(ty, alSym("sym")) {
		return alCat("(", v, " === true || typeof ", v, " === \"symbol\")")
	} else if alEq(ty, alSym("bool")) {
		return alCat("(", v, " === true || ", v, " === null)")
	} else if alEq(ty, alSym("map")) {
		return alCat("(", v, " instanceof Map)")
	} else if alEq(ty, alSym("fn")) {
		return alCat("(typeof ", v, " === \"function\")")
	} else {
		return xarT18Unsupported(alCat("type pattern ", formatSexp(ty)), lang)
	}
}

// Keep ordinary Alien symbols named true/false disjoint from BEAM's boolean atoms.
func xarT18ErlSymbolSpelling(raw string) string {
	prefix := "$alien:sym:"
	if (alEqual(raw, "true") || alEqual(raw, "false") || alTruthy(stringEqAt(raw, 0, prefix))) {
		return alCat(prefix, raw)
	} else {
		return raw
	}
}

// Emit BEAM predicates, keeping nil separate from strict symbols and integers.
// local
func xarT18ErlKind(ty any, v string) string {
	if (ty == nil) {
		return alCat("(", v, " =:= nil orelse ", v, " =:= false)")
	} else if (alEq(ty, alSym("i64")) || alEq(ty, alSym("fixnum"))) {
		return alCat("(is_integer(", v, ") andalso ", v, " >= -(1 bsl 60) andalso ", v, " < (1 bsl 60))")
	} else if alEq(ty, alSym("int")) {
		return alCat("is_integer(", v, ")")
	} else if alEq(ty, alSym("f64")) {
		return alCat("is_float(", v, ")")
	} else if alEq(ty, alSym("num")) {
		return alCat("is_number(", v, ")")
	} else if alEq(ty, alSym("sym")) {
		return alCat("(is_atom(", v, ") andalso ", v, " =/= nil andalso ", v, " =/= false)")
	} else if alEq(ty, alSym("bool")) {
		return alCat("(", v, " =:= nil orelse ", v, " =:= false orelse ", v, " =:= true)")
	} else if alEq(ty, alSym("map")) {
		return alCat("is_map(", v, ")")
	} else if alEq(ty, alSym("fn")) {
		return alCat("is_function(", v, ")")
	} else if alEq(ty, alSym("pid")) {
		return alCat("is_pid(", v, ")")
	} else {
		return xarT18Unsupported(alCat("type pattern ", formatSexp(ty)), "erl")
	}
}

// Render primitive operations on a dynamic host value, using membership independently of nil.
// local
func xarT18DynamicExpr(e any, env any, stbl any, lang string) string {
	h := alHead(e)
	py := alEqual(lang, "py")
	erl := alEqual(lang, "erl")
	kind := (alEq(h, alSym("__xar_t18_kind")) || alEq(h, alSym("__xar_t18_as")))
	v := xarT18RenderOperand(
		func() any { if alTruthy(kind) { return nth(2, e) }; return alHead(alTail(e)) }(),
		env,
		stbl,
		lang,
	)
	if alEq(h, alSym("__xar_t18_failure")) {
		if alTruthy(py) {
			return "raise_err(\"Match failure\")"
		} else if alTruthy(erl) {
			return "erlang:error(match_failure)"
		} else {
			return "(() => { throw new Error(\"Match failure\"); })()"
		}
	} else if alEq(h, alSym("__xar_t18_as")) {
		if alEqual(lang, "ts") {
			ty := alHead(alTail(e))
			return alCat("(", v, " as ", func() any {
				if alEq(ty, alSym("str")) {
					return "string"
				} else if alEq(ty, alSym("f64")) {
					return "number"
				} else {
					return "bigint"
				}
			}(), ")")
		} else {
			return v
		}
	} else if alEq(h, alSym("__xar_t18_kind")) {
		if alTruthy(py) {
			return xarT18PyKind(alHead(alTail(e)), v)
		} else if alTruthy(erl) {
			return xarT18ErlKind(alHead(alTail(e)), v)
		} else {
			return xarT18JsKind(alHead(alTail(e)), v, lang)
		}
	} else if alEq(h, alSym("__xar_t18_map_size")) {
		if alTruthy(py) {
			return alCat("len(", v, ")")
		} else if alTruthy(erl) {
			return alCat("map_size(", v, ")")
		} else {
			return alCat("BigInt((", v, ").size)")
		}
	} else {
		k := xarT18RenderOperand(nth(2, e), env, stbl, lang)
		if alEq(h, alSym("__xar_t18_map_has")) {
			if alTruthy(py) {
				return alCat("(", k, " in ", v, ")")
			} else if alTruthy(erl) {
				return alCat("is_map_key(", k, ", ", v, ")")
			} else {
				return alCat("(", v, ").has(", k, ")")
			}
		} else if alTruthy(py) {
			return alCat("(", v, ").get(", k, ")")
		} else if alTruthy(erl) {
			return alCat("maps:get(", k, ", ", v, ", nil)")
		} else {
			return alCat("((", v, ").get(", k, ") ?? null)")
		}
	}
}

// Check a nominal constructor using the same tag/header representation as the existing match emitter.
// local
func xarT18NominalExpr(e any, env any, stbl any, lang string) string {
	name := alStr(alHead(alTail(e)))
	v := xarT18RenderOperand(nth(2, e), env, stbl, lang)
	if alEqual(lang, "erl") {
		ak, _, member, _ := xarResolveAdtVar(name, env, stbl)
		if alTruthy(ak) {
			return alCat("(is_tuple(", v, ") andalso tuple_size(", v, ") > 0 andalso element(1, ", v, ") =:= ", xarErlAdtTag(member, xarErlEnvKw(env)), ")")
		} else {
			return alCat("is_record(", v, ", ", xarErlStructRecName(name, env, stbl), ", ", alStr(alWrap((1 + xarProperListLen(xarStblGetFieldsIn(name, env, stbl))))), ")")
		}
	} else if (alEqual(lang, "py") || alEqual(lang, "js") || alEqual(lang, "ts")) {
		return xarPjtrMPatStructIn(name, nil, nil, v, env, stbl, lang)
	} else {
		return xarT18Unsupported(alCat("nominal type pattern ", name), lang)
	}
}

// Select a known nominal field only after the enclosing header predicate has succeeded.
// local
func xarT18FieldExpr(e any, env any, stbl any, lang string) string {
	name := alStr(alHead(alTail(e)))
	v := xarT18RenderOperand(nth(2, e), env, stbl, lang)
	i := nth(3, e)
	fs := xarStblGetFieldsIn(name, env, stbl)
	if ((!alTruthy(fixnump(i))) || (i < 0) || (i >= xarProperListLen(fs))) {
		return xarT18Unsupported(alCat("nominal pattern field of ", name), lang)
	} else if alEqual(lang, "erl") {
		return alCat("element(", alStr(alWrap((i + 2))), ", ", v, ")")
	} else if (alEqual(lang, "py") || alEqual(lang, "js") || alEqual(lang, "ts")) {
		f := xarSanitizeIdent(alStr(nth(i, fs)), lang, xarStblKw(stbl, lang))
		return alCat("(", func() any { if alEqual(lang, "ts") { return alCat("(", v, " as any)") }; return v }(), ").", f)
	} else {
		return xarT18Unsupported(alCat("nested nominal pattern ", name), lang)
	}
}

// Render structural equality directly, avoiding lexical shadowing by source names.
// local
func xarT18EqualExpr(e any, env any, stbl any, lang string) string {
	a := xarT18RenderOperand(alHead(alTail(e)), env, stbl, lang)
	b := xarT18RenderOperand(nth(2, e), env, stbl, lang)
	if alEqual(lang, "py") {
		return alCat("(al_equal(", a, ", ", b, ") is True)")
	} else if (alEqual(lang, "js") || alEqual(lang, "ts")) {
		return alCat("(al_equal(", a, ", ", b, ") === true)")
	} else if alEqual(lang, "erl") {
		return alCat("(", a, " =:= ", b, ")")
	} else if alEqual(lang, "go") {
		if alTruthy(fixnump(nth(2, e))) {
			return alCat("func(v any) bool { switch n := v.(type) { case int64: return n == int64(", b, "); ", "case int: return int64(n) == int64(", b, "); case *int64: return n != nil && *n == int64(", b, "); ", "default: return false } }(", a, ")")
		} else {
			return alCat("alEqual(", a, ", ", b, ")")
		}
	} else if alEqual(lang, "cpp") {
		return alCat("al_equal(", a, ", ", b, ")")
	} else if alEqual(lang, "kotlin") {
		return alCat("((", a, " as Any?) == (", b, " as Any?))")
	} else if alEqual(lang, "swift") {
		return alCat("({ (x: Any?, y: Any?) -> Bool in ", "guard let x = x, let y = y else { return x == nil && y == nil }; ", "func integer(_ v: Any) -> Int64? { if type(of: v) == Int64.self { return v as? Int64 }; ", "if type(of: v) == Int.self, let i = v as? Int { return Int64(i) }; return nil }; ", "if let a = integer(x), let b = integer(y) { return a == b }; ", "guard type(of: x) == type(of: y), let a = x as? AnyHashable, let b = y as? AnyHashable ", "else { return false }; return a == b })(", a, ", ", b, ")")
	} else if alEqual(lang, "rust") {
		cls := xarT18StRsClassify(xarT18StRsInferOp(alHead(alTail(e)), env, stbl), env, stbl)
		if alEq(alAt(cls, 0), alSym("opt")) {
			return alCat("(", a, ").as_ref().map_or(false, |v| *v == ", b, ")")
		} else {
			return alCat("(", a, " == ", b, ")")
		}
	} else {
		return alCat("(", a, " == ", b, ")")
	}
}

// Compute closedness using native size and host integer counts, not source operators.
// local
func xarT18ExactExpr(e any, env any, stbl any, lang string) string {
	size := xarT18Expr(xarT18Op(alSym("__xar_t18_map_size"), alHead(alTail(e))), env, stbl, lang)
	parts := xarT18ExactParts(alTail(alTail(e)), env, stbl, lang, nil)
	zero := func() any {
		if (alEqual(lang, "js") || alEqual(lang, "ts")) {
			return "0n"
		} else if alEqual(lang, "kotlin") {
			return "0L"
		} else {
			return "0"
		}
	}()
	return alCat("(", size, func() any {
		if alEqual(lang, "erl") {
			return " =:= "
		} else if (alEqual(lang, "js") || alEqual(lang, "ts")) {
			return " === "
		} else {
			return " == "
		}
	}(), func() any { if (parts == nil) { return zero }; return alCat("(", stringJoin(parts, " + "), ")") }(), ")")
}

// Render one count contribution in the same host integer type as the map size.
// local
func xarT18ExactPart(x any, env any, stbl any, lang string) string {
	if (alEqual(lang, "go") && pairp(x) && alEq(alHead(x), alSym("if"))) {
		return alCat("func() int { if ", xarGoRenderCond(alHead(alTail(x)), env, stbl), " { return 1 }; return 0 }()")
	} else if alEqual(lang, "erl") {
		return alCat("(", xarT18RenderOperand(x, env, stbl, lang), ")")
	} else {
		return alCat("(", xarT18RenderOperand(x, env, stbl, lang), ")")
	}
}

// Render the count contributions (each exactly zero or one) in the host numeral convention.
// local
func xarT18ExactParts(xs any, env any, stbl any, lang string, acc any) any {
	if ((xs == nil) || mapp(alHead(xs))) {
		return reverse(acc)
	} else {
		return xarT18ExactParts(
			alTail(xs),
			env,
			stbl,
			lang,
			alCons(xarT18ExactPart(alHead(xs), env, stbl, lang), acc),
		)
	}
}

// Remember source types inherited by generated Go lets so pointer-backed optionals can be unwrapped.
func xarT18GoLetType(name any, rhs any, env any, stbl any) any {
	if (symbolp(name) &&
		alTruthy(stringEqAt(alStr(name), 0, "__xar_t18_tmp")) &&
		symbolp(rhs) &&
		(!(stbl == nil))) {
		return alGet(stbl, alCat("__go_ltype_", xarGoEnvLookup(alStr(rhs), env, stbl)))
	} else {
		return nil
	}
}

// Emit Swift's typed optional projection only for generated bodies that use it.
func xarT18SwiftPrelude(body string) string {
	if alTruthy(xarStrContainsP(body, "__alienT18Unwrap(")) {
		return "private func __alienT18Unwrap<T>(_ value: T?) -> T { value! }\n\n"
	} else {
		return ""
	}
}

// Seed Rust host types for T18 projections, leaving unchanged functions on their existing path.
func xarT18RustFnTypes(lang string, body any, bounds any, stbl any, params any) any {
	if alEqual(lang, "rust") {
		if alTruthy(xarT18MarkerTreeP(body)) {
			return xarStblWithParamTys(alPut(stbl, "__xar_t18_rust_scope", true), params)
		} else if alTruthy(bounds) {
			return xarStblWithParamTys(stbl, params)
		} else {
			return stbl
		}
	} else {
		return stbl
	}
}

// Scope type tracking only to functions containing the lowered syntax.
// local
func xarT18MarkerTreeP(e any) bool {
	return (pairp(e) &&
		(!(alEq(alHead(e), alSym("quote")))) &&
		(alTruthy(xarT18MarkerP(e)) ||
			alTruthy(xarT18MarkerTreeP(alHead(e))) ||
			alTruthy(xarT18MarkerTreeP(alTail(e)))))
}

// Remove the host nullable wrapper, not the Alien value, once its nonnil test has succeeded.
// local
func xarT18NonnilExpr(e any, env any, stbl any, lang string) string {
	arg := alHead(alTail(e))
	v := xarT18RenderOperand(arg, env, stbl, lang)
	if (alEqual(lang, "go") && symbolp(arg) && (!(stbl == nil))) {
		tgt := alGet(stbl, alCat("__go_ltype_", v))
		if (stringp(tgt) && alTruthy(stringEqAt(tgt, 0, "*"))) {
			return alCat("(*", v, ")")
		} else {
			return v
		}
	} else if alEqual(lang, "cpp") {
		return alCat("([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(", v, ")")
	} else if alEqual(lang, "swift") {
		return alCat("__alienT18Unwrap(", v, ")")
	} else if alEqual(lang, "kotlin") {
		return alCat("(", v, "!!)")
	} else if alEqual(lang, "rust") {
		c := xarT18StRsClassify(xarT18StRsInferOp(arg, env, stbl), env, stbl)
		if alEq(alAt(c, 0), alSym("opt")) {
			return alCat("(", v, ").as_ref().expect(\"non-nil binding\").clone()")
		} else {
			return v
		}
	} else {
		return v
	}
}

// Central marker dispatch keeps target expression emitters limited to a single thin arm.
func xarT18Expr(e any, env any, stbl any, lang string) string {
	if alEq(alHead(e), alSym("__xar_t18_rs_some")) {
		return alCat("Some(", xarT18RenderOperand(alHead(alTail(e)), env, stbl, lang), ")")
	} else if alEq(alHead(e), alSym("__xar_t18_nonnil")) {
		return xarT18NonnilExpr(e, env, stbl, lang)
	} else if alEq(alHead(e), alSym("__xar_t18_equal")) {
		return xarT18EqualExpr(e, env, stbl, lang)
	} else if alEq(alHead(e), alSym("__xar_t18_exact")) {
		return xarT18ExactExpr(e, env, stbl, lang)
	} else if alEq(alHead(e), alSym("__xar_t18_nominal")) {
		return xarT18NominalExpr(e, env, stbl, lang)
	} else if alEq(alHead(e), alSym("__xar_t18_field")) {
		return xarT18FieldExpr(e, env, stbl, lang)
	} else if (alEqual(lang, "py") || alEqual(lang, "js") || alEqual(lang, "ts") || alEqual(lang, "erl")) {
		return xarT18DynamicExpr(e, env, stbl, lang)
	} else {
		return xarT18StaticExpr(e, env, stbl, lang)
	}
}

// Normalize a type symbol to lowercase with any leading uniqueness sigil stripped, or "nil"/"".
// local
func xarT18StTyName(ty any) string {
	if (ty == nil) {
		return "nil"
	} else if symbolp(ty) {
		_, nm := xarStripBang(stringDowncase(alStr(ty)))
		return nm
	} else {
		return ""
	}
}

// Expand bare non-refinement type aliases before classifying a kind or narrow target.
// local
func xarT18StResolveTy(ty any, env any, stbl any) any {
	if (symbolp(ty) && (!(ty == nil)) && (!(stbl == nil))) {
		return xarExpandTyAlias(ty, env, stbl, 8)
	} else {
		return ty
	}
}

// Return the canonical stbl key when `ty` names a monomorphic user struct or ADT, else nil.
// local
func xarT18StMonoNominalKey(ty any, env any, stbl any) any {
	if ((stbl == nil) || (!symbolp(ty)) || (ty == nil)) {
		return nil
	} else {
		raw := alStr(ty)
		tmod, mem := xarResolveModSym(raw, true, env, stbl)
		key := func() any { if (!(tmod == nil)) { return alCat(tmod, "/", stringDowncase(mem)) }; return stringDowncase(raw) }()
		if ((alHas(stbl, alCat("__is_struct_", key)) || alHas(stbl, alCat("__adt_dtag_", key))) &&
			(!(alHas(stbl, alCat("__type_tparams_", key))))) {
			return key
		} else {
			return nil
		}
	}
}

// Map a packed vector Alien type name to its concrete target spelling, or nil if not packed.
// local
func xarT18StPackedVecType(nm string, lang string) any {
	if alEqual(lang, "go") {
		if alEqual(nm, "i64-vec") {
			return "[]int64"
		} else if alEqual(nm, "f64-vec") {
			return "[]float64"
		} else if alEqual(nm, "f32-vec") {
			return "[]float32"
		} else if alEqual(nm, "i32-vec") {
			return "[]int32"
		} else if alEqual(nm, "u8-vec") {
			return "[]uint8"
		} else {
			return nil
		}
	} else if alEqual(lang, "cpp") {
		if alEqual(nm, "i64-vec") {
			return "std::vector<int64_t>"
		} else if alEqual(nm, "f64-vec") {
			return "std::vector<double>"
		} else if alEqual(nm, "f32-vec") {
			return "std::vector<float>"
		} else if alEqual(nm, "i32-vec") {
			return "std::vector<int32_t>"
		} else if alEqual(nm, "u8-vec") {
			return "std::vector<uint8_t>"
		} else {
			return nil
		}
	} else if alEqual(lang, "swift") {
		if alEqual(nm, "i64-vec") {
			return "[Int64]"
		} else if alEqual(nm, "f64-vec") {
			return "[Double]"
		} else if alEqual(nm, "f32-vec") {
			return "[Float]"
		} else if alEqual(nm, "i32-vec") {
			return "[Int32]"
		} else if alEqual(nm, "u8-vec") {
			return "[UInt8]"
		} else {
			return nil
		}
	} else if alEqual(lang, "kotlin") {
		if alEqual(nm, "i64-vec") {
			return "LongArray"
		} else if alEqual(nm, "f64-vec") {
			return "DoubleArray"
		} else if alEqual(nm, "f32-vec") {
			return "FloatArray"
		} else if alEqual(nm, "i32-vec") {
			return "IntArray"
		} else if alEqual(nm, "u8-vec") {
			return "ByteArray"
		} else {
			return nil
		}
	} else if alEqual(lang, "rust") {
		if alEqual(nm, "i64-vec") {
			return "Vec<i64>"
		} else if alEqual(nm, "f64-vec") {
			return "Vec<f64>"
		} else if alEqual(nm, "f32-vec") {
			return "Vec<f32>"
		} else if alEqual(nm, "i32-vec") {
			return "Vec<i32>"
		} else if alEqual(nm, "u8-vec") {
			return "Vec<u8>"
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Look up the static Go local type recorded in `stbl` when `op-expr` is a tracked variable.
// local
func xarT18StGoLtype(opExpr any, env any, stbl any) any {
	if (symbolp(opExpr) && (!(stbl == nil))) {
		lt := alGet(stbl, alCat("__go_ltype_", xarGoEnvLookup(alStr(opExpr), env, stbl)))
		if stringp(lt) {
			return xarStripBlkCmts(lt)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Emit a Go `nil` test handling both untyped `any` values and typed pointer optionals `*T`.
// local
func xarT18StGoNilKind(opExpr any, v string, env any, stbl any) string {
	lt := xarT18StGoLtype(opExpr, env, stbl)
	if (stringp(lt) && (alLen(lt) > 1) && (alAt(lt, 0) == 42)) {
		if alEqual(lt, "*bool") {
			return alCat("(", v, " == nil || !*", v, ")")
		} else {
			return alCat("(", v, " == nil)")
		}
	} else {
		return alCat("func(x any) bool { switch p := x.(type) { ", "case nil: return true; case bool: return !p; ", "case *int64: return p == nil; case *int: return p == nil; ", "case *float64: return p == nil; case *string: return p == nil; ", "case *bool: return p == nil || !*p; case *AlSym: return p == nil; ", "case *map[any]any: return p == nil; default: return false } }(", v, ")")
	}
}

// Emit a Go host-bool kind guard enforcing strict bool, fix61 range, and distinct `AlSym`.
// local
func xarT18StGoKind(ty0 any, opExpr any, v string, env any, stbl any) string {
	ty := xarT18StResolveTy(ty0, env, stbl)
	nm := xarT18StTyName(ty)
	lt := xarT18StGoLtype(opExpr, env, stbl)
	pv := xarT18StPackedVecType(nm, "go")
	nom := xarT18StMonoNominalKey(ty, env, stbl)
	if alEqual(nm, "nil") {
		return xarT18StGoNilKind(opExpr, v, env, stbl)
	} else if alTruthy(xarStrEq2(nm, "i64", "fixnum")) {
		return alCat("func(x any) bool { switch n := x.(type) { ", "case int64: return n >= -(int64(1)<<60) && n < (int64(1)<<60); ", "case int: m := int64(n); return m >= -(int64(1)<<60) && m < (int64(1)<<60); ", "case *int64: return n != nil && *n >= -(int64(1)<<60) && *n < (int64(1)<<60); ", "default: return false } }(", v, ")")
	} else if alEqual(nm, "int") {
		return alCat("func(x any) bool { switch n := x.(type) { ", "case int64, int: return true; case *int64: return n != nil; default: return false } }(", v, ")")
	} else if alTruthy(xarStrEq2(nm, "f64", "float")) {
		return alCat("func(x any) bool { switch n := x.(type) { ", "case float64: return true; case *float64: return n != nil; default: return false } }(", v, ")")
	} else if alTruthy(xarStrEq2(nm, "num", "number")) {
		return alCat("func(x any) bool { switch n := x.(type) { ", "case int64, int, float64: return true; case *int64: return n != nil; ", "case *float64: return n != nil; default: return false } }(", v, ")")
	} else if (alEqual(nm, "str") || alEqual(nm, "string")) {
		return alCat("func(x any) bool { switch s := x.(type) { ", "case string: return true; case *string: return s != nil; default: return false } }(", v, ")")
	} else if alTruthy(xarStrEq2(nm, "sym", "symbol")) {
		return alCat("func(x any) bool { switch s := x.(type) { ", "case AlSym: return true; case *AlSym: return s != nil; ", "case bool: return s; case *bool: return s != nil && *s; default: return false } }(", v, ")")
	} else if alTruthy(xarStrEq2(nm, "bool", "boolean")) {
		return alCat("func(x any) bool { switch p := x.(type) { ", "case nil, bool, *bool: return true; ", "case *int64: return p == nil; case *int: return p == nil; ", "case *float64: return p == nil; case *string: return p == nil; ", "case *AlSym: return p == nil; case *map[any]any: return p == nil; ", "default: return false } }(", v, ")")
	} else if alEqual(nm, "map") {
		return xarT18StGoMapKind(lt, v)
	} else if alEqual(nm, "pair") {
		return alCat("func(x any) bool { switch p := x.(type) { ", "case AlPair: return true; case *AlPair: return p != nil; default: return false } }(", v, ")")
	} else if (!(pv == nil)) {
		return alCat("func(x any) bool { _, ok := x.(", pv, "); return ok }(", v, ")")
	} else if (!(nom == nil)) {
		tn := xarGoLookupPascal(alStr(ty), env, stbl, xarGoStblKw(stbl))
		return alCat("func(x any) bool { switch p := x.(type) { case ", tn, ": return true; case *", tn, ": return p != nil; default: return false } }(", v, ")")
	} else {
		return xarT18Unsupported(alCat("type pattern ", formatSexp(ty0)), "go")
	}
}

// Emit a Go narrowing conversion after a successful type guard, unwrapping pointer optionals.
// local
func xarT18StGoAs(ty0 any, v string, env any, stbl any) string {
	ty := xarT18StResolveTy(ty0, env, stbl)
	nm := xarT18StTyName(ty)
	pv := xarT18StPackedVecType(nm, "go")
	nom := xarT18StMonoNominalKey(ty, env, stbl)
	if (alEqual(nm, "i64") || alEqual(nm, "fixnum") || alEqual(nm, "int")) {
		return alCat("alNarrow[int64](", v, ")")
	} else if alTruthy(xarStrEq2(nm, "f64", "float")) {
		return alCat("func(x any) float64 { if p, ok := x.(*float64); ok && p != nil { return *p }; return x.(float64) }(", v, ")")
	} else if (alEqual(nm, "str") || alEqual(nm, "string") || alEqual(nm, "slice")) {
		return alCat("func(x any) string { if p, ok := x.(*string); ok && p != nil { return *p }; return x.(string) }(", v, ")")
	} else if alTruthy(xarStrEq2(nm, "bool", "boolean")) {
		return alCat("func(x any) bool { switch b := x.(type) { case bool: return b; case *bool: return b != nil && *b; default: return false } }(", v, ")")
	} else if alTruthy(xarStrEq2(nm, "sym", "symbol")) {
		return alCat("func(x any) AlSym { switch s := x.(type) { case AlSym: return s; case *AlSym: if s != nil { return *s }; case bool: if s { return alSym(\"t\") } }; return x.(AlSym) }(", v, ")")
	} else if (alEqual(nm, "map") || alTruthy(xarT15RecordP(ty))) {
		return alCat("func(x any) map[any]any { if p, ok := x.(*map[any]any); ok && p != nil { return *p }; return x.(map[any]any) }(", v, ")")
	} else if (alEqual(nm, "num") || alEqual(nm, "number") || alEqual(nm, "any") || alEqual(nm, "val")) {
		return alCat("any(", v, ")")
	} else if alEqual(nm, "nil") {
		return "nil"
	} else if alEqual(nm, "pair") {
		return alCat("func(x any) AlPair { if p, ok := x.(*AlPair); ok && p != nil { return *p }; return x.(AlPair) }(", v, ")")
	} else if (!(pv == nil)) {
		return alCat("func(x any) ", pv, " { return x.(", pv, ") }(", v, ")")
	} else if (!(nom == nil)) {
		tn := xarGoLookupPascal(alStr(ty), env, stbl, xarGoStblKw(stbl))
		return alCat("func(x any) ", tn, " { if p, ok := x.(*", tn, "); ok && p != nil { return *p }; return x.(", tn, ") }(", v, ")")
	} else {
		return xarT18Unsupported(alCat("type narrow ", formatSexp(ty0)), "go")
	}
}

// Emit a Go map-kind guard handling `map[any]any`, `map[AlSym]any`, pointer optionals, and typed maps.
// local
func xarT18StGoMapKind(lt any, v string) string {
	if (stringp(lt) && alTruthy(stringEqAt(lt, 0, "map["))) {
		return alCat("(", v, " != nil)")
	} else {
		return alCat("func(x any) bool { switch m := x.(type) { ", "case map[any]any: return m != nil; ", "case *map[any]any: return m != nil && *m != nil; ", "case map[AlSym]any: return m != nil; ", "case *map[AlSym]any: return m != nil && *m != nil; ", "default: return false } }(", v, ")")
	}
}

// True when a Go local type string is a typed map whose key type accepts `AlSym` (`map[AlSym]...`).
// local
func xarT18StGoAlsymMapP(lt any) bool {
	return (stringp(lt) && alTruthy(stringEqAt(lt, 0, "map[AlSym]")))
}

// True when a Go local type string is a typed map with a non-`any`, non-`AlSym` key type.
// local
func xarT18StGoOtherMapP(lt any) bool {
	return (stringp(lt) &&
		alTruthy(stringEqAt(lt, 0, "map[")) &&
		(!(alTruthy(stringEqAt(lt, 0, "map[any]")))) &&
		(!(alTruthy(stringEqAt(lt, 0, "map[AlSym]")))))
}

// Dispatch all Wave-T18 internal markers for Go.
// local
func xarT18StGoExpr(expr any, env any, stbl any) string {
	h := alHead(expr)
	if alEq(h, alSym("__xar_t18_failure")) {
		return "func() any { panic(\"Match failure\") }()"
	} else if alEq(h, alSym("__xar_t18_kind")) {
		return xarT18StGoKind(
			alHead(alTail(expr)),
			nth(2, expr),
			xarT18RenderOperand(nth(2, expr), env, stbl, "go"),
			env,
			stbl,
		)
	} else if alEq(h, alSym("__xar_t18_as")) {
		return xarT18StGoAs(
			alHead(alTail(expr)),
			xarT18RenderOperand(nth(2, expr), env, stbl, "go"),
			env,
			stbl,
		)
	} else if alEq(h, alSym("__xar_t18_map_has")) {
		mop := alHead(alTail(expr))
		lt := xarT18StGoLtype(mop, env, stbl)
		m := xarT18RenderOperand(mop, env, stbl, "go")
		k := xarT18RenderOperand(nth(2, expr), env, stbl, "go")
		if alTruthy(xarT18StGoAlsymMapP(lt)) {
			return alCat("func() bool { if ", m, " == nil { return false }; _, ok := ", m, "[", k, "]; return ok }()")
		} else if alTruthy(xarT18StGoOtherMapP(lt)) {
			return "false"
		} else {
			return alCat("func(m any, k any) bool { switch mp := m.(type) { ", "case map[any]any: _, ok := mp[k]; return ok; ", "case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; ", "case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; ", "case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; ", "default: return false } }(", m, ", ", k, ")")
		}
	} else if alEq(h, alSym("__xar_t18_map_get")) {
		mop := alHead(alTail(expr))
		lt := xarT18StGoLtype(mop, env, stbl)
		m := xarT18RenderOperand(mop, env, stbl, "go")
		k := xarT18RenderOperand(nth(2, expr), env, stbl, "go")
		if alTruthy(xarT18StGoAlsymMapP(lt)) {
			return alCat("func() any { if ", m, " == nil { return nil }; v, ok := ", m, "[", k, "]; if !ok { return nil }; return v }()")
		} else if alTruthy(xarT18StGoOtherMapP(lt)) {
			return "nil"
		} else {
			return alCat("func(m any, k any) any { switch mp := m.(type) { ", "case map[any]any: return mp[k]; ", "case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; ", "case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; ", "case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; ", "default: return nil } }(", m, ", ", k, ")")
		}
	} else if alEq(h, alSym("__xar_t18_map_size")) {
		mop := alHead(alTail(expr))
		lt := xarT18StGoLtype(mop, env, stbl)
		m := xarT18RenderOperand(mop, env, stbl, "go")
		if (stringp(lt) && alTruthy(stringEqAt(lt, 0, "map["))) {
			return alCat("func() int { if ", m, " == nil { return -1 }; return len(", m, ") }()")
		} else {
			return alCat("func(m any) int { switch mp := m.(type) { ", "case map[any]any: return len(mp); ", "case *map[any]any: if mp == nil || *mp == nil { return -1 }; return len(*mp); ", "case map[AlSym]any: return len(mp); ", "case *map[AlSym]any: if mp == nil || *mp == nil { return -1 }; return len(*mp); ", "default: return -1 } }(", m, ")")
		}
	} else {
		return xarT18Unsupported(alCat("marker ", formatSexp(h)), "go")
	}
}

// Emit a C++20 host-bool kind guard handling `AlVal`, `std::optional`, and concrete types cleanly.
// local
func xarT18StCppKind(ty0 any, v string, env any, stbl any) string {
	ty := xarT18StResolveTy(ty0, env, stbl)
	nm := xarT18StTyName(ty)
	pv := xarT18StPackedVecType(nm, "cpp")
	nom := xarT18StMonoNominalKey(ty, env, stbl)
	if alEqual(nm, "nil") {
		return alCat("al_is_null(", v, ")")
	} else if alTruthy(xarStrEq2(nm, "i64", "fixnum")) {
		return alCat("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; ", "if constexpr (std::is_integral_v<_D> && !std::is_same_v<_D, bool>) { ", "const int64_t _n = static_cast<int64_t>(_x); return _n >= -(int64_t{1} << 60) && _n < (int64_t{1} << 60); } ", "else if constexpr (std::is_same_v<_D, AlVal>) { ", "return _x.is_int() && _x.iv >= -(int64_t{1} << 60) && _x.iv < (int64_t{1} << 60); } ", "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; ", "const AlVal _v(*_x); return _v.is_int() && _v.iv >= -(int64_t{1} << 60) && _v.iv < (int64_t{1} << 60); } ", "else { (void)_x; return false; } }(", v, "))")
	} else if alEqual(nm, "int") {
		return alCat("al_is_int(", v, ")")
	} else if alTruthy(xarStrEq2(nm, "f64", "float")) {
		return alCat("al_is_f64(", v, ")")
	} else if alTruthy(xarStrEq2(nm, "num", "number")) {
		return alCat("([&](const auto& _x) -> bool { return al_is_int(_x) || al_is_f64(_x); }(", v, "))")
	} else if (alEqual(nm, "str") || alEqual(nm, "string")) {
		return alCat("al_is_str(", v, ")")
	} else if alTruthy(xarStrEq2(nm, "sym", "symbol")) {
		return alCat("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; ", "if constexpr (std::is_same_v<_D, bool>) return _x; ", "else if constexpr (std::is_same_v<_D, AlVal>) return _x.is_sym() || _x.kind == AlVal::Kind::Bool; ", "else if constexpr (requires { _x.name; requires std::is_same_v<std::decay_t<decltype(_x.name)>, std::string>; }) { (void)_x; return true; } ", "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; ", "const AlVal _v(*_x); return _v.is_sym() || _v.kind == AlVal::Kind::Bool; } ", "else { (void)_x; return false; } }(", v, "))")
	} else if alTruthy(xarStrEq2(nm, "bool", "boolean")) {
		return alCat("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; ", "if constexpr (std::is_same_v<_D, bool> || std::is_same_v<_D, std::nullptr_t>) { (void)_x; return true; } ", "else if constexpr (std::is_same_v<_D, AlVal>) return _x.kind == AlVal::Kind::Nil || _x.kind == AlVal::Kind::Bool; ", "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return true; ", "const AlVal _v(*_x); return _v.kind == AlVal::Kind::Nil || _v.kind == AlVal::Kind::Bool; } ", "else { (void)_x; return false; } }(", v, "))")
	} else if alEqual(nm, "map") {
		return alCat("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; ", "if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } ", "else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; ", "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; ", "using _E = std::decay_t<decltype(*_x)>; ", "if constexpr (requires { typename _E::mapped_type; }) return true; ", "else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; ", "else return false; } ", "else { (void)_x; return false; } }(", v, "))")
	} else if alEqual(nm, "pair") {
		return alCat("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; ", "if constexpr (std::is_same_v<_D, AlPair> || requires { _x.first; _x.second; }) { (void)_x; return true; } ", "else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlPair>() != nullptr; ", "else if constexpr (requires { _x.has_value(); *_x; }) return _x.has_value() && al_is_pair(*_x); ", "else { (void)_x; return false; } }(", v, "))")
	} else if (!(pv == nil)) {
		return alCat("([&](const auto& _x) -> bool { if constexpr (requires { _x.has_value(); *_x; }) return _x.has_value() && al_is<", pv, ">(*_x); else return al_is<", pv, ">(_x); }(", v, "))")
	} else if (!(nom == nil)) {
		tn := xarCppLookupPascal(alStr(ty), env, stbl, xarCppStblKw(stbl))
		return alCat("([&](const auto& _x) -> bool { if constexpr (requires { _x.has_value(); *_x; }) return _x.has_value() && al_is<", tn, ">(*_x); else return al_is<", tn, ">(_x); }(", v, "))")
	} else {
		return xarT18Unsupported(alCat("type pattern ", formatSexp(ty0)), "cpp")
	}
}

// Emit a C++20 narrowing conversion through `al_narrow<T>`, keeping `AlSym` handling for `true`.
// local
func xarT18StCppAs(ty0 any, v string, env any, stbl any) string {
	ty := xarT18StResolveTy(ty0, env, stbl)
	nm := xarT18StTyName(ty)
	pv := xarT18StPackedVecType(nm, "cpp")
	nom := xarT18StMonoNominalKey(ty, env, stbl)
	if (alEqual(nm, "i64") || alEqual(nm, "fixnum") || alEqual(nm, "int")) {
		return alCat("al_narrow<int64_t>(", v, ")")
	} else if alTruthy(xarStrEq2(nm, "f64", "float")) {
		return alCat("al_narrow<double>(", v, ")")
	} else if (alEqual(nm, "str") || alEqual(nm, "string") || alEqual(nm, "slice")) {
		return alCat("al_narrow<std::string>(", v, ")")
	} else if alTruthy(xarStrEq2(nm, "bool", "boolean")) {
		return alCat("al_narrow<bool>(", v, ")")
	} else if alTruthy(xarStrEq2(nm, "sym", "symbol")) {
		return alCat("([&](const auto& _x) -> AlSym { using _D = std::decay_t<decltype(_x)>; ", "if constexpr (std::is_same_v<_D, bool>) return al_sym(_x ? \"t\" : \"nil\"); ", "else if constexpr (std::is_same_v<_D, AlVal>) return _x.kind == AlVal::Kind::Bool ? al_sym(\"t\") : AlSym{_x.sv}; ", "else return al_narrow<AlSym>(_x); }(", v, "))")
	} else if (alEqual(nm, "map") || alTruthy(xarT15RecordP(ty))) {
		return alCat("al_narrow<AlMap>(", v, ")")
	} else if (alEqual(nm, "num") || alEqual(nm, "number") || alEqual(nm, "any") || alEqual(nm, "val")) {
		return alCat("AlVal(", v, ")")
	} else if alEqual(nm, "nil") {
		return "nullptr"
	} else if alEqual(nm, "pair") {
		return alCat("al_narrow<AlPair>(", v, ")")
	} else if (!(pv == nil)) {
		return alCat("al_narrow<", pv, ">(", v, ")")
	} else if (!(nom == nil)) {
		return alCat("al_narrow<", xarCppLookupPascal(alStr(ty), env, stbl, xarCppStblKw(stbl)), ">(", v, ")")
	} else {
		return xarT18Unsupported(alCat("type narrow ", formatSexp(ty0)), "cpp")
	}
}

// Dispatch all Wave-T18 internal markers for C++20.
// local
func xarT18StCppExpr(expr any, env any, stbl any) string {
	h := alHead(expr)
	if alEq(h, alSym("__xar_t18_failure")) {
		return "al_error(\"Match failure\")"
	} else if alEq(h, alSym("__xar_t18_kind")) {
		return xarT18StCppKind(
			alHead(alTail(expr)),
			xarT18RenderOperand(nth(2, expr), env, stbl, "cpp"),
			env,
			stbl,
		)
	} else if alEq(h, alSym("__xar_t18_as")) {
		return xarT18StCppAs(
			alHead(alTail(expr)),
			xarT18RenderOperand(nth(2, expr), env, stbl, "cpp"),
			env,
			stbl,
		)
	} else if alEq(h, alSym("__xar_t18_map_has")) {
		m := xarT18RenderOperand(alHead(alTail(expr)), env, stbl, "cpp")
		k := xarT18RenderOperand(nth(2, expr), env, stbl, "cpp")
		return alCat("([&](const auto& _m, const auto& _k) -> bool { ", "if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); ", "else return al_has(_m, _k); }(", m, ", ", k, "))")
	} else if alEq(h, alSym("__xar_t18_map_get")) {
		m := xarT18RenderOperand(alHead(alTail(expr)), env, stbl, "cpp")
		k := xarT18RenderOperand(nth(2, expr), env, stbl, "cpp")
		return alCat("([&](const auto& _m, const auto& _k) -> AlVal { ", "if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; ", "else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(", m, ", ", k, "))")
	} else if alEq(h, alSym("__xar_t18_map_size")) {
		m := xarT18RenderOperand(alHead(alTail(expr)), env, stbl, "cpp")
		return alCat("([&](const auto& _m) -> int64_t { using _D = std::decay_t<decltype(_m)>; ", "if constexpr (requires { typename _D::mapped_type; _m.size(); }) return static_cast<int64_t>(_m.size()); ", "else if constexpr (std::is_same_v<_D, AlVal>) { if (const auto* _mp = _m.template try_as<AlMap>()) return static_cast<int64_t>(_mp->size()); return -1; } ", "else if constexpr (requires { _m.has_value(); *_m; }) { if (!_m.has_value()) return -1; ", "using _E = std::decay_t<decltype(*_m)>; ", "if constexpr (requires { typename _E::mapped_type; _m->size(); }) return static_cast<int64_t>(_m->size()); ", "else if constexpr (std::is_same_v<_E, AlVal>) { if (const auto* _mp = _m->template try_as<AlMap>()) return static_cast<int64_t>(_mp->size()); return -1; } ", "else return -1; } else { (void)_m; return -1; } }(", m, "))")
	} else {
		return xarT18Unsupported(alCat("marker ", formatSexp(h)), "cpp")
	}
}

// Emit a Swift host-Bool kind guard; fails closed on `sym` since Swift erases symbols to `String`.
// local
func xarT18StSwKind(ty0 any, v string, env any, stbl any) string {
	ty := xarT18StResolveTy(ty0, env, stbl)
	nm := xarT18StTyName(ty)
	pv := xarT18StPackedVecType(nm, "swift")
	nom := xarT18StMonoNominalKey(ty, env, stbl)
	if alEqual(nm, "nil") {
		return alCat("({ (_ x: Any?) -> Bool in guard let v = x else { return true }; ", "if let b = v as? Bool { return !b }; ", "if case Optional<Any>.none = v { return true }; return false }(", v, "))")
	} else if alTruthy(xarStrEq2(nm, "i64", "fixnum")) {
		return alCat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; ", "if let n = v as? Int64 { return n >= -(Int64(1) << 60) && n < (Int64(1) << 60) }; ", "if let n = v as? Int { let m = Int64(n); return m >= -(Int64(1) << 60) && m < (Int64(1) << 60) }; ", "return false }(", v, "))")
	} else if alEqual(nm, "int") {
		return alCat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return (v is Int64) || (v is Int) }(", v, "))")
	} else if alTruthy(xarStrEq2(nm, "f64", "float")) {
		return alCat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is Double }(", v, "))")
	} else if alTruthy(xarStrEq2(nm, "num", "number")) {
		return alCat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return (v is Int64) || (v is Int) || (v is Double) }(", v, "))")
	} else if (alEqual(nm, "str") || alEqual(nm, "string") || alEqual(nm, "slice")) {
		return alCat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is String }(", v, "))")
	} else if alTruthy(xarStrEq2(nm, "bool", "boolean")) {
		return alCat("({ (_ x: Any?) -> Bool in guard let v = x else { return true }; ", "if v is Bool { return true }; if case Optional<Any>.none = v { return true }; return false }(", v, "))")
	} else if alEqual(nm, "map") {
		return alCat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is [AnyHashable: Any] }(", v, "))")
	} else if (!(pv == nil)) {
		return alCat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is ", pv, " }(", v, "))")
	} else if (!(nom == nil)) {
		tn := xarSwLookupPascal(alStr(ty), env, stbl, xarSwStblKw(stbl))
		return alCat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is ", tn, " }(", v, "))")
	} else {
		return xarT18Unsupported(alCat("type pattern ", formatSexp(ty0)), "swift")
	}
}

// Emit a Swift narrowing conversion that accepts both `Any`/`T` and `Any?`/`T?` without cast warnings.
// local
func xarT18StSwAs(ty0 any, v string, env any, stbl any) string {
	ty := xarT18StResolveTy(ty0, env, stbl)
	nm := xarT18StTyName(ty)
	pv := xarT18StPackedVecType(nm, "swift")
	nom := xarT18StMonoNominalKey(ty, env, stbl)
	if alTruthy(xarStrEq2(nm, "i64", "fixnum")) {
		return alCat("({ (_ x: Any?) -> Int64 in if let n = x as? Int64 { return n }; ", "if let n = x as? Int { return Int64(n) }; fatalError(\"Match narrow failed\") }(", v, "))")
	} else if alEqual(nm, "int") {
		return alCat("({ (_ x: Any?) -> Int in if let n = x as? Int { return n }; ", "if let n = x as? Int64 { return Int(n) }; fatalError(\"Match narrow failed\") }(", v, "))")
	} else if alTruthy(xarStrEq2(nm, "f64", "float")) {
		return alCat("({ (_ x: Any?) -> Double in x as! Double }(", v, "))")
	} else if (alEqual(nm, "str") || alEqual(nm, "string") || alEqual(nm, "slice")) {
		return alCat("({ (_ x: Any?) -> String in x as! String }(", v, "))")
	} else if alTruthy(xarStrEq2(nm, "bool", "boolean")) {
		return alCat("({ (_ x: Any?) -> Bool in (x as? Bool) ?? false }(", v, "))")
	} else if (alEqual(nm, "map") || alTruthy(xarT15RecordP(ty))) {
		return alCat("({ (_ x: Any?) -> [AnyHashable: Any] in x as! [AnyHashable: Any] }(", v, "))")
	} else if (alEqual(nm, "num") || alEqual(nm, "number") || alEqual(nm, "any") || alEqual(nm, "val")) {
		return alCat("(", v, ")")
	} else if alEqual(nm, "nil") {
		return "nil"
	} else if (!(pv == nil)) {
		return alCat("({ (_ x: Any?) -> ", pv, " in x as! ", pv, " }(", v, "))")
	} else if (!(nom == nil)) {
		tn := xarSwLookupPascal(alStr(ty), env, stbl, xarSwStblKw(stbl))
		return alCat("({ (_ x: Any?) -> ", tn, " in x as! ", tn, " }(", v, "))")
	} else {
		return xarT18Unsupported(alCat("type narrow ", formatSexp(ty0)), "swift")
	}
}

// Dispatch all Wave-T18 internal markers for Swift, unwrapping boxed `Optional<Any>.none` on reads.
// local
func xarT18StSwExpr(expr any, env any, stbl any) string {
	h := alHead(expr)
	if alEq(h, alSym("__xar_t18_failure")) {
		return "fatalError(\"Match failure\")"
	} else if alEq(h, alSym("__xar_t18_kind")) {
		return xarT18StSwKind(
			alHead(alTail(expr)),
			xarT18RenderOperand(nth(2, expr), env, stbl, "swift"),
			env,
			stbl,
		)
	} else if alEq(h, alSym("__xar_t18_as")) {
		return xarT18StSwAs(
			alHead(alTail(expr)),
			xarT18RenderOperand(nth(2, expr), env, stbl, "swift"),
			env,
			stbl,
		)
	} else if alEq(h, alSym("__xar_t18_sym_kind")) {
		v := xarT18RenderOperand(alHead(alTail(expr)), env, stbl, "swift")
		return alCat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; ", "if v is String { return true }; if let b = v as? Bool { return b }; return false }(", v, "))")
	} else if alEq(h, alSym("__xar_t18_sym_as")) {
		v := xarT18RenderOperand(alHead(alTail(expr)), env, stbl, "swift")
		return alCat("({ (_ x: Any?) -> String in if let s = x as? String { return s }; ", "if let b = x as? Bool, b { return \"t\" }; fatalError(\"Match narrow failed\") }(", v, "))")
	} else if alEq(h, alSym("__xar_t18_map_has")) {
		m := xarT18RenderOperand(alHead(alTail(expr)), env, stbl, "swift")
		k := xarT18RenderOperand(nth(2, expr), env, stbl, "swift")
		return alCat("({ (_ m: Any?, _ k: AnyHashable) -> Bool in ", "guard let d = m as? [AnyHashable: Any] else { return false }; ", "return d.index(forKey: k) != nil }(", m, ", ", k, "))")
	} else if alEq(h, alSym("__xar_t18_map_get")) {
		m := xarT18RenderOperand(alHead(alTail(expr)), env, stbl, "swift")
		k := xarT18RenderOperand(nth(2, expr), env, stbl, "swift")
		return alCat("({ (_ m: Any?, _ k: AnyHashable) -> Any? in ", "guard let d = m as? [AnyHashable: Any], let v = d[k] else { return nil }; ", "if case Optional<Any>.none = v { return nil }; return v }(", m, ", ", k, "))")
	} else if alEq(h, alSym("__xar_t18_map_size")) {
		m := xarT18RenderOperand(alHead(alTail(expr)), env, stbl, "swift")
		return alCat("({ (_ m: Any?) -> Int64 in ", "guard let d = m as? [AnyHashable: Any] else { return -1 }; ", "return Int64(d.count) }(", m, "))")
	} else {
		return xarT18Unsupported(alCat("marker ", formatSexp(h)), "swift")
	}
}

// Emit a Kotlin host-Boolean kind guard; fails closed on `sym` since Kotlin erases symbols to `String`.
// local
func xarT18StKtKind(ty0 any, v string, env any, stbl any) string {
	ty := xarT18StResolveTy(ty0, env, stbl)
	nm := xarT18StTyName(ty)
	pv := xarT18StPackedVecType(nm, "kotlin")
	nom := xarT18StMonoNominalKey(ty, env, stbl)
	if alEqual(nm, "nil") {
		return alCat("((", v, " as Any?).let { _x -> _x == null || _x == false })")
	} else if alTruthy(xarStrEq2(nm, "i64", "fixnum")) {
		return alCat("((", v, " as Any?).let { _x -> when (_x) { ", "is Long -> _x >= -(1L shl 60) && _x < (1L shl 60); ", "is Int -> true; else -> false } })")
	} else if alEqual(nm, "int") {
		return alCat("((", v, " as Any?).let { _x -> _x is Long || _x is Int || _x is java.math.BigInteger })")
	} else if alTruthy(xarStrEq2(nm, "f64", "float")) {
		return alCat("((", v, " as Any?) is Double)")
	} else if alTruthy(xarStrEq2(nm, "num", "number")) {
		return alCat("((", v, " as Any?).let { _x -> _x is Long || _x is Int || _x is java.math.BigInteger || _x is Double })")
	} else if (alEqual(nm, "str") || alEqual(nm, "string") || alEqual(nm, "slice")) {
		return alCat("((", v, " as Any?) is String)")
	} else if alTruthy(xarStrEq2(nm, "bool", "boolean")) {
		return alCat("((", v, " as Any?).let { _x -> _x == null || _x is Boolean })")
	} else if alEqual(nm, "map") {
		return alCat("((", v, " as Any?) is Map<*, *>)")
	} else if alEqual(nm, "pair") {
		return alCat("((", v, " as Any?) is Pair<*, *>)")
	} else if alEqual(nm, "fn") {
		return alCat("((", v, " as Any?) is Function<*>)")
	} else if (!(pv == nil)) {
		return alCat("((", v, " as Any?) is ", pv, ")")
	} else if (!(nom == nil)) {
		return alCat("((", v, " as Any?) is ", xarKtLookupPascal(alStr(ty), env, stbl, xarKtStblKw(stbl)), ")")
	} else {
		return xarT18Unsupported(alCat("type pattern ", formatSexp(ty0)), "kotlin")
	}
}

// Emit a Kotlin narrowing cast after a successful type guard, widening `Int` to `Long` when needed.
// local
func xarT18StKtAs(ty0 any, v string, env any, stbl any) string {
	ty := xarT18StResolveTy(ty0, env, stbl)
	nm := xarT18StTyName(ty)
	pv := xarT18StPackedVecType(nm, "kotlin")
	nom := xarT18StMonoNominalKey(ty, env, stbl)
	if (alEqual(nm, "i64") || alEqual(nm, "fixnum") || alEqual(nm, "int")) {
		return alCat("((", v, " as Any?).let { _x -> when (_x) { is Long -> _x; is Int -> _x.toLong(); else -> _x as Long } })")
	} else if alTruthy(xarStrEq2(nm, "f64", "float")) {
		return alCat("((", v, " as Any?) as Double)")
	} else if (alEqual(nm, "str") || alEqual(nm, "string") || alEqual(nm, "slice")) {
		return alCat("((", v, " as Any?) as String)")
	} else if alTruthy(xarStrEq2(nm, "bool", "boolean")) {
		return alCat("((", v, " as Any?).let { _x -> (_x as? Boolean) ?: false })")
	} else if (alEqual(nm, "map") || alTruthy(xarT15RecordP(ty))) {
		return alCat("((", v, " as Any?) as Map<Any?, Any?>)")
	} else if (alEqual(nm, "num") || alEqual(nm, "number") || alEqual(nm, "any") || alEqual(nm, "val")) {
		return alCat("(", v, " as Any?)")
	} else if alEqual(nm, "nil") {
		return "null"
	} else if alEqual(nm, "pair") {
		return alCat("((", v, " as Any?) as Pair<Any?, Any?>)")
	} else if (!(pv == nil)) {
		return alCat("((", v, " as Any?) as ", pv, ")")
	} else if (!(nom == nil)) {
		return alCat("((", v, " as Any?) as ", xarKtLookupPascal(alStr(ty), env, stbl, xarKtStblKw(stbl)), ")")
	} else {
		return xarT18Unsupported(alCat("type narrow ", formatSexp(ty0)), "kotlin")
	}
}

// Dispatch all Wave-T18 internal markers for Kotlin.
// local
func xarT18StKtExpr(expr any, env any, stbl any) string {
	h := alHead(expr)
	if alEq(h, alSym("__xar_t18_failure")) {
		return "error(\"Match failure\")"
	} else if alEq(h, alSym("__xar_t18_kind")) {
		return xarT18StKtKind(
			alHead(alTail(expr)),
			xarT18RenderOperand(nth(2, expr), env, stbl, "kotlin"),
			env,
			stbl,
		)
	} else if alEq(h, alSym("__xar_t18_as")) {
		return xarT18StKtAs(
			alHead(alTail(expr)),
			xarT18RenderOperand(nth(2, expr), env, stbl, "kotlin"),
			env,
			stbl,
		)
	} else if alEq(h, alSym("__xar_t18_sym_kind")) {
		v := xarT18RenderOperand(alHead(alTail(expr)), env, stbl, "kotlin")
		return alCat("((", v, " as Any?).let { _x -> _x is String || _x == true })")
	} else if alEq(h, alSym("__xar_t18_sym_as")) {
		v := xarT18RenderOperand(alHead(alTail(expr)), env, stbl, "kotlin")
		return alCat("((", v, " as Any?).let { _x -> when (_x) { is String -> _x; true -> \"t\"; else -> _x as String } })")
	} else if alEq(h, alSym("__xar_t18_map_has")) {
		m := xarT18RenderOperand(alHead(alTail(expr)), env, stbl, "kotlin")
		k := xarT18RenderOperand(nth(2, expr), env, stbl, "kotlin")
		return alCat("((", m, " as Any?).let { _m -> _m is Map<*, *> && _m.containsKey(", k, ") })")
	} else if alEq(h, alSym("__xar_t18_map_get")) {
		m := xarT18RenderOperand(alHead(alTail(expr)), env, stbl, "kotlin")
		k := xarT18RenderOperand(nth(2, expr), env, stbl, "kotlin")
		return alCat("((", m, " as Any?).let { _m -> if (_m is Map<*, *>) _m[", k, "] else null })")
	} else if alEq(h, alSym("__xar_t18_map_size")) {
		m := xarT18RenderOperand(alHead(alTail(expr)), env, stbl, "kotlin")
		return alCat("((", m, " as Any?).let { _m -> if (_m is Map<*, *>) _m.size.toLong() else -1L })")
	} else {
		return xarT18Unsupported(alCat("marker ", formatSexp(h)), "kotlin")
	}
}

// True when every alternative of a flattened `(or ...)` union resolves to a structural record.
// local
func xarT18StRsAllRecordsP(ms any, env any, stbl any) bool {
	if (ms == nil) {
		return true
	} else if alTruthy(xarT15RecordP(xarT18StResolveTy(alHead(ms), env, stbl))) {
		return xarT18StRsAllRecordsP(alTail(ms), env, stbl)
	} else {
		return nil
	}
}

// Infer the raw Alien type of an operand expression in Rust, looking through T18 internal wrappers.
// local
func xarT18StRsInferOp(opExpr any, env any, stbl any) any {
	if (pairp(opExpr) && alEq(alHead(opExpr), alSym("__xar_t18_nonnil"))) {
		raw := xarT18StRsInferOp(alHead(alTail(opExpr)), env, stbl)
		cls := xarT18StRsClassify(raw, env, stbl)
		if alEq(alAt(cls, 0), alSym("opt")) {
			return alAt(cls, 1)
		} else {
			return raw
		}
	} else if (pairp(opExpr) && alEq(alHead(opExpr), alSym("__xar_t18_as"))) {
		return alHead(alTail(opExpr))
	} else if (pairp(opExpr) &&
		(alEq(alHead(opExpr), alSym("__xar_t18_map_get")) ||
			alEq(alHead(opExpr), alSym("__xar_t18_map_get_req")))) {
		mc0 := xarT18StRsClassify(xarT18StRsInferOp(alHead(alTail(opExpr)), env, stbl), env, stbl)
		mc := func() any { if alEq(alAt(mc0, 0), alSym("opt")) { return xarT18StRsClassify(alAt(mc0, 1), env, stbl) }; return mc0 }()
		vty := alAt(mc, 1)
		if (!(alEq(alAt(mc, 0), alSym("hmap")))) {
			return alSym("any")
		} else if (alEq(alHead(opExpr), alSym("__xar_t18_map_get_req")) ||
			alTruthy(xarTyOptP(xarCanonOrNilTy(vty)))) {
			return vty
		} else {
			return []any{alSym("?"), vty}
		}
	} else {
		return xarInferArgTy(opExpr, stbl)
	}
}

// Classify a resolved Alien type into `(vec tag detail)` describing its concrete Rust representation.
// local
func xarT18StRsClassify(rawTy any, env any, stbl any) []any {
	ty := xarCanonOrNilTy(xarT18StResolveTy(rawTy, env, stbl))
	if (ty == nil) {
		return []any{alSym("dyn"), nil}
	} else if alTruthy(xarT15RecordP(ty)) {
		return []any{alSym("umap"), nil}
	} else if symbolp(ty) {
		nm := xarT18StTyName(ty)
		nom := xarT18StMonoNominalKey(ty, env, stbl)
		if alTruthy(xarStrEq2(nm, "i64", "fixnum")) {
			return []any{alSym("i64"), nil}
		} else if alEqual(nm, "int") {
			return []any{alSym("int"), nil}
		} else if alTruthy(xarStrEq2(nm, "f64", "float")) {
			return []any{alSym("f64"), nil}
		} else if alTruthy(xarStrEq2(nm, "num", "number")) {
			return []any{alSym("num"), nil}
		} else if alTruthy(xarStrEq2(nm, "bool", "boolean")) {
			return []any{alSym("bool"), nil}
		} else if (alEqual(nm, "str") || alEqual(nm, "string") || alEqual(nm, "slice")) {
			return []any{alSym("str"), nil}
		} else if alTruthy(xarStrEq2(nm, "sym", "symbol")) {
			return []any{alSym("sym"), nil}
		} else if alEqual(nm, "map") {
			return []any{alSym("umap"), nil}
		} else if (!(xarT18StPackedVecType(nm, "rust") == nil)) {
			return []any{alSym("pvec"), nm}
		} else if (!(nom == nil)) {
			return []any{alSym("nom"), nom}
		} else {
			return []any{alSym("dyn"), nil}
		}
	} else if (pairp(ty) && symbolp(alHead(ty))) {
		_, hn := xarStripBang(stringDowncase(alStr(alHead(ty))))
		if (alEqual(hn, "?") && pairp(alTail(ty))) {
			return []any{alSym("opt"), alHead(alTail(ty))}
		} else if alEqual(hn, "map") {
			vt := func() any { if (pairp(alTail(ty)) && pairp(alTail(alTail(ty)))) { return nth(2, ty) }; return alSym("any") }()
			vc := xarT18StRsClassify(vt, env, stbl)
			if alEq(alAt(vc, 0), alSym("dyn")) {
				return []any{alSym("umap"), nil}
			} else {
				return []any{alSym("hmap"), vt}
			}
		} else if (alEqual(hn, "or") &&
			pairp(alTail(ty)) &&
			alTruthy(xarT18StRsAllRecordsP(xarFlattenOrArgs(alTail(ty)), env, stbl))) {
			return []any{alSym("umap"), nil}
		} else {
			return []any{alSym("dyn"), nil}
		}
	} else {
		return []any{alSym("dyn"), nil}
	}
}

// True when `ty` names a concrete Rust-decidable kind (used to return `false` on disjoint concrete values).
// local
func xarT18StRsKnownKindP(nm string, ty any, env any, stbl any) bool {
	return (alEqual(nm, "nil") ||
		alTruthy(xarStrEq2(nm, "i64", "fixnum")) ||
		alEqual(nm, "int") ||
		alTruthy(xarStrEq2(nm, "f64", "float")) ||
		alTruthy(xarStrEq2(nm, "num", "number")) ||
		alTruthy(xarStrEq2(nm, "bool", "boolean")) ||
		alEqual(nm, "str") ||
		alEqual(nm, "string") ||
		alEqual(nm, "slice") ||
		alTruthy(xarStrEq2(nm, "sym", "symbol")) ||
		alEqual(nm, "map") ||
		(!(xarT18StPackedVecType(nm, "rust") == nil)) ||
		(!(xarT18StMonoNominalKey(ty, env, stbl) == nil)))
}

// Emit a Rust kind test on a known non-`Option` concrete type, failing closed on unknown kinds.
// local
func xarT18StRsKindConcrete(cls []any, ty0 any, ty any, nm string, v string, env any, stbl any) string {
	tag := alAt(cls, 0)
	det := alAt(cls, 1)
	nname := xarT11NumName(stbl)
	nom := xarT18StMonoNominalKey(ty, env, stbl)
	if (!(alTruthy(xarT18StRsKnownKindP(nm, ty, env, stbl)))) {
		return xarT18Unsupported(alCat("type pattern ", formatSexp(ty0)), "rust")
	} else if alEq(tag, alSym("i64")) {
		if alTruthy(xarStrEq2(nm, "i64", "fixnum")) {
			return alCat("((", v, ") >= -(1_i64 << 60) && (", v, ") < (1_i64 << 60))")
		} else if (alEqual(nm, "int") || alTruthy(xarStrEq2(nm, "num", "number"))) {
			return "true"
		} else {
			return "false"
		}
	} else if alEq(tag, alSym("int")) {
		if alTruthy(xarStrEq2(nm, "i64", "fixnum")) {
			return alCat("((", v, ") >= -(1_i128 << 60) && (", v, ") < (1_i128 << 60))")
		} else if (alEqual(nm, "int") || alTruthy(xarStrEq2(nm, "num", "number"))) {
			return "true"
		} else {
			return "false"
		}
	} else if alEq(tag, alSym("num")) {
		if alTruthy(xarStrEq2(nm, "i64", "fixnum")) {
			return alCat("matches!(", v, ", ", nname, "::Int(__n) if __n >= -(1_i128 << 60) && __n < (1_i128 << 60))")
		} else if alEqual(nm, "int") {
			return alCat("matches!(", v, ", ", nname, "::Int(_))")
		} else if alTruthy(xarStrEq2(nm, "f64", "float")) {
			return alCat("matches!(", v, ", ", nname, "::F64(_))")
		} else if alTruthy(xarStrEq2(nm, "num", "number")) {
			return "true"
		} else {
			return "false"
		}
	} else if alEq(tag, alSym("f64")) {
		if (alTruthy(xarStrEq2(nm, "f64", "float")) || alTruthy(xarStrEq2(nm, "num", "number"))) {
			return "true"
		} else {
			return "false"
		}
	} else if alEq(tag, alSym("bool")) {
		if alEqual(nm, "nil") {
			return alCat("(!(", v, "))")
		} else if alTruthy(xarStrEq2(nm, "bool", "boolean")) {
			return "true"
		} else if alTruthy(xarStrEq2(nm, "sym", "symbol")) {
			return alCat("(", v, ")")
		} else {
			return "false"
		}
	} else if alEq(tag, alSym("str")) {
		if (alEqual(nm, "str") || alEqual(nm, "string") || alEqual(nm, "slice")) {
			return "true"
		} else {
			return "false"
		}
	} else if alEq(tag, alSym("sym")) {
		if alTruthy(xarStrEq2(nm, "sym", "symbol")) {
			return "true"
		} else {
			return "false"
		}
	} else if (alEq(tag, alSym("hmap")) || alEq(tag, alSym("umap"))) {
		if alEqual(nm, "map") {
			return "true"
		} else {
			return "false"
		}
	} else if alEq(tag, alSym("pvec")) {
		if alEqual(det, nm) {
			return "true"
		} else {
			return "false"
		}
	} else if alEq(tag, alSym("nom")) {
		if ((!(nom == nil)) && alEqual(det, nom)) {
			return "true"
		} else {
			return "false"
		}
	} else {
		return xarT18Unsupported(alCat("type pattern ", formatSexp(ty0)), "rust")
	}
}

// Emit a Rust view-mode kind predicate on a universal value (matching `xa_render_py_js_ts_rust_expr` predicates).
// local
func xarT18StRsKindDyn(nm string, v string) string {
	if alEqual(nm, "nil") {
		return alCat("(", v, ").is_none()")
	} else if alEqual(nm, "map") {
		return alCat("mapp(", v, ")")
	} else if alTruthy(xarStrEq2(nm, "i64", "fixnum")) {
		return alCat("fixnump(", v, ")")
	} else if alEqual(nm, "int") {
		return alCat("intp(", v, ")")
	} else if alTruthy(xarStrEq2(nm, "f64", "float")) {
		return alCat("f64p(", v, ")")
	} else if alTruthy(xarStrEq2(nm, "num", "number")) {
		return alCat("numberp(", v, ")")
	} else if alTruthy(xarStrEq2(nm, "bool", "boolean")) {
		return alCat("boolp(", v, ")")
	} else if (alEqual(nm, "str") || alEqual(nm, "string") || alEqual(nm, "slice")) {
		return alCat("stringp(", v, ")")
	} else if alTruthy(xarStrEq2(nm, "sym", "symbol")) {
		return alCat("symbolp(", v, ")")
	} else if alEqual(nm, "vec") {
		return alCat("vecp(", v, ")")
	} else if alEqual(nm, "list") {
		return alCat("listp(", v, ")")
	} else {
		return alCat("al_is_", xarSanitizeIdent(nm, "rust", map[any]any{}), "(", v, ")")
	}
}

// Emit a Rust kind test on `Option<Inner>`, preserving fix61, strict bool, and `Some(false)` nil.
// local
func xarT18StRsKindOpt(innerTy any, ty0 any, ty any, nm string, v string, env any, stbl any) string {
	ic := xarT18StRsClassify(innerTy, env, stbl)
	itag := alAt(ic, 0)
	idet := alAt(ic, 1)
	nname := xarT11NumName(stbl)
	nom := xarT18StMonoNominalKey(ty, env, stbl)
	if alEq(itag, alSym("dyn")) {
		if alEqual(nm, "nil") {
			return alCat("(", v, ").is_none()")
		} else {
			return alCat("(", v, ").as_ref().map_or(false, |__v| ", xarT18StRsKindDyn(nm, "__v"), ")")
		}
	} else if (!(alTruthy(xarT18StRsKnownKindP(nm, ty, env, stbl)))) {
		return xarT18Unsupported(alCat("type pattern ", formatSexp(ty0)), "rust")
	} else if alEqual(nm, "nil") {
		if alEq(itag, alSym("bool")) {
			return alCat("(", v, ").map_or(true, |__b| !__b)")
		} else {
			return alCat("(", v, ").is_none()")
		}
	} else if alTruthy(xarStrEq2(nm, "bool", "boolean")) {
		if alEq(itag, alSym("bool")) {
			return "true"
		} else {
			return alCat("(", v, ").is_none()")
		}
	} else if alEq(itag, alSym("i64")) {
		if alTruthy(xarStrEq2(nm, "i64", "fixnum")) {
			return alCat("(", v, ").map_or(false, |__n| __n >= -(1_i64 << 60) && __n < (1_i64 << 60))")
		} else if (alEqual(nm, "int") || alTruthy(xarStrEq2(nm, "num", "number"))) {
			return alCat("(", v, ").is_some()")
		} else {
			return "false"
		}
	} else if alEq(itag, alSym("int")) {
		if alTruthy(xarStrEq2(nm, "i64", "fixnum")) {
			return alCat("(", v, ").map_or(false, |__n| __n >= -(1_i128 << 60) && __n < (1_i128 << 60))")
		} else if (alEqual(nm, "int") || alTruthy(xarStrEq2(nm, "num", "number"))) {
			return alCat("(", v, ").is_some()")
		} else {
			return "false"
		}
	} else if alEq(itag, alSym("num")) {
		if alTruthy(xarStrEq2(nm, "i64", "fixnum")) {
			return alCat("(", v, ").as_ref().map_or(false, |__v| matches!(__v, ", nname, "::Int(__n) if *__n >= -(1_i128 << 60) && *__n < (1_i128 << 60)))")
		} else if alEqual(nm, "int") {
			return alCat("(", v, ").as_ref().map_or(false, |__v| matches!(__v, ", nname, "::Int(_)))")
		} else if alTruthy(xarStrEq2(nm, "f64", "float")) {
			return alCat("(", v, ").as_ref().map_or(false, |__v| matches!(__v, ", nname, "::F64(_)))")
		} else if alTruthy(xarStrEq2(nm, "num", "number")) {
			return alCat("(", v, ").is_some()")
		} else {
			return "false"
		}
	} else if alEq(itag, alSym("bool")) {
		if alTruthy(xarStrEq2(nm, "sym", "symbol")) {
			return alCat("(", v, ").unwrap_or(false)")
		} else {
			return "false"
		}
	} else if alEq(itag, alSym("f64")) {
		if (alTruthy(xarStrEq2(nm, "f64", "float")) || alTruthy(xarStrEq2(nm, "num", "number"))) {
			return alCat("(", v, ").is_some()")
		} else {
			return "false"
		}
	} else if alEq(itag, alSym("str")) {
		if (alEqual(nm, "str") || alEqual(nm, "string") || alEqual(nm, "slice")) {
			return alCat("(", v, ").is_some()")
		} else {
			return "false"
		}
	} else if alEq(itag, alSym("sym")) {
		if alTruthy(xarStrEq2(nm, "sym", "symbol")) {
			return alCat("(", v, ").is_some()")
		} else {
			return "false"
		}
	} else if (alEq(itag, alSym("hmap")) || alEq(itag, alSym("umap"))) {
		if alEqual(nm, "map") {
			return alCat("(", v, ").is_some()")
		} else {
			return "false"
		}
	} else if alEq(itag, alSym("pvec")) {
		if alEqual(idet, nm) {
			return alCat("(", v, ").is_some()")
		} else {
			return "false"
		}
	} else if alEq(itag, alSym("nom")) {
		if ((!(nom == nil)) && alEqual(idet, nom)) {
			return alCat("(", v, ").is_some()")
		} else {
			return "false"
		}
	} else {
		return xarT18Unsupported(alCat("type pattern ", formatSexp(ty0)), "rust")
	}
}

// Emit a Rust narrowing expression for `Option<Inner>` without moving out of a reused scrutinee.
// local
func xarT18StRsAsOpt(innerTy any, ty0 any, ty any, nm string, v string, env any, stbl any) string {
	ic := xarT18StRsClassify(innerTy, env, stbl)
	itag := alAt(ic, 0)
	idet := alAt(ic, 1)
	nname := xarT11NumName(stbl)
	nom := xarT18StMonoNominalKey(ty, env, stbl)
	if (alEq(itag, alSym("i64")) && alTruthy(xarStrEq2(nm, "i64", "fixnum"))) {
		return alCat("((", v, ").as_ref().unwrap().clone())")
	} else if (alEq(itag, alSym("i64")) && alEqual(nm, "int")) {
		return alCat("(*((", v, ").as_ref().unwrap()) as i128)")
	} else if (alEq(itag, alSym("int")) && alTruthy(xarStrEq2(nm, "i64", "fixnum"))) {
		return alCat("(*((", v, ").as_ref().unwrap()) as i64)")
	} else if (alEq(itag, alSym("int")) && alEqual(nm, "int")) {
		return alCat("((", v, ").as_ref().unwrap().clone())")
	} else if (alEq(itag, alSym("num")) && alTruthy(xarStrEq2(nm, "i64", "fixnum"))) {
		return alCat("(match (", v, ").as_ref().unwrap() { ", nname, "::Int(__n) => *__n as i64, _ => panic!(\"Match narrow failed\") })")
	} else if (alEq(itag, alSym("num")) && alEqual(nm, "int")) {
		return alCat("(match (", v, ").as_ref().unwrap() { ", nname, "::Int(__n) => *__n, _ => panic!(\"Match narrow failed\") })")
	} else if (alEq(itag, alSym("num")) && alTruthy(xarStrEq2(nm, "f64", "float"))) {
		return alCat("(match (", v, ").as_ref().unwrap() { ", nname, "::F64(__f) => *__f, _ => panic!(\"Match narrow failed\") })")
	} else if (alEq(itag, alSym("bool")) && alTruthy(xarStrEq2(nm, "bool", "boolean"))) {
		return alCat("((", v, ").unwrap_or(false))")
	} else if ((alEq(itag, alSym("f64")) && alTruthy(xarStrEq2(nm, "f64", "float"))) ||
		(alEq(itag, alSym("str")) &&
			(alEqual(nm, "str") || alEqual(nm, "string") || alEqual(nm, "slice"))) ||
		(alEq(itag, alSym("sym")) && alTruthy(xarStrEq2(nm, "sym", "symbol"))) ||
		((alEq(itag, alSym("hmap")) || alEq(itag, alSym("umap"))) &&
			(alEqual(nm, "map") || alTruthy(xarT15RecordP(ty)))) ||
		(alEq(itag, alSym("pvec")) && alEqual(idet, nm)) ||
		(alEq(itag, alSym("nom")) && (!(nom == nil)) && alEqual(idet, nom))) {
		return alCat("((", v, ").as_ref().unwrap().clone())")
	} else {
		return xarT18Unsupported(alCat("type narrow ", formatSexp(ty0), " on optional"), "rust")
	}
}

// Emit a Rust narrowing expression on a statically known concrete value, failing closed on `Val`.
// local
func xarT18StRsAs(ty0 any, opExpr any, v string, env any, stbl any) string {
	ty := xarT18StResolveTy(ty0, env, stbl)
	nm := xarT18StTyName(ty)
	cls := xarT18StRsClassify(xarT18StRsInferOp(opExpr, env, stbl), env, stbl)
	tag := alAt(cls, 0)
	det := alAt(cls, 1)
	nname := xarT11NumName(stbl)
	nom := xarT18StMonoNominalKey(ty, env, stbl)
	if alEq(tag, alSym("opt")) {
		return xarT18StRsAsOpt(det, ty0, ty, nm, v, env, stbl)
	} else if alEq(tag, alSym("dyn")) {
		return alCat("((", v, ").clone())")
	} else if (alEq(tag, alSym("i64")) && alTruthy(xarStrEq2(nm, "i64", "fixnum"))) {
		return v
	} else if (alEq(tag, alSym("i64")) && alEqual(nm, "int")) {
		return alCat("((", v, ") as i128)")
	} else if (alEq(tag, alSym("int")) && alTruthy(xarStrEq2(nm, "i64", "fixnum"))) {
		return alCat("((", v, ") as i64)")
	} else if (alEq(tag, alSym("int")) && alEqual(nm, "int")) {
		return v
	} else if (alEq(tag, alSym("num")) && alTruthy(xarStrEq2(nm, "i64", "fixnum"))) {
		return alCat("(match (", v, ") { ", nname, "::Int(__n) => __n as i64, _ => panic!(\"Match narrow failed\") })")
	} else if (alEq(tag, alSym("num")) && alEqual(nm, "int")) {
		return alCat("(match (", v, ") { ", nname, "::Int(__n) => __n, _ => panic!(\"Match narrow failed\") })")
	} else if (alEq(tag, alSym("num")) && alTruthy(xarStrEq2(nm, "f64", "float"))) {
		return alCat("(match (", v, ") { ", nname, "::F64(__f) => __f, _ => panic!(\"Match narrow failed\") })")
	} else if (alEq(tag, alSym("num")) && alTruthy(xarStrEq2(nm, "num", "number"))) {
		return v
	} else if ((alEq(tag, alSym("f64")) && alTruthy(xarStrEq2(nm, "f64", "float"))) ||
		(alEq(tag, alSym("bool")) && alTruthy(xarStrEq2(nm, "bool", "boolean")))) {
		return v
	} else if ((alEq(tag, alSym("str")) &&
			(alEqual(nm, "str") || alEqual(nm, "string") || alEqual(nm, "slice"))) ||
		(alEq(tag, alSym("sym")) && alTruthy(xarStrEq2(nm, "sym", "symbol"))) ||
		((alEq(tag, alSym("hmap")) || alEq(tag, alSym("umap"))) &&
			(alEqual(nm, "map") || alTruthy(xarT15RecordP(ty)))) ||
		(alEq(tag, alSym("pvec")) && alEqual(det, nm)) ||
		(alEq(tag, alSym("nom")) && (!(nom == nil)) && alEqual(det, nom))) {
		return alCat("((", v, ").clone())")
	} else {
		return xarT18Unsupported(alCat("type narrow ", formatSexp(ty0)), "rust")
	}
}

// Dispatch all Wave-T18 internal markers for Rust, failing closed on ambient `Val`/`AlienVal`.
// local
func xarT18StRsExpr(expr any, env any, stbl any) string {
	h := alHead(expr)
	if alEq(h, alSym("__xar_t18_failure")) {
		return "panic!(\"Match failure\")"
	} else if alEq(h, alSym("__xar_t18_kind")) {
		ty0 := alHead(alTail(expr))
		ty := xarT18StResolveTy(ty0, env, stbl)
		nm := xarT18StTyName(ty)
		op := nth(2, expr)
		v := xarT18RenderOperand(op, env, stbl, "rust")
		cls := xarT18StRsClassify(xarT18StRsInferOp(op, env, stbl), env, stbl)
		if alEq(alAt(cls, 0), alSym("opt")) {
			return xarT18StRsKindOpt(alAt(cls, 1), ty0, ty, nm, v, env, stbl)
		} else if alEq(alAt(cls, 0), alSym("dyn")) {
			return xarT18StRsKindDyn(nm, v)
		} else {
			return xarT18StRsKindConcrete(cls, ty0, ty, nm, v, env, stbl)
		}
	} else if alEq(h, alSym("__xar_t18_as")) {
		return xarT18StRsAs(
			alHead(alTail(expr)),
			nth(2, expr),
			xarT18RenderOperand(nth(2, expr), env, stbl, "rust"),
			env,
			stbl,
		)
	} else if (alEq(h, alSym("__xar_t18_map_has")) ||
		alEq(h, alSym("__xar_t18_map_get")) ||
		alEq(h, alSym("__xar_t18_map_get_req")) ||
		alEq(h, alSym("__xar_t18_map_size"))) {
		mOp := alHead(alTail(expr))
		ms := xarT18RenderOperand(mOp, env, stbl, "rust")
		mc := xarT18StRsClassify(xarT18StRsInferOp(mOp, env, stbl), env, stbl)
		tag := alAt(mc, 0)
		inner := func() any { if alEq(tag, alSym("opt")) { return xarT18StRsClassify(alAt(mc, 1), env, stbl) }; return mc }()
		optHmap := (alEq(tag, alSym("opt")) &&
			(alEq(alAt(inner, 0), alSym("hmap")) ||
				alEq(alAt(inner, 0), alSym("umap")) ||
				alEq(alAt(inner, 0), alSym("dyn"))))
		valOpt := alAnd(
			alEq(alAt(inner, 0), alSym("hmap")),
			func() any {
				return xarTyOptP(xarCanonOrNilTy(alAt(inner, 1)))
			},
		)
		if (!(alEq(tag, alSym("hmap")) ||
			alEq(tag, alSym("umap")) ||
			alEq(tag, alSym("dyn")) ||
			alTruthy(optHmap))) {
			return xarT18Unsupported("record pattern on universal map", "rust")
		} else if alEq(h, alSym("__xar_t18_map_size")) {
			if alTruthy(optHmap) {
				return alCat("(", ms, ").as_ref().map_or(-1_i64, |__m| __m.len() as i64)")
			} else {
				return alCat("(((", ms, ").len()) as i64)")
			}
		} else {
			ks := xarT18RenderOperand(nth(2, expr), env, stbl, "rust")
			if alEq(h, alSym("__xar_t18_map_has")) {
				if alTruthy(optHmap) {
					return alCat("(", ms, ").as_ref().map_or(false, |__m| __m.contains_key(&(", ks, ")))")
				} else {
					return alCat("((", ms, ").contains_key(&(", ks, ")))")
				}
			} else {
				lookup := func() any { if alTruthy(optHmap) { return alCat("(", ms, ").as_ref().and_then(|__m| __m.get(&(", ks, ")).cloned())") }; return alCat("((", ms, ").get(&(", ks, ")).cloned())") }()
				if alEq(h, alSym("__xar_t18_map_get_req")) {
					return alCat(lookup, ".expect(\"record key present\")")
				} else if alTruthy(valOpt) {
					return alCat(lookup, ".flatten()")
				} else {
					return lookup
				}
			}
		}
	} else {
		return xarT18Unsupported(alCat("marker ", formatSexp(h)), "rust")
	}
}

// Render a Wave-T18 internal marker expression for Rust, Go, C++20, Swift, or Kotlin.
func xarT18StaticExpr(expr any, env any, stbl any, lang string) string {
	if alEqual(lang, "go") {
		return xarT18StGoExpr(expr, env, stbl)
	} else if alEqual(lang, "cpp") {
		return xarT18StCppExpr(expr, env, stbl)
	} else if alEqual(lang, "swift") {
		return xarT18StSwExpr(expr, env, stbl)
	} else if alEqual(lang, "kotlin") {
		return xarT18StKtExpr(expr, env, stbl)
	} else if alEqual(lang, "rust") {
		return xarT18StRsExpr(expr, env, stbl)
	} else {
		return xarT18Unsupported(alCat("marker ", formatSexp(alHead(expr))), lang)
	}
}

