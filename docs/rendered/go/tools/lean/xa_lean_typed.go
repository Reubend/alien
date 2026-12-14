// [Alien pure view (go) | 150 fns, 0 structs | 0 effectful]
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
func alListHeadOr(xs any, d any) any {
	if xs == nil {
		return d
	}
	switch v := xs.(type) {
	case AlPair:
		return v.Head
	case []any:
		if len(v) == 0 {
			return d
		}
		return v[0]
	default:
		panic("list-head-or: expected list")
	}
}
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

// Refines integer intervals, vector minimum/exact lengths, and `<`/`<=`/`=` vector relations from a comparison branch.
func xalVtAddCmpBounds(hd any, a any, b any, isFx any, vt any) any {
	al := xalVecLenExprSym(a, vt)
	bl := xalVecLenExprSym(b, vt)
	ba := xalExprIbound(a, vt)
	bb := xalExprIbound(b, vt)
	blo := func() any { if alTruthy(xalSafeBoundForCmp(alHead(bb), isFx)) { return alHead(bb) }; return nil }()
	bhi := func() any { if alTruthy(xalSafeBoundForCmp(alTail(bb), isFx)) { return alTail(bb) }; return nil }()
	alo := func() any { if alTruthy(xalSafeBoundForCmp(alHead(ba), isFx)) { return alHead(ba) }; return nil }()
	ahi := func() any { if alTruthy(xalSafeBoundForCmp(alTail(ba), isFx)) { return alTail(ba) }; return nil }()
	if (alEq(hd, alSym(">=")) || alEq(hd, alSym("fx>="))) {
		vt1 := func() any { if (symbolp(a) && (!(blo == nil))) { return xalVtRefineIbound(vt, a, blo, nil) }; return vt }()
		vt2 := func() any { if (symbolp(b) && (!(ahi == nil))) { return xalVtRefineIbound(vt1, b, nil, ahi) }; return vt1 }()
		vt3 := func() any { if ((!(al == nil)) && (!(blo == nil)) && (blo >= 1)) { return xalVtMarkVlenMin(vt2, al, blo) }; return vt2 }()
		vt4 := func() any { if ((!(al == nil)) && symbolp(b)) { return xalVtMarkLeVlen(vt3, b, al) }; return vt3 }()
		if (symbolp(a) && symbolp(b)) {
			return xalVtMarkLeVlen(vt4, b, a)
		} else {
			return vt4
		}
	} else if (alEq(hd, alSym(">")) || alEq(hd, alSym("fx>"))) {
		vt1 := func() any { if (symbolp(a) && (!(blo == nil))) { return xalVtRefineIbound(vt, a, (blo + 1), nil) }; return vt }()
		vt2 := func() any { if (symbolp(b) && (!(ahi == nil))) { return xalVtRefineIbound(vt1, b, nil, (ahi - 1)) }; return vt1 }()
		vt3 := func() any { if ((!(al == nil)) && symbolp(b)) { return xalVtMarkLeVlen(xalVtMarkLtVlen(vt2, b, al), b, al) }; return vt2 }()
		vt4 := func() any { if (symbolp(a) && symbolp(b)) { return xalVtMarkLeVlen(xalVtMarkLtVlen(vt3, b, a), b, a) }; return vt3 }()
		if ((!(al == nil)) && (!(blo == nil)) && (blo >= 0)) {
			return xalVtMarkVlenMin(vt4, al, (blo + 1))
		} else {
			return vt4
		}
	} else if (alEq(hd, alSym("<=")) || alEq(hd, alSym("fx<="))) {
		return xalVtAddCmpBounds(
			func() any { if alTruthy(isFx) { return alSym("fx>=") }; return alSym(">=") }(),
			b,
			a,
			isFx,
			vt,
		)
	} else if (alEq(hd, alSym("<")) || alEq(hd, alSym("fx<"))) {
		return xalVtAddCmpBounds(
			func() any { if alTruthy(isFx) { return alSym("fx>") }; return alSym(">") }(),
			b,
			a,
			isFx,
			vt,
		)
	} else if (alEq(hd, alSym("=")) || alEq(hd, alSym("fx="))) {
		vt1 := xalVtAddCmpBounds(
			func() any { if alTruthy(isFx) { return alSym("fx>=") }; return alSym(">=") }(),
			a,
			b,
			isFx,
			vt,
		)
		vt2 := xalVtAddCmpBounds(
			func() any { if alTruthy(isFx) { return alSym("fx>=") }; return alSym(">=") }(),
			b,
			a,
			isFx,
			vt1,
		)
		vt3 := func() any { if ((!(al == nil)) && (!(bl == nil))) { return xalVtMarkEqVlen(vt2, al, bl) }; return vt2 }()
		vt4 := func() any { if ((!(al == nil)) && symbolp(b)) { return xalVtMarkVlenSym(vt3, al, b) }; return vt3 }()
		vt5 := func() any { if ((!(bl == nil)) && symbolp(a)) { return xalVtMarkVlenSym(vt4, bl, a) }; return vt4 }()
		vt6 := func() any { if ((!(al == nil)) && (!(blo == nil)) && (!(bhi == nil)) && (blo == bhi) && (blo >= 0)) { return xalVtMarkVlenExact(vt5, al, blo) }; return vt5 }()
		if ((!(bl == nil)) && (!(alo == nil)) && (!(ahi == nil)) && (alo == ahi) && (alo >= 0)) {
			return xalVtMarkVlenExact(vt6, bl, alo)
		} else {
			return vt6
		}
	} else {
		return vt
	}
}

// Retrieves the set of typed functions whose declared return type is `i64`, from `vt`.
func xalVtGetFix61Fns(vt map[any]any) map[any]any {
	return alNarrow[map[any]any](alMapGetOr(vt, 15, map[any]any{}))
}

// A call to such a function is a valid `fx*` operand for exactly the reason a declared `i64` parameter is: the
// runtime guards a typed `i64` return into the 61-bit fixnum range (an out-of-range result raises
// "i64 overflow" instead of returning), so the call either fails or yields a fixnum.
func xalVtIsFix61CallP(vt map[any]any, hd any) bool {
	return (symbolp(hd) && alHas(xalVtGetFix61Fns(vt), hd))
}

// Checks that every operand in an argument list is statically proven to stay within the 61-bit fixnum range.
func xalFix61ExprListP(args any, vt any) any {
	if (args == nil) {
		return true
	} else if alTruthy(xalFix61ExprP(alHead(args), vt)) {
		return xalFix61ExprListP(alTail(args), vt)
	} else {
		return nil
	}
}

// Checks whether an expression is guaranteed to produce a 61-bit signed fixnum (preventing runtime trap mismatch).
func xalFix61ExprP(expr any, vt any) any {
	if numberp(expr) {
		return xalSafeConstForCmp(expr, true)
	} else if symbolp(expr) {
		return xalVtIsFixP(vt, expr)
	} else if (pairp(expr) && alTruthy(xalProperListP(expr)) && symbolp(alHead(expr))) {
		hd := alHead(expr)
		args := alTail(expr)
		if (!(xalFxBinIntFn(hd) == nil)) {
			return xalFix61ExprListP(args, vt)
		} else if (alEq(hd, alSym("if")) && (xalProperListLen(args) == 3)) {
			return alAnd(xalFix61ExprP(nth(1, args), vt), func() any { return xalFix61ExprP(nth(2, args), vt) })
		} else if alTruthy(xalVtIsFix61CallP(vt, hd)) {
			return true
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Applies De Morgan's law on `(not (or a b ...))` to record negated refinement facts for every disjunct.
func xalVtAddNzFromNotOr(args any, vt any) any {
	if (args == nil) {
		return vt
	} else {
		return xalVtAddNzFromNotOr(alTail(args), xalVtAddNzFromPred([]any{alSym("not"), alHead(args)}, vt))
	}
}

// Folds a conjunction of predicate expressions into `vt` to refine nonzero, interval, and vector-length facts.
func xalVtAddNzFromPreds(preds any, vt any) any {
	if (preds == nil) {
		return vt
	} else {
		return xalVtAddNzFromPreds(alTail(preds), xalVtAddNzFromPred(alHead(preds), vt))
	}
}

// Extracts nonzero-divisor and comparison-bound refinements from a branch condition or `requires` predicate.
func xalVtAddNzFromPred(pred any, vt any) any {
	if (!(pairp(pred) && alTruthy(xalProperListP(pred)) && symbolp(alHead(pred)))) {
		return vt
	} else {
		hd := alHead(pred)
		args := alTail(pred)
		len_2 := xalProperListLen(args)
		if alEq(hd, alSym("and")) {
			return xalVtAddNzFromPreds(args, vt)
		} else if (alEq(hd, alSym("not")) && (len_2 == 1)) {
			inner := alHead(args)
			if (!(pairp(inner) && alTruthy(xalProperListP(inner)) && symbolp(alHead(inner)))) {
				return vt
			} else {
				ihd := alHead(inner)
				iargs := alTail(inner)
				ilen := xalProperListLen(alTail(inner))
				if (alEq(ihd, alSym("not")) && (ilen == 1)) {
					return xalVtAddNzFromPred(alHead(iargs), vt)
				} else if (alEq(ihd, alSym("null")) && (ilen == 1) && symbolp(alHead(iargs))) {
					return xalT18VtMarkNonnull(vt, alHead(iargs))
				} else if alEq(ihd, alSym("or")) {
					return xalVtAddNzFromNotOr(iargs, vt)
				} else if ((alEq(ihd, alSym("eq")) || alEq(ihd, alSym("equal"))) && (ilen == 2)) {
					return xalT12VtNarrowSymEq(nth(0, iargs), nth(1, iargs), nil, vt)
				} else if ((alEq(ihd, alSym("=")) || alEq(ihd, alSym("fx="))) && (ilen == 2)) {
					a := nth(0, iargs)
					b := nth(1, iargs)
					isFx := alEq(ihd, alSym("fx="))
					if (symbolp(a) && alTruthy(xalZeroLitP(b, isFx))) {
						return xalVtMarkNz(vt, a, isFx)
					} else if (symbolp(b) && alTruthy(xalZeroLitP(a, isFx))) {
						return xalVtMarkNz(vt, b, isFx)
					} else {
						return vt
					}
				} else if (alEq(ihd, alSym("<=")) && (ilen == 2)) {
					return xalVtAddNzFromPred([]any{alSym(">"), nth(0, iargs), nth(1, iargs)}, vt)
				} else if (alEq(ihd, alSym("fx<=")) && (ilen == 2)) {
					return xalVtAddNzFromPred([]any{alSym("fx>"), nth(0, iargs), nth(1, iargs)}, vt)
				} else if (alEq(ihd, alSym(">=")) && (ilen == 2)) {
					return xalVtAddNzFromPred([]any{alSym("<"), nth(0, iargs), nth(1, iargs)}, vt)
				} else if (alEq(ihd, alSym("fx>=")) && (ilen == 2)) {
					return xalVtAddNzFromPred([]any{alSym("fx<"), nth(0, iargs), nth(1, iargs)}, vt)
				} else if (alEq(ihd, alSym("<")) && (ilen == 2)) {
					return xalVtAddNzFromPred([]any{alSym(">="), nth(0, iargs), nth(1, iargs)}, vt)
				} else if (alEq(ihd, alSym("fx<")) && (ilen == 2)) {
					return xalVtAddNzFromPred([]any{alSym("fx>="), nth(0, iargs), nth(1, iargs)}, vt)
				} else if (alEq(ihd, alSym(">")) && (ilen == 2)) {
					return xalVtAddNzFromPred([]any{alSym("<="), nth(0, iargs), nth(1, iargs)}, vt)
				} else if (alEq(ihd, alSym("fx>")) && (ilen == 2)) {
					return xalVtAddNzFromPred([]any{alSym("fx<="), nth(0, iargs), nth(1, iargs)}, vt)
				} else {
					return vt
				}
			}
		} else if (len_2 == 2) {
			a := nth(0, args)
			b := nth(1, args)
			isFx := xalFxCmpOpP(hd)
			vt1 := func() any {
				if (alEq(hd, alSym(">")) || alEq(hd, alSym("fx>"))) {
					if (symbolp(a) && alTruthy(xalSafeConstForCmp(b, isFx)) && (b >= 0)) {
						return xalVtMarkNz(vt, a, isFx)
					} else if (symbolp(b) && alTruthy(xalSafeConstForCmp(a, isFx)) && (a <= 0)) {
						return xalVtMarkNz(vt, b, isFx)
					} else {
						return vt
					}
				} else if (alEq(hd, alSym("<")) || alEq(hd, alSym("fx<"))) {
					if (symbolp(a) && alTruthy(xalSafeConstForCmp(b, isFx)) && (b <= 0)) {
						return xalVtMarkNz(vt, a, isFx)
					} else if (symbolp(b) && alTruthy(xalSafeConstForCmp(a, isFx)) && (a >= 0)) {
						return xalVtMarkNz(vt, b, isFx)
					} else {
						return vt
					}
				} else if (alEq(hd, alSym(">=")) || alEq(hd, alSym("fx>="))) {
					if (symbolp(a) && alTruthy(xalSafeConstForCmp(b, isFx)) && (b >= 1)) {
						return xalVtMarkNz(vt, a, isFx)
					} else if (symbolp(b) && alTruthy(xalSafeConstForCmp(a, isFx)) && (a <= -1)) {
						return xalVtMarkNz(vt, b, isFx)
					} else {
						return vt
					}
				} else if (alEq(hd, alSym("<=")) || alEq(hd, alSym("fx<="))) {
					if (symbolp(a) && alTruthy(xalSafeConstForCmp(b, isFx)) && (b <= -1)) {
						return xalVtMarkNz(vt, a, isFx)
					} else if (symbolp(b) && alTruthy(xalSafeConstForCmp(a, isFx)) && (a >= 1)) {
						return xalVtMarkNz(vt, b, isFx)
					} else {
						return vt
					}
				} else if (alEq(hd, alSym("=")) || alEq(hd, alSym("fx="))) {
					if (symbolp(a) && alTruthy(xalNonzeroLitP(b, isFx))) {
						return xalVtMarkNz(vt, a, isFx)
					} else if (symbolp(b) && alTruthy(xalNonzeroLitP(a, isFx))) {
						return xalVtMarkNz(vt, b, isFx)
					} else {
						return vt
					}
				} else if (alEq(hd, alSym("eq")) || alEq(hd, alSym("equal"))) {
					return xalT12VtNarrowSymEq(a, b, true, vt)
				} else if (alEq(hd, alSym("has")) || alEq(hd, alSym("map-has"))) {
					return xalT18VtMarkHas(vt, a, b)
				} else {
					return vt
				}
			}()
			return xalVtAddCmpBounds(hd, a, b, isFx, vt1)
		} else {
			return vt
		}
	}
}

// Verifies that a division/modulo divisor is statically known nonzero (unbounded or mod-2^61 for fixnum ops).
func xalDivDivisorSafeP(dexpr any, vt any, isFx any) any {
	if numberp(dexpr) {
		return xalNonzeroLitP(dexpr, isFx)
	} else if symbolp(dexpr) {
		return xalVtIsNzP(vt, dexpr, isFx)
	} else {
		return nil
	}
}

// Checks that a `*-vec-make` length argument is statically proven to lie in `[0, maxcap]`.
func xalVecLenArgSafeP(nexpr any, maxcap any, vt any) any {
	b := xalExprIbound(nexpr, vt)
	return ((!(alHead(b) == nil)) && (alHead(b) >= 0) && (!(alTail(b) == nil)) && (alTail(b) <= maxcap))
}

// Proves a packed lane is either a fixnum or an integer within the full signed 64-bit range.
func xalI64ValSafeP(vexpr any, vt any) any {
	return alOr(
		xalFix61ExprP(vexpr, vt),
		func() any {
			return func() any {
				b := xalExprIbound(vexpr, vt)
				return ((!(alHead(b) == nil)) &&
					(alHead(b) >= xalI64MinVal()) &&
					(!(alTail(b) == nil)) &&
					(alTail(b) <= xalI64MaxVal()))
			}()
		},
	)
}

// Verifies that an integer expression's interval fits inside signed 32-bit `[-2^31, 2^31-1]` without wrapping mismatch.
func xalI32ValSafeP(vexpr any, vt any) any {
	b := xalExprIbound(vexpr, vt)
	return ((!(alHead(b) == nil)) &&
		(alHead(b) >= xalI32MinVal()) &&
		(!(alTail(b) == nil)) &&
		(alTail(b) <= xalI32MaxVal()))
}

// Verifies that an integer expression's interval fits inside unsigned byte range `[0, 255]`.
func xalU8ValSafeP(vexpr any, vt any) any {
	b := xalExprIbound(vexpr, vt)
	return ((!(alHead(b) == nil)) && (alHead(b) >= 0) && (!(alTail(b) == nil)) && (alTail(b) <= 255))
}

// Verifies that every operand of an arithmetic expression can safely convert to a runtime float value.
func xalF32ArgsSafeP(args any, vt any) any {
	if (args == nil) {
		return true
	} else if alTruthy(xalF32ValSafeP(alHead(args), vt)) {
		return xalF32ArgsSafeP(alTail(args), vt)
	} else {
		return nil
	}
}

// Checks that an expression is statically known numeric and trap-free so f32 conversion matches the Lean model.
func xalF32ValSafeP(vexpr any, vt any) any {
	if numberp(vexpr) {
		return true
	} else if symbolp(vexpr) {
		k := alGet(vt, vexpr)
		return alOr(
			alEq(k, alSym("float")),
			func() any {
				return alOr(
					(alEq(k, alSym("int")) && (!(alTruthy(xalVtIsExactIntP(vt, vexpr))))),
					func() any {
						return alOr(
							xalVtIsFixP(vt, vexpr),
							func() any {
								return ((!(alHead(xalVtGetIbound(vt, vexpr)) == nil)) || (!(alTail(xalVtGetIbound(vt, vexpr)) == nil)))
							},
						)
					},
				)
			},
		)
	} else if (pairp(vexpr) && alTruthy(xalProperListP(vexpr)) && symbolp(alHead(vexpr))) {
		hd := alHead(vexpr)
		args := alTail(vexpr)
		alen := xalProperListLen(args)
		if (alEq(hd, alSym("+")) || alEq(hd, alSym("*"))) {
			return xalF32ArgsSafeP(args, vt)
		} else if alEq(hd, alSym("-")) {
			return alAnd((alen >= 1), func() any { return xalF32ArgsSafeP(args, vt) })
		} else if (alEq(hd, alSym("/")) || alEq(hd, alSym("mod"))) {
			return alAnd(
				(alen == 2),
				func() any {
					return alAnd(
						xalF32ValSafeP(nth(0, args), vt),
						func() any {
							return alAnd(
								xalF32ValSafeP(nth(1, args), vt),
								func() any {
									return xalDivDivisorSafeP(nth(1, args), vt, nil)
								},
							)
						},
					)
				},
			)
		} else if (alEq(hd, alSym("f32-vec-ref")) ||
			alEq(hd, alSym("i32-vec-ref")) ||
			alEq(hd, alSym("u8-vec-ref")) ||
			alEq(hd, alSym("i64-vec-ref")) ||
			alEq(hd, alSym("i32-vec-dot"))) {
			return xalVecSafeP(hd, args, vt)
		} else if ((alEq(hd, alSym("i32-vec-sum")) || alEq(hd, alSym("i32-vec-len"))) && (alen == 1)) {
			return (symbolp(alHead(args)) && alEq(alGet(vt, alHead(args)), alSym("i32vec")))
		} else if ((alEq(hd, alSym("u8-vec-sum")) || alEq(hd, alSym("u8-vec-len"))) && (alen == 1)) {
			return (symbolp(alHead(args)) && alEq(alGet(vt, alHead(args)), alSym("u8vec")))
		} else if ((alEq(hd, alSym("i64-vec-sum")) || alEq(hd, alSym("i64-vec-len"))) && (alen == 1)) {
			return (symbolp(alHead(args)) && alEq(alGet(vt, alHead(args)), alSym("i64vec")))
		} else if (alEq(hd, alSym("f32-vec-len")) && (alen == 1)) {
			return (symbolp(alHead(args)) && alEq(alGet(vt, alHead(args)), alSym("f32vec")))
		} else if ((alEq(hd, alSym("len")) || alEq(hd, alSym("length"))) && (alen == 1)) {
			return true
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Validates that every element in a literal list fits the target typed vector's element domain.
// A quoted list is data, never code: its elements must be numeric literals (`(+ 1 2)` there traps at runtime).
func xalVecElemsSafeP(kind any, xs any, vt any, quoted any) any {
	if (xs == nil) {
		return true
	} else {
		x := alHead(xs)
		litOk := ((quoted == nil) || numberp(x) || (alEq(kind, alSym("f32")) && f64p(x)))
		ok := alAnd(
			litOk,
			func() any {
				return func() any {
					if alEq(kind, alSym("i64")) {
						return xalI64ValSafeP(x, vt)
					} else if alEq(kind, alSym("i32")) {
						return xalI32ValSafeP(x, vt)
					} else if alEq(kind, alSym("u8")) {
						return xalU8ValSafeP(x, vt)
					} else {
						return xalF32ValSafeP(x, vt)
					}
				}()
			},
		)
		if alTruthy(ok) {
			return xalVecElemsSafeP(kind, alTail(xs), vt, quoted)
		} else {
			return nil
		}
	}
}

// Proves a `*-vec-from-list` call uses a compile-time list within capacity whose elements cannot trap.
func xalVecFromListSafeP(kind any, lexpr any, maxcap any, vt any) any {
	return xalLetOkNil(
		elems(xalLiteralListElems(lexpr))(),
		func() any {
			k := xalProperListLen(elems)
			return alAnd(
				(k >= 0),
				func() any {
					return alAnd(
						(k <= maxcap),
						func() any {
							return xalVecElemsSafeP(kind, elems, vt, xalnTagP(lexpr, alSym("quote")))
						},
					)
				},
			)
		}(),
	)
}

// Is `isym < len(w)` known for some vector `w` proven to have the same length as `vexpr`?  This is
// what discharges a symbolic length index: the entry precondition `(= (len b) (len a))` puts `a`
// and `b` in the equal-length graph, so a bound proved against `a` also bounds `b`.
// local
func xalVtLtVlenViaEqP(vt any, isym any, vexpr any) any {
	return xalT12LtVlenPeerP(xalVtGetListK(vt, 5), vt, isym, vexpr)
}

// Scans the recorded `< length` facts for one whose vector shares a proven length with `vexpr`.
func xalT12LtVlenPeerP(pairs any, vt any, isym any, vexpr any) any {
	if (pairs == nil) {
		return nil
	} else if (alEq(alHead(alHead(pairs)), isym) &&
		alTruthy(xalVecSameLenP(alTail(alHead(pairs)), vexpr, vt))) {
		return true
	} else {
		return xalT12LtVlenPeerP(alTail(pairs), vt, isym, vexpr)
	}
}

// Proves a vector index satisfies `0 <= idx < len(v)` via interval bounds or symbolic `< vlen` facts.
func xalVecIdxSafeP(vexpr any, iexpr any, vt any) any {
	ib := xalExprIbound(iexpr, vt)
	rg := xalVecKnownLenRange(vexpr, vt)
	ml := alHead(rg)
	if ((!(alHead(ib) == nil)) && (alHead(ib) >= 0) && (!(alTail(ib) == nil)) && (alTail(ib) < ml)) {
		return true
	} else if symbolp(iexpr) {
		vsym := xalVecBaseSym(vexpr, vt)
		lsym := xalVecExprLenSym(vexpr, vt)
		return alAnd(
			(!(alHead(ib) == nil)),
			func() any {
				return alAnd(
					(alHead(ib) >= 0),
					func() any {
						return alOr(
							alAnd((!(vsym == nil)), func() any { return xalVtIsLtVlenP(vt, iexpr, vsym) }),
							func() any {
								return alOr(
									alAnd((!(lsym == nil)), func() any { return xalVtIsLtVlenP(vt, iexpr, lsym) }),
									func() any {
										return alAnd((!(vsym == nil)), func() any { return xalVtLtVlenViaEqP(vt, iexpr, vsym) })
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

// Proves a `u8-vec-find` start offset satisfies `0 <= start <= len(v)` so it cannot trigger an OOB trap.
func xalVecStartSafeP(vexpr any, sexpr any, vt any) any {
	sb := xalExprIbound(sexpr, vt)
	rg := xalVecKnownLenRange(vexpr, vt)
	ml := alHead(rg)
	if ((!(alHead(sb) == nil)) && (alHead(sb) >= 0) && (!(alTail(sb) == nil)) && (alTail(sb) <= ml)) {
		return true
	} else if symbolp(sexpr) {
		vsym := xalVecBaseSym(vexpr, vt)
		lsym := xalVecExprLenSym(vexpr, vt)
		return alAnd(
			(!(alHead(sb) == nil)),
			func() any {
				return alAnd(
					(alHead(sb) >= 0),
					func() any {
						return alOr(
							alAnd((!(vsym == nil)), func() any { return xalVtIsLeVlenP(vt, sexpr, vsym) }),
							func() any {
								return alAnd((!(lsym == nil)), func() any { return xalVtIsLeVlenP(vt, sexpr, lsym) })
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

// Lists typed-vector primitives that require static bounds, domain, or equal-length proofs before typed lowering.
func xalVecSafeOpP(hd any) any {
	return (alEq(hd, alSym("i64-vec-make")) ||
		alEq(hd, alSym("i64-vec-from-list")) ||
		alEq(hd, alSym("i64-vec-ref")) ||
		alEq(hd, alSym("i64-vec-set")) ||
		alEq(hd, alSym("i32-vec-make")) ||
		alEq(hd, alSym("i32-vec-from-list")) ||
		alEq(hd, alSym("i32-vec-ref")) ||
		alEq(hd, alSym("i32-vec-set")) ||
		alEq(hd, alSym("i32-vec-add")) ||
		alEq(hd, alSym("i32-vec-dot")) ||
		alEq(hd, alSym("u8-vec-make")) ||
		alEq(hd, alSym("u8-vec-from-list")) ||
		alEq(hd, alSym("u8-vec-ref")) ||
		alEq(hd, alSym("u8-vec-set")) ||
		alEq(hd, alSym("u8-vec-find")) ||
		alEq(hd, alSym("f32-vec-make")) ||
		alEq(hd, alSym("f32-vec-from-list")) ||
		alEq(hd, alSym("f32-vec-ref")) ||
		alEq(hd, alSym("f32-vec-set")) ||
		alEq(hd, alSym("f32-vec-add")) ||
		alEq(hd, alSym("f32-vec-dot")) ||
		alEq(hd, alSym("f32-vec-scale")))
}

// Dispatches static trap-freedom proofs (capacity, bounds, element domain, equal length) for typed-vector ops.
func xalVecSafeP(op any, args any, vt any) any {
	alen := xalProperListLen(args)
	if (alEq(op, alSym("i64-vec-make")) && (alen == 2)) {
		return alAnd(
			xalVecLenArgSafeP(nth(0, args), xalI64vecMaxLen(), vt),
			func() any {
				return xalI64ValSafeP(nth(1, args), vt)
			},
		)
	} else if (alEq(op, alSym("i64-vec-from-list")) && (alen == 1)) {
		return xalVecFromListSafeP(alSym("i64"), nth(0, args), xalI64vecMaxLen(), vt)
	} else if (alEq(op, alSym("i64-vec-ref")) && (alen == 2)) {
		return xalVecIdxSafeP(nth(0, args), nth(1, args), vt)
	} else if (alEq(op, alSym("i64-vec-set")) && (alen == 3)) {
		return alAnd(
			xalVecIdxSafeP(nth(0, args), nth(1, args), vt),
			func() any {
				return xalI64ValSafeP(nth(2, args), vt)
			},
		)
	} else if (alEq(op, alSym("i32-vec-make")) && (alen == 2)) {
		return alAnd(
			xalVecLenArgSafeP(nth(0, args), xalI32vecMaxLen(), vt),
			func() any {
				return xalI32ValSafeP(nth(1, args), vt)
			},
		)
	} else if (alEq(op, alSym("i32-vec-from-list")) && (alen == 1)) {
		return xalVecFromListSafeP(alSym("i32"), nth(0, args), xalI32vecMaxLen(), vt)
	} else if (alEq(op, alSym("i32-vec-ref")) && (alen == 2)) {
		return xalVecIdxSafeP(nth(0, args), nth(1, args), vt)
	} else if (alEq(op, alSym("i32-vec-set")) && (alen == 3)) {
		return alAnd(
			xalVecIdxSafeP(nth(0, args), nth(1, args), vt),
			func() any {
				return xalI32ValSafeP(nth(2, args), vt)
			},
		)
	} else if ((alEq(op, alSym("i32-vec-add")) || alEq(op, alSym("i32-vec-dot"))) && (alen == 2)) {
		return xalVecSameLenP(nth(0, args), nth(1, args), vt)
	} else if (alEq(op, alSym("u8-vec-make")) && (alen == 2)) {
		return alAnd(
			xalVecLenArgSafeP(nth(0, args), xalU8vecMaxLen(), vt),
			func() any {
				return xalU8ValSafeP(nth(1, args), vt)
			},
		)
	} else if (alEq(op, alSym("u8-vec-from-list")) && (alen == 1)) {
		return xalVecFromListSafeP(alSym("u8"), nth(0, args), xalU8vecMaxLen(), vt)
	} else if (alEq(op, alSym("u8-vec-ref")) && (alen == 2)) {
		return xalVecIdxSafeP(nth(0, args), nth(1, args), vt)
	} else if (alEq(op, alSym("u8-vec-set")) && (alen == 3)) {
		return alAnd(
			xalVecIdxSafeP(nth(0, args), nth(1, args), vt),
			func() any {
				return xalU8ValSafeP(nth(2, args), vt)
			},
		)
	} else if (alEq(op, alSym("u8-vec-find")) && (alen == 3)) {
		return alAnd(
			xalU8ValSafeP(nth(1, args), vt),
			func() any {
				return xalVecStartSafeP(nth(0, args), nth(2, args), vt)
			},
		)
	} else if (alEq(op, alSym("f32-vec-make")) && (alen == 2)) {
		return alAnd(
			xalVecLenArgSafeP(nth(0, args), xalF32vecMaxLen(), vt),
			func() any {
				return xalF32ValSafeP(nth(1, args), vt)
			},
		)
	} else if (alEq(op, alSym("f32-vec-from-list")) && (alen == 1)) {
		return xalVecFromListSafeP(alSym("f32"), nth(0, args), xalF32vecMaxLen(), vt)
	} else if (alEq(op, alSym("f32-vec-ref")) && (alen == 2)) {
		return xalVecIdxSafeP(nth(0, args), nth(1, args), vt)
	} else if (alEq(op, alSym("f32-vec-set")) && (alen == 3)) {
		return alAnd(
			xalVecIdxSafeP(nth(0, args), nth(1, args), vt),
			func() any {
				return xalF32ValSafeP(nth(2, args), vt)
			},
		)
	} else if ((alEq(op, alSym("f32-vec-add")) || alEq(op, alSym("f32-vec-dot"))) && (alen == 2)) {
		return xalVecSameLenP(nth(0, args), nth(1, args), vt)
	} else if (alEq(op, alSym("f32-vec-scale")) && (alen == 2)) {
		return xalF32ValSafeP(nth(1, args), vt)
	} else {
		return nil
	}
}

// Alias delegating typed-vector safety checks to `xal-vec-safe-p`.
func xalI64vecSafeP(op any, args any, vt any) any {
	return xalVecSafeP(op, args, vt)
}

// Typed Native Emitter (<name>_typed for pure scalar, struct & ADT functions)
// Converts all declared parameter types of a function into internal kinds, failing if any parameter is untyped/opaque.
func xalTypedParamKinds(ptypes any, smap any, dmap any, acc any) any {
	if (ptypes == nil) {
		return alCons(true, reverse(acc))
	} else {
		k := xalTypeKind(alHead(ptypes), smap, dmap)
		if (k == nil) {
			return alCons(nil, nil)
		} else {
			return xalTypedParamKinds(alTail(ptypes), smap, dmap, alCons(k, acc))
		}
	}
}

// Zips generic type parameter names with instantiated kind arguments into a substitution map.
func xalMakeTpEnv(tps any, ks any, acc any) any {
	if ((tps == nil) || (ks == nil)) {
		return acc
	} else {
		return xalMakeTpEnv(alTail(tps), alTail(ks), alPut(acc, alHead(tps), alHead(ks)))
	}
}

// Resolves a list of field types under a generic type-parameter map into concrete internal kinds.
func xalFieldKindsListIn(ftypes any, tpEnv any, smap any, dmap any, acc any) any {
	if (ftypes == nil) {
		return reverse(acc)
	} else {
		return xalFieldKindsListIn(
			alTail(ftypes),
			tpEnv,
			smap,
			dmap,
			alCons(xalFieldTypeKindIn(alHead(ftypes), tpEnv, smap, dmap), acc),
		)
	}
}

// Monomorphic wrapper resolving a struct or variant's field types into internal kinds.
func xalFieldKindsList(ftypes any, smap any, dmap any, acc any) any {
	return xalFieldKindsListIn(ftypes, nil, smap, dmap, acc)
}

// Unifies parallel lists of generic field type templates and actual argument kinds to infer type parameters.
func xalUnifyTypelist(fts any, aks any, tps any, tpEnv any, smap any, dmap any) any {
	if ((fts == nil) && (aks == nil)) {
		return alCons(true, tpEnv)
	} else if ((fts == nil) || (aks == nil)) {
		return alCons(nil, nil)
	} else {
		return xalLetOk(
			(r(xalUnifyTypeTerm(alHead(fts), alHead(aks), tps, tpEnv, smap, dmap)))(),
			xalUnifyTypelist(alTail(fts), alTail(aks), tps, r, smap, dmap),
		)
	}
}

// Unifies one generic type expression against an inferred argument kind, extending or checking `tp-env`.
func xalUnifyTypeTerm(ft any, argK any, tps any, tpEnv any, smap any, dmap any) any {
	if alTruthy(xalT14RefTypeP(ft)) {
		rk := xalT14RefKind(ft, tpEnv, smap, dmap)
		if (rk == nil) {
			return xalUnifyTypeTerm(alHead(alTail(ft)), argK, tps, tpEnv, smap, dmap)
		} else if alTruthy(xalKindBoundaryOkP(argK, xalT14ValueKind(rk), true)) {
			return alCons(true, tpEnv)
		} else {
			return alCons(nil, nil)
		}
	} else if (symbolp(ft) && (!(member(ft, tps) == nil))) {
		if alHas(tpEnv, ft) {
			if alEqual(alGet(tpEnv, ft), argK) {
				return alCons(true, tpEnv)
			} else {
				return alCons(nil, nil)
			}
		} else {
			return alCons(true, alPut(tpEnv, ft, argK))
		}
	} else if (pairp(ft) && alTruthy(xalProperListP(ft)) && symbolp(alHead(ft))) {
		hs := stringDowncase(alStr(alHead(ft)))
		fargs := alTail(ft)
		if (alEqual(hs, "list") && (xalProperListLen(fargs) == 1) && alTruthy(xalListKindP(argK))) {
			return xalUnifyTypeTerm(alHead(fargs), alHead(alTail(argK)), tps, tpEnv, smap, dmap)
		} else if (pairp(argK) &&
			(alTruthy(xalnTagP(argK, alSym("data"))) || alTruthy(xalnTagP(argK, alSym("struct")))) &&
			alTruthy(xalnTagP(ft, alHead(alTail(argK))))) {
			nm := alHead(alTail(argK))
			allPs := func() any {
				if (alTruthy(xalnTagP(argK, alSym("data"))) && (!(dmap == nil)) && alHas(dmap, nm)) {
					return xalDarecAllParams(alGet(dmap, nm))
				} else if (alTruthy(xalnTagP(argK, alSym("struct"))) && (!(smap == nil)) && alHas(smap, nm)) {
					return xalSrecAllParams(alGet(smap, nm))
				} else {
					return nil
				}
			}()
			vfargs := func() any { if ((!(allPs == nil)) && (xalProperListLen(fargs) == xalProperListLen(allPs))) { return xalFilterTypeArgs(fargs, allPs, nil) }; return fargs }()
			if (xalProperListLen(vfargs) == xalProperListLen(xalKindTargs(argK))) {
				return xalUnifyTypelist(vfargs, xalKindTargs(argK), tps, tpEnv, smap, dmap)
			} else {
				return alCons(nil, nil)
			}
		} else {
			return alCons(nil, nil)
		}
	} else {
		fk := xalFieldTypeKindIn(ft, nil, smap, dmap)
		if alEqual(fk, argK) {
			return alCons(true, tpEnv)
		} else {
			return alCons(nil, nil)
		}
	}
}

// Materializes the ordered list of inferred type arguments once unification has bound every type parameter.
func xalResolveTargsFromMap(tps any, tpEnv any, acc any) any {
	if (tps == nil) {
		return alCons(true, reverse(acc))
	} else if (!(alHas(tpEnv, alHead(tps)))) {
		return alCons(nil, nil)
	} else {
		return xalResolveTargsFromMap(alTail(tps), tpEnv, alCons(alGet(tpEnv, alHead(tps)), acc))
	}
}

// Type-checks constructor arguments while unifying polymorphic type parameters left-to-right for typed emission
// (an unvalidated argument unifies by its shape; generic payloads are read back as unvalidated).
func xalTypedInferCtorArgs(args any, ftypes any, tps any, tpEnv any, vt any, tsigs any, tenv any, astrs any) any {
	if ((args == nil) && (ftypes == nil)) {
		return alCons(true, alCons(tpEnv, reverse(astrs)))
	} else if ((args == nil) || (ftypes == nil)) {
		return alCons(nil, nil)
	} else {
		ft := alHead(ftypes)
		ref := func() any { if alTruthy(xalT14RefTypeP(ft)) { return xalT14RefKind(ft, tpEnv, xalTenvSmap(tenv), xalTenvDmap(tenv)) }; return nil }()
		ek := func() any { if (symbolp(ft) && alTruthy(member(ft, tps)) && alHas(tpEnv, ft)) { return alGet(tpEnv, ft) }; return nil }()
		ar := xalTypedExpr(alHead(args), vt, tsigs, tenv, nil, ek)
		if (ar == nil) {
			return alCons(nil, nil)
		} else {
			return xalLetOkOr(
				xalFailCons,
				(ur(xalUnifyTypeTerm(ft, xalStripUtd(alHead(ar)), tps, tpEnv, xalTenvSmap(tenv), xalTenvDmap(tenv))))(),
				xalTypedInferCtorArgs(
					alTail(args),
					alTail(ftypes),
					tps,
					ur,
					vt,
					tsigs,
					tenv,
					alCons(xalT14Pack(ref, alTail(ar)), astrs),
				),
			)
		}
	}
}

// Type-checks constructor arguments inside contract terms while unifying generic type parameters (by shape).
func xalContractInferCtorArgs(args any, ftypes any, tps any, tpEnv any, vt any, tsigs any, tenv any, astrs any) any {
	if ((args == nil) && (ftypes == nil)) {
		return alCons(true, alCons(tpEnv, reverse(astrs)))
	} else if ((args == nil) || (ftypes == nil)) {
		return alCons(nil, nil)
	} else {
		ft := alHead(ftypes)
		ref := func() any { if alTruthy(xalT14RefTypeP(ft)) { return xalT14RefKind(ft, tpEnv, xalTenvSmap(tenv), xalTenvDmap(tenv)) }; return nil }()
		ek := func() any { if (symbolp(ft) && alTruthy(member(ft, tps)) && alHas(tpEnv, ft)) { return alGet(tpEnv, ft) }; return nil }()
		ar := xalContractTerm(alHead(args), vt, tsigs, tenv, ek)
		if (ar == nil) {
			return alCons(nil, nil)
		} else {
			return xalLetOkOr(
				xalFailCons,
				(ur(xalUnifyTypeTerm(ft, xalStripUtd(alHead(ar)), tps, tpEnv, xalTenvSmap(tenv), xalTenvDmap(tenv))))(),
				xalContractInferCtorArgs(
					alTail(args),
					alTail(ftypes),
					tps,
					ur,
					vt,
					tsigs,
					tenv,
					alCons(xalT14Pack(ref, alTail(ar)), astrs),
				),
			)
		}
	}
}

// PROOF-1: the runtime never checks `bool` guards, so a bool-typed input (param, struct field,
// data payload, list element) can hold ANY value; only its truthiness is meaningful.  Such values
// get kind 'tbool (modelled as the Lean Bool "is truthy").  'tbool is accepted ONLY where a truth
// test happens (if/cond/guard tests, and/or/not operands, contract props).  Every other use
// (eq/equal, return, t/nil match patterns, stored results) fails the kind checks, i.e. fails closed.
// Taints untrusted stored/input `bool` kinds into `'tbool` because the runtime does not enforce boolean tags.
func xalTaintKind(k any) any {
	if alEq(k, alSym("bool")) {
		return alSym("tbool")
	} else {
		return k
	}
}

// True for an unvalidated (utd . K) kind.
func xalUtdP(k any) any {
	return alAnd(pairp(k), func() any { return xalnTagP(k, alSym("utd")) })
}

// Strip a top-level unvalidated wrapper.
func xalStripUtd(k any) any {
	if alTruthy(xalUtdP(k)) {
		return alTail(k)
	} else {
		return k
	}
}

// Kind of a value read from an unchecked position (`bool` keeps the truthiness-only 'tbool taint).
func xalUtdKind(k any) any {
	if (alEq(k, alSym("bool")) || alEq(k, alSym("tbool"))) {
		return alSym("tbool")
	} else if ((k == nil) || alEq(k, alSym("aval")) || alTruthy(xalUtdP(k))) {
		return k
	} else {
		return alCons(alSym("utd"), k)
	}
}

// True for an unvalidated int.
func xalUtdIntP(k any) any {
	return alAnd(xalUtdP(k), func() any { return alEq(alTail(k), alSym("int")) })
}

// May a value of kind `actual` flow where `expected` is required at a re-validating boundary? Exact kinds, an
// unvalidated value of the expected (non-bool) kind, a truthiness-only bool where the receiver re-taints it, or a
// closed symbol union into a closed symbol union, whose membership the receiver proves (xal-t12-symset-flow-ok-p).
func xalKindBoundaryOkP(actual any, expected any, allowTbool any) any {
	return alOr(
		alEqual(actual, expected),
		func() any {
			return alOr(
				alAnd(
					xalUtdP(actual),
					func() any {
						return (alEqual(alTail(actual), expected) && (!(alEq(expected, alSym("bool")))))
					},
				),
				func() any {
					return alOr(
						alAnd(
							allowTbool,
							func() any {
								return (alEq(actual, alSym("tbool")) && alEq(expected, alSym("bool")))
							},
						),
						func() any {
							return alOr(
								xalT12SymsetFlowOkP(xalStripUtd(actual), expected),
								func() any {
									return xalT18KindFlowOkP(xalStripUtd(actual), expected)
								},
							)
						},
					)
				},
			)
		},
	)
}

// Join of two branch kinds at a control-flow merge: equal kinds, K with (utd . K) -> (utd . K), the union of two
// closed symbol unions; nil otherwise.
func xalKindJoin(a any, b any) any {
	if alEqual(a, b) {
		return a
	} else if (alTruthy(xalUtdP(a)) && alEqual(alTail(a), b)) {
		return a
	} else if (alTruthy(xalUtdP(b)) && alEqual(alTail(b), a)) {
		return b
	} else if (alTruthy(xalT12SymsetKindP(a)) && alTruthy(xalT12SymsetKindP(b))) {
		return xalT12SymsetJoin(a, b)
	} else if alTruthy(xalT18KindFlowOkP(a, b)) {
		return a
	} else {
		return nil
	}
}

// Are two operand kinds admissible for an int arithmetic op or comparison? Both validated ints, or exactly one
// unvalidated (non-fx only): the runtime raises "Expected integer" on a mixed int/float or non-number operand.
func xalIntOperandPairOkP(ka any, kb any, isFx any) any {
	return alOr(
		(alEq(ka, alSym("int")) && alEq(kb, alSym("int"))),
		func() any {
			return alAnd(
				(!alTruthy(isFx)),
				func() any {
					return alOr(
						alAnd(alEq(ka, alSym("int")), func() any { return xalUtdIntP(kb) }),
						func() any {
							return alAnd(xalUtdIntP(ka), func() any { return alEq(kb, alSym("int")) })
						},
					)
				},
			)
		},
	)
}

// Result kind of a non-fx int arithmetic op over operand kinds: a validated int when any operand is validated
// (mixed int/float operands trap), else an unvalidated int (float + float does not trap).
func xalIntArithKind(ks any) any {
	if (member(alSym("int"), ks) == nil) {
		return alCons(alSym("utd"), alSym("int"))
	} else {
		return alSym("int")
	}
}

// Left fold of the model-dependent aUtdInt over translated operands (runtime evaluation order).
func xalUtdArithFold(aop any, items any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		return xalUtdArithFold(
			aop,
			alTail(items),
			alCat("(aUtdInt ", xalLeanStr(aop), " ", acc, " ", alHead(items), ")"),
		)
	}
}

// Lean term of an int arithmetic op over translated operands `rs` of kinds `ks`: exact Int arithmetic when any
// operand is a validated int (a non-int operand traps there), else (F1) the model-dependent aUtdInt fold, since float op float
// does not trap and an exact identity such as v - v = 0 would let a literal pattern or a proof see a wrong value.
func xalIntArithTerm(aop any, ks any, rs any) any {
	if alTruthy(xalUtdP(xalIntArithKind(ks))) {
		return xalUtdArithFold(aop, alTail(rs), alHead(rs))
	} else if (alEqual(aop, "Int.fdiv") || alEqual(aop, "Int.fmod")) {
		return alCat("(", aop, " ", nth(0, rs), " ", nth(1, rs), ")")
	} else {
		return xalFoldInfix(aop, alTail(rs), alHead(rs))
	}
}

// Checks whether a typed expression result carries either a trusted `'bool` or truthiness-only `'tbool` kind.
func xalBoolishP(r any) any {
	return alAnd(
		(!(r == nil)),
		func() any {
			return alOr(xalnTagP(r, alSym("bool")), func() any { return xalnTagP(r, alSym("tbool")) })
		},
	)
}

// Lists operators and typed user functions guaranteed to return canonical runtime booleans (`t`/`nil`).
func xalRealBoolHeadP(hd any, tsigs any) any {
	return (((!(tsigs == nil)) && alHas(tsigs, hd)) ||
		(!(member(
			hd,
			[]any{
				alSym("eq"),
				alSym("equal"),
				alSym("not"),
				alSym("null"),
				alSym("pairp"),
				alSym("has"),
				alSym("map-has"),
				alSym("and"),
				alSym("or"),
				alSym("if"),
				alSym("cond"),
				alSym("case"),
				alSym("match"),
				alSym("progn"),
				alSym("with-arena"),
				alSym("let"),
				alSym("par-let"),
				alSym("let*"),
				alSym("->>"),
				alSym("<"),
				alSym("<="),
				alSym(">"),
				alSym(">="),
				alSym("="),
				alSym("fx<"),
				alSym("fx<="),
				alSym("fx>"),
				alSym("fx>="),
				alSym("fx="),
			},
		) == nil)))
}

// A bool-kind result of a call is only trusted (t/nil) for comparison/predicate/control forms and
// calls to typed user functions; any other producer (accessor, list/vec getter, ...) is arbitrary.
func xalTaintResult(expr any, tsigs any, r any) any {
	if ((!(r == nil)) &&
		alEq(alHead(r), alSym("bool")) &&
		pairp(expr) &&
		symbolp(alHead(expr)) &&
		(!(alTruthy(xalRealBoolHeadP(alHead(expr), tsigs))))) {
		return alCons(alSym("tbool"), alTail(r))
	} else {
		return r
	}
}

// Tests whether every operand kind in a list is a trusted canonical `'bool` rather than `'tbool`.
func xalKindsAllRealP(ks any) any {
	if (ks == nil) {
		return true
	} else if alEq(alHead(ks), alSym("bool")) {
		return xalKindsAllRealP(alTail(ks))
	} else {
		return nil
	}
}

// Returns the last element of a non-empty list of operand kinds (used for `and` result typing).
func xalLastKind(ks any) any {
	if (alTail(ks) == nil) {
		return alHead(ks)
	} else {
		return xalLastKind(alTail(ks))
	}
}

// and/or VALUE kind: (and ..) yields nil or its LAST operand; (or ..) yields its first truthy operand.
func xalAndorKind(hd any, ks any) any {
	if (ks == nil) {
		return alSym("bool")
	} else if alEq(hd, alSym("and")) {
		return xalLastKind(ks)
	} else if alTruthy(xalKindsAllRealP(ks)) {
		return alSym("bool")
	} else {
		return alSym("tbool")
	}
}

// Translates operands of `and`/`or` in typed mode, requiring every operand to be `'bool` or `'tbool`.
func xalTypedBoolOperands(args any, vt any, tsigs any, tenv any, ks any, ss any) any {
	if (args == nil) {
		return alCons(true, []any{reverse(ks), reverse(ss)})
	} else {
		r := xalTypedExpr(alHead(args), vt, tsigs, tenv, nil, alSym("bool"))
		if alTruthy(xalBoolishP(r)) {
			return xalTypedBoolOperands(
				alTail(args),
				vt,
				tsigs,
				tenv,
				alCons(alHead(r), ks),
				alCons(alTail(r), ss),
			)
		} else {
			return alCons(nil, nil)
		}
	}
}

// Validates that every operand of a contract-level `and`/`or` is `'bool` or `'tbool`.
func xalContractBoolOperands(args any, vt any, tsigs any, tenv any, ks any) any {
	if (args == nil) {
		return alCons(true, reverse(ks))
	} else {
		r := xalContractTerm(alHead(args), vt, tsigs, tenv, alSym("bool"))
		if alTruthy(xalBoolishP(r)) {
			return xalContractBoolOperands(alTail(args), vt, tsigs, tenv, alCons(alHead(r), ks))
		} else {
			return alCons(nil, nil)
		}
	}
}

// Seeds the typed companion's value tracker with parameter kinds (tainting `bool` -> `tbool`), marking a
// 61-bit fixnum fact only for `i64`/`fixnum` parameters: an exact `int` parameter may hold a bigint, so it
// is marked exact-int instead and never gains a wrap/trap assumption.
func xalTypedBindVars(params any, kinds any, ptypes any, vt any, allowBig any) any {
	if ((params == nil) || (kinds == nil)) {
		return vt
	} else {
		p := alHead(params)
		pt := alListHeadOr(ptypes, nil)
		k := xalTaintKind(alHead(kinds))
		vt1 := alPut(vt, p, k)
		vt2 := func() any {
			if (alEq(k, alSym("int")) && alTruthy(xalIntExactTypeP(pt))) {
				return xalVtMarkExactInt(vt1, p)
			} else if (alEq(k, alSym("int")) && (allowBig == nil) && (!alTruthy(xalIntExactTypeP(pt)))) {
				return xalVtMarkFix(vt1, p)
			} else {
				return vt1
			}
		}()
		return xalTypedBindVars(
			alTail(params),
			alTail(kinds),
			func() any { if pairp(ptypes) { return alTail(ptypes) }; return nil }(),
			vt2,
			allowBig,
		)
	}
}

// Formats typed companion parameters as Lean `(__xal_var_x : LeanType)` binders.
func xalFmtTypedParamsLoop(params any, kinds any, acc any) any {
	if (params == nil) {
		return xalJoin(reverse(acc), " ")
	} else {
		tstr := xalKindLeanType(alHead(kinds))
		return xalFmtTypedParamsLoop(
			alTail(params),
			alTail(kinds),
			alCons(alCat("(", xalLeanVar(alHead(params)), " : ", tstr, ")"), acc),
		)
	}
}

// Maps integer arithmetic operators to Lean infix symbols or `Int.fdiv`/`Int.fmod` helpers.
func xalTypedArithOp(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("+"):
		return "+"
	case alSym("-"):
		return "-"
	case alSym("*"):
		return "*"
	case alSym("/"):
		return "Int.fdiv"
	case alSym("mod"):
		return "Int.fmod"
	default:
		return nil
	}
}

// Maps numeric and fixnum comparison operators to Lean comparison operators.
func xalTypedCmpOp(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("<"):
		return "<"
	case alSym("fx<"):
		return "<"
	case alSym("<="):
		return "<="
	case alSym("fx<="):
		return "<="
	case alSym(">"):
		return ">"
	case alSym("fx>"):
		return ">"
	case alSym(">="):
		return ">="
	case alSym("fx>="):
		return ">="
	case alSym("="):
		return "="
	case alSym("fx="):
		return "="
	default:
		return nil
	}
}

// Translates a list of expressions in typed mode, optionally enforcing a uniform expected kind.
func xalTypedExprList(args any, vt any, tsigs any, tenv any, expectedK any, acc any) any {
	if (args == nil) {
		return alCons(true, reverse(acc))
	} else {
		r := xalTypedExpr(alHead(args), vt, tsigs, tenv, nil, expectedK)
		if ((r == nil) || ((!(expectedK == nil)) && (!(alEqual(alHead(r), expectedK))))) {
			return alCons(nil, nil)
		} else {
			return xalTypedExprList(alTail(args), vt, tsigs, tenv, expectedK, alCons(alTail(r), acc))
		}
	}
}

// Translates int-operator operands in typed mode: each must be an int or an unvalidated int (the result kind is
// xal-int-arith-kind of the returned kinds) -> (cons t (cons kinds lean-strs)) | (cons nil nil).
func xalIntArgsTyped(args any, vt any, tsigs any, tenv any, ks any, ss any) any {
	if (args == nil) {
		return alCons(true, alCons(reverse(ks), reverse(ss)))
	} else {
		r := xalTypedExpr(alHead(args), vt, tsigs, tenv, nil, alSym("int"))
		if ((r == nil) || (!(alEq(alHead(r), alSym("int")) || alTruthy(xalUtdIntP(alHead(r)))))) {
			return alCons(nil, nil)
		} else {
			return xalIntArgsTyped(alTail(args), vt, tsigs, tenv, alCons(alHead(r), ks), alCons(alTail(r), ss))
		}
	}
}

// Translates call arguments against a typed callee's parameter kinds: exact kinds, or an unvalidated value the
// callee's entry guard (or a constructor's field check) re-validates (xal-kind-boundary-ok-p).
func xalTypedCallArgs(args any, paramKinds any, vt any, tsigs any, tenv any, acc any) any {
	if ((args == nil) && (paramKinds == nil)) {
		return alCons(true, reverse(acc))
	} else if ((args == nil) || (paramKinds == nil)) {
		return alCons(nil, nil)
	} else {
		storage := alHead(paramKinds)
		base := xalT14ValueKind(storage)
		r := xalTypedExpr(alHead(args), vt, tsigs, tenv, nil, base)
		if ((r == nil) || (!(alTruthy(xalKindBoundaryOkP(alHead(r), base, true))))) {
			return alCons(nil, nil)
		} else {
			return xalTypedCallArgs(
				alTail(args),
				alTail(paramKinds),
				vt,
				tsigs,
				tenv,
				alCons(xalT14Pack(storage, alTail(r)), acc),
			)
		}
	}
}

// Collects the set of symbols bound by a parallel `let` header so aliases do not capture shadowed names.
func xalCollectLetBoundSet(binds any, acc any) any {
	if (binds == nil) {
		return acc
	} else {
		b := alHead(binds)
		if (pairp(b) && (xalProperListLen(b) == 2)) {
			vs := func() any {
				if symbolp(alHead(b)) {
					return alHead(b)
				} else if (pairp(alHead(b)) && symbolp(alHead(alHead(b)))) {
					return alHead(alHead(b))
				} else {
					return nil
				}
			}()
			return xalCollectLetBoundSet(
				alTail(binds),
				func() any { if (vs == nil) { return acc }; return alPut(acc, vs, true) }(),
			)
		} else {
			return xalCollectLetBoundSet(alTail(binds), acc)
		}
	}
}

// Extracts a parallel list of packed-vector exact lengths (`nil` or `N`) from a parameter type list.
// local
func xalParamVlensList(ptypes any, acc any) any {
	if (ptypes == nil) {
		return reverse(acc)
	} else {
		return xalParamVlensList(alTail(ptypes), alCons(xalPackedVecTypeLen(alHead(ptypes)), acc))
	}
}

// Collects `(param . N)` pairs for parameters annotated with length-indexed packed numeric vectors.
// local
func xalVlenParamFacts(params any, ptypes any, acc any) any {
	if ((params == nil) || (ptypes == nil)) {
		return reverse(acc)
	} else {
		vl := xalPackedVecTypeLen(alHead(ptypes))
		return xalVlenParamFacts(
			alTail(params),
			alTail(ptypes),
			func() any { if (vl == nil) { return acc }; return alCons(alCons(alHead(params), vl), acc) }(),
		)
	}
}

// Seeds exact vector lengths for length-indexed packed-vector parameters into `vt`.
// local
func xalVtMarkVlenParams(vfacts any, vt any) any {
	if (vfacts == nil) {
		return vt
	} else {
		return xalVtMarkVlenParams(
			alTail(vfacts),
			xalVtMarkVlenExact(vt, alHead(alHead(vfacts)), alTail(alHead(vfacts))),
		)
	}
}

// Emits auto-discharged `(_h_vlenN : x.length = K := by ...)` binders on `_typed` definitions.
// local
func xalVlenTypedBinders(vfacts any, idx any, acc any) any {
	if (vfacts == nil) {
		return reverse(acc)
	} else {
		vf := alHead(vfacts)
		lv := xalLeanVar(alHead(vf))
		nstr := alStr(alTail(vf))
		return xalVlenTypedBinders(
			alTail(vfacts),
			alWrap((idx + 1)),
			alCons(alCat("(_h_vlen", alStr(idx), " : ", lv, ".length = ", nstr, " := by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega) | (simp_all [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega))"), acc),
		)
	}
}

// Emits `(_h_vlenN : x.length = K)` hypothesis binders on `_spec` theorems.
// local
func xalVlenSpecBinders(vfacts any, idx any, acc any) any {
	if (vfacts == nil) {
		return reverse(acc)
	} else {
		vf := alHead(vfacts)
		lv := xalLeanVar(alHead(vf))
		nstr := alStr(alTail(vf))
		return xalVlenSpecBinders(
			alTail(vfacts),
			alWrap((idx + 1)),
			alCons(alCat("(_h_vlen", alStr(idx), " : ", lv, ".length = ", nstr, ")"), acc),
		)
	}
}

// Generates ordered `_h_vlen0`, `_h_vlen1`, ... hypothesis names passed from `_spec` to `_typed`.
// local
func xalVlenArgNames(vfacts any, idx any, acc any) any {
	if (vfacts == nil) {
		return reverse(acc)
	} else {
		return xalVlenArgNames(alTail(vfacts), alWrap((idx + 1)), alCons(alCat("_h_vlen", alStr(idx)), acc))
	}
}

// Threads `let`/`let*` exact vector-length facts across bindings for return-length verification.
// local
func xalExactVlenLetBinds(binds any, vt any, vtCur any, tsigs any, seqP any, boundSet any) any {
	if (binds == nil) {
		return vtCur
	} else {
		b := alHead(binds)
		lp := func() any { if (pairp(b) && (xalProperListLen(b) == 2)) { return xalLetLhsParts(alHead(b)) }; return nil }()
		if (lp == nil) {
			return vtCur
		} else {
			vsym := alAt(lp, 0)
			rhs := alHead(alTail(b))
			evVt := func() any { if alTruthy(seqP) { return vtCur }; return vt }()
			vt1 := xalVtClearNz(vtCur, vsym)
			vt2 := xalVtBindI64vecInfoIn(vt1, vsym, rhs, evVt, boundSet)
			ex := xalExprExactVecLen(rhs, evVt, tsigs)
			vt3 := func() any { if (ex == nil) { return vt2 }; return xalVtMarkVlenExact(vt2, vsym, ex) }()
			return xalExactVlenLetBinds(alTail(binds), vt, vt3, tsigs, seqP, boundSet)
		}
	}
}

// Returns the statically verified exact length of a packed-vector expression, or nil if unknown.
// local
func xalExprExactVecLen(expr any, vt any, tsigs any) any {
	if symbolp(expr) {
		return alTail(xalVecKnownLenRange(expr, vt))
	} else if (pairp(expr) && alTruthy(xalProperListP(expr)) && symbolp(alHead(expr))) {
		hd := alHead(expr)
		args := alTail(expr)
		alen := xalProperListLen(args)
		if (((alen == 2) && (!(xalVecMakeMax(hd) == nil))) ||
			((alen == 1) && (!(xalVecFromListMax(hd) == nil)))) {
			return alTail(xalVecKnownLenRange(expr, vt))
		} else if (((alEq(hd, alSym("i64-vec-set")) ||
					alEq(hd, alSym("i32-vec-set")) ||
					alEq(hd, alSym("u8-vec-set")) ||
					alEq(hd, alSym("f32-vec-set"))) &&
				(alen == 3)) ||
			(alEq(hd, alSym("f32-vec-scale")) && (alen == 2))) {
			return xalExprExactVecLen(alHead(args), vt, tsigs)
		} else if ((alEq(hd, alSym("i32-vec-add")) || alEq(hd, alSym("f32-vec-add"))) && (alen == 2)) {
			la := xalExprExactVecLen(nth(0, args), vt, tsigs)
			lb := xalExprExactVecLen(nth(1, args), vt, tsigs)
			if ((!(la == nil)) && (!(lb == nil)) && (la == lb)) {
				return la
			} else {
				return nil
			}
		} else if alTruthy(xalT21cVecxOpP(hd)) {
			return xalT21cExactVecLen(hd, args, vt, tsigs)
		} else if (alEq(hd, alSym("progn")) || alEq(hd, alSym("with-arena"))) {
			return xalPrognExactVecLen(args, vt, tsigs)
		} else if (alEq(hd, alSym("if")) && (alen == 3)) {
			condE := nth(0, args)
			lt := xalExprExactVecLen(nth(1, args), xalVtAddNzFromPred(condE, vt), tsigs)
			lf := xalExprExactVecLen(nth(2, args), xalVtAddNzFromPred([]any{alSym("not"), condE}, vt), tsigs)
			if ((!(lt == nil)) && (!(lf == nil)) && (lt == lf)) {
				return lt
			} else {
				return nil
			}
		} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("par-let")) || alEq(hd, alSym("let*"))) &&
			(alen >= 2) &&
			alTruthy(xalProperListP(alHead(args)))) {
			seqP := alEq(hd, alSym("let*"))
			bset := func() any { if alTruthy(seqP) { return nil }; return xalCollectLetBoundSet(alHead(args), map[any]any{}) }()
			vt2 := xalExactVlenLetBinds(alHead(args), vt, vt, tsigs, seqP, bset)
			return xalPrognExactVecLen(alTail(args), vt2, tsigs)
		} else if ((!(tsigs == nil)) && alHas(tsigs, hd)) {
			sig := alGet(tsigs, hd)
			rvl := alAt(sig, 3)
			pvlens := alAt(sig, 2)
			if ((!(rvl == nil)) && alTruthy(xalCallVlensOkP(args, pvlens, vt, tsigs))) {
				return rvl
			} else {
				return nil
			}
		} else if alHas(xalVtGetMapK(vt, 14), hd) {
			ent := alGet(xalVtGetMapK(vt, 14), hd)
			rvl := alHead(ent)
			pvlens := alTail(ent)
			if ((!(rvl == nil)) && alTruthy(xalCallVlensOkP(args, pvlens, vt, tsigs))) {
				return rvl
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

// Returns the statically verified exact length of the final expression in a `progn` body, or nil.
// local
func xalPrognExactVecLen(exprs any, vt any, tsigs any) any {
	if (exprs == nil) {
		return nil
	} else if (alTail(exprs) == nil) {
		return xalExprExactVecLen(alHead(exprs), vt, tsigs)
	} else {
		return xalPrognExactVecLen(alTail(exprs), vt, tsigs)
	}
}

// Verifies that every call argument for a length-indexed callee parameter has the exact required length.
// local
func xalCallVlensOkP(args any, pvlens any, vt any, tsigs any) any {
	if ((args == nil) && (pvlens == nil)) {
		return true
	} else if ((args == nil) || (pvlens == nil)) {
		return nil
	} else if (alHead(pvlens) == nil) {
		return xalCallVlensOkP(alTail(args), alTail(pvlens), vt, tsigs)
	} else if alEqual(xalExprExactVecLen(alHead(args), vt, tsigs), alHead(pvlens)) {
		return xalCallVlensOkP(alTail(args), alTail(pvlens), vt, tsigs)
	} else {
		return nil
	}
}

// Type-checks and translates `let`/`let*` bindings while propagating fix61, vector-length, and interval facts.
func xalTypedLetBindsIn(binds any, vt any, tsigs any, tenv any, seqP any, boundSet any, pnames any, vstrs any, vtCur any) any {
	if (binds == nil) {
		return alCons(true, []any{reverse(pnames), reverse(vstrs), vtCur})
	} else {
		b := alHead(binds)
		lp := func() any { if (pairp(b) && (xalProperListLen(b) == 2)) { return xalLetLhsParts(alHead(b)) }; return nil }()
		if (!(lp == nil)) {
			vsym := alAt(lp, 0)
			hasTy := alAt(lp, 1)
			vty := alAt(lp, 2)
			reqVl := func() any { if alTruthy(hasTy) { return xalPackedVecTypeLen(vty) }; return nil }()
			ek := func() any { if (hasTy == nil) { return nil }; return xalTypeKind(vty, xalTenvSmap(tenv), xalTenvDmap(tenv)) }()
			if (alTruthy(hasTy) && (ek == nil)) {
				return alCons(nil, nil)
			} else {
				evVt := func() any { if alTruthy(seqP) { return vtCur }; return vt }()
				r := xalTypedExpr(alHead(alTail(b)), evVt, tsigs, tenv, nil, ek)
				rhsVl := xalExprExactVecLen(alHead(alTail(b)), evVt, tsigs)
				if ((r == nil) ||
					((!(ek == nil)) && (!(alEqual(alHead(r), ek)))) ||
					((!(reqVl == nil)) && (!(alEqual(rhsVl, reqVl))))) {
					return alCons(nil, nil)
				} else {
					vt1 := xalVtPutVar(vtCur, vsym, alHead(r))
					vt1x := func() any { if (alTruthy(hasTy) && alTruthy(xalIntExactTypeP(vty))) { return xalVtMarkExactInt(vt1, vsym) }; return vt1 }()
					vt2a := func() any { if (alTruthy(xalnTagP(r, alSym("int"))) && alTruthy(xalFix61ExprP(alHead(alTail(b)), evVt))) { return xalVtMarkFix(vt1x, vsym) }; return vt1x }()
					vt2b := xalVtBindI64vecInfoIn(vt2a, vsym, alHead(alTail(b)), evVt, boundSet)
					vt2 := func() any { if (rhsVl == nil) { return vt2b }; return xalVtMarkVlenExact(vt2b, vsym, rhsVl) }()
					return xalTypedLetBindsIn(
						alTail(binds),
						vt,
						tsigs,
						tenv,
						seqP,
						boundSet,
						alCons(xalLeanVar(vsym), pnames),
						alCons(alTail(r), vstrs),
						vt2,
					)
				}
			}
		} else {
			return alCons(nil, nil)
		}
	}
}

// Wrapper around `xal-typed-let-binds-in` computing the parallel bound-name set when not sequential.
func xalTypedLetBinds(binds any, vt any, tsigs any, tenv any, seqP any, pnames any, vstrs any, vtCur any) any {
	boundSet := func() any { if alTruthy(seqP) { return nil }; return xalCollectLetBoundSet(binds, map[any]any{}) }()
	return xalTypedLetBindsIn(binds, vt, tsigs, tenv, seqP, boundSet, pnames, vstrs, vtCur)
}

// Emits sequential typed `let*` bindings as nested Lean `let` expressions.
func xalTypedLetStarEmit(pnames any, vstrs any, bstr any) any {
	if (pnames == nil) {
		return bstr
	} else {
		return alCat("(let ", alHead(pnames), " := ", alHead(vstrs), "; ", xalTypedLetStarEmit(alTail(pnames), alTail(vstrs), bstr), ")")
	}
}

// Emits sequential typed `progn` expressions, discarding intermediate values with `let _ := ...;`.
func xalTypedProgn(exprs any, vt any, tsigs any, tenv any, expectedK any) any {
	if (exprs == nil) {
		return nil
	} else if (alTail(exprs) == nil) {
		return xalTypedExpr(alHead(exprs), vt, tsigs, tenv, nil, expectedK)
	} else {
		r1 := xalTypedExpr(alHead(exprs), vt, tsigs, tenv, nil, nil)
		r2 := xalTypedProgn(alTail(exprs), vt, tsigs, tenv, expectedK)
		if ((r1 == nil) || (r2 == nil)) {
			return nil
		} else {
			return alCons(alHead(r2), alCat("(let _ := ", alTail(r1), "; ", alTail(r2), ")"))
		}
	}
}

// Recognizes an unshadowed `t` branch in typed `cond` as the unconditional fallback.
func xalTypedCondDefaultP(test any, vt any, tenv any) any {
	return (alEq(test, true) && (!(alHas(vt, test))))
}

// Translates typed `cond` into Lean dependent `if _h : ...` chains while propagating branch refinements.
func xalTypedCond(clauses any, vt any, tsigs any, tenv any, expectedK any) any {
	if (clauses == nil) {
		if ((!(expectedK == nil)) && alTruthy(xalListKindP(expectedK))) {
			return alCons(expectedK, alCat("([] : ", xalKindLeanType(expectedK), ")"))
		} else if alEq(expectedK, alSym("bool")) {
			return alCons(alSym("bool"), "false")
		} else {
			return nil
		}
	} else {
		cl := alHead(clauses)
		if (!(pairp(cl) && alTruthy(xalProperListP(cl)))) {
			return nil
		} else {
			test := alHead(cl)
			body := alTail(cl)
			isDefault := xalTypedCondDefaultP(test, vt, tenv)
			vtThen := func() any { if alTruthy(isDefault) { return vt }; return xalVtAddNzFromPred(test, vt) }()
			rb0 := func() any {
				if ((body == nil) && alTruthy(isDefault)) {
					if ((expectedK == nil) || alEq(expectedK, alSym("bool"))) {
						return alCons(alSym("bool"), "true")
					} else {
						return nil
					}
				} else if (body == nil) {
					return xalTypedExpr(test, vt, tsigs, tenv, nil, expectedK)
				} else {
					return xalTypedProgn(body, vtThen, tsigs, tenv, expectedK)
				}
			}()
			if alTruthy(isDefault) {
				return rb0
			} else {
				rc := xalTypedExpr(test, vt, tsigs, tenv, true, alSym("bool"))
				vtElse := xalVtAddNzFromPred([]any{alSym("not"), test}, vt)
				expRest := func() any {
					if (!(expectedK == nil)) {
						return expectedK
					} else if (rb0 == nil) {
						return nil
					} else {
						return alHead(rb0)
					}
				}()
				rr := xalTypedCond(alTail(clauses), vtElse, tsigs, tenv, expRest)
				rb := func() any { if ((rb0 == nil) && (!(rr == nil)) && (expectedK == nil)) { return func() any { if (body == nil) { return xalTypedExpr(test, vt, tsigs, tenv, nil, alHead(rr)) }; return xalTypedProgn(body, vtThen, tsigs, tenv, alHead(rr)) }() }; return rb0 }()
				if ((!(rc == nil)) &&
					alTruthy(xalBoolishP(rc)) &&
					(!(rb == nil)) &&
					(!(rr == nil)) &&
					(!(xalKindJoin(alHead(rb), alHead(rr)) == nil))) {
					return alCons(xalKindJoin(alHead(rb), alHead(rr)), alCat("(if _h : ", alTail(rc), " then ", alTail(rb), " else ", alTail(rr), ")"))
				} else {
					return nil
				}
			}
		}
	}
}

// Translates one typed `case` datum literal against validated scalar scrutinee kind `sk` (`'int`, `'str`, or `'bool`).
func xalTypedCaseOneKey(k any, svar any, sk any) any {
	if (alTruthy(xalT12SymishP(sk)) && alTruthy(xalT12SymOkP(k))) {
		return alCat("(", svar, " = (AVal.sym ", xalLeanStr(alStr(k)), "))")
	} else if (alEq(sk, alSym("int")) && numberp(k) && alTruthy(xalSafeConstForCmp(k, nil))) {
		return alCat("(", svar, " = ", func() any { if (k < 0) { return alCat("(", alStr(k), " : Int)") }; return alCat("(", alStr(k), " : Int)") }(), ")")
	} else if (alEq(sk, alSym("str")) && stringp(k)) {
		return alCat("(", svar, " = ", xalLeanBytes(k), ")")
	} else if (alEq(sk, alSym("bool")) && ((k == nil) || alEq(k, true))) {
		return alCat("(", svar, " = ", func() any { if (k == nil) { return "false" }; return "true" }(), ")")
	} else {
		return nil
	}
}

// Builds a Lean `∨`-disjunction matching `svar` against every datum in `ks` (or nil on type mismatch).
func xalTypedCaseKeysCond(ks any, svar any, sk any, acc any) any {
	if (ks == nil) {
		xs := reverse(acc)
		if (xs == nil) {
			return nil
		} else {
			return xalFoldInfix("∨", alTail(xs), alHead(xs))
		}
	} else {
		c := xalTypedCaseOneKey(alHead(ks), svar, sk)
		if (c == nil) {
			return nil
		} else {
			return xalTypedCaseKeysCond(alTail(ks), svar, sk, alCons(c, acc))
		}
	}
}

// Translates typed `case` clauses sequentially into Lean dependent `if _h : ...` chains with int refinements.
func xalTypedCaseClauses(clauses any, svar any, sref any, sk any, vt any, tsigs any, tenv any, expectedK any) any {
	if (clauses == nil) {
		if ((!(expectedK == nil)) && alTruthy(xalListKindP(expectedK))) {
			return alCons(expectedK, alCat("([] : ", xalKindLeanType(expectedK), ")"))
		} else if alEq(expectedK, alSym("bool")) {
			return alCons(alSym("bool"), "false")
		} else {
			return nil
		}
	} else {
		cl := alHead(clauses)
		keys := alHead(cl)
		body := alTail(cl)
		if (alEq(keys, alSym("else")) || alEq(keys, true)) {
			return xalTypedProgn(body, vt, tsigs, tenv, expectedK)
		} else if (keys == nil) {
			return xalTypedCaseClauses(alTail(clauses), svar, sref, sk, vt, tsigs, tenv, expectedK)
		} else {
			klist := func() any { if (pairp(keys) && alTruthy(xalProperListP(keys))) { return keys }; return []any{keys} }()
			cstr := xalTypedCaseKeysCond(klist, svar, sk, nil)
			if (cstr == nil) {
				return nil
			} else {
				singleInt := (alEq(sk, alSym("int")) && symbolp(sref) && (alTail(klist) == nil) && numberp(alHead(klist)))
				vtThen := func() any { if alTruthy(singleInt) { return xalVtAddNzFromPred([]any{alSym("="), sref, alHead(klist)}, vt) }; return vt }()
				vtElse := func() any { if alTruthy(singleInt) { return xalVtAddNzFromPred([]any{alSym("not"), []any{alSym("="), sref, alHead(klist)}}, vt) }; return vt }()
				rb0 := xalTypedProgn(body, vtThen, tsigs, tenv, expectedK)
				expRest := func() any {
					if (!(expectedK == nil)) {
						return expectedK
					} else if (rb0 == nil) {
						return nil
					} else {
						return alHead(rb0)
					}
				}()
				rr := xalTypedCaseClauses(alTail(clauses), svar, sref, sk, vtElse, tsigs, tenv, expRest)
				rb := func() any { if ((rb0 == nil) && (!(rr == nil)) && (expectedK == nil)) { return xalTypedProgn(body, vtThen, tsigs, tenv, alHead(rr)) }; return rb0 }()
				if ((!(rb == nil)) && (!(rr == nil)) && (!(xalKindJoin(alHead(rb), alHead(rr)) == nil))) {
					return alCons(xalKindJoin(alHead(rb), alHead(rr)), alCat("(if _h : ", cstr, " then ", alTail(rb), " else ", alTail(rr), ")"))
				} else {
					return nil
				}
			}
		}
	}
}

// Translates a typed `case` expression over a validated scalar scrutinee (`int`, `str`, or `bool`) into Lean.
func xalTypedCase(scrut any, clauses any, vt any, tsigs any, tenv any, expectedK any) any {
	if ((clauses == nil) || (!(alTruthy(xalValidCaseClausesP(clauses, nil))))) {
		return nil
	} else {
		rs := xalTypedExpr(scrut, vt, tsigs, tenv, nil, nil)
		if (rs == nil) {
			return nil
		} else {
			sk := alHead(rs)
			if (!(alEq(sk, alSym("int")) ||
				alEq(sk, alSym("str")) ||
				alEq(sk, alSym("bool")) ||
				alTruthy(xalT12SymishP(sk)))) {
				return nil
			} else {
				useLet := (!(symbolp(scrut) && alHas(vt, scrut)))
				svar := func() any { if alTruthy(useLet) { return "__xal_tc" }; return alTail(rs) }()
				sref := func() any { if alTruthy(useLet) { return nil }; return scrut }()
				cls2 := func() any { if symbolp(scrut) { return xalT12CaseExhaustiveElse(clauses, sk) }; return clauses }()
				res := xalTypedCaseClauses(cls2, svar, sref, sk, vt, tsigs, tenv, expectedK)
				if (res == nil) {
					return nil
				} else if alTruthy(useLet) {
					return alCons(alHead(res), alCat("(let __xal_tc := ", alTail(rs), "; ", alTail(res), ")"))
				} else {
					return res
				}
			}
		}
	}
}

// Checks whether every sub-pattern in a struct/constructor argument list is irrefutable.
func xalPatListIrrefutableP(pats any, tenv any) any {
	if (pats == nil) {
		return true
	} else if alTruthy(xalPatIrrefutableP(alHead(pats), tenv)) {
		return xalPatListIrrefutableP(alTail(pats), tenv)
	} else {
		return nil
	}
}

// Is a top-level match pattern a catch-all (`_`, `else`, `t`, or a variable binder rather than a nullary
// constructor)? Used to fail closed on unvalidated ADT/struct scrutinees.
func xalPatCatchAllLikeP(pat any, tenv any) any {
	if (alEq(pat, alSym("_")) || alEq(pat, alSym("else")) || alEq(pat, true)) {
		return true
	} else if (symbolp(pat) && (!(pat == nil))) {
		vmap := xalTenvVmap(tenv)
		return (!((!(vmap == nil)) && alHas(vmap, pat) && (alAt(alGet(vmap, pat), 2) == nil)))
	} else {
		return nil
	}
}

// Determines whether a pattern always matches (wildcard, variable binder, or irrefutable single-ctor struct).
func xalPatIrrefutableP(pat any, tenv any) any {
	if ((pat == nil) || alEq(pat, true)) {
		return nil
	} else if alEq(pat, alSym("_")) {
		return true
	} else if symbolp(pat) {
		vmap := xalTenvVmap(tenv)
		if ((!(vmap == nil)) && alHas(vmap, pat) && (alAt(alGet(vmap, pat), 2) == nil)) {
			return nil
		} else {
			return true
		}
	} else if (pairp(pat) && alTruthy(xalProperListP(pat)) && symbolp(alHead(pat))) {
		smap := xalTenvSmap(tenv)
		if ((!(smap == nil)) && alHas(smap, alHead(pat)) && alTruthy(alAt(alGet(smap, alHead(pat)), 3))) {
			return xalPatListIrrefutableP(alTail(pat), tenv)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Returns the ADT variant name exhaustively covered by a pattern whose sub-patterns are all irrefutable.
func xalPatTopCtorCovered(pat any, tenv any) any {
	vmap := xalTenvVmap(tenv)
	if (symbolp(pat) && (!(vmap == nil)) && alHas(vmap, pat) && (alAt(alGet(vmap, pat), 2) == nil)) {
		return alAt(alGet(vmap, pat), 1)
	} else if (pairp(pat) &&
		alTruthy(xalProperListP(pat)) &&
		symbolp(alHead(pat)) &&
		(!(vmap == nil)) &&
		alHas(vmap, alHead(pat)) &&
		alTruthy(xalPatListIrrefutableP(alTail(pat), tenv))) {
		return alAt(alGet(vmap, alHead(pat)), 1)
	} else {
		return nil
	}
}

// Checks whether a set of covered variant names includes every constructor of an ADT.
func xalAllVariantsCoveredP(vs any, seenCtors any) any {
	if (vs == nil) {
		return true
	} else if alHas(seenCtors, alAt(alHead(vs), 0)) {
		return xalAllVariantsCoveredP(alTail(vs), seenCtors)
	} else {
		return nil
	}
}

// Tests whether remaining match clauses contain an unguarded catch-all arm for exhaustiveness checking.
func xalClausesHaveFallbackP(clauses any, tenv any) any {
	if (clauses == nil) {
		return nil
	} else {
		item := alHead(clauses)
		cl := func() any { if vecp(item) { return alAt(item, 0) }; return item }()
		fromOr := func() any { if vecp(item) { return alAt(item, 1) }; return nil }()
		sr := xalSplitMatchClause(cl)
		if ((!(alAt(sr, 0) == nil)) && (alAt(sr, 2) == nil)) {
			p := alAt(sr, 1)
			if ((!(alTruthy(fromOr) && alTruthy(xalPatOrLitTP(p)))) &&
				(alTruthy(xalPatIrrefutableP(p, tenv)) || (alEq(p, true) && pairp(clauses)))) {
				return true
			} else {
				return xalClausesHaveFallbackP(alTail(clauses), tenv)
			}
		} else {
			return xalClausesHaveFallbackP(alTail(clauses), tenv)
		}
	}
}

// Collects all ADT constructor names exhaustively matched by unguarded arms in a clause list.
func xalClausesCollectTopCtors(clauses any, tenv any, m any) any {
	if (clauses == nil) {
		return m
	} else {
		item := alHead(clauses)
		cl := func() any { if vecp(item) { return alAt(item, 0) }; return item }()
		sr := xalSplitMatchClause(cl)
		if ((!(alAt(sr, 0) == nil)) && (alAt(sr, 2) == nil)) {
			vn := xalPatTopCtorCovered(alAt(sr, 1), tenv)
			return xalClausesCollectTopCtors(
				alTail(clauses),
				tenv,
				func() any { if (vn == nil) { return m }; return alPut(m, vn, true) }(),
			)
		} else {
			return xalClausesCollectTopCtors(alTail(clauses), tenv, m)
		}
	}
}

// Filters previously seen guarded-arm constructors to those not covered by any later unguarded arm.
func xalFilterMissingUnguarded(seen any, remCtors any, acc any) any {
	if (seen == nil) {
		return reverse(acc)
	} else {
		item := alHead(seen)
		vn := alHead(item)
		cl := alTail(item)
		return xalFilterMissingUnguarded(
			alTail(seen),
			remCtors,
			func() any { if alHas(remCtors, vn) { return acc }; return alCons(cl, acc) }(),
		)
	}
}

// Lowers constructor fields, opening proof-carrying payloads and leaving ordinary fields unvalidated.
func xalTypedMatchSubpats(pats any, ftypes any, tpEnv any, vt any, tenv any, acc any) any {
	if ((pats == nil) && (ftypes == nil)) {
		return alCons(true, []any{reverse(acc), vt})
	} else if ((pats == nil) || (ftypes == nil)) {
		return alCons(nil, nil)
	} else {
		smap := xalTenvSmap(tenv)
		dmap := xalTenvDmap(tenv)
		fk := xalFieldTypeKindIn(alHead(ftypes), tpEnv, smap, dmap)
		return xalLetOkOr(
			xalFailCons,
			(pinfo(xalT14Subpat(alHead(pats), fk, vt, tenv)))(),
			func() any {
				pstr := alAt(pinfo, 0)
				vt1 := alAt(pinfo, 1)
				seg := func() any { if alTruthy(xalStrContainsP(pstr, " ")) { return alCat("(", pstr, ")") }; return pstr }()
				return xalTypedMatchSubpats(alTail(pats), alTail(ftypes), tpEnv, vt1, tenv, alCons(seg, acc))
			}(),
		)
	}
}

// Compiles a typed Alien `match` pattern into native Lean pattern syntax and extends `vt` with bound vars. An
// unvalidated (utd) scrutinee is matched on its stripped kind while variable binders keep the utd kind.
func xalTypedMatchPat(pat any, expectedK any, vt any, tenv any, topP any, isLast any) any {
	return xalTypedMatchPatCore(pat, xalStripUtd(expectedK), expectedK, vt, tenv, topP, isLast)
}

// Is `pat` a literal match pattern (number, string, t/nil or a quoted datum)?
func xalLiteralPatP(pat any) any {
	return alOr(
		(pat == nil),
		func() any {
			return alOr(
				alEq(pat, true),
				func() any {
					return alOr(
						numberp(pat),
						func() any {
							return alOr(
								stringp(pat),
								func() any {
									return alAnd(pairp(pat), func() any { return xalnTagP(pat, alSym("quote")) })
								},
							)
						},
					)
				},
			)
		},
	)
}

// Pattern compiler behind xal-typed-match-pat: `expected-k` drives the structural checks, `bind-k` is the kind a
// variable pattern binds (the possibly-unvalidated scrutinee kind).
func xalTypedMatchPatCore(pat any, expectedK any, bindK any, vt any, tenv any, topP any, isLast any) any {
	if (alTruthy(topP) &&
		(alEq(pat, alSym("_")) ||
			(alEq(pat, true) && pairp(expectedK) && alTruthy(xalnTagP(expectedK, alSym("data")))))) {
		return alCons(true, []any{"_", vt})
	} else if (alTruthy(xalUtdP(bindK)) && alTruthy(xalLiteralPatP(pat))) {
		return alCons(nil, nil)
	} else if (pat == nil) {
		if alEqual(expectedK, alSym("bool")) {
			return alCons(true, []any{"false", vt})
		} else {
			return alCons(nil, nil)
		}
	} else if alEq(pat, true) {
		if alEqual(expectedK, alSym("bool")) {
			return alCons(true, []any{"true", vt})
		} else {
			return alCons(nil, nil)
		}
	} else if numberp(pat) {
		if alEqual(expectedK, alSym("int")) {
			return alCons(true, []any{xalLeanInt(pat), vt})
		} else {
			return alCons(nil, nil)
		}
	} else if stringp(pat) {
		if alEqual(expectedK, alSym("str")) {
			return alCons(true, []any{xalLeanBytesPat(pat), vt})
		} else {
			return alCons(nil, nil)
		}
	} else if symbolp(pat) {
		vmap := xalTenvVmap(tenv)
		if alEq(pat, alSym("_")) {
			return alCons(true, []any{"_", vt})
		} else if ((!(vmap == nil)) &&
			alHas(vmap, pat) &&
			(alAt(alGet(vmap, pat), 2) == nil) &&
			pairp(expectedK) &&
			alTruthy(xalnTagP(expectedK, alSym("data"))) &&
			alEq(alHead(alTail(expectedK)), alAt(alGet(vmap, pat), 0))) {
			vi := alGet(vmap, pat)
			return alCons(true, []any{alCat(".", xalLeanVariantIdent(alAt(vi, 1))), vt})
		} else {
			return alCons(true, []any{xalLeanVar(pat), xalVtPutVar(vt, pat, bindK)})
		}
	} else if (pairp(pat) && alTruthy(xalProperListP(pat)) && symbolp(alHead(pat))) {
		hd := alHead(pat)
		args := alTail(pat)
		vmap := xalTenvVmap(tenv)
		smap := xalTenvSmap(tenv)
		if (alEq(hd, alSym("quote")) && (xalProperListLen(args) == 1)) {
			q := alHead(args)
			if ((q == nil) && alEqual(expectedK, alSym("bool"))) {
				return alCons(true, []any{"false", vt})
			} else if (alEq(q, true) && alEqual(expectedK, alSym("bool"))) {
				return alCons(true, []any{"true", vt})
			} else if (numberp(q) && alEqual(expectedK, alSym("int"))) {
				return alCons(true, []any{xalLeanInt(q), vt})
			} else if (stringp(q) && alEqual(expectedK, alSym("str"))) {
				return alCons(true, []any{xalLeanBytesPat(q), vt})
			} else {
				return alCons(nil, nil)
			}
		} else if ((!(vmap == nil)) && alHas(vmap, hd)) {
			vi := alGet(vmap, hd)
			tname := alAt(vi, 0)
			vname := alAt(vi, 1)
			fields := alAt(vi, 2)
			ftypes := alAt(vi, 3)
			tps := alAt(vi, 4)
			if (!(pairp(expectedK) &&
				alTruthy(xalnTagP(expectedK, alSym("data"))) &&
				alEq(alHead(alTail(expectedK)), tname) &&
				(xalProperListLen(args) == xalProperListLen(fields)))) {
				return alCons(nil, nil)
			} else {
				tpEnv := xalMakeTpEnv(tps, xalKindTargs(expectedK), map[any]any{})
				return xalLetOkOr(
					xalFailCons,
					(sinfo(xalTypedMatchSubpats(args, ftypes, tpEnv, vt, tenv, nil)))(),
					func() any {
						pstrs := alAt(sinfo, 0)
						vt1 := alAt(sinfo, 1)
						vn := xalLeanVariantIdent(vname)
						pstr := func() any { if (pstrs == nil) { return alCat(".", vn) }; return alCat(".", vn, " ", xalJoin(pstrs, " ")) }()
						return alCons(true, []any{pstr, vt1})
					}(),
				)
			}
		} else if (alTruthy(xalUtdP(bindK)) && (!(smap == nil)) && alHas(smap, hd)) {
			return alCons(nil, nil)
		} else if ((!(smap == nil)) && alHas(smap, hd) && alTruthy(alAt(alGet(smap, hd), 3))) {
			srec := alGet(smap, hd)
			fields := alAt(srec, 1)
			ftypes := alAt(srec, 2)
			tps := alAt(srec, 4)
			if (!(pairp(expectedK) &&
				alTruthy(xalnTagP(expectedK, alSym("struct"))) &&
				alEq(alHead(alTail(expectedK)), hd) &&
				(xalProperListLen(args) == xalProperListLen(fields)))) {
				return alCons(nil, nil)
			} else {
				tpEnv := xalMakeTpEnv(tps, xalKindTargs(expectedK), map[any]any{})
				return xalLetOkOr(
					xalFailCons,
					(sinfo(xalTypedMatchSubpats(args, ftypes, tpEnv, vt, tenv, nil)))(),
					func() any {
						pstrs := alAt(sinfo, 0)
						vt1 := alAt(sinfo, 1)
						return alCons(true, []any{alCat("⟨", xalJoin(pstrs, ", "), "⟩"), vt1})
					}(),
				)
			}
		} else {
			return alCons(nil, nil)
		}
	} else {
		return alCons(nil, nil)
	}
}

// Classifies a literal boolean pattern (`t`, `nil`, `'t`, `'nil`) for match exhaustiveness tracking.
func xalPatBoolLit(pat any) any {
	if (pat == nil) {
		return alSym("bool_false")
	} else if alEq(pat, true) {
		return alSym("bool_true")
	} else if (pairp(pat) &&
		alTruthy(xalProperListP(pat)) &&
		alTruthy(xalnTagP(pat, alSym("quote"))) &&
		(xalProperListLen(pat) == 2)) {
		q := alHead(alTail(pat))
		if (q == nil) {
			return alSym("bool_false")
		} else if alEq(q, true) {
			return alSym("bool_true")
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Verifies that a typed `match` exhaustively covers its scrutinee (via wildcard, both bools, or all ADT variants).
func xalMatchCovCompleteP(sk any, seenCtors any, covWild any, tenv any) any {
	if alTruthy(covWild) {
		return true
	} else if alEq(sk, alSym("bool")) {
		return (alHas(seenCtors, alSym("bool_true")) && alHas(seenCtors, alSym("bool_false")))
	} else if (pairp(sk) && alTruthy(xalnTagP(sk, alSym("data")))) {
		drec := alGet(xalTenvDmap(tenv), alHead(alTail(sk)))
		return alAnd((!(drec == nil)), func() any { return xalAllVariantsCoveredP(alAt(drec, 1), seenCtors) })
	} else {
		return nil
	}
}

// True iff pattern `p` is catch-all-like (including inside `(or ...)` alternatives) for V-05 nested-payload checks.
func xalPatWildOrP(p any, tenv any) any {
	if alTruthy(xalPatCatchAllLikeP(p, tenv)) {
		return true
	} else if (pairp(p) && alTruthy(xalProperListP(p)) && alTruthy(xalnTagP(p, alSym("or")))) {
		return xalPatsAnyWildOrP(alTail(p), tenv)
	} else {
		return nil
	}
}

// True iff any pattern in `ps` satisfies `xal-pat-wild-or-p`.
func xalPatsAnyWildOrP(ps any, tenv any) any {
	if (!pairp(ps)) {
		return nil
	} else if alTruthy(xalPatWildOrP(alHead(ps), tenv)) {
		return true
	} else {
		return xalPatsAnyWildOrP(alTail(ps), tenv)
	}
}

// True iff pattern `p` is a refutable ADT/struct constructor pattern (directly or inside `(or ...)`).
func xalPatCtorRefutP(p any, tenv any) any {
	vmap := xalTenvVmap(tenv)
	smap := xalTenvSmap(tenv)
	if (symbolp(p) &&
		(!(p == nil)) &&
		(!(vmap == nil)) &&
		alHas(vmap, p) &&
		(alAt(alGet(vmap, p), 2) == nil)) {
		return true
	} else if (pairp(p) && alTruthy(xalProperListP(p)) && alTruthy(xalnTagP(p, alSym("or")))) {
		return xalPatsAnyCtorRefutP(alTail(p), tenv)
	} else if (pairp(p) &&
		alTruthy(xalProperListP(p)) &&
		symbolp(alHead(p)) &&
		(((!(vmap == nil)) && alHas(vmap, alHead(p))) || ((!(smap == nil)) && alHas(smap, alHead(p))))) {
		return true
	} else {
		return nil
	}
}

// True iff any pattern in `ps` is a refutable ADT/struct constructor pattern.
func xalPatsAnyCtorRefutP(ps any, tenv any) any {
	if (!pairp(ps)) {
		return nil
	} else if alTruthy(xalPatCtorRefutP(alHead(ps), tenv)) {
		return true
	} else {
		return xalPatsAnyCtorRefutP(alTail(ps), tenv)
	}
}

// Pre-scan nested constructor sub-patterns inside `pat`, threading `marks` left-to-right across `(or ...)` alternatives.
func xalPrescanNestedPat(pat any, tenv any, marks any) any {
	vmap := xalTenvVmap(tenv)
	smap := xalTenvSmap(tenv)
	if (pairp(pat) &&
		alTruthy(xalProperListP(pat)) &&
		symbolp(alHead(pat)) &&
		(((!(vmap == nil)) && alHas(vmap, alHead(pat))) ||
			((!(smap == nil)) && alHas(smap, alHead(pat))))) {
		return xalPrescanCtorArgs(alStr(alHead(pat)), alTail(pat), 0, tenv, marks)
	} else {
		return alCons(true, marks)
	}
}

// Pre-scan one constructor argument at key `k = "ctor:idx"`, walking nested `(or ...)` alternatives sequentially.
func xalPrescanCtorArg(k any, a any, tenv any, marks any) any {
	if (pairp(a) && alTruthy(xalProperListP(a)) && alTruthy(xalnTagP(a, alSym("or")))) {
		return xalPrescanArgOr(k, alTail(a), tenv, marks)
	} else if (alHas(marks, k) && alTruthy(xalPatWildOrP(a, tenv))) {
		return alCons(nil, true)
	} else {
		r := xalPrescanNestedPat(a, tenv, marks)
		if (alHead(r) == nil) {
			return r
		} else {
			return alCons(true, func() any { if alTruthy(xalPatCtorRefutP(a, tenv)) { return alPut(alTail(r), k, true) }; return alTail(r) }())
		}
	}
}

// Walk alternatives of a nested `(or ...)` inside a constructor argument, updating `marks` after each alternative.
func xalPrescanArgOr(k any, alts any, tenv any, marks any) any {
	if (!pairp(alts)) {
		return alCons(true, marks)
	} else {
		r := xalPrescanCtorArg(k, alHead(alts), tenv, marks)
		if (alHead(r) == nil) {
			return r
		} else {
			return xalPrescanArgOr(k, alTail(alts), tenv, alTail(r))
		}
	}
}

// Walk constructor sub-patterns `args` left-to-right, rejecting marked catch-alls and updating `marks`.
func xalPrescanCtorArgs(cname any, args any, idx any, tenv any, marks any) any {
	if (!pairp(args)) {
		return alCons(true, marks)
	} else {
		k := alCat(cname, alCat(":", alStr(idx)))
		r := xalPrescanCtorArg(k, alHead(args), tenv, marks)
		if (alHead(r) == nil) {
			return r
		} else {
			return xalPrescanCtorArgs(cname, alTail(args), alWrap((idx + 1)), tenv, alTail(r))
		}
	}
}

// Pre-scan one top-level clause pattern, threading `marks` sequentially across top-level `(or ...)` alternatives.
func xalPrescanTopPat(pat any, tenv any, marks any) any {
	if (pairp(pat) && alTruthy(xalProperListP(pat)) && alTruthy(xalnTagP(pat, alSym("or")))) {
		return xalPrescanTopOr(alTail(pat), tenv, marks)
	} else if ((alLen(marks) > 0) && alTruthy(xalPatWildOrP(pat, tenv))) {
		return alCons(nil, true)
	} else {
		return xalPrescanNestedPat(pat, tenv, marks)
	}
}

// Walk top-level `(or ...)` alternatives sequentially so later catch-alls after refutable patterns fail closed.
func xalPrescanTopOr(alts any, tenv any, marks any) any {
	if (!pairp(alts)) {
		return alCons(true, marks)
	} else {
		r := xalPrescanTopPat(alHead(alts), tenv, marks)
		if (alHead(r) == nil) {
			return r
		} else {
			return xalPrescanTopOr(alTail(alts), tenv, alTail(r))
		}
	}
}

// Return t iff a match clause list has a catch-all arm (outer, nested, or later inside an `(or ...)`) after a refutable
// nested ADT/struct pattern over an unvalidated payload, which forged payloads can reach at runtime contrary to Lean.
func xalMatchHasUnsafeNestedCatchallP(clauses any, tenv any, marks any) any {
	if (clauses == nil) {
		return nil
	} else {
		item := alHead(clauses)
		cl := func() any { if vecp(item) { return alAt(item, 0) }; return item }()
		sr := xalSplitMatchClause(cl)
		if ((alAt(sr, 0) == nil) || (alAt(sr, 4) == nil)) {
			return nil
		} else {
			r := xalPrescanTopPat(alAt(sr, 1), tenv, marks)
			if (alHead(r) == nil) {
				return true
			} else {
				return xalMatchHasUnsafeNestedCatchallP(alTail(clauses), tenv, alTail(r))
			}
		}
	}
}

// Resolve each constructor field type list under `tp-env` for eta-retyping compatibility checks.
func xalEtaFieldKinds(ftypes any, tpEnv any, tenv any, acc any) any {
	if (ftypes == nil) {
		return alCons(true, reverse(acc))
	} else {
		fk := xalFieldTypeKindIn(alHead(ftypes), tpEnv, xalTenvSmap(tenv), xalTenvDmap(tenv))
		if (fk == nil) {
			return alCons(nil, nil)
		} else {
			return xalEtaFieldKinds(alTail(ftypes), tpEnv, tenv, alCons(fk, acc))
		}
	}
}

// Check that every constructor sub-pattern is `_` or a variable symbol (no nested constructors/literals), returning
// Lean binder identifiers (generating `__xal_rc<idx>` for `_`).
func xalEtaFlatBinders(args any, idx any, vmap any, acc any) any {
	if (args == nil) {
		return alCons(true, reverse(acc))
	} else {
		a := alHead(args)
		if alEq(a, alSym("_")) {
			return xalEtaFlatBinders(
				alTail(args),
				alWrap((idx + 1)),
				vmap,
				alCons(alCat("__xal_rc", alStr(idx)), acc),
			)
		} else if (symbolp(a) &&
			(!(a == nil)) &&
			(!(alEq(a, true))) &&
			(!((!(vmap == nil)) && alHas(vmap, a) && (alAt(alGet(vmap, a), 2) == nil)))) {
			return xalEtaFlatBinders(alTail(args), alWrap((idx + 1)), vmap, alCons(xalLeanVar(a), acc))
		} else {
			return alCons(nil, nil)
		}
	}
}

// When a type-changing ADT match arm `((C p1..pk) scrut)` returns the scrutinee directly (e.g. hygienic `let-result`
// / `let-some`) and `C`'s field types are identical under both `bk` and `ret-k`, emit the eta-equivalent Lean
// constructor arm `(cons pstr bstr)` (`| .C b0.. => (D.C b0.. : D T1..Tn)`) so Lean 4 typechecks the retyping.
func xalTypedMatchCtorEta(pat any, body any, origScrut any, bk any, retK any, tenv any) any {
	if (!(pairp(bk) &&
		alTruthy(xalnTagP(bk, alSym("data"))) &&
		pairp(retK) &&
		alTruthy(xalnTagP(retK, alSym("data"))) &&
		alEq(alHead(alTail(bk)), alHead(alTail(retK))) &&
		(!(alEqual(bk, retK))) &&
		pairp(body) &&
		(alTail(body) == nil) &&
		symbolp(alHead(body)) &&
		symbolp(origScrut) &&
		alEq(alHead(body), origScrut) &&
		(member(origScrut, xalCollectPatVars(pat, xalTenvVmap(tenv), nil)) == nil))) {
		return nil
	} else {
		vmap := xalTenvVmap(tenv)
		hd := func() any {
			if (pairp(pat) && alTruthy(xalProperListP(pat)) && symbolp(alHead(pat))) {
				return alHead(pat)
			} else if (symbolp(pat) && (!(pat == nil))) {
				return pat
			} else {
				return nil
			}
		}()
		args := func() any { if pairp(pat) { return alTail(pat) }; return nil }()
		if ((hd == nil) || (vmap == nil) || (!(alHas(vmap, hd)))) {
			return nil
		} else {
			vi := alGet(vmap, hd)
			tname := alAt(vi, 0)
			vname := alAt(vi, 1)
			fields := alAt(vi, 2)
			ftypes := alAt(vi, 3)
			tps := alAt(vi, 4)
			if (!(alEq(tname, alHead(alTail(bk))) && (xalProperListLen(args) == xalProperListLen(fields)))) {
				return nil
			} else {
				tpB := xalMakeTpEnv(tps, xalKindTargs(bk), map[any]any{})
				tpR := xalMakeTpEnv(tps, xalKindTargs(retK), map[any]any{})
				fkb := xalEtaFieldKinds(ftypes, tpB, tenv, nil)
				fkr := xalEtaFieldKinds(ftypes, tpR, tenv, nil)
				bnds := xalEtaFlatBinders(args, 0, vmap, nil)
				if (!(alTruthy(alHead(fkb)) &&
					alTruthy(alHead(fkr)) &&
					alEqual(alTail(fkb), alTail(fkr)) &&
					alTruthy(alHead(bnds)))) {
					return nil
				} else {
					vn := xalLeanVariantIdent(vname)
					tn := xalLeanTypeIdent(tname)
					cname := alCat(tn, ".", vn)
					bs := alTail(bnds)
					pstr := func() any { if (bs == nil) { return alCat(".", vn) }; return alCat(".", vn, " ", xalJoin(bs, " ")) }()
					app := func() any { if (bs == nil) { return cname }; return alCat(cname, " ", xalJoin(bs, " ")) }()
					bstr := alCat("(", app, " : ", xalKindLeanType(retK), ")")
					return alCons(pstr, bstr)
				}
			}
		}
	}
}

// Inserts every symbol in a list into a map for O(1) binder-shadowing checks.
func xalSymsToMap(syms any, acc any) any {
	if (syms == nil) {
		return acc
	} else {
		return xalSymsToMap(alTail(syms), alPut(acc, alHead(syms), true))
	}
}

// Iteratively tests whether any expression in a worklist mentions a symbol present in `sym-set`.
func xalExprMentionsAnySymWork(work any, symSet any) any {
	if (work == nil) {
		return nil
	} else {
		cur := alHead(work)
		rem := alTail(work)
		if symbolp(cur) {
			if alHas(symSet, cur) {
				return true
			} else {
				return xalExprMentionsAnySymWork(rem, symSet)
			}
		} else if pairp(cur) {
			return xalExprMentionsAnySymWork(alCons(alHead(cur), alCons(alTail(cur), rem)), symSet)
		} else {
			return xalExprMentionsAnySymWork(rem, symSet)
		}
	}
}

// Tests whether any clause in a tagged `match` clause list carries a `:when` guard.
func xalMatchClausesHaveGuardP(clauses any) any {
	if (clauses == nil) {
		return nil
	} else {
		item := alHead(clauses)
		cl := func() any { if vecp(item) { return alAt(item, 0) }; return item }()
		sr := xalSplitMatchClause(cl)
		if ((!(alAt(sr, 0) == nil)) && (!(alAt(sr, 2) == nil))) {
			return true
		} else {
			return xalMatchClausesHaveGuardP(alTail(clauses))
		}
	}
}

// Tests whether any clause pattern in a tagged `match` clause list binds `sym` (shadowing a symbol scrutinee).
func xalMatchClausesBindSymP(clauses any, sym any, vmap any) any {
	if (clauses == nil) {
		return nil
	} else {
		item := alHead(clauses)
		cl := func() any { if vecp(item) { return alAt(item, 0) }; return item }()
		sr := xalSplitMatchClause(cl)
		if ((!(alAt(sr, 0) == nil)) && (!(member(sym, xalCollectPatVars(alAt(sr, 1), vmap, nil)) == nil))) {
			return true
		} else {
			return xalMatchClausesBindSymP(alTail(clauses), sym, vmap)
		}
	}
}

// Repeats pattern `x` `n` times for Maranget wildcard specialization rows.
func xalRepeatPat(n any, x any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xalRepeatPat(alWrap((n - 1)), x, alCons(x, acc))
	}
}

// Extracts the first pattern of every matrix row.
func xalMapCarPats(rows any, acc any) any {
	if (rows == nil) {
		return reverse(acc)
	} else {
		return xalMapCarPats(alTail(rows), alCons(alHead(alHead(rows)), acc))
	}
}

// Finds the first ADT type referenced in a column of patterns.
func xalFirstAdtInPats(pats any, vmap any) any {
	if (pats == nil) {
		return nil
	} else {
		a := xalPatAdtType(alHead(pats), vmap)
		if (!(a == nil)) {
			return a
		} else {
			return xalFirstAdtInPats(alTail(pats), vmap)
		}
	}
}

// Checks whether any row in a pattern matrix has exclusively irrefutable field patterns.
func xalAnyAllIrrefRowP(rows any, tenv any) any {
	if (rows == nil) {
		return nil
	} else if alTruthy(xalPatListIrrefutableP(alHead(rows), tenv)) {
		return true
	} else {
		return xalAnyAllIrrefRowP(alTail(rows), tenv)
	}
}

// Specializes a pattern matrix on column-0 ADT constructor `vn` of arity `nf`.
func xalSpecRowsCtor(vn any, nf any, rows any, tenv any, acc any) any {
	if (rows == nil) {
		return reverse(acc)
	} else {
		row := alHead(rows)
		p0 := alHead(row)
		rest := alTail(row)
		if ((nf == 0) && alEq(p0, vn)) {
			return xalSpecRowsCtor(vn, nf, alTail(rows), tenv, alCons(rest, acc))
		} else if (pairp(p0) && alEq(alHead(p0), vn) && (xalProperListLen(alTail(p0)) == nf)) {
			return xalSpecRowsCtor(vn, nf, alTail(rows), tenv, alCons(xalAppendFast(alTail(p0), rest), acc))
		} else if alTruthy(xalPatIrrefutableP(p0, tenv)) {
			return xalSpecRowsCtor(
				vn,
				nf,
				alTail(rows),
				tenv,
				alCons(xalAppendFast(xalRepeatPat(nf, alSym("_"), nil), rest), acc),
			)
		} else {
			return xalSpecRowsCtor(vn, nf, alTail(rows), tenv, acc)
		}
	}
}

// Filters matrix rows to those with an irrefutable column-0 pattern, dropping column 0.
func xalFilterIrrefCol0(rows any, tenv any, acc any) any {
	if (rows == nil) {
		return reverse(acc)
	} else {
		row := alHead(rows)
		if alTruthy(xalPatIrrefutableP(alHead(row), tenv)) {
			return xalFilterIrrefCol0(alTail(rows), tenv, alCons(alTail(row), acc))
		} else {
			return xalFilterIrrefCol0(alTail(rows), tenv, acc)
		}
	}
}

// Verifies that every variant of an ADT has an exhaustive specialized pattern matrix.
func xalAllVariantsRowsCovP(vlist any, rows any, tenv any, depth any) any {
	if (vlist == nil) {
		return true
	} else {
		v := alHead(vlist)
		vn := alAt(v, 0)
		nf := xalProperListLen(alAt(v, 1))
		srows := xalSpecRowsCtor(vn, nf, rows, tenv, nil)
		if alTruthy(xalSubpatRowsExhaustiveP(srows, tenv, alWrap((depth + 1)))) {
			return xalAllVariantsRowsCovP(alTail(vlist), rows, tenv, depth)
		} else {
			return nil
		}
	}
}

// Recursively checks whether a multi-column pattern matrix is exhaustive over nested ADTs (depth capped at 12).
func xalSubpatRowsExhaustiveP(rows any, tenv any, depth any) any {
	if ((depth > 12) || (rows == nil)) {
		return nil
	} else if (alHead(rows) == nil) {
		return true
	} else if alTruthy(xalAnyAllIrrefRowP(rows, tenv)) {
		return true
	} else {
		col0 := xalMapCarPats(rows, nil)
		dname := xalFirstAdtInPats(col0, xalTenvVmap(tenv))
		dmap := xalTenvDmap(tenv)
		if ((!(dname == nil)) && (!(dmap == nil)) && alHas(dmap, dname)) {
			return xalAllVariantsRowsCovP(alAt(alGet(dmap, dname), 1), rows, tenv, depth)
		} else {
			return xalSubpatRowsExhaustiveP(xalFilterIrrefCol0(rows, tenv, nil), tenv, alWrap((depth + 1)))
		}
	}
}

// Wraps a list of single-column patterns into 1-column matrix rows for `xal-subpat-rows-exhaustive-p`.
func xalPatsToRows(pats any, acc any) any {
	if (pats == nil) {
		return reverse(acc)
	} else {
		return xalPatsToRows(alTail(pats), alCons([]any{alHead(pats)}, acc))
	}
}

// Returns t iff a list of unguarded patterns exhausts ADT `dname` via nested constructor specialization.
func xalAdtPatsExhaustiveP(dname any, pats any, tenv any) any {
	dmap := xalTenvDmap(tenv)
	return alAnd(
		(!(dname == nil)),
		func() any {
			return alAnd(
				(!(dmap == nil)),
				func() any {
					return alAnd(
						alHas(dmap, dname),
						func() any {
							return xalAllVariantsRowsCovP(alAt(alGet(dmap, dname), 1), xalPatsToRows(pats, nil), tenv, 0)
						},
					)
				},
			)
		},
	)
}

// Wraps any preceding unguarded arms `acc` around a guarded tail expression `gexpr`, omitting `| _ =>` when `acc`
// already covers every value of `bk`.
func xalTypedMatchWrapAcc(acc any, scrutStr any, bk any, synCtors any, synWild any, tenv any, gexpr any) any {
	if (acc == nil) {
		return gexpr
	} else if alTruthy(xalMatchCovCompleteP(bk, synCtors, synWild, tenv)) {
		return alCat("(match ", scrutStr, " with ", xalJoin(reverse(acc), " "), ")")
	} else {
		return alCat("(match ", scrutStr, " with ", xalJoin(reverse(alCons(alCat("| _ => ", gexpr), acc)), " "), ")")
	}
}

// Lowers the pattern alternatives of a guarded `(or ...)` clause into nested Lean `match` arms whose guard-failure
// and pattern-exhaustion paths both invoke hoisted `__xal_fall ()`.
func xalTypedMatchGuardAlts(alts any, fromOr any, guard any, body any, scrutStr any, sk any, bk any, vt any, tsigs any, tenv any, retK any) any {
	if (alts == nil) {
		if (retK == nil) {
			return alCons(nil, nil)
		} else {
			return alCons(retK, "__xal_fall ()")
		}
	} else {
		pat := alHead(alts)
		isOrTElse := alAnd(fromOr, func() any { return xalPatOrLitTP(pat) })
		if ((alTruthy(isOrTElse) && pairp(bk) && alTruthy(xalnTagP(bk, alSym("data")))) ||
			(alTruthy(xalUtdP(sk)) &&
				pairp(bk) &&
				(alTruthy(xalnTagP(bk, alSym("data"))) || alTruthy(xalnTagP(bk, alSym("struct")))) &&
				alTruthy(xalPatCatchAllLikeP(pat, tenv)))) {
			return alCons(nil, nil)
		} else {
			return xalLetOkOr(
				xalFailCons,
				(pinfo(xalTypedMatchPat(pat, sk, vt, tenv, (!alTruthy(fromOr)), nil)))(),
				func() any {
					pstr := alAt(pinfo, 0)
					vt1 := alAt(pinfo, 1)
					irref := func() any { if alTruthy(isOrTElse) { return nil }; return xalPatIrrefutableP(pat, tenv) }()
					gr := xalTypedExpr(guard, vt1, tsigs, tenv, true, alSym("bool"))
					vtBody := xalVtAddNzFromPred(guard, vt1)
					br := xalTypedProgn(body, vtBody, tsigs, tenv, retK)
					jk := func() any {
						if (br == nil) {
							return nil
						} else if (retK == nil) {
							return alHead(br)
						} else {
							return xalKindJoin(retK, alHead(br))
						}
					}()
					if ((!alTruthy(xalBoolishP(gr))) || (jk == nil)) {
						return alCons(nil, nil)
					} else {
						cv := func() any {
							if alEq(bk, alSym("bool")) {
								return xalPatBoolLit(pat)
							} else if (alEq(pat, true) && pairp(bk) && alEq(alHead(bk), alSym("data"))) {
								return nil
							} else {
								return xalPatTopCtorCovered(pat, tenv)
							}
						}()
						isWildSyn := alOr(
							irref,
							func() any {
								return ((!alTruthy(fromOr)) && alEq(pat, true) && pairp(bk) && alEq(alHead(bk), alSym("data")))
							},
						)
						singleCov := xalMatchCovCompleteP(
							bk,
							func() any { if (cv == nil) { return map[any]any{} }; return alPut(map[any]any{}, cv, true) }(),
							isWildSyn,
							tenv,
						)
						garm := alCat("| ", pstr, " => (if _h_wg : ", alTail(gr), " then ", alTail(br), " else __xal_fall ())")
						restR := xalTypedMatchGuardAlts(alTail(alts), fromOr, guard, body, scrutStr, sk, bk, vt, tsigs, tenv, jk)
						if (alHead(restR) == nil) {
							return alCons(nil, nil)
						} else if alTruthy(singleCov) {
							return alCons(alHead(restR), alCat("(match ", scrutStr, " with ", garm, ")"))
						} else {
							return alCons(alHead(restR), alCat("(match ", scrutStr, " with ", garm, " | _ => ", alTail(restR), ")"))
						}
					}
				}(),
			)
		}
	}
}

// Lowers the clauses a failed guarded arm continues with into an exhaustive Lean expression; for an ADT scrutinee
// without a fallback, earlier unguarded constructor arms they miss are re-added so the nested match stays exhaustive.
func xalTypedMatchRemExpr(rem0 any, bk any, seenUng any, scrutStr any, origScrut any, sk any, vt any, tsigs any, tenv any, rk any) any {
	remCls := func() any {
		if (pairp(bk) &&
			alEq(alHead(bk), alSym("data")) &&
			(!(alTruthy(xalClausesHaveFallbackP(rem0, tenv))))) {
			rct := xalClausesCollectTopCtors(rem0, tenv, map[any]any{})
			return xalAppendFast(xalFilterMissingUnguarded(reverse(seenUng), rct, nil), rem0)
		} else {
			return rem0
		}
	}()
	return xalTypedMatchClausesWith(
		remCls,
		scrutStr,
		origScrut,
		sk,
		vt,
		tsigs,
		tenv,
		rk,
		nil,
		map[any]any{},
		nil,
		nil,
		map[any]any{},
		nil,
		nil,
	)
}

// Track exhaustiveness and avoid emitting redundant constructors while lowering unguarded arms.
// local
func xalTypedMatchUnguardedArm(clauses any, scrutStr any, origScrut any, sk any, vt any, tsigs any, tenv any, retK any, acc any, seenCtors any, seenUng any, covWild any, synCtors any, synWild any, ungPats any, bk any, pat any, body any, fromOr any, isLast any, item any) any {
	isOrTElse := alAnd(fromOr, func() any { return xalPatOrLitTP(pat) })
	if ((alTruthy(isOrTElse) && pairp(bk) && alTruthy(xalnTagP(bk, alSym("data")))) ||
		(alTruthy(xalUtdP(sk)) &&
			pairp(bk) &&
			(alTruthy(xalnTagP(bk, alSym("data"))) || alTruthy(xalnTagP(bk, alSym("struct")))) &&
			alTruthy(xalPatCatchAllLikeP(pat, tenv)))) {
		return alCons(nil, nil)
	} else {
		return xalLetOkOr(
			xalFailCons,
			(pinfo(xalTypedMatchPat(pat, sk, vt, tenv, (!alTruthy(fromOr)), isLast)))(),
			func() any {
				pstr := alAt(pinfo, 0)
				vt1 := alAt(pinfo, 1)
				irref := func() any { if alTruthy(isOrTElse) { return nil }; return xalPatIrrefutableP(pat, tenv) }()
				eta := xalTypedMatchCtorEta(pat, body, origScrut, bk, retK, tenv)
				pstrUse := func() any { if (eta == nil) { return pstr }; return alHead(eta) }()
				br := func() any { if (eta == nil) { return xalTypedProgn(body, vt1, tsigs, tenv, retK) }; return alCons(retK, alTail(eta)) }()
				jk := func() any {
					if (br == nil) {
						return nil
					} else if (retK == nil) {
						return alHead(br)
					} else {
						return xalKindJoin(retK, alHead(br))
					}
				}()
				if (jk == nil) {
					return alCons(nil, nil)
				} else {
					rk := jk
					arm := alCat("| ", pstrUse, " => ", alTail(br))
					isWildCov := alOr(
						irref,
						func() any {
							return ((!alTruthy(fromOr)) && alEq(pat, true) && pairp(bk) && alEq(alHead(bk), alSym("data")))
						},
					)
					cv := func() any {
						if alEq(bk, alSym("bool")) {
							return xalPatBoolLit(pat)
						} else if (alEq(pat, true) && pairp(bk) && alEq(alHead(bk), alSym("data"))) {
							return nil
						} else {
							return xalPatTopCtorCovered(pat, tenv)
						}
					}()
					sc2 := func() any { if (cv == nil) { return seenCtors }; return alPut(seenCtors, cv, true) }()
					syc2 := func() any { if (cv == nil) { return synCtors }; return alPut(synCtors, cv, true) }()
					su2 := func() any { if (cv == nil) { return seenUng }; return alCons(alCons(cv, item), seenUng) }()
					prevAllSyn := alAnd(
						(!(acc == nil)),
						func() any {
							return alOr(
								xalMatchCovCompleteP(bk, synCtors, synWild, tenv),
								func() any {
									return alAnd(
										pairp(bk),
										func() any {
											return alAnd(
												xalnTagP(bk, alSym("data")),
												func() any {
													return xalAdtPatsExhaustiveP(alHead(alTail(bk)), reverse(ungPats), tenv)
												},
											)
										},
									)
								},
							)
						},
					)
					dupCtor := ((!(cv == nil)) && alHas(synCtors, cv))
					acc2 := func() any { if (alTruthy(prevAllSyn) || alTruthy(dupCtor)) { return acc }; return alCons(arm, acc) }()
					return xalTypedMatchClausesWith(
						alTail(clauses),
						scrutStr,
						origScrut,
						sk,
						vt,
						tsigs,
						tenv,
						rk,
						acc2,
						sc2,
						su2,
						alOr(covWild, func() any { return isWildCov }),
						syc2,
						alOr(synWild, func() any { return isWildCov }),
						alCons(pat, ungPats),
					)
				}
			}(),
		)
	}
}

// Lower a guarded arm, refining fallthrough only when the guard has no bound variables.
// local
func xalTypedMatchGuardedArm(clauses any, scrutStr any, origScrut any, sk any, vt any, tsigs any, tenv any, retK any, acc any, seenUng any, synCtors any, synWild any, ungPats any, bk any, pat any, guard any, body any, fromOr any) any {
	isOrTElse := alAnd(fromOr, func() any { return xalPatOrLitTP(pat) })
	rem0 := alTail(clauses)
	if ((rem0 == nil) ||
		(alTruthy(isOrTElse) && pairp(bk) && alTruthy(xalnTagP(bk, alSym("data")))) ||
		(alTruthy(xalUtdP(sk)) &&
			pairp(bk) &&
			(alTruthy(xalnTagP(bk, alSym("data"))) || alTruthy(xalnTagP(bk, alSym("struct")))) &&
			alTruthy(xalPatCatchAllLikeP(pat, tenv)))) {
		return alCons(nil, nil)
	} else {
		return xalLetOkOr(
			xalFailCons,
			(pinfo(xalTypedMatchPat(pat, sk, vt, tenv, (!alTruthy(fromOr)), nil)))(),
			func() any {
				pstr := alAt(pinfo, 0)
				vt1 := alAt(pinfo, 1)
				irref := func() any { if alTruthy(isOrTElse) { return nil }; return xalPatIrrefutableP(pat, tenv) }()
				gr := xalTypedExpr(guard, vt1, tsigs, tenv, true, alSym("bool"))
				vtBody := xalVtAddNzFromPred(guard, vt1)
				br := xalTypedProgn(body, vtBody, tsigs, tenv, retK)
				jk := func() any {
					if (br == nil) {
						return nil
					} else if (retK == nil) {
						return alHead(br)
					} else {
						return xalKindJoin(retK, alHead(br))
					}
				}()
				if ((!alTruthy(xalBoolishP(gr))) || (jk == nil)) {
					return alCons(nil, nil)
				} else {
					pvars := func() any { if alTruthy(irref) { return xalCollectPatVars(pat, xalTenvVmap(tenv), nil) }; return nil }()
					safeVtRem := alAnd(
						irref,
						func() any {
							return ((pvars == nil) ||
								(!(alTruthy(xalExprMentionsAnySymWork([]any{guard}, xalSymsToMap(pvars, map[any]any{}))))))
						},
					)
					vtRem := func() any { if alTruthy(safeVtRem) { return xalVtAddNzFromPred([]any{alSym("not"), guard}, vt) }; return vt }()
					rr := xalTypedMatchRemExpr(rem0, bk, seenUng, scrutStr, origScrut, sk, vtRem, tsigs, tenv, jk)
					if (alHead(rr) == nil) {
						return alCons(nil, nil)
					} else {
						kres := xalKindJoin(jk, alHead(rr))
						if (kres == nil) {
							return alCons(nil, nil)
						} else {
							fallTy := xalKindLeanType(xalStripUtd(kres))
							garm := alCat("| ", pstr, " => (if _h_wg : ", alTail(gr), " then ", alTail(br), " else __xal_fall ())")
							cv := func() any {
								if alEq(bk, alSym("bool")) {
									return xalPatBoolLit(pat)
								} else if (alEq(pat, true) && pairp(bk) && alEq(alHead(bk), alSym("data"))) {
									return nil
								} else {
									return xalPatTopCtorCovered(pat, tenv)
								}
							}()
							isWildSyn := alOr(
								irref,
								func() any {
									return ((!alTruthy(fromOr)) && alEq(pat, true) && pairp(bk) && alEq(alHead(bk), alSym("data")))
								},
							)
							prevAllSyn := alAnd(
								(!(acc == nil)),
								func() any {
									return alOr(
										xalMatchCovCompleteP(bk, synCtors, synWild, tenv),
										func() any {
											return alAnd(
												pairp(bk),
												func() any {
													return alAnd(
														xalnTagP(bk, alSym("data")),
														func() any {
															return xalAdtPatsExhaustiveP(alHead(alTail(bk)), reverse(ungPats), tenv)
														},
													)
												},
											)
										},
									)
								},
							)
							if alTruthy(prevAllSyn) {
								return alCons(kres, alCat("(match ", scrutStr, " with ", xalJoin(reverse(acc), " "), ")"))
							} else if ((!(cv == nil)) && alHas(synCtors, cv)) {
								inner := alCat("(let __xal_fall : Unit → ", fallTy, " := fun (_ : Unit) => ", alTail(rr), "; (match ", scrutStr, " with ", garm, " | _ => __xal_fall ()))")
								return alCons(kres, xalTypedMatchWrapAcc(acc, scrutStr, bk, synCtors, synWild, tenv, inner))
							} else {
								syc2 := func() any { if (cv == nil) { return synCtors }; return alPut(synCtors, cv, true) }()
								allSyn := xalMatchCovCompleteP(bk, syc2, alOr(synWild, func() any { return isWildSyn }), tenv)
								arms := func() any { if alTruthy(allSyn) { return reverse(alCons(garm, acc)) }; return reverse(alCons("| _ => __xal_fall ()", alCons(garm, acc))) }()
								return alCons(kres, alCat("(let __xal_fall : Unit → ", fallTy, " := fun (_ : Unit) => ", alTail(rr), "; (match ", scrutStr, " with ", xalJoin(arms, " "), "))"))
							}
						}
					}
				}
			}(),
		)
	}
}

// Lower a guarded or-pattern and hoist its shared fallthrough outside all alternatives.
// local
func xalTypedMatchGuardedOr(clauses any, scrutStr any, origScrut any, sk any, vt any, tsigs any, tenv any, retK any, acc any, seenUng any, synCtors any, synWild any, bk any, pat any, guard any, body any, topOr any) any {
	alts := func() any { if alTruthy(topOr) { return xalOrPatFlatAlts(alTail(pat), nil) }; return xalDistPatOr(pat, 64) }()
	rem0 := alTail(clauses)
	if ((alts == nil) || (rem0 == nil)) {
		return alCons(nil, nil)
	} else {
		grRes := xalTypedMatchGuardAlts(alts, true, guard, body, scrutStr, sk, bk, vt, tsigs, tenv, retK)
		if (alHead(grRes) == nil) {
			return alCons(nil, nil)
		} else {
			gk := alHead(grRes)
			rr := xalTypedMatchRemExpr(rem0, bk, seenUng, scrutStr, origScrut, sk, vt, tsigs, tenv, gk)
			if (alHead(rr) == nil) {
				return alCons(nil, nil)
			} else {
				kres := xalKindJoin(gk, alHead(rr))
				if (kres == nil) {
					return alCons(nil, nil)
				} else {
					fallTy := xalKindLeanType(xalStripUtd(kres))
					gexpr := alCat("(let __xal_fall : Unit → ", fallTy, " := fun (_ : Unit) => ", alTail(rr), "; ", alTail(grRes), ")")
					return alCons(kres, xalTypedMatchWrapAcc(acc, scrutStr, bk, synCtors, synWild, tenv, gexpr))
				}
			}
		}
	}
}

// Lowers typed `match` clauses (including `:when` guards and `or` patterns) into an exhaustive Lean expression,
// hoisting guarded-arm continuations outside pattern binders so failed guards never read shadowed variables.
func xalTypedMatchClausesWith(clauses any, scrutStr any, origScrut any, sk any, vt any, tsigs any, tenv any, retK any, acc any, seenCtors any, seenUng any, covWild any, synCtors any, synWild any, ungPats any) any {
	bk := xalStripUtd(sk)
	if (clauses == nil) {
		covOk := alOr(
			xalMatchCovCompleteP(bk, seenCtors, covWild, tenv),
			func() any {
				return alAnd(
					pairp(bk),
					func() any {
						return alAnd(
							xalnTagP(bk, alSym("data")),
							func() any {
								return xalAdtPatsExhaustiveP(alHead(alTail(bk)), reverse(ungPats), tenv)
							},
						)
					},
				)
			},
		)
		if ((retK == nil) || (!alTruthy(covOk))) {
			return alCons(nil, nil)
		} else {
			return alCons(retK, alCat("(match ", scrutStr, " with ", xalJoin(reverse(acc), " "), ")"))
		}
	} else {
		item := alHead(clauses)
		cl := func() any { if vecp(item) { return alAt(item, 0) }; return item }()
		fromOr := func() any { if vecp(item) { return alAt(item, 1) }; return nil }()
		isLast := (alTail(clauses) == nil)
		sr := xalSplitMatchClause(cl)
		if ((alAt(sr, 0) == nil) || (alAt(sr, 4) == nil)) {
			return alCons(nil, nil)
		} else {
			pat := alAt(sr, 1)
			hasg := alAt(sr, 2)
			guard := alAt(sr, 3)
			body := alAt(sr, 4)
			topOr := alAnd(
				pairp(pat),
				func() any {
					return alAnd(xalProperListP(pat), func() any { return xalnTagP(pat, alSym("or")) })
				},
			)
			nestedOr := alAnd((!alTruthy(topOr)), func() any { return xalPatHasOrP(pat) })
			isOrPat := alOr(topOr, func() any { return nestedOr })
			if (alTruthy(isOrPat) && (hasg == nil)) {
				alts := func() any { if alTruthy(topOr) { return alTail(pat) }; return xalDistPatOr(pat, 64) }()
				if (alts == nil) {
					return alCons(nil, nil)
				} else {
					return xalTypedMatchClausesWith(
						xalMatchExpandOrTaggedRev(reverse(alts), alTail(cl), alTail(clauses)),
						scrutStr,
						origScrut,
						sk,
						vt,
						tsigs,
						tenv,
						retK,
						acc,
						seenCtors,
						seenUng,
						covWild,
						synCtors,
						synWild,
						ungPats,
					)
				}
			} else if (alTruthy(isOrPat) && (!(hasg == nil))) {
				return xalTypedMatchGuardedOr(
					clauses,
					scrutStr,
					origScrut,
					sk,
					vt,
					tsigs,
					tenv,
					retK,
					acc,
					seenUng,
					synCtors,
					synWild,
					bk,
					pat,
					guard,
					body,
					topOr,
				)
			} else if (!(hasg == nil)) {
				return xalTypedMatchGuardedArm(
					clauses,
					scrutStr,
					origScrut,
					sk,
					vt,
					tsigs,
					tenv,
					retK,
					acc,
					seenUng,
					synCtors,
					synWild,
					ungPats,
					bk,
					pat,
					guard,
					body,
					fromOr,
				)
			} else {
				return xalTypedMatchUnguardedArm(
					clauses,
					scrutStr,
					origScrut,
					sk,
					vt,
					tsigs,
					tenv,
					retK,
					acc,
					seenCtors,
					seenUng,
					covWild,
					synCtors,
					synWild,
					ungPats,
					bk,
					pat,
					body,
					fromOr,
					isLast,
					item,
				)
			}
		}
	}
}

// Translates a typed `match` expression into Lean `match`, binding non-symbol or shadowed guarded scrutinees in `__xal_tm`.
func xalTypedMatch(scrut any, clauses any, vt any, tsigs any, tenv any, expectedK any) any {
	if (clauses == nil) {
		return nil
	} else {
		rs := xalTypedExpr(scrut, vt, tsigs, tenv, nil, nil)
		if (rs == nil) {
			return nil
		} else {
			sstr := alTail(rs)
			tcls := xalTagMatchClauses(clauses, nil, nil)
			useLet := alOr(
				(!symbolp(scrut)),
				func() any {
					return alAnd(
						xalMatchClausesHaveGuardP(tcls),
						func() any {
							return xalMatchClausesBindSymP(tcls, scrut, xalTenvVmap(tenv))
						},
					)
				},
			)
			scId := func() any { if alTruthy(useLet) { return "__xal_tm" }; return sstr }()
			cr := func() any {
				if alTruthy(xalMatchHasUnsafeNestedCatchallP(tcls, tenv, map[any]any{})) {
					return alCons(nil, nil)
				} else {
					return xalTypedMatchClausesWith(
						tcls,
						scId,
						scrut,
						alHead(rs),
						vt,
						tsigs,
						tenv,
						expectedK,
						nil,
						map[any]any{},
						nil,
						nil,
						map[any]any{},
						nil,
						nil,
					)
				}
			}()
			if (alHead(cr) == nil) {
				return nil
			} else if alTruthy(useLet) {
				return alCons(alHead(cr), alCat("(let __xal_tm : ", xalKindLeanType(alHead(rs)), " := ", sstr, "; ", alTail(cr), ")"))
			} else {
				return cr
			}
		}
	}
}

// Identifies typed packed-vector and length-indexed boxed-vector kinds whose `(len v)` lowers to `Int.ofNat v.length`.
func xalTypedVecLenKindP(k any) any {
	return (alEq(k, alSym("i64vec")) ||
		alEq(k, alSym("f64vec")) ||
		alEq(k, alSym("f32vec")) ||
		alEq(k, alSym("i32vec")) ||
		alEq(k, alSym("u8vec")) ||
		alEq(k, alSym("bvec")))
}

// Wraps a translated non-optional value of kind `ik` into `(some ...)` when expected kind is `(opt ik)`.
func xalOptCoerceRes(r any, expK any) any {
	if (r == nil) {
		return nil
	} else if (alTruthy(xalOptKindP(expK)) &&
		(!alTruthy(xalOptKindP(xalStripUtd(alHead(r))))) &&
		alTruthy(xalKindBoundaryOkP(alHead(r), alHead(alTail(expK)), nil))) {
		return alCons(expK, alCat("(some ", alTail(r), ")"))
	} else {
		return r
	}
}

// Recognizes an `if` condition testing nullness of an `(opt ik)` variable in `vt`, returning `(vec var ik null-is-then)` or nil.
func xalOptIfVar(condE any, vt any) any {
	if (symbolp(condE) &&
		(!(condE == nil)) &&
		alHas(vt, condE) &&
		alTruthy(xalOptKindP(alGet(vt, condE)))) {
		return []any{condE, alHead(alTail(alGet(vt, condE))), nil}
	} else if (pairp(condE) &&
		alTruthy(xalProperListP(condE)) &&
		(xalProperListLen(condE) == 2) &&
		alEq(alHead(condE), alSym("null")) &&
		symbolp(alHead(alTail(condE))) &&
		alHas(vt, alHead(alTail(condE))) &&
		alTruthy(xalOptKindP(alGet(vt, alHead(alTail(condE)))))) {
		return []any{alHead(alTail(condE)), alHead(alTail(alGet(vt, alHead(alTail(condE))))), true}
	} else if (pairp(condE) &&
		alTruthy(xalProperListP(condE)) &&
		(xalProperListLen(condE) == 2) &&
		alEq(alHead(condE), alSym("not"))) {
		in := xalOptIfVar(alHead(alTail(condE)), vt)
		if (in == nil) {
			return nil
		} else {
			return []any{alAt(in, 0), alAt(in, 1), (!(alTruthy(alAt(in, 2))))}
		}
	} else {
		return nil
	}
}

// Translates an f32 operation's input, rounding integers to f32 before widening for the typed model.
func xalTypedAsFloat(expr any, vt any, tsigs any, tenv any) any {
	r := xalTypedExpr(expr, vt, tsigs, tenv, nil, alSym("float"))
	if (r == nil) {
		return nil
	} else if alTruthy(xalnTagP(r, alSym("float"))) {
		return alTail(r)
	} else if alTruthy(xalnTagP(r, alSym("int"))) {
		return alCat("(aIntToF32Float ", alTail(r), ")")
	} else {
		return nil
	}
}

// Translates literal `f32-vec-from-list` elements into Lean `Float` expressions rounded via `aF32Cast`.
func xalTypedFloatList(xs any, vt any, tsigs any, tenv any, acc any) any {
	if (xs == nil) {
		return alCons(true, reverse(acc))
	} else {
		s := xalTypedAsFloat(alHead(xs), vt, tsigs, tenv)
		if (s == nil) {
			return alCons(nil, nil)
		} else {
			return xalTypedFloatList(alTail(xs), vt, tsigs, tenv, alCons(alCat("(aF32Cast ", s, ")"), acc))
		}
	}
}

// Translates literal `i32`/`u8`-vec-from-list elements into Lean `Int` terms optionally wrapped with a range helper.
func xalTypedIntList(xs any, vt any, tsigs any, tenv any, wrapFn any, acc any) any {
	if (xs == nil) {
		return alCons(true, reverse(acc))
	} else {
		r := xalTypedExpr(alHead(xs), vt, tsigs, tenv, nil, alSym("int"))
		if ((r == nil) || (!(alTruthy(xalnTagP(r, alSym("int")))))) {
			return alCons(nil, nil)
		} else {
			return xalTypedIntList(
				alTail(xs),
				vt,
				tsigs,
				tenv,
				wrapFn,
				alCons(func() any { if (wrapFn == nil) { return alTail(r) }; return alCat("(", wrapFn, " ", alTail(r), ")") }(), acc),
			)
		}
	}
}

// Detects calls to typed user functions inside `and`/`or` tails so short-circuiting uses dependent `if _h :`.
func xalExprHasTsigsCallP(work any, tsigs any) any {
	if (work == nil) {
		return nil
	} else {
		e := alHead(work)
		rem := alTail(work)
		if vecp(e) {
			return xalExprHasTsigsCallP(rem, tsigs)
		} else if (!pairp(e)) {
			return xalExprHasTsigsCallP(rem, tsigs)
		} else {
			hd := alHead(e)
			if (symbolp(hd) && alEq(hd, alSym("quote"))) {
				return xalExprHasTsigsCallP(rem, tsigs)
			} else if (symbolp(hd) && alHas(tsigs, hd)) {
				return true
			} else {
				next := func() any { if alTruthy(xalProperListP(e)) { return xalRevAppend(e, rem) }; return rem }()
				return xalExprHasTsigsCallP(next, tsigs)
			}
		}
	}
}

// Emits short-circuiting `and` via nested dependent `if _h :` expressions so later clauses receive earlier refinements.
func xalTypedAndDep(args any, vt any, tsigs any, tenv any) any {
	if (args == nil) {
		return alCons(alSym("bool"), "true")
	} else if (alTail(args) == nil) {
		r := xalTypedExpr(alHead(args), vt, tsigs, tenv, nil, alSym("bool"))
		if alTruthy(xalBoolishP(r)) {
			return r
		} else {
			return nil
		}
	} else {
		r1 := xalTypedExpr(alHead(args), vt, tsigs, tenv, true, alSym("bool"))
		if (!alTruthy(xalBoolishP(r1))) {
			return nil
		} else {
			vt1 := xalVtAddNzFromPred(alHead(args), vt)
			r2 := xalTypedAndDep(alTail(args), vt1, tsigs, tenv)
			if (r2 == nil) {
				return nil
			} else {
				return alCons(alHead(r2), alCat("(if _h : ", alTail(r1), " then ", alTail(r2), " else false)"))
			}
		}
	}
}

// Emits short-circuiting `or` via nested dependent `if _h :` expressions, refining later clauses with negated tests.
func xalTypedOrDep(args any, vt any, tsigs any, tenv any) any {
	if (args == nil) {
		return alCons(alSym("bool"), "false")
	} else if (alTail(args) == nil) {
		r := xalTypedExpr(alHead(args), vt, tsigs, tenv, nil, alSym("bool"))
		if alTruthy(xalBoolishP(r)) {
			return r
		} else {
			return nil
		}
	} else {
		r1 := xalTypedExpr(alHead(args), vt, tsigs, tenv, true, alSym("bool"))
		if (!alTruthy(xalBoolishP(r1))) {
			return nil
		} else {
			vt1 := xalVtAddNzFromPred([]any{alSym("not"), alHead(args)}, vt)
			r2 := xalTypedOrDep(alTail(args), vt1, tsigs, tenv)
			if (r2 == nil) {
				return nil
			} else {
				return alCons(xalAndorKind(alSym("or"), []any{alHead(r1), alHead(r2)}), alCat("(if _h : ", alTail(r1), " then true else ", alTail(r2), ")"))
			}
		}
	}
}

// Evaluates parallel `let` initializers into sequential `__xal_pb_N` temps to preserve non-recursive scoping in Lean.
func xalEmitParLetTemps(pnames any, vstrs any, bstr any, idx any, tnames any) any {
	if (vstrs == nil) {
		return xalTypedLetStarEmit(pnames, reverse(tnames), bstr)
	} else {
		tn := alCat("__xal_pb_", alStr(idx))
		return alCat("(let ", tn, " := ", alHead(vstrs), "; ", xalEmitParLetTemps(pnames, alTail(vstrs), bstr, alWrap((idx + 1)), alCons(tn, tnames)), ")")
	}
}

// Translates an expression into native Lean typed syntax and taints untrusted `bool` results into `'tbool` (a newtype
// `<n>-p` predicate is canonical t/nil and stays `'bool`).
func xalTypedExpr(expr any, vt any, tsigs any, tenv any, propCtx any, expectedK any) any {
	ek := xalStripUtd(expectedK)
	r := xalTypedExprCore(expr, vt, tsigs, tenv, propCtx, ek)
	return xalOptCoerceRes(
		func() any {
			if (pairp(expr) &&
				symbolp(alHead(expr)) &&
				(!(alHas(vt, alHead(expr)))) &&
				(!(xalT21aPredNt(alHead(expr), xalTenvSmap(tenv)) == nil))) {
				return r
			} else {
				return xalTaintResult(expr, tsigs, r)
			}
		}(),
		ek,
	)
}

// Verify argument kinds and emit the selected ADT constructor.
// local
func xalTypedExprAdt(hd any, args any, len_2 any, vt any, tsigs any, tenv any, expectedK any, vmap any, smap any, dmap any) any {
	vi := alGet(vmap, hd)
	tname := alAt(vi, 0)
	vname := alAt(vi, 1)
	ftypes := alAt(vi, 3)
	tps := alAt(vi, 4)
	cname := alCat(xalLeanTypeIdent(tname), ".", xalLeanVariantIdent(vname))
	if (!(len_2 == xalProperListLen(ftypes))) {
		return nil
	} else if (tps == nil) {
		if alTruthy(xalAnyAvalFieldGuardedP(ftypes, nil, nil, smap, dmap)) {
			return nil
		} else {
			fkinds := xalFieldKindsList(ftypes, smap, dmap, nil)
			return xalLetOkNil(
				(astrs(xalTypedCallArgs(args, fkinds, vt, tsigs, tenv, nil)))(),
				alCons([]any{alSym("data"), tname, nil}, func() any { if (astrs == nil) { return cname }; return alCat("(", cname, " ", xalJoin(astrs, " "), ")") }()),
			)
		}
	} else {
		expTargs := func() any {
			if (pairp(expectedK) &&
				alTruthy(xalnTagP(expectedK, alSym("data"))) &&
				alEq(alHead(alTail(expectedK)), tname)) {
				return xalKindTargs(expectedK)
			} else {
				return nil
			}
		}()
		if (!(expTargs == nil)) {
			tpEnv := xalMakeTpEnv(tps, expTargs, map[any]any{})
			if alTruthy(xalAnyAvalFieldGuardedP(ftypes, tps, tpEnv, smap, dmap)) {
				return nil
			} else {
				fkinds := xalFieldKindsListIn(ftypes, tpEnv, smap, dmap, nil)
				return xalLetOkNil(
					(astrs(xalTypedCallArgs(args, fkinds, vt, tsigs, tenv, nil)))(),
					func() any {
						app := func() any { if (astrs == nil) { return cname }; return alCat(cname, " ", xalJoin(astrs, " ")) }()
						return alCons(expectedK, alCat("(", app, " : ", xalKindLeanType(expectedK), ")"))
					}(),
				)
			}
		} else {
			ir := xalTypedInferCtorArgs(args, ftypes, tps, map[any]any{}, vt, tsigs, tenv, nil)
			if (alHead(ir) == nil) {
				return nil
			} else {
				tpEnv := alHead(alTail(ir))
				astrs := alTail(alTail(ir))
				if alTruthy(xalAnyAvalFieldGuardedP(ftypes, tps, tpEnv, smap, dmap)) {
					return nil
				} else {
					return xalLetOkNil(
						(tr(xalResolveTargsFromMap(tps, tpEnv, nil)))(),
						func() any {
							rk := []any{alSym("data"), tname, tr}
							app := func() any { if (astrs == nil) { return cname }; return alCat(cname, " ", xalJoin(astrs, " ")) }()
							return alCons(rk, alCat("(", app, " : ", xalKindLeanType(rk), ")"))
						}(),
					)
				}
			}
		}
	}
}

// Check and emit structure construction, field reads, and functional updates.
// local
func xalTypedExprStruct(hd any, args any, len_2 any, vt any, tsigs any, tenv any, expectedK any, sop any, smap any, dmap any) any {
	opinfo := alGet(sop, hd)
	okind := alAt(opinfo, 0)
	sn := alAt(opinfo, 1)
	tps := alAt(opinfo, 4)
	if alEq(okind, alSym("make")) {
		ftypes := alAt(opinfo, 3)
		mkname := alCat(xalLeanTypeIdent(sn), ".mk")
		if (!(len_2 == xalProperListLen(ftypes))) {
			return nil
		} else if (tps == nil) {
			if alTruthy(xalAnyAvalFieldGuardedP(ftypes, nil, nil, smap, dmap)) {
				return nil
			} else {
				fkinds := xalFieldKindsList(ftypes, smap, dmap, nil)
				return xalLetOkNil(
					(astrs(xalTypedCallArgs(args, fkinds, vt, tsigs, tenv, nil)))(),
					alCons([]any{alSym("struct"), sn, nil}, func() any { if (astrs == nil) { return mkname }; return alCat("(", mkname, " ", xalJoin(astrs, " "), ")") }()),
				)
			}
		} else {
			expTargs := func() any {
				if (pairp(expectedK) &&
					alTruthy(xalnTagP(expectedK, alSym("struct"))) &&
					alEq(alHead(alTail(expectedK)), sn)) {
					return xalKindTargs(expectedK)
				} else {
					return nil
				}
			}()
			if (!(expTargs == nil)) {
				tpEnv := xalMakeTpEnv(tps, expTargs, map[any]any{})
				if alTruthy(xalAnyAvalFieldGuardedP(ftypes, tps, tpEnv, smap, dmap)) {
					return nil
				} else {
					fkinds := xalFieldKindsListIn(ftypes, tpEnv, smap, dmap, nil)
					return xalLetOkNil(
						(astrs(xalTypedCallArgs(args, fkinds, vt, tsigs, tenv, nil)))(),
						func() any {
							app := func() any { if (astrs == nil) { return mkname }; return alCat(mkname, " ", xalJoin(astrs, " ")) }()
							return alCons(expectedK, alCat("(", app, " : ", xalKindLeanType(expectedK), ")"))
						}(),
					)
				}
			} else {
				ir := xalTypedInferCtorArgs(args, ftypes, tps, map[any]any{}, vt, tsigs, tenv, nil)
				if (alHead(ir) == nil) {
					return nil
				} else {
					tpEnv := alHead(alTail(ir))
					astrs := alTail(alTail(ir))
					if alTruthy(xalAnyAvalFieldGuardedP(ftypes, tps, tpEnv, smap, dmap)) {
						return nil
					} else {
						return xalLetOkNil(
							(tr(xalResolveTargsFromMap(tps, tpEnv, nil)))(),
							func() any {
								rk := []any{alSym("struct"), sn, tr}
								app := func() any { if (astrs == nil) { return mkname }; return alCat(mkname, " ", xalJoin(astrs, " ")) }()
								return alCons(rk, alCat("(", app, " : ", xalKindLeanType(rk), ")"))
							}(),
						)
					}
				}
			}
		}
	} else if (alEq(okind, alSym("get")) && (len_2 == 1)) {
		r0 := xalTypedExpr(alHead(args), vt, tsigs, tenv, nil, nil)
		if ((r0 == nil) ||
			(!pairp(xalStripUtd(alHead(r0)))) ||
			(!(alTruthy(xalnTagP(xalStripUtd(alHead(r0)), alSym("struct"))))) ||
			(!(alEq(alHead(alTail(xalStripUtd(alHead(r0)))), sn)))) {
			return nil
		} else {
			tpEnv := xalMakeTpEnv(tps, xalKindTargs(xalStripUtd(alHead(r0))), map[any]any{})
			if alTruthy(xalAvalFieldGuardedP(alAt(opinfo, 3), tps, tpEnv, smap, dmap)) {
				return nil
			} else {
				fk0 := xalFieldTypeKindIn(alAt(opinfo, 3), tpEnv, smap, dmap)
				fk := func() any { if (tps == nil) { return fk0 }; return xalUtdKind(fk0) }()
				return alCons(fk, alCat(alTail(r0), ".", xalLeanIdent(alAt(opinfo, 2))))
			}
		}
	} else if (alEq(okind, alSym("set")) && (len_2 == 2)) {
		r0 := xalTypedExpr(nth(0, args), vt, tsigs, tenv, nil, nil)
		if ((r0 == nil) ||
			(!pairp(xalStripUtd(alHead(r0)))) ||
			(!(alTruthy(xalnTagP(xalStripUtd(alHead(r0)), alSym("struct"))))) ||
			(!(alEq(alHead(alTail(xalStripUtd(alHead(r0)))), sn)))) {
			return nil
		} else {
			tpEnv := xalMakeTpEnv(tps, xalKindTargs(xalStripUtd(alHead(r0))), map[any]any{})
			if alTruthy(xalAvalFieldGuardedP(alAt(opinfo, 3), tps, tpEnv, smap, dmap)) {
				return nil
			} else {
				fk := xalFieldTypeKindIn(alAt(opinfo, 3), tpEnv, smap, dmap)
				r1 := xalTypedExpr(nth(1, args), vt, tsigs, tenv, nil, fk)
				if ((!(r1 == nil)) && alTruthy(xalKindBoundaryOkP(alHead(r1), fk, true))) {
					return alCons(xalStripUtd(alHead(r0)), alCat("{ ", alTail(r0), " with ", xalLeanIdent(alAt(opinfo, 2)), " := ", alTail(r1), " }"))
				} else {
					return nil
				}
			}
		}
	} else {
		return nil
	}
}

// Check i64-vector operations against index, length, and element facts.
// local
func xalTypedExprI64Vectors(hd any, args any, len_2 any, vt any, tsigs any, tenv any, propCtx any, expectedK any, vmap any, sop any, smap any, dmap any) any {
	if alTruthy(xalT21cVecxOpP(hd)) {
		return xalT21cTypedExpr(hd, args, len_2, vt, tsigs, tenv, nil)
	} else if (alEq(hd, alSym("i64-vec-len")) && (len_2 == 1)) {
		r := xalTypedExpr(alHead(args), vt, tsigs, tenv, nil, alSym("i64vec"))
		if ((!(r == nil)) && alTruthy(xalnTagP(r, alSym("i64vec")))) {
			return alCons(alSym("int"), alCat("(aI64VecLenTyped ", alTail(r), ")"))
		} else {
			return nil
		}
	} else if (alEq(hd, alSym("i64-vec-make")) && (len_2 == 2)) {
		if (!(alTruthy(xalI64vecSafeP(alSym("i64-vec-make"), args, vt)))) {
			return nil
		} else {
			r0 := xalTypedExpr(nth(0, args), vt, tsigs, tenv, nil, alSym("int"))
			r1 := xalTypedExpr(nth(1, args), vt, tsigs, tenv, nil, alSym("int"))
			if ((!(r0 == nil)) &&
				(!(r1 == nil)) &&
				alTruthy(xalnTagP(r0, alSym("int"))) &&
				alTruthy(xalnTagP(r1, alSym("int")))) {
				return alCons(alSym("i64vec"), alCat("(aI64VecMakeTyped ", alTail(r0), " ", alTail(r1), ")"))
			} else {
				return nil
			}
		}
	} else if (alEq(hd, alSym("i64-vec-ref")) && (len_2 == 2)) {
		if (!(alTruthy(xalI64vecSafeP(alSym("i64-vec-ref"), args, vt)))) {
			return nil
		} else {
			r0 := xalTypedExpr(nth(0, args), vt, tsigs, tenv, nil, alSym("i64vec"))
			r1 := xalTypedExpr(nth(1, args), vt, tsigs, tenv, nil, alSym("int"))
			if ((!(r0 == nil)) &&
				(!(r1 == nil)) &&
				alTruthy(xalnTagP(r0, alSym("i64vec"))) &&
				alTruthy(xalnTagP(r1, alSym("int")))) {
				return alCons(alSym("int"), alCat("(aI64VecRefTyped ", alTail(r0), " ", alTail(r1), ")"))
			} else {
				return nil
			}
		}
	} else if (alEq(hd, alSym("i64-vec-set")) && (len_2 == 3)) {
		if (!(alTruthy(xalI64vecSafeP(alSym("i64-vec-set"), args, vt)))) {
			return nil
		} else {
			r0 := xalTypedExpr(nth(0, args), vt, tsigs, tenv, nil, alSym("i64vec"))
			r1 := xalTypedExpr(nth(1, args), vt, tsigs, tenv, nil, alSym("int"))
			r2 := xalTypedExpr(nth(2, args), vt, tsigs, tenv, nil, alSym("int"))
			if ((!(r0 == nil)) &&
				(!(r1 == nil)) &&
				(!(r2 == nil)) &&
				alTruthy(xalnTagP(r0, alSym("i64vec"))) &&
				alTruthy(xalnTagP(r1, alSym("int"))) &&
				alTruthy(xalnTagP(r2, alSym("int")))) {
				return alCons(alSym("i64vec"), alCat("(aI64VecSetTyped ", alTail(r0), " ", alTail(r1), " ", alTail(r2), ")"))
			} else {
				return nil
			}
		}
	} else if (alEq(hd, alSym("i64-vec-sum")) && (len_2 == 1)) {
		r := xalTypedExpr(alHead(args), vt, tsigs, tenv, nil, alSym("i64vec"))
		if ((!(r == nil)) && alTruthy(xalnTagP(r, alSym("i64vec")))) {
			return alCons(alSym("int"), alCat("(aSumInts ", alTail(r), ")"))
		} else {
			return nil
		}
	} else {
		return xalTypedExprF32Vectors(
			hd,
			args,
			len_2,
			vt,
			tsigs,
			tenv,
			propCtx,
			expectedK,
			vmap,
			sop,
			smap,
			dmap,
		)
	}
}

// Lower f32-vector construction and lane operations after typed bounds checks.
// local
func xalTypedExprF32Vectors(hd any, args any, len_2 any, vt any, tsigs any, tenv any, propCtx any, expectedK any, vmap any, sop any, smap any, dmap any) any {
	if (alEq(hd, alSym("f32-vec-len")) && (len_2 == 1)) {
		r := xalTypedExpr(alHead(args), vt, tsigs, tenv, nil, alSym("f32vec"))
		if ((!(r == nil)) && alTruthy(xalnTagP(r, alSym("f32vec")))) {
			return alCons(alSym("int"), alCat("(aF32VecLenTyped ", alTail(r), ")"))
		} else {
			return nil
		}
	} else if (alEq(hd, alSym("f32-vec-make")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("f32-vec-make"), args, vt)))) {
			return nil
		} else {
			r0 := xalTypedExpr(nth(0, args), vt, tsigs, tenv, nil, alSym("int"))
			s1 := xalTypedAsFloat(nth(1, args), vt, tsigs, tenv)
			if ((!(r0 == nil)) && alTruthy(xalnTagP(r0, alSym("int"))) && (!(s1 == nil))) {
				return alCons(alSym("f32vec"), alCat("(aF32VecMakeTyped ", alTail(r0), " ", s1, ")"))
			} else {
				return nil
			}
		}
	} else if (alEq(hd, alSym("f32-vec-from-list")) && (len_2 == 1)) {
		if (!(alTruthy(xalVecSafeP(alSym("f32-vec-from-list"), args, vt)))) {
			return nil
		} else {
			return xalLetOkNil(
				lr(xalLiteralListElems(alHead(args)))(fr(xalTypedFloatList(lr, vt, tsigs, tenv, nil))),
				alCons(alSym("f32vec"), alCat("[", xalJoin(fr, ", "), "]")),
			)
		}
	} else if (alEq(hd, alSym("f32-vec-ref")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("f32-vec-ref"), args, vt)))) {
			return nil
		} else {
			return xalnEmitBinop(
				xalTypedExpr(nth(0, args), vt, tsigs, tenv, nil, alSym("f32vec")),
				xalTypedExpr(nth(1, args), vt, tsigs, tenv, nil, alSym("int")),
				alSym("f32vec"),
				alSym("int"),
				alSym("float"),
				"(aF32VecRefTyped ",
			)
		}
	} else if (alEq(hd, alSym("f32-vec-set")) && (len_2 == 3)) {
		if (!(alTruthy(xalVecSafeP(alSym("f32-vec-set"), args, vt)))) {
			return nil
		} else {
			r0 := xalTypedExpr(nth(0, args), vt, tsigs, tenv, nil, alSym("f32vec"))
			r1 := xalTypedExpr(nth(1, args), vt, tsigs, tenv, nil, alSym("int"))
			s2 := xalTypedAsFloat(nth(2, args), vt, tsigs, tenv)
			if ((!(r0 == nil)) &&
				(!(r1 == nil)) &&
				(!(s2 == nil)) &&
				alTruthy(xalnTagP(r0, alSym("f32vec"))) &&
				alTruthy(xalnTagP(r1, alSym("int")))) {
				return alCons(alSym("f32vec"), alCat("(aF32VecSetTyped ", alTail(r0), " ", alTail(r1), " ", s2, ")"))
			} else {
				return nil
			}
		}
	} else if (alEq(hd, alSym("f32-vec-add")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("f32-vec-add"), args, vt)))) {
			return nil
		} else {
			return xalnEmitBinop(
				xalTypedExpr(nth(0, args), vt, tsigs, tenv, nil, alSym("f32vec")),
				xalTypedExpr(nth(1, args), vt, tsigs, tenv, nil, alSym("f32vec")),
				alSym("f32vec"),
				alSym("f32vec"),
				alSym("f32vec"),
				"(aF32VecAddTyped ",
			)
		}
	} else if (alEq(hd, alSym("f32-vec-scale")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("f32-vec-scale"), args, vt)))) {
			return nil
		} else {
			r0 := xalTypedExpr(nth(0, args), vt, tsigs, tenv, nil, alSym("f32vec"))
			s1 := xalTypedAsFloat(nth(1, args), vt, tsigs, tenv)
			if ((!(r0 == nil)) && alTruthy(xalnTagP(r0, alSym("f32vec"))) && (!(s1 == nil))) {
				return alCons(alSym("f32vec"), alCat("(aF32VecScaleTyped ", alTail(r0), " ", s1, ")"))
			} else {
				return nil
			}
		}
	} else if (alEq(hd, alSym("f32-vec-dot")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("f32-vec-dot"), args, vt)))) {
			return nil
		} else {
			return xalnEmitBinop(
				xalTypedExpr(nth(0, args), vt, tsigs, tenv, nil, alSym("f32vec")),
				xalTypedExpr(nth(1, args), vt, tsigs, tenv, nil, alSym("f32vec")),
				alSym("f32vec"),
				alSym("f32vec"),
				alSym("float"),
				"(aF32VecDotTyped ",
			)
		}
	} else if (alEq(hd, alSym("f32-vec-sum")) && (len_2 == 1)) {
		r := xalTypedExpr(alHead(args), vt, tsigs, tenv, nil, alSym("f32vec"))
		if ((!(r == nil)) && alTruthy(xalnTagP(r, alSym("f32vec")))) {
			return alCons(alSym("float"), alCat("(aF32VecSumTyped ", alTail(r), ")"))
		} else {
			return nil
		}
	} else {
		return xalTypedExprI32Vectors(
			hd,
			args,
			len_2,
			vt,
			tsigs,
			tenv,
			propCtx,
			expectedK,
			vmap,
			sop,
			smap,
			dmap,
		)
	}
}

// Lower signed narrow-vector operations in the unboxed model.
// local
func xalTypedExprI32Vectors(hd any, args any, len_2 any, vt any, tsigs any, tenv any, propCtx any, expectedK any, vmap any, sop any, smap any, dmap any) any {
	if (alEq(hd, alSym("i32-vec-len")) && (len_2 == 1)) {
		r := xalTypedExpr(alHead(args), vt, tsigs, tenv, nil, alSym("i32vec"))
		if ((!(r == nil)) && alTruthy(xalnTagP(r, alSym("i32vec")))) {
			return alCons(alSym("int"), alCat("(aI32VecLenTyped ", alTail(r), ")"))
		} else {
			return nil
		}
	} else if (alEq(hd, alSym("i32-vec-make")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("i32-vec-make"), args, vt)))) {
			return nil
		} else {
			return xalnEmitBinop(
				xalTypedExpr(nth(0, args), vt, tsigs, tenv, nil, alSym("int")),
				xalTypedExpr(nth(1, args), vt, tsigs, tenv, nil, alSym("int")),
				alSym("int"),
				alSym("int"),
				alSym("i32vec"),
				"(aI32VecMakeTyped ",
			)
		}
	} else if (alEq(hd, alSym("i32-vec-from-list")) && (len_2 == 1)) {
		if (!(alTruthy(xalVecSafeP(alSym("i32-vec-from-list"), args, vt)))) {
			return nil
		} else {
			return xalLetOkNil(
				lr(xalLiteralListElems(alHead(args)))(ir(xalTypedIntList(lr, vt, tsigs, tenv, "aI32Wrap", nil))),
				alCons(alSym("i32vec"), alCat("[", xalJoin(ir, ", "), "]")),
			)
		}
	} else if (alEq(hd, alSym("i32-vec-ref")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("i32-vec-ref"), args, vt)))) {
			return nil
		} else {
			return xalnEmitBinop(
				xalTypedExpr(nth(0, args), vt, tsigs, tenv, nil, alSym("i32vec")),
				xalTypedExpr(nth(1, args), vt, tsigs, tenv, nil, alSym("int")),
				alSym("i32vec"),
				alSym("int"),
				alSym("int"),
				"(aI32VecRefTyped ",
			)
		}
	} else if (alEq(hd, alSym("i32-vec-set")) && (len_2 == 3)) {
		if (!(alTruthy(xalVecSafeP(alSym("i32-vec-set"), args, vt)))) {
			return nil
		} else {
			r0 := xalTypedExpr(nth(0, args), vt, tsigs, tenv, nil, alSym("i32vec"))
			r1 := xalTypedExpr(nth(1, args), vt, tsigs, tenv, nil, alSym("int"))
			r2 := xalTypedExpr(nth(2, args), vt, tsigs, tenv, nil, alSym("int"))
			if ((!(r0 == nil)) &&
				(!(r1 == nil)) &&
				(!(r2 == nil)) &&
				alTruthy(xalnTagP(r0, alSym("i32vec"))) &&
				alTruthy(xalnTagP(r1, alSym("int"))) &&
				alTruthy(xalnTagP(r2, alSym("int")))) {
				return alCons(alSym("i32vec"), alCat("(aI32VecSetTyped ", alTail(r0), " ", alTail(r1), " ", alTail(r2), ")"))
			} else {
				return nil
			}
		}
	} else if (alEq(hd, alSym("i32-vec-add")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("i32-vec-add"), args, vt)))) {
			return nil
		} else {
			return xalnEmitBinop(
				xalTypedExpr(nth(0, args), vt, tsigs, tenv, nil, alSym("i32vec")),
				xalTypedExpr(nth(1, args), vt, tsigs, tenv, nil, alSym("i32vec")),
				alSym("i32vec"),
				alSym("i32vec"),
				alSym("i32vec"),
				"(aI32VecAddTyped ",
			)
		}
	} else if (alEq(hd, alSym("i32-vec-dot")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("i32-vec-dot"), args, vt)))) {
			return nil
		} else {
			return xalnEmitBinop(
				xalTypedExpr(nth(0, args), vt, tsigs, tenv, nil, alSym("i32vec")),
				xalTypedExpr(nth(1, args), vt, tsigs, tenv, nil, alSym("i32vec")),
				alSym("i32vec"),
				alSym("i32vec"),
				alSym("int"),
				"(aI32VecDotTyped ",
			)
		}
	} else if (alEq(hd, alSym("i32-vec-sum")) && (len_2 == 1)) {
		r := xalTypedExpr(alHead(args), vt, tsigs, tenv, nil, alSym("i32vec"))
		if ((!(r == nil)) && alTruthy(xalnTagP(r, alSym("i32vec")))) {
			return alCons(alSym("int"), alCat("(aSumInts ((", alTail(r), ").map aI32Wrap))"))
		} else {
			return nil
		}
	} else {
		return xalTypedExprU8Vectors(
			hd,
			args,
			len_2,
			vt,
			tsigs,
			tenv,
			propCtx,
			expectedK,
			vmap,
			sop,
			smap,
			dmap,
		)
	}
}

// Check byte-vector operations and the bounded start index of a search.
// local
func xalTypedExprU8Vectors(hd any, args any, len_2 any, vt any, tsigs any, tenv any, propCtx any, expectedK any, vmap any, sop any, smap any, dmap any) any {
	if (alEq(hd, alSym("u8-vec-len")) && (len_2 == 1)) {
		r := xalTypedExpr(alHead(args), vt, tsigs, tenv, nil, alSym("u8vec"))
		if ((!(r == nil)) && alTruthy(xalnTagP(r, alSym("u8vec")))) {
			return alCons(alSym("int"), alCat("(aU8VecLenTyped ", alTail(r), ")"))
		} else {
			return nil
		}
	} else if (alEq(hd, alSym("u8-vec-make")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("u8-vec-make"), args, vt)))) {
			return nil
		} else {
			return xalnEmitBinop(
				xalTypedExpr(nth(0, args), vt, tsigs, tenv, nil, alSym("int")),
				xalTypedExpr(nth(1, args), vt, tsigs, tenv, nil, alSym("int")),
				alSym("int"),
				alSym("int"),
				alSym("u8vec"),
				"(aU8VecMakeTyped ",
			)
		}
	} else if (alEq(hd, alSym("u8-vec-from-list")) && (len_2 == 1)) {
		if (!(alTruthy(xalVecSafeP(alSym("u8-vec-from-list"), args, vt)))) {
			return nil
		} else {
			return xalLetOkNil(
				lr(xalLiteralListElems(alHead(args)))(ir(xalTypedIntList(lr, vt, tsigs, tenv, "aU8Wrap", nil))),
				alCons(alSym("u8vec"), alCat("[", xalJoin(ir, ", "), "]")),
			)
		}
	} else if (alEq(hd, alSym("u8-vec-ref")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("u8-vec-ref"), args, vt)))) {
			return nil
		} else {
			return xalnEmitBinop(
				xalTypedExpr(nth(0, args), vt, tsigs, tenv, nil, alSym("u8vec")),
				xalTypedExpr(nth(1, args), vt, tsigs, tenv, nil, alSym("int")),
				alSym("u8vec"),
				alSym("int"),
				alSym("int"),
				"(aU8VecRefTyped ",
			)
		}
	} else if (alEq(hd, alSym("u8-vec-set")) && (len_2 == 3)) {
		if (!(alTruthy(xalVecSafeP(alSym("u8-vec-set"), args, vt)))) {
			return nil
		} else {
			r0 := xalTypedExpr(nth(0, args), vt, tsigs, tenv, nil, alSym("u8vec"))
			r1 := xalTypedExpr(nth(1, args), vt, tsigs, tenv, nil, alSym("int"))
			r2 := xalTypedExpr(nth(2, args), vt, tsigs, tenv, nil, alSym("int"))
			if ((!(r0 == nil)) &&
				(!(r1 == nil)) &&
				(!(r2 == nil)) &&
				alTruthy(xalnTagP(r0, alSym("u8vec"))) &&
				alTruthy(xalnTagP(r1, alSym("int"))) &&
				alTruthy(xalnTagP(r2, alSym("int")))) {
				return alCons(alSym("u8vec"), alCat("(aU8VecSetTyped ", alTail(r0), " ", alTail(r1), " ", alTail(r2), ")"))
			} else {
				return nil
			}
		}
	} else if (alEq(hd, alSym("u8-vec-find")) && (len_2 == 3)) {
		if (!(alTruthy(xalVecSafeP(alSym("u8-vec-find"), args, vt)))) {
			return nil
		} else {
			r0 := xalTypedExpr(nth(0, args), vt, tsigs, tenv, nil, alSym("u8vec"))
			r1 := xalTypedExpr(nth(1, args), vt, tsigs, tenv, nil, alSym("int"))
			r2 := xalTypedExpr(nth(2, args), vt, tsigs, tenv, nil, alSym("int"))
			if ((!(r0 == nil)) &&
				(!(r1 == nil)) &&
				(!(r2 == nil)) &&
				alTruthy(xalnTagP(r0, alSym("u8vec"))) &&
				alTruthy(xalnTagP(r1, alSym("int"))) &&
				alTruthy(xalnTagP(r2, alSym("int")))) {
				return alCons(alSym("int"), alCat("(aU8VecFindTyped ", alTail(r0), " ", alTail(r1), " ", alTail(r2), ")"))
			} else {
				return nil
			}
		}
	} else if (alEq(hd, alSym("u8-vec-sum")) && (len_2 == 1)) {
		r := xalTypedExpr(alHead(args), vt, tsigs, tenv, nil, alSym("u8vec"))
		if ((!(r == nil)) && alTruthy(xalnTagP(r, alSym("u8vec")))) {
			return alCons(alSym("int"), alCat("(aSumInts ((", alTail(r), ").map aU8Wrap))"))
		} else {
			return nil
		}
	} else {
		return xalTypedExprControl(hd, args, len_2, vt, tsigs, tenv, propCtx, expectedK, vmap, sop, smap, dmap)
	}
}

// Translate length tests and control flow with typed facts and proposition context.
// local
func xalTypedExprControl(hd any, args any, len_2 any, vt any, tsigs any, tenv any, propCtx any, expectedK any, vmap any, sop any, smap any, dmap any) any {
	if (alEq(hd, alSym("null")) && (len_2 == 1)) {
		r := xalTypedExpr(alHead(args), vt, tsigs, tenv, nil, nil)
		if (r == nil) {
			return nil
		} else if alTruthy(xalListKindP(alHead(r))) {
			em := alCat("(", alTail(r), ").isEmpty")
			return alCons(alSym("bool"), func() any { if alTruthy(propCtx) { return alCat(em, " = true") }; return em }())
		} else if alTruthy(xalOptKindP(alHead(r))) {
			em := alCat("(", alTail(r), ").isNone")
			return alCons(alSym("bool"), func() any { if alTruthy(propCtx) { return alCat(em, " = true") }; return em }())
		} else if (pairp(alHead(r)) && alEq(alHead(alHead(r)), alSym("rlist"))) {
			em := alCat("(", alTail(r), " = AVal.nil)")
			return alCons(alSym("bool"), func() any { if alTruthy(propCtx) { return em }; return alCat("(decide ", em, ")") }())
		} else {
			return nil
		}
	} else if ((alEq(hd, alSym("length")) ||
			alEq(hd, alSym("len")) ||
			alEq(hd, alSym("string-length")) ||
			alEq(hd, alSym("vec-len"))) &&
		(len_2 == 1)) {
		r := xalTypedExpr(alHead(args), vt, tsigs, tenv, nil, nil)
		if (r == nil) {
			return nil
		} else if (alTruthy(xalnTagP(r, alSym("str"))) &&
			(alEq(hd, alSym("len")) || alEq(hd, alSym("string-length")))) {
			return alCons(alSym("int"), alCat("(Int.ofNat (", alTail(r), ").length)"))
		} else if (alEq(hd, alSym("vec-len")) && alEq(alHead(r), alSym("bvec"))) {
			return alCons(alSym("int"), alCat("(Int.ofNat (", alTail(r), ").length)"))
		} else if (((alEq(hd, alSym("length")) || alEq(hd, alSym("len"))) && alTruthy(xalListKindP(alHead(r)))) ||
			(alEq(hd, alSym("len")) && alTruthy(xalTypedVecLenKindP(alHead(r))))) {
			return alCons(alSym("int"), alCat("(Int.ofNat (", alTail(r), ").length)"))
		} else if alTruthy(xalT18AvalKindP(alHead(r))) {
			return xalT18ExprDispatch(hd, args, len_2, vt, tsigs, tenv, propCtx, expectedK, nil)
		} else {
			return nil
		}
	} else if alEq(hd, alSym("and")) {
		if (len_2 == 0) {
			return alCons(alSym("bool"), "true")
		} else if (len_2 == 1) {
			r := xalTypedExpr(alHead(args), vt, tsigs, tenv, nil, alSym("bool"))
			if alTruthy(xalBoolishP(r)) {
				return r
			} else {
				return nil
			}
		} else if alTruthy(xalExprHasTsigsCallP(alTail(args), tsigs)) {
			return xalTypedAndDep(args, vt, tsigs, tenv)
		} else {
			ro := xalTypedBoolOperands(args, vt, tsigs, tenv, nil, nil)
			if (alHead(ro) == nil) {
				return nil
			} else {
				return alCons(xalAndorKind(alSym("and"), alAt(alTail(ro), 0)), xalFoldInfix("&&", alTail(alAt(alTail(ro), 1)), alHead(alAt(alTail(ro), 1))))
			}
		}
	} else if alEq(hd, alSym("or")) {
		if (len_2 == 0) {
			return alCons(alSym("bool"), "false")
		} else if (len_2 == 1) {
			r := xalTypedExpr(alHead(args), vt, tsigs, tenv, nil, alSym("bool"))
			if alTruthy(xalBoolishP(r)) {
				return r
			} else {
				return nil
			}
		} else if alTruthy(xalExprHasTsigsCallP(alTail(args), tsigs)) {
			return xalTypedOrDep(args, vt, tsigs, tenv)
		} else {
			ro := xalTypedBoolOperands(args, vt, tsigs, tenv, nil, nil)
			if (alHead(ro) == nil) {
				return nil
			} else {
				return alCons(xalAndorKind(alSym("or"), alAt(alTail(ro), 0)), xalFoldInfix("||", alTail(alAt(alTail(ro), 1)), alHead(alAt(alTail(ro), 1))))
			}
		}
	} else if (alEq(hd, alSym("if")) && (len_2 == 3)) {
		condE := nth(0, args)
		ov := xalOptIfVar(condE, vt)
		if (!(ov == nil)) {
			v := alAt(ov, 0)
			ik := alAt(ov, 1)
			nullThen := alAt(ov, 2)
			lv := xalLeanVar(v)
			eNone := func() any { if alTruthy(nullThen) { return nth(1, args) }; return nth(2, args) }()
			eSome := func() any { if alTruthy(nullThen) { return nth(2, args) }; return nth(1, args) }()
			vtSome := alPut(vt, v, ik)
			rn0 := xalTypedExpr(eNone, vt, tsigs, tenv, nil, expectedK)
			expS := func() any {
				if (!(expectedK == nil)) {
					return expectedK
				} else if (rn0 == nil) {
					return nil
				} else {
					return alHead(rn0)
				}
			}()
			rs := xalTypedExpr(eSome, vtSome, tsigs, tenv, nil, expS)
			rn := func() any { if ((rn0 == nil) && (!(rs == nil)) && (expectedK == nil)) { return xalTypedExpr(eNone, vt, tsigs, tenv, nil, alHead(rs)) }; return rn0 }()
			if ((!(rn == nil)) && (!(rs == nil)) && (!(xalKindJoin(alHead(rn), alHead(rs)) == nil))) {
				return alCons(xalKindJoin(alHead(rn), alHead(rs)), alCat("(match ", lv, " with | none => ", alTail(rn), " | some ", lv, " => ", alTail(rs), ")"))
			} else {
				return nil
			}
		} else {
			rc := xalTypedExpr(condE, vt, tsigs, tenv, true, alSym("bool"))
			vtT := xalVtAddNzFromPred(condE, vt)
			vtF := xalVtAddNzFromPred([]any{alSym("not"), condE}, vt)
			rt0 := xalTypedExpr(nth(1, args), vtT, tsigs, tenv, nil, expectedK)
			expB := func() any {
				if (!(expectedK == nil)) {
					return expectedK
				} else if (rt0 == nil) {
					return nil
				} else {
					return alHead(rt0)
				}
			}()
			rf := xalTypedExpr(nth(2, args), vtF, tsigs, tenv, nil, expB)
			rt := func() any { if ((rt0 == nil) && (!(rf == nil)) && (expectedK == nil)) { return xalTypedExpr(nth(1, args), vtT, tsigs, tenv, nil, alHead(rf)) }; return rt0 }()
			if ((!(rc == nil)) &&
				(!(rt == nil)) &&
				(!(rf == nil)) &&
				alTruthy(xalBoolishP(rc)) &&
				(!(xalKindJoin(alHead(rt), alHead(rf)) == nil))) {
				return alCons(xalKindJoin(alHead(rt), alHead(rf)), alCat("(if _h : ", alTail(rc), " then ", alTail(rt), " else ", alTail(rf), ")"))
			} else {
				return nil
			}
		}
	} else if (alEq(hd, alSym("progn")) || alEq(hd, alSym("with-arena"))) {
		return xalTypedProgn(args, vt, tsigs, tenv, expectedK)
	} else if alEq(hd, alSym("cond")) {
		return xalTypedCond(args, vt, tsigs, tenv, expectedK)
	} else if (alEq(hd, alSym("case")) && (len_2 >= 2)) {
		return xalTypedCase(alHead(args), alTail(args), vt, tsigs, tenv, expectedK)
	} else if (alEq(hd, alSym("match")) && (len_2 >= 2)) {
		return xalTypedMatch(alHead(args), alTail(args), vt, tsigs, tenv, expectedK)
	} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("par-let")) || alEq(hd, alSym("let*"))) &&
		(len_2 >= 2) &&
		alTruthy(xalProperListP(alHead(args)))) {
		seqP := alEq(hd, alSym("let*"))
		return xalLetOkNil(
			(info(xalTypedLetBinds(alHead(args), vt, tsigs, tenv, seqP, nil, nil, vt)))(),
			func() any {
				pnames := alAt(info, 0)
				vstrs := alAt(info, 1)
				vt2 := alAt(info, 2)
				rbody := xalTypedProgn(alTail(args), vt2, tsigs, tenv, expectedK)
				if (rbody == nil) {
					return nil
				} else if (alTruthy(seqP) || (pnames == nil) || (alTail(pnames) == nil)) {
					return alCons(alHead(rbody), xalTypedLetStarEmit(pnames, vstrs, alTail(rbody)))
				} else {
					return alCons(alHead(rbody), xalEmitParLetTemps(pnames, vstrs, alTail(rbody), 0, nil))
				}
			}(),
		)
	} else {
		return xalTypedExprCall(hd, args, len_2, vt, tsigs, tenv, propCtx, expectedK, vmap, sop, smap, dmap)
	}
}

// Resolve a constructor, structure operation, declared function signature, or Wave-T18 container/record op.
// local
func xalTypedExprCall(hd any, args any, len_2 any, vt any, tsigs any, tenv any, propCtx any, expectedK any, vmap any, sop any, smap any, dmap any) any {
	if ((!(vmap == nil)) && alHas(vmap, hd)) {
		return xalTypedExprAdt(hd, args, len_2, vt, tsigs, tenv, expectedK, vmap, smap, dmap)
	} else if ((!(sop == nil)) && alHas(sop, hd)) {
		return xalTypedExprStruct(hd, args, len_2, vt, tsigs, tenv, expectedK, sop, smap, dmap)
	} else if ((!(alHas(vt, hd))) && (!(xalT21aPredNt(hd, smap) == nil))) {
		return xalT21aTypedPred(xalT21aPredNt(hd, smap), args, vt, tsigs, tenv)
	} else if alHas(tsigs, hd) {
		sig := alGet(tsigs, hd)
		rk := alAt(sig, 0)
		pks := alAt(sig, 1)
		pvlens := alAt(sig, 2)
		if (!(alTruthy(xalCallVlensOkP(args, pvlens, vt, tsigs)))) {
			return nil
		} else {
			return xalLetOkNil(
				(ra(xalTypedCallArgs(args, pks, vt, tsigs, tenv, nil)))(),
				func() any {
					cname := alCat(xalLeanIdent(hd), "_typed")
					astrs := ra
					return alCons(rk, func() any { if (astrs == nil) { return cname }; return alCat("(", cname, " ", xalJoin(astrs, " "), ")") }())
				}(),
			)
		}
	} else {
		return xalT18ExprDispatch(hd, args, len_2, vt, tsigs, tenv, propCtx, expectedK, nil)
	}
}

// Core native typed translator lowering scalars, structs, ADTs, typed vectors, and control flow to Lean terms.
func xalTypedExprCore(expr any, vt any, tsigs any, tenv any, propCtx any, expectedK any) any {
	if numberp(expr) {
		return alCons(alSym("int"), xalLeanInt(expr))
	} else if alEq(expr, true) {
		return alCons(alSym("bool"), "true")
	} else if (expr == nil) {
		if alTruthy(xalOptKindP(expectedK)) {
			return alCons(expectedK, alCat("(none : ", xalKindLeanType(expectedK), ")"))
		} else if (pairp(expectedK) && alEq(alHead(expectedK), alSym("rlist"))) {
			return alCons(expectedK, "AVal.nil")
		} else {
			return alCons(alSym("bool"), "false")
		}
	} else if stringp(expr) {
		return alCons(alSym("str"), xalLeanBytes(expr))
	} else if (!(xalT12SymlitName(expr) == nil)) {
		return alCons(xalT12SymsetKind(expr), alCat("(AVal.sym ", xalLeanStr(xalT12SymlitName(expr)), ")"))
	} else if symbolp(expr) {
		k := alGet(vt, expr)
		if (!(k == nil)) {
			return alCons(k, xalLeanVar(expr))
		} else {
			vmap := xalTenvVmap(tenv)
			if ((!(vmap == nil)) && alHas(vmap, expr) && (alAt(alGet(vmap, expr), 2) == nil)) {
				vi := alGet(vmap, expr)
				tname := alAt(vi, 0)
				vname := alAt(vi, 1)
				tps := alAt(vi, 4)
				cname := alCat(xalLeanTypeIdent(tname), ".", xalLeanVariantIdent(vname))
				if (tps == nil) {
					return alCons([]any{alSym("data"), tname, nil}, cname)
				} else if (pairp(expectedK) &&
					alTruthy(xalnTagP(expectedK, alSym("data"))) &&
					alEq(alHead(alTail(expectedK)), tname)) {
					return alCons(expectedK, alCat("(", cname, " : ", xalKindLeanType(expectedK), ")"))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	} else if (!pairp(expr)) {
		return nil
	} else if (!symbolp(alHead(expr))) {
		return nil
	} else if (!alTruthy(xalProperListP(expr))) {
		return nil
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		len_2 := xalProperListLen(args)
		aop := xalTypedArithOp(hd)
		fxop := xalFxBinIntFn(hd)
		cop := xalTypedCmpOp(hd)
		fxOk := (!(alGet(vt, 19) == nil))
		vt_2 := func() any { if alTruthy(fxOk) { return alDel(vt, 19) }; return vt }()
		vmap := xalTenvVmap(tenv)
		sop := xalTenvSop(tenv)
		smap := xalTenvSmap(tenv)
		dmap := xalTenvDmap(tenv)
		if (!(aop == nil)) {
			if (alEqual(aop, "Int.fdiv") || alEqual(aop, "Int.fmod")) {
				if ((!(len_2 == 2)) || (!(alTruthy(xalDivDivisorSafeP(nth(1, args), vt_2, nil))))) {
					return nil
				} else {
					return xalLetOkNil(
						(ir(xalIntArgsTyped(args, vt_2, tsigs, tenv, nil, nil)))(),
						alCons(xalIntArithKind(alHead(ir)), xalIntArithTerm(aop, alHead(ir), alTail(ir))),
					)
				}
			} else if (len_2 == 0) {
				if alEqual(aop, "+") {
					return alCons(alSym("int"), "0")
				} else if alEqual(aop, "*") {
					return alCons(alSym("int"), "1")
				} else {
					return nil
				}
			} else if (len_2 == 1) {
				r := xalTypedExpr(alHead(args), vt_2, tsigs, tenv, nil, alSym("int"))
				if ((r == nil) || (!(alTruthy(xalnTagP(r, alSym("int"))) || alTruthy(xalUtdIntP(alHead(r)))))) {
					return nil
				} else if alEqual(aop, "-") {
					return alCons(alSym("int"), alCat("(0 - ", alTail(r), ")"))
				} else {
					return r
				}
			} else {
				return xalLetOkNil(
					(ir(xalIntArgsTyped(args, vt_2, tsigs, tenv, nil, nil)))(),
					alCons(xalIntArithKind(alHead(ir)), xalIntArithTerm(aop, alHead(ir), alTail(ir))),
				)
			}
		} else if (!(fxop == nil)) {
			if ((!alTruthy(fxOk)) && (!(alTruthy(xalFix61ExprListP(args, vt_2))))) {
				return nil
			} else {
				vtFx := alPut(vt_2, 19, true)
				if (alEq(hd, alSym("fx-")) && (len_2 == 1)) {
					r := xalTypedExpr(alHead(args), vtFx, tsigs, tenv, nil, alSym("int"))
					if ((r == nil) || (!(alTruthy(xalnTagP(r, alSym("int")))))) {
						return nil
					} else {
						return alCons(alSym("int"), alCat("(aFxSubInt 0 ", alTail(r), ")"))
					}
				} else if ((alEq(hd, alSym("fx+")) || alEq(hd, alSym("fx*"))) && (len_2 == 1)) {
					r := xalTypedExpr(alHead(args), vtFx, tsigs, tenv, nil, alSym("int"))
					if ((r == nil) || (!(alTruthy(xalnTagP(r, alSym("int")))))) {
						return nil
					} else {
						return alCons(alSym("int"), alCat("(aFxWrap ", alTail(r), ")"))
					}
				} else if alTruthy(xalFxDivOpP(hd)) {
					if ((!(len_2 == 2)) || (!(alTruthy(xalDivDivisorSafeP(nth(1, args), vt_2, true))))) {
						return nil
					} else {
						return xalLetOkNil(
							(rs(xalTypedExprList(args, vtFx, tsigs, tenv, alSym("int"), nil)))(),
							alCons(alSym("int"), xalFoldLeft(fxop, alTail(rs), alHead(rs))),
						)
					}
				} else if alTruthy(func() any { if alTruthy(xalIntBinOnlyOpP(hd)) { return (len_2 == 2) }; return (len_2 >= 2) }()) {
					return xalLetOkNil(
						(rs(xalTypedExprList(args, vtFx, tsigs, tenv, alSym("int"), nil)))(),
						alCons(alSym("int"), xalFoldLeft(fxop, alTail(rs), alHead(rs))),
					)
				} else {
					return nil
				}
			}
		} else if (!(cop == nil)) {
			if ((!(len_2 == 2)) || (alTruthy(xalFxCmpOpP(hd)) && (!(alTruthy(xalFix61ExprListP(args, vt_2)))))) {
				return nil
			} else {
				r0 := xalTypedExpr(nth(0, args), vt_2, tsigs, tenv, nil, nil)
				r1 := xalTypedExpr(nth(1, args), vt_2, tsigs, tenv, nil, nil)
				if ((!(r0 == nil)) &&
					(!(r1 == nil)) &&
					(alTruthy(xalIntOperandPairOkP(alHead(r0), alHead(r1), xalFxCmpOpP(hd))) ||
						(alEqual(alHead(r0), alHead(r1)) && alTruthy(xalT21aNtCmpKindP(hd, alHead(r0), tenv))))) {
					isFx := xalFxCmpOpP(hd)
					s0 := func() any { if alTruthy(isFx) { return alCat("(aFxWrap ", alTail(r0), ")") }; return xalT21aNtCmpTerm(alHead(r0), alTail(r0), tenv) }()
					s1 := func() any { if alTruthy(isFx) { return alCat("(aFxWrap ", alTail(r1), ")") }; return xalT21aNtCmpTerm(alHead(r1), alTail(r1), tenv) }()
					cmp := alCat(s0, " ", cop, " ", s1)
					return alCons(alSym("bool"), func() any { if alTruthy(propCtx) { return cmp }; return alCat("(decide (", cmp, "))") }())
				} else {
					return nil
				}
			}
		} else if (alEq(hd, alSym("eq")) || alEq(hd, alSym("equal"))) {
			if (!(len_2 == 2)) {
				return nil
			} else {
				r0a := xalTypedExpr(nth(0, args), vt_2, tsigs, tenv, nil, nil)
				r1 := func() any { if (!(r0a == nil)) { return xalTypedExpr(nth(1, args), vt_2, tsigs, tenv, nil, alHead(r0a)) }; return xalTypedExpr(nth(1, args), vt_2, tsigs, tenv, nil, nil) }()
				r0 := func() any { if ((r0a == nil) && (!(r1 == nil))) { return xalTypedExpr(nth(0, args), vt_2, tsigs, tenv, nil, alHead(r1)) }; return r0a }()
				if ((!(r0 == nil)) &&
					(!(r1 == nil)) &&
					(alTruthy(xalT12SymCmpOkP(alHead(r0), alHead(r1))) ||
						(alEqual(alHead(r0), alHead(r1)) && alTruthy(xalComparisonKindP(hd, alHead(r0), tenv))))) {
					cmp := alCat(xalT21aNtCmpTerm(alHead(r0), alTail(r0), tenv), " = ", xalT21aNtCmpTerm(alHead(r1), alTail(r1), tenv))
					return alCons(alSym("bool"), func() any { if alTruthy(propCtx) { return cmp }; return alCat("(decide (", cmp, "))") }())
				} else {
					return nil
				}
			}
		} else if alEq(hd, alSym("not")) {
			if (!(len_2 == 1)) {
				return nil
			} else {
				r := xalTypedExpr(alHead(args), vt_2, tsigs, tenv, nil, alSym("bool"))
				if alTruthy(xalBoolishP(r)) {
					return alCons(alSym("bool"), alCat("(!", alTail(r), ")"))
				} else {
					return nil
				}
			}
		} else {
			return xalTypedExprI64Vectors(
				hd,
				args,
				len_2,
				vt_2,
				tsigs,
				tenv,
				propCtx,
				expectedK,
				vmap,
				sop,
				smap,
				dmap,
			)
		}
	}
}

