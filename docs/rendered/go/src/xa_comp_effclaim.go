// [Alien pure view (go) | 39 fns, 0 structs | 0 effectful]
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
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// True when `t0` claims in the NEGATIVE reading: its holder must SUPPLY a value carrying a definite effect contract, so letting it flow into `any` or a bare `fn` hands that obligation to code nothing checks. A bare
// nominal name claims through the negative table (`xa-gtyp-nom-negclaim-p`).
func xaGtypEffClaimNegP(t0 any, subst any) any {
	if stringp(t0) {
		return xaGtypNomNegclaimP(t0, subst)
	} else {
		return alAnd(pairp(t0), func() any { return xaGtypEffClaimPolP([]any{alCons(t0, nil)}, subst, 0) })
	}
}

// Worklist step of `xa-gtyp-any-claim-pair-bad-p`: pushes the paired children of two same-shaped terms.
func xaGtypAnyClaimPush(a any, b any, rem any) any {
	if ((pairp(a) == nil) || (pairp(b) == nil)) {
		return rem
	} else if (alTruthy(xaGtrecTermP(a)) && alTruthy(xaGtrecTermP(b))) {
		return xaGtrecClaimPairs(a, b, rem)
	} else if (alEqual(alHead(a), "fn") &&
		alEqual(alHead(b), "fn") &&
		alEqual(xaListLen(nth(1, a)), xaListLen(nth(1, b)))) {
		return alCons(alCons(nth(2, a), nth(2, b)), xaGtypPushPairs(nth(1, a), nth(1, b), rem))
	} else if ((alEqual(alHead(a), "g") || alEqual(alHead(a), "m")) &&
		(alEqual(alHead(b), "g") || alEqual(alHead(b), "m")) &&
		alEqual(nth(1, a), nth(1, b)) &&
		alEqual(xaListLen(nth(2, a)), xaListLen(nth(2, b)))) {
		return xaGtypPushPairs(nth(2, a), nth(2, b), rem)
	} else if (alEqual(alHead(a), "?") && alEqual(alHead(b), "?")) {
		return alCons(alCons(nth(1, a), nth(1, b)), rem)
	} else if (alEqual(alHead(a), "vn") && alEqual(alHead(b), "vn")) {
		return alCons(alCons(nth(2, a), nth(2, b)), rem)
	} else if (alEqual(alHead(a), "u") && alEqual(alHead(b), "u")) {
		return alCons(alCons(nth(1, a), nth(1, b)), alCons(alCons(nth(2, a), nth(2, b)), rem))
	} else {
		return rem
	}
}

// True when some `(actual . expected)` pair in `stk` puts a gradual `any` against a claiming type ANYWHERE inside the two terms: `(Sink !e (list any))` versus `(Sink !e (list HO))` hides it one level below the top.
func xaGtypAnyClaimPairBadP(stk any, subst any, n any) any {
	if (stk == nil) {
		return nil
	} else {
		pr := alHead(stk)
		a := xaGtypDeref(alHead(pr), subst)
		b := xaGtypDeref(alTail(pr), subst)
		rem := alTail(stk)
		effp := ((pairp(a) && alEqual(alHead(a), "eff")) || (pairp(b) && alEqual(alHead(b), "eff")))
		if (n > (4 * xaGtypSizeLim())) {
			return true
		} else if alTruthy(effp) {
			return xaGtypAnyClaimPairBadP(rem, subst, (n + 1))
		} else if ((a == nil) && alTruthy(xaGtypEffCastBadAtP(alSym("strict"), b, subst))) {
			return true
		} else if ((b == nil) && alTruthy(xaGtypEffCastBadAtP(alSym("strict"), a, subst))) {
			return true
		} else if ((a == nil) || (b == nil)) {
			return xaGtypAnyClaimPairBadP(rem, subst, (n + 1))
		} else {
			return xaGtypAnyClaimPairBadP(xaGtypAnyClaimPush(a, b, rem), subst, (n + 1))
		}
	}
}

// `xa-gtyp-eff-cast-bad-p` for a type-argument position of variance `m`: an invariant or contravariant position reads both polarities, every other keeps the positive one; the bottom-slot half is unchanged.
func xaGtypEffCastBadAtP(m any, t2 any, subst any) any {
	return alAnd(
		(!(t2 == nil)),
		func() any {
			return alAnd(
				(!(alEqual(t2, "__err__"))),
				func() any {
					return alOr(
						xaGtypEffClaimP([]any{t2}, subst, 0),
						func() any {
							return alOr(
								alAnd(
									(alEq(m, alSym("strict")) || alEq(m, alSym("contra"))),
									func() any {
										return xaGtypEffClaimNegP(t2, subst)
									},
								),
								func() any {
									return xaGtypBotPosLoop(xaGtypClaimPushPol([]any{t2}, true, nil), subst, 0, nil)
								},
							)
						},
					)
				},
			)
		},
	)
}

// True when an invariant or contravariant argument position of two same-head generic applications pairs a gradual `any` with a claiming type, which let `(Sink !e any)` forge a `(Sink !e HO)`; a nominal `("eff" ...)` argument is exempt, as in `xa-gtyp-push-g-args`.
func xaGtypClaimAnyArgsBadP(name any, mode any, as any, bs any, subst any, idx any) any {
	if ((as == nil) || (bs == nil)) {
		return nil
	} else {
		m := xaGtypInvModeAt(name, mode, idx, subst)
		a := xaGtypDeref(alHead(as), subst)
		b := xaGtypDeref(alHead(bs), subst)
		effp := ((pairp(a) && alEqual(alHead(a), "eff")) || (pairp(b) && alEqual(alHead(b), "eff")))
		if ((alEq(m, alSym("strict")) || alEq(m, alSym("contra")) || alEq(m, alSym("inv"))) &&
			(effp == nil) &&
			alTruthy(xaGtypAnyClaimPairBadP([]any{alCons(a, b)}, subst, 0))) {
			return true
		} else {
			return xaGtypClaimAnyArgsBadP(name, mode, alTail(as), alTail(bs), subst, (idx + 1))
		}
	}
}

// Per-position variance check of two same-head generic applications plus the guard above (the direct unification and its deferred re-check both apply them).
func xaGtypInvArgsClaimOkP(name any, mode any, as any, bs any, subst any) any {
	return alAnd(
		xaGtypInvArgsOkP(name, mode, as, bs, subst, 0),
		func() any {
			return (xaGtypClaimAnyArgsBadP(name, mode, as, bs, subst, 0) == nil)
		},
	)
}

// Pushes a `map` field's type arguments onto the variance worklist: the key is invariant for type parameters (`'invt` keeps a nested effect parameter covariant, Wave-T11 Feature 2), the value keeps the enclosing polarity.
func xaGtypTvarPushMap(args any, pol any, rem any) any {
	r1 := func() any { if pairp(args) { return alCons(alCons(alHead(args), alSym("invt")), rem) }; return rem }()
	if (pairp(args) && pairp(alTail(args))) {
		return alCons(alCons(alHead(alTail(args)), pol), r1)
	} else {
		return r1
	}
}

// True when `a` makes a definite effect claim in either polarity.
func xaGtypEffClaimEitherP(a any, subst any) any {
	return alOr(xaGtypEffClaimP([]any{a}, subst, 0), func() any { return xaGtypEffClaimNegP(a, subst) })
}

// True when one call argument needs no unification: an expected `any` takes any actual that owes no effect obligation, and an unknown actual meets any expected type that claims nothing.
func xaGtypArgSkipP(ta any, tk any, dyn any) any {
	return alOr(
		alAnd(
			alOr(
				(tk == nil),
				func() any {
					return alOr(xaGtypJaP(tk), func() any { return xaGtypEaP(tk) })
				},
			),
			func() any {
				return (xaGtypEffClaimNegP(ta, alHead(dyn)) == nil)
			},
		),
		func() any {
			return ((ta == nil) && (xaGtypEffCastBadP(tk, xaGtypAbsorbUnkDeep(tk, alHead(dyn))) == nil))
		},
	)
}

// True when collapsing `t1` (`("g"/"m" name args)`) to a bare container or nominal name drops a negative effect
// obligation that its readers would then see as `any`: one owed through a covariant argument or a literal slot
// (`(list pure-g)` as `list`), or a user nominal's own fields. Invariant and contravariant arguments are left to the
// either-polarity erasure rule (`xa-gtyp-eff-erase-args-bad-p`), so a typed pure-protocol pid still meets a bare pid.
func xaGtypEraseNegP(t1 any, subst any) any {
	return alAnd(
		pairp(t1),
		func() any {
			return alAnd(
				(alEqual(alHead(t1), "g") || alEqual(alHead(t1), "m")),
				func() any {
					return alOr(
						xaGtypNomNegclaimP(t1, subst),
						func() any {
							return alOr(
								xaGtypEraseNegArgsP(nth(1, t1), xaGtypInvMode(nth(1, t1)), nth(2, t1), 0, subst),
								func() any {
									return xaGtypAnyNegP(xaNthSafe(3, t1), subst)
								},
							)
						},
					)
				},
			)
		},
	)
}

// Worker of `xa-gtyp-erase-neg-p` over the type arguments `args` of `name` from position `idx`.
func xaGtypEraseNegArgsP(name any, mode any, args any, idx any, subst any) any {
	if (pairp(args) == nil) {
		return nil
	} else {
		m := xaGtypInvModeAt(name, mode, idx, subst)
		if ((!(alEq(m, alSym("strict")))) &&
			(!(alEq(m, alSym("contra")))) &&
			alTruthy(xaGtypEffClaimNegP(alHead(args), subst))) {
			return true
		} else {
			return xaGtypEraseNegArgsP(name, mode, alTail(args), (idx + 1), subst)
		}
	}
}

// True when a type of the list `ts` (nil or not a list: none) owes a negative effect obligation.
func xaGtypAnyNegP(ts any, subst any) any {
	if (pairp(ts) == nil) {
		return nil
	} else if alTruthy(xaGtypEffClaimNegP(alHead(ts), subst)) {
		return true
	} else {
		return xaGtypAnyNegP(alTail(ts), subst)
	}
}

// Join result `r` of two branch types, kept as their closed union when a side owes a negative effect obligation that
// `r` no longer owes (the gradual join widened it to `any`, a bare `fn` or a bare container): `(if c 1 pure-g)` is no
// `any` for `funcall` to feed, and `(if c (vec 1 2) (make-Box pure-g))` no bare `vec` for `at` to read. A result
// demanding bottom where a side owed the obligation (a function meet taking `(Opt __err__)`) accepts nothing there,
// so it stands. When two non-`any` sides widen to `nil`, preserves join-synthesized provenance `("ja" (d1 d2))` so
// no enclosing join can later treat that widened `any` as an explicit `any` and wash it into a claiming member.
func xaGtypJoinKeepNeg(r any, d1 any, d2 any, subst any) any {
	if ((alTruthy(xaGtypEffClaimNegP(d1, subst)) || alTruthy(xaGtypEffClaimNegP(d2, subst))) &&
		(xaGtypEffClaimNegP(r, subst) == nil) &&
		(xaGtypBotPosLoop([]any{alCons(r, nil)}, subst, 0, nil) == nil)) {
		return xaGtypMkOrIn([]any{d1, d2}, subst)
	} else if ((r == nil) && (!(d1 == nil)) && (!(d2 == nil))) {
		return xaGtypMkJa([]any{d1, d2})
	} else {
		return r
	}
}

// `xa-gtyp-join-keep-neg` over a whole branch join of `t1` and `t2`, whose `(type . dyn)` answer is `res`, so every
// arm of `xa-gtyp-join-eval` (`values`, fixed-length vectors, failed variable joins included) keeps the obligation.
func xaGtypJoinTopKeepNeg(t1 any, t2 any, res any) any {
	subst := alHead(alTail(res))
	if (alTruthy(xaGtypEffClaimNegP(t1, subst)) || alTruthy(xaGtypEffClaimNegP(t2, subst))) {
		return alCons(xaGtypJoinKeepNeg(
			alHead(res),
			xaGtypResolveEval(t1, subst, nil),
			xaGtypResolveEval(t2, subst, nil),
			subst,
		), alTail(res))
	} else {
		return res
	}
}

// Element type answer `res` (`(type . dyn)`) of `at`/`vec-ref` on `t0` at index form `idx`, refused when it is `any`
// while `t0` owes a negative effect obligation: a dynamic index into a `(struct Box (f (fn ((fn (i64) i64 !pure))
// i64)))`, or an index into a union holding one, would read `f` as `any` for `funcall` to feed an impure callback.
// Slot 0 of a struct or ADT is its tag, which every generated predicate and accessor reads.
func xaGtypVecrefNegChk(hn any, t0 any, idx any, state any, res any) any {
	if ((xaGtypDeref(alHead(res), alHead(alTail(res))) == nil) &&
		(!(alEqual(idx, 0) && stringp(t0) && alTruthy(xaTypIsStructP(t0)))) &&
		alTruthy(xaGtypEffClaimNegP(t0, alHead(alTail(res))))) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": ", alCat(hn, alCat(" cannot type an element of ", alCat(xaGtypFmtEval(t0, alHead(alTail(res)), nil), alCat(", which holds a value owing an effect obligation (give it a precise type, or read a struct field", " with a literal index or its accessor)"))))))))
	} else {
		return res
	}
}

// `(type . dyn1)` of `(at x idx)`, literal `idx >= 1`, on a struct or ADT `t0` the declared-field path does not type
// (type metadata `tm`): a slot of an ADT owing a negative effect obligation is the closed union of that slot over
// the variants holding it, so `(at (Live pure-g) 1)` keeps its callback contract; otherwise the slot's base type.
func xaGtypNomAtType(t0 any, idx any, tm any, st0 any, dyn1 any) any {
	nt := func() any { if ((!(tm == nil)) && alTruthy(nth(3, tm)) && alTruthy(xaGtypNomNegclaimP(t0, alHead(dyn1)))) { return xaGtypAdtHeldSlots(nth(2, tm), idx, xaGtypTmOwnTmap(tm), st0, nil) }; return nil }()
	return alCons(func() any { if (nt == nil) { return xaGtypNormBase(xaTypStField(t0, idx, st0)) }; return xaGtypMkOr(nt) }(), dyn1)
}

// Declared types of slot `idx` over the variants `vars` of an ADT that hold it (nil when none does), its own
// parameters read through `tmap`.
func xaGtypAdtHeldSlots(vars any, idx any, tmap any, st0 any, acc any) any {
	if (vars == nil) {
		return reverse(acc)
	} else if ((pairp(alHead(vars)) == nil) || (xaListLen(alTail(alHead(vars))) < idx)) {
		return xaGtypAdtHeldSlots(alTail(vars), idx, tmap, st0, acc)
	} else {
		return xaGtypAdtHeldSlots(
			alTail(vars),
			idx,
			tmap,
			st0,
			alCons(xaGtypRawEval(nth((idx - 1), alTail(alHead(vars))), tmap, st0, nil), acc),
		)
	}
}

// At `(apply f a1 ... an xs)` or `(spawn f xs)` with `f` of unknown or bare `fn` type, or a `functionp`-refined type
// parameter, checks every argument and spread element as one filling an `any` parameter (`xa-gtyp-chk-apply-claims`):
// nothing checks what such a callee does with a value owing a negative effect obligation, so `(apply f (list
// pure-g))` is refused as `(id-untyped pure-g)` is.
func xaGtypChkApplyUnkCallee(hn any, arg_vals any, args_orig any, env any, state any, dyn any) any {
	if ((alEqual(hn, "apply") || (alEqual(hn, "spawn") && alEqual(xaListLen(arg_vals), 2))) &&
		pairp(arg_vals) &&
		pairp(alTail(arg_vals)) &&
		alTruthy(func() any {
			ft0 := xaGtypDeref(alHead(arg_vals), alHead(dyn))
			return ((ft0 == nil) || alEqual(ft0, "fn") || alEqual(xaGtypTpRefKind(ft0), "fn"))
		}())) {
		lo := func() any { if pairp(args_orig) { return alHead(reverse(args_orig)) }; return nil }()
		n := (xaListLen(arg_vals) + func() any { if (pairp(lo) && alTruthy(xaAsmProperListP(lo))) { return xaListLen(lo) }; return 1 }())
		return xaGtypChkApplyClaims(
			hn,
			alTail(arg_vals),
			func() any { if pairp(args_orig) { return alTail(args_orig) }; return nil }(),
			xaMacMkNils(n, nil),
			env,
			state,
			dyn,
		)
	} else {
		return dyn
	}
}

// Join of an explicit user-written `any` (`("ea")`) with the other branch's type: keeps the claiming side when it owes
// a negative effect obligation (after message 18 and positive-claim checks in `xa-gtyp-join-any-keep`), else stays `("ea")`.
func xaGtypJoinEa(d1 any, d2 any, subst any) any {
	if (alTruthy(xaGtypEaP(d1)) && alTruthy(xaGtypEffClaimNegP(d2, subst))) {
		return xaGtypJoinAnyKeep(d2, subst)
	} else if (alTruthy(xaGtypEaP(d2)) && alTruthy(xaGtypEffClaimNegP(d1, subst))) {
		return xaGtypJoinAnyKeep(d1, subst)
	} else {
		return []any{"ea"}
	}
}

// Join of an inferred/eliminated gradual `any` (`nil`, not user-written `("ea")`) with the other branch's type: when
// the other side owes a negative effect obligation, runs `xa-gtyp-join-any-keep`'s guards and materializes the closed
// union with opaque `"__unk__"` instead of collapsing to the claiming member; otherwise stays `nil`.
func xaGtypJoinAnyClaim(d1 any, d2 any, subst any) any {
	if ((d1 == nil) && alTruthy(xaGtypEffClaimNegP(d2, subst))) {
		_k := xaGtypJoinAnyKeep(d2, subst)
		return xaGtypMkOrIn([]any{"__unk__", d2}, subst)
	} else if ((d2 == nil) && alTruthy(xaGtypEffClaimNegP(d1, subst))) {
		_k := xaGtypJoinAnyKeep(d1, subst)
		return xaGtypMkOrIn([]any{d1, "__unk__"}, subst)
	} else {
		return nil
	}
}

// The claiming side `d` a join with `any` keeps, once message 18 admits the unknown side flowing into it
// (`xa-nt-gchk-refined-in`): the joined value may be the unknown one, so `(if c x use2)`, with `use2` taking and
// returning a `Port`, must not read `x`'s result as a `Port`. A `d` that also makes a positive effect claim or holds
// bottom (`xa-gtyp-eff-cast-bad-p`, a `(Router !pure)` field beside a `Port`-taking one) is refused: keeping it would
// cast the unknown side into that claim, and widening it to `any` would drop the obligation.
func xaGtypJoinAnyKeep(d any, subst any) any {
	_r := xaNtGchkRefinedIn(nil, d, xaSbGetVal(" ?st0", subst), subst)
	if alTruthy(xaGtypEffCastBadP(d, subst)) {
		panic(alCat("Type error: a value of type any cannot be joined with ", alCat(xaGtypFmtEval(d, subst, nil), ", which owes an effect obligation and makes an effect claim (give the unknown side a precise type)")))
	} else {
		return d
	}
}

// Result of a fold (`map-fold`, `pfold`) whose unknown side `u` (`("ea")`, `("ja" ...)`, or `nil`) meets concrete `d`:
// an explicit `("ea")` keeps a negative-obligation `d` (`xa-gtyp-join-any-keep`), while `"ja"` or inferred `nil` closes
// to an honest union instead of collapsing to `d`; a positive claim or bottom widens to `u`'s kind, else `d`.
func xaGtypFoldUnkJoin(u any, d any, subst any) any {
	if alTruthy(xaGtypEffClaimNegP(d, subst)) {
		if alTruthy(xaGtypEaP(u)) {
			return xaGtypJoinAnyKeep(d, subst)
		} else if alTruthy(xaGtypJaP(u)) {
			return xaGtypMkOrIn([]any{u, d}, subst)
		} else {
			return xaGtypJoinAnyClaim(nil, d, subst)
		}
	} else if alTruthy(xaGtypClaimBotP([]any{d}, subst)) {
		if alTruthy(xaGtypEaP(u)) {
			return []any{"ea"}
		} else {
			return nil
		}
	} else {
		return d
	}
}

// Refuses calling (`funcall`, `apply`, `spawn` or a direct call, named `hn`) the `functionp`-refined type parameter
// `ft` once a generic re-check marks it as owing a negative effect obligation: its instance takes a refined newtype or
// trusts a pure callback, while neither the arguments nor the result are typed here. Returns t otherwise.
func xaGtypTpFnNegChk(hn any, ft any, state any, subst any) any {
	if alTruthy(xaGtypEffClaimNegP(ft, subst)) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": ", alCat(hn, alCat(" cannot call functionp-refined type parameter of type ", alCat(xaGtypFmtEval(ft, subst, nil), ", whose instance owes an effect obligation (give the parameter a precise function type)")))))))
	} else {
		return true
	}
}

// Refines a surviving closed-union member under a predicate outcome, matching scalar narrowing: a held `fixnump` makes
// `int`, `num`, or `"__unk__"` into `i64`; a held `integerp` / `numberp` makes `num` or `"__unk__"` into `int`; a held
// `f64p` / `stringp` / `symbolp` refines `"__unk__"` (and `f64p` refines `num`) to its scalar type; and a failed `f64p`
// or `integerp` / `numberp` narrows `num` to the remaining half.
func xaGtypOrRefineMem(bn any, m any, truth any) any {
	if (alTruthy(truth) && alEqual(m, "__unk__")) {
		if alEqual(bn, "fixnump") {
			return "i64"
		} else if (alEqual(bn, "integerp") || alEqual(bn, "numberp")) {
			return "int"
		} else if alEqual(bn, "f64p") {
			return "f64"
		} else if alEqual(bn, "stringp") {
			return "str"
		} else if alEqual(bn, "symbolp") {
			return "sym"
		} else {
			return m
		}
	} else if (alTruthy(truth) && alEqual(bn, "fixnump") && (alEqual(m, "int") || alEqual(m, "num"))) {
		return "i64"
	} else if (!(alEqual(m, "num"))) {
		return m
	} else if alEqual(bn, "f64p") {
		if alTruthy(truth) {
			return "f64"
		} else {
			return "int"
		}
	} else if (alEqual(bn, "integerp") || alEqual(bn, "numberp")) {
		if alTruthy(truth) {
			return "int"
		} else {
			return "f64"
		}
	} else {
		return m
	}
}

// True when `hn` called with one argument is an unmodified compiler-generated struct or ADT predicate
// (`xa-gtyp-gen-pred-p`): it only tests its argument's tag, so a value owing a negative effect obligation may
// reach its `any` parameter without escaping, as `(Box-p u)` does when it narrows a `(or str Box)` union.
func xaGtypGenPredCallP(hn any, argc any, state any) any {
	n := func() any { if stringp(hn) { return alLen(hn) }; return 0 }()
	return alAnd(
		(argc == 1),
		func() any {
			return alAnd(
				(n > 2),
				func() any {
					return alAnd(
						(alAt(hn, alWrap((n - 2))) == 45),
						func() any {
							return alAnd(
								((alAt(hn, alWrap((n - 1))) == 112) || (alAt(hn, alWrap((n - 1))) == 80)),
								func() any {
									return func() any {
										st0 := alVecRef(state, 3)
										base := alSub(stringDowncase(hn), 0, alWrap((n - 2)))
										return alAnd(
											alOr(
												xaSbHasP(alCat("struct:", base), st0),
												func() any {
													return xaSbHasP(alCat("data:", base), st0)
												},
											),
											func() any {
												return xaGtypGenPredP(hn, base, alVecRef(state, 1), st0)
											},
										)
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

// Checks call arguments passed to an all-`any` signature: every actual must owe no negative effect obligation (`xa-gtyp-eff-claim-neg-p`), matching `xa-gtyp-chk-arg-pairs` on expected `nil` slots, and no function taking a refined newtype may meet the `any` parameter (message 18, `xa-nt-gchk-refined-unk`); a generated struct or ADT predicate is exempt (`xa-gtyp-gen-pred-call-p`).
func xaGtypChkAnyArgs(hn any, args any, state any, dyn any) any {
	if alTruthy(xaGtypGenPredCallP(hn, xaListLen(args), state)) {
		return dyn
	} else {
		_nt := xaNtGchkRefinedUnk(args, state, dyn)
		return xaGtypChkAnyArgsLoop(hn, args, state, dyn)
	}
}

// Worker of `xa-gtyp-chk-any-args` raising the direct call's type error on the first obligated actual.
func xaGtypChkAnyArgsLoop(hn any, args any, state any, dyn any) any {
	if (args == nil) {
		return dyn
	} else {
		ta := alHead(args)
		if alTruthy(xaGtypEffClaimNegP(ta, alHead(dyn))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" expected any, got ", xaGtypFmtEval(ta, alHead(dyn), nil)))))))
		} else {
			return xaGtypChkAnyArgsLoop(hn, alTail(args), state, dyn)
		}
	}
}

// True when `tp` is an explicit user-written gradual `any` term `("ea")`.
func xaGtypEaP(tp any) any {
	return (pairp(tp) && alEqual(alHead(tp), "ea"))
}

// True when `tp` is a join-synthesized gradual `any` term `("ja" ms)` carrying concrete source members (or `'over`).
func xaGtypJaP(tp any) any {
	return (pairp(tp) && alEqual(alHead(tp), "ja"))
}

// Records `"nil"` in a join-synthesized `any` accumulator without charging the non-nil member budget.
// local
func xaGtypJaAddNil(acc any) any {
	if (alEq(acc, alSym("ea")) || alEq(acc, alSym("any")) || alEq(acc, alSym("over"))) {
		return acc
	} else if alTruthy(xaAirH2lBceMemP("nil", alHead(acc))) {
		return acc
	} else {
		return alCons(alCons("nil", alHead(acc)), alTail(acc))
	}
}

// Adds one member to a join-synthesized `any` accumulator `(rev-members . non-nil-count)` capped at `xa-gtyp-or-lim`;
// explicit `("ea")` promotes to `'ea`, inferred `nil` poisons to `'any`, and exceeding the budget marks `'over`.
func xaGtypJaAdd(m any, acc any) any {
	if alEq(acc, alSym("ea")) {
		return alSym("ea")
	} else if alTruthy(xaGtypEaP(m)) {
		return alSym("ea")
	} else if alEq(acc, alSym("any")) {
		return alSym("any")
	} else if (m == nil) {
		return alSym("any")
	} else if alEq(acc, alSym("over")) {
		return alSym("over")
	} else if alEqual(m, "__err__") {
		return acc
	} else if alTruthy(xaGtypJaP(m)) {
		if alEq(nth(1, m), alSym("over")) {
			return alSym("over")
		} else {
			return xaGtypJaAddList(nth(1, m), acc)
		}
	} else if (pairp(m) && alEqual(alHead(m), "?")) {
		return xaGtypJaAdd(nth(1, m), xaGtypJaAddNil(acc))
	} else if (pairp(m) && alEqual(alHead(m), "or")) {
		return xaGtypJaAddList(nth(1, m), acc)
	} else if alTruthy(xaAirH2lBceMemP(m, alHead(acc))) {
		return acc
	} else if alEqual(m, "nil") {
		return alCons(alCons("nil", alHead(acc)), alTail(acc))
	} else if (alTail(acc) >= xaGtypOrLim()) {
		return alSym("over")
	} else {
		return alCons(alCons(m, alHead(acc)), (alTail(acc) + 1))
	}
}

// Folds a member list into a join-synthesized `any` accumulator.
func xaGtypJaAddList(ms any, acc any) any {
	if (ms == nil) {
		return acc
	} else {
		return xaGtypJaAddList(alTail(ms), xaGtypJaAdd(alHead(ms), acc))
	}
}

// Builds a join-synthesized gradual `any` term `("ja" ms)` (or `("ja" 'over)` past the union or deep-size budget,
// `("ea")` when poisoned by explicit `any`, or `nil` when poisoned by inferred `nil` or empty).
func xaGtypMkJa(ms any) any {
	acc := xaGtypJaAddList(ms, alCons(nil, 0))
	if alEq(acc, alSym("ea")) {
		return []any{"ea"}
	} else if alEq(acc, alSym("any")) {
		return nil
	} else if alEq(acc, alSym("over")) {
		return []any{"ja", alSym("over")}
	} else if (alHead(acc) == nil) {
		return nil
	} else {
		rs := reverse(alHead(acc))
		if (xaGtypSexpN([]any{rs}, 0, xaGtypJaDeepLim()) > xaGtypJaDeepLim()) {
			return []any{"ja", alSym("over")}
		} else {
			return []any{"ja", rs}
		}
	}
}

// Deep-size cap (cons cells, nested join provenance included) of the member list one `("ja" ms)` may carry; a larger
// list collapses to the fail-closed `("ja" 'over)`, so `"ja"` (one node in the size budget) never hides growth.
func xaGtypJaDeepLim() any {
	return 256
}

// Counts the cons cells of the trees on worklist `stk`, stopping once the count passes `lim`.
func xaGtypSexpN(stk any, n any, lim any) any {
	if (stk == nil) {
		return n
	} else if (n > lim) {
		return n
	} else if pairp(alHead(stk)) {
		return xaGtypSexpN(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), (n + 1), lim)
	} else {
		return xaGtypSexpN(alTail(stk), n, lim)
	}
}

// Drops `"nil"` entries from a member list tail-recursively.
func xaGtypDropNilLoop(ms any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else if alEqual(alHead(ms), "nil") {
		return xaGtypDropNilLoop(alTail(ms), acc)
	} else {
		return xaGtypDropNilLoop(alTail(ms), alCons(alHead(ms), acc))
	}
}

// Removes `"nil"` from a join-synthesized `("ja" ms)` term for truthy short-circuit positions (`or` non-last operands
// and non-default test-only `cond` clauses), collapsing a lone survivor to itself and an all-`nil` set to `"__err__"`.
func xaGtypJaStripNil(tp any) any {
	if (!alTruthy(xaGtypJaP(tp))) {
		return tp
	} else {
		ms := nth(1, tp)
		if alEq(ms, alSym("over")) {
			return tp
		} else {
			rs := xaGtypDropNilLoop(ms, nil)
			if (rs == nil) {
				return "__err__"
			} else if (alTail(rs) == nil) {
				return alHead(rs)
			} else {
				return []any{"ja", rs}
			}
		}
	}
}

// Joins two dereferenced branch/slot types when at least one is join-synthesized `("ja" ...)` and neither is explicit
// `any` (`("ea")`) or inferred `nil`: materializes the honest closed union when the other side owes a negative effect
// obligation, otherwise extends the join-synthesized provenance.
func xaGtypJoinJa(d1 any, d2 any, subst any) any {
	if (alTruthy(xaGtypJaP(d1)) && alTruthy(xaGtypJaP(d2))) {
		return xaGtypMkJa([]any{d1, d2})
	} else if (alTruthy(xaGtypEffClaimNegP(d1, subst)) || alTruthy(xaGtypEffClaimNegP(d2, subst))) {
		return xaGtypMkOrIn([]any{d1, d2}, subst)
	} else {
		return xaGtypMkJa([]any{d1, d2})
	}
}

// Narrows a join-synthesized `("ja" ms)` local through 1-arg builtin predicate `bn`: container/callable/`pidp` tests
// filter `ms` member by member (keeping `"ja"` provenance instead of widening to bare `"pair"`/`"vec"`/`"fn"`, and
// leaving `'over` un-widened), while scalar tests narrow like `nil`.
func xaGtypNarrowJaPred(bn any, inner any, isopt any, truth any, st0 any) any {
	if alTruthy(xaStrIn(
		bn,
		"pairp",
		"vecp",
		"__xa_plain_vec_p",
		"mapp",
		"pvecp",
		"functionp",
		"futurep",
		"pidp",
	)) {
		ms := nth(1, inner)
		if (pairp(ms) == nil) {
			return nil
		} else if alTruthy(truth) {
			sel := xaGtypOrFilterMay(bn, ms, st0, nil)
			if (sel == nil) {
				return nil
			} else {
				return alCons(true, []any{"ja", sel})
			}
		} else {
			sel := xaGtypOrFilterKeep(bn, ms, st0, nil)
			if alEqual(sel, ms) {
				return nil
			} else if ((sel == nil) && (isopt == nil)) {
				return nil
			} else {
				return alCons(true, []any{"ja", func() any { if alTruthy(isopt) { return alCons("nil", sel) }; return sel }()})
			}
		}
	} else {
		return xaGtypNarrowPredType(bn, nil, truth, st0)
	}
}

