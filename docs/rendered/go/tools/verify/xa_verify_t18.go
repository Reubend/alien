// [Alien pure view (go) | 60 fns, 0 structs | 0 effectful]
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

// True when `ty` is a top-level refined-element container: (list P), (pvec P), (vec P [N]), (!vec P [N]),
// (map K P), or (!map K P) where P is a bare refined alias and K mentions no refined alias.
func xanT18RefContainerAppP(ty any, normAmap any, tpSet any) any {
	if (!(pairp(ty) && alTruthy(xanProperListP(ty)) && symbolp(alHead(ty)))) {
		return nil
	} else {
		bs := xanUnbangTypeStr(alHead(ty))
		n := xanProperListLen(alTail(ty))
		if ((alEqual(bs, "list") || alEqual(bs, "pvec")) && (n == 1)) {
			return (!(xanT12TypeRefineIn(alHead(alTail(ty)), normAmap, tpSet) == nil))
		} else if (alEqual(bs, "vec") && ((n == 1) || (n == 2))) {
			return ((!(xanT12TypeRefineIn(alHead(alTail(ty)), normAmap, tpSet) == nil)) &&
				((n == 1) || (!(alTruthy(xanT12MentionsRefineLoop([]any{nth(2, ty)}, normAmap, tpSet))))))
		} else if (alEqual(bs, "map") && (n == 2)) {
			return ((!(alTruthy(xanT12MentionsRefineLoop([]any{alHead(alTail(ty))}, normAmap, tpSet)))) &&
				(!(xanT12TypeRefineIn(nth(2, ty), normAmap, tpSet) == nil)))
		} else {
			return nil
		}
	}
}

// Expand a validated top-level refined-element container type, keeping its refined element as `(__xan_ref ...)`.
func xanT18ExpandContainerType(ty any, normAmap any, tpSet any) any {
	bs := xanUnbangTypeStr(alHead(ty))
	n := xanProperListLen(alTail(ty))
	if (alEqual(bs, "map") && (n == 2)) {
		return xanLetOk(
			(ek(xanExpandType(alHead(alTail(ty)), normAmap, tpSet)))(ev(xanT12ExpandDataArg(nth(2, ty), normAmap, tpSet))),
			alCons(true, []any{alHead(ty), ek, ev}),
		)
	} else if (alEqual(bs, "vec") && (n == 2)) {
		return xanLetOk(
			(ee(xanT12ExpandDataArg(alHead(alTail(ty)), normAmap, tpSet)))(),
			alCons(true, []any{alHead(ty), ee, nth(2, ty)}),
		)
	} else {
		return xanLetOk(
			(ee(xanT12ExpandDataArg(alHead(alTail(ty)), normAmap, tpSet)))(),
			alCons(true, []any{alHead(ty), ee}),
		)
	}
}

// Convert a container element type to its semantic kind, preserving `(ref ...)` only on top-level containers.
func xanT18TypeKindContainerElem(elem any, smap any, dmap any, tpBind any, intarg any) any {
	ref := func() any { if alTruthy(intarg) { return nil }; return xanT12FtyRef(elem) }()
	if (ref == nil) {
		return xanTypeKindIn(elem, smap, dmap, tpBind, true)
	} else {
		bk := xanTypeKindIn(alHead(alTail(elem)), smap, dmap, tpBind, nil)
		if ((bk == nil) || alTruthy(xanKindHasAnyP(bk))) {
			return nil
		} else {
			return xanT12RefKMake(bk, alAt(ref, 0), alAt(ref, 1))
		}
	}
}

// Return the `(ref base-k binder preds...)` element refinement of a non-utd refined-element container kind, or nil.
func xanT18RefContainerElemRef(k any) any {
	if (!pairp(k)) {
		return nil
	} else if (alEq(alHead(k), alSym("list")) ||
		alEq(alHead(k), alSym("vec")) ||
		alEq(alHead(k), alSym("pvec"))) {
		if alTruthy(xanT12RefKP(alTail(k))) {
			return alTail(k)
		} else {
			return nil
		}
	} else if (alEq(alHead(k), alSym("map")) && pairp(alTail(k))) {
		if alTruthy(xanT12RefKP(alTail(alTail(k)))) {
			return alTail(alTail(k))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when `k` is a non-utd container kind carrying a refined element predicate.
func xanT18RefContainerKindP(k any) any {
	return (!(xanT18RefContainerElemRef(k) == nil))
}

// Sound widening from refined containers to their unrefined base containers, plus empty-pvec and empty-map literals.
func xanT18ContainerWidenCompatP(actual any, expected any) any {
	if (alEq(actual, alSym("empty-pvec")) &&
		(alEq(expected, alSym("pvec")) || (pairp(expected) && alEq(alHead(expected), alSym("pvec"))))) {
		return true
	} else if (alEq(actual, alSym("empty-map")) &&
		(alEq(expected, alSym("map")) || (pairp(expected) && alEq(alHead(expected), alSym("map"))))) {
		return true
	} else if (!(pairp(actual) && pairp(expected) && alEq(alHead(actual), alHead(expected)))) {
		return nil
	} else if (alEq(alHead(actual), alSym("list")) ||
		alEq(alHead(actual), alSym("vec")) ||
		alEq(alHead(actual), alSym("pvec"))) {
		return alAnd(
			xanT12RefKP(alTail(actual)),
			func() any {
				return alAnd(
					(!alTruthy(xanT12RefKP(alTail(expected)))),
					func() any {
						return xanKindCompatP(xanT12RefKBase(alTail(actual)), alTail(expected))
					},
				)
			},
		)
	} else if (alEq(alHead(actual), alSym("map")) && pairp(alTail(actual)) && pairp(alTail(expected))) {
		return alAnd(
			xanT12RefKP(alTail(alTail(actual))),
			func() any {
				return alAnd(
					(!alTruthy(xanT12RefKP(alTail(alTail(expected))))),
					func() any {
						return alAnd(
							xanKindCompatP(alHead(alTail(actual)), alHead(alTail(expected))),
							func() any {
								return alAnd(
									xanKindCompatP(alHead(alTail(expected)), alHead(alTail(actual))),
									func() any {
										return xanKindCompatP(xanT12RefKBase(alTail(alTail(actual))), alTail(alTail(expected)))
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

// True when a validated value kind `vk` can satisfy refinement base kind `base-k` (including exint -> int with fix61).
// local
func xanT18ElemBaseOkP(vk any, baseK any) any {
	return alAnd(
		(!alTruthy(xanUtdP(vk))),
		func() any {
			return alOr(
				xanKindCompatP(vk, baseK),
				func() any {
					return (alEq(baseK, alSym("int")) && alEq(vk, alSym("exint")))
				},
			)
		},
	)
}

// Prove that validated term `(vid, vk)` satisfies element refinement `ref-k` (base kind, fix61 if i64, and predicates).
func xanT18ProveElemRef(refK any, vid any, vk any, st any, genv any, desc any) any {
	baseK := xanT12RefKBase(refK)
	ref := xanT12RefKRef(refK)
	if alTruthy(xanUtdP(vk)) {
		return alCons(nil, alCat("Unvalidated value cannot satisfy element refinement in ", desc, ": got ", alStr(vk)))
	} else if (!(alTruthy(xanT18ElemBaseOkP(vk, baseK)))) {
		return alCons(nil, alCat("Element type mismatch in ", desc, ": expected ", alStr(baseK), ", got ", alStr(vk)))
	} else {
		return xanLetOk(
			(s1(func() any { if alEq(baseK, alSym("int")) { return xanVcProveRange(st, vid, xanFxMin(), xanFxMax(), alCat(desc, " i64 fix61")) }; return alCons(true, st) }()))(
				s2(
					xanVcProvePredsOnSt(
						alAt(ref, 1),
						alPut(map[any]any{}, alAt(ref, 0), alCons(vid, baseK)),
						xanStEvOff(s1),
						genv,
						desc,
					),
				),
			),
			alCons(true, xanStEvRestore(s2, s1)),
		)
	}
}

// Assume element refinement `ref-k` on term `vid` (fix61 range if i64, plus all predicates); returns `(cons t sts)`.
func xanT18AssumeElemRef(refK any, vid any, st any, genv any) any {
	baseK := xanT12RefKBase(refK)
	ref := xanT12RefKRef(refK)
	s1 := func() any { if alEq(baseK, alSym("int")) { return xanStAssumeRange(st, vid, xanFxMin(), xanFxMax()) }; return st }()
	return xanLetOk(
		(sts(
			xanVcAssumePreds(
				alAt(ref, 1),
				alPut(map[any]any{}, alAt(ref, 0), alCons(vid, baseK)),
				[]any{xanStEvOff(s1)},
				genv,
			),
		))(),
		alCons(true, xanStEvRestoreList(sts, s1, nil)),
	)
}

// Prove `exp-ref` on term `eid` across every state in `sts`, returning total `(vc-delta . cert-delta)`.
// local
func xanT18ProveRefOnSts(expRef any, eid any, ek any, sts any, genv any, desc any, vcAcc any, certAcc any) any {
	if (sts == nil) {
		return alCons(true, alCons(vcAcc, certAcc))
	} else {
		s := alHead(sts)
		return xanLetOk(
			(s1(xanT18ProveElemRef(expRef, eid, ek, s, genv, desc)))(),
			xanT18ProveRefOnSts(
				expRef,
				eid,
				ek,
				alTail(sts),
				genv,
				desc,
				alWrap((vcAcc + alWrap((alAt(s1, 6) - alAt(s, 6))))),
				alWrap((certAcc + alWrap((alAt(s1, 7) - alAt(s, 7))))),
			),
		)
	}
}

// Universally prove `forall e. actual-ref(e) => exp-ref(e)` without polluting `st` with the quantified witness.
func xanT18ProveRefImplies(actualRef any, expRef any, st any, genv any, desc any) any {
	if alEqual(actualRef, expRef) {
		return alCons(true, st)
	} else {
		ab := xanT12RefKBase(actualRef)
		eb := xanT12RefKBase(expRef)
		if (!(alTruthy(xanT18ElemBaseOkP(ab, eb)))) {
			return alCons(nil, alCat("Container element refinement base mismatch in ", desc, ": expected ", alStr(eb), ", got ", alStr(ab)))
		} else {
			ar := xanStAllocFresh(st, []any{alSym("var"), "__xan_elem", xanT12TermKindView(ab)})
			eid := alHead(ar)
			return xanLetOk(
				(sts(xanT18AssumeElemRef(actualRef, eid, alTail(ar), genv)))(dc(xanT18ProveRefOnSts(expRef, eid, ab, sts, genv, desc, 0, 0))),
				alCons(true, xanStBumpVc(st, alHead(dc), alTail(dc))),
			)
		}
	}
}

// Infer the validated kind of an element term ID inside a known finite container, failing on any `utd-arg` tag.
// local
func xanT18KnownElemKind(eid any, fallbackK any, st any) any {
	if alTruthy(xanT12EvUtdArgP(eid, st)) {
		return xanUtdKind(fallbackK)
	} else {
		tk := xanTermKind(eid, alAt(st, 1))
		if (tk == nil) {
			return fallbackK
		} else {
			return tk
		}
	}
}

// Prove `ref-k` on every term ID in a finite element list from a known container construction.
// local
func xanT18ProveKnownElems(eids any, fallbackK any, refK any, st any, genv any, desc any) any {
	if (eids == nil) {
		return alCons(true, st)
	} else {
		eid := alHead(eids)
		ek := xanT18KnownElemKind(eid, fallbackK, st)
		return xanLetOk(
			(s1(xanT18ProveElemRef(refK, eid, ek, st, genv, desc)))(),
			xanT18ProveKnownElems(alTail(eids), fallbackK, refK, s1, genv, desc),
		)
	}
}

// Walk a finite container term DAG in `st` and prove `ref-k` on every element; fails closed on opaque terms.
// local
func xanT18WalkKnownContainer(vid any, ak any, expK any, refK any, st any, genv any, desc any, fuel any) any {
	if ((fuel <= 0) || (!(alHas(alAt(st, 1), vid)))) {
		return alCons(nil, alCat("Cannot discharge element refinement in ", desc, ": container has unrefined type ", alStr(ak)))
	} else {
		d := alGet(alAt(st, 1), vid)
		tag := alAt(d, 0)
		op := func() any { if alEq(tag, alSym("app")) { return alAt(d, 1) }; return nil }()
		cargs := func() any { if alEq(tag, alSym("app")) { return alAt(d, 2) }; return nil }()
		baseK := xanT12RefKBase(refK)
		nf := alWrap((fuel - 1))
		if (!(alEq(tag, alSym("app")))) {
			return alCons(nil, alCat("Cannot discharge element refinement in ", desc, ": unknown container of unrefined type ", alStr(ak)))
		} else if (alEq(alHead(expK), alSym("list")) &&
			pairp(op) &&
			alEq(alHead(op), alSym("lit")) &&
			alEq(alTail(op), nil)) {
			return alCons(true, st)
		} else if (alEq(alHead(expK), alSym("list")) && alEq(op, alSym("cons")) && (xanProperListLen(cargs) == 2)) {
			hid := nth(0, cargs)
			tid := nth(1, cargs)
			hk := xanT18KnownElemKind(hid, baseK, st)
			return xanLetOk(
				(s1(xanT18ProveElemRef(refK, hid, hk, st, genv, desc)))(),
				xanT18WalkKnownContainer(tid, ak, expK, refK, s1, genv, desc, nf),
			)
		} else if (alEq(alHead(expK), alSym("list")) && alEq(op, alSym("cdr")) && (xanProperListLen(cargs) == 1)) {
			return xanT18WalkKnownContainer(alHead(cargs), ak, expK, refK, st, genv, desc, nf)
		} else if (alEq(alHead(expK), alSym("vec")) && (alEq(op, alSym("vec")) || alEq(op, alSym("tuple")))) {
			return xanT18ProveKnownElems(cargs, baseK, refK, st, genv, desc)
		} else if (alEq(alHead(expK), alSym("vec")) &&
			alEq(op, alSym("vec-make")) &&
			(xanProperListLen(cargs) == 2)) {
			return xanT18ProveKnownElems([]any{nth(1, cargs)}, baseK, refK, st, genv, desc)
		} else if (alEq(alHead(expK), alSym("vec")) &&
			alEq(op, alSym("vec-set")) &&
			(xanProperListLen(cargs) == 3)) {
			return xanLetOk(
				(s1(xanT18WalkKnownContainer(nth(0, cargs), ak, expK, refK, st, genv, desc, nf)))(),
				xanT18ProveKnownElems([]any{nth(2, cargs)}, baseK, refK, s1, genv, desc),
			)
		} else if (alEq(alHead(expK), alSym("pvec")) && alEq(op, alSym("pvec-empty"))) {
			return alCons(true, st)
		} else if (alEq(alHead(expK), alSym("pvec")) &&
			alEq(op, alSym("pvec-push")) &&
			(xanProperListLen(cargs) == 2)) {
			return xanLetOk(
				(s1(xanT18WalkKnownContainer(nth(0, cargs), ak, expK, refK, st, genv, desc, nf)))(),
				xanT18ProveKnownElems([]any{nth(1, cargs)}, baseK, refK, s1, genv, desc),
			)
		} else if (alEq(alHead(expK), alSym("pvec")) &&
			alEq(op, alSym("pvec-set")) &&
			(xanProperListLen(cargs) == 3)) {
			return xanLetOk(
				(s1(xanT18WalkKnownContainer(nth(0, cargs), ak, expK, refK, st, genv, desc, nf)))(),
				xanT18ProveKnownElems([]any{nth(2, cargs)}, baseK, refK, s1, genv, desc),
			)
		} else if (alEq(alHead(expK), alSym("map")) && alEq(op, alSym("map-empty"))) {
			return alCons(true, st)
		} else if (alEq(alHead(expK), alSym("map")) &&
			alEq(op, alSym("map-put")) &&
			(xanProperListLen(cargs) == 3)) {
			kk := alHead(alTail(expK))
			akK := xanT18KnownElemKind(nth(1, cargs), alHead(alTail(expK)), st)
			if (!(alTruthy(xanKindCompatP(akK, kk)))) {
				return alCons(nil, alCat("Map key type mismatch in ", desc, ": expected ", alStr(kk), ", got ", alStr(akK)))
			} else {
				return xanLetOk(
					(s1(xanT18WalkKnownContainer(nth(0, cargs), ak, expK, refK, st, genv, desc, nf)))(),
					xanT18ProveKnownElems([]any{nth(2, cargs)}, baseK, refK, s1, genv, desc),
				)
			}
		} else if (alEq(alHead(expK), alSym("map")) &&
			alEq(op, alSym("map-del")) &&
			(xanProperListLen(cargs) == 2)) {
			return xanT18WalkKnownContainer(nth(0, cargs), ak, expK, refK, st, genv, desc, nf)
		} else {
			return alCons(nil, alCat("Cannot discharge element refinement in ", desc, ": container has unrefined type ", alStr(ak)))
		}
	}
}

// True when non-utd `ak` has the same outer container shape (and map key kind) as refined container `exp-k`.
// local
func xanT18SameOuterContainerP(ak any, expK any) any {
	if alEq(alHead(expK), alSym("list")) {
		return xanListKindP(ak)
	} else if alEq(alHead(expK), alSym("vec")) {
		return alOr(xanVecKindP(ak), func() any { return xanTupleKindP(ak) })
	} else if alEq(alHead(expK), alSym("pvec")) {
		return (alEq(ak, alSym("pvec")) ||
			alEq(ak, alSym("empty-pvec")) ||
			(pairp(ak) && alEq(alHead(ak), alSym("pvec"))))
	} else if alEq(alHead(expK), alSym("map")) {
		return alOr(
			alEq(ak, alSym("empty-map")),
			func() any {
				return alAnd(
					pairp(ak),
					func() any {
						return alAnd(
							alEq(alHead(ak), alSym("map")),
							func() any {
								return alAnd(
									pairp(alTail(ak)),
									func() any {
										return alAnd(
											xanKindCompatP(alHead(alTail(ak)), alHead(alTail(expK))),
											func() any {
												return xanKindCompatP(alHead(alTail(expK)), alHead(alTail(ak)))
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
	} else {
		return nil
	}
}

// Discharge a refined-element container obligation at a call site or return; returns `(cons t (cons st1 kind))`.
func xanT18CheckContainerArg(aid any, ak any, pk any, st any, genv any, desc any) any {
	expRef := xanT18RefContainerElemRef(pk)
	if (expRef == nil) {
		return alCons(true, alCons(st, ak))
	} else if alTruthy(xanUtdP(ak)) {
		return alCons(nil, alCat("Unvalidated container cannot satisfy refined container ", alStr(pk), " in ", desc))
	} else if alEqual(ak, pk) {
		return alCons(true, alCons(st, pk))
	} else if (alEq(alHead(pk), alSym("list")) && (alEq(ak, alSym("empty-list")) || alEq(ak, alSym("null")))) {
		return alCons(true, alCons(st, pk))
	} else if (alEq(alHead(pk), alSym("pvec")) && alEq(ak, alSym("empty-pvec"))) {
		return alCons(true, alCons(st, pk))
	} else if (alEq(alHead(pk), alSym("map")) && alEq(ak, alSym("empty-map"))) {
		return alCons(true, alCons(st, pk))
	} else if (!(alTruthy(xanT18SameOuterContainerP(ak, pk)))) {
		return alCons(nil, alCat("Type mismatch in ", desc, ": expected ", alStr(pk), ", got ", alStr(ak)))
	} else if alTruthy(xanT18RefContainerKindP(ak)) {
		return xanLetOk(
			(s1(xanT18ProveRefImplies(xanT18RefContainerElemRef(ak), expRef, st, genv, desc)))(),
			alCons(true, alCons(s1, pk)),
		)
	} else {
		return xanLetOk(
			(s1(xanT18WalkKnownContainer(aid, ak, pk, expRef, st, genv, desc, 64)))(),
			alCons(true, alCons(s1, pk)),
		)
	}
}

// Discharge refined-element container arguments across a call site, returning `(cons t (cons st1 upgraded-aks))`.
func xanT18CheckContainerArgs(aids any, aks any, pkinds any, st any, genv any, fname any, acc any) any {
	if ((aids == nil) || (aks == nil) || (pkinds == nil)) {
		return alCons(true, alCons(st, xanAppendFast(reverse(acc), aks)))
	} else {
		return xanLetOk(
			(r(
				xanT18CheckContainerArg(
					alHead(aids),
					alHead(aks),
					alHead(pkinds),
					st,
					genv,
					alCat("call to ", alStr(fname)),
				),
			))(),
			xanT18CheckContainerArgs(
				alTail(aids),
				alTail(aks),
				alTail(pkinds),
				alHead(r),
				genv,
				fname,
				alCons(alTail(r), acc),
			),
		)
	}
}

// Discharge a refined-element container return value before `xan-vc-check-ret-value`; returns `(cons t (cons st1 rk1))`.
func xanT18CheckContainerRet(rid any, rk any, retK any, st any, genv any, nm any) any {
	effRet := xanUnwrapSingleVal(retK)
	effRk := xanUnwrapSingleVal(rk)
	if (!alTruthy(xanT18RefContainerKindP(effRet))) {
		return alCons(true, alCons(st, rk))
	} else {
		return xanT18CheckContainerArg(rid, effRk, effRet, st, genv, alCat("return of ", nm))
	}
}

// Record an `utd-arg` fact when an unvalidated element is stored into a container so DAG walking never launders it.
// local
func xanT18MarkUtdElem(st any, eid any, ek any) any {
	if alTruthy(xanUtdP(ek)) {
		return xanStAddEvFact(st, alSym("utd-arg"), []any{eid})
	} else {
		return st
	}
}

// Helper building a cons term with exact `vlen(cons) = vlen(tl) + 1`.
// local
func xanT18MkConsBr(hid any, tid any, lk any, st any) any {
	ar := xanStApp(st, "cons", alSym("cons"), []any{hid, tid}, lk)
	cid := alHead(ar)
	l1 := xanStVlen(alTail(ar), tid)
	l2 := xanStVlen(alTail(l1), cid)
	s3 := xanStAddEqInt(
		alTail(l2),
		xanLinSub(xanLinVar(alHead(l2)), xanLinAdd(xanLinVar(alHead(l1)), xanLinConst(1))),
	)
	return []any{cid, lk, s3}
}

// Evaluate `cons` branches when either `exp-k` or a tail has a refined list kind.
func xanT18EvalConsBrs(brs any, expK any, genv any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		hid := nth(0, alAt(b, 0))
		tid := nth(1, alAt(b, 0))
		hk := nth(0, alAt(b, 1))
		tk := nth(1, alAt(b, 1))
		st := alAt(b, 2)
		expRef := func() any { if (pairp(expK) && alEq(alHead(expK), alSym("list"))) { return xanT18RefContainerElemRef(expK) }; return nil }()
		tlRef := func() any { if (pairp(tk) && alEq(alHead(tk), alSym("list"))) { return xanT18RefContainerElemRef(tk) }; return nil }()
		if (!(expRef == nil)) {
			return xanLetOk(
				(tr(xanT18CheckContainerArg(tid, tk, expK, st, genv, "cons tail")))(s2(xanT18ProveElemRef(expRef, hid, hk, alHead(tr), genv, "cons element"))),
				xanT18EvalConsBrs(alTail(brs), expK, genv, alCons(xanT18MkConsBr(hid, tid, expK, s2), acc)),
			)
		} else if (!(tlRef == nil)) {
			baseK := xanT12RefKBase(tlRef)
			widenExp := (pairp(expK) && alEq(alHead(expK), alSym("list")) && (expRef == nil))
			if alTruthy(widenExp) {
				if (!(alTruthy(xanKindCompatP(xanStripUtd(hk), alTail(expK))))) {
					return alCons(nil, alCat("cons element type mismatch: expected ", alStr(alTail(expK)), ", got ", alStr(hk)))
				} else {
					s0 := xanT18MarkUtdElem(st, hid, hk)
					return xanT18EvalConsBrs(alTail(brs), expK, genv, alCons(xanT18MkConsBr(hid, tid, expK, s0), acc))
				}
			} else {
				pr := xanT18ProveElemRef(tlRef, hid, hk, st, genv, "cons element")
				if alTruthy(alHead(pr)) {
					return xanT18EvalConsBrs(
						alTail(brs),
						expK,
						genv,
						alCons(xanT18MkConsBr(hid, tid, tk, alTail(pr)), acc),
					)
				} else if (!(alTruthy(xanKindCompatP(xanStripUtd(hk), baseK)))) {
					return alCons(nil, alCat("cons element type mismatch: expected ", alStr(baseK), ", got ", alStr(hk)))
				} else {
					s0 := xanT18MarkUtdElem(st, hid, hk)
					return xanT18EvalConsBrs(
						alTail(brs),
						expK,
						genv,
						alCons(xanT18MkConsBr(hid, tid, alCons(alSym("list"), baseK), s0), acc),
					)
				}
			}
		} else {
			return xanLetOk(
				(one(xanVcEvalConsBrs([]any{b}, expK, nil)))(),
				func() any {
					ob := alHead(one)
					return xanT18EvalConsBrs(
						alTail(brs),
						expK,
						genv,
						alCons([]any{alAt(ob, 0), alAt(ob, 1), xanT18MarkUtdElem(alAt(ob, 2), hid, hk)}, acc),
					)
				}(),
			)
		}
	}
}

// Prove `ref-k` on every element of a `(vec e1 ... eN)` call into expected refined `(vec . ref-k)`.
// local
func xanT18ProveVecElems(aids any, aks any, refK any, st any, genv any) any {
	if (aids == nil) {
		return alCons(true, st)
	} else {
		return xanLetOk(
			(s1(xanT18ProveElemRef(refK, alHead(aids), alHead(aks), st, genv, "vec element")))(),
			xanT18ProveVecElems(alTail(aids), alTail(aks), refK, s1, genv),
		)
	}
}

// Build `(vec e1 ... eN)` branches when `target-k` is a refined `(vec . ref-k)`.
// local
func xanT18EvalVecCtorRefBrs(brs any, targetK any, refK any, genv any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		aids := alAt(b, 0)
		aks := alAt(b, 1)
		st := alAt(b, 2)
		n := xanProperListLen(aids)
		return xanLetOk(
			(s1(xanT18ProveVecElems(aids, aks, refK, st, genv)))(),
			func() any {
				ar := xanStApp(s1, "vec", alSym("vec"), aids, targetK)
				return xanT18EvalVecCtorRefBrs(
					alTail(brs),
					targetK,
					refK,
					genv,
					alCons([]any{alHead(ar), targetK, xanStAssumeVlen(alTail(ar), alHead(ar), n)}, acc),
				)
			}(),
		)
	}
}

// Evaluate `(vec e1 ... eN)` against expected refined `(vec . ref-k)`.
func xanT18EvalVecCtorRef(args any, env any, st any, genv any, targetK any) any {
	refK := alTail(targetK)
	baseK := xanT12RefKBase(refK)
	alen := xanProperListLen(args)
	return xanLetOk(
		(ar(xanVcEvalArgsTyped(args, xanRepeatKind(alen, baseK, nil), env, st, genv)))(),
		xanT18EvalVecCtorRefBrs(ar, targetK, refK, genv, nil),
	)
}

// Evaluate quoted elements of `#(e1 ...)` against expected refined `(vec . ref-k)`.
// local
func xanT18EvalVecLitRefLoop(els any, baseK any, refK any, st any, genv any, acc any) any {
	if (els == nil) {
		return alCons(true, alCons(reverse(acc), st))
	} else {
		return xanLetOk(
			(r(xanVcEvalVecLitDatum(alHead(els), baseK, st)))(s2(xanT18ProveElemRef(refK, alHead(r), baseK, alTail(r), genv, "vector literal element"))),
			xanT18EvalVecLitRefLoop(alTail(els), baseK, refK, s2, genv, alCons(alHead(r), acc)),
		)
	}
}

// Evaluate `#(e1 ...)` literal when expected kind is refined `(vec . ref-k)`.
func xanT18EvalVecLitRef(st any, els any, targetK any, genv any) any {
	refK := alTail(targetK)
	baseK := xanT12RefKBase(refK)
	n := xanProperListLen(els)
	return xanLetOk(
		(er(xanT18EvalVecLitRefLoop(els, baseK, refK, st, genv, nil)))(),
		func() any {
			ar := xanStApp(alTail(er), "vec", alSym("vec"), alHead(er), targetK)
			return alCons(true, []any{[]any{alHead(ar), targetK, xanStAssumeVlen(alTail(ar), alHead(ar), n)}})
		}(),
	)
}

// Evaluate `(vec-make n init)` with cap `[0, 33554432]` and element refinement proof when expected.
// local
func xanT18EvalVecMakeBrs(brs any, expK any, genv any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		nid := nth(0, alAt(b, 0))
		vid := nth(1, alAt(b, 0))
		nk := nth(0, alAt(b, 1))
		vk := nth(1, alAt(b, 1))
		st := alAt(b, 2)
		expRef := func() any { if (pairp(expK) && alEq(alHead(expK), alSym("vec"))) { return xanT18RefContainerElemRef(expK) }; return nil }()
		if (!(alEq(nk, alSym("int")))) {
			return alCons(nil, alCat("vec-make size must be i64, got ", alStr(nk)))
		} else {
			return xanLetOk(
				(s1(xanVcProveRange(st, nid, 0, 33554432, "vec-make length cap")))(),
				func() any {
					if (!(expRef == nil)) {
						return xanLetOk(
							(s2(xanT18ProveElemRef(expRef, vid, vk, s1, genv, "vec-make element")))(),
							func() any {
								ar := xanStApp(s2, "vec-make", alSym("vec-make"), []any{nid, vid}, expK)
								lr := xanStVlen(alTail(ar), alHead(ar))
								s3 := xanStAddEqInt(alTail(lr), xanLinSub(xanLinVar(alHead(lr)), xanLinVar(nid)))
								return xanT18EvalVecMakeBrs(alTail(brs), expK, genv, alCons([]any{alHead(ar), expK, s3}, acc))
							}(),
						)
					} else {
						ek := func() any { if (pairp(expK) && alEq(alHead(expK), alSym("vec"))) { return alTail(expK) }; return xanStripUtd(vk) }()
						rk := alCons(alSym("vec"), ek)
						s2 := xanT18MarkUtdElem(s1, vid, vk)
						ar := xanStApp(s2, "vec-make", alSym("vec-make"), []any{nid, vid}, rk)
						lr := xanStVlen(alTail(ar), alHead(ar))
						s3 := xanStAddEqInt(alTail(lr), xanLinSub(xanLinVar(alHead(lr)), xanLinVar(nid)))
						return xanT18EvalVecMakeBrs(alTail(brs), expK, genv, alCons([]any{alHead(ar), rk, s3}, acc))
					}
				}(),
			)
		}
	}
}

// Evaluate `(vec-ref v i)` / `(at v i)` on refined `(vec . ref-k)`, yielding validated `base-k` with `ref-k` assumed.
func xanT18EvalVecRefBr(vId any, iId any, refK any, st any, genv any) any {
	baseK := xanT12RefKBase(refK)
	lr := xanStVlen(st, vId)
	lid := alHead(lr)
	s1 := alTail(lr)
	return xanLetOk(
		(r2(xanVcProveLe(s1, xanLinVarC(iId, -1), "vec-ref index >= 0")))(r3(xanVcProveLe(r2, xanLinLt(iId, lid), "vec-ref index < len"))),
		func() any {
			ar := xanStApp(r3, "vref:vec", alCons(alSym("vref"), alSym("vec")), []any{vId, iId}, baseK)
			return xanLetOk(
				(sts(xanT18AssumeElemRef(refK, alHead(ar), alTail(ar), genv)))(),
				alCons(true, xanVcStsToBrs(sts, alHead(ar), baseK, nil)),
			)
		}(),
	)
}

// Evaluate `(vec-ref v i)` / `(at v i)` over argument branches, supporting refined `(vec . ref-k)` and plain vec/tuple.
// local
func xanT18EvalVecRefBrs(op any, brs any, genv any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		ids := alAt(b, 0)
		ks := alAt(b, 1)
		st := alAt(b, 2)
		if (!(xanProperListLen(ids) == 2)) {
			return alCons(nil, alCat(alStr(op), " requires 2 args"))
		} else {
			k0 := nth(0, ks)
			k1 := nth(1, ks)
			refK := func() any { if (pairp(k0) && alEq(alHead(k0), alSym("vec"))) { return xanT18RefContainerElemRef(k0) }; return nil }()
			if (!(refK == nil)) {
				if (!(alEq(k1, alSym("int")))) {
					return alCons(nil, alCat(alStr(op), " requires int index, got ", alStr(k1)))
				} else {
					return xanLetOk(
						(rbs(xanT18EvalVecRefBr(nth(0, ids), nth(1, ids), refK, st, genv)))(),
						xanT18EvalVecRefBrs(op, alTail(brs), genv, xanRevAppend(rbs, acc)),
					)
				}
			} else {
				return xanLetOk(
					(br(xanVcVecOpRefBr(alSym("vec-ref"), ids, ks, st, 2)))(),
					xanT18EvalVecRefBrs(op, alTail(brs), genv, alCons(br, acc)),
				)
			}
		}
	}
}

// Evaluate `(vec-set v i val)` / `(put v i val)` on a vector, proving index bounds and element refinement.
// local
func xanT18EvalVecSetOne(vId any, iId any, xId any, vk any, ik any, xk any, st any, genv any, op any) any {
	if (!(pairp(vk) && alEq(alHead(vk), alSym("vec")))) {
		return alCons(nil, alCat(alStr(op), " requires parameterized (vec T), got ", alStr(vk)))
	} else if (!(alEq(ik, alSym("int")))) {
		return alCons(nil, alCat(alStr(op), " requires i64 index, got ", alStr(ik)))
	} else {
		ek := alTail(vk)
		refK := xanT18RefContainerElemRef(vk)
		lr := xanStVlen(st, vId)
		lid := alHead(lr)
		s1 := alTail(lr)
		return xanLetOk(
			(r1(xanVcProveLe(s1, xanLinVarC(iId, -1), alCat(alStr(op), " index >= 0"))))(r2(xanVcProveLe(r1, xanLinLt(iId, lid), alCat(alStr(op), " index < len")))),
			func() any {
				if (!(refK == nil)) {
					return xanLetOk(
						(r3(xanT18ProveElemRef(refK, xId, xk, r2, genv, alCat(alStr(op), " element"))))(),
						func() any {
							ar := xanStApp(r3, "vec-set", alSym("vec-set"), []any{vId, iId, xId}, vk)
							nid := alHead(ar)
							nlr := xanStVlen(alTail(ar), nid)
							s4 := xanStAddEqInt(alTail(nlr), xanLinSub(xanLinVar(alHead(nlr)), xanLinVar(lid)))
							vr := xanStApp(
								s4,
								"vref:vec",
								alCons(alSym("vref"), alSym("vec")),
								[]any{nid, iId},
								xanT12RefKBase(refK),
							)
							s5 := xanStAddTeq(alTail(vr), alHead(vr), xId)
							return alCons(true, []any{nid, vk, s5})
						}(),
					)
				} else if (!(alTruthy(xanKindGuardCompatP(xk, ek, true)))) {
					return alCons(nil, alCat(alStr(op), " element type mismatch: expected ", alStr(ek), ", got ", alStr(xk)))
				} else {
					return xanLetOk(
						(r3(func() any { if (alEq(xk, alSym("int")) && (alEq(ek, alSym("int")) || alTruthy(xanKindOptOrUnionHasIntP(ek)))) { return xanVcProveRange(r2, xId, xanFxMin(), xanFxMax(), alCat(alStr(op), " i64 fix61")) }; return alCons(true, r2) }()))(),
						func() any {
							r3b := xanT18MarkUtdElem(r3, xId, xk)
							ar := xanStApp(r3b, "vec-set", alSym("vec-set"), []any{vId, iId, xId}, vk)
							nid := alHead(ar)
							nlr := xanStVlen(alTail(ar), nid)
							s4 := xanStAddEqInt(alTail(nlr), xanLinSub(xanLinVar(alHead(nlr)), xanLinVar(lid)))
							return alCons(true, []any{nid, vk, s4})
						}(),
					)
				}
			}(),
		)
	}
}

// Evaluate `vec-set` across all argument branches.
// local
func xanT18EvalVecSetBrs(brs any, genv any, op any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		ids := alAt(b, 0)
		ks := alAt(b, 1)
		st := alAt(b, 2)
		if (!(xanProperListLen(ids) == 3)) {
			return alCons(nil, alCat(alStr(op), " requires 3 args"))
		} else {
			return xanLetOk(
				(br(
					xanT18EvalVecSetOne(
						nth(0, ids),
						nth(1, ids),
						nth(2, ids),
						nth(0, ks),
						nth(1, ks),
						nth(2, ks),
						st,
						genv,
						op,
					),
				))(),
				xanT18EvalVecSetBrs(alTail(brs), genv, op, alCons(br, acc)),
			)
		}
	}
}

// Evaluate `car`, `cdr`, or `nth` on refined-element lists (failing closed on unrefined lists or unproven bounds).
// local
func xanT18EvalListOpBrs(op any, brs any, genv any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		ids := alAt(b, 0)
		ks := alAt(b, 1)
		st := alAt(b, 2)
		if (alEq(op, alSym("car")) || alEq(op, alSym("cdr"))) {
			xsId := nth(0, ids)
			lk := nth(0, ks)
			refK := func() any { if (pairp(lk) && alEq(alHead(lk), alSym("list"))) { return xanT18RefContainerElemRef(lk) }; return nil }()
			if (refK == nil) {
				return alCons(nil, alCat("Unsupported or unmodeled op in verified contract/body: (", alStr(op), " ...)"))
			} else {
				lr := xanStVlen(st, xsId)
				lid := alHead(lr)
				s1 := alTail(lr)
				return xanLetOk(
					(s2(
						xanVcProveLe(
							s1,
							xanLinAdd(xanLinVarC(lid, -1), xanLinConst(1)),
							alCat(alStr(op), " requires non-empty list"),
						),
					))(),
					func() any {
						d := func() any { if alHas(alAt(s2, 1), xsId) { return alGet(alAt(s2, 1), xsId) }; return nil }()
						if alEq(op, alSym("car")) {
							baseK := xanT12RefKBase(refK)
							hr := func() any { if ((!(d == nil)) && alEq(alAt(d, 0), alSym("app")) && alEq(alAt(d, 1), alSym("cons"))) { return alCons(nth(0, alAt(d, 2)), s2) }; return xanStApp(s2, "car", alSym("car"), []any{xsId}, baseK) }()
							return xanLetOk(
								(sts(xanT18AssumeElemRef(refK, alHead(hr), alTail(hr), genv)))(),
								xanT18EvalListOpBrs(
									op,
									alTail(brs),
									genv,
									xanRevAppend(xanVcStsToBrs(sts, alHead(hr), baseK, nil), acc),
								),
							)
						} else {
							tr := func() any { if ((!(d == nil)) && alEq(alAt(d, 0), alSym("app")) && alEq(alAt(d, 1), alSym("cons"))) { return alCons(nth(1, alAt(d, 2)), s2) }; return xanStApp(s2, "cdr", alSym("cdr"), []any{xsId}, lk) }()
							tid := alHead(tr)
							nlr := xanStVlen(alTail(tr), tid)
							s3 := xanStAddEqInt(
								alTail(nlr),
								xanLinSub(xanLinVar(alHead(nlr)), xanLinAdd(xanLinVar(lid), xanLinConst(-1))),
							)
							return xanT18EvalListOpBrs(op, alTail(brs), genv, alCons([]any{tid, lk, s3}, acc))
						}
					}(),
				)
			}
		} else {
			iId := nth(0, ids)
			xsId := nth(1, ids)
			ik := nth(0, ks)
			lk := nth(1, ks)
			refK := func() any { if (pairp(lk) && alEq(alHead(lk), alSym("list"))) { return xanT18RefContainerElemRef(lk) }; return nil }()
			if (refK == nil) {
				return alCons(nil, "Unsupported or unmodeled op in verified contract/body: (nth ...)")
			} else if (!(alEq(ik, alSym("int")))) {
				return alCons(nil, alCat("nth requires i64 index, got ", alStr(ik)))
			} else {
				baseK := xanT12RefKBase(refK)
				lr := xanStVlen(st, xsId)
				lid := alHead(lr)
				s1 := alTail(lr)
				return xanLetOk(
					(r1(xanVcProveLe(s1, xanLinVarC(iId, -1), "nth index >= 0")))(r2(xanVcProveLe(r1, xanLinLt(iId, lid), "nth index < len"))),
					func() any {
						ar := xanStApp(r2, "nth", alSym("nth"), []any{iId, xsId}, baseK)
						return xanLetOk(
							(sts(xanT18AssumeElemRef(refK, alHead(ar), alTail(ar), genv)))(),
							xanT18EvalListOpBrs(
								op,
								alTail(brs),
								genv,
								xanRevAppend(xanVcStsToBrs(sts, alHead(ar), baseK, nil), acc),
							),
						)
					}(),
				)
			}
		}
	}
}

// Evaluate `pvec-len`, `pvec-ref`, `pvec-set`, `pvec-push` over argument branches.
// local
func xanT18EvalPvecOpBrs(op any, brs any, expK any, genv any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		ids := alAt(b, 0)
		ks := alAt(b, 1)
		st := alAt(b, 2)
		if alEq(op, alSym("pvec-len")) {
			pk := nth(0, ks)
			if (!(alEq(pk, alSym("pvec")) ||
				alEq(pk, alSym("empty-pvec")) ||
				(pairp(pk) && alEq(alHead(pk), alSym("pvec"))))) {
				return alCons(nil, alCat("pvec-len requires pvec, got ", alStr(pk)))
			} else {
				lr := xanStVlen(st, nth(0, ids))
				return xanT18EvalPvecOpBrs(
					op,
					alTail(brs),
					expK,
					genv,
					alCons([]any{alHead(lr), alSym("int"), alTail(lr)}, acc),
				)
			}
		} else if alEq(op, alSym("pvec-ref")) {
			pvId := nth(0, ids)
			iId := nth(1, ids)
			pk := nth(0, ks)
			ik := nth(1, ks)
			refK := func() any { if (pairp(pk) && alEq(alHead(pk), alSym("pvec"))) { return xanT18RefContainerElemRef(pk) }; return nil }()
			if (!(pairp(pk) && alEq(alHead(pk), alSym("pvec")) && alEq(ik, alSym("int")))) {
				return alCons(nil, alCat("pvec-ref requires (pvec T) and i64 index, got ", alStr(pk), " and ", alStr(ik)))
			} else {
				lr := xanStVlen(st, pvId)
				lid := alHead(lr)
				s1 := alTail(lr)
				return xanLetOk(
					(r1(xanVcProveLe(s1, xanLinVarC(iId, -1), "pvec-ref index >= 0")))(r2(xanVcProveLe(r1, xanLinLt(iId, lid), "pvec-ref index < len"))),
					func() any {
						if (!(refK == nil)) {
							baseK := xanT12RefKBase(refK)
							ar := xanStApp(r2, "vref:pvec", alCons(alSym("vref"), alSym("pvec")), []any{pvId, iId}, baseK)
							return xanLetOk(
								(sts(xanT18AssumeElemRef(refK, alHead(ar), alTail(ar), genv)))(),
								xanT18EvalPvecOpBrs(
									op,
									alTail(brs),
									expK,
									genv,
									xanRevAppend(xanVcStsToBrs(sts, alHead(ar), baseK, nil), acc),
								),
							)
						} else {
							ar := xanStApp(r2, "vref:pvec", alCons(alSym("vref"), alSym("pvec")), []any{pvId, iId}, alTail(pk))
							return xanT18EvalPvecOpBrs(
								op,
								alTail(brs),
								expK,
								genv,
								alCons([]any{alHead(ar), xanUtdKind(alTail(pk)), alTail(ar)}, acc),
							)
						}
					}(),
				)
			}
		} else if alEq(op, alSym("pvec-set")) {
			pvId := nth(0, ids)
			iId := nth(1, ids)
			xId := nth(2, ids)
			pk := nth(0, ks)
			ik := nth(1, ks)
			xk := nth(2, ks)
			refK := func() any { if (pairp(pk) && alEq(alHead(pk), alSym("pvec"))) { return xanT18RefContainerElemRef(pk) }; return nil }()
			if (!(pairp(pk) && alEq(alHead(pk), alSym("pvec")) && alEq(ik, alSym("int")))) {
				return alCons(nil, alCat("pvec-set requires (pvec T) and i64 index, got ", alStr(pk)))
			} else {
				lr := xanStVlen(st, pvId)
				lid := alHead(lr)
				s1 := alTail(lr)
				return xanLetOk(
					(r1(xanVcProveLe(s1, xanLinVarC(iId, -1), "pvec-set index >= 0")))(r2(xanVcProveLe(r1, xanLinLt(iId, lid), "pvec-set index < len"))),
					func() any {
						if (!(refK == nil)) {
							return xanLetOk(
								(r3(xanT18ProveElemRef(refK, xId, xk, r2, genv, "pvec-set element")))(),
								func() any {
									ar := xanStApp(r3, "pvec-set", alSym("pvec-set"), []any{pvId, iId, xId}, pk)
									nid := alHead(ar)
									nlr := xanStVlen(alTail(ar), nid)
									s4 := xanStAddEqInt(alTail(nlr), xanLinSub(xanLinVar(alHead(nlr)), xanLinVar(lid)))
									vr := xanStApp(
										s4,
										"vref:pvec",
										alCons(alSym("vref"), alSym("pvec")),
										[]any{nid, iId},
										xanT12RefKBase(refK),
									)
									s5 := xanStAddTeq(alTail(vr), alHead(vr), xId)
									return xanT18EvalPvecOpBrs(op, alTail(brs), expK, genv, alCons([]any{nid, pk, s5}, acc))
								}(),
							)
						} else if (!(alTruthy(xanKindGuardCompatP(xk, alTail(pk), true)))) {
							return alCons(nil, alCat("pvec-set element type mismatch: expected ", alStr(alTail(pk)), ", got ", alStr(xk)))
						} else {
							r3 := xanT18MarkUtdElem(r2, xId, xk)
							ar := xanStApp(r3, "pvec-set", alSym("pvec-set"), []any{pvId, iId, xId}, pk)
							nid := alHead(ar)
							nlr := xanStVlen(alTail(ar), nid)
							s4 := xanStAddEqInt(alTail(nlr), xanLinSub(xanLinVar(alHead(nlr)), xanLinVar(lid)))
							return xanT18EvalPvecOpBrs(op, alTail(brs), expK, genv, alCons([]any{nid, pk, s4}, acc))
						}
					}(),
				)
			}
		} else {
			return xanLetOk(
				(br(xanT18EvalPvecPushOne(nth(0, ids), nth(1, ids), nth(0, ks), nth(1, ks), st, expK, genv)))(),
				xanT18EvalPvecOpBrs(op, alTail(brs), expK, genv, alCons(br, acc)),
			)
		}
	}
}

// Evaluate one branch of `(pvec-push pv val)`, promoting `'empty-pvec` and proving element refinements.
// local
func xanT18EvalPvecPushOne(pvId any, xId any, pk0 any, xk any, st any, expK any, genv any) any {
	pk := func() any {
		if (alEq(pk0, alSym("empty-pvec")) && pairp(expK) && alEq(alHead(expK), alSym("pvec"))) {
			return expK
		} else if alEq(pk0, alSym("empty-pvec")) {
			return alCons(alSym("pvec"), xanT12SymView(xanStripUtd(xk)))
		} else {
			return pk0
		}
	}()
	refK := func() any { if (pairp(pk) && alEq(alHead(pk), alSym("pvec"))) { return xanT18RefContainerElemRef(pk) }; return nil }()
	if (!(pairp(pk) && alEq(alHead(pk), alSym("pvec")))) {
		return alCons(nil, alCat("pvec-push requires pvec, got ", alStr(pk0)))
	} else {
		lr := xanStVlen(st, pvId)
		lid := alHead(lr)
		s1 := alTail(lr)
		if (!(refK == nil)) {
			return xanLetOk(
				(s2(xanT18ProveElemRef(refK, xId, xk, s1, genv, "pvec-push element")))(),
				func() any {
					ar := xanStApp(s2, "pvec-push", alSym("pvec-push"), []any{pvId, xId}, pk)
					nid := alHead(ar)
					nlr := xanStVlen(alTail(ar), nid)
					s3 := xanStAddEqInt(
						alTail(nlr),
						xanLinSub(xanLinVar(alHead(nlr)), xanLinAdd(xanLinVar(lid), xanLinConst(1))),
					)
					vr := xanStApp(
						s3,
						"vref:pvec",
						alCons(alSym("vref"), alSym("pvec")),
						[]any{nid, lid},
						xanT12RefKBase(refK),
					)
					s4 := xanStAddTeq(alTail(vr), alHead(vr), xId)
					return alCons(true, []any{nid, pk, s4})
				}(),
			)
		} else if (!(alTruthy(xanKindGuardCompatP(xk, alTail(pk), true)))) {
			return alCons(nil, alCat("pvec-push element type mismatch: expected ", alStr(alTail(pk)), ", got ", alStr(xk)))
		} else {
			s2 := xanT18MarkUtdElem(s1, xId, xk)
			ar := xanStApp(s2, "pvec-push", alSym("pvec-push"), []any{pvId, xId}, pk)
			nid := alHead(ar)
			nlr := xanStVlen(alTail(ar), nid)
			s3 := xanStAddEqInt(
				alTail(nlr),
				xanLinSub(xanLinVar(alHead(nlr)), xanLinAdd(xanLinVar(lid), xanLinConst(1))),
			)
			return alCons(true, []any{nid, pk, s3})
		}
	}
}

// Check map key compatibility and fix61 bounds when the declared map key type is `i64`.
// local
func xanT18CheckMapKey(kId any, kk0 any, wantKk any, st any, op any) any {
	if (!(alTruthy(xanKindCompatP(kk0, wantKk)))) {
		return alCons(nil, alCat(alStr(op), " key type mismatch: expected ", alStr(wantKk), ", got ", alStr(kk0)))
	} else if alEq(wantKk, alSym("int")) {
		return xanVcProveRange(st, kId, xanFxMin(), xanFxMax(), alCat(alStr(op), " key fix61"))
	} else {
		return alCons(true, st)
	}
}

// Evaluate `(has m k)` / `(map-has m k)` over map branches.
// local
func xanT18EvalMapHasBrs(op any, brs any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		mId := nth(0, alAt(b, 0))
		kId := nth(1, alAt(b, 0))
		mk := nth(0, alAt(b, 1))
		kk := nth(1, alAt(b, 1))
		st := alAt(b, 2)
		if alEq(mk, alSym("empty-map")) {
			return xanT18EvalMapHasBrs(op, alTail(brs), alCons([]any{xanStFalseId(), alSym("bool"), st}, acc))
		} else if (!(pairp(mk) && alEq(alHead(mk), alSym("map")) && pairp(alTail(mk)))) {
			return alCons(nil, alCat(alStr(op), " requires parameterized (map K V), got ", alStr(mk)))
		} else {
			return xanLetOk(
				(s1(xanT18CheckMapKey(kId, kk, alHead(alTail(mk)), st, op)))(),
				func() any {
					ar := xanStApp(s1, "map-has", alSym("map-has"), []any{mId, kId}, alSym("bool"))
					return xanT18EvalMapHasBrs(op, alTail(brs), alCons([]any{alHead(ar), alSym("bool"), alTail(ar)}, acc))
				}(),
			)
		}
	}
}

// Evaluate `(get m k)` / `(map-get m k)` on refined `(map K P)`: present yields validated P, absent yields nil.
// local
func xanT18EvalMapGetBrs(op any, brs any, genv any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		mId := nth(0, alAt(b, 0))
		kId := nth(1, alAt(b, 0))
		mk := nth(0, alAt(b, 1))
		kk := nth(1, alAt(b, 1))
		st := alAt(b, 2)
		refK := func() any { if (pairp(mk) && alEq(alHead(mk), alSym("map"))) { return xanT18RefContainerElemRef(mk) }; return nil }()
		if alEq(mk, alSym("empty-map")) {
			return xanT18EvalMapGetBrs(
				op,
				alTail(brs),
				genv,
				alCons([]any{xanStFalseId(), alSym("null"), st}, acc),
			)
		} else if (refK == nil) {
			return alCons(nil, alCat("Unsupported or unmodeled op in verified contract/body: (", alStr(op), " ...)"))
		} else {
			return xanLetOk(
				(s1(xanT18CheckMapKey(kId, kk, alHead(alTail(mk)), st, op)))(),
				func() any {
					hr := xanStApp(s1, "map-has", alSym("map-has"), []any{mId, kId}, alSym("bool"))
					hid := alHead(hr)
					s2 := alTail(hr)
					stP := xanStAddTne(xanStAddTeq(s2, hid, xanStTrueId()), hid, xanStFalseId())
					stA := xanStAddTeq(s2, hid, xanStFalseId())
					return xanLetOk(
						(ps(xanVcPruneStates([]any{stP}, nil)))(
							as(xanVcPruneStates([]any{stA}, nil)),
							pbrs(xanT18MapPresentBrs(ps, mId, kId, refK, genv, nil)),
						),
						func() any {
							abrs := xanVcStsToBrs(as, xanStFalseId(), alSym("null"), nil)
							return xanT18EvalMapGetBrs(op, alTail(brs), genv, xanRevAppend(xanAppendFast(pbrs, abrs), acc))
						}(),
					)
				}(),
			)
		}
	}
}

// On surviving present states of a refined map lookup, intern `map-get(m, k)` and assume `ref-k`.
// local
func xanT18MapPresentBrs(sts any, mId any, kId any, refK any, genv any, acc any) any {
	if (sts == nil) {
		return alCons(true, reverse(acc))
	} else {
		baseK := xanT12RefKBase(refK)
		vr := xanStApp(alHead(sts), "map-get", alSym("map-get"), []any{mId, kId}, baseK)
		return xanLetOk(
			(asts(xanT18AssumeElemRef(refK, alHead(vr), alTail(vr), genv)))(),
			xanT18MapPresentBrs(
				alTail(sts),
				mId,
				kId,
				refK,
				genv,
				xanRevAppend(xanVcStsToBrs(asts, alHead(vr), baseK, nil), acc),
			),
		)
	}
}

// Evaluate `(put m k v)` / `(map-put m k v)` on a map or vector (`put` dispatches to `vec-set` on vectors).
// local
func xanT18EvalPutBrs(op any, brs any, expK any, genv any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		mId := nth(0, alAt(b, 0))
		kId := nth(1, alAt(b, 0))
		vId := nth(2, alAt(b, 0))
		mk0 := nth(0, alAt(b, 1))
		kk := nth(1, alAt(b, 1))
		vk := nth(2, alAt(b, 1))
		st := alAt(b, 2)
		if (alEq(op, alSym("put")) && pairp(mk0) && alEq(alHead(mk0), alSym("vec"))) {
			return xanLetOk(
				(br(xanT18EvalVecSetOne(mId, kId, vId, mk0, kk, vk, st, genv, op)))(),
				xanT18EvalPutBrs(op, alTail(brs), expK, genv, alCons(br, acc)),
			)
		} else {
			mk := func() any {
				if (alEq(mk0, alSym("empty-map")) && pairp(expK) && alEq(alHead(expK), alSym("map"))) {
					return expK
				} else if alEq(mk0, alSym("empty-map")) {
					return alCons(alSym("map"), alCons(xanT12SymView(xanStripUtd(kk)), xanT12SymView(xanStripUtd(vk))))
				} else {
					return mk0
				}
			}()
			refK := func() any { if (pairp(mk) && alEq(alHead(mk), alSym("map"))) { return xanT18RefContainerElemRef(mk) }; return nil }()
			if (!(pairp(mk) && alEq(alHead(mk), alSym("map")) && pairp(alTail(mk)))) {
				return alCons(nil, alCat(alStr(op), " requires parameterized (map K V) or (vec T), got ", alStr(mk0)))
			} else {
				return xanLetOk(
					(s1(xanT18CheckMapKey(kId, kk, alHead(alTail(mk)), st, op)))(),
					func() any {
						if (!(refK == nil)) {
							return xanLetOk(
								(s2(xanT18ProveElemRef(refK, vId, vk, s1, genv, alCat(alStr(op), " map value"))))(),
								func() any {
									ar := xanStApp(s2, "map-put", alSym("map-put"), []any{mId, kId, vId}, mk)
									nid := alHead(ar)
									hr := xanStApp(alTail(ar), "map-has", alSym("map-has"), []any{nid, kId}, alSym("bool"))
									s3 := xanStAddTne(xanStAddTeq(alTail(hr), alHead(hr), xanStTrueId()), alHead(hr), xanStFalseId())
									vr := xanStApp(s3, "map-get", alSym("map-get"), []any{nid, kId}, xanT12RefKBase(refK))
									s4 := xanStAddTeq(alTail(vr), alHead(vr), vId)
									return xanT18EvalPutBrs(op, alTail(brs), expK, genv, alCons([]any{nid, mk, s4}, acc))
								}(),
							)
						} else if (!(alTruthy(xanKindGuardCompatP(vk, alTail(alTail(mk)), true)))) {
							return alCons(nil, alCat(alStr(op), " map value type mismatch: expected ", alStr(alTail(alTail(mk))), ", got ", alStr(vk)))
						} else {
							s2 := xanT18MarkUtdElem(s1, vId, vk)
							ar := xanStApp(s2, "map-put", alSym("map-put"), []any{mId, kId, vId}, mk)
							return xanT18EvalPutBrs(op, alTail(brs), expK, genv, alCons([]any{alHead(ar), mk, alTail(ar)}, acc))
						}
					}(),
				)
			}
		}
	}
}

// Evaluate `(del m k)` / `(map-del m k)` on a refined map, preserving the universal element invariant.
// local
func xanT18EvalDelBrs(op any, brs any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		mId := nth(0, alAt(b, 0))
		kId := nth(1, alAt(b, 0))
		mk := nth(0, alAt(b, 1))
		kk := nth(1, alAt(b, 1))
		st := alAt(b, 2)
		if (!(pairp(mk) &&
			alEq(alHead(mk), alSym("map")) &&
			pairp(alTail(mk)) &&
			alTruthy(xanT18RefContainerKindP(mk)))) {
			return alCons(nil, alCat("Unsupported or unmodeled op in verified contract/body: (", alStr(op), " ...)"))
		} else {
			return xanLetOk(
				(s1(xanT18CheckMapKey(kId, kk, alHead(alTail(mk)), st, op)))(),
				func() any {
					ar := xanStApp(s1, "map-del", alSym("map-del"), []any{mId, kId}, mk)
					nid := alHead(ar)
					hr := xanStApp(alTail(ar), "map-has", alSym("map-has"), []any{nid, kId}, alSym("bool"))
					s2 := xanStAddTeq(alTail(hr), alHead(hr), xanStFalseId())
					return xanT18EvalDelBrs(op, alTail(brs), alCons([]any{nid, mk, s2}, acc))
				}(),
			)
		}
	}
}

// Desugar `(map k1 v1 ... kN vN)` into nested `(map-put ... (make-map) k1 v1)` so duplicate keys never contradict.
// local
func xanT18DesugarMapLit(args any, acc any) any {
	if (args == nil) {
		return acc
	} else {
		return xanT18DesugarMapLit(
			alTail(alTail(args)),
			[]any{alSym("map-put"), acc, alHead(args), alHead(alTail(args))},
		)
	}
}

// Exact 2-branch evaluator for `get-or`/`map-get-or`/`vec-get-or`/`pvec-get-or`/`list-head-or` on refined containers.
func xanT18EvalGetOrRef(op any, brs any, genv any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(brs)
		ids := alAt(b, 0)
		ks := alAt(b, 1)
		st := alAt(b, 2)
		if (alEq(op, alSym("map-get-or")) || alEq(op, alSym("get-or"))) {
			return xanLetOk(
				(rbs(xanT18GetOrMapOne(op, ids, ks, st, genv)))(),
				xanT18EvalGetOrRef(op, alTail(brs), genv, xanRevAppend(rbs, acc)),
			)
		} else if (alEq(op, alSym("vec-get-or")) || alEq(op, alSym("pvec-get-or"))) {
			return xanLetOk(
				(rbs(xanT18GetOrVecOne(op, ids, ks, st, genv)))(),
				xanT18EvalGetOrRef(op, alTail(brs), genv, xanRevAppend(rbs, acc)),
			)
		} else {
			return xanLetOk(
				(rbs(xanT18GetOrListOne(ids, ks, st, genv)))(),
				xanT18EvalGetOrRef(op, alTail(brs), genv, xanRevAppend(rbs, acc)),
			)
		}
	}
}

// Exact hit/miss branch split for `(get-or m k d)` on refined `(map K P)`.
// local
func xanT18GetOrMapOne(op any, ids any, ks any, st any, genv any) any {
	if (!(xanProperListLen(ids) == 3)) {
		return alCons(nil, alCat(alStr(op), " requires 3 args"))
	} else {
		mId := nth(0, ids)
		kId := nth(1, ids)
		dId := nth(2, ids)
		mk := nth(0, ks)
		kk := nth(1, ks)
		dk := nth(2, ks)
		refK := xanT18RefContainerElemRef(mk)
		if (refK == nil) {
			return xanVcEvalSafeStdlib(op, []any{[]any{ids, ks, st}}, nil)
		} else if (!(alTruthy(xanKindCompatP(xanStripUtd(dk), xanT12RefKBase(refK))))) {
			return alCons(nil, alCat(alStr(op), " default type mismatch"))
		} else {
			return xanLetOk(
				(s1(xanT18CheckMapKey(kId, kk, alHead(alTail(mk)), st, op)))(),
				func() any {
					hr := xanStApp(s1, "map-has", alSym("map-has"), []any{mId, kId}, alSym("bool"))
					hid := alHead(hr)
					s2 := alTail(hr)
					stP := xanStAddTne(xanStAddTeq(s2, hid, xanStTrueId()), hid, xanStFalseId())
					stA := xanStAddTeq(s2, hid, xanStFalseId())
					return xanLetOk(
						(ps(xanVcPruneStates([]any{stP}, nil)))(
							as(xanVcPruneStates([]any{stA}, nil)),
							pbrs(xanT18MapPresentBrs(ps, mId, kId, refK, genv, nil)),
						),
						alCons(true, xanAppendFast(pbrs, xanVcStsToBrs(as, dId, dk, nil))),
					)
				}(),
			)
		}
	}
}

// Exact in-bounds, wrapped-negative, and out-of-bounds branch split for `vec-get-or` / `pvec-get-or` on refined
// `(vec P)` / `(pvec P)`, matching runtime negative-index wrap (`idx = if i < 0 then i + len else i`).
// local
func xanT18GetOrVecOne(op any, ids any, ks any, st any, genv any) any {
	if (!(xanProperListLen(ids) == 3)) {
		return alCons(nil, alCat(alStr(op), " requires 3 args"))
	} else {
		vId := nth(0, ids)
		iId := nth(1, ids)
		dId := nth(2, ids)
		vk := nth(0, ks)
		ik := nth(1, ks)
		dk := nth(2, ks)
		tag := func() any { if alEq(op, alSym("vec-get-or")) { return alSym("vec") }; return alSym("pvec") }()
		refK := func() any { if (pairp(vk) && alEq(alHead(vk), tag)) { return xanT18RefContainerElemRef(vk) }; return nil }()
		if (refK == nil) {
			return xanVcEvalSafeStdlib(op, []any{[]any{ids, ks, st}}, nil)
		} else if (!(alEq(ik, alSym("int")))) {
			return alCons(nil, alCat(alStr(op), " requires i64 index"))
		} else if (!(alTruthy(xanKindCompatP(xanStripUtd(dk), xanT12RefKBase(refK))))) {
			return alCons(nil, alCat(alStr(op), " default type mismatch"))
		} else {
			lr := xanStVlen(st, vId)
			lid := alHead(lr)
			s1 := alTail(lr)
			stIn := xanStAddLe(xanStAddLe(s1, xanLinVarC(iId, -1)), xanLinLt(iId, lid))
			stWr := xanStAddLe(
				xanStAddLe(s1, xanLinAdd(xanLinVar(iId), xanLinConst(1))),
				xanLinAdd(xanLinVarC(iId, -1), xanLinVarC(lid, -1)),
			)
			stLo := xanStAddLe(s1, xanLinAdd(xanLinAdd(xanLinVar(iId), xanLinVar(lid)), xanLinConst(1)))
			stHi := xanStAddLe(s1, xanLinDiff(lid, iId))
			return xanLetOk(
				(ins(xanVcPruneStates([]any{stIn}, nil)))(
					wrs(xanVcPruneStates([]any{stWr}, nil)),
					outs(xanVcPruneStates([]any{stLo, stHi}, nil)),
					ibrs(xanT18VrefInboundsBrs(ins, vId, iId, tag, refK, genv, nil)),
					wbrs(xanT18VrefWrappedBrs(wrs, vId, iId, lid, tag, refK, genv, nil)),
				),
				alCons(true, xanAppendFast(ibrs, xanAppendFast(wbrs, xanVcStsToBrs(outs, dId, dk, nil)))),
			)
		}
	}
}

// On surviving wrapped-negative states (`-len <= i < 0`), compute `w = i + len`, intern `vref(v, w)`, and assume `ref-k`.
// local
func xanT18VrefWrappedBrs(sts any, vId any, iId any, lid any, tag any, refK any, genv any, acc any) any {
	if (sts == nil) {
		return alCons(true, reverse(acc))
	} else {
		baseK := xanT12RefKBase(refK)
		arw := xanStAllocFresh(alHead(sts), []any{alSym("var"), "__xan_widx", alSym("int")})
		wid := alHead(arw)
		s1 := xanStAddEqInt(alTail(arw), xanLinSub(xanLinVar(wid), xanLinAdd(xanLinVar(iId), xanLinVar(lid))))
		wc := xanVcKnownConst(wid, alAt(s1, 3))
		ir := func() any { if (wc == nil) { return alCons(wid, s1) }; return xanStIntConst(s1, wc) }()
		vr := xanStApp(
			alTail(ir),
			alCat("vref:", alStr(tag)),
			alCons(alSym("vref"), tag),
			[]any{vId, alHead(ir)},
			baseK,
		)
		return xanLetOk(
			(asts(xanT18AssumeElemRef(refK, alHead(vr), alTail(vr), genv)))(),
			xanT18VrefWrappedBrs(
				alTail(sts),
				vId,
				iId,
				lid,
				tag,
				refK,
				genv,
				xanRevAppend(xanVcStsToBrs(asts, alHead(vr), baseK, nil), acc),
			),
		)
	}
}

// On surviving in-bounds states of refined `vec-get-or` / `pvec-get-or`, intern `vref` and assume `ref-k`.
// local
func xanT18VrefInboundsBrs(sts any, vId any, iId any, tag any, refK any, genv any, acc any) any {
	if (sts == nil) {
		return alCons(true, reverse(acc))
	} else {
		baseK := xanT12RefKBase(refK)
		vr := xanStApp(
			alHead(sts),
			alCat("vref:", alStr(tag)),
			alCons(alSym("vref"), tag),
			[]any{vId, iId},
			baseK,
		)
		return xanLetOk(
			(asts(xanT18AssumeElemRef(refK, alHead(vr), alTail(vr), genv)))(),
			xanT18VrefInboundsBrs(
				alTail(sts),
				vId,
				iId,
				tag,
				refK,
				genv,
				xanRevAppend(xanVcStsToBrs(asts, alHead(vr), baseK, nil), acc),
			),
		)
	}
}

// Exact non-empty/empty branch split for `(list-head-or xs d)` on refined `(list P)`.
// local
func xanT18GetOrListOne(ids any, ks any, st any, genv any) any {
	if (!(xanProperListLen(ids) == 2)) {
		return alCons(nil, "list-head-or requires 2 args")
	} else {
		xsId := nth(0, ids)
		dId := nth(1, ids)
		lk := nth(0, ks)
		dk := nth(1, ks)
		refK := func() any { if (pairp(lk) && alEq(alHead(lk), alSym("list"))) { return xanT18RefContainerElemRef(lk) }; return nil }()
		if (refK == nil) {
			return xanVcEvalSafeStdlib(alSym("list-head-or"), []any{[]any{ids, ks, st}}, nil)
		} else if (!(alTruthy(xanKindCompatP(xanStripUtd(dk), xanT12RefKBase(refK))))) {
			return alCons(nil, "list-head-or default type mismatch")
		} else {
			lr := xanStVlen(st, xsId)
			lid := alHead(lr)
			s1 := alTail(lr)
			stNe := xanStAddLe(s1, xanLinAdd(xanLinVarC(lid, -1), xanLinConst(1)))
			stEm := xanStAddEqInt(s1, xanLinVar(lid))
			return xanLetOk(
				(nes(xanVcPruneStates([]any{stNe}, nil)))(
					ems(xanVcPruneStates([]any{stEm}, nil)),
					nbrs(xanT18CarNonemptyBrs(nes, xsId, refK, genv, nil)),
				),
				alCons(true, xanAppendFast(nbrs, xanVcStsToBrs(ems, dId, dk, nil))),
			)
		}
	}
}

// On surviving non-empty states of refined `list-head-or`, intern `car` and assume `ref-k`.
// local
func xanT18CarNonemptyBrs(sts any, xsId any, refK any, genv any, acc any) any {
	if (sts == nil) {
		return alCons(true, reverse(acc))
	} else {
		baseK := xanT12RefKBase(refK)
		cr := xanStApp(alHead(sts), "car", alSym("car"), []any{xsId}, baseK)
		return xanLetOk(
			(asts(xanT18AssumeElemRef(refK, alHead(cr), alTail(cr), genv)))(),
			xanT18CarNonemptyBrs(
				alTail(sts),
				xsId,
				refK,
				genv,
				xanRevAppend(xanVcStsToBrs(asts, alHead(cr), baseK, nil), acc),
			),
		)
	}
}

// Unified dispatch for Wave-T18 container operations invoked from `xan-vc-eval-app-b`.
func xanT18EvalOp(hd any, args any, alen any, env any, st any, genv any, expK any) any {
	if (alEq(hd, alSym("vec-ref")) || alEq(hd, alSym("at"))) {
		return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanT18EvalVecRefBrs(hd, ar, genv, nil))
	} else if alEq(hd, alSym("vec-make")) {
		if (!(alen == 2)) {
			return alCons(nil, "vec-make requires 2 args")
		} else {
			refK := func() any { if (pairp(expK) && alEq(alHead(expK), alSym("vec"))) { return xanT18RefContainerElemRef(expK) }; return nil }()
			ek := func() any { if (refK == nil) { return nil }; return xanT12RefKBase(refK) }()
			return xanLetOk(
				(ar(xanVcEvalArgsTyped(args, []any{alSym("int"), ek}, env, st, genv)))(),
				xanT18EvalVecMakeBrs(ar, expK, genv, nil),
			)
		}
	} else if alEq(hd, alSym("vec-set")) {
		return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanT18EvalVecSetBrs(ar, genv, hd, nil))
	} else if (alEq(hd, alSym("car")) || alEq(hd, alSym("cdr"))) {
		if (!(alen == 1)) {
			return alCons(nil, alCat(alStr(hd), " requires 1 arg"))
		} else {
			return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanT18EvalListOpBrs(hd, ar, genv, nil))
		}
	} else if alEq(hd, alSym("nth")) {
		if (!(alen == 2)) {
			return alCons(nil, "nth requires 2 args")
		} else {
			return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanT18EvalListOpBrs(hd, ar, genv, nil))
		}
	} else if alEq(hd, alSym("pvec-empty")) {
		if (!(alen == 0)) {
			return alCons(nil, "pvec-empty takes 0 args")
		} else {
			pk := func() any { if (pairp(expK) && alEq(alHead(expK), alSym("pvec"))) { return expK }; return alSym("empty-pvec") }()
			ar := xanStApp(st, "pvec-empty", alSym("pvec-empty"), nil, pk)
			return alCons(true, []any{[]any{alHead(ar), pk, xanStAssumeVlen(alTail(ar), alHead(ar), 0)}})
		}
	} else if (alEq(hd, alSym("pvec-len")) ||
		alEq(hd, alSym("pvec-ref")) ||
		alEq(hd, alSym("pvec-set")) ||
		alEq(hd, alSym("pvec-push"))) {
		return xanLetOk(
			(ar(xanVcEvalArgs(args, env, st, genv)))(),
			xanT18EvalPvecOpBrs(hd, ar, expK, genv, nil),
		)
	} else if alEq(hd, alSym("make-map")) {
		if (!(alen == 0)) {
			return alCons(nil, "make-map takes 0 args")
		} else {
			mk := func() any { if (pairp(expK) && alEq(alHead(expK), alSym("map"))) { return expK }; return alSym("empty-map") }()
			ar := xanStApp(st, "map-empty", alSym("map-empty"), nil, mk)
			return alCons(true, []any{[]any{alHead(ar), mk, alTail(ar)}})
		}
	} else if alEq(hd, alSym("map")) {
		if (!(alMod(alen, 2) == 0)) {
			return alCons(nil, "map requires an even number of key/value arguments")
		} else {
			return xanVcEval(xanT18DesugarMapLit(args, []any{alSym("make-map")}), env, st, genv, expK)
		}
	} else if (alEq(hd, alSym("has")) || alEq(hd, alSym("map-has"))) {
		if (!(alen == 2)) {
			return alCons(nil, alCat(alStr(hd), " requires 2 args"))
		} else {
			return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanT18EvalMapHasBrs(hd, ar, nil))
		}
	} else if (alEq(hd, alSym("get")) || alEq(hd, alSym("map-get"))) {
		if (!(alen == 2)) {
			return alCons(nil, alCat(alStr(hd), " requires 2 args"))
		} else {
			return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanT18EvalMapGetBrs(hd, ar, genv, nil))
		}
	} else if (alEq(hd, alSym("put")) || alEq(hd, alSym("map-put"))) {
		if (!(alen == 3)) {
			return alCons(nil, alCat(alStr(hd), " requires 3 args"))
		} else {
			return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanT18EvalPutBrs(hd, ar, expK, genv, nil))
		}
	} else if (alEq(hd, alSym("del")) || alEq(hd, alSym("map-del"))) {
		if (!(alen == 2)) {
			return alCons(nil, alCat(alStr(hd), " requires 2 args"))
		} else {
			return xanLetOk((ar(xanVcEvalArgs(args, env, st, genv)))(), xanT18EvalDelBrs(hd, ar, nil))
		}
	} else {
		return alCons(nil, alCat("Unsupported or unmodeled op in verified contract/body: (", alStr(hd), " ...)"))
	}
}

// Follow a chain of plain type aliases to see whether a symbol resolves to a refinement shape `(Base b pred...)`.
func xanT18RecFollowRefine(ty any, aliases any, depth int64) any {
	if (depth > 32) {
		return nil
	} else if (!(symbolp(ty) && (!(ty == nil)) && alHas(aliases, stringDowncase(alStr(ty))))) {
		return nil
	} else {
		body := alGet(aliases, stringDowncase(alStr(ty)))
		if (pairp(body) &&
			alTruthy(xanProperListP(body)) &&
			(xanProperListLen(body) >= 3) &&
			symbolp(alHead(body)) &&
			alTruthy(xanNameSymP(alHead(alTail(body)))) &&
			(!alTruthy(xanT15KwP(alHead(alTail(body))))) &&
			pairp(nth(2, body))) {
			return []any{alHead(body), alHead(alTail(body)), alTail(alTail(body))}
		} else if (symbolp(body) && (!(body == nil))) {
			return xanT18RecFollowRefine(body, aliases, alWrap((depth + 1)))
		} else {
			return nil
		}
	}
}

// Append an opaque `__xan_rest` field to open-record structs so extra keys are preserved and empty `&open` is valid.
func xanT18RecOpenStructFields(ri any, fs any) any {
	if alTruthy(alAt(ri, 1)) {
		return fs
	} else {
		return xanAppendFast(fs, []any{[]any{alSym("__xan_rest"), alSym("int")}})
	}
}

// Append a trailing `0` argument for `__xan_rest` when constructing an open-record struct from a map literal.
func xanT18RecOpenLitArgs(ri any, args any) any {
	if alTruthy(alAt(ri, 1)) {
		return args
	} else {
		return xanAppendFast(args, []any{0})
	}
}

// Field types that can never hold nil (copied predicate to keep xa_verify_t18 self-contained).
// local
func xanT18RecNonnilP(ty any) bool {
	return (symbolp(ty) &&
		(!(ty == nil)) &&
		(!(member(
			stringDowncase(alStr(ty)),
			[]any{
				"i64",
				"fixnum",
				"int",
				"integer",
				"num",
				"number",
				"f64",
				"str",
				"string",
				"sym",
				"symbol",
			},
		) == nil)))
}

// Emit contract clauses for refined record fields, narrowing non-nil optional keys via `(null __xan_v)` and linking
// their presence flag on `requires` so both `get-or` and `has` discharge optional refined fields soundly.
func xanT18RecRefClauses(head any, ri any, subj any, acc any) any {
	return xanT18RecRefFields(alAt(ri, 2), head, ri, subj, acc)
}

// Per-field loop of `xan-t18-rec-ref-clauses`.
// local
func xanT18RecRefFields(fs any, head any, ri any, subj any, acc any) any {
	if (fs == nil) {
		return acc
	} else {
		f := alHead(fs)
		kacc := xanT15RecOp(alAt(ri, 0), alCat("k", alStr(alAt(f, 3))))
		hacc := xanT15RecOp(alAt(ri, 0), alCat("h", alStr(alAt(f, 3))))
		nonnilOpt := alAnd((!(alTruthy(alAt(f, 1)))), func() any { return xanT18RecNonnilP(alAt(f, 2)) })
		acc2 := xanT18RecRefPreds(alAt(f, 5), head, kacc, hacc, alAt(f, 1), nonnilOpt, subj, acc)
		return xanT18RecRefFields(alTail(fs), head, ri, subj, acc2)
	}
}

// Emit one contract clause per refinement predicate of a record field.
// local
func xanT18RecRefPreds(ps any, head any, kacc any, hacc any, req bool, nonnilOpt bool, subj any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		g := func() any {
			if alTruthy(req) {
				return xanT15SubstSym(alHead(ps), alSym("__xan_fld"), []any{kacc, subj})
			} else if alTruthy(nonnilOpt) {
				return []any{
					alSym("let"),
					[]any{[]any{alSym("__xan_v"), []any{kacc, subj}}},
					[]any{
						alSym("or"),
						[]any{alSym("null"), alSym("__xan_v")},
						xanT15SubstSym(alHead(ps), alSym("__xan_fld"), alSym("__xan_v")),
					},
				}
			} else {
				return []any{
					alSym("or"),
					[]any{alSym("not"), []any{hacc, subj}},
					xanT15SubstSym(alHead(ps), alSym("__xan_fld"), []any{kacc, subj}),
				}
			}
		}()
		return xanT18RecRefPreds(
			alTail(ps),
			head,
			kacc,
			hacc,
			req,
			nonnilOpt,
			subj,
			alCons([]any{head, g}, acc),
		)
	}
}

// Look up a field record by key name in a field list.
// local
func xanT18RecFindField(fs any, k string) any {
	if (fs == nil) {
		return nil
	} else if alEqual(alAt(alHead(fs), 0), k) {
		return alHead(fs)
	} else {
		return xanT18RecFindField(alTail(fs), k)
	}
}

// Build projected constructor arguments from source record `__xan_src` into open destination `dst-ri`, or error string.
// local
func xanT18RecProjArgs(dfs any, srcRi any, acc any) any {
	if (dfs == nil) {
		restArg := func() any { if alTruthy(alAt(srcRi, 1)) { return 0 }; return []any{xanT15RecOp(alAt(srcRi, 0), "__xan_rest"), alSym("__xan_src")} }()
		return xanAppendFast(reverse(acc), []any{restArg})
	} else {
		df := alHead(dfs)
		k := alAt(df, 0)
		sf := xanT18RecFindField(alAt(srcRi, 2), k)
		if (sf == nil) {
			if alTruthy(alAt(df, 1)) {
				return alCat("Type error: record is missing required key ", k)
			} else if (!(alTruthy(alAt(srcRi, 1)))) {
				return alCat("Type error: open record may hold key ", k, " at another type")
			} else {
				return xanT18RecProjArgs(alTail(dfs), srcRi, alCons(nil, alCons(nil, acc)))
			}
		} else if (alTruthy(alAt(df, 1)) && (!(alTruthy(alAt(sf, 1))))) {
			return alCat("Type error: optional record key ", k, " cannot satisfy required key ", k)
		} else if (!(alEqual(alAt(sf, 2), alAt(df, 2)))) {
			return alCat("Type error: record key ", k, " expects ", formatSexp(alAt(df, 2)), ", got ", formatSexp(alAt(sf, 2)))
		} else {
			sk := []any{xanT15RecOp(alAt(srcRi, 0), alCat("k", alStr(alAt(sf, 3)))), alSym("__xan_src")}
			sh := func() any { if alTruthy(alAt(sf, 1)) { return true }; return []any{xanT15RecOp(alAt(srcRi, 0), alCat("h", alStr(alAt(sf, 3)))), alSym("__xan_src")} }()
			return xanT18RecProjArgs(
				alTail(dfs),
				srcRi,
				func() any { if alTruthy(alAt(df, 1)) { return alCons(sk, acc) }; return alCons(sh, alCons(sk, acc)) }(),
			)
		}
	}
}

// Link a direct `smake` field read `gid` to its constructor argument `farg`, and when an optional field `(? T)`
// holds a non-nil `T` value, link its `union-narrow` term to `farg` and mark `gid != nil`.
func xanT18LinkOptSmake(st any, gid any, farg any, fk any) any {
	s1 := xanStAddTeq(st, gid, farg)
	if (alTruthy(xanOptKindP(fk)) && alEqual(xanTermKind(farg, alAt(s1, 1)), alTail(fk))) {
		inner := alTail(fk)
		un := xanStApp(
			s1,
			alCat("union-narrow:", alStr(inner)),
			alCons(alSym("union-narrow"), inner),
			[]any{gid},
			inner,
		)
		s2 := xanStAddTeq(alTail(un), alHead(un), farg)
		if alTruthy(xanNonnullValidatedKindP(inner)) {
			nlr := xanStLit(s2, nil, fk)
			return xanStAddTne(alTail(nlr), gid, alHead(nlr))
		} else {
			return s2
		}
	} else {
		return s1
	}
}

// Sound width-subtyping projection of a closed or wider open record into an open record shape `dst-k`.
// Returns `(vec t projected-expr dst-k)` on success, `(vec nil msg nil)` on type error, or `nil` when `dst-k` is closed.
func xanT18RecCoerceOpen(expr any, srcK string, dstK string, rc any) any {
	srcRi := alMapGetOr(alAt(rc, 1), srcK, nil)
	dstRi := alMapGetOr(alAt(rc, 1), dstK, nil)
	if ((srcRi == nil) || (dstRi == nil) || alTruthy(alAt(dstRi, 1))) {
		return nil
	} else {
		pargs := xanT18RecProjArgs(alAt(dstRi, 2), srcRi, nil)
		if stringp(pargs) {
			return []any{nil, pargs, nil}
		} else {
			return []any{
				true,
				[]any{
					alSym("let"),
					[]any{[]any{alSym("__xan_src"), expr}},
					alCons(alSym(alCat("make-", stringDowncase(dstK))), pargs),
				},
				dstK,
			}
		}
	}
}

