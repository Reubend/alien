// [Alien pure view (go) | 235 fns, 0 structs | 0 effectful]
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

// Test whether a string appears in a list of strings (used for reserved-name and capability-list checks).
func xaAirLCmodInStrListP(s string, xs XaAirLStrList) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(s, alHead(xs)) {
		return true
	} else {
		return xaAirLCmodInStrListP(s, alTail(xs))
	}
}

// Convert a compiler-module `struct:<name>` type string into its runtime tag symbol name `__struct_<name>`.
func xaAirLCmodTagSymName(pt string) string {
	low := stringDowncase(pt)
	if ((alLen(low) >= 7) && alEqual(alSub(low, 0, 7), "struct:")) {
		return alCat("__struct_", alSub(low, 7, alLen(low)))
	} else {
		return alCat("__struct_", low)
	}
}

// Collapse a function body expression list into a single expression (wrapping multi-form bodies in `progn`).
func xaAirLCmodBodyExpr(body []any) any {
	if (body == nil) {
		return nil
	} else if (alTail(body) == nil) {
		return alHead(body)
	} else {
		return alCons(alSym("progn"), body)
	}
}

// Tail-recursively parse a non-empty unsigned decimal integer string, returning `nil` on invalid characters.
func xaAirLParseUintLoop(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			return xaAirLParseUintLoop(s, alWrap((i + 1)), n, alWrap((alWrap((acc * 10)) + alWrap((c - 48)))))
		} else {
			return nil
		}
	}
}

// Parse a non-empty unsigned decimal string into an integer, or `nil` if empty or non-decimal.
func xaAirLParseUint(s any) any {
	if (stringp(s) && (alLen(s) > 0)) {
		return xaAirLParseUintLoop(s, 0, alLen(s), 0)
	} else {
		return nil
	}
}

// Strip one or more leading `"opt:"` prefixes from a normalized optional runtime type string.
func xaAirLStripOptPfx(s any) any {
	if (stringp(s) && (alLen(s) >= 5) && alEqual(alSub(s, 0, 4), "opt:")) {
		return xaAirLStripOptPfx(alSub(s, 4, alLen(s)))
	} else {
		return s
	}
}

// True when string `s` starts with prefix `p` and carries at least one byte after it.
func xaAirLVnPfxP(s any, p any) any {
	return ((alLen(s) > alLen(p)) && alEqual(alSub(s, 0, alLen(p)), p))
}

// Pair a length-indexed descriptor's AIR kind with the fixed length parsed from its `<N>` suffix, or nil
// when the suffix is not a decimal count.
func xaAirLVnMk(kind any, ns any) any {
	if alTruthy(xaVecnSymSuffixP(ns)) {
		return alCons(kind, nil)
	} else {
		n := xaAirLParseUint(ns)
		if (n == nil) {
			return nil
		} else {
			return alCons(kind, n)
		}
	}
}

// Split a Wave-T9B length-indexed vector descriptor (`"vecn:4"`, `"f64vn:16"`, `"i64vn:15"`, `"f32vn:8"`,
// `"i32vn:4"`, `"u8vn:16"`) into `(air-kind . N)`; nil for every other normalized type code. `"vecn:<N>"` is a
// plain boxed vector (subtag 104) of exactly `N` elements, exactly the shape `"tup:<N>"` already describes.
func xaAirLVnSpec(pt any) any {
	if (!stringp(pt)) {
		return nil
	} else if alTruthy(xaAirLVnPfxP(pt, "vecn:")) {
		return xaAirLVnMk("vec", alSub(pt, 5, alLen(pt)))
	} else if alTruthy(xaAirLVnPfxP(pt, "f64vn:")) {
		return xaAirLVnMk("f64-vec", alSub(pt, 6, alLen(pt)))
	} else if alTruthy(xaAirLVnPfxP(pt, "i64vn:")) {
		return xaAirLVnMk("i64-vec", alSub(pt, 6, alLen(pt)))
	} else if alTruthy(xaAirLVnPfxP(pt, "f32vn:")) {
		return xaAirLVnMk("f32-vec", alSub(pt, 6, alLen(pt)))
	} else if alTruthy(xaAirLVnPfxP(pt, "i32vn:")) {
		return xaAirLVnMk("i32-vec", alSub(pt, 6, alLen(pt)))
	} else if alTruthy(xaAirLVnPfxP(pt, "u8vn:")) {
		return xaAirLVnMk("u8-vec", alSub(pt, 5, alLen(pt)))
	} else {
		return nil
	}
}

// True for a typed (non plain-vector) length-indexed guard descriptor `(tvec <air-kind> N)`.
func xaAirLGkTvecP(gk any) any {
	return (pairp(gk) && alEq(alHead(gk), alSym("tvec")))
}

// Synthesize an inline primitive predicate expression for the inner type of an `"opt:<inner>"` guard.
func xaAirLCmodPrimGuardExpr(varSym any, pt any) any {
	if alEqual(pt, "i64") {
		return []any{alSym("__xa_fixp"), varSym}
	} else if (alEqual(pt, "int") || alEqual(pt, "integer")) {
		return []any{
			alSym("and"),
			[]any{alSym("__xa_b_numberp"), varSym},
			[]any{alSym("__xa_b_not"), []any{alSym("__xa_b_f64p"), varSym}},
		}
	} else if (alEqual(pt, "num") || alEqual(pt, "number")) {
		return []any{alSym("or"), []any{alSym("__xa_b_numberp"), varSym}, []any{alSym("__xa_b_f64p"), varSym}}
	} else if alEqual(pt, "f64") {
		return []any{alSym("__xa_b_f64p"), varSym}
	} else if alEqual(pt, "str") {
		return []any{alSym("__xa_b_stringp"), varSym}
	} else if alEqual(pt, "sym") {
		return []any{alSym("__xa_b_symbolp"), varSym}
	} else if alTruthy(xaSymLitP(pt)) {
		return xaSymGuardAst(varSym, xaSymLitName(pt))
	} else if alEqual(pt, "pair") {
		return []any{alSym("__xa_b_pairp"), varSym}
	} else if alEqual(pt, "list") {
		return []any{alSym("or"), []any{alSym("__xa_b_null"), varSym}, []any{alSym("__xa_b_pairp"), varSym}}
	} else if alEqual(pt, "fn") {
		return []any{alSym("__xa_b_functionp"), varSym}
	} else if alEqual(pt, "vec") {
		return []any{alSym("__xa_b_vecp"), varSym}
	} else if alEqual(pt, "map") {
		return []any{alSym("__xa_b_mapp"), varSym}
	} else if alEqual(pt, "slice") {
		return []any{alSym("__xa_b_slicep"), varSym}
	} else if alEqual(pt, "strbuf") {
		return []any{alSym("__xa_b_strbufp"), varSym}
	} else if alEqual(pt, "ext-bytes") {
		return []any{alSym("__xa_b_ext-bytes-p"), varSym}
	} else if alEqual(pt, "mut-bytes") {
		return []any{alSym("__xa_b_mut-bytes-p"), varSym}
	} else if alEqual(pt, "pid") {
		return []any{alSym("__xa_b_pidp"), varSym}
	} else if alEqual(pt, "future") {
		return []any{alSym("__xa_b_futurep"), varSym}
	} else if alEqual(pt, "i64-vec") {
		return []any{alSym("__xa_b_i64-vecp"), varSym}
	} else if alEqual(pt, "f64-vec") {
		return []any{alSym("__xa_b_f64-vecp"), varSym}
	} else if alEqual(pt, "f32-vec") {
		return []any{alSym("__xa_b_f32-vecp"), varSym}
	} else if alEqual(pt, "i32-vec") {
		return []any{alSym("__xa_b_i32-vecp"), varSym}
	} else if alEqual(pt, "u8-vec") {
		return []any{alSym("__xa_b_u8-vecp"), varSym}
	} else {
		return nil
	}
}

// Synthesize a source-level runtime guard expression for non-optional complex types (`pvec`, `tup:<N>`,
// the Wave-T9B length-indexed vector descriptors, boxed/raw structs, and ADTs). `future` and `strbuf` use
// scalar `h.check`, preserving the entry binding's ownership facts.
func xaAirLCmodStructGuardNonopt(varSym any, pt any, cmod any) any {
	if (!stringp(pt)) {
		return nil
	} else if alTruthy(xaTypRecCodeP(pt)) {
		return xaRecPredCall(varSym, pt, cmod)
	} else if alTruthy(xaSymLitP(pt)) {
		return xaSymGuardAst(varSym, xaSymLitName(pt))
	} else if (!(xaAirLVnSpec(pt) == nil)) {
		sp := xaAirLVnSpec(pt)
		if alEqual(alHead(sp), "vec") {
			return xaVecnGuardAndLen(
				[]any{alSym("__xa_plain_vec_p"), varSym},
				[]any{alSym("__xa_b_vec-len"), varSym},
				alTail(sp),
			)
		} else {
			return xaVecnGuardAndLen(
				xaAirLCmodPrimGuardExpr(varSym, alHead(sp)),
				[]any{alSym("__xa_b_len"), varSym},
				alTail(sp),
			)
		}
	} else if ((alLen(pt) >= 5) && alEqual(alSub(pt, 0, 4), "tup:")) {
		n := xaAirLParseUint(alSub(pt, 4, alLen(pt)))
		if (n == nil) {
			return nil
		} else {
			return []any{
				alSym("and"),
				[]any{alSym("__xa_plain_vec_p"), varSym},
				[]any{alSym("__xa_b_fx="), []any{alSym("__xa_b_vec-len"), varSym}, n},
			}
		}
	} else if alEqual(pt, "pvec") {
		return []any{
			alSym("and"),
			[]any{alSym("__xa_plain_vec_p"), varSym},
			[]any{alSym("__xa_b_fx="), []any{alSym("__xa_b_vec-len"), varSym}, 5},
			[]any{
				alSym("__xa_b_eq"),
				[]any{alSym("__xa_b_vec-ref"), varSym, 0},
				[]any{alSym("quote"), alSym("__pvec")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("__air_pcnt"), []any{alSym("__xa_b_vec-ref"), varSym, 1}},
					[]any{alSym("__air_pshf"), []any{alSym("__xa_b_vec-ref"), varSym, 2}},
					[]any{alSym("__air_proot"), []any{alSym("__xa_b_vec-ref"), varSym, 3}},
					[]any{alSym("__air_ptail"), []any{alSym("__xa_b_vec-ref"), varSym, 4}},
				},
				[]any{
					alSym("and"),
					[]any{alSym("__xa_fixp"), alSym("__air_pcnt")},
					[]any{alSym("__xa_b_fx>="), alSym("__air_pcnt"), 0},
					[]any{alSym("__xa_b_fx<="), alSym("__air_pcnt"), 1152921504606846975},
					[]any{alSym("__xa_fixp"), alSym("__air_pshf")},
					[]any{alSym("__xa_b_fx>="), alSym("__air_pshf"), 5},
					[]any{alSym("__xa_b_fx<="), alSym("__air_pshf"), 60},
					[]any{
						alSym("if"),
						[]any{alSym("__xa_b_fx="), alSym("__air_pshf"), 60},
						true,
						[]any{
							alSym("__xa_b_fx="),
							[]any{
								alSym("__xa_b_fxand"),
								[]any{alSym("__xa_b_fxshr"), 37191016277640224, alSym("__air_pshf")},
								1,
							},
							1,
						},
					},
					[]any{alSym("__xa_b_vecp"), alSym("__air_ptail")},
					[]any{alSym("__xa_b_fx="), []any{alSym("__xa_b_vec-len"), alSym("__air_ptail")}, 32},
					[]any{
						alSym("or"),
						[]any{alSym("__xa_b_null"), alSym("__air_proot")},
						[]any{
							alSym("and"),
							[]any{alSym("__xa_b_vecp"), alSym("__air_proot")},
							[]any{alSym("__xa_b_fx="), []any{alSym("__xa_b_vec-len"), alSym("__air_proot")}, 32},
						},
					},
				},
			},
		}
	} else {
		nf := xaTypStructNf(pt, cmod)
		if numberp(nf) {
			tsym := alSym(xaAirLCmodTagSymName(pt))
			if (alTruthy(xaTypStructAllF64P(pt, cmod)) && (nf >= 1)) {
				return []any{alSym("__xa_raw_f64_struct_p"), varSym, nf, []any{alSym("quote"), tsym}}
			} else if (alTruthy(xaTypStructAllI64P(pt, cmod)) && (nf >= 1)) {
				return []any{alSym("__xa_raw_i64_struct_p"), varSym, nf, []any{alSym("quote"), tsym}}
			} else {
				return []any{
					alSym("and"),
					[]any{alSym("__xa_plain_vec_p"), varSym},
					[]any{alSym("__xa_b_fx="), []any{alSym("__xa_b_vec-len"), varSym}, (nf + 1)},
					[]any{
						alSym("__xa_b_eq"),
						[]any{alSym("__xa_b_vec-ref"), varSym, 0},
						[]any{alSym("quote"), tsym},
					},
				}
			}
		} else if ((!(xaTypDataRec(pt, cmod) == nil)) || ((alLen(pt) >= 4) && alEqual(alSub(pt, 0, 4), "adt:"))) {
			dpt := func() any { if ((alLen(pt) >= 4) && alEqual(alSub(pt, 0, 4), "adt:")) { return alCat("data:", alSub(pt, 4, alLen(pt))) }; return pt }()
			drec := xaTypDataRec(dpt, cmod)
			if (drec == nil) {
				return nil
			} else {
				base := alHead(drec)
				nvars := xaListLen(nth(1, drec))
				return []any{
					alSym("and"),
					[]any{alSym("__xa_plain_vec_p"), varSym},
					[]any{alSym("__xa_b_fx>="), []any{alSym("__xa_b_vec-len"), varSym}, 1},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("__air_tag"), []any{alSym("__xa_b_vec-ref"), varSym, 0}}},
						[]any{
							alSym("or"),
							[]any{
								alSym("and"),
								[]any{alSym("__xa_fixp"), alSym("__air_tag")},
								[]any{alSym("__xa_b_fx>="), alSym("__air_tag"), base},
								[]any{alSym("__xa_b_fx<"), alSym("__air_tag"), (base + nvars)},
							},
							[]any{
								alSym("and"),
								[]any{alSym("__xa_b_numberp"), alSym("__air_tag")},
								[]any{alSym("__xa_b_>="), alSym("__air_tag"), base},
								[]any{alSym("__xa_b_<"), alSym("__air_tag"), (base + nvars)},
							},
						},
					},
				}
			}
		} else {
			return nil
		}
	}
}

// True for a normalized union type `(cons 'or members)`: a value satisfying any member satisfies the union.
func xaAirLTyOrP(pt any) any {
	return (pairp(pt) && alEq(alHead(pt), alSym("or")))
}

// True for a normalized nullable type `(cons 'opt inner)`.
func xaAirLTyOptP(pt any) any {
	return (pairp(pt) && alEq(alHead(pt), alSym("opt")))
}

// Inner type of a normalized nullable type, accepting both the dotted `(cons 'opt inner)` spelling and the
// `(list 'opt inner)` one.
func xaAirLTyOptInner(pt any) any {
	d := alTail(pt)
	if (!pairp(d)) {
		return d
	} else if (alEq(alHead(d), alSym("or")) || alEq(alHead(d), alSym("opt"))) {
		return d
	} else if (alTail(d) == nil) {
		return alHead(d)
	} else {
		return d
	}
}

// Worklist flattening of a normalized union or nullable type into `(nullable . member-types)`: nested
// `(or ...)` members collapse into one list and every `(opt ...)` or `"opt:<inner>"` member contributes a
// single `nil` short-circuit, so one guard chain covers the whole type.
func xaAirLTyFlattenLoop(stk any, nullable any, acc any) any {
	if (stk == nil) {
		return alCons(nullable, reverse(acc))
	} else if alTruthy(xaAirLTyOrP(alHead(stk))) {
		ms := alTail(alHead(stk))
		if alTruthy(xaAirProperListP(ms)) {
			return xaAirLTyFlattenLoop(xaAppendFast(ms, alTail(stk)), nullable, acc)
		} else {
			return xaAirLTyFlattenLoop(alTail(stk), nullable, alCons(0, acc))
		}
	} else if alTruthy(xaAirLTyOptP(alHead(stk))) {
		return xaAirLTyFlattenLoop(alCons(xaAirLTyOptInner(alHead(stk)), alTail(stk)), true, acc)
	} else if (stringp(alHead(stk)) && (alLen(alHead(stk)) >= 5) && alEqual(alSub(alHead(stk), 0, 4), "opt:")) {
		return xaAirLTyFlattenLoop(alCons(xaAirLStripOptPfx(alHead(stk)), alTail(stk)), true, acc)
	} else {
		return xaAirLTyFlattenLoop(alTail(stk), nullable, alCons(alHead(stk), acc))
	}
}

// Flatten a normalized union or nullable type into `(nullable . member-types)`.
func xaAirLTyFlatten(pt any) any {
	return xaAirLTyFlattenLoop([]any{pt}, nil, nil)
}

// Source-level guard expression for one flattened union member: `1` is a fixnum, a primitive type its own
// predicate (a `!T` unique annotation guards as its base type), and anything else its struct, ADT, `pvec` or
// tuple shape check (nil when it has no guard).
func xaAirLCmodMemberGuardExpr(varSym any, m any, cmod any) any {
	if alEqual(m, 1) {
		return []any{alSym("__xa_fixp"), varSym}
	} else if (!stringp(m)) {
		return nil
	} else {
		b := func() any { if ((alLen(m) > 1) && (alAt(m, 0) == 33)) { return alSub(m, 1, alLen(m)) }; return m }()
		return alOr(
			xaAirLCmodPrimGuardExpr(varSym, b),
			func() any {
				return xaAirLCmodStructGuardNonopt(varSym, b, cmod)
			},
		)
	}
}

// Guard expressions of all union members in order, or nil as soon as one member has no synthesizable guard:
// an unguardable member makes the union unconstrained, so no guard may be emitted for it at all.
func xaAirLCmodOrGuardLoop(varSym any, ms any, cmod any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		g := xaAirLCmodMemberGuardExpr(varSym, alHead(ms), cmod)
		if (g == nil) {
			return nil
		} else {
			return xaAirLCmodOrGuardLoop(varSym, alTail(ms), cmod, alCons(g, acc))
		}
	}
}

// Synthesize a source-level runtime guard expression for a normalized string type code (`opt:<inner>`,
// `tup:<N>`, `pvec`, struct or ADT).
func xaAirLCmodStrGuardExpr(varSym any, pt any, cmod any) any {
	if ((alLen(pt) >= 5) && alEqual(alSub(pt, 0, 4), "opt:")) {
		inner := xaAirLStripOptPfx(pt)
		ig := alOr(
			xaAirLCmodPrimGuardExpr(varSym, inner),
			func() any {
				return xaAirLCmodStructGuardNonopt(varSym, inner, cmod)
			},
		)
		if (ig == nil) {
			return nil
		} else {
			return []any{alSym("or"), []any{alSym("__xa_b_null"), varSym}, ig}
		}
	} else {
		return xaAirLCmodStructGuardNonopt(varSym, pt, cmod)
	}
}

// Synthesize a source-level runtime guard expression validating a struct, ADT, `pvec`, `future`,
// `tup:<N>`, `opt:<inner>`, `(or ...)` union, or `(opt ...)` nullable value.
func xaAirLCmodStructGuardExpr(varSym any, pt any, cmod any) any {
	if stringp(pt) {
		return xaAirLCmodStrGuardExpr(varSym, pt, cmod)
	} else if (alTruthy(xaAirLTyOrP(pt)) || alTruthy(xaAirLTyOptP(pt))) {
		fl := xaAirLTyFlatten(pt)
		gs := xaAirLCmodOrGuardLoop(varSym, alTail(fl), cmod, nil)
		if (gs == nil) {
			return nil
		} else if (alHead(fl) == nil) {
			if (alTail(gs) == nil) {
				return alHead(gs)
			} else {
				return alCons(alSym("or"), gs)
			}
		} else {
			return alCons(alSym("or"), alCons([]any{alSym("__xa_b_null"), varSym}, gs))
		}
	} else {
		return nil
	}
}

// Wrap a compiler-module function body in a `let` checking its struct/ADT return guard before returning.
func xaAirLCmodWrapRetGuard(body any, rtype any, cmod any) any {
	g := xaAirLCmodStructGuardExpr(alSym("__air_ret"), rtype, cmod)
	if (g == nil) {
		return body
	} else {
		return []any{
			[]any{
				alSym("let"),
				[]any{[]any{alSym("__air_ret"), xaAirLCmodBodyExpr(body)}},
				[]any{alSym("if"), g, alSym("__air_ret"), []any{alSym("__xa_b_error"), "Runtime type error\n"}},
			},
		}
	}
}

// Check whether any parameter in a compiler-module function signature requires a synthesized struct/ADT/union
// runtime guard.
func xaAirLCmodHasStructParamP(ptypes any, cmod any) any {
	if (ptypes == nil) {
		return nil
	} else {
		pt := alHead(ptypes)
		if (!(xaAirLCmodStructGuardExpr(alSym("p"), pt, cmod) == nil)) {
			return true
		} else {
			return xaAirLCmodHasStructParamP(alTail(ptypes), cmod)
		}
	}
}

// Zip parameter symbols with their declared types in reverse order for inside-out guard wrapping.
func xaAirLCmodRevParamTypes(params []any, ptypes []any, pacc []any, tacc []any) struct{ Head []any; Tail []any } {
	if (params == nil) {
		return struct{ Head []any; Tail []any }{Head: pacc, Tail: tacc}
	} else {
		pt := func() any { if pairp(ptypes) { return alHead(ptypes) }; return 0 }()
		npt := func() any { if pairp(ptypes) { return alTail(ptypes) }; return nil }()
		return xaAirLCmodRevParamTypes(alTail(params), npt, alCons(alHead(params), pacc), alCons(pt, tacc))
	}
}

// Wrap a function body in nested `if` runtime struct/ADT parameter guards preserving left-to-right check order.
func xaAirLCmodWrapParamGuardsRev(rparams []any, rptypes []any, body []any, cmod any) []any {
	if ((rparams == nil) || (rptypes == nil)) {
		return body
	} else {
		p := alHead(rparams)
		pt := alHead(rptypes)
		g0 := xaRecParamGuardRefine(p, pt, xaAirLCmodStructGuardExpr(p, pt, cmod))
		g := xaVecnJoinGuard(g0, xaVecnParamLenGuard(p, pt, alTail(rparams), alTail(rptypes)))
		nbody := func() any {
			if (g == nil) {
				return body
			} else {
				return []any{
					[]any{
						alSym("if"),
						g,
						xaAirLCmodBodyExpr(body),
						[]any{alSym("__xa_b_error"), "Runtime type error\n"},
					},
				}
			}
		}()
		return xaAirLCmodWrapParamGuardsRev(alTail(rparams), alTail(rptypes), nbody, cmod)
	}
}

// The struct/ADT and linear-length guards are emitted as source calls to pure `__xa_b_*` aliases and special forms
// (and bind `__air_ret`/`__air_tag`). A user parameter with one of these names would capture them, so such params
// are alpha-renamed first; the self-tail guard bypass (`xa-air-l-s1-pure-p`) also reads this list as the pure set.
func xaAirLCmodGuardReservedNames() XaAirLStrList {
	return []any{
		"__xa_b_vecp",
		"__xa_b_vec-len",
		"__xa_b_vec-ref",
		"__xa_b_eq",
		"__xa_b_fx=",
		"__xa_b_fx>=",
		"__xa_b_fx<=",
		"__xa_b_fx<",
		"__xa_fixp",
		"__xa_b_numberp",
		"__xa_b_>=",
		"__xa_b_<",
		"__xa_b_<=",
		"__xa_b_fxand",
		"__xa_b_fxshr",
		"__xa_b_null",
		"__xa_b_f64p",
		"__xa_b_stringp",
		"__xa_b_symbolp",
		"__xa_b_pairp",
		"__xa_b_not",
		"__xa_b_=",
		"__xa_b_+",
		"__xa_b_*",
		"__xa_b_fx-",
		"__xa_b_fxmod",
		"__xa_b_fx/",
		"__xa_b_functionp",
		"__xa_b_mapp",
		"__xa_b_slicep",
		"__xa_b_strbufp",
		"__xa_b_ext-bytes-p",
		"__xa_b_mut-bytes-p",
		"__xa_b_pidp",
		"__xa_b_futurep",
		"__xa_b_i64-vecp",
		"__xa_b_f64-vecp",
		"__xa_b_f32-vecp",
		"__xa_b_i32-vecp",
		"__xa_b_u8-vecp",
		"__xa_b_len",
		"__xa_b_map-has",
		"__xa_b_map-get",
		"__xa_b_map-len",
		"__xa_b_fx+",
		"__xa_b_error",
		"and",
		"or",
		"if",
		"let",
		"quote",
		"__air_ret",
		"__air_tag",
		"__air_rv",
		"__air_pcnt",
		"__air_pshf",
		"__air_proot",
		"__air_ptail",
		"__xa_plain_vec_p",
		"__xa_raw_f64_struct_p",
		"__xa_raw_i64_struct_p",
	}
}

// Check whether any parameter name collides with the builtins/temporaries referenced by synthesized
// struct/ADT guards.
func xaAirLCmodAnyReservedParamP(params []any) bool {
	if (params == nil) {
		return nil
	} else if (symbolp(alHead(params)) &&
		alTruthy(xaAirLCmodInStrListP(alStr(alHead(params)), xaAirLCmodGuardReservedNames()))) {
		return true
	} else {
		return xaAirLCmodAnyReservedParamP(alTail(params))
	}
}

// Generate fresh `__xa_gp<idx>` alpha-renamed parameter symbols so guard expressions cannot be shadowed
// by user parameters.
func xaAirLCmodGuardFreshParams(params []any, idx int64, acc XaAirLSymList) XaAirLSymList {
	if (params == nil) {
		return reverse(acc)
	} else {
		return xaAirLCmodGuardFreshParams(
			alTail(params),
			(idx + 1),
			alCons(alSym(alCat("__xa_gp", alStr(idx))), acc),
		)
	}
}

// Recognize a genuine pre-`-O2` generated `__xa_raw_i64_ref` field accessor (whose i64 result can be a bignum,
// skipping a fixnum-only return guard).
func xaAirLCmodRawI64RefP(fname string, body []any, cmod any) bool {
	tt := xaCmodTyptbl(cmod)
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	return xaTypStypesHasRi64RefP(fname, body, st)
}

// Recognize a genuine pre-`-O2` generated raw-i64-struct constructor or single-field `vec-set` updater whose `i64`
// parameters accept bignums within 64-bit range.
func xaAirLCmodRawI64CtorP(fname string, rtype any, body any, cmod any) any {
	if (xaTypStructAllI64P(rtype, cmod) == nil) {
		return nil
	} else {
		tt := xaCmodTyptbl(cmod)
		st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
		return xaTypStypesHasRi64CtorP(fname, body, st)
	}
}

// Map a compiler-module type code (`1` -> `i64`, primitive type string) to a scalar AIR guard name,
// excluding `any`/`bool`/struct/ADT/`pvec`/`tup:`/`opt:`/length-indexed types (`future` uses scalar `h.check`).
func xaAirLCmodTypeSymName(tc any, allowbig any) any {
	if (alTruthy(allowbig) && alEqual(tc, 1)) {
		return nil
	} else if ((tc == nil) || alEqual(tc, 0) || alEqual(tc, "bool") || alEqual(tc, "pvec")) {
		return nil
	} else if alEqual(tc, 1) {
		return "i64"
	} else if (!(xaAirLVnSpec(tc) == nil)) {
		return nil
	} else if alTruthy(xaSymLitP(tc)) {
		return nil
	} else if stringp(tc) {
		if (((alLen(tc) >= 7) && alEqual(alSub(tc, 0, 7), "struct:")) ||
			alTruthy(xaTypRecCodeP(tc)) ||
			((alLen(tc) >= 4) && alEqual(alSub(tc, 0, 4), "adt:")) ||
			((alLen(tc) >= 5) && alEqual(alSub(tc, 0, 4), "tup:")) ||
			((alLen(tc) >= 5) && alEqual(alSub(tc, 0, 4), "opt:"))) {
			return nil
		} else {
			return tc
		}
	} else {
		return nil
	}
}

// Map a type string (stripping any leading `!`) to its canonical AIR guard kind.
func xaAirLCmodGuardKindStr(s any) any {
	if ((alLen(s) > 1) && (alAt(s, 0) == 33)) {
		return xaAirLGuardKindSym(alSub(s, 1, alLen(s)))
	} else {
		return xaAirLGuardKindSym(s)
	}
}

// Validate compiler-module function parameters and pair each name with its scalar AIR guard kind.
func xaAirLCmodCollectParams(ps any, ptypes any, allowbig any, seen any, rawsRev any) any {
	if (ps == nil) {
		return xaAirOk(alCons(reverse(rawsRev), seen))
	} else {
		p := alHead(ps)
		if (!symbolp(p)) {
			return xaAirErr("air-lower: malformed parameter")
		} else {
			nm := xaAirLVarSymStr(p)
			if (nm == nil) {
				return xaAirErr("air-lower: invalid parameter name")
			} else if alTruthy(xaSbHasP(nm, seen)) {
				return xaAirErr(alCat("air-lower: duplicate parameter ", nm))
			} else {
				pt := func() any { if pairp(ptypes) { return alHead(ptypes) }; return 0 }()
				npt := func() any { if pairp(ptypes) { return alTail(ptypes) }; return nil }()
				ts := xaAirLCmodTypeSymName(pt, allowbig)
				gk := func() any { if (ts == nil) { return nil }; return xaAirLCmodGuardKindStr(ts) }()
				return xaAirLCmodCollectParams(
					alTail(ps),
					npt,
					allowbig,
					xaSbPut(nm, true, seen),
					alCons(alCons(nm, gk), rawsRev),
				)
			}
		}
	}
}

// Convert a compiler-module function's list of declared capability strings into an AIR capability bitmask.
func xaAirLCmodCapsMask(dcaps any, mask any) any {
	if (dcaps == nil) {
		return xaAirOk(mask)
	} else {
		raw := alHead(dcaps)
		low := stringDowncase(raw)
		bit := xaAirCapBit(low)
		if alEqual(low, "pure") {
			return xaAirErr("air-lower: !pure is removed; functions are pure by default")
		} else if (bit == 0) {
			return xaAirErr(alCat("air-lower: unknown capability !", raw))
		} else {
			return xaAirLCmodCapsMask(alTail(dcaps), (mask | bit))
		}
	}
}

// Build a non-optional structured return-guard descriptor for structs, `pvec`, `future`, `tup:<N>`, the
// Wave-T9B length-indexed vector descriptors, or ADTs.
func xaAirLCmodStructRetGuardNonopt(pt any, cmod any) any {
	if (!stringp(pt)) {
		return nil
	} else if alTruthy(xaSymLitP(pt)) {
		return []any{alSym("symlit"), xaSymLitName(pt)}
	} else if alTruthy(xaTypRecCodeP(pt)) {
		return []any{alSym("rec"), xaRecCodeCanon(pt), xaRecPredName(pt, cmod)}
	} else if alEqual(pt, "pvec") {
		return []any{alSym("pvec")}
	} else if alEqual(pt, "future") {
		return "future"
	} else if (!(xaAirLVnSpec(pt) == nil)) {
		sp := xaAirLVnSpec(pt)
		if alEqual(alHead(sp), "vec") {
			return []any{alSym("tup"), alTail(sp)}
		} else if (alTail(sp) == nil) {
			return xaAirLCmodGuardKindStr(alHead(sp))
		} else {
			return []any{alSym("tvec"), alHead(sp), alTail(sp)}
		}
	} else if ((alLen(pt) >= 5) && alEqual(alSub(pt, 0, 4), "tup:")) {
		n := xaAirLParseUint(alSub(pt, 4, alLen(pt)))
		if (n == nil) {
			return nil
		} else {
			return []any{alSym("tup"), n}
		}
	} else {
		nf := xaTypStructNf(pt, cmod)
		if numberp(nf) {
			tsym := xaAirLCmodTagSymName(pt)
			if (alTruthy(xaTypStructAllF64P(pt, cmod)) && (nf >= 1)) {
				return []any{alSym("raw-f64-struct"), nf, tsym}
			} else if (alTruthy(xaTypStructAllI64P(pt, cmod)) && (nf >= 1)) {
				return []any{alSym("raw-i64-struct"), nf, tsym}
			} else {
				return []any{alSym("struct"), nf, tsym}
			}
		} else if ((!(xaTypDataRec(pt, cmod) == nil)) || ((alLen(pt) >= 4) && alEqual(alSub(pt, 0, 4), "adt:"))) {
			dpt := func() any { if ((alLen(pt) >= 4) && alEqual(alSub(pt, 0, 4), "adt:")) { return alCat("data:", alSub(pt, 4, alLen(pt))) }; return pt }()
			drec := xaTypDataRec(dpt, cmod)
			if (drec == nil) {
				return nil
			} else {
				return []any{alSym("adt"), alHead(drec), xaListLen(nth(1, drec))}
			}
		} else {
			return nil
		}
	}
}

// Structured guard descriptor for one flattened union member: a scalar AIR kind name, or the composite
// descriptor of a struct, ADT, `pvec` or tuple member (nil when the member has no runtime guard).
func xaAirLCmodMemberRetGuard(m any, cmod any) any {
	if alEqual(m, 1) {
		return "fix"
	} else if (!stringp(m)) {
		return nil
	} else {
		return alOr(xaAirLCmodStructRetGuardNonopt(m, cmod), func() any { return xaAirLCmodGuardKindStr(m) })
	}
}

// Member descriptors of a union in order, or nil as soon as one member has no guard (which leaves the union
// unconstrained, so no guard may be emitted for it).
func xaAirLCmodOrRetGuardLoop(ms any, cmod any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		d := xaAirLCmodMemberRetGuard(alHead(ms), cmod)
		if (d == nil) {
			return nil
		} else {
			return xaAirLCmodOrRetGuardLoop(alTail(ms), cmod, alCons(d, acc))
		}
	}
}

// Build a structured return-guard descriptor for a struct, `pvec`, `future`, `tup:<N>`, `opt:<inner>`, ADT,
// `(or ...)` union, or `(opt ...)` nullable return type.
func xaAirLCmodStructRetGuard(pt any, cmod any) any {
	if (alTruthy(xaAirLTyOrP(pt)) || alTruthy(xaAirLTyOptP(pt))) {
		fl := xaAirLTyFlatten(pt)
		ds := xaAirLCmodOrRetGuardLoop(alTail(fl), cmod, nil)
		if (ds == nil) {
			return nil
		} else if (alHead(fl) == nil) {
			if (alTail(ds) == nil) {
				return alHead(ds)
			} else {
				return alCons(alSym("or"), ds)
			}
		} else {
			return []any{
				alSym("opt"),
				func() any { if (alTail(ds) == nil) { return alHead(ds) }; return alCons(alSym("or"), ds) }(),
			}
		}
	} else if (!stringp(pt)) {
		return nil
	} else if ((alLen(pt) >= 5) && alEqual(alSub(pt, 0, 4), "opt:")) {
		inner := xaAirLStripOptPfx(pt)
		ig := alOr(
			xaAirLCmodStructRetGuardNonopt(inner, cmod),
			func() any {
				return xaAirLGuardKindSym(inner)
			},
		)
		if (ig == nil) {
			return nil
		} else {
			return []any{alSym("opt"), ig}
		}
	} else {
		return xaAirLCmodStructRetGuardNonopt(pt, cmod)
	}
}

// Return type a definition's runtime return guard checks. An unannotated definition's type is only inferred, and
// the checker infers a singleton symbol type (or a closed union of them) for a body returning symbol literals; its
// guard widens to plain `sym` (`(? sym)` when nullable), the guard such a body got before Wave-T12, so a tail call
// to a differently typed callee keeps its constant-space `rt_tail_guard` form. A declared return keeps its exact type.
func xaAirLCmodGuardRetType(fname any, rtype any, cmod any) any {
	if (!(xaCmodDeclaredRetcnt(fname, cmod) == nil)) {
		return rtype
	} else if alTruthy(xaSymLitP(rtype)) {
		return "sym"
	} else if alTruthy(xaTypRecCodeP(rtype)) {
		return "map"
	} else if (stringp(rtype) && (alLen(rtype) >= 8) && alEqual(alSub(rtype, 0, 8), "opt:rec:")) {
		return "opt:map"
	} else if (alTruthy(xaAirLTyOrP(rtype)) ||
		alTruthy(xaAirLTyOptP(rtype)) ||
		(stringp(rtype) && (alLen(rtype) >= 5) && alEqual(alSub(rtype, 0, 4), "opt:"))) {
		fl := xaAirLTyFlatten(rtype)
		if (!alTruthy(xaSymAllLitP(alTail(fl)))) {
			return rtype
		} else if alTruthy(alHead(fl)) {
			return "opt:sym"
		} else {
			return "sym"
		}
	} else {
		return rtype
	}
}

// Convert one compiled-module (`cmod`) function record into an AIR-lowerable def record with struct/ADT
// guards, tracing, and caps.
func xaAirLCmodBuildDef(fname any, frec any, cmod any, ftypes any, fncaps any, tfn any) any {
	if alEqual(fname, "xa-std-lparen") {
		return xaAirOk([]any{"xa-std-lparen", nil, 1, 0, []any{xaStdLparen()}, nil, nil, nil, nil, nil})
	} else if alEqual(fname, "xa-std-rparen") {
		return xaAirOk([]any{"xa-std-rparen", nil, 1, 0, []any{xaStdRparen()}, nil, nil, nil, nil, nil})
	} else {
		oparams0 := nth(2, frec)
		body0 := nth(3, frec)
		obody1 := func() any { if (body0 == nil) { return []any{nil} }; return body0 }()
		fthit := func() any { if (ftypes == nil) { return nil }; return xaSbGet(fname, ftypes) }()
		ptypes := func() any { if (fthit == nil) { return nil }; return alHead(alTail(fthit)) }()
		rtype := func() any { if (fthit == nil) { return 0 }; return xaAirLCmodGuardRetType(fname, alTail(alTail(fthit)), cmod) }()
		sguard := xaAirLCmodStructRetGuard(rtype, cmod)
		symret := func() any { if (sguard == nil) { return xaAirLCmodStructGuardExpr(alSym("__air_ret"), rtype, cmod) }; return nil }()
		guardP := alOr((!(symret == nil)), func() any { return xaAirLCmodHasStructParamP(ptypes, cmod) })
		renameP := alAnd(guardP, func() any { return xaAirLCmodAnyReservedParamP(oparams0) })
		params0 := func() any { if alTruthy(renameP) { return xaAirLCmodGuardFreshParams(oparams0, 0, nil) }; return oparams0 }()
		body1 := func() any { if alTruthy(renameP) { return []any{alCons(alSym("let"), alCons(xaTraceParamBnds(oparams0, params0, nil), obody1))} }; return obody1 }()
		tracedP := alAnd((!(tfn == nil)), func() any { return xaTraceMatchesP(tfn, fname) })
		tr := func() any { if alTruthy(tracedP) { return xaMaybeTraceFn(fname, params0, body1, cmod) }; return alCons(params0, body1) }()
		useParams := alHead(tr)
		body3 := alTail(tr)
		body3r := xaVecnWrapRetGuards(body3, rtype, symret, useParams, ptypes, cmod)
		body4 := func() any {
			if (!alTruthy(guardP)) {
				return body3r
			} else {
				rp := xaAirLCmodRevParamTypes(useParams, ptypes, nil, nil)
				return xaVlinWrapParamGuards(alHead(rp), alTail(rp), body3r, cmod, rtype)
			}
		}()
		body := xaAirLStripContracts(body4)
		allowbig := xaAirLCmodRawI64CtorP(fname, rtype, obody1, cmod)
		pr := xaAirLCmodCollectParams(useParams, ptypes, allowbig, map[any]any{}, nil)
		if alTruthy(xaAirErrP(pr)) {
			return pr
		} else if (xaListLen(useParams) > 1030) {
			return xaAirErr(alCat("air-lower: Too many function parameters (max 1030) in ", fname))
		} else if (body == nil) {
			return xaAirErr(alCat("air-lower: empty body in ", fname))
		} else {
			chit := func() any { if (fncaps == nil) { return nil }; return xaSbGet(fname, fncaps) }()
			cspec := func() any { if ((chit == nil) || (alTail(chit) == nil)) { return nil }; return alTail(chit) }()
			dcaps0 := func() any { if (cspec == nil) { return nil }; return alHead(cspec) }()
			needIo := alAnd(
				(!(tfn == nil)),
				func() any {
					return alOr(tracedP, func() any { return (!alTruthy(xaTraceStdHelperP(fname))) })
				},
			)
			dcaps := func() any { if (alTruthy(needIo) && (xaAirLCmodInStrListP("io", dcaps0) == nil)) { return alCons("io", dcaps0) }; return dcaps0 }()
			cr := func() any { if (dcaps == nil) { return xaAirOk(0) }; return xaAirLCmodCapsMask(dcaps, 0) }()
			if alTruthy(xaAirErrP(cr)) {
				return cr
			} else {
				pinfo := xaAirLFinalizeParamsLoop(alHead(alTail(pr)), alTail(alTail(pr)), 0, nil, nil, nil)
				rsymStr := func() any {
					if (!(sguard == nil)) {
						return nil
					} else if (alEqual(rtype, 1) && alTruthy(xaAirLCmodRawI64RefP(fname, obody1, cmod))) {
						return nil
					} else if ((alEqual(rtype, 0) ||
							alEqual(rtype, "bool") ||
							alTruthy(xaAirLTyOrP(rtype)) ||
							alTruthy(xaAirLTyOptP(rtype))) &&
						alEqual(xaCmodDeclaredRetcnt(fname, cmod), 1)) {
						return "any"
					} else {
						return xaAirLCmodTypeSymName(rtype, nil)
					}
				}()
				hasRet := ((!(sguard == nil)) || (!(rsymStr == nil)))
				rgk := func() any {
					if (!(sguard == nil)) {
						return sguard
					} else if alTruthy(hasRet) {
						return xaAirLCmodGuardKindStr(rsymStr)
					} else {
						return nil
					}
				}()
				rguards := func() any { if (rgk == nil) { return nil }; return []any{rgk} }()
				fbipPn := xaAirLCmodFbipSlot(fname, nth(2, pinfo), cmod)
				kst := xaAppendFast(
					func() any { if alTruthy(guardP) { return xaAirLCmodRawStructParams(useParams, ptypes, cmod, nil) }; return nil }(),
					xaAirLCmodUniqParams(fname, useParams, cmod),
				)
				sgi := func() any { if (alTruthy(guardP) && (!alTruthy(tracedP))) { return []any{body3r, useParams, ptypes, xaAirLCmodParamDescs(useParams, ptypes, cmod, nil), rtype} }; return nil }()
				return xaAirOk(
					xaDwsDefWithInfo(
						[]any{
							fname,
							nth(0, pinfo),
							1,
							alTail(cr),
							body,
							nil,
							nth(1, pinfo),
							rguards,
							hasRet,
							nth(2, pinfo),
							fbipPn,
							kst,
							sgi,
						},
						fname,
						cmod,
					),
				)
			}
		}
	}
}

// FBIP def slot `(rlin-names mlin-names [uret-tbl])`: the `-O2` linear-ownership parameter names, plus the module's
// uniqueness table when any definition declares a `!T` signature, so a `!T`-returning call result updates in place.
func xaAirLCmodFbipSlot(fname any, pnames any, cmod any) any {
	pn := func() any { if alTruthy(xaCmodO2P(cmod)) { return xaAirLCmodFbipPnamesLoop(fname, pnames, cmod, nil, nil) }; return nil }()
	ut := xaCmodUtbl(cmod)
	uret := func() any { if ((!(ut == nil)) && alTruthy(xaSbHasP(" ?has_uniq", ut))) { return ut }; return nil }()
	if (uret == nil) {
		return pn
	} else if (pn == nil) {
		return []any{nil, nil, uret}
	} else {
		return []any{nth(0, pn), nth(1, pn), uret}
	}
}

// Unique (`!T`) parameters `(pname uniq base)` of a definition from the uniqueness table (whose checker guarantees
// affine use), for in-place updates (`xa-air-l-fbip-upd-lbl`).
func xaAirLCmodUniqParams(fname any, params any, cmod any) any {
	uhit := xaUqUtblGet(fname, xaCmodUtbl(cmod))
	if ((uhit == nil) || (!pairp(alTail(uhit)))) {
		return nil
	} else {
		return xaAirLCmodUniqParamsLoop(params, alHead(alTail(uhit)), nil)
	}
}

// Zip parameter names with their unique container kinds.
func xaAirLCmodUniqParamsLoop(params any, puniqs any, acc any) any {
	if ((params == nil) || (!pairp(puniqs))) {
		return reverse(acc)
	} else {
		pn := func() any { if symbolp(alHead(params)) { return alStr(alHead(params)) }; return alHead(params) }()
		return xaAirLCmodUniqParamsLoop(
			alTail(params),
			alTail(puniqs),
			func() any { if (stringp(pn) && stringp(alHead(puniqs))) { return alCons([]any{pn, alSym("uniq"), alHead(puniqs)}, acc) }; return acc }(),
		)
	}
}

// Struct guard descriptor (`xa-air-l-cmod-struct-ret-guard`) of each parameter's type, nil for the unguarded ones.
func xaAirLCmodParamDescs(params any, ptypes any, cmod any, acc any) any {
	if (params == nil) {
		return reverse(acc)
	} else {
		return xaAirLCmodParamDescs(
			alTail(params),
			func() any { if pairp(ptypes) { return alTail(ptypes) }; return nil }(),
			cmod,
			alCons(func() any { if pairp(ptypes) { return xaAirLCmodStructRetGuard(alHead(ptypes), cmod) }; return nil }(), acc),
		)
	}
}

// Struct parameters of a definition whose struct guard wraps the whole body: raw f64/i64 ones `(pname sub nf)`, whose
// fields can be read unchecked inside it (see `xa-air-l-known-raw-struct-nf`), and boxed ones `(pname 'st (nf . tag))`,
// whose -O2 inlined accessor calls skip the shape test (see `xa-air-l-sacc-proven-p`).
func xaAirLCmodRawStructParams(params any, ptypes any, cmod any, acc any) any {
	if ((params == nil) || (!pairp(ptypes))) {
		return reverse(acc)
	} else {
		d := xaAirLCmodStructRetGuard(alHead(ptypes), cmod)
		pn := func() any { if symbolp(alHead(params)) { return alStr(alHead(params)) }; return alHead(params) }()
		return xaAirLCmodRawStructParams(
			alTail(params),
			alTail(ptypes),
			cmod,
			func() any {
				if (!(pairp(d) && stringp(pn))) {
					return acc
				} else if alEq(alHead(d), alSym("raw-f64-struct")) {
					return alCons([]any{pn, 120, nth(1, d)}, acc)
				} else if alEq(alHead(d), alSym("raw-i64-struct")) {
					return alCons([]any{pn, 152, nth(1, d)}, acc)
				} else if alEq(alHead(d), alSym("struct")) {
					return alCons([]any{pn, alSym("st"), alCons(nth(1, d), nth(2, d))}, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Iterate over a compiler module's ordered function names to build normalized AIR def records and
// signature entries.
func xaAirLCmodScanDefsLoop(names any, funs any, cmod any, ftypes any, fncaps any, tfn any, fnSigs any, defsRev any) any {
	if (names == nil) {
		return xaAirOk(alCons(fnSigs, defsRev))
	} else {
		fname := alHead(names)
		fhit := xaSbGet(fname, funs)
		if (fhit == nil) {
			return xaAirLCmodScanDefsLoop(alTail(names), funs, cmod, ftypes, fncaps, tfn, fnSigs, defsRev)
		} else if alTruthy(xaSbHasP(fname, fnSigs)) {
			return xaAirErr(alCat("air-lower: duplicate function ", fname))
		} else {
			dr := xaAirLCmodBuildDef(fname, alTail(fhit), cmod, ftypes, fncaps, tfn)
			if alTruthy(xaAirErrP(dr)) {
				return dr
			} else {
				d := alTail(dr)
				nsigs := xaSbPut(fname, []any{xaListLen(nth(1, d)), nth(2, d), nth(3, d), nth(7, d), nil}, fnSigs)
				return xaAirLCmodScanDefsLoop(
					alTail(names),
					funs,
					cmod,
					ftypes,
					fncaps,
					tfn,
					nsigs,
					alCons(d, defsRev),
				)
			}
		}
	}
}

// Parse keyword-style `cmod` lowering options (`mod-name`, `pure-clo`, `ext-sigs`) from a property list.
func xaAirLCmodParsePlist(xs any, mn any, pc any, es any) any {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return []any{mn, pc, es}
	} else {
		k := stringDowncase(alStr(alHead(xs)))
		v := alHead(alTail(xs))
		if (alEqual(k, "mod-name") || alEqual(k, ":mod-name")) {
			return xaAirLCmodParsePlist(
				alTail(alTail(xs)),
				func() any { if stringp(v) { return v }; return mn }(),
				pc,
				es,
			)
		} else if (alEqual(k, "pure-clo") ||
			alEqual(k, ":pure-clo") ||
			alEqual(k, "pure-clo-verified") ||
			alEqual(k, ":pure-clo-verified")) {
			return xaAirLCmodParsePlist(alTail(alTail(xs)), mn, v, es)
		} else if (alEqual(k, "ext-sigs") || alEqual(k, ":ext-sigs")) {
			return xaAirLCmodParsePlist(alTail(alTail(xs)), mn, pc, v)
		} else {
			return xaAirLCmodParsePlist(alTail(alTail(xs)), mn, pc, es)
		}
	}
}

// Normalize flexible `cmod` lowering options (nil, bool, map, plist, or positional list) into `(mod-name
// pure-clo ext-sigs)`.
func xaAirLCmodParseOpts(opts any) any {
	if (opts == nil) {
		return []any{"module", nil, nil}
	} else if alEq(opts, true) {
		return []any{"module", true, nil}
	} else if mapp(opts) {
		mn := alGet(opts, "mod-name")
		return []any{
			func() any { if stringp(mn) { return mn }; return "module" }(),
			alGet(opts, "pure-clo"),
			alGet(opts, "ext-sigs"),
		}
	} else if pairp(opts) {
		if symbolp(alHead(opts)) {
			return xaAirLCmodParsePlist(opts, "module", nil, nil)
		} else {
			mn := nth(0, opts)
			return []any{
				func() any { if stringp(mn) { return mn }; return "module" }(),
				func() any { if pairp(alTail(opts)) { return nth(1, opts) }; return nil }(),
				func() any { if (pairp(alTail(opts)) && pairp(alTail(alTail(opts)))) { return nth(2, opts) }; return nil }(),
			}
		}
	} else {
		return []any{"module", (!(opts == nil)), nil}
	}
}

// True for the kinds a `list` guard accepts (`pair`, `nil`, or the `list` union itself).
func xaAirLCwListKP(k any) any {
	return (alEqual(k, "pair") ||
		alEqual(k, "nil") ||
		alEqual(k, "list") ||
		alEqual(k, "plist") ||
		alEqual(k, "ppair"))
}

func xaAirLCwPlistKP(k any) any {
	return (alEqual(k, "nil") || alEqual(k, "plist") || alEqual(k, "ppair"))
}

// True for the kinds a `number` guard accepts (fixnum, bigint, int union, boxed `f64`, or the `number` union itself).
func xaAirLCwNumKP(k any) any {
	return (alEqual(k, "fix") ||
		alEqual(k, "bigint") ||
		alEqual(k, "int") ||
		alEqual(k, "f64") ||
		alEqual(k, "number"))
}

// True for a struct/tuple kind: `(S . desc)` for a value passing guard descriptor `desc` (`(raw-f64-struct nf tag)`,
// `(raw-i64-struct nf tag)`, `(struct nf tag)`, `(adt base nvars)`, `(pvec)`, or `(tup n)`), or `(R lo hi [len])`
// for a plain vector whose slot 0 is a fixnum ADT tag in `[lo, hi]` with optional exact length `len`.
func xaAirLCwStP(k any) any {
	return (pairp(k) && (alEq(alHead(k), alSym("s")) || alEq(alHead(k), alSym("r"))))
}

// True for an optional nullable kind `(O . inner)`.
func xaAirLCwOptP(k any) any {
	return (pairp(k) && alEq(alHead(k), alSym("o")))
}

// Exact plain boxed vector (subtag 104) length of a struct/tuple kind, or nil when unknown or raw-struct.
func xaAirLCwStPlainLen(k any) any {
	if (!alTruthy(xaAirLCwStP(k))) {
		return nil
	} else if alEq(alHead(k), alSym("s")) {
		t1 := nth(1, k)
		if alEq(t1, alSym("tup")) {
			return nth(2, k)
		} else if alEq(t1, alSym("struct")) {
			return alWrap((nth(2, k) + 1))
		} else if alEq(t1, alSym("pvec")) {
			return 5
		} else {
			return nil
		}
	} else if (xaListLen(k) > 3) {
		return nth(3, k)
	} else {
		return nil
	}
}

// AIR kind every value of struct/tuple kind `k` has: raw structs and length-indexed typed vectors keep their
// own subtag kind, the others are plain vectors.
func xaAirLCwStBase(k any) any {
	if (alEq(alHead(k), alSym("m")) || alEq(alHead(k), alSym("l"))) {
		return "map"
	} else if (alEq(alHead(k), alSym("s")) && alEq(nth(1, k), alSym("raw-f64-struct"))) {
		return "raw-f64-struct"
	} else if (alEq(alHead(k), alSym("s")) && alEq(nth(1, k), alSym("raw-i64-struct"))) {
		return "raw-i64-struct"
	} else if (alEq(alHead(k), alSym("s")) && alEq(nth(1, k), alSym("tvec"))) {
		return nth(2, k)
	} else {
		return "vec"
	}
}

// Closed-world kind of a non-optional structured guard descriptor (`struct`, `raw-*`, `adt`, `pvec`, `tup`,
// `tvec`), else `'none`. A `(or ...)` union admits values of several kinds at once, so it is deliberately
// unknown here: no caller may read one concrete kind out of it, and no guard of it is ever proven redundant.
func xaAirLCwDescKindNonopt(d any) any {
	if stringp(d) {
		return d
	} else if alTruthy(xaAirLGkOrP(d)) {
		return alSym("none")
	} else if alTruthy(xaAirLGkRecP(d)) {
		return []any{alSym("m"), nth(1, d)}
	} else if (pairp(d) &&
		(alEq(alHead(d), alSym("raw-f64-struct")) ||
			alEq(alHead(d), alSym("raw-i64-struct")) ||
			alEq(alHead(d), alSym("struct")) ||
			alEq(alHead(d), alSym("adt")) ||
			alEq(alHead(d), alSym("pvec")) ||
			alEq(alHead(d), alSym("tup")) ||
			alEq(alHead(d), alSym("tvec")))) {
		return alCons(alSym("s"), d)
	} else {
		return alSym("none")
	}
}

// Closed-world kind of a structured guard descriptor (`struct`, `raw-*`, `adt`, `pvec`, `tup`, `tvec`, `opt`),
// else `'none`.
func xaAirLCwDescKind(d any) any {
	if (pairp(d) && alEq(alHead(d), alSym("opt"))) {
		ik := xaAirLCwDescKindNonopt(xaAirLGkOptInner(d))
		if (alEq(ik, alSym("none")) || alEqual(ik, "nil")) {
			return alSym("none")
		} else {
			return alCons(alSym("o"), ik)
		}
	} else {
		return xaAirLCwDescKindNonopt(d)
	}
}

// True when every value of struct/tuple kind `k` passes the guard of struct/tuple kind `g`: equal kinds, an ADT tag
// range inside `[base, base + nvars)`, or a plain-vec kind with exact length matching `(S tup n)`.
func xaAirLCwStSatP(k any, g any) any {
	if alEqual(k, g) {
		return true
	} else if (pairp(k) &&
		alEq(alHead(k), alSym("r")) &&
		alEq(alHead(g), alSym("s")) &&
		alEq(nth(1, g), alSym("adt"))) {
		return ((nth(1, k) >= nth(2, g)) && (nth(2, k) < (nth(2, g) + nth(3, g))))
	} else if (alEq(alHead(g), alSym("s")) && alEq(nth(1, g), alSym("tup"))) {
		kl := xaAirLCwStPlainLen(k)
		return (numberp(kl) && alEqual(kl, nth(2, g)))
	} else {
		return nil
	}
}

// Join of two struct/tuple kinds: equal kind, hull of two ADT tag ranges (preserving equal length), ADT guard covering
// a range, common exact plain-vec length `(S tup n)`, else join of their AIR kinds.
func xaAirLCwStJoin(a any, b any) any {
	if alEqual(a, b) {
		return a
	} else if (alEq(alHead(a), alSym("r")) && alEq(alHead(b), alSym("r"))) {
		la := xaAirLCwStPlainLen(a)
		lb := xaAirLCwStPlainLen(b)
		lo := func() any { if (nth(1, a) < nth(1, b)) { return nth(1, a) }; return nth(1, b) }()
		hi := func() any { if (nth(2, a) > nth(2, b)) { return nth(2, a) }; return nth(2, b) }()
		if (numberp(la) && alEqual(la, lb)) {
			return []any{alSym("r"), lo, hi, la}
		} else {
			return []any{alSym("r"), lo, hi}
		}
	} else if (alEq(alHead(a), alSym("r")) && alEq(alHead(b), alSym("s")) && alTruthy(xaAirLCwStSatP(a, b))) {
		return b
	} else if (alEq(alHead(b), alSym("r")) && alEq(alHead(a), alSym("s")) && alTruthy(xaAirLCwStSatP(b, a))) {
		return a
	} else {
		la := xaAirLCwStPlainLen(a)
		lb := xaAirLCwStPlainLen(b)
		if (numberp(la) && alEqual(la, lb)) {
			return []any{alSym("s"), alSym("tup"), la}
		} else {
			return xaAirLCwJoin(xaAirLCwStBase(a), xaAirLCwStBase(b))
		}
	}
}

// True for the members of the AIR `vec` family a `vec` guard accepts (plain vectors, raw f64/i64 structs and the
// struct kinds). A length-indexed typed vector (`(S tvec "f64-vec" N)`) is NOT one: `f64-vec` .. `u8-vec` carry
// their own header subtags and fail a plain `vec` check.
func xaAirLCwVecKP(k any) any {
	return alOr(
		alEqual(k, "vec"),
		func() any {
			return alOr(
				alEqual(k, "raw-f64-struct"),
				func() any {
					return alOr(
						alEqual(k, "raw-i64-struct"),
						func() any {
							return alAnd(
								xaAirLCwStP(k),
								func() any {
									return (!(alEq(alHead(k), alSym("s")) && alEq(nth(1, k), alSym("tvec"))))
								},
							)
						},
					)
				},
			)
		},
	)
}

// True for a multiple-value kind `(mv k0 k1 ...)`.
func xaAirLCwMvP(k any) any {
	return (pairp(k) && alEq(alHead(k), alSym("mv")))
}

// Single-value view of a kind: slot 0 of a multiple-value kind (`nil` for zero values), else the kind itself.
func xaAirLCwK1(k any) any {
	if (!alTruthy(xaAirLCwMvP(k))) {
		return k
	} else if pairp(alTail(k)) {
		return nth(1, k)
	} else {
		return "nil"
	}
}

// Non-nil projection of a single-value kind (used for short-circuiting non-final `or` operands).
func xaAirLCwNonnil(k any) any {
	k1 := xaAirLCwK1(k)
	if alEqual(k1, "nil") {
		return alSym("bot")
	} else if alTruthy(xaAirLCwOptP(k1)) {
		return alTail(k1)
	} else if alEqual(k1, "list") {
		return "pair"
	} else if alEqual(k1, "plist") {
		return "ppair"
	} else {
		return k1
	}
}

// Slotwise join of two multiple-value slot lists; a slot only one side has becomes `'none` (it may be padded).
func xaAirLCwJoinSlots(as any, bs any, acc any) any {
	if ((as == nil) && (bs == nil)) {
		return alCons(alSym("mv"), reverse(acc))
	} else if ((as == nil) || (bs == nil)) {
		return xaAirLCwJoinSlots(
			func() any { if pairp(as) { return alTail(as) }; return nil }(),
			func() any { if pairp(bs) { return alTail(bs) }; return nil }(),
			alCons(alSym("none"), acc),
		)
	} else {
		return xaAirLCwJoinSlots(alTail(as), alTail(bs), alCons(xaAirLCwJoin(alHead(as), alHead(bs)), acc))
	}
}

// Wrap a non-nil joined kind into `(O . j)` unless it is already unknown, multi-value, `nil`, or `list`.
func xaAirLCwWrapOpt(j any) any {
	if (alEq(j, alSym("none")) || alTruthy(xaAirLCwMvP(j))) {
		return alSym("none")
	} else if alEq(j, alSym("bot")) {
		return "nil"
	} else if (alEqual(j, "nil") || alEqual(j, "list") || alEqual(j, "plist") || alTruthy(xaAirLCwOptP(j))) {
		return j
	} else if alEqual(j, "ppair") {
		return "plist"
	} else if alEqual(j, "pair") {
		return "list"
	} else {
		return alCons(alSym("o"), j)
	}
}

// Least upper bound of two non-optional, non-nil, single-value closed-world kinds.
func xaAirLCwJoinNonopt(a any, b any) any {
	if alEq(a, alSym("bot")) {
		return b
	} else if alEq(b, alSym("bot")) {
		return a
	} else if (alEq(a, alSym("none")) || alEq(b, alSym("none"))) {
		return alSym("none")
	} else if alEqual(a, b) {
		return a
	} else if (alTruthy(xaRecCwKP(a)) || alTruthy(xaRecCwKP(b))) {
		return xaRecCwJoinAny(a, b)
	} else if (alTruthy(xaAirLCwStP(a)) && alTruthy(xaAirLCwStP(b))) {
		return xaAirLCwStJoin(a, b)
	} else if alTruthy(xaAirLCwStP(a)) {
		if stringp(b) {
			return xaAirLCwJoinNonopt(xaAirLCwStBase(a), b)
		} else {
			return alSym("none")
		}
	} else if alTruthy(xaAirLCwStP(b)) {
		if stringp(a) {
			return xaAirLCwJoinNonopt(a, xaAirLCwStBase(b))
		} else {
			return alSym("none")
		}
	} else if ((!stringp(a)) || (!stringp(b))) {
		return alSym("none")
	} else if (alTruthy(xaAirLCwPlistKP(a)) && alTruthy(xaAirLCwPlistKP(b))) {
		return "plist"
	} else if (alTruthy(xaAirLCwListKP(a)) && alTruthy(xaAirLCwListKP(b))) {
		return "list"
	} else if (alTruthy(xaAirLIntKindP(a)) && alTruthy(xaAirLIntKindP(b))) {
		return "int"
	} else if (alTruthy(xaAirLCwNumKP(a)) && alTruthy(xaAirLCwNumKP(b))) {
		return "number"
	} else if (alTruthy(xaAirLCwVecKP(a)) && alTruthy(xaAirLCwVecKP(b))) {
		return "vec"
	} else {
		return alSym("none")
	}
}

// Least upper bound of two closed-world kinds: `'bot` is the identity, `'none` absorbs, multiple-value kinds join
// slotwise (a single value counting as one slot), `nil` joins with concrete kinds to `(O . k)` (or `list` for `pair`),
// and mixed list, number or vec family kinds widen to their AIR union.
func xaAirLCwJoin(a any, b any) any {
	if alEq(a, alSym("bot")) {
		return b
	} else if alEq(b, alSym("bot")) {
		return a
	} else if (alEq(a, alSym("none")) || alEq(b, alSym("none"))) {
		return alSym("none")
	} else if (alTruthy(xaAirLCwMvP(a)) || alTruthy(xaAirLCwMvP(b))) {
		return xaAirLCwJoinSlots(
			func() any { if alTruthy(xaAirLCwMvP(a)) { return alTail(a) }; return []any{a} }(),
			func() any { if alTruthy(xaAirLCwMvP(b)) { return alTail(b) }; return []any{b} }(),
			nil,
		)
	} else if alEqual(a, b) {
		return a
	} else if alEqual(a, "nil") {
		return xaAirLCwWrapOpt(b)
	} else if alEqual(b, "nil") {
		return xaAirLCwWrapOpt(a)
	} else if (alTruthy(xaAirLCwOptP(a)) && alTruthy(xaAirLCwOptP(b))) {
		return xaAirLCwWrapOpt(xaAirLCwJoinNonopt(alTail(a), alTail(b)))
	} else if alTruthy(xaAirLCwOptP(a)) {
		return xaAirLCwWrapOpt(xaAirLCwJoinNonopt(alTail(a), b))
	} else if alTruthy(xaAirLCwOptP(b)) {
		return xaAirLCwWrapOpt(xaAirLCwJoinNonopt(a, alTail(b)))
	} else {
		return xaAirLCwJoinNonopt(a, b)
	}
}

// True when every value of kind `k` passes the runtime check of guard kind `g`: an `h.check` kind, a struct/tuple
// guard kind, or an optional `(O . inner)` guard kind (`'bot` passes vacuously).
func xaAirLCwSatP(k any, g any) any {
	if alEq(k, alSym("bot")) {
		return true
	} else if alTruthy(xaAirLCwOptP(g)) {
		if alEqual(k, "nil") {
			return true
		} else if alTruthy(xaAirLCwOptP(k)) {
			return xaAirLCwSatP(alTail(k), alTail(g))
		} else {
			return xaAirLCwSatP(k, alTail(g))
		}
	} else if alTruthy(xaAirLCwOptP(k)) {
		return alAnd(alEqual(g, "list"), func() any { return xaAirLCwSatP(alTail(k), "list") })
	} else if alTruthy(xaRecCwKP(g)) {
		return xaRecCwSatP(k, g)
	} else if alTruthy(xaRecCwKP(k)) {
		return xaAirLCwSatP("map", g)
	} else if alTruthy(xaAirLCwStP(g)) {
		return xaAirLCwStSatP(k, g)
	} else if (alTruthy(xaAirLCwStP(k)) && stringp(g)) {
		return xaAirLCwSatP(xaAirLCwStBase(k), g)
	} else if ((!stringp(k)) || (!stringp(g))) {
		return nil
	} else if alEqual(k, g) {
		return true
	} else if alEqual(g, "plist") {
		return xaAirLCwPlistKP(k)
	} else if alEqual(g, "pair") {
		return (alEqual(k, "pair") || alEqual(k, "ppair"))
	} else if alEqual(g, "list") {
		return xaAirLCwListKP(k)
	} else if alEqual(g, "int") {
		return xaAirLIntKindP(k)
	} else if alEqual(g, "number") {
		return xaAirLCwNumKP(k)
	} else if alEqual(g, "vec") {
		return xaAirLCwVecKP(k)
	} else {
		return nil
	}
}

// Runtime kind of a quoted or self-evaluating datum (quoted vectors are plain subtag-104 tuples of known length).
// A quoted vector literal reaches the walk as the reader's `(__xa_vec_lit e ...)` marker list, never as a `vecp`,
// so it must be classified as a tuple before the `pairp` arm (matching `xa-air-l-emit-quoted`); misreading it as
// `"pair"` would elide a `pair` guard on a value that is really a boxed vector.
func xaAirLCwDatumKind(d any) any {
	if (d == nil) {
		return "nil"
	} else if f64p(d) {
		return "f64"
	} else if numberp(d) {
		if alTruthy(xaAirLFixnumFits(d)) {
			return "fix"
		} else {
			return "bigint"
		}
	} else if stringp(d) {
		return "string"
	} else if symbolp(d) {
		return "symbol"
	} else if (alTruthy(xaAirLVecLitHeadP(d)) && alTruthy(xaAirProperListP(d))) {
		return []any{alSym("s"), alSym("tup"), xaListLen(alTail(d))}
	} else if pairp(d) {
		return "pair"
	} else if vecp(d) {
		return []any{alSym("s"), alSym("tup"), alLen(d)}
	} else {
		return alSym("none")
	}
}

// Kind proven by an AIR result fact (`fix`, `(kind K)` or `(tag 7)`), else `'none`.
func xaAirLCwFactKind(f any) any {
	if alEqual(f, "fix") {
		return "fix"
	} else if (pairp(f) && alEqual(alHead(f), "kind") && pairp(alTail(f)) && stringp(nth(1, f))) {
		return nth(1, f)
	} else if (pairp(f) && alEqual(alHead(f), "tag") && pairp(alTail(f)) && alEqual(nth(1, f), 7)) {
		return "nil"
	} else {
		return alSym("none")
	}
}

// Result kind of builtin `bn` applied to argument kinds `kinds` (`argc` of them): the AIR-H proven result fact of the
// op or runtime routine `xa-air-l-plan-builtin-opts` lowers it to, refined for kind-preserving `put` and string `at`
// (`'bot` for `error`, `'none` when unknown).
func xaAirLCwBiKind(bn any, argc any, kinds any) any {
	hop := func() any {
		if (!(xaAirLUnaryHOp(bn) == nil)) {
			return xaAirLUnaryHOp(bn)
		} else if (!(xaAirLBinaryHOp(bn) == nil)) {
			return xaAirLBinaryHOp(bn)
		} else if (!(xaAirLTernaryHOp(bn) == nil)) {
			return xaAirLTernaryHOp(bn)
		} else {
			return nil
		}
	}()
	if (alEqual(bn, "error") || alEqual(bn, "__xa_contract_fail")) {
		return alSym("bot")
	} else if (alEqual(bn, "not") ||
		alEqual(bn, "null") ||
		(!(xaAirLPredKind(bn) == nil)) ||
		(!(xaAirLCmpOp(bn) == nil))) {
		return alSym("none")
	} else if alEqual(bn, "fx-") {
		return "fix"
	} else if alEqual(bn, "__xa_future") {
		return "future"
	} else if alEqual(bn, "vec-set") {
		k0 := func() any { if pairp(kinds) { return alHead(kinds) }; return alSym("none") }()
		pl := xaAirLCwStPlainLen(k0)
		if alEq(k0, alSym("bot")) {
			return alSym("bot")
		} else if numberp(pl) {
			return []any{alSym("s"), alSym("tup"), pl}
		} else {
			return "vec"
		}
	} else if alEqual(bn, "cons") {
		k1 := func() any { if (pairp(kinds) && pairp(alTail(kinds))) { return nth(1, kinds) }; return alSym("none") }()
		if alEq(k1, alSym("bot")) {
			return alSym("bot")
		} else if alTruthy(xaAirLCwPlistKP(k1)) {
			return "ppair"
		} else {
			return "pair"
		}
	} else if alEqual(bn, "cdr") {
		k0 := func() any { if pairp(kinds) { return alHead(kinds) }; return alSym("none") }()
		if alEq(k0, alSym("bot")) {
			return alSym("bot")
		} else if alTruthy(xaAirLCwPlistKP(k0)) {
			return "plist"
		} else {
			return alSym("none")
		}
	} else if (!(hop == nil)) {
		return xaAirLCwFactKind(xaAirOptHDefProvenFact(hop, nil))
	} else if alEqual(bn, "list") {
		if (argc == 0) {
			return "nil"
		} else {
			return "ppair"
		}
	} else if alEqual(bn, "vec") {
		return []any{alSym("s"), alSym("tup"), argc}
	} else if (alEqual(bn, "cat") || alEqual(bn, "string-append")) {
		return "string"
	} else if alEqual(bn, "map") {
		return "map"
	} else if alEqual(bn, "put") {
		k0 := func() any { if pairp(kinds) { return alHead(kinds) }; return alSym("none") }()
		if alEq(k0, alSym("bot")) {
			return alSym("bot")
		} else if alTruthy(xaRecCwKP(k0)) {
			return "map"
		} else if numberp(xaAirLCwStPlainLen(k0)) {
			return []any{alSym("s"), alSym("tup"), xaAirLCwStPlainLen(k0)}
		} else if (alTruthy(xaAirLCwStP(k0)) && alEq(alHead(k0), alSym("s")) && alEq(nth(1, k0), alSym("tvec"))) {
			return k0
		} else if alTruthy(xaAirLCwVecKP(k0)) {
			return "vec"
		} else if (alEqual(k0, "map") ||
			alEqual(k0, "i64-vec") ||
			alEqual(k0, "f64-vec") ||
			alEqual(k0, "f32-vec") ||
			alEqual(k0, "i32-vec") ||
			alEqual(k0, "u8-vec")) {
			return k0
		} else {
			return alSym("none")
		}
	} else if alEqual(bn, "at") {
		if (!pairp(kinds)) {
			return alSym("none")
		} else if alEq(alHead(kinds), alSym("bot")) {
			return alSym("bot")
		} else if alEqual(alHead(kinds), "string") {
			return "fix"
		} else {
			return alSym("none")
		}
	} else {
		bi := xaAirLRtBuiltin(bn)
		if (bi == nil) {
			return alSym("none")
		} else {
			return xaWordU64CwRtKind(nth(2, bi))
		}
	}
}

// Result kind of a direct call to `nm`: the kind of a single-value scalar return guard (which the callee checks on
// every value it returns), else the kind inferred for an unguarded body (`ret-kinds`), else unknown.
func xaAirLCwRetKind(nm any, ctx any) any {
	return xaAirLCwRetKindRk(xaSbGetVal(nm, alVecRef(ctx, 1)), xaSbGetVal(nm, alVecRef(ctx, 4)))
}

// Kind of a call's result when its callee checks return guard descriptor `d`: a singleton symbol guard, or a union
// of them, proves `symbol`. `xa-air-l-cw-desc-kind` keeps both unknown, so no such guard is ever proven redundant
// from a plain `symbol` body kind.
func xaAirLCwRetDescKind(d any) any {
	if alTruthy(xaAirLGkSymlitP(d)) {
		return "symbol"
	} else if (alTruthy(xaAirLGkOrP(d)) && alTruthy(xaAirLCwAllSymlitP(alTail(d)))) {
		return "symbol"
	} else {
		return xaAirLCwDescKind(d)
	}
}

// True when every member of a non-empty union guard member list is a singleton symbol descriptor.
func xaAirLCwAllSymlitP(ms any) any {
	if (!pairp(ms)) {
		return nil
	} else if (!alTruthy(xaAirLGkSymlitP(alHead(ms)))) {
		return nil
	} else if (alTail(ms) == nil) {
		return true
	} else {
		return xaAirLCwAllSymlitP(alTail(ms))
	}
}

// xa-air-l-cw-ret-kind for a callee whose signature `sig` and `ret-kinds` entry `rk` (nil when absent) the call site
// already read. Signatures are lists and inferred kinds are never nil, so each read decides membership too.
func xaAirLCwRetKindRk(sig any, rk any) any {
	rg := func() any {
		if (pairp(sig) &&
			pairp(alTail(sig)) &&
			pairp(alTail(alTail(sig))) &&
			pairp(alTail(alTail(alTail(sig))))) {
			return alHead(alTail(alTail(alTail(sig))))
		} else {
			return nil
		}
	}()
	if pairp(rg) {
		if (!((alTail(rg) == nil) && alEqual(nth(1, sig), 1))) {
			return alSym("none")
		} else if stringp(alHead(rg)) {
			if (alEqual(alHead(rg), "list") && (alEq(rk, alSym("bot")) || alTruthy(xaAirLCwPlistKP(rk)))) {
				return rk
			} else {
				return alHead(rg)
			}
		} else {
			return xaAirLCwRetDescKind(alHead(rg))
		}
	} else if (rk == nil) {
		return alSym("none")
	} else {
		return rk
	}
}

// Replace slot `i` of the closed-world context `#(cands fn-sigs proofs escaped ret-kinds callers cur-fn log bi-kinds
// rec-fields hyps hyp-track called)` (`rec-fields` memoizes `xa-rec-cw-fields` per canonical record text, `hyps` and
// `hyp-track` are the parameter kind hypotheses of xa-cwh-solve, `called` holds the candidates with a recorded direct
// call), where `log` is nil or, while a fixpoint walk records its escape and call events, `('log . events-newest-first)`,
// and `bi-kinds` memoizes the builtin result kinds that depend on the builtin's name alone (xa-air-l-cw-bi-memo).
func xaAirLCwCtxSet(ctx any, i any, v any) any {
	return []any{
		func() any { if (i == 0) { return v }; return alVecRef(ctx, 0) }(),
		func() any { if (i == 1) { return v }; return alVecRef(ctx, 1) }(),
		func() any { if (i == 2) { return v }; return alVecRef(ctx, 2) }(),
		func() any { if (i == 3) { return v }; return alVecRef(ctx, 3) }(),
		func() any { if (i == 4) { return v }; return alVecRef(ctx, 4) }(),
		func() any { if (i == 5) { return v }; return alVecRef(ctx, 5) }(),
		func() any { if (i == 6) { return v }; return alVecRef(ctx, 6) }(),
		func() any { if (i == 7) { return v }; return alVecRef(ctx, 7) }(),
		func() any { if (i == 8) { return v }; return alVecRef(ctx, 8) }(),
		func() any { if (i == 9) { return v }; return alVecRef(ctx, 9) }(),
		func() any { if (i == 10) { return v }; return alVecRef(ctx, 10) }(),
		func() any { if (i == 11) { return v }; return alVecRef(ctx, 11) }(),
		func() any { if (i == 12) { return v }; return alVecRef(ctx, 12) }(),
	}
}

// Replace slot `i` (2 or 3) of the closed-world context with `v`, appending event `ev` to its event log when one is
// being recorded.
func xaAirLCwCtxSetLogged(ctx any, i any, v any, ev any) any {
	lg := alVecRef(ctx, 7)
	return []any{
		alVecRef(ctx, 0),
		alVecRef(ctx, 1),
		func() any { if (i == 2) { return v }; return alVecRef(ctx, 2) }(),
		func() any { if (i == 3) { return v }; return alVecRef(ctx, 3) }(),
		alVecRef(ctx, 4),
		alVecRef(ctx, 5),
		alVecRef(ctx, 6),
		func() any { if (lg == nil) { return nil }; return alCons(alSym("log"), alCons(ev, alTail(lg))) }(),
		alVecRef(ctx, 8),
		alVecRef(ctx, 9),
		alVecRef(ctx, 10),
		alVecRef(ctx, 11),
		alVecRef(ctx, 12),
	}
}

// Mark candidate (or hypothesis-eligible helper) `nm` as escaped (used as a value, shadowed, or called with a
// mismatched arity). While logging inside `xa-air-l-cw-fix`, only records the event since `ctx[3]` is discarded.
func xaAirLCwEscape(nm any, ctx any) any {
	if (alTruthy(xaSbHasP(nm, alVecRef(ctx, 0))) || alTruthy(xaCwhEligP(nm, ctx))) {
		lg := alVecRef(ctx, 7)
		if (!(lg == nil)) {
			return xaAirLCwCtxSet(ctx, 7, alCons(alSym("log"), alCons(alCons(alSym("esc"), nm), alTail(lg))))
		} else if alTruthy(xaSbHasP(nm, alVecRef(ctx, 3))) {
			return ctx
		} else {
			return xaAirLCwCtxSet(ctx, 3, xaSbPut(nm, true, alVecRef(ctx, 3)))
		}
	} else {
		return ctx
	}
}

// While inferring return kinds (`cur-fn` set), remember that the current function calls `nm` so a change of `nm`'s
// inferred kind re-queues it.
func xaAirLCwNoteCall(nm any, ctx any) any {
	return xaAirLCwNoteCallRk(nm, xaSbHasP(nm, alVecRef(ctx, 4)), ctx)
}

// xa-air-l-cw-note-call given whether `nm` has an inferred kind (`in-rk`).
func xaAirLCwNoteCallRk(nm any, inRk any, ctx any) any {
	cur := alVecRef(ctx, 6)
	if ((!stringp(cur)) || (!alTruthy(inRk))) {
		return ctx
	} else {
		cs := xaSbGetVal(nm, alVecRef(ctx, 5))
		if ((!(cs == nil)) && alTruthy(xaSbHasP(cur, cs))) {
			return ctx
		} else {
			return xaAirLCwCtxSet(
				ctx,
				5,
				xaSbPut(
					nm,
					xaSbPut(cur, true, func() any { if (cs == nil) { return map[any]any{} }; return cs }()),
					alVecRef(ctx, 5),
				),
			)
		}
	}
}

// Bind `nm` to kind `k` in a symbol-keyed closed-world scope `(vars . setq-set)` (unknown when the scope reassigns it);
// binding a candidate's name shadows the function, so the candidate is conservatively escaped. Returns `(env . ctx)`.
func xaAirLCwBind(nm any, k any, env any, ctx any) any {
	sq := alTail(env)
	vm := alHead(env)
	return alCons(alCons(func() any { if alTruthy(xaBiAliasP(nm)) { return vm }; return alPut(vm, alSym(nm), func() any { if ((!(sq == nil)) && alTruthy(xaSbHasP(nm, sq))) { return alSym("none") }; return xaAirLCwK1(k) }()) }(), sq), xaAirLCwEscape(nm, ctx))
}

// Bind a name list to a kind list in order (parallel `let`), returning `(env . ctx)`.
func xaAirLCwBindAll(names any, kinds any, env any, ctx any) any {
	if (names == nil) {
		return alCons(env, ctx)
	} else {
		br := xaAirLCwBind(
			alHead(names),
			func() any { if pairp(kinds) { return alHead(kinds) }; return alSym("none") }(),
			env,
			ctx,
		)
		return xaAirLCwBindAll(
			alTail(names),
			func() any { if pairp(kinds) { return alTail(kinds) }; return nil }(),
			alHead(br),
			alTail(br),
		)
	}
}

// Bind `lambda` or `mv-let` names (bare symbols or typed `(x T)` forms) as unknown kinds, returning `(env . ctx)`.
func xaAirLCwBindUnknown(ps any, env any, ctx any) any {
	if (!pairp(ps)) {
		return alCons(env, ctx)
	} else {
		p := alHead(ps)
		nm := func() any {
			if symbolp(p) {
				return alStr(p)
			} else if (pairp(p) && symbolp(alHead(p))) {
				return alStr(alHead(p))
			} else {
				return nil
			}
		}()
		if (nm == nil) {
			return xaAirLCwBindUnknown(alTail(ps), env, ctx)
		} else {
			br := xaAirLCwBind(nm, alSym("none"), env, ctx)
			return xaAirLCwBindUnknown(alTail(ps), alHead(br), alTail(br))
		}
	}
}

// Bind `mv-let`/`bind` names to the slots of producer kind `p`: per-slot kinds of a multiple-value kind, a single
// value's kind for the first name, `'bot` for all when `p` yields nothing, and unknown otherwise. Returns `(env . ctx)`.
func xaAirLCwBindMv(vars any, p any, env any, ctx any) any {
	if (!pairp(vars)) {
		return alCons(env, ctx)
	} else {
		v := alHead(vars)
		nm := func() any { if symbolp(v) { return alStr(v) }; return nil }()
		k := func() any {
			if alEq(p, alSym("bot")) {
				return alSym("bot")
			} else if alTruthy(xaAirLCwMvP(p)) {
				if pairp(alTail(p)) {
					return nth(1, p)
				} else {
					return alSym("none")
				}
			} else {
				return p
			}
		}()
		np := func() any {
			if alEq(p, alSym("bot")) {
				return alSym("bot")
			} else if alTruthy(xaAirLCwMvP(p)) {
				if pairp(alTail(p)) {
					return alCons(alSym("mv"), alTail(alTail(p)))
				} else {
					return alSym("none")
				}
			} else {
				return alSym("none")
			}
		}()
		br := func() any { if (nm == nil) { return alCons(env, ctx) }; return xaAirLCwBind(nm, k, env, ctx) }()
		return xaAirLCwBindMv(alTail(vars), np, alHead(br), alTail(br))
	}
}

// Make the bound names among `names` unknown (variables a `lambda` body reassigns; captures are by value, so every
// other captured variable keeps its kind).
func xaAirLCwForget(names any, vm any) any {
	if (names == nil) {
		return vm
	} else {
		sy := alSym(alHead(names))
		return xaAirLCwForget(
			alTail(names),
			func() any { if alHas(vm, sy) { return alPut(vm, sy, alSym("none")) }; return vm }(),
		)
	}
}

// Kind of a symbol reference resolved like `xa-air-l-eval`; a candidate used as a value escapes. Returns `(k . ctx)`.
// Scope kinds are never nil, so one lookup both finds a bound name and reads its kind.
func xaAirLCwSymKind(e any, env any, ctx any) any {
	vk := alGet(alHead(env), e)
	if (!(vk == nil)) {
		return alCons(vk, ctx)
	} else {
		nm := alStr(e)
		alias := xaBiAliasP(nm)
		if alTruthy(alias) {
			return alCons("closure", ctx)
		} else if alEq(e, true) {
			return alCons("symbol", ctx)
		} else if (alTruthy(xaSbHasP(nm, alVecRef(ctx, 0))) || alTruthy(xaCwhEligP(nm, ctx))) {
			return alCons("closure", xaAirLCwEscape(nm, ctx))
		} else if alTruthy(xaSbHasP(nm, alVecRef(ctx, 1))) {
			return alCons("closure", ctx)
		} else if alEqual(nm, "nil") {
			return alCons("nil", ctx)
		} else if alEqual(nm, "t") {
			return alCons("symbol", ctx)
		} else {
			return alCons(alSym("none"), ctx)
		}
	}
}

// Prepend a lazy `(evs exprs . env)` frame evaluating `exprs` left to right (xa-air-l-cw-run evaluates the first and
// re-queues the rest), leaving one kind per expression on the kind stack.
func xaAirLCwPushArgs(exprs any, env any, ks any) any {
	if pairp(exprs) {
		return alCons(alCons(alSym("evs"), alCons(exprs, env)), ks)
	} else {
		return ks
	}
}

// Prepend frames evaluating a body sequence (each non-final value popped) so only its last kind remains; an empty
// body yields `nil`.
func xaAirLCwPushSeq(body any, env any, ks any) any {
	if (body == nil) {
		return alCons([]any{alSym("push"), "nil"}, ks)
	} else {
		return xaAirLCwPushSeqRev(reverse(body), env, ks, true)
	}
}

// Prepend the frames of a reversed body sequence; `last-p` marks the final expression, whose kind is kept.
func xaAirLCwPushSeqRev(rbody any, env any, ks any, lastP any) any {
	if (rbody == nil) {
		return ks
	} else {
		return xaAirLCwPushSeqRev(
			alTail(rbody),
			env,
			func() any { if alTruthy(lastP) { return alCons([]any{alSym("ev"), alHead(rbody), env}, ks) }; return alCons([]any{alSym("ev"), alHead(rbody), env}, alCons([]any{alSym("pop")}, ks)) }(),
			nil,
		)
	}
}

// Pop `n` kinds, returning `(kinds-in-push-order . rest)`.
func xaAirLCwTake(vs any, n any, acc any) any {
	if ((n <= 0) || (vs == nil)) {
		return alCons(acc, vs)
	} else {
		return xaAirLCwTake(alTail(vs), alWrap((n - 1)), alCons(alHead(vs), acc))
	}
}

// Drop `n` kinds from the kind stack.
func xaAirLCwDrop(vs any, n any) any {
	if ((n <= 0) || (vs == nil)) {
		return vs
	} else {
		return xaAirLCwDrop(alTail(vs), alWrap((n - 1)))
	}
}

// Pop `n` kinds and push their join.
func xaAirLCwPopJoin(vs any, n any, acc any) any {
	if ((n <= 0) || (vs == nil)) {
		return alCons(acc, vs)
	} else {
		return xaAirLCwPopJoin(alTail(vs), alWrap((n - 1)), xaAirLCwJoin(acc, alHead(vs)))
	}
}

// Builtin a call head resolves to (an `__xa_b_` alias, else a name no local or user function shadows), or nil.
func xaAirLCwBiHead(hd any, env any, ctx any) any {
	if ((hd == nil) || (!symbolp(hd))) {
		return nil
	} else if alHas(alHead(env), hd) {
		return nil
	} else {
		hn := alStr(hd)
		if alTruthy(xaBiAliasP(hn)) {
			return xaBiName(hn)
		} else if alTruthy(xaSbHasP(hn, alVecRef(ctx, 1))) {
			return nil
		} else {
			return hn
		}
	}
}

// Narrow variable `x` to kind `k` in a symbol-keyed branch scope, keeping an already more precise kind and leaving
// reassigned (`__xa_setq`) or unbound names alone.
func xaAirLCwNarrow(x any, k any, env any) any {
	vm := alHead(env)
	cur := alGet(vm, x)
	sq := alTail(env)
	if ((cur == nil) ||
		((!(sq == nil)) && alTruthy(xaSbHasP(alStr(x), sq))) ||
		alTruthy(xaAirLCwSatP(cur, k))) {
		return env
	} else {
		return alCons(alPut(vm, x, k), sq)
	}
}

// Branch scopes `(then-env . else-env)` of an atomic test: a builtin type predicate applied to a variable, or a bare
// `list`-kinded variable (non-nil means `pair`); any other test refines nothing.
func xaAirLCwRefineAtom(tst any, env any, ctx any) any {
	if (pairp(tst) &&
		(alEq(alHead(tst), alSym("__xa_raw_f64_struct_p")) ||
			alEq(alHead(tst), alSym("__xa_raw_i64_struct_p"))) &&
		alTruthy(xaAirProperListP(tst)) &&
		(xaListLen(tst) == 4) &&
		symbolp(nth(1, tst)) &&
		(!(nth(1, tst) == nil)) &&
		(!(alEq(nth(1, tst), true))) &&
		numberp(nth(2, tst)) &&
		(!(f64p(nth(2, tst)))) &&
		alTruthy(xaAirLFixnumFits(nth(2, tst))) &&
		(nth(2, tst) >= 1) &&
		symbolp(xaAirLUnwrapTagSym(nth(3, tst))) &&
		(!(xaAirLUnwrapTagSym(nth(3, tst)) == nil))) {
		return alCons(xaAirLCwNarrow(
			nth(1, tst),
			[]any{
				alSym("s"),
				func() any { if alEq(alHead(tst), alSym("__xa_raw_f64_struct_p")) { return alSym("raw-f64-struct") }; return alSym("raw-i64-struct") }(),
				nth(2, tst),
				alStr(xaAirLUnwrapTagSym(nth(3, tst))),
			},
			env,
		), env)
	} else if (pairp(tst) &&
		alEq(alHead(tst), alSym("__xa_plain_vec_p")) &&
		alTruthy(xaAirProperListP(tst)) &&
		(xaListLen(tst) == 2) &&
		symbolp(nth(1, tst)) &&
		(!(nth(1, tst) == nil)) &&
		(!(alEq(nth(1, tst), true)))) {
		return alCons(xaAirLCwNarrow(nth(1, tst), "vec", env), env)
	} else if (symbolp(tst) && (!(tst == nil)) && (!(alEq(tst, true)))) {
		vk := alGet(alHead(env), tst)
		if alEqual(vk, "plist") {
			return alCons(xaAirLCwNarrow(tst, "ppair", env), xaAirLCwNarrow(tst, "nil", env))
		} else if alEqual(vk, "list") {
			return alCons(xaAirLCwNarrow(tst, "pair", env), xaAirLCwNarrow(tst, "nil", env))
		} else if alTruthy(xaAirLCwOptP(vk)) {
			return alCons(xaAirLCwNarrow(tst, alTail(vk), env), xaAirLCwNarrow(tst, "nil", env))
		} else {
			return alCons(env, env)
		}
	} else if (pairp(tst) &&
		pairp(alTail(tst)) &&
		(alTail(alTail(tst)) == nil) &&
		symbolp(nth(1, tst)) &&
		(!(nth(1, tst) == nil)) &&
		(!(alEq(nth(1, tst), true)))) {
		bn := xaAirLCwBiHead(alHead(tst), env, ctx)
		k := func() any { if (bn == nil) { return nil }; return xaAirLPredKind(bn) }()
		if (k == nil) {
			return alCons(env, env)
		} else {
			return alCons(xaAirLCwNarrow(nth(1, tst), k, env), env)
		}
	} else {
		return alCons(env, env)
	}
}

// Then-scope of an `and` of tests: each atomic conjunct narrows the scope seen by the rest.
func xaAirLCwRefineAnd(conj any, env any, ctx any) any {
	if (!pairp(conj)) {
		return env
	} else {
		return xaAirLCwRefineAnd(alTail(conj), alHead(xaAirLCwRefineAtom(alHead(conj), env, ctx)), ctx)
	}
}

// Branch scopes of a test: an atomic test, its builtin `null`/`not` negation (scopes swapped), or an `and` form.
func xaAirLCwRefine(tst any, env any, ctx any) any {
	bn := func() any { if (pairp(tst) && alTruthy(xaAirProperListP(tst))) { return xaAirLCwBiHead(alHead(tst), env, ctx) }; return nil }()
	if ((alEqual(bn, "null") || alEqual(bn, "not")) &&
		pairp(alTail(tst)) &&
		(alTail(alTail(tst)) == nil)) {
		r := xaAirLCwRefineAtom(nth(1, tst), env, ctx)
		return alCons(alTail(r), alHead(r))
	} else if alEqual(bn, "and") {
		return alCons(xaAirLCwRefineAnd(alTail(tst), env, ctx), env)
	} else {
		return xaAirLCwRefineAtom(tst, env, ctx)
	}
}

// Pair each `and` operand with its scope (narrowed by the atomic tests before it), in reverse order.
func xaAirLCwAndScopes(args any, env any, ctx any, acc any) any {
	if (!pairp(args)) {
		return acc
	} else {
		return xaAirLCwAndScopes(
			alTail(args),
			alHead(xaAirLCwRefineAtom(alHead(args), env, ctx)),
			ctx,
			alCons(alCons(alHead(args), env), acc),
		)
	}
}

// Prepend frames for reversed `(expr . scope)` pairs, popping every value but the last.
func xaAirLCwPushScopedRev(rpairs any, ks any, lastP any) any {
	if (rpairs == nil) {
		return ks
	} else {
		return xaAirLCwPushScopedRev(
			alTail(rpairs),
			func() any { if alTruthy(lastP) { return alCons([]any{alSym("ev"), alHead(alHead(rpairs)), alTail(alHead(rpairs))}, ks) }; return alCons([]any{alSym("ev"), alHead(alHead(rpairs)), alTail(alHead(rpairs))}, alCons([]any{alSym("pop")}, ks)) }(),
			nil,
		)
	}
}

// Prepend frames for reversed `or` operands, projecting each non-final result to its non-nil slot-0 kind.
func xaAirLCwPushOrRev(rargs any, env any, ks any, lastP any) any {
	if (rargs == nil) {
		return ks
	} else {
		return xaAirLCwPushOrRev(
			alTail(rargs),
			env,
			alCons([]any{alSym("ev"), alHead(rargs), env}, func() any { if alTruthy(lastP) { return ks }; return alCons([]any{alSym("one-nonnil")}, ks) }()),
			nil,
		)
	}
}

// True when some `cond` clause always matches (an unshadowed `t`/`else`/`otherwise` test, or a literal test with a body).
func xaAirLCwCondHasDef(cls any, env any, fnSigs any) any {
	if (cls == nil) {
		return nil
	} else if (pairp(alHead(cls)) &&
		alTruthy(func() any {
			tst := alHead(alHead(cls))
			return alOr(
				xaAirLCwCondDefaultP(tst, alHead(env), fnSigs),
				func() any {
					return (pairp(alTail(alHead(cls))) && (numberp(tst) || stringp(tst)))
				},
			)
		}())) {
		return true
	} else {
		return xaAirLCwCondHasDef(alTail(cls), env, fnSigs)
	}
}

// Prepend the frames of reversed `cond` clauses: a default yields its body (or `t`), a 1-element clause its test value,
// any other clause its body (in the test's then-scope) after the popped test. Malformed clauses yield `'none`.
func xaAirLCwPushCondRev(rcls any, env any, ctx any, ks any) any {
	if (rcls == nil) {
		return ks
	} else {
		cl := alHead(rcls)
		fnSigs := alVecRef(ctx, 1)
		return xaAirLCwPushCondRev(
			alTail(rcls),
			env,
			ctx,
			func() any {
				if (!(pairp(cl) && alTruthy(xaAirProperListP(cl)))) {
					return alCons([]any{alSym("push"), alSym("none")}, ks)
				} else {
					tst := alHead(cl)
					body := alTail(cl)
					dflt := alOr(
						xaAirLCwCondDefaultP(tst, alHead(env), fnSigs),
						func() any {
							return ((!(body == nil)) && (numberp(tst) || stringp(tst)))
						},
					)
					if (alTruthy(dflt) && (body == nil)) {
						return alCons([]any{alSym("push"), "symbol"}, ks)
					} else if alTruthy(dflt) {
						return xaAirLCwPushSeq(body, env, ks)
					} else if (body == nil) {
						return alCons([]any{alSym("ev"), tst, env}, alCons([]any{alSym("one")}, ks))
					} else {
						return alCons([]any{alSym("ev"), tst, env}, alCons([]any{alSym("pop")}, xaAirLCwPushSeq(body, alHead(xaAirLCwRefine(tst, env, ctx)), ks)))
					}
				}
			}(),
		)
	}
}

// Prepend the frames of reversed `case` clauses (keys are literal data; empty bodies yield `nil`).
func xaAirLCwPushCaseRev(rcls any, env any, ks any) any {
	if (rcls == nil) {
		return ks
	} else {
		cl := alHead(rcls)
		return xaAirLCwPushCaseRev(
			alTail(rcls),
			env,
			func() any { if (!(pairp(cl) && alTruthy(xaAirProperListP(cl)))) { return alCons([]any{alSym("push"), alSym("none")}, ks) }; return xaAirLCwPushSeq(alTail(cl), env, ks) }(),
		)
	}
}

// True when some `case` clause is a `t`/`else` default.
func xaAirLCwCaseHasDef(cls any) any {
	if (cls == nil) {
		return nil
	} else if (pairp(alHead(cls)) && alTruthy(xaAirLIsCaseDefaultP(alHead(alHead(cls))))) {
		return true
	} else {
		return xaAirLCwCaseHasDef(alTail(cls))
	}
}

// Collect `(name rhs)` pairs of a `let` binding list via `xa-air-l-let-bind-name`, or `'bad` for a malformed binding.
func xaAirLCwLetPairs(bs any, acc any) any {
	if (bs == nil) {
		return reverse(acc)
	} else if (!pairp(bs)) {
		return alSym("bad")
	} else {
		b0 := xaAirLLetBindName(alHead(bs))
		if (b0 == nil) {
			return alSym("bad")
		} else {
			return xaAirLCwLetPairs(alTail(bs), alCons(b0, acc))
		}
	}
}

// Project the names (`which` = 0) or right-hand sides (`which` = 1) of `(name rhs)` binding pairs.
func xaAirLCwPairCol(ps any, which any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaAirLCwPairCol(alTail(ps), which, alCons(nth(which, alHead(ps)), acc))
	}
}

// Evaluate the next `let*` binding's right-hand side (bound by a `lets` frame), or queue the body once all are bound.
func xaAirLCwLetsStep(bs any, body any, env any, ks any, vs any, ctx any) any {
	if (bs == nil) {
		return xaAirLCwRun(xaAirLCwPushSeq(body, env, ks), vs, ctx)
	} else {
		b0 := func() any { if pairp(bs) { return xaAirLLetBindName(alHead(bs)) }; return nil }()
		if (b0 == nil) {
			return xaAirLCwRun(ks, alCons(alSym("none"), vs), ctx)
		} else {
			return xaAirLCwEv(
				nth(1, b0),
				env,
				alCons([]any{alSym("lets"), alHead(b0), alTail(bs), body, env}, ks),
				vs,
				ctx,
			)
		}
	}
}

// Queue the next `->>` step as a call whose last argument is the threaded value already on the kind stack, resolving
// the step head like `xa-air-l-eval-thread-step`.
func xaAirLCwThread(steps any, env any, ks any, vs any, ctx any) any {
	if (steps == nil) {
		return xaAirLCwRun(ks, vs, ctx)
	} else {
		step := alHead(steps)
		if (pairp(step) && (!alTruthy(xaAirProperListP(step)))) {
			return xaAirLCwRun(ks, alCons(alSym("none"), xaAirLCwDrop(vs, 1)), ctx)
		} else {
			hd := func() any { if pairp(step) { return alHead(step) }; return step }()
			eargs := func() any { if pairp(step) { return alTail(step) }; return nil }()
			argc := alWrap((xaListLen(eargs) + 1))
			k1 := alCons([]any{alSym("thread"), alTail(steps), env}, ks)
			if ((hd == nil) || (!symbolp(hd))) {
				return xaAirLCwRun(
					xaAirLCwPushArgs(
						alCons(hd, eargs),
						env,
						alCons([]any{alSym("popn"), alWrap((argc + 1)), alSym("none")}, k1),
					),
					vs,
					ctx,
				)
			} else {
				hn := alStr(hd)
				if alHas(alHead(env), hd) {
					return xaAirLCwRun(
						xaAirLCwPushArgs(eargs, env, alCons([]any{alSym("popn"), argc, alSym("none")}, k1)),
						vs,
						ctx,
					)
				} else if alTruthy(xaBiAliasP(hn)) {
					return xaAirLCwRun(
						xaAirLCwPushArgs(eargs, env, alCons([]any{alSym("bit"), xaBiName(hn), argc}, k1)),
						vs,
						ctx,
					)
				} else if alTruthy(xaSbHasP(hn, alVecRef(ctx, 1))) {
					if (argc == nth(0, xaSbGetVal(hn, alVecRef(ctx, 1)))) {
						return xaAirLCwRun(xaAirLCwPushArgs(eargs, env, alCons([]any{alSym("callt"), hn, argc}, k1)), vs, ctx)
					} else {
						return xaAirLCwRun(
							xaAirLCwPushArgs(eargs, env, alCons([]any{alSym("popn"), argc, alSym("none")}, k1)),
							vs,
							xaAirLCwEscape(hn, ctx),
						)
					}
				} else {
					return xaAirLCwRun(xaAirLCwPushArgs(eargs, env, alCons([]any{alSym("bit"), hn, argc}, k1)), vs, ctx)
				}
			}
		}
	}
}

// Queue a call whose head symbol resolves like `xa-air-l-plan-call-opts`: `__xa_b_` alias, lexical closure, user
// function (a direct call site, or an escape on an arity mismatch), then builtin.
func xaAirLCwEvCall(hd any, args any, argc any, env any, ks any, vs any, ctx any) any {
	if alHas(alHead(env), hd) {
		return xaAirLCwRun(
			xaAirLCwPushArgs(args, env, alCons([]any{alSym("popn"), argc, alSym("none")}, ks)),
			vs,
			ctx,
		)
	} else {
		hn := alStr(hd)
		c0 := func() any { if (alLen(hn) > 0) { return alAt(hn, 0) }; return 0 }()
		isAl := alAnd((c0 == 95), func() any { return xaBiAliasP(hn) })
		if ((alEq(hd, alSym("vec")) || (alTruthy(isAl) && alEq(hd, alSym("__xa_b_vec")))) &&
			(alTruthy(isAl) || (!(alTruthy(xaSbHasP(hn, alVecRef(ctx, 1)))))) &&
			(!(xaAirLCwVecLitKind(args, argc) == nil))) {
			return xaAirLCwRun(
				xaAirLCwPushArgs(
					args,
					env,
					alCons([]any{alSym("popn"), argc, xaAirLCwVecLitKind(args, argc)}, ks),
				),
				vs,
				ctx,
			)
		} else if alTruthy(isAl) {
			return xaAirLCwRun(
				xaAirLCwPushArgs(args, env, alCons(xaRecCwBiFrame(xaBiName(hn), args, argc), ks)),
				vs,
				ctx,
			)
		} else {
			sig := xaSbGetVal(hn, alVecRef(ctx, 1))
			if (sig == nil) {
				return xaAirLCwRun(xaAirLCwPushArgs(args, env, alCons(xaRecCwBiFrame(hn, args, argc), ks)), vs, ctx)
			} else if (argc == nth(0, sig)) {
				return xaAirLCwRun(
					xaAirLCwPushArgs(args, env, alCons([]any{alSym("call"), hn, argc, sig}, ks)),
					vs,
					ctx,
				)
			} else {
				return xaAirLCwRun(
					xaAirLCwPushArgs(args, env, alCons([]any{alSym("popn"), argc, alSym("none")}, ks)),
					vs,
					xaAirLCwEscape(hn, ctx),
				)
			}
		}
	}
}

// True when leading byte `c0` can begin a special form dispatched by `xa-air-l-cw-ev-list`.
func xaAirLCwSpecialC0P(c0 any) any {
	return ((c0 == 45) || ((c0 >= 95) && (c0 <= 119) && ((alShr(26174589, alWrap((c0 - 95))) & 1) == 1)))
}

// Element count of a proper list, or -1 for an improper one (xa-air-proper-list-p and xa-list-len in one pass).
func xaAirLCwPlen(xs any, n int64) int64 {
	if (xs == nil) {
		return n
	} else if pairp(xs) {
		return xaAirLCwPlen(alTail(xs), alWrap((n + 1)))
	} else {
		return -1
	}
}

// Dispatch a list form, mirroring the special forms of `xa-air-l-eval-call` (anything malformed yields `'none`, since
// lowering rejects it anyway). `e` is a pair, so it is a proper list exactly when its argument list is.
func xaAirLCwEvList(e any, env any, ks any, vs any, ctx any) any {
	return xaAirLCwEvForm(e, xaAirLCwPlen(alTail(e), 0), env, ks, vs, ctx)
}

// xa-air-l-cw-ev-list for a form with argument count `argc` (-1 for an improper list).
func xaAirLCwEvForm(e any, argc any, env any, ks any, vs any, ctx any) any {
	if (argc < 0) {
		return xaAirLCwRun(ks, alCons(alSym("none"), vs), ctx)
	} else {
		hd := alHead(e)
		args := alTail(e)
		if (!symbolp(hd)) {
			return xaAirLCwRun(
				xaAirLCwPushArgs(e, env, alCons([]any{alSym("popn"), alWrap((argc + 1)), alSym("none")}, ks)),
				vs,
				ctx,
			)
		} else if alEq(hd, alSym("if")) {
			if ((argc < 2) || (argc > 3)) {
				return xaAirLCwRun(ks, alCons(alSym("none"), vs), ctx)
			} else {
				rf := xaAirLCwRefine(nth(0, args), env, ctx)
				return xaAirLCwEv(
					nth(0, args),
					env,
					alCons([]any{alSym("pop")}, alCons([]any{alSym("ev"), nth(1, args), alHead(rf)}, alCons(func() any { if (argc == 3) { return []any{alSym("ev"), nth(2, args), alTail(rf)} }; return []any{alSym("push"), "nil"} }(), alCons([]any{alSym("join"), 2}, ks)))),
					vs,
					ctx,
				)
			}
		} else if alEq(hd, alSym("let")) {
			sp := func() any { if pairp(args) { return xaAirLCwLetSplit(alHead(args), nil, nil) }; return alSym("bad") }()
			if alEq(sp, alSym("bad")) {
				return xaAirLCwRun(ks, alCons(alSym("none"), vs), ctx)
			} else {
				return xaAirLCwRun(
					xaAirLCwPushArgs(
						alTail(sp),
						env,
						alCons([]any{alSym("letb"), alHead(sp), alTail(args), env}, ks),
					),
					vs,
					ctx,
				)
			}
		} else if alEq(hd, alSym("let*")) {
			if (pairp(args) && alTruthy(xaAirProperListP(alHead(args)))) {
				return xaAirLCwLetsStep(alHead(args), alTail(args), env, ks, vs, ctx)
			} else {
				return xaAirLCwRun(ks, alCons(alSym("none"), vs), ctx)
			}
		} else if alEq(hd, alSym("cond")) {
			hasdef := xaAirLCwCondHasDef(args, env, alVecRef(ctx, 1))
			tail := func() any { if alTruthy(hasdef) { return alCons([]any{alSym("join"), argc}, ks) }; return alCons([]any{alSym("push"), "nil"}, alCons([]any{alSym("join"), alWrap((argc + 1))}, ks)) }()
			return xaAirLCwRun(xaAirLCwPushCondRev(reverse(args), env, ctx, tail), vs, ctx)
		} else if alEq(hd, alSym("quote")) {
			return xaAirLCwRun(
				ks,
				alCons(func() any { if (argc == 1) { return xaAirLCwDatumKind(alHead(args)) }; return alSym("none") }(), vs),
				ctx,
			)
		} else if alEq(hd, alSym("and")) {
			if (args == nil) {
				return xaAirLCwRun(ks, alCons("symbol", vs), ctx)
			} else if (alTail(args) == nil) {
				return xaAirLCwEv(alHead(args), env, ks, vs, ctx)
			} else {
				return xaAirLCwRun(
					xaAirLCwPushScopedRev(
						xaAirLCwAndScopes(args, env, ctx, nil),
						alCons([]any{alSym("push"), "nil"}, alCons([]any{alSym("join"), 2}, ks)),
						true,
					),
					vs,
					ctx,
				)
			}
		} else if alEq(hd, alSym("or")) {
			if (args == nil) {
				return xaAirLCwRun(ks, alCons("nil", vs), ctx)
			} else {
				return xaAirLCwRun(
					xaAirLCwPushOrRev(reverse(args), env, alCons([]any{alSym("join"), argc}, ks), true),
					vs,
					ctx,
				)
			}
		} else if (alEq(hd, alSym("progn")) || alEq(hd, alSym("with-arena"))) {
			return xaAirLCwRun(xaAirLCwPushSeq(args, env, ks), vs, ctx)
		} else if alEq(hd, alSym("case")) {
			if (argc < 1) {
				return xaAirLCwRun(ks, alCons(alSym("none"), vs), ctx)
			} else {
				cls := alTail(args)
				ncl := xaListLen(cls)
				tail := func() any { if alTruthy(xaAirLCwCaseHasDef(cls)) { return alCons([]any{alSym("join"), ncl}, ks) }; return alCons([]any{alSym("push"), "nil"}, alCons([]any{alSym("join"), alWrap((ncl + 1))}, ks)) }()
				return xaAirLCwEv(
					alHead(args),
					env,
					alCons([]any{alSym("pop")}, xaAirLCwPushCaseRev(reverse(cls), env, tail)),
					vs,
					ctx,
				)
			}
		} else if alEq(hd, alSym("__xa_vec_lit")) {
			k := func() any {
				if ((argc >= 1) &&
					numberp(alHead(args)) &&
					(!f64p(alHead(args))) &&
					alTruthy(xaAirLFixnumFits(alHead(args)))) {
					return []any{alSym("r"), alHead(args), alHead(args), argc}
				} else {
					return []any{alSym("s"), alSym("tup"), argc}
				}
			}()
			return xaAirLCwRun(ks, alCons(k, vs), ctx)
		} else if alEq(hd, alSym("__xa_uniq")) {
			if (argc >= 2) {
				return xaAirLCwEv(nth(1, args), env, ks, vs, ctx)
			} else {
				return xaAirLCwRun(ks, alCons(alSym("none"), vs), ctx)
			}
		} else if alEq(hd, alSym("lambda")) {
			if ((argc < 2) || (!alTruthy(xaAirProperListP(alHead(args))))) {
				return xaAirLCwRun(ks, alCons(alSym("none"), vs), ctx)
			} else {
				lsq := xaAirLScanSetqNames(alTail(args))
				lvm := func() any { if (lsq == nil) { return alHead(env) }; return xaAirLCwForget(mapKeys(lsq), alHead(env)) }()
				br := xaAirLCwBindUnknown(alHead(args), alCons(lvm, lsq), ctx)
				return xaAirLCwRun(
					xaAirLCwPushSeq(alTail(args), alHead(br), alCons([]any{alSym("popn"), 1, "closure"}, ks)),
					vs,
					alTail(br),
				)
			}
		} else if alEq(hd, alSym("values")) {
			return xaAirLCwRun(xaAirLCwPushArgs(args, env, alCons([]any{alSym("values"), argc}, ks)), vs, ctx)
		} else if (alEq(hd, alSym("mv-let")) || alEq(hd, alSym("bind"))) {
			if ((argc < 2) || (!alTruthy(xaAirProperListP(alHead(args))))) {
				return xaAirLCwRun(ks, alCons(alSym("none"), vs), ctx)
			} else {
				return xaAirLCwEv(
					nth(1, args),
					env,
					alCons([]any{alSym("mvbind"), alHead(args), alTail(alTail(args)), env}, ks),
					vs,
					ctx,
				)
			}
		} else if alEq(hd, alSym("->>")) {
			if (argc < 1) {
				return xaAirLCwRun(ks, alCons(alSym("none"), vs), ctx)
			} else {
				return xaAirLCwEv(alHead(args), env, alCons([]any{alSym("thread"), alTail(args), env}, ks), vs, ctx)
			}
		} else if alEq(hd, alSym("__xa_setq")) {
			if (argc == 2) {
				return xaAirLCwEv(nth(1, args), env, alCons([]any{alSym("popn"), 1, alSym("none")}, ks), vs, ctx)
			} else {
				return xaAirLCwRun(ks, alCons(alSym("none"), vs), ctx)
			}
		} else if (alEq(hd, alSym("__xa_raw_f64_struct")) || alEq(hd, alSym("__xa_raw_i64_struct"))) {
			if (argc < 1) {
				return xaAirLCwRun(ks, alCons(alSym("none"), vs), ctx)
			} else {
				return xaAirLCwRun(
					xaAirLCwPushArgs(
						alTail(args),
						env,
						alCons([]any{
							alSym("popn"),
							alWrap((argc - 1)),
							xaAirLCwRawCtorKind(alEq(hd, alSym("__xa_raw_f64_struct")), args, argc),
						}, ks),
					),
					vs,
					ctx,
				)
			}
		} else if alEq(hd, alSym("__xa_raw_f64_ref")) {
			if (argc == 2) {
				return xaAirLCwRun(
					xaAirLCwPushArgs(args, env, alCons([]any{alSym("rawref"), nth(1, args)}, ks)),
					vs,
					ctx,
				)
			} else {
				return xaAirLCwRun(ks, alCons(alSym("none"), vs), ctx)
			}
		} else if (alEq(hd, alSym("__xa_while")) ||
			alEq(hd, alSym("__xa_raw_i64_ref")) ||
			alEq(hd, alSym("__xa_plain_vec_p")) ||
			alEq(hd, alSym("__xa_raw_f64_struct_p")) ||
			alEq(hd, alSym("__xa_raw_i64_struct_p")) ||
			alEq(hd, alSym("__xa_lam_ret"))) {
			return xaAirLCwRun(
				xaAirLCwPushArgs(args, env, alCons([]any{alSym("popn"), argc, alSym("none")}, ks)),
				vs,
				ctx,
			)
		} else if alEq(hd, alSym("catch-return")) {
			return xaAirLCwRun(
				xaAirLCwPushSeq(args, env, alCons([]any{alSym("popn"), 1, alSym("none")}, ks)),
				vs,
				ctx,
			)
		} else if alEq(hd, alSym("return-val")) {
			return xaAirLCwRun(
				xaAirLCwPushArgs(args, env, alCons([]any{alSym("popn"), argc, alSym("bot")}, ks)),
				vs,
				ctx,
			)
		} else if (alEq(hd, alSym("def")) ||
			alEq(hd, alSym("def-")) ||
			alEq(hd, alSym("defun")) ||
			alEq(hd, alSym("defun-local")) ||
			alEq(hd, alSym("export"))) {
			return xaAirLCwRun(ks, alCons(alSym("none"), vs), ctx)
		} else {
			return xaAirLCwEvCall(hd, args, argc, env, ks, vs, ctx)
		}
	}
}

// Evaluate one AST expression of the closed-world walk: push its kind, or the frames computing it, and resume.
func xaAirLCwEv(e any, env any, ks any, vs any, ctx any) any {
	if (e == nil) {
		return xaAirLCwRun(ks, alCons("nil", vs), ctx)
	} else if symbolp(e) {
		vk := alGet(alHead(env), e)
		if (!(vk == nil)) {
			return xaAirLCwRun(ks, alCons(vk, vs), ctx)
		} else {
			r := xaAirLCwSymKind(e, env, ctx)
			return xaAirLCwRun(ks, alCons(alHead(r), vs), alTail(r))
		}
	} else if pairp(e) {
		return xaAirLCwEvList(e, env, ks, vs, ctx)
	} else {
		return xaAirLCwRun(ks, alCons(xaAirLCwDatumKind(e), vs), ctx)
	}
}

// Elementwise AND of a candidate's guard proofs with whether each argument kind satisfies its parameter's guard.
func xaAirLCwAndProofs(pg any, kinds any, old any, acc any) any {
	if (pg == nil) {
		return reverse(acc)
	} else {
		ok := alAnd(
			pairp(old),
			func() any {
				return alAnd(
					alHead(old),
					func() any {
						return alOr(
							(alHead(pg) == nil),
							func() any {
								return xaAirLCwSatP(
									func() any { if pairp(kinds) { return xaAirLCwK1(alHead(kinds)) }; return alSym("none") }(),
									alHead(pg),
								)
							},
						)
					},
				)
			},
		)
		return xaAirLCwAndProofs(
			alTail(pg),
			func() any { if pairp(kinds) { return alTail(kinds) }; return nil }(),
			func() any { if pairp(old) { return alTail(old) }; return nil }(),
			alCons(func() any { if alTruthy(ok) { return true }; return nil }(), acc),
		)
	}
}

// Record one direct call of `nm` (argument kinds `kinds`, in order) against its hypotheses and, escaped or not, its
// guard proofs, marking a candidate called (slot 12). While logging in `xa-air-l-cw-fix`, only appends the log event.
func xaAirLCwRecord(nm any, kinds any, ctx0 any) any {
	lg := alVecRef(ctx0, 7)
	if (!(lg == nil)) {
		if (alTruthy(xaSbHasP(nm, alVecRef(ctx0, 0))) || alTruthy(xaCwhEligP(nm, ctx0))) {
			return xaAirLCwCtxSet(
				ctx0,
				7,
				alCons(alSym("log"), alCons(alCons(alSym("rec"), alCons(nm, kinds)), alTail(lg))),
			)
		} else {
			return ctx0
		}
	} else {
		ctx1 := xaCwhNote(nm, kinds, ctx0)
		cs := alVecRef(ctx1, 12)
		candP := xaSbHasP(nm, alVecRef(ctx1, 0))
		ctx := func() any { if ((!alTruthy(candP)) || alTruthy(xaSbHasP(nm, cs))) { return ctx1 }; return xaAirLCwCtxSet(ctx1, 12, xaSbPut(nm, true, cs)) }()
		pg := xaSbGetVal(nm, alVecRef(ctx, 0))
		if (!(pg == nil)) {
			old := xaSbGetVal(nm, alVecRef(ctx, 2))
			np := xaAirLCwAndProofs(pg, kinds, old, nil)
			if alEqual(np, old) {
				return ctx
			} else {
				return xaAirLCwCtxSet(ctx, 2, xaSbPut(nm, np, alVecRef(ctx, 2)))
			}
		} else {
			return ctx
		}
	}
}

// Single-value views of a kind list (builtin arguments).
func xaAirLCwK1All(ks any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		return xaAirLCwK1All(alTail(ks), alCons(xaAirLCwK1(alHead(ks)), acc))
	}
}

// True for the builtins whose xa-air-l-cw-bi-kind result reads their argument kinds (`vec-set`, `put`, `at`) or count
// (`list`, `vec`); every other builtin's result kind depends on its name alone.
func xaAirLCwBiDepP(bn any) any {
	return (alEqual(bn, "put") ||
		alEqual(bn, "at") ||
		alEqual(bn, "list") ||
		alEqual(bn, "vec") ||
		alEqual(bn, "vec-set") ||
		alEqual(bn, "cons") ||
		alEqual(bn, "cdr"))
}

// Result kind of a builtin outside xa-air-l-cw-bi-dep-p through the context's per-module memo (result kinds are never
// nil, so a nil read is a miss). Returns `(kind . ctx)`.
func xaAirLCwBiMemo(bn any, ctx any) any {
	hit := xaSbGetVal(bn, alVecRef(ctx, 8))
	if (!(hit == nil)) {
		return alCons(hit, ctx)
	} else {
		k := xaAirLCwBiKind(bn, 0, nil)
		return alCons(k, xaAirLCwCtxSet(ctx, 8, xaSbPut(bn, k, alVecRef(ctx, 8))))
	}
}

// Frame interpreter of the closed-world walk over the continuation stack `ks` and kind stack `vs`, returning the final
// `(vs . ctx)`; `ctx` is the closed-world context of xa-air-l-cw-ctx-set.
func xaAirLCwRun(ks any, vs any, ctx any) any {
	if (ks == nil) {
		return alCons(vs, ctx)
	} else {
		fr := alHead(ks)
		rem := alTail(ks)
		tag := alHead(fr)
		if alEq(tag, alSym("ev")) {
			d := alTail(fr)
			return xaAirLCwEv(alHead(d), alHead(alTail(d)), rem, vs, ctx)
		} else if alEq(tag, alSym("evs")) {
			d := alTail(fr)
			xs := alHead(d)
			env := alTail(d)
			return xaAirLCwEv(
				alHead(xs),
				env,
				func() any { if pairp(alTail(xs)) { return alCons(alCons(alSym("evs"), alCons(alTail(xs), env)), rem) }; return rem }(),
				vs,
				ctx,
			)
		} else if alEq(tag, alSym("pop")) {
			return xaAirLCwRun(rem, alTail(vs), ctx)
		} else if alEq(tag, alSym("push")) {
			return xaAirLCwRun(rem, alCons(alHead(alTail(fr)), vs), ctx)
		} else if alEq(tag, alSym("one")) {
			return xaAirLCwRun(rem, alCons(xaAirLCwK1(alHead(vs)), alTail(vs)), ctx)
		} else if alEq(tag, alSym("one-nonnil")) {
			return xaAirLCwRun(rem, alCons(xaAirLCwNonnil(alHead(vs)), alTail(vs)), ctx)
		} else if alEq(tag, alSym("popn")) {
			d := alTail(fr)
			return xaAirLCwRun(rem, alCons(alHead(alTail(d)), xaAirLCwDrop(vs, alHead(d))), ctx)
		} else if alEq(tag, alSym("join")) {
			pr := xaAirLCwPopJoin(vs, alHead(alTail(fr)), alSym("bot"))
			return xaAirLCwRun(rem, alCons(alHead(pr), alTail(pr)), ctx)
		} else if alEq(tag, alSym("bi")) {
			d := alTail(fr)
			bn := alHead(d)
			n := alHead(alTail(d))
			if alTruthy(xaAirLCwBiDepP(bn)) {
				pr := xaAirLCwTake(vs, n, nil)
				return xaAirLCwRun(rem, alCons(xaAirLCwBiKind(bn, n, xaAirLCwK1All(alHead(pr), nil)), alTail(pr)), ctx)
			} else {
				mk := xaAirLCwBiMemo(bn, ctx)
				return xaAirLCwRun(rem, alCons(alHead(mk), xaAirLCwDrop(vs, n)), alTail(mk))
			}
		} else if alEq(tag, alSym("bit")) {
			if alTruthy(xaAirLCwBiDepP(nth(1, fr))) {
				pr := xaAirLCwTake(vs, alWrap((nth(2, fr) - 1)), nil)
				prev := func() any { if pairp(alTail(pr)) { return alHead(alTail(pr)) }; return alSym("none") }()
				return xaAirLCwRun(
					rem,
					alCons(xaAirLCwBiKind(
						nth(1, fr),
						nth(2, fr),
						xaAirLCwK1All(xaAppendFast(alHead(pr), []any{prev}), nil),
					), xaAirLCwDrop(alTail(pr), 1)),
					ctx,
				)
			} else {
				mk := xaAirLCwBiMemo(nth(1, fr), ctx)
				return xaAirLCwRun(rem, alCons(alHead(mk), xaAirLCwDrop(vs, nth(2, fr))), alTail(mk))
			}
		} else if alEq(tag, alSym("call")) {
			d := alTail(fr)
			nm := alHead(d)
			pr := xaAirLCwTake(vs, alHead(alTail(d)), nil)
			rk := xaSbGetVal(nm, alVecRef(ctx, 4))
			return xaAirLCwRun(
				rem,
				alCons(xaAirLCwRetKindRk(alHead(alTail(alTail(d))), rk), alTail(pr)),
				xaAirLCwNoteCallRk(nm, (!(rk == nil)), xaAirLCwRecord(nm, alHead(pr), ctx)),
			)
		} else if alEq(tag, alSym("callt")) {
			pr := xaAirLCwTake(vs, alWrap((nth(2, fr) - 1)), nil)
			prev := func() any { if pairp(alTail(pr)) { return alHead(alTail(pr)) }; return alSym("none") }()
			return xaAirLCwRun(
				rem,
				alCons(xaAirLCwRetKind(nth(1, fr), ctx), xaAirLCwDrop(alTail(pr), 1)),
				xaAirLCwNoteCall(
					nth(1, fr),
					xaAirLCwRecord(nth(1, fr), xaAppendFast(alHead(pr), []any{prev}), ctx),
				),
			)
		} else if alEq(tag, alSym("values")) {
			pr := xaAirLCwTake(vs, nth(1, fr), nil)
			return xaAirLCwRun(rem, alCons(alCons(alSym("mv"), xaAirLCwK1All(alHead(pr), nil)), alTail(pr)), ctx)
		} else if alEq(tag, alSym("rawref")) {
			obj := xaAirLCwK1(nth(1, vs))
			idx := nth(1, fr)
			return xaAirLCwRun(
				rem,
				alCons(func() any {
					if alEq(obj, alSym("bot")) {
						return alSym("bot")
					} else if (!(numberp(idx) && (!f64p(idx)) && alTruthy(xaAirLFixnumFits(idx)) && (idx >= 1))) {
						return alSym("none")
					} else if (alEqual(obj, "raw-f64-struct") ||
						(alTruthy(xaAirLCwStP(obj)) && alEqual(xaAirLCwStBase(obj), "raw-f64-struct"))) {
						return "f64"
					} else {
						return alSym("none")
					}
				}(), xaAirLCwDrop(vs, 2)),
				ctx,
			)
		} else if alEq(tag, alSym("letb")) {
			names := nth(1, fr)
			pr := xaAirLCwTake(vs, xaListLen(names), nil)
			br := xaAirLCwBindAll(names, alHead(pr), nth(3, fr), ctx)
			return xaAirLCwRun(xaAirLCwPushSeq(nth(2, fr), alHead(br), rem), alTail(pr), alTail(br))
		} else if alEq(tag, alSym("lets")) {
			br := xaAirLCwBind(nth(1, fr), alHead(vs), nth(4, fr), ctx)
			return xaAirLCwLetsStep(nth(2, fr), nth(3, fr), alHead(br), rem, alTail(vs), alTail(br))
		} else if alEq(tag, alSym("mvbind")) {
			br := xaAirLCwBindMv(nth(1, fr), alHead(vs), nth(3, fr), ctx)
			return xaAirLCwRun(xaAirLCwPushSeq(nth(2, fr), alHead(br), rem), alTail(vs), alTail(br))
		} else if alEq(tag, alSym("thread")) {
			return xaAirLCwThread(nth(1, fr), nth(2, fr), rem, vs, ctx)
		} else if (alEq(tag, alSym("rput")) ||
			alEq(tag, alSym("rget")) ||
			alEq(tag, alSym("rlit")) ||
			alEq(tag, alSym("vop"))) {
			r := xaRecCwStep(fr, vs, ctx)
			return xaAirLCwRun(rem, alHead(r), alTail(r))
		} else {
			return xaAirLCwRun(rem, vs, ctx)
		}
	}
}

// Map each parameter's interned symbol to its runtime guard kind (unknown when unguarded or reassigned by `__xa_setq`).
// !unique: vm: !map, -> !map
func xaAirLCwParamEnv(rnames any, pguards any, sq any, vm map[any]any) map[any]any {
	if (!pairp(rnames)) {
		return vm
	} else {
		nm := alHead(rnames)
		g := func() any { if pairp(pguards) { return alHead(pguards) }; return nil }()
		k := func() any { if ((g == nil) || ((!(sq == nil)) && alTruthy(xaSbHasP(nm, sq)))) { return alSym("none") }; return g }()
		return xaAirLCwParamEnv(
			alTail(rnames),
			func() any { if pairp(pguards) { return alTail(pguards) }; return nil }(),
			sq,
			func() any { if alTruthy(xaBiAliasP(nm)) { return vm }; return alPut(vm, alSym(nm), k) }(),
		)
	}
}

// Mark candidates shadowed by a definition's parameter names as escaped.
func xaAirLCwMarkNames(rnames any, ctx any) any {
	if (!pairp(rnames)) {
		return ctx
	} else {
		return xaAirLCwMarkNames(
			alTail(rnames),
			func() any { if stringp(alHead(rnames)) { return xaAirLCwEscape(alHead(rnames), ctx) }; return ctx }(),
		)
	}
}

// Walk one definition body with its parameters' guard kinds in scope, returning `(body-kind . ctx)`. `sq` is the
// body's `__xa_setq` name set (xa-air-l-scan-setq-names), computed once so repeated fixpoint walks reuse it.
func xaAirLCwWalkDefSq(d any, sq any, ctx any) any {
	body := nth(4, d)
	rnames := nth(9, d)
	env := alCons(xaAirLCwParamEnv(rnames, xaCwhGuards(nth(0, d), xaAirLCwGuards(d), ctx), sq, map[any]any{}), sq)
	r := xaAirLCwRun(xaAirLCwPushSeq(body, env, nil), nil, xaAirLCwMarkNames(rnames, ctx))
	return alCons(func() any { if pairp(alHead(r)) { return alHead(alHead(r)) }; return alSym("none") }(), alTail(r))
}

// Record every definition's direct calls and escapes (the final pass, with converged return kinds); returns
// `(ctx . body-kinds)` (a name defined twice gets the unknown kind). `sqs` lists each definition's setq name set.
func xaAirLCwScanDefs(defs any, sqs any, ctx any, bks any) any {
	if (defs == nil) {
		return alCons(ctx, bks)
	} else {
		r := xaAirLCwWalkDefSq(alHead(defs), alHead(sqs), ctx)
		nm := nth(0, alHead(defs))
		return xaAirLCwScanDefs(
			alTail(defs),
			alTail(sqs),
			alTail(r),
			func() any {
				if (!stringp(nm)) {
					return bks
				} else if alTruthy(xaSbHasP(nm, bks)) {
					return xaSbPut(nm, alSym("none"), bks)
				} else {
					return xaSbPut(nm, alHead(r), bks)
				}
			}(),
		)
	}
}

// The setq name set (xa-air-l-scan-setq-names) of every definition body, in definition order.
func xaAirLCwSetqSets(defs any, acc any) any {
	if (defs == nil) {
		return reverse(acc)
	} else {
		return xaAirLCwSetqSets(alTail(defs), alCons(xaAirLScanSetqNames(nth(4, alHead(defs))), acc))
	}
}

// Def records with optional field 12 (struct guard info, used only by this analysis) dropped.
func xaAirLCwStripDefs(defs any, acc any) any {
	if (defs == nil) {
		return reverse(acc)
	} else {
		return xaAirLCwStripDefs(
			alTail(defs),
			alCons(xaDwsDefKeep(alHead(defs), xaAirLCwFirstN(alHead(defs), 12, nil)), acc),
		)
	}
}

// Definitions whose call results are inferred from their bodies: neither the entry function nor return-guarded.
// Maps each such name to `(def . setq-set)` (`sqs` lists the setq sets of `defs`).
// Inferred definitions: every unguarded single-value def (plus `"list"`-guarded defs for proper-list refinement).
func xaAirLCwInferDefs(defs any, sqs any, dm any, acc any) any {
	if (defs == nil) {
		return alCons(dm, reverse(acc))
	} else {
		d := alHead(defs)
		rg := nth(7, d)
		listRg := (pairp(rg) && (alTail(rg) == nil) && alEqual(alHead(rg), "list"))
		if ((!(nth(5, d) == nil)) ||
			(pairp(rg) && (!alTruthy(listRg))) ||
			(!(stringp(nth(0, d)))) ||
			alTruthy(xaSbHasP(nth(0, d), dm))) {
			return xaAirLCwInferDefs(alTail(defs), alTail(sqs), dm, acc)
		} else {
			return xaAirLCwInferDefs(
				alTail(defs),
				alTail(sqs),
				xaSbPut(nth(0, d), alCons(d, alHead(sqs)), dm),
				alCons(nth(0, d), acc),
			)
		}
	}
}

// Seed every inferred definition's return kind to `'bot` (least fixpoint start).
func xaAirLCwBotKinds(names any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		return xaAirLCwBotKinds(alTail(names), xaSbPut(alHead(names), alSym("bot"), acc))
	}
}

// Push the forms of a body sequence onto the tail-self worklist as `(form . tail-p)` items: the last proper element
// with flag `tl`, every other element (an improper tail atom included) non-tail.
func xaAirLCwTselfSeq(forms any, tl any, stk any) any {
	if (forms == nil) {
		return stk
	} else if (!pairp(forms)) {
		return alCons(alCons(forms, nil), stk)
	} else if (alTail(forms) == nil) {
		return alCons(alCons(alHead(forms), tl), stk)
	} else {
		return xaAirLCwTselfSeq(alTail(forms), tl, alCons(alCons(alHead(forms), nil), stk))
	}
}

// Push every element of a (possibly improper) list onto the tail-self worklist as non-tail.
func xaAirLCwTselfAll(xs any, stk any) any {
	if (xs == nil) {
		return stk
	} else if (!pairp(xs)) {
		return alCons(alCons(xs, nil), stk)
	} else {
		return xaAirLCwTselfAll(alTail(xs), alCons(alCons(alHead(xs), nil), stk))
	}
}

// Push the clauses of a `cond` (test non-tail, body tail `tl`; a test-only or malformed clause wholly non-tail).
func xaAirLCwTselfCond(cls any, tl any, stk any) any {
	if (!pairp(cls)) {
		return xaAirLCwTselfAll(cls, stk)
	} else {
		cl := alHead(cls)
		return xaAirLCwTselfCond(
			alTail(cls),
			tl,
			func() any { if (pairp(cl) && alTruthy(xaAirProperListP(cl)) && pairp(alTail(cl))) { return alCons(alCons(alHead(cl), nil), xaAirLCwTselfSeq(alTail(cl), tl, stk)) }; return alCons(alCons(cl, nil), stk) }(),
		)
	}
}

// Push the clauses of a `case` (literal keys skipped, body tail `tl`; a malformed clause wholly non-tail).
func xaAirLCwTselfCase(cls any, tl any, stk any) any {
	if (!pairp(cls)) {
		return xaAirLCwTselfAll(cls, stk)
	} else {
		cl := alHead(cls)
		return xaAirLCwTselfCase(
			alTail(cls),
			tl,
			func() any { if (pairp(cl) && alTruthy(xaAirProperListP(cl))) { return xaAirLCwTselfSeq(alTail(cl), tl, stk) }; return alCons(alCons(cl, nil), stk) }(),
		)
	}
}

// Worklist of xa-air-l-cw-tail-self-p over `(form . tail-p)` items; nil at the first use of `self` that is not the head
// of a tail-position call.
func xaAirLCwTselfLoop(stk any, self any) any {
	if (stk == nil) {
		return true
	} else {
		it := alHead(stk)
		e := alHead(it)
		tl := alTail(it)
		rem := alTail(stk)
		if alEq(e, self) {
			return nil
		} else if (!pairp(e)) {
			return xaAirLCwTselfLoop(rem, self)
		} else {
			hd := alHead(e)
			args := alTail(e)
			argc := xaAirLCwPlen(args, 0)
			if (argc < 0) {
				return xaAirLCwTselfLoop(xaAirLCwTselfAll(e, rem), self)
			} else if alEq(hd, self) {
				if alTruthy(tl) {
					return xaAirLCwTselfLoop(xaAirLCwTselfAll(args, rem), self)
				} else {
					return nil
				}
			} else if alEq(hd, alSym("quote")) {
				return xaAirLCwTselfLoop(rem, self)
			} else if (alEq(hd, alSym("if")) && ((argc == 2) || (argc == 3))) {
				return xaAirLCwTselfLoop(
					alCons(alCons(alHead(args), nil), xaAirLCwTselfSeqAll(alTail(args), tl, rem)),
					self,
				)
			} else if alEq(hd, alSym("cond")) {
				return xaAirLCwTselfLoop(xaAirLCwTselfCond(args, tl, rem), self)
			} else if (alEq(hd, alSym("case")) && (argc >= 1)) {
				return xaAirLCwTselfLoop(
					alCons(alCons(alHead(args), nil), xaAirLCwTselfCase(alTail(args), tl, rem)),
					self,
				)
			} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("let*"))) && (argc >= 1)) {
				return xaAirLCwTselfLoop(
					xaAirLCwTselfBinds(alHead(args), xaAirLCwTselfSeq(alTail(args), tl, rem)),
					self,
				)
			} else if ((alEq(hd, alSym("mv-let")) || alEq(hd, alSym("bind"))) && (argc >= 2)) {
				return xaAirLCwTselfLoop(
					xaAirLCwTselfAll(
						alHead(args),
						alCons(alCons(nth(1, args), nil), xaAirLCwTselfSeq(alTail(alTail(args)), tl, rem)),
					),
					self,
				)
			} else if (alEq(hd, alSym("progn")) ||
				alEq(hd, alSym("with-arena")) ||
				alEq(hd, alSym("and")) ||
				alEq(hd, alSym("or"))) {
				return xaAirLCwTselfLoop(xaAirLCwTselfSeq(args, tl, rem), self)
			} else {
				return xaAirLCwTselfLoop(xaAirLCwTselfAll(e, rem), self)
			}
		}
	}
}

// Push every element of each `let` binding (name, type and right-hand side alike) onto the tail-self worklist as
// non-tail, so a binding is never mistaken for a form headed by its name.
func xaAirLCwTselfBinds(bs any, stk any) any {
	if (!pairp(bs)) {
		if (bs == nil) {
			return stk
		} else {
			return alCons(alCons(bs, nil), stk)
		}
	} else if pairp(alHead(bs)) {
		return xaAirLCwTselfBinds(alTail(bs), xaAirLCwTselfAll(alHead(bs), stk))
	} else {
		return xaAirLCwTselfBinds(alTail(bs), alCons(alCons(alHead(bs), nil), stk))
	}
}

// Push every element of a list onto the tail-self worklist with flag `tl` (both `if` branches).
func xaAirLCwTselfSeqAll(xs any, tl any, stk any) any {
	if pairp(xs) {
		return xaAirLCwTselfSeqAll(alTail(xs), tl, alCons(alCons(alHead(xs), tl), stk))
	} else {
		return stk
	}
}

// True when every occurrence of definition `nm`'s name in its body heads a call in tail position. The walk then joins
// the definition's own kind into the body kind and nowhere else (no argument, binding or test sees it), so when the
// new kind `nk` is single-valued (every joined kind then is: an `mv` operand keeps a join `mv` unless `'none` absorbs
// it) the semilattice laws give `F(nk) = F(old) = nk`: a re-walk caused only by that change logs the same body kind
// and events and changes nothing, so xa-air-l-cw-fix skips it.
func xaAirLCwTailSelfP(nm any, body any) any {
	return xaAirLCwTselfLoop(xaAirLCwTselfSeq(body, true, nil), alSym(nm))
}

// Copy of a name list without `nm`.
func xaAirLCwDropName(names any, nm any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else if alEqual(alHead(names), nm) {
		return xaAirLCwDropName(alTail(names), nm, acc)
	} else {
		return xaAirLCwDropName(alTail(names), nm, alCons(alHead(names), acc))
	}
}

// Queue each caller in a caller set that is not already queued; returns `(queue . queued-set)`.
func xaAirLCwEnqueue(names any, q any, qs any) any {
	if (names == nil) {
		return alCons(q, qs)
	} else if alTruthy(xaSbHasP(alHead(names), qs)) {
		return xaAirLCwEnqueue(alTail(names), q, qs)
	} else {
		return xaAirLCwEnqueue(alTail(names), alCons(alHead(names), q), xaSbPut(alHead(names), true, qs))
	}
}

// Worklist least fixpoint of the inferred return kinds: reverses backward-BFS incremental queues (non-empty `logs`) so
// seeded callees converge before their callers, preserving the unique monotone least fixpoint.
func xaAirLCwFix(q any, qs any, dm any, ctx any, fuel any, logs any) any {
	return xaAirLCwFixLoop(
		func() any { if (alLen(logs) > 0) { return reverse(q) }; return q }(),
		qs,
		dm,
		ctx,
		fuel,
		logs,
	)
}

// Replays one walk's escape and call events (xa-air-l-cw-escape / xa-air-l-cw-record, in walk order) into `ctx`.
func xaAirLCwReplay(evs any, ctx any) any {
	if (evs == nil) {
		return ctx
	} else if alEq(alHead(alHead(evs)), alSym("esc")) {
		return xaAirLCwReplay(alTail(evs), xaAirLCwEscape(alTail(alHead(evs)), ctx))
	} else {
		return xaAirLCwReplay(
			alTail(evs),
			xaAirLCwRecord(alHead(alTail(alHead(evs))), alTail(alTail(alHead(evs))), ctx),
		)
	}
}

// xa-air-l-cw-scan-defs reusing the fixpoint: when the worklist drains, the last walk of every inferred definition
// already saw the final return kinds (any later change would have re-queued it), so its body kind and its escape and
// call events equal those of a fresh walk, and replaying the events in definition order reproduces the scan. Other
// definitions (entry, return-guarded, a repeated name) are walked as before.
func xaAirLCwScanLogged(defs any, sqs any, dm any, logs any, ctx any, bks any) any {
	if (defs == nil) {
		return alCons(ctx, bks)
	} else {
		d := alHead(defs)
		nm := nth(0, d)
		lg := func() any { if stringp(nm) { return xaSbGetVal(nm, logs) }; return nil }()
		de := func() any { if (lg == nil) { return nil }; return xaSbGetVal(nm, dm) }()
		r := func() any { if (pairp(de) && alEq(alHead(de), d)) { return alCons(alHead(lg), xaAirLCwReplay(alTail(lg), ctx)) }; return xaAirLCwWalkDefSq(d, alHead(sqs), ctx) }()
		return xaAirLCwScanLogged(
			alTail(defs),
			alTail(sqs),
			dm,
			logs,
			alTail(r),
			func() any {
				if (!stringp(nm)) {
					return bks
				} else if alTruthy(xaSbHasP(nm, bks)) {
					return xaSbPut(nm, alSym("none"), bks)
				} else {
					return xaSbPut(nm, alHead(r), bks)
				}
			}(),
		)
	}
}

// Map every inferred return kind to unknown.
func xaAirLCwNoneKinds(names any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		return xaAirLCwNoneKinds(alTail(names), xaSbPut(alHead(names), alSym("none"), acc))
	}
}

// Names the runtime or toolchain may invoke directly (stdlib hooks, `pvec` helpers, the CLI entry, `__xa_b_` aliases).
func xaAirLCwHookNameP(nm string) bool {
	return (alTruthy(xaBiAliasP(nm)) ||
		((alLen(nm) >= 7) && alEqual(alSub(nm, 0, 7), "xa-std-")) ||
		((alLen(nm) >= 4) && alEqual(alSub(nm, 0, 4), "pvec")) ||
		alEqual(nm, "xa-cli-main"))
}

// A definition's parameter guard kinds: scalar `h.check` kinds, plus struct kinds for parameters whose struct guard
// wraps the body (def field 12, `(body3r use-params ptypes sdescs)`, present only for struct-guarded definitions).
func xaAirLCwGuards(d any) any {
	sg := func() any { if (xaListLen(d) > 12) { return nth(12, d) }; return nil }()
	if (sg == nil) {
		return nth(6, d)
	} else {
		return xaAirLCwGuardsLoop(nth(6, d), nth(3, sg), nil)
	}
}

// Zip scalar parameter guards with struct guard descriptors (a scalar guard wins; there is never both).
func xaAirLCwGuardsLoop(pg any, sd any, acc any) any {
	if ((pg == nil) && (sd == nil)) {
		return reverse(acc)
	} else {
		g := func() any { if pairp(pg) { return alHead(pg) }; return nil }()
		d := func() any { if pairp(sd) { return alHead(sd) }; return nil }()
		k := func() any {
			if (!(g == nil)) {
				return g
			} else if (d == nil) {
				return nil
			} else {
				dk := xaAirLCwDescKind(d)
				if alEq(dk, alSym("none")) {
					return nil
				} else {
					return dk
				}
			}
		}()
		return xaAirLCwGuardsLoop(
			func() any { if pairp(pg) { return alTail(pg) }; return nil }(),
			func() any { if pairp(sd) { return alTail(sd) }; return nil }(),
			alCons(k, acc),
		)
	}
}

// Candidates: non-entry `def-` functions (never hook names, never named by an explicit `(export ...)`, which makes
// them resolvable by `--call`) with at least one scalar or struct parameter guard, mapped to their guard kind lists.
func xaAirLCwCands(defs any, locals any, exports any, tfn any, acc any) any {
	if (defs == nil) {
		return acc
	} else {
		d := alHead(defs)
		nm := nth(0, d)
		localP := alAnd(stringp(nm), func() any { return xaSbGetVal(nm, locals) })
		keep := alAnd(
			localP,
			func() any {
				return ((nth(5, d) == nil) &&
					(!(alEqual(nm, tfn))) &&
					(!alTruthy(xaAirLCwHookNameP(nm))) &&
					(!(alTruthy(xaSbHasP(nm, exports)))) &&
					(!(alTruthy(xaSbHasP(nm, acc)))))
			},
		)
		guards := func() any { if alTruthy(keep) { return xaAirLCwGuards(d) }; return nil }()
		return xaAirLCwCands(
			alTail(defs),
			locals,
			exports,
			tfn,
			func() any { if (alTruthy(keep) && (alTruthy(xaAirLHasNonnilP(guards)) || pairp(nth(7, d)))) { return xaSbPut(nm, guards, acc) }; return acc }(),
		)
	}
}

// Set of the explicitly exported function names (`(export ...)` entries, as strings).
func xaAirLCwExportSet(names any, acc any) any {
	if (!pairp(names)) {
		return acc
	} else if stringp(alHead(names)) {
		return xaAirLCwExportSet(alTail(names), xaSbPut(alHead(names), true, acc))
	} else if (symbolp(alHead(names)) && (!(alHead(names) == nil))) {
		return xaAirLCwExportSet(alTail(names), xaSbPut(alStr(alHead(names)), true, acc))
	} else {
		return xaAirLCwExportSet(alTail(names), acc)
	}
}

// Seed every candidate's guard proofs to all-true (one slot per parameter).
func xaAirLCwInitProofs(names any, cands any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		return xaAirLCwInitProofs(
			alTail(names),
			cands,
			xaSbPut(alHead(names), xaAirLCwTrues(xaSbGetVal(alHead(names), cands), nil), acc),
		)
	}
}

// One `t` per element of `xs`.
func xaAirLCwTrues(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaAirLCwTrues(alTail(xs), alCons(true, acc))
	}
}

// Imported fact for guard kind `g`: `fix`, `(kind K)` for a concrete AIR kind, or nil for the `int`/`list`/`number`
// unions, whose values span several kinds (a fixnum-only `fix` fact on an `int` would let a BigInt be read as one).
func xaAirLCwKindFact(g any) any {
	if alEqual(g, "fix") {
		return "fix"
	} else if alTruthy(xaAirLGkIntP(g)) {
		return nil
	} else if (!(xaAirKindInfo(g) == nil)) {
		return []any{"kind", g}
	} else {
		return nil
	}
}

// Drop each proven guard of the guard kinds `cg` (a nil slot in the scalar guards `pg`; a struct/tuple/opt guard is
// dropped by `xa-air-l-cw-rewrap-body`) and move its AIR kind onto the parameter spec as a fact (none for nullable `O`);
// returns `(params . pguards)`.
func xaAirLCwRewriteParams(ps any, cg any, pg any, proofs any, pacc any, gacc any) any {
	if (ps == nil) {
		return alCons(reverse(pacc), reverse(gacc))
	} else {
		p := alHead(ps)
		g := func() any { if pairp(cg) { return alHead(cg) }; return nil }()
		ok := alAnd(
			(!(g == nil)),
			func() any {
				return alAnd(pairp(proofs), func() any { return alHead(proofs) })
			},
		)
		f := func() any {
			if (!alTruthy(ok)) {
				return nil
			} else if stringp(g) {
				return xaAirLCwKindFact(g)
			} else if alTruthy(xaAirLCwOptP(g)) {
				return nil
			} else {
				return xaAirLCwKindFact(xaAirLCwStBase(g))
			}
		}()
		return xaAirLCwRewriteParams(
			alTail(ps),
			func() any { if pairp(cg) { return alTail(cg) }; return nil }(),
			func() any { if pairp(pg) { return alTail(pg) }; return nil }(),
			func() any { if pairp(proofs) { return alTail(proofs) }; return nil }(),
			alCons(func() any { if (f == nil) { return p }; return []any{nth(0, p), nth(1, p), []any{f}} }(), pacc),
			alCons(func() any { if (alTruthy(ok) || (!pairp(pg))) { return nil }; return alHead(pg) }(), gacc),
		)
	}
}

// Per-parameter flags: a struct/tuple/opt guard kind proven at every call site (its body-wrapping guard is dropped).
func xaAirLCwStDrops(cg any, proofs any, acc any) any {
	if (cg == nil) {
		return reverse(acc)
	} else {
		return xaAirLCwStDrops(
			alTail(cg),
			func() any { if pairp(proofs) { return alTail(proofs) }; return nil }(),
			alCons(alAnd(
				alOr(
					xaAirLCwStP(alHead(cg)),
					func() any {
						return alOr(xaAirLCwOptP(alHead(cg)), func() any { return xaRecCwKP(alHead(cg)) })
					},
				),
				func() any {
					return alAnd(pairp(proofs), func() any { return alAnd(alHead(proofs), func() any { return true }) })
				},
			), acc),
		)
	}
}

// AIR refinement kind string for the inner type of a dropped `(O . inner)` parameter, or nil for unions
// (the `int` union included: no single kind covers both a fixnum and a BigInt).
func xaAirLCwOptRefineKind(inner any) any {
	if alEqual(inner, "fix") {
		return "fix"
	} else if alTruthy(xaAirLGkIntP(inner)) {
		return nil
	} else if stringp(inner) {
		if (!(xaAirKindInfo(inner) == nil)) {
			return inner
		} else {
			return nil
		}
	} else if (alTruthy(xaAirLCwStP(inner)) || alTruthy(xaRecCwKP(inner))) {
		return xaAirLCwStBase(inner)
	} else {
		return nil
	}
}

// Build extra `kst` entries for CW-dropped plain-vec (`(pn 104 len)`, plus `(pn 'st (nf . tag))` for an exact boxed
// struct) and optional (`(pn 'opt kind)`) parameters.
func xaAirLCwDroppedKst(rnames any, cg any, proofs any, acc any) any {
	if ((rnames == nil) || (cg == nil)) {
		return acc
	} else {
		pn := alHead(rnames)
		g := alHead(cg)
		ok := alAnd(
			stringp(pn),
			func() any {
				return alAnd(pairp(proofs), func() any { return alHead(proofs) })
			},
		)
		pl := func() any { if alTruthy(ok) { return xaAirLCwStPlainLen(g) }; return nil }()
		oknd := func() any { if (alTruthy(ok) && alTruthy(xaAirLCwOptP(g))) { return xaAirLCwOptRefineKind(alTail(g)) }; return nil }()
		sacc := func() any { if (numberp(pl) && alEq(alHead(g), alSym("s")) && alEq(nth(1, g), alSym("struct"))) { return []any{[]any{pn, alSym("st"), alCons(nth(2, g), nth(3, g))}} }; return nil }()
		nacc := func() any {
			if numberp(pl) {
				return alCons([]any{pn, alSym("vs"), alCons(104, pl)}, alCons([]any{pn, 104, pl}, xaAppendFast(sacc, acc)))
			} else if (!(oknd == nil)) {
				return alCons([]any{pn, alSym("opt"), oknd}, acc)
			} else {
				return xaVlinSvCwDroppedVs(pn, g, ok, acc)
			}
		}()
		return xaAirLCwDroppedKst(
			alTail(rnames),
			alTail(cg),
			func() any { if pairp(proofs) { return alTail(proofs) }; return nil }(),
			nacc,
		)
	}
}

// Rebuild a body from struct guard info `(body3r use-params ptypes sdescs)` exactly as `xa-air-l-cmod-build-def` does,
// leaving out the struct guards of the dropped parameters.
func xaAirLCwRewrapBody(sgi any, drops any, cmod any) any {
	rp := xaAirLCmodRevParamTypes(nth(1, sgi), xaVecnCwDropTypes(nth(2, sgi), drops, nil), nil, nil)
	return xaAirLStripContracts(xaVlinWrapParamGuards(alHead(rp), alTail(rp), nth(0, sgi), cmod, nth(4, sgi)))
}

// True when single return guard list `rg` of a one-value definition is satisfied by its body kind `bk`.
func xaAirLCwRetProvenP(rg any, rc any, bk any) any {
	return alAnd(
		pairp(rg),
		func() any {
			return alAnd(
				(alTail(rg) == nil),
				func() any {
					return alAnd(
						alEqual(rc, 1),
						func() any {
							return alAnd(
								(!(bk == nil)),
								func() any {
									return xaAirLCwSatP(
										bk,
										func() any { if stringp(alHead(rg)) { return alHead(rg) }; return xaAirLCwDescKind(alHead(rg)) }(),
									)
								},
							)
						},
					)
				},
			)
		},
	)
}

// First `n` elements of a list.
func xaAirLCwFirstN(xs any, n any, acc any) any {
	if ((xs == nil) || (n <= 0)) {
		return reverse(acc)
	} else {
		return xaAirLCwFirstN(alTail(xs), alWrap((n - 1)), alCons(alHead(xs), acc))
	}
}

// Append extra `kst` entries onto a 10..12-element def tail `(fbip-pn [kst])`.
func xaAirLCwAppendKst(tail any, extra any) any {
	if (extra == nil) {
		return tail
	} else if (tail == nil) {
		return []any{nil, extra}
	} else if (alTail(tail) == nil) {
		return []any{alHead(tail), extra}
	} else {
		return []any{alHead(tail), xaAppendFast(nth(1, tail), extra)}
	}
}

// Rewrite non-escaped `def-` candidates (eliding proven scalar/struct/tuple/opt parameter guards and adding dropped
// plain-vec/opt `kst` hints) and elide proven single return guards on all non-entry definitions; drops field 12.
func xaAirLCwRewriteDefs(defs any, ctx any, bks any, cmod any, tfn any, acc any) any {
	if (defs == nil) {
		return reverse(acc)
	} else {
		d := alHead(defs)
		nm := nth(0, d)
		live := alAnd(
			xaSbHasP(nm, alVecRef(ctx, 0)),
			func() any {
				return (!(alTruthy(xaSbHasP(nm, alVecRef(ctx, 3)))))
			},
		)
		pf := func() any { if alTruthy(live) { return xaSbGetVal(nm, alVecRef(ctx, 2)) }; return nil }()
		d12 := xaAirLCwFirstN(d, 12, nil)
		rgElide := alAnd(
			(nth(5, d) == nil),
			func() any {
				return alAnd(
					(!(alEqual(nm, tfn))),
					func() any {
						return xaAirLCwRetProvenP(nth(7, d), nth(2, d), xaSbGetVal(nm, bks))
					},
				)
			},
		)
		rg := func() any { if alTruthy(rgElide) { return nil }; return nth(7, d) }()
		nd := func() any {
			if alTruthy(live) {
				cg := xaAirLCwGuards(d)
				pr := xaAirLCwRewriteParams(nth(1, d), cg, nth(6, d), pf, nil, nil)
				sgi := func() any { if (xaListLen(d) > 12) { return nth(12, d) }; return nil }()
				drops := xaAirLCwStDrops(cg, pf, nil)
				body := func() any { if ((!(sgi == nil)) && alTruthy(xaAirLHasNonnilP(drops))) { return xaAirLCwRewrapBody(sgi, drops, cmod) }; return nth(4, d) }()
				ekst := xaAirLCwDroppedKst(nth(9, d), cg, pf, nil)
				return xaAppendFast(
					[]any{
						nth(0, d),
						alHead(pr),
						nth(2, d),
						nth(3, d),
						body,
						nth(5, d),
						alTail(pr),
						rg,
						nth(8, d),
						nth(9, d),
					},
					xaAirLCwAppendKst(xaAirLDefTail(d12, 10), ekst),
				)
			} else if alTruthy(rgElide) {
				return xaAppendFast(
					[]any{
						nth(0, d),
						nth(1, d),
						nth(2, d),
						nth(3, d),
						nth(4, d),
						nth(5, d),
						nth(6, d),
						nil,
						nth(8, d),
						nth(9, d),
					},
					xaAirLDefTail(d12, 10),
				)
			} else {
				return d12
			}
		}()
		return xaAirLCwRewriteDefs(alTail(defs), ctx, bks, cmod, tfn, alCons(xaDwsDefKeep(d, nd), acc))
	}
}

// True when an AST body contains a form the raw-return lowering does not handle (`catch-return`, `return-val`,
// `with-arena`, `__xa_setq`, `__xa_while`) anywhere (worklist walk).
func xaAirLRccBodyBadP(stk any) any {
	if (stk == nil) {
		return nil
	} else if (!pairp(alHead(stk))) {
		return xaAirLRccBodyBadP(alTail(stk))
	} else {
		e := alHead(stk)
		hd := alHead(e)
		if (symbolp(hd) &&
			alTruthy(func() any {
				hn := alStr(hd)
				return (alEqual(hn, "catch-return") ||
					alEqual(hn, "return-val") ||
					alEqual(hn, "with-arena") ||
					alEqual(hn, "__xa_setq") ||
					alEqual(hn, "__xa_while"))
			}())) {
			return true
		} else {
			return xaAirLRccBodyBadP(xaAirLRccPushItems(e, alTail(stk)))
		}
	}
}

// Push the last body form of each `cond`/`case` clause (clauses with a body only).
func xaAirLRccPushClauses(cls any, stk any) any {
	if (!pairp(cls)) {
		return stk
	} else if (pairp(alHead(cls)) && pairp(alTail(alHead(cls)))) {
		return xaAirLRccPushClauses(alTail(cls), xaAirLRccPushLast(alTail(alHead(cls)), stk))
	} else {
		return xaAirLRccPushClauses(alTail(cls), stk)
	}
}

// Over-approximate the user functions an expression calls in tail position (`fn-sigs` names, shadowing ignored):
// walks `if` branches, `cond`/`case` clause bodies, the last form of `let`/`let*`/`progn`/`bind`/`mv-let`/`and`/`or`/
// `__xa_uniq`/`with-arena`/`catch-return` and the last `->>` step. Returns the name set.
func xaAirLRccTails(stk any, fnSigs any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (!pairp(e)) {
			return xaAirLRccTails(rem, fnSigs, acc)
		} else if (!symbolp(alHead(e))) {
			return xaAirLRccTails(rem, fnSigs, acc)
		} else {
			hd := alHead(e)
			args := alTail(e)
			if alEq(hd, alSym("if")) {
				return xaAirLRccTails(
					func() any { if pairp(args) { return xaAirLRccPushItems(alTail(args), rem) }; return rem }(),
					fnSigs,
					acc,
				)
			} else if (alEq(hd, alSym("cond")) || alEq(hd, alSym("case"))) {
				return xaAirLRccTails(
					xaAirLRccPushClauses(
						func() any { if alEq(hd, alSym("case")) { return func() any { if pairp(args) { return alTail(args) }; return nil }() }; return args }(),
						rem,
					),
					fnSigs,
					acc,
				)
			} else if (alEq(hd, alSym("let")) ||
				alEq(hd, alSym("let*")) ||
				alEq(hd, alSym("bind")) ||
				alEq(hd, alSym("mv-let"))) {
				return xaAirLRccTails(
					func() any { if pairp(args) { return xaAirLRccPushLast(alTail(args), rem) }; return rem }(),
					fnSigs,
					acc,
				)
			} else if (alEq(hd, alSym("progn")) ||
				alEq(hd, alSym("and")) ||
				alEq(hd, alSym("or")) ||
				alEq(hd, alSym("with-arena")) ||
				alEq(hd, alSym("catch-return")) ||
				alEq(hd, alSym("__xa_uniq"))) {
				return xaAirLRccTails(xaAirLRccPushLast(args, rem), fnSigs, acc)
			} else if alEq(hd, alSym("->>")) {
				ls := func() any { if (pairp(args) && pairp(alTail(args))) { return alHead(reverse(args)) }; return nil }()
				lh := func() any {
					if symbolp(ls) {
						return ls
					} else if (pairp(ls) && symbolp(alHead(ls))) {
						return alHead(ls)
					} else {
						return nil
					}
				}()
				return xaAirLRccTails(
					rem,
					fnSigs,
					func() any { if ((!(lh == nil)) && alTruthy(xaSbHasP(alStr(lh), fnSigs))) { return xaSbPut(alStr(lh), true, acc) }; return acc }(),
				)
			} else {
				hn := alStr(hd)
				return xaAirLRccTails(
					rem,
					fnSigs,
					func() any { if alTruthy(xaSbHasP(hn, fnSigs)) { return xaSbPut(hn, true, acc) }; return acc }(),
				)
			}
		}
	}
}

// Every `lambda` form inside an AST (worklist walk), as a list.
func xaAirLRccLambdas(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else if (!pairp(alHead(stk))) {
		return xaAirLRccLambdas(alTail(stk), acc)
	} else {
		e := alHead(stk)
		return xaAirLRccLambdas(
			xaAirLRccPushItems(e, alTail(stk)),
			func() any { if alEq(alHead(e), alSym("lambda")) { return alCons(e, acc) }; return acc }(),
		)
	}
}

// Tail-call map `callee -> (caller-set)` over all definitions; lambda bodies count as the caller "" (never raw).
// A definition in set `skip` is only entered from outside (no tail-call cycle), so its own tail calls are left out.
func xaAirLRccTailMap(defs any, fnSigs any, skip any, acc any) any {
	if (defs == nil) {
		return acc
	} else {
		d := alHead(defs)
		nm := nth(0, d)
		body := nth(4, d)
		t1 := func() any { if alTruthy(xaSbHasP(nm, skip)) { return nil }; return xaAirLRccTails(xaAirLRccPushLast(body, nil), fnSigs, map[any]any{}) }()
		acc1 := xaAirLRccAddCallers(
			func() any { if (t1 == nil) { return nil }; return mapKeys(t1) }(),
			func() any { if stringp(nm) { return nm }; return "" }(),
			acc,
		)
		lams := xaAirLRccLambdas([]any{body}, nil)
		return xaAirLRccTailMap(alTail(defs), fnSigs, skip, xaAirLRccLamTails(lams, fnSigs, acc1))
	}
}

// Record each lambda body's tail callees with caller "".
func xaAirLRccLamTails(lams any, fnSigs any, acc any) any {
	if (lams == nil) {
		return acc
	} else {
		lm := alHead(lams)
		body := func() any { if (pairp(alTail(lm)) && pairp(alTail(alTail(lm)))) { return alTail(alTail(lm)) }; return nil }()
		t1 := xaAirLRccTails(xaAirLRccPushLast(body, nil), fnSigs, map[any]any{})
		return xaAirLRccLamTails(
			alTail(lams),
			fnSigs,
			xaAirLRccAddCallers(func() any { if (t1 == nil) { return nil }; return mapKeys(t1) }(), "", acc),
		)
	}
}

// Add `caller` to the caller set of every callee in `callees`.
func xaAirLRccAddCallers(callees any, caller any, acc any) any {
	if (callees == nil) {
		return acc
	} else {
		cs := xaSbGetVal(alHead(callees), acc)
		return xaAirLRccAddCallers(
			alTail(callees),
			caller,
			xaSbPut(
				alHead(callees),
				xaSbPut(caller, true, func() any { if (cs == nil) { return map[any]any{} }; return cs }()),
				acc,
			),
		)
	}
}

// True when some caller in `callers` other than `self` is outside the raw-return set `rset`.
func xaAirLRccBadCallerP(callers any, self any, rset any) any {
	if (callers == nil) {
		return nil
	} else if ((!(alEqual(alHead(callers), self))) && (!(alTruthy(xaSbHasP(alHead(callers), rset))))) {
		return true
	} else {
		return xaAirLRccBadCallerP(alTail(callers), self, rset)
	}
}

// One pass removing raw-return functions tail-called from outside the set; returns `(rset . changed)`.
func xaAirLRccRetPass(names any, tmap any, rset any, changed any) any {
	if (names == nil) {
		return alCons(rset, changed)
	} else {
		nm := alHead(names)
		cs := xaSbGetVal(nm, tmap)
		if ((!(cs == nil)) && alTruthy(xaAirLRccBadCallerP(mapKeys(cs), nm, rset))) {
			return xaAirLRccRetPass(alTail(names), tmap, alDel(rset, nm), true)
		} else {
			return xaAirLRccRetPass(alTail(names), tmap, rset, changed)
		}
	}
}

// Greatest fixpoint of the raw-return set (bounded; on exhaustion no function returns raw).
func xaAirLRccRetFix(tmap any, rset any, iters any) any {
	if (alLen(rset) == 0) {
		return rset
	} else if (iters <= 0) {
		return map[any]any{}
	} else {
		r := xaAirLRccRetPass(mapKeys(rset), tmap, rset, nil)
		if alTruthy(alTail(r)) {
			return xaAirLRccRetFix(tmap, alHead(r), alWrap((iters - 1)))
		} else {
			return alHead(r)
		}
	}
}

// Parameter representation list of a live candidate: "f64" where its `f64` guard is proven at every call site and
// the body never reassigns the parameter, else "val".
func xaAirLRccPtys(cg any, proofs any, rnames any, sq any, acc any) any {
	if (cg == nil) {
		return reverse(acc)
	} else {
		ok := alAnd(
			alEqual(alHead(cg), "f64"),
			func() any {
				return alAnd(
					pairp(proofs),
					func() any {
						return alAnd(
							alHead(proofs),
							func() any {
								return (pairp(rnames) &&
									stringp(alHead(rnames)) &&
									(!((!(sq == nil)) && alTruthy(xaSbHasP(alHead(rnames), sq)))))
							},
						)
					},
				)
			},
		)
		return xaAirLRccPtys(
			alTail(cg),
			func() any { if pairp(proofs) { return alTail(proofs) }; return nil }(),
			func() any { if pairp(rnames) { return alTail(rnames) }; return nil }(),
			sq,
			alCons(func() any { if alTruthy(ok) { return "f64" }; return "val" }(), acc),
		)
	}
}

// True when a representation list holds an "f64".
func xaAirLRccAnyF64P(ptys any) any {
	if (ptys == nil) {
		return nil
	} else if alEqual(alHead(ptys), "f64") {
		return true
	} else {
		return xaAirLRccAnyF64P(alTail(ptys))
	}
}

// Raw `f64` parameter budget of the target: the FP argument registers every raw position must fit in, since raw
// values never travel in the GC-scanned TC extra-argument area (xmm0..xmm5 on Windows x64, xmm0..xmm7 on x86-64
// SysV, d0..d7 on AArch64; wasm32 passes every parameter natively). GPR (`val`) positions past the register limit
// still use that area, so the total parameter count is not limited.
func xaAirLRccFpCap(cmod any) any {
	if alTruthy(xaTgtWin64AbiP(xaCmodTargetDesc(cmod))) {
		return 6
	} else {
		return 8
	}
}

// Keeps the first `k` raw "f64" positions of a representation list and demotes the later ones to "val".
func xaAirLRccCapPtys(ptys any, k any, acc any) any {
	if (ptys == nil) {
		return reverse(acc)
	} else if alEqual(alHead(ptys), "f64") {
		return xaAirLRccCapPtys(
			alTail(ptys),
			alWrap((k - 1)),
			alCons(func() any { if (k > 0) { return "f64" }; return "val" }(), acc),
		)
	} else {
		return xaAirLRccCapPtys(alTail(ptys), k, alCons(alHead(ptys), acc))
	}
}

// Applies xa-air-l-rcc-cap-ptys to every entry of a ptys map, dropping entries left with no raw position.
func xaAirLRccCapMap(ks any, pm any, k any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		np := xaAirLRccCapPtys(xaSbGetVal(alHead(ks), pm), k, nil)
		return xaAirLRccCapMap(
			alTail(ks),
			pm,
			k,
			func() any { if alTruthy(xaAirLRccAnyF64P(np)) { return xaSbPut(alHead(ks), np, acc) }; return acc }(),
		)
	}
}

// First pass over the original definitions: parameter representations of live candidates (any parameter count; the
// FP register budget is applied afterwards by xa-air-l-rcc-cap-map), and the raw-return seed set (single `f64`
// return guard, one result, a body the lowering supports). Returns `(ptys-map . rset)`.
func xaAirLRccSeed(defs any, ctx any, pm any, rset any) any {
	if (defs == nil) {
		return alCons(pm, rset)
	} else {
		d := alHead(defs)
		nm := nth(0, d)
		live := alAnd(
			stringp(nm),
			func() any {
				return alAnd(
					xaSbHasP(nm, alVecRef(ctx, 0)),
					func() any {
						return (!(alTruthy(xaSbHasP(nm, alVecRef(ctx, 3)))))
					},
				)
			},
		)
		gs := func() any { if alTruthy(live) { return xaAirLCwGuards(d) }; return nil }()
		ptys := func() any {
			if (alTruthy(live) && alTruthy(xaAirLRccAnyF64P(gs))) {
				return xaAirLRccPtys(
					gs,
					xaSbGetVal(nm, alVecRef(ctx, 2)),
					nth(9, d),
					xaAirLScanSetqNames(nth(4, d)),
					nil,
				)
			} else {
				return nil
			}
		}()
		rg := nth(7, d)
		rraw := alAnd(
			live,
			func() any {
				return (alEqual(nth(2, d), 1) &&
					pairp(rg) &&
					(alTail(rg) == nil) &&
					alEqual(alHead(rg), "f64") &&
					(!(alTruthy(xaAirLDualNorawP(nm, ctx)))) &&
					(!(alTruthy(xaAirLRccBodyBadP(nth(4, d))))))
			},
		)
		return xaAirLRccSeed(
			alTail(defs),
			ctx,
			func() any { if ((!(ptys == nil)) && alTruthy(xaAirLRccAnyF64P(ptys))) { return xaSbPut(nm, ptys, pm) }; return pm }(),
			func() any { if alTruthy(rraw) { return xaSbPut(nm, true, rset) }; return rset }(),
		)
	}
}

// Canonical builtin name of a call head (`__xa_b_` alias prefix stripped), or nil when the head is not a symbol.
func xaAirLRccHead(e any) any {
	if (pairp(e) && symbolp(alHead(e))) {
		return xaBiName(alStr(alHead(e)))
	} else {
		return nil
	}
}

// Arity of an f64 builtin H->L lowering consumes unboxed: ternary fused ops, binary arithmetic/comparison, or unary
// (`f64sqrt`, `f64->str`, and the conversions `f64->int`, `int` and `f64->bits`), else 0 (user functions shadow
// builtins).
func xaAirLRccF64OpClass(hn any, fnSigs any) any {
	if alTruthy(xaSbHasP(hn, fnSigs)) {
		return 0
	} else if (alEqual(hn, "f64-fma") || alEqual(hn, "f32-fma")) {
		return 3
	} else if (alEqual(hn, "f64+") ||
		alEqual(hn, "f64-") ||
		alEqual(hn, "f64*") ||
		alEqual(hn, "f64/") ||
		alEqual(hn, "f64<") ||
		alEqual(hn, "f64>") ||
		alEqual(hn, "f64=")) {
		return 2
	} else if (alEqual(hn, "f64sqrt") ||
		alEqual(hn, "f64-floor") ||
		alEqual(hn, "f64-ceil") ||
		alEqual(hn, "f64-trunc") ||
		alEqual(hn, "f64->str") ||
		alEqual(hn, "f64->int") ||
		alEqual(hn, "int") ||
		alEqual(hn, "f64->bits")) {
		return 1
	} else {
		return 0
	}
}

// True when an expression is statically an f64: a literal, a proven-f64 parameter (`fpar`), an f64 builtin result, or
// a call to a function with a single `f64` return guard.
func xaAirLRccKnownF64P(e any, fpar any, fnSigs any) any {
	if f64p(e) {
		return true
	} else if symbolp(e) {
		return xaSbHasP(alStr(e), fpar)
	} else {
		hn := xaAirLRccHead(e)
		if (hn == nil) {
			return nil
		} else if alEqual(hn, "quote") {
			return (pairp(alTail(e)) && f64p(alHead(alTail(e))))
		} else if alTruthy(xaSbHasP(hn, fnSigs)) {
			rg := nth(3, xaSbGetVal(hn, fnSigs))
			return (pairp(rg) && (alTail(rg) == nil) && alEqual(alHead(rg), "f64"))
		} else {
			return (alEqual(hn, "f64-fma") ||
				alEqual(hn, "f32-fma") ||
				alEqual(hn, "f64+") ||
				alEqual(hn, "f64-") ||
				alEqual(hn, "f64*") ||
				alEqual(hn, "f64/") ||
				alEqual(hn, "f64sqrt") ||
				alEqual(hn, "f64-floor") ||
				alEqual(hn, "f64-ceil") ||
				alEqual(hn, "f64-trunc") ||
				alEqual(hn, "f64") ||
				alEqual(hn, "f64-vec-ref") ||
				alEqual(hn, "f32-vec-ref") ||
				alEqual(hn, "f64-vec-dot") ||
				alEqual(hn, "ffi-read-f64") ||
				alEqual(hn, "ffi-read-f32") ||
				alEqual(hn, "ffi-f64-dot-ptr") ||
				alEqual(hn, "f32-vec-dot") ||
				alEqual(hn, "f32-vec-dot-at") ||
				alEqual(hn, "ext-bytes-f32-dot-at") ||
				alEqual(hn, "ext-bytes-f32-l2-at"))
		}
	}
}

// Push each form of a body: the last with context `ctx`, the others with 'none.
func xaAirLRccPushBody(forms any, ctx any, stk any) any {
	if (!pairp(forms)) {
		return stk
	} else if (!pairp(alTail(forms))) {
		return alCons(alCons(alHead(forms), ctx), stk)
	} else {
		return xaAirLRccPushBody(alTail(forms), ctx, alCons(alCons(alHead(forms), alSym("none")), stk))
	}
}

// Push every element of a (possibly improper) list with context 'none.
func xaAirLRccPushNone(xs any, stk any) any {
	if pairp(xs) {
		return xaAirLRccPushNone(alTail(xs), alCons(alCons(alHead(xs), alSym("none")), stk))
	} else {
		return stk
	}
}

// Push the bodies of `cond` clauses (tests 'none, bodies per `xa-air-l-rcc-push-body`), or of `case` clauses when
// `case-p` (keys are data).
func xaAirLRccPushClausesCtx(cls any, ctx any, caseP any, stk any) any {
	if (!pairp(cls)) {
		return stk
	} else if (!pairp(alHead(cls))) {
		return xaAirLRccPushClausesCtx(alTail(cls), ctx, caseP, stk)
	} else {
		c := alHead(cls)
		s1 := func() any { if alTruthy(caseP) { return stk }; return alCons(alCons(alHead(c), alSym("none")), stk) }()
		return xaAirLRccPushClausesCtx(alTail(cls), ctx, caseP, xaAirLRccPushBody(alTail(c), ctx, s1))
	}
}

// True when every value `stk` can produce is statically an f64: the arms of `if`/`cond` and the last form of a
// `let`/`let*`/`progn` are followed (worklist walk), each leaf passing `xa-air-l-rcc-known-f64-p`.
func xaAirLRccKnownF64TailsP(stk any, fpar any, fnSigs any) any {
	if (stk == nil) {
		return true
	} else {
		e := alHead(stk)
		hn0 := func() any { if (pairp(e) && symbolp(alHead(e))) { return alStr(alHead(e)) }; return "" }()
		if (alEqual(hn0, "if") &&
			pairp(alTail(e)) &&
			pairp(alTail(alTail(e))) &&
			pairp(alTail(alTail(alTail(e))))) {
			return xaAirLRccKnownF64TailsP(alCons(nth(2, e), alCons(nth(3, e), alTail(stk))), fpar, fnSigs)
		} else if alEqual(hn0, "cond") {
			return xaAirLRccKnownF64TailsP(xaAirLRccCondTails(alTail(e), alTail(stk)), fpar, fnSigs)
		} else if ((alEqual(hn0, "let") || alEqual(hn0, "let*")) && pairp(alTail(e)) && pairp(alTail(alTail(e)))) {
			return xaAirLRccKnownF64TailsP(xaAirLRccPushLast(alTail(alTail(e)), alTail(stk)), fpar, fnSigs)
		} else if alTruthy(xaAirLRccKnownF64P(e, fpar, fnSigs)) {
			return xaAirLRccKnownF64TailsP(alTail(stk), fpar, fnSigs)
		} else {
			return nil
		}
	}
}

// The last body form of every `cond` clause pushed onto `stk`; a clause without a body or a final clause other than
// `t`/`else` makes the `cond` able to yield nil, so it pushes nil (never an f64).
func xaAirLRccCondTails(cls any, stk any) any {
	if (!pairp(cls)) {
		return alCons(nil, stk)
	} else if (!(pairp(alHead(cls)) && pairp(alTail(alHead(cls))))) {
		return alCons(nil, stk)
	} else if ((alTail(cls) == nil) &&
		symbolp(alHead(alHead(cls))) &&
		(alEqual(alStr(alHead(alHead(cls))), "t") || alEqual(alStr(alHead(alHead(cls))), "else"))) {
		return xaAirLRccPushLast(alTail(alHead(cls)), stk)
	} else {
		return xaAirLRccCondTails(alTail(cls), xaAirLRccPushLast(alTail(alHead(cls)), stk))
	}
}

// Push the operands of a binary/unary f64 builtin: an operand H->L lowering consumes unboxed gets context 'f64 (a
// binary operand needs every value of the other operand statically f64, else the cold runtime fallback reads the box),
// the others 'none.
func xaAirLRccPushF64Args(args any, cls any, fpar any, fnSigs any, stk any) any {
	if ((cls == 2) && pairp(args) && pairp(alTail(args)) && (alTail(alTail(args)) == nil)) {
		a := alHead(args)
		b := alHead(alTail(args))
		return alCons(alCons(b, func() any { if alTruthy(xaAirLRccKnownF64TailsP([]any{a}, fpar, fnSigs)) { return alSym("f64") }; return alSym("none") }()), alCons(alCons(a, func() any { if alTruthy(xaAirLRccKnownF64TailsP([]any{b}, fpar, fnSigs)) { return alSym("f64") }; return alSym("none") }()), stk))
	} else if ((cls == 3) && (xaListLen(args) == 3)) {
		return xaAirLRccPushNoneCtx(args, alSym("f64"), stk)
	} else if ((cls == 1) && pairp(args) && (alTail(args) == nil)) {
		return alCons(alCons(alHead(args), alSym("f64")), stk)
	} else {
		return xaAirLRccPushNone(args, stk)
	}
}

// Push the arguments of a raw-convention call: one at a raw-`f64` position gets context 'f64 (the caller unboxes it),
// the others 'none.
func xaAirLRccPushCallArgs(args any, ptys any, stk any) any {
	if (!pairp(args)) {
		return stk
	} else {
		return xaAirLRccPushCallArgs(
			alTail(args),
			func() any { if pairp(ptys) { return alTail(ptys) }; return nil }(),
			alCons(alCons(alHead(args), func() any { if (pairp(ptys) && alEqual(alHead(ptys), "f64")) { return alSym("f64") }; return alSym("none") }()), stk),
		)
	}
}

// Profitability check for a raw `f64` parameter `p`: true when every occurrence in the body is consumed unboxed (an f64
// builtin operand, a raw-position argument of a raw-convention call in `pm`, a packed setter lane, or a tail result of
// a raw-return function when `rraw`, also through the arms of an `if`/`cond` and the tail of a `let` in such a
// position: H->L lowering keeps that join unboxed), so the callee never needs to box it. Worklist items are
// `(expr . ctx)`, ctx 'tail, 'f64 (consumed unboxed) or 'none. Correctness does not depend on this (H->L lowering
// boxes whenever a use needs the box).
func xaAirLRccUsesOkP(stk any, p any, rraw any, fpar any, pm any, fnSigs any) any {
	if (stk == nil) {
		return true
	} else {
		it := alHead(stk)
		e := alHead(it)
		tl := alTail(it)
		rem := alTail(stk)
		if symbolp(e) {
			if (alEqual(alStr(e), p) &&
				(!(alEq(tl, alSym("f64")))) &&
				(!(alTruthy(rraw) && alEq(tl, alSym("tail"))))) {
				return nil
			} else {
				return xaAirLRccUsesOkP(rem, p, rraw, fpar, pm, fnSigs)
			}
		} else if (!pairp(e)) {
			return xaAirLRccUsesOkP(rem, p, rraw, fpar, pm, fnSigs)
		} else if (!symbolp(alHead(e))) {
			return xaAirLRccUsesOkP(xaAirLRccPushNone(e, rem), p, rraw, fpar, pm, fnSigs)
		} else {
			hn0 := alStr(alHead(e))
			hn := xaBiName(hn0)
			args := alTail(e)
			cls := xaAirLRccF64OpClass(hn, fnSigs)
			return xaAirLRccUsesOkP(
				func() any {
					if (alEqual(hn0, "quote") || alEqual(hn0, "__xa_vec_lit")) {
						return rem
					} else if alEqual(hn0, "if") {
						if pairp(args) {
							return alCons(alCons(alHead(args), alSym("none")), xaAirLRccPushNoneCtx(alTail(args), tl, rem))
						} else {
							return rem
						}
					} else if alEqual(hn0, "cond") {
						return xaAirLRccPushClausesCtx(args, tl, nil, rem)
					} else if alEqual(hn0, "case") {
						if pairp(args) {
							return alCons(alCons(alHead(args), alSym("none")), xaAirLRccPushClausesCtx(alTail(args), tl, true, rem))
						} else {
							return rem
						}
					} else if (alEqual(hn0, "let") || alEqual(hn0, "let*") || alEqual(hn0, "bind") || alEqual(hn0, "mv-let")) {
						if pairp(args) {
							return alCons(alCons(alHead(args), alSym("none")), xaAirLRccPushBody(alTail(args), tl, rem))
						} else {
							return rem
						}
					} else if alEqual(hn0, "progn") {
						return xaAirLRccPushBody(args, tl, rem)
					} else if (alEqual(hn0, "and") || alEqual(hn0, "or")) {
						return xaAirLRccPushBody(
							args,
							func() any { if alEq(tl, alSym("f64")) { return alSym("none") }; return tl }(),
							rem,
						)
					} else if alEqual(hn0, "lambda") {
						return xaAirLRccPushNone(args, rem)
					} else if (cls > 0) {
						return xaAirLRccPushF64Args(args, cls, fpar, fnSigs, rem)
					} else if alTruthy(xaAirLRccFsetP(hn, args, fnSigs)) {
						return xaAirLRccPushSetArgs(args, rem)
					} else if alTruthy(xaSbHasP(hn0, pm)) {
						return xaAirLRccPushCallArgs(args, xaSbGetVal(hn0, pm), rem)
					} else {
						return xaAirLRccPushNone(args, rem)
					}
				}(),
				p,
				rraw,
				fpar,
				pm,
				fnSigs,
			)
		}
	}
}

// True for a 3-argument `f64-vec-set` / `f32-vec-set` builtin call, whose lane value H->L lowering stores unboxed
// (the packed setter's cold path re-boxes it), so a raw `f64` parameter in that position needs no box.
func xaAirLRccFsetP(hn any, args any, fnSigs any) any {
	return ((alEqual(hn, "f64-vec-set") ||
			alEqual(hn, "f32-vec-set") ||
			alEqual(hn, "ffi-write-f64") ||
			alEqual(hn, "ffi-write-f32")) &&
		(!(alTruthy(xaSbHasP(hn, fnSigs)))) &&
		pairp(args) &&
		pairp(alTail(args)) &&
		pairp(alTail(alTail(args))) &&
		(alTail(alTail(alTail(args))) == nil))
}

// Push the operands of a packed f64/f32 setter: the vector and index with context 'none, the lane value 'f64.
func xaAirLRccPushSetArgs(args any, stk any) any {
	return alCons(alCons(nth(2, args), alSym("f64")), alCons(alCons(alHead(args), alSym("none")), alCons(alCons(nth(1, args), alSym("none")), stk)))
}

// Push every element of a list with context `ctx` (the branches of an `if`).
func xaAirLRccPushNoneCtx(xs any, ctx any, stk any) any {
	if pairp(xs) {
		return xaAirLRccPushNoneCtx(alTail(xs), ctx, alCons(alCons(alHead(xs), ctx), stk))
	} else {
		return stk
	}
}

// Proven-f64 parameter names of a function: the source names at the `f64` positions of `ptys`.
func xaAirLRccFpar(names any, ptys any, acc any) any {
	if ((names == nil) || (ptys == nil)) {
		return acc
	} else {
		return xaAirLRccFpar(
			alTail(names),
			alTail(ptys),
			func() any { if (alEqual(alHead(ptys), "f64") && stringp(alHead(names))) { return xaSbPut(alHead(names), true, acc) }; return acc }(),
		)
	}
}

// Re-check each raw position of one function's representation list; returns the new list.
func xaAirLRccRecheck(names any, ptys any, body any, rraw any, fpar any, pm any, fnSigs any, acc any) any {
	if (ptys == nil) {
		return reverse(acc)
	} else {
		ok := alOr(
			(!(alEqual(alHead(ptys), "f64"))),
			func() any {
				return xaAirLRccUsesOkP(
					xaAirLRccPushBody(body, alSym("tail"), nil),
					alHead(names),
					rraw,
					fpar,
					pm,
					fnSigs,
				)
			},
		)
		return xaAirLRccRecheck(
			alTail(names),
			alTail(ptys),
			body,
			rraw,
			fpar,
			pm,
			fnSigs,
			alCons(func() any { if alTruthy(ok) { return alHead(ptys) }; return "val" }(), acc),
		)
	}
}

// One pass of the raw-parameter profitability fixpoint over `defs`; returns `(pm . changed)`.
func xaAirLRccParamPass(defs any, pm0 any, pm any, rset any, fpars any, fnSigs any, changed any) any {
	if (defs == nil) {
		return alCons(pm, changed)
	} else {
		d := alHead(defs)
		nm := nth(0, d)
		ptys := func() any { if stringp(nm) { return xaSbGetVal(nm, pm) }; return nil }()
		if (ptys == nil) {
			return xaAirLRccParamPass(alTail(defs), pm0, pm, rset, fpars, fnSigs, changed)
		} else {
			np := xaAirLRccRecheck(
				nth(9, d),
				ptys,
				nth(4, d),
				xaSbHasP(nm, rset),
				xaSbGetVal(nm, fpars),
				pm,
				fnSigs,
				nil,
			)
			same := alEqual(np, ptys)
			return xaAirLRccParamPass(
				alTail(defs),
				pm0,
				func() any {
					if alTruthy(same) {
						return pm
					} else if alTruthy(xaAirLRccAnyF64P(np)) {
						return xaSbPut(nm, np, pm)
					} else {
						return alDel(pm, nm)
					}
				}(),
				rset,
				fpars,
				fnSigs,
				alOr(changed, func() any { return (!alTruthy(same)) }),
			)
		}
	}
}

// Greatest fixpoint of raw parameter positions (bounded; on exhaustion no parameter is raw).
func xaAirLRccParamFix(defs any, pm any, rset any, fpars any, fnSigs any, iters any) any {
	if (alLen(pm) == 0) {
		return pm
	} else if (iters <= 0) {
		return map[any]any{}
	} else {
		r := xaAirLRccParamPass(defs, pm, pm, rset, fpars, fnSigs, nil)
		if alTruthy(alTail(r)) {
			return xaAirLRccParamFix(defs, alHead(r), rset, fpars, fnSigs, alWrap((iters - 1)))
		} else {
			return alHead(r)
		}
	}
}

// Statically-f64 name sets of every function in `pm`: its proven-f64 parameters plus the let-bound names
// xa-air-l-rcc-let-fpar finds through select chains up to 32 locals deep (a 4-way heap sift-down tournament is 6 deep).
func xaAirLRccFpars(defs any, pm any, fnSigs any, acc any) any {
	if (defs == nil) {
		return acc
	} else {
		d := alHead(defs)
		nm := nth(0, d)
		ptys := func() any { if stringp(nm) { return xaSbGetVal(nm, pm) }; return nil }()
		return xaAirLRccFpars(
			alTail(defs),
			pm,
			fnSigs,
			func() any {
				if (ptys == nil) {
					return acc
				} else {
					return xaSbPut(
						nm,
						xaAirLRccLetFpar(nth(4, d), xaAirLRccFpar(nth(9, d), ptys, map[any]any{}), fnSigs, 32),
						acc,
					)
				}
			}(),
		)
	}
}

// `fpar` plus the `let` / `let*` names of `body` every binding of which is statically an f64 (an f64 builtin result, a
// name already in the set, or an `if` / `cond` / `let` all of whose tails are), so a binary f64 operand paired with
// such a local counts as an unboxed use. A bounded fixpoint follows chains of such locals one link per pass, stopping at
// a pass that adds nothing; a name bound anywhere to something else stays out. Only profitability depends on it.
func xaAirLRccLetFpar(body any, fpar any, fnSigs any, iters int64) any {
	r := xaAirLRccLetScan([]any{body}, fpar, fnSigs, map[any]any{}, map[any]any{})
	nf := xaAirLRccLetMerge(mapKeys(alHead(r)), alTail(r), fpar)
	if ((iters <= 0) || (alLen(nf) == alLen(fpar))) {
		return nf
	} else {
		return xaAirLRccLetFpar(body, nf, fnSigs, alWrap((iters - 1)))
	}
}

// Adds the names of `ks` absent from `bad` to `fpar`.
func xaAirLRccLetMerge(ks any, bad any, fpar any) any {
	if (ks == nil) {
		return fpar
	} else if alTruthy(xaSbHasP(alHead(ks), bad)) {
		return xaAirLRccLetMerge(alTail(ks), bad, fpar)
	} else {
		return xaAirLRccLetMerge(alTail(ks), bad, xaSbPut(alHead(ks), true, fpar))
	}
}

// Worklist walk over expressions `stk` classifying every `let` / `let*` binding name as statically f64 (`good`) or
// not (`bad`); returns `(good . bad)`.
func xaAirLRccLetScan(stk any, fpar any, fnSigs any, good any, bad any) any {
	if (stk == nil) {
		return alCons(good, bad)
	} else {
		e := alHead(stk)
		hn := func() any { if (pairp(e) && symbolp(alHead(e))) { return alStr(alHead(e)) }; return "" }()
		if (!pairp(e)) {
			return xaAirLRccLetScan(alTail(stk), fpar, fnSigs, good, bad)
		} else if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
			return xaAirLRccLetScan(alTail(stk), fpar, fnSigs, good, bad)
		} else if ((alEqual(hn, "let") || alEqual(hn, "let*")) &&
			pairp(alTail(e)) &&
			alTruthy(xaAirProperListP(alHead(alTail(e))))) {
			r := xaAirLRccLetBinds(alHead(alTail(e)), fpar, fnSigs, good, bad, alTail(alTail(e)), alTail(stk))
			return xaAirLRccLetScan(nth(2, r), fpar, fnSigs, nth(0, r), nth(1, r))
		} else {
			return xaAirLRccLetScan(xaAirLRccPushAll(e, alTail(stk)), fpar, fnSigs, good, bad)
		}
	}
}

// Classifies the bindings `bs` of one `let` (see xa-air-l-rcc-let-scan), pushing their inits and the body forms `body`
// onto `stk`; returns `(good bad stk)`.
func xaAirLRccLetBinds(bs any, fpar any, fnSigs any, good any, bad any, body any, stk any) any {
	if (!pairp(bs)) {
		return []any{good, bad, xaAirLRccPushAll(body, stk)}
	} else {
		b := alHead(bs)
		v := func() any {
			if symbolp(b) {
				return b
			} else if (pairp(b) && pairp(alHead(b))) {
				return alHead(alHead(b))
			} else if pairp(b) {
				return alHead(b)
			} else {
				return nil
			}
		}()
		nm := func() any { if symbolp(v) { return alStr(v) }; return nil }()
		init := func() any { if (pairp(b) && pairp(alTail(b))) { return alHead(alTail(b)) }; return nil }()
		ok := alAnd(
			(!(nm == nil)),
			func() any {
				return alAnd(
					pairp(b),
					func() any {
						return alAnd(
							pairp(alTail(b)),
							func() any {
								return xaAirLRccKnownF64TailsP([]any{init}, fpar, fnSigs)
							},
						)
					},
				)
			},
		)
		return xaAirLRccLetBinds(
			alTail(bs),
			fpar,
			fnSigs,
			func() any { if (alTruthy(ok) && (!(nm == nil))) { return xaSbPut(nm, true, good) }; return good }(),
			func() any { if ((!alTruthy(ok)) && (!(nm == nil))) { return xaSbPut(nm, true, bad) }; return bad }(),
			body,
			func() any { if pairp(b) { return xaAirLRccPushAll(alTail(b), stk) }; return stk }(),
		)
	}
}

// Pushes every element of a (possibly improper) list onto `stk`.
func xaAirLRccPushAll(xs any, stk any) any {
	if pairp(xs) {
		return xaAirLRccPushAll(alTail(xs), alCons(alHead(xs), stk))
	} else {
		return stk
	}
}

// Attach `(ptys . rty)` to the signature of every function with a raw parameter or a raw return.
func xaAirLRccAttach(names any, pm any, rset any, arities any, fnSigs any) any {
	if (names == nil) {
		return fnSigs
	} else {
		nm := alHead(names)
		sig := xaSbGetVal(nm, fnSigs)
		ptys0 := xaSbGetVal(nm, pm)
		ptys := func() any { if (ptys0 == nil) { return xaAirLNVals(xaSbGetVal(nm, arities), nil) }; return ptys0 }()
		rty := func() any { if alTruthy(xaSbHasP(nm, rset)) { return "f64" }; return "val" }()
		return xaAirLRccAttach(
			alTail(names),
			pm,
			rset,
			arities,
			func() any {
				if ((!pairp(sig)) || (xaListLen(sig) < 5)) {
					return fnSigs
				} else {
					return xaSbPut(
						nm,
						[]any{nth(0, sig), nth(1, sig), nth(2, sig), nth(3, sig), nth(4, sig), alCons(ptys, rty)},
						fnSigs,
					)
				}
			}(),
		)
	}
}

// Arity map of definitions.
func xaAirLRccArities(defs any, acc any) any {
	if (defs == nil) {
		return acc
	} else {
		return xaAirLRccArities(
			alTail(defs),
			func() any { if stringp(nth(0, alHead(defs))) { return xaSbPut(nth(0, alHead(defs)), xaListLen(nth(1, alHead(defs))), acc) }; return acc }(),
		)
	}
}

// Choose the unboxed-f64 representations (original definitions `defs`, final closed-world context `ctx`, at most
// `fcap` raw parameters per function) and return the updated signature table.
func xaAirLRccApply(defs any, ctx any, fcap any, fnSigs any) any {
	sr := xaAirLRccSeed(defs, ctx, map[any]any{}, map[any]any{})
	pmu := alHead(sr)
	pm0 := xaAirLRccCapMap(mapKeys(pmu), pmu, fcap, map[any]any{})
	rset0 := alTail(sr)
	rset := func() any {
		if (alLen(rset0) == 0) {
			return rset0
		} else {
			return xaAirLRccRetFix(
				xaAirLRccTailMap(defs, rset0, xaAirLDualSkip(ctx), map[any]any{}),
				rset0,
				alWrap((alLen(rset0) + 2)),
			)
		}
	}()
	pm := func() any {
		if (alLen(pm0) == 0) {
			return pm0
		} else {
			pdefs := xaAirLRccFilterDefs(defs, pmu, nil)
			return xaAirLRccParamFix(
				pdefs,
				pm0,
				rset,
				xaAirLRccFpars(pdefs, pmu, fnSigs, map[any]any{}),
				fnSigs,
				alWrap((alLen(pm0) + 8)),
			)
		}
	}()
	names := xaAirLRccUnion(mapKeys(pm), rset)
	if (names == nil) {
		return fnSigs
	} else {
		return xaAirLRccAttachDirect(names, pm, rset, fnSigs)
	}
}

// Names of `xs` plus the keys of `m` not already in `xs`.
func xaAirLRccUnion(xs any, m any) any {
	return xaAirLRccUnionLoop(mapKeys(m), xaAirLRccNameSet(xs, map[any]any{}), xs)
}

// Set of names.
func xaAirLRccNameSet(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaAirLRccNameSet(alTail(xs), xaSbPut(alHead(xs), true, acc))
	}
}

// Append the names not in `seen`.
func xaAirLRccUnionLoop(ks any, seen any, acc any) any {
	if (ks == nil) {
		return acc
	} else if alTruthy(xaSbHasP(alHead(ks), seen)) {
		return xaAirLRccUnionLoop(alTail(ks), seen, acc)
	} else {
		return xaAirLRccUnionLoop(alTail(ks), xaSbPut(alHead(ks), true, seen), alCons(alHead(ks), acc))
	}
}

// The `(ptys . rty)` representation of function `nm` in `fn-sigs`, or nil for the boxed convention.
func xaAirLRccOf(nm any, fnSigs any) any {
	sig := func() any { if stringp(nm) { return xaSbGetVal(nm, fnSigs) }; return nil }()
	if (pairp(sig) && (xaListLen(sig) > 5)) {
		return nth(5, sig)
	} else {
		return nil
	}
}

// True when at least one non-entry definition carries a single-value return guard eligible for return-guard elision.
func xaAirLCwAnyRetguardP(defs any, tfn any) any {
	if (defs == nil) {
		return nil
	} else if alTruthy(func() any {
		d := alHead(defs)
		return ((nth(5, d) == nil) &&
			(!(alEqual(nth(0, d), tfn))) &&
			alEqual(nth(2, d), 1) &&
			pairp(nth(7, d)) &&
			(alTail(nth(7, d)) == nil))
	}()) {
		return true
	} else {
		return xaAirLCwAnyRetguardP(alTail(defs), tfn)
	}
}

// Closed-world guard elision and dual entries over resolved `(fn-sigs defs)`: off under `--trace` and `--no-typecheck`.
func xaAirLCwApply(sd any, cmod any, tfn any) any {
	fnSigs := func() any { if alTruthy(xaTgtWasmP(xaCmodTargetDesc(cmod))) { return xaSbPut(" ?wasm", true, nth(0, sd)) }; return nth(0, sd) }()
	defs := nth(1, sd)
	if ((!(xaCmodTraceFn(cmod) == nil)) || alTruthy(xaCmodNoTypecheckP(cmod))) {
		return []any{fnSigs, xaVlinSvStripDefs(defs, cmod)}
	} else {
		locals := xaCmodXcmlocals(cmod)
		exports := xaAirLCwExportSet(xaCmodXcmexports(cmod), map[any]any{})
		cands0 := xaAirLCwCands(defs, locals, exports, tfn, map[any]any{})
		dset := func() any { if alTruthy(xaAirLDualOnP(cmod)) { return xaAirLDualCands(defs, locals, exports, fnSigs, cmod, tfn, cands0, map[any]any{}) }; return map[any]any{} }()
		cands := xaAirLDualMerge(mapKeys(dset), dset, cands0)
		if ((alLen(cands) == 0) && (!(alTruthy(xaAirLCwAnyRetguardP(defs, tfn))))) {
			return []any{fnSigs, xaVlinSvStripDefs(defs, cmod)}
		} else {
			sqs := xaAirLCwSetqSets(defs, nil)
			sr := xaAirLCwhSolveFast(
				defs,
				sqs,
				cands,
				fnSigs,
				xaCwhElig(defs, locals, exports, tfn, map[any]any{}),
			)
			res := func() any {
				if (alLen(dset) > 0) {
					return xaAirLDualFinish(defs, sqs, sr, dset, fnSigs, cmod, tfn)
				} else {
					return []any{
						xaAirLRccApply(defs, alHead(sr), xaAirLRccFpCap(cmod), fnSigs),
						xaCwhApplyDefs(
							xaAirLCwRewriteDefs(defs, alHead(sr), alTail(sr), cmod, tfn, nil),
							sqs,
							alVecRef(alHead(sr), 10),
							nil,
						),
					}
				}
			}()
			return alCons(alPut(alHead(res), 0, xaAirLCwSetqMap(defs, sqs, map[any]any{})), alTail(res))
		}
	}
}

// True for a single return guard descriptor the inline accessor can test without trapping: none, or one descriptor
// `xa-air-l-sacc-gk-ok-p` accepts.
func xaAirLSaccRgOkP(rgs any) any {
	if (rgs == nil) {
		return true
	} else if (!pairp(rgs)) {
		return nil
	} else if (!(alTail(rgs) == nil)) {
		return nil
	} else {
		return xaAirLSaccGkOkP(alHead(rgs))
	}
}

// True for a field guard descriptor that the non-trapping test (`xa-air-l-emit-guard-test-br`) and the trapping guard
// (`xa-air-l-emit-one-retguard-nonopt`) both lower to the accessor's own return check: an `h.is`-testable kind, `int`
// or `num`, a boxed or raw struct, an ADT, a `pvec`, a tuple, a typed length-indexed vector, a singleton symbol, or a
// nullable or union of such descriptors. An untestable kind name stays excluded (the two forms would disagree).
func xaAirLSaccGkOkP(gk any) any {
	if stringp(gk) {
		return alOr(xaAirLGkIntP(gk), func() any { return xaAirLKindTestableP(xaAirLGkExpand(gk)) })
	} else if (!pairp(gk)) {
		return nil
	} else if alTruthy(xaAirLGkOrP(gk)) {
		return xaAirLSaccGksOkP(alTail(gk))
	} else if alEq(alHead(gk), alSym("opt")) {
		return xaAirLSaccGkOkP(xaAirLGkOptInner(gk))
	} else {
		return alOr(
			alEq(alHead(gk), alSym("struct")),
			func() any {
				return alOr(
					alEq(alHead(gk), alSym("raw-f64-struct")),
					func() any {
						return alOr(
							alEq(alHead(gk), alSym("raw-i64-struct")),
							func() any {
								return alOr(
									alEq(alHead(gk), alSym("adt")),
									func() any {
										return alOr(
											alEq(alHead(gk), alSym("pvec")),
											func() any {
												return alOr(
													alEq(alHead(gk), alSym("tup")),
													func() any {
														return alOr(xaAirLGkTvecP(gk), func() any { return xaAirLGkSymlitP(gk) })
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
	}
}

// True when every member of a union guard's (proper) member list passes `xa-air-l-sacc-gk-ok-p`.
func xaAirLSaccGksOkP(ms any) any {
	if (ms == nil) {
		return true
	} else if (!pairp(ms)) {
		return nil
	} else if alTruthy(xaAirLSaccGkOkP(alHead(ms))) {
		return xaAirLSaccGksOkP(alTail(ms))
	} else {
		return nil
	}
}

// Field slot `k` when the single-form body `body` of a one-parameter definition is `(vec-ref p k)` on its parameter
// `p` (the builtin, unshadowed by a definition or the parameter of that name) with a fixnum literal `k`, else nil.
func xaAirLSaccBodySlot(params any, body any, fnSigs any) any {
	if ((!pairp(params)) || (!(alTail(params) == nil)) || (!pairp(body)) || (!(alTail(body) == nil))) {
		return nil
	} else {
		e := alHead(body)
		if (alTruthy(xaAirProperListP(e)) &&
			(xaListLen(e) == 3) &&
			symbolp(alHead(e)) &&
			symbolp(nth(1, e)) &&
			alEq(nth(1, e), alHead(params)) &&
			(!(alEq(alHead(e), alHead(params)))) &&
			numberp(nth(2, e)) &&
			(!(f64p(nth(2, e)))) &&
			alTruthy(xaAirLFixnumFits(nth(2, e)))) {
			hn := alStr(alHead(e))
			if ((alEqual(hn, "vec-ref") && (!(alTruthy(xaSbHasP(hn, fnSigs))))) ||
				(alTruthy(xaBiAliasP(hn)) && alEqual(xaBiName(hn), "vec-ref"))) {
				return nth(2, e)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Accessor descriptor `(k nf tag rguards)` of scanned definition `d`, or nil when it is not an inlinable boxed struct
// field accessor (one struct parameter, `(vec-ref p k)` body with `1 <= k <= nf`, one pure return, no raw convention).
func xaAirLSaccEntry(d any, fnSigs any, cmod any) any {
	fname := nth(0, d)
	fhit := xaSbGet(fname, xaCmodXcmfuns(cmod))
	ftypes := alHead(xaCmodTyptbl(cmod))
	thit := func() any { if (ftypes == nil) { return nil }; return xaSbGet(fname, ftypes) }()
	sig := xaSbGetVal(fname, fnSigs)
	k := func() any { if (fhit == nil) { return nil }; return xaAirLSaccBodySlot(nth(2, alTail(fhit)), nth(3, alTail(fhit)), fnSigs) }()
	pts := func() any { if (thit == nil) { return nil }; return alHead(alTail(thit)) }()
	desc := func() any { if (pairp(pts) && (alTail(pts) == nil)) { return xaAirLCmodStructRetGuard(alHead(pts), cmod) }; return nil }()
	if (numberp(k) &&
		pairp(desc) &&
		alEq(alHead(desc), alSym("struct")) &&
		(k >= 1) &&
		(k <= nth(1, desc)) &&
		(nth(5, d) == nil) &&
		(xaListLen(nth(1, d)) == 1) &&
		alEqual(nth(2, d), 1) &&
		pairp(sig) &&
		(xaListLen(sig) <= 6) &&
		alEqual(nth(1, sig), 1) &&
		alEqual(nth(2, sig), 0) &&
		(xaAirLNthOrNil(sig, 5) == nil) &&
		alTruthy(xaAirLSaccRgOkP(nth(7, d)))) {
		return []any{k, nth(1, desc), nth(2, desc), nth(7, d)}
	} else {
		return nil
	}
}

// Mark the signature of every inlinable boxed struct field accessor among `defs` with its descriptor.
func xaAirLSaccSigs(defs any, fnSigs any, cmod any) any {
	if (defs == nil) {
		return fnSigs
	} else {
		e := xaAirLSaccEntry(alHead(defs), fnSigs, cmod)
		nm := nth(0, alHead(defs))
		sig := func() any { if (e == nil) { return nil }; return xaSbGetVal(nm, fnSigs) }()
		return xaAirLSaccSigs(
			alTail(defs),
			func() any {
				if (e == nil) {
					return fnSigs
				} else {
					return xaSbPut(
						nm,
						[]any{
							nth(0, sig),
							nth(1, sig),
							nth(2, sig),
							nth(3, sig),
							xaAirLNthOrNil(sig, 4),
							nil,
							alSym("sacc"),
							e,
						},
						fnSigs,
					)
				}
			}(),
			cmod,
		)
	}
}

// Add -O2 accessor descriptors to the `(fn-sigs defs)` scan result; unchanged without -O2 or types, and in
// instrumented builds (`--trace`, `--profile`, `--check-contracts`), which keep every call as written.
func xaAirLSaccApply(sd any, cmod any) any {
	if ((!alTruthy(xaCmodO2P(cmod))) ||
		(xaCmodTyptbl(cmod) == nil) ||
		(!(xaCmodTraceFn(cmod) == nil)) ||
		alTruthy(xaCmodNoTypecheckP(cmod)) ||
		(!(xaCmodXcmprof(cmod) == nil)) ||
		alTruthy(xaCmodContractsP(cmod))) {
		return sd
	} else {
		return []any{xaAirLSaccSigs(nth(1, sd), nth(0, sd), cmod), nth(1, sd)}
	}
}

// Attach the `-O2` inter-procedural length facts (`bcetbl`, see `xa-o2-bce-rel-merge`) to the parameters of each
// `def-` definition they hold for: `(range 0 MAX-FIXNUM)` on a parameter every call passes a non-negative fixnum,
// `(len-is K)` on one every call passes exactly `K` elements, and one `(len-class "cI")` per group of parameters
// every call passes equally long values. The facts reach the entry parameters and their `body_0` copies, and every
// self call (the back edge into either) is one of the calls the analysis checked, so they hold on every entry.
func xaAirLBceApply(sd any, cmod any) any {
	bt := func() any { if alTruthy(xaCmodO2P(cmod)) { return xaLintblBce(xaCmodLintbl(cmod)) }; return nil }()
	if (bt == nil) {
		return sd
	} else {
		return []any{nth(0, sd), xaAirLBceDefs(nth(1, sd), bt, nil)}
	}
}

// Rebuild every definition record that has a `bcetbl` entry.
func xaAirLBceDefs(defs any, bt any, acc any) any {
	if (defs == nil) {
		return reverse(acc)
	} else {
		d := alHead(defs)
		ent := func() any { if (pairp(d) && stringp(nth(0, d))) { return xaSbGetVal(nth(0, d), bt) }; return nil }()
		return xaAirLBceDefs(
			alTail(defs),
			bt,
			alCons(func() any { if pairp(ent) { return xaAirLBceDef(d, ent) }; return d }(), acc),
		)
	}
}

// One definition record with its parameter specs (slot 1) extended by entry `(ge0s lelens eqls lenks)`.
func xaAirLBceDef(d any, ent any) any {
	groups := xaAirLBceClasses(nth(2, ent), nil)
	return alCons(nth(0, d), alCons(xaAirLBceParams(nth(1, d), nth(0, ent), nth(3, ent), groups, nil), alTail(alTail(d))))
}

// Group the parameter names linked by equal-length pairs `prs` into disjoint, transitively closed classes.
func xaAirLBceClasses(prs any, groups any) any {
	if (prs == nil) {
		return groups
	} else {
		return xaAirLBceClasses(alTail(prs), xaAirLBceLink(alHead(alHead(prs)), alTail(alHead(prs)), groups))
	}
}

// Merge the classes of names `a` and `b`.
func xaAirLBceLink(a any, b any, groups any) any {
	ga := xaAirLBceGroupOf(a, groups)
	gb := xaAirLBceGroupOf(b, groups)
	if ((!(ga == nil)) && alEqual(ga, gb)) {
		return groups
	} else {
		return alCons(xaAirH2lBceUnion(
			func() any { if (ga == nil) { return []any{a} }; return ga }(),
			func() any { if (gb == nil) { return []any{b} }; return gb }(),
		), xaAirLBceDropGroups(groups, ga, gb, nil))
	}
}

// The class containing `nm`, else nil.
func xaAirLBceGroupOf(nm any, groups any) any {
	if (groups == nil) {
		return nil
	} else if alTruthy(xaAirH2lBceMemP(nm, alHead(groups))) {
		return alHead(groups)
	} else {
		return xaAirLBceGroupOf(nm, alTail(groups))
	}
}

// `groups` without classes `ga` and `gb`.
func xaAirLBceDropGroups(groups any, ga any, gb any, acc any) any {
	if (groups == nil) {
		return reverse(acc)
	} else if (alEqual(alHead(groups), ga) || alEqual(alHead(groups), gb)) {
		return xaAirLBceDropGroups(alTail(groups), ga, gb, acc)
	} else {
		return xaAirLBceDropGroups(alTail(groups), ga, gb, alCons(alHead(groups), acc))
	}
}

// Index of the class containing `nm` in `groups`, else nil.
func xaAirLBceGroupIdx(nm any, groups any, i any) any {
	if (groups == nil) {
		return nil
	} else if alTruthy(xaAirH2lBceMemP(nm, alHead(groups))) {
		return i
	} else {
		return xaAirLBceGroupIdx(nm, alTail(groups), alWrap((i + 1)))
	}
}

// Value paired with name `nm` in an association list of `(name . value)` cells, else nil.
func xaAirLBceAssoc(nm any, al any) any {
	if (al == nil) {
		return nil
	} else if alEqual(alHead(alHead(al)), nm) {
		return alTail(alHead(al))
	} else {
		return xaAirLBceAssoc(nm, alTail(al))
	}
}

// Parameter specs `(name type facts)` with the facts of each name added.
func xaAirLBceParams(ps any, ge0s any, lenks any, groups any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		pn := func() any { if pairp(p) { return xaAirIdentStr(nth(0, p)) }; return nil }()
		f0 := func() any { if (pairp(p) && pairp(alTail(p)) && pairp(alTail(alTail(p)))) { return nth(2, p) }; return nil }()
		lk := func() any { if stringp(pn) { return xaAirLBceAssoc(pn, lenks) }; return nil }()
		gi := func() any { if stringp(pn) { return xaAirLBceGroupIdx(pn, groups, 0) }; return nil }()
		f1 := func() any { if (stringp(pn) && alTruthy(xaAirH2lBceMemP(pn, ge0s))) { return alCons([]any{"range", 0, 1152921504606846975}, f0) }; return f0 }()
		f2 := func() any { if numberp(lk) { return alCons([]any{"len-is", lk}, f1) }; return f1 }()
		f3 := func() any { if numberp(gi) { return alCons([]any{"len-class", alCat("c", alStr(gi))}, f2) }; return f2 }()
		return xaAirLBceParams(
			alTail(ps),
			ge0s,
			lenks,
			groups,
			alCons(func() any { if (alEq(f3, f0) || (!pairp(alTail(p)))) { return p }; return []any{nth(0, p), nth(1, p), f3} }(), acc),
		)
	}
}

// Extract function definitions and top-level forms from a compiler module (`cmod`), append `xa_main`,
// and resolve return arities.
func xaAirLScanCmod(cmod0 any, topFn any, extSigs any) any {
	cmod := xaBorCmodWithExt(xaRecCmodAddPreds(xaRstlLowerCmod(cmod0)))
	tfn := func() any {
		if (topFn == nil) {
			return "xa_main"
		} else if (stringp(topFn) && (alLen(topFn) > 0)) {
			return topFn
		} else {
			ts := xaAirIdentStr(topFn)
			if stringp(ts) {
				return ts
			} else {
				return "xa_main"
			}
		}
	}()
	tt := xaCmodTyptbl(cmod)
	ftypes := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	ffi := xaCmodFfi(cmod)
	exts := func() any { if pairp(ffi) { return alHead(ffi) }; return nil }()
	sigsSeed := xaAirLCmodAddExterns(
		exts,
		func() any { if (extSigs == nil) { return map[any]any{} }; return extSigs }(),
	)
	dr := xaAirLCmodScanDefsLoop(
		xaCmodXcmfunord(cmod),
		xaCmodXcmfuns(cmod),
		cmod,
		ftypes,
		xaCmodFncaps(cmod),
		xaCmodTraceFn(cmod),
		sigsSeed,
		nil,
	)
	if alTruthy(xaAirErrP(dr)) {
		return dr
	} else {
		fnSigs0 := alHead(alTail(dr))
		defsRev := alTail(alTail(dr))
		tops := xaCmodXcmtops(cmod)
		sr := func() any { if (tops == nil) { return xaAirOk(xaAirLResolveRetcnts(reverse(defsRev), fnSigs0)) }; return xaAirLScanTopLoop(tops, fnSigs0, defsRev, nil, tfn) }()
		if alTruthy(xaAirErrP(sr)) {
			return sr
		} else {
			return xaAirOk(
				xaAirLLoopOptApply(
					xaAirLStdGetorApply(
						xaAirLSaccApply(xaAirLBceApply(xaAirLCwApply(alTail(sr), cmod, tfn), cmod), cmod),
						cmod,
					),
					cmod,
				),
			)
		}
	}
}

// Marks every definition of an `-O2` module for the AIR-L loop pass (field 14: `'acr-preempt` under preemptive ACR,
// else `t`, wasm32 included via SIMD128); lowering turns it into function attributes.
func xaAirLLoopOptApply(sd any, cmod any) any {
	lo0 := alAnd(
		xaCmodO2P(cmod),
		func() any {
			return func() any { if alTruthy(xaCmodAcrPreemptP(cmod)) { return alSym("acr-preempt") }; return true }()
		},
	)
	lo := func() any { if (alTruthy(lo0) && alTruthy(xaCmodOptSizeP(cmod))) { return alCons(alSym("size"), lo0) }; return lo0 }()
	fast := alEqual(xaCmodFpContractKey(cmod), "fp-contract=fast")
	if (alTruthy(lo) || alTruthy(fast)) {
		return alCons(nth(0, sd), alCons(xaAirLLoopOptDefs(
			nth(1, sd),
			func() any { if alTruthy(fast) { return alCons(alSym("fp-contract-fast"), lo) }; return lo }(),
			nil,
		), alTail(alTail(sd))))
	} else {
		return sd
	}
}

// Tail-recursive definition loop of xa-air-l-loop-opt-apply.
func xaAirLLoopOptDefs(defs any, tag any, acc any) any {
	if (defs == nil) {
		return reverse(acc)
	} else {
		d := alHead(defs)
		return xaAirLLoopOptDefs(
			alTail(defs),
			tag,
			alCons(append(
				xaDwsPad13(d, 0, func() any { if (xaListLen(d) > 13) { return nth(13, d) }; return nil }(), nil),
				[]any{tag},
			), acc),
		)
	}
}

// Determine module-wide `pureclop` for `cmod` lowering: true when requested because the capability
// checker (`xa-check-fn-caps-mod`) already validated per-function `!dyn` requirements, so the
// per-function declared-caps test in `xa-air-l-pure-clo-ok-p` is authoritative even when the
// module has escaping effectful closures (`" ?xe " = 1`).
func xaAirLCmodPureCloP(cmod any, pureCloVerified any) any {
	return (!(pureCloVerified == nil))
}

// Lower an entire compiler module (`cmod`) into a target-independent AIR-H module with converged
// interprocedural effects.
func xaAirLLowerModCmodOpts(cmod any, topFn any, opts any) any {
	op := xaAirLCmodParseOpts(opts)
	modName := nth(0, op)
	pureCloVerified := xaAirLCmodPureCloP(cmod, nth(1, op))
	extSigs := nth(2, op)
	mn := func() any {
		s := xaAirIdentStr(modName)
		if stringp(s) {
			return s
		} else {
			return "module"
		}
	}()
	tfn := func() any {
		if (topFn == nil) {
			return "xa_main"
		} else if (stringp(topFn) && (alLen(topFn) > 0)) {
			return topFn
		} else {
			ts := xaAirIdentStr(topFn)
			if stringp(ts) {
				return ts
			} else {
				return "xa_main"
			}
		}
	}()
	sr := xaAirLScanCmod(cmod, tfn, extSigs)
	if alTruthy(xaAirErrP(sr)) {
		return sr
	} else {
		fnSigs := nth(0, alTail(sr))
		defs := nth(1, alTail(sr))
		cbMap := xaFfiCollectCallbackMap(cmod)
		hasCb := ((!(cbMap == nil)) && (alLen(cbMap) > 0))
		hasExt := alOr(xaAirLHasExternCSigsP(fnSigs), func() any { return hasCb })
		st0 := xaAirLMkSt(fnSigs, xaAirLCbDataTbl(cbMap), nil, 0)
		st0a := xaAirLStSetOpts(st0, pureCloVerified, nil, nil, tfn)
		lr := xaAirLLowerDefsLoop(defs, st0a, nil)
		if alTruthy(xaAirErrP(lr)) {
			return lr
		} else {
			fns0 := alHead(alTail(lr))
			data := alTail(alTail(lr))
			fns := xaAirLTagModLocals(xaAirLFixEffectsOpts(fns0, nil), cmod, tfn, cbMap)
			mattrs := []any{"target-independent"}
			return xaAirOk(xaAirMkMod(mn, data, fns, mattrs))
		}
	}
}

// Public API: lower module forms to AIR-H with a custom entry function name and pure-closure verification flag.
func xaAirLowerModFormsOpts(modName any, forms any, topFnName any, pureCloVerified any) any {
	return xaAirLowerModFormsExt(modName, forms, topFnName, pureCloVerified, nil)
}

// Public API: lower module forms to AIR-H with a custom entry function name.
func xaAirLowerModForms(modName any, forms any, topFnName any) any {
	return xaAirLowerModFormsOpts(modName, forms, topFnName, nil)
}

// Public API: lower module forms to AIR-H using the default `xa_main` entry function name.
func xaAirLowerForms(modName any, forms any) any {
	return xaAirLowerModForms(modName, forms, "xa_main")
}

// Public API: parse an ALIEN source string and lower it into an AIR-H module.
func xaAirLowerStr(modName any, src any) any {
	if (!stringp(src)) {
		return xaAirErr("air-lower: expected string source")
	} else {
		forms := xaStdParseLisp(src)
		return xaAirLowerForms(modName, forms)
	}
}

// Public API: parse, lower to AIR-H, verify, and pretty-print the module as AIR text.
func xaAirLowerToText(modName any, src any) any {
	lr := xaAirLowerStr(modName, src)
	if alTruthy(xaAirErrP(lr)) {
		return lr
	} else {
		mod := alTail(lr)
		privP := xaAirVHasAttrP(xaAirModAttrs(mod), "privileged")
		vr := xaAirVerifyModOpts(mod, privP)
		if (alHead(vr) == nil) {
			return xaAirErr(xaAirLJoinErrs(nth(1, vr), ""))
		} else {
			return xaAirOk(xaAirPrintMod(mod))
		}
	}
}

