// [Alien pure view (go) | 123 fns, 0 structs | 0 effectful]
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

// Polymorphic type inference and checking for built-in length, list, pair, and map primitives (`vec-len`, `len`,
// `list`, `cons`, `car`/`cdr`/`cadr`/`cddr`, `nth`/`elt`, `reverse`, `append`, `make-map`/`map-*`); returns `nil` if unhandled.
func xaGtypEvalBiPoly(hn any, argc any, args_orig any, arg_vals any, state any, dyn any) any {
	return alOr(
		xaGtypEvalBiPolyVec(hn, argc, arg_vals, state, dyn),
		func() any {
			return alOr(
				xaGtypEvalBiPolyActor(hn, argc, arg_vals, state, dyn),
				func() any {
					return alOr(
						xaGtypEvalBiPolyCons(hn, argc, args_orig, arg_vals, state, dyn),
						func() any {
							return alOr(
								xaGtypReadNegChk(
									hn,
									alHead(arg_vals),
									state,
									xaGtypEvalBiPolyCxr(hn, argc, arg_vals, state, dyn),
								),
								func() any {
									return alOr(
										xaGtypReadNegChk(
											hn,
											alHead(arg_vals),
											state,
											xaGtypEvalBiPolyCaar(hn, argc, arg_vals, state, dyn),
										),
										func() any {
											return alOr(
												xaGtypReadNegChk(
													hn,
													func() any { if alEqual(hn, "nth") { return nth(1, arg_vals) }; return alHead(arg_vals) }(),
													state,
													xaGtypEvalBiPolySeq(hn, argc, args_orig, arg_vals, state, dyn),
												),
												func() any {
													return xaGtypEvalBiPolyMap(hn, argc, args_orig, arg_vals, state, dyn)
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

// `eval-bi-poly` answer `res` of a read (`car`/`cdr`/`cadr`/`cddr`, `nth`, `elt`) from the container type `tc`, refused
// when it is `any` while `tc` owes a negative effect obligation (`xa-gtyp-vecref-neg-chk`), as a heterogeneous
// `(list 1 pure-g)` does; nil when the bucket did not handle the call.
// local
func xaGtypReadNegChk(hn any, tc any, state any, res any) any {
	if (res == nil) {
		return nil
	} else {
		return xaGtypVecrefNegChk(hn, tc, nil, state, res)
	}
}

// `eval-bi-poly` bucket for `vec-len`/`len`: bare-tagged arguments raise, every other shape resolves to `i64`.
// local
func xaGtypEvalBiPolyVec(hn any, argc any, arg_vals any, state any, dyn any) any {
	if (alEqual(hn, "vec-len") && alEqual(argc, 1)) {
		t0 := xaGtypDeref(alHead(arg_vals), alHead(dyn))
		if (pairp(t0) && alEqual(alHead(t0), "?")) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to vec-len expected non-nullable vec, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))
		} else if alTruthy(xaGtypIsPvecTypeP(t0)) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to vec-len expected vec, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))
		} else if (alTruthy(xaGtypNoLenP(t0)) ||
			(alTruthy(xaGtypOrP(t0)) && alTruthy(xaGtypOrNonVecP(nth(1, t0))))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to vec-len expected vec, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))
		} else if (alTruthy(xaGtypVecTpP(t0)) ||
			(stringp(xaGtypTpRefKind(t0)) && alTruthy(xaTypIsStructP(xaGtypTpRefKind(t0)))) ||
			alEqual(t0, "__err__") ||
			(pairp(t0) &&
				alEqual(alHead(t0), "g") &&
				(!(alTruthy(xaStrIn(nth(1, t0), "list", "pair", "map", "pvec", "future", "pid")))))) {
			return alCons("i64", dyn)
		} else if (pairp(t0) && alEqual(alHead(t0), "tp")) {
			dyn1 := xaGtypChkArgPairs(hn, arg_vals, []any{"vec"}, state, dyn)
			return alCons("i64", dyn1)
		} else if (alTruthy(xaGtypNonvecKnownP(t0)) && alTruthy(xaGtypGenCtxP(state))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to vec-len expected vec, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))
		} else {
			return alCons("i64", dyn)
		}
	} else if (alEqual(hn, "len") && alEqual(argc, 1)) {
		t0 := xaGtypDeref(alHead(arg_vals), alHead(dyn))
		if (alTruthy(xaGtypNoLenP(t0)) ||
			(alTruthy(xaGtypOrP(t0)) && alTruthy(xaGtypOrNonLenP(nth(1, t0)))) ||
			(alTruthy(xaGtypNolenKnownP(t0)) && alTruthy(xaGtypGenCtxP(state)))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to len expected str, vec, map, slice, or list, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))
		} else {
			return alCons("i64", dyn)
		}
	} else {
		return nil
	}
}

// `eval-bi-poly` bucket for concurrency ops (`force`, `send`, `monitor`): verifies `(future T)` / `(pid M)` shapes
// and feeds unknown destinations through unification variables so later calls narrow them.
// local
func xaGtypEvalBiPolyActor(hn any, argc any, arg_vals any, state any, dyn any) any {
	if (alEqual(hn, "force") && alEqual(argc, 1)) {
		t0 := xaGtypDeref(alHead(arg_vals), alHead(dyn))
		if ((t0 == nil) || alEqual(t0, "__err__") || alEqual(t0, "future")) {
			return alCons(nil, dyn)
		} else if alEqual(xaGtypTpRefKind(t0), "future") {
			return xaGtypVecrefNegChk(
				hn,
				t0,
				nil,
				state,
				alCons(func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypTpElem(t0, "#v") }; return nil }(), dyn),
			)
		} else if (pairp(t0) &&
			alEqual(alHead(t0), "g") &&
			alEqual(nth(1, t0), "future") &&
			alEqual(xaListLen(nth(2, t0)), 1)) {
			return alCons(xaGtypResolveEval(alHead(nth(2, t0)), alHead(dyn), nil), dyn)
		} else if (pairp(t0) && alEqual(alHead(t0), "uv")) {
			gid := alTail(dyn)
			uv := []any{"uv", gid}
			dyn1 := alCons(alHead(dyn), (gid + 1))
			dyn2 := xaGtypChkArgPairs(hn, arg_vals, []any{[]any{"g", "future", []any{uv}}}, state, dyn1)
			return alCons(xaGtypResolveEval(uv, alHead(dyn2), nil), dyn2)
		} else {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to force expected future, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))
		}
	} else if (alEqual(hn, "send") && alEqual(argc, 2)) {
		t0 := xaGtypDeref(nth(0, arg_vals), alHead(dyn))
		if ((t0 == nil) || alEqual(t0, "__err__") || alEqual(t0, "pid")) {
			return alCons(nil, dyn)
		} else if (pairp(t0) && alEqual(alHead(t0), "uv")) {
			gid := alTail(dyn)
			uv := []any{"uv", gid}
			__th_1 := alCons(alHead(dyn), (gid + 1))
			__th_2 := xaGtypChkArgPairs(
				hn,
				[]any{nth(0, arg_vals)},
				[]any{[]any{"g", "pid", []any{uv}}},
				state,
				__th_1,
			)
			__th_3 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{uv}, state, __th_2)
			return alCons(nil, __th_3)
		} else if (pairp(t0) &&
			alEqual(alHead(t0), "g") &&
			alEqual(nth(1, t0), "pid") &&
			alEqual(xaListLen(nth(2, t0)), 1)) {
			return alCons(nil, xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{alHead(nth(2, t0))}, state, dyn))
		} else if (alTruthy(xaGtypOrP(t0)) && alTruthy(xaGtypAllPidP(nth(1, t0)))) {
			return alCons(nil, xaGtypSendOrMsg(nth(1, t0), nth(1, arg_vals), state, dyn))
		} else {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to send expected pid, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))
		}
	} else if (alEqual(hn, "monitor") && alEqual(argc, 1)) {
		t0 := xaGtypDeref(alHead(arg_vals), alHead(dyn))
		if ((t0 == nil) || alEqual(t0, "__err__") || alEqual(t0, "pid")) {
			return alCons(nil, dyn)
		} else if (pairp(t0) && alEqual(alHead(t0), "uv")) {
			return alCons(nil, dyn)
		} else if (pairp(t0) && alEqual(alHead(t0), "g") && alEqual(nth(1, t0), "pid")) {
			return alCons(nil, dyn)
		} else if (alTruthy(xaGtypOrP(t0)) && alTruthy(xaGtypAllPidP(nth(1, t0)))) {
			return alCons(nil, dyn)
		} else {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to monitor expected pid, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))
		}
	} else {
		return nil
	}
}

// `eval-bi-poly` bucket for `list`/`cons`: builds a closed union for a `list`, specializes `cons` into `(list E)`
// when the tail is a known list (filling bottom slots), otherwise forms `(pair A B)`.
// local
func xaGtypEvalBiPolyCons(hn any, argc any, args_orig any, arg_vals any, state any, dyn any) any {
	if alEqual(hn, "list") {
		if (arg_vals == nil) {
			return alCons("nil", dyn)
		} else {
			jr := xaGtypJoinList(arg_vals, dyn, alVecRef(state, 10))
			jt := alHead(jr)
			dyn1 := alTail(jr)
			if alEqual(jt, "__het__") {
				sub1 := alHead(dyn1)
				hl := xaGtypMkHetList(arg_vals, sub1)
				if (alTruthy(alVecRef(state, 10)) &&
					(xaNthSafe(2, hl) == nil) &&
					alTruthy(xaGtypAnyFnP(arg_vals, sub1)) &&
					(xaGtypAnyTpP(arg_vals, sub1) == nil)) {
					return alCons([]any{"g", "list", []any{xaGtypMkOr(xaGtypResolveList(arg_vals, sub1, nil))}}, dyn1)
				} else {
					return alCons(hl, dyn1)
				}
			} else if alEqual(jt, "__err__") {
				gid := alTail(dyn1)
				return alCons([]any{"g", "list", []any{[]any{"uv", gid}}}, alCons(alHead(dyn1), (gid + 1)))
			} else if (jt == nil) {
				return alCons("list", dyn1)
			} else {
				return alCons([]any{"g", "list", []any{jt}}, dyn1)
			}
		}
	} else if (alEqual(hn, "cons") && alEqual(argc, 2)) {
		return xaGtypEvalBiConsArm(args_orig, arg_vals, state, dyn)
	} else {
		return nil
	}
}

// `cons` arm helper: keeps the `(list E)` shape when consing onto a known list (filling `E`'s bottoms from the head,
// and strict-joining typed pids when compatible), and otherwise synthesizes `(pair A B)`.
// local
func xaGtypEvalBiConsArm(args_orig any, arg_vals any, state any, dyn any) any {
	ta0 := xaGtypDerefRaw(nth(0, arg_vals), alHead(dyn))
	ta := xaGtypStripVecTp(ta0)
	tb := xaGtypDerefRaw(nth(1, arg_vals), alHead(dyn))
	if (alTruthy(xaGtypLitNilP(nth(1, args_orig))) || alEqual(tb, "nil")) {
		if ((ta == nil) || alEqual(ta, "__err__")) {
			return alCons("pair", dyn)
		} else {
			return alCons([]any{"g", "pair", []any{ta, "nil"}}, dyn)
		}
	} else if (pairp(tb) &&
		alEqual(alHead(tb), "g") &&
		alEqual(nth(1, tb), "list") &&
		alEqual(xaListLen(nth(2, tb)), 1)) {
		eb := xaGtypDeref(alHead(nth(2, tb)), alHead(dyn))
		sp := alVecRef(state, 10)
		if alTruthy(xaGtypJaWashP(ta, alHead(nth(2, tb)), alHead(dyn))) {
			return alCons([]any{"g", "pair", []any{ta, tb}}, dyn)
		} else if (alTruthy(sp) &&
			(alTruthy(xaGtypTypeHasTypedPidP(ta, alHead(dyn))) ||
				alTruthy(xaGtypTypeHasTypedPidP(eb, alHead(dyn)))) &&
			alTruthy(alHead(xaGtypCompatOne(ta0, xaGtypBotExp(ta, alHead(nth(2, tb)), alHead(dyn)), dyn)))) {
			jr := xaGtypJoinList([]any{ta, eb}, dyn, true)
			if ((alHead(jr) == nil) || alEqual(alHead(jr), "__het__")) {
				return alCons([]any{"g", "pair", []any{ta, tb}}, dyn)
			} else {
				return alCons([]any{"g", "list", []any{alHead(jr)}}, alTail(jr))
			}
		} else {
			ur := xaGtypCompatOne(ta0, xaGtypBotExp(ta, alHead(nth(2, tb)), alHead(dyn)), dyn)
			if alTruthy(alHead(ur)) {
				dyn1 := alTail(ur)
				rt := xaGtypResolveEval(tb, alHead(dyn1), nil)
				return alCons(func() any { if alTruthy(xaGtypLitBotP(rt)) { return []any{"g", "list", []any{xaGtypBotKeep(ta, alHead(nth(2, rt)), alHead(dyn1))}} }; return rt }(), dyn1)
			} else {
				return alCons([]any{"g", "pair", []any{ta, tb}}, dyn)
			}
		}
	} else {
		return alCons([]any{"g", "pair", []any{ta, tb}}, dyn)
	}
}

// `eval-bi-poly` bucket for `car`/`cdr`/`cadr`/`cddr`: shared pair/list projection semantics with `opt`-aware wrap
// and gen-ctx strict-type errors for statically non-pair arguments.
// local
func xaGtypEvalBiPolyCxr(hn any, argc any, arg_vals any, state any, dyn any) any {
	if (alEqual(hn, "car") && alEqual(argc, 1)) {
		subst := alHead(dyn)
		t0 := xaGtypDeref(alHead(arg_vals), subst)
		uw := xaGtypUnwrapOptLoop(t0, subst, nil)
		base := alHead(uw)
		optp := alTail(uw)
		if (alEqual(base, "nil") || alEqual(xaGtypTpRefKind(base), "nil")) {
			return alCons("nil", dyn)
		} else if alEqual(xaGtypTpRefKind(base), "pair") {
			return alCons(func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypOptRes(xaGtypTpElem(base, "#0"), optp, subst) }; return nil }(), dyn)
		} else if (pairp(base) &&
			alEqual(alHead(base), "g") &&
			alEqual(nth(1, base), "pair") &&
			alEqual(xaListLen(nth(2, base)), 2)) {
			return alCons(xaGtypOptRes(nth(0, nth(2, base)), optp, subst), dyn)
		} else if (pairp(base) &&
			alEqual(alHead(base), "g") &&
			alEqual(nth(1, base), "list") &&
			alEqual(xaListLen(nth(2, base)), 1)) {
			return alCons(xaGtypOptRes(nth(0, nth(2, base)), optp, subst), dyn)
		} else if (pairp(base) && alEqual(alHead(base), "h") && alEqual(nth(1, base), "list")) {
			return xaGtypHlistCarRes(base, optp, state, dyn)
		} else if (alTruthy(xaGtypNonPairP(base)) &&
			((!(xaSbHasP(" ?has_gen", alVecRef(state, 3)) == nil)) ||
				(!(xaSbGetVal(alVecRef(state, 0), alVecRef(state, 2)) == nil)) ||
				(!(xaSbGetVal(alCat(" ?gfn:", alVecRef(state, 0)), alVecRef(state, 3)) == nil)))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to car expected pair/list, got ", xaGtypFmtEval(t0, subst, nil)))))
		} else {
			return alCons(nil, dyn)
		}
	} else if (alEqual(hn, "cdr") && alEqual(argc, 1)) {
		subst := alHead(dyn)
		t0 := xaGtypDeref(alHead(arg_vals), subst)
		uw := xaGtypUnwrapOptLoop(t0, subst, nil)
		base := alHead(uw)
		optp := alTail(uw)
		if (alEqual(base, "nil") || alEqual(xaGtypTpRefKind(base), "nil")) {
			return alCons("nil", dyn)
		} else if alEqual(xaGtypTpRefKind(base), "pair") {
			return alCons(func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypOptRes(xaGtypTpElem(base, "#1"), optp, subst) }; return nil }(), dyn)
		} else if (pairp(base) &&
			alEqual(alHead(base), "g") &&
			alEqual(nth(1, base), "pair") &&
			alEqual(xaListLen(nth(2, base)), 2)) {
			return alCons(xaGtypOptRes(nth(1, nth(2, base)), optp, subst), dyn)
		} else if (pairp(base) &&
			alEqual(alHead(base), "g") &&
			alEqual(nth(1, base), "list") &&
			alEqual(xaListLen(nth(2, base)), 1)) {
			return alCons(xaGtypOptRes(base, optp, subst), dyn)
		} else if alTruthy(xaGtypHlistCdrKeepP(base, state, subst)) {
			return alCons(xaGtypOptRes(base, optp, subst), dyn)
		} else if (alTruthy(xaGtypNonPairP(base)) &&
			((!(xaSbHasP(" ?has_gen", alVecRef(state, 3)) == nil)) ||
				(!(xaSbGetVal(alVecRef(state, 0), alVecRef(state, 2)) == nil)) ||
				(!(xaSbGetVal(alCat(" ?gfn:", alVecRef(state, 0)), alVecRef(state, 3)) == nil)))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to cdr expected pair/list, got ", xaGtypFmtEval(t0, subst, nil)))))
		} else {
			return alCons(nil, dyn)
		}
	} else if (alEqual(hn, "cadr") && alEqual(argc, 1)) {
		subst := alHead(dyn)
		t0 := xaGtypDeref(alHead(arg_vals), subst)
		uw := xaGtypUnwrapOptLoop(t0, subst, nil)
		base := alHead(uw)
		optp := alTail(uw)
		if (alEqual(base, "nil") || alEqual(xaGtypTpRefKind(base), "nil")) {
			return alCons("nil", dyn)
		} else if alEqual(xaGtypTpRefKind(base), "pair") {
			return alCons(func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypOptRes(xaGtypTpElem(base, "#1#0"), optp, subst) }; return nil }(), dyn)
		} else if (pairp(base) &&
			alEqual(alHead(base), "g") &&
			alEqual(nth(1, base), "list") &&
			alEqual(xaListLen(nth(2, base)), 1)) {
			return alCons(xaGtypOptRes(nth(0, nth(2, base)), optp, subst), dyn)
		} else if (pairp(base) && alEqual(alHead(base), "h") && alEqual(nth(1, base), "list")) {
			return xaGtypHlistCarRes(base, optp, state, dyn)
		} else if (pairp(base) &&
			alEqual(alHead(base), "g") &&
			alEqual(nth(1, base), "pair") &&
			alEqual(xaListLen(nth(2, base)), 2)) {
			bw := xaGtypUnwrapOptLoop(nth(1, nth(2, base)), subst, optp)
			tb := alHead(bw)
			opt2 := alTail(bw)
			if (alEqual(tb, "nil") || alEqual(xaGtypTpRefKind(tb), "nil")) {
				return alCons("nil", dyn)
			} else if alEqual(xaGtypTpRefKind(tb), "pair") {
				return alCons(func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypOptRes(xaGtypTpElem(tb, "#0"), opt2, subst) }; return nil }(), dyn)
			} else if (pairp(tb) &&
				alEqual(alHead(tb), "g") &&
				alEqual(nth(1, tb), "pair") &&
				alEqual(xaListLen(nth(2, tb)), 2)) {
				return alCons(xaGtypOptRes(nth(0, nth(2, tb)), opt2, subst), dyn)
			} else if (pairp(tb) &&
				alEqual(alHead(tb), "g") &&
				alEqual(nth(1, tb), "list") &&
				alEqual(xaListLen(nth(2, tb)), 1)) {
				return alCons(xaGtypOptRes(nth(0, nth(2, tb)), opt2, subst), dyn)
			} else if (alTruthy(xaGtypNonPairP(tb)) &&
				((!(xaSbHasP(" ?has_gen", alVecRef(state, 3)) == nil)) ||
					(!(xaSbGetVal(alVecRef(state, 0), alVecRef(state, 2)) == nil)) ||
					(!(xaSbGetVal(alCat(" ?gfn:", alVecRef(state, 0)), alVecRef(state, 3)) == nil)))) {
				panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to cadr expected pair/list, got ", xaGtypFmtEval(t0, subst, nil)))))
			} else {
				return alCons(nil, dyn)
			}
		} else if (alTruthy(xaGtypNonPairP(base)) &&
			((!(xaSbHasP(" ?has_gen", alVecRef(state, 3)) == nil)) ||
				(!(xaSbGetVal(alVecRef(state, 0), alVecRef(state, 2)) == nil)) ||
				(!(xaSbGetVal(alCat(" ?gfn:", alVecRef(state, 0)), alVecRef(state, 3)) == nil)))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to cadr expected pair/list, got ", xaGtypFmtEval(t0, subst, nil)))))
		} else {
			return alCons(nil, dyn)
		}
	} else if (alEqual(hn, "cddr") && alEqual(argc, 1)) {
		subst := alHead(dyn)
		t0 := xaGtypDeref(alHead(arg_vals), subst)
		uw := xaGtypUnwrapOptLoop(t0, subst, nil)
		base := alHead(uw)
		optp := alTail(uw)
		if (alEqual(base, "nil") || alEqual(xaGtypTpRefKind(base), "nil")) {
			return alCons("nil", dyn)
		} else if alEqual(xaGtypTpRefKind(base), "pair") {
			return alCons(func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypOptRes(xaGtypTpElem(base, "#1#1"), optp, subst) }; return nil }(), dyn)
		} else if (pairp(base) &&
			alEqual(alHead(base), "g") &&
			alEqual(nth(1, base), "list") &&
			alEqual(xaListLen(nth(2, base)), 1)) {
			return alCons(xaGtypOptRes(base, optp, subst), dyn)
		} else if alTruthy(xaGtypHlistCdrKeepP(base, state, subst)) {
			return alCons(xaGtypOptRes(base, optp, subst), dyn)
		} else if (pairp(base) &&
			alEqual(alHead(base), "g") &&
			alEqual(nth(1, base), "pair") &&
			alEqual(xaListLen(nth(2, base)), 2)) {
			bw := xaGtypUnwrapOptLoop(nth(1, nth(2, base)), subst, optp)
			tb := alHead(bw)
			opt2 := alTail(bw)
			if (alEqual(tb, "nil") || alEqual(xaGtypTpRefKind(tb), "nil")) {
				return alCons("nil", dyn)
			} else if alEqual(xaGtypTpRefKind(tb), "pair") {
				return alCons(func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypOptRes(xaGtypTpElem(tb, "#1"), opt2, subst) }; return nil }(), dyn)
			} else if (pairp(tb) &&
				alEqual(alHead(tb), "g") &&
				alEqual(nth(1, tb), "pair") &&
				alEqual(xaListLen(nth(2, tb)), 2)) {
				return alCons(xaGtypOptRes(nth(1, nth(2, tb)), opt2, subst), dyn)
			} else if (pairp(tb) &&
				alEqual(alHead(tb), "g") &&
				alEqual(nth(1, tb), "list") &&
				alEqual(xaListLen(nth(2, tb)), 1)) {
				return alCons(xaGtypOptRes(tb, opt2, subst), dyn)
			} else if (alTruthy(xaGtypNonPairP(tb)) &&
				((!(xaSbHasP(" ?has_gen", alVecRef(state, 3)) == nil)) ||
					(!(xaSbGetVal(alVecRef(state, 0), alVecRef(state, 2)) == nil)) ||
					(!(xaSbGetVal(alCat(" ?gfn:", alVecRef(state, 0)), alVecRef(state, 3)) == nil)))) {
				panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to cddr expected pair/list, got ", xaGtypFmtEval(t0, subst, nil)))))
			} else {
				return alCons(nil, dyn)
			}
		} else if (alTruthy(xaGtypNonPairP(base)) &&
			((!(xaSbHasP(" ?has_gen", alVecRef(state, 3)) == nil)) ||
				(!(xaSbGetVal(alVecRef(state, 0), alVecRef(state, 2)) == nil)) ||
				(!(xaSbGetVal(alCat(" ?gfn:", alVecRef(state, 0)), alVecRef(state, 3)) == nil)))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to cddr expected pair/list, got ", xaGtypFmtEval(t0, subst, nil)))))
		} else {
			return alCons(nil, dyn)
		}
	} else {
		return nil
	}
}

// `eval-bi-poly` bucket for `caar`/`cdar` and rigid-tp `assoc`/`member`: preserves opaque derived element types
// under `--strict-types` so narrowed rigid pair/list parameters never erase to `any`.
// local
func xaGtypEvalBiPolyCaar(hn any, argc any, arg_vals any, state any, dyn any) any {
	if ((alEqual(hn, "caar") || alEqual(hn, "cdar")) && alEqual(argc, 1)) {
		subst := alHead(dyn)
		t0 := xaGtypDeref(alHead(arg_vals), subst)
		uw := xaGtypUnwrapOptLoop(t0, subst, nil)
		base := alHead(uw)
		optp := alTail(uw)
		isCaar := alEqual(hn, "caar")
		if (alEqual(base, "nil") || alEqual(xaGtypTpRefKind(base), "nil")) {
			return alCons("nil", dyn)
		} else if alEqual(xaGtypTpRefKind(base), "pair") {
			return alCons(func() any {
				if alTruthy(alVecRef(state, 10)) {
					return xaGtypOptRes(
						xaGtypTpElem(base, func() any { if alTruthy(isCaar) { return "#0#0" }; return "#0#1" }()),
						optp,
						subst,
					)
				} else {
					return nil
				}
			}(), dyn)
		} else if (pairp(base) &&
			alEqual(alHead(base), "g") &&
			((alEqual(nth(1, base), "list") && alEqual(xaListLen(nth(2, base)), 1)) ||
				(alEqual(nth(1, base), "pair") && alEqual(xaListLen(nth(2, base)), 2)))) {
			aw := xaGtypUnwrapOptLoop(nth(0, nth(2, base)), subst, optp)
			ta := alHead(aw)
			opt2 := alTail(aw)
			if (alEqual(ta, "nil") || alEqual(xaGtypTpRefKind(ta), "nil")) {
				return alCons("nil", dyn)
			} else if alEqual(xaGtypTpRefKind(ta), "pair") {
				return alCons(func() any {
					if alTruthy(alVecRef(state, 10)) {
						return xaGtypOptRes(
							xaGtypTpElem(ta, func() any { if alTruthy(isCaar) { return "#0" }; return "#1" }()),
							opt2,
							subst,
						)
					} else {
						return nil
					}
				}(), dyn)
			} else if (pairp(ta) &&
				alEqual(alHead(ta), "g") &&
				alEqual(nth(1, ta), "pair") &&
				alEqual(xaListLen(nth(2, ta)), 2)) {
				return alCons(xaGtypOptRes(
					nth(func() any { if alTruthy(isCaar) { return 0 }; return 1 }(), nth(2, ta)),
					opt2,
					subst,
				), dyn)
			} else if (pairp(ta) &&
				alEqual(alHead(ta), "g") &&
				alEqual(nth(1, ta), "list") &&
				alEqual(xaListLen(nth(2, ta)), 1)) {
				return alCons(xaGtypOptRes(
					func() any { if alTruthy(isCaar) { return nth(0, nth(2, ta)) }; return ta }(),
					opt2,
					subst,
				), dyn)
			} else if (alTruthy(xaGtypNonPairP(ta)) &&
				((!(xaSbHasP(" ?has_gen", alVecRef(state, 3)) == nil)) ||
					(!(xaSbGetVal(alVecRef(state, 0), alVecRef(state, 2)) == nil)) ||
					(!(xaSbGetVal(alCat(" ?gfn:", alVecRef(state, 0)), alVecRef(state, 3)) == nil)))) {
				panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" expected nested pair/list, got ", xaGtypFmtEval(t0, subst, nil)))))))
			} else {
				return alCons(nil, dyn)
			}
		} else if (alTruthy(xaGtypNonPairP(base)) &&
			((!(xaSbHasP(" ?has_gen", alVecRef(state, 3)) == nil)) ||
				(!(xaSbGetVal(alVecRef(state, 0), alVecRef(state, 2)) == nil)) ||
				(!(xaSbGetVal(alCat(" ?gfn:", alVecRef(state, 0)), alVecRef(state, 3)) == nil)))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" expected pair/list, got ", xaGtypFmtEval(t0, subst, nil)))))))
		} else {
			return alCons(nil, dyn)
		}
	} else if ((alEqual(hn, "assoc") || alEqual(hn, "member")) && alEqual(argc, 2)) {
		return xaGtypEvalAssocMember(hn, xaGtypDeref(nth(1, arg_vals), alHead(dyn)), state, dyn)
	} else {
		return nil
	}
}

// `eval-bi-poly` bucket for sequence ops (`nth`, `elt`, `reverse`, `append`): carries indexed element types, tuples
// delegate to `vecref`, and reverse keeps the full list shape.
// local
func xaGtypEvalBiPolySeq(hn any, argc any, args_orig any, arg_vals any, state any, dyn any) any {
	if (alEqual(hn, "nth") && alEqual(argc, 2)) {
		t1 := xaGtypDeref(nth(1, arg_vals), alHead(dyn))
		if (pairp(t1) &&
			alEqual(alHead(t1), "g") &&
			alEqual(nth(1, t1), "list") &&
			alEqual(xaListLen(nth(2, t1)), 1)) {
			dyn1 := xaGtypChkArgPairs(hn, []any{nth(0, arg_vals)}, []any{"i64"}, state, dyn)
			return alCons(xaGtypResolveEval(alHead(nth(2, t1)), alHead(dyn1), nil), dyn1)
		} else if (pairp(t1) &&
			alEqual(alHead(t1), "g") &&
			alEqual(nth(1, t1), "pair") &&
			alEqual(xaListLen(nth(2, t1)), 2)) {
			dyn1 := xaGtypChkArgPairs(hn, []any{nth(0, arg_vals)}, []any{"i64"}, state, dyn)
			return xaGtypPairNth(alHead(args_orig), t1, state, dyn1)
		} else if (alEqual(t1, "nil") || alEqual(xaGtypTpRefKind(t1), "nil")) {
			dyn1 := xaGtypChkArgPairs(hn, []any{nth(0, arg_vals)}, []any{"i64"}, state, dyn)
			return alCons("nil", dyn1)
		} else if (pairp(t1) && alEqual(alHead(t1), "h") && alEqual(nth(1, t1), "list")) {
			dyn1 := xaGtypChkArgPairs(hn, []any{nth(0, arg_vals)}, []any{"i64"}, state, dyn)
			return xaGtypHlistElem(xaNthSafe(2, t1), state, dyn1)
		} else {
			gid := alTail(dyn)
			uv := []any{"uv", gid}
			dyn1 := alCons(alHead(dyn), (gid + 1))
			dyn2 := xaGtypChkArgPairs(hn, arg_vals, []any{"i64", []any{"g", "list", []any{uv}}}, state, dyn1)
			rt := xaGtypResolveEval(uv, alHead(dyn2), nil)
			return alCons(xaGtypOwnUvOrNil(rt, gid), dyn2)
		}
	} else if (alEqual(hn, "elt") && alEqual(argc, 2)) {
		t0 := xaGtypDeref(nth(0, arg_vals), alHead(dyn))
		if (pairp(t0) &&
			alEqual(alHead(t0), "g") &&
			alEqual(xaListLen(nth(2, t0)), 1) &&
			(alEqual(nth(1, t0), "list") || alEqual(nth(1, t0), "vec"))) {
			dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
			return alCons(xaGtypResolveEval(alHead(nth(2, t0)), alHead(dyn1), nil), dyn1)
		} else if (pairp(t0) &&
			alEqual(alHead(t0), "g") &&
			alEqual(nth(1, t0), "pair") &&
			alEqual(xaListLen(nth(2, t0)), 2)) {
			dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
			return xaGtypPairNth(nth(1, args_orig), t0, state, dyn1)
		} else if (pairp(t0) &&
			alEqual(alHead(t0), "h") &&
			(alEqual(nth(1, t0), "list") || alEqual(nth(1, t0), "vec"))) {
			dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
			idx := nth(1, args_orig)
			lits := xaNthSafe(2, t0)
			if (alEqual(nth(1, t0), "vec") && pairp(lits) && numberp(idx) && (!f64p(idx))) {
				n := xaListLen(lits)
				ridx := func() any { if (idx < 0) { return (n + idx) }; return idx }()
				if ((ridx >= 0) && (ridx < n)) {
					return alCons(xaGtypResolveEval(nth(ridx, lits), alHead(dyn1), nil), dyn1)
				} else {
					return xaGtypVecrefHetDyn(lits, state, dyn1)
				}
			} else if alEqual(nth(1, t0), "list") {
				return xaGtypHlistElem(lits, state, dyn1)
			} else {
				return xaGtypVecrefHetDyn(lits, state, dyn1)
			}
		} else if (alEqual(t0, "str") || alEqual(xaGtypTpRefKind(t0), "str")) {
			dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
			return alCons("str", dyn1)
		} else if alEqual(xaGtypTpRefKind(t0), "nil") {
			dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
			return alCons("nil", dyn1)
		} else if alTruthy(xaStrIn(xaGtypTpRefKind(t0), "vec", "pair")) {
			dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
			return alCons(func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypTpElem(t0, "#e") }; return nil }(), dyn1)
		} else if ((pairp(t0) && alEqual(alHead(t0), "g") && alEqual(nth(1, t0), "tuple")) ||
			alTruthy(xaGtypNomStructOrAdtP(t0))) {
			return xaGtypEvalVecref("at", args_orig, arg_vals, alCons(nil, nil), state, dyn)
		} else if (pairp(t0) && alEqual(alHead(t0), "?")) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to elt expected non-nullable sequence, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))
		} else if (alTruthy(xaGtypIsPvecTypeP(t0)) ||
			alEqual(t0, "map") ||
			(alTruthy(xaGtypScalarStrP(t0)) && (!(alEqual(t0, "str"))) && (!(alEqual(t0, "nil")))) ||
			(pairp(t0) && alEqual(alHead(t0), "fn")) ||
			(pairp(t0) &&
				alEqual(alHead(t0), "tp") &&
				(!(alTruthy(xaStrIn(xaGtypTpRefKind(t0), "vec", "str", "pair", "nil"))))) ||
			(alTruthy(xaGtypOrP(t0)) && alTruthy(xaGtypOrNonIdxP(nth(1, t0)))) ||
			(pairp(t0) &&
				(alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m")) &&
				(alEqual(nth(1, t0), "map") || alEqual(nth(1, t0), "future")))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to elt expected sequence, got ", xaGtypFmtEval(t0, alHead(dyn), nil)))))
		} else {
			dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
			return alCons(nil, dyn1)
		}
	} else if (alEqual(hn, "reverse") && alEqual(argc, 1)) {
		t0 := xaGtypDeref(alHead(arg_vals), alHead(dyn))
		if (alEqual(t0, "nil") || alEqual(xaGtypTpRefKind(t0), "nil")) {
			return alCons("nil", dyn)
		} else if alEqual(xaGtypTpRefKind(t0), "pair") {
			return alCons(xaGtypTpDerived(t0, "#rev", "pair"), dyn)
		} else if (pairp(t0) &&
			alEqual(alHead(t0), "g") &&
			alEqual(nth(1, t0), "list") &&
			alEqual(xaListLen(nth(2, t0)), 1)) {
			return alCons(t0, dyn)
		} else if (pairp(t0) &&
			alEqual(alHead(t0), "g") &&
			alEqual(nth(1, t0), "pair") &&
			alEqual(xaListLen(nth(2, t0)), 2)) {
			return xaGtypReversePair(t0, state, dyn)
		} else if (pairp(t0) && alEqual(alHead(t0), "h") && alEqual(nth(1, t0), "list")) {
			return alCons(t0, dyn)
		} else {
			return alCons(nil, dyn)
		}
	} else if alEqual(hn, "append") {
		_ok := xaGtypChkAppendArgs(arg_vals, state, alHead(dyn))
		return xaGtypEvalAppend(arg_vals, dyn, alVecRef(state, 10))
	} else {
		return nil
	}
}

// `eval-bi-poly` bucket for `map` ops (make-map/map, map-put, map-get/get, map-has/has, map-del/del, map-keys,
// map-merge, map-from-pairs): generic unification with k/v uvars seeded on unknown destinations.
// local
func xaGtypEvalBiPolyMap(hn any, argc any, args_orig any, arg_vals any, state any, dyn any) any {
	if ((alEqual(hn, "make-map") || alEqual(hn, "map")) && alEqual(argc, 0)) {
		gid := alTail(dyn)
		return alCons([]any{"m", "map", []any{[]any{"uv", gid}, []any{"uv", (gid + 1)}}}, alCons(alHead(dyn), (gid + 2)))
	} else if (alEqual(hn, "map-put") && alEqual(argc, 3)) {
		tm := xaGtypDeref(nth(0, arg_vals), alHead(dyn))
		if ((tm == nil) || alEqual(tm, "map")) {
			return xaGtypUpdKeepNeg(hn, alTail(arg_vals), alCons("map", dyn), state)
		} else if alEqual(xaGtypTpRefKind(tm), "map") {
			return xaGtypUpdKeepNeg(hn, alTail(arg_vals), alCons(xaGtypTpDerived(tm, "#p", "map"), dyn), state)
		} else if (pairp(tm) &&
			alEqual(alHead(tm), "m") &&
			alEqual(nth(1, tm), "map") &&
			alEqual(xaListLen(nth(2, tm)), 2)) {
			return xaGtypPutInferredMapChk(hn, nth(2, tm), nth(1, arg_vals), nth(2, arg_vals), state, dyn)
		} else {
			gid := alTail(dyn)
			uk := []any{"uv", gid}
			uv := []any{"uv", (gid + 1)}
			mexp := []any{"g", "map", []any{uk, uv}}
			dyn1 := alCons(alHead(dyn), (gid + 2))
			dyn2 := xaGtypChkArgPairs(hn, arg_vals, []any{mexp, uk, uv}, state, dyn1)
			return alCons(xaGtypResolveEval(mexp, alHead(dyn2), nil), dyn2)
		}
	} else if ((alEqual(hn, "map-get") || alEqual(hn, "get")) && alEqual(argc, 2)) {
		tm := xaGtypDeref(nth(0, arg_vals), alHead(dyn))
		if alEqual(xaGtypTpRefKind(tm), "map") {
			return xaGtypVecrefNegChk(
				hn,
				tm,
				nil,
				state,
				alCons(func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypTpElem(tm, "#v") }; return nil }(), dyn),
			)
		} else if (pairp(tm) &&
			alEqual(alHead(tm), "m") &&
			alEqual(nth(1, tm), "map") &&
			alEqual(xaListLen(nth(2, tm)), 2)) {
			mk0 := xaGtypDeref(nth(0, nth(2, tm)), alHead(dyn))
			ek := func() any { if alEqual(mk0, "__het__") { return nil }; return mk0 }()
			dyn1 := xaGtypChkArgPairs(hn, alTail(arg_vals), []any{ek}, state, dyn)
			return alCons(xaGtypGetClaimVal(nth(1, nth(2, tm)), alHead(dyn1)), dyn1)
		} else {
			gid := alTail(dyn)
			uk := []any{"uv", gid}
			uv := []any{"uv", (gid + 1)}
			mexp := []any{"g", "map", []any{uk, uv}}
			dyn1 := xaGtypChkArgPairs(hn, arg_vals, []any{mexp, uk}, state, alCons(alHead(dyn), (gid + 2)))
			return alCons(xaGtypGetClaimVal(uv, alHead(dyn1)), dyn1)
		}
	} else if ((alEqual(hn, "map-has") || alEqual(hn, "has")) && alEqual(argc, 2)) {
		tm := xaGtypDeref(nth(0, arg_vals), alHead(dyn))
		if alEqual(xaGtypTpRefKind(tm), "map") {
			return alCons("bool", dyn)
		} else if (pairp(tm) &&
			alEqual(alHead(tm), "m") &&
			alEqual(nth(1, tm), "map") &&
			alEqual(xaListLen(nth(2, tm)), 2)) {
			mk0 := xaGtypDeref(nth(0, nth(2, tm)), alHead(dyn))
			ek := func() any { if alEqual(mk0, "__het__") { return nil }; return mk0 }()
			return alCons("bool", xaGtypChkArgPairs(hn, alTail(arg_vals), []any{ek}, state, dyn))
		} else {
			gid := alTail(dyn)
			uk := []any{"uv", gid}
			uv := []any{"uv", (gid + 1)}
			mexp := []any{"g", "map", []any{uk, uv}}
			__th_1 := alCons(alHead(dyn), (gid + 2))
			__th_2 := xaGtypChkArgPairs(hn, arg_vals, []any{mexp, uk}, state, __th_1)
			return alCons("bool", __th_2)
		}
	} else if ((alEqual(hn, "map-del") || alEqual(hn, "del")) && alEqual(argc, 2)) {
		tm := xaGtypDeref(nth(0, arg_vals), alHead(dyn))
		if ((tm == nil) || alEqual(tm, "map")) {
			return alCons("map", dyn)
		} else if alEqual(xaGtypTpRefKind(tm), "map") {
			return alCons(xaGtypTpDerived(tm, "#d", "map"), dyn)
		} else if (pairp(tm) &&
			alEqual(alHead(tm), "m") &&
			alEqual(nth(1, tm), "map") &&
			alEqual(xaListLen(nth(2, tm)), 2)) {
			mk0 := xaGtypDeref(nth(0, nth(2, tm)), alHead(dyn))
			ek := func() any { if alEqual(mk0, "__het__") { return nil }; return mk0 }()
			dyn1 := xaGtypChkArgPairs(hn, alTail(arg_vals), []any{ek}, state, dyn)
			return alCons(xaGtypResolveEval(tm, alHead(dyn1), nil), dyn1)
		} else {
			gid := alTail(dyn)
			uk := []any{"uv", gid}
			uv := []any{"uv", (gid + 1)}
			mexp := []any{"g", "map", []any{uk, uv}}
			dyn1 := alCons(alHead(dyn), (gid + 2))
			dyn2 := xaGtypChkArgPairs(hn, arg_vals, []any{mexp, uk}, state, dyn1)
			return alCons(xaGtypResolveEval(mexp, alHead(dyn2), nil), dyn2)
		}
	} else if (alEqual(hn, "map-keys") && alEqual(argc, 1)) {
		gid := alTail(dyn)
		uk := []any{"uv", gid}
		uv := []any{"uv", (gid + 1)}
		mexp := []any{"g", "map", []any{uk, uv}}
		dyn1 := alCons(alHead(dyn), (gid + 2))
		dyn2 := xaGtypChkArgPairs(hn, arg_vals, []any{mexp}, state, dyn1)
		rk := xaGtypResolveEval(uk, alHead(dyn2), nil)
		if ((xaGtypOwnUvOrNil(rk, gid) == nil) || alEqual(rk, "__het__")) {
			_n := xaGtypVecrefNegChk(
				hn,
				xaGtypDeref(alHead(arg_vals), alHead(dyn)),
				nil,
				state,
				alCons(nil, dyn2),
			)
			return alCons("list", dyn2)
		} else {
			return alCons([]any{"g", "list", []any{rk}}, dyn2)
		}
	} else if (alEqual(hn, "map-merge") && alEqual(argc, 2)) {
		return xaGtypEvalBiPolyMapMerge(hn, arg_vals, state, dyn)
	} else if (alEqual(hn, "map-from-pairs") && alEqual(argc, 1)) {
		t0 := xaGtypDeref(alHead(arg_vals), alHead(dyn))
		if (pairp(t0) &&
			alEqual(alHead(t0), "h") &&
			alEqual(nth(1, t0), "list") &&
			alTruthy(alVecRef(state, 10)) &&
			pairp(xaNthSafe(2, t0))) {
			hr := xaGtypMapFromPairsHlist(xaNthSafe(2, t0), state, dyn)
			if (!(hr == nil)) {
				return xaGtypUpdKeepNeg(hn, arg_vals, hr, state)
			} else {
				gid := alTail(dyn)
				pexp := []any{"g", "list", []any{[]any{"g", "pair", []any{[]any{"uv", gid}, []any{"uv", (gid + 1)}}}}}
				dyn2 := xaGtypChkArgPairs(hn, arg_vals, []any{pexp}, state, alCons(alHead(dyn), (gid + 2)))
				return xaGtypUpdKeepNeg(hn, arg_vals, alCons("map", dyn2), state)
			}
		} else if ((t0 == nil) ||
			alEqual(t0, "__err__") ||
			alEqual(t0, "list") ||
			(pairp(t0) && alEqual(alHead(t0), "h") && alEqual(nth(1, t0), "list"))) {
			return xaGtypUpdKeepNeg(hn, arg_vals, alCons("map", dyn), state)
		} else {
			gid := alTail(dyn)
			uk := []any{"uv", gid}
			uv := []any{"uv", (gid + 1)}
			pexp := []any{"g", "list", []any{[]any{"g", "pair", []any{uk, uv}}}}
			dyn1 := alCons(alHead(dyn), (gid + 2))
			dyn2 := xaGtypChkArgPairs(hn, arg_vals, []any{pexp}, state, dyn1)
			rk := xaGtypResolveEval(uk, alHead(dyn2), nil)
			rv := xaGtypResolveEval(uv, alHead(dyn2), nil)
			if ((xaGtypOwnUvOrNil(rk, gid) == nil) || (xaGtypOwnUvOrNil(rv, (gid + 1)) == nil)) {
				return xaGtypUpdKeepNeg(hn, arg_vals, alCons("map", dyn2), state)
			} else {
				return alCons([]any{"g", "map", []any{rk, rv}}, dyn2)
			}
		}
	} else {
		return nil
	}
}

// `map-merge` arm of `xa-gtyp-eval-bi-poly-map`: preserves refined rigid-map provenance and strict-mode typed-pid
// protocols across merged maps.
// local
func xaGtypEvalBiPolyMapMerge(hn any, arg_vals any, state any, dyn any) any {
	t0 := xaGtypDeref(nth(0, arg_vals), alHead(dyn))
	t1 := xaGtypDeref(nth(1, arg_vals), alHead(dyn))
	if (alEqual(t0, "__err__") || alEqual(t1, "__err__")) {
		return alCons("__err__", dyn)
	} else if (alEqual(xaGtypTpRefKind(t0), "map") || alEqual(xaGtypTpRefKind(t1), "map")) {
		gid := alTail(dyn)
		m0 := []any{"g", "map", []any{[]any{"uv", gid}, []any{"uv", (gid + 1)}}}
		m1 := []any{"g", "map", []any{[]any{"uv", (gid + 2)}, []any{"uv", (gid + 3)}}}
		dyn1 := xaGtypChkArgPairs(hn, arg_vals, []any{m0, m1}, state, alCons(alHead(dyn), (gid + 4)))
		base := func() any { if alEqual(xaGtypTpRefKind(t0), "map") { return t0 }; return t1 }()
		return xaGtypUpdKeepNeg(hn, []any{t0, t1}, alCons(xaGtypTpDerived(base, "#m", "map"), dyn1), state)
	} else if ((t0 == nil) || alEqual(t0, "map") || (t1 == nil) || alEqual(t1, "map")) {
		gid := alTail(dyn)
		m0 := []any{"g", "map", []any{[]any{"uv", gid}, []any{"uv", (gid + 1)}}}
		m1 := []any{"g", "map", []any{[]any{"uv", (gid + 2)}, []any{"uv", (gid + 3)}}}
		return xaGtypUpdKeepNeg(
			hn,
			[]any{t0, t1},
			func() any {
				__th_1 := alCons(alHead(dyn), (gid + 4))
				__th_2 := xaGtypChkArgPairs(hn, arg_vals, []any{m0, m1}, state, __th_1)
				return alCons("map", __th_2)
			}(),
			state,
		)
	} else if (pairp(t0) &&
		alEqual(alHead(t0), "m") &&
		alEqual(nth(1, t0), "map") &&
		pairp(t1) &&
		alEqual(alHead(t1), "m") &&
		alEqual(nth(1, t1), "map")) {
		return xaGtypMergeInferredMaps(hn, nth(2, t0), nth(2, t1), state, dyn)
	} else {
		gid := alTail(dyn)
		uk := []any{"uv", gid}
		uv := []any{"uv", (gid + 1)}
		mexp := []any{"g", "map", []any{uk, uv}}
		dyn1 := alCons(alHead(dyn), (gid + 2))
		dyn2 := xaGtypChkArgPairs(hn, arg_vals, []any{mexp, mexp}, state, dyn1)
		rm := xaGtypResolveEval(mexp, alHead(dyn2), nil)
		return xaGtypStrictPidMerge2(nth(0, arg_vals), nth(1, arg_vals), rm, dyn2, alVecRef(state, 10))
	}
}

// Normalizes a list of gradual base types into generic-unifier base terms.
func xaGtypNormList(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaGtypNormList(alTail(xs), alCons(xaGtypNormBase(alHead(xs)), acc))
	}
}

// Replaces the slot at index `k` with gradual `(list any)` when the rest parameter carries no annotation.
func xaRestFixLoop(ts any, k any, i any, acc any) any {
	if (ts == nil) {
		return reverse(acc)
	} else if (alEqual(i, k) && (alHead(ts) == nil)) {
		return xaRestFixLoop(alTail(ts), k, (i + 1), alCons([]any{"g", "list", []any{nil}}, acc))
	} else {
		return xaRestFixLoop(alTail(ts), k, (i + 1), alCons(alHead(ts), acc))
	}
}

// Types an unannotated `&rest xs` binder as gradual `(list any)` inside the function body, using the
// rest index recorded at scan time (the compiled parameter list no longer carries the `&rest` marker).
func xaRestFixPtypes(fname any, st0 any, ptypes any) any {
	rhit := func() any { if alTruthy(xaRestAnyP(st0)) { return xaSbGet(alCat(" ?rest:", fname), st0) }; return nil }()
	if (rhit == nil) {
		return ptypes
	} else {
		return xaRestFixLoop(ptypes, alTail(rhit), 0, nil)
	}
}

// Continuation step of `xa-gtyp-fresh-uvs-eval` rebuilding instantiated `"g"`, `"m"`, `"h"`, `"values"`, `"?"`, `"fn"`, and `"u"` terms.
func xaGtypFreshUvsCont(val any, tmap any, uvmap any, kstk any, gid any) any {
	if (kstk == nil) {
		return []any{val, uvmap, gid}
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			ndone := alCons(val, nth(3, fr))
			todo := nth(4, fr)
			if (todo == nil) {
				return xaGtypFreshUvsCont([]any{nth(1, fr), nth(2, fr), reverse(ndone)}, tmap, uvmap, rem, gid)
			} else {
				return xaGtypFreshUvsEval(
					alHead(todo),
					tmap,
					uvmap,
					alCons([]any{0, nth(1, fr), nth(2, fr), ndone, alTail(todo)}, rem),
					gid,
				)
			}
		} else if alEqual(kind, 1) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaGtypFreshUvsEval(
					nth(3, fr),
					tmap,
					uvmap,
					alCons([]any{2, reverse(ndone), nth(4, fr)}, rem),
					gid,
				)
			} else {
				return xaGtypFreshUvsEval(
					alHead(todo),
					tmap,
					uvmap,
					alCons([]any{1, ndone, alTail(todo), nth(3, fr), nth(4, fr)}, rem),
					gid,
				)
			}
		} else if alEqual(kind, 2) {
			return xaGtypFreshUvsCont(xaGtypMkFn(nth(1, fr), val, nth(2, fr)), tmap, uvmap, rem, gid)
		} else if alEqual(kind, 3) {
			return xaGtypFreshUvsEval(nth(1, fr), tmap, uvmap, alCons([]any{4, val}, rem), gid)
		} else if alEqual(kind, 4) {
			return xaGtypFreshUvsCont([]any{"u", nth(1, fr), val}, tmap, uvmap, rem, gid)
		} else if alEqual(kind, 5) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			expl := nth(3, fr)
			if (todo == nil) {
				return xaGtypFreshUvsCont(
					func() any { if alTruthy(expl) { return []any{"values", reverse(ndone), true} }; return []any{"values", reverse(ndone)} }(),
					tmap,
					uvmap,
					rem,
					gid,
				)
			} else {
				return xaGtypFreshUvsEval(
					alHead(todo),
					tmap,
					uvmap,
					alCons([]any{5, ndone, alTail(todo), expl}, rem),
					gid,
				)
			}
		} else if alEqual(kind, 9) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			inf := nth(3, fr)
			if (todo == nil) {
				return xaGtypFreshUvsCont(xaGtypMkOrK(reverse(ndone), inf), tmap, uvmap, rem, gid)
			} else {
				return xaGtypFreshUvsEval(
					alHead(todo),
					tmap,
					uvmap,
					alCons([]any{9, ndone, alTail(todo), inf}, rem),
					gid,
				)
			}
		} else if alEqual(kind, 10) {
			return xaGtypFreshUvsCont(
				func() any { if (nth(2, fr) == nil) { return func() any { if alEqual(nth(1, fr), "vec") { return []any{"g", "vec", []any{val}} }; return nth(1, fr) }() }; return xaGtypMkVnK(nth(1, fr), val, nth(2, fr), nth(3, fr)) }(),
				tmap,
				uvmap,
				rem,
				gid,
			)
		} else if alEqual(kind, 11) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaGtypFreshUvsCont(xaGtypMkJa(reverse(ndone)), tmap, uvmap, rem, gid)
			} else {
				return xaGtypFreshUvsEval(alHead(todo), tmap, uvmap, alCons([]any{11, ndone, alTail(todo)}, rem), gid)
			}
		} else {
			return xaGtypFreshUvsCont(xaGtypMkOpt(val), tmap, uvmap, rem, gid)
		}
	}
}

// Refreshes skolem `"tp"` parameters and `"uv"` variables in an inferred generic/function/nullable/values/union type at each call site.
func xaGtypFreshUvsEval(tp any, tmap any, uvmap any, kstk any, gid any) any {
	if (pairp(tp) && alEqual(alHead(tp), "tp") && (!(tmap == nil))) {
		th := func() any { if stringp(nth(1, tp)) { return xaGtypLrGet(nth(1, tp), tmap) }; return nil }()
		return xaGtypFreshUvsCont(
			func() any { if (th == nil) { return tp }; return alTail(th) }(),
			tmap,
			uvmap,
			kstk,
			gid,
		)
	} else if (pairp(tp) && alEqual(alHead(tp), "uv")) {
		uk := alStr(nth(1, tp))
		uh := xaAvlGet(uk, uvmap)
		if (!(uh == nil)) {
			return xaGtypFreshUvsCont(alTail(uh), tmap, uvmap, kstk, gid)
		} else {
			nv := []any{"uv", gid}
			return xaGtypFreshUvsCont(nv, tmap, xaAvlPut(uk, nv, uvmap), kstk, (gid + 1))
		}
	} else if (pairp(tp) && (alEqual(alHead(tp), "g") || alEqual(alHead(tp), "m")) && pairp(nth(2, tp))) {
		args := nth(2, tp)
		return xaGtypFreshUvsEval(
			alHead(args),
			tmap,
			uvmap,
			alCons([]any{0, alHead(tp), nth(1, tp), nil, alTail(args)}, kstk),
			gid,
		)
	} else if (pairp(tp) && alEqual(alHead(tp), "values") && pairp(nth(1, tp))) {
		ts := nth(1, tp)
		return xaGtypFreshUvsEval(
			alHead(ts),
			tmap,
			uvmap,
			alCons([]any{5, nil, alTail(ts), xaNthSafe(2, tp)}, kstk),
			gid,
		)
	} else if alTruthy(xaGtypOrP(tp)) {
		ms := nth(1, tp)
		return xaGtypFreshUvsEval(
			alHead(ms),
			tmap,
			uvmap,
			alCons([]any{9, nil, alTail(ms), xaNthSafe(2, tp)}, kstk),
			gid,
		)
	} else if (alTruthy(xaGtypJaP(tp)) && pairp(nth(1, tp))) {
		ms := nth(1, tp)
		return xaGtypFreshUvsEval(alHead(ms), tmap, uvmap, alCons([]any{11, nil, alTail(ms)}, kstk), gid)
	} else if (pairp(tp) && alEqual(alHead(tp), "?")) {
		return xaGtypFreshUvsEval(nth(1, tp), tmap, uvmap, alCons([]any{6}, kstk), gid)
	} else if (pairp(tp) && alEqual(alHead(tp), "fn")) {
		fps := nth(1, tp)
		fret := nth(2, tp)
		feff := xaGtypFnEff(tp)
		if (fps == nil) {
			return xaGtypFreshUvsEval(fret, tmap, uvmap, alCons([]any{2, nil, feff}, kstk), gid)
		} else {
			return xaGtypFreshUvsEval(
				alHead(fps),
				tmap,
				uvmap,
				alCons([]any{1, nil, alTail(fps), fret, feff}, kstk),
				gid,
			)
		}
	} else if (pairp(tp) && alEqual(alHead(tp), "u")) {
		return xaGtypFreshUvsEval(nth(1, tp), tmap, uvmap, alCons([]any{3, nth(2, tp)}, kstk), gid)
	} else if alTruthy(xaGtypVnP(tp)) {
		lr := xaVecnFreshLen(nth(3, tp), tmap, uvmap, gid)
		return xaGtypFreshUvsEval(
			nth(2, tp),
			tmap,
			nth(1, lr),
			alCons([]any{10, nth(1, tp), nth(0, lr), xaNthSafe(4, tp)}, kstk),
			nth(2, lr),
		)
	} else {
		return xaGtypFreshUvsCont(tp, tmap, uvmap, kstk, gid)
	}
}

// Continuation step of `xa-gtyp-inst-poly-eval` rebuilding instantiated let-polymorphic terms.
func xaGtypInstPolyCont(val any, min_gid any, uvmap any, kstk any, gid any) any {
	if (kstk == nil) {
		return []any{val, uvmap, gid}
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			ndone := alCons(val, nth(3, fr))
			todo := nth(4, fr)
			if (todo == nil) {
				return xaGtypInstPolyCont([]any{nth(1, fr), nth(2, fr), reverse(ndone)}, min_gid, uvmap, rem, gid)
			} else {
				return xaGtypInstPolyEval(
					alHead(todo),
					min_gid,
					uvmap,
					alCons([]any{0, nth(1, fr), nth(2, fr), ndone, alTail(todo)}, rem),
					gid,
				)
			}
		} else if alEqual(kind, 1) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaGtypInstPolyEval(
					nth(3, fr),
					min_gid,
					uvmap,
					alCons([]any{2, reverse(ndone), nth(4, fr)}, rem),
					gid,
				)
			} else {
				return xaGtypInstPolyEval(
					alHead(todo),
					min_gid,
					uvmap,
					alCons([]any{1, ndone, alTail(todo), nth(3, fr), nth(4, fr)}, rem),
					gid,
				)
			}
		} else if alEqual(kind, 2) {
			return xaGtypInstPolyCont(xaGtypMkFn(nth(1, fr), val, nth(2, fr)), min_gid, uvmap, rem, gid)
		} else if alEqual(kind, 3) {
			return xaGtypInstPolyEval(nth(1, fr), min_gid, uvmap, alCons([]any{4, val}, rem), gid)
		} else if alEqual(kind, 4) {
			return xaGtypInstPolyCont([]any{"u", nth(1, fr), val}, min_gid, uvmap, rem, gid)
		} else if alEqual(kind, 5) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			expl := nth(3, fr)
			if (todo == nil) {
				return xaGtypInstPolyCont(
					func() any { if alTruthy(expl) { return []any{"values", reverse(ndone), true} }; return []any{"values", reverse(ndone)} }(),
					min_gid,
					uvmap,
					rem,
					gid,
				)
			} else {
				return xaGtypInstPolyEval(
					alHead(todo),
					min_gid,
					uvmap,
					alCons([]any{5, ndone, alTail(todo), expl}, rem),
					gid,
				)
			}
		} else if alEqual(kind, 9) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			inf := nth(3, fr)
			if (todo == nil) {
				return xaGtypInstPolyCont(xaGtypMkOrK(reverse(ndone), inf), min_gid, uvmap, rem, gid)
			} else {
				return xaGtypInstPolyEval(
					alHead(todo),
					min_gid,
					uvmap,
					alCons([]any{9, ndone, alTail(todo), inf}, rem),
					gid,
				)
			}
		} else if alEqual(kind, 10) {
			return xaGtypInstPolyCont(
				func() any { if (nth(2, fr) == nil) { return func() any { if alEqual(nth(1, fr), "vec") { return []any{"g", "vec", []any{val}} }; return nth(1, fr) }() }; return xaGtypMkVnK(nth(1, fr), val, nth(2, fr), nth(3, fr)) }(),
				min_gid,
				uvmap,
				rem,
				gid,
			)
		} else if alEqual(kind, 11) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaGtypInstPolyCont(xaGtypMkJa(reverse(ndone)), min_gid, uvmap, rem, gid)
			} else {
				return xaGtypInstPolyEval(
					alHead(todo),
					min_gid,
					uvmap,
					alCons([]any{11, ndone, alTail(todo)}, rem),
					gid,
				)
			}
		} else {
			return xaGtypInstPolyCont(xaGtypMkOpt(val), min_gid, uvmap, rem, gid)
		}
	}
}

// Instantiates only lambda-local unification variables (`uid >= min_gid`) of a let-bound polymorphic function type.
func xaGtypInstPolyEval(tp any, min_gid any, uvmap any, kstk any, gid any) any {
	if (pairp(tp) && alEqual(alHead(tp), "uv") && (nth(1, tp) >= min_gid)) {
		uk := alStr(nth(1, tp))
		uh := xaAvlGet(uk, uvmap)
		if (!(uh == nil)) {
			return xaGtypInstPolyCont(alTail(uh), min_gid, uvmap, kstk, gid)
		} else {
			nv := []any{"uv", gid}
			return xaGtypInstPolyCont(nv, min_gid, xaAvlPut(uk, nv, uvmap), kstk, (gid + 1))
		}
	} else if (pairp(tp) && (alEqual(alHead(tp), "g") || alEqual(alHead(tp), "m")) && pairp(nth(2, tp))) {
		args := nth(2, tp)
		return xaGtypInstPolyEval(
			alHead(args),
			min_gid,
			uvmap,
			alCons([]any{0, alHead(tp), nth(1, tp), nil, alTail(args)}, kstk),
			gid,
		)
	} else if (pairp(tp) && alEqual(alHead(tp), "values") && pairp(nth(1, tp))) {
		ts := nth(1, tp)
		return xaGtypInstPolyEval(
			alHead(ts),
			min_gid,
			uvmap,
			alCons([]any{5, nil, alTail(ts), xaNthSafe(2, tp)}, kstk),
			gid,
		)
	} else if alTruthy(xaGtypOrP(tp)) {
		ms := nth(1, tp)
		return xaGtypInstPolyEval(
			alHead(ms),
			min_gid,
			uvmap,
			alCons([]any{9, nil, alTail(ms), xaNthSafe(2, tp)}, kstk),
			gid,
		)
	} else if (alTruthy(xaGtypJaP(tp)) && pairp(nth(1, tp))) {
		ms := nth(1, tp)
		return xaGtypInstPolyEval(alHead(ms), min_gid, uvmap, alCons([]any{11, nil, alTail(ms)}, kstk), gid)
	} else if (pairp(tp) && alEqual(alHead(tp), "?")) {
		return xaGtypInstPolyEval(nth(1, tp), min_gid, uvmap, alCons([]any{6}, kstk), gid)
	} else if (pairp(tp) && alEqual(alHead(tp), "fn")) {
		fps := nth(1, tp)
		fret := nth(2, tp)
		feff := xaGtypFnEff(tp)
		if (fps == nil) {
			return xaGtypInstPolyEval(fret, min_gid, uvmap, alCons([]any{2, nil, feff}, kstk), gid)
		} else {
			return xaGtypInstPolyEval(
				alHead(fps),
				min_gid,
				uvmap,
				alCons([]any{1, nil, alTail(fps), fret, feff}, kstk),
				gid,
			)
		}
	} else if (pairp(tp) && alEqual(alHead(tp), "u")) {
		return xaGtypInstPolyEval(nth(1, tp), min_gid, uvmap, alCons([]any{3, nth(2, tp)}, kstk), gid)
	} else if alTruthy(xaGtypVnP(tp)) {
		lr := xaVluInstPolyLen(nth(3, tp), min_gid, uvmap, gid)
		return xaGtypInstPolyEval(
			nth(2, tp),
			min_gid,
			nth(1, lr),
			alCons([]any{10, nth(1, tp), nth(0, lr), xaNthSafe(4, tp)}, kstk),
			nth(2, lr),
		)
	} else {
		return xaGtypInstPolyCont(tp, min_gid, uvmap, kstk, gid)
	}
}

// Checks whether any type term in `stk` contains an unbound unification variable with `uid >= min_gid`.
func xaGtypHasUvGeP(stk any, min_gid any, subst any) any {
	if (stk == nil) {
		return nil
	} else {
		t0 := xaGtypDerefRaw(alHead(stk), subst)
		rem := alTail(stk)
		if (pairp(t0) && alEqual(alHead(t0), "uv")) {
			if (nth(1, t0) >= min_gid) {
				return true
			} else {
				return xaGtypHasUvGeP(rem, min_gid, subst)
			}
		} else if (pairp(t0) && (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m"))) {
			return xaGtypHasUvGeP(xaRevPrepend(nth(2, t0), rem), min_gid, subst)
		} else if (pairp(t0) && alEqual(alHead(t0), "values")) {
			return xaGtypHasUvGeP(xaRevPrepend(nth(1, t0), rem), min_gid, subst)
		} else if alTruthy(xaGtypOrP(t0)) {
			return xaGtypHasUvGeP(xaRevPrepend(nth(1, t0), rem), min_gid, subst)
		} else if (alTruthy(xaGtypJaP(t0)) && pairp(nth(1, t0))) {
			return xaGtypHasUvGeP(xaRevPrepend(nth(1, t0), rem), min_gid, subst)
		} else if (pairp(t0) && alEqual(alHead(t0), "?")) {
			return xaGtypHasUvGeP(alCons(nth(1, t0), rem), min_gid, subst)
		} else if (pairp(t0) && alEqual(alHead(t0), "fn")) {
			return xaGtypHasUvGeP(alCons(nth(2, t0), xaRevPrepend(nth(1, t0), rem)), min_gid, subst)
		} else if (pairp(t0) && alEqual(alHead(t0), "u")) {
			return xaGtypHasUvGeP(alCons(nth(1, t0), alCons(nth(2, t0), rem)), min_gid, subst)
		} else if alTruthy(xaGtypVnP(t0)) {
			if alTruthy(xaVluLenHasUvGeP(nth(3, t0), min_gid, subst)) {
				return true
			} else {
				return xaGtypHasUvGeP(alCons(nth(2, t0), rem), min_gid, subst)
			}
		} else {
			return xaGtypHasUvGeP(rem, min_gid, subst)
		}
	}
}

// Tests whether the current function being checked has no declared parameter or return type annotations
// and `--strict-types` is not active (gradual untyped legacy mode).
func xaGtypCurfnUntypedP(state any) any {
	fn := alVecRef(state, 0)
	return alAnd(
		(alVecRef(state, 10) == nil),
		func() any {
			return alAnd(
				(!(alEqual(fn, "<top>"))),
				func() any {
					return xaGtypRawsigUntypedP(xaGtypRawSignature(fn, state))
				},
			)
		},
	)
}

// Widens one inferred (non-explicit) `"nil"`, `("?" T 'inf)`, or single-arg container carrying it.
func xaGtypWidenInfOptOne(t0 any) any {
	if alEqual(t0, "nil") {
		return nil
	} else if (pairp(t0) && alEqual(alHead(t0), "?") && (!(xaNthSafe(2, t0) == nil))) {
		return nil
	} else if (pairp(t0) &&
		alEqual(alHead(t0), "g") &&
		(alEqual(nth(1, t0), "list") || alEqual(nth(1, t0), "vec")) &&
		pairp(nth(2, t0)) &&
		alTruthy(func() any {
			e0 := alHead(nth(2, t0))
			return (pairp(e0) && alEqual(alHead(e0), "?") && (!(xaNthSafe(2, e0) == nil)))
		}())) {
		return nth(1, t0)
	} else {
		return t0
	}
}

// Maps `xa-gtyp-widen-inf-opt-one` across every slot of an inferred `("values" ts)` list.
func xaGtypWidenInfOptList(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaGtypWidenInfOptList(alTail(xs), alCons(xaGtypWidenInfOptOne(alHead(xs)), acc))
	}
}

// Widens inferred (non-explicit) `"nil"`, `("?" T 'inf)`, single-arg containers carrying it, and
// unannotated `("values" ts)` slots for unannotated gradual defs.
func xaGtypWidenInfOpt(t0 any) any {
	if (pairp(t0) && alEqual(alHead(t0), "values") && (xaNthSafe(2, t0) == nil)) {
		return []any{"values", xaGtypWidenInfOptList(nth(1, t0), nil)}
	} else {
		return xaGtypWidenInfOptOne(t0)
	}
}

// Generalizes an unmutated `let`/`let*`-bound `("fn" ...)` carrying local UVs (`uid >= bgid`) into `("poly" bgid fn)`,
// widening inferred (not explicit) `("?" T 'inf)` bindings only in unannotated `let`s of completely untyped gradual defs.
func xaGtypBindValType(vn any, val any, bgid any, mset any, subst any, state any) any {
	if (alEqual(val, "__err__") || (!(xaSbHasP(vn, mset) == nil))) {
		return nil
	} else {
		rval := xaGtypResolveEval(val, subst, nil)
		if (pairp(rval) &&
			alEqual(alHead(rval), "fn") &&
			alTruthy(xaGtypHasUvGeP([]any{rval}, bgid, subst))) {
			refs := func() any { if (subst == nil) { return nil }; return alGet(subst, " ?efftp-refs") }()
			prefs := func() any { if (refs == nil) { return nil }; return xaGtypEffRefsGe(refs, bgid, subst, nil) }()
			if (prefs == nil) {
				return []any{"poly", bgid, rval}
			} else {
				return []any{"poly", bgid, rval, prefs}
			}
		} else if alTruthy(xaGtypCurfnUntypedP(state)) {
			return xaGtypWidenInfOpt(rval)
		} else {
			return rval
		}
	}
}

// Instantiates a `("poly" min_gid tp)` local binding on use, or returns a monomorphic binding unchanged.
func xaGtypEnvLookupInst(tp any, dyn any) any {
	if (pairp(tp) && alEqual(alHead(tp), "poly")) {
		ir := xaGtypInstPolyEval(nth(2, tp), nth(1, tp), nil, nil, alTail(dyn))
		prefs := xaNthSafe(3, tp)
		s0 := alHead(dyn)
		s1 := func() any {
			if (prefs == nil) {
				return s0
			} else {
				return xaAvlPut(
					" ?efftp-refs",
					xaGtypEffRemapRefs(
						prefs,
						nth(1, ir),
						s0,
						func() any { if (s0 == nil) { return nil }; return alGet(s0, " ?efftp-refs") }(),
					),
					s0,
				)
			}
		}()
		return alCons(nth(0, ir), alCons(s1, nth(2, ir)))
	} else {
		return alCons(tp, dyn)
	}
}

// Reports whether any type in `xs` derefs to a concrete/rigid type (neither `nil` nor an unbound `"uv"`).
func xaGtypAnyConcreteP(xs any, subst any) any {
	if (xs == nil) {
		return nil
	} else {
		d := xaGtypDeref(alHead(xs), subst)
		if ((!(d == nil)) && (!(pairp(d) && alEqual(alHead(d), "uv")))) {
			return true
		} else {
			return xaGtypAnyConcreteP(alTail(xs), subst)
		}
	}
}

// Reports whether a function type `("fn" fps fret)` carries at least one concrete/rigid parameter or return type.
func xaGtypFnHasConcreteP(ft any, subst any) any {
	return alAnd(
		pairp(ft),
		func() any {
			return alAnd(
				alEqual(alHead(ft), "fn"),
				func() any {
					return xaGtypAnyConcreteP(alCons(nth(2, ft), nth(1, ft)), subst)
				},
			)
		},
	)
}

// Checks whether an `ft2` gradual signature `(ptypes . rtype)` has all-0 (completely unannotated) types.
func xaGtypFhitUntypedP(fhit any) any {
	if (fhit == nil) {
		return true
	} else {
		return alAnd(alEqual(alTail(fhit), 0), func() any { return xaGtypAllZeroP(alHead(fhit)) })
	}
}

// Predicate returning `t` when every element in a normalized parameter type list is `0` (`any`).
func xaGtypAllZeroP(xs any) any {
	if (xs == nil) {
		return true
	} else if (!(alEqual(alHead(xs), 0))) {
		return nil
	} else {
		return xaGtypAllZeroP(alTail(xs))
	}
}

// Builds a list of `n` `nil` (`any`) parameter slots for unannotated fixed-arity user functions.
func xaGtypMkNils(n int64, acc []any) []any {
	if (n <= 0) {
		return acc
	} else {
		return xaGtypMkNils((n - 1), alCons(nil, acc))
	}
}

// Generic return type of builtin `hn` at arity `argc`, preserving multi-value builtins like `ffi-f64-dot-norm-ptr`.
func xaGtypBiRetType(hn any, argc any) any {
	if (alEqual(argc, 3) && alEqual(hn, "ffi-f64-dot-norm-ptr")) {
		return []any{"values", []any{"f64", "f64"}, true}
	} else if (alEqual(argc, 2) && alEqual(hn, "mod")) {
		return "int"
	} else {
		return xaGtypNormBase(xaTypBuiltinRet(hn, argc))
	}
}

// Collects expected normalized parameter types for a fixed-arity builtin used as a first-class value.
func xaGtypBiArgTypes(bi any, arity any, idx any, acc any) any {
	if (idx >= arity) {
		return reverse(acc)
	} else {
		return xaGtypBiArgTypes(
			bi,
			arity,
			(idx + 1),
			alCons(xaGtypNormBase(xaTypBuiltinArgType(bi, arity, idx)), acc),
		)
	}
}

// Extracts the primary (first) value type when a multi-value `("values" ts ...)` appears in a single-value position.
func xaGtypPrimaryType(val any, subst any) any {
	d := xaGtypDeref(val, subst)
	if (pairp(d) && alEqual(alHead(d), "values")) {
		if pairp(nth(1, d)) {
			return alHead(nth(1, d))
		} else {
			return "nil"
		}
	} else {
		return val
	}
}

// Fast predicate testing whether any argument type in `xs` resolves to a multi-value `("values" ...)` tuple.
func xaGtypPrimaryListNeedP(xs any, subst any) any {
	if (xs == nil) {
		return nil
	} else {
		x := alHead(xs)
		if (pairp(x) &&
			alTruthy(func() any {
				d := xaGtypDeref(x, subst)
				return (pairp(d) && alEqual(alHead(d), "values"))
			}())) {
			return true
		} else {
			return xaGtypPrimaryListNeedP(alTail(xs), subst)
		}
	}
}

// Applies `xa-gtyp-primary-type` to every element of a call-argument type list, reusing `xs` when none is `"values"`.
func xaGtypPrimaryList(xs any, subst any, acc any) any {
	if ((acc == nil) && (xaGtypPrimaryListNeedP(xs, subst) == nil)) {
		return xs
	} else {
		return xaGtypPrimaryListLoop(xs, subst, acc)
	}
}

// Rebuilding loop for `xa-gtyp-primary-list` when at least one element resolves to `"values"`.
func xaGtypPrimaryListLoop(xs any, subst any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaGtypPrimaryListLoop(alTail(xs), subst, alCons(xaGtypPrimaryType(alHead(xs), subst), acc))
	}
}

// Looks up a module or external `.xao2` function's computed capability effect `("eff" mask efdecl)` from ` ?xfglobs` (` ?xf`/` ?xc`) and ` ?fneffdecl:` in `st0`.
func xaGtypFnCapEff(nm any, st0 any) any {
	if (st0 == nil) {
		return nil
	} else {
		globs := xaSbGetVal(" ?xfglobs", st0)
		hit := func() any { if (globs == nil) { return nil }; return xaSbGet(alCat(" ?xf ", stringDowncase(nm)), globs) }()
		efdecl := func() any { if alTruthy(xaSbHasP(" ?has_fneffdecl", st0)) { return xaSbGetVal(alCat(" ?fneffdecl:", nm), st0) }; return nil }()
		if (!(hit == nil)) {
			return []any{"eff", alTail(hit), efdecl}
		} else {
			xhit := func() any { if (globs == nil) { return nil }; return xaFncapExtLookup(nm, globs) }()
			if (!(xhit == nil)) {
				return []any{"eff", alTail(xhit), efdecl}
			} else if (!(efdecl == nil)) {
				return []any{"eff", 0, efdecl}
			} else {
				return nil
			}
		}
	}
}

// Replaces rigid effect variable names belonging to `fneff` with named `("euv" ev)` placeholders at a polymorphic call site.
func xaGtypInstEffVars(evs any, fneff any, acc any) any {
	if (evs == nil) {
		return reverse(acc)
	} else {
		ev := alHead(evs)
		return xaGtypInstEffVars(
			alTail(evs),
			fneff,
			alCons(func() any { if (stringp(ev) && alTruthy(xaStrInListP(ev, fneff))) { return []any{"euv", ev} }; return ev }(), acc),
		)
	}
}

// Checks whether any rigid effect variable name in `evs` belongs to `fneff`.
func xaGtypEvarsAnyInP(evs any, fneff any) any {
	if (evs == nil) {
		return nil
	} else if (stringp(alHead(evs)) && alTruthy(xaStrInListP(alHead(evs), fneff))) {
		return true
	} else {
		return xaGtypEvarsAnyInP(alTail(evs), fneff)
	}
}

// Substitutes each rigid effect variable in `evs` using `emap`. A variable bound to an UNKNOWN effect stands for
// `!dyn` (bit 256): always for `'ndyn` (an argument of unknown type met it where nothing but this checker
// accounts for it, such as the nominal `!e` of `(Router !e)`) and, for a nominal effect argument of a TYPE
// (`nomty`), for `'dyn` too, so an unknown effect never reads back as a definite one a later `(Router !pure)`
// could claim. An unbound variable (no argument mentions it, or the argument was the `nil` literal) and any
// other `'dyn` binding (whose callable the capability pass's typed-effect argument checks account for)
// contribute nothing; when nothing else remains (`open`) the result is `nil`, the unconstrained effect.
func xaGtypSubstEffVarsLoop(evs any, fneff any, emap any, mask any, outevs any, nomty any, open any) any {
	if (evs == nil) {
		if (alTruthy(open) && alEqual(mask, 0) && (outevs == nil)) {
			return nil
		} else {
			return []any{"eff", mask, outevs}
		}
	} else {
		ev := alHead(evs)
		if (stringp(ev) && alTruthy(xaStrInListP(ev, fneff))) {
			hit := xaAvlGet(ev, emap)
			hv := func() any { if (hit == nil) { return nil }; return alTail(hit) }()
			if (alEq(hv, alSym("ndyn")) || (alTruthy(nomty) && alEq(hv, alSym("dyn")))) {
				return xaGtypSubstEffVarsLoop(alTail(evs), fneff, emap, (mask | 256), outevs, nomty, open)
			} else if ((hv == nil) || alEq(hv, alSym("dyn"))) {
				return xaGtypSubstEffVarsLoop(alTail(evs), fneff, emap, mask, outevs, nomty, true)
			} else {
				return xaGtypSubstEffVarsLoop(
					alTail(evs),
					fneff,
					emap,
					(mask | nth(1, hv)),
					xaFncapUnionCaps(nth(2, hv), outevs),
					nomty,
					open,
				)
			}
		} else {
			return xaGtypSubstEffVarsLoop(
				alTail(evs),
				fneff,
				emap,
				mask,
				func() any { if (stringp(ev) && alTruthy(xaStrInListP(ev, outevs))) { return outevs }; return alCons(ev, outevs) }(),
				nomty,
				open,
			)
		}
	}
}

// Drops the effect variables of `fneff` from `evs`, keeping every other entry in order.
func xaGtypEvarsMinus(evs any, fneff any, acc any) any {
	if (evs == nil) {
		return reverse(acc)
	} else if (stringp(alHead(evs)) && alTruthy(xaStrInListP(alHead(evs), fneff))) {
		return xaGtypEvarsMinus(alTail(evs), fneff, acc)
	} else {
		return xaGtypEvarsMinus(alTail(evs), fneff, alCons(alHead(evs), acc))
	}
}

// Rewrites one `("eff" mask evars)` record under `mode`: `'inst` (call-site placeholders), `'erase` (a
// first-class reference, which no call instantiates), `'subst` (a call's charge via `emap`) or `'substt` (an
// instantiated TYPE via `emap`). `nomp` marks a nominal effect argument (`!e` of `(Router !e)`) rather than a
// function type's effect slot: erasing one, or substituting a `'dyn` binding into one, yields `!dyn` instead of
// the unconstrained `nil`, which would let the value pass for `(Router !pure)` and charge nothing.
func xaGtypEffSubstOne(ef any, fneff any, emap any, mode any, nomp any) any {
	if ((ef == nil) || (fneff == nil)) {
		return ef
	} else if alEq(mode, alSym("inst")) {
		return []any{"eff", nth(1, ef), xaGtypInstEffVars(nth(2, ef), fneff, nil)}
	} else if alEq(mode, alSym("erase")) {
		if (xaGtypEvarsAnyInP(nth(2, ef), fneff) == nil) {
			return ef
		} else if alTruthy(nomp) {
			return []any{"eff", (nth(1, ef) | 256), xaGtypEvarsMinus(nth(2, ef), fneff, nil)}
		} else {
			return nil
		}
	} else {
		if alTruthy(xaGtypEvarsAnyInP(nth(2, ef), fneff)) {
			return xaGtypSubstEffVarsLoop(
				nth(2, ef),
				fneff,
				emap,
				nth(1, ef),
				nil,
				alAnd(nomp, func() any { return alEq(mode, alSym("substt")) }),
				nil,
			)
		} else {
			return ef
		}
	}
}

// Explicit-stack type rewriter instantiating, substituting, or erasing `fneff` effect vars anywhere in `ty`.
func xaGtypRwEffEval(ty any, fneff any, emap any, mode any, kstk any) any {
	if ((ty == nil) || (fneff == nil) || (pairp(ty) == nil)) {
		return xaGtypRwEffCont(ty, fneff, emap, mode, kstk)
	} else {
		tg := alHead(ty)
		if alEqual(tg, "fn") {
			ps := nth(1, ty)
			rt := nth(2, ty)
			ef := xaGtypEffSubstOne(xaGtypFnEff(ty), fneff, emap, mode, nil)
			if (ps == nil) {
				return xaGtypRwEffEval(rt, fneff, emap, mode, alCons([]any{1, nil, ef}, kstk))
			} else {
				return xaGtypRwEffEval(alHead(ps), fneff, emap, mode, alCons([]any{0, nil, alTail(ps), rt, ef}, kstk))
			}
		} else if alEqual(tg, "?") {
			return xaGtypRwEffEval(nth(1, ty), fneff, emap, mode, alCons([]any{2, xaNthSafe(2, ty)}, kstk))
		} else if alEqual(tg, "values") {
			ts := nth(1, ty)
			fl := xaNthSafe(2, ty)
			if (ts == nil) {
				return xaGtypRwEffCont(ty, fneff, emap, mode, kstk)
			} else {
				return xaGtypRwEffEval(alHead(ts), fneff, emap, mode, alCons([]any{3, nil, alTail(ts), fl}, kstk))
			}
		} else if (alEqual(tg, "g") || alEqual(tg, "m")) {
			args := nth(2, ty)
			lits := xaNthSafe(3, ty)
			if (args == nil) {
				return xaGtypRwEffCont(ty, fneff, emap, mode, kstk)
			} else {
				return xaGtypRwEffEval(
					alHead(args),
					fneff,
					emap,
					mode,
					alCons([]any{4, tg, nth(1, ty), nil, alTail(args), lits}, kstk),
				)
			}
		} else if alEqual(tg, "or") {
			ms := nth(1, ty)
			if (pairp(ms) == nil) {
				return xaGtypRwEffCont(ty, fneff, emap, mode, kstk)
			} else {
				return xaGtypRwEffEval(
					alHead(ms),
					fneff,
					emap,
					mode,
					alCons([]any{5, nil, alTail(ms), xaNthSafe(2, ty)}, kstk),
				)
			}
		} else if alEqual(tg, "u") {
			return xaGtypRwEffEval(nth(1, ty), fneff, emap, mode, alCons([]any{6, nth(2, ty)}, kstk))
		} else if alEqual(tg, "eff") {
			return xaGtypRwEffCont(xaGtypEffSubstOne(ty, fneff, emap, mode, true), fneff, emap, mode, kstk)
		} else if alEqual(tg, "vn") {
			return xaGtypRwEffEval(
				nth(2, ty),
				fneff,
				emap,
				mode,
				alCons([]any{8, nth(1, ty), nth(3, ty), xaNthSafe(4, ty)}, kstk),
			)
		} else {
			return xaGtypRwEffCont(ty, fneff, emap, mode, kstk)
		}
	}
}

// Continuation step for `xa-gtyp-rw-eff-eval` rebuilding rewritten function, optional, values, unique, union, and container types.
func xaGtypRwEffCont(val any, fneff any, emap any, mode any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		k := alHead(fr)
		if alEqual(k, 0) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaGtypRwEffEval(
					nth(3, fr),
					fneff,
					emap,
					mode,
					alCons([]any{1, reverse(ndone), nth(4, fr)}, rem),
				)
			} else {
				return xaGtypRwEffEval(
					alHead(todo),
					fneff,
					emap,
					mode,
					alCons([]any{0, ndone, alTail(todo), nth(3, fr), nth(4, fr)}, rem),
				)
			}
		} else if alEqual(k, 1) {
			return xaGtypRwEffCont(xaGtypMkFn(nth(1, fr), val, nth(2, fr)), fneff, emap, mode, rem)
		} else if alEqual(k, 2) {
			inf := nth(1, fr)
			return xaGtypRwEffCont(
				func() any { if (inf == nil) { return []any{"?", val} }; return []any{"?", val, inf} }(),
				fneff,
				emap,
				mode,
				rem,
			)
		} else if alEqual(k, 3) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				fl := nth(3, fr)
				return xaGtypRwEffCont(
					func() any { if (fl == nil) { return []any{"values", reverse(ndone)} }; return []any{"values", reverse(ndone), fl} }(),
					fneff,
					emap,
					mode,
					rem,
				)
			} else {
				return xaGtypRwEffEval(
					alHead(todo),
					fneff,
					emap,
					mode,
					alCons([]any{3, ndone, alTail(todo), nth(3, fr)}, rem),
				)
			}
		} else if alEqual(k, 5) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			inf := nth(3, fr)
			if (todo == nil) {
				return xaGtypRwEffCont(xaGtypMkOrK(reverse(ndone), inf), fneff, emap, mode, rem)
			} else {
				return xaGtypRwEffEval(
					alHead(todo),
					fneff,
					emap,
					mode,
					alCons([]any{5, ndone, alTail(todo), inf}, rem),
				)
			}
		} else if alEqual(k, 6) {
			return xaGtypRwEffEval(nth(1, fr), fneff, emap, mode, alCons([]any{7, val}, rem))
		} else if alEqual(k, 7) {
			return xaGtypRwEffCont([]any{"u", nth(1, fr), val}, fneff, emap, mode, rem)
		} else if alEqual(k, 8) {
			return xaGtypRwEffCont(xaGtypMkVnK(nth(1, fr), val, nth(2, fr), nth(3, fr)), fneff, emap, mode, rem)
		} else {
			ndone := alCons(val, nth(3, fr))
			todo := nth(4, fr)
			if (todo == nil) {
				lits := nth(5, fr)
				return xaGtypRwEffCont(
					func() any { if (lits == nil) { return []any{nth(1, fr), nth(2, fr), reverse(ndone)} }; return []any{nth(1, fr), nth(2, fr), reverse(ndone), lits} }(),
					fneff,
					emap,
					mode,
					rem,
				)
			} else {
				return xaGtypRwEffEval(
					alHead(todo),
					fneff,
					emap,
					mode,
					alCons([]any{4, nth(1, fr), nth(2, fr), ndone, alTail(todo), nth(5, fr)}, rem),
				)
			}
		}
	}
}

// Applies `xa-gtyp-rw-eff-eval` to every type in `pts`.
func xaGtypRwEffList(pts any, fneff any, emap any, mode any, acc any) any {
	if (pts == nil) {
		return reverse(acc)
	} else {
		return xaGtypRwEffList(
			alTail(pts),
			fneff,
			emap,
			mode,
			alCons(xaGtypRwEffEval(alHead(pts), fneff, emap, mode, nil), acc),
		)
	}
}

// Merges an actual effect `aef` (or `'dyn` when `nil`) into `emap` for each effect variable in `pevs` belonging to
// `fneff`. A non-nil `invp` marks an INVARIANT occurrence (the effect argument of a nominal type such as `(Sink !e)`),
// where a second, different actual effect is a type error rather than a bitwise union: `(Sink !pure)` and `(Sink !io)`
// are unrelated types, so one `!e` can never stand for both.
func xaGtypBindEffEvarsK(pevs any, aef any, fneff any, emap any, invp any) any {
	if (pevs == nil) {
		return emap
	} else {
		ev := alHead(pevs)
		if (stringp(ev) && alTruthy(xaStrInListP(ev, fneff))) {
			hit := xaAvlGet(ev, emap)
			_ic := xaGtypChkEffInvariant(ev, hit, aef, invp)
			nval := func() any {
				if ((!(hit == nil)) && alEq(alTail(hit), alSym("ndyn"))) {
					return alSym("ndyn")
				} else if (aef == nil) {
					return alSym("dyn")
				} else if (hit == nil) {
					return aef
				} else if alEq(alTail(hit), alSym("dyn")) {
					return alSym("dyn")
				} else {
					return []any{
						"eff",
						(nth(1, alTail(hit)) | nth(1, aef)),
						xaFncapUnionCaps(nth(2, aef), nth(2, alTail(hit))),
					}
				}
			}()
			return xaGtypBindEffEvarsK(alTail(pevs), aef, fneff, xaAvlPut(ev, nval, emap), invp)
		} else {
			return xaGtypBindEffEvarsK(alTail(pevs), aef, fneff, emap, invp)
		}
	}
}

// Rejects a second, different effect bound to the same effect variable at an invariant occurrence, comparing
// effect sets order-insensitively and rejecting a definite non-!dyn effect paired with an unknown/dynamic one.
func xaGtypChkEffInvariant(ev any, hit any, aef any, invp any) any {
	if ((invp == nil) || (hit == nil) || (aef == nil)) {
		return true
	} else if (alEq(alTail(hit), alSym("dyn")) || alEq(alTail(hit), alSym("ndyn"))) {
		if alTruthy(xaGtypEffDefiniteP(aef)) {
			panic(alCat("Type error: effect argument !", alCat(ev, alCat(" of an invariant type is bound to both !dyn and ", xaGtypFmtEff(aef)))))
		} else {
			return true
		}
	} else if (xaGtypEffEqP(alTail(hit), aef) == nil) {
		panic(alCat("Type error: effect argument !", alCat(ev, alCat(" of an invariant type is bound to both ", alCat(xaGtypFmtEff(alTail(hit)), alCat(" and ", xaGtypFmtEff(aef)))))))
	} else {
		return true
	}
}

// Marks each effect variable of `fneff` in `evs` as `'ndyn` in invariant map `imap`, rejecting a conflict with an
// already-pinned definite non-!dyn invariant effect.
func xaGtypBindEffInvUnk(evs any, fneff any, imap any) any {
	if (evs == nil) {
		return imap
	} else {
		ev := alHead(evs)
		if (stringp(ev) && alTruthy(xaStrInListP(ev, fneff))) {
			hit := xaAvlGet(ev, imap)
			if ((!(hit == nil)) && pairp(alTail(hit)) && alTruthy(xaGtypEffDefiniteP(alTail(hit)))) {
				panic(alCat("Type error: effect argument !", alCat(ev, alCat(" of an invariant type is bound to both ", alCat(xaGtypFmtEff(alTail(hit)), " and !dyn")))))
			} else {
				return xaGtypBindEffInvUnk(alTail(evs), fneff, xaAvlPut(ev, alSym("ndyn"), imap))
			}
		} else {
			return xaGtypBindEffInvUnk(alTail(evs), fneff, imap)
		}
	}
}

// Covariant binding of effect variables, used where a wider effect still accepts a narrower actual one
// (a callback parameter's own `(fn ... !e)` annotation).
func xaGtypBindEffEvars(pevs any, aef any, fneff any, emap any) any {
	return xaGtypBindEffEvarsK(pevs, aef, fneff, emap, nil)
}

// Pushes parallel `(param-type . actual-type)` pairs onto a worklist `stk`.
func xaGtypPushTypePairs(ps any, as any, stk any) any {
	if ((ps == nil) || (as == nil)) {
		return stk
	} else {
		return xaGtypPushTypePairs(alTail(ps), alTail(as), alCons(alCons(alHead(ps), alHead(as)), stk))
	}
}

// Pushes parallel `(list param-type actual-type invp)` items onto the effect-binding worklist `stk`.
func xaGtypPushEffPairs(ps any, as any, invp any, stk any) any {
	if ((ps == nil) || (as == nil)) {
		return stk
	} else {
		return xaGtypPushEffPairs(
			alTail(ps),
			alTail(as),
			invp,
			alCons([]any{alHead(ps), alHead(as), invp}, stk),
		)
	}
}

// Pushes `(list pt at_i invp)` for every actual type in `ats` onto `stk`.
func xaGtypPushEffOneToAll(pt any, ats any, invp any, stk any) any {
	if (ats == nil) {
		return stk
	} else {
		return xaGtypPushEffOneToAll(pt, alTail(ats), invp, alCons([]any{pt, alHead(ats), invp}, stk))
	}
}

// Pushes `(list pt_i at invp)` for every parameter type in `pts` onto `stk`.
func xaGtypPushEffAllToOne(pts any, at any, invp any, stk any) any {
	if (pts == nil) {
		return stk
	} else {
		return xaGtypPushEffAllToOne(alTail(pts), at, invp, alCons([]any{alHead(pts), at, invp}, stk))
	}
}

// Tests whether a union member has the same head shape as the actual argument type, so only the member
// that can really be instantiated at this call site contributes effect bindings.
func xaGtypEffOrShapeP(m any, at any) any {
	return (pairp(m) && pairp(at) && alEqual(alHead(m), alHead(at)))
}

// Pushes the shape-matching members of a closed union onto the effect-binding worklist, carrying `invp`
// so a union-wrapped callback (`(or (fn (i64) i64 !e) i64)`) still binds `!e` from the actual argument.
func xaGtypPushEffOr(ms any, at any, invp any, stk any) any {
	if (ms == nil) {
		return stk
	} else if alTruthy(xaGtypEffOrShapeP(alHead(ms), at)) {
		return xaGtypPushEffOr(alTail(ms), at, invp, alCons([]any{alHead(ms), at, invp}, stk))
	} else {
		return xaGtypPushEffOr(alTail(ms), at, invp, stk)
	}
}

// Pushes the shape-matching cross product of a union parameter's members and a union ACTUAL's members, so
// `(or (Router !e) i64)` still binds `!e` when the argument is itself the union `(or (Router !io) i64)`.
func xaGtypPushEffOrOrs(ms any, ats any, invp any, stk any) any {
	if (ats == nil) {
		return stk
	} else {
		return xaGtypPushEffOrOrs(ms, alTail(ats), invp, xaGtypPushEffOr(ms, alHead(ats), invp, stk))
	}
}

// Element terms an actual vector-like type offers to one parameter element position: `(vec T)` and
// `(vec T N)` offer their element, a heterogeneous or tuple term offers each slot, so a cross-tag
// coercion (`(vec (fn ... !e))` from `(vec (fn ... !io) 2)`) never drops the effect binding.
func xaGtypEffVecElems(at any) any {
	if (pairp(at) == nil) {
		return nil
	} else if alEqual(alHead(at), "vn") {
		return []any{nth(2, at)}
	} else if (alEqual(alHead(at), "g") && alTruthy(xaStrIn(nth(1, at), "vec", "tuple", "list", "pvec"))) {
		return nth(2, at)
	} else if (alEqual(alHead(at), "h") && alTruthy(xaStrIn(nth(1, at), "vec", "list"))) {
		return nth(2, at)
	} else {
		return nil
	}
}

// Tests whether a parameter type tag names a sequence container whose single element position accepts
// every slot of a differently tagged actual sequence (`(list T)` from a `(pair A B)`, `(vec T)` from a tuple).
func xaGtypEffSeqTagP(nm any) any {
	return xaStrIn(nm, "vec", "list", "pvec", "tuple")
}

// Marks every effect variable of `fneff` in `evs` as bound to an UNKNOWN effect `val` (`'dyn` or `'ndyn`, see
// `xa-gtyp-subst-eff-vars-loop`); `'ndyn` absorbs every other binding and `'dyn` absorbs all but `'ndyn`.
func xaGtypBindEffMark(evs any, fneff any, emap any, val any) any {
	if (evs == nil) {
		return emap
	} else {
		ev := alHead(evs)
		if (stringp(ev) && alTruthy(xaStrInListP(ev, fneff))) {
			hit := xaAvlGet(ev, emap)
			return xaGtypBindEffMark(
				alTail(evs),
				fneff,
				func() any { if ((!(hit == nil)) && alEq(alTail(hit), alSym("ndyn"))) { return emap }; return xaAvlPut(ev, val, emap) }(),
				val,
			)
		} else {
			return xaGtypBindEffMark(alTail(evs), fneff, emap, val)
		}
	}
}

// Tags every type in `pts` with invariant flag `invp`, prepending `(cons ty invp)` items onto `acc`.
func xaGtypTagInvList(pts any, invp any, acc any) any {
	if (pairp(pts) == nil) {
		return acc
	} else {
		return xaGtypTagInvList(alTail(pts), invp, alCons(alCons(alHead(pts), invp), acc))
	}
}

// Tags each type argument of a `("g"/"m" name args)` term with per-position invariance (`'strict` and `'contra`
// force `t`), prepending `(cons arg ninv)` items onto `acc`.
func xaGtypTagInvG(name any, mode any, args any, invp any, idx any, subst any, acc any) any {
	if (pairp(args) == nil) {
		return acc
	} else {
		m := xaGtypInvModeAt(name, mode, idx, subst)
		ninv := alOr(invp, func() any { return (alEq(m, alSym("strict")) || alEq(m, alSym("contra"))) })
		return xaGtypTagInvG(
			name,
			mode,
			alTail(args),
			invp,
			(idx + 1),
			subst,
			alCons(alCons(alHead(args), ninv), acc),
		)
	}
}

// Pushes paired `("g"/"m" name args)` parameter and actual types onto `xa-gtyp-bind-eff-work`'s worklist using
// each argument position's computed variance (`'strict` and `'contra` force `ninv = t`).
func xaGtypPushEffGPairs(name any, mode any, pts any, ats any, invp any, idx any, subst any, acc any) any {
	if ((pairp(pts) == nil) || (pairp(ats) == nil)) {
		return acc
	} else {
		m := xaGtypInvModeAt(name, mode, idx, subst)
		ninv := func() any {
			if ((invp == nil) && alTruthy(xaGtypEffCovAtP(name, idx, subst))) {
				return alSym("cov")
			} else if (alTruthy(invp) || alEq(m, alSym("strict")) || alEq(m, alSym("contra"))) {
				return true
			} else {
				return nil
			}
		}()
		return xaGtypPushEffGPairs(
			name,
			mode,
			alTail(pts),
			alTail(ats),
			invp,
			(idx + 1),
			subst,
			alCons([]any{alHead(pts), alHead(ats), ninv}, acc),
		)
	}
}

// Splits the effect variables a worklist of `(type . invp)` items mentions into `(fnevs . nomevs)`:
// covariant callback effect slots go to `fnevs`, while nominal effect arguments (`!e` of `(Router !e)`),
// function parameter types, and anything nested inside an invariant (`'strict`) or contravariant (`'contra`)
// container/nominal position go to `nomevs`.
func xaGtypTypeEvarsSplit(stk any, fnevs any, nomevs any, subst any) any {
	if (stk == nil) {
		return alCons(fnevs, nomevs)
	} else {
		it := alHead(stk)
		t0 := alHead(it)
		invp := alTail(it)
		rem := alTail(stk)
		if (pairp(t0) == nil) {
			return xaGtypTypeEvarsSplit(rem, fnevs, nomevs, subst)
		} else if alEqual(alHead(t0), "eff") {
			return xaGtypTypeEvarsSplit(rem, fnevs, xaFncapUnionCaps(nth(2, t0), nomevs), subst)
		} else if alEqual(alHead(t0), "fn") {
			ef := xaGtypFnEff(t0)
			r1 := alCons(alCons(nth(2, t0), invp), xaGtypTagInvList(nth(1, t0), true, rem))
			if alTruthy(invp) {
				return xaGtypTypeEvarsSplit(
					r1,
					fnevs,
					func() any { if pairp(ef) { return xaFncapUnionCaps(nth(2, ef), nomevs) }; return nomevs }(),
					subst,
				)
			} else {
				return xaGtypTypeEvarsSplit(
					r1,
					func() any { if pairp(ef) { return xaFncapUnionCaps(nth(2, ef), fnevs) }; return fnevs }(),
					nomevs,
					subst,
				)
			}
		} else if (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m")) {
			lits := xaNthSafe(3, t0)
			nm := nth(1, t0)
			return xaGtypTypeEvarsSplit(
				xaGtypTagInvG(
					nm,
					xaGtypInvMode(nm),
					nth(2, t0),
					invp,
					0,
					subst,
					func() any { if pairp(lits) { return xaGtypTagInvList(lits, invp, rem) }; return rem }(),
				),
				fnevs,
				nomevs,
				subst,
			)
		} else if alEqual(alHead(t0), "h") {
			lits := xaNthSafe(2, t0)
			return xaGtypTypeEvarsSplit(
				func() any { if pairp(lits) { return xaGtypTagInvList(lits, invp, rem) }; return rem }(),
				fnevs,
				nomevs,
				subst,
			)
		} else if (alEqual(alHead(t0), "or") || alEqual(alHead(t0), "values")) {
			return xaGtypTypeEvarsSplit(xaGtypTagInvList(nth(1, t0), invp, rem), fnevs, nomevs, subst)
		} else if alEqual(alHead(t0), "?") {
			return xaGtypTypeEvarsSplit(alCons(alCons(nth(1, t0), invp), rem), fnevs, nomevs, subst)
		} else if alEqual(alHead(t0), "u") {
			return xaGtypTypeEvarsSplit(
				alCons(alCons(nth(1, t0), invp), alCons(alCons(nth(2, t0), invp), rem)),
				fnevs,
				nomevs,
				subst,
			)
		} else if alEqual(alHead(t0), "vn") {
			return xaGtypTypeEvarsSplit(alCons(alCons(nth(2, t0), invp), rem), fnevs, nomevs, subst)
		} else {
			return xaGtypTypeEvarsSplit(rem, fnevs, nomevs, subst)
		}
	}
}

// Binds every effect variable of `fneff` mentioned in `pts` (under invariant flag `invp` and substitution `subst`)
// to an unknown effect, updating `(emap . imap)`: covariant slots mark `'dyn` in `emap`, nominal/invariant/
// contravariant slots mark `'ndyn` in `imap`.
func xaGtypBindEffUnknownPair(pts any, invp any, fneff any, subst any, emap any, imap any) any {
	sp := xaGtypTypeEvarsSplit(xaGtypTagInvList(pts, invp, nil), nil, nil, subst)
	return alCons(xaGtypBindEffMark(alHead(sp), fneff, emap, alSym("dyn")), xaGtypBindEffInvUnk(alTail(sp), fneff, imap))
}

// Reconciles invariant (`imap`) and covariant (`emap`) effect bindings for every callee effect parameter:
// each invariant binding pins the parameter's exact effect, and any covariant binding must be a sub-effect of it.
func xaGtypReconcileEffMaps(fneff any, emap any, imap any) any {
	if (fneff == nil) {
		return emap
	} else {
		ev := alHead(fneff)
		ihit := xaAvlGet(ev, imap)
		chit := xaAvlGet(ev, emap)
		if (ihit == nil) {
			return xaGtypReconcileEffMaps(alTail(fneff), emap, imap)
		} else if (alEq(alTail(ihit), alSym("ndyn")) || alEq(alTail(ihit), alSym("dyn"))) {
			nval := func() any { if (alEq(alTail(ihit), alSym("ndyn")) || ((!(chit == nil)) && alEq(alTail(chit), alSym("ndyn")))) { return alSym("ndyn") }; return alSym("dyn") }()
			return xaGtypReconcileEffMaps(alTail(fneff), xaAvlPut(ev, nval, emap), imap)
		} else if (chit == nil) {
			return xaGtypReconcileEffMaps(alTail(fneff), xaAvlPut(ev, alTail(ihit), emap), imap)
		} else if (alEq(alTail(chit), alSym("dyn")) || alEq(alTail(chit), alSym("ndyn"))) {
			if alTruthy(xaGtypEffDefiniteP(alTail(ihit))) {
				panic(alCat("Type error: effect argument !", alCat(ev, alCat(" of an invariant type is bound to both ", alCat(xaGtypFmtEff(alTail(ihit)), " and !dyn")))))
			} else {
				return xaGtypReconcileEffMaps(alTail(fneff), xaAvlPut(ev, alTail(ihit), emap), imap)
			}
		} else if alTruthy(xaGtypEffSubP(alTail(chit), alTail(ihit))) {
			return xaGtypReconcileEffMaps(alTail(fneff), xaAvlPut(ev, alTail(ihit), emap), imap)
		} else {
			panic(alCat("Type error: effect argument !", alCat(ev, alCat(" of an invariant type is bound to both ", alCat(xaGtypFmtEff(alTail(ihit)), alCat(" and ", xaGtypFmtEff(alTail(chit))))))))
		}
	}
}

// Effect variables of `fneff` that no raw parameter type in `rawps` mentions: only the return type publishes
// them, so no argument can bind them.
func xaGtypRetOnlyEvars(rawps any, fneff any) any {
	if (fneff == nil) {
		return nil
	} else {
		return xaGtypEvarsMinus(fneff, xaFncapRawtEvars(rawps, nil), nil)
	}
}

// The `("eff" mask nil)` record of `fn`'s own inferred capabilities when it has return-only effect variables
// and some capability, else nil. Every callable `fn`'s body builds into its result is charged to `fn`, so those
// capabilities bound what a callback typed with such a variable can do; a function with none keeps the variable
// polymorphic, as the phantom effect argument of a generated constructor (`make-Phantom`) needs.
func xaGtypRetOnlyEff(fn any, rawps any, fneff any, st0 any) any {
	if (xaGtypRetOnlyEvars(rawps, fneff) == nil) {
		return nil
	} else {
		ce := xaGtypFnCapEff(fn, st0)
		m := func() any { if pairp(ce) { return nth(1, ce) }; return 0 }()
		if (numberp(m) && (!(alEqual(m, 0)))) {
			return []any{"eff", m, nil}
		} else {
			return nil
		}
	}
}

// Binds each effect variable of `evs` the call left unbound in `emap` to `eff`.
func xaGtypBindRoLoop(evs any, eff any, emap any) any {
	if (evs == nil) {
		return emap
	} else if (!(xaAvlGet(alHead(evs), emap) == nil)) {
		return xaGtypBindRoLoop(alTail(evs), eff, emap)
	} else {
		return xaGtypBindRoLoop(alTail(evs), eff, xaAvlPut(alHead(evs), eff, emap))
	}
}

// Binds the return-only effect variables of a call to `hn` to `hn`'s own capabilities (`xa-gtyp-ret-only-eff`),
// so `(specs ls)` of `(def (specs !e) ((ls (list i64))) -> (list (ChildSpec sym sym !e)) (!io !actors !e) ...)`
// reads back as `(list (ChildSpec sym sym (!io !actors)))`, never as a polymorphic result passing for `!pure`.
func xaGtypBindRetOnly(hn any, rawps any, fneff any, st0 any, emap any) any {
	eff := xaGtypRetOnlyEff(hn, rawps, fneff, st0)
	if (eff == nil) {
		return emap
	} else {
		return xaGtypBindRoLoop(xaGtypRetOnlyEvars(rawps, fneff), eff, emap)
	}
}

// Extends the skolem type map of `fn`'s body check so each return-only effect variable reads as `fn`'s own
// capabilities (`xa-gtyp-ret-only-eff`), exactly what every call site binds it to.
func xaGtypRetOnlyTmap(fn any, rawps any, st0 any, tmap any) any {
	fneff := func() any { if (st0 == nil) { return nil }; return xaSbGetVal(alCat(" ?gfneff:", fn), st0) }()
	eff := xaGtypRetOnlyEff(fn, rawps, fneff, st0)
	if (eff == nil) {
		return tmap
	} else {
		return xaGtypRoTmapLoop(xaGtypRetOnlyEvars(rawps, fneff), eff, tmap)
	}
}

// Maps the effect token `!ev` of each `ev` in `evs` to `eff` in `tmap`.
func xaGtypRoTmapLoop(evs any, eff any, tmap any) any {
	if (evs == nil) {
		return tmap
	} else {
		return xaGtypRoTmapLoop(alTail(evs), eff, xaAvlPut(alCat("!", alHead(evs)), eff, tmap))
	}
}

// True when actual type `at` says nothing about the effects the structured parameter type `pt` carries: gradual
// `any`, an unbound unification variable, the heterogeneous-slot marker, a heterogeneous literal that records no
// element types, or a bare container name standing for any instance of `pt`. A `(Router !e)` parameter met by
// such an argument cannot bind `!e`; leaving it unbound would charge nothing for the callbacks inside.
func xaGtypEffAtUnknownP(pt any, at any) any {
	if (at == nil) {
		return true
	} else if alEqual(at, "__het__") {
		return true
	} else if stringp(at) {
		return alAnd(
			(alEqual(alHead(pt), "g") || alEqual(alHead(pt), "m")),
			func() any {
				return xaGtypGradualCompatP(pt, at)
			},
		)
	} else if alEqual(alHead(at), "uv") {
		return true
	} else if alEqual(alHead(at), "h") {
		return (xaGtypHetElems(at) == nil)
	} else {
		return nil
	}
}

// Explicit-worklist matcher binding callee effect parameters `fneff` from instantiated param types and actual arg
// types. Each worklist entry carries `(list pt at invp)` so nominal effect arguments and types nested inside a
// strict invariant container (`(pid M)`) pin exact bindings in `imap`, while covariant callback occurrences collect
// lower bounds in `emap` checked as sub-effects by `xa-gtyp-reconcile-eff-maps`.
func xaGtypBindEffWork(stk any, fneff any, subst any, emap any, imap any) any {
	if (stk == nil) {
		return xaGtypReconcileEffMaps(fneff, emap, imap)
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		pt := nth(0, it)
		at := xaGtypDeref(nth(1, it), subst)
		invp := nth(2, it)
		if ((pt == nil) || (pairp(pt) == nil) || alEqual(at, "nil") || alEqual(at, "__err__")) {
			return xaGtypBindEffWork(rem, fneff, subst, emap, imap)
		} else {
			tg := alHead(pt)
			if ((xaStrIn(tg, "eff", "fn", "?", "or") == nil) && alTruthy(xaGtypEffAtUnknownP(pt, at))) {
				res := xaGtypBindEffUnknownPair([]any{pt}, invp, fneff, subst, emap, imap)
				return xaGtypBindEffWork(rem, fneff, subst, alHead(res), alTail(res))
			} else if (pairp(at) && alEqual(alHead(at), "u")) {
				return xaGtypBindEffWork(
					alCons([]any{pt, nth(1, at), invp}, alCons([]any{pt, nth(2, at), invp}, rem)),
					fneff,
					subst,
					emap,
					imap,
				)
			} else if ((!(alEqual(tg, "or"))) && alTruthy(xaGtypOrP(at))) {
				return xaGtypBindEffWork(xaGtypPushEffOneToAll(pt, nth(1, at), invp, rem), fneff, subst, emap, imap)
			} else if ((!(alEqual(tg, "?"))) && pairp(at) && alEqual(alHead(at), "?")) {
				return xaGtypBindEffWork(alCons([]any{pt, nth(1, at), invp}, rem), fneff, subst, emap, imap)
			} else if alEqual(tg, "fn") {
				pef := xaGtypFnEff(pt)
				atfn := (pairp(at) && alEqual(alHead(at), "fn"))
				aef0 := func() any { if alTruthy(atfn) { return xaGtypFnEff(at) }; return nil }()
				aef := func() any { if (pairp(aef0) && alTruthy(xaGtypEvarsHasEuvP(nth(2, aef0)))) { return nil }; return aef0 }()
				hasp := alAnd((!(pef == nil)), func() any { return xaGtypEvarsAnyInP(nth(2, pef), fneff) })
				emap1 := func() any { if ((invp == nil) && alTruthy(hasp)) { return xaGtypBindEffEvars(nth(2, pef), aef, fneff, emap) }; return emap }()
				imap1 := func() any { if ((!(invp == nil)) && alTruthy(hasp)) { return func() any { if (!(aef == nil)) { return xaGtypBindEffEvarsK(nth(2, pef), aef, fneff, imap, true) }; return xaGtypBindEffInvUnk(nth(2, pef), fneff, imap) }() }; return imap }()
				if alTruthy(atfn) {
					return xaGtypBindEffWork(
						xaGtypPushEffPairs(
							nth(1, pt),
							nth(1, at),
							true,
							alCons([]any{nth(2, pt), nth(2, at), invp}, rem),
						),
						fneff,
						subst,
						emap1,
						imap1,
					)
				} else {
					r1 := xaGtypBindEffUnknownPair([]any{nth(2, pt)}, invp, fneff, subst, emap1, imap1)
					r2 := xaGtypBindEffUnknownPair(nth(1, pt), true, fneff, subst, alHead(r1), alTail(r1))
					return xaGtypBindEffWork(rem, fneff, subst, alHead(r2), alTail(r2))
				}
			} else if alEqual(tg, "?") {
				if (pairp(at) && alEqual(alHead(at), "?")) {
					return xaGtypBindEffWork(alCons([]any{nth(1, pt), nth(1, at), invp}, rem), fneff, subst, emap, imap)
				} else if alEqual(at, "nil") {
					return xaGtypBindEffWork(rem, fneff, subst, emap, imap)
				} else {
					return xaGtypBindEffWork(alCons([]any{nth(1, pt), at, invp}, rem), fneff, subst, emap, imap)
				}
			} else if ((alEqual(tg, "g") || alEqual(tg, "m")) &&
				pairp(at) &&
				(alEqual(alHead(at), "g") || alEqual(alHead(at), "m")) &&
				alEqual(nth(1, pt), nth(1, at))) {
				return xaGtypBindEffWork(
					xaGtypPushEffGPairs(
						nth(1, pt),
						xaGtypInvMode(nth(1, pt)),
						nth(2, pt),
						nth(2, at),
						invp,
						0,
						subst,
						rem,
					),
					fneff,
					subst,
					emap,
					imap,
				)
			} else if (alEqual(tg, "g") &&
				alEqual(nth(1, pt), "pair") &&
				alEqual(xaListLen(nth(2, pt)), 2) &&
				pairp(at) &&
				(alEqual(alHead(at), "g") || alEqual(alHead(at), "h")) &&
				alEqual(nth(1, at), "list") &&
				pairp(nth(2, at))) {
				return xaGtypBindEffWork(
					alCons([]any{nth(0, nth(2, pt)), alHead(nth(2, at)), invp}, alCons([]any{nth(1, nth(2, pt)), at, invp}, rem)),
					fneff,
					subst,
					emap,
					imap,
				)
			} else if (alEqual(tg, "g") &&
				alEqual(nth(1, pt), "list") &&
				alEqual(xaListLen(nth(2, pt)), 1) &&
				pairp(at) &&
				alEqual(alHead(at), "g") &&
				alEqual(nth(1, at), "pair") &&
				alEqual(xaListLen(nth(2, at)), 2)) {
				return xaGtypBindEffWork(
					alCons([]any{alHead(nth(2, pt)), nth(0, nth(2, at)), invp}, alCons([]any{pt, nth(1, nth(2, at)), invp}, rem)),
					fneff,
					subst,
					emap,
					imap,
				)
			} else if (alEqual(tg, "g") &&
				alEqual(nth(1, pt), "tuple") &&
				pairp(nth(2, pt)) &&
				pairp(xaGtypEffVecElems(at))) {
				es := xaGtypEffVecElems(at)
				return xaGtypBindEffWork(
					func() any { if alEqual(xaListLen(es), xaListLen(nth(2, pt))) { return xaGtypPushEffPairs(nth(2, pt), es, invp, rem) }; return xaGtypPushEffAllToOne(nth(2, pt), alHead(es), invp, rem) }(),
					fneff,
					subst,
					emap,
					imap,
				)
			} else if (alEqual(tg, "g") &&
				alTruthy(xaGtypEffSeqTagP(nth(1, pt))) &&
				alEqual(xaListLen(nth(2, pt)), 1) &&
				pairp(xaGtypEffVecElems(at))) {
				return xaGtypBindEffWork(
					xaGtypPushEffOneToAll(alHead(nth(2, pt)), xaGtypEffVecElems(at), invp, rem),
					fneff,
					subst,
					emap,
					imap,
				)
			} else if alEqual(tg, "or") {
				ats := func() any { if (pairp(at) && alEqual(alHead(at), "or")) { return nth(1, at) }; return []any{at} }()
				sel := xaGtypPushEffOrOrs(nth(1, pt), ats, invp, nil)
				return xaGtypBindEffWork(
					xaRevPrepend(
						func() any { if (sel == nil) { return xaGtypPushEffAllToOne(nth(1, pt), at, invp, nil) }; return sel }(),
						rem,
					),
					fneff,
					subst,
					emap,
					imap,
				)
			} else if (alEqual(tg, "values") && pairp(at) && alEqual(alHead(at), "values")) {
				return xaGtypBindEffWork(
					xaGtypPushEffPairs(nth(1, pt), nth(1, at), invp, rem),
					fneff,
					subst,
					emap,
					imap,
				)
			} else if alEqual(tg, "vn") {
				es := xaGtypEffVecElems(at)
				return xaGtypBindEffWork(
					func() any { if (es == nil) { return rem }; return xaGtypPushEffOneToAll(nth(2, pt), es, invp, rem) }(),
					fneff,
					subst,
					emap,
					imap,
				)
			} else if (alEqual(tg, "eff") && alEq(invp, alSym("cov"))) {
				defp := (pairp(at) && alEqual(alHead(at), "eff") && (xaGtypEvarsHasEuvP(nth(2, at)) == nil))
				inp := xaGtypEvarsAnyInP(nth(2, pt), fneff)
				return xaGtypBindEffWork(
					rem,
					fneff,
					subst,
					func() any { if (alTruthy(defp) && alTruthy(inp)) { return xaGtypBindEffEvars(nth(2, pt), at, fneff, emap) }; return emap }(),
					func() any {
						if ((at == nil) || (inp == nil)) {
							return imap
						} else if alTruthy(defp) {
							return imap
						} else {
							return xaGtypBindEffInvUnk(nth(2, pt), fneff, imap)
						}
					}(),
				)
			} else if alEqual(tg, "eff") {
				return xaGtypBindEffWork(
					rem,
					fneff,
					subst,
					emap,
					func() any {
						if ((at == nil) || (xaGtypEvarsAnyInP(nth(2, pt), fneff) == nil)) {
							return imap
						} else if (pairp(at) && alEqual(alHead(at), "eff") && (xaGtypEvarsHasEuvP(nth(2, at)) == nil)) {
							return xaGtypBindEffEvarsK(nth(2, pt), at, fneff, imap, true)
						} else {
							return xaGtypBindEffInvUnk(nth(2, pt), fneff, imap)
						}
					}(),
				)
			} else {
				res := xaGtypBindEffUnknownPair([]any{pt}, invp, fneff, subst, emap, imap)
				return xaGtypBindEffWork(rem, fneff, subst, alHead(res), alTail(res))
			}
		}
	}
}

// Instantiates rigid effect parameters `fneff` inside instantiated callee parameter types `iptypes` at a call site.
func xaGtypInstEffPtypes(pts any, fneff any, acc any) any {
	return xaGtypRwEffList(pts, fneff, nil, alSym("inst"), acc)
}

// Unwraps an optional `("p" min_gid inner)` poly-scheme wrapper when inspecting local function types.
func xaGtypUnwrapPoly(vt any) any {
	if (pairp(vt) && alEqual(alHead(vt), "p")) {
		return nth(2, vt)
	} else {
		return vt
	}
}

// Analyzes a callable argument executed by a higher-order form (`xa-try`, `spawn`, `pmap*`, `pfold`, `__xa_future`,
// `__xa_par_run`, `funcall`/`apply`, or an effect-polymorphic callee) inside a lambda body, returning
// `(list nstk nmask nevs)` or `nil` when the callee is dynamic/unknown (an `extern-c` name is never a builtin).
func xaGtypLamEffHoArg(targ any, shad any, env any, state any, subst any, rem any, mask any, evs any) any {
	if alTruthy(xaFncapIsInlineLamP(targ)) {
		lh := xaParseLambdaHdr(alTail(targ))
		nshad := xaSymSetAddList(nth(1, lh), shad)
		return []any{xaPushExprsWith(nshad, rem, nth(4, lh)), mask, evs}
	} else if symbolp(targ) {
		tn := alStr(targ)
		if alTruthy(xaSbHasP(tn, shad)) {
			return nil
		} else if (!(xaAvlGet(tn, alHead(env)) == nil)) {
			vt := xaGtypDeref(xaGtypUnwrapPoly(alTail(xaAvlGet(tn, alHead(env)))), subst)
			if (pairp(vt) && alEqual(alHead(vt), "fn") && (!(xaGtypFnEff(vt) == nil))) {
				ve := xaGtypFnEff(vt)
				if alTruthy(xaGtypEvarsHasEuvP(nth(2, ve))) {
					return nil
				} else {
					return []any{rem, (mask | nth(1, ve)), xaFncapUnionCaps(nth(2, ve), evs)}
				}
			} else {
				return nil
			}
		} else if alTruthy(xaSbHasP(tn, alVecRef(state, 1))) {
			if ((!(xaSbGetVal(alCat(" ?fneffdecl:", tn), alVecRef(state, 3)) == nil)) ||
				(!(xaFncapCalleeEffParams(tn, alVecRef(state, 3)) == nil))) {
				return nil
			} else {
				fe := xaGtypFnCapEff(tn, alVecRef(state, 3))
				if (fe == nil) {
					return nil
				} else {
					return []any{rem, (mask | nth(1, fe)), evs}
				}
			}
		} else if ((xaExternCP(tn, alVecRef(state, 3)) == nil) && (!(xaBuiltinInfo(xaBiName(tn)) == nil))) {
			bn := xaBiName(tn)
			thk := xaFncapHoKind(bn)
			if (!(thk == nil)) {
				return nil
			} else {
				rc := xaOpRequiredCap(bn)
				return []any{
					rem,
					func() any { if (rc == nil) { return mask }; return (mask | xaCapOneMask(rc)) }(),
					evs,
				}
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Explicit-stack predicate testing whether a raw type mentions an effect var in `efdecl`, either on a nested
// `(fn ... eff)` annotation or as the effect ARGUMENT of an effect-parameterized nominal type (`(Router !e)`);
// missing the second form made every lambda that captures such a value look dynamic-effect.
func xaGtypRawtHasEvarP(stk any, efdecl any) any {
	if (stk == nil) {
		return nil
	} else {
		t0 := alHead(stk)
		rem := alTail(stk)
		if (pairp(t0) && alTruthy(xaProperListP(t0)) && symbolp(alHead(t0))) {
			hs := stringDowncase(alStr(alHead(t0)))
			as := alTail(t0)
			if (alEqual(hs, "fn") && alEqual(xaListLen(as), 3) && alTruthy(xaProperListP(nth(0, as)))) {
				pe := xaParseFnTypeEff(nth(2, as), nil, nil)
				if ((!(pe == nil)) && alTruthy(xaFncapAnyInListP(nth(2, pe), efdecl))) {
					return true
				} else {
					return xaGtypRawtHasEvarP(alCons(nth(1, as), xaRevPrepend(nth(0, as), rem)), efdecl)
				}
			} else if (alEqual(hs, "fn") && alEqual(xaListLen(as), 2) && alTruthy(xaProperListP(nth(0, as)))) {
				return xaGtypRawtHasEvarP(alCons(nth(1, as), xaRevPrepend(nth(0, as), rem)), efdecl)
			} else if alTruthy(xaEffListTargP(t0)) {
				return xaGtypRawtHasEvarP(xaRevPrepend(t0, rem), efdecl)
			} else {
				return xaGtypRawtHasEvarP(xaRevPrepend(as, rem), efdecl)
			}
		} else {
			ev := xaEffTokenName(t0)
			if (stringp(ev) && alTruthy(xaStrInListP(ev, efdecl))) {
				return true
			} else {
				return xaGtypRawtHasEvarP(rem, efdecl)
			}
		}
	}
}

// Verifies that every declared effect variable in `efdecl` occurs somewhere inside callee raw parameter types `rawps`.
func xaGtypRawpsCoverEfdeclP(efdecl any, rawps any) any {
	if (efdecl == nil) {
		return true
	} else if alTruthy(xaGtypRawtHasEvarP(rawps, []any{alHead(efdecl)})) {
		return xaGtypRawpsCoverEfdeclP(alTail(efdecl), rawps)
	} else {
		return nil
	}
}

// Pushes `(rawp . elem)` pairs for every element of `xs` onto a poly-arg matching worklist `stk`.
func xaGtypLamEffPushOneToAll(rawp any, xs any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaGtypLamEffPushOneToAll(rawp, alTail(xs), alCons(alCons(rawp, alHead(xs)), stk))
	}
}

// Pushes all non-tail expressions of a non-empty `progn` onto `rem`, returning `(last-expr . new-rem)`.
func xaGtypLamEffPushProgn(xs any, shad any, rem any) any {
	if (alTail(xs) == nil) {
		return alCons(alHead(xs), rem)
	} else {
		return xaGtypLamEffPushProgn(alTail(xs), shad, alCons(alCons(alHead(xs), shad), rem))
	}
}

// Explicit-stack folder extracting `(mask . evs)` contributed to `efdecl` from `(raw-param-type . var-type)` pairs for
// local variables passed to top-level or nested (`?`, `list`, `vec`, `pair`, `tuple`, etc.) effect-polymorphic params.
func xaGtypLamEffTyFold(stk any, efdecl any, subst any, mask any, evs any) any {
	if (stk == nil) {
		return alCons(mask, evs)
	} else {
		pr := alHead(stk)
		rem := alTail(stk)
		rawp := alHead(pr)
		vt := xaGtypDeref(xaGtypUnwrapPoly(alTail(pr)), subst)
		if (!(alTruthy(xaGtypRawtHasEvarP([]any{rawp}, efdecl)))) {
			return xaGtypLamEffTyFold(rem, efdecl, subst, mask, evs)
		} else if (pairp(vt) && alEqual(alHead(vt), "u")) {
			return xaGtypLamEffTyFold(
				alCons(alCons(rawp, nth(1, vt)), alCons(alCons(rawp, nth(2, vt)), rem)),
				efdecl,
				subst,
				mask,
				evs,
			)
		} else if ((!(xaEffTokenName(rawp) == nil)) || alTruthy(xaEffListTargP(rawp))) {
			if (pairp(vt) && alEqual(alHead(vt), "eff") && (xaGtypEvarsHasEuvP(nth(2, vt)) == nil)) {
				return xaGtypLamEffTyFold(rem, efdecl, subst, (mask | nth(1, vt)), xaFncapUnionCaps(nth(2, vt), evs))
			} else {
				return nil
			}
		} else if (!(pairp(rawp) && alTruthy(xaProperListP(rawp)) && symbolp(alHead(rawp)))) {
			return nil
		} else {
			hs0 := stringDowncase(alStr(alHead(rawp)))
			hs := func() any { if ((alLen(hs0) > 1) && alEqual(alAt(hs0, 0), 33)) { return alSub(hs0, 1, alLen(hs0)) }; return hs0 }()
			as := alTail(rawp)
			if (alEqual(hs, "fn") && alEqual(xaListLen(as), 3) && alTruthy(xaProperListP(nth(0, as)))) {
				if (!(pairp(vt) && alEqual(alHead(vt), "fn"))) {
					return nil
				} else {
					pe := xaParseFnTypeEff(nth(2, as), nil, nil)
					hasOut := alAnd((!(pe == nil)), func() any { return xaFncapAnyInListP(nth(2, pe), efdecl) })
					hasIn := xaGtypRawtHasEvarP(alCons(nth(1, as), nth(0, as)), efdecl)
					ve := xaGtypFnEff(vt)
					if (alTruthy(hasOut) && ((ve == nil) || alTruthy(xaGtypEvarsHasEuvP(nth(2, ve))))) {
						return nil
					} else {
						m1 := func() any { if alTruthy(hasOut) { return (mask | nth(1, ve)) }; return mask }()
						e1 := func() any { if alTruthy(hasOut) { return xaFncapUnionCaps(nth(2, ve), evs) }; return evs }()
						if alTruthy(hasIn) {
							if (!(alEqual(xaListLen(nth(0, as)), xaListLen(nth(1, vt))))) {
								return nil
							} else {
								return xaGtypLamEffTyFold(
									alCons(alCons(nth(1, as), nth(2, vt)), xaGtypPushTypePairs(nth(0, as), nth(1, vt), rem)),
									efdecl,
									subst,
									m1,
									e1,
								)
							}
						} else {
							return xaGtypLamEffTyFold(rem, efdecl, subst, m1, e1)
						}
					}
				}
			} else if (alEqual(hs, "fn") && alEqual(xaListLen(as), 2) && alTruthy(xaProperListP(nth(0, as)))) {
				if (pairp(vt) &&
					alEqual(alHead(vt), "fn") &&
					alEqual(xaListLen(nth(0, as)), xaListLen(nth(1, vt)))) {
					return xaGtypLamEffTyFold(
						alCons(alCons(nth(1, as), nth(2, vt)), xaGtypPushTypePairs(nth(0, as), nth(1, vt), rem)),
						efdecl,
						subst,
						mask,
						evs,
					)
				} else {
					return nil
				}
			} else if (alEqual(hs, "?") && alEqual(xaListLen(as), 1)) {
				if alEqual(vt, "nil") {
					return xaGtypLamEffTyFold(rem, efdecl, subst, mask, evs)
				} else if (pairp(vt) && alEqual(alHead(vt), "?")) {
					return xaGtypLamEffTyFold(alCons(alCons(alHead(as), nth(1, vt)), rem), efdecl, subst, mask, evs)
				} else {
					return xaGtypLamEffTyFold(alCons(alCons(alHead(as), vt), rem), efdecl, subst, mask, evs)
				}
			} else if (alEqual(hs, "list") && alEqual(xaListLen(as), 1) && alEqual(vt, "nil")) {
				return xaGtypLamEffTyFold(rem, efdecl, subst, mask, evs)
			} else if (alEqual(hs, "list") &&
				alEqual(xaListLen(as), 1) &&
				pairp(vt) &&
				alEqual(alHead(vt), "g") &&
				alEqual(nth(1, vt), "pair") &&
				alEqual(xaListLen(nth(2, vt)), 2)) {
				return xaGtypLamEffTyFold(
					alCons(alCons(alHead(as), nth(0, nth(2, vt))), alCons(alCons(rawp, nth(1, nth(2, vt))), rem)),
					efdecl,
					subst,
					mask,
					evs,
				)
			} else if (alEqual(hs, "vec") &&
				alEqual(xaListLen(as), 1) &&
				pairp(vt) &&
				alEqual(alHead(vt), "g") &&
				alEqual(nth(1, vt), "tuple")) {
				return xaGtypLamEffTyFold(
					xaGtypLamEffPushOneToAll(alHead(as), nth(2, vt), rem),
					efdecl,
					subst,
					mask,
					evs,
				)
			} else if (alEqual(hs, "tuple") &&
				pairp(vt) &&
				alEqual(alHead(vt), "g") &&
				alEqual(nth(1, vt), "vec") &&
				pairp(xaNthSafe(3, vt)) &&
				alEqual(xaListLen(nth(3, vt)), xaListLen(as))) {
				return xaGtypLamEffTyFold(xaGtypPushTypePairs(as, nth(3, vt), rem), efdecl, subst, mask, evs)
			} else if (pairp(vt) && alEqual(alHead(vt), "h") && pairp(xaNthSafe(2, vt))) {
				if (alEqual(hs, nth(1, vt)) && alEqual(xaListLen(as), 1)) {
					return xaGtypLamEffTyFold(
						xaGtypLamEffPushOneToAll(alHead(as), nth(2, vt), rem),
						efdecl,
						subst,
						mask,
						evs,
					)
				} else if (alEqual(hs, "tuple") &&
					alEqual(nth(1, vt), "vec") &&
					alEqual(xaListLen(as), xaListLen(nth(2, vt)))) {
					return xaGtypLamEffTyFold(xaGtypPushTypePairs(as, nth(2, vt), rem), efdecl, subst, mask, evs)
				} else {
					return nil
				}
			} else if (pairp(vt) &&
				(alEqual(alHead(vt), "g") || alEqual(alHead(vt), "m")) &&
				alEqual(nth(1, vt), hs) &&
				alEqual(xaListLen(nth(2, vt)), xaListLen(as))) {
				return xaGtypLamEffTyFold(xaGtypPushTypePairs(as, nth(2, vt), rem), efdecl, subst, mask, evs)
			} else {
				return nil
			}
		}
	}
}

// Explicit-stack worker matching call arguments against effect-polymorphic raw parameter types (including nested
// `(? (fn ... !e))`, `(list (fn ... !e))`, `(vec ...)`, `(pair ...)`, `(tuple ...)`, and typed local vars).
func xaGtypLamEffPolyWork(stk any, efdecl any, shad any, env any, state any, subst any, rem any, mask any, evs any) any {
	if (stk == nil) {
		return []any{rem, mask, evs}
	} else {
		pr := alHead(stk)
		srem := alTail(stk)
		rawp := alHead(pr)
		arg := alTail(pr)
		if (!(alTruthy(xaGtypRawtHasEvarP([]any{rawp}, efdecl)))) {
			return xaGtypLamEffPolyWork(
				srem,
				efdecl,
				shad,
				env,
				state,
				subst,
				alCons(alCons(arg, shad), rem),
				mask,
				evs,
			)
		} else if (pairp(arg) &&
			alTruthy(xaProperListP(arg)) &&
			symbolp(alHead(arg)) &&
			alEqual(alStr(alHead(arg)), "if") &&
			alEqual(xaListLen(alTail(arg)), 3)) {
			return xaGtypLamEffPolyWork(
				alCons(alCons(rawp, nth(2, arg)), alCons(alCons(rawp, nth(3, arg)), srem)),
				efdecl,
				shad,
				env,
				state,
				subst,
				alCons(alCons(nth(1, arg), shad), rem),
				mask,
				evs,
			)
		} else if (pairp(arg) &&
			alTruthy(xaProperListP(arg)) &&
			symbolp(alHead(arg)) &&
			alEqual(alStr(alHead(arg)), "progn") &&
			pairp(alTail(arg))) {
			pgr := xaGtypLamEffPushProgn(alTail(arg), shad, rem)
			return xaGtypLamEffPolyWork(
				alCons(alCons(rawp, alHead(pgr)), srem),
				efdecl,
				shad,
				env,
				state,
				subst,
				alTail(pgr),
				mask,
				evs,
			)
		} else if (!(pairp(rawp) && alTruthy(xaProperListP(rawp)) && symbolp(alHead(rawp)))) {
			return nil
		} else {
			hs0 := stringDowncase(alStr(alHead(rawp)))
			hs := func() any { if ((alLen(hs0) > 1) && alEqual(alAt(hs0, 0), 33)) { return alSub(hs0, 1, alLen(hs0)) }; return hs0 }()
			as := alTail(rawp)
			lhit := func() any { if (symbolp(arg) && (!(arg == nil)) && (xaSbHasP(alStr(arg), shad) == nil)) { return xaAvlGet(alStr(arg), alHead(env)) }; return nil }()
			if (alEqual(hs, "fn") && alEqual(xaListLen(as), 3) && alTruthy(xaProperListP(nth(0, as)))) {
				if alTruthy(xaGtypRawtHasEvarP(alCons(nth(1, as), nth(0, as)), efdecl)) {
					if (lhit == nil) {
						return nil
					} else {
						tr := xaGtypLamEffTyFold([]any{alCons(rawp, alTail(lhit))}, efdecl, subst, mask, evs)
						if (tr == nil) {
							return nil
						} else {
							return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, rem, alHead(tr), alTail(tr))
						}
					}
				} else {
					r := xaGtypLamEffHoArg(arg, shad, env, state, subst, rem, mask, evs)
					if (r == nil) {
						return nil
					} else {
						return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, nth(0, r), nth(1, r), nth(2, r))
					}
				}
			} else if (alEqual(hs, "?") && alEqual(xaListLen(as), 1)) {
				if ((arg == nil) || alEqual(arg, []any{alSym("quote"), nil})) {
					return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, rem, mask, evs)
				} else if (!(lhit == nil)) {
					tr := xaGtypLamEffTyFold([]any{alCons(rawp, alTail(lhit))}, efdecl, subst, mask, evs)
					if (tr == nil) {
						return nil
					} else {
						return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, rem, alHead(tr), alTail(tr))
					}
				} else {
					return xaGtypLamEffPolyWork(
						alCons(alCons(alHead(as), arg), srem),
						efdecl,
						shad,
						env,
						state,
						subst,
						rem,
						mask,
						evs,
					)
				}
			} else if (alEqual(hs, "list") && alEqual(xaListLen(as), 1)) {
				if ((arg == nil) || alEqual(arg, []any{alSym("quote"), nil})) {
					return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, rem, mask, evs)
				} else if (!(lhit == nil)) {
					tr := xaGtypLamEffTyFold([]any{alCons(rawp, alTail(lhit))}, efdecl, subst, mask, evs)
					if (tr == nil) {
						return nil
					} else {
						return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, rem, alHead(tr), alTail(tr))
					}
				} else if (pairp(arg) && alTruthy(xaProperListP(arg)) && symbolp(alHead(arg))) {
					ahn := alStr(alHead(arg))
					abn := xaBiName(ahn)
					if (alTruthy(xaSbHasP(ahn, shad)) ||
						alTruthy(xaSbHasP(ahn, alVecRef(state, 1))) ||
						(!(xaAvlGet(ahn, alHead(env)) == nil)) ||
						alTruthy(xaExternCP(ahn, alVecRef(state, 3)))) {
						return nil
					} else if alEqual(abn, "list") {
						return xaGtypLamEffPolyWork(
							xaGtypLamEffPushOneToAll(alHead(as), alTail(arg), srem),
							efdecl,
							shad,
							env,
							state,
							subst,
							rem,
							mask,
							evs,
						)
					} else if (alEqual(abn, "cons") && alEqual(xaListLen(alTail(arg)), 2)) {
						return xaGtypLamEffPolyWork(
							alCons(alCons(alHead(as), nth(1, arg)), alCons(alCons(rawp, nth(2, arg)), srem)),
							efdecl,
							shad,
							env,
							state,
							subst,
							rem,
							mask,
							evs,
						)
					} else {
						return nil
					}
				} else {
					return nil
				}
			} else if (alEqual(hs, "vec") && alEqual(xaListLen(as), 1)) {
				if (!(lhit == nil)) {
					tr := xaGtypLamEffTyFold([]any{alCons(rawp, alTail(lhit))}, efdecl, subst, mask, evs)
					if (tr == nil) {
						return nil
					} else {
						return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, rem, alHead(tr), alTail(tr))
					}
				} else if (pairp(arg) && alTruthy(xaProperListP(arg)) && symbolp(alHead(arg))) {
					ahn := alStr(alHead(arg))
					abn := xaBiName(ahn)
					if ((xaSbHasP(ahn, shad) == nil) &&
						(xaSbHasP(ahn, alVecRef(state, 1)) == nil) &&
						(xaAvlGet(ahn, alHead(env)) == nil) &&
						(xaExternCP(ahn, alVecRef(state, 3)) == nil) &&
						alEqual(abn, "vec")) {
						return xaGtypLamEffPolyWork(
							xaGtypLamEffPushOneToAll(alHead(as), alTail(arg), srem),
							efdecl,
							shad,
							env,
							state,
							subst,
							rem,
							mask,
							evs,
						)
					} else {
						return nil
					}
				} else {
					return nil
				}
			} else if (alEqual(hs, "pair") && alEqual(xaListLen(as), 2)) {
				if (!(lhit == nil)) {
					tr := xaGtypLamEffTyFold([]any{alCons(rawp, alTail(lhit))}, efdecl, subst, mask, evs)
					if (tr == nil) {
						return nil
					} else {
						return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, rem, alHead(tr), alTail(tr))
					}
				} else if (pairp(arg) &&
					alTruthy(xaProperListP(arg)) &&
					symbolp(alHead(arg)) &&
					alEqual(xaListLen(alTail(arg)), 2)) {
					ahn := alStr(alHead(arg))
					abn := xaBiName(ahn)
					if ((xaSbHasP(ahn, shad) == nil) &&
						(xaSbHasP(ahn, alVecRef(state, 1)) == nil) &&
						(xaAvlGet(ahn, alHead(env)) == nil) &&
						(xaExternCP(ahn, alVecRef(state, 3)) == nil) &&
						alEqual(abn, "cons")) {
						return xaGtypLamEffPolyWork(
							alCons(alCons(nth(0, as), nth(1, arg)), alCons(alCons(nth(1, as), nth(2, arg)), srem)),
							efdecl,
							shad,
							env,
							state,
							subst,
							rem,
							mask,
							evs,
						)
					} else {
						return nil
					}
				} else {
					return nil
				}
			} else if alEqual(hs, "tuple") {
				if (!(lhit == nil)) {
					tr := xaGtypLamEffTyFold([]any{alCons(rawp, alTail(lhit))}, efdecl, subst, mask, evs)
					if (tr == nil) {
						return nil
					} else {
						return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, rem, alHead(tr), alTail(tr))
					}
				} else if (pairp(arg) &&
					alTruthy(xaProperListP(arg)) &&
					symbolp(alHead(arg)) &&
					alEqual(xaListLen(alTail(arg)), xaListLen(as))) {
					ahn := alStr(alHead(arg))
					abn := xaBiName(ahn)
					if ((xaSbHasP(ahn, shad) == nil) &&
						(xaSbHasP(ahn, alVecRef(state, 1)) == nil) &&
						(xaAvlGet(ahn, alHead(env)) == nil) &&
						(xaExternCP(ahn, alVecRef(state, 3)) == nil) &&
						alEqual(abn, "vec")) {
						return xaGtypLamEffPolyWork(
							xaGtypPushTypePairs(as, alTail(arg), srem),
							efdecl,
							shad,
							env,
							state,
							subst,
							rem,
							mask,
							evs,
						)
					} else {
						return nil
					}
				} else {
					return nil
				}
			} else {
				if (lhit == nil) {
					return nil
				} else {
					tr := xaGtypLamEffTyFold([]any{alCons(rawp, alTail(lhit))}, efdecl, subst, mask, evs)
					if (tr == nil) {
						return nil
					} else {
						return xaGtypLamEffPolyWork(srem, efdecl, shad, env, state, subst, rem, alHead(tr), alTail(tr))
					}
				}
			}
		}
	}
}

// Analyzes positional call arguments to an effect-polymorphic callee inside `xa-gtyp-lam-eff-loop`, folding top-level
// and nested (`?`, `list`, `vec`, `pair`, `tuple`, etc.) effect-variable args into `(mask, evs)` or returning `nil`.
func xaGtypLamEffPolyArgs(args any, rawps any, efdecl any, shad any, env any, state any, subst any, rem any, mask any, evs any) any {
	return xaGtypLamEffPolyWork(
		xaGtypPushTypePairs(rawps, args, nil),
		efdecl,
		shad,
		env,
		state,
		subst,
		rem,
		mask,
		evs,
	)
}

// Scans every thunk inside `(__xa_par_vec ...)` for `xa-gtyp-lam-eff-loop`, returning `nil` if any thunk is dynamic.
func xaGtypLamEffParVec(elems any, shad any, env any, state any, subst any, rem any, mask any, evs any) any {
	if (elems == nil) {
		return []any{rem, mask, evs}
	} else {
		r := xaGtypLamEffHoArg(alHead(elems), shad, env, state, subst, rem, mask, evs)
		if (r == nil) {
			return nil
		} else {
			return xaGtypLamEffParVec(alTail(elems), shad, env, state, subst, nth(0, r), nth(1, r), nth(2, r))
		}
	}
}

// Explicit-stack fast scanner computing `("eff" mask evars)` of a lambda body under `env` and `state` (`nil` if dynamic/unknown).
func xaGtypLamEffLoop(stk any, env any, state any, subst any, mask any, evs any) any {
	if (stk == nil) {
		return []any{"eff", mask, evs}
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		expr := alHead(it)
		shad := alTail(it)
		if (pairp(expr) == nil) {
			return xaGtypLamEffLoop(rem, env, state, subst, mask, evs)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return nil
			} else {
				hn := alStr(hd)
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaGtypLamEffLoop(rem, env, state, subst, mask, evs)
				} else if alEqual(hn, "let") {
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return xaGtypLamEffLoop(rem, env, state, subst, mask, evs)
					} else {
						bnds := alHead(args)
						s1 := xaFncapPushLetRhss(bnds, shad, rem)
						nshad := xaSymSetAddList(xaO2LetBndNames(bnds, nil), shad)
						return xaGtypLamEffLoop(xaPushExprsWith(nshad, s1, alTail(args)), env, state, subst, mask, evs)
					}
				} else if alEqual(hn, "let*") {
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return xaGtypLamEffLoop(rem, env, state, subst, mask, evs)
					} else {
						lr := xaFncapPushLetstar(alHead(args), shad, rem)
						return xaGtypLamEffLoop(
							xaPushExprsWith(alHead(lr), alTail(lr), alTail(args)),
							env,
							state,
							subst,
							mask,
							evs,
						)
					}
				} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil) || (pairp(alTail(alTail(args))) == nil)) {
						return xaGtypLamEffLoop(rem, env, state, subst, mask, evs)
					} else {
						nshad := xaSymSetAddList(xaPureParamNames(alHead(args), nil), shad)
						s1 := alCons(alCons(nth(1, args), shad), xaPushExprsWith(nshad, rem, alTail(alTail(args))))
						return xaGtypLamEffLoop(s1, env, state, subst, mask, evs)
					}
				} else if alEqual(hn, "lambda") {
					return xaGtypLamEffLoop(rem, env, state, subst, mask, evs)
				} else if alEqual(hn, "cond") {
					return xaGtypLamEffLoop(xaFncapPushCond(args, shad, rem), env, state, subst, mask, evs)
				} else if alEqual(hn, "case") {
					if (pairp(args) == nil) {
						return xaGtypLamEffLoop(rem, env, state, subst, mask, evs)
					} else {
						return xaGtypLamEffLoop(
							alCons(alCons(alHead(args), shad), xaFncapPushCase(alTail(args), shad, rem)),
							env,
							state,
							subst,
							mask,
							evs,
						)
					}
				} else if (alEqual(hn, "if") ||
					alEqual(hn, "and") ||
					alEqual(hn, "or") ||
					alEqual(hn, "progn") ||
					alEqual(hn, "values") ||
					alEqual(hn, "with-arena") ||
					alEqual(hn, "catch-return") ||
					alEqual(hn, "return-val") ||
					alEqual(hn, "__xa_while")) {
					return xaGtypLamEffLoop(xaPushExprsWith(shad, rem, args), env, state, subst, mask, evs)
				} else if (alEqual(hn, "__xa_uniq") || alEqual(hn, "__xa_setq")) {
					return xaGtypLamEffLoop(
						func() any { if pairp(alTail(args)) { return alCons(alCons(nth(1, args), shad), rem) }; return rem }(),
						env,
						state,
						subst,
						mask,
						evs,
					)
				} else if alTruthy(xaSbHasP(hn, shad)) {
					return nil
				} else if (!(xaAvlGet(hn, alHead(env)) == nil)) {
					vt := xaGtypDeref(xaGtypUnwrapPoly(alTail(xaAvlGet(hn, alHead(env)))), subst)
					if (pairp(vt) && alEqual(alHead(vt), "fn") && (!(xaGtypFnEff(vt) == nil))) {
						ve := xaGtypFnEff(vt)
						if alTruthy(xaGtypEvarsHasEuvP(nth(2, ve))) {
							return nil
						} else {
							return xaGtypLamEffLoop(
								xaPushExprsWith(shad, rem, args),
								env,
								state,
								subst,
								(mask | nth(1, ve)),
								xaFncapUnionCaps(nth(2, ve), evs),
							)
						}
					} else {
						return nil
					}
				} else if alTruthy(xaSbHasP(hn, alVecRef(state, 1))) {
					st0 := alVecRef(state, 3)
					fe := xaGtypFnCapEff(hn, st0)
					efdecl := xaSbGetVal(alCat(" ?fneffdecl:", hn), st0)
					if (fe == nil) {
						return nil
					} else if (efdecl == nil) {
						return xaGtypLamEffLoop(xaPushExprsWith(shad, rem, args), env, state, subst, (mask | nth(1, fe)), evs)
					} else {
						ghit := xaGtypRawSignature(hn, state)
						rawps := func() any { if (ghit == nil) { return nil }; return alHead(ghit) }()
						if ((ghit == nil) ||
							(!(xaListLen(args) == xaListLen(rawps))) ||
							(!(alTruthy(xaGtypRawpsCoverEfdeclP(efdecl, rawps))))) {
							return nil
						} else {
							pr := xaGtypLamEffPolyArgs(
								args,
								rawps,
								efdecl,
								shad,
								env,
								state,
								subst,
								rem,
								(mask | nth(1, fe)),
								evs,
							)
							if (pr == nil) {
								return nil
							} else {
								return xaGtypLamEffLoop(nth(0, pr), env, state, subst, nth(1, pr), nth(2, pr))
							}
						}
					}
				} else if alTruthy(xaExternCP(hn, alVecRef(state, 3))) {
					return xaGtypLamEffLoop(
						xaPushExprsWith(shad, rem, args),
						env,
						state,
						subst,
						(mask | xaCapOneMask("ffi")),
						evs,
					)
				} else {
					bn := xaBiName(hn)
					rc := xaOpCallRequiredCap(bn, args)
					hk := xaFncapHoKind(bn)
					if alEqual(hk, 3) {
						if (pairp(args) == nil) {
							return nil
						} else {
							sr0 := xaPushExprsWith(shad, rem, alTail(args))
							r0 := xaGtypLamEffHoArg(alHead(args), shad, env, state, subst, sr0, mask, evs)
							if (r0 == nil) {
								return nil
							} else {
								return xaGtypLamEffLoop(nth(0, r0), env, state, subst, nth(1, r0), nth(2, r0))
							}
						}
					} else if (!(hk == nil)) {
						hrc := xaFncapHoReq(hk)
						m0 := func() any { if (hrc == nil) { return mask }; return (mask | xaCapOneMask(hrc)) }()
						if alEqual(hk, 7) {
							if (pairp(args) &&
								(alTail(args) == nil) &&
								pairp(alHead(args)) &&
								symbolp(alHead(alHead(args))) &&
								alEqual(alStr(alHead(alHead(args))), "__xa_par_vec")) {
								pr := xaGtypLamEffParVec(alTail(alHead(args)), shad, env, state, subst, rem, m0, evs)
								if (pr == nil) {
									return nil
								} else {
									return xaGtypLamEffLoop(nth(0, pr), env, state, subst, nth(1, pr), nth(2, pr))
								}
							} else {
								return nil
							}
						} else if alEqual(hk, 5) {
							if (pairp(args) && pairp(alTail(args))) {
								sr0 := xaPushExprsWith(shad, rem, alTail(alTail(args)))
								r0 := xaGtypLamEffHoArg(alHead(args), shad, env, state, subst, sr0, m0, evs)
								if (r0 == nil) {
									return nil
								} else {
									r1 := xaGtypLamEffHoArg(nth(1, args), shad, env, state, subst, nth(0, r0), nth(1, r0), nth(2, r0))
									if (r1 == nil) {
										return nil
									} else {
										return xaGtypLamEffLoop(nth(0, r1), env, state, subst, nth(1, r1), nth(2, r1))
									}
								}
							} else {
								return nil
							}
						} else {
							if (pairp(args) == nil) {
								return nil
							} else {
								sr0 := xaPushExprsWith(shad, rem, alTail(args))
								r0 := xaGtypLamEffHoArg(alHead(args), shad, env, state, subst, sr0, m0, evs)
								if (r0 == nil) {
									return nil
								} else {
									return xaGtypLamEffLoop(nth(0, r0), env, state, subst, nth(1, r0), nth(2, r0))
								}
							}
						}
					} else if (!(rc == nil)) {
						return xaGtypLamEffLoop(
							xaPushExprsWith(shad, rem, args),
							env,
							state,
							subst,
							(mask | xaCapOneMask(rc)),
							evs,
						)
					} else {
						return xaGtypLamEffLoop(xaPushExprsWith(shad, rem, args), env, state, subst, mask, evs)
					}
				}
			}
		}
	}
}

// Computes the static capability effect `("eff" mask evars)` of a lambda body (or `nil` if it performs dynamic calls).
func xaGtypLamEffBody(body any, env any, state any, subst any) any {
	return xaGtypLamEffLoop(xaPushExprsWith(nil, nil, body), env, state, subst, 0, nil)
}

// Validates an inline surface type annotation inside a `lambda`/`bind`/`mv-let` against `st0`, function type params, and effect vars.
func xaGtypValidateBodyType(rawt any, state any) any {
	curfn := alVecRef(state, 0)
	st0 := alVecRef(state, 3)
	fntps := xaSbGetVal(alCat(" ?gfntp:", curfn), st0)
	tpset := func() any { if (fntps == nil) { return nil }; return xaStrListToAvl(fntps, nil) }()
	fneff := xaSbGetVal(alCat(" ?gfneff:", curfn), st0)
	effset := func() any { if (fneff == nil) { return nil }; return xaStrListToAvl(fneff, nil) }()
	_v1 := xaNormTypeValidateLoop([]any{alCons(rawt, nil)}, st0, true, tpset, true)
	return xaValidateFnTypeEffs([]any{rawt}, effset)
}

// `xa-gtyp-validate-body-type` for a `lambda` parameter or `bind`/`mv-let` binder, where `(values ...)` is never valid.
func xaGtypValidateBinderType(rawt any, state any) any {
	_vchk := xaChkNotValuesType(rawt)
	return xaGtypValidateBodyType(rawt, state)
}

// Allocates parameter bindings for a `(lambda rawps ...)`: typed params use their declared types,
// while untyped params allocate fresh UVs (or raise under `--strict-types` when `check-strict` is set).
func xaGtypAllocLamParams(rawps any, env any, gid any, acc any, state any, checkStrict any) any {
	if (rawps == nil) {
		return []any{env, reverse(acc), gid}
	} else {
		p := alHead(rawps)
		st0 := alVecRef(state, 3)
		strictP := alAnd(
			checkStrict,
			func() any {
				return ((!(st0 == nil)) && (!(xaSbGetVal(" ?strict_tc", st0) == nil)))
			},
		)
		if alTruthy(xaRestMarkerP(p)) {
			_rok := xaChkRestTailType(alTail(rawps))
			rp := func() any { if pairp(alTail(rawps)) { return alHead(alTail(rawps)) }; return nil }()
			if (rp == nil) {
				return []any{env, reverse(acc), gid}
			} else if pairp(rp) {
				return xaGtypAllocLamParams(alTail(rawps), env, gid, acc, state, checkStrict)
			} else {
				lt := []any{"g", "list", []any{nil}}
				return xaGtypAllocLamParams(
					alTail(alTail(rawps)),
					xaGtypEnvPut(alStr(rp), lt, env),
					gid,
					alCons(lt, acc),
					state,
					checkStrict,
				)
			}
		} else if pairp(p) {
			nm := alStr(alHead(p))
			rawt := nth(1, p)
			_v := xaGtypValidateBinderType(rawt, state)
			pt := xaGtypRawEval(rawt, alVecRef(state, 7), st0, nil)
			return xaGtypAllocLamParams(
				alTail(rawps),
				xaGtypEnvPut(nm, pt, env),
				gid,
				alCons(pt, acc),
				state,
				checkStrict,
			)
		} else {
			nm := alStr(p)
			if alTruthy(strictP) {
				panic(alCat("Strict type error in ", alCat(alVecRef(state, 0), alCat(": untyped lambda parameter ", nm))))
			} else {
				uv := []any{"uv", gid}
				return xaGtypAllocLamParams(
					alTail(rawps),
					xaGtypEnvPut(nm, uv, env),
					(gid + 1),
					alCons(uv, acc),
					state,
					checkStrict,
				)
			}
		}
	}
}

// Binds `lambda` parameters against expected `(fn (fps...) ...)` parameter types, checking explicit annotations
// contravariantly (`expected <: declared`) and enforcing `--strict-types` when expected param is `any`.
func xaGtypBindLamExpected(rawps any, fps any, env any, state any, dyn any) any {
	if ((rawps == nil) || (fps == nil)) {
		return alCons(env, dyn)
	} else {
		p := alHead(rawps)
		fp := alHead(fps)
		st0 := alVecRef(state, 3)
		strictP := ((!(st0 == nil)) && (!(xaSbGetVal(" ?strict_tc", st0) == nil)))
		if alTruthy(xaRestMarkerP(p)) {
			return xaGtypBindLamExpected(alTail(rawps), fps, env, state, dyn)
		} else if pairp(p) {
			nm := alStr(alHead(p))
			rawt := nth(1, p)
			_v := xaGtypValidateBinderType(rawt, state)
			pt := xaGtypRawEval(rawt, alVecRef(state, 7), st0, nil)
			ur := xaGtypUnifyOne(fp, pt, dyn)
			if alTruthy(alHead(ur)) {
				return xaGtypBindLamExpected(alTail(rawps), alTail(fps), xaGtypEnvPut(nm, pt, env), state, alTail(ur))
			} else {
				panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": lambda parameter ", alCat(nm, alCat(" declared ", alCat(xaGtypFmtEval(pt, alHead(dyn), nil), alCat(" incompatible with expected ", xaGtypFmtEval(fp, alHead(dyn), nil)))))))))
			}
		} else {
			nm := alStr(p)
			dfp := xaGtypDeref(fp, alHead(dyn))
			if (alTruthy(strictP) && (dfp == nil)) {
				panic(alCat("Strict type error in ", alCat(alVecRef(state, 0), alCat(": untyped lambda parameter ", nm))))
			} else {
				return xaGtypBindLamExpected(alTail(rawps), alTail(fps), xaGtypEnvPut(nm, fp, env), state, dyn)
			}
		}
	}
}

// Binds `mv-let`/`bind` variables slot-by-slot against `ts` (`nil` pads extra untyped slots), validating explicit
// annotations and unifying each annotated slot against its produced type.
func xaGtypBindMvletSlots(vars any, ts any, env any, state any, dyn any) any {
	if (vars == nil) {
		return alCons(env, dyn)
	} else {
		v := alHead(vars)
		nm := alStr(xaChkBinderName(v))
		st := func() any { if pairp(ts) { return alHead(ts) }; return "nil" }()
		rts := func() any { if pairp(ts) { return alTail(ts) }; return nil }()
		st0 := alVecRef(state, 3)
		if pairp(v) {
			rawt := nth(1, v)
			_v := xaGtypValidateBinderType(rawt, state)
			declt := xaGtypRawEval(rawt, alVecRef(state, 7), st0, nil)
			if ((declt == nil) || alEqual(st, "__err__")) {
				return xaGtypBindMvletSlots(alTail(vars), rts, xaGtypEnvPut(nm, declt, env), state, dyn)
			} else {
				dst := xaGtypDeref(st, alHead(dyn))
				_sa := func() any { if (alTruthy(alVecRef(state, 10)) && (dst == nil) && (xaGtypEaP(declt) == nil)) { return func() any { panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": bind variable ", alCat(nm, alCat(" expected ", alCat(xaGtypFmtEval(declt, alHead(dyn), nil), ", got any"))))))) }() }; return true }()
				_pe := xaGtypStrictPidChkErasure(alCat("bind ", nm), []any{st}, []any{declt}, state, dyn)
				_bc := xaGtrecChkBinderCast(st, declt, alHead(dyn), "bind binder")
				_nt := xaNtGchkRefined(st, declt, state, dyn)
				ur := xaGtypUnifyOne(st, declt, dyn)
				if alTruthy(alHead(ur)) {
					dyn1 := alTail(ur)
					return xaGtypBindMvletSlots(
						alTail(vars),
						rts,
						xaGtypEnvPut(nm, xaGtypResolveEval(declt, alHead(dyn1), nil), env),
						state,
						dyn1,
					)
				} else {
					panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": bind variable ", alCat(nm, alCat(" expected ", alCat(xaGtypFmtEval(declt, alHead(dyn), nil), alCat(", got ", xaGtypFmtEval(st, alHead(dyn), nil)))))))))
				}
			}
		} else {
			return xaGtypBindMvletSlots(
				alTail(vars),
				rts,
				xaGtypEnvPut(
					nm,
					func() any { if alEqual(st, "__err__") { return nil }; return xaGtypResolveEval(st, alHead(dyn), nil) }(),
					env,
				),
				state,
				dyn,
			)
		}
	}
}

// Binds `mv-let`/`bind` variables when the producer type `prod` is unknown (`any`/`"__err__"`/`"uv"`), validating
// any explicit annotations and binding unannotated variables to `nil`. Effects are erased at runtime, so a binder
// annotated with a definite effect claim (`(r (Router !pure))`) never accepts a producer of unknown type; under
// `--strict-types`, no typed binder accepts an `any` producer.
func xaGtypBindMvletAny(vars any, prod any, env any, state any, dyn any) any {
	if (vars == nil) {
		return alCons(env, dyn)
	} else {
		v := alHead(vars)
		nm := alStr(xaChkBinderName(v))
		st0 := alVecRef(state, 3)
		if pairp(v) {
			rawt := nth(1, v)
			_v := xaGtypValidateBinderType(rawt, state)
			declt := xaGtypRawEval(rawt, alVecRef(state, 7), st0, nil)
			_rc := func() any { if alEqual(prod, "__err__") { return true }; return xaGtrecChkBinderCast(nil, declt, alHead(dyn), "bind binder") }()
			_nt := func() any { if alEqual(prod, "__err__") { return true }; return xaNtGchkRefined(nil, declt, state, dyn) }()
			_c := func() any {
				if ((!(alEqual(prod, "__err__"))) &&
					(alTruthy(xaGtypEffCastBadP(declt, alHead(dyn))) ||
						(alTruthy(alVecRef(state, 10)) && (!(declt == nil)) && (xaGtypEaP(declt) == nil)))) {
					panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": bind/mv-let binder ", alCat(nm, alCat(" expected ", alCat(xaGtypFmtEval(declt, alHead(dyn), nil), ", got any")))))))
				} else {
					return true
				}
			}()
			return xaGtypBindMvletAny(alTail(vars), prod, xaGtypEnvPut(nm, declt, env), state, dyn)
		} else {
			return xaGtypBindMvletAny(
				alTail(vars),
				prod,
				xaGtypEnvPut(
					nm,
					func() any { if (alTruthy(alVecRef(state, 10)) && (prod == nil) && (xaGtypCurfnUntypedP(state) == nil)) { return "__unk__" }; return nil }(),
					env,
				),
				state,
				dyn,
			)
		}
	}
}

// Type-checks `mv-let`/`bind` binders against producer type `pt`, enforcing slot arity on typed `bind`, declared
// `-> (values ...)`, and `--strict-types` while keeping legacy untyped nil-padding semantics intact.
func xaGtypBindMvlet(vars any, pt any, env any, state any, dyn any) any {
	dpt := xaGtypDeref(pt, alHead(dyn))
	nvars := xaListLen(vars)
	hasAnn := xaPureTypedBinderP(vars)
	st0 := alVecRef(state, 3)
	strictP := ((!(st0 == nil)) && (!(xaSbGetVal(" ?strict_tc", st0) == nil)))
	if (pairp(dpt) && alEqual(alHead(dpt), "values")) {
		ts := nth(1, dpt)
		nts := xaListLen(ts)
		expl := (!(xaNthSafe(2, dpt) == nil))
		if ((!(alEqual(nvars, nts))) && (alTruthy(hasAnn) || alTruthy(strictP) || alTruthy(expl))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": bind/mv-let expected ", alCat(alStr(nvars), alCat(" values, got ", alStr(nts)))))))
		} else {
			return xaGtypBindMvletSlots(vars, ts, env, state, dyn)
		}
	} else if ((dpt == nil) || alEqual(dpt, "__err__") || (pairp(dpt) && alEqual(alHead(dpt), "uv"))) {
		if (alEqual(nvars, 1) && pairp(dpt) && alEqual(alHead(dpt), "uv") && pairp(alHead(vars))) {
			return xaGtypBindMvletSlots(vars, []any{dpt}, env, state, dyn)
		} else {
			return xaGtypBindMvletAny(vars, dpt, env, state, dyn)
		}
	} else if alEqual(nvars, 1) {
		return xaGtypBindMvletSlots(vars, []any{dpt}, env, state, dyn)
	} else if (alTruthy(hasAnn) || alTruthy(strictP)) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": bind/mv-let expected ", alCat(alStr(nvars), alCat(" values, got single value ", xaGtypFmtEval(dpt, alHead(dyn), nil)))))))
	} else {
		return xaGtypBindMvletSlots(vars, []any{dpt}, env, state, dyn)
	}
}

// Looks up a raw signature without constructing a prefixed string at each call or function reference.
func xaGtypRawSignature(nm any, state any) any {
	return xaSbGetVal(nm, alVecRef(state, 9))
}

// Infers a first-class function type `("fn" params ret [eff])` for a top-level function or builtin reference.
func xaGtypFnRefType(nm any, state any, dyn any) any {
	funs := alVecRef(state, 1)
	ft2 := alVecRef(state, 2)
	st0 := alVecRef(state, 3)
	grtbl := alVecRef(state, 5)
	frec := xaSbGetVal(nm, funs)
	ghit := xaGtypRawSignature(nm, state)
	fhit := xaSbGetVal(nm, ft2)
	grhit0 := xaSbGetVal(nm, grtbl)
	grw := xaGtypWidenedP(grhit0)
	grhit := func() any { if alTruthy(grw) { return nil }; return grhit0 }()
	feff := xaGtypFnCapEff(nm, st0)
	if ((!(ghit == nil)) && (!alTruthy(xaGtypRawsigUntypedP(ghit)))) {
		rawps := alHead(ghit)
		rawret := alTail(ghit)
		fntps := xaSbGetVal(alCat(" ?gfntp:", nm), st0)
		fneff := xaSbGetVal(alCat(" ?gfneff:", nm), st0)
		fr0 := xaGtypFreshFromList(fntps, nil, alTail(dyn))
		alltp := xaSbGetVal(" ?all_tparams", st0)
		fr := xaGtypFreshTmapLoop([]any{rawps, rawret}, alltp, alHead(fr0), alTail(fr0), st0)
		tmap1 := alHead(fr)
		gid1 := alTail(fr)
		subst1 := xaVluNoteTmapNames(
			tmap1,
			alHead(xaGtypEffTpNoteRef(nm, xaGtypTmapNames(tmap1), tmap1, state, dyn)),
		)
		iptypes0 := xaGtypRawList(rawps, tmap1, st0, nil)
		iptypes := func() any { if (fneff == nil) { return iptypes0 }; return xaGtypInstEffPtypes(iptypes0, fneff, nil) }()
		feff1 := func() any { if (fneff == nil) { return feff }; return xaGtypEffSubstOne(feff, fneff, nil, alSym("erase"), nil) }()
		if (!(rawret == nil)) {
			iret0 := xaGtypRawEval(rawret, tmap1, st0, nil)
			iret := func() any { if (fneff == nil) { return iret0 }; return xaGtypRwEffEval(iret0, fneff, nil, alSym("erase"), nil) }()
			return alCons(xaGtypMkFn(iptypes, iret, feff1), alCons(subst1, gid1))
		} else if (!(grhit == nil)) {
			ufr := xaGtypFreshUvsEval(grhit, tmap1, nil, nil, gid1)
			iret := func() any { if (fneff == nil) { return nth(0, ufr) }; return xaGtypRwEffEval(nth(0, ufr), fneff, nil, alSym("erase"), nil) }()
			return alCons(xaGtypMkFn(iptypes, iret, feff1), alCons(subst1, nth(2, ufr)))
		} else if alTruthy(grw) {
			return alCons(xaGtypMkFn(iptypes, nil, feff1), alCons(subst1, gid1))
		} else {
			rbase := func() any { if (fhit == nil) { return nil }; return xaGtypNormBase(alTail(fhit)) }()
			iret := func() any { if alTruthy(xaTypStypesGenericP(rbase, st0)) { return nil }; return rbase }()
			return alCons(xaGtypMkFn(iptypes, iret, feff1), alCons(subst1, gid1))
		}
	} else if ((!(fhit == nil)) && (!alTruthy(xaGtypFhitUntypedP(fhit)))) {
		ptypes := xaGtypNormList(alHead(fhit), nil)
		if (!(grhit == nil)) {
			ufr := xaGtypFreshUvsEval(grhit, nil, nil, nil, alTail(dyn))
			return alCons(xaGtypMkFn(ptypes, nth(0, ufr), feff), alCons(alHead(dyn), nth(2, ufr)))
		} else if alTruthy(grw) {
			return alCons(xaGtypMkFn(ptypes, nil, feff), dyn)
		} else {
			rbase := xaGtypNormBase(alTail(fhit))
			iret := func() any { if alTruthy(xaTypStypesGenericP(rbase, st0)) { return nil }; return rbase }()
			return alCons(xaGtypMkFn(ptypes, iret, feff), dyn)
		}
	} else if (!(frec == nil)) {
		if ((!(grhit == nil)) && (!(alEqual(grhit, "fn")))) {
			ptypes := xaGtypMkNils(nth(1, frec), nil)
			ufr := xaGtypFreshUvsEval(grhit, nil, nil, nil, alTail(dyn))
			return alCons(xaGtypMkFn(ptypes, nth(0, ufr), feff), alCons(alHead(dyn), nth(2, ufr)))
		} else {
			return alCons(xaGtypMkFn(xaGtypMkNils(nth(1, frec), nil), nil, feff), dyn)
		}
	} else {
		bi := xaBiName(nm)
		binfo := xaBuiltinInfo(bi)
		if (binfo == nil) {
			return alCons(nil, dyn)
		} else if (alTruthy(alVecRef(state, 10)) &&
			(alVecRef(state, 6) == nil) &&
			(alEqual(bi, "funcall") || alEqual(bi, "apply") || alEqual(bi, "spawn"))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": cannot use higher-order builtin ", alCat(bi, " as a first-class value under --strict-types")))))
		} else if (alHead(binfo) < 0) {
			return alCons("fn", dyn)
		} else {
			ar := alHead(binfo)
			ps := xaGtypBiArgTypes(bi, ar, 0, nil)
			rt := xaGtypBiRetType(bi, ar)
			rc := xaOpRequiredCap(bi)
			beff := func() any { if (!(xaFncapHoKind(bi) == nil)) { return nil }; return []any{"eff", func() any { if (rc == nil) { return 0 }; return xaCapOneMask(rc) }(), nil} }()
			return alCons(xaGtypMkFn(ps, rt, beff), dyn)
		}
	}
}

// Verifies that calling a function value with declared effect `feff` is permitted by the enclosing function's declared caps and effect vars.
func xaGtypChkCallEffAllowed(callee any, feff any, state any) any {
	curfn := alVecRef(state, 0)
	st0 := alVecRef(state, 3)
	if ((feff == nil) || (st0 == nil) || alEqual(curfn, "<top>") || alTruthy(alVecRef(state, 6))) {
		return true
	} else {
		globs := xaSbGetVal(" ?xfglobs", st0)
		dhit := func() any { if (globs == nil) { return nil }; return xaSbGet(alCat(" ?xd ", stringDowncase(curfn)), globs) }()
		if (dhit == nil) {
			return true
		} else {
			dmask := alTail(dhit)
			if (!(alEqual((dmask & 256), 0))) {
				return true
			} else {
				efdecl := xaSbGetVal(alCat(" ?fneffdecl:", curfn), st0)
				allowed := []any{"eff", dmask, efdecl}
				if alTruthy(xaGtypEffSubP(feff, allowed)) {
					return true
				} else {
					panic(alCat("Capability error in ", alCat(curfn, alCat(": calling ", alCat(callee, alCat(" requires effect ", alCat(xaGtypFmtEff(feff), alCat(" not declared on ", curfn))))))))
				}
			}
		}
	}
}

// Effect parameters of the function being checked. They are rigid inside its body, so a call through a callback
// typed with one is charged that very variable instead of instantiating it from the call's own arguments (which
// would let `(funcall (R2-h x) pure-router)` read `x`'s `!e` as `!pure`).
func xaGtypScopeEvars(state any) any {
	st0 := alVecRef(state, 3)
	if (st0 == nil) {
		return nil
	} else {
		return xaSbGetVal(alCat(" ?gfneff:", alVecRef(state, 0)), st0)
	}
}

// Checks a higher-order call (`funcall`, local fn variable, or direct expression call) against a callee type: exact
// arity for every `("fn" ...)` term, argument types (fitting list/vector literals as direct calls do via
// `xa-gtyp-lit-args`), effect bounds, and bidirectional checking of literal lambda arguments. An unknown or bare `fn`
// callee checks nothing, so an argument owing a negative effect obligation is refused (`xa-gtyp-chk-any-args`), and a
// `functionp`-refined type parameter whose instance owes one is not called at all (`xa-gtyp-tp-fn-neg-chk`).
func xaGtypCallFnType(callee any, ftype any, arg_vals any, args_orig any, env any, state any, dyn any) any {
	ft := xaGtypDeref(ftype, alHead(dyn))
	if ((ft == nil) || alEqual(ft, "fn") || alEqual(ft, "__err__")) {
		if (alTruthy(alVecRef(state, 10)) &&
			(!(alEqual(ft, "__err__"))) &&
			alTruthy(xaGtypAnyTypedPidP(arg_vals, alHead(dyn)))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": cannot pass typed (pid ...) argument to untyped callable ", alCat(callee, " under --strict-types")))))
		} else {
			_sl := xaGtypChkStrictLamArgs(args_orig, nil, state, dyn)
			return alCons(nil, func() any { if alEqual(ft, "__err__") { return dyn }; return xaGtypChkAnyArgs(callee, arg_vals, state, dyn) }())
		}
	} else if alEqual(xaGtypTpRefKind(ft), "fn") {
		if (alTruthy(alVecRef(state, 10)) && pairp(arg_vals)) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": cannot call functionp-refined type parameter ", alCat(callee, alCat(" of type ", alCat(xaGtypFmtEval(ft, alHead(dyn), nil), " with arguments under --strict-types")))))))
		} else {
			_ng := xaGtypTpFnNegChk(callee, ft, state, alHead(dyn))
			_sl := xaGtypChkStrictLamArgs(args_orig, nil, state, dyn)
			return alCons(func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypTpElem(ft, "#r") }; return nil }(), xaGtypChkAnyArgs(callee, arg_vals, state, dyn))
		}
	} else if (pairp(ft) && alEqual(alHead(ft), "fn")) {
		fps := nth(1, ft)
		fret := nth(2, ft)
		feff := xaGtypFnEff(ft)
		want := xaListLen(fps)
		got := xaListLen(arg_vals)
		if (!(alEqual(want, got))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": call to ", alCat(callee, alCat(" expects ", alCat(alStr(want), alCat(func() any { if alEqual(want, 1) { return " argument, got " }; return " arguments, got " }(), alStr(got)))))))))
		} else {
			evs := xaGtypEvarsMinus(
				func() any { if (feff == nil) { return nil }; return nth(2, feff) }(),
				xaGtypScopeEvars(state),
				nil,
			)
			hasEv := pairp(evs)
			fps1 := func() any { if alTruthy(hasEv) { return xaGtypInstEffPtypes(fps, evs, nil) }; return fps }()
			la := xaGtypLitArgs(args_orig, arg_vals, fps1, env, state, dyn, nil)
			dyn1 := xaGtypChkArgPairs(callee, alHead(la), fps1, state, alTail(la))
			_bs := xaGtypChkBotSinks(callee, alHead(la), fps1, state, dyn1)
			_pe := xaGtypStrictPidChkErasure(callee, alHead(la), fps1, state, dyn1)
			_sl := xaGtypChkStrictLamArgs(args_orig, fps1, state, dyn1)
			dyn2 := xaGtypRefineLambdaArgs(callee, args_orig, arg_vals, fps1, env, state, dyn1)
			emap := func() any { if alTruthy(hasEv) { return xaGtypBindEffWork(xaGtypPushEffPairs(fps, arg_vals, nil, nil), evs, alHead(dyn2), nil, nil) }; return nil }()
			feff2 := func() any { if (emap == nil) { return feff }; return xaGtypEffSubstOne(feff, evs, emap, alSym("subst"), nil) }()
			_efok := xaGtypChkCallEffAllowed(callee, feff2, state)
			fret2 := func() any { if (emap == nil) { return fret }; return xaGtypRwEffEval(fret, evs, emap, alSym("substt"), nil) }()
			return alCons(xaVluWidenCallRet(xaGtypResolveEval(fret2, alHead(dyn2), nil), alCons(fret2, fps1)), dyn2)
		}
	} else if (pairp(ft) && alEqual(alHead(ft), "uv")) {
		_sl := xaGtypChkStrictLamArgs(args_orig, nil, state, dyn)
		gid := alTail(dyn)
		ruv := []any{"uv", gid}
		dyn1 := alCons(alHead(dyn), (gid + 1))
		ur := xaGtypUnifyOne(ft, []any{"fn", arg_vals, ruv}, dyn1)
		if alTruthy(alHead(ur)) {
			return alCons(xaGtypResolveEval(ruv, alHead(alTail(ur)), nil), alTail(ur))
		} else {
			return alCons(nil, dyn1)
		}
	} else {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": cannot call non-function ", alCat(callee, alCat(" of type ", xaGtypFmtEval(ft, alHead(dyn), nil)))))))
	}
}

// Counts occurrences of an unbound unification variable `uid` across a worklist of type terms.
func xaGtypCountUv(uid any, stk any, subst any, cnt any) any {
	if (stk == nil) {
		return cnt
	} else {
		t0 := xaGtypDeref(alHead(stk), subst)
		rem := alTail(stk)
		if (pairp(t0) && alEqual(alHead(t0), "uv")) {
			return xaGtypCountUv(
				uid,
				rem,
				subst,
				func() any { if alEqual(nth(1, t0), uid) { return (cnt + 1) }; return cnt }(),
			)
		} else if (pairp(t0) && (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m"))) {
			s1 := xaRevPrepend(nth(2, t0), rem)
			lits := xaNthSafe(3, t0)
			s2 := func() any { if pairp(lits) { return xaRevPrepend(lits, s1) }; return s1 }()
			return xaGtypCountUv(uid, s2, subst, cnt)
		} else if (pairp(t0) && alEqual(alHead(t0), "h")) {
			lits := xaNthSafe(2, t0)
			return xaGtypCountUv(
				uid,
				func() any { if pairp(lits) { return xaRevPrepend(lits, rem) }; return rem }(),
				subst,
				cnt,
			)
		} else if (pairp(t0) && alEqual(alHead(t0), "values")) {
			return xaGtypCountUv(uid, xaRevPrepend(nth(1, t0), rem), subst, cnt)
		} else if alTruthy(xaGtypOrP(t0)) {
			return xaGtypCountUv(uid, xaRevPrepend(nth(1, t0), rem), subst, cnt)
		} else if (pairp(t0) && alEqual(alHead(t0), "?")) {
			return xaGtypCountUv(uid, alCons(nth(1, t0), rem), subst, cnt)
		} else if (pairp(t0) && alEqual(alHead(t0), "u")) {
			return xaGtypCountUv(uid, alCons(nth(1, t0), alCons(nth(2, t0), rem)), subst, cnt)
		} else if (pairp(t0) && alEqual(alHead(t0), "fn")) {
			return xaGtypCountUv(uid, alCons(nth(2, t0), xaRevPrepend(nth(1, t0), rem)), subst, cnt)
		} else if alTruthy(xaGtypVnP(t0)) {
			return xaGtypCountUv(uid, alCons(nth(2, t0), alCons(nth(3, t0), rem)), subst, cnt)
		} else if alTruthy(xaVlinP(t0)) {
			return xaGtypCountUv(uid, xaVluPushVars(nth(2, t0), rem), subst, cnt)
		} else {
			return xaGtypCountUv(uid, rem, subst, cnt)
		}
	}
}

// Widens unconstrained, disconnected lambda-parameter UVs (count == 1) to `nil` (`any`) for gradual interop.
func xaGtypCleanOrphanUvs(puvs any, rparams any, allterms any, subst any, acc any) any {
	if ((puvs == nil) || (rparams == nil)) {
		return reverse(acc)
	} else {
		ou := alHead(puvs)
		rp := alHead(rparams)
		if (pairp(ou) &&
			alEqual(alHead(ou), "uv") &&
			pairp(rp) &&
			alEqual(alHead(rp), "uv") &&
			alEqual(nth(1, ou), nth(1, rp)) &&
			alEqual(xaGtypCountUv(nth(1, ou), allterms, subst, 0), 1)) {
			return xaGtypCleanOrphanUvs(alTail(puvs), alTail(rparams), allterms, subst, alCons(nil, acc))
		} else {
			return xaGtypCleanOrphanUvs(alTail(puvs), alTail(rparams), allterms, subst, alCons(rp, acc))
		}
	}
}

// Checks whether a `(lambda ...)` expression has any unannotated parameter, returning the first such name or `nil`.
func xaGtypFirstUntypedParam(rawps any) any {
	if (rawps == nil) {
		return nil
	} else if alTruthy(xaRestMarkerP(alHead(rawps))) {
		return xaGtypFirstUntypedParam(alTail(rawps))
	} else if symbolp(alHead(rawps)) {
		return alStr(alHead(rawps))
	} else {
		return xaGtypFirstUntypedParam(alTail(rawps))
	}
}

// Finds the first unannotated parameter in `rawps` whose corresponding expected type in `fps` is `any` or an unbound UV.
func xaGtypFirstUnconcreteParam(rawps any, fps any, subst any) any {
	if (rawps == nil) {
		return nil
	} else if symbolp(alHead(rawps)) {
		ft := func() any { if pairp(fps) { return xaGtypDeref(alHead(fps), subst) }; return nil }()
		if ((ft == nil) || (pairp(ft) && alEqual(alHead(ft), "uv"))) {
			return alStr(alHead(rawps))
		} else {
			return xaGtypFirstUnconcreteParam(
				alTail(rawps),
				func() any { if pairp(fps) { return alTail(fps) }; return nil }(),
				subst,
			)
		}
	} else {
		return xaGtypFirstUnconcreteParam(
			alTail(rawps),
			func() any { if pairp(fps) { return alTail(fps) }; return nil }(),
			subst,
		)
	}
}

// Dereferences `t0` and strips one or more enclosing `("?" ...)` optional wrappers for bidirectional checking.
func xaGtypUnwrapOpt(t0 any, subst any) any {
	d := xaGtypDeref(t0, subst)
	if (pairp(d) && alEqual(alHead(d), "?")) {
		return xaGtypUnwrapOpt(nth(1, d), subst)
	} else {
		return d
	}
}

// Enforces under `--strict-types` that any inline `(lambda ...)` call argument without concrete `(fn (E ...) R)`
// expected parameter types cannot omit explicit parameter type annotations.
func xaGtypChkStrictLamArgs(args_orig any, exps any, state any, dyn any) any {
	if ((alVecRef(state, 10) == nil) || (args_orig == nil)) {
		return true
	} else {
		ao := alHead(args_orig)
		et := func() any { if pairp(exps) { return xaGtypUnwrapOpt(alHead(exps), alHead(dyn)) }; return nil }()
		rexp := func() any { if pairp(exps) { return alTail(exps) }; return nil }()
		if (pairp(ao) && symbolp(alHead(ao)) && alEqual(alStr(alHead(ao)), "lambda") && pairp(alTail(ao))) {
			rawps := nth(1, ao)
			bad := func() any { if (pairp(et) && alEqual(alHead(et), "fn") && alEqual(xaListLen(rawps), xaListLen(nth(1, et)))) { return xaGtypFirstUnconcreteParam(rawps, nth(1, et), alHead(dyn)) }; return xaGtypFirstUntypedParam(rawps) }()
			if (!(bad == nil)) {
				panic(alCat("Strict type error in ", alCat(alVecRef(state, 0), alCat(": untyped lambda parameter ", bad))))
			} else {
				return xaGtypChkStrictLamArgs(alTail(args_orig), rexp, state, dyn)
			}
		} else {
			return xaGtypChkStrictLamArgs(alTail(args_orig), rexp, state, dyn)
		}
	}
}

// Unconditionally re-checks literal `(lambda ...)` call arguments against resolved expected parameter and return types
// (supporting optional typed lambda params and `-> RetType`); also re-checks branch expressions with tail lambdas.
func xaGtypRefineLambdaArgs(hn any, args_orig any, arg_vals any, exps any, env any, state any, dyn any) any {
	if ((args_orig == nil) || (arg_vals == nil) || (exps == nil)) {
		return dyn
	} else {
		ao := alHead(args_orig)
		et := func() any { if pairp(ao) { return xaGtypUnwrapOpt(alHead(exps), alHead(dyn)) }; return nil }()
		if (pairp(et) &&
			alEqual(alHead(et), "fn") &&
			pairp(ao) &&
			symbolp(alHead(ao)) &&
			alEqual(alStr(alHead(ao)), "lambda") &&
			pairp(alTail(ao)) &&
			pairp(alTail(alTail(ao))) &&
			alEqual(xaListLen(nth(1, ao)), xaListLen(nth(1, et)))) {
			lh := xaParseLambdaHdr(alTail(ao))
			rawps := nth(0, lh)
			hasret := nth(2, lh)
			rawret := nth(3, lh)
			lbody := nth(4, lh)
			fps := xaGtypResolveList(nth(1, et), alHead(dyn), nil)
			fret := xaGtypDeref(nth(2, et), alHead(dyn))
			br := xaGtypBindLamExpected(rawps, fps, env, state, dyn)
			nenv := alHead(br)
			dyn0 := alTail(br)
			if alTruthy(hasret) {
				_rv := xaGtypValidateBodyType(rawret, state)
				declret := xaGtypRawEval(rawret, alVecRef(state, 7), alVecRef(state, 3), nil)
				dyn1 := xaGtypChkLoop(xaGtypChkPushSeq(lbody, nenv, declret, nil), state, dyn0)
				if (fret == nil) {
					return xaGtypRefineLambdaArgs(hn, alTail(args_orig), alTail(arg_vals), alTail(exps), env, state, dyn1)
				} else {
					dyn1b := func() any {
						if (alTruthy(alVecRef(state, 10)) &&
							alTruthy(xaGtypTypeHasBarePidP(fret, alHead(dyn1))) &&
							alTruthy(xaGtypTypeHasTypedPidP(declret, alHead(dyn1)))) {
							rb := xaGtypStrictPidRebindLoop([]any{alCons(declret, nth(2, et))}, dyn1, 0, nil)
							if alTruthy(alHead(rb)) {
								return alTail(rb)
							} else {
								return dyn1
							}
						} else {
							return dyn1
						}
					}()
					fretb := xaGtypDeref(nth(2, et), alHead(dyn1b))
					ur := xaGtypCompatOne(declret, fretb, dyn1b)
					if (alTruthy(alHead(ur)) &&
						((alVecRef(state, 10) == nil) ||
							(xaGtypStrictPidBareErasureLoop([]any{alCons(declret, fretb)}, alTail(ur), 0) == nil))) {
						return xaGtypRefineLambdaArgs(
							hn,
							alTail(args_orig),
							alTail(arg_vals),
							alTail(exps),
							env,
							state,
							alTail(ur),
						)
					} else {
						panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" expected return ", alCat(xaGtypFmtEval(fretb, alHead(dyn1b), nil), alCat(", got ", xaGtypFmtEval(declret, alHead(dyn1b), nil)))))))))
					}
				}
			} else if ((!(fret == nil)) && (!(pairp(fret) && alEqual(alHead(fret), "uv")))) {
				if (alTruthy(alVecRef(state, 10)) && alTruthy(xaGtypTypeHasBarePidP(fret, alHead(dyn0)))) {
					er := xaGtypEval(xaMacMkProgn(lbody), nenv, nil, state, dyn0)
					tr := alHead(er)
					dyn1 := alTail(er)
					if ((!(tr == nil)) &&
						(!(alEqual(tr, "__err__"))) &&
						alTruthy(xaGtypTypeHasTypedPidP(tr, alHead(dyn1)))) {
						rb := xaGtypStrictPidRebindLoop([]any{alCons(tr, nth(2, et))}, dyn1, 0, nil)
						if alTruthy(alHead(rb)) {
							dyn2 := alTail(rb)
							nfret := xaGtypDeref(nth(2, et), alHead(dyn2))
							dyn3 := xaGtypChkLoop(xaGtypChkPushSeq(lbody, nenv, nfret, nil), state, dyn2)
							return xaGtypRefineLambdaArgs(hn, alTail(args_orig), alTail(arg_vals), alTail(exps), env, state, dyn3)
						} else if alTruthy(xaGtypStrictPidBareErasureLoop([]any{alCons(tr, fret)}, dyn1, 0)) {
							panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" expected return ", alCat(xaGtypFmtEval(fret, alHead(dyn1), nil), alCat(", got ", xaGtypFmtEval(tr, alHead(dyn1), nil)))))))))
						} else {
							dyn2 := xaGtypChkLoop(xaGtypChkPushSeq(lbody, nenv, fret, nil), state, dyn1)
							return xaGtypRefineLambdaArgs(hn, alTail(args_orig), alTail(arg_vals), alTail(exps), env, state, dyn2)
						}
					} else {
						dyn2 := xaGtypChkLoop(xaGtypChkPushSeq(lbody, nenv, fret, nil), state, dyn1)
						return xaGtypRefineLambdaArgs(hn, alTail(args_orig), alTail(arg_vals), alTail(exps), env, state, dyn2)
					}
				} else {
					dyn1 := xaGtypChkLoop(xaGtypChkPushSeq(lbody, nenv, fret, nil), state, dyn0)
					return xaGtypRefineLambdaArgs(hn, alTail(args_orig), alTail(arg_vals), alTail(exps), env, state, dyn1)
				}
			} else {
				er := xaGtypEval(xaMacMkProgn(lbody), nenv, nil, state, dyn0)
				tr := alHead(er)
				dyn1 := alTail(er)
				if ((tr == nil) || alEqual(tr, "__err__") || (fret == nil)) {
					return xaGtypRefineLambdaArgs(
						hn,
						alTail(args_orig),
						alTail(arg_vals),
						alTail(exps),
						env,
						state,
						func() any { if ((tr == nil) && (!(fret == nil))) { return alCons(xaGtypAbsorbUnkDeep(fret, alHead(dyn1)), alTail(dyn1)) }; return dyn1 }(),
					)
				} else {
					ur := xaGtypCompatOne(tr, fret, dyn1)
					if alTruthy(alHead(ur)) {
						return xaGtypRefineLambdaArgs(
							hn,
							alTail(args_orig),
							alTail(arg_vals),
							alTail(exps),
							env,
							state,
							alTail(ur),
						)
					} else {
						panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" expected return ", alCat(xaGtypFmtEval(fret, alHead(dyn1), nil), alCat(", got ", xaGtypFmtEval(tr, alHead(dyn1), nil)))))))))
					}
				}
			}
		} else if (pairp(et) &&
			alEqual(alHead(et), "fn") &&
			pairp(ao) &&
			alTruthy(xaGtypTailLambdaP([]any{ao})) &&
			alTruthy(xaGtypFnHasConcreteP(et, alHead(dyn)))) {
			dyn1 := xaGtypChkLoop([]any{[]any{ao, env, xaGtypResolveEval(et, alHead(dyn), nil)}}, state, dyn)
			return xaGtypRefineLambdaArgs(hn, alTail(args_orig), alTail(arg_vals), alTail(exps), env, state, dyn1)
		} else {
			return xaGtypRefineLambdaArgs(hn, alTail(args_orig), alTail(arg_vals), alTail(exps), env, state, dyn)
		}
	}
}

// Rejects a parallel worker (a `pmap`/`pmap-vec`/`pfold` callable, a `par-let` thunk or a `future` body) whose type
// `wt` carries a definite effect other than `!pure`. Workers run on other threads with no capability at all, so an
// effect a worker body performs, such as the instantiated `!io` of `(dispatch r x)` on an `(Router !io)`, is an
// error rather than a charge on the enclosing function. An unknown effect is left to the capability pass.
func xaGtypChkWorkerPure(hn any, wt any, state any, dyn any) any {
	ft := xaGtypDeref(wt, alHead(dyn))
	if (pairp(ft) && alEqual(alHead(ft), "fn")) {
		return xaGtypChkWorkerEff(hn, xaGtypFnEff(ft), state)
	} else if alTruthy(xaGtypOrP(ft)) {
		return xaGtypChkWorkersPure(hn, nth(1, ft), state, dyn)
	} else {
		return true
	}
}

// `xa-gtyp-chk-worker-pure` for a worker whose static effect `ef` is already known (`nil` when unknown).
func xaGtypChkWorkerEff(hn any, ef any, state any) any {
	if (pairp(ef) &&
		alEqual(alHead(ef), "eff") &&
		((!(alEqual(nth(1, ef), 0))) || (!(nth(2, ef) == nil)))) {
		panic(alCat("Capability error in ", alCat(alVecRef(state, 0), alCat(": parallel worker of ", alCat(hn, alCat(" must be pure, got effect ", xaGtypFmtEff(ef)))))))
	} else {
		return true
	}
}

// Applies `xa-gtyp-chk-worker-pure` to every worker type in `wts`.
func xaGtypChkWorkersPure(hn any, wts any, state any, dyn any) any {
	if (wts == nil) {
		return true
	} else {
		_w := xaGtypChkWorkerPure(hn, alHead(wts), state, dyn)
		return xaGtypChkWorkersPure(hn, alTail(wts), state, dyn)
	}
}

// `(list T)` when `(apply vec lst)` spreads a list `lst` of element type `T` into the unshadowed `vec` builtin, else
// nil. The vector holds exactly the list's elements, so it is typed `(vec T)` rather than `any`, which a binding
// such as `((entries (vec (Route v w !e))) (apply vec routes))` could not accept for its definite effect claim.
func xaGtypApplyVecElem(args_orig any, arg_vals any, env any, state any, subst any) any {
	if (pairp(args_orig) &&
		symbolp(alHead(args_orig)) &&
		alEqual(xaBiName(alStr(alHead(args_orig))), "vec") &&
		alTruthy(xaGtypBuiltinHeadP(alStr(alHead(args_orig)), env, state))) {
		lt := xaGtypDeref(nth(1, arg_vals), subst)
		if (pairp(lt) &&
			alEqual(alHead(lt), "g") &&
			alEqual(nth(1, lt), "list") &&
			alEqual(xaListLen(nth(2, lt)), 1)) {
			return []any{xaGtypResolveEval(alHead(nth(2, lt)), subst, nil)}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Result type of `(get m k)`: `any`, as for every map lookup, except that a value type `vt` making a definite effect
// claim (`xa-gtyp-eff-claim-p`), owing one (`xa-gtyp-eff-claim-neg-p`), or under `--strict-types` carrying a typed
// `(pid M)`, nominal newtype, function type, or rigid type parameter (`xa-gtyp-strict-keep-val-p`) is kept.
func xaGtypGetClaimVal(vt any, subst any) any {
	r := xaGtypResolveEval(vt, subst, nil)
	if ((!(r == nil)) &&
		(alTruthy(xaGtypEffClaimP([]any{r}, subst, 0)) ||
			alTruthy(xaGtypEffClaimNegP(r, subst)) ||
			alTruthy(xaGtypStrictKeepValP(r, subst)))) {
		return r
	} else {
		return nil
	}
}

// At a direct call of `hn`, a verified pure higher-order function (`" ?xsafe <hn>"` from the capability pass: its
// dynamic calls of the parameters at those indices need no `!dyn`), refuses an argument there whose function type
// trusts a parameter making a definite effect claim (`xa-gtyp-eff-claim-p`), such as `(r (Router !pure))` or an
// unannotated lambda parameter inferred as one: `hn` calls it with values of unchecked type, so an `!io` router
// could run inside that "pure" function uncharged.
func xaGtypChkPureHoArgs(hn any, arg_vals any, state any, dyn any) any {
	st0 := alVecRef(state, 3)
	globs := func() any { if (st0 == nil) { return nil }; return xaSbGetVal(" ?xfglobs", st0) }()
	pidxs := func() any { if (globs == nil) { return nil }; return xaSbGetVal(alCat(" ?xsafe ", stringDowncase(hn)), globs) }()
	if (pidxs == nil) {
		return true
	} else {
		return xaGtypChkPureHoIdxs(hn, pidxs, arg_vals, state, dyn)
	}
}

// Worker of `xa-gtyp-chk-pure-ho-args` over the dynamically called parameter indices `pidxs`.
func xaGtypChkPureHoIdxs(hn any, pidxs any, arg_vals any, state any, dyn any) any {
	if (pidxs == nil) {
		return true
	} else {
		at := xaGtypDeref(xaNthSafe(alHead(pidxs), arg_vals), alHead(dyn))
		if (pairp(at) &&
			alEqual(alHead(at), "fn") &&
			alTruthy(xaGtypEffClaimP(nth(1, at), alHead(dyn), 0))) {
			panic(alCat("Capability error in ", alCat(hn, alCat(": dynamic closure call requires !dyn when module has escaping effectful closures (argument ", alCat(alStr((alHead(pidxs) + 1)), alCat(" passed in ", alCat(alVecRef(state, 0), alCat(" has type ", alCat(xaGtypFmtEval(at, alHead(dyn), nil), ", whose parameter types make effect claims the dynamic call cannot check)")))))))))
		} else {
			return xaGtypChkPureHoIdxs(hn, alTail(pidxs), arg_vals, state, dyn)
		}
	}
}

// Checks the arguments `avs` (source forms `aos`) of `(apply f a1 ... an xs)`, or of `(spawn f xs)`, against `f`'s
// parameter types `ps` as a direct call would (`xa-gtyp-chk-apply-each-claim`): builtin `hn` hands them over
// unchecked (`apply` types its result from `ps` themselves), so a positional argument meets the parameter it fills, and
// every element the spread list `xs` may hold meets each parameter it may fill (`xa-gtyp-chk-apply-rest-claims`).
// Returns the updated `dyn`.
func xaGtypChkApplyClaims(hn any, avs any, aos any, ps any, env any, state any, dyn any) any {
	if ((avs == nil) || (ps == nil)) {
		return dyn
	} else if (alTail(avs) == nil) {
		return xaGtypChkApplyRestClaims(
			hn,
			xaGtypDeref(alHead(avs), alHead(dyn)),
			func() any { if pairp(aos) { return alHead(aos) }; return nil }(),
			ps,
			env,
			state,
			dyn,
		)
	} else {
		return xaGtypChkApplyClaims(
			hn,
			alTail(avs),
			func() any { if pairp(aos) { return alTail(aos) }; return nil }(),
			alTail(ps),
			env,
			state,
			xaGtypChkClaimArg(hn, alHead(avs), alHead(ps), state, dyn),
		)
	}
}

// Checks one argument type `ta` (nil when unknown) that builtin `hn` passes to the parameter type `tk` it fills
// (`xa-gtyp-chk-apply-each-claim`).
func xaGtypChkClaimArg(hn any, ta any, tk any, state any, dyn any) any {
	return xaGtypChkApplyEachClaim(hn, []any{ta}, tk, state, dyn)
}

// `xa-gtyp-chk-apply-claims` for the spread list of type `lt` and source form `lo` against the parameters `ps` it
// fills: `nil` fills nothing, a literal `(list e1 ... en)` fills them in order (each element typed on its own), a
// `(pair A B)` fills one with `A` and the rest from `B`, a `(list E)` fills each with `E`, a heterogeneous list of
// recorded element types may put any of them anywhere, an element-less one owing obligations (slot 3) may put any of
// them or an unknown value anywhere, a union or `(? L)` may be any of its lists, and any other list holds elements of
// unknown type (a refined type parameter owing an obligation is refused there, `xa-gtyp-vecref-neg-chk`).
func xaGtypChkApplyRestClaims(hn any, lt any, lo any, ps any, env any, state any, dyn any) any {
	if ((ps == nil) || alEqual(lt, "nil") || alEqual(xaGtypTpRefKind(lt), "nil")) {
		return dyn
	} else if alTruthy(xaGtypOrP(lt)) {
		return xaGtypChkApplyRestOr(hn, nth(1, lt), ps, env, state, dyn)
	} else if (pairp(lt) && alEqual(alHead(lt), "?")) {
		return xaGtypChkApplyRestClaims(hn, xaGtypDeref(nth(1, lt), alHead(dyn)), nil, ps, env, state, dyn)
	} else if (pairp(lo) &&
		symbolp(alHead(lo)) &&
		alEqual(xaBiName(alStr(alHead(lo))), "list") &&
		alTruthy(xaGtypBuiltinHeadP(alStr(alHead(lo)), env, state)) &&
		alTruthy(xaProperListP(lo))) {
		return xaGtypChkApplyLitClaims(hn, alTail(lo), ps, env, state, dyn)
	} else if (pairp(lt) && alEqual(alHead(lt), "tp")) {
		_n := func() any { if alTruthy(alVecRef(state, 10)) { return true }; return xaGtypVecrefNegChk(hn, lt, nil, state, alCons(nil, dyn)) }()
		return xaGtypChkApplySameClaims(
			hn,
			[]any{func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypTpElem(lt, "#e") }; return nil }()},
			ps,
			state,
			dyn,
		)
	} else if (pairp(lt) &&
		alEqual(alHead(lt), "g") &&
		alEqual(nth(1, lt), "pair") &&
		alEqual(xaListLen(nth(2, lt)), 2)) {
		dyn1 := xaGtypChkClaimArg(hn, nth(0, nth(2, lt)), alHead(ps), state, dyn)
		return xaGtypChkApplyRestClaims(
			hn,
			xaGtypDeref(nth(1, nth(2, lt)), alHead(dyn1)),
			nil,
			alTail(ps),
			env,
			state,
			dyn1,
		)
	} else if (pairp(lt) &&
		alEqual(alHead(lt), "g") &&
		alEqual(nth(1, lt), "list") &&
		alEqual(xaListLen(nth(2, lt)), 1)) {
		return xaGtypChkApplySameClaims(hn, []any{alHead(nth(2, lt))}, ps, state, dyn)
	} else if (pairp(lt) &&
		alEqual(alHead(lt), "h") &&
		alEqual(nth(1, lt), "list") &&
		pairp(xaNthSafe(2, lt))) {
		return xaGtypChkApplySameClaims(hn, nth(2, lt), ps, state, dyn)
	} else if (pairp(lt) && alEqual(alHead(lt), "h") && pairp(xaGtypHetObl(lt))) {
		return xaGtypChkApplySameClaims(hn, alCons(nil, xaGtypHetObl(lt)), ps, state, dyn)
	} else {
		return xaGtypChkApplySameClaims(hn, []any{nil}, ps, state, dyn)
	}
}

// `xa-gtyp-chk-apply-rest-claims` for each member type of a spread list union `ms`, any of which `hn` may spread.
func xaGtypChkApplyRestOr(hn any, ms any, ps any, env any, state any, dyn any) any {
	if (ms == nil) {
		return dyn
	} else {
		return xaGtypChkApplyRestOr(
			hn,
			alTail(ms),
			ps,
			env,
			state,
			xaGtypChkApplyRestClaims(hn, xaGtypDeref(alHead(ms), alHead(dyn)), nil, ps, env, state, dyn),
		)
	}
}

// Types each element form of a literal spread list in `env` and checks it against the parameter it fills.
func xaGtypChkApplyLitClaims(hn any, es any, ps any, env any, state any, dyn any) any {
	if ((es == nil) || (ps == nil)) {
		return dyn
	} else {
		er := xaGtypEval(alHead(es), env, nil, state, dyn)
		return xaGtypChkApplyLitClaims(
			hn,
			alTail(es),
			alTail(ps),
			env,
			state,
			xaGtypChkClaimArg(hn, alHead(er), alHead(ps), state, alTail(er)),
		)
	}
}

// Checks every possible spread-list element type in `ets` (nil when unknown) against every parameter in `ps`.
func xaGtypChkApplySameClaims(hn any, ets any, ps any, state any, dyn any) any {
	if (ps == nil) {
		return dyn
	} else {
		return xaGtypChkApplySameClaims(
			hn,
			ets,
			alTail(ps),
			state,
			xaGtypChkApplyEachClaim(hn, ets, alHead(ps), state, dyn),
		)
	}
}

// Checks the possible types `ets` (nil when unknown) of the value builtin `hn` passes to a parameter of type `tk`, as
// a direct call checks its argument. A parameter making a definite effect claim (`xa-gtyp-eff-claim-p`), or under
// `--strict-types` carrying a typed `(pid M)` protocol (`xa-gtyp-type-has-typed-pid-p`, including through generic
// struct/ADT fields) or a `fn` type (`xa-gtyp-type-has-fn-p`), is unified with each of them and raises the direct
// call's type error on a mismatch, and so is every one of them that owes a negative effect obligation
// (`xa-gtyp-eff-claim-neg-p`). Any other value is unified with the parameter in turn (`xa-gtyp-apply-soft-loop`),
// so its open variables, such as the `A` of `(def (id A) ((x A)) -> A x)`, are bound to the types they receive:
// `(apply id (list r))` then types as `r` does, never as an open variable a later use could claim as `(Router !pure)`.
func xaGtypChkApplyEachClaim(hn any, ets any, tk any, state any, dyn any) any {
	_bs := xaGtypChkApplySinks(hn, ets, tk, state, dyn)
	sp := alVecRef(state, 10)
	if (alTruthy(xaGtypEffClaimP([]any{tk}, alHead(dyn), 0)) ||
		alTruthy(xaGtypTypeHasNtP(tk, alVecRef(state, 3), alHead(dyn))) ||
		(alTruthy(sp) &&
			(alTruthy(xaGtypTypeHasTypedPidP(tk, alHead(dyn))) ||
				alTruthy(xaGtypTypeHasFnP(tk, alHead(dyn)))))) {
		return xaGtypChkApplyHardLoop(hn, ets, tk, state, dyn)
	} else {
		neg := xaGtypApplyNegEts(ets, alHead(dyn), true, nil)
		dyn1 := func() any { if (neg == nil) { return dyn }; return xaGtypChkApplyHardLoop(hn, neg, tk, state, dyn) }()
		rest := func() any { if (neg == nil) { return ets }; return xaGtypApplyNegEts(ets, alHead(dyn), nil, nil) }()
		return xaGtypApplySoftLoop(rest, tk, dyn1, dyn1, sp)
	}
}

// The members of `ets` that owe a negative effect obligation (`want` t) or that owe none (`want` nil), in order.
func xaGtypApplyNegEts(ets any, subst any, want any, acc any) any {
	if (ets == nil) {
		return reverse(acc)
	} else {
		return xaGtypApplyNegEts(
			alTail(ets),
			subst,
			want,
			func() any { if alEq((!(alTruthy(xaGtypEffClaimNegP(alHead(ets), subst)))), (!alTruthy(want))) { return alCons(alHead(ets), acc) }; return acc }(),
		)
	}
}

// Rejects a value of `ets` that builtin `hn` would pass into a bottom slot of the parameter type `tk`
// (`xa-gtyp-chk-bot-sinks`); returns nil when none does.
func xaGtypChkApplySinks(hn any, ets any, tk any, state any, dyn any) any {
	if (ets == nil) {
		return nil
	} else {
		_bs := xaGtypChkBotSinks(hn, []any{alHead(ets)}, []any{tk}, state, dyn)
		return xaGtypChkApplySinks(hn, alTail(ets), tk, state, dyn)
	}
}

// Worker of `xa-gtyp-chk-apply-each-claim` for a claiming, newtype, strict typed-pid, or strict function parameter `tk`.
func xaGtypChkApplyHardLoop(hn any, ets any, tk any, state any, dyn any) any {
	if (ets == nil) {
		return dyn
	} else {
		ta := alHead(ets)
		if ((ta == nil) &&
			alTruthy(alVecRef(state, 10)) &&
			(alTruthy(xaGtypTypeHasTypedPidP(tk, alHead(dyn))) ||
				alTruthy(xaGtypTypeHasFnP(tk, alHead(dyn))) ||
				alTruthy(xaGtypTypeHasNtP(tk, alVecRef(state, 3), alHead(dyn))))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" expected ", alCat(xaGtypFmtEval(tk, alHead(dyn), nil), ", got any")))))))
		} else {
			return xaGtypChkApplyHardLoop(
				hn,
				alTail(ets),
				tk,
				state,
				xaGtypChkArgPairs(hn, []any{ta}, []any{tk}, state, dyn),
			)
		}
	}
}

// Worker of `xa-gtyp-chk-apply-each-claim` for a non-claiming parameter type `tk`: unifies it with each of `ets` in
// turn. Under `--strict-types`, an unknown (`nil`) or mismatching argument drops bindings made since `dyn0` and binds
// open variables of `tk` to fresh unforgeable opaque rigid types (`xa-gtyp-absorb-opaque-deep`) so `apply` never erases
// a generic or heterogeneous argument's protocol to `any`; in gradual mode, open variables absorb gradual `any`.
func xaGtypApplySoftLoop(ets any, tk any, dyn0 any, dyn any, strictP any) any {
	if (ets == nil) {
		return dyn
	} else if (alTruthy(strictP) && (alHead(ets) == nil)) {
		return xaGtypAbsorbOpaqueDeep(tk, alCons(alHead(dyn0), alTail(dyn)))
	} else {
		ur := xaGtypCompatOne(alHead(ets), tk, dyn)
		if alTruthy(alHead(ur)) {
			return xaGtypApplySoftLoop(alTail(ets), tk, dyn0, alTail(ur), strictP)
		} else if alTruthy(strictP) {
			return xaGtypAbsorbOpaqueDeep(tk, alCons(alHead(dyn0), alTail(dyn)))
		} else {
			return alCons(xaGtypAbsorbUnkDeep(tk, alHead(dyn0)), alTail(dyn))
		}
	}
}

