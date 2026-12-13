// [Alien pure view (go) | 70 fns, 0 structs | 18 effectful]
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }

// Kernel-Certified Optimizer Equivalence Verification (--equiv-orig <orig.aln> --file <opt.aln>)
// Recursively normalize a list of subexpressions from fx ops to exact integer ring ops for equiv polynomial checking.
func xanStripFxPolyList(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xanStripFxPolyList(alTail(xs), alCons(xanStripFxPoly(alHead(xs)), acc))
	}
}

// Strip verified-safe fx+/fx-/fx*/fxshl into exact ring ops (+, -, *) for kernel polynomial equivalence fallback.
func xanStripFxPoly(expr any) any {
	if (numberp(expr) || symbolp(expr)) {
		return expr
	} else if (pairp(expr) && alTruthy(xanProperListP(expr)) && symbolp(alHead(expr))) {
		hd := alHead(expr)
		args := alTail(expr)
		if (alEq(hd, alSym("+")) || alEq(hd, alSym("fx+"))) {
			return alCons(alSym("+"), xanStripFxPolyList(args, nil))
		} else if (alEq(hd, alSym("-")) || alEq(hd, alSym("fx-"))) {
			return alCons(alSym("-"), xanStripFxPolyList(args, nil))
		} else if (alEq(hd, alSym("*")) || alEq(hd, alSym("fx*"))) {
			return alCons(alSym("*"), xanStripFxPolyList(args, nil))
		} else if (alEq(hd, alSym("fxshl")) &&
			(xanProperListLen(args) == 2) &&
			numberp(nth(1, args)) &&
			(nth(1, args) >= 0) &&
			(nth(1, args) <= 60)) {
			return []any{alSym("*"), xanStripFxPoly(nth(0, args)), xanPow2Loop(nth(1, args), 1)}
		} else {
			return expr
		}
	} else {
		return expr
	}
}

// Bind pnames2 into env2 using the exact symbolic (vid . kind) entries allocated for pnames1 in env1.
func xanVcBindAlphaParams(pnames1 any, pnames2 any, env1 any, env2 any) any {
	if ((pnames1 == nil) || (pnames2 == nil)) {
		return env2
	} else {
		return xanVcBindAlphaParams(
			alTail(pnames1),
			alTail(pnames2),
			env1,
			alPut(env2, alHead(pnames2), alGet(env1, alHead(pnames1))),
		)
	}
}

// Prove pointwise value equality across matching element/slot lists of (values ...) or (tuple ...) terms.
func xanVcProveValEqList(st any, ids1 any, ks1 any, ids2 any, ks2 any, gEq any, smap any, dmap any, nm any, lamDepth any) any {
	if ((ids1 == nil) && (ids2 == nil)) {
		return alCons(true, st)
	} else if ((ids1 == nil) || (ids2 == nil) || (ks1 == nil) || (ks2 == nil)) {
		return alCons(nil, alCat("Equivalence failed in ", alStr(nm), ": compound value arity mismatch"))
	} else {
		return xanLetOk(
			s1(
				xanVcProveValEq(
					st,
					alHead(ids1),
					alHead(ks1),
					alHead(ids2),
					alHead(ks2),
					gEq,
					smap,
					dmap,
					nm,
					nil,
					lamDepth,
				),
			)(),
			xanVcProveValEqList(
				s1,
				alTail(ids1),
				alTail(ks1),
				alTail(ids2),
				alTail(ks2),
				gEq,
				smap,
				dmap,
				nm,
				lamDepth,
			),
		)
	}
}

// Prove id1 = id2 on a decidable-equality kind by showing the disequality state is dead (kernel-certified CC refutation).
// local
func xanVcProveTneDead(st any, id1 any, id2 any, nm any) any {
	dr := xanStCheckDead(xanStAddTne(st, id1, id2))
	if alEq(alHead(dr), alSym("dead")) {
		return alCons(true, xanStBumpVc(st, 1, 1))
	} else if alEq(alHead(dr), alSym("kernel-err")) {
		return alCons(nil, alTail(dr))
	} else {
		return alCons(nil, alCat("Equivalence failed in ", alStr(nm), ": could not prove optimized value equals original"))
	}
}

// Prove certified semantic equality between two symbolic values (ints via LIA/poly, values/tuples componentwise, pure lambdas extensionally, decidable kinds via CC).
func xanVcProveValEq(st any, id1 any, k1 any, id2 any, k2 any, gEq any, smap any, dmap any, nm any, polyOk any, lamDepth any) any {
	sk1 := xanUnwrapSingleVal(xanStripUtd(k1))
	sk2 := xanUnwrapSingleVal(xanStripUtd(k2))
	if (alTruthy(xanIntKP(sk1)) && alTruthy(xanIntKP(sk2))) {
		eqr := xanVcProveIntEq(st, id1, id2, alCat("opt equivalence in ", alStr(nm)))
		if alTruthy(alHead(eqr)) {
			return eqr
		} else if alTruthy(polyOk) {
			return alCons(true, xanStBumpVc(st, 1, 1))
		} else {
			return eqr
		}
	} else if (id1 == id2) {
		return alCons(true, xanStBumpVc(st, 1, 1))
	} else if ((alTruthy(xanValuesKindP(sk1)) && alTruthy(xanValuesKindP(sk2))) ||
		(alTruthy(xanTupleKindP(sk1)) && alTruthy(xanTupleKindP(sk2)))) {
		tag := func() any { if alTruthy(xanValuesKindP(sk1)) { return alSym("values") }; return alSym("tuple") }()
		d1 := alGet(alAt(st, 1), id1)
		d2 := alGet(alAt(st, 1), id2)
		if (alEq(alAt(d1, 0), alSym("app")) &&
			alEq(alAt(d1, 1), tag) &&
			alEq(alAt(d2, 0), alSym("app")) &&
			alEq(alAt(d2, 1), tag) &&
			(xanProperListLen(alAt(d1, 2)) == xanProperListLen(alAt(d2, 2)))) {
			return xanVcProveValEqList(
				st,
				alAt(d1, 2),
				alTail(sk1),
				alAt(d2, 2),
				alTail(sk2),
				gEq,
				smap,
				dmap,
				nm,
				lamDepth,
			)
		} else if alTruthy(xanKindDecidableEqP(sk1, smap, dmap, map[any]any{})) {
			return xanVcProveTneDead(st, id1, id2, nm)
		} else {
			return alCons(nil, alCat("Equivalence failed in ", alStr(nm), ": unmodeled float/opaque equivalence"))
		}
	} else if (pairp(sk1) &&
		alEq(alHead(sk1), alSym("fn")) &&
		pairp(sk2) &&
		alEq(alHead(sk2), alSym("fn")) &&
		(lamDepth < 4)) {
		d1 := alGet(alAt(st, 1), id1)
		d2 := alGet(alAt(st, 1), id2)
		if (!(alEq(alAt(d1, 0), alSym("var")) &&
			(alLen(d1) >= 4) &&
			alEq(alAt(d2, 0), alSym("var")) &&
			(alLen(d2) >= 4))) {
			return alCons(nil, alCat("Equivalence failed in ", alStr(nm), ": unmodeled opaque function equivalence"))
		} else {
			l1 := alAt(d1, 3)
			l2 := alAt(d2, 3)
			pnames1 := alAt(l1, 0)
			pkinds1 := alAt(l1, 1)
			pguards1 := alAt(l1, 2)
			hasRet1 := alAt(l1, 3)
			finalRk1 := alAt(l1, 4)
			body1 := alAt(l1, 5)
			env1 := alAt(l1, 6)
			pnames2 := alAt(l2, 0)
			pkinds2 := alAt(l2, 1)
			pguards2 := alAt(l2, 2)
			hasRet2 := alAt(l2, 3)
			finalRk2 := alAt(l2, 4)
			body2 := alAt(l2, 5)
			env2 := alAt(l2, 6)
			if (!((xanProperListLen(pnames1) == xanProperListLen(pnames2)) &&
				alEqual(pkinds1, pkinds2) &&
				alEqual(pguards1, pguards2) &&
				alEq(hasRet1, hasRet2) &&
				alEqual(finalRk1, finalRk2))) {
				return alCons(nil, alCat("Equivalence failed in ", alStr(nm), ": lambda signature or guard mismatch"))
			} else {
				stIn := xanStWithEvs(xanStWithCounts(st, 0, 0), xanStEvs(st), nil)
				pv := xanVcAllocParamsG(pnames1, pkinds1, pguards1, 0, stIn, env1, nil, nil, true)
				stL := alAt(pv, 0)
				lamEnv1 := alAt(pv, 1)
				lamEnv2 := xanVcBindAlphaParams(pnames1, pnames2, lamEnv1, env2)
				gLam := xanGeForLambda(gEq)
				lnm := alCat("lambda in ", alStr(nm))
				return xanLetOk(
					(brs1(xanVcEvalProgn(body1, lamEnv1, stL, gLam, finalRk1)))(
						er(
							xanVcCheckEquivBrs1(
								brs1,
								body2,
								lamEnv2,
								gLam,
								finalRk1,
								hasRet1,
								smap,
								dmap,
								lnm,
								nil,
								alWrap((lamDepth + 1)),
								0,
								0,
							),
						),
						tr(xanVcEquivTrapFrom(body2, lamEnv2, body1, lamEnv1, stL, gLam, finalRk1, hasRet1, lnm)),
					),
					alCons(true, xanStBumpVc(
						st,
						alWrap((alWrap((alHead(er) + alHead(tr))) + 1)),
						alWrap((alWrap((alTail(er) + alTail(tr))) + 1)),
					)),
				)
			}
		}
	} else if alTruthy(xanKindDecidableEqP(sk1, smap, dmap, map[any]any{})) {
		return xanVcProveTneDead(st, id1, id2, nm)
	} else {
		return alCons(nil, alCat("Equivalence failed in ", alStr(nm), ": unmodeled float/opaque equivalence"))
	}
}

// Verify each optimized exit branch matches an original exit branch's type, fix61 range, and certified value equality.
func xanVcCheckEquivBrs2(id1 any, k1 any, brs2 any, gEq any, retK any, retGuardedP any, smap any, dmap any, nm any, polyOk any, lamDepth any, vcAcc any, certAcc any) any {
	if (brs2 == nil) {
		return alCons(true, alCons(vcAcc, certAcc))
	} else {
		b2 := alHead(brs2)
		id2 := alAt(b2, 0)
		k2 := alAt(b2, 1)
		st2 := alAt(b2, 2)
		if (!(alTruthy(xanKindGuardCompatP(k2, retK, nil)) &&
			(alTruthy(xanKindCompatP(xanStripUtd(k1), xanStripUtd(k2))) ||
				alTruthy(xanKindCompatP(xanStripUtd(k2), xanStripUtd(k1)))))) {
			return alCons(nil, alCat("Equivalence failed in ", alStr(nm), ": optimized branch type mismatch"))
		} else {
			return xanLetOk(
				(st2b(xanVcCheckRetValue(id2, k2, retK, retGuardedP, st2, alCat("opt ", alStr(nm)))))(sf(xanVcProveValEq(st2b, id1, k1, id2, k2, gEq, smap, dmap, nm, polyOk, lamDepth))),
				xanVcCheckEquivBrs2(
					id1,
					k1,
					alTail(brs2),
					gEq,
					retK,
					retGuardedP,
					smap,
					dmap,
					nm,
					polyOk,
					lamDepth,
					alWrap((vcAcc + alAt(sf, 6))),
					alWrap((certAcc + alAt(sf, 7))),
				),
			)
		}
	}
}

// For each original exit branch, symbolically run the optimized body in the same path state and prove value equality.
func xanVcCheckEquivBrs1(brs1 any, body2 any, env0 any, gEq any, retK any, retGuardedP any, smap any, dmap any, nm any, polyOk any, lamDepth any, vcAcc any, certAcc any) any {
	if (brs1 == nil) {
		return alCons(true, alCons(vcAcc, certAcc))
	} else {
		b1 := alHead(brs1)
		id1 := alAt(b1, 0)
		k1 := alAt(b1, 1)
		st1 := alAt(b1, 2)
		return xanLetOk(
			(rrng(xanVcCheckRetValue(id1, k1, retK, retGuardedP, st1, alCat("orig ", alStr(nm)))))(
				br2(xanVcEvalProgn(body2, env0, xanStWithEvs(rrng, xanStEvs(rrng), true), gEq, retK)),
				er(
					xanVcCheckEquivBrs2(
						id1,
						k1,
						br2,
						gEq,
						retK,
						retGuardedP,
						smap,
						dmap,
						nm,
						polyOk,
						lamDepth,
						0,
						0,
					),
				),
			),
			xanVcCheckEquivBrs1(
				alTail(brs1),
				body2,
				env0,
				gEq,
				retK,
				retGuardedP,
				smap,
				dmap,
				nm,
				polyOk,
				lamDepth,
				alWrap((vcAcc + alHead(er))),
				alWrap((certAcc + alTail(er))),
			),
		)
	}
}

// Prove behavioral equivalence between original and optimized function bodies across every narrowed requires entry pair.
func xanVcProveEquivOnSts(body1 any, body2 any, reqEsts any, gEq any, retK any, retGuardedP any, smap any, dmap any, nm any, polyOk any, vcAcc any, certAcc any) any {
	if (reqEsts == nil) {
		return alCons(true, alCons(vcAcc, certAcc))
	} else {
		es := alHead(reqEsts)
		env1 := alHead(es)
		st1 := alTail(es)
		return xanLetOk(
			(br1(xanVcEvalProgn(body1, env1, st1, gEq, retK)))(er(xanVcCheckEquivBrs1(br1, body2, env1, gEq, retK, retGuardedP, smap, dmap, nm, polyOk, 0, 0, 0))),
			xanVcProveEquivOnSts(
				body1,
				body2,
				alTail(reqEsts),
				gEq,
				retK,
				retGuardedP,
				smap,
				dmap,
				nm,
				polyOk,
				alWrap((vcAcc + alHead(er))),
				alWrap((certAcc + alTail(er))),
			),
		)
	}
}

// Trap-equivalence reverse pass: run body-a in normal mode and re-run body-b in check mode from every exit, so every
// runtime check body-b performs is justified by body-a (body-b never traps on an input where body-a returns).
func xanVcEquivTrapPass(bodyA any, bodyB any, reqEsts any, gEq any, retK any, retGuardedP any, nm any, vcAcc any, certAcc any) any {
	if (reqEsts == nil) {
		return alCons(true, alCons(vcAcc, certAcc))
	} else {
		es := alHead(reqEsts)
		env1 := alHead(es)
		st1 := alTail(es)
		return xanLetOk(
			(er(xanVcEquivTrapFrom(bodyA, env1, bodyB, env1, st1, gEq, retK, retGuardedP, nm)))(),
			xanVcEquivTrapPass(
				bodyA,
				bodyB,
				alTail(reqEsts),
				gEq,
				retK,
				retGuardedP,
				nm,
				alWrap((vcAcc + alHead(er))),
				alWrap((certAcc + alTail(er))),
			),
		)
	}
}

// One reverse trap pass from one entry state: body-a runs in normal mode under env-a, then body-b re-runs in check mode
// under env-b from each of its exits (top-level bodies share one env; alpha-renamed lambda bodies keep their own).
func xanVcEquivTrapFrom(bodyA any, envA any, bodyB any, envB any, st any, gEq any, retK any, retGuardedP any, nm any) any {
	return xanLetOk(
		(bra(xanVcEvalProgn(bodyA, envA, st, gEq, retK)))(),
		xanVcEquivTrapBrs(bra, bodyB, envB, gEq, retK, retGuardedP, nm, 0, 0),
	)
}

// Log body-a's return guard on each exit branch, then re-run body-b from it in check mode (its return guards included);
// `ret-guarded-p` says whether that return guard exists at all (never for `def -> (values ...)` or unannotated lambdas).
func xanVcEquivTrapBrs(bra any, bodyB any, env0 any, gEq any, retK any, retGuardedP any, nm any, vcAcc any, certAcc any) any {
	if (bra == nil) {
		return alCons(true, alCons(vcAcc, certAcc))
	} else {
		b := alHead(bra)
		return xanLetOk(
			(rr(
				xanVcCheckRetValue(
					alAt(b, 0),
					alAt(b, 1),
					retK,
					retGuardedP,
					alAt(b, 2),
					alCat("trap pass ", alStr(nm)),
				),
			))(
				brb(xanVcEvalProgn(bodyB, env0, xanStWithEvs(rr, xanStEvs(rr), true), gEq, retK)),
				cr(xanVcEquivTrapRets(brb, retK, retGuardedP, nm, 0, 0)),
			),
			xanVcEquivTrapBrs(
				alTail(bra),
				bodyB,
				env0,
				gEq,
				retK,
				retGuardedP,
				nm,
				alWrap((vcAcc + alHead(cr))),
				alWrap((certAcc + alTail(cr))),
			),
		)
	}
}

// Justify the return-guard trap events of every check-mode exit branch of the re-run body.
func xanVcEquivTrapRets(brs any, retK any, retGuardedP any, nm any, vcAcc any, certAcc any) any {
	if (brs == nil) {
		return alCons(true, alCons(vcAcc, certAcc))
	} else {
		b := alHead(brs)
		return xanLetOk(
			(sr(
				xanVcCheckRetValue(
					alAt(b, 0),
					alAt(b, 1),
					retK,
					retGuardedP,
					alAt(b, 2),
					alCat("trap pass ", alStr(nm)),
				),
			))(),
			xanVcEquivTrapRets(
				alTail(brs),
				retK,
				retGuardedP,
				nm,
				alWrap((vcAcc + alAt(sr, 6))),
				alWrap((certAcc + alAt(sr, 7))),
			),
		)
	}
}

// Set up shared symbolic parameters and deterministic uninterpreted callees to prove one rewritten defun equivalent.
func xanVcProveDefunEquiv(d1 any, d2 any, sig any, smap any, dmap any, vmap any, fnmap any, tsigs any, cg any, sopmap any, tmap any, normAmap any) any {
	nm := alAt(d1, 0)
	pnames := alAt(sig, 0)
	pkinds := alAt(sig, 1)
	retK := alAt(sig, 2)
	retGuardedP := (!alTruthy(xanValuesKindP(retK)))
	reqs := alAt(sig, 3)
	body1 := alAt(d1, 9)
	body2 := alAt(d2, 9)
	fnTps := alAt(d1, 10)
	fnEps := alAt(d1, 11)
	polyOk := alAnd(
		xanIntKP(retK),
		func() any {
			return alAnd(
				pairp(body1),
				func() any {
					return alAnd(
						(alTail(body1) == nil),
						func() any {
							return alAnd(
								pairp(body2),
								func() any {
									return alAnd(
										(alTail(body2) == nil),
										func() any {
											return xanKCheckPolyLaw(pnames, xanStripFxPoly(alHead(body1)), xanStripFxPoly(alHead(body2)))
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
	st0 := xanStInit()
	pv := xanVcAllocParams(pnames, pkinds, 0, st0, map[any]any{}, nil, nil, true)
	st1 := alAt(pv, 0)
	env0 := alAt(pv, 1)
	pids := alAt(pv, 2)
	adtPs := alAt(pv, 3)
	tpBind := func() any { if (fnTps == nil) { return nil }; return xanBindFnTparams(fnTps, map[any]any{}) }()
	tctx := []any{
		tmap,
		normAmap,
		tpBind,
		xanModBindSyms(fnTps, map[any]any{}),
		xanModBindSyms(fnEps, map[any]any{}),
	}
	gCt := []any{smap, dmap, vmap, fnmap, tsigs, cg, nil, pids, nil, adtPs, 0, sopmap, tctx}
	gEq := []any{smap, dmap, vmap, fnmap, tsigs, cg, nil, pids, nil, adtPs, 4, sopmap, tctx}
	return xanLetOk(
		(reqEsts(xanVcAssumeRequiresEsts(reqs, env0, st1, gCt)))(),
		func() any {
			if (reqEsts == nil) {
				return alCons(nil, alCat("Equivalence error in ", alStr(nm), ": requires precondition is unsatisfiable"))
			} else {
				return xanLetOk(
					p1(
						xanEquivErrIn(
							nm,
							xanVcProveEquivOnSts(
								body1,
								body2,
								reqEsts,
								gEq,
								retK,
								retGuardedP,
								smap,
								dmap,
								nm,
								polyOk,
								0,
								0,
							),
						),
					)(p2(xanEquivErrIn(nm, xanVcEquivTrapPass(body2, body1, reqEsts, gEq, retK, retGuardedP, nm, 0, 0)))),
					alCons(true, alCons(alWrap((alHead(p1) + alHead(p2))), alWrap((alTail(p1) + alTail(p2))))),
				)
			}
		}(),
	)
}

// Name the function in a trap-model equivalence failure ("runtime check ..." becomes "Equivalence failed in f: ...").
func xanEquivErrIn(nm any, r any) any {
	if ((alHead(r) == nil) &&
		stringp(alTail(r)) &&
		(alLen(alTail(r)) >= 14) &&
		alEqual(alSub(alTail(r), 0, 14), "runtime check ")) {
		return alCons(nil, alCat("Equivalence failed in ", alStr(nm), ": ", alTail(r)))
	} else {
		return r
	}
}

// Verify and prove equivalence for a modified effect-polymorphic (!e) function whose original and optimized bodies are both pure.
func xanVcProvePureEffPolyEquiv(d1 any, d2 any, p1 any, p2 any) any {
	nm := alAt(d1, 0)
	smap := alAt(p1, 0)
	dmap := alAt(p1, 1)
	vmap := alAt(p1, 2)
	fnmap1 := alAt(p1, 4)
	tsigs1 := alAt(p1, 6)
	cg1 := alAt(p1, 7)
	sopmap := alAt(p1, 8)
	rec1 := alAt(p1, 9)
	tmap := alAt(p1, 10)
	normAmap := alAt(p1, 11)
	allowed1 := alAt(p1, 12)
	effects1 := alAt(p1, 13)
	fnmap2 := alAt(p2, 4)
	tsigs2 := alAt(p2, 6)
	cg2 := alAt(p2, 7)
	tmap2 := alAt(p2, 10)
	normAmap2 := alAt(p2, 11)
	allowed2 := alAt(p2, 12)
	effects2 := alAt(p2, 13)
	bnd := xanModBindSyms(alAt(d1, 1), map[any]any{})
	tpSet := xanModBindSyms(alAt(d1, 10), map[any]any{})
	epSet := xanModBindSyms(alAt(d1, 11), map[any]any{})
	tctx := []any{tmap, normAmap, tpSet, epSet}
	tctx2 := []any{tmap2, normAmap2, tpSet, epSet}
	name := alStr(nm)
	if ((alAt(d1, 11) == nil) || alTruthy(alAt(d1, 12))) {
		return alCons(nil, alCat("Equivalence failed in ", name, ": cannot prove equivalence of modified effectful or variadic function"))
	} else {
		return xanLetOk(
			(sig(xanTryBuildTsigCore(d1, smap, dmap, rec1, true)))(),
			func() any {
				if (sig == nil) {
					return alCons(nil, alCat("Equivalence failed in ", name, ": cannot prove equivalence of modified untyped effectful function"))
				} else {
					return xanLetOk(
						(_a1r(
							func() any {
								if (alAt(d1, 6) == nil) {
									return alCons(true, nil)
								} else {
									return xanAuditExprList(
										alAt(d1, 6),
										bnd,
										alCat("requires of ", name),
										allowed1,
										effects1,
										dmap,
										smap,
										vmap,
										tctx,
									)
								}
							}(),
						))(
							_a1e(
								func() any {
									if (alAt(d1, 7) == nil) {
										return alCons(true, nil)
									} else {
										return xanAuditExprList(
											alAt(d1, 7),
											alPut(bnd, alSym("result"), true),
											alCat("ensures of ", name),
											allowed1,
											effects1,
											dmap,
											smap,
											vmap,
											tctx,
										)
									}
								}(),
							),
							_a1d(
								func() any {
									if (alAt(d1, 8) == nil) {
										return alCons(true, nil)
									} else {
										return xanAuditExprList(
											alAt(d1, 8),
											bnd,
											alCat("decreases of ", name),
											allowed1,
											effects1,
											dmap,
											smap,
											vmap,
											tctx,
										)
									}
								}(),
							),
							_a1b(xanAuditExprList(alAt(d1, 9), bnd, name, allowed1, effects1, dmap, smap, vmap, tctx)),
							_a2b(
								xanAuditExprList(
									alAt(d2, 9),
									bnd,
									alCat("opt ", name),
									allowed2,
									effects2,
									dmap,
									smap,
									vmap,
									tctx2,
								),
							),
							_v1(xanVcVerifyTypedDefun(d1, sig, smap, dmap, vmap, fnmap1, tsigs1, cg1, sopmap, tmap, normAmap)),
							_v2(xanVcVerifyTypedDefun(d2, sig, smap, dmap, vmap, fnmap2, tsigs2, cg2, sopmap, tmap2, normAmap2)),
						),
						xanVcProveDefunEquiv(d1, d2, sig, smap, dmap, vmap, fnmap1, tsigs1, cg1, sopmap, tmap, normAmap),
					)
				}
			}(),
		)
	}
}

// Verify that a function's name, parameters, types, capabilities, and contracts are unchanged by optimization.
func xanDefunSigEqualP(d1 any, d2 any) any {
	return (alEq(alAt(d1, 0), alAt(d2, 0)) &&
		alEqual(alAt(d1, 1), alAt(d2, 1)) &&
		alEqual(alAt(d1, 2), alAt(d2, 2)) &&
		alEqual(alAt(d1, 3), alAt(d2, 3)) &&
		alEq(alAt(d1, 4), alAt(d2, 4)) &&
		alEqual(alAt(d1, 5), alAt(d2, 5)) &&
		alEqual(alAt(d1, 6), alAt(d2, 6)) &&
		alEqual(alAt(d1, 7), alAt(d2, 7)) &&
		alEqual(alAt(d1, 8), alAt(d2, 8)) &&
		alEqual(alAt(d1, 10), alAt(d2, 10)) &&
		alEqual(alAt(d1, 11), alAt(d2, 11)) &&
		alEq(alAt(d1, 12), alAt(d2, 12)))
}

// Check signature invariance on every defun and prove semantic equivalence for every defun whose body changed.
func xanVerifyOptEquivDefuns(ds1 any, ds2 any, p1 any, p2 any, rwCnt any, vcAcc any, certAcc any) any {
	if (ds1 == nil) {
		return alCons(true, []any{rwCnt, vcAcc, certAcc})
	} else {
		d1 := alHead(ds1)
		d2 := alHead(ds2)
		nm := alAt(d1, 0)
		if (!(alTruthy(xanDefunSigEqualP(d1, d2)))) {
			return xanErrCat("Equivalence failed: signature or contract changed for ", alStr(nm))
		} else if alEqual(alAt(d1, 9), alAt(d2, 9)) {
			return xanVerifyOptEquivDefuns(alTail(ds1), alTail(ds2), p1, p2, rwCnt, vcAcc, certAcc)
		} else {
			tsigs1 := alAt(p1, 6)
			tsigs2 := alAt(p2, 6)
			if alEq(alAt(d1, 4), alSym("effect")) {
				return xanLetOk(
					(eqr(xanVcProvePureEffPolyEquiv(d1, d2, p1, p2)))(),
					xanVerifyOptEquivDefuns(
						alTail(ds1),
						alTail(ds2),
						p1,
						p2,
						alWrap((rwCnt + 1)),
						alWrap((vcAcc + alHead(eqr))),
						alWrap((certAcc + alTail(eqr))),
					),
				)
			} else if (!(alHas(tsigs1, nm) && alHas(tsigs2, nm))) {
				return alCons(nil, alCat("Equivalence failed in ", alStr(nm), ": cannot prove equivalence of modified untyped function"))
			} else {
				return xanLetOk(
					(eqr(
						xanVcProveDefunEquiv(
							d1,
							d2,
							alGet(tsigs1, nm),
							alAt(p1, 0),
							alAt(p1, 1),
							alAt(p1, 2),
							alAt(p1, 4),
							tsigs1,
							alAt(p1, 7),
							alAt(p1, 8),
							alAt(p1, 10),
							alAt(p1, 11),
						),
					))(),
					xanVerifyOptEquivDefuns(
						alTail(ds1),
						alTail(ds2),
						p1,
						p2,
						alWrap((rwCnt + 1)),
						alWrap((vcAcc + alHead(eqr))),
						alWrap((certAcc + alTail(eqr))),
					),
				)
			}
		}
	}
}

// Verify all defuns and laws in a prepared program AST so all callees are proven total and contract-sound.
func xanVerifyPreparedProg(p any) any {
	smap := alAt(p, 0)
	dmap := alAt(p, 1)
	vmap := alAt(p, 2)
	defuns := alAt(p, 3)
	fnmap := alAt(p, 4)
	laws := alAt(p, 5)
	tsigs := alAt(p, 6)
	cg := alAt(p, 7)
	sopmap := alAt(p, 8)
	tmap := alAt(p, 10)
	normAmap := alAt(p, 11)
	return xanLetOk(
		(vdr(
			xanVerifyAllDefuns(
				defuns,
				smap,
				dmap,
				vmap,
				fnmap,
				tsigs,
				cg,
				sopmap,
				alAt(p, 9),
				tmap,
				normAmap,
				0,
				0,
				0,
			),
		))(),
		xanVerifyAllLaws(laws, smap, dmap, vmap, fnmap, tsigs, cg, sopmap, tmap, normAmap, 0, 0, 0),
	)
}

// Master --equiv-orig driver: verify both original and optimized programs and certify equivalence of every rewrite.
func xanVerifyOptEquiv(origSrc string, optSrc string) XanRespair {
	return xanLetOk(
		pr1(xanParseLisp(origSrc))(
			pr2(xanParseLisp(optSrc)),
			p1r(xanPrepareForms(xanT18cEraseForms(pr1, nil))),
			p2r(xanPrepareForms(xanT18cEraseForms(pr2, nil))),
		),
		func() any {
			p1 := p1r
			p2 := p2r
			ds1 := alAt(p1, 3)
			ds2 := alAt(p2, 3)
			if (!(alEqual(alAt(p1, 0), alAt(p2, 0)))) {
				return alCons(nil, "Equivalence failed: struct definitions differ between original and optimized")
			} else if (!(alEqual(alAt(p1, 1), alAt(p2, 1)))) {
				return alCons(nil, "Equivalence failed: data definitions differ between original and optimized")
			} else if (!(alEqual(alAt(p1, 5), alAt(p2, 5)))) {
				return alCons(nil, "Equivalence failed: law definitions differ between original and optimized")
			} else if (!(alEqual(alAt(p1, 10), alAt(p2, 10)) && alEqual(alAt(p1, 11), alAt(p2, 11)))) {
				return alCons(nil, "Equivalence failed: type alias definitions differ between original and optimized")
			} else if (!(xanProperListLen(ds1) == xanProperListLen(ds2))) {
				return alCons(nil, "Equivalence failed: defun count differs between original and optimized")
			} else {
				return xanLetOk(
					vp1(xanVerifyPreparedProg(p1))(
						vp2(xanVerifyPreparedProg(p2)),
						v(xanVerifyOptEquivDefuns(ds1, ds2, p1, p2, 0, 0, 0)),
					),
					alCons(true, []any{xanProperListLen(ds1), alAt(v, 0), alAt(v, 1), alAt(v, 2)}),
				)
			}
		}(),
	)
}

// Prove every good (orig . opt) equivalence pair and reject every bad one: nil when all hold, else the first
// failure, "<tag><n> failed: <reason>" for the n-th good pair or bad-msg for an accepted bad pair.
// local
func xanStEquivSuiteFail(good []any, bad []any, tag string, badMsg string, n int64) any {
	if pairp(good) {
		r := xanVerifyOptEquiv(alHead(alHead(good)), alTail(alHead(good)))
		if alTruthy(alHead(r)) {
			return xanStEquivSuiteFail(alTail(good), bad, tag, badMsg, alWrap((n + 1)))
		} else {
			return alCat(tag, alStr(n), " failed: ", alStr(alTail(r)))
		}
	} else if (bad == nil) {
		return nil
	} else if alTruthy(alHead(xanVerifyOptEquiv(alHead(alHead(bad)), alTail(alHead(bad))))) {
		return badMsg
	} else {
		return xanStEquivSuiteFail(nil, alTail(bad), tag, badMsg, n)
	}
}

// Summarize an equivalence suite's passing counts as " equiv_valid=G/G equiv_bad_rejected=B/B".
// local
func xanStEquivCounts(good []any, bad []any) string {
	g := alStr(xanProperListLen(good))
	b := alStr(xanProperListLen(bad))
	return alCat(" equiv_valid=", g, "/", g, " equiv_bad_rejected=", b, "/", b)
}

// Summarize a passing positive suite's verifier counts as "defuns=D specs=S vcs=V".
// local
func xanStVstats(v any) string {
	return alCat("defuns=", alStr(alAt(v, 0)), " specs=", alStr(alAt(v, 1)), " vcs=", alStr(alAt(v, 3)))
}

// Summarize an all-rejected negative suite as "rejected=N/M".
// local
func xanStRejCount(badR any, srcs XanStrlist) string {
	return alCat("rejected=", alStr(alTail(badR)), "/", alStr(xanProperListLen(srcs)))
}

// Print a [PASS]/[FAIL] self-test result line and return its boolean outcome.
// !caps: !io
func xanStReport(name any, pass any, detail any) any {
	print(alCat(func() any { if alTruthy(pass) { return "[PASS] " }; return "[FAIL] " }(), name, " -- ", detail))
	return pass
}

// Assert that every adversarial source program in a list is rejected by xan-verify-source.
func xanStAllRejected(srcs XanStrlist, idx int64) XanRespair {
	if (srcs == nil) {
		return alCons(true, idx)
	} else {
		r := xanVerifySource(alHead(srcs))
		if (alHead(r) == nil) {
			return xanStAllRejected(alTail(srcs), alWrap((idx + 1)))
		} else {
			return alCons(nil, alCat("case #", alStr(idx), " unexpectedly PASSED: ", alHead(srcs)))
		}
	}
}

// Assert that the direct CG candidate shares the kernel's exact arithmetic and indexing.
// local
func xanStDirectCg() bool {
	big := 1152921504606846976
	h1 := alCons(big, []any{alCons(0, 1), alCons(1, -2)})
	h2 := alCons((1 - big), []any{alCons(0, -1), alCons(1, 2)})
	zeroSum := alCons((0 - big), alTail(h2))
	hyps := []any{h1, xanLinConst(0), h2}
	cert := xanSQuickCg(hyps)
	return ((!(cert == nil)) &&
		alTruthy(xanKCheckRefutation(hyps, nil, nil, map[any]any{}, cert, 0)) &&
		(xanSQuickCg([]any{h1, zeroSum}) == nil) &&
		(!(alTruthy(xanKCheckRefutation([]any{h1, xanLinConst(0), zeroSum}, nil, nil, map[any]any{}, cert, 0)))) &&
		alTruthy(xanKCheckRefutation(
			[]any{xanLinConst(big)},
			nil,
			nil,
			map[any]any{},
			xanSQuickCg([]any{xanLinConst(big)}),
			0,
		)))
}

// Reference direction dedup with exact structural map keys: the specification `xan-s-dedup-active` must match.
// local
func xanStRefDedup(act []any, best any, keyOrder []any) any {
	if (act == nil) {
		return alCons(nil, xanListMap(
			func(k any) any {
				return alGet(best, k)
			},
			reverse(keyOrder),
		))
	} else {
		item := alHead(act)
		lin := alTail(item)
		key := alTail(lin)
		opp := alGet(best, xanLinNegCoeffs(key, nil))
		if ((!(opp == nil)) && ((alHead(lin) + alHead(alTail(opp))) > 0)) {
			return alCons(alCons(item, opp), nil)
		} else {
			prev := alGet(best, key)
			if (prev == nil) {
				return xanStRefDedup(alTail(act), alPut(best, key, item), alCons(key, keyOrder))
			} else if (alHead(lin) > alHead(alTail(prev))) {
				return xanStRefDedup(alTail(act), alPut(best, key, item), keyOrder)
			} else {
				return xanStRefDedup(alTail(act), best, keyOrder)
			}
		}
	}
}

// Reference equality-pair search with exact structural map keys: the specification `xan-s-find-eq-pairs` must match.
// local
func xanStRefEqPairs(act []any, tbl any, eqs []any) []any {
	if (act == nil) {
		return eqs
	} else {
		it := alHead(act)
		lin := alTail(it)
		hit := alGet(tbl, xanLinNegCoeffs(alTail(lin), nil))
		if ((!(hit == nil)) && ((alHead(lin) + alHead(alTail(hit))) == 0)) {
			return xanStRefEqPairs(alTail(act), tbl, alCons(alCons(it, hit), eqs))
		} else {
			return xanStRefEqPairs(alTail(act), alPut(tbl, alTail(lin), it), eqs)
		}
	}
}

// Next state of the self-test's deterministic linear congruential generator (31-bit).
// local
func xanStLcg(x int64) int64 {
	return (alWrap((alWrap((x * 1103515245)) + 12345)) & 2147483647)
}

// Pseudo-random nonzero coefficient: mostly small, sometimes 2^62 (forcing the structural fallback path).
// local
func xanStRandCoeff(x int64) any {
	k := alMod(alShr(x, 8), 9)
	if (k == 0) {
		if ((x & 1) == 0) {
			return 4611686018427387904
		} else {
			return -4611686018427387904
		}
	} else if (k < 5) {
		return alWrap((k - 5))
	} else {
		return alWrap((k - 4))
	}
}

// Pseudo-random canonical coefficient vector over term IDs 0..4 (ascending, nonzero), never empty.
// local
func xanStRandCs(x int64, v int64, acc []any) []any {
	if (v > 4) {
		if (acc == nil) {
			return []any{alCons(2, 1)}
		} else {
			return reverse(acc)
		}
	} else if ((alShr(x, alWrap((v + 3))) & 1) == 1) {
		return xanStRandCs(xanStLcg(x), alWrap((v + 1)), alCons(alCons(v, xanStRandCoeff(xanStLcg(x))), acc))
	} else {
		return xanStRandCs(x, alWrap((v + 1)), acc)
	}
}

// Pseudo-random active rows (idx . (c0 . cs)) dense in repeated and opposite directions.
// local
func xanStRandRows(x int64, i int64, n int64, acc []any) []any {
	if (i >= n) {
		return reverse(acc)
	} else {
		x1 := xanStLcg(x)
		return xanStRandRows(
			xanStLcg(x1),
			alWrap((i + 1)),
			n,
			alCons(alCons(i, alCons(alWrap((alMod(alShr(x1, 5), 7) - 3)), xanStRandCs(x1, 0, nil))), acc),
		)
	}
}

// Compare the table-based dedup and equality search against the structural references on many random batches.
// local
func xanStDedupMatchesRef(seed int64, k int64) bool {
	if (k <= 0) {
		return true
	} else {
		rows := xanStRandRows(seed, 0, alWrap((1 + alMod(seed, 100))), nil)
		mixes := xanSMakeMixes(alMod(seed, 6))
		d := xanSDedupActive(rows, mixes)
		ref := xanStRefDedup(rows, map[any]any{}, nil)
		if (alEqual(d, ref) &&
			alEqual(xanSFindEqPairs(rows, mixes), xanStRefEqPairs(rows, map[any]any{}, nil)) &&
			((!(alHead(d) == nil)) ||
				alEqual(xanSFindEqPairs(alTail(d), mixes), xanStRefEqPairs(alTail(d), map[any]any{}, nil)))) {
			return xanStDedupMatchesRef(xanStLcg(alWrap((seed + k))), alWrap((k - 1)))
		} else {
			panic("non-exhaustive")
		}
	}
}

// Exercise the solver's direction hashing, exact structural fallback, open-addressing dedup against a structural
// reference, normalization watermark, and first-contradiction bank indexing.
// local
func xanStSolverKeys() bool {
	vmax := xanFxMax()
	unit := alTail(xanLinVar(vmax))
	nonunit := []any{alCons(0, 1152921504606846976)}
	mixed := []any{alCons(0, -1), alCons(1, 1)}
	same := []any{alCons(0, -1), alCons(1, -1)}
	edge := []any{alCons(7, -1099511627775), alCons(1099511627775, 1)}
	wide := []any{alCons(7, -1), alCons(1099511627776, 1)}
	hyps := []any{xanLinVar(0), xanLinConst(7), xanLinConst(8)}
	mx := xanSMakeMixes(3)
	first := xanSLoadHyps(hyps, 0, mx, nil)
	large := 1152921504606846977
	pos := alCons(0, alCons(large, mixed))
	neg := alCons(1, alCons((0 - large), xanLinNegCoeffs(mixed, nil)))
	loose := alCons(1, alCons((-1 - large), alTail(alTail(neg))))
	hm := xanSCsHash(mixed, mx, 0)
	bp := alCons(2, alCons(0, nonunit))
	bq := alCons(3, alCons(1, xanLinNegCoeffs(nonunit, nil)))
	ra := alCons(4, alCons(-5, mixed))
	rb := alCons(5, alCons(-6, same))
	rc := alCons(6, alCons(-1, mixed))
	rn := alCons(7, alCons(6, xanLinNegCoeffs(mixed, nil)))
	row := alCons(0, alCons(1, []any{alCons(0, 2), alCons(1, 2)}))
	n0 := xanSGcdNormLoop([]any{row}, map[any]any{}, 1, nil, nil, 0)
	n1 := xanSGcdNormLoop([]any{row}, map[any]any{}, 1, nil, nil, 1)
	return (alEqual(xanSFindEqPairs([]any{pos, neg}, mx), []any{alCons(neg, pos)}) &&
		(xanSFindEqPairs([]any{pos, loose}, mx) == nil) &&
		(xanSCsHash(unit, mx, 0) == nil) &&
		(xanSCsHash(nonunit, mx, 0) == nil) &&
		(xanSCsHash(wide, mx, 0) == nil) &&
		numberp(xanSCsHash(edge, mx, 0)) &&
		numberp(hm) &&
		alEq(xanSCsHash(xanLinNegCoeffs(mixed, nil), mx, 0), alWrap((0 - hm))) &&
		alEq(xanSCsHash(mixed, xanSMakeMixes(0), 0), hm) &&
		(!(alEq(xanSCsHash(same, mx, 0), hm))) &&
		alTruthy(xanSCsNegP(mixed, xanLinNegCoeffs(mixed, nil))) &&
		(!(alTruthy(xanSCsNegP(mixed, same)))) &&
		(!(alTruthy(xanSCsEqP(mixed, []any{alCons(0, -1)})))) &&
		alEq(xanSTableSize(4, 8), 8) &&
		alEq(xanSTableSize(5, 8), 16) &&
		alEqual(xanSDedupActive(nil, mx), alCons(nil, nil)) &&
		alEqual(xanSDedupActive([]any{bp, bq}, mx), alCons(alCons(bq, bp), nil)) &&
		alEqual(xanSDedupActive([]any{ra, rb, rc}, mx), alCons(nil, []any{rc, rb})) &&
		alEqual(xanSDedupActive([]any{ra, rn}, mx), alCons(alCons(rn, ra), nil)) &&
		alEq(xanSCountSignsFused(
			[]any{
				ra,
				rb,
				alCons(8, alCons(0, []any{alCons(9, 1)})),
				alCons(9, alCons(0, []any{alCons(9, -1)})),
			},
			nil,
			i64VecMake(3, 0),
			map[any]any{},
			nil,
		), 0) &&
		alEq(xanSCountSignsFused(
			[]any{
				alCons(8, alCons(0, []any{alCons(1, 1), alCons(9, 1)})),
				alCons(9, alCons(0, []any{alCons(1, -1), alCons(9, 1)})),
			},
			nil,
			i64VecMake(3, 0),
			map[any]any{},
			nil,
		), 9) &&
		alTruthy(xanStDedupMatchesRef(12345, 64)) &&
		alEqual(alAt(n0, 3), []any{[]any{alSym("div"), 0, 2}}) &&
		alEqual(alAt(n0, 4), []any{alCons(1, alCons(1, []any{alCons(0, 1), alCons(1, 1)}))}) &&
		alEq(alAt(n1, 2), 1) &&
		alEqual(alAt(n1, 4), []any{row}) &&
		alEq(alHead(first), 1) &&
		alTruthy(xanKCheckRefutation(hyps, nil, nil, map[any]any{}, []any{alSym("cg"), nil, alHead(first)}, 0)) &&
		alTruthy(xanStDirectCg()))
}

// Test 1: Independent Kernel Forgery Rejection (direct attacks on xan-k-check-*)
// !caps: !io
func xanStKernelForgeries() any {
	terms0 := alPut(alPut(alPut(map[any]any{}, 0, []any{alSym("var"), "x", alSym("int")}), 1, []any{alSym("var"), "y", alSym("int")}), 2, []any{alSym("mul"), 0, 1})
	terms1 := alPut(alPut(alPut(alPut(terms0, 3, []any{alSym("var"), "v", alSym("i64vec")}), 4, []any{alSym("app"), alSym("vlen"), []any{3}, alSym("int")}), 5, []any{alSym("app"), alCons(alSym("vset"), alSym("i64vec")), []any{3, 0, 1}, alSym("i64vec")}), 6, []any{alSym("app"), alCons(alSym("vref"), alSym("i64vec")), []any{5, 0}, alSym("int")})
	h0 := xanLinVarC(0, -1)
	h1 := xanLinVarC(1, -1)
	h2 := xanLinAdd(xanLinVar(0), xanLinConst(-10))
	hyps := []any{h0, h1, h2}
	terms2 := alPut(alPut(alPut(alPut(terms1, 7, []any{alSym("var"), "f", alSym("float")}), 8, []any{alSym("var"), "fv", alSym("f32vec")}), 9, []any{alSym("app"), alCons(alSym("vset"), alSym("f32vec")), []any{8, 0, 7}, alSym("f32vec")}), 10, []any{alSym("app"), alCons(alSym("vref"), alSym("f32vec")), []any{9, 0}, alSym("float")})
	forged := []any{
		xanKCheckRefutation(
			hyps,
			nil,
			nil,
			terms1,
			[]any{alSym("cg"), []any{[]any{alSym("comb"), []any{alCons(0, -1), alCons(2, -1)}}}, 3},
			0,
		),
		xanKCheckRefutation(
			hyps,
			nil,
			nil,
			terms1,
			[]any{alSym("cg"), []any{[]any{alSym("comb"), []any{alCons(0, 0)}}}, 3},
			0,
		),
		xanKCheckRefutation(
			hyps,
			nil,
			nil,
			terms1,
			[]any{alSym("cg"), []any{[]any{alSym("comb"), []any{alCons(99, 1)}}}, 3},
			0,
		),
		xanKCheckRefutation(
			hyps,
			nil,
			nil,
			terms1,
			[]any{alSym("cg"), []any{[]any{alSym("div"), 0, 2}}, 3},
			0,
		),
		xanKCheckRefutation(
			hyps,
			nil,
			nil,
			terms1,
			[]any{alSym("cg"), []any{[]any{alSym("div"), 0, 0}}, 3},
			0,
		),
		xanKCheckRefutation(
			hyps,
			nil,
			nil,
			terms1,
			[]any{alSym("cg"), []any{[]any{alSym("div"), 0, -1}}, 3},
			0,
		),
		xanKCheckRefutation(hyps, nil, nil, terms1, []any{alSym("cg"), nil, 0}, 0),
		xanKCheckRefutation(
			hyps,
			nil,
			nil,
			terms1,
			[]any{alSym("cg"), []any{[]any{alSym("mccormick"), 0, 0, 1}}, 3},
			0,
		),
		xanKCheckRefutation(
			hyps,
			nil,
			nil,
			terms1,
			[]any{alSym("cg"), []any{[]any{alSym("mul-sq"), 2}}, 3},
			0,
		),
		xanKCheckRefutation(
			hyps,
			nil,
			nil,
			terms1,
			[]any{alSym("split"), xanLinVar(3), 0, []any{alSym("cg"), nil, 0}, []any{alSym("cg"), nil, 0}},
			0,
		),
		xanKCheckRefutation(
			hyps,
			[]any{alCons(0, 1)},
			nil,
			terms1,
			[]any{alSym("teq-contra"), 0, 1, []any{alSym("hyp")}},
			0,
		),
		xanKCheckTeq(
			hyps,
			nil,
			terms1,
			[]any{
				alSym("vec-ref-set-same"),
				[]any{alSym("refl"), 0},
				4,
				[]any{alSym("cg"), nil, 0},
				[]any{alSym("cg"), nil, 0},
			},
			6,
			1,
			0,
		),
		xanKCheckPolyLaw(
			[]any{alSym("x"), alSym("y")},
			[]any{alSym("+"), []any{alSym("*"), alSym("x"), alSym("y")}, 1},
			[]any{alSym("+"), []any{alSym("*"), alSym("x"), alSym("y")}, 2},
		),
		xanKCheckPolyLaw([]any{true}, true, true),
		xanKCheckPolyLaw([]any{alSym("x"), alSym("x")}, alSym("x"), alSym("x")),
		xanKCheckPolyLaw(
			[]any{alSym("x")},
			[]any{alSym("let"), []any{[]any{alSym("+"), 99}}, []any{alSym("+"), 1, 2}},
			3,
		),
		xanKCheckRefutation(
			hyps,
			nil,
			nil,
			terms1,
			[]any{alSym("cg"), nil, alBigInt("100000000000000000000")},
			0,
		),
		xanKCheckRefutation(
			hyps,
			nil,
			nil,
			terms1,
			[]any{alSym("cg"), alCons([]any{alSym("div"), 0, 2}, 99), 0},
			0,
		),
		xanKCheckTeq(
			hyps,
			nil,
			terms2,
			[]any{alSym("eq-from-lin"), []any{alSym("cg"), nil, 0}, []any{alSym("cg"), nil, 0}},
			0,
			7,
			0,
		),
		xanKCheckTeq(
			hyps,
			nil,
			terms2,
			[]any{
				alSym("vec-ref-set-same"),
				[]any{alSym("refl"), 0},
				4,
				[]any{alSym("cg"), []any{[]any{alSym("comb"), []any{alCons(0, 1)}}}, 3},
				[]any{alSym("cg"), []any{[]any{alSym("comb"), []any{alCons(0, 1)}}}, 3},
			},
			10,
			7,
			0,
		),
		xanKCheckRefutation(
			nil,
			nil,
			[]any{alCons(0, 1)},
			terms1,
			[]any{alSym("teq-contra"), alBigInt("100000000000000000000"), 1, []any{alSym("refl"), 1}},
			0,
		),
		(!(xanLinCoeff([]any{alCons(0, 1)}, alBigInt("100000000000000000000")) == 0)),
		(xanLinMergeCoeffs([]any{alCons(0, 1)}, []any{alCons(alBigInt("100000000000000000000"), 1)}, nil) == nil),
	}
	hOdd1 := xanLinAdd(xanLinVarC(0, 2), xanLinConst(-1))
	hOdd2 := xanLinAdd(xanLinVarC(0, -2), xanLinConst(1))
	validCg := xanKCheckRefutation(
		[]any{hOdd1, hOdd2},
		nil,
		nil,
		terms1,
		[]any{
			alSym("cg"),
			[]any{
				[]any{alSym("div"), 0, 2},
				[]any{alSym("div"), 1, 2},
				[]any{alSym("comb"), []any{alCons(2, 1), alCons(3, 1)}},
			},
			4,
		},
		0,
	)
	validD3 := xanKCheckPolyLaw(
		[]any{alSym("x"), alSym("y")},
		[]any{
			alSym("*"),
			alSym("y"),
			[]any{alSym("+"), alSym("x"), []any{alSym("*"), alSym("x"), alSym("x")}},
		},
		[]any{
			alSym("*"),
			[]any{alSym("+"), alSym("x"), []any{alSym("*"), alSym("x"), alSym("x")}},
			alSym("y"),
		},
	)
	allRej := alAnd(
		xanListAllP(
			func(r any) any {
				return (r == nil)
			},
			forged,
		),
		func() any {
			return alAnd(validCg, func() any { return alAnd(validD3, func() any { return xanStSolverKeys() }) })
		},
	)
	return xanStReport(
		"kernel-forgeries-rejected",
		allRej,
		func() any { if alTruthy(allRej) { return alCat("rejected=", alStr(xanProperListLen(forged)), "/", alStr(xanProperListLen(forged)), " valid_cg=t valid_deg3=t") }; return "a forged certificate was accepted or valid proof failed" }(),
	)
}

// Test 2: Contracts (clamp, abs, max2, half-nonneg, plet, vectors, lists, fdiv-neg, fxshl)
// !caps: !io
func xanStContracts() any {
	src := alCat("(def clamp ((x i64) (lo i64) (hi i64)) -> i64\n", "  (requires (<= lo hi))\n", "  (ensures (and (>= result lo) (<= result hi)))\n", "  (if (< x lo) lo (if (> x hi) hi x)))\n", "(def abs-val ((x i64)) -> i64\n", "  (requires (> x -1152921504606846976))\n", "  (ensures (>= result 0))\n", "  (if (< x 0) (- 0 x) x))\n", "(def max2 ((a i64) (b i64)) -> i64\n", "  (ensures (and (>= result a) (>= result b)))\n", "  (if (>= a b) a b))\n", "(def half-nonneg ((n i64)) -> i64\n", "  (requires (>= n 0))\n", "  (ensures (>= result 0))\n", "  (/ n 2))\n", "(def div-neg-const () -> i64\n", "  (ensures (and (= result -4) (= (mod 7 -2) -1)))\n", "  (/ 7 -2))\n", "(def plet-contract ((x i64)) -> i64\n", "  (requires (< x 1152921504606846975))\n", "  (ensures (= result (let ((x 1) (y x)) (+ x y))))\n", "  (let ((x 1) (y x)) (+ x y)))\n", "(def sum-empty ((v i64-vec)) -> i64\n", "  (requires (= (i64-vec-len v) 0))\n", "  (ensures (= result 0))\n", "  (i64-vec-sum v))\n", "(def u8-sum-ok ((v u8-vec)) -> i64\n", "  (ensures (>= result 0))\n", "  (u8-vec-sum v))\n", "(def fxshl-ok ((x i64)) -> i64\n", "  (requires (and (>= x -1000) (<= x 1000)))\n", "  (ensures (= result (* x 4)))\n", "  (fxshl x 2))\n", "(def make-len ((n i64)) -> i64\n", "  (requires (and (>= n 0) (<= n 33554432)))\n", "  (ensures (= result n))\n", "  (i64-vec-len (i64-vec-make n 7)))\n", "(def wide-vec-len () -> i64\n", "  (ensures (= result 1))\n", "  (i64-vec-len (i64-vec-set (i64-vec-make 1 9223372036854775807) 0 -9223372036854775808)))\n", "(def set-len ((v i64-vec) (i i64) (x i64)) -> i64\n", "  (requires (and (>= i 0) (< i (i64-vec-len v)) (>= x -1000) (<= x 1000)))\n", "  (ensures (= result (i64-vec-len v)))\n", "  (i64-vec-len (i64-vec-set v i x)))\n", "(def ref-set-same ((v i64-vec) (x i64)) -> i64\n", "  (requires (and (> (i64-vec-len v) 0) (>= x -1000) (<= x 1000)))\n", "  (ensures (= result x))\n", "  (i64-vec-ref (i64-vec-set v 0 x) 0))\n", "(def list-nonneg ((xs (list i64))) -> i64\n", "  (ensures (>= result 0))\n", "  (length xs))\n", "(def list-empty-len ((xs (list i64))) -> i64\n", "  (requires (null xs))\n", "  (ensures (= result 0))\n", "  (len xs))\n", "(def safe-div-mod ((a i64) (d i64)) -> i64\n", "  (requires (> d 0))\n", "  (ensures (and (>= result 0) (< result d)))\n", "  (mod a d))\n", "(def thread-arith ((x i64)) -> i64\n", "  (requires (and (>= x 0) (<= x 1000)))\n", "  (ensures (= result (+ (* x 2) 2)))\n", "  (->> x (+ 1) (* 2)))\n", "(def thread-hygiene ((__th_1 i64)) -> i64\n", "  (requires (and (>= __th_1 0) (<= __th_1 1000)))\n", "  (ensures (= result (+ __th_1 3)))\n", "  (->> __th_1 (+ 1) (+ 2)))\n", "(def thread-inline-ref ((x i64 (and (->> x (<= 0)) (<= x 1000)))) -> (i64 (->> result (<= 2)))\n", "  (->> x (+ 2)))\n", "(def vec-lit-let () -> i64 (ensures (= result 1)) (let ((v #(1 2))) 1))\n", "(def vec-lit-len () -> i64 (ensures (= result 2)) (len #(1 2)))\n", "(def vec-lit-form-len () -> i64 (ensures (= result 2)) (len (__xa_vec_lit 1 \"a\")))\n", "(def vec-lit-empty-len () -> i64 (ensures (= result 0)) (length #()))\n")
	r := xanVerifySource(src)
	return xanStReport(
		"contracts-lia-vec-div",
		alHead(r),
		func() any { if alTruthy(alHead(r)) { return alCat(xanStVstats(alTail(r)), " kernel_certs=", alStr(alAt(alTail(r), 4))) }; return alTail(r) }(),
	)
}

// Test 3: ADTs, Structural Induction, Recursive Decreases, Non-Linear McCormick & Lex Decreases
// !caps: !io
func xanStRecAdt() any {
	src := alCat("(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))\n", "(def eval-expr ((e Expr)) -> i64\n", "  (ensures (and (>= result -1000000) (<= result 1000000)))\n", "  (match e\n", "    ((Lit n) (if (< n -1000000) -1000000 (if (> n 1000000) 1000000 n)))\n", "    ((Add a b) (let ((s (+ (eval-expr a) (eval-expr b))))\n", "                 (if (< s -1000000) -1000000 (if (> s 1000000) 1000000 s))))))\n", "(def size-expr ((e Expr)) -> i64\n", "  (ensures (and (>= result 1) (<= result 1000000)))\n", "  (match e\n", "    ((Lit _) 1)\n", "    ((Add a b) (let ((s (+ 1 (+ (size-expr a) (size-expr b)))))\n", "                 (if (> s 1000000) 1000000 s)))))\n", "(def is-lit ((e Expr)) -> i64\n", "  (match e ((Lit _) 1) (t 0)))\n", "(def is-add ((e Expr)) -> i64\n", "  (match e ((Add _ _) 1) (else 0)))\n", "(def sum-to ((n i64)) -> i64\n", "  (requires (and (>= n 0) (<= n 1000000)))\n", "  (decreases n)\n", "  (ensures (and (>= result 0) (<= result (* n 1000000))))\n", "  (if (= n 0) 0 (+ n (sum-to (- n 1)))))\n", "(def double-down ((n i64)) -> i64\n", "  (requires (and (>= n 0) (<= n 1000000000)))\n", "  (decreases n)\n", "  (ensures (= result (* 2 n)))\n", "  (if (<= n 0) 0 (+ 2 (double-down (- n 1)))))\n", "(def fact ((n i64)) -> i64\n", "  (requires (and (>= n 0) (<= n 20)))\n", "  (decreases n)\n", "  (ensures (and (>= result 1) (<= result 1000000000)))\n", "  (if (<= n 0) 1 (let ((p (* n (fact (- n 1))))) (if (> p 1000000000) 1000000000 p))))\n", "(def lex-down ((m i64) (n i64)) -> i64\n", "  (requires (and (>= m 0) (>= n 0)))\n", "  (decreases m n)\n", "  (ensures (>= result 0))\n", "  (if (= m 0)\n", "    (if (= n 0) 0 (lex-down 0 (- n 1)))\n", "    (if (= n 0) (lex-down (- m 1) 5) (lex-down m (- n 1)))))\n", "(def sq-nonneg ((x i64)) -> i64\n", "  (requires (and (>= x -100000000) (<= x 100000000)))\n", "  (ensures (>= result 0))\n", "  (* x x))\n", "(data Nat (Z) (S (n Nat)))\n", "(def nat-lex ((a Nat) (b Nat)) -> i64\n", "  (ensures (and (>= result 0) (<= result 1000000)))\n", "  (match a\n", "    (Z (match b (Z 0) ((S b1) (let ((r (+ 1 (nat-lex (Z) b1)))) (if (> r 1000000) 1000000 r)))))\n", "    ((S a1) (let ((r (+ 1 (nat-lex a1 (S b))))) (if (> r 1000000) 1000000 r)))))\n", "(def nl-rsum14 ((v1 i64) (v2 i64) (v3 i64) (v4 i64) (v5 i64) (v6 i64) (v7 i64)\n", "                (v8 i64) (v9 i64) (v10 i64) (v11 i64) (v12 i64) (v13 i64) (v14 i64)) -> i64\n", "  (requires (and (>= v1 0) (>= v2 0) (>= v3 0) (>= v4 0) (>= v5 0) (>= v6 0) (>= v7 0)\n", "                 (>= v8 0) (>= v9 0) (>= v10 0) (>= v11 0) (>= v12 0) (>= v13 0) (>= v14 0)\n", "                 (<= (+ v1 (+ v2 (+ v3 (+ v4 (+ v5 (+ v6 (+ v7 (+ v8 (+ v9 (+ v10 (+ v11 (+ v12 (+ v13 v14))))))))))))) 5)))\n", "  (ensures (<= (* v1 v2) 25))\n", "  (* v1 v2))\n")
	r := xanVerifySource(src)
	badRecs := []any{
		"(def buggy-rec ((n i64)) -> i64 (requires (>= n 0)) (decreases n) (ensures (>= result 0)) (if (= n 0) 0 (+ n (buggy-rec (- n 2)))))",
		"(def no-dec ((n i64)) -> i64 (requires (>= n 0)) (ensures (>= result 0)) (if (= n 0) 0 (no-dec (- n 1))))",
		"(def bad-lex ((m i64) (n i64)) -> i64 (requires (and (>= m 0) (>= n 0))) (decreases m n) (ensures (>= result 0)) (if (= m 0) 0 (bad-lex m (+ n 1))))",
		"(def mut-a ((n i64)) -> i64 (requires (>= n 0)) (ensures (>= result 0)) (if (= n 0) 0 (mut-b (- n 1)))) (def mut-b ((n i64)) -> i64 (requires (>= n 0)) (ensures (>= result 0)) (if (= n 0) 0 (mut-a (- n 1))))",
		"(def mut-nc-a ((n i64)) -> i64 (mut-nc-b n)) (def mut-nc-b ((n i64)) -> i64 (mut-nc-a n))",
		"(data PN (PZ) (PS (n PN))) (def ping-pong ((a PN) (b PN)) -> i64 (ensures (= result 0)) (match a ((PS a1) (ping-pong a1 (PS b))) (PZ (match b ((PS b1) (ping-pong (PS a) b1)) (PZ 0)))))",
		"(def lex-leak ((m i64) (n i64)) -> i64 (requires (and (>= m 0) (>= n 0))) (decreases m n) (ensures (= result 999)) (if (= m 0) 999 (progn (lex-leak (- m 1) 5) 0)))",
		"(def self-req ((n i64)) -> i64 (requires (= (self-req n) 999)) (decreases n) (ensures (= result 999)) (if (= n 0) 0 (self-req (- n 1))))",
		"(def self-ens ((n i64)) -> i64 (requires (>= n 0)) (decreases n) (ensures (and (>= result 0) (= (self-ens n) result))) (if (= n 0) 0 (self-ens (- n 1))))",
		"(def recf ((n i64)) -> i64 (requires (>= n 0)) (decreases n) (ensures (>= result 0)) (if (= n 0) 0 (recf (- n 1)))) (law recf (n) (recf n) 0)",
	}
	br := xanStAllRejected(badRecs, 0)
	ok := alAnd(alHead(r), func() any { return alHead(br) })
	return xanStReport(
		"adt-rec-decreases-nonlinear",
		ok,
		func() any {
			if alTruthy(ok) {
				v := alTail(r)
				return alCat("specs=", alStr(alAt(v, 1)), " vcs=", alStr(alAt(v, 3)), " kernel_certs=", alStr(alAt(v, 4)), " bad_rec_rejected=", alStr(alTail(br)))
			} else if (alHead(r) == nil) {
				return alTail(r)
			} else {
				return alTail(br)
			}
		}(),
	)
}

// A diamond into a singleton recursive component must keep its callers
// acyclic. A cycle closed through a contract must still be rejected.
// !caps: !io
func xanStCallGraph() any {
	diamond := xanVerifySource(alCat("(def entry ((n i64)) -> i64 (requires (>= n 0)) (ensures (= result 0)) (if (= n 0) (left n) (right n)))\n", "(def right ((n i64)) -> i64 (requires (>= n 0)) (ensures (= result 0)) (leaf n))\n", "(def left ((n i64)) -> i64 (requires (>= n 0)) (ensures (= result 0)) (leaf n))\n", "(def leaf ((n i64)) -> i64 (requires (>= n 0)) (decreases n) (ensures (= result 0)) (if (= n 0) 0 (leaf (- n 1))))"))
	mutual := xanVerifySource(alCat("(def entry ((n i64)) -> i64 (requires (= (middle n) n)) n)\n", "(def leaf ((n i64)) -> i64 (entry n))\n", "(def middle ((n i64)) -> i64 (leaf n))"))
	self := xanVerifySource("(def entry ((n i64)) -> i64 (decreases n) (ensures (= (entry n) result)) n)")
	untyped := xanVerifySource("(def first (n) (second n)) (def second (n) (first n))")
	direct := xanVerifySource("(def direct (n) (progn (next n) (direct n))) (def next (n) (leaf n)) (def leaf (n) n)")
	ok := alAnd(
		alHead(diamond),
		func() any {
			return alAnd(
				alEqual(alTail(diamond), []any{4, 4, 0, 45, 32}),
				func() any {
					return alAnd(
						(!alTruthy(alHead(mutual))),
						func() any {
							return alAnd(
								xanStrContainsP(alTail(mutual), "in entry: mutually recursive typed function"),
								func() any {
									return alAnd(
										(!alTruthy(alHead(self))),
										func() any {
											return alAnd(
												xanStrContainsP(alTail(self), "inside requires/ensures/decreases"),
												func() any {
													return alAnd(
														(!alTruthy(alHead(untyped))),
														func() any {
															return alAnd(
																xanStrContainsP(alTail(untyped), "in first: recursive untyped pure function"),
																func() any {
																	return alAnd(
																		(!alTruthy(alHead(direct))),
																		func() any {
																			return xanStrContainsP(alTail(direct), "in direct: recursive untyped pure function")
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
	return xanStReport(
		"call-graph-recursion",
		ok,
		func() any { if alTruthy(ok) { return "diamond certified and typed contract cycles and untyped cycles rejected" }; return alCat("diamond=", alStr(diamond), " mutual=", alStr(mutual), " self=", alStr(self), " untyped=", alStr(untyped), " direct=", alStr(direct)) }(),
	)
}

// Test 4: Modules, Generics, Inline Refinements, Laws, Guards, Or-Pats, Hygiene
// !caps: !io
func xanStModulesLawsParity() any {
	src := alCat("(module math\n", "  (export Option None Some Result Ok Err Box make-Box Box-val add-pos)\n", "  (data (Option a) (None) (Some (val a)))\n", "  (data (Result o e) (Ok (val o)) (Err (msg e)))\n", "  (struct (Box a) (val a))\n", "  (def add-pos ((a i64 (and (> a 0) (< a 1000000000))) (b i64 (and (> b 0) (< b 1000000000)))) -> (i64 (> result 0))\n", "    (+ a b))\n", "  (def box-id ((b (Box i64))) -> (Box i64)\n", "    (make-Box (Box-val b)))\n", "  (law add-zero (x) (+ x 0) x)\n", "  (law factor-dist (a b c) (+ (* a b) (* a c)) (* a (+ b c)))\n", "  (law sq-expand (x) (* (+ x 1) (+ x 1)) (+ (* x x) (+ (* 2 x) 1)))\n", "  (law deg3-comm (x y) (* y (+ x (* x x))) (* (+ x (* x x)) y))\n", "  (law let-shadow (x) (let ((x (+ x 1))) x) (+ x 1)))\n", "(module other (verify-theorem add-zero (x) (+ x 0) x))\n", "(module a__b\n", "  (export SBox make-SBox SBox-x mk-sbox OptD NoneD SomeD optd-or Ddu x__y zdu Sdu__t make-Sdu__t Sdu__t-v)\n", "  (struct SBox (x i64))\n", "  (struct Sdu__t (v i64))\n", "  (data OptD (NoneD) (SomeD (v i64)))\n", "  (data Ddu (x__y (v i64)) (zdu))\n", "  (def mk-sbox ((v i64 (> v 0))) -> (SBox (> (SBox-x result) 0)) (make-SBox v))\n", "  (def optd-or ((o OptD) (d i64 (>= d 0))) -> (i64 (>= result 0))\n", "    (match o (NoneD d) ((SomeD n) (if (> n 0) n 0)))))\n", "(import a__b :only (OptD NoneD SomeD Ddu x__y zdu Sdu__t make-Sdu__t Sdu__t-v))\n", "(def use-optd ((o OptD)) -> (i64 (>= result 0))\n", "  (match o (NoneD 0) ((SomeD n) (if (> n -1152921504606846976) (if (>= n 0) n (- 0 n)) 0))))\n", "(def use-dunder-var ((d Ddu)) -> i64\n", "  (ensures (>= result 0))\n", "  (match d ((x__y v) (if (>= v 0) v 0)) (zdu 0)))\n", "(def use-dunder-st ((v i64 (> v 0))) -> (Sdu__t (> (Sdu__t-v result) 0)) (make-Sdu__t v))\n", "(module m_\n", "  (export Ts make-Ts Ts-x)\n", "  (struct Ts (x i64)))\n", "(import m_ :only (Ts make-Ts Ts-x))\n", "(def use-m-us ((v i64 (> v 0))) -> (Ts (> (Ts-x result) 0)) (make-Ts v))\n", "(def list-cons-ok () -> (list i64)\n", "  (ensures (= (len result) 2))\n", "  (cons 1 (cons 2 nil)))\n", "(module app\n", "  (import math :as m :only (add-pos))\n", "  (export bumped bumped-th)\n", "  (def inc1 ((x i64 (and (>= x 0) (< x 999999999)))) -> (i64 (>= result 1)) (+ x 1))\n", "  (def bumped ((x i64 (and (> x 0) (< x 999999999)))) -> (i64 (>= result 2))\n", "    (m/add-pos x 1))\n", "  (def bumped-th ((x i64 (and (> x 0) (< x 999999998)))) -> (i64 (>= result 3))\n", "    (->> x inc1 (m/add-pos 1))))\n", "(law thread-law (x) (->> x (+ 1) (* 2)) (+ (* 2 x) 2))\n", "(import math)\n", "(import app :only (bumped))\n", "(def io-logger ((msg str)) -> i64 (!io !fs-ro) (print msg) 0)\n", "(def opt-positive-or ((o (Option i64)) (d i64 (>= d 0))) -> (i64 (>= result 0))\n", "  (match o (None d) ((Some n) :when (> n 0) n) ((Some _) 0)))\n", "(def score-result ((opt (Option (Result i64 str)))) -> (i64 (>= result 0))\n", "  (match opt\n", "    (None 0)\n", "    ((Some (Ok n)) :when (and (> n 10) (< n 1000000)) (* n 2))\n", "    ((Some (Ok n)) :when (> n 0) n)\n", "    ((Some (Ok _)) 0)\n", "    ((Some (Err _msg)) 0)))\n", "(def nested-res ((flag bool) (x i64)) -> (Option (Result i64 str))\n", "  (if flag (Some (Ok x)) (None)))\n", "(def when-fallthrough ((x i64)) -> (i64 (>= result 0))\n", "  (match x (v :when (and (> v 10) (< v 1000000)) (* v 2)) (v :when (> v 0) v) (_ 0)))\n", "(def when-or-test ((x i64)) -> (i64 (>= result 1))\n", "  (match x ((or 1 2) :when (> x 0) (+ x 10)) (_ 1)))\n", "(def caller-bumped ((n i64 (and (> n 0) (< n 999999999)))) -> (i64 (>= result 2)) (bumped n))\n", "(struct Point (x i64) (y i64))\n", "(def pt-pos ((x i64 (> x 0))) -> (Point (> (Point-x result) 0)) (make-Point x 0))\n", "(def raw-i64-ok () -> Point (make-Point (+ 1152921504606846975 10) 0))\n", "(def req-only ((x i64 (> x 0))) -> i64 x)\n", "(def list-ne ((xs list)) -> (list (not (null result))) (requires (not (null xs))) xs)\n", "(def i32-safe-add-len ((a i32-vec) (b i32-vec)) -> i64\n", "  (requires (= (i32-vec-len a) (i32-vec-len b)) (> (i32-vec-len a) 0))\n", "  (ensures (= result (i32-vec-len a)))\n", "  (i32-vec-len (i32-vec-add a b)))\n", "(def u8-safe-find ((v u8-vec) (s i64)) -> i64\n", "  (requires (and (>= s 0) (<= s (u8-vec-len v))))\n", "  (ensures (and (>= result -1) (< result (u8-vec-len v))))\n", "  (u8-vec-find v 65 s))\n", "(def f32-safe-add-len ((a f32-vec) (b f32-vec) (k f64)) -> i64\n", "  (requires (= (f32-vec-len a) (f32-vec-len b)))\n", "  (ensures (= result (f32-vec-len a)))\n", "  (f32-vec-len (f32-vec-scale (f32-vec-add a b) k)))\n", "(def req-pos ((x i64)) -> i64 (requires (and (> x 0) (< x 1000000000))) (ensures (>= result 2)) (+ x 1))\n", "(def use-req-let ((a i64) (b i64)) -> i64\n", "  (requires (and (> a 0) (< a 1000000000) (> b 0) (< b 1000000000))) (ensures (>= result 4))\n", "  (let ((p (req-pos a)) (q (req-pos b))) (+ p q)))\n", "(def use-req-contract ((a i64)) -> i64\n", "  (ensures (= result (if (and (> a 0) (< a 1000000000)) (req-pos a) 1)))\n", "  (if (and (> a 0) (< a 1000000000)) (req-pos a) 1))\n", "(def res-inc ((result i64)) -> i64 (requires (and (>= result 0) (< result 1000000000))) (ensures (>= result 1)) (+ result 1))\n", "(def cond-else ((else bool)) -> i64 (ensures (= result (if else 1 0))) (cond (else 1) (t 0)))\n", "(def string-identity ((s str)) -> str (ensures (equal result s)) s)\n", "(def hy-local ((x-y i64)) -> i64 (ensures (equal result x-y)) (let ((x_y 16)) x-y))\n", "(def hy-contract ((a-b i64)) -> i64 (ensures (let ((a_b 16)) (= result a-b))) a-b)\n", "(def match-or ((x i64)) -> i64 (ensures (or (= result 10) (= result 0))) (match x ((or 1 2) 10) (_ 0)))\n", "(def mb ((x i64)) -> i64 (ensures (>= result 0)) (match (< x 1) (nil 0) (t 1)))\n", "(def bool-truthy-ok ((b bool)) -> i64 (ensures (or (= result 0) (= result 1))) (if b 1 0))\n", "(def bool-ret-ok ((x i64)) -> bool (ensures (or (eq result t) (eq result nil))) (< x 1))\n")
	r := xanVerifySource(src)
	return xanStReport(
		"modules-generics-laws-parity",
		alHead(r),
		func() any {
			if alTruthy(alHead(r)) {
				v := alTail(r)
				return alCat("defuns=", alStr(alAt(v, 0)), " specs=", alStr(alAt(v, 1)), " laws=", alStr(alAt(v, 2)), " vcs=", alStr(alAt(v, 3)), " kernel_certs=", alStr(alAt(v, 4)))
			} else {
				return alTail(r)
			}
		}(),
	)
}

// Test 5: Pure Integer Gaps (CG cuts + Branch-and-Bound) & SAT Non-False-Pass
// !caps: !io
func xanStIntGaps() any {
	okSrc := alCat("(def odd-eq-even ((x i64)) -> i64\n", "  (ensures (= result 0))\n", "  (if (= (* 2 x) 1) (/ 1 0) 0))\n", "(def diamond-gap ((x i64) (y i64)) -> i64\n", "  (ensures (= result 0))\n", "  (if (and (= (+ x y) 1) (= (- x y) 0)) 999 0))\n", "(def squeeze-int ((x i64)) -> i64\n", "  (requires (and (>= (* 2 x) 3) (<= (* 2 x) 4)))\n", "  (ensures (= result 2))\n", "  x)\n")
	badSat := []any{
		"(def sat-bad ((x i64) (y i64)) -> i64 (requires (and (= (+ (* 2 x) (* 3 y)) 5) (>= x 1) (>= y 1))) (ensures (= result 999)) 0)",
		"(def false-clamp ((x i64) (lo i64) (hi i64)) -> i64 (ensures (and (>= result lo) (<= result hi))) (if (< x lo) lo (if (> x hi) hi x)))",
		"(def false-law-test ((x i64)) -> i64 x) (law bad-add (x) (+ x 1) (+ x 2))",
		"(law bad-dist (a b c) (* a (+ b c)) (+ (* a b) c))",
		"(def vacuous-req ((x i64)) -> i64 (requires (and (> x 0) (< x 0))) (ensures (= result 999)) (/ 1 0))",
		"(def vacuous-gap ((x i64)) -> i64 (requires (= (* 2 x) 1)) (ensures (= result 999)) 0)",
	}
	r1 := xanVerifySource(okSrc)
	r2 := xanStAllRejected(badSat, 0)
	pass := alAnd(alHead(r1), func() any { return alHead(r2) })
	return xanStReport(
		"integer-cg-bnb-and-sat",
		pass,
		func() any {
			if alTruthy(pass) {
				return alCat("int_gap_specs=", alStr(alAt(alTail(r1), 1)), " sat_rejected=", alStr(alTail(r2)))
			} else if (alHead(r1) == nil) {
				return alTail(r1)
			} else {
				return alTail(r2)
			}
		}(),
	)
}

// Self-test table chunk 1/2 of xan-st-hardening reject-srcs (list items).
// local
func xanStHardeningRejectSrcs1() any {
	return []any{
		"(defun bad-ens (x) (ensures (= result x)) x)",
		"(def bad ((x i64)) -> i64 (ensures (= result -1)) (car (cons x 0)))",
		"(def bad-req ((x i64)) -> i64 (requires (> x 0)) (car (cons x 0)))",
		"(def bad-req-untyped (x) (requires (> x 0)) x)",
		"(def div0 ((x i64)) -> i64 (ensures (= result 0)) (/ x 0))",
		"(def mod0 ((x i64)) -> i64 (mod x 0))",
		"(def fxdiv0 ((x i64)) -> i64 (fx/ x 0))",
		"(def div-unguarded ((x i64) (y i64)) -> i64 (ensures (= result 0)) (/ x y))",
		"(def div-shadow ((x i64) (y i64)) -> i64 (requires (not (= y 0))) (ensures (= result 0)) (let ((y 0)) (/ x y)))",
		"(def bad-rec ((n i64)) -> i64 (ensures (>= result 0)) (if (<= n 0) 0 (bad-rec (- n 1))))",
		"(def bad-compare ((s str)) -> str (ensures (= result s)) s)",
		"(def bad-order ((s str)) -> str (requires (<= s s)) s)",
		"(def bad-measure ((s str)) -> str (decreases s) s)",
		"(data bad-data (cons (a i64) (b i64)))",
		"(def bad-truth (t) t)",
		"(def bad-default () (cond (else 0)))",
		"(def + ((x i64) (y i64)) -> i64 x)",
		"(def local-call (+ x) (+ x 1))",
		"(def local-let (x) (let ((+ x)) (+ x 1)))",
		"(def local-let-star (x) (let* ((+ x) (y (+ x 1))) y))",
		"(def local-match (x) (match x ((cons + y) (+ y 1)) (_ 0)))",
		"(def bad-int-t ((x i64)) -> i64 (ensures (= result 1)) (match x (0 1) (t 2)))",
		"(defun match-dup (e) (match e ((cons x x) x) (_ 0)))",
		"(def eq-big () -> bool (ensures result) (eq (+ 1152921504606846975 1) (+ 1152921504606846975 1)))",
		"(def eq-heap () (let ((p (cons 1 2))) (eq p p)))",
		"(def fx-big () -> i64 (ensures (< result 0)) (fx+ (+ 1152921504606846975 1) 0))",
		"(def fx-big-lit () -> i64 (ensures (< result 0)) (fx+ 1152921504606846976 0))",
		"(def fx-overflow ((x i64)) -> i64 (requires (= x 1152921504606846975)) (ensures (> result 0)) (fx+ x 1))",
		"(def bad-iv-set ((v i64-vec) (i i64) (x i64)) -> i64 (ensures (= result (i64-vec-len v))) (i64-vec-len (i64-vec-set v i x)))",
		"(def bad-iv-ref () -> i64 (ensures (= result 0)) (i64-vec-ref (i64-vec-make 2 7) 99))",
		"(def bad-iv-ref-u () (i64-vec-ref (i64-vec-make 2 7) 99))",
		"(def bad-iv-neg () -> i64 (ensures (= result 0)) (i64-vec-len (i64-vec-make -5 1)))",
		"(def bad-iv-big () -> i64 (ensures (= result 1)) (i64-vec-len (i64-vec-make 1 9223372036854775808)))",
		"(def bad-iv-ret ((v i64-vec)) -> i64 (requires (> (i64-vec-len v) 0)) (i64-vec-ref v 0))",
		"(def bad-iv-sum ((v i64-vec)) -> i64 (requires (= (i64-vec-len v) 1)) (i64-vec-sum v))",
		"(def bad-iv-cap ((n i64)) -> i64 (requires (>= n 0)) (ensures (= result n)) (i64-vec-len (i64-vec-make n 7)))",
		"(def bad-iv-shadow ((v i64-vec) (i i64)) -> i64 (requires (and (>= i 0) (< i (i64-vec-len v)))) (let ((i 999)) (i64-vec-ref v i)))",
		"(def bad-i32-ref ((v i32-vec)) -> i64 (ensures (= result 0)) (i32-vec-ref v 999))",
		"(def bad-i32-set ((v i32-vec) (i i64) (x i64)) -> i64 (ensures (= result (i32-vec-len v))) (i32-vec-len (i32-vec-set v i x)))",
		"(def bad-i32-add ((a i32-vec) (b i32-vec)) -> i32-vec (i32-vec-add a b))",
		"(def bad-i32-dot ((a i32-vec) (b i32-vec)) -> i64 (i32-vec-dot a b))",
		"(def bad-u8-ref ((v u8-vec)) -> i64 (ensures (= result 0)) (u8-vec-ref v 0))",
		"(def bad-u8-find ((v u8-vec)) -> i64 (ensures (= result -1)) (u8-vec-find v 65 999))",
		"(def bad-u8-byte ((v u8-vec)) -> i64 (requires (> (u8-vec-len v) 0)) (u8-vec-find v 300 0))",
		"(def bad-f32-ref ((v f32-vec)) -> f64 (f32-vec-ref v 0))",
		"(def bad-f32-add ((a f32-vec) (b f32-vec)) -> f32-vec (f32-vec-add a b))",
		"(def bad-f32-dot ((a f32-vec) (b f32-vec)) -> f64 (f32-vec-dot a b))",
		"(def bad-f32-sum ((a f32-vec)) -> f64 (f32-vec-sum a))",
		"(def bad-f32-div0 (x y) (f32-vec-make 4 (/ x y)))",
		"(def bad-bool-eq-ret ((b bool)) -> bool (ensures (or (eq result t) (eq result nil))) b)",
		"(def bad-bool-eq-t ((b bool)) -> i64 (ensures (= result 1)) (if b (if (eq b t) 1 0) 1))",
		"(def bad-bool-eq-t2 ((b bool)) -> i64 (ensures (= result 1)) (if b (if (eq b t) 1 0) 1)) (def bad-bool-eq-g ((x bool)) -> i64 (bad-bool-eq-t2 x))",
		"(struct cfg (flag bool) (n i64)) (def bad-bool-field ((c cfg)) -> i64 (ensures (= result 1)) (if (cfg-flag c) (if (eq (cfg-flag c) t) 1 0) 1))",
		"(data (Opt a) (Non) (Som (val a))) (def bad-bool-payload ((o (Opt bool))) -> i64 (ensures (= result 1)) (match o ((Non) 1) ((Som b) (if b (if (eq b t) 1 0) 1))))",
		"(def bad-bool-match ((b bool)) -> i64 (ensures (>= result 0)) (match b (nil 0) (t 1)))",
		"(def bad-bool-and-val ((a bool) (b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (and a b))",
		"(def bad-bool-or-val ((a bool) (b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (or a b))",
		"(def bad-guard-bool ((b bool) (x i64)) -> i64 (ensures (= result 0)) (match b (nil 0) (t :when (> x 0) 0)))",
		"(def bad-guard-bool-u (b) (match b (nil 0) (t :when (> 1 0) 1)))",
		"(data Opt2 (None2) (Some2 (v i64))) (def bad-guard-adt ((o Opt2)) -> i64 (match o (None2 0) ((Some2 n) :when (> n 0) n)))",
		"(def bad-bool-inc ((b bool)) -> i64 (match b (nil 0)))",
		"(def bad-parlet1 ((v i32-vec) (w i32-vec)) -> i64 (requires (> (i32-vec-len v) 0)) (let ((v w) (m (i32-vec-len v))) (i32-vec-ref v 0)))",
		"(def bad-parlet2 ((v i32-vec) (w i32-vec)) -> i64 (let ((m (i32-vec-len v)) (v w)) (if (< 0 m) (i32-vec-ref v 0) 0)))",
		"(def bad-parlet-alias ((v i32-vec)) -> i64 (let ((v (i32-vec-make 5 0)) (a v)) (i32-vec-ref a 0)))",
		"(data Opt3 (None3) (Some3 (v i64))) (def bad-or-t ((x Opt3)) -> i64 (match x ((or None3 t) 1)))",
		"(data Opt4 (None4) (Some4 (v i64))) (def bad-or-else ((x Opt4)) -> i64 (match x ((or None4 else) 1)))",
		"(data (NOpt a) (NNone) (NSome (v a))) (data (NRes o e) (NOk (v o)) (NErr (m e))) (def bad-nested-adt ((x (NOpt (NRes i64 str)))) -> i64 (match x (NNone 0) ((NSome (NOk n)) n)))",
		"(def bad-io-caller ((x i64)) -> i64 (eff x)) (def eff ((x i64)) -> i64 !io (print x) x)",
		"(def bad-io-ens ((x i64)) -> i64 !io (ensures (> result 0)) 1)",
		"(def bad-pure ((x i64)) -> i64 !pure x)",
		"(def bad-cap ((x i64)) -> i64 !bogus x)",
		"(def bad-bang-ty ((x !i64)) -> i64 x)",
		"(def bad-unknown-ty ((x BogusTy)) -> i64 0)",
		"(def bad-dup-let ((x i64)) -> i64 (let ((a 1) (a 2)) a))",
		"(def bad-dup-parlet ((x i64)) -> i64 (par-let ((a 1) (a 2)) a))",
		"(def bad-bare-special () if)",
		"(def eff (x) !io (print x)) (def leak-fn () eff)",
		"(def leak-bi () sys-exec)",
		"(def eff (x) !io (print x)) (def leak-par () (let ((eff 1) (y eff)) y))",
		"(def bad-u8-val ((v !u8-vec)) -> !u8-vec (requires (> (u8-vec-len v) 0)) (u8-vec-set v 0 256))",
		"(struct CycA (b CycB)) (struct CycB (a CycA))",
		"(module ../evil (defun f (x) x))",
		"(module a (export ghost) (defun x () 1))",
		"(module a (import a) (defun x () 1))",
		"(module a (import b) (defun f () 1)) (module b (import a) (defun g () 1))",
		"(module a (export x) (defun x () 1)) (module b (export x) (defun x () 2)) (module c (import a) (import b) (defun y () (x)))",
		"(module a (export f) (defun f () 1) (defun priv () 2)) (def g () (a/priv))",
		"(module a (export f) (defun f () 1)) (def g () (a/f))",
		"(def flt-eq ((x f64)) -> bool (ensures result) (equal x x))",
		"(def flt-disj () -> i64 (ensures (= result 0)) (if (equal 1.0 1.00) 999 0))",
		"(def flt-neg0 () -> i64 (ensures (= result 0)) (if (equal -0.0 0.0) 999 0))",
		"(struct FBox (x f64)) (def fbox-eq ((b FBox)) -> bool (ensures result) (equal b b))",
		"(def f32-round () -> i64 (ensures (= result 0)) (if (equal (f32-vec-ref (f32-vec-set (f32-vec-make 1 0.0) 0 16777216) 0) (f32-vec-ref (f32-vec-set (f32-vec-make 1 0.0) 0 16777217) 0)) 0 1))",
		"(def f32-bridge ((x i64)) -> i64 (requires (= x 16777217)) (ensures (= result 0)) (let ((v (f32-vec-set (f32-vec-make 1 0.0) 0 x))) (if (equal (f32-vec-ref v 0) 16777217.0) 0 1)))",
		"(def helper ((x i64)) -> i64 (ensures (= result 42)) 42) (def evil ((helper i64)) -> i64 (ensures (= result 42)) (helper 0))",
		"(def helper ((x i64)) -> i64 (+ x 1)) (law bad-shadow (helper) (helper 0) 1)",
		"(def sdiv ((x i64) (y i64)) -> i64 (requires (not (= y 0))) (/ x y)) (def evil-div () (sdiv 10 0))",
		"(def need-b ((b bool)) -> i64 (ensures (or (= result 1) (= result 2))) (match b (nil 1) (t 2))) (def evil-b () (need-b 42))",
		"(data NatT (ZT) (ST (n NatT))) (def bad-nt ((x NatT)) -> i64 (match x ((ST t) 1) (ZT 0)))",
		"(def need-il ((xs (list i64))) -> i64 (len xs)) (def pass-raw ((xs list)) -> i64 (need-il xs))",
		"(def trick-shadow (x) (let ((v (i64-vec-make 5 0))) (match x (v (i64-vec-ref v 0)))))",
		"(def trick-kind () (let ((v (u8-vec-make 5 0))) (i64-vec-ref v 0)))",
		"(def trick-fx (x) (fx* x x))",
		"(def trick-f64v () (f64-vec-axpy nil nil nil))",
		"(def trick-bind (x) (let ((v (i64-vec-make 5 0))) (bind (v) (values x) (i64-vec-ref v 0))))",
		"(def bad-vlen-arity ((v i64-vec)) -> i64 (i64-vec-len v 1))",
		"(def evil-nan ((fv f32-vec) (xs (list i64))) -> i64 (requires (> (len fv) 0)) (ensures (= result 0)) (let ((l1 (cons (f32-vec-ref fv 0) xs)) (l2 (cons (f32-vec-ref fv 0) xs))) (if (equal l1 l2) 0 1)))",
		"(def pass-raw-cons ((xs list)) -> (list i64) (cons 1 xs))",
	}
}

// Self-test table chunk 2/2 of xan-st-hardening reject-srcs (list items).
// local
func xanStHardeningRejectSrcs2() any {
	return []any{
		"(def evil-length ((v i64-vec)) -> i64 (requires (= (len v) 5)) (ensures (= result 5)) (length v))",
		"(def evil-len-oob ((v i64-vec)) -> i64 (requires (= (len v) 5)) (i64-vec-ref v (- 9 (length v))))",
		"(module a__b (export Opt None Some) (data Opt (None) (Some (v i64)))) (import a__b) (def evil ((x Opt)) -> i64 (ensures (= result 999)) (match x (None 999) ((Some v) 0)))",
		"(struct PointC (x i64)) (def PointC-x ((p PointC)) -> i64 (ensures (= result 999)) 999) (def evil () -> i64 (ensures (= result 0)) (PointC-x (make-PointC 0)))",
		"(struct PointU (x i64)) (def PointU-with-x ((p PointU) (v i64)) -> PointU (make-PointU 999)) (def evil () -> i64 (ensures (= result 5)) (PointU-x (PointU-with-x (make-PointU 0) 5)))",
		"(struct PointM (x i64)) (def make-PointM ((x i64)) -> i64 999) (def evil () -> i64 (ensures (= result 0)) (PointM-x (make-PointM 0)))",
		"(data OptC (NoneC) (SomeC (v i64))) (def SomeC ((x i64)) -> i64 (ensures (= result 999)) 999) (def evil () -> i64 (ensures (= result 5)) (match (SomeC 5) (NoneC 0) ((SomeC v) v)))",
		"(def bad-at () (at (u8-vec-make 2 7) 99))",
		"(def bad-put () (put (u8-vec-make 2 7) 0 999))",
		"(def bad-vref () (vec-ref (vec 1) 99))",
		"(law bad-trailing (x) (+ x 0) x extra)",
		"(module m (verify-theorem bad-trailing (x) (+ x 0) x extra))",
		"(module m (bidi-law bad-tail () 1 1 . extra))",
		"(module m (law nil () 1 1))",
		"(verify-theorem t () 1 1)",
		"(module m (verify-theorem bad-nil-var (nil) 1 1))",
		"(bidi-law bad-t-var (t) 1 1)",
		"(law duplicate () 1 1) (verify-theorem duplicate () 2 2)",
		"(module m (verify-theorem duplicate () 1 1) (bidi-law duplicate () 2 2))",
		"(module m (def + ((a i64) (b i64)) -> i64 0) (def f ((x i64)) -> i64 (ensures (= result (+ x 1))) (+ x 1)))",
		"(module m (export +) (def + ((a i64) (b i64)) -> i64 0)) (import m) (def f () -> i64 (+ 1 2))",
		"(module m (def - ((a i64) (b i64)) -> i64 0) (def f () -> i64 (- 5 1)))",
		"(module m (def = ((a i64) (b i64)) -> bool t) (def f () -> bool (= 1 2)))",
		"(module m (struct + (x i64)) (def f () -> i64 0))",
		"(module m (data D (+ (x i64))) (def f () -> i64 0))",
		"(def ovf-ret () -> i64 (ensures (> result 0)) (+ 1152921504606846975 1))",
		"(def ovf-abs ((x i64)) -> i64 (ensures (>= result 0)) (if (< x 0) (- 0 x) x))",
		"(def id64 ((x i64)) -> i64 x) (def ovf-arg () -> i64 (id64 (+ 1152921504606846975 1)))",
		"(data OBox (OB (v i64))) (def ovf-adt () -> OBox (OB (+ 1152921504606846975 1)))",
		"(struct RawS (a i64) (b i64)) (def ovf-raw64 () -> RawS (make-RawS (+ 9223372036854775807 1) 0))",
		"(struct RawS2 (a i64) (b i64)) (def ovf-raw-read ((p RawS2)) -> i64 (RawS2-a p))",
		"(struct (GBox a) (v a)) (def ovf-gbox () -> (GBox i64) (make-GBox (+ 1152921504606846975 1)))",
		"(def ovf-vsum ((v i64-vec)) -> i64 (i64-vec-sum v))",
		"(def ovf-idot ((a i32-vec) (b i32-vec)) -> i64 (requires (= (i32-vec-len a) (i32-vec-len b))) (i32-vec-dot a b))",
		"(def bad-fxshl-k ((x i64)) -> i64 (requires (= x 0)) (fxshl x 61))",
		"(def bad-fxshl-ovf ((x i64)) -> i64 (fxshl x 1))",
		"(data NOpt (NNone) (NSome (v i64))) (def bare-none () -> NOpt NNone)",
		"(data NOptU (NNoneU) (NSomeU (v i64))) (def bare-none-u () NNoneU)",
		"(module m (export D x__y z) (data D (x__y (v i64)) (z))) (import m) (def bad-du ((d D)) -> i64 (ensures (= result 999)) (match d ((x__y v) 0) (z 999)))",
		"(struct UPt (x i64)) (def bad-u-pt () (UPt-x 42))",
		"(data UOpt (UNone) (USome (v i64))) (def bad-u-adt () (USome-v 42))",
		"(def bad-u-get (x) (get x 'a))",
		"(def bad-u-mput (x) (map-put x 'a 1))",
		"(def bad-u-car (x) (car x))",
		"(def bad-u-cdr (x) (cdr x))",
		"(def bad-u-bind (x) (bind (a b) x a))",
		"(def bad-u-bind-arity () (bind (a b) (values 1) a))",
		"(def bad-u-match (x) (match x (0 1)))",
		"(def bad-u-arith (x) (+ x 1))",
		"(def bad-u-rec (x) (bad-u-rec x))",
		"(def bad-u-mut1 (x) (bad-u-mut2 x)) (def bad-u-mut2 (x) (bad-u-mut1 x))",
		"(def bad-pt ((x i64) y) (+ x 1))",
		"(def bad-pt2 (x) -> i64 x)",
		"(def bad-var-cmp ((x i64)) -> bool (< 1 x 10))",
		"(def bad-var-eq ((x i64) (y i64)) -> bool (= 1 x y))",
		"(def bad-f32-scale-int ((v f32-vec)) -> f32-vec (f32-vec-scale v 2))",
		"(def bad-f32-scale-int-u () (f32-vec-scale (f32-vec-make 2 0) 2))",
		"(def bad-float-lit () -> f64 1.5)",
		"(def bad-float-lit-u () 1.5)",
		"(def bad-case-dup ((x i64)) -> i64 (case x (t 1) (else 2)))",
		"(def bad-case-dup-u (x) (case x (else 1) (t 2)))",
		"(def f64 ((s str)) -> i64 (len s)) (def caller () (f64 42))",
		"(def intp ((x i64)) -> i64 (requires (> x 0)) (/ 10 x)) (def caller () (intp 0))",
		"(def f64 ((s str)) -> i64 (len s)) (def caller () (f32-vec-scale (f32-vec-make 1 0) (f64 2)))",
		"(module a (export none) (def none ((x i64)) -> i64 x)) (module b (export opt some none) (data opt (some (v i64)) none)) (import a) (import b) (def f ((x opt)) -> i64 (match x (none 0)))",
		"(def bad-u-makemap () (make-map 'a 1))",
		"(def bad-th-empty () -> i64 (->>))",
		"(def bad-th-let () -> i64 (->> 1 (let ((x 2)) x)))",
		"(def bad-th-and () -> bool (->> t (and t)))",
		"(def bad-th-lit () -> i64 (->> 1 42))",
		"(def bad-th-nil-hd () -> i64 (->> 1 (nil 2)))",
		"(def bad-th-t-hd () -> i64 (->> 1 (t 2)))",
		"(def bad-th-nil () -> i64 (->> 1 nil))",
		"(def bad-th-t () -> i64 (->> 1 t))",
		"(def ->> ((x i64)) -> i64 x)",
		"(module m (def ->> ((x i64)) -> i64 x))",
		"(def bad-bare-th () ->>)",
		"(def bad-sh-th-let ((x i64)) -> i64 (let ((->> 1)) (->> x (+ 1))))",
		"(def bad-sh-th-param ((->> i64)) -> i64 (->> 1 (+ 2)))",
		"(def bad-sh-th-lets ((x i64)) -> i64 (let* ((->> 1) (y (->> x (+ 1)))) y))",
		"(def bad-sh-th-match ((x i64)) -> i64 (match x (->> (->> x (+ 1)))))",
		"(def bad-th-ovf () -> i64 (ensures (> result 0)) (->> 1152921504606846975 (+ 1)))",
		"(def bad-th-imp ((x i64)) -> i64 (->> x (+ 1) . 2))",
		"(module m (export f) (def f 123 456))",
		"(module m (export f) (def f () 1)) (def g 123 456)",
		"(module m (export f) (def f () 1)) (def g ((x i64) . 1) 0)",
		"(module m (export f) (def f () 1)) (struct)",
		"(module m (export f) (def f () 1)) (data)",
		"(def bad-vec-len () -> i64 (ensures (= result 3)) (len #(1 2)))",
		"(def bad-vec-eq () -> bool (equal #(1 2) #(1 2)))",
		"(def bad-vec-type () -> i64-vec #(1 2))",
		"(def proc-wait ((x i64)) -> i64 x)",
		"(def proc-spawn ((x i64)) -> i64 x)",
	}
}

// Assemble the reject-srcs table of xan-st-hardening from its ordered chunks.
// local
func xanStHardeningRejectSrcs() any {
	return append(xanStHardeningRejectSrcs1(), xanStHardeningRejectSrcs2())
}

// Test 6: Hardening Fail-Closed Suite (60+ adversarial rejection cases matching xa_lean)
// !caps: !io
func xanStHardening() any {
	rejectSrcs := xanStHardeningRejectSrcs()
	r := xanStAllRejected(rejectSrcs, 0)
	okp := xanVerifySource(alCat("(def proc-item ((x i64)) -> i64 (requires (and (>= x 0) (< x 1000))) (ensures (>= result 1)) (+ x 1))\n", "(def use-proc-item ((x i64)) -> i64 (if (and (>= x 0) (< x 1000)) (proc-item x) 1))\n"))
	pass := alAnd(alHead(r), func() any { return alHead(okp) })
	return xanStReport(
		"hardening-fail-closed",
		pass,
		func() any {
			if alTruthy(pass) {
				return alCat("rejected=", alStr(alTail(r)), "/", alStr(xanProperListLen(rejectSrcs)), " + pure proc-item accepted")
			} else if (alHead(r) == nil) {
				return alTail(r)
			} else {
				return alCat("pure user proc-item rejected: ", alStr(alTail(okp)))
			}
		}(),
	)
}

// Test 7: Kernel-Certified Optimizer Equivalence (--equiv-orig)
// !caps: !io
func xanStOptEquiv() any {
	good := []any{
		alCons("(def mul2 ((x i64)) -> i64 (requires (and (>= x -1000) (<= x 1000))) (ensures (= result (* x 2))) (fx* x 2))", "(def mul2 ((x i64)) -> i64 (requires (and (>= x -1000) (<= x 1000))) (ensures (= result (* x 2))) (fxshl x 1))"),
		alCons("(def dist ((x i64) (y i64) (z i64)) -> i64 (requires (and (>= x -100) (<= x 100) (>= y -100) (<= y 100) (>= z -100) (<= z 100))) (fx+ (fx* x y) (fx* x z)))", "(def dist ((x i64) (y i64) (z i64)) -> i64 (requires (and (>= x -100) (<= x 100) (>= y -100) (<= y 100) (>= z -100) (<= z 100))) (fx* x (fx+ y z)))"),
		alCons("(def sum-to ((n i64)) -> i64 (requires (and (>= n 0) (<= n 1000))) (decreases n) (ensures (and (>= result 0) (<= result (* n 1000)))) (if (= n 0) 0 (+ (+ n 0) (sum-to (- n 1)))))", "(def sum-to ((n i64)) -> i64 (requires (and (>= n 0) (<= n 1000))) (decreases n) (ensures (and (>= result 0) (<= result (* n 1000)))) (if (= n 0) 0 (+ n (sum-to (- n 1)))))"),
		alCons("(def h ((x i64)) -> i64 (requires (< x 1000)) (+ x 1)) (def f ((x i64)) -> i64 (requires (< x 1000)) (h (+ x 0)))", "(def h ((x i64)) -> i64 (requires (< x 1000)) (+ x 1)) (def f ((x i64)) -> i64 (requires (< x 1000)) (h x))"),
		alCons("(def f ((x i64)) -> i64 (requires (and (>= x -100) (<= x 100))) (ensures (= result (+ (* 2 x) 2))) (->> x (+ 1) (* 2)))", "(def f ((x i64)) -> i64 (requires (and (>= x -100) (<= x 100))) (ensures (= result (+ (* 2 x) 2))) (+ (* 2 x) 2))"),
	}
	bad := []any{
		alCons("(def mul2 ((x i64)) -> i64 (requires (and (>= x -1000) (<= x 1000))) (fx* x 2))", "(def mul2 ((x i64)) -> i64 (requires (and (>= x -1000) (<= x 1000))) (fxshl x 2))"),
		alCons("(def f ((x i64)) -> i64 (ensures (= result x)) x)", "(def f ((x i64)) -> i64 x)"),
		alCons("(def e ((x i64)) -> i64 !io (print x) x)", "(def e ((x i64)) -> i64 !io x)"),
		alCons("(def u (x) (if t x 0))", "(def u (x) x)"),
		alCons("(def f ((x i64)) -> i64 (fx* x 1))", "(def f ((x i64)) -> i64 (fxshl x 1))"),
		alCons("(def h ((x i64)) -> i64 (ensures (= result 1)) 2) (def f ((x i64)) -> i64 (h x))", "(def h ((x i64)) -> i64 (ensures (= result 1)) 2) (def f ((x i64)) -> i64 1)"),
		alCons("(def loop ((x i64)) -> i64 (loop x)) (def f ((x i64)) -> i64 (let ((dead (loop x))) 42))", "(def loop ((x i64)) -> i64 (loop x)) (def f ((x i64)) -> i64 42)"),
		alCons("(def f ((x i64)) -> i64 x) (law bogus (x) (+ x 1) (+ x 2))", "(def f ((x i64)) -> i64 x) (law bogus (x) (+ x 1) (+ x 2))"),
	}
	fail := xanStEquivSuiteFail(good, bad, "ok", "an invalid equivalence was unexpectedly accepted", 1)
	return xanStReport(
		"opt-equiv-kernel",
		(fail == nil),
		func() any { if (fail == nil) { return alCat("valid=", alStr(xanProperListLen(good)), "/", alStr(xanProperListLen(good)), " invalid_rejected=", alStr(xanProperListLen(bad)), "/", alStr(xanProperListLen(bad))) }; return fail }(),
	)
}

// Test 7: the verifier reads source exactly like the compiler (builtin parse-lisp): |...| symbols, bare-dot pairs, f64 literals.
// !caps: !try
func xanStReaderAgree(src any) any {
	mine := xanParseLisp(src)
	ref := xaTry(
		func() any {
			return parseLisp(src)
		},
	)
	if alEq(alAt(ref, 0), alSym("ok")) {
		return alAnd(alHead(mine), func() any { return alEqual(alTail(mine), alAt(ref, 1)) })
	} else {
		return (alHead(mine) == nil)
	}
}

// Self-test verifying exact reader parity with builtin parse-lisp, |...| symbol support, and f64 fail-closed rejection.
// !caps: (!io !try)
func xanStReader() any {
	snips := []any{
		"(def f (x) (+ x 1))",
		"(a |b c| d) |;| |\"| |)| |(| 1 -2 a.b 1. .5 +5",
		"(a . b) (a |.| b) (a . b c) (. a) '. '(x . y) #(. 1) #(|y| 2)",
		"'|x| ''q (quote |nil|) |nil| nil",
		"\"str \\\" ; | (\" (x) ; comment | \" ( \n (y)",
		"(def |a;b| (x) x) ; c",
		"(a",
		"\"abc",
		"(a |b)",
		")",
		"#(a . b)",
		"'",
		"(a '(",
		"|",
		"|a\\",
	}
	agree := xanStAllAgree(snips, 0)
	f64Rej := alAnd(
		(!(alTruthy(alHead(xanParseLisp("(def f () 1.5)"))))),
		func() any {
			return alAnd(
				(!(alTruthy(alHead(xanParseLisp("(def f () '(2e3))"))))),
				func() any {
					return alHead(xanParseLisp("(def f () '|1.5|)"))
				},
			)
		},
	)
	barOk := xanStAllRejectedNot(
		[]any{
			"(def |my fn| ((x i64)) -> i64 (ensures (>= result x)) (+ x 0))",
			"(def g () -> i64 (ensures (= result 1)) (let ((|a;b| 1)) |a;b|))",
			"(def h ((x i64)) -> i64 (requires (< x 1000)) (ensures (= result (+ x 1))) (let ((|x y| (+ x 1))) |x y|))",
			"(def v1 () #(1 2))",
			"(def v2 () #(print 1))",
		},
		0,
	)
	barBad := xanStAllRejected(
		[]any{
			"(def |a b| ((x i64)) -> i64 (ensures (> result x)) x)",
			"(def g () -> i64 (ensures (= result 2)) (let ((|a;b| 1)) |a;b|))",
			"(def h ((x i64)) -> i64 (requires (< x 1000)) (ensures (= result 0)) (let ((|x y| (+ x 1))) |x y|))",
			"(def bad-case (x) (case x ((1 . 2) 1) (else 0)))",
		},
		0,
	)
	ok := alAnd(
		alHead(agree),
		func() any {
			return alAnd(f64Rej, func() any { return alAnd(alHead(barOk), func() any { return alHead(barBad) }) })
		},
	)
	return xanStReport(
		"reader-agrees-with-parse-lisp",
		ok,
		func() any { if alTruthy(ok) { return "private reader removed: |...| tokens, bare-dot pairs, #(. 1), errors agree with parse-lisp; f64 literals fail closed" }; return alCat("snippets=", func() any { if alTruthy(alHead(agree)) { return "ok" }; return alTail(agree) }(), " f64=", func() any { if alTruthy(f64Rej) { return "ok" }; return "BAD" }(), " bar-ok=", func() any { if alTruthy(alHead(barOk)) { return "ok" }; return alTail(barOk) }(), " bar-bad=", func() any { if alTruthy(alHead(barBad)) { return "ok" }; return alTail(barBad) }()) }(),
	)
}

// Check reader agreement with builtin parse-lisp across every snippet in the edge-case corpus.
// !caps: !try
func xanStAllAgree(srcs any, idx any) any {
	if (srcs == nil) {
		return alCons(true, idx)
	} else if alTruthy(xanStReaderAgree(alHead(srcs))) {
		return xanStAllAgree(alTail(srcs), alWrap((idx + 1)))
	} else {
		return alCons(nil, alCat("snippet #", alStr(idx), " disagrees with parse-lisp: ", alHead(srcs)))
	}
}

// Assert that every positive source program in a list passes xan-verify-source.
func xanStAllRejectedNot(srcs XanStrlist, idx int64) XanRespair {
	if (srcs == nil) {
		return alCons(true, idx)
	} else {
		r := xanVerifySource(alHead(srcs))
		if alTruthy(alHead(r)) {
			return xanStAllRejectedNot(alTail(srcs), alWrap((idx + 1)))
		} else {
			return alCons(nil, alCat("case #", alStr(idx), " unexpectedly FAILED (", alStr(alTail(r)), "): ", alHead(srcs)))
		}
	}
}

// Verify hygienic short-circuiting `or` lowering when user parameters collide with `__xan_or`.
// !caps: !io
func xanStR5OrHygiene() any {
	okSrc := alCat("(def hygiene-or-false ((__xan_or bool)) -> i64\n", "  (requires (not __xan_or))\n", "  (ensures (= result 0))\n", "  (let ((r (or nil __xan_or))) (if r 1 0)))\n", "(def hygiene-or-true ((__xan_or bool)) -> i64\n", "  (requires __xan_or)\n", "  (ensures (= result 1))\n", "  (let ((r (or nil __xan_or))) (if r 1 0)))\n", "(def hygiene-or-3 ((__xan_or bool) (b bool)) -> i64\n", "  (requires __xan_or)\n", "  (ensures (= result 1))\n", "  (let ((r (or nil b __xan_or))) (if r 1 0)))\n")
	okR := xanVerifySource(okSrc)
	badSrcs := []any{
		"(def capture-or ((__xan_or bool)) -> i64 (ensures (= result 0)) (let ((r (or nil __xan_or))) (if r 1 0)))",
		"(def oob-via-or ((__xan_or bool)) -> i64 (let ((v (i64-vec-make 1 42)) (r (or nil __xan_or))) (if r (i64-vec-ref v 99) 0)))",
		"(def capture-or-nested ((__xan_or bool)) -> i64 (ensures (= result 0)) (let ((r (or nil (or nil __xan_or)))) (if r 1 0)))",
		"(def bad-thread-dm ((x i64)) -> i64 (->> x (defmacro a)))",
	}
	badR := xanStAllRejected(badSrcs, 0)
	ok := alAnd(alHead(okR), func() any { return alHead(badR) })
	return xanStReport(
		"r5-or-hygiene-fail-closed",
		ok,
		func() any {
			if alTruthy(ok) {
				return "R5-4 hygienic value-position or: capture-or & oob-via-or fail closed, valid __xan_or specs pass"
			} else if (alHead(okR) == nil) {
				return alCat("valid hygiene-or failed: ", alTail(okR))
			} else {
				return alTail(badR)
			}
		}(),
	)
}

// Self-test table: the ok-src binding of xan-st-w2-aliases-poly-containers.
// local
func xanStW2AliasesPolyContainersOkSrc() any {
	return alCat("(type PosInt i64)\n", "(type (BoxVec a) (vec a))\n", "(type ChainA ChainB)\n", "(type ChainB ChainC)\n", "(type ChainC i64)\n", "(type (PairOf a) (pair a a))\n", "(type (Unary a) (fn (a) a))\n", "(type Age PosInt)\n", "(struct Person (name str) (age Age))\n", "(data (Maybe a) (Nothing) (Just (v a)))\n", "(type MaybeInt (Maybe i64))\n", "(type a i64)\n", "(type (WrapA a) (vec a))\n", "(def inc ((x PosInt (and (> x 0) (< x 1000000)))) -> (PosInt (> result 1)) (+ x 1))\n", "(def use-chain ((x ChainA (and (> x 0) (< x 100)))) -> (ChainA (> result 1)) (+ x 1))\n", "(def bv-len ((v (BoxVec i64))) -> (i64 (>= result 0)) (len v))\n", "(def person-age-id ((p Person)) -> Age (Person-age p))\n", "(def maybe-or ((m MaybeInt)) -> i64 (match m (Nothing 0) ((Just n) n)))\n", "(def pair-id ((p (PairOf i64))) -> (PairOf i64) p)\n", "(def fn-id ((f (Unary i64))) -> (fn (i64) i64) f)\n", "(def fn0-id ((f (fn () i64))) -> (fn () i64) f)\n", "(def pv-id ((pv (pvec i64))) -> (pvec i64) pv)\n", "(def uv-len ((v (!vec i64))) -> (i64 (>= result 0)) (len v))\n", "(def um-id ((m (!map str i64))) -> (!map str i64) m)\n", "(def (id a) ((x a)) -> a x)\n", "(def (swap-first a b) ((x a) (y b)) -> a x)\n", "(def (inc-with a) ((x i64 (and (> x 0) (< x 1000))) (tag a)) -> (i64 (> result 1)) (+ x 1))\n", "(def (poly-wrap a) ((v (WrapA a))) -> (vec a) v)\n", "(def call-poly ((n i64 (and (> n 0) (< n 100)))) -> (i64 (= result (+ n 1))) (+ (id n) 1))\n", "(def call-swap ((n i64 (and (> n 0) (< n 100))) (s str)) -> (i64 (= result n)) (swap-first n s))\n", "(def s-mget ((m (map str i64)) (k str)) -> i64 (map-get-or m k 0))\n", "(def s-get ((m (!map str i64)) (k str)) -> i64 (get-or m k 0))\n", "(def s-vget ((v (vec i64)) (i i64)) -> i64 (vec-get-or v i 0))\n", "(def s-pvget ((pv (pvec i64)) (i i64)) -> i64 (pvec-get-or pv i 0))\n", "(def s-lhead ((xs (list i64))) -> i64 (list-head-or xs 0))\n", "(def s-lhead-nil () -> (i64 (= result 42)) (list-head-or nil 42))\n", "(def s-lhead-qnil () -> (i64 (= result 7)) (list-head-or '() 7))\n", "(def s-parse ((s str)) -> vec (try-parse-lisp s))\n", "(def (poly-vget a) ((v (vec a)) (i i64) (d a)) -> a (vec-get-or v i d))\n", "(def (poly-lhead a) ((xs (list a)) (d a)) -> a (list-head-or xs d))\n", "(module tal\n", "  (export PosM BoxM inc-m pid-m)\n", "  (type PosM i64)\n", "  (type (BoxM a) (vec a))\n", "  (def inc-m ((x PosM (and (> x 0) (< x 1000)))) -> (PosM (> result 1)) (+ x 1))\n", "  (def (pid-m a) ((x a)) -> a x))\n", "(import tal :as tm)\n", "(def call-m ((x tm/PosM (and (> x 0) (< x 1000)))) -> (tm/PosM (> result 1)) (tm/inc-m x))\n", "(def box-m-len ((v (tm/BoxM i64))) -> (i64 (>= result 0)) (len v))\n", "(def call-pid-m ((n i64 (and (> n 0) (< n 100)))) -> (i64 (= result n)) (tm/pid-m n))\n", "(struct NomA (lbl str) (x i64))\n", "(type MyNomA NomA)\n", "(def (ok-nom NomA) ((s MyNomA) (tag NomA)) -> i64 (NomA-x s))\n", "(type FBar (|FN| (PosInt) PosInt))\n", "(def use-fbar ((g FBar)) -> (fn (i64) i64) g)\n", "(def (mk-empty a) ((n i64)) -> (list a) (requires (>= n 0)) (decreases n) (if (= n 0) '() (mk-empty (- n 1))))\n", "(def get-f64-list () -> (list f64) (mk-empty 0))\n", "(def get-i64-list () -> (list i64) (mk-empty 0))\n", "(def use-poly-inst () -> i64 (ensures (>= result 0)) (let ((fa (get-f64-list)) (ib (get-i64-list))) (len ib)))\n", "(def get-none-f64 () -> (Maybe f64) (Nothing))\n", "(def get-none-i64 () -> (Maybe i64) (Nothing))\n", "(def use-none-inst () -> i64 (ensures (= result 1)) (let ((fa (get-none-f64)) (ib (get-none-i64))) (match ib ((Nothing) 1) ((Just _) 1))))\n", "(module m21 (export Pos21) (type Pos21 str))\n", "(import m21)\n", "(type Pos21 i64)\n", "(def use-m21 ((x Pos21 (and (> x 0) (< x 100)))) -> (Pos21 (> result 1)) (+ x 1))\n", "(module m22 (export Pos22) (type Pos22 i64) (def Pos22 ((x i64)) -> bool (> x 0)))\n", "(import m22)\n", "(def use-m22 ((x Pos22 (and (> x 0) (< x 100)))) -> (Pos22 (Pos22 result)) (+ x 1))\n")
}

// Self-test table: the bad-srcs binding of xan-st-w2-aliases-poly-containers.
// local
func xanStW2AliasesPolyContainersBadSrcs() any {
	return []any{
		"(type A A)",
		"(type A B) (type B A)",
		"(type (A x) (B x)) (type (B y) (A y))",
		"(type A (list A))",
		"(type A (fn (i64) A))",
		"(type (K x) i64) (type C (K C))",
		"(type (BoxVec a) (vec a)) (def f ((v BoxVec)) -> i64 0)",
		"(type (BoxVec a) (vec a)) (def f ((v (BoxVec i64 i64))) -> i64 0)",
		"(type PosInt i64) (def f ((x (PosInt i64))) -> i64 0)",
		"(type (Empty) i64)",
		"(type i64 str)",
		"(type type i64)",
		"(type !vec i64)",
		"(type (T i64) i64)",
		"(type (T a a) (pair a a))",
		"(type T i64) (struct T (x i64))",
		"(data D (Mk)) (type D i64)",
		"(type T i64) (type T str)",
		"(type NodeRef Node) (struct Node (next NodeRef))",
		"(type Age64 i64) (struct RawAge (age Age64)) (def bad-raw-alias ((r RawAge)) -> Age64 (RawAge-age r))",
		"(type UV (!vec i64)) (def f ((x (list UV))) -> i64 0)",
		"(def bad-bare-type () type)",
		"(def (f) ((x i64)) -> i64 x)",
		"(def (f a a) ((x a)) -> a x)",
		"(def (f i64) ((x i64)) -> i64 x)",
		"(def (f !io) ((x i64)) -> i64 x)",
		"(def (f m/a) ((x i64)) -> i64 x)",
		"(def (bad-swap a b) ((x a) (y b)) -> a y)",
		"(def (bad-add a) ((x a)) -> a (+ x 1))",
		"(def (bad-eq a) ((x a)) -> bool (ensures result) (equal x x))",
		"(def (bad-untyped a) (x) x)",
		"(def (same a) ((x a) (y a)) -> a x) (def bad ((n i64) (s str)) -> i64 (same n s))",
		"(def (id a) ((x a)) -> a x) (def bad ((s str)) -> i64 (id s))",
		"(def bad ((x (!pvec i64))) -> i64 0)",
		"(def bad ((x (!list i64))) -> i64 0)",
		"(def bad ((x (!pair i64 str))) -> i64 0)",
		"(def bad ((x (!i64-vec i64))) -> i64 0)",
		"(def bad ((x (!vec))) -> i64 0)",
		"(def bad ((x (!vec i64 i64))) -> i64 0)",
		"(def bad ((x (!map i64))) -> i64 0)",
		"(def bad ((x (!map str i64 bool))) -> i64 0)",
		"(def bad ((x (pvec))) -> i64 0)",
		"(def bad ((x (pvec i64 str))) -> i64 0)",
		"(def bad ((x (vec !vec))) -> i64 0)",
		"(def bad ((x (list (!vec i64)))) -> i64 0)",
		"(def bad ((x (fn ((!vec i64)) i64))) -> i64 0)",
		"(def bad ((x (fn (i64) (!vec i64)))) -> i64 0)",
		"(def bad-pv-len ((pv (pvec i64))) -> i64 (len pv))",
		"(def bad-pv-as-vec ((pv (pvec i64))) -> (vec i64) pv)",
		"(def bad ((m (map str i64)) (k str)) -> i64 (ensures (= result 0)) (map-get-or m k 0))",
		"(def bad ((v (vec i64)) (i i64)) -> i64 (ensures (>= result 0)) (vec-get-or v i 0))",
		"(def bad ((pv (pvec i64)) (i i64)) -> i64 (ensures (= result 0)) (pvec-get-or pv i 0))",
		"(def bad ((xs (list i64))) -> i64 (ensures (= result 0)) (list-head-or xs 0))",
		"(def bad ((s str)) -> vec (ensures (= (len result) 2)) (try-parse-lisp s))",
		"(def bad ((m (vec i64)) (k str)) -> i64 (map-get-or m k 0))",
		"(def bad ((v (pvec i64)) (i i64)) -> i64 (vec-get-or v i 0))",
		"(def bad ((pv (vec i64)) (i i64)) -> i64 (pvec-get-or pv i 0))",
		"(def bad ((x i64)) -> i64 (list-head-or x 0))",
		"(def bad ((n i64)) -> vec (try-parse-lisp n))",
		"(def bad ((m (map str i64)) (k str)) -> i64 (map-get-or m k (+ 1152921504606846975 1)))",
		"(def bad () -> i64 (list-head-or (cons (+ 1152921504606846975 1) nil) 0))",
		"(def bad (m k d) (map-get-or m k d))",
		"(def bad (s) (try-parse-lisp s))",
		"(struct a (x i64)) (type MyA a) (type (VecA a) (vec MyA)) (def crash ((v (VecA i64))) -> i64 (fx+ (vec-get-or v 0 0) 0))",
		"(struct a (x i64)) (type MyA a) (struct (Box a) (val MyA) (item a)) (def crash ((b (Box i64))) -> i64 (fx+ (Box-val b) 0))",
		"(struct a (x i64)) (type MyA a) (def (forge a) ((s MyA)) -> a s)",
		"(struct a (x i64)) (def bad-nom ((s (__xan_nom a))) -> i64 0)",
		"(struct S (x i64)) (type (A B) (struct B)) (type B (A S)) (def f ((x B)) -> i64 (S-x x))",
		"(struct S (x i64)) (struct T (y str)) (type (Hack S) (struct S)) (def bad ((x (Hack T))) -> str (T-y x))",
		"(struct S (x i64)) (struct T (y str)) (type (Hack2 S) (|STRUCT| S)) (def bad ((x (Hack2 T))) -> str (T-y x))",
		"(struct a (x i64)) (type (Id a) (|FN| (a) a)) (def f ((g (Id i64))) -> (fn (a) i64) g)",
		"(type |Foo| i64) (type foo str) (def f ((x foo)) -> str x)",
		"(def (mk-e a) ((n i64)) -> (list a) (requires (>= n 0)) (decreases n) (if (= n 0) '() (mk-e (- n 1)))) (def gf () -> (list f64) (mk-e 0)) (def gi () -> (list i64) (mk-e 0)) (def bad-m1 () -> i64 (let ((ib (gi)) (fa (gf))) (if (equal fa fa) 1 0)))",
		"(module m (export Pos) (type Pos i64)) (import m) (type Pos str) (def f ((x Pos)) -> i64 (+ x 1))",
		"(module m (export Pos) (type Pos i64) (def Pos ((x i64)) -> bool (> x 0))) (import m) (def bad ((x Pos)) -> (Pos (Pos result)) x)",
		"(def bad ((v (vec (list any)))) -> (vec (list any)) v)",
		"(def bad ((f (fn (any) i64))) -> (fn (any) i64) f)",
	}
}

// Test 11: Wave 2 type aliases, polymorphic defs, parameterized/unique containers, and 6 safe stdlib helpers.
// !caps: !io
func xanStW2AliasesPolyContainers() any {
	okSrc := xanStW2AliasesPolyContainersOkSrc()
	okR := xanVerifySource(okSrc)
	badSrcs := xanStW2AliasesPolyContainersBadSrcs()
	badR := xanStAllRejected(badSrcs, 0)
	ok := alAnd(alHead(okR), func() any { return alHead(badR) })
	return xanStReport(
		"w2-aliases-poly-containers-stdlib",
		ok,
		func() any {
			if alTruthy(ok) {
				return alCat(xanStVstats(alTail(okR)), " ", xanStRejCount(badR, badSrcs))
			} else if (alHead(okR) == nil) {
				return alCat("positive suite failed: ", alTail(okR))
			} else {
				return alTail(badR)
			}
		}(),
	)
}

// Test 12: Opus types audit V-01..V-06/V-08/V-10 regressions -- each false pass must fail closed, while the
// sound variants (validated-operand arithmetic, return/param guards, explicit-constructor matches) still verify.
// !caps: !io
func xanStTypesAuditSoundness() any {
	okSrc := alCat("(data (Opt a) (ONone) (OSome (val a)))\n", "(struct (Bx a) (val a))\n", "(data Lst (Empty) (Link (h i64) (tl Lst)))\n", "(data Tk (TNum (n i64)) (TStr (s str)))\n", "(def vg-clamp ((v (vec i64))) -> (i64 (>= result 0)) (let ((u (vec-get-or v 0 0))) (if (> u 0) u 0)))\n", "(def vg-ret ((v (vec i64)) (i i64)) -> i64 (vec-get-or v i 0))\n", "(def opt-clamp ((o (Opt i64))) -> (i64 (>= result 0)) (match o ((ONone) 0) ((OSome n) (if (< n 0) 0 n))))\n", "(def opt-sum2 ((o (Opt i64)) (p (Opt i64))) -> (i64 (>= result 0))\n", "  (match o ((ONone) 0) ((OSome a) (match p ((ONone) 0) ((OSome b) (let ((s (+ a b))) (if (< s 0) 0 s)))))))\n", "(def bx-clamp ((b (Bx i64))) -> (i64 (>= result 1)) (let ((x (bx-val b))) (if (< x 1) 1 x)))\n", "(def nil-test ((xs (list i64))) -> (i64 (>= result 0)) (if (equal xs '()) 0 1))\n", "(def b-truth ((b bool) (x i64)) -> (i64 (>= result 0)) (requires (>= x 0) (< x 1000)) (if b x (+ x 1)))\n", "(def b-canon ((b bool)) -> bool (if b t nil))\n", "(def lst-len ((x Lst)) -> (i64 (>= result 0)) (match x ((Empty) 0) ((Link h tl) (let ((r (+ 1 (lst-len tl)))) (if (> r 1000000) 1000000 r)))))\n", "(def tk-ctor ((x Tk)) -> (i64 (>= result 0)) (match x ((TNum n) 0) ((TStr _) 2)))\n", "(def opt-diff ((o (Opt i64))) -> (i64 (>= result 0)) (match o ((ONone) 0) ((OSome a) (let ((d (- a a))) (if (< d 0) 0 d)))))\n", "(data P2or (Pr2 (a i64) (b i64)))\n", "(data Qor (QA (x i64) (y i64)) (QC))\n", "(def or-guard-twin () -> (i64 (= result 2)) (match (Pr2 1 9) ((or (Pr2 x _) (Pr2 _ x)) :when (> x 5) 1) (_ 2)))\n", "(def or-guard-multi () -> (i64 (= result 2)) (match (QA 1 9) ((or (QA x _) (QA _ x)) :when (> x 5) 1) ((QA _ _) 2) ((QC) 3)))\n", "(def nr-dec ((x i64)) -> (i64 (= result x)) (requires (>= x 0)) (decreases x) x)\n", "(def down ((n i64)) -> (i64 (= result 0)) (requires (>= n 0)) (decreases n) (if (<= n 0) 0 (down (- n 1))))\n", "(def pv-of-v ((pv (pvec (vec i64)))) -> (pvec (vec i64)) pv)\n", "(type (Boxed a) (list a))\n", "(def boxed-id ((xs (Boxed (list i64)))) -> (Boxed (list i64)) xs)\n", "(struct Pt2 ((x i64) (y i64)))\n", "(def pt2-get-x ((p Pt2)) -> (i64 (>= result 0)) (requires (>= (pt2-x p) 0) (< (pt2-x p) 100)) (pt2-x p))\n", "(def (poly-pos a) ((x a) (n i64 (and (>= n 0) (< n 100)))) -> (i64 (>= result 0)) (+ n 1))\n")
	okR := xanVerifySource(okSrc)
	badSrcs := []any{
		"(def f ((xs (list i64))) -> (i64 (= result 1)) (if (equal xs xs) 1 0))",
		"(type Nums (list i64)) (def f ((xs Nums)) -> (i64 (= result 1)) (if (equal xs xs) 1 0))",
		"(struct Holder (xs (list i64))) (def f ((h Holder)) -> (i64 (= result 1)) (if (equal h h) 1 0))",
		"(data Wrap (Mk (xs (list i64)))) (def f ((w Wrap)) -> (i64 (= result 1)) (if (equal w w) 1 0))",
		"(struct (Box a) (val a)) (def f ((b (Box i64))) -> (i64 (= result 1)) (if (equal (box-val b) (box-val b)) 1 0))",
		"(data (Option a) (None) (Some (val a))) (def f ((o (Option i64))) -> (i64 (= result 1)) (match o ((None) 1) ((Some n) (if (equal n n) 1 0))))",
		"(def f ((v (vec i64))) -> (i64 (= result 1)) (if (= (vec-get-or v 0 0) (vec-get-or v 0 0)) 1 0))",
		"(def f ((v (vec i64))) -> (i64 (= result 1)) (let ((a (vec-get-or v 0 0)) (b (vec-get-or v 1 0))) (if (= (- (+ a b) b) a) 1 0)))",
		"(def f ((v (vec i64))) -> (i64 (= result 1)) (let ((a (vec-get-or v 0 0)) (b (vec-get-or v 1 0))) (if (= (+ a b) (+ b a)) 1 0)))",
		"(def f ((v (vec i64))) -> (i64 (= result 1)) (if (vec-get-or v 0 0) 1 0))",
		"(data (Option a) (None) (Some (val a))) (def (id a) ((x a)) -> a x) (def f ((o (Option i64))) -> (i64 (= result 1)) (match o ((Some n) (let ((m (id n))) (if (= m m) 1 0))) ((None) 1)))",
		"(data (Lst a) (Empty) (Link (h a) (tl (Lst a)))) (def (last-or a) ((xs (Lst a)) (d a)) -> a (match xs ((Empty) d) ((Link h tl) (match tl ((Empty) h) ((Link _ _) (last-or tl d)))))) (def g ((xs (Lst i64))) -> (i64 (= result 1)) (let ((r (last-or xs 0))) (if (= r r) 1 0)))",
		"(def (mk-e a) ((n i64)) -> (list a) (requires (>= n 0)) (decreases n) (if (= n 0) '() (mk-e (- n 1)))) (def gi () -> (list i64) (mk-e 0)) (def f () -> i64 (ensures (= result 1)) (if (equal (gi) (gi)) 1 0))",
		"(data Wrap7 (WLeaf (v i64)) (W1 (x Wrap7)) (W2 (x Wrap7))) (def f ((a Wrap7) (b Wrap7)) -> i64 (requires (equal a b)) (ensures (equal (W2 (W1 a)) (W2 (W1 b)))) 0)",
		"(def f ((v (vec i64))) -> (i64 (= result 0)) (if (> (vec-get-or v 0 0) 1152921504606846975) 1 0))",
		"(def f ((m (map str i64))) -> (i64 (= result 0)) (if (> (map-get-or m \"k\" 0) 1152921504606846975) 1 0))",
		"(def f ((m (map str i64))) -> (i64 (= result 0)) (if (> (get-or m \"k\" 0) 1152921504606846975) 1 0))",
		"(def f ((pv (pvec i64))) -> (i64 (= result 0)) (if (> (pvec-get-or pv 0 0) 1152921504606846975) 1 0))",
		"(def f ((xs (list i64))) -> (i64 (= result 0)) (if (> (list-head-or xs 0) 1152921504606846975) 1 0))",
		"(struct (Box a) (val a)) (def f ((b (Box i64))) -> (i64 (= result 0)) (if (> (box-val b) 1152921504606846975) 1 0))",
		"(data (Option a) (None) (Some (val a))) (def f ((o (Option i64))) -> (i64 (= result 0)) (match o ((None) 0) ((Some n) (if (> n 1152921504606846975) 1 0))))",
		"(def f ((v (vec i64))) -> i64 (fx+ (vec-get-or v 0 0) 1))",
		"(type result i64) (type (fail a) i64) (def fail ((xs (list i64))) -> bool nil) (def (bad z) ((x z)) -> (list (fail result)) nil)",
		"(type (result a) i64) (def result ((x i64)) -> bool nil) (def (bad a) ((a i64)) -> (list (result a)) nil)",
		"(def f ((a bool) (b bool)) -> (i64 (= result 1)) (if (equal a b) (if (eq a b) 1 0) 1))",
		"(def f ((b bool)) -> (i64 (= result 1)) (if (equal b b) 1 0))",
		"(def f ((b bool)) -> (i64 (= result 1)) (if (eq b t) 1 (if b 0 1)))",
		"(def f ((b bool)) -> bool b)",
		"(def f ((b bool)) -> bool (or b nil))",
		"(struct M (n i64) (flag bool)) (def f ((m M)) -> (i64 (= result 1)) (if (eq (m-flag m) t) 1 (if (m-flag m) 0 1)))",
		"(data (Option a) (None) (Some (val a))) (def f ((o (Option bool))) -> (i64 (= result 1)) (match o ((Some t) 1) ((Some _) 1) ((None) 1)))",
		"(struct Mixed (n i64) (tag str)) (def f ((m Mixed)) -> (i64 (= result 1)) (if (equal m m) 1 0))",
		"(data Tok (Num (n i64)) (NilTok)) (def f ((x Tok)) -> (i64 (= result 1)) (if (equal x x) 1 0))",
		"(data Tok (Num (n i64)) (NilTok)) (def f ((x Tok)) -> (i64 (= result 0)) (match x ((NilTok) 0) ((Num n) (if (> n 1152921504606846975) 1 0))))",
		"(data Tok2 (Num2 (n i64)) (Str2 (s str))) (def f ((x Tok2)) -> (i64 (= result 1)) (match x ((Num2 n) 1) ((Str2 s) (if (equal s s) 1 0))))",
		"(struct P2 (a i64) (b i64)) (def f ((p P2)) -> (i64 (= result 1)) (if (equal p p) 1 0))",
		"(data Lst (Empty) (Link (h i64) (tl Lst))) (def f ((x Lst)) -> (i64 (= result 1)) (match x ((Empty) 1) ((Link h tl) (match tl ((Empty) 1) (_ (match tl ((Link a b) 1) (_ 0)))))))",
		"(data Lst (Empty) (Link (h i64) (tl Lst))) (def f ((x Lst)) -> (i64 (= result 1)) (match x ((Empty) 1) ((Link h tl) (match tl ((Empty) 1) ((Link a b) 1) (_ 0)))))",
		"(data Lst (Empty) (Link (h i64) (tl Lst))) (def f ((x Lst)) -> (i64 (= result 1)) (match x ((Empty) 1) ((Link h (Empty)) 1) ((Link h (Link a b)) 1) ((Link h _) 0)))",
		"(data Flag (FA) (FB)) (data Wrap (Mk (fl Flag))) (def f ((w Wrap)) -> (i64 (= result 1)) (match w ((Mk (FA)) :when (= 1 1) 1) ((Mk (FB)) 1) ((Mk _) 0)))",
		"(struct (Cell a) (c a)) (def f ((x (Cell i64))) -> (i64 (= result 1)) (let ((v (cell-c x))) (match (- v v) (0 1) (_ 2))))",
		"(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 1)) (match b ((Bx v) (match (- v v) (0 1) (_ 2)))))",
		"(struct (Cell a) (c a)) (def f ((x (Cell i64))) -> (i64 (= result 1)) (let ((v (cell-c x))) (match (- v v) ((or 0 1) 1) (_ 2))))",
		"(data (Box a) (Bx (v a))) (def f ((x (Box i64))) -> (i64 (= result 1)) (match x ((Bx v) (match (Bx (- v v)) ((Bx 0) 1) ((Bx _) 2)))))",
		"(def f ((v (vec i64))) -> (i64 (= result 1)) (let ((a (vec-get-or v 0 0))) (match (- a a) (0 1) (_ 2))))",
		"(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 1)) (match b ((Bx v) (if (match (- v v) (0 t)) 1 2))))",
		"(data Tk (TNum (n i64)) (TStr (s str))) (def f ((x Tk)) -> (i64 (>= result 0)) (match x ((TNum n) 0) ((TStr \"a\") 1) ((TStr _) 2)))",
		"(def f ((v (vec i64))) -> (i64 (= result 0)) (let ((a (vec-get-or v 0 0))) (- a a)))",
		"(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 0)) (match b ((Bx v) (- v v))))",
		"(data P (Pr (a i64) (b i64))) (def f () -> (i64 (= result 1)) (match (Pr 1 9) ((or (Pr x _) (Pr _ x)) :when (> x 5) 1) (_ 2)))",
		"(data Q (QA (x i64) (y i64)) (QC)) (def f () -> (i64 (= result 1)) (match (QA 1 9) ((or (QA x _) (QA _ x)) :when (> x 5) 1) ((QA _ _) 2) ((QC) 3)))",
		"(struct Ps (a i64) (s str)) (struct (Cell a) (c a)) (def f ((x (Cell Ps))) -> (i64 (= result 1)) (if (match (cell-c x) ((Ps a s) t)) 1 2))",
		"(struct Ps (a i64) (s str)) (data (Box a) (Bx (v a))) (def f ((b (Box Ps))) -> (i64 (= result 1)) (match b ((Bx p) (if (match p ((Ps x y) t)) 1 2))))",
		"(struct Ps (a i64) (s str)) (struct Wrapper (inner Ps) (n i64)) (def f ((o Wrapper)) -> (i64 (= result 1)) (if (match o ((Wrapper (Ps a s) n) t)) 1 2))",
		"(def f ((x i64)) -> (i64 (= result x)) (decreases -1) x)",
		"(def f ((n i64)) -> (i64 (= result 0)) (decreases n) (if (<= n 0) 0 (f (- n 1))))",
		"(def f ((n i64)) -> i64 (requires (>= n 0)) (decreases (- n 10)) n)",
	}
	badR := xanStAllRejected(badSrcs, 0)
	ok := alAnd(alHead(okR), func() any { return alHead(badR) })
	return xanStReport(
		"types-audit-v01-v10-soundness",
		ok,
		func() any {
			if alTruthy(ok) {
				return alCat(xanStVstats(alTail(okR)), " ", xanStRejCount(badR, badSrcs))
			} else if (alHead(okR) == nil) {
				return alCat("positive suite failed: ", alTail(okR))
			} else {
				return alTail(badR)
			}
		}(),
	)
}

// Neon-audit #5: a nested `else` match pattern binds like any variable (the old wildcard reading proved false
// contracts), a bare top-level `else` head stays the catch-all, and asymmetric `or` alternatives fail closed.
// !caps: (!io !try)
func xanStElseOrPatterns() any {
	okSrc := alCat("(data WrapE (WrapElse (item i64)))\n", "(def else-pat-id ((n i64)) -> i64 (ensures (= result n))\n", "  (let ((else 1)) (match (WrapElse n) ((WrapElse else) else))))\n", "(def else-top ((n i64)) -> i64 (ensures (= result 7)) (let ((else 7)) (match n (else else))))\n", "(def or-else-sym ((n i64)) -> i64 (ensures (= result n)) (let ((else 1)) (match n ((or else else) else))))\n", "(data W10 (A10 (x i64)) (B10 (x i64)) (C10))\n", "(def or-else-nested ((n i64)) -> i64 (ensures (= result n))\n", "  (let ((else 1)) (match (B10 n) ((or (A10 else) (B10 else)) else) (_ 0))))\n")
	okR := xanVerifySource(okSrc)
	badSrcs := []any{
		"(data WrapE (WrapElse (item i64))) (def bad-else-pat ((w WrapE)) -> i64 (ensures (= result 1)) (let ((else 1)) (match w ((WrapElse else) else))))",
		"(data WrapE (WrapElse (item i64))) (def bad-else-id ((n i64)) -> i64 (ensures (= result 1)) (let ((else 1)) (match (WrapElse n) ((WrapElse else) else))))",
		"(data Col6 (Red6) (Blue6)) (def bad-or-else-asym ((c Col6)) -> i64 (let ((else 1)) (match c ((or Red6 else) else))))",
		"(data W7 (A7 (x i64)) (B7 (y i64))) (def bad-or-asym ((v W7)) -> i64 (let ((x 1)) (match v ((or (A7 x) (B7 y)) x))))",
		"(data W8 (A8 (x i64)) (B8 (y i64))) (data Wr8 (Wr8c (w W8))) (def bad-or-nested-asym ((v Wr8)) -> i64 (let ((else 1)) (match v ((Wr8c (or (A8 else) (B8 y))) else))))",
		"(data Pr9 (Pr9c (a i64) (b i64))) (def bad-guarded-or ((a i64) (b i64)) -> i64 (requires (and (>= a 0) (< a 100) (>= b 0) (< b 100))) (ensures (or (> result 0) (< b 1))) (match (Pr9c a b) ((or (Pr9c x _) (Pr9c _ x)) :when (>= x 1) x) (_ 0)))",
	}
	badR := xanStAllRejected(badSrcs, 0)
	ok := alAnd(alHead(okR), func() any { return alHead(badR) })
	return xanStReport(
		"else-or-pattern-semantics",
		ok,
		func() any {
			if alTruthy(ok) {
				return alCat("nested else binds (true specs proved, false specs refused), top-level else catch-all, asymmetric or rejected=", alStr(alTail(badR)), "/", alStr(xanProperListLen(badSrcs)))
			} else if (alHead(okR) == nil) {
				return alCat("valid else/or patterns failed: ", alStr(alTail(okR)))
			} else {
				return alTail(badR)
			}
		}(),
	)
}

// Self-test table chunk 1/2 of xan-st-t7-types ok-src (source lines).
// local
func xanStT7TypesOkSrc1() any {
	return alCat("(type MaybeI (? i64))\n", "(type (OptA a) (? a))\n", "(def opt-val ((flag bool) (x i64)) -> (? i64) (if flag x nil))\n", "(def opt-nil () -> (? i64) nil)\n", "(def opt-col-direct ((x (? (? i64)))) -> (? i64) x)\n", "(def opt-col-alias ((x (? MaybeI))) -> (? i64) x)\n", "(def opt-col-param ((x (OptA (OptA i64)))) -> (? i64) x)\n", "(def opt-narrow-if ((x (? i64))) -> i64\n", "  (ensures (>= result 0))\n", "  (if (null x) 0 (if (>= x 0) x 0)))\n", "(def opt-narrow-not ((x (? i64))) -> i64\n", "  (ensures (>= result 0))\n", "  (if (not (null x)) (if (and (>= x 0) (< x 1000)) (+ x 1) 0) 0))\n", "(def opt-narrow-cond ((x (? i64))) -> i64\n", "  (ensures (>= result 0))\n", "  (cond ((null x) 0) ((>= x 0) x) (t 0)))\n", "(def opt-narrow-req ((x (? i64))) -> i64\n", "  (requires (not (null x)))\n", "  (ensures (>= result 0))\n", "  (if (>= x 0) x 0))\n", "(def opt-and-narrow ((x (? i64))) -> i64\n", "  (ensures (>= result 0))\n", "  (if (and (not (null x)) (> x 0)) x 0))\n", "(def opt-req-multi ((x (? i64))) -> i64\n", "  (requires (not (null x)) (>= x 0) (< x 100))\n", "  (ensures (= result (+ x 1)))\n", "  (+ x 1))\n", "(def io-case-shadow ((s sym)) -> i64 !io\n", "  (let ((lambda 1)) (case s (bind lambda) (else 0))))\n", "(def opt-bool-ok ((b (? bool))) -> (? bool)\n", "  (if (null b) nil (if b t nil)))\n", "(def opt-bool-truth ((b (? bool))) -> i64\n", "  (ensures (>= result 0))\n", "  (if (null b) 0 (if b 1 2)))\n", "(def one-val-ok ((x i64)) -> (values i64)\n", "  (requires (and (>= x 0) (< x 100)))\n", "  (ensures (= result (+ x 1)))\n", "  (values (+ x 1)))\n", "(def one-val-lam-ok () -> (fn (i64) (values i64))\n", "  (lambda ((x i64)) -> (values i64) (values x)))\n", "(type PairRet (values i64 str))\n", "(def pair-ret-alias ((x i64)) -> PairRet (values x \"a\"))\n", "(def use-pair-ret-alias ((x i64)) -> i64\n", "  (requires (and (>= x 0) (< x 100)))\n", "  (ensures (= result (+ x 1)))\n", "  (bind ((n i64) (s str)) (pair-ret-alias x) (+ n 1)))\n", "(def (poly-rec-opt a) ((n i64) (x a)) -> (? a)\n", "  (requires (>= n 0))\n", "  (decreases n)\n", "  (if (= n 0) x (poly-rec-opt (- n 1) x)))\n", "(struct SFutOk (f (future i64)))\n", "(data DFutOk (DFOkNone) (DFOkSome (f (future i64))))\n", "(def async-sfut ((s SFutOk)) -> SFutOk !actors s)\n", "(def async-dfut ((d DFutOk)) -> DFutOk !actors d)\n", "(module t7shadow\n", "  (export sh-eff)\n", "  (def sh-eff () -> i64 !io\n", "    (let ((lambda 1) (bind 2) (mv-let 3))\n", "      (+ lambda (+ bind mv-let)))))\n", "(def opt-call-narrow ((flag bool) (x i64)) -> i64\n", "  (requires (and (>= x 0) (< x 100)))\n", "  (ensures (>= result 0))\n", "  (let ((m (opt-val flag x))) (if (null m) 0 m)))\n", "(type IntStr (tuple i64 str))\n", "(def mk-tup ((x i64)) -> IntStr (vec x \"ok\"))\n", "(def mk-tup-lit () -> (tuple i64 str) #(10 \"hi\"))\n", "(def tup-len-vc ((tp (tuple i64 str))) -> i64\n", "  (ensures (= result 2))\n", "  (vec-len tp))\n", "(def tup-len-poly ((tp (tuple i64 str bool))) -> i64\n", "  (ensures (and (= result 3) (= (length tp) 3)))\n", "  (len tp))\n", "(def tup-ref-const ((x i64)) -> i64\n", "  (requires (and (>= x 0) (< x 100)))\n", "  (ensures (= result (+ x 1)))\n", "  (let ((tp (mk-tup x))) (+ (vec-ref tp 0) 1)))\n", "(def tup-ref-param ((tp (tuple i64 str))) -> i64\n", "  (requires (and (>= (vec-ref tp 0) 0) (< (vec-ref tp 0) 100)))\n", "  (ensures (>= result 1))\n", "  (+ (vec-ref tp 0) 1))\n", "(def tup-ref-str ((tp (tuple i64 str))) -> str (vec-ref tp 1))\n", "(def tup-homog-dyn ((tp (tuple i64 i64)) (i i64)) -> i64\n", "  (requires (and (>= i 0) (< i 2)))\n", "  (vec-ref tp i))\n", "(def tup-nested () -> (tuple i64 (tuple i64 str)) (vec 1 (vec 2 \"z\")))\n", "(def tup-opt-slot ((flag bool)) -> (tuple (? i64) str) (vec (if flag 5 nil) \"a\"))\n", "(type FutI (future i64))\n", "(def async-bare ((f future)) -> future !actors f)\n", "(def async-typed ((f (future i64))) -> FutI !actors f)\n", "(def fn-empty-eff ((g (fn (i64) i64 ()))) -> (fn (i64) i64) g)\n", "(def fn-pure-eff ((g (fn (i64) i64 !pure))) -> (fn (i64) i64 ()) g)\n", "(def fn-io-eff ((g (fn (i64) i64 !io))) -> (fn (i64) i64 !io) g)\n", "(def fn-pure-to-io ((g (fn (i64) i64))) -> (fn (i64) i64 !io) g)\n", "(def (id-eff a !e) ((g (fn (a) a !e))) -> (fn (a) a !e) g)\n", "(def- (eff-order !e) ((g (fn (i64) i64 (!e !io)))) -> (fn (i64) i64 (!io !e)) g)\n", "(defun (run-eff a !e) ((g (fn (a) a !e)) (x a)) -> a !e x)\n", "(defun-local (run-io-eff a !e) ((g (fn (a) a (!io !e))) (x a)) -> a (!io !e) (print x) x)\n", "(def mk-adder () -> (fn (i64) i64)\n", "  (lambda ((x i64)) -> i64 (if (and (>= x -1000) (< x 1000)) (+ x 1) 0)))\n", "(def mk-id-lam () -> (fn (i64) i64) (lambda ((x i64)) x))\n", "(def mk-mixed-lam () -> (fn (i64 str) i64) (lambda ((x i64) y) -> i64 x))\n", "(def use-mixed-let () -> i64 (ensures (= result 1)) (let ((g (lambda ((x i64) y) -> i64 x))) 1))\n", "(def mk-thread-lam () -> (fn (i64) i64)\n", "  (lambda ((x i64)) -> i64 (if (and (>= x 0) (< x 100)) (->> x (+ 1)) 0)))\n")
}

// Self-test table chunk 2/2 of xan-st-t7-types ok-src (source lines).
// local
func xanStT7TypesOkSrc2() any {
	return alCat("(def pair-val ((x i64)) -> (values i64 str) (values x \"ok\"))\n", "(def use-bind-vc ((x i64)) -> i64\n", "  (requires (and (>= x 0) (< x 100)))\n", "  (ensures (= result (+ x 1)))\n", "  (bind ((n i64) (s str)) (pair-val x) (+ n 1)))\n", "(def use-mvlet-mixed ((x i64)) -> i64\n", "  (requires (and (>= x 0) (< x 100)))\n", "  (ensures (= result (+ x 2)))\n", "  (mv-let (n (s str)) (pair-val x) (->> n (+ 2))))\n", "(def divmod-v ((a i64) (b i64)) -> (values i64 i64)\n", "  (requires (and (> b 0) (>= a 0) (< a 1000)))\n", "  (values (/ a b) (mod a b)))\n", "(def use-divmod ((a i64) (b i64)) -> i64\n", "  (requires (and (> b 0) (< b 100) (>= a 0) (< a 1000)))\n", "  (ensures (= result a))\n", "  (bind ((q i64) (r i64)) (divmod-v a b) (+ (* q b) r)))\n", "(def bind-opt-slot () -> i64\n", "  (ensures (= result 10))\n", "  (bind ((a i64) (b (? i64))) (values 10 nil) (if (null b) a (+ a b))))\n", "(def cond-opt-fall ((x i64)) -> ((? i64) (or (null result) (> result 0)))\n", "  (cond ((> x 0) x)))\n", "(module t7m\n", "  (export NumM wrap-m)\n", "  (type NumM i64)\n", "  (def (eff-m !e) ((g (fn (NumM) NumM !e)) (x NumM)) -> NumM !e x)\n", "  (def wrap-m ((x NumM)) -> (tuple (? NumM) str)\n", "    (bind ((a NumM) (s str)) (values x \"m\")\n", "      (let ((f (lambda ((z NumM)) -> NumM z))) (vec a s)))))\n", "(import t7m :as m7)\n", "(def use-m7 ((x m7/NumM)) -> i64\n", "  (ensures (= result 2))\n", "  (vec-len (m7/wrap-m x)))\n", "(def id-sb-uniq ((sb !strbuf)) -> !strbuf sb)\n", "(def id-sb-bor ((sb &strbuf)) -> strbuf sb)\n", "(def id-eb ((eb ext-bytes)) -> ext-bytes eb)\n", "(def id-mb ((mb mut-bytes)) -> mut-bytes mb)\n", "(def sb-nonnull ((sb strbuf)) -> bool (ensures (not result)) (null sb))\n", "(def eb-nonnull ((eb ext-bytes)) -> bool (ensures (not result)) (null eb))\n", "(def mb-nonnull ((mb mut-bytes)) -> bool (ensures (not result)) (null mb))\n", "(def sb-pred-disjoint ((x (or strbuf i64))) -> i64 (ensures (= result (if (strbufp x) 1 0))) (if (strbufp x) 1 0))\n", "(def eb-pred-disjoint ((x (or ext-bytes str))) -> i64 (ensures (= result (if (ext-bytes-p x) 1 0))) (if (ext-bytes-p x) 1 0))\n", "(def mb-pred-disjoint ((x (or mut-bytes i64))) -> i64 (ensures (= result (if (mut-bytes-p x) 1 0))) (if (mut-bytes-p x) 1 0))\n")
}

// Assemble the ok-src table of xan-st-t7-types from its ordered chunks.
// local
func xanStT7TypesOkSrc() any {
	return alCat(xanStT7TypesOkSrc1(), xanStT7TypesOkSrc2())
}

// Self-test table chunk 1/2 of xan-st-t7-types bad-srcs (list items).
// local
func xanStT7TypesBadSrcs1() any {
	return []any{
		"(def bad ((x ?)) -> i64 0)",
		"(def bad ((x (?))) -> i64 0)",
		"(def bad ((x (? i64 str))) -> i64 0)",
		"(def bad ((x (? !vec))) -> i64 0)",
		"(def bad ((x (? (!vec i64)))) -> i64 0)",
		"(type UV (!vec i64)) (def bad ((x (? UV))) -> i64 0)",
		"(type ? i64)",
		"(def bad ((x (? i64))) -> i64 (+ x 1))",
		"(def bad ((x (? i64))) -> bool (< x 10))",
		"(def bad ((x (? i64))) -> i64 x)",
		"(def bad ((b bool)) -> (? i64) b)",
		"(def bad ((x (? i64))) -> i64 (if (null x) (+ x 1) 0))",
		"(def bad ((x (? i64))) -> i64 (cond ((null x) (+ x 1)) (t 0)))",
		"(def bad ((v i64-vec) (i (? i64))) -> i64 (i64-vec-ref v i))",
		"(def bad ((v (? i64-vec))) -> i64 (i64-vec-len v))",
		"(def bad ((tp (? (tuple i64 str)))) -> i64 (vec-ref tp 0))",
		"(def bad () -> (? i64) (+ 1152921504606846975 1))",
		"(def bad ((tp tuple)) -> i64 0)",
		"(def bad ((tp (tuple))) -> i64 0)",
		"(def bad ((tp (tuple i64 !vec))) -> i64 0)",
		"(def bad ((tp (tuple (!vec i64)))) -> i64 0)",
		"(type UV (!vec i64)) (def bad ((tp (tuple i64 UV))) -> i64 0)",
		"(type tuple i64)",
		"(def bad ((tp (tuple i64 str))) -> i64 (vec-ref tp 2))",
		"(def bad ((tp (tuple i64 str))) -> i64 (vec-ref tp -1))",
		"(def bad ((tp (tuple i64 str)) (i i64)) -> i64 (requires (and (>= i 0) (< i 2))) (vec-ref tp i))",
		"(def bad ((tp (tuple i64 i64)) (i i64)) -> i64 (vec-ref tp i))",
		"(def bad () -> (tuple i64 str) (vec \"oops\" \"hi\"))",
		"(def bad () -> (tuple i64 str) #(\"oops\" \"hi\"))",
		"(def bad () -> (tuple i64 str) (vec 1))",
		"(def bad () -> (tuple i64 str) #(1 \"hi\" 3))",
		"(def bad ((tp (tuple i64 str))) -> i64 (ensures (= result 3)) (vec-len tp))",
		"(def bad () -> (tuple i64 str) (vec (+ 1152921504606846975 1) \"hi\"))",
		"(def bad-utd-tup ((v (vec i64))) -> (i64 (= result 0)) (bind ((tp (tuple i64 str))) (values (vec (vec-get-or v 0 0) \"hi\")) (if (> (vec-ref tp 0) 1152921504606846975) 1 0)))",
		"(def bad ((f future)) -> future f)",
		"(def bad ((f (future i64))) -> (future i64) f)",
		"(def bad ((f (? (future i64)))) -> i64 0)",
		"(def bad ((tp (tuple i64 (future str)))) -> i64 0)",
		"(def bad ((x i64)) -> i64 (force (future x)))",
		"(def bad ((x i64)) -> i64 (await (spawn-future x)))",
		"(def bad ((f (future))) -> i64 !actors 0)",
		"(def bad ((f (future i64 str))) -> i64 !actors 0)",
		"(def bad ((f (future !vec))) -> i64 !actors 0)",
		"(type UV (!vec i64)) (def bad ((f (future UV))) -> i64 !actors 0)",
		"(type future i64)",
		"(def bad ((g (fn (i64) i64 !e))) -> i64 0)",
		"(def bad ((g (fn (i64) i64 (!io !e)))) -> i64 0)",
		"(def bad ((x i64)) -> i64 !e x)",
		"(def (bad !e) ((g (fn (i64) i64 !other))) -> i64 0)",
		"(def (bad !e) ((x i64)) -> i64 !other x)",
		"(def bad ((g (fn (i64) i64 (!pure !io)))) -> i64 0)",
		"(def bad ((g (fn (i64) i64 (!pure)))) -> i64 0)",
		"(def bad ((g (fn (i64) i64 !vec))) -> i64 0)",
		"(def (bad !io) ((x i64)) -> i64 x)",
		"(def (bad !pure) ((x i64)) -> i64 x)",
		"(def (bad !vec) ((x i64)) -> i64 x)",
		"(def (bad !i64-vec) ((x i64)) -> i64 x)",
		"(def (bad !e !e) ((x i64)) -> i64 x)",
		"(def (bad !) ((x i64)) -> i64 x)",
		"(struct (S !io) (x i64))",
		"(data (D !vec) (Mk (x i64)))",
		"(type (Tz !e !e) (fn (i64) i64 !e))",
		"(def (bad !e) ((x !e)) -> !e x)",
		"(def bad ((g (fn (i64) i64 !io))) -> (fn (i64) i64) g)",
		"(def (bad !e) ((x i64)) -> i64 !e (ensures (= result x)) x)",
		"(def (ef !e) ((x i64)) -> i64 !e x) (def bad ((x i64)) -> i64 (ef x))",
		"(def bad () -> i64 (let ((g (lambda ((v !vec)) 0))) 0))",
		"(def bad () -> i64 (let ((g (lambda ((v (!vec i64))) -> i64 0))) 0))",
		"(type UV (!vec i64)) (def bad () -> i64 (let ((g (lambda ((v UV)) -> i64 0))) 0))",
		"(def bad () -> i64 !io (let ((g (lambda ((v !vec)) 0))) 0))",
		"(def bad () -> (fn (i64) str) (lambda ((x i64)) -> str x))",
		"(def bad () -> (fn (i64) i64) (lambda ((x i64)) -> i64 (+ x 1)))",
		"(def bad () -> (fn (i64) i64) (lambda ((x i64)) -> i64 (/ x 0)))",
		"(def bad () -> (fn (i64) i64) (lambda ((x i64) (x str)) -> i64 x))",
		"(def bad () -> (fn (i64) i64) (lambda ((x i64)) -> i64))",
		"(def bad () -> i64 (let ((g (lambda ((f (future i64))) -> i64 0))) 0))",
		"(def bad () -> i64 (let ((g (lambda ((h (fn (i64) i64 !e))) -> i64 0))) 0))",
		"(def bad () -> (values) 0)",
		"(def bad () -> i64 (values))",
		"(def bad () -> (values i64 !vec) (values 1 nil))",
		"(def bad () -> i64 (bind ((v !vec)) (values nil) 0))",
		"(def bad () -> i64 (mv-let ((v (!vec i64))) (values nil) 0))",
		"(type UV (!vec i64)) (def bad () -> i64 (bind ((v UV)) (values 1) 0))",
		"(def pair-v ((x i64)) -> (values i64 str) (values x \"ok\")) (def bad () -> i64 (bind ((a str) (b i64)) (pair-v 1) b))",
		"(def pair-v ((x i64)) -> (values i64 str) (values x \"ok\")) (def bad () -> i64 (bind ((a i64)) (pair-v 1) a))",
		"(def pair-v ((x i64)) -> (values i64 str) (values x \"ok\")) (def bad () -> i64 (bind ((a i64) (b str) (c i64)) (pair-v 1) a))",
		"(def pair-v ((x i64)) -> (values i64 str) (values x \"ok\")) (def bad () -> i64 (bind ((a i64) (a str)) (pair-v 1) 0))",
		"(def pair-v ((x i64)) -> (values i64 str) (values x \"ok\")) (def bad ((x i64)) -> i64 (requires (and (>= x 0) (< x 100))) (ensures (= result x)) (bind ((n i64) (s str)) (pair-v x) (+ n 1)))",
		"(def bad () -> (values i64 str) (values (+ 1152921504606846975 1) \"a\"))",
		"(def bad ((x (values i64 i64))) -> i64 0)",
		"(struct SVal (x (values i64 i64)))",
		"(data DVal (MkV (x (values i64 i64))))",
		"(def bad ((x (? (values i64 i64)))) -> i64 0)",
		"(def bad ((x (tuple (values i64 i64)))) -> i64 0)",
		"(def bad ((x (vec (values i64 i64)))) -> i64 0)",
		"(def bad () -> i64 (bind ((a (values i64 i64))) (values 1) 0))",
		"(def bad () -> i64 (let ((g (lambda ((x (values i64 i64))) 0))) 0))",
		"(type PR (values i64 i64)) (def bad ((x PR)) -> i64 0)",
		"(type PR (values i64 i64)) (struct SPR (x PR))",
		"(def bad () -> i64 (let ((p (values 1 42))) 0))",
		"(def pair-ii ((x i64)) -> (values i64 i64) (values x 42)) (def bad ((x i64)) -> i64 (let ((p (pair-ii x))) 0))",
		"(def (id a) ((x a)) -> a x) (def bad () -> i64 (bind (a b) (id (values 1 42)) a))",
	}
}

// Self-test table chunk 2/2 of xan-st-t7-types bad-srcs (list items).
// local
func xanStT7TypesBadSrcs2() any {
	return []any{
		"(def (id a) ((x a)) -> a x) (def pair-ii ((x i64)) -> (values i64 i64) (values x 42)) (def bad ((x i64)) -> i64 (bind (a b) (id (pair-ii x)) a))",
		"(def bad () -> i64 (match (values 1 42) (_ 0)))",
		"(def bad () -> i64 (case (values 1 42) (else 0)))",
		"(def pair-ii ((x i64)) -> (values i64 i64) (values x 42)) (def bad ((x i64)) -> i64 (bind ((a i64) (b i64)) (values (pair-ii x) 1) (+ a b)))",
		"(def pair-ii ((x i64)) -> (values i64 i64) (values x 42)) (def bad ((x i64)) -> (values i64 i64) (values (pair-ii x)))",
		"(def bad ((x i64)) -> (values i64 i64) (ensures (= 1 1)) (values x 42))",
		"(def c2-f1 ((tp (tuple i64 str))) -> (i64 (= result 0)) (if (> (vec-ref tp 0) 1152921504606846975) 1 0))",
		"(def c2-f2 ((tp (tuple i64 str))) -> (i64 (= result 1)) (if (equal (vec-ref tp 0) (vec-ref tp 0)) 1 0))",
		"(def c2-f3 ((tp (tuple i64 str))) -> i64 (fx+ (vec-ref tp 0) 0))",
		"(def c2-f4 ((tp (tuple (tuple i64 i64) str))) -> i64 (vec-len (vec-ref tp 0)))",
		"(def c2-f5 ((tp (tuple i64 i64)) (i i64)) -> (i64 (= result 0)) (requires (and (>= i 0) (< i 2))) (if (> (vec-ref tp i) 1152921504606846975) 1 0))",
		"(def take-t ((tp (tuple i64 str))) -> i64 (vec-len tp)) (def c2-ex-call ((v (vec i64))) -> i64 (take-t (vec (vec-get-or v 0 0) \"hi\")))",
		"(def c2-ex-ret ((v (vec i64))) -> (tuple i64 str) (vec (vec-get-or v 0 0) \"hi\"))",
		"(def c2-ex-ens ((tp (tuple i64 str))) -> (tuple i64 str) (ensures (equal (vec-ref result 0) (vec-ref result 0))) tp)",
		"(struct STup (tp (tuple i64 str))) (def c2-ex-struct-mk ((v (vec i64))) -> STup (make-STup (vec (vec-get-or v 0 0) \"hi\")))",
		"(struct STup (tp (tuple i64 str))) (def c2-ex-struct-get ((s STup)) -> i64 (vec-len (STup-tp s)))",
		"(def take-opt ((x (? i64))) -> i64 (if (null x) 0 x)) (def c3-ovf () -> i64 (take-opt (+ 1152921504606846975 1)))",
		"(def take-opt ((x (? i64))) -> i64 (if (null x) 0 x)) (def c3-utd-arg ((v (vec i64))) -> i64 (take-opt (vec-get-or v 0 0)))",
		"(def c3-utd-ret ((v (vec i64))) -> (? i64) (vec-get-or v 0 0))",
		"(def c3-utd-lam ((v (vec i64))) -> (fn () (? i64)) (lambda () -> (? i64) (vec-get-or v 0 0)))",
		"(struct SOpt (x (? i64))) (def c3-struct-ovf () -> SOpt (make-SOpt (+ 1152921504606846975 1)))",
		"(def c4-def () -> (values i64) (+ 1152921504606846975 1))",
		"(def c4-def-v () -> (values i64) (values (+ 1152921504606846975 1)))",
		"(def c4-lam () -> (fn () (values i64)) (lambda () -> (values i64) (+ 1152921504606846975 1)))",
		"(def c4-opt () -> (values (? i64)) (+ 1152921504606846975 1))",
		"(def c5-lam-exp () -> (fn () (values i64 str)) (lambda () -> (values i64 str) (values (+ 1152921504606846975 1) \"a\")))",
		"(def c5-lam-inf () -> i64 (let ((g (lambda () (values (+ 1152921504606846975 1) 0)))) 0))",
		"(def c5-lam-opt () -> (fn () (values (? i64) str)) (lambda () -> (values (? i64) str) (values (+ 1152921504606846975 1) \"a\")))",
		"(def (id-mv a) ((x a)) -> (values a i64) (values x 0)) (def c6-mv ((v (vec i64))) -> (i64 (= result 0)) (bind (m k) (id-mv (vec-get-or v 0 0)) (if (> m 1152921504606846975) 1 0)))",
		"(def (rmv a) ((n i64) (x a)) -> (values a i64) (requires (>= n 0)) (decreases n) (if (= n 0) (values x 0) (rmv (- n 1) x))) (def c6-rmv ((v (vec i64))) -> (i64 (= result 0)) (bind (m k) (rmv 1 (vec-get-or v 0 0)) (if (> m 1152921504606846975) 1 0)))",
		"(def (id-opt a) ((x a)) -> (? a) x) (def c6-opt ((v (vec i64))) -> (i64 (= result 0)) (let ((o (id-opt (vec-get-or v 0 0)))) (if (null o) 0 (if (> o 1152921504606846975) 1 0))))",
		"(def (ropt a) ((n i64) (x a)) -> (? a) (requires (>= n 0)) (decreases n) (if (= n 0) x (ropt (- n 1) x))) (def c6-ropt ((v (vec i64))) -> (i64 (= result 0)) (let ((o (ropt 1 (vec-get-or v 0 0)))) (if (null o) 0 (if (> o 1152921504606846975) 1 0))))",
		"(def (id-tup a) ((x a)) -> (tuple a i64) (vec x 0)) (def c6-tup ((v (vec i64))) -> (i64 (= result 0)) (let ((tp (id-tup (vec-get-or v 0 0)))) (if (> (vec-ref tp 0) 1152921504606846975) 1 0)))",
		"(def (rtup a) ((n i64) (x a)) -> (tuple a i64) (requires (>= n 0)) (decreases n) (if (= n 0) (vec x 0) (rtup (- n 1) x))) (def c6-rtup ((v (vec i64))) -> (i64 (= result 2)) (vec-len (rtup 1 (vec-get-or v 0 0))))",
		"(def h1-bool () -> i64 (let ((g (lambda ((b bool)) b))) 0))",
		"(def h1-int () -> i64 (let ((g (lambda ((v (vec i64))) (vec-get-or v 0 0)))) 0))",
		"(def h1-mv () -> i64 (let ((g (lambda ((v (vec i64))) (values (vec-get-or v 0 0) 0)))) 0))",
		"(def h2-ret ((b (? bool))) -> (? bool) b)",
		"(def h2-eq ((b (? bool))) -> (i64 (= result 1)) (if (null b) 1 (if (eq b t) 1 (if b 0 1))))",
		"(struct SB (flag (? bool))) (def h2-st-ret ((s SB)) -> (? bool) (SB-flag s))",
		"(struct SB (flag (? bool))) (def h2-st-eq ((s SB)) -> (i64 (= result 1)) (let ((f (SB-flag s))) (if (null f) 1 (if (eq f t) 1 (if f 0 1)))))",
		"(struct SFut (f (future i64))) (def h3-s ((s SFut)) -> SFut s)",
		"(struct SFut (f (future i64))) (struct OuterF (s SFut)) (def h3-nested ((o OuterF)) -> OuterF o)",
		"(data DFut (DFNone) (DFSome (f (future i64)))) (def h3-d ((d DFut)) -> DFut d)",
		"(data DFut (DFNone) (DFSome (f (future i64)))) (def h3-ctor () -> i64 (let ((d (DFNone))) 0))",
		"(module m2sh (def bad () -> i64 (let ((lambda 1)) (lambda 2))))",
		"(module m2sh2 (def bad () -> i64 (let ((bind 1)) (bind 2))))",
		"(def m3-pure-bare () -> i64 (let ((g (lambda ((x i64)) -> !vec x))) 0))",
		"(def m3-pure-param () -> i64 (let ((g (lambda ((x i64)) -> (!vec i64) x))) 0))",
		"(type UV (!vec i64)) (def m3-pure-alias () -> i64 (let ((g (lambda ((x i64)) -> UV x))) 0))",
		"(def m3-eff-bare () -> i64 !io (let ((g (lambda ((x i64)) -> !vec x))) 0))",
		"(def m3-eff-param () -> i64 !io (let ((g (lambda ((x i64)) -> (!vec i64) x))) 0))",
		"(type UV (!vec i64)) (def m3-eff-alias () -> i64 !io (let ((g (lambda ((x i64)) -> UV x))) 0))",
		"(def launder-v1 ((v (vec i64))) -> (values i64) (vec-get-or v 0 0)) (def bad-v1 ((v (vec i64))) -> (i64 (= result 0)) (if (> (launder-v1 v) 1152921504606846975) 1 0))",
		"(def launder-mv ((n i64) (v (vec i64))) -> (values i64 i64) (requires (>= n 0)) (decreases n) (if (= n 0) (values (vec-get-or v 0 0) 0) (launder-mv (- n 1) v))) (def bad-mv ((v (vec i64))) -> (i64 (= result 0)) (bind ((x i64) (y i64)) (launder-mv 0 v) (if (> x 1152921504606846975) 1 0)))",
		"(def bad-lam-unann-param () -> (fn (i64) i64) (lambda (x) -> i64 (if (> x 1152921504606846975) (/ 1 0) 0)))",
		"(def bad-lam-unann-ret ((v (vec i64))) -> (fn () i64) (lambda () (vec-get-or v 0 0)))",
		"(def bad-bang-eb ((x !ext-bytes)) -> !ext-bytes x)",
		"(def bad-bang-mb ((x !mut-bytes)) -> !mut-bytes x)",
		"(type strbuf i64)",
		"(type ext-bytes i64)",
		"(type mut-bytes i64)",
		"(def (bad-eff-sb !strbuf) ((x i64)) -> i64 x)",
		"(def bad-mb-mut ((m mut-bytes)) -> i64 (mut-bytes-set-u8! m 0 1))",
		"(def bad-eb-wrap ((h i64)) -> ext-bytes (ffi-ext-bytes-wrap h))",
		"(def bad-pat-eb ((v any)) -> i64 (match v ((: x ext-bytes) 1) (_ 0)))",
		"(def bad-pat-mb ((v any)) -> i64 (match v ((: x mut-bytes) 1) (_ 0)))",
	}
}

// Assemble the bad-srcs table of xan-st-t7-types from its ordered chunks.
// local
func xanStT7TypesBadSrcs() any {
	return append(xanStT7TypesBadSrcs1(), xanStT7TypesBadSrcs2())
}

// Test 14: T7 typing and effect parity ((? T), (tuple ...), future/(future T), 3-arg fn & !e, typed lambda, values + bind/mv-let).
// !caps: !io
func xanStT7Types() any {
	okSrc := xanStT7TypesOkSrc()
	okR := xanVerifySource(okSrc)
	badSrcs := xanStT7TypesBadSrcs()
	badR := xanStAllRejected(badSrcs, 0)
	eqM1 := xanVerifyOptEquiv(
		"(def opt-inc ((x (? i64))) -> i64 (requires (not (null x)) (>= x 0) (< x 100)) (fx* x 2))",
		"(def opt-inc ((x (? i64))) -> i64 (requires (not (null x)) (>= x 0) (< x 100)) (fxshl x 1))",
	)
	ok := alAnd(
		alHead(okR),
		func() any {
			return alAnd(alHead(badR), func() any { return alHead(eqM1) })
		},
	)
	return xanStReport(
		"t7-types-values-nullable-tuple-lambda-eff",
		ok,
		func() any {
			if alTruthy(ok) {
				return alCat(xanStVstats(alTail(okR)), " ", xanStRejCount(badR, badSrcs), " equiv_m1=ok")
			} else if (alHead(okR) == nil) {
				return alCat("positive suite failed: ", alTail(okR))
			} else if (alHead(eqM1) == nil) {
				return alCat("M1 equiv failed: ", alTail(eqM1))
			} else {
				return alTail(badR)
			}
		}(),
	)
}

// True for an exact borrow head name (lowercased), never a prefix: `&rest` and `&open` are not borrows.
func xanT18cBorHeadP(s any) bool {
	return (stringp(s) &&
		(alEqual(s, "&vec") ||
			alEqual(s, "&map") ||
			alEqual(s, "&record") ||
			alEqual(s, "&strbuf") ||
			alEqual(s, "&i64-vec") ||
			alEqual(s, "&f64-vec") ||
			alEqual(s, "&f32-vec") ||
			alEqual(s, "&i32-vec") ||
			alEqual(s, "&u8-vec")))
}

// The base type of a borrow type (`(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`); any other type unchanged.
func xanT18cEraseType(ty any) any {
	if (symbolp(ty) && (!(ty == nil)) && alTruthy(xanT18cBorHeadP(stringDowncase(alStr(ty))))) {
		return alSym(alSub(alStr(ty), 1, alLen(alStr(ty))))
	} else if (pairp(ty) &&
		symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		alTruthy(xanT18cBorHeadP(stringDowncase(alStr(alHead(ty)))))) {
		return alCons(alSym(alSub(alStr(alHead(ty)), 1, alLen(alStr(alHead(ty))))), alTail(ty))
	} else {
		return ty
	}
}

// Reverses `acc` in front of an (improper) tail.
func xanT18cRevTail(acc any, tail any) any {
	if (acc == nil) {
		return tail
	} else {
		return xanT18cRevTail(alTail(acc), alCons(alHead(acc), tail))
	}
}

// A parameter list with the top-level type of every `(name Type ...)` parameter erased.
func xanT18cEraseParams(ps any, acc any) any {
	if (!pairp(ps)) {
		return xanT18cRevTail(acc, ps)
	} else {
		p := alHead(ps)
		return xanT18cEraseParams(
			alTail(ps),
			alCons(func() any { if (pairp(p) && pairp(alTail(p))) { return alCons(alHead(p), alCons(xanT18cEraseType(alHead(alTail(p))), alTail(alTail(p)))) }; return p }(), acc),
		)
	}
}

// One top-level form with borrow parameter types erased (`def` / `def-` and long forms; `module` bodies).
func xanT18cEraseForm(f any) any {
	if (!(pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)) && pairp(alTail(f)))) {
		return f
	} else {
		h := stringDowncase(alStr(alHead(f)))
		if ((alEqual(h, "def") || alEqual(h, "def-") || alEqual(h, "defun") || alEqual(h, "defun-local")) &&
			pairp(alTail(alTail(f)))) {
			return alCons(alHead(f), alCons(alHead(alTail(f)), alCons(xanT18cEraseParams(alHead(alTail(alTail(f))), nil), alTail(alTail(alTail(f))))))
		} else if alEqual(h, "module") {
			return alCons(alHead(f), alCons(alHead(alTail(f)), xanT18cEraseForms(alTail(alTail(f)), nil)))
		} else {
			return f
		}
	}
}

// Every top-level form with borrow parameter types erased.
func xanT18cEraseForms(forms any, acc any) any {
	if (!pairp(forms)) {
		return xanT18cRevTail(acc, forms)
	} else {
		return xanT18cEraseForms(alTail(forms), alCons(xanT18cEraseForm(alHead(forms)), acc))
	}
}

// Wave-T18 suite: a contract over `&` borrow parameters verifies with the same VC and certificate counts as its
// base-type twin, the two are certified equivalent, and a borrow type outside a parameter fails closed.
// !caps: (!io !try)
func xanStT18cBorrows() any {
	sb := "(def f ((v (&vec i64)) (m (&map str i64))) -> i64 (ensures (>= result 0)) (len v))"
	sp := "(def f ((v (vec i64)) (m (map str i64))) -> i64 (ensures (>= result 0)) (len v))"
	rb := xanVerifySource(sb)
	rp := xanVerifySource(sp)
	eq := xanVerifyOptEquiv(sb, sp)
	rf := xanVerifySource("(struct S (a (&vec i64)))\n(def g ((s S)) -> i64 1)")
	rl := xanVerifySource("(def h ((v (list (&vec i64)))) -> i64 1)")
	ok := alAnd(
		alHead(rb),
		func() any {
			return alAnd(
				alHead(rp),
				func() any {
					return alAnd(
						alEqual(alAt(alTail(rb), 3), alAt(alTail(rp), 3)),
						func() any {
							return alAnd(
								alEqual(alAt(alTail(rb), 4), alAt(alTail(rp), 4)),
								func() any {
									return alAnd(alHead(eq), func() any { return ((alHead(rf) == nil) && (alHead(rl) == nil)) })
								},
							)
						},
					)
				},
			)
		},
	)
	return xanStReport(
		"t18c-borrows",
		ok,
		func() any {
			if (!alTruthy(alHead(rb))) {
				return alCat("borrow positive failed: ", alStr(alTail(rb)))
			} else if (!alTruthy(alHead(rp))) {
				return alCat("base twin failed: ", alStr(alTail(rp)))
			} else if (!alTruthy(alHead(eq))) {
				return alCat("borrow erasure not certified equivalent: ", alStr(alTail(eq)))
			} else if alTruthy(alHead(rf)) {
				return "a borrow struct field was accepted"
			} else if alTruthy(alHead(rl)) {
				return "a nested borrow type was accepted"
			} else if (!alTruthy(ok)) {
				return "VC or certificate counts differ from the base-type twin"
			} else {
				return alCat("vcs=", alStr(alAt(alTail(rb), 3)), " kernel_certs=", alStr(alAt(alTail(rb), 4)), " equiv=1/1 rejected=2/2")
			}
		}(),
	)
}

