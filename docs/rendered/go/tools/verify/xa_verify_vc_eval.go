// [Alien pure view (go) | 140 fns, 0 structs | 0 effectful]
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
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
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

// Evaluate all expressions in a (decreases ...) tuple into non-negative integer measure term IDs.
func xanVcEvalMeasures(decs any, env any, st any, genv any, acc any) any {
	if (decs == nil) {
		return alCons(true, alCons(reverse(acc), st))
	} else {
		return xanLetOk(
			(r(xanVcEvalMeasureExpr(alHead(decs), env, st, genv)))(),
			xanVcEvalMeasures(alTail(decs), env, alTail(r), genv, alCons(alHead(r), acc)),
		)
	}
}

// Build lexicographic strict decrease negated states:
// Must prove: all cur_j >= 0, all arg_j >= 0, AND (arg_0 < cur_0 \/ (arg_0 = cur_0 /\ arg_1 < cur_1) \/ ...)
func xanVcProveAllNonneg(ids any, st any, desc any) any {
	if (ids == nil) {
		return alCons(true, st)
	} else {
		return xanLetOk(
			(r(xanVcProveLe(st, xanLinVarC(alHead(ids), -1), alCat(desc, " >= 0"))))(),
			xanVcProveAllNonneg(alTail(ids), r, desc),
		)
	}
}

// V-06: the compiled `decreases` check traps unless every int measure is >= 0 on entry, so prove that under the
// requires for recursive and non-recursive functions alike (list/vector lengths and ADT sizes are never negative).
func xanVcProveEntryMeasures(decs any, env any, st any, genv any, nm any) any {
	if (decs == nil) {
		return alCons(true, st)
	} else {
		return xanLetOk(
			(er(xanVcEval(alHead(decs), env, st, genv, nil)))(),
			func() any {
				if (!(xanProperListLen(er) == 1)) {
					return alCons(nil, "decreases measure must be deterministic (single branch)")
				} else {
					b := alHead(er)
					id := alAt(b, 0)
					k := alAt(b, 1)
					s1 := alAt(b, 2)
					if alTruthy(xanIntKP(k)) {
						return xanLetOk(
							(s2(xanVcProveLe(s1, xanLinVarC(id, -1), alCat("decreases measure >= 0 on entry to ", alStr(nm)))))(),
							xanVcProveEntryMeasures(alTail(decs), env, s2, genv, nm),
						)
					} else {
						return xanVcProveEntryMeasures(alTail(decs), env, s1, genv, nm)
					}
				}
			}(),
		)
	}
}

// Preserve updated VC and certificate counters from a sub-proof without leaking temporary path hypotheses.
func xanStWithCounts(st any, nVc any, nCert any) any {
	return []any{
		alAt(st, 0),
		alAt(st, 1),
		alAt(st, 2),
		alAt(st, 3),
		alAt(st, 4),
		alAt(st, 5),
		nVc,
		nCert,
		xanStEvs(st),
		xanStMode(st),
	}
}

// Lex decrease check: cur-ids and arg-ids (non-empty same length).
// To prove (a0 < c0 \/ (a0 = c0 /\ rest)):
// Refute (a0 > c0) AND refute (a0 = c0 /\ ~rest), NEVER leaking temporary a0 = c0 into returned state!
func xanVcProveLexDec(curIds any, argIds any, st any) any {
	if (curIds == nil) {
		return alCons(nil, "Verification failed: decreases measure did not strictly decrease")
	} else {
		c0 := alHead(curIds)
		a0 := alHead(argIds)
		return xanLetOk(
			(st1(xanVcProveLe(st, xanLinDiff(a0, c0), "decreases measure <= previous")))(),
			func() any {
				stEq := xanStAddEqInt(st1, xanLinDiff(a0, c0))
				if (alTail(curIds) == nil) {
					dr := xanStCheckDead(stEq)
					if alEq(alHead(dr), alSym("dead")) {
						return alCons(true, xanStBumpVc(st1, 1, 1))
					} else if alEq(alHead(dr), alSym("kernel-err")) {
						return alCons(nil, alTail(dr))
					} else {
						return alCons(nil, "Verification failed: decreases measure not strictly smaller")
					}
				} else {
					return xanLetOk(
						(r2(xanVcProveLexDec(alTail(curIds), alTail(argIds), stEq)))(),
						alCons(true, xanStWithCounts(st1, alAt(r2, 6), alAt(r2, 7))),
					)
				}
			}(),
		)
	}
}

// Collect entry and recursive-call sizeof term IDs for all ADT parameters in fixed parameter order.
func xanVcCollectAdtSizes(adtPs any, argIds any, st any, cAcc any, aAcc any) any {
	if (adtPs == nil) {
		return []any{reverse(cAcc), reverse(aAcc), st}
	} else {
		p := alHead(adtPs)
		pidx := alHead(p)
		pvid := alTail(p)
		avid := nth(pidx, argIds)
		sr1 := xanStSizeof(st, pvid)
		sr2 := xanStSizeof(alTail(sr1), avid)
		return xanVcCollectAdtSizes(
			alTail(adtPs),
			argIds,
			alTail(sr2),
			alCons(alHead(sr1), cAcc),
			alCons(alHead(sr2), aAcc),
		)
	}
}

// Structural ADT termination: FIXED global lexicographic order over (sizeof(adt_0), ..., sizeof(adt_{k-1})).
// Every sizeof(t) >= 1 >= 0, so lex order over Nat^k is strictly well-founded across all call sites!
func xanVcProveAdtDec(adtPs any, argIds any, st any) any {
	if (adtPs == nil) {
		return alCons(nil, "Verification failed: recursive call requires (decreases ...) or ADT structural param")
	} else {
		sv := xanVcCollectAdtSizes(adtPs, argIds, st, nil, nil)
		cids := alAt(sv, 0)
		aids := alAt(sv, 1)
		st1 := alAt(sv, 2)
		return xanVcProveLexDec(cids, aids, st1)
	}
}

// Return true if any type expression in a list mentions a symbol from tps.
func xanTypeListHasTparamP(xs any, tps any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(xanTypeHasTparamP(alHead(xs), tps)) {
		return true
	} else {
		return xanTypeListHasTparamP(alTail(xs), tps)
	}
}

// Return true if a type expression mentions any function type parameter from tps (recursively).
func xanTypeHasTparamP(ty any, tps any) any {
	if (tps == nil) {
		return nil
	} else if symbolp(ty) {
		return (!(member(ty, tps) == nil))
	} else if (pairp(ty) && alTruthy(xanProperListP(ty)) && symbolp(alHead(ty))) {
		hd := alHead(ty)
		s := stringDowncase(alStr(alHead(ty)))
		if (alEq(hd, alSym("__xan_nom")) || alEqual(s, "struct")) {
			return nil
		} else if (alEqual(s, "fn") &&
			((xanProperListLen(ty) == 3) || (xanProperListLen(ty) == 4)) &&
			alTruthy(xanProperListP(alHead(alTail(ty))))) {
			return alOr(
				xanTypeListHasTparamP(alHead(alTail(ty)), tps),
				func() any {
					return xanTypeHasTparamP(nth(2, ty), tps)
				},
			)
		} else {
			return xanTypeListHasTparamP(alTail(ty), tps)
		}
	} else {
		return nil
	}
}

// Apply per-slot utd wrapping to a polymorphic (values ...) return kind for slots mentioning tps.
func xanMarkPolyRetList(rawTys any, instKs any, tps any, acc any) any {
	if ((rawTys == nil) || (instKs == nil)) {
		return reverse(acc)
	} else {
		return xanMarkPolyRetList(
			alTail(rawTys),
			alTail(instKs),
			tps,
			alCons(xanMarkPolyRetKind(alHead(rawTys), alHead(instKs), tps), acc),
		)
	}
}

// Return true if any semantic kind in a list contains an abstract (tparam . sym) kind.
func xanKindListHasTparamP(ks any) any {
	if (ks == nil) {
		return nil
	} else if alTruthy(xanKindHasTparamP(alHead(ks))) {
		return true
	} else {
		return xanKindListHasTparamP(alTail(ks))
	}
}

// Return true if a semantic kind contains an abstract (tparam . sym) kind.
func xanKindHasTparamP(k any) any {
	if (!pairp(k)) {
		return nil
	} else if alEq(alHead(k), alSym("tparam")) {
		return true
	} else if (alEq(alHead(k), alSym("utd")) ||
		alEq(alHead(k), alSym("list")) ||
		alEq(alHead(k), alSym("vec")) ||
		alEq(alHead(k), alSym("pvec")) ||
		alEq(alHead(k), alSym("opt")) ||
		alEq(alHead(k), alSym("pid"))) {
		return xanKindHasTparamP(alTail(k))
	} else if (alEq(alHead(k), alSym("tuple")) ||
		alEq(alHead(k), alSym("values")) ||
		alEq(alHead(k), alSym("union"))) {
		return xanKindListHasTparamP(alTail(k))
	} else if (alEq(alHead(k), alSym("map")) || alEq(alHead(k), alSym("pair"))) {
		return alOr(
			xanKindHasTparamP(alHead(alTail(k))),
			func() any {
				return xanKindHasTparamP(alTail(alTail(k)))
			},
		)
	} else if alEq(alHead(k), alSym("fn")) {
		return alOr(
			xanKindListHasTparamP(alHead(alTail(k))),
			func() any {
				return xanKindHasTparamP(alTail(alTail(k)))
			},
		)
	} else if alEq(alHead(k), alSym("fn-eff")) {
		return alOr(
			xanKindListHasTparamP(alHead(alTail(alTail(k)))),
			func() any {
				return xanKindHasTparamP(alTail(alTail(alTail(k))))
			},
		)
	} else if (alEq(alHead(k), alSym("struct")) || alEq(alHead(k), alSym("data"))) {
		return xanKindListHasTparamP(alTail(alTail(k)))
	} else {
		return nil
	}
}

// Mark instantiated return kinds (and individual (values ...) slots) mentioning unguarded type parameters as utd (C6).
func xanMarkPolyRetKind(rawRt any, instK any, tps any) any {
	if (tps == nil) {
		return instK
	} else if (alTruthy(xanValuesKindP(instK)) &&
		pairp(rawRt) &&
		symbolp(alHead(rawRt)) &&
		alEqual(stringDowncase(alStr(alHead(rawRt))), "values")) {
		return alCons(alSym("values"), xanMarkPolyRetList(alTail(rawRt), alTail(instK), tps, nil))
	} else if (alTruthy(xanTypeHasTparamP(rawRt, tps)) && (!alTruthy(xanKindHasTparamP(instK)))) {
		return xanUtdKind(instK)
	} else {
		return instK
	}
}

// Bind callee params to argument ids/kinds: a guarded scalar/non-bool/non-opt/non-tuple param (gs flag) binds an
// unvalidated argument with the formal kind; polymorphic, bool, (? T), and tuple params keep their actual kind.
func xanVcBindCallEnv(pnames any, aids any, aks any, pks any, gs any, env any) any {
	if (pnames == nil) {
		return env
	} else {
		ak := alHead(aks)
		pk := alHead(pks)
		bk := func() any {
			if (alTruthy(xanUtdP(ak)) &&
				alTruthy(alHead(gs)) &&
				(!(pk == nil)) &&
				(!alTruthy(xanBoolOrOptBoolP(pk))) &&
				(!alTruthy(xanOptKindP(pk))) &&
				(!alTruthy(xanUnionKindP(pk))) &&
				(!alTruthy(xanTupleKindP(pk)))) {
				return pk
			} else {
				return ak
			}
		}()
		return xanVcBindCallEnv(
			alTail(pnames),
			alTail(aids),
			alTail(aks),
			alTail(pks),
			alTail(gs),
			alPut(env, alHead(pnames), alCons(alHead(aids), bk)),
		)
	}
}

// Per-parameter validation flags of a signature (xan-vc-bind-call-env, xan-vc-guard-int-args): a parameter mentioning a
// function type parameter is never trusted as its formal kind, since its guard checks only the outer shape.
func xanSigParamGuards(sig any) any {
	tps := alAt(sig, 8)
	ptys := alAt(sig, 9)
	if (tps == nil) {
		return xanRepeatKind(xanProperListLen(alAt(sig, 0)), true, nil)
	} else {
		return xanListMap(
			func(pt any) any {
				return (!(alTruthy(xanTypeHasTparamP(pt, tps))))
			},
			ptys,
		)
	}
}

// Per-parameter runtime-guard flags of a signature for xan-vc-contract-guard-check: the compiler emits an entry guard for
// every parameter whose declared type has a checked code (xan-field-type-guarded-p mirrors xa-norm-type-in), so a
// polymorphic `(list a)`, `(vec a)`, `(G a)`, `(tuple a i64)`, `(map k v)`, `(pair a b)` or `(fn (a) b)` parameter is
// guarded too; only a bare type parameter, `any`, `bool` and their `(? T)` forms are not.
func xanSigParamGuardedP(sig any) any {
	tps := alAt(sig, 8)
	ptys := alAt(sig, 9)
	if (tps == nil) {
		return xanRepeatKind(xanProperListLen(alAt(sig, 0)), true, nil)
	} else {
		return xanListMap(
			func(pt any) any {
				return xanFieldTypeGuardedP(pt, tps)
			},
			ptys,
		)
	}
}

// Does a signature's return type mention any function type parameter (unguarded polymorphic return, C6)?
func xanSigRetBareTparamP(sig any) any {
	return xanTypeHasTparamP(alAt(sig, 10), alAt(sig, 8))
}

// Trap-event kind of a runtime return/field guard check: fix61 for i64, else the guarded kind's printed form.
func xanEvGuardKind(k any) any {
	if alEq(k, alSym("int")) {
		return alSym("fix")
	} else if alEq(k, alSym("exint")) {
		return alSym("int")
	} else {
		return alCons(alSym("ret"), formatSexp(k))
	}
}

// Apply an inlined callee's runtime return guard to its result branches: an unvalidated result of a guarded concrete
// non-values/non-bool/non-opt/non-tuple kind is validated by the return guard (a trap event); unguarded, values, bool,
// (? T) and tuple results, and every result inside a contract (mode 'off, where no guard runs), stay utd.
func xanVcGuardRetBrs(brs any, retK any, guarded any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		k := alAt(b, 1)
		effRet := xanUnwrapSingleVal(retK)
		if (alTruthy(guarded) &&
			(!alTruthy(xanValuesKindP(retK))) &&
			alTruthy(xanUtdP(k)) &&
			(!(alEq(xanStMode(alAt(b, 2)), alSym("off")))) &&
			(!alTruthy(xanBoolOrOptBoolP(effRet))) &&
			(!alTruthy(xanOptKindP(effRet))) &&
			(!alTruthy(xanUnionKindP(effRet))) &&
			(!alTruthy(xanTupleKindP(effRet))) &&
			alTruthy(xanKindCompatP(alTail(k), effRet))) {
			return xanLetOk(
				(se(xanStEvent(alAt(b, 2), xanEvGuardKind(effRet), []any{alAt(b, 0)})))(),
				xanVcGuardRetBrs(
					alTail(brs),
					retK,
					guarded,
					alCons([]any{
						alAt(b, 0),
						effRet,
						func() any { if alEq(effRet, alSym("int")) { return xanStAssumeRange(se, alAt(b, 0), xanFxMin(), xanFxMax()) }; return se }(),
					}, acc),
				),
			)
		} else {
			return xanVcGuardRetBrs(alTail(brs), retK, guarded, alCons(b, acc))
		}
	}
}

// Verify call argument count and kind compatibility against a function or constructor signature; the callee's
// or constructor's runtime guard re-validates an unvalidated (utd) argument's top-level shape.
func xanVcCheckArgKinds(aks any, pkinds any, fnNm any) any {
	if ((aks == nil) && (pkinds == nil)) {
		return alCons(true, nil)
	} else if ((aks == nil) || (pkinds == nil)) {
		return xanErrCat("Arity mismatch in call to ", alStr(fnNm))
	} else if (!(alTruthy(xanKindGuardCompatP(alHead(aks), alHead(pkinds), true)))) {
		return alCons(nil, alCat("Type mismatch in call to ", alStr(fnNm), ": expected ", alStr(alHead(pkinds)), ", got ", alStr(alHead(aks))))
	} else {
		return xanVcCheckArgKinds(alTail(aks), alTail(pkinds), fnNm)
	}
}

// Constant vector literals #(...) / (__xa_vec_lit ...) have kind 'vec and exact length n.
// Elements can be heterogeneous quoted datums, so do NOT assert element types.
func xanVcEvalVecLit(st any, n any) any {
	ar := xanStAllocFresh(st, []any{alSym("var"), "__vec_lit", alSym("vec")})
	return alCons(true, []any{[]any{alHead(ar), alSym("vec"), xanStAssumeVlen(alTail(ar), alHead(ar), n)}})
}

// Evaluate one quoted datum inside a vector literal against an expected tuple slot kind.
func xanVcEvalVecLitDatum(el any, ek any, st any) any {
	if numberp(el) {
		cr := xanStIntConst(st, el)
		id := alHead(cr)
		s1 := alTail(cr)
		if (!(alTruthy(xanKindCompatP(alSym("int"), ek)))) {
			return alCons(nil, alCat("Tuple literal element type mismatch: expected ", alStr(ek), ", got int"))
		} else {
			return xanLetOk(
				(s2(func() any { if (alEq(ek, alSym("int")) || alTruthy(xanKindOptOrUnionHasIntP(ek))) { return xanVcProveRange(s1, id, xanFxMin(), xanFxMax(), "tuple literal i64 element fix61") }; return alCons(true, s1) }()))(),
				alCons(true, alCons(id, s2)),
			)
		}
	} else if stringp(el) {
		if (!(alTruthy(xanKindCompatP(alSym("str"), ek)))) {
			return alCons(nil, alCat("Tuple literal element type mismatch: expected ", alStr(ek), ", got str"))
		} else {
			ar := xanStLit(st, el, alSym("str"))
			lr := xanStVlen(alTail(ar), alHead(ar))
			s2 := xanStAddEqInt(alTail(lr), xanLinAdd(xanLinVar(alHead(lr)), xanLinConst((0 - alLen(el)))))
			return alCons(true, alCons(alHead(ar), s2))
		}
	} else if alEq(el, true) {
		if (!(alTruthy(xanKindCompatP(alSym("bool"), ek)))) {
			return alCons(nil, alCat("Tuple literal element type mismatch: expected ", alStr(ek), ", got bool"))
		} else {
			return alCons(true, alCons(xanStTrueId(), st))
		}
	} else if (el == nil) {
		if alTruthy(xanListKindP(ek)) {
			ar := xanStLit(st, nil, ek)
			lr := xanStVlen(alTail(ar), alHead(ar))
			s2 := xanStAddEqInt(alTail(lr), xanLinVar(alHead(lr)))
			return alCons(true, alCons(alHead(ar), s2))
		} else if alTruthy(xanOptKindP(ek)) {
			ar := xanStLit(st, nil, ek)
			return alCons(true, alCons(alHead(ar), alTail(ar)))
		} else if alEq(ek, alSym("bool")) {
			return alCons(true, alCons(xanStFalseId(), st))
		} else {
			return alCons(nil, alCat("Tuple literal element type mismatch: expected ", alStr(ek), ", got nil"))
		}
	} else if symbolp(el) {
		if (!(alTruthy(xanKindCompatP(alSym("sym"), ek)))) {
			return alCons(nil, alCat("Tuple literal element type mismatch: expected ", alStr(ek), ", got sym"))
		} else {
			ar := xanStLit(st, el, alSym("sym"))
			return alCons(true, alCons(alHead(ar), alTail(ar)))
		}
	} else if vecp(el) {
		return xanLetOk(
			(brs(xanVcEvalVecLitTyped(st, xanVecToList(el), ek)))(),
			func() any {
				b := alHead(brs)
				if (!(alTruthy(xanKindCompatP(alAt(b, 1), ek)))) {
					return alCons(nil, alCat("Tuple literal nested vector mismatch: expected ", alStr(ek), ", got ", alStr(alAt(b, 1))))
				} else {
					return alCons(true, alCons(alAt(b, 0), alAt(b, 2)))
				}
			}(),
		)
	} else {
		return alCons(nil, "Unsupported datum in tuple vector literal")
	}
}

// Check all quoted elements of a vector literal against expected tuple element kinds.
func xanVcEvalTupleLitElems(els any, eks any, st any, acc any) any {
	if ((els == nil) && (eks == nil)) {
		return alCons(true, alCons(reverse(acc), st))
	} else if ((els == nil) || (eks == nil)) {
		return alCons(nil, "Tuple literal arity mismatch")
	} else {
		return xanLetOk(
			(r(xanVcEvalVecLitDatum(alHead(els), alHead(eks), st)))(),
			xanVcEvalTupleLitElems(alTail(els), alTail(eks), alTail(r), alCons(alHead(r), acc)),
		)
	}
}

// Evaluate a vector literal against an optional expected tuple kind, verifying arity and per-slot types.
func xanVcEvalVecLitTyped(st any, els any, expK any) any {
	tupK := func() any {
		if alTruthy(xanTupleKindP(expK)) {
			return expK
		} else if (alTruthy(xanOptKindP(expK)) && alTruthy(xanTupleKindP(alTail(expK)))) {
			return alTail(expK)
		} else {
			return nil
		}
	}()
	if (tupK == nil) {
		return xanVcEvalVecLit(st, xanProperListLen(els))
	} else {
		eks := alTail(tupK)
		m := xanProperListLen(eks)
		n := xanProperListLen(els)
		if (!(n == m)) {
			return alCons(nil, alCat("Tuple literal arity mismatch: expected ", alStr(m), ", got ", alStr(n)))
		} else {
			return xanLetOk(
				(er(xanVcEvalTupleLitElems(els, eks, st, nil)))(),
				func() any {
					ids := alHead(er)
					s1 := alTail(er)
					ar := xanStApp(s1, "tuple", alSym("tuple"), ids, tupK)
					tid := alHead(ar)
					s2 := xanStAssumeTupleLen(alTail(ar), tid, tupK)
					return alCons(true, []any{[]any{tid, tupK, s2}})
				}(),
			)
		}
	}
}

// Verify every element kind in a (vec ...) construction fits an expected homogeneous element kind and fix61 bounds.
func xanVcCheckVecHomogElems(aids any, aks any, ek any, st any) any {
	if (aids == nil) {
		return alCons(true, st)
	} else {
		aid := alHead(aids)
		ak := alHead(aks)
		if (!(alTruthy(xanKindGuardCompatP(ak, ek, true)))) {
			return alCons(nil, alCat("vec element type mismatch: expected ", alStr(ek), ", got ", alStr(ak)))
		} else {
			return xanLetOk(
				(s1(func() any { if (alEq(ak, alSym("int")) && (alEq(ek, alSym("int")) || alTruthy(xanKindOptOrUnionHasIntP(ek)))) { return xanVcProveRange(st, aid, xanFxMin(), xanFxMax(), "vec i64 element fix61") }; return alCons(true, st) }()))(),
				xanVcCheckVecHomogElems(alTail(aids), alTail(aks), ek, s1),
			)
		}
	}
}

// Check whether any kind in a list is unvalidated (utd) or invalid for an inferred tuple slot.
func xanVcInferTupleKinds(aks any, hasUtd any, acc any) any {
	if (aks == nil) {
		return alCons(true, alCons(reverse(acc), hasUtd))
	} else {
		ak := alHead(aks)
		if (alTruthy(xanKindHasAnyP(ak)) || alTruthy(xanValuesKindP(ak))) {
			return alCons(nil, "vec element has unmodeled/multi-value kind")
		} else {
			return xanVcInferTupleKinds(
				alTail(aks),
				alOr(hasUtd, func() any { return xanUtdP(ak) }),
				alCons(xanStripUtd(ak), acc),
			)
		}
	}
}

// Prove fix61 bounds on every validated int slot of a constructed tuple.
func xanVcProveTupleSlotRanges(aids any, aks any, eks any, st any) any {
	if (aids == nil) {
		return alCons(true, st)
	} else {
		aid := alHead(aids)
		ak := alHead(aks)
		ek := alHead(eks)
		return xanLetOk(
			(s1(func() any { if (alEq(ak, alSym("int")) && (alEq(ek, alSym("int")) || alTruthy(xanKindOptOrUnionHasIntP(ek)))) { return xanVcProveRange(st, aid, xanFxMin(), xanFxMax(), "tuple i64 element fix61") }; return alCons(true, st) }()))(),
			xanVcProveTupleSlotRanges(alTail(aids), alTail(aks), alTail(eks), s1),
		)
	}
}

// Return true if any semantic kind in a list is unvalidated (utd).
func xanAnyUtdP(ks any) any {
	if (ks == nil) {
		return nil
	} else if alTruthy(xanUtdP(alHead(ks))) {
		return true
	} else {
		return xanAnyUtdP(alTail(ks))
	}
}

// Build symbolic tuple or vector terms across all branches of a (vec e1 ... eN) call.
func xanVcEvalVecCtorBrs(brs any, mode any, targetK any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		aids := alAt(b, 0)
		aks := alAt(b, 1)
		st := alAt(b, 2)
		n := xanProperListLen(aids)
		if alEq(mode, alSym("tuple")) {
			eks := alTail(targetK)
			return xanLetOk(
				(_tc(xanVcCheckArgKinds(aks, eks, alSym("tuple"))))(s1(xanVcProveTupleSlotRanges(aids, aks, eks, st))),
				func() any {
					ar := xanStApp(xanT12AddUtdFacts(s1, aids, aks), "tuple", alSym("tuple"), aids, targetK)
					tid := alHead(ar)
					s2 := xanStAssumeTupleLen(alTail(ar), tid, targetK)
					rk := func() any { if alTruthy(xanAnyUtdP(aks)) { return xanUtdKind(targetK) }; return targetK }()
					return xanVcEvalVecCtorBrs(alTail(brs), mode, targetK, alCons([]any{tid, rk, s2}, acc))
				}(),
			)
		} else if alEq(mode, alSym("pvec-typed")) {
			ek := alTail(targetK)
			return xanLetOk(
				(s1(xanVcCheckVecHomogElems(aids, aks, ek, st)))(),
				func() any {
					ar := xanStApp(xanT12AddUtdFacts(s1, aids, aks), "vec", alSym("vec"), aids, targetK)
					return xanVcEvalVecCtorBrs(
						alTail(brs),
						mode,
						targetK,
						alCons([]any{alHead(ar), targetK, xanStAssumeVlen(alTail(ar), alHead(ar), n)}, acc),
					)
				}(),
			)
		} else if alEq(mode, alSym("raw-vec")) {
			ar := xanStAllocFresh(st, []any{alSym("var"), "__vec", alSym("vec")})
			return xanVcEvalVecCtorBrs(
				alTail(brs),
				mode,
				targetK,
				alCons([]any{alHead(ar), alSym("vec"), xanStAssumeVlen(alTail(ar), alHead(ar), n)}, acc),
			)
		} else {
			return xanLetOk(
				(ir(xanVcInferTupleKinds(aks, nil, nil)))(),
				func() any {
					eks := alHead(ir)
					hasUtd := alTail(ir)
					tupK := alCons(alSym("tuple"), eks)
					return xanLetOk(
						(s1(xanVcProveTupleSlotRanges(aids, aks, eks, st)))(),
						func() any {
							ar := xanStApp(xanT12AddUtdFacts(s1, aids, aks), "tuple", alSym("tuple"), aids, tupK)
							tid := alHead(ar)
							s2 := xanStAssumeTupleLen(alTail(ar), tid, tupK)
							rk := func() any { if alTruthy(hasUtd) { return xanUtdKind(tupK) }; return tupK }()
							return xanVcEvalVecCtorBrs(alTail(brs), mode, targetK, alCons([]any{tid, rk, s2}, acc))
						}(),
					)
				}(),
			)
		}
	}
}

// Symbolically evaluate (vec e1 ... eN), validating tuple arity/slots when expected or inferring a tuple/vec kind.
func xanVcEvalVecCtor(args any, env any, st any, genv any, expK any) any {
	alen := xanProperListLen(args)
	innerEk := func() any { if alTruthy(xanOptKindP(expK)) { return alTail(expK) }; return expK }()
	if alTruthy(xanTupleKindP(innerEk)) {
		m := xanProperListLen(alTail(innerEk))
		if (!(alen == m)) {
			return alCons(nil, alCat("Tuple arity mismatch: expected ", alStr(m), " elements, got ", alStr(alen)))
		} else {
			return xanLetOk(
				(ar(xanVcEvalArgsTyped(args, alTail(innerEk), env, st, genv)))(),
				xanVcEvalVecCtorBrs(ar, alSym("tuple"), innerEk, nil),
			)
		}
	} else if (pairp(innerEk) && alEq(alHead(innerEk), alSym("vec"))) {
		if alTruthy(xanT18RefContainerKindP(innerEk)) {
			return xanT18EvalVecCtorRef(args, env, st, genv, innerEk)
		} else {
			return xanLetOk(
				(ar(xanVcEvalArgsTyped(args, xanRepeatKind(alen, alTail(innerEk), nil), env, st, genv)))(),
				xanVcEvalVecCtorBrs(ar, alSym("pvec-typed"), innerEk, nil),
			)
		}
	} else if (alEq(innerEk, alSym("vec")) || (alen == 0)) {
		return xanLetOk(
			(ar(xanVcEvalArgs(args, env, st, genv)))(),
			xanVcEvalVecCtorBrs(ar, alSym("raw-vec"), alSym("vec"), nil),
		)
	} else {
		return xanLetOk(
			(ar(xanVcEvalArgs(args, env, st, genv)))(),
			xanVcEvalVecCtorBrs(ar, alSym("infer"), nil, nil),
		)
	}
}

// Peel any synthetic narrowing wrapper (opt-unwrap / union-narrow) to obtain the underlying symbolic root term ID.
func xanVcNarrowRootVid(vid any, terms any) any {
	if (!(alHas(terms, vid))) {
		return vid
	} else {
		d := alGet(terms, vid)
		if (alEq(alAt(d, 0), alSym("app")) &&
			(alEq(alAt(d, 1), alSym("opt-unwrap")) ||
				(pairp(alAt(d, 1)) && alEq(alHead(alAt(d, 1)), alSym("union-narrow")))) &&
			pairp(alAt(d, 2))) {
			return alHead(alAt(d, 2))
		} else {
			return vid
		}
	}
}

// Narrow a union or nullable (? T) variable binding under predicate op with branch polarity across (env . state) pairs.
func xanVcNarrowVarPredInEsts(sym any, op any, polarity any, ests any, acc any) any {
	if (ests == nil) {
		return reverse(acc)
	} else {
		es := alHead(ests)
		env1 := alHead(es)
		st1 := alTail(es)
		if (!(alHas(env1, sym))) {
			return xanVcNarrowVarPredInEsts(sym, op, polarity, alTail(ests), alCons(es, acc))
		} else {
			bk := alGet(env1, sym)
			vid := alHead(bk)
			k := alTail(bk)
			wasUtd := xanUtdP(k)
			baseK := xanStripUtd(k)
			if (!(alTruthy(xanOptKindP(baseK)) || alTruthy(xanUnionKindP(baseK)))) {
				return xanVcNarrowVarPredInEsts(sym, op, polarity, alTail(ests), alCons(es, acc))
			} else {
				newK := xanNarrowKindByPred(op, polarity, baseK)
				if ((newK == nil) || alEqual(newK, baseK)) {
					return xanVcNarrowVarPredInEsts(sym, op, polarity, alTail(ests), alCons(es, acc))
				} else {
					effUtd := alOr(wasUtd, func() any { return xanBoolOrOptBoolP(newK) })
					nk := func() any { if alTruthy(effUtd) { return xanUtdKind(newK) }; return newK }()
					rootVid := xanVcNarrowRootVid(vid, alAt(st1, 1))
					uidPair := func() any {
						if alEq(newK, alSym("null")) {
							return alCons(vid, st1)
						} else {
							return xanStApp(
								st1,
								alCat("union-narrow:", alStr(newK)),
								alCons(alSym("union-narrow"), newK),
								[]any{rootVid},
								newK,
							)
						}
					}()
					uid := alHead(uidPair)
					s2 := alTail(uidPair)
					s3 := func() any {
						if ((!alTruthy(effUtd)) && alEq(newK, alSym("int"))) {
							return xanStAssumeRange(s2, uid, xanFxMin(), xanFxMax())
						} else if ((!alTruthy(effUtd)) && alTruthy(xanTupleKindP(newK))) {
							return xanStAssumeTupleLen(s2, uid, newK)
						} else if ((!alTruthy(effUtd)) &&
							alTruthy(xanListKindP(newK)) &&
							((alEq(op, alSym("pairp")) && alTruthy(polarity)) ||
								(alEq(op, alSym("null")) && (!alTruthy(polarity))))) {
							lr := xanStVlen(s2, uid)
							return xanStAddLe(alTail(lr), xanLinAdd(xanLinVarC(alHead(lr), -1), xanLinConst(1)))
						} else if ((!alTruthy(effUtd)) &&
							alTruthy(xanListKindP(newK)) &&
							alEq(op, alSym("null")) &&
							alTruthy(polarity)) {
							lr := xanStVlen(s2, uid)
							return xanStAddEqInt(alTail(lr), xanLinVar(alHead(lr)))
						} else {
							return s2
						}
					}()
					return xanVcNarrowVarPredInEsts(
						sym,
						op,
						polarity,
						alTail(ests),
						alCons(alCons(alPut(env1, sym, alCons(uid, nk)), s3), acc),
					)
				}
			}
		}
	}
}

// Narrow one `(env . state)` pair under `(fixnump x)`. In the TRUE branch an `int`, `num` or
// untyped receiver becomes the bounded `i64` kind, carrying the tagged-fixnum range and (when the
// receiver was already an exact integer) an equality with the value it narrows. The FALSE branch is
// returned untouched: `(not (fixnump x))` proves nothing about a value that need not be an integer.
func xanVcNarrowFixnumInEsts(sym any, polarity any, ests any, acc any) any {
	if (ests == nil) {
		return reverse(acc)
	} else {
		es := alHead(ests)
		env1 := alHead(es)
		st1 := alTail(es)
		if ((!alTruthy(polarity)) || (!(alHas(env1, sym)))) {
			return xanVcNarrowFixnumInEsts(sym, polarity, alTail(ests), alCons(es, acc))
		} else {
			bk := alGet(env1, sym)
			vid := alHead(bk)
			k := alTail(bk)
			newK := xanFixnumpTrueKind(k)
			if (newK == nil) {
				return xanVcNarrowFixnumInEsts(sym, polarity, alTail(ests), alCons(es, acc))
			} else {
				rootVid := xanVcNarrowRootVid(vid, alAt(st1, 1))
				ur := xanStApp(st1, "fixnum-narrow", alCons(alSym("fixnum-narrow"), newK), []any{rootVid}, newK)
				uid := alHead(ur)
				s2 := xanStAssumeRange(alTail(ur), uid, xanFxMin(), xanFxMax())
				s3 := func() any { if alTruthy(xanFixnumpIntSrcP(k)) { return xanStAddEqInt(s2, xanLinAdd(xanLinVar(uid), xanLinVarC(vid, -1))) }; return s2 }()
				return xanVcNarrowFixnumInEsts(
					sym,
					polarity,
					alTail(ests),
					alCons(alCons(alPut(env1, sym, alCons(uid, newK)), s3), acc),
				)
			}
		}
	}
}

// Fold flow-sensitive narrowing over conjuncts of (and c1 c2 ...).
func xanVcNarrowNonnullAnd(cs any, ests any) any {
	if (cs == nil) {
		return ests
	} else {
		return xanVcNarrowNonnullAnd(alTail(cs), xanVcNarrowNonnullEsts(alHead(cs), true, ests))
	}
}

// Fold flow-sensitive narrowing over falsy disjuncts of (or c1 c2 ...).
func xanVcNarrowNonnullOrFalse(cs any, ests any) any {
	if (cs == nil) {
		return ests
	} else {
		return xanVcNarrowNonnullOrFalse(alTail(cs), xanVcNarrowNonnullEsts(alHead(cs), nil, ests))
	}
}

// Narrow union (or ...) and nullable (? T) variables in (env . state) pairs under discriminating predicates and boolean connectives.
func xanVcNarrowNonnullEsts(condE any, polarity any, ests any) any {
	if ((ests == nil) ||
		(!pairp(condE)) ||
		(!alTruthy(xanProperListP(condE))) ||
		(!symbolp(alHead(condE)))) {
		return ests
	} else {
		hd := alHead(condE)
		args := alTail(condE)
		n := xanProperListLen(args)
		env0 := alHead(alHead(ests))
		if (alEq(hd, alSym("not")) && (n == 1) && (!(alHas(env0, alSym("not"))))) {
			return xanVcNarrowNonnullEsts(alHead(args), (!alTruthy(polarity)), ests)
		} else if (alEq(hd, alSym("and")) && alTruthy(polarity) && (!(alHas(env0, alSym("and"))))) {
			return xanVcNarrowNonnullAnd(args, ests)
		} else if (alEq(hd, alSym("or")) && (!alTruthy(polarity)) && (!(alHas(env0, alSym("or"))))) {
			return xanVcNarrowNonnullOrFalse(args, ests)
		} else if (alTruthy(xanNarrowPredOpP(hd)) && (n == 1) && symbolp(alHead(args)) && (!(alHas(env0, hd)))) {
			if alEq(hd, alSym("fixnump")) {
				return xanVcNarrowFixnumInEsts(alHead(args), polarity, ests, nil)
			} else {
				return xanVcNarrowVarPredInEsts(alHead(args), hd, polarity, ests, nil)
			}
		} else if ((alEq(hd, alSym("eq")) || alEq(hd, alSym("equal"))) && (n == 2) && (!(alHas(env0, hd)))) {
			return xanT12NarrowSymEqEsts(alHead(args), alHead(alTail(args)), polarity, ests, nil)
		} else {
			return ests
		}
	}
}

// Return true if any kind in a list is a multi-value (values ...) kind (nested values are forbidden).
func xanVcHasValuesKindP(ks any) any {
	if (ks == nil) {
		return nil
	} else if alTruthy(xanValuesKindP(alHead(ks))) {
		return true
	} else {
		return xanVcHasValuesKindP(alTail(ks))
	}
}

// Ensure every branch produced by a 1-arg (values e) wrapper is a single value (never forwarding multi-value (values ...)).
func xanVcCheckSingleValueBrs(brs any) any {
	if (brs == nil) {
		return alCons(true, nil)
	} else if alTruthy(xanValuesKindP(alAt(alHead(brs), 1))) {
		return alCons(nil, "Nested multi-value (values ...) cannot be wrapped inside 1-arg (values ...)")
	} else {
		return xanVcCheckSingleValueBrs(alTail(brs))
	}
}

// Pack evaluated multi-arg (values e1 ... eN) branches into symbolic (app 'values aids (values k1 ... kN)) terms.
func xanVcEvalValuesBrs(brs any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		aids := alAt(b, 0)
		aks := alAt(b, 1)
		st := alAt(b, 2)
		if alTruthy(xanVcHasValuesKindP(aks)) {
			return alCons(nil, "Nested (values ...) is not allowed inside (values ...)")
		} else {
			vk := alCons(alSym("values"), aks)
			ar := xanStApp(st, "values", alSym("values"), aids, vk)
			return xanVcEvalValuesBrs(alTail(brs), alCons([]any{alHead(ar), vk, alTail(ar)}, acc))
		}
	}
}

// Resolve typed bind/mv-let binder specs into expected kinds (nil for bare binders), rejecting unique '!' and future.
func xanVcResolveBindSpecs(pspecs any, genv any, ctx any, acc any) any {
	if (pspecs == nil) {
		return alCons(true, reverse(acc))
	} else {
		sp := alHead(pspecs)
		if (!(alTruthy(alAt(sp, 1)))) {
			return xanVcResolveBindSpecs(alTail(pspecs), genv, ctx, alCons(nil, acc))
		} else {
			return xanLetOk(
				(rk(xanVcResolveLocalKind(alAt(sp, 2), genv, nil, alCat(ctx, " binder '", alStr(alAt(sp, 0)), "'"))))(),
				func() any { if alTruthy(xanTypeIsUniqueP(alHead(rk))) { return alCons(nil, alCat("Unique '!' type is forbidden in ", ctx, " binder '", alStr(alAt(sp, 0)), "'")) }; return xanVcResolveBindSpecs(alTail(pspecs), genv, ctx, alCons(alTail(rk), acc)) }(),
			)
		}
	}
}

// Return true if every entry in a binder-kind list carries an explicit resolved kind.
func xanVcAllNonnullP(xs any) any {
	if (xs == nil) {
		return true
	} else if (alHead(xs) == nil) {
		return nil
	} else {
		return xanVcAllNonnullP(alTail(xs))
	}
}

// Project opaque multi-value return slots into deterministic (val-slot i) symbolic terms, preserving utd/bool/opt-bool.
// Inside a contract (mode 'off) the producing call never runs, so no slot inherits the callee's verified fix61/tuple
// facts: each slot is an unvalidated term (an actual bind of the same call in a body hash-conses to that term and adds
// its facts there).
func xanVcProjectValSlots(vid any, slotKs any, idx any, st any, idsAcc any, ksAcc any) any {
	if (slotKs == nil) {
		return []any{reverse(idsAcc), reverse(ksAcc), st}
	} else {
		sk := alHead(slotKs)
		baseSk := xanStripUtd(sk)
		inContract := alEq(xanStMode(st), alSym("off"))
		bk := func() any {
			if alTruthy(xanUtdP(sk)) {
				return sk
			} else if alTruthy(inContract) {
				return xanUtdKind(baseSk)
			} else if alTruthy(xanBoolOrOptBoolP(sk)) {
				return xanUtdKind(sk)
			} else {
				return sk
			}
		}()
		ar := xanStApp(st, alCat("val-slot:", alStr(idx)), alCons(alSym("val-slot"), idx), []any{vid}, baseSk)
		sid := alHead(ar)
		s1 := alTail(ar)
		s2 := func() any {
			if alTruthy(inContract) {
				return s1
			} else if alEq(bk, alSym("int")) {
				return xanStAssumeRange(s1, sid, xanFxMin(), xanFxMax())
			} else if alTruthy(xanTupleKindP(bk)) {
				return xanStAssumeTupleLen(s1, sid, bk)
			} else {
				return s1
			}
		}()
		return xanVcProjectValSlots(
			vid,
			alTail(slotKs),
			alWrap((idx + 1)),
			s2,
			alCons(sid, idsAcc),
			alCons(bk, ksAcc),
		)
	}
}

// Bind extracted multi-value slot terms into env while checking explicit binder type annotations and fix61 bounds.
func xanVcBindOneSlotList(names any, bks any, slotIds any, slotKs any, env any, st any, ctx any) any {
	if ((names == nil) && (slotIds == nil)) {
		return alCons(true, alCons(env, st))
	} else if ((names == nil) || (slotIds == nil)) {
		return alCons(nil, alCat("Arity mismatch in ", ctx))
	} else {
		nm := alHead(names)
		bk := alHead(bks)
		sid := alHead(slotIds)
		sk := alHead(slotKs)
		if (bk == nil) {
			return xanVcBindOneSlotList(
				alTail(names),
				alTail(bks),
				alTail(slotIds),
				alTail(slotKs),
				alPut(env, nm, alCons(sid, sk)),
				st,
				ctx,
			)
		} else if (!(alTruthy(xanKindGuardCompatP(sk, bk, true)))) {
			return alCons(nil, alCat("Type mismatch in ", ctx, " for binder '", alStr(nm), "': expected ", alStr(bk), ", got ", alStr(sk)))
		} else {
			return xanLetOk(
				(s1(func() any { if (alEq(sk, alSym("int")) && (alEq(bk, alSym("int")) || alTruthy(xanKindOptOrUnionHasIntP(bk)))) { return xanVcProveRange(st, sid, xanFxMin(), xanFxMax(), alCat(ctx, " i64 binder fix61")) }; return alCons(true, st) }()))(),
				func() any {
					boundK := func() any {
						if (alEq(bk, alSym("exint")) || alEq(bk, alSym("num"))) {
							if alTruthy(xanUtdP(sk)) {
								return alCons(alSym("utd"), bk)
							} else {
								return bk
							}
						} else if alTruthy(xanUtdP(sk)) {
							return sk
						} else if (alTruthy(xanOptKindP(bk)) || alTruthy(xanUnionKindP(bk))) {
							return bk
						} else if alEq(bk, alSym("bool")) {
							if alEq(sk, alSym("null")) {
								return alSym("bool")
							} else {
								return sk
							}
						} else {
							return sk
						}
					}()
					return xanVcBindOneSlotList(
						alTail(names),
						alTail(bks),
						alTail(slotIds),
						alTail(slotKs),
						alPut(env, nm, alCons(sid, boundK)),
						s1,
						ctx,
					)
				}(),
			)
		}
	}
}

// Convert direct (values ...) producer arg branches into bound (env . state) pairs for bind/mv-let.
func xanVcBindFromArgBrs(names any, bks any, abrs any, env any, ctx any, acc any) any {
	if (abrs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(abrs)
		return xanLetOk(
			(es(xanVcBindOneSlotList(names, bks, alAt(b, 0), alAt(b, 1), env, alAt(b, 2), ctx)))(),
			xanVcBindFromArgBrs(names, bks, alTail(abrs), env, ctx, alCons(es, acc)),
		)
	}
}

// Convert general producer evaluation branches into bound (env . state) pairs for bind/mv-let.
func xanVcBindFromProdBrs(names any, bks any, pbrs any, env any, ctx any, acc any) any {
	if (pbrs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(pbrs)
		pid := alAt(b, 0)
		pk := alAt(b, 1)
		st := alAt(b, 2)
		pd := alGet(alAt(st, 1), pid)
		pv := func() any {
			if (alEq(alAt(pd, 0), alSym("app")) &&
				alEq(alAt(pd, 1), alSym("values")) &&
				alTruthy(xanValuesKindP(pk))) {
				return []any{alAt(pd, 2), alTail(pk), st}
			} else if alTruthy(xanValuesKindP(pk)) {
				return xanVcProjectValSlots(pid, alTail(pk), 0, st, nil, nil)
			} else {
				return []any{[]any{pid}, []any{pk}, st}
			}
		}()
		return xanLetOk(
			(es(xanVcBindOneSlotList(names, bks, alAt(pv, 0), alAt(pv, 1), env, alAt(pv, 2), ctx)))(),
			xanVcBindFromProdBrs(names, bks, alTail(pbrs), env, ctx, alCons(es, acc)),
		)
	}
}

// Symbolically evaluate (bind specs prod body...) and (mv-let specs prod body...) with full (values ...) propagation.
func xanVcEvalBind(hd any, args any, env any, st any, genv any, expK any) any {
	if (xanProperListLen(args) < 3) {
		return xanErrCat("Malformed ", alStr(hd))
	} else {
		ctx := alStr(hd)
		rawSpecs := nth(0, args)
		prod := nth(1, args)
		body := alTail(alTail(args))
		return xanLetOk(
			(bv(xanParseBindSpecs(rawSpecs, ctx)))(bks(xanVcResolveBindSpecs(alAt(bv, 1), genv, ctx, nil))),
			func() any {
				names := alAt(bv, 0)
				nb := xanProperListLen(names)
				if (pairp(prod) && alTruthy(xanProperListP(prod)) && alEq(alHead(prod), alSym("values"))) {
					if (!(xanProperListLen(alTail(prod)) == nb)) {
						return alCons(nil, alCat("Arity mismatch in ", ctx, ": expected ", alStr(nb), " value(s), got ", alStr(xanProperListLen(alTail(prod)))))
					} else {
						return xanLetOk(
							(abrs(xanVcEvalArgsTyped(alTail(prod), bks, env, st, genv)))(ests(xanVcBindFromArgBrs(names, bks, abrs, env, ctx, nil))),
							xanVcEvalOverEsts(body, ests, genv, expK, nil),
						)
					}
				} else {
					prodEk := func() any { if alTruthy(xanVcAllNonnullP(bks)) { return func() any { if (nb == 1) { return alHead(bks) }; return alCons(alSym("values"), bks) }() }; return nil }()
					return xanLetOk(
						(pbrs(xanVcEval(prod, env, st, genv, prodEk)))(ests(xanVcBindFromProdBrs(names, bks, pbrs, env, ctx, nil))),
						xanVcEvalOverEsts(body, ests, genv, expK, nil),
					)
				}
			}(),
		)
	}
}

// Resolve mixed bare/typed lambda parameter specs against optional expected fn parameter kinds, rejecting unique '!'.
// Returns `(cons t (cons fn-pkinds env-pkinds))`: unannotated params emit zero AOT entry guard, so `env-pkinds` binds them as unvalidated (`utd`).
func xanVcResolveLambdaParams(pspecs any, expPks any, genv any, fnAcc any, envAcc any) any {
	if (pspecs == nil) {
		return alCons(true, alCons(reverse(fnAcc), reverse(envAcc)))
	} else {
		sp := alHead(pspecs)
		epk := func() any { if pairp(expPks) { return alHead(expPks) }; return nil }()
		nextEpks := func() any { if pairp(expPks) { return alTail(expPks) }; return nil }()
		if alTruthy(alAt(sp, 1)) {
			return xanLetOk(
				(rk(
					xanVcResolveLocalKind(
						alAt(sp, 2),
						genv,
						nil,
						alCat("lambda parameter '", alStr(alAt(sp, 0)), "'"),
					),
				))(),
				func() any {
					if alTruthy(xanTypeIsUniqueP(alHead(rk))) {
						return alCons(nil, alCat("Unique '!' type is forbidden in lambda parameter '", alStr(alAt(sp, 0)), "'"))
					} else {
						return xanVcResolveLambdaParams(
							alTail(pspecs),
							nextEpks,
							genv,
							alCons(alTail(rk), fnAcc),
							alCons(alTail(rk), envAcc),
						)
					}
				}(),
			)
		} else {
			fk := func() any { if (epk == nil) { return alSym("any") }; return epk }()
			ek := func() any { if (epk == nil) { return alSym("any") }; return xanUtdKind(epk) }()
			return xanVcResolveLambdaParams(alTail(pspecs), nextEpks, genv, alCons(fk, fnAcc), alCons(ek, envAcc))
		}
	}
}

// Return per-parameter runtime-guard booleans for lambda specs (t only for explicitly annotated ((x T)) params).
func xanVcLambdaParamGuards(pspecs any, acc any) any {
	if (pspecs == nil) {
		return reverse(acc)
	} else {
		return xanVcLambdaParamGuards(alTail(pspecs), alCons((!(alAt(alHead(pspecs), 1) == nil)), acc))
	}
}

// Validate one exit branch against an expected return kind (handling 1-arg/multi-arg values, (? i64), utd, and fix61).
// `guarded-ret-p` is true only when AOT emits a runtime return guard (`def` non-`values` return or `lambda` with explicit
// `-> RetType`); without it an unvalidated (utd) result is rejected instead of being promoted.
// True when `body` is a synthesized erased bool-newtype identity helper `((__xan_nt_bool_id x))`.
// local
func xanVcBoolNtIdBodyP(body any) bool {
	return (pairp(body) &&
		(alTail(body) == nil) &&
		pairp(alHead(body)) &&
		alEq(alHead(alHead(body)), alSym("__xan_nt_bool_id")))
}

// Check return-value compatibility, runtime return-guard trap events, and fix61 bounds against `ret-k`.
func xanVcCheckRetValueEx(rid any, rk any, retK any, guardedRetP any, allowBoolId any, st any, nm any) any {
	effRet := xanUnwrapSingleVal(retK)
	effRk := xanUnwrapSingleVal(rk)
	if ((guardedRetP == nil) &&
		(alTruthy(xanUtdP(effRk)) ||
			(alTruthy(xanValuesKindP(effRk)) && alTruthy(xanAnyUtdP(alTail(effRk)))))) {
		return alCons(nil, alCat("Unvalidated value cannot be returned across unguarded return in ", nm, ": ", alStr(rk)))
	} else if (!(alTruthy(xanKindGuardCompatP(
		effRk,
		effRet,
		alAnd(allowBoolId, func() any { return xanBoolOrOptBoolP(effRet) }),
	)))) {
		return alCons(nil, alCat("Return type mismatch in ", nm, ": expected ", alStr(retK), ", got ", alStr(rk)))
	} else if (alTruthy(xanValuesKindP(effRet)) && alTruthy(xanValuesKindP(effRk))) {
		rd := alGet(alAt(st, 1), rid)
		if (alEq(alAt(rd, 0), alSym("app")) && alEq(alAt(rd, 1), alSym("values"))) {
			return xanVcCheckValuesRetRanges(alAt(rd, 2), alTail(effRk), alTail(effRet), guardedRetP, st, nm)
		} else if ((guardedRetP == nil) && alTruthy(xanAnyUtdP(alTail(effRk)))) {
			return alCons(nil, alCat("Unvalidated value cannot be returned in unguarded (values ...) in ", nm))
		} else if alTruthy(guardedRetP) {
			pv := xanVcProjectValSlots(rid, alTail(effRk), 0, st, nil, nil)
			return xanVcCheckValuesRetRanges(
				alAt(pv, 0),
				alAt(pv, 1),
				alTail(effRet),
				guardedRetP,
				alAt(pv, 2),
				nm,
			)
		} else {
			return alCons(true, st)
		}
	} else if alTruthy(xanKindOptOrUnionHasIntP(effRet)) {
		if alEq(effRk, alSym("int")) {
			return xanVcProveRange(
				st,
				rid,
				xanFxMin(),
				xanFxMax(),
				alCat("return ", alStr(effRet), " fix61 in ", nm),
			)
		} else if alTruthy(xanUtdP(effRk)) {
			return alCons(nil, alCat("Unvalidated value cannot be returned as ", alStr(effRet), " in ", nm))
		} else {
			return alCons(true, st)
		}
	} else if ((guardedRetP == nil) && alTruthy(xanUtdP(effRk)) && (!alTruthy(xanBoolOrOptBoolP(effRet)))) {
		return alCons(nil, alCat("Unvalidated value cannot be returned without runtime return guard in ", nm))
	} else if (!(alEq(effRet, alSym("int")))) {
		if (alTruthy(guardedRetP) && alTruthy(xanUtdP(effRk)) && (!alTruthy(xanBoolOrOptBoolP(effRet)))) {
			return xanStEvent(st, xanEvGuardKind(effRet), []any{rid})
		} else {
			return alCons(true, st)
		}
	} else if alTruthy(xanUtdP(effRk)) {
		if alTruthy(guardedRetP) {
			return xanLetOk(
				(se(xanStEvent(st, alSym("fix"), []any{rid})))(),
				alCons(true, xanStAssumeRange(se, rid, xanFxMin(), xanFxMax())),
			)
		} else {
			return alCons(nil, alCat("Unvalidated value cannot be returned across unguarded i64 return in ", nm))
		}
	} else {
		return xanVcProveRange(st, rid, xanFxMin(), xanFxMax(), alCat("return i64 fix61 in ", nm))
	}
}

// Wrapper preserving the 6-argument `xan-vc-check-ret-value` signature with `allow-bool-id = nil`.
func xanVcCheckRetValue(rid any, rk any, retK any, guardedRetP any, st any, nm any) any {
	return xanVcCheckRetValueEx(rid, rk, retK, guardedRetP, nil, st, nm)
}

// Verify all exit branches of a lambda body against an explicit or inferred return kind, utd soundness, and fix61 bounds.
func xanVcCheckLambdaBrs(brs any, retK any, hasRet any, infK any, vcAcc any, certAcc any) any {
	if (brs == nil) {
		if (infK == nil) {
			return alCons(nil, "Lambda body produced no reachable branches")
		} else {
			return alCons(true, []any{infK, vcAcc, certAcc})
		}
	} else {
		b := alHead(brs)
		rid := alAt(b, 0)
		rk := alAt(b, 1)
		st := alAt(b, 2)
		if (!(retK == nil)) {
			return xanLetOk(
				(stR(xanVcCheckRetValue(rid, rk, retK, hasRet, st, "lambda")))(),
				xanVcCheckLambdaBrs(
					alTail(brs),
					retK,
					hasRet,
					retK,
					alWrap((vcAcc + alAt(stR, 6))),
					alWrap((certAcc + alAt(stR, 7))),
				),
			)
		} else {
			effRk := xanUnwrapSingleVal(rk)
			if (alTruthy(xanUtdP(effRk)) ||
				(alTruthy(xanValuesKindP(effRk)) && alTruthy(xanAnyUtdP(alTail(effRk))))) {
				return alCons(nil, alCat("Unvalidated value cannot be returned from unannotated lambda: ", alStr(rk)))
			} else {
				nextK := func() any {
					if (infK == nil) {
						return effRk
					} else if alTruthy(xanKindCompatP(effRk, infK)) {
						return infK
					} else if alTruthy(xanKindCompatP(infK, effRk)) {
						return effRk
					} else {
						return nil
					}
				}()
				if ((nextK == nil) || alTruthy(xanKindHasAnyP(nextK))) {
					return alCons(nil, alCat("Lambda branches have incompatible or unmodeled return types: ", alStr(infK), " vs ", alStr(rk)))
				} else {
					return xanLetOk(
						(stR(xanVcCheckRetValue(rid, effRk, nextK, nil, st, "lambda")))(),
						xanVcCheckLambdaBrs(
							alTail(brs),
							nil,
							nil,
							nextK,
							alWrap((vcAcc + alAt(stR, 6))),
							alWrap((certAcc + alAt(stR, 7))),
						),
					)
				}
			}
		}
	}
}

// Symbolically verify (lambda params [-> RetType] body...) and return a pure fn-typed term without leaking inner hyps.
func xanVcEvalLambda(expr any, env any, st any, genv any, expK any) any {
	return xanLetOk(
		(lv(xanSplitLambda(expr, "verified function")))(),
		func() any {
			if alTruthy(alAt(lv, 6)) {
				return alCons(nil, "Verification error: variadic &rest lambda is not modeled in verified pure code (fails closed)")
			} else {
				pnames := alAt(lv, 0)
				pspecs := alAt(lv, 1)
				hasRet := alAt(lv, 3)
				rawRet := alAt(lv, 4)
				body := alAt(lv, 5)
				np := xanProperListLen(pnames)
				pguards := xanVcLambdaParamGuards(pspecs, nil)
				innerEk := func() any { if alTruthy(xanOptKindP(expK)) { return alTail(expK) }; return expK }()
				ekBody := func() any {
					if (pairp(innerEk) && alEq(alHead(innerEk), alSym("fn"))) {
						return alTail(innerEk)
					} else if (pairp(innerEk) && alEq(alHead(innerEk), alSym("fn-eff"))) {
						return alTail(alTail(innerEk))
					} else {
						return nil
					}
				}()
				expPks := func() any { if (pairp(ekBody) && (xanProperListLen(alHead(ekBody)) == np)) { return alHead(ekBody) }; return nil }()
				expRk := func() any { if pairp(ekBody) { return alTail(ekBody) }; return nil }()
				return xanLetOk(
					(pkPair(xanVcResolveLambdaParams(pspecs, expPks, genv, nil, nil)))(
						retK(
							func() any {
								if alTruthy(hasRet) {
									return xanLetOk(
										(rk(xanVcResolveLocalKind(rawRet, genv, true, "lambda return type")))(),
										func() any { if alTruthy(xanTypeIsUniqueP(alHead(rk))) { return alCons(nil, alCat("Unique '!' type is forbidden in lambda return type: ", alStr(alHead(rk)))) }; return alCons(true, alTail(rk)) }(),
									)
								} else {
									return alCons(true, expRk)
								}
							}(),
						),
					),
					func() any {
						pkinds := alHead(pkPair)
						envPkinds := alTail(pkPair)
						baseVc := alAt(st, 6)
						baseCert := alAt(st, 7)
						stIn := xanStWithEvs(xanStWithCounts(st, 0, 0), nil, nil)
						pv := xanVcAllocParamsG(pnames, envPkinds, pguards, 0, stIn, env, nil, nil, true)
						st1 := alAt(pv, 0)
						lamEnv := alAt(pv, 1)
						gLam := xanGeForLambda(genv)
						return xanLetOk(
							(brs(xanVcEvalProgn(body, lamEnv, st1, gLam, retK)))(chk(xanVcCheckLambdaBrs(brs, retK, hasRet, nil, 0, 0))),
							func() any {
								finalRk := alAt(chk, 0)
								fnK := alCons(alSym("fn"), alCons(pkinds, finalRk))
								stCnt := xanStWithCounts(st, alWrap((baseVc + alAt(chk, 1))), alWrap((baseCert + alAt(chk, 2))))
								lamDesc := []any{pnames, pkinds, pguards, hasRet, finalRk, body, env}
								ar := xanStAllocFresh(stCnt, []any{alSym("var"), "__lambda", xanT12TermKindView(fnK), lamDesc})
								return alCons(true, []any{[]any{alHead(ar), fnK, alTail(ar)}})
							}(),
						)
					}(),
				)
			}
		}(),
	)
}

// Partition symbolic `or` operand branches into truthy short-circuit results and falsy continuation states.
func xanVcEvalOrSplitBrs(brs any, tbrAcc any, fstAcc any) any {
	if (brs == nil) {
		return alCons(true, alCons(reverse(tbrAcc), reverse(fstAcc)))
	} else {
		b := alHead(brs)
		vid := alAt(b, 0)
		k := alAt(b, 1)
		s1 := alAt(b, 2)
		if (!alTruthy(xanBoolishKindP(k))) {
			return xanErrCat("Expected bool operand in value-position 'or', got ", alStr(k))
		} else {
			return xanLetOk(
				(tPr(xanVcPruneStates([]any{xanStAddTne(s1, vid, xanStFalseId())}, nil)))(fPr(xanVcPruneStates([]any{xanStAddTeq(s1, vid, xanStFalseId())}, nil))),
				func() any {
					tbrs := xanVcStsToBrs(tPr, vid, k, nil)
					return xanVcEvalOrSplitBrs(alTail(brs), xanRevAppend(tbrs, tbrAcc), xanRevAppend(fPr, fstAcc))
				}(),
			)
		}
	}
}

// Evaluate remaining value-position `or` operands across every narrowed falsy (env . state) pair.
func xanVcEvalOrOnEsts(args any, ests any, genv any, expK any, acc any) any {
	if (ests == nil) {
		return alCons(true, reverse(acc))
	} else {
		es := alHead(ests)
		return xanLetOk(
			(r(xanVcEvalOr(args, alHead(es), alTail(es), genv, expK)))(),
			xanVcEvalOrOnEsts(args, alTail(ests), genv, expK, xanRevAppend(r, acc)),
		)
	}
}

// Symbolically evaluate short-circuiting value-position `(or ...)` without duplicating operand effects or capturing temps.
func xanVcEvalOr(args any, env any, st any, genv any, expK any) any {
	if (args == nil) {
		return alCons(true, []any{[]any{xanStFalseId(), alSym("bool"), st}})
	} else if (alTail(args) == nil) {
		return xanVcEval(alHead(args), env, st, genv, expK)
	} else {
		return xanLetOk(
			(er(xanVcEval(alHead(args), env, st, genv, nil)))(
				sp(xanVcEvalOrSplitBrs(er, nil, nil)),
				fbrs(
					xanVcEvalOrOnEsts(
						alTail(args),
						xanVcNarrowNonnullEsts(alHead(args), nil, xanVcTagEnv(env, alTail(sp), nil)),
						genv,
						expK,
						nil,
					),
				),
			),
			alCons(true, xanAppendFast(alHead(sp), fbrs)),
		)
	}
}

// Evaluate remaining value-position `and` operands across every narrowed truthy (env . state) pair.
func xanVcEvalAndOnEsts(args any, ests any, genv any, expK any, acc any) any {
	if (ests == nil) {
		return alCons(true, reverse(acc))
	} else {
		es := alHead(ests)
		return xanLetOk(
			(r(xanVcEvalAnd(args, alHead(es), alTail(es), genv, expK)))(),
			xanVcEvalAndOnEsts(args, alTail(ests), genv, expK, xanRevAppend(r, acc)),
		)
	}
}

// Symbolically evaluate short-circuiting value-position `(and ...)` returning the final operand or false on short-circuit.
func xanVcEvalAnd(args any, env any, st any, genv any, expK any) any {
	if (args == nil) {
		return alCons(true, []any{[]any{xanStTrueId(), alSym("bool"), st}})
	} else if (alTail(args) == nil) {
		return xanVcEval(alHead(args), env, st, genv, expK)
	} else {
		return xanLetOk(
			(cr(xanVcEvalCond(alHead(args), env, st, genv)))(
				tbrs(
					xanVcEvalAndOnEsts(
						alTail(args),
						xanVcNarrowNonnullEsts(alHead(args), true, xanVcTagEnv(env, alHead(cr), nil)),
						genv,
						expK,
						nil,
					),
				),
				fbrs(xanVcEvalOnSts(nil, env, alTail(cr), genv, expK, nil)),
			),
			alCons(true, xanAppendFast(tbrs, fbrs)),
		)
	}
}

// Main Symbolic Expression Evaluator -> (cons t (list (vec val-id kind st))) | (cons nil err)
func xanVcEval(expr any, env any, st any, genv any, expK any) any {
	if numberp(expr) {
		cr := xanStIntConst(st, expr)
		return alCons(true, []any{[]any{alHead(cr), alSym("int"), alTail(cr)}})
	} else if alEq(expr, true) {
		return alCons(true, []any{[]any{xanStTrueId(), alSym("bool"), st}})
	} else if (expr == nil) {
		if ((!(expK == nil)) && alTruthy(xanListKindP(expK))) {
			ar := xanStLit(st, nil, expK)
			lr := xanStVlen(alTail(ar), alHead(ar))
			s2 := xanStAddEqInt(alTail(lr), xanLinVar(alHead(lr)))
			return alCons(true, []any{[]any{alHead(ar), expK, s2}})
		} else if ((!(expK == nil)) && alTruthy(xanOptKindP(expK))) {
			ar := xanStLit(st, nil, expK)
			return alCons(true, []any{[]any{alHead(ar), expK, alTail(ar)}})
		} else if alEq(expK, alSym("bool")) {
			return alCons(true, []any{[]any{xanStFalseId(), alSym("bool"), st}})
		} else {
			return alCons(true, []any{[]any{xanStFalseId(), alSym("null"), st}})
		}
	} else if stringp(expr) {
		ar := xanStLit(st, expr, alSym("str"))
		lr := xanStVlen(alTail(ar), alHead(ar))
		s2 := xanStAddEqInt(alTail(lr), xanLinAdd(xanLinVar(alHead(lr)), xanLinConst((0 - alLen(expr)))))
		return alCons(true, []any{[]any{alHead(ar), alSym("str"), s2}})
	} else if vecp(expr) {
		if (pairp(expK) && alEq(alHead(expK), alSym("vec")) && alTruthy(xanT18RefContainerKindP(expK))) {
			return xanT18EvalVecLitRef(st, xanVecToList(expr), expK, genv)
		} else {
			return xanVcEvalVecLitTyped(st, xanVecToList(expr), expK)
		}
	} else if symbolp(expr) {
		if alHas(env, expr) {
			bk := alGet(env, expr)
			return alCons(true, []any{[]any{alHead(bk), alTail(bk), st}})
		} else if (alHas(xanGeVmap(genv), expr) && (alAt(alGet(xanGeVmap(genv), expr), 2) == nil)) {
			return alCons(nil, alCat("Nullary ADT constructor '", alStr(expr), "' must be called as (", alStr(expr), ") in expression position"))
		} else {
			return xanErrCat("Unbound variable in verified function: ", alStr(expr))
		}
	} else if (pairp(expr) && alTruthy(xanProperListP(expr)) && symbolp(alHead(expr))) {
		return xanVcEvalApp(
			alHead(expr),
			alTail(expr),
			xanProperListLen(alTail(expr)),
			expr,
			env,
			st,
			genv,
			expK,
		)
	} else {
		return alCons(nil, "Unsupported expression in verified function")
	}
}

// Symbolically evaluate a two-way `(if c then [else])`, narrowing each arm and inferring a shared kind when exp-k is nil.
func xanVcEvalIf(args any, alen any, env any, st any, genv any, expK any) any {
	condE := nth(0, args)
	tE := nth(1, args)
	eE := func() any { if (alen == 3) { return nth(2, args) }; return nil }()
	return xanLetOk(
		(cr(xanVcEvalCond(condE, env, st, genv)))(),
		func() any {
			tEsts := xanVcNarrowNonnullEsts(condE, true, xanVcTagEnv(env, alHead(cr), nil))
			fEsts := xanVcNarrowNonnullEsts(condE, nil, xanVcTagEnv(env, alTail(cr), nil))
			tr0 := xanVcEvalOverEsts([]any{tE}, tEsts, genv, expK, nil)
			if alTruthy(alHead(tr0)) {
				tk := func() any {
					if ((expK == nil) &&
						pairp(alTail(tr0)) &&
						(!(alEq(alAt(alHead(alTail(tr0)), 1), alSym("empty-list"))))) {
						return xanStripUtd(alAt(alHead(alTail(tr0)), 1))
					} else {
						return expK
					}
				}()
				er0 := xanVcEvalOverEsts([]any{eE}, fEsts, genv, tk, nil)
				er1 := func() any { if ((alHead(er0) == nil) && (expK == nil) && (!(tk == nil))) { return xanVcEvalOverEsts([]any{eE}, fEsts, genv, nil, nil) }; return er0 }()
				if alTruthy(alHead(er1)) {
					return alCons(true, xanAppendFast(alTail(tr0), alTail(er1)))
				} else {
					return er1
				}
			} else if (!(expK == nil)) {
				return tr0
			} else {
				return xanLetOk(
					(er0(xanVcEvalOverEsts([]any{eE}, fEsts, genv, nil, nil)))(),
					func() any {
						ek := func() any { if (pairp(er0) && (!(alEq(alAt(alHead(er0), 1), alSym("empty-list"))))) { return xanStripUtd(alAt(alHead(er0), 1)) }; return nil }()
						if (ek == nil) {
							return tr0
						} else {
							return xanLetOk(
								(tr1(xanVcEvalOverEsts([]any{tE}, tEsts, genv, ek, nil)))(),
								alCons(true, xanAppendFast(tr1, er0)),
							)
						}
					}(),
				)
			}
		}(),
	)
}

// Evaluate an application whose head is a symbol: literals, and/or, conditions, arithmetic and control flow.
func xanVcEvalApp(hd any, args any, alen any, expr any, env any, st any, genv any, expK any) any {
	if alHas(env, hd) {
		return alCons(nil, alCat("Hygiene violation: cannot call local variable '", alStr(hd), "'"))
	} else if alEq(hd, alSym("__xan_float")) {
		return alCons(nil, "Unsupported float literal syntax in Alien")
	} else if (alEq(hd, alSym("__xan_nt_bool_id")) && (alen == 1)) {
		return xanVcEval(alHead(args), env, st, genv, expK)
	} else if ((alEq(hd, alSym("vec-set")) || alEq(hd, alSym("pvec-set")) || alEq(hd, alSym("put"))) &&
		(alen >= 1) &&
		alTruthy(xanT12StructValuedP(alHead(args), env, xanGeSmap(genv), xanGeDmap(genv)))) {
		return alCons(nil, alCat("Raw positional write (", alStr(hd), ") on a declared struct/ADT value is rejected: ", "it could install a field violating that type's declared invariant"))
	} else if (alEq(hd, alSym("quote")) && (alen == 1)) {
		qv := alHead(args)
		if symbolp(qv) {
			ar := xanStLit(st, qv, alSym("sym"))
			return alCons(true, []any{[]any{alHead(ar), xanT12SymLitKind(qv), alTail(ar)}})
		} else if (qv == nil) {
			lk := func() any { if ((!(expK == nil)) && alTruthy(xanListKindP(expK))) { return expK }; return alSym("empty-list") }()
			ar := xanStLit(st, nil, lk)
			lr := xanStVlen(alTail(ar), alHead(ar))
			s2 := xanStAddEqInt(alTail(lr), xanLinVar(alHead(lr)))
			return alCons(true, []any{[]any{alHead(ar), lk, s2}})
		} else {
			return alCons(nil, "Unsupported quoted literal in verified contract")
		}
	} else if alEq(hd, alSym("__xa_vec_lit")) {
		if (pairp(expK) && alEq(alHead(expK), alSym("vec")) && alTruthy(xanT18RefContainerKindP(expK))) {
			return xanT18EvalVecLitRef(st, args, expK, genv)
		} else {
			return xanVcEvalVecLitTyped(st, args, expK)
		}
	} else if alEq(hd, alSym("and")) {
		return xanVcEvalAnd(args, env, st, genv, expK)
	} else if alEq(hd, alSym("or")) {
		return xanVcEvalOr(args, env, st, genv, expK)
	} else if (alEq(hd, alSym("<")) ||
		alEq(hd, alSym("<=")) ||
		alEq(hd, alSym(">")) ||
		alEq(hd, alSym(">=")) ||
		alEq(hd, alSym("=")) ||
		alEq(hd, alSym("fx<")) ||
		alEq(hd, alSym("fx<=")) ||
		alEq(hd, alSym("fx>")) ||
		alEq(hd, alSym("fx>=")) ||
		alEq(hd, alSym("fx=")) ||
		alEq(hd, alSym("equal")) ||
		alEq(hd, alSym("eq")) ||
		alEq(hd, alSym("not")) ||
		alEq(hd, alSym("null")) ||
		alEq(hd, alSym("pairp")) ||
		alEq(hd, alSym("fixnump")) ||
		alTruthy(xanTypePredOpP(hd))) {
		return xanLetOk(
			(cr(xanVcEvalCond(expr, env, st, genv)))(),
			func() any {
				tbrs := xanVcStsToBrs(alHead(cr), xanStTrueId(), alSym("bool"), nil)
				fbrs := xanVcStsToBrs(alTail(cr), xanStFalseId(), alSym("bool"), nil)
				return alCons(true, xanAppendFast(tbrs, fbrs))
			}(),
		)
	} else if (alEq(hd, alSym("-")) && (alen == 1)) {
		return xanVcEval([]any{alSym("-"), 0, alHead(args)}, env, st, genv, expK)
	} else if ((alEq(hd, alSym("+")) || alEq(hd, alSym("*")) || alEq(hd, alSym("-"))) && (alen >= 2)) {
		if (alen == 2) {
			return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanVcEvalArithOp(hd, nil, ar, nil))
		} else {
			return xanVcEval(
				alCons(hd, alCons([]any{hd, nth(0, args), nth(1, args)}, alTail(alTail(args)))),
				env,
				st,
				genv,
				expK,
			)
		}
	} else if ((alEq(hd, alSym("/")) || alEq(hd, alSym("mod"))) && (alen == 2)) {
		return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanVcEvalArithOp(hd, nil, ar, nil))
	} else if ((alEq(hd, alSym("fx+")) ||
			alEq(hd, alSym("fx-")) ||
			alEq(hd, alSym("fx*")) ||
			alEq(hd, alSym("fx/")) ||
			alEq(hd, alSym("fxmod")) ||
			alEq(hd, alSym("fxshl"))) &&
		(alen == 2)) {
		return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanVcEvalArithOp(hd, true, ar, nil))
	} else if (alEq(hd, alSym("if")) && ((alen == 2) || (alen == 3))) {
		return xanVcEvalIf(args, alen, env, st, genv, expK)
	} else if alEq(hd, alSym("cond")) {
		return xanVcEvalCondClauses(args, []any{alCons(env, st)}, genv, expK, nil)
	} else if (alEq(hd, alSym("case")) && (alen >= 2)) {
		return xanLetOk(
			(ccr(xanCaseValidateClauses(alTail(args), nil, nil)))(sr(xanVcEval(alHead(args), env, st, genv, nil))),
			xanVcEvalCaseBrs(alTail(args), sr, env, genv, expK, nil),
		)
	} else if (alEq(hd, alSym("match")) && (alen >= 2)) {
		return xanLetOk(
			(sr(xanVcEval(alHead(args), env, st, genv, nil)))(),
			xanVcEvalMatchBrs(alTail(args), sr, env, genv, expK, nil),
		)
	} else {
		return xanVcEvalAppB(hd, args, alen, expr, env, st, genv, expK)
	}
}

// Map membership is an opaque boolean over already-validated map and key terms. It never reads a value slot.
// local
func xanVcMapMembership(brs any, acc []any) XanRespair {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		br := alHead(brs)
		ids := alAt(br, 0)
		ks := alAt(br, 1)
		mk := alHead(ks)
		kk := alHead(alTail(ks))
		if (pairp(mk) &&
			alEq(alHead(mk), alSym("map")) &&
			pairp(alTail(mk)) &&
			(alEq(kk, alSym("str")) || alEq(kk, alSym("sym")) || alEq(kk, alSym("int"))) &&
			alEqual(kk, alHead(alTail(mk)))) {
			ar := xanStApp(alAt(br, 2), "map-has", alSym("map-has"), ids, alSym("bool"))
			return xanVcMapMembership(alTail(brs), alCons([]any{alHead(ar), alSym("bool"), alTail(ar)}, acc))
		} else {
			return alCons(nil, "map-has requires a typed map and a validated scalar key")
		}
	}
}

// Evaluate bindings, values, lambdas, constructors, vector/stdlib ops and user calls, rejecting unmodeled ops.
func xanVcEvalAppB(hd any, args any, alen any, expr any, env any, st any, genv any, expK any) any {
	if (alEq(hd, alSym("let")) || alEq(hd, alSym("par-let")) || alEq(hd, alSym("let*"))) {
		if (alen < 2) {
			return xanErrCat("Malformed ", alStr(hd))
		} else {
			return xanLetOk(
				(br(xanVcEvalLetBinds(alHead(args), env, []any{alCons(env, st)}, alEq(hd, alSym("let*")), genv)))(),
				xanVcEvalOverEsts(alTail(args), br, genv, expK, nil),
			)
		}
	} else if (alEq(hd, alSym("bind")) || alEq(hd, alSym("mv-let"))) {
		return xanVcEvalBind(hd, args, env, st, genv, expK)
	} else if alEq(hd, alSym("values")) {
		if (alen == 0) {
			return alCons(nil, "Malformed (values): requires at least 1 argument")
		} else if (alen == 1) {
			ek1 := func() any { if (alTruthy(xanValuesKindP(expK)) && (xanProperListLen(alTail(expK)) == 1)) { return alHead(alTail(expK)) }; return expK }()
			return xanLetOk(
				(er(xanVcEval(alHead(args), env, st, genv, ek1)))(_sv(xanVcCheckSingleValueBrs(er))),
				alCons(true, er),
			)
		} else {
			slotEks := func() any { if (alTruthy(xanValuesKindP(expK)) && (xanProperListLen(alTail(expK)) == alen)) { return alTail(expK) }; return nil }()
			return xanLetOk((ar(xanVcEvalArgsTyped(args, slotEks, env, st, genv)))(), xanVcEvalValuesBrs(ar, nil))
		}
	} else if alEq(hd, alSym("lambda")) {
		return xanVcEvalLambda(expr, env, st, genv, expK)
	} else if (alEq(hd, alSym("progn")) || alEq(hd, alSym("with-arena"))) {
		return xanVcEvalProgn(args, env, st, genv, expK)
	} else if (alEq(hd, alSym("cons")) && (alen == 2)) {
		isPair := (pairp(expK) && alEq(alHead(expK), alSym("pair")))
		headEk := func() any {
			if alTruthy(isPair) {
				return alHead(alTail(expK))
			} else if (pairp(expK) && alEq(alHead(expK), alSym("list"))) {
				if alTruthy(xanT12RefKP(alTail(expK))) {
					return xanT12RefKBase(alTail(expK))
				} else {
					return alTail(expK)
				}
			} else {
				return nil
			}
		}()
		tailEk := func() any {
			if alTruthy(isPair) {
				return alTail(alTail(expK))
			} else if ((!(expK == nil)) && alTruthy(xanListKindP(expK))) {
				return expK
			} else {
				return alSym("empty-list")
			}
		}()
		return xanLetOk(
			(ar(xanVcEvalArgsTyped(args, []any{headEk, tailEk}, env, st, genv)))(),
			xanT18EvalConsBrs(ar, expK, genv, nil),
		)
	} else if alEq(hd, alSym("list")) {
		if (args == nil) {
			return xanVcEval(
				nil,
				env,
				st,
				genv,
				func() any { if ((!(expK == nil)) && alTruthy(xanListKindP(expK))) { return expK }; return alSym("empty-list") }(),
			)
		} else {
			return xanVcEval(
				[]any{alSym("cons"), alHead(args), alCons(alSym("list"), alTail(args))},
				env,
				st,
				genv,
				expK,
			)
		}
	} else if alEq(hd, alSym("vec")) {
		return xanVcEvalVecCtor(args, env, st, genv, expK)
	} else if (alEq(hd, alSym("i64-vec-len")) ||
		alEq(hd, alSym("i32-vec-len")) ||
		alEq(hd, alSym("u8-vec-len")) ||
		alEq(hd, alSym("f32-vec-len")) ||
		alEq(hd, alSym("i64-vec-make")) ||
		alEq(hd, alSym("i32-vec-make")) ||
		alEq(hd, alSym("u8-vec-make")) ||
		alEq(hd, alSym("f32-vec-make")) ||
		alEq(hd, alSym("i64-vec-ref")) ||
		alEq(hd, alSym("i32-vec-ref")) ||
		alEq(hd, alSym("u8-vec-ref")) ||
		alEq(hd, alSym("f32-vec-ref")) ||
		alEq(hd, alSym("i64-vec-set")) ||
		alEq(hd, alSym("i32-vec-set")) ||
		alEq(hd, alSym("u8-vec-set")) ||
		alEq(hd, alSym("f32-vec-set")) ||
		alEq(hd, alSym("i32-vec-add")) ||
		alEq(hd, alSym("f32-vec-add")) ||
		alEq(hd, alSym("i32-vec-dot")) ||
		alEq(hd, alSym("f32-vec-scale")) ||
		alEq(hd, alSym("u8-vec-find")) ||
		alEq(hd, alSym("i64-vec-sum")) ||
		alEq(hd, alSym("i32-vec-sum")) ||
		alEq(hd, alSym("u8-vec-sum")) ||
		alEq(hd, alSym("vec-len")) ||
		alEq(hd, alSym("len")) ||
		alEq(hd, alSym("length"))) {
		return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanVcEvalVecOp(hd, ar, nil))
	} else if alTruthy(xanT21cVecxOpP(hd)) {
		return xanT21cEvalVecx(hd, args, alen, env, st, genv, expK)
	} else if (alEq(hd, alSym("vec-ref")) ||
		alEq(hd, alSym("at")) ||
		alEq(hd, alSym("vec-make")) ||
		alEq(hd, alSym("vec-set")) ||
		alEq(hd, alSym("car")) ||
		alEq(hd, alSym("cdr")) ||
		alEq(hd, alSym("nth")) ||
		alEq(hd, alSym("pvec-empty")) ||
		alEq(hd, alSym("pvec-len")) ||
		alEq(hd, alSym("pvec-ref")) ||
		alEq(hd, alSym("pvec-set")) ||
		alEq(hd, alSym("pvec-push")) ||
		alEq(hd, alSym("make-map")) ||
		alEq(hd, alSym("map")) ||
		alEq(hd, alSym("has")) ||
		alEq(hd, alSym("map-has")) ||
		alEq(hd, alSym("get")) ||
		alEq(hd, alSym("map-get")) ||
		alEq(hd, alSym("put")) ||
		alEq(hd, alSym("map-put")) ||
		alEq(hd, alSym("del")) ||
		alEq(hd, alSym("map-del"))) {
		return xanT18EvalOp(hd, args, alen, env, st, genv, expK)
	} else if ((alEq(hd, alSym("has")) || alEq(hd, alSym("map-has"))) && (alen == 2)) {
		return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanVcMapMembership(ar, nil))
	} else if (alEq(hd, alSym("map-get-or")) ||
		alEq(hd, alSym("get-or")) ||
		alEq(hd, alSym("vec-get-or")) ||
		alEq(hd, alSym("pvec-get-or"))) {
		return xanLetOk(
			(ar(xanVcEvalArgsTyped(args, []any{nil, nil, expK}, env, st, genv)))(),
			xanT18EvalGetOrRef(hd, ar, genv, nil),
		)
	} else if alEq(hd, alSym("list-head-or")) {
		return xanLetOk(
			(ar(xanVcEvalArgsTyped(args, []any{alSym("empty-list"), expK}, env, st, genv)))(),
			xanT18EvalGetOrRef(hd, ar, genv, nil),
		)
	} else if alEq(hd, alSym("try-parse-lisp")) {
		return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanVcEvalSafeStdlib(hd, ar, nil))
	} else if alHas(xanGeVmap(genv), hd) {
		eks := xanVcExpectedAdtArgKs(hd, genv, expK)
		return xanLetOk(
			(ar(xanVcEvalArgsTyped(args, eks, env, st, genv)))(),
			xanVcEvalAdtCtor(hd, ar, genv, expK, nil),
		)
	} else if alHas(xanGeSopmap(genv), hd) {
		sinfo := alGet(xanGeSopmap(genv), hd)
		eks := xanVcExpectedStructArgKs(sinfo, genv, expK)
		return xanLetOk(
			(ar(xanVcEvalArgsTyped(args, eks, env, st, genv)))(),
			xanVcEvalStructOp(sinfo, ar, genv, expK, nil),
		)
	} else if alHas(xanGeTsigs(genv), hd) {
		sig := alGet(xanGeTsigs(genv), hd)
		pkinds := func() any { if (alAt(sig, 8) == nil) { return alAt(sig, 1) }; return nil }()
		return xanLetOk(
			(ar(xanVcEvalArgsTyped(args, pkinds, env, st, genv)))(),
			xanVcEvalFnCall(hd, ar, genv, expK, nil),
		)
	} else if ((alen == 1) && (!(xanT21aNomPredTarget(hd, xanGeSmap(genv), xanGeDmap(genv)) == nil))) {
		return xanT21aEvalNomPred(
			xanT21aNomPredTarget(hd, xanGeSmap(genv), xanGeDmap(genv)),
			hd,
			args,
			env,
			st,
			genv,
		)
	} else {
		return alCons(nil, alCat("Unsupported or unmodeled op in verified contract/body: (", alStr(hd), " ...)"))
	}
}

// Wrap each path state in a list with a shared symbolic result term ID and kind.
func xanVcStsToBrs(sts any, vid any, k any, acc any) any {
	if (sts == nil) {
		return reverse(acc)
	} else {
		return xanVcStsToBrs(alTail(sts), vid, k, alCons([]any{vid, k, alHead(sts)}, acc))
	}
}

// Symbolically evaluate an expression on every state in a list while enforcing the 128-branch cap.
func xanVcEvalOnSts(expr any, env any, sts any, genv any, expK any, acc any) any {
	if (sts == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xanLetOk(
			(r(xanVcEval(expr, env, alHead(sts), genv, expK)))(),
			func() any {
				nacc := xanRevAppend(r, acc)
				if (xanProperListLen(nacc) > 128) {
					return alCons(nil, "Verification failed: branch limit (128) exceeded")
				} else {
					return xanVcEvalOnSts(expr, env, alTail(sts), genv, expK, nacc)
				}
			}(),
		)
	}
}

// Evaluate a cond test predicate across (env . state) pairs, returning narrowed true and false (env . state) lists.
func xanVcCondMapEsts(pred any, ests any, genv any, tacc any, facc any) any {
	if (ests == nil) {
		return alCons(true, alCons(reverse(tacc), reverse(facc)))
	} else {
		es := alHead(ests)
		env1 := alHead(es)
		st1 := alTail(es)
		return xanLetOk(
			(r(xanVcEvalCond(pred, env1, st1, genv)))(),
			xanVcCondMapEsts(
				pred,
				alTail(ests),
				genv,
				xanRevAppend(xanVcNarrowNonnullEsts(pred, true, xanVcTagEnv(env1, alHead(r), nil)), tacc),
				xanRevAppend(xanVcNarrowNonnullEsts(pred, nil, xanVcTagEnv(env1, alTail(r), nil)), facc),
			),
		)
	}
}

// Convert fallthrough (env . state) pairs of a cond expression into nil/false return branches.
func xanVcEstsToFalseBrs(ests any, acc any) any {
	if (ests == nil) {
		return reverse(acc)
	} else {
		return xanVcEstsToFalseBrs(
			alTail(ests),
			alCons([]any{xanStFalseId(), alSym("bool"), alTail(alHead(ests))}, acc),
		)
	}
}

// Symbolically evaluate cond clauses sequentially with nullable narrowing, returning false/nil on fallthrough.
func xanVcEvalCondClauses(cls any, ests any, genv any, expK any, acc any) any {
	if (ests == nil) {
		return alCons(true, reverse(acc))
	} else if (cls == nil) {
		if ((!(expK == nil)) && (alTruthy(xanListKindP(expK)) || alTruthy(xanOptKindP(expK)))) {
			return xanLetOk(
				(fr(xanVcEvalOverEsts([]any{nil}, ests, genv, expK, nil)))(),
				alCons(true, xanRevAppend(acc, fr)),
			)
		} else {
			return alCons(true, xanRevAppend(acc, xanVcEstsToFalseBrs(ests, nil)))
		}
	} else {
		cl := alHead(cls)
		test := alHead(cl)
		body := alTail(cl)
		return xanLetOk(
			(cr(xanVcCondMapEsts(test, ests, genv, nil, nil)))(),
			func() any {
				tests := alHead(cr)
				fests := alTail(cr)
				return xanLetOk(
					(tr(xanVcEvalOverEsts(body, tests, genv, expK, nil)))(),
					xanVcEvalCondClauses(alTail(cls), fests, genv, expK, xanRevAppend(tr, acc)),
				)
			}(),
		)
	}
}

// Validate case clause structure and reject duplicate default (t/else) branches or improper datum lists.
func xanCaseValidateClauses(cls any, seenDef any, seenKeys any) any {
	if (cls == nil) {
		return alCons(true, nil)
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xanProperListP(cl)) && (xanProperListLen(cl) >= 2))) {
			return alCons(nil, "Malformed case clause")
		} else {
			keys := alHead(cl)
			if (alEq(keys, alSym("else")) || alEq(keys, true)) {
				if alTruthy(seenDef) {
					return alCons(nil, "Duplicate else clause in case")
				} else {
					return xanCaseValidateClauses(alTail(cls), true, seenKeys)
				}
			} else if (pairp(keys) && (!alTruthy(xanProperListP(keys)))) {
				return alCons(nil, "Malformed case datum list")
			} else {
				return xanLetOk(
					(sk2(
						xanCaseAddKeys(
							func() any {
								if pairp(keys) {
									return keys
								} else if (keys == nil) {
									return nil
								} else {
									return []any{keys}
								}
							}(),
							seenKeys,
						),
					))(),
					xanCaseValidateClauses(alTail(cls), seenDef, sk2),
				)
			}
		}
	}
}

// Type-prefixed tag of a case datum (compiler parity with xa-chk-case-key-tag: distinct types never collide).
func xanCaseKeyTag(k any) any {
	if (k == nil) {
		return "o:nil"
	} else if symbolp(k) {
		return alCat("y:", stringDowncase(alStr(k)))
	} else if numberp(k) {
		return alCat("n:", alStr(k))
	} else if stringp(k) {
		return alCat("s:", k)
	} else {
		return alCat("o:", formatSexp(k))
	}
}

// Add a clause's datums to the seen tags, failing like the compiler on any key repeated across or within arms.
func xanCaseAddKeys(ks any, seen any) any {
	if (!pairp(ks)) {
		return alCons(true, seen)
	} else {
		tag := xanCaseKeyTag(alHead(ks))
		if alTruthy(member(tag, seen)) {
			return alCons(nil, alCat("Duplicate case key ", func() any { if (alHead(ks) == nil) { return "nil" }; return alStr(alHead(ks)) }()))
		} else {
			return xanCaseAddKeys(alTail(ks), alCons(tag, seen))
		}
	}
}

// Split a state across a case clause's default marker, single datum, or datum list.
func xanVcCaseMatchKeys(keys any, sv any, sk any, st any) any {
	if (alEq(keys, alSym("else")) || alEq(keys, true)) {
		return alCons(true, alCons([]any{st}, nil))
	} else if (keys == nil) {
		return alCons(true, alCons(nil, []any{st}))
	} else if (pairp(keys) && alTruthy(xanProperListP(keys))) {
		return xanVcCaseMatchKeyList(keys, sv, sk, []any{st}, nil)
	} else {
		return xanVcCaseMatchKeyList([]any{keys}, sv, sk, []any{st}, nil)
	}
}

// Match a case clause's list of literal datums sequentially, accumulating matched and unmatched states.
func xanVcCaseMatchKeyList(ks any, sv any, sk any, remSts any, macc any) any {
	if ((ks == nil) || (remSts == nil)) {
		return alCons(true, alCons(reverse(macc), remSts))
	} else {
		k := alHead(ks)
		return xanLetOk(
			(r(xanVcCaseOneKey(k, sv, sk, remSts, nil, nil)))(),
			xanVcCaseMatchKeyList(alTail(ks), sv, sk, alTail(r), xanRevAppend(alHead(r), macc)),
		)
	}
}

// Split states on equality/disequality against one integer, symbol, or string case datum.
func xanVcCaseOneKey(k any, sv any, sk any, sts any, macc any, facc any) any {
	if (sts == nil) {
		return xanLetOk(
			(mp(xanVcPruneStates(reverse(macc), nil)))(fp(xanVcPruneStates(reverse(facc), nil))),
			alCons(true, alCons(mp, fp)),
		)
	} else {
		st := alHead(sts)
		if (numberp(k) && alTruthy(xanIntKP(sk))) {
			return xanVcCaseOneKey(
				k,
				sv,
				sk,
				alTail(sts),
				alCons(xanStAddEqInt(st, xanLinAdd(xanLinVar(sv), xanLinConst((0 - k)))), macc),
				alCons(xanStAddLe(st, xanLinAdd(xanLinVarC(sv, -1), xanLinConst((k + 1)))), alCons(xanStAddLe(st, xanLinAdd(xanLinVar(sv), xanLinConst((1 + (0 - k))))), facc)),
			)
		} else if (symbolp(k) && alEq(xanT12SymView(xanStripUtd(sk)), alSym("sym"))) {
			lr := xanStLit(st, k, alSym("sym"))
			return xanVcCaseOneKey(
				k,
				sv,
				sk,
				alTail(sts),
				alCons(xanStAddTeq(alTail(lr), sv, alHead(lr)), macc),
				alCons(xanStAddTne(alTail(lr), sv, alHead(lr)), facc),
			)
		} else if (stringp(k) && alEq(sk, alSym("str"))) {
			lr := xanStLit(st, k, alSym("str"))
			return xanVcCaseOneKey(
				k,
				sv,
				sk,
				alTail(sts),
				alCons(xanStAddTeq(alTail(lr), sv, alHead(lr)), macc),
				alCons(xanStAddTne(alTail(lr), sv, alHead(lr)), facc),
			)
		} else {
			return alCons(nil, "Unsupported case key type in verified function")
		}
	}
}

// Symbolically evaluate case clauses across surviving scrutinee states, returning nil on fallthrough.
func xanVcEvalCaseClauses(cls any, sv any, sk any, env any, sts any, genv any, expK any, acc any) any {
	if (sts == nil) {
		return alCons(true, reverse(acc))
	} else if (cls == nil) {
		if ((!(expK == nil)) && alTruthy(xanListKindP(expK))) {
			return xanLetOk(
				(fr(xanVcEvalOnSts(nil, env, sts, genv, expK, nil)))(),
				alCons(true, xanRevAppend(acc, fr)),
			)
		} else {
			return alCons(true, xanRevAppend(acc, xanVcStsToBrs(sts, xanStFalseId(), alSym("bool"), nil)))
		}
	} else {
		cl := alHead(cls)
		keys := alHead(cl)
		body := alTail(cl)
		return xanLetOk(
			(mr(xanVcCaseSplitSts(keys, sv, sk, sts, nil, nil)))(br(xanVcEvalOverEsts(body, xanVcTagEnv(env, alHead(mr), nil), genv, expK, nil))),
			xanVcEvalCaseClauses(alTail(cls), sv, sk, env, alTail(mr), genv, expK, xanRevAppend(br, acc)),
		)
	}
}

// Partition a list of scrutinee states into those matching a case clause's keys and those falling through.
func xanVcCaseSplitSts(keys any, sv any, sk any, sts any, macc any, facc any) any {
	if (sts == nil) {
		return alCons(true, alCons(reverse(macc), reverse(facc)))
	} else {
		return xanLetOk(
			(r(xanVcCaseMatchKeys(keys, sv, sk, alHead(sts))))(),
			xanVcCaseSplitSts(
				keys,
				sv,
				sk,
				alTail(sts),
				xanRevAppend(alHead(r), macc),
				xanRevAppend(alTail(r), facc),
			),
		)
	}
}

// Dispatch symbolic case evaluation across every branch returned by evaluating the scrutinee.
// The Wave-T12 arm audit (closed-union membership and exhaustiveness) belongs to the scrutinee's DECLARED
// type, so it runs only at inline depth 0, on the function's own specification. Inside an inlined callee the
// scrutinee kind is narrowed by the call site (a literal `(idem 'get)` argument makes it the singleton
// `'get`), under which every arm for another member would read as unreachable; each callee is audited on its
// own spec pass instead, so nothing is lost by skipping it here.
func xanVcEvalCaseBrs(cls any, sbrs any, env any, genv any, expK any, acc any) any {
	if (sbrs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(sbrs)
		if alTruthy(xanValuesKindP(alAt(b, 1))) {
			return alCons(nil, "Multi-value (values ...) cannot be used as case scrutinee")
		} else {
			return xanLetOk(
				(_ex(func() any { if (xanGeIdepth(genv) == 0) { return xanT12CaseSymsetCheck(cls, alAt(b, 1)) }; return alCons(true, nil) }()))(r(xanVcEvalCaseClauses(cls, alAt(b, 0), alAt(b, 1), env, []any{alAt(b, 2)}, genv, expK, nil))),
				xanVcEvalCaseBrs(cls, alTail(sbrs), env, genv, expK, xanRevAppend(r, acc)),
			)
		}
	}
}

// Dispatch symbolic match evaluation across every branch returned by evaluating the scrutinee.
func xanVcEvalMatchBrs(cls any, sbrs any, env any, genv any, expK any, acc any) any {
	if (sbrs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(sbrs)
		if alTruthy(xanValuesKindP(alAt(b, 1))) {
			return alCons(nil, "Multi-value (values ...) cannot be used as match scrutinee")
		} else {
			return xanLetOk(
				(r(
					xanVcEvalMatchClauses(
						cls,
						alAt(b, 0),
						alAt(b, 1),
						env,
						[]any{alAt(b, 2)},
						map[any]any{},
						genv,
						expK,
						nil,
					),
				))(),
				xanVcEvalMatchBrs(cls, alTail(sbrs), env, genv, expK, xanRevAppend(r, acc)),
			)
		}
	}
}

// Symbolically evaluate (cons h t), supporting typed `(pair A B)` construction as well as proper lists with vlen(cons) = vlen(t) + 1.
func xanVcEvalConsBrs(brs any, expK any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		hid := nth(0, alAt(b, 0))
		tid := nth(1, alAt(b, 0))
		hk := nth(0, alAt(b, 1))
		tk := nth(1, alAt(b, 1))
		st := alAt(b, 2)
		if (pairp(expK) && alEq(alHead(expK), alSym("pair"))) {
			ak := alHead(alTail(expK))
			bk := alTail(alTail(expK))
			if (!(alTruthy(xanKindCompatP(xanStripUtd(hk), ak)))) {
				return alCons(nil, alCat("cons pair car type mismatch: expected ", alStr(ak), ", got ", alStr(hk)))
			} else if (!(alTruthy(xanKindCompatP(xanStripUtd(tk), bk)))) {
				return alCons(nil, alCat("cons pair cdr type mismatch: expected ", alStr(bk), ", got ", alStr(tk)))
			} else {
				return xanLetOk(
					(s0(func() any { if (alEq(hk, alSym("int")) && (alEq(ak, alSym("int")) || alTruthy(xanKindOptOrUnionHasIntP(ak)))) { return xanVcProveRange(st, hid, xanFxMin(), xanFxMax(), "cons pair car i64 fix61") }; return alCons(true, st) }()))(s1(func() any { if (alEq(tk, alSym("int")) && (alEq(bk, alSym("int")) || alTruthy(xanKindOptOrUnionHasIntP(bk)))) { return xanVcProveRange(s0, tid, xanFxMin(), xanFxMax(), "cons pair cdr i64 fix61") }; return alCons(true, s0) }())),
					func() any {
						ar := xanStApp(s1, "cons", alSym("cons"), []any{hid, tid}, expK)
						return xanVcEvalConsBrs(alTail(brs), expK, alCons([]any{alHead(ar), expK, alTail(ar)}, acc))
					}(),
				)
			}
		} else if (!alTruthy(xanListKindP(tk))) {
			return xanErrCat("cons tail must be a list in verified function, got ", alStr(tk))
		} else if (pairp(tk) &&
			alEq(alHead(tk), alSym("list")) &&
			(!(alTruthy(xanKindCompatP(xanStripUtd(hk), alTail(tk)))))) {
			return alCons(nil, alCat("cons element type mismatch: expected ", alStr(alTail(tk)), ", got ", alStr(hk)))
		} else {
			lk := func() any {
				if alEq(tk, alSym("empty-list")) {
					return alCons(alSym("list"), xanStripUtd(hk))
				} else if alEq(tk, alSym("list")) {
					return alSym("list")
				} else {
					return tk
				}
			}()
			return xanLetOk(
				(s0(
					func() any {
						if (pairp(lk) &&
							alEq(alHead(lk), alSym("list")) &&
							(alEq(alTail(lk), alSym("int")) || alTruthy(xanKindOptOrUnionHasIntP(alTail(lk)))) &&
							alEq(hk, alSym("int"))) {
							return xanVcProveRange(st, hid, xanFxMin(), xanFxMax(), "cons i64 element fix61")
						} else {
							return alCons(true, st)
						}
					}(),
				))(),
				func() any {
					ar := xanStApp(s0, "cons", alSym("cons"), []any{hid, tid}, lk)
					cid := alHead(ar)
					l1 := xanStVlen(alTail(ar), tid)
					l2 := xanStVlen(alTail(l1), cid)
					s3 := xanStAddEqInt(
						alTail(l2),
						xanLinSub(xanLinVar(alHead(l2)), xanLinAdd(xanLinVar(alHead(l1)), xanLinConst(1))),
					)
					return xanVcEvalConsBrs(alTail(brs), expK, alCons([]any{cid, lk, s3}, acc))
				}(),
			)
		}
	}
}

// Does the compiler emit a runtime check for a declared struct/ADT field type (on the generated accessor's return, the
// constructor's parameter and the updater's new value)? Mirrors `xa-norm-type-in`: only a type parameter of the
// declaration, `any`/`val`, `bool` and their `(? T)` forms erase to an unchecked code; every other field type is checked,
// in generic declarations too (a concrete `i64`, `str`, `(list a)`, `(? i64)` or `(tuple ...)` field of `(G a)`).
func xanFieldTypeGuardedP(ty0 any, tps any) any {
	ty := xanT12FtyBase(ty0)
	if symbolp(ty) {
		s := stringDowncase(alStr(ty))
		return (!((!(member(ty, tps) == nil)) ||
			alEqual(s, "any") ||
			alEqual(s, "val") ||
			alEqual(s, "t") ||
			alEqual(s, "nil") ||
			alEqual(s, "bool") ||
			alEqual(s, "boolean")))
	} else if (pairp(ty) &&
		alTruthy(xanProperListP(ty)) &&
		symbolp(alHead(ty)) &&
		(xanProperListLen(ty) == 2) &&
		alEqual(stringDowncase(alStr(alHead(ty))), "?")) {
		return xanFieldTypeGuardedP(alHead(alTail(ty)), tps)
	} else {
		return true
	}
}

// Per-field runtime-guard flags (`xan-field-type-guarded-p`) of a struct's or ADT variant's `(name . type)` field specs,
// used for constructor/updater range assumptions, contract fail-closed checks and accessor trap events.
func xanFieldGuards(fspecs any, tps any, acc any) any {
	if (fspecs == nil) {
		return reverse(acc)
	} else {
		return xanFieldGuards(
			alTail(fspecs),
			tps,
			alCons(xanFieldTypeGuardedP(alTail(alHead(fspecs)), tps), acc),
		)
	}
}

// ADT constructor call (C a1 ... ak)
func xanVcEvalAdtCtor(cname any, brs any, genv any, expK any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		aids := alAt(b, 0)
		aks := alAt(b, 1)
		st := alAt(b, 2)
		vrec := alGet(xanGeVmap(genv), cname)
		dname := alAt(vrec, 0)
		fspecs := alAt(vrec, 2)
		drec := alGet(xanGeDmap(genv), dname)
		tps := alAt(drec, 0)
		if alTruthy(xanTypeMentionsFutureP(dname, xanGeSmap(genv), xanGeDmap(genv), map[any]any{})) {
			return alCons(nil, alCat("Verification error: ADT '", alStr(dname), "' contains future/(future T) and fails closed in pure verification"))
		} else if (!(xanProperListLen(aids) == xanProperListLen(fspecs))) {
			return xanErrCat("Arity mismatch in ADT constructor ", alStr(cname))
		} else {
			tpSet := xanModBindSyms(tps, map[any]any{})
			initBind := func() any { if (pairp(expK) && alEq(alHead(expK), alSym("data")) && alEq(alHead(alTail(expK)), dname)) { return xanBindTparams(tps, alTail(alTail(expK)), map[any]any{}) }; return map[any]any{} }()
			ftys := xanExtractFieldTypes(fspecs, nil)
			ur := xanUnifyList(ftys, aks, tpSet, initBind)
			if (alHead(ur) == nil) {
				return xanErrCat("Type mismatch in ADT constructor ", alStr(cname))
			} else {
				tr := xanResolveTpArgs(tps, alTail(ur), nil)
				if (alHead(tr) == nil) {
					return xanErrCat("Cannot infer type parameters for ADT constructor ", alStr(cname))
				} else {
					targs := alTail(tr)
					tpBind := xanBindTparams(tps, targs, map[any]any{})
					fkr := xanVcFieldKinds(fspecs, xanGeSmap(genv), xanGeDmap(genv), tpBind, nil)
					if ((alHead(fkr) == nil) || (alHead(xanVcCheckArgKinds(aks, alTail(fkr), cname)) == nil)) {
						return xanErrCat("Field type mismatch in ADT constructor ", alStr(cname))
					} else {
						rk := alCons(alSym("data"), alCons(dname, targs))
						gs := xanFieldGuards(fspecs, tps, nil)
						ar := xanStApp(st, alCat("ctor:", alStr(cname)), alCons(alSym("ctor"), cname), aids, rk)
						cid := alHead(ar)
						return xanLetOk(
							(_ul(
								xanT14UtdInvArgs(
									aks,
									aids,
									st,
									alTail(fkr),
									xanGeSmap(genv),
									xanGeDmap(genv),
									alCat("constructor ", alStr(cname)),
								),
							))(
								cchk(func() any { if alEq(xanStMode(st), alSym("off")) { return xanVcContractGuardCheck(aks, alTail(fkr), gs, cname) }; return alCons(true, nil) }()),
								se(func() any { if alTruthy(xanAnyUtdP(aks)) { return xanStEvent(alTail(ar), alSym("ctor"), []any{cid}) }; return alCons(true, alTail(ar)) }()),
								brng(
									xanVcGuardIntArgs(
										aids,
										aks,
										alTail(fkr),
										gs,
										xanFxMin(),
										xanFxMax(),
										xanT12AddUtdFacts(xanStAddIntFacts(se, aids, aks), aids, aks),
										alCat("ADT ", alStr(cname), " i64 field fix61"),
									),
								),
								finv(xanT12ProveFieldInvsIn(fspecs, tpBind, aids, aks, brng, genv, alStr(cname))),
							),
							func() any {
								sr := xanStSizeof(finv, cid)
								s2 := xanVcAddAdtSizeofEq(
									alHead(sr),
									aids,
									xanListMap(
										func(k any) any {
											return xanStripUtd(k)
										},
										aks,
									),
									alTail(sr),
								)
								return xanVcEvalAdtCtor(cname, alTail(brs), genv, expK, alCons([]any{cid, rk, s2}, acc))
							}(),
						)
					}
				}
			}
		}
	}
}

// Struct ops: make-S, S-f, S-with-f
// Populate the struct-op lookup map with accessor ('get) and updater ('with) descriptors for a struct's fields.
func xanBuildSopmapFields(sn any, sstr any, srec any, fields any, idx any, m any) any {
	if (fields == nil) {
		return m
	} else {
		f := alHead(fields)
		fstr := stringDowncase(alStr(alHead(f)))
		m1 := alPut(m, alSym(alCat(sstr, "-", fstr)), []any{alSym("get"), sn, srec, idx, alTail(f)})
		m2 := alPut(m1, alSym(alCat(sstr, "-with-", fstr)), []any{alSym("with"), sn, srec, idx, alTail(f)})
		return xanBuildSopmapFields(sn, sstr, srec, alTail(fields), alWrap((idx + 1)), m2)
	}
}

// Map every symbol alias in a list to a shared descriptor value.
func xanPutSymList(syms any, val any, m any) any {
	if (syms == nil) {
		return m
	} else {
		return xanPutSymList(alTail(syms), val, alPut(m, alHead(syms), val))
	}
}

// Build the complete struct-op lookup table mapping make-S, S-f, and S-with-f to their descriptors.
func xanBuildSopmap(snames any, smap any, m any) any {
	if (snames == nil) {
		return m
	} else {
		sn := alHead(snames)
		sstr := stringDowncase(alStr(sn))
		srec := alGet(smap, sn)
		__th_1 := m
		__th_2 := xanPutSymList(xanStructMakeSyms(sn), []any{alSym("make"), sn, srec}, __th_1)
		__th_3 := xanBuildSopmapFields(sn, sstr, srec, alAt(srec, 1), 0, __th_2)
		return xanBuildSopmap(alTail(snames), smap, __th_3)
	}
}

// Return true if every field of a struct has integer kind 'int.
func xanStructFieldsAllIntP(fspecs any, smap any, dmap any) any {
	if (fspecs == nil) {
		return true
	} else if alEq(xanTypeKind(alTail(alHead(fspecs)), smap, dmap, nil), alSym("int")) {
		return xanStructFieldsAllIntP(alTail(fspecs), smap, dmap)
	} else {
		return nil
	}
}

// Detect monomorphic 1..6-field all-i64 structs that the compiler stores as raw 64-bit integers instead of fix61.
func xanStructIsRawI64P(srec any, smap any, dmap any) any {
	tps := alAt(srec, 0)
	fspecs := alAt(srec, 1)
	nf := xanProperListLen(fspecs)
	return alAnd(
		(tps == nil),
		func() any {
			return alAnd(
				(nf >= 1),
				func() any {
					return alAnd((nf <= 6), func() any { return xanStructFieldsAllIntP(fspecs, smap, dmap) })
				},
			)
		},
	)
}

// Symbolically evaluate make-S, S-f, and S-with-f (lowering updaters to make-S), checking field types and int bounds.
func xanVcEvalStructOp(sinfo any, brs any, genv any, expK any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		aids := alAt(b, 0)
		aks := alAt(b, 1)
		st := alAt(b, 2)
		kind := alAt(sinfo, 0)
		sn := alAt(sinfo, 1)
		srec := alAt(sinfo, 2)
		tps := alAt(srec, 0)
		fspecs := alAt(srec, 1)
		isRaw := alAnd(
			(!(alTruthy(stringEqAt(stringDowncase(alStr(sn)), 0, xanT15RecPfx())))),
			func() any {
				return xanStructIsRawI64P(srec, xanGeSmap(genv), xanGeDmap(genv))
			},
		)
		intLo := func() any { if alTruthy(isRaw) { return xanI64RawMin() }; return xanFxMin() }()
		intHi := func() any { if alTruthy(isRaw) { return xanI64RawMax() }; return xanFxMax() }()
		if alTruthy(xanTypeMentionsFutureP(sn, xanGeSmap(genv), xanGeDmap(genv), map[any]any{})) {
			return alCons(nil, alCat("Verification error: struct '", alStr(sn), "' contains future/(future T) and fails closed in pure verification"))
		} else if alEq(kind, alSym("make")) {
			if (!(xanProperListLen(aids) == xanProperListLen(fspecs))) {
				return xanErrCat("Arity mismatch in make-", alStr(sn))
			} else {
				tpSet := xanModBindSyms(tps, map[any]any{})
				initBind := func() any { if (pairp(expK) && alEq(alHead(expK), alSym("struct")) && alEq(alHead(alTail(expK)), sn)) { return xanBindTparams(tps, alTail(alTail(expK)), map[any]any{}) }; return map[any]any{} }()
				ftys := xanExtractFieldTypes(fspecs, nil)
				ur := xanUnifyList(ftys, aks, tpSet, initBind)
				if (alHead(ur) == nil) {
					return xanErrCat("Type mismatch in make-", alStr(sn))
				} else {
					tr := xanResolveTpArgs(tps, alTail(ur), nil)
					if (alHead(tr) == nil) {
						return xanErrCat("Cannot infer type params for make-", alStr(sn))
					} else {
						targs := alTail(tr)
						tpBind := xanBindTparams(tps, targs, map[any]any{})
						fkr := xanVcFieldKinds(fspecs, xanGeSmap(genv), xanGeDmap(genv), tpBind, nil)
						if ((alHead(fkr) == nil) || (alHead(xanVcCheckArgKinds(aks, alTail(fkr), sn)) == nil)) {
							return xanErrCat("Field type mismatch in make-", alStr(sn))
						} else {
							rk := alCons(alSym("struct"), alCons(sn, targs))
							gs := xanFieldGuards(fspecs, tps, nil)
							ar := xanStApp(st, alCat("smake:", alStr(sn)), alCons(alSym("smake"), sn), aids, rk)
							return xanLetOk(
								(_ul(
									xanT14UtdInvArgs(
										aks,
										aids,
										st,
										alTail(fkr),
										xanGeSmap(genv),
										xanGeDmap(genv),
										alCat("make-", alStr(sn)),
									),
								))(
									cchk(func() any { if alEq(xanStMode(st), alSym("off")) { return xanVcContractGuardCheck(aks, alTail(fkr), gs, alCat("make-", alStr(sn))) }; return alCons(true, nil) }()),
									se(func() any { if alTruthy(xanAnyUtdP(aks)) { return xanStEvent(alTail(ar), alSym("make"), []any{alHead(ar)}) }; return alCons(true, alTail(ar)) }()),
									brng(
										xanVcGuardIntArgs(
											aids,
											aks,
											alTail(fkr),
											gs,
											intLo,
											intHi,
											xanStAddIntFacts(se, aids, aks),
											alCat("make-", alStr(sn), func() any { if alTruthy(isRaw) { return " i64 raw64" }; return " i64 fix61" }()),
										),
									),
									finv(xanT12ProveFieldInvs(fspecs, aids, aks, brng, genv, alCat("make-", alStr(sn)))),
								),
								xanVcEvalStructOp(sinfo, alTail(brs), genv, expK, alCons([]any{alHead(ar), rk, finv}, acc)),
							)
						}
					}
				}
			}
		} else if alEq(kind, alSym("get")) {
			if (!(xanProperListLen(aids) == 1)) {
				return xanErrCat("Struct accessor expects 1 arg for ", alStr(sn))
			} else {
				sk := xanStripUtd(nth(0, aks))
				sid := nth(0, aids)
				fidx := alAt(sinfo, 3)
				fty := alAt(sinfo, 4)
				if (!(pairp(sk) && alEq(alHead(sk), alSym("struct")) && alEq(alHead(alTail(sk)), sn))) {
					return xanErrCat("Struct accessor type mismatch for ", alStr(sn))
				} else {
					tpBind := xanBindTparams(tps, alTail(alTail(sk)), map[any]any{})
					fk := xanTypeKind(fty, xanGeSmap(genv), xanGeDmap(genv), tpBind)
					if (fk == nil) {
						return alCons(nil, "Could not resolve struct field type")
					} else {
						inContract := alEq(xanStMode(st), alSym("off"))
						checked := ((tps == nil) &&
							(!alTruthy(xanBoolOrOptBoolP(fk))) &&
							(!alTruthy(xanOptKindP(fk))) &&
							(!alTruthy(xanUnionKindP(fk))) &&
							(!alTruthy(xanTupleKindP(fk))) &&
							(!(alTruthy(xanUtdP(nth(0, aks))) &&
								alTruthy(xanT12KindHasInvP(fk, xanGeSmap(genv), xanGeDmap(genv))))))
						fieldGuarded := xanFieldTypeGuardedP(fty, tps)
						rk := func() any { if (alTruthy(checked) && (!alTruthy(inContract))) { return fk }; return xanUtdKind(fk) }()
						ar := xanStApp(
							st,
							alCat("sget:", alStr(sn), ":", alStr(fidx)),
							alCons(alSym("sget"), alCons(sn, fidx)),
							[]any{sid},
							fk,
						)
						gid := alHead(ar)
						s1 := alTail(ar)
						mayTrap := alOr(
							xanUtdP(nth(0, aks)),
							func() any {
								return alAnd(fieldGuarded, func() any { return (!alTruthy(isRaw)) })
							},
						)
						return xanLetOk(
							(s1e(func() any { if alTruthy(mayTrap) { return xanStEvent(s1, alCons(alSym("acc"), alCat(alStr(sn), ":", alStr(fidx))), []any{sid}) }; return alCons(true, s1) }()))(),
							func() any {
								s1b := func() any { if (alTruthy(checked) && alEq(fk, alSym("int")) && (!alTruthy(inContract))) { return xanStAssumeRange(s1e, gid, intLo, intHi) }; return s1e }()
								sd := alGet(alAt(s1b, 1), sid)
								s2 := func() any {
									if (alEq(alAt(sd, 0), alSym("app")) &&
										pairp(alAt(sd, 1)) &&
										alEq(alHead(alAt(sd, 1)), alSym("smake")) &&
										alEq(alTail(alAt(sd, 1)), sn)) {
										return xanT18LinkOptSmake(s1b, gid, nth(fidx, alAt(sd, 2)), fk)
									} else {
										return s1b
									}
								}()
								return xanLetOk(
									(asts(
										xanT12AccessorSts(
											func() any { if alTruthy(xanUtdP(nth(0, aks))) { return nil }; return fty }(),
											gid,
											rk,
											s2,
											genv,
										),
									))(),
									xanVcEvalStructOp(
										sinfo,
										alTail(brs),
										genv,
										expK,
										xanRevAppend(xanVcStsToBrs(asts, gid, rk, nil), acc),
									),
								)
							}(),
						)
					}
				}
			}
		} else if alEq(kind, alSym("with")) {
			return xanVcEvalStructWith(
				sinfo,
				brs,
				genv,
				expK,
				acc,
				aids,
				aks,
				st,
				sn,
				tps,
				fspecs,
				isRaw,
				intLo,
				intHi,
			)
		} else {
			return alCons(nil, "Unknown struct op")
		}
	}
}

// Symbolically evaluates one `S-with-f` updater branch for `xan-vc-eval-struct-op`, lowering it to `make-S` over the
// projected fields so every accessor keeps working.
func xanVcEvalStructWith(sinfo any, brs any, genv any, expK any, acc any, aids any, aks any, st any, sn any, tps any, fspecs any, isRaw any, intLo any, intHi any) any {
	if (!(xanProperListLen(aids) == 2)) {
		return xanErrCat("Struct updater expects 2 args for ", alStr(sn))
	} else {
		sk := xanStripUtd(nth(0, aks))
		sid := nth(0, aids)
		vid := nth(1, aids)
		vk := nth(1, aks)
		fidx := alAt(sinfo, 3)
		fty := alAt(sinfo, 4)
		if (!(pairp(sk) && alEq(alHead(sk), alSym("struct")) && alEq(alHead(alTail(sk)), sn))) {
			return xanErrCat("Struct updater type mismatch for ", alStr(sn))
		} else {
			tpBind := xanBindTparams(tps, alTail(alTail(sk)), map[any]any{})
			fk := xanTypeKind(fty, xanGeSmap(genv), xanGeDmap(genv), tpBind)
			fg := xanFieldTypeGuardedP(fty, tps)
			if ((fk == nil) || (!(alTruthy(xanKindGuardCompatP(vk, fk, true))))) {
				return xanErrCat("Struct updater value type mismatch for ", alStr(sn))
			} else {
				return xanLetOk(
					(_ul(
						xanT14UtdInvArgs(
							[]any{vk},
							[]any{vid},
							st,
							[]any{fk},
							xanGeSmap(genv),
							xanGeDmap(genv),
							alCat(alStr(sn), "-with"),
						),
					))(
						cchk(
							func() any {
								if alEq(xanStMode(st), alSym("off")) {
									return xanVcContractGuardCheck(
										[]any{nth(0, aks), vk},
										[]any{sk, fk},
										[]any{true, fg},
										alCat(stringDowncase(alStr(sn)), "-with-", alStr(alHead(nth(fidx, fspecs)))),
									)
								} else {
									return alCons(true, nil)
								}
							}(),
						),
						se(func() any { if (alTruthy(xanUtdP(nth(0, aks))) || alTruthy(xanUtdP(vk))) { return xanStEvent(st, alCons(alSym("with"), alCat(alStr(sn), ":", alStr(fidx))), []any{sid, vid}) }; return alCons(true, st) }()),
						brng(
							xanVcGuardIntArgs(
								[]any{vid},
								[]any{vk},
								[]any{fk},
								[]any{fg},
								intLo,
								intHi,
								se,
								alCat(alStr(sn), "-with i64", func() any { if alTruthy(isRaw) { return " raw64" }; return " fix61" }()),
							),
						),
						finv(
							xanT12ProveFieldInvs(
								[]any{nth(fidx, fspecs)},
								[]any{vid},
								[]any{vk},
								brng,
								genv,
								alCat(stringDowncase(alStr(sn)), "-with-", alStr(alHead(nth(fidx, fspecs)))),
							),
						),
						fr(xanVcBuildUpdatedFields(sn, fspecs, tpBind, sid, fidx, vid, 0, finv, genv, nil)),
					),
					func() any {
						fids := alHead(fr)
						s1 := alTail(fr)
						rk2 := func() any { if alTruthy(xanUtdP(nth(0, aks))) { return xanUtdKind(sk) }; return sk }()
						ar := xanStApp(s1, alCat("smake:", alStr(sn)), alCons(alSym("smake"), sn), fids, sk)
						return xanVcEvalStructOp(
							sinfo,
							alTail(brs),
							genv,
							expK,
							alCons([]any{alHead(ar), rk2, alTail(ar)}, acc),
						)
					}(),
				)
			}
		}
	}
}

// Build the field-ID vector for S-with-f(s, v) by projecting unchanged fields via sget and substituting v at fidx.
func xanVcBuildUpdatedFields(sn any, fspecs any, tpBind any, sid any, fidx any, vid any, cur any, st any, genv any, acc any) any {
	if (fspecs == nil) {
		return alCons(true, alCons(reverse(acc), st))
	} else if (cur == fidx) {
		return xanVcBuildUpdatedFields(
			sn,
			alTail(fspecs),
			tpBind,
			sid,
			fidx,
			vid,
			alWrap((cur + 1)),
			st,
			genv,
			alCons(vid, acc),
		)
	} else {
		fk := xanTypeKind(alTail(alHead(fspecs)), xanGeSmap(genv), xanGeDmap(genv), tpBind)
		if (fk == nil) {
			return alCons(nil, "Could not resolve struct field type")
		} else {
			ar := xanStApp(
				st,
				alCat("sget:", alStr(sn), ":", alStr(cur)),
				alCons(alSym("sget"), alCons(sn, cur)),
				[]any{sid},
				fk,
			)
			return xanVcBuildUpdatedFields(
				sn,
				alTail(fspecs),
				tpBind,
				sid,
				fidx,
				vid,
				alWrap((cur + 1)),
				alTail(ar),
				genv,
				alCons(alHead(ar), acc),
			)
		}
	}
}

// Instantiate a monomorphic or polymorphic function signature against call-site argument and expected return kinds.
func xanVcInstFnSig(sig any, aks any, expK any, smap any, dmap any, fname any) any {
	fnTps := alAt(sig, 8)
	if (fnTps == nil) {
		return alCons(true, []any{alAt(sig, 1), alAt(sig, 2), nil})
	} else {
		ptypes := alAt(sig, 9)
		retTy := alAt(sig, 10)
		tpSet := xanModBindSyms(fnTps, map[any]any{})
		ur0 := xanUnifyList(ptypes, aks, tpSet, map[any]any{})
		if (alHead(ur0) == nil) {
			return xanErrCat("Type mismatch in polymorphic call to ", alStr(fname))
		} else {
			ur1 := func() any { if (!(expK == nil)) { return xanUnifyOne(retTy, expK, tpSet, alTail(ur0)) }; return ur0 }()
			if (alHead(ur1) == nil) {
				return xanErrCat("Return type mismatch in polymorphic call to ", alStr(fname))
			} else {
				tr := xanResolveTpArgs(fnTps, xanT12BindLengthTps(ptypes, retTy, fnTps, alTail(ur1)), nil)
				if (alHead(tr) == nil) {
					return xanErrCat("Cannot infer type parameters in call to ", alStr(fname))
				} else if alTruthy(xanT12KindsHaveRefP(alTail(tr))) {
					return xanErrCat("Cannot instantiate polymorphic function with refined type argument: ", alStr(fname))
				} else {
					tpBind := xanBindTparams(fnTps, alTail(tr), map[any]any{})
					pkr := xanTypedParamKindsIn(ptypes, smap, dmap, tpBind, nil)
					rk := xanTypeKind(retTy, smap, dmap, tpBind)
					if ((alHead(pkr) == nil) || (rk == nil)) {
						return xanErrCat("Could not instantiate polymorphic signature of ", alStr(fname))
					} else {
						return alCons(true, []any{alTail(pkr), rk, tpBind})
					}
				}
			}
		}
	}
}

// Contracts never run, so a call inside a requires/ensures/decreases/law predicate must not lean on its parameter guards:
// an unvalidated argument for a runtime-guarded (non-bool, non-any) parameter fails closed instead of being assumed.
func xanVcContractGuardCheck(aks any, pkinds any, gs any, fname any) any {
	if ((aks == nil) || (pkinds == nil) || (gs == nil)) {
		return alCons(true, nil)
	} else if (alTruthy(alHead(gs)) &&
		alTruthy(xanUtdP(alHead(aks))) &&
		(!(alEq(alHead(pkinds), alSym("any")))) &&
		(!alTruthy(xanBoolOrOptBoolP(alHead(pkinds))))) {
		return alCons(nil, alCat("Contract calls ", alStr(fname), " with an unvalidated argument for a runtime-guarded parameter; ", "contracts never run that guard, so the call is unmodeled (validate the value first)"))
	} else {
		return xanVcContractGuardCheck(alTail(aks), alTail(pkinds), alTail(gs), fname)
	}
}

// User Function Call Evaluator (Preconditions, Termination, IH / Non-Rec Inlining)
func xanVcEvalFnCall(fname any, brs any, genv any, expK any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		aids := alAt(b, 0)
		aks := alAt(b, 1)
		st0 := alAt(b, 2)
		sig := alGet(xanGeTsigs(genv), fname)
		pnames := alAt(sig, 0)
		formalRetK := alAt(sig, 2)
		reqs := alAt(sig, 3)
		ens := alAt(sig, 4)
		decs := alAt(sig, 5)
		isRec := alAt(sig, 6)
		return xanLetOk(
			(inst(xanVcInstFnSig(sig, aks, expK, xanGeSmap(genv), xanGeDmap(genv), fname)))(),
			func() any {
				pkinds := alAt(inst, 0)
				rawRetK := alAt(inst, 1)
				retK := xanUnwrapSingleVal(rawRetK)
				instTpBind := alAt(inst, 2)
				gCall := func() any {
					if alHas(xanGeFnmap(genv), fname) {
						dc := alGet(xanGeFnmap(genv), fname)
						otctx := xanGeTctx(genv)
						ntctx := []any{
							alAt(otctx, 0),
							alAt(otctx, 1),
							instTpBind,
							xanModBindSyms(alAt(dc, 10), map[any]any{}),
							xanModBindSyms(alAt(dc, 11), map[any]any{}),
						}
						return xanGeWithInline(genv, xanGeIdepth(genv), ntctx)
					} else {
						return xanGeWithScope(genv, xanGeIdepth(genv), instTpBind)
					}
				}()
				gs := xanSigParamGuards(sig)
				retGuarded := ((!alTruthy(xanSigRetBareTparamP(sig))) && (!alTruthy(xanValuesKindP(formalRetK))))
				resK := xanUnwrapSingleVal(xanMarkPolyRetKind(alAt(sig, 10), rawRetK, alAt(sig, 8)))
				inContract := alEq(xanStMode(st0), alSym("off"))
				boolNtId := alAnd(
					alHas(xanGeFnmap(genv), fname),
					func() any {
						return xanVcBoolNtIdBodyP(alAt(alGet(xanGeFnmap(genv), fname), 9))
					},
				)
				outK := func() any {
					if ((alTruthy(inContract) && (!alTruthy(xanValuesKindP(resK)))) ||
						(alTruthy(boolNtId) && (!alTruthy(xanValuesKindP(resK))))) {
						return xanUtdKind(resK)
					} else {
						return resK
					}
				}()
				return xanLetOk(
					(cAr(xanT18CheckContainerArgs(aids, aks, pkinds, st0, gCall, fname, nil)))(),
					func() any {
						st0_2 := alHead(cAr)
						aks_2 := alTail(cAr)
						return xanLetOk(
							(tchk(xanVcCheckArgKinds(aks_2, pkinds, fname)))(
								_ul(
									xanT14UtdInvArgs(
										aks_2,
										aids,
										st0_2,
										pkinds,
										xanGeSmap(genv),
										xanGeDmap(genv),
										alCat("call to ", alStr(fname)),
									),
								),
								cchk(func() any { if alTruthy(inContract) { return xanVcContractGuardCheck(aks_2, pkinds, xanSigParamGuardedP(sig), fname) }; return alCons(true, nil) }()),
								stA0(
									xanVcGuardIntArgs(
										aids,
										aks_2,
										pkinds,
										gs,
										xanFxMin(),
										xanFxMax(),
										st0_2,
										alCat("call to ", alStr(fname), " i64 arg fix61"),
									),
								),
								stA(func() any { if (instTpBind == nil) { return alCons(true, stA0) }; return xanT12ProveSymsetArgs(aids, aks_2, pkinds, stA0, gCall, fname) }()),
							),
							func() any {
								cenv := xanVcBindCallEnv(pnames, aids, aks_2, pkinds, gs, map[any]any{})
								return xanLetOk(
									(st1r(xanVcProvePredsOnSt(reqs, cenv, xanStEvOff(stA), gCall, alCat("requires of ", alStr(fname)))))(),
									func() any {
										st1 := xanStEvRestore(st1r, stA)
										if alEq(fname, xanGeCurFn(genv)) {
											return xanLetOk(
												(s3r(
													func() any {
														if (!(xanGeCurDecs(genv) == nil)) {
															return xanLetOk(
																(mr(xanVcEvalMeasures(decs, cenv, xanStEvOff(st1), gCall, nil)))(),
																func() any {
																	argDecs := alHead(mr)
																	s2 := alTail(mr)
																	return xanLetOk(
																		(nn1(xanVcProveAllNonneg(xanGeCurDecs(genv), s2, "decreases current")))(nn2(xanVcProveAllNonneg(argDecs, nn1, "decreases recursive"))),
																		xanVcProveLexDec(xanGeCurDecs(genv), argDecs, nn2),
																	)
																}(),
															)
														} else {
															return xanVcProveAdtDec(xanGeCurAdts(genv), aids, st1)
														}
													}(),
												))(),
												func() any {
													s3 := xanStEvRestore(s3r, st1)
													ar := xanStApp(s3, alCat("fn:", alStr(fname)), alCons(alSym("fn"), fname), aids, retK)
													rid := alHead(ar)
													return xanLetOk(
														(s4e(xanStEvent(alTail(ar), alCons(alSym("call"), alStr(fname)), aids)))(),
														func() any {
															s4 := func() any {
																if alTruthy(inContract) {
																	return s4e
																} else if alEq(xanUnwrapSingleVal(formalRetK), alSym("int")) {
																	return xanStAssumeRange(s4e, rid, xanFxMin(), xanFxMax())
																} else if (alTruthy(retGuarded) && alTruthy(xanTupleKindP(resK))) {
																	return xanStAssumeTupleLen(s4e, rid, resK)
																} else {
																	return s4e
																}
															}()
															ihEnv := alPut(cenv, alSym("result"), alCons(rid, resK))
															return xanLetOk(
																(ihr(
																	xanVcAssumePreds(
																		func() any { if alTruthy(inContract) { return nil }; return ens }(),
																		ihEnv,
																		[]any{xanStEvOff(s4)},
																		gCall,
																	),
																))(),
																xanVcEvalFnCall(
																	fname,
																	alTail(brs),
																	genv,
																	expK,
																	xanRevAppend(xanVcStsToBrs(xanStEvRestoreList(ihr, s4, nil), rid, outK, nil), acc),
																),
															)
														}(),
													)
												}(),
											)
										} else if ((!alTruthy(isRec)) && (xanGeIdepth(genv) < 4) && alHas(xanGeFnmap(genv), fname)) {
											d := alGet(xanGeFnmap(genv), fname)
											genvIn := xanGeWithInline(gCall, alWrap((xanGeIdepth(genv) + 1)), xanGeTctx(gCall))
											return xanLetOk(
												(ir(xanVcEvalProgn(alAt(d, 9), cenv, st1, genvIn, retK)))(gr(xanVcGuardRetBrs(ir, retK, retGuarded, nil))),
												xanVcEvalFnCall(fname, alTail(brs), genv, expK, xanRevAppend(gr, acc)),
											)
										} else {
											ar := xanStApp(st1, alCat("fn:", alStr(fname)), alCons(alSym("fn"), fname), aids, retK)
											rid := alHead(ar)
											return xanLetOk(
												(s2e(xanStEvent(alTail(ar), alCons(alSym("call"), alStr(fname)), aids)))(),
												func() any {
													s2 := func() any {
														if alTruthy(inContract) {
															return s2e
														} else if alEq(xanUnwrapSingleVal(formalRetK), alSym("int")) {
															return xanStAssumeRange(s2e, rid, xanFxMin(), xanFxMax())
														} else if (alTruthy(retGuarded) && alTruthy(xanTupleKindP(resK))) {
															return xanStAssumeTupleLen(s2e, rid, resK)
														} else {
															return s2e
														}
													}()
													eEnv := alPut(cenv, alSym("result"), alCons(rid, resK))
													return xanLetOk(
														(er(
															xanVcAssumePreds(
																func() any { if alTruthy(inContract) { return nil }; return ens }(),
																eEnv,
																[]any{xanStEvOff(s2)},
																gCall,
															),
														))(),
														xanVcEvalFnCall(
															fname,
															alTail(brs),
															genv,
															expK,
															xanRevAppend(xanVcStsToBrs(xanStEvRestoreList(er, s2, nil), rid, outK, nil), acc),
														),
													)
												}(),
											)
										}
									}(),
								)
							}(),
						)
					}(),
				)
			}(),
		)
	}
}

// Allocate fresh symbolic variables for a function's or lambda's parameters with per-param runtime-guard flags;
// unguarded (bare lambda) and bool/(? bool) parameters are bound as unvalidated (utd) without fix61/tuple assumptions.
func xanVcAllocParamsG(pnames any, pkinds any, pguards any, idx any, st any, env any, pids any, adtPs any, boundI64P any) any {
	if (pnames == nil) {
		return []any{st, env, reverse(pids), reverse(adtPs)}
	} else {
		pn := alHead(pnames)
		pk := alHead(pkinds)
		pg := func() any { if pairp(pguards) { return alHead(pguards) }; return true }()
		nextPgs := func() any { if pairp(pguards) { return alTail(pguards) }; return nil }()
		ar := xanStAllocFresh(st, []any{alSym("var"), alStr(pn), xanT12TermKindView(xanStripUtd(pk))})
		vid := alHead(ar)
		s1 := func() any {
			if (alTruthy(pg) && alTruthy(boundI64P) && alEq(pk, alSym("int"))) {
				return xanStAssumeRange(alTail(ar), vid, xanFxMin(), xanFxMax())
			} else if (alTruthy(pg) && alTruthy(xanTupleKindP(pk))) {
				return xanStAssumeTupleLen(alTail(ar), vid, pk)
			} else {
				return alTail(ar)
			}
		}()
		bk := func() any {
			if (!alTruthy(pg)) {
				return xanUtdKind(pk)
			} else if (alTruthy(xanBoolOrOptBoolP(pk)) || alTruthy(xanKindHasAnyP(pk))) {
				return xanUtdKind(pk)
			} else {
				return pk
			}
		}()
		nadt := func() any { if (alTruthy(pg) && pairp(pk) && alEq(alHead(pk), alSym("data"))) { return alCons(alCons(idx, vid), adtPs) }; return adtPs }()
		return xanVcAllocParamsG(
			alTail(pnames),
			alTail(pkinds),
			nextPgs,
			alWrap((idx + 1)),
			s1,
			alPut(env, pn, alCons(vid, bk)),
			alCons(vid, pids),
			nadt,
			boundI64P,
		)
	}
}

// Allocate fresh symbolic variables for a function's parameters, assuming fix61 bounds on i64 and exact vlen on tuples;
// `bool` and `(? bool)` parameters are never canonicalized at entry, so they are bound as unvalidated (V-04/H2).
func xanVcAllocParams(pnames any, pkinds any, idx any, st any, env any, pids any, adtPs any, boundI64P any) any {
	return xanVcAllocParamsG(pnames, pkinds, nil, idx, st, env, pids, adtPs, boundI64P)
}

// Discharge return compatibility and fix61 bounds across all slots of a multi-value (values T1 ... TN) return.
// Only guarded lambda `-> (values ...)` may promote `(utd . int)` via its runtime slot guard (a logged or justified 'fix
// trap event; any other checked slot's guard on an unvalidated value is a trap event too); unguarded
// `def -> (values ...)` rejects unvalidated slots.
func xanVcCheckValuesRetRanges(aids any, aks any, rks any, guardedRetP any, st any, nm any) any {
	if ((aids == nil) && (rks == nil)) {
		return alCons(true, st)
	} else if ((aids == nil) || (rks == nil)) {
		return alCons(nil, alCat("Return values arity mismatch in ", nm))
	} else {
		aid := alHead(aids)
		ak := alHead(aks)
		rk := alHead(rks)
		if (!(alTruthy(xanKindGuardCompatP(ak, rk, nil)))) {
			return alCons(nil, alCat("Return values slot type mismatch in ", nm, ": expected ", alStr(rk), ", got ", alStr(ak)))
		} else if (alTruthy(xanKindOptOrUnionHasIntP(rk)) && alTruthy(xanUtdP(ak))) {
			return alCons(nil, alCat("Unvalidated value cannot be returned as ", alStr(rk), " in ", nm))
		} else if ((guardedRetP == nil) && alTruthy(xanUtdP(ak))) {
			return alCons(nil, alCat("Unvalidated value cannot be returned in unguarded (values ...) slot in ", nm))
		} else {
			return xanLetOk(
				(s1(
					func() any {
						if (alTruthy(guardedRetP) && alEq(rk, alSym("int")) && alTruthy(xanUtdP(ak))) {
							return xanLetOk(
								(se(xanStEvent(st, alSym("fix"), []any{aid})))(),
								alCons(true, xanStAssumeRange(se, aid, xanFxMin(), xanFxMax())),
							)
						} else if (alTruthy(guardedRetP) &&
							alTruthy(xanUtdP(ak)) &&
							(!(alEq(rk, alSym("any")))) &&
							(!alTruthy(xanBoolOrOptBoolP(rk)))) {
							return xanStEvent(st, xanEvGuardKind(rk), []any{aid})
						} else if (alEq(ak, alSym("int")) && (alEq(rk, alSym("int")) || alTruthy(xanKindOptOrUnionHasIntP(rk)))) {
							return xanVcProveRange(st, aid, xanFxMin(), xanFxMax(), alCat("return values i64 fix61 in ", nm))
						} else {
							return alCons(true, st)
						}
					}(),
				))(),
				xanVcCheckValuesRetRanges(alTail(aids), alTail(aks), alTail(rks), guardedRetP, s1, nm),
			)
		}
	}
}

// Check return type, fix61 return bounds and ensures on every exit branch; rejects ensures on multi-value returns.
func xanVcCheckEnsuresOnBrs(brs any, retK any, ens any, baseEnv any, genv any, nm any, allowBoolId any, vcAcc any, certAcc any) any {
	if (brs == nil) {
		return alCons(true, alCons(vcAcc, certAcc))
	} else {
		b := alHead(brs)
		rid := alAt(b, 0)
		rk := alAt(b, 1)
		st := alAt(b, 2)
		effRet := xanUnwrapSingleVal(retK)
		guardedRetP := (!alTruthy(xanValuesKindP(retK)))
		return xanLetOk(
			(cRr(xanT18CheckContainerRet(rid, rk, retK, st, genv, alStr(nm))))(stR(xanVcCheckRetValueEx(rid, alTail(cRr), retK, guardedRetP, allowBoolId, alHead(cRr), alStr(nm)))),
			func() any {
				if (ens == nil) {
					return xanVcCheckEnsuresOnBrs(
						alTail(brs),
						retK,
						ens,
						baseEnv,
						genv,
						nm,
						allowBoolId,
						alWrap((vcAcc + alAt(stR, 6))),
						alWrap((certAcc + alAt(stR, 7))),
					)
				} else if alTruthy(xanMultiValuesKindP(effRet)) {
					return alCons(nil, alCat("Verification error in ", alStr(nm), ": ensures is not supported on multi-value (values ...) return"))
				} else {
					resEnvK := func() any {
						if (alTruthy(xanOptKindP(effRet)) &&
							(alEq(rk, alSym("null")) || alTruthy(xanNonnullValidatedKindP(rk)))) {
							return rk
						} else if (alTruthy(xanUnionKindP(effRet)) && (!alTruthy(xanUtdP(rk)))) {
							return rk
						} else {
							return effRet
						}
					}()
					eenv := alPut(baseEnv, alSym("result"), alCons(rid, resEnvK))
					return xanLetOk(
						(sf(xanVcProvePredsOnSt(ens, eenv, xanStEvOff(stR), genv, alCat("ensures in ", alStr(nm)))))(),
						xanVcCheckEnsuresOnBrs(
							alTail(brs),
							retK,
							ens,
							baseEnv,
							genv,
							nm,
							allowBoolId,
							alWrap((vcAcc + alAt(sf, 6))),
							alWrap((certAcc + alAt(sf, 7))),
						),
					)
				}
			}(),
		)
	}
}

// Progressively assume requires predicates across (env . state) pairs while narrowing non-null (? T) vars.
func xanVcAssumePredsEsts(preds any, ests any, genv any) any {
	if (preds == nil) {
		return alCons(true, ests)
	} else {
		return xanLetOk(
			(r(xanVcCondMapEsts(alHead(preds), ests, genv, nil, nil)))(),
			xanVcAssumePredsEsts(alTail(preds), alHead(r), genv),
		)
	}
}

// Evaluate a function's own `requires` clauses as a contract (mode 'off: no guard is assumed and no trap event is
// logged, since compiled code never runs them), then reset every resulting (env . state) pair to an empty trap-event log
// in normal mode, so the body (or each --equiv-orig pass) starts from the facts alone and never from a requires event.
func xanVcAssumeRequiresEsts(reqs any, env0 any, st any, genv any) any {
	return xanLetOk(
		(ests(xanVcAssumePredsEsts(reqs, []any{alCons(env0, xanStEvOff(st))}, genv)))(),
		alCons(true, xanStEvResetEsts(ests, nil)),
	)
}

// Verify a single typed defun -> (cons t (vec has-spec vc-cnt cert-cnt)) | (cons nil err)
func xanVcVerifyTypedDefun(d any, sig any, smap any, dmap any, vmap any, fnmap any, tsigs any, cg any, sopmap any, tmap any, normAmap any) any {
	nm := alAt(d, 0)
	pnames := alAt(sig, 0)
	pkinds := alAt(sig, 1)
	retK := alAt(sig, 2)
	reqs := alAt(sig, 3)
	ens := alAt(sig, 4)
	decs := alAt(sig, 5)
	isRec := alAt(sig, 6)
	inMut := alAt(sig, 7)
	fnTps := alAt(d, 10)
	fnEps := alAt(d, 11)
	bnd := xanModBindSyms(pnames, map[any]any{})
	ebnd := alPut(bnd, alSym("result"), true)
	cCalls := xanCollectCallsList(
		reqs,
		fnmap,
		bnd,
		xanCollectCallsList(ens, fnmap, ebnd, xanCollectCallsList(decs, fnmap, bnd, nil)),
	)
	if (alTruthy(isRec) && alTruthy(inMut)) {
		return alCons(nil, alCat("Verification error in ", alStr(nm), ": mutually recursive typed function is not supported"))
	} else if (alTruthy(isRec) && (decs == nil) && (!alTruthy(xanHasAdtKindP(pkinds)))) {
		return alCons(nil, alCat("Verification error in ", alStr(nm), ": recursive typed function requires (decreases ...) or ADT structural param"))
	} else if alTruthy(member(nm, cCalls)) {
		return alCons(nil, alCat("Verification error in ", alStr(nm), ": function cannot call itself (or mutual cycle) inside requires/ensures/decreases"))
	} else {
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
		g0 := []any{smap, dmap, vmap, fnmap, tsigs, cg, nm, pids, nil, adtPs, 0, sopmap, tctx}
		return xanLetOk(
			(reqEsts(xanVcAssumeRequiresEsts(reqs, env0, st1, gCt)))(),
			func() any { if (reqEsts == nil) { return alCons(nil, alCat("Verification error in ", alStr(nm), ": requires precondition is unsatisfiable (vacuous contract rejected)")) }; return xanVcVerifyDefunOnReqSts(d, sig, reqEsts, g0, gCt, decs, ens, retK, 0, 0) }(),
		)
	}
}

// Return true if any parameter kind in a list is an ADT ('data) eligible for structural recursion.
func xanHasAdtKindP(ks any) any {
	if (ks == nil) {
		return nil
	} else if (pairp(alHead(ks)) && alEq(alHead(alHead(ks)), alSym("data"))) {
		return true
	} else {
		return xanHasAdtKindP(alTail(ks))
	}
}

// Evaluate entry decreases measures, symbolically run a defun body, and prove ensures over each requires branch.
func xanVcVerifyDefunOnReqSts(d any, sig any, reqEsts any, g0 any, gCt any, decs any, ens any, retK any, vcAcc any, certAcc any) any {
	if (reqEsts == nil) {
		return alCons(true, []any{((!(alAt(sig, 3) == nil)) || (!(ens == nil)) || (!(decs == nil))), vcAcc, certAcc})
	} else {
		nm := alAt(d, 0)
		es := alHead(reqEsts)
		env0 := alHead(es)
		st := alTail(es)
		return xanLetOk(
			(mr(func() any { if (!(decs == nil)) { return xanVcEvalMeasures(decs, env0, xanStEvOff(st), gCt, nil) }; return alCons(true, alCons(nil, st)) }()))(
				stM0(func() any { if (decs == nil) { return alCons(true, alTail(mr)) }; return xanVcProveEntryMeasures(decs, env0, alTail(mr), gCt, nm) }()),
				stM(alCons(true, xanStEvRestore(stM0, st))),
			),
			func() any {
				curDecs := alHead(mr)
				g1 := []any{
					alAt(g0, 0),
					alAt(g0, 1),
					alAt(g0, 2),
					alAt(g0, 3),
					alAt(g0, 4),
					alAt(g0, 5),
					alAt(g0, 6),
					alAt(g0, 7),
					curDecs,
					alAt(g0, 9),
					0,
					alAt(g0, 11),
					alAt(g0, 12),
				}
				return xanLetOk(
					(br(xanVcEvalProgn(alAt(d, 9), env0, stM, g1, retK)))(er(xanVcCheckEnsuresOnBrs(br, retK, ens, env0, gCt, nm, xanVcBoolNtIdBodyP(alAt(d, 9)), 0, 0))),
					xanVcVerifyDefunOnReqSts(
						d,
						sig,
						alTail(reqEsts),
						g0,
						gCt,
						decs,
						ens,
						retK,
						alWrap((vcAcc + alHead(er))),
						alWrap((certAcc + alTail(er))),
					),
				)
			}(),
		)
	}
}

// Safety check for untyped pure functions (strict fail-closed whitelist: rejects trapping ops,
// unproved arithmetic/vec/fx ops, bare nullary ADTs, non-values bind, non-exhaustive match,
// recursion, and calls to typed/contracted functions)
// Remove shadowed variable names from the untyped safety checker's constant-vector environment.
func xanDelSyms(syms any, env any) any {
	if (syms == nil) {
		return env
	} else {
		return xanDelSyms(alTail(syms), alDel(env, alHead(syms)))
	}
}

// Recognize a constant (f64 <number>) literal form in the untyped safety checker.
func xanUntypedF64LitP(e any) any {
	return alAnd(
		pairp(e),
		func() any {
			return alAnd(
				xanProperListP(e),
				func() any {
					return (alEq(alHead(e), alSym("f64")) &&
						(xanProperListLen(alTail(e)) == 1) &&
						numberp(alHead(alTail(e))))
				},
			)
		},
	)
}

// Verify a compile-time constant vector element satisfies its typed-vector domain in untyped code.
func xanUntypedElemConstOkP(vt any, e any) any {
	if alEq(vt, alSym("u8vec")) {
		return (numberp(e) && (e >= 0) && (e <= 255))
	} else if alEq(vt, alSym("i32vec")) {
		return (numberp(e) && (e >= xanI32Min()) && (e <= xanI32Max()))
	} else if alEq(vt, alSym("i64vec")) {
		return (numberp(e) && (e >= xanI64RawMin()) && (e <= xanI64RawMax()))
	} else if (alEq(vt, alSym("f32vec")) || alEq(vt, alSym("f64vec"))) {
		return alOr(numberp(e), func() any { return xanUntypedF64LitP(e) })
	} else {
		return nil
	}
}

// Verify every constant element in a literal list fits its target typed-vector domain.
func xanUntypedElemListOkP(vt any, xs any) any {
	if (xs == nil) {
		return true
	} else if alTruthy(xanUntypedElemConstOkP(vt, alHead(xs))) {
		return xanUntypedElemListOkP(vt, alTail(xs))
	} else {
		return nil
	}
}

// Return true if a literal is an integer within signed 61-bit fixnum bounds.
func xanUntypedIsFxLit(x any) any {
	return (numberp(x) && (x >= xanFxMin()) && (x <= xanFxMax()))
}

// Check that every argument in a list is a provably safe integer-constant expression.
func xanUntypedIntConstListP(xs any) any {
	if (xs == nil) {
		return true
	} else if alTruthy(xanUntypedIntConstExprP(alHead(xs))) {
		return xanUntypedIntConstListP(alTail(xs))
	} else {
		return nil
	}
}

// Check that an untyped arithmetic expression consists solely of integer constants with non-zero divisors.
func xanUntypedIntConstExprP(e any) any {
	if numberp(e) {
		return true
	} else if (pairp(e) && alTruthy(xanProperListP(e)) && symbolp(alHead(e))) {
		hd := alHead(e)
		args := alTail(e)
		alen := xanProperListLen(alTail(e))
		if ((alEq(hd, alSym("+")) || alEq(hd, alSym("*"))) && (alen >= 2)) {
			return xanUntypedIntConstListP(args)
		} else if (alEq(hd, alSym("-")) && ((alen == 1) || (alen == 2))) {
			return xanUntypedIntConstListP(args)
		} else if ((alEq(hd, alSym("/")) || alEq(hd, alSym("mod"))) &&
			(alen == 2) &&
			numberp(nth(1, args)) &&
			(!(nth(1, args) == 0))) {
			return xanUntypedIntConstExprP(nth(0, args))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Verify that a fixnum operation in untyped code operates on constant fixnums with no overflow or div-by-zero.
func xanUntypedFxConstOkP(op any, args any) any {
	if (!(xanProperListLen(args) == 2)) {
		return nil
	} else {
		a := nth(0, args)
		b := nth(1, args)
		if (!(alTruthy(xanUntypedIsFxLit(a)) && alTruthy(xanUntypedIsFxLit(b)))) {
			return nil
		} else if alEq(op, alSym("fx+")) {
			return xanUntypedIsFxLit((a + b))
		} else if alEq(op, alSym("fx-")) {
			return xanUntypedIsFxLit((a - b))
		} else if alEq(op, alSym("fx*")) {
			return xanUntypedIsFxLit((a * b))
		} else if alEq(op, alSym("fx/")) {
			return alAnd((!(b == 0)), func() any { return xanUntypedIsFxLit(alDiv(a, b)) })
		} else if alEq(op, alSym("fxmod")) {
			return alAnd((!(b == 0)), func() any { return xanUntypedIsFxLit(alMod(a, b)) })
		} else if (alEq(op, alSym("fx<")) ||
			alEq(op, alSym("fx<=")) ||
			alEq(op, alSym("fx>")) ||
			alEq(op, alSym("fx>=")) ||
			alEq(op, alSym("fx=")) ||
			alEq(op, alSym("fxand")) ||
			alEq(op, alSym("fxor")) ||
			alEq(op, alSym("fxxor"))) {
			return true
		} else if alEq(op, alSym("fxshl")) {
			return alAnd(
				(b >= 0),
				func() any {
					return alAnd((b <= 60), func() any { return xanUntypedIsFxLit((a * xanPow2Loop(b, 1))) })
				},
			)
		} else if alEq(op, alSym("fxshr")) {
			return ((b >= 0) && (b <= 60))
		} else {
			return nil
		}
	}
}

// Recognize any i64-vec-*, i32-vec-*, u8-vec-*, f32-vec-*, or f64-vec-* operator name.
func xanIsTypedVecOpP(hd any) any {
	s := stringDowncase(alStr(hd))
	return alOr(
		xanStrStartsWithP(s, "i64-vec-"),
		func() any {
			return alOr(
				xanStrStartsWithP(s, "i32-vec-"),
				func() any {
					return alOr(
						xanStrStartsWithP(s, "u8-vec-"),
						func() any {
							return alOr(xanStrStartsWithP(s, "f32-vec-"), func() any { return xanStrStartsWithP(s, "f64-vec-") })
						},
					)
				},
			)
		},
	)
}

// Returns (cons vec-kind len) or nil
func xanUntypedConstVecInfo(expr any, env map[AlSym]any) any {
	if symbolp(expr) {
		return alMapGetOr(env, expr, nil)
	} else if (pairp(expr) && alTruthy(xanProperListP(expr)) && symbolp(alHead(expr))) {
		hd := alHead(expr)
		args := alTail(expr)
		if ((alEq(hd, alSym("i64-vec-make")) ||
				alEq(hd, alSym("i32-vec-make")) ||
				alEq(hd, alSym("u8-vec-make")) ||
				alEq(hd, alSym("f32-vec-make")) ||
				alEq(hd, alSym("f64-vec-make"))) &&
			(xanProperListLen(args) == 2)) {
			vt := func() any {
				__xar_case_k := hd
				switch __xar_case_k {
				case alSym("i64-vec-make"):
					return alSym("i64vec")
				case alSym("i32-vec-make"):
					return alSym("i32vec")
				case alSym("u8-vec-make"):
					return alSym("u8vec")
				case alSym("f32-vec-make"):
					return alSym("f32vec")
				default:
					return alSym("f64vec")
				}
			}()
			n := nth(0, args)
			v := nth(1, args)
			if (numberp(n) && (n >= 0) && (n <= xanVcVecCapFor(vt)) && alTruthy(xanUntypedElemConstOkP(vt, v))) {
				return alCons(vt, n)
			} else {
				return nil
			}
		} else if ((alEq(hd, alSym("i64-vec-set")) ||
				alEq(hd, alSym("i32-vec-set")) ||
				alEq(hd, alSym("u8-vec-set")) ||
				alEq(hd, alSym("f32-vec-set")) ||
				alEq(hd, alSym("f64-vec-set"))) &&
			(xanProperListLen(args) == 3)) {
			want := func() any {
				__xar_case_k := hd
				switch __xar_case_k {
				case alSym("i64-vec-set"):
					return alSym("i64vec")
				case alSym("i32-vec-set"):
					return alSym("i32vec")
				case alSym("u8-vec-set"):
					return alSym("u8vec")
				case alSym("f32-vec-set"):
					return alSym("f32vec")
				default:
					return alSym("f64vec")
				}
			}()
			vi := xanUntypedConstVecInfo(alHead(args), env)
			if ((!(vi == nil)) && alEq(alHead(vi), want)) {
				return vi
			} else {
				return nil
			}
		} else if ((alEq(hd, alSym("i64-vec-from-list")) ||
				alEq(hd, alSym("i32-vec-from-list")) ||
				alEq(hd, alSym("u8-vec-from-list")) ||
				alEq(hd, alSym("f32-vec-from-list")) ||
				alEq(hd, alSym("f64-vec-from-list"))) &&
			(xanProperListLen(args) == 1)) {
			vt := func() any {
				__xar_case_k := hd
				switch __xar_case_k {
				case alSym("i64-vec-from-list"):
					return alSym("i64vec")
				case alSym("i32-vec-from-list"):
					return alSym("i32vec")
				case alSym("u8-vec-from-list"):
					return alSym("u8vec")
				case alSym("f32-vec-from-list"):
					return alSym("f32vec")
				default:
					return alSym("f64vec")
				}
			}()
			a := alHead(args)
			els := func() any {
				if (pairp(a) && alEq(alHead(a), alSym("quote")) && alTruthy(xanProperListP(alHead(alTail(a))))) {
					return alHead(alTail(a))
				} else if (pairp(a) && alEq(alHead(a), alSym("list")) && alTruthy(xanProperListP(alTail(a)))) {
					return alTail(a)
				} else {
					return alSym("bad")
				}
			}()
			if ((!(alEq(els, alSym("bad")))) &&
				(xanProperListLen(els) <= xanVcVecCapFor(vt)) &&
				alTruthy(xanUntypedElemListOkP(vt, els))) {
				return alCons(vt, xanProperListLen(els))
			} else {
				return nil
			}
		} else if ((alEq(hd, alSym("i32-vec-add")) ||
				alEq(hd, alSym("f32-vec-add")) ||
				alEq(hd, alSym("f64-vec-add"))) &&
			(xanProperListLen(args) == 2)) {
			want := func() any {
				__xar_case_k := hd
				switch __xar_case_k {
				case alSym("i32-vec-add"):
					return alSym("i32vec")
				case alSym("f32-vec-add"):
					return alSym("f32vec")
				default:
					return alSym("f64vec")
				}
			}()
			v1 := xanUntypedConstVecInfo(nth(0, args), env)
			v2 := xanUntypedConstVecInfo(nth(1, args), env)
			if ((!(v1 == nil)) &&
				(!(v2 == nil)) &&
				alEq(alHead(v1), want) &&
				alEq(alHead(v2), want) &&
				(alTail(v1) == alTail(v2))) {
				return v1
			} else {
				return nil
			}
		} else if ((alEq(hd, alSym("f32-vec-scale")) || alEq(hd, alSym("f64-vec-scale"))) &&
			(xanProperListLen(args) == 2)) {
			want := func() any { if alEq(hd, alSym("f32-vec-scale")) { return alSym("f32vec") }; return alSym("f64vec") }()
			vi := xanUntypedConstVecInfo(nth(0, args), env)
			k := nth(1, args)
			if ((!(vi == nil)) && alEq(alHead(vi), want) && alTruthy(xanUntypedF64LitP(k))) {
				return vi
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

// Require untyped match expressions to include at least one unguarded irrefutable catch-all clause.
func xanUntypedMatchHasCatchallP(cls any, vmap any) any {
	if (cls == nil) {
		return nil
	} else {
		sr := xanSplitMatchClause(alHead(cls))
		if (alTruthy(alAt(sr, 0)) &&
			(!(alTruthy(alAt(sr, 2)))) &&
			alTruthy(xanPatIrrefutableP(alAt(sr, 1), vmap))) {
			return true
		} else {
			return xanUntypedMatchHasCatchallP(alTail(cls), vmap)
		}
	}
}

// Run the fail-closed untyped safety whitelist across a sequence of expressions.
func xanUntypedSafetyList(xs any, bvars any, env any, tsigs any, vmap any, sopmap any, fnmap any, ctx any) any {
	if (xs == nil) {
		return alCons(true, nil)
	} else {
		return xanLetOk(
			(r(xanUntypedSafetyExpr(alHead(xs), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
			xanUntypedSafetyList(alTail(xs), bvars, env, tsigs, vmap, sopmap, fnmap, ctx),
		)
	}
}

// Audit untyped let/let*/par-let bindings while tracking statically known constant-vector lengths.
func xanUntypedSafetyBinds(bs any, bvars any, outBvars any, env any, outEnv any, seqP any, tsigs any, vmap any, sopmap any, fnmap any, ctx any) any {
	if (bs == nil) {
		return alCons(true, alCons(outBvars, outEnv))
	} else {
		b := alHead(bs)
		lp := xanLetLhsParts(alHead(b))
		nm := alHead(lp)
		ty := alTail(lp)
		rhs := alHead(alTail(b))
		curBv := func() any { if alTruthy(seqP) { return outBvars }; return bvars }()
		curEnv := func() any { if alTruthy(seqP) { return outEnv }; return env }()
		return xanLetOk(
			(r(xanUntypedSafetyExpr(rhs, curBv, curEnv, tsigs, vmap, sopmap, fnmap, ctx)))(),
			func() any {
				vi := xanUntypedConstVecInfo(rhs, curEnv)
				want := func() any { if alTruthy(ty) { return xanTypeKind(ty, nil, nil, nil) }; return nil }()
				got := func() any {
					if (!(vi == nil)) {
						return alHead(vi)
					} else if stringp(rhs) {
						return alSym("str")
					} else if ((rhs == nil) || alEq(rhs, true)) {
						return alSym("bool")
					} else if alTruthy(xanUntypedIntConstExprP(rhs)) {
						return alSym("int")
					} else {
						return nil
					}
				}()
				nbv := alPut(outBvars, nm, true)
				nenv := func() any { if (!(vi == nil)) { return alPut(outEnv, nm, vi) }; return alDel(outEnv, nm) }()
				if (alTruthy(ty) &&
					(!(alEq(want, alSym("any")) ||
						(alTruthy(want) && alTruthy(got) && alTruthy(xanKindCompatP(got, want)))))) {
					return alCons(nil, alCat("Cannot verify typed let binding ", alStr(nm), " in untyped ", ctx))
				} else {
					return xanUntypedSafetyBinds(alTail(bs), bvars, nbv, env, nenv, seqP, tsigs, vmap, sopmap, fnmap, ctx)
				}
			}(),
		)
	}
}

// Fail an untyped-function safety audit with a "Safety error in untyped <ctx>: <msg>" Result.
// local
func xanUsFail(ctx any, msg any) any {
	return alCons(nil, alCat("Safety error in untyped ", ctx, ": ", msg))
}

// Strict fail-closed safety checker for untyped pure functions, rejecting trapping ops, recursion, and typed-callee calls.
func xanUntypedSafetyExpr(expr any, bvars any, env any, tsigs any, vmap any, sopmap any, fnmap any, ctx any) any {
	if (numberp(expr) || stringp(expr) || (expr == nil) || alEq(expr, true) || vecp(expr)) {
		return alCons(true, nil)
	} else if symbolp(expr) {
		if alHas(bvars, expr) {
			return alCons(true, nil)
		} else if alHas(vmap, expr) {
			return xanUsFail(
				ctx,
				alCat("nullary/ADT constructor '", alStr(expr), "' cannot be used bare in expression position"),
			)
		} else {
			return xanUsFail(ctx, alCat("unbound or unverified symbol '", alStr(expr), "'"))
		}
	} else if (!pairp(expr)) {
		return xanUsFail(ctx, "unsupported literal value")
	} else if (!alTruthy(xanProperListP(expr))) {
		return xanUsFail(ctx, "improper list expression")
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		alen := xanProperListLen(args)
		if (alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit"))) {
			return alCons(true, nil)
		} else if alEq(hd, alSym("__xan_float")) {
			return xanUsFail(ctx, "unsupported float literal syntax in Alien")
		} else if (alEq(hd, alSym("let")) || alEq(hd, alSym("par-let")) || alEq(hd, alSym("let*"))) {
			return xanLetOk(
				(br(
					xanUntypedSafetyBinds(
						alHead(args),
						bvars,
						bvars,
						env,
						env,
						alEq(hd, alSym("let*")),
						tsigs,
						vmap,
						sopmap,
						fnmap,
						ctx,
					),
				))(),
				xanUntypedSafetyList(alTail(args), alHead(br), alTail(br), tsigs, vmap, sopmap, fnmap, ctx),
			)
		} else if (alEq(hd, alSym("bind")) || alEq(hd, alSym("mv-let"))) {
			rawVars := alHead(args)
			prod := alHead(alTail(args))
			body := alTail(alTail(args))
			return xanLetOk(
				(bv(xanParseBindSpecs(rawVars, alCat(alStr(hd), " in ", ctx))))(),
				func() any {
					if alTruthy(alAt(bv, 2)) {
						return xanUsFail(
							ctx,
							alCat("typed ", alStr(hd), " binders require type annotations on enclosing function"),
						)
					} else if (!(pairp(prod) &&
						alEq(alHead(prod), alSym("values")) &&
						alTruthy(xanProperListP(prod)) &&
						(xanProperListLen(alAt(bv, 0)) == xanProperListLen(alTail(prod))))) {
						return xanUsFail(ctx, alCat(alStr(hd), " requires (values ...) producer with matching arity"))
					} else {
						return xanLetOk(
							(pr(xanUntypedSafetyList(alTail(prod), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
							xanUntypedSafetyList(
								body,
								xanModBindSyms(alAt(bv, 0), bvars),
								xanDelSyms(alAt(bv, 0), env),
								tsigs,
								vmap,
								sopmap,
								fnmap,
								ctx,
							),
						)
					}
				}(),
			)
		} else if (alEq(hd, alSym("if")) && ((alen == 2) || (alen == 3))) {
			return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
		} else if ((alEq(hd, alSym("progn")) || alEq(hd, alSym("with-arena"))) && (alen >= 1)) {
			return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
		} else if (alEq(hd, alSym("and")) || alEq(hd, alSym("or"))) {
			return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
		} else if (alEq(hd, alSym("not")) && (alen == 1)) {
			return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
		} else if alEq(hd, alSym("cond")) {
			return xanUntypedSafetyCond(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
		} else if (alEq(hd, alSym("case")) && (alen >= 2)) {
			return xanLetOk(
				(ccr(xanCaseValidateClauses(alTail(args), nil, nil)))(sr(xanUntypedSafetyExpr(alHead(args), bvars, env, tsigs, vmap, sopmap, fnmap, ctx))),
				xanUntypedSafetyCase(alTail(args), bvars, env, tsigs, vmap, sopmap, fnmap, ctx),
			)
		} else if (alEq(hd, alSym("match")) && (alen >= 2)) {
			if (!(alTruthy(xanUntypedMatchHasCatchallP(alTail(args), vmap)))) {
				return xanUsFail(ctx, "match requires an unconditional wildcard/variable catch-all clause")
			} else {
				return xanLetOk(
					(sr(xanUntypedSafetyExpr(alHead(args), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
					xanUntypedSafetyMatch(alTail(args), bvars, env, tsigs, vmap, sopmap, fnmap, ctx),
				)
			}
		} else if alHas(tsigs, hd) {
			sig := alGet(tsigs, hd)
			if ((alAt(sig, 0) == nil) && (alAt(sig, 3) == nil) && (alAt(sig, 8) == nil) && (alen == 0)) {
				return alCons(true, nil)
			} else {
				return xanUsFail(
					ctx,
					alCat("cannot call typed/contracted function '", alStr(hd), "' from untyped function (add type annotations to caller)"),
				)
			}
		} else if ((alEq(hd, alSym("null")) ||
				alEq(hd, alSym("pairp")) ||
				alEq(hd, alSym("numberp")) ||
				alEq(hd, alSym("fixnump")) ||
				alEq(hd, alSym("stringp")) ||
				alEq(hd, alSym("symbolp")) ||
				alEq(hd, alSym("vecp")) ||
				alEq(hd, alSym("pvecp")) ||
				alEq(hd, alSym("mapp")) ||
				alEq(hd, alSym("pidp")) ||
				alEq(hd, alSym("f64p")) ||
				alEq(hd, alSym("slicep")) ||
				alEq(hd, alSym("strbufp")) ||
				alEq(hd, alSym("ext-bytes-p")) ||
				alEq(hd, alSym("mut-bytes-p")) ||
				alEq(hd, alSym("functionp")) ||
				alEq(hd, alSym("i64-vecp")) ||
				alEq(hd, alSym("f64-vecp")) ||
				alEq(hd, alSym("f32-vecp")) ||
				alEq(hd, alSym("i32-vecp")) ||
				alEq(hd, alSym("u8-vecp")) ||
				alEq(hd, alSym("str"))) &&
			(alen == 1)) {
			return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
		} else if ((alEq(hd, alSym("equal")) || alEq(hd, alSym("cons"))) && (alen == 2)) {
			return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
		} else if (alEq(hd, alSym("list")) || alEq(hd, alSym("vec"))) {
			return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
		} else if (alEq(hd, alSym("map")) && (alMod(alen, 2) == 0)) {
			return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
		} else if ((alEq(hd, alSym("make-map")) || alEq(hd, alSym("pvec-empty"))) && (alen == 0)) {
			return alCons(true, nil)
		} else if (alEq(hd, alSym("f64")) && (alen == 1) && numberp(alHead(args))) {
			return alCons(true, nil)
		} else if (alEq(hd, alSym("fx+")) ||
			alEq(hd, alSym("fx-")) ||
			alEq(hd, alSym("fx*")) ||
			alEq(hd, alSym("fx/")) ||
			alEq(hd, alSym("fxmod")) ||
			alEq(hd, alSym("fx<")) ||
			alEq(hd, alSym("fx<=")) ||
			alEq(hd, alSym("fx>")) ||
			alEq(hd, alSym("fx>=")) ||
			alEq(hd, alSym("fx=")) ||
			alEq(hd, alSym("fxand")) ||
			alEq(hd, alSym("fxor")) ||
			alEq(hd, alSym("fxxor")) ||
			alEq(hd, alSym("fxshl")) ||
			alEq(hd, alSym("fxshr"))) {
			if alTruthy(xanUntypedFxConstOkP(hd, args)) {
				return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
			} else {
				return xanUsFail(ctx, alCat("unprovable fixnum bounds/overflow in (", alStr(hd), " ...)"))
			}
		} else if (alEq(hd, alSym("+")) ||
			alEq(hd, alSym("-")) ||
			alEq(hd, alSym("*")) ||
			alEq(hd, alSym("/")) ||
			alEq(hd, alSym("mod"))) {
			if alTruthy(xanUntypedIntConstExprP(expr)) {
				return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
			} else {
				return xanUsFail(ctx, alCat("unprovable integer operands/divisor in (", alStr(hd), " ...)"))
			}
		} else if (alEq(hd, alSym("<")) ||
			alEq(hd, alSym("<=")) ||
			alEq(hd, alSym(">")) ||
			alEq(hd, alSym(">=")) ||
			alEq(hd, alSym("="))) {
			if ((alen == 2) && alTruthy(xanUntypedIntConstListP(args))) {
				return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
			} else {
				return xanUsFail(ctx, alCat("unprovable integer comparison in (", alStr(hd), " ...)"))
			}
		} else if (alEq(hd, alSym("eq")) && (alen == 2)) {
			a := nth(0, args)
			b := nth(1, args)
			if ((pairp(a) && alEq(alHead(a), alSym("quote")) && symbolp(alHead(alTail(a)))) ||
				(pairp(b) && alEq(alHead(b), alSym("quote")) && symbolp(alHead(alTail(b)))) ||
				(a == nil) ||
				(b == nil) ||
				alEq(a, true) ||
				alEq(b, true) ||
				alTruthy(xanUntypedIsFxLit(a)) ||
				alTruthy(xanUntypedIsFxLit(b))) {
				return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
			} else {
				return xanUsFail(ctx, "eq on potentially heap/bigint values")
			}
		} else {
			return xanUntypedSafetyOps(hd, args, alen, expr, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
		}
	}
}

// Untyped safety audit of typed vector ops (constant caps, kinds and bounds) and arity-checked untyped user calls,
// failing closed on every other unverified or potentially trapping op.
func xanUntypedSafetyOps(hd any, args any, alen any, expr any, bvars any, env any, tsigs any, vmap any, sopmap any, fnmap any, ctx any) any {
	if (alEq(hd, alSym("i64-vec-make")) ||
		alEq(hd, alSym("i32-vec-make")) ||
		alEq(hd, alSym("u8-vec-make")) ||
		alEq(hd, alSym("f32-vec-make")) ||
		alEq(hd, alSym("f64-vec-make"))) {
		vt := func() any {
			__xar_case_k := hd
			switch __xar_case_k {
			case alSym("i64-vec-make"):
				return alSym("i64vec")
			case alSym("i32-vec-make"):
				return alSym("i32vec")
			case alSym("u8-vec-make"):
				return alSym("u8vec")
			case alSym("f32-vec-make"):
				return alSym("f32vec")
			default:
				return alSym("f64vec")
			}
		}()
		if ((alen == 2) &&
			numberp(nth(0, args)) &&
			(nth(0, args) >= 0) &&
			(nth(0, args) <= xanVcVecCapFor(vt)) &&
			alTruthy(xanUntypedElemConstOkP(vt, nth(1, args)))) {
			return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
		} else {
			return xanUsFail(ctx, alCat("unprovable cap/element domain in ", alStr(hd)))
		}
	} else if (alEq(hd, alSym("i64-vec-from-list")) ||
		alEq(hd, alSym("i32-vec-from-list")) ||
		alEq(hd, alSym("u8-vec-from-list")) ||
		alEq(hd, alSym("f32-vec-from-list")) ||
		alEq(hd, alSym("f64-vec-from-list"))) {
		if (!(xanUntypedConstVecInfo(expr, env) == nil)) {
			return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
		} else {
			return xanUsFail(ctx, alCat("unprovable literal list/domain in ", alStr(hd)))
		}
	} else if (alEq(hd, alSym("i64-vec-len")) ||
		alEq(hd, alSym("i32-vec-len")) ||
		alEq(hd, alSym("u8-vec-len")) ||
		alEq(hd, alSym("f32-vec-len")) ||
		alEq(hd, alSym("f64-vec-len")) ||
		alEq(hd, alSym("i64-vec-sum")) ||
		alEq(hd, alSym("i32-vec-sum")) ||
		alEq(hd, alSym("u8-vec-sum")) ||
		alEq(hd, alSym("f32-vec-sum")) ||
		alEq(hd, alSym("f64-vec-sum"))) {
		want := func() any {
			__xar_case_k := hd
			switch __xar_case_k {
			case alSym("i64-vec-len"), alSym("i64-vec-sum"):
				return alSym("i64vec")
			case alSym("i32-vec-len"), alSym("i32-vec-sum"):
				return alSym("i32vec")
			case alSym("u8-vec-len"), alSym("u8-vec-sum"):
				return alSym("u8vec")
			case alSym("f32-vec-len"), alSym("f32-vec-sum"):
				return alSym("f32vec")
			default:
				return alSym("f64vec")
			}
		}()
		vi := func() any { if (alen == 1) { return xanUntypedConstVecInfo(nth(0, args), env) }; return nil }()
		if ((!(vi == nil)) && alEq(alHead(vi), want)) {
			return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
		} else {
			return xanUsFail(ctx, alCat("unprovable vector type in ", alStr(hd)))
		}
	} else if (alEq(hd, alSym("i64-vec-ref")) ||
		alEq(hd, alSym("i32-vec-ref")) ||
		alEq(hd, alSym("u8-vec-ref")) ||
		alEq(hd, alSym("f32-vec-ref")) ||
		alEq(hd, alSym("f64-vec-ref"))) {
		want := func() any {
			__xar_case_k := hd
			switch __xar_case_k {
			case alSym("i64-vec-ref"):
				return alSym("i64vec")
			case alSym("i32-vec-ref"):
				return alSym("i32vec")
			case alSym("u8-vec-ref"):
				return alSym("u8vec")
			case alSym("f32-vec-ref"):
				return alSym("f32vec")
			default:
				return alSym("f64vec")
			}
		}()
		vi := func() any { if (alen == 2) { return xanUntypedConstVecInfo(nth(0, args), env) }; return nil }()
		idx := func() any { if (alen == 2) { return nth(1, args) }; return nil }()
		if ((!(vi == nil)) && alEq(alHead(vi), want) && numberp(idx) && (idx >= 0) && (idx < alTail(vi))) {
			return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
		} else {
			return xanUsFail(ctx, alCat("unprovable kind/bounds in ", alStr(hd)))
		}
	} else if (alEq(hd, alSym("i64-vec-set")) ||
		alEq(hd, alSym("i32-vec-set")) ||
		alEq(hd, alSym("u8-vec-set")) ||
		alEq(hd, alSym("f32-vec-set")) ||
		alEq(hd, alSym("f64-vec-set"))) {
		want := func() any {
			__xar_case_k := hd
			switch __xar_case_k {
			case alSym("i64-vec-set"):
				return alSym("i64vec")
			case alSym("i32-vec-set"):
				return alSym("i32vec")
			case alSym("u8-vec-set"):
				return alSym("u8vec")
			case alSym("f32-vec-set"):
				return alSym("f32vec")
			default:
				return alSym("f64vec")
			}
		}()
		vi := func() any { if (alen == 3) { return xanUntypedConstVecInfo(nth(0, args), env) }; return nil }()
		idx := func() any { if (alen == 3) { return nth(1, args) }; return nil }()
		val := func() any { if (alen == 3) { return nth(2, args) }; return nil }()
		if ((!(vi == nil)) &&
			alEq(alHead(vi), want) &&
			numberp(idx) &&
			(idx >= 0) &&
			(idx < alTail(vi)) &&
			alTruthy(xanUntypedElemConstOkP(want, val))) {
			return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
		} else {
			return xanUsFail(ctx, alCat("unprovable kind/bounds/domain in ", alStr(hd)))
		}
	} else if (alEq(hd, alSym("i32-vec-add")) ||
		alEq(hd, alSym("f32-vec-add")) ||
		alEq(hd, alSym("f64-vec-add")) ||
		alEq(hd, alSym("i32-vec-dot")) ||
		alEq(hd, alSym("f32-vec-dot")) ||
		alEq(hd, alSym("f64-vec-dot"))) {
		want := func() any {
			__xar_case_k := hd
			switch __xar_case_k {
			case alSym("i32-vec-add"), alSym("i32-vec-dot"):
				return alSym("i32vec")
			case alSym("f32-vec-add"), alSym("f32-vec-dot"):
				return alSym("f32vec")
			default:
				return alSym("f64vec")
			}
		}()
		v1 := func() any { if (alen == 2) { return xanUntypedConstVecInfo(nth(0, args), env) }; return nil }()
		v2 := func() any { if (alen == 2) { return xanUntypedConstVecInfo(nth(1, args), env) }; return nil }()
		if ((!(v1 == nil)) &&
			(!(v2 == nil)) &&
			alEq(alHead(v1), want) &&
			alEq(alHead(v2), want) &&
			(alTail(v1) == alTail(v2))) {
			return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
		} else {
			return xanUsFail(ctx, alCat("unprovable kind/equal lengths in ", alStr(hd)))
		}
	} else if (alEq(hd, alSym("f32-vec-scale")) || alEq(hd, alSym("f64-vec-scale"))) {
		want := func() any { if alEq(hd, alSym("f32-vec-scale")) { return alSym("f32vec") }; return alSym("f64vec") }()
		vi := func() any { if (alen == 2) { return xanUntypedConstVecInfo(nth(0, args), env) }; return nil }()
		k := func() any { if (alen == 2) { return nth(1, args) }; return nil }()
		if ((!(vi == nil)) && alEq(alHead(vi), want) && alTruthy(xanUntypedF64LitP(k))) {
			return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
		} else {
			return xanUsFail(ctx, alCat("unprovable kind/float scalar in ", alStr(hd)))
		}
	} else if alEq(hd, alSym("u8-vec-find")) {
		vi := func() any { if (alen == 3) { return xanUntypedConstVecInfo(nth(0, args), env) }; return nil }()
		b := func() any { if (alen == 3) { return nth(1, args) }; return nil }()
		s := func() any { if (alen == 3) { return nth(2, args) }; return nil }()
		if ((!(vi == nil)) &&
			alEq(alHead(vi), alSym("u8vec")) &&
			numberp(b) &&
			(b >= 0) &&
			(b <= 255) &&
			numberp(s) &&
			(s >= 0) &&
			(s <= alTail(vi))) {
			return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
		} else {
			return xanUsFail(ctx, "unprovable kind/bounds in u8-vec-find")
		}
	} else if alTruthy(xanIsTypedVecOpP(hd)) {
		return xanUsFail(ctx, alCat("unverified typed vector op ", alStr(hd)))
	} else if (alHas(fnmap, hd) && (!(alHas(tsigs, hd))) && (!(alHas(sopmap, hd))) && (!(alHas(vmap, hd)))) {
		fd := alGet(fnmap, hd)
		wantN := xanProperListLen(alAt(fd, 1))
		if alTruthy(alAt(fd, 12)) {
			return xanUsFail(ctx, alCat("cannot call variadic &rest function ", alStr(hd)))
		} else if (!(alen == wantN)) {
			return xanUsFail(ctx, alCat("arity mismatch calling ", alStr(hd)))
		} else {
			return xanUntypedSafetyList(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
		}
	} else {
		return xanUsFail(
			ctx,
			alCat("unverified or potentially trapping op (", alStr(hd), " ...) requires type annotations"),
		)
	}
}

// Audit all cond clauses under the untyped safety whitelist.
func xanUntypedSafetyCond(cls any, bvars any, env any, tsigs any, vmap any, sopmap any, fnmap any, ctx any) any {
	if (cls == nil) {
		return alCons(true, nil)
	} else {
		return xanLetOk(
			(r(xanUntypedSafetyList(alHead(cls), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
			xanUntypedSafetyCond(alTail(cls), bvars, env, tsigs, vmap, sopmap, fnmap, ctx),
		)
	}
}

// Audit all case branch bodies under the untyped safety whitelist.
func xanUntypedSafetyCase(cls any, bvars any, env any, tsigs any, vmap any, sopmap any, fnmap any, ctx any) any {
	if (cls == nil) {
		return alCons(true, nil)
	} else {
		return xanLetOk(
			(r(xanUntypedSafetyList(alTail(alHead(cls)), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
			xanUntypedSafetyCase(alTail(cls), bvars, env, tsigs, vmap, sopmap, fnmap, ctx),
		)
	}
}

// Audit match :when guards and bodies under the untyped safety whitelist while tracking shadowed pattern variables.
func xanUntypedSafetyMatch(cls any, bvars any, env any, tsigs any, vmap any, sopmap any, fnmap any, ctx any) any {
	if (cls == nil) {
		return alCons(true, nil)
	} else {
		sr := xanSplitMatchClause(alHead(cls))
		pvars := xanPatVarList(alAt(sr, 1), vmap, nil)
		bv1 := xanModBindSyms(pvars, bvars)
		env1 := xanDelSyms(pvars, env)
		return xanLetOk(
			(gr(func() any { if alTruthy(alAt(sr, 2)) { return xanUntypedSafetyExpr(alAt(sr, 3), bv1, env1, tsigs, vmap, sopmap, fnmap, ctx) }; return alCons(true, nil) }()))(br(xanUntypedSafetyList(alAt(sr, 4), bv1, env1, tsigs, vmap, sopmap, fnmap, ctx))),
			xanUntypedSafetyMatch(alTail(cls), bvars, env, tsigs, vmap, sopmap, fnmap, ctx),
		)
	}
}

// Verify a law / bidi-law / verify-theorem
func xanVcVerifyLaw(lawForm any, smap any, dmap any, vmap any, fnmap any, tsigs any, cg any, sopmap any, tmap any, normAmap any) any {
	lnm := nth(1, lawForm)
	lvars := nth(2, lawForm)
	lhs := nth(3, lawForm)
	rhs := nth(4, lawForm)
	if alTruthy(xanKCheckPolyLaw(lvars, lhs, rhs)) {
		return alCons(true, alCons(1, 1))
	} else {
		pkinds := xanRepeatKind(xanProperListLen(lvars), alSym("int"), nil)
		st0 := xanStInit()
		pv := xanVcAllocParams(lvars, pkinds, 0, st0, map[any]any{}, nil, nil, nil)
		st1 := alAt(pv, 0)
		env0 := alAt(pv, 1)
		tctx := []any{tmap, normAmap, nil, map[any]any{}, map[any]any{}}
		g0 := []any{smap, dmap, vmap, fnmap, tsigs, cg, nil, alAt(pv, 2), nil, nil, 0, sopmap, tctx}
		return xanLetOk(
			(sf(
				xanVcProvePred(
					[]any{alSym("equal"), lhs, rhs},
					env0,
					xanStEvOff(st1),
					g0,
					alCat("law ", alStr(lnm)),
				),
			))(),
			alCons(true, alCons(alAt(sf, 6), alAt(sf, 7))),
		)
	}
}

// Build a list repeating a single semantic kind n times (for universally quantified law variables).
func xanRepeatKind(n any, k any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xanRepeatKind(alWrap((n - 1)), k, alCons(k, acc))
	}
}

// Return true if any element in a parameter-type list carries an explicit type annotation.
func xanHasAnyNonnullP(xs any) any {
	if (xs == nil) {
		return nil
	} else if (!(alHead(xs) == nil)) {
		return true
	} else {
		return xanHasAnyNonnullP(alTail(xs))
	}
}

// Bind a function's explicit type parameters to distinct opaque (tparam . sym) kinds for parametric verification.
func xanBindFnTparams(tps any, m any) any {
	if (tps == nil) {
		return m
	} else {
		return xanBindFnTparams(alTail(tps), alPut(m, alHead(tps), alCons(alSym("tparam"), alHead(tps))))
	}
}

// Resolve every parameter type annotation in a typed signature under a type-parameter binding map.
func xanTypedParamKindsIn(ptypes any, smap any, dmap any, tpBind any, acc any) any {
	if (ptypes == nil) {
		return alCons(true, reverse(acc))
	} else {
		k := xanTypeKind(alHead(ptypes), smap, dmap, tpBind)
		if (k == nil) {
			return alCons(nil, nil)
		} else {
			return xanTypedParamKindsIn(alTail(ptypes), smap, dmap, tpBind, alCons(k, acc))
		}
	}
}

// Build typed signatures table for all fully-typed pure defuns (reject partially-typed signatures and pure future types!)
// Build a typed signature vector for a defun; when allow-eff-p is true, also builds signatures for typed !e functions.
func xanTryBuildTsigCore(d any, smap any, dmap any, recursion any, allowEffP any) any {
	nm := alAt(d, 0)
	pnames := alAt(d, 1)
	ptypes := alAt(d, 2)
	retTy := alAt(d, 3)
	capMode := alAt(d, 4)
	reqs := alAt(d, 6)
	ens := alAt(d, 7)
	decs := alAt(d, 8)
	fnTps := alAt(d, 10)
	fnEps := alAt(d, 11)
	hasC := ((!(reqs == nil)) || (!(ens == nil)) || (!(decs == nil)))
	hasT := alOr(
		(!(retTy == nil)),
		func() any {
			return alOr(xanHasAnyNonnullP(ptypes), func() any { return ((!(fnTps == nil)) || (!(fnEps == nil))) })
		},
	)
	if (((!alTruthy(allowEffP)) && alEq(capMode, alSym("effect"))) ||
		(!(alTruthy(hasC) || alTruthy(hasT)))) {
		return alCons(true, nil)
	} else if alTruthy(alAt(d, 12)) {
		return alCons(nil, alCat("Verification error in ", alStr(nm), ": variadic &rest function is not modeled in pure verification (fails closed)"))
	} else if (((!(retTy == nil)) && alTruthy(xanTypeMentionsFutureP(retTy, smap, dmap, map[any]any{}))) ||
		alTruthy(xanTypeListMentionsFutureP(ptypes, smap, dmap, map[any]any{}))) {
		return alCons(nil, alCat("Verification error in ", alStr(nm), ": future / (future T) is impure concurrency and fails closed in pure verification"))
	} else {
		tpBind := func() any { if (fnTps == nil) { return nil }; return xanBindFnTparams(fnTps, map[any]any{}) }()
		retK := func() any { if (retTy == nil) { return nil }; return xanTypeKind(retTy, smap, dmap, tpBind) }()
		pkr := xanTypedParamKindsIn(ptypes, smap, dmap, tpBind, nil)
		if ((retK == nil) || (alHead(pkr) == nil)) {
			return alCons(nil, alCat("Verification error in ", alStr(nm), ": cannot verify contract or partially-typed/unmodeled signature"))
		} else {
			kind := alGet(recursion, nm)
			return alCons(true, []any{
				pnames,
				alTail(pkr),
				retK,
				reqs,
				ens,
				decs,
				(alEq(kind, alSym("self")) || alEq(kind, alSym("mutual"))),
				alEq(kind, alSym("mutual")),
				fnTps,
				ptypes,
				retTy,
			})
		}
	}
}

// Build a typed signature vector for a pure defun, skipping effectful and untyped functions.
func xanTryBuildTsig(d any, smap any, dmap any, recursion any) any {
	return xanTryBuildTsigCore(d, smap, dmap, recursion, nil)
}

// Build the verified typed-signature table for all fully-typed pure defuns, rejecting partially-typed signatures.
func xanBuildTsigs(defuns any, smap any, dmap any, recursion any, tsigs any) any {
	if (defuns == nil) {
		return alCons(true, tsigs)
	} else {
		d := alHead(defuns)
		return xanLetOk(
			(r(xanTryBuildTsig(d, smap, dmap, recursion)))(),
			func() any {
				tsigs1 := func() any { if (r == nil) { return tsigs }; return alPut(tsigs, alAt(d, 0), r) }()
				return xanBuildTsigs(alTail(defuns), smap, dmap, recursion, tsigs1)
			}(),
		)
	}
}

// Audit all pure defuns for purity, caps, hygiene, typed bind/lambda, and match exhaustiveness (and validate typed bind/lambda in effectful bodies).
func xanAuditAllDefuns(defuns any, allowed any, effects any, dmap any, smap any, vmap any, tmap any, normAmap any) any {
	if (defuns == nil) {
		return alCons(true, nil)
	} else {
		d := alHead(defuns)
		nm := alAt(d, 0)
		capMode := alAt(d, 4)
		name := alStr(nm)
		tctx := []any{
			tmap,
			normAmap,
			xanModBindSyms(alAt(d, 10), map[any]any{}),
			xanModBindSyms(alAt(d, 11), map[any]any{}),
		}
		if alEq(capMode, alSym("effect")) {
			return xanLetOk(
				(_er(xanAuditEffExprList(alAt(d, 9), xanModBindSyms(alAt(d, 1), map[any]any{}), tctx, name)))(),
				xanAuditAllDefuns(alTail(defuns), allowed, effects, dmap, smap, vmap, tmap, normAmap),
			)
		} else if alTruthy(alAt(d, 12)) {
			return alCons(nil, alCat("Verification error in ", name, ": variadic &rest function is not modeled in pure verification (fails closed)"))
		} else {
			bnd := xanModBindSyms(alAt(d, 1), map[any]any{})
			reqs := alAt(d, 6)
			ens := alAt(d, 7)
			decs := alAt(d, 8)
			empty := alCons(true, nil)
			return xanLetOk(
				(r1(
					func() any {
						if (reqs == nil) {
							return empty
						} else {
							return xanAuditExprList(
								reqs,
								bnd,
								alCat("requires of ", name),
								allowed,
								effects,
								dmap,
								smap,
								vmap,
								tctx,
							)
						}
					}(),
				))(
					r2(
						func() any {
							if (ens == nil) {
								return empty
							} else {
								return xanAuditExprList(
									ens,
									alPut(bnd, alSym("result"), true),
									alCat("ensures of ", name),
									allowed,
									effects,
									dmap,
									smap,
									vmap,
									tctx,
								)
							}
						}(),
					),
					r3(
						func() any {
							if (decs == nil) {
								return empty
							} else {
								return xanAuditExprList(
									decs,
									bnd,
									alCat("decreases of ", name),
									allowed,
									effects,
									dmap,
									smap,
									vmap,
									tctx,
								)
							}
						}(),
					),
					r4(xanAuditExprList(alAt(d, 9), bnd, name, allowed, effects, dmap, smap, vmap, tctx)),
				),
				xanAuditAllDefuns(alTail(defuns), allowed, effects, dmap, smap, vmap, tmap, normAmap),
			)
		}
	}
}

// Audit all top-level law/bidi-law/verify-theorem forms for duplicate names, purity, and hygiene.
func xanAuditAllLaws(laws any, allowed any, effects any, dmap any, smap any, vmap any, seen any, tmap any, normAmap any) any {
	if (laws == nil) {
		return alCons(true, nil)
	} else {
		f := alHead(laws)
		name := nth(1, f)
		lnm := alStr(name)
		bnd := xanModBindSyms(nth(2, f), map[any]any{})
		tctx := []any{tmap, normAmap, map[any]any{}, map[any]any{}}
		if alHas(seen, name) {
			return alCons(nil, alCat("Duplicate law name '", lnm, "'"))
		} else {
			return xanLetOk(
				(r1(xanAuditExpr(nth(3, f), bnd, alCat("law ", lnm), allowed, effects, dmap, smap, vmap, tctx)))(r2(xanAuditExpr(nth(4, f), bnd, alCat("law ", lnm), allowed, effects, dmap, smap, vmap, tctx))),
				xanAuditAllLaws(
					alTail(laws),
					allowed,
					effects,
					dmap,
					smap,
					vmap,
					alPut(seen, name, true),
					tmap,
					normAmap,
				),
			)
		}
	}
}

// Verify every pure defun (full certifying VC verification for typed defuns; fail-closed whitelist for untyped).
func xanVerifyAllDefuns(defuns any, smap any, dmap any, vmap any, fnmap any, tsigs any, cg any, sopmap any, recursion any, tmap any, normAmap any, specs any, vcs any, certs any) any {
	if (defuns == nil) {
		return alCons(true, []any{specs, vcs, certs})
	} else {
		d := alHead(defuns)
		nm := alAt(d, 0)
		capMode := alAt(d, 4)
		if alEq(capMode, alSym("effect")) {
			return xanVerifyAllDefuns(
				alTail(defuns),
				smap,
				dmap,
				vmap,
				fnmap,
				tsigs,
				cg,
				sopmap,
				recursion,
				tmap,
				normAmap,
				specs,
				vcs,
				certs,
			)
		} else if alHas(tsigs, nm) {
			return xanLetOk(
				(res(
					xanVcVerifyTypedDefun(
						d,
						alGet(tsigs, nm),
						smap,
						dmap,
						vmap,
						fnmap,
						tsigs,
						cg,
						sopmap,
						tmap,
						normAmap,
					),
				))(),
				xanVerifyAllDefuns(
					alTail(defuns),
					smap,
					dmap,
					vmap,
					fnmap,
					tsigs,
					cg,
					sopmap,
					recursion,
					tmap,
					normAmap,
					func() any { if alTruthy(alAt(res, 0)) { return alWrap((specs + 1)) }; return specs }(),
					alWrap((vcs + alAt(res, 1))),
					alWrap((certs + alAt(res, 2))),
				),
			)
		} else {
			known := alGet(recursion, nm)
			outgoing := func() any { if (known == nil) { return alGet(cg, nm) }; return nil }()
			directSelf := member(nm, outgoing)
			next := func() any { if ((outgoing == nil) || alTruthy(directSelf)) { return recursion }; return xanCgScanRoot(nm, outgoing, cg, recursion) }()
			kind := func() any { if (known == nil) { return alGet(next, nm) }; return known }()
			if (alTruthy(directSelf) || alEq(kind, alSym("self")) || alEq(kind, alSym("mutual"))) {
				return alCons(nil, alCat("Verification error in ", alStr(nm), ": recursive untyped pure function is not supported (add type annotations and decreases/ADT measure)"))
			} else {
				bvars := xanModBindSyms(alAt(d, 1), map[any]any{})
				return xanLetOk(
					(sr(xanUntypedSafetyList(alAt(d, 9), bvars, map[any]any{}, tsigs, vmap, sopmap, fnmap, alStr(nm))))(),
					xanVerifyAllDefuns(
						alTail(defuns),
						smap,
						dmap,
						vmap,
						fnmap,
						tsigs,
						cg,
						sopmap,
						next,
						tmap,
						normAmap,
						specs,
						vcs,
						certs,
					),
				)
			}
		}
	}
}

// Verify every law, bidi-law, and verify-theorem via kernel polynomial equality or certifying LIA/CC VCs.
func xanVerifyAllLaws(laws any, smap any, dmap any, vmap any, fnmap any, tsigs any, cg any, sopmap any, tmap any, normAmap any, lcnt any, vcs any, certs any) any {
	if (laws == nil) {
		return alCons(true, []any{lcnt, vcs, certs})
	} else {
		return xanLetOk(
			(vr(xanVcVerifyLaw(alHead(laws), smap, dmap, vmap, fnmap, tsigs, cg, sopmap, tmap, normAmap)))(),
			xanVerifyAllLaws(
				alTail(laws),
				smap,
				dmap,
				vmap,
				fnmap,
				tsigs,
				cg,
				sopmap,
				tmap,
				normAmap,
				alWrap((lcnt + 1)),
				alWrap((vcs + alHead(vr))),
				alWrap((certs + alTail(vr))),
			),
		)
	}
}

// Normalize one struct/defstruct form's parenthesized field list `(struct S ((f T) ...))` (as emitted by the
// `newtype` macro) into the flat `(struct S (f T) ...)` shape, mirroring the compiler's field-list reader.
func xanNormStructForm(f any) any {
	if (pairp(f) &&
		(alEq(alHead(f), alSym("struct")) || alEq(alHead(f), alSym("defstruct"))) &&
		pairp(alTail(f)) &&
		pairp(alTail(alTail(f))) &&
		(alTail(alTail(alTail(f))) == nil)) {
		f0 := alHead(alTail(alTail(f)))
		if (pairp(f0) && alTruthy(xanProperListP(f0)) && pairp(alHead(f0))) {
			return alCons(alHead(f), alCons(alHead(alTail(f)), f0))
		} else {
			return f
		}
	} else {
		return f
	}
}

// Apply xan-norm-struct-form to every top-level form and to every form directly inside a module body.
func xanNormStructForms(forms any, acc any) any {
	if (!pairp(forms)) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		return xanNormStructForms(
			alTail(forms),
			alCons(func() any {
				if (pairp(f) &&
					alEq(alHead(f), alSym("module")) &&
					pairp(alTail(f)) &&
					alTruthy(xanProperListP(f))) {
					return alCons(alSym("module"), alCons(alHead(alTail(f)), xanNormStructForms(alTail(alTail(f)), nil)))
				} else {
					return xanNormStructForm(f)
				}
			}(), acc),
		)
	}
}

// Compiler match semantics: a bare top-level `else` clause head is the non-binding catch-all, so it is rewritten to
// `_` once up front and every later pattern pass treats any remaining `else` as an ordinary binder.
func xanMnormClauses(cls any, racc any) any {
	if (cls == nil) {
		return alCons(true, reverse(racc))
	} else if (!pairp(cls)) {
		return alCons(true, xanRevAppend(racc, cls))
	} else if (pairp(alHead(cls)) &&
		symbolp(alHead(alHead(cls))) &&
		(!(alHead(alHead(cls)) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(alHead(cls)))), "else")) {
		return xanMnormClauses(alTail(cls), alCons(alCons(alSym("_"), alTail(alHead(cls))), racc))
	} else {
		return xanMnormClauses(alTail(cls), alCons(alHead(cls), racc))
	}
}

// Normalizes the clause heads of one `match`/`recv-match` form.
func xanMnormMatchForm(e any) any {
	if alEq(alHead(e), alSym("recv-match")) {
		return xanLetOk((ncls(xanMnormClauses(alTail(e), nil)))(), alCons(true, alCons(alHead(e), ncls)))
	} else if pairp(alTail(e)) {
		return xanLetOk(
			(ncls(xanMnormClauses(alTail(alTail(e)), nil)))(),
			alCons(true, alCons(alHead(e), alCons(alHead(alTail(e)), ncls))),
		)
	} else {
		return alCons(true, e)
	}
}

// Explicit-stack rewriter applying `xan-mnorm-match-form` to every `match`/`recv-match` in an expression tree;
// quoted data is left untouched. Returns `(t . expr)`.
func xanMnormEval(e any, kstk any) any {
	if ((!pairp(e)) ||
		(!alTruthy(xanProperListP(e))) ||
		alEq(alHead(e), alSym("quote")) ||
		alEq(alHead(e), alSym("__xa_vec_lit")) ||
		alEq(alHead(e), alSym("__xan_float")) ||
		alEq(alHead(e), alSym("quasiquote"))) {
		return xanMnormCont(alCons(true, e), kstk)
	} else {
		r := func() any { if (alEq(alHead(e), alSym("match")) || alEq(alHead(e), alSym("recv-match"))) { return xanMnormMatchForm(e) }; return alCons(true, e) }()
		if (alHead(r) == nil) {
			return r
		} else {
			return xanMnormEval(alHead(alTail(r)), alCons([]any{nil, alTail(alTail(r))}, kstk))
		}
	}
}

// Continuation step of `xan-mnorm-eval` rebuilding normalized lists bottom-up.
func xanMnormCont(res any, kstk any) any {
	if (alHead(res) == nil) {
		return res
	} else if (kstk == nil) {
		return res
	} else {
		fr := alHead(kstk)
		done := alCons(alTail(res), alAt(fr, 0))
		todo := alAt(fr, 1)
		if (todo == nil) {
			return xanMnormCont(alCons(true, reverse(done)), alTail(kstk))
		} else {
			return xanMnormEval(alHead(todo), alCons([]any{done, alTail(todo)}, alTail(kstk)))
		}
	}
}

// Most files have no match syntax; skip the rebuilding traversal unless a match head may be present.
// local
func xanMnormNeededP(e any, pending []any) bool {
	if pairp(e) {
		hd := alHead(e)
		return (alEq(hd, alSym("match")) ||
			alEq(hd, alSym("recv-match")) ||
			alTruthy(xanMnormNeededP(hd, alCons(alTail(e), pending))))
	} else if (pending == nil) {
		return nil
	} else {
		return xanMnormNeededP(alHead(pending), alTail(pending))
	}
}

