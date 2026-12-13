// [Alien pure view (go) | 114 fns, 0 structs | 10 effectful]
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
func alValues(xs ...any) []any { return xs }

// Unique sentinel marking pending Phase 2 record defaults inside a Phase 1 lenv prefix.
func xaeT18DfltTag() any {
	return nil
}

// True when `pat` is a `(record ...)` pattern form.
func xaeT18RecPatP(pat any) bool {
	return (pairp(pat) &&
		symbolp(alHead(pat)) &&
		(!(alHead(pat) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(pat))), "record"))
}

// True when `pat` is a `(: ...)` type pattern form.
func xaeT18TyPatP(pat any) bool {
	return (pairp(pat) &&
		symbolp(alHead(pat)) &&
		(!(alHead(pat) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(pat))), ":"))
}

// True when `x` is a valid non-nil, non-t, non-`_`, non-keyword variable symbol for binding forms.
func xaeT18ValidVarSymP(x any) bool {
	if ((x == nil) || alEq(x, true) || (!symbolp(x))) {
		return nil
	} else {
		s := stringDowncase(alStr(x))
		return ((!(alEqual(s, "nil"))) &&
			(!(alEqual(s, "t"))) &&
			(!(alEqual(s, "_"))) &&
			(!alTruthy(xaeT15KwSymP(s))))
	}
}

// True when `x` is the symbol `t` or `nil` (returns "t", "nil", or nil).
// local
func xaeT18BoolLitName(x any) any {
	if (x == nil) {
		return "nil"
	} else if alEq(x, true) {
		return "t"
	} else if symbolp(x) {
		s := stringDowncase(alStr(x))
		if alEqual(s, "nil") {
			return "nil"
		} else if alEqual(s, "t") {
			return "t"
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Validates the binder slot of `(:k :opt x dflt)`, rejecting t/nil (pun diagnostic) and refutable patterns.
// local
func xaeT18ChkDfltBinder(fp any, k any, x any, allowAdt any, dvarP any) bool {
	bl := xaeT18BoolLitName(x)
	if (!(bl == nil)) {
		return xaeRaise(alCat("Match error: record pattern pun ", xaeFormatSexp(fp), " cannot bind ", bl, "; write (", xaeFormatSexp(k), " name)"))
	} else if (!symbolp(x)) {
		return xaeRaise(alCat("Match error: record pattern default for ", xaeFormatSexp(k), " needs a binder or _ (a refutable pattern cannot follow a default)"))
	} else if alTruthy(func() any {
		low := stringDowncase(alStr(x))
		return alAnd((!(alEqual(low, "_"))), func() any { return dvarP(low) })
	}()) {
		return xaeRaise(alCat("Match error: record pattern default for ", stringDowncase(alStr(k)), " needs a binder or _ (a variant is not a binder)"))
	} else {
		return true
	}
}

// Raises the canonical malformed record field pattern diagnostic for `fp`.
// local
func xaeT18BadFpat(fp any) any {
	return xaeRaise(alCat("Match error: malformed record field pattern ", xaeFormatSexp(fp), ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"))
}

// True when `x` is the keyword symbol `:opt` (case-insensitive).
// local
func xaeT18OptKwP(x any) bool {
	return (symbolp(x) && (!(x == nil)) && alEqual(stringDowncase(alStr(x)), ":opt"))
}

// Parses one record field pattern into `#(klow ksym mode subpat dflt fp)` with exact Section 6 diagnostics.
// local
func xaeT18ParseFpat(fp any, seen any, inOr bool, allowAdt bool, dvarP any) any {
	n := func() any { if pairp(fp) { return xaeProperListLenLoop(fp, 0) }; return -1 }()
	if ((n < 1) || (n > 4)) {
		return xaeT18BadFpat(fp)
	} else {
		k := alHead(fp)
		klow := func() any { if (symbolp(k) && (!(k == nil))) { return stringDowncase(alStr(k)) }; return "" }()
		if (!alTruthy(xaeT15KwSymP(klow))) {
			return xaeRaise(alCat("Match error: record pattern key must be a keyword symbol, got ", xaeFormatSexp(k)))
		} else if alHas(seen, klow) {
			return xaeRaise(alCat("Match error: duplicate record pattern key ", xaeFormatSexp(k)))
		} else if (n == 1) {
			ks := alStr(k)
			bstr := alSub(ks, 1, alLen(ks))
			blow := stringDowncase(bstr)
			if (alEqual(blow, "t") || alEqual(blow, "nil")) {
				return xaeRaise(alCat("Match error: record pattern pun ", xaeFormatSexp(fp), " cannot bind ", blow, "; write (", xaeFormatSexp(k), " name)"))
			} else if ((!(alEqual(blow, "_"))) && alTruthy(dvarP(blow))) {
				return xaeRaise(alCat("Match error: record pattern pun (", klow, ") names a variant; write (", klow, " name)"))
			} else {
				return []any{klow, alSym(klow), alSym("pun"), alSym(bstr), nil, fp}
			}
		} else if (n == 2) {
			if alTruthy(xaeT18OptKwP(alHead(alTail(fp)))) {
				return xaeT18BadFpat(fp)
			} else {
				return []any{klow, alSym(klow), alSym("req"), alHead(alTail(fp)), nil, fp}
			}
		} else if (n == 3) {
			if (!alTruthy(xaeT18OptKwP(alHead(alTail(fp))))) {
				return xaeT18BadFpat(fp)
			} else {
				return []any{klow, alSym(klow), alSym("opt"), nth(2, fp), nil, fp}
			}
		} else {
			if (!alTruthy(xaeT18OptKwP(alHead(alTail(fp))))) {
				return xaeT18BadFpat(fp)
			} else if alTruthy(inOr) {
				return xaeRaise("Match error: record pattern defaults are not allowed inside an or pattern")
			} else {
				xaeT18ChkDfltBinder(fp, k, nth(2, fp), allowAdt, dvarP)
				return []any{klow, alSym(klow), alSym("dflt"), nth(2, fp), nth(3, fp), fp}
			}
		}
	}
}

// Walks `(cdr pat)` of a `(record ...)` pattern into `#(closed fields)` in written order.
// local
func xaeT18ParseRecLoop(xs any, seen any, acc any, inOr bool, allowAdt bool, dvarP any) any {
	if (xs == nil) {
		return []any{true, reverse(acc)}
	} else {
		el := alHead(xs)
		rest := alTail(xs)
		if (symbolp(el) && (!(el == nil)) && alEqual(stringDowncase(alStr(el)), "&open")) {
			if (rest == nil) {
				return []any{nil, reverse(acc)}
			} else {
				return xaeRaise("Match error: &open must end a record pattern")
			}
		} else {
			fld := xaeT18ParseFpat(el, seen, inOr, allowAdt, dvarP)
			return xaeT18ParseRecLoop(
				rest,
				alPut(seen, alAt(fld, 0), true),
				alCons(fld, acc),
				inOr,
				allowAdt,
				dvarP,
			)
		}
	}
}

// Validates and parses `(record fpat ... [&open])` into `#(closed fields)`.
func xaeT18ParseRecPat(pat any, inOr bool, allowAdt bool, dvarP any) any {
	if (!alTruthy(xaeProperListP(alTail(pat)))) {
		return xaeRaise("match: invalid pattern list")
	} else {
		return xaeT18ParseRecLoop(alTail(pat), map[any]any{}, nil, inOr, allowAdt, dvarP)
	}
}

// Validates and parses `(: p T)` into `(p . T)`, raising the exact Section 6 diagnostic if malformed.
func xaeT18ParseTyPat(pat any) any {
	if (pairp(pat) &&
		alTruthy(xaeProperListP(alTail(pat))) &&
		(xaeProperListLenLoop(alTail(pat), 0) == 2)) {
		return alCons(alHead(alTail(pat)), nth(2, pat))
	} else {
		return xaeRaise(alCat("Match error: type pattern expects (: pattern type), got ", xaeFormatSexp(pat)))
	}
}

// Extracts the active generic type-parameter map from an evaluator lexical environment, or an empty map.
func xaeT18LenvTpset(lenv any) any {
	hit := xaeLenvFind(alSym("__xa_tscope"), lenv)
	if (pairp(hit) && pairp(alTail(hit))) {
		return alHead(alTail(hit))
	} else {
		return map[any]any{}
	}
}

// Evaluates a builtin leaf type name against `val`, returning `(ok . bool)` or `'unknown` if not a builtin leaf.
// local
func xaeT18LeafTest(s string, val any) any {
	if (alEqual(s, "i64") || alEqual(s, "fixnum")) {
		return alCons(alSym("ok"), alAnd(
			numberp(val),
			func() any {
				return alAnd((!f64p(val)), func() any { return xaeFix61p(val) })
			},
		))
	} else if (alEqual(s, "int") || alEqual(s, "integer")) {
		return alCons(alSym("ok"), (numberp(val) && (!f64p(val))))
	} else if (alEqual(s, "num") || alEqual(s, "number")) {
		return alCons(alSym("ok"), (numberp(val) || f64p(val)))
	} else if (alEqual(s, "f64") || alEqual(s, "float")) {
		return alCons(alSym("ok"), f64p(val))
	} else if (alEqual(s, "str") || alEqual(s, "string")) {
		return alCons(alSym("ok"), stringp(val))
	} else if (alEqual(s, "sym") || alEqual(s, "symbol")) {
		return alCons(alSym("ok"), (symbolp(val) && (!(val == nil))))
	} else if (alEqual(s, "bool") || alEqual(s, "boolean")) {
		return alCons(alSym("ok"), (alEq(val, true) || (val == nil)))
	} else if alEqual(s, "nil") {
		return alCons(alSym("ok"), (val == nil))
	} else if alEqual(s, "any") {
		return alCons(alSym("ok"), true)
	} else if alEqual(s, "list") {
		return alCons(alSym("ok"), ((val == nil) || pairp(val)))
	} else if alEqual(s, "pair") {
		return alCons(alSym("ok"), pairp(val))
	} else if (alEqual(s, "vec") || alEqual(s, "vector") || alEqual(s, "tuple")) {
		return alCons(alSym("ok"), xaeVecp(val))
	} else if alEqual(s, "pvec") {
		return alCons(alSym("ok"), alAnd(xaePlainVecP(val), func() any { return pvecp(val) }))
	} else if alEqual(s, "map") {
		return alCons(alSym("ok"), xaeMapp(val))
	} else if alEqual(s, "strbuf") {
		return alCons(alSym("ok"), strbufp(val))
	} else if alEqual(s, "slice") {
		return alCons(alSym("ok"), slicep(val))
	} else if (alEqual(s, "fn") || alEqual(s, "function")) {
		return alCons(alSym("ok"), alAnd(functionp(val), func() any { return (!alTruthy(xaeFuturep(val))) }))
	} else if alEqual(s, "pid") {
		return alCons(alSym("ok"), pidp(val))
	} else if alEqual(s, "future") {
		return alCons(alSym("ok"), xaeFuturep(val))
	} else if alEqual(s, "i64-vec") {
		return alCons(alSym("ok"), i64Vecp(val))
	} else if alEqual(s, "f64-vec") {
		return alCons(alSym("ok"), f64Vecp(val))
	} else if alEqual(s, "f32-vec") {
		return alCons(alSym("ok"), f32Vecp(val))
	} else if alEqual(s, "i32-vec") {
		return alCons(alSym("ok"), i32Vecp(val))
	} else if alEqual(s, "u8-vec") {
		return alCons(alSym("ok"), u8Vecp(val))
	} else {
		return alSym("unknown")
	}
}

// True when `s` is a testable builtin leaf type name.
// local
func xaeT18BuiltinLeafP(s string) bool {
	return pairp(xaeT18LeafTest(s, nil))
}

// Tests `val` against a nominal struct, newtype, or ADT name in `smap`, returning `(ok . bool)` or `'unknown`.
// local
func xaeT18NominalTest(nm any, val any, smap any) any {
	st := xaeStructLookup(nm, smap)
	if (!(st == nil)) {
		return alCons(alSym("ok"), (!(xaePatternPayload(val, alHead(st), alWrap((alTail(st) + 1)), smap) == nil)))
	} else {
		low := stringDowncase(alStr(nm))
		dt := alGet(smap, alSym(alCat("__dtype:", low)))
		if alTruthy(xaeT21aIsNewtypeP(low, smap)) {
			return alCons(alSym("ok"), xaeT21aTypePatTest(low, val, smap))
		} else if (dt == nil) {
			return alSym("unknown")
		} else {
			return alCons(alSym("ok"), alAnd(
				xaePlainVecP(val),
				func() any {
					return alAnd(
						(alLen(val) >= 1),
						func() any {
							return func() any {
								tg := alAt(val, 0)
								return alAnd(
									numberp(tg),
									func() any {
										return alAnd(
											(!f64p(tg)),
											func() any {
												return alAnd(
													xaeFix61p(tg),
													func() any {
														return ((tg >= alHead(dt)) && (tg < alWrap((alHead(dt) + alTail(dt)))))
													},
												)
											},
										)
									},
								)
							}()
						},
					)
				},
			))
		}
	}
}

// Tests every field of a parsed record type against map value `val` using strict T18 field tests.
// local
func xaeT18RectypeFieldsTest(fields any, val any, smap any, tpset any, presentCnt int64) (any, any) {
	if (fields == nil) {
		return true, presentCnt
	} else {
		f := alHead(fields)
		ksym := alSym(alAt(f, 0))
		optp := alAt(f, 1)
		ft := alAt(f, 2)
		fv := alGet(val, ksym)
		pres := func() any { if alTruthy(fv) { return true }; return alHas(val, ksym) }()
		if ((!alTruthy(optp)) && (!alTruthy(pres))) {
			return nil, 0
		} else if (!alTruthy(pres)) {
			return xaeT18RectypeFieldsTest(alTail(fields), val, smap, tpset, presentCnt)
		} else if (!(alTruthy(xaeT18TypeTestP(ft, fv, smap, tpset)))) {
			return nil, 0
		} else {
			return xaeT18RectypeFieldsTest(alTail(fields), val, smap, tpset, alWrap((presentCnt + 1)))
		}
	}
}

// Tests an `(or T1 ...)` type pattern member list against `val`.
// local
func xaeT18OrTypeTest(ts any, val any, smap any, tpset any) bool {
	if (ts == nil) {
		return nil
	} else if alTruthy(xaeT18TypeTestP(alHead(ts), val, smap, tpset)) {
		return true
	} else {
		return xaeT18OrTypeTest(alTail(ts), val, smap, tpset)
	}
}

// Tests a compound expanded type `(hs ...)` against `val` per Contract Section 3.
// local
func xaeT18CompoundTypeTest(ty any, rawTy any, val any, smap any, tpset any) bool {
	hd := alHead(ty)
	args := alTail(ty)
	hs := stringDowncase(alStr(hd))
	n := xaeProperListLenLoop(args, 0)
	if (n < 0) {
		return xaeRaise(alCat("Match error: type pattern cannot test ", xaeFormatSexp(rawTy)))
	} else if (alEqual(hs, "quote") && (n == 1)) {
		qv := alHead(args)
		if (symbolp(qv) && (!(qv == nil)) && (!(alEq(qv, true))) && (alLen(alStr(qv)) > 0)) {
			return alEq(val, qv)
		} else {
			return xaeRaise(alCat("Type error: invalid quoted type '", xaeFormatSexp(qv), ", expected a symbol literal"))
		}
	} else if (alEqual(hs, "?") && (n == 1)) {
		return ((val == nil) || alTruthy(xaeT18TypeTestP(alHead(args), val, smap, tpset)))
	} else if (alEqual(hs, "or") && (n >= 1)) {
		return xaeT18OrTypeTest(args, val, smap, tpset)
	} else if alTruthy(xaeT15RecordHeadP(hs)) {
		if (!alTruthy(xaeMapp(val))) {
			return nil
		} else {
			rec := xaeT15ParseRecord(ty)
			bv := func() any { if alTruthy(xaeNanMapP(val)) { return xaeNanMapBase(val) }; return val }()
			ok, pcnt := xaeT18RectypeFieldsTest(alAt(rec, 1), bv, smap, tpset, 0)
			return (alTruthy(ok) && ((!(alTruthy(alAt(rec, 0)))) || (xaeMapLenVal(val) == pcnt)))
		}
	} else if (alEqual(hs, "struct") && (n == 1) && symbolp(alHead(args))) {
		return xaeT18TypeTestP(alHead(args), val, smap, tpset)
	} else if (alEqual(hs, "list") && (n == 1)) {
		return ((val == nil) || pairp(val))
	} else if (alEqual(hs, "pair") && (n == 2)) {
		return pairp(val)
	} else if ((alEqual(hs, "vec") || alEqual(hs, "vector")) && ((n == 1) || (n == 2))) {
		return xaeVecp(val)
	} else if (alEqual(hs, "tuple") && (n >= 1)) {
		return xaeVecp(val)
	} else if (alEqual(hs, "pvec") && (n == 1)) {
		return (alTruthy(xaePlainVecP(val)) && alTruthy(pvecp(val)))
	} else if (alEqual(hs, "map") && (n == 2)) {
		return xaeMapp(val)
	} else if ((alEqual(hs, "fn") || alEqual(hs, "function")) && ((n == 2) || (n == 3))) {
		return (alTruthy(functionp(val)) && (!alTruthy(xaeFuturep(val))))
	} else if (alEqual(hs, "pid") && (n == 1)) {
		return pidp(val)
	} else if (alEqual(hs, "future") && (n == 1)) {
		return xaeFuturep(val)
	} else if (alEqual(hs, "i64-vec") && (n == 1)) {
		return i64Vecp(val)
	} else if (alEqual(hs, "f64-vec") && (n == 1)) {
		return f64Vecp(val)
	} else if (alEqual(hs, "f32-vec") && (n == 1)) {
		return f32Vecp(val)
	} else if (alEqual(hs, "i32-vec") && (n == 1)) {
		return i32Vecp(val)
	} else if (alEqual(hs, "u8-vec") && (n == 1)) {
		return u8Vecp(val)
	} else if (alEqual(hs, "dyn") && (n == 1)) {
		sp := xaeT18bTryParseDynSpec(alHead(args))
		return xaeRaise(alCat("Match error: type pattern cannot test (dyn ", func() any { if (sp == nil) { return xaeFormatSexp(alHead(args)) }; return alAt(sp, 0) }(), "); call a trait method instead"))
	} else if alTruthy(xaeT12RefineP(ty, smap, tpset)) {
		return xaeT18TypeTestP(alHead(ty), val, smap, tpset)
	} else {
		nr := xaeT18NominalTest(hd, val, smap)
		if pairp(nr) {
			return alTail(nr)
		} else {
			return xaeRaise(alCat("Match error: type pattern cannot test ", xaeFormatSexp(rawTy)))
		}
	}
}

// Evaluates runtime type test `test(T, val)` for `(: p T)` after expanding type aliases.
func xaeT18TypeTestP(rawTy any, val any, smap any, tpset any) bool {
	ty := xaeExpandType(rawTy, smap, tpset, map[any]any{}, map[any]any{})
	if (ty == nil) {
		return (val == nil)
	} else if symbolp(ty) {
		low := stringDowncase(alStr(ty))
		if alHas(tpset, low) {
			return xaeRaise(alCat("Match error: type pattern cannot test ", xaeFormatSexp(rawTy)))
		} else {
			lr := xaeT18LeafTest(low, val)
			if pairp(lr) {
				return alTail(lr)
			} else {
				nr := xaeT18NominalTest(ty, val, smap)
				if pairp(nr) {
					return alTail(nr)
				} else {
					return xaeRaise(alCat("Match error: type pattern cannot test ", xaeFormatSexp(rawTy)))
				}
			}
		}
	} else if (pairp(ty) && symbolp(alHead(ty)) && (!(alHead(ty) == nil))) {
		return xaeT18CompoundTypeTest(ty, rawTy, val, smap, tpset)
	} else {
		return xaeRaise(alCat("Match error: type pattern cannot test ", xaeFormatSexp(rawTy)))
	}
}

// Validates every field type of a parsed record type using `chk-fn`.
// local
func xaeT18ChkRecFtypes(fields any, chkFn any) bool {
	if (fields == nil) {
		return true
	} else {
		chkFn(alAt(alHead(fields), 2))
		return xaeT18ChkRecFtypes(alTail(fields), chkFn)
	}
}

// Validates every member of a type list using `chk-fn`.
// local
func xaeT18ChkTyList(ts any, chkFn any) bool {
	if (ts == nil) {
		return true
	} else {
		chkFn(alHead(ts))
		return xaeT18ChkTyList(alTail(ts), chkFn)
	}
}

// Validates a compound expanded type is testable, parameterized by nominal-exists predicate and recursive checker.
// local
func xaeT18ChkCompoundTy(ty any, rawTy any, nomP any, refineP any, recChk any) bool {
	hd := alHead(ty)
	args := alTail(ty)
	hs := stringDowncase(alStr(hd))
	n := xaeProperListLenLoop(args, 0)
	if (n < 0) {
		return xaeRaise(alCat("Match error: type pattern cannot test ", xaeFormatSexp(rawTy)))
	} else if (alEqual(hs, "quote") && (n == 1)) {
		qv := alHead(args)
		if (symbolp(qv) && (!(qv == nil)) && (!(alEq(qv, true))) && (alLen(alStr(qv)) > 0)) {
			return true
		} else {
			return xaeRaise(alCat("Type error: invalid quoted type '", xaeFormatSexp(qv), ", expected a symbol literal"))
		}
	} else if (alEqual(hs, "?") && (n == 1)) {
		return recChk(alHead(args))
	} else if (alEqual(hs, "or") && (n >= 1)) {
		return xaeT18ChkTyList(args, recChk)
	} else if alTruthy(xaeT15RecordHeadP(hs)) {
		return xaeT18ChkRecFtypes(alAt(xaeT15ParseRecord(ty), 1), recChk)
	} else if (alEqual(hs, "struct") && (n == 1) && symbolp(alHead(args))) {
		return recChk(alHead(args))
	} else if ((alEqual(hs, "list") && (n == 1)) ||
		(alEqual(hs, "pair") && (n == 2)) ||
		((alEqual(hs, "vec") || alEqual(hs, "vector")) && ((n == 1) || (n == 2))) ||
		(alEqual(hs, "tuple") && (n >= 1)) ||
		(alEqual(hs, "pvec") && (n == 1)) ||
		(alEqual(hs, "map") && (n == 2)) ||
		((alEqual(hs, "fn") || alEqual(hs, "function")) && ((n == 2) || (n == 3))) ||
		(alEqual(hs, "pid") && (n == 1)) ||
		(alEqual(hs, "future") && (n == 1)) ||
		((alEqual(hs, "i64-vec") ||
				alEqual(hs, "f64-vec") ||
				alEqual(hs, "f32-vec") ||
				alEqual(hs, "i32-vec") ||
				alEqual(hs, "u8-vec")) &&
			(n == 1))) {
		return true
	} else if (alEqual(hs, "dyn") && (n == 1)) {
		sp := xaeT18bTryParseDynSpec(alHead(args))
		return xaeRaise(alCat("Match error: type pattern cannot test (dyn ", func() any { if (sp == nil) { return xaeFormatSexp(alHead(args)) }; return alAt(sp, 0) }(), "); call a trait method instead"))
	} else if alTruthy(refineP(ty)) {
		return recChk(alHead(ty))
	} else if alTruthy(nomP(hs)) {
		return true
	} else {
		return xaeRaise(alCat("Match error: type pattern cannot test ", xaeFormatSexp(rawTy)))
	}
}

// Validates at runtime that `raw-ty` in `(: p T)` is a testable type (even when an arm is not reached).
func xaeT18RtTypeValidP(rawTy any, smap any, tpset any) bool {
	ty := xaeExpandType(rawTy, smap, tpset, map[any]any{}, map[any]any{})
	if (ty == nil) {
		return true
	} else if symbolp(ty) {
		low := stringDowncase(alStr(ty))
		if alHas(tpset, low) {
			return xaeRaise(alCat("Match error: type pattern cannot test ", xaeFormatSexp(rawTy)))
		} else if alTruthy(xaeT18BuiltinLeafP(low)) {
			return true
		} else if ((!(xaeStructLookup(ty, smap) == nil)) ||
			alTruthy(xaeT21aIsNewtypeP(low, smap)) ||
			(!(alGet(smap, alSym(alCat("__dtype:", low))) == nil))) {
			return true
		} else {
			return xaeRaise(alCat("Match error: type pattern cannot test ", xaeFormatSexp(rawTy)))
		}
	} else if (pairp(ty) && symbolp(alHead(ty)) && (!(alHead(ty) == nil))) {
		return xaeT18ChkCompoundTy(
			ty,
			rawTy,
			func(hs any) any {
				return alOr(
					(!(xaeStructLookup(alSym(hs), smap) == nil)),
					func() any {
						return alOr(
							xaeT21aIsNewtypeP(hs, smap),
							func() any {
								return (!(alGet(smap, alSym(alCat("__dtype:", hs))) == nil))
							},
						)
					},
				)
			},
			func(x any) any {
				return xaeT12RefineP(x, smap, tpset)
			},
			func(sub any) any {
				return xaeT18RtTypeValidP(sub, smap, tpset)
			},
		)
	} else {
		return xaeRaise(alCat("Match error: type pattern cannot test ", xaeFormatSexp(rawTy)))
	}
}

// Static-audit counterpart checking that `raw-ty` in `(: p T)` is testable using `tbl` and enclosing `fntps`.
func xaeT18SmvTypeValidP(rawTy any, tbl any, fntps any) bool {
	smap := alMapGetOr(tbl, " smap", map[any]any{})
	sub := xaeSmvIdSub(mapKeys(fntps), map[any]any{})
	ty0 := xaeSmvExpandType(rawTy, sub, tbl)
	ty := func() any { if (alEqual(ty0, rawTy) && (alLen(smap) > 0)) { return xaeExpandType(rawTy, smap, fntps, map[any]any{}, map[any]any{}) }; return ty0 }()
	if (ty == nil) {
		return true
	} else if symbolp(ty) {
		low := stringDowncase(alStr(ty))
		if alHas(fntps, low) {
			return xaeRaise(alCat("Match error: type pattern cannot test ", xaeFormatSexp(rawTy)))
		} else if alTruthy(xaeT18BuiltinLeafP(low)) {
			return true
		} else if ((!(alGet(tbl, alCat("s:", low)) == nil)) ||
			(!(alGet(tbl, alCat("d:", low)) == nil)) ||
			(!(xaeStructLookup(ty, smap) == nil)) ||
			alTruthy(xaeT21aIsNewtypeP(low, smap)) ||
			(!(alGet(smap, alSym(alCat("__dtype:", low))) == nil))) {
			return true
		} else {
			return xaeRaise(alCat("Match error: type pattern cannot test ", xaeFormatSexp(rawTy)))
		}
	} else if (pairp(ty) && symbolp(alHead(ty)) && (!(alHead(ty) == nil))) {
		return xaeT18ChkCompoundTy(
			ty,
			rawTy,
			func(hs any) any {
				return alOr(
					(!(alGet(tbl, alCat("s:", hs)) == nil)),
					func() any {
						return alOr(
							(!(alGet(tbl, alCat("d:", hs)) == nil)),
							func() any {
								return alOr(
									(!(xaeStructLookup(alSym(hs), smap) == nil)),
									func() any {
										return alOr(
											xaeT21aIsNewtypeP(hs, smap),
											func() any {
												return (!(alGet(smap, alSym(alCat("__dtype:", hs))) == nil))
											},
										)
									},
								)
							},
						)
					},
				)
			},
			func(x any) any {
				return alAnd((alLen(smap) > 0), func() any { return xaeT12RefineP(x, smap, fntps) })
			},
			func(subt any) any {
				return xaeT18SmvTypeValidP(subt, tbl, fntps)
			},
		)
	} else {
		return xaeRaise(alCat("Match error: type pattern cannot test ", xaeFormatSexp(rawTy)))
	}
}

// Matches parsed record fields left-to-right in Phase 1 against host map `bv` (total key count `mlen`), deferring absent defaults into `lenv`.
// local
func xaeT18MatchRecFields(fields any, bv any, mlen int64, lenv any, genv any, pcnt int64, closed bool) any {
	if (fields == nil) {
		if (alTruthy(closed) && (!(mlen == pcnt))) {
			return nil
		} else {
			return alCons(true, lenv)
		}
	} else {
		f := alHead(fields)
		ksym := alAt(f, 1)
		mode := alAt(f, 2)
		sub := alAt(f, 3)
		dflt := alAt(f, 4)
		rv := alGet(bv, ksym)
		pres := func() any { if alTruthy(rv) { return true }; return alHas(bv, ksym) }()
		np := func() any { if alTruthy(pres) { return alWrap((pcnt + 1)) }; return pcnt }()
		if alEq(mode, alSym("pun")) {
			if (!alTruthy(pres)) {
				return nil
			} else {
				nl := func() any { if alEq(sub, alSym("_")) { return lenv }; return alCons(alCons(sub, rv), lenv) }()
				return xaeT18MatchRecFields(alTail(fields), bv, mlen, nl, genv, np, closed)
			}
		} else if alEq(mode, alSym("req")) {
			if (!alTruthy(pres)) {
				return nil
			} else {
				r1 := xaeMatchPat(sub, rv, lenv, genv)
				if (r1 == nil) {
					return nil
				} else {
					return xaeT18MatchRecFields(alTail(fields), bv, mlen, alTail(r1), genv, np, closed)
				}
			}
		} else if alEq(mode, alSym("opt")) {
			r1 := xaeMatchPat(sub, func() any { if alTruthy(pres) { return rv }; return nil }(), lenv, genv)
			if (r1 == nil) {
				return nil
			} else {
				return xaeT18MatchRecFields(alTail(fields), bv, mlen, alTail(r1), genv, np, closed)
			}
		} else {
			if alTruthy(pres) {
				nl := func() any { if alEq(sub, alSym("_")) { return lenv }; return alCons(alCons(sub, rv), lenv) }()
				return xaeT18MatchRecFields(alTail(fields), bv, mlen, nl, genv, np, closed)
			} else {
				nl := alCons(alCons(xaeT18DfltTag, alCons(sub, dflt)), lenv)
				return xaeT18MatchRecFields(alTail(fields), bv, mlen, nl, genv, np, closed)
			}
		}
	}
}

// Phase 1 match handler for `(record fpat ... [&open])`.
func xaeT18MatchRecord(pat any, val any, lenv any, genv any) any {
	smap := xaeGenvStructs(genv)
	rec := xaeT18ParseRecPat(
		pat,
		nil,
		true,
		func(low any) any {
			return (!(xaeDvarLookup(alSym(low), smap) == nil))
		},
	)
	if (!alTruthy(xaeMapp(val))) {
		return nil
	} else {
		bv := func() any { if alTruthy(xaeNanMapP(val)) { return xaeNanMapBase(val) }; return val }()
		return xaeT18MatchRecFields(alAt(rec, 1), bv, xaeMapLenVal(val), lenv, genv, 0, alAt(rec, 0))
	}
}

// Phase 1 match handler for `(: p T)`.
func xaeT18MatchType(pat any, val any, lenv any, genv any) any {
	pr := xaeT18ParseTyPat(pat)
	sub := alHead(pr)
	rawTy := alTail(pr)
	smap := xaeGenvStructs(genv)
	tpset := xaeT18LenvTpset(lenv)
	if alTruthy(xaeT18TypeTestP(rawTy, val, smap, tpset)) {
		return xaeMatchPat(sub, val, lenv, genv)
	} else {
		return nil
	}
}

// Returns true iff any entry between `cur` and `base` (by pointer identity) is a deferred Phase 2 default.
// local
func xaeT18HasDfltP(cur any, base any) bool {
	if ((cur == nil) || alEq(cur, base)) {
		return nil
	} else if (pairp(alHead(cur)) && alEq(alHead(alHead(cur)), xaeT18DfltTag)) {
		return true
	} else {
		return xaeT18HasDfltP(alTail(cur), base)
	}
}

// Splits the Phase 1 prefix `cur..base` into `(regular-bindings . written-order-defaults)`.
// local
func xaeT18SplitArmEnv(cur any, base any, reg any, dflts any) any {
	if ((cur == nil) || alEq(cur, base)) {
		return alCons(reg, dflts)
	} else if (pairp(alHead(cur)) && alEq(alHead(alHead(cur)), xaeT18DfltTag)) {
		return xaeT18SplitArmEnv(alTail(cur), base, reg, alCons(alTail(alHead(cur)), dflts))
	} else {
		return xaeT18SplitArmEnv(alTail(cur), base, alCons(alHead(cur), reg), dflts)
	}
}

// Prepends reversed regular bindings onto `base` while preserving original binding order.
// local
func xaeT18PrependReg(reg any, base any) any {
	if (reg == nil) {
		return base
	} else {
		return xaeT18PrependReg(alTail(reg), alCons(alHead(reg), base))
	}
}

// Evaluates pending absent defaults in written order in the enclosing `base-lenv`, adding non-_ binders.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT18EvalDfltsD(dflts any, baseLenv any, outLenv any, genv any, d int64) (any, any) {
	if (dflts == nil) {
		return outLenv, genv
	} else {
		entry := alHead(dflts)
		bsym := alHead(entry)
		dexpr := alTail(entry)
		dv, ng := xaeEvalNtD(dexpr, baseLenv, genv, d)
		nl := func() any { if alEq(bsym, alSym("_")) { return outLenv }; return alCons(alCons(bsym, dv), outLenv) }()
		return xaeT18EvalDfltsD(alTail(dflts), baseLenv, nl, ng, d)
	}
}

// Runs Phase 2 for a matched arm: evaluates any deferred record defaults in enclosing `base-lenv`.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT18FinishArmD(armLenv any, baseLenv any, genv any, d int64) (any, any) {
	if (!(alTruthy(xaeT18HasDfltP(armLenv, baseLenv)))) {
		return armLenv, genv
	} else {
		sp := xaeT18SplitArmEnv(armLenv, baseLenv, nil, nil)
		regLenv := xaeT18PrependReg(alHead(sp), baseLenv)
		return xaeT18EvalDfltsD(alTail(sp), baseLenv, regLenv, genv, d)
	}
}

// Scans top-level pattern alternatives (flattening top-level `or`), tracking record/type arms, nil arms, and ADT owners.
// local
func xaeT18ScanTopPats(stk any, dtFn any, hasNil any, firstDt any) bool {
	if (stk == nil) {
		return nil
	} else {
		p := alHead(stk)
		rem := alTail(stk)
		if ((p == nil) || (symbolp(p) && alEqual(stringDowncase(alStr(p)), "nil"))) {
			if (!(firstDt == nil)) {
				return true
			} else {
				return xaeT18ScanTopPats(rem, dtFn, true, firstDt)
			}
		} else if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
			hn := stringDowncase(alStr(alHead(p)))
			if (alEqual(hn, "record") || alEqual(hn, ":")) {
				return true
			} else if alEqual(hn, "or") {
				return xaeT18ScanTopPats(
					append(
						func() any { if alTruthy(xaeProperListP(alTail(p))) { return alTail(p) }; return nil }(),
						rem,
					),
					dtFn,
					hasNil,
					firstDt,
				)
			} else {
				dt := dtFn(hn)
				if (dt == nil) {
					return xaeT18ScanTopPats(rem, dtFn, hasNil, firstDt)
				} else if alTruthy(hasNil) {
					return true
				} else if (firstDt == nil) {
					return xaeT18ScanTopPats(rem, dtFn, hasNil, dt)
				} else if (!(alEqual(dt, firstDt))) {
					return true
				} else {
					return xaeT18ScanTopPats(rem, dtFn, hasNil, firstDt)
				}
			}
		} else if symbolp(p) {
			sn := stringDowncase(alStr(p))
			if (alEqual(sn, "_") || alEqual(sn, "else") || alEqual(sn, "t")) {
				return xaeT18ScanTopPats(rem, dtFn, hasNil, firstDt)
			} else {
				dt := dtFn(sn)
				if (dt == nil) {
					return xaeT18ScanTopPats(rem, dtFn, hasNil, firstDt)
				} else if alTruthy(hasNil) {
					return true
				} else if (firstDt == nil) {
					return xaeT18ScanTopPats(rem, dtFn, hasNil, dt)
				} else if (!(alEqual(dt, firstDt))) {
					return true
				} else {
					return xaeT18ScanTopPats(rem, dtFn, hasNil, firstDt)
				}
			}
		} else {
			return xaeT18ScanTopPats(rem, dtFn, hasNil, firstDt)
		}
	}
}

// Collects raw top-level arm patterns from raw match clauses.
// local
func xaeT18ClsPats(cls any, acc any) any {
	if (!pairp(cls)) {
		return reverse(acc)
	} else if pairp(alHead(cls)) {
		return xaeT18ClsPats(alTail(cls), alCons(alHead(alHead(cls)), acc))
	} else {
		return xaeT18ClsPats(alTail(cls), acc)
	}
}

// Collects top-level arm patterns from split SMV clauses `#(pat hasg guard body)`.
// local
func xaeT18SclsPats(scls any, acc any) any {
	if (scls == nil) {
		return reverse(acc)
	} else {
		return xaeT18SclsPats(alTail(scls), alCons(alAt(alHead(scls), 0), acc))
	}
}

// Runtime typed-match detector per Contract Section 4 (record/: arm, nil beside variant, or >=2 data types).
func xaeT18TypedMatchP(cls any, smap any) bool {
	return xaeT18ScanTopPats(
		xaeT18ClsPats(cls, nil),
		func(hn any) any {
			return alGet(smap, alSym(alCat("__dvar_dt:", hn)))
		},
		nil,
		nil,
	)
}

// Static-audit typed-match detector using `tbl`'s `"v:<name>"` variant-to-ADT map.
func xaeT18SmvTypedMatchP(scls any, tbl any) bool {
	return xaeT18ScanTopPats(
		xaeT18SclsPats(scls, nil),
		func(hn any) any {
			v := xaeSmvVar(tbl, hn)
			if (v == nil) {
				return nil
			} else {
				return alAt(v, 0)
			}
		},
		nil,
		nil,
	)
}

// Adds a binder symbol (skipping `_`) to a runtime duplicate-check `seen` map.
// local
func xaeT18RtAddBinder(sym0 any, seen any) any {
	if ((sym0 == nil) || alEq(sym0, alSym("_"))) {
		return seen
	} else if alHas(seen, sym0) {
		return xaeRaise(alCat("Match error: duplicate pattern variable ", alStr(sym0)))
	} else {
		return alPut(seen, sym0, true)
	}
}

// Runtime duplicate-variable checker for `(record ...)` patterns.
func xaeT18PatDupsRec(pat any, genv any, seen any) any {
	smap := xaeGenvStructs(genv)
	rec := xaeT18ParseRecPat(
		pat,
		nil,
		true,
		func(low any) any {
			return (!(xaeDvarLookup(alSym(low), smap) == nil))
		},
	)
	return xaeT18PatDupsRecLoop(alAt(rec, 1), genv, seen)
}

// Helper folding runtime duplicate checks across parsed record fields.
// local
func xaeT18PatDupsRecLoop(fields any, genv any, seen any) any {
	if (fields == nil) {
		return seen
	} else {
		f := alHead(fields)
		mode := alAt(f, 2)
		sub := alAt(f, 3)
		ns := func() any { if (alEq(mode, alSym("pun")) || alEq(mode, alSym("dflt"))) { return xaeT18RtAddBinder(sub, seen) }; return xaePatCheckDups(sub, genv, seen) }()
		return xaeT18PatDupsRecLoop(alTail(fields), genv, ns)
	}
}

// Runtime `or`-variable collector for `(record ...)` patterns.
func xaeT18PatOrVarsRec(pat any, genv any, acc any) any {
	smap := xaeGenvStructs(genv)
	rec := xaeT18ParseRecPat(
		pat,
		nil,
		true,
		func(low any) any {
			return (!(xaeDvarLookup(alSym(low), smap) == nil))
		},
	)
	return xaeT18PatOrVarsRecLoop(alAt(rec, 1), genv, acc)
}

// Helper collecting bound variables across parsed record fields.
// local
func xaeT18PatOrVarsRecLoop(fields any, genv any, acc any) any {
	if (fields == nil) {
		return acc
	} else {
		f := alHead(fields)
		mode := alAt(f, 2)
		sub := alAt(f, 3)
		na := func() any {
			if (alEq(mode, alSym("pun")) || alEq(mode, alSym("dflt"))) {
				if ((sub == nil) || alEq(sub, alSym("_"))) {
					return acc
				} else {
					return alPut(acc, sub, true)
				}
			} else {
				return xaePatOrVars(sub, genv, acc)
			}
		}()
		return xaeT18PatOrVarsRecLoop(alTail(fields), genv, na)
	}
}

// Runtime validator for record patterns, type patterns, and defaults-inside-or across any pattern tree.
func xaeT18ValidatePatRt(pat any, smap any, tpset any, inOr bool) bool {
	if ((!pairp(pat)) || (!symbolp(alHead(pat)))) {
		return true
	} else if (alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit"))) {
		return true
	} else if alTruthy(xaeT18TyPatP(pat)) {
		pr := xaeT18ParseTyPat(pat)
		xaeT18RtTypeValidP(alTail(pr), smap, tpset)
		return xaeT18ValidatePatRt(alHead(pr), smap, tpset, inOr)
	} else if alTruthy(xaeT18RecPatP(pat)) {
		rec := xaeT18ParseRecPat(
			pat,
			inOr,
			true,
			func(low any) any {
				return (!(xaeDvarLookup(alSym(low), smap) == nil))
			},
		)
		return xaeT18ValidateRecSubsRt(alAt(rec, 1), smap, tpset, inOr)
	} else if alEq(alHead(pat), alSym("or")) {
		return xaeT18ValidatePatsRt(alTail(pat), smap, tpset, true)
	} else {
		return xaeT18ValidatePatsRt(alTail(pat), smap, tpset, inOr)
	}
}

// Applies `xae-t18-validate-pat-rt` to each sub-pattern of a list.
// local
func xaeT18ValidatePatsRt(pats any, smap any, tpset any, inOr bool) bool {
	if pairp(pats) {
		xaeT18ValidatePatRt(alHead(pats), smap, tpset, inOr)
		return xaeT18ValidatePatsRt(alTail(pats), smap, tpset, inOr)
	} else {
		return true
	}
}

// Applies `xae-t18-validate-pat-rt` to each `req`/`opt` field sub-pattern of a parsed record pattern.
// local
func xaeT18ValidateRecSubsRt(fields any, smap any, tpset any, inOr bool) bool {
	if (fields == nil) {
		return true
	} else {
		f := alHead(fields)
		if (alEq(alAt(f, 2), alSym("req")) || alEq(alAt(f, 2), alSym("opt"))) {
			xaeT18ValidatePatRt(alAt(f, 3), smap, tpset, inOr)
		} else {
			_ = true
		}
		return xaeT18ValidateRecSubsRt(alTail(fields), smap, tpset, inOr)
	}
}

// Rejects any record pattern default nested inside an `or` pattern (checked before `or`-distribution strips `or`).
func xaeT18ChkNoDfltInOr(pat any, inOr bool) bool {
	if ((!pairp(pat)) || (!symbolp(alHead(pat)))) {
		return true
	} else if (alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit"))) {
		return true
	} else if alTruthy(xaeT18TyPatP(pat)) {
		if (pairp(alTail(pat)) && pairp(alTail(alTail(pat)))) {
			return xaeT18ChkNoDfltInOr(alHead(alTail(pat)), inOr)
		} else {
			return true
		}
	} else if alTruthy(xaeT18RecPatP(pat)) {
		return xaeT18ChkRecNoDfltInOr(alTail(pat), inOr)
	} else if alEqual(stringDowncase(alStr(alHead(pat))), "or") {
		return xaeT18ChkListNoDfltInOr(alTail(pat), true)
	} else {
		return xaeT18ChkListNoDfltInOr(alTail(pat), inOr)
	}
}

// Helper rejecting defaults inside record fields when `in-or` is true and recursing on sub-patterns.
// local
func xaeT18ChkRecNoDfltInOr(args any, inOr bool) bool {
	if (!pairp(args)) {
		return true
	} else {
		el := alHead(args)
		if (pairp(el) && alTruthy(xaeProperListP(el))) {
			n := xaeProperListLenLoop(el, 0)
			if ((n == 2) && (!alTruthy(xaeT18OptKwP(alHead(alTail(el)))))) {
				xaeT18ChkNoDfltInOr(alHead(alTail(el)), inOr)
			} else if ((n == 3) && alTruthy(xaeT18OptKwP(alHead(alTail(el))))) {
				xaeT18ChkNoDfltInOr(nth(2, el), inOr)
			} else if ((n == 4) && alTruthy(xaeT18OptKwP(alHead(alTail(el)))) && alTruthy(inOr)) {
				xaeRaise("Match error: record pattern defaults are not allowed inside an or pattern")
			} else {
				_ = true
			}
		} else {
			_ = true
		}
		return xaeT18ChkRecNoDfltInOr(alTail(args), inOr)
	}
}

// Helper mapping `xae-t18-chk-no-dflt-in-or` over a sub-pattern list.
// local
func xaeT18ChkListNoDfltInOr(ps any, inOr bool) bool {
	if pairp(ps) {
		xaeT18ChkNoDfltInOr(alHead(ps), inOr)
		return xaeT18ChkListNoDfltInOr(alTail(ps), inOr)
	} else {
		return true
	}
}

// Static-audit `xae-smv-pt-chk` handler for `(record ...)` and `(: ...)` patterns (with `in-or` tracking).
func xaeT18SmvPtChkRec(pat any, allowAdt any, tbl any, inOr bool) bool {
	rec := xaeT18ParseRecPat(
		pat,
		inOr,
		allowAdt,
		func(low any) any {
			return (!(xaeSmvVar(tbl, low) == nil))
		},
	)
	return xaeT18SmvPtChkRecSubs(alAt(rec, 1), allowAdt, tbl, inOr)
}

// Recursively checks `req`/`opt` sub-patterns of a parsed record pattern in static audit.
// local
func xaeT18SmvPtChkRecSubs(fields any, allowAdt any, tbl any, inOr bool) bool {
	if (fields == nil) {
		return true
	} else {
		f := alHead(fields)
		if (alEq(alAt(f, 2), alSym("req")) || alEq(alAt(f, 2), alSym("opt"))) {
			xaeT18SmvPtChkOr(alAt(f, 3), allowAdt, tbl, inOr)
		} else {
			_ = true
		}
		return xaeT18SmvPtChkRecSubs(alTail(fields), allowAdt, tbl, inOr)
	}
}

// Static-audit `xae-smv-pt-chk` handler for `(: p T)` patterns.
func xaeT18SmvPtChkTy(pat any, allowAdt any, tbl any, inOr bool) bool {
	pr := xaeT18ParseTyPat(pat)
	fntps := alMapGetOr(tbl, " fntps", map[any]any{})
	xaeT18SmvTypeValidP(alTail(pr), tbl, fntps)
	return xaeT18SmvPtChkOr(alHead(pr), allowAdt, tbl, inOr)
}

// In-or-aware static pattern checker delegating back to `xae-smv-pt-chk` outside `or` contexts.
func xaeT18SmvPtChkOr(pat any, allowAdt any, tbl any, inOr bool) bool {
	if (!alTruthy(inOr)) {
		return xaeSmvPtChk(pat, allowAdt, tbl)
	} else if (!pairp(pat)) {
		return xaeSmvPtChk(pat, allowAdt, tbl)
	} else if (!symbolp(alHead(pat))) {
		return xaeRaise("match: invalid pattern")
	} else {
		hn := stringDowncase(alStr(alHead(pat)))
		if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
			return true
		} else if alEqual(hn, "record") {
			return xaeT18SmvPtChkRec(pat, allowAdt, tbl, true)
		} else if alEqual(hn, ":") {
			return xaeT18SmvPtChkTy(pat, allowAdt, tbl, true)
		} else if (alEqual(hn, "list") || alEqual(hn, "vec") || alEqual(hn, "or")) {
			return xaeT18SmvPtChkOrList(alTail(pat), allowAdt, tbl, true)
		} else if alEqual(hn, "cons") {
			if (xaeProperListLenLoop(alTail(pat), 0) == 2) {
				return xaeT18SmvPtChkOrList(alTail(pat), allowAdt, tbl, true)
			} else {
				return xaeRaise("match: cons pattern expects 2 args")
			}
		} else if (!(alGet(tbl, alCat("s:", hn)) == nil)) {
			if (xaeProperListLenLoop(alTail(pat), 0) == alGet(tbl, alCat("s:", hn))) {
				return xaeT18SmvPtChkOrList(alTail(pat), allowAdt, tbl, true)
			} else {
				return xaeRaise(alCat("match: wrong arity for struct ", hn))
			}
		} else {
			v := xaeSmvVar(tbl, hn)
			if (v == nil) {
				return xaeRaise(alCat("match: unknown pattern head: ", hn))
			} else {
				xaeSmvChkArity(hn, v, xaeProperListLenLoop(alTail(pat), 0))
				return xaeT18SmvPtChkOrList(alTail(pat), allowAdt, tbl, true)
			}
		}
	}
}

// Maps `xae-t18-smv-pt-chk-or` across a sub-pattern list.
func xaeT18SmvPtChkOrList(xs any, allowAdt any, tbl any, inOr bool) bool {
	if pairp(xs) {
		xaeT18SmvPtChkOr(alHead(xs), allowAdt, tbl, inOr)
		return xaeT18SmvPtChkOrList(alTail(xs), allowAdt, tbl, inOr)
	} else {
		return true
	}
}

// Extracts binders and sub-patterns from raw record pattern args leniently (syntax errors checked by pt-chk).
func xaeT18RecExtractItems(args any, bindersAcc any, subpatsAcc any) any {
	if (!pairp(args)) {
		return alCons(reverse(bindersAcc), reverse(subpatsAcc))
	} else {
		el := alHead(args)
		if (pairp(el) && alTruthy(xaeProperListP(el))) {
			n := xaeProperListLenLoop(el, 0)
			k := alHead(el)
			if ((n == 1) && symbolp(k) && (!(k == nil)) && alTruthy(xaeT15KwSymP(stringDowncase(alStr(k))))) {
				ks := alStr(k)
				bstr := alSub(ks, 1, alLen(ks))
				blow := stringDowncase(bstr)
				if (alEqual(blow, "_") || alEqual(blow, "t") || alEqual(blow, "nil")) {
					return xaeT18RecExtractItems(alTail(args), bindersAcc, subpatsAcc)
				} else {
					return xaeT18RecExtractItems(alTail(args), alCons(alSym(bstr), bindersAcc), subpatsAcc)
				}
			} else if ((n == 2) && (!alTruthy(xaeT18OptKwP(alHead(alTail(el)))))) {
				return xaeT18RecExtractItems(alTail(args), bindersAcc, alCons(alHead(alTail(el)), subpatsAcc))
			} else if ((n == 3) && alTruthy(xaeT18OptKwP(alHead(alTail(el))))) {
				return xaeT18RecExtractItems(alTail(args), bindersAcc, alCons(nth(2, el), subpatsAcc))
			} else if ((n == 4) &&
				alTruthy(xaeT18OptKwP(alHead(alTail(el)))) &&
				symbolp(nth(2, el)) &&
				(!(nth(2, el) == nil))) {
				bx := nth(2, el)
				blow := stringDowncase(alStr(bx))
				if (alEqual(blow, "_") || alEqual(blow, "t") || alEqual(blow, "nil")) {
					return xaeT18RecExtractItems(alTail(args), bindersAcc, subpatsAcc)
				} else {
					return xaeT18RecExtractItems(alTail(args), alCons(bx, bindersAcc), subpatsAcc)
				}
			} else {
				return xaeT18RecExtractItems(alTail(args), bindersAcc, subpatsAcc)
			}
		} else {
			return xaeT18RecExtractItems(alTail(args), bindersAcc, subpatsAcc)
		}
	}
}

// Adds extracted record-pattern binders (puns and default binders) into a duplicate-check `seen` set.
func xaeT18SmvAddBindersDup(bs any, seen any) any {
	if (bs == nil) {
		return seen
	} else {
		low := stringDowncase(alStr(alHead(bs)))
		if alHas(seen, low) {
			return xaeRaise(alCat("Match error: duplicate pattern variable ", alStr(alHead(bs))))
		} else {
			return xaeT18SmvAddBindersDup(alTail(bs), alPut(seen, low, true))
		}
	}
}

// Adds extracted record-pattern binders into a lowercase string set without duplicate errors.
func xaeT18AddBindersSet(bs any, acc any) any {
	if (bs == nil) {
		return acc
	} else {
		return xaeT18AddBindersSet(alTail(bs), alPut(acc, stringDowncase(alStr(alHead(bs))), true))
	}
}

// Walks default expressions inside any record pattern nested in `pat`, invoking `walk-fn` on each default.
func xaeT18WalkPatDflts(pat any, walkFn any) bool {
	if ((!pairp(pat)) || (!symbolp(alHead(pat)))) {
		return true
	} else if (alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit"))) {
		return true
	} else if alTruthy(xaeT18TyPatP(pat)) {
		if (pairp(alTail(pat)) && pairp(alTail(alTail(pat)))) {
			return xaeT18WalkPatDflts(alHead(alTail(pat)), walkFn)
		} else {
			return true
		}
	} else if alTruthy(xaeT18RecPatP(pat)) {
		return xaeT18WalkRecDfltsLoop(alTail(pat), walkFn)
	} else {
		return xaeT18WalkPatsDfltsLoop(alTail(pat), walkFn)
	}
}

// Helper walking record field patterns for default expressions and nested sub-pattern defaults.
// local
func xaeT18WalkRecDfltsLoop(args any, walkFn any) bool {
	if (!pairp(args)) {
		return true
	} else {
		el := alHead(args)
		if (pairp(el) && alTruthy(xaeProperListP(el))) {
			n := xaeProperListLenLoop(el, 0)
			if (n == 2) {
				xaeT18WalkPatDflts(alHead(alTail(el)), walkFn)
			} else if ((n == 3) && alTruthy(xaeT18OptKwP(alHead(alTail(el))))) {
				xaeT18WalkPatDflts(nth(2, el), walkFn)
			} else if ((n == 4) && alTruthy(xaeT18OptKwP(alHead(alTail(el))))) {
				walkFn(nth(3, el))
			} else {
				_ = true
			}
		} else {
			_ = true
		}
		return xaeT18WalkRecDfltsLoop(alTail(args), walkFn)
	}
}

// Helper walking a list of sub-patterns for nested record defaults.
// local
func xaeT18WalkPatsDfltsLoop(ps any, walkFn any) bool {
	if pairp(ps) {
		xaeT18WalkPatDflts(alHead(ps), walkFn)
		return xaeT18WalkPatsDfltsLoop(alTail(ps), walkFn)
	} else {
		return true
	}
}

// Walks default expressions across all match clauses (called from SMV, prevalidation, and type validation).
func xaeT18WalkClsDflts(cls any, walkFn any) bool {
	if (!pairp(cls)) {
		return true
	} else {
		if pairp(alHead(cls)) {
			xaeT18WalkPatDflts(alHead(alHead(cls)), walkFn)
		} else {
			_ = true
		}
		return xaeT18WalkClsDflts(alTail(cls), walkFn)
	}
}

// Validates and parses one multi-binding entry `(x e)` or `((x T) e)` into `#(x raw-ty init)`.
// local
func xaeT18ParseOneSomeBnd(b any, hn string) any {
	n := func() any { if pairp(b) { return xaeProperListLenLoop(b, 0) }; return -1 }()
	if (!(n == 2)) {
		return xaeRaise(alCat(hn, ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
	} else {
		lhs := alHead(b)
		init := alHead(alTail(b))
		if alTruthy(xaeT18ValidVarSymP(lhs)) {
			return []any{lhs, nil, init}
		} else if (pairp(lhs) && (xaeProperListLenLoop(lhs, 0) == 2) && alTruthy(xaeT18ValidVarSymP(alHead(lhs)))) {
			return []any{alHead(lhs), alHead(alTail(lhs)), init}
		} else {
			return xaeRaise(alCat(hn, ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
		}
	}
}

// Parses a multi-binding list `((x e) ...)` of `if-some`/`when-some`.
// local
func xaeT18ParseSomeBndsList(bnds any, hn string, acc any) any {
	if (bnds == nil) {
		return reverse(acc)
	} else {
		return xaeT18ParseSomeBndsList(alTail(bnds), hn, alCons(xaeT18ParseOneSomeBnd(alHead(bnds), hn), acc))
	}
}

// Parses `(if-some bnds then [else])` or `(when-some bnds body ...)` into `#(bnds then/body has-else else)`.
func xaeT18ParseSome(hn string, args any) any {
	n := xaeProperListLenLoop(args, 0)
	isIf := alEqual(hn, "if-some")
	if (n < 2) {
		return xaeRaise(alCat(hn, ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
	} else if (alTruthy(isIf) && (n > 3)) {
		return xaeRaise("if-some: expected at most 1 else expression")
	} else {
		bnds := alHead(args)
		if ((!pairp(bnds)) || (!alTruthy(xaeProperListP(bnds)))) {
			return xaeRaise(alCat(hn, ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
		} else {
			pb := func() any {
				if symbolp(alHead(bnds)) {
					if ((xaeProperListLenLoop(bnds, 0) == 2) && alTruthy(xaeT18ValidVarSymP(alHead(bnds)))) {
						return []any{[]any{alHead(bnds), nil, alHead(alTail(bnds))}}
					} else {
						return xaeRaise(alCat(hn, ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
					}
				} else if pairp(alHead(bnds)) {
					return xaeT18ParseSomeBndsList(bnds, hn, nil)
				} else {
					return xaeRaise(alCat(hn, ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
				}
			}()
			if alTruthy(isIf) {
				return []any{
					pb,
					alHead(alTail(args)),
					(n == 3),
					func() any { if (n == 3) { return nth(2, args) }; return nil }(),
				}
			} else {
				return []any{pb, alTail(args), nil, nil}
			}
		}
	}
}

// Parses `(if-match pat e then [else])` or `(when-match pat e body ...)` into `#(pat e then/body has-else else)`.
func xaeT18ParseIfmatch(hn string, args any) any {
	n := xaeProperListLenLoop(args, 0)
	isIf := alEqual(hn, "if-match")
	if (alTruthy(isIf) && ((n < 3) || (n > 4))) {
		return xaeRaise("if-match: expected (if-match pattern expr then [else])")
	} else if ((!alTruthy(isIf)) && (n < 3)) {
		return xaeRaise("when-match: expected (when-match pattern expr body ...)")
	} else if alTruthy(isIf) {
		return []any{
			alHead(args),
			alHead(alTail(args)),
			nth(2, args),
			(n == 4),
			func() any { if (n == 4) { return nth(3, args) }; return nil }(),
		}
	} else {
		return []any{alHead(args), alHead(alTail(args)), alTail(alTail(args)), nil, nil}
	}
}

// Evaluates sequential `if-some`/`when-some` bindings, short-circuiting to `else` (or nil) on the first nil.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT18EvalSomeLoop(bnds any, curLenv any, baseLenv any, genv any, isIf bool, body any, hasElse bool, elseE any, d int64) (any, any) {
	if (bnds == nil) {
		mg := func() any { if ((xaeGenvHotRedef(genv) == 0) && alTruthy(xaeLenvHasHotBiP(curLenv, baseLenv))) { return alPut(genv, 16, 1) }; return genv }()
		if alTruthy(isIf) {
			return xaeEvalRawD(body, curLenv, mg, d)
		} else {
			return xaeEvalSeqD(body, curLenv, mg, d)
		}
	} else {
		b := alHead(bnds)
		var_ := alAt(b, 0)
		rawt := alAt(b, 1)
		init := alAt(b, 2)
		v, ng := xaeEvalNtD(init, curLenv, genv, d)
		if (v == nil) {
			if (alTruthy(isIf) && alTruthy(hasElse)) {
				return xaeEvalRawD(elseE, baseLenv, ng, d)
			} else {
				return nil, ng
			}
		} else {
			nl := alCons(alCons(var_, v), curLenv)
			ng2 := func() any { if ((xaeGenvHotRedef(ng) == 0) && alTruthy(xaeHotBiP(var_))) { return alPut(ng, 16, 1) }; return ng }()
			if (rawt == nil) {
				return xaeT18EvalSomeLoop(alTail(bnds), nl, baseLenv, ng2, isIf, body, hasElse, elseE, d)
			} else {
				_, ng3 := xaeT12CheckTypedBinder(
	[]any{var_, rawt},
	nl,
	ng2,
	func() any { if alTruthy(isIf) { return "if-some" }; return "when-some" }(),
)
				return xaeT18EvalSomeLoop(alTail(bnds), nl, baseLenv, ng3, isIf, body, hasElse, elseE, d)
			}
		}
	}
}

// Evaluates `(if-some ...)` or `(when-some ...)` in tail position.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT18EvalSomeD(hn string, args any, lenv any, genv any, d int64) any {
	sp := xaeT18ParseSome(hn, args)
	return xaeT18EvalSomeLoop(
		alAt(sp, 0),
		lenv,
		lenv,
		genv,
		alEqual(hn, "if-some"),
		alAt(sp, 1),
		alAt(sp, 2),
		alAt(sp, 3),
		d,
	)
}

// Evaluates `(if-match ...)` or `(when-match ...)` in tail position with two-phase record defaults.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT18EvalIfmatchD(hn string, args any, lenv any, genv any, d int64) (any, any) {
	sp := xaeT18ParseIfmatch(hn, args)
	npat := xaeNormTopPat(alAt(sp, 0), nil)
	isIf := alEqual(hn, "if-match")
	smap := xaeGenvStructs(genv)
	tpset := xaeT18LenvTpset(lenv)
	xaePatCheckDups(npat, genv, map[any]any{})
	xaePatCheckOrs(npat, genv)
	xaeT18ValidatePatRt(npat, smap, tpset, nil)
	scrut, ng1 := xaeEvalNtD(alAt(sp, 1), lenv, genv, d)
	res := xaeMatchPat(npat, scrut, lenv, ng1)
	if (res == nil) {
		if (alTruthy(isIf) && alTruthy(alAt(sp, 3))) {
			return xaeEvalRawD(alAt(sp, 4), lenv, ng1, d)
		} else {
			return nil, ng1
		}
	} else {
		alenv, ng2 := xaeT18FinishArmD(alTail(res), lenv, ng1, d)
		mg := func() any { if ((xaeGenvHotRedef(ng2) == 0) && alTruthy(xaeLenvHasHotBiP(alenv, lenv))) { return alPut(ng2, 16, 1) }; return ng2 }()
		if alTruthy(isIf) {
			return xaeEvalRawD(alAt(sp, 2), alenv, mg, d)
		} else {
			return xaeEvalSeqD(alAt(sp, 2), alenv, mg, d)
		}
	}
}

// Validates `if-some`/`when-some` bindings and bodies in `xae-smv-walk`.
func xaeT18SmvWalkSome(hn string, args any, ctx any) bool {
	sp := xaeT18ParseSome(hn, args)
	xaeT18SmvWalkSomeBnds(alAt(sp, 0), ctx)
	if alEqual(hn, "if-some") {
		xaeSmvWalk(alAt(sp, 1), ctx)
		if alTruthy(alAt(sp, 2)) {
			return xaeSmvWalk(alAt(sp, 3), ctx)
		} else {
			return true
		}
	} else {
		return xaeSmvWalkList(alAt(sp, 1), ctx)
	}
}

// Walks initializers of parsed `if-some`/`when-some` bindings in `xae-smv-walk`.
// local
func xaeT18SmvWalkSomeBnds(bnds any, ctx any) bool {
	if (bnds == nil) {
		return true
	} else {
		xaeSmvWalk(alAt(alHead(bnds), 2), ctx)
		return xaeT18SmvWalkSomeBnds(alTail(bnds), ctx)
	}
}

// Validates `if-match`/`when-match` expressions and patterns in `xae-smv-walk`.
func xaeT18SmvWalkIfmatch(hn string, args any, ctx any) bool {
	sp := xaeT18ParseIfmatch(hn, args)
	npat := xaeNormTopPat(alAt(sp, 0), nil)
	tbl := alPut(alAt(ctx, 0), " fntps", alAt(ctx, 1))
	allowAdt := xaeSmvAnyAdtPat([]any{npat}, tbl)
	xaeSmvWalk(alAt(sp, 1), ctx)
	xaeT18WalkPatDflts(
		npat,
		func(e any) any {
			return xaeSmvWalk(e, ctx)
		},
	)
	if alEqual(hn, "if-match") {
		xaeSmvWalk(alAt(sp, 2), ctx)
		if alTruthy(alAt(sp, 3)) {
			xaeSmvWalk(alAt(sp, 4), ctx)
		} else {
			_ = true
		}
	} else {
		xaeSmvWalkList(alAt(sp, 2), ctx)
	}
	xaeSmvDupLoop([]any{npat}, map[any]any{}, nil, allowAdt, tbl, 1, 0, 0)
	xaeSmvCheckOrVars(npat, allowAdt, tbl)
	return xaeSmvArmChk(npat, allowAdt, tbl)
}

// Collects binder names from `if-some`/`when-some` for `xae-smv-binders`.
func xaeT18SmvSomeBinders(args any, acc any) any {
	if (pairp(args) && pairp(alHead(args))) {
		bnds := alHead(args)
		if symbolp(alHead(bnds)) {
			return alPut(acc, stringDowncase(alStr(alHead(bnds))), true)
		} else {
			return xaeSmvBndNames(bnds, acc)
		}
	} else {
		return acc
	}
}

// Prevalidates `if-some`/`when-some` bindings and bodies for forbidden symbols.
func xaeT18PvSome(hn string, args any) bool {
	sp := xaeT18ParseSome(hn, args)
	xaeT18PvSomeBnds(alAt(sp, 0))
	if alEqual(hn, "if-some") {
		xaePvExpr(alAt(sp, 1), nil)
		if alTruthy(alAt(sp, 2)) {
			return xaePvExpr(alAt(sp, 3), nil)
		} else {
			return true
		}
	} else {
		return xaePvExprs(alAt(sp, 1), nil)
	}
}

// Checks forbidden binder names and initializer expressions in `if-some`/`when-some`.
// local
func xaeT18PvSomeBnds(bnds any) bool {
	if (bnds == nil) {
		return true
	} else {
		b := alHead(bnds)
		v := alAt(b, 0)
		if alTruthy(xaePvBadBindP(alStr(v), true)) {
			xaePvForbid(alStr(v))
		} else {
			_ = true
		}
		if (!(alAt(b, 1) == nil)) {
			xaePvDecl(alAt(b, 1))
		} else {
			_ = true
		}
		xaePvExpr(alAt(b, 2), nil)
		return xaeT18PvSomeBnds(alTail(bnds))
	}
}

// Prevalidates `if-match`/`when-match` expressions and record defaults (leaving patterns unwalked as calls).
func xaeT18PvIfmatch(hn string, args any) bool {
	sp := xaeT18ParseIfmatch(hn, args)
	xaePvExpr(alAt(sp, 1), nil)
	xaeT18WalkPatDflts(
		alAt(sp, 0),
		func(e any) any {
			return xaePvExpr(e, nil)
		},
	)
	if alEqual(hn, "if-match") {
		xaePvExpr(alAt(sp, 2), nil)
		if alTruthy(alAt(sp, 3)) {
			return xaePvExpr(alAt(sp, 4), nil)
		} else {
			return true
		}
	} else {
		return xaePvExprs(alAt(sp, 2), nil)
	}
}

// Validates type annotations in `if-some`/`when-some` (typed binders and sub-expressions).
func xaeT18ValidateSomeTypes(hn string, args any, smap any, tpset any, effset any) bool {
	sp := xaeT18ParseSome(hn, args)
	xaeT18ValidateSomeBndsTypes(alAt(sp, 0), smap, tpset, effset)
	if alEqual(hn, "if-some") {
		xaeValidateExprTypes(alAt(sp, 1), smap, tpset, effset)
		if alTruthy(alAt(sp, 2)) {
			return xaeValidateExprTypes(alAt(sp, 3), smap, tpset, effset)
		} else {
			return true
		}
	} else {
		return xaeValidateExprsTypes(alAt(sp, 1), smap, tpset, effset)
	}
}

// Validates optional type annotations and initializers of `if-some`/`when-some` bindings.
// local
func xaeT18ValidateSomeBndsTypes(bnds any, smap any, tpset any, effset any) bool {
	if (bnds == nil) {
		return true
	} else {
		b := alHead(bnds)
		if (!(alAt(b, 1) == nil)) {
			xaeChkNotValuesType(xaeValidateAndExpandType(alAt(b, 1), smap, tpset, effset))
		} else {
			_ = true
		}
		xaeValidateExprTypes(alAt(b, 2), smap, tpset, effset)
		return xaeT18ValidateSomeBndsTypes(alTail(bnds), smap, tpset, effset)
	}
}

// Validates type annotations in `if-match`/`when-match` expressions and pattern defaults.
func xaeT18ValidateIfmatchTypes(hn string, args any, smap any, tpset any, effset any) bool {
	sp := xaeT18ParseIfmatch(hn, args)
	xaeValidateExprTypes(alAt(sp, 1), smap, tpset, effset)
	xaeT18WalkPatDflts(
		alAt(sp, 0),
		func(e any) any {
			return xaeValidateExprTypes(e, smap, tpset, effset)
		},
	)
	if alEqual(hn, "if-match") {
		xaeValidateExprTypes(alAt(sp, 2), smap, tpset, effset)
		if alTruthy(alAt(sp, 3)) {
			return xaeValidateExprTypes(alAt(sp, 4), smap, tpset, effset)
		} else {
			return true
		}
	} else {
		return xaeValidateExprsTypes(alAt(sp, 2), smap, tpset, effset)
	}
}

// Module-rewrites a `(record ...)` pattern: qualifies defaults in enclosing `base-lex`, leaves keys literal, binds puns/vars.
func xaeT18ModRwRecPat(args any, baseLex any, env any, pvars any, acc any) any {
	if (!pairp(args)) {
		return alCons(reverse(acc), pvars)
	} else {
		el := alHead(args)
		if (pairp(el) && alTruthy(xaeProperListP(el))) {
			n := xaeProperListLenLoop(el, 0)
			k := alHead(el)
			if ((n == 1) && symbolp(k) && (!(k == nil)) && alTruthy(xaeT15KwSymP(stringDowncase(alStr(k))))) {
				ks := alStr(k)
				blow := stringDowncase(alSub(ks, 1, alLen(ks)))
				return xaeT18ModRwRecPat(
					alTail(args),
					baseLex,
					env,
					func() any { if (alEqual(blow, "_") || alEqual(blow, "t") || alEqual(blow, "nil")) { return pvars }; return alPut(pvars, blow, true) }(),
					alCons(el, acc),
				)
			} else if ((n == 2) && (!alTruthy(xaeT18OptKwP(alHead(alTail(el)))))) {
				r1 := xaeModSubpatEval(alHead(alTail(el)), nil, env, pvars, baseLex)
				return xaeT18ModRwRecPat(alTail(args), baseLex, env, alTail(r1), alCons([]any{k, alHead(r1)}, acc))
			} else if ((n == 3) && alTruthy(xaeT18OptKwP(alHead(alTail(el))))) {
				r1 := xaeModSubpatEval(nth(2, el), nil, env, pvars, baseLex)
				return xaeT18ModRwRecPat(
					alTail(args),
					baseLex,
					env,
					alTail(r1),
					alCons([]any{k, alHead(alTail(el)), alHead(r1)}, acc),
				)
			} else if ((n == 4) && alTruthy(xaeT18OptKwP(alHead(alTail(el))))) {
				bx := nth(2, el)
				ndflt := xaeModRwExpr(nth(3, el), baseLex, env)
				np := func() any {
					if (symbolp(bx) && (!(bx == nil))) {
						blow := stringDowncase(alStr(bx))
						if (alEqual(blow, "_") || alEqual(blow, "t") || alEqual(blow, "nil")) {
							return pvars
						} else {
							return alPut(pvars, blow, true)
						}
					} else {
						return pvars
					}
				}()
				return xaeT18ModRwRecPat(
					alTail(args),
					baseLex,
					env,
					np,
					alCons([]any{k, alHead(alTail(el)), bx, ndflt}, acc),
				)
			} else {
				return xaeT18ModRwRecPat(alTail(args), baseLex, env, pvars, alCons(el, acc))
			}
		} else {
			return xaeT18ModRwRecPat(alTail(args), baseLex, env, pvars, alCons(el, acc))
		}
	}
}

// Module-rewrites `if-some`/`when-some` bindings sequentially and scopes binders over then/body only (not else).
func xaeT18ModRwSome(hd any, hn string, args any, lex any, env any) any {
	bnds := alHead(args)
	isIf := alEqual(hn, "if-some")
	if (!(pairp(bnds) && alTruthy(xaeProperListP(bnds)))) {
		return alCons(hd, xaeModRwExprs(args, lex, env))
	} else if symbolp(alHead(bnds)) {
		if (xaeProperListLenLoop(bnds, 0) == 2) {
			ne := xaeModRwExpr(alHead(alTail(bnds)), lex, env)
			nlex := alPut(lex, stringDowncase(alStr(alHead(bnds))), true)
			nb := []any{alHead(bnds), ne}
			if alTruthy(isIf) {
				nt := xaeModRwExpr(alHead(alTail(args)), nlex, env)
				if pairp(alTail(alTail(args))) {
					return []any{hd, nb, nt, xaeModRwExpr(nth(2, args), lex, env)}
				} else {
					return []any{hd, nb, nt}
				}
			} else {
				return alCons(hd, alCons(nb, xaeModRwExprs(alTail(args), nlex, env)))
			}
		} else {
			return alCons(hd, xaeModRwExprs(args, lex, env))
		}
	} else {
		br := xaeModRwLetBnds(bnds, lex, lex, true, env, nil)
		rbnds := alHead(br)
		blex := alTail(br)
		if alTruthy(isIf) {
			nt := xaeModRwExpr(alHead(alTail(args)), blex, env)
			if pairp(alTail(alTail(args))) {
				return []any{hd, rbnds, nt, xaeModRwExpr(nth(2, args), lex, env)}
			} else {
				return []any{hd, rbnds, nt}
			}
		} else {
			return alCons(hd, alCons(rbnds, xaeModRwExprs(alTail(args), blex, env)))
		}
	}
}

// Module-rewrites `if-match`/`when-match` (pat binders scope over then/body only, never else).
func xaeT18ModRwIfmatch(hd any, hn string, args any, lex any, env any) any {
	isIf := alEqual(hn, "if-match")
	pr := xaeModPatEval(alHead(args), nil, env, lex)
	npat := alHead(pr)
	clex := alTail(pr)
	ne := xaeModRwExpr(alHead(alTail(args)), lex, env)
	if alTruthy(isIf) {
		nt := xaeModRwExpr(nth(2, args), clex, env)
		if pairp(alTail(alTail(alTail(args)))) {
			return []any{hd, npat, ne, nt, xaeModRwExpr(nth(3, args), lex, env)}
		} else {
			return []any{hd, npat, ne, nt}
		}
	} else {
		return alCons(hd, alCons(npat, alCons(ne, xaeModRwExprs(alTail(alTail(args)), clex, env))))
	}
}

// Macro-expands record pattern defaults in `pat` under enclosing `lex` without touching keys or types.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT18MacExpPat(pat any, mmap any, lex any, mid any, tot any, menv any) any {
	if ((!pairp(pat)) || (!symbolp(alHead(pat)))) {
		return alValues(pat, mid, tot)
	} else if (alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit"))) {
		return alValues(pat, mid, tot)
	} else if alTruthy(xaeT18TyPatP(pat)) {
		if (pairp(alTail(pat)) && pairp(alTail(alTail(pat)))) {
			np, m1, t1 := xaeT18MacExpPat(alHead(alTail(pat)), mmap, lex, mid, tot, menv)
			return alValues(alCons(alHead(pat), alCons(np, alTail(alTail(pat)))), m1, t1)
		} else {
			return alValues(pat, mid, tot)
		}
	} else if alTruthy(xaeT18RecPatP(pat)) {
		nf, m1, t1 := xaeT18MacExpRecArgs(alTail(pat), mmap, lex, mid, tot, menv, nil)
		return alValues(alCons(alHead(pat), nf), m1, t1)
	} else {
		ns, m1, t1 := xaeT18MacExpPatList(alTail(pat), mmap, lex, mid, tot, menv, nil)
		return alValues(alCons(alHead(pat), ns), m1, t1)
	}
}

// Helper macro-expanding record field sub-patterns and default expressions.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT18MacExpRecArgs(args any, mmap any, lex any, mid any, tot any, menv any, acc any) (any, any, any) {
	if (!pairp(args)) {
		return reverse(acc), mid, tot
	} else {
		el := alHead(args)
		if (pairp(el) && alTruthy(xaeProperListP(el))) {
			n := xaeProperListLenLoop(el, 0)
			if ((n == 2) && (!alTruthy(xaeT18OptKwP(alHead(alTail(el)))))) {
				np, m1, t1 := xaeT18MacExpPat(alHead(alTail(el)), mmap, lex, mid, tot, menv)
				return xaeT18MacExpRecArgs(alTail(args), mmap, lex, m1, t1, menv, alCons([]any{alHead(el), np}, acc))
			} else if ((n == 3) && alTruthy(xaeT18OptKwP(alHead(alTail(el))))) {
				np, m1, t1 := xaeT18MacExpPat(nth(2, el), mmap, lex, mid, tot, menv)
				return xaeT18MacExpRecArgs(
					alTail(args),
					mmap,
					lex,
					m1,
					t1,
					menv,
					alCons([]any{alHead(el), alHead(alTail(el)), np}, acc),
				)
			} else if ((n == 4) && alTruthy(xaeT18OptKwP(alHead(alTail(el))))) {
				nd, m1, t1 := xaeMacExpExpr(nth(3, el), mmap, lex, 0, mid, tot, menv)
				return xaeT18MacExpRecArgs(
					alTail(args),
					mmap,
					lex,
					m1,
					t1,
					menv,
					alCons([]any{alHead(el), alHead(alTail(el)), nth(2, el), nd}, acc),
				)
			} else {
				return xaeT18MacExpRecArgs(alTail(args), mmap, lex, mid, tot, menv, alCons(el, acc))
			}
		} else {
			return xaeT18MacExpRecArgs(alTail(args), mmap, lex, mid, tot, menv, alCons(el, acc))
		}
	}
}

// Helper macro-expanding a list of sub-patterns.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT18MacExpPatList(ps any, mmap any, lex any, mid any, tot any, menv any, acc any) (any, any, any) {
	if (!pairp(ps)) {
		return reverse(acc), mid, tot
	} else {
		np, m1, t1 := xaeT18MacExpPat(alHead(ps), mmap, lex, mid, tot, menv)
		return xaeT18MacExpPatList(alTail(ps), mmap, lex, m1, t1, menv, alCons(np, acc))
	}
}

// Macro-expands `if-some`/`when-some` bindings and branches with proper sequential lexical shadowing.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT18MacExpSome(hd any, hn string, args any, mmap any, lex any, mid any, tot any, menv any) any {
	bnds := alHead(args)
	isIf := alEqual(hn, "if-some")
	if (!(pairp(bnds) && alTruthy(xaeProperListP(bnds)))) {
		na, m1, t1 := xaeMacExpList(args, mmap, lex, mid, tot, menv, nil)
		return alValues(alCons(hd, na), m1, t1)
	} else if (symbolp(alHead(bnds)) && (xaeProperListLenLoop(bnds, 0) == 2)) {
		ne, m1, t1 := xaeMacExpExpr(alHead(alTail(bnds)), mmap, lex, 0, mid, tot, menv)
		nlex := alPut(lex, stringDowncase(alStr(alHead(bnds))), true)
		nb := []any{alHead(bnds), ne}
		if alTruthy(isIf) {
			nt, m2, t2 := xaeMacExpExpr(alHead(alTail(args)), mmap, nlex, 0, m1, t1, menv)
			if pairp(alTail(alTail(args))) {
				nel, m3, t3 := xaeMacExpExpr(nth(2, args), mmap, lex, 0, m2, t2, menv)
				return alValues([]any{hd, nb, nt, nel}, m3, t3)
			} else {
				return alValues([]any{hd, nb, nt}, m2, t2)
			}
		} else {
			nbody, m2, t2 := xaeMacExpList(alTail(args), mmap, nlex, m1, t1, menv, nil)
			return alValues(alCons(hd, alCons(nb, nbody)), m2, t2)
		}
	} else {
		nb, blex, m1, t1 := xaeMacExpLetBnds(bnds, mmap, lex, lex, true, mid, tot, menv, nil)
		if alTruthy(isIf) {
			nt, m2, t2 := xaeMacExpExpr(alHead(alTail(args)), mmap, blex, 0, m1, t1, menv)
			if pairp(alTail(alTail(args))) {
				nel, m3, t3 := xaeMacExpExpr(nth(2, args), mmap, lex, 0, m2, t2, menv)
				return alValues([]any{hd, nb, nt, nel}, m3, t3)
			} else {
				return alValues([]any{hd, nb, nt}, m2, t2)
			}
		} else {
			nbody, m2, t2 := xaeMacExpList(alTail(args), mmap, blex, m1, t1, menv, nil)
			return alValues(alCons(hd, alCons(nb, nbody)), m2, t2)
		}
	}
}

// Macro-expands `if-match`/`when-match` scrutinee, pattern defaults, and branches under pattern shadowing.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT18MacExpIfmatch(hd any, hn string, args any, mmap any, lex any, mid any, tot any, menv any) (any, any, any) {
	isIf := alEqual(hn, "if-match")
	npat, m0, t0 := xaeT18MacExpPat(alHead(args), mmap, lex, mid, tot, menv)
	ne, m1, t1 := xaeMacExpExpr(alHead(alTail(args)), mmap, lex, 0, m0, t0, menv)
	nlex := xaeMacClausePatLex(npat, lex)
	if alTruthy(isIf) {
		nt, m2, t2 := xaeMacExpExpr(nth(2, args), mmap, nlex, 0, m1, t1, menv)
		if pairp(alTail(alTail(alTail(args)))) {
			nel, m3, t3 := xaeMacExpExpr(nth(3, args), mmap, lex, 0, m2, t2, menv)
			return []any{hd, npat, ne, nt, nel}, m3, t3
		} else {
			return []any{hd, npat, ne, nt}, m2, t2
		}
	} else {
		nbody, m2, t2 := xaeMacExpList(alTail(alTail(args)), mmap, nlex, m1, t1, menv, nil)
		return alCons(hd, alCons(npat, alCons(ne, nbody))), m2, t2
	}
}

// Pushes macro-use work items for record defaults nested in `pat` onto `stk` under enclosing `lex`.
func xaeT18MacUsesPatDflts(pat any, lex any, stk any) any {
	if ((!pairp(pat)) || (!symbolp(alHead(pat)))) {
		return stk
	} else if (alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit"))) {
		return stk
	} else if alTruthy(xaeT18TyPatP(pat)) {
		if (pairp(alTail(pat)) && pairp(alTail(alTail(pat)))) {
			return xaeT18MacUsesPatDflts(alHead(alTail(pat)), lex, stk)
		} else {
			return stk
		}
	} else if alTruthy(xaeT18RecPatP(pat)) {
		return xaeT18MacUsesRecDflts(alTail(pat), lex, stk)
	} else {
		return xaeT18MacUsesPatsDflts(alTail(pat), lex, stk)
	}
}

// Helper pushing default expressions from record field patterns onto the macro-use stack.
// local
func xaeT18MacUsesRecDflts(args any, lex any, stk any) any {
	if (!pairp(args)) {
		return stk
	} else {
		el := alHead(args)
		s1 := func() any {
			if (pairp(el) && alTruthy(xaeProperListP(el))) {
				n := xaeProperListLenLoop(el, 0)
				if ((n == 2) && (!alTruthy(xaeT18OptKwP(alHead(alTail(el)))))) {
					return xaeT18MacUsesPatDflts(alHead(alTail(el)), lex, stk)
				} else if ((n == 3) && alTruthy(xaeT18OptKwP(alHead(alTail(el))))) {
					return xaeT18MacUsesPatDflts(nth(2, el), lex, stk)
				} else if ((n == 4) && alTruthy(xaeT18OptKwP(alHead(alTail(el))))) {
					return alCons(alCons(nth(3, el), lex), stk)
				} else {
					return stk
				}
			} else {
				return stk
			}
		}()
		return xaeT18MacUsesRecDflts(alTail(args), lex, s1)
	}
}

// Helper pushing default expressions from a list of sub-patterns onto the macro-use stack.
// local
func xaeT18MacUsesPatsDflts(ps any, lex any, stk any) any {
	if (!pairp(ps)) {
		return stk
	} else {
		return xaeT18MacUsesPatsDflts(alTail(ps), lex, xaeT18MacUsesPatDflts(alHead(ps), lex, stk))
	}
}

// Pushes macro-use work items for `if-some`/`when-some` onto `rem`.
func xaeT18MacUsesSome(hn string, tl any, lex any, rem any) any {
	bnds := alHead(tl)
	isIf := alEqual(hn, "if-some")
	if (!(pairp(bnds) && alTruthy(xaeProperListP(bnds)))) {
		return xaeMacPushLex(tl, lex, rem)
	} else if (symbolp(alHead(bnds)) && (xaeProperListLenLoop(bnds, 0) == 2)) {
		nlex := alPut(lex, stringDowncase(alStr(alHead(bnds))), true)
		r1 := alCons(alCons(alHead(alTail(bnds)), lex), rem)
		if alTruthy(isIf) {
			r2 := alCons(alCons(alHead(alTail(tl)), nlex), r1)
			if pairp(alTail(alTail(tl))) {
				return alCons(alCons(nth(2, tl), lex), r2)
			} else {
				return r2
			}
		} else {
			return xaeMacPushLex(alTail(tl), nlex, r1)
		}
	} else {
		pr := xaeMacUsesLetBnds(bnds, lex, lex, true, rem)
		if alTruthy(isIf) {
			r1 := alCons(alCons(alHead(alTail(tl)), alTail(pr)), alHead(pr))
			if pairp(alTail(alTail(tl))) {
				return alCons(alCons(nth(2, tl), lex), r1)
			} else {
				return r1
			}
		} else {
			return xaeMacPushLex(alTail(tl), alTail(pr), alHead(pr))
		}
	}
}

// Pushes macro-use work items for `if-match`/`when-match` (including record defaults) onto `rem`.
func xaeT18MacUsesIfmatch(hn string, tl any, lex any, rem any) any {
	pat := alHead(tl)
	isIf := alEqual(hn, "if-match")
	nlex := xaeMacClausePatLex(pat, lex)
	r0 := xaeT18MacUsesPatDflts(pat, lex, alCons(alCons(alHead(alTail(tl)), lex), rem))
	if alTruthy(isIf) {
		r1 := alCons(alCons(nth(2, tl), nlex), r0)
		if pairp(alTail(alTail(alTail(tl)))) {
			return alCons(alCons(nth(3, tl), lex), r1)
		} else {
			return r1
		}
	} else {
		return xaeMacPushLex(alTail(alTail(tl)), nlex, r0)
	}
}

// Maps `xae-smv-plug` over expanded `or` alternatives of a `(: p T)` sub-pattern without touching `T`.
// local
func xaeT18PlugTyAlts(hd any, alts any, tail any, ctx any, acc any) any {
	if (alts == nil) {
		return reverse(acc)
	} else {
		return xaeT18PlugTyAlts(
			hd,
			alTail(alts),
			tail,
			ctx,
			alCons(xaeSmvPlug(alCons(hd, alCons(alHead(alts), tail)), ctx), acc),
		)
	}
}

// Finds the leftmost `or` inside `(: p T)`'s `p` only (ignoring `T`), else continues `xae-smv-find-or-cont`.
func xaeT18SmvFindOrTy(cur any, ctx any) any {
	if (pairp(alTail(cur)) && pairp(alTail(alTail(cur)))) {
		alts := xaeSmvFindOr(alHead(alTail(cur)), nil)
		if (alts == nil) {
			return xaeSmvFindOrCont(cur, ctx)
		} else {
			return xaeT18PlugTyAlts(alHead(cur), alts, alTail(alTail(cur)), ctx, nil)
		}
	} else {
		return xaeSmvFindOrCont(cur, ctx)
	}
}

// Rebuilds a record pattern for each expanded `or` alternative in one field slot and plugs into `ctx`.
// local
func xaeT18PlugRecAlts(hd any, prevRev any, fieldFn any, alts any, rest any, ctx any, acc any) any {
	if (alts == nil) {
		return reverse(acc)
	} else {
		nrec := alCons(hd, xaeRevOnto(prevRev, alCons(fieldFn(alHead(alts)), rest)))
		return xaeT18PlugRecAlts(
			hd,
			prevRev,
			fieldFn,
			alTail(alts),
			rest,
			ctx,
			alCons(xaeSmvPlug(nrec, ctx), acc),
		)
	}
}

// Searches `req`/`opt` sub-patterns of a `(record ...)` pattern for a leftmost `or`, skipping keys and defaults.
// local
func xaeT18SmvFindOrRecLoop(hd any, xs any, prevRev any, cur any, ctx any) any {
	if (!pairp(xs)) {
		return xaeSmvFindOrCont(cur, ctx)
	} else {
		el := alHead(xs)
		rest := alTail(xs)
		if (pairp(el) && alTruthy(xaeProperListP(el))) {
			n := xaeProperListLenLoop(el, 0)
			if ((n == 2) && (!alTruthy(xaeT18OptKwP(alHead(alTail(el)))))) {
				alts := xaeSmvFindOr(alHead(alTail(el)), nil)
				if (alts == nil) {
					return xaeT18SmvFindOrRecLoop(hd, rest, alCons(el, prevRev), cur, ctx)
				} else {
					return xaeT18PlugRecAlts(
						hd,
						prevRev,
						func(a any) any {
							return []any{alHead(el), a}
						},
						alts,
						rest,
						ctx,
						nil,
					)
				}
			} else if ((n == 3) && alTruthy(xaeT18OptKwP(alHead(alTail(el))))) {
				alts := xaeSmvFindOr(nth(2, el), nil)
				if (alts == nil) {
					return xaeT18SmvFindOrRecLoop(hd, rest, alCons(el, prevRev), cur, ctx)
				} else {
					return xaeT18PlugRecAlts(
						hd,
						prevRev,
						func(a any) any {
							return []any{alHead(el), alHead(alTail(el)), a}
						},
						alts,
						rest,
						ctx,
						nil,
					)
				}
			} else {
				return xaeT18SmvFindOrRecLoop(hd, rest, alCons(el, prevRev), cur, ctx)
			}
		} else {
			return xaeT18SmvFindOrRecLoop(hd, rest, alCons(el, prevRev), cur, ctx)
		}
	}
}

// Entry point for `xae-smv-find-or` on `(record ...)` patterns.
func xaeT18SmvFindOrRec(cur any, ctx any) any {
	return xaeT18SmvFindOrRecLoop(alHead(cur), alTail(cur), nil, cur, ctx)
}

// Finds the first dyn trait name inside `raw-ty`, looking through type aliases, `?`, `or`, and `u` (never into containers).
func xaeT18bDynTraitIn(rawTy any, smap any, tpset any, depth int64) any {
	if ((rawTy == nil) || (depth > 32)) {
		return nil
	} else {
		ty := xaeExpandType(rawTy, smap, tpset, map[any]any{}, map[any]any{})
		if alTruthy(xaeT18bDynFormP(ty)) {
			sp := func() any { if pairp(alTail(ty)) { return xaeT18bTryParseDynSpec(alHead(alTail(ty))) }; return nil }()
			if (sp == nil) {
				return nil
			} else {
				return alAt(sp, 0)
			}
		} else if (pairp(ty) && symbolp(alHead(ty)) && (!(alHead(ty) == nil))) {
			hs := stringDowncase(alStr(alHead(ty)))
			if (alEqual(hs, "?") && pairp(alTail(ty))) {
				return xaeT18bDynTraitIn(alHead(alTail(ty)), smap, tpset, alWrap((depth + 1)))
			} else if (alEqual(hs, "or") || alEqual(hs, "u")) {
				return xaeT18bDynTraitInList(alTail(ty), smap, tpset, alWrap((depth + 1)))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Scans union member types for the first dyn trait name.
// local
func xaeT18bDynTraitInList(ts any, smap any, tpset any, depth int64) any {
	if (!pairp(ts)) {
		return nil
	} else {
		hit := xaeT18bDynTraitIn(alHead(ts), smap, tpset, depth)
		if (!(hit == nil)) {
			return hit
		} else {
			return xaeT18bDynTraitInList(alTail(ts), smap, tpset, depth)
		}
	}
}

// Returns the trait name when `raw-ty` is purely `(dyn T)` (or nullable `(? (dyn T))`), never a multi-member union.
// local
func xaeT18bPureDynTrait(rawTy any, smap any, tpset any, depth int64) any {
	if ((rawTy == nil) || (depth > 32)) {
		return nil
	} else {
		ty := xaeExpandType(rawTy, smap, tpset, map[any]any{}, map[any]any{})
		if alTruthy(xaeT18bDynFormP(ty)) {
			sp := func() any { if pairp(alTail(ty)) { return xaeT18bTryParseDynSpec(alHead(alTail(ty))) }; return nil }()
			if (sp == nil) {
				return nil
			} else {
				return alAt(sp, 0)
			}
		} else if (pairp(ty) &&
			symbolp(alHead(ty)) &&
			(!(alHead(ty) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(ty))), "?") &&
			pairp(alTail(ty))) {
			return xaeT18bPureDynTrait(alHead(alTail(ty)), smap, tpset, alWrap((depth + 1)))
		} else {
			return nil
		}
	}
}

// Raises the compiler-parity static opacity diagnostic naming the current function (when inside one) and trait `tn`.
// local
func xaeT18bOpaqueErr(tn string, ctx any) any {
	fnm := alVecGetOr(ctx, 4, nil)
	return xaeRaise(alCat("Type error", func() any { if (fnm == nil) { return "" }; return alCat(" in ", fnm) }(), ": dyn values are opaque; call a trait method of ", tn))
}

// Checks that no argument at index `i < lim` has a statically dyn type.
// local
func xaeT18bChkOpaqueArgs(args any, i int64, lim int64, env any, tpset any, ctx any) bool {
	if ((!pairp(args)) || (i >= lim)) {
		return true
	} else {
		ty := xaeT18bInferTy(alHead(args), env, tpset, ctx)
		tn := xaeT18bDynTraitIn(ty, alAt(ctx, 0), tpset, 0)
		if (!(tn == nil)) {
			return xaeT18bOpaqueErr(tn, ctx)
		} else {
			return xaeT18bChkOpaqueArgs(alTail(args), alWrap((i + 1)), lim, env, tpset, ctx)
		}
	}
}

// Checks that no key argument (even positions) of a `(map k v ...)` literal has a statically dyn type.
// local
func xaeT18bChkOpaqueKeys(args any, env any, tpset any, ctx any) bool {
	if (!pairp(args)) {
		return true
	} else {
		ty := xaeT18bInferTy(alHead(args), env, tpset, ctx)
		tn := xaeT18bDynTraitIn(ty, alAt(ctx, 0), tpset, 0)
		if (!(tn == nil)) {
			return xaeT18bOpaqueErr(tn, ctx)
		} else {
			return xaeT18bChkOpaqueKeys(
				func() any { if pairp(alTail(args)) { return alTail(alTail(args)) }; return nil }(),
				env,
				tpset,
				ctx,
			)
		}
	}
}

// Enforces `(dyn Trait)` opacity on builtin calls, mirroring the compiler's `xa-trdyn-bi-opaque`.
func xaeT18bChkBiOpaque(h string, args any, env any, tpset any, ctx any) bool {
	if (alHas(env, h) ||
		alHas(alAt(ctx, 1), h) ||
		alHas(alAt(ctx, 2), h) ||
		alHas(alAt(ctx, 3), h) ||
		(!(xaeTraitOfMethod(h, alAt(ctx, 0)) == nil))) {
		return true
	} else if (alEqual(h, "funcall") && pairp(args) && symbolp(alHead(args)) && (!(alHead(args) == nil))) {
		return xaeT18bChkBiOpaque(stringDowncase(alStr(alHead(args))), alTail(args), env, tpset, ctx)
	} else if (alEqual(h, "at") ||
		alEqual(h, "vec-ref") ||
		alEqual(h, "elt") ||
		alEqual(h, "nth") ||
		alEqual(h, "len") ||
		alEqual(h, "vec-len") ||
		alEqual(h, "length") ||
		alEqual(h, "equal") ||
		alEqual(h, "eq") ||
		alEqual(h, "=") ||
		alEqual(h, "hash") ||
		alEqual(h, "vec->list") ||
		alEqual(h, "vec-slice") ||
		alEqual(h, "vec-sub") ||
		alEqual(h, "vec-append") ||
		alEqual(h, "vec-take") ||
		alEqual(h, "vec-drop") ||
		alEqual(h, "vec-tail") ||
		alEqual(h, "vec-copy") ||
		alEqual(h, "vec-concat") ||
		alEqual(h, "pvec-ref") ||
		alEqual(h, "pvec-get") ||
		alEqual(h, "pvec-get-or") ||
		alEqual(h, "pvec-len") ||
		alEqual(h, "slice") ||
		alEqual(h, "sub") ||
		alEqual(h, "car") ||
		alEqual(h, "cdr") ||
		alEqual(h, "first") ||
		alEqual(h, "rest") ||
		alEqual(h, "reverse") ||
		alEqual(h, "string-length") ||
		alEqual(h, "aref")) {
		return xaeT18bChkOpaqueArgs(args, 0, 1000, env, tpset, ctx)
	} else if (alEqual(h, "put") ||
		alEqual(h, "get") ||
		alEqual(h, "get-or") ||
		alEqual(h, "map-get") ||
		alEqual(h, "map-get-or") ||
		alEqual(h, "map-put") ||
		alEqual(h, "has") ||
		alEqual(h, "map-has") ||
		alEqual(h, "del") ||
		alEqual(h, "map-del") ||
		alEqual(h, "vec-set") ||
		alEqual(h, "vec-get-or")) {
		return xaeT18bChkOpaqueArgs(args, 0, 2, env, tpset, ctx)
	} else if (alEqual(h, "vec-push") || alEqual(h, "pvec-push") || alEqual(h, "pvec-set")) {
		return xaeT18bChkOpaqueArgs(args, 0, 1, env, tpset, ctx)
	} else if alEqual(h, "pmap-vec") {
		if (pairp(args) && pairp(alTail(args))) {
			return xaeT18bChkOpaqueArgs(alTail(args), 0, 1, env, tpset, ctx)
		} else {
			return true
		}
	} else if alEqual(h, "pfold") {
		if (pairp(args) &&
			pairp(alTail(args)) &&
			pairp(alTail(alTail(args))) &&
			pairp(alTail(alTail(alTail(args))))) {
			return xaeT18bChkOpaqueArgs(alTail(alTail(alTail(args))), 0, 1, env, tpset, ctx)
		} else {
			return true
		}
	} else if alEqual(h, "map") {
		return xaeT18bChkOpaqueKeys(args, env, tpset, ctx)
	} else {
		return true
	}
}

// True when `raw-ty` (expanded, peeling `?` and `or`) contains a `vec`, `vector`, or `tuple` type pattern member.
// local
func xaeT18bTyVecLikeP(rawTy any, smap any, tpset any, depth int64) bool {
	if ((rawTy == nil) || (depth > 32)) {
		return nil
	} else {
		ty := xaeExpandType(rawTy, smap, tpset, map[any]any{}, map[any]any{})
		if (symbolp(ty) && (!(ty == nil))) {
			s := stringDowncase(alStr(ty))
			return (alEqual(s, "vec") || alEqual(s, "vector") || alEqual(s, "tuple"))
		} else if (pairp(ty) && symbolp(alHead(ty)) && (!(alHead(ty) == nil))) {
			hs := stringDowncase(alStr(alHead(ty)))
			if (alEqual(hs, "vec") || alEqual(hs, "vector") || alEqual(hs, "tuple")) {
				return true
			} else if (alEqual(hs, "?") && pairp(alTail(ty))) {
				return xaeT18bTyVecLikeP(alHead(alTail(ty)), smap, tpset, alWrap((depth + 1)))
			} else if alEqual(hs, "or") {
				return xaeT18bTyVecLikeListP(alTail(ty), smap, tpset, alWrap((depth + 1)))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Scans a union member list for any vec/vector/tuple member.
// local
func xaeT18bTyVecLikeListP(ts any, smap any, tpset any, depth int64) bool {
	if (!pairp(ts)) {
		return nil
	} else if alTruthy(xaeT18bTyVecLikeP(alHead(ts), smap, tpset, depth)) {
		return true
	} else {
		return xaeT18bTyVecLikeListP(alTail(ts), smap, tpset, depth)
	}
}

// True when `raw-ty` expands to a structural `(record ...)` or `map` type that can never match a pure `(dyn T)`.
// local
func xaeT18bTyRecOrMapP(rawTy any, smap any, tpset any) bool {
	ty := xaeExpandType(rawTy, smap, tpset, map[any]any{}, map[any]any{})
	if (symbolp(ty) && (!(ty == nil))) {
		return alEqual(stringDowncase(alStr(ty)), "map")
	} else if (pairp(ty) && symbolp(alHead(ty)) && (!(alHead(ty) == nil))) {
		hs := stringDowncase(alStr(alHead(ty)))
		return (alTruthy(xaeT15RecordHeadP(hs)) || alEqual(hs, "map"))
	} else {
		return nil
	}
}

// Recursively checks `pat` against scrutinee type `sty` for forged dyn tags, opaque vector/literal patterns,
// impossible record patterns, and nested sub-pattern opacity (`cons`, `list`, `vec`, `record`, struct/ADT, `:`, `or`).
func xaeT18bChkPatOpaque(pat any, sty any, armIdx int64, smap any, tpset any, ctx any) bool {
	dynTn := xaeT18bDynTraitIn(sty, smap, tpset, 0)
	pureTn := xaeT18bPureDynTrait(sty, smap, tpset, 0)
	if vecp(pat) {
		if alTruthy(xaeT18bHasForgedDynP(pat)) {
			return xaeRaise("Type error: dyn values are built only by pack-dyn")
		} else if (!(dynTn == nil)) {
			return xaeT18bOpaqueErr(dynTn, ctx)
		} else {
			return true
		}
	} else if (!(pairp(pat) && symbolp(alHead(pat)) && (!(alHead(pat) == nil)))) {
		return true
	} else {
		hn := stringDowncase(alStr(alHead(pat)))
		fnm := alVecGetOr(ctx, 4, nil)
		if alEqual(hn, "quote") {
			if alTruthy(xaeT18bHasForgedDynP(alTail(pat))) {
				return xaeRaise("Type error: dyn values are built only by pack-dyn")
			} else {
				return true
			}
		} else if alEqual(hn, "__xa_vec_lit") {
			if alTruthy(xaeT18bHasForgedDynP(alTail(pat))) {
				return xaeRaise("Type error: dyn values are built only by pack-dyn")
			} else if (!(dynTn == nil)) {
				return xaeT18bOpaqueErr(dynTn, ctx)
			} else {
				return true
			}
		} else if alEqual(hn, "or") {
			return xaeT18bChkPatsOpaque(alTail(pat), sty, armIdx, smap, tpset, ctx)
		} else if alEqual(hn, "vec") {
			if (!(dynTn == nil)) {
				return xaeT18bOpaqueErr(dynTn, ctx)
			} else {
				return xaeT18bChkVecSubpats(alTail(pat), sty, armIdx, smap, tpset, ctx)
			}
		} else if (alEqual(hn, ":") && pairp(alTail(pat)) && pairp(alTail(alTail(pat)))) {
			sub := alHead(alTail(pat))
			rty := nth(2, pat)
			if ((!(dynTn == nil)) && alTruthy(xaeT18bTyVecLikeP(rty, smap, tpset, 0))) {
				return xaeT18bOpaqueErr(dynTn, ctx)
			} else if ((!(pureTn == nil)) && alTruthy(xaeT18bTyRecOrMapP(rty, smap, tpset))) {
				return xaeRaise(alCat("Type error", func() any { if (fnm == nil) { return "" }; return alCat(" in ", fnm) }(), ": match arm ", alStr(armIdx), " (", xaeFormatSexp(pat), ") can never match struct: dyn:", xaeT18bDynNom(pureTn)))
			} else {
				return xaeT18bChkPatOpaque(sub, sty, armIdx, smap, tpset, ctx)
			}
		} else if alEqual(hn, "record") {
			if (!(pureTn == nil)) {
				return xaeRaise(alCat("Type error", func() any { if (fnm == nil) { return "" }; return alCat(" in ", fnm) }(), ": match arm ", alStr(armIdx), " (", xaeFormatSexp(pat), ") can never match struct: dyn:", xaeT18bDynNom(pureTn)))
			} else {
				return xaeT18bChkRecSubpats(alTail(pat), sty, armIdx, smap, tpset, ctx)
			}
		} else {
			return xaeT18bChkNestedPat(hn, alTail(pat), sty, armIdx, smap, tpset, ctx)
		}
	}
}

// Applies `xae-t18b-chk-pat-opaque` across every alternative of an `or` pattern.
// local
func xaeT18bChkPatsOpaque(ps any, sty any, armIdx int64, smap any, tpset any, ctx any) bool {
	if (!pairp(ps)) {
		return true
	} else {
		xaeT18bChkPatOpaque(alHead(ps), sty, armIdx, smap, tpset, ctx)
		return xaeT18bChkPatsOpaque(alTail(ps), sty, armIdx, smap, tpset, ctx)
	}
}

// Checks paired sub-patterns against corresponding element types (or nil when the type list ends).
// local
func xaeT18bChkZipPats(ps any, ts any, armIdx int64, smap any, tpset any, ctx any) bool {
	if (!pairp(ps)) {
		return true
	} else {
		xaeT18bChkPatOpaque(
			alHead(ps),
			func() any { if pairp(ts) { return alHead(ts) }; return nil }(),
			armIdx,
			smap,
			tpset,
			ctx,
		)
		return xaeT18bChkZipPats(
			alTail(ps),
			func() any { if pairp(ts) { return alTail(ts) }; return nil }(),
			armIdx,
			smap,
			tpset,
			ctx,
		)
	}
}

// Checks every sub-pattern in `ps` against one uniform element type `ety`.
// local
func xaeT18bChkAllPats(ps any, ety any, armIdx int64, smap any, tpset any, ctx any) bool {
	if (!pairp(ps)) {
		return true
	} else {
		xaeT18bChkPatOpaque(alHead(ps), ety, armIdx, smap, tpset, ctx)
		return xaeT18bChkAllPats(alTail(ps), ety, armIdx, smap, tpset, ctx)
	}
}

// Descends into `(vec p ...)` sub-patterns using element/tuple types from expanded `sty`.
// local
func xaeT18bChkVecSubpats(ps any, sty any, armIdx int64, smap any, tpset any, ctx any) bool {
	u := func() any { if (sty == nil) { return nil }; return xaeExpandType(xaeT12UnwrapOpt(sty), smap, tpset, map[any]any{}, map[any]any{}) }()
	ch := func() any { if (pairp(u) && symbolp(alHead(u)) && (!(alHead(u) == nil))) { return xaeUnbangTypeStr(alHead(u)) }; return "" }()
	if ((alEqual(ch, "vec") || alEqual(ch, "vector")) && pairp(alTail(u))) {
		return xaeT18bChkAllPats(ps, alHead(alTail(u)), armIdx, smap, tpset, ctx)
	} else if alEqual(ch, "tuple") {
		return xaeT18bChkZipPats(ps, alTail(u), armIdx, smap, tpset, ctx)
	} else {
		return xaeT18bChkAllPats(ps, nil, armIdx, smap, tpset, ctx)
	}
}

// Descends into `(record f ...)` field sub-patterns using field types from an expanded record or map `sty`.
// local
func xaeT18bChkRecSubpats(fargs any, sty any, armIdx int64, smap any, tpset any, ctx any) bool {
	if (!pairp(fargs)) {
		return true
	} else {
		u := func() any { if (sty == nil) { return nil }; return xaeExpandType(xaeT12UnwrapOpt(sty), smap, tpset, map[any]any{}, map[any]any{}) }()
		ch := func() any { if (pairp(u) && symbolp(alHead(u)) && (!(alHead(u) == nil))) { return xaeUnbangTypeStr(alHead(u)) }; return "" }()
		rfs := func() any { if alTruthy(xaeT15RecordHeadP(ch)) { return alAt(xaeT15ParseRecord(u), 1) }; return nil }()
		mvt := func() any { if (alEqual(ch, "map") && pairp(alTail(alTail(u)))) { return []any{alSym("?"), nth(2, u)} }; return nil }()
		return xaeT18bChkRecFargs(fargs, rfs, mvt, armIdx, smap, tpset, ctx)
	}
}

// Walks raw record pattern entries checking `(:k sub)` and `(:k :opt sub)` sub-patterns against their field types.
// local
func xaeT18bChkRecFargs(fargs any, rfs any, mvt any, armIdx int64, smap any, tpset any, ctx any) bool {
	if (!pairp(fargs)) {
		return true
	} else {
		el := alHead(fargs)
		if (pairp(el) && alTruthy(xaeProperListP(el)) && symbolp(alHead(el)) && (!(alHead(el) == nil))) {
			n := xaeProperListLenLoop(el, 0)
			kw := stringDowncase(alStr(alHead(el)))
			ft0 := func() any { if (rfs == nil) { return mvt }; return xaeT18bRecFty(rfs, kw, nil) }()
			if ((n == 2) && (!alTruthy(xaeT18OptKwP(alHead(alTail(el)))))) {
				xaeT18bChkPatOpaque(alHead(alTail(el)), ft0, armIdx, smap, tpset, ctx)
			} else if ((n == 3) && alTruthy(xaeT18OptKwP(alHead(alTail(el))))) {
				xaeT18bChkPatOpaque(
					nth(2, el),
					func() any { if (ft0 == nil) { return nil }; return []any{alSym("?"), ft0} }(),
					armIdx,
					smap,
					tpset,
					ctx,
				)
			} else {
				_ = true
			}
		} else {
			_ = true
		}
		return xaeT18bChkRecFargs(alTail(fargs), rfs, mvt, armIdx, smap, tpset, ctx)
	}
}

// Descends into `cons`, `list`, and struct/ADT constructor sub-patterns using component types from expanded `sty`.
// local
func xaeT18bChkNestedPat(hn string, args any, sty any, armIdx int64, smap any, tpset any, ctx any) bool {
	u := func() any { if (sty == nil) { return nil }; return xaeExpandType(xaeT12UnwrapOpt(sty), smap, tpset, map[any]any{}, map[any]any{}) }()
	ch := func() any { if (pairp(u) && symbolp(alHead(u)) && (!(alHead(u) == nil))) { return xaeUnbangTypeStr(alHead(u)) }; return "" }()
	if (alEqual(hn, "cons") && pairp(args) && pairp(alTail(args))) {
		if (alEqual(ch, "list") && pairp(alTail(u))) {
			xaeT18bChkPatOpaque(alHead(args), alHead(alTail(u)), armIdx, smap, tpset, ctx)
			return xaeT18bChkPatOpaque(alHead(alTail(args)), u, armIdx, smap, tpset, ctx)
		} else if (alEqual(ch, "pair") && pairp(alTail(alTail(u)))) {
			xaeT18bChkPatOpaque(alHead(args), alHead(alTail(u)), armIdx, smap, tpset, ctx)
			return xaeT18bChkPatOpaque(alHead(alTail(args)), nth(2, u), armIdx, smap, tpset, ctx)
		} else {
			return xaeT18bChkAllPats(args, nil, armIdx, smap, tpset, ctx)
		}
	} else if alEqual(hn, "list") {
		return xaeT18bChkAllPats(
			args,
			func() any { if (alEqual(ch, "list") && pairp(alTail(u))) { return alHead(alTail(u)) }; return nil }(),
			armIdx,
			smap,
			tpset,
			ctx,
		)
	} else {
		sctors := alAt(ctx, 2)
		mp := xaeSplitModPrefix(hn)
		crec := alOr(
			alGet(sctors, alCat(alHead(mp), "make-", alTail(mp))),
			func() any {
				return alGet(sctors, hn)
			},
		)
		ftys := func() any {
			if (crec == nil) {
				return nil
			} else if (pairp(alAt(crec, 1)) &&
				pairp(u) &&
				alEqual(ch, alAt(crec, 0)) &&
				(xaeProperListLenLoop(alAt(crec, 1), 0) == xaeProperListLenLoop(alTail(u), 0))) {
				return xaeT15SubstManyList(
					alAt(crec, 2),
					xaeT18bZipBinds(alAt(crec, 1), alTail(u), map[any]any{}),
					nil,
				)
			} else {
				return alAt(crec, 2)
			}
		}()
		return xaeT18bChkZipPats(args, ftys, armIdx, smap, tpset, ctx)
	}
}

