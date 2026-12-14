// [Alien pure view (go) | 149 fns, 0 structs | 0 effectful]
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
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}

// Joins opaque `"__unk__"` with `other`, preserving closed union only when `other` carries a negative effect obligation or typed pid.
func xaGtypJoinUnk(d1 any, d2 any, subst any) any {
	if (alTruthy(xaGtypEffClaimNegP(d1, subst)) ||
		alTruthy(xaGtypEffClaimNegP(d2, subst)) ||
		alTruthy(xaGtypTypeHasTypedPidP(d1, subst)) ||
		alTruthy(xaGtypTypeHasTypedPidP(d2, subst))) {
		return xaGtypMkOrIn([]any{d1, d2}, subst)
	} else {
		return "__unk__"
	}
}

// True when two `"fn"` types should route through `xa-gtyp-join-fn`: always for matching arities, and under
// `--strict-types` for mismatched arities so incompatible joins fail closed instead of erasing to `any`.
// local
func xaGtypJoinFnOkP(d1 any, d2 any, subst any) any {
	return alAnd(
		pairp(d1),
		func() any {
			return alAnd(
				pairp(d2),
				func() any {
					return alAnd(
						alEqual(alHead(d1), "fn"),
						func() any {
							return alAnd(
								alEqual(alHead(d2), "fn"),
								func() any {
									return alOr(
										alEqual(xaListLen(nth(1, d1)), xaListLen(nth(1, d2))),
										func() any {
											return xaGtypSubstStrictP(subst)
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

// Explicit-stack gradual join of two types (bounded by 4x `xa-gtyp-size-lim` visited nodes): widens `(any, T)` to `any`,
// preserves explicit `(? T)`, joins `"nil"` via `xa-gtyp-join-nil-with`, joins `"values"`, `"g"`, `"fn"` and same-length
// heterogeneous vector literal slots element-wise, unifies `"uv"`s, rejects two differing nominal effect arguments outright
// (invariant), splits differing `(pid M)` to a closed union (`xa-gtyp-pid-split-p`), merges heterogeneous list literal
// element types (`xa-gtyp-het-list-join`), and otherwise keeps the side the other unifies into, bottom-filled.
func xaGtypJoinEval(t1 any, t2 any, kstk any, dyn any, n any, strictP any) any {
	n1 := (n + 1)
	_c := xaGtypSizeChkIn(n1, (4 * xaGtypSizeLim()), alHead(dyn))
	subst := alHead(dyn)
	d1 := xaGtypDerefRaw(t1, subst)
	d2 := xaGtypDerefRaw(t2, subst)
	if alEqual(d1, "__err__") {
		return xaGtypJoinCont(d2, kstk, dyn, n1, strictP)
	} else if alEqual(d2, "__err__") {
		return xaGtypJoinCont(d1, kstk, dyn, n1, strictP)
	} else if (alEqual(d1, "__unk__") || alEqual(d2, "__unk__")) {
		return xaGtypJoinCont(xaGtypJoinUnk(d1, d2, subst), kstk, dyn, n1, strictP)
	} else if (((d1 == nil) || alTruthy(xaGtypEaP(d1))) && pairp(d2) && alEqual(alHead(d2), "eff")) {
		return xaGtypJoinCont(d2, kstk, dyn, n1, strictP)
	} else if (((d2 == nil) || alTruthy(xaGtypEaP(d2))) && pairp(d1) && alEqual(alHead(d1), "eff")) {
		return xaGtypJoinCont(d1, kstk, dyn, n1, strictP)
	} else if (alTruthy(xaGtypEaP(d1)) || alTruthy(xaGtypEaP(d2))) {
		return xaGtypJoinCont(xaGtypJoinEa(d1, d2, subst), kstk, dyn, n1, strictP)
	} else if ((d1 == nil) || (d2 == nil)) {
		return xaGtypJoinCont(xaGtypJoinAnyClaim(d1, d2, subst), kstk, dyn, n1, strictP)
	} else if (alTruthy(xaGtypJaP(d1)) || alTruthy(xaGtypJaP(d2))) {
		return xaGtypJoinCont(xaGtypJoinJa(d1, d2, subst), kstk, dyn, n1, strictP)
	} else if alEqual(d1, "nil") {
		return xaGtypJoinCont(
			xaGtypJoinKeepNeg(xaGtypJoinNilWith(d2, strictP), d1, d2, subst),
			kstk,
			dyn,
			n1,
			strictP,
		)
	} else if alEqual(d2, "nil") {
		return xaGtypJoinCont(
			xaGtypJoinKeepNeg(xaGtypJoinNilWith(d1, strictP), d1, d2, subst),
			kstk,
			dyn,
			n1,
			strictP,
		)
	} else if (pairp(d1) && alEqual(alHead(d1), "?") && pairp(d2) && alEqual(alHead(d2), "?")) {
		return xaGtypJoinEval(
			nth(1, d1),
			nth(1, d2),
			alCons([]any{4, alAnd(xaNthSafe(2, d1), func() any { return xaNthSafe(2, d2) })}, kstk),
			dyn,
			n1,
			strictP,
		)
	} else if (pairp(d1) && alEqual(alHead(d1), "?")) {
		return xaGtypJoinEval(nth(1, d1), d2, alCons([]any{4, xaNthSafe(2, d1)}, kstk), dyn, n1, strictP)
	} else if (pairp(d2) && alEqual(alHead(d2), "?")) {
		return xaGtypJoinEval(d1, nth(1, d2), alCons([]any{4, xaNthSafe(2, d2)}, kstk), dyn, n1, strictP)
	} else if (pairp(d1) && alEqual(alHead(d1), "values") && pairp(d2) && alEqual(alHead(d2), "values")) {
		a1 := nth(1, d1)
		a2 := nth(1, d2)
		expl := ((!(xaNthSafe(2, d1) == nil)) || (!(xaNthSafe(2, d2) == nil)))
		if ((a1 == nil) && (a2 == nil)) {
			return xaGtypJoinCont(
				func() any { if alTruthy(expl) { return []any{"values", nil, true} }; return []any{"values", nil} }(),
				kstk,
				dyn,
				n1,
				strictP,
			)
		} else if (pairp(a1) && alEqual(xaListLen(a1), xaListLen(a2))) {
			return xaGtypJoinEval(
				alHead(a1),
				alHead(a2),
				alCons([]any{3, nil, alTail(a1), alTail(a2), expl}, kstk),
				dyn,
				n1,
				strictP,
			)
		} else {
			return xaGtypJoinCont(xaGtypJoinKeepNeg(nil, d1, d2, subst), kstk, dyn, n1, strictP)
		}
	} else if ((pairp(d1) && alEqual(alHead(d1), "values")) || (pairp(d2) && alEqual(alHead(d2), "values"))) {
		return xaGtypJoinCont(xaGtypJoinKeepNeg(nil, d1, d2, subst), kstk, dyn, n1, strictP)
	} else if ((pairp(d1) && alEqual(alHead(d1), "uv")) || (pairp(d2) && alEqual(alHead(d2), "uv"))) {
		ur := xaGtypUnifyOne(d1, d2, dyn)
		if alTruthy(alHead(ur)) {
			return xaGtypJoinCont(xaGtypResolveEval(d1, alHead(alTail(ur)), nil), kstk, alTail(ur), n1, strictP)
		} else {
			return xaGtypJoinCont(xaGtypJoinKeepNeg(nil, d1, d2, subst), kstk, dyn, n1, strictP)
		}
	} else if (alTruthy(xaGtrecTermP(d1)) || alTruthy(xaGtrecTermP(d2))) {
		jr := xaGtrecJoin(d1, d2, dyn, strictP)
		return xaGtypJoinCont(
			xaGtypJoinKeepNeg(alHead(jr), d1, d2, alHead(alTail(jr))),
			kstk,
			alTail(jr),
			n1,
			strictP,
		)
	} else if (pairp(d1) && alEqual(alHead(d1), "eff") && pairp(d2) && alEqual(alHead(d2), "eff")) {
		if alEqual(xaGtypFmtEff(d1), xaGtypFmtEff(d2)) {
			return xaGtypJoinCont(d1, kstk, dyn, n1, strictP)
		} else {
			panic(alCat("Type error: branches disagree on the invariant effect argument ", alCat(xaGtypFmtEff(d1), alCat(" vs ", xaGtypFmtEff(d2)))))
		}
	} else if (alTruthy(strictP) && alTruthy(xaGtypPidGradualPairP(d1, d2))) {
		return xaGtypJoinCont(xaGtypPidStrictJoin(d1, d2), kstk, dyn, n1, strictP)
	} else if (alTruthy(xaGtypOrP(d1)) || alTruthy(xaGtypOrP(d2)) || (!(xaSymJoinGen(d1, d2) == nil))) {
		return xaGtypJoinCont(xaSymJoinOr(d1, d2, subst), kstk, dyn, n1, strictP)
	} else if (alTruthy(xaGtypVnP(d1)) || alTruthy(xaGtypVnP(d2))) {
		return xaGtypJoinCont(
			xaGtypJoinKeepNeg(xaGtypJoinVn(d1, d2, subst), d1, d2, subst),
			kstk,
			dyn,
			n1,
			strictP,
		)
	} else if (stringp(d1) && stringp(d2)) {
		return xaGtypJoinCont(xaGtypJoinStrsStrict(d1, d2, subst), kstk, dyn, n1, strictP)
	} else if (pairp(d1) && pairp(d2) && alEqual(alHead(d1), "tp") && alEqual(alHead(d2), "tp")) {
		return xaGtypJoinCont(
			xaGtypJoinKeepNeg(xaGtypJoinTpTp(d1, d2, subst), d1, d2, subst),
			kstk,
			dyn,
			n1,
			strictP,
		)
	} else if ((xaGtypSubstStrictP(subst) == nil) &&
		((alTruthy(xaGtypVecTpP(d1)) && alTruthy(xaGtypVecAnyP(d2, subst))) ||
			(alTruthy(xaGtypVecTpP(d2)) && alTruthy(xaGtypVecAnyP(d1, subst))))) {
		return xaGtypJoinCont(xaGtypJoinKeepNeg("vec", d1, d2, subst), kstk, dyn, n1, strictP)
	} else if (alTruthy(xaGtypTpScalarRefP(xaGtypTpRefKind(d1))) && alEqual(xaGtypTpRefKind(d1), d2)) {
		return xaGtypJoinCont(d2, kstk, dyn, n1, strictP)
	} else if (alTruthy(xaGtypTpScalarRefP(xaGtypTpRefKind(d2))) && alEqual(xaGtypTpRefKind(d2), d1)) {
		return xaGtypJoinCont(d1, kstk, dyn, n1, strictP)
	} else if alTruthy(xaGtypPidSplitP(d1, d2, subst)) {
		return xaGtypJoinCont(xaGtypMkOrIn([]any{d1, d2}, subst), kstk, dyn, n1, strictP)
	} else if (pairp(d1) &&
		pairp(d2) &&
		(alEqual(alHead(d1), "g") || alEqual(alHead(d1), "m")) &&
		(alEqual(alHead(d2), "g") || alEqual(alHead(d2), "m")) &&
		alEqual(nth(1, d1), nth(1, d2)) &&
		alEqual(xaListLen(nth(2, d1)), xaListLen(nth(2, d2))) &&
		pairp(nth(2, d1))) {
		a1 := xaGtypJoinEvArgs(nth(1, d1), nth(2, d1), nth(2, d2), 0, subst, nil)
		a2 := xaGtypJoinEvArgs(nth(1, d1), nth(2, d2), nth(2, d1), 0, subst, nil)
		knd := func() any { if (alEqual(alHead(d1), "m") && alEqual(alHead(d2), "m")) { return 5 }; return 0 }()
		return xaGtypJoinEval(
			alHead(a1),
			alHead(a2),
			alCons([]any{knd, nth(1, d1), nil, alTail(a1), alTail(a2)}, kstk),
			dyn,
			n1,
			strictP,
		)
	} else if (pairp(d1) &&
		pairp(d2) &&
		alEqual(alHead(d1), "g") &&
		alEqual(alHead(d2), "g") &&
		alEqual(nth(1, d1), "list") &&
		alEqual(xaListLen(nth(2, d1)), 1) &&
		alEqual(nth(1, d2), "pair") &&
		alEqual(xaListLen(nth(2, d2)), 2) &&
		alEqual(xaGtypDeref(nth(1, nth(2, d2)), subst), "nil")) {
		return xaGtypJoinEval(
			alHead(nth(2, d1)),
			alHead(nth(2, d2)),
			alCons([]any{0, "list", nil, nil, nil}, kstk),
			dyn,
			n1,
			strictP,
		)
	} else if (pairp(d1) &&
		pairp(d2) &&
		alEqual(alHead(d1), "g") &&
		alEqual(alHead(d2), "g") &&
		alEqual(nth(1, d1), "pair") &&
		alEqual(xaListLen(nth(2, d1)), 2) &&
		alEqual(xaGtypDeref(nth(1, nth(2, d1)), subst), "nil") &&
		alEqual(nth(1, d2), "list") &&
		alEqual(xaListLen(nth(2, d2)), 1)) {
		return xaGtypJoinEval(
			alHead(nth(2, d1)),
			alHead(nth(2, d2)),
			alCons([]any{0, "list", nil, nil, nil}, kstk),
			dyn,
			n1,
			strictP,
		)
	} else if (pairp(d1) &&
		pairp(d2) &&
		alEqual(alHead(d1), "g") &&
		alEqual(alHead(d2), "g") &&
		alEqual(nth(1, d1), "list") &&
		alEqual(xaListLen(nth(2, d1)), 1) &&
		alEqual(nth(1, d2), "pair") &&
		alEqual(xaListLen(nth(2, d2)), 2)) {
		return xaGtypJoinEval([]any{"g", "pair", []any{alHead(nth(2, d1)), d1}}, d2, kstk, dyn, n1, strictP)
	} else if (pairp(d1) &&
		pairp(d2) &&
		alEqual(alHead(d1), "g") &&
		alEqual(alHead(d2), "g") &&
		alEqual(nth(1, d1), "pair") &&
		alEqual(xaListLen(nth(2, d1)), 2) &&
		alEqual(nth(1, d2), "list") &&
		alEqual(xaListLen(nth(2, d2)), 1)) {
		return xaGtypJoinEval(d1, []any{"g", "pair", []any{alHead(nth(2, d2)), d2}}, kstk, dyn, n1, strictP)
	} else if alTruthy(xaGtypJoinFnOkP(d1, d2, subst)) {
		return xaGtypJoinFn(d1, d2, subst, kstk, dyn, n1, strictP)
	} else if (stringp(d2) &&
		pairp(d1) &&
		(alEqual(alHead(d1), "g") || alEqual(alHead(d1), "m")) &&
		alTruthy(xaGtypGradualCompatP(d1, d2))) {
		return xaGtypJoinCont(
			func() any {
				if alTruthy(xaGtypEffEraseBadP(d1, subst)) {
					return xaGtypMkOrIn([]any{d1, xaGtypNormBase(d2)}, subst)
				} else if ((!(strictP == nil)) &&
					alEq(xaGtypInvMode(nth(1, d1)), alSym("strict")) &&
					(xaGtypClaimBotP([]any{d1}, subst) == nil)) {
					return d1
				} else {
					return xaGtypJoinKeepNeg(xaGtypNormBase(d2), d1, d2, subst)
				}
			}(),
			kstk,
			dyn,
			n1,
			strictP,
		)
	} else if (stringp(d1) &&
		pairp(d2) &&
		(alEqual(alHead(d2), "g") || alEqual(alHead(d2), "m")) &&
		alTruthy(xaGtypGradualCompatP(d2, d1))) {
		return xaGtypJoinCont(
			func() any {
				if alTruthy(xaGtypEffEraseBadP(d2, subst)) {
					return xaGtypMkOrIn([]any{xaGtypNormBase(d1), d2}, subst)
				} else if ((!(strictP == nil)) &&
					alEq(xaGtypInvMode(nth(1, d2)), alSym("strict")) &&
					(xaGtypClaimBotP([]any{d2}, subst) == nil)) {
					return d2
				} else {
					return xaGtypJoinKeepNeg(xaGtypNormBase(d1), d1, d2, subst)
				}
			}(),
			kstk,
			dyn,
			n1,
			strictP,
		)
	} else if (stringp(d2) && pairp(d1) && alEqual(alHead(d1), "h") && alTruthy(xaGtypHetCompatStrP(d1, d2))) {
		return xaGtypJoinCont(xaGtypJoinHetKeep(d1, xaGtypNormBase(d2), subst), kstk, dyn, n1, strictP)
	} else if (stringp(d1) && pairp(d2) && alEqual(alHead(d2), "h") && alTruthy(xaGtypHetCompatStrP(d2, d1))) {
		return xaGtypJoinCont(xaGtypJoinHetKeep(d2, xaGtypNormBase(d1), subst), kstk, dyn, n1, strictP)
	} else if (pairp(d1) &&
		pairp(d2) &&
		alEqual(alHead(d1), "h") &&
		(alEqual(alHead(d2), "g") || alEqual(alHead(d2), "m")) &&
		alTruthy(xaGtypHetCompatGP(d1, d2, alHead(dyn)))) {
		return xaGtypJoinCont(xaGtypJoinHetKeep(d1, d2, subst), kstk, dyn, n1, strictP)
	} else if (pairp(d1) &&
		pairp(d2) &&
		alEqual(alHead(d2), "h") &&
		(alEqual(alHead(d1), "g") || alEqual(alHead(d1), "m")) &&
		alTruthy(xaGtypHetCompatGP(d2, d1, alHead(dyn)))) {
		return xaGtypJoinCont(xaGtypJoinHetKeep(d2, d1, subst), kstk, dyn, n1, strictP)
	} else if (pairp(d1) &&
		pairp(d2) &&
		alEqual(alHead(d1), "h") &&
		alEqual(alHead(d2), "h") &&
		alEqual(nth(1, d1), "list") &&
		alEqual(nth(1, d2), "list")) {
		return xaGtypJoinCont(xaGtypHetListJoin(d1, d2, subst), kstk, dyn, n1, strictP)
	} else if (alTruthy(xaGtypHetVecSlotsP(d1)) &&
		alTruthy(xaGtypHetVecSlotsP(d2)) &&
		alEqual(xaListLen(nth(2, d1)), xaListLen(nth(2, d2)))) {
		l1 := nth(2, d1)
		l2 := nth(2, d2)
		return xaGtypJoinEval(
			alHead(l1),
			alHead(l2),
			alCons([]any{6, nil, alTail(l1), alTail(l2)}, kstk),
			dyn,
			n1,
			strictP,
		)
	} else {
		jr := xaGtypJoinEvalFallback(d1, d2, subst, dyn, strictP)
		return xaGtypJoinCont(xaGtypJoinKeepNeg(alHead(jr), d1, d2, subst), kstk, alTail(jr), n1, strictP)
	}
}

// Join arm for two bare type names: numeric lattice, pair/list -> list, vec/struct -> vec, else nil.
// local
func xaGtypJoinStrs(d1 any, d2 any) any {
	s1 := xaGtypNormBase(d1)
	s2 := xaGtypNormBase(d2)
	if alEqual(s1, s2) {
		return s1
	} else if (!(xaGtypNumJoinBase(s1, s2) == nil)) {
		return xaGtypNumJoinBase(s1, s2)
	} else if ((alEqual(s1, "pair") && alEqual(s2, "list")) || (alEqual(s2, "pair") && alEqual(s1, "list"))) {
		return "list"
	} else if ((alEqual(s1, "vec") && alTruthy(xaTypIsStructP(s2)) && (xaTrdynCtyName(s2) == nil)) ||
		(alEqual(s2, "vec") && alTruthy(xaTypIsStructP(s1)) && (xaTrdynCtyName(s1) == nil))) {
		return "vec"
	} else {
		return nil
	}
}

// Join arm for two `(tp ...)` type parameters: identical name keeps matching refined kind, otherwise closes
// to a union under `--strict-types` or bottoms to `nil` in gradual mode.
// local
func xaGtypJoinTpTp(d1 any, d2 any, subst any) any {
	if (!(alEqual(nth(1, d1), nth(1, d2)))) {
		if alTruthy(xaGtypSubstStrictP(subst)) {
			return xaGtypMkOrIn([]any{xaGtypStripVecTp(d1), xaGtypStripVecTp(d2)}, subst)
		} else {
			return nil
		}
	} else if ((!(xaGtypTpRefKind(d1) == nil)) && alEqual(xaGtypTpRefKind(d1), xaGtypTpRefKind(d2))) {
		return d1
	} else {
		return []any{"tp", nth(1, d1)}
	}
}

// Fallback join arm: try to unify each side into the other and keep the winner's bottom slots filled, or a closed
// union under `--strict-types` when a typed pid or rigid type parameter would otherwise erase to `any`.
// local
func xaGtypJoinEvalFallback(d1 any, d2 any, subst any, dyn any, strictP any) any {
	if alTruthy(xaGtypJaWashP(d1, d2, subst)) {
		return alCons(nil, dyn)
	} else {
		ur := xaGtypUnifyOne(d1, d2, dyn)
		if alTruthy(alHead(ur)) {
			return alCons(xaGtypBotKeep(d1, d2, alHead(alTail(ur))), alTail(ur))
		} else {
			ur2 := xaGtypUnifyOne(d2, d1, dyn)
			if alTruthy(alHead(ur2)) {
				return alCons(xaGtypBotKeep(d2, d1, alHead(alTail(ur2))), alTail(ur2))
			} else {
				return alCons(func() any {
					if ((alTruthy(strictP) &&
							(alTruthy(xaGtypTypeHasTypedPidP(d1, subst)) || alTruthy(xaGtypTypeHasTypedPidP(d2, subst)))) ||
						alTruthy(xaGtypStrictNtSplitP(d1, d2, subst)) ||
						(alTruthy(xaGtypSubstStrictP(subst)) &&
							(alTruthy(xaGtypTpClosedJoinP(d1)) ||
								alTruthy(xaGtypTpClosedJoinP(d2)) ||
								(alTruthy(xaGtypTypeHasTpP(d1, subst)) && alTruthy(xaGtypTypeHasBarePidP(d2, subst))) ||
								(alTruthy(xaGtypTypeHasTpP(d2, subst)) && alTruthy(xaGtypTypeHasBarePidP(d1, subst)))))) {
						return xaGtypMkOrIn([]any{xaGtypStripVecTp(d1), xaGtypStripVecTp(d2)}, subst)
					} else {
						return nil
					}
				}(), dyn)
			}
		}
	}
}

// Branch join `r` of a heterogeneous type `h` with a bare or `any`-element container, kept when `h` owes a negative
// effect obligation that `r` no longer does: a list joins as an element-less list owing both sides' obligations, any
// other container as the closed union of both sides, so the obligation survives the join.
func xaGtypJoinHetKeep(h any, r any, subst any) any {
	if ((xaGtypEffClaimNegP(h, subst) == nil) || alTruthy(xaGtypEffClaimNegP(r, subst))) {
		return r
	} else if alEqual(nth(1, h), "list") {
		return xaGtypMkH("list", nil, xaGtypHetOwnObl(h, subst))
	} else {
		return xaGtypMkOrIn([]any{h, r}, subst)
	}
}

// Continuation step of `xa-gtyp-join-eval` rebuilding joined `"g"`, `"m"`, `"fn"`, `"values"`, heterogeneous vector and
// `"?"` type terms while threading node count `n`.
func xaGtypJoinCont(val any, kstk any, dyn any, n any, strictP any) any {
	if (kstk == nil) {
		return alCons(val, dyn)
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if (alEqual(kind, 0) || alEqual(kind, 5)) {
			ndone := alCons(val, nth(2, fr))
			r1 := nth(3, fr)
			r2 := nth(4, fr)
			if (r1 == nil) {
				return xaGtypJoinCont(
					[]any{
						func() any { if alEqual(kind, 5) { return "m" }; return "g" }(),
						nth(1, fr),
						reverse(ndone),
					},
					rem,
					dyn,
					n,
					strictP,
				)
			} else {
				return xaGtypJoinEval(
					alHead(r1),
					alHead(r2),
					alCons([]any{kind, nth(1, fr), ndone, alTail(r1), alTail(r2)}, rem),
					dyn,
					n,
					strictP,
				)
			}
		} else if alEqual(kind, 1) {
			ndone := alCons(val, nth(1, fr))
			r1 := nth(2, fr)
			r2 := nth(3, fr)
			if (r1 == nil) {
				return xaGtypJoinEval(
					nth(4, fr),
					nth(5, fr),
					alCons([]any{2, reverse(ndone), nth(6, fr)}, rem),
					dyn,
					n,
					strictP,
				)
			} else {
				return xaGtypJoinEval(
					alHead(r1),
					alHead(r2),
					alCons([]any{1, ndone, alTail(r1), alTail(r2), nth(4, fr), nth(5, fr), nth(6, fr)}, rem),
					dyn,
					n,
					strictP,
				)
			}
		} else if alEqual(kind, 2) {
			return xaGtypJoinCont(xaGtypMkFn(nth(1, fr), val, nth(2, fr)), rem, dyn, n, strictP)
		} else if alEqual(kind, 3) {
			ndone := alCons(val, nth(1, fr))
			r1 := nth(2, fr)
			r2 := nth(3, fr)
			expl := nth(4, fr)
			if (r1 == nil) {
				return xaGtypJoinCont(
					func() any { if alTruthy(expl) { return []any{"values", reverse(ndone), true} }; return []any{"values", reverse(ndone)} }(),
					rem,
					dyn,
					n,
					strictP,
				)
			} else {
				return xaGtypJoinEval(
					alHead(r1),
					alHead(r2),
					alCons([]any{3, ndone, alTail(r1), alTail(r2), expl}, rem),
					dyn,
					n,
					strictP,
				)
			}
		} else if alEqual(kind, 6) {
			ndone := alCons(val, nth(1, fr))
			r1 := nth(2, fr)
			r2 := nth(3, fr)
			if (r1 == nil) {
				return xaGtypJoinCont([]any{"h", "vec", reverse(ndone)}, rem, dyn, n, strictP)
			} else {
				return xaGtypJoinEval(
					alHead(r1),
					alHead(r2),
					alCons([]any{6, ndone, alTail(r1), alTail(r2)}, rem),
					dyn,
					n,
					strictP,
				)
			}
		} else {
			return xaGtypJoinCont(xaGtypMkOptK(val, nth(1, fr)), rem, dyn, n, strictP)
		}
	}
}

// Joins two branch types during generic inference: ignores `"__err__"`, unifies UVs, and widens gradual mismatches,
// except that a side owing a negative effect obligation keeps it (`xa-gtyp-join-top-keep-neg`).
func xaGtypJoin2(t1 any, t2 any, dyn any) any {
	return xaGtypJoinTopKeepNeg(t1, t2, xaGtypJoinEval(t1, t2, nil, dyn, 0, nil))
}

// Joins two branch types with explicit strictness flag `strict-p` (`t` promotes `"nil"` + `T` to `(? T)`), keeping a
// negative effect obligation as `xa-gtyp-join2` does.
func xaGtypJoin2Strict(t1 any, t2 any, dyn any, strictP any) any {
	return xaGtypJoinTopKeepNeg(t1, t2, xaGtypJoinEval(t1, t2, nil, dyn, 0, strictP))
}

// Rebinds a local and replaces its variant/alias facts while advancing the binding version; a fresh (non-shadowing)
// name skips the metadata updates, but a shadowing rebind always advances the version so stale aliases stay dead.
func xaGtypEnvRebind(vn any, tp any, alias any, env any) any {
	tm0 := alHead(env)
	shd := alAnd((!(tm0 == nil)), func() any { return xaSbHasP(vn, tm0) })
	tm := xaAvlPut(vn, tp, tm0)
	vt0 := alTail(env)
	vempty := ((vt0 == nil) || (alLen(vt0) == 0))
	if (!alTruthy(shd)) {
		return alCons(tm, func() any {
			if (!(alias == nil)) {
				return xaAvlPut(alCat(" ?al:", vn), alias, vt0)
			} else if (vt0 == nil) {
				return map[any]any{}
			} else {
				return vt0
			}
		}())
	} else if alTruthy(vempty) {
		return alCons(tm, alPut(func() any { if (alias == nil) { return map[any]any{} }; return xaAvlPut(alCat(" ?al:", vn), alias, map[any]any{}) }(), alCat(" ?ver:", vn), 1))
	} else {
		vkey := alCat(" ?ver:", vn)
		ver := xaSbGetVal(vkey, vt0)
		nver := func() any { if (alTruthy(ver) || alTruthy(xaSbHasP(vkey, vt0))) { return (ver + 1) }; return 1 }()
		vt1 := func() any { if alTruthy(xaSbHasP(vn, vt0)) { return alPut(vt0, vn, nil) }; return vt0 }()
		akey := alCat(" ?al:", vn)
		vt2 := func() any { if ((!(alias == nil)) || alTruthy(xaSbHasP(akey, vt1))) { return alPut(vt1, akey, alias) }; return vt1 }()
		lkey := alCat(" ?le:", vn)
		vt3 := func() any { if alTruthy(xaSbHasP(lkey, vt2)) { return alPut(vt2, lkey, nil) }; return vt2 }()
		return alCons(tm, alPut(vt3, vkey, nver))
	}
}

// Updates a variable's generic type and invalidates variant facts or aliases from its old binding.
func xaGtypEnvPut(vn any, tp any, env any) any {
	return xaGtypEnvRebind(vn, tp, nil, env)
}

// Binds `vn` to `tp` and records a version-checked immutable alias to `rhs` when `rhs` is an unmutated local symbol.
func xaGtypEnvPutAlias(vn any, tp any, rhs any, evalenv any, mset any, cenv any) any {
	alias := func() any {
		if (symbolp(rhs) && (!(rhs == nil)) && (xaSbHasP(vn, mset) == nil)) {
			rnm := alStr(rhs)
			if ((!(alEqual(rnm, vn))) &&
				(xaSbHasP(rnm, mset) == nil) &&
				alTruthy(xaSbHasP(rnm, alHead(evalenv)))) {
				vt := alTail(evalenv)
				if ((vt == nil) || (alLen(vt) == 0)) {
					return alCons(rnm, 0)
				} else {
					evh := xaSbGet(alCat(" ?ver:", rnm), vt)
					return alCons(rnm, func() any { if (evh == nil) { return 0 }; return alTail(evh) }())
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}()
	return xaGtypEnvRebind(vn, tp, alias, cenv)
}

// Propagates an ADT variant refinement along version-checked immutable `let` aliases (e.g., `match` scrutinee temps).
func xaGtypRefineAliasChain(cur any, rt any, vfields any, env1 any, vt1 any, steps any) any {
	env2 := func() any { if (rt == nil) { return env1 }; return xaAvlPut(cur, rt, env1) }()
	vt2 := xaAvlPut(cur, vfields, vt1)
	ahit := func() any { if (steps <= 0) { return nil }; return xaAvlGet(alCat(" ?al:", cur), vt2) }()
	if ((ahit == nil) || (alTail(ahit) == nil)) {
		return alCons(env2, vt2)
	} else {
		tgt := alHead(alTail(ahit))
		ever := alTail(alTail(ahit))
		vh := xaAvlGet(alCat(" ?ver:", tgt), vt2)
		aver := func() any { if (vh == nil) { return 0 }; return alTail(vh) }()
		if alEqual(aver, ever) {
			return xaGtypRefineAliasChain(tgt, rt, vfields, env2, vt2, (steps - 1))
		} else {
			return alCons(env2, vt2)
		}
	}
}

// In-place `!map` fast builder for initial function parameter environments when `env` starts empty.
// local
// !unique: tm: !map, -> !map
func xaGtypEnvBindParamsU(params any, ptypes any, tm map[any]any) map[any]any {
	if (params == nil) {
		return tm
	} else {
		return xaGtypEnvBindParamsU(
			alTail(params),
			func() any { if (ptypes == nil) { return nil }; return alTail(ptypes) }(),
			alPut(tm, alStr(alHead(params)), func() any { if (ptypes == nil) { return nil }; return alHead(ptypes) }()),
		)
	}
}

// Binds formal parameters to their instantiated generic types in the local generic type environment.
func xaGtypEnvBindParams(params any, ptypes any, env any) any {
	if (params == nil) {
		return env
	} else if ((alHead(env) == nil) && (alTail(env) == nil)) {
		return alCons(xaGtypEnvBindParamsU(params, ptypes, map[any]any{}), map[any]any{})
	} else {
		tp := func() any { if (ptypes == nil) { return nil }; return alHead(ptypes) }()
		rp := func() any { if (ptypes == nil) { return nil }; return alTail(ptypes) }()
		return xaGtypEnvBindParams(alTail(params), rp, xaGtypEnvPut(alStr(alHead(params)), tp, env))
	}
}

// Tests whether union member `m` is an instance of the ADT `dstr` (`"struct:<name>"`) a variant tag belongs to.
func xaGtypAdtOfTagP(m any, dstr any) any {
	return ((stringp(m) && alEqual(m, dstr)) ||
		(pairp(m) && alEqual(alHead(m), "g") && alEqual(alCat("struct:", nth(1, m)), dstr)))
}

// Tests whether a closed-union member other than the matched ADT can never pass that ADT's `match` discriminant
// test (a vector holding the variant's tag fixnum in slot 0): non-vectors fail `vecp`, a struct keeps a header symbol
// in slot 0, and another ADT's variants carry other tags. A plain vector or tuple may hold that fixnum and a `pvec` is
// opaque to the test's flat-vector reads (rejected on it), so they (or a member of unknown kind) block narrowing.
func xaGtypAdtTagOtherSafeP(m any) any {
	k := xaGtypMemberKind(m)
	return ((!(k == nil)) && (!(alTruthy(xaStrIn(k, "vec", "tuple", "pvec")))))
}

// Scans a closed union's members for the single instance of ADT `dstr`, returning it when every other member
// is safe per `xa-gtyp-adt-tag-other-safe-p`, else nil. A newtype member is judged by its erased base, so one over
// `dstr` itself (which passes the discriminant test) keeps the union whole.
func xaGtypAdtTagMemberLoop(ms any, dstr any, subst any, hit any, st0 any) any {
	if (ms == nil) {
		return hit
	} else {
		m := xaGtypDeref(alHead(ms), subst)
		nt := xaMtyNtMemberP(m, st0)
		rm := func() any { if alTruthy(nt) { return xaMtyNtRtMember(m, st0) }; return m }()
		if (alTruthy(nt) && alTruthy(xaGtypAdtOfTagP(rm, dstr))) {
			return nil
		} else if alTruthy(xaGtypAdtOfTagP(m, dstr)) {
			if (hit == nil) {
				return xaGtypAdtTagMemberLoop(alTail(ms), dstr, subst, m, st0)
			} else {
				return nil
			}
		} else if alTruthy(func() any { if alTruthy(nt) { return xaGtypAdtTagOtherSafeP(xaMtyNtBaseStr(rm)) }; return xaGtypAdtTagOtherSafeP(m) }()) {
			return xaGtypAdtTagMemberLoop(alTail(ms), dstr, subst, hit, st0)
		} else {
			return nil
		}
	}
}

// Member of a closed-union or nullable scrutinee type `vt` that a passed discriminant test for variant tag
// `tagk` proves the value has (`(? (Opt i64))` or `(or (Opt i64) str)` -> `(Opt i64)`), or nil when `vt`
// is neither or the tag cannot single one member out soundly.
func xaGtypAdtTagMember(vt any, tagk any, st0 any, subst any) any {
	dstr := xaSbGetVal(alCat("datatag:", alStr(tagk)), st0)
	isopt := (pairp(vt) && alEqual(alHead(vt), "?"))
	inner := func() any { if alTruthy(isopt) { return xaGtypDeref(nth(1, vt), subst) }; return vt }()
	if (!stringp(dstr)) {
		return nil
	} else if alTruthy(xaGtypOrP(inner)) {
		return xaGtypAdtTagMemberLoop(nth(1, inner), dstr, subst, nil, st0)
	} else if (alTruthy(isopt) && alTruthy(xaGtypAdtOfTagP(inner, dstr))) {
		return inner
	} else {
		return nil
	}
}

// Refines a generic or concrete ADT variable's per-field types in `env` for discriminant `tagk` via `__xa_data_meta`.
// A nullable or closed-union variable is first narrowed to the ADT member the passed tag test proves.
func xaGtypRefineAdtVar(vnm any, tagk any, env0 any, state any, dyn any) any {
	vhit := xaAvlGet(vnm, alHead(env0))
	if (vhit == nil) {
		return env0
	} else {
		vt0 := xaGtypDeref(alTail(vhit), alHead(dyn))
		um := xaGtypAdtTagMember(vt0, tagk, alVecRef(state, 3), alHead(dyn))
		vt := func() any { if (um == nil) { return vt0 }; return um }()
		env := func() any { if (um == nil) { return env0 }; return xaGtypEnvPut(vnm, um, env0) }()
		if ((pairp(vt) && alEqual(alHead(vt), "g")) || (stringp(vt) && alTruthy(xaTypIsStructP(vt)))) {
			isgen := (pairp(vt) && alEqual(alHead(vt), "g"))
			tname := func() any { if alTruthy(isgen) { return nth(1, vt) }; return alSub(vt, 7, alLen(vt)) }()
			targs := func() any { if alTruthy(isgen) { return nth(2, vt) }; return nil }()
			st0 := alVecRef(state, 3)
			dthit := xaSbGetVal(alCat("datatag:", alStr(tagk)), st0)
			if ((!(dthit == nil)) && alEqual(dthit, alCat("struct:", tname))) {
				dhit := xaSbGetVal(alCat("data:", tname), st0)
				tm := xaSbGetVal(alCat(" ?typmeta:", tname), st0)
				if ((!(dhit == nil)) && (!(tm == nil))) {
					base := alHead(dhit)
					idx := (tagk - base)
					tparams := nth(1, tm)
					rawvars := nth(2, tm)
					if ((idx >= 0) && (idx < xaListLen(rawvars))) {
						rawfields := alTail(nth(idx, rawvars))
						tmap := func() any { if alTruthy(isgen) { return xaGtypBindTmap(tparams, targs, nil) }; return nil }()
						vfields := xaGtypRawList(rawfields, tmap, st0, nil)
						rt := func() any {
							if alTruthy(isgen) {
								vtmap := xaGtypVariantTmap(tparams, rawfields, tmap)
								ntargs := xaGtypUvsFromTmap(tparams, vtmap, nil)
								return []any{"g", tname, ntargs}
							} else {
								return nil
							}
						}()
						return xaGtypRefineAliasChain(vnm, rt, vfields, alHead(env), alTail(env), 16)
					} else {
						return env
					}
				} else {
					return env
				}
			} else {
				return env
			}
		} else {
			return env
		}
	}
}

// Verifies a builtin operator symbol in a refinement guard is unshadowed (either a `__xa_b_` alias or absent
// from lexical `env` and module `funs`).
func xaGtypUnshadowedBiP(rawHn any, env any, state any) any {
	return alOr(
		xaBiAliasP(rawHn),
		func() any {
			return ((xaAvlGet(rawHn, alHead(env)) == nil) && (xaSbGet(rawHn, alVecRef(state, 1)) == nil))
		},
	)
}

// Extracts `(var-name . tag-int)` from an unshadowed ADT discriminant equality test `(eq|fx=|= (vec-ref v 0) k)`.
func xaGtypTagEqPair(condexpr any, env any, state any) any {
	if (pairp(condexpr) && symbolp(alHead(condexpr)) && alEqual(xaListLen(alTail(condexpr)), 2)) {
		rhn := alStr(alHead(condexpr))
		hn := xaBiName(rhn)
		if ((alEqual(hn, "eq") || alEqual(hn, "fx=") || alEqual(hn, "=")) &&
			alTruthy(xaGtypUnshadowedBiP(rhn, env, state))) {
			a := nth(1, condexpr)
			b := nth(2, condexpr)
			if (pairp(a) &&
				symbolp(alHead(a)) &&
				alEqual(xaBiName(alStr(alHead(a))), "vec-ref") &&
				alTruthy(xaGtypUnshadowedBiP(alStr(alHead(a)), env, state)) &&
				alEqual(xaListLen(alTail(a)), 2) &&
				symbolp(nth(1, a)) &&
				alEqual(nth(2, a), 0) &&
				numberp(b)) {
				return alCons(alStr(nth(1, a)), b)
			} else if (pairp(b) &&
				symbolp(alHead(b)) &&
				alEqual(xaBiName(alStr(alHead(b))), "vec-ref") &&
				alTruthy(xaGtypUnshadowedBiP(alStr(alHead(b)), env, state)) &&
				alEqual(xaListLen(alTail(b)), 2) &&
				symbolp(nth(1, b)) &&
				alEqual(nth(2, b), 0) &&
				numberp(a)) {
				return alCons(alStr(nth(1, b)), a)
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

// Tests whether a type is a function type with at least one parameter (never a valid `xa-try` thunk).
func xaGtypFnArityPosP(tp any, dyn any) any {
	d := xaGtypDeref(tp, alHead(dyn))
	return (pairp(d) && alEqual(alHead(d), "fn") && pairp(alTail(d)) && pairp(nth(1, d)))
}

// A call head still names the builtin (no local binding or module function shadows it), so a type test through it
// may narrow its argument.
func xaGtypBuiltinHeadP(hs any, env any, state any) any {
	return ((xaSbHasP(hs, alHead(env)) == nil) && (xaSbHasP(hs, alVecRef(state, 1)) == nil))
}

// Maps a canonical union member type to the runtime kind name predicate narrowing reasons about (a record is a
// `map`), or `nil` when the member's runtime kind is not statically known (rigid type parameters, unification variables).
func xaGtypMemberKind(m any) any {
	if alEqual(m, "__unk__") {
		return nil
	} else if stringp(m) {
		if alTruthy(xaTypIsStructP(m)) {
			return "struct"
		} else if alTruthy(xaSymLitP(m)) {
			return "sym"
		} else if alEqual(m, "i64b") {
			return "int"
		} else {
			return m
		}
	} else if (pairp(m) == nil) {
		return nil
	} else if alEqual(alHead(m), "fn") {
		return "fn"
	} else if alEqual(alHead(m), "vn") {
		return nth(1, m)
	} else if alTruthy(xaGtrecTermP(m)) {
		return "map"
	} else if (alEqual(alHead(m), "g") || alEqual(alHead(m), "m") || alEqual(alHead(m), "h")) {
		c := nth(1, m)
		if alTruthy(xaStrIn(c, "list", "vec", "pvec", "map", "pair", "future", "pid", "tuple")) {
			return c
		} else {
			return "struct"
		}
	} else {
		return nil
	}
}

// `xa-gtyp-member-kind` as the runtime tests see a member: a newtype member (`xa-mty-nt-member-p`) has the kind of
// its erased base (resolved through `st0`, a record base a `map` and a tuple a `tuple` by `xa-mty-nt-base-str`; `nil`
// when the base is not known), since every test of the base passes the newtype's values as it passes the base's own.
func xaGtypMemberKindSt(m any, st0 any) any {
	if alTruthy(xaMtyNtMemberP(m, st0)) {
		s := xaMtyNtBaseStr(xaMtyNtRtMember(m, st0))
		if (s == nil) {
			return nil
		} else {
			return xaGtypMemberKind(s)
		}
	} else {
		return xaGtypMemberKind(m)
	}
}

// Tests whether 1-arg builtin predicate `bn` is GUARANTEED true for every value of runtime kind `k`; the
// conservative gaps (`numberp` vs `f64`, `fixnump` vs a 61..64-bit `allowbig` `i64`, `symbolp` vs `bool`, `pairp`
// vs a `list`/`pair` that may be the empty list, `vecp` vs `pvec`, `__xa_plain_vec_p` vs raw `f64`/`i64` structs)
// are what keeps false-branch union narrowing sound.
func xaGtypPredKindMustP(bn any, k any) any {
	if (k == nil) {
		return nil
	} else if alEqual(bn, "stringp") {
		return alEqual(k, "str")
	} else if alEqual(bn, "f64p") {
		return alEqual(k, "f64")
	} else if alEqual(bn, "numberp") {
		return (alEqual(k, "i64") || alEqual(k, "int"))
	} else if alEqual(bn, "integerp") {
		return (alEqual(k, "i64") || alEqual(k, "int"))
	} else if alEqual(bn, "symbolp") {
		return alEqual(k, "sym")
	} else if alEqual(bn, "slicep") {
		return alEqual(k, "slice")
	} else if alEqual(bn, "strbufp") {
		return alEqual(k, "strbuf")
	} else if alEqual(bn, "ext-bytes-p") {
		return alEqual(k, "ext-bytes")
	} else if alEqual(bn, "mut-bytes-p") {
		return alEqual(k, "mut-bytes")
	} else if alEqual(bn, "pidp") {
		return alEqual(k, "pid")
	} else if alEqual(bn, "pairp") {
		return nil
	} else if alEqual(bn, "mapp") {
		return alEqual(k, "map")
	} else if alEqual(bn, "pvecp") {
		return alEqual(k, "pvec")
	} else if alEqual(bn, "functionp") {
		return alEqual(k, "fn")
	} else if alEqual(bn, "futurep") {
		return alEqual(k, "future")
	} else if alEqual(bn, "vecp") {
		return xaStrIn(k, "vec", "tuple", "struct")
	} else if alEqual(bn, "__xa_plain_vec_p") {
		return xaStrIn(k, "vec", "tuple")
	} else if alTruthy(xaStrIn(bn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp")) {
		return alEqual(k, alSub(bn, 0, (alLen(bn) - 1)))
	} else {
		return nil
	}
}

// Tests whether 1-arg builtin predicate `bn` CAN hold for some value of runtime kind `k` (unknown kinds always can).
func xaGtypPredKindMayP(bn any, k any) any {
	if (k == nil) {
		return true
	} else if alEqual(bn, "numberp") {
		return xaStrIn(k, "i64", "int", "num", "f64")
	} else if alEqual(bn, "integerp") {
		return xaStrIn(k, "i64", "int", "num")
	} else if alEqual(bn, "fixnump") {
		return xaStrIn(k, "i64", "int", "num")
	} else if alEqual(bn, "f64p") {
		return (alEqual(k, "f64") || alEqual(k, "num"))
	} else if alEqual(bn, "symbolp") {
		return (alEqual(k, "sym") || alEqual(k, "bool"))
	} else if alEqual(bn, "pairp") {
		return (alEqual(k, "pair") || alEqual(k, "list"))
	} else if (alEqual(bn, "vecp") || alEqual(bn, "__xa_plain_vec_p")) {
		return xaStrIn(k, "vec", "tuple", "struct", "pvec")
	} else {
		return xaGtypPredKindMustP(bn, k)
	}
}

// Keeps every union member whose runtime kind (`xa-gtyp-member-kind-st`) can satisfy `bn` (the true-branch partition).
func xaGtypOrFilterMay(bn any, ms any, st0 any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		return xaGtypOrFilterMay(
			bn,
			alTail(ms),
			st0,
			func() any { if alTruthy(xaGtypPredKindMayP(bn, xaGtypMemberKindSt(alHead(ms), st0))) { return alCons(xaGtypOrRefineMem(bn, alHead(ms), true), acc) }; return acc }(),
		)
	}
}

// Keeps every union member for which `bn` is not guaranteed true (the sound false-branch partition), refining a kept
// `num` member to the half a failed numeric predicate leaves.
func xaGtypOrFilterKeep(bn any, ms any, st0 any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		return xaGtypOrFilterKeep(
			bn,
			alTail(ms),
			st0,
			func() any { if alTruthy(xaGtypPredKindMustP(bn, xaGtypMemberKindSt(alHead(ms), st0))) { return acc }; return alCons(xaGtypOrRefineMem(bn, alHead(ms), nil), acc) }(),
		)
	}
}

// Narrows a closed-union local through a 1-arg builtin predicate, returning `(t . narrowed)` or `nil` when
// the branch learns nothing; `isopt` re-adds `"nil"` on the false branch because no such predicate holds for `nil`.
func xaGtypNarrowOrPred(bn any, ms any, isopt any, truth any, st0 any) any {
	if alTruthy(truth) {
		sel := xaGtypOrFilterMay(bn, ms, st0, nil)
		if (sel == nil) {
			return nil
		} else if ((alTail(sel) == nil) && pairp(alHead(sel)) && alEqual(alHead(alHead(sel)), "tp")) {
			rk := xaGtypTpPredKind(bn)
			return alCons(true, func() any { if (rk == nil) { return alHead(sel) }; return []any{"tp", nth(1, alHead(sel)), rk} }())
		} else {
			return alCons(true, xaGtypMkOr(sel))
		}
	} else {
		sel := xaGtypOrFilterKeep(bn, ms, st0, nil)
		if alEqual(sel, ms) {
			return nil
		} else if ((sel == nil) && (isopt == nil)) {
			return nil
		} else {
			return alCons(true, xaGtypMkOr(func() any { if alTruthy(isopt) { return alCons("nil", sel) }; return sel }()))
		}
	}
}

// Tests whether a union member is exactly the concrete or generic struct/ADT named `base`.
func xaGtypSpMemberMustP(base any, m any) any {
	return (alEqual(m, alCat("struct:", base)) ||
		(pairp(m) && alEqual(alHead(m), "g") && alEqual(nth(1, m), base)))
}

// Tests whether a union member could be the struct/ADT named `base`: an exact match (a newtype over `base`
// included, read through its erased base), an unknown runtime kind, or (for a BOXED struct only) a vector/tuple
// member whose slot-0 header kind can actually hold `base`'s tag (`xa-mty-vec-sym-p`).
func xaGtypSpMemberMayP(base any, m any, boxed any, subst any, st0 any) any {
	k := xaGtypMemberKindSt(m, st0)
	rm := xaMtyNtRtMember(m, st0)
	return alOr(
		xaGtypSpMemberMustP(base, rm),
		func() any {
			return alOr(
				(k == nil),
				func() any {
					return alAnd(
						(!(boxed == nil)),
						func() any {
							return alAnd(
								(alEqual(k, "vec") || alEqual(k, "tuple")),
								func() any {
									return func() any {
										cx := []any{subst, st0}
										return xaMtyVecSymP(rm, xaMtyHdrKind(base, cx), cx)
									}()
								},
							)
						},
					)
				},
			)
		},
	)
}

// Reports whether the struct/ADT named `base` is BOXED (a tagged vector) rather than an unboxed raw
// all-`i64` / all-`f64` struct; unknown names stay boxed, the conservative answer.
func xaGtypStructBoxedP(base any, st0 any) any {
	srec := xaSbGetVal(alCat("struct:", base), st0)
	if ((srec == nil) || (numberp(alHead(srec)) == nil)) {
		return true
	} else {
		isgen := (!(xaSbGetVal(alCat(" ?gstruct:", base), st0) == nil))
		isf64 := alAnd((isgen == nil), func() any { return xaTypAllF64FieldsP(alTail(srec)) })
		isi64 := alAnd(
			(isgen == nil),
			func() any {
				return alAnd((isf64 == nil), func() any { return xaTypAllI64FieldsP(alTail(srec)) })
			},
		)
		return ((isf64 == nil) && (isi64 == nil))
	}
}

// True-branch partition of a union under a `<Struct>-p` / `<Data>-p` predicate. On an unboxed raw struct, which no
// plain vector can spoof, an opaque `"__unk__"` member becomes the struct itself: the test proves its value is one,
// but not that it is a value of a newtype member over the struct, so it must not merge into one.
func xaGtypOrFilterSpMay(base any, ms any, boxed any, subst any, st0 any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		return xaGtypOrFilterSpMay(
			base,
			alTail(ms),
			boxed,
			subst,
			st0,
			func() any {
				if ((boxed == nil) && alEqual(alHead(ms), "__unk__")) {
					return alCons(alCat("struct:", base), acc)
				} else if alTruthy(xaGtypSpMemberMayP(base, alHead(ms), boxed, subst, st0)) {
					return alCons(alHead(ms), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// False-branch partition of a union under a `<Struct>-p` / `<Data>-p` predicate.
func xaGtypOrFilterSpKeep(base any, ms any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		return xaGtypOrFilterSpKeep(
			base,
			alTail(ms),
			func() any { if alTruthy(xaGtypSpMemberMustP(base, alHead(ms))) { return acc }; return alCons(alHead(ms), acc) }(),
		)
	}
}

// Narrows a closed-union local through a compiler-generated struct/ADT predicate; `boxed` says whether
// the struct is a tagged vector, which decides if anonymous vector-shaped members survive the true branch.
func xaGtypNarrowOrSp(base any, ms any, isopt any, truth any, boxed any, subst any, st0 any) any {
	if alTruthy(truth) {
		sel := xaGtypOrFilterSpMay(base, ms, boxed, subst, st0, nil)
		if (sel == nil) {
			return nil
		} else {
			return alCons(true, xaGtypMkOr(sel))
		}
	} else {
		sel := xaGtypOrFilterSpKeep(base, ms, nil)
		if alEqual(xaListLen(sel), xaListLen(ms)) {
			return nil
		} else if ((sel == nil) && (isopt == nil)) {
			return nil
		} else {
			return alCons(true, xaGtypMkOr(func() any { if alTruthy(isopt) { return alCons("nil", sel) }; return sel }()))
		}
	}
}

// Narrows a local's generic type under a genuine `<Struct>-p` / `<Data>-p` test, covering nullable, closed-union (a
// fold's two-sided union included, member by member), and rigid `("tp" a)` / `("tp" a "vec")` locals; `strict`
// requires an admissible source-level positive narrowing, `boxed` marks a tagged-vector layout (which does not narrow
// rigid params under `--strict-types` because `<base>-p` is a tag-and-length check), and structs with effect claims
// (or pids/closures/generics for rigid params) are never narrowed into.
func xaGtypNarrowStructType(base any, cur any, truth any, strict any, boxed any, subst any, st0 any) any {
	isopt := (pairp(cur) && alEqual(alHead(cur), "?"))
	inner0 := func() any { if alTruthy(isopt) { return nth(1, cur) }; return cur }()
	inner := func() any { if alTruthy(xaGtypEaP(inner0)) { return nil }; return inner0 }()
	if alTruthy(xaGtypOrP(inner)) {
		return xaGtypNarrowOrSp(base, nth(1, inner), isopt, truth, boxed, subst, st0)
	} else if alTruthy(xaGtypJaP(inner)) {
		if (alTruthy(xaGtypNomClaimP(alCat("struct:", base), subst)) ||
			alTruthy(xaGtypNomNegclaimP(alCat("struct:", base), subst))) {
			return nil
		} else {
			return xaGtypNarrowStructType(base, nil, truth, strict, boxed, subst, st0)
		}
	} else if (pairp(inner) && alEqual(alHead(inner), "u")) {
		ms := xaGtypUMembers([]any{inner}, nil)
		if alTruthy(xaGtypUUnkMemberP(ms)) {
			return nil
		} else {
			return xaGtypNarrowOrSp(base, ms, isopt, truth, boxed, subst, st0)
		}
	} else if alTruthy(truth) {
		if alTruthy(xaGtypSpMemberMustP(base, inner)) {
			return alCons(true, inner)
		} else if (pairp(inner) && alEqual(alHead(inner), "tp")) {
			rk := xaGtypTpRefKind(inner)
			sstr := alCat("struct:", base)
			if alEqual(rk, sstr) {
				return alCons(true, inner)
			} else if (((rk == nil) || alEqual(rk, "vec")) &&
				(xaGtypNomClaimP(sstr, subst) == nil) &&
				((strict == nil) ||
					(((boxed == nil) || (xaGtypSubstStrictP(subst) == nil)) &&
						alTruthy(xaGtypStructTpNarrowOkP(base, st0, subst))))) {
				return alCons(true, []any{"tp", nth(1, inner), sstr})
			} else {
				return nil
			}
		} else if (alTruthy(xaGtypNomClaimP(alCat("struct:", base), subst)) ||
			alTruthy(xaGtypNomNegclaimP(alCat("struct:", base), subst))) {
			return nil
		} else if (alTruthy(boxed) &&
			(!(strict == nil)) &&
			alTruthy(xaGtypSubstStrictP(subst)) &&
			(!(alEqual(inner, "__err__")))) {
			return nil
		} else if ((strict == nil) ||
			(inner == nil) ||
			((boxed == nil) && alEqual(inner, "__unk__")) ||
			alEqual(inner, "vec") ||
			alEqual(inner, "__err__") ||
			(pairp(inner) && (alEqual(alHead(inner), "uv") || alEqual(alHead(inner), "u")))) {
			return alCons(true, alCat("struct:", base))
		} else {
			return nil
		}
	} else if (alTruthy(isopt) && alTruthy(xaGtypSpMemberMustP(base, inner))) {
		return alCons(true, "nil")
	} else {
		return nil
	}
}

// Reports whether `inner` is unknown (`any`/`__unk__`/`uv`/`u`/`__err__`) or already equal to `target` for safe positive narrowing.
func xaGtypNarrowScalarOkP(inner any, target any) any {
	return ((inner == nil) ||
		alEqual(inner, target) ||
		alEqual(inner, "__err__") ||
		alEqual(inner, "__unk__") ||
		(pairp(inner) && (alEqual(alHead(inner), "uv") || alEqual(alHead(inner), "u"))))
}

// Tests whether 1-arg builtin predicate `bn` is exactly the kind test of a length-indexed vector term, so
// narrowing keeps the length index instead of collapsing to the unindexed kind.
func xaGtypVnPredMatchP(bn any, inner any) any {
	return alAnd(
		xaGtypVnP(inner),
		func() any {
			return (alEqual(bn, alCat(nth(1, inner), "p")) ||
				(alEqual(nth(1, inner), "vec") && alEqual(bn, "__xa_plain_vec_p")))
		},
	)
}

// Names the 1-argument builtins `xa-gtyp-narrow-pred-type` actually narrows on. Every other builtin
// (`len`, `f64-vec-len`, `vec-len`, ...) only reads its argument, so a truthy result says nothing about
// the argument's type and must never narrow it (least of all to the bottom type `"__err__"`).
func xaGtypNarrowPredBnP(bn any) any {
	return alOr(
		alEqual(bn, "strbufp"),
		func() any {
			return alOr(
				xaStrIn(bn, "stringp", "f64p", "numberp", "integerp", "fixnump", "symbolp", "slicep", "pidp"),
				func() any {
					return alOr(
						xaStrIn(bn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp"),
						func() any {
							return alOr(
								xaStrIn(bn, "pvecp", "mapp", "pairp", "functionp", "futurep"),
								func() any {
									return xaStrIn(bn, "vecp", "__xa_plain_vec_p")
								},
							)
						},
					)
				},
			)
		},
	)
}

// Members of the two-sided union `("u" a b)` a fold builds (`map-fold`, `pfold`), nested two-sided and closed unions
// flattened in order.
func xaGtypUMembers(stk any, acc any) any {
	if (stk == nil) {
		return reverse(acc)
	} else if (pairp(alHead(stk)) && alEqual(alHead(alHead(stk)), "u")) {
		return xaGtypUMembers(alCons(nth(1, alHead(stk)), alCons(nth(2, alHead(stk)), alTail(stk))), acc)
	} else if alTruthy(xaGtypOrP(alHead(stk))) {
		return xaGtypUMembers(xaRevPrepend(reverse(nth(1, alHead(stk))), alTail(stk)), acc)
	} else {
		return xaGtypUMembers(alTail(stk), alCons(alHead(stk), acc))
	}
}

// True when a member list holds an unknown member (`any`), which would absorb a narrowed union into `any`.
func xaGtypUUnkMemberP(ms any) any {
	if (ms == nil) {
		return nil
	} else if (alHead(ms) == nil) {
		return true
	} else {
		return xaGtypUUnkMemberP(alTail(ms))
	}
}

// Narrows a fold's two-sided union `u` through 1-arg builtin predicate `bn` member by member, as a closed union narrows
// (`xa-gtyp-narrow-or-pred`): a held `functionp` keeps `(fn (Port) i64)` rather than the bare `fn` that accepts every
// argument, and a held test no member can pass leaves the branch dead (bottom). A union with an unknown member stays
// as it is, so every use still checks it member by member.
func xaGtypNarrowUPred(bn any, u any, isopt any, truth any, st0 any) any {
	ms := xaGtypUMembers([]any{u}, nil)
	if alTruthy(xaGtypUUnkMemberP(ms)) {
		return nil
	} else if (alTruthy(truth) && (xaGtypOrFilterMay(bn, ms, st0, nil) == nil)) {
		return alCons(true, "__err__")
	} else {
		return xaGtypNarrowOrPred(bn, ms, isopt, truth, st0)
	}
}

// Narrows a nominal newtype local `inner` (`"nt:<n>:<rk>"` or a generic newtype term) through 1-arg builtin predicate
// `bn` by the runtime kind of its erased base (`xa-gtyp-member-kind-st`), as a closed union narrows a newtype member: a
// held test keeps the newtype, its identity and the obligations its base owes, unless no base value can pass the test,
// which leaves the branch dead (bottom); a failed test on `(? N)` leaves `nil` only when every base value passes it.
func xaGtypNarrowNtPred(bn any, inner any, isopt any, truth any, st0 any) any {
	k := xaGtypMemberKindSt(inner, st0)
	if alTruthy(truth) {
		return alCons(true, func() any { if alTruthy(xaGtypPredKindMayP(bn, k)) { return inner }; return "__err__" }())
	} else if (alTruthy(isopt) && alTruthy(xaGtypPredKindMustP(bn, k))) {
		return alCons(true, "nil")
	} else {
		return nil
	}
}

// Narrows a local variable's type `cur` when a 1-arg builtin predicate `bn` holds (`truth=t`) or fails (`truth=nil` on `(? T)`
// or a closed union), refining rigid `("tp" a)` to `("tp" a kind)` under non-`pid` positive predicates (through a nullable
// `(? ("tp" a))` too) while keeping `pidp` closed against `(pid M)` erasure. A fold's two-sided union is filtered
// member by member and a newtype is read through its erased base (`xa-gtyp-narrow-u-pred`, `xa-gtyp-narrow-nt-pred`),
// never traded for the predicate's bare kind. A non-predicate builtin narrows nothing.
func xaGtypNarrowPredType(bn any, cur any, truth any, st0 any) any {
	isopt := (pairp(cur) && alEqual(alHead(cur), "?"))
	inner0 := func() any { if alTruthy(isopt) { return nth(1, cur) }; return cur }()
	inner := func() any { if alTruthy(xaGtypEaP(inner0)) { return nil }; return inner0 }()
	if (xaGtypNarrowPredBnP(bn) == nil) {
		return nil
	} else if alTruthy(xaGtypOrP(inner)) {
		return xaGtypNarrowOrPred(bn, nth(1, inner), isopt, truth, st0)
	} else if alTruthy(xaGtypJaP(inner)) {
		return xaGtypNarrowJaPred(bn, inner, isopt, truth, st0)
	} else if (pairp(inner) && alEqual(alHead(inner), "u")) {
		return xaGtypNarrowUPred(bn, inner, isopt, truth, st0)
	} else if alTruthy(xaMtyNtMemberP(inner, st0)) {
		return xaGtypNarrowNtPred(bn, inner, isopt, truth, st0)
	} else if (pairp(inner) && alEqual(alHead(inner), "tp")) {
		rk := func() any { if alTruthy(truth) { return xaGtypTpPredKind(bn) }; return nil }()
		if (!(rk == nil)) {
			return alCons(true, []any{"tp", nth(1, inner), rk})
		} else {
			return nil
		}
	} else if (truth == nil) {
		if (alTruthy(isopt) &&
			((alEqual(bn, "stringp") && alEqual(inner, "str")) ||
				(alEqual(bn, "f64p") && alEqual(inner, "f64")) ||
				(alEqual(bn, "numberp") && alTruthy(xaStrIn(inner, "i64", "i64b", "int"))) ||
				(alEqual(bn, "integerp") && alTruthy(xaStrIn(inner, "i64", "i64b", "int"))) ||
				(alEqual(bn, "symbolp") && (alEqual(inner, "sym") || alTruthy(xaSymLitP(inner)))) ||
				(alEqual(bn, "slicep") && alEqual(inner, "slice")) ||
				(alEqual(bn, "strbufp") && alEqual(inner, "strbuf")) ||
				(alEqual(bn, "ext-bytes-p") && alEqual(inner, "ext-bytes")) ||
				(alEqual(bn, "mut-bytes-p") && alEqual(inner, "mut-bytes")) ||
				(alEqual(bn, "pidp") &&
					(alEqual(inner, "pid") ||
						(pairp(inner) && alEqual(alHead(inner), "g") && alEqual(nth(1, inner), "pid")))) ||
				alTruthy(xaGtypVnPredMatchP(bn, inner)) ||
				(alEqual(bn, "i64-vecp") && alEqual(inner, "i64-vec")) ||
				(alEqual(bn, "f64-vecp") && alEqual(inner, "f64-vec")) ||
				(alEqual(bn, "f32-vecp") && alEqual(inner, "f32-vec")) ||
				(alEqual(bn, "i32-vecp") && alEqual(inner, "i32-vec")) ||
				(alEqual(bn, "u8-vecp") && alEqual(inner, "u8-vec")) ||
				(alEqual(bn, "pvecp") &&
					(alEqual(inner, "pvec") ||
						(pairp(inner) && alEqual(alHead(inner), "g") && alEqual(nth(1, inner), "pvec")))) ||
				(alEqual(bn, "mapp") &&
					(alEqual(inner, "map") ||
						alTruthy(xaGtrecTermP(inner)) ||
						(pairp(inner) &&
							(alEqual(alHead(inner), "g") || alEqual(alHead(inner), "m")) &&
							alEqual(nth(1, inner), "map")))) ||
				(alEqual(bn, "pairp") &&
					(alEqual(inner, "pair") ||
						(pairp(inner) && alEqual(alHead(inner), "g") && alEqual(nth(1, inner), "pair")))) ||
				(alEqual(bn, "functionp") &&
					(alEqual(inner, "fn") || (pairp(inner) && alEqual(alHead(inner), "fn")))) ||
				(alEqual(bn, "futurep") &&
					(alEqual(inner, "future") ||
						(pairp(inner) && alEqual(alHead(inner), "g") && alEqual(nth(1, inner), "future")))) ||
				(alEqual(bn, "vecp") &&
					(alEqual(inner, "vec") ||
						(stringp(inner) && alTruthy(xaTypIsStructP(inner))) ||
						(pairp(inner) && alEqual(alHead(inner), "h") && alEqual(nth(1, inner), "vec")) ||
						(pairp(inner) &&
							alEqual(alHead(inner), "g") &&
							(!(alTruthy(xaGtrecNameP(nth(1, inner))))) &&
							(!(alTruthy(xaStrIn(nth(1, inner), "list", "pair", "map", "pvec", "future", "pid"))))))))) {
			return alCons(true, "nil")
		} else {
			return nil
		}
	} else if alTruthy(xaGtypVnP(inner)) {
		if alTruthy(xaGtypVnPredMatchP(bn, inner)) {
			return alCons(true, inner)
		} else {
			return alCons(true, "__err__")
		}
	} else if alEqual(bn, "stringp") {
		if alTruthy(xaGtypNarrowScalarOkP(inner, "str")) {
			return alCons(true, "str")
		} else {
			return alCons(true, "__err__")
		}
	} else if alEqual(bn, "f64p") {
		if (alEqual(inner, "num") || alTruthy(xaGtypNarrowScalarOkP(inner, "f64"))) {
			return alCons(true, "f64")
		} else {
			return alCons(true, "__err__")
		}
	} else if alEqual(bn, "numberp") {
		if alTruthy(xaStrIn(inner, "i64", "i64b", "int", "num", "f64")) {
			return alCons(true, inner)
		} else if alEqual(inner, "__unk__") {
			return alCons(true, "int")
		} else {
			return nil
		}
	} else if alEqual(bn, "integerp") {
		if alEqual(inner, "i64") {
			return alCons(true, "i64")
		} else if alTruthy(xaStrIn(inner, "i64b", "int", "num")) {
			return alCons(true, "int")
		} else if alTruthy(xaGtypNarrowScalarOkP(inner, "int")) {
			return alCons(true, "int")
		} else {
			return alCons(true, "__err__")
		}
	} else if alEqual(bn, "fixnump") {
		if (alTruthy(xaStrIn(inner, "i64", "i64b", "int", "num")) ||
			alTruthy(xaGtypNarrowScalarOkP(inner, "i64"))) {
			return alCons(true, "i64")
		} else {
			return alCons(true, "__err__")
		}
	} else if alEqual(bn, "symbolp") {
		if (alEqual(inner, "bool") || alEqual(inner, "nil")) {
			return nil
		} else if alTruthy(xaSymLitP(inner)) {
			return alCons(true, inner)
		} else if alTruthy(xaGtypNarrowScalarOkP(inner, "sym")) {
			return alCons(true, "sym")
		} else {
			return alCons(true, "__err__")
		}
	} else if alEqual(bn, "slicep") {
		if alTruthy(xaGtypNarrowScalarOkP(inner, "slice")) {
			return alCons(true, "slice")
		} else {
			return alCons(true, "__err__")
		}
	} else if alEqual(bn, "strbufp") {
		if alTruthy(xaGtypNarrowScalarOkP(inner, "strbuf")) {
			return alCons(true, "strbuf")
		} else {
			return alCons(true, "__err__")
		}
	} else if alEqual(bn, "ext-bytes-p") {
		if alTruthy(xaGtypNarrowScalarOkP(inner, "ext-bytes")) {
			return alCons(true, "ext-bytes")
		} else {
			return alCons(true, "__err__")
		}
	} else if alEqual(bn, "mut-bytes-p") {
		if alTruthy(xaGtypNarrowScalarOkP(inner, "mut-bytes")) {
			return alCons(true, "mut-bytes")
		} else {
			return alCons(true, "__err__")
		}
	} else if alEqual(bn, "pidp") {
		if alEqual(inner, "__unk__") {
			return alCons(true, "__unk__")
		} else if (pairp(inner) && alEqual(alHead(inner), "g") && alEqual(nth(1, inner), "pid")) {
			return alCons(true, inner)
		} else if alTruthy(xaGtypNarrowScalarOkP(inner, "pid")) {
			return alCons(true, "pid")
		} else {
			return alCons(true, "__err__")
		}
	} else if alEqual(bn, "i64-vecp") {
		if alTruthy(xaGtypNarrowScalarOkP(inner, "i64-vec")) {
			return alCons(true, "i64-vec")
		} else {
			return alCons(true, "__err__")
		}
	} else if alEqual(bn, "f64-vecp") {
		if alTruthy(xaGtypNarrowScalarOkP(inner, "f64-vec")) {
			return alCons(true, "f64-vec")
		} else {
			return alCons(true, "__err__")
		}
	} else if alEqual(bn, "f32-vecp") {
		if alTruthy(xaGtypNarrowScalarOkP(inner, "f32-vec")) {
			return alCons(true, "f32-vec")
		} else {
			return alCons(true, "__err__")
		}
	} else if alEqual(bn, "i32-vecp") {
		if alTruthy(xaGtypNarrowScalarOkP(inner, "i32-vec")) {
			return alCons(true, "i32-vec")
		} else {
			return alCons(true, "__err__")
		}
	} else if alEqual(bn, "u8-vecp") {
		if alTruthy(xaGtypNarrowScalarOkP(inner, "u8-vec")) {
			return alCons(true, "u8-vec")
		} else {
			return alCons(true, "__err__")
		}
	} else if alEqual(bn, "pvecp") {
		if alEqual(inner, "__unk__") {
			return alCons(true, []any{"g", "pvec", []any{"__unk__"}})
		} else if (alEqual(inner, "pvec") ||
			(pairp(inner) && alEqual(alHead(inner), "g") && alEqual(nth(1, inner), "pvec"))) {
			return alCons(true, inner)
		} else if (inner0 == nil) {
			return nil
		} else {
			return alCons(true, "pvec")
		}
	} else if alEqual(bn, "mapp") {
		if alEqual(inner, "__unk__") {
			return alCons(true, []any{"g", "map", []any{"__unk__", "__unk__"}})
		} else if (alEqual(inner, "map") ||
			alTruthy(xaGtrecTermP(inner)) ||
			(pairp(inner) &&
				(alEqual(alHead(inner), "g") || alEqual(alHead(inner), "m")) &&
				alEqual(nth(1, inner), "map"))) {
			return alCons(true, inner)
		} else if (inner0 == nil) {
			return nil
		} else {
			return alCons(true, "map")
		}
	} else if alEqual(bn, "pairp") {
		if alEqual(inner, "__unk__") {
			return alCons(true, []any{"g", "pair", []any{"__unk__", "__unk__"}})
		} else if (alEqual(inner, "pair") ||
			alEqual(inner, "list") ||
			(pairp(inner) &&
				(alEqual(alHead(inner), "g") || alEqual(alHead(inner), "h")) &&
				(alEqual(nth(1, inner), "pair") || alEqual(nth(1, inner), "list")))) {
			return alCons(true, inner)
		} else if (inner0 == nil) {
			return nil
		} else {
			return alCons(true, "pair")
		}
	} else if alEqual(bn, "functionp") {
		if alEqual(inner, "__unk__") {
			return alCons(true, "__unk__")
		} else if (alEqual(inner, "fn") || (pairp(inner) && alEqual(alHead(inner), "fn"))) {
			return alCons(true, inner)
		} else if (inner0 == nil) {
			return nil
		} else {
			return alCons(true, "fn")
		}
	} else if alEqual(bn, "futurep") {
		if alEqual(inner, "__unk__") {
			return alCons(true, []any{"g", "future", []any{"__unk__"}})
		} else if (alEqual(inner, "future") ||
			(pairp(inner) && alEqual(alHead(inner), "g") && alEqual(nth(1, inner), "future"))) {
			return alCons(true, inner)
		} else if (inner0 == nil) {
			return nil
		} else {
			return alCons(true, "future")
		}
	} else if (alEqual(bn, "vecp") || alEqual(bn, "__xa_plain_vec_p")) {
		if alEqual(inner, "__unk__") {
			return alCons(true, []any{"g", "vec", []any{"__unk__"}})
		} else if (alEqual(inner, "vec") ||
			alEqual(inner, "pvec") ||
			(stringp(inner) && alTruthy(xaTypIsStructP(inner))) ||
			(pairp(inner) && alEqual(alHead(inner), "h") && alEqual(nth(1, inner), "vec")) ||
			(pairp(inner) &&
				alEqual(alHead(inner), "g") &&
				(!(alTruthy(xaGtrecNameP(nth(1, inner))))) &&
				(!(alTruthy(xaStrIn(nth(1, inner), "list", "pair", "map", "future", "pid")))))) {
			return alCons(true, inner)
		} else if (inner0 == nil) {
			return nil
		} else {
			return alCons(true, "vec")
		}
	} else {
		return nil
	}
}

// Verifies that top-level `<base>-p` is the unmodified compiler-generated struct or ADT predicate (not a user redef).
func xaGtypGenPredP(rhn any, base any, funs any, st0 any) any {
	frec := xaSbGetVal(rhn, funs)
	if ((frec == nil) ||
		(!(alEqual(nth(1, frec), 1))) ||
		(pairp(nth(3, frec)) == nil) ||
		(!(alTail(nth(3, frec)) == nil))) {
		return nil
	} else {
		b0 := alHead(nth(3, frec))
		srec := xaSbGetVal(alCat("struct:", base), st0)
		if ((!(srec == nil)) && numberp(alHead(srec)) && (alHead(srec) >= 0)) {
			nf := alHead(srec)
			tag := alSym(alCat("__struct_", base))
			isgen := (!(xaSbGetVal(alCat(" ?gstruct:", base), st0) == nil))
			isf64 := alAnd((isgen == nil), func() any { return xaTypAllF64FieldsP(alTail(srec)) })
			isi64 := alAnd(
				(isgen == nil),
				func() any {
					return alAnd((isf64 == nil), func() any { return xaTypAllI64FieldsP(alTail(srec)) })
				},
			)
			if alTruthy(isf64) {
				return alEqual(b0, []any{alSym("__xa_raw_f64_struct_p"), alSym("v"), nf, []any{alSym("quote"), tag}})
			} else if alTruthy(isi64) {
				return alEqual(b0, []any{alSym("__xa_raw_i64_struct_p"), alSym("v"), nf, []any{alSym("quote"), tag}})
			} else {
				return alAnd(
					pairp(b0),
					func() any {
						return alAnd(
							alEqual(alHead(b0), alSym("and")),
							func() any {
								return alAnd(
									alEqual(xaListLen(alTail(b0)), 2),
									func() any {
										return func() any {
											p1 := nth(1, b0)
											p2 := nth(2, b0)
											return alAnd(
												pairp(p1),
												func() any {
													return alAnd(
														symbolp(alHead(p1)),
														func() any {
															return alAnd(
																alEqual(xaListLen(alTail(p1)), 1),
																func() any {
																	return alAnd(
																		alEqual(nth(1, p1), alSym("v")),
																		func() any {
																			return alAnd(
																				(alEqual(alStr(alHead(p1)), "__xa_plain_vec_p") || alEqual(xaBiName(alStr(alHead(p1))), "vecp")),
																				func() any {
																					return alAnd(
																						pairp(p2),
																						func() any {
																							return alAnd(
																								alEqual(alHead(p2), alSym("and")),
																								func() any {
																									return alAnd(
																										alEqual(xaListLen(alTail(p2)), 2),
																										func() any {
																											return func() any {
																												p2a := nth(1, p2)
																												p2b := nth(2, p2)
																												return (pairp(p2a) &&
																													symbolp(alHead(p2a)) &&
																													alEqual(xaBiName(alStr(alHead(p2a))), "fx=") &&
																													alEqual(xaListLen(alTail(p2a)), 2) &&
																													alEqual(nth(2, p2a), (nf + 1)) &&
																													pairp(nth(1, p2a)) &&
																													symbolp(alHead(nth(1, p2a))) &&
																													alEqual(xaBiName(alStr(alHead(nth(1, p2a)))), "vec-len") &&
																													alEqual(xaListLen(alTail(nth(1, p2a))), 1) &&
																													alEqual(nth(1, nth(1, p2a)), alSym("v")) &&
																													pairp(p2b) &&
																													symbolp(alHead(p2b)) &&
																													alEqual(xaBiName(alStr(alHead(p2b))), "eq") &&
																													alEqual(xaListLen(alTail(p2b)), 2) &&
																													alEqual(nth(2, p2b), []any{alSym("quote"), tag}) &&
																													pairp(nth(1, p2b)) &&
																													symbolp(alHead(nth(1, p2b))) &&
																													alEqual(xaBiName(alStr(alHead(nth(1, p2b)))), "vec-ref") &&
																													alEqual(xaListLen(alTail(nth(1, p2b))), 2) &&
																													alEqual(nth(1, nth(1, p2b)), alSym("v")) &&
																													alEqual(nth(2, nth(1, p2b)), 0))
																											}()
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
														},
													)
												},
											)
										}()
									},
								)
							},
						)
					},
				)
			}
		} else if ((!(srec == nil)) && numberp(alHead(srec)) && alEqual(alHead(srec), -1) && pairp(alTail(srec))) {
			drec := alTail(srec)
			dbase := alHead(drec)
			dhi := (dbase + xaListLen(nth(1, drec)))
			return alEqual(b0, []any{
				alSym("if"),
				[]any{alSym("vecp"), alSym("x")},
				[]any{
					alSym("if"),
					[]any{alSym(">="), []any{alSym("vec-len"), alSym("x")}, 1},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("__dt"), []any{alSym("vec-ref"), alSym("x"), 0}}},
						[]any{
							alSym("if"),
							[]any{alSym("numberp"), alSym("__dt")},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("__dt"), dbase},
								[]any{alSym("<"), alSym("__dt"), dhi},
								nil,
							},
							nil,
						},
					},
					nil,
				},
				nil,
			})
		} else {
			return nil
		}
	}
}

// Pushes every condition in `xs` paired with polarity `truth` onto narrowing worklist `stk`.
func xaGtypNarrowPush(xs any, truth any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaGtypNarrowPush(alTail(xs), truth, alCons(alCons(alHead(xs), truth), stk))
	}
}

// Polarity-aware flow-sensitive type narrowing for `if`, `cond`, `and`, `or` handling nullable vars,
// `(null x)`, `(not c)`, builtin type predicates, genuine `<struct>-p`/`<data>-p` predicates, and ADT tags.
func xaGtypNarrowEnvLoop(stk any, env any, state any, dyn any) any {
	if (stk == nil) {
		return env
	} else {
		it := alHead(stk)
		c := alHead(it)
		truth := alTail(it)
		rem := alTail(stk)
		mset := alVecRef(state, 4)
		if (symbolp(c) && (!(c == nil))) {
			vnm := alStr(c)
			hit := func() any { if alTruthy(xaSbHasP(vnm, mset)) { return nil }; return xaAvlGet(vnm, alHead(env)) }()
			if (hit == nil) {
				return xaGtypNarrowEnvLoop(rem, env, state, dyn)
			} else {
				cur := xaGtypDeref(alTail(hit), alHead(dyn))
				if (pairp(cur) && alEqual(alHead(cur), "?")) {
					return xaGtypNarrowEnvLoop(
						rem,
						xaGtypEnvPut(vnm, func() any { if alTruthy(truth) { return nth(1, cur) }; return "nil" }(), env),
						state,
						dyn,
					)
				} else {
					return xaGtypNarrowEnvLoop(rem, env, state, dyn)
				}
			}
		} else if (!(pairp(c) && symbolp(alHead(c)))) {
			return xaGtypNarrowEnvLoop(rem, env, state, dyn)
		} else {
			hd := alHead(c)
			args := alTail(c)
			__xar_case_k := hd
			switch __xar_case_k {
			case alSym("and"):
				if alTruthy(truth) {
					return xaGtypNarrowEnvLoop(xaGtypNarrowPush(reverse(args), true, rem), env, state, dyn)
				} else {
					return xaGtypNarrowEnvLoop(rem, env, state, dyn)
				}
			case alSym("or"):
				if (truth == nil) {
					return xaGtypNarrowEnvLoop(xaGtypNarrowPush(reverse(args), nil, rem), env, state, dyn)
				} else if (pairp(args) && (alTail(args) == nil)) {
					return xaGtypNarrowEnvLoop(alCons(alCons(alHead(args), true), rem), env, state, dyn)
				} else {
					return xaGtypNarrowEnvLoop(rem, env, state, dyn)
				}
			case alSym("not"):
				if (alTruthy(xaGtypUnshadowedBiP("not", env, state)) && pairp(args) && (alTail(args) == nil)) {
					return xaGtypNarrowEnvLoop(alCons(alCons(alHead(args), (!alTruthy(truth))), rem), env, state, dyn)
				} else {
					return xaGtypNarrowEnvLoop(rem, env, state, dyn)
				}
			case alSym("null"):
				if (alTruthy(xaGtypUnshadowedBiP("null", env, state)) &&
					pairp(args) &&
					(alTail(args) == nil) &&
					symbolp(alHead(args)) &&
					(!(alHead(args) == nil))) {
					vnm := alStr(alHead(args))
					hit := func() any { if alTruthy(xaSbHasP(vnm, mset)) { return nil }; return xaAvlGet(vnm, alHead(env)) }()
					if (hit == nil) {
						return xaGtypNarrowEnvLoop(rem, env, state, dyn)
					} else {
						cur := xaGtypDeref(alTail(hit), alHead(dyn))
						if (alTruthy(truth) &&
							((cur == nil) ||
								alEqual(cur, "nil") ||
								alEqual(cur, "bool") ||
								alEqual(cur, "__err__") ||
								(pairp(cur) &&
									(alEqual(alHead(cur), "?") || alEqual(alHead(cur), "uv") || alEqual(alHead(cur), "u"))))) {
							return xaGtypNarrowEnvLoop(rem, xaGtypEnvPut(vnm, "nil", env), state, dyn)
						} else if (alTruthy(truth) && pairp(cur) && alEqual(alHead(cur), "tp")) {
							return xaGtypNarrowEnvLoop(rem, xaGtypEnvPut(vnm, []any{"tp", nth(1, cur), "nil"}, env), state, dyn)
						} else if ((truth == nil) && pairp(cur) && alEqual(alHead(cur), "?")) {
							return xaGtypNarrowEnvLoop(rem, xaGtypEnvPut(vnm, nth(1, cur), env), state, dyn)
						} else {
							return xaGtypNarrowEnvLoop(rem, env, state, dyn)
						}
					}
				} else {
					return xaGtypNarrowEnvLoop(rem, env, state, dyn)
				}
			default:
				rhn := alStr(hd)
				bn := xaBiName(rhn)
				if (alEqual(bn, "not") &&
					alTruthy(xaGtypUnshadowedBiP(rhn, env, state)) &&
					pairp(args) &&
					(alTail(args) == nil)) {
					return xaGtypNarrowEnvLoop(alCons(alCons(alHead(args), (!alTruthy(truth))), rem), env, state, dyn)
				} else if (alEqual(bn, "null") &&
					alTruthy(xaGtypUnshadowedBiP(rhn, env, state)) &&
					pairp(args) &&
					(alTail(args) == nil) &&
					symbolp(alHead(args)) &&
					(!(alHead(args) == nil))) {
					vnm := alStr(alHead(args))
					hit := func() any { if alTruthy(xaSbHasP(vnm, mset)) { return nil }; return xaAvlGet(vnm, alHead(env)) }()
					if (hit == nil) {
						return xaGtypNarrowEnvLoop(rem, env, state, dyn)
					} else {
						cur := xaGtypDeref(alTail(hit), alHead(dyn))
						if (alTruthy(truth) &&
							((cur == nil) ||
								alEqual(cur, "nil") ||
								alEqual(cur, "bool") ||
								alEqual(cur, "__err__") ||
								(pairp(cur) &&
									(alEqual(alHead(cur), "?") || alEqual(alHead(cur), "uv") || alEqual(alHead(cur), "u"))))) {
							return xaGtypNarrowEnvLoop(rem, xaGtypEnvPut(vnm, "nil", env), state, dyn)
						} else if (alTruthy(truth) && pairp(cur) && alEqual(alHead(cur), "tp")) {
							return xaGtypNarrowEnvLoop(rem, xaGtypEnvPut(vnm, []any{"tp", nth(1, cur), "nil"}, env), state, dyn)
						} else if ((truth == nil) && pairp(cur) && alEqual(alHead(cur), "?")) {
							return xaGtypNarrowEnvLoop(rem, xaGtypEnvPut(vnm, nth(1, cur), env), state, dyn)
						} else {
							return xaGtypNarrowEnvLoop(rem, env, state, dyn)
						}
					}
				} else if (pairp(args) && (alTail(args) == nil) && symbolp(alHead(args)) && (!(alHead(args) == nil))) {
					vnm := alStr(alHead(args))
					hit := func() any { if alTruthy(xaSbHasP(vnm, mset)) { return nil }; return xaAvlGet(vnm, alHead(env)) }()
					if (hit == nil) {
						return xaGtypNarrowEnvLoop(rem, env, state, dyn)
					} else {
						cur := xaGtypDerefRaw(alTail(hit), alHead(dyn))
						isStdPvecp := (alEqual(rhn, "pvecp") &&
							(xaAvlGet("pvecp", alHead(env)) == nil) &&
							((alVecRef(state, 13) == nil) || (xaSbGetVal(" ?user_std:pvecp", alVecRef(state, 3)) == nil)))
						biRes := func() any { if (alTruthy(xaGtypUnshadowedBiP(rhn, env, state)) || alTruthy(isStdPvecp)) { return xaGtypNarrowPredNum(bn, cur, truth, alVecRef(state, 3)) }; return nil }()
						if (!(biRes == nil)) {
							return xaGtypNarrowEnvLoop(rem, xaGtypEnvPut(vnm, alTail(biRes), env), state, dyn)
						} else {
							rlen := alLen(rhn)
							if (alTruthy(alVecRef(state, 14)) &&
								(rlen > 2) &&
								(alAt(rhn, alWrap((rlen - 2))) == 45) &&
								((alAt(rhn, alWrap((rlen - 1))) == 112) || (alAt(rhn, alWrap((rlen - 1))) == 80)) &&
								(xaAvlGet(rhn, alHead(env)) == nil)) {
								low := stringDowncase(rhn)
								st0 := alVecRef(state, 3)
								base := alSub(low, 0, alWrap((rlen - 2)))
								if ((alTruthy(xaSbHasP(alCat("struct:", base), st0)) ||
										alTruthy(xaSbHasP(alCat("data:", base), st0))) &&
									alTruthy(xaGtypGenPredP(rhn, base, alVecRef(state, 1), st0))) {
									sres := xaGtypNarrowStructType(base, cur, truth, true, xaGtypStructBoxedP(base, st0), alHead(dyn), st0)
									if (sres == nil) {
										return xaGtypNarrowEnvLoop(rem, env, state, dyn)
									} else {
										return xaGtypNarrowEnvLoop(rem, xaGtypEnvPut(vnm, alTail(sres), env), state, dyn)
									}
								} else {
									return xaGtypNarrowEnvLoop(rem, env, state, dyn)
								}
							} else {
								return xaGtypNarrowEnvLoop(rem, env, state, dyn)
							}
						}
					}
				} else if (alTruthy(truth) &&
					alTruthy(xaStrIn(bn, "has", "map-has")) &&
					alTruthy(xaGtypUnshadowedBiP(rhn, env, state)) &&
					pairp(args) &&
					pairp(alTail(args)) &&
					(alTail(alTail(args)) == nil) &&
					symbolp(alHead(args)) &&
					(!(alHead(args) == nil)) &&
					alTruthy(xaRecKwLitP(nth(1, args))) &&
					(xaSbHasP(alStr(alHead(args)), mset) == nil)) {
					return xaGtypNarrowEnvLoop(
						rem,
						xaGtrecNarrowHasEnv(alStr(alHead(args)), alStr(nth(1, nth(1, args))), env, dyn),
						state,
						dyn,
					)
				} else if (alTruthy(xaStrIn(bn, "eq", "equal")) &&
					alTruthy(xaGtypUnshadowedBiP(rhn, env, state)) &&
					pairp(args) &&
					pairp(alTail(args)) &&
					(alTail(alTail(args)) == nil) &&
					(!(xaSymEqTestPair(args, alVecRef(state, 4)) == nil))) {
					return xaGtypNarrowEnvLoop(rem, xaSymNarrowEqEnv(args, env, state, dyn, truth), state, dyn)
				} else if (alEqual(rhn, "__xa_raw_f64_struct_p") || alEqual(rhn, "__xa_raw_i64_struct_p")) {
					spr := xaStructMatchTestPair(c)
					if ((spr == nil) || alTruthy(xaSbHasP(alHead(spr), mset))) {
						return xaGtypNarrowEnvLoop(rem, env, state, dyn)
					} else {
						vnm := alHead(spr)
						base := alTail(spr)
						hit := xaAvlGet(vnm, alHead(env))
						if (hit == nil) {
							return xaGtypNarrowEnvLoop(rem, env, state, dyn)
						} else {
							cur := xaGtypDerefRaw(alTail(hit), alHead(dyn))
							sres := xaGtypNarrowStructType(base, cur, truth, nil, nil, alHead(dyn), alVecRef(state, 3))
							if (sres == nil) {
								return xaGtypNarrowEnvLoop(rem, env, state, dyn)
							} else {
								return xaGtypNarrowEnvLoop(rem, xaGtypEnvPut(vnm, alTail(sres), env), state, dyn)
							}
						}
					}
				} else if (alTruthy(truth) && (alTruthy(alVecRef(state, 14)) || alEqual(bn, "eq"))) {
					pr := func() any { if alTruthy(alVecRef(state, 14)) { return xaGtypTagEqPair(c, env, state) }; return nil }()
					if (!(pr == nil)) {
						return xaGtypNarrowEnvLoop(
							rem,
							xaGtypRefineAdtVar(alHead(pr), alTail(pr), env, state, dyn),
							state,
							dyn,
						)
					} else {
						return xaGtypNarrowEnvLoop(rem, xaGtypNarrowStructTagEnv(c, mset, env, state, dyn), state, dyn)
					}
				} else {
					return xaGtypNarrowEnvLoop(rem, env, state, dyn)
				}
			}
		}
	}
}

// Entry point refining `env` along the truthy branch of `condexpr`.
func xaGtypIfThenEnv(condexpr any, env any, state any, dyn any) any {
	return xaGtypNarrowEnvLoop([]any{alCons(condexpr, true)}, env, state, dyn)
}

// Entry point refining `env` along the falsy branch of `condexpr` (else-branch of `if`, subsequent `cond` arms, later `or` operands).
func xaGtypIfElseEnv(condexpr any, env any, state any, dyn any) any {
	return xaGtypNarrowEnvLoop([]any{alCons(condexpr, nil)}, env, state, dyn)
}

// Refines a generic or concrete ADT scrutinee's per-field types inside a `case` arm (supporting unshadowed
// `(vec-ref v 0)` and `match`-generated `(if _ (__xa_b_vec-ref v 0) -1)` scrutinees with non-negative tag).
func xaGtypCaseArmEnv(scrut any, cl any, env any, state any, dyn any) any {
	if (pairp(alHead(cl)) && (alTail(alHead(cl)) == nil) && numberp(alHead(alHead(cl)))) {
		tagk := alHead(alHead(cl))
		isIf := (pairp(scrut) &&
			symbolp(alHead(scrut)) &&
			alEqual(alStr(alHead(scrut)), "if") &&
			alEqual(xaListLen(alTail(scrut)), 3))
		s0 := func() any { if alTruthy(isIf) { return func() any { if ((tagk >= 0) && alEqual(nth(3, scrut), -1)) { return nth(2, scrut) }; return nil }() }; return scrut }()
		rhn := func() any { if (pairp(s0) && symbolp(alHead(s0))) { return alStr(alHead(s0)) }; return "" }()
		shn := xaBiName(rhn)
		if (alEqual(shn, "vec-ref") &&
			alTruthy(xaGtypUnshadowedBiP(rhn, env, state)) &&
			alEqual(xaListLen(alTail(s0)), 2) &&
			symbolp(nth(1, s0)) &&
			alEqual(nth(2, s0), 0)) {
			return xaGtypRefineAdtVar(alStr(nth(1, s0)), tagk, env, state, dyn)
		} else {
			return env
		}
	} else {
		return env
	}
}

// True when any type-argument position `idx .. n-1` of `name` is non-covariant (`'strict`, `'inv`, or `'contra`).
func xaGtypHasNoncovPosP(name any, mode any, idx any, n any, subst any) any {
	if (idx >= n) {
		return nil
	} else if (!(alEq(xaGtypInvModeAt(name, mode, idx, subst), alSym("cov")))) {
		return true
	} else {
		return xaGtypHasNoncovPosP(name, mode, (idx + 1), n, subst)
	}
}

// Non-raising pass of `xa-gtyp-chk-arg-pairs` wrapped in a call-level length transaction: returns
// `(-1 . dyn')` when every argument fits and the length system commits, else `(i . dyn)` rolled back.
func xaGtypArgPairsFit(args any, exps any, dyn any, i any) any {
	r := xaGtypArgPairsFitLoop(args, exps, xaVluTxOpen(dyn), i)
	if (alHead(r) < 0) {
		cr := xaVluTxCommit(alTail(r))
		if alTruthy(alHead(cr)) {
			return alCons(-1, alTail(cr))
		} else {
			return alCons(0, dyn)
		}
	} else {
		return alCons(alHead(r), dyn)
	}
}

// Worker of `xa-gtyp-arg-pairs-fit` collecting length equations and gradual absorptions per argument.
func xaGtypArgPairsFitLoop(args any, exps any, dyn any, i any) any {
	if ((args == nil) || (exps == nil)) {
		return alCons(-1, dyn)
	} else {
		ta := alHead(args)
		tk := alHead(exps)
		if alTruthy(xaGtypArgSkipP(ta, tk, dyn)) {
			return xaGtypArgPairsFitLoop(
				alTail(args),
				alTail(exps),
				func() any { if (ta == nil) { return alCons(xaVluTxAbsorbType(tk, xaGtypAbsorbUnkDeep(tk, alHead(dyn))), alTail(dyn)) }; return dyn }(),
				(i + 1),
			)
		} else {
			ur := xaGtypCompatOne(ta, tk, dyn)
			if alTruthy(alHead(ur)) {
				return xaGtypArgPairsFitLoop(alTail(args), alTail(exps), alTail(ur), (i + 1))
			} else {
				return alCons(i, dyn)
			}
		}
	}
}

// Moves the 0-based element `i` of `xs` to the front while keeping all other elements in their original order.
func xaGtypNthFront(i any, xs any) any {
	return xaGtypNthFrontLoop(i, xs, nil)
}

// Tail-recursive worker of `xa-gtyp-nth-front`.
func xaGtypNthFrontLoop(i any, xs any, acc any) any {
	if (pairp(xs) == nil) {
		return xaRevPrepend(acc, xs)
	} else if (i <= 0) {
		return alCons(alHead(xs), xaRevPrepend(acc, alTail(xs)))
	} else {
		return xaGtypNthFrontLoop((i - 1), alTail(xs), alCons(alHead(xs), acc))
	}
}

// Unifies actual call argument types against expected parameter types during generic checking, raising capability
// errors on function sub-effect mismatches and type errors on all other mismatches. A gradual `any` argument skips
// the check unless the parameter makes a definite effect claim (`xa-gtyp-eff-cast-bad-p`), which it never satisfies;
// the open parameter variables it meets become `any` (`xa-gtyp-absorb-unk-deep`). Arguments unify left to right; when
// a failing argument's expected type contains an invariant, contravariant, or function parameter (directly or inside
// `(? ...)`, `(list ...)`, `(vec ...)`, `(pvec ...)`, `(or ...)`, `(values ...)`), the call is retried from the
// original substitution first with the failing argument moved to the front (handling e.g. `(two-s (Sink (? i64)) (Sink i64))`)
// and then with all non-covariant arguments partitioned first. Under `--strict-types` a successful fit then goes through
// `xa-gtyp-strict-pid-fix`, so a type variable bound to `(self)` first still takes a later `(pid M)` protocol. Message
// 18 (`xa-nt-gchk-refined-args`) runs on the original substitution and again on the one the left-to-right fit reaches,
// so an `any` argument also meets the refined newtype a later argument binds its parameter's variable to.
func xaGtypChkArgPairs(hn any, args any, exps any, state any, dyn any) any {
	r := func() any { if alTruthy(xaNtGchkRefinedArgs(args, exps, state, dyn)) { return xaGtypArgPairsFit(args, exps, dyn, 0) }; return nil }()
	_nt := xaNtGchkRefinedArgs(args, exps, state, alTail(r))
	if (alHead(r) < 0) {
		return xaGtypStrictPidFix(hn, args, exps, state, alTail(r))
	} else {
		r2 := func() any {
			if ((alHead(r) > 0) && alTruthy(xaGtypHasInvContainerP(nth(alHead(r), exps), alHead(alTail(r))))) {
				rf := xaGtypArgPairsFit(xaGtypNthFront(alHead(r), args), xaGtypNthFront(alHead(r), exps), dyn, 0)
				if (alHead(rf) < 0) {
					return rf
				} else {
					part := xaGtypPartitionInvArgs(args, exps, alHead(dyn), nil, nil, nil, nil)
					return xaGtypArgPairsFit(alHead(part), alTail(part), dyn, 0)
				}
			} else {
				return r
			}
		}()
		if (alHead(r2) < 0) {
			return xaGtypStrictPidFix(hn, args, exps, state, alTail(r2))
		} else {
			return xaGtypChkArgPairsRaise(hn, args, exps, state, dyn)
		}
	}
}

// Raising left-to-right pass of `xa-gtyp-chk-arg-pairs`: raises capability errors on function sub-effect
// mismatches, type errors on argument mismatches (message 18 first, on the substitution the earlier arguments
// reached), and C4/C5/C6/C7 diagnostics on length transaction failure.
func xaGtypChkArgPairsRaise(hn any, args any, exps any, state any, dyn any) any {
	return xaGtypChkArgPairsRaiseLoop(hn, args, exps, state, xaVluTxOpen(dyn))
}

// Worker of `xa-gtyp-chk-arg-pairs-raise` running inside the opened call length transaction.
func xaGtypChkArgPairsRaiseLoop(hn any, args any, exps any, state any, dyn any) any {
	if ((args == nil) || (exps == nil)) {
		return xaVluTxCommitOrRaise(dyn)
	} else {
		ta := alHead(args)
		tk := alHead(exps)
		if alTruthy(xaGtypArgSkipP(ta, tk, dyn)) {
			return xaGtypChkArgPairsRaiseLoop(
				hn,
				alTail(args),
				alTail(exps),
				state,
				func() any { if (ta == nil) { return alCons(xaVluTxAbsorbType(tk, xaGtypAbsorbUnkDeep(tk, alHead(dyn))), alTail(dyn)) }; return dyn }(),
			)
		} else {
			ur := xaGtypCompatOne(ta, tk, dyn)
			if alTruthy(alHead(ur)) {
				return xaGtypChkArgPairsRaiseLoop(hn, alTail(args), alTail(exps), state, alTail(ur))
			} else {
				da := xaGtypDeref(ta, alHead(dyn))
				dk := xaGtypDeref(tk, alHead(dyn))
				if (pairp(da) &&
					alEqual(alHead(da), "fn") &&
					pairp(dk) &&
					alEqual(alHead(dk), "fn") &&
					alEqual(xaListLen(nth(1, da)), xaListLen(nth(1, dk))) &&
					(!(alTruthy(xaGtypEffSubP(xaGtypFnEff(da), xaGtypFnEff(dk)))))) {
					panic(alCat("Capability error in ", alCat(alVecRef(state, 0), alCat(": function effect ", alCat(xaGtypFmtEff(xaGtypFnEff(da)), alCat(" exceeds expected ", xaGtypFmtEff(xaGtypFnEff(dk))))))))
				} else {
					_nt := xaNtGchkRefined(ta, tk, state, dyn)
					_w := xaGtrecRaiseWhy(state, ta, tk, alHead(dyn))
					panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" expected ", alCat(xaGtypFmtEval(tk, alHead(dyn), nil), alCat(", got ", alCat(xaGtypFmtEval(ta, alHead(dyn), nil), xaVecnArgLenNote(da, dk, alHead(dyn)))))))))))
				}
			}
		}
	}
}

// Recognizes an unshadowed list/vector literal constructor (`(list ...)`, `(vec ...)`, a quoted proper list or
// vector, or a `#(...)` literal). The type the checker infers for such an expression lists exactly the element
// types it is built from, so a heterogeneous one may be checked element by element against its expected type.
func xaGtypLitCtorExprP(e any, env any, state any) any {
	return alAnd(
		pairp(e),
		func() any {
			return alAnd(
				xaProperListP(e),
				func() any {
					return alAnd(
						symbolp(alHead(e)),
						func() any {
							return alAnd(
								(!(alHead(e) == nil)),
								func() any {
									return func() any {
										hs := stringDowncase(alStr(alHead(e)))
										if (alEqual(hs, "list") || alEqual(hs, "vec")) {
											return xaGtypBuiltinHeadP(hs, env, state)
										} else if alEqual(hs, "quote") {
											return alAnd(
												pairp(alTail(e)),
												func() any {
													return alAnd(pairp(nth(1, e)), func() any { return xaProperListP(nth(1, e)) })
												},
											)
										} else if alEqual(hs, "__xa_vec_lit") {
											return true
										} else {
											return nil
										}
									}()
								},
							)
						},
					)
				},
			)
		},
	)
}

// Checks a heterogeneous literal's element types `es` one by one against the element type `u` of its expected
// immutable `(list u)` / `(vec u)` container, returning `(ok . dyn)`.
func xaGtypLitElemsFit(es any, u any, dyn any) any {
	if (es == nil) {
		return alCons(true, dyn)
	} else {
		ur := xaGtypLitElemFit(alHead(es), u, dyn)
		if alTruthy(alHead(ur)) {
			return xaGtypLitElemsFit(alTail(es), u, alTail(ur))
		} else {
			return alCons(nil, dyn)
		}
	}
}

// One literal element type `te` against the expected element type `u` (`(ok . dyn)`): an element owing a negative
// effect obligation fits only an element type that owes one too (never `any`, a bare container or a bare `fn`, which
// would erase it); any other element meets `u` as usual (`xa-gtyp-compat-one`).
func xaGtypLitElemFit(te any, u any, dyn any) any {
	if (alTruthy(xaGtypEffClaimNegP(te, alHead(dyn))) && (xaGtypEffClaimNegP(u, alHead(dyn)) == nil)) {
		return alCons(nil, dyn)
	} else {
		return xaGtypCompatOne(te, u, dyn)
	}
}

// Accepts the list/vector literal `e`, whose inferred heterogeneous type is `ta`, as the expected `(list U)` /
// `(vec U)` type `tk` of the same constructor when every element fits `U`, so `(list 1 "a")` is a
// `(list (or i64 str))`. Only a literal qualifies: a bound variable's heterogeneous type may come from a join
// that kept one branch's element types. Returns `(ok . dyn)`, `ok` nil when the rule does not apply.
func xaGtypLitFit(e any, ta any, tk any, env any, state any, dyn any) any {
	da := xaGtypDeref(ta, alHead(dyn))
	dk := xaGtypDeref(tk, alHead(dyn))
	if (pairp(da) &&
		alEqual(alHead(da), "h") &&
		(!(xaGtypHetElems(da) == nil)) &&
		pairp(dk) &&
		alEqual(alHead(dk), "g") &&
		alEqual(nth(1, da), nth(1, dk)) &&
		(alEqual(nth(1, da), "list") ||
			(alEqual(nth(1, da), "vec") &&
				(!(xaGtypHetDistinct(xaGtypHetElems(da), alHead(dyn), nil, 0) == nil)))) &&
		alEqual(xaListLen(nth(2, dk)), 1) &&
		alTruthy(xaGtypLitCtorExprP(e, env, state))) {
		return xaGtypLitElemsFit(xaGtypHetElems(da), alHead(nth(2, dk)), dyn)
	} else {
		return xaGtypLitFitOblList(e, da, dk, env, state, dyn)
	}
}

// `xa-gtyp-lit-fit` for a `(list ...)` literal `e` whose inferred type `da` is an element-less heterogeneous list
// owing obligations (slot 3) against an expected `(list U)` `dk` (xa-gtyp-lit-fit-obl), else `(nil . dyn)`.
func xaGtypLitFitOblList(e any, da any, dk any, env any, state any, dyn any) any {
	if (pairp(da) &&
		alEqual(alHead(da), "h") &&
		alEqual(nth(1, da), "list") &&
		pairp(xaGtypHetObl(da)) &&
		pairp(dk) &&
		alEqual(alHead(dk), "g") &&
		alEqual(nth(1, dk), "list") &&
		alEqual(xaListLen(nth(2, dk)), 1) &&
		alTruthy(xaGtypLitCtorExprP(e, env, state)) &&
		alEqual(xaBiName(stringDowncase(alStr(alHead(e)))), "list")) {
		return xaGtypLitFitObl(alTail(e), alHead(nth(2, dk)), env, state, dyn)
	} else {
		return alCons(nil, dyn)
	}
}

// `xa-gtyp-lit-fit` for an element-less `(list e1 ... en)` literal owing obligations (`("h" "list" nil obl)`): the
// element forms `es` are typed again one by one and each must fit `u`, so a declared `(list (or i64 (fn ...)))`
// binder keeps the claim of every element. Returns `(ok . dyn)`.
func xaGtypLitFitObl(es any, u any, env any, state any, dyn any) any {
	if (es == nil) {
		return alCons(true, dyn)
	} else {
		er := xaGtypEval(alHead(es), env, nil, state, dyn)
		ur := xaGtypLitElemFit(alHead(er), u, alTail(er))
		if alTruthy(alHead(ur)) {
			return xaGtypLitFitObl(alTail(es), u, env, state, alTail(ur))
		} else {
			return alCons(nil, dyn)
		}
	}
}

// Replaces the type of every list/vector literal argument that `xa-gtyp-lit-fit` accepts with its expected type,
// so the ordinary argument check that follows sees a fitting container (under `--strict-types` any typed `(pid M)`
// inside the literal still updates bare-`pid` type variables before replacement and keeps the original literal type
// when an un-rebound bare `pid` erasure remains so the call check rejects it), and gives an inline `lambda` argument
// a provisional result variable (`xa-gtyp-lam-arg-provisional`); returns `(arg-types . dyn)`.
func xaGtypLitArgs(exprs any, tas any, tks any, env any, state any, dyn any, acc any) any {
	if ((pairp(exprs) == nil) || (tas == nil) || (tks == nil)) {
		return alCons(xaAppendFast(reverse(acc), tas), dyn)
	} else {
		fr := xaGtypLitFit(alHead(exprs), alHead(tas), alHead(tks), env, state, dyn)
		if alTruthy(alHead(fr)) {
			dyn1 := alTail(fr)
			dyn2 := func() any {
				if (alTruthy(alVecRef(state, 10)) && alTruthy(xaGtypTypeHasTypedPidP(alHead(tas), alHead(dyn1)))) {
					rb := xaGtypStrictPidRebindLoop([]any{alCons(alHead(tas), alHead(tks))}, dyn1, 0, nil)
					if alTruthy(alHead(rb)) {
						return alTail(rb)
					} else {
						return dyn1
					}
				} else {
					return dyn1
				}
			}()
			keepOrig := alAnd(
				alVecRef(state, 10),
				func() any {
					return xaGtypStrictPidBareErasureLoop([]any{alCons(alHead(tas), alHead(tks))}, dyn2, 0)
				},
			)
			return xaGtypLitArgs(
				alTail(exprs),
				alTail(tas),
				alTail(tks),
				env,
				state,
				dyn2,
				alCons(func() any { if alTruthy(keepOrig) { return alHead(tas) }; return alHead(tks) }(), acc),
			)
		} else {
			pr := xaGtypLamArgProvisional(alHead(exprs), alHead(tas), alHead(tks), dyn)
			return xaGtypLitArgs(
				alTail(exprs),
				alTail(tas),
				alTail(tks),
				env,
				state,
				alTail(pr),
				alCons(alHead(pr), acc),
			)
		}
	}
}

// Gives an inline `lambda` argument `e` without a declared return type, whose body's type is still unknown (`nil`),
// a fresh result variable while it meets an expected function type `tk` of its arity: `xa-gtyp-refine-lambda-args`
// re-checks that body against the expected result right after the call's arguments unify, so the provisional `nil`
// must not absorb the expected result's variables into `any` (`xa-gtyp-absorb-unk-deep`) the way a function value
// of unknown result type does. Returns `(type . dyn)`.
func xaGtypLamArgProvisional(e any, ta any, tk any, dyn any) any {
	da := xaGtypDeref(ta, alHead(dyn))
	dk := xaGtypUnwrapOpt(tk, alHead(dyn))
	if (pairp(e) &&
		symbolp(alHead(e)) &&
		alEqual(alStr(alHead(e)), "lambda") &&
		pairp(alTail(e)) &&
		pairp(alTail(alTail(e))) &&
		pairp(da) &&
		alEqual(alHead(da), "fn") &&
		(nth(2, da) == nil) &&
		pairp(dk) &&
		alEqual(alHead(dk), "fn") &&
		alEqual(xaListLen(nth(1, e)), xaListLen(nth(1, dk))) &&
		(nth(2, xaParseLambdaHdr(alTail(e))) == nil)) {
		gid := alTail(dyn)
		return alCons(xaGtypMkFn(nth(1, da), []any{"uv", gid}, xaGtypFnEff(da)), alCons(alHead(dyn), (gid + 1)))
	} else {
		return alCons(ta, dyn)
	}
}

// Unifies builtin call arguments, skipping unconstrained actuals before consulting the signature table.
// `symbol-to-string` also accepts the bool and nil singletons alongside symbols, and open unification
// variables stay unbound against widening numeric supertypes (`int`/`num`) so they are not over-widened.
func xaGtypChkBiArgs(hn any, argc any, args any, idx any, state any, dyn any) any {
	if (args == nil) {
		return dyn
	} else {
		ta := alHead(args)
		tk := func() any { if (ta == nil) { return nil }; return xaGtypNormBase(xaTypBuiltinArgType(hn, argc, idx)) }()
		da := func() any { if (tk == nil) { return nil }; return xaGtypDeref(ta, alHead(dyn)) }()
		if ((tk == nil) ||
			((alEqual(tk, "int") || alEqual(tk, "num")) && pairp(da) && alEqual(alHead(da), "uv")) ||
			(alEqual(hn, "symbol-to-string") &&
				alEqual(argc, 1) &&
				(alEqual(da, "bool") || alEqual(da, "nil")))) {
			return xaGtypChkBiArgs(hn, argc, alTail(args), (idx + 1), state, dyn)
		} else {
			ur := xaGtypCompatOne(ta, tk, dyn)
			if alTruthy(alHead(ur)) {
				return xaGtypChkBiArgs(hn, argc, alTail(args), (idx + 1), state, alTail(ur))
			} else {
				panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" expected ", alCat(xaGtypFmtEval(tk, alHead(dyn), nil), alCat(", got ", xaGtypFmtEval(ta, alHead(dyn), nil)))))))))
			}
		}
	}
}

// Tests whether a dereferenced type term is any kind of list (`"list"`, `("g" "list" _)`, `("h" "list")`).
func xaGtypIsListLikeP(t0 any) any {
	return (alEqual(t0, "list") ||
		(pairp(t0) &&
			(alEqual(alHead(t0), "g") || alEqual(alHead(t0), "h")) &&
			alEqual(nth(1, t0), "list")))
}

// Tests whether a dereferenced type term is any kind of vector (`"vec"`, `("g" "vec"|"tuple" _)`, `("h" "vec" _)`).
func xaGtypIsVecLikeP(t0 any) any {
	return (alEqual(t0, "vec") ||
		(pairp(t0) && alEqual(alHead(t0), "h") && alEqual(nth(1, t0), "vec")) ||
		(pairp(t0) &&
			alEqual(alHead(t0), "g") &&
			(alEqual(nth(1, t0), "vec") || alEqual(nth(1, t0), "tuple"))))
}

// Joins a non-empty list of element types under `dyn`, promoting `nil` + `T` to `(? T)`, widening mixed
// list-of-lists / vec-of-vecs to `"list"` / `"vec"`, keeping typed pids of differing protocols apart as their
// closed union, and returning `"__het__"` on unrelated concrete conflicts. A kept element type has its bottom slots
// filled from the other (`xa-gtyp-bot-keep`), and under `--strict-types` (`strict-p`) a typed pid joined with a bare
// lifecycle-only `pid` keeps its protocol at top level and recursively across nested containers whichever comes first.
func xaGtypJoinListLoop(xs any, acc any, hasany any, dyn any, strictP any) any {
	if (xs == nil) {
		return alCons(func() any {
			if alEq(hasany, alSym("ea")) {
				return []any{"ea"}
			} else if alTruthy(hasany) {
				return nil
			} else {
				return acc
			}
		}(), dyn)
	} else {
		subst := alHead(dyn)
		d1 := xaSymWidenDeep(xaGtypStripVecTp(xaGtypDerefRaw(acc, subst)))
		d2 := xaSymWidenDeep(xaGtypStripVecTp(xaGtypDerefRaw(alHead(xs), subst)))
		if alEqual(d2, "__err__") {
			return xaGtypJoinListLoop(alTail(xs), d1, hasany, dyn, strictP)
		} else if alEqual(d1, "__err__") {
			return xaGtypJoinListLoop(alTail(xs), d2, hasany, dyn, strictP)
		} else if alTruthy(xaGtypEaP(d2)) {
			return xaGtypJoinListLoop(alTail(xs), d1, alSym("ea"), dyn, strictP)
		} else if alTruthy(xaGtypEaP(d1)) {
			return xaGtypJoinListLoop(alTail(xs), d2, alSym("ea"), dyn, strictP)
		} else if (d2 == nil) {
			return xaGtypJoinListLoop(
				alTail(xs),
				d1,
				func() any { if alEq(hasany, alSym("ea")) { return alSym("ea") }; return true }(),
				dyn,
				strictP,
			)
		} else if (d1 == nil) {
			return xaGtypJoinListLoop(
				alTail(xs),
				d2,
				func() any { if alEq(hasany, alSym("ea")) { return alSym("ea") }; return true }(),
				dyn,
				strictP,
			)
		} else if alTruthy(xaGtypJaWashP(d1, d2, subst)) {
			jr := xaGtypJoin2Strict(d1, d2, dyn, strictP)
			if ((alHead(jr) == nil) || alTruthy(xaGtypJaP(alHead(jr)))) {
				return alCons("__het__", alTail(jr))
			} else {
				return xaGtypJoinListLoop(alTail(xs), alHead(jr), hasany, alTail(jr), strictP)
			}
		} else if (alTruthy(xaGtypJaP(d1)) || alTruthy(xaGtypJaP(d2))) {
			return xaGtypJoinListLoop(alTail(xs), xaGtypMkJa([]any{d1, d2}), hasany, dyn, strictP)
		} else if (alEqual(d1, "nil") && alEqual(d2, "nil")) {
			return xaGtypJoinListLoop(alTail(xs), "nil", hasany, dyn, strictP)
		} else if alEqual(d1, "nil") {
			return xaGtypJoinListLoop(alTail(xs), xaGtypMkOptK(d2, true), hasany, dyn, strictP)
		} else if alEqual(d2, "nil") {
			return xaGtypJoinListLoop(alTail(xs), xaGtypMkOptK(d1, true), hasany, dyn, strictP)
		} else if (((pairp(d1) && alEqual(alHead(d1), "uv")) || (pairp(d2) && alEqual(alHead(d2), "uv"))) &&
			(!(alEqual(d1, d2)))) {
			return xaGtypJoinListLoop(
				alTail(xs),
				d1,
				func() any { if alEq(hasany, alSym("ea")) { return alSym("ea") }; return true }(),
				dyn,
				strictP,
			)
		} else if (alTruthy(strictP) && alTruthy(xaGtypPidGradualPairP(d1, d2))) {
			return xaGtypJoinListLoop(alTail(xs), xaGtypPidStrictJoin(d1, d2), hasany, dyn, strictP)
		} else {
			ur := xaGtypUnifyOne(d1, d2, dyn)
			if alTruthy(alHead(ur)) {
				mr := xaGtypStrictPidMerge2(d1, d2, d2, alTail(ur), strictP)
				return xaGtypJoinListLoop(alTail(xs), alHead(mr), hasany, alTail(mr), strictP)
			} else {
				ur2 := xaGtypUnifyOne(d2, d1, dyn)
				if alTruthy(alHead(ur2)) {
					mr := xaGtypStrictPidMerge2(d1, d2, d1, alTail(ur2), strictP)
					return xaGtypJoinListLoop(alTail(xs), alHead(mr), hasany, alTail(mr), strictP)
				} else if (alTruthy(strictP) &&
					alTruthy(xaGtypTypeHasTypedPidP(d1, subst)) &&
					alTruthy(xaGtypTypeHasTypedPidP(d2, subst))) {
					jr := xaGtypJoinEval(d1, d2, nil, dyn, 0, true)
					if ((!(alHead(jr) == nil)) &&
						(!alTruthy(xaGtypJaP(alHead(jr)))) &&
						alTruthy(xaGtypTypeHasTypedPidP(alHead(jr), alHead(alTail(jr))))) {
						return xaGtypJoinListLoop(alTail(xs), alHead(jr), hasany, alTail(jr), strictP)
					} else if (alTruthy(xaGtypIsListLikeP(d1)) && alTruthy(xaGtypIsListLikeP(d2))) {
						return xaGtypJoinListLoop(alTail(xs), "list", hasany, dyn, strictP)
					} else if (alTruthy(xaGtypIsVecLikeP(d1)) && alTruthy(xaGtypIsVecLikeP(d2))) {
						return xaGtypJoinListLoop(alTail(xs), "vec", hasany, dyn, strictP)
					} else {
						return alCons("__het__", dyn)
					}
				} else if (alTruthy(xaGtypIsListLikeP(d1)) && alTruthy(xaGtypIsListLikeP(d2))) {
					return xaGtypJoinListLoop(alTail(xs), "list", hasany, dyn, strictP)
				} else if (alTruthy(xaGtypIsVecLikeP(d1)) && alTruthy(xaGtypIsVecLikeP(d2))) {
					return xaGtypJoinListLoop(alTail(xs), "vec", hasany, dyn, strictP)
				} else if (alTruthy(xaGtypTypedPidsP(d1)) && alTruthy(xaGtypTypedPidsP(d2))) {
					return xaGtypJoinListLoop(alTail(xs), xaGtypMkOrIn([]any{d1, d2}, subst), hasany, dyn, strictP)
				} else {
					return alCons("__het__", dyn)
				}
			}
		}
	}
}

// Tests whether a dereferenced type is a typed pid `(pid M)`, a closed union of typed pids, or a nullable one
// (a `nil` element joined first), so a container literal mixing protocols types its elements as their union
// instead of the gradual heterogeneous `any`.
func xaGtypTypedPidsP(d any) any {
	if alTruthy(xaGtypOrP(d)) {
		return xaGtypTypedPidAllP(nth(1, d))
	} else if (pairp(d) && alEqual(alHead(d), "?") && pairp(alTail(d))) {
		return xaGtypTypedPidsP(nth(1, d))
	} else {
		return (pairp(d) && alEqual(alHead(d), "g") && alEqual(nth(1, d), "pid"))
	}
}

// Tests whether every closed-union member is a typed pid `(pid M)`.
func xaGtypTypedPidAllP(ms any) any {
	if (ms == nil) {
		return true
	} else if (pairp(alHead(ms)) && alEqual(alHead(alHead(ms)), "g") && alEqual(nth(1, alHead(ms)), "pid")) {
		return xaGtypTypedPidAllP(alTail(ms))
	} else {
		return nil
	}
}

// Entry point joining element types of a container literal into a single element type, `nil`, or `"__het__"`;
// `strict-p` is the module's `--strict-types` flag (see `xa-gtyp-join-list-loop`).
func xaGtypJoinList(xs any, dyn any, strictP any) any {
	if (xs == nil) {
		return alCons(nil, dyn)
	} else {
		d0 := xaSymWidenDeep(xaGtypStripVecTp(xaGtypDerefRaw(alHead(xs), alHead(dyn))))
		return xaGtypJoinListKeepNeg(
			xs,
			xaGtypJoinListLoop(
				alTail(xs),
				d0,
				func() any {
					if alTruthy(xaGtypEaP(d0)) {
						return alSym("ea")
					} else if (d0 == nil) {
						return true
					} else {
						return nil
					}
				}(),
				dyn,
				strictP,
			),
		)
	}
}

// Join answer `jr` of the element types `xs`, made `"__het__"` when an element owes a negative effect obligation the
// joined type no longer owes (an `any` sibling, or two list-like or vec-like elements widened to a bare container),
// so the literal keeps each element's type (`xa-gtyp-mk-het-list` collects the obligation, a vector its slots).
func xaGtypJoinListKeepNeg(xs any, jr any) any {
	r := alHead(jr)
	subst := alHead(alTail(jr))
	if (alEqual(r, "__het__") ||
		alEqual(r, "__err__") ||
		alTruthy(xaGtypEffClaimNegP(r, subst)) ||
		(xaGtypAnyNegP(xs, subst) == nil)) {
		return jr
	} else {
		return alCons("__het__", alTail(jr))
	}
}

// Infers the container type of an untagged `(vec ...)` call from its element types (`("g" "vec" (T) arg_vals)`
// or `("h" "vec" arg_vals)`), preserving per-slot literal types for fixed-arity `(tuple ...)` checking; `strict-p`
// is the `--strict-types` flag of the element join.
func xaGtypEvalVecElems(arg_vals any, dyn any, strictP any) any {
	if (arg_vals == nil) {
		gid := alTail(dyn)
		return alCons([]any{"g", "vec", []any{[]any{"uv", gid}}, alSym("empty")}, alCons(alHead(dyn), (gid + 1)))
	} else {
		jr := xaGtypJoinList(arg_vals, dyn, strictP)
		jt := alHead(jr)
		dyn1 := alTail(jr)
		if alEqual(jt, "__het__") {
			return alCons([]any{"h", "vec", arg_vals}, dyn1)
		} else if alEqual(jt, "__err__") {
			gid := alTail(dyn1)
			return alCons([]any{"g", "vec", []any{[]any{"uv", gid}}, arg_vals}, alCons(alHead(dyn1), (gid + 1)))
		} else if (jt == nil) {
			return alCons([]any{"g", "vec", []any{nil}, arg_vals}, dyn1)
		} else {
			return alCons([]any{"g", "vec", []any{jt}, arg_vals}, dyn1)
		}
	}
}

// Replaces any unbound unification variables `("uv" ...)` left after constructor argument unification with
// `nil` (`any`) while preserving phantom bottom `"__err__"` slots (e.g. `None`) and concrete types.
func xaGtypEraseUnboundUvs(uvs any, subst any, acc any) any {
	if (uvs == nil) {
		return reverse(acc)
	} else {
		d := xaGtypDeref(alHead(uvs), subst)
		return xaGtypEraseUnboundUvs(
			alTail(uvs),
			subst,
			alCons(func() any { if (pairp(d) && alEqual(alHead(d), "uv")) { return nil }; return d }(), acc),
		)
	}
}

// Checks element-wise whether a candidate `(vec tag ...)` argument type list statically satisfies expected
// field types without throwing on mismatch; returns `(ok . updated-dyn)`.
func xaGtypVecFieldsFitLoop(vals any, exps any, dyn any) any {
	if (vals == nil) {
		return alCons(true, dyn)
	} else {
		subst := alHead(dyn)
		da := xaGtypDeref(alHead(vals), subst)
		dk := xaGtypDeref(alHead(exps), subst)
		if ((dk == nil) || alEqual(dk, "bool")) {
			return xaGtypVecFieldsFitLoop(alTail(vals), alTail(exps), dyn)
		} else if (pairp(dk) && alEqual(alHead(dk), "uv")) {
			if (da == nil) {
				return xaGtypVecFieldsFitLoop(
					alTail(vals),
					alTail(exps),
					alCons(xaGtypAbsorbUnkDeep(dk, subst), alTail(dyn)),
				)
			} else {
				ur := xaGtypUnifyOne(da, dk, dyn)
				if alTruthy(alHead(ur)) {
					return xaGtypVecFieldsFitLoop(alTail(vals), alTail(exps), alTail(ur))
				} else {
					return alCons(nil, dyn)
				}
			}
		} else if ((da == nil) || alEqual(da, "__err__")) {
			return alCons(nil, dyn)
		} else if (stringp(dk) && stringp(da) && (!(alEqual(dk, da)))) {
			return alCons(nil, dyn)
		} else {
			ur := xaGtypCompatOne(da, dk, dyn)
			if alTruthy(alHead(ur)) {
				return xaGtypVecFieldsFitLoop(alTail(vals), alTail(exps), alTail(ur))
			} else {
				return alCons(nil, dyn)
			}
		}
	}
}

// Verifies length parity and element-wise static type fit for a candidate struct/ADT `(vec ...)` call.
func xaGtypVecFieldsFitP(vals any, exps any, dyn any) any {
	if (!(alEqual(xaListLen(vals), xaListLen(exps)))) {
		return alCons(nil, dyn)
	} else {
		return xaGtypVecFieldsFitLoop(vals, exps, dyn)
	}
}

// Infers struct/ADT/`pvec` types for `(vec tag ...)` and raw struct constructors only when arity, layout,
// and every element statically fit declared field types; otherwise infers untagged vector element types.
func xaGtypEvalVec(hn any, args_orig any, arg_vals any, state any, dyn any) any {
	st0 := alVecRef(state, 3)
	fb := func() any { if alEqual(hn, "vec") { return "vec" }; return nil }()
	if (pairp(args_orig) &&
		pairp(alHead(args_orig)) &&
		symbolp(alHead(alHead(args_orig))) &&
		alEqual(alStr(alHead(alHead(args_orig))), "quote") &&
		pairp(alTail(alHead(args_orig))) &&
		(alTail(alTail(alHead(args_orig))) == nil) &&
		symbolp(nth(1, alHead(args_orig)))) {
		qs := stringDowncase(alStr(nth(1, alHead(args_orig))))
		if (alEqual(qs, "__pvec") && alEqual(hn, "vec") && alEqual(xaListLen(args_orig), 5)) {
			return alCons("pvec", dyn)
		} else if ((alLen(qs) >= 10) && alEqual(alSub(qs, 0, 9), "__struct_")) {
			sname := alSub(qs, 9, alLen(qs))
			st := alCat("struct:", sname)
			rec := xaSbGetVal(st, st0)
			tm := xaSbGetVal(alCat(" ?typmeta:", sname), st0)
			if ((rec == nil) || (alHead(rec) < 0) || (tm == nil)) {
				if alEqual(hn, "vec") {
					return xaGtypEvalVecElems(arg_vals, dyn, alVecRef(state, 10))
				} else {
					return alCons(nil, dyn)
				}
			} else {
				nt := nth(0, tm)
				isgen := (nt > 0)
				israwf64 := alAnd((isgen == nil), func() any { return xaTypAllF64FieldsP(alTail(rec)) })
				israwi64 := alAnd(
					(israwf64 == nil),
					func() any {
						return alAnd((isgen == nil), func() any { return xaTypAllI64FieldsP(alTail(rec)) })
					},
				)
				repok := func() any {
					if alEqual(hn, "vec") {
						return ((israwf64 == nil) && (israwi64 == nil))
					} else if alEqual(hn, "__xa_raw_f64_struct") {
						return israwf64
					} else {
						return israwi64
					}
				}()
				if (repok == nil) {
					if alEqual(hn, "vec") {
						return xaGtypEvalVecElems(arg_vals, dyn, alVecRef(state, 10))
					} else {
						return alCons(nil, dyn)
					}
				} else if (isgen == nil) {
					exps := xaGtypRawList(nth(2, tm), nil, st0, nil)
					fit := xaGtypVecFieldsFitP(alTail(arg_vals), exps, dyn)
					if alTruthy(alHead(fit)) {
						return alCons(st, alTail(fit))
					} else if alEqual(hn, "vec") {
						return xaGtypEvalVecElems(arg_vals, dyn, alVecRef(state, 10))
					} else {
						return alCons(nil, dyn)
					}
				} else {
					tps := nth(1, tm)
					fr := xaGtypFreshFromList(tps, nil, alTail(dyn))
					tmap1 := alHead(fr)
					dyn1 := alCons(alHead(dyn), alTail(fr))
					uvs := xaGtypUvsFromTmap(tps, xaGtypVariantTmap(tps, nth(2, tm), tmap1), nil)
					exps := xaGtypRawList(nth(2, tm), tmap1, st0, nil)
					fit0 := xaGtypVecFieldsFitP(alTail(arg_vals), exps, dyn1)
					fit := func() any {
						if (alTruthy(alHead(fit0)) &&
							alTruthy(alVecRef(state, 10)) &&
							alTruthy(xaGtypAnyTypedPidP(alTail(arg_vals), alHead(alTail(fit0))))) {
							rb := xaGtypStrictPidRebindLoop(
								reverse(xaGtypPushPairs(alTail(arg_vals), exps, nil)),
								alTail(fit0),
								0,
								nil,
							)
							if alTruthy(alHead(rb)) {
								return xaGtypVecFieldsFitP(alTail(arg_vals), exps, alTail(rb))
							} else {
								return fit0
							}
						} else {
							return fit0
						}
					}()
					if alTruthy(alHead(fit)) {
						dyn2 := alTail(fit)
						euvs := xaGtypEraseUnboundUvs(uvs, alHead(dyn2), nil)
						return alCons(xaGtypResolveEval([]any{"g", sname, euvs}, alHead(dyn2), nil), dyn2)
					} else if alEqual(hn, "vec") {
						return xaGtypEvalVecElems(arg_vals, dyn, alVecRef(state, 10))
					} else {
						return alCons(nil, dyn)
					}
				}
			}
		} else {
			if alEqual(hn, "vec") {
				return xaGtypEvalVecElems(arg_vals, dyn, alVecRef(state, 10))
			} else {
				return alCons(nil, dyn)
			}
		}
	} else if (alEqual(hn, "vec") && pairp(args_orig) && numberp(alHead(args_orig))) {
		tagk := alHead(args_orig)
		dstr := xaSbGetVal(alCat("datatag:", alStr(tagk)), st0)
		if (dstr == nil) {
			return xaGtypEvalVecElems(arg_vals, dyn, alVecRef(state, 10))
		} else {
			tname := alSub(dstr, 7, alLen(dstr))
			dhit := xaSbGetVal(alCat("data:", tname), st0)
			tm := xaSbGetVal(alCat(" ?typmeta:", tname), st0)
			if ((dhit == nil) || (tm == nil)) {
				return xaGtypEvalVecElems(arg_vals, dyn, alVecRef(state, 10))
			} else {
				base := alHead(dhit)
				vmeta := nth(1, dhit)
				idx := (tagk - base)
				rawvars := nth(2, tm)
				if ((idx < 0) || (idx >= xaListLen(vmeta)) || (idx >= xaListLen(rawvars))) {
					return xaGtypEvalVecElems(arg_vals, dyn, alVecRef(state, 10))
				} else {
					nt := nth(0, tm)
					if (nt <= 0) {
						exps := xaGtypRawList(alTail(nth(idx, rawvars)), nil, st0, nil)
						fit := xaGtypVecFieldsFitP(alTail(arg_vals), exps, dyn)
						if alTruthy(alHead(fit)) {
							return alCons(dstr, alTail(fit))
						} else {
							return xaGtypEvalVecElems(arg_vals, dyn, alVecRef(state, 10))
						}
					} else {
						tps := nth(1, tm)
						fr := xaGtypFreshFromList(tps, nil, alTail(dyn))
						tmap1 := alHead(fr)
						dyn1 := alCons(alHead(dyn), alTail(fr))
						fields := alTail(nth(idx, rawvars))
						uvs := xaGtypUvsFromTmap(tps, xaGtypVariantTmap(tps, fields, tmap1), nil)
						exps := xaGtypRawList(fields, tmap1, st0, nil)
						fit0 := xaGtypVecFieldsFitP(alTail(arg_vals), exps, dyn1)
						fit := func() any {
							if (alTruthy(alHead(fit0)) &&
								alTruthy(alVecRef(state, 10)) &&
								alTruthy(xaGtypAnyTypedPidP(alTail(arg_vals), alHead(alTail(fit0))))) {
								rb := xaGtypStrictPidRebindLoop(
									reverse(xaGtypPushPairs(alTail(arg_vals), exps, nil)),
									alTail(fit0),
									0,
									nil,
								)
								if alTruthy(alHead(rb)) {
									return xaGtypVecFieldsFitP(alTail(arg_vals), exps, alTail(rb))
								} else {
									return fit0
								}
							} else {
								return fit0
							}
						}()
						if alTruthy(alHead(fit)) {
							dyn2 := alTail(fit)
							euvs := xaGtypEraseUnboundUvs(uvs, alHead(dyn2), nil)
							return alCons(xaGtypResolveEval([]any{"g", tname, euvs}, alHead(dyn2), nil), dyn2)
						} else {
							return xaGtypEvalVecElems(arg_vals, dyn, alVecRef(state, 10))
						}
					}
				}
			}
		}
	} else {
		if alEqual(hn, "vec") {
			return xaGtypEvalVecElems(arg_vals, dyn, alVecRef(state, 10))
		} else {
			return alCons(fb, dyn)
		}
	}
}

// Returns the element type (`"i64"` or `"f64"`) for `at`/`vec-ref` on primitive indexable types
// (`str`, `slice`, and packed typed vectors), `("ja" slots)` for dynamic reads of heterogeneous vector literals,
// or `nil` otherwise.
func xaGtypEvalVecrefPrim(t0 any, dyn any) any {
	if (stringp(t0) &&
		(alEqual(t0, "str") ||
			alEqual(t0, "slice") ||
			alEqual(t0, "i64-vec") ||
			alEqual(t0, "i32-vec") ||
			alEqual(t0, "u8-vec"))) {
		return alCons("i64", dyn)
	} else if (alEqual(t0, "f64-vec") || alEqual(t0, "f32-vec")) {
		return alCons("f64", dyn)
	} else if (pairp(t0) && alEqual(alHead(t0), "h") && alEqual(nth(1, t0), "vec") && pairp(xaNthSafe(2, t0))) {
		return alCons(xaGtypMkJa(xaGtypResolveList(nth(2, t0), alHead(dyn), nil)), dyn)
	} else {
		return alCons(nil, dyn)
	}
}

// Merges one key or value slot `t0` into an inferred map builder slot `m0`, preserving join-synthesized `"ja"`
// provenance on an empty builder's open variable and closing any `"ja"`-vs-negative-obligation slot via join.
// local
func xaGtypPutInferredSlot(t0 any, m0 any, dyn any, strictP any) any {
	subst := alHead(dyn)
	dm := xaGtypDerefRaw(m0, subst)
	if alEqual(m0, "__het__") {
		return alCons("__het__", dyn)
	} else if (alTruthy(xaGtypOpenUvP(dm)) && (alTruthy(xaGtypJaP(t0)) || alTruthy(xaGtypEaP(t0)))) {
		return alCons(t0, alCons(xaAvlPut(xaGtypUvKey(nth(1, dm)), t0, subst), alTail(dyn)))
	} else if alTruthy(xaGtypJaWashP(t0, m0, subst)) {
		jr := xaGtypJoin2Strict(t0, m0, dyn, true)
		if ((alHead(jr) == nil) || alTruthy(xaGtypJaP(alHead(jr)))) {
			return alCons("__het__", alTail(jr))
		} else {
			return jr
		}
	} else {
		ur := xaGtypUnifyOne(t0, m0, dyn)
		if alTruthy(alHead(ur)) {
			return xaGtypStrictPidMerge2(t0, m0, m0, alTail(ur), strictP)
		} else {
			jr := xaGtypJoin2Strict(t0, m0, dyn, true)
			if ((alHead(jr) == nil) || alTruthy(xaGtypJaP(alHead(jr)))) {
				return alCons("__het__", alTail(jr))
			} else {
				return jr
			}
		}
	}
}

// Widens an inferred map-literal builder `("m" "map" (K V))` on `put`/`map-put`, promoting `nil` + `T` to `(? T)`,
// preserving typed `(pid M)` protocols recursively under `--strict-types` (`strict-p`), and marking concrete
// mismatches as `"__het__"` so heterogeneous option maps remain valid as `map` / `(map K any)`.
func xaGtypPutInferredMap(margs any, tk0 any, tv0 any, dyn any, strictP any) any {
	tk := xaSymWidenDeep(xaGtypDerefRaw(tk0, alHead(dyn)))
	tv := xaSymWidenDeep(xaGtypDerefRaw(tv0, alHead(dyn)))
	rk := xaGtypPutInferredSlot(tk, nth(0, margs), dyn, strictP)
	nk := alHead(rk)
	dyn1 := alTail(rk)
	rv := xaGtypPutInferredSlot(tv, nth(1, margs), dyn1, strictP)
	nv := alHead(rv)
	dyn2 := alTail(rv)
	return alCons(xaGtypResolveEval([]any{"m", "map", []any{nk, nv}}, alHead(dyn2), nil), dyn2)
}

// Tests whether a dereferenced type term is bare `"pvec"` or parameterized `("g" "pvec" ...)`.
func xaGtypIsPvecTypeP(t0 any) any {
	return (alEqual(t0, "pvec") || (pairp(t0) && alEqual(alHead(t0), "g") && alEqual(nth(1, t0), "pvec")))
}

// Tests whether a base type string names a packed flat vector (`i64-vec`, `f64-vec`, `f32-vec`, `i32-vec`, `u8-vec`).
func xaGtypPackedVecStrP(t0 any) any {
	return alAnd(
		stringp(t0),
		func() any {
			return xaStrIn(t0, "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec")
		},
	)
}

// Tests whether a base type string names a non-container scalar type rejected by `vec-set`/`put`.
func xaGtypScalarStrP(t0 any) any {
	return alAnd(
		stringp(t0),
		func() any {
			return alOr(
				xaSymLitP(t0),
				func() any {
					return xaStrIn(
						t0,
						"i64",
						"f64",
						"bool",
						"str",
						"sym",
						"slice",
						"strbuf",
						"ext-bytes",
						"mut-bytes",
						"pid",
						"fn",
						"future",
						"nil",
					)
				},
			)
		},
	)
}

// Length of a literal list argument (`(list e ...)`, `'(e ...)`, `nil`) written at a call site, or `nil`
// when the argument is anything else or `list` is shadowed by a local or user definition.
func xaGtypLitListLen(x any, env any, state any) any {
	if (x == nil) {
		return 0
	} else if alEqual(x, []any{alSym("quote"), nil}) {
		return 0
	} else if (pairp(x) == nil) {
		return nil
	} else if (symbolp(alHead(x)) && alEqual(alStr(alHead(x)), "quote") && alEqual(xaListLen(alTail(x)), 1)) {
		q := nth(1, x)
		if (pairp(q) && alTruthy(xaProperListP(q))) {
			return xaListLen(q)
		} else {
			return nil
		}
	} else if (symbolp(alHead(x)) &&
		alTruthy(xaProperListP(x)) &&
		alEqual(xaBiName(alStr(alHead(x))), "list") &&
		alTruthy(xaGtypUnshadowedBiP(alStr(alHead(x)), env, state))) {
		return xaListLen(alTail(x))
	} else {
		return nil
	}
}

// Explicit-stack test for effect information anywhere inside an instantiated type term: a function type
// carrying a non-empty effect annotation, or a bare effect argument. Only such a slot needs the precise
// closed union below; every other slot keeps the gradual `any` the checker already produced, so inference
// elsewhere is untouched.
func xaGtypTypeHasEffP(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		t0 := alHead(stk)
		rem := alTail(stk)
		if (pairp(t0) == nil) {
			return xaGtypTypeHasEffP(rem)
		} else if alEqual(alHead(t0), "eff") {
			return true
		} else if (alEqual(alHead(t0), "fn") && alTruthy(xaGtypEffNonemptyP(xaGtypFnEff(t0)))) {
			return true
		} else {
			return xaGtypTypeHasEffP(alCons(alHead(t0), alCons(alTail(t0), rem)))
		}
	}
}

// Reports whether a parsed `("eff" mask evars)` record constrains anything at all (a capability bit or an
// effect variable); `!pure` and a missing annotation both constrain nothing.
func xaGtypEffNonemptyP(ef any) any {
	return (pairp(ef) && ((!(alEqual(nth(1, ef), 0))) || pairp(nth(2, ef))))
}

// Slot-`idx` raw field type of every ADT variant, instantiated under `tmap`; `nil` when any variant lacks
// that slot, because then the read says nothing at all about the value.
func xaGtypAdtSlotTypes(vars any, idx any, tmap any, st0 any, acc any) any {
	if (vars == nil) {
		return reverse(acc)
	} else if (pairp(alHead(vars)) == nil) {
		return nil
	} else if (xaListLen(alTail(alHead(vars))) < idx) {
		return nil
	} else {
		return xaGtypAdtSlotTypes(
			alTail(vars),
			idx,
			tmap,
			st0,
			alCons(xaGtypRawEval(nth((idx - 1), alTail(alHead(vars))), tmap, st0, nil), acc),
		)
	}
}

// Type of `(at adt idx)` when the variant is not statically known: the closed union of that slot across
// every variant, so a callback read out of an effect-parameterized ADT keeps its effect instead of
// decaying to gradual `any` and smuggling the capability past the checker. Slots that carry no effect at
// all stay `any`, exactly as before, because `match` already refines them far more precisely.
func xaGtypAdtSlotType(vars any, idx any, tmap any, st0 any) any {
	ts := xaGtypAdtSlotTypes(vars, idx, tmap, st0, nil)
	if ((ts == nil) || (xaGtypTypeHasEffP(ts) == nil)) {
		return nil
	} else {
		return xaGtypMkOr(ts)
	}
}

// Tests whether a dereferenced type can never hold a flat vector, tuple, struct or ADT value (the only values the
// runtime `vec-len` accepts), so the call is rejected statically; unknown and rigid types stay gradual.
func xaGtypNonvecKnownP(t0 any) any {
	if stringp(t0) {
		return (!(alEqual(t0, "vec") ||
			alEqual(t0, "__err__") ||
			alEqual(t0, "__het__") ||
			alTruthy(xaTypIsStructP(t0))))
	} else if (pairp(t0) && alEqual(alHead(t0), "fn")) {
		return true
	} else if (pairp(t0) && (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m"))) {
		return xaStrIn(nth(1, t0), "list", "pair", "map", "pvec", "future", "pid")
	} else if (pairp(t0) && alEqual(alHead(t0), "h")) {
		return (!(alEqual(nth(1, t0), "vec")))
	} else if alTruthy(xaGtypVnP(t0)) {
		return (!(alEqual(nth(1, t0), "vec")))
	} else {
		return nil
	}
}

// Tests whether a dereferenced type (or a nullable type's payload) is a scalar, function, future or pid, or a closed
// union with such a member, which the runtime `len` may reject; strings, slices, lists, maps, vectors and packed
// vectors stay legal.
func xaGtypNolenKnownP(t0 any) any {
	if (pairp(t0) && alEqual(alHead(t0), "?")) {
		return xaGtypNolenKnownP(nth(1, t0))
	} else if stringp(t0) {
		return xaStrIn(
			t0,
			"i64",
			"f64",
			"bool",
			"sym",
			"strbuf",
			"ext-bytes",
			"mut-bytes",
			"pid",
			"fn",
			"future",
		)
	} else if (pairp(t0) && alEqual(alHead(t0), "fn")) {
		return true
	} else if (pairp(t0) && (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m"))) {
		return xaStrIn(nth(1, t0), "future", "pid")
	} else if alTruthy(xaGtypOrP(t0)) {
		return xaGtypOrNonLenP(nth(1, t0))
	} else {
		return nil
	}
}

// Tests whether a dereferenced type is a scalar, function, future, pid or map, or a closed union with a member the
// runtime `at` never indexes (see `xa-gtyp-or-non-idx-p`); strings, slices, lists, pairs, vectors and packed
// vectors stay legal.
func xaGtypNoidxKnownP(t0 any) any {
	if stringp(t0) {
		return xaStrIn(
			t0,
			"i64",
			"f64",
			"bool",
			"sym",
			"strbuf",
			"ext-bytes",
			"mut-bytes",
			"pid",
			"fn",
			"future",
			"map",
		)
	} else if (pairp(t0) && alEqual(alHead(t0), "fn")) {
		return true
	} else if (pairp(t0) && (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m"))) {
		return xaStrIn(nth(1, t0), "map", "future", "pid")
	} else if alTruthy(xaGtypOrP(t0)) {
		return xaGtypOrNonIdxP(nth(1, t0))
	} else {
		return nil
	}
}

// Tests whether the module runs full generic checking (`--strict-types` or any parameterized annotation), where a
// builtin argument of a statically known wrong kind is rejected instead of left to the runtime check; untyped
// modules stay gradual even when inference derives a precise type.
func xaGtypGenCtxP(state any) any {
	return (!(xaSbHasP(" ?has_gen", alVecRef(state, 3)) == nil))
}

// Infers element/field types of `vec-ref`/`at`, handling `(tuple T1 ... TN)` constant-index bounds and slot types,
// rejecting nullable `(? T)` and `pvec` (and non-vec targets on `vec-ref`), plus structs/ADTs/containers.
func xaGtypEvalVecref(hn any, args_orig any, arg_vals any, env any, state any, dyn any) any {
	st0 := alVecRef(state, 3)
	arg0 := alHead(args_orig)
	idx := nth(1, args_orig)
	t0 := xaGtypDeref(alHead(arg_vals), alHead(dyn))
	_dop := xaTrdynOpaqueChk(hn, t0, state)
	if alEqual(t0, "__err__") {
		return alCons("__err__", dyn)
	} else if alTruthy(xaGtypIsPvecTypeP(t0)) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" does not support pvec (use pvec-ref), got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))))
	} else if (pairp(t0) && alEqual(alHead(t0), "?")) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" expected non-nullable container, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))))
	} else if alTruthy(xaGtypVnP(t0)) {
		if (alEqual(hn, "vec-ref") && (alEqual(nth(1, t0), "vec") == nil)) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to vec-ref expected vec, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))
		} else {
			dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
			_b := xaGtypChkVecnIdx(
				hn,
				func() any { if alTruthy(xaGtypVnInferredP(t0)) { return nil }; return idx }(),
				nth(3, t0),
				state,
			)
			return alCons(xaGtypResolveEval(nth(2, t0), alHead(dyn1), nil), dyn1)
		}
	} else if (pairp(t0) && alEqual(alHead(t0), "g") && alEqual(nth(1, t0), "tuple")) {
		return xaGtypEvalVecrefTuple(hn, idx, nth(2, t0), arg_vals, state, dyn)
	} else if (pairp(t0) &&
		alEqual(alHead(t0), "g") &&
		alEqual(xaListLen(nth(2, t0)), 1) &&
		alEqual(nth(1, t0), "vec")) {
		dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
		return alCons(xaGtypResolveEval(alHead(nth(2, t0)), alHead(dyn1), nil), dyn1)
	} else if (pairp(t0) &&
		alEqual(alHead(t0), "g") &&
		alEqual(xaListLen(nth(2, t0)), 1) &&
		alEqual(nth(1, t0), "list")) {
		if alEqual(hn, "at") {
			dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
			return alCons(xaGtypResolveEval(alHead(nth(2, t0)), alHead(dyn1), nil), dyn1)
		} else {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to vec-ref expected vec, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))
		}
	} else if (pairp(t0) && alEqual(alHead(t0), "h")) {
		if (alEqual(nth(1, t0), "vec") || (alEqual(hn, "at") && alEqual(nth(1, t0), "list"))) {
			dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
			lits := xaNthSafe(2, t0)
			return xaGtypVecrefNegChk(
				hn,
				t0,
				idx,
				state,
				func() any {
					if (alEqual(nth(1, t0), "vec") && pairp(lits) && numberp(idx) && (!f64p(idx))) {
						n := xaListLen(lits)
						ridx := func() any { if (idx < 0) { return (n + idx) }; return idx }()
						if ((ridx >= 0) && (ridx < n)) {
							return alCons(xaGtypResolveEval(nth(ridx, lits), alHead(dyn1), nil), dyn1)
						} else {
							return alCons(nil, dyn1)
						}
					} else {
						return xaGtypVecrefHetDyn(lits, state, dyn1)
					}
				}(),
			)
		} else {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" expected vec, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))))
		}
	} else if (alEqual(hn, "at") && alEqual(t0, "nil")) {
		dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
		return alCons("nil", dyn1)
	} else if alEqual(t0, "vec") {
		dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
		return xaGtypVecrefNegChk(hn, t0, idx, state, alCons(nil, dyn1))
	} else if alTruthy(xaGtypVecTpP(t0)) {
		dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
		return xaGtypVecrefNegChk(
			hn,
			t0,
			idx,
			state,
			alCons(func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypTpElem(t0, "#e") }; return nil }(), dyn1),
		)
	} else if (stringp(xaGtypTpRefKind(t0)) && alTruthy(xaTypIsStructP(xaGtypTpRefKind(t0)))) {
		dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
		rk := xaGtypTpRefKind(t0)
		if (numberp(idx) && (idx >= 1)) {
			tm := xaSbGetVal(alCat(" ?typmeta:", alSub(rk, 7, alLen(rk))), st0)
			if ((!(tm == nil)) && (nth(3, tm) == nil) && (idx <= xaListLen(nth(2, tm)))) {
				return alCons(xaGtypRawEval(nth((idx - 1), nth(2, tm)), xaGtypTmOwnTmap(tm), st0, nil), dyn1)
			} else {
				return alCons(xaGtypNormBase(xaTypStField(rk, idx, st0)), dyn1)
			}
		} else {
			return xaGtypVecrefNegChk(
				hn,
				t0,
				idx,
				state,
				alCons(func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypTpElem(t0, "#e") }; return nil }(), dyn1),
			)
		}
	} else if (alEqual(hn, "at") && alEqual(xaGtypTpRefKind(t0), "pair")) {
		dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
		return xaGtypVecrefNegChk(
			hn,
			t0,
			idx,
			state,
			alCons(func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypTpElem(t0, "#e") }; return nil }(), dyn1),
		)
	} else if (alEqual(hn, "at") &&
		alTruthy(xaStrIn(
			xaGtypTpRefKind(t0),
			"nil",
			"str",
			"slice",
			"i64-vec",
			"f64-vec",
			"f32-vec",
			"i32-vec",
			"u8-vec",
		))) {
		dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
		rk := xaGtypTpRefKind(t0)
		if alEqual(rk, "nil") {
			return alCons("nil", dyn1)
		} else {
			return xaGtypEvalVecrefPrim(rk, dyn1)
		}
	} else if (pairp(t0) && alEqual(alHead(t0), "tp")) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(func() any { if alEqual(hn, "at") { return " expected indexable, got " }; return " expected vec, got " }(), xaGtypFmtEval(t0, alHead(dyn), nil)))))))
	} else if (alEqual(hn, "at") &&
		((pairp(t0) && alEqual(alHead(t0), "fn")) ||
			alTruthy(xaGtypNoLenP(t0)) ||
			(alTruthy(xaGtypOrP(t0)) && alTruthy(xaGtypOrNonLenP(nth(1, t0)))) ||
			(alTruthy(xaGtypNoidxKnownP(t0)) && alTruthy(xaGtypGenCtxP(state))))) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to at expected str, list, vec, typed vec, or slice, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))
	} else if (alEqual(hn, "vec-ref") &&
		((pairp(t0) && alEqual(alHead(t0), "fn")) ||
			(pairp(t0) &&
				(alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m")) &&
				alTruthy(xaStrIn(nth(1, t0), "map", "pair", "future", "pid"))) ||
			(alTruthy(xaGtypOrP(t0)) && alTruthy(xaGtypOrNonVecP(nth(1, t0)))) ||
			(stringp(t0) && (!alTruthy(xaTypIsStructP(t0)))))) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to vec-ref expected vec, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))
	} else if (numberp(idx) && (idx >= 1)) {
		return xaGtypEvalVecrefSlot(hn, arg0, idx, t0, args_orig, arg_vals, env, st0, state, dyn)
	} else {
		dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
		if alTruthy(xaGtypOrP(t0)) {
			return xaGtypEvalVecrefOr(hn, nth(1, t0), t0, idx, args_orig, arg_vals, env, state, dyn1)
		} else {
			return xaGtypVecrefNomDyn(hn, t0, idx, state, dyn1)
		}
	}
}

// Preserves a nominal struct only for a literal, in-bounds data slot and a value compatible with its field.
// `vec any` carries no nominal type or field information, including for ADTs whose variant is unknown, and is also
// the result when the field's type has a bottom slot (a phantom type argument) the stored value may fill.
func xaGtypEvalVecsetStruct(hn any, tp any, name any, targs any, idx any, tidx any, tval any, state any, dyn any) any {
	st0 := alVecRef(state, 3)
	tm := xaSbGetVal(alCat(" ?typmeta:", name), st0)
	_seal := func() any { if (tm == nil) { return true }; return xaRefVecsetSeal(hn, name) }()
	dyn1 := xaGtypChkArgPairs(hn, []any{tidx}, []any{"i64"}, state, dyn)
	wide := []any{"g", "vec", []any{nil}}
	if ((!(tm == nil)) &&
		(nth(3, tm) == nil) &&
		numberp(idx) &&
		alTruthy(xaFixnumFits(idx)) &&
		(idx >= 1) &&
		(idx <= xaListLen(nth(2, tm)))) {
		tmap := xaGtypBindTmap(nth(1, tm), targs, nil)
		expf := xaGtypRawEval(nth((idx - 1), nth(2, tm)), tmap, st0, nil)
		if ((!(xaGtypDeref(expf, alHead(dyn1)) == nil)) && (xaGtypDeref(tval, alHead(dyn1)) == nil)) {
			return alCons(wide, dyn1)
		} else {
			dyn2 := xaGtypChkArgPairs(hn, []any{tval}, []any{expf}, state, dyn1)
			return alCons(func() any { if alTruthy(xaGtypHasBotP(expf, alHead(dyn2))) { return wide }; return xaGtypResolveEval(tp, alHead(dyn2), nil) }(), dyn2)
		}
	} else {
		return alCons(wide, dyn1)
	}
}

// Explicit-stack strict-fit check for variable-index tuple updates: ensures `tval` does not rely on gradual `any` or
// unparameterized container wildcards (`vec`, `list`, `fn`, `(vec any)`, etc.) to satisfy a more specific slot type.
func xaGtypSlotStrictFitP(stk any, subst any) any {
	if (stk == nil) {
		return true
	} else {
		pr := alHead(stk)
		rem := alTail(stk)
		a := xaGtypDeref(alHead(pr), subst)
		b := xaGtypDeref(alTail(pr), subst)
		if ((b == nil) || alEqual(b, "__err__") || alEqual(a, "__err__")) {
			return xaGtypSlotStrictFitP(rem, subst)
		} else if (a == nil) {
			return nil
		} else if (pairp(a) && alEqual(alHead(a), "uv")) {
			return xaGtypSlotStrictFitP(rem, subst)
		} else if (pairp(b) && alEqual(alHead(b), "uv")) {
			return xaGtypSlotStrictFitP(rem, subst)
		} else if (pairp(a) && alEqual(alHead(a), "u")) {
			return xaGtypSlotStrictFitP(alCons(alCons(nth(1, a), b), alCons(alCons(nth(2, a), b), rem)), subst)
		} else if (pairp(b) && alEqual(alHead(b), "u")) {
			return xaGtypSlotStrictFitP(alCons(alCons(a, nth(1, b)), alCons(alCons(a, nth(2, b)), rem)), subst)
		} else if (pairp(b) && alEqual(alHead(b), "?")) {
			if alEqual(a, "nil") {
				return xaGtypSlotStrictFitP(rem, subst)
			} else if (pairp(a) && alEqual(alHead(a), "?")) {
				return xaGtypSlotStrictFitP(alCons(alCons(nth(1, a), nth(1, b)), rem), subst)
			} else {
				return xaGtypSlotStrictFitP(alCons(alCons(a, nth(1, b)), rem), subst)
			}
		} else if (pairp(a) && alEqual(alHead(a), "?")) {
			return nil
		} else if (stringp(a) &&
			pairp(b) &&
			(alEqual(alHead(b), "g") || alEqual(alHead(b), "m") || alEqual(alHead(b), "fn"))) {
			if (alEqual(a, "nil") && alEqual(alHead(b), "g") && alEqual(nth(1, b), "list")) {
				return xaGtypSlotStrictFitP(rem, subst)
			} else if (alTruthy(xaTypIsStructP(a)) &&
				alEqual(alHead(b), "g") &&
				alEqual(nth(1, b), "vec") &&
				alEqual(xaListLen(nth(2, b)), 1) &&
				(xaGtypDeref(alHead(nth(2, b)), subst) == nil)) {
				return xaGtypSlotStrictFitP(rem, subst)
			} else {
				return nil
			}
		} else if (pairp(a) && alEqual(alHead(a), "h") && pairp(b) && alEqual(alHead(b), "g")) {
			if (alEqual(nth(1, a), "vec") && alEqual(nth(1, b), "tuple")) {
				lits := xaNthSafe(2, a)
				es := nth(2, b)
				if (pairp(lits) && alEqual(xaListLen(lits), xaListLen(es))) {
					return xaGtypSlotStrictFitP(xaGtypPushPairs(lits, es, rem), subst)
				} else {
					return nil
				}
			} else if (alEqual(nth(1, a), nth(1, b)) &&
				alEqual(xaListLen(nth(2, b)), 1) &&
				(xaGtypDeref(alHead(nth(2, b)), subst) == nil)) {
				return xaGtypSlotStrictFitP(rem, subst)
			} else {
				return nil
			}
		} else if (pairp(a) && alEqual(alHead(a), "fn") && pairp(b) && alEqual(alHead(b), "fn")) {
			if alEqual(xaListLen(nth(1, a)), xaListLen(nth(1, b))) {
				return xaGtypSlotStrictFitP(
					alCons(alCons(nth(2, a), nth(2, b)), xaGtypPushPairs(nth(1, b), nth(1, a), rem)),
					subst,
				)
			} else {
				return nil
			}
		} else if (pairp(a) &&
			pairp(b) &&
			(alEqual(alHead(a), "g") || alEqual(alHead(a), "m")) &&
			(alEqual(alHead(b), "g") || alEqual(alHead(b), "m"))) {
			if (alEqual(nth(1, a), nth(1, b)) && alEqual(xaListLen(nth(2, a)), xaListLen(nth(2, b)))) {
				return xaGtypSlotStrictFitP(
					xaGtypPushGArgs(nth(1, a), xaGtypInvMode(nth(1, a)), nth(2, a), nth(2, b), subst, 0, rem),
					subst,
				)
			} else if (alEqual(nth(1, a), "vec") && alEqual(nth(1, b), "tuple")) {
				lits := xaNthSafe(3, a)
				es := nth(2, b)
				if (pairp(lits) && alEqual(xaListLen(lits), xaListLen(es))) {
					return xaGtypSlotStrictFitP(xaGtypPushPairs(lits, es, rem), subst)
				} else {
					return nil
				}
			} else if (alEqual(nth(1, a), "tuple") && alEqual(nth(1, b), "vec") && alEqual(xaListLen(nth(2, b)), 1)) {
				return xaGtypSlotStrictFitP(xaGtypPushAllToOne(nth(2, a), alHead(nth(2, b)), rem), subst)
			} else if (alEqual(nth(1, a), "pair") &&
				alEqual(xaListLen(nth(2, a)), 2) &&
				alEqual(nth(1, b), "list") &&
				alEqual(xaListLen(nth(2, b)), 1)) {
				return xaGtypSlotStrictFitP(
					alCons(alCons(nth(0, nth(2, a)), nth(0, nth(2, b))), alCons(alCons(nth(1, nth(2, a)), b), rem)),
					subst,
				)
			} else {
				return nil
			}
		} else {
			return xaGtypSlotStrictFitP(rem, subst)
		}
	}
}

// Non-constant-index `vec-set`/`put` on a tuple: `(t . dyn')` when the value strictly fits every slot type without
// gradual wildcard downcasting (so no slot can be silently retyped), else `(nil . dyn)` to widen to `(vec any)`.
func xaGtypFitsAllSlots(ts any, tval any, dyn any) any {
	if (ts == nil) {
		return alCons(true, dyn)
	} else if (xaGtypSlotStrictFitP([]any{alCons(tval, alHead(ts))}, alHead(dyn)) == nil) {
		return alCons(nil, dyn)
	} else {
		ur := xaGtypCompatOne(tval, xaGtypBotExp(tval, alHead(ts), alHead(dyn)), dyn)
		if alTruthy(alHead(ur)) {
			return xaGtypFitsAllSlots(alTail(ts), tval, alTail(ur))
		} else {
			return alCons(nil, dyn)
		}
	}
}

// Obligations a vector update keeps: those of the container `t0` (a heterogeneous vector's own, a tuple's obligated
// slots, or `t0` itself, as a type parameter marked owing one in a generic re-check) and of the stored value `tval`
// (`xa-gtyp-het-obl-collect`); nil when none owes a negative effect claim.
func xaGtypVecsetObl(t0 any, tval any, subst any) any {
	own := func() any {
		if (pairp(t0) && alEqual(alHead(t0), "h")) {
			return xaGtypHetOwnObl(t0, subst)
		} else if (pairp(t0) && alEqual(alHead(t0), "g") && alEqual(nth(1, t0), "tuple")) {
			return xaGtypHetOblCollect(nth(2, t0), subst, nil)
		} else {
			return xaGtypHetOblCollect([]any{t0}, subst, nil)
		}
	}()
	return xaGtypHetOblUnion(own, xaGtypHetOblCollect([]any{tval}, subst, nil))
}

// Type of a `vec-set`/`put` that widens `t0` to the bare vector `wide`: an element-less heterogeneous vector owing
// the obligations `xa-gtyp-vecset-obl` collects, so `(vec-set (vec 1 "a") 0 pure-g)` reads back no `any`.
func xaGtypVecsetWiden(t0 any, tval any, wide any, subst any) any {
	obl := xaGtypVecsetObl(t0, tval, subst)
	if pairp(obl) {
		return xaGtypMkH("vec", nil, obl)
	} else {
		return wide
	}
}

// First type of `ts` owing a negative effect obligation (`xa-gtyp-eff-claim-neg-p`), else nil.
func xaGtypFirstNeg(ts any, subst any) any {
	if (ts == nil) {
		return nil
	} else if alTruthy(xaGtypEffClaimNegP(alHead(ts), subst)) {
		return alHead(ts)
	} else {
		return xaGtypFirstNeg(alTail(ts), subst)
	}
}

// Refuses a container update `hn` storing the types `ts` into a slot of type `r` when one of them owes a negative
// effect obligation that `r` does not (a bare `map`, an `any` container or a `"__het__"` slot reads it back as `any`).
// A slot demanding bottom where the obligation was owed accepts nothing there, so it stands (`xa-gtyp-join-keep-neg`).
func xaGtypNegKeptChk(hn any, ts any, r any, state any, subst any) any {
	bad := xaGtypFirstNeg(ts, subst)
	if ((bad == nil) ||
		alTruthy(xaGtypEffClaimNegP(r, subst)) ||
		alTruthy(xaGtypBotPosLoop([]any{alCons(r, nil)}, subst, 0, nil))) {
		return true
	} else {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": ", alCat(hn, alCat(" would widen ", alCat(xaGtypFmtEval(bad, subst, nil), ", which owes an effect obligation, to any (give the container a precise element type)")))))))
	}
}

// Answer `res` (`(type . dyn)`) of a container update `hn` storing `ts`, checked by `xa-gtyp-neg-kept-chk` against
// the answer's own type (an `"__err__"` answer stands).
func xaGtypUpdKeepNeg(hn any, ts any, res any, state any) any {
	if (alEqual(alHead(res), "__err__") || alTruthy(xaGtypHasErrP(ts))) {
		return res
	} else {
		_k := xaGtypNegKeptChk(hn, ts, alHead(res), state, alHead(alTail(res)))
		return res
	}
}

// True when a type of `ts` is the diverging `"__err__"`: the update never returns, so nothing is stored.
func xaGtypHasErrP(ts any) any {
	if (ts == nil) {
		return nil
	} else if alEqual(alHead(ts), "__err__") {
		return true
	} else {
		return xaGtypHasErrP(alTail(ts))
	}
}

// Record-site answer `res`: a `put`/`map-put`/`map-merge` is checked by `xa-gtyp-upd-keep-neg` over every argument, so
// a record widened to a bare `map` keeps no obligation it cannot owe, and a `get`/`get-or` read (dynamic key into an
// open record) by `xa-gtyp-neg-kept-chk` over the record and default, so neither is read back as `any`.
func xaGtypRecUpdKeepNeg(hn any, arg_vals any, res any, state any) any {
	if alTruthy(xaStrIn(hn, "put", "map-put", "map-merge")) {
		return xaGtypUpdKeepNeg(hn, arg_vals, res, state)
	} else if (alTruthy(xaStrIn(hn, "get", "map-get", "get-or", "map-get-or")) && (alHead(res) == nil)) {
		_k := xaGtypNegKeptChk(
			hn,
			alCons(alHead(arg_vals), alTail(alTail(arg_vals))),
			alHead(res),
			state,
			alHead(alTail(res)),
		)
		return res
	} else {
		return res
	}
}

// `xa-gtyp-put-inferred-map` with each new key and value slot checked (`xa-gtyp-neg-kept-chk`) against the stored
// key or value and the builder's old slot, so neither obligation is widened to `"__het__"`.
func xaGtypPutInferredMapChk(hn any, margs any, tk any, tv any, state any, dyn any) any {
	res := xaGtypPutInferredMap(margs, tk, tv, dyn, alVecRef(state, 10))
	r := alHead(res)
	subst := alHead(alTail(res))
	sl := func() any { if (pairp(r) && alTruthy(xaStrIn(alHead(r), "m", "g")) && alEqual(xaListLen(nth(2, r)), 2)) { return nth(2, r) }; return []any{r, r} }()
	_k := xaGtypNegKeptChk(hn, []any{tk, nth(0, margs)}, nth(0, sl), state, subst)
	_v := xaGtypNegKeptChk(hn, []any{tv, nth(1, margs)}, nth(1, sl), state, subst)
	return res
}

// `map-merge` of two inferred map builders with slot types `a0`/`a1` (key, value): joins each slot (`"__het__"`
// when the join fails) and refuses (`xa-gtyp-neg-kept-chk`) a slot whose join drops an obligation one side owes.
func xaGtypMergeInferredMaps(hn any, a0 any, a1 any, state any, dyn any) any {
	jk := xaGtypJoin2Strict(nth(0, a0), nth(0, a1), dyn, true)
	nk := func() any { if ((alHead(jk) == nil) || alTruthy(xaGtypJaP(alHead(jk)))) { return "__het__" }; return alHead(jk) }()
	dyn1 := alTail(jk)
	jv := xaGtypJoin2Strict(nth(1, a0), nth(1, a1), dyn1, true)
	nv := func() any { if ((alHead(jv) == nil) || alTruthy(xaGtypJaP(alHead(jv)))) { return "__het__" }; return alHead(jv) }()
	dyn2 := alTail(jv)
	_k := xaGtypNegKeptChk(hn, []any{nth(0, a0), nth(0, a1)}, nk, state, alHead(dyn2))
	_v := xaGtypNegKeptChk(hn, []any{nth(1, a0), nth(1, a1)}, nv, state, alHead(dyn2))
	return alCons(xaGtypResolveEval([]any{"m", "map", []any{nk, nv}}, alHead(dyn2), nil), dyn2)
}

// Types `vec-set`/`put` updates by collection kind, checking parameterized element types and struct fields; an updated
// element, slot, key or value type keeps its bottom slots filled from the stored value (`xa-gtyp-bot-keep`).
func xaGtypEvalVecset(hn any, args_orig any, arg_vals any, state any, dyn any) any {
	t0 := xaGtypDeref(nth(0, arg_vals), alHead(dyn))
	_dop := xaTrdynOpaqueChk(hn, t0, state)
	_useal := xaRefVecsetOrSeal(hn, t0, alVecRef(state, 3))
	idx := nth(1, args_orig)
	t1 := nth(1, arg_vals)
	tval := nth(2, arg_vals)
	if alEqual(t0, "__err__") {
		return alCons("__err__", dyn)
	} else if alTruthy(xaGtypIsPvecTypeP(t0)) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" does not support pvec (use pvec-set), got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))))
	} else if (pairp(t0) && alEqual(alHead(t0), "?")) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" expected non-nullable container, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))))
	} else if alTruthy(xaGtypVnP(t0)) {
		dyn1 := xaGtypChkArgPairs(hn, []any{t1}, []any{"i64"}, state, dyn)
		_b := xaGtypChkVecnIdx(
			hn,
			func() any { if alTruthy(xaGtypVnInferredP(t0)) { return nil }; return idx }(),
			nth(3, t0),
			state,
		)
		dyn2 := xaGtypChkArgPairs(
			hn,
			[]any{tval},
			[]any{xaGtypBotExp(tval, nth(2, t0), alHead(dyn1))},
			state,
			dyn1,
		)
		if (alEqual(hn, "vec-set") && (alEqual(nth(1, t0), "vec") == nil)) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to vec-set expected vec, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))
		} else {
			return alCons(xaGtypResolveEval(
				xaGtypMkVnK(
					nth(1, t0),
					xaGtypBotKeep(tval, nth(2, t0), alHead(dyn2)),
					nth(3, t0),
					xaNthSafe(4, t0),
				),
				alHead(dyn2),
				nil,
			), dyn2)
		}
	} else if (pairp(t0) && alEqual(alHead(t0), "g") && alEqual(nth(1, t0), "tuple")) {
		return xaGtypEvalVecsetTuple(hn, t0, idx, t1, tval, state, dyn)
	} else if (pairp(t0) &&
		alEqual(alHead(t0), "g") &&
		alEqual(xaListLen(nth(2, t0)), 1) &&
		alEqual(nth(1, t0), "vec")) {
		el0 := alHead(nth(2, t0))
		dyn2 := xaGtypChkArgPairs(
			hn,
			[]any{t1, tval},
			[]any{"i64", xaGtypBotExp(tval, el0, alHead(dyn))},
			state,
			dyn,
		)
		mr := xaGtypStrictPidMerge2(tval, el0, el0, dyn2, alVecRef(state, 10))
		return alCons([]any{"g", "vec", []any{alHead(mr)}}, alTail(mr))
	} else if (alEqual(t0, "vec") || (pairp(t0) && alEqual(alHead(t0), "h") && alEqual(nth(1, t0), "vec"))) {
		return xaGtypVecsetHetArm(hn, t0, t1, tval, state, dyn)
	} else if (alTruthy(xaGtypVecTpP(t0)) ||
		(stringp(xaGtypTpRefKind(t0)) && alTruthy(xaTypIsStructP(xaGtypTpRefKind(t0))))) {
		dyn2 := xaGtypChkArgPairs(hn, []any{t1}, []any{"i64"}, state, dyn)
		return alCons(func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypTpDerived(t0, "#s", "vec") }; return xaGtypVecsetWiden(t0, tval, []any{"g", "vec", []any{nil}}, alHead(dyn2)) }(), dyn2)
	} else if (pairp(t0) &&
		alEqual(alHead(t0), "m") &&
		alEqual(nth(1, t0), "map") &&
		alEqual(xaListLen(nth(2, t0)), 2)) {
		if alEqual(hn, "put") {
			return xaGtypPutInferredMapChk(hn, nth(2, t0), t1, tval, state, dyn)
		} else {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to vec-set expected vec, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))
		}
	} else if (pairp(t0) &&
		alEqual(alHead(t0), "g") &&
		alEqual(nth(1, t0), "map") &&
		alEqual(xaListLen(nth(2, t0)), 2)) {
		if alEqual(hn, "put") {
			dyn2 := xaGtypChkArgPairs(
				hn,
				[]any{t1, tval},
				[]any{
					xaGtypBotExp(t1, nth(0, nth(2, t0)), alHead(dyn)),
					xaGtypBotExp(tval, nth(1, nth(2, t0)), alHead(dyn)),
				},
				state,
				dyn,
			)
			return alCons([]any{
				"g",
				"map",
				[]any{
					xaGtypBotKeep(t1, nth(0, nth(2, t0)), alHead(dyn2)),
					xaGtypBotKeep(tval, nth(1, nth(2, t0)), alHead(dyn2)),
				},
			}, dyn2)
		} else {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to vec-set expected vec, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))
		}
	} else if alEqual(t0, "map") {
		if alEqual(hn, "put") {
			return alCons("map", dyn)
		} else {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), ": argument to vec-set expected vec, got map")))
		}
	} else if (alEqual(hn, "put") && alEqual(xaGtypTpRefKind(t0), "map")) {
		return alCons(xaGtypTpDerived(t0, "#p", "map"), dyn)
	} else if (alEqual(hn, "put") && alTruthy(xaGtypPackedVecStrP(xaGtypTpRefKind(t0)))) {
		rk := xaGtypTpRefKind(t0)
		el := func() any { if (alEqual(rk, "f64-vec") || alEqual(rk, "f32-vec")) { return "f64" }; return "i64" }()
		dyn2 := xaGtypChkArgPairs(hn, []any{t1, tval}, []any{"i64", el}, state, dyn)
		return alCons(rk, dyn2)
	} else if (alEqual(t0, "list") ||
		alEqual(t0, "pair") ||
		(pairp(t0) && alEqual(alHead(t0), "tp")) ||
		(pairp(t0) && alEqual(alHead(t0), "fn")) ||
		(pairp(t0) && alEqual(alHead(t0), "h") && alEqual(nth(1, t0), "list")) ||
		(pairp(t0) &&
			alEqual(alHead(t0), "g") &&
			alTruthy(xaStrIn(nth(1, t0), "list", "pair", "future", "pid"))) ||
		(alTruthy(xaGtypOrP(t0)) && alTruthy(xaGtypOrNonVecP(nth(1, t0)))) ||
		alTruthy(xaGtypScalarStrP(t0))) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(func() any { if alEqual(hn, "put") { return " expected vec/map/packed-vec, got " }; return " expected vec, got " }(), xaGtypFmtEval(t0, alHead(dyn), nil)))))))
	} else if alTruthy(xaGtypOrP(t0)) {
		return xaGtypEvalVecsetOr(hn, nth(1, t0), args_orig, arg_vals, state, dyn)
	} else if alTruthy(xaGtypPackedVecStrP(t0)) {
		if alEqual(hn, "put") {
			el := func() any { if (alEqual(t0, "f64-vec") || alEqual(t0, "f32-vec")) { return "f64" }; return "i64" }()
			dyn2 := xaGtypChkArgPairs(hn, []any{t1, tval}, []any{"i64", el}, state, dyn)
			return alCons(t0, dyn2)
		} else {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to vec-set expected vec, got ", t0))))
		}
	} else if (pairp(t0) && alEqual(alHead(t0), "g")) {
		return xaGtypEvalVecsetStruct(hn, t0, nth(1, t0), nth(2, t0), idx, t1, tval, state, dyn)
	} else if alTruthy(xaTypIsStructP(t0)) {
		return xaGtypEvalVecsetStruct(hn, t0, alSub(t0, 7, alLen(t0)), nil, idx, t1, tval, state, dyn)
	} else {
		return alCons(func() any { if alEqual(hn, "vec-set") { return xaGtypVecsetWiden(t0, tval, "vec", alHead(dyn)) }; return t0 }(), dyn)
	}
}

// Maps a non-pair, non-vector quoted atom to its static type tag (`nil` for non-fixnum bignums or unknown atoms).
func xaGtypQuoteAtomType(x any) any {
	if (x == nil) {
		return "nil"
	} else if alEq(x, true) {
		return "bool"
	} else if f64p(x) {
		return "f64"
	} else if numberp(x) {
		return xaGtypIntLitType(x)
	} else if stringp(x) {
		return "str"
	} else if symbolp(x) {
		return "sym"
	} else {
		return nil
	}
}

// Single-pass zero-frame type inference for a quoted proper list of atoms; returns `'fallback` if any element is
// compound (`pairp`/`vecp`) or the list is improper.
func xaGtypQuoteFlatList(cur any, acc any, hasany any, hds any) any {
	if (cur == nil) {
		if alEqual(acc, "__het__") {
			if alEq(hds, alSym("bad")) {
				return []any{"h", "list"}
			} else {
				return []any{"h", "list", reverse(hds)}
			}
		} else if alTruthy(hasany) {
			return "list"
		} else {
			return []any{"g", "list", []any{acc}}
		}
	} else if (!pairp(cur)) {
		return alSym("fallback")
	} else {
		el := alHead(cur)
		if (pairp(el) || vecp(el)) {
			return alSym("fallback")
		} else {
			t1 := xaGtypQuoteAtomType(el)
			nhds := func() any {
				if alEq(hds, alSym("bad")) {
					return alSym("bad")
				} else if (t1 == nil) {
					return alSym("bad")
				} else if alTruthy(xaStrInListP(t1, hds)) {
					return hds
				} else {
					return alCons(t1, hds)
				}
			}()
			if alEq(acc, alSym("init")) {
				return xaGtypQuoteFlatList(alTail(cur), t1, (t1 == nil), nhds)
			} else if alEqual(acc, "__het__") {
				return xaGtypQuoteFlatList(alTail(cur), "__het__", hasany, nhds)
			} else if (t1 == nil) {
				return xaGtypQuoteFlatList(alTail(cur), acc, true, nhds)
			} else if (acc == nil) {
				return xaGtypQuoteFlatList(alTail(cur), t1, true, nhds)
			} else if alEqual(acc, t1) {
				return xaGtypQuoteFlatList(alTail(cur), acc, hasany, nhds)
			} else if alEqual(acc, "nil") {
				return xaGtypQuoteFlatList(alTail(cur), xaGtypMkOptK(t1, true), hasany, nhds)
			} else if alEqual(t1, "nil") {
				return xaGtypQuoteFlatList(alTail(cur), xaGtypMkOptK(acc, true), hasany, nhds)
			} else if (pairp(acc) && alEqual(alHead(acc), "?") && alEqual(nth(1, acc), t1)) {
				return xaGtypQuoteFlatList(alTail(cur), acc, hasany, nhds)
			} else {
				return xaGtypQuoteFlatList(alTail(cur), "__het__", hasany, nhds)
			}
		}
	}
}

// Incrementally tracks distinct closed element types for heterogeneous quoted lists up to `xa-gtyp-or-lim`.
func xaGtypQuoteAddHds(val any, subst any, hds any, hn any) any {
	if alEq(hds, alSym("bad")) {
		return alCons(alSym("bad"), hn)
	} else {
		d := func() any { if (subst == nil) { return val }; return xaGtypDeref(val, subst) }()
		if (d == nil) {
			return alCons(alSym("bad"), hn)
		} else if alTruthy(xaGtypOrMemberP(d, hds)) {
			return alCons(hds, hn)
		} else if (hn >= xaGtypOrLim()) {
			return alCons(alSym("bad"), hn)
		} else if ((!stringp(d)) && (xaGtypHetClosedP([]any{d}, subst, 0) == nil)) {
			return alCons(alSym("bad"), hn)
		} else {
			return alCons(alCons(d, hds), alWrap((hn + 1)))
		}
	}
}

// Widened, vec-tp-stripped and dereferenced form in which a quoted list element (or the running join) is joined.
func xaGtypQuoteWd(val any, subst any) any {
	return xaSymWidenDeep(xaGtypStripVecTp(xaGtypDeref(val, subst)))
}

// One incremental join step matching `xa-gtyp-join-list-loop` for a quoted proper list element already widened to
// `d2` (xa-gtyp-quote-wd); `acc` is never `"__het__"` here. Returns `(nacc nhasany ndyn)`.
func xaGtypQuoteJoin1(acc any, hasany any, d2 any, dyn any) any {
	subst := alHead(dyn)
	if alEq(acc, alSym("init")) {
		return []any{d2, (d2 == nil), dyn}
	} else if alEqual(d2, "__err__") {
		return []any{acc, hasany, dyn}
	} else if alEqual(acc, "__err__") {
		return []any{d2, hasany, dyn}
	} else if (d2 == nil) {
		return []any{acc, true, dyn}
	} else if (acc == nil) {
		return []any{d2, true, dyn}
	} else {
		d1 := xaGtypQuoteWd(acc, subst)
		if (alEqual(d1, "nil") && alEqual(d2, "nil")) {
			return []any{"nil", hasany, dyn}
		} else if alEqual(d1, "nil") {
			return []any{xaGtypMkOptK(d2, true), hasany, dyn}
		} else if alEqual(d2, "nil") {
			return []any{xaGtypMkOptK(d1, true), hasany, dyn}
		} else if (((pairp(d1) && alEqual(alHead(d1), "uv")) || (pairp(d2) && alEqual(alHead(d2), "uv"))) &&
			(!(alEqual(d1, d2)))) {
			return []any{d1, true, dyn}
		} else if alEqual(d1, d2) {
			return []any{d1, hasany, dyn}
		} else {
			ur := xaGtypUnifyOne(d1, d2, dyn)
			if alTruthy(alHead(ur)) {
				dyn1 := alTail(ur)
				return []any{xaGtypResolveEval(d2, alHead(dyn1), nil), hasany, dyn1}
			} else {
				ur2 := xaGtypUnifyOne(d2, d1, dyn)
				if alTruthy(alHead(ur2)) {
					dyn1 := alTail(ur2)
					return []any{xaGtypResolveEval(d1, alHead(dyn1), nil), hasany, dyn1}
				} else if (alTruthy(xaGtypIsListLikeP(d1)) && alTruthy(xaGtypIsListLikeP(d2))) {
					return []any{"list", hasany, dyn}
				} else if (alTruthy(xaGtypIsVecLikeP(d1)) && alTruthy(xaGtypIsVecLikeP(d2))) {
					return []any{"vec", hasany, dyn}
				} else if (alTruthy(xaGtypTypedPidsP(d1)) && alTruthy(xaGtypTypedPidsP(d2))) {
					return []any{xaGtypMkOr([]any{d1, d2}), hasany, dyn}
				} else {
					return []any{"__het__", hasany, dyn}
				}
			}
		}
	}
}

// Explicit-stack type evaluator for quoted data literals (`'(...)`, `#(...)`, dotted pairs, atoms),
// inferring parameterized `(list T)`/`(vec T)`/`(pair A B)` or heterogeneous `("h" C)` types with exact vector slots.
func xaGtypQuoteEval(qv any, kstk any, dyn any) any {
	if (qv == nil) {
		return xaGtypQuoteCont("nil", kstk, dyn)
	} else if alEq(qv, true) {
		return xaGtypQuoteCont("bool", kstk, dyn)
	} else if f64p(qv) {
		return xaGtypQuoteCont("f64", kstk, dyn)
	} else if numberp(qv) {
		return xaGtypQuoteCont(xaGtypIntLitType(qv), kstk, dyn)
	} else if stringp(qv) {
		return xaGtypQuoteCont("str", kstk, dyn)
	} else if symbolp(qv) {
		return xaGtypQuoteCont(xaSymMk(alStr(qv)), kstk, dyn)
	} else if pairp(qv) {
		if (symbolp(alHead(qv)) && alEqual(alStr(alHead(qv)), "__xa_vec_lit")) {
			elems := alTail(qv)
			if (elems == nil) {
				gid := alTail(dyn)
				return xaGtypQuoteCont(
					[]any{"g", "vec", []any{[]any{"uv", gid}}, alSym("empty")},
					kstk,
					alCons(alHead(dyn), (gid + 1)),
				)
			} else {
				return xaGtypQuoteEval(alHead(elems), alCons([]any{0, "vec", nil, alTail(elems)}, kstk), dyn)
			}
		} else {
			flat := xaGtypQuoteFlatList(qv, alSym("init"), nil, nil)
			if (!(alEq(flat, alSym("fallback")))) {
				return xaGtypQuoteCont(flat, kstk, dyn)
			} else if alTruthy(xaProperListP(qv)) {
				return xaGtypQuoteEval(
					alHead(qv),
					alCons([]any{3, alSym("init"), nil, nil, 0, alTail(qv), nil}, kstk),
					dyn,
				)
			} else {
				return xaGtypQuoteEval(alHead(qv), alCons([]any{1, alTail(qv)}, kstk), dyn)
			}
		}
	} else if vecp(qv) {
		return xaGtypQuoteCont("vec", kstk, dyn)
	} else {
		return xaGtypQuoteCont(nil, kstk, dyn)
	}
}

// Lazily tracks up to `xa-gtyp-or-lim` distinct element types of a quoted list without calling `xa-gtyp-het-closed-p`
// until a conflict actually produces `"__het__"`.
func xaGtypQuoteAddHdsRaw(val any, subst any, hds any, hn any) any {
	if alEq(hds, alSym("bad")) {
		return alCons(alSym("bad"), hn)
	} else {
		d := xaGtypDeref(val, subst)
		if (d == nil) {
			return alCons(alSym("bad"), hn)
		} else if alTruthy(xaGtypOrMemberP(d, hds)) {
			return alCons(hds, hn)
		} else if (hn >= xaGtypOrLim()) {
			return alCons(alSym("bad"), hn)
		} else {
			return alCons(alCons(d, hds), alWrap((hn + 1)))
		}
	}
}

// Validates every lazily collected distinct element type with `xa-gtyp-het-closed-p` once a quoted list turns `"__het__"`.
func xaGtypQuoteCloseHds(xs any, subst any) any {
	if (xs == nil) {
		return true
	} else if (xaGtypHetClosedP([]any{alHead(xs)}, subst, 0) == nil) {
		return nil
	} else {
		return xaGtypQuoteCloseHds(alTail(xs), subst)
	}
}

// Next step after a quoted list element left the running join `acc` unchanged: finish the list type or evaluate the
// next element. `nrm` is `(subst)` once `acc` is known to be its own xa-gtyp-quote-wd form under that substitution.
func xaGtypQuoteElemNext(acc any, hasany any, nhds any, nhn any, todo any, rem any, dyn any, nrm any) any {
	if (todo == nil) {
		return xaGtypQuoteCont(
			func() any {
				if alEqual(acc, "__err__") {
					return []any{"g", "list", []any{[]any{"uv", alTail(dyn)}}}
				} else if (alTruthy(hasany) || (acc == nil)) {
					return "list"
				} else {
					return []any{"g", "list", []any{acc}}
				}
			}(),
			rem,
			func() any { if alEqual(acc, "__err__") { return alCons(alHead(dyn), (alTail(dyn) + 1)) }; return dyn }(),
		)
	} else {
		return xaGtypQuoteEval(
			alHead(todo),
			alCons([]any{3, acc, hasany, nhds, nhn, alTail(todo), nrm}, rem),
			dyn,
		)
	}
}

// Joins one quoted proper-list element `val` into frame `fr` = `(3 acc hasany hds hn todo nrm)`. An element whose
// type already equals `acc`, or whose widened type does while `acc` is its own widened form (checked once per
// substitution), keeps `acc` without a join; `"__het__"` skips widening the element.
func xaGtypQuoteContElem(fr any, rem any, val any, dyn any) any {
	acc := nth(1, fr)
	hasany := nth(2, fr)
	hds := nth(3, fr)
	hn := nth(4, fr)
	todo := nth(5, fr)
	nrm := nth(6, fr)
	wasHet := alEqual(acc, "__het__")
	sval := func() any {
		if (alEq(acc, alSym("init")) || alTruthy(wasHet) || (val == nil)) {
			return nil
		} else if stringp(val) {
			return val
		} else {
			return xaGtypStripVecTp(val)
		}
	}()
	if ((!(sval == nil)) && alEqual(sval, acc)) {
		hr := func() any { if (alEq(hds, alSym("bad")) || alTruthy(xaGtypOrMemberP(val, hds))) { return alCons(hds, hn) }; return xaGtypQuoteAddHdsRaw(val, alHead(dyn), hds, hn) }()
		return xaGtypQuoteElemNext(acc, hasany, alHead(hr), alTail(hr), todo, rem, dyn, nrm)
	} else {
		subst := alHead(dyn)
		d2 := func() any {
			if alTruthy(wasHet) {
				return nil
			} else if stringp(val) {
				return val
			} else {
				return xaGtypQuoteWd(val, subst)
			}
		}()
		if ((!alTruthy(wasHet)) &&
			(!(alEq(acc, alSym("init")))) &&
			(!(acc == nil)) &&
			(!(alEqual(acc, "__err__"))) &&
			alEqual(d2, acc) &&
			((pairp(nrm) && alEq(alHead(nrm), subst)) || alEqual(xaGtypQuoteWd(acc, subst), acc))) {
			hr := func() any { if alEq(hds, alSym("bad")) { return alCons(alSym("bad"), hn) }; return xaGtypQuoteAddHdsRaw(val, subst, hds, hn) }()
			return xaGtypQuoteElemNext(acc, hasany, alHead(hr), alTail(hr), todo, rem, dyn, []any{subst})
		} else {
			return xaGtypQuoteJoinElem(
				acc,
				hasany,
				hds,
				hn,
				todo,
				rem,
				val,
				dyn,
				func() any { if alTruthy(wasHet) { return []any{"__het__", hasany, dyn} }; return xaGtypQuoteJoin1(acc, hasany, d2, dyn) }(),
			)
		}
	}
}

// Slow path of xa-gtyp-quote-cont-elem: folds the join result `jr` of one element into the distinct-type tracking
// and finishes the list type or evaluates the next element.
func xaGtypQuoteJoinElem(acc any, hasany any, hds any, hn any, todo any, rem any, val any, dyn any, jr any) any {
	wasHet := alEqual(acc, "__het__")
	nacc := nth(0, jr)
	nhasany := nth(1, jr)
	dyn1 := nth(2, jr)
	hr := func() any {
		if alEqual(nacc, "__het__") {
			h0 := func() any {
				if (alTruthy(wasHet) ||
					alEq(hds, alSym("bad")) ||
					alTruthy(xaGtypQuoteCloseHds(hds, alHead(dyn1)))) {
					return hds
				} else {
					return alSym("bad")
				}
			}()
			return xaGtypQuoteAddHds(val, alHead(dyn1), h0, hn)
		} else if alEq(hds, alSym("bad")) {
			return alCons(alSym("bad"), hn)
		} else {
			return xaGtypQuoteAddHdsRaw(val, alHead(dyn1), hds, hn)
		}
	}()
	nhds := alHead(hr)
	nhn := alTail(hr)
	if (alEqual(nacc, "__het__") && alEq(nhds, alSym("bad"))) {
		return xaGtypQuoteCont([]any{"h", "list"}, rem, dyn1)
	} else if (todo == nil) {
		if alEqual(nacc, "__het__") {
			return xaGtypQuoteCont([]any{"h", "list", reverse(nhds)}, rem, dyn1)
		} else if alEqual(nacc, "__err__") {
			gid := alTail(dyn1)
			return xaGtypQuoteCont(
				[]any{"g", "list", []any{[]any{"uv", gid}}},
				rem,
				alCons(alHead(dyn1), (gid + 1)),
			)
		} else if (alTruthy(nhasany) || (nacc == nil)) {
			return xaGtypQuoteCont("list", rem, dyn1)
		} else {
			return xaGtypQuoteCont([]any{"g", "list", []any{nacc}}, rem, dyn1)
		}
	} else {
		return xaGtypQuoteEval(
			alHead(todo),
			alCons([]any{3, nacc, nhasany, nhds, nhn, alTail(todo), nil}, rem),
			dyn1,
		)
	}
}

// Continuation step for `xa-gtyp-quote-eval` joining quoted list/vector elements and assembling pair types.
func xaGtypQuoteCont(val any, kstk any, dyn any) any {
	if (kstk == nil) {
		return alCons(val, dyn)
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 3) {
			return xaGtypQuoteContElem(fr, rem, val, dyn)
		} else if alEqual(kind, 0) {
			ctor := nth(1, fr)
			ndone := alCons(val, nth(2, fr))
			todo := nth(3, fr)
			if (todo == nil) {
				elems := reverse(ndone)
				jr := xaGtypJoinList(elems, dyn, nil)
				jt := alHead(jr)
				dyn1 := alTail(jr)
				if alEqual(jt, "__het__") {
					return xaGtypQuoteCont(
						func() any { if alEqual(ctor, "vec") { return []any{"h", ctor, elems} }; return xaGtypMkHetList(elems, alHead(dyn1)) }(),
						rem,
						dyn1,
					)
				} else if alEqual(jt, "__err__") {
					gid := alTail(dyn1)
					return xaGtypQuoteCont(
						func() any { if alEqual(ctor, "vec") { return []any{"g", ctor, []any{[]any{"uv", gid}}, elems} }; return []any{"g", ctor, []any{[]any{"uv", gid}}} }(),
						rem,
						alCons(alHead(dyn1), (gid + 1)),
					)
				} else if (jt == nil) {
					return xaGtypQuoteCont(
						func() any { if alEqual(ctor, "vec") { return []any{"g", ctor, []any{nil}, elems} }; return ctor }(),
						rem,
						dyn1,
					)
				} else {
					return xaGtypQuoteCont(
						func() any { if alEqual(ctor, "vec") { return []any{"g", ctor, []any{jt}, elems} }; return []any{"g", ctor, []any{jt}} }(),
						rem,
						dyn1,
					)
				}
			} else {
				return xaGtypQuoteEval(alHead(todo), alCons([]any{0, ctor, ndone, alTail(todo)}, rem), dyn)
			}
		} else if alEqual(kind, 1) {
			return xaGtypQuoteEval(nth(1, fr), alCons([]any{2, val}, rem), dyn)
		} else {
			return xaGtypQuoteCont([]any{"g", "pair", []any{nth(1, fr), val}}, rem, dyn)
		}
	}
}

// Predicate returning `t` when every element in a raw parameter type list is `nil` (unannotated).
func xaGtypAllNilP(xs any) any {
	if (xs == nil) {
		return true
	} else if (!(alHead(xs) == nil)) {
		return nil
	} else {
		return xaGtypAllNilP(alTail(xs))
	}
}

// Tests whether a recorded `" ?gfn:"` raw signature has no declared parameter or return type annotations.
func xaGtypRawsigUntypedP(ghit any) any {
	return alOr(
		(ghit == nil),
		func() any {
			return alAnd((alTail(ghit) == nil), func() any { return xaGtypAllNilP(alHead(ghit)) })
		},
	)
}

// Erases a freshly allocated unification variable `("uv" gid)` to `nil` (`any`) when it remained unconstrained.
func xaGtypOwnUvOrNil(rt any, gid any) any {
	if (pairp(rt) && alEqual(alHead(rt), "uv") && alEqual(nth(1, rt), gid)) {
		return nil
	} else {
		return rt
	}
}

// Unifies each `append` argument against `("g" "list" (elem-uv))`, returning `(nil . dyn)` on element mismatch
// or heterogeneous list input.
func xaGtypEvalAppendLoop(xs any, elemUv any, dyn any) any {
	if (xs == nil) {
		return alCons(true, dyn)
	} else {
		a0 := alHead(xs)
		d0 := xaGtypDeref(a0, alHead(dyn))
		if (pairp(d0) && alEqual(alHead(d0), "h")) {
			return alCons(nil, dyn)
		} else {
			ur := xaGtypCompatOne(a0, []any{"g", "list", []any{elemUv}}, dyn)
			if alTruthy(alHead(ur)) {
				return xaGtypEvalAppendLoop(alTail(xs), elemUv, alTail(ur))
			} else {
				return alCons(nil, dyn)
			}
		}
	}
}

// Infers the result type of `(append ...)`, returning `("g" "list" (T))` when homogeneous, `"list"` if
// unconstrained, or an element-less `("h" "list")` when operand element types conflict, which owes the union of the
// operands' obligations (`xa-gtyp-append-obl`). Under `--strict-types` (`strict-p`), typed `(pid M)` protocols and
// rigid type parameters survive recursively across operands regardless of order.
func xaGtypEvalAppend(arg_vals any, dyn any, strictP any) any {
	if (arg_vals == nil) {
		return alCons(nil, dyn)
	} else {
		se := func() any { if alTruthy(strictP) { return xaGtypAppendStrictElems(arg_vals, alHead(dyn), nil, nil) }; return nil }()
		if (pairp(se) && pairp(alHead(se))) {
			elems := alHead(se)
			jr := xaGtypJoinList(elems, dyn, true)
			jt := alHead(jr)
			dyn1 := alTail(jr)
			if alEqual(jt, "__het__") {
				uj := xaGtypAppendJoinStrict(alTail(elems), alHead(elems), dyn)
				if ((alHead(uj) == nil) || alTruthy(xaGtypJaP(alHead(uj)))) {
					closed := xaGtypMkOr(xaGtypResolveList(elems, alHead(alTail(uj)), nil))
					return alCons(xaGtypAppendKeepNeg([]any{"g", "list", []any{closed}}, arg_vals, alHead(alTail(uj))), alTail(uj))
				} else {
					return alCons(xaGtypAppendKeepNeg([]any{"g", "list", []any{alHead(uj)}}, arg_vals, alHead(alTail(uj))), alTail(uj))
				}
			} else if (jt == nil) {
				return alCons(xaGtypAppendKeepNeg("list", arg_vals, alHead(dyn1)), dyn1)
			} else {
				return alCons(xaGtypAppendKeepNeg([]any{"g", "list", []any{jt}}, arg_vals, alHead(dyn1)), dyn1)
			}
		} else {
			gid := alTail(dyn)
			uv := []any{"uv", gid}
			dyn1 := alCons(alHead(dyn), (gid + 1))
			res := xaGtypEvalAppendLoop(arg_vals, uv, dyn1)
			if (alHead(res) == nil) {
				return alCons(xaGtypMkH("list", nil, xaGtypAppendObl(arg_vals, alHead(dyn), nil)), dyn)
			} else {
				dyn2 := alTail(res)
				rt := xaGtypResolveEval(uv, alHead(dyn2), nil)
				return alCons(xaGtypAppendKeepNeg(
					func() any { if ((rt == nil) || (xaGtypOwnUvOrNil(rt, gid) == nil)) { return "list" }; return []any{"g", "list", []any{rt}} }(),
					arg_vals,
					alHead(dyn2),
				), dyn2)
			}
		}
	}
}

// `append` result `r` kept as an element-less list owing the operands' obligations (`xa-gtyp-append-obl`) when an
// operand owes one that `r` no longer does (an `any` element slot or a bare `list` absorbed it).
func xaGtypAppendKeepNeg(r any, ts any, subst any) any {
	if alTruthy(xaGtypEffClaimNegP(r, subst)) {
		return r
	} else {
		obl := xaGtypAppendObl(ts, subst, nil)
		if (obl == nil) {
			return r
		} else {
			return xaGtypMkH("list", nil, obl)
		}
	}
}

// Union of the obligations the `append` operands `ts` owe: a heterogeneous operand's own (`xa-gtyp-het-own-obl`), the
// element type of an obligated `(list E)`, or any other obligated operand type itself.
func xaGtypAppendObl(ts any, subst any, acc any) any {
	if (ts == nil) {
		return acc
	} else {
		d := xaGtypDeref(alHead(ts), subst)
		return xaGtypAppendObl(
			alTail(ts),
			subst,
			func() any {
				if (pairp(d) && alEqual(alHead(d), "h")) {
					return xaGtypHetOblUnion(acc, xaGtypHetOwnObl(d, subst))
				} else if (xaGtypEffClaimNegP(d, subst) == nil) {
					return acc
				} else if (pairp(d) &&
					alEqual(alHead(d), "g") &&
					alEqual(nth(1, d), "list") &&
					alEqual(xaListLen(nth(2, d)), 1)) {
					return xaGtypHetOblUnion(acc, []any{xaGtypResolveEval(alHead(nth(2, d)), subst, nil)})
				} else {
					return xaGtypHetOblUnion(acc, []any{xaGtypResolveEval(d, subst, nil)})
				}
			}(),
		)
	}
}

func xaGtypNonPairLoop(stk any) any {
	if (stk == nil) {
		return true
	} else {
		t0 := alHead(stk)
		rem := alTail(stk)
		if ((t0 == nil) ||
			alEqual(t0, "__err__") ||
			alEqual(t0, "nil") ||
			alEqual(t0, "pair") ||
			alEqual(t0, "list")) {
			return nil
		} else if (pairp(t0) && alEqual(alHead(t0), "uv")) {
			return nil
		} else if (pairp(t0) && alEqual(alHead(t0), "tp")) {
			if (alEqual(xaGtypTpRefKind(t0), "pair") || alEqual(xaGtypTpRefKind(t0), "nil")) {
				return nil
			} else {
				return xaGtypNonPairLoop(rem)
			}
		} else if (pairp(t0) && alEqual(alHead(t0), "?") && pairp(alTail(t0))) {
			return xaGtypNonPairLoop(alCons(nth(1, t0), rem))
		} else if (pairp(t0) && alEqual(alHead(t0), "h")) {
			if (alEqual(nth(1, t0), "list") || alEqual(nth(1, t0), "pair")) {
				return nil
			} else {
				return xaGtypNonPairLoop(rem)
			}
		} else if (pairp(t0) && alEqual(alHead(t0), "g")) {
			if (alEqual(nth(1, t0), "list") || alEqual(nth(1, t0), "pair")) {
				return nil
			} else {
				return xaGtypNonPairLoop(rem)
			}
		} else if (pairp(t0) && alEqual(alHead(t0), "u")) {
			return xaGtypNonPairLoop(alCons(nth(1, t0), alCons(nth(2, t0), rem)))
		} else if alTruthy(xaGtypOrP(t0)) {
			if alTruthy(xaGtypNonPairAnyP(nth(1, t0))) {
				return true
			} else {
				return xaGtypNonPairLoop(rem)
			}
		} else {
			return xaGtypNonPairLoop(rem)
		}
	}
}

// Tests whether any member of a closed union is statically known not to be a pair or list, so an
// un-narrowed union never reaches `car` / `cdr`.
func xaGtypNonPairAnyP(ms any) any {
	if (ms == nil) {
		return nil
	} else if alTruthy(xaGtypNonPairP(alHead(ms))) {
		return true
	} else {
		return xaGtypNonPairAnyP(alTail(ms))
	}
}

// Tests whether a dereferenced generic type term is statically known not to be a pair or list.
func xaGtypNonPairP(t0 any) any {
	return xaGtypNonPairLoop([]any{t0})
}

// Unwraps outer `("?" ...)` nullable wrappers through `subst`, returning `(inner . was-opt-p)`.
func xaGtypUnwrapOptLoop(t0 any, subst any, optp any) any {
	d := xaGtypDeref(t0, subst)
	if (pairp(d) && alEqual(alHead(d), "?") && pairp(alTail(d))) {
		return xaGtypUnwrapOptLoop(nth(1, d), subst, true)
	} else {
		return alCons(d, optp)
	}
}

// Wraps a `car`/`cdr`/`cadr`/`cddr` element type with `nil` when its pair/list receiver was nullable (`optp`).
func xaGtypOptRes(res any, optp any, subst any) any {
	if alTruthy(optp) {
		return xaGtypJoinNilWith(xaGtypDerefRaw(res, subst), true)
	} else {
		return res
	}
}

// Tail-recursive explicit-stack helper testing whether any branch of a union/type term is statically non-numeric.
func xaGtypNonNumLoop(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		t0 := alHead(stk)
		rem := alTail(stk)
		if ((t0 == nil) ||
			alEqual(t0, "__err__") ||
			alEqual(t0, "i64") ||
			alEqual(t0, "i64b") ||
			alEqual(t0, "f64") ||
			alEqual(t0, "int") ||
			alEqual(t0, "num") ||
			alTruthy(xaGtypNumBaseP(xaGtypTpRefKind(t0)))) {
			return xaGtypNonNumLoop(rem)
		} else if (pairp(t0) && alEqual(alHead(t0), "uv")) {
			return xaGtypNonNumLoop(rem)
		} else if (pairp(t0) && alEqual(alHead(t0), "u")) {
			return xaGtypNonNumLoop(alCons(nth(1, t0), alCons(nth(2, t0), rem)))
		} else if alTruthy(xaGtypOrP(t0)) {
			if alTruthy(xaGtypNonNumAllP(nth(1, t0))) {
				return true
			} else {
				return xaGtypNonNumLoop(rem)
			}
		} else {
			return true
		}
	}
}

// Tests whether any member of a closed union is statically known to be non-numeric, so an un-narrowed
// union never reaches an arithmetic builtin.
func xaGtypNonNumAllP(ms any) any {
	if (ms == nil) {
		return nil
	} else if alTruthy(xaGtypNonNumP(alHead(ms))) {
		return true
	} else {
		return xaGtypNonNumAllP(alTail(ms))
	}
}

// Tests whether a dereferenced generic type term is statically known to be non-numeric.
func xaGtypNonNumP(t0 any) any {
	return xaGtypNonNumLoop([]any{t0})
}

// Rejects any known non-numeric argument (including rigid `"tp"` vars) to `+`/`-`/`*`/`/`/`<`/`<=`/`>`/`>=`.
func xaGtypChkNumArgs(hn any, args any, state any, dyn any) any {
	if (args == nil) {
		return dyn
	} else {
		t0 := xaGtypDeref(alHead(args), alHead(dyn))
		if alTruthy(xaGtypNonNumP(t0)) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" expected numeric, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))))
		} else {
			return xaGtypChkNumArgs(hn, alTail(args), state, dyn)
		}
	}
}

// Least upper bound of two numeric scalar result types; `i64` and `f64` keep their legacy `f64` join (f64
// wins on `+`/`-`/`*`/`/`), while any `int`/`num` operand mixed with `f64` widens to the exact-or-float `num`.
func xaGtypNumResJoin(a any, b any) any {
	if alEqual(a, b) {
		return a
	} else if alTruthy(xaGtypNumWidenOkP(a, b)) {
		return b
	} else if alTruthy(xaGtypNumWidenOkP(b, a)) {
		return a
	} else if ((alEqual(a, "i64") && alEqual(b, "f64")) || (alEqual(a, "f64") && alEqual(b, "i64"))) {
		return "f64"
	} else {
		return "num"
	}
}

// Infers the numeric result type by folding `xa-gtyp-num-res-join` over the argument types, starting from the
// carried accumulator (`"i64"` for an empty argument list); any non-numeric argument makes the result gradual.
func xaGtypNumResType(args any, subst any, acc any) any {
	if (args == nil) {
		return acc
	} else {
		t0 := xaGtypDeref(alHead(args), subst)
		b0 := func() any { if alTruthy(xaGtypNumBaseP(t0)) { return t0 }; return xaGtypTpRefKind(t0) }()
		if alTruthy(xaGtypNumBaseP(b0)) {
			return xaGtypNumResType(alTail(args), subst, xaGtypNumResJoin(acc, b0))
		} else {
			return nil
		}
	}
}

// Identifies stdlib helpers with built-in polymorphic signatures, avoiding unrelated name comparisons.
func xaGtypStdPolyP(hn any) any {
	if (alLen(hn) < 5) {
		return nil
	} else {
		__xar_case_k := alAt(hn, 0)
		switch __xar_case_k {
		case 112:
			return xaStrIn(
				hn,
				"pvec-empty",
				"pvecp",
				"pvec-len",
				"pvec-ref",
				"pvec-set",
				"pvec-push",
				"pvec-get-or",
			)
		case 109:
			return alEqual(hn, "map-get-or")
		case 103:
			return alEqual(hn, "get-or")
		case 118:
			return alEqual(hn, "vec-get-or")
		case 108:
			return alEqual(hn, "list-head-or")
		case 116:
			return alEqual(hn, "try-parse-lisp")
		default:
			return nil
		}
	}
}

// Helper for `*-get-or` / `list-head-or`: checks whether container `t0` had a concrete element type (or was an
// empty literal `nil` / fresh-uv container) vs a gradual `any`/bare/container-of-`any` whose return stays `any`.
func xaGtypGetorElemAnyP(t0 any, uv any, subst0 any, subst1 any) any {
	d1 := xaGtypDeref(uv, subst1)
	return (pairp(d1) &&
		alEqual(alHead(d1), "uv") &&
		alEqual(nth(1, d1), nth(1, uv)) &&
		(!(alEqual(t0, "nil"))) &&
		(!(pairp(t0) &&
			alEqual(alHead(t0), "g") &&
			pairp(nth(2, t0)) &&
			alTruthy(func() any {
				e0 := xaGtypDeref(alHead(nth(2, t0)), subst0)
				return (pairp(e0) && alEqual(alHead(e0), "uv"))
			}()))))
}

// Checks the fallback argument of `*-get-or` / `list-head-or` against container element type `ev`:
// a `nil` fallback yields nullable `(? ev)` (via `xa-gtyp-join-nil-with`), while any other fallback
// must unify with `ev` (preserving type-mismatch diagnostics), and the result keeps `ev` with its bottom slots
// filled from the fallback (`xa-gtyp-bot-keep`), which the call returns when the element is missing.
func xaGtypChkGetorDef(hn any, tdef any, ev any, ownGid any, state any, dyn any) any {
	ddef := xaGtypDeref(tdef, alHead(dyn))
	dev := func() any { if (ev == nil) { return nil }; return xaGtypDeref(ev, alHead(dyn)) }()
	if (alEqual(ddef, "nil") && (!(dev == nil)) && (!(pairp(dev) && alEqual(alHead(dev), "uv")))) {
		return alCons(xaGtypJoinNilWith(xaGtypResolveEval(dev, alHead(dyn), nil), true), dyn)
	} else if ((!(ev == nil)) && alTruthy(xaGtypJaWashP(tdef, ev, alHead(dyn)))) {
		jr := xaGtypJoin2Strict(ev, tdef, dyn, true)
		rt := alHead(jr)
		return alCons(func() any { if (ownGid == nil) { return rt }; return xaGtypOwnUvOrNil(rt, ownGid) }(), alTail(jr))
	} else {
		dyn2 := xaGtypChkArgPairs(hn, []any{tdef}, []any{xaGtypBotExp(tdef, ev, alHead(dyn))}, state, dyn)
		rt0 := func() any { if (ev == nil) { return nil }; return xaGtypBotKeep(tdef, ev, alHead(dyn2)) }()
		mr := func() any { if (rt0 == nil) { return alCons(nil, dyn2) }; return xaGtypStrictPidMerge2(tdef, rt0, rt0, dyn2, alVecRef(state, 10)) }()
		rt := alHead(mr)
		return alCons(func() any { if (ownGid == nil) { return rt }; return xaGtypOwnUvOrNil(rt, ownGid) }(), alTail(mr))
	}
}

// Types an in-bounds constant-index tuple `vec-get-or` as the exact slot type `tk`: the exact-length tuple guard means
// the default is never returned, but a non-`nil` default must still be compatible with `tk` (else a type error).
func xaGtypTupleGetorSlot(hn any, tdef any, tk any, state any, dyn any) any {
	if alEqual(xaGtypDeref(tdef, alHead(dyn)), "nil") {
		return alCons(xaGtypResolveEval(tk, alHead(dyn), nil), dyn)
	} else {
		dyn2 := xaGtypChkArgPairs(hn, []any{tdef}, []any{tk}, state, dyn)
		return alCons(xaGtypResolveEval(tk, alHead(dyn2), nil), dyn2)
	}
}

// Polymorphic type inference and checking for embedded stdlib container helpers (`pvec-*`, `*-get-or`,
// `list-head-or`, `try-parse-lisp`) when not shadowed by user code. An element read as `any` from a container owing a
// negative effect obligation (a refined type parameter a generic re-check marks) is refused (`xa-gtyp-vecref-neg-chk`).
func xaGtypEvalStdPoly(hn any, argc any, args_orig any, arg_vals any, state any, dyn any) any {
	if (alEqual(hn, "pvec-empty") && alEqual(argc, 0)) {
		gid := alTail(dyn)
		return alCons([]any{"g", "pvec", []any{[]any{"uv", gid}}}, alCons(alHead(dyn), (gid + 1)))
	} else if (alEqual(hn, "pvecp") && alEqual(argc, 1)) {
		return alCons("bool", dyn)
	} else if (alEqual(hn, "pvec-len") && alEqual(argc, 1)) {
		gid := alTail(dyn)
		uv := []any{"uv", gid}
		__th_1 := alCons(alHead(dyn), (gid + 1))
		__th_2 := xaGtypChkArgPairs(hn, arg_vals, []any{[]any{"g", "pvec", []any{uv}}}, state, __th_1)
		return alCons("i64", __th_2)
	} else if (alEqual(hn, "pvec-push") && alEqual(argc, 2)) {
		t0 := xaGtypDeref(nth(0, arg_vals), alHead(dyn))
		if alEqual(xaGtypTpRefKind(t0), "pvec") {
			return alCons(xaGtypTpDerived(t0, "#p", "pvec"), dyn)
		} else {
			gid := alTail(dyn)
			uv := []any{"uv", gid}
			pexp := []any{"g", "pvec", []any{uv}}
			dyn1 := alCons(alHead(dyn), (gid + 1))
			dyn2 := xaGtypChkArgPairs(hn, arg_vals, []any{pexp, uv}, state, dyn1)
			rt := xaGtypResolveEval(uv, alHead(dyn2), nil)
			mr := xaGtypStrictPidMerge2(rt, nth(1, arg_vals), rt, dyn2, alVecRef(state, 10))
			return alCons([]any{"g", "pvec", []any{alHead(mr)}}, alTail(mr))
		}
	} else if (alEqual(hn, "pvec-ref") && alEqual(argc, 2)) {
		gid := alTail(dyn)
		uv := []any{"uv", gid}
		pexp := []any{"g", "pvec", []any{uv}}
		dyn1 := alCons(alHead(dyn), (gid + 1))
		dyn2 := xaGtypChkArgPairs(hn, arg_vals, []any{pexp, "i64"}, state, dyn1)
		rt := xaGtypResolveEval(uv, alHead(dyn2), nil)
		return xaGtypVecrefNegChk(
			hn,
			xaGtypDeref(nth(0, arg_vals), alHead(dyn)),
			nil,
			state,
			alCons(xaGtypOwnUvOrNil(rt, gid), dyn2),
		)
	} else if (alEqual(hn, "pvec-set") && alEqual(argc, 3)) {
		t0 := xaGtypDeref(nth(0, arg_vals), alHead(dyn))
		if alEqual(xaGtypTpRefKind(t0), "pvec") {
			dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
			return alCons(xaGtypTpDerived(t0, "#p", "pvec"), dyn1)
		} else {
			gid := alTail(dyn)
			uv := []any{"uv", gid}
			pexp := []any{"g", "pvec", []any{uv}}
			dyn1 := alCons(alHead(dyn), (gid + 1))
			dyn2 := xaGtypChkArgPairs(hn, arg_vals, []any{pexp, "i64", uv}, state, dyn1)
			rt := xaGtypResolveEval(uv, alHead(dyn2), nil)
			mr := xaGtypStrictPidMerge2(rt, nth(2, arg_vals), rt, dyn2, alVecRef(state, 10))
			return alCons([]any{"g", "pvec", []any{alHead(mr)}}, alTail(mr))
		}
	} else if ((alEqual(hn, "map-get-or") || alEqual(hn, "get-or")) && alEqual(argc, 3)) {
		tm := xaGtypDeref(nth(0, arg_vals), alHead(dyn))
		if alEqual(xaGtypTpRefKind(tm), "map") {
			if alTruthy(alVecRef(state, 10)) {
				ev := xaGtypTpElem(tm, "#v")
				tdef := xaGtypDeref(nth(2, arg_vals), alHead(dyn))
				if alEqual(tdef, "nil") {
					return alCons(xaGtypJoinNilWith(ev, true), dyn)
				} else {
					return xaGtypJoin2Strict(ev, tdef, dyn, true)
				}
			} else {
				_k := xaGtypNegKeptChk(hn, []any{nth(2, arg_vals)}, nil, state, alHead(dyn))
				return xaGtypVecrefNegChk(hn, tm, nil, state, alCons(nil, dyn))
			}
		} else if (pairp(tm) &&
			(alEqual(alHead(tm), "m") || alEqual(alHead(tm), "g")) &&
			alEqual(nth(1, tm), "map") &&
			alEqual(xaListLen(nth(2, tm)), 2)) {
			mk0 := xaGtypDeref(nth(0, nth(2, tm)), alHead(dyn))
			mv0 := xaGtypDeref(nth(1, nth(2, tm)), alHead(dyn))
			ek := func() any { if alEqual(mk0, "__het__") { return nil }; return mk0 }()
			ev := func() any { if alEqual(mv0, "__het__") { return nil }; return mv0 }()
			dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{ek}, state, dyn)
			return xaGtypChkGetorDef(hn, nth(2, arg_vals), ev, nil, state, dyn1)
		} else {
			gid := alTail(dyn)
			uk := []any{"uv", gid}
			uv := []any{"uv", (gid + 1)}
			mexp := []any{"g", "map", []any{uk, uv}}
			dyn1 := alCons(alHead(dyn), (gid + 2))
			dyn1a := xaGtypChkArgPairs(hn, []any{nth(0, arg_vals), nth(1, arg_vals)}, []any{mexp, uk}, state, dyn1)
			return xaGtypVecrefNegChk(
				hn,
				tm,
				nil,
				state,
				func() any {
					if alTruthy(xaGtypGetorElemAnyP(tm, uv, alHead(dyn), alHead(dyn1a))) {
						_k := xaGtypNegKeptChk(hn, []any{nth(2, arg_vals)}, nil, state, alHead(dyn1a))
						return alCons(nil, dyn1a)
					} else {
						return xaGtypChkGetorDef(hn, nth(2, arg_vals), uv, (gid + 1), state, dyn1a)
					}
				}(),
			)
		}
	} else if (alEqual(hn, "vec-get-or") && alEqual(argc, 3)) {
		t0 := xaGtypDeref(nth(0, arg_vals), alHead(dyn))
		if (pairp(t0) && alEqual(alHead(t0), "g") && alEqual(nth(1, t0), "tuple")) {
			dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
			ts := nth(2, t0)
			n := xaListLen(ts)
			idx := nth(1, args_orig)
			tdef := nth(2, arg_vals)
			if (numberp(idx) && (!f64p(idx))) {
				ridx := func() any { if (idx < 0) { return (n + idx) }; return idx }()
				if ((ridx < 0) || (ridx >= n)) {
					return alCons(xaGtypResolveEval(tdef, alHead(dyn1), nil), dyn1)
				} else {
					return xaGtypTupleGetorSlot(hn, tdef, nth(ridx, ts), state, dyn1)
				}
			} else {
				return xaGtypTupleGetorDyn(hn, t0, ts, tdef, state, dyn1)
			}
		} else {
			gid := alTail(dyn)
			uv := []any{"uv", gid}
			vexp := []any{"g", "vec", []any{uv}}
			dyn1 := alCons(alHead(dyn), (gid + 1))
			dyn1a := xaGtypChkArgPairs(
				hn,
				[]any{nth(0, arg_vals), nth(1, arg_vals)},
				[]any{vexp, "i64"},
				state,
				dyn1,
			)
			return xaGtypVecrefNegChk(
				hn,
				t0,
				nil,
				state,
				func() any {
					if alTruthy(xaGtypGetorElemAnyP(t0, uv, alHead(dyn), alHead(dyn1a))) {
						_k := xaGtypNegKeptChk(hn, []any{nth(2, arg_vals)}, nil, state, alHead(dyn1a))
						return alCons(nil, dyn1a)
					} else {
						return xaGtypChkGetorDef(hn, nth(2, arg_vals), uv, gid, state, dyn1a)
					}
				}(),
			)
		}
	} else if (alEqual(hn, "pvec-get-or") && alEqual(argc, 3)) {
		t0 := xaGtypDeref(nth(0, arg_vals), alHead(dyn))
		gid := alTail(dyn)
		uv := []any{"uv", gid}
		pexp := []any{"g", "pvec", []any{uv}}
		dyn1 := alCons(alHead(dyn), (gid + 1))
		dyn1a := xaGtypChkArgPairs(
			hn,
			[]any{nth(0, arg_vals), nth(1, arg_vals)},
			[]any{pexp, "i64"},
			state,
			dyn1,
		)
		return xaGtypVecrefNegChk(
			hn,
			t0,
			nil,
			state,
			func() any {
				if alTruthy(xaGtypGetorElemAnyP(t0, uv, alHead(dyn), alHead(dyn1a))) {
					_k := xaGtypNegKeptChk(hn, []any{nth(2, arg_vals)}, nil, state, alHead(dyn1a))
					return alCons(nil, dyn1a)
				} else {
					return xaGtypChkGetorDef(hn, nth(2, arg_vals), uv, gid, state, dyn1a)
				}
			}(),
		)
	} else if (alEqual(hn, "list-head-or") && alEqual(argc, 2)) {
		t0 := xaGtypDeref(nth(0, arg_vals), alHead(dyn))
		if (pairp(t0) &&
			alEqual(alHead(t0), "g") &&
			alEqual(nth(1, t0), "pair") &&
			alEqual(xaListLen(nth(2, t0)), 2)) {
			return xaGtypChkGetorDef(hn, nth(1, arg_vals), nth(0, nth(2, t0)), nil, state, dyn)
		} else {
			gid := alTail(dyn)
			uv := []any{"uv", gid}
			lexp := []any{"g", "list", []any{uv}}
			dyn1 := alCons(alHead(dyn), (gid + 1))
			dyn1a := xaGtypChkArgPairs(hn, []any{nth(0, arg_vals)}, []any{lexp}, state, dyn1)
			return xaGtypVecrefNegChk(
				hn,
				t0,
				nil,
				state,
				func() any {
					if alTruthy(xaGtypGetorElemAnyP(t0, uv, alHead(dyn), alHead(dyn1a))) {
						_k := xaGtypNegKeptChk(hn, []any{nth(1, arg_vals)}, nil, state, alHead(dyn1a))
						return alCons(nil, dyn1a)
					} else {
						return xaGtypChkGetorDef(hn, nth(1, arg_vals), uv, gid, state, dyn1a)
					}
				}(),
			)
		}
	} else if (alEqual(hn, "try-parse-lisp") && alEqual(argc, 1)) {
		dyn1 := xaGtypChkArgPairs(hn, arg_vals, []any{"str"}, state, dyn)
		return alCons("vec", dyn1)
	} else {
		return alCons(nil, dyn)
	}
}

// Tests whether an AST expression is a literal empty list (`nil`, `'()`, or `(list)`).
func xaGtypLitNilP(e any) any {
	return ((e == nil) ||
		(pairp(e) && alEqual(alHead(e), alSym("quote")) && pairp(alTail(e)) && (nth(1, e) == nil)) ||
		(pairp(e) && alEqual(alHead(e), alSym("list")) && (alTail(e) == nil)))
}

// Tests whether every member of a closed union is a pid (bare or typed), so `send` / `monitor` accept it.
func xaGtypAllPidP(ms any) any {
	if (ms == nil) {
		return true
	} else if (alEqual(alHead(ms), "pid") ||
		(pairp(alHead(ms)) && alEqual(alHead(alHead(ms)), "g") && alEqual(nth(1, alHead(ms)), "pid"))) {
		return xaGtypAllPidP(alTail(ms))
	} else {
		return nil
	}
}

// Checks a sent message against the message type of every typed pid member of a union target.
func xaGtypSendOrMsg(ms any, msg any, state any, dyn any) any {
	if (ms == nil) {
		return dyn
	} else if (pairp(alHead(ms)) &&
		alEqual(alHead(alHead(ms)), "g") &&
		alEqual(nth(1, alHead(ms)), "pid") &&
		alEqual(xaListLen(nth(2, alHead(ms))), 1)) {
		return xaGtypSendOrMsg(
			alTail(ms),
			msg,
			state,
			xaGtypChkArgPairs("send", []any{msg}, []any{alHead(nth(2, alHead(ms)))}, state, dyn),
		)
	} else {
		return xaGtypSendOrMsg(alTail(ms), msg, state, dyn)
	}
}

