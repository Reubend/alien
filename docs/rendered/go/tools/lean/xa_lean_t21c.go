// [Alien pure view (go) | 66 fns, 0 structs | 0 effectful]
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

// Surface parse node cap per linear length expression (Wave-T21 Section 4.2).
func xalT21cMaxNodes() int64 {
	return 32
}

// Surface parse nesting depth cap per linear length expression.
func xalT21cMaxDepth() int64 {
	return 8
}

// Distinct length variable cap per linear length expression.
func xalT21cMaxVars() int64 {
	return 8
}

// Surface literal and final canonical coefficient bound ([-1048576, 1048576]).
func xalT21cMaxLit() int64 {
	return 1048576
}

// Intermediate exact arithmetic work bound ([-2^30, 2^30]).
func xalT21cMaxWork() int64 {
	return 1073741824
}

// True when a type-position length expression is a compound list rather than an atom.
func xalT21cLinShapeP(x any) bool {
	return (pairp(x) &&
		alTruthy(xalProperListP(x)) &&
		symbolp(alHead(x)) &&
		(!(alHead(x) == nil)) &&
		(!(alEq(alHead(x), true))))
}

// Build a C10 fail-closed diagnostic for an unmodelled linear-length obligation.
func xalT21cC10(ctx string, reason string) struct{ Head bool; Tail any } {
	return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("Unmodelled length obligation in ", ctx, ": ", reason)}
}

// Test whether an exact integer lies within [-lim, lim].
// local
func xalT21cInBoundP(v any, lim int64) bool {
	return ((v >= (0 - lim)) && (v <= lim))
}

// Compare two symbols by lowercased string name.
// local
func xalT21cSymLtP(a AlSym, b AlSym) bool {
	sa := stringDowncase(alStr(a))
	sb := stringDowncase(alStr(b))
	return xalT12StrLtLoop(sa, sb, 0, alLen(sa), alLen(sb))
}

// Merge two sorted (sym . coeff) lists with exact addition, checking intermediate bounds.
// local
func xalT21cMergeTerms(as any, bs any, acc []any) struct{ Head bool; Tail any } {
	if ((as == nil) && (bs == nil)) {
		return struct{ Head bool; Tail any }{Head: true, Tail: reverse(acc)}
	} else if (as == nil) {
		return struct{ Head bool; Tail any }{Head: true, Tail: xalRevAppend(acc, bs)}
	} else if (bs == nil) {
		return struct{ Head bool; Tail any }{Head: true, Tail: xalRevAppend(acc, as)}
	} else {
		a := alHead(as)
		b := alHead(bs)
		va := alHead(a)
		vb := alHead(b)
		if alEq(va, vb) {
			c := (alTail(a) + alTail(b))
			if (!(alTruthy(xalT21cInBoundP(c, xalT21cMaxWork())))) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: "budget"}
			} else {
				return xalT21cMergeTerms(
					alTail(as),
					alTail(bs),
					func() any { if (c == 0) { return acc }; return alCons(alCons(va, c), acc) }(),
				)
			}
		} else if alTruthy(xalT21cSymLtP(va, vb)) {
			return xalT21cMergeTerms(alTail(as), bs, alCons(a, acc))
		} else {
			return xalT21cMergeTerms(as, alTail(bs), alCons(b, acc))
		}
	}
}

// Scale every coefficient in a term list by non-negative integer k.
// local
func xalT21cScaleTerms(ts any, k any, acc []any) struct{ Head bool; Tail any } {
	if (ts == nil) {
		return struct{ Head bool; Tail any }{Head: true, Tail: reverse(acc)}
	} else if (k == 0) {
		return struct{ Head bool; Tail any }{Head: true, Tail: nil}
	} else {
		c := (alTail(alHead(ts)) * k)
		if (!(alTruthy(xalT21cInBoundP(c, xalT21cMaxWork())))) {
			return struct{ Head bool; Tail any }{Head: nil, Tail: "budget"}
		} else {
			return xalT21cScaleTerms(alTail(ts), k, alCons(alCons(alHead(alHead(ts)), c), acc))
		}
	}
}

// Negate every coefficient in a term list, checking intermediate bounds.
// local
func xalT21cNegTerms(ts any, acc []any) struct{ Head bool; Tail any } {
	if (ts == nil) {
		return struct{ Head bool; Tail any }{Head: true, Tail: reverse(acc)}
	} else {
		c := (0 - alTail(alHead(ts)))
		if (!(alTruthy(xalT21cInBoundP(c, xalT21cMaxWork())))) {
			return struct{ Head bool; Tail any }{Head: nil, Tail: "budget"}
		} else {
			return xalT21cNegTerms(alTail(ts), alCons(alCons(alHead(alHead(ts)), c), acc))
		}
	}
}

// Add two canonical linear forms (c0 . terms) within intermediate work and variable caps.
// local
func xalT21cLinAdd(l1 any, l2 any) struct{ Head bool; Tail any } {
	c0 := (alHead(l1) + alHead(l2))
	if (!(alTruthy(xalT21cInBoundP(c0, xalT21cMaxWork())))) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: "budget"}
	} else {
		return xalLetOk(
			(ts(xalT21cMergeTerms(alTail(l1), alTail(l2), nil)))(),
			func() any { if (xalProperListLen(ts) > xalT21cMaxVars()) { return alCons(nil, "budget") }; return alCons(true, alCons(c0, ts)) }(),
		)
	}
}

// Subtract canonical linear form l2 from l1.
// local
func xalT21cLinSub(l1 any, l2 any) struct{ Head bool; Tail any } {
	c0 := (0 - alHead(l2))
	if (!(alTruthy(xalT21cInBoundP(c0, xalT21cMaxWork())))) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: "budget"}
	} else {
		return xalLetOk((nts(xalT21cNegTerms(alTail(l2), nil)))(), xalT21cLinAdd(l1, alCons(c0, nts)))
	}
}

// Scale canonical linear form l by non-negative integer k.
// local
func xalT21cLinScale(l any, k any) struct{ Head bool; Tail any } {
	c0 := (alHead(l) * k)
	if (!(alTruthy(xalT21cInBoundP(c0, xalT21cMaxWork())))) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: "budget"}
	} else {
		return xalLetOk((ts(xalT21cScaleTerms(alTail(l), k, nil)))(), alCons(true, alCons(c0, ts)))
	}
}

// Check that every final canonical coefficient lies within [-1048576, 1048576].
// local
func xalT21cCanonBoundsOkP(ts any) bool {
	if (ts == nil) {
		return true
	} else if (!(alTruthy(xalT21cInBoundP(alTail(alHead(ts)), xalT21cMaxLit())))) {
		return nil
	} else {
		return xalT21cCanonBoundsOkP(alTail(ts))
	}
}

// Parse + operands and accumulate their canonical sum and AST node count.
// local
func xalT21cParseSum(args any, tparams any, depth int64, nodes int64, acc any, root any) struct{ Head bool; Tail any } {
	if (args == nil) {
		return struct{ Head bool; Tail any }{Head: true, Tail: alCons(acc, nodes)}
	} else {
		return xalLetOk(
			(r(xalT21cParseRec(alHead(args), tparams, depth, nodes, root)))(),
			func() any {
				sr := xalT21cLinAdd(acc, alHead(r))
				if (alHead(sr) == nil) {
					return alCons(nil, alCat("Type error: length ", formatSexp(root), " exceeds the length budget"))
				} else {
					return xalT21cParseSum(alTail(args), tparams, depth, alTail(r), alTail(sr), root)
				}
			}(),
		)
	}
}

// Parse (* a b): at least one operand must be a non-negative integer literal within budget.
// local
func xalT21cParseMul(a any, b any, tparams any, depth int64, nodes int64, root any) struct{ Head bool; Tail any } {
	aLit := (numberp(a) && (!f64p(a)))
	bLit := (numberp(b) && (!f64p(b)))
	if ((!alTruthy(aLit)) && (!alTruthy(bLit))) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("Type error: nonlinear length ", formatSexp(root), ": a length may multiply a variable only by a non-negative integer literal")}
	} else if ((alTruthy(aLit) && (a < 0)) || (alTruthy(bLit) && (b < 0))) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("Type error: nonlinear length ", formatSexp(root), ": a length may multiply a variable only by a non-negative integer literal")}
	} else if ((alTruthy(aLit) && (a > xalT21cMaxLit())) || (alTruthy(bLit) && (b > xalT21cMaxLit()))) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("Type error: length ", formatSexp(root), " exceeds the length budget")}
	} else if alTruthy(aLit) {
		return xalLetOk(
			(r(xalT21cParseRec(b, tparams, depth, alWrap((nodes + 1)), root)))(),
			func() any {
				sr := xalT21cLinScale(alHead(r), a)
				if (alHead(sr) == nil) {
					return alCons(nil, alCat("Type error: length ", formatSexp(root), " exceeds the length budget"))
				} else {
					return alCons(true, alCons(alTail(sr), alTail(r)))
				}
			}(),
		)
	} else {
		return xalLetOk(
			(r(xalT21cParseRec(a, tparams, depth, alWrap((nodes + 1)), root)))(),
			func() any {
				sr := xalT21cLinScale(alHead(r), b)
				if (alHead(sr) == nil) {
					return alCons(nil, alCat("Type error: length ", formatSexp(root), " exceeds the length budget"))
				} else {
					return alCons(true, alCons(alTail(sr), alTail(r)))
				}
			}(),
		)
	}
}

// Recursively parse and fold one length expression under node and depth caps.
// local
func xalT21cParseRec(e any, tparams any, depth int64, nodes int64, root any) struct{ Head bool; Tail any } {
	n1 := alWrap((nodes + 1))
	if ((depth > xalT21cMaxDepth()) || (n1 > xalT21cMaxNodes())) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("Type error: length ", formatSexp(root), " exceeds the length budget")}
	} else if f64p(e) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("Type error: length ", formatSexp(root), " exceeds the length budget")}
	} else if numberp(e) {
		if (e < 0) {
			return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("Type error: length ", formatSexp(e), " is negative")}
		} else if (e > xalT21cMaxLit()) {
			return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("Type error: length ", formatSexp(root), " exceeds the length budget")}
		} else {
			return struct{ Head bool; Tail any }{Head: true, Tail: alCons(alCons(e, nil), n1)}
		}
	} else if (symbolp(e) && (!(e == nil)) && (!(alEq(e, true))) && (!(alEq(e, alSym("_"))))) {
		if (!(member(e, tparams) == nil)) {
			return struct{ Head bool; Tail any }{Head: true, Tail: alCons(alCons(0, []any{alCons(e, 1)}), n1)}
		} else {
			return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("Type error: undeclared length parameter ", alStr(e))}
		}
	} else if (!alTruthy(xalT21cLinShapeP(e))) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("Type error: invalid length expression ", formatSexp(e))}
	} else {
		op := alHead(e)
		args := alTail(e)
		argc := xalProperListLen(args)
		d1 := alWrap((depth + 1))
		if alEq(op, alSym("+")) {
			if ((argc < 2) || (argc > 8)) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("Type error: length ", formatSexp(root), " exceeds the length budget")}
			} else {
				return xalT21cParseSum(args, tparams, d1, n1, alCons(0, nil), root)
			}
		} else if alEq(op, alSym("-")) {
			if (!(argc == 2)) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("Type error: length ", formatSexp(root), " exceeds the length budget")}
			} else {
				return xalLetOk(
					(r1(xalT21cParseRec(nth(0, args), tparams, d1, n1, root)))(r2(xalT21cParseRec(nth(1, args), tparams, d1, alTail(r1), root))),
					func() any {
						sr := xalT21cLinSub(alHead(r1), alHead(r2))
						if (alHead(sr) == nil) {
							return alCons(nil, alCat("Type error: length ", formatSexp(root), " exceeds the length budget"))
						} else {
							return alCons(true, alCons(alTail(sr), alTail(r2)))
						}
					}(),
				)
			}
		} else if alEq(op, alSym("*")) {
			if (!(argc == 2)) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("Type error: length ", formatSexp(root), " exceeds the length budget")}
			} else {
				return xalT21cParseMul(nth(0, args), nth(1, args), tparams, d1, n1, root)
			}
		} else {
			return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("Type error: ", alStr(op), " is not a length operator; lengths use +, - and * by an integer literal")}
		}
	}
}

// Parse and canonicalize a surface length expression, enforcing final bounds and non-negative constants.
func xalT21cParseLin(expr any, tparams any) struct{ Head bool; Tail any } {
	return xalLetOk(
		(r(xalT21cParseRec(expr, tparams, 0, 0, expr)))(),
		func() any {
			lin := alHead(r)
			c0 := alHead(lin)
			ts := alTail(lin)
			if ((!(alTruthy(xalT21cInBoundP(c0, xalT21cMaxLit())))) ||
				(!alTruthy(xalT21cCanonBoundsOkP(ts))) ||
				(xalProperListLen(ts) > xalT21cMaxVars())) {
				return alCons(nil, alCat("Type error: length ", formatSexp(expr), " exceeds the length budget"))
			} else if ((ts == nil) && (c0 < 0)) {
				return alCons(nil, alCat("Type error: length ", formatSexp(expr), " is negative"))
			} else {
				return alCons(true, lin)
			}
		}(),
	)
}

// Collect all 0-arity type-parameter symbols from tmap for type-expression validation.
// local
func xalT21cTmapZeroSyms(ks any, tmap any, acc []any) []any {
	if (!pairp(ks)) {
		return acc
	} else {
		return xalT21cTmapZeroSyms(
			alTail(ks),
			tmap,
			func() any { if alTruthy(xalTmapEntryIsZeroP(alGet(tmap, alHead(ks)))) { return alCons(alHead(ks), acc) }; return acc }(),
		)
	}
}

// True when x is a valid compound linear length slot under tmap (admitted by xal-t12-vlen-slot-ok-p).
func xalT21cLinSlotOkP(x any, tmap any) bool {
	if (!alTruthy(xalT21cLinShapeP(x))) {
		return nil
	} else {
		tps := func() any { if (tmap == nil) { return nil }; return xalT21cTmapZeroSyms(mapKeys(tmap), tmap, nil) }()
		return (!(alHead(xalT21cParseLin(x, tps)) == nil))
	}
}

// True when a type expression contains a compound linear vector length anywhere (used to fail closed on let/mv-let).
func xalT21cTypeHasLinP(ty any) bool {
	if (!pairp(ty)) {
		return nil
	} else if (!alTruthy(xalProperListP(ty))) {
		return nil
	} else if alTruthy(func() any {
		p := xalT12VecTypeParts(ty)
		return alAnd((!(p == nil)), func() any { return xalT21cLinShapeP(alTail(p)) })
	}()) {
		return true
	} else {
		return xalT21cListHasLinP(alTail(ty))
	}
}

// True when any element of a type-argument list contains a compound linear vector length.
// local
func xalT21cListHasLinP(xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xalT21cTypeHasLinP(alHead(xs))) {
		return true
	} else {
		return xalT21cListHasLinP(alTail(xs))
	}
}

// True when a length slot is a literal, symbolic variable, or compound linear expression.
func xalT21cLenSlotKP(x any) bool {
	return ((!(xalVecLenLitP(x) == nil)) || alTruthy(xalT12LenSymP(x)) || alTruthy(xalT21cLinShapeP(x)))
}

// True when any parameter or return type has a compound length slot.
func xalT21cSigHasCompoundP(types any, rawret any) bool {
	if pairp(types) {
		p := xalT12VecTypeParts(alHead(types))
		if ((!(p == nil)) && alTruthy(xalT21cLinShapeP(alTail(p)))) {
			return true
		} else {
			return xalT21cSigHasCompoundP(alTail(types), rawret)
		}
	} else {
		p := xalT12VecTypeParts(rawret)
		return ((!(p == nil)) && alTruthy(xalT21cLinShapeP(alTail(p))))
	}
}

// True when canonical form c0 + sum(ci * vi) is syntactically non-negative.
// local
func xalT21cNonnegSynP(lin any) bool {
	return ((alHead(lin) >= 0) && alTruthy(xalT21cCoeffsNonnegP(alTail(lin))))
}

// True when every coefficient in a canonical term list is non-negative.
// local
func xalT21cCoeffsNonnegP(ts any) bool {
	if (ts == nil) {
		return true
	} else if (alTail(alHead(ts)) < 0) {
		return nil
	} else {
		return xalT21cCoeffsNonnegP(alTail(ts))
	}
}

// Build a positive Alien arithmetic term for (v . c) with c > 0 using anchor-expr.
// local
func xalT21cPosTermExpr(c any, aexpr any) any {
	if (c == 1) {
		return aexpr
	} else {
		return []any{alSym("*"), c, aexpr}
	}
}

// Partition canonical terms into positive and negated-negative Alien arithmetic operand lists.
// local
func xalT21cSplitExprTerms(ts any, amap map[any]any, pos []any, neg []any) struct{ Head any; Tail any } {
	if (ts == nil) {
		return struct{ Head any; Tail any }{Head: reverse(pos), Tail: reverse(neg)}
	} else {
		v := alHead(alHead(ts))
		c := alTail(alHead(ts))
		ae := alAt(alGet(amap, v), 2)
		if (c > 0) {
			return xalT21cSplitExprTerms(alTail(ts), amap, alCons(xalT21cPosTermExpr(c, ae), pos), neg)
		} else {
			return xalT21cSplitExprTerms(alTail(ts), amap, pos, alCons(xalT21cPosTermExpr((0 - c), ae), neg))
		}
	}
}

// Fold a non-empty list of Alien terms into binary + expressions.
// local
func xalT21cFoldPlus(xs any) any {
	if (xs == nil) {
		return 0
	} else if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return []any{alSym("+"), alHead(xs), xalT21cFoldPlus(alTail(xs))}
	}
}

// Instantiate a canonical linear form over the anchor map as an Alien arithmetic expression.
// local
func xalT21cSubstLin(lin any, amap map[any]any) any {
	c0 := alHead(lin)
	sp := xalT21cSplitExprTerms(alTail(lin), amap, nil, nil)
	pos0 := alHead(sp)
	neg0 := alTail(sp)
	pos := func() any { if (c0 > 0) { return alCons(c0, pos0) }; return pos0 }()
	neg := func() any { if (c0 < 0) { return alCons((0 - c0), neg0) }; return neg0 }()
	if ((pos == nil) && (neg == nil)) {
		return 0
	} else if (neg == nil) {
		return xalT21cFoldPlus(pos)
	} else if (pos == nil) {
		return []any{alSym("-"), 0, xalT21cFoldPlus(neg)}
	} else {
		return []any{alSym("-"), xalT21cFoldPlus(pos), xalT21cFoldPlus(neg)}
	}
}

// True when any nested (non-top-level) position carries a vector length slot (atomic or compound).
// local
func xalT21cNestedLenP(ty any, topP bool, tparams any) bool {
	if (!pairp(ty)) {
		return nil
	} else if (!alTruthy(xalProperListP(ty))) {
		return nil
	} else {
		parts := xalT12VecTypeParts(ty)
		if ((!(parts == nil)) &&
			(!alTruthy(topP)) &&
			((!(xalVecLenLitP(alTail(parts)) == nil)) ||
				alTruthy(xalT21cLinShapeP(alTail(parts))) ||
				(symbolp(alTail(parts)) && (!(member(alTail(parts), tparams) == nil))))) {
			return true
		} else if ((!(parts == nil)) && alTruthy(topP)) {
			if alEqual(alHead(parts), "vec") {
				return xalT21cNestedLenP(alHead(alTail(ty)), nil, tparams)
			} else {
				panic("non-exhaustive")
			}
		} else {
			return xalT21cNestedLenList(alTail(ty), tparams)
		}
	}
}

// Scan a type-argument list for nested vector length indices.
// local
func xalT21cNestedLenList(xs any, tparams any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xalT21cNestedLenP(alHead(xs), nil, tparams)) {
		return true
	} else {
		return xalT21cNestedLenList(alTail(xs), tparams)
	}
}

// Check that no parameter or return type carries a nested length index.
// local
func xalT21cCheckNoNested(types any, rawret any, tparams any) *string {
	if pairp(types) {
		if alTruthy(xalT21cNestedLenP(alHead(types), true, tparams)) {
			return "Type error: a length index is only allowed at the top level of a parameter or return type"
		} else {
			return xalT21cCheckNoNested(alTail(types), rawret, tparams)
		}
	} else if alTruthy(xalT21cNestedLenP(rawret, true, tparams)) {
		return "Type error: a length index is only allowed at the top level of a parameter or return type"
	} else {
		return nil
	}
}

// Parse every parameter's length slot into entries (vec pname fam op lin is-compound).
// local
func xalT21cCollectParamLens(names any, types any, tparams any, acc []any) struct{ Head bool; Tail any } {
	if ((!pairp(names)) || (!pairp(types))) {
		return struct{ Head bool; Tail any }{Head: true, Tail: reverse(acc)}
	} else {
		ty := alHead(types)
		parts := xalT12VecTypeParts(ty)
		if (parts == nil) {
			return xalT21cCollectParamLens(alTail(names), alTail(types), tparams, acc)
		} else {
			return xalLetOk(
				(lin(xalT21cParseLin(alTail(parts), tparams)))(),
				func() any {
					fam := alHead(parts)
					op := xalT12FamilyLenop(alHead(parts))
					return xalT21cCollectParamLens(
						alTail(names),
						alTail(types),
						tparams,
						alCons([]any{alHead(names), fam, op, lin, xalT21cLinShapeP(alTail(parts))}, acc),
					)
				}(),
			)
		}
	}
}

// Collect distinct length variables from all parsed parameter entries and an optional return lin.
// local
func xalT21cCollectAllLvs(pents any, retLin any, acc []any) []any {
	if pairp(pents) {
		return xalT21cCollectAllLvs(
			alTail(pents),
			retLin,
			xalT21cAddTermVars(alTail(alAt(alHead(pents), 3)), acc),
		)
	} else if (!(retLin == nil)) {
		return xalT21cAddTermVars(alTail(retLin), acc)
	} else {
		return reverse(acc)
	}
}

// Push variable names from a canonical term list onto acc without duplicates.
// local
func xalT21cAddTermVars(ts any, acc []any) []any {
	if (ts == nil) {
		return acc
	} else {
		v := alHead(alHead(ts))
		return xalT21cAddTermVars(
			alTail(ts),
			func() any { if (!(member(v, acc) == nil)) { return acc }; return alCons(v, acc) }(),
		)
	}
}

// Check whether any collected length variable clashes with an ordinary element/type variable position.
// local
func xalT21cCheckLvClashes(lvs any, types any, rawret any) *string {
	if (lvs == nil) {
		return nil
	} else if alTruthy(xalT12LenvarElemClash(types, alHead(lvs), rawret)) {
		return alCat("Type error: header parameter ", alStr(alHead(lvs)), " is used as both a length variable and an element type variable")
	} else {
		return xalT21cCheckLvClashes(alTail(lvs), types, rawret)
	}
}

// Count how many parameter length entries mention variable v.
// local
func xalT21cCountVarParams(pents any, v any, n int64) int64 {
	if (pents == nil) {
		return n
	} else {
		hasV := (!(assoc(v, alTail(alAt(alHead(pents), 3))) == nil))
		return xalT21cCountVarParams(
			alTail(pents),
			v,
			func() any { if alTruthy(hasV) { return alWrap((n + 1)) }; return n }(),
		)
	}
}

// Find leftmost atomic parameter (c0=0, terms=((v . 1))) for v, preferring modelled families.
// local
func xalT21cFindAtomicAnchor(pents any, v any, wantModelled bool) any {
	if (pents == nil) {
		return nil
	} else {
		e := alHead(pents)
		op := alAt(e, 2)
		lin := alAt(e, 3)
		ts := alTail(lin)
		isAtom := ((alHead(lin) == 0) &&
			pairp(ts) &&
			(alTail(ts) == nil) &&
			alEq(alHead(alHead(ts)), v) &&
			(alTail(alHead(ts)) == 1))
		if (alTruthy(isAtom) && ((!alTruthy(wantModelled)) || (!(op == nil)))) {
			return e
		} else {
			return xalT21cFindAtomicAnchor(alTail(pents), v, wantModelled)
		}
	}
}

// Find a unique self-anchor parameter for v: terms=((v . k)) with k >= 1 and v in no other param.
// local
func xalT21cFindSelfAnchor(pents any, v any) any {
	if (!(xalT21cCountVarParams(pents, v, 0) == 1)) {
		return nil
	} else {
		return xalT21cFindSelfAnchorLoop(pents, v)
	}
}

// Scan parameter entries for the unique single-variable linear entry mentioning v with k > 0.
// local
func xalT21cFindSelfAnchorLoop(pents any, v any) any {
	if (pents == nil) {
		return nil
	} else {
		e := alHead(pents)
		ts := alTail(alAt(e, 3))
		if (pairp(ts) && (alTail(ts) == nil) && alEq(alHead(alHead(ts)), v) && (alTail(alHead(ts)) > 0)) {
			return e
		} else {
			return xalT21cFindSelfAnchorLoop(alTail(pents), v)
		}
	}
}

// Resolve the anchor for one length variable v, failing closed with C10 when unmodelled.
// local
func xalT21cResolveOneAnchor(v any, pents any, ctx string) struct{ Head bool; Tail any } {
	modAt := xalT21cFindAtomicAnchor(pents, v, true)
	if (!(modAt == nil)) {
		return struct{ Head bool; Tail any }{Head: true, Tail: alCons([]any{alSym("atomic"), alAt(modAt, 0), []any{alAt(modAt, 2), alAt(modAt, 0)}}, nil)}
	} else {
		fltAt := xalT21cFindAtomicAnchor(pents, v, nil)
		if (!(fltAt == nil)) {
			return struct{ Head bool; Tail any }{Head: true, Tail: alCons([]any{alSym("float"), alAt(fltAt, 0), nil}, nil)}
		} else {
			sa := xalT21cFindSelfAnchor(pents, v)
			if (sa == nil) {
				return xalT21cC10(ctx, alCat("length variable ", alStr(v), " has no modelled anchor parameter"))
			} else {
				pname := alAt(sa, 0)
				op := alAt(sa, 2)
				lin := alAt(sa, 3)
				c0 := alHead(lin)
				k := alTail(alHead(alTail(lin)))
				if (k > 1) {
					return xalT21cC10(ctx, alCat("self-anchor for ", alStr(v), " requires divisibility by ", alStr(k)))
				} else if (op == nil) {
					return xalT21cC10(ctx, alCat("self-anchor for ", alStr(v), " depends on an unmodelled float lane"))
				} else {
					lt := []any{op, pname}
					aexpr := func() any {
						if (c0 == 0) {
							return lt
						} else if (c0 > 0) {
							return []any{alSym("-"), lt, c0}
						} else {
							return []any{alSym("+"), lt, (0 - c0)}
						}
					}()
					req := func() any { if (c0 > 0) { return []any{[]any{alSym(">="), lt, c0}} }; return nil }()
					return struct{ Head bool; Tail any }{Head: true, Tail: alCons([]any{alSym("self"), pname, aexpr}, req)}
				}
			}
		}
	}
}

// Resolve anchors for all length variables in a signature.
// local
func xalT21cBuildAnchors(lvs any, pents any, ctx string, amap map[any]any, reqs []any) struct{ Head bool; Tail any } {
	if (lvs == nil) {
		return struct{ Head bool; Tail any }{Head: true, Tail: alCons(amap, reverse(reqs))}
	} else {
		return xalLetOk(
			(r(xalT21cResolveOneAnchor(alHead(lvs), pents, ctx)))(),
			xalT21cBuildAnchors(
				alTail(lvs),
				pents,
				ctx,
				alPut(amap, alHead(lvs), alHead(r)),
				xalRevAppend(alTail(r), reqs),
			),
		)
	}
}

// Verify no variable in a canonical term list depends on a float-lane anchor.
// local
func xalT21cCheckNoFloatAnchor(ts any, amap map[any]any, ctx string) struct{ Head bool; Tail any } {
	if (ts == nil) {
		return struct{ Head bool; Tail any }{Head: true, Tail: nil}
	} else {
		v := alHead(alHead(ts))
		a := alGet(amap, v)
		if ((a == nil) || alEq(alAt(a, 0), alSym("float"))) {
			return xalT21cC10(
				ctx,
				alCat("length variable ", alStr(v), " depends on an unmodelled float-lane anchor"),
			)
		} else {
			return xalT21cCheckNoFloatAnchor(alTail(ts), amap, ctx)
		}
	}
}

// True when parameter entry e is the atomic or self anchor for its sole variable.
// local
func xalT21cIsAnchorParamP(e any, amap map[any]any) bool {
	ts := alTail(alAt(e, 3))
	v := func() any { if (pairp(ts) && (alTail(ts) == nil)) { return alHead(alHead(ts)) }; return nil }()
	a := func() any { if (v == nil) { return nil }; return alGet(amap, v) }()
	return ((!(a == nil)) && alEq(alAt(a, 1), alAt(e, 0)))
}

// Emit implicit linear entry preconditions for each parameter length entry.
// local
func xalT21cEmitParamFacts(pents any, amap map[any]any, ctx string, acc []any) struct{ Head bool; Tail any } {
	if (pents == nil) {
		return struct{ Head bool; Tail any }{Head: true, Tail: reverse(acc)}
	} else {
		e := alHead(pents)
		pname := alAt(e, 0)
		fam := alAt(e, 1)
		op := alAt(e, 2)
		lin := alAt(e, 3)
		isCmp := alAt(e, 4)
		if (op == nil) {
			if alTruthy(isCmp) {
				return xalT21cC10(ctx, alCat("compound length on unmodelled float lane ", fam))
			} else {
				return xalT21cEmitParamFacts(alTail(pents), amap, ctx, acc)
			}
		} else if ((alTail(lin) == nil) && (!alTruthy(isCmp))) {
			return xalT21cEmitParamFacts(alTail(pents), amap, ctx, acc)
		} else {
			return xalLetOk(
				(_f(xalT21cCheckNoFloatAnchor(alTail(lin), amap, ctx)))(),
				func() any {
					expr := xalT21cSubstLin(lin, amap)
					acc1 := func() any { if alTruthy(xalT21cIsAnchorParamP(e, amap)) { return acc }; return alCons([]any{alSym("="), []any{op, pname}, expr}, acc) }()
					acc2 := func() any { if (alTruthy(xalT21cNonnegSynP(lin)) || alTruthy(xalT21cIsAnchorParamP(e, amap))) { return acc1 }; return alCons([]any{alSym(">="), expr, 0}, acc1) }()
					return xalT21cEmitParamFacts(alTail(pents), amap, ctx, acc2)
				}(),
			)
		}
	}
}

// Emit implicit return length obligation and any return-only L >= 0 entry guard.
// local
func xalT21cEmitRetFacts(rawret any, retLin any, amap map[any]any, ctx string) struct{ Head bool; Tail any } {
	if (retLin == nil) {
		return struct{ Head bool; Tail any }{Head: true, Tail: alCons(nil, nil)}
	} else {
		parts := xalT12VecTypeParts(rawret)
		fam := alHead(parts)
		op := xalT12FamilyLenop(fam)
		isCmp := xalT21cLinShapeP(alTail(parts))
		if (op == nil) {
			return xalT21cC10(ctx, alCat("return length on unmodelled float lane ", fam))
		} else if ((alTail(retLin) == nil) && (!alTruthy(isCmp))) {
			return struct{ Head bool; Tail any }{Head: true, Tail: alCons(nil, nil)}
		} else {
			return xalLetOk(
				(_f(xalT21cCheckNoFloatAnchor(alTail(retLin), amap, ctx)))(),
				func() any {
					expr := xalT21cSubstLin(retLin, amap)
					req := func() any { if alTruthy(xalT21cNonnegSynP(retLin)) { return nil }; return []any{[]any{alSym(">="), expr, 0}} }()
					ens := []any{[]any{alSym("="), []any{op, alSym("result")}, expr}}
					return alCons(true, alCons(req, ens))
				}(),
			)
		}
	}
}

// Whole-signature Pillar C length-fact builder called from xal-t12-pass when a compound length appears.
func xalT21cVlenSigFacts(names any, types any, rawret any, tparams any, ctx string) struct{ Head bool; Tail any } {
	nestMsg := xalT21cCheckNoNested(types, rawret, tparams)
	if (!(nestMsg == nil)) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: nestMsg}
	} else {
		return xalLetOk(
			(pents(xalT21cCollectParamLens(names, types, tparams, nil)))(
				retLin(
					func() any {
						rp := xalT12VecTypeParts(rawret)
						if (rp == nil) {
							return alCons(true, nil)
						} else {
							return xalT21cParseLin(alTail(rp), tparams)
						}
					}(),
				),
			),
			func() any {
				lvs := xalT21cCollectAllLvs(pents, retLin, nil)
				clash := xalT21cCheckLvClashes(lvs, types, rawret)
				if (!(clash == nil)) {
					return alCons(nil, clash)
				} else {
					return xalLetOk(
						(ar(xalT21cBuildAnchors(lvs, pents, ctx, map[any]any{}, nil)))(
							preqs(xalT21cEmitParamFacts(pents, alHead(ar), ctx, nil)),
							rres(xalT21cEmitRetFacts(rawret, retLin, alHead(ar), ctx)),
						),
						alCons(true, alCons(xalAppendFast(alTail(ar), xalAppendFast(preqs, alHead(rres))), alTail(rres))),
					)
				}
			}(),
		)
	}
}

// Emit AVal definitions for vec-append, vec-push, vec-sub, vec-take, vec-drop and vec-tail.
// local
func xalEmitPreludeT21cAval() string {
	return bytesConcat(
		[]any{
			"@[simp] def aVecAppend : AVal -> AVal -> AVal\n",
			"  | AVal.vec xs, AVal.vec ys => if xs.length + ys.length ≤ 33554432 then AVal.vec (xs ++ ys) else AVal.err \"oob\"\n",
			"  | AVal.i64vec xs, AVal.i64vec ys => if xs.length + ys.length ≤ 33554432 then AVal.i64vec (xs ++ ys) else AVal.err \"oob\"\n",
			"  | AVal.i32vec xs, AVal.i32vec ys => if xs.length + ys.length ≤ 134217724 then AVal.i32vec (xs ++ ys) else AVal.err \"oob\"\n",
			"  | AVal.u8vec xs, AVal.u8vec ys => if xs.length + ys.length ≤ 268435456 then AVal.u8vec (xs ++ ys) else AVal.err \"oob\"\n",
			"  | AVal.f32vec xs, AVal.f32vec ys => if xs.length + ys.length ≤ 134217724 then AVal.f32vec (xs ++ ys) else AVal.err \"oob\"\n",
			"  | AVal.f64vec xs, AVal.f64vec ys => if xs.length + ys.length ≤ 33554432 then AVal.f64vec (xs ++ ys) else AVal.err \"oob\"\n",
			"  | _, _ => AVal.err \"type\"\n",
			"@[simp] def aVecPush : AVal -> AVal -> AVal\n",
			"  | AVal.vec xs, x => if xs.length + 1 ≤ 33554432 then AVal.vec (xs ++ [x]) else AVal.err \"oob\"\n",
			"  | AVal.i64vec xs, AVal.int n =>\n",
			"    if -9223372036854775808 ≤ n ∧ n ≤ 9223372036854775807 then\n",
			"      if xs.length + 1 ≤ 33554432 then AVal.i64vec (xs ++ [n]) else AVal.err \"oob\"\n",
			"    else AVal.err \"type\"\n",
			"  | AVal.i32vec xs, AVal.int n =>\n",
			"    if -2147483648 ≤ n ∧ n ≤ 2147483647 then\n",
			"      if xs.length + 1 ≤ 134217724 then AVal.i32vec (xs ++ [n]) else AVal.err \"oob\"\n",
			"    else AVal.err \"i32-range\"\n",
			"  | AVal.u8vec xs, AVal.int n =>\n",
			"    if 0 ≤ n ∧ n ≤ 255 then\n",
			"      if xs.length + 1 ≤ 268435456 then AVal.u8vec (xs ++ [n]) else AVal.err \"oob\"\n",
			"    else AVal.err \"u8-range\"\n",
			"  | AVal.f32vec xs, x =>\n",
			"    if aIsNum x then\n",
			"      if xs.length + 1 ≤ 134217724 then AVal.f32vec (xs ++ [aValToF32Bits x]) else AVal.err \"oob\"\n",
			"    else AVal.err \"type\"\n",
			"  | AVal.f64vec xs, x =>\n",
			"    if aIsNum x then\n",
			"      if xs.length + 1 ≤ 33554432 then AVal.f64vec (xs ++ [aValToF64Bits x]) else AVal.err \"oob\"\n",
			"    else AVal.err \"type\"\n",
			"  | _, _ => AVal.err \"type\"\n",
			"@[simp] def aVecSub : AVal -> AVal -> AVal -> AVal\n",
			"  | AVal.vec xs, AVal.int lo, AVal.int hi =>\n",
			"    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
			"  | AVal.i64vec xs, AVal.int lo, AVal.int hi =>\n",
			"    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.i64vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
			"  | AVal.i32vec xs, AVal.int lo, AVal.int hi =>\n",
			"    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.i32vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
			"  | AVal.u8vec xs, AVal.int lo, AVal.int hi =>\n",
			"    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.u8vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
			"  | AVal.f32vec xs, AVal.int lo, AVal.int hi =>\n",
			"    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.f32vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
			"  | AVal.f64vec xs, AVal.int lo, AVal.int hi =>\n",
			"    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.f64vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
			"  | _, _, _ => AVal.err \"type\"\n",
			"@[simp] def aVecTake (v k : AVal) : AVal := aVecSub v (AVal.int 0) k\n",
			"@[simp] def aVecDrop (v k : AVal) : AVal := aVecSub v k (aLen v)\n",
			"@[simp] def aVecTail (v : AVal) : AVal := aVecSub v (AVal.int 1) (aLen v)\n",
		},
	)
}

// Emit proved 0-sorry AVal length lemmas for aVecAppend, aVecPush and aVecSub.
// local
func xalEmitPreludeT21cAvalLemmas() string {
	return bytesConcat(
		[]any{
			"theorem aVecAppend_vec_len (xs ys : List AVal) (h : xs.length + ys.length ≤ 33554432) :\n",
			"    aLen (aVecAppend (AVal.vec xs) (AVal.vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
			"  simp [aVecAppend, h, aLen]\n",
			"theorem aVecAppend_i64_len (xs ys : List Int) (h : xs.length + ys.length ≤ 33554432) :\n",
			"    aLen (aVecAppend (AVal.i64vec xs) (AVal.i64vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
			"  simp [aVecAppend, h, aLen]\n",
			"theorem aVecAppend_i32_len (xs ys : List Int) (h : xs.length + ys.length ≤ 134217724) :\n",
			"    aLen (aVecAppend (AVal.i32vec xs) (AVal.i32vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
			"  simp [aVecAppend, h, aLen]\n",
			"theorem aVecAppend_u8_len (xs ys : List Int) (h : xs.length + ys.length ≤ 268435456) :\n",
			"    aLen (aVecAppend (AVal.u8vec xs) (AVal.u8vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
			"  simp [aVecAppend, h, aLen]\n",
			"theorem aVecPush_vec_len (xs : List AVal) (x : AVal) (h : xs.length + 1 ≤ 33554432) :\n",
			"    aLen (aVecPush (AVal.vec xs) x) = AVal.int (Int.ofNat xs.length + 1) := by\n",
			"  simp [aVecPush, h, aLen]\n",
			"theorem aVecPush_i64_len (xs : List Int) (n : Int)\n",
			"    (hr : -9223372036854775808 ≤ n ∧ n ≤ 9223372036854775807) (h : xs.length + 1 ≤ 33554432) :\n",
			"    aLen (aVecPush (AVal.i64vec xs) (AVal.int n)) = AVal.int (Int.ofNat xs.length + 1) := by\n",
			"  simp [aVecPush, hr, h, aLen]\n",
			"theorem aVecPush_i32_len (xs : List Int) (n : Int)\n",
			"    (hr : -2147483648 ≤ n ∧ n ≤ 2147483647) (h : xs.length + 1 ≤ 134217724) :\n",
			"    aLen (aVecPush (AVal.i32vec xs) (AVal.int n)) = AVal.int (Int.ofNat xs.length + 1) := by\n",
			"  simp [aVecPush, hr, h, aLen]\n",
			"theorem aVecPush_u8_len (xs : List Int) (n : Int)\n",
			"    (hr : 0 ≤ n ∧ n ≤ 255) (h : xs.length + 1 ≤ 268435456) :\n",
			"    aLen (aVecPush (AVal.u8vec xs) (AVal.int n)) = AVal.int (Int.ofNat xs.length + 1) := by\n",
			"  simp [aVecPush, hr, h, aLen]\n",
			"theorem aVecSub_vec_len (xs : List AVal) (lo hi : Int)\n",
			"    (h : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length) :\n",
			"    aLen (aVecSub (AVal.vec xs) (AVal.int lo) (AVal.int hi)) = AVal.int (hi - lo) := by\n",
			"  simp only [Int.ofNat_eq_natCast] at h; simp [aVecSub, h, aLen]; omega\n",
			"theorem aVecSub_i64_len (xs : List Int) (lo hi : Int)\n",
			"    (h : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length) :\n",
			"    aLen (aVecSub (AVal.i64vec xs) (AVal.int lo) (AVal.int hi)) = AVal.int (hi - lo) := by\n",
			"  simp only [Int.ofNat_eq_natCast] at h; simp [aVecSub, h, aLen]; omega\n",
		},
	)
}

// Emit proof-carrying checked typed vector operations and @[simp] .length lemmas discharged by omega.
// local
func xalEmitPreludeT21cChecked() string {
	return bytesConcat(
		[]any{
			"def aVecAppendChecked {α : Type} (cap : Int) (xs ys : List α)\n",
			"    (_h_size : Int.ofNat xs.length + Int.ofNat ys.length ≤ cap := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
			"  xs ++ ys\n",
			"@[simp] theorem aVecAppendChecked_length {α : Type} (cap : Int) (xs ys : List α)\n",
			"    (h : Int.ofNat xs.length + Int.ofNat ys.length ≤ cap) :\n",
			"    (aVecAppendChecked cap xs ys h).length = xs.length + ys.length := by\n",
			"  simp [aVecAppendChecked]\n",
			"def aVecPushChecked {α : Type} (cap : Int) (xs : List α) (x : α)\n",
			"    (_h_size : Int.ofNat xs.length + 1 ≤ cap := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
			"  xs ++ [x]\n",
			"@[simp] theorem aVecPushChecked_length {α : Type} (cap : Int) (xs : List α) (x : α)\n",
			"    (h : Int.ofNat xs.length + 1 ≤ cap) :\n",
			"    (aVecPushChecked cap xs x h).length = xs.length + 1 := by\n",
			"  simp [aVecPushChecked]\n",
			"def aVecPushIntChecked (cap lo hi : Int) (xs : List Int) (x : Int)\n",
			"    (_h_size : Int.ofNat xs.length + 1 ≤ cap := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega))\n",
			"    (_h_elem : lo ≤ x ∧ x ≤ hi := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List Int :=\n",
			"  xs ++ [x]\n",
			"@[simp] theorem aVecPushIntChecked_length (cap lo hi : Int) (xs : List Int) (x : Int)\n",
			"    (hs : Int.ofNat xs.length + 1 ≤ cap) (he : lo ≤ x ∧ x ≤ hi) :\n",
			"    (aVecPushIntChecked cap lo hi xs x hs he).length = xs.length + 1 := by\n",
			"  simp [aVecPushIntChecked]\n",
			"def aVecSubChecked {α : Type} (xs : List α) (lo hi : Int)\n",
			"    (_h_bounds : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
			"  (xs.drop lo.toNat).take (hi - lo).toNat\n",
			"@[simp] theorem aVecSubChecked_length {α : Type} (xs : List α) (lo hi : Int)\n",
			"    (h : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length) :\n",
			"    (aVecSubChecked xs lo hi h).length = (hi - lo).toNat := by\n",
			"  simp only [aVecSubChecked, List.length_take, List.length_drop]; simp only [Int.ofNat_eq_natCast] at *; omega\n",
			"def aVecTakeChecked {α : Type} (xs : List α) (k : Int)\n",
			"    (_h_bounds : 0 ≤ k ∧ k ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
			"  xs.take k.toNat\n",
			"@[simp] theorem aVecTakeChecked_length {α : Type} (xs : List α) (k : Int)\n",
			"    (h : 0 ≤ k ∧ k ≤ Int.ofNat xs.length) :\n",
			"    (aVecTakeChecked xs k h).length = k.toNat := by\n",
			"  simp only [aVecTakeChecked, List.length_take]; simp only [Int.ofNat_eq_natCast] at *; omega\n",
			"def aVecDropChecked {α : Type} (xs : List α) (k : Int)\n",
			"    (_h_bounds : 0 ≤ k ∧ k ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
			"  xs.drop k.toNat\n",
			"@[simp] theorem aVecDropChecked_length {α : Type} (xs : List α) (k : Int)\n",
			"    (h : 0 ≤ k ∧ k ≤ Int.ofNat xs.length) :\n",
			"    (aVecDropChecked xs k h).length = xs.length - k.toNat := by\n",
			"  simp only [aVecDropChecked, List.length_drop]\n",
			"def aVecTailChecked {α : Type} (xs : List α)\n",
			"    (_h_nonempty : 1 ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
			"  xs.drop 1\n",
			"@[simp] theorem aVecTailChecked_length {α : Type} (xs : List α)\n",
			"    (h : 1 ≤ Int.ofNat xs.length) :\n",
			"    (aVecTailChecked xs h).length = xs.length - 1 := by\n",
			"  simp only [aVecTailChecked, List.length_drop]\n",
		},
	)
}

// Concatenates all Pillar C prelude definitions and proved 0-sorry lemmas.
func xalEmitPreludeT21c() string {
	return bytesConcat([]any{xalEmitPreludeT21cAval(), xalEmitPreludeT21cAvalLemmas(), xalEmitPreludeT21cChecked()})
}

// Export list of all Pillar C prelude declarations re-exported into each self-test namespace.
func xalEmitPreludeT21cExports() string {
	return bytesConcat(
		[]any{
			" aVecAppend aVecPush aVecSub aVecTake aVecDrop aVecTail ",
			"aVecAppend_vec_len aVecAppend_i64_len aVecAppend_i32_len aVecAppend_u8_len ",
			"aVecPush_vec_len aVecPush_i64_len aVecPush_i32_len aVecPush_u8_len ",
			"aVecSub_vec_len aVecSub_i64_len ",
			"aVecAppendChecked aVecAppendChecked_length aVecPushChecked aVecPushChecked_length ",
			"aVecPushIntChecked aVecPushIntChecked_length aVecSubChecked aVecSubChecked_length ",
			"aVecTakeChecked aVecTakeChecked_length aVecDropChecked aVecDropChecked_length ",
			"aVecTailChecked aVecTailChecked_length",
		},
	)
}

// True when a typed function body contains a proof-carrying Pillar C checked vector call.
func xalT21cCheckedBodyP(s string) bool {
	return (alTruthy(xalStrContainsP(s, "aVecAppendChecked")) ||
		alTruthy(xalStrContainsP(s, "aVecPushChecked")) ||
		alTruthy(xalStrContainsP(s, "aVecPushIntChecked")) ||
		alTruthy(xalStrContainsP(s, "aVecSubChecked")) ||
		alTruthy(xalStrContainsP(s, "aVecTakeChecked")) ||
		alTruthy(xalStrContainsP(s, "aVecDropChecked")) ||
		alTruthy(xalStrContainsP(s, "aVecTailChecked")))
}

// True when op is one of the six Wave-T21 Pillar C vector builtins.
func xalT21cVecxOpP(op any) bool {
	return (alEq(op, alSym("vec-append")) ||
		alEq(op, alSym("vec-push")) ||
		alEq(op, alSym("vec-sub")) ||
		alEq(op, alSym("vec-take")) ||
		alEq(op, alSym("vec-drop")) ||
		alEq(op, alSym("vec-tail")))
}

// Maximum runtime vector length cap for a typed vector kind, or 0 for unmodelled/non-vector kinds.
// local
func xalT21cKindCap(k any) int64 {
	if (alEq(k, alSym("i64vec")) || alEq(k, alSym("bvec"))) {
		return xalI64vecMaxLen()
	} else if (alEq(k, alSym("i32vec")) || alEq(k, alSym("f32vec"))) {
		return xalI32vecMaxLen()
	} else if alEq(k, alSym("u8vec")) {
		return xalU8vecMaxLen()
	} else {
		return 0
	}
}

// True when k is one of the five modelled typed-vector kinds (f64vec fails closed with C10).
// local
func xalT21cModelledVecKindP(k any) bool {
	return (alEq(k, alSym("i64vec")) ||
		alEq(k, alSym("i32vec")) ||
		alEq(k, alSym("u8vec")) ||
		alEq(k, alSym("f32vec")) ||
		alEq(k, alSym("bvec")))
}

// Translate a subexpression in either contract mode (in-c = t) or typed-body mode (in-c = nil).
// local
func xalT21cSub(e any, vt any, tsigs any, tenv any, expK any, inC bool) any {
	if alTruthy(inC) {
		return xalContractTerm(e, vt, tsigs, tenv, expK)
	} else {
		return xalTypedExpr(e, vt, tsigs, tenv, nil, expK)
	}
}

// Lower (vec-push v x) onto the exact checked helper for each vector family.
// local
func xalT21cLowerPush(vExpr any, xExpr any, rv any, vt any, tsigs any, tenv any, inC bool) any {
	vk := alHead(rv)
	vs := alTail(rv)
	if alEq(vk, alSym("i64vec")) {
		rx := xalT21cSub(xExpr, vt, tsigs, tenv, alSym("int"), inC)
		if ((rx == nil) || (!(alTruthy(xalnTagP(rx, alSym("int")))))) {
			return nil
		} else if alTruthy(xalFix61ExprP(xExpr, vt)) {
			return alCons(alSym("i64vec"), alCat("(aVecPushChecked 33554432 ", vs, " ", alTail(rx), ")"))
		} else {
			return alCons(alSym("i64vec"), alCat("(aVecPushIntChecked 33554432 (-9223372036854775808) 9223372036854775807 ", vs, " ", alTail(rx), ")"))
		}
	} else if alEq(vk, alSym("i32vec")) {
		rx := xalT21cSub(xExpr, vt, tsigs, tenv, alSym("int"), inC)
		if ((rx == nil) || (!(alTruthy(xalnTagP(rx, alSym("int")))))) {
			return nil
		} else {
			return alCons(alSym("i32vec"), alCat("(aVecPushIntChecked 134217724 (-2147483648) 2147483647 ", vs, " ", alTail(rx), ")"))
		}
	} else if alEq(vk, alSym("u8vec")) {
		rx := xalT21cSub(xExpr, vt, tsigs, tenv, alSym("int"), inC)
		if ((rx == nil) || (!(alTruthy(xalnTagP(rx, alSym("int")))))) {
			return nil
		} else {
			return alCons(alSym("u8vec"), alCat("(aVecPushIntChecked 268435456 0 255 ", vs, " ", alTail(rx), ")"))
		}
	} else if alEq(vk, alSym("f32vec")) {
		fx := func() any { if alTruthy(inC) { return xalContractAsFloat(xExpr, vt, tsigs, tenv) }; return xalTypedAsFloat(xExpr, vt, tsigs, tenv) }()
		if (fx == nil) {
			return nil
		} else {
			return alCons(alSym("f32vec"), alCat("(aVecPushChecked 134217724 ", vs, " (aF32Cast ", fx, "))"))
		}
	} else if alEq(vk, alSym("bvec")) {
		rx := xalT21cSub(xExpr, vt, tsigs, tenv, nil, inC)
		if (rx == nil) {
			return nil
		} else {
			bx := xalT18Box(alHead(rx), alTail(rx))
			if (bx == nil) {
				return nil
			} else {
				return alCons(alSym("bvec"), alCat("(aVecPushChecked 33554432 ", vs, " ", bx, ")"))
			}
		}
	} else {
		return nil
	}
}

// Lower any of the six Pillar C vector builtins in typed expressions or contract terms.
func xalT21cTypedExpr(hd AlSym, args any, alen int64, vt any, tsigs any, tenv any, inC bool) any {
	if (alEq(hd, alSym("vec-append")) && (alen == 2)) {
		ra := xalT21cSub(nth(0, args), vt, tsigs, tenv, nil, inC)
		rb := xalT21cSub(nth(1, args), vt, tsigs, tenv, nil, inC)
		if ((!(ra == nil)) &&
			(!(rb == nil)) &&
			alEq(alHead(ra), alHead(rb)) &&
			alTruthy(xalT21cModelledVecKindP(alHead(ra)))) {
			return alCons(alHead(ra), alCat("(aVecAppendChecked ", alStr(xalT21cKindCap(alHead(ra))), " ", alTail(ra), " ", alTail(rb), ")"))
		} else {
			return nil
		}
	} else if (alEq(hd, alSym("vec-push")) && (alen == 2)) {
		rv := xalT21cSub(nth(0, args), vt, tsigs, tenv, nil, inC)
		if (rv == nil) {
			return nil
		} else {
			return xalT21cLowerPush(nth(0, args), nth(1, args), rv, vt, tsigs, tenv, inC)
		}
	} else if (alEq(hd, alSym("vec-sub")) && (alen == 3)) {
		rv := xalT21cSub(nth(0, args), vt, tsigs, tenv, nil, inC)
		rlo := xalT21cSub(nth(1, args), vt, tsigs, tenv, alSym("int"), inC)
		rhi := xalT21cSub(nth(2, args), vt, tsigs, tenv, alSym("int"), inC)
		if ((!(rv == nil)) &&
			alTruthy(xalT21cModelledVecKindP(alHead(rv))) &&
			(!(rlo == nil)) &&
			alTruthy(xalnTagP(rlo, alSym("int"))) &&
			(!(rhi == nil)) &&
			alTruthy(xalnTagP(rhi, alSym("int")))) {
			return alCons(alHead(rv), alCat("(aVecSubChecked ", alTail(rv), " ", alTail(rlo), " ", alTail(rhi), ")"))
		} else {
			return nil
		}
	} else if ((alEq(hd, alSym("vec-take")) || alEq(hd, alSym("vec-drop"))) && (alen == 2)) {
		rv := xalT21cSub(nth(0, args), vt, tsigs, tenv, nil, inC)
		rk := xalT21cSub(nth(1, args), vt, tsigs, tenv, alSym("int"), inC)
		if ((!(rv == nil)) &&
			alTruthy(xalT21cModelledVecKindP(alHead(rv))) &&
			(!(rk == nil)) &&
			alTruthy(xalnTagP(rk, alSym("int")))) {
			return alCons(alHead(rv), alCat("(", func() any { if alEq(hd, alSym("vec-take")) { return "aVecTakeChecked" }; return "aVecDropChecked" }(), " ", alTail(rv), " ", alTail(rk), ")"))
		} else {
			return nil
		}
	} else if (alEq(hd, alSym("vec-tail")) && (alen == 1)) {
		rv := xalT21cSub(nth(0, args), vt, tsigs, tenv, nil, inC)
		if ((!(rv == nil)) && alTruthy(xalT21cModelledVecKindP(alHead(rv)))) {
			return alCons(alHead(rv), alCat("(aVecTailChecked ", alTail(rv), ")"))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Infer the vector kind of a simple expression during the standalone safety audit.
// local
func xalT21cAuditVecKind(e any, vt any) any {
	if symbolp(e) {
		return alGet(vt, e)
	} else if (pairp(e) && alTruthy(xalProperListP(e)) && symbolp(alHead(e))) {
		h := alHead(e)
		if (alEq(h, alSym("i64-vec-make")) ||
			alEq(h, alSym("i64-vec-from-list")) ||
			alEq(h, alSym("i64-vec-set"))) {
			return alSym("i64vec")
		} else if (alEq(h, alSym("i32-vec-make")) ||
			alEq(h, alSym("i32-vec-from-list")) ||
			alEq(h, alSym("i32-vec-set")) ||
			alEq(h, alSym("i32-vec-add"))) {
			return alSym("i32vec")
		} else if (alEq(h, alSym("u8-vec-make")) ||
			alEq(h, alSym("u8-vec-from-list")) ||
			alEq(h, alSym("u8-vec-set")) ||
			alEq(h, alSym("u8-vec-set-u16")) ||
			alEq(h, alSym("u8-vec-set-u32")) ||
			alEq(h, alSym("u8-vec-set-u56")) ||
			alEq(h, alSym("u8-vec-copy")) ||
			alEq(h, alSym("u8-vec-fill"))) {
			return alSym("u8vec")
		} else if (alEq(h, alSym("f32-vec-make")) ||
			alEq(h, alSym("f32-vec-from-list")) ||
			alEq(h, alSym("f32-vec-set")) ||
			alEq(h, alSym("f32-vec-add")) ||
			alEq(h, alSym("f32-vec-scale"))) {
			return alSym("f32vec")
		} else if (alEq(h, alSym("f64-vec-make")) ||
			alEq(h, alSym("f64-vec-from-list")) ||
			alEq(h, alSym("f64-vec-set"))) {
			return alSym("f64vec")
		} else if (alTruthy(xalT21cVecxOpP(h)) && pairp(alTail(e))) {
			return xalT21cAuditVecKind(alHead(alTail(e)), vt)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Standalone safety audit for Pillar C vector builtins: fail closed C10 on f64-vec and obvious mismatches.
func xalT21cAuditVecxExpr(hd AlSym, args any, vt any, fnName string) struct{ Head bool; Tail any } {
	k0 := func() any { if pairp(args) { return xalT21cAuditVecKind(nth(0, args), vt) }; return nil }()
	k1 := func() any { if (pairp(args) && pairp(alTail(args))) { return xalT21cAuditVecKind(nth(1, args), vt) }; return nil }()
	if (alEq(k0, alSym("f64vec")) || (alEq(hd, alSym("vec-append")) && alEq(k1, alSym("f64vec")))) {
		return xalT21cC10(fnName, "f64-vec is an unmodelled float lane")
	} else if (alEq(hd, alSym("vec-append")) && (!(k0 == nil)) && (!(k1 == nil)) && (!(alEq(k0, k1)))) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("Lean verify error: vec-append family mismatch in ", fnName, ": ", alStr(k0), " vs ", alStr(k1))}
	} else if (alEq(hd, alSym("vec-push")) &&
		pairp(alTail(args)) &&
		(alEq(k0, alSym("i64vec")) ||
			alEq(k0, alSym("i32vec")) ||
			alEq(k0, alSym("u8vec")) ||
			alEq(k0, alSym("f32vec"))) &&
		(stringp(nth(1, args)) || (nth(1, args) == nil) || alEq(nth(1, args), true))) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("Lean verify error: vec-push element type mismatch in ", fnName, " for ", alStr(k0))}
	} else {
		return struct{ Head bool; Tail any }{Head: true, Tail: nil}
	}
}

// Propagate exact constant length for literal-length return checks (xal-expr-exact-vec-len).
func xalT21cExactVecLen(hd AlSym, args any, vt any, tsigs any) any {
	alen := xalProperListLen(args)
	if (alEq(hd, alSym("vec-append")) && (alen == 2)) {
		la := xalExprExactVecLen(nth(0, args), vt, tsigs)
		lb := xalExprExactVecLen(nth(1, args), vt, tsigs)
		if ((!(la == nil)) && (!(lb == nil))) {
			return (la + lb)
		} else {
			return nil
		}
	} else if (alEq(hd, alSym("vec-push")) && (alen == 2)) {
		lv := xalExprExactVecLen(nth(0, args), vt, tsigs)
		if (!(lv == nil)) {
			return (lv + 1)
		} else {
			return nil
		}
	} else if (alEq(hd, alSym("vec-sub")) && (alen == 3)) {
		lv := xalExprExactVecLen(nth(0, args), vt, tsigs)
		lo := xalExprIbound(nth(1, args), vt)
		hi := xalExprIbound(nth(2, args), vt)
		if ((!(lv == nil)) &&
			(!(alHead(lo) == nil)) &&
			alEqual(alHead(lo), alTail(lo)) &&
			(!(alHead(hi) == nil)) &&
			alEqual(alHead(hi), alTail(hi)) &&
			(alHead(lo) >= 0) &&
			(alHead(lo) <= alHead(hi)) &&
			(alHead(hi) <= lv)) {
			return (alHead(hi) - alHead(lo))
		} else {
			return nil
		}
	} else if (alEq(hd, alSym("vec-take")) && (alen == 2)) {
		lv := xalExprExactVecLen(nth(0, args), vt, tsigs)
		kb := xalExprIbound(nth(1, args), vt)
		if ((!(lv == nil)) &&
			(!(alHead(kb) == nil)) &&
			alEqual(alHead(kb), alTail(kb)) &&
			(alHead(kb) >= 0) &&
			(alHead(kb) <= lv)) {
			return alHead(kb)
		} else {
			return nil
		}
	} else if (alEq(hd, alSym("vec-drop")) && (alen == 2)) {
		lv := xalExprExactVecLen(nth(0, args), vt, tsigs)
		kb := xalExprIbound(nth(1, args), vt)
		if ((!(lv == nil)) &&
			(!(alHead(kb) == nil)) &&
			alEqual(alHead(kb), alTail(kb)) &&
			(alHead(kb) >= 0) &&
			(alHead(kb) <= lv)) {
			return (lv - alHead(kb))
		} else {
			return nil
		}
	} else if (alEq(hd, alSym("vec-tail")) && (alen == 1)) {
		lv := xalExprExactVecLen(nth(0, args), vt, tsigs)
		if ((!(lv == nil)) && (lv >= 1)) {
			return (lv - 1)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Compute (min-len . exact-len) for Pillar C vector builtins in xal-vec-known-len-range.
func xalT21cVecKnownLenRange(hd AlSym, args any, vt any) struct{ Head any; Tail any } {
	alen := xalProperListLen(args)
	if (alEq(hd, alSym("vec-append")) && (alen == 2)) {
		ra := xalVecKnownLenRange(nth(0, args), vt)
		rb := xalVecKnownLenRange(nth(1, args), vt)
		return struct{ Head any; Tail any }{Head: (alHead(ra) + alHead(rb)), Tail: func() any { if ((!(alTail(ra) == nil)) && (!(alTail(rb) == nil))) { return (alTail(ra) + alTail(rb)) }; return nil }()}
	} else if (alEq(hd, alSym("vec-push")) && (alen == 2)) {
		rv := xalVecKnownLenRange(nth(0, args), vt)
		return struct{ Head any; Tail any }{Head: (alHead(rv) + 1), Tail: func() any { if (!(alTail(rv) == nil)) { return (alTail(rv) + 1) }; return nil }()}
	} else if (alEq(hd, alSym("vec-tail")) && (alen == 1)) {
		rv := xalVecKnownLenRange(nth(0, args), vt)
		return struct{ Head any; Tail any }{Head: func() any { if (alHead(rv) >= 1) { return (alHead(rv) - 1) }; return 0 }(), Tail: func() any { if ((!(alTail(rv) == nil)) && (alTail(rv) >= 1)) { return (alTail(rv) - 1) }; return nil }()}
	} else {
		return struct{ Head any; Tail any }{Head: 0, Tail: nil}
	}
}

