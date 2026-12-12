// [Alien pure view (go) | 89 fns, 0 structs | 0 effectful]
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

// Expands a length slot under `subst` into a bounded work form `(list c0 terms)`
// for solving and canonicalization; returns `nil` on budget overflow or unknown `nil`.
func xaVluSubstWork(slot any, subst any) any {
	return xaVluSubstWorkN(slot, subst, 16)
}

// Depth-bounded worker of `xa-vlu-subst-work` following flexible variable chains safely.
func xaVluSubstWorkN(slot any, subst any, depth any) any {
	if ((slot == nil) || (depth <= 0)) {
		return nil
	} else if alTruthy(xaVecnIntLitP(slot)) {
		if alTruthy(xaVlinInBoundP(slot, 1073741824)) {
			return []any{slot, nil}
		} else {
			return nil
		}
	} else if alTruthy(xaVecnLenRigidP(slot)) {
		return []any{0, []any{alCons(slot, 1)}}
	} else if alTruthy(xaVecnLenVarP(slot)) {
		d := xaGtypDeref(slot, subst)
		if (d == nil) {
			return nil
		} else if alTruthy(xaVecnLenVarP(d)) {
			return []any{0, []any{alCons(d, 1)}}
		} else {
			return xaVluSubstWorkN(d, subst, (depth - 1))
		}
	} else if alTruthy(xaVlinP(slot)) {
		c0 := nth(1, slot)
		if alTruthy(xaVlinInBoundP(c0, 1073741824)) {
			return xaVluSubstTerms(nth(2, slot), subst, (depth - 1), []any{c0, nil})
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Accumulates substituted linear terms into a work form using intermediate work arithmetic.
func xaVluSubstTerms(ts any, subst any, depth any, acc any) any {
	if (acc == nil) {
		return nil
	} else if (ts == nil) {
		return acc
	} else {
		it := alHead(ts)
		vw := xaVluSubstWorkN(alHead(it), subst, depth)
		sw := xaVlinWorkScale(vw, alTail(it))
		return xaVluSubstTerms(alTail(ts), subst, depth, xaVlinWorkAdd(acc, sw))
	}
}

// Dereferences any canonical length slot under `subst`, folding bound variables inside `"lin"`
// and returning `nil` if a length variable resolved to `any` or overflowed the canonical bound.
func xaVluDerefLen(l any, subst any) any {
	if alTruthy(xaVecnIntLitP(l)) {
		return l
	} else if alTruthy(xaVecnLenRigidP(l)) {
		return l
	} else if alTruthy(xaVecnLenVarP(l)) {
		d := xaGtypDeref(l, subst)
		if (d == nil) {
			return nil
		} else if alTruthy(xaVlinP(d)) {
			return xaVlinWorkSlot(xaVluSubstWork(d, subst))
		} else {
			return d
		}
	} else if alTruthy(xaVlinP(l)) {
		return xaVlinWorkSlot(xaVluSubstWork(l, subst))
	} else {
		return l
	}
}

// Refreshes every variable inside a `"lin"` slot via `tmap` and `uvmap`, returning `(slot uvmap gid)`.
func xaVluFreshLen(l any, tmap any, uvmap any, gid any) any {
	return xaVluFreshTerms(nth(2, l), tmap, uvmap, gid, []any{nth(1, l), nil})
}

// Worker of `xa-vlu-fresh-len` threading `uvmap`, `gid`, and the accumulated work form.
func xaVluFreshTerms(ts any, tmap any, uvmap any, gid any, wacc any) any {
	if (wacc == nil) {
		return []any{nil, uvmap, gid}
	} else if (ts == nil) {
		return []any{xaVlinWorkSlot(wacc), uvmap, gid}
	} else {
		it := alHead(ts)
		fr := xaVecnFreshLen(alHead(it), tmap, uvmap, gid)
		fw := xaVlinParts(nth(0, fr))
		sw := xaVlinWorkScale(fw, alTail(it))
		return xaVluFreshTerms(alTail(ts), tmap, nth(1, fr), nth(2, fr), xaVlinWorkAdd(wacc, sw))
	}
}

// Instantiates lambda-local length UVs (`uid >= min_gid`) inside an atomic or compound length slot.
func xaVluInstPolyLen(l any, minGid any, uvmap any, gid any) any {
	if (alTruthy(xaVecnLenVarP(l)) && (nth(1, l) >= minGid)) {
		uk := alStr(nth(1, l))
		uh := xaAvlGet(uk, uvmap)
		if (!(uh == nil)) {
			return []any{alTail(uh), uvmap, gid}
		} else {
			nv := []any{"uv", gid}
			return []any{nv, xaAvlPut(uk, nv, uvmap), (gid + 1)}
		}
	} else if alTruthy(xaVlinP(l)) {
		return xaVluInstPolyTerms(nth(2, l), minGid, uvmap, gid, []any{nth(1, l), nil})
	} else {
		return []any{l, uvmap, gid}
	}
}

// Worker of `xa-vlu-inst-poly-len` over `"lin"` coefficient terms.
func xaVluInstPolyTerms(ts any, minGid any, uvmap any, gid any, wacc any) any {
	if (wacc == nil) {
		return []any{nil, uvmap, gid}
	} else if (ts == nil) {
		return []any{xaVlinWorkSlot(wacc), uvmap, gid}
	} else {
		it := alHead(ts)
		ir := xaVluInstPolyLen(alHead(it), minGid, uvmap, gid)
		sw := xaVlinWorkScale(xaVlinParts(nth(0, ir)), alTail(it))
		return xaVluInstPolyTerms(alTail(ts), minGid, nth(1, ir), nth(2, ir), xaVlinWorkAdd(wacc, sw))
	}
}

// Tests whether a length slot contains any unbound flexible variable with `uid >= min_gid`.
func xaVluLenHasUvGeP(l any, minGid any, subst any) any {
	d := xaVluDerefLen(l, subst)
	if alTruthy(xaVecnLenVarP(d)) {
		return (nth(1, d) >= minGid)
	} else if alTruthy(xaVlinP(d)) {
		return xaVluTermsUvGeP(nth(2, d), minGid)
	} else {
		return nil
	}
}

// Worker of `xa-vlu-len-has-uv-ge-p` scanning canonical `"lin"` terms.
func xaVluTermsUvGeP(ts any, minGid any) any {
	if (ts == nil) {
		return nil
	} else if (alTruthy(xaVecnLenVarP(alHead(alHead(ts)))) && (nth(1, alHead(alHead(ts))) >= minGid)) {
		return true
	} else {
		return xaVluTermsUvGeP(alTail(ts), minGid)
	}
}

// Tests whether a length slot mentions any flexible variable whose id string is in `uvset`.
func xaVluLenHasUvInP(l any, uvset any) any {
	if (uvset == nil) {
		return nil
	} else if alTruthy(xaVecnLenVarP(l)) {
		return (!(xaSbHasP(alStr(nth(1, l)), uvset) == nil))
	} else if alTruthy(xaVlinP(l)) {
		return xaVluTermsUvInP(nth(2, l), uvset)
	} else {
		return nil
	}
}

// Worker of `xa-vlu-len-has-uv-in-p` scanning `"lin"` terms.
func xaVluTermsUvInP(ts any, uvset any) any {
	if (ts == nil) {
		return nil
	} else if (alTruthy(xaVecnLenVarP(alHead(alHead(ts)))) &&
		(!(xaSbHasP(alStr(nth(1, alHead(alHead(ts)))), uvset) == nil))) {
		return true
	} else {
		return xaVluTermsUvInP(alTail(ts), uvset)
	}
}

// Pushes every variable term of a `"lin"` alist onto an explicit traversal stack.
func xaVluPushVars(ts any, rem any) any {
	if (ts == nil) {
		return rem
	} else {
		return xaVluPushVars(alTail(ts), alCons(alHead(alHead(ts)), rem))
	}
}

// Records `uv-key -> param-name` entries from a call's `tmap` for C4/C5/C6 diagnostic spelling.
func xaVluTmapNames(tmap any, acc any) any {
	if (tmap == nil) {
		return acc
	} else {
		return xaVluTmapNamesLoop(mapKeys(tmap), tmap, acc)
	}
}

// Worker of `xa-vlu-tmap-names` iterating over `tmap` keys.
func xaVluTmapNamesLoop(ks any, tmap any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		nm := alHead(ks)
		v := alGet(tmap, nm)
		return xaVluTmapNamesLoop(
			alTail(ks),
			tmap,
			func() any { if alTruthy(xaVecnLenVarP(v)) { return xaAvlPut(xaGtypUvKey(nth(1, v)), xaGtypLrPlain(nm), acc) }; return acc }(),
		)
	}
}

// Merges `tmap` length display names into `subst`'s `" ?vlnames"` map when `tmap` is non-empty.
func xaVluNoteTmapNames(tmap any, subst any) any {
	if (tmap == nil) {
		return subst
	} else {
		nm := xaVluTmapNames(
			tmap,
			func() any { if (subst == nil) { return nil }; return alGet(subst, " ?vlnames") }(),
		)
		if (nm == nil) {
			return subst
		} else {
			return xaAvlPut(" ?vlnames", nm, subst)
		}
	}
}

// Looks up the diagnostic display name of a flexible variable, falling back to `"_"`.
func xaVluUvDispName(u any, names any) any {
	hit := func() any { if (names == nil) { return nil }; return xaAvlGet(xaGtypUvKey(nth(1, u)), names) }()
	if (!(hit == nil)) {
		return alTail(hit)
	} else {
		return "_"
	}
}

// Replaces flexible variables inside a `"lin"` term list with their display strings for printing.
func xaVluMapDispTerms(ts any, names any, acc any) any {
	if (ts == nil) {
		return reverse(acc)
	} else {
		it := alHead(ts)
		v := alHead(it)
		nv := func() any {
			if alTruthy(xaVecnLenVarP(v)) {
				return xaVluUvDispName(v, names)
			} else if alTruthy(xaVecnLenRigidP(v)) {
				return nth(1, v)
			} else {
				return v
			}
		}()
		return xaVluMapDispTerms(alTail(ts), names, alCons(alCons(nv, alTail(it)), acc))
	}
}

// Formats a canonical length slot for user diagnostics, preserving signed ints and named variables.
func xaVluFmtSlot(slot any, names any) any {
	if (slot == nil) {
		return "_"
	} else if alTruthy(xaVecnIntLitP(slot)) {
		return alStr(slot)
	} else if alTruthy(xaVecnLenRigidP(slot)) {
		return nth(1, slot)
	} else if alTruthy(xaVecnLenVarP(slot)) {
		return xaVluUvDispName(slot, names)
	} else if alTruthy(xaVlinP(slot)) {
		mapped := xaVluMapDispTerms(nth(2, slot), names, nil)
		return xaVlinFmtUser([]any{"lin", nth(1, slot), mapped})
	} else {
		return alStr(slot)
	}
}

// Formats a length slot after dereferencing under `subst`, keeping `_` for unbound flexible vars
// to preserve Wave-T12 argument diagnostics while printing `"lin"` slots in user-facing form.
func xaVluFmtLen(l any, subst any) any {
	return xaVluFmtSlot(xaVluDerefLen(l, subst), nil)
}

// Tests whether a generic type term contains any `"vn"` length-indexed vector (bounded explicit stack).
func xaVluTypeHasVnP(tp any, subst any) any {
	return xaVluHasVnLoop([]any{tp}, subst, 0)
}

// Worker of `xa-vlu-type-has-vn-p` walking compound generic type constructors.
func xaVluHasVnLoop(stk any, subst any, n any) any {
	if ((stk == nil) || (n > 256)) {
		return nil
	} else {
		t0 := xaGtypDeref(alHead(stk), subst)
		rem := alTail(stk)
		n1 := (n + 1)
		if (!pairp(t0)) {
			return xaVluHasVnLoop(rem, subst, n1)
		} else if alEqual(alHead(t0), "vn") {
			return true
		} else if (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m")) {
			return xaVluHasVnLoop(xaRevPrepend(nth(2, t0), rem), subst, n1)
		} else if alEqual(alHead(t0), "fn") {
			return xaVluHasVnLoop(alCons(nth(2, t0), xaRevPrepend(nth(1, t0), rem)), subst, n1)
		} else if (alEqual(alHead(t0), "or") || alEqual(alHead(t0), "values")) {
			return xaVluHasVnLoop(xaRevPrepend(nth(1, t0), rem), subst, n1)
		} else if alEqual(alHead(t0), "?") {
			return xaVluHasVnLoop(alCons(nth(1, t0), rem), subst, n1)
		} else if alEqual(alHead(t0), "u") {
			return xaVluHasVnLoop(alCons(nth(1, t0), alCons(nth(2, t0), rem)), subst, n1)
		} else {
			return xaVluHasVnLoop(rem, subst, n1)
		}
	}
}

// Widens any `"vn"` in a call result `r0` whose length still mentions an unbound UV from `terms`,
// so an expected return type at the caller can never bind or invent a callee length variable.
func xaVluWidenCallRet(r0 any, terms any) any {
	if (!pairp(r0)) {
		return r0
	} else {
		uvset := xaGtypCollectUvsLoop(terms, nil)
		if (uvset == nil) {
			return r0
		} else {
			return xaVluWidenVnEval(r0, uvset, nil)
		}
	}
}

// Explicit-stack walker widening only `"vn"` slots whose length contains a UV in `uvset`.
func xaVluWidenVnEval(t0 any, uvset any, kstk any) any {
	if (!pairp(t0)) {
		return xaVluWidenVnCont(t0, uvset, kstk)
	} else if alEqual(alHead(t0), "vn") {
		len0 := func() any { if alTruthy(xaVluLenHasUvInP(nth(3, t0), uvset)) { return nil }; return nth(3, t0) }()
		return xaVluWidenVnEval(nth(2, t0), uvset, alCons([]any{10, nth(1, t0), len0, xaNthSafe(4, t0)}, kstk))
	} else if (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m")) {
		as := nth(2, t0)
		if (as == nil) {
			return xaVluWidenVnCont(t0, uvset, kstk)
		} else {
			return xaVluWidenVnEval(
				alHead(as),
				uvset,
				alCons([]any{0, alHead(t0), nth(1, t0), nil, alTail(as)}, kstk),
			)
		}
	} else if alEqual(alHead(t0), "fn") {
		ps := nth(1, t0)
		rt := nth(2, t0)
		ef := xaGtypFnEff(t0)
		if (ps == nil) {
			return xaVluWidenVnEval(rt, uvset, alCons([]any{2, nil, ef}, kstk))
		} else {
			return xaVluWidenVnEval(alHead(ps), uvset, alCons([]any{1, nil, alTail(ps), rt, ef}, kstk))
		}
	} else if alEqual(alHead(t0), "values") {
		ts := nth(1, t0)
		if (ts == nil) {
			return xaVluWidenVnCont(t0, uvset, kstk)
		} else {
			return xaVluWidenVnEval(alHead(ts), uvset, alCons([]any{5, nil, alTail(ts), xaNthSafe(2, t0)}, kstk))
		}
	} else if alEqual(alHead(t0), "?") {
		return xaVluWidenVnEval(nth(1, t0), uvset, alCons([]any{6}, kstk))
	} else if alTruthy(xaGtypOrP(t0)) {
		ms := nth(1, t0)
		return xaVluWidenVnEval(alHead(ms), uvset, alCons([]any{9, nil, alTail(ms), xaNthSafe(2, t0)}, kstk))
	} else if alEqual(alHead(t0), "u") {
		return xaVluWidenVnEval(nth(1, t0), uvset, alCons([]any{3, nth(2, t0)}, kstk))
	} else {
		return xaVluWidenVnCont(t0, uvset, kstk)
	}
}

// Continuation dispatcher for `xa-vlu-widen-vn-eval`.
func xaVluWidenVnCont(val any, uvset any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			ndone := alCons(val, nth(3, fr))
			rest := nth(4, fr)
			if (rest == nil) {
				return xaVluWidenVnCont([]any{nth(1, fr), nth(2, fr), reverse(ndone)}, uvset, rem)
			} else {
				return xaVluWidenVnEval(
					alHead(rest),
					uvset,
					alCons([]any{0, nth(1, fr), nth(2, fr), ndone, alTail(rest)}, rem),
				)
			}
		} else if alEqual(kind, 1) {
			ndone := alCons(val, nth(1, fr))
			rest := nth(2, fr)
			if (rest == nil) {
				return xaVluWidenVnEval(nth(3, fr), uvset, alCons([]any{2, reverse(ndone), nth(4, fr)}, rem))
			} else {
				return xaVluWidenVnEval(
					alHead(rest),
					uvset,
					alCons([]any{1, ndone, alTail(rest), nth(3, fr), nth(4, fr)}, rem),
				)
			}
		} else if alEqual(kind, 2) {
			return xaVluWidenVnCont(xaGtypMkFn(nth(1, fr), val, nth(2, fr)), uvset, rem)
		} else if alEqual(kind, 3) {
			return xaVluWidenVnEval(nth(1, fr), uvset, alCons([]any{4, val}, rem))
		} else if alEqual(kind, 4) {
			return xaVluWidenVnCont([]any{"u", nth(1, fr), val}, uvset, rem)
		} else if alEqual(kind, 5) {
			ndone := alCons(val, nth(1, fr))
			rest := nth(2, fr)
			expl := nth(3, fr)
			if (rest == nil) {
				return xaVluWidenVnCont(
					func() any { if alTruthy(expl) { return []any{"values", reverse(ndone), true} }; return []any{"values", reverse(ndone)} }(),
					uvset,
					rem,
				)
			} else {
				return xaVluWidenVnEval(alHead(rest), uvset, alCons([]any{5, ndone, alTail(rest), expl}, rem))
			}
		} else if alEqual(kind, 9) {
			ndone := alCons(val, nth(1, fr))
			rest := nth(2, fr)
			inf := nth(3, fr)
			if (rest == nil) {
				return xaVluWidenVnCont(xaGtypMkOrK(reverse(ndone), inf), uvset, rem)
			} else {
				return xaVluWidenVnEval(alHead(rest), uvset, alCons([]any{9, ndone, alTail(rest), inf}, rem))
			}
		} else if alEqual(kind, 10) {
			return xaVluWidenVnCont(
				func() any { if (nth(2, fr) == nil) { return func() any { if alEqual(nth(1, fr), "vec") { return []any{"g", "vec", []any{val}} }; return nth(1, fr) }() }; return xaGtypMkVnK(nth(1, fr), val, nth(2, fr), nth(3, fr)) }(),
				uvset,
				rem,
			)
		} else {
			return xaVluWidenVnCont(xaGtypMkOpt(val), uvset, rem)
		}
	}
}

// Returns the list of non-negativity length facts established by the enclosing function's entry guards.
func xaVluFacts(subst any) any {
	if (subst == nil) {
		return nil
	} else {
		return alGet(subst, " ?vlfacts")
	}
}

// Adds `l` to `acc` only when it is a compound length whose non-negativity is not already syntactic.
func xaVluAddFact(l any, acc any) any {
	if (alTruthy(xaVlinP(l)) && (xaVlinNonnegSynP(l) == nil)) {
		return alCons(l, acc)
	} else {
		return acc
	}
}

// Collects guaranteed non-negativity facts from top-level non-nullable `"vn"` parameter types.
func xaVluParamFacts(pts any, acc any) any {
	if (pts == nil) {
		return acc
	} else {
		p := alHead(pts)
		return xaVluParamFacts(
			alTail(pts),
			func() any { if alTruthy(xaGtypVnP(p)) { return xaVluAddFact(nth(3, p), acc) }; return acc }(),
		)
	}
}

// Collects guaranteed non-negativity facts from a function's return type (guarded at entry).
func xaVluRetFacts(ret any, acc any) any {
	if alTruthy(xaGtypVnP(ret)) {
		return xaVluAddFact(nth(3, ret), acc)
	} else if (pairp(ret) && alEqual(alHead(ret), "?")) {
		return xaVluRetFacts(nth(1, ret), acc)
	} else if alTruthy(xaGtypOrP(ret)) {
		return xaVluRetOrFacts(nth(1, ret), acc)
	} else {
		return acc
	}
}

// Collects guaranteed non-negativity facts from every `"vn"` member of a union return type.
func xaVluRetOrFacts(ms any, acc any) any {
	if (ms == nil) {
		return acc
	} else {
		return xaVluRetOrFacts(alTail(ms), xaVluRetFacts(alHead(ms), acc))
	}
}

// Attaches the enclosing definition's entry-guarded length facts to `dyn` under `" ?vlfacts"`.
func xaVluWithFacts(dyn any, ptypes any, ret any) any {
	fs := xaVluRetFacts(ret, xaVluParamFacts(ptypes, nil))
	if (fs == nil) {
		return dyn
	} else {
		return alCons(xaAvlPut(" ?vlfacts", fs, alHead(dyn)), alTail(dyn))
	}
}

// Opens a new call-level length transaction on `dyn`, saving any outer transaction for restoration.
func xaVluTxOpen(dyn any) any {
	s0 := alHead(dyn)
	outer := func() any { if (s0 == nil) { return nil }; return alGet(s0, " ?vltx") }()
	return alCons(xaAvlPut(" ?vltx", []any{nil, nil, outer, nil}, s0), alTail(dyn))
}

// Restores the outer transaction slot after a transaction finishes or rolls back.
func xaVluTxRestore(subst any, outer any) any {
	return xaAvlPut(" ?vltx", outer, subst)
}

// Records one length equation `(actual expected)` into the active transaction in `subst`.
func xaVluTxAdd(l1 any, l2 any, subst any) any {
	tx := alGet(subst, " ?vltx")
	return xaAvlPut(
		" ?vltx",
		[]any{alCons([]any{l1, l2}, nth(0, tx)), nth(1, tx), nth(2, tx), nth(3, tx)},
		subst,
	)
}

// Marks every flexible variable inside length slot `l` as absorbed by a gradual argument.
func xaVluTxAbsorbLen(l any, abs any) any {
	if alTruthy(xaVecnLenVarP(l)) {
		return xaAvlPut(xaGtypUvKey(nth(1, l)), true, abs)
	} else if alTruthy(xaVlinP(l)) {
		return xaVluTxAbsorbTerms(nth(2, l), abs)
	} else {
		return abs
	}
}

// Worker of `xa-vlu-tx-absorb-len` over `"lin"` terms.
func xaVluTxAbsorbTerms(ts any, abs any) any {
	if (ts == nil) {
		return abs
	} else {
		return xaVluTxAbsorbTerms(alTail(ts), xaVluTxAbsorbLen(alHead(alHead(ts)), abs))
	}
}

// Marks flexible length variables inside a single length slot `l` as absorbed when a tx is active.
func xaVluTxAbsorbSlot(l any, subst any) any {
	tx := func() any { if (subst == nil) { return nil }; return alGet(subst, " ?vltx") }()
	if (tx == nil) {
		return subst
	} else {
		abs1 := xaVluTxAbsorbLen(xaVluDerefLen(l, subst), nth(1, tx))
		return xaAvlPut(" ?vltx", []any{nth(0, tx), abs1, nth(2, tx), nth(3, tx)}, subst)
	}
}

// Marks every flexible length variable in `tk` as absorbed when a length transaction is active.
func xaVluTxAbsorbType(tk any, subst any) any {
	tx := func() any { if (subst == nil) { return nil }; return alGet(subst, " ?vltx") }()
	if (tx == nil) {
		return subst
	} else {
		abs1 := xaVluTxAbsorbLoop([]any{tk}, subst, nth(1, tx), 0)
		return xaAvlPut(" ?vltx", []any{nth(0, tx), abs1, nth(2, tx), nth(3, tx)}, subst)
	}
}

// Explicit-stack walker recording all `"vn"` length variables inside a skipped gradual parameter type.
func xaVluTxAbsorbLoop(stk any, subst any, abs any, n any) any {
	if ((stk == nil) || (n > 256)) {
		return abs
	} else {
		t0 := xaGtypDeref(alHead(stk), subst)
		rem := alTail(stk)
		n1 := (n + 1)
		if (!pairp(t0)) {
			return xaVluTxAbsorbLoop(rem, subst, abs, n1)
		} else if alEqual(alHead(t0), "vn") {
			return xaVluTxAbsorbLoop(
				alCons(nth(2, t0), rem),
				subst,
				xaVluTxAbsorbLen(xaVluDerefLen(nth(3, t0), subst), abs),
				n1,
			)
		} else if (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m")) {
			return xaVluTxAbsorbLoop(xaRevPrepend(nth(2, t0), rem), subst, abs, n1)
		} else if alEqual(alHead(t0), "fn") {
			return xaVluTxAbsorbLoop(alCons(nth(2, t0), xaRevPrepend(nth(1, t0), rem)), subst, abs, n1)
		} else if (alEqual(alHead(t0), "or") || alEqual(alHead(t0), "values")) {
			return xaVluTxAbsorbLoop(xaRevPrepend(nth(1, t0), rem), subst, abs, n1)
		} else if alEqual(alHead(t0), "?") {
			return xaVluTxAbsorbLoop(alCons(nth(1, t0), rem), subst, abs, n1)
		} else if alEqual(alHead(t0), "u") {
			return xaVluTxAbsorbLoop(alCons(nth(1, t0), alCons(nth(2, t0), rem)), subst, abs, n1)
		} else {
			return xaVluTxAbsorbLoop(rem, subst, abs, n1)
		}
	}
}

// Exact integer division of signed `x` by positive `d > 0`, returning `nil` when `d` does not divide `x`.
func xaVluDivExact(x any, d any) any {
	if alEqual(x, 0) {
		return 0
	} else if (x > 0) {
		q := alDiv(x, d)
		if alEqual((q * d), x) {
			return q
		} else {
			return nil
		}
	} else {
		ax := (0 - x)
		q := alDiv(ax, d)
		if alEqual((q * d), ax) {
			return (0 - q)
		} else {
			return nil
		}
	}
}

// Divides every coefficient in `ts` by positive `d > 0`, returning `(t . quotients)` or `nil`.
func xaVluDivTerms(ts any, d any, acc any) any {
	if (ts == nil) {
		return alCons(true, reverse(acc))
	} else {
		it := alHead(ts)
		q := xaVluDivExact(alTail(it), d)
		if (q == nil) {
			return nil
		} else {
			return xaVluDivTerms(alTail(ts), d, alCons(alCons(alHead(it), q), acc))
		}
	}
}

// Partitions work-form terms into `(flex-terms . rigid-terms)`.
func xaVluSplitFlex(ts any, flex any, rest any) any {
	if (ts == nil) {
		return alCons(reverse(flex), reverse(rest))
	} else {
		it := alHead(ts)
		if alTruthy(xaVecnLenVarP(alHead(it))) {
			return xaVluSplitFlex(alTail(ts), alCons(it, flex), rest)
		} else {
			return xaVluSplitFlex(alTail(ts), flex, alCons(it, rest))
		}
	}
}

// Solves `a * u + (c0 + rest) = 0` for the single unbound flexible variable `u`, enforcing
// exact divisibility, canonical bounds, and non-negativity under `facts`.
func xaVluSolveOneVar(c0 any, u any, a any, rest any, facts any) any {
	d := func() any { if (a > 0) { return a }; return (0 - a) }()
	rhs := xaVlinWorkScale([]any{c0, rest}, func() any { if (a > 0) { return -1 }; return 1 }())
	qc := func() any { if (rhs == nil) { return nil }; return xaVluDivExact(alHead(rhs), d) }()
	qt := func() any { if (qc == nil) { return nil }; return xaVluDivTerms(nth(1, rhs), d, nil) }()
	if (rhs == nil) {
		return []any{alSym("budget")}
	} else if ((qc == nil) || (qt == nil)) {
		return []any{alSym("mismatch")}
	} else {
		sol := xaVlinWorkSlot([]any{qc, alTail(qt)})
		if (sol == nil) {
			return []any{alSym("budget")}
		} else if alTruthy(xaVlinNonnegP(sol, facts)) {
			return []any{alSym("bind"), u, sol}
		} else {
			return []any{alSym("neg"), sol, u}
		}
	}
}

// Runs one elimination pass over pending equations, binding every 1-variable equation found.
func xaVluSolvePass(eqs any, subst any, facts any, rem any, prog any) any {
	if (eqs == nil) {
		return []any{alSym("pass"), subst, reverse(rem), prog}
	} else {
		eq0 := alHead(eqs)
		l1 := nth(0, eq0)
		l2 := nth(1, eq0)
		w1 := xaVluSubstWork(l1, subst)
		w2 := xaVluSubstWork(l2, subst)
		diff := func() any { if (alTruthy(w1) && alTruthy(w2)) { return xaVlinWorkAdd(w1, xaVlinWorkScale(w2, -1)) }; return nil }()
		if (diff == nil) {
			return []any{alSym("budget"), l1, l2}
		} else {
			sp := xaVluSplitFlex(nth(1, diff), nil, nil)
			fl := alHead(sp)
			rg := alTail(sp)
			c0 := alHead(diff)
			if (fl == nil) {
				if (alEqual(c0, 0) && (rg == nil)) {
					return xaVluSolvePass(alTail(eqs), subst, facts, rem, prog)
				} else {
					s1 := xaVlinWorkSlot(w1)
					s2 := xaVlinWorkSlot(w2)
					return []any{
						alSym("mismatch"),
						func() any { if (s1 == nil) { return l1 }; return s1 }(),
						func() any { if (s2 == nil) { return l2 }; return s2 }(),
					}
				}
			} else if (alTail(fl) == nil) {
				u := alHead(alHead(fl))
				a := alTail(alHead(fl))
				sr := xaVluSolveOneVar(c0, u, a, rg, facts)
				tag := alHead(sr)
				if alEq(tag, alSym("bind")) {
					return xaVluSolvePass(alTail(eqs), xaVecnBindLen(nth(1, sr), nth(2, sr), subst), facts, rem, true)
				} else if alEq(tag, alSym("neg")) {
					return []any{alSym("neg"), nth(1, sr), nth(2, sr)}
				} else {
					s1 := xaVlinWorkSlot(w1)
					s2 := xaVlinWorkSlot(w2)
					return []any{
						tag,
						func() any { if (s1 == nil) { return l1 }; return s1 }(),
						func() any { if (s2 == nil) { return l2 }; return s2 }(),
					}
				}
			} else {
				return xaVluSolvePass(alTail(eqs), subst, facts, alCons(eq0, rem), prog)
			}
		}
	}
}

// Repeats one-variable elimination to a fixed point, returning `(ok subst rem)` or an error tuple.
func xaVluSolveFix(eqs any, subst any, facts any) any {
	pr := xaVluSolvePass(eqs, subst, facts, nil, nil)
	if (!(alEq(alHead(pr), alSym("pass")))) {
		return pr
	} else {
		s1 := nth(1, pr)
		rem := nth(2, pr)
		prog := nth(3, pr)
		if ((rem == nil) || (prog == nil)) {
			return []any{alSym("ok"), s1, rem}
		} else {
			return xaVluSolveFix(rem, s1, facts)
		}
	}
}

// Tests whether any flexible variable in `fl` was touched by a gradual argument in `absorbed`.
func xaVluAnyAbsorbedP(fl any, absorbed any) any {
	if ((fl == nil) || (absorbed == nil)) {
		return nil
	} else if (!(xaSbHasP(xaGtypUvKey(nth(1, alHead(alHead(fl)))), absorbed) == nil)) {
		return true
	} else {
		return xaVluAnyAbsorbedP(alTail(fl), absorbed)
	}
}

// Checks remaining equations after fixed point: absorbs equations touching gradual arguments
// and reports C4 for underdetermined equations among fully indexed arguments.
func xaVluChkRem(rem any, subst any, absorbed any) any {
	if (rem == nil) {
		return []any{alSym("ok")}
	} else {
		eq0 := alHead(rem)
		l1 := nth(0, eq0)
		l2 := nth(1, eq0)
		w1 := xaVluSubstWork(l1, subst)
		w2 := xaVluSubstWork(l2, subst)
		diff := func() any { if (alTruthy(w1) && alTruthy(w2)) { return xaVlinWorkAdd(w1, xaVlinWorkScale(w2, -1)) }; return nil }()
		if (diff == nil) {
			return []any{alSym("budget"), l1, l2}
		} else {
			fl := alHead(xaVluSplitFlex(nth(1, diff), nil, nil))
			if alTruthy(xaVluAnyAbsorbedP(fl, absorbed)) {
				return xaVluChkRem(alTail(rem), subst, absorbed)
			} else {
				return []any{
					alSym("underdet"),
					xaVlinWorkSlot(w1),
					xaVlinWorkSlot(w2),
					alHead(nth(0, fl)),
					alHead(nth(1, fl)),
				}
			}
		}
	}
}

// Tests whether any union member in `ms` contains a length-indexed `"vn"` vector.
func xaVluOrHasVnP(ms any, subst any) any {
	if (ms == nil) {
		return nil
	} else if alTruthy(xaVluTypeHasVnP(alHead(ms), subst)) {
		return true
	} else {
		return xaVluOrHasVnP(alTail(ms), subst)
	}
}

// Merges all keys from absorbed-UV map `src` into `dst`.
func xaVluAbsMerge(src any, dst any) any {
	if (src == nil) {
		return dst
	} else if (dst == nil) {
		return src
	} else {
		return xaVluAbsMergeKs(mapKeys(src), dst)
	}
}

// Worker of `xa-vlu-abs-merge`.
func xaVluAbsMergeKs(ks any, dst any) any {
	if (ks == nil) {
		return dst
	} else {
		return xaVluAbsMergeKs(alTail(ks), xaAvlPut(alHead(ks), true, dst))
	}
}

// Strips probe substitutions from collected union branches, leaving `(eqs abs disjs t1 m)`.
func xaVluStripBranches(bs any, acc any) any {
	if (bs == nil) {
		return reverse(acc)
	} else {
		b := alHead(bs)
		return xaVluStripBranches(
			alTail(bs),
			alCons([]any{nth(0, b), nth(1, b), nth(2, b), nth(4, b), nth(5, b)}, acc),
		)
	}
}

// Probes every member of an expected union `(or ...)` under `" ?vlrec"` recording mode,
// keeping only branches that unify and stay locally feasible against `outer-eqs`.
func xaVluOrSomeProbe(t1 any, ms any, subst any, outerEqs any, n any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		_c := xaGtypSizeChk(n, (4 * xaGtypSizeLim()))
		m := alHead(ms)
		sprobe := xaAvlPut(" ?vlrec", true, xaAvlPut(" ?vltx", []any{nil, nil, nil, nil}, subst))
		r := xaGtypUnifyLoopN([]any{alCons(t1, m)}, sprobe, n)
		if (alHead(r) == nil) {
			return xaVluOrSomeProbe(t1, alTail(ms), subst, outerEqs, (n + 1), acc)
		} else {
			bs := alTail(r)
			btx := alGet(bs, " ?vltx")
			beqs := reverse(nth(0, btx))
			checkEqs := xaAppendFast(outerEqs, beqs)
			sbase := xaAvlPut(" ?vlrec", nil, xaVluTxRestore(subst, nil))
			ok := ((checkEqs == nil) ||
				alEq(alHead(xaVluSolveFix(checkEqs, sbase, xaVluFacts(sbase))), alSym("ok")))
			return xaVluOrSomeProbe(
				t1,
				alTail(ms),
				subst,
				outerEqs,
				(n + 1),
				func() any { if alTruthy(ok) { return alCons([]any{beqs, nth(1, btx), nth(3, btx), bs, t1, m}, acc) }; return acc }(),
			)
		}
	}
}

// Handles `xa-gtyp-unify-or-some` inside an active length transaction: prunes infeasible
// union members, commits unique surviving members inline, and defers 2+ feasible members as
// a disjunction in `" ?vltx"` to be resolved by unit propagation and bounded search at commit.
func xaVluOrSome(t1 any, ms any, subst any, n any) any {
	tx := alGet(subst, " ?vltx")
	outerEqs := reverse(nth(0, tx))
	prevRec := alGet(subst, " ?vlrec")
	bs := xaVluOrSomeProbe(t1, ms, subst, outerEqs, n, nil)
	if (bs == nil) {
		return alCons(nil, subst)
	} else if (alTail(bs) == nil) {
		b := alHead(bs)
		s1 := xaAvlPut(" ?vlrec", prevRec, nth(3, b))
		neqs := xaRevPrepend(nth(0, b), nth(0, tx))
		nabs := xaVluAbsMerge(nth(1, b), nth(1, tx))
		ndisjs := xaAppendFast(nth(2, b), nth(3, tx))
		return alCons(true, xaAvlPut(" ?vltx", []any{neqs, nabs, nth(2, tx), ndisjs}, s1))
	} else {
		d := xaVluStripBranches(bs, nil)
		return alCons(true, xaAvlPut(" ?vltx", []any{nth(0, tx), nth(1, tx), nth(2, tx), alCons(d, nth(3, tx))}, subst))
	}
}

// Filters branches of one disjunction to those locally feasible under `(subst, rem, facts)`.
func xaVluFilterBranches(bs any, subst any, rem any, facts any, acc any, lastErr any) any {
	if (bs == nil) {
		return alCons(reverse(acc), lastErr)
	} else {
		b := alHead(bs)
		res := xaVluSolveFix(xaAppendFast(rem, nth(0, b)), subst, facts)
		if alEq(alHead(res), alSym("ok")) {
			return xaVluFilterBranches(alTail(bs), subst, rem, facts, alCons(b, acc), lastErr)
		} else {
			return xaVluFilterBranches(alTail(bs), subst, rem, facts, acc, res)
		}
	}
}

// Selects the disjunction with the fewest feasible branches (MRV + unit propagation: 0 prunes
// immediately, 1 resolves deterministically without branching). Returns `(best-bs others err)`.
func xaVluPickDisj(disjs any, subst any, rem any, facts any, before any, bestC any, bestBs any, bestOthers any, lastErr any) any {
	if (disjs == nil) {
		return []any{bestBs, bestOthers, lastErr}
	} else {
		d := alHead(disjs)
		fr := xaVluFilterBranches(d, subst, rem, facts, nil, lastErr)
		fbs := alHead(fr)
		err1 := alTail(fr)
		cnt := xaListLen(fbs)
		others := xaAppendFast(reverse(before), alTail(disjs))
		if alEqual(cnt, 0) {
			return []any{nil, others, err1}
		} else if ((bestC < 0) || (cnt < bestC)) {
			if alEqual(cnt, 1) {
				return []any{fbs, others, err1}
			} else {
				return xaVluPickDisj(alTail(disjs), subst, rem, facts, alCons(d, before), cnt, fbs, others, err1)
			}
		} else {
			return xaVluPickDisj(
				alTail(disjs),
				subst,
				rem,
				facts,
				alCons(d, before),
				bestC,
				bestBs,
				bestOthers,
				err1,
			)
		}
	}
}

// Pushes candidate search states for each feasible branch onto `work` in source order.
func xaVluPushBranchStates(rbs any, subst any, rem any, abs any, others any, replays any, work any) any {
	if (rbs == nil) {
		return work
	} else {
		b := alHead(rbs)
		st := []any{
			subst,
			xaAppendFast(rem, nth(0, b)),
			xaVluAbsMerge(nth(1, b), abs),
			xaAppendFast(nth(2, b), others),
			alCons(alCons(nth(3, b), nth(4, b)), replays),
		}
		return xaVluPushBranchStates(alTail(rbs), subst, rem, abs, others, replays, alCons(st, work))
	}
}

// Replays value-type unification pairs for every chosen union branch after lengths commit.
func xaVluReplayPairs(replays any, subst any) any {
	if (replays == nil) {
		return alCons(true, subst)
	} else {
		pr := alHead(replays)
		s0 := xaAvlPut(" ?vlrec", nil, xaVluTxRestore(subst, nil))
		r := xaGtypUnifyLoopN([]any{pr}, s0, 0)
		if alTruthy(alHead(r)) {
			return xaVluReplayPairs(alTail(replays), alTail(r))
		} else {
			return alCons(nil, []any{alSym("replay"), alHead(pr), alTail(pr)})
		}
	}
}

// Explicit-stack bounded backtracking search with MRV unit propagation over deferred union
// length disjunctions. Returns `(t . subst')` on the first consistent assignment or `(nil . err)`.
func xaVluSearchDisjs(work any, budget any, lastErr any) any {
	if (work == nil) {
		return alCons(nil, func() any { if (lastErr == nil) { return []any{alSym("mismatch"), nil, nil} }; return lastErr }())
	} else if (budget <= 0) {
		return alCons(nil, []any{alSym("budget"), nil, nil})
	} else {
		st := alHead(work)
		restWork := alTail(work)
		subst := nth(0, st)
		eqs := nth(1, st)
		abs := nth(2, st)
		disjs := nth(3, st)
		replays := nth(4, st)
		facts := xaVluFacts(subst)
		res := func() any { if (eqs == nil) { return []any{alSym("ok"), subst, nil} }; return xaVluSolveFix(eqs, subst, facts) }()
		if (!(alEq(alHead(res), alSym("ok")))) {
			return xaVluSearchDisjs(restWork, (budget - 1), res)
		} else {
			s1 := nth(1, res)
			rem := nth(2, res)
			if (disjs == nil) {
				cr := xaVluChkRem(rem, s1, abs)
				if (!(alEq(alHead(cr), alSym("ok")))) {
					return xaVluSearchDisjs(restWork, (budget - 1), cr)
				} else {
					rr := xaVluReplayPairs(reverse(replays), s1)
					if alTruthy(alHead(rr)) {
						return rr
					} else {
						return xaVluSearchDisjs(restWork, (budget - 1), alTail(rr))
					}
				}
			} else {
				pk := xaVluPickDisj(disjs, s1, rem, facts, nil, -1, nil, nil, lastErr)
				if (nth(0, pk) == nil) {
					return xaVluSearchDisjs(restWork, (budget - 1), nth(2, pk))
				} else {
					return xaVluSearchDisjs(
						xaVluPushBranchStates(reverse(nth(0, pk)), s1, rem, abs, nth(1, pk), replays, restWork),
						(budget - 1),
						nth(2, pk),
					)
				}
			}
		}
	}
}

// Non-raising commit of the active transaction on `dyn`: returns `(t . dyn')` on success or `(nil . err)`.
func xaVluTxCommit(dyn any) any {
	s0 := alHead(dyn)
	tx := func() any { if (s0 == nil) { return nil }; return alGet(s0, " ?vltx") }()
	if (tx == nil) {
		return alCons(true, dyn)
	} else {
		eqs := nth(0, tx)
		abs := nth(1, tx)
		outer := nth(2, tx)
		disjs := nth(3, tx)
		if ((eqs == nil) && (disjs == nil)) {
			return alCons(true, alCons(xaVluTxRestore(s0, outer), alTail(dyn)))
		} else if (disjs == nil) {
			s1 := xaVluTxRestore(s0, outer)
			res := xaVluSolveFix(reverse(eqs), s1, xaVluFacts(s1))
			if (!(alEq(alHead(res), alSym("ok")))) {
				return alCons(nil, res)
			} else {
				cr := xaVluChkRem(nth(2, res), nth(1, res), abs)
				if alEq(alHead(cr), alSym("ok")) {
					return alCons(true, alCons(nth(1, res), alTail(dyn)))
				} else {
					return alCons(nil, cr)
				}
			}
		} else {
			s1 := xaAvlPut(" ?vlrec", nil, xaVluTxRestore(s0, nil))
			sr := xaVluSearchDisjs([]any{[]any{s1, reverse(eqs), abs, reverse(disjs), nil}}, 256, nil)
			if alTruthy(alHead(sr)) {
				return alCons(true, alCons(xaVluTxRestore(alTail(sr), outer), alTail(dyn)))
			} else {
				return alCons(nil, alTail(sr))
			}
		}
	}
}

// Feasibility check for a single union alternative trial: rejects provably inconsistent,
// non-divisible, or negative trials while allowing still-underdetermined multi-variable equations.
func xaVluTxTrialOkP(subst any) any {
	tx := func() any { if (subst == nil) { return nil }; return alGet(subst, " ?vltx") }()
	if ((tx == nil) || (nth(0, tx) == nil)) {
		return true
	} else {
		s1 := xaVluTxRestore(subst, nil)
		res := xaVluSolveFix(reverse(nth(0, tx)), s1, xaVluFacts(s1))
		return alEq(alHead(res), alSym("ok"))
	}
}

// Raises the exact Wave-T21 C4, C5, C6, or C7 diagnostic for a failed length transaction.
func xaVluTxRaise(err any, subst any) any {
	tag := alHead(err)
	names := func() any { if (subst == nil) { return nil }; return alGet(subst, " ?vlnames") }()
	if alEq(tag, alSym("underdet")) {
		a1 := nth(1, err)
		a2 := nth(2, err)
		s1 := xaVluFmtSlot(func() any { if alTruthy(xaVlinP(a2)) { return a2 }; return a1 }(), names)
		s2 := xaVluFmtSlot(func() any { if alTruthy(xaVlinP(a2)) { return a1 }; return a2 }(), names)
		u1 := xaVluUvDispName(nth(3, err), names)
		u2 := xaVluUvDispName(nth(4, err), names)
		panic(alCat("Type error: underdetermined length: cannot solve ", alCat(s1, alCat(" = ", alCat(s2, alCat(" for both ", alCat(u1, alCat(" and ", alCat(u2, "; give one argument a known length")))))))))
	} else if alEq(tag, alSym("neg")) {
		panic(alCat("Type error: length ", alCat(xaVluFmtSlot(nth(1, err), names), alCat(" inferred for ", alCat(xaVluUvDispName(nth(2, err), names), " may be negative")))))
	} else if alEq(tag, alSym("budget")) {
		panic(alCat("Type error: length ", alCat(xaVluFmtSlot(
	func() any { if alTruthy(xaVlinP(nth(2, err))) { return nth(2, err) }; return nth(1, err) }(),
	names,
), " exceeds the length budget")))
	} else if alEq(tag, alSym("replay")) {
		panic(alCat("Type error: argument expected ", alCat(xaGtypFmtEval(nth(2, err), subst, nil), alCat(", got ", xaGtypFmtEval(nth(1, err), subst, nil)))))
	} else {
		panic(alCat("Type error: length mismatch: ", alCat(xaVluFmtSlot(nth(2, err), names), alCat(" vs ", xaVluFmtSlot(nth(1, err), names)))))
	}
}

// Commits the active transaction on `dyn` or raises the exact C4/C5/C6/C7 diagnostic.
func xaVluTxCommitOrRaise(dyn any) any {
	r := xaVluTxCommit(dyn)
	if alTruthy(alHead(r)) {
		return alTail(r)
	} else {
		return xaVluTxRaise(alTail(r), alHead(dyn))
	}
}

// Runs `xa-gtyp-chk-arg-pairs` with `tmap` display names installed for length diagnostics.
func xaVluChkArgPairsTmap(hn any, args any, exps any, tmap any, state any, dyn any) any {
	if (tmap == nil) {
		return xaGtypChkArgPairs(hn, args, exps, state, dyn)
	} else {
		s0 := alHead(dyn)
		prev := func() any { if (s0 == nil) { return nil }; return alGet(s0, " ?vlnames") }()
		dyn1 := alCons(xaVluNoteTmapNames(tmap, s0), alTail(dyn))
		dyn2 := xaGtypChkArgPairs(hn, args, exps, state, dyn1)
		return alCons(xaAvlPut(" ?vlnames", prev, alHead(dyn2)), alTail(dyn2))
	}
}

// Replaces unknown-tail parameter slots carrying `"vn"` (without definite effect claims) with `nil`
// so gradual absorption handles them cleanly instead of flagging C4 on partial prefix arguments.
func xaVluApplyUnkTail(ps any, npre any, subst any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xaVluApplyUnkTail(
			alTail(ps),
			(npre - 1),
			subst,
			alCons(func() any { if ((npre <= 0) && alTruthy(xaVluTypeHasVnP(p, subst)) && (xaGtypEffCastBadP(p, subst) == nil)) { return nil }; return p }(), acc),
		)
	}
}

// Handles `(apply fn ...)` when `ft0` mentions a length-indexed vector: reconstructs exact args
// when possible and widens unresolved lengths when the spread tail is unknown.
func xaVluApplyVn(hn any, ft0 any, argsOrig any, argVals any, env any, state any, dyn any) any {
	remOrig := func() any { if pairp(argsOrig) { return alTail(argsOrig) }; return nil }()
	ap := xaGtypApplyArgs(ft0, alTail(argVals), remOrig, env, state, dyn)
	if alTruthy(nth(3, ap)) {
		return xaGtypCallFnType(hn, ft0, nth(0, ap), nth(1, ap), env, state, nth(2, ap))
	} else {
		dyn1 := xaGtypChkApplyClaims(hn, alTail(argVals), remOrig, nth(1, ft0), env, state, nth(2, ap))
		npre := func() any { if pairp(alTail(argVals)) { return (xaListLen(alTail(argVals)) - 1) }; return 0 }()
		av := xaVluApplyUnkTail(nth(0, ap), npre, alHead(dyn1), nil)
		r := xaGtypCallFnType(hn, ft0, av, nth(1, ap), env, state, dyn1)
		return alCons(xaVluWidenCallRet(alHead(r), []any{ft0}), alTail(r))
	}
}

// Verifies that `raw-hn` resolves to its builtin identity (not shadowed locally, in module defs,
// or by an imported function signature).
func xaVluUnshadowedBiP(rawHn any, env any, state any) any {
	return alOr(
		xaBiAliasP(rawHn),
		func() any {
			return ((xaAvlGet(rawHn, alHead(env)) == nil) &&
				(xaSbHasP(rawHn, alVecRef(state, 1)) == nil) &&
				(xaGtypRawSignature(rawHn, state) == nil) &&
				(xaSbHasP(rawHn, alVecRef(state, 2)) == nil))
		},
	)
}

// Maps a vector-length builtin name to the vector family it measures (`'any` for polymorphic `len`).
func xaVluLenBiKind(bn any) any {
	if alEqual(bn, "len") {
		return alSym("any")
	} else if alEqual(bn, "vec-len") {
		return "vec"
	} else if alEqual(bn, "f64-vec-len") {
		return "f64-vec"
	} else if alEqual(bn, "i64-vec-len") {
		return "i64-vec"
	} else if alEqual(bn, "f32-vec-len") {
		return "f32-vec"
	} else if alEqual(bn, "i32-vec-len") {
		return "i32-vec"
	} else if alEqual(bn, "u8-vec-len") {
		return "u8-vec"
	} else {
		return nil
	}
}

// Looks up the indexed length slot of a variable symbol `vsym` when `lk` matches its vector family.
func xaVluVarVecLen(vsym any, lk any, env any, subst any) any {
	if ((symbolp(vsym) == nil) || (vsym == nil)) {
		return nil
	} else {
		bh := xaAvlGet(alStr(vsym), alHead(env))
		if (bh == nil) {
			return nil
		} else {
			tv := xaGtypDeref(alTail(bh), subst)
			if (alTruthy(xaGtypVnP(tv)) && (alEq(lk, alSym("any")) || alEqual(lk, nth(1, tv)))) {
				return xaVluSubstWork(nth(3, tv), subst)
			} else if (pairp(tv) &&
				alEqual(alHead(tv), "g") &&
				alEqual(nth(1, tv), "vec") &&
				(alEq(lk, alSym("any")) || alEqual(lk, "vec")) &&
				(!(xaGtypVecLitLen(tv) == nil))) {
				return []any{xaGtypVecLitLen(tv), nil}
			} else if (pairp(tv) &&
				alEqual(alHead(tv), "g") &&
				alEqual(nth(1, tv), "tuple") &&
				(alEq(lk, alSym("any")) || alEqual(lk, "vec"))) {
				return []any{xaListLen(nth(2, tv)), nil}
			} else {
				return nil
			}
		}
	}
}

// Reads a pure `i64` expression as a bounded canonical length slot, or `nil` if unanalyzable.
func xaVluLenExpr(expr any, env any, state any, subst any) any {
	return xaVlinWorkSlot(xaVluLeEval(expr, env, state, subst, 1, 0, nil))
}

// Explicit-stack evaluator for `xa-vlu-len-expr` (bounded at depth <= 8, nodes <= 32).
func xaVluLeEval(expr any, env any, state any, subst any, depth any, nodes any, kstk any) any {
	if ((depth > 8) || (nodes >= 32)) {
		return nil
	} else {
		n1 := (nodes + 1)
		if alTruthy(xaVecnIntLitP(expr)) {
			if alTruthy(xaVlinInBoundP(expr, 1048576)) {
				return xaVluLeCont([]any{expr, nil}, env, state, subst, depth, n1, kstk)
			} else {
				return nil
			}
		} else if (symbolp(expr) && (!(expr == nil))) {
			nm := alStr(expr)
			mset := alVecRef(state, 4)
			lh := func() any { if alTruthy(xaSbHasP(nm, mset)) { return nil }; return xaAvlGet(alCat(" ?le:", nm), alTail(env)) }()
			if ((!(lh == nil)) && (!(alTail(lh) == nil))) {
				return xaVluLeCont(xaVluSubstWork(alTail(lh), subst), env, state, subst, depth, n1, kstk)
			} else {
				return nil
			}
		} else if (pairp(expr) && symbolp(alHead(expr)) && alTruthy(xaProperListP(expr))) {
			rawHn := stringDowncase(alStr(alHead(expr)))
			args := alTail(expr)
			argc := xaListLen(args)
			if (xaVluUnshadowedBiP(rawHn, env, state) == nil) {
				return nil
			} else {
				bn := xaBiName(rawHn)
				lk := func() any { if alEqual(argc, 1) { return xaVluLenBiKind(bn) }; return nil }()
				if (!(lk == nil)) {
					w := xaVluVarVecLen(alHead(args), lk, env, subst)
					if (w == nil) {
						return nil
					} else {
						return xaVluLeCont(w, env, state, subst, depth, n1, kstk)
					}
				} else if (alEqual(bn, "+") && (argc >= 2) && (argc <= 8)) {
					return xaVluLeEval(
						alHead(args),
						env,
						state,
						subst,
						(depth + 1),
						n1,
						alCons([]any{alSym("add"), []any{0, nil}, alTail(args), depth}, kstk),
					)
				} else if (alEqual(bn, "-") && alEqual(argc, 2)) {
					return xaVluLeEval(
						alHead(args),
						env,
						state,
						subst,
						(depth + 1),
						n1,
						alCons([]any{alSym("sub1"), nth(1, args), depth}, kstk),
					)
				} else if (alEqual(bn, "*") && alEqual(argc, 2)) {
					if (alTruthy(xaVecnIntLitP(alHead(args))) && (alHead(args) >= 0) && (alHead(args) <= 1048576)) {
						return xaVluLeEval(
							nth(1, args),
							env,
							state,
							subst,
							(depth + 1),
							n1,
							alCons([]any{alSym("mul"), alHead(args), depth}, kstk),
						)
					} else if (alTruthy(xaVecnIntLitP(nth(1, args))) && (nth(1, args) >= 0) && (nth(1, args) <= 1048576)) {
						return xaVluLeEval(
							alHead(args),
							env,
							state,
							subst,
							(depth + 1),
							n1,
							alCons([]any{alSym("mul"), nth(1, args), depth}, kstk),
						)
					} else {
						return nil
					}
				} else {
					return nil
				}
			}
		} else {
			return nil
		}
	}
}

// Continuation step of `xa-vlu-le-eval` combining `+`, `-`, and literal `*` work forms.
func xaVluLeCont(w any, env any, state any, subst any, depth any, nodes any, kstk any) any {
	if (w == nil) {
		return nil
	} else if (kstk == nil) {
		return w
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEq(kind, alSym("add")) {
			acc1 := xaVlinWorkAdd(nth(1, fr), w)
			todo := nth(2, fr)
			if (acc1 == nil) {
				return nil
			} else if (todo == nil) {
				return xaVluLeCont(acc1, env, state, subst, nth(3, fr), nodes, rem)
			} else {
				return xaVluLeEval(
					alHead(todo),
					env,
					state,
					subst,
					(nth(3, fr) + 1),
					nodes,
					alCons([]any{alSym("add"), acc1, alTail(todo), nth(3, fr)}, rem),
				)
			}
		} else if alEq(kind, alSym("sub1")) {
			return xaVluLeEval(
				nth(1, fr),
				env,
				state,
				subst,
				(nth(2, fr) + 1),
				nodes,
				alCons([]any{alSym("sub2"), w, nth(2, fr)}, rem),
			)
		} else if alEq(kind, alSym("sub2")) {
			return xaVluLeCont(
				xaVlinWorkAdd(nth(1, fr), xaVlinWorkScale(w, -1)),
				env,
				state,
				subst,
				nth(2, fr),
				nodes,
				rem,
			)
		} else {
			return xaVluLeCont(xaVlinWorkScale(w, nth(1, fr)), env, state, subst, nth(2, fr), nodes, rem)
		}
	}
}

// Records `vn`'s length-expression value in `env` when `vn` is never assigned via `setq`.
func xaVluEnvBindLen(vn any, rhs any, evalenv any, mset any, state any, subst any, env any) any {
	if (!(xaSbHasP(vn, mset) == nil)) {
		return env
	} else {
		l := xaVluLenExpr(rhs, evalenv, state, subst)
		if (l == nil) {
			return env
		} else {
			return alCons(alHead(env), alPut(alTail(env), alCat(" ?le:", vn), l))
		}
	}
}

// Recognizes the six Wave-T21 length-aware vector builtins at their exact arities.
func xaVluBiP(hn any, argc any) any {
	if (alEqual(argc, 2) && alTruthy(xaStrIn(hn, "vec-append", "vec-push", "vec-take", "vec-drop"))) {
		return true
	} else if (alEqual(argc, 3) && alEqual(hn, "vec-sub")) {
		return true
	} else if (alEqual(argc, 1) && alEqual(hn, "vec-tail")) {
		return true
	} else {
		return nil
	}
}

// Checks whether a closed-union member list consists solely of one vector family, returning `(fam elem nil nil)`.
func xaVluOrVecInfo(ms any, subst any, fam any, elem any) any {
	if (ms == nil) {
		if (fam == nil) {
			return alSym("bad")
		} else {
			return []any{fam, elem, nil, nil}
		}
	} else {
		mi := xaVluVecInfo(xaGtypDeref(alHead(ms), subst), subst)
		if (!pairp(mi)) {
			return alSym("bad")
		} else if (fam == nil) {
			return xaVluOrVecInfo(alTail(ms), subst, nth(0, mi), nth(1, mi))
		} else if (!(alEqual(fam, nth(0, mi)))) {
			return alSym("bad")
		} else {
			e1 := func() any {
				if alEqual(elem, nth(1, mi)) {
					return elem
				} else if ((!(elem == nil)) &&
					(!(nth(1, mi) == nil)) &&
					(alTruthy(xaGtypSubstStrictP(subst)) ||
						alTruthy(xaGtypAnyTypedPidP([]any{elem, nth(1, mi)}, subst)) ||
						alTruthy(xaGtypTypeHasEffP([]any{elem, nth(1, mi)})) ||
						alTruthy(xaGtypAnyNegP([]any{elem, nth(1, mi)}, subst)))) {
					return xaGtypMkOr(xaGtypResolveList([]any{elem, nth(1, mi)}, subst, nil))
				} else {
					return nil
				}
			}()
			return xaVluOrVecInfo(alTail(ms), subst, fam, e1)
		}
	}
}

// Classifies a dereferenced operand for the six vector builtins into `(list fam elem len empty-p)`,
// `'unk` (gradual/open UV), `'err` (bottom), or `'bad` (provably non-vector).
func xaVluVecInfo(t0 any, subst any) any {
	if (t0 == nil) {
		return alSym("unk")
	} else if alEqual(t0, "__err__") {
		return alSym("err")
	} else if (pairp(t0) && alEqual(alHead(t0), "uv")) {
		return alSym("unk")
	} else if alTruthy(xaGtypVnP(t0)) {
		vl := xaVluDerefLen(nth(3, t0), subst)
		return []any{
			nth(1, t0),
			nth(2, t0),
			vl,
			(alEqual(nth(1, t0), "vec") && (nth(2, t0) == nil) && alEqual(vl, 0)),
		}
	} else if alEqual(t0, "vec") {
		return []any{"vec", nil, nil, nil}
	} else if alTruthy(xaVecnPackedKindP(t0)) {
		return []any{t0, xaVecnPackedElem(t0), nil, nil}
	} else if (pairp(t0) &&
		alEqual(alHead(t0), "g") &&
		alEqual(nth(1, t0), "vec") &&
		alEqual(xaListLen(nth(2, t0)), 1)) {
		ll := xaGtypVecLitLen(t0)
		return []any{"vec", alHead(nth(2, t0)), ll, alEq(xaNthSafe(3, t0), alSym("empty"))}
	} else if (pairp(t0) && alEqual(alHead(t0), "h") && alEqual(nth(1, t0), "vec")) {
		ls := xaNthSafe(2, t0)
		return []any{
			"vec",
			func() any { if pairp(ls) { return xaVluTupleElem(ls, subst) }; return nil }(),
			func() any { if pairp(ls) { return xaListLen(ls) }; return nil }(),
			nil,
		}
	} else if (pairp(t0) && alEqual(alHead(t0), "g") && alEqual(nth(1, t0), "tuple")) {
		es := nth(2, t0)
		return []any{"vec", xaVluTupleElem(es, subst), xaListLen(es), (es == nil)}
	} else if (pairp(t0) && alEqual(alHead(t0), "tp") && alEqual(xaGtypTpRefKind(t0), "vec")) {
		return []any{"vec", nil, nil, nil}
	} else if alTruthy(xaGtypOrP(t0)) {
		return xaVluOrVecInfo(nth(1, t0), subst, nil, nil)
	} else {
		return alSym("bad")
	}
}

// Common element type of a tuple or heterogeneous vector when all slots agree nominally, closing to `(or ...)`
// under `--strict-types` or when slots carry typed pids/effects/negative obligations, else `nil`.
func xaVluTupleElem(es any, subst any) any {
	if (es == nil) {
		return nil
	} else {
		same := xaVluTupleElemLoop(alTail(es), xaGtypDeref(alHead(es), subst), subst)
		if (!(same == nil)) {
			return same
		} else if (alTruthy(xaGtypSubstStrictP(subst)) ||
			alTruthy(xaGtypAnyTypedPidP(es, subst)) ||
			alTruthy(xaGtypTypeHasEffP(es)) ||
			alTruthy(xaGtypAnyNegP(es, subst))) {
			return xaGtypMkOr(xaGtypResolveList(es, subst, nil))
		} else {
			return nil
		}
	}
}

// Worker of `xa-vlu-tuple-elem`.
func xaVluTupleElemLoop(es any, e0 any, subst any) any {
	if (es == nil) {
		return e0
	} else if alEqual(xaGtypDeref(alHead(es), subst), e0) {
		return xaVluTupleElemLoop(alTail(es), e0, subst)
	} else {
		return nil
	}
}

// Builds a length-indexed vector type when `len` is valid and non-negativity is entailed, else unindexed.
func xaVluMkVecRes(fam any, elem any, len_2 any, facts any) any {
	if ((!(len_2 == nil)) && alTruthy(xaVlinNonnegP(len_2, facts))) {
		return xaGtypMkVnK(fam, elem, len_2, alSym("inf"))
	} else if (!(alEqual(fam, "vec"))) {
		return fam
	} else if (elem == nil) {
		return "vec"
	} else {
		return []any{"g", "vec", []any{elem}}
	}
}

// Unifies two `"vec"` element types nominally and invariantly for `vec-append`, returning `(elem . dyn')`.
func xaVluElemUnifyNom(e1 any, e2 any, empty1 any, empty2 any, state any, dyn any) any {
	d1 := xaGtypDeref(e1, alHead(dyn))
	d2 := xaGtypDeref(e2, alHead(dyn))
	if (alTruthy(empty1) && (d1 == nil)) {
		return alCons(d2, dyn)
	} else if (alTruthy(empty2) && (d2 == nil)) {
		return alCons(d1, dyn)
	} else if ((d1 == nil) && (d2 == nil)) {
		return alCons(nil, dyn)
	} else if (d1 == nil) {
		if alTruthy(xaGtypEffClaimNegP(d2, alHead(dyn))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), ": argument to vec-append cannot erase effect obligation")))
		} else {
			return alCons(nil, dyn)
		}
	} else if (d2 == nil) {
		if alTruthy(xaGtypEffClaimNegP(d1, alHead(dyn))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), ": argument to vec-append cannot erase effect obligation")))
		} else {
			return alCons(nil, dyn)
		}
	} else {
		u1 := xaGtypUnifyOne(d1, d2, dyn)
		if (alHead(u1) == nil) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to vec-append element type mismatch: ", alCat(xaGtypFmtEval(d1, alHead(dyn), nil), alCat(" vs ", xaGtypFmtEval(d2, alHead(dyn), nil)))))))
		} else {
			dyn1 := alTail(u1)
			u2 := xaGtypUnifyOne(d2, d1, dyn1)
			if (alTruthy(alHead(u2)) && alTruthy(xaGtypInvEqLoop([]any{alCons(d1, d2)}, alHead(alTail(u2))))) {
				dyn2 := alTail(u2)
				return alCons(xaGtypResolveEval(xaGtypBotKeep(d1, d2, alHead(dyn2)), alHead(dyn2), nil), dyn2)
			} else {
				panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to vec-append element type mismatch: ", alCat(xaGtypFmtEval(d1, alHead(dyn), nil), alCat(" vs ", xaGtypFmtEval(d2, alHead(dyn), nil)))))))
			}
		}
	}
}

// Types `(vec-append a b)` across all six vector families with nominal invariant element unification.
func xaVluEvalAppend(argVals any, state any, dyn any) any {
	subst := alHead(dyn)
	d1 := xaGtypDeref(nth(0, argVals), subst)
	d2 := xaGtypDeref(nth(1, argVals), subst)
	i1 := xaVluVecInfo(d1, subst)
	i2 := xaVluVecInfo(d2, subst)
	if alEq(i1, alSym("bad")) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to vec-append expected vector, got ", xaGtypFmtEval(d1, subst, nil)))))
	} else if alEq(i2, alSym("bad")) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to vec-append expected vector, got ", xaGtypFmtEval(d2, subst, nil)))))
	} else if ((!pairp(i1)) && (!pairp(i2))) {
		return alCons(func() any { if (alEq(i1, alSym("err")) || alEq(i2, alSym("err"))) { return "__err__" }; return nil }(), dyn)
	} else if (!pairp(i1)) {
		f2 := nth(0, i2)
		if (alEqual(f2, "vec") && alTruthy(xaGtypEffClaimNegP(nth(1, i2), subst))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), ": argument to vec-append cannot erase effect obligation")))
		} else {
			return alCons(func() any { if alEqual(f2, "vec") { return "vec" }; return f2 }(), dyn)
		}
	} else if (!pairp(i2)) {
		f1 := nth(0, i1)
		if (alEqual(f1, "vec") && alTruthy(xaGtypEffClaimNegP(nth(1, i1), subst))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), ": argument to vec-append cannot erase effect obligation")))
		} else {
			return alCons(func() any { if alEqual(f1, "vec") { return "vec" }; return f1 }(), dyn)
		}
	} else if (!(alEqual(nth(0, i1), nth(0, i2)))) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to vec-append expected ", alCat(nth(0, i1), alCat(", got ", xaGtypFmtEval(d2, subst, nil)))))))
	} else {
		fam := nth(0, i1)
		er := func() any { if alEqual(fam, "vec") { return xaVluElemUnifyNom(nth(1, i1), nth(1, i2), nth(3, i1), nth(3, i2), state, dyn) }; return alCons(nth(1, i1), dyn) }()
		dyn1 := alTail(er)
		l1 := nth(2, i1)
		l2 := nth(2, i2)
		lsum := func() any { if ((!(l1 == nil)) && (!(l2 == nil))) { return xaVlinAdd(l1, l2) }; return nil }()
		return alCons(xaVluMkVecRes(fam, alHead(er), lsum, xaVluFacts(alHead(dyn1))), dyn1)
	}
}

// Types `(vec-push v x)` across all six vector families, returning `(fam (+ L 1))` when `v` is indexed.
func xaVluEvalPush(argsOrig any, argVals any, state any, dyn any) any {
	subst := alHead(dyn)
	d0 := xaGtypDeref(nth(0, argVals), subst)
	tx := nth(1, argVals)
	info := xaVluVecInfo(d0, subst)
	if alEq(info, alSym("bad")) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to vec-push expected vector, got ", xaGtypFmtEval(d0, subst, nil)))))
	} else if (!pairp(info)) {
		_sl := xaGtypChkStrictLamArgs(argsOrig, nil, state, dyn)
		return alCons(func() any { if alEq(info, alSym("err")) { return "__err__" }; return nil }(), dyn)
	} else {
		fam := nth(0, info)
		elem := nth(1, info)
		len0 := nth(2, info)
		empty0 := nth(3, info)
		_sl := xaGtypChkStrictLamArgs(
			argsOrig,
			func() any { if (alEqual(fam, "vec") && (!(elem == nil))) { return []any{nil, elem} }; return nil }(),
			state,
			dyn,
		)
		er := xaVluPushChkElem(fam, elem, empty0, tx, state, dyn)
		dyn1 := alTail(er)
		l1 := func() any { if (len0 == nil) { return nil }; return xaVlinAdd(len0, 1) }()
		return alCons(xaVluMkVecRes(fam, alHead(er), l1, xaVluFacts(alHead(dyn1))), dyn1)
	}
}

// Checks the pushed element `tx` against `fam`/`elem`, returning `(result-elem . dyn')`.
func xaVluPushChkElem(fam any, elem any, empty0 any, tx any, state any, dyn any) any {
	dt := xaGtypDeref(tx, alHead(dyn))
	if (alEqual(fam, "f64-vec") || alEqual(fam, "f32-vec")) {
		ur := xaGtypCompatOne(tx, "num", dyn)
		if alTruthy(alHead(ur)) {
			return alCons("f64", alTail(ur))
		} else {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to vec-push expected num, got ", xaGtypFmtEval(tx, alHead(dyn), nil)))))
		}
	} else if (!(alEqual(fam, "vec"))) {
		ur := xaGtypCompatOne(tx, "i64", dyn)
		if alTruthy(alHead(ur)) {
			return alCons("i64", alTail(ur))
		} else {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to vec-push expected i64, got ", xaGtypFmtEval(tx, alHead(dyn), nil)))))
		}
	} else if (alTruthy(empty0) && (xaGtypDeref(elem, alHead(dyn)) == nil)) {
		return alCons(func() any { if alEqual(dt, "__err__") { return nil }; return dt }(), dyn)
	} else if (xaGtypDeref(elem, alHead(dyn)) == nil) {
		if alTruthy(xaGtypEffClaimNegP(tx, alHead(dyn))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), ": argument to vec-push cannot erase effect obligation")))
		} else {
			return alCons(nil, dyn)
		}
	} else {
		exp := xaGtypBotExp(tx, elem, alHead(dyn))
		ur := xaGtypCompatOne(tx, exp, dyn)
		if alTruthy(alHead(ur)) {
			dyn1 := alTail(ur)
			return alCons(xaGtypResolveEval(xaGtypBotKeep(tx, elem, alHead(dyn1)), alHead(dyn1), nil), dyn1)
		} else {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to vec-push expected ", alCat(xaGtypFmtEval(elem, alHead(dyn), nil), alCat(", got ", xaGtypFmtEval(tx, alHead(dyn), nil)))))))
		}
	}
}

// Verifies an index argument of `vec-sub`/`vec-take`/`vec-drop` fits `i64`.
func xaVluChkIdxArg(hn any, ta any, state any, dyn any) any {
	ur := xaGtypCompatOne(ta, "i64", dyn)
	if alTruthy(alHead(ur)) {
		return alTail(ur)
	} else {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" expected i64, got ", xaGtypFmtEval(ta, alHead(dyn), nil)))))))
	}
}

// Types `vec-sub`, `vec-take`, `vec-drop`, and `vec-tail`, returning an indexed slice length only
// when `0 <= lo`, `lo <= hi`, and `hi <= L` are all entailed under body facts.
func xaVluEvalSlice(hn any, argc any, argsOrig any, argVals any, env any, state any, dyn any) any {
	subst := alHead(dyn)
	d0 := xaGtypDeref(nth(0, argVals), subst)
	info := xaVluVecInfo(d0, subst)
	if alEq(info, alSym("bad")) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" expected vector, got ", xaGtypFmtEval(d0, subst, nil)))))))
	} else {
		dyn1 := func() any {
			if alEqual(hn, "vec-sub") {
				return xaVluChkIdxArg(hn, nth(2, argVals), state, xaVluChkIdxArg(hn, nth(1, argVals), state, dyn))
			} else if (alEqual(hn, "vec-take") || alEqual(hn, "vec-drop")) {
				return xaVluChkIdxArg(hn, nth(1, argVals), state, dyn)
			} else {
				return dyn
			}
		}()
		if (!pairp(info)) {
			return alCons(func() any { if alEq(info, alSym("err")) { return "__err__" }; return nil }(), dyn1)
		} else {
			fam := nth(0, info)
			elem := nth(1, info)
			vlen := nth(2, info)
			s1 := alHead(dyn1)
			facts := xaVluFacts(s1)
			lo := func() any {
				if alEqual(hn, "vec-sub") {
					return xaVluLenExpr(nth(1, argsOrig), env, state, s1)
				} else if alEqual(hn, "vec-take") {
					return 0
				} else if alEqual(hn, "vec-drop") {
					return xaVluLenExpr(nth(1, argsOrig), env, state, s1)
				} else {
					return 1
				}
			}()
			hi := func() any {
				if alEqual(hn, "vec-sub") {
					return xaVluLenExpr(nth(2, argsOrig), env, state, s1)
				} else if alEqual(hn, "vec-take") {
					return xaVluLenExpr(nth(1, argsOrig), env, state, s1)
				} else {
					return vlen
				}
			}()
			dres := func() any { if ((!(vlen == nil)) && (!(lo == nil)) && (!(hi == nil))) { return xaVlinSub(hi, lo) }; return nil }()
			dtop := func() any { if (dres == nil) { return nil }; return xaVlinSub(vlen, hi) }()
			ok := alAnd(
				(!(dres == nil)),
				func() any {
					return alAnd(
						(!(dtop == nil)),
						func() any {
							return alAnd(
								xaVlinNonnegP(lo, facts),
								func() any {
									return alAnd(xaVlinNonnegP(dres, facts), func() any { return xaVlinNonnegP(dtop, facts) })
								},
							)
						},
					)
				},
			)
			return alCons(xaVluMkVecRes(fam, elem, func() any { if alTruthy(ok) { return dres }; return nil }(), facts), dyn1)
		}
	}
}

// Dispatches the six Wave-T21 length-aware vector builtins in the generic checker. A `vecp`-refined type parameter
// operand (`("tp" a "vec")`, `xa-vlu-tp-operands`) holds elements nothing types here: one whose instance owes a
// negative effect obligation is refused as an element read of it is (`xa-vlu-tp-neg-chk`), and under
// `--strict-types` the result stays an opaque vector derived from the parameter, as `vec-set` keeps it, rather than a
// bare `vec`.
func xaVluEvalBi(hn any, argc any, argsOrig any, argVals any, env any, state any, dyn any) any {
	tps := xaVluTpOperands(hn, argc, argVals, alHead(dyn))
	_ng := xaVluTpNegChk(hn, tps, state, dyn)
	res := func() any {
		if (alEqual(hn, "vec-append") && alEqual(argc, 2)) {
			return xaVluEvalAppend(argVals, state, dyn)
		} else if (alEqual(hn, "vec-push") && alEqual(argc, 2)) {
			return xaVluEvalPush(argsOrig, argVals, state, dyn)
		} else {
			return xaVluEvalSlice(hn, argc, argsOrig, argVals, env, state, dyn)
		}
	}()
	if (pairp(tps) && alTruthy(alVecRef(state, 10)) && (!(alEqual(alHead(res), "__err__")))) {
		return alCons(xaGtypTpDerived(alHead(tps), "#vx", "vec"), alTail(res))
	} else {
		return res
	}
}

// The `vecp`-refined type parameter operands (`("tp" a "vec")`) of vector builtin `hn`: its receiver, and the second
// vector of `vec-append`.
func xaVluTpOperands(hn any, argc any, argVals any, subst any) any {
	d0 := xaGtypDeref(nth(0, argVals), subst)
	d1 := func() any { if (alEqual(hn, "vec-append") && alEqual(argc, 2)) { return xaGtypDeref(nth(1, argVals), subst) }; return nil }()
	r1 := func() any { if alTruthy(xaGtypVecTpP(d1)) { return []any{d1} }; return nil }()
	if alTruthy(xaGtypVecTpP(d0)) {
		return alCons(d0, r1)
	} else {
		return r1
	}
}

// Refuses vector builtin `hn` copying the elements of a type parameter operand of `tps` whose instance owes a negative
// effect obligation (`xa-gtyp-vecref-neg-chk`); returns t otherwise.
func xaVluTpNegChk(hn any, tps any, state any, dyn any) any {
	if (tps == nil) {
		return true
	} else {
		_r := xaGtypVecrefNegChk(hn, alHead(tps), nil, state, alCons(nil, dyn))
		return xaVluTpNegChk(hn, alTail(tps), state, dyn)
	}
}

// Maps a mono-checker type code to its vector family string, `'unk`, or `'bad`.
func xaVluMonoVecKind(t0 any) any {
	if (alEqual(t0, 0) || alEqual(t0, "__err__")) {
		return alSym("unk")
	} else if alTruthy(xaTypIsVecnP(t0)) {
		return xaTypVecnKind(t0)
	} else if alTruthy(xaTypIsTupP(t0)) {
		return "vec"
	} else if (stringp(t0) && (alEqual(t0, "vec") || alTruthy(xaVecnPackedKindP(t0)))) {
		return t0
	} else if alTruthy(xaTypIsOptP(t0)) {
		return xaVluMonoVecKind(xaTypOptInner(t0))
	} else if (pairp(t0) && alEq(alHead(t0), alSym("opt"))) {
		return alSym("unk")
	} else if alTruthy(xaNormOrDescP(t0)) {
		return alSym("unk")
	} else {
		return alSym("bad")
	}
}

// Validates arguments of the six vector builtins in the default mono checker.
func xaVluMonoChkBi(hn any, argc any, args any, env any, state any) any {
	t0 := xaTypInferVal(nth(0, args), env, state)
	k0 := xaVluMonoVecKind(t0)
	if alEq(k0, alSym("bad")) {
		panic(alCat("Type error in ", alCat(alHead(state), alCat(": argument to ", alCat(hn, alCat(" expected vector, got ", xaTypName(t0)))))))
	} else if (alEqual(hn, "vec-append") && alEqual(argc, 2)) {
		t1 := xaTypInferVal(nth(1, args), env, state)
		k1 := xaVluMonoVecKind(t1)
		if alEq(k1, alSym("bad")) {
			panic(alCat("Type error in ", alCat(alHead(state), alCat(": argument to vec-append expected vector, got ", xaTypName(t1)))))
		} else if (stringp(k0) && stringp(k1) && (!(alEqual(k0, k1)))) {
			panic(alCat("Type error in ", alCat(alHead(state), alCat(": argument to vec-append expected ", alCat(k0, alCat(", got ", xaTypName(t1)))))))
		} else {
			return true
		}
	} else if (alEqual(hn, "vec-push") && alEqual(argc, 2)) {
		t1 := xaTypInferVal(nth(1, args), env, state)
		if (stringp(k0) &&
			(alEqual(k0, "f64-vec") || alEqual(k0, "f32-vec")) &&
			(!(alTruthy(xaTypCompatP(t1, "num"))))) {
			panic(alCat("Type error in ", alCat(alHead(state), alCat(": argument to vec-push expected num, got ", xaTypName(t1)))))
		} else if (stringp(k0) &&
			(!(alEqual(k0, "vec"))) &&
			(!(alEqual(k0, "f64-vec") || alEqual(k0, "f32-vec"))) &&
			(!(alTruthy(xaTypCompatP(t1, 1))))) {
			panic(alCat("Type error in ", alCat(alHead(state), alCat(": argument to vec-push expected i64, got ", xaTypName(t1)))))
		} else {
			return true
		}
	} else if (alEqual(hn, "vec-sub") && alEqual(argc, 3)) {
		t1 := xaTypInferVal(nth(1, args), env, state)
		t2 := xaTypInferVal(nth(2, args), env, state)
		if (!(alTruthy(xaTypCompatP(t1, 1)))) {
			panic(alCat("Type error in ", alCat(alHead(state), alCat(": argument to vec-sub expected i64, got ", xaTypName(t1)))))
		} else if (!(alTruthy(xaTypCompatP(t2, 1)))) {
			panic(alCat("Type error in ", alCat(alHead(state), alCat(": argument to vec-sub expected i64, got ", xaTypName(t2)))))
		} else {
			return true
		}
	} else if ((alEqual(hn, "vec-take") || alEqual(hn, "vec-drop")) && alEqual(argc, 2)) {
		t1 := xaTypInferVal(nth(1, args), env, state)
		if alTruthy(xaTypCompatP(t1, 1)) {
			return true
		} else {
			panic(alCat("Type error in ", alCat(alHead(state), alCat(": argument to ", alCat(hn, alCat(" expected i64, got ", xaTypName(t1)))))))
		}
	} else {
		return true
	}
}

