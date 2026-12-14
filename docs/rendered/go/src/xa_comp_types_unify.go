// [Alien pure view (go) | 172 fns, 0 structs | 0 effectful]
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

// Sub-effecting check: returns `t` when actual effect `eff1` is permitted by expected effect `eff2`
// (an unconstrained `nil` actual effect cannot satisfy an explicit monomorphic effect bound).
func xaGtypEffSubP(eff1 any, eff2 any) any {
	if (eff2 == nil) {
		return true
	} else if alTruthy(xaGtypEvarsHasEuvP(nth(2, eff2))) {
		return true
	} else if (eff1 == nil) {
		return nil
	} else {
		return alAnd(
			alEqual((nth(1, eff1) & nth(1, eff2)), nth(1, eff1)),
			func() any {
				return xaGtypEvarsSubsetP(nth(2, eff1), nth(2, eff2))
			},
		)
	}
}

// True when an effect record pins a DEFINITE effect (a capability set, `!pure` or a rigid effect variable) rather
// than `!dyn`, which already admits every effect, or an instantiated call-site placeholder still to be bound.
func xaGtypEffDefiniteP(ef any) any {
	return (pairp(ef) &&
		alEqual(alHead(ef), "eff") &&
		alEqual((nth(1, ef) & 256), 0) &&
		(xaGtypEvarsHasEuvP(nth(2, ef)) == nil))
}

// True when type `t0` (bound unification variables followed through `subst`) makes a definite effect claim in a
// POSITIVE position: a nominal effect argument (`(Router !pure)`) or a function type's effect (`(fn (i64) i64 !e)`)
// that is `xa-gtyp-eff-definite-p`, wherever the holder reads a value of the type (the type itself, a function's
// effect and result, a container's elements) or receives one back through a callback (a parameter of a parameter).
// A user nominal whose declared fields make such a claim (`xa-gtyp-nom-claim-p`) and a type parameter a generic
// re-check marks (`xa-gtyp-tp-marked-p`, or `xa-gtyp-tp-nmarked-p` in the negative reading) claim too. A function's own parameters are negative: they only constrain
// what the holder passes in. Effects are erased at runtime, so no value of unknown type may be cast to such a type:
// a `(Router !pure)` forged from `any` would let an effect-tracked call through it run its real effect uncharged.
func xaGtypEffClaimP(stk any, subst any, n any) any {
	return xaGtypEffClaimPolP(xaGtypClaimPushPol(stk, true, nil), subst, n)
}

// Pushes each type of `xs` onto worklist `rem` as a `(type . positive-p)` item of polarity `pol`.
func xaGtypClaimPushPol(xs any, pol any, rem any) any {
	if (pairp(xs) == nil) {
		return rem
	} else {
		return xaGtypClaimPushPol(alTail(xs), pol, alCons(alCons(alHead(xs), pol), rem))
	}
}

// Pushes each type argument of a `("g"/"m" name args)` term onto `xa-gtyp-eff-claim-pol-p`'s worklist using
// that parameter's computed variance (`'strict` pushes both polarities, `'contra` flips `pos`).
func xaGtypClaimPushG(name any, args any, pos any, idx any, subst any, rem any) any {
	if (pairp(args) == nil) {
		return rem
	} else {
		m := xaGtypInvModeAt(name, xaGtypInvMode(name), idx, subst)
		a := alHead(args)
		rem1 := func() any {
			if alEq(m, alSym("strict")) {
				return alCons(alCons(a, true), alCons(alCons(a, nil), rem))
			} else if alEq(m, alSym("contra")) {
				return alCons(alCons(a, (!alTruthy(pos))), rem)
			} else {
				return alCons(alCons(a, pos), rem)
			}
		}()
		return xaGtypClaimPushG(name, alTail(args), pos, (idx + 1), subst, rem1)
	}
}

// Worker of `xa-gtyp-eff-claim-p` over `(type . positive-p)` items; a function type's parameters flip polarity,
// parameterized containers/nominals apply each argument position's computed variance (`xa-gtyp-claim-push-g`), and a
// user nominal claims through the table of its item's polarity (`xa-gtyp-nom-pol-claim-p`).
func xaGtypEffClaimPolP(stk any, subst any, n any) any {
	if (stk == nil) {
		return nil
	} else {
		it := alHead(stk)
		t0 := xaGtypDeref(alHead(it), subst)
		pos := alTail(it)
		rem := alTail(stk)
		if (n > (4 * xaGtypSizeLim())) {
			return true
		} else if (pairp(t0) == nil) {
			if (stringp(t0) && alTruthy(xaGtypNomPolClaimP(t0, pos, subst))) {
				return true
			} else {
				return xaGtypEffClaimPolP(rem, subst, (n + 1))
			}
		} else if alEqual(alHead(t0), "eff") {
			if (alTruthy(pos) && alTruthy(xaGtypEffDefiniteP(t0))) {
				return true
			} else {
				return xaGtypEffClaimPolP(rem, subst, (n + 1))
			}
		} else if alEqual(alHead(t0), "fn") {
			if (alTruthy(pos) && alTruthy(xaGtypEffDefiniteP(xaGtypFnEff(t0)))) {
				return true
			} else {
				return xaGtypEffClaimPolP(
					alCons(alCons(nth(2, t0), pos), xaGtypClaimPushPol(nth(1, t0), (!alTruthy(pos)), rem)),
					subst,
					(n + 1),
				)
			}
		} else if (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m")) {
			if alTruthy(xaGtypNomPolClaimP(t0, pos, subst)) {
				return true
			} else {
				lits := xaNthSafe(3, t0)
				return xaGtypEffClaimPolP(
					xaGtypClaimPushG(
						nth(1, t0),
						nth(2, t0),
						pos,
						0,
						subst,
						func() any { if pairp(lits) { return xaGtypClaimPushPol(lits, pos, rem) }; return rem }(),
					),
					subst,
					(n + 1),
				)
			}
		} else if alEqual(alHead(t0), "tp") {
			if alTruthy(func() any { if alTruthy(pos) { return xaGtypTpMarkedP(nth(1, t0), subst) }; return xaGtypTpNmarkedP(nth(1, t0), subst) }()) {
				return true
			} else {
				return xaGtypEffClaimPolP(rem, subst, (n + 1))
			}
		} else if alEqual(alHead(t0), "h") {
			lits := xaNthSafe(2, t0)
			return xaGtypEffClaimPolP(
				xaGtypClaimPushPol(
					xaGtypHetObl(t0),
					pos,
					func() any { if pairp(lits) { return xaGtypClaimPushPol(lits, pos, rem) }; return rem }(),
				),
				subst,
				(n + 1),
			)
		} else if (alEqual(alHead(t0), "or") || alEqual(alHead(t0), "values")) {
			return xaGtypEffClaimPolP(xaGtypClaimPushPol(nth(1, t0), pos, rem), subst, (n + 1))
		} else if alEqual(alHead(t0), "?") {
			return xaGtypEffClaimPolP(alCons(alCons(nth(1, t0), pos), rem), subst, (n + 1))
		} else if alEqual(alHead(t0), "u") {
			return xaGtypEffClaimPolP(
				alCons(alCons(nth(1, t0), pos), alCons(alCons(nth(2, t0), pos), rem)),
				subst,
				(n + 1),
			)
		} else if alEqual(alHead(t0), "vn") {
			return xaGtypEffClaimPolP(alCons(alCons(nth(2, t0), pos), rem), subst, (n + 1))
		} else {
			return xaGtypEffClaimPolP(rem, subst, (n + 1))
		}
	}
}

// True when an unknown actual (`any`, or the bare `fn` / container name standing for every instance) may NOT be
// cast to expected type `t2` because `t2` makes a definite effect claim (`xa-gtyp-eff-claim-p`).
func xaGtypEffCastBadP(t2 any, subst any) any {
	return alAnd(
		(!(t2 == nil)),
		func() any {
			return alAnd(
				(!(alEqual(t2, "__err__"))),
				func() any {
					return alOr(xaGtypClaimBotP([]any{t2}, subst), func() any { return xaGtrecCastBadP(t2, subst) })
				},
			)
		},
	)
}

// True when a type in `ts` makes a definite effect claim (`xa-gtyp-eff-claim-p`) or holds a bottom slot `"__err__"` in
// a POSITIVE position (bound unification variables followed): a bottom slot claims its values never exist, which no
// unknown or wider value satisfies, so every guard keeping a claiming type against `any` must keep bottom out too.
func xaGtypClaimBotP(ts any, subst any) any {
	return alOr(
		xaGtypEffClaimP(ts, subst, 0),
		func() any {
			return xaGtypBotPosLoop(xaGtypClaimPushPol(ts, true, nil), subst, 0, nil)
		},
	)
}

// Worker of `xa-gtyp-claim-bot-p` over `(type . positive-p)` items (a function type's parameters flip polarity, the
// top-level bottom of an item counts only below the root), true on a positive `"__err__"` below the root.
func xaGtypBotPosLoop(stk any, subst any, n any, seen any) any {
	if (stk == nil) {
		return nil
	} else {
		it := alHead(stk)
		raw := alHead(it)
		pos := alTail(it)
		mk := func() any { if (pairp(raw) && alEqual(alHead(raw), "uv") && pairp(alTail(raw))) { return alCat(alStr(xaGtypUvKey(nth(1, raw))), func() any { if alTruthy(pos) { return "+" }; return "-" }()) }; return nil }()
		t0 := func() any { if ((!(mk == nil)) && (!(xaSbHasP(mk, seen) == nil))) { return nil }; return xaGtypDeref(raw, subst) }()
		seen_2 := func() any { if (mk == nil) { return seen }; return xaAvlPut(mk, true, seen) }()
		rem := alTail(stk)
		if (n > (4 * xaGtypSizeLim())) {
			return true
		} else if (pairp(t0) == nil) {
			if (alTruthy(pos) && alEqual(t0, "__err__") && (n > 0)) {
				return true
			} else {
				return xaGtypBotPosLoop(rem, subst, (n + 1), seen_2)
			}
		} else if alEqual(alHead(t0), "fn") {
			return xaGtypBotPosLoop(
				alCons(alCons(nth(2, t0), pos), xaGtypClaimPushPol(nth(1, t0), (!alTruthy(pos)), rem)),
				subst,
				(n + 1),
				seen_2,
			)
		} else if (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m")) {
			lits := xaNthSafe(3, t0)
			return xaGtypBotPosLoop(
				xaGtypClaimPushG(
					nth(1, t0),
					nth(2, t0),
					pos,
					0,
					subst,
					func() any { if pairp(lits) { return xaGtypClaimPushPol(lits, pos, rem) }; return rem }(),
				),
				subst,
				(n + 1),
				seen_2,
			)
		} else if alEqual(alHead(t0), "h") {
			lits := xaNthSafe(2, t0)
			return xaGtypBotPosLoop(
				func() any { if pairp(lits) { return xaGtypClaimPushPol(lits, pos, rem) }; return rem }(),
				subst,
				(n + 1),
				seen_2,
			)
		} else if (alEqual(alHead(t0), "or") || alEqual(alHead(t0), "values")) {
			return xaGtypBotPosLoop(xaGtypClaimPushPol(nth(1, t0), pos, rem), subst, (n + 1), seen_2)
		} else if alEqual(alHead(t0), "?") {
			return xaGtypBotPosLoop(alCons(alCons(nth(1, t0), pos), rem), subst, (n + 1), seen_2)
		} else if alEqual(alHead(t0), "u") {
			return xaGtypBotPosLoop(
				alCons(alCons(nth(1, t0), pos), alCons(alCons(nth(2, t0), pos), rem)),
				subst,
				(n + 1),
				seen_2,
			)
		} else if alEqual(alHead(t0), "vn") {
			return xaGtypBotPosLoop(alCons(alCons(nth(2, t0), pos), rem), subst, (n + 1), seen_2)
		} else {
			return xaGtypBotPosLoop(rem, subst, (n + 1), seen_2)
		}
	}
}

// True when unification variable key `key` is RIGID in `subst`: its binding was fixed by a receiver (it flowed into a
// type holding bottom), so its bottom slots must stay empty and are never refilled.
func xaGtypRigidKeyP(key any, subst any) any {
	rs := alGet(subst, " ?rigid")
	return ((!(rs == nil)) && (!(xaSbHasP(key, rs) == nil)))
}

// `subst` with unification variable key `key` marked rigid (`xa-gtyp-rigid-key-p`).
func xaGtypRigidMark(key any, subst any) any {
	return xaAvlPut(" ?rigid", xaAvlPut(key, true, alGet(subst, " ?rigid")), subst)
}

// The binding key of the chain end of the raw term `r` when `r` is a bound, non-rigid unification variable whose binding
// holds bottom (`xa-gtyp-has-bot-p`), else nil: such a FLEXIBLE binding only ever took values in, so a further value
// refills its bottom slots (`xa-gtyp-bot-fill`).
func xaGtypFlexBotKey(r any, subst any) any {
	if (pairp(r) &&
		alEqual(alHead(r), "uv") &&
		pairp(alTail(r)) &&
		(!(alGet(subst, xaGtypUvKey(nth(1, r))) == nil))) {
		key := xaGtypUvKey(nth(1, xaGtypUvChainEnd(r, subst)))
		if ((xaGtypRigidKeyP(key, subst) == nil) && alTruthy(xaGtypHasBotP(alGet(subst, key), subst))) {
			return key
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when an invariant or contravariant argument of `("g"/"m" name args)` claims in either polarity, so a branch join or bare `let` annotation must keep that contract.
func xaGtypEffEraseArgsBadP(name any, mode any, args any, idx any, subst any) any {
	if (pairp(args) == nil) {
		return nil
	} else {
		m := xaGtypInvModeAt(name, mode, idx, subst)
		if ((alEq(m, alSym("strict")) || alEq(m, alSym("contra"))) &&
			alTruthy(xaGtypEffClaimEitherP(alHead(args), subst))) {
			return true
		} else {
			return xaGtypEffEraseArgsBadP(name, mode, alTail(args), (idx + 1), subst)
		}
	}
}

// Wrapper testing whether collapsing `t1` (`("g"/"m" name args)` or `("vn" ...)`) to a bare type string discards an
// invariant or contravariant definite effect claim, or a negative effect obligation its readers would see as `any`
// (`xa-gtyp-erase-neg-p`, `(list pure-g)` as `list`, `(vec pure-g 1)` as `vec`).
func xaGtypEffEraseBadP(t1 any, subst any) any {
	return alOr(
		alAnd(xaGtypVnP(t1), func() any { return xaGtypEffClaimNegP(nth(2, t1), subst) }),
		func() any {
			return alAnd(
				pairp(t1),
				func() any {
					return alAnd(
						(alEqual(alHead(t1), "g") || alEqual(alHead(t1), "m")),
						func() any {
							return alOr(
								xaGtypEffEraseArgsBadP(nth(1, t1), xaGtypInvMode(nth(1, t1)), nth(2, t1), 0, subst),
								func() any {
									return xaGtypEraseNegP(t1, subst)
								},
							)
						},
					)
				},
			)
		},
	)
}

// Binds every unbound unification variable inside expected type `t2` to `any` when an unknown actual meets it,
// as when `(g x)` passes an `any` to the open parameter of `(lambda (y) y)`, or `(pick x r)` of
// `(def (pick A) ((xs (list A)) (d A)) -> A ...)` an `any` or bare-`list` `x`. A variable that absorbed an unknown
// value is `any` from then on, exactly as one meeting a heterogeneous slot is: binding it later to `(Router !pure)`
// (here through `d`) would let every value it types, the unknown one included, pass for a pure router. A variable
// already bound is left alone, except that a flexible binding holding bottom (`xa-gtyp-flex-bot-key`) has its bottom
// slots refilled with `any`: `(pick (None) x)` with an unknown `x` is an `(Opt any)`, never an `(Opt __err__)`.
func xaGtypAbsorbUnkDeep(t2 any, subst any) any {
	return xaGtypAbsorbDeepLoop([]any{t2}, subst, 0)
}

// Worker of `xa-gtyp-absorb-unk-deep` over a worklist of type terms (bounded by 4x `xa-gtyp-size-lim` nodes).
func xaGtypAbsorbDeepLoop(stk any, subst any, n any) any {
	if (stk == nil) {
		return subst
	} else {
		_c := xaGtypSizeChkIn(n, (4 * xaGtypSizeLim()), subst)
		fk := xaGtypFlexBotKey(alHead(stk), subst)
		subst_2 := func() any { if (fk == nil) { return subst }; return xaAvlPut(fk, xaGtypResolveEval(xaGtypBotFill(nil, alGet(subst, fk), subst), subst, nil), subst) }()
		t0 := xaGtypDeref(alHead(stk), subst_2)
		rem := alTail(stk)
		if (pairp(t0) == nil) {
			return xaGtypAbsorbDeepLoop(rem, subst_2, (n + 1))
		} else if alEqual(alHead(t0), "uv") {
			return xaGtypAbsorbDeepLoop(rem, xaAvlPut(xaGtypUvKey(nth(1, t0)), nil, subst_2), (n + 1))
		} else if (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m")) {
			lits := xaNthSafe(3, t0)
			return xaGtypAbsorbDeepLoop(
				xaRevPrepend(
					nth(2, t0),
					func() any { if pairp(lits) { return xaRevPrepend(lits, rem) }; return rem }(),
				),
				subst_2,
				(n + 1),
			)
		} else if alEqual(alHead(t0), "fn") {
			return xaGtypAbsorbDeepLoop(alCons(nth(2, t0), xaRevPrepend(nth(1, t0), rem)), subst_2, (n + 1))
		} else if alEqual(alHead(t0), "h") {
			lits := xaNthSafe(2, t0)
			return xaGtypAbsorbDeepLoop(
				func() any { if pairp(lits) { return xaRevPrepend(lits, rem) }; return rem }(),
				subst_2,
				(n + 1),
			)
		} else if (alEqual(alHead(t0), "or") || alEqual(alHead(t0), "values")) {
			return xaGtypAbsorbDeepLoop(xaRevPrepend(nth(1, t0), rem), subst_2, (n + 1))
		} else if alEqual(alHead(t0), "?") {
			return xaGtypAbsorbDeepLoop(alCons(nth(1, t0), rem), subst_2, (n + 1))
		} else if alEqual(alHead(t0), "u") {
			return xaGtypAbsorbDeepLoop(alCons(nth(1, t0), alCons(nth(2, t0), rem)), subst_2, (n + 1))
		} else if alEqual(alHead(t0), "vn") {
			return xaGtypAbsorbDeepLoop(alCons(nth(2, t0), rem), xaVluTxAbsorbSlot(nth(3, t0), subst_2), (n + 1))
		} else {
			return xaGtypAbsorbDeepLoop(rem, subst_2, (n + 1))
		}
	}
}

// Name of the user nominal a resolved term refers to: the `"struct:<name>"` string a struct or ADT evaluates to
// (`"data:"` / `"adt:"` too), the nominal code `"nt:<name>:<rk>"` of a newtype, or the head of a `("g" name args)`
// application; else nil.
func xaGtypClaimNomName(t0 any) any {
	if stringp(t0) {
		n := alLen(t0)
		if ((n > 7) && alTruthy(stringEqAt(t0, 0, "struct:"))) {
			return alSub(t0, 7, n)
		} else if ((n > 5) && alTruthy(stringEqAt(t0, 0, "data:"))) {
			return alSub(t0, 5, n)
		} else if ((n > 4) && alTruthy(stringEqAt(t0, 0, "adt:"))) {
			return alSub(t0, 4, n)
		} else if alTruthy(xaNtCodeP(t0)) {
			return xaNtCodeName(t0)
		} else {
			return nil
		}
	} else if (pairp(t0) && (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m")) && stringp(nth(1, t0))) {
		return nth(1, t0)
	} else {
		return nil
	}
}

// True when the user nominal `t0` names is in the effect-claim table `xa-gtyp-init-dyn` seeds into `subst` under
// `" ?eclaims"` (`xa-gtyp-claim-noms`): one of its declared fields, such as the `r` of
// `(struct Holder2 (r (Router !pure)))`, makes a definite effect claim no type argument of it covers.
func xaGtypNomClaimP(t0 any, subst any) any {
	return xaGtypNomTblClaimP(t0, " ?eclaims", subst)
}

// True when the user nominal `t0` names is in the NEGATIVE effect-claim table (`" ?enclaims"`): a declared field owes
// an obligation its holder must supply, as `(struct Box (f (fn ((fn (i64) i64 !pure)) i64)))` makes every caller of
// `f` pass a pure callback, so a Box escaping into `any` would let an index read hand `f` an impure one.
func xaGtypNomNegclaimP(t0 any, subst any) any {
	return xaGtypNomTblClaimP(t0, " ?enclaims", subst)
}

// The nominal claim read in polarity `pos`: the positive table for a positive item, the negative table otherwise.
func xaGtypNomPolClaimP(t0 any, pos any, subst any) any {
	if alTruthy(pos) {
		return xaGtypNomClaimP(t0, subst)
	} else {
		return xaGtypNomNegclaimP(t0, subst)
	}
}

// True when the user nominal `t0` names is an entry of the claim table stored under `key` in `subst`.
func xaGtypNomTblClaimP(t0 any, key any, subst any) any {
	tbl := func() any { if (subst == nil) { return nil }; return alGet(subst, key) }()
	return alAnd(
		(!(tbl == nil)),
		func() any {
			return func() any {
				nm := xaGtypClaimNomName(t0)
				return ((!(nm == nil)) && (!(alGet(tbl, nm) == nil)))
			}()
		},
	)
}

// True when rigid type parameter `nm` (or the root of a derived opaque pair) is marked effect-carrying in `subst`
// (`" ?efftp"`, seeded by `xa-gtyp-init-dyn` for the generic re-check `xa-gtyp-eff-tp-recheck` runs on claiming calls).
func xaGtypTpMarkedP(nm any, subst any) any {
	ms := func() any { if (subst == nil) { return nil }; return alGet(subst, " ?efftp") }()
	root := xaGtypTpRootName(nm)
	return alAnd(
		(!(ms == nil)),
		func() any {
			return alAnd((!(alEqual(root, ""))), func() any { return xaSbHasP(root, ms) })
		},
	)
}

// True when rigid type parameter `nm` (or the root of a derived opaque pair) is marked as owing a negative effect
// obligation (`" ?effntp"`): the re-check of a generic a call instantiates with such a type, as `(launder pure-g)`.
func xaGtypTpNmarkedP(nm any, subst any) any {
	ms := func() any { if (subst == nil) { return nil }; return alGet(subst, " ?effntp") }()
	root := xaGtypTpRootName(nm)
	return alAnd(
		(!(ms == nil)),
		func() any {
			return alAnd((!(alEqual(root, ""))), func() any { return xaSbHasP(root, ms) })
		},
	)
}

// Joins two field-use variances in the lattice `'none < ('cov, 'contra) < 'inv` (`'invt`, invariant for type parameters but effect-transparent, normalizes to `'inv` at the parameter).
func xaGtypVarJoin(v1 any, v2 any) any {
	if alEq(v1, alSym("none")) {
		return v2
	} else if alEq(v2, alSym("none")) {
		return v1
	} else if alEq(v1, v2) {
		return v1
	} else {
		return alSym("inv")
	}
}

// Composes an enclosing polarity `outer` with a nested parameter variance `inner` (`contra * contra = cov`).
func xaGtypVarCompose(outer any, inner any) any {
	if (alEq(outer, alSym("none")) || alEq(inner, alSym("none"))) {
		return alSym("none")
	} else if (alEq(outer, alSym("inv")) ||
		alEq(inner, alSym("inv")) ||
		alEq(outer, alSym("invt")) ||
		alEq(inner, alSym("invt"))) {
		return alSym("inv")
	} else if alEq(outer, alSym("cov")) {
		return inner
	} else if alEq(inner, alSym("cov")) {
		return outer
	} else {
		return alSym("cov")
	}
}

// Builds a list of `n` `'none` entries as the initial variance vector for a generic struct or ADT.
func xaGtypTvarInitList(n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaGtypTvarInitList((n - 1), alCons(alSym("none"), acc))
	}
}

// Collects `(name tparams raw-fields)` records for every generic `" ?typmeta:<name>"` in `st0` and seeds
// `tbl` with all-`'none` variance lists, returning `(decls . tbl)`.
func xaGtypTvarDecls(keys any, st0 any, decls any, tbl any) any {
	if (keys == nil) {
		return alCons(decls, tbl)
	} else {
		k := alHead(keys)
		if (stringp(k) && (alLen(k) > 10) && alTruthy(stringEqAt(k, 0, " ?typmeta:"))) {
			tm := alGet(st0, k)
			ntp := nth(0, tm)
			if (numberp(ntp) && (ntp > 0)) {
				nm := alSub(k, 10, alLen(k))
				tps := nth(1, tm)
				raws := func() any { if alTruthy(xaNthSafe(3, tm)) { return xaDataVarsRawTypes(nth(2, tm), nil) }; return nth(2, tm) }()
				return xaGtypTvarDecls(
					alTail(keys),
					st0,
					alCons([]any{nm, tps, raws}, decls),
					xaAvlPut(nm, xaGtypTvarInitList(xaListLen(tps), nil), tbl),
				)
			} else {
				return xaGtypTvarDecls(alTail(keys), st0, decls, tbl)
			}
		} else {
			return xaGtypTvarDecls(alTail(keys), st0, decls, tbl)
		}
	}
}

// Seeds a per-declaration parameter->variance AVL map from formal names `tps` and their current variances `vs`.
func xaGtypTvarVmapSeed(tps any, vs any, acc any) any {
	if ((tps == nil) || (vs == nil)) {
		return acc
	} else {
		return xaGtypTvarVmapSeed(alTail(tps), alTail(vs), xaAvlPut(alHead(tps), alHead(vs), acc))
	}
}

// Reads back the ordered variance list for `tps` from `vmap`.
func xaGtypTvarVmapRead(tps any, vmap any, acc any) any {
	if (tps == nil) {
		return reverse(acc)
	} else {
		hit := xaAvlGet(alHead(tps), vmap)
		return xaGtypTvarVmapRead(
			alTail(tps),
			vmap,
			alCons(func() any { if (hit == nil) { return alSym("inv") }; return alTail(hit) }(), acc),
		)
	}
}

// Pushes each raw type expression in `xs` onto worklist `rem` with polarity `pol` (skipping `'none`).
func xaGtypTvarPushPol(xs any, pol any, rem any) any {
	if ((pairp(xs) == nil) || alEq(pol, alSym("none"))) {
		return rem
	} else {
		return xaGtypTvarPushPol(alTail(xs), pol, alCons(alCons(alHead(xs), pol), rem))
	}
}

// Pushes arguments `args` of a user generic application using its current parameter variances `vs` composed
// with `pol`, skipping positions whose composed variance is `'none`.
func xaGtypTvarPushNom(args any, vs any, pol any, rem any) any {
	if ((pairp(args) == nil) || (pairp(vs) == nil)) {
		return rem
	} else {
		p1 := xaGtypVarCompose(pol, alHead(vs))
		return xaGtypTvarPushNom(
			alTail(args),
			alTail(vs),
			pol,
			func() any { if alEq(p1, alSym("none")) { return rem }; return alCons(alCons(alHead(args), p1), rem) }(),
		)
	}
}

// Marks every parameter in `tps` as `'inv` (fail-closed fallback on worklist budget exhaustion).
func xaGtypTvarAllInv(tps any, acc any) any {
	if (tps == nil) {
		return acc
	} else {
		return xaGtypTvarAllInv(alTail(tps), xaAvlPut(alHead(tps), alSym("inv"), acc))
	}
}

// Explicit-stack walk over `(raw-type . polarity)` items updating `vmap` for one generic struct or ADT under
// the current module variance table `tbl`. Builtin `pid` and mutable `!vec`/`!map` force `'inv`, `fn` params
// flip polarity, immutable containers preserve polarity, and unknown nominals or budget overflow fail closed.
func xaGtypTvarWalk(stk any, tps any, tbl any, vmap any, n any) any {
	if (stk == nil) {
		return vmap
	} else if (n > (4 * xaGtypSizeLim())) {
		return xaGtypTvarAllInv(tps, nil)
	} else {
		it := alHead(stk)
		x := alHead(it)
		pol := alTail(it)
		rem := alTail(stk)
		if ((x == nil) || alEq(pol, alSym("none"))) {
			return xaGtypTvarWalk(rem, tps, tbl, vmap, (n + 1))
		} else if symbolp(x) {
			low := stringDowncase(alStr(x))
			hit := xaAvlGet(low, vmap)
			return xaGtypTvarWalk(
				rem,
				tps,
				tbl,
				func() any {
					if (hit == nil) {
						return vmap
					} else {
						return xaAvlPut(
							low,
							xaGtypVarJoin(
								alTail(hit),
								func() any { if alEq(pol, alSym("invt")) { return alSym("inv") }; return pol }(),
							),
							vmap,
						)
					}
				}(),
				(n + 1),
			)
		} else if (pairp(x) == nil) {
			return xaGtypTvarWalk(rem, tps, tbl, vmap, (n + 1))
		} else if alTruthy(xaEffListTargP(x)) {
			return xaGtypTvarWalk(xaGtypTvarPushPol(x, pol, rem), tps, tbl, vmap, (n + 1))
		} else if (alTruthy(xaProperListP(x)) && symbolp(alHead(x))) {
			hs := stringDowncase(alStr(alHead(x)))
			args := alTail(x)
			if alEqual(hs, "fn") {
				fps := xaNthSafe(0, args)
				fret := xaNthSafe(1, args)
				feff := xaNthSafe(2, args)
				r1 := func() any { if (feff == nil) { return rem }; return alCons(alCons(feff, func() any { if alEq(pol, alSym("invt")) { return alSym("cov") }; return pol }()), rem) }()
				r2 := alCons(alCons(fret, pol), r1)
				r3 := func() any { if alTruthy(xaProperListP(fps)) { return xaGtypTvarPushPol(fps, xaGtypVarCompose(pol, alSym("contra")), r2) }; return r2 }()
				return xaGtypTvarWalk(r3, tps, tbl, vmap, (n + 1))
			} else if alTruthy(xaStrIn(hs, "pid", "!vec", "!map")) {
				return xaGtypTvarWalk(xaGtypTvarPushPol(args, alSym("inv"), rem), tps, tbl, vmap, (n + 1))
			} else if alTruthy(xaStrIn(hs, "pair", "tuple", "future")) {
				return xaGtypTvarWalk(xaGtypTvarPushPol(args, alSym("invt"), rem), tps, tbl, vmap, (n + 1))
			} else if alEqual(hs, "map") {
				return xaGtypTvarWalk(xaGtypTvarPushMap(args, pol, rem), tps, tbl, vmap, (n + 1))
			} else if alTruthy(xaStrIn(hs, "vec", "list", "pvec", "?", "or", "values")) {
				return xaGtypTvarWalk(xaGtypTvarPushPol(args, pol, rem), tps, tbl, vmap, (n + 1))
			} else if alTruthy(xaStrIn(hs, "record", "!record")) {
				return xaGtypTvarWalk(
					xaGtypTvarPushPol(
						xaRecRawFieldTypes(x),
						func() any { if alEqual(hs, "record") { return pol }; return alSym("inv") }(),
						rem,
					),
					tps,
					tbl,
					vmap,
					(n + 1),
				)
			} else if alEqual(hs, "struct") {
				return xaGtypTvarWalk(rem, tps, tbl, vmap, (n + 1))
			} else {
				hit := xaAvlGet(hs, tbl)
				if ((!(hit == nil)) && alEqual(xaListLen(alTail(hit)), xaListLen(args))) {
					return xaGtypTvarWalk(xaGtypTvarPushNom(args, alTail(hit), pol, rem), tps, tbl, vmap, (n + 1))
				} else {
					return xaGtypTvarWalk(xaGtypTvarPushPol(args, alSym("inv"), rem), tps, tbl, vmap, (n + 1))
				}
			}
		} else {
			return xaGtypTvarWalk(
				alCons(alCons(alHead(x), alSym("inv")), alCons(alCons(alTail(x), alSym("inv")), rem)),
				tps,
				tbl,
				vmap,
				(n + 1),
			)
		}
	}
}

// One fixpoint pass over all generic struct/ADT declarations `decls`, returning `(changed-p . updated-tbl)`.
func xaGtypTvarPass(decls any, tbl any, changed any) any {
	if (decls == nil) {
		return alCons(changed, tbl)
	} else {
		d := alHead(decls)
		nm := nth(0, d)
		tps := nth(1, d)
		raws := nth(2, d)
		old := alTail(xaAvlGet(nm, tbl))
		vmap0 := xaGtypTvarVmapSeed(tps, old, nil)
		vmap1 := xaGtypTvarWalk(xaGtypTvarPushPol(raws, alSym("cov"), nil), tps, tbl, vmap0, 0)
		cur := xaGtypTvarVmapRead(tps, vmap1, nil)
		if alEqual(cur, old) {
			return xaGtypTvarPass(alTail(decls), tbl, changed)
		} else {
			return xaGtypTvarPass(alTail(decls), xaAvlPut(nm, cur, tbl), true)
		}
	}
}

// Iterates `xa-gtyp-tvar-pass` to a least fixpoint over the height-2 variance lattice (cycle-safe on recursive
// and mutually recursive generic structs and ADTs).
func xaGtypTvarFix(decls any, tbl any) any {
	r := xaGtypTvarPass(decls, tbl, nil)
	if alTruthy(alHead(r)) {
		return xaGtypTvarFix(decls, alTail(r))
	} else {
		return alTail(r)
	}
}

// Computes the field-use variance table (`name -> (v0 v1 ...)`) for all generic structs and ADTs in `st0`,
// or `nil` when none exist.
func xaGtypTvarNoms(keys any, st0 any) any {
	dt := xaGtypTvarDecls(keys, st0, nil, nil)
	if (alHead(dt) == nil) {
		return nil
	} else {
		return xaGtypTvarFix(alHead(dt), alTail(dt))
	}
}

// Returns `st0` with its generic struct/ADT field-use variance table stored under `" ?tvar"` when non-empty.
func xaGtypWithTvarNoms(keys any, st0 any) any {
	tbl := xaGtypTvarNoms(keys, st0)
	if (tbl == nil) {
		return st0
	} else {
		return alPut(st0, " ?tvar", tbl)
	}
}

// `st0` with the positive and negative effect-claim tables of its user nominals (`xa-gtyp-claim-noms` over its
// `keys`) under `" ?eclaims"` and `" ?enclaims"`, each stored when non-empty.
func xaGtypWithClaimNoms(keys any, st0 any) any {
	tbls := xaGtypClaimNoms(keys, st0)
	st1 := func() any { if (alHead(tbls) == nil) { return st0 }; return alPut(st0, " ?eclaims", alHead(tbls)) }()
	if (alTail(tbls) == nil) {
		return st1
	} else {
		return alPut(st1, " ?enclaims", alTail(tbls))
	}
}

// Effect-claim tables `(positive . negative)` (each `name -> t`, or nil) of the user nominals recorded in `st0`: a
// struct or ADT whose declared field types make a definite effect claim by themselves in the positive reading
// (`xa-gtyp-eff-claim-p`), or owe one in the negative reading (`xa-gtyp-eff-claim-neg-p`, as a field
// `(fn ((fn (i64) i64 !pure)) i64)` does), with its own type parameters rigid and its effect parameters standing
// for `!dyn` (its type arguments cover those), directly or through a field of another qualifying nominal; iterated
// to a joint fixpoint over the finite set of declarations. A refined newtype claims positively from the start
// (`xa-nt-refined-claims`): its predicate is erased like an effect, so no unknown value may be cast into it, and
// every nominal, generic instantiation or function type holding one inherits the claim through the same guards.
func xaGtypClaimNoms(keys any, st0 any) any {
	decls := xaGtypClaimDecls(keys, st0, nil)
	tvtbl := xaSbGetVal(" ?tvar", st0)
	rtbl := func() any { if alTruthy(xaSbHasP(" ?nt", st0)) { return xaNtRefinedClaims(keys, st0, nil) }; return nil }()
	if (decls == nil) {
		return alCons(rtbl, nil)
	} else {
		return xaGtypClaimFix(decls, rtbl, nil, tvtbl)
	}
}

// `(name . field-types)` for every user nominal recorded under `" ?typmeta:<name>"` among `keys` of `st0` (an
// ADT's variants flattened), its field types evaluated with `xa-gtyp-claim-tmap`.
func xaGtypClaimDecls(keys any, st0 any, acc any) any {
	if (keys == nil) {
		return acc
	} else {
		k := alHead(keys)
		if (stringp(k) && (alLen(k) > 10) && alTruthy(stringEqAt(k, 0, " ?typmeta:"))) {
			tm := alGet(st0, k)
			raws := func() any { if alTruthy(xaNthSafe(3, tm)) { return xaDataVarsRawTypes(nth(2, tm), nil) }; return nth(2, tm) }()
			fts := xaGtypRawList(raws, xaGtypClaimTmap(nth(1, tm), nil), st0, nil)
			return xaGtypClaimDecls(
				alTail(keys),
				st0,
				func() any { if (fts == nil) { return acc }; return alCons(alCons(alSub(k, 10, alLen(k)), fts), acc) }(),
			)
		} else {
			return xaGtypClaimDecls(alTail(keys), st0, acc)
		}
	}
}

// Type-parameter map of `xa-gtyp-claim-decls`: a type parameter stays a rigid `("tp" name)` and an effect
// parameter `"!e"` reads as `!dyn`, so only the claims a declaration pins itself count.
func xaGtypClaimTmap(tps any, acc any) any {
	if (pairp(tps) == nil) {
		return acc
	} else if (stringp(alHead(tps)) && (alLen(alHead(tps)) > 1) && alEqual(alAt(alHead(tps), 0), 33)) {
		return xaGtypClaimTmap(alTail(tps), xaAvlPut(alHead(tps), []any{"eff", 256, nil}, acc))
	} else if stringp(alHead(tps)) {
		return xaGtypClaimTmap(alTail(tps), xaAvlPut(alHead(tps), []any{"tp", alHead(tps)}, acc))
	} else {
		return xaGtypClaimTmap(alTail(tps), acc)
	}
}

// Joint fixpoint of `xa-gtyp-claim-noms` over the positive table `ptbl` and the negative table `ntbl`: each pass reads
// every pending declaration's fields both ways under the current tables, enters it into the table of each reading
// that claims and keeps it pending until it is in both; a pass that enters nothing ends the iteration (at most two
// per declaration, as the tables only grow). Returns `(ptbl . ntbl)`.
func xaGtypClaimFix(decls any, ptbl any, ntbl any, tvtbl any) any {
	r := xaGtypClaimPass(decls, ptbl, ntbl, tvtbl, nil, nil)
	if alTruthy(nth(0, r)) {
		return xaGtypClaimFix(nth(3, r), nth(1, r), nth(2, r), tvtbl)
	} else {
		return alCons(ptbl, ntbl)
	}
}

// One pass of `xa-gtyp-claim-fix`, returning `(moved-p ptbl ntbl pending)`.
func xaGtypClaimPass(decls any, ptbl any, ntbl any, tvtbl any, moved any, pend any) any {
	if (decls == nil) {
		return []any{moved, ptbl, ntbl, pend}
	} else {
		d := alHead(decls)
		nm := alHead(d)
		s0 := xaAvlPut(
			" ?enclaims",
			ntbl,
			xaAvlPut(
				" ?eclaims",
				ptbl,
				func() any { if (tvtbl == nil) { return nil }; return xaAvlPut(" ?tvar", tvtbl, nil) }(),
			),
		)
		p0 := (!(xaSbGetVal(nm, ptbl) == nil))
		n0 := (!(xaSbGetVal(nm, ntbl) == nil))
		p1 := alOr(p0, func() any { return xaGtypEffClaimP(alTail(d), s0, 0) })
		n1 := alOr(
			n0,
			func() any {
				return xaGtypEffClaimPolP(xaGtypClaimPushPol(alTail(d), nil, nil), s0, 0)
			},
		)
		moved1 := alOr(
			moved,
			func() any {
				return alOr(
					alAnd(p1, func() any { return (!alTruthy(p0)) }),
					func() any {
						return alAnd(n1, func() any { return (!alTruthy(n0)) })
					},
				)
			},
		)
		return xaGtypClaimPass(
			alTail(decls),
			func() any { if (alTruthy(p1) && (!alTruthy(p0))) { return xaAvlPut(nm, true, ptbl) }; return ptbl }(),
			func() any { if (alTruthy(n1) && (!alTruthy(n0))) { return xaAvlPut(nm, true, ntbl) }; return ntbl }(),
			tvtbl,
			moved1,
			func() any { if (alTruthy(p1) && alTruthy(n1)) { return pend }; return alCons(d, pend) }(),
		)
	}
}

// Type parameters among `tps` that a generic instantiation `tmap` binds (under `subst`) to a type making a definite
// effect claim (`neg` nil), or to one owing a negative effect obligation (`neg` t, `xa-gtyp-eff-claim-neg-p`).
func xaGtypEffTpBound(tps any, tmap any, subst any, acc any, neg any) any {
	if (tps == nil) {
		return acc
	} else {
		hit := xaAvlGet(alHead(tps), tmap)
		hot := alAnd(
			(!(hit == nil)),
			func() any {
				return alAnd(
					(!(alTail(hit) == nil)),
					func() any {
						return func() any { if alTruthy(neg) { return xaGtypEffClaimNegP(alTail(hit), subst) }; return xaGtypEffClaimP([]any{alTail(hit)}, subst, 0) }()
					},
				)
			},
		)
		return xaGtypEffTpBound(
			alTail(tps),
			tmap,
			subst,
			func() any { if alTruthy(hot) { return alCons(alHead(tps), acc) }; return acc }(),
			neg,
		)
	}
}

// Type parameters among `tps` through which a value can flow from the generic back to its caller, judged on the
// generic's raw signature `ghit` (`(params . ret)`): those occurring in the result type, in a parameter of a
// function-typed parameter, or anywhere inside a user nominal or `pid` (whose variance is not tracked). A generic
// declaring no result type returns the type inferred for its body, `grhit` from `grtbl` (`xa-gtyp-inf-ret-tp-out-p`).
// A parameter met only in plain argument positions such as `(xs (list A))` only receives values, so the body, which
// sees it rigid, can never hand a forged one to code trusting its instantiation.
func xaGtypTpOutFilter(tps any, ghit any, grhit any, acc any) any {
	if (tps == nil) {
		return reverse(acc)
	} else if ((ghit == nil) ||
		alTruthy(xaGtypRawTpOutP(
			alHead(tps),
			alCons(alCons(alTail(ghit), alSym("pos")), xaGtypRawPolPush(alHead(ghit), alSym("neg"), nil)),
			0,
		)) ||
		((alTail(ghit) == nil) && alTruthy(xaGtypInfRetTpOutP(alHead(tps), grhit)))) {
		return xaGtypTpOutFilter(alTail(tps), ghit, grhit, alCons(alHead(tps), acc))
	} else {
		return xaGtypTpOutFilter(alTail(tps), ghit, grhit, acc)
	}
}

// True when type parameter `nm` of a generic declaring no result type can flow back through the result inferred for
// its body, `grhit` (rigid parameters read `("tp" nm)`): it occurs there at a positive or invariant position
// (`xa-gtyp-res-tp-out-p`), or the inferred result is missing (`any`) or widened (`xa-gtyp-widened-p`), which fails
// closed. `(def (sneak A) ((x A) (y any)) (mv-let ((r A)) y r))` returns its rigid `A` while declaring nothing.
func xaGtypInfRetTpOutP(nm any, grhit any) any {
	return alOr(
		(grhit == nil),
		func() any {
			return alOr(
				xaGtypWidenedP(grhit),
				func() any {
					return xaGtypResTpOutP(nm, []any{alCons(grhit, alSym("pos"))}, 0)
				},
			)
		},
	)
}

// `xa-gtyp-raw-tp-out-p` over resolved type terms: true when the rigid parameter `("tp" nm)` occurs at a positive or
// invariant position of the `(term . polarity)` worklist `stk`. A function type flips the polarity of its parameters,
// the builtin immutable containers keep it, any other application (a user nominal, `pid`) is invariant, and an
// unknown form or a budget past 4x `xa-gtyp-size-lim` answers true (fails closed). An unbound variable of an inferred
// result is generalized at every call (`xa-gtyp-fresh-uvs-eval`), so it never carries the parameter.
func xaGtypResTpOutP(nm any, stk any, n any) any {
	if (stk == nil) {
		return nil
	} else if (n > (4 * xaGtypSizeLim())) {
		return true
	} else {
		it := alHead(stk)
		x := alHead(it)
		pol := alTail(it)
		rem := alTail(stk)
		if (pairp(x) == nil) {
			return xaGtypResTpOutP(nm, rem, (n + 1))
		} else if alEqual(alHead(x), "tp") {
			if ((!(alEq(pol, alSym("neg")))) && alEqual(xaGtypTpRootName(nth(1, x)), nm)) {
				return true
			} else {
				return xaGtypResTpOutP(nm, rem, (n + 1))
			}
		} else if alTruthy(xaStrIn(alHead(x), "uv", "eff")) {
			return xaGtypResTpOutP(nm, rem, (n + 1))
		} else if alEqual(alHead(x), "fn") {
			return xaGtypResTpOutP(
				nm,
				alCons(alCons(nth(2, x), pol), xaGtypRawPolPush(nth(1, x), xaGtypRawPolFlip(pol), rem)),
				(n + 1),
			)
		} else if (alEqual(alHead(x), "g") || alEqual(alHead(x), "m")) {
			lits := xaNthSafe(3, x)
			p1 := func() any { if alTruthy(xaStrIn(nth(1, x), "list", "vec", "pvec", "pair", "tuple", "map", "future")) { return pol }; return alSym("both") }()
			return xaGtypResTpOutP(
				nm,
				xaGtypRawPolPush(
					nth(2, x),
					p1,
					func() any { if pairp(lits) { return xaGtypRawPolPush(lits, p1, rem) }; return rem }(),
				),
				(n + 1),
			)
		} else if alEqual(alHead(x), "h") {
			lits := xaNthSafe(2, x)
			return xaGtypResTpOutP(
				nm,
				func() any { if pairp(lits) { return xaGtypRawPolPush(lits, pol, rem) }; return rem }(),
				(n + 1),
			)
		} else if (alEqual(alHead(x), "or") || alEqual(alHead(x), "values")) {
			return xaGtypResTpOutP(nm, xaGtypRawPolPush(nth(1, x), pol, rem), (n + 1))
		} else if alEqual(alHead(x), "?") {
			return xaGtypResTpOutP(nm, alCons(alCons(nth(1, x), pol), rem), (n + 1))
		} else if alEqual(alHead(x), "u") {
			return xaGtypResTpOutP(
				nm,
				alCons(alCons(nth(1, x), pol), alCons(alCons(nth(2, x), pol), rem)),
				(n + 1),
			)
		} else if alEqual(alHead(x), "vn") {
			return xaGtypResTpOutP(nm, alCons(alCons(nth(2, x), pol), rem), (n + 1))
		} else {
			return true
		}
	}
}

// Pushes each raw type of `xs` with polarity `pol` (`'pos`, `'neg` or `'both`) onto `rem`.
func xaGtypRawPolPush(xs any, pol any, rem any) any {
	if (pairp(xs) == nil) {
		return rem
	} else {
		return xaGtypRawPolPush(alTail(xs), pol, alCons(alCons(alHead(xs), pol), rem))
	}
}

// Flips a raw-type polarity across a function parameter (`'both` stays).
func xaGtypRawPolFlip(pol any) any {
	if alEq(pol, alSym("pos")) {
		return alSym("neg")
	} else if alEq(pol, alSym("neg")) {
		return alSym("pos")
	} else {
		return alSym("both")
	}
}

// True when type parameter `nm` occurs at a positive or invariant position of the `(raw-type . polarity)`
// worklist `stk`; a budget past 4x `xa-gtyp-size-lim` answers true (fails closed).
func xaGtypRawTpOutP(nm any, stk any, n any) any {
	if (stk == nil) {
		return nil
	} else if (n > (4 * xaGtypSizeLim())) {
		return true
	} else {
		it := alHead(stk)
		x := alHead(it)
		pol := alTail(it)
		rem := alTail(stk)
		if symbolp(x) {
			if ((!(x == nil)) && (!(alEq(pol, alSym("neg")))) && alEqual(stringDowncase(alStr(x)), nm)) {
				return true
			} else {
				return xaGtypRawTpOutP(nm, rem, (n + 1))
			}
		} else if ((pairp(x) == nil) || (xaProperListP(x) == nil)) {
			return xaGtypRawTpOutP(nm, rem, (n + 1))
		} else if (symbolp(alHead(x)) && alEqual(stringDowncase(alStr(alHead(x))), "fn")) {
			ps := xaNthSafe(1, x)
			return xaGtypRawTpOutP(
				nm,
				alCons(alCons(xaNthSafe(2, x), pol), func() any { if alTruthy(xaProperListP(ps)) { return xaGtypRawPolPush(ps, xaGtypRawPolFlip(pol), rem) }; return rem }()),
				(n + 1),
			)
		} else if (symbolp(alHead(x)) &&
			alTruthy(xaStrIn(
				stringDowncase(alStr(alHead(x))),
				"list",
				"vec",
				"pvec",
				"pair",
				"tuple",
				"?",
				"or",
				"values",
				"map",
				"future",
			))) {
			return xaGtypRawTpOutP(nm, xaGtypRawPolPush(alTail(x), pol, rem), (n + 1))
		} else {
			return xaGtypRawTpOutP(nm, xaGtypRawPolPush(x, alSym("both"), rem), (n + 1))
		}
	}
}

// True when every type-parameter name in `tps` is in AVL set `done`.
func xaGtypStrListInAvlP(tps any, done any) any {
	if (tps == nil) {
		return true
	} else if ((done == nil) || (xaSbHasP(alHead(tps), done) == nil)) {
		return nil
	} else {
		return xaGtypStrListInAvlP(alTail(tps), done)
	}
}

// Re-runs the generic checker over the body `frec` of `fn` with the type parameters in AVL set `tpavl` marked as
// claiming (`" ?efftp"`, seeded into the substitution by `xa-gtyp-init-dyn`), so a body casting an unknown value into
// one of them is refused, or with `neg` as owing a negative effect obligation (`" ?effntp"`), so a body letting one
// escape into `any` is refused. A generic declaring no result type is checked against the result inferred for its body
// (`grtbl`, its variables renamed apart by `xa-gtyp-fresh-uvs-eval`) unless that result is missing or widened. The set
// is also kept as `" ?efftp-active:<fn>"` (`" ?effntp-active:<fn>"`), so polymorphic recursion re-checks only when it
// marks a further parameter (at most `|tps|` nested re-checks per function and reading). Returns the sandbox work clock
// `w`, advanced by the re-check when `state` has a budget.
func xaGtypEffTpRecheck(fn any, frec any, ghit any, tpavl any, neg any, state any, w any) any {
	st0a := alVecRef(state, 3)
	funs := alVecRef(state, 1)
	grtbl := alVecRef(state, 5)
	wlim := alVecRef(state, 8)
	st0 := func() any {
		if alTruthy(neg) {
			return xaSbPut(
				" ?efftp",
				nil,
				xaSbPut(" ?effntp", tpavl, xaSbPut(alCat(" ?effntp-active:", fn), tpavl, st0a)),
			)
		} else {
			return xaSbPut(
				" ?effntp",
				nil,
				xaSbPut(" ?efftp", tpavl, xaSbPut(alCat(" ?efftp-active:", fn), tpavl, st0a)),
			)
		}
	}()
	rawps := alHead(ghit)
	fntps := xaSbGetVal(alCat(" ?gfntp:", fn), st0)
	sktmap := xaGtypRetOnlyTmap(
		fn,
		rawps,
		st0,
		func() any { if (fntps == nil) { return nil }; return xaGtypSkolemTmap(fntps, nil) }(),
	)
	ptypes := xaRestFixPtypes(fn, st0, xaGtypRawList(rawps, sktmap, st0, nil))
	dyni := xaGtypWithFn(fn, xaGtypInitDyn(st0, wlim, w))
	gret := func() any { if (alTail(ghit) == nil) { return xaSbGetVal(fn, grtbl) }; return nil }()
	gfr := func() any { if ((gret == nil) || alTruthy(xaGtypWidenedP(gret))) { return nil }; return xaGtypFreshUvsEval(gret, nil, nil, nil, alTail(dyni)) }()
	ret := func() any {
		if (!(alTail(ghit) == nil)) {
			return xaGtypRawEval(alTail(ghit), sktmap, st0, nil)
		} else if (gfr == nil) {
			return nil
		} else {
			return nth(0, gfr)
		}
	}()
	env0 := xaGtypEnvBindParams(nth(2, frec), ptypes, alCons(nil, nil))
	msets := xaSbGetVal(" ?gtyp-msets", st0)
	st := xaGtypMakeState(
		fn,
		funs,
		alVecRef(state, 2),
		st0,
		func() any { if (msets == nil) { return nil }; return alGet(msets, fn) }(),
		grtbl,
		nil,
		sktmap,
		wlim,
	)
	dyn0 := xaGtypChkLoop(
		xaGtypChkPushSeq(nth(3, frec), env0, ret, nil),
		st,
		func() any { if (gfr == nil) { return dyni }; return alCons(alHead(dyni), nth(2, gfr)) }(),
	)
	dyn := xaGtypEffTpDrain(st, dyn0)
	if (wlim == nil) {
		return w
	} else {
		return alTail(dyn)
	}
}

// At an instantiation `tmap` of generic module function `hn` with type parameters `tps`, re-checks the body
// (`xa-gtyp-eff-tp-recheck`) for the parameters a value can flow back through (`xa-gtyp-tp-out-filter`) that the
// instantiation binds to a claiming type (`xa-gtyp-eff-tp-bound`), and for every parameter it binds to a type owing a
// negative effect obligation (a value of it flows into the body, which must not hand it to `any`), each unless all of
// them are already active for `hn`. A body the module does not hold, as for a generic imported from a separately
// compiled unit, cannot be re-checked, so such an instantiation is refused (fail closed). Skipped while return types
// are inferred. Returns `dyn`, its work clock advanced in a sandbox.
func xaGtypEffTpChkCall(hn any, tps any, tmap any, state any, dyn any) any {
	if ((tps == nil) || (!(alVecRef(state, 6) == nil))) {
		return dyn
	} else {
		st0 := alVecRef(state, 3)
		ghit := xaSbGetVal(alCat(" ?gfn:", hn), st0)
		grhit := func() any { if ((ghit == nil) || (!(alTail(ghit) == nil))) { return nil }; return xaSbGetVal(hn, alVecRef(state, 5)) }()
		bound := func() any { if (ghit == nil) { return nil }; return xaGtypEffTpBound(xaGtypTpOutFilter(tps, ghit, grhit, nil), tmap, alHead(dyn), nil, nil) }()
		nbound := func() any { if (ghit == nil) { return nil }; return xaGtypEffTpBound(tps, tmap, alHead(dyn), nil, true) }()
		funs := alVecRef(state, 1)
		frec := func() any { if (funs == nil) { return nil }; return alGet(funs, hn) }()
		if ((bound == nil) && (nbound == nil)) {
			return dyn
		} else if ((frec == nil) || (nth(3, frec) == nil)) {
			panic(alCat("Capability error in ", alCat(alVecRef(state, 0), alCat(": generic ", alCat(hn, alCat(" is defined in a separately compiled unit, so its body cannot be re-checked for the ", "effect-carrying instantiation of its type parameters; compile the units together"))))))
		} else {
			return xaGtypEffTpRecheckIf(
				hn,
				frec,
				ghit,
				nbound,
				true,
				state,
				xaGtypEffTpRecheckIf(hn, frec, ghit, bound, nil, state, dyn),
			)
		}
	}
}

// Re-checks generic `hn` (`xa-gtyp-eff-tp-recheck`) with its type parameters `bound` marked claiming (`neg` nil) or
// as owing a negative obligation (`neg` t), unless all of them are already active for `hn` in that reading; a length
// or row variable instantiated under `xa-gtyp-lr-key` is marked by its own name, the one its body reads. Returns
// `dyn`, its work clock advanced in a sandbox.
func xaGtypEffTpRecheckIf(hn any, frec any, ghit any, bound0 any, neg any, state any, dyn any) any {
	if (bound0 == nil) {
		return dyn
	} else {
		bound := xaGtypLrPlainList(bound0, nil)
		prev := xaSbGetVal(
			alCat(func() any { if alTruthy(neg) { return " ?effntp-active:" }; return " ?efftp-active:" }(), hn),
			alVecRef(state, 3),
		)
		if alTruthy(xaGtypStrListInAvlP(bound, prev)) {
			return dyn
		} else {
			w := xaGtypEffTpRecheck(hn, frec, ghit, xaStrListToAvl(bound, prev), neg, state, alTail(dyn))
			if (alVecRef(state, 8) == nil) {
				return dyn
			} else {
				return alCons(alHead(dyn), w)
			}
		}
	}
}

// `dyn` with an instantiation `tmap` of generic `nm` (type parameters `tps`), a direct call or a first-class
// reference, recorded under `" ?efftp-refs"` in its substitution, so `xa-gtyp-eff-tp-drain` re-checks the body
// against the bindings the instantiation has once the enclosing body is fully unified: `(funcall sneak r1 r2)`
// binds `A` only after the reference is typed, and an empty `(vec)` argument may be bound to `(vec (Router !pure))`
// by a later use.
func xaGtypEffTpNoteRef(nm any, tps any, tmap any, state any, dyn any) any {
	if ((tps == nil) || (!(alVecRef(state, 6) == nil))) {
		return dyn
	} else {
		s0 := alHead(dyn)
		old := func() any { if (s0 == nil) { return nil }; return alGet(s0, " ?efftp-refs") }()
		return alCons(xaAvlPut(" ?efftp-refs", alCons([]any{nm, tps, tmap}, old), s0), alTail(dyn))
	}
}

// Re-checks every generic instantiation recorded in `dyn` (`xa-gtyp-eff-tp-note-ref`: direct calls and first-class
// references) against the bindings it has at the end of the enclosing body.
func xaGtypEffTpDrain(state any, dyn any) any {
	refs := func() any { if (alHead(dyn) == nil) { return nil }; return alGet(alHead(dyn), " ?efftp-refs") }()
	if ((refs == nil) || (!(alVecRef(state, 6) == nil))) {
		return dyn
	} else {
		return xaGtypEffTpDrainLoop(refs, state, dyn)
	}
}

// Worker of `xa-gtyp-eff-tp-drain`.
func xaGtypEffTpDrainLoop(refs any, state any, dyn any) any {
	if (refs == nil) {
		return dyn
	} else {
		r := alHead(refs)
		return xaGtypEffTpDrainLoop(
			alTail(refs),
			state,
			xaGtypEffTpChkCall(nth(0, r), nth(1, r), nth(2, r), state, dyn),
		)
	}
}

// The recorded generic references among `refs` whose instantiation shares a variable of a `let`-polymorphic
// binding (an unbound variable with id >= `bgid`, at any depth: `xa-gtyp-has-uv-ge-deep-p`), which
// `xa-gtyp-bind-val-type` keeps with the binding.
func xaGtypEffRefsGe(refs any, bgid any, subst any, acc any) any {
	if (refs == nil) {
		return acc
	} else {
		r := alHead(refs)
		return xaGtypEffRefsGe(
			alTail(refs),
			bgid,
			subst,
			func() any { if alTruthy(xaGtypHasUvGeDeepP(xaGtypTmapVals(nth(1, r), nth(2, r), nil), bgid, subst, 0)) { return alCons(r, acc) }; return acc }(),
		)
	}
}

// `xa-gtyp-has-uv-ge-p` over every constructor that can hold a variable, the literal element types of `"g"` and
// `"h"` terms and the element of a length-indexed vector (`(sneak (vec x x) z)` binds `A` to `("vn" "vec" x 2)`)
// included: true when a term of `stk` holds an unbound variable with id >= `min_gid`. A budget past 4x
// `xa-gtyp-size-lim` nodes answers true (fails closed).
func xaGtypHasUvGeDeepP(stk any, min_gid any, subst any, n any) any {
	if (stk == nil) {
		return nil
	} else {
		t0 := xaGtypDeref(alHead(stk), subst)
		rem := alTail(stk)
		if (n > (4 * xaGtypSizeLim())) {
			return true
		} else if (pairp(t0) == nil) {
			return xaGtypHasUvGeDeepP(rem, min_gid, subst, (n + 1))
		} else if alEqual(alHead(t0), "uv") {
			if (nth(1, t0) >= min_gid) {
				return true
			} else {
				return xaGtypHasUvGeDeepP(rem, min_gid, subst, (n + 1))
			}
		} else if (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m")) {
			lits := xaNthSafe(3, t0)
			return xaGtypHasUvGeDeepP(
				xaRevPrepend(
					nth(2, t0),
					func() any { if pairp(lits) { return xaRevPrepend(lits, rem) }; return rem }(),
				),
				min_gid,
				subst,
				(n + 1),
			)
		} else if alEqual(alHead(t0), "fn") {
			return xaGtypHasUvGeDeepP(alCons(nth(2, t0), xaRevPrepend(nth(1, t0), rem)), min_gid, subst, (n + 1))
		} else if alEqual(alHead(t0), "h") {
			lits := xaNthSafe(2, t0)
			return xaGtypHasUvGeDeepP(
				func() any { if pairp(lits) { return xaRevPrepend(lits, rem) }; return rem }(),
				min_gid,
				subst,
				(n + 1),
			)
		} else if (alEqual(alHead(t0), "or") || alEqual(alHead(t0), "values")) {
			return xaGtypHasUvGeDeepP(xaRevPrepend(nth(1, t0), rem), min_gid, subst, (n + 1))
		} else if alEqual(alHead(t0), "?") {
			return xaGtypHasUvGeDeepP(alCons(nth(1, t0), rem), min_gid, subst, (n + 1))
		} else if alEqual(alHead(t0), "u") {
			return xaGtypHasUvGeDeepP(alCons(nth(1, t0), alCons(nth(2, t0), rem)), min_gid, subst, (n + 1))
		} else if alEqual(alHead(t0), "vn") {
			return xaGtypHasUvGeDeepP(alCons(nth(2, t0), rem), min_gid, subst, (n + 1))
		} else {
			return xaGtypHasUvGeDeepP(rem, min_gid, subst, (n + 1))
		}
	}
}

// Values of `tmap` for the names `tps`.
func xaGtypTmapVals(tps any, tmap any, acc any) any {
	if (tps == nil) {
		return acc
	} else {
		h := xaAvlGet(alHead(tps), tmap)
		return xaGtypTmapVals(
			alTail(tps),
			tmap,
			func() any { if (h == nil) { return acc }; return alCons(alTail(h), acc) }(),
		)
	}
}

// Re-records the generic references `refs` a `let`-polymorphic binding kept for one use of it, renaming their
// instantiation variables through `uvmap` to the use's fresh copies.
func xaGtypEffRemapRefs(refs any, uvmap any, subst any, acc any) any {
	if (refs == nil) {
		return acc
	} else {
		r := alHead(refs)
		tps := nth(1, r)
		ntmap := xaGtypEffRemapTmap(tps, nth(2, r), uvmap, subst, nil)
		return xaGtypEffRemapRefs(alTail(refs), uvmap, subst, alCons([]any{nth(0, r), tps, ntmap}, acc))
	}
}

// Renames each type parameter's binding in `tmap` through `uvmap` (keys are printed variable ids) at any depth
// (`xa-gtyp-uv-rename`): `(sneak (list x) z)` in a `let`-polymorphic lambda binds `A` to `("g" "list" (x))`, whose
// `x` must become the use's fresh copy too, or the use's bindings never reach the re-check.
func xaGtypEffRemapTmap(tps any, tmap any, uvmap any, subst any, acc any) any {
	if (tps == nil) {
		return acc
	} else {
		k := alHead(tps)
		h := xaAvlGet(k, tmap)
		nv := func() any { if (h == nil) { return nil }; return xaGtypUvRename(alTail(h), uvmap, subst) }()
		return xaGtypEffRemapTmap(alTail(tps), tmap, uvmap, subst, xaAvlPut(k, nv, acc))
	}
}

// Type `t0`, resolved under `subst`, with every unbound unification variable that `uvmap` renames (keys are printed
// variable ids) replaced by its copy wherever it occurs: the renamings are added to `subst` as bindings of the old
// variables (`xa-gtyp-uv-ren-subst`), which `xa-gtyp-resolve-eval` then substitutes through every constructor.
func xaGtypUvRename(t0 any, uvmap any, subst any) any {
	if (t0 == nil) {
		return nil
	} else {
		return xaGtypResolveEval(t0, xaGtypUvRenSubst([]any{t0}, uvmap, subst, subst, 0), nil)
	}
}

// `ren` (initially `subst`) extended with a binding of each unbound variable reachable from the terms of `stk`
// under `subst` that `uvmap` renames, to its copy (bounded by 4x `xa-gtyp-size-lim` visited nodes).
func xaGtypUvRenSubst(stk any, uvmap any, subst any, ren any, n any) any {
	if (stk == nil) {
		return ren
	} else {
		_c := xaGtypSizeChk(n, (4 * xaGtypSizeLim()))
		t0 := xaGtypDeref(alHead(stk), subst)
		rem := alTail(stk)
		if (pairp(t0) == nil) {
			return xaGtypUvRenSubst(rem, uvmap, subst, ren, (n + 1))
		} else if alEqual(alHead(t0), "uv") {
			uh := xaAvlGet(alStr(nth(1, t0)), uvmap)
			return xaGtypUvRenSubst(
				rem,
				uvmap,
				subst,
				func() any { if (uh == nil) { return ren }; return xaAvlPut(xaGtypUvKey(nth(1, t0)), alTail(uh), ren) }(),
				(n + 1),
			)
		} else if (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m")) {
			lits := xaNthSafe(3, t0)
			return xaGtypUvRenSubst(
				xaRevPrepend(
					nth(2, t0),
					func() any { if pairp(lits) { return xaRevPrepend(lits, rem) }; return rem }(),
				),
				uvmap,
				subst,
				ren,
				(n + 1),
			)
		} else if alEqual(alHead(t0), "fn") {
			return xaGtypUvRenSubst(alCons(nth(2, t0), xaRevPrepend(nth(1, t0), rem)), uvmap, subst, ren, (n + 1))
		} else if alEqual(alHead(t0), "h") {
			lits := xaNthSafe(2, t0)
			return xaGtypUvRenSubst(
				func() any { if pairp(lits) { return xaRevPrepend(lits, rem) }; return rem }(),
				uvmap,
				subst,
				ren,
				(n + 1),
			)
		} else if (alEqual(alHead(t0), "or") || alEqual(alHead(t0), "values")) {
			return xaGtypUvRenSubst(xaRevPrepend(nth(1, t0), rem), uvmap, subst, ren, (n + 1))
		} else if alEqual(alHead(t0), "?") {
			return xaGtypUvRenSubst(alCons(nth(1, t0), rem), uvmap, subst, ren, (n + 1))
		} else if alEqual(alHead(t0), "u") {
			return xaGtypUvRenSubst(alCons(nth(1, t0), alCons(nth(2, t0), rem)), uvmap, subst, ren, (n + 1))
		} else if alEqual(alHead(t0), "vn") {
			return xaGtypUvRenSubst(alCons(nth(2, t0), rem), uvmap, subst, ren, (n + 1))
		} else {
			return xaGtypUvRenSubst(rem, uvmap, subst, ren, (n + 1))
		}
	}
}

// Pushes `(src . target_i)` pairs for every expected slot in `ys`, so one actual element type is checked
// against each slot of a wider expected tuple (`(vec T N)` widening to an N-slot tuple).
func xaGtypPushOneToAll(src any, ys any, stk any) any {
	if (ys == nil) {
		return stk
	} else {
		return xaGtypPushOneToAll(src, alTail(ys), alCons(alCons(src, alHead(ys)), stk))
	}
}

// Pushes `(elem_i . target)` pairs for every element of `xs` onto constraint stack `stk` (used for tuple-to-vec checks).
func xaGtypPushAllToOne(xs any, target any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaGtypPushAllToOne(alTail(xs), target, alCons(alCons(alHead(xs), target), stk))
	}
}

// Tests whether a type term is a `vecp`-refined rigid type parameter `("tp" name "vec")`.
func xaGtypVecTpP(tp any) any {
	return alEqual(xaGtypTpRefKind(tp), "vec")
}

// Tests if a type requires only the outer vector kind and makes no claim about its elements.
func xaGtypVecAnyP(tp any, subst any) any {
	return (alEqual(tp, "vec") ||
		(pairp(tp) &&
			alEqual(alHead(tp), "g") &&
			alEqual(nth(1, tp), "vec") &&
			(xaGtypDeref(alHead(nth(2, tp)), subst) == nil)))
}

// Reports whether a type term contains any flow-refined rigid parameter `("tp" name kind)` or a
// heterogeneous list type that records its element types.
func xaGtypHasVecTpP(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		t0 := alHead(stk)
		rem := alTail(stk)
		if (!pairp(t0)) {
			return xaGtypHasVecTpP(rem)
		} else if (!(xaGtypTpRefKind(t0) == nil)) {
			return true
		} else if (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m")) {
			s1 := xaRevPrepend(nth(2, t0), rem)
			lits := xaNthSafe(3, t0)
			s2 := func() any { if pairp(lits) { return xaRevPrepend(lits, s1) }; return s1 }()
			return xaGtypHasVecTpP(s2)
		} else if alEqual(alHead(t0), "h") {
			lits := xaNthSafe(2, t0)
			if (pairp(lits) == nil) {
				return xaGtypHasVecTpP(rem)
			} else if alEqual(nth(1, t0), "list") {
				return true
			} else {
				return xaGtypHasVecTpP(xaRevPrepend(lits, rem))
			}
		} else if alEqual(alHead(t0), "values") {
			return xaGtypHasVecTpP(xaRevPrepend(nth(1, t0), rem))
		} else if alEqual(alHead(t0), "or") {
			return xaGtypHasVecTpP(xaRevPrepend(nth(1, t0), rem))
		} else if alEqual(alHead(t0), "?") {
			return xaGtypHasVecTpP(alCons(nth(1, t0), rem))
		} else if alEqual(alHead(t0), "fn") {
			return xaGtypHasVecTpP(alCons(nth(2, t0), xaRevPrepend(nth(1, t0), rem)))
		} else if alEqual(alHead(t0), "u") {
			return xaGtypHasVecTpP(alCons(nth(1, t0), alCons(nth(2, t0), rem)))
		} else if alEqual(alHead(t0), "vn") {
			return xaGtypHasVecTpP(alCons(nth(2, t0), rem))
		} else {
			return xaGtypHasVecTpP(rem)
		}
	}
}

// Explicit-stack worker replacing every flow-refined `("tp" name kind)` with `("tp" name)` inside a compound type
// term and dropping the recorded element types of heterogeneous lists, preserving `"fn"` effect annotations, `"?"` /
// `"values"` flags, and `"g"` / `"h"` vector literal slot lists.
func xaGtypStripVecTpEv(t0 any, kstk any) any {
	if (!pairp(t0)) {
		return xaGtypStripVecTpCont(t0, kstk)
	} else if (!(xaGtypTpRefKind(t0) == nil)) {
		return xaGtypStripVecTpCont([]any{"tp", nth(1, t0)}, kstk)
	} else if (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m")) {
		as := nth(2, t0)
		lits := xaNthSafe(3, t0)
		if (as == nil) {
			if pairp(lits) {
				return xaGtypStripVecTpEv(
					alHead(lits),
					alCons([]any{7, alHead(t0), nth(1, t0), nil, nil, alTail(lits)}, kstk),
				)
			} else {
				return xaGtypStripVecTpCont(t0, kstk)
			}
		} else {
			return xaGtypStripVecTpEv(
				alHead(as),
				alCons([]any{0, alHead(t0), nth(1, t0), nil, alTail(as), lits}, kstk),
			)
		}
	} else if (alEqual(alHead(t0), "h") && alEqual(nth(1, t0), "list")) {
		return xaGtypStripVecTpCont(xaGtypStripHetList(t0), kstk)
	} else if (alEqual(alHead(t0), "h") && pairp(xaNthSafe(2, t0))) {
		lits := nth(2, t0)
		return xaGtypStripVecTpEv(
			alHead(lits),
			alCons([]any{8, nth(1, t0), nil, alTail(lits), xaGtypHetObl(t0)}, kstk),
		)
	} else if (alEqual(alHead(t0), "values") && pairp(nth(1, t0))) {
		ts := nth(1, t0)
		expl := xaNthSafe(2, t0)
		return xaGtypStripVecTpEv(alHead(ts), alCons([]any{5, nil, alTail(ts), expl}, kstk))
	} else if alTruthy(xaGtypOrP(t0)) {
		ms := nth(1, t0)
		return xaGtypStripVecTpEv(alHead(ms), alCons([]any{9, nil, alTail(ms), xaNthSafe(2, t0)}, kstk))
	} else if alEqual(alHead(t0), "?") {
		return xaGtypStripVecTpEv(nth(1, t0), alCons([]any{6, xaNthSafe(2, t0)}, kstk))
	} else if alEqual(alHead(t0), "fn") {
		ps := nth(1, t0)
		rt := nth(2, t0)
		feff := xaGtypFnEff(t0)
		if (ps == nil) {
			return xaGtypStripVecTpEv(rt, alCons([]any{2, nil, feff}, kstk))
		} else {
			return xaGtypStripVecTpEv(alHead(ps), alCons([]any{1, nil, alTail(ps), rt, feff}, kstk))
		}
	} else if alEqual(alHead(t0), "u") {
		return xaGtypStripVecTpEv(nth(1, t0), alCons([]any{3, nth(2, t0)}, kstk))
	} else if alEqual(alHead(t0), "vn") {
		return xaGtypStripVecTpEv(
			nth(2, t0),
			alCons([]any{10, nth(1, t0), nth(3, t0), xaNthSafe(4, t0)}, kstk),
		)
	} else {
		return xaGtypStripVecTpCont(t0, kstk)
	}
}

// Continuation dispatcher for `xa-gtyp-strip-vec-tp-ev`.
func xaGtypStripVecTpCont(val any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			ndone := alCons(val, nth(3, fr))
			rest := nth(4, fr)
			lits := nth(5, fr)
			if (rest == nil) {
				rargs := reverse(ndone)
				if pairp(lits) {
					return xaGtypStripVecTpEv(
						alHead(lits),
						alCons([]any{7, nth(1, fr), nth(2, fr), rargs, nil, alTail(lits)}, rem),
					)
				} else if (!(lits == nil)) {
					return xaGtypStripVecTpCont([]any{nth(1, fr), nth(2, fr), rargs, lits}, rem)
				} else {
					return xaGtypStripVecTpCont([]any{nth(1, fr), nth(2, fr), rargs}, rem)
				}
			} else {
				return xaGtypStripVecTpEv(
					alHead(rest),
					alCons([]any{0, nth(1, fr), nth(2, fr), ndone, alTail(rest), lits}, rem),
				)
			}
		} else if alEqual(kind, 1) {
			ndone := alCons(val, nth(1, fr))
			rest := nth(2, fr)
			if (rest == nil) {
				return xaGtypStripVecTpEv(nth(3, fr), alCons([]any{2, reverse(ndone), nth(4, fr)}, rem))
			} else {
				return xaGtypStripVecTpEv(
					alHead(rest),
					alCons([]any{1, ndone, alTail(rest), nth(3, fr), nth(4, fr)}, rem),
				)
			}
		} else if alEqual(kind, 2) {
			return xaGtypStripVecTpCont(xaGtypMkFn(nth(1, fr), val, nth(2, fr)), rem)
		} else if alEqual(kind, 3) {
			return xaGtypStripVecTpEv(nth(1, fr), alCons([]any{4, val}, rem))
		} else if alEqual(kind, 4) {
			return xaGtypStripVecTpCont([]any{"u", nth(1, fr), val}, rem)
		} else if alEqual(kind, 5) {
			ndone := alCons(val, nth(1, fr))
			rest := nth(2, fr)
			expl := nth(3, fr)
			if (rest == nil) {
				return xaGtypStripVecTpCont(
					func() any { if alTruthy(expl) { return []any{"values", reverse(ndone), true} }; return []any{"values", reverse(ndone)} }(),
					rem,
				)
			} else {
				return xaGtypStripVecTpEv(alHead(rest), alCons([]any{5, ndone, alTail(rest), expl}, rem))
			}
		} else if alEqual(kind, 6) {
			return xaGtypStripVecTpCont(xaGtypMkOptK(val, nth(1, fr)), rem)
		} else if alEqual(kind, 7) {
			ndone := alCons(val, nth(4, fr))
			rest := nth(5, fr)
			if (rest == nil) {
				return xaGtypStripVecTpCont([]any{nth(1, fr), nth(2, fr), nth(3, fr), reverse(ndone)}, rem)
			} else {
				return xaGtypStripVecTpEv(
					alHead(rest),
					alCons([]any{7, nth(1, fr), nth(2, fr), nth(3, fr), ndone, alTail(rest)}, rem),
				)
			}
		} else if alEqual(kind, 9) {
			ndone := alCons(val, nth(1, fr))
			rest := nth(2, fr)
			inf := nth(3, fr)
			if (rest == nil) {
				return xaGtypStripVecTpCont(xaGtypMkOrK(reverse(ndone), inf), rem)
			} else {
				return xaGtypStripVecTpEv(alHead(rest), alCons([]any{9, ndone, alTail(rest), inf}, rem))
			}
		} else if alEqual(kind, 10) {
			return xaGtypStripVecTpCont(xaGtypMkVnK(nth(1, fr), val, nth(2, fr), nth(3, fr)), rem)
		} else {
			ndone := alCons(val, nth(2, fr))
			rest := nth(3, fr)
			if (rest == nil) {
				return xaGtypStripVecTpCont(xaGtypMkH(nth(1, fr), reverse(ndone), nth(4, fr)), rem)
			} else {
				return xaGtypStripVecTpEv(
					alHead(rest),
					alCons([]any{8, nth(1, fr), ndone, alTail(rest), nth(4, fr)}, rem),
				)
			}
		}
	}
}

// Strips flow-sensitive predicate refinements from rigid `"tp"` parameters before storing into `subst` or containers,
// together with the element types a heterogeneous list literal records: a type variable or container slot
// may later hold other lists, which those element types would not cover. The obligations stay (slot 3).
func xaGtypStripVecTp(tp any) any {
	if (!pairp(tp)) {
		return tp
	} else if (alEqual(alHead(tp), "h") && alEqual(nth(1, tp), "list")) {
		if (alTail(alTail(tp)) == nil) {
			return tp
		} else {
			return xaGtypStripHetList(tp)
		}
	} else if (!(xaGtypTpRefKind(tp) == nil)) {
		return []any{"tp", nth(1, tp)}
	} else if alTruthy(xaGtypHasVecTpP([]any{tp})) {
		return xaGtypStripVecTpEv(tp, nil)
	} else {
		return tp
	}
}

// Element-less form of a heterogeneous list type `h` for a type-variable or container slot: its recorded element
// types go, but the obligations it owes stay as slot 3 (`xa-gtyp-het-own-obl`).
func xaGtypStripHetList(h any) any {
	return xaGtypMkH("list", nil, xaGtypHetOwnObl(h, nil))
}

// Explicit-stack HM + gradual + subtyping unifier (`car` = actual, `cdr` = expected) supporting `any`, `"nil"`,
// nullable `"?"`, `"values"`, `"tuple"`, `"future"`, `"fn"` sub-effecting, `"uv"`, `"tp"`, structs, and `"h"`.
func xaGtypUnifyLoop(stk any, subst any) any {
	return xaGtypUnifyLoopN(stk, subst, 0)
}

// Worker of `xa-gtyp-unify-loop` threading the processed-pair count `n` (bounded by 4x `xa-gtyp-size-lim`); a uv
// unified with a heterogeneous slot `"__het__"` binds to `any`, so the marker never escapes as a type. Gradual
// `any`, bare `fn` and bare container names stay compatible with everything except a definite effect claim. A bound
// uv whose binding has a bottom slot is rebound once a pair puts a type against that slot (`xa-gtyp-bot-rebind-p`), and
// a heterogeneous vector literal type's recorded slots take in only matching slots (`xa-gtyp-unify-het-slots`).
func xaGtypUnifyLoopN(stk any, subst any, n0 any) any {
	if (stk == nil) {
		return alCons(true, subst)
	} else {
		pr := alHead(stk)
		rem := alTail(stk)
		n := (n0 + 1)
		_c := xaGtypSizeChkIn(n, (4 * xaGtypSizeLim()), subst)
		t1 := xaGtypDeref(alHead(pr), subst)
		t2 := xaGtypDeref(alTail(pr), subst)
		if alEq(t1, alSym("xa-gtyp-inv-recheck")) {
			if alTruthy(xaGtypInvArgsClaimOkP(nth(0, t2), nth(1, t2), nth(2, t2), nth(3, t2), subst)) {
				return xaGtypUnifyLoopN(rem, subst, n)
			} else {
				return alCons(nil, subst)
			}
		} else if alEq(t1, alSym("xa-gtyp-bot-rebind")) {
			key := xaGtypUvKey(nth(1, t2))
			nb := xaGtypResolveEval(xaGtypBotNarrow(nth(2, t2), nth(3, t2), subst), subst, nil)
			s1 := xaAvlPut(key, nb, subst)
			return xaGtypUnifyLoopN(
				rem,
				func() any { if alTruthy(xaGtypHasBotP(nb, s1)) { return xaGtypRigidMark(key, s1) }; return s1 }(),
				n,
			)
		} else if ((!(alEqual(t1, "__err__"))) &&
			(!(pairp(t1) && alEqual(alHead(t1), "uv"))) &&
			(!(xaGtypFlexBotKey(alTail(pr), subst) == nil)) &&
			(xaGtypOccursP(nth(1, xaGtypUvChainEnd(alTail(pr), subst)), []any{t1}, subst) == nil)) {
			key := xaGtypFlexBotKey(alTail(pr), subst)
			nb := xaGtypResolveEval(xaGtypBotFill(t1, t2, subst), subst, nil)
			return xaGtypUnifyLoopN(alCons(alCons(t1, nb), rem), xaAvlPut(key, nb, subst), n)
		} else if (pairp(alTail(pr)) &&
			alEqual(alHead(alTail(pr)), "uv") &&
			alTruthy(xaGtypRigidRawP(alTail(pr), subst)) &&
			alTruthy(xaGtypBotSinkBadP(t1, t2, subst))) {
			return alCons(nil, subst)
		} else if alTruthy(xaGtypBotRebindP(alHead(pr), t2, t1, subst)) {
			return xaGtypUnifyLoopN(alCons(alCons(t1, t2), xaGtypBotRebindPush(pr, t1, t2, subst, rem)), subst, n)
		} else if alEq(t1, alSym("xa-gtyp-eff-cov")) {
			return xaGtypUnifyEffCov(t2, rem, subst, n)
		} else if ((t1 == nil) &&
			(!(t2 == nil)) &&
			(!(pairp(t2) && alEqual(alHead(t2), "eff"))) &&
			alTruthy(xaGtypEffCastBadP(t2, xaGtypAbsorbUnkDeep(alTail(pr), subst)))) {
			return alCons(nil, subst)
		} else if ((t2 == nil) &&
			pairp(t1) &&
			alEqual(alHead(t1), "eff") &&
			(xaGtypEvarsHasEuvP(nth(2, t1)) == nil)) {
			return alCons(nil, subst)
		} else if ((t2 == nil) && alTruthy(xaGtypEffClaimNegP(t1, subst))) {
			return alCons(nil, subst)
		} else if ((t1 == nil) && alTruthy(xaGtrecTopRecP(t2, subst))) {
			return alCons(nil, subst)
		} else if ((t1 == nil) &&
			pairp(t2) &&
			alEqual(alHead(t2), "uv") &&
			(alTruthy(xaGtypJaP(xaGtypDerefRaw(alHead(pr), subst))) ||
				alTruthy(xaGtypEaP(xaGtypDerefRaw(alHead(pr), subst))))) {
			return xaGtypUnifyLoopN(
				rem,
				xaAvlPut(xaGtypUvKey(nth(1, t2)), xaGtypDerefRaw(alHead(pr), subst), subst),
				n,
			)
		} else if ((t1 == nil) && pairp(t2) && (!(alEqual(alHead(t2), "eff")))) {
			return xaGtypUnifyLoopN(rem, xaGtypAbsorbUnkDeep(alTail(pr), subst), n)
		} else if (alEqual(t2, "__err__") && pairp(t1) && alEqual(alHead(t1), "uv")) {
			return xaGtypUnifyLoopN(rem, xaAvlPut(xaGtypUvKey(nth(1, t1)), "__err__", subst), n)
		} else if ((t1 == nil) || (t2 == nil) || alEqual(t1, "__err__") || alEqual(t2, "__err__")) {
			return xaGtypUnifyLoopN(rem, subst, n)
		} else if (pairp(t1) && alEqual(alHead(t1), "uv")) {
			return xaGtypUnifyUvT1(t1, t2, rem, subst, n)
		} else if (pairp(t2) && alEqual(alHead(t2), "uv")) {
			return xaGtypUnifyUvT2(t1, t2, rem, subst, n)
		} else if alEqual(t1, "nil") {
			return xaGtypUnifyNilT1(t2, rem, subst, n)
		} else if alEqual(t2, "nil") {
			return alCons(nil, subst)
		} else if (pairp(t2) && alEqual(alHead(t2), "?")) {
			if (pairp(t1) && alEqual(alHead(t1), "?")) {
				return xaGtypUnifyLoopN(alCons(alCons(nth(1, t1), nth(1, t2)), rem), subst, n)
			} else {
				return xaGtypUnifyLoopN(alCons(alCons(t1, nth(1, t2)), rem), subst, n)
			}
		} else if (pairp(t1) && alEqual(alHead(t1), "?")) {
			return alCons(nil, subst)
		} else if alTruthy(xaGtypOrP(t1)) {
			return xaGtypUnifyOrT1(t1, t2, rem, subst, n)
		} else if alTruthy(xaGtypOrP(t2)) {
			return xaGtypUnifyOrT2(t1, t2, rem, subst, n)
		} else if (pairp(t1) && alEqual(alHead(t1), "eff") && pairp(t2) && alEqual(alHead(t2), "eff")) {
			if (alTruthy(xaGtypEffSubP(t1, t2)) && alTruthy(xaGtypEffSubP(t2, t1))) {
				return xaGtypUnifyLoopN(rem, subst, n)
			} else {
				return alCons(nil, subst)
			}
		} else if ((pairp(t1) && alEqual(alHead(t1), "eff")) || (pairp(t2) && alEqual(alHead(t2), "eff"))) {
			return alCons(nil, subst)
		} else if (alTruthy(xaGtypVnP(t1)) || alTruthy(xaGtypVnP(t2))) {
			r := xaGtypUnifyVn(t1, t2, rem, subst, n)
			if alTruthy(alHead(r)) {
				return r
			} else {
				return alCons(nil, subst)
			}
		} else if (pairp(t1) && alEqual(alHead(t1), "values") && pairp(t2) && alEqual(alHead(t2), "values")) {
			if alEqual(xaListLen(nth(1, t1)), xaListLen(nth(1, t2))) {
				return xaGtypUnifyLoopN(xaGtypPushPairs(nth(1, t1), nth(1, t2), rem), subst, n)
			} else {
				return alCons(nil, subst)
			}
		} else if ((pairp(t1) && alEqual(alHead(t1), "values")) || (pairp(t2) && alEqual(alHead(t2), "values"))) {
			return alCons(nil, subst)
		} else if (alTruthy(xaGtrecTermP(t1)) || alTruthy(xaGtrecTermP(t2))) {
			return xaGtrecUnify(t1, t2, rem, subst, n)
		} else if (stringp(t1) && stringp(t2)) {
			return xaGtypUnifyStrs(t1, t2, rem, subst, n)
		} else if (pairp(t1) && alEqual(alHead(t1), "h") && pairp(t2) && alEqual(alHead(t2), "h")) {
			return xaGtypUnifyHH(t1, t2, rem, subst, n)
		} else if (pairp(t1) && alEqual(alHead(t1), "h") && stringp(t2)) {
			if (alTruthy(xaGtypHetCompatStrP(t1, t2)) && (xaGtypEffClaimNegP(t1, subst) == nil)) {
				return xaGtypUnifyLoopN(rem, subst, n)
			} else {
				return alCons(nil, subst)
			}
		} else if (stringp(t1) && pairp(t2) && alEqual(alHead(t2), "h")) {
			return xaGtypUnifyStrH(t1, t2, rem, subst, n)
		} else if (pairp(t1) && alEqual(alHead(t1), "h") && pairp(t2) && alEqual(alHead(t2), "g")) {
			return xaGtypUnifyHG(t1, t2, rem, subst, n)
		} else if (pairp(t1) && alEqual(alHead(t1), "g") && pairp(t2) && alEqual(alHead(t2), "h")) {
			return xaGtypUnifyGH(t1, t2, rem, subst, n)
		} else if (pairp(t1) && (alEqual(alHead(t1), "g") || alEqual(alHead(t1), "m")) && stringp(t2)) {
			if (alTruthy(xaGtypGradualCompatP(t1, t2)) && (xaGtypEraseNegP(t1, subst) == nil)) {
				return xaGtypUnifyLoopN(rem, subst, n)
			} else {
				return alCons(nil, subst)
			}
		} else if (stringp(t1) && pairp(t2) && (alEqual(alHead(t2), "g") || alEqual(alHead(t2), "m"))) {
			if (alTruthy(xaGtypGradualCompatP(t2, t1)) && (xaGtypEffCastBadP(t2, subst) == nil)) {
				return xaGtypUnifyLoopN(rem, xaGtypAbsorbUnkDeep(t2, subst), n)
			} else {
				return alCons(nil, subst)
			}
		} else if (pairp(t1) && alEqual(alHead(t1), "u")) {
			return xaGtypUnifyLoopN(alCons(alCons(nth(1, t1), t2), alCons(alCons(nth(2, t1), t2), rem)), subst, n)
		} else if (pairp(t2) && alEqual(alHead(t2), "u")) {
			return xaGtypUnifyLoopN(alCons(alCons(t1, nth(1, t2)), alCons(alCons(t1, nth(2, t2)), rem)), subst, n)
		} else if ((pairp(t1) && alEqual(alHead(t1), "fn")) || (pairp(t2) && alEqual(alHead(t2), "fn"))) {
			return xaGtypUnifyFn(t1, t2, rem, subst, n)
		} else if (pairp(t1) && pairp(t2) && alEqual(alHead(t1), "tp") && alEqual(alHead(t2), "tp")) {
			if alEqual(nth(1, t1), nth(1, t2)) {
				return xaGtypUnifyLoopN(rem, subst, n)
			} else {
				return alCons(nil, subst)
			}
		} else if (pairp(t1) &&
			pairp(t2) &&
			(alEqual(alHead(t1), "g") || alEqual(alHead(t1), "m")) &&
			(alEqual(alHead(t2), "g") || alEqual(alHead(t2), "m"))) {
			return xaGtypUnifyGmGm(t1, t2, rem, subst, n)
		} else {
			return alCons(nil, subst)
		}
	}
}

// `unify-loop-n` uv-left arm: binds a free unification variable to `t2`, intercepts `uv == uv`, `__het__` erasure, and
// the occurs check that would create a cyclic substitution.
// local
func xaGtypUnifyUvT1(t1 any, t2 any, rem any, subst any, n any) any {
	if (pairp(t2) && alEqual(alHead(t2), "uv") && alEqual(nth(1, t1), nth(1, t2))) {
		return xaGtypUnifyLoopN(rem, subst, n)
	} else if alEqual(t2, "__het__") {
		return xaGtypUnifyLoopN(rem, xaAvlPut(xaGtypUvKey(nth(1, t1)), nil, subst), n)
	} else if alTruthy(xaGtypOccursP(nth(1, t1), []any{t2}, subst)) {
		return alCons(nil, subst)
	} else {
		s1 := xaAvlPut(xaGtypUvKey(nth(1, t1)), xaGtypStripVecTp(t2), subst)
		return xaGtypUnifyLoopN(
			rem,
			func() any { if alTruthy(xaGtypHasBotP(t2, subst)) { return xaGtypRigidMark(xaGtypUvKey(nth(1, t1)), s1) }; return s1 }(),
			n,
		)
	}
}

// `unify-loop-n` uv-right arm: binds a free unification variable to `t1`, intercepting `__het__` and occurs.
// local
func xaGtypUnifyUvT2(t1 any, t2 any, rem any, subst any, n any) any {
	if alEqual(t1, "__het__") {
		return xaGtypUnifyLoopN(rem, xaAvlPut(xaGtypUvKey(nth(1, t2)), nil, subst), n)
	} else if alTruthy(xaGtypOccursP(nth(1, t2), []any{t1}, subst)) {
		return alCons(nil, subst)
	} else {
		return xaGtypUnifyLoopN(
			rem,
			xaAvlPut(
				xaGtypUvKey(nth(1, t2)),
				xaGtrecBindWiden(xaSymWidenDeep(xaGtypStripVecTp(t1)), subst),
				subst,
			),
			n,
		)
	}
}

// `unify-loop-n` `nil`-left arm: `nil` accepts `nil`/`bool`/`list`/`(? T)`/`list`-head generic/`(u ...)` union/`(or ...)` carrying nil; fails otherwise.
// local
func xaGtypUnifyNilT1(t2 any, rem any, subst any, n any) any {
	if (alEqual(t2, "nil") || alEqual(t2, "bool") || alEqual(t2, "list")) {
		return xaGtypUnifyLoopN(rem, subst, n)
	} else if (pairp(t2) && alEqual(alHead(t2), "?")) {
		return xaGtypUnifyLoopN(rem, xaVluTxAbsorbType(nth(1, t2), subst), n)
	} else if (pairp(t2) &&
		(alEqual(alHead(t2), "g") || alEqual(alHead(t2), "h")) &&
		alEqual(nth(1, t2), "list")) {
		return xaGtypUnifyLoopN(rem, subst, n)
	} else if (pairp(t2) && alEqual(alHead(t2), "u")) {
		return xaGtypUnifyLoopN(
			alCons(alCons("nil", nth(1, t2)), alCons(alCons("nil", nth(2, t2)), rem)),
			subst,
			n,
		)
	} else if alTruthy(xaGtypOrP(t2)) {
		if alTruthy(xaGtypOrNilOkP(nth(1, t2))) {
			return xaGtypUnifyLoopN(rem, subst, n)
		} else {
			return alCons(nil, subst)
		}
	} else {
		return alCons(nil, subst)
	}
}

// `unify-loop-n` `(or ...)`-left arm: unifies each `t1` member against `t2` (member-wise when `t2` is also `(or ...)`).
// local
func xaGtypUnifyOrT1(t1 any, t2 any, rem any, subst any, n any) any {
	if alTruthy(xaGtypOrP(t2)) {
		r := xaGtypUnifyOrAll(nth(1, t1), nth(1, t2), subst, n)
		if alTruthy(alHead(r)) {
			return xaGtypUnifyLoopN(rem, alTail(r), n)
		} else {
			return alCons(nil, subst)
		}
	} else {
		r := xaGtypUnifyOrEvery(nth(1, t1), t2, subst, n)
		if alTruthy(alHead(r)) {
			return xaGtypUnifyLoopN(rem, alTail(r), n)
		} else {
			return alCons(nil, subst)
		}
	}
}

// `unify-loop-n` `(or ...)`-right arm: `t1` only needs to match one member of `t2`'s union.
// local
func xaGtypUnifyOrT2(t1 any, t2 any, rem any, subst any, n any) any {
	r := xaGtypUnifyOrSome(t1, nth(1, t2), subst, n)
	if alTruthy(alHead(r)) {
		return xaGtypUnifyLoopN(rem, alTail(r), n)
	} else {
		return alCons(nil, subst)
	}
}

// `unify-loop-n` bare-name/bare-name arm: identical, numeric-widenable, symbol-widenable, or the handful of accepted
// vec/struct, list/pair relations unify; a bare `vec` never satisfies a struct's own field claims, and a struct owing
// a negative effect obligation never passes for a bare `vec` (whose reads are `any`).
// local
func xaGtypUnifyStrs(t1 any, t2 any, rem any, subst any, n any) any {
	if alEqual(t1, t2) {
		return xaGtypUnifyLoopN(rem, subst, n)
	} else if alTruthy(xaGtypNumWidenOkP(t1, t2)) {
		return xaGtypUnifyLoopN(rem, subst, n)
	} else if (alEqual(t1, "i64b") &&
		(xaGtypSubstStrictP(subst) == nil) &&
		(xaNtCodeP(t2) == nil) &&
		(xaGtypEffCastBadP(t2, subst) == nil)) {
		return xaGtypUnifyLoopN(rem, subst, n)
	} else if alTruthy(xaSymWidenOkP(t1, t2)) {
		return xaGtypUnifyLoopN(rem, subst, n)
	} else if (alEqual(t1, "vec") && alTruthy(xaTypIsStructP(t2)) && alTruthy(xaGtypNomClaimP(t2, subst))) {
		return alCons(nil, subst)
	} else if (alEqual(t2, "vec") && alTruthy(xaTypIsStructP(t1)) && alTruthy(xaGtypNomNegclaimP(t1, subst))) {
		return alCons(nil, subst)
	} else if ((alTruthy(xaTypIsStructP(t1)) && alEqual(t2, "vec")) ||
		(alTruthy(xaTypIsStructP(t2)) && alEqual(t1, "vec")) ||
		(alEqual(t1, "list") && alEqual(t2, "pair")) ||
		(alEqual(t1, "pair") && alEqual(t2, "list"))) {
		return xaGtypUnifyLoopN(rem, subst, n)
	} else {
		return alCons(nil, subst)
	}
}

// `unify-loop-n` `h`/`h` arm: heterogeneous lists unify slot by slot or element by element; a mismatched head fails.
// local
func xaGtypUnifyHH(t1 any, t2 any, rem any, subst any, n any) any {
	if (alEqual(nth(1, t1), nth(1, t2)) == nil) {
		return alCons(nil, subst)
	} else if alTruthy(xaGtypHetVecSlotsP(t2)) {
		return xaGtypUnifyHetSlots(xaNthSafe(2, t1), t2, rem, subst, n)
	} else if (xaGtypHetListElemsP(t2) == nil) {
		return xaGtypUnifyLoopN(rem, subst, n)
	} else if alTruthy(xaGtypHetListElemsP(t1)) {
		r := xaGtypUnifyOrAll(nth(2, t1), nth(2, t2), subst, n)
		if alTruthy(alHead(r)) {
			return xaGtypUnifyLoopN(rem, alTail(r), n)
		} else {
			return alCons(nil, subst)
		}
	} else {
		return alCons(nil, subst)
	}
}

// `unify-loop-n` bare-name / `h` arm: accepts when compatible and fills slot-typed vectors.
// local
func xaGtypUnifyStrH(t1 any, t2 any, rem any, subst any, n any) any {
	if (xaGtypHetCompatStrP(t2, t1) == nil) {
		return alCons(nil, subst)
	} else if alTruthy(xaGtypHetVecSlotsP(t2)) {
		return xaGtypUnifyHetSlots(nil, t2, rem, subst, n)
	} else {
		return xaGtypUnifyLoopN(rem, subst, n)
	}
}

// `unify-loop-n` `h` / `g` arm: vec-literal into tuple pushes per-slot pairs, a monomorphic element covers an
// `(or A B ...)` destination, and the compatible path checks each literal slot. A literal owing a negative effect
// obligation never meets an `any` element slot (`(list any)`, `(pair any any)`, `(vec any)`), which would erase it.
// local
func xaGtypUnifyHG(t1 any, t2 any, rem any, subst any, n any) any {
	if (alEqual(nth(1, t1), "vec") && alEqual(nth(1, t2), "tuple")) {
		lits := xaNthSafe(2, t1)
		es := nth(2, t2)
		if (pairp(lits) && alEqual(xaListLen(lits), xaListLen(es))) {
			return xaGtypUnifyLoopN(xaGtypPushPairs(lits, es, rem), subst, n)
		} else {
			return alCons(nil, subst)
		}
	} else if alTruthy(xaGtypHetOrElemP(t1, t2, subst)) {
		return xaGtypUnifyLoopN(xaGtypPushAllToOne(nth(2, t1), alHead(nth(2, t2)), rem), subst, n)
	} else if alTruthy(xaGtypHetCompatGP(t1, t2, subst)) {
		if pairp(xaNthSafe(3, t2)) {
			return xaGtypUnifyLitSlots(xaNthSafe(2, t1), nth(3, t2), t2, rem, subst, n)
		} else if alTruthy(xaGtypEffClaimNegP(t1, subst)) {
			return alCons(nil, subst)
		} else {
			return xaGtypUnifyLoopN(rem, subst, n)
		}
	} else {
		return alCons(nil, subst)
	}
}

// `unify-loop-n` `g` / `h` arm: fills slot-typed vectors when the generic shape is compatible.
// local
func xaGtypUnifyGH(t1 any, t2 any, rem any, subst any, n any) any {
	if (xaGtypHetCompatGP(t2, t1, subst) == nil) {
		return alCons(nil, subst)
	} else if alTruthy(xaGtypHetVecSlotsP(t2)) {
		return xaGtypUnifyHetSlots(xaNthSafe(3, t1), t2, rem, subst, n)
	} else {
		return xaGtypUnifyLoopN(rem, subst, n)
	}
}

// `unify-loop-n` `fn`/`fn` arm (merging the three fn-related dispatch cases): handles bare `fn` on either side
// (claim-neg check / absorb) and full `(fn ...)`/`(fn ...)` with contravariant param, covariant return, and `!e <= !e'`.
// local
func xaGtypUnifyFn(t1 any, t2 any, rem any, subst any, n any) any {
	if (pairp(t1) && alEqual(alHead(t1), "fn") && alEqual(t2, "fn")) {
		if alTruthy(xaGtypEffClaimNegP(t1, subst)) {
			return alCons(nil, subst)
		} else {
			return xaGtypUnifyLoopN(rem, subst, n)
		}
	} else if (alEqual(t1, "fn") && pairp(t2) && alEqual(alHead(t2), "fn")) {
		if alTruthy(xaGtypEffCastBadP(t2, subst)) {
			return alCons(nil, subst)
		} else {
			return xaGtypUnifyLoopN(rem, xaGtypAbsorbUnkDeep(t2, subst), n)
		}
	} else if (pairp(t1) && alEqual(alHead(t1), "fn") && pairp(t2) && alEqual(alHead(t2), "fn")) {
		if (alEqual(xaListLen(nth(1, t1)), xaListLen(nth(1, t2))) &&
			alTruthy(xaGtypEffSubP(xaGtypFnEff(t1), xaGtypFnEff(t2))) &&
			(xaGtypBotSinksBadP(nth(1, t2), nth(1, t1), subst) == nil)) {
			return xaGtypUnifyLoopN(
				alCons(alCons(nth(2, t1), nth(2, t2)), xaGtypPushPairs(nth(1, t2), nth(1, t1), rem)),
				subst,
				n,
			)
		} else {
			return alCons(nil, subst)
		}
	} else {
		return alCons(nil, subst)
	}
}

// `unify-loop-n` `(g/m ...)` on both sides arm: identical nominal heads with per-arg invariance recheck, plus the
// `vec`/`tuple`, `tuple`/`vec` 1-arg, and `list`/`pair` shape bridges.
// local
func xaGtypUnifyGmGm(t1 any, t2 any, rem any, subst any, n any) any {
	if (alEqual(nth(1, t1), nth(1, t2)) && alEqual(xaListLen(nth(2, t1)), xaListLen(nth(2, t2)))) {
		mode := xaGtypInvMode(nth(1, t1))
		if alTruthy(xaGtypInvArgsClaimOkP(nth(1, t1), mode, nth(2, t1), nth(2, t2), subst)) {
			if pairp(xaNthSafe(3, t2)) {
				return xaGtypUnifyLitSlots(
					xaNthSafe(3, t1),
					nth(3, t2),
					t2,
					xaGtypPushGArgs(
						nth(1, t1),
						mode,
						nth(2, t1),
						nth(2, t2),
						subst,
						0,
						xaGtypInvRecheckPush(nth(1, t1), mode, nth(2, t1), nth(2, t2), subst, rem),
					),
					subst,
					n,
				)
			} else {
				return xaGtypUnifyLoopN(
					xaGtypPushGArgs(
						nth(1, t1),
						mode,
						nth(2, t1),
						nth(2, t2),
						subst,
						0,
						xaGtypInvRecheckPush(nth(1, t1), mode, nth(2, t1), nth(2, t2), subst, rem),
					),
					subst,
					n,
				)
			}
		} else {
			return alCons(nil, subst)
		}
	} else if (alEqual(nth(1, t1), "vec") && alEqual(nth(1, t2), "tuple")) {
		lits := xaNthSafe(3, t1)
		es := nth(2, t2)
		if (pairp(lits) && alEqual(xaListLen(lits), xaListLen(es))) {
			return xaGtypUnifyLoopN(xaGtypPushPairs(lits, es, rem), subst, n)
		} else {
			return alCons(nil, subst)
		}
	} else if (alEqual(nth(1, t1), "tuple") &&
		alEqual(nth(1, t2), "vec") &&
		alEqual(xaListLen(nth(2, t2)), 1)) {
		return xaGtypUnifyLoopN(xaGtypPushAllToOne(nth(2, t1), alHead(nth(2, t2)), rem), subst, n)
	} else if (alEqual(nth(1, t1), "list") &&
		alEqual(xaListLen(nth(2, t1)), 1) &&
		alEqual(nth(1, t2), "pair") &&
		alEqual(xaListLen(nth(2, t2)), 2)) {
		return xaGtypUnifyLoopN(
			alCons(alCons(nth(0, nth(2, t1)), nth(0, nth(2, t2))), alCons(alCons(t1, nth(1, nth(2, t2))), rem)),
			subst,
			n,
		)
	} else if (alEqual(nth(1, t2), "list") &&
		alEqual(xaListLen(nth(2, t2)), 1) &&
		alEqual(nth(1, t1), "pair") &&
		alEqual(xaListLen(nth(2, t1)), 2)) {
		return xaGtypUnifyLoopN(
			alCons(alCons(nth(0, nth(2, t1)), nth(0, nth(2, t2))), alCons(alCons(nth(1, nth(2, t1)), t2), rem)),
			subst,
			n,
		)
	} else {
		return alCons(nil, subst)
	}
}

// Wave-T11 covariant-effect arm of `xa-gtyp-unify-loop-n`: a definite effect pair passes when the actual set is a
// subset of the expected one, and anything else falls back to the invariant unify path.
func xaGtypUnifyEffCov(t2 any, rem any, subst any, n any) any {
	ea := xaGtypDeref(alHead(t2), subst)
	eb := xaGtypDeref(alTail(t2), subst)
	if (pairp(ea) && alEqual(alHead(ea), "eff") && pairp(eb) && alEqual(alHead(eb), "eff")) {
		if alTruthy(xaGtypEffSubP(ea, eb)) {
			return xaGtypUnifyLoopN(rem, subst, n)
		} else {
			return alCons(nil, subst)
		}
	} else {
		return xaGtypUnifyLoopN(alCons(alCons(ea, eb), rem), subst, n)
	}
}

// Unifies an actual vector whose literal slot types are `ls1` (nil when unknown) against the heterogeneous vector
// literal type `t2`, whose recorded slots a tuple check reads as exact claims: equal-length slots pair up, other
// recorded slots fail, and unknown slots pass only when no slot of `t2` makes a definite effect claim
// (`xa-gtyp-eff-cast-bad-p`), binding `t2`'s open variables to `any` like any other unknown actual.
func xaGtypUnifyHetSlots(ls1 any, t2 any, rem any, subst any, n any) any {
	if (pairp(ls1) && alEqual(xaListLen(ls1), xaListLen(nth(2, t2)))) {
		return xaGtypUnifyLoopN(xaGtypPushPairs(ls1, nth(2, t2), rem), subst, n)
	} else if pairp(ls1) {
		return alCons(nil, subst)
	} else if alTruthy(xaGtypEffCastBadP(t2, subst)) {
		return alCons(nil, subst)
	} else {
		return xaGtypUnifyLoopN(rem, xaGtypAbsorbUnkDeep(t2, subst), n)
	}
}

// Unifies the recorded literal slot types `ls1` of an actual vector (nil when unknown) against the recorded slots `ls2`
// of an expected `("g" "vec" (E) ls2)` term `t2` (exact per-slot claims a tuple check reads): equal-length slots pair
// up, other recorded slots fail, and unknown slots pass only when no slot makes a claim (`xa-gtyp-claim-bot-p`).
func xaGtypUnifyLitSlots(ls1 any, ls2 any, t2 any, rem any, subst any, n any) any {
	if (pairp(ls1) && alEqual(xaListLen(ls1), xaListLen(ls2))) {
		return xaGtypUnifyLoopN(xaGtypPushPairs(ls1, ls2, rem), subst, n)
	} else if pairp(ls1) {
		return alCons(nil, subst)
	} else if alTruthy(xaGtypClaimBotP(ls2, subst)) {
		return alCons(nil, subst)
	} else {
		return xaGtypUnifyLoopN(rem, xaGtypAbsorbUnkDeep(t2, subst), n)
	}
}

// True when the raw term `r` is a bound unification variable whose chain end is rigid (`xa-gtyp-rigid-key-p`).
func xaGtypRigidRawP(r any, subst any) any {
	return alAnd(
		(!(alGet(subst, xaGtypUvKey(nth(1, r))) == nil)),
		func() any {
			return xaGtypRigidKeyP(xaGtypUvKey(nth(1, xaGtypUvChainEnd(r, subst))), subst)
		},
	)
}

// True when a value of type `a` flowing into a receiver of type `e` would put a value into one of `e`'s bottom slots:
// a `"__err__"` receiver slot met by anything but bottom or an open variable (which binds to it), followed through
// matching constructors, with a function's parameters flowing back the other way. Such a receiver is RIGID (a
// function's parameter, a rigid binding): its body or users assumed the slot empty, so the value must be refused.
// Never inside a bottom-flag probe (`" ?probe"`, `xa-gtyp-probe-body`), whose parameters are bottom by construction.
func xaGtypBotSinkBadP(a any, e any, subst any) any {
	return alAnd(
		(alGet(subst, " ?probe") == nil),
		func() any {
			return xaGtypBotSinkLoop([]any{alCons(a, e)}, subst, 0, nil)
		},
	)
}

// True when some argument type of `as` would put a value into a bottom slot of the matching receiver type in `es`.
func xaGtypBotSinksBadP(as any, es any, subst any) any {
	if ((pairp(as) == nil) || (pairp(es) == nil)) {
		return nil
	} else if alTruthy(xaGtypBotSinkBadP(alHead(as), alHead(es), subst)) {
		return true
	} else {
		return xaGtypBotSinksBadP(alTail(as), alTail(es), subst)
	}
}

// Worker of `xa-gtyp-bot-sink-bad-p` over `(source . receiver)` pairs aligned structurally; mismatched shapes stop the
// walk there (the unifier itself decides whether they fit).
func xaGtypBotSinkLoop(stk any, subst any, n any, seen any) any {
	if (stk == nil) {
		return nil
	} else {
		ra := alHead(alHead(stk))
		re := alTail(alHead(stk))
		mk := func() any { if ((pairp(ra) && alEqual(alHead(ra), "uv")) || (pairp(re) && alEqual(alHead(re), "uv"))) { return alCat(alStr(func() any { if pairp(ra) { return nth(1, ra) }; return ra }()), alCat("|", alStr(func() any { if pairp(re) { return nth(1, re) }; return re }()))) }; return nil }()
		dup := ((!(mk == nil)) && (!(xaSbHasP(mk, seen) == nil)))
		seen_2 := func() any { if (mk == nil) { return seen }; return xaAvlPut(mk, true, seen) }()
		a := func() any { if alTruthy(dup) { return nil }; return xaGtypDeref(ra, subst) }()
		e := func() any { if alTruthy(dup) { return "__ok__" }; return xaGtypDeref(re, subst) }()
		rem := alTail(stk)
		if (n > (4 * xaGtypSizeLim())) {
			return true
		} else if alTruthy(dup) {
			return xaGtypBotSinkLoop(rem, subst, (n + 1), seen_2)
		} else if alEqual(e, "__err__") {
			if (alEqual(a, "__err__") || (pairp(a) && alEqual(alHead(a), "uv"))) {
				return xaGtypBotSinkLoop(rem, subst, (n + 1), seen_2)
			} else {
				return true
			}
		} else if (pairp(e) &&
			((a == nil) || (stringp(a) && (!(alEqual(a, "nil"))) && (!(alEqual(a, "__err__"))))) &&
			alTruthy(xaGtypBotPosLoop([]any{alCons(e, true)}, subst, 1, nil))) {
			return true
		} else if ((pairp(a) == nil) || (pairp(e) == nil)) {
			return xaGtypBotSinkLoop(rem, subst, (n + 1), seen_2)
		} else if alEqual(alHead(e), "?") {
			return xaGtypBotSinkLoop(
				alCons(alCons(func() any { if alEqual(alHead(a), "?") { return nth(1, a) }; return a }(), nth(1, e)), rem),
				subst,
				(n + 1),
				seen_2,
			)
		} else if ((alEqual(alHead(a), "g") || alEqual(alHead(a), "m")) &&
			(alEqual(alHead(e), "g") || alEqual(alHead(e), "m")) &&
			alEqual(nth(1, a), nth(1, e)) &&
			alEqual(xaListLen(nth(2, a)), xaListLen(nth(2, e)))) {
			la := xaNthSafe(3, a)
			le := xaNthSafe(3, e)
			r1 := func() any { if (pairp(la) && pairp(le) && alEqual(xaListLen(la), xaListLen(le))) { return xaGtypPushPairs(la, le, rem) }; return rem }()
			return xaGtypBotSinkLoop(
				xaGtypPushGArgs(nth(1, a), xaGtypInvMode(nth(1, a)), nth(2, a), nth(2, e), subst, 0, r1),
				subst,
				(n + 1),
				seen_2,
			)
		} else if (alEqual(alHead(a), "fn") &&
			alEqual(alHead(e), "fn") &&
			alEqual(xaListLen(nth(1, a)), xaListLen(nth(1, e)))) {
			return xaGtypBotSinkLoop(
				alCons(alCons(nth(2, a), nth(2, e)), xaGtypPushPairs(nth(1, e), nth(1, a), rem)),
				subst,
				(n + 1),
				seen_2,
			)
		} else if (alEqual(alHead(a), "values") &&
			alEqual(alHead(e), "values") &&
			alEqual(xaListLen(nth(1, a)), xaListLen(nth(1, e)))) {
			return xaGtypBotSinkLoop(xaGtypPushPairs(nth(1, a), nth(1, e), rem), subst, (n + 1), seen_2)
		} else if (alTruthy(xaGtypVnP(a)) && alTruthy(xaGtypVnP(e))) {
			return xaGtypBotSinkLoop(alCons(alCons(nth(2, a), nth(2, e)), rem), subst, (n + 1), seen_2)
		} else if (alEqual(alHead(a), "h") &&
			alEqual(alHead(e), "h") &&
			pairp(xaNthSafe(2, a)) &&
			pairp(xaNthSafe(2, e)) &&
			alEqual(xaListLen(nth(2, a)), xaListLen(nth(2, e)))) {
			return xaGtypBotSinkLoop(xaGtypPushPairs(nth(2, a), nth(2, e), rem), subst, (n + 1), seen_2)
		} else {
			return xaGtypBotSinkLoop(rem, subst, (n + 1), seen_2)
		}
	}
}

// Tries to unify actual type `t1` against each member of a closed union until one succeeds, returning
// `(ok . subst)`; failed attempts never leak their bindings because `subst` is persistent, and the shared
// step count `n` bounds the search.
func xaGtypUnifyOrSome(t1 any, ms any, subst any, n any) any {
	if (alTruthy(subst) && (!(alGet(subst, " ?vltx") == nil)) && alTruthy(xaVluOrHasVnP(ms, subst))) {
		return xaVluOrSome(t1, ms, subst, n)
	} else {
		return xaGtypUnifyOrSomePlain(t1, ms, subst, n)
	}
}

// Plain member-by-member union matching when no active length-indexed disjunction is present.
func xaGtypUnifyOrSomePlain(t1 any, ms any, subst any, n any) any {
	if (ms == nil) {
		return alCons(nil, subst)
	} else {
		_c := xaGtypSizeChkIn(n, (4 * xaGtypSizeLim()), subst)
		r := xaGtypUnifyLoopN([]any{alCons(t1, alHead(ms))}, subst, n)
		if (alTruthy(alHead(r)) && alTruthy(xaVluTxTrialOkP(alTail(r)))) {
			return r
		} else {
			return xaGtypUnifyOrSomePlain(t1, alTail(ms), subst, (n + 1))
		}
	}
}

// Checks that every member of an actual closed union is accepted by some member of the expected union.
func xaGtypUnifyOrAll(ss any, ms any, subst any, n any) any {
	if (ss == nil) {
		return alCons(true, subst)
	} else {
		r := xaGtypUnifyOrSome(alHead(ss), ms, subst, n)
		if alTruthy(alHead(r)) {
			return xaGtypUnifyOrAll(alTail(ss), ms, alTail(r), (n + 1))
		} else {
			return alCons(nil, subst)
		}
	}
}

// Upcasts a closed union to one non-union expected type: sound only when every member satisfies it.
func xaGtypUnifyOrEvery(ss any, tk any, subst any, n any) any {
	if (ss == nil) {
		return alCons(true, subst)
	} else {
		_c := xaGtypSizeChkIn(n, (4 * xaGtypSizeLim()), subst)
		r := xaGtypUnifyLoopN([]any{alCons(alHead(ss), tk)}, subst, n)
		if alTruthy(alHead(r)) {
			return xaGtypUnifyOrEvery(alTail(ss), tk, alTail(r), (n + 1))
		} else {
			return alCons(nil, subst)
		}
	}
}

// Tests whether every member of `as` also appears in `bs` (closed unions compare as member sets, so
// source order never matters).
func xaGtypOrSubsetP(as any, bs any) any {
	if (as == nil) {
		return true
	} else if alTruthy(xaGtypOrMemberP(alHead(as), bs)) {
		return xaGtypOrSubsetP(alTail(as), bs)
	} else {
		return nil
	}
}

// Set equality of two closed-union member lists.
func xaGtypOrSetEqP(as any, bs any) any {
	return alAnd(alEqual(xaListLen(as), xaListLen(bs)), func() any { return xaGtypOrSubsetP(as, bs) })
}

// Tests for an unbound unification variable left by `xa-gtyp-deref`: inference may still bind it to any
// type, a closed union included.
func xaGtypOpenUvP(d any) any {
	return (pairp(d) && alEqual(alHead(d), "uv"))
}

// Initial `(subst . next-uid)` state for one generic-checker run in module table `st0` (the uid starts at `w` under a
// sandbox work budget `wlim`, else at 1). `subst` starts out holding `st0` itself under `" ?st0"`, so unifier guards
// (`xa-gtyp-eff-opaque-p`) can resolve nominal struct/ADT field types without extra threading, plus the nominal
// effect-claim tables (`" ?eclaims"`, `" ?enclaims"`) and the type parameters a generic re-check marks
// (`" ?efftp"`, `" ?effntp"`), all read by `xa-gtyp-eff-claim-pol-p`. Unification variable ids are fixnums, so the string keys
// never meet a binding.
func xaGtypInitDyn(st0 any, wlim any, w any) any {
	gid := func() any { if (wlim == nil) { return 1 }; return w }()
	if (st0 == nil) {
		return alCons(nil, gid)
	} else {
		cl := xaSbGetVal(" ?eclaims", st0)
		ncl := xaSbGetVal(" ?enclaims", st0)
		tv := xaSbGetVal(" ?tvar", st0)
		pn := xaSbGetVal(" ?pidnoms", st0)
		fn := xaSbGetVal(" ?fnnoms", st0)
		mk := xaSbGetVal(" ?efftp", st0)
		nmk := xaSbGetVal(" ?effntp", st0)
		ec := xaSbGetVal(" ?effcov", st0)
		s0 := xaAvlPut(" ?st0", st0, nil)
		s1 := func() any { if (ncl == nil) { return s0 }; return xaAvlPut(" ?enclaims", ncl, s0) }()
		s2 := func() any { if (cl == nil) { return s1 }; return xaAvlPut(" ?eclaims", cl, s1) }()
		s3 := func() any { if (tv == nil) { return s2 }; return xaAvlPut(" ?tvar", tv, s2) }()
		s4 := func() any { if (ec == nil) { return s3 }; return xaAvlPut(" ?effcov", ec, s3) }()
		s5 := func() any { if (pn == nil) { return s4 }; return xaAvlPut(" ?pidnoms", pn, s4) }()
		s6 := func() any { if (fn == nil) { return s5 }; return xaAvlPut(" ?fnnoms", fn, s5) }()
		s7 := func() any { if (nmk == nil) { return s6 }; return xaAvlPut(" ?effntp", nmk, s6) }()
		return alCons(func() any { if (mk == nil) { return s7 }; return xaAvlPut(" ?efftp", mk, s7) }(), gid)
	}
}

// Records the enclosing function name `fn` in `dyn`'s substitution under `" ?fn"` so deep diagnostics name it.
func xaGtypWithFn(fn any, dyn any) any {
	if stringp(fn) {
		return alCons(xaAvlPut(" ?fn", fn, alHead(dyn)), alTail(dyn))
	} else {
		return dyn
	}
}

// True when the substitution `subst` of a generic-checker run (`xa-gtyp-init-dyn`) belongs to a `--strict-types`
// compile (`" ?strict_tc"` in the module table it holds under `" ?st0"`).
func xaGtypSubstStrictP(subst any) any {
	st0 := xaSbGetVal(" ?st0", subst)
	return ((!(st0 == nil)) && (!(xaSbGetVal(" ?strict_tc", st0) == nil)))
}

// True when string atom `s` is a known scalar or bare container name carrying no hidden effect parameter or
// function type (`"fn"` and `"__het__"` are excluded, and unknown atoms fail closed).
func xaGtypEffOpaqueAtomOkP(s any) any {
	return alOr(
		xaSymLitP(s),
		func() any {
			return alOr(
				xaStrIn(
					s,
					"i64",
					"f64",
					"f32",
					"i32",
					"u8",
					"bool",
					"str",
					"sym",
					"nil",
					"slice",
					"strbuf",
					"ext-bytes",
					"mut-bytes",
					"pid",
				),
				func() any {
					return alOr(
						xaStrIn(s, "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec"),
						func() any {
							return xaStrIn(s, "vec", "list", "pvec", "map", "pair", "tuple", "future", "__err__")
						},
					)
				},
			)
		},
	)
}

// Builtin generic container constructors whose type arguments alone determine effect opacity.
func xaGtypEffOpaqueBuiltinGP(nm any) any {
	return xaStrIn(nm, "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future")
}

// True when a nominal type's formal parameter list `tps` declares any effect parameter (leading `!`).
func xaGtypTparamsHasEffP(tps any) any {
	if (tps == nil) {
		return nil
	} else if (stringp(alHead(tps)) && (alLen(alHead(tps)) > 0) && alEqual(alAt(alHead(tps), 0), 33)) {
		return true
	} else {
		return xaGtypTparamsHasEffP(alTail(tps))
	}
}

// Maps every non-effect formal type parameter in `tps` to the effect-free scalar `"i64"` so expanding a generic
// nominal type's body checks only concrete types introduced by its declaration (its actual type arguments are
// checked directly on the worklist).
func xaGtypEffOpaqueTmap(tps any, acc any) any {
	if (tps == nil) {
		return acc
	} else {
		return xaGtypEffOpaqueTmap(alTail(tps), xaAvlPut(alHead(tps), "i64", acc))
	}
}

// Resolves nominal struct/ADT `nm` through `st0`'s `" ?typmeta:"` table for `xa-gtyp-eff-opaque-p`, skipping
// already-visited names (`seen`) to terminate on recursive declarations, failing closed on missing metadata,
// effect-parameterized headers, or unapplied generics, and returning `(opaque . (rem . seen))`.
func xaGtypEffOpaqueNomExpand(nm any, targs any, hasArgs any, rem any, st0 any, seen any) any {
	if alTruthy(xaSbHasP(nm, seen)) {
		return alCons(nil, alCons(rem, seen))
	} else {
		tm := func() any { if (st0 == nil) { return nil }; return xaSbGetVal(alCat(" ?typmeta:", nm), st0) }()
		if (tm == nil) {
			return alCons(true, nil)
		} else if ((hasArgs == nil) && (nth(0, tm) > 0)) {
			return alCons(true, nil)
		} else if alTruthy(xaGtypTparamsHasEffP(nth(1, tm))) {
			return alCons(true, nil)
		} else if (alTruthy(hasArgs) && (xaListLen(targs) < nth(0, tm))) {
			return alCons(true, nil)
		} else {
			tmap := func() any { if alTruthy(hasArgs) { return xaGtypEffOpaqueTmap(nth(1, tm), nil) }; return nil }()
			rawts := func() any { if alTruthy(nth(3, tm)) { return xaDataVarsRawTypes(nth(2, tm), nil) }; return nth(2, tm) }()
			ftys := xaGtypRawList(rawts, tmap, st0, nil)
			seen1 := xaSbPut(nm, true, seen)
			return alCons(nil, alCons(xaRevPrepend(ftys, rem), seen1))
		}
	}
}

// Explicit-stack structural test whether a type term may carry an effect that runtime guards cannot see: a
// function type (bare `"fn"` or `("fn" ...)`), an effect argument (`(Router !io)` and `(Router !pure)` share one
// runtime layout), a type/unification variable, or a nominal `struct`/`data` type whose declared fields/payloads
// transitively reach one (resolved via `st0` with cycle detection `seen`). Walks type-AST constructors explicitly
// (never raw cons tails) and fails closed on unknown forms or budget exhaustion, so closed-union checking stays
// member-order-independent and blocks monomorphic struct/ADT wrappers holding effect-parameterized values.
func xaGtypEffOpaqueP(stk any, subst any, st0 any, seen any, n any) any {
	if (stk == nil) {
		return nil
	} else {
		t0 := xaGtypDeref(alHead(stk), subst)
		rem := alTail(stk)
		if (n > (4 * xaGtypSizeLim())) {
			return true
		} else if (t0 == nil) {
			return xaGtypEffOpaqueP(rem, subst, st0, seen, (n + 1))
		} else if stringp(t0) {
			if alTruthy(xaGtypEffOpaqueAtomOkP(t0)) {
				return xaGtypEffOpaqueP(rem, subst, st0, seen, (n + 1))
			} else if alTruthy(xaTypIsStructP(t0)) {
				er := xaGtypEffOpaqueNomExpand(alSub(t0, 7, alLen(t0)), nil, nil, rem, st0, seen)
				if alTruthy(alHead(er)) {
					return true
				} else {
					return xaGtypEffOpaqueP(alHead(alTail(er)), subst, st0, alTail(alTail(er)), (n + 1))
				}
			} else {
				return true
			}
		} else if (pairp(t0) == nil) {
			return true
		} else if alTruthy(xaStrIn(alHead(t0), "eff", "tp", "uv", "fn", "poly")) {
			return true
		} else if (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m")) {
			nm := nth(1, t0)
			targs := nth(2, t0)
			lits := xaNthSafe(3, t0)
			s1 := xaRevPrepend(
				targs,
				func() any { if pairp(lits) { return xaRevPrepend(lits, rem) }; return rem }(),
			)
			if alTruthy(xaGtypEffOpaqueBuiltinGP(nm)) {
				return xaGtypEffOpaqueP(s1, subst, st0, seen, (n + 1))
			} else {
				er := xaGtypEffOpaqueNomExpand(nm, targs, true, s1, st0, seen)
				if alTruthy(alHead(er)) {
					return true
				} else {
					return xaGtypEffOpaqueP(alHead(alTail(er)), subst, st0, alTail(alTail(er)), (n + 1))
				}
			}
		} else if alEqual(alHead(t0), "h") {
			lits := xaNthSafe(2, t0)
			if pairp(lits) {
				return xaGtypEffOpaqueP(xaRevPrepend(lits, rem), subst, st0, seen, (n + 1))
			} else {
				return true
			}
		} else if (alEqual(alHead(t0), "or") || alEqual(alHead(t0), "values")) {
			return xaGtypEffOpaqueP(xaRevPrepend(nth(1, t0), rem), subst, st0, seen, (n + 1))
		} else if alEqual(alHead(t0), "?") {
			return xaGtypEffOpaqueP(alCons(nth(1, t0), rem), subst, st0, seen, (n + 1))
		} else if alEqual(alHead(t0), "u") {
			return xaGtypEffOpaqueP(alCons(nth(1, t0), alCons(nth(2, t0), rem)), subst, st0, seen, (n + 1))
		} else if alEqual(alHead(t0), "vn") {
			return xaGtypEffOpaqueP(alCons(nth(2, t0), rem), subst, st0, seen, (n + 1))
		} else {
			return true
		}
	}
}

// Gradual `any` (the unifier's `nil`) or an earlier `__err__` against a closed union in a container argument: `any`
// is consistent with every type, a union included, exactly as `(pair sym i64)` meets `(pair sym any)`, unless the
// union holds an effect-opaque member (`xa-gtyp-eff-opaque-p`), which keeps the closed-union guard.
func xaGtypGradualUnionOkP(da any, db any, subst any) any {
	st0 := xaSbGetVal(" ?st0", subst)
	if (((da == nil) || alEqual(da, "__err__")) && alTruthy(xaGtypOrP(db))) {
		return (xaGtypEffOpaqueP([]any{db}, subst, st0, nil, 0) == nil)
	} else if (((db == nil) || alEqual(db, "__err__")) && alTruthy(xaGtypOrP(da))) {
		return (xaGtypEffOpaqueP([]any{da}, subst, st0, nil, 0) == nil)
	} else {
		return nil
	}
}

// Invariance guard for a container's type argument: a closed union may only meet an identical union
// there, because `(map (or i64 str) V)` and `(map i64 V)` must stay distinct types. An open type variable
// is the exception: `(get m 1)` instantiates `(map K V)`, and binding `K` to the union itself keeps both
// sides identical, so union-keyed containers reach every generic builtin and user generic. Gradual `any`
// meets an effect-free union in either direction (`xa-gtyp-gradual-union-ok-p`).
func xaGtypInvArgOkP(a any, b any, subst any) any {
	da := xaGtypDeref(a, subst)
	db := xaGtypDeref(b, subst)
	if (alTruthy(xaGtypOpenUvP(da)) || alTruthy(xaGtypOpenUvP(db))) {
		return true
	} else if alTruthy(xaGtypGradualUnionOkP(da, db, subst)) {
		return true
	} else if alTruthy(xaSymUnionWidenOkP(da, db)) {
		return true
	} else if (alTruthy(xaGtypOrP(da)) && alTruthy(xaGtypOrP(db))) {
		return xaGtypOrSetEqP(nth(1, da), nth(1, db))
	} else if alTruthy(xaGtypOrP(da)) {
		return nil
	} else if alTruthy(xaGtypOrP(db)) {
		return nil
	} else {
		return true
	}
}

// Element-position guard for the covariant containers `(list T)`, `(vec T)`, `(pvec T)` and `(map K V)` values:
// a narrower actual element may flow into a wider closed union or a nullable `(? T)` whose inner type accepts it,
// an open type variable binds to an actual union element, and an effect-free union element also flows into gradual
// `any` (`xa-gtyp-gradual-union-ok-p`), while narrowing into a smaller union or concrete non-union element stays rejected.
func xaGtypCovArgOkP(a any, b any, subst any) any {
	da := xaGtypDeref(a, subst)
	db := xaGtypDeref(b, subst)
	if alTruthy(xaGtypGradualUnionOkP(da, db, subst)) {
		return true
	} else if (pairp(db) && alEqual(alHead(db), "?")) {
		return xaGtypCovArgOkP(da, nth(1, db), subst)
	} else if alTruthy(xaSymUnionWidenOkP(da, db)) {
		return true
	} else if (alTruthy(xaGtypOrP(da)) && alTruthy(xaGtypOrP(db))) {
		return xaGtypOrSubsetP(nth(1, da), nth(1, db))
	} else if (alTruthy(xaGtypOrP(da)) && (xaGtypOpenUvP(db) == nil)) {
		return nil
	} else {
		return true
	}
}

// Order-insensitive equality of two optional effect terms (`nil` or `("eff" mask evars)`), used by invariant
// container comparison (`(pid ...)`) so `(!e1 !e2)` and `(!e2 !e1)` denote the same effect set.
func xaGtypEffEqP(e1 any, e2 any) any {
	if ((e1 == nil) && (e2 == nil)) {
		return true
	} else if ((e1 == nil) || (e2 == nil)) {
		return nil
	} else {
		return alAnd(xaGtypEffSubP(e1, e2), func() any { return xaGtypEffSubP(e2, e1) })
	}
}

// Explicit-stack structural equality for invariant container arguments: `(pid M)` admits exactly one `M`,
// so every compound (`(? T)`, `(fn ...)` with its effects, `(tuple ...)`, `(vec ...)`, `(pair ...)`,
// `(list ...)`, `(map ...)`, `(or ...)`, `(pid ...)`, `(future ...)`, structs and ADTs) is compared
// recursively instead of unifying with a wider or nullable partner. Gradual `any`, `__err__` and unbound
// `("uv" ...)` slots stay open so inference can still bind them; during `--strict-types` pid re-checking
// (`" ?spid_rechk"`), an actual bare `pid` outside any nested `(pid M)` protocol also meets a rebound `(pid M)`.
func xaGtypInvEqLoop(stk any, subst any) any {
	if (stk == nil) {
		return true
	} else {
		pr := alHead(stk)
		rem := alTail(stk)
		if alEq(alHead(pr), alSym("xa-spid-restore")) {
			return xaGtypInvEqLoop(rem, xaAvlPut(" ?spid_rechk", alTail(pr), subst))
		} else {
			a := xaGtypDeref(alHead(pr), subst)
			b := xaGtypDeref(alTail(pr), subst)
			if ((a == nil) || (b == nil)) {
				return xaGtypInvEqLoop(rem, subst)
			} else if (alEqual(a, "__err__") || alEqual(b, "__err__")) {
				return xaGtypInvEqLoop(rem, subst)
			} else if ((pairp(a) && alEqual(alHead(a), "uv")) || (pairp(b) && alEqual(alHead(b), "uv"))) {
				return xaGtypInvEqLoop(rem, subst)
			} else if ((!(alGet(subst, " ?spid_rechk") == nil)) &&
				alEqual(a, "pid") &&
				pairp(b) &&
				alEqual(alHead(b), "g") &&
				alEqual(nth(1, b), "pid")) {
				return xaGtypInvEqLoop(rem, subst)
			} else if (stringp(a) && stringp(b)) {
				if alEqual(a, b) {
					return xaGtypInvEqLoop(rem, subst)
				} else {
					return nil
				}
			} else if ((pairp(a) == nil) || (pairp(b) == nil)) {
				if alEqual(a, b) {
					return xaGtypInvEqLoop(rem, subst)
				} else {
					return nil
				}
			} else if (alTruthy(xaGtrecTermP(a)) && alTruthy(xaGtrecTermP(b))) {
				r := xaGtrecInvEqPush(a, b, subst, rem)
				if alEq(r, alSym("fail")) {
					return nil
				} else {
					return xaGtypInvEqLoop(r, subst)
				}
			} else if (alEqual(alHead(a), alHead(b)) == nil) {
				return nil
			} else if alTruthy(xaGtypOrP(a)) {
				if (alTruthy(xaGtypOrP(b)) && alTruthy(xaGtypOrSetEqP(nth(1, a), nth(1, b)))) {
					return xaGtypInvEqLoop(rem, subst)
				} else {
					return nil
				}
			} else if alEqual(alHead(a), "?") {
				return xaGtypInvEqLoop(alCons(alCons(nth(1, a), nth(1, b)), rem), subst)
			} else if alEqual(alHead(a), "u") {
				return xaGtypInvEqLoop(
					alCons(alCons(nth(1, a), nth(1, b)), alCons(alCons(nth(2, a), nth(2, b)), rem)),
					subst,
				)
			} else if alEqual(alHead(a), "tp") {
				if alEqual(nth(1, a), nth(1, b)) {
					return xaGtypInvEqLoop(rem, subst)
				} else {
					return nil
				}
			} else if alEqual(alHead(a), "eff") {
				if alTruthy(xaGtypEffEqP(a, b)) {
					return xaGtypInvEqLoop(rem, subst)
				} else {
					return nil
				}
			} else if alEqual(alHead(a), "fn") {
				if (alEqual(xaListLen(nth(1, a)), xaListLen(nth(1, b))) &&
					alTruthy(xaGtypEffEqP(xaGtypFnEff(a), xaGtypFnEff(b)))) {
					return xaGtypInvEqLoop(
						xaGtypPushPairs(nth(1, a), nth(1, b), alCons(alCons(nth(2, a), nth(2, b)), rem)),
						subst,
					)
				} else {
					return nil
				}
			} else if alEqual(alHead(a), "values") {
				if alEqual(xaListLen(nth(1, a)), xaListLen(nth(1, b))) {
					return xaGtypInvEqLoop(xaGtypPushPairs(nth(1, a), nth(1, b), rem), subst)
				} else {
					return nil
				}
			} else if alEqual(alHead(a), "vn") {
				if (alEqual(nth(1, a), nth(1, b)) &&
					alEqual(xaVecnDerefLen(nth(3, a), subst), xaVecnDerefLen(nth(3, b), subst))) {
					return xaGtypInvEqLoop(alCons(alCons(nth(2, a), nth(2, b)), rem), subst)
				} else {
					return nil
				}
			} else if (alEqual(alHead(a), "g") || alEqual(alHead(a), "m")) {
				if (alEqual(nth(1, a), nth(1, b)) && alEqual(xaListLen(nth(2, a)), xaListLen(nth(2, b)))) {
					if (alEqual(nth(1, a), "pid") && (!(alGet(subst, " ?spid_rechk") == nil))) {
						return xaGtypInvEqLoop(
							xaGtypPushPairs(nth(2, a), nth(2, b), alCons(alCons(alSym("xa-spid-restore"), true), rem)),
							xaAvlPut(" ?spid_rechk", nil, subst),
						)
					} else {
						return xaGtypInvEqLoop(xaGtypPushPairs(nth(2, a), nth(2, b), rem), subst)
					}
				} else {
					return nil
				}
			} else if (alEqual(alHead(a), "h") &&
				alEqual(nth(1, a), nth(1, b)) &&
				pairp(xaNthSafe(2, a)) &&
				pairp(xaNthSafe(2, b)) &&
				alEqual(xaListLen(nth(2, a)), xaListLen(nth(2, b)))) {
				return xaGtypInvEqLoop(xaGtypPushPairs(nth(2, a), nth(2, b), rem), subst)
			} else if alEqual(a, b) {
				return xaGtypInvEqLoop(rem, subst)
			} else {
				return nil
			}
		}
	}
}

// True when `tps` declares at least one effect parameter (a `"!e"` entry).
func xaGtypHasEffparamP(tps any) any {
	if (pairp(tps) == nil) {
		return nil
	} else if (stringp(alHead(tps)) && (alLen(alHead(tps)) > 1) && (alAt(alHead(tps), 0) == 33)) {
		return true
	} else {
		return xaGtypHasEffparamP(alTail(tps))
	}
}

// `(name tps raw-field-types)` for every user nominal in `st0` declaring an effect parameter, an ADT's
// variant field types flattened, forming the input of the variance fixpoint.
func xaGtypEffvarDecls(keys any, st0 any, acc any) any {
	if (keys == nil) {
		return acc
	} else {
		k := alHead(keys)
		if (stringp(k) && (alLen(k) > 10) && alTruthy(stringEqAt(k, 0, " ?typmeta:"))) {
			tm := alGet(st0, k)
			return xaGtypEffvarDecls(
				alTail(keys),
				st0,
				func() any {
					if alTruthy(xaGtypHasEffparamP(nth(1, tm))) {
						return alCons([]any{
							alSub(k, 10, alLen(k)),
							nth(1, tm),
							func() any { if alTruthy(xaNthSafe(3, tm)) { return xaDataVarsRawTypes(nth(2, tm), nil) }; return nth(2, tm) }(),
						}, acc)
					} else {
						return acc
					}
				}(),
			)
		} else {
			return xaGtypEffvarDecls(alTail(keys), st0, acc)
		}
	}
}

// Flips the polarity of a stored function's parameter position; an invariant position stays invariant.
func xaGtypEvFlip(pol any) any {
	if alEq(pol, alSym("pos")) {
		return alSym("neg")
	} else if alEq(pol, alSym("neg")) {
		return alSym("pos")
	} else {
		return alSym("inv")
	}
}

// Pushes every member of `xs` onto the variance walk stack at polarity `pol`.
func xaGtypEvPush(xs any, pol any, rem any) any {
	if (pairp(xs) == nil) {
		return rem
	} else {
		return xaGtypEvPush(alTail(xs), pol, alCons(alCons(alHead(xs), pol), rem))
	}
}

// Pushes a nominal application's type arguments at the polarity its own variance entry allows: a covariant
// effect slot keeps `pol`, every other slot is invariant.
func xaGtypEvPushNom(args any, flags any, pol any, rem any) any {
	if (pairp(args) == nil) {
		return rem
	} else {
		return xaGtypEvPushNom(
			alTail(args),
			func() any { if pairp(flags) { return alTail(flags) }; return nil }(),
			pol,
			alCons(alCons(alHead(args), func() any { if (pairp(flags) && alTruthy(alHead(flags))) { return pol }; return alSym("inv") }()), rem),
		)
	}
}

// Explicit-stack walk of one declaration's raw field types collecting, into AVL set `bad`, every effect
// parameter occurring at a non-covariant position.
func xaGtypEvScan(stk any, tbl any, bad any, n any) any {
	if (stk == nil) {
		return bad
	} else {
		_c := xaGtypSizeChk(n, (4 * xaGtypSizeLim()))
		it := alHead(stk)
		x := alHead(it)
		pol := alTail(it)
		rem := alTail(stk)
		n1 := (n + 1)
		if symbolp(x) {
			sy := func() any { if (x == nil) { return "" }; return stringDowncase(alStr(x)) }()
			return xaGtypEvScan(
				rem,
				tbl,
				func() any { if ((alLen(sy) > 1) && (alAt(sy, 0) == 33) && (alEq(pol, alSym("pos")) == nil)) { return xaSbPut(sy, true, bad) }; return bad }(),
				n1,
			)
		} else if ((pairp(x) == nil) || (xaProperListP(x) == nil)) {
			return xaGtypEvScan(rem, tbl, bad, n1)
		} else if alTruthy(xaEffListTargP(x)) {
			return xaGtypEvScan(xaGtypEvPush(x, pol, rem), tbl, bad, n1)
		} else if (symbolp(alHead(x)) == nil) {
			return xaGtypEvScan(xaGtypEvPush(x, alSym("inv"), rem), tbl, bad, n1)
		} else {
			hs := stringDowncase(alStr(alHead(x)))
			hit := xaAvlGet(stringDowncase(alStr(alHead(x))), tbl)
			if alEqual(hs, "fn") {
				ps := xaNthSafe(1, x)
				return xaGtypEvScan(
					xaGtypEvPush(
						alTail(alTail(x)),
						pol,
						func() any { if alTruthy(xaProperListP(ps)) { return xaGtypEvPush(ps, xaGtypEvFlip(pol), rem) }; return rem }(),
					),
					tbl,
					bad,
					n1,
				)
			} else if alTruthy(xaStrIn(hs, "list", "vec", "pvec", "pair", "tuple", "?", "or", "values", "future")) {
				return xaGtypEvScan(xaGtypEvPush(alTail(x), pol, rem), tbl, bad, n1)
			} else if alEqual(hs, "map") {
				return xaGtypEvScan(
					xaGtypEvPush(alTail(alTail(x)), pol, xaGtypEvPush([]any{xaNthSafe(1, x)}, alSym("inv"), rem)),
					tbl,
					bad,
					n1,
				)
			} else if (!(hit == nil)) {
				return xaGtypEvScan(xaGtypEvPushNom(alTail(x), alTail(hit), pol, rem), tbl, bad, n1)
			} else {
				return xaGtypEvScan(xaGtypEvPush(alTail(x), alSym("inv"), rem), tbl, bad, n1)
			}
		}
	}
}

// Variance flags for one declaration: an effect parameter is covariant (`t`) unless `bad` holds its name,
// and every value type parameter stays invariant (`nil`).
func xaGtypEvFlags(tps any, bad any, acc any) any {
	if (pairp(tps) == nil) {
		return reverse(acc)
	} else {
		return xaGtypEvFlags(
			alTail(tps),
			bad,
			alCons((stringp(alHead(tps)) &&
				(alLen(alHead(tps)) > 1) &&
				(alAt(alHead(tps), 0) == 33) &&
				(xaSbHasP(stringDowncase(alHead(tps)), bad) == nil)), acc),
		)
	}
}

// One fixpoint pass rescanning every declaration under the current table; returns `(changed . tbl)`.
func xaGtypEvPass(decls any, tbl any, changed any) any {
	if (decls == nil) {
		return alCons(changed, tbl)
	} else {
		d := alHead(decls)
		nm := nth(0, d)
		nf := xaGtypEvFlags(
			nth(1, d),
			xaGtypEvScan(xaGtypEvPush(nth(2, d), alSym("pos"), nil), tbl, nil, 0),
			nil,
		)
		old := xaAvlGet(nm, tbl)
		if alEqual(alTail(old), nf) {
			return xaGtypEvPass(alTail(decls), tbl, changed)
		} else {
			return xaGtypEvPass(alTail(decls), xaAvlPut(nm, nf, tbl), true)
		}
	}
}

// Greatest fixpoint of the variance table: each changing pass demotes at least one covariant effect parameter, so `rounds`
// (one per declared effect parameter, plus the confirming pass) suffices; an exhausted budget fails closed with an empty, all-invariant table.
func xaGtypEvFix(decls any, tbl any, rounds any) any {
	if (rounds <= 0) {
		return nil
	} else {
		r := xaGtypEvPass(decls, tbl, nil)
		if alTruthy(alHead(r)) {
			return xaGtypEvFix(decls, alTail(r), alWrap((rounds - 1)))
		} else {
			return alTail(r)
		}
	}
}

// Seeds every declaration's effect parameters as covariant before the fixpoint demotes them.
func xaGtypEvSeed(decls any, tbl any) any {
	if (decls == nil) {
		return tbl
	} else {
		return xaGtypEvSeed(
			alTail(decls),
			xaAvlPut(nth(0, alHead(decls)), xaGtypEvFlags(nth(1, alHead(decls)), nil, nil), tbl),
		)
	}
}

// Effect-parameter variance table for every user nominal in `st0`, keyed by the lowercase declaration name
// and holding one flag per declared type parameter (`t` marks a covariant effect parameter).
func xaGtypEffvarTbl(keys any, st0 any) any {
	if (st0 == nil) {
		return nil
	} else {
		decls := xaGtypEffvarDecls(keys, st0, nil)
		if (decls == nil) {
			return nil
		} else {
			return xaGtypEvFix(decls, xaGtypEvSeed(decls, nil), (xaGtypEvNparams(decls, 0) + 1))
		}
	}
}

// True when type-argument position `idx` of user nominal `nm` is an effect parameter proven covariant, so a
// narrower effect set may flow into it and two branches may union there.
func xaGtypEffCovAtP(nm any, idx any, subst any) any {
	tbl := xaSbGetVal(" ?effcov", subst)
	if (tbl == nil) {
		return nil
	} else {
		hit := xaAvlGet(nm, tbl)
		return ((!(hit == nil)) && (!(xaNthSafe(idx, alTail(hit)) == nil)))
	}
}

// Replaces each covariant effect argument of nominal `name` with the union of both branches' effects, so the
// element-wise branch join widens `(Route !pure)` and `(Route !io)` to `(Route !io)`; every other position
// keeps the value from `xs`.
func xaGtypJoinEvArgs(name any, xs any, ys any, idx any, subst any, acc any) any {
	if ((xs == nil) || (ys == nil)) {
		return reverse(acc)
	} else {
		da := xaGtypDeref(alHead(xs), subst)
		db := xaGtypDeref(alHead(ys), subst)
		return xaGtypJoinEvArgs(
			name,
			alTail(xs),
			alTail(ys),
			(idx + 1),
			subst,
			alCons(func() any {
				if (alTruthy(xaGtypEffCovAtP(name, idx, subst)) &&
					pairp(da) &&
					alEqual(alHead(da), "eff") &&
					pairp(db) &&
					alEqual(alHead(db), "eff")) {
					return xaGtypJoinEff(da, db)
				} else {
					return alHead(xs)
				}
			}(), acc),
		)
	}
}

// Variance of a container's type arguments: `strict` structural equality for `(pid M)` message protocols,
// `cov` for immutable `list`/`vec`/`pvec` elements, and the closed-union guard for every other container.
func xaGtypInvMode(name any) any {
	if alTruthy(xaGtrecNameP(name)) {
		return alSym("cov")
	} else if alEqual(name, "pid") {
		return alSym("strict")
	} else if (alEqual(name, "list") || alEqual(name, "vec") || alEqual(name, "pvec")) {
		return alSym("cov")
	} else {
		return alSym("inv")
	}
}

// Variance mode of one type-argument position: `pid` `'strict`, immutable `list`/`vec`/`pvec` and a `map` value
// `'cov`, every other builtin `'inv` (read like `'strict` by `xa-gtyp-claim-any-args-bad-p`), a user generic its
// `" ?tvar"` variance.
func xaGtypInvModeAt(name any, mode any, idx any, subst any) any {
	if alTruthy(xaGtrecNameP(name)) {
		return alSym("cov")
	} else if alEqual(name, "pid") {
		return alSym("strict")
	} else if alTruthy(xaStrIn(name, "list", "vec", "pvec")) {
		return alSym("cov")
	} else if alEqual(name, "map") {
		if alEqual(idx, 1) {
			return alSym("cov")
		} else {
			return alSym("inv")
		}
	} else if alTruthy(xaStrIn(name, "pair", "tuple", "future")) {
		return alSym("inv")
	} else {
		tvtbl := func() any { if (subst == nil) { return nil }; return xaSbGetVal(" ?tvar", subst) }()
		if (tvtbl == nil) {
			return mode
		} else {
			vs := xaSbGetVal(name, tvtbl)
			if (vs == nil) {
				return mode
			} else {
				v := xaNthSafe(idx, vs)
				if alEq(v, alSym("inv")) {
					return alSym("strict")
				} else if alEq(v, alSym("contra")) {
					return alSym("contra")
				} else if alEq(v, alSym("cov")) {
					return alSym("cov")
				} else if alEq(v, alSym("none")) {
					return alSym("inv")
				} else {
					return alSym("strict")
				}
			}
		}
	}
}

// Applies the variance `mode` to one container or nominal type-argument position.
func xaGtypInvArgModeOkP(mode any, a any, b any, subst any) any {
	if alEq(mode, alSym("strict")) {
		return xaGtypInvEqLoop([]any{alCons(a, b)}, subst)
	} else if alEq(mode, alSym("contra")) {
		return xaGtypCovArgOkP(b, a, subst)
	} else if alEq(mode, alSym("cov")) {
		return xaGtypCovArgOkP(a, b, subst)
	} else {
		return xaGtypInvArgOkP(a, b, subst)
	}
}

// Applies the container or nominal's per-position variance across two parallel type-argument lists.
func xaGtypInvArgsOkP(name any, mode any, as any, bs any, subst any, idx any) any {
	if ((as == nil) || (bs == nil)) {
		return true
	} else if alTruthy(xaGtypInvArgModeOkP(
		xaGtypInvModeAt(name, mode, idx, subst),
		alHead(as),
		alHead(bs),
		func() any { if (alEqual(name, "pid") && (!(alGet(subst, " ?spid_rechk") == nil))) { return xaAvlPut(" ?spid_rechk", nil, subst) }; return subst }(),
	)) {
		return xaGtypInvArgsOkP(name, mode, alTail(as), alTail(bs), subst, (idx + 1))
	} else {
		return nil
	}
}

// Tail-recursively pushes unification pairs for two matching `("g"/"m" name args)` applications honoring
// per-position variance: `'cov`/`'inv` push `(a . b)`, `'contra` pushes `(b . a)`, and `'strict` pushes
// both `(a . b)` and `(b . a)` so invariant positions also reject effect-claiming casts to `any`. Nominal
// `("eff" ...)` arguments keep `(a . b)` because `xa-gtyp-unify-loop-n` already enforces exact effect equality
// while allowing generated struct constructors (`(Sink any)` -> `(Sink !e)`) to typecheck.
func xaGtypPushGArgs(name any, mode any, as any, bs any, subst any, idx any, rem any) any {
	if ((as == nil) || (bs == nil)) {
		return rem
	} else {
		m := xaGtypInvModeAt(name, mode, idx, subst)
		a := alHead(as)
		b := alHead(bs)
		ad := xaGtypDeref(a, subst)
		bd := xaGtypDeref(b, subst)
		effp := ((pairp(ad) && alEqual(alHead(ad), "eff")) || (pairp(bd) && alEqual(alHead(bd), "eff")))
		rem1 := func() any {
			if alTruthy(effp) {
				if alTruthy(xaGtypEffCovAtP(name, idx, subst)) {
					return alCons(alCons(alSym("xa-gtyp-eff-cov"), alCons(a, b)), rem)
				} else {
					return alCons(alCons(a, b), rem)
				}
			} else if alEq(m, alSym("strict")) {
				return alCons(alCons(a, b), alCons(alCons(b, a), rem))
			} else if alEq(m, alSym("contra")) {
				return alCons(alCons(b, a), rem)
			} else {
				return alCons(alCons(a, b), rem)
			}
		}()
		return xaGtypPushGArgs(name, mode, alTail(as), alTail(bs), subst, (idx + 1), rem1)
	}
}

// True when any position of `name` requires a post-unification variance re-check (`'strict` always, because
// `xa-gtyp-inv-eq-loop` skips nested open variables; `'inv`/`'contra` when either top-level argument is open).
func xaGtypNeedsRecheckP(name any, mode any, as any, bs any, subst any, idx any) any {
	if ((as == nil) || (bs == nil)) {
		return nil
	} else {
		m := xaGtypInvModeAt(name, mode, idx, subst)
		if alEq(m, alSym("strict")) {
			return true
		} else if ((alEq(m, alSym("inv")) || alEq(m, alSym("contra"))) &&
			(alTruthy(xaGtypOpenUvP(xaGtypDeref(alHead(as), subst))) ||
				alTruthy(xaGtypOpenUvP(xaGtypDeref(alHead(bs), subst))))) {
			return true
		} else {
			return xaGtypNeedsRecheckP(name, mode, alTail(as), alTail(bs), subst, (idx + 1))
		}
	}
}

// Queues a re-check of an invariant or contravariant container/nominal's arguments under the live substitution,
// below the argument pairs so it runs after them.
func xaGtypInvRecheckPush(name any, mode any, as any, bs any, subst any, rem any) any {
	if alTruthy(xaGtypNeedsRecheckP(name, mode, as, bs, subst, 0)) {
		return alCons(alCons(alSym("xa-gtyp-inv-recheck"), []any{name, mode, as, bs}), rem)
	} else {
		return rem
	}
}

// Tests whether any type in `ts` dereferences to an unbound unification variable.
func xaGtypAnyOpenUvP(ts any, subst any) any {
	if (ts == nil) {
		return nil
	} else if alTruthy(xaGtypOpenUvP(xaGtypDeref(alHead(ts), subst))) {
		return true
	} else {
		return xaGtypAnyOpenUvP(alTail(ts), subst)
	}
}

// True when any invariant (`'strict`) or contravariant (`'contra`) argument position of two same-head generic
// applications disagrees structurally (or pairs gradual `any` with an effect-claiming type), excluding nominal
// `("eff" ...)` arguments so `xa-gtyp-join-eval` keeps raising the direct invariant-effect error on them.
func xaGtypArgsSplitP(name any, mode any, as any, bs any, subst any, idx any) any {
	if ((as == nil) || (bs == nil)) {
		return nil
	} else {
		m := xaGtypInvModeAt(name, mode, idx, subst)
		a := xaGtypDeref(alHead(as), subst)
		b := xaGtypDeref(alHead(bs), subst)
		effp := (pairp(a) && alEqual(alHead(a), "eff") && pairp(b) && alEqual(alHead(b), "eff"))
		if ((alEq(m, alSym("strict")) || alEq(m, alSym("contra"))) &&
			(effp == nil) &&
			((xaGtypInvEqLoop([]any{alCons(a, b)}, subst) == nil) ||
				alTruthy(xaGtypAnyClaimPairBadP([]any{alCons(a, b)}, subst, 0)))) {
			return true
		} else {
			return xaGtypArgsSplitP(name, mode, alTail(as), alTail(bs), subst, (idx + 1))
		}
	}
}

// True when a join meets two same-head `(pid M)` or invariant/contravariant user generic values whose
// invariant/contravariant arguments differ. An element-wise join would widen a protocol or sink input, so
// branch and container joins keep both as the closed union `(or d1 d2)` instead.
func xaGtypPidSplitP(d1 any, d2 any, subst any) any {
	return alAnd(
		pairp(d1),
		func() any {
			return alAnd(
				pairp(d2),
				func() any {
					return alAnd(
						alEqual(alHead(d1), "g"),
						func() any {
							return alAnd(
								alEqual(alHead(d2), "g"),
								func() any {
									return alAnd(
										alEqual(nth(1, d1), nth(1, d2)),
										func() any {
											return alAnd(
												alEqual(xaListLen(nth(2, d1)), xaListLen(nth(2, d2))),
												func() any {
													return xaGtypArgsSplitP(nth(1, d1), xaGtypInvMode(nth(1, d1)), nth(2, d1), nth(2, d2), subst, 0)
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

// Unifies two generic type terms (`t1` actual against `t2` expected) against `(subst . next-uid)` and returns `(ok . updated-dyn)`;
// an unknown actual fails only against a positively claiming expected type, an unknown expected type only against a negatively claiming actual, and an unknown actual binds the open expected variables to `any`.
func xaGtypUnifyOne(t1 any, t2 any, dyn any) any {
	p1 := alOr(xaGtypJaP(t1), func() any { return xaGtypEaP(t1) })
	a1 := alOr((t1 == nil), func() any { return p1 })
	a2 := alOr(
		(t2 == nil),
		func() any {
			return alOr(xaGtypJaP(t2), func() any { return xaGtypEaP(t2) })
		},
	)
	d2 := func() any { if alTruthy(p1) { return xaGtypDerefRaw(t2, alHead(dyn)) }; return nil }()
	if (alTruthy(p1) && alTruthy(xaGtypOpenUvP(d2))) {
		return alCons(true, alCons(xaAvlPut(xaGtypUvKey(nth(1, d2)), t1, alHead(dyn)), alTail(dyn)))
	} else if (alTruthy(a1) && alTruthy(xaGtypEffCastBadP(t2, xaGtypAbsorbUnkDeep(t2, alHead(dyn))))) {
		return alCons(nil, dyn)
	} else if alTruthy(a1) {
		return alCons(true, alCons(xaGtypAbsorbUnkDeep(t2, alHead(dyn)), alTail(dyn)))
	} else if alTruthy(xaGtrecMapBoundaryP(t1, t2, alHead(dyn))) {
		return alCons(true, alCons(xaGtypAbsorbUnkDeep(t2, alHead(dyn)), alTail(dyn)))
	} else if (alTruthy(a2) && alTruthy(xaGtypEffClaimNegP(t1, alHead(dyn)))) {
		return alCons(nil, dyn)
	} else if (alTruthy(a2) ||
		alEqual(t1, "__err__") ||
		alEqual(t2, "__err__") ||
		(stringp(t1) && alEqual(t1, t2))) {
		return alCons(true, dyn)
	} else {
		res := xaGtypUnifyLoop([]any{alCons(t1, t2)}, alHead(dyn))
		return alCons(alHead(res), alCons(alTail(res), alTail(dyn)))
	}
}

// Directionally checks that actual type `ta` satisfies expected type `tk`: scalar/safe-struct refined rigid parameters
// upcast to `rk`, polymorphic container refinements (`pair`/`vec`/`map`/`pvec`/`future`) unify through an opaque
// rigid-element structural view (preventing `any` erasure and concrete element forging), and `"fn"` matches only bare
// `"fn"`, never unifying in reverse or letting a concrete value forge `a`. A container or callable refinement whose
// instance owes a negative effect obligation (a generic re-check marks it) meets neither: a bare `fn`, a bare container
// or one of `any` elements would drop the obligation.
func xaGtypCompatOne(ta any, tk any, dyn any) any {
	subst := alHead(dyn)
	da := xaGtypDeref(ta, subst)
	dk := xaGtypDeref(tk, subst)
	dk0 := func() any { if (pairp(dk) && alEqual(alHead(dk), "?")) { return xaGtypDeref(nth(1, dk), subst) }; return dk }()
	rk := xaGtypTpRefKind(da)
	if ((!(rk == nil)) &&
		(!(dk0 == nil)) &&
		(!(pairp(dk) && alEqual(alHead(dk), "uv"))) &&
		(!(pairp(dk0) && alEqual(alHead(dk0), "tp"))) &&
		(xaGtypEffCastBadP(dk, subst) == nil) &&
		(xaGtypTypeHasTypedPidP(dk, subst) == nil)) {
		ur := xaGtypUnifyOne(ta, tk, dyn)
		if alTruthy(alHead(ur)) {
			return ur
		} else if alTruthy(xaGtypTpScalarRefP(rk)) {
			return xaGtypUnifyOne(rk, dk, dyn)
		} else if alTruthy(xaGtypEffClaimNegP(da, subst)) {
			return alCons(nil, dyn)
		} else if alEqual(rk, "fn") {
			if alEqual(dk0, "fn") {
				return alCons(true, dyn)
			} else {
				return alCons(nil, dyn)
			}
		} else if alTruthy(xaGtypTpPolyRefP(rk)) {
			vw := xaGtypTpPolyView(da, dk0, xaGtypSubstStrictP(subst))
			if (vw == nil) {
				return alCons(nil, dyn)
			} else {
				return xaGtypUnifyOne(vw, dk, dyn)
			}
		} else {
			return alCons(nil, dyn)
		}
	} else {
		return xaGtypUnifyOne(ta, tk, dyn)
	}
}

// Explicit-stack test whether the bottom type `"__err__"` occurs anywhere in the type term `t0` as written (bound
// unification variables are not followed), visiting at most 4x `xa-gtyp-size-lim` cons cells (past that, `t`).
func xaGtypLitBotP(t0 any) any {
	return xaGtypLitBotLoop([]any{t0}, 0)
}

// Worker of `xa-gtyp-lit-bot-p` walking every cons cell of the pending terms `stk`.
func xaGtypLitBotLoop(stk any, n any) any {
	if (stk == nil) {
		return nil
	} else if (n > (4 * xaGtypSizeLim())) {
		return true
	} else if pairp(alHead(stk)) {
		return xaGtypLitBotLoop(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), (n + 1))
	} else if alEqual(alHead(stk), "__err__") {
		return true
	} else {
		return xaGtypLitBotLoop(alTail(stk), (n + 1))
	}
}

// Explicit-stack test whether the bottom type `"__err__"` occurs anywhere in the type term `t0`, also inside the
// bindings `subst` gives its unification variables (bounded like `xa-gtyp-lit-bot-p`).
func xaGtypHasBotP(t0 any, subst any) any {
	return xaGtypHasBotLoop([]any{t0}, subst, 0, nil)
}

// Worker of `xa-gtyp-has-bot-p`; a bound `("uv" id)` cell also queues the binding it dereferences to, once per variable
// (`seen`), so a binding shared through an exponential DAG of variables is walked a single time.
func xaGtypHasBotLoop(stk any, subst any, n any, seen any) any {
	if (stk == nil) {
		return nil
	} else if (n > (4 * xaGtypSizeLim())) {
		return true
	} else if pairp(alHead(stk)) {
		x := alHead(stk)
		s1 := alCons(alHead(x), alCons(alTail(x), alTail(stk)))
		uvp := (alEqual(alHead(x), "uv") && pairp(alTail(x)))
		key := func() any { if alTruthy(uvp) { return xaGtypUvKey(nth(1, x)) }; return nil }()
		if (alTruthy(uvp) && (!(xaSbHasP(key, seen) == nil))) {
			return xaGtypHasBotLoop(alTail(stk), subst, (n + 1), seen)
		} else if alTruthy(uvp) {
			d := xaGtypDeref(x, subst)
			return xaGtypHasBotLoop(
				func() any { if (pairp(d) && alEqual(alHead(d), "uv")) { return alTail(stk) }; return alCons(d, alTail(stk)) }(),
				subst,
				(n + 1),
				xaAvlPut(key, true, seen),
			)
		} else {
			return xaGtypHasBotLoop(s1, subst, (n + 1), seen)
		}
	} else if alEqual(alHead(stk), "__err__") {
		return true
	} else {
		return xaGtypHasBotLoop(alTail(stk), subst, (n + 1), seen)
	}
}

// Bottom-filling retention for a check that accepted actual `a` into the expected or accumulated type `e`. The unifier
// lets a bottom slot (`"__err__"`: a phantom `None` payload, a provably empty list) accept any value, so a check that
// keeps `e` keeps it with each bottom slot replaced by `a`'s matching slot; otherwise `car`, `Some-v` and friends
// would read a concrete (say `!io`-carrying) value back as bottom, which every type accepts. Slots `a` does not line
// up with become gradual `any`, and function parameters keep `e`'s (contravariant) types.
func xaGtypBotFill(a any, e any, subst any) any {
	return xaGtypBotFillEv(a, e, subst, nil, 0, nil)
}

// Constraint form of `xa-gtyp-bot-fill` for a value of type `e` (a bound variable's binding) that flowed into `a`: each
// bottom slot takes `a`'s matching slot, so later values for the variable must also fit it, while slots `a` leaves
// unknown or unaligned stay bottom, as `a` constrains nothing there.
func xaGtypBotNarrow(a any, e any, subst any) any {
	return xaGtypBotFillEv(a, e, subst, nil, 0, true)
}

// Worker of `xa-gtyp-bot-fill` / `xa-gtyp-bot-narrow` (`cm`) over the continuation stack `kstk`, counting visited nodes
// in `n`.
func xaGtypBotFillEv(a any, e any, subst any, kstk any, n any, cm any) any {
	n1 := (n + 1)
	_c := xaGtypSizeChk(n1, (4 * xaGtypSizeLim()))
	de := xaGtypDeref(e, subst)
	d0 := xaGtypDeref(a, subst)
	da := func() any { if alEqual(d0, "__het__") { return nil }; return d0 }()
	if alEqual(de, "__err__") {
		return xaGtypBotFillCont(
			func() any { if (alTruthy(cm) && (da == nil)) { return "__err__" }; return da }(),
			subst,
			kstk,
			n1,
			cm,
		)
	} else if ((!pairp(de)) || (xaGtypHasBotP(de, subst) == nil)) {
		return xaGtypBotFillCont(de, subst, kstk, n1, cm)
	} else if (alEqual(alHead(de), "g") || alEqual(alHead(de), "m")) {
		args := nth(2, de)
		dh := xaGtypBotFillSameHead(de, da, subst)
		as := xaGtypBotFillAlign(de, dh, subst)
		if (!pairp(args)) {
			return xaGtypBotFillCont([]any{alHead(de), nth(1, de), args}, subst, kstk, n1, cm)
		} else if (alTruthy(cm) && (as == nil) && (!(da == nil))) {
			return xaGtypBotFillCont(func() any { if pairp(dh) { return dh }; return da }(), subst, kstk, n1, cm)
		} else {
			return xaGtypBotFillEv(
				alHead(as),
				alHead(args),
				subst,
				alCons([]any{
					0,
					alHead(de),
					nth(1, de),
					nil,
					alTail(as),
					alTail(args),
					xaNthSafe(3, de),
					xaGtypBotFillAlits(de, dh),
				}, kstk),
				n1,
				cm,
			)
		}
	} else if alEqual(alHead(de), "?") {
		return xaGtypBotFillEv(
			func() any {
				if (pairp(da) && alEqual(alHead(da), "?")) {
					return nth(1, da)
				} else if alEqual(da, "nil") {
					return "__err__"
				} else {
					return da
				}
			}(),
			nth(1, de),
			subst,
			alCons([]any{1, xaNthSafe(2, de)}, kstk),
			n1,
			cm,
		)
	} else if alEqual(alHead(de), "fn") {
		return xaGtypBotFillEv(
			func() any {
				if (pairp(da) &&
					alEqual(alHead(da), "fn") &&
					alEqual(xaListLen(nth(1, da)), xaListLen(nth(1, de)))) {
					return nth(2, da)
				} else {
					return nil
				}
			}(),
			nth(2, de),
			subst,
			alCons([]any{2, nth(1, de), xaGtypFnEff(de)}, kstk),
			n1,
			cm,
		)
	} else if (alEqual(alHead(de), "values") && pairp(nth(1, de))) {
		ts := nth(1, de)
		as := func() any {
			if (pairp(da) &&
				alEqual(alHead(da), "values") &&
				alEqual(xaListLen(nth(1, da)), xaListLen(nth(1, de)))) {
				return nth(1, da)
			} else {
				return nil
			}
		}()
		return xaGtypBotFillEv(
			alHead(as),
			alHead(ts),
			subst,
			alCons([]any{3, nil, alTail(as), alTail(ts), xaNthSafe(2, de)}, kstk),
			n1,
			cm,
		)
	} else if alTruthy(xaGtypVnP(de)) {
		return xaGtypBotFillEv(
			func() any {
				if (alTruthy(xaGtypVnP(da)) && alEqual(nth(1, da), nth(1, de))) {
					return nth(2, da)
				} else if (pairp(da) &&
					alEqual(alHead(da), "g") &&
					alEqual(nth(1, da), "vec") &&
					alEqual(xaListLen(nth(2, da)), 1)) {
					return alHead(nth(2, da))
				} else {
					return nil
				}
			}(),
			nth(2, de),
			subst,
			alCons([]any{4, nth(1, de), nth(3, de), xaNthSafe(4, de)}, kstk),
			n1,
			cm,
		)
	} else if (alEqual(alHead(de), "h") && pairp(xaNthSafe(2, de))) {
		ls := nth(2, de)
		as := xaGtypBotFillHlits(de, da)
		if pairp(as) {
			return xaGtypBotFillEv(
				alHead(as),
				alHead(ls),
				subst,
				alCons([]any{5, nth(1, de), nil, alTail(as), alTail(ls), xaGtypHetObl(de)}, kstk),
				n1,
				cm,
			)
		} else if (alTruthy(cm) && (!(da == nil))) {
			return xaGtypBotFillCont(da, subst, kstk, n1, cm)
		} else {
			return xaGtypBotFillCont(
				func() any { if alTruthy(cm) { return de }; return xaGtypMkH(nth(1, de), nil, xaGtypHetOwnObl(de, subst)) }(),
				subst,
				kstk,
				n1,
				cm,
			)
		}
	} else if (alTruthy(cm) && (!(da == nil))) {
		return xaGtypBotFillCont(da, subst, kstk, n1, cm)
	} else {
		return xaGtypBotFillCont(
			func() any { if alTruthy(cm) { return de }; return nil }(),
			subst,
			kstk,
			n1,
			cm,
		)
	}
}

// Continuation step of `xa-gtyp-bot-fill-ev` rebuilding `"g"`/`"m"` (arguments, then vector literal slots, which are
// dropped when they hold bottom and `a` has no matching slots, unless `cm`), `"?"`, `"fn"`, `"values"`, `"vn"` and `"h"`
// terms.
func xaGtypBotFillCont(val any, subst any, kstk any, n any, cm any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			ndone := alCons(val, nth(3, fr))
			as := nth(4, fr)
			es := nth(5, fr)
			lits := nth(6, fr)
			alits := nth(7, fr)
			if pairp(es) {
				return xaGtypBotFillEv(
					alHead(as),
					alHead(es),
					subst,
					alCons([]any{0, nth(1, fr), nth(2, fr), ndone, alTail(as), alTail(es), lits, alits}, rem),
					n,
					cm,
				)
			} else if (lits == nil) {
				return xaGtypBotFillCont([]any{nth(1, fr), nth(2, fr), reverse(ndone)}, subst, rem, n, cm)
			} else if ((!pairp(lits)) || (xaGtypHasBotP(lits, subst) == nil)) {
				return xaGtypBotFillCont([]any{nth(1, fr), nth(2, fr), reverse(ndone), lits}, subst, rem, n, cm)
			} else if pairp(alits) {
				return xaGtypBotFillEv(
					alHead(alits),
					alHead(lits),
					subst,
					alCons([]any{6, nth(1, fr), nth(2, fr), reverse(ndone), nil, alTail(alits), alTail(lits)}, rem),
					n,
					cm,
				)
			} else if alTruthy(cm) {
				return xaGtypBotFillCont([]any{nth(1, fr), nth(2, fr), reverse(ndone), lits}, subst, rem, n, cm)
			} else {
				return xaGtypBotFillCont([]any{nth(1, fr), nth(2, fr), reverse(ndone)}, subst, rem, n, cm)
			}
		} else if alEqual(kind, 1) {
			return xaGtypBotFillCont(xaGtypMkOptK(val, nth(1, fr)), subst, rem, n, cm)
		} else if alEqual(kind, 2) {
			return xaGtypBotFillCont(xaGtypMkFn(nth(1, fr), val, nth(2, fr)), subst, rem, n, cm)
		} else if alEqual(kind, 3) {
			ndone := alCons(val, nth(1, fr))
			as := nth(2, fr)
			es := nth(3, fr)
			expl := nth(4, fr)
			if pairp(es) {
				return xaGtypBotFillEv(
					alHead(as),
					alHead(es),
					subst,
					alCons([]any{3, ndone, alTail(as), alTail(es), expl}, rem),
					n,
					cm,
				)
			} else {
				return xaGtypBotFillCont(
					func() any { if alTruthy(expl) { return []any{"values", reverse(ndone), true} }; return []any{"values", reverse(ndone)} }(),
					subst,
					rem,
					n,
					cm,
				)
			}
		} else if alEqual(kind, 4) {
			return xaGtypBotFillCont(xaGtypMkVnK(nth(1, fr), val, nth(2, fr), nth(3, fr)), subst, rem, n, cm)
		} else if alEqual(kind, 5) {
			ndone := alCons(val, nth(2, fr))
			as := nth(3, fr)
			es := nth(4, fr)
			if pairp(es) {
				return xaGtypBotFillEv(
					alHead(as),
					alHead(es),
					subst,
					alCons([]any{5, nth(1, fr), ndone, alTail(as), alTail(es), nth(5, fr)}, rem),
					n,
					cm,
				)
			} else {
				return xaGtypBotFillCont(xaGtypMkH(nth(1, fr), reverse(ndone), nth(5, fr)), subst, rem, n, cm)
			}
		} else {
			ndone := alCons(val, nth(4, fr))
			as := nth(5, fr)
			es := nth(6, fr)
			if pairp(es) {
				return xaGtypBotFillEv(
					alHead(as),
					alHead(es),
					subst,
					alCons([]any{6, nth(1, fr), nth(2, fr), nth(3, fr), ndone, alTail(as), alTail(es)}, rem),
					n,
					cm,
				)
			} else {
				return xaGtypBotFillCont([]any{nth(1, fr), nth(2, fr), nth(3, fr), reverse(ndone)}, subst, rem, n, cm)
			}
		}
	}
}

// Slot types of actual `da` lined up with the type arguments of the `"g"`/`"m"` term `de` for `xa-gtyp-bot-fill`: the
// same constructor's arguments, the head of a one-cell `(pair A nil)` for a list element, a list's element and the
// list itself for a pair, or a vector literal's slots for a tuple; nil (every slot unknown) otherwise.
func xaGtypBotFillAlign(de any, da any, subst any) any {
	args := nth(2, de)
	nm := nth(1, de)
	if (!pairp(da)) {
		return nil
	} else if ((alEqual(alHead(da), "g") || alEqual(alHead(da), "m")) &&
		alEqual(nth(1, da), nm) &&
		alEqual(xaListLen(nth(2, da)), xaListLen(args))) {
		return nth(2, da)
	} else if (alEqual(nm, "list") &&
		alEqual(xaListLen(args), 1) &&
		alEqual(alHead(da), "g") &&
		alEqual(nth(1, da), "pair") &&
		alEqual(xaListLen(nth(2, da)), 2) &&
		alEqual(xaGtypDeref(nth(1, nth(2, da)), subst), "nil")) {
		return []any{nth(0, nth(2, da))}
	} else if (alEqual(nm, "pair") &&
		alEqual(xaListLen(args), 2) &&
		alEqual(alHead(da), "g") &&
		alEqual(nth(1, da), "list") &&
		alEqual(xaListLen(nth(2, da)), 1)) {
		return []any{alHead(nth(2, da)), da}
	} else if (alEqual(nm, "tuple") &&
		alEqual(alHead(da), "g") &&
		alEqual(nth(1, da), "vec") &&
		pairp(xaNthSafe(3, da)) &&
		alEqual(xaListLen(nth(3, da)), xaListLen(args))) {
		return nth(3, da)
	} else if (alEqual(nm, "tuple") &&
		alEqual(alHead(da), "h") &&
		alEqual(nth(1, da), "vec") &&
		pairp(xaNthSafe(2, da)) &&
		alEqual(xaListLen(nth(2, da)), xaListLen(args))) {
		return nth(2, da)
	} else {
		return nil
	}
}

// The part of the other side `da` that lines up with the `"g"`/`"m"` term `de` in `xa-gtyp-bot-fill-ev`: the payload of a
// nullable `(? T)`, the only closed-union member with `de`'s constructor and name (nil when none or several), or `da`.
func xaGtypBotFillSameHead(de any, da any, subst any) any {
	if (pairp(da) && alEqual(alHead(da), "?")) {
		return xaGtypBotFillSameHead(de, xaGtypDeref(nth(1, da), subst), subst)
	} else if alTruthy(xaGtypOrP(da)) {
		return xaGtypBotFillOrMember(de, nth(1, da), subst, nil)
	} else {
		return da
	}
}

// The only member of the closed union `ms` sharing the constructor and name of the `"g"`/`"m"` term `de` (the one met so
// far is `found`), else nil.
func xaGtypBotFillOrMember(de any, ms any, subst any, found any) any {
	if (ms == nil) {
		return found
	} else {
		m := xaGtypDeref(alHead(ms), subst)
		if (!(pairp(m) &&
			(alEqual(alHead(m), "g") || alEqual(alHead(m), "m")) &&
			alEqual(nth(1, m), nth(1, de)))) {
			return xaGtypBotFillOrMember(de, alTail(ms), subst, found)
		} else if (found == nil) {
			return xaGtypBotFillOrMember(de, alTail(ms), subst, m)
		} else {
			return nil
		}
	}
}

// Literal slot types of actual `da` lined up with the literal slot list of the `"g"`/`"m"` vector term `de`, else nil.
func xaGtypBotFillAlits(de any, da any) any {
	ls := xaNthSafe(3, de)
	if ((!pairp(ls)) || (!pairp(da))) {
		return nil
	} else if ((alEqual(alHead(da), "g") || alEqual(alHead(da), "m")) &&
		pairp(xaNthSafe(3, da)) &&
		alEqual(xaListLen(nth(3, da)), xaListLen(ls))) {
		return nth(3, da)
	} else if (alEqual(alHead(da), "h") &&
		alEqual(nth(1, da), nth(1, de)) &&
		pairp(xaNthSafe(2, da)) &&
		alEqual(xaListLen(nth(2, da)), xaListLen(ls))) {
		return nth(2, da)
	} else {
		return nil
	}
}

// Slot types of actual `da` lined up with the recorded slots of the heterogeneous vector term `de`, else nil (a
// heterogeneous list records a set of distinct element types, which has no slots to line up).
func xaGtypBotFillHlits(de any, da any) any {
	ls := nth(2, de)
	if ((!(alEqual(nth(1, de), "vec"))) || (!pairp(da))) {
		return nil
	} else if (alEqual(alHead(da), "h") &&
		alEqual(nth(1, da), "vec") &&
		pairp(xaNthSafe(2, da)) &&
		alEqual(xaListLen(nth(2, da)), xaListLen(ls))) {
		return nth(2, da)
	} else if ((alEqual(alHead(da), "g") || alEqual(alHead(da), "m")) &&
		alEqual(nth(1, da), "vec") &&
		pairp(xaNthSafe(3, da)) &&
		alEqual(xaListLen(nth(3, da)), xaListLen(ls))) {
		return nth(3, da)
	} else if (alEqual(alHead(da), "g") &&
		alEqual(nth(1, da), "tuple") &&
		alEqual(xaListLen(nth(2, da)), xaListLen(ls))) {
		return nth(2, da)
	} else {
		return nil
	}
}

// The expected type a container update checks its value `ta` against: the element, slot, key or value type `tk` with
// its bottom slots filled from `ta` (`xa-gtyp-bot-keep`, `any` for an unknown value), since the update keeps that
// filled type; `tk` itself when it holds no bottom.
func xaGtypBotExp(ta any, tk any, subst any) any {
	if alTruthy(xaGtypHasBotP(tk, subst)) {
		return xaGtypBotKeep(ta, tk, subst)
	} else {
		return tk
	}
}

// The type a check keeps after accepting actual `ta` into the expected or accumulated type `tk`: `tk` resolved, with
// its bottom slots filled from `ta` (`xa-gtyp-bot-fill`) when it has any.
func xaGtypBotKeep(ta any, tk any, subst any) any {
	rk := xaGtypResolveEval(tk, subst, nil)
	if alTruthy(xaGtypLitBotP(rk)) {
		return xaGtypResolveEval(xaGtypBotFill(ta, rk, subst), subst, nil)
	} else {
		return rk
	}
}

// Tuple slot types after `vec-set`/`put` stores a value of type `tval` at slot `ridx` (at every slot when `ridx` is
// nil, a non-constant index): each such slot keeps its type with bottom slots filled from `tval` (`xa-gtyp-bot-keep`).
func xaGtypBotKeepSlots(ts any, tval any, ridx any, i any, subst any, acc any) any {
	if (ts == nil) {
		return reverse(acc)
	} else {
		return xaGtypBotKeepSlots(
			alTail(ts),
			tval,
			ridx,
			(i + 1),
			subst,
			alCons(func() any { if ((ridx == nil) || alEqual(i, ridx)) { return xaGtypBotKeep(tval, alHead(ts), subst) }; return alHead(ts) }(), acc),
		)
	}
}

// The last unification variable on the binding chain from the bound variable term `tp`: the one bound to a term that
// is not itself a bound variable, whose binding every alias on the chain shares.
func xaGtypUvChainEnd(tp any, subst any) any {
	v := alGet(subst, xaGtypUvKey(nth(1, tp)))
	if (pairp(v) &&
		alEqual(alHead(v), "uv") &&
		pairp(alTail(v)) &&
		(!(alGet(subst, xaGtypUvKey(nth(1, v))) == nil))) {
		return xaGtypUvChainEnd(v, subst)
	} else {
		return tp
	}
}

// True when the raw ACTUAL term `r` of a unifier pair is a bound, non-rigid unification variable whose binding `tb`
// holds bottom (`xa-gtyp-has-bot-p`) and its values flow into a known receiver `to` (neither `any`, bottom,
// `"__het__"` nor an open variable): the variable is then narrowed to the receiver's slot types once the pair unifies
// (`xa-gtyp-bot-rebind-push`), so a later value cannot refill a slot a receiver already constrained.
func xaGtypBotRebindP(r any, to any, tb any, subst any) any {
	return alAnd(
		pairp(r),
		func() any {
			return alAnd(
				alEqual(alHead(r), "uv"),
				func() any {
					return alAnd(
						pairp(alTail(r)),
						func() any {
							return alAnd(
								(!(alGet(subst, xaGtypUvKey(nth(1, r))) == nil)),
								func() any {
									return alAnd(
										(xaGtypRigidRawP(r, subst) == nil),
										func() any {
											return alAnd(
												(!(to == nil)),
												func() any {
													return alAnd(
														(!(alEqual(to, "__err__"))),
														func() any {
															return alAnd(
																(!(alEqual(to, "__het__"))),
																func() any {
																	return alAnd(
																		(!(pairp(to) && alEqual(alHead(to), "uv"))),
																		func() any {
																			return alAnd(
																				(!(pairp(tb) && alEqual(alHead(tb), "uv"))),
																				func() any {
																					return xaGtypHasBotP(tb, subst)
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
				},
			)
		},
	)
}

// Queues the `'xa-gtyp-bot-rebind` marker below a pair (it runs once the pair unified) narrowing the actual-side
// variable of `(car pr)` to the receiver `t2` (`xa-gtyp-bot-narrow`), so `(app (None) pf (Some r))` of
// `(def (app A) ((x A) (f (fn (A) i64)) (y A)) ...)` cannot hand an `!io` router to a `pf` typed for `!pure` ones.
func xaGtypBotRebindPush(pr any, t1 any, t2 any, subst any, rem any) any {
	return alCons(alCons(alSym("xa-gtyp-bot-rebind"), []any{alSym("bot"), nth(1, xaGtypUvChainEnd(alHead(pr), subst)), t2, t1, true}), rem)
}

// True when `h` is a heterogeneous vector literal type recording its per-slot types, which a tuple check reads as
// exact slot claims (so an h-vec may only take in vectors whose slots satisfy them).
func xaGtypHetVecSlotsP(h any) any {
	return (pairp(h) && alEqual(alHead(h), "h") && alEqual(nth(1, h), "vec") && pairp(xaNthSafe(2, h)))
}

// Joins two optional function effect annotations (`nil` if either is unconstrained, else bitwise union of caps and union of evars).
func xaGtypJoinEff(e1 any, e2 any) any {
	if ((e1 == nil) || (e2 == nil)) {
		return nil
	} else {
		return []any{"eff", (nth(1, e1) | nth(1, e2)), xaFncapUnionCaps(nth(2, e1), nth(2, e2))}
	}
}

// Joins `"nil"` with a dereferenced type `t0`: preserves `nil`/`bool`/`list`/`(? T)`, widens 1-element
// `("g" "pair" (A "nil"))` to `(list A)`, and produces `(? T)` under `--strict-types` or gradual `any` otherwise.
func xaGtypJoinNilWith(t0 any, strictP any) any {
	if (alEqual(t0, "nil") || alEqual(t0, "bool") || alEqual(t0, "list")) {
		return t0
	} else if (pairp(t0) && alEqual(alHead(t0), "?")) {
		return t0
	} else if (pairp(t0) &&
		(alEqual(alHead(t0), "g") || alEqual(alHead(t0), "h")) &&
		alEqual(nth(1, t0), "list")) {
		return t0
	} else if (pairp(t0) &&
		alEqual(alHead(t0), "g") &&
		alEqual(nth(1, t0), "pair") &&
		alEqual(nth(1, nth(2, t0)), "nil")) {
		return []any{"g", "list", []any{nth(0, nth(2, t0))}}
	} else if alTruthy(strictP) {
		return xaGtypMkOpt(t0)
	} else {
		return nil
	}
}

// Reports whether parameter type `ta` is a definite subtype of `tb`, so a contravariant parameter meet can keep the
// stricter side: a non-empty `(pair A (list A))` under `(list A)`, bare `pair` under `list`, and `T` under `(? T)`.
func xaGtypParamSubP(ta any, tb any, subst any) any {
	da := xaGtypDeref(ta, subst)
	db := xaGtypDeref(tb, subst)
	if ((da == nil) || (db == nil)) {
		return nil
	} else if (pairp(db) && alEqual(alHead(db), "?")) {
		return alEqual(xaGtypResolveEval(da, subst, nil), xaGtypResolveEval(nth(1, db), subst, nil))
	} else if (pairp(da) &&
		alEqual(alHead(da), "g") &&
		alEqual(nth(1, da), "pair") &&
		alEqual(xaListLen(nth(2, da)), 2) &&
		pairp(db) &&
		alEqual(alHead(db), "g") &&
		alEqual(nth(1, db), "list") &&
		alEqual(xaListLen(nth(2, db)), 1)) {
		return (alEqual(xaGtypResolveEval(nth(0, nth(2, da)), subst, nil), xaGtypResolveEval(alHead(nth(2, db)), subst, nil)) &&
			alEqual(xaGtypResolveEval(nth(1, nth(2, da)), subst, nil), xaGtypResolveEval(db, subst, nil)))
	} else if (alEqual(da, "pair") && alEqual(db, "list")) {
		return true
	} else {
		return nil
	}
}

// Contravariant meet of a `(list E)` parameter with a non-empty `(pair A B)` one, in either order, as `(type . dyn)`:
// the pair side when it fits the list side (its head into `E` and its tail into `(list E)`, `xa-gtyp-unify-one`),
// so every argument it admits suits both functions; nil for other shapes or when it does not fit, leaving the
// general unification of `xa-gtyp-meet-param-list`. Keeping the pair side unchecked would let
// `(if c f1 f2)` of `f1 ((xs (list (Router !pure))))` and `f2 ((p (pair (Router !io) (list (Router !io)))))` take an
// `!io` router for `f1`, or a `(pair str (list str))` for a `(list i64)`.
func xaGtypMeetListPair(da any, db any, dyn any) any {
	if alTruthy(xaGtypListPairShapesP(da, db)) {
		return xaGtypMeetPairFit(db, da, dyn)
	} else if alTruthy(xaGtypListPairShapesP(db, da)) {
		return xaGtypMeetPairFit(da, db, dyn)
	} else {
		return nil
	}
}

// True when `dl` is a `("g" "list" (E))` term and `dp` a `("g" "pair" (A B))` term.
func xaGtypListPairShapesP(dl any, dp any) any {
	return (pairp(dl) &&
		alEqual(alHead(dl), "g") &&
		alEqual(nth(1, dl), "list") &&
		alEqual(xaListLen(nth(2, dl)), 1) &&
		pairp(dp) &&
		alEqual(alHead(dp), "g") &&
		alEqual(nth(1, dp), "pair") &&
		alEqual(xaListLen(nth(2, dp)), 2))
}

// `(dp . dyn)`, `dp` resolved, when the pair parameter type `dp` unifies into the list parameter type `dl`, else nil.
func xaGtypMeetPairFit(dp any, dl any, dyn any) any {
	ur := xaGtypUnifyOne(dp, dl, dyn)
	if alTruthy(alHead(ur)) {
		return alCons(xaGtypResolveEval(dp, alHead(alTail(ur)), nil), alTail(ur))
	} else {
		return nil
	}
}

// Computes the contravariant parameter meet of two function parameter lists for branch joins, returning `(params . dyn)` or `nil` when incompatible.
func xaGtypMeetParamList(p1 any, p2 any, dyn any, acc any) any {
	if (p1 == nil) {
		return alCons(reverse(acc), dyn)
	} else {
		subst := alHead(dyn)
		da := xaGtypDeref(alHead(p1), subst)
		db := xaGtypDeref(alHead(p2), subst)
		lp := xaGtypMeetListPair(da, db, dyn)
		if alEqual(da, db) {
			return xaGtypMeetParamList(alTail(p1), alTail(p2), dyn, alCons(da, acc))
		} else if (da == nil) {
			return xaGtypMeetParamList(alTail(p1), alTail(p2), dyn, alCons(db, acc))
		} else if (db == nil) {
			return xaGtypMeetParamList(alTail(p1), alTail(p2), dyn, alCons(da, acc))
		} else if alTruthy(xaGtypParamSubP(da, db, subst)) {
			return xaGtypMeetParamList(alTail(p1), alTail(p2), dyn, alCons(da, acc))
		} else if alTruthy(xaGtypParamSubP(db, da, subst)) {
			return xaGtypMeetParamList(alTail(p1), alTail(p2), dyn, alCons(db, acc))
		} else if (stringp(da) &&
			pairp(db) &&
			(alEqual(alHead(db), "g") || alEqual(alHead(db), "m")) &&
			alTruthy(xaGtypGradualCompatP(db, da))) {
			return xaGtypMeetParamList(alTail(p1), alTail(p2), dyn, alCons(db, acc))
		} else if (stringp(db) &&
			pairp(da) &&
			(alEqual(alHead(da), "g") || alEqual(alHead(da), "m")) &&
			alTruthy(xaGtypGradualCompatP(da, db))) {
			return xaGtypMeetParamList(alTail(p1), alTail(p2), dyn, alCons(da, acc))
		} else if (!(lp == nil)) {
			return xaGtypMeetParamList(alTail(p1), alTail(p2), alTail(lp), alCons(alHead(lp), acc))
		} else {
			u1 := xaGtypUnifyOne(da, db, dyn)
			if alTruthy(alHead(u1)) {
				dyn1 := alTail(u1)
				return xaGtypMeetParamList(
					alTail(p1),
					alTail(p2),
					dyn1,
					alCons(xaGtypResolveEval(da, alHead(dyn1), nil), acc),
				)
			} else {
				u2 := xaGtypUnifyOne(db, da, dyn)
				if alTruthy(alHead(u2)) {
					dyn1 := alTail(u2)
					return xaGtypMeetParamList(
						alTail(p1),
						alTail(p2),
						dyn1,
						alCons(xaGtypResolveEval(db, alHead(dyn1), nil), acc),
					)
				} else {
					return nil
				}
			}
		}
	}
}

// Unindexed widening of a length-indexed vector term, used when a branch join cannot keep the length.
func xaGtypVnWide(d any) any {
	if alEqual(nth(1, d), "vec") {
		return []any{"g", "vec", []any{nth(2, d)}}
	} else {
		return nth(1, d)
	}
}

// Joins a length-indexed vector with another type. The join never invents an element type: equal kind,
// element and length keep the index; a differing length keeps the element and drops the index; a differing
// element drops to the bare vector kind (which claims nothing about elements) or to gradual `any`.
func xaGtypJoinVn(d1 any, d2 any, subst any) any {
	if (alTruthy(xaGtypVnP(d1)) && alTruthy(xaGtypVnP(d2))) {
		if (alEqual(nth(1, d1), nth(1, d2)) == nil) {
			return nil
		} else if (alEqual(nth(2, d1), nth(2, d2)) == nil) {
			if alEqual(nth(1, d1), "vec") {
				return nil
			} else {
				return nth(1, d1)
			}
		} else if ((!(xaVecnDerefLen(nth(3, d1), subst) == nil)) &&
			alEqual(xaVecnDerefLen(nth(3, d1), subst), xaVecnDerefLen(nth(3, d2), subst))) {
			return xaGtypMkVnK(
				nth(1, d1),
				nth(2, d1),
				xaVecnDerefLen(nth(3, d1), subst),
				alOr(xaNthSafe(4, d1), func() any { return xaNthSafe(4, d2) }),
			)
		} else {
			return xaGtypVnWide(d1)
		}
	} else if alTruthy(xaGtypVnP(d1)) {
		return xaGtypJoinVnOne(d1, d2, subst)
	} else {
		return xaGtypJoinVnOne(d2, d1, subst)
	}
}

// Element term of a non-indexed vector partner (`(vec T)`), or the marker `'none` when the partner claims
// nothing about its elements, so a join can tell "unknown element" from "different element".
func xaGtypJoinVnOtherElem(dother any) any {
	if (pairp(dother) &&
		alEqual(alHead(dother), "g") &&
		alEqual(nth(1, dother), "vec") &&
		alEqual(xaListLen(nth(2, dother)), 1)) {
		return alHead(nth(2, dother))
	} else {
		return alSym("none")
	}
}

// Joins a length-indexed vector `dv` with a non-indexed partner. A bare polymorphic `"vec"` claims nothing about its
// elements, so joining it with `(vec T N)` always drops to bare `"vec"` (never inventing `T` for the unknown elements).
// A bare packed kind (`i64-vec`, `f64-vec`, ...) already guarantees its element type, so its gradual join keeps `dv`'s
// length as an INFERRED index (static index rejection stays off, runtime guard stays on). A `(vec T)` partner with the
// same element keeps that element and drops only the length; anything else falls back to `"vec"` or `nil`.
func xaGtypJoinVnOne(dv any, dother any, subst any) any {
	oe := xaGtypJoinVnOtherElem(dother)
	if (alEqual(dother, nth(1, dv)) && alEqual(dother, "vec")) {
		return "vec"
	} else if alEqual(dother, nth(1, dv)) {
		return xaGtypMkVnK(nth(1, dv), nth(2, dv), nth(3, dv), alSym("inf"))
	} else if (alEqual(nth(1, dv), "vec") && (!(alEq(oe, alSym("none")))) && alEqual(oe, nth(2, dv))) {
		return dother
	} else if (alEqual(nth(1, dv), "vec") &&
		pairp(dother) &&
		alEqual(alHead(dother), "g") &&
		alEqual(nth(1, dother), "vec")) {
		return "vec"
	} else if (alEqual(nth(1, dv), "vec") &&
		pairp(dother) &&
		alEqual(alHead(dother), "h") &&
		alEqual(nth(1, dother), "vec")) {
		return "vec"
	} else {
		return nil
	}
}

// Drops the length index from a vector term, leaving the unindexed shape the sequence builtins match on,
// so a term whose length was merely INFERRED (`(i64-vec-from-list (list 1 2))`) is still accepted wherever
// its unindexed kind is; non-indexed terms pass through untouched.
func xaGtypVnUnindex(t0 any) any {
	if alTruthy(xaGtypVnP(t0)) {
		return xaGtypVnWide(t0)
	} else {
		return t0
	}
}

