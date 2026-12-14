// [Alien pure view (go) | 158 fns, 0 structs | 0 effectful]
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
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }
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

// Checks whether a variable name appears in a binder symbol list (`mv-let`/`lambda`) so shadowing stops search.
func xaEuvSymInListP(syms any, vname any) any {
	if (syms == nil) {
		return nil
	} else if alEqual(alStr(alHead(syms)), vname) {
		return true
	} else {
		return xaEuvSymInListP(alTail(syms), vname)
	}
}

// Checks whether a `let` binding list shadows `vname` in its body.
func xaEuvBndsHasP(bnds any, vname any) any {
	if (bnds == nil) {
		return nil
	} else {
		b := alHead(bnds)
		if (pairp(b) && alEqual(alStr(xaMacBndVar(b)), vname)) {
			return true
		} else {
			return xaEuvBndsHasP(alTail(bnds), vname)
		}
	}
}

// Queues `let*` initializer RHSs and body onto the variable-use stack, stopping once a binding shadows `vname`.
func xaEuvPushLetstar(bnds any, body any, stk any, vname any) any {
	if (bnds == nil) {
		return xaRevPrepend(body, stk)
	} else {
		b := alHead(bnds)
		s1 := alCons(nth(1, b), stk)
		if (pairp(b) && alEqual(alStr(xaMacBndVar(b)), vname)) {
			return s1
		} else {
			return xaEuvPushLetstar(alTail(bnds), body, s1, vname)
		}
	}
}

// Lexical-scope-aware explicit-stack scan testing whether `vname` occurs free in any queued expression.
func xaEuvLoop(stk any, vname any) any {
	if (stk == nil) {
		return nil
	} else {
		expr := alHead(stk)
		rem := alTail(stk)
		if symbolp(expr) {
			if alEqual(alStr(expr), vname) {
				return true
			} else {
				return xaEuvLoop(rem, vname)
			}
		} else if (pairp(expr) == nil) {
			return xaEuvLoop(rem, vname)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaEuvLoop(xaRevPrepend(expr, rem), vname)
			} else {
				hn := alStr(hd)
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaEuvLoop(rem, vname)
				} else if alEqual(hn, "let") {
					bnds := alHead(args)
					s1 := xaPushMcRhss(bnds, rem)
					if alTruthy(xaEuvBndsHasP(bnds, vname)) {
						return xaEuvLoop(s1, vname)
					} else {
						return xaEuvLoop(xaRevPrepend(alTail(args), s1), vname)
					}
				} else if alEqual(hn, "let*") {
					return xaEuvLoop(xaEuvPushLetstar(alHead(args), alTail(args), rem, vname), vname)
				} else if alEqual(hn, "mv-let") {
					s1 := alCons(nth(1, args), rem)
					if alTruthy(xaEuvSymInListP(alHead(args), vname)) {
						return xaEuvLoop(s1, vname)
					} else {
						return xaEuvLoop(xaRevPrepend(alTail(alTail(args)), s1), vname)
					}
				} else if alEqual(hn, "lambda") {
					if alTruthy(xaEuvSymInListP(alHead(args), vname)) {
						return xaEuvLoop(rem, vname)
					} else {
						return xaEuvLoop(xaRevPrepend(alTail(args), rem), vname)
					}
				} else if alEqual(hn, "case") {
					return xaEuvLoop(alCons(alHead(args), xaRefScanPushCase(alTail(args), rem)), vname)
				} else if alEqual(hn, "cond") {
					return xaEuvLoop(xaLeafCondPush(args, rem), vname)
				} else if alEqual(hn, "__xa_setq") {
					if alEqual(alStr(alHead(args)), vname) {
						return true
					} else {
						return xaEuvLoop(alCons(nth(1, args), rem), vname)
					}
				} else if alEqual(hn, "__xa_uniq") {
					return xaEuvLoop(
						func() any { if pairp(alTail(args)) { return alCons(nth(1, args), rem) }; return rem }(),
						vname,
					)
				} else if (alEqual(hn, "if") ||
					alEqual(hn, "and") ||
					alEqual(hn, "or") ||
					alEqual(hn, "progn") ||
					alEqual(hn, "__xa_while") ||
					alEqual(hn, "catch-return") ||
					alEqual(hn, "return-val") ||
					alEqual(hn, "values") ||
					alEqual(hn, "with-arena")) {
					return xaEuvLoop(xaRevPrepend(args, rem), vname)
				} else if alEqual(hn, vname) {
					return true
				} else {
					return xaEuvLoop(xaRevPrepend(args, rem), vname)
				}
			}
		}
	}
}

// Entry point testing whether `vname` is referenced free anywhere in an expression list (respecting shadowing).
func xaExprsUseVarP(exprs any, vname any) any {
	return xaEuvLoop(exprs, vname)
}

// Queues `let*` initializers with incrementally extended shadowing sets during parameter-use counting.
func xaO2OrdPushLetstar(bnds any, shad any, stk any) any {
	if (bnds == nil) {
		return alCons(shad, stk)
	} else {
		b := alHead(bnds)
		s1 := alCons(alCons(nth(1, b), shad), stk)
		nshad := func() any { if pairp(b) { return xaAvlPut(alStr(xaMacBndVar(b)), true, shad) }; return shad }()
		return xaO2OrdPushLetstar(alTail(bnds), nshad, s1)
	}
}

// Extracts the ordered list of initializer RHS expressions from a `let` binding list.
func xaO2CollectRhss(bnds any, acc any) any {
	if (bnds == nil) {
		return reverse(acc)
	} else {
		return xaO2CollectRhss(alTail(bnds), alCons(nth(1, alHead(bnds)), acc))
	}
}

// Control-flow and dynamic-call heads (`lambda`, `__xa_setq`, `__xa_while`, `with-arena`, `catch-return`,
// `funcall`) barred from `-O2` inlining.
func xaO2InlineBannedHeadP(hname any) any {
	if (alEqual(hname, "lambda") ||
		alEqual(hname, "__xa_setq") ||
		alEqual(hname, "__xa_while") ||
		alEqual(hname, "with-arena")) {
		return true
	} else {
		return (alEqual(hname, "catch-return") || alEqual(hname, "return-val") || alEqual(hname, "funcall"))
	}
}

// Bounded explicit-stack analyzer counting AST nodes (<=95), self-calls, and user calls for `-O2` inline heuristics.
func xaO2InlineAstLoop(stk any, fname any, funs any, nodes any, selfcnt any, ucnt any) any {
	if (nodes > 95) {
		return nil
	} else if (stk == nil) {
		return []any{nodes, selfcnt, ucnt}
	} else {
		expr := alHead(stk)
		rem := alTail(stk)
		nn := (nodes + 1)
		if (nn > 95) {
			return nil
		} else if symbolp(expr) {
			if (alTruthy(fname) && alEqual(alStr(expr), fname)) {
				return nil
			} else {
				return xaO2InlineAstLoop(rem, fname, funs, nn, selfcnt, ucnt)
			}
		} else if (pairp(expr) == nil) {
			return xaO2InlineAstLoop(rem, fname, funs, nn, selfcnt, ucnt)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaO2InlineAstLoop(xaRevPrepend(expr, rem), fname, funs, nn, selfcnt, ucnt)
			} else {
				hname := alStr(hd)
				if (alTruthy(fname) && alEqual(hname, fname)) {
					return xaO2InlineAstLoop(xaRevPrepend(args, rem), fname, funs, nn, (selfcnt + 1), ucnt)
				} else if alEqual(hname, "__xa_vec_lit") {
					return nil
				} else if alEqual(hname, "quote") {
					if alTruthy(xaInlineCompoundQuoteP(args)) {
						return nil
					} else {
						return xaO2InlineAstLoop(rem, fname, funs, nn, selfcnt, ucnt)
					}
				} else if alTruthy(xaO2InlineBannedHeadP(hname)) {
					return nil
				} else if ((alEqual(hname, "let") || alEqual(hname, "let*")) &&
					(xaO2InlineShadowIdx(alHead(args), fname, 0) >= 0)) {
					return xaO2InlineAstShadow(alEqual(hname, "let*"), args, rem, fname, funs, nn, selfcnt, ucnt)
				} else if (alEqual(hname, "let") || alEqual(hname, "let*")) {
					s1 := xaPushMcRhss(alHead(args), rem)
					return xaO2InlineAstLoop(xaRevPrepend(alTail(args), s1), fname, funs, nn, selfcnt, ucnt)
				} else if alEqual(hname, "case") {
					return xaO2InlineAstLoop(
						alCons(alHead(args), xaRefScanPushCase(alTail(args), rem)),
						fname,
						funs,
						nn,
						selfcnt,
						ucnt,
					)
				} else if alEqual(hname, "mv-let") {
					return xaO2InlineAstLoop(xaRevPrepend(alTail(args), rem), fname, funs, nn, selfcnt, ucnt)
				} else if alEqual(hname, "cond") {
					return xaO2InlineAstLoop(xaLeafCondPush(args, rem), fname, funs, nn, selfcnt, ucnt)
				} else {
					nuc := func() any { if (xaSbGet(hname, funs) == nil) { return ucnt }; return (ucnt + 1) }()
					return xaO2InlineAstLoop(xaRevPrepend(args, rem), fname, funs, nn, selfcnt, nuc)
				}
			}
		}
	}
}

// Index of the first `let`/`let*` binding of `bnds` from `i` whose variable is `fname`, or -1: a local that lexically
// shadows the inlinee's own name, so references to it in its scope are neither self-calls nor self-references.
func xaO2InlineShadowIdx(bnds any, fname any, i int64) any {
	if (!pairp(bnds)) {
		return -1
	} else if (alTruthy(fname) &&
		pairp(alHead(bnds)) &&
		symbolp(xaMacBndVar(alHead(bnds))) &&
		alEqual(alStr(xaMacBndVar(alHead(bnds))), fname)) {
		return i
	} else {
		return xaO2InlineShadowIdx(alTail(bnds), fname, alWrap((i + 1)))
	}
}

// xa-o2-inline-ast-loop step for a `let` (`seq` nil) or `let*` binding `fname` at xa-o2-inline-shadow-idx `k`: the
// initializers outside the shadow's scope (all of a `let`'s, a `let*`'s up to its shadowing binding) are scanned
// against `fname` with the rest of the stack, while the body and the later `let*` initializers are scanned first
// with a nil name (matching no symbol, not even `||`), keeping the node, self-call and user-call budgets exact.
func xaO2InlineAstShadow(seq any, args any, rem any, fname any, funs any, nn any, selfcnt any, ucnt any) any {
	bnds := alHead(args)
	sp := func() any { if alTruthy(seq) { return xaBeA64ParTakeDrop(bnds, alWrap((xaO2InlineShadowIdx(bnds, fname, 0) + 1)), nil) }; return alCons(bnds, nil) }()
	r := xaO2InlineAstLoop(xaPushMcRhss(alTail(sp), alTail(args)), nil, funs, nn, selfcnt, ucnt)
	if (r == nil) {
		return nil
	} else {
		return xaO2InlineAstLoop(xaPushMcRhss(alHead(sp), rem), fname, funs, nth(0, r), nth(1, r), nth(2, r))
	}
}

// Increments a function's external (non-self) call-site count in the `-O2` inline cost table.
func xaO2CcInc(nm any, cnts any) any {
	hit := xaSbGetVal(nm, cnts)
	return xaSbPut(nm, func() any { if (hit == nil) { return 1 }; return (hit + 1) }(), cnts)
}

// Reads a function's tallied external call-site count (defaulting to 0).
func xaO2CcGet(nm any, cnts any) any {
	hit := xaSbGetVal(nm, cnts)
	if (hit == nil) {
		return 0
	} else {
		return hit
	}
}

// Explicit-stack call-site counter tallying non-self direct calls to every user function for `-O2` inline budgeting.
func xaO2CcScan(stk any, curfn any, funs any, cnts any) any {
	if (stk == nil) {
		return cnts
	} else {
		expr := alHead(stk)
		rem := alTail(stk)
		if (pairp(expr) == nil) {
			return xaO2CcScan(rem, curfn, funs, cnts)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaO2CcScan(xaRevPrepend(expr, rem), curfn, funs, cnts)
			} else {
				hn := alStr(hd)
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaO2CcScan(rem, curfn, funs, cnts)
				} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
					s1 := xaPushMcRhss(alHead(args), rem)
					return xaO2CcScan(xaRevPrepend(alTail(args), s1), curfn, funs, cnts)
				} else if alEqual(hn, "case") {
					return xaO2CcScan(alCons(alHead(args), xaRefScanPushCase(alTail(args), rem)), curfn, funs, cnts)
				} else if alEqual(hn, "mv-let") {
					return xaO2CcScan(xaRevPrepend(alTail(args), rem), curfn, funs, cnts)
				} else if alEqual(hn, "cond") {
					return xaO2CcScan(xaLeafCondPush(args, rem), curfn, funs, cnts)
				} else if alEqual(hn, "lambda") {
					return xaO2CcScan(xaRevPrepend(alTail(args), rem), curfn, funs, cnts)
				} else {
					ncnts := func() any { if ((!(alEqual(hn, curfn))) && alTruthy(xaSbHasP(hn, funs))) { return xaO2CcInc(hn, cnts) }; return cnts }()
					return xaO2CcScan(xaRevPrepend(args, rem), curfn, funs, ncnts)
				}
			}
		}
	}
}

// Aggregates external call-site counts across all functions in the module.
func xaO2CcDefuns(names any, funs any, cnts any) any {
	if (names == nil) {
		return cnts
	} else {
		fn := alHead(names)
		frec := xaSbGetVal(fn, funs)
		ncnts := xaO2CcScan(nth(3, frec), fn, funs, cnts)
		return xaO2CcDefuns(alTail(names), funs, ncnts)
	}
}

// Predicate checking whether an AST node is a symbol matching `vname`.
func xaO2IsVarP(expr any, vname any) any {
	return (symbolp(expr) && alEqual(alStr(expr), vname))
}

// Recognizes a 3-argument `(slice s i j)` call and returns its argument list for slice deforestation analysis.
func xaO2SliceCallP(expr any) any {
	if (pairp(expr) == nil) {
		return nil
	} else {
		hd := alHead(expr)
		if (symbolp(hd) && alEqual(alStr(hd), "slice") && alEqual(xaListLen(alTail(expr)), 3)) {
			return alTail(expr)
		} else {
			return nil
		}
	}
}

// Verifies a slice operand is a number or an unmutated, non-global lexical variable safe to sink across code.
func xaO2SimpleImmP(x any, slname any, mset any, globs any, lex any) any {
	if numberp(x) {
		return true
	} else if symbolp(x) {
		nm := alStr(x)
		if (alEqual(nm, slname) || alEqual(nm, "t") || alEqual(nm, "nil")) {
			return nil
		} else {
			return (((xaSbHasP(nm, lex) == nil) == nil) &&
				(xaSbHasP(nm, mset) == nil) &&
				(xaSbHasP(stringDowncase(nm), globs) == nil))
		}
	} else {
		return nil
	}
}

// Extracts the string name of a symbol operand (or nil for numeric immediates) for shadowing checks.
func xaO2ImmName(x any) any {
	if symbolp(x) {
		return alStr(x)
	} else {
		return nil
	}
}

// Tests whether any of the slice's base string or index variables `(sn in jn)` has been shadowed in `shad`.
func xaO2AnyShadP(shad any, sn any, in any, jn any) any {
	if (alTruthy(sn) && (!(xaSbHasP(sn, shad) == nil))) {
		return true
	} else if (alTruthy(in) && (!(xaSbHasP(in, shad) == nil))) {
		return true
	} else {
		return alAnd(jn, func() any { return (!(xaSbHasP(jn, shad) == nil)) })
	}
}

// Adds one newly bound variable name to both the immediate-shadow and op-shadow sets of slice escape analysis.
func xaO2ScAddOne(nm any, shads any) any {
	return alCons(xaAvlPut(nm, true, alHead(shads)), xaAvlPut(nm, true, alTail(shads)))
}

// Adds a list of bound variable symbols to both shadow sets of slice escape analysis.
func xaO2ScAddList(syms any, shads any) any {
	return alCons(xaSymSetAddList(syms, alHead(shads)), xaSymSetAddList(syms, alTail(shads)))
}

// Verifies all elements of a binder list are bare symbols before slice escape traversal.
func xaO2ScAllSymsP(xs any) any {
	if (xs == nil) {
		return true
	} else if symbolp(alHead(xs)) {
		return xaO2ScAllSymsP(alTail(xs))
	} else {
		return nil
	}
}

// Verifies every `let` binding pair is well-formed with a symbol binder during slice escape analysis.
func xaO2ScLetBndsOkP(bnds any) any {
	if (bnds == nil) {
		return true
	} else {
		b := alHead(bnds)
		if (pairp(b) && pairp(alTail(b)) && symbolp(xaMacBndVar(b))) {
			return xaO2ScLetBndsOkP(alTail(bnds))
		} else {
			return nil
		}
	}
}

// Sequentially combines two `(escape-count . must-check-mode)` results, rejecting if escaping uses exceed 1.
func xaO2ScSeqComb(r1 any, r2 any) any {
	if ((r1 == nil) || (r2 == nil)) {
		return nil
	} else {
		cnt := (alHead(r1) + alHead(r2))
		if (cnt > 1) {
			return nil
		} else {
			m1 := alTail(r1)
			return alCons(cnt, func() any {
				if alEqual(m1, 2) {
					return 2
				} else if alEqual(m1, 1) {
					return alTail(r2)
				} else {
					return 0
				}
			}())
		}
	}
}

// Branch-joins two slice escape results taking max escape count and min must-check guarantee (`0`=may-skip,
// `1`=not-checked, `2`=must-check).
func xaO2ScBrComb(r1 any, r2 any) any {
	if ((r1 == nil) || (r2 == nil)) {
		return nil
	} else {
		c1 := alHead(r1)
		c2 := alHead(r2)
		m1 := alTail(r1)
		m2 := alTail(r2)
		return alCons(func() any { if (c1 > c2) { return c1 }; return c2 }(), func() any { if (m1 < m2) { return m1 }; return m2 }())
	}
}

// Evaluates a sequence of subexpressions in slice escape analysis, downgrading must-check mode on non-trap-free calls.
func xaO2ScSeq(xs any, acc any, shads any, inLam any, isCall any, isTf any, kstk any, slname any, sn any, in any, jn any) any {
	if (xs == nil) {
		res := func() any {
			if alTruthy(isCall) {
				return alCons(alHead(acc), func() any {
					if alEqual(alTail(acc), 2) {
						return 2
					} else if (alEqual(alTail(acc), 1) && alTruthy(isTf)) {
						return 1
					} else {
						return 0
					}
				}())
			} else {
				return acc
			}
		}()
		return xaO2ScCont(res, kstk, slname, sn, in, jn)
	} else {
		return xaO2ScEval(
			alHead(xs),
			shads,
			inLam,
			alCons([]any{0, acc, alTail(xs), shads, inLam, isCall, isTf}, kstk),
			slname,
			sn,
			in,
			jn,
		)
	}
}

// Slice escape analysis dispatcher for `cond`, tracking default-clause presence to preserve must-check soundness.
func xaO2ScCond(cls any, shads any, inLam any, kstk any, slname any, sn any, in any, jn any) any {
	if (cls == nil) {
		return xaO2ScCont(alCons(0, 1), kstk, slname, sn, in, jn)
	} else {
		cl0 := alHead(cls)
		if (pairp(cl0) == nil) {
			return nil
		} else {
			isdef := alAnd(
				(alTail(cls) == nil),
				func() any {
					return xaCondIsDefaultP(alHead(cl0), xaAvlGet("t", alTail(shads)))
				},
			)
			return xaO2ScEval(
				alHead(cl0),
				shads,
				inLam,
				alCons([]any{7, alTail(cl0), alTail(cls), isdef, shads, inLam}, kstk),
				slname,
				sn,
				in,
				jn,
			)
		}
	}
}

// Joins slice escape results across `case` arms, combining with `(0 . 1)` when no default arm guarantees coverage.
func xaO2ScCaseCls(cls any, acc any, hasdef any, shads any, inLam any, kstk any, slname any, sn any, in any, jn any) any {
	if (cls == nil) {
		res := func() any {
			if (acc == nil) {
				return alCons(0, 1)
			} else if alTruthy(hasdef) {
				return acc
			} else {
				return xaO2ScBrComb(acc, alCons(0, 1))
			}
		}()
		return xaO2ScCont(res, kstk, slname, sn, in, jn)
	} else {
		cl0 := alHead(cls)
		if ((pairp(cl0) == nil) || (pairp(alTail(cl0)) == nil)) {
			return nil
		} else {
			nd := alOr(hasdef, func() any { return xaCaseIsDefHeadP(alHead(cl0)) })
			return xaO2ScSeq(
				alTail(cl0),
				alCons(0, 1),
				shads,
				inLam,
				nil,
				nil,
				alCons([]any{10, acc, alTail(cls), nd, shads, inLam}, kstk),
				slname,
				sn,
				in,
				jn,
			)
		}
	}
}

// Threads sequential binding shadowing and escape counts across `let*` bindings and body during slice analysis.
func xaO2ScLetstar(acc any, bnds any, body any, shads any, inLam any, kstk any, slname any, sn any, in any, jn any) any {
	if (bnds == nil) {
		return xaO2ScSeq(
			body,
			alCons(0, 1),
			shads,
			inLam,
			nil,
			nil,
			alCons([]any{4, acc}, kstk),
			slname,
			sn,
			in,
			jn,
		)
	} else {
		b0 := alHead(bnds)
		if ((pairp(b0) == nil) || (pairp(alTail(b0)) == nil) || (symbolp(xaMacBndVar(b0)) == nil)) {
			return nil
		} else {
			nshads := xaO2ScAddOne(alStr(xaMacBndVar(b0)), shads)
			return xaO2ScEval(
				nth(1, b0),
				shads,
				inLam,
				alCons([]any{11, acc, alTail(bnds), body, nshads, inLam}, kstk),
				slname,
				sn,
				in,
				jn,
			)
		}
	}
}

// Recognizes deforestable slice consumers (`slice-to-symbol`, `slice-to-string`, `sym`, `str`,
// `map-get`/`get` key, `slice-eq`).
func xaO2ScConsumerP(hn any, args any, slname any, immShad any, opShad any) any {
	if ((!(xaO2ShadowedP(hn, opShad) == nil)) || (!(xaSbHasP(slname, immShad) == nil))) {
		return nil
	} else {
		argc := xaListLen(args)
		if (alEqual(argc, 1) &&
			(alEqual(hn, "slice-to-symbol") ||
				alEqual(hn, "slice-to-string") ||
				alEqual(hn, "sym") ||
				alEqual(hn, "str"))) {
			return xaO2IsVarP(alHead(args), slname)
		} else if (alEqual(argc, 2) && (alEqual(hn, "map-get") || alEqual(hn, "get"))) {
			return xaO2IsVarP(nth(1, args), slname)
		} else if (alEqual(argc, 2) && alEqual(hn, "slice-eq")) {
			return alOr(xaO2IsVarP(alHead(args), slname), func() any { return xaO2IsVarP(nth(1, args), slname) })
		} else {
			return nil
		}
	}
}

// Analyzes a deforestable slice consumer, ensuring `sn`/`in`/`jn` are unshadowed and marking guaranteed
// bounds-check (`mode=2`).
func xaO2ScConsumer(hn any, args any, shads any, inLam any, kstk any, slname any, sn any, in any, jn any) any {
	immShad := alHead(shads)
	if (alTruthy(inLam) || alTruthy(xaO2AnyShadP(immShad, sn, in, jn))) {
		return nil
	} else if (alEqual(hn, "slice-to-symbol") ||
		alEqual(hn, "slice-to-string") ||
		alEqual(hn, "sym") ||
		alEqual(hn, "str")) {
		return xaO2ScCont(alCons(0, 2), kstk, slname, sn, in, jn)
	} else if (alEqual(hn, "map-get") || alEqual(hn, "get")) {
		return xaO2ScEval(alHead(args), shads, inLam, alCons([]any{12}, kstk), slname, sn, in, jn)
	} else if alTruthy(xaO2IsVarP(alHead(args), slname)) {
		return xaO2ScEval(nth(1, args), shads, inLam, alCons([]any{12}, kstk), slname, sn, in, jn)
	} else {
		return xaO2ScEval(alHead(args), shads, inLam, alCons([]any{12}, kstk), slname, sn, in, jn)
	}
}

// Explicit-stack slice escape analyzer determining whether a `(slice s i j)` binding can be deforested or
// sunk to <=1 escaping use.
func xaO2ScEval(expr any, shads any, inLam any, kstk any, slname any, sn any, in any, jn any) any {
	immShad := alHead(shads)
	opShad := alTail(shads)
	if symbolp(expr) {
		if (alEqual(alStr(expr), slname) && (xaSbHasP(slname, immShad) == nil)) {
			if (alTruthy(inLam) ||
				alTruthy(xaO2AnyShadP(immShad, sn, in, jn)) ||
				(!(xaO2ShadowedP("slice", opShad) == nil))) {
				return nil
			} else {
				return xaO2ScCont(alCons(1, 2), kstk, slname, sn, in, jn)
			}
		} else {
			return xaO2ScCont(alCons(0, 1), kstk, slname, sn, in, jn)
		}
	} else if (pairp(expr) == nil) {
		return xaO2ScCont(alCons(0, 1), kstk, slname, sn, in, jn)
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (symbolp(hd) == nil) {
			return xaO2ScSeq(expr, alCons(0, 1), shads, inLam, true, nil, kstk, slname, sn, in, jn)
		} else {
			hn := alStr(hd)
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xaO2ScCont(alCons(0, 1), kstk, slname, sn, in, jn)
			} else if (alEqual(hn, slname) && (xaSbHasP(slname, immShad) == nil)) {
				return nil
			} else if alTruthy(xaO2ScConsumerP(hn, args, slname, immShad, opShad)) {
				return xaO2ScConsumer(hn, args, shads, inLam, kstk, slname, sn, in, jn)
			} else {
				return xaO2ScForm(hn, args, shads, inLam, kstk, slname, sn, in, jn)
			}
		}
	}
}

// Special-form dispatcher for `-O2` slice escape analysis across branches, `let*`, `mv-let`, `lambda`, and calls.
func xaO2ScForm(hn any, args any, shads any, inLam any, kstk any, slname any, sn any, in any, jn any) any {
	immShad := alHead(shads)
	opShad := alTail(shads)
	if alEqual(hn, "if") {
		argc := xaListLen(args)
		if alEqual(argc, 2) {
			return xaO2ScEval(
				alHead(args),
				shads,
				inLam,
				alCons([]any{1, nth(1, args), nil, nil, shads, inLam}, kstk),
				slname,
				sn,
				in,
				jn,
			)
		} else if alEqual(argc, 3) {
			return xaO2ScEval(
				alHead(args),
				shads,
				inLam,
				alCons([]any{1, nth(1, args), nth(2, args), true, shads, inLam}, kstk),
				slname,
				sn,
				in,
				jn,
			)
		} else {
			return nil
		}
	} else if alEqual(hn, "progn") {
		return xaO2ScSeq(args, alCons(0, 1), shads, inLam, nil, nil, kstk, slname, sn, in, jn)
	} else if (alEqual(hn, "and") || alEqual(hn, "or")) {
		if (args == nil) {
			return xaO2ScCont(alCons(0, 1), kstk, slname, sn, in, jn)
		} else if (alTail(args) == nil) {
			return xaO2ScEval(alHead(args), shads, inLam, kstk, slname, sn, in, jn)
		} else {
			return xaO2ScEval(
				alHead(args),
				shads,
				inLam,
				alCons([]any{6, alCons(alSym(hn), alTail(args)), shads, inLam}, kstk),
				slname,
				sn,
				in,
				jn,
			)
		}
	} else if alEqual(hn, "cond") {
		return xaO2ScCond(args, shads, inLam, kstk, slname, sn, in, jn)
	} else if alEqual(hn, "case") {
		if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
			return nil
		} else {
			return xaO2ScEval(
				alHead(args),
				shads,
				inLam,
				alCons([]any{9, alTail(args), shads, inLam}, kstk),
				slname,
				sn,
				in,
				jn,
			)
		}
	} else if alEqual(hn, "let") {
		if ((pairp(args) == nil) ||
			(pairp(alTail(args)) == nil) ||
			(xaO2ScLetBndsOkP(alHead(args)) == nil)) {
			return nil
		} else {
			bnds := alHead(args)
			nshads := xaO2ScAddList(xaCapLetNames(bnds, nil), shads)
			return xaO2ScSeq(
				xaO2CollectRhss(bnds, nil),
				alCons(0, 1),
				shads,
				inLam,
				nil,
				nil,
				alCons([]any{5, alTail(args), nshads, inLam}, kstk),
				slname,
				sn,
				in,
				jn,
			)
		}
	} else if alEqual(hn, "let*") {
		if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
			return nil
		} else {
			return xaO2ScLetstar(alCons(0, 1), alHead(args), alTail(args), shads, inLam, kstk, slname, sn, in, jn)
		}
	} else if alEqual(hn, "mv-let") {
		if ((pairp(args) == nil) ||
			(pairp(alTail(args)) == nil) ||
			(pairp(alTail(alTail(args))) == nil) ||
			(xaO2ScAllSymsP(alHead(args)) == nil)) {
			return nil
		} else {
			nshads := xaO2ScAddList(alHead(args), shads)
			return xaO2ScEval(
				nth(1, args),
				shads,
				inLam,
				alCons([]any{5, alTail(alTail(args)), nshads, inLam}, kstk),
				slname,
				sn,
				in,
				jn,
			)
		}
	} else if alEqual(hn, "lambda") {
		if ((pairp(args) == nil) || (xaO2ScAllSymsP(alHead(args)) == nil)) {
			return nil
		} else {
			nshads := xaO2ScAddList(alHead(args), shads)
			return xaO2ScSeq(
				alTail(args),
				alCons(0, 1),
				nshads,
				true,
				nil,
				nil,
				alCons([]any{13}, kstk),
				slname,
				sn,
				in,
				jn,
			)
		}
	} else if (alEqual(hn, "__xa_while") || alEqual(hn, "with-arena")) {
		return nil
	} else if alEqual(hn, "__xa_uniq") {
		if pairp(alTail(args)) {
			return xaO2ScEval(nth(1, args), shads, inLam, kstk, slname, sn, in, jn)
		} else {
			return nil
		}
	} else if (alEqual(hn, "catch-return") || alEqual(hn, "return-val")) {
		if (pairp(args) == nil) {
			return nil
		} else {
			return xaO2ScSeq(
				alTail(args),
				alCons(0, 1),
				shads,
				true,
				nil,
				nil,
				alCons([]any{14}, kstk),
				slname,
				sn,
				in,
				jn,
			)
		}
	} else if alEqual(hn, "__xa_setq") {
		if ((pairp(args) == nil) || (symbolp(alHead(args)) == nil) || (pairp(alTail(args)) == nil)) {
			return nil
		} else if (alEqual(alStr(alHead(args)), slname) && (xaSbHasP(slname, immShad) == nil)) {
			return nil
		} else {
			return xaO2ScSeq(alTail(args), alCons(0, 1), shads, inLam, true, nil, kstk, slname, sn, in, jn)
		}
	} else if alEqual(hn, "values") {
		return xaO2ScSeq(args, alCons(0, 1), shads, inLam, true, true, kstk, slname, sn, in, jn)
	} else {
		istf := alAnd(
			(xaO2ShadowedP(hn, opShad) == nil),
			func() any {
				return xaO2TrapfreeOpP(hn, xaListLen(args))
			},
		)
		return xaO2ScSeq(args, alCons(0, 1), shads, inLam, true, istf, kstk, slname, sn, in, jn)
	}
}

// Continuation machine for `xa-o2-sc-eval` combining sequential and branch `(escape-count . must-check)` summaries.
func xaO2ScCont(val any, kstk any, slname any, sn any, in any, jn any) any {
	if (val == nil) {
		return nil
	} else if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			nacc := xaO2ScSeqComb(nth(1, fr), val)
			if (nacc == nil) {
				return nil
			} else {
				todo := nth(2, fr)
				if (todo == nil) {
					res := func() any {
						if alTruthy(nth(5, fr)) {
							return alCons(alHead(nacc), func() any {
								if alEqual(alTail(nacc), 2) {
									return 2
								} else if (alEqual(alTail(nacc), 1) && alTruthy(nth(6, fr))) {
									return 1
								} else {
									return 0
								}
							}())
						} else {
							return nacc
						}
					}()
					return xaO2ScCont(res, rem, slname, sn, in, jn)
				} else {
					return xaO2ScEval(
						alHead(todo),
						nth(3, fr),
						nth(4, fr),
						alCons([]any{0, nacc, alTail(todo), nth(3, fr), nth(4, fr), nth(5, fr), nth(6, fr)}, rem),
						slname,
						sn,
						in,
						jn,
					)
				}
			}
		} else if alEqual(kind, 1) {
			if (nth(3, fr) == nil) {
				return xaO2ScEval(nth(1, fr), nth(4, fr), nth(5, fr), alCons([]any{15, val}, rem), slname, sn, in, jn)
			} else {
				return xaO2ScEval(
					nth(1, fr),
					nth(4, fr),
					nth(5, fr),
					alCons([]any{2, val, nth(2, fr), nth(4, fr), nth(5, fr)}, rem),
					slname,
					sn,
					in,
					jn,
				)
			}
		} else if alEqual(kind, 2) {
			return xaO2ScEval(
				nth(2, fr),
				nth(3, fr),
				nth(4, fr),
				alCons([]any{3, nth(1, fr), val}, rem),
				slname,
				sn,
				in,
				jn,
			)
		} else if alEqual(kind, 3) {
			return xaO2ScCont(xaO2ScSeqComb(nth(1, fr), xaO2ScBrComb(nth(2, fr), val)), rem, slname, sn, in, jn)
		} else if alEqual(kind, 4) {
			return xaO2ScCont(xaO2ScSeqComb(nth(1, fr), val), rem, slname, sn, in, jn)
		} else if alEqual(kind, 5) {
			return xaO2ScSeq(
				nth(1, fr),
				alCons(0, 1),
				nth(2, fr),
				nth(3, fr),
				nil,
				nil,
				alCons([]any{4, val}, rem),
				slname,
				sn,
				in,
				jn,
			)
		} else if alEqual(kind, 6) {
			return xaO2ScEval(nth(1, fr), nth(2, fr), nth(3, fr), alCons([]any{15, val}, rem), slname, sn, in, jn)
		} else if alEqual(kind, 7) {
			if alTruthy(nth(3, fr)) {
				return xaO2ScSeq(
					nth(1, fr),
					alCons(0, 1),
					nth(4, fr),
					nth(5, fr),
					nil,
					nil,
					alCons([]any{4, val}, rem),
					slname,
					sn,
					in,
					jn,
				)
			} else {
				return xaO2ScSeq(
					nth(1, fr),
					alCons(0, 1),
					nth(4, fr),
					nth(5, fr),
					nil,
					nil,
					alCons([]any{8, val, nth(2, fr), nth(4, fr), nth(5, fr)}, rem),
					slname,
					sn,
					in,
					jn,
				)
			}
		} else if alEqual(kind, 8) {
			return xaO2ScCond(
				nth(2, fr),
				nth(3, fr),
				nth(4, fr),
				alCons([]any{3, nth(1, fr), val}, rem),
				slname,
				sn,
				in,
				jn,
			)
		} else if alEqual(kind, 9) {
			return xaO2ScCaseCls(
				nth(1, fr),
				nil,
				nil,
				nth(2, fr),
				nth(3, fr),
				alCons([]any{4, val}, rem),
				slname,
				sn,
				in,
				jn,
			)
		} else if alEqual(kind, 10) {
			nacc := func() any { if (nth(1, fr) == nil) { return val }; return xaO2ScBrComb(nth(1, fr), val) }()
			if (nacc == nil) {
				return nil
			} else {
				return xaO2ScCaseCls(nth(2, fr), nacc, nth(3, fr), nth(4, fr), nth(5, fr), rem, slname, sn, in, jn)
			}
		} else if alEqual(kind, 11) {
			nacc := xaO2ScSeqComb(nth(1, fr), val)
			if (nacc == nil) {
				return nil
			} else {
				return xaO2ScLetstar(nacc, nth(2, fr), nth(3, fr), nth(4, fr), nth(5, fr), rem, slname, sn, in, jn)
			}
		} else if alEqual(kind, 12) {
			return xaO2ScCont(xaO2ScSeqComb(val, alCons(0, 2)), rem, slname, sn, in, jn)
		} else if alEqual(kind, 13) {
			return xaO2ScCont(alCons(alHead(val), 1), rem, slname, sn, in, jn)
		} else if alEqual(kind, 14) {
			return xaO2ScCont(alCons(alHead(val), 0), rem, slname, sn, in, jn)
		} else {
			return xaO2ScCont(xaO2ScSeqComb(nth(1, fr), xaO2ScBrComb(val, alCons(0, 1))), rem, slname, sn, in, jn)
		}
	}
}

// Explicit-stack list rewriter used during `-O2` slice deforestation and slice sinking.
func xaO2SrwList(xs any, shads any, kstk any, slname any, s any, i any, j any) any {
	if (xs == nil) {
		return xaO2SrwCont(nil, kstk, slname, s, i, j)
	} else {
		return xaO2SrwEval(alHead(xs), shads, alCons([]any{0, nil, alTail(xs), shads}, kstk), slname, s, i, j)
	}
}

// Explicit-stack rewriter substituting slice consumers across `case` clause bodies.
func xaO2SrwClauses(cls any, shads any, kstk any, slname any, s any, i any, j any) any {
	if (cls == nil) {
		return xaO2SrwCont(nil, kstk, slname, s, i, j)
	} else {
		cl0 := alHead(cls)
		return xaO2SrwList(
			alTail(cl0),
			shads,
			alCons([]any{4, nil, alTail(cls), alHead(cl0), shads}, kstk),
			slname,
			s,
			i,
			j,
		)
	}
}

// Explicit-stack slice rewriter for `let*` threading sequential shadowing across bindings and body.
func xaO2SrwLetstar(bnds any, body any, shads any, kstk any, slname any, s any, i any, j any) any {
	if (bnds == nil) {
		return xaO2SrwList(body, shads, alCons([]any{1, []any{alSym("let*"), nil}}, kstk), slname, s, i, j)
	} else {
		b0 := alHead(bnds)
		return xaO2SrwEval(
			nth(1, b0),
			shads,
			alCons([]any{2, alSym("let*"), nil, alTail(bnds), body, alHead(b0), shads, true}, kstk),
			slname,
			s,
			i,
			j,
		)
	}
}

// Explicit-stack `-O2` slice rewriter replacing escaping refs with `(slice s i j)` and consumers with
// zero-alloc range ops.
func xaO2SrwEval(expr any, shads any, kstk any, slname any, s any, i any, j any) any {
	immShad := alHead(shads)
	opShad := alTail(shads)
	if symbolp(expr) {
		if (alEqual(alStr(expr), slname) && (xaSbHasP(slname, immShad) == nil)) {
			return xaO2SrwCont([]any{alSym("slice"), s, i, j}, kstk, slname, s, i, j)
		} else {
			return xaO2SrwCont(expr, kstk, slname, s, i, j)
		}
	} else if (pairp(expr) == nil) {
		return xaO2SrwCont(expr, kstk, slname, s, i, j)
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (symbolp(hd) == nil) {
			return xaO2SrwList(expr, shads, kstk, slname, s, i, j)
		} else {
			hn := alStr(hd)
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xaO2SrwCont(expr, kstk, slname, s, i, j)
			} else if alTruthy(xaO2ScConsumerP(hn, args, slname, immShad, opShad)) {
				return xaO2SrwConsumer(hn, args, shads, kstk, slname, s, i, j)
			} else {
				return xaO2SrwForm(hd, hn, args, shads, kstk, slname, s, i, j)
			}
		}
	}
}

// Rewrites a deforestable slice consumer into `__xa_str_range_to_sym`, `__xa_str_range_to_str`,
// `__xa_map_get_str_range`, or `__xa_str_range_eq`.
func xaO2SrwConsumer(hn any, args any, shads any, kstk any, slname any, s any, i any, j any) any {
	if (alEqual(hn, "slice-to-symbol") || alEqual(hn, "sym")) {
		return xaO2SrwCont([]any{alSym("__xa_str_range_to_sym"), s, i, j}, kstk, slname, s, i, j)
	} else if (alEqual(hn, "slice-to-string") || alEqual(hn, "str")) {
		return xaO2SrwCont([]any{alSym("__xa_str_range_to_str"), s, i, j}, kstk, slname, s, i, j)
	} else if (alEqual(hn, "map-get") || alEqual(hn, "get")) {
		return xaO2SrwEval(alHead(args), shads, alCons([]any{6, s, i, j}, kstk), slname, s, i, j)
	} else if alTruthy(xaO2IsVarP(alHead(args), slname)) {
		return xaO2SrwEval(nth(1, args), shads, alCons([]any{7, s, i, j}, kstk), slname, s, i, j)
	} else {
		return xaO2SrwEval(alHead(args), shads, alCons([]any{7, s, i, j}, kstk), slname, s, i, j)
	}
}

// Special-form dispatcher for `-O2` slice sinking/deforestation preserving lexical shadowing across `let*`,
// `mv-let`, and `lambda`.
func xaO2SrwForm(hd any, hn any, args any, shads any, kstk any, slname any, s any, i any, j any) any {
	if alEqual(hn, "let") {
		bnds := alHead(args)
		if (bnds == nil) {
			return xaO2SrwList(alTail(args), shads, alCons([]any{1, []any{hd, nil}}, kstk), slname, s, i, j)
		} else {
			b0 := alHead(bnds)
			return xaO2SrwEval(
				nth(1, b0),
				shads,
				alCons([]any{2, hd, nil, alTail(bnds), alTail(args), alHead(b0), shads, nil}, kstk),
				slname,
				s,
				i,
				j,
			)
		}
	} else if alEqual(hn, "let*") {
		return xaO2SrwLetstar(alHead(args), alTail(args), shads, kstk, slname, s, i, j)
	} else if alEqual(hn, "cond") {
		if (args == nil) {
			return xaO2SrwCont([]any{hd}, kstk, slname, s, i, j)
		} else {
			return xaO2SrwList(
				alHead(args),
				shads,
				alCons([]any{3, nil, alTail(args), shads}, alCons([]any{1, []any{hd}}, kstk)),
				slname,
				s,
				i,
				j,
			)
		}
	} else if alEqual(hn, "case") {
		return xaO2SrwEval(
			alHead(args),
			shads,
			alCons([]any{5, hd, alTail(args), shads}, kstk),
			slname,
			s,
			i,
			j,
		)
	} else if alEqual(hn, "mv-let") {
		vars := alHead(args)
		nshads := xaO2ScAddList(vars, shads)
		return xaO2SrwEval(
			nth(1, args),
			shads,
			alCons([]any{8, vars, alTail(alTail(args)), nshads}, kstk),
			slname,
			s,
			i,
			j,
		)
	} else if alEqual(hn, "lambda") {
		nshads := xaO2ScAddList(alHead(args), shads)
		return xaO2SrwList(
			alTail(args),
			nshads,
			alCons([]any{1, []any{hd, alHead(args)}}, kstk),
			slname,
			s,
			i,
			j,
		)
	} else if (alEqual(hn, "__xa_setq") || alEqual(hn, "__xa_uniq")) {
		return xaO2SrwList(
			alTail(args),
			shads,
			alCons([]any{1, []any{hd, alHead(args)}}, kstk),
			slname,
			s,
			i,
			j,
		)
	} else {
		return xaO2SrwList(args, shads, alCons([]any{1, []any{hd}}, kstk), slname, s, i, j)
	}
}

// Continuation handler for `xa-o2-srw-eval` rebuilding rewritten forms and range-specialized
// `map-get`/`slice-eq` calls.
func xaO2SrwCont(val any, kstk any, slname any, s any, i any, j any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaO2SrwCont(reverse(ndone), rem, slname, s, i, j)
			} else {
				return xaO2SrwEval(
					alHead(todo),
					nth(3, fr),
					alCons([]any{0, ndone, alTail(todo), nth(3, fr)}, rem),
					slname,
					s,
					i,
					j,
				)
			}
		} else if alEqual(kind, 1) {
			return xaO2SrwCont(xaAppendFast(nth(1, fr), val), rem, slname, s, i, j)
		} else if alEqual(kind, 2) {
			hd := nth(1, fr)
			vsym := nth(5, fr)
			ndone := alCons([]any{vsym, val}, nth(2, fr))
			btodo := nth(3, fr)
			body := nth(4, fr)
			cshads := nth(6, fr)
			isstar := nth(7, fr)
			bname := alStr(xaMacBndVar([]any{vsym, nil}))
			nshads := func() any { if alTruthy(isstar) { return xaO2ScAddOne(bname, cshads) }; return cshads }()
			if (btodo == nil) {
				rbnds := reverse(ndone)
				fshads := func() any { if alTruthy(isstar) { return nshads }; return xaO2ScAddList(xaCapLetNames(rbnds, nil), cshads) }()
				return xaO2SrwList(body, fshads, alCons([]any{1, []any{hd, rbnds}}, rem), slname, s, i, j)
			} else {
				bn := alHead(btodo)
				return xaO2SrwEval(
					nth(1, bn),
					nshads,
					alCons([]any{2, hd, ndone, alTail(btodo), body, alHead(bn), nshads, isstar}, rem),
					slname,
					s,
					i,
					j,
				)
			}
		} else if alEqual(kind, 3) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaO2SrwCont(reverse(ndone), rem, slname, s, i, j)
			} else {
				return xaO2SrwList(
					alHead(todo),
					nth(3, fr),
					alCons([]any{3, ndone, alTail(todo), nth(3, fr)}, rem),
					slname,
					s,
					i,
					j,
				)
			}
		} else if alEqual(kind, 4) {
			ncl := alCons(nth(3, fr), val)
			ndone := alCons(ncl, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaO2SrwCont(reverse(ndone), rem, slname, s, i, j)
			} else {
				nxt := alHead(todo)
				return xaO2SrwList(
					alTail(nxt),
					nth(4, fr),
					alCons([]any{4, ndone, alTail(todo), alHead(nxt), nth(4, fr)}, rem),
					slname,
					s,
					i,
					j,
				)
			}
		} else if alEqual(kind, 5) {
			return xaO2SrwClauses(
				nth(2, fr),
				nth(3, fr),
				alCons([]any{1, []any{nth(1, fr), val}}, rem),
				slname,
				s,
				i,
				j,
			)
		} else if alEqual(kind, 6) {
			return xaO2SrwCont(
				[]any{alSym("__xa_map_get_str_range"), val, nth(1, fr), nth(2, fr), nth(3, fr)},
				rem,
				slname,
				s,
				i,
				j,
			)
		} else if alEqual(kind, 7) {
			return xaO2SrwCont(
				[]any{alSym("__xa_str_range_eq"), nth(1, fr), nth(2, fr), nth(3, fr), val},
				rem,
				slname,
				s,
				i,
				j,
			)
		} else {
			return xaO2SrwList(
				nth(2, fr),
				nth(3, fr),
				alCons([]any{1, []any{alSym("mv-let"), nth(1, fr), val}}, rem),
				slname,
				s,
				i,
				j,
			)
		}
	}
}

// Tests whether an AST expression is statically falsy (`nil` or `'nil`).
func xaO2IsFalseLitP(x any) any {
	if (x == nil) {
		return true
	} else {
		return (pairp(x) && symbolp(alHead(x)) && alEqual(alStr(alHead(x)), "quote") && (nth(1, x) == nil))
	}
}

// Recognizes syntactically pure atomic expressions (literals, symbols, `quote`, and `__xa_vec_lit`).
func xaO2PureAtomP(e any) any {
	return ((e == nil) ||
		numberp(e) ||
		stringp(e) ||
		symbolp(e) ||
		(pairp(e) &&
			symbolp(alHead(e)) &&
			(alEqual(alStr(alHead(e)), "quote") || alEqual(alStr(alHead(e)), "__xa_vec_lit"))))
}

// Verifies an atomic expression is pure and (if a symbol) lexically bound or `t`, avoiding unbound-variable traps.
func xaO2PureAtomLexP(e any, lex any) any {
	if symbolp(e) {
		nm := alStr(e)
		return (alEqual(nm, "t") || (!(xaSbHasP(nm, lex) == nil)))
	} else {
		return xaO2PureAtomP(e)
	}
}

// Checks that every element in an argument list satisfies `xa-o2-pure-atom-lex-p`.
func xaO2AllPureLexP(xs any, lex any) any {
	if (xs == nil) {
		return true
	} else if alTruthy(xaO2PureAtomLexP(alHead(xs), lex)) {
		return xaO2AllPureLexP(alTail(xs), lex)
	} else {
		return nil
	}
}

// Tests whether an AST literal is an integer fitting in Alien's 61-bit tagged fixnum range.
func xaO2FixnumLitP(x any) any {
	return alAnd(numberp(x), func() any { return xaFixnumFits(x) })
}

// Extracts the inner operand of an unshadowed 1-arg `(not x)` or `(null x)` call for `if` branch inversion.
func xaO2NotCallArg(c any, shad any) any {
	if (pairp(c) && symbolp(alHead(c)) && pairp(alTail(c)) && (alTail(alTail(c)) == nil)) {
		hn := alStr(alHead(c))
		if ((alEqual(hn, "not") || alEqual(hn, "null")) && (xaO2ShadowedP(hn, shad) == nil)) {
			return alTail(c)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Tests whether an AST expression is statically truthy (unshadowed `t`, number, string, vector lit, or non-nil quote).
func xaO2IsTrueLitP(x any, shad any) any {
	if (((xaSbHasP("t", shad) == nil) && alEq(x, true)) || numberp(x) || stringp(x)) {
		return true
	} else {
		return (pairp(x) &&
			symbolp(alHead(x)) &&
			(alEqual(alStr(alHead(x)), "__xa_vec_lit") ||
				(alEqual(alStr(alHead(x)), "quote") && (!(nth(1, x) == nil)))))
	}
}

// Bottom-up `-O2` `if` simplifier folding constant conditions and eliminating `(not ...)`/`(null ...)` by
// swapping branches.
func xaO2SimplifyIf(hd any, args any, argc any, shad any) any {
	if alEqual(argc, 2) {
		tst := alHead(args)
		thn := nth(1, args)
		if alTruthy(xaO2IsTrueLitP(tst, shad)) {
			return thn
		} else if alTruthy(xaO2IsFalseLitP(tst)) {
			return nil
		} else {
			na := xaO2NotCallArg(tst, shad)
			if (na == nil) {
				return alCons(hd, args)
			} else {
				x := alHead(na)
				if alTruthy(xaO2IsTrueLitP(x, shad)) {
					return nil
				} else if alTruthy(xaO2IsFalseLitP(x)) {
					return thn
				} else {
					return []any{alSym("if"), x, nil, thn}
				}
			}
		}
	} else if alEqual(argc, 3) {
		tst := alHead(args)
		thn := nth(1, args)
		els := nth(2, args)
		if alTruthy(xaO2IsTrueLitP(tst, shad)) {
			return thn
		} else if alTruthy(xaO2IsFalseLitP(tst)) {
			return els
		} else {
			na := xaO2NotCallArg(tst, shad)
			if (na == nil) {
				return alCons(hd, args)
			} else {
				x := alHead(na)
				if alTruthy(xaO2IsTrueLitP(x, shad)) {
					return els
				} else if alTruthy(xaO2IsFalseLitP(x)) {
					return thn
				} else {
					return []any{alSym("if"), x, els, thn}
				}
			}
		}
	} else {
		return alCons(hd, args)
	}
}

// Bottom-up `-O2` constant folder for 2-arg `fx*` arithmetic, comparisons, bitwise ops, and overflow-checked shifts.
func xaO2SimplifyFx2(hd any, hn any, a any, b any, shad any) any {
	if (alEqual(hn, "fx+") || alEqual(hn, "fx-") || alEqual(hn, "fx*")) {
		if (alTruthy(xaO2FixnumLitP(a)) && alTruthy(xaO2FixnumLitP(b))) {
			r := func() any {
				if alEqual(hn, "fx+") {
					return (a + b)
				} else if alEqual(hn, "fx-") {
					return (a - b)
				} else {
					return (a * b)
				}
			}()
			if alTruthy(xaFixnumFits(r)) {
				return r
			} else {
				return []any{hd, a, b}
			}
		} else {
			return []any{hd, a, b}
		}
	} else if (alEqual(hn, "fx<") ||
		alEqual(hn, "fx>") ||
		alEqual(hn, "fx<=") ||
		alEqual(hn, "fx>=") ||
		alEqual(hn, "fx=")) {
		if (alTruthy(xaO2FixnumLitP(a)) && alTruthy(xaO2FixnumLitP(b))) {
			if alEqual(hn, "fx<") {
				if (a < b) {
					return []any{alSym("quote"), true}
				} else {
					return nil
				}
			} else if alEqual(hn, "fx>") {
				if (a > b) {
					return []any{alSym("quote"), true}
				} else {
					return nil
				}
			} else if alEqual(hn, "fx<=") {
				if (a <= b) {
					return []any{alSym("quote"), true}
				} else {
					return nil
				}
			} else if alEqual(hn, "fx>=") {
				if (a >= b) {
					return []any{alSym("quote"), true}
				} else {
					return nil
				}
			} else if (a == b) {
				return []any{alSym("quote"), true}
			} else {
				return nil
			}
		} else {
			return []any{hd, a, b}
		}
	} else if (alEqual(hn, "fxand") || alEqual(hn, "fxor") || alEqual(hn, "fxxor")) {
		if (alTruthy(xaO2FixnumLitP(a)) && alTruthy(xaO2FixnumLitP(b))) {
			r := func() any {
				if alEqual(hn, "fxand") {
					return (a & b)
				} else if alEqual(hn, "fxor") {
					return (a | b)
				} else {
					return (a ^ b)
				}
			}()
			if alTruthy(xaFixnumFits(r)) {
				return r
			} else {
				return []any{hd, a, b}
			}
		} else {
			return []any{hd, a, b}
		}
	} else if (alEqual(hn, "fxshl") || alEqual(hn, "fxshr")) {
		if (alTruthy(xaO2FixnumLitP(a)) && alTruthy(xaO2FixnumLitP(b)) && (b >= 0) && (b <= 60)) {
			if alEqual(hn, "fxshl") {
				r := alWrap(alShl(a, b))
				if (alTruthy(xaFixnumFits(r)) && alEqual(alShr(r, b), a)) {
					return r
				} else {
					return []any{hd, a, b}
				}
			} else {
				r := alShr(a, b)
				if alTruthy(xaFixnumFits(r)) {
					return r
				} else {
					return []any{hd, a, b}
				}
			}
		} else {
			return []any{hd, a, b}
		}
	} else {
		return []any{hd, a, b}
	}
}

// Bottom-up `-O2` scalar replacement (SRA): folds `car`/`cdr` of `cons`, `vec-ref`/`at`/raw-ref of
// constructors, and `vec-len`/`len` when discarded args are pure.
func xaO2SimplifySra(hd any, hn any, args any, argc any, shad any) any {
	if (alEqual(argc, 1) && (alEqual(hn, "car") || alEqual(hn, "cdr"))) {
		inner := alHead(args)
		if (pairp(inner) &&
			symbolp(alHead(inner)) &&
			(xaO2ShadowedP(alStr(alHead(inner)), shad) == nil) &&
			alEqual(alStr(alHead(inner)), "cons") &&
			alEqual(xaListLen(alTail(inner)), 2)) {
			a := nth(1, inner)
			b := nth(2, inner)
			if alEqual(hn, "car") {
				if alTruthy(xaO2PureAtomLexP(b, shad)) {
					return a
				} else {
					return alCons(hd, args)
				}
			} else if alTruthy(xaO2PureAtomLexP(a, shad)) {
				return b
			} else {
				return alCons(hd, args)
			}
		} else {
			return alCons(hd, args)
		}
	} else if (alEqual(argc, 2) &&
		(alEqual(hn, "vec-ref") ||
			alEqual(hn, "at") ||
			alEqual(hn, "__xa_raw_f64_ref") ||
			alEqual(hn, "__xa_raw_i64_ref"))) {
		varg := alHead(args)
		idx := nth(1, args)
		if (pairp(varg) &&
			symbolp(alHead(varg)) &&
			(xaO2ShadowedP(alStr(alHead(varg)), shad) == nil) &&
			alTruthy(func() any {
				if alEqual(hn, "__xa_raw_f64_ref") {
					return alEqual(alStr(alHead(varg)), "__xa_raw_f64_struct")
				} else if alEqual(hn, "__xa_raw_i64_ref") {
					return alEqual(alStr(alHead(varg)), "__xa_raw_i64_struct")
				} else {
					return alEqual(alStr(alHead(varg)), "vec")
				}
			}())) {
			vargs := alTail(varg)
			minidx := func() any { if (alEqual(hn, "__xa_raw_f64_ref") || alEqual(hn, "__xa_raw_i64_ref")) { return 1 }; return 0 }()
			if (numberp(idx) &&
				(idx >= minidx) &&
				(idx < xaListLen(vargs)) &&
				alTruthy(xaO2AllPureLexP(vargs, shad))) {
				return nth(idx, vargs)
			} else {
				return alCons(hd, args)
			}
		} else {
			return alCons(hd, args)
		}
	} else if (alEqual(argc, 1) && (alEqual(hn, "vec-len") || alEqual(hn, "len"))) {
		varg := alHead(args)
		if (pairp(varg) &&
			symbolp(alHead(varg)) &&
			(xaO2ShadowedP(alStr(alHead(varg)), shad) == nil) &&
			(alEqual(alStr(alHead(varg)), "vec") ||
				alEqual(alStr(alHead(varg)), "__xa_raw_f64_struct") ||
				alEqual(alStr(alHead(varg)), "__xa_raw_i64_struct"))) {
			vargs := alTail(varg)
			if alTruthy(xaO2AllPureLexP(vargs, shad)) {
				return xaListLen(vargs)
			} else {
				return alCons(hd, args)
			}
		} else {
			return alCons(hd, args)
		}
	} else {
		return alCons(hd, args)
	}
}

// Recognizes compile-time constant atomic expressions (nil, numbers, strings, `quote`, `__xa_vec_lit`).
func xaO2ConstAtomP(e any) any {
	return ((e == nil) ||
		numberp(e) ||
		stringp(e) ||
		(pairp(e) &&
			symbolp(alHead(e)) &&
			(alEqual(alStr(alHead(e)), "quote") || alEqual(alStr(alHead(e)), "__xa_vec_lit"))))
}

// Checks whether a builtin/special name is shadowed either lexically (`hn`) or flow-insensitively (`" b:<hn>"`).
func xaO2ShadowedP(hn any, shad any) any {
	return ((!(xaSbHasP(hn, shad) == nil)) || (!(xaSbHasP(alCat(" b:", hn), shad) == nil)))
}

// Builtin-name shadowing, flow-insensitive per function: every parameter / let / let* / mv-let / lambda binder
// named like a builtin and every user function named like a builtin is recorded under " b:<name>", so no
// -O2 rewrite or analysis keyed on a builtin name fires where a local or user definition wins (Lisp-1).
// Marks a builtin name under `" b:<name>"` in the flow-insensitive shadow set if it matches an entry in
// `xa-builtin-info`.
func xaO2BshadPut(nm any, acc any) any {
	if (xaBuiltinInfo(nm) == nil) {
		return acc
	} else {
		return xaAvlPut(alCat(" b:", nm), true, acc)
	}
}

// Records any parameter or binder names that shadow builtins into the `" b:"` shadow set.
func xaO2BshadNames(nms any, acc any) any {
	if (nms == nil) {
		return acc
	} else {
		p := alHead(nms)
		return xaO2BshadNames(
			alTail(nms),
			xaO2BshadPut(alStr(func() any { if pairp(p) { return alHead(p) }; return p }()), acc),
		)
	}
}

// Records any `let`/`let*` binding variable names that shadow builtins into the `" b:"` shadow set.
func xaO2BshadBnds(bnds any, acc any) any {
	if (bnds == nil) {
		return acc
	} else {
		return xaO2BshadBnds(alTail(bnds), xaO2BshadPut(alStr(xaMacBndVar(alHead(bnds))), acc))
	}
}

// Records all top-level user function names that shadow builtins into the `" b:"` shadow set.
func xaO2BshadFns(fnames any, acc any) any {
	if (fnames == nil) {
		return acc
	} else {
		return xaO2BshadFns(alTail(fnames), xaO2BshadPut(alStr(alHead(fnames)), acc))
	}
}

// Explicit-stack scan collecting every local binder in a function body that shadows a builtin name (Lisp-1 hygiene).
func xaO2BshadLoop(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		expr := alHead(stk)
		rem := alTail(stk)
		if (pairp(expr) == nil) {
			return xaO2BshadLoop(rem, acc)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaO2BshadLoop(xaRevPrepend(expr, rem), acc)
			} else {
				hn := alStr(hd)
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaO2BshadLoop(rem, acc)
				} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
					return xaO2BshadLoop(
						xaRevPrepend(alTail(args), xaPushMcRhss(alHead(args), rem)),
						xaO2BshadBnds(alHead(args), acc),
					)
				} else if alEqual(hn, "mv-let") {
					return xaO2BshadLoop(
						alCons(nth(1, args), xaRevPrepend(alTail(alTail(args)), rem)),
						xaO2BshadNames(alHead(args), acc),
					)
				} else if alEqual(hn, "lambda") {
					return xaO2BshadLoop(xaRevPrepend(alTail(args), rem), xaO2BshadNames(alHead(args), acc))
				} else if alEqual(hn, "cond") {
					return xaO2BshadLoop(xaLeafCondPush(args, rem), acc)
				} else if alEqual(hn, "case") {
					return xaO2BshadLoop(alCons(alHead(args), xaRefScanPushCase(alTail(args), rem)), acc)
				} else {
					return xaO2BshadLoop(xaRevPrepend(args, rem), acc)
				}
			}
		}
	}
}

// Matches a 3-arg `(slice s i j)` subexpression only when neither the consumer op nor `slice` is shadowed.
func xaO2SliceCallSh(expr any, hn any, shad any) any {
	if (alTruthy(xaO2ShadowedP(hn, shad)) || alTruthy(xaO2ShadowedP("slice", shad))) {
		return nil
	} else {
		return xaO2SliceCallP(expr)
	}
}

// Fuses immediate `(consumer (slice s i j))` calls directly into zero-allocation `__xa_str_range_*` /
// `__xa_map_get_str_range` ops.
func xaO2SimplifySliceCall(hd any, hn any, args any, argc any, shad any) any {
	if (alEqual(argc, 1) && (alEqual(hn, "slice-to-symbol") || alEqual(hn, "sym"))) {
		sl := xaO2SliceCallSh(alHead(args), hn, shad)
		if (sl == nil) {
			return alCons(hd, args)
		} else {
			return alCons(alSym("__xa_str_range_to_sym"), sl)
		}
	} else if (alEqual(argc, 1) && (alEqual(hn, "slice-to-string") || alEqual(hn, "str"))) {
		sl := xaO2SliceCallSh(alHead(args), hn, shad)
		if (sl == nil) {
			return alCons(hd, args)
		} else {
			return alCons(alSym("__xa_str_range_to_str"), sl)
		}
	} else if (alEqual(argc, 2) && (alEqual(hn, "map-get") || alEqual(hn, "get"))) {
		sl := xaO2SliceCallSh(nth(1, args), hn, shad)
		if (sl == nil) {
			return alCons(hd, args)
		} else {
			return alCons(alSym("__xa_map_get_str_range"), alCons(alHead(args), sl))
		}
	} else if (alEqual(argc, 2) && alEqual(hn, "slice-eq")) {
		sl1 := xaO2SliceCallSh(alHead(args), hn, shad)
		if (((sl1 == nil) == nil) && alTruthy(xaO2TrapfreePureP(nth(1, args), shad))) {
			return xaAppendFast(alCons(alSym("__xa_str_range_eq"), sl1), []any{nth(1, args)})
		} else {
			sl2 := xaO2SliceCallSh(nth(1, args), hn, shad)
			if (((sl2 == nil) == nil) && alTruthy(xaO2ConstAtomP(alHead(args)))) {
				return xaAppendFast(alCons(alSym("__xa_str_range_eq"), sl2), []any{alHead(args)})
			} else {
				return alCons(hd, args)
			}
		}
	} else {
		return alCons(hd, args)
	}
}

// Extracts the quoted symbol from a 1-arg `(quote sym)` expression, or nil otherwise.
func xaO2EqSymQ(e any) any {
	if (pairp(e) &&
		symbolp(alHead(e)) &&
		alEqual(alStr(alHead(e)), "quote") &&
		pairp(alTail(e)) &&
		(alTail(alTail(e)) == nil) &&
		symbolp(nth(1, e))) {
		return nth(1, e)
	} else {
		return nil
	}
}

// Normalizes an `eq`-comparable constant (`nil`, unshadowed `t`, fixnum, or quoted nil/symbol/fixnum) into
// a tagged key.
func xaO2ConstEqKey(e any, shad any) any {
	if (e == nil) {
		return alCons(nil, 0)
	} else if (alEq(e, true) && (xaSbHasP("t", shad) == nil)) {
		return alCons(alSym("sym"), "t")
	} else if (numberp(e) && alTruthy(xaFixnumFits(e))) {
		return alCons(alSym("fix"), e)
	} else if (pairp(e) &&
		symbolp(alHead(e)) &&
		alEqual(alStr(alHead(e)), "quote") &&
		pairp(alTail(e)) &&
		(alTail(alTail(e)) == nil)) {
		qv := nth(1, e)
		if (qv == nil) {
			return alCons(nil, 0)
		} else if symbolp(qv) {
			return alCons(alSym("sym"), stringDowncase(alStr(qv)))
		} else if (numberp(qv) && alTruthy(xaFixnumFits(qv))) {
			return alCons(alSym("fix"), qv)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Constant-folds `(eq k1 k2)` when both operands normalize to constant `eq` keys.
func xaO2SimplifyEq(hd any, args any, argc any, shad any) any {
	if (!(alEqual(argc, 2))) {
		return alCons(hd, args)
	} else {
		k1 := xaO2ConstEqKey(alHead(args), shad)
		if (k1 == nil) {
			return alCons(hd, args)
		} else {
			k2 := xaO2ConstEqKey(nth(1, args), shad)
			if (k2 == nil) {
				return alCons(hd, args)
			} else if alEqual(k1, k2) {
				return []any{alSym("quote"), true}
			} else {
				return nil
			}
		}
	}
}

// Simplifies `and` operands by dropping constant truthy prefixes and truncating at the first constant `nil`.
func xaO2SimplifyAndLoop(xs any, acc any, shad any) any {
	if (xs == nil) {
		return []any{alSym("quote"), true}
	} else {
		x := alHead(xs)
		if (alTail(xs) == nil) {
			if (acc == nil) {
				return x
			} else {
				return alCons(alSym("and"), reverse(alCons(x, acc)))
			}
		} else if alTruthy(xaO2IsTrueLitP(x, shad)) {
			return xaO2SimplifyAndLoop(alTail(xs), acc, shad)
		} else if alTruthy(xaO2IsFalseLitP(x)) {
			if (acc == nil) {
				return nil
			} else {
				return alCons(alSym("and"), reverse(alCons(nil, acc)))
			}
		} else {
			return xaO2SimplifyAndLoop(alTail(xs), alCons(x, acc), shad)
		}
	}
}

// Bottom-up `-O2` short-circuit simplifier for `(and ...)`.
func xaO2SimplifyAnd(args any, shad any) any {
	return xaO2SimplifyAndLoop(args, nil, shad)
}

// Simplifies `or` operands by dropping constant `nil` prefixes and truncating at the first constant truthy literal.
func xaO2SimplifyOrLoop(xs any, acc any, shad any) any {
	if (xs == nil) {
		return nil
	} else {
		x := alHead(xs)
		if (alTail(xs) == nil) {
			if (acc == nil) {
				return x
			} else {
				return alCons(alSym("or"), reverse(alCons(x, acc)))
			}
		} else if alTruthy(xaO2IsFalseLitP(x)) {
			return xaO2SimplifyOrLoop(alTail(xs), acc, shad)
		} else if alTruthy(xaO2IsTrueLitP(x, shad)) {
			if (acc == nil) {
				return x
			} else {
				return alCons(alSym("or"), reverse(alCons(x, acc)))
			}
		} else {
			return xaO2SimplifyOrLoop(alTail(xs), alCons(x, acc), shad)
		}
	}
}

// Bottom-up `-O2` short-circuit simplifier for `(or ...)`.
func xaO2SimplifyOr(args any, shad any) any {
	return xaO2SimplifyOrLoop(args, nil, shad)
}

// Encodes a `case` clause key datum (nil, fixnum, symbol) into the same tagged key space as `xa-o2-const-eq-key`.
func xaO2CaseDatumKey(d any) any {
	if (d == nil) {
		return alCons(nil, 0)
	} else if (numberp(d) && alTruthy(xaFixnumFits(d))) {
		return alCons(alSym("fix"), d)
	} else if symbolp(d) {
		return alCons(alSym("sym"), stringDowncase(alStr(d)))
	} else {
		return nil
	}
}

// Checks whether a constant scrutinee key matches any datum in a `case` arm's key list (bailing on unanalyzable keys).
func xaO2CaseDatumsMatch(k any, ds any) any {
	if (ds == nil) {
		return alCons(true, nil)
	} else {
		dk := xaO2CaseDatumKey(alHead(ds))
		if (dk == nil) {
			return nil
		} else if alEqual(k, dk) {
			return alCons(true, true)
		} else {
			return xaO2CaseDatumsMatch(k, alTail(ds))
		}
	}
}

// Resolves a constant `case` scrutinee against clauses in order to select the matching arm or `else`/`t` default.
func xaO2CaseFindLoop(k any, cls any) any {
	if (cls == nil) {
		return alCons(true, []any{nil})
	} else {
		cl := alHead(cls)
		if ((pairp(cl) == nil) || (pairp(alTail(cl)) == nil)) {
			return nil
		} else {
			hd := alHead(cl)
			body := alTail(cl)
			if (symbolp(hd) && (alEqual(alStr(hd), "else") || alEqual(alStr(hd), "t"))) {
				return alCons(true, body)
			} else {
				ds := func() any {
					if (hd == nil) {
						return nil
					} else if pairp(hd) {
						return hd
					} else {
						return []any{hd}
					}
				}()
				mr := xaO2CaseDatumsMatch(k, ds)
				if (mr == nil) {
					return nil
				} else if alTruthy(alTail(mr)) {
					return alCons(true, body)
				} else {
					return xaO2CaseFindLoop(k, alTail(cls))
				}
			}
		}
	}
}

// Constant-folds `(case const-key ...)` into the selected clause body when `case` is unshadowed and keys
// are analyzable.
func xaO2SimplifyCase(hd any, keye any, cls any, shad any) any {
	if ((cls == nil) || (!(xaO2ShadowedP("case", shad) == nil))) {
		return alCons(hd, alCons(keye, cls))
	} else {
		k := xaO2ConstEqKey(keye, shad)
		if (k == nil) {
			return alCons(hd, alCons(keye, cls))
		} else {
			hit := xaO2CaseFindLoop(k, cls)
			if (hit == nil) {
				return alCons(hd, alCons(keye, cls))
			} else {
				return xaMacMkProgn(alTail(hit))
			}
		}
	}
}

// Entry point for `-O2` bottom-up call simplification, bypassing non-special calls when the head is shadowed.
func xaO2SimplifyCall(hd any, args any, shad any) any {
	hn := alStr(hd)
	if ((alEqual(hn, "if") == nil) &&
		(alEqual(hn, "and") == nil) &&
		(alEqual(hn, "or") == nil) &&
		alTruthy(xaO2ShadowedP(hn, shad))) {
		return alCons(hd, args)
	} else {
		return xaO2SimplifyCallCore(hd, args, shad)
	}
}

// Dispatches bottom-up `-O2` simplifications across `if`, `and`, `or`, `eq`, `fx*` folding, SRA, and slice fusion.
func xaO2SimplifyCallCore(hd any, args any, shad any) any {
	hn := alStr(hd)
	argc := xaListLen(args)
	if alEqual(hn, "if") {
		return xaO2SimplifyIf(hd, args, argc, shad)
	} else if alEqual(hn, "and") {
		return xaO2SimplifyAnd(args, shad)
	} else if alEqual(hn, "or") {
		return xaO2SimplifyOr(args, shad)
	} else if alTruthy(xaAvlGet(hn, shad)) {
		return alCons(hd, args)
	} else if alEqual(hn, "eq") {
		return xaO2SimplifyEq(hd, args, argc, shad)
	} else if (alEqual(argc, 2) &&
		(alEqual(hn, "fx+") ||
			alEqual(hn, "fx-") ||
			alEqual(hn, "fx*") ||
			alEqual(hn, "fx<") ||
			alEqual(hn, "fx>") ||
			alEqual(hn, "fx<=") ||
			alEqual(hn, "fx>=") ||
			alEqual(hn, "fx=") ||
			alEqual(hn, "fxand") ||
			alEqual(hn, "fxor") ||
			alEqual(hn, "fxxor") ||
			alEqual(hn, "fxshl") ||
			alEqual(hn, "fxshr"))) {
		return xaO2SimplifyFx2(hd, hn, alHead(args), nth(1, args), shad)
	} else if (alEqual(hn, "car") ||
		alEqual(hn, "cdr") ||
		alEqual(hn, "vec-ref") ||
		alEqual(hn, "at") ||
		alEqual(hn, "vec-len") ||
		alEqual(hn, "len") ||
		alEqual(hn, "__xa_raw_f64_ref") ||
		alEqual(hn, "__xa_raw_i64_ref")) {
		return xaO2SimplifySra(hd, hn, args, argc, shad)
	} else {
		return xaO2SimplifySliceCall(hd, hn, args, argc, shad)
	}
}

// Lowers `(mv-let (v1 ... vn) (values e1 ... en) body...)` with matching arity directly into a plain `let`.
func xaO2SimplifyMvlet(vars any, prod any, body any) any {
	if (pairp(prod) && symbolp(alHead(prod)) && alEqual(alStr(alHead(prod)), "values")) {
		if alEqual(xaListLen(vars), xaListLen(alTail(prod))) {
			return alCons(alSym("let"), alCons(xaAirLApBinds(vars, alTail(prod), nil), body))
		} else {
			return alCons(alSym("mv-let"), alCons(vars, alCons(prod, body)))
		}
	} else {
		return alCons(alSym("mv-let"), alCons(vars, alCons(prod, body)))
	}
}

// Checks whether any sibling `let` binding other than index `idx` binds `nm` (guarding against
// duplicate-binder hazards).
func xaO2LetOtherBindsP(bnds any, idx any, cur any, nm any) any {
	if (nm == nil) {
		return nil
	} else if (bnds == nil) {
		return nil
	} else if alEqual(cur, idx) {
		return xaO2LetOtherBindsP(alTail(bnds), idx, (cur + 1), nm)
	} else if alEqual(alStr(xaMacBndVar(alHead(bnds))), nm) {
		return true
	} else {
		return xaO2LetOtherBindsP(alTail(bnds), idx, (cur + 1), nm)
	}
}

// Builtins (`list`, `vec`, `cons`, `eq`, type predicates) guaranteed never to raise a runtime error
// regardless of operand values.
func xaO2TrapfreeOpP(hn any, argc any) any {
	if alTruthy(xaStrIn(hn, "list", "vec")) {
		return true
	} else if alEqual(argc, 1) {
		return xaStrIn(
			hn,
			"null",
			"not",
			"pairp",
			"symbolp",
			"stringp",
			"numberp",
			"vecp",
			"__xa_plain_vec_p",
			"mapp",
			"f64p",
			"slicep",
			"pidp",
			"futurep",
		)
	} else if alEqual(argc, 3) {
		return xaStrIn(hn, "__xa_raw_f64_struct_p", "__xa_raw_i64_struct_p")
	} else {
		return alAnd(alEqual(argc, 2), func() any { return xaStrIn(hn, "cons", "eq") })
	}
}

// Checks whether an expression is a trap-free pure atom or single-level trap-free builtin call over pure lexical atoms.
func xaO2TrapfreePureP(expr any, lex any) any {
	if alTruthy(xaO2PureAtomLexP(expr, lex)) {
		return true
	} else if (pairp(expr) && symbolp(alHead(expr))) {
		hn := alStr(alHead(expr))
		args := alTail(expr)
		return alAnd(
			(xaO2ShadowedP(hn, lex) == nil),
			func() any {
				return alAnd(xaO2TrapfreeOpP(hn, xaListLen(args)), func() any { return xaO2AllPureLexP(args, lex) })
			},
		)
	} else {
		return nil
	}
}

// Shared user-function purity check (fid > 0, non-nil body, untraced, cmask = 0, no fncaps, not !dyn).
func xaO2FunsPureRawP(fname any, funs any, fncaps any, globs any, tfn any) any {
	if ((fname == nil) || alEqual(alLen(fname), 0)) {
		return nil
	} else if alTruthy(xaTraceMatchesP(tfn, fname)) {
		return nil
	} else {
		frec := xaSbGetVal(fname, funs)
		if (frec == nil) {
			return nil
		} else if ((alHead(frec) <= 0) || (nth(3, frec) == nil)) {
			return nil
		} else {
			chit := xaSbGet(fname, fncaps)
			cspec := func() any { if ((chit == nil) || (alTail(chit) == nil)) { return nil }; return alTail(chit) }()
			dcaps := func() any { if (cspec == nil) { return nil }; return alHead(cspec) }()
			if (!(dcaps == nil)) {
				return nil
			} else {
				xhit := func() any { if (globs == nil) { return nil }; return xaSbGet(alCat(" ?xf ", stringDowncase(fname)), globs) }()
				if (xhit == nil) {
					return true
				} else {
					return (numberp(alTail(xhit)) && alEqual(alTail(xhit), 0))
				}
			}
		}
	}
}

// Verifies an inferred argument type satisfies a callee parameter type without risking a runtime type trap.
func xaO2TfTypMatchP(arg any, atyp any, pt any, stypes any) any {
	if ((pt == nil) || alEqual(pt, 0) || alEqual(pt, "bool")) {
		return true
	} else if alEqual(atyp, pt) {
		return true
	} else if (alEqual(pt, "vec") &&
		alTruthy(xaTypIsStructP(atyp)) &&
		(!(xaTypStypesRec(atyp, stypes) == nil))) {
		return true
	} else {
		return (alEqual(pt, "list") && (alEqual(atyp, "pair") || (arg == nil)))
	}
}

// Checks whether a type denotes a non-generic 1–6 field all-`i64` raw struct (whose fields can hold full
// 64-bit ints, not just 61-bit fixnums).
func xaO2RawI64StructP(tp any, stypes any) any {
	if ((stringp(tp) == nil) || (stypes == nil) || alTruthy(xaTypStypesGenericP(tp, stypes))) {
		return nil
	} else {
		rec := xaTypStypesRec(tp, stypes)
		if ((rec == nil) || (alHead(rec) < 0)) {
			return nil
		} else {
			nf := alHead(rec)
			return alAnd(
				(nf >= 1),
				func() any {
					return alAnd((nf <= 6), func() any { return xaTypAllI64FieldsP(alTail(rec)) })
				},
			)
		}
	}
}

// Detects pre-`-O2` generated constructors/updaters of raw-i64 structs whose `i64` parameters may legitimately
// receive full 64-bit bigints.
func xaO2RawI64CtorBodyP(fname any, body any, typtbl any) any {
	if ((typtbl == nil) || alEqual(alLen(fname), 0)) {
		return nil
	} else {
		ftypes := alHead(typtbl)
		stypes := alHead(alTail(typtbl))
		fhit := xaSbGetVal(fname, ftypes)
		rt := func() any { if (fhit == nil) { return 0 }; return alTail(fhit) }()
		return alAnd(
			(!(xaO2RawI64StructP(rt, stypes) == nil)),
			func() any {
				return xaTypStypesHasRi64CtorP(fname, body, stypes)
			},
		)
	}
}

// Seeds the strict-61-bit-fixnum environment (`sfenv`) from unmutated `i64` parameters (disabled for
// raw-i64 struct ctors).
func xaO2SfenvInitParams(params any, ptypes any, allowbig any, mset any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		pn := alStr(alHead(params))
		pt := func() any { if (ptypes == nil) { return 0 }; return alHead(ptypes) }()
		rpt := func() any { if (ptypes == nil) { return nil }; return alTail(ptypes) }()
		ok := ((allowbig == nil) && (xaSbHasP(pn, mset) == nil) && alEqual(pt, 1))
		return xaO2SfenvInitParams(
			alTail(params),
			rpt,
			allowbig,
			mset,
			xaAvlPut(pn, func() any { if alTruthy(ok) { return true }; return nil }(), acc),
		)
	}
}

// Clears strict-fixnum knowledge for newly bound local variables (`mv-let`) in `sfenv`.
func xaO2SfenvShadow(syms any, sfenv any) any {
	if ((syms == nil) || (pairp(syms) == nil)) {
		return sfenv
	} else {
		s := alHead(syms)
		nsf := func() any {
			if symbolp(s) {
				return xaAvlPut(alStr(s), nil, sfenv)
			} else if stringp(s) {
				return xaAvlPut(s, nil, sfenv)
			} else {
				return sfenv
			}
		}()
		return xaO2SfenvShadow(alTail(syms), nsf)
	}
}

// Length builtins guaranteed to return a non-negative 61-bit fixnum whenever their argument has the
// matching container type.
func xaO2SfLenOpP(hn any) any {
	return xaStrIn(
		hn,
		"len",
		"string-length",
		"vec-len",
		"map-len",
		"slice-len",
		"i64-vec-len",
		"f64-vec-len",
		"f32-vec-len",
		"i32-vec-len",
		"u8-vec-len",
	)
}

// Fixnum arithmetic/bitwise ops whose outputs remain strict 61-bit fixnums when all operands are strict fixnums.
func xaO2SfFxOpP(hn any, argc any) any {
	if alEqual(hn, "fx-") {
		return (alEqual(argc, 1) || alEqual(argc, 2))
	} else {
		return alAnd(
			alEqual(argc, 2),
			func() any {
				return xaStrIn(hn, "fx+", "fx*", "fxand", "fxor", "fxxor", "fxshl", "fxshr", "fxmulhi")
			},
		)
	}
}

// Small-integer element/char-code builtins whose results always fit in a 61-bit tagged fixnum.
func xaO2SfSmallIntBiP(hn any, argc any) any {
	return alOr(
		(alEqual(argc, 1) && alEqual(hn, "char-code")),
		func() any {
			return alAnd(
				alEqual(argc, 2),
				func() any {
					return alOr(
						xaWordPure2P(hn),
						func() any {
							return xaStrIn(hn, "i32-vec-ref", "u8-vec-ref", "char-code-at", "byte")
						},
					)
				},
			)
		},
	)
}

// Collects `cond` branch tails up to an unconditional default (`t`/`else`/`otherwise`) for strict-fixnum proof.
func xaO2SfCondExprs(cls any, lex any, funs any, globs any, acc any) any {
	if (cls == nil) {
		return nil
	} else {
		cl := alHead(cls)
		if ((pairp(cl) == nil) || (xaAsmProperListP(cl) == nil) || (pairp(alTail(cl)) == nil)) {
			return nil
		} else {
			tst := alHead(cl)
			nacc := alCons(xaTypLastExpr(alTail(cl)), acc)
			if (alTruthy(xaCondIsDefaultP(tst, xaAvlGet("t", lex))) ||
				alTruthy(xaO2TfCondKwP(tst, lex, funs, globs))) {
				return reverse(nacc)
			} else {
				return xaO2SfCondExprs(alTail(cls), lex, funs, globs, nacc)
			}
		}
	}
}

// Explicit-stack analyzer proving an expression is strictly a 61-bit fixnum (never a heap bigint), ensuring
// `fx*` ops cannot trap.
func xaO2SfEval(expr any, sfenv any, lex any, tenv any, kstk any, sfctx any) any {
	if numberp(expr) {
		return xaO2SfCont(xaFixnumFits(expr), kstk, sfctx)
	} else if ((expr == nil) || stringp(expr) || alEq(expr, true)) {
		return xaO2SfCont(nil, kstk, sfctx)
	} else if symbolp(expr) {
		nm := alStr(expr)
		mset := nth(3, nth(1, sfctx))
		return xaO2SfCont(
			alAnd((xaSbHasP(nm, mset) == nil), func() any { return xaO2BceAvlTrue(nm, sfenv) }),
			kstk,
			sfctx,
		)
	} else if ((pairp(expr) == nil) || (xaAsmProperListP(expr) == nil) || (symbolp(alHead(expr)) == nil)) {
		return xaO2SfCont(nil, kstk, sfctx)
	} else {
		hn := alStr(alHead(expr))
		args := alTail(expr)
		argc := xaListLen(args)
		if alEqual(hn, "quote") {
			return xaO2SfCont(
				alAnd(
					alEqual(argc, 1),
					func() any {
						return alAnd(numberp(alHead(args)), func() any { return xaFixnumFits(alHead(args)) })
					},
				),
				kstk,
				sfctx,
			)
		} else if (alEqual(hn, "progn") || alEqual(hn, "with-arena")) {
			if (args == nil) {
				return xaO2SfCont(nil, kstk, sfctx)
			} else {
				return xaO2SfEval(xaTypLastExpr(args), sfenv, lex, tenv, kstk, sfctx)
			}
		} else if alEqual(hn, "__xa_uniq") {
			if pairp(alTail(args)) {
				return xaO2SfEval(nth(1, args), sfenv, lex, tenv, kstk, sfctx)
			} else {
				return xaO2SfCont(nil, kstk, sfctx)
			}
		} else if alEqual(hn, "if") {
			if alEqual(argc, 3) {
				return xaO2SfEval(
					nth(1, args),
					sfenv,
					lex,
					tenv,
					alCons([]any{0, []any{nth(2, args)}, sfenv, lex, tenv}, kstk),
					sfctx,
				)
			} else {
				return xaO2SfCont(nil, kstk, sfctx)
			}
		} else if alEqual(hn, "cond") {
			tstate := nth(1, sfctx)
			es := xaO2SfCondExprs(args, lex, nth(5, tstate), nth(2, sfctx), nil)
			if (es == nil) {
				return xaO2SfCont(nil, kstk, sfctx)
			} else {
				return xaO2SfEval(
					alHead(es),
					sfenv,
					lex,
					tenv,
					alCons([]any{0, alTail(es), sfenv, lex, tenv}, kstk),
					sfctx,
				)
			}
		} else if alEqual(hn, "case") {
			if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
				return xaO2SfCont(nil, kstk, sfctx)
			} else {
				es := xaTypCaseExprs(alTail(args), nil, nil)
				if (es == nil) {
					return xaO2SfCont(nil, kstk, sfctx)
				} else {
					return xaO2SfEval(
						alHead(es),
						sfenv,
						lex,
						tenv,
						alCons([]any{0, alTail(es), sfenv, lex, tenv}, kstk),
						sfctx,
					)
				}
			}
		} else if alEqual(hn, "let") {
			if ((pairp(args) == nil) ||
				(pairp(alTail(args)) == nil) ||
				(xaO2ScLetBndsOkP(alHead(args)) == nil)) {
				return xaO2SfCont(nil, kstk, sfctx)
			} else {
				bnds := alHead(args)
				lastb := xaTypLastExpr(alTail(args))
				if (bnds == nil) {
					return xaO2SfEval(lastb, sfenv, lex, tenv, kstk, sfctx)
				} else {
					b0 := alHead(bnds)
					v0 := alStr(xaMacBndVar(b0))
					rhs0 := nth(1, b0)
					return xaO2SfEval(
						rhs0,
						sfenv,
						lex,
						tenv,
						alCons([]any{1, v0, rhs0, alTail(bnds), bnds, lastb, sfenv, lex, tenv, sfenv, lex, tenv}, kstk),
						sfctx,
					)
				}
			}
		} else if alEqual(hn, "let*") {
			if ((pairp(args) == nil) ||
				(pairp(alTail(args)) == nil) ||
				(xaO2ScLetBndsOkP(alHead(args)) == nil)) {
				return xaO2SfCont(nil, kstk, sfctx)
			} else {
				bnds := alHead(args)
				lastb := xaTypLastExpr(alTail(args))
				if (bnds == nil) {
					return xaO2SfEval(lastb, sfenv, lex, tenv, kstk, sfctx)
				} else {
					b0 := alHead(bnds)
					v0 := alStr(xaMacBndVar(b0))
					rhs0 := nth(1, b0)
					return xaO2SfEval(
						rhs0,
						sfenv,
						lex,
						tenv,
						alCons([]any{2, v0, rhs0, alTail(bnds), lastb, sfenv, lex, tenv}, kstk),
						sfctx,
					)
				}
			}
		} else if alEqual(hn, "mv-let") {
			if ((pairp(args) == nil) ||
				(pairp(alTail(args)) == nil) ||
				(pairp(alTail(alTail(args))) == nil) ||
				(xaAsmProperListP(alHead(args)) == nil) ||
				(xaO2ScAllSymsP(alHead(args)) == nil)) {
				return xaO2SfCont(nil, kstk, sfctx)
			} else {
				vars := alHead(args)
				nsf := xaO2SfenvShadow(vars, sfenv)
				nlex := xaSymSetAddList(vars, lex)
				ntenv := xaTypEnvShadow(vars, tenv)
				return xaO2SfEval(xaTypLastExpr(alTail(alTail(args))), nsf, nlex, ntenv, kstk, sfctx)
			}
		} else if (alEqual(hn, "or") ||
			(alTruthy(xaO2SfFxOpP(hn, argc)) &&
				(xaSbHasP(hn, lex) == nil) &&
				(xaSbHasP(hn, nth(5, nth(1, sfctx))) == nil))) {
			if (args == nil) {
				return xaO2SfCont(nil, kstk, sfctx)
			} else {
				return xaO2SfEval(
					alHead(args),
					sfenv,
					lex,
					tenv,
					alCons([]any{0, alTail(args), sfenv, lex, tenv}, kstk),
					sfctx,
				)
			}
		} else if (alTruthy(xaO2SpecialHeadP(hn)) || (!(xaSbHasP(hn, lex) == nil))) {
			return xaO2SfCont(nil, kstk, sfctx)
		} else {
			totalset := nth(0, sfctx)
			tstate := nth(1, sfctx)
			funs := nth(5, tstate)
			frec := xaSbGetVal(hn, funs)
			if (!(frec == nil)) {
				ftypes := nth(1, tstate)
				fthit := xaSbGetVal(hn, ftypes)
				okfn := alAnd(
					(!(totalset == nil)),
					func() any {
						return alAnd(
							(!(alEqual(hn, alHead(tstate)))),
							func() any {
								return alAnd(
									xaSbHasP(hn, totalset),
									func() any {
										return (alEqual(argc, nth(1, frec)) && (!(fthit == nil)) && alEqual(alTail(fthit), 1))
									},
								)
							},
						)
					},
				)
				return xaO2SfCont(okfn, kstk, sfctx)
			} else if alTruthy(xaO2ShadowedP(hn, lex)) {
				return xaO2SfCont(nil, kstk, sfctx)
			} else if (alEqual(argc, 1) && alTruthy(xaO2SfLenOpP(hn))) {
				return xaO2SfCont(xaO2TfLenTypP(hn, xaTypInferVal(alHead(args), tenv, tstate)), kstk, sfctx)
			} else {
				return xaO2SfCont(xaO2SfSmallIntBiP(hn, argc), kstk, sfctx)
			}
		}
	}
}

// Continuation handler for `xa-o2-sf-eval` conjoining branch fixnum proofs and tracking `let`/`let*` bindings.
func xaO2SfCont(val any, kstk any, sfctx any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			if (val == nil) {
				return xaO2SfCont(nil, rem, sfctx)
			} else {
				todo := nth(1, fr)
				if (todo == nil) {
					return xaO2SfCont(true, rem, sfctx)
				} else {
					return xaO2SfEval(
						alHead(todo),
						nth(2, fr),
						nth(3, fr),
						nth(4, fr),
						alCons([]any{0, alTail(todo), nth(2, fr), nth(3, fr), nth(4, fr)}, rem),
						sfctx,
					)
				}
			}
		} else {
			tstate := nth(1, sfctx)
			mset := nth(3, tstate)
			if alEqual(kind, 1) {
				vn := nth(1, fr)
				rhs := nth(2, fr)
				btodo := nth(3, fr)
				allb := nth(4, fr)
				lastb := nth(5, fr)
				osf := nth(6, fr)
				olex := nth(7, fr)
				otenv := nth(8, fr)
				dupp := (xaO2BceCountBnd(allb, vn, 0) > 1)
				ismut := (!(xaSbHasP(vn, mset) == nil))
				nsf := xaAvlPut(
					vn,
					func() any { if ((dupp == nil) && (ismut == nil) && alTruthy(val)) { return true }; return nil }(),
					nth(9, fr),
				)
				nlex := xaAvlPut(vn, true, nth(10, fr))
				ntenv := xaAvlPut(
					vn,
					func() any { if alTruthy(ismut) { return 0 }; return xaTypInferVal(rhs, otenv, tstate) }(),
					nth(11, fr),
				)
				if (btodo == nil) {
					return xaO2SfEval(lastb, nsf, nlex, ntenv, rem, sfctx)
				} else {
					bn := alHead(btodo)
					nvn := alStr(xaMacBndVar(bn))
					nrhs := nth(1, bn)
					return xaO2SfEval(
						nrhs,
						osf,
						olex,
						otenv,
						alCons([]any{1, nvn, nrhs, alTail(btodo), allb, lastb, osf, olex, otenv, nsf, nlex, ntenv}, rem),
						sfctx,
					)
				}
			} else {
				vn := nth(1, fr)
				rhs := nth(2, fr)
				btodo := nth(3, fr)
				lastb := nth(4, fr)
				ismut := (!(xaSbHasP(vn, mset) == nil))
				nsf := xaAvlPut(
					vn,
					func() any { if ((ismut == nil) && alTruthy(val)) { return true }; return nil }(),
					nth(5, fr),
				)
				nlex := xaAvlPut(vn, true, nth(6, fr))
				ntenv := xaAvlPut(
					vn,
					func() any { if alTruthy(ismut) { return 0 }; return xaTypInferVal(rhs, nth(7, fr), tstate) }(),
					nth(7, fr),
				)
				if (btodo == nil) {
					return xaO2SfEval(lastb, nsf, nlex, ntenv, rem, sfctx)
				} else {
					bn := alHead(btodo)
					nvn := alStr(xaMacBndVar(bn))
					nrhs := nth(1, bn)
					return xaO2SfEval(
						nrhs,
						nsf,
						nlex,
						ntenv,
						alCons([]any{2, nvn, nrhs, alTail(btodo), lastb, nsf, nlex, ntenv}, rem),
						sfctx,
					)
				}
			}
		}
	}
}

// Entry point proving an expression evaluates to a strict 61-bit tagged fixnum under `sfenv`/`tenv`/`totalset`.
func xaO2StrictFixnumP(expr any, sfenv any, lex any, tenv any, tstate any, totalset any, globs any) any {
	return xaO2SfEval(expr, sfenv, lex, tenv, nil, []any{totalset, tstate, globs})
}

// Verifies every call argument satisfies a total callee's parameter types (requiring strict 61-bit fixnum
// for `i64` params).
func xaO2TfArgsMatchP(args any, ptypes any, sfenv any, lex any, tenv any, tstate any, totalset any, globs any) any {
	if (args == nil) {
		return true
	} else {
		pt := func() any { if (ptypes == nil) { return 0 }; return alHead(ptypes) }()
		rpt := func() any { if (ptypes == nil) { return nil }; return alTail(ptypes) }()
		a0 := alHead(args)
		ok := func() any {
			if ((pt == nil) || alEqual(pt, 0) || alEqual(pt, "bool")) {
				return true
			} else if alEqual(pt, 1) {
				return xaO2StrictFixnumP(a0, sfenv, lex, tenv, tstate, totalset, globs)
			} else {
				return xaO2TfTypMatchP(a0, xaTypInferVal(a0, tenv, tstate), pt, nth(2, tstate))
			}
		}()
		if alTruthy(ok) {
			return xaO2TfArgsMatchP(alTail(args), rpt, sfenv, lex, tenv, tstate, totalset, globs)
		} else {
			return nil
		}
	}
}

// Fixnum arithmetic, comparison, and bitwise ops that are trap-free when every operand is proven a strict
// 61-bit fixnum.
func xaO2TfFxOpP(hn any, argc any) any {
	if alEqual(hn, "fx-") {
		return (alEqual(argc, 1) || alEqual(argc, 2))
	} else {
		return alAnd(
			alEqual(argc, 2),
			func() any {
				return xaStrIn(
					hn,
					"fx+",
					"fx*",
					"fx<",
					"fx>",
					"fx<=",
					"fx>=",
					"fx=",
					"fxand",
					"fxor",
					"fxxor",
					"fxshl",
					"fxshr",
					"fxmulhi",
				)
			},
		)
	}
}

// Matches each `*-len`/`len` builtin to the container types for which it is guaranteed never to raise a type error.
func xaO2TfLenTypP(hn any, ty any) any {
	return xaStrCase(
		hn,
		"len"(xaStrIn(ty, "str", "vec", "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec", "map", "slice")),
		"string-length"(alEqual(ty, "str")),
		"vec-len"(alEqual(ty, "vec")),
		"map-len"(alEqual(ty, "map")),
		"slice-len"(alEqual(ty, "slice")),
		"i64-vec-len"(alEqual(ty, "i64-vec")),
		"f64-vec-len"(alEqual(ty, "f64-vec")),
		"f32-vec-len"(alEqual(ty, "f32-vec")),
		"i32-vec-len"(alEqual(ty, "i32-vec")),
		t((alEqual(hn, "u8-vec-len") && alEqual(ty, "u8-vec"))),
	)
}

// Structural equal may raise when it exceeds the comparison depth limit.
// Checks whether a builtin call is statically trap-free given its argument types and strict-fixnum proofs
// (excluding `equal`).
func xaO2TfSafeBiP(hn any, args any, argc any, sfenv any, lex any, tenv any, tstate any, totalset any, globs any) any {
	if alTruthy(xaO2TrapfreeOpP(hn, argc)) {
		return true
	} else if (alEqual(argc, 1) &&
		alTruthy(xaStrIn(hn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp", "functionp"))) {
		return true
	} else if (alEqual(argc, 1) && alTruthy(xaO2TfLenTypP(hn, xaTypInferVal(alHead(args), tenv, tstate)))) {
		return true
	} else if alTruthy(xaO2TfFxOpP(hn, argc)) {
		return xaO2TfAllFixnumP(args, sfenv, lex, tenv, tstate, totalset, globs)
	} else {
		return nil
	}
}

// Verifies every argument in a list is proven a strict 61-bit fixnum via `xa-o2-strict-fixnum-p`.
func xaO2TfAllFixnumP(args any, sfenv any, lex any, tenv any, tstate any, totalset any, globs any) any {
	if (args == nil) {
		return true
	} else if alTruthy(xaO2StrictFixnumP(alHead(args), sfenv, lex, tenv, tstate, totalset, globs)) {
		return xaO2TfAllFixnumP(alTail(args), sfenv, lex, tenv, tstate, totalset, globs)
	} else {
		return nil
	}
}

// Recognizes unshadowed `else`/`otherwise` default-clause keywords in `cond` during totality analysis.
func xaO2TfCondKwP(tst any, lex any, funs any, globs any) any {
	return alAnd(
		symbolp(tst),
		func() any {
			return func() any {
				nm := alStr(tst)
				return ((alEqual(nm, "else") || alEqual(nm, "otherwise")) &&
					(xaSbHasP(nm, lex) == nil) &&
					(xaSbHasP(nm, funs) == nil) &&
					(xaSbHasP(stringDowncase(nm), globs) == nil))
			}()
		},
	)
}

// Pushes expressions paired with `(lex tenv sfenv)` onto the trap-free/totality analysis stack.
func xaO2TfPushXs(xs any, lex any, tenv any, sfenv any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaO2TfPushXs(alTail(xs), lex, tenv, sfenv, alCons([]any{alHead(xs), lex, tenv, sfenv}, stk))
	}
}

// Validates and pushes all `cond` test and body expressions onto the trap-free analysis stack.
func xaO2TfPushCond(cls any, lex any, tenv any, sfenv any, funs any, globs any, stk any) any {
	if (cls == nil) {
		return alCons(true, stk)
	} else {
		cl := alHead(cls)
		if ((pairp(cl) == nil) || (xaAsmProperListP(cl) == nil)) {
			return nil
		} else {
			s1 := func() any { if alTruthy(xaO2TfCondKwP(alHead(cl), lex, funs, globs)) { return xaO2TfPushXs(alTail(cl), lex, tenv, sfenv, stk) }; return xaO2TfPushXs(cl, lex, tenv, sfenv, stk) }()
			return xaO2TfPushCond(alTail(cls), lex, tenv, sfenv, funs, globs, s1)
		}
	}
}

// Validates and pushes all `case` clause bodies onto the trap-free analysis stack.
func xaO2TfPushCase(cls any, lex any, tenv any, sfenv any, stk any) any {
	if (cls == nil) {
		return alCons(true, stk)
	} else {
		cl := alHead(cls)
		if ((pairp(cl) == nil) || (xaAsmProperListP(cl) == nil)) {
			return nil
		} else {
			return xaO2TfPushCase(alTail(cls), lex, tenv, sfenv, xaO2TfPushXs(alTail(cl), lex, tenv, sfenv, stk))
		}
	}
}

// Extends `(lex tenv sfenv)` across `let` bindings and queues initializers for trap-free verification.
func xaO2TfBindLet(bnds any, allb any, olex any, otenv any, osf any, nlex any, ntenv any, nsf any, tstate any, mset any, totalset any, globs any, stk any) any {
	if (bnds == nil) {
		return []any{true, nlex, ntenv, nsf, stk}
	} else {
		b0 := alHead(bnds)
		if ((pairp(b0) == nil) ||
			(xaAsmProperListP(b0) == nil) ||
			(pairp(alTail(b0)) == nil) ||
			(!(alTail(alTail(b0)) == nil)) ||
			(symbolp(xaMacBndVar(b0)) == nil)) {
			return nil
		} else {
			vn := alStr(xaMacBndVar(b0))
			rhs := nth(1, b0)
			ismut := (!(xaSbHasP(vn, mset) == nil))
			isdup := (xaO2BceCountBnd(allb, vn, 0) > 1)
			vt := func() any { if alTruthy(ismut) { return 0 }; return xaTypInferVal(rhs, otenv, tstate) }()
			vsf := func() any { if (alTruthy(ismut) || alTruthy(isdup)) { return nil }; return xaO2StrictFixnumP(rhs, osf, olex, otenv, tstate, totalset, globs) }()
			return xaO2TfBindLet(
				alTail(bnds),
				allb,
				olex,
				otenv,
				osf,
				xaAvlPut(vn, true, nlex),
				xaAvlPut(vn, vt, ntenv),
				xaAvlPut(vn, func() any { if alTruthy(vsf) { return true }; return nil }(), nsf),
				tstate,
				mset,
				totalset,
				globs,
				alCons([]any{rhs, olex, otenv, osf}, stk),
			)
		}
	}
}

// Sequentially extends `(lex tenv sfenv)` across `let*` bindings and queues initializers and body for
// trap-free verification.
func xaO2TfPushLetstar(bnds any, body any, lex any, tenv any, sfenv any, tstate any, mset any, totalset any, globs any, stk any) any {
	if (bnds == nil) {
		return alCons(true, xaO2TfPushXs(body, lex, tenv, sfenv, stk))
	} else {
		b0 := alHead(bnds)
		if ((pairp(b0) == nil) ||
			(xaAsmProperListP(b0) == nil) ||
			(pairp(alTail(b0)) == nil) ||
			(!(alTail(alTail(b0)) == nil)) ||
			(symbolp(xaMacBndVar(b0)) == nil)) {
			return nil
		} else {
			vn := alStr(xaMacBndVar(b0))
			rhs := nth(1, b0)
			ismut := (!(xaSbHasP(vn, mset) == nil))
			vt := func() any { if alTruthy(ismut) { return 0 }; return xaTypInferVal(rhs, tenv, tstate) }()
			vsf := func() any { if alTruthy(ismut) { return nil }; return xaO2StrictFixnumP(rhs, sfenv, lex, tenv, tstate, totalset, globs) }()
			return xaO2TfPushLetstar(
				alTail(bnds),
				body,
				xaAvlPut(vn, true, lex),
				xaAvlPut(vn, vt, tenv),
				xaAvlPut(vn, func() any { if alTruthy(vsf) { return true }; return nil }(), sfenv),
				tstate,
				mset,
				totalset,
				globs,
				alCons([]any{rhs, lex, tenv, sfenv}, stk),
			)
		}
	}
}

// Explicit-stack totality/trap-free verifier proving an expression cannot raise runtime errors or perform side effects.
func xaO2TfLoop(stk any, totalset any, tstate any, funs any, ftypes any, stypes any, globs any, mset any) any {
	if (stk == nil) {
		return true
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		expr := nth(0, top)
		lex := nth(1, top)
		tenv := nth(2, top)
		sfenv := nth(3, top)
		if ((expr == nil) || numberp(expr) || stringp(expr) || alEq(expr, true)) {
			return xaO2TfLoop(rem, totalset, tstate, funs, ftypes, stypes, globs, mset)
		} else if symbolp(expr) {
			nm := alStr(expr)
			if (alEqual(nm, "t") || alEqual(nm, "nil") || (!(xaSbHasP(nm, lex) == nil))) {
				return xaO2TfLoop(rem, totalset, tstate, funs, ftypes, stypes, globs, mset)
			} else {
				return nil
			}
		} else if ((pairp(expr) == nil) || (xaAsmProperListP(expr) == nil) || (symbolp(alHead(expr)) == nil)) {
			return nil
		} else {
			hn := alStr(alHead(expr))
			args := alTail(expr)
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				if (alEqual(hn, "quote") && ((pairp(args) == nil) || (!(alTail(args) == nil)))) {
					return nil
				} else {
					return xaO2TfLoop(rem, totalset, tstate, funs, ftypes, stypes, globs, mset)
				}
			} else if (alEqual(hn, "progn") || alEqual(hn, "and") || alEqual(hn, "or") || alEqual(hn, "values")) {
				return xaO2TfLoop(
					xaO2TfPushXs(args, lex, tenv, sfenv, rem),
					totalset,
					tstate,
					funs,
					ftypes,
					stypes,
					globs,
					mset,
				)
			} else if alEqual(hn, "if") {
				argc := xaListLen(args)
				if ((argc < 2) || (argc > 3)) {
					return nil
				} else {
					return xaO2TfLoop(
						xaO2TfPushXs(args, lex, tenv, sfenv, rem),
						totalset,
						tstate,
						funs,
						ftypes,
						stypes,
						globs,
						mset,
					)
				}
			} else if alEqual(hn, "cond") {
				cr := xaO2TfPushCond(args, lex, tenv, sfenv, funs, globs, rem)
				if (cr == nil) {
					return nil
				} else {
					return xaO2TfLoop(alTail(cr), totalset, tstate, funs, ftypes, stypes, globs, mset)
				}
			} else if alEqual(hn, "case") {
				if (pairp(args) == nil) {
					return nil
				} else {
					cr := xaO2TfPushCase(
						alTail(args),
						lex,
						tenv,
						sfenv,
						alCons([]any{alHead(args), lex, tenv, sfenv}, rem),
					)
					if (cr == nil) {
						return nil
					} else {
						return xaO2TfLoop(alTail(cr), totalset, tstate, funs, ftypes, stypes, globs, mset)
					}
				}
			} else if alEqual(hn, "let") {
				if ((pairp(args) == nil) || (xaAsmProperListP(alHead(args)) == nil)) {
					return nil
				} else {
					lr := xaO2TfBindLet(
						alHead(args),
						alHead(args),
						lex,
						tenv,
						sfenv,
						lex,
						tenv,
						sfenv,
						tstate,
						mset,
						totalset,
						globs,
						rem,
					)
					if (lr == nil) {
						return nil
					} else {
						return xaO2TfLoop(
							xaO2TfPushXs(alTail(args), nth(1, lr), nth(2, lr), nth(3, lr), nth(4, lr)),
							totalset,
							tstate,
							funs,
							ftypes,
							stypes,
							globs,
							mset,
						)
					}
				}
			} else if alEqual(hn, "let*") {
				if ((pairp(args) == nil) || (xaAsmProperListP(alHead(args)) == nil)) {
					return nil
				} else {
					lr := xaO2TfPushLetstar(
						alHead(args),
						alTail(args),
						lex,
						tenv,
						sfenv,
						tstate,
						mset,
						totalset,
						globs,
						rem,
					)
					if (lr == nil) {
						return nil
					} else {
						return xaO2TfLoop(alTail(lr), totalset, tstate, funs, ftypes, stypes, globs, mset)
					}
				}
			} else if alEqual(hn, "mv-let") {
				if ((pairp(args) == nil) ||
					(pairp(alTail(args)) == nil) ||
					(xaAsmProperListP(alHead(args)) == nil) ||
					(xaO2ScAllSymsP(alHead(args)) == nil)) {
					return nil
				} else {
					vars := alHead(args)
					nlex := xaSymSetAddList(vars, lex)
					ntenv := xaTypEnvShadow(vars, tenv)
					nsf := xaO2SfenvShadow(vars, sfenv)
					return xaO2TfLoop(
						alCons([]any{nth(1, args), lex, tenv, sfenv}, xaO2TfPushXs(alTail(alTail(args)), nlex, ntenv, nsf, rem)),
						totalset,
						tstate,
						funs,
						ftypes,
						stypes,
						globs,
						mset,
					)
				}
			} else if (alEqual(hn, "lambda") ||
				alEqual(hn, "funcall") ||
				alEqual(hn, "apply") ||
				alEqual(hn, "catch-return") ||
				alEqual(hn, "return-val") ||
				alEqual(hn, "with-arena") ||
				alEqual(hn, "__xa_while") ||
				alEqual(hn, "__xa_setq") ||
				alEqual(hn, "__xa_uniq") ||
				alTruthy(xaInternalOpNameP(hn))) {
				return nil
			} else if (!(xaSbHasP(hn, lex) == nil)) {
				return nil
			} else {
				frec := xaSbGetVal(hn, funs)
				argc := xaListLen(args)
				if (!(frec == nil)) {
					if ((totalset == nil) ||
						alEqual(hn, alHead(tstate)) ||
						(xaSbHasP(hn, totalset) == nil) ||
						(!(alEqual(argc, nth(1, frec))))) {
						return nil
					} else {
						fthit := xaSbGetVal(hn, ftypes)
						ptypes := func() any { if (fthit == nil) { return nil }; return alHead(fthit) }()
						if alTruthy(xaO2TfArgsMatchP(args, ptypes, sfenv, lex, tenv, tstate, totalset, globs)) {
							return xaO2TfLoop(
								xaO2TfPushXs(args, lex, tenv, sfenv, rem),
								totalset,
								tstate,
								funs,
								ftypes,
								stypes,
								globs,
								mset,
							)
						} else {
							return nil
						}
					}
				} else if ((xaO2ShadowedP(hn, lex) == nil) &&
					alTruthy(xaO2TfSafeBiP(hn, args, argc, sfenv, lex, tenv, tstate, totalset, globs))) {
					return xaO2TfLoop(
						xaO2TfPushXs(args, lex, tenv, sfenv, rem),
						totalset,
						tstate,
						funs,
						ftypes,
						stypes,
						globs,
						mset,
					)
				} else {
					return nil
				}
			}
		}
	}
}

// Entry point testing whether an expression is provably pure and trap-free (enabling DCE and CSE/LICM hoisting).
func xaO2TfPureInP(expr any, lex any, tenv any, sfenv any, mset any, ctxinfo any) any {
	if (ctxinfo == nil) {
		return xaO2TrapfreePureP(expr, lex)
	} else {
		curfn := nth(0, ctxinfo)
		funs := nth(1, ctxinfo)
		typtbl := nth(3, ctxinfo)
		totalset := xaNthSafe(4, ctxinfo)
		globs := xaNthSafe(7, ctxinfo)
		ftypes := func() any { if (typtbl == nil) { return nil }; return alHead(typtbl) }()
		stypes := func() any { if (typtbl == nil) { return nil }; return alHead(alTail(typtbl)) }()
		tstate := []any{curfn, ftypes, stypes, mset, alSym("sound"), funs}
		return xaO2TfLoop(
			[]any{[]any{expr, lex, tenv, sfenv}},
			totalset,
			tstate,
			funs,
			ftypes,
			stypes,
			globs,
			mset,
		)
	}
}

// Dominating Pure-Call & Pure-Read Common Subexpression Elimination (-O2 CSE)
// Checks whether a type is a non-generic unboxed raw-f64 or raw-i64 struct (which cannot be read via
// generic `vec-ref` CSE).
func xaO2CseRawStructP(tp any, typtbl any) any {
	if ((stringp(tp) == nil) || (typtbl == nil)) {
		return nil
	} else {
		stypes := alHead(alTail(typtbl))
		if ((stypes == nil) || alTruthy(xaTypStypesGenericP(tp, stypes))) {
			return nil
		} else {
			rec := xaTypStypesRec(tp, stypes)
			if ((rec == nil) || (alHead(rec) < 0)) {
				return nil
			} else {
				return alOr(xaTypAllF64FieldsP(alTail(rec)), func() any { return xaTypAllI64FieldsP(alTail(rec)) })
			}
		}
	}
}

// Checks whether a type is a boxed struct or ADT whose `vec-ref`/`at` reads are pure and safe for `-O2` CSE.
func xaO2CseBoxedStructOrAdtP(tp any, typtbl any) any {
	if ((stringp(tp) == nil) || (typtbl == nil)) {
		return nil
	} else {
		stypes := alHead(alTail(typtbl))
		if (stypes == nil) {
			return nil
		} else {
			rec := xaTypStypesRec(tp, stypes)
			if (!(rec == nil)) {
				if (alHead(rec) < 0) {
					return true
				} else {
					return (xaO2CseRawStructP(tp, typtbl) == nil)
				}
			} else {
				low := stringDowncase(tp)
				dkey := func() any {
					if ((alLen(low) >= 5) && alEqual(alSub(low, 0, 5), "data:")) {
						return low
					} else if ((alLen(low) >= 7) && alEqual(alSub(low, 0, 7), "struct:")) {
						return alCat("data:", alSub(low, 7, alLen(low)))
					} else {
						return alCat("data:", low)
					}
				}()
				return xaSbHasP(dkey, stypes)
			}
		}
	}
}

// Queries slot 8 of `ctxinfo` for whether the module defines any raw unboxed structs (conservative `t` if absent).
func xaO2CtxHasrawP(ctxinfo any) any {
	if (xaListLen(ctxinfo) < 9) {
		return true
	} else {
		return (!(xaNthSafe(8, ctxinfo) == nil))
	}
}

// Unary pure builtins (`*-len`, `car`/`cdr`, predicates, `fx-`) eligible for dominating `-O2` CSE.
func xaO2CseBi1P(hn any) any {
	return xaStrIn(
		hn,
		"len",
		"string-length",
		"vec-len",
		"i64-vec-len",
		"f64-vec-len",
		"f32-vec-len",
		"i32-vec-len",
		"u8-vec-len",
		"slice-len",
		"map-len",
		"car",
		"cdr",
		"cadr",
		"cddr",
		"caar",
		"cdar",
		"null",
		"not",
		"pairp",
		"symbolp",
		"stringp",
		"numberp",
		"vecp",
		"__xa_plain_vec_p",
		"mapp",
		"f64p",
		"slicep",
		"pidp",
		"fx-",
		"i64-vecp",
		"f64-vecp",
		"f32-vecp",
		"i32-vecp",
		"u8-vecp",
		"functionp",
		"futurep",
	)
}

// Binary pure builtins and container reads (`at`/`vec-ref` on boxed types, `map-get`, `fx*`, comparisons)
// eligible for `-O2` CSE.
func xaO2CseBi2P(hn any, args any, rtenv any, mset any, ctxinfo any) any {
	if alEqual(hn, "at") {
		t0 := xaO2RwInferTyp(alHead(args), rtenv, mset, ctxinfo)
		hasraw := xaO2CtxHasrawP(ctxinfo)
		return alOr(
			xaStrIn(t0, "str", "slice", "i32-vec", "u8-vec", "map"),
			func() any {
				return alOr(
					(alEqual(t0, "vec") && (hasraw == nil)),
					func() any {
						return xaO2CseBoxedStructOrAdtP(t0, nth(3, ctxinfo))
					},
				)
			},
		)
	} else if alEqual(hn, "vec-ref") {
		t0 := xaO2RwInferTyp(alHead(args), rtenv, mset, ctxinfo)
		hasraw := xaO2CtxHasrawP(ctxinfo)
		return alOr(
			(alEqual(t0, "vec") && (hasraw == nil)),
			func() any {
				return xaO2CseBoxedStructOrAdtP(t0, nth(3, ctxinfo))
			},
		)
	} else {
		return alOr(
			xaWordPure2P(hn),
			func() any {
				return xaStrIn(
					hn,
					"char-code-at",
					"byte",
					"i32-vec-ref",
					"u8-vec-ref",
					"map-get",
					"get",
					"map-has",
					"has",
					"fx+",
					"fx-",
					"fx*",
					"fx/",
					"fxmod",
					"fx<",
					"fx>",
					"fx<=",
					"fx>=",
					"fx=",
					"fxand",
					"fxor",
					"fxxor",
					"fxshl",
					"fxshr",
					"eq",
					"equal",
					"<",
					">",
					"<=",
					">=",
					"=",
					"bytes-skip-ws",
					"bytes-scan-atom",
					"bytes-u32-at",
					"bytes-crc32c",
					"bytes-find-html-special",
				)
			},
		)
	}
}

// Limits `-O2` CSE to scalar, pure non-allocating calls so a temporary cannot drop secondary values.
func xaO2CseOpOkP(opname any, args any, argc any, oshad any, rtenv any, mset any, ctxinfo any) any {
	if ((ctxinfo == nil) ||
		alTruthy(xaO2SpecialHeadP(opname)) ||
		alTruthy(xaO2NoncallHeadP(opname)) ||
		(!(xaSbHasP(opname, oshad) == nil))) {
		return nil
	} else {
		funs := nth(1, ctxinfo)
		frec := xaSbGetVal(opname, funs)
		if (!(frec == nil)) {
			if (!(alEqual(argc, nth(1, frec)))) {
				return nil
			} else if (xaO2FunsPureRawP(opname, funs, xaNthSafe(6, ctxinfo), xaNthSafe(7, ctxinfo), nth(2, ctxinfo)) == nil) {
				return nil
			} else {
				noalloc0 := xaNthSafe(5, ctxinfo)
				return alAnd(
					xaSbHasP(opname, noalloc0),
					func() any {
						return xaO2FunctionSingleRetP(opname, funs, nth(7, ctxinfo), xaNthSafe(9, ctxinfo))
					},
				)
			}
		} else if alTruthy(xaO2ShadowedP(opname, oshad)) {
			return nil
		} else {
			binfo := xaBuiltinInfo(opname)
			if (binfo == nil) {
				return nil
			} else {
				rng := xaBuiltinArityRange(opname, alHead(binfo))
				if ((argc < alHead(rng)) || ((alTail(rng) >= 0) && (argc > alTail(rng)))) {
					return nil
				} else if alEqual(argc, 1) {
					return xaO2CseBi1P(opname)
				} else if alEqual(argc, 2) {
					return xaO2CseBi2P(opname, args, rtenv, mset, ctxinfo)
				} else {
					return (alEqual(argc, 3) && alEqual(opname, "bytes-find-byte"))
				}
			}
		}
	}
}

// Validates that all arguments to a CSE candidate are unmutated lexical vars or simple literals and
// collects watched names.
func xaO2CseArgsInfo(args any, vname any, rtenv any, oshad any, mset any, globs any, watched any) any {
	if (args == nil) {
		return alCons(true, watched)
	} else {
		a := alHead(args)
		if ((a == nil) || stringp(a) || alTruthy(xaO2FixnumLitP(a))) {
			nw := func() any { if (a == nil) { return func() any { if (xaSbHasP("nil", oshad) == nil) { return alCons("nil", watched) }; return nil }() }; return watched }()
			if ((a == nil) && (!(xaSbHasP("nil", oshad) == nil))) {
				return nil
			} else {
				return xaO2CseArgsInfo(alTail(args), vname, rtenv, oshad, mset, globs, nw)
			}
		} else if symbolp(a) {
			nm := alStr(a)
			if alEqual(nm, "t") {
				if (!(xaSbHasP("t", oshad) == nil)) {
					return nil
				} else {
					return xaO2CseArgsInfo(alTail(args), vname, rtenv, oshad, mset, globs, alCons("t", watched))
				}
			} else if alEqual(nm, "nil") {
				if (!(xaSbHasP("nil", oshad) == nil)) {
					return nil
				} else {
					return xaO2CseArgsInfo(alTail(args), vname, rtenv, oshad, mset, globs, alCons("nil", watched))
				}
			} else if (alEqual(nm, vname) ||
				alTruthy(xaO2SpecialHeadP(nm)) ||
				alTruthy(xaO2NoncallHeadP(nm)) ||
				(!(xaSbHasP(nm, mset) == nil))) {
				return nil
			} else if ((xaSbHasP(nm, rtenv) == nil) || (!(xaSbGet(stringDowncase(nm), globs) == nil))) {
				return nil
			} else {
				return xaO2CseArgsInfo(alTail(args), vname, rtenv, oshad, mset, globs, alCons(nm, watched))
			}
		} else if (pairp(a) &&
			symbolp(alHead(a)) &&
			alEqual(alStr(alHead(a)), "quote") &&
			pairp(alTail(a)) &&
			(alTail(alTail(a)) == nil)) {
			qv := nth(1, a)
			if ((qv == nil) || symbolp(qv) || stringp(qv) || alTruthy(xaO2FixnumLitP(qv))) {
				return xaO2CseArgsInfo(alTail(args), vname, rtenv, oshad, mset, globs, watched)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Checks whether any sibling parallel `let` binding shadows one of a CSE candidate's watched names.
func xaO2CseOtherBindsP(watched any, allb any, idx any, cur any) any {
	if (watched == nil) {
		return nil
	} else if alTruthy(xaO2LetOtherBindsP(allb, idx, cur, alHead(watched))) {
		return true
	} else {
		return xaO2CseOtherBindsP(alTail(watched), allb, idx, cur)
	}
}

// Tests whether any variable or operator name in a CSE candidate's watched list is shadowed in `shad`.
func xaO2CseAnyShadP(watched any, shad any) any {
	if (watched == nil) {
		return nil
	} else if (!(xaSbHasP(alHead(watched), shad) == nil)) {
		return true
	} else {
		return xaO2CseAnyShadP(alTail(watched), shad)
	}
}

// Queues `let*` RHSs and body for CSE occurrence search, stopping once a sequential binding shadows a watched name.
func xaO2CsePushLetstar(bnds any, body any, shad any, stk any, watched any) any {
	if (bnds == nil) {
		return xaPushExprsWith(shad, stk, body)
	} else {
		b0 := alHead(bnds)
		s1 := alCons(alCons(nth(1, b0), shad), stk)
		nshad := xaAvlPut(alStr(xaMacBndVar(b0)), true, shad)
		if alTruthy(xaO2CseAnyShadP(watched, nshad)) {
			return s1
		} else {
			return xaO2CsePushLetstar(alTail(bnds), body, nshad, s1, watched)
		}
	}
}

// Explicit-stack scan checking whether a dominating CSE RHS expression recurs unshadowed in its scope.
func xaO2CseOccursLoop(stk any, rhs any, watched any) any {
	if (stk == nil) {
		return nil
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		expr := alHead(top)
		shad := alTail(top)
		if ((pairp(expr) == nil) || alTruthy(xaO2CseAnyShadP(watched, shad))) {
			return xaO2CseOccursLoop(rem, rhs, watched)
		} else if alTruthy(xaAstEqualP(expr, rhs)) {
			return true
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaO2CseOccursLoop(xaPushExprsWith(shad, rem, expr), rhs, watched)
			} else {
				hn := alStr(hd)
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaO2CseOccursLoop(rem, rhs, watched)
				} else if alEqual(hn, "let") {
					bnds := alHead(args)
					nshad := xaSymSetAddList(xaCapLetNames(bnds, nil), shad)
					s1 := xaPushLetRhss(bnds, shad, rem)
					s2 := func() any { if alTruthy(xaO2CseAnyShadP(watched, nshad)) { return s1 }; return xaPushExprsWith(nshad, s1, alTail(args)) }()
					return xaO2CseOccursLoop(s2, rhs, watched)
				} else if alEqual(hn, "let*") {
					return xaO2CseOccursLoop(
						xaO2CsePushLetstar(alHead(args), alTail(args), shad, rem, watched),
						rhs,
						watched,
					)
				} else if alEqual(hn, "mv-let") {
					nshad := xaSymSetAddList(alHead(args), shad)
					s1 := alCons(alCons(nth(1, args), shad), rem)
					s2 := func() any { if alTruthy(xaO2CseAnyShadP(watched, nshad)) { return s1 }; return xaPushExprsWith(nshad, s1, alTail(alTail(args))) }()
					return xaO2CseOccursLoop(s2, rhs, watched)
				} else if alEqual(hn, "lambda") {
					nshad := xaSymSetAddList(alHead(args), shad)
					s1 := func() any { if alTruthy(xaO2CseAnyShadP(watched, nshad)) { return rem }; return xaPushExprsWith(nshad, rem, alTail(args)) }()
					return xaO2CseOccursLoop(s1, rhs, watched)
				} else if alEqual(hn, "cond") {
					return xaO2CseOccursLoop(xaPushCondClauses(args, shad, rem), rhs, watched)
				} else if alEqual(hn, "case") {
					return xaO2CseOccursLoop(
						alCons(alCons(alHead(args), shad), xaPushCaseClauses(alTail(args), shad, rem)),
						rhs,
						watched,
					)
				} else if alEqual(hn, "__xa_setq") {
					return xaO2CseOccursLoop(
						func() any { if pairp(alTail(args)) { return alCons(alCons(nth(1, args), shad), rem) }; return rem }(),
						rhs,
						watched,
					)
				} else {
					return xaO2CseOccursLoop(xaPushExprsWith(shad, rem, args), rhs, watched)
				}
			}
		}
	}
}

// Explicit-stack CSE list rewriter replacing repeated pure expressions with their dominating binding variable.
func xaO2CseRwList(xs any, shad any, kstk any, rhs any, repl any, watched any) any {
	if (xs == nil) {
		return xaO2CseRwCont(nil, kstk, rhs, repl, watched)
	} else {
		return xaO2CseRwEval(
			alHead(xs),
			shad,
			alCons([]any{0, nil, alTail(xs), shad}, kstk),
			rhs,
			repl,
			watched,
		)
	}
}

// Explicit-stack CSE rewriter processing `case` clause bodies while skipping datum keys.
func xaO2CseRwClauses(cls any, shad any, kstk any, rhs any, repl any, watched any) any {
	if (cls == nil) {
		return xaO2CseRwCont(nil, kstk, rhs, repl, watched)
	} else {
		cl0 := alHead(cls)
		return xaO2CseRwList(
			alTail(cl0),
			shad,
			alCons([]any{4, nil, alTail(cls), alHead(cl0), shad}, kstk),
			rhs,
			repl,
			watched,
		)
	}
}

// Explicit-stack CSE rewriter for `let*` stopping substitution once any watched name is shadowed.
func xaO2CseRwLetstar(bnds any, body any, shad any, kstk any, rhs any, repl any, watched any) any {
	if (bnds == nil) {
		if alTruthy(xaO2CseAnyShadP(watched, shad)) {
			return xaO2CseRwCont(alCons(alSym("let*"), alCons(nil, body)), kstk, rhs, repl, watched)
		} else {
			return xaO2CseRwList(body, shad, alCons([]any{1, []any{alSym("let*"), nil}}, kstk), rhs, repl, watched)
		}
	} else {
		b0 := alHead(bnds)
		return xaO2CseRwEval(
			nth(1, b0),
			shad,
			alCons([]any{2, alSym("let*"), nil, alTail(bnds), body, alHead(b0), shad, true}, kstk),
			rhs,
			repl,
			watched,
		)
	}
}

// Explicit-stack `-O2` CSE rewriter substituting matching unshadowed subexpressions with the dominating
// variable `repl`.
func xaO2CseRwEval(expr any, shad any, kstk any, rhs any, repl any, watched any) any {
	if ((pairp(expr) == nil) || alTruthy(xaO2CseAnyShadP(watched, shad))) {
		return xaO2CseRwCont(expr, kstk, rhs, repl, watched)
	} else if alTruthy(xaAstEqualP(expr, rhs)) {
		return xaO2CseRwCont(repl, kstk, rhs, repl, watched)
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (symbolp(hd) == nil) {
			return xaO2CseRwList(expr, shad, kstk, rhs, repl, watched)
		} else {
			hn := alStr(hd)
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xaO2CseRwCont(expr, kstk, rhs, repl, watched)
			} else {
				return xaO2CseRwForm(hd, hn, args, shad, kstk, rhs, repl, watched)
			}
		}
	}
}

// Special-form dispatcher for `-O2` CSE rewriting maintaining shadow sets across `let*`, `mv-let`,
// `lambda`, and `case`.
func xaO2CseRwForm(hd any, hn any, args any, shad any, kstk any, rhs any, repl any, watched any) any {
	if alEqual(hn, "let") {
		bnds := alHead(args)
		if (bnds == nil) {
			return xaO2CseRwList(alTail(args), shad, alCons([]any{1, []any{hd, nil}}, kstk), rhs, repl, watched)
		} else {
			b0 := alHead(bnds)
			return xaO2CseRwEval(
				nth(1, b0),
				shad,
				alCons([]any{2, hd, nil, alTail(bnds), alTail(args), alHead(b0), shad, nil}, kstk),
				rhs,
				repl,
				watched,
			)
		}
	} else if alEqual(hn, "let*") {
		return xaO2CseRwLetstar(alHead(args), alTail(args), shad, kstk, rhs, repl, watched)
	} else if alEqual(hn, "cond") {
		if (args == nil) {
			return xaO2CseRwCont([]any{hd}, kstk, rhs, repl, watched)
		} else {
			return xaO2CseRwList(
				alHead(args),
				shad,
				alCons([]any{3, nil, alTail(args), shad}, alCons([]any{1, []any{hd}}, kstk)),
				rhs,
				repl,
				watched,
			)
		}
	} else if alEqual(hn, "case") {
		return xaO2CseRwEval(
			alHead(args),
			shad,
			alCons([]any{5, hd, alTail(args), shad}, kstk),
			rhs,
			repl,
			watched,
		)
	} else if alEqual(hn, "mv-let") {
		vars := alHead(args)
		nshad := xaSymSetAddList(vars, shad)
		return xaO2CseRwEval(
			nth(1, args),
			shad,
			alCons([]any{8, vars, alTail(alTail(args)), nshad}, kstk),
			rhs,
			repl,
			watched,
		)
	} else if alEqual(hn, "lambda") {
		nshad := xaSymSetAddList(alHead(args), shad)
		if alTruthy(xaO2CseAnyShadP(watched, nshad)) {
			return xaO2CseRwCont(alCons(hd, args), kstk, rhs, repl, watched)
		} else {
			return xaO2CseRwList(
				alTail(args),
				nshad,
				alCons([]any{1, []any{hd, alHead(args)}}, kstk),
				rhs,
				repl,
				watched,
			)
		}
	} else if alEqual(hn, "__xa_setq") {
		return xaO2CseRwList(
			alTail(args),
			shad,
			alCons([]any{1, []any{hd, alHead(args)}}, kstk),
			rhs,
			repl,
			watched,
		)
	} else {
		return xaO2CseRwList(args, shad, alCons([]any{1, []any{hd}}, kstk), rhs, repl, watched)
	}
}

// Continuation machine for `xa-o2-cse-rw-eval` rebuilding rewritten ASTs after CSE substitution.
func xaO2CseRwCont(val any, kstk any, rhs any, repl any, watched any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaO2CseRwCont(reverse(ndone), rem, rhs, repl, watched)
			} else {
				return xaO2CseRwEval(
					alHead(todo),
					nth(3, fr),
					alCons([]any{0, ndone, alTail(todo), nth(3, fr)}, rem),
					rhs,
					repl,
					watched,
				)
			}
		} else if alEqual(kind, 1) {
			return xaO2CseRwCont(xaAppendFast(nth(1, fr), val), rem, rhs, repl, watched)
		} else if alEqual(kind, 2) {
			hd := nth(1, fr)
			vsym := nth(5, fr)
			ndone := alCons([]any{vsym, val}, nth(2, fr))
			btodo := nth(3, fr)
			body := nth(4, fr)
			cshad := nth(6, fr)
			isstar := nth(7, fr)
			nshad := func() any { if alTruthy(isstar) { return xaAvlPut(alStr(xaMacBndVar([]any{vsym, nil})), true, cshad) }; return cshad }()
			if (btodo == nil) {
				rbnds := reverse(ndone)
				fshad := func() any { if alTruthy(isstar) { return nshad }; return xaSymSetAddList(xaCapLetNames(rbnds, nil), cshad) }()
				if alTruthy(xaO2CseAnyShadP(watched, fshad)) {
					return xaO2CseRwCont(alCons(hd, alCons(rbnds, body)), rem, rhs, repl, watched)
				} else {
					return xaO2CseRwList(body, fshad, alCons([]any{1, []any{hd, rbnds}}, rem), rhs, repl, watched)
				}
			} else {
				bn := alHead(btodo)
				return xaO2CseRwEval(
					nth(1, bn),
					nshad,
					alCons([]any{2, hd, ndone, alTail(btodo), body, alHead(bn), nshad, isstar}, rem),
					rhs,
					repl,
					watched,
				)
			}
		} else if alEqual(kind, 3) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaO2CseRwCont(reverse(ndone), rem, rhs, repl, watched)
			} else {
				return xaO2CseRwList(
					alHead(todo),
					nth(3, fr),
					alCons([]any{3, ndone, alTail(todo), nth(3, fr)}, rem),
					rhs,
					repl,
					watched,
				)
			}
		} else if alEqual(kind, 4) {
			ncl := alCons(nth(3, fr), val)
			ndone := alCons(ncl, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaO2CseRwCont(reverse(ndone), rem, rhs, repl, watched)
			} else {
				nxt := alHead(todo)
				return xaO2CseRwList(
					alTail(nxt),
					nth(4, fr),
					alCons([]any{4, ndone, alTail(todo), alHead(nxt), nth(4, fr)}, rem),
					rhs,
					repl,
					watched,
				)
			}
		} else if alEqual(kind, 5) {
			return xaO2CseRwClauses(
				nth(2, fr),
				nth(3, fr),
				alCons([]any{1, []any{nth(1, fr), val}}, rem),
				rhs,
				repl,
				watched,
			)
		} else {
			vars := nth(1, fr)
			body := nth(2, fr)
			nshad := nth(3, fr)
			if alTruthy(xaO2CseAnyShadP(watched, nshad)) {
				return xaO2CseRwCont(alCons(alSym("mv-let"), alCons(vars, alCons(val, body))), rem, rhs, repl, watched)
			} else {
				return xaO2CseRwList(
					body,
					nshad,
					alCons([]any{1, []any{alSym("mv-let"), vars, val}}, rem),
					rhs,
					repl,
					watched,
				)
			}
		}
	}
}

// Collect RHS expressions of binding list `bnds` (each `(var rhs)` or `((var : T) rhs)`), prepending onto `acc`.
// local
func xaO2CseBndRhses(bnds any, acc any) any {
	if (bnds == nil) {
		return acc
	} else {
		b := alHead(bnds)
		return xaO2CseBndRhses(
			alTail(bnds),
			func() any { if (pairp(b) && pairp(alTail(b))) { return alCons(nth(1, b), acc) }; return acc }(),
		)
	}
}

// Collect RHS expressions of parallel-`let` sibling bindings evaluated strictly after index `idx`.
// local
func xaO2CseLaterRhses(allb any, idx any, cur any, acc any) any {
	if (allb == nil) {
		return reverse(acc)
	} else {
		b := alHead(allb)
		return xaO2CseLaterRhses(
			alTail(allb),
			idx,
			alWrap((cur + 1)),
			func() any { if ((cur > idx) && pairp(b) && pairp(alTail(b))) { return alCons(nth(1, b), acc) }; return acc }(),
		)
	}
}

// Collect expression lists from `cond` clauses onto `acc` without treating clause heads as call symbols.
// local
func xaO2CseCondExprs(clauses any, acc any) any {
	if (clauses == nil) {
		return acc
	} else {
		cl := alHead(clauses)
		return xaO2CseCondExprs(
			alTail(clauses),
			func() any { if pairp(cl) { return xaRevPrepend(cl, acc) }; return acc }(),
		)
	}
}

// Collect body expressions from `case` clauses onto `acc` without treating datum lists as calls.
// local
func xaO2CseCaseExprs(clauses any, acc any) any {
	if (clauses == nil) {
		return acc
	} else {
		cl := alHead(clauses)
		return xaO2CseCaseExprs(
			alTail(clauses),
			func() any { if (pairp(cl) && pairp(alTail(cl))) { return xaRevPrepend(alTail(cl), acc) }; return acc }(),
		)
	}
}

// Explicit-stack check returning `t` when `stk` contains any `!ffi`, `extern-c`, indirect, or impure user call that
// could alter external host state (such as revoking an `ext-bytes` mapping), invalidating pure user-fn CSE.
// local
func xaO2CseScopeHasFfiP(stk any, funs any, ctxinfo any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (pairp(x) == nil) {
			return xaO2CseScopeHasFfiP(rem, funs, ctxinfo)
		} else if (symbolp(alHead(x)) &&
			(alEqual(alStr(alHead(x)), "quote") || alEqual(alStr(alHead(x)), "__xa_vec_lit"))) {
			return xaO2CseScopeHasFfiP(rem, funs, ctxinfo)
		} else if symbolp(alHead(x)) {
			hn := alStr(alHead(x))
			cap_2 := xaOpRequiredCap(hn)
			frec := xaSbGetVal(hn, funs)
			if (alEqual(hn, "let") || alEqual(hn, "let*")) {
				bnds := func() any { if pairp(alTail(x)) { return nth(1, x) }; return nil }()
				body := func() any { if pairp(alTail(x)) { return alTail(alTail(x)) }; return nil }()
				return xaO2CseScopeHasFfiP(xaO2CseBndRhses(bnds, xaRevPrepend(body, rem)), funs, ctxinfo)
			} else if alEqual(hn, "mv-let") {
				rhs := func() any { if (pairp(alTail(x)) && pairp(alTail(alTail(x)))) { return nth(2, x) }; return nil }()
				body := func() any { if (pairp(alTail(x)) && pairp(alTail(alTail(x)))) { return alTail(alTail(alTail(x))) }; return nil }()
				return xaO2CseScopeHasFfiP(alCons(rhs, xaRevPrepend(body, rem)), funs, ctxinfo)
			} else if alEqual(hn, "cond") {
				return xaO2CseScopeHasFfiP(xaO2CseCondExprs(alTail(x), rem), funs, ctxinfo)
			} else if alEqual(hn, "case") {
				scr := func() any { if pairp(alTail(x)) { return nth(1, x) }; return nil }()
				cls := func() any { if pairp(alTail(x)) { return alTail(alTail(x)) }; return nil }()
				return xaO2CseScopeHasFfiP(alCons(scr, xaO2CseCaseExprs(cls, rem)), funs, ctxinfo)
			} else if (alEqual(hn, "lambda") || alEqual(hn, "fn")) {
				body := func() any { if pairp(alTail(x)) { return alTail(alTail(x)) }; return nil }()
				return xaO2CseScopeHasFfiP(xaRevPrepend(body, rem), funs, ctxinfo)
			} else if alEqual(hn, "set!") {
				val := func() any { if (pairp(alTail(x)) && pairp(alTail(alTail(x)))) { return nth(2, x) }; return nil }()
				return xaO2CseScopeHasFfiP(alCons(val, rem), funs, ctxinfo)
			} else if (alEqual(hn, "funcall") || alEqual(hn, "apply")) {
				return true
			} else if (alEqual(cap_2, "ffi") || alEqual(cap_2, "io+ffi")) {
				return true
			} else if ((!(frec == nil)) &&
				(xaO2FunsPureRawP(hn, funs, xaNthSafe(6, ctxinfo), xaNthSafe(7, ctxinfo), nth(2, ctxinfo)) == nil)) {
				return true
			} else if ((frec == nil) &&
				(xaO2SpecialHeadP(hn) == nil) &&
				(xaO2NoncallHeadP(hn) == nil) &&
				(xaBuiltinInfo(hn) == nil)) {
				return true
			} else {
				return xaO2CseScopeHasFfiP(xaRevPrepend(alTail(x), rem), funs, ctxinfo)
			}
		} else {
			return xaO2CseScopeHasFfiP(xaRevPrepend(x, rem), funs, ctxinfo)
		}
	}
}

// Attempts dominating CSE for one `let`/`let*` binding: checks eligibility, verifies recurrence, and
// rewrites the scope.
func xaO2TryCseIn(vname any, rhs any, scope any, allb any, idx any, isstar any, oshad any, rtenv any, mset any, globs any, ctxinfo any) any {
	if (alEqual(vname, "nil") ||
		alEqual(vname, "t") ||
		(!(xaSbHasP(vname, mset) == nil)) ||
		(!(xaSbGet(stringDowncase(vname), globs) == nil))) {
		return nil
	} else if ((pairp(rhs) == nil) || (symbolp(alHead(rhs)) == nil)) {
		return nil
	} else {
		opname := alStr(alHead(rhs))
		args := alTail(rhs)
		argc := xaListLen(args)
		if (alEqual(opname, vname) ||
			(xaO2CseOpOkP(opname, args, argc, oshad, rtenv, mset, ctxinfo) == nil)) {
			return nil
		} else {
			ai := xaO2CseArgsInfo(args, vname, rtenv, oshad, mset, globs, []any{vname, opname})
			if (ai == nil) {
				return nil
			} else {
				watched := alTail(ai)
				if ((isstar == nil) && alTruthy(xaO2CseOtherBindsP(watched, allb, idx, 0))) {
					return nil
				} else if ((!(ctxinfo == nil)) &&
					(!(xaSbGetVal(opname, nth(1, ctxinfo)) == nil)) &&
					alTruthy(func() any {
						chk := func() any { if (isstar == nil) { return xaAppendFast(xaO2CseLaterRhses(allb, idx, 0, nil), scope) }; return scope }()
						return xaO2CseScopeHasFfiP(chk, nth(1, ctxinfo), ctxinfo)
					}())) {
					return nil
				} else if alTruthy(xaO2CseOccursLoop(xaPushExprsWith(nil, nil, scope), rhs, watched)) {
					return xaO2CseRwList(scope, nil, nil, rhs, alSym(vname), watched)
				} else {
					return nil
				}
			}
		}
	}
}

// Tests whether a binding RHS is a cheap constant (nil, fixnum, quoted sym) or unmutated lexical var safe
// for copy propagation.
func xaO2CopyPropRhsP(rhs any, vname any, mset any, globs any, tshad any, lex any) any {
	if (rhs == nil) {
		return true
	} else if alTruthy(xaO2FixnumLitP(rhs)) {
		return true
	} else if (pairp(rhs) &&
		symbolp(alHead(rhs)) &&
		alEqual(alStr(alHead(rhs)), "quote") &&
		pairp(alTail(rhs)) &&
		(alTail(alTail(rhs)) == nil) &&
		symbolp(nth(1, rhs))) {
		return true
	} else if symbolp(rhs) {
		yn := alStr(rhs)
		if (alEqual(yn, "nil") || (alEqual(yn, "t") && (tshad == nil))) {
			return true
		} else if (alEqual(yn, vname) || alTruthy(xaO2SpecialHeadP(yn))) {
			return nil
		} else {
			return ((xaSbHasP(yn, mset) == nil) &&
				(xaSbGet(stringDowncase(yn), globs) == nil) &&
				(!(xaSbHasP(yn, lex) == nil)))
		}
	} else {
		return nil
	}
}

// Recognizes core special-form heads that cannot be treated as ordinary variables or call targets in `-O2` rewrites.
func xaO2SpecialHeadP(hn any) any {
	return xaStrIn(
		hn,
		"if",
		"and",
		"or",
		"progn",
		"__xa_while",
		"catch-return",
		"return-val",
		"values",
		"with-arena",
		"let",
		"let*",
		"cond",
		"case",
		"mv-let",
		"lambda",
		"__xa_setq",
		"quote",
		"__xa_vec_lit",
		"__xa_uniq",
	)
}

// Extracts the variable name of a symbol copy-prop RHS (returning nil for `nil` or non-symbols) for capture checking.
func xaO2CopyPropSymName(rhs any) any {
	if symbolp(rhs) {
		yn := alStr(rhs)
		if alEqual(yn, "nil") {
			return nil
		} else {
			return yn
		}
	} else {
		return nil
	}
}

// Names the `-O2` rewriter must never copy-propagate (ctxinfo slot 10): the function's `!T` parameters (from `utbl`)
// and every `let`/`let*` binder initialized by a `(__xa_uniq base ...)` cast anywhere in its body (by name).
func xaO2FnUniqNames(fn any, params any, body any, utbl any) any {
	uhit := func() any { if (utbl == nil) { return nil }; return xaUqUtblGet(fn, utbl) }()
	pu := func() any { if ((uhit == nil) || (alTail(uhit) == nil)) { return nil }; return alHead(alTail(uhit)) }()
	return xaO2UniqBindersLoop([]any{body}, xaO2UniqParamNames(params, pu, nil))
}

// Adds every parameter whose `utbl` uniqueness slot is non-nil to the unique-name set.
func xaO2UniqParamNames(params any, pu any, acc any) any {
	if ((params == nil) || (pu == nil)) {
		return acc
	} else {
		return xaO2UniqParamNames(
			alTail(params),
			alTail(pu),
			func() any { if (alHead(pu) == nil) { return acc }; return xaAvlPut(alStr(alHead(params)), true, acc) }(),
		)
	}
}

// Recognize a compiler-internal `(__xa_uniq ...)` wrapper marking a uniquely owned FBIP value.
func xaUqWrapP(expr any) any {
	return (pairp(expr) &&
		symbolp(alHead(expr)) &&
		alEqual(alStr(alHead(expr)), "__xa_uniq") &&
		pairp(alTail(expr)) &&
		pairp(alTail(alTail(expr))))
}

// Adds the binders of a `let`/`let*` binding list whose initializer is a `(__xa_uniq <base> ...)` cast.
func xaO2UniqBndsAdd(bnds any, acc any) any {
	if (pairp(bnds) == nil) {
		return acc
	} else {
		b := alHead(bnds)
		return xaO2UniqBndsAdd(
			alTail(bnds),
			func() any {
				if (pairp(b) &&
					pairp(alTail(b)) &&
					alTruthy(xaUqWrapP(nth(1, b))) &&
					(!(nth(1, nth(1, b)) == nil))) {
					return xaAvlPut(alStr(xaMacBndVar(b)), true, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Explicit-stack walk collecting every unique (`__xa_uniq`-initialized) `let`/`let*` binder in a function body.
func xaO2UniqBindersLoop(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (pairp(x) == nil) {
			return xaO2UniqBindersLoop(rem, acc)
		} else if (symbolp(alHead(x)) &&
			(alEqual(alStr(alHead(x)), "quote") || alEqual(alStr(alHead(x)), "__xa_vec_lit"))) {
			return xaO2UniqBindersLoop(rem, acc)
		} else if (symbolp(alHead(x)) &&
			(alEqual(alStr(alHead(x)), "let") || alEqual(alStr(alHead(x)), "let*")) &&
			pairp(alTail(x))) {
			return xaO2UniqBindersLoop(
				alCons(alHead(alTail(x)), alCons(alTail(alTail(x)), rem)),
				xaO2UniqBndsAdd(alHead(alTail(x)), acc),
			)
		} else {
			return xaO2UniqBindersLoop(alCons(alHead(x), alCons(alTail(x), rem)), acc)
		}
	}
}

// Copy-propagating a unique variable would let every later use of its shared alias reach the consumed `!T`
// value, which codegen still updates in place (`rt_fbip_*`), so such bindings are kept as real copies.
func xaO2UniqSymP(rhs any, ctxinfo any) any {
	return alAnd(
		symbolp(rhs),
		func() any {
			return func() any {
				uset := xaNthSafe(10, ctxinfo)
				return ((!(uset == nil)) && (!(xaSbHasP(alStr(rhs), uset) == nil)))
			}()
		},
	)
}

// Explicit-stack check ensuring a copy-propagated symbol `yn` is never shadowed or mutated inside the target scope.
func xaO2VarNotBoundLoop(stk any, yn any) any {
	if (stk == nil) {
		return true
	} else {
		expr := alHead(stk)
		rem := alTail(stk)
		if (pairp(expr) == nil) {
			return xaO2VarNotBoundLoop(rem, yn)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaO2VarNotBoundLoop(xaRevPrepend(expr, rem), yn)
			} else {
				hn := alStr(hd)
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaO2VarNotBoundLoop(rem, yn)
				} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
					if alTruthy(xaEuvBndsHasP(alHead(args), yn)) {
						return nil
					} else {
						return xaO2VarNotBoundLoop(xaRevPrepend(alTail(args), xaPushMcRhss(alHead(args), rem)), yn)
					}
				} else if alEqual(hn, "mv-let") {
					if alTruthy(xaEuvSymInListP(alHead(args), yn)) {
						return nil
					} else {
						return xaO2VarNotBoundLoop(alCons(nth(1, args), xaRevPrepend(alTail(alTail(args)), rem)), yn)
					}
				} else if alEqual(hn, "lambda") {
					if alTruthy(xaEuvSymInListP(alHead(args), yn)) {
						return nil
					} else {
						return xaO2VarNotBoundLoop(xaRevPrepend(alTail(args), rem), yn)
					}
				} else if alEqual(hn, "cond") {
					return xaO2VarNotBoundLoop(xaLeafCondPush(args, rem), yn)
				} else if alEqual(hn, "case") {
					return xaO2VarNotBoundLoop(alCons(alHead(args), xaRefScanPushCase(alTail(args), rem)), yn)
				} else if alEqual(hn, "__xa_setq") {
					if (pairp(args) && symbolp(alHead(args)) && alEqual(alStr(alHead(args)), yn)) {
						return nil
					} else {
						return xaO2VarNotBoundLoop(
							func() any { if pairp(alTail(args)) { return alCons(nth(1, args), rem) }; return rem }(),
							yn,
						)
					}
				} else {
					return xaO2VarNotBoundLoop(xaRevPrepend(args, rem), yn)
				}
			}
		}
	}
}

// Capture-avoidance guard verifying `yn` is neither rebound nor assigned anywhere in `exprs`.
func xaO2VarNotBoundInP(exprs any, yn any) any {
	return xaO2VarNotBoundLoop(exprs, yn)
}

// Explicit-stack list substitution helper for `-O2` copy propagation.
func xaO2SubstList(xs any, shad any, kstk any, vname any, repl any) any {
	if (xs == nil) {
		return xaO2SubstCont(nil, kstk, vname, repl)
	} else {
		return xaO2SubstEval(alHead(xs), shad, alCons([]any{0, nil, alTail(xs), shad}, kstk), vname, repl)
	}
}

// Explicit-stack substitution helper rewriting `case` clause bodies during `-O2` copy propagation.
func xaO2SubstClauses(cls any, shad any, kstk any, vname any, repl any) any {
	if (cls == nil) {
		return xaO2SubstCont(nil, kstk, vname, repl)
	} else {
		cl0 := alHead(cls)
		return xaO2SubstList(
			alTail(cl0),
			shad,
			alCons([]any{4, nil, alTail(cls), alHead(cl0), shad}, kstk),
			vname,
			repl,
		)
	}
}

// Explicit-stack `let*` substitution helper tracking sequential shadowing during `-O2` copy propagation.
func xaO2SubstLetstar(bnds any, body any, shad any, kstk any, vname any, repl any) any {
	if (bnds == nil) {
		return xaO2SubstList(body, shad, alCons([]any{1, []any{alSym("let*"), nil}}, kstk), vname, repl)
	} else {
		b0 := alHead(bnds)
		return xaO2SubstEval(
			nth(1, b0),
			shad,
			alCons([]any{2, alSym("let*"), nil, alTail(bnds), body, alHead(b0), shad, true}, kstk),
			vname,
			repl,
		)
	}
}

// Explicit-stack capture-avoiding variable substitution engine replacing unshadowed `vname` with `repl`.
func xaO2SubstEval(expr any, shad any, kstk any, vname any, repl any) any {
	if symbolp(expr) {
		if (alEqual(alStr(expr), vname) && (xaSbHasP(vname, shad) == nil)) {
			return xaO2SubstCont(repl, kstk, vname, repl)
		} else {
			return xaO2SubstCont(expr, kstk, vname, repl)
		}
	} else if (pairp(expr) == nil) {
		return xaO2SubstCont(expr, kstk, vname, repl)
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (symbolp(hd) == nil) {
			return xaO2SubstList(expr, shad, kstk, vname, repl)
		} else {
			hn := alStr(hd)
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xaO2SubstCont(expr, kstk, vname, repl)
			} else {
				return xaO2SubstForm(hd, hn, args, shad, kstk, vname, repl)
			}
		}
	}
}

// Identifies control/internal heads (`if`, `progn`, `and`, `or`, `__xa_*`) that are never substituted as
// call-position variables.
func xaO2NoncallHeadP(hn any) any {
	return alOr(
		xaStrIn(
			hn,
			"if",
			"progn",
			"and",
			"or",
			"__xa_while",
			"values",
			"with-arena",
			"catch-return",
			"return-val",
		),
		func() any {
			return xaInternalOpNameP(hn)
		},
	)
}

// Special-form dispatcher for `-O2` substitution; wraps call-head variable replacements in `(progn repl)`
// to preserve call syntax.
func xaO2SubstForm(hd any, hn any, args any, shad any, kstk any, vname any, repl any) any {
	if alEqual(hn, "let") {
		bnds := alHead(args)
		if (bnds == nil) {
			return xaO2SubstList(alTail(args), shad, alCons([]any{1, []any{hd, nil}}, kstk), vname, repl)
		} else {
			b0 := alHead(bnds)
			return xaO2SubstEval(
				nth(1, b0),
				shad,
				alCons([]any{2, hd, nil, alTail(bnds), alTail(args), alHead(b0), shad, nil}, kstk),
				vname,
				repl,
			)
		}
	} else if alEqual(hn, "let*") {
		return xaO2SubstLetstar(alHead(args), alTail(args), shad, kstk, vname, repl)
	} else if alEqual(hn, "cond") {
		if (args == nil) {
			return xaO2SubstCont([]any{hd}, kstk, vname, repl)
		} else {
			return xaO2SubstList(
				alHead(args),
				shad,
				alCons([]any{3, nil, alTail(args), shad}, alCons([]any{1, []any{hd}}, kstk)),
				vname,
				repl,
			)
		}
	} else if alEqual(hn, "case") {
		return xaO2SubstEval(alHead(args), shad, alCons([]any{5, hd, alTail(args), shad}, kstk), vname, repl)
	} else if alEqual(hn, "mv-let") {
		vars := alHead(args)
		nshad := xaSymSetAddList(vars, shad)
		return xaO2SubstEval(
			nth(1, args),
			shad,
			alCons([]any{8, vars, alTail(alTail(args)), nshad}, kstk),
			vname,
			repl,
		)
	} else if alEqual(hn, "lambda") {
		nshad := xaSymSetAddList(alHead(args), shad)
		return xaO2SubstList(alTail(args), nshad, alCons([]any{1, []any{hd, alHead(args)}}, kstk), vname, repl)
	} else if alEqual(hn, "__xa_setq") {
		return xaO2SubstList(alTail(args), shad, alCons([]any{1, []any{hd, alHead(args)}}, kstk), vname, repl)
	} else {
		operator := func() any {
			if (alEqual(hn, vname) &&
				(xaSbHasP(hn, shad) == nil) &&
				(xaO2SpecialHeadP(hn) == nil) &&
				(xaO2NoncallHeadP(hn) == nil)) {
				return []any{alSym("progn"), repl}
			} else {
				return hd
			}
		}()
		return xaO2SubstList(args, shad, alCons([]any{1, []any{operator}}, kstk), vname, repl)
	}
}

// Continuation handler for `xa-o2-subst-eval` rebuilding substituted lists, bindings, and clauses.
func xaO2SubstCont(val any, kstk any, vname any, repl any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaO2SubstCont(reverse(ndone), rem, vname, repl)
			} else {
				return xaO2SubstEval(
					alHead(todo),
					nth(3, fr),
					alCons([]any{0, ndone, alTail(todo), nth(3, fr)}, rem),
					vname,
					repl,
				)
			}
		} else if alEqual(kind, 1) {
			return xaO2SubstCont(xaAppendFast(nth(1, fr), val), rem, vname, repl)
		} else if alEqual(kind, 2) {
			hd := nth(1, fr)
			vsym := nth(5, fr)
			ndone := alCons([]any{vsym, val}, nth(2, fr))
			btodo := nth(3, fr)
			body := nth(4, fr)
			cshad := nth(6, fr)
			isstar := nth(7, fr)
			nshad := func() any { if alTruthy(isstar) { return xaAvlPut(alStr(vsym), true, cshad) }; return cshad }()
			if (btodo == nil) {
				rbnds := reverse(ndone)
				fshad := func() any { if alTruthy(isstar) { return nshad }; return xaSymSetAddList(xaLetBindNames(rbnds, nil), cshad) }()
				return xaO2SubstList(body, fshad, alCons([]any{1, []any{hd, rbnds}}, rem), vname, repl)
			} else {
				bn := alHead(btodo)
				return xaO2SubstEval(
					nth(1, bn),
					nshad,
					alCons([]any{2, hd, ndone, alTail(btodo), body, alHead(bn), nshad, isstar}, rem),
					vname,
					repl,
				)
			}
		} else if alEqual(kind, 3) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaO2SubstCont(reverse(ndone), rem, vname, repl)
			} else {
				return xaO2SubstList(
					alHead(todo),
					nth(3, fr),
					alCons([]any{3, ndone, alTail(todo), nth(3, fr)}, rem),
					vname,
					repl,
				)
			}
		} else if alEqual(kind, 4) {
			ncl := alCons(nth(3, fr), val)
			ndone := alCons(ncl, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaO2SubstCont(reverse(ndone), rem, vname, repl)
			} else {
				nxt := alHead(todo)
				return xaO2SubstList(
					alTail(nxt),
					nth(4, fr),
					alCons([]any{4, ndone, alTail(todo), alHead(nxt), nth(4, fr)}, rem),
					vname,
					repl,
				)
			}
		} else if alEqual(kind, 5) {
			return xaO2SubstClauses(
				nth(2, fr),
				nth(3, fr),
				alCons([]any{1, []any{nth(1, fr), val}}, rem),
				vname,
				repl,
			)
		} else {
			return xaO2SubstList(
				nth(2, fr),
				nth(3, fr),
				alCons([]any{1, []any{alSym("mv-let"), nth(1, fr), val}}, rem),
				vname,
				repl,
			)
		}
	}
}

// Top-level entry point substituting `vname -> repl` across a list of expressions.
func xaO2SubstExprs(exprs any, vname any, repl any) any {
	return xaO2SubstList(exprs, nil, nil, vname, repl)
}

// Tests whether a binding list introduces a binding for `nm`.
func xaO2BndNamesHasP(bnds any, nm any) any {
	if (bnds == nil) {
		return nil
	} else if alEqual(alStr(xaMacBndVar(alHead(bnds))), nm) {
		return true
	} else {
		return xaO2BndNamesHasP(alTail(bnds), nm)
	}
}

// Attempts `-O2` copy/constant propagation for a single parallel `let` binding, respecting shadowing and mutation.
func xaO2TryCopyPropLet(vname any, rhs any, allb any, idx any, body any, mset any, globs any, tshad any, lex any) any {
	if ((!(xaSbHasP(vname, mset) == nil)) || alTruthy(xaO2LetOtherBindsP(allb, idx, 0, vname))) {
		return nil
	} else if (xaO2CopyPropRhsP(rhs, vname, mset, globs, tshad, lex) == nil) {
		return nil
	} else {
		yn := xaO2CopyPropSymName(rhs)
		if ((yn == nil) ||
			((xaO2LetOtherBindsP(allb, idx, 0, yn) == nil) && alTruthy(xaO2VarNotBoundInP(body, yn)))) {
			return alCons(true, xaO2SubstExprs(body, vname, rhs))
		} else {
			return nil
		}
	}
}

// Attempts `-O2` copy/constant propagation for a `let*` binding into its remaining bindings and body.
func xaO2TryCopyPropLetstar(vname any, rhs any, scope any, mset any, globs any, tshad any, lex any) any {
	if (!(xaSbHasP(vname, mset) == nil)) {
		return nil
	} else if (xaO2CopyPropRhsP(rhs, vname, mset, globs, tshad, lex) == nil) {
		return nil
	} else {
		yn := xaO2CopyPropSymName(rhs)
		if ((yn == nil) || alTruthy(xaO2VarNotBoundInP(scope, yn))) {
			return alCons(true, xaO2SubstExprs(scope, vname, rhs))
		} else {
			return nil
		}
	}
}

// Verifies every binding RHS in a list satisfies `xa-o2-trapfree-pure-p`.
func xaO2AllTrapfreePureRhssP(bnds any, shad any) any {
	if (bnds == nil) {
		return true
	} else {
		b := alHead(bnds)
		if (pairp(b) && pairp(alTail(b)) && alTruthy(xaO2TrapfreePureP(nth(1, b), shad))) {
			return xaO2AllTrapfreePureRhssP(alTail(bnds), shad)
		} else {
			return nil
		}
	}
}

// Attempts `-O2` slice deforestation/sinking for `(v (slice s i j))`, prepending `__xa_slice_chk` unless
// all paths check bounds.
func xaO2TrySinkSlice(vname any, rhs any, scope any, mset any, globs any, rhsShad any, bodyShad any) any {
	if (!(xaO2ShadowedP("slice", rhsShad) == nil)) {
		return nil
	} else {
		sl := xaO2SliceCallP(rhs)
		if (sl == nil) {
			return nil
		} else {
			s := nth(0, sl)
			i := nth(1, sl)
			j := nth(2, sl)
			if (alTruthy(xaO2SimpleImmP(s, vname, mset, globs, rhsShad)) &&
				alTruthy(xaO2SimpleImmP(i, vname, mset, globs, rhsShad)) &&
				alTruthy(xaO2SimpleImmP(j, vname, mset, globs, rhsShad))) {
				sn := xaO2ImmName(s)
				in := xaO2ImmName(i)
				jn := xaO2ImmName(j)
				shads := alCons(nil, xaAvlPut(vname, true, bodyShad))
				sc := xaO2ScSeq(scope, alCons(0, 1), shads, nil, nil, nil, nil, vname, sn, in, jn)
				if ((!(sc == nil)) && (alHead(sc) <= 1)) {
					rw := xaO2SrwList(scope, shads, nil, vname, s, i, j)
					if alEqual(alTail(sc), 2) {
						return rw
					} else {
						return alCons([]any{alSym("__xa_slice_chk"), s, i, j}, rw)
					}
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// Lowercase constructor name of a parameterized impl's target `(C a ...)`, or nil when the target is not one.
func xaTrBimplChead(ty any) any {
	if (pairp(ty) && alTruthy(xaAsmProperListP(ty)) && symbolp(alHead(ty)) && (!(alHead(ty) == nil))) {
		return stringDowncase(alStr(alHead(ty)))
	} else {
		return nil
	}
}

// Metadata record of one `(impl ...)` form for the unit's XIF1 interface: a concrete impl keys its record by the
// target type, a parameterized one by the target constructor plus its own constraint slot, which is what lets the
// linker reject two units implementing one trait for one whole constructor.
func xaTrImplAnyMeta(f any, hdr any) any {
	if alTruthy(xaTrPimplFormP(f)) {
		th := nth(2, f)
		return xaTrImplMeta(
			f,
			stringDowncase(alStr(alHead(th))),
			xaTrBimplChead(func() any { if pairp(alTail(th)) { return nth(1, th) }; return nil }()),
			nth(1, f),
		)
	} else if (pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil)) && pairp(alTail(hdr))) {
		return xaTrImplMeta(f, stringDowncase(alStr(alHead(hdr))), xaTrTyname(nth(1, hdr)), nil)
	} else {
		return nil
	}
}

// Pass A fact a 1-argument numeric predicate yields about its argument along one branch: the proved scalar when it
// holds (`numberp` proves `int` for a `num` local only), else `"!f64"` / `"!int"` for a failed `f64p` / `integerp`
// or `numberp`, which split a `num` local exactly as they split `(or int f64)`; nil for every other builtin.
func xaTypScalarPredFact(name any, truth any) any {
	if alTruthy(truth) {
		if alEqual(name, "numberp") {
			return "#int"
		} else {
			return xaTypScalarPredTarget(name)
		}
	} else if alEqual(name, "f64p") {
		return "!f64"
	} else if (alEqual(name, "integerp") || alEqual(name, "numberp")) {
		return "!int"
	} else {
		return nil
	}
}

// Refined Pass A descriptor of a local under one predicate fact. The `num` facts of `xa-typ-scalar-pred-fact` only
// ever narrow a `num` / `(? num)` local and leave any other type unchanged (never dead); the rest are proved scalars.
func xaTypPredRefineFact(tp any, tgt any) any {
	if alEqual(tgt, "!f64") {
		if alEqual(tp, "num") {
			return "int"
		} else if alEqual(tp, "opt:num") {
			return "opt:int"
		} else {
			return tp
		}
	} else if alEqual(tgt, "!int") {
		if alEqual(tp, "num") {
			return "f64"
		} else if alEqual(tp, "opt:num") {
			return "opt:f64"
		} else {
			return tp
		}
	} else if alEqual(tgt, "#int") {
		if (alEqual(tp, "num") || alEqual(tp, "opt:num")) {
			return "int"
		} else {
			return tp
		}
	} else {
		return xaTypPredRefineOne(tp, tgt)
	}
}

// Generic-pass predicate narrowing that partitions a `num` (or `(? num)`) local like the union `(or int f64)` it
// denotes: a failed `f64p` leaves `int`, a failed `numberp` / `integerp` leaves `f64`, and a held `numberp` proves the
// exact `int`, as `integerp` already does. Every other type, closed unions included (`xa-gtyp-or-refine-mem` refines
// their `num` members the same way), goes to `xa-gtyp-narrow-pred-type` in its `xa-gtyp-narrow-canon` form.
func xaGtypNarrowPredNum(bn any, cur0 any, truth any, st0 any) any {
	cur := xaGtypNarrowCanon(cur0, nil)
	isopt := (pairp(cur) && alEqual(alHead(cur), "?"))
	inner := func() any { if alTruthy(isopt) { return nth(1, cur) }; return cur }()
	if ((!(alEqual(inner, "num"))) || (xaGtypNarrowPredBnP(bn) == nil)) {
		return xaGtypNarrowPredType(bn, cur, truth, st0)
	} else if (truth == nil) {
		return xaGtypNarrowOrPred(bn, []any{"int", "f64"}, isopt, nil, st0)
	} else if alEqual(bn, "numberp") {
		return alCons(true, "int")
	} else {
		return xaGtypNarrowPredType(bn, cur, truth, st0)
	}
}

// Canonical form of a local's type before predicate narrowing: a gradual `0` / `any` is the unknown `nil`, and nested
// nullable wrappers collapse through `xa-gtyp-mk-opt`, so every spelling of a type narrows like its canonical form.
func xaGtypNarrowCanon(cur any, opt any) any {
	if (pairp(cur) && alEqual(alHead(cur), "?") && pairp(alTail(cur))) {
		return xaGtypNarrowCanon(nth(1, cur), true)
	} else if (alEqual(cur, 0) || alEqual(cur, "any")) {
		return nil
	} else if alTruthy(opt) {
		return xaGtypMkOpt(cur)
	} else {
		return cur
	}
}

// Classifies a held `f64p` on a local of generic type `tp0` for `xa-gtyp-f64-refine`: `'f64` refines it to `f64`,
// `'keep` leaves it to `xa-gtyp-narrow-pred-num` (type parameters, unresolved variables, unions, newtypes, which it
// reads through their erased base), and `'dead` prunes the branch, only for a type with no f64 value. `nil` is never
// an f64, so a nullable `(? T)` is dead exactly when `T` is.
func xaGtypF64pKind(tp0 any, subst any) any {
	tp := xaGtypDeref(tp0, subst)
	isopt := (pairp(tp) && alEqual(alHead(tp), "?"))
	in := func() any { if alTruthy(isopt) { return xaGtypDeref(nth(1, tp), subst) }; return tp }()
	if (alTruthy(isopt) && pairp(in) && alEqual(alHead(in), "?")) {
		return xaGtypF64pKind(in, subst)
	} else if alTruthy(xaMtyNtMemberP(in, xaSbGetVal(" ?st0", subst))) {
		return alSym("keep")
	} else if ((in == nil) ||
		alEqual(in, 0) ||
		alTruthy(xaStrIn(in, "f64", "float", "any", "__err__", "__unk__", "num"))) {
		return alSym("f64")
	} else if (pairp(in) && alEqual(alHead(in), "uv")) {
		if alTruthy(isopt) {
			return alSym("f64")
		} else {
			return alSym("keep")
		}
	} else if pairp(in) {
		if alTruthy(xaStrIn(alHead(in), "g", "fn", "h", "values")) {
			return alSym("dead")
		} else {
			return alSym("keep")
		}
	} else {
		return alSym("dead")
	}
}

