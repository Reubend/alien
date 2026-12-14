// [Alien pure view (go) | 126 fns, 0 structs | 0 effectful]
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
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}

// Binds every unbound unification variable inside expected type `t2` to a fresh unforgeable opaque rigid type
// `("tp" (nil . "#ap:<gid>"))` rather than gradual `any`, so a `--strict-types` `apply` mismatch on a rigid or
// heterogeneous argument never erases the callee's return type into `any` and never collides with user names.
func xaGtypAbsorbOpaqueDeep(t2 any, dyn any) any {
	return xaGtypAbsorbOpaqueLoop([]any{t2}, alHead(dyn), alTail(dyn), 0)
}

// Worker of `xa-gtyp-absorb-opaque-deep` over a worklist of type terms (bounded by 4x `xa-gtyp-size-lim` nodes).
func xaGtypAbsorbOpaqueLoop(stk any, subst any, gid any, n any) any {
	if (stk == nil) {
		return alCons(subst, gid)
	} else {
		_c := xaGtypSizeChk(n, (4 * xaGtypSizeLim()))
		t0 := xaGtypDeref(alHead(stk), subst)
		rem := alTail(stk)
		if (pairp(t0) == nil) {
			return xaGtypAbsorbOpaqueLoop(rem, subst, gid, (n + 1))
		} else if alEqual(alHead(t0), "uv") {
			return xaGtypAbsorbOpaqueLoop(
				rem,
				xaAvlPut(xaGtypUvKey(nth(1, t0)), []any{"tp", alCons(nil, alCat("#ap:", alStr(gid)))}, subst),
				(gid + 1),
				(n + 1),
			)
		} else if (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m")) {
			lits := xaNthSafe(3, t0)
			return xaGtypAbsorbOpaqueLoop(
				xaRevPrepend(
					nth(2, t0),
					func() any { if pairp(lits) { return xaRevPrepend(lits, rem) }; return rem }(),
				),
				subst,
				gid,
				(n + 1),
			)
		} else if alEqual(alHead(t0), "fn") {
			return xaGtypAbsorbOpaqueLoop(alCons(nth(2, t0), xaRevPrepend(nth(1, t0), rem)), subst, gid, (n + 1))
		} else if alEqual(alHead(t0), "h") {
			lits := xaNthSafe(2, t0)
			return xaGtypAbsorbOpaqueLoop(
				func() any { if pairp(lits) { return xaRevPrepend(lits, rem) }; return rem }(),
				subst,
				gid,
				(n + 1),
			)
		} else if (alEqual(alHead(t0), "or") || alEqual(alHead(t0), "values")) {
			return xaGtypAbsorbOpaqueLoop(xaRevPrepend(nth(1, t0), rem), subst, gid, (n + 1))
		} else if alEqual(alHead(t0), "?") {
			return xaGtypAbsorbOpaqueLoop(alCons(nth(1, t0), rem), subst, gid, (n + 1))
		} else if alEqual(alHead(t0), "u") {
			return xaGtypAbsorbOpaqueLoop(alCons(nth(1, t0), alCons(nth(2, t0), rem)), subst, gid, (n + 1))
		} else if alEqual(alHead(t0), "vn") {
			return xaGtypAbsorbOpaqueLoop(alCons(nth(2, t0), rem), subst, gid, (n + 1))
		} else {
			return xaGtypAbsorbOpaqueLoop(rem, subst, gid, (n + 1))
		}
	}
}

// Formats a rigid `"tp"` identifier: user names are strings, while derived opaque identifiers are `(root . path)` pairs
// rendered in angle brackets (`<a#0>`, `<#ap:2>`) so diagnostics never visually alias user type-parameter names.
func xaGtypTpFmtName(nm any) any {
	if stringp(nm) {
		return nm
	} else if pairp(nm) {
		return alCat("<", alCat(func() any { if stringp(alHead(nm)) { return alCat(alHead(nm), alTail(nm)) }; return alTail(nm) }(), ">"))
	} else {
		return "?"
	}
}

// Extracts the root user type-parameter name from a rigid `"tp"` identifier (`("a" . "#0#v")` -> `"a"`, `"a"` -> `"a"`),
// so effect-carrying marks in `" ?efftp"` apply to values unpacked from a refined rigid type parameter.
func xaGtypTpRootName(nm any) any {
	if pairp(nm) {
		if stringp(alHead(nm)) {
			return alHead(nm)
		} else {
			return ""
		}
	} else if stringp(nm) {
		return nm
	} else {
		return ""
	}
}

// True when `t0` names a user struct or ADT in `" ?pidnoms"` whose declared fields transitively carry a typed `(pid M)`.
func xaGtypNomPidP(t0 any, subst any) any {
	tbl := func() any { if (subst == nil) { return nil }; return alGet(subst, " ?pidnoms") }()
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

// `st0` with its typed-pid nominal table (`xa-gtyp-pid-noms` over `keys`) stored under `" ?pidnoms"` when non-empty.
func xaGtypWithPidNoms(keys any, st0 any) any {
	tbl := xaGtypPidNoms(keys, st0)
	if (tbl == nil) {
		return st0
	} else {
		return alPut(st0, " ?pidnoms", tbl)
	}
}

// Least-fixpoint table (`name -> t`) of user structs/ADTs whose declared fields transitively carry a typed `(pid M)`.
func xaGtypPidNoms(keys any, st0 any) any {
	decls := xaGtypClaimDecls(keys, st0, nil)
	if (decls == nil) {
		return nil
	} else {
		return xaGtypPidFix(decls, nil)
	}
}

// Fixpoint loop of `xa-gtyp-pid-noms`; terminates in at most one pass per declaration (cycle-safe on recursive nominals).
func xaGtypPidFix(decls any, tbl any) any {
	r := xaGtypPidPass(decls, tbl, nil, nil)
	if alTruthy(nth(0, r)) {
		return xaGtypPidFix(nth(2, r), nth(1, r))
	} else {
		return tbl
	}
}

// One pass of `xa-gtyp-pid-fix`, returning `(moved-p tbl pending)`.
func xaGtypPidPass(decls any, tbl any, moved any, pend any) any {
	if (decls == nil) {
		return []any{moved, tbl, pend}
	} else {
		d := alHead(decls)
		s0 := xaAvlPut(" ?pidnoms", tbl, nil)
		if alTruthy(xaGtypAnyTypedPidP(alTail(d), s0)) {
			return xaGtypPidPass(alTail(decls), xaAvlPut(alHead(d), true, tbl), true, pend)
		} else {
			return xaGtypPidPass(alTail(decls), tbl, moved, alCons(d, pend))
		}
	}
}

// True when `t0` names a user struct or ADT in `" ?fnnoms"` whose declared fields transitively carry a function type.
func xaGtypNomFnP(t0 any, subst any) any {
	tbl := func() any { if (subst == nil) { return nil }; return alGet(subst, " ?fnnoms") }()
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

// `st0` with its function-carrying nominal table (`xa-gtyp-fn-noms` over `keys`) stored under `" ?fnnoms"` when non-empty.
func xaGtypWithFnNoms(keys any, st0 any) any {
	tbl := xaGtypFnNoms(keys, st0)
	if (tbl == nil) {
		return st0
	} else {
		return alPut(st0, " ?fnnoms", tbl)
	}
}

// Least-fixpoint table (`name -> t`) of user structs/ADTs whose declared fields transitively carry a `fn` type.
func xaGtypFnNoms(keys any, st0 any) any {
	decls := xaGtypClaimDecls(keys, st0, nil)
	if (decls == nil) {
		return nil
	} else {
		return xaGtypFnFix(decls, nil)
	}
}

// Fixpoint loop of `xa-gtyp-fn-noms`; terminates in at most one pass per declaration (cycle-safe on recursive nominals).
func xaGtypFnFix(decls any, tbl any) any {
	r := xaGtypFnPass(decls, tbl, nil, nil)
	if alTruthy(nth(0, r)) {
		return xaGtypFnFix(nth(2, r), nth(1, r))
	} else {
		return tbl
	}
}

// One pass of `xa-gtyp-fn-fix`, returning `(moved-p tbl pending)`.
func xaGtypFnPass(decls any, tbl any, moved any, pend any) any {
	if (decls == nil) {
		return []any{moved, tbl, pend}
	} else {
		d := alHead(decls)
		s0 := xaAvlPut(" ?fnnoms", tbl, nil)
		if alTruthy(xaGtypAnyFnP(alTail(d), s0)) {
			return xaGtypFnPass(alTail(decls), xaAvlPut(alHead(d), true, tbl), true, pend)
		} else {
			return xaGtypFnPass(alTail(decls), tbl, moved, alCons(d, pend))
		}
	}
}

// True when any type term in `ts` contains a function type (directly or inside a nominal's fields).
func xaGtypAnyFnP(ts any, subst any) any {
	if (ts == nil) {
		return nil
	} else if alTruthy(xaGtypTypeHasFnP(alHead(ts), subst)) {
		return true
	} else {
		return xaGtypAnyFnP(alTail(ts), subst)
	}
}

// Explicit-stack walk testing whether any dereferenced node of a type term is a function type or a nominal carrying one.
func xaGtypTypeHasFnLoop(stk any, subst any) any {
	if (stk == nil) {
		return nil
	} else {
		d := xaGtypDeref(alHead(stk), subst)
		rem := alTail(stk)
		if (d == nil) {
			return xaGtypTypeHasFnLoop(rem, subst)
		} else if stringp(d) {
			if alTruthy(xaGtypNomFnP(d, subst)) {
				return true
			} else {
				return xaGtypTypeHasFnLoop(rem, subst)
			}
		} else if (!pairp(d)) {
			return xaGtypTypeHasFnLoop(rem, subst)
		} else if alEqual(alHead(d), "fn") {
			return true
		} else if (alEqual(alHead(d), "g") || alEqual(alHead(d), "m")) {
			if alTruthy(xaGtypNomFnP(d, subst)) {
				return true
			} else {
				s1 := xaRevPrepend(nth(2, d), rem)
				lits := xaNthSafe(3, d)
				s2 := func() any { if pairp(lits) { return xaRevPrepend(lits, s1) }; return s1 }()
				return xaGtypTypeHasFnLoop(s2, subst)
			}
		} else if alEqual(alHead(d), "h") {
			lits := xaNthSafe(2, d)
			return xaGtypTypeHasFnLoop(
				func() any { if pairp(lits) { return xaRevPrepend(lits, rem) }; return rem }(),
				subst,
			)
		} else if (alEqual(alHead(d), "?") && pairp(alTail(d))) {
			return xaGtypTypeHasFnLoop(alCons(nth(1, d), rem), subst)
		} else if alTruthy(xaGtypOrP(d)) {
			return xaGtypTypeHasFnLoop(xaRevPrepend(nth(1, d), rem), subst)
		} else if alTruthy(xaGtypVnP(d)) {
			return xaGtypTypeHasFnLoop(alCons(nth(2, d), rem), subst)
		} else if (alEqual(alHead(d), "u") && pairp(alTail(alTail(d)))) {
			return xaGtypTypeHasFnLoop(alCons(nth(1, d), alCons(nth(2, d), rem)), subst)
		} else if (alEqual(alHead(d), "values") && pairp(alTail(d))) {
			return xaGtypTypeHasFnLoop(xaRevPrepend(nth(1, d), rem), subst)
		} else {
			return xaGtypTypeHasFnLoop(rem, subst)
		}
	}
}

// True iff type term `t0` contains a `fn` type directly or inside a container or user nominal's declared fields.
func xaGtypTypeHasFnP(t0 any, subst any) any {
	d := xaGtypDeref(t0, subst)
	if (d == nil) {
		return nil
	} else if stringp(d) {
		return xaGtypNomFnP(d, subst)
	} else if (!pairp(d)) {
		return nil
	} else {
		return xaGtypTypeHasFnLoop([]any{d}, subst)
	}
}

// True when `t0` names a user struct or ADT in `" ?ntnoms"` whose declared fields transitively carry a newtype.
func xaGtypNomNtP(t0 any, st0 any) any {
	tbl := func() any { if (st0 == nil) { return nil }; return xaSbGetVal(" ?ntnoms", st0) }()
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

// `st0` with its newtype-carrying nominal table (`xa-gtyp-nt-noms` over `keys`) stored under `" ?ntnoms"` when non-empty.
func xaGtypWithNtNoms(keys any, st0 any) any {
	if (xaNteNeededP(st0) == nil) {
		return st0
	} else {
		tbl := xaGtypNtNoms(keys, st0)
		if (tbl == nil) {
			return st0
		} else {
			return alPut(st0, " ?ntnoms", tbl)
		}
	}
}

// Least-fixpoint table (`name -> t`) of user structs/ADTs whose declared fields transitively carry a nominal newtype.
func xaGtypNtNoms(keys any, st0 any) any {
	decls := xaGtypClaimDecls(keys, st0, nil)
	if (decls == nil) {
		return nil
	} else {
		return xaGtypNtFix(decls, nil, st0)
	}
}

// Fixpoint loop of `xa-gtyp-nt-noms`; terminates in at most one pass per declaration (cycle-safe on recursive nominals).
func xaGtypNtFix(decls any, tbl any, st0 any) any {
	r := xaGtypNtPass(decls, tbl, st0, nil, nil)
	if alTruthy(nth(0, r)) {
		return xaGtypNtFix(nth(2, r), nth(1, r), st0)
	} else {
		return tbl
	}
}

// One pass of `xa-gtyp-nt-fix`, returning `(moved-p tbl pending)`.
func xaGtypNtPass(decls any, tbl any, st0 any, moved any, pend any) any {
	if (decls == nil) {
		return []any{moved, tbl, pend}
	} else {
		d := alHead(decls)
		st1 := func() any { if (tbl == nil) { return st0 }; return alPut(st0, " ?ntnoms", tbl) }()
		if alTruthy(xaGtypAnyNtP(alTail(d), st1)) {
			return xaGtypNtPass(alTail(decls), xaAvlPut(alHead(d), true, tbl), st0, true, pend)
		} else {
			return xaGtypNtPass(alTail(decls), tbl, st0, moved, alCons(d, pend))
		}
	}
}

// True when any type term in `ts` contains a nominal newtype (directly or inside a nominal's declared fields).
func xaGtypAnyNtP(ts any, st0 any) any {
	if (ts == nil) {
		return nil
	} else if alTruthy(xaGtypTypeHasNtP(alHead(ts), st0, nil)) {
		return true
	} else {
		return xaGtypAnyNtP(alTail(ts), st0)
	}
}

// Explicit-stack walk testing whether any dereferenced node of a type term is an erased newtype (`nt:` code,
// generic newtype application, or a user nominal whose declared fields transitively carry a newtype).
func xaGtypTypeHasNtLoop(stk any, st0 any, subst any) any {
	if (stk == nil) {
		return nil
	} else {
		d := xaGtypDeref(alHead(stk), subst)
		rem := alTail(stk)
		if (d == nil) {
			return xaGtypTypeHasNtLoop(rem, st0, subst)
		} else if stringp(d) {
			if (alTruthy(xaNtCodeP(d)) || alTruthy(xaGtypNomNtP(d, st0))) {
				return true
			} else {
				return xaGtypTypeHasNtLoop(rem, st0, subst)
			}
		} else if (!pairp(d)) {
			return xaGtypTypeHasNtLoop(rem, st0, subst)
		} else if (alEqual(alHead(d), "g") || alEqual(alHead(d), "m")) {
			if ((stringp(nth(1, d)) && (!(xaNtRep(nth(1, d), st0) == nil))) || alTruthy(xaGtypNomNtP(d, st0))) {
				return true
			} else {
				s1 := xaRevPrepend(nth(2, d), rem)
				lits := xaNthSafe(3, d)
				s2 := func() any { if pairp(lits) { return xaRevPrepend(lits, s1) }; return s1 }()
				return xaGtypTypeHasNtLoop(s2, st0, subst)
			}
		} else if alEqual(alHead(d), "h") {
			lits := xaNthSafe(2, d)
			return xaGtypTypeHasNtLoop(
				func() any { if pairp(lits) { return xaRevPrepend(lits, rem) }; return rem }(),
				st0,
				subst,
			)
		} else if (alEqual(alHead(d), "?") && pairp(alTail(d))) {
			return xaGtypTypeHasNtLoop(alCons(nth(1, d), rem), st0, subst)
		} else if alTruthy(xaGtypOrP(d)) {
			return xaGtypTypeHasNtLoop(xaRevPrepend(nth(1, d), rem), st0, subst)
		} else if alTruthy(xaGtypVnP(d)) {
			return xaGtypTypeHasNtLoop(alCons(nth(2, d), rem), st0, subst)
		} else if (alEqual(alHead(d), "u") && pairp(alTail(alTail(d)))) {
			return xaGtypTypeHasNtLoop(alCons(nth(1, d), alCons(nth(2, d), rem)), st0, subst)
		} else if (alEqual(alHead(d), "fn") && pairp(alTail(alTail(d)))) {
			return xaGtypTypeHasNtLoop(alCons(nth(2, d), xaRevPrepend(nth(1, d), rem)), st0, subst)
		} else if (alEqual(alHead(d), "values") && pairp(alTail(d))) {
			return xaGtypTypeHasNtLoop(xaRevPrepend(nth(1, d), rem), st0, subst)
		} else {
			return xaGtypTypeHasNtLoop(rem, st0, subst)
		}
	}
}

// True iff type term `t0` contains a nominal newtype anywhere inside it (directly or inside a user nominal's
// declared fields; O(1) nil when the module declares no newtypes).
func xaGtypTypeHasNtP(t0 any, st0 any, subst any) any {
	if (xaNteNeededP(st0) == nil) {
		return nil
	} else {
		d := xaGtypDeref(t0, subst)
		if (d == nil) {
			return nil
		} else if stringp(d) {
			return alOr(xaNtCodeP(d), func() any { return xaGtypNomNtP(d, st0) })
		} else if (!pairp(d)) {
			return nil
		} else {
			return xaGtypTypeHasNtLoop([]any{d}, st0, subst)
		}
	}
}

// True when any type term in `ts` contains a nominal newtype under substitution `subst`.
func xaGtypAnyNtSubstP(ts any, st0 any, subst any) any {
	if (ts == nil) {
		return nil
	} else if alTruthy(xaGtypTypeHasNtP(alHead(ts), st0, subst)) {
		return true
	} else {
		return xaGtypAnyNtSubstP(alTail(ts), st0, subst)
	}
}

// True under `--strict-types` when either side of an incompatible join carries a nominal newtype, so the join
// closes to `(or d1 d2)` instead of widening to gradual `any` (`ja`) and silently forging erased newtypes.
func xaGtypStrictNtSplitP(d1 any, d2 any, subst any) any {
	return alAnd(
		xaGtypSubstStrictP(subst),
		func() any {
			return func() any {
				st0 := xaSbGetVal(" ?st0", subst)
				return alAnd(
					(!(st0 == nil)),
					func() any {
						return alOr(xaGtypTypeHasNtP(d1, st0, subst), func() any { return xaGtypTypeHasNtP(d2, st0, subst) })
					},
				)
			}()
		},
	)
}

// True under `--strict-types` when any slot type in `ts` carries a nominal newtype.
func xaGtypStrictAnyNtP(ts any, subst any) any {
	return alAnd(
		xaGtypSubstStrictP(subst),
		func() any {
			return func() any {
				st0 := xaSbGetVal(" ?st0", subst)
				return alAnd((!(st0 == nil)), func() any { return xaGtypAnyNtSubstP(ts, st0, subst) })
			}()
		},
	)
}

// True under `--strict-types` when type `r` carries a typed `(pid M)`, nominal newtype, or function type that
// container/control-flow lookups must preserve instead of erasing to gradual `any`.
func xaGtypStrictKeepValP(r any, subst any) any {
	return alAnd(
		xaGtypSubstStrictP(subst),
		func() any {
			return alOr(
				xaGtypTypeHasTypedPidP(r, subst),
				func() any {
					return alOr(xaGtypStrictAnyNtP([]any{r}, subst), func() any { return xaGtypTypeHasFnP(r, subst) })
				},
			)
		},
	)
}

// True under `--strict-types` when any type in `ts` carries a typed `(pid M)`, nominal newtype, or function type.
func xaGtypStrictAnyKeepP(ts any, subst any) any {
	return alAnd(
		xaGtypSubstStrictP(subst),
		func() any {
			return alOr(
				xaGtypAnyTypedPidP(ts, subst),
				func() any {
					return alOr(xaGtypStrictAnyNtP(ts, subst), func() any { return xaGtypAnyFnP(ts, subst) })
				},
			)
		},
	)
}

// Extracts `(keys . vals)` from a list of pair types `("g" "pair" (K V))`, returning nil if any element is not a 2-slot pair.
func xaGtypPairListKvs(xs any, subst any, ks any, vs any) any {
	if (xs == nil) {
		return alCons(reverse(ks), reverse(vs))
	} else {
		d := xaGtypDeref(alHead(xs), subst)
		if (pairp(d) &&
			alEqual(alHead(d), "g") &&
			alEqual(nth(1, d), "pair") &&
			alEqual(xaListLen(nth(2, d)), 2)) {
			return xaGtypPairListKvs(
				alTail(xs),
				subst,
				alCons(nth(0, nth(2, d)), ks),
				alCons(nth(1, nth(2, d)), vs),
			)
		} else {
			return nil
		}
	}
}

// Under `--strict-types`, types `(map-from-pairs xs)` on a heterogeneous pair list `("h" "list" lits)` by closing
// the key and value unions into `(map K V)` instead of erasing to untyped `map`; returns nil when elements are not pairs.
func xaGtypMapFromPairsHlist(lits any, state any, dyn any) any {
	kvs := xaGtypPairListKvs(lits, alHead(dyn), nil, nil)
	if (kvs == nil) {
		return nil
	} else {
		kr := xaGtypCloseOrJoin(alHead(kvs), state, dyn)
		vr := xaGtypCloseOrJoin(alTail(kvs), state, alTail(kr))
		return alCons([]any{"g", "map", []any{alHead(kr), alHead(vr)}}, alTail(vr))
	}
}

// Joins two bare type names `d1` and `d2`, closing incompatible newtype joins to `(or d1 d2)` under `--strict-types`.
func xaGtypJoinStrsStrict(d1 any, d2 any, subst any) any {
	jr := xaGtypJoinStrs(d1, d2)
	if ((jr == nil) && alTruthy(xaGtypStrictNtSplitP(d1, d2, subst))) {
		return xaGtypMkOrIn([]any{d1, d2}, subst)
	} else {
		return xaGtypJoinKeepNeg(jr, d1, d2, subst)
	}
}

// Returns the flow-refined kind string of a refined rigid type parameter `("tp" name kind)`, else `nil`.
func xaGtypTpRefKind(tp any) any {
	if (pairp(tp) && alEqual(alHead(tp), "tp") && stringp(xaNthSafe(2, tp))) {
		return nth(2, tp)
	} else {
		return nil
	}
}

// Builds an unforgeable derived opaque identifier `(root . path)` (always a pair, never equal to any user type-parameter
// string) from rigid parameter `tp` and suffix `sfx`.
func xaGtypTpDeriveId(tp any, sfx any) any {
	nm := nth(1, tp)
	if pairp(nm) {
		return alCons(alHead(nm), alCat(alTail(nm), sfx))
	} else {
		return alCons(nm, sfx)
	}
}

// Builds an opaque rigid element type derived from rigid parameter `tp` and tag `sfx` (e.g. `"#0"`, `"#e"`, `"#v"`),
// keeping unpacked container elements and call results closed against `send`, `(pid M)`, and concrete forging.
func xaGtypTpElem(tp any, sfx any) any {
	return []any{"tp", xaGtypTpDeriveId(tp, sfx)}
}

// Builds a derived opaque container rigid type with flow-refined kind `rk` (e.g. `"vec"`, `"map"`, `"pair"`, `"pvec"`).
func xaGtypTpDerived(tp any, sfx any, rk any) any {
	return []any{"tp", xaGtypTpDeriveId(tp, sfx), rk}
}

// True when refined kind `rk` is a scalar, packed numeric vector, or verified-safe concrete struct/ADT that cannot
// carry an untyped `(pid M)` or closure payload, so directional upcasting and same-kind joins stay sound.
func xaGtypTpScalarRefP(rk any) any {
	return alAnd(
		stringp(rk),
		func() any {
			return alOr(
				xaStrIn(
					rk,
					"nil",
					"i64",
					"int",
					"num",
					"f64",
					"str",
					"sym",
					"slice",
					"strbuf",
					"ext-bytes",
					"mut-bytes",
					"i64-vec",
					"f64-vec",
					"f32-vec",
					"i32-vec",
					"u8-vec",
				),
				func() any {
					return xaTypIsStructP(rk)
				},
			)
		},
	)
}

// True when refined kind `rk` is a polymorphic container or callable (`pair`, `vec`, `map`, `pvec`, `future`, `fn`)
// whose unpacked elements/results must stay opaque rigid types rather than erasing to gradual `any`.
func xaGtypTpPolyRefP(rk any) any {
	return alAnd(
		stringp(rk),
		func() any {
			return xaStrIn(rk, "pair", "vec", "map", "pvec", "future", "fn")
		},
	)
}

// True when `d` is an opaque derived element `("tp" (root . path))` or a polymorphic container/callable-refined rigid
// parameter `("tp" a kind)`, whose incompatible branch joins must stay closed unions under `--strict-types`.
func xaGtypTpClosedJoinP(d any) any {
	return alAnd(
		pairp(d),
		func() any {
			return alAnd(
				alEqual(alHead(d), "tp"),
				func() any {
					return alOr(xaGtypTpPolyRefP(xaGtypTpRefKind(d)), func() any { return pairp(nth(1, d)) })
				},
			)
		},
	)
}

// Structural container view of a polymorphic refined rigid parameter `tp` against expected type `dk0`: under
// `--strict-types` (`strict-p`), binds open element variables to unforgeable opaque derived rigid types instead of
// absorbing `any`; in gradual mode, keeps `any` element slots for box-idiom parity (`"fn"` never upcasts to `(fn ...)`).
func xaGtypTpPolyView(tp any, dk0 any, strictP any) any {
	rk := xaGtypTpRefKind(tp)
	if alEqual(rk, "pair") {
		if (pairp(dk0) && alEqual(alHead(dk0), "g") && alEqual(nth(1, dk0), "pair")) {
			return []any{
				"g",
				"pair",
				func() any { if alTruthy(strictP) { return []any{xaGtypTpElem(tp, "#0"), xaGtypTpElem(tp, "#1")} }; return []any{nil, nil} }(),
			}
		} else {
			return []any{
				"g",
				"list",
				[]any{func() any { if alTruthy(strictP) { return xaGtypTpElem(tp, "#e") }; return nil }()},
			}
		}
	} else if alEqual(rk, "vec") {
		return []any{
			"g",
			"vec",
			[]any{func() any { if alTruthy(strictP) { return xaGtypTpElem(tp, "#e") }; return nil }()},
		}
	} else if alEqual(rk, "map") {
		return []any{
			"g",
			"map",
			func() any { if alTruthy(strictP) { return []any{xaGtypTpElem(tp, "#k"), xaGtypTpElem(tp, "#v")} }; return []any{nil, nil} }(),
		}
	} else if alEqual(rk, "pvec") {
		return []any{
			"g",
			"pvec",
			[]any{func() any { if alTruthy(strictP) { return xaGtypTpElem(tp, "#e") }; return nil }()},
		}
	} else if alEqual(rk, "future") {
		return []any{
			"g",
			"future",
			[]any{func() any { if alTruthy(strictP) { return xaGtypTpElem(tp, "#v") }; return nil }()},
		}
	} else {
		return nil
	}
}

// Join two function types `d1`/`d2`: rejects unequal arities under `--strict-types`, meets parameters contravariantly,
// joins effects, and continues on returns.
func xaGtypJoinFn(d1 any, d2 any, subst any, kstk any, dyn any, n1 any, strictP any) any {
	p1 := nth(1, d1)
	p2 := nth(1, d2)
	if (!(alEqual(xaListLen(p1), xaListLen(p2)))) {
		panic(alCat("Strict type error: branches join function types ", alCat(xaGtypFmtEval(d1, subst, nil), alCat(" and ", alCat(xaGtypFmtEval(d2, subst, nil), " with different arities")))))
	} else {
		je := xaGtypJoinEff(xaGtypFnEff(d1), xaGtypFnEff(d2))
		mp := xaGtypMeetParamList(p1, p2, dyn, nil)
		if (!(mp == nil)) {
			return xaGtypJoinEval(
				nth(2, d1),
				nth(2, d2),
				alCons([]any{2, alHead(mp), je}, kstk),
				alTail(mp),
				n1,
				strictP,
			)
		} else if alTruthy(xaGtypSubstStrictP(subst)) {
			panic(alCat("Strict type error: branches join function types ", alCat(xaGtypFmtEval(d1, subst, nil), alCat(" and ", alCat(xaGtypFmtEval(d2, subst, nil), " whose parameter types admit no common argument")))))
		} else {
			return xaGtypJoinCont(xaGtypJoinKeepNeg("fn", d1, d2, subst), kstk, dyn, n1, strictP)
		}
	}
}

// Explicit-stack verifier checking whether a concrete non-generic struct/ADT has only closed, pid-free,
// function-free, future-free, effect-free field types across nested nominals so compiler-generated `<base>-p` can
// soundly refine a rigid `("tp" a)` or `("tp" a "vec")` to `("tp" a "struct:<base>")`.
func xaGtypStructTpSafeLoop(stk any, st0 any, subst any, seen any, n any) any {
	if (stk == nil) {
		return true
	} else if (n > xaGtypSizeLim()) {
		return nil
	} else {
		t0 := xaGtypDeref(alHead(stk), subst)
		rem := alTail(stk)
		if ((t0 == nil) || alEqual(t0, "__err__") || alEqual(t0, "__het__")) {
			return nil
		} else if stringp(t0) {
			if alTruthy(xaStrIn(
				t0,
				"i64",
				"int",
				"num",
				"f64",
				"bool",
				"str",
				"sym",
				"slice",
				"strbuf",
				"ext-bytes",
				"mut-bytes",
				"nil",
				"i64-vec",
				"f64-vec",
				"f32-vec",
				"i32-vec",
				"u8-vec",
			)) {
				return xaGtypStructTpSafeLoop(rem, st0, subst, seen, (n + 1))
			} else if alTruthy(xaTypIsStructP(t0)) {
				nm := alSub(t0, 7, alLen(t0))
				if alTruthy(xaSbHasP(nm, seen)) {
					return xaGtypStructTpSafeLoop(rem, st0, subst, seen, (n + 1))
				} else if alTruthy(xaGtypNomClaimP(t0, subst)) {
					return nil
				} else {
					tm := func() any { if (st0 == nil) { return nil }; return xaSbGetVal(alCat(" ?typmeta:", nm), st0) }()
					if ((tm == nil) || (nth(0, tm) > 0)) {
						return nil
					} else {
						raws := func() any { if alTruthy(nth(3, tm)) { return xaDataVarsRawTypes(nth(2, tm), nil) }; return nth(2, tm) }()
						fts := xaGtypRawList(raws, nil, st0, nil)
						return xaGtypStructTpSafeLoop(xaRevPrepend(fts, rem), st0, subst, xaSbPut(nm, true, seen), (n + 1))
					}
				}
			} else {
				return nil
			}
		} else if (!pairp(t0)) {
			return nil
		} else if alEqual(alHead(t0), "?") {
			return xaGtypStructTpSafeLoop(alCons(nth(1, t0), rem), st0, subst, seen, (n + 1))
		} else if alTruthy(xaGtypOrP(t0)) {
			return xaGtypStructTpSafeLoop(xaRevPrepend(nth(1, t0), rem), st0, subst, seen, (n + 1))
		} else if alTruthy(xaGtypVnP(t0)) {
			return xaGtypStructTpSafeLoop(alCons(nth(2, t0), rem), st0, subst, seen, (n + 1))
		} else if (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m")) {
			nm := nth(1, t0)
			as := nth(2, t0)
			if alTruthy(xaStrIn(nm, "pid", "future")) {
				return nil
			} else if alTruthy(xaStrIn(nm, "list", "vec", "pvec", "map", "pair", "tuple")) {
				return xaGtypStructTpSafeLoop(xaRevPrepend(as, rem), st0, subst, seen, (n + 1))
			} else if alTruthy(xaGtypNomClaimP(t0, subst)) {
				return nil
			} else if alTruthy(xaSbHasP(nm, seen)) {
				return xaGtypStructTpSafeLoop(xaRevPrepend(as, rem), st0, subst, seen, (n + 1))
			} else {
				tm := func() any { if (st0 == nil) { return nil }; return xaSbGetVal(alCat(" ?typmeta:", nm), st0) }()
				if ((tm == nil) || alTruthy(xaGtypTparamsHasEffP(nth(1, tm))) || (xaListLen(as) < nth(0, tm))) {
					return nil
				} else {
					tmap := xaTaBindSubmap(nth(1, tm), as, nil)
					raws := func() any { if alTruthy(nth(3, tm)) { return xaDataVarsRawTypes(nth(2, tm), nil) }; return nth(2, tm) }()
					fts := xaGtypRawList(raws, tmap, st0, nil)
					return xaGtypStructTpSafeLoop(
						xaRevPrepend(fts, xaRevPrepend(as, rem)),
						st0,
						subst,
						xaSbPut(nm, true, seen),
						(n + 1),
					)
				}
			}
		} else {
			return nil
		}
	}
}

// Reports whether compiler-generated `<base>-p` may refine a rigid `("tp" a)` or `("tp" a "vec")` to
// `("tp" a "struct:<base>")`: `base` must be concrete (non-generic) with no effect claims, pids, closures,
// futures, `any`, or bare containers anywhere in its transitive layout.
func xaGtypStructTpNarrowOkP(base any, st0 any, subst any) any {
	return xaGtypStructTpSafeLoop([]any{alCat("struct:", base)}, st0, subst, nil, 0)
}

// Maps a non-`pid` 1-arg builtin type predicate to the flow-refined kind string stored on `("tp" a kind)`;
// returns `nil` for `pidp` (keeping `(pid M)` closed against generic erasure). `numberp` tests exact integers
// (fixnum or BigInt, excluding `f64`), so it refines rigid type parameters to `"int"`; only `fixnump` yields `"i64"`.
func xaGtypTpPredKind(bn any) any {
	if (alEqual(bn, "vecp") || alEqual(bn, "__xa_plain_vec_p")) {
		return "vec"
	} else if alEqual(bn, "pairp") {
		return "pair"
	} else if alEqual(bn, "stringp") {
		return "str"
	} else if alEqual(bn, "fixnump") {
		return "i64"
	} else if alEqual(bn, "integerp") {
		return "int"
	} else if alEqual(bn, "numberp") {
		return "int"
	} else if alEqual(bn, "f64p") {
		return "f64"
	} else if alEqual(bn, "symbolp") {
		return "sym"
	} else if alEqual(bn, "slicep") {
		return "slice"
	} else if alEqual(bn, "strbufp") {
		return "strbuf"
	} else if alEqual(bn, "ext-bytes-p") {
		return "ext-bytes"
	} else if alEqual(bn, "mut-bytes-p") {
		return "mut-bytes"
	} else if alEqual(bn, "i64-vecp") {
		return "i64-vec"
	} else if alEqual(bn, "f64-vecp") {
		return "f64-vec"
	} else if alEqual(bn, "f32-vecp") {
		return "f32-vec"
	} else if alEqual(bn, "i32-vecp") {
		return "i32-vec"
	} else if alEqual(bn, "u8-vecp") {
		return "u8-vec"
	} else if alEqual(bn, "pvecp") {
		return "pvec"
	} else if alEqual(bn, "mapp") {
		return "map"
	} else if alEqual(bn, "functionp") {
		return "fn"
	} else if alEqual(bn, "futurep") {
		return "future"
	} else {
		return nil
	}
}

// `--strict-types` closure of generic instantiation (rev sol2-r61 MED-2 & rev-1-r57 MED-3): unification binds a type
// variable on first sight and only checks later arguments gradually against it, so `(pick c (self) p)` with
// `p : (pid i64)` bound `a` to the bare `pid` of `(self)`, erasing the protocol of the result. When an argument
// carries a typed pid, every variable whose binding holds a bare `pid` where an argument supplies `(pid M)` (across
// containers, `fn`, `tuple`/`vec`, `or`, `values`, and `(? ...)`) is rebound to their strict join (the typed protocol
// wins, as in container and branch joins), and the call is re-checked under the new bindings, so two different
// protocols meeting through `(self)` are rejected as they are in any other argument order.
func xaGtypStrictPidFix(hn any, args any, exps any, state any, dyn any) any {
	if (alTruthy(alVecRef(state, 10)) && alTruthy(xaGtypAnyTypedPidP(args, alHead(dyn)))) {
		rb := xaGtypStrictPidRebindLoop(reverse(xaGtypPushPairs(args, exps, nil)), dyn, 0, nil)
		if (alHead(rb) == nil) {
			return dyn
		} else {
			dyn1 := alTail(rb)
			dyn1r := alCons(xaAvlPut(" ?spid_rechk", true, alHead(dyn1)), alTail(dyn1))
			r := xaGtypArgPairsFit(args, exps, dyn1r, 0)
			if (alHead(r) < 0) {
				return alCons(xaAvlPut(" ?spid_rechk", nil, alHead(alTail(r))), alTail(alTail(r)))
			} else {
				return xaGtypChkArgPairsRaise(hn, args, exps, state, dyn1r)
			}
		}
	} else {
		return dyn
	}
}

// True when any type term in `ts` contains a typed actor handle `(pid M)` (see `xa-gtyp-type-has-typed-pid-p`).
func xaGtypAnyTypedPidP(ts any, subst any) any {
	if (ts == nil) {
		return nil
	} else if alTruthy(xaGtypTypeHasTypedPidP(alHead(ts), subst)) {
		return true
	} else {
		return xaGtypAnyTypedPidP(alTail(ts), subst)
	}
}

// Follows a unification-variable chain from `tp` to its last variable (the one holding a non-variable binding or
// none), or nil when `tp` is not a variable.
func xaGtypDerefLastUv(tp any, subst any) any {
	if (pairp(tp) && alEqual(alHead(tp), "uv")) {
		val := alGet(subst, xaGtypUvKey(nth(1, tp)))
		if (pairp(val) && alEqual(alHead(val), "uv")) {
			return xaGtypDerefLastUv(val, subst)
		} else {
			return tp
		}
	} else {
		return nil
	}
}

// Pushes `(da . k)` for every union member `k` in `ks` compatible with `da` under `dyn` onto `stk`.
func xaGtypPushOrCompatLoop(da any, ks any, dyn any, stk any) any {
	if (ks == nil) {
		return stk
	} else {
		k := alHead(ks)
		if alTruthy(alHead(xaGtypCompatOne(da, k, dyn))) {
			return xaGtypPushOrCompatLoop(da, alTail(ks), dyn, alCons(alCons(da, k), stk))
		} else {
			return xaGtypPushOrCompatLoop(da, alTail(ks), dyn, stk)
		}
	}
}

// Pushes compatible `(d . k)` pairs for every typed-pid-carrying member `d` of union `ds` against union `ks`.
func xaGtypPushOrPairsLoop(ds any, ks any, dyn any, stk any) any {
	if (ds == nil) {
		return stk
	} else {
		d := alHead(ds)
		if alTruthy(xaGtypTypeHasTypedPidP(d, alHead(dyn))) {
			return xaGtypPushOrPairsLoop(alTail(ds), ks, dyn, xaGtypPushOrCompatLoop(d, ks, dyn, stk))
		} else {
			return xaGtypPushOrPairsLoop(alTail(ds), ks, dyn, stk)
		}
	}
}

// Explicit-stack walk of `(actual . expected)` argument pairs for `xa-gtyp-strict-pid-fix`: descends through matching
// `(? T)`, `fn`, `values`, `or`, `tuple`/`vec`/`h`, `list`/`pair` and generic container shapes, and rebinds each type
// variable of the expected side whose binding holds a bare `pid` while the actual side holds a typed pid to their
// `xa-gtyp-strict-pid-merge2` join. Returns `(changed . dyn)`; bounded by `xa-gtyp-size-lim` visited pairs.
func xaGtypStrictPidRebindLoop(stk any, dyn any, n any, chg any) any {
	if ((stk == nil) || (n > xaGtypSizeLim())) {
		return alCons(chg, dyn)
	} else {
		pr := alHead(stk)
		rem := alTail(stk)
		subst := alHead(dyn)
		ta := alHead(pr)
		tk := alTail(pr)
		da := xaGtypDeref(ta, subst)
		if ((ta == nil) || (tk == nil) || (da == nil)) {
			return xaGtypStrictPidRebindLoop(rem, dyn, (n + 1), chg)
		} else if (pairp(tk) && alEqual(alHead(tk), "uv")) {
			lv := xaGtypDerefLastUv(tk, subst)
			b := xaGtypDeref(tk, subst)
			if ((b == nil) || alTruthy(xaGtypOpenUvP(b))) {
				return xaGtypStrictPidRebindLoop(rem, dyn, (n + 1), chg)
			} else if (alTruthy(xaGtypTypeHasBarePidP(b, subst)) && alTruthy(xaGtypTypeHasTypedPidP(da, subst))) {
				mr := xaGtypStrictPidMerge2(da, b, b, dyn, true)
				if ((!(alHead(mr) == nil)) && alTruthy(xaGtypTypeHasTypedPidP(alHead(mr), alHead(alTail(mr))))) {
					return xaGtypStrictPidRebindLoop(
						rem,
						alCons(xaAvlPut(xaGtypUvKey(nth(1, lv)), alHead(mr), alHead(alTail(mr))), alTail(alTail(mr))),
						(n + 1),
						true,
					)
				} else {
					return xaGtypStrictPidRebindLoop(rem, dyn, (n + 1), chg)
				}
			} else {
				return xaGtypStrictPidRebindLoop(alCons(alCons(da, b), rem), dyn, (n + 1), chg)
			}
		} else if (!pairp(tk)) {
			return xaGtypStrictPidRebindLoop(rem, dyn, (n + 1), chg)
		} else if alEqual(alHead(tk), "?") {
			return xaGtypStrictPidRebindLoop(
				alCons(alCons(func() any { if (pairp(da) && alEqual(alHead(da), "?")) { return nth(1, da) }; return da }(), nth(1, tk)), rem),
				dyn,
				(n + 1),
				chg,
			)
		} else if alTruthy(xaGtypOrP(tk)) {
			nstk := func() any { if alTruthy(xaGtypOrP(da)) { return xaGtypPushOrPairsLoop(nth(1, da), nth(1, tk), dyn, rem) }; return xaGtypPushOrCompatLoop(da, nth(1, tk), dyn, rem) }()
			return xaGtypStrictPidRebindLoop(nstk, dyn, (n + 1), chg)
		} else if (!pairp(da)) {
			return xaGtypStrictPidRebindLoop(rem, dyn, (n + 1), chg)
		} else if alTruthy(xaGtypOrP(da)) {
			return xaGtypStrictPidRebindLoop(xaAirOptKdAddRefAliases(nth(1, da), tk, rem), dyn, (n + 1), chg)
		} else if (alEqual(alHead(tk), "fn") &&
			alEqual(alHead(da), "fn") &&
			alEqual(xaListLen(nth(1, tk)), xaListLen(nth(1, da)))) {
			return xaGtypStrictPidRebindLoop(
				alCons(alCons(nth(2, da), nth(2, tk)), xaGtypPushPairs(nth(1, da), nth(1, tk), rem)),
				dyn,
				(n + 1),
				chg,
			)
		} else if (alEqual(alHead(tk), "values") &&
			alEqual(alHead(da), "values") &&
			alEqual(xaListLen(nth(1, tk)), xaListLen(nth(1, da)))) {
			return xaGtypStrictPidRebindLoop(xaGtypPushPairs(nth(1, da), nth(1, tk), rem), dyn, (n + 1), chg)
		} else if ((alEqual(alHead(tk), "g") || alEqual(alHead(tk), "m")) &&
			(alEqual(alHead(da), "g") || alEqual(alHead(da), "m")) &&
			alEqual(nth(1, tk), nth(1, da)) &&
			alEqual(xaListLen(nth(2, tk)), xaListLen(nth(2, da)))) {
			return xaGtypStrictPidRebindLoop(xaGtypPushPairs(nth(2, da), nth(2, tk), rem), dyn, (n + 1), chg)
		} else if (alEqual(alHead(tk), "g") &&
			alEqual(nth(1, tk), "tuple") &&
			alEqual(alHead(da), "h") &&
			alEqual(nth(1, da), "vec")) {
			lits := xaNthSafe(2, da)
			es := nth(2, tk)
			return xaGtypStrictPidRebindLoop(
				func() any { if (pairp(lits) && alEqual(xaListLen(lits), xaListLen(es))) { return xaGtypPushPairs(lits, es, rem) }; return rem }(),
				dyn,
				(n + 1),
				chg,
			)
		} else if (alEqual(alHead(tk), "g") &&
			alEqual(nth(1, tk), "tuple") &&
			alEqual(alHead(da), "g") &&
			alEqual(nth(1, da), "vec")) {
			lits := xaNthSafe(3, da)
			es := nth(2, tk)
			return xaGtypStrictPidRebindLoop(
				func() any {
					if (pairp(lits) && alEqual(xaListLen(lits), xaListLen(es))) {
						return xaGtypPushPairs(lits, es, rem)
					} else if pairp(nth(2, da)) {
						return xaTrdynPushMs(alHead(nth(2, da)), es, rem)
					} else {
						return rem
					}
				}(),
				dyn,
				(n + 1),
				chg,
			)
		} else if (alEqual(alHead(tk), "g") &&
			alEqual(nth(1, tk), "vec") &&
			alEqual(xaListLen(nth(2, tk)), 1) &&
			alEqual(alHead(da), "g") &&
			alEqual(nth(1, da), "tuple")) {
			return xaGtypStrictPidRebindLoop(
				xaAirOptKdAddRefAliases(nth(2, da), alHead(nth(2, tk)), rem),
				dyn,
				(n + 1),
				chg,
			)
		} else if (alEqual(alHead(tk), "g") &&
			(alEqual(nth(1, tk), "vec") || alEqual(nth(1, tk), "list")) &&
			alEqual(xaListLen(nth(2, tk)), 1) &&
			alEqual(alHead(da), "h") &&
			alEqual(nth(1, da), nth(1, tk)) &&
			pairp(xaNthSafe(2, da))) {
			return xaGtypStrictPidRebindLoop(
				xaAirOptKdAddRefAliases(nth(2, da), alHead(nth(2, tk)), rem),
				dyn,
				(n + 1),
				chg,
			)
		} else if (alEqual(alHead(tk), "g") &&
			alEqual(nth(1, tk), "list") &&
			alEqual(xaListLen(nth(2, tk)), 1) &&
			alEqual(alHead(da), "g") &&
			alEqual(nth(1, da), "pair") &&
			alEqual(xaListLen(nth(2, da)), 2)) {
			return xaGtypStrictPidRebindLoop(
				alCons(alCons(nth(0, nth(2, da)), nth(0, nth(2, tk))), alCons(alCons(nth(1, nth(2, da)), tk), rem)),
				dyn,
				(n + 1),
				chg,
			)
		} else {
			return xaGtypStrictPidRebindLoop(rem, dyn, (n + 1), chg)
		}
	}
}

// True when non-union `da` (carrying a typed pid) matches at least one member of union `ks` yet every compatible
// member of `ks` erases a typed pid to bare `pid` (no preserving member such as `(pid M)` itself accepts `da`).
func xaGtypStrictPidOrErasedP(da any, ks any, dyn any, anyHit any) any {
	if (ks == nil) {
		return anyHit
	} else {
		k := alHead(ks)
		if alTruthy(alHead(xaGtypCompatOne(da, k, dyn))) {
			if alTruthy(xaGtypStrictPidBareErasureLoop([]any{alCons(da, k)}, dyn, 0)) {
				return xaGtypStrictPidOrErasedP(da, alTail(ks), dyn, true)
			} else {
				return nil
			}
		} else {
			return xaGtypStrictPidOrErasedP(da, alTail(ks), dyn, anyHit)
		}
	}
}

// Explicit-stack walk detecting `--strict-types` typed-pid erasure into bare `pid` across direct calls, containers,
// `values`, `tuple`/`vec`/`h`, `or`, and contravariant `fn` parameters (closing `M12`/`M40` generic `(fn (a) a)`
// closures instantiated on `(self)` as well as higher-order contravariant erasure).
func xaGtypStrictPidBareErasureLoop(stk any, dyn any, n any) any {
	if ((stk == nil) || (n > xaGtypSizeLim())) {
		return nil
	} else {
		pr := alHead(stk)
		rem := alTail(stk)
		subst := alHead(dyn)
		da := xaGtypDeref(alHead(pr), subst)
		dk := xaGtypDeref(alTail(pr), subst)
		if ((da == nil) || (dk == nil)) {
			return xaGtypStrictPidBareErasureLoop(rem, dyn, (n + 1))
		} else if (alEqual(dk, "pid") && alTruthy(xaGtypTypeHasTypedPidP(da, subst))) {
			return true
		} else if (pairp(dk) && alEqual(alHead(dk), "?")) {
			return xaGtypStrictPidBareErasureLoop(
				alCons(alCons(func() any { if (pairp(da) && alEqual(alHead(da), "?")) { return nth(1, da) }; return da }(), nth(1, dk)), rem),
				dyn,
				(n + 1),
			)
		} else if (pairp(da) && alEqual(alHead(da), "?")) {
			return xaGtypStrictPidBareErasureLoop(alCons(alCons(nth(1, da), dk), rem), dyn, (n + 1))
		} else if alTruthy(xaGtypOrP(da)) {
			return xaGtypStrictPidBareErasureLoop(xaAirOptKdAddRefAliases(nth(1, da), dk, rem), dyn, (n + 1))
		} else if alTruthy(xaGtypOrP(dk)) {
			if (alTruthy(xaGtypTypeHasTypedPidP(da, subst)) &&
				alTruthy(xaGtypStrictPidOrErasedP(da, nth(1, dk), dyn, nil))) {
				return true
			} else {
				return xaGtypStrictPidBareErasureLoop(rem, dyn, (n + 1))
			}
		} else if ((!pairp(da)) || (!pairp(dk))) {
			return xaGtypStrictPidBareErasureLoop(rem, dyn, (n + 1))
		} else if (alEqual(alHead(da), "fn") &&
			alEqual(alHead(dk), "fn") &&
			alEqual(xaListLen(nth(1, da)), xaListLen(nth(1, dk)))) {
			return xaGtypStrictPidBareErasureLoop(
				alCons(alCons(nth(2, da), nth(2, dk)), xaGtypPushPairs(nth(1, dk), nth(1, da), rem)),
				dyn,
				(n + 1),
			)
		} else if (alEqual(alHead(da), "values") &&
			alEqual(alHead(dk), "values") &&
			alEqual(xaListLen(nth(1, da)), xaListLen(nth(1, dk)))) {
			return xaGtypStrictPidBareErasureLoop(xaGtypPushPairs(nth(1, da), nth(1, dk), rem), dyn, (n + 1))
		} else if ((alEqual(alHead(da), "g") || alEqual(alHead(da), "m")) &&
			(alEqual(alHead(dk), "g") || alEqual(alHead(dk), "m")) &&
			alEqual(nth(1, da), nth(1, dk)) &&
			alEqual(xaListLen(nth(2, da)), xaListLen(nth(2, dk)))) {
			return xaGtypStrictPidBareErasureLoop(xaGtypPushPairs(nth(2, da), nth(2, dk), rem), dyn, (n + 1))
		} else if (alEqual(alHead(dk), "g") &&
			alEqual(nth(1, dk), "tuple") &&
			alEqual(alHead(da), "h") &&
			alEqual(nth(1, da), "vec")) {
			lits := xaNthSafe(2, da)
			es := nth(2, dk)
			return xaGtypStrictPidBareErasureLoop(
				func() any { if (pairp(lits) && alEqual(xaListLen(lits), xaListLen(es))) { return xaGtypPushPairs(lits, es, rem) }; return rem }(),
				dyn,
				(n + 1),
			)
		} else if (alEqual(alHead(dk), "g") &&
			alEqual(nth(1, dk), "tuple") &&
			alEqual(alHead(da), "g") &&
			alEqual(nth(1, da), "vec")) {
			lits := xaNthSafe(3, da)
			es := nth(2, dk)
			return xaGtypStrictPidBareErasureLoop(
				func() any {
					if (pairp(lits) && alEqual(xaListLen(lits), xaListLen(es))) {
						return xaGtypPushPairs(lits, es, rem)
					} else if pairp(nth(2, da)) {
						return xaTrdynPushMs(alHead(nth(2, da)), es, rem)
					} else {
						return rem
					}
				}(),
				dyn,
				(n + 1),
			)
		} else if (alEqual(alHead(dk), "g") &&
			alEqual(nth(1, dk), "vec") &&
			alEqual(xaListLen(nth(2, dk)), 1) &&
			alEqual(alHead(da), "g") &&
			alEqual(nth(1, da), "tuple")) {
			return xaGtypStrictPidBareErasureLoop(
				xaAirOptKdAddRefAliases(nth(2, da), alHead(nth(2, dk)), rem),
				dyn,
				(n + 1),
			)
		} else if (alEqual(alHead(dk), "g") &&
			(alEqual(nth(1, dk), "vec") || alEqual(nth(1, dk), "list")) &&
			alEqual(xaListLen(nth(2, dk)), 1) &&
			alEqual(alHead(da), "h") &&
			alEqual(nth(1, da), nth(1, dk)) &&
			pairp(xaNthSafe(2, da))) {
			return xaGtypStrictPidBareErasureLoop(
				xaAirOptKdAddRefAliases(nth(2, da), alHead(nth(2, dk)), rem),
				dyn,
				(n + 1),
			)
		} else if (alEqual(alHead(dk), "g") &&
			alEqual(nth(1, dk), "list") &&
			alEqual(xaListLen(nth(2, dk)), 1) &&
			alEqual(alHead(da), "g") &&
			alEqual(nth(1, da), "pair") &&
			alEqual(xaListLen(nth(2, da)), 2)) {
			return xaGtypStrictPidBareErasureLoop(
				alCons(alCons(nth(0, nth(2, da)), nth(0, nth(2, dk))), alCons(alCons(nth(1, nth(2, da)), dk), rem)),
				dyn,
				(n + 1),
			)
		} else if (alEqual(alHead(dk), "g") &&
			alEqual(nth(1, dk), "pair") &&
			alEqual(xaListLen(nth(2, dk)), 2) &&
			alEqual(alHead(da), "g") &&
			alEqual(nth(1, da), "list") &&
			alEqual(xaListLen(nth(2, da)), 1)) {
			return xaGtypStrictPidBareErasureLoop(
				alCons(alCons(nth(0, nth(2, da)), nth(0, nth(2, dk))), alCons(alCons(da, nth(1, nth(2, dk))), rem)),
				dyn,
				(n + 1),
			)
		} else {
			return xaGtypStrictPidBareErasureLoop(rem, dyn, (n + 1))
		}
	}
}

// Under `--strict-types`, rejects passing a typed `(pid M)` (or a container/closure carrying one) into a non-builtin
// function or closure parameter of bare `pid` (or contravariantly passing `(fn (pid) ...)` where `(fn ((pid M)) ...)`
// is expected).
func xaGtypStrictPidChkErasure(hn any, args any, exps any, state any, dyn any) any {
	if ((alVecRef(state, 10) == nil) || (args == nil) || (exps == nil)) {
		return true
	} else {
		ta := alHead(args)
		tk := alHead(exps)
		if ((!(ta == nil)) &&
			(!(tk == nil)) &&
			alTruthy(xaGtypStrictPidBareErasureLoop([]any{alCons(ta, tk)}, dyn, 0))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" expected ", alCat(xaGtypFmtEval(tk, alHead(dyn), nil), alCat(", got ", xaGtypFmtEval(ta, alHead(dyn), nil)))))))))
		} else {
			return xaGtypStrictPidChkErasure(hn, alTail(args), alTail(exps), state, dyn)
		}
	}
}

// Explicit-stack walk testing whether an expected type contains a non-covariant container/nominal (`(pid M)`,
// `(map K V)`, `(pair A B)`, `(future T)`, or a generic user type with an invariant/contravariant position) or a
// function type directly or wrapped in `(? ...)`, `(list ...)`, `(vec ...)`, `(pvec ...)`, `(or ...)`, or `(values ...)`.
func xaGtypHasInvContainerLoop(stk any, subst any) any {
	if (stk == nil) {
		return nil
	} else {
		d := xaGtypDeref(alHead(stk), subst)
		rem := alTail(stk)
		if (!pairp(d)) {
			return xaGtypHasInvContainerLoop(rem, subst)
		} else if (alEqual(alHead(d), "g") || alEqual(alHead(d), "m")) {
			if (stringp(nth(1, d)) &&
				alTruthy(xaGtypHasNoncovPosP(nth(1, d), xaGtypInvMode(nth(1, d)), 0, xaListLen(nth(2, d)), subst))) {
				return true
			} else {
				return xaGtypHasInvContainerLoop(xaRevPrepend(nth(2, d), rem), subst)
			}
		} else if alEqual(alHead(d), "fn") {
			return true
		} else if (alEqual(alHead(d), "?") && pairp(alTail(d))) {
			return xaGtypHasInvContainerLoop(alCons(nth(1, d), rem), subst)
		} else if alTruthy(xaGtypOrP(d)) {
			return xaGtypHasInvContainerLoop(xaRevPrepend(nth(1, d), rem), subst)
		} else if (alEqual(alHead(d), "values") && pairp(alTail(d))) {
			return xaGtypHasInvContainerLoop(xaRevPrepend(nth(1, d), rem), subst)
		} else {
			return xaGtypHasInvContainerLoop(rem, subst)
		}
	}
}

// Tests whether expected type `tk` contains an invariant/contravariant container or function parameter.
func xaGtypHasInvContainerP(tk any, subst any) any {
	return xaGtypHasInvContainerLoop([]any{tk}, subst)
}

// Stably partitions parallel `(args, exps)` so every argument whose expected type contains a non-covariant container
// precedes the remaining arguments, returning `(reordered-args . reordered-exps)`.
func xaGtypPartitionInvArgs(args any, exps any, subst any, invA any, invE any, restA any, restE any) any {
	if ((args == nil) || (exps == nil)) {
		return alCons(xaRevPrepend(invA, xaAppendFast(reverse(restA), args)), xaRevPrepend(invE, xaAppendFast(reverse(restE), exps)))
	} else if alTruthy(xaGtypHasInvContainerP(alHead(exps), subst)) {
		return xaGtypPartitionInvArgs(
			alTail(args),
			alTail(exps),
			subst,
			alCons(alHead(args), invA),
			alCons(alHead(exps), invE),
			restA,
			restE,
		)
	} else {
		return xaGtypPartitionInvArgs(
			alTail(args),
			alTail(exps),
			subst,
			invA,
			invE,
			alCons(alHead(args), restA),
			alCons(alHead(exps), restE),
		)
	}
}

// Explicit-stack walk testing whether any dereferenced node of a type term is a typed actor handle `("g" "pid" ...)`
// or a user nominal in `" ?pidnoms"` whose declared fields transitively carry one, descending into heterogeneous
// literal lists `("h" C lits)` and `"g" "vec"` literal element lists as well.
func xaGtypTypeHasTypedPidLoop(stk any, subst any) any {
	if (stk == nil) {
		return nil
	} else {
		d := xaGtypDeref(alHead(stk), subst)
		rem := alTail(stk)
		if (d == nil) {
			return xaGtypTypeHasTypedPidLoop(rem, subst)
		} else if stringp(d) {
			if alTruthy(xaGtypNomPidP(d, subst)) {
				return true
			} else {
				return xaGtypTypeHasTypedPidLoop(rem, subst)
			}
		} else if (!pairp(d)) {
			return xaGtypTypeHasTypedPidLoop(rem, subst)
		} else if (alEqual(alHead(d), "g") && alEqual(nth(1, d), "pid")) {
			return true
		} else if (alEqual(alHead(d), "g") || alEqual(alHead(d), "m")) {
			if alTruthy(xaGtypNomPidP(d, subst)) {
				return true
			} else {
				s1 := xaRevPrepend(nth(2, d), rem)
				lits := xaNthSafe(3, d)
				s2 := func() any { if pairp(lits) { return xaRevPrepend(lits, s1) }; return s1 }()
				return xaGtypTypeHasTypedPidLoop(s2, subst)
			}
		} else if alEqual(alHead(d), "h") {
			lits := xaNthSafe(2, d)
			return xaGtypTypeHasTypedPidLoop(
				func() any { if pairp(lits) { return xaRevPrepend(lits, rem) }; return rem }(),
				subst,
			)
		} else if (alEqual(alHead(d), "?") && pairp(alTail(d))) {
			return xaGtypTypeHasTypedPidLoop(alCons(nth(1, d), rem), subst)
		} else if alTruthy(xaGtypOrP(d)) {
			return xaGtypTypeHasTypedPidLoop(xaRevPrepend(nth(1, d), rem), subst)
		} else if alTruthy(xaGtypVnP(d)) {
			return xaGtypTypeHasTypedPidLoop(alCons(nth(2, d), rem), subst)
		} else if (alEqual(alHead(d), "u") && pairp(alTail(alTail(d)))) {
			return xaGtypTypeHasTypedPidLoop(alCons(nth(1, d), alCons(nth(2, d), rem)), subst)
		} else if (alEqual(alHead(d), "fn") && pairp(alTail(alTail(d)))) {
			return xaGtypTypeHasTypedPidLoop(alCons(nth(2, d), xaRevPrepend(nth(1, d), rem)), subst)
		} else if (alEqual(alHead(d), "values") && pairp(alTail(d))) {
			return xaGtypTypeHasTypedPidLoop(xaRevPrepend(nth(1, d), rem), subst)
		} else {
			return xaGtypTypeHasTypedPidLoop(rem, subst)
		}
	}
}

// Explicit-stack walk testing whether any dereferenced node of a type term is the bare untyped `pid` of `self`,
// `spawn` and `make-pid` (see `xa-gtyp-type-has-typed-pid-loop`).
func xaGtypTypeHasBarePidLoop(stk any, subst any) any {
	if (stk == nil) {
		return nil
	} else {
		d := xaGtypDeref(alHead(stk), subst)
		rem := alTail(stk)
		if alEqual(d, "pid") {
			return true
		} else if (!pairp(d)) {
			return xaGtypTypeHasBarePidLoop(rem, subst)
		} else if (alEqual(alHead(d), "g") || alEqual(alHead(d), "m")) {
			s1 := xaRevPrepend(nth(2, d), rem)
			lits := xaNthSafe(3, d)
			s2 := func() any { if pairp(lits) { return xaRevPrepend(lits, s1) }; return s1 }()
			return xaGtypTypeHasBarePidLoop(s2, subst)
		} else if alEqual(alHead(d), "h") {
			lits := xaNthSafe(2, d)
			return xaGtypTypeHasBarePidLoop(
				func() any { if pairp(lits) { return xaRevPrepend(lits, rem) }; return rem }(),
				subst,
			)
		} else if (alEqual(alHead(d), "?") && pairp(alTail(d))) {
			return xaGtypTypeHasBarePidLoop(alCons(nth(1, d), rem), subst)
		} else if alTruthy(xaGtypOrP(d)) {
			return xaGtypTypeHasBarePidLoop(xaRevPrepend(nth(1, d), rem), subst)
		} else if alTruthy(xaGtypVnP(d)) {
			return xaGtypTypeHasBarePidLoop(alCons(nth(2, d), rem), subst)
		} else if (alEqual(alHead(d), "u") && pairp(alTail(alTail(d)))) {
			return xaGtypTypeHasBarePidLoop(alCons(nth(1, d), alCons(nth(2, d), rem)), subst)
		} else if (alEqual(alHead(d), "fn") && pairp(alTail(alTail(d)))) {
			return xaGtypTypeHasBarePidLoop(alCons(nth(2, d), xaRevPrepend(nth(1, d), rem)), subst)
		} else if (alEqual(alHead(d), "values") && pairp(alTail(d))) {
			return xaGtypTypeHasBarePidLoop(xaRevPrepend(nth(1, d), rem), subst)
		} else {
			return xaGtypTypeHasBarePidLoop(rem, subst)
		}
	}
}

// True iff type term `t0` contains the bare untyped `pid` anywhere inside it.
func xaGtypTypeHasBarePidP(t0 any, subst any) any {
	return xaGtypTypeHasBarePidLoop([]any{t0}, subst)
}

// Fast predicate returning true iff type term `t0` contains a typed `(pid M)` anywhere inside it or in a nominal's fields.
func xaGtypTypeHasTypedPidP(t0 any, subst any) any {
	d := xaGtypDeref(t0, subst)
	if (d == nil) {
		return nil
	} else if stringp(d) {
		return xaGtypNomPidP(d, subst)
	} else if (!pairp(d)) {
		return nil
	} else {
		return xaGtypTypeHasTypedPidLoop([]any{d}, subst)
	}
}

// Explicit-stack walk testing whether any dereferenced node of a type term is a rigid type parameter `("tp" ...)`.
func xaGtypTypeHasTpLoop(stk any, subst any) any {
	if (stk == nil) {
		return nil
	} else {
		d := xaGtypDeref(alHead(stk), subst)
		rem := alTail(stk)
		if (!pairp(d)) {
			return xaGtypTypeHasTpLoop(rem, subst)
		} else if alEqual(alHead(d), "tp") {
			return true
		} else if (alEqual(alHead(d), "g") || alEqual(alHead(d), "m")) {
			s1 := xaRevPrepend(nth(2, d), rem)
			lits := xaNthSafe(3, d)
			s2 := func() any { if pairp(lits) { return xaRevPrepend(lits, s1) }; return s1 }()
			return xaGtypTypeHasTpLoop(s2, subst)
		} else if alEqual(alHead(d), "h") {
			lits := xaNthSafe(2, d)
			return xaGtypTypeHasTpLoop(
				func() any { if pairp(lits) { return xaRevPrepend(lits, rem) }; return rem }(),
				subst,
			)
		} else if (alEqual(alHead(d), "?") && pairp(alTail(d))) {
			return xaGtypTypeHasTpLoop(alCons(nth(1, d), rem), subst)
		} else if alTruthy(xaGtypOrP(d)) {
			return xaGtypTypeHasTpLoop(xaRevPrepend(nth(1, d), rem), subst)
		} else if alTruthy(xaGtypVnP(d)) {
			return xaGtypTypeHasTpLoop(alCons(nth(2, d), rem), subst)
		} else if (alEqual(alHead(d), "u") && pairp(alTail(alTail(d)))) {
			return xaGtypTypeHasTpLoop(alCons(nth(1, d), alCons(nth(2, d), rem)), subst)
		} else if (alEqual(alHead(d), "fn") && pairp(alTail(alTail(d)))) {
			return xaGtypTypeHasTpLoop(alCons(nth(2, d), xaRevPrepend(nth(1, d), rem)), subst)
		} else if (alEqual(alHead(d), "values") && pairp(alTail(d))) {
			return xaGtypTypeHasTpLoop(xaRevPrepend(nth(1, d), rem), subst)
		} else {
			return xaGtypTypeHasTpLoop(rem, subst)
		}
	}
}

// True iff type term `t0` contains a rigid type parameter `("tp" ...)` anywhere inside it.
func xaGtypTypeHasTpP(t0 any, subst any) any {
	d := xaGtypDeref(t0, subst)
	if (!pairp(d)) {
		return nil
	} else {
		return xaGtypTypeHasTpLoop([]any{d}, subst)
	}
}

// Joins two compatible types `d1` and `d2` after unification, preserving typed `(pid M)` protocols recursively across
// nested containers under `--strict-types` (`strict-p`) instead of letting bare `pid` overwrite them; falls back to
// `fb` with bottom slots filled from the partner (`xa-gtyp-bot-keep`) when `strict-p` is off or neither side mentions
// a typed pid.
func xaGtypStrictPidMerge2(d1 any, d2 any, fb any, dyn any, strictP any) any {
	fb1 := func() any {
		if alEqual(fb, d2) {
			return xaGtypBotKeep(d1, fb, alHead(dyn))
		} else if alEqual(fb, d1) {
			return xaGtypBotKeep(d2, fb, alHead(dyn))
		} else {
			return xaGtypBotKeep(d1, xaGtypBotKeep(d2, fb, alHead(dyn)), alHead(dyn))
		}
	}()
	if (alTruthy(strictP) &&
		(alTruthy(xaGtypTypeHasTypedPidP(d1, alHead(dyn))) ||
			alTruthy(xaGtypTypeHasTypedPidP(d2, alHead(dyn))))) {
		jr := xaGtypJoinEval(d1, d2, nil, dyn, 0, true)
		if (alHead(jr) == nil) {
			return alCons(fb1, dyn)
		} else {
			return alCons(xaGtypResolveEval(alHead(jr), alHead(alTail(jr)), nil), alTail(jr))
		}
	} else {
		return alCons(fb1, dyn)
	}
}

// Tests for the bare untyped `pid` (the type of `self`, `spawn` and `make-pid` results) or its nullable `(? pid)`.
func xaGtypBarePidP(d any) any {
	return (alEqual(d, "pid") ||
		(pairp(d) && alEqual(alHead(d), "?") && pairp(alTail(d)) && alEqual(nth(1, d), "pid")))
}

// True when a join meets a bare `pid` and a typed pid, a closed union of typed pids or a nullable one, in either
// order: the gradual unification of the two takes whichever side comes last, which can drop the typed protocol.
func xaGtypPidGradualPairP(d1 any, d2 any) any {
	return alOr(
		alAnd(xaGtypBarePidP(d1), func() any { return xaGtypTypedPidsP(d2) }),
		func() any {
			return alAnd(xaGtypBarePidP(d2), func() any { return xaGtypTypedPidsP(d1) })
		},
	)
}

// `--strict-types` join of an `xa-gtyp-pid-gradual-pair-p` pair: the typed side, nullable when the bare side is,
// so a container mixing a typed pid with `(self)` still checks every `send` read back out of it against the protocol.
func xaGtypPidStrictJoin(d1 any, d2 any) any {
	d1Typed := xaGtypTypedPidsP(d1)
	typed := func() any { if alTruthy(d1Typed) { return d1 }; return d2 }()
	bare := func() any { if alTruthy(d1Typed) { return d2 }; return d1 }()
	if pairp(bare) {
		return xaGtypMkOptK(typed, true)
	} else {
		return typed
	}
}

// Resolve a literal slot read `(vec-ref|at target idx)` (`idx >= 1`) against struct/ADT metadata or match-narrowed
// variant field types, falling back to `xa-gtyp-eval-vecref-prim` for primitive containers.
func xaGtypEvalVecrefSlot(hn any, arg0 any, idx any, t0 any, args_orig any, arg_vals any, env any, st0 any, state any, dyn any) any {
	dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
	vhit := func() any { if (symbolp(arg0) && (!(alTail(env) == nil))) { return xaAvlGet(alStr(arg0), alTail(env)) }; return nil }()
	if ((!(vhit == nil)) && (idx <= xaListLen(alTail(vhit)))) {
		return alCons(nth((idx - 1), alTail(vhit)), dyn1)
	} else if (pairp(t0) && alEqual(alHead(t0), "g")) {
		tm := xaSbGetVal(alCat(" ?typmeta:", nth(1, t0)), st0)
		if (tm == nil) {
			return alCons(nil, dyn1)
		} else if (nth(3, tm) == nil) {
			rawfields := nth(2, tm)
			if (idx <= xaListLen(rawfields)) {
				tmap := xaTaBindSubmap(nth(1, tm), nth(2, t0), nil)
				return alCons(xaGtypRawEval(nth((idx - 1), rawfields), tmap, st0, nil), dyn1)
			} else {
				return alCons(func() any { if alTruthy(alVecRef(state, 10)) { return "__unk__" }; return nil }(), dyn1)
			}
		} else {
			tmap := xaTaBindSubmap(nth(1, tm), nth(2, t0), nil)
			return xaGtypAdtConstSlot(nth(2, tm), idx, tmap, st0, state, dyn1)
		}
	} else if (stringp(t0) && alTruthy(xaTypIsStructP(t0))) {
		tm := xaSbGetVal(alCat(" ?typmeta:", alSub(t0, 7, alLen(t0))), st0)
		if ((!(tm == nil)) && (nth(3, tm) == nil) && (idx <= xaListLen(nth(2, tm)))) {
			return alCons(xaGtypRawEval(nth((idx - 1), nth(2, tm)), xaGtypTmOwnTmap(tm), st0, nil), dyn1)
		} else if ((!(tm == nil)) && alTruthy(nth(3, tm))) {
			return xaGtypAdtConstSlot(nth(2, tm), idx, xaGtypTmOwnTmap(tm), st0, state, dyn1)
		} else if ((!(tm == nil)) && alTruthy(alVecRef(state, 10))) {
			return alCons("__unk__", dyn1)
		} else {
			return xaGtypNomAtType(t0, idx, tm, st0, dyn1)
		}
	} else if alTruthy(xaGtypOrP(t0)) {
		return xaGtypEvalVecrefOr(hn, nth(1, t0), t0, idx, args_orig, arg_vals, env, state, dyn1)
	} else {
		return xaGtypVecrefNegChk(hn, t0, idx, state, xaGtypEvalVecrefPrim(t0, dyn1))
	}
}

// Joins a non-empty list of element types via `xa-gtyp-join2-strict` so `append` over typed pids or rigid type
// parameters preserves their union under `--strict-types` instead of falling back to untyped `("h" "list")`.
func xaGtypAppendJoinStrict(xs any, acc any, dyn any) any {
	if (xs == nil) {
		return alCons(acc, dyn)
	} else {
		jr := xaGtypJoin2Strict(acc, alHead(xs), dyn, true)
		if (alHead(jr) == nil) {
			return alCons(nil, alTail(jr))
		} else {
			return xaGtypAppendJoinStrict(alTail(xs), alHead(jr), alTail(jr))
		}
	}
}

// Collects element types from `append` operands that are typed lists `("g" "list" (E))`, heterogeneous list literals
// `("h" "list" lits)`, proper `("g" "pair" ...)` spines, `pairp`/`null`-refined rigid type parameters, or `"nil"`,
// returning `(elems . t)` when any element carries a typed `(pid M)`, rigid `("tp" ...)`, nominal newtype, or function
// type under `--strict-types`, else `nil`.
func xaGtypAppendStrictElems(xs any, subst any, acc any, hasStrict any) any {
	if (xs == nil) {
		if alTruthy(hasStrict) {
			return alCons(reverse(acc), true)
		} else {
			return nil
		}
	} else {
		d := xaGtypDeref(alHead(xs), subst)
		if (alEqual(d, "nil") || alEqual(d, "__err__") || alEqual(xaGtypTpRefKind(d), "nil")) {
			return xaGtypAppendStrictElems(alTail(xs), subst, acc, hasStrict)
		} else if alEqual(xaGtypTpRefKind(d), "pair") {
			return xaGtypAppendStrictElems(alTail(xs), subst, alCons(xaGtypTpElem(d, "#e"), acc), true)
		} else if (pairp(d) &&
			alEqual(alHead(d), "g") &&
			alEqual(nth(1, d), "list") &&
			alEqual(xaListLen(nth(2, d)), 1)) {
			el := alHead(nth(2, d))
			return xaGtypAppendStrictElems(
				alTail(xs),
				subst,
				alCons(el, acc),
				alOr(
					hasStrict,
					func() any {
						return alOr(xaGtypStrictKeepValP(el, subst), func() any { return xaGtypTypeHasTpP(el, subst) })
					},
				),
			)
		} else if (pairp(d) && alEqual(alHead(d), "h") && alEqual(nth(1, d), "list") && pairp(xaNthSafe(2, d))) {
			lits := xaNthSafe(2, d)
			return xaGtypAppendStrictElems(
				alTail(xs),
				subst,
				xaRevPrepend(lits, acc),
				alOr(
					hasStrict,
					func() any {
						return alOr(xaGtypStrictAnyKeepP(lits, subst), func() any { return xaGtypAnyTpP(lits, subst) })
					},
				),
			)
		} else if (pairp(d) &&
			alEqual(alHead(d), "g") &&
			alEqual(nth(1, d), "pair") &&
			alEqual(xaListLen(nth(2, d)), 2)) {
			sp := xaGtypPairSpine(d, subst, nil)
			es := alHead(sp)
			tl := alTail(sp)
			all := func() any {
				if alEqual(tl, "nil") {
					return es
				} else if (pairp(tl) &&
					alEqual(alHead(tl), "g") &&
					alEqual(nth(1, tl), "list") &&
					alEqual(xaListLen(nth(2, tl)), 1)) {
					return alCons(alHead(nth(2, tl)), es)
				} else if (pairp(tl) &&
					alEqual(alHead(tl), "h") &&
					alEqual(nth(1, tl), "list") &&
					pairp(xaNthSafe(2, tl))) {
					return xaAppendFast(xaNthSafe(2, tl), es)
				} else if alEqual(xaGtypTpRefKind(tl), "pair") {
					return alCons(xaGtypTpElem(tl, "#e"), es)
				} else {
					return nil
				}
			}()
			if (all == nil) {
				return nil
			} else {
				return xaGtypAppendStrictElems(
					alTail(xs),
					subst,
					xaRevPrepend(all, acc),
					alOr(
						hasStrict,
						func() any {
							return alOr(xaGtypStrictAnyKeepP(all, subst), func() any { return xaGtypAnyTpP(all, subst) })
						},
					),
				)
			}
		} else {
			return nil
		}
	}
}

// Repeats `x` `n` times into a list tail-recursively.
func xaGtypRepeatVal(n any, x any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaGtypRepeatVal((n - 1), x, alCons(x, acc))
	}
}

// Drops the first `n` elements of `xs` tail-recursively.
func xaGtypDropN(n any, xs any) any {
	if ((n <= 0) || (xs == nil)) {
		return xs
	} else {
		return xaGtypDropN((n - 1), alTail(xs))
	}
}

// Evaluates a list of AST expressions under `env`/`state`/`dyn`, returning `(types . dyn')`.
func xaGtypEvalExprs(xs any, env any, state any, dyn any, acc any) any {
	if (xs == nil) {
		return alCons(reverse(acc), dyn)
	} else {
		er := xaGtypEval(alHead(xs), env, nil, state, dyn)
		return xaGtypEvalExprs(alTail(xs), env, state, alTail(er), alCons(alHead(er), acc))
	}
}

// Peels nested `("g" "pair" (A B))` cells off an `apply` tail argument to recover `rem-n` positional argument types,
// returning `nil` when the tail structure does not match `rem-n`.
func xaGtypApplyPeelPairs(t0 any, remN any, subst any, acc any) any {
	d := xaGtypDeref(t0, subst)
	if (alEqual(remN, 0) && alEqual(d, "nil")) {
		return reverse(acc)
	} else if ((remN > 0) &&
		pairp(d) &&
		alEqual(alHead(d), "g") &&
		alEqual(nth(1, d), "pair") &&
		alEqual(xaListLen(nth(2, d)), 2)) {
		return xaGtypApplyPeelPairs(nth(1, nth(2, d)), (remN - 1), subst, alCons(nth(0, nth(2, d)), acc))
	} else if (pairp(d) &&
		alEqual(alHead(d), "g") &&
		alEqual(nth(1, d), "list") &&
		alEqual(xaListLen(nth(2, d)), 1)) {
		return xaAppendFast(reverse(acc), xaGtypRepeatVal(remN, alHead(nth(2, d)), nil))
	} else {
		return nil
	}
}

// Explicit-worklist extractor yielding `(elem-type . dyn')` for an `apply` spread tail across lists, heterogeneous
// lists, proper pair spines, nullable lists, and unions of lists; returns `(nil . dyn')` if any member has unknown elements.
// local
func xaGtypApplySpreadLoop(stk any, state any, dyn any, acc any, n any) any {
	if (stk == nil) {
		if (acc == nil) {
			return alCons(nil, dyn)
		} else {
			return xaGtypCloseOrJoin(reverse(acc), state, dyn)
		}
	} else if (n <= 0) {
		return alCons(nil, dyn)
	} else {
		d := xaGtypDeref(alHead(stk), alHead(dyn))
		rem := alTail(stk)
		if alEqual(d, "nil") {
			return xaGtypApplySpreadLoop(rem, state, dyn, acc, (n - 1))
		} else if (pairp(d) &&
			alEqual(alHead(d), "g") &&
			alEqual(nth(1, d), "list") &&
			alEqual(xaListLen(nth(2, d)), 1)) {
			return xaGtypApplySpreadLoop(rem, state, dyn, alCons(alHead(nth(2, d)), acc), (n - 1))
		} else if (pairp(d) && alEqual(alHead(d), "h") && alEqual(nth(1, d), "list")) {
			r := xaGtypHlistElem(xaNthSafe(2, d), state, dyn)
			if (alHead(r) == nil) {
				return alCons(nil, alTail(r))
			} else {
				return xaGtypApplySpreadLoop(rem, state, alTail(r), alCons(alHead(r), acc), (n - 1))
			}
		} else if (pairp(d) &&
			alEqual(alHead(d), "g") &&
			alEqual(nth(1, d), "pair") &&
			alEqual(xaListLen(nth(2, d)), 2)) {
			es := xaGtypPairElems(d, state, alHead(dyn))
			if (pairp(es) == nil) {
				return alCons(nil, dyn)
			} else {
				return xaGtypApplySpreadLoop(rem, state, dyn, xaRevPrepend(es, acc), (n - 1))
			}
		} else if (pairp(d) && alEqual(alHead(d), "?") && pairp(alTail(d))) {
			return xaGtypApplySpreadLoop(alCons(nth(1, d), rem), state, dyn, acc, (n - 1))
		} else if alTruthy(xaGtypOrP(d)) {
			return xaGtypApplySpreadLoop(xaRevPrepend(nth(1, d), rem), state, dyn, acc, (n - 1))
		} else {
			return alCons(nil, dyn)
		}
	}
}

// Returns `(list arg-types orig-exprs dyn)` when `rem-vals` has a statically known wrong arity for `want`, else `nil`.
// local
func xaGtypApplyBadArity(want any, remVals any, remOrig any, env any, state any, dyn any) any {
	if (remVals == nil) {
		return nil
	} else {
		sv := xaAirRtSSplitLast(remVals, nil)
		pvals := alHead(sv)
		lval := alTail(sv)
		so := func() any { if pairp(remOrig) { return xaAirRtSSplitLast(remOrig, nil) }; return alCons(nil, nil) }()
		porig := alHead(so)
		lorig := alTail(so)
		npre := xaListLen(pvals)
		dlval := xaGtypDeref(lval, alHead(dyn))
		if (npre > want) {
			return []any{pvals, porig, dyn}
		} else if ((lorig == nil) ||
			alEqual(dlval, "nil") ||
			(pairp(lorig) &&
				alEqual(alHead(lorig), alSym("quote")) &&
				pairp(alTail(lorig)) &&
				(nth(1, lorig) == nil))) {
			if alEqual(npre, want) {
				return nil
			} else {
				return []any{pvals, porig, dyn}
			}
		} else if (pairp(lorig) &&
			symbolp(alHead(lorig)) &&
			alEqual(xaBiName(alStr(alHead(lorig))), "list") &&
			alTruthy(xaGtypBuiltinHeadP(alStr(alHead(lorig)), env, state))) {
			telems := alTail(lorig)
			if alEqual((npre + xaListLen(telems)), want) {
				return nil
			} else {
				er := xaGtypEvalExprs(telems, env, state, dyn, nil)
				return []any{xaAppendFast(pvals, alHead(er)), xaAppendFast(porig, telems), alTail(er)}
			}
		} else if (pairp(dlval) &&
			alEqual(alHead(dlval), "g") &&
			alEqual(nth(1, dlval), "pair") &&
			alEqual(xaListLen(nth(2, dlval)), 2)) {
			spn := xaGtypPairSpine(dlval, alHead(dyn), nil)
			if (alEqual(alTail(spn), "nil") && (!(alEqual((npre + xaListLen(alHead(spn))), want)))) {
				return []any{xaAppendFast(pvals, alHead(spn)), nil, dyn}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// 6-arg entry point of `xa-gtyp-apply-args-opt` with `spread-p = nil` (for `strict-pid` and `vecn` callers).
func xaGtypApplyArgs(ft any, remVals any, remOrig any, env any, state any, dyn any) any {
	return xaGtypApplyArgsOpt(ft, remVals, remOrig, env, state, dyn, nil)
}

// Reconstructs positional `(arg-types orig-exprs dyn' exact-p)` for `(apply fn prefix... tail)` against callee type
// `ft` when `tail` is `nil`, a literal `(list ...)`, a typed/heterogeneous/union list (when `spread-p` is set), or a
// `(pair ...)` chain; falls back to `ft`'s parameter types (`exact-p = nil`) on unknown tail shapes so
// `xa-gtyp-chk-apply-claims` still binds open vars.
func xaGtypApplyArgsOpt(ft any, remVals any, remOrig any, env any, state any, dyn any, spreadP any) any {
	fps := nth(1, ft)
	if (remVals == nil) {
		return []any{fps, nil, dyn, nil}
	} else {
		want := xaListLen(fps)
		sp := alVecRef(state, 10)
		sv := xaAirRtSSplitLast(remVals, nil)
		pvals := alHead(sv)
		lval := alTail(sv)
		so := func() any { if pairp(remOrig) { return xaAirRtSSplitLast(remOrig, nil) }; return alCons(nil, nil) }()
		porig := alHead(so)
		lorig := alTail(so)
		npre := xaListLen(pvals)
		dlval := xaGtypDeref(lval, alHead(dyn))
		if ((lorig == nil) ||
			(alTruthy(sp) && alTruthy(spreadP) && alEqual(dlval, "nil")) ||
			(pairp(lorig) &&
				alEqual(alHead(lorig), alSym("quote")) &&
				pairp(alTail(lorig)) &&
				(nth(1, lorig) == nil))) {
			if (alTruthy(sp) || alEqual(npre, want)) {
				return []any{pvals, porig, dyn, true}
			} else {
				return []any{fps, nil, dyn, nil}
			}
		} else if (pairp(lorig) &&
			symbolp(alHead(lorig)) &&
			alEqual(xaBiName(alStr(alHead(lorig))), "list") &&
			alTruthy(xaGtypBuiltinHeadP(alStr(alHead(lorig)), env, state))) {
			telems := alTail(lorig)
			nt := xaListLen(telems)
			if (alTruthy(sp) || alEqual((npre + nt), want)) {
				er := xaGtypEvalExprs(telems, env, state, dyn, nil)
				return []any{xaAppendFast(pvals, alHead(er)), xaAppendFast(porig, telems), alTail(er), true}
			} else {
				return []any{fps, nil, dyn, nil}
			}
		} else if (pairp(dlval) &&
			alEqual(alHead(dlval), "g") &&
			alEqual(nth(1, dlval), "list") &&
			alEqual(xaListLen(nth(2, dlval)), 1) &&
			(npre <= want)) {
			return []any{
				xaAppendFast(pvals, xaGtypRepeatVal((want - npre), alHead(nth(2, dlval)), nil)),
				nil,
				dyn,
				true,
			}
		} else if (pairp(dlval) &&
			alEqual(alHead(dlval), "g") &&
			alEqual(nth(1, dlval), "pair") &&
			alEqual(xaListLen(nth(2, dlval)), 2) &&
			(npre <= want)) {
			peeled := xaGtypApplyPeelPairs(dlval, (want - npre), alHead(dyn), nil)
			if (!(peeled == nil)) {
				return []any{xaAppendFast(pvals, peeled), nil, dyn, true}
			} else if (alTruthy(sp) && alTruthy(spreadP)) {
				spn := xaGtypPairSpine(dlval, alHead(dyn), nil)
				if alEqual(alTail(spn), "nil") {
					return []any{xaAppendFast(pvals, alHead(spn)), nil, dyn, true}
				} else {
					sr := xaGtypApplySpreadLoop([]any{dlval}, state, dyn, nil, 64)
					if (!(alHead(sr) == nil)) {
						return []any{
							xaAppendFast(pvals, xaGtypRepeatVal((want - npre), alHead(sr), nil)),
							nil,
							alTail(sr),
							true,
						}
					} else if (npre > 0) {
						return []any{xaAppendFast(pvals, xaGtypDropN(npre, fps)), nil, alTail(sr), nil}
					} else {
						return []any{fps, nil, alTail(sr), nil}
					}
				}
			} else if ((npre > 0) && (npre <= want)) {
				return []any{xaAppendFast(pvals, xaGtypDropN(npre, fps)), nil, dyn, nil}
			} else {
				return []any{fps, nil, dyn, nil}
			}
		} else if (alTruthy(sp) &&
			alTruthy(spreadP) &&
			(npre <= want) &&
			((pairp(dlval) && alEqual(alHead(dlval), "h") && alEqual(nth(1, dlval), "list")) ||
				alTruthy(xaGtypOrP(dlval)) ||
				(pairp(dlval) && alEqual(alHead(dlval), "?") && pairp(alTail(dlval))))) {
			sr := xaGtypApplySpreadLoop([]any{dlval}, state, dyn, nil, 64)
			if (!(alHead(sr) == nil)) {
				return []any{
					xaAppendFast(pvals, xaGtypRepeatVal((want - npre), alHead(sr), nil)),
					nil,
					alTail(sr),
					true,
				}
			} else if (npre > 0) {
				return []any{xaAppendFast(pvals, xaGtypDropN(npre, fps)), nil, alTail(sr), nil}
			} else {
				return []any{fps, nil, alTail(sr), nil}
			}
		} else if ((npre > 0) && (npre <= want)) {
			return []any{xaAppendFast(pvals, xaGtypDropN(npre, fps)), nil, dyn, nil}
		} else if (alTruthy(sp) && (npre > want)) {
			return []any{pvals, porig, dyn, true}
		} else {
			return []any{fps, nil, dyn, nil}
		}
	}
}

// True when `(apply f ...)` has no prefix arguments and a spread tail statically known to be empty (`nil`, `'()`,
// `(list)`, or a `null`-refined type parameter).
func xaGtypApplyKnownEmptyP(remVals any, remOrig any, env any, state any, subst any) any {
	if (pairp(remVals) && (alTail(remVals) == nil)) {
		d := xaGtypDeref(alHead(remVals), subst)
		lo := func() any { if pairp(remOrig) { return alHead(remOrig) }; return nil }()
		return alOr(
			alEqual(d, "nil"),
			func() any {
				return alOr(
					alEqual(xaGtypTpRefKind(d), "nil"),
					func() any {
						return alAnd(
							pairp(remOrig),
							func() any {
								return alOr(
									(lo == nil),
									func() any {
										return alOr(
											(pairp(lo) && alEqual(alHead(lo), alSym("quote")) && pairp(alTail(lo)) && (nth(1, lo) == nil)),
											func() any {
												return alAnd(
													pairp(lo),
													func() any {
														return alAnd(
															symbolp(alHead(lo)),
															func() any {
																return alAnd(
																	alEqual(xaBiName(alStr(alHead(lo))), "list"),
																	func() any {
																		return alAnd(
																			xaGtypBuiltinHeadP(alStr(alHead(lo)), env, state),
																			func() any {
																				return (alTail(lo) == nil)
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
	} else {
		return nil
	}
}

// True when every member of a union type `ms` is a valid proper-list tail for `apply`/`spawn`/`append`.
func xaGtypProperListTailAllP(ms any, subst any, strictP any, n any) any {
	if (ms == nil) {
		return true
	} else if alTruthy(xaGtypProperListTailOkP(alHead(ms), subst, strictP, n)) {
		return xaGtypProperListTailAllP(alTail(ms), subst, strictP, n)
	} else {
		return nil
	}
}

// True when `t0` can be a proper list at runtime (`nil`, `list`, `(list T)`, proper `(pair ...)` spine, `?`/union of
// proper lists, or gradual unknown/`uv`). Rejects non-lists (`i64`, `str`, `vec`, ...) and dotted pairs `(cons 1 2)`.
func xaGtypProperListTailOkP(t0 any, subst any, strictP any, n any) any {
	if (n <= 0) {
		return true
	} else {
		d := xaGtypDeref(t0, subst)
		if ((d == nil) ||
			alEqual(d, "__err__") ||
			alEqual(d, "list") ||
			alEqual(d, "nil") ||
			alEqual(d, "pair")) {
			return true
		} else if (pairp(d) == nil) {
			return nil
		} else if alEqual(alHead(d), "uv") {
			return true
		} else if (alEqual(alHead(d), "h") && alEqual(nth(1, d), "list")) {
			return true
		} else if ((alEqual(alHead(d), "g") || alEqual(alHead(d), "m")) && alEqual(nth(1, d), "list")) {
			return true
		} else if (alEqual(alHead(d), "g") && alEqual(nth(1, d), "pair") && alEqual(xaListLen(nth(2, d)), 2)) {
			return xaGtypProperListTailOkP(nth(1, nth(2, d)), subst, strictP, (n - 1))
		} else if alEqual(alHead(d), "?") {
			return xaGtypProperListTailOkP(nth(1, d), subst, strictP, (n - 1))
		} else if alTruthy(xaGtypOrP(d)) {
			return xaGtypProperListTailAllP(nth(1, d), subst, strictP, (n - 1))
		} else if alEqual(alHead(d), "tp") {
			rk := xaGtypTpRefKind(d)
			if alTruthy(strictP) {
				return (alEqual(rk, "nil") || alEqual(rk, "list") || alEqual(rk, "pair"))
			} else {
				return ((rk == nil) || alEqual(rk, "nil") || alEqual(rk, "list") || alEqual(rk, "pair"))
			}
		} else {
			return nil
		}
	}
}

// Validates under `--strict-types` that the final spread argument of `apply` or `spawn` can be a proper list at
// runtime, rejecting non-lists (`i64`, `str`, `vec`) and improper dotted pairs (`(cons 1 2)`).
func xaGtypChkApplyTail(hn any, remVals any, state any, subst any) any {
	if ((remVals == nil) || (alVecRef(state, 10) == nil)) {
		return true
	} else {
		dlval := xaGtypDeref(alTail(xaAirRtSSplitLast(remVals, nil)), subst)
		if alTruthy(xaGtypProperListTailOkP(dlval, subst, true, 64)) {
			return true
		} else {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": ", alCat(hn, alCat(" spread argument must be a typed list under --strict-types, got ", xaGtypFmtEval(dlval, subst, nil)))))))
		}
	}
}

// Validates that `xa-try`'s argument `ft` is a 0-argument callable (or gradual unknown/unification variable),
// rejecting non-functions and non-nullary functions so runtime `xa-try expects a 0-arg function` cannot escape.
func xaGtypChkXatryThunk(ft any, state any, subst any) any {
	d := xaGtypDeref(ft, subst)
	if ((d == nil) || alEqual(d, "fn") || alEqual(d, "__err__")) {
		return true
	} else if (pairp(d) && alEqual(alHead(d), "uv")) {
		return true
	} else if (pairp(d) && alEqual(alHead(d), "tp") && alEqual(xaGtypTpRefKind(d), "fn")) {
		return true
	} else if (pairp(d) && alEqual(alHead(d), "fn")) {
		if pairp(nth(1, d)) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": xa-try expects a 0-argument thunk, got ", alCat(alStr(xaListLen(nth(1, d))), "-arg function")))))
		} else {
			return true
		}
	} else {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": xa-try expects a 0-argument thunk, got ", xaGtypFmtEval(d, subst, nil)))))
	}
}

// Rejects non-list or improper-pair arguments to `append` under `--strict-types` so `(append xs 42)` cannot be typed
// as a proper `list` and crash downstream `car`/`cdr` with `Expected pair`.
func xaGtypChkAppendArgs(xs any, state any, subst any) any {
	if ((xs == nil) || (alVecRef(state, 10) == nil)) {
		return true
	} else {
		d := xaGtypDeref(alHead(xs), subst)
		if alTruthy(xaGtypProperListTailOkP(d, subst, true, 64)) {
			return xaGtypChkAppendArgs(alTail(xs), state, subst)
		} else {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to append expected list, got ", xaGtypFmtEval(d, subst, nil)))))
		}
	}
}

// True when any dereferenced type in `ts` is gradual `any` (`nil`).
func xaGtypAnyNilP(ts any, subst any) any {
	if (ts == nil) {
		return nil
	} else if (xaGtypDeref(alHead(ts), subst) == nil) {
		return true
	} else {
		return xaGtypAnyNilP(alTail(ts), subst)
	}
}

// Positional `--strict-types` `apply`/`spawn` check covering both monomorphic and generic callees: exact positional
// lists run `xa-gtyp-call-fn-type` so concrete and repeated-type-parameter mismatches never get swallowed, while
// generic callees receiving an `any` element run `xa-gtyp-chk-apply-claims` first so open variables absorb opaque `#ap`.
func xaGtypApplyStrictPos(hn any, ft0 any, remVals any, remOrig any, env any, state any, dyn any) any {
	ap := xaGtypApplyArgsOpt(ft0, remVals, remOrig, env, state, dyn, true)
	if alTruthy(nth(3, ap)) {
		if (alTruthy(xaGtypHasUvGeP(nth(1, ft0), 0, alHead(dyn))) &&
			alTruthy(xaGtypAnyNilP(nth(0, ap), alHead(nth(2, ap))))) {
			dyn1 := xaGtypChkApplyClaims(hn, remVals, remOrig, nth(1, ft0), env, state, nth(2, ap))
			return xaGtypCallFnType(hn, ft0, nth(0, ap), nth(1, ap), env, state, dyn1)
		} else {
			r0 := xaGtypCallFnType(hn, ft0, nth(0, ap), nth(1, ap), env, state, nth(2, ap))
			dyn1 := xaGtypChkApplyClaims(hn, remVals, remOrig, nth(1, ft0), env, state, alTail(r0))
			return alCons(alHead(r0), dyn1)
		}
	} else {
		dyn1 := xaGtypChkApplyClaims(hn, remVals, remOrig, nth(1, ft0), env, state, nth(2, ap))
		return xaGtypCallFnType(hn, ft0, nth(0, ap), nth(1, ap), env, state, dyn1)
	}
}

// Check an `apply`-shaped call (`apply` or strict-mode `spawn`) against callee type `ft0`: rejects non-function or
// `functionp`-refined rigid callables with arguments (in every mode once the instance owes a negative effect
// obligation, `xa-gtyp-tp-fn-neg-chk`), rejects untyped callables receiving typed `(pid ...)` under
// `--strict-types`, validates the spread tail is a proper list, reconstructs positional arg types under
// `--strict-types`, and checks claims/effects.
func xaGtypEvalApplyLike(hn any, args_orig any, arg_vals any, env any, state any, dyn any) any {
	ft0 := xaGtypDeref(alHead(arg_vals), alHead(dyn))
	if (pairp(ft0) && alEqual(alHead(ft0), "tp")) {
		if alEqual(xaGtypTpRefKind(ft0), "fn") {
			if (alTruthy(alVecRef(state, 10)) &&
				(!(alTruthy(xaGtypApplyKnownEmptyP(
					alTail(arg_vals),
					func() any { if pairp(args_orig) { return alTail(args_orig) }; return nil }(),
					env,
					state,
					alHead(dyn),
				))))) {
				panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": cannot ", alCat(hn, alCat(" functionp-refined type parameter of type ", alCat(xaGtypFmtEval(ft0, alHead(dyn), nil), " with arguments under --strict-types")))))))
			} else {
				_tl := xaGtypChkApplyTail(hn, alTail(arg_vals), state, alHead(dyn))
				_ng := xaGtypTpFnNegChk(hn, ft0, state, alHead(dyn))
				_sl0 := func() any { if pairp(args_orig) { return xaGtypChkStrictLamArgs([]any{alHead(args_orig)}, nil, state, dyn) }; return true }()
				return alCons(func() any {
					if alEqual(hn, "spawn") {
						return "pid"
					} else if alTruthy(alVecRef(state, 10)) {
						return xaGtypTpElem(ft0, "#r")
					} else {
						return nil
					}
				}(), dyn)
			}
		} else {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" expected function, got ", xaGtypFmtEval(ft0, alHead(dyn), nil)))))))
		}
	} else if (alTruthy(alVecRef(state, 10)) &&
		((ft0 == nil) || alEqual(ft0, "fn")) &&
		alTruthy(xaGtypAnyTypedPidP(alTail(arg_vals), alHead(dyn)))) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": cannot ", alCat(hn, " untyped callable to typed (pid ...) argument under --strict-types")))))
	} else if (pairp(ft0) && alEqual(alHead(ft0), "fn")) {
		_tl := xaGtypChkApplyTail(hn, alTail(arg_vals), state, alHead(dyn))
		sp := alVecRef(state, 10)
		strictPidArgs := alAnd(sp, func() any { return xaGtypAnyTypedPidP(alTail(arg_vals), alHead(dyn)) })
		strictPid := alOr(
			strictPidArgs,
			func() any {
				return alOr(
					alAnd(sp, func() any { return xaGtypAnyTypedPidP(nth(1, ft0), alHead(dyn)) }),
					func() any {
						return alAnd(sp, func() any { return xaGtypTypeHasTpP([]any{"values", nth(1, ft0)}, alHead(dyn)) })
					},
				)
			},
		)
		hasVn := xaVluTypeHasVnP(ft0, alHead(dyn))
		isRest := (pairp(args_orig) &&
			symbolp(alHead(args_orig)) &&
			(!(alHead(args_orig) == nil)) &&
			(!(xaSbGet(alCat(" ?rest:", alStr(alHead(args_orig))), alVecRef(state, 3)) == nil)))
		strictPos := alAnd(
			sp,
			func() any {
				return ((hasVn == nil) &&
					(isRest == nil) &&
					(!(alTruthy(xaGtypHasUvGeP(nth(1, ft0), 0, alHead(dyn))) &&
						alTruthy(xaGtypAnyTpP(alTail(arg_vals), alHead(dyn))))))
			},
		)
		_pe := func() any {
			if (alTruthy(strictPidArgs) &&
				alTruthy(xaGtypTypeHasBarePidP([]any{"values", nth(1, ft0)}, alHead(dyn)))) {
				panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" cannot pass typed (pid ...) to bare pid function ", xaGtypFmtEval(ft0, alHead(dyn), nil)))))))
			} else {
				return true
			}
		}()
		_sl0 := func() any { if pairp(args_orig) { return xaGtypChkStrictLamArgs([]any{alHead(args_orig)}, nil, state, dyn) }; return true }()
		remOrig := func() any { if pairp(args_orig) { return alTail(args_orig) }; return nil }()
		r := func() any {
			if alTruthy(strictPid) {
				ap := xaGtypApplyArgs(ft0, alTail(arg_vals), remOrig, env, state, dyn)
				if alTruthy(nth(3, ap)) {
					r0 := xaGtypCallFnType(hn, ft0, nth(0, ap), nth(1, ap), env, state, nth(2, ap))
					dyn1 := xaGtypChkApplyClaims(hn, alTail(arg_vals), remOrig, nth(1, ft0), env, state, alTail(r0))
					return alCons(alHead(r0), dyn1)
				} else {
					tl := xaGtypDeref(alTail(xaAirRtSSplitLast(alTail(arg_vals), nil)), alHead(dyn))
					_rt := func() any { if (alTruthy(sp) && pairp(tl) && alEqual(alHead(tl), "tp")) { return func() any { panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": ", alCat(hn, alCat(" spread argument must be a typed list under --strict-types, got ", xaGtypFmtEval(tl, alHead(dyn), nil))))))) }() }; return true }()
					dyn1 := xaGtypChkApplyClaims(hn, alTail(arg_vals), remOrig, nth(1, ft0), env, state, nth(2, ap))
					return xaGtypCallFnType(hn, ft0, nth(0, ap), nth(1, ap), env, state, dyn1)
				}
			} else if alTruthy(hasVn) {
				return xaVluApplyVn(hn, ft0, args_orig, arg_vals, env, state, dyn)
			} else if alTruthy(strictPos) {
				return xaGtypApplyStrictPos(hn, ft0, alTail(arg_vals), remOrig, env, state, dyn)
			} else {
				bad := func() any { if (alTruthy(sp) && (hasVn == nil) && (isRest == nil)) { return xaGtypApplyBadArity(xaListLen(nth(1, ft0)), alTail(arg_vals), remOrig, env, state, dyn) }; return nil }()
				if (!(bad == nil)) {
					return xaGtypCallFnType(hn, ft0, nth(0, bad), nth(1, bad), env, state, nth(2, bad))
				} else {
					dyn1 := xaGtypChkApplyClaims(hn, alTail(arg_vals), remOrig, nth(1, ft0), env, state, dyn)
					return xaGtypCallFnType(hn, ft0, nth(1, ft0), nil, env, state, dyn1)
				}
			}
		}()
		if alEqual(hn, "spawn") {
			return alCons("pid", alTail(r))
		} else {
			return r
		}
	} else if ((ft0 == nil) ||
		alEqual(ft0, "fn") ||
		alEqual(ft0, "__err__") ||
		(pairp(ft0) && alEqual(alHead(ft0), "uv"))) {
		_tl := xaGtypChkApplyTail(hn, alTail(arg_vals), state, alHead(dyn))
		return nil
	} else {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(hn, alCat(" expected function, got ", xaGtypFmtEval(ft0, alHead(dyn), nil)))))))
	}
}

// Joins a fold's initial accumulator type `tinit` and step-result type `tret`: preserves typed `(pid M)` protocols
// (including nested containers) under `--strict-types` instead of letting bare `pid` overwrite them via gradual
// unification.
func xaGtypStrictFoldAccJoin(tinit any, tret any, dyn any, strictP any) any {
	if alEqual(tinit, "__err__") {
		return alCons(tret, dyn)
	} else if alEqual(tret, "__err__") {
		return alCons(tinit, dyn)
	} else if ((tinit == nil) || alTruthy(xaGtypEaP(tinit)) || alTruthy(xaGtypJaP(tinit))) {
		return alCons(xaGtypFoldUnkJoin(tinit, tret, alHead(dyn)), dyn)
	} else if ((tret == nil) || alTruthy(xaGtypEaP(tret)) || alTruthy(xaGtypJaP(tret))) {
		return alCons(xaGtypFoldUnkJoin(tret, tinit, alHead(dyn)), dyn)
	} else if alTruthy(xaGtypJaWashP(tinit, tret, alHead(dyn))) {
		return xaGtypJoin2Strict(tinit, tret, dyn, strictP)
	} else if (alTruthy(strictP) && alTruthy(xaGtypPidGradualPairP(tinit, tret))) {
		return alCons(xaGtypPidStrictJoin(tinit, tret), dyn)
	} else {
		ur := xaGtypUnifyOne(tinit, tret, dyn)
		if alTruthy(alHead(ur)) {
			dyn5 := alTail(ur)
			return xaGtypStrictPidMerge2(tinit, tret, xaGtypBotKeep(tinit, tret, alHead(dyn5)), dyn5, strictP)
		} else {
			ur2 := xaGtypUnifyOne(tret, tinit, dyn)
			if alTruthy(alHead(ur2)) {
				dyn5 := alTail(ur2)
				return xaGtypStrictPidMerge2(tret, tinit, xaGtypBotKeep(tret, tinit, alHead(dyn5)), dyn5, strictP)
			} else {
				return alCons([]any{"u", tinit, tret}, dyn)
			}
		}
	}
}

// Summarizes the value type of a dereferenced record `tm` for map-level operations (`map-fold`, `map-merge`):
// returns `('open . dyn)` for open records, `('empty . dyn)` for empty closed records, `('het . dyn)` for plain
// non-effect heterogeneous records in gradual mode, or `(val-type . dyn)` (closed union when strict or carrying
// effects, negative obligations, or typed pids).
func xaGtypRecValType(tm any, dyn any, strictP any) any {
	fv := xaGtrecFlat(tm, alHead(dyn))
	fs := xaGtrecFFields(fv)
	if alTruthy(xaGtrecFOpen(fv)) {
		return alCons(alSym("open"), dyn)
	} else {
		ftys := xaGtrecFieldTypes(fs, nil)
		if (ftys == nil) {
			return alCons(alSym("empty"), dyn)
		} else {
			jr := xaGtypJoinList(ftys, dyn, strictP)
			jv := alHead(jr)
			dyn1 := alTail(jr)
			sub := alHead(dyn1)
			if ((jv == nil) || alEqual(jv, "__het__") || alTruthy(xaGtypJaP(jv))) {
				if (alTruthy(strictP) ||
					alTruthy(xaGtypTypeHasEffP(ftys)) ||
					alTruthy(xaGtypAnyNegP(ftys, sub)) ||
					alTruthy(xaGtypAnyTypedPidP(ftys, sub))) {
					return alCons(xaGtypMkOr(xaGtypResolveList(ftys, sub, nil)), dyn1)
				} else {
					return alCons(alSym("het"), dyn1)
				}
			} else {
				return alCons(jv, dyn1)
			}
		}
	}
}

// Joins two map key/value slot types `a` and `b` for record/map merging: closes heterogeneous joins to `(or a b)`
// when `strict-p` or when either slot carries effects, negative obligations, or typed pids; returns `('wide . dyn)`
// only in plain gradual mode.
func xaGtypMergeSlotClosed(a any, b any, dyn any, strictP any) any {
	jr := xaGtypJoin2Strict(a, b, dyn, true)
	jv := alHead(jr)
	dyn1 := alTail(jr)
	sub := alHead(dyn1)
	if (!((jv == nil) || alEqual(jv, "__het__") || alTruthy(xaGtypJaP(jv)))) {
		return alCons(jv, dyn1)
	} else {
		pairLs := []any{a, b}
		if (alTruthy(strictP) ||
			alTruthy(xaGtypTypeHasEffP(pairLs)) ||
			alTruthy(xaGtypAnyNegP(pairLs, sub)) ||
			alTruthy(xaGtypAnyTypedPidP(pairLs, sub))) {
			return alCons(xaGtypMkOr(xaGtypResolveList(pairLs, sub, nil)), dyn1)
		} else {
			return alCons(alSym("wide"), dyn1)
		}
	}
}

// Merges a closed record `rec-t` with a typed or inferred map `map-t` (`("g"|"m" "map" (K V))`): returns
// `(result-type . dyn)`, or `nil` when widening to bare `map` is required.
func xaGtypRecMergeMap(recT any, mapT any, dyn any, strictP any) any {
	rr := xaGtypRecValType(recT, dyn, strictP)
	if alEq(alHead(rr), alSym("empty")) {
		return alCons(mapT, alTail(rr))
	} else if (alEq(alHead(rr), alSym("open")) || alEq(alHead(rr), alSym("het"))) {
		return nil
	} else {
		rv := alHead(rr)
		dyn1 := alTail(rr)
		mk := nth(0, nth(2, mapT))
		mv := nth(1, nth(2, mapT))
		rk := xaGtypMergeSlotClosed("sym", mk, dyn1, strictP)
		if alEq(alHead(rk), alSym("wide")) {
			return nil
		} else {
			rv2 := xaGtypMergeSlotClosed(rv, mv, alTail(rk), strictP)
			if alEq(alHead(rv2), alSym("wide")) {
				return nil
			} else {
				return alCons([]any{"g", "map", []any{alHead(rk), alHead(rv2)}}, alTail(rv2))
			}
		}
	}
}

// Widens a variable-index update `(vec-set|put tup idx val)` when `val` does not fit every slot of `tup`: under
// `--strict-types` (or whenever any slot/value carries positive effects or typed pids), produces
// `(vec <joined-or-union>)` instead of `(vec any)` so slot types, effects, and `(pid M)` protocols stay sound,
// while gradual negative-obligation cases keep `xa-gtyp-vecset-widen`.
func xaGtypVecsetTupleDyn(t0 any, ts any, tval any, state any, dyn1 any) any {
	strictP := alVecRef(state, 10)
	all := alCons(tval, ts)
	sub := alHead(dyn1)
	mustClose := alOr(
		strictP,
		func() any {
			return alOr(
				xaGtypAnyTypedPidP(all, sub),
				func() any {
					return alAnd((!(alTruthy(xaGtypAnyNegP(all, sub)))), func() any { return xaGtypTypeHasEffP(all) })
				},
			)
		},
	)
	if (!alTruthy(mustClose)) {
		return alCons(xaGtypVecsetWiden(t0, tval, []any{"g", "vec", []any{nil}}, sub), dyn1)
	} else {
		jr := xaGtypJoinList(all, dyn1, strictP)
		jt := alHead(jr)
		dyn2 := alTail(jr)
		el := func() any { if ((jt == nil) || alEqual(jt, "__het__") || alTruthy(xaGtypJaP(jt))) { return xaGtypMkOr(xaGtypResolveList(all, alHead(dyn2), nil)) }; return jt }()
		return alCons([]any{"g", "vec", []any{el}}, dyn2)
	}
}

// Types a dynamic-index read of heterogeneous vector literal slots `lits`: closes to a union under `--strict-types`
// for concrete slots (or whenever any slot carries typed pids, strict newtypes, or positive effects without negative
// obligations), while keeping gradual `ja` (and `lib/result`'s rigid-`tp` dynamic-index coercion) otherwise.
func xaGtypVecrefHetDyn(lits any, state any, dyn1 any) any {
	sub := alHead(dyn1)
	if (!pairp(lits)) {
		return alCons(nil, dyn1)
	} else if ((alTruthy(alVecRef(state, 10)) &&
			(xaGtypAnyTpP(lits, sub) == nil) &&
			(xaGtypAnyNilP(lits, sub) == nil)) ||
		alTruthy(xaGtypAnyTypedPidP(lits, sub)) ||
		alTruthy(xaGtypStrictAnyNtP(lits, sub)) ||
		((!(alTruthy(xaGtypAnyNegP(lits, sub)))) && alTruthy(xaGtypTypeHasEffP(lits)))) {
		jr := xaGtypJoinList(lits, dyn1, alVecRef(state, 10))
		jt := alHead(jr)
		dyn2 := alTail(jr)
		el := func() any { if ((jt == nil) || alEqual(jt, "__het__") || alTruthy(xaGtypJaP(jt))) { return xaGtypMkOr(xaGtypResolveList(lits, alHead(dyn2), nil)) }; return jt }()
		return alCons(el, dyn2)
	} else {
		return alCons(xaGtypMkJa(xaGtypResolveList(lits, sub, nil)), dyn1)
	}
}

// Types a dynamic-index or slot-0 `(vec-ref|at nom idx)` on a nominal struct/ADT `t0`: slot 0 yields its header
// type (`sym` for structs, `i64` for ADTs); a dynamic index under `--strict-types` (or when fields carry positive
// effects without negative obligations, or typed pids) closes to the union of the header and all field types.
func xaGtypVecrefNomDyn(hn any, t0 any, idx any, state any, dyn1 any) any {
	st0 := alVecRef(state, 3)
	nm := func() any {
		if (stringp(t0) && alTruthy(xaTypIsStructP(t0))) {
			return alSub(t0, 7, alLen(t0))
		} else if (pairp(t0) &&
			alEqual(alHead(t0), "g") &&
			(!(alTruthy(xaStrIn(nth(1, t0), "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future")))) &&
			(xaGtrecNameP(nth(1, t0)) == nil)) {
			return nth(1, t0)
		} else {
			return nil
		}
	}()
	tm := func() any { if (nm == nil) { return nil }; return xaSbGetVal(alCat(" ?typmeta:", nm), st0) }()
	if (tm == nil) {
		return xaGtypVecrefNegChk(hn, t0, idx, state, xaGtypEvalVecrefPrim(t0, dyn1))
	} else {
		hdrTy := func() any { if alTruthy(nth(3, tm)) { return "i64" }; return "sym" }()
		if (numberp(idx) && (!f64p(idx)) && alEqual(idx, 0)) {
			return alCons(hdrTy, dyn1)
		} else {
			tmap := func() any { if pairp(t0) { return xaTaBindSubmap(nth(1, tm), nth(2, t0), nil) }; return xaGtypTmOwnTmap(tm) }()
			rawts := func() any { if alTruthy(nth(3, tm)) { return xaDataVarsRawTypes(nth(2, tm), nil) }; return nth(2, tm) }()
			ftys := xaGtypRawList(rawts, tmap, st0, nil)
			all := alCons(hdrTy, ftys)
			sub := alHead(dyn1)
			if (alTruthy(alVecRef(state, 10)) ||
				alTruthy(xaGtypAnyTypedPidP(all, sub)) ||
				((!(alTruthy(xaGtypAnyNegP(all, sub)))) && alTruthy(xaGtypTypeHasEffP(all)))) {
				return alCons(xaGtypMkOr(xaGtypResolveList(all, sub, nil)), dyn1)
			} else {
				return xaGtypVecrefNegChk(hn, t0, idx, state, xaGtypEvalVecrefPrim(t0, dyn1))
			}
		}
	}
}

// True when any type term in `ts` contains a rigid type parameter `("tp" ...)`.
func xaGtypAnyTpP(ts any, subst any) any {
	if (ts == nil) {
		return nil
	} else if alTruthy(xaGtypTypeHasTpP(alHead(ts), subst)) {
		return true
	} else {
		return xaGtypAnyTpP(alTail(ts), subst)
	}
}

// True when dereferenced `t0` names a user struct or ADT (monomorphic `"struct:..."` or generic `("g" Name ...)`).
func xaGtypNomStructOrAdtP(t0 any) any {
	return alOr(
		alAnd(stringp(t0), func() any { return xaTypIsStructP(t0) }),
		func() any {
			return (pairp(t0) &&
				alEqual(alHead(t0), "g") &&
				(!(alTruthy(xaStrIn(nth(1, t0), "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future")))) &&
				(xaGtrecNameP(nth(1, t0)) == nil))
		},
	)
}

// Joins a non-empty list of types `ts`, closing heterogeneous results to `(or ...)` so neither `--strict-types` nor
// typed-pid/effect slots decay to `any`.
func xaGtypCloseOrJoin(ts any, state any, dyn any) any {
	jr := xaGtypJoinList(ts, dyn, alVecRef(state, 10))
	jt := alHead(jr)
	dyn2 := alTail(jr)
	el := func() any { if ((jt == nil) || alEqual(jt, "__het__") || alTruthy(xaGtypJaP(jt))) { return xaGtypMkOr(xaGtypResolveList(ts, alHead(dyn2), nil)) }; return jt }()
	return alCons(el, dyn2)
}

// Types a constant-index `(vec-ref|at adt idx)` (`idx >= 1`) on an ADT: collects slot `idx` across every variant
// holding it and returns their union under `--strict-types` or when carrying typed pids/effects/negative obligations.
func xaGtypAdtConstSlot(vars any, idx any, tmap any, st0 any, state any, dyn1 any) any {
	nt := xaGtypAdtHeldSlots(vars, idx, tmap, st0, nil)
	if (nt == nil) {
		return alCons(func() any { if alTruthy(alVecRef(state, 10)) { return "__unk__" }; return nil }(), dyn1)
	} else if (alTruthy(alVecRef(state, 10)) ||
		alTruthy(xaGtypTypeHasEffP(nt)) ||
		alTruthy(xaGtypAnyTypedPidP(nt, alHead(dyn1))) ||
		alTruthy(xaGtypAnyNegP(nt, alHead(dyn1)))) {
		return alCons(func() any { if (alTail(nt) == nil) { return alHead(nt) }; return xaGtypMkOr(nt) }(), dyn1)
	} else {
		return alCons(xaGtypAdtSlotType(vars, idx, tmap, st0), dyn1)
	}
}

// Types a read from a heterogeneous list `("h" "list" lits)`: closes `lits` to a union under `--strict-types` or when
// any element carries typed pids or positive effects (without negative obligations), else returns gradual `any`.
func xaGtypHlistElem(lits any, state any, dyn any) any {
	sub := alHead(dyn)
	if (pairp(lits) &&
		(alTruthy(alVecRef(state, 10)) ||
			alTruthy(xaGtypAnyTypedPidP(lits, sub)) ||
			((!(alTruthy(xaGtypAnyNegP(lits, sub)))) && alTruthy(xaGtypTypeHasEffP(lits))))) {
		return xaGtypCloseOrJoin(lits, state, dyn)
	} else {
		return alCons(nil, dyn)
	}
}

// Walks a `("g" "pair" (A B))` chain tail-recursively, returning `(elems-in-order . terminal-tail)`.
func xaGtypPairSpine(t0 any, subst any, acc any) any {
	d := xaGtypDeref(t0, subst)
	if (pairp(d) &&
		alEqual(alHead(d), "g") &&
		alEqual(nth(1, d), "pair") &&
		alEqual(xaListLen(nth(2, d)), 2)) {
		return xaGtypPairSpine(nth(1, nth(2, d)), subst, alCons(nth(0, nth(2, d)), acc))
	} else {
		return alCons(reverse(acc), d)
	}
}

// Walks `idx` steps down a `("g" "pair" ...)` chain for constant-index `nth`/`elt`.
func xaGtypPairNthStep(cur any, idx any, state any, dyn any) any {
	d := xaGtypDeref(cur, alHead(dyn))
	if alEqual(d, "nil") {
		return alCons("nil", dyn)
	} else if (pairp(d) &&
		alEqual(alHead(d), "g") &&
		alEqual(nth(1, d), "pair") &&
		alEqual(xaListLen(nth(2, d)), 2)) {
		if (idx == 0) {
			return alCons(xaGtypResolveEval(nth(0, nth(2, d)), alHead(dyn), nil), dyn)
		} else {
			return xaGtypPairNthStep(nth(1, nth(2, d)), (idx - 1), state, dyn)
		}
	} else if (pairp(d) &&
		alEqual(alHead(d), "g") &&
		alEqual(nth(1, d), "list") &&
		alEqual(xaListLen(nth(2, d)), 1)) {
		return alCons(xaGtypResolveEval(alHead(nth(2, d)), alHead(dyn), nil), dyn)
	} else if (pairp(d) && alEqual(alHead(d), "h") && alEqual(nth(1, d), "list")) {
		return xaGtypHlistElem(xaNthSafe(2, d), state, dyn)
	} else if alEqual(xaGtypTpRefKind(d), "pair") {
		return alCons(func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypTpElem(d, "#e") }; return nil }(), dyn)
	} else {
		return alCons(nil, dyn)
	}
}

// Collects all element types of a proper `("g" "pair" ...)` spine (`nil` when improper/unknown).
func xaGtypPairElems(t0 any, state any, subst any) any {
	sp := xaGtypPairSpine(t0, subst, nil)
	es := alHead(sp)
	tl := alTail(sp)
	if alEqual(tl, "nil") {
		return es
	} else if (pairp(tl) &&
		alEqual(alHead(tl), "g") &&
		alEqual(nth(1, tl), "list") &&
		alEqual(xaListLen(nth(2, tl)), 1)) {
		return xaAppendFast(es, []any{alHead(nth(2, tl))})
	} else if (pairp(tl) &&
		alEqual(alHead(tl), "h") &&
		alEqual(nth(1, tl), "list") &&
		pairp(xaNthSafe(2, tl))) {
		return xaAppendFast(es, xaNthSafe(2, tl))
	} else if alEqual(xaGtypTpRefKind(tl), "pair") {
		if alTruthy(alVecRef(state, 10)) {
			return xaAppendFast(es, []any{xaGtypTpElem(tl, "#e")})
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Types `(nth idx pair)` and `(elt pair idx)` on a `("g" "pair" ...)` chain: steps exact literal indices and closes
// dynamic indices to a union under `--strict-types` or when elements carry typed pids/positive effects.
func xaGtypPairNth(idx any, t0 any, state any, dyn any) any {
	if (numberp(idx) && (!f64p(idx)) && (idx >= 0)) {
		return xaGtypPairNthStep(t0, idx, state, dyn)
	} else {
		all := xaGtypPairElems(t0, state, alHead(dyn))
		if (pairp(all) &&
			(alTruthy(alVecRef(state, 10)) ||
				alTruthy(xaGtypAnyTypedPidP(all, alHead(dyn))) ||
				((!(alTruthy(xaGtypAnyNegP(all, alHead(dyn))))) && alTruthy(xaGtypTypeHasEffP(all))))) {
			return xaGtypCloseOrJoin(all, state, dyn)
		} else {
			return alCons(nil, dyn)
		}
	}
}

// Types `(reverse p)` on a `("g" "pair" ...)` chain: preserves single-element `(pair A nil)` and joins multi-element
// proper spines into `(list E)` (closing heterogeneous spines under `--strict-types` or typed-pid/effect elements).
func xaGtypReversePair(t0 any, state any, dyn any) any {
	sub := alHead(dyn)
	sp := xaGtypPairSpine(t0, sub, nil)
	es := alHead(sp)
	tl := alTail(sp)
	if (alEqual(tl, "nil") && pairp(es) && (alTail(es) == nil)) {
		return alCons(t0, dyn)
	} else {
		all := xaGtypPairElems(t0, state, sub)
		if (all == nil) {
			return alCons(nil, dyn)
		} else {
			jr := xaGtypJoinList(all, dyn, alVecRef(state, 10))
			jt := alHead(jr)
			dyn1 := alTail(jr)
			if alEqual(jt, "__het__") {
				if (alTruthy(alVecRef(state, 10)) ||
					alTruthy(xaGtypAnyTypedPidP(all, alHead(dyn1))) ||
					((!(alTruthy(xaGtypAnyNegP(all, alHead(dyn1))))) && alTruthy(xaGtypTypeHasEffP(all)))) {
					return alCons([]any{"g", "list", []any{xaGtypMkOr(xaGtypResolveList(all, alHead(dyn1), nil))}}, dyn1)
				} else {
					return alCons(xaGtypMkHetList(all, alHead(dyn1)), dyn1)
				}
			} else if (jt == nil) {
				return alCons("list", dyn1)
			} else {
				return alCons([]any{"g", "list", []any{jt}}, dyn1)
			}
		}
	}
}

// Extracts the element type of a typed list, proper pair spine, or heterogeneous list for `assoc`/`member`, or `nil`.
func xaGtypSeqListElem(t1 any, state any, dyn any) any {
	uw := xaGtypUnwrapOptLoop(t1, alHead(dyn), nil)
	d := alHead(uw)
	if (pairp(d) &&
		alEqual(alHead(d), "g") &&
		alEqual(nth(1, d), "list") &&
		alEqual(xaListLen(nth(2, d)), 1)) {
		return alCons(xaGtypResolveEval(alHead(nth(2, d)), alHead(dyn), nil), dyn)
	} else if (pairp(d) &&
		alEqual(alHead(d), "g") &&
		alEqual(nth(1, d), "pair") &&
		alEqual(xaListLen(nth(2, d)), 2)) {
		all := xaGtypPairElems(d, state, alHead(dyn))
		if pairp(all) {
			return xaGtypCloseOrJoin(all, state, dyn)
		} else {
			return alCons(nil, dyn)
		}
	} else if (pairp(d) && alEqual(alHead(d), "h") && alEqual(nth(1, d), "list")) {
		return xaGtypHlistElem(xaNthSafe(2, d), state, dyn)
	} else {
		return alCons(nil, dyn)
	}
}

// Types `(assoc k xs)` and `(member x xs)` on typed lists/pairs/heterogeneous lists: `assoc` returns `(? E)` under
// `--strict-types` (or when elements carry typed pids); `member` returns `(list E)` when elements carry typed pids or
// rigid type parameters (preserving `-> bool` predicate uses of `(member s strs)`), else falls back to gradual `any`.
func xaGtypEvalAssocMember(hn any, t1 any, state any, dyn any) any {
	if alEqual(t1, "nil") {
		return alCons("nil", dyn)
	} else if (pairp(t1) && alEqual(alHead(t1), "tp")) {
		if alEqual(xaGtypTpRefKind(t1), "nil") {
			return alCons("nil", dyn)
		} else if alEqual(hn, "assoc") {
			return xaGtypVecrefNegChk(
				hn,
				t1,
				nil,
				state,
				alCons(func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypMkOpt(xaGtypTpElem(t1, "#0")) }; return nil }(), dyn),
			)
		} else {
			return xaGtypVecrefNegChk(
				hn,
				t1,
				nil,
				state,
				alCons(func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypMkOpt(xaGtypTpDerived(t1, "#m", "pair")) }; return nil }(), dyn),
			)
		}
	} else {
		er := xaGtypSeqListElem(t1, state, dyn)
		el := alHead(er)
		dyn1 := alTail(er)
		sub := alHead(dyn1)
		if (el == nil) {
			return nil
		} else if alEqual(hn, "assoc") {
			if (alTruthy(alVecRef(state, 10)) || alTruthy(xaGtypTypeHasTypedPidP(el, sub))) {
				return alCons(xaGtypMkOpt(el), dyn1)
			} else {
				return nil
			}
		} else if (alTruthy(xaGtypTypeHasTypedPidP(el, sub)) ||
			alTruthy(xaGtypStrictKeepValP(el, sub)) ||
			(alTruthy(alVecRef(state, 10)) && alTruthy(xaGtypTypeHasTpP(el, sub)))) {
			return alCons([]any{"g", "list", []any{el}}, dyn1)
		} else {
			return nil
		}
	}
}

// Types a dynamic-index `(vec-get-or tup idx def)` on a tuple: closes all slot types plus `def` to a union under
// `--strict-types` or when any member carries typed pids/positive effects, preserving gradual fallback otherwise.
func xaGtypTupleGetorDyn(hn any, t0 any, ts any, tdef any, state any, dyn1 any) any {
	all := alCons(tdef, ts)
	sub := alHead(dyn1)
	if (alTruthy(alVecRef(state, 10)) ||
		alTruthy(xaGtypAnyTypedPidP(all, sub)) ||
		((!(alTruthy(xaGtypAnyNegP(all, sub)))) && alTruthy(xaGtypTypeHasEffP(all)))) {
		return xaGtypCloseOrJoin(all, state, dyn1)
	} else {
		_k := xaGtypNegKeptChk(hn, []any{t0, tdef}, nil, state, sub)
		return alCons(nil, dyn1)
	}
}

// Result type of `(xa-try thunk)` for evaluated thunk type `ft`: under `--strict-types`, returns the exact
// disjoint tagged-tuple union `(or (tuple 'ok R) (tuple 'err str))` whenever the thunk has a known return type `R`
// (or `(tuple 'err str)` for diverging `"__err__"`), so `(at r 1)` cannot erase `R` to gradual `any` while
// `(if (eq (at r 0) 'ok) (at r 1) ...)` narrows `(at r 1)` cleanly to `R`.
func xaGtypXatryRet(ft any, state any, subst any) any {
	d := xaGtypDeref(ft, subst)
	if (alTruthy(alVecRef(state, 10)) && pairp(d) && alEqual(alHead(d), "fn")) {
		r := xaGtypDeref(nth(2, d), subst)
		if (r == nil) {
			return "vec"
		} else if alEqual(r, "__err__") {
			return []any{"g", "tuple", []any{"sym:err", "str"}}
		} else {
			rr := xaGtypResolveEval(nth(2, d), subst, nil)
			return xaGtypMkOr([]any{[]any{"g", "tuple", []any{"sym:ok", rr}}, []any{"g", "tuple", []any{"sym:err", "str"}}})
		}
	} else {
		return "vec"
	}
}

// Continuation handler for `xa-gtyp-cont-at` kind-12 frames (`xa-try`, `catch-return`, `return-val`): runs
// `xa-gtyp-chk-any-args` and preserves strict results of `xa-try` under `--strict-types`.
func xaGtypContAt12(val any, fr any, rem any, state any, dyn any) any {
	dyn1 := xaGtypChkAnyArgs(alVecRef(fr, 3), []any{val}, state, dyn)
	rt := func() any { if alEqual(alVecRef(fr, 3), "xa-try") { return xaGtypXatryRet(val, state, alHead(dyn1)) }; return alVecRef(fr, 1) }()
	return xaGtypCont(rt, alVecRef(fr, 2), rem, state, dyn1)
}

// Types `car`/`cadr` on a heterogeneous list `base` (`("h" "list" lits)`), preserving optional wrapping `optp`.
func xaGtypHlistCarRes(base any, optp any, state any, dyn any) any {
	r := xaGtypHlistElem(xaNthSafe(2, base), state, dyn)
	return alCons(func() any { if (alHead(r) == nil) { return nil }; return xaGtypOptRes(alHead(r), optp, alHead(alTail(r))) }(), alTail(r))
}

// True when `cdr`/`cddr` on heterogeneous list `base` should preserve its element list under `--strict-types`
// (leaving negative-obligation lists to fail at `cdr` via `xa-gtyp-read-neg-chk`).
func xaGtypHlistCdrKeepP(base any, state any, subst any) any {
	return alAnd(
		pairp(base),
		func() any {
			return alAnd(
				alEqual(alHead(base), "h"),
				func() any {
					return alAnd(
						alEqual(nth(1, base), "list"),
						func() any {
							return alAnd(alVecRef(state, 10), func() any { return (xaGtypEffClaimNegP(base, subst) == nil) })
						},
					)
				},
			)
		},
	)
}

// Common type of all field types when they are equal, closing heterogeneous closed records carrying typed `(pid M)`
// protocols (or nominal newtypes, function types, or rigid type parameters under `--strict-types`) to `(or ...)` so
// widening to `(map sym V)` cannot erase them, else nil (gradual `any`).
func xaGtrecCommonTypeClose(fields any, subst any) any {
	ct := xaGtrecCommonTypeLoop(
		alTail(fields),
		subst,
		xaGtypResolveEval(nth(2, alHead(fields)), subst, nil),
	)
	if (!(ct == nil)) {
		return ct
	} else {
		ftys := xaGtrecFieldTypes(fields, nil)
		if (alTruthy(xaGtypAnyTypedPidP(ftys, subst)) || alTruthy(xaGtypStrictAnyKeepP(ftys, subst))) {
			return xaGtypMkOr(xaGtypResolveList(ftys, subst, nil))
		} else {
			return nil
		}
	}
}

// Worker of `xa-gtrec-common-type-close` checking whether every remaining field resolves to `acc`.
func xaGtrecCommonTypeLoop(fields any, subst any, acc any) any {
	if (fields == nil) {
		return acc
	} else if alEqual(xaGtypResolveEval(nth(2, alHead(fields)), subst, nil), acc) {
		return xaGtrecCommonTypeLoop(alTail(fields), subst, acc)
	} else {
		return nil
	}
}

// Types `(vec-set|put v idx val)` on bare `"vec"` or heterogeneous `("h" "vec" lits)`: preserves closed element unions
// for literal heterogeneous vectors under `--strict-types` or when slots/value carry typed pids.
func xaGtypVecsetHetArm(hn any, t0 any, t1 any, tval any, state any, dyn any) any {
	dyn2 := xaGtypChkArgPairs(hn, []any{t1}, []any{"i64"}, state, dyn)
	lits := func() any { if (pairp(t0) && alEqual(alHead(t0), "h")) { return xaNthSafe(2, t0) }; return nil }()
	sub := alHead(dyn2)
	if (pairp(lits) &&
		(alTruthy(alVecRef(state, 10)) || alTruthy(xaGtypAnyTypedPidP(alCons(tval, lits), sub)))) {
		return xaGtypVecsetTupleDyn(t0, lits, tval, state, dyn2)
	} else {
		return alCons(xaGtypVecsetWiden(t0, tval, "vec", sub), dyn2)
	}
}

// Types `at`/`vec-ref` on a closed union by checking negative-obligation refusal first, then joining each member's element type.
func xaGtypEvalVecrefOr(hn any, ms any, t0 any, idx any, args_orig any, arg_vals any, env any, state any, dyn any) any {
	_nc := xaGtypVecrefNegChk(hn, t0, idx, state, alCons(nil, dyn))
	return xaGtypEvalVecrefOrLoop(hn, ms, args_orig, arg_vals, env, state, dyn, nil)
}

// Worker of `xa-gtyp-eval-vecref-or`.
func xaGtypEvalVecrefOrLoop(hn any, ms any, args_orig any, arg_vals any, env any, state any, dyn any, acc any) any {
	if (ms == nil) {
		return xaMtyJoinAll(reverse(acc), nil, dyn)
	} else {
		r := xaGtypEvalVecref(hn, args_orig, alCons(alHead(ms), alTail(arg_vals)), env, state, dyn)
		return xaGtypEvalVecrefOrLoop(
			hn,
			alTail(ms),
			args_orig,
			arg_vals,
			env,
			state,
			alTail(r),
			alCons(alHead(r), acc),
		)
	}
}

// Types `vec-set`/`put` on a closed union by checking the index and value against every member and joining the results.
func xaGtypEvalVecsetOr(hn any, ms any, args_orig any, arg_vals any, state any, dyn any) any {
	return xaGtypEvalVecsetOrLoop(hn, ms, args_orig, arg_vals, state, dyn, nil)
}

// Worker of `xa-gtyp-eval-vecset-or`.
func xaGtypEvalVecsetOrLoop(hn any, ms any, args_orig any, arg_vals any, state any, dyn any, acc any) any {
	if (ms == nil) {
		return xaMtyJoinAll(reverse(acc), nil, dyn)
	} else {
		r := xaGtypEvalVecset(hn, args_orig, alCons(alHead(ms), alTail(arg_vals)), state, dyn)
		return xaGtypEvalVecsetOrLoop(
			hn,
			alTail(ms),
			args_orig,
			arg_vals,
			state,
			alTail(r),
			alCons(alHead(r), acc),
		)
	}
}

// Types `at`/`vec-ref` on a tuple `("g" "tuple" ts)` with constant-index bounds checking or dynamic slot join.
func xaGtypEvalVecrefTuple(hn any, idx any, ts any, arg_vals any, state any, dyn any) any {
	dyn1 := xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{"i64"}, state, dyn)
	n := xaListLen(ts)
	if (numberp(idx) && (!f64p(idx))) {
		ridx := func() any { if (idx < 0) { return (n + idx) }; return idx }()
		if ((ridx < 0) || (ridx >= n)) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": tuple index ", alCat(alStr(idx), alCat(" out of bounds for ", alCat(alStr(n), "-tuple")))))))
		} else {
			return alCons(xaGtypResolveEval(nth(ridx, ts), alHead(dyn1), nil), dyn1)
		}
	} else {
		jr := xaGtypJoinList(ts, dyn1, alVecRef(state, 10))
		if (alEqual(alHead(jr), "__het__") &&
			(alTruthy(alVecRef(state, 10)) ||
				alTruthy(xaGtypTypeHasEffP(ts)) ||
				alTruthy(xaGtypAnyNegP(ts, alHead(alTail(jr)))) ||
				alTruthy(xaGtypAnyTypedPidP(ts, alHead(alTail(jr)))))) {
			return alCons(xaGtypMkOr(xaGtypResolveList(ts, alHead(alTail(jr)), nil)), alTail(jr))
		} else {
			return alCons(func() any { if alEqual(alHead(jr), "__het__") { return xaGtypMkJa(xaGtypResolveList(ts, alHead(alTail(jr)), nil)) }; return alHead(jr) }(), alTail(jr))
		}
	}
}

// Types `vec-set`/`put` on a tuple `t0 = ("g" "tuple" ts)` with constant-index bounds checking or dynamic slot update.
func xaGtypEvalVecsetTuple(hn any, t0 any, idx any, t1 any, tval any, state any, dyn any) any {
	dyn1 := xaGtypChkArgPairs(hn, []any{t1}, []any{"i64"}, state, dyn)
	ts := nth(2, t0)
	n := xaListLen(ts)
	if (numberp(idx) && (!f64p(idx))) {
		ridx := func() any { if (idx < 0) { return (n + idx) }; return idx }()
		if ((ridx < 0) || (ridx >= n)) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": tuple index ", alCat(alStr(idx), alCat(" out of bounds for ", alCat(alStr(n), "-tuple")))))))
		} else {
			dyn2 := xaGtypChkArgPairs(
				hn,
				[]any{tval},
				[]any{xaGtypBotExp(tval, nth(ridx, ts), alHead(dyn1))},
				state,
				dyn1,
			)
			return alCons(xaGtypResolveEval(
				[]any{"g", "tuple", xaGtypBotKeepSlots(ts, tval, ridx, 0, alHead(dyn2), nil)},
				alHead(dyn2),
				nil,
			), dyn2)
		}
	} else {
		fr := xaGtypFitsAllSlots(ts, tval, dyn1)
		if alTruthy(alHead(fr)) {
			return alCons(xaGtypResolveEval(
				[]any{"g", "tuple", xaGtypBotKeepSlots(ts, tval, nil, 0, alHead(alTail(fr)), nil)},
				alHead(alTail(fr)),
				nil,
			), alTail(fr))
		} else {
			return xaGtypVecsetTupleDyn(t0, ts, tval, state, dyn1)
		}
	}
}

// Extracts the lowercase struct name from `(quote __struct_<name>)`, or nil.
func xaGtypQuotedStructTag(q any) any {
	if (pairp(q) &&
		alEqual(alHead(q), alSym("quote")) &&
		pairp(alTail(q)) &&
		(alTail(alTail(q)) == nil) &&
		symbolp(nth(1, q))) {
		qs := stringDowncase(alStr(nth(1, q)))
		if ((alLen(qs) >= 10) && alEqual(alSub(qs, 0, 9), "__struct_")) {
			return alSub(qs, 9, alLen(qs))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Extracts the lowercase symbol name from `(quote <sym>)`, or nil.
func xaGtypQuotedSymTag(q any) any {
	if (pairp(q) &&
		alEqual(alHead(q), alSym("quote")) &&
		pairp(alTail(q)) &&
		(alTail(alTail(q)) == nil) &&
		symbolp(nth(1, q)) &&
		(!(nth(1, q) == nil))) {
		return stringDowncase(alStr(nth(1, q)))
	} else {
		return nil
	}
}

// Extracts `(var-name . is-vecref)` from an unshadowed `(at v 0)` or `(vec-ref v 0)` expression, or nil.
func xaGtypSlot0Var(e any, env any, state any) any {
	if (pairp(e) &&
		symbolp(alHead(e)) &&
		alTruthy(func() any {
			bn := xaBiName(alStr(alHead(e)))
			return alAnd(
				(alEqual(bn, "vec-ref") || alEqual(bn, "at")),
				func() any {
					return xaGtypUnshadowedBiP(alStr(alHead(e)), env, state)
				},
			)
		}()) &&
		alEqual(xaListLen(alTail(e)), 2) &&
		symbolp(nth(1, e)) &&
		(!(nth(1, e) == nil)) &&
		alEqual(nth(2, e), 0)) {
		return alCons(alStr(nth(1, e)), alEqual(xaBiName(alStr(alHead(e))), "vec-ref"))
	} else {
		return nil
	}
}

// True when union member `m` is NOT a tagged tuple whose slot-0 singleton symbol provably differs from `tag`.
func xaGtypTupleTagMayP(m any, tag any, subst any) any {
	d := xaGtypDeref(m, subst)
	if (pairp(d) && alEqual(alHead(d), "g") && alEqual(nth(1, d), "tuple") && pairp(nth(2, d))) {
		s0 := xaGtypDeref(alHead(nth(2, d)), subst)
		if alTruthy(xaSymLitP(s0)) {
			return alEqual(xaSymLitName(s0), tag)
		} else {
			return true
		}
	} else {
		return true
	}
}

// Filters closed-union members `ms` to those whose slot-0 tag can equal `tag`.
func xaGtypNarrowTupleTagMs(ms any, tag any, subst any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		return xaGtypNarrowTupleTagMs(
			alTail(ms),
			tag,
			subst,
			func() any { if alTruthy(xaGtypTupleTagMayP(alHead(ms), tag, subst)) { return alCons(alHead(ms), acc) }; return acc }(),
		)
	}
}

// Narrows a closed-union local in `env` on an unshadowed boxed-struct tag test `(eq (vec-ref v 0) '__struct_<base>)`
// or tagged-tuple discriminant test `(eq (at|vec-ref v 0) '<sym>)`. Only `vec-ref` narrows structs because `at` also
// indexes lists and pairs that can carry a struct tag symbol at index 0.
func xaGtypNarrowStructTagEnv(c any, mset any, env any, state any, dyn any) any {
	if (pairp(c) &&
		symbolp(alHead(c)) &&
		alEqual(xaListLen(alTail(c)), 2) &&
		alTruthy(func() any {
			rhn := alStr(alHead(c))
			return alAnd(alEqual(xaBiName(rhn), "eq"), func() any { return xaGtypUnshadowedBiP(rhn, env, state) })
		}())) {
		a := nth(1, c)
		b := nth(2, c)
		va := xaGtypSlot0Var(a, env, state)
		vb := func() any { if (va == nil) { return xaGtypSlot0Var(b, env, state) }; return nil }()
		vpr := func() any { if (!(va == nil)) { return va }; return vb }()
		vn := func() any { if pairp(vpr) { return alHead(vpr) }; return nil }()
		isVr := func() any { if pairp(vpr) { return alTail(vpr) }; return nil }()
		qexpr := func() any { if (!(va == nil)) { return b }; return a }()
		stag := func() any { if ((!(vn == nil)) && alTruthy(isVr)) { return xaGtypQuotedStructTag(qexpr) }; return nil }()
		qsym := func() any { if ((vn == nil) || (!(stag == nil))) { return nil }; return xaGtypQuotedSymTag(qexpr) }()
		if ((vn == nil) || ((stag == nil) && (qsym == nil)) || alTruthy(xaSbHasP(vn, mset))) {
			return env
		} else {
			hit := xaAvlGet(vn, alHead(env))
			if (hit == nil) {
				return env
			} else {
				cur := xaGtypDerefRaw(alTail(hit), alHead(dyn))
				if (xaGtypOrP(cur) == nil) {
					return env
				} else if (!(stag == nil)) {
					sres := xaGtypNarrowStructType(stag, cur, true, true, true, alHead(dyn), alVecRef(state, 3))
					if (sres == nil) {
						return env
					} else {
						return xaGtypEnvPut(vn, alTail(sres), env)
					}
				} else {
					ms := nth(1, cur)
					kept := xaGtypNarrowTupleTagMs(ms, qsym, alHead(dyn), nil)
					if (pairp(kept) && (xaListLen(kept) < xaListLen(ms))) {
						return xaGtypEnvPut(
							vn,
							func() any { if (alTail(kept) == nil) { return alHead(kept) }; return xaGtypMkOr(kept) }(),
							env,
						)
					} else {
						return env
					}
				}
			}
		}
	} else {
		return env
	}
}

