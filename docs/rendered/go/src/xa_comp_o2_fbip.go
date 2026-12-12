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

// Pushes a sequence onto the FBIP linear-spine verifier stack, passing `tail` only to the final expression.
func xaO2LinPushSeq(xs any, tail any, active any, shad any, stk any) any {
	if (xs == nil) {
		return stk
	} else if (alTail(xs) == nil) {
		return alCons([]any{alHead(xs), tail, active, shad}, stk)
	} else {
		return xaO2LinPushSeq(
			alTail(xs),
			tail,
			active,
			shad,
			alCons([]any{alHead(xs), nil, active, shad}, stk),
		)
	}
}

// Pushes non-tail expressions onto the FBIP linear-spine verifier stack.
func xaO2LinPushAllNontail(xs any, active any, shad any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaO2LinPushAllNontail(
			alTail(xs),
			active,
			shad,
			alCons([]any{alHead(xs), nil, active, shad}, stk),
		)
	}
}

// Validates and pushes `cond` tests (non-tail) and clause bodies onto the FBIP linear-spine verifier stack.
func xaO2LinPushCond(cls any, tail any, active any, shad any, stk any) any {
	if (cls == nil) {
		return alCons(true, stk)
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return nil
		} else if (alTail(cl) == nil) {
			return xaO2LinPushCond(
				alTail(cls),
				tail,
				active,
				shad,
				alCons([]any{alHead(cl), nil, active, shad}, stk),
			)
		} else {
			return xaO2LinPushCond(
				alTail(cls),
				tail,
				active,
				shad,
				alCons([]any{alHead(cl), nil, active, shad}, xaO2LinPushSeq(alTail(cl), tail, active, shad, stk)),
			)
		}
	}
}

// Validates and pushes `case` clause bodies onto the FBIP linear-spine verifier stack.
func xaO2LinPushCase(cls any, tail any, active any, shad any, stk any) any {
	if (cls == nil) {
		return alCons(true, stk)
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return nil
		} else {
			return xaO2LinPushCase(
				alTail(cls),
				tail,
				active,
				shad,
				xaO2LinPushSeq(alTail(cl), tail, active, shad, stk),
			)
		}
	}
}

// Finds a `let` binding `(tl (cdr active))` that transfers linear-spine ownership from `active` to `tl`.
func xaO2LinFindCdrAlias(bnds any, active any, shad any, idx any) any {
	if ((bnds == nil) || (!(xaSbHasP("cdr", shad) == nil))) {
		return nil
	} else {
		b := alHead(bnds)
		if alTruthy(xaO2IsCdrOfP(nth(1, b), active)) {
			return alCons(idx, alStr(xaMacBndVar(b)))
		} else {
			return xaO2LinFindCdrAlias(alTail(bnds), active, shad, (idx + 1))
		}
	}
}

// Collects all `let` RHSs other than the `cdr`-transfer binding for non-tail linearity checking.
func xaO2LinOtherRhss(bnds any, skip any, idx any, acc any) any {
	if (bnds == nil) {
		return reverse(acc)
	} else if alEqual(idx, skip) {
		return xaO2LinOtherRhss(alTail(bnds), skip, (idx + 1), acc)
	} else {
		return xaO2LinOtherRhss(alTail(bnds), skip, (idx + 1), alCons(nth(1, alHead(bnds)), acc))
	}
}

// FBIP linear-spine step for `let`: handles ownership transfer via `(tl (cdr active))` when `active` is dead afterward.
func xaO2LinLet(args any, tail any, active any, shad any, rem any) any {
	if ((pairp(args) == nil) ||
		(pairp(alTail(args)) == nil) ||
		(xaO2ScLetBndsOkP(alHead(args)) == nil)) {
		return nil
	} else {
		bnds := alHead(args)
		lbody := alTail(args)
		nshad := xaSymSetAddList(xaO2LetBndNames(bnds, nil), shad)
		ahit := func() any { if alTruthy(active) { return xaO2LinFindCdrAlias(bnds, active, shad, 0) }; return nil }()
		if (ahit == nil) {
			isshad := func() any { if alTruthy(active) { return xaO2BndNamesHasP(bnds, active) }; return nil }()
			nact := func() any { if alTruthy(isshad) { return nil }; return active }()
			s1 := xaO2LinPushSeq(lbody, tail, nact, nshad, rem)
			return alCons(true, xaO2LinPushAllNontail(xaO2CollectRhss(bnds, nil), active, shad, s1))
		} else {
			aidx := alHead(ahit)
			aname := alTail(ahit)
			if alTruthy(xaO2LetOtherBindsP(bnds, aidx, 0, aname)) {
				return nil
			} else if ((!(alEqual(aname, active))) && alTruthy(xaExprsUseVarP(lbody, active))) {
				return nil
			} else {
				orhs := xaO2LinOtherRhss(bnds, aidx, 0, nil)
				s1 := xaO2LinPushSeq(lbody, tail, aname, nshad, rem)
				return alCons(true, xaO2LinPushAllNontail(orhs, active, shad, s1))
			}
		}
	}
}

// FBIP linear-spine step for `let*`: tracks sequential `cdr` ownership transfer and variable shadowing.
func xaO2LinLetstar(args any, tail any, active any, shad any, rem any) any {
	if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
		return nil
	} else {
		bnds := alHead(args)
		lbody := alTail(args)
		if (bnds == nil) {
			return alCons(true, xaO2LinPushSeq(lbody, tail, active, shad, rem))
		} else {
			b0 := alHead(bnds)
			if ((pairp(b0) == nil) || (pairp(alTail(b0)) == nil) || (symbolp(xaMacBndVar(b0)) == nil)) {
				return nil
			} else {
				v0 := alStr(xaMacBndVar(b0))
				rhs0 := nth(1, b0)
				rest := alTail(bnds)
				rscope := func() any { if (rest == nil) { return lbody }; return []any{alCons(alSym("let*"), alCons(rest, lbody))} }()
				nshad := xaAvlPut(v0, true, shad)
				if (alTruthy(active) && (xaSbHasP("cdr", shad) == nil) && alTruthy(xaO2IsCdrOfP(rhs0, active))) {
					if ((!(alEqual(v0, active))) && alTruthy(xaExprsUseVarP(rscope, active))) {
						return nil
					} else {
						return alCons(true, xaO2LinPushSeq(rscope, tail, v0, nshad, rem))
					}
				} else {
					nact := func() any { if (alTruthy(active) && alEqual(v0, active)) { return nil }; return active }()
					s1 := xaO2LinPushSeq(rscope, tail, nact, nshad, rem)
					return alCons(true, alCons([]any{rhs0, nil, active, shad}, s1))
				}
			}
		}
	}
}

// Classifies parameter `k` in a self-TCO call as pass-through (`0`), `(cons e active)` (`1`), or reusable
// `(cons e (cdr active))` (`2`).
func xaO2LinSelfArgK(ak any, active any, shad any) any {
	if alTruthy(xaO2IsVarP(ak, active)) {
		return alCons(0, nil)
	} else if ((xaSbHasP("cdr", shad) == nil) && alTruthy(xaO2IsCdrOfP(ak, active))) {
		return alCons(0, nil)
	} else if (pairp(ak) &&
		symbolp(alHead(ak)) &&
		alEqual(alStr(alHead(ak)), "cons") &&
		(xaSbHasP("cons", shad) == nil) &&
		alEqual(xaListLen(alTail(ak)), 2)) {
		e := nth(1, ak)
		tl := nth(2, ak)
		if alTruthy(xaO2IsVarP(tl, active)) {
			return alCons(1, e)
		} else if ((xaSbHasP("cdr", shad) == nil) && alTruthy(xaO2IsCdrOfP(tl, active))) {
			return alCons(2, e)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Pushes all self-TCO call arguments other than linear parameter `k` as non-tail escape checks.
func xaO2LinPushOtherArgs(args any, idx any, k any, active any, shad any, stk any) any {
	if (args == nil) {
		return stk
	} else if alEqual(idx, k) {
		return xaO2LinPushOtherArgs(alTail(args), (idx + 1), k, active, shad, stk)
	} else {
		return xaO2LinPushOtherArgs(
			alTail(args),
			(idx + 1),
			k,
			active,
			shad,
			alCons([]any{alHead(args), nil, active, shad}, stk),
		)
	}
}

// Explicit-stack FBIP linear-spine checker proving a list parameter never escapes and has at least one
// reusable `(cons e (cdr xs))` self-TCO.
func xaO2LinLoop(stk any, fname any, arity any, k any, hasReuse any) any {
	if (stk == nil) {
		return hasReuse
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		expr := nth(0, it)
		tail := nth(1, it)
		active := nth(2, it)
		shad := nth(3, it)
		if symbolp(expr) {
			if (alTruthy(active) && alEqual(alStr(expr), active)) {
				return nil
			} else {
				return xaO2LinLoop(rem, fname, arity, k, hasReuse)
			}
		} else if (pairp(expr) == nil) {
			return xaO2LinLoop(rem, fname, arity, k, hasReuse)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaO2LinLoop(xaO2LinPushAllNontail(expr, active, shad, rem), fname, arity, k, hasReuse)
			} else {
				hn := alStr(hd)
				if (alTruthy(active) && alEqual(hn, active)) {
					return nil
				} else if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaO2LinLoop(rem, fname, arity, k, hasReuse)
				} else if alEqual(hn, "with-arena") {
					if (alTruthy(active) && alTruthy(xaExprsUseVarP(args, active))) {
						return nil
					} else {
						return xaO2LinLoop(xaO2LinPushAllNontail(args, nil, shad, rem), fname, arity, k, hasReuse)
					}
				} else if alEqual(hn, "__xa_uniq") {
					return xaO2LinLoop(
						func() any { if pairp(alTail(args)) { return alCons([]any{nth(1, args), tail, active, shad}, rem) }; return rem }(),
						fname,
						arity,
						k,
						hasReuse,
					)
				} else if alEqual(hn, "if") {
					return xaO2LinIf(args, tail, active, shad, rem, fname, arity, k, hasReuse)
				} else if (alEqual(hn, "and") || alEqual(hn, "or") || alEqual(hn, "progn")) {
					return xaO2LinLoop(xaO2LinPushSeq(args, tail, active, shad, rem), fname, arity, k, hasReuse)
				} else if alEqual(hn, "cond") {
					cr := xaO2LinPushCond(args, tail, active, shad, rem)
					if (cr == nil) {
						return nil
					} else {
						return xaO2LinLoop(alTail(cr), fname, arity, k, hasReuse)
					}
				} else if alEqual(hn, "case") {
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return nil
					} else {
						cr := xaO2LinPushCase(
							alTail(args),
							tail,
							active,
							shad,
							alCons([]any{alHead(args), nil, active, shad}, rem),
						)
						if (cr == nil) {
							return nil
						} else {
							return xaO2LinLoop(alTail(cr), fname, arity, k, hasReuse)
						}
					}
				} else if alEqual(hn, "let") {
					lr := xaO2LinLet(args, tail, active, shad, rem)
					if (lr == nil) {
						return nil
					} else {
						return xaO2LinLoop(alTail(lr), fname, arity, k, hasReuse)
					}
				} else if alEqual(hn, "let*") {
					lr := xaO2LinLetstar(args, tail, active, shad, rem)
					if (lr == nil) {
						return nil
					} else {
						return xaO2LinLoop(alTail(lr), fname, arity, k, hasReuse)
					}
				} else if alEqual(hn, "mv-let") {
					if ((pairp(args) == nil) ||
						(pairp(alTail(args)) == nil) ||
						(pairp(alTail(alTail(args))) == nil) ||
						(xaO2ScAllSymsP(alHead(args)) == nil)) {
						return nil
					} else {
						vars := alHead(args)
						nact := func() any { if (alTruthy(active) && alTruthy(xaEuvSymInListP(vars, active))) { return nil }; return active }()
						nshad := xaSymSetAddList(vars, shad)
						s1 := xaO2LinPushSeq(alTail(alTail(args)), tail, nact, nshad, rem)
						return xaO2LinLoop(alCons([]any{nth(1, args), nil, active, shad}, s1), fname, arity, k, hasReuse)
					}
				} else if alEqual(hn, "lambda") {
					if ((pairp(args) == nil) || (xaO2ScAllSymsP(alHead(args)) == nil)) {
						return nil
					} else if (alTruthy(active) &&
						(!(alTruthy(xaEuvSymInListP(alHead(args), active)))) &&
						alTruthy(xaExprsUseVarP(alTail(args), active))) {
						return nil
					} else {
						nshad := xaSymSetAddList(alHead(args), shad)
						return xaO2LinLoop(xaO2LinPushAllNontail(alTail(args), nil, nshad, rem), fname, arity, k, hasReuse)
					}
				} else if alEqual(hn, "__xa_setq") {
					if ((pairp(args) == nil) || (symbolp(alHead(args)) == nil) || (pairp(alTail(args)) == nil)) {
						return nil
					} else if (alTruthy(active) && alEqual(alStr(alHead(args)), active)) {
						return nil
					} else {
						return xaO2LinLoop(alCons([]any{nth(1, args), nil, active, shad}, rem), fname, arity, k, hasReuse)
					}
				} else if (alTruthy(active) && alTruthy(xaO2LinSafeReadP(hn, args, active, shad))) {
					return xaO2LinLoop(rem, fname, arity, k, hasReuse)
				} else if (alEqual(hn, fname) && (xaSbHasP(hn, shad) == nil)) {
					if ((tail == nil) || (active == nil) || (!(alEqual(xaListLen(args), arity)))) {
						return nil
					} else {
						akres := xaO2LinSelfArgK(nth(k, args), active, shad)
						if (akres == nil) {
							return nil
						} else {
							kind := alHead(akres)
							nreuse := func() any { if alEqual(kind, 2) { return true }; return hasReuse }()
							s1 := xaO2LinPushOtherArgs(args, 0, k, active, shad, rem)
							s2 := func() any { if alEqual(kind, 0) { return s1 }; return alCons([]any{alTail(akres), nil, active, shad}, s1) }()
							return xaO2LinLoop(s2, fname, arity, k, nreuse)
						}
					}
				} else {
					return xaO2LinLoop(xaO2LinPushAllNontail(args, active, shad, rem), fname, arity, k, hasReuse)
				}
			}
		}
	}
}

// FBIP linear-spine step for 2- and 3-arg `if`, keeping condition non-tail and propagating `tail` to branches.
func xaO2LinIf(args any, tail any, active any, shad any, rem any, fname any, arity any, k any, hasReuse any) any {
	argc := xaListLen(args)
	if alEqual(argc, 2) {
		s1 := alCons([]any{nth(1, args), tail, active, shad}, rem)
		return xaO2LinLoop(alCons([]any{alHead(args), nil, active, shad}, s1), fname, arity, k, hasReuse)
	} else if alEqual(argc, 3) {
		s1 := alCons([]any{nth(2, args), tail, active, shad}, rem)
		s2 := alCons([]any{nth(1, args), tail, active, shad}, s1)
		return xaO2LinLoop(alCons([]any{alHead(args), nil, active, shad}, s2), fname, arity, k, hasReuse)
	} else {
		return xaO2LinLoop(xaO2LinPushAllNontail(args, active, shad, rem), fname, arity, k, hasReuse)
	}
}

// Whitelist of non-escaping reads (`car`, `null`, `pairp`) permitted on an active FBIP linear-spine variable.
func xaO2LinSafeReadP(hn any, args any, active any, shad any) any {
	if ((!(xaSbHasP(hn, shad) == nil)) || (!(alEqual(xaListLen(args), 1)))) {
		return nil
	} else {
		a0 := alHead(args)
		if alEqual(hn, "car") {
			return xaO2IsVarP(a0, active)
		} else if (alEqual(hn, "null") || alEqual(hn, "pairp")) {
			return alOr(
				xaO2IsVarP(a0, active),
				func() any {
					return alAnd((xaSbHasP("cdr", shad) == nil), func() any { return xaO2IsCdrOfP(a0, active) })
				},
			)
		} else {
			return nil
		}
	}
}

// Verifies whether parameter `k` of a function satisfies FBIP linear-spine ownership across its body.
func xaO2CheckLinearBody(fname any, arity any, k any, pname any, params any, body any) any {
	shad0 := xaSymSetAddList(params, nil)
	return xaO2LinLoop(xaO2LinPushSeq(body, true, pname, shad0, nil), fname, arity, k, nil)
}

// Ensures `car`, `cdr`, `null`, and `pairp` are unshadowed before certifying a function for FBIP linear-spine reuse.
func xaO2LinReadsUnshadowedP(bs any) any {
	return ((xaO2ShadowedP("car", bs) == nil) &&
		(xaO2ShadowedP("cdr", bs) == nil) &&
		(xaO2ShadowedP("null", bs) == nil) &&
		(xaO2ShadowedP("pairp", bs) == nil))
}

// Computes initial per-parameter FBIP linear-spine candidate flags for unmutated, uncaptured parameters.
func xaO2LinInitFlags(fname any, arity any, params any, idx any, allparams any, body any, mset any, cset any, has1 any, acc any, bs any) any {
	if (params == nil) {
		if alTruthy(has1) {
			return alCons(true, reverse(acc))
		} else {
			return nil
		}
	} else {
		pn := alStr(alHead(params))
		ok := alAnd(
			(xaSbHasP(pn, mset) == nil),
			func() any {
				return alAnd(
					(xaSbHasP(pn, cset) == nil),
					func() any {
						return alAnd(
							xaO2LinReadsUnshadowedP(bs),
							func() any {
								return xaO2CheckLinearBody(fname, arity, idx, pn, allparams, body)
							},
						)
					},
				)
			},
		)
		flg := func() any { if alTruthy(ok) { return 1 }; return 0 }()
		nh := func() any { if alTruthy(ok) { return true }; return has1 }()
		return xaO2LinInitFlags(
			fname,
			arity,
			alTail(params),
			(idx + 1),
			allparams,
			body,
			mset,
			cset,
			nh,
			alCons(flg, acc),
			bs,
		)
	}
}

// Spine-walking step for `xa-o2-body-mentions-tbl-loop` pushing only nested compound subforms onto `stk`.
func xaO2BodyMentionsSpine(e any, stk any, tbl any) any {
	if pairp(e) {
		hd := alHead(e)
		if symbolp(hd) {
			if alTruthy(xaSbHasP(alStr(hd), tbl)) {
				return true
			} else {
				return xaO2BodyMentionsSpine(alTail(e), stk, tbl)
			}
		} else if pairp(hd) {
			return xaO2BodyMentionsSpine(alTail(e), alCons(hd, stk), tbl)
		} else {
			return xaO2BodyMentionsSpine(alTail(e), stk, tbl)
		}
	} else if (symbolp(e) && alTruthy(xaSbHasP(alStr(e), tbl))) {
		return true
	} else {
		return xaO2BodyMentionsTblLoop(stk, tbl)
	}
}

// Fast O(AST) membership scan returning true if any symbol in `stk` appears as a key in `tbl`.
func xaO2BodyMentionsTblLoop(stk any, tbl any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if pairp(e) {
			return xaO2BodyMentionsSpine(e, rem, tbl)
		} else if symbolp(e) {
			if alTruthy(xaSbHasP(alStr(e), tbl)) {
				return true
			} else {
				return xaO2BodyMentionsTblLoop(rem, tbl)
			}
		} else {
			return xaO2BodyMentionsTblLoop(rem, tbl)
		}
	}
}

// Explicit-stack single-pass bitmask scan of a function body for FBIP eligibility:
// bit 0 = self-call `fname`, bit 1 = `cons`, bit 2 = vector-set/`put`/`axpy`, bit 3 = `map-put`/`put`, bit 4 = `reverse`.
// Walks all sub-forms without skipping `quote`/`__xa_vec_lit` heads so executable `(case k (quote ...))` /
// `(let ((quote ...)))` forms are never missed; exact FBIP verifiers run next on matching candidates.
func xaO2FbipBodyMaskLoop(stk any, fname any, mask any) any {
	if ((stk == nil) || (mask == 31)) {
		return mask
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (pairp(e) == nil) {
			return xaO2FbipBodyMaskLoop(rem, fname, mask)
		} else {
			hd := alHead(e)
			if symbolp(hd) {
				hn := alStr(hd)
				m1 := func() any { if alEqual(hn, fname) { return (mask | 1) }; return mask }()
				m2 := func() any {
					if alEqual(hn, "cons") {
						return (m1 | 2)
					} else if alEqual(hn, "put") {
						return (m1 | 12)
					} else if alEqual(hn, "map-put") {
						return (m1 | 8)
					} else if alEqual(hn, "reverse") {
						return (m1 | 16)
					} else if (alEqual(hn, "i64-vec-set") ||
						alEqual(hn, "vec-set") ||
						alEqual(hn, "f64-vec-set") ||
						alEqual(hn, "f32-vec-set") ||
						alEqual(hn, "i32-vec-set") ||
						alEqual(hn, "u8-vec-set") ||
						alEqual(hn, "u8-vec-set-u16") ||
						alEqual(hn, "u8-vec-set-u32") ||
						alEqual(hn, "u8-vec-set-u56") ||
						alEqual(hn, "f64-vec-axpy")) {
						return (m1 | 4)
					} else {
						return m1
					}
				}()
				return xaO2FbipBodyMaskLoop(alCons(alTail(e), rem), fname, m2)
			} else {
				return xaO2FbipBodyMaskLoop(alCons(hd, alCons(alTail(e), rem)), fname, mask)
			}
		}
	}
}

// Verifies an external call-site argument builds a freshly owned list spine (`nil`, `list`, or nested
// `cons` ending in fresh spine).
func xaO2FreshSpineP(expr any, shad any, mod any) any {
	if (expr == nil) {
		return true
	} else if symbolp(expr) {
		return (alEqual(alStr(expr), "nil") && (xaSbHasP("nil", shad) == nil))
	} else if (pairp(expr) == nil) {
		return nil
	} else {
		hd := alHead(expr)
		if (symbolp(hd) == nil) {
			return nil
		} else {
			hn := alStr(hd)
			if alEqual(hn, "list") {
				return ((xaSbHasP("list", shad) == nil) && (xaSbGet("list", xaCmodXcmfuns(mod)) == nil))
			} else if alEqual(hn, "cons") {
				if ((xaSbHasP("cons", shad) == nil) &&
					(xaSbGet("cons", xaCmodXcmfuns(mod)) == nil) &&
					pairp(alTail(expr)) &&
					pairp(alTail(alTail(expr))) &&
					(alTail(alTail(alTail(expr))) == nil)) {
					return xaO2FreshSpineP(nth(2, expr), shad, mod)
				} else {
					return nil
				}
			} else if alEqual(hn, "quote") {
				return (pairp(alTail(expr)) && (nth(1, expr) == nil) && (alTail(alTail(expr)) == nil))
			} else {
				return nil
			}
		}
	}
}

// Intersects an external call site's fresh-spine proofs against a callee's FBIP linear-spine parameter flags.
func xaO2LinMergeExt(args any, flags any, shad any, mod any, acc any) any {
	if (flags == nil) {
		return reverse(acc)
	} else {
		flg := alHead(flags)
		if alEqual(flg, 0) {
			return xaO2LinMergeExt(alTail(args), alTail(flags), shad, mod, alCons(0, acc))
		} else if alTruthy(xaO2FreshSpineP(alHead(args), shad, mod)) {
			return xaO2LinMergeExt(alTail(args), alTail(flags), shad, mod, alCons(1, acc))
		} else {
			return xaO2LinMergeExt(alTail(args), alTail(flags), shad, mod, alCons(0, acc))
		}
	}
}

// Records a direct call site against the FBIP linear-spine table, marking escape on arity mismatch and
// skipping self-calls.
func xaO2LinRecordCall(hname any, args any, curfn any, shad any, mod any, tbl any) any {
	hit := xaSbGet(hname, tbl)
	if (hit == nil) {
		return tbl
	} else {
		ent := alTail(hit)
		if alEqual(nth(1, ent), 1) {
			return tbl
		} else {
			frec := alTail(xaSbGet(hname, xaCmodXcmfuns(mod)))
			if (!(alEqual(xaListLen(args), nth(1, frec)))) {
				return xaFpMarkEscape(hname, tbl)
			} else if alEqual(hname, curfn) {
				return tbl
			} else {
				nflags := xaO2LinMergeExt(args, nth(2, ent), shad, mod, nil)
				return xaSbPut(hname, []any{1, 0, nflags}, tbl)
			}
		}
	}
}

// Explicit-stack call-site and escape scanner verifying all external callers pass fresh spines to FBIP
// linear-spine callees.
func xaO2LinScanLoop(stk any, curfn any, mod any, tbl any) any {
	if (stk == nil) {
		return tbl
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		expr := alHead(top)
		shad := alTail(top)
		if symbolp(expr) {
			nm := alStr(expr)
			if (xaSbHasP(nm, shad) == nil) {
				return xaO2LinScanLoop(rem, curfn, mod, xaFpMarkEscape(nm, tbl))
			} else {
				return xaO2LinScanLoop(rem, curfn, mod, tbl)
			}
		} else if (pairp(expr) == nil) {
			return xaO2LinScanLoop(rem, curfn, mod, tbl)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaO2LinScanLoop(xaPushExprsWith(shad, rem, expr), curfn, mod, tbl)
			} else {
				hn := alStr(hd)
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaO2LinScanLoop(rem, curfn, mod, tbl)
				} else if alEqual(hn, "case") {
					return xaO2LinScanLoop(
						alCons(alCons(alHead(args), shad), xaPushCaseClauses(alTail(args), shad, rem)),
						curfn,
						mod,
						tbl,
					)
				} else if alEqual(hn, "let") {
					bnds := alHead(args)
					s1 := xaPushLetRhss(bnds, shad, rem)
					nshad := xaSymSetAddList(xaO2LetBndNames(bnds, nil), shad)
					return xaO2LinScanLoop(xaPushExprsWith(nshad, s1, alTail(args)), curfn, mod, tbl)
				} else if alEqual(hn, "let*") {
					res := xaO2OrdPushLetstar(alHead(args), shad, rem)
					return xaO2LinScanLoop(xaPushExprsWith(alHead(res), alTail(res), alTail(args)), curfn, mod, tbl)
				} else if alEqual(hn, "mv-let") {
					s1 := alCons(alCons(nth(1, args), shad), rem)
					nshad := xaSymSetAddList(alHead(args), shad)
					return xaO2LinScanLoop(xaPushExprsWith(nshad, s1, alTail(alTail(args))), curfn, mod, tbl)
				} else if alEqual(hn, "lambda") {
					nshad := xaSymSetAddList(alHead(args), shad)
					return xaO2LinScanLoop(xaPushExprsWith(nshad, rem, alTail(args)), curfn, mod, tbl)
				} else if alEqual(hn, "cond") {
					return xaO2LinScanLoop(xaPushCondClauses(args, shad, rem), curfn, mod, tbl)
				} else if alEqual(hn, "__xa_setq") {
					return xaO2LinScanLoop(alCons(alCons(nth(1, args), shad), rem), curfn, mod, tbl)
				} else {
					tbl2 := func() any { if (xaSbHasP(hn, shad) == nil) { return xaO2LinRecordCall(hn, args, curfn, shad, mod, tbl) }; return tbl }()
					return xaO2LinScanLoop(xaPushExprsWith(shad, rem, args), curfn, mod, tbl2)
				}
			}
		}
	}
}

// Scans every function body in the module to validate external callers of FBIP linear-spine candidates.
func xaO2LinScanDefuns(names any, mod any, tbl any) any {
	if (names == nil) {
		return tbl
	} else {
		fn := alHead(names)
		frec := alTail(xaSbGet(fn, xaCmodXcmfuns(mod)))
		body := nth(3, frec)
		if (xaO2BodyMentionsTblLoop(body, tbl) == nil) {
			return xaO2LinScanDefuns(alTail(names), mod, tbl)
		} else {
			shad0 := xaSymSetAddList(nth(2, frec), nil)
			stk0 := xaPushExprsWith(shad0, nil, body)
			tbl2 := xaO2LinScanLoop(stk0, fn, mod, tbl)
			return xaO2LinScanDefuns(alTail(names), mod, tbl2)
		}
	}
}

// Rejects FBIP linear-spine analysis module-wide if any user function redefines `car`, `cdr`, `cons`,
// `null`, or `pairp`.
func xaO2LinOpsShadowedP(funs any) any {
	return ((!(xaSbGet("car", funs) == nil)) ||
		(!(xaSbGet("cdr", funs) == nil)) ||
		(!(xaSbGet("cons", funs) == nil)) ||
		(!(xaSbGet("null", funs) == nil)) ||
		(!(xaSbGet("pairp", funs) == nil)))
}

// Collects parameter names whose finalized FBIP linear-ownership flag remained `1`.
func xaO2LinCollectNames(params any, flags any, acc any) any {
	if (params == nil) {
		return reverse(acc)
	} else if alEqual(alHead(flags), 1) {
		return xaO2LinCollectNames(alTail(params), alTail(flags), alCons(alStr(alHead(params)), acc))
	} else {
		return xaO2LinCollectNames(alTail(params), alTail(flags), acc)
	}
}

// Extracts proven linear-spine parameter name lists for called, non-escaped functions into the FBIP table.
func xaO2LinFinalize(names any, funs any, rawtbl any, out any) any {
	if (names == nil) {
		return out
	} else {
		fn := alHead(names)
		hit := xaSbGet(fn, rawtbl)
		if (hit == nil) {
			return xaO2LinFinalize(alTail(names), funs, rawtbl, out)
		} else {
			ent := alTail(hit)
			if (alEqual(nth(0, ent), 1) && alEqual(nth(1, ent), 0)) {
				params := nth(2, alTail(xaSbGet(fn, funs)))
				pnames := xaO2LinCollectNames(params, nth(2, ent), nil)
				if (pnames == nil) {
					return xaO2LinFinalize(alTail(names), funs, rawtbl, out)
				} else {
					return xaO2LinFinalize(alTail(names), funs, rawtbl, xaSbPut(fn, pnames, out))
				}
			} else {
				return xaO2LinFinalize(alTail(names), funs, rawtbl, out)
			}
		}
	}
}

// Verifies an external argument expression allocates a fresh, unaliased vector (`vec`, `vec-make`, `(apply vec ...)`,
// `*-vec-make`/`from-list`/`set`/`add`/`scale`/`axpy`).
func xaO2FreshVecP(expr any, shad any, mod any) any {
	uexpr := func() any {
		if (pairp(expr) &&
			symbolp(alHead(expr)) &&
			alEqual(alStr(alHead(expr)), "__xa_uniq") &&
			pairp(alTail(alTail(expr)))) {
			return nth(2, expr)
		} else {
			return expr
		}
	}()
	if ((pairp(uexpr) == nil) || (symbolp(alHead(uexpr)) == nil)) {
		return nil
	} else {
		hn := alStr(alHead(uexpr))
		funs := xaCmodXcmfuns(mod)
		if ((!(xaSbHasP(hn, shad) == nil)) || (!(xaSbGet(hn, funs) == nil))) {
			return nil
		} else {
			argc := xaListLen(alTail(uexpr))
			if alEqual(hn, "vec") {
				return true
			} else if (alEqual(hn, "apply") && (argc >= 2) && symbolp(nth(1, uexpr))) {
				fnm := alStr(nth(1, uexpr))
				return (alEqual(fnm, "__xa_b_vec") ||
					(alEqual(fnm, "vec") && (xaSbHasP(fnm, shad) == nil) && (xaSbGet(fnm, funs) == nil)))
			} else if alEqual(argc, 1) {
				return xaStrIn(
					hn,
					"i64-vec-from-list",
					"f64-vec-from-list",
					"f32-vec-from-list",
					"i32-vec-from-list",
					"u8-vec-from-list",
				)
			} else if alEqual(argc, 2) {
				return xaStrIn(
					hn,
					"vec-make",
					"i64-vec-make",
					"f64-vec-make",
					"f64-vec-add",
					"f64-vec-mul",
					"f64-vec-scale",
					"f32-vec-make",
					"f32-vec-add",
					"f32-vec-scale",
					"i32-vec-make",
					"i32-vec-add",
					"u8-vec-make",
				)
			} else if alEqual(argc, 3) {
				return xaStrIn(
					hn,
					"i64-vec-set",
					"vec-set",
					"f64-vec-set",
					"f64-vec-axpy",
					"f32-vec-set",
					"i32-vec-set",
					"u8-vec-set",
					"u8-vec-set-u16",
					"u8-vec-set-u32",
					"u8-vec-set-u56",
				)
			} else {
				return nil
			}
		}
	}
}

// Pushes a sequence onto the FBIP flat-vector linear-ownership stack, forwarding `tail` only to the last form.
func xaO2VlinPushSeq(xs any, tail any, active any, shad any, stk any) any {
	if (xs == nil) {
		return stk
	} else if (alTail(xs) == nil) {
		return alCons([]any{alHead(xs), tail, active, shad}, stk)
	} else {
		return xaO2VlinPushSeq(
			alTail(xs),
			tail,
			active,
			shad,
			alCons([]any{alHead(xs), nil, active, shad}, stk),
		)
	}
}

// Pushes non-tail expressions onto the FBIP flat-vector linear-ownership stack.
func xaO2VlinPushNontail(xs any, active any, shad any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaO2VlinPushNontail(alTail(xs), active, shad, alCons([]any{alHead(xs), nil, active, shad}, stk))
	}
}

// Pushes all self-TCO arguments except flat-vector parameter `k` as non-tail non-escape checks.
func xaO2VlinPushOtherArgs(args any, idx any, k any, active any, shad any, stk any) any {
	if (args == nil) {
		return stk
	} else if alEqual(idx, k) {
		return xaO2VlinPushOtherArgs(alTail(args), (idx + 1), k, active, shad, stk)
	} else {
		return xaO2VlinPushOtherArgs(
			alTail(args),
			(idx + 1),
			k,
			active,
			shad,
			alCons([]any{alHead(args), nil, active, shad}, stk),
		)
	}
}

// Validates and pushes `cond` tests (non-tail) and clause bodies onto the FBIP flat-vector linearity stack.
func xaO2VlinPushCond(cls any, tail any, active any, shad any, stk any) any {
	if (cls == nil) {
		return alCons(true, stk)
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return nil
		} else {
			s1 := func() any { if pairp(alTail(cl)) { return xaO2VlinPushSeq(alTail(cl), tail, active, shad, stk) }; return stk }()
			return xaO2VlinPushCond(
				alTail(cls),
				tail,
				active,
				shad,
				alCons([]any{alHead(cl), nil, active, shad}, s1),
			)
		}
	}
}

// Validates and pushes `case` clause bodies onto the FBIP flat-vector linearity stack.
func xaO2VlinPushCase(cls any, tail any, active any, shad any, stk any) any {
	if (cls == nil) {
		return alCons(true, stk)
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return nil
		} else {
			return xaO2VlinPushCase(
				alTail(cls),
				tail,
				active,
				shad,
				xaO2VlinPushSeq(alTail(cl), tail, active, shad, stk),
			)
		}
	}
}

// Verifies `let` bindings have bare symbol binders before FBIP flat-vector linearity analysis.
func xaO2VlinLetBndsOkP(bnds any) any {
	if (bnds == nil) {
		return true
	} else {
		b := alHead(bnds)
		if (pairp(b) && symbolp(alHead(b)) && pairp(alTail(b))) {
			return xaO2VlinLetBndsOkP(alTail(bnds))
		} else {
			return nil
		}
	}
}

// Sequentially queues `let*` RHSs and tracks shadowing of the active FBIP flat-vector variable.
func xaO2VlinLetstarStep(bnds any, lbody any, tail any, active any, shad any, rem any) any {
	if (bnds == nil) {
		return alCons(true, xaO2VlinPushSeq(lbody, tail, active, shad, rem))
	} else {
		b0 := alHead(bnds)
		if ((pairp(b0) == nil) || (symbolp(alHead(b0)) == nil) || (pairp(alTail(b0)) == nil)) {
			return nil
		} else {
			v0 := alStr(alHead(b0))
			nact := func() any { if (alTruthy(active) && alEqual(v0, active)) { return nil }; return active }()
			nshad := xaAvlPut(v0, true, shad)
			return xaO2VlinLetstarStep(
				alTail(bnds),
				lbody,
				tail,
				nact,
				nshad,
				alCons([]any{nth(1, b0), nil, active, shad}, rem),
			)
		}
	}
}

// Whitelist of non-escaping vector reads (`*-vec-len`/`sum`/`ref`/`dot`/`find`/`p`, `at`, `len`) allowed on
// an active FBIP vector.
func xaO2VlinSafeReadPush(hn any, args any, active any, shad any, funs any, rem any) any {
	if ((!(xaSbHasP(hn, shad) == nil)) || (!(xaSbGet(hn, funs) == nil))) {
		return nil
	} else {
		argc := xaListLen(args)
		if alEqual(argc, 1) {
			if (alTruthy(xaStrIn(
					hn,
					"i64-vec-len",
					"i64-vec-sum",
					"vec-len",
					"f64-vec-len",
					"f64-vec-sum",
					"f64-vecp",
					"f32-vec-len",
					"f32-vec-sum",
					"f32-vecp",
					"i32-vec-len",
					"i32-vec-sum",
					"i32-vecp",
					"u8-vec-len",
					"u8-vec-sum",
					"u8-vecp",
					"len",
					"vecp",
					"i64-vecp",
				)) &&
				alTruthy(xaO2IsVarP(alHead(args), active))) {
				return alCons(true, rem)
			} else {
				return nil
			}
		} else if alEqual(argc, 2) {
			if alTruthy(xaStrIn(
				hn,
				"i64-vec-ref",
				"vec-ref",
				"f64-vec-ref",
				"f32-vec-ref",
				"i32-vec-ref",
				"u8-vec-ref",
				"u8-vec-u16-at",
				"u8-vec-u32-at",
				"u8-vec-u56-at",
				"at",
			)) {
				if alTruthy(xaO2IsVarP(alHead(args), active)) {
					return alCons(true, alCons([]any{nth(1, args), nil, active, shad}, rem))
				} else {
					return nil
				}
			} else if alTruthy(xaStrIn(hn, "f64-vec-dot", "f32-vec-dot", "i32-vec-dot")) {
				a0 := alHead(args)
				a1 := nth(1, args)
				if alTruthy(xaO2IsVarP(a0, active)) {
					if alTruthy(xaO2IsVarP(a1, active)) {
						return alCons(true, rem)
					} else {
						return alCons(true, alCons([]any{a1, nil, active, shad}, rem))
					}
				} else if alTruthy(xaO2IsVarP(a1, active)) {
					return alCons(true, alCons([]any{a0, nil, active, shad}, rem))
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else if (alEqual(argc, 3) && alEqual(hn, "u8-vec-find") && alTruthy(xaO2IsVarP(alHead(args), active))) {
			return alCons(true, alCons([]any{nth(1, args), nil, active, shad}, alCons([]any{nth(2, args), nil, active, shad}, rem)))
		} else if (alEqual(argc, 5) && alEqual(hn, "u8-vec-eq-range")) {
			a0 := alHead(args)
			a2 := nth(2, args)
			o1 := []any{nth(1, args), nil, active, shad}
			o3 := []any{nth(3, args), nil, active, shad}
			o4 := []any{nth(4, args), nil, active, shad}
			base := alCons(o1, alCons(o3, alCons(o4, rem)))
			if alTruthy(xaO2IsVarP(a0, active)) {
				if alTruthy(xaO2IsVarP(a2, active)) {
					return alCons(true, base)
				} else {
					return alCons(true, alCons([]any{a2, nil, active, shad}, base))
				}
			} else if alTruthy(xaO2IsVarP(a2, active)) {
				return alCons(true, alCons([]any{a0, nil, active, shad}, base))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Recognizes pass-through (`0`) or in-place updatable (`1`: `*-vec-set`, `put`, `f64-vec-axpy`) self-TCO
// arguments for flat-vector FBIP.
func xaO2VlinSelfArgK(ak any, active any, shad any, funs any) any {
	if alTruthy(xaO2IsVarP(ak, active)) {
		return alCons(0, nil)
	} else if ((pairp(ak) == nil) || (symbolp(alHead(ak)) == nil)) {
		return nil
	} else {
		op := alStr(alHead(ak))
		args := alTail(ak)
		if ((!(xaSbHasP(op, shad) == nil)) || (!(xaSbGet(op, funs) == nil))) {
			return nil
		} else if (!(alEqual(xaListLen(args), 3))) {
			return nil
		} else if (alEqual(op, "i64-vec-set") ||
			alEqual(op, "vec-set") ||
			alEqual(op, "f64-vec-set") ||
			alEqual(op, "put") ||
			alEqual(op, "f32-vec-set") ||
			alEqual(op, "i32-vec-set") ||
			alEqual(op, "u8-vec-set") ||
			alEqual(op, "u8-vec-set-u16") ||
			alEqual(op, "u8-vec-set-u32") ||
			alEqual(op, "u8-vec-set-u56")) {
			if alTruthy(xaO2IsVarP(alHead(args), active)) {
				return alCons(1, []any{nth(1, args), nth(2, args)})
			} else {
				return nil
			}
		} else if (alEqual(op, "f64-vec-axpy") && alTruthy(xaO2IsVarP(nth(2, args), active))) {
			return alCons(1, []any{alHead(args), nth(1, args)})
		} else {
			return nil
		}
	}
}

// Explicit-stack FBIP flat-vector linearity checker proving a vector parameter never escapes and has an
// in-place self-TCO update.
func xaO2VlinLoop(stk any, fname any, arity any, k any, funs any, hasReuse any) any {
	if (stk == nil) {
		return hasReuse
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		expr := nth(0, it)
		tail := nth(1, it)
		active := nth(2, it)
		shad := nth(3, it)
		if symbolp(expr) {
			if (alTruthy(active) && alEqual(alStr(expr), active)) {
				if alTruthy(tail) {
					return xaO2VlinLoop(rem, fname, arity, k, funs, hasReuse)
				} else {
					return nil
				}
			} else {
				return xaO2VlinLoop(rem, fname, arity, k, funs, hasReuse)
			}
		} else if (pairp(expr) == nil) {
			return xaO2VlinLoop(rem, fname, arity, k, funs, hasReuse)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaO2VlinLoop(xaO2VlinPushNontail(expr, active, shad, rem), fname, arity, k, funs, hasReuse)
			} else {
				hn := alStr(hd)
				if (alTruthy(active) && alEqual(hn, active)) {
					return nil
				} else if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaO2VlinLoop(rem, fname, arity, k, funs, hasReuse)
				} else if alEqual(hn, "with-arena") {
					if (alTruthy(active) && alTruthy(xaExprsUseVarP(args, active))) {
						return nil
					} else {
						return xaO2VlinLoop(xaO2VlinPushNontail(args, nil, shad, rem), fname, arity, k, funs, hasReuse)
					}
				} else if alEqual(hn, "__xa_uniq") {
					return xaO2VlinLoop(
						func() any { if pairp(alTail(args)) { return alCons([]any{nth(1, args), tail, active, shad}, rem) }; return rem }(),
						fname,
						arity,
						k,
						funs,
						hasReuse,
					)
				} else if alEqual(hn, "if") {
					argc := xaListLen(args)
					if alEqual(argc, 2) {
						s1 := alCons([]any{nth(1, args), tail, active, shad}, rem)
						return xaO2VlinLoop(
							alCons([]any{alHead(args), nil, active, shad}, s1),
							fname,
							arity,
							k,
							funs,
							hasReuse,
						)
					} else if alEqual(argc, 3) {
						s1 := alCons([]any{nth(2, args), tail, active, shad}, rem)
						s2 := alCons([]any{nth(1, args), tail, active, shad}, s1)
						return xaO2VlinLoop(
							alCons([]any{alHead(args), nil, active, shad}, s2),
							fname,
							arity,
							k,
							funs,
							hasReuse,
						)
					} else {
						return xaO2VlinLoop(xaO2VlinPushNontail(args, active, shad, rem), fname, arity, k, funs, hasReuse)
					}
				} else if (alEqual(hn, "and") || alEqual(hn, "or") || alEqual(hn, "progn")) {
					return xaO2VlinLoop(xaO2VlinPushSeq(args, tail, active, shad, rem), fname, arity, k, funs, hasReuse)
				} else if alEqual(hn, "cond") {
					cr := xaO2VlinPushCond(args, tail, active, shad, rem)
					if (cr == nil) {
						return nil
					} else {
						return xaO2VlinLoop(alTail(cr), fname, arity, k, funs, hasReuse)
					}
				} else if alEqual(hn, "case") {
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return nil
					} else {
						cr := xaO2VlinPushCase(
							alTail(args),
							tail,
							active,
							shad,
							alCons([]any{alHead(args), nil, active, shad}, rem),
						)
						if (cr == nil) {
							return nil
						} else {
							return xaO2VlinLoop(alTail(cr), fname, arity, k, funs, hasReuse)
						}
					}
				} else if alEqual(hn, "let") {
					if ((pairp(args) == nil) ||
						(pairp(alTail(args)) == nil) ||
						(xaO2VlinLetBndsOkP(alHead(args)) == nil)) {
						return nil
					} else {
						bnds := alHead(args)
						nact := func() any { if (alTruthy(active) && alTruthy(xaEuvBndsHasP(bnds, active))) { return nil }; return active }()
						nshad := xaSymSetAddList(xaLetBindNames(bnds, nil), shad)
						s1 := xaO2VlinPushSeq(alTail(args), tail, nact, nshad, rem)
						return xaO2VlinLoop(
							xaO2VlinPushNontail(xaO2CollectRhss(bnds, nil), active, shad, s1),
							fname,
							arity,
							k,
							funs,
							hasReuse,
						)
					}
				} else if alEqual(hn, "let*") {
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return nil
					} else {
						lr := xaO2VlinLetstarStep(alHead(args), alTail(args), tail, active, shad, rem)
						if (lr == nil) {
							return nil
						} else {
							return xaO2VlinLoop(alTail(lr), fname, arity, k, funs, hasReuse)
						}
					}
				} else if alEqual(hn, "mv-let") {
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil) || (pairp(alTail(alTail(args))) == nil)) {
						return nil
					} else {
						nact := func() any { if (alTruthy(active) && alTruthy(xaEuvSymInListP(alHead(args), active))) { return nil }; return active }()
						nshad := xaSymSetAddList(alHead(args), shad)
						s1 := xaO2VlinPushSeq(alTail(alTail(args)), tail, nact, nshad, rem)
						return xaO2VlinLoop(
							alCons([]any{nth(1, args), nil, active, shad}, s1),
							fname,
							arity,
							k,
							funs,
							hasReuse,
						)
					}
				} else if alEqual(hn, "lambda") {
					if ((pairp(args) == nil) ||
						(alTruthy(active) &&
							(!(alTruthy(xaEuvSymInListP(alHead(args), active)))) &&
							alTruthy(xaExprsUseVarP(alTail(args), active)))) {
						return nil
					} else {
						nshad := xaSymSetAddList(alHead(args), shad)
						return xaO2VlinLoop(
							xaO2VlinPushNontail(alTail(args), nil, nshad, rem),
							fname,
							arity,
							k,
							funs,
							hasReuse,
						)
					}
				} else if alEqual(hn, "__xa_setq") {
					if ((pairp(args) == nil) || (symbolp(alHead(args)) == nil) || (pairp(alTail(args)) == nil)) {
						return nil
					} else if (alTruthy(active) && alEqual(alStr(alHead(args)), active)) {
						return nil
					} else {
						return xaO2VlinLoop(
							alCons([]any{nth(1, args), nil, active, shad}, rem),
							fname,
							arity,
							k,
							funs,
							hasReuse,
						)
					}
				} else {
					sr := func() any { if alTruthy(active) { return xaO2VlinSafeReadPush(hn, args, active, shad, funs, rem) }; return nil }()
					if ((sr == nil) == nil) {
						return xaO2VlinLoop(alTail(sr), fname, arity, k, funs, hasReuse)
					} else if (alEqual(hn, fname) && (xaSbHasP(hn, shad) == nil)) {
						if ((tail == nil) || (active == nil) || (!(alEqual(xaListLen(args), arity)))) {
							return nil
						} else {
							akres := xaO2VlinSelfArgK(nth(k, args), active, shad, funs)
							if (akres == nil) {
								return nil
							} else {
								kind := alHead(akres)
								nreuse := func() any { if alEqual(kind, 1) { return true }; return hasReuse }()
								s1 := xaO2VlinPushOtherArgs(args, 0, k, active, shad, rem)
								s2 := func() any { if alEqual(kind, 0) { return s1 }; return xaO2VlinPushNontail(alTail(akres), active, shad, s1) }()
								return xaO2VlinLoop(s2, fname, arity, k, funs, nreuse)
							}
						}
					} else {
						return xaO2VlinLoop(xaO2VlinPushNontail(args, active, shad, rem), fname, arity, k, funs, hasReuse)
					}
				}
			}
		}
	}
}

// Verifies whether parameter `k` of a function satisfies FBIP flat-vector linear ownership across its body.
func xaO2CheckVlinBody(fname any, arity any, k any, pname any, params any, body any, funs any) any {
	shad0 := xaSymSetAddList(params, nil)
	return xaO2VlinLoop(xaO2VlinPushSeq(body, true, pname, shad0, nil), fname, arity, k, funs, nil)
}

// Computes initial per-parameter FBIP flat-vector candidate flags for unmutated, uncaptured parameters.
func xaO2VlinInitFlags(fname any, arity any, params any, idx any, allparams any, body any, mset any, cset any, has1 any, funs any, acc any) any {
	if (params == nil) {
		if alTruthy(has1) {
			return alCons(true, reverse(acc))
		} else {
			return nil
		}
	} else {
		pn := alStr(alHead(params))
		ok := alAnd(
			(xaSbHasP(pn, mset) == nil),
			func() any {
				return alAnd(
					(xaSbHasP(pn, cset) == nil),
					func() any {
						return xaO2CheckVlinBody(fname, arity, idx, pn, allparams, body, funs)
					},
				)
			},
		)
		flg := func() any { if alTruthy(ok) { return 1 }; return 0 }()
		nh := func() any { if alTruthy(ok) { return true }; return has1 }()
		return xaO2VlinInitFlags(
			fname,
			arity,
			alTail(params),
			(idx + 1),
			allparams,
			body,
			mset,
			cset,
			nh,
			funs,
			alCons(flg, acc),
		)
	}
}

// Intersects an external call site's fresh-vector proofs against a callee's flat-vector FBIP parameter flags.
func xaO2VlinMergeExt(args any, flags any, shad any, mod any, acc any) any {
	if (flags == nil) {
		return reverse(acc)
	} else {
		flg := alHead(flags)
		if alEqual(flg, 0) {
			return xaO2VlinMergeExt(alTail(args), alTail(flags), shad, mod, alCons(0, acc))
		} else if alTruthy(xaO2FreshVecP(alHead(args), shad, mod)) {
			return xaO2VlinMergeExt(alTail(args), alTail(flags), shad, mod, alCons(1, acc))
		} else {
			return xaO2VlinMergeExt(alTail(args), alTail(flags), shad, mod, alCons(0, acc))
		}
	}
}

// Intersects self-call arguments against flat-vector FBIP flags, accepting fresh vectors or unshadowed
// parameter pass-through/in-place updates.
func xaO2VlinMergeSelf(args any, params any, flags any, shad any, lshad any, mod any, acc any) any {
	if (flags == nil) {
		return reverse(acc)
	} else {
		flg := alHead(flags)
		a0 := alHead(args)
		pn := alStr(alHead(params))
		if alEqual(flg, 0) {
			return xaO2VlinMergeSelf(alTail(args), alTail(params), alTail(flags), shad, lshad, mod, alCons(0, acc))
		} else if (alTruthy(xaO2FreshVecP(a0, shad, mod)) ||
			((xaSbHasP(pn, lshad) == nil) && (!(xaO2VlinSelfArgK(a0, pn, shad, xaCmodXcmfuns(mod)) == nil)))) {
			return xaO2VlinMergeSelf(alTail(args), alTail(params), alTail(flags), shad, lshad, mod, alCons(1, acc))
		} else {
			return xaO2VlinMergeSelf(alTail(args), alTail(params), alTail(flags), shad, lshad, mod, alCons(0, acc))
		}
	}
}

// Records a direct call site against the flat-vector FBIP table, marking escape on arity mismatch and
// validating both external and self-calls.
func xaO2VlinRecordCall(hname any, args any, curfn any, shad any, lshad any, mod any, tbl any) any {
	hit := xaSbGet(hname, tbl)
	if (hit == nil) {
		return tbl
	} else {
		ent := alTail(hit)
		if alEqual(nth(1, ent), 1) {
			return tbl
		} else {
			frec := alTail(xaSbGet(hname, xaCmodXcmfuns(mod)))
			if (!(alEqual(xaListLen(args), nth(1, frec)))) {
				return xaFpMarkEscape(hname, tbl)
			} else if alEqual(hname, curfn) {
				nflags := xaO2VlinMergeSelf(args, nth(2, frec), nth(2, ent), shad, lshad, mod, nil)
				return xaSbPut(hname, []any{nth(0, ent), 0, nflags}, tbl)
			} else {
				nflags := xaO2VlinMergeExt(args, nth(2, ent), shad, mod, nil)
				return xaSbPut(hname, []any{1, 0, nflags}, tbl)
			}
		}
	}
}

// Explicit-stack call-site and escape scanner verifying all callers pass fresh or linear vectors to
// flat-vector FBIP callees.
func xaO2VlinScanLoop(stk any, curfn any, mod any, tbl any) any {
	if (stk == nil) {
		return tbl
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		expr := nth(0, top)
		shad := nth(1, top)
		lshad := nth(2, top)
		if symbolp(expr) {
			nm := alStr(expr)
			if (xaSbHasP(nm, shad) == nil) {
				return xaO2VlinScanLoop(rem, curfn, mod, xaFpMarkEscape(nm, tbl))
			} else {
				return xaO2VlinScanLoop(rem, curfn, mod, tbl)
			}
		} else if (pairp(expr) == nil) {
			return xaO2VlinScanLoop(rem, curfn, mod, tbl)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaO2VlinScanLoop(xaO2RlinPush3(expr, shad, lshad, rem), curfn, mod, tbl)
			} else {
				__xar_case_k := hd
				switch __xar_case_k {
				case alSym("quote"):
					return xaO2VlinScanLoop(rem, curfn, mod, tbl)
				case alSym("case"):
					return xaO2VlinScanLoop(
						alCons([]any{alHead(args), shad, lshad}, xaO2RlinPushCase3(alTail(args), shad, lshad, rem)),
						curfn,
						mod,
						tbl,
					)
				case alSym("let"):
					bnds := alHead(args)
					s1 := xaO2RlinPushRhss3(bnds, shad, lshad, rem)
					bnames := xaO2LetBndNames(bnds, nil)
					nshad := xaSymSetAddList(bnames, shad)
					nlshad := xaSymSetAddList(bnames, lshad)
					return xaO2VlinScanLoop(xaO2RlinPush3(alTail(args), nshad, nlshad, s1), curfn, mod, tbl)
				case alSym("let*"):
					res := xaO2RlinScanLetstar(alHead(args), shad, lshad, rem)
					return xaO2VlinScanLoop(
						xaO2RlinPush3(alTail(args), nth(0, res), nth(1, res), nth(2, res)),
						curfn,
						mod,
						tbl,
					)
				case alSym("mv-let"):
					s1 := alCons([]any{nth(1, args), shad, lshad}, rem)
					nshad := xaSymSetAddList(alHead(args), shad)
					nlshad := xaSymSetAddList(alHead(args), lshad)
					return xaO2VlinScanLoop(xaO2RlinPush3(alTail(alTail(args)), nshad, nlshad, s1), curfn, mod, tbl)
				case alSym("lambda"):
					nshad := xaSymSetAddList(alHead(args), shad)
					nlshad := xaSymSetAddList(alHead(args), lshad)
					return xaO2VlinScanLoop(xaO2RlinPush3(alTail(args), nshad, nlshad, rem), curfn, mod, tbl)
				case alSym("cond"):
					return xaO2VlinScanLoop(xaO2RlinPushCond3(args, shad, lshad, rem), curfn, mod, tbl)
				default:
					hn := alStr(hd)
					if ((alLen(hn) > 0) && (alAt(hn, 0) == 95)) {
						if alEqual(hn, "__xa_vec_lit") {
							return xaO2VlinScanLoop(rem, curfn, mod, tbl)
						} else if alEqual(hn, "__xa_setq") {
							return xaO2VlinScanLoop(alCons([]any{nth(1, args), shad, lshad}, rem), curfn, mod, tbl)
						} else {
							tbl2 := func() any { if (xaSbHasP(hn, shad) == nil) { return xaO2VlinRecordCall(hn, args, curfn, shad, lshad, mod, tbl) }; return tbl }()
							return xaO2VlinScanLoop(xaO2RlinPush3(args, shad, lshad, rem), curfn, mod, tbl2)
						}
					} else {
						tbl2 := func() any { if (xaSbHasP(hn, shad) == nil) { return xaO2VlinRecordCall(hn, args, curfn, shad, lshad, mod, tbl) }; return tbl }()
						return xaO2VlinScanLoop(xaO2RlinPush3(args, shad, lshad, rem), curfn, mod, tbl2)
					}
				}
			}
		}
	}
}

// Scans every function body in the module to validate callers of flat-vector FBIP candidates.
func xaO2VlinScanDefuns(names any, mod any, tbl any) any {
	if (names == nil) {
		return tbl
	} else {
		fn := alHead(names)
		frec := alTail(xaSbGet(fn, xaCmodXcmfuns(mod)))
		body := nth(3, frec)
		if (xaO2BodyMentionsTblLoop(body, tbl) == nil) {
			return xaO2VlinScanDefuns(alTail(names), mod, tbl)
		} else {
			shad0 := xaSymSetAddList(nth(2, frec), nil)
			stk0 := xaO2RlinPush3(body, shad0, nil, nil)
			tbl2 := xaO2VlinScanLoop(stk0, fn, mod, tbl)
			return xaO2VlinScanDefuns(alTail(names), mod, tbl2)
		}
	}
}

// Extracts the FBIP linear-spine (cons-list) ownership map from slot 0 of `lintbl`.
func xaLintblCons(ltbl any) any {
	if pairp(ltbl) {
		return alHead(ltbl)
	} else {
		return nil
	}
}

// Extracts the FBIP flat-vector ownership map from slot 1 of `lintbl`.
func xaLintblVec(ltbl any) any {
	if (pairp(ltbl) && pairp(alTail(ltbl))) {
		return alHead(alTail(ltbl))
	} else {
		return nil
	}
}

// Extracts the FBIP HAMT map ownership map from slot 2 of `lintbl`.
func xaLintblMap(ltbl any) any {
	if (pairp(ltbl) && pairp(alTail(ltbl)) && pairp(alTail(alTail(ltbl)))) {
		return alHead(alTail(alTail(ltbl)))
	} else {
		return nil
	}
}

// Extracts the FBIP in-place `reverse` ownership map (`rlin`) from slot 3 of `lintbl`.
func xaLintblRev(ltbl any) any {
	if (pairp(ltbl) &&
		pairp(alTail(ltbl)) &&
		pairp(alTail(alTail(ltbl))) &&
		pairp(alTail(alTail(alTail(ltbl))))) {
		return alHead(alTail(alTail(alTail(ltbl))))
	} else {
		return nil
	}
}

// Extracts the non-allocating function set (`noalloc`) from slot 4 of `lintbl`.
func xaLintblNoalloc(ltbl any) any {
	if (pairp(ltbl) &&
		pairp(alTail(ltbl)) &&
		pairp(alTail(alTail(ltbl))) &&
		pairp(alTail(alTail(alTail(ltbl)))) &&
		pairp(alTail(alTail(alTail(alTail(ltbl)))))) {
		return alHead(alTail(alTail(alTail(alTail(ltbl)))))
	} else {
		return nil
	}
}

// Extracts the total/trap-free pure function set (`totaltbl`) from slot 5 of `lintbl`.
func xaLintblTotal(lt any) any {
	return xaNthSafe(5, lt)
}

// Extracts the inter-procedural bounds-check-elimination table (`bcetbl`) from slot 6 of `lintbl`.
func xaLintblBce(lt any) any {
	return xaNthSafe(6, lt)
}

// Extracts proven linear-ownership parameter name lists for called, non-escaped functions (shared by `vlin`
// and `rlin`).
func xaO2VlinFinalize(names any, funs any, rawtbl any, out any) any {
	if (names == nil) {
		return out
	} else {
		fn := alHead(names)
		hit := xaSbGet(fn, rawtbl)
		if (hit == nil) {
			return xaO2VlinFinalize(alTail(names), funs, rawtbl, out)
		} else {
			ent := alTail(hit)
			if (alEqual(nth(0, ent), 1) && alEqual(nth(1, ent), 0)) {
				params := nth(2, alTail(xaSbGet(fn, funs)))
				pnames := xaO2LinCollectNames(params, nth(2, ent), nil)
				if (pnames == nil) {
					return xaO2VlinFinalize(alTail(names), funs, rawtbl, out)
				} else {
					return xaO2VlinFinalize(alTail(names), funs, rawtbl, xaSbPut(fn, pnames, out))
				}
			} else {
				return xaO2VlinFinalize(alTail(names), funs, rawtbl, out)
			}
		}
	}
}

// Verifies an external call-site argument allocates a fresh empty map (`make-map` or `map`).
func xaO2FreshMapP(expr any, shad any, mod any) any {
	uexpr := func() any {
		if (pairp(expr) &&
			symbolp(alHead(expr)) &&
			alEqual(alStr(alHead(expr)), "__xa_uniq") &&
			pairp(alTail(alTail(expr)))) {
			return nth(2, expr)
		} else {
			return expr
		}
	}()
	if ((pairp(uexpr) == nil) || (symbolp(alHead(uexpr)) == nil) || (!(alTail(uexpr) == nil))) {
		return nil
	} else {
		hn := alStr(alHead(uexpr))
		funs := xaCmodXcmfuns(mod)
		if ((!(xaSbHasP(hn, shad) == nil)) || (!(xaSbGet(hn, funs) == nil))) {
			return nil
		} else {
			return (alEqual(hn, "make-map") || alEqual(hn, "map"))
		}
	}
}

// Pushes a sequence onto the FBIP HAMT map linearity stack, forwarding `tail` only to the final expression.
func xaO2MlinPushSeq(xs any, tail any, active any, shad any, canread any, stk any) any {
	if (xs == nil) {
		return stk
	} else if (alTail(xs) == nil) {
		return alCons([]any{alHead(xs), tail, active, shad, canread}, stk)
	} else {
		return xaO2MlinPushSeq(
			alTail(xs),
			tail,
			active,
			shad,
			canread,
			alCons([]any{alHead(xs), nil, active, shad, canread}, stk),
		)
	}
}

// Pushes non-tail expressions onto the FBIP HAMT map linearity stack.
func xaO2MlinPushNontail(xs any, active any, shad any, canread any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaO2MlinPushNontail(
			alTail(xs),
			active,
			shad,
			canread,
			alCons([]any{alHead(xs), nil, active, shad, canread}, stk),
		)
	}
}

// Allows returning the active HAMT map at most once inside a tail `(values ...)` form without aliasing.
func xaO2MlinPushValues(args any, active any, shad any, stk any, seen any) any {
	if (args == nil) {
		return stk
	} else {
		a := alHead(args)
		if ((seen == nil) && alTruthy(xaO2IsVarP(a, active))) {
			return xaO2MlinPushValues(
				alTail(args),
				active,
				shad,
				alCons([]any{a, true, active, shad, true}, stk),
				true,
			)
		} else {
			return xaO2MlinPushValues(
				alTail(args),
				active,
				shad,
				alCons([]any{a, nil, active, shad, true}, stk),
				seen,
			)
		}
	}
}

// Pushes non-linear self-TCO arguments with `canread=nil` so the map cannot be read or leaked in sibling args.
func xaO2MlinPushOtherArgs(args any, idx any, k any, active any, shad any, stk any) any {
	if (args == nil) {
		return stk
	} else if alEqual(idx, k) {
		return xaO2MlinPushOtherArgs(alTail(args), (idx + 1), k, active, shad, stk)
	} else {
		return xaO2MlinPushOtherArgs(
			alTail(args),
			(idx + 1),
			k,
			active,
			shad,
			alCons([]any{alHead(args), nil, active, shad, nil}, stk),
		)
	}
}

// Validates and pushes `cond` tests (non-tail) and clause bodies onto the FBIP HAMT map linearity stack.
func xaO2MlinPushCond(cls any, tail any, active any, shad any, canread any, stk any) any {
	if (cls == nil) {
		return alCons(true, stk)
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return nil
		} else {
			s1 := func() any { if pairp(alTail(cl)) { return xaO2MlinPushSeq(alTail(cl), tail, active, shad, canread, stk) }; return stk }()
			return xaO2MlinPushCond(
				alTail(cls),
				tail,
				active,
				shad,
				canread,
				alCons([]any{alHead(cl), nil, active, shad, canread}, s1),
			)
		}
	}
}

// Validates and pushes `case` clause bodies onto the FBIP HAMT map linearity stack.
func xaO2MlinPushCase(cls any, tail any, active any, shad any, canread any, stk any) any {
	if (cls == nil) {
		return alCons(true, stk)
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return nil
		} else {
			return xaO2MlinPushCase(
				alTail(cls),
				tail,
				active,
				shad,
				canread,
				xaO2MlinPushSeq(alTail(cl), tail, active, shad, canread, stk),
			)
		}
	}
}

// Sequentially queues `let*` RHSs and tracks shadowing of the active FBIP HAMT map parameter.
func xaO2MlinLetstarStep(bnds any, lbody any, tail any, active any, shad any, canread any, rem any) any {
	if (bnds == nil) {
		return alCons(true, xaO2MlinPushSeq(lbody, tail, active, shad, canread, rem))
	} else {
		b0 := alHead(bnds)
		if ((pairp(b0) == nil) || (symbolp(alHead(b0)) == nil) || (pairp(alTail(b0)) == nil)) {
			return nil
		} else {
			v0 := alStr(alHead(b0))
			nact := func() any { if (alTruthy(active) && alEqual(v0, active)) { return nil }; return active }()
			nshad := xaAvlPut(v0, true, shad)
			return xaO2MlinLetstarStep(
				alTail(bnds),
				lbody,
				tail,
				nact,
				nshad,
				canread,
				alCons([]any{nth(1, b0), nil, active, shad, canread}, rem),
			)
		}
	}
}

// Whitelist of non-escaping map reads (`map-len`, `len`, `map-get`, `get`, `map-has`, `has`) allowed when
// `canread` is true.
func xaO2MlinSafeReadPush(hn any, args any, active any, shad any, funs any, canread any, rem any) any {
	if ((canread == nil) || (!(xaSbHasP(hn, shad) == nil)) || (!(xaSbGet(hn, funs) == nil))) {
		return nil
	} else {
		argc := xaListLen(args)
		if alEqual(argc, 1) {
			if ((alEqual(hn, "map-len") || alEqual(hn, "len")) && alTruthy(xaO2IsVarP(alHead(args), active))) {
				return alCons(true, rem)
			} else {
				return nil
			}
		} else if (alEqual(argc, 2) &&
			(alEqual(hn, "map-get") || alEqual(hn, "get") || alEqual(hn, "map-has") || alEqual(hn, "has")) &&
			alTruthy(xaO2IsVarP(alHead(args), active))) {
			return alCons(true, alCons([]any{nth(1, args), nil, active, shad, nil}, rem))
		} else {
			return nil
		}
	}
}

// Explicit-stack walk of a self-call argument of an `-O2` linear candidate `active` over `(expr . shad)` items:
// accepts the parameter itself, an update chain on it (`mode` `'m`: `put`/`map-put` target slot 0; `'r`: the `cons`
// tail) and joins of those (`if`, catch-all `cond`/`case`, `let`/`let*`, `progn`, diverging arms). Returns
// `(kind . checks)`, kind 1 when some arm updates and 0 when every arm passes the parameter through, `checks` every
// other subexpression (tests, keys, values, binder right-hand sides, diverging arms) the caller's linearity scan
// proves never mentions `active`; nil when the argument has any other shape.
func xaO2JoinArgWalk(stk any, mode any, active any, funs any, upd any, checks any) any {
	if (stk == nil) {
		return alCons(func() any { if alTruthy(upd) { return 1 }; return 0 }(), checks)
	} else {
		e := alHead(alHead(stk))
		sh := alTail(alHead(stk))
		if symbolp(e) {
			if alTruthy(xaO2IsVarP(e, active)) {
				return xaO2JoinArgWalk(alTail(stk), mode, active, funs, upd, checks)
			} else {
				return nil
			}
		} else if (!(pairp(e) && symbolp(alHead(e)) && (!(alHead(e) == nil)) && alTruthy(xaProperListP(e)))) {
			return nil
		} else {
			r := xaO2JoinFormStep(alStr(alHead(e)), alTail(e), sh, mode, active, funs)
			if (r == nil) {
				return nil
			} else {
				return xaO2JoinArgWalk(
					xaAppendFast(alHead(r), alTail(stk)),
					mode,
					active,
					funs,
					alOr(upd, func() any { return nth(1, r) }),
					xaAppendFast(nth(2, r), checks),
				)
			}
		}
	}
}

// One xa-o2-join-arg-walk step for the form `(hn . args)`: `(arms upd-p checks)`, or nil for a shape it rejects (a
// two-armed `if` or a `cond`/`case` without a catch-all falls through to nil, which is no linear value). `funs` is the
// module function table, or `'none` when unknown, in which case a shadowable `error` never counts as diverging.
func xaO2JoinFormStep(hn any, args any, sh any, mode any, active any, funs any) any {
	argc := xaListLen(args)
	if alEqual(hn, "if") {
		if alEqual(argc, 3) {
			return []any{[]any{alCons(nth(1, args), sh), alCons(nth(2, args), sh)}, nil, []any{alHead(args)}}
		} else {
			return nil
		}
	} else if alEqual(hn, "progn") {
		if (argc > 0) {
			return []any{[]any{alCons(xaO2JoinLast(args), sh)}, nil, xaO2JoinButlast(args, nil)}
		} else {
			return nil
		}
	} else if alEqual(hn, "cond") {
		return xaO2JoinCond(args, sh, funs, nil, nil)
	} else if alEqual(hn, "case") {
		if (argc > 1) {
			return xaO2JoinCase(alTail(args), sh, nil, []any{alHead(args)})
		} else {
			return nil
		}
	} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
		return xaO2JoinLet(args, sh, active)
	} else if (alEqual(hn, "return-val") || alEqual(hn, "__xa_b_error")) {
		return []any{nil, nil, args}
	} else if (alTruthy(xaSbHasP(hn, sh)) || alEq(funs, alSym("none")) || (!(xaSbGet(hn, funs) == nil))) {
		if (alEq(mode, alSym("r")) && alEqual(hn, "cons") && alEqual(argc, 2) && (xaSbHasP(hn, sh) == nil)) {
			return []any{[]any{alCons(nth(1, args), sh)}, true, []any{alHead(args)}}
		} else {
			return nil
		}
	} else if (alEqual(hn, "error") || alEqual(hn, "__xa_contract_fail")) {
		return []any{nil, nil, args}
	} else if (alEq(mode, alSym("m")) && alEqual(argc, 3) && (alEqual(hn, "put") || alEqual(hn, "map-put"))) {
		return []any{[]any{alCons(alHead(args), sh)}, true, alTail(args)}
	} else if (alEq(mode, alSym("r")) && alEqual(argc, 2) && alEqual(hn, "cons")) {
		return []any{[]any{alCons(nth(1, args), sh)}, true, []any{alHead(args)}}
	} else {
		return nil
	}
}

// `cond` step: every clause needs a body and the last test must be a catch-all, else nil. Returns the last body forms
// as arms and the tests plus the other body forms as checks.
func xaO2JoinCond(cls any, sh any, funs any, arms any, checks any) any {
	if (!(pairp(cls) &&
		pairp(alHead(cls)) &&
		alTruthy(xaProperListP(alHead(cls))) &&
		pairp(alTail(alHead(cls))))) {
		return nil
	} else if pairp(alTail(cls)) {
		return xaO2JoinCond(
			alTail(cls),
			sh,
			funs,
			alCons(alCons(xaO2JoinLast(alTail(alHead(cls))), sh), arms),
			alCons(alHead(alHead(cls)), xaO2JoinButlast(alTail(alHead(cls)), checks)),
		)
	} else if alTruthy(xaTypCondCatchAllP(
		alHead(alHead(cls)),
		sh,
		func() any { if alEq(funs, alSym("none")) { return nil }; return funs }(),
	)) {
		return []any{
			alCons(alCons(xaO2JoinLast(alTail(alHead(cls))), sh), arms),
			nil,
			xaO2JoinButlast(alTail(alHead(cls)), checks),
		}
	} else {
		return nil
	}
}

// `case` step: every clause needs a body and the last head must be a `t`/`else` default, else nil. Clause keys are
// data, so only the key expression (already in `checks`) and the non-final body forms are checks.
func xaO2JoinCase(cls any, sh any, arms any, checks any) any {
	if (!(pairp(cls) &&
		pairp(alHead(cls)) &&
		alTruthy(xaProperListP(alHead(cls))) &&
		pairp(alTail(alHead(cls))))) {
		return nil
	} else if pairp(alTail(cls)) {
		return xaO2JoinCase(
			alTail(cls),
			sh,
			alCons(alCons(xaO2JoinLast(alTail(alHead(cls))), sh), arms),
			xaO2JoinButlast(alTail(alHead(cls)), checks),
		)
	} else if alTruthy(xaCaseIsDefHeadP(alHead(alHead(cls)))) {
		return []any{
			alCons(alCons(xaO2JoinLast(alTail(alHead(cls))), sh), arms),
			nil,
			xaO2JoinButlast(alTail(alHead(cls)), checks),
		}
	} else {
		return nil
	}
}

// `let`/`let*` step: the body's last form is the arm (its binders shadow operator names), the right-hand sides and
// the other body forms are checks; nil for a malformed binding or one that rebinds `active`.
func xaO2JoinLet(args any, sh any, active any) any {
	if (pairp(args) &&
		pairp(alTail(args)) &&
		alTruthy(xaProperListP(alHead(args))) &&
		alTruthy(xaO2JoinBndsOkP(alHead(args), active))) {
		nsh := xaSymSetAddList(xaO2LetBndNames(alHead(args), nil), sh)
		return []any{
			[]any{alCons(xaO2JoinLast(alTail(args)), nsh)},
			nil,
			xaO2CollectRhss(alHead(args), xaO2JoinButlast(alTail(args), nil)),
		}
	} else {
		return nil
	}
}

// True when every binding of a walked `let` is `(name rhs)` with a symbol name other than `active`.
func xaO2JoinBndsOkP(bnds any, active any) any {
	if (bnds == nil) {
		return true
	} else if (pairp(alHead(bnds)) &&
		symbolp(alHead(alHead(bnds))) &&
		(!(alHead(alHead(bnds)) == nil)) &&
		pairp(alTail(alHead(bnds))) &&
		(alTail(alTail(alHead(bnds))) == nil) &&
		(!(alTruthy(xaO2IsVarP(alHead(alHead(bnds)), active))))) {
		return xaO2JoinBndsOkP(alTail(bnds), active)
	} else {
		return nil
	}
}

// Last element of a non-empty proper list.
func xaO2JoinLast(xs any) any {
	if pairp(alTail(xs)) {
		return xaO2JoinLast(alTail(xs))
	} else {
		return alHead(xs)
	}
}

// Every element but the last of a non-empty proper list, prepended in reverse onto `acc`.
func xaO2JoinButlast(xs any, acc any) any {
	if pairp(alTail(xs)) {
		return xaO2JoinButlast(alTail(xs), alCons(alHead(xs), acc))
	} else {
		return acc
	}
}

// Recognizes a pass-through (`0`) or in-place updating (`1`: a `map-put`/`put` chain) self-TCO argument for HAMT map
// FBIP, also through joins (xa-o2-join-arg-walk): `(kind . checks)`, `checks` being the expressions that may not
// mention the map, or nil.
func xaO2MlinSelfArgK(ak any, active any, shad any, funs any) any {
	return xaO2JoinArgWalk([]any{alCons(ak, shad)}, alSym("m"), active, funs, nil, nil)
}

// Explicit-stack FBIP HAMT map linearity checker proving a map parameter never aliases and has an in-place
// `map-put` self-TCO.
func xaO2MlinLoop(stk any, fname any, arity any, k any, funs any, hasReuse any) any {
	if (stk == nil) {
		return hasReuse
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		expr := nth(0, it)
		tail := nth(1, it)
		active := nth(2, it)
		shad := nth(3, it)
		canread := nth(4, it)
		if symbolp(expr) {
			if (alTruthy(active) && alEqual(alStr(expr), active)) {
				if (alTruthy(tail) && alTruthy(canread)) {
					return xaO2MlinLoop(rem, fname, arity, k, funs, hasReuse)
				} else {
					return nil
				}
			} else {
				return xaO2MlinLoop(rem, fname, arity, k, funs, hasReuse)
			}
		} else if (pairp(expr) == nil) {
			return xaO2MlinLoop(rem, fname, arity, k, funs, hasReuse)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaO2MlinLoop(
					xaO2MlinPushNontail(expr, active, shad, canread, rem),
					fname,
					arity,
					k,
					funs,
					hasReuse,
				)
			} else {
				hn := alStr(hd)
				if (alTruthy(active) && alEqual(hn, active)) {
					return nil
				} else if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaO2MlinLoop(rem, fname, arity, k, funs, hasReuse)
				} else if alEqual(hn, "with-arena") {
					if (alTruthy(active) && alTruthy(xaExprsUseVarP(args, active))) {
						return nil
					} else {
						return xaO2MlinLoop(
							xaO2MlinPushNontail(args, nil, shad, canread, rem),
							fname,
							arity,
							k,
							funs,
							hasReuse,
						)
					}
				} else if alEqual(hn, "__xa_uniq") {
					return xaO2MlinLoop(
						func() any { if pairp(alTail(args)) { return alCons([]any{nth(1, args), tail, active, shad, canread}, rem) }; return rem }(),
						fname,
						arity,
						k,
						funs,
						hasReuse,
					)
				} else if alEqual(hn, "if") {
					argc := xaListLen(args)
					if alEqual(argc, 2) {
						s1 := alCons([]any{nth(1, args), tail, active, shad, canread}, rem)
						return xaO2MlinLoop(
							alCons([]any{alHead(args), nil, active, shad, canread}, s1),
							fname,
							arity,
							k,
							funs,
							hasReuse,
						)
					} else if alEqual(argc, 3) {
						s1 := alCons([]any{nth(2, args), tail, active, shad, canread}, rem)
						s2 := alCons([]any{nth(1, args), tail, active, shad, canread}, s1)
						return xaO2MlinLoop(
							alCons([]any{alHead(args), nil, active, shad, canread}, s2),
							fname,
							arity,
							k,
							funs,
							hasReuse,
						)
					} else {
						return xaO2MlinLoop(
							xaO2MlinPushNontail(args, active, shad, canread, rem),
							fname,
							arity,
							k,
							funs,
							hasReuse,
						)
					}
				} else if (alEqual(hn, "and") || alEqual(hn, "or") || alEqual(hn, "progn")) {
					return xaO2MlinLoop(
						xaO2MlinPushSeq(args, tail, active, shad, canread, rem),
						fname,
						arity,
						k,
						funs,
						hasReuse,
					)
				} else if alEqual(hn, "values") {
					if (alTruthy(tail) && alTruthy(active) && alTruthy(canread)) {
						return xaO2MlinLoop(xaO2MlinPushValues(args, active, shad, rem, nil), fname, arity, k, funs, hasReuse)
					} else {
						return xaO2MlinLoop(
							xaO2MlinPushNontail(args, active, shad, canread, rem),
							fname,
							arity,
							k,
							funs,
							hasReuse,
						)
					}
				} else if alEqual(hn, "cond") {
					cr := xaO2MlinPushCond(args, tail, active, shad, canread, rem)
					if (cr == nil) {
						return nil
					} else {
						return xaO2MlinLoop(alTail(cr), fname, arity, k, funs, hasReuse)
					}
				} else if alEqual(hn, "case") {
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return nil
					} else {
						cr := xaO2MlinPushCase(
							alTail(args),
							tail,
							active,
							shad,
							canread,
							alCons([]any{alHead(args), nil, active, shad, canread}, rem),
						)
						if (cr == nil) {
							return nil
						} else {
							return xaO2MlinLoop(alTail(cr), fname, arity, k, funs, hasReuse)
						}
					}
				} else if alEqual(hn, "let") {
					if ((pairp(args) == nil) ||
						(pairp(alTail(args)) == nil) ||
						(xaO2VlinLetBndsOkP(alHead(args)) == nil)) {
						return nil
					} else {
						bnds := alHead(args)
						nact := func() any { if (alTruthy(active) && alTruthy(xaEuvBndsHasP(bnds, active))) { return nil }; return active }()
						nshad := xaSymSetAddList(xaLetBindNames(bnds, nil), shad)
						s1 := xaO2MlinPushSeq(alTail(args), tail, nact, nshad, canread, rem)
						return xaO2MlinLoop(
							xaO2MlinPushNontail(xaO2CollectRhss(bnds, nil), active, shad, canread, s1),
							fname,
							arity,
							k,
							funs,
							hasReuse,
						)
					}
				} else if alEqual(hn, "let*") {
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return nil
					} else {
						lr := xaO2MlinLetstarStep(alHead(args), alTail(args), tail, active, shad, canread, rem)
						if (lr == nil) {
							return nil
						} else {
							return xaO2MlinLoop(alTail(lr), fname, arity, k, funs, hasReuse)
						}
					}
				} else if alEqual(hn, "mv-let") {
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil) || (pairp(alTail(alTail(args))) == nil)) {
						return nil
					} else {
						nact := func() any { if (alTruthy(active) && alTruthy(xaEuvSymInListP(alHead(args), active))) { return nil }; return active }()
						nshad := xaSymSetAddList(alHead(args), shad)
						s1 := xaO2MlinPushSeq(alTail(alTail(args)), tail, nact, nshad, canread, rem)
						return xaO2MlinLoop(
							alCons([]any{nth(1, args), nil, active, shad, canread}, s1),
							fname,
							arity,
							k,
							funs,
							hasReuse,
						)
					}
				} else if alEqual(hn, "lambda") {
					if ((pairp(args) == nil) ||
						(alTruthy(active) &&
							(!(alTruthy(xaEuvSymInListP(alHead(args), active)))) &&
							alTruthy(xaExprsUseVarP(alTail(args), active)))) {
						return nil
					} else {
						nshad := xaSymSetAddList(alHead(args), shad)
						return xaO2MlinLoop(
							xaO2MlinPushNontail(alTail(args), nil, nshad, canread, rem),
							fname,
							arity,
							k,
							funs,
							hasReuse,
						)
					}
				} else if alEqual(hn, "__xa_setq") {
					if ((pairp(args) == nil) || (symbolp(alHead(args)) == nil) || (pairp(alTail(args)) == nil)) {
						return nil
					} else if (alTruthy(active) && alEqual(alStr(alHead(args)), active)) {
						return nil
					} else {
						return xaO2MlinLoop(
							alCons([]any{nth(1, args), nil, active, shad, canread}, rem),
							fname,
							arity,
							k,
							funs,
							hasReuse,
						)
					}
				} else {
					sr := func() any { if alTruthy(active) { return xaO2MlinSafeReadPush(hn, args, active, shad, funs, canread, rem) }; return nil }()
					if ((sr == nil) == nil) {
						return xaO2MlinLoop(alTail(sr), fname, arity, k, funs, hasReuse)
					} else if (alEqual(hn, fname) && (xaSbHasP(hn, shad) == nil)) {
						if ((tail == nil) || (active == nil) || (canread == nil) || (!(alEqual(xaListLen(args), arity)))) {
							return nil
						} else {
							akres := xaO2MlinSelfArgK(nth(k, args), active, shad, funs)
							if (akres == nil) {
								return nil
							} else {
								kind := alHead(akres)
								nreuse := func() any { if alEqual(kind, 1) { return true }; return hasReuse }()
								s1 := xaO2MlinPushOtherArgs(args, 0, k, active, shad, rem)
								s2 := xaO2MlinPushNontail(alTail(akres), active, shad, nil, s1)
								return xaO2MlinLoop(s2, fname, arity, k, funs, nreuse)
							}
						}
					} else {
						return xaO2MlinLoop(
							xaO2MlinPushNontail(args, active, shad, canread, rem),
							fname,
							arity,
							k,
							funs,
							hasReuse,
						)
					}
				}
			}
		}
	}
}

// Verifies whether parameter `k` of a function satisfies FBIP HAMT map linear ownership across its body.
func xaO2CheckMlinBody(fname any, arity any, k any, pname any, params any, body any, funs any) any {
	shad0 := xaSymSetAddList(params, nil)
	return xaO2MlinLoop(xaO2MlinPushSeq(body, true, pname, shad0, true, nil), fname, arity, k, funs, nil)
}

// Computes initial per-parameter FBIP HAMT map candidate flags for unmutated, uncaptured parameters.
func xaO2MlinInitFlags(fname any, arity any, params any, idx any, allparams any, body any, mset any, cset any, has1 any, funs any, acc any) any {
	if (params == nil) {
		if alTruthy(has1) {
			return alCons(true, reverse(acc))
		} else {
			return nil
		}
	} else {
		pn := alStr(alHead(params))
		ok := alAnd(
			(xaSbHasP(pn, mset) == nil),
			func() any {
				return alAnd(
					(xaSbHasP(pn, cset) == nil),
					func() any {
						return xaO2CheckMlinBody(fname, arity, idx, pn, allparams, body, funs)
					},
				)
			},
		)
		flg := func() any { if alTruthy(ok) { return 1 }; return 0 }()
		nh := func() any { if alTruthy(ok) { return true }; return has1 }()
		return xaO2MlinInitFlags(
			fname,
			arity,
			alTail(params),
			(idx + 1),
			allparams,
			body,
			mset,
			cset,
			nh,
			funs,
			alCons(flg, acc),
		)
	}
}

// Intersects an external call site's fresh-map proofs against a callee's HAMT map FBIP parameter flags.
func xaO2MlinMergeExt(args any, flags any, shad any, mod any, acc any) any {
	if (flags == nil) {
		return reverse(acc)
	} else {
		flg := alHead(flags)
		if alEqual(flg, 0) {
			return xaO2MlinMergeExt(alTail(args), alTail(flags), shad, mod, alCons(0, acc))
		} else if alTruthy(xaO2FreshMapP(alHead(args), shad, mod)) {
			return xaO2MlinMergeExt(alTail(args), alTail(flags), shad, mod, alCons(1, acc))
		} else {
			return xaO2MlinMergeExt(alTail(args), alTail(flags), shad, mod, alCons(0, acc))
		}
	}
}

// Intersects self-call arguments against HAMT map FBIP flags, accepting fresh maps or unshadowed
// parameter pass-through/`map-put`/`put` updates.
func xaO2MlinMergeSelf(args any, params any, flags any, shad any, lshad any, mod any, acc any) any {
	if (flags == nil) {
		return reverse(acc)
	} else {
		flg := alHead(flags)
		a0 := alHead(args)
		pn := alStr(alHead(params))
		if alEqual(flg, 0) {
			return xaO2MlinMergeSelf(alTail(args), alTail(params), alTail(flags), shad, lshad, mod, alCons(0, acc))
		} else if (alTruthy(xaO2FreshMapP(a0, shad, mod)) ||
			((xaSbHasP(pn, lshad) == nil) && (!(xaO2MlinSelfArgK(a0, pn, shad, xaCmodXcmfuns(mod)) == nil)))) {
			return xaO2MlinMergeSelf(alTail(args), alTail(params), alTail(flags), shad, lshad, mod, alCons(1, acc))
		} else {
			return xaO2MlinMergeSelf(alTail(args), alTail(params), alTail(flags), shad, lshad, mod, alCons(0, acc))
		}
	}
}

// Records a direct call site against the HAMT map FBIP table, marking escape on arity mismatch and
// validating both external and self-calls.
func xaO2MlinRecordCall(hname any, args any, curfn any, shad any, lshad any, mod any, tbl any) any {
	hit := xaSbGet(hname, tbl)
	if (hit == nil) {
		return tbl
	} else {
		ent := alTail(hit)
		if alEqual(nth(1, ent), 1) {
			return tbl
		} else {
			frec := alTail(xaSbGet(hname, xaCmodXcmfuns(mod)))
			if (!(alEqual(xaListLen(args), nth(1, frec)))) {
				return xaFpMarkEscape(hname, tbl)
			} else if alEqual(hname, curfn) {
				nflags := xaO2MlinMergeSelf(args, nth(2, frec), nth(2, ent), shad, lshad, mod, nil)
				return xaSbPut(hname, []any{nth(0, ent), 0, nflags}, tbl)
			} else {
				nflags := xaO2MlinMergeExt(args, nth(2, ent), shad, mod, nil)
				return xaSbPut(hname, []any{1, 0, nflags}, tbl)
			}
		}
	}
}

// Explicit-stack call-site and escape scanner verifying all callers pass fresh or linear maps to HAMT map FBIP callees.
func xaO2MlinScanLoop(stk any, curfn any, mod any, tbl any) any {
	if (stk == nil) {
		return tbl
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		expr := nth(0, top)
		shad := nth(1, top)
		lshad := nth(2, top)
		if symbolp(expr) {
			nm := alStr(expr)
			if (xaSbHasP(nm, shad) == nil) {
				return xaO2MlinScanLoop(rem, curfn, mod, xaFpMarkEscape(nm, tbl))
			} else {
				return xaO2MlinScanLoop(rem, curfn, mod, tbl)
			}
		} else if (pairp(expr) == nil) {
			return xaO2MlinScanLoop(rem, curfn, mod, tbl)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaO2MlinScanLoop(xaO2RlinPush3(expr, shad, lshad, rem), curfn, mod, tbl)
			} else {
				hn := alStr(hd)
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaO2MlinScanLoop(rem, curfn, mod, tbl)
				} else if alEqual(hn, "case") {
					return xaO2MlinScanLoop(
						alCons([]any{alHead(args), shad, lshad}, xaO2RlinPushCase3(alTail(args), shad, lshad, rem)),
						curfn,
						mod,
						tbl,
					)
				} else if alEqual(hn, "let") {
					bnds := alHead(args)
					s1 := xaO2RlinPushRhss3(bnds, shad, lshad, rem)
					bnames := xaO2LetBndNames(bnds, nil)
					nshad := xaSymSetAddList(bnames, shad)
					nlshad := xaSymSetAddList(bnames, lshad)
					return xaO2MlinScanLoop(xaO2RlinPush3(alTail(args), nshad, nlshad, s1), curfn, mod, tbl)
				} else if alEqual(hn, "let*") {
					res := xaO2RlinScanLetstar(alHead(args), shad, lshad, rem)
					return xaO2MlinScanLoop(
						xaO2RlinPush3(alTail(args), nth(0, res), nth(1, res), nth(2, res)),
						curfn,
						mod,
						tbl,
					)
				} else if alEqual(hn, "mv-let") {
					s1 := alCons([]any{nth(1, args), shad, lshad}, rem)
					nshad := xaSymSetAddList(alHead(args), shad)
					nlshad := xaSymSetAddList(alHead(args), lshad)
					return xaO2MlinScanLoop(xaO2RlinPush3(alTail(alTail(args)), nshad, nlshad, s1), curfn, mod, tbl)
				} else if alEqual(hn, "lambda") {
					nshad := xaSymSetAddList(alHead(args), shad)
					nlshad := xaSymSetAddList(alHead(args), lshad)
					return xaO2MlinScanLoop(xaO2RlinPush3(alTail(args), nshad, nlshad, rem), curfn, mod, tbl)
				} else if alEqual(hn, "cond") {
					return xaO2MlinScanLoop(xaO2RlinPushCond3(args, shad, lshad, rem), curfn, mod, tbl)
				} else if alEqual(hn, "__xa_setq") {
					return xaO2MlinScanLoop(alCons([]any{nth(1, args), shad, lshad}, rem), curfn, mod, tbl)
				} else {
					tbl2 := func() any { if (xaSbHasP(hn, shad) == nil) { return xaO2MlinRecordCall(hn, args, curfn, shad, lshad, mod, tbl) }; return tbl }()
					return xaO2MlinScanLoop(xaO2RlinPush3(args, shad, lshad, rem), curfn, mod, tbl2)
				}
			}
		}
	}
}

// Scans every function body in the module to validate callers of HAMT map FBIP candidates.
func xaO2MlinScanDefuns(names any, mod any, tbl any) any {
	if (names == nil) {
		return tbl
	} else {
		fn := alHead(names)
		frec := alTail(xaSbGet(fn, xaCmodXcmfuns(mod)))
		body := nth(3, frec)
		if (xaO2BodyMentionsTblLoop(body, tbl) == nil) {
			return xaO2MlinScanDefuns(alTail(names), mod, tbl)
		} else {
			shad0 := xaSymSetAddList(nth(2, frec), nil)
			stk0 := xaO2RlinPush3(body, shad0, nil, nil)
			tbl2 := xaO2MlinScanLoop(stk0, fn, mod, tbl)
			return xaO2MlinScanDefuns(alTail(names), mod, tbl2)
		}
	}
}

// Extracts proven HAMT map linear-ownership parameter lists for called, non-escaped functions.
func xaO2MlinFinalize(names any, funs any, rawtbl any, out any) any {
	if (names == nil) {
		return out
	} else {
		fn := alHead(names)
		hit := xaSbGet(fn, rawtbl)
		if (hit == nil) {
			return xaO2MlinFinalize(alTail(names), funs, rawtbl, out)
		} else {
			ent := alTail(hit)
			if (alEqual(nth(0, ent), 1) && alEqual(nth(1, ent), 0)) {
				params := nth(2, alTail(xaSbGet(fn, funs)))
				pnames := xaO2LinCollectNames(params, nth(2, ent), nil)
				if (pnames == nil) {
					return xaO2MlinFinalize(alTail(names), funs, rawtbl, out)
				} else {
					return xaO2MlinFinalize(alTail(names), funs, rawtbl, xaSbPut(fn, pnames, out))
				}
			} else {
				return xaO2MlinFinalize(alTail(names), funs, rawtbl, out)
			}
		}
	}
}

// Disables FBIP in-place `reverse` analysis module-wide if any user function shadows `cons`, `reverse`,
// `null`, `pairp`, `list`, or `values`.
func xaO2RlinOpsShadowedP(funs any) any {
	return ((!(xaSbGet("cons", funs) == nil)) ||
		(!(xaSbGet("reverse", funs) == nil)) ||
		(!(xaSbGet("null", funs) == nil)) ||
		(!(xaSbGet("pairp", funs) == nil)) ||
		(!(xaSbGet("list", funs) == nil)) ||
		(!(xaSbGet("values", funs) == nil)))
}

// Pushes a sequence onto the FBIP `rlin` stack, passing `tail` only to the last expression.
func xaO2RlinPushSeq(xs any, tail any, active any, shad any, stk any) any {
	if (xs == nil) {
		return stk
	} else if (alTail(xs) == nil) {
		return alCons([]any{alHead(xs), tail, active, shad}, stk)
	} else {
		return xaO2RlinPushSeq(
			alTail(xs),
			tail,
			active,
			shad,
			alCons([]any{alHead(xs), nil, active, shad}, stk),
		)
	}
}

// Pushes non-tail expressions onto the FBIP `rlin` stack.
func xaO2RlinPushNontail(xs any, active any, shad any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaO2RlinPushNontail(alTail(xs), active, shad, alCons([]any{alHead(xs), nil, active, shad}, stk))
	}
}

// Collects all arguments of a self-TCO call except the accumulator at parameter index `k`.
func xaO2RlinOtherArgs(args any, idx any, k any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else if alEqual(idx, k) {
		return xaO2RlinOtherArgs(alTail(args), (idx + 1), k, acc)
	} else {
		return xaO2RlinOtherArgs(alTail(args), (idx + 1), k, alCons(alHead(args), acc))
	}
}

// Validates and pushes `cond` tests (non-tail) and clause bodies onto the FBIP `rlin` stack.
func xaO2RlinPushCond(cls any, tail any, active any, shad any, stk any) any {
	if (cls == nil) {
		return alCons(true, stk)
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return nil
		} else {
			s1 := func() any { if pairp(alTail(cl)) { return xaO2RlinPushSeq(alTail(cl), tail, active, shad, stk) }; return stk }()
			return xaO2RlinPushCond(
				alTail(cls),
				tail,
				active,
				shad,
				alCons([]any{alHead(cl), nil, active, shad}, s1),
			)
		}
	}
}

// Validates and pushes `case` clause bodies onto the FBIP `rlin` stack.
func xaO2RlinPushCase(cls any, tail any, active any, shad any, stk any) any {
	if (cls == nil) {
		return alCons(true, stk)
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return nil
		} else {
			return xaO2RlinPushCase(
				alTail(cls),
				tail,
				active,
				shad,
				xaO2RlinPushSeq(alTail(cl), tail, active, shad, stk),
			)
		}
	}
}

// Sequentially queues `let*` RHSs and tracks shadowing of the active FBIP `rlin` accumulator.
func xaO2RlinLetstarStep(bnds any, lbody any, tail any, active any, shad any, rem any) any {
	if (bnds == nil) {
		return alCons(true, xaO2RlinPushSeq(lbody, tail, active, shad, rem))
	} else {
		b0 := alHead(bnds)
		if ((pairp(b0) == nil) || (symbolp(alHead(b0)) == nil) || (pairp(alTail(b0)) == nil)) {
			return nil
		} else {
			v0 := alStr(alHead(b0))
			nact := func() any { if (alTruthy(active) && alEqual(v0, active)) { return nil }; return active }()
			nshad := xaAvlPut(v0, true, shad)
			return xaO2RlinLetstarStep(
				alTail(bnds),
				lbody,
				tail,
				nact,
				nshad,
				alCons([]any{nth(1, b0), nil, active, shad}, rem),
			)
		}
	}
}

// Recognizes `(reverse active)` in tail position for in-place destructive list reversal.
func xaO2RlinRevOfP(expr any, active any, shad any) any {
	return alAnd(
		pairp(expr),
		func() any {
			return alAnd(
				symbolp(alHead(expr)),
				func() any {
					return alAnd(
						alEqual(alStr(alHead(expr)), "reverse"),
						func() any {
							return alAnd(
								(xaSbHasP("reverse", shad) == nil),
								func() any {
									return alAnd(
										alEqual(xaListLen(alTail(expr)), 1),
										func() any {
											return xaO2IsVarP(nth(1, expr), active)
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

// Splits a tail `(values ...)` arg list to verify `(reverse active)` occurs at most once alongside
// non-aliasing siblings.
func xaO2RlinValuesSplit(args any, active any, shad any, revseen any, others any) any {
	if (args == nil) {
		return alCons(revseen, reverse(others))
	} else {
		a := alHead(args)
		if ((revseen == nil) && alTruthy(xaO2RlinRevOfP(a, active, shad))) {
			return xaO2RlinValuesSplit(alTail(args), active, shad, true, others)
		} else {
			return xaO2RlinValuesSplit(alTail(args), active, shad, revseen, alCons(a, others))
		}
	}
}

// Whitelist of non-escaping predicates (`null`, `pairp`) permitted on an active `rlin` accumulator.
func xaO2RlinSafePredP(hn any, args any, active any, shad any) any {
	return alAnd(
		(xaSbHasP(hn, shad) == nil),
		func() any {
			return alAnd(
				alEqual(xaListLen(args), 1),
				func() any {
					return alAnd(
						(alEqual(hn, "null") || alEqual(hn, "pairp")),
						func() any {
							return xaO2IsVarP(alHead(args), active)
						},
					)
				},
			)
		},
	)
}

// Explicit-stack FBIP `rlin` verifier proving an accumulator is only extended via `cons`, never escapes,
// and ends in tail `reverse`.
func xaO2RlinLoop(stk any, fname any, arity any, k any, hasRev any) any {
	if (stk == nil) {
		return hasRev
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		expr := nth(0, it)
		tail := nth(1, it)
		active := nth(2, it)
		shad := nth(3, it)
		if (active == nil) {
			return xaO2RlinLoop(rem, fname, arity, k, hasRev)
		} else if symbolp(expr) {
			if alEqual(alStr(expr), active) {
				return nil
			} else {
				return xaO2RlinLoop(rem, fname, arity, k, hasRev)
			}
		} else if (pairp(expr) == nil) {
			return xaO2RlinLoop(rem, fname, arity, k, hasRev)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaO2RlinLoop(xaO2RlinPushNontail(expr, active, shad, rem), fname, arity, k, hasRev)
			} else {
				hn := alStr(hd)
				if alEqual(hn, active) {
					return nil
				} else if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaO2RlinLoop(rem, fname, arity, k, hasRev)
				} else if alEqual(hn, "with-arena") {
					if alTruthy(xaExprsUseVarP(args, active)) {
						return nil
					} else {
						return xaO2RlinLoop(rem, fname, arity, k, hasRev)
					}
				} else if alEqual(hn, "__xa_uniq") {
					return xaO2RlinLoop(
						func() any { if pairp(alTail(args)) { return alCons([]any{nth(1, args), tail, active, shad}, rem) }; return rem }(),
						fname,
						arity,
						k,
						hasRev,
					)
				} else if alEqual(hn, "if") {
					argc := xaListLen(args)
					if alEqual(argc, 2) {
						s1 := alCons([]any{nth(1, args), tail, active, shad}, rem)
						return xaO2RlinLoop(alCons([]any{alHead(args), nil, active, shad}, s1), fname, arity, k, hasRev)
					} else if alEqual(argc, 3) {
						s1 := alCons([]any{nth(2, args), tail, active, shad}, rem)
						s2 := alCons([]any{nth(1, args), tail, active, shad}, s1)
						return xaO2RlinLoop(alCons([]any{alHead(args), nil, active, shad}, s2), fname, arity, k, hasRev)
					} else {
						return nil
					}
				} else if alEqual(hn, "progn") {
					return xaO2RlinLoop(xaO2RlinPushSeq(args, tail, active, shad, rem), fname, arity, k, hasRev)
				} else if alEqual(hn, "cond") {
					cr := xaO2RlinPushCond(args, tail, active, shad, rem)
					if (cr == nil) {
						return nil
					} else {
						return xaO2RlinLoop(alTail(cr), fname, arity, k, hasRev)
					}
				} else if alEqual(hn, "case") {
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return nil
					} else {
						cr := xaO2RlinPushCase(
							alTail(args),
							tail,
							active,
							shad,
							alCons([]any{alHead(args), nil, active, shad}, rem),
						)
						if (cr == nil) {
							return nil
						} else {
							return xaO2RlinLoop(alTail(cr), fname, arity, k, hasRev)
						}
					}
				} else if alEqual(hn, "let") {
					if ((pairp(args) == nil) ||
						(pairp(alTail(args)) == nil) ||
						(xaO2VlinLetBndsOkP(alHead(args)) == nil)) {
						return nil
					} else {
						bnds := alHead(args)
						bnames := xaO2LetBndNames(bnds, nil)
						nact := func() any { if alTruthy(xaEuvSymInListP(bnames, active)) { return nil }; return active }()
						nshad := xaSymSetAddList(bnames, shad)
						s1 := xaO2RlinPushSeq(alTail(args), tail, nact, nshad, rem)
						return xaO2RlinLoop(
							xaO2RlinPushNontail(xaO2CollectRhss(bnds, nil), active, shad, s1),
							fname,
							arity,
							k,
							hasRev,
						)
					}
				} else if alEqual(hn, "let*") {
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return nil
					} else {
						lr := xaO2RlinLetstarStep(alHead(args), alTail(args), tail, active, shad, rem)
						if (lr == nil) {
							return nil
						} else {
							return xaO2RlinLoop(alTail(lr), fname, arity, k, hasRev)
						}
					}
				} else if alEqual(hn, "mv-let") {
					if ((pairp(args) == nil) ||
						(pairp(alTail(args)) == nil) ||
						(pairp(alTail(alTail(args))) == nil) ||
						(xaO2ScAllSymsP(alHead(args)) == nil)) {
						return nil
					} else {
						vars := alHead(args)
						nact := func() any { if alTruthy(xaEuvSymInListP(vars, active)) { return nil }; return active }()
						nshad := xaSymSetAddList(vars, shad)
						s1 := xaO2RlinPushSeq(alTail(alTail(args)), tail, nact, nshad, rem)
						return xaO2RlinLoop(alCons([]any{nth(1, args), nil, active, shad}, s1), fname, arity, k, hasRev)
					}
				} else if alEqual(hn, "lambda") {
					if ((pairp(args) == nil) || (xaO2ScAllSymsP(alHead(args)) == nil)) {
						return nil
					} else if ((!(alTruthy(xaEuvSymInListP(alHead(args), active)))) &&
						alTruthy(xaExprsUseVarP(alTail(args), active))) {
						return nil
					} else {
						return xaO2RlinLoop(rem, fname, arity, k, hasRev)
					}
				} else if alEqual(hn, "__xa_setq") {
					if ((pairp(args) == nil) || (symbolp(alHead(args)) == nil) || (pairp(alTail(args)) == nil)) {
						return nil
					} else if alEqual(alStr(alHead(args)), active) {
						return nil
					} else {
						return xaO2RlinLoop(alCons([]any{nth(1, args), nil, active, shad}, rem), fname, arity, k, hasRev)
					}
				} else if alEqual(hn, "__xa_while") {
					if alTruthy(xaExprsUseVarP(args, active)) {
						return nil
					} else {
						return xaO2RlinLoop(rem, fname, arity, k, hasRev)
					}
				} else if alTruthy(xaO2RlinSafePredP(hn, args, active, shad)) {
					return xaO2RlinLoop(rem, fname, arity, k, hasRev)
				} else if alTruthy(xaO2RlinRevOfP(expr, active, shad)) {
					if (tail == nil) {
						return nil
					} else {
						return xaO2RlinLoop(rem, fname, arity, k, true)
					}
				} else if (alEqual(hn, "values") && alTruthy(tail) && (xaSbHasP("values", shad) == nil)) {
					vr := xaO2RlinValuesSplit(args, active, shad, nil, nil)
					if alTruthy(alHead(vr)) {
						if alTruthy(xaExprsUseVarP(alTail(vr), active)) {
							return nil
						} else {
							return xaO2RlinLoop(xaO2RlinPushNontail(alTail(vr), active, shad, rem), fname, arity, k, true)
						}
					} else {
						return xaO2RlinLoop(xaO2RlinPushNontail(args, active, shad, rem), fname, arity, k, hasRev)
					}
				} else if (alEqual(hn, fname) && (xaSbHasP(hn, shad) == nil)) {
					if ((tail == nil) || (!(alEqual(xaListLen(args), arity)))) {
						return nil
					} else {
						chk := xaO2RlinSelfChecks(nth(k, args), xaO2RlinOtherArgs(args, 0, k, nil), active, shad)
						if alEq(chk, alSym("bad")) {
							return nil
						} else {
							return xaO2RlinLoop(xaO2RlinPushNontail(chk, active, shad, rem), fname, arity, k, hasRev)
						}
					}
				} else {
					return xaO2RlinLoop(xaO2RlinPushNontail(args, active, shad, rem), fname, arity, k, hasRev)
				}
			}
		}
	}
}

// Verifies whether parameter `k` qualifies for FBIP in-place `reverse` across its function body.
func xaO2CheckRlinBody(fname any, arity any, k any, pname any, params any, body any) any {
	shad0 := xaSymSetAddList(params, nil)
	return xaO2RlinLoop(xaO2RlinPushSeq(body, true, pname, shad0, nil), fname, arity, k, nil)
}

// Counts occurrences of a parameter name to reject duplicate parameter names in `rlin` candidates.
func xaO2RlinCountSym(pn any, params any, cnt any) any {
	if (params == nil) {
		return cnt
	} else if alEqual(alStr(alHead(params)), pn) {
		return xaO2RlinCountSym(pn, alTail(params), (cnt + 1))
	} else {
		return xaO2RlinCountSym(pn, alTail(params), cnt)
	}
}

// Computes initial per-parameter `rlin` candidate flags for unique, unmutated, uncaptured parameters.
func xaO2RlinInitFlags(fname any, arity any, params any, idx any, allparams any, body any, mset any, cset any, has1 any, acc any) any {
	if (params == nil) {
		if alTruthy(has1) {
			return alCons(true, reverse(acc))
		} else {
			return nil
		}
	} else {
		pn := alStr(alHead(params))
		ok := alAnd(
			(!(alEqual(pn, "nil"))),
			func() any {
				return alAnd(
					(!(alEqual(pn, "t"))),
					func() any {
						return alAnd(
							(xaSbHasP(pn, mset) == nil),
							func() any {
								return alAnd(
									(xaSbHasP(pn, cset) == nil),
									func() any {
										return alAnd(
											alEqual(xaO2RlinCountSym(pn, allparams, 0), 1),
											func() any {
												return xaO2CheckRlinBody(fname, arity, idx, pn, allparams, body)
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
		flg := func() any { if alTruthy(ok) { return 1 }; return 0 }()
		nh := func() any { if alTruthy(ok) { return true }; return has1 }()
		return xaO2RlinInitFlags(
			fname,
			arity,
			alTail(params),
			(idx + 1),
			allparams,
			body,
			mset,
			cset,
			nh,
			alCons(flg, acc),
		)
	}
}

// Pushes expressions paired with `(shad lshad)` onto the `rlin` call-site scanner stack.
func xaO2RlinPush3(xs any, shad any, lshad any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaO2RlinPush3(alTail(xs), shad, lshad, alCons([]any{alHead(xs), shad, lshad}, stk))
	}
}

// Pushes `let` initializer RHSs paired with `(shad lshad)` onto the `rlin` call-site scanner stack.
func xaO2RlinPushRhss3(bnds any, shad any, lshad any, stk any) any {
	if (bnds == nil) {
		return stk
	} else {
		b := alHead(bnds)
		if (pairp(b) && pairp(alTail(b))) {
			return xaO2RlinPushRhss3(alTail(bnds), shad, lshad, alCons([]any{nth(1, b), shad, lshad}, stk))
		} else {
			return xaO2RlinPushRhss3(alTail(bnds), shad, lshad, stk)
		}
	}
}

// Pushes all `cond` clause expressions paired with `(shad lshad)` onto the `rlin` call-site scanner stack.
func xaO2RlinPushCond3(cls any, shad any, lshad any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			return xaO2RlinPushCond3(alTail(cls), shad, lshad, xaO2RlinPush3(cl, shad, lshad, stk))
		} else {
			return xaO2RlinPushCond3(alTail(cls), shad, lshad, stk)
		}
	}
}

// Pushes all `case` clause bodies paired with `(shad lshad)` onto the `rlin` call-site scanner stack.
func xaO2RlinPushCase3(cls any, shad any, lshad any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			return xaO2RlinPushCase3(alTail(cls), shad, lshad, xaO2RlinPush3(alTail(cl), shad, lshad, stk))
		} else {
			return xaO2RlinPushCase3(alTail(cls), shad, lshad, stk)
		}
	}
}

// Queues `let*` RHSs while extending both `shad` and local-shadow `lshad` for `rlin` call-site scanning.
func xaO2RlinScanLetstar(bnds any, shad any, lshad any, stk any) any {
	if (bnds == nil) {
		return []any{shad, lshad, stk}
	} else {
		b := alHead(bnds)
		if ((pairp(b) == nil) || (pairp(alTail(b)) == nil)) {
			return xaO2RlinScanLetstar(alTail(bnds), shad, lshad, stk)
		} else {
			s1 := alCons([]any{nth(1, b), shad, lshad}, stk)
			vn := alStr(xaMacBndVar(b))
			return xaO2RlinScanLetstar(alTail(bnds), xaAvlPut(vn, true, shad), xaAvlPut(vn, true, lshad), s1)
		}
	}
}

// Tests whether a self-call passes accumulator `pn` directly, via `(cons _ pn)` or through a join of those
// (xa-o2-join-arg-walk).
func xaO2RlinSelfPassP(arg any, pn any, shad any) any {
	return (!(xaO2JoinArgWalk([]any{alCons(arg, shad)}, alSym("r"), pn, alSym("none"), nil, nil) == nil))
}

// Expressions of an `rlin` self-call that may not mention the accumulator `active` (the other arguments and the
// accumulator argument's join checks), or `'bad` when the accumulator argument has another shape or one mentions it.
func xaO2RlinSelfChecks(ak any, others any, active any, shad any) any {
	jr := xaO2JoinArgWalk([]any{alCons(ak, shad)}, alSym("r"), active, alSym("none"), nil, nil)
	if (jr == nil) {
		return alSym("bad")
	} else {
		chk := xaAppendFast(alTail(jr), others)
		if alTruthy(xaExprsUseVarP(chk, active)) {
			return alSym("bad")
		} else {
			return chk
		}
	}
}

// Intersects self-call arguments against `rlin` flags, accepting fresh spines or unshadowed `pn`/`(cons _
// pn)` pass-through.
func xaO2RlinMergeSelf(args any, params any, flags any, shad any, lshad any, mod any, acc any) any {
	if (flags == nil) {
		return reverse(acc)
	} else {
		flg := alHead(flags)
		a0 := alHead(args)
		pn := alStr(alHead(params))
		if alEqual(flg, 0) {
			return xaO2RlinMergeSelf(alTail(args), alTail(params), alTail(flags), shad, lshad, mod, alCons(0, acc))
		} else if (alTruthy(xaO2FreshSpineP(a0, shad, mod)) ||
			((xaSbHasP(pn, lshad) == nil) && alTruthy(xaO2RlinSelfPassP(a0, pn, shad)))) {
			return xaO2RlinMergeSelf(alTail(args), alTail(params), alTail(flags), shad, lshad, mod, alCons(1, acc))
		} else {
			return xaO2RlinMergeSelf(alTail(args), alTail(params), alTail(flags), shad, lshad, mod, alCons(0, acc))
		}
	}
}

// Records a direct call site against the `rlin` table, verifying fresh spines on external calls and
// pass-through on self-calls.
func xaO2RlinRecordCall(hname any, args any, curfn any, shad any, lshad any, mod any, tbl any) any {
	hit := xaSbGet(hname, tbl)
	if (hit == nil) {
		return tbl
	} else {
		ent := alTail(hit)
		if alEqual(nth(1, ent), 1) {
			return tbl
		} else {
			frec := alTail(xaSbGet(hname, xaCmodXcmfuns(mod)))
			if (!(alEqual(xaListLen(args), nth(1, frec)))) {
				return xaFpMarkEscape(hname, tbl)
			} else if alEqual(hname, curfn) {
				nflags := xaO2RlinMergeSelf(args, nth(2, frec), nth(2, ent), shad, lshad, mod, nil)
				return xaSbPut(hname, []any{nth(0, ent), 0, nflags}, tbl)
			} else {
				nflags := xaO2LinMergeExt(args, nth(2, ent), shad, mod, nil)
				return xaSbPut(hname, []any{1, 0, nflags}, tbl)
			}
		}
	}
}

// Explicit-stack call-site and escape scanner verifying all callers supply freshly owned spines to `rlin` callees.
func xaO2RlinScanLoop(stk any, curfn any, mod any, tbl any) any {
	if (stk == nil) {
		return tbl
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		expr := nth(0, top)
		shad := nth(1, top)
		lshad := nth(2, top)
		if symbolp(expr) {
			nm := alStr(expr)
			if (xaSbHasP(nm, shad) == nil) {
				return xaO2RlinScanLoop(rem, curfn, mod, xaFpMarkEscape(nm, tbl))
			} else {
				return xaO2RlinScanLoop(rem, curfn, mod, tbl)
			}
		} else if (pairp(expr) == nil) {
			return xaO2RlinScanLoop(rem, curfn, mod, tbl)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaO2RlinScanLoop(xaO2RlinPush3(expr, shad, lshad, rem), curfn, mod, tbl)
			} else {
				hn := alStr(hd)
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaO2RlinScanLoop(rem, curfn, mod, tbl)
				} else if alEqual(hn, "case") {
					return xaO2RlinScanLoop(
						alCons([]any{alHead(args), shad, lshad}, xaO2RlinPushCase3(alTail(args), shad, lshad, rem)),
						curfn,
						mod,
						tbl,
					)
				} else if alEqual(hn, "let") {
					bnds := alHead(args)
					s1 := xaO2RlinPushRhss3(bnds, shad, lshad, rem)
					bnames := xaO2LetBndNames(bnds, nil)
					nshad := xaSymSetAddList(bnames, shad)
					nlshad := xaSymSetAddList(bnames, lshad)
					return xaO2RlinScanLoop(xaO2RlinPush3(alTail(args), nshad, nlshad, s1), curfn, mod, tbl)
				} else if alEqual(hn, "let*") {
					res := xaO2RlinScanLetstar(alHead(args), shad, lshad, rem)
					return xaO2RlinScanLoop(
						xaO2RlinPush3(alTail(args), nth(0, res), nth(1, res), nth(2, res)),
						curfn,
						mod,
						tbl,
					)
				} else if alEqual(hn, "mv-let") {
					s1 := alCons([]any{nth(1, args), shad, lshad}, rem)
					nshad := xaSymSetAddList(alHead(args), shad)
					nlshad := xaSymSetAddList(alHead(args), lshad)
					return xaO2RlinScanLoop(xaO2RlinPush3(alTail(alTail(args)), nshad, nlshad, s1), curfn, mod, tbl)
				} else if alEqual(hn, "lambda") {
					nshad := xaSymSetAddList(alHead(args), shad)
					nlshad := xaSymSetAddList(alHead(args), lshad)
					return xaO2RlinScanLoop(xaO2RlinPush3(alTail(args), nshad, nlshad, rem), curfn, mod, tbl)
				} else if alEqual(hn, "cond") {
					return xaO2RlinScanLoop(xaO2RlinPushCond3(args, shad, lshad, rem), curfn, mod, tbl)
				} else if alEqual(hn, "__xa_setq") {
					return xaO2RlinScanLoop(alCons([]any{nth(1, args), shad, lshad}, rem), curfn, mod, tbl)
				} else {
					tbl2 := func() any { if (xaSbHasP(hn, shad) == nil) { return xaO2RlinRecordCall(hn, args, curfn, shad, lshad, mod, tbl) }; return tbl }()
					return xaO2RlinScanLoop(xaO2RlinPush3(args, shad, lshad, rem), curfn, mod, tbl2)
				}
			}
		}
	}
}

// Scans every function body in the module to validate callers of FBIP `rlin` candidates.
func xaO2RlinScanDefuns(names any, mod any, tbl any) any {
	if (names == nil) {
		return tbl
	} else {
		fn := alHead(names)
		frec := alTail(xaSbGet(fn, xaCmodXcmfuns(mod)))
		body := nth(3, frec)
		if (xaO2BodyMentionsTblLoop(body, tbl) == nil) {
			return xaO2RlinScanDefuns(alTail(names), mod, tbl)
		} else {
			shad0 := xaSymSetAddList(nth(2, frec), nil)
			stk0 := xaO2RlinPush3(body, shad0, nil, nil)
			tbl2 := xaO2RlinScanLoop(stk0, fn, mod, tbl)
			return xaO2RlinScanDefuns(alTail(names), mod, tbl2)
		}
	}
}

// Explicit-stack scan checking whether an AST constructs any unboxed `__xa_raw_f64_struct` or `__xa_raw_i64_struct`.
func xaO2HasRawStructLoop(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if symbolp(e) {
			nm := alStr(e)
			if (alEqual(nm, "__xa_raw_f64_struct") || alEqual(nm, "__xa_raw_i64_struct")) {
				return true
			} else {
				return xaO2HasRawStructLoop(rem)
			}
		} else if pairp(e) {
			if (symbolp(alHead(e)) &&
				(alEqual(alStr(alHead(e)), "quote") || alEqual(alStr(alHead(e)), "__xa_vec_lit"))) {
				return xaO2HasRawStructLoop(rem)
			} else {
				return xaO2HasRawStructLoop(alCons(alHead(e), alCons(alTail(e), rem)))
			}
		} else {
			return xaO2HasRawStructLoop(rem)
		}
	}
}

// Track up to 2 distinct using blocks per var: `(list b0)` or `(list b0 b1)` or `'many`.
// local
func xaAirR1MarkUse(v any, b int64, um any) any {
	cur := alGet(um, v)
	if (cur == nil) {
		return alPut(um, v, []any{b})
	} else if alEq(cur, alSym("many")) {
		return um
	} else if alEqual(alHead(cur), b) {
		return um
	} else if (alTail(cur) == nil) {
		return alPut(um, v, []any{alHead(cur), b})
	} else if alEqual(alHead(alTail(cur)), b) {
		return um
	} else {
		return alPut(um, v, alSym("many"))
	}
}

// local
func xaAirR1MarkBargs(as any, b int64, um any) any {
	if (as == nil) {
		return um
	} else {
		a := alHead(as)
		return xaAirR1MarkBargs(
			alTail(as),
			b,
			func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return xaAirR1MarkUse(xaAirVOpArg1(a), b, um) }; return um }(),
		)
	}
}

// local
func xaAirR1MarkOps(as any, b int64, um any) any {
	if (as == nil) {
		return um
	} else {
		a := alHead(as)
		tg := xaAirVOpTag(a)
		if alEq(tg, alSym("var")) {
			return xaAirR1MarkOps(alTail(as), b, xaAirR1MarkUse(xaAirVOpArg1(a), b, um))
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR1MarkOps(alTail(as), b, xaAirR1MarkBargs(xaAirVOpArg2(a), b, um))
		} else if alEq(tg, alSym("sw-arm")) {
			br := xaAirVOpArg2(a)
			return xaAirR1MarkOps(
				alTail(as),
				b,
				func() any { if alEq(xaAirVOpTag(br), alSym("blk-ref")) { return xaAirR1MarkBargs(xaAirVOpArg2(br), b, um) }; return um }(),
			)
		} else {
			return xaAirR1MarkOps(alTail(as), b, um)
		}
	}
}

// local
func xaAirR1UsesInsts(insts []any, i int64, n int64, b int64, um any) any {
	if (i >= n) {
		return um
	} else {
		return xaAirR1UsesInsts(
			insts,
			alWrap((i + 1)),
			n,
			b,
			xaAirR1MarkOps(xaAirInstArgs(alVecRef(insts, i)), b, um),
		)
	}
}

func xaAirR1UsesBlks(blocks []any, b int64, nb int64, um any) any {
	if (b >= nb) {
		return um
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		um1 := xaAirR1UsesInsts(insts, 0, alLen(insts), b, um)
		um2 := func() any { if (tm == nil) { return um1 }; return xaAirR1MarkOps(xaAirTermArgs(tm), b, um1) }()
		return xaAirR1UsesBlks(blocks, alWrap((b + 1)), nb, um2)
	}
}

// Never sink `l.sext`/`l.zext` away from their producing `l.load`/`l.loadx` (preserves fused `movslq`/`movzbl`).
func xaAirR1PureSinkOpP(op any) any {
	return (alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.sar") ||
		alEqual(op, "l.shr") ||
		alEqual(op, "l.trunc") ||
		alEqual(op, "l.fix.word") ||
		alEqual(op, "h.const"))
}

// True when no var operand of `as` has GC-managed `val` type (safe to sink across any block without extending GC roots).
func xaAirR1NoValArgsP(as any, vt any) any {
	if (as == nil) {
		return true
	} else if (alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
		alEqual(alStr(xaAirVValType(xaAirVOpArg1(alHead(as)), vt)), "val")) {
		return nil
	} else {
		return xaAirR1NoValArgsP(alTail(as), vt)
	}
}

// True when instruction `ins` is a pinned op (such as `h.refine`) that must stay in the leading prefix of its block.
func xaAirR1PinnedInstP(ins any) any {
	op := xaAirInstOp(ins)
	opstr := func() any { if stringp(op) { return op }; return alStr(op) }()
	if alEqual(opstr, "h.refine") {
		return true
	} else {
		info := xaAirOpInfo(opstr)
		return ((!(info == nil)) && (!((nth(5, info) & 4) == 0)))
	}
}

// Strictly tail-recursive check whether variable name `dn` appears in fact S-expression worklist `wl`.
// local
func xaAirR1SexpHasVarWl(wl any, dn any) any {
	if (wl == nil) {
		return nil
	} else if pairp(alHead(wl)) {
		return xaAirR1SexpHasVarWl(alCons(alHead(alHead(wl)), alCons(alTail(alHead(wl)), alTail(wl))), dn)
	} else if ((stringp(alHead(wl)) || symbolp(alHead(wl))) && alEqual(alStr(alHead(wl)), dn)) {
		return true
	} else {
		return xaAirR1SexpHasVarWl(alTail(wl), dn)
	}
}

// True when any leading pinned instruction in `v` references `dn` in its operands or facts.
func xaAirR1PinnedUsesVarP(v []any, i int64, n int64, dn any) any {
	if ((i >= n) || (!(alTruthy(xaAirR1PinnedInstP(alVecRef(v, i)))))) {
		return nil
	} else {
		ins := alVecRef(v, i)
		hit := alOr(
			xaAirSbbOpsUsesAnyP(xaAirInstArgs(ins), alPut(map[any]any{}, dn, true)),
			func() any {
				return xaAirR1SexpHasVarWl(xaAirInstFacts(ins), dn)
			},
		)
		if alTruthy(hit) {
			return true
		} else {
			return xaAirR1PinnedUsesVarP(v, alWrap((i + 1)), n, dn)
		}
	}
}

// True when block `tid`'s leading pinned-op prefix references variable `dn`.
func xaAirR1BlkPinnedUsesP(blocks []any, tid int64, dn any) any {
	insts := xaAirBlkInsts(alVecRef(blocks, tid))
	return xaAirR1PinnedUsesVarP(insts, 0, alLen(insts), dn)
}

// Append remaining instructions `v[i..n)` onto reverse accumulator `acc` and return a forward vector.
// local
func xaAirR1CopyTail(v []any, i int64, n int64, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirR1CopyTail(v, alWrap((i + 1)), n, alCons(alVecRef(v, i), acc))
	}
}

// Push leading pinned instructions `v[i..p)` in reverse onto `acc`, returning `(cons p acc)`.
// local
func xaAirR1PushPinned(v []any, i int64, n int64, acc any) any {
	if ((i >= n) || (!(alTruthy(xaAirR1PinnedInstP(alVecRef(v, i)))))) {
		return alCons(i, acc)
	} else {
		return xaAirR1PushPinned(v, alWrap((i + 1)), n, alCons(alVecRef(v, i), acc))
	}
}

// local
func xaAirR1SinkScanBlk(blocks []any, insts []any, i int64, b int64, coldM any, um any, vt any, taken any, sinkM any, csubM any, sunkFrom any, kept any, chg any) any {
	if (i < 0) {
		return []any{xaAirListToVec(kept), taken, sinkM, csubM, chg}
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		op := alStr(xaAirInstOp(ins))
		dn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		tgts := func() any { if (dn == nil) { return nil }; return alGet(um, dn) }()
		can := alAnd(
			pairp(tgts),
			func() any {
				return alAnd(
					(!(alEq(tgts, alSym("many")))),
					func() any {
						return alAnd(
							(!(alHas(csubM, b))),
							func() any {
								return alAnd(xaAirR1PureSinkOpP(op), func() any { return xaAirR1NoValArgsP(xaAirInstArgs(ins), vt) })
							},
						)
					},
				)
			},
		)
		if (alTruthy(can) &&
			(alTail(tgts) == nil) &&
			(!(alHead(tgts) == b)) &&
			alHas(coldM, alHead(tgts)) &&
			(!(alHas(csubM, alHead(tgts)))) &&
			(!(alTruthy(xaAirR1BlkPinnedUsesP(blocks, alHead(tgts), dn))))) {
			t0 := alHead(tgts)
			return xaAirR1SinkScanBlk(
				blocks,
				insts,
				alWrap((i - 1)),
				b,
				coldM,
				um,
				vt,
				taken,
				alPut(sinkM, t0, alCons(ins, alGet(sinkM, t0))),
				csubM,
				sunkFrom,
				kept,
				true,
			)
		} else if (alTruthy(can) &&
			pairp(alTail(tgts)) &&
			(alTail(alTail(tgts)) == nil) &&
			(!(alHead(tgts) == b)) &&
			(!(alHead(alTail(tgts)) == b)) &&
			alHas(coldM, alHead(tgts)) &&
			alHas(coldM, alHead(alTail(tgts))) &&
			(!(alHas(sunkFrom, alHead(tgts)))) &&
			(!(alHas(sunkFrom, alHead(alTail(tgts))))) &&
			(!(alHas(sinkM, alHead(tgts)))) &&
			(!(alHas(sinkM, alHead(alTail(tgts))))) &&
			(!(alHas(csubM, alHead(tgts)))) &&
			(!(alHas(csubM, alHead(alTail(tgts))))) &&
			(!(alTruthy(xaAirR1BlkPinnedUsesP(blocks, alHead(tgts), dn)))) &&
			(!(alTruthy(xaAirR1BlkPinnedUsesP(blocks, alHead(alTail(tgts)), dn))))) {
			t0 := alHead(tgts)
			t1 := alHead(alTail(tgts))
			dn2 := xaAirOptLoopFreshBlk(alCat("_r1c_", dn, "_"), "", t1, vt, taken)
			d0 := alHead(ds)
			ins2 := xaAirMkInst(
				[]any{[]any{dn2, xaAirVDstType(d0)}},
				op,
				xaAirInstArgs(ins),
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			sm1 := alPut(sinkM, t0, alCons(ins, alGet(sinkM, t0)))
			sm2 := alPut(sm1, t1, alCons(ins2, alGet(sm1, t1)))
			cs1 := alPut(csubM, t1, alPut(func() any { if alHas(csubM, t1) { return alGet(csubM, t1) }; return map[any]any{} }(), dn, []any{alSym("var"), dn2}))
			return xaAirR1SinkScanBlk(
				blocks,
				insts,
				alWrap((i - 1)),
				b,
				coldM,
				um,
				vt,
				alPut(taken, dn2, true),
				sm2,
				cs1,
				sunkFrom,
				kept,
				true,
			)
		} else {
			return xaAirR1SinkScanBlk(
				blocks,
				insts,
				alWrap((i - 1)),
				b,
				coldM,
				um,
				vt,
				taken,
				sinkM,
				csubM,
				sunkFrom,
				alCons(ins, kept),
				chg,
			)
		}
	}
}

// local
func xaAirR1ColdSet(blocks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		isC := xaAirOptLicmTagP(xaAirBlkAttrs(alVecRef(blocks, b)), "cold")
		return xaAirR1ColdSet(
			blocks,
			alWrap((b + 1)),
			nb,
			func() any { if alTruthy(isC) { return alPut(m, b, true) }; return m }(),
		)
	}
}

// local
func xaAirR1SinkBlks(blocks []any, rrpo any, coldM any, um any, vt any, taken any, sinkM any, csubM any, sunkFrom any, edits any, chg any) any {
	if (rrpo == nil) {
		return []any{edits, sinkM, csubM, chg}
	} else if alHas(coldM, alHead(rrpo)) {
		return xaAirR1SinkBlks(blocks, alTail(rrpo), coldM, um, vt, taken, sinkM, csubM, sunkFrom, edits, chg)
	} else {
		b := alHead(rrpo)
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		r := xaAirR1SinkScanBlk(
			blocks,
			insts,
			alWrap((alLen(insts) - 1)),
			b,
			coldM,
			um,
			vt,
			taken,
			sinkM,
			csubM,
			sunkFrom,
			nil,
			nil,
		)
		bchg := nth(4, r)
		ed1 := func() any {
			if alTruthy(bchg) {
				return alPut(edits, b, xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					nth(0, r),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				))
			} else {
				return edits
			}
		}()
		return xaAirR1SinkBlks(
			blocks,
			alTail(rrpo),
			coldM,
			um,
			vt,
			nth(1, r),
			nth(2, r),
			nth(3, r),
			func() any { if alTruthy(bchg) { return alPut(sunkFrom, b, true) }; return sunkFrom }(),
			ed1,
			alOr(chg, func() any { return bchg }),
		)
	}
}

// Tail-recursively split leading pinned instructions of list `ys` and insert forward-ordered `xs` after them.
// local
func xaAirR1PrependListLoop(xs any, ys any, acc any) any {
	if (pairp(ys) && alTruthy(xaAirR1PinnedInstP(alHead(ys)))) {
		return xaAirR1PrependListLoop(xs, alTail(ys), alCons(alHead(ys), acc))
	} else {
		return xaRevPrepend(xaRevPrepend(xs, acc), ys)
	}
}

// Insert forward-ordered instructions `xs` immediately after the leading pinned-op prefix of list `ys`.
func xaAirR1PrependList(xs any, ys any) any {
	if (xs == nil) {
		return ys
	} else {
		return xaAirR1PrependListLoop(xs, ys, nil)
	}
}

// Insert forward-ordered instructions `xs` immediately after the leading pinned-op prefix of `v`.
func xaAirR1PrependVec(xs any, v []any, i int64, n int64, acc any) any {
	pr := xaAirR1PushPinned(v, i, n, nil)
	p := alHead(pr)
	a1 := xaRevPrepend(xs, alTail(pr))
	return xaAirR1CopyTail(v, p, n, a1)
}

// local
func xaAirR1SubstInsts(insts []any, i int64, n int64, sm any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(insts, i)
		nas := xaAirOptSubstOps(xaAirInstArgs(ins), sm, nil)
		return xaAirR1SubstInsts(
			insts,
			alWrap((i + 1)),
			n,
			sm,
			alCons(xaAirMkInst(
				xaAirInstDsts(ins),
				xaAirInstOp(ins),
				nas,
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			), acc),
		)
	}
}

func xaAirR1SinkApply(blocks []any, b int64, nb int64, edits any, sinkM any, csubM any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		b0 := func() any { if alHas(edits, b) { return alGet(edits, b) }; return alVecRef(blocks, b) }()
		snk := alGet(sinkM, b)
		csm := alGet(csubM, b)
		i0 := xaAirBlkInsts(b0)
		i1 := func() any { if (csm == nil) { return i0 }; return xaAirR1SubstInsts(i0, 0, alLen(i0), csm, nil) }()
		t0 := xaAirBlkTerm(b0)
		t1 := func() any {
			if ((csm == nil) || (t0 == nil)) {
				return t0
			} else {
				return xaAirMkTerm(
					xaAirTermOp(t0),
					xaAirOptSubstOps(xaAirTermArgs(t0), csm, nil),
					xaAirTermSrc(t0),
					xaAirTermAttrs(t0),
				)
			}
		}()
		i2 := func() any { if (snk == nil) { return i1 }; return xaAirR1PrependVec(snk, i1, 0, alLen(i1), reverse(snk)) }()
		b1 := func() any { if ((snk == nil) && (csm == nil)) { return b0 }; return xaAirMkBlk(b, xaAirBlkName(b0), xaAirBlkParams(b0), i2, t1, xaAirBlkAttrs(b0)) }()
		return xaAirR1SinkApply(blocks, alWrap((b + 1)), nb, edits, sinkM, csubM, alCons(b1, acc))
	}
}

// Public entry R1-B: Sink pure non-val-operand instructions used solely in 1-2 cold blocks (3 rounds for chains).
// local
func xaAirOptR1SinkOnce(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	vt := xaAirFnValtbl(fn)
	coldM := xaAirR1ColdSet(blocks, 0, nb, map[any]any{})
	if (alLen(coldM) == 0) {
		return fn
	} else {
		pri := xaAirOptBlksPri(blocks, xaAirFnBlkidx(fn))
		rpo := nth(1, pri)
		if (!(xaListLen(rpo) == nb)) {
			return fn
		} else {
			um := xaAirR1UsesBlks(blocks, 0, nb, map[any]any{})
			r := xaAirR1SinkBlks(
				blocks,
				reverse(rpo),
				coldM,
				um,
				vt,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
				nil,
			)
			if (!(alTruthy(nth(3, r)))) {
				return fn
			} else {
				return xaAirOptRebuildFn(fn, xaAirR1SinkApply(blocks, 0, nb, nth(0, r), nth(1, r), nth(2, r), nil))
			}
		}
	}
}

func xaAirOptR1SinkColdFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		f1 := xaAirOptR1SinkOnce(fn)
		if alEq(f1, fn) {
			return fn
		} else {
			f2 := xaAirOptR1SinkOnce(f1)
			if alEq(f2, f1) {
				return f1
			} else {
				return xaAirOptR1SinkOnce(f2)
			}
		}
	}
}

// Match single-pred `B2` with 0 params and 1 inst `(c2 = l.ult (i K2) ln; br c2 B3 Trap)` where `K2 >= k1`.
// local
func xaAirR1MatchC2(blk any, k1 int64, ln any, trap any) any {
	ps := xaAirBlkParams(blk)
	insts := xaAirBlkInsts(blk)
	tm := xaAirBlkTerm(blk)
	if (pairp(ps) ||
		(!(alLen(insts) == 1)) ||
		(tm == nil) ||
		(!(alEqual(alStr(xaAirTermOp(tm)), "br")))) {
		return nil
	} else {
		i0 := alVecRef(insts, 0)
		d0 := xaAirInstDsts(i0)
		a0 := xaAirInstArgs(i0)
		tas := xaAirTermArgs(tm)
		if (alEqual(alStr(xaAirInstOp(i0)), "l.ult") &&
			pairp(d0) &&
			(alTail(d0) == nil) &&
			(xaListLen(a0) == 2) &&
			alEq(xaAirVOpTag(nth(0, a0)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0, a0)))) &&
			(xaAirVOpArg1(nth(0, a0)) >= k1) &&
			(xaAirVOpArg1(nth(0, a0)) <= 1073741823) &&
			alEq(xaAirVOpTag(nth(1, a0)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, a0)), ln) &&
			(xaListLen(tas) == 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, tas)), xaAirVDstName(alHead(d0))) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
			(xaAirVOpArg2(nth(2, tas)) == nil) &&
			alEqual(xaAirVOpArg1(nth(2, tas)), trap)) {
			return []any{xaAirVOpArg1(nth(0, a0)), xaAirVDstName(alHead(d0)), nth(1, tas)}
		} else {
			return nil
		}
	}
}

// Match single-pred `B2` with 0 params and 2 insts `(v2 = l.add base (i K2); c2 = l.ult v2 ln; br c2 B3 F2)`
// where `base` is either `x` (so `d = K2`) or `x`'s base `bx` (`x = l.add bx K1`, so `d = K2 - K1`), `1 <= d <= 16`.
// local
func xaAirR1MatchBw2(blk any, x any, ln any, bx any, k1 int64) any {
	ps := xaAirBlkParams(blk)
	insts := xaAirBlkInsts(blk)
	tm := xaAirBlkTerm(blk)
	if (pairp(ps) ||
		(!(alLen(insts) == 2)) ||
		(tm == nil) ||
		(!(alEqual(alStr(xaAirTermOp(tm)), "br")))) {
		return nil
	} else {
		i0 := alVecRef(insts, 0)
		i1 := alVecRef(insts, 1)
		d0 := xaAirInstDsts(i0)
		d1 := xaAirInstDsts(i1)
		a0 := xaAirInstArgs(i0)
		a1 := xaAirInstArgs(i1)
		tas := xaAirTermArgs(tm)
		isAdd := alAnd(
			alEqual(alStr(xaAirInstOp(i0)), "l.add"),
			func() any {
				return alAnd(
					pairp(d0),
					func() any {
						return alAnd(
							(alTail(d0) == nil),
							func() any {
								return alAnd(
									(xaListLen(a0) == 2),
									func() any {
										return alAnd(
											alEq(xaAirVOpTag(nth(0, a0)), alSym("var")),
											func() any {
												return alAnd(
													alEq(xaAirVOpTag(nth(1, a0)), alSym("imm-i")),
													func() any {
														return xaAirS3FixnumP(xaAirVOpArg1(nth(1, a0)))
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
		b0 := func() any { if alTruthy(isAdd) { return xaAirVOpArg1(nth(0, a0)) }; return nil }()
		k2 := func() any { if alTruthy(isAdd) { return xaAirVOpArg1(nth(1, a0)) }; return -1 }()
		dk := func() any {
			if (alTruthy(isAdd) && alEqual(b0, x)) {
				return k2
			} else if (alTruthy(isAdd) && (!(bx == nil)) && alEqual(b0, bx)) {
				return alWrap((k2 - k1))
			} else {
				return -1
			}
		}()
		if ((dk >= 1) &&
			(dk <= 16) &&
			alEqual(alStr(xaAirInstOp(i1)), "l.ult") &&
			pairp(d1) &&
			(alTail(d1) == nil) &&
			(xaListLen(a1) == 2) &&
			alEq(xaAirVOpTag(nth(0, a1)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, a1)), xaAirVDstName(alHead(d0))) &&
			alEq(xaAirVOpTag(nth(1, a1)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, a1)), ln) &&
			(xaListLen(tas) == 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, tas)), xaAirVDstName(alHead(d1))) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			(xaAirVOpArg2(nth(1, tas)) == nil) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref"))) {
			return []any{
				dk,
				xaAirVDstName(alHead(d0)),
				xaAirVDstName(alHead(d1)),
				xaAirVOpArg1(nth(1, tas)),
				nth(2, tas),
				i0,
			}
		} else {
			return nil
		}
	}
}

// Unwrap `x = (l.add bx (i K1))` (`1 <= K1 <= 16`) in `def-m`, returning `(cons bx K1)` or `(cons nil 0)`.
// local
func xaAirR1AddkOf(x any, defM any) any {
	ins := alGet(defM, x)
	if ((ins == nil) || (!(alEqual(alStr(xaAirInstOp(ins)), "l.add")))) {
		return alCons(nil, 0)
	} else {
		as := xaAirInstArgs(ins)
		if ((xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
			(xaAirVOpArg1(nth(1, as)) >= 1) &&
			(xaAirVOpArg1(nth(1, as)) <= 16)) {
			return alCons(xaAirVOpArg1(nth(0, as)), xaAirVOpArg1(nth(1, as)))
		} else {
			return alCons(nil, 0)
		}
	}
}

// Compute map of all blocks dominated by `root` under `idom` (for SSA-dominance checks).
func xaAirR1DomSet(blocks []any, b int64, nb int64, root int64, idom any, m any) any {
	if (b >= nb) {
		return m
	} else {
		return xaAirR1DomSet(
			blocks,
			alWrap((b + 1)),
			nb,
			root,
			idom,
			func() any { if alTruthy(xaAirR1DomP(root, b, idom, nb)) { return alPut(m, b, true) }; return m }(),
		)
	}
}

// Scan blocks for C1 (const-const same-trap `l.ult`) and C2 (different-fallback `x <u ln` + `x+d <u ln`).
// Tracks bypassed inner blocks in `skip-m` so a bypassed `B2` can never be chained as a new outer block.
// local
func xaAirR1BceScan(blocks []any, b int64, nb int64, blkidx any, idom any, predCnt any, lenM any, defM any, vt any, taken any, limM any, insM any, preM any, skipM any, edits any, extra any, chg any) any {
	if (b >= nb) {
		return []any{edits, insM, preM, extra, chg}
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		n := alLen(insts)
		tm := xaAirBlkTerm(blk)
		if ((n < 1) ||
			(tm == nil) ||
			(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
			alHas(edits, b) ||
			alHas(skipM, b)) {
			return xaAirR1BceScan(
				blocks,
				alWrap((b + 1)),
				nb,
				blkidx,
				idom,
				predCnt,
				lenM,
				defM,
				vt,
				taken,
				limM,
				insM,
				preM,
				skipM,
				edits,
				extra,
				chg,
			)
		} else {
			last := alVecRef(insts, alWrap((n - 1)))
			ld := xaAirInstDsts(last)
			la := xaAirInstArgs(last)
			tas := xaAirTermArgs(tm)
			okUlt := (alEqual(alStr(xaAirInstOp(last)), "l.ult") &&
				pairp(ld) &&
				(alTail(ld) == nil) &&
				(xaListLen(la) == 2) &&
				alEq(xaAirVOpTag(nth(1, la)), alSym("var")) &&
				(xaListLen(tas) == 3) &&
				alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, tas)), xaAirVDstName(alHead(ld))) &&
				alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
				(xaAirVOpArg2(nth(1, tas)) == nil) &&
				alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")))
			b2id := func() any { if alTruthy(okUlt) { return alGet(blkidx, xaAirVOpArg1(nth(1, tas))) }; return nil }()
			b2Ok := ((!(b2id == nil)) &&
				(!(b2id == b)) &&
				alEqual(alGet(predCnt, b2id), 1) &&
				(!(alHas(edits, b2id))) &&
				(!(alHas(skipM, b2id))) &&
				(!(alHas(preM, b2id))))
			ln := func() any { if alTruthy(okUlt) { return xaAirVOpArg1(nth(1, la)) }; return nil }()
			c1nm := func() any { if alTruthy(okUlt) { return xaAirVDstName(alHead(ld)) }; return nil }()
			if (alTruthy(b2Ok) &&
				alEq(xaAirVOpTag(nth(0, la)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0, la)))) &&
				(xaAirVOpArg1(nth(0, la)) >= 0) &&
				(xaAirVOpArg2(nth(2, tas)) == nil) &&
				alTruthy(func() any {
					mc := xaAirR1MatchC2(alVecRef(blocks, b2id), xaAirVOpArg1(nth(0, la)), ln, xaAirVOpArg1(nth(2, tas)))
					return alAnd(
						(!(mc == nil)),
						func() any {
							return alAnd(
								(!(alTruthy(xaAirSbbBrefUsesAnyP(
									xaAirVOpArg2(nth(2, mc)),
									alPut(alPut(map[any]any{}, c1nm, true), nth(1, mc), true),
								)))),
								func() any {
									return xaAirSbbNoEscapeP(
										blocks,
										0,
										nb,
										alPut(alPut(map[any]any{}, b, true), b2id, true),
										alPut(alPut(map[any]any{}, c1nm, true), nth(1, mc), true),
									)
								},
							)
						},
					)
				}())) {
				mc := xaAirR1MatchC2(alVecRef(blocks, b2id), xaAirVOpArg1(nth(0, la)), ln, xaAirVOpArg1(nth(2, tas)))
				nlast := xaAirMkInst(
					ld,
					"l.ult",
					[]any{[]any{alSym("imm-i"), nth(0, mc)}, nth(1, la)},
					xaAirInstFacts(last),
					xaAirInstSrc(last),
					xaAirInstAttrs(last),
				)
				ninsts := xaAirListToVec(reverse(alCons(nlast, xaAirOptGvnPrefix(insts, 0, alWrap((n - 1)), nil))))
				ntm := xaAirMkTerm(
					"br",
					[]any{nth(0, tas), nth(2, mc), nth(2, tas)},
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
				nblk := xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), ninsts, ntm, xaAirBlkAttrs(blk))
				return xaAirR1BceScan(
					blocks,
					alWrap((b + 1)),
					nb,
					blkidx,
					idom,
					predCnt,
					lenM,
					defM,
					vt,
					taken,
					limM,
					insM,
					preM,
					alPut(skipM, b2id, true),
					alPut(edits, b, nblk),
					extra,
					true,
				)
			} else if (alTruthy(b2Ok) &&
				alEq(xaAirVOpTag(nth(0, la)), alSym("var")) &&
				alHas(lenM, ln) &&
				(!(alTruthy(xaAirSbbBrefUsesAnyP(xaAirVOpArg2(nth(2, tas)), alPut(map[any]any{}, c1nm, true))))) &&
				alTruthy(func() any {
					x := xaAirVOpArg1(nth(0, la))
					ak := xaAirR1AddkOf(x, defM)
					mb := xaAirR1MatchBw2(alVecRef(blocks, b2id), x, ln, alHead(ak), alTail(ak))
					if (mb == nil) {
						return nil
					} else {
						b3id := alGet(blkidx, nth(3, mb))
						v2nm := nth(1, mb)
						c2nm := nth(2, mb)
						f2r := nth(4, mb)
						f2Clean := (!(alTruthy(xaAirSbbBrefUsesAnyP(
							xaAirVOpArg2(f2r),
							alPut(alPut(alPut(map[any]any{}, v2nm, true), c2nm, true), c1nm, true),
						))))
						v2Dead := xaAirSbbNoEscapeP(
							blocks,
							0,
							nb,
							alPut(map[any]any{}, b2id, true),
							alPut(map[any]any{}, v2nm, true),
						)
						b3Ok := alAnd(
							(!(b3id == nil)),
							func() any {
								return alAnd(
									(!(b3id == b)),
									func() any {
										return alAnd(
											(!(b3id == b2id)),
											func() any {
												return alAnd(
													alEqual(alGet(predCnt, b3id), 1),
													func() any {
														return alAnd(
															(xaAirBlkParams(alVecRef(blocks, b3id)) == nil),
															func() any {
																return alAnd(
																	(!(alHas(preM, b3id))),
																	func() any {
																		return alAnd(
																			(!(alHas(skipM, b3id))),
																			func() any {
																				return alAnd(
																					(!(alTruthy(xaAirR1BlkPinnedUsesP(blocks, b3id, v2nm)))),
																					func() any {
																						return xaAirSbbNoEscapeP(
																							blocks,
																							0,
																							nb,
																							alPut(xaAirR1DomSet(blocks, 0, nb, b3id, idom, map[any]any{}), b2id, true),
																							alPut(map[any]any{}, v2nm, true),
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
						return alAnd(
							f2Clean,
							func() any {
								return alAnd(
									alOr(v2Dead, func() any { return b3Ok }),
									func() any {
										return xaAirSbbNoEscapeP(
											blocks,
											0,
											nb,
											alPut(alPut(map[any]any{}, b, true), b2id, true),
											alPut(alPut(map[any]any{}, c1nm, true), c2nm, true),
										)
									},
								)
							},
						)
					}
				}())) {
				x := xaAirVOpArg1(nth(0, la))
				ak := xaAirR1AddkOf(x, defM)
				mb := xaAirR1MatchBw2(alVecRef(blocks, b2id), x, ln, alHead(ak), alTail(ak))
				k := nth(0, mb)
				v2nm := nth(1, mb)
				b3nm := nth(3, mb)
				b3id := alGet(blkidx, b3nm)
				f2ref := nth(4, mb)
				i0 := nth(5, mb)
				v2Dead := xaAirSbbNoEscapeP(
					blocks,
					0,
					nb,
					alPut(map[any]any{}, b2id, true),
					alPut(map[any]any{}, v2nm, true),
				)
				lkey := alCat(ln, ":", alStr(k))
				hit := alGet(limM, lkey)
				lmNm := func() any { if (!(hit == nil)) { return hit }; return xaAirOptLoopFreshBlk(alCat("_r1l_", ln, "_"), "", k, vt, taken) }()
				geNm := func() any { if (!(hit == nil)) { return nil }; return xaAirOptLoopFreshBlk(alCat("_r1g_", ln, "_"), "", k, vt, alPut(taken, lmNm, true)) }()
				dmNm := func() any {
					if (!(hit == nil)) {
						return nil
					} else {
						return xaAirOptLoopFreshBlk(
							alCat("_r1d_", ln, "_"),
							"",
							k,
							vt,
							alPut(alPut(taken, lmNm, true), geNm, true),
						)
					}
				}()
				tk0 := func() any { if (!(hit == nil)) { return taken }; return alPut(alPut(alPut(taken, lmNm, true), geNm, true), dmNm, true) }()
				cfNm := xaAirOptLoopFreshBlk(alCat("_r1f_", alStr(b), "_"), "", k, vt, tk0)
				csNm := xaAirOptLoopFreshBlk(alCat("_r1s_", alStr(b), "_"), "", k, vt, alPut(tk0, cfNm, true))
				bsNm := xaAirOptLoopFreshBlk(
					alCat("r1bw_sl_", alStr(b), "_"),
					"",
					k,
					blkidx,
					alPut(alPut(tk0, cfNm, true), csNm, true),
				)
				tk1 := alPut(alPut(alPut(tk0, cfNm, true), csNm, true), bsNm, true)
				ex := func() any {
					if (!(hit == nil)) {
						return nil
					} else {
						return []any{
							xaAirMkInst(
								[]any{[]any{geNm, "b1"}},
								"l.uge",
								[]any{[]any{alSym("var"), ln}, []any{alSym("imm-i"), k}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{dmNm, "i64"}},
								"l.sub",
								[]any{[]any{alSym("var"), ln}, []any{alSym("imm-i"), k}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{lmNm, "i64"}},
								"l.select",
								[]any{[]any{alSym("var"), geNm}, []any{alSym("var"), dmNm}, []any{alSym("imm-i"), 0}},
								nil,
								nil,
								nil,
							),
						}
					}
				}()
				db := alGet(lenM, ln)
				insM1 := func() any { if (ex == nil) { return insM }; return alPut(insM, db, alCons(alCons(ln, ex), alGet(insM, db))) }()
				nlast := xaAirMkInst(
					[]any{[]any{cfNm, "b1"}},
					"l.ult",
					[]any{[]any{alSym("var"), x}, []any{alSym("var"), lmNm}},
					xaAirInstFacts(last),
					xaAirInstSrc(last),
					xaAirInstAttrs(last),
				)
				ninsts := xaAirListToVec(reverse(alCons(nlast, xaAirOptGvnPrefix(insts, 0, alWrap((n - 1)), nil))))
				ntm := xaAirMkTerm(
					"br",
					[]any{
						[]any{alSym("var"), cfNm},
						[]any{alSym("blk-ref"), b3nm, nil},
						[]any{alSym("blk-ref"), bsNm, nil},
					},
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
				nblk := xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), ninsts, ntm, xaAirBlkAttrs(blk))
				sins := xaAirMkInst(
					[]any{[]any{csNm, "b1"}},
					"l.ult",
					[]any{[]any{alSym("var"), x}, []any{alSym("var"), ln}},
					nil,
					nil,
					nil,
				)
				stm := xaAirMkTerm(
					"br",
					[]any{[]any{alSym("var"), csNm}, f2ref, nth(2, tas)},
					xaAirTermSrc(tm),
					xaAirTermAttrs(tm),
				)
				sblk := xaAirMkBlk(-1, bsNm, nil, xaAirListToVec([]any{sins}), stm, []any{"cold"})
				preM1 := func() any { if alTruthy(v2Dead) { return preM }; return alPut(preM, b3id, []any{i0}) }()
				return xaAirR1BceScan(
					blocks,
					alWrap((b + 1)),
					nb,
					blkidx,
					idom,
					predCnt,
					lenM,
					defM,
					vt,
					tk1,
					func() any { if (hit == nil) { return alPut(limM, lkey, lmNm) }; return limM }(),
					insM1,
					preM1,
					alPut(skipM, b2id, true),
					alPut(edits, b, nblk),
					alCons(sblk, extra),
					true,
				)
			} else {
				return xaAirR1BceScan(
					blocks,
					alWrap((b + 1)),
					nb,
					blkidx,
					idom,
					predCnt,
					lenM,
					defM,
					vt,
					taken,
					limM,
					insM,
					preM,
					skipM,
					edits,
					extra,
					chg,
				)
			}
		}
	}
}

// local
func xaAirR1BceMerge(blocks []any, b int64, nb int64, edits any, insM any, preM any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		b0 := func() any { if alHas(edits, b) { return alGet(edits, b) }; return alVecRef(blocks, b) }()
		ps := alGet(insM, b)
		pr := alGet(preM, b)
		i0 := func() any { if (ps == nil) { return xaAirBlkInsts(b0) }; return xaAirBpApplyIns(xaAirBlkInsts(b0), ps) }()
		i1 := func() any { if (pr == nil) { return i0 }; return xaAirR1PrependVec(pr, i0, 0, alLen(i0), reverse(pr)) }()
		b1 := func() any {
			if ((ps == nil) && (pr == nil)) {
				return b0
			} else {
				return xaAirMkBlk(
					xaAirBlkId(b0),
					xaAirBlkName(b0),
					xaAirBlkParams(b0),
					i1,
					xaAirBlkTerm(b0),
					xaAirBlkAttrs(b0),
				)
			}
		}()
		return xaAirR1BceMerge(blocks, alWrap((b + 1)), nb, edits, insM, preM, alCons(b1, acc))
	}
}

// Public entry R1-C: Consecutive const-ult + different-fallback `(x <u len) && (x+d <u len)` BCE window merge.
func xaAirOptR1BceWinFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		if (nb < 3) {
			return fn
		} else {
			blkidx := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			idom := nth(2, xaAirOptBlksPri(blocks, blkidx))
			lenM := xaAirBpObjlenDefBlk(blocks, 0, nb, vt, map[any]any{})
			sc := xaAirR1ScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{})
			predCnt := xaAirOptLDpPredCounts(blocks, 0, nb, blkidx, map[any]any{})
			r := xaAirR1BceScan(
				blocks,
				0,
				nb,
				blkidx,
				idom,
				predCnt,
				lenM,
				nth(0, sc),
				vt,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
				nil,
				nil,
			)
			if (!(alTruthy(nth(4, r)))) {
				return fn
			} else {
				mblks := xaAirR1BceMerge(blocks, 0, nb, nth(0, r), nth(1, r), nth(2, r), nil)
				ex := reverse(nth(3, r))
				fblks := func() any { if (ex == nil) { return mblks }; return xaAirOptLAppendBlks(mblks, 0, nb, ex, nil) }()
				return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, fblks))
			}
		}
	}
}

// Verify a single-function AIR text passes `xa-air-verify-mod` both before and after the selected pass (`'cs` or `'u2`).
// local
func xaAirR1StPassOkP(src any, modName any, kind any) any {
	p := xaAirParseStr(src)
	m0 := func() any { if alTruthy(xaAirErrP(p)) { return nil }; return alTail(p) }()
	v0 := func() any { if (m0 == nil) { return nil }; return xaAirVerifyMod(m0) }()
	f0 := func() any { if (m0 == nil) { return nil }; return alHead(xaAirModFuncs(m0)) }()
	f1 := func() any {
		if (f0 == nil) {
			return nil
		} else if alEq(kind, alSym("cs")) {
			return xaAirOptLColdSinkFn(f0)
		} else {
			return alHead(xaAirOptUiv2FnEx(f0))
		}
	}()
	v1 := func() any { if (f1 == nil) { return nil }; return xaAirVerifyMod(xaAirMkMod(modName, nil, []any{f1}, nil)) }()
	return ((!(v0 == nil)) && (!(alHead(v0) == nil)) && (!(v1 == nil)) && (!(alHead(v1) == nil)))
}

// Check `xa-air-opt-l-cold-sink-fn` preserves leading `h.refine` prefixes and skips defs consumed by pinned ops.
func xaAirR1StCsPinOkP() any {
	s1 := alCat("(air-module r2_cs_pin1\n", "  (func f_cs1 ((v val) (n i64) (c0 b1)) -> (i64)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val) (n i64) (c0 b1)) (jump (hdr (i 0))))\n", "    (block hdr ((i i64)) (attrs loop-header)\n", "      (= (k i64) (l.add i (i 12345))) (= (cc b1) (l.lt i n)) (br cc body ex_chk))\n", "    (block body () (= (i1 i64) (l.add i (i 1))) (jump (hdr i1)))\n", "    (block ex_chk () (br c0 ex_ref ex_alt))\n", "    (block ex_ref () (= (vr val) (h.refine v (fact (kind vec))))\n", "      (= (ln i64) (l.load (type i64) vr (i 3))) (= (r i64) (l.add k ln)) (ret r))\n", "    (block ex_alt () (ret (i 0)))))\n")
	s2 := alCat("(air-module r2_cs_pin2\n", "  (func f_cs2 ((n i64) (c0 b1)) -> (i64)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((n i64) (c0 b1)) (jump (hdr (i 0))))\n", "    (block hdr ((i i64)) (attrs loop-header)\n", "      (= (k i64) (l.shl i (i 3))) (= (kv val) (l.fix.word k) (attr tag0 t))\n", "      (= (cc b1) (l.lt i n)) (br cc body ex_chk))\n", "    (block body () (= (i1 i64) (l.add i (i 1))) (jump (hdr i1)))\n", "    (block ex_chk () (br c0 ex_ref ex_alt))\n", "    (block ex_ref () (= (kr val) (h.refine kv (fact fix)))\n", "      (= (kb i64) (l.val.bits kr)) (ret kb))\n", "    (block ex_alt () (ret (i 0)))))\n")
	return alAnd(
		xaAirR1StPassOkP(s1, "r2_cs_pin1", alSym("cs")),
		func() any {
			return xaAirR1StPassOkP(s2, "r2_cs_pin2", alSym("cs"))
		},
	)
}

// Check `xa-air-opt-uiv2-fn-ex` preserves leading `h.refine` on exits/headers and rejects pinned uses of unboxed params.
func xaAirR1StUiv2PinOkP() any {
	s1 := alCat("(air-module r2_u2_pin1\n", "  (func f_u21 ((v val) (n val (fix)) (c0 b1)) -> (val)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val) (n val (fix)) (c0 b1)) (= (z val) (h.const (i 0)) (facts fix)) (jump (hdr z)))\n", "    (block hdr ((bi val (fix))) (attrs loop-header)\n", "      (= (ib i64) (l.val.bits bi)) (= (nb i64) (l.val.bits n)) (= (cc b1) (l.lt ib nb)) (br cc body ex_chk))\n", "    (block body () (= (i8 i64) (l.add ib (i 8))) (= (ni val) (l.fix.word i8) (attr tag0 t)) (jump (hdr ni)))\n", "    (block ex_chk () (br c0 ex_ref ex_alt))\n", "    (block ex_ref () (= (vr val) (h.refine v (fact (kind vec)))) (= (ln i64) (l.load (type i64) vr (i 3))) (ret bi))\n", "    (block ex_alt () (ret n))))\n")
	s2 := alCat("(air-module r2_u2_pin2\n", "  (func f_u22 ((v val) (n val (fix))) -> (val)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val) (n val (fix))) (= (z val) (h.const (i 0)) (facts fix)) (jump (hdr z)))\n", "    (block hdr ((bi val (fix))) (attrs loop-header)\n", "      (= (vr val) (h.refine v (fact (kind vec))))\n", "      (= (ib i64) (l.val.bits bi)) (= (nb i64) (l.val.bits n)) (= (cc b1) (l.lt ib nb)) (br cc body done))\n", "    (block body () (= (i8 i64) (l.add ib (i 8))) (= (ni val) (l.fix.word i8) (attr tag0 t)) (jump (hdr ni)))\n", "    (block done () (ret n))))\n")
	s3 := alCat("(air-module r2_u2_pin3\n", "  (func f_u23 ((n val (fix)) (c0 b1)) -> (val)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((n val (fix)) (c0 b1)) (= (z val) (h.const (i 0)) (facts fix)) (jump (hdr z)))\n", "    (block hdr ((bi val (fix))) (attrs loop-header)\n", "      (= (ib i64) (l.val.bits bi)) (= (nb i64) (l.val.bits n)) (= (cc b1) (l.lt ib nb)) (br cc body ex_chk))\n", "    (block body () (= (i8 i64) (l.add ib (i 8))) (= (ni val) (l.fix.word i8) (attr tag0 t)) (jump (hdr ni)))\n", "    (block ex_chk () (br c0 ex_ref ex_alt))\n", "    (block ex_ref () (= (br1 val) (h.refine bi (fact fix))) (ret br1))\n", "    (block ex_alt () (ret n))))\n")
	return alAnd(
		xaAirR1StPassOkP(s1, "r2_u2_pin1", alSym("u2")),
		func() any {
			return alAnd(
				xaAirR1StPassOkP(s2, "r2_u2_pin2", alSym("u2")),
				func() any {
					return xaAirR1StPassOkP(s3, "r2_u2_pin3", alSym("u2"))
				},
			)
		},
	)
}

// Check `xa-air-pwf-chain-inst-p` rejects pinned `h.refine` ops from straight-line PWF store-chain cloning.
func xaAirR1StPwfPinOkP() any {
	refIns := xaAirMkInst(
		[]any{[]any{"r", "val"}},
		"h.refine",
		[]any{[]any{alSym("var"), "v"}, []any{alSym("imm-fact"), "fix"}},
		nil,
		nil,
		nil,
	)
	return (!alTruthy(xaAirPwfChainInstP(refIns)))
}

