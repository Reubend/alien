// [Alien pure view (go) | 180 fns, 0 structs | 0 effectful]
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
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }

// Explicit-stack symbol collector gathering all existing names in scope so SRA temporaries never collide.
func xaO2SraUsedLoop(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			return xaO2SraUsedLoop(rem, xaAvlPut(alStr(x), true, acc))
		} else if pairp(x) {
			return xaO2SraUsedLoop(alCons(alHead(x), alCons(alTail(x), rem)), acc)
		} else {
			return xaO2SraUsedLoop(rem, acc)
		}
	}
}

// Initializes the collision-avoidance symbol set for `-O2` scalar replacement of aggregates (SRA).
func xaO2SraUsedInit(exprs any, bnds any, kept any) any {
	return xaO2SraUsedLoop([]any{exprs, bnds, kept}, nil)
}

// Allocates a fresh `__sra_<n>` temporary symbol disjoint from local names, functions, and globals.
func xaO2SraFreshSym(ctr any, used any, eshad any, funs any, globs any) any {
	nm := alCat("__sra_", alStr(ctr))
	if ((!(xaSbHasP(nm, used) == nil)) ||
		(!(xaSbHasP(nm, eshad) == nil)) ||
		(!(xaSbGet(nm, funs) == nil)) ||
		(!(xaSbGet(nm, globs) == nil)) ||
		(!(xaSbGet(stringDowncase(nm), globs) == nil))) {
		return xaO2SraFreshSym((ctr + 1), used, eshad, funs, globs)
	} else {
		return alCons(alSym(nm), alCons((ctr + 1), xaAvlPut(nm, true, used)))
	}
}

// Allocates one `__sra_<n>` binding per field of a scalar-replaced `cons`, `vec`, or raw struct constructor.
func xaO2SraMkSyms(elems any, ctr any, used any, eshad any, funs any, globs any, syms_acc any, rev_bnds any) any {
	if (elems == nil) {
		return []any{reverse(syms_acc), rev_bnds, ctr, used}
	} else {
		fr := xaO2SraFreshSym(ctr, used, eshad, funs, globs)
		s := alHead(fr)
		nctr := alHead(alTail(fr))
		nused := alTail(alTail(fr))
		return xaO2SraMkSyms(
			alTail(elems),
			nctr,
			nused,
			eshad,
			funs,
			globs,
			alCons(s, syms_acc),
			alCons([]any{s, alHead(elems)}, rev_bnds),
		)
	}
}

// Runs gradual type inference inside the `-O2` AST rewriter using the current `tenv`, `mset`, and `ctxinfo`.
func xaO2RwInferTyp(expr any, tenv any, mset any, ctxinfo any) any {
	typtbl := nth(3, ctxinfo)
	ftypes := func() any { if (typtbl == nil) { return nil }; return alHead(typtbl) }()
	stypes := func() any { if (typtbl == nil) { return nil }; return alHead(alTail(typtbl)) }()
	return xaTypInferVal(
		expr,
		tenv,
		[]any{nth(0, ctxinfo), ftypes, stypes, mset, alSym("sound"), nth(1, ctxinfo)},
	)
}

// Verifies every field expression of a raw-f64/raw-i64 struct has the exact required element type before
// SRA eliminates its tag check.
func xaO2SraAllTypP(es any, want any, tenv any, mset any, ctxinfo any) any {
	if (es == nil) {
		return true
	} else if alEqual(xaO2RwInferTyp(alHead(es), tenv, mset, ctxinfo), want) {
		return xaO2SraAllTypP(alTail(es), want, tenv, mset, ctxinfo)
	} else {
		return nil
	}
}

// Verifies slot 0 of a raw struct constructor is a constant quoted symbol or symbol before SRA.
func xaO2SraTagConstP(e any) any {
	return ((!(xaO2EqSymQ(e) == nil)) || symbolp(e))
}

// Recognizes an SRA-eligible constructor RHS (`cons`, `vec`, or type-verified raw-f64/raw-i64 struct) and
// returns its layout spec.
func xaO2SraRhsSpec(rhs any, shad any, rhsTenv any, mset any, ctxinfo any) any {
	if ((pairp(rhs) == nil) || (symbolp(alHead(rhs)) == nil)) {
		return nil
	} else {
		hn := alStr(alHead(rhs))
		args := alTail(rhs)
		if (!(xaO2ShadowedP(hn, shad) == nil)) {
			return nil
		} else if (alEqual(hn, "cons") && alEqual(xaListLen(args), 2)) {
			return []any{alSym("cons"), 0, 2, args}
		} else if alEqual(hn, "vec") {
			return []any{alSym("vec"), 0, xaListLen(args), args}
		} else if alEqual(hn, "__xa_raw_f64_struct") {
			nlen := xaListLen(args)
			if ((nlen >= 2) &&
				(nlen <= 7) &&
				alTruthy(xaO2SraTagConstP(alHead(args))) &&
				alTruthy(xaO2SraAllTypP(alTail(args), "f64", rhsTenv, mset, ctxinfo))) {
				return []any{alSym("__xa_raw_f64_struct"), 0, nlen, args}
			} else {
				return nil
			}
		} else if alEqual(hn, "__xa_raw_i64_struct") {
			nlen := xaListLen(args)
			if ((nlen >= 2) &&
				(nlen <= 7) &&
				alTruthy(xaO2SraTagConstP(alHead(args))) &&
				alTruthy(xaO2SraAllTypP(alTail(args), 1, rhsTenv, mset, ctxinfo))) {
				return []any{alSym("__xa_raw_i64_struct"), 0, nlen, args}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Checks whether a consumer call on an SRA candidate is a statically in-bounds field read, length, or type predicate.
func xaO2SraValidReadP(kind any, minidx any, n any, elemsOrCnt any, hn any, args any, argc any) any {
	if alEq(kind, alSym("cons")) {
		return (alEqual(argc, 1) &&
			(alEqual(hn, "car") ||
				alEqual(hn, "cdr") ||
				alEqual(hn, "pairp") ||
				alEqual(hn, "null") ||
				alEqual(hn, "not")))
	} else if (alEqual(argc, 1) && (alEqual(hn, "vecp") || alEqual(hn, "null") || alEqual(hn, "not"))) {
		return true
	} else if (alEqual(argc, 1) && (alEqual(hn, "vec-len") || alEqual(hn, "len"))) {
		return true
	} else if (alEqual(argc, 2) && (alEqual(hn, "vec-ref") || alEqual(hn, "at"))) {
		ci := nth(1, args)
		return (numberp(ci) && (ci >= minidx) && (ci < elemsOrCnt))
	} else {
		return alAnd(
			alEqual(argc, 2),
			func() any {
				return alAnd(
					((alEq(kind, alSym("__xa_raw_f64_struct")) && alEqual(hn, "__xa_raw_f64_ref")) ||
						(alEq(kind, alSym("__xa_raw_i64_struct")) && alEqual(hn, "__xa_raw_i64_ref"))),
					func() any {
						return func() any {
							ci := nth(1, args)
							return (numberp(ci) && (ci >= 1) && (ci < elemsOrCnt))
						}()
					},
				)
			},
		)
	}
}

// Pushes expressions with `(imm-shad op-shad in-lam)` onto the `-O2` SRA non-escape verifier stack.
func xaO2SraPushCheck(es any, imm any, op any, inLam any, stk any) any {
	if (es == nil) {
		return stk
	} else {
		return xaO2SraPushCheck(alTail(es), imm, op, inLam, alCons([]any{alHead(es), imm, op, inLam}, stk))
	}
}

// Queues all `cond` test and body expressions onto the SRA non-escape check stack.
func xaO2SraPushCondChk(cls any, imm any, op any, inLam any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			return xaO2SraPushCondChk(alTail(cls), imm, op, inLam, xaO2SraPushCheck(cl, imm, op, inLam, stk))
		} else {
			return xaO2SraPushCondChk(alTail(cls), imm, op, inLam, stk)
		}
	}
}

// Queues all `case` clause bodies onto the SRA non-escape check stack.
func xaO2SraPushCaseChk(cls any, imm any, op any, inLam any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			return xaO2SraPushCaseChk(
				alTail(cls),
				imm,
				op,
				inLam,
				xaO2SraPushCheck(alTail(cl), imm, op, inLam, stk),
			)
		} else {
			return xaO2SraPushCaseChk(alTail(cls), imm, op, inLam, stk)
		}
	}
}

// Queues `let*` initializers and body with incrementally updated shadow sets for SRA non-escape checking.
func xaO2SraLetstarChk(bnds any, body any, imm any, op any, inLam any, stk any) any {
	if (bnds == nil) {
		return alCons(true, xaO2SraPushCheck(body, imm, op, inLam, stk))
	} else {
		b0 := alHead(bnds)
		if ((pairp(b0) == nil) || (symbolp(alHead(b0)) == nil) || (pairp(alTail(b0)) == nil)) {
			return nil
		} else {
			bnm := alStr(alHead(b0))
			nimm := xaAvlPut(bnm, true, imm)
			nop := xaAvlPut(bnm, true, op)
			return xaO2SraLetstarChk(
				alTail(bnds),
				body,
				nimm,
				nop,
				inLam,
				alCons([]any{nth(1, b0), imm, op, inLam}, stk),
			)
		}
	}
}

// Explicit-stack non-escape check proving an aggregate binding is only used in valid non-escaping reads,
// predicates, or `if` truthiness.
func xaO2SraCheckLoop(stk any, vname any, kind any, minidx any, nlen any) any {
	if (stk == nil) {
		return true
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		expr := nth(0, it)
		imm := nth(1, it)
		op := nth(2, it)
		inLam := nth(3, it)
		if symbolp(expr) {
			if (alEqual(alStr(expr), vname) && (xaSbHasP(vname, imm) == nil)) {
				return nil
			} else {
				return xaO2SraCheckLoop(rem, vname, kind, minidx, nlen)
			}
		} else if (pairp(expr) == nil) {
			return xaO2SraCheckLoop(rem, vname, kind, minidx, nlen)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaO2SraCheckLoop(xaO2SraPushCheck(expr, imm, op, inLam, rem), vname, kind, minidx, nlen)
			} else {
				hn := alStr(hd)
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaO2SraCheckLoop(rem, vname, kind, minidx, nlen)
				} else if (alEqual(hn, vname) && (xaSbHasP(vname, imm) == nil)) {
					return nil
				} else if alEqual(hn, "lambda") {
					if ((pairp(args) == nil) || (xaO2ScAllSymsP(alHead(args)) == nil)) {
						return nil
					} else {
						nimm := xaSymSetAddList(alHead(args), imm)
						nop := xaSymSetAddList(alHead(args), op)
						return xaO2SraCheckLoop(
							xaO2SraPushCheck(alTail(args), nimm, nop, true, rem),
							vname,
							kind,
							minidx,
							nlen,
						)
					}
				} else if alEqual(hn, "let") {
					if ((pairp(args) == nil) ||
						(pairp(alTail(args)) == nil) ||
						(xaO2ScLetBndsOkP(alHead(args)) == nil)) {
						return nil
					} else {
						bnds := alHead(args)
						bnames := xaO2LetBndNames(bnds, nil)
						nimm := xaSymSetAddList(bnames, imm)
						nop := xaSymSetAddList(bnames, op)
						s1 := xaO2SraPushCheck(alTail(args), nimm, nop, inLam, rem)
						return xaO2SraCheckLoop(
							xaO2SraPushCheck(xaO2CollectRhss(bnds, nil), imm, op, inLam, s1),
							vname,
							kind,
							minidx,
							nlen,
						)
					}
				} else if alEqual(hn, "let*") {
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return nil
					} else {
						lr := xaO2SraLetstarChk(alHead(args), alTail(args), imm, op, inLam, rem)
						if (lr == nil) {
							return nil
						} else {
							return xaO2SraCheckLoop(alTail(lr), vname, kind, minidx, nlen)
						}
					}
				} else if alEqual(hn, "mv-let") {
					if ((pairp(args) == nil) ||
						(pairp(alTail(args)) == nil) ||
						(pairp(alTail(alTail(args))) == nil) ||
						(xaO2ScAllSymsP(alHead(args)) == nil)) {
						return nil
					} else {
						nimm := xaSymSetAddList(alHead(args), imm)
						nop := xaSymSetAddList(alHead(args), op)
						s1 := xaO2SraPushCheck(alTail(alTail(args)), nimm, nop, inLam, rem)
						return xaO2SraCheckLoop(alCons([]any{nth(1, args), imm, op, inLam}, s1), vname, kind, minidx, nlen)
					}
				} else if alEqual(hn, "cond") {
					return xaO2SraCheckLoop(xaO2SraPushCondChk(args, imm, op, inLam, rem), vname, kind, minidx, nlen)
				} else if alEqual(hn, "case") {
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return nil
					} else {
						return xaO2SraCheckLoop(
							alCons([]any{alHead(args), imm, op, inLam}, xaO2SraPushCaseChk(alTail(args), imm, op, inLam, rem)),
							vname,
							kind,
							minidx,
							nlen,
						)
					}
				} else if alEqual(hn, "__xa_setq") {
					if ((pairp(args) == nil) || (symbolp(alHead(args)) == nil) || (pairp(alTail(args)) == nil)) {
						return nil
					} else if (alEqual(alStr(alHead(args)), vname) && (xaSbHasP(vname, imm) == nil)) {
						return nil
					} else {
						return xaO2SraCheckLoop(xaO2SraPushCheck(alTail(args), imm, op, inLam, rem), vname, kind, minidx, nlen)
					}
				} else {
					argc := xaListLen(args)
					if ((inLam == nil) &&
						(xaSbHasP(vname, imm) == nil) &&
						alEqual(hn, "if") &&
						(alEqual(argc, 2) || alEqual(argc, 3)) &&
						alTruthy(xaO2IsVarP(alHead(args), vname))) {
						return xaO2SraCheckLoop(xaO2SraPushCheck(alTail(args), imm, op, inLam, rem), vname, kind, minidx, nlen)
					} else if ((inLam == nil) &&
						(xaSbHasP(vname, imm) == nil) &&
						(xaO2ShadowedP(hn, op) == nil) &&
						pairp(args) &&
						alTruthy(xaO2IsVarP(alHead(args), vname)) &&
						alTruthy(xaO2SraValidReadP(kind, minidx, nlen, nlen, hn, args, argc))) {
						return xaO2SraCheckLoop(rem, vname, kind, minidx, nlen)
					} else {
						return xaO2SraCheckLoop(xaO2SraPushCheck(args, imm, op, inLam, rem), vname, kind, minidx, nlen)
					}
				}
			}
		}
	}
}

// Maps each SRA-eligible read (`car`/`cdr`/`vec-ref`/`len`/`pairp`/`vecp`/`null`) to its replacement scalar
// temp or constant.
func xaO2SraReplVal(hn any, args any, kind any, nlen any, syms any) any {
	if alEq(kind, alSym("cons")) {
		if alEqual(hn, "car") {
			return nth(0, syms)
		} else if alEqual(hn, "cdr") {
			return nth(1, syms)
		} else if alEqual(hn, "pairp") {
			return []any{alSym("quote"), true}
		} else {
			return nil
		}
	} else if alEqual(hn, "vecp") {
		return []any{alSym("quote"), true}
	} else if (alEqual(hn, "null") || alEqual(hn, "not")) {
		return nil
	} else if (alEqual(hn, "vec-len") || alEqual(hn, "len")) {
		return nlen
	} else {
		return nth(nth(1, args), syms)
	}
}

// Explicit-stack list rewriter replacing reads of a scalar-replaced aggregate with scalar temps or constants.
func xaO2SraRwList(xs any, imm any, op any, kstk any, vname any, kind any, minidx any, nlen any, syms any) any {
	if (xs == nil) {
		return xaO2SraRwCont(nil, kstk, vname, kind, minidx, nlen, syms)
	} else {
		return xaO2SraRwEval(
			alHead(xs),
			imm,
			op,
			alCons([]any{0, nil, alTail(xs), imm, op}, kstk),
			vname,
			kind,
			minidx,
			nlen,
			syms,
		)
	}
}

// Explicit-stack SRA rewriter processing `case` clause bodies.
func xaO2SraRwClauses(cls any, imm any, op any, kstk any, vname any, kind any, minidx any, nlen any, syms any) any {
	if (cls == nil) {
		return xaO2SraRwCont(nil, kstk, vname, kind, minidx, nlen, syms)
	} else {
		cl0 := alHead(cls)
		return xaO2SraRwList(
			alTail(cl0),
			imm,
			op,
			alCons([]any{4, nil, alTail(cls), alHead(cl0), imm, op}, kstk),
			vname,
			kind,
			minidx,
			nlen,
			syms,
		)
	}
}

// Explicit-stack SRA rewriter threading shadow sets across `let*` bindings and body.
func xaO2SraRwLetstar(bnds any, body any, imm any, op any, kstk any, vname any, kind any, minidx any, nlen any, syms any) any {
	if (bnds == nil) {
		return xaO2SraRwList(
			body,
			imm,
			op,
			alCons([]any{1, []any{alSym("let*"), nil}}, kstk),
			vname,
			kind,
			minidx,
			nlen,
			syms,
		)
	} else {
		b0 := alHead(bnds)
		return xaO2SraRwEval(
			nth(1, b0),
			imm,
			op,
			alCons([]any{2, alSym("let*"), nil, alTail(bnds), body, alHead(b0), imm, op, true}, kstk),
			vname,
			kind,
			minidx,
			nlen,
			syms,
		)
	}
}

// Explicit-stack SRA AST rewriter replacing field reads with `__sra_*` temps and `(if v ...)` tests with `(if 't ...)`.
func xaO2SraRwEval(expr any, imm any, op any, kstk any, vname any, kind any, minidx any, nlen any, syms any) any {
	if (pairp(expr) == nil) {
		return xaO2SraRwCont(expr, kstk, vname, kind, minidx, nlen, syms)
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (symbolp(hd) == nil) {
			return xaO2SraRwList(expr, imm, op, kstk, vname, kind, minidx, nlen, syms)
		} else {
			hn := alStr(hd)
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xaO2SraRwCont(expr, kstk, vname, kind, minidx, nlen, syms)
			} else {
				argc := xaListLen(args)
				if ((xaSbHasP(vname, imm) == nil) &&
					(xaO2ShadowedP(hn, op) == nil) &&
					pairp(args) &&
					alTruthy(xaO2IsVarP(alHead(args), vname)) &&
					alTruthy(xaO2SraValidReadP(kind, minidx, nlen, nlen, hn, args, argc))) {
					return xaO2SraRwCont(xaO2SraReplVal(hn, args, kind, nlen, syms), kstk, vname, kind, minidx, nlen, syms)
				} else if ((xaSbHasP(vname, imm) == nil) &&
					alEqual(hn, "if") &&
					(alEqual(argc, 2) || alEqual(argc, 3)) &&
					alTruthy(xaO2IsVarP(alHead(args), vname))) {
					return xaO2SraRwList(
						alTail(args),
						imm,
						op,
						alCons([]any{1, []any{alSym("if"), []any{alSym("quote"), true}}}, kstk),
						vname,
						kind,
						minidx,
						nlen,
						syms,
					)
				} else if alEqual(hn, "let") {
					bnds := alHead(args)
					if (bnds == nil) {
						return xaO2SraRwList(
							alTail(args),
							imm,
							op,
							alCons([]any{1, []any{hd, nil}}, kstk),
							vname,
							kind,
							minidx,
							nlen,
							syms,
						)
					} else {
						b0 := alHead(bnds)
						return xaO2SraRwEval(
							nth(1, b0),
							imm,
							op,
							alCons([]any{2, hd, nil, alTail(bnds), alTail(args), alHead(b0), imm, op, nil}, kstk),
							vname,
							kind,
							minidx,
							nlen,
							syms,
						)
					}
				} else if alEqual(hn, "let*") {
					return xaO2SraRwLetstar(alHead(args), alTail(args), imm, op, kstk, vname, kind, minidx, nlen, syms)
				} else if alEqual(hn, "cond") {
					if (args == nil) {
						return xaO2SraRwCont([]any{hd}, kstk, vname, kind, minidx, nlen, syms)
					} else {
						return xaO2SraRwList(
							alHead(args),
							imm,
							op,
							alCons([]any{3, nil, alTail(args), imm, op}, alCons([]any{1, []any{hd}}, kstk)),
							vname,
							kind,
							minidx,
							nlen,
							syms,
						)
					}
				} else if alEqual(hn, "case") {
					return xaO2SraRwEval(
						alHead(args),
						imm,
						op,
						alCons([]any{5, hd, alTail(args), imm, op}, kstk),
						vname,
						kind,
						minidx,
						nlen,
						syms,
					)
				} else if alEqual(hn, "mv-let") {
					vars := alHead(args)
					nimm := xaSymSetAddList(vars, imm)
					nop := xaSymSetAddList(vars, op)
					return xaO2SraRwEval(
						nth(1, args),
						imm,
						op,
						alCons([]any{8, vars, alTail(alTail(args)), nimm, nop}, kstk),
						vname,
						kind,
						minidx,
						nlen,
						syms,
					)
				} else if alEqual(hn, "lambda") {
					nimm := xaSymSetAddList(alHead(args), imm)
					nop := xaSymSetAddList(alHead(args), op)
					return xaO2SraRwList(
						alTail(args),
						nimm,
						nop,
						alCons([]any{1, []any{hd, alHead(args)}}, kstk),
						vname,
						kind,
						minidx,
						nlen,
						syms,
					)
				} else if alEqual(hn, "__xa_setq") {
					return xaO2SraRwList(
						alTail(args),
						imm,
						op,
						alCons([]any{1, []any{hd, alHead(args)}}, kstk),
						vname,
						kind,
						minidx,
						nlen,
						syms,
					)
				} else {
					return xaO2SraRwList(args, imm, op, alCons([]any{1, []any{hd}}, kstk), vname, kind, minidx, nlen, syms)
				}
			}
		}
	}
}

// Continuation handler for `xa-o2-sra-rw-eval` rebuilding rewritten forms after scalar replacement.
func xaO2SraRwCont(val any, kstk any, vname any, kind any, minidx any, nlen any, syms any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		fk := alHead(fr)
		if alEqual(fk, 0) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaO2SraRwCont(reverse(ndone), rem, vname, kind, minidx, nlen, syms)
			} else {
				return xaO2SraRwEval(
					alHead(todo),
					nth(3, fr),
					nth(4, fr),
					alCons([]any{0, ndone, alTail(todo), nth(3, fr), nth(4, fr)}, rem),
					vname,
					kind,
					minidx,
					nlen,
					syms,
				)
			}
		} else if alEqual(fk, 1) {
			return xaO2SraRwCont(xaAppendFast(nth(1, fr), val), rem, vname, kind, minidx, nlen, syms)
		} else if alEqual(fk, 2) {
			hd := nth(1, fr)
			vsym := nth(5, fr)
			ndone := alCons([]any{vsym, val}, nth(2, fr))
			btodo := nth(3, fr)
			body := nth(4, fr)
			cimm := nth(6, fr)
			cop := nth(7, fr)
			isstar := nth(8, fr)
			bnm := alStr(xaMacBndVar([]any{vsym, nil}))
			nimm := func() any { if alTruthy(isstar) { return xaAvlPut(bnm, true, cimm) }; return cimm }()
			nop := func() any { if alTruthy(isstar) { return xaAvlPut(bnm, true, cop) }; return cop }()
			if (btodo == nil) {
				rbnds := reverse(ndone)
				bnames := xaO2LetBndNames(rbnds, nil)
				fimm := func() any { if alTruthy(isstar) { return nimm }; return xaSymSetAddList(bnames, cimm) }()
				fop := func() any { if alTruthy(isstar) { return nop }; return xaSymSetAddList(bnames, cop) }()
				return xaO2SraRwList(
					body,
					fimm,
					fop,
					alCons([]any{1, []any{hd, rbnds}}, rem),
					vname,
					kind,
					minidx,
					nlen,
					syms,
				)
			} else {
				bn := alHead(btodo)
				return xaO2SraRwEval(
					nth(1, bn),
					nimm,
					nop,
					alCons([]any{2, hd, ndone, alTail(btodo), body, alHead(bn), nimm, nop, isstar}, rem),
					vname,
					kind,
					minidx,
					nlen,
					syms,
				)
			}
		} else if alEqual(fk, 3) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaO2SraRwCont(reverse(ndone), rem, vname, kind, minidx, nlen, syms)
			} else {
				return xaO2SraRwList(
					alHead(todo),
					nth(3, fr),
					nth(4, fr),
					alCons([]any{3, ndone, alTail(todo), nth(3, fr), nth(4, fr)}, rem),
					vname,
					kind,
					minidx,
					nlen,
					syms,
				)
			}
		} else if alEqual(fk, 4) {
			ncl := alCons(nth(3, fr), val)
			ndone := alCons(ncl, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaO2SraRwCont(reverse(ndone), rem, vname, kind, minidx, nlen, syms)
			} else {
				nxt := alHead(todo)
				return xaO2SraRwList(
					alTail(nxt),
					nth(4, fr),
					nth(5, fr),
					alCons([]any{4, ndone, alTail(todo), alHead(nxt), nth(4, fr), nth(5, fr)}, rem),
					vname,
					kind,
					minidx,
					nlen,
					syms,
				)
			}
		} else if alEqual(fk, 5) {
			return xaO2SraRwClauses(
				nth(2, fr),
				nth(3, fr),
				nth(4, fr),
				alCons([]any{1, []any{nth(1, fr), val}}, rem),
				vname,
				kind,
				minidx,
				nlen,
				syms,
			)
		} else {
			return xaO2SraRwList(
				nth(2, fr),
				nth(3, fr),
				nth(4, fr),
				alCons([]any{1, []any{alSym("mv-let"), nth(1, fr), val}}, rem),
				vname,
				kind,
				minidx,
				nlen,
				syms,
			)
		}
	}
}

// Attempts `-O2` SRA on a `cons`/`vec`/raw-struct binding: checks non-escape, allocates scalar temps, and
// rewrites all reads.
func xaO2TrySra(vname any, rhs any, scope any, allb any, kept any, mset any, globs any, rhsShad any, bodyShad any, rhsTenv any, ctxinfo any) any {
	if (!(xaSbHasP(vname, mset) == nil)) {
		return nil
	} else {
		sp := xaO2SraRhsSpec(rhs, rhsShad, rhsTenv, mset, ctxinfo)
		if (sp == nil) {
			return nil
		} else {
			kind := nth(0, sp)
			minidx := nth(1, sp)
			nlen := nth(2, sp)
			elems := nth(3, sp)
			if (xaO2SraCheckLoop(xaO2SraPushCheck(scope, nil, bodyShad, nil, nil), vname, kind, minidx, nlen) == nil) {
				return nil
			} else {
				used := xaO2SraUsedInit(scope, allb, kept)
				funs := func() any { if (ctxinfo == nil) { return nil }; return nth(1, ctxinfo) }()
				mk := xaO2SraMkSyms(elems, 0, used, bodyShad, funs, globs, nil, nil)
				syms := nth(0, mk)
				revBnds := nth(1, mk)
				rw := xaO2SraRwList(scope, nil, bodyShad, nil, vname, kind, minidx, nlen, syms)
				return alCons(revBnds, rw)
			}
		}
	}
}

// Wrapper invoking `xa-o2-strict-fixnum-p` inside the `-O2` AST rewriter from `ctxinfo`.
func xaO2RwStrictFixnumP(expr any, sfenv any, shad any, tenv any, mset any, ctxinfo any) any {
	curfn := nth(0, ctxinfo)
	funs := nth(1, ctxinfo)
	typtbl := nth(3, ctxinfo)
	totalset := xaNthSafe(4, ctxinfo)
	globs := xaNthSafe(7, ctxinfo)
	ftypes := func() any { if (typtbl == nil) { return nil }; return alHead(typtbl) }()
	stypes := func() any { if (typtbl == nil) { return nil }; return alHead(alTail(typtbl)) }()
	tstate := []any{curfn, ftypes, stypes, mset, alSym("sound"), funs}
	return xaO2StrictFixnumP(expr, sfenv, shad, tenv, tstate, totalset, globs)
}

// Evaluates sound gradual types for each element of a `(vec ...)` constructor expression.
func xaO2RwElemTypesLoop(xs any, tenv any, mset any, ctxinfo any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaO2RwElemTypesLoop(
			alTail(xs),
			tenv,
			mset,
			ctxinfo,
			alCons(xaO2RwInferTyp(alHead(xs), tenv, mset, ctxinfo), acc),
		)
	}
}

// Returns the list of sound element types when `rhs` is an unshadowed `(vec ...)` constructor, else nil.
func xaO2RwVecElemTypes(rhs any, shad any, tenv any, mset any, ctxinfo any) any {
	if (pairp(rhs) &&
		symbolp(alHead(rhs)) &&
		alEqual(alStr(alHead(rhs)), "vec") &&
		(xaO2ShadowedP("vec", shad) == nil) &&
		pairp(alTail(rhs))) {
		return xaO2RwElemTypesLoop(alTail(rhs), tenv, mset, ctxinfo, nil)
	} else {
		return nil
	}
}

// Extends `cvenv` across parallel `let` bindings with sound `(vec ...)` element types for unmutated, non-duplicate bindings.
func xaO2RwBindLetCvenv(rbnds any, allb any, oshad any, otenv any, ocv any, mset any, ctxinfo any, acc any) any {
	if (rbnds == nil) {
		return acc
	} else {
		b := alHead(rbnds)
		bnm := alStr(xaMacBndVar(b))
		cv := func() any { if ((!(xaSbHasP(bnm, mset) == nil)) || (xaO2BceCountBnd(allb, bnm, 0) > 1)) { return nil }; return xaO2RwVecElemTypes(nth(1, b), oshad, otenv, mset, ctxinfo) }()
		return xaO2RwBindLetCvenv(
			alTail(rbnds),
			allb,
			oshad,
			otenv,
			ocv,
			mset,
			ctxinfo,
			xaAvlPut(bnm, cv, acc),
		)
	}
}

// Extends `tenv` across parallel `let` bindings with inferred types of unmutated RHSs.
func xaO2RwBindLetTenv(rbnds any, otenv any, mset any, ctxinfo any, acc any) any {
	if (rbnds == nil) {
		return acc
	} else {
		b := alHead(rbnds)
		bnm := alStr(xaMacBndVar(b))
		bt := func() any { if (!(xaSbHasP(bnm, mset) == nil)) { return 0 }; return xaO2RwInferTyp(nth(1, b), otenv, mset, ctxinfo) }()
		return xaO2RwBindLetTenv(alTail(rbnds), otenv, mset, ctxinfo, xaAvlPut(bnm, bt, acc))
	}
}

// Extends `sfenv` across parallel `let` bindings with strict-fixnum proofs for unmutated, non-duplicate bindings.
func xaO2RwBindLetSfenv(rbnds any, allb any, oshad any, otenv any, osf any, mset any, ctxinfo any, acc any) any {
	if (rbnds == nil) {
		return acc
	} else {
		b := alHead(rbnds)
		bnm := alStr(xaMacBndVar(b))
		ok := func() any { if ((!(xaSbHasP(bnm, mset) == nil)) || (xaO2BceCountBnd(allb, bnm, 0) > 1)) { return nil }; return xaO2RwStrictFixnumP(nth(1, b), osf, oshad, otenv, mset, ctxinfo) }()
		return xaO2RwBindLetSfenv(
			alTail(rbnds),
			allb,
			oshad,
			otenv,
			osf,
			mset,
			ctxinfo,
			xaAvlPut(bnm, func() any { if alTruthy(ok) { return true }; return nil }(), acc),
		)
	}
}

// Bottom-up `-O2` optimizer for parallel `let`: tries SRA, slice sinking, copy prop, CSE, and trap-free DCE
// per binding.
func xaO2SimplifyLetLoop(bnds any, allb any, idx any, body any, mset any, globs any, shad any, bshad any, otenv any, osf any, ctxinfo any, kept any) any {
	if (bnds == nil) {
		rk := reverse(kept)
		if (rk == nil) {
			return xaO2WrapBodyExprs(body)
		} else {
			return alCons(alSym("let"), alCons(rk, body))
		}
	} else {
		b := alHead(bnds)
		vname := alStr(xaMacBndVar(b))
		rhs := nth(1, b)
		keep := alOr(pairp(alHead(b)), func() any { return xaO2LetOtherBindsP(allb, idx, 0, vname) })
		sra := func() any { if alTruthy(keep) { return nil }; return xaO2TrySra(vname, rhs, body, allb, kept, mset, globs, shad, bshad, otenv, ctxinfo) }()
		if (!(sra == nil)) {
			return xaO2SimplifyLetLoop(
				alTail(bnds),
				allb,
				(idx + 1),
				alTail(sra),
				mset,
				globs,
				shad,
				bshad,
				otenv,
				osf,
				ctxinfo,
				xaAppendFast(alHead(sra), kept),
			)
		} else {
			sl := func() any { if ((keep == nil) && alTruthy(xaO2AllTrapfreePureRhssP(alTail(bnds), shad))) { return xaO2SliceCallP(rhs) }; return nil }()
			rw := func() any {
				if ((sl == nil) ||
					alTruthy(xaO2LetOtherBindsP(allb, idx, 0, vname)) ||
					alTruthy(xaO2LetOtherBindsP(allb, idx, 0, xaO2ImmName(nth(0, sl)))) ||
					alTruthy(xaO2LetOtherBindsP(allb, idx, 0, xaO2ImmName(nth(1, sl)))) ||
					alTruthy(xaO2LetOtherBindsP(allb, idx, 0, xaO2ImmName(nth(2, sl))))) {
					return nil
				} else {
					return xaO2TrySinkSlice(vname, rhs, body, mset, globs, shad, bshad)
				}
			}()
			if (!(rw == nil)) {
				return xaO2SimplifyLetLoop(
					alTail(bnds),
					allb,
					(idx + 1),
					rw,
					mset,
					globs,
					shad,
					bshad,
					otenv,
					osf,
					ctxinfo,
					kept,
				)
			} else {
				cp := func() any { if (alTruthy(keep) || alTruthy(xaO2UniqSymP(rhs, ctxinfo))) { return nil }; return xaO2TryCopyPropLet(vname, rhs, allb, idx, body, mset, globs, xaSbHasP("t", shad), shad) }()
				if (!(cp == nil)) {
					return xaO2SimplifyLetLoop(
						alTail(bnds),
						allb,
						(idx + 1),
						alTail(cp),
						mset,
						globs,
						shad,
						bshad,
						otenv,
						osf,
						ctxinfo,
						kept,
					)
				} else {
					cse := func() any { if alTruthy(keep) { return nil }; return xaO2TryCseIn(vname, rhs, body, allb, idx, nil, shad, otenv, mset, globs, ctxinfo) }()
					if (!(cse == nil)) {
						return xaO2SimplifyLetLoop(
							alTail(bnds),
							allb,
							(idx + 1),
							cse,
							mset,
							globs,
							shad,
							bshad,
							otenv,
							osf,
							ctxinfo,
							alCons(b, kept),
						)
					} else if ((keep == nil) &&
						(xaSbHasP(vname, mset) == nil) &&
						alTruthy(xaO2TfPureInP(rhs, shad, otenv, osf, mset, ctxinfo)) &&
						(xaExprsUseVarP(body, vname) == nil)) {
						return xaO2SimplifyLetLoop(
							alTail(bnds),
							allb,
							(idx + 1),
							body,
							mset,
							globs,
							shad,
							bshad,
							otenv,
							osf,
							ctxinfo,
							kept,
						)
					} else {
						return xaO2SimplifyLetLoop(
							alTail(bnds),
							allb,
							(idx + 1),
							body,
							mset,
							globs,
							shad,
							bshad,
							otenv,
							osf,
							ctxinfo,
							alCons(b, kept),
						)
					}
				}
			}
		}
	}
}

// Bottom-up `-O2` optimizer for `let*` (right-to-left): tries SRA, slice sinking, copy prop, CSE, and trap-free DCE.
func xaO2SimplifyLetstarLoop(rbnds any, renvs any, curbody any, kept any, mset any, globs any, ctxinfo any) any {
	if (rbnds == nil) {
		if (kept == nil) {
			return xaO2WrapBodyExprs(curbody)
		} else {
			return alCons(alSym("let*"), alCons(kept, curbody))
		}
	} else {
		b := alHead(rbnds)
		env := alHead(renvs)
		vname := alStr(xaMacBndVar(b))
		rhs := nth(1, b)
		scope := func() any { if (kept == nil) { return curbody }; return []any{alCons(alSym("let*"), alCons(kept, curbody))} }()
		shad := nth(0, env)
		rhsTenv := nth(1, env)
		rhsSfenv := nth(2, env)
		sra := func() any { if pairp(alHead(b)) { return nil }; return xaO2TrySra(vname, rhs, scope, rbnds, kept, mset, globs, shad, shad, rhsTenv, ctxinfo) }()
		if (!(sra == nil)) {
			return xaO2SimplifyLetstarLoop(
				alTail(rbnds),
				alTail(renvs),
				alTail(sra),
				reverse(alHead(sra)),
				mset,
				globs,
				ctxinfo,
			)
		} else {
			rw := func() any { if pairp(alHead(b)) { return nil }; return xaO2TrySinkSlice(vname, rhs, scope, mset, globs, shad, shad) }()
			if (!(rw == nil)) {
				return xaO2SimplifyLetstarLoop(alTail(rbnds), alTail(renvs), rw, nil, mset, globs, ctxinfo)
			} else {
				cp := func() any { if (pairp(alHead(b)) || alTruthy(xaO2UniqSymP(rhs, ctxinfo))) { return nil }; return xaO2TryCopyPropLetstar(vname, rhs, scope, mset, globs, xaSbHasP("t", shad), shad) }()
				if (!(cp == nil)) {
					return xaO2SimplifyLetstarLoop(alTail(rbnds), alTail(renvs), alTail(cp), nil, mset, globs, ctxinfo)
				} else {
					cse := func() any { if pairp(alHead(b)) { return nil }; return xaO2TryCseIn(vname, rhs, scope, rbnds, 0, true, shad, rhsTenv, mset, globs, ctxinfo) }()
					if (!(cse == nil)) {
						if (kept == nil) {
							return xaO2SimplifyLetstarLoop(alTail(rbnds), alTail(renvs), cse, []any{b}, mset, globs, ctxinfo)
						} else {
							return xaO2SimplifyLetstarLoop(
								alTail(rbnds),
								alTail(renvs),
								alTail(alTail(alHead(cse))),
								alCons(b, alHead(alTail(alHead(cse)))),
								mset,
								globs,
								ctxinfo,
							)
						}
					} else if ((pairp(alHead(b)) == nil) &&
						(xaSbHasP(vname, mset) == nil) &&
						alTruthy(xaO2TfPureInP(rhs, shad, rhsTenv, rhsSfenv, mset, ctxinfo)) &&
						(xaExprsUseVarP(scope, vname) == nil)) {
						return xaO2SimplifyLetstarLoop(alTail(rbnds), alTail(renvs), curbody, kept, mset, globs, ctxinfo)
					} else {
						return xaO2SimplifyLetstarLoop(
							alTail(rbnds),
							alTail(renvs),
							curbody,
							alCons(b, kept),
							mset,
							globs,
							ctxinfo,
						)
					}
				}
			}
		}
	}
}

// Dispatches `-O2` binding-level simplification for `let` vs `let*`, reusing precomputed reversed `let*` env snapshots.
func xaO2SimplifyLetWith(hd any, bnds any, rbnds any, renvs any, body any, mset any, globs any, shad any, otenv any, osf any, ctxinfo any) any {
	if alEqual(alStr(hd), "let*") {
		return xaO2SimplifyLetstarLoop(rbnds, renvs, body, nil, mset, globs, ctxinfo)
	} else {
		bshad := xaSymSetAddList(xaO2LetBndNames(bnds, nil), shad)
		return xaO2SimplifyLetLoop(bnds, bnds, 0, body, mset, globs, shad, bshad, otenv, osf, ctxinfo, nil)
	}
}

// Explicit-stack list driver for `-O2` bottom-up AST simplification and constructor expansion.
func xaO2RwList(xs any, shad any, tenv any, sfenv any, cvenv any, kstk any, mset any, globs any, ctxinfo any) any {
	if (xs == nil) {
		return xaO2RwCont(nil, kstk, mset, globs, ctxinfo)
	} else {
		return xaO2RwEval(
			alHead(xs),
			shad,
			tenv,
			sfenv,
			cvenv,
			alCons([]any{0, nil, alTail(xs), shad, tenv, sfenv, cvenv}, kstk),
			mset,
			globs,
			ctxinfo,
		)
	}
}

// Explicit-stack rewriter simplifying `case` clause bodies while preserving key datums.
func xaO2RwClauses(cls any, shad any, tenv any, sfenv any, cvenv any, kstk any, mset any, globs any, ctxinfo any) any {
	if (cls == nil) {
		return xaO2RwCont(nil, kstk, mset, globs, ctxinfo)
	} else {
		cl0 := alHead(cls)
		return xaO2RwList(
			alTail(cl0),
			shad,
			tenv,
			sfenv,
			cvenv,
			alCons([]any{4, nil, alTail(cls), alHead(cl0), shad, tenv, sfenv, cvenv}, kstk),
			mset,
			globs,
			ctxinfo,
		)
	}
}

// Explicit-stack `-O2` rewriter evaluating `let`/`let*` RHSs and threading updated `shad`, `tenv`, `sfenv`, and `cvenv`.
func xaO2RwLet(hd any, args any, shad any, tenv any, sfenv any, cvenv any, kstk any, mset any, globs any, ctxinfo any) any {
	bnds := alHead(args)
	body := alTail(args)
	if (bnds == nil) {
		return xaO2RwList(
			body,
			shad,
			tenv,
			sfenv,
			cvenv,
			alCons([]any{9, hd, nil, shad, tenv, sfenv, nil, nil}, kstk),
			mset,
			globs,
			ctxinfo,
		)
	} else {
		b0 := alHead(bnds)
		isstar := alEq(hd, alSym("let*"))
		return xaO2RwEval(
			nth(1, b0),
			shad,
			tenv,
			sfenv,
			cvenv,
			alCons([]any{
				2,
				hd,
				nil,
				alTail(bnds),
				body,
				alHead(b0),
				shad,
				isstar,
				shad,
				tenv,
				tenv,
				sfenv,
				sfenv,
				cvenv,
				cvenv,
				nil,
			}, kstk),
			mset,
			globs,
			ctxinfo,
		)
	}
}

// Explicit-stack `-O2` rewriter simplifying every test and body expression of a `cond` form.
func xaO2RwCond(hd any, args any, shad any, tenv any, sfenv any, cvenv any, kstk any, mset any, globs any, ctxinfo any) any {
	if (args == nil) {
		return xaO2RwCont([]any{hd}, kstk, mset, globs, ctxinfo)
	} else {
		return xaO2RwList(
			alHead(args),
			shad,
			tenv,
			sfenv,
			cvenv,
			alCons([]any{3, nil, alTail(args), shad, tenv, sfenv, cvenv}, kstk),
			mset,
			globs,
			ctxinfo,
		)
	}
}

// Core explicit-stack `-O2` bottom-up AST rewriter dispatching special forms, shadowing, and simplification.
func xaO2RwEval(expr any, shad any, tenv any, sfenv any, cvenv any, kstk any, mset any, globs any, ctxinfo any) any {
	if (pairp(expr) == nil) {
		return xaO2RwCont(expr, kstk, mset, globs, ctxinfo)
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (symbolp(hd) == nil) {
			return xaO2RwList(expr, shad, tenv, sfenv, cvenv, kstk, mset, globs, ctxinfo)
		} else {
			__xar_case_k := hd
			switch __xar_case_k {
			case alSym("quote"):
				return xaO2RwCont(expr, kstk, mset, globs, ctxinfo)
			case alSym("let"), alSym("let*"):
				return xaO2RwLet(hd, args, shad, tenv, sfenv, cvenv, kstk, mset, globs, ctxinfo)
			case alSym("cond"):
				return xaO2RwCond(hd, args, shad, tenv, sfenv, cvenv, kstk, mset, globs, ctxinfo)
			case alSym("mv-let"):
				return xaO2RwEval(
					nth(1, args),
					shad,
					tenv,
					sfenv,
					cvenv,
					alCons([]any{
						6,
						alHead(args),
						alTail(alTail(args)),
						xaSymSetAddList(alHead(args), shad),
						xaTypEnvShadow(alHead(args), tenv),
						xaO2SfenvShadow(alHead(args), sfenv),
						xaO2SfenvShadow(alHead(args), cvenv),
					}, kstk),
					mset,
					globs,
					ctxinfo,
				)
			case alSym("lambda"):
				nshad := xaSymSetAddList(alHead(args), shad)
				ntenv := xaTypEnvShadow(alHead(args), tenv)
				nsf := xaO2SfenvShadow(alHead(args), sfenv)
				ncv := xaO2SfenvShadow(alHead(args), cvenv)
				return xaO2RwList(
					alTail(args),
					nshad,
					ntenv,
					nsf,
					ncv,
					alCons([]any{1, []any{hd, alHead(args)}}, kstk),
					mset,
					globs,
					ctxinfo,
				)
			case alSym("case"):
				return xaO2RwEval(
					alHead(args),
					shad,
					tenv,
					sfenv,
					cvenv,
					alCons([]any{5, hd, alTail(args), shad, tenv, sfenv, cvenv}, kstk),
					mset,
					globs,
					ctxinfo,
				)
			default:
				hn := alStr(hd)
				if ((alLen(hn) > 0) && (alAt(hn, 0) == 95)) {
					if alEqual(hn, "__xa_vec_lit") {
						return xaO2RwCont(expr, kstk, mset, globs, ctxinfo)
					} else if alEqual(hn, "__xa_setq") {
						return xaO2RwList(
							alTail(args),
							shad,
							tenv,
							sfenv,
							cvenv,
							alCons([]any{1, []any{hd, alHead(args)}}, kstk),
							mset,
							globs,
							ctxinfo,
						)
					} else {
						if ((args == nil) ||
							((pairp(alHead(args)) == nil) &&
								((alTail(args) == nil) || ((pairp(nth(1, args)) == nil) && (alTail(alTail(args)) == nil))))) {
							c1 := xaO2SimplifyCall(hd, args, shad)
							exp := func() any { if (pairp(c1) && alEq(alHead(c1), hd)) { return xaO2TryExpandCtorCall(hn, args, shad, ctxinfo, tenv, cvenv, mset) }; return nil }()
							return xaO2RwCont(
								func() any { if (exp == nil) { return c1 }; return alTail(exp) }(),
								kstk,
								mset,
								globs,
								ctxinfo,
							)
						} else {
							return xaO2RwList(
								args,
								shad,
								tenv,
								sfenv,
								cvenv,
								alCons([]any{8, hd, shad, tenv, cvenv}, kstk),
								mset,
								globs,
								ctxinfo,
							)
						}
					}
				} else if ((args == nil) ||
					((pairp(alHead(args)) == nil) &&
						((alTail(args) == nil) || ((pairp(nth(1, args)) == nil) && (alTail(alTail(args)) == nil))))) {
					c1 := xaO2SimplifyCall(hd, args, shad)
					exp := func() any { if (pairp(c1) && alEq(alHead(c1), hd)) { return xaO2TryExpandCtorCall(hn, args, shad, ctxinfo, tenv, cvenv, mset) }; return nil }()
					return xaO2RwCont(
						func() any { if (exp == nil) { return c1 }; return alTail(exp) }(),
						kstk,
						mset,
						globs,
						ctxinfo,
					)
				} else {
					return xaO2RwList(
						args,
						shad,
						tenv,
						sfenv,
						cvenv,
						alCons([]any{8, hd, shad, tenv, cvenv}, kstk),
						mset,
						globs,
						ctxinfo,
					)
				}
			}
		}
	}
}

// Continuation handler for `xa-o2-rw-eval` applying call simplification, ctor expansion, `let`/`mv-let`/`case` folding.
func xaO2RwCont(val any, kstk any, mset any, globs any, ctxinfo any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alVecRef(fr, 0)
		__xar_case_k := kind
		switch __xar_case_k {
		case 0:
			ndone := alCons(val, alVecRef(fr, 1))
			todo := alVecRef(fr, 2)
			if (todo == nil) {
				return xaO2RwCont(reverse(ndone), rem, mset, globs, ctxinfo)
			} else {
				return xaO2RwEval(
					alHead(todo),
					alVecRef(fr, 3),
					alVecRef(fr, 4),
					alVecRef(fr, 5),
					alVecRef(fr, 6),
					alCons([]any{
						0,
						ndone,
						alTail(todo),
						alVecRef(fr, 3),
						alVecRef(fr, 4),
						alVecRef(fr, 5),
						alVecRef(fr, 6),
					}, rem),
					mset,
					globs,
					ctxinfo,
				)
			}
		case 1:
			return xaO2RwCont(xaAppendFast(alVecRef(fr, 1), val), rem, mset, globs, ctxinfo)
		case 2:
			hd := alVecRef(fr, 1)
			vsym := alVecRef(fr, 5)
			ndone := alCons([]any{vsym, val}, alVecRef(fr, 2))
			btodo := alVecRef(fr, 3)
			body := alVecRef(fr, 4)
			cshad := alVecRef(fr, 6)
			isstar := alVecRef(fr, 7)
			oshad := alVecRef(fr, 8)
			ctenv := alVecRef(fr, 9)
			otenv := alVecRef(fr, 10)
			csf := alVecRef(fr, 11)
			osf := alVecRef(fr, 12)
			ccv := alVecRef(fr, 13)
			ocv := alVecRef(fr, 14)
			renvs := alVecRef(fr, 15)
			nrenvs := func() any { if alTruthy(isstar) { return alCons([]any{cshad, ctenv, csf}, renvs) }; return renvs }()
			bnm := func() any { if alTruthy(isstar) { return alStr(xaMacBndVar([]any{vsym, nil})) }; return nil }()
			inm := alAnd(isstar, func() any { return (!(xaSbHasP(bnm, mset) == nil)) })
			nshad := func() any { if alTruthy(isstar) { return xaAvlPut(bnm, true, cshad) }; return cshad }()
			ntenv := func() any {
				if alTruthy(isstar) {
					return xaAvlPut(
						bnm,
						func() any { if alTruthy(inm) { return 0 }; return xaO2RwInferTyp(val, ctenv, mset, ctxinfo) }(),
						ctenv,
					)
				} else {
					return ctenv
				}
			}()
			nsf := func() any {
				if alTruthy(isstar) {
					return xaAvlPut(
						bnm,
						func() any { if ((inm == nil) && alTruthy(xaO2RwStrictFixnumP(val, csf, cshad, ctenv, mset, ctxinfo))) { return true }; return nil }(),
						csf,
					)
				} else {
					return csf
				}
			}()
			ncv := func() any {
				if alTruthy(isstar) {
					return xaAvlPut(
						bnm,
						func() any { if alTruthy(inm) { return nil }; return xaO2RwVecElemTypes(val, cshad, ctenv, mset, ctxinfo) }(),
						ccv,
					)
				} else {
					return ccv
				}
			}()
			if (btodo == nil) {
				rbnds := func() any { if alTruthy(isstar) { return nil }; return reverse(ndone) }()
				fshad := func() any { if alTruthy(isstar) { return nshad }; return xaSymSetAddList(xaO2LetBndNames(rbnds, nil), cshad) }()
				ftenv := func() any { if alTruthy(isstar) { return ntenv }; return xaO2RwBindLetTenv(rbnds, otenv, mset, ctxinfo, otenv) }()
				fsf := func() any { if alTruthy(isstar) { return nsf }; return xaO2RwBindLetSfenv(rbnds, rbnds, oshad, otenv, osf, mset, ctxinfo, osf) }()
				fcv := func() any { if alTruthy(isstar) { return ncv }; return xaO2RwBindLetCvenv(rbnds, rbnds, oshad, otenv, ocv, mset, ctxinfo, ocv) }()
				return xaO2RwList(
					body,
					fshad,
					ftenv,
					fsf,
					fcv,
					alCons([]any{9, hd, rbnds, oshad, otenv, osf, ndone, nrenvs}, rem),
					mset,
					globs,
					ctxinfo,
				)
			} else {
				bn := alHead(btodo)
				return xaO2RwEval(
					nth(1, bn),
					nshad,
					ntenv,
					nsf,
					ncv,
					alCons([]any{
						2,
						hd,
						ndone,
						alTail(btodo),
						body,
						alHead(bn),
						nshad,
						isstar,
						oshad,
						ntenv,
						otenv,
						nsf,
						osf,
						ncv,
						ocv,
						nrenvs,
					}, rem),
					mset,
					globs,
					ctxinfo,
				)
			}
		case 3:
			ndone := alCons(val, alVecRef(fr, 1))
			todo := alVecRef(fr, 2)
			if (todo == nil) {
				return xaO2RwCont(alCons(alSym("cond"), reverse(ndone)), rem, mset, globs, ctxinfo)
			} else {
				return xaO2RwList(
					alHead(todo),
					alVecRef(fr, 3),
					alVecRef(fr, 4),
					alVecRef(fr, 5),
					alVecRef(fr, 6),
					alCons([]any{
						3,
						ndone,
						alTail(todo),
						alVecRef(fr, 3),
						alVecRef(fr, 4),
						alVecRef(fr, 5),
						alVecRef(fr, 6),
					}, rem),
					mset,
					globs,
					ctxinfo,
				)
			}
		case 4:
			ncl := alCons(alVecRef(fr, 3), val)
			ndone := alCons(ncl, alVecRef(fr, 1))
			todo := alVecRef(fr, 2)
			if (todo == nil) {
				return xaO2RwCont(reverse(ndone), rem, mset, globs, ctxinfo)
			} else {
				nxt := alHead(todo)
				return xaO2RwList(
					alTail(nxt),
					alVecRef(fr, 4),
					alVecRef(fr, 5),
					alVecRef(fr, 6),
					alVecRef(fr, 7),
					alCons([]any{
						4,
						ndone,
						alTail(todo),
						alHead(nxt),
						alVecRef(fr, 4),
						alVecRef(fr, 5),
						alVecRef(fr, 6),
						alVecRef(fr, 7),
					}, rem),
					mset,
					globs,
					ctxinfo,
				)
			}
		case 5:
			return xaO2RwClauses(
				alVecRef(fr, 2),
				alVecRef(fr, 3),
				alVecRef(fr, 4),
				alVecRef(fr, 5),
				alVecRef(fr, 6),
				alCons([]any{10, alVecRef(fr, 1), val, alVecRef(fr, 3)}, rem),
				mset,
				globs,
				ctxinfo,
			)
		case 6:
			return xaO2RwList(
				alVecRef(fr, 2),
				alVecRef(fr, 3),
				alVecRef(fr, 4),
				alVecRef(fr, 5),
				alVecRef(fr, 6),
				alCons([]any{7, alVecRef(fr, 1), val}, rem),
				mset,
				globs,
				ctxinfo,
			)
		case 7:
			return xaO2RwCont(xaO2SimplifyMvlet(alVecRef(fr, 1), alVecRef(fr, 2), val), rem, mset, globs, ctxinfo)
		case 8:
			hd := alVecRef(fr, 1)
			shad := alVecRef(fr, 2)
			c1 := xaO2SimplifyCall(hd, val, shad)
			exp := func() any { if (pairp(c1) && alEq(alHead(c1), hd)) { return xaO2TryExpandCtorCall(alStr(hd), val, shad, ctxinfo, alVecRef(fr, 3), alVecRef(fr, 4), mset) }; return nil }()
			return xaO2RwCont(
				func() any { if (exp == nil) { return c1 }; return alTail(exp) }(),
				rem,
				mset,
				globs,
				ctxinfo,
			)
		case 9:
			return xaO2RwCont(
				xaO2SimplifyLetWith(
					alVecRef(fr, 1),
					alVecRef(fr, 2),
					alVecRef(fr, 6),
					alVecRef(fr, 7),
					val,
					mset,
					globs,
					alVecRef(fr, 3),
					alVecRef(fr, 4),
					alVecRef(fr, 5),
					ctxinfo,
				),
				rem,
				mset,
				globs,
				ctxinfo,
			)
		default:
			return xaO2RwCont(
				xaO2SimplifyCase(alVecRef(fr, 1), alVecRef(fr, 2), val, alVecRef(fr, 3)),
				rem,
				mset,
				globs,
				ctxinfo,
			)
		}
	}
}

// Looks up a symbol's 0-based positional index in a constructor/accessor parameter list.
func xaO2CtorParamIdx(s any, params any, idx any) any {
	if (params == nil) {
		return nil
	} else if alEqual(alStr(s), alStr(alHead(params))) {
		return idx
	} else {
		return xaO2CtorParamIdx(s, alTail(params), (idx + 1))
	}
}

// Explicit-stack parameter-to-argument substitution used when inlining generated struct/ADT constructors
// and predicates.
func xaO2CtorSubstEval(expr any, params any, args any, kstk any) any {
	if symbolp(expr) {
		pi := xaO2CtorParamIdx(expr, params, 0)
		return xaO2CtorSubstCont(
			func() any { if (pi == nil) { return expr }; return nth(pi, args) }(),
			kstk,
			params,
			args,
		)
	} else if (pairp(expr) == nil) {
		return xaO2CtorSubstCont(expr, kstk, params, args)
	} else {
		hd := alHead(expr)
		if (symbolp(hd) && (alEqual(alStr(hd), "quote") || alEqual(alStr(hd), "__xa_vec_lit"))) {
			return xaO2CtorSubstCont(expr, kstk, params, args)
		} else {
			return xaO2CtorSubstList(expr, kstk, params, args)
		}
	}
}

// Explicit-stack list helper substituting constructor parameters across subexpressions.
func xaO2CtorSubstList(xs any, kstk any, params any, args any) any {
	if (xs == nil) {
		return xaO2CtorSubstCont(nil, kstk, params, args)
	} else {
		return xaO2CtorSubstEval(alHead(xs), params, args, alCons([]any{nil, alTail(xs)}, kstk))
	}
}

// Continuation step of `xa-o2-ctor-subst-eval` rebuilding substituted lists.
func xaO2CtorSubstCont(val any, kstk any, params any, args any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		ndone := alCons(val, alHead(fr))
		todo := nth(1, fr)
		if (todo == nil) {
			return xaO2CtorSubstCont(reverse(ndone), rem, params, args)
		} else {
			return xaO2CtorSubstEval(alHead(todo), params, args, alCons([]any{ndone, alTail(todo)}, rem))
		}
	}
}

// Recognizes a 1-arg `(quote sym)` expression (struct tag marker).
func xaO2QuotedSymP(e any) any {
	return (pairp(e) &&
		symbolp(alHead(e)) &&
		alEqual(alStr(alHead(e)), "quote") &&
		pairp(alTail(e)) &&
		(alTail(alTail(e)) == nil) &&
		symbolp(nth(1, e)))
}

// Recognizes a unary call `(fnm pname)` inside generated struct/ADT predicate and accessor bodies.
func xaO2VarCall1P(e any, fnm any, pname any) any {
	return alAnd(
		pairp(e),
		func() any {
			return alAnd(
				symbolp(alHead(e)),
				func() any {
					return alAnd(
						alEqual(alStr(alHead(e)), fnm),
						func() any {
							return alAnd(
								pairp(alTail(e)),
								func() any {
									return alAnd((alTail(alTail(e)) == nil), func() any { return xaO2IsVarP(nth(1, e), pname) })
								},
							)
						},
					)
				},
			)
		},
	)
}

// Recognizes `(vec-ref pname 0)` reading the discriminant tag slot inside generated predicate/accessor bodies.
func xaO2VecRef0P(e any, pname any) any {
	return alAnd(
		pairp(e),
		func() any {
			return alAnd(
				symbolp(alHead(e)),
				func() any {
					return alAnd(
						alEqual(alStr(alHead(e)), "vec-ref"),
						func() any {
							return alAnd(
								alEqual(xaListLen(alTail(e)), 2),
								func() any {
									return alAnd(xaO2IsVarP(nth(1, e), pname), func() any { return alEqual(nth(2, e), 0) })
								},
							)
						},
					)
				},
			)
		},
	)
}

// Verifies a struct/ADT constructor body passes tag slot 0 followed by formal parameters in exact order.
func xaO2CtorDirectElemsP(xs any, params any, idx any) any {
	if (xs == nil) {
		return (params == nil)
	} else {
		x := alHead(xs)
		if (alEqual(idx, 0) && (numberp(x) || alTruthy(xaO2QuotedSymP(x)))) {
			return xaO2CtorDirectElemsP(alTail(xs), params, (idx + 1))
		} else if (pairp(params) && symbolp(x) && alEqual(alStr(x), alStr(alHead(params)))) {
			return xaO2CtorDirectElemsP(alTail(xs), alTail(params), (idx + 1))
		} else {
			return nil
		}
	}
}

// Verifies a call-site argument statically matches a constructor/accessor parameter's exact gradual type
// before inlining.
func xaO2CtorArgMatchP(arg any, pt any, tenv any, mset any, curfn any, ftypes any, stypes any, funs any) any {
	if ((pt == nil) || alEqual(pt, 0) || alEqual(pt, "bool")) {
		return true
	} else {
		atyp := xaTypEval(arg, tenv, nil, []any{curfn, ftypes, stypes, mset, alSym("sound"), funs})
		return alEqual(atyp, pt)
	}
}

// Verifies every call argument satisfies `xa-o2-ctor-arg-match-p` so inlining skips no required parameter type check.
func xaO2CtorArgsOkP(args any, ptypes any, tenv any, mset any, curfn any, ftypes any, stypes any, funs any) any {
	if (args == nil) {
		return true
	} else {
		pt := func() any { if (ptypes == nil) { return 0 }; return alHead(ptypes) }()
		rpt := func() any { if (ptypes == nil) { return nil }; return alTail(ptypes) }()
		if alTruthy(xaO2CtorArgMatchP(alHead(args), pt, tenv, mset, curfn, ftypes, stypes, funs)) {
			return xaO2CtorArgsOkP(alTail(args), rpt, tenv, mset, curfn, ftypes, stypes, funs)
		} else {
			return nil
		}
	}
}

// Checks that every builtin/special name required by an inlined body is unshadowed at the call site.
func xaO2CtorAllSymsUnshadP(names any, shad any) any {
	if (names == nil) {
		return true
	} else if alTruthy(xaO2ShadowedP(alHead(names), shad)) {
		return nil
	} else {
		return xaO2CtorAllSymsUnshadP(alTail(names), shad)
	}
}

// Checks that names are unshadowed in both `shad` and `tenv` before hygiene-sensitive constructor/predicate expansion.
func xaO2CtorSymsUnshadTenvP(names any, shad any, tenv any) any {
	if (names == nil) {
		return true
	} else if (alTruthy(xaO2ShadowedP(alHead(names), shad)) || (!(xaSbHasP(alHead(names), tenv) == nil))) {
		return nil
	} else {
		return xaO2CtorSymsUnshadTenvP(alTail(names), shad, tenv)
	}
}

// Ensures none of the callee's own parameter names shadow the primitive ops used in its body.
func xaO2CtorNoParamCollideP(names any, params any) any {
	if (names == nil) {
		return true
	} else if (!(xaO2CtorParamIdx(alSym(alHead(names)), params, 0) == nil)) {
		return nil
	} else {
		return xaO2CtorNoParamCollideP(alTail(names), params)
	}
}

// Verifies all free symbols and required ops in a constructor/accessor/predicate body are unshadowed at the call site.
func xaO2CtorBodyHygienicP(b0 any, params any, ops any, shad any, tenv any) any {
	bnd := xaSymSetAddList(params, nil)
	frees := alTail(xaFreeVarsLoop([]any{alCons(b0, bnd)}, shad, nil, nil))
	return alAnd(
		xaO2CtorNoParamCollideP(ops, params),
		func() any {
			return alAnd(
				xaO2CtorSymsUnshadTenvP(ops, shad, tenv),
				func() any {
					return xaO2CtorSymsUnshadTenvP(frees, shad, tenv)
				},
			)
		},
	)
}

// Recognizes the `(and (fx= (vec-len x) k) (eq (vec-ref x 0) tag))` shape generated for struct/ADT predicates.
func xaO2PredTailMatchP(e any, pname any, numonly any) any {
	if ((pairp(e) == nil) || (symbolp(alHead(e)) == nil) || (!(alEqual(alStr(alHead(e)), "and")))) {
		return nil
	} else {
		ea := alTail(e)
		return alAnd(
			alEqual(xaListLen(ea), 2),
			func() any {
				return func() any {
					c1 := nth(0, ea)
					c2 := nth(1, ea)
					return alAnd(
						pairp(c1),
						func() any {
							return alAnd(
								symbolp(alHead(c1)),
								func() any {
									return alAnd(
										alEqual(alStr(alHead(c1)), "fx="),
										func() any {
											return alAnd(
												alEqual(xaListLen(alTail(c1)), 2),
												func() any {
													return alAnd(
														xaO2VarCall1P(nth(1, c1), "vec-len", pname),
														func() any {
															return alAnd(
																numberp(nth(2, c1)),
																func() any {
																	return alAnd(
																		(nth(2, c1) >= 1),
																		func() any {
																			return alAnd(
																				pairp(c2),
																				func() any {
																					return alAnd(
																						symbolp(alHead(c2)),
																						func() any {
																							return alAnd(
																								alEqual(alStr(alHead(c2)), "eq"),
																								func() any {
																									return alAnd(
																										alEqual(xaListLen(alTail(c2)), 2),
																										func() any {
																											return alAnd(
																												xaO2VecRef0P(nth(1, c2), pname),
																												func() any {
																													return func() any { if alTruthy(numonly) { return numberp(nth(2, c2)) }; return xaO2QuotedSymP(nth(2, c2)) }()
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
								},
							)
						},
					)
				}()
			},
		)
	}
}

// Recognizes the tag-and-length-checked `if` shape generated for ADT variant field accessors.
func xaO2AdtAccBodyP(b0 any, pname any, shad any) any {
	if ((pairp(b0) == nil) || (symbolp(alHead(b0)) == nil) || (!(alEqual(alStr(alHead(b0)), "if")))) {
		return nil
	} else {
		args := alTail(b0)
		if ((!(alEqual(xaListLen(args), 3))) ||
			(xaO2CtorAllSymsUnshadP([]any{"if", "and", "vecp", "fx=", "vec-len", "eq", "vec-ref"}, shad) == nil)) {
			return nil
		} else {
			tst := nth(0, args)
			thn := nth(1, args)
			els := nth(2, args)
			eh := func() any { if (pairp(els) && symbolp(alHead(els))) { return alStr(alHead(els)) }; return "" }()
			return alAnd(
				pairp(tst),
				func() any {
					return alAnd(
						symbolp(alHead(tst)),
						func() any {
							return alAnd(
								alEqual(alStr(alHead(tst)), "and"),
								func() any {
									return alAnd(
										alEqual(xaListLen(alTail(tst)), 2),
										func() any {
											return alAnd(
												xaO2VarCall1P(nth(1, tst), "vecp", pname),
												func() any {
													return alAnd(
														xaO2PredTailMatchP(nth(2, tst), pname, true),
														func() any {
															return alAnd(
																pairp(thn),
																func() any {
																	return alAnd(
																		symbolp(alHead(thn)),
																		func() any {
																			return alAnd(
																				alEqual(alStr(alHead(thn)), "vec-ref"),
																				func() any {
																					return alAnd(
																						alEqual(xaListLen(alTail(thn)), 2),
																						func() any {
																							return alAnd(
																								xaO2IsVarP(nth(1, thn), pname),
																								func() any {
																									return (numberp(nth(2, thn)) &&
																										(nth(2, thn) >= 1) &&
																										(alEqual(eh, "__xa_b_error") || (alEqual(eh, "error") && (xaO2ShadowedP("error", shad) == nil))) &&
																										alEqual(xaListLen(alTail(els)), 1) &&
																										stringp(nth(1, els)) &&
																										(alLen(nth(1, els)) >= 27) &&
																										alEqual(alSub(nth(1, els), 0, 27), "ADT accessor tag mismatch: "))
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
				},
			)
		}
	}
}

// Recognizes generated struct (`__xa_raw_*_struct_p` or `and`) and ADT variant (`if`) predicate bodies eligible for AST-level inlining.
func xaO2PredBodyP(b0 any, pname any, shad any) any {
	if ((pairp(b0) == nil) || (symbolp(alHead(b0)) == nil)) {
		return nil
	} else {
		hn := alStr(alHead(b0))
		if (alEqual(hn, "__xa_raw_f64_struct_p") || alEqual(hn, "__xa_raw_i64_struct_p")) {
			return alAnd(
				alEqual(xaListLen(alTail(b0)), 3),
				func() any {
					return alAnd(
						xaO2IsVarP(nth(1, b0), pname),
						func() any {
							return alAnd(
								numberp(nth(2, b0)),
								func() any {
									return alAnd((nth(2, b0) >= 1), func() any { return xaO2QuotedSymP(nth(3, b0)) })
								},
							)
						},
					)
				},
			)
		} else if (xaO2CtorAllSymsUnshadP([]any{"and", "if", "vecp", "fx=", "vec-len", "eq", "vec-ref"}, shad) == nil) {
			return nil
		} else if alEqual(hn, "and") {
			return alAnd(
				alEqual(xaListLen(alTail(b0)), 2),
				func() any {
					return alAnd(
						alOr(
							xaO2VarCall1P(nth(1, b0), "__xa_plain_vec_p", pname),
							func() any {
								return xaO2VarCall1P(nth(1, b0), "vecp", pname)
							},
						),
						func() any {
							return xaO2PredTailMatchP(nth(2, b0), pname, nil)
						},
					)
				},
			)
		} else if alEqual(hn, "if") {
			return alAnd(
				alEqual(xaListLen(alTail(b0)), 3),
				func() any {
					return alAnd(
						xaO2VarCall1P(nth(1, b0), "vecp", pname),
						func() any {
							return alAnd(
								(nth(3, b0) == nil),
								func() any {
									return func() any {
										sub := nth(2, b0)
										return alAnd(
											pairp(sub),
											func() any {
												return alAnd(
													symbolp(alHead(sub)),
													func() any {
														return alAnd(
															alEqual(alStr(alHead(sub)), "if"),
															func() any {
																return alAnd(
																	alEqual(xaListLen(alTail(sub)), 3),
																	func() any {
																		return alAnd(
																			(nth(3, sub) == nil),
																			func() any {
																				return func() any {
																					c1 := nth(1, sub)
																					c2 := nth(2, sub)
																					return alAnd(
																						pairp(c1),
																						func() any {
																							return alAnd(
																								symbolp(alHead(c1)),
																								func() any {
																									return alAnd(
																										alEqual(alStr(alHead(c1)), "fx="),
																										func() any {
																											return alAnd(
																												alEqual(xaListLen(alTail(c1)), 2),
																												func() any {
																													return alAnd(
																														xaO2VarCall1P(nth(1, c1), "vec-len", pname),
																														func() any {
																															return alAnd(
																																numberp(nth(2, c1)),
																																func() any {
																																	return alAnd(
																																		(nth(2, c1) >= 1),
																																		func() any {
																																			return alAnd(
																																				pairp(c2),
																																				func() any {
																																					return alAnd(
																																						symbolp(alHead(c2)),
																																						func() any {
																																							return alAnd(
																																								alEqual(alStr(alHead(c2)), "eq"),
																																								func() any {
																																									return alAnd(
																																										alEqual(xaListLen(alTail(c2)), 2),
																																										func() any {
																																											return alAnd(xaO2VecRef0P(nth(1, c2), pname), func() any { return numberp(nth(2, c2)) })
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
											},
										)
									}()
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
}

// Checks that an argument is an unmutated local variable so expanding a predicate/accessor evaluates it
// without side effects.
func xaO2CtorLocalImmutSymP(a any, tenv any, mset any) any {
	return (symbolp(a) && (!(xaSbHasP(alStr(a), tenv) == nil)) && (xaSbHasP(alStr(a), mset) == nil))
}

// Confirms an expanded constructor/accessor expression statically preserves its declared return type
// under sound type evaluation (never trusting unchecked boxed-struct fields).
func xaO2CtorRetOkP(hn any, bh any, b0 any, params any, ptypes any, rtype any, ftypes any, stypes any, funs any) any {
	if ((rtype == nil) || alEqual(rtype, 0) || alEqual(rtype, "bool")) {
		return true
	} else if alEqual(bh, "vec-ref") {
		return nil
	} else if (alEqual(bh, "__xa_raw_i64_ref") && alEqual(rtype, 1)) {
		return xaTypStypesHasRi64RefP(hn, []any{b0}, stypes)
	} else {
		cenv := xaTypEnvBindParams(params, ptypes, nil)
		return alEqual(xaTypEval(b0, cenv, nil, []any{hn, ftypes, stypes, nil, alSym("sound"), funs}), rtype)
	}
}

// Checks whether an accessor's field at `idx` is statically proven to satisfy its declared return type
// `rtype`, via a trivial return type, an unmutated local constructed via `(vec ...)`, or a direct `(vec ...)`.
func xaO2CtorFieldProvenP(arg any, idx any, rtype any, shad any, tenv any, cvenv any, mset any, curfn any, ftypes any, stypes any, funs any) any {
	if ((rtype == nil) || alEqual(rtype, 0) || alEqual(rtype, "bool")) {
		return true
	} else if symbolp(arg) {
		if (!(xaSbHasP(alStr(arg), mset) == nil)) {
			return nil
		} else {
			ets := xaSbGetVal(alStr(arg), cvenv)
			return ((!(ets == nil)) && (idx >= 0) && (idx < xaListLen(ets)) && alEqual(nth(idx, ets), rtype))
		}
	} else if (pairp(arg) &&
		symbolp(alHead(arg)) &&
		alEqual(alStr(alHead(arg)), "vec") &&
		(xaO2ShadowedP("vec", shad) == nil)) {
		elems := alTail(arg)
		return ((idx >= 0) &&
			(idx < xaListLen(elems)) &&
			alEqual(xaTypEval(nth(idx, elems), tenv, nil, []any{curfn, ftypes, stypes, mset, alSym("sound"), funs}), rtype))
	} else {
		return nil
	}
}

// Hygienically expands direct calls to generated struct/ADT constructors, accessors, and predicates so
// `-O2` SRA/CSE can optimize them without dropping required field return guards on forged boxed structs/ADTs.
func xaO2TryExpandCtorCall(hn any, args any, shad any, ctxinfo any, tenv any, cvenv any, mset any) any {
	curfn := nth(0, ctxinfo)
	funs := nth(1, ctxinfo)
	tfn := nth(2, ctxinfo)
	typtbl := nth(3, ctxinfo)
	if ((typtbl == nil) ||
		alEqual(hn, curfn) ||
		(!(xaO2ShadowedP(hn, shad) == nil)) ||
		(!(xaBuiltinInfo(hn) == nil)) ||
		alTruthy(xaTraceMatchesP(tfn, hn))) {
		return nil
	} else {
		frec := xaSbGetVal(hn, funs)
		if (frec == nil) {
			return nil
		} else {
			arity := nth(1, frec)
			params := nth(2, frec)
			body := nth(3, frec)
			if ((body == nil) || (!(alTail(body) == nil)) || (!(alEqual(xaListLen(args), arity)))) {
				return nil
			} else {
				b0 := alHead(body)
				if ((pairp(b0) == nil) || (symbolp(alHead(b0)) == nil)) {
					return nil
				} else {
					bh := alStr(alHead(b0))
					ftypes := alHead(typtbl)
					stypes := alHead(alTail(typtbl))
					fthit := xaSbGetVal(hn, ftypes)
					ptypes := func() any { if (fthit == nil) { return nil }; return alHead(fthit) }()
					rtype := func() any { if (fthit == nil) { return 0 }; return alTail(fthit) }()
					if ((alEqual(bh, "vec") ||
							alEqual(bh, "__xa_raw_f64_struct") ||
							(alEqual(bh, "__xa_raw_i64_struct") && alTruthy(xaTypStypesHasRi64CtorP(hn, body, stypes)))) &&
						(!(fthit == nil)) &&
						alEqual(xaListLen(ptypes), arity) &&
						alTruthy(xaO2CtorDirectElemsP(alTail(b0), params, 0)) &&
						alTruthy(xaO2CtorBodyHygienicP(b0, params, []any{bh}, shad, tenv)) &&
						alTruthy(xaO2CtorArgsOkP(args, ptypes, tenv, mset, curfn, ftypes, stypes, funs)) &&
						alTruthy(xaO2CtorRetOkP(hn, bh, b0, params, ptypes, rtype, ftypes, stypes, funs))) {
						return alCons(alSym("expanded"), xaO2CtorSubstEval(b0, params, args, nil))
					} else if (alEqual(arity, 1) &&
						(!(fthit == nil)) &&
						alEqual(xaListLen(ptypes), 1) &&
						alTruthy(xaO2CtorLocalImmutSymP(alHead(args), tenv, mset)) &&
						alTruthy(xaO2AdtAccBodyP(b0, alStr(alHead(params)), shad)) &&
						alTruthy(xaO2CtorBodyHygienicP(
							b0,
							params,
							func() any { if alEqual(alStr(alHead(nth(3, b0))), "__xa_b_error") { return []any{"if", "and", "vecp", "fx=", "vec-len", "eq", "vec-ref"} }; return []any{"if", "and", "vecp", "fx=", "vec-len", "eq", "vec-ref", "error"} }(),
							shad,
							tenv,
						)) &&
						alTruthy(xaO2CtorArgMatchP(alHead(args), alHead(ptypes), tenv, mset, curfn, ftypes, stypes, funs)) &&
						alTruthy(xaO2CtorFieldProvenP(
							alHead(args),
							nth(2, nth(2, b0)),
							rtype,
							shad,
							tenv,
							cvenv,
							mset,
							curfn,
							ftypes,
							stypes,
							funs,
						))) {
						return alCons(alSym("expanded"), xaO2CtorSubstEval(b0, params, args, nil))
					} else if (alEqual(arity, 1) &&
						(!(fthit == nil)) &&
						alEqual(xaListLen(ptypes), 1) &&
						alEqual(xaListLen(alTail(b0)), 2) &&
						(alEqual(bh, "vec-ref") || alEqual(bh, "__xa_raw_f64_ref") || alEqual(bh, "__xa_raw_i64_ref")) &&
						alTruthy(xaO2IsVarP(nth(1, b0), alStr(alHead(params)))) &&
						numberp(nth(2, b0)) &&
						(nth(2, b0) >= 1) &&
						alTruthy(xaO2CtorBodyHygienicP(b0, params, []any{bh}, shad, tenv)) &&
						alTruthy(xaO2CtorArgMatchP(alHead(args), alHead(ptypes), tenv, mset, curfn, ftypes, stypes, funs)) &&
						(alTruthy(xaO2CtorRetOkP(hn, bh, b0, params, ptypes, rtype, ftypes, stypes, funs)) ||
							(alEqual(bh, "vec-ref") &&
								alTruthy(xaO2CtorFieldProvenP(
									alHead(args),
									nth(2, b0),
									rtype,
									shad,
									tenv,
									cvenv,
									mset,
									curfn,
									ftypes,
									stypes,
									funs,
								))))) {
						return alCons(alSym("expanded"), []any{alHead(b0), alHead(args), nth(2, b0)})
					} else if (alEqual(arity, 1) &&
						((fthit == nil) || alEqual(xaListLen(ptypes), 1)) &&
						alTruthy(xaO2CtorLocalImmutSymP(alHead(args), tenv, mset)) &&
						alTruthy(xaO2PredBodyP(b0, alStr(alHead(params)), shad)) &&
						alTruthy(xaO2CtorBodyHygienicP(
							b0,
							params,
							[]any{
								"and",
								"if",
								"vecp",
								"__xa_plain_vec_p",
								"__xa_raw_f64_struct_p",
								"__xa_raw_i64_struct_p",
								"fx=",
								"vec-len",
								"eq",
								"vec-ref",
							},
							shad,
							tenv,
						)) &&
						alTruthy(xaO2CtorArgMatchP(
							alHead(args),
							func() any { if (ptypes == nil) { return 0 }; return alHead(ptypes) }(),
							tenv,
							mset,
							curfn,
							ftypes,
							stypes,
							funs,
						))) {
						return alCons(alSym("expanded"), xaO2CtorSubstEval(b0, params, args, nil))
					} else {
						return nil
					}
				}
			}
		}
	}
}

// Iterates `-O2` AST rewriting on one function body up to 5 rounds with precomputed parameter shadow set `pseed`, returning `(body . changed-p)`.
func xaO2RwFixptPseed(body any, pseed any, funs any, mset any, globs any, ctxinfo any, tenv0 any, sfenv0 any, iter any, chg any) any {
	nshad := xaO2BshadLoop(body, pseed)
	nbody := xaO2RwList(body, nshad, tenv0, sfenv0, nil, nil, mset, globs, ctxinfo)
	if alTruthy(xaAstEqualP(nbody, body)) {
		return alCons(nbody, chg)
	} else if (iter >= 4) {
		return alCons(nbody, true)
	} else {
		return xaO2RwFixptPseed(nbody, pseed, funs, mset, globs, ctxinfo, tenv0, sfenv0, (iter + 1), true)
	}
}

// Rewrites every module function under `-O2`, reusing and updating cached `mres-tbl` entries, and returns `(list updated-funs changed-p updated-mres-tbl)`.
func xaO2RwDefunsLoopMres(names any, funs any, globs any, fseed any, tfn any, typtbl any, totaltbl0 any, noalloc0 any, fncaps any, hasraw any, retcnts any, mresTbl any, chg any, utbl any) any {
	if (names == nil) {
		return []any{funs, chg, mresTbl}
	} else {
		fn := alHead(names)
		frec := xaSbGetVal(fn, funs)
		params := nth(2, frec)
		body := nth(3, frec)
		ft0 := func() any { if (typtbl == nil) { return nil }; return alHead(typtbl) }()
		fhit := xaSbGetVal(fn, ft0)
		ptypes := func() any { if (fhit == nil) { return nil }; return alHead(fhit) }()
		mhit := xaSbGetVal(fn, mresTbl)
		mres := func() any { if (!(mhit == nil)) { return mhit }; return xaAnalyzeFnBodyWith(params, body) }()
		mset := nth(2, mres)
		allowbig := xaO2RawI64CtorBodyP(fn, body, typtbl)
		tenv0 := xaTypEnvBindParams(params, ptypes, nil)
		sfenv0 := xaO2SfenvInitParams(params, ptypes, allowbig, mset, nil)
		ctxinfo := []any{
			fn,
			funs,
			tfn,
			typtbl,
			totaltbl0,
			noalloc0,
			fncaps,
			globs,
			hasraw,
			retcnts,
			xaO2FnUniqNames(fn, params, body, utbl),
		}
		pseed := xaO2BshadNames(params, xaSymSetAddList(params, fseed))
		rw := xaO2RwFixptPseed(body, pseed, funs, mset, globs, ctxinfo, tenv0, sfenv0, 0, nil)
		nbody := alHead(rw)
		fchg := alTail(rw)
		nfuns := func() any { if alTruthy(fchg) { return xaSbPut(fn, []any{nth(0, frec), nth(1, frec), params, nbody}, funs) }; return funs }()
		nmres := func() any { if alTruthy(fchg) { return xaSbPut(fn, xaAnalyzeFnBodyWith(params, nbody), mresTbl) }; return mresTbl }()
		return xaO2RwDefunsLoopMres(
			alTail(names),
			nfuns,
			globs,
			fseed,
			tfn,
			typtbl,
			totaltbl0,
			noalloc0,
			fncaps,
			hasraw,
			retcnts,
			nmres,
			alOr(chg, func() any { return fchg }),
			utbl,
		)
	}
}

// Recognizes `(cdr vname)` when tracking FBIP linear-spine list traversal.
func xaO2IsCdrOfP(expr any, vname any) any {
	return alAnd(
		pairp(expr),
		func() any {
			return alAnd(
				symbolp(alHead(expr)),
				func() any {
					return alAnd(
						alEqual(alStr(alHead(expr)), "cdr"),
						func() any {
							return alAnd(
								alEqual(xaListLen(alTail(expr)), 1),
								func() any {
									return xaO2IsVarP(nth(1, expr), vname)
								},
							)
						},
					)
				},
			)
		},
	)
}

// Initializes `kenv` (`f64` vs `gpr` register class) and `tenv` from a function's formal parameters.
func xaO2F64abiBindParams(params any, ptypes any, kenv any, tenv any) any {
	if (params == nil) {
		return alCons(kenv, tenv)
	} else {
		p := alStr(alHead(params))
		pt := func() any { if (ptypes == nil) { return 0 }; return alHead(ptypes) }()
		rpt := func() any { if (ptypes == nil) { return nil }; return alTail(ptypes) }()
		return xaO2F64abiBindParams(
			alTail(params),
			rpt,
			xaAvlPut(
				p,
				func() any { if alEqual(pt, "f64") { return alSym("f64") }; return alSym("gpr") }(),
				kenv,
			),
			xaAvlPut(p, pt, tenv),
		)
	}
}

// Returns the field count (1-6) if a concrete struct uses unboxed raw-f64 layout, else `0`.
func xaO2F64abiStRawF64Nf(st any, stypes any) any {
	if alTruthy(xaTypStypesGenericP(st, stypes)) {
		return 0
	} else {
		rec := xaTypStypesRec(st, stypes)
		if (rec == nil) {
			return 0
		} else {
			nf := alHead(rec)
			if ((nf >= 1) && (nf <= 6) && alTruthy(xaTypAllF64FieldsP(alTail(rec)))) {
				return nf
			} else {
				return 0
			}
		}
	}
}

// Recognizes 1-arg generated `__xa_raw_f64_ref` struct accessors and returns `(struct-type . field-idx)`
// for inline `$f64` lowering.
func xaO2F64abiRawAccFnInfo(hn any, funs any, ftypes any, stypes any) any {
	frec := xaSbGetVal(hn, funs)
	if (frec == nil) {
		return nil
	} else {
		ps := nth(2, frec)
		bd := nth(3, frec)
		if (pairp(ps) && (alTail(ps) == nil) && pairp(bd) && (alTail(bd) == nil)) {
			b0 := alHead(bd)
			if (pairp(b0) && symbolp(alHead(b0)) && alEqual(xaListLen(alTail(b0)), 2)) {
				bh := alStr(alHead(b0))
				ba0 := nth(1, b0)
				ci := nth(2, b0)
				if (alEqual(bh, "__xa_raw_f64_ref") &&
					symbolp(ba0) &&
					alEqual(alStr(ba0), alStr(alHead(ps))) &&
					numberp(ci) &&
					(ci >= 1) &&
					(ci <= 6)) {
					fthit := xaSbGetVal(hn, ftypes)
					pt := func() any { if (fthit == nil) { return 0 }; return alHead(fthit) }()
					if (stringp(pt) && (xaO2F64abiStRawF64Nf(pt, stypes) >= ci)) {
						return alCons(pt, ci)
					} else {
						return nil
					}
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
}

// Infers an expression's gradual type during `$f64` dual-entry ABI verification.
func xaO2F64abiExprTyp(expr any, tenv any, ftypes any, stypes any, funs any, fn any) any {
	return xaTypEval(expr, tenv, nil, []any{fn, ftypes, stypes, nil, alSym("sound"), funs})
}

// Verifies an expression evaluates to a tagged fixnum in a GPR during `$f64` ABI checking.
func xaO2F64abiFixexprP(expr any, kenv any, tenv any, ftypes any, stypes any, funs any, fn any) any {
	if (numberp(expr) && alTruthy(xaFixnumFits(expr))) {
		return true
	} else if symbolp(expr) {
		nm := alStr(expr)
		return (alEqual(alTail(xaAvlGet(nm, kenv)), alSym("gpr")) && alEqual(alTail(xaAvlGet(nm, tenv)), 1))
	} else {
		return alEqual(xaO2F64abiExprTyp(expr, tenv, ftypes, stypes, funs, fn), 1)
	}
}

// Verifies a GPR argument expression matches a `$f64` callee's non-`f64` parameter type.
func xaO2F64abiGprArgOkP(arg any, pt any, kenv any, tenv any, ftypes any, stypes any, funs any, fn any) any {
	if ((pt == nil) || alEqual(pt, 0) || alEqual(pt, "bool")) {
		return true
	} else if alEqual(pt, 1) {
		return xaO2F64abiFixexprP(arg, kenv, tenv, ftypes, stypes, funs, fn)
	} else {
		at := xaO2F64abiExprTyp(arg, tenv, ftypes, stypes, funs, fn)
		if alEqual(pt, "vec") {
			return alOr(
				alEqual(at, "vec"),
				func() any {
					return alAnd(xaTypIsStructP(at), func() any { return (!(xaTypStypesRec(at, stypes) == nil)) })
				},
			)
		} else if alEqual(pt, "list") {
			return (alEqual(at, "list") ||
				alEqual(at, "pair") ||
				(arg == nil) ||
				(pairp(arg) &&
					symbolp(alHead(arg)) &&
					alEqual(alStr(alHead(arg)), "quote") &&
					(nth(1, arg) == nil)))
		} else {
			return alEqual(at, pt)
		}
	}
}

// Pushes a list of subexpressions onto the `$f64` ABI check worklist without native recursion.
func xaO2F64abiPushExprs(xs any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaO2F64abiPushExprs(alTail(xs), alCons(alHead(xs), stk))
	}
}

// Explicit-stack verifier confirming every queued expression evaluates to an unboxed `f64` under `$f64` ABI rules.
func xaO2F64abiAllF64Loop(stk any, kenv any, tenv any, ftypes any, stypes any, funs any, fn any, curset any) any {
	if (stk == nil) {
		return true
	} else {
		expr := alHead(stk)
		rem := alTail(stk)
		if symbolp(expr) {
			if alEq(alTail(xaAvlGet(alStr(expr), kenv)), alSym("f64")) {
				return xaO2F64abiAllF64Loop(rem, kenv, tenv, ftypes, stypes, funs, fn, curset)
			} else {
				return nil
			}
		} else if ((pairp(expr) == nil) || (symbolp(alHead(expr)) == nil)) {
			return nil
		} else {
			hn := alStr(alHead(expr))
			args := alTail(expr)
			argc := xaListLen(args)
			if (!(xaSbHasP(hn, kenv) == nil)) {
				return nil
			} else if (alEqual(hn, "progn") || alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "cond")) {
				if alEqual(xaO2F64abiExprTyp(expr, tenv, ftypes, stypes, funs, fn), "f64") {
					return xaO2F64abiAllF64Loop(rem, kenv, tenv, ftypes, stypes, funs, fn, curset)
				} else {
					return nil
				}
			} else if (alEqual(hn, "if") && alEqual(argc, 3)) {
				return xaO2F64abiAllF64Loop(
					xaO2F64abiPushExprs(alTail(args), rem),
					kenv,
					tenv,
					ftypes,
					stypes,
					funs,
					fn,
					curset,
				)
			} else {
				frec := xaSbGetVal(hn, funs)
				if (!(frec == nil)) {
					if (alEqual(argc, nth(1, frec)) &&
						(alTruthy(xaSbHasP(hn, curset)) || (!(xaO2F64abiRawAccFnInfo(hn, funs, ftypes, stypes) == nil)))) {
						return xaO2F64abiAllF64Loop(rem, kenv, tenv, ftypes, stypes, funs, fn, curset)
					} else {
						return nil
					}
				} else if ((argc >= 2) && (alEqual(hn, "+") || alEqual(hn, "-") || alEqual(hn, "*") || alEqual(hn, "/"))) {
					return xaO2F64abiAllF64Loop(
						xaO2F64abiPushExprs(args, rem),
						kenv,
						tenv,
						ftypes,
						stypes,
						funs,
						fn,
						curset,
					)
				} else if ((alEqual(argc, 1) &&
						(alEqual(hn, "f64") ||
							alEqual(hn, "f64sqrt") ||
							alEqual(hn, "f64-floor") ||
							alEqual(hn, "f64-ceil") ||
							alEqual(hn, "f64-trunc"))) ||
					(alEqual(argc, 2) &&
						(alEqual(hn, "f64+") || alEqual(hn, "f64-") || alEqual(hn, "f64*") || alEqual(hn, "f64/"))) ||
					(alEqual(argc, 2) &&
						alEqual(hn, "__xa_raw_f64_ref") &&
						numberp(nth(1, args)) &&
						(nth(1, args) >= 1) &&
						(nth(1, args) <= xaO2F64abiStRawF64Nf(xaO2F64abiExprTyp(alHead(args), tenv, ftypes, stypes, funs, fn), stypes))) ||
					(alEqual(argc, 2) &&
						(alEqual(hn, "f64-vec-ref") || alEqual(hn, "at")) &&
						alEqual(xaO2F64abiExprTyp(alHead(args), tenv, ftypes, stypes, funs, fn), "f64-vec")) ||
					(alEqual(argc, 2) &&
						alTruthy(xaWordF64loadP(hn)) &&
						alEqual(xaO2F64abiExprTyp(alHead(args), tenv, ftypes, stypes, funs, fn), "str"))) {
					return xaO2F64abiAllF64Loop(rem, kenv, tenv, ftypes, stypes, funs, fn, curset)
				} else {
					return nil
				}
			}
		}
	}
}

// Verifies every expression in an argument list evaluates to an unboxed `f64` under `$f64` ABI rules.
func xaO2F64abiAllF64P(args any, kenv any, tenv any, ftypes any, stypes any, funs any, fn any, curset any) any {
	return xaO2F64abiAllF64Loop(args, kenv, tenv, ftypes, stypes, funs, fn, curset)
}

// Verifies a vector or struct type is boxed (not a raw-f64/raw-i64 struct) so `vec-ref`/`at` stays
// allocation-free in `$f64` bodies.
func xaO2F64abiNonrawVecP(at any, stypes any, hasraw any) any {
	if alEqual(at, "vec") {
		return (hasraw == nil)
	} else if (stringp(at) && alTruthy(xaTypIsStructP(at))) {
		if alTruthy(xaTypStypesGenericP(at, stypes)) {
			return true
		} else {
			rec := xaTypStypesRec(at, stypes)
			if (rec == nil) {
				return nil
			} else {
				nf := alHead(rec)
				if (nf < 0) {
					return true
				} else {
					return (!((nf >= 1) &&
						(nf <= 6) &&
						(alTruthy(xaTypAllF64FieldsP(alTail(rec))) || alTruthy(xaTypAllI64FieldsP(alTail(rec))))))
				}
			}
		}
	} else {
		return nil
	}
}

// Decides whether an expression produces an unboxed `f64` (`xmm`) value under the `$f64` ABI rules.
func xaO2F64abiIsF64ExprP(expr any, kenv any, tenv any, ftypes any, stypes any, funs any, fn any, curset any) any {
	return xaO2F64abiAllF64Loop([]any{expr}, kenv, tenv, ftypes, stypes, funs, fn, curset)
}

// Builtins that execute strictly in GPRs without boxing or clobbering `$f64` dual-entry invariants.
func xaO2F64abiGprBiP(hn any, args any, argc any, kenv any, tenv any, ftypes any, stypes any, funs any, fn any, hasraw any) any {
	if alEqual(argc, 1) {
		return xaStrIn(
			hn,
			"fx-",
			"not",
			"null",
			"car",
			"cdr",
			"pairp",
			"symbolp",
			"stringp",
			"numberp",
			"vecp",
			"__xa_plain_vec_p",
			"mapp",
			"slicep",
			"f64p",
			"i64-vecp",
			"f64-vecp",
			"f32-vecp",
			"i32-vecp",
			"u8-vecp",
			"string-length",
			"vec-len",
			"f64-vec-len",
			"i64-vec-len",
			"f32-vec-len",
			"i32-vec-len",
			"u8-vec-len",
			"u8-vec-sum",
			"slice-len",
			"len",
		)
	} else if alEqual(argc, 2) {
		return alOr(
			xaWordPure2P(hn),
			func() any {
				return alOr(
					xaStrIn(
						hn,
						"fx+",
						"fx-",
						"fx*",
						"fx/",
						"fxmod",
						"fxand",
						"fxor",
						"fxxor",
						"fxshl",
						"fxshr",
						"fx<",
						"fx>",
						"fx<=",
						"fx>=",
						"fx=",
						"eq",
						"u8-vec-ref",
						"i32-vec-ref",
						"char-code-at",
						"byte",
					),
					func() any {
						return alOr(
							alAnd(
								alEqual(hn, "vec-ref"),
								func() any {
									return func() any {
										at := xaO2F64abiExprTyp(alHead(args), tenv, ftypes, stypes, funs, fn)
										return xaO2F64abiNonrawVecP(at, stypes, hasraw)
									}()
								},
							),
							func() any {
								return alAnd(
									alEqual(hn, "at"),
									func() any {
										return func() any {
											at := xaO2F64abiExprTyp(alHead(args), tenv, ftypes, stypes, funs, fn)
											return alOr(
												xaStrIn(at, "u8-vec", "i32-vec", "str", "slice", "list", "pair"),
												func() any {
													return xaO2F64abiNonrawVecP(at, stypes, hasraw)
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
	} else {
		return (alEqual(argc, 3) && alEqual(hn, "u8-vec-find"))
	}
}

// Pushes expressions with uniform demand (`f64`/`gpr`/`cond`/`stmt`) onto the `$f64` ABI body checker stack.
func xaO2F64abiPushAll(xs any, dem any, tail any, kenv any, tenv any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaO2F64abiPushAll(
			alTail(xs),
			dem,
			tail,
			kenv,
			tenv,
			alCons([]any{alHead(xs), dem, tail, kenv, tenv}, stk),
		)
	}
}

// Pushes a sequence onto the `$f64` ABI stack, demanding `stmt` for intermediate forms and `dem` for the final form.
func xaO2F64abiPushSeq(xs any, dem any, tail any, kenv any, tenv any, stk any) any {
	if (xs == nil) {
		return stk
	} else if (alTail(xs) == nil) {
		return alCons([]any{alHead(xs), dem, tail, kenv, tenv}, stk)
	} else {
		return xaO2F64abiPushSeq(
			alTail(xs),
			dem,
			tail,
			kenv,
			tenv,
			alCons([]any{alHead(xs), alSym("stmt"), nil, kenv, tenv}, stk),
		)
	}
}

// Pushes `and`/`or` operands onto the `$f64` ABI stack with `cond` demand on prefix tests.
func xaO2F64abiPushAndor(xs any, dem any, kenv any, tenv any, stk any) any {
	if (xs == nil) {
		return stk
	} else if (alTail(xs) == nil) {
		return alCons([]any{alHead(xs), dem, nil, kenv, tenv}, stk)
	} else {
		return xaO2F64abiPushAndor(
			alTail(xs),
			dem,
			kenv,
			tenv,
			alCons([]any{alHead(xs), alSym("cond"), nil, kenv, tenv}, stk),
		)
	}
}

// Validates `cond` clauses for `$f64` ABI, requiring an unconditional default clause when `dem` is `f64`.
func xaO2F64abiPushCond(cls any, dem any, tail any, kenv any, tenv any, stk any, hasdef any) any {
	if (cls == nil) {
		if (alEq(dem, alSym("f64")) && (hasdef == nil)) {
			return nil
		} else {
			return alCons(true, stk)
		}
	} else {
		cl := alHead(cls)
		if ((pairp(cl) == nil) || (pairp(alTail(cl)) == nil)) {
			return nil
		} else {
			isdef := xaCondIsDefaultP(alHead(cl), xaAvlGet("t", kenv))
			s1 := xaO2F64abiPushSeq(alTail(cl), dem, tail, kenv, tenv, stk)
			s2 := func() any { if alTruthy(isdef) { return s1 }; return alCons([]any{alHead(cl), alSym("cond"), nil, kenv, tenv}, s1) }()
			return xaO2F64abiPushCond(
				alTail(cls),
				dem,
				tail,
				kenv,
				tenv,
				s2,
				alOr(hasdef, func() any { return alAnd(isdef, func() any { return (alTail(cls) == nil) }) }),
			)
		}
	}
}

// Classifies parallel `let` bindings into `f64` vs `gpr` register classes and queues their RHSs for `$f64`
// ABI checking.
func xaO2F64abiBindLet(bnds any, okv any, otenv any, ckv any, ctenv any, stk any, ftypes any, stypes any, funs any, fn any, curset any) any {
	if (bnds == nil) {
		return []any{ckv, ctenv, stk}
	} else {
		b := alHead(bnds)
		if ((pairp(b) == nil) ||
			(symbolp(alHead(b)) == nil) ||
			(pairp(alTail(b)) == nil) ||
			(!(alTail(alTail(b)) == nil))) {
			return nil
		} else {
			vnm := alStr(alHead(b))
			if (alEqual(vnm, "nil") || alEqual(vnm, "t")) {
				return nil
			} else {
				rhs := nth(1, b)
				isf := xaO2F64abiIsF64ExprP(rhs, okv, otenv, ftypes, stypes, funs, fn, curset)
				rdem := func() any { if alTruthy(isf) { return alSym("f64") }; return alSym("gpr") }()
				rt := func() any { if alTruthy(isf) { return "f64" }; return xaO2F64abiExprTyp(rhs, otenv, ftypes, stypes, funs, fn) }()
				return xaO2F64abiBindLet(
					alTail(bnds),
					okv,
					otenv,
					xaAvlPut(vnm, rdem, ckv),
					xaAvlPut(vnm, rt, ctenv),
					alCons([]any{rhs, rdem, nil, okv, otenv}, stk),
					ftypes,
					stypes,
					funs,
					fn,
					curset,
				)
			}
		}
	}
}

// Sequentially classifies `let*` bindings into `f64` vs `gpr` register classes and queues their RHSs.
func xaO2F64abiBindLetstar(bnds any, ckv any, ctenv any, stk any, ftypes any, stypes any, funs any, fn any, curset any) any {
	if (bnds == nil) {
		return []any{ckv, ctenv, stk}
	} else {
		b := alHead(bnds)
		if ((pairp(b) == nil) ||
			(symbolp(alHead(b)) == nil) ||
			(pairp(alTail(b)) == nil) ||
			(!(alTail(alTail(b)) == nil))) {
			return nil
		} else {
			vnm := alStr(alHead(b))
			if (alEqual(vnm, "nil") || alEqual(vnm, "t")) {
				return nil
			} else {
				rhs := nth(1, b)
				isf := xaO2F64abiIsF64ExprP(rhs, ckv, ctenv, ftypes, stypes, funs, fn, curset)
				rdem := func() any { if alTruthy(isf) { return alSym("f64") }; return alSym("gpr") }()
				rt := func() any { if alTruthy(isf) { return "f64" }; return xaO2F64abiExprTyp(rhs, ctenv, ftypes, stypes, funs, fn) }()
				return xaO2F64abiBindLetstar(
					alTail(bnds),
					xaAvlPut(vnm, rdem, ckv),
					xaAvlPut(vnm, rt, ctenv),
					alCons([]any{rhs, rdem, nil, ckv, ctenv}, stk),
					ftypes,
					stypes,
					funs,
					fn,
					curset,
				)
			}
		}
	}
}

// Validates and queues arguments to a `$f64` ABI callee, demanding `f64` or type-checked `gpr` per parameter.
func xaO2F64abiPushCallArgs(args any, ptypes any, kenv any, tenv any, stk any, ftypes any, stypes any, funs any, fn any) any {
	if (args == nil) {
		return alCons(true, stk)
	} else {
		pt := func() any { if (ptypes == nil) { return 0 }; return alHead(ptypes) }()
		rpt := func() any { if (ptypes == nil) { return nil }; return alTail(ptypes) }()
		if alEqual(pt, "f64") {
			return xaO2F64abiPushCallArgs(
				alTail(args),
				rpt,
				kenv,
				tenv,
				alCons([]any{alHead(args), alSym("f64"), nil, kenv, tenv}, stk),
				ftypes,
				stypes,
				funs,
				fn,
			)
		} else if alTruthy(xaO2F64abiGprArgOkP(alHead(args), pt, kenv, tenv, ftypes, stypes, funs, fn)) {
			return xaO2F64abiPushCallArgs(
				alTail(args),
				rpt,
				kenv,
				tenv,
				alCons([]any{alHead(args), alSym("gpr"), nil, kenv, tenv}, stk),
				ftypes,
				stypes,
				funs,
				fn,
			)
		} else {
			return nil
		}
	}
}

// Dispatches `-O2` `$f64` ABI call-step handling when the callee demands `f64` (no funs entry): recognizes
// `f64sqrt`/`f64`/`f64[+-*/]`/polymorphic arith/`__xa_raw_f64_ref`/`f64-vec-ref`/`at` on `f64-vec`. Returns
// `(_ . nstk)` to continue, or nil to fail.
func xaO2F64abiStepCallF64(hn any, args any, argc any, rem any, kenv any, tenv any, ftypes any, stypes any, funs any, fn any, curset any) any {
	if (alEqual(argc, 1) &&
		(alEqual(hn, "f64sqrt") ||
			alEqual(hn, "f64-floor") ||
			alEqual(hn, "f64-ceil") ||
			alEqual(hn, "f64-trunc"))) {
		return alCons(alSym("ok"), alCons([]any{alHead(args), alSym("f64"), nil, kenv, tenv}, rem))
	} else if (alEqual(argc, 1) && alEqual(hn, "f64")) {
		if alTruthy(xaO2F64abiIsF64ExprP(alHead(args), kenv, tenv, ftypes, stypes, funs, fn, curset)) {
			return alCons(alSym("ok"), alCons([]any{alHead(args), alSym("f64"), nil, kenv, tenv}, rem))
		} else if alTruthy(xaO2F64abiFixexprP(alHead(args), kenv, tenv, ftypes, stypes, funs, fn)) {
			return alCons(alSym("ok"), alCons([]any{alHead(args), alSym("gpr"), nil, kenv, tenv}, rem))
		} else {
			return nil
		}
	} else if (alEqual(argc, 2) &&
		(alEqual(hn, "f64+") || alEqual(hn, "f64-") || alEqual(hn, "f64*") || alEqual(hn, "f64/"))) {
		return alCons(alSym("ok"), alCons([]any{alHead(args), alSym("f64"), nil, kenv, tenv}, alCons([]any{nth(1, args), alSym("f64"), nil, kenv, tenv}, rem)))
	} else if ((argc >= 2) && (alEqual(hn, "+") || alEqual(hn, "-") || alEqual(hn, "*") || alEqual(hn, "/"))) {
		if (alEqual(argc, 2) || alEqual(hn, "+") || alEqual(hn, "*")) {
			return alCons(alSym("ok"), xaO2F64abiPushAll(args, alSym("f64"), nil, kenv, tenv, rem))
		} else {
			return nil
		}
	} else if (alEqual(argc, 2) && alEqual(hn, "__xa_raw_f64_ref")) {
		ci := nth(1, args)
		if (numberp(ci) && (ci >= 1) && (ci <= 6)) {
			at := xaO2F64abiExprTyp(alHead(args), tenv, ftypes, stypes, funs, fn)
			if (stringp(at) && (xaO2F64abiStRawF64Nf(at, stypes) >= ci)) {
				return alCons(alSym("ok"), alCons([]any{alHead(args), alSym("gpr"), nil, kenv, tenv}, rem))
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else if (alEqual(argc, 2) &&
		(alEqual(hn, "f64-vec-ref") ||
			(alEqual(hn, "at") &&
				alEqual(xaO2F64abiExprTyp(alHead(args), tenv, ftypes, stypes, funs, fn), "f64-vec"))) &&
		alEqual(xaO2F64abiExprTyp(alHead(args), tenv, ftypes, stypes, funs, fn), "f64-vec") &&
		alTruthy(xaO2F64abiFixexprP(nth(1, args), kenv, tenv, ftypes, stypes, funs, fn))) {
		return alCons(alSym("ok"), alCons([]any{alHead(args), alSym("gpr"), nil, kenv, tenv}, alCons([]any{nth(1, args), alSym("gpr"), nil, kenv, tenv}, rem)))
	} else if (alEqual(argc, 2) &&
		alTruthy(xaWordF64loadP(hn)) &&
		alEqual(xaO2F64abiExprTyp(alHead(args), tenv, ftypes, stypes, funs, fn), "str") &&
		alTruthy(xaO2F64abiFixexprP(nth(1, args), kenv, tenv, ftypes, stypes, funs, fn))) {
		return alCons(alSym("ok"), alCons([]any{alHead(args), alSym("gpr"), nil, kenv, tenv}, alCons([]any{nth(1, args), alSym("gpr"), nil, kenv, tenv}, rem)))
	} else {
		return nil
	}
}

// Dispatches `-O2` `$f64` ABI call-step handling when the callee has no funs entry and the demand is not
// `f64`: covers polymorphic numeric/boolean comparisons and non-allocating GPR builtins. Returns
// `(_ . nstk)` to continue, or nil to fail.
func xaO2F64abiStepCallGpr(hn any, args any, argc any, rem any, kenv any, tenv any, ftypes any, stypes any, funs any, fn any, curset any, hasraw any) any {
	if (alEqual(argc, 2) && (alEqual(hn, "f64<") || alEqual(hn, "f64>") || alEqual(hn, "f64="))) {
		return alCons(alSym("ok"), alCons([]any{alHead(args), alSym("f64"), nil, kenv, tenv}, alCons([]any{nth(1, args), alSym("f64"), nil, kenv, tenv}, rem)))
	} else if (alEqual(argc, 2) && (alEqual(hn, "<") || alEqual(hn, ">") || alEqual(hn, "="))) {
		if (alTruthy(xaO2F64abiIsF64ExprP(alHead(args), kenv, tenv, ftypes, stypes, funs, fn, curset)) &&
			alTruthy(xaO2F64abiIsF64ExprP(nth(1, args), kenv, tenv, ftypes, stypes, funs, fn, curset))) {
			return alCons(alSym("ok"), alCons([]any{alHead(args), alSym("f64"), nil, kenv, tenv}, alCons([]any{nth(1, args), alSym("f64"), nil, kenv, tenv}, rem)))
		} else if (alTruthy(xaO2F64abiFixexprP(alHead(args), kenv, tenv, ftypes, stypes, funs, fn)) &&
			alTruthy(xaO2F64abiFixexprP(nth(1, args), kenv, tenv, ftypes, stypes, funs, fn))) {
			return alCons(alSym("ok"), alCons([]any{alHead(args), alSym("gpr"), nil, kenv, tenv}, alCons([]any{nth(1, args), alSym("gpr"), nil, kenv, tenv}, rem)))
		} else {
			return nil
		}
	} else if (alEqual(argc, 2) && (alEqual(hn, "<=") || alEqual(hn, ">="))) {
		if (alTruthy(xaO2F64abiFixexprP(alHead(args), kenv, tenv, ftypes, stypes, funs, fn)) &&
			alTruthy(xaO2F64abiFixexprP(nth(1, args), kenv, tenv, ftypes, stypes, funs, fn))) {
			return alCons(alSym("ok"), alCons([]any{alHead(args), alSym("gpr"), nil, kenv, tenv}, alCons([]any{nth(1, args), alSym("gpr"), nil, kenv, tenv}, rem)))
		} else {
			return nil
		}
	} else if alTruthy(xaO2F64abiGprBiP(hn, args, argc, kenv, tenv, ftypes, stypes, funs, fn, hasraw)) {
		return alCons(alSym("ok"), xaO2F64abiPushAll(args, alSym("gpr"), nil, kenv, tenv, rem))
	} else {
		return nil
	}
}

// Explicit-stack verifier confirming a function body can execute completely unboxed under the `$f64`
// dual-entry calling convention.
func xaO2F64abiBodyLoop(stk any, fn any, arity any, ftypes any, stypes any, funs any, curset any, hasraw any) any {
	if (stk == nil) {
		return true
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		expr := nth(0, it)
		dem := nth(1, it)
		tail := nth(2, it)
		kenv := nth(3, it)
		tenv := nth(4, it)
		if ((expr == nil) || alEq(expr, true)) {
			if alEq(dem, alSym("f64")) {
				return nil
			} else {
				return xaO2F64abiBodyLoop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw)
			}
		} else if numberp(expr) {
			if ((!(alEq(dem, alSym("f64")))) && alTruthy(xaFixnumFits(expr))) {
				return xaO2F64abiBodyLoop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw)
			} else {
				return nil
			}
		} else if symbolp(expr) {
			nm := alStr(expr)
			khit := xaAvlGet(nm, kenv)
			if (khit == nil) {
				if ((!(alEq(dem, alSym("f64")))) && (alEqual(nm, "t") || alEqual(nm, "nil"))) {
					return xaO2F64abiBodyLoop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw)
				} else {
					return nil
				}
			} else {
				kd := alTail(khit)
				if alEq(kd, alSym("f64")) {
					if (alEq(dem, alSym("f64")) || alEq(dem, alSym("stmt"))) {
						return xaO2F64abiBodyLoop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw)
					} else {
						return nil
					}
				} else if alEq(dem, alSym("f64")) {
					return nil
				} else {
					return xaO2F64abiBodyLoop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw)
				}
			}
		} else if ((pairp(expr) == nil) || (symbolp(alHead(expr)) == nil)) {
			return nil
		} else {
			hn := alStr(alHead(expr))
			args := alTail(expr)
			argc := xaListLen(args)
			if alEqual(hn, "quote") {
				if alEq(dem, alSym("f64")) {
					return nil
				} else {
					qv := alHead(args)
					if ((qv == nil) || symbolp(qv) || (numberp(qv) && alTruthy(xaFixnumFits(qv)))) {
						return xaO2F64abiBodyLoop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw)
					} else {
						return nil
					}
				}
			} else if alEqual(hn, "if") {
				if (alEq(dem, alSym("f64")) && (!(alEqual(argc, 3)))) {
					return nil
				} else if ((argc < 2) || (argc > 3)) {
					return nil
				} else {
					s1 := func() any { if alEqual(argc, 3) { return alCons([]any{nth(2, args), dem, tail, kenv, tenv}, rem) }; return rem }()
					s2 := alCons([]any{nth(1, args), dem, tail, kenv, tenv}, s1)
					s3 := alCons([]any{alHead(args), alSym("cond"), nil, kenv, tenv}, s2)
					return xaO2F64abiBodyLoop(s3, fn, arity, ftypes, stypes, funs, curset, hasraw)
				}
			} else if alEqual(hn, "progn") {
				if (args == nil) {
					if alEq(dem, alSym("f64")) {
						return nil
					} else {
						return xaO2F64abiBodyLoop(rem, fn, arity, ftypes, stypes, funs, curset, hasraw)
					}
				} else {
					return xaO2F64abiBodyLoop(
						xaO2F64abiPushSeq(args, dem, tail, kenv, tenv, rem),
						fn,
						arity,
						ftypes,
						stypes,
						funs,
						curset,
						hasraw,
					)
				}
			} else if (alEqual(hn, "and") || alEqual(hn, "or")) {
				if alEq(dem, alSym("f64")) {
					return nil
				} else {
					ad := func() any { if alEq(dem, alSym("stmt")) { return alSym("cond") }; return dem }()
					return xaO2F64abiBodyLoop(
						xaO2F64abiPushAndor(args, ad, kenv, tenv, rem),
						fn,
						arity,
						ftypes,
						stypes,
						funs,
						curset,
						hasraw,
					)
				}
			} else if alEqual(hn, "cond") {
				cr := xaO2F64abiPushCond(args, dem, tail, kenv, tenv, rem, nil)
				if (cr == nil) {
					return nil
				} else {
					return xaO2F64abiBodyLoop(alTail(cr), fn, arity, ftypes, stypes, funs, curset, hasraw)
				}
			} else if alEqual(hn, "let") {
				if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
					return nil
				} else {
					lr := xaO2F64abiBindLet(alHead(args), kenv, tenv, kenv, tenv, rem, ftypes, stypes, funs, fn, curset)
					if (lr == nil) {
						return nil
					} else {
						return xaO2F64abiBodyLoop(
							xaO2F64abiPushSeq(alTail(args), dem, tail, nth(0, lr), nth(1, lr), nth(2, lr)),
							fn,
							arity,
							ftypes,
							stypes,
							funs,
							curset,
							hasraw,
						)
					}
				}
			} else if alEqual(hn, "let*") {
				if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
					return nil
				} else {
					lr := xaO2F64abiBindLetstar(alHead(args), kenv, tenv, rem, ftypes, stypes, funs, fn, curset)
					if (lr == nil) {
						return nil
					} else {
						return xaO2F64abiBodyLoop(
							xaO2F64abiPushSeq(alTail(args), dem, tail, nth(0, lr), nth(1, lr), nth(2, lr)),
							fn,
							arity,
							ftypes,
							stypes,
							funs,
							curset,
							hasraw,
						)
					}
				}
			} else if (!(xaSbHasP(hn, kenv) == nil)) {
				return nil
			} else {
				cfrec := xaSbGetVal(hn, funs)
				if (!(cfrec == nil)) {
					if (!(alEqual(argc, nth(1, cfrec)))) {
						return nil
					} else if (alTruthy(xaSbHasP(hn, curset)) && (alEq(dem, alSym("f64")) || alEq(dem, alSym("stmt")))) {
						cfhit := xaSbGetVal(hn, ftypes)
						cpt := func() any { if (cfhit == nil) { return nil }; return alHead(cfhit) }()
						pr := xaO2F64abiPushCallArgs(args, cpt, kenv, tenv, rem, ftypes, stypes, funs, fn)
						if (pr == nil) {
							return nil
						} else {
							return xaO2F64abiBodyLoop(alTail(pr), fn, arity, ftypes, stypes, funs, curset, hasraw)
						}
					} else {
						rai := xaO2F64abiRawAccFnInfo(hn, funs, ftypes, stypes)
						if (alEq(dem, alSym("f64")) &&
							(!(rai == nil)) &&
							alTruthy(xaO2F64abiGprArgOkP(alHead(args), alHead(rai), kenv, tenv, ftypes, stypes, funs, fn))) {
							return xaO2F64abiBodyLoop(
								alCons([]any{alHead(args), alSym("gpr"), nil, kenv, tenv}, rem),
								fn,
								arity,
								ftypes,
								stypes,
								funs,
								curset,
								hasraw,
							)
						} else {
							return nil
						}
					}
				} else if alEq(dem, alSym("f64")) {
					sr := xaO2F64abiStepCallF64(hn, args, argc, rem, kenv, tenv, ftypes, stypes, funs, fn, curset)
					if (sr == nil) {
						return nil
					} else {
						return xaO2F64abiBodyLoop(alTail(sr), fn, arity, ftypes, stypes, funs, curset, hasraw)
					}
				} else {
					sr := xaO2F64abiStepCallGpr(hn, args, argc, rem, kenv, tenv, ftypes, stypes, funs, fn, curset, hasraw)
					if (sr == nil) {
						return nil
					} else {
						return xaO2F64abiBodyLoop(alTail(sr), fn, arity, ftypes, stypes, funs, curset, hasraw)
					}
				}
			}
		}
	}
}

// Checks whether a candidate function body satisfies `$f64` dual-entry ABI rules against `curset`.
func xaO2F64abiFnOkP(fn any, ftypes any, stypes any, funs any, curset any, hasraw any) any {
	frec := xaSbGetVal(fn, funs)
	arity := nth(1, frec)
	params := nth(2, frec)
	body := nth(3, frec)
	fhit := xaSbGetVal(fn, ftypes)
	ptypes := func() any { if (fhit == nil) { return nil }; return alHead(fhit) }()
	ep := xaO2F64abiBindParams(params, ptypes, nil, nil)
	return xaO2F64abiBodyLoop(
		xaO2F64abiPushSeq(body, alSym("f64"), true, alHead(ep), alTail(ep), nil),
		fn,
		arity,
		ftypes,
		stypes,
		funs,
		curset,
		hasraw,
	)
}

// Optimistically seeds unmutated, uncaptured `f64`-returning functions (1-6 params, 1-4 `f64` params) for
// `$f64` ABI fixpoint.
func xaO2F64abiSeed(names any, funs any, ftypes any, cands any, candlist any) any {
	if (names == nil) {
		return alCons(cands, candlist)
	} else {
		fn := alHead(names)
		if alEqual(alLen(fn), 0) {
			return xaO2F64abiSeed(alTail(names), funs, ftypes, cands, candlist)
		} else {
			frec := xaSbGetVal(fn, funs)
			arity := nth(1, frec)
			params := nth(2, frec)
			body := nth(3, frec)
			fhit := xaSbGetVal(fn, ftypes)
			if (alEqual(alHead(frec), 0) ||
				(body == nil) ||
				(arity < 1) ||
				(arity > 6) ||
				(fhit == nil) ||
				(!(alEqual(alTail(fhit), "f64")))) {
				return xaO2F64abiSeed(alTail(names), funs, ftypes, cands, candlist)
			} else if (xaO2F64abiCountF64(params, alHead(fhit), nil, 0) == nil) {
				return xaO2F64abiSeed(alTail(names), funs, ftypes, cands, candlist)
			} else {
				mres := xaAnalyzeFnBodyWith(params, body)
				if ((alHead(mres) == nil) && (nth(1, mres) == nil) && (nth(2, mres) == nil)) {
					return xaO2F64abiSeed(alTail(names), funs, ftypes, xaSbPut(fn, true, cands), alCons(fn, candlist))
				} else {
					return xaO2F64abiSeed(alTail(names), funs, ftypes, cands, candlist)
				}
			}
		}
	}
}

// Prunes any `$f64` ABI candidate whose body fails verification under the current surviving set.
func xaO2F64abiFixptStep(todo any, ftypes any, stypes any, funs any, curset any, hasraw any, nextset any, nextlist any, changed any) any {
	if (todo == nil) {
		if alTruthy(changed) {
			return xaO2F64abiFixpt(nextlist, ftypes, stypes, funs, nextset, hasraw)
		} else {
			return curset
		}
	} else {
		fn := alHead(todo)
		if alTruthy(xaO2F64abiFnOkP(fn, ftypes, stypes, funs, curset, hasraw)) {
			return xaO2F64abiFixptStep(
				alTail(todo),
				ftypes,
				stypes,
				funs,
				curset,
				hasraw,
				xaSbPut(fn, true, nextset),
				alCons(fn, nextlist),
				changed,
			)
		} else {
			return xaO2F64abiFixptStep(alTail(todo), ftypes, stypes, funs, curset, hasraw, nextset, nextlist, true)
		}
	}
}

// Greatest-fixpoint loop converging on the set of functions eligible for unboxed `$f64` cross-call entry points.
func xaO2F64abiFixpt(candlist any, ftypes any, stypes any, funs any, curset any, hasraw any) any {
	if (candlist == nil) {
		return nil
	} else {
		return xaO2F64abiFixptStep(candlist, ftypes, stypes, funs, curset, hasraw, nil, nil, nil)
	}
}

// Computes the `$f64` dual-entry ABI table (when whole-program `-O2`, untraced, non-sandbox, no
// contracts/retguard) and stores it in `lintbl` slot 7.
func xaO2AttachF64abi(mod any) any {
	if ((xaCmodO2P(mod) == nil) ||
		(!(alEqual(alLen(xaCmodXcmobjpfx(mod)), 0))) ||
		(!(xaCmodXcmprof(mod) == nil)) ||
		alTruthy(xaCmodSandboxP(mod)) ||
		alTruthy(func() any {
			tfn := xaCmodTraceFn(mod)
			if (tfn == nil) {
				return nil
			} else {
				return (alLen(tfn) > 0)
			}
		}()) ||
		alTruthy(xaCmodContractsP(mod)) ||
		(!(xaCmodRetguard(mod) == nil))) {
		return mod
	} else {
		tt := xaCmodTyptbl(mod)
		ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
		st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
		hasraw := xaO2ModHasRawStructP(mod)
		sr := xaO2F64abiSeed(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod), ft, nil, nil)
		f64t := xaO2F64abiFixpt(alTail(sr), ft, st, xaCmodXcmfuns(mod), alHead(sr), hasraw)
		if (f64t == nil) {
			return mod
		} else {
			lt := xaCmodLintbl(mod)
			nlt := []any{
				xaLintblCons(lt),
				xaLintblVec(lt),
				xaLintblMap(lt),
				xaLintblRev(lt),
				xaLintblNoalloc(lt),
				xaLintblTotal(lt),
				xaLintblBce(lt),
				f64t,
			}
			return xaCmodSetLintbl(mod, nlt)
		}
	}
}

// --- -O2 Exact Multi-Value Producer Detector ---
// Returns the tail (result-producing) expression of a non-empty sequence for multi-value return analysis.
func xaO2MvLastExpr(xs any) any {
	if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return xaO2MvLastExpr(alTail(xs))
	}
}

// Recognizes an unshadowed `t` catch-all test in a `cond` clause.
func xaCondIsDefaultP(test any, shadowT any) any {
	return (alEqual(test, true) && (shadowT == nil))
}

// Recognizes an `else` or `t` default arm head in a `case` form.
func xaCaseIsDefHeadP(hd any) any {
	if (symbolp(hd) == nil) {
		return nil
	} else {
		nm := alStr(hd)
		return (alEqual(nm, "else") || alEqual(nm, "t"))
	}
}

// Queues `cond` clause tail expressions for exact multi-value checking, failing if the final clause lacks `t`.
func xaO2MvPushCond(cls any, curfn any, depth any, shad any, stk any) any {
	if (cls == nil) {
		return nil
	} else {
		cl := alHead(cls)
		if ((pairp(cl) == nil) || (pairp(alTail(cl)) == nil)) {
			return nil
		} else {
			nstk := alCons([]any{xaO2MvLastExpr(alTail(cl)), curfn, depth, shad}, stk)
			if (alTail(cls) == nil) {
				if alTruthy(xaCondIsDefaultP(alHead(cl), xaAvlGet("t", shad))) {
					return alCons(true, nstk)
				} else {
					return nil
				}
			} else {
				return xaO2MvPushCond(alTail(cls), curfn, depth, shad, nstk)
			}
		}
	}
}

// Queues `case` clause tail expressions for exact multi-value checking, failing if no `else`/`t` default arm exists.
func xaO2MvPushCase(cls any, hasdef any, curfn any, depth any, shad any, stk any) any {
	if (cls == nil) {
		if alTruthy(hasdef) {
			return alCons(true, stk)
		} else {
			return nil
		}
	} else {
		cl := alHead(cls)
		if ((pairp(cl) == nil) || (pairp(alTail(cl)) == nil)) {
			return nil
		} else {
			isdef := alOr(hasdef, func() any { return xaCaseIsDefHeadP(alHead(cl)) })
			nstk := alCons([]any{xaO2MvLastExpr(alTail(cl)), curfn, depth, shad}, stk)
			return xaO2MvPushCase(alTail(cls), isdef, curfn, depth, shad, nstk)
		}
	}
}

// Forms (`funcall`, `apply`, `catch-return`, `return-val`) treated as opaque/multi-value in single-return inference.
func xaO2SingleRetOpaqueP(hn any) any {
	bn := xaBiName(hn)
	return (alEqual(bn, "funcall") ||
		alEqual(bn, "apply") ||
		alEqual(bn, "catch-return") ||
		alEqual(bn, "return-val"))
}

// Checks whether a direct/known-fn tail call provably returns 1 value via declared arity or cycle-guarded body check.
func xaO2SingleRetCallTarget(hn any, checkArity any, argc any, stk any, seen any, tables any) any {
	frec := xaSbGetVal(hn, alHead(tables))
	declared := xaSbGetVal(hn, nth(2, tables))
	if (frec == nil) {
		return alAnd(
			(!(alTruthy(xaSbHasP(stringDowncase(hn), nth(1, tables))))),
			func() any {
				return alAnd(xaBuiltinInfo(xaBiName(hn)), func() any { return xaO2SingleRetLoop(stk, seen, tables) })
			},
		)
	} else if (!(declared == nil)) {
		if alEqual(declared, 1) {
			return xaO2SingleRetLoop(stk, seen, tables)
		} else {
			return nil
		}
	} else if (!(xaSbHasP(hn, seen) == nil)) {
		return xaO2SingleRetLoop(stk, seen, tables)
	} else if (((checkArity == nil) || alEqual(argc, nth(1, frec))) && pairp(nth(3, frec))) {
		return xaO2SingleRetLoop(
			alCons([]any{xaO2MvLastExpr(nth(3, frec)), hn, 0, xaSymSetAddList(nth(2, frec), nil)}, stk),
			xaAvlPut(hn, true, seen),
			tables,
		)
	} else {
		return nil
	}
}

// Checks whether a direct tail call provably returns 1 value via declared arity or transitive body inspection.
func xaO2SingleRetCall(hn any, args any, stk any, seen any, tables any) any {
	return xaO2SingleRetCallTarget(hn, true, xaListLen(args), stk, seen, tables)
}

// Check every operand that short-circuit evaluation may return.
func xaO2SingleRetPush(args any, curfn any, shad any, stk any) any {
	if (args == nil) {
		return stk
	} else {
		return xaO2SingleRetPush(alTail(args), curfn, shad, alCons([]any{alHead(args), curfn, 0, shad}, stk))
	}
}

// Explicit-stack verifier proving every tail leaf of an undeclared callee returns 1 value (failing closed on opaque ops).
func xaO2SingleRetLoop(stk any, seen any, tables any) any {
	if (stk == nil) {
		return true
	} else {
		item := alHead(stk)
		rem := alTail(stk)
		expr := alHead(item)
		curfn := nth(1, item)
		shad := nth(3, item)
		if (pairp(expr) == nil) {
			return xaO2SingleRetLoop(rem, seen, tables)
		} else if (symbolp(alHead(expr)) == nil) {
			return nil
		} else {
			hn := alStr(alHead(expr))
			bn := xaBiName(hn)
			args := alTail(expr)
			if (!(xaSbHasP(hn, shad) == nil)) {
				return nil
			} else if (alEqual(hn, "quote") || alEqual(hn, "lambda")) {
				return xaO2SingleRetLoop(rem, seen, tables)
			} else if alEqual(hn, "values") {
				if alEqual(xaListLen(args), 1) {
					return xaO2SingleRetLoop(rem, seen, tables)
				} else {
					return nil
				}
			} else if alEqual(hn, "__xa_uniq") {
				if pairp(alTail(args)) {
					return xaO2SingleRetLoop(alCons([]any{nth(1, args), curfn, 0, shad}, rem), seen, tables)
				} else {
					return nil
				}
			} else if ((alEqual(bn, "funcall") || alEqual(bn, "apply")) && (xaSbHasP(hn, alHead(tables)) == nil)) {
				if (pairp(args) &&
					symbolp(alHead(args)) &&
					(!(alHead(args) == nil)) &&
					(!(alEq(alHead(args), true)))) {
					tnm := alStr(alHead(args))
					ta := xaBiAliasP(tnm)
					tb := func() any { if alTruthy(ta) { return xaBiName(tnm) }; return tnm }()
					if (alEqual(tb, "funcall") || alEqual(tb, "apply")) {
						return nil
					} else if ((!alTruthy(ta)) && (!(xaSbHasP(tb, shad) == nil))) {
						return nil
					} else if alTruthy(ta) {
						if (!(xaBuiltinInfo(tb) == nil)) {
							return xaO2SingleRetLoop(rem, seen, tables)
						} else {
							return nil
						}
					} else if alTruthy(xaSbHasP(tb, alHead(tables))) {
						return xaO2SingleRetCallTarget(tb, nil, 0, rem, seen, tables)
					} else if ((!(alTruthy(xaSbHasP(stringDowncase(tb), nth(1, tables))))) && (!(xaBuiltinInfo(tb) == nil))) {
						return xaO2SingleRetLoop(rem, seen, tables)
					} else {
						return nil
					}
				} else {
					return nil
				}
			} else if (alTruthy(xaO2SingleRetOpaqueP(hn)) && (xaSbHasP(hn, alHead(tables)) == nil)) {
				return nil
			} else if alEqual(hn, "if") {
				if (pairp(alTail(args)) == nil) {
					return nil
				} else {
					s1 := func() any { if pairp(alTail(alTail(args))) { return alCons([]any{nth(2, args), curfn, 0, shad}, rem) }; return rem }()
					s2 := alCons([]any{nth(1, args), curfn, 0, shad}, s1)
					return xaO2SingleRetLoop(s2, seen, tables)
				}
			} else if (alEqual(hn, "and") || alEqual(hn, "or")) {
				return xaO2SingleRetLoop(xaO2SingleRetPush(args, curfn, shad, rem), seen, tables)
			} else if (alEqual(hn, "progn") || alEqual(hn, "with-arena")) {
				if (pairp(args) == nil) {
					return xaO2SingleRetLoop(rem, seen, tables)
				} else {
					return xaO2SingleRetLoop(alCons([]any{xaO2MvLastExpr(args), curfn, 0, shad}, rem), seen, tables)
				}
			} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
				if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
					return nil
				} else {
					nshad := xaSymSetAddList(xaO2LetBndNames(alHead(args), nil), shad)
					return xaO2SingleRetLoop(
						alCons([]any{xaO2MvLastExpr(alTail(args)), curfn, 0, nshad}, rem),
						seen,
						tables,
					)
				}
			} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
				if ((pairp(args) == nil) || (pairp(alTail(args)) == nil) || (pairp(alTail(alTail(args))) == nil)) {
					return nil
				} else {
					nshad := xaSymSetAddList(alHead(args), shad)
					return xaO2SingleRetLoop(
						alCons([]any{xaO2MvLastExpr(alTail(alTail(args))), curfn, 0, nshad}, rem),
						seen,
						tables,
					)
				}
			} else if alEqual(hn, "cond") {
				res := xaO2MvPushCond(args, curfn, 0, shad, rem)
				if (res == nil) {
					return nil
				} else {
					return xaO2SingleRetLoop(alTail(res), seen, tables)
				}
			} else if alEqual(hn, "case") {
				if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
					return nil
				} else {
					res := xaO2MvPushCase(alTail(args), nil, curfn, 0, shad, rem)
					if (res == nil) {
						return nil
					} else {
						return xaO2SingleRetLoop(alTail(res), seen, tables)
					}
				}
			} else if alEqual(hn, "->>") {
				if (pairp(args) == nil) {
					return nil
				} else if (alTail(args) == nil) {
					return xaO2SingleRetLoop(alCons([]any{alHead(args), curfn, 0, shad}, rem), seen, tables)
				} else {
					ls := xaO2MvLastExpr(alTail(args))
					if symbolp(ls) {
						lhn := alStr(ls)
						if ((!(xaSbHasP(lhn, shad) == nil)) ||
							(alTruthy(xaO2SingleRetOpaqueP(lhn)) && (xaSbHasP(lhn, alHead(tables)) == nil))) {
							return nil
						} else {
							return xaO2SingleRetCallTarget(lhn, nil, 0, rem, seen, tables)
						}
					} else if (pairp(ls) && symbolp(alHead(ls))) {
						lhn := alStr(alHead(ls))
						if ((!(xaSbHasP(lhn, shad) == nil)) ||
							(alTruthy(xaO2SingleRetOpaqueP(lhn)) && (xaSbHasP(lhn, alHead(tables)) == nil))) {
							return nil
						} else {
							return xaO2SingleRetCallTarget(lhn, nil, 0, rem, seen, tables)
						}
					} else {
						return nil
					}
				}
			} else {
				return xaO2SingleRetCall(hn, args, rem, seen, tables)
			}
		}
	}
}

// Proves a direct call can replace its primary value with a scalar temporary without losing secondary values.
func xaO2FunctionSingleRetP(callee any, funs any, globs any, retcnts any) any {
	declared := xaSbGetVal(callee, retcnts)
	frec := xaSbGetVal(callee, funs)
	if alEqual(declared, 1) {
		return true
	} else if (!(declared == nil)) {
		return nil
	} else if ((frec == nil) || (pairp(nth(3, frec)) == nil)) {
		return nil
	} else {
		return xaO2SingleRetLoop(
			[]any{[]any{xaO2MvLastExpr(nth(3, frec)), callee, 0, xaSymSetAddList(nth(2, frec), nil)}},
			xaAvlPut(callee, true, nil),
			[]any{funs, globs, retcnts},
		)
	}
}

// === Post-PWF R1-D: Derived block-param elimination (`xa-air-opt-r1-dedup-phi-fn`) & loop-header fixnum unboxing (`xa-air-opt-r1-unbox-lh-fn`) ===
// Drop element at index `drop-i` from list `xs`.
// local
func xaAirR1DropNth(xs any, i int64, dropI int64, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaAirR1DropNth(
			alTail(xs),
			alWrap((i + 1)),
			dropI,
			func() any { if (i == dropI) { return acc }; return alCons(alHead(xs), acc) }(),
		)
	}
}

// Collect single-dst defs across all blocks into `def-m`.
// local
func xaAirR1DefmInsts(insts []any, i int64, n int64, defM any) any {
	if (i >= n) {
		return defM
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		return xaAirR1DefmInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if (pairp(ds) && (alTail(ds) == nil)) { return alPut(defM, xaAirVDstName(alHead(ds)), ins) }; return defM }(),
		)
	}
}

// local
func xaAirR1DefmBlks(blocks []any, b int64, nb int64, defM any) any {
	if (b >= nb) {
		return defM
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirR1DefmBlks(blocks, alWrap((b + 1)), nb, xaAirR1DefmInsts(insts, 0, alLen(insts), defM))
	}
}

// Classify `arg-j` as a pure derivation of `arg-k`: `('fixw)`, `('shl K)`, or `('fw-and-shl3 M)`, else nil.
// local
func xaAirR1DeriveKind(aj any, ak any, defM any) any {
	if (!(alEq(xaAirVOpTag(aj), alSym("var")) && alEq(xaAirVOpTag(ak), alSym("var")))) {
		return nil
	} else {
		ins := alGet(defM, xaAirVOpArg1(aj))
		if (ins == nil) {
			return nil
		} else {
			op := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			kn := xaAirVOpArg1(ak)
			if (alEqual(op, "l.fix.word") &&
				(xaListLen(as) == 1) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var"))) {
				w0 := xaAirVOpArg1(nth(0, as))
				if alEqual(w0, kn) {
					return []any{alSym("fixw")}
				} else {
					ai := alGet(defM, w0)
					if ((ai == nil) || (!(alEqual(alStr(xaAirInstOp(ai)), "l.and")))) {
						return nil
					} else {
						aas := xaAirInstArgs(ai)
						if (!((xaListLen(aas) == 2) &&
							alEq(xaAirVOpTag(nth(0, aas)), alSym("var")) &&
							alEq(xaAirVOpTag(nth(1, aas)), alSym("imm-i")) &&
							alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, aas)))))) {
							return nil
						} else {
							si := alGet(defM, xaAirVOpArg1(nth(0, aas)))
							if ((!(si == nil)) &&
								alEqual(alStr(xaAirInstOp(si)), "l.shl") &&
								(xaListLen(xaAirInstArgs(si)) == 2) &&
								alEq(xaAirVOpTag(nth(0, xaAirInstArgs(si))), alSym("var")) &&
								alEqual(xaAirVOpArg1(nth(0, xaAirInstArgs(si))), kn) &&
								alEq(xaAirVOpTag(nth(1, xaAirInstArgs(si))), alSym("imm-i")) &&
								alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(si))), 3)) {
								return []any{alSym("fw-and-shl3"), xaAirVOpArg1(nth(1, aas))}
							} else {
								return nil
							}
						}
					}
				}
			} else if (alEqual(op, "l.shl") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, as)), kn) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
				(xaAirVOpArg1(nth(1, as)) >= 1) &&
				(xaAirVOpArg1(nth(1, as)) <= 63)) {
				return []any{alSym("shl"), xaAirVOpArg1(nth(1, as))}
			} else {
				return nil
			}
		}
	}
}

// local
func xaAirR1EdgesDerive(edges any, j int64, k int64, defM any, spec any) any {
	if (edges == nil) {
		return spec
	} else {
		es := alHead(edges)
		n := xaListLen(es)
		if ((j >= n) || (k >= n)) {
			return nil
		} else {
			d := xaAirR1DeriveKind(nth(j, es), nth(k, es), defM)
			if (d == nil) {
				return nil
			} else if (spec == nil) {
				return xaAirR1EdgesDerive(alTail(edges), j, k, defM, d)
			} else if alEqual(d, spec) {
				return xaAirR1EdgesDerive(alTail(edges), j, k, defM, spec)
			} else {
				return nil
			}
		}
	}
}

// local
func xaAirR1FindK(k int64, np int64, j int64, edges any, defM any) any {
	if (k >= np) {
		return nil
	} else if (k == j) {
		return xaAirR1FindK(alWrap((k + 1)), np, j, edges, defM)
	} else {
		d := xaAirR1EdgesDerive(edges, j, k, defM, nil)
		if (!(d == nil)) {
			return alCons(k, d)
		} else {
			return xaAirR1FindK(alWrap((k + 1)), np, j, edges, defM)
		}
	}
}

// local
func xaAirR1FindPhiPair(j int64, np int64, ps any, insts []any, edges any, defM any) any {
	if (j >= np) {
		return nil
	} else {
		pjn := xaAirVDstName(nth(j, ps))
		hit := func() any { if alTruthy(xaAirR1PinnedUsesVarP(insts, 0, alLen(insts), pjn)) { return nil }; return xaAirR1FindK(0, np, j, edges, defM) }()
		if (!(hit == nil)) {
			return []any{j, alHead(hit), alTail(hit)}
		} else {
			return xaAirR1FindPhiPair(alWrap((j + 1)), np, ps, insts, edges, defM)
		}
	}
}

// local
func xaAirR1DedupOps(tas any, tnm any, dropJ int64, acc any) any {
	if (tas == nil) {
		return reverse(acc)
	} else {
		a := alHead(tas)
		if (alEq(xaAirVOpTag(a), alSym("blk-ref")) && alEqual(xaAirVOpArg1(a), tnm)) {
			return xaAirR1DedupOps(
				alTail(tas),
				tnm,
				dropJ,
				alCons([]any{alSym("blk-ref"), tnm, xaAirR1DropNth(xaAirVOpArg2(a), 0, dropJ, nil)}, acc),
			)
		} else {
			return xaAirR1DedupOps(alTail(tas), tnm, dropJ, alCons(a, acc))
		}
	}
}

// local
func xaAirR1DedupApply(blocks []any, b int64, nb int64, tid int64, tnm any, dropJ int64, pinsList any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		tm0 := xaAirBlkTerm(blk)
		tm1 := func() any {
			if (tm0 == nil) {
				return nil
			} else {
				return xaAirMkTerm(
					xaAirTermOp(tm0),
					xaAirR1DedupOps(xaAirTermArgs(tm0), tnm, dropJ, nil),
					xaAirTermSrc(tm0),
					xaAirTermAttrs(tm0),
				)
			}
		}()
		ps1 := func() any { if (b == tid) { return xaAirR1DropNth(xaAirBlkParams(blk), 0, dropJ, nil) }; return xaAirBlkParams(blk) }()
		i0 := xaAirBlkInsts(blk)
		i1 := func() any { if (b == tid) { return xaAirR1PrependVec(pinsList, i0, 0, alLen(i0), reverse(pinsList)) }; return i0 }()
		nblk := xaAirMkBlk(b, xaAirBlkName(blk), ps1, i1, tm1, xaAirBlkAttrs(blk))
		return xaAirR1DedupApply(blocks, alWrap((b + 1)), nb, tid, tnm, dropJ, pinsList, alCons(nblk, acc))
	}
}

// local
func xaAirR1DedupScan(blocks []any, b int64, nb int64, inM any, defM any, vt any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		ps := xaAirBlkParams(blk)
		np := xaListLen(ps)
		es := alGet(inM, b)
		if ((b == 0) ||
			(np < 2) ||
			(es == nil) ||
			alEq(es, alSym("sw")) ||
			alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "loop-header"))) {
			return xaAirR1DedupScan(blocks, alWrap((b + 1)), nb, inM, defM, vt)
		} else {
			hit := xaAirR1FindPhiPair(0, np, ps, xaAirBlkInsts(blk), es, defM)
			if (hit == nil) {
				return xaAirR1DedupScan(blocks, alWrap((b + 1)), nb, inM, defM, vt)
			} else {
				j := nth(0, hit)
				k := nth(1, hit)
				spec := nth(2, hit)
				pj := nth(j, ps)
				pk := nth(k, ps)
				pjn := xaAirVDstName(pj)
				pkn := xaAirVDstName(pk)
				pinsL := func() any {
					if alEq(alHead(spec), alSym("fixw")) {
						return []any{
							xaAirMkInst(
								[]any{[]any{pjn, xaAirVDstType(pj)}},
								"l.fix.word",
								[]any{[]any{alSym("var"), pkn}},
								nil,
								nil,
								nil,
							),
						}
					} else if alEq(alHead(spec), alSym("fw-and-shl3")) {
						t0 := xaAirOptLoopFreshBlk(alCat("_r1ds_", pjn, "_"), "", j, vt, map[any]any{})
						t1 := xaAirOptLoopFreshBlk(alCat("_r1da_", pjn, "_"), "", j, vt, alPut(map[any]any{}, t0, true))
						return []any{
							xaAirMkInst(
								[]any{[]any{t0, "i64"}},
								"l.shl",
								[]any{[]any{alSym("var"), pkn}, []any{alSym("imm-i"), 3}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{t1, "i64"}},
								"l.and",
								[]any{[]any{alSym("var"), t0}, []any{alSym("imm-i"), nth(1, spec)}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{pjn, xaAirVDstType(pj)}},
								"l.fix.word",
								[]any{[]any{alSym("var"), t1}},
								nil,
								nil,
								nil,
							),
						}
					} else {
						return []any{
							xaAirMkInst(
								[]any{[]any{pjn, xaAirVDstType(pj)}},
								"l.shl",
								[]any{[]any{alSym("var"), pkn}, []any{alSym("imm-i"), nth(1, spec)}},
								nil,
								nil,
								nil,
							),
						}
					}
				}()
				return []any{b, xaAirBlkName(blk), j, pinsL}
			}
		}
	}
}

// local
func xaAirR1DedupLoop(fn any, rounds int64) any {
	if (rounds <= 0) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		blkidx := xaAirFnBlkidx(fn)
		vt := xaAirFnValtbl(fn)
		inM := xaAirR1CollectIn(blocks, 0, nb, blkidx, map[any]any{})
		defM := xaAirR1DefmBlks(blocks, 0, nb, map[any]any{})
		hit := xaAirR1DedupScan(blocks, 1, nb, inM, defM, vt)
		if (hit == nil) {
			return fn
		} else {
			nfn := xaAirOptLCfgDce(
				xaAirOptRebuildFn(
					fn,
					xaAirR1DedupApply(blocks, 0, nb, nth(0, hit), nth(1, hit), nth(2, hit), nth(3, hit), nil),
				),
			)
			return xaAirR1DedupLoop(nfn, alWrap((rounds - 1)))
		}
	}
}

// Public entry: Eliminate redundant derived `l.shl` / `l.fix.word` / `fw-and-shl3` block parameters (up to 6 rounds).
func xaAirOptR1DedupPhiFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR1DedupLoop(fn, 6)
	}
}

// --- General non-counted loop-header `val (fix)` -> `i64` raw parameter unboxer ---
// Check that `pnm` is ONLY used in `l.val.bits pnm` or pass-through into `hnm` at any `fix`-typed slot in `ok-slots`.
// local
func xaAirR1LhOpsOkP(as any, pnm any, hnm any, okSlots any) any {
	if (as == nil) {
		return true
	} else if (alEq(xaAirVOpTag(alHead(as)), alSym("var")) && alEqual(xaAirVOpArg1(alHead(as)), pnm)) {
		return nil
	} else if alEq(xaAirVOpTag(alHead(as)), alSym("blk-ref")) {
		tn := xaAirVOpArg1(alHead(as))
		bargs := xaAirVOpArg2(alHead(as))
		return alAnd(
			xaAirR1LhBargsOkP(bargs, 0, pnm, alEqual(tn, hnm), okSlots),
			func() any {
				return xaAirR1LhOpsOkP(alTail(as), pnm, hnm, okSlots)
			},
		)
	} else if alEq(xaAirVOpTag(alHead(as)), alSym("sw-arm")) {
		br := xaAirVOpArg2(alHead(as))
		return alAnd(
			alEq(xaAirVOpTag(br), alSym("blk-ref")),
			func() any {
				return alAnd(
					(!(alTruthy(xaAirSbbBrefUsesAnyP(xaAirVOpArg2(br), alPut(map[any]any{}, pnm, true))))),
					func() any {
						return xaAirR1LhOpsOkP(alTail(as), pnm, hnm, okSlots)
					},
				)
			},
		)
	} else {
		return xaAirR1LhOpsOkP(alTail(as), pnm, hnm, okSlots)
	}
}

// local
func xaAirR1LhBargsOkP(bargs any, i int64, pnm any, sameH any, okSlots any) any {
	if (bargs == nil) {
		return true
	} else if (alEq(xaAirVOpTag(alHead(bargs)), alSym("var")) && alEqual(xaAirVOpArg1(alHead(bargs)), pnm)) {
		return alAnd(
			sameH,
			func() any {
				return alAnd(
					alHas(okSlots, i),
					func() any {
						return xaAirR1LhBargsOkP(alTail(bargs), alWrap((i + 1)), pnm, sameH, okSlots)
					},
				)
			},
		)
	} else {
		return xaAirR1LhBargsOkP(alTail(bargs), alWrap((i + 1)), pnm, sameH, okSlots)
	}
}

// local
func xaAirR1LhScanInsts(insts []any, i int64, n int64, pnm any, hnm any, okSlots any, bmap any) any {
	if (i >= n) {
		return alCons(true, bmap)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		if (alEqual(op, "l.val.bits") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), pnm)) {
			return xaAirR1LhScanInsts(
				insts,
				alWrap((i + 1)),
				n,
				pnm,
				hnm,
				okSlots,
				alPut(bmap, xaAirVDstName(alHead(ds)), true),
			)
		} else if (!(alTruthy(xaAirR1LhOpsOkP(as, pnm, hnm, okSlots)))) {
			return alCons(nil, bmap)
		} else {
			return xaAirR1LhScanInsts(insts, alWrap((i + 1)), n, pnm, hnm, okSlots, bmap)
		}
	}
}

// local
func xaAirR1LhCheckP(blocks []any, b int64, nb int64, pnm any, hnm any, okSlots any, bmap any) any {
	if (b >= nb) {
		return alCons(true, bmap)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		r := xaAirR1LhScanInsts(insts, 0, alLen(insts), pnm, hnm, okSlots, bmap)
		if (!alTruthy(alHead(r))) {
			return r
		} else if ((!(tm == nil)) && (!(alTruthy(xaAirR1LhOpsOkP(xaAirTermArgs(tm), pnm, hnm, okSlots))))) {
			return alCons(nil, alTail(r))
		} else {
			return xaAirR1LhCheckP(blocks, alWrap((b + 1)), nb, pnm, hnm, okSlots, alTail(r))
		}
	}
}

// Profitability: true if any `b in bmap` feeds `(l.sar b 3)`, or an incoming arg cancels `shl 3` with cmp/sar/and uses only.
// local
func xaAirR1LhArgCancellableP(arg any, defM any) any {
	if (!(alEq(xaAirVOpTag(arg), alSym("var")))) {
		return nil
	} else {
		ins := alGet(defM, xaAirVOpArg1(arg))
		if (ins == nil) {
			return nil
		} else {
			op := alStr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			if alEqual(op, "h.const") {
				return true
			} else if (alEqual(op, "l.fix.word") &&
				(xaListLen(as) == 1) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var"))) {
				w := alGet(defM, xaAirVOpArg1(nth(0, as)))
				if (w == nil) {
					return nil
				} else {
					wop := alStr(xaAirInstOp(w))
					was := xaAirInstArgs(w)
					return alOr(
						alEqual(wop, "l.shl"),
						func() any {
							return alAnd(
								alEqual(wop, "l.and"),
								func() any {
									return alAnd(
										(xaListLen(was) == 2),
										func() any {
											return alAnd(
												alEq(xaAirVOpTag(nth(0, was)), alSym("var")),
												func() any {
													return func() any {
														z := alGet(defM, xaAirVOpArg1(nth(0, was)))
														return ((!(z == nil)) &&
															(alEqual(alStr(xaAirInstOp(z)), "l.shl") || alEqual(alStr(xaAirInstOp(z)), "l.sar")))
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
			} else {
				return nil
			}
		}
	}
}

// local
func xaAirR1LhEdgesScore(edges any, pi int64, pnm any, defM any, cancel int64, nonSelf int64) any {
	if (edges == nil) {
		return alCons(cancel, nonSelf)
	} else {
		es := alHead(edges)
		a := func() any { if (pi < xaListLen(es)) { return nth(pi, es) }; return nil }()
		if (a == nil) {
			return alCons(0, 99)
		} else if (alEq(xaAirVOpTag(a), alSym("var")) && alEqual(xaAirVOpArg1(a), pnm)) {
			return xaAirR1LhEdgesScore(alTail(edges), pi, pnm, defM, cancel, nonSelf)
		} else {
			return xaAirR1LhEdgesScore(
				alTail(edges),
				pi,
				pnm,
				defM,
				func() any { if alTruthy(xaAirR1LhArgCancellableP(a, defM)) { return alWrap((cancel + 1)) }; return cancel }(),
				alWrap((nonSelf + 1)),
			)
		}
	}
}

// Scan all uses of `bmap`: returns `(cons sc bc)` where `(l.add b (i 8*K))` counts as `sc` when small offset, not `bc`.
// local
func xaAirR1LhBuseInsts(insts []any, i int64, n int64, bmap any, isCold any, sc int64, bc int64) any {
	if (i >= n) {
		return alCons(sc, bc)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		hit := xaAirSbbOpsUsesAnyP(as, bmap)
		if (!alTruthy(hit)) {
			return xaAirR1LhBuseInsts(insts, alWrap((i + 1)), n, bmap, isCold, sc, bc)
		} else if (alEqual(op, "l.sar") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
			return xaAirR1LhBuseInsts(insts, alWrap((i + 1)), n, bmap, isCold, alWrap((sc + 1)), bc)
		} else if (alTruthy(xaAirS3CmpOpP(op)) || alEqual(op, "l.and") || alTruthy(isCold)) {
			return xaAirR1LhBuseInsts(insts, alWrap((i + 1)), n, bmap, isCold, sc, bc)
		} else {
			return xaAirR1LhBuseInsts(insts, alWrap((i + 1)), n, bmap, isCold, sc, alWrap((bc + 1)))
		}
	}
}

// local
func xaAirR1LhBuseBlks(blocks []any, b int64, nb int64, bmap any, sc int64, bc int64) any {
	if (b >= nb) {
		return alCons(sc, bc)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		isC := xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold")
		r := xaAirR1LhBuseInsts(insts, 0, alLen(insts), bmap, isC, sc, bc)
		tm := xaAirBlkTerm(blk)
		bc1 := func() any { if ((!(tm == nil)) && alTruthy(xaAirSbbOpsUsesAnyP(xaAirTermArgs(tm), bmap))) { return alWrap((alTail(r) + 2)) }; return alTail(r) }()
		return xaAirR1LhBuseBlks(blocks, alWrap((b + 1)), nb, bmap, alHead(r), bc1)
	}
}

// Emit `(l.sar (l.val.bits arg) 3)` (or `(l.sar w 3)` / `(i K)`) at end of predecessor block for edge arg `a`.
// local
func xaAirR1LhUnboxArg(a any, pnm any, rnm any, defM any, pfx any, vt any, taken any, exAcc any) any {
	if (alEq(xaAirVOpTag(a), alSym("var")) && alEqual(xaAirVOpArg1(a), pnm)) {
		return []any{[]any{alSym("var"), rnm}, exAcc, taken}
	} else if (alEq(xaAirVOpTag(a), alSym("var")) && (!(alGet(defM, xaAirVOpArg1(a)) == nil))) {
		ins := alGet(defM, xaAirVOpArg1(a))
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "h.const") &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0, as))))) {
			return []any{[]any{alSym("imm-i"), xaAirVOpArg1(nth(0, as))}, exAcc, taken}
		} else if (alEqual(op, "l.fix.word") &&
			(xaListLen(as) == 1) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var"))) {
			tn := xaAirOptLoopFreshBlk(pfx, "_u", 0, vt, taken)
			i0 := xaAirMkInst(
				[]any{[]any{tn, "i64"}},
				"l.sar",
				[]any{nth(0, as), []any{alSym("imm-i"), 3}},
				nil,
				nil,
				nil,
			)
			return []any{[]any{alSym("var"), tn}, alCons(i0, exAcc), alPut(taken, tn, true)}
		} else {
			t0 := xaAirOptLoopFreshBlk(pfx, "_b", 0, vt, taken)
			t1 := xaAirOptLoopFreshBlk(pfx, "_u", 0, vt, alPut(taken, t0, true))
			i0 := xaAirMkInst([]any{[]any{t0, "i64"}}, "l.val.bits", []any{a}, nil, nil, nil)
			i1 := xaAirMkInst(
				[]any{[]any{t1, "i64"}},
				"l.sar",
				[]any{[]any{alSym("var"), t0}, []any{alSym("imm-i"), 3}},
				nil,
				nil,
				nil,
			)
			return []any{
				[]any{alSym("var"), t1},
				alCons(i1, alCons(i0, exAcc)),
				alPut(alPut(taken, t0, true), t1, true),
			}
		}
	} else {
		t0 := xaAirOptLoopFreshBlk(pfx, "_b", 0, vt, taken)
		t1 := xaAirOptLoopFreshBlk(pfx, "_u", 0, vt, alPut(taken, t0, true))
		i0 := xaAirMkInst([]any{[]any{t0, "i64"}}, "l.val.bits", []any{a}, nil, nil, nil)
		i1 := xaAirMkInst(
			[]any{[]any{t1, "i64"}},
			"l.sar",
			[]any{[]any{alSym("var"), t0}, []any{alSym("imm-i"), 3}},
			nil,
			nil,
			nil,
		)
		return []any{
			[]any{alSym("var"), t1},
			alCons(i1, alCons(i0, exAcc)),
			alPut(alPut(taken, t0, true), t1, true),
		}
	}
}

// local
func xaAirR1LhRepNth(xs any, i int64, ti int64, nv any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaAirR1LhRepNth(
			alTail(xs),
			alWrap((i + 1)),
			ti,
			nv,
			alCons(func() any { if (i == ti) { return nv }; return alHead(xs) }(), acc),
		)
	}
}

// Rewrite every `blk-ref` to `hnm` for unboxed slot map `rmap` (`pi -> rnm`, `pmap`: `pnm -> rnm`).
// local
func xaAirR1LhUnboxBargs(bargs any, i int64, rmap any, pmap any, defM any, pfx any, vt any, taken any, exAcc any, bAcc any) any {
	if (bargs == nil) {
		return []any{reverse(bAcc), exAcc, taken}
	} else {
		a := alHead(bargs)
		if alHas(rmap, i) {
			aRaw := func() any { if (alEq(xaAirVOpTag(a), alSym("var")) && alHas(pmap, xaAirVOpArg1(a))) { return []any{[]any{alSym("var"), alGet(pmap, xaAirVOpArg1(a))}, exAcc, taken} }; return xaAirR1LhUnboxArg(a, "", "", defM, alCat(pfx, "_", alStr(i)), vt, taken, exAcc) }()
			return xaAirR1LhUnboxBargs(
				alTail(bargs),
				alWrap((i + 1)),
				rmap,
				pmap,
				defM,
				pfx,
				vt,
				nth(2, aRaw),
				nth(1, aRaw),
				alCons(nth(0, aRaw), bAcc),
			)
		} else {
			return xaAirR1LhUnboxBargs(
				alTail(bargs),
				alWrap((i + 1)),
				rmap,
				pmap,
				defM,
				pfx,
				vt,
				taken,
				exAcc,
				alCons(a, bAcc),
			)
		}
	}
}

// Rewrite `tas` for `hnm`, splitting conditional `br` arms that need unboxing `ex` into edge blocks off hot loop headers.
// local
func xaAirR1LhRwTasG(tas any, hnm any, rmap any, pmap any, defM any, pfx any, ei int64, isBr any, vt any, taken any, blkidx any, tb any, nid int64, exAcc any, tAcc any, ebAcc any) any {
	if (tas == nil) {
		return []any{reverse(tAcc), exAcc, taken, tb, nid, ebAcc}
	} else {
		a := alHead(tas)
		if (alEq(xaAirVOpTag(a), alSym("blk-ref")) && alEqual(xaAirVOpArg1(a), hnm)) {
			r := xaAirR1LhUnboxBargs(
				xaAirVOpArg2(a),
				0,
				rmap,
				pmap,
				defM,
				alCat(pfx, alStr(ei)),
				vt,
				taken,
				func() any { if alTruthy(isBr) { return nil }; return exAcc }(),
				nil,
			)
			nb := []any{alSym("blk-ref"), hnm, nth(0, r)}
			rex := nth(1, r)
			if (alTruthy(isBr) && pairp(rex)) {
				enm := xaAirOptLoopFreshBlk(alCat(pfx, "e"), "", ei, blkidx, tb)
				eb := xaAirMkBlk(
					nid,
					enm,
					nil,
					xaAirListToVec(reverse(rex)),
					xaAirMkTerm("jump", []any{nb}, nil, nil),
					nil,
				)
				return xaAirR1LhRwTasG(
					alTail(tas),
					hnm,
					rmap,
					pmap,
					defM,
					pfx,
					alWrap((ei + 1)),
					isBr,
					vt,
					nth(2, r),
					blkidx,
					alPut(tb, enm, true),
					alWrap((nid + 1)),
					exAcc,
					alCons([]any{alSym("blk-ref"), enm, nil}, tAcc),
					alCons(eb, ebAcc),
				)
			} else {
				return xaAirR1LhRwTasG(
					alTail(tas),
					hnm,
					rmap,
					pmap,
					defM,
					pfx,
					alWrap((ei + 1)),
					isBr,
					vt,
					nth(2, r),
					blkidx,
					tb,
					nid,
					func() any { if alTruthy(isBr) { return exAcc }; return rex }(),
					alCons(nb, tAcc),
					ebAcc,
				)
			}
		} else {
			return xaAirR1LhRwTasG(
				alTail(tas),
				hnm,
				rmap,
				pmap,
				defM,
				pfx,
				alWrap((ei + 1)),
				isBr,
				vt,
				taken,
				blkidx,
				tb,
				nid,
				exAcc,
				alCons(a, tAcc),
				ebAcc,
			)
		}
	}
}

// local
func xaAirR1LhRwInstsG(insts []any, i int64, n int64, pmap any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		rnm := func() any {
			if (alEqual(op, "l.val.bits") &&
				(xaListLen(as) == 1) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var"))) {
				return alGet(pmap, xaAirVOpArg1(nth(0, as)))
			} else {
				return nil
			}
		}()
		nins := func() any {
			if (rnm == nil) {
				return ins
			} else {
				return xaAirMkInst(
					xaAirInstDsts(ins),
					"l.shl",
					[]any{[]any{alSym("var"), rnm}, []any{alSym("imm-i"), 3}},
					nil,
					xaAirInstSrc(ins),
					nil,
				)
			}
		}()
		return xaAirR1LhRwInstsG(insts, alWrap((i + 1)), n, pmap, alCons(nins, acc))
	}
}

// local
func xaAirR1LhRepPs(ps any, i int64, rmap any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		rnm := alGet(rmap, i)
		return xaAirR1LhRepPs(
			alTail(ps),
			alWrap((i + 1)),
			rmap,
			alCons(func() any { if (rnm == nil) { return alHead(ps) }; return []any{rnm, "i64"} }(), acc),
		)
	}
}

// local
func xaAirR1LhApplyG(blocks []any, b int64, nb int64, hid int64, hnm any, rmap any, pmap any, defM any, vt any, taken any, blkidx any, tb any, nid int64, acc any, ebAcc any) any {
	if (b >= nb) {
		return xaAirListToVec(xaAppendFast(reverse(acc), reverse(ebAcc)))
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		tm0 := xaAirBlkTerm(blk)
		isBr := ((!(tm0 == nil)) && alEqual(alStr(xaAirTermOp(tm0)), "br"))
		ps1 := func() any { if (b == hid) { return xaAirR1LhRepPs(xaAirBlkParams(blk), 0, rmap, nil) }; return xaAirBlkParams(blk) }()
		il0 := xaAirR1LhRwInstsG(insts, 0, alLen(insts), pmap, nil)
		tr := func() any {
			if (tm0 == nil) {
				return []any{nil, nil, taken, tb, nid, ebAcc}
			} else {
				return xaAirR1LhRwTasG(
					xaAirTermArgs(tm0),
					hnm,
					rmap,
					pmap,
					defM,
					alCat("_r1u_", alStr(b), "_"),
					0,
					isBr,
					vt,
					taken,
					blkidx,
					tb,
					nid,
					nil,
					nil,
					ebAcc,
				)
			}
		}()
		tm1 := func() any { if (tm0 == nil) { return nil }; return xaAirMkTerm(xaAirTermOp(tm0), nth(0, tr), xaAirTermSrc(tm0), xaAirTermAttrs(tm0)) }()
		ex := reverse(nth(1, tr))
		i1 := xaAirListToVec(func() any { if (ex == nil) { return il0 }; return xaAppendFast(il0, ex) }())
		nblk := xaAirMkBlk(b, xaAirBlkName(blk), ps1, i1, tm1, xaAirBlkAttrs(blk))
		return xaAirR1LhApplyG(
			blocks,
			alWrap((b + 1)),
			nb,
			hid,
			hnm,
			rmap,
			pmap,
			defM,
			vt,
			nth(2, tr),
			blkidx,
			nth(3, tr),
			nth(4, tr),
			alCons(nblk, acc),
			nth(5, tr),
		)
	}
}

// Collect candidate `val (fix)` param slots of `H` that only use `l.val.bits` or pass into other `fix` slots of `H`.
// local
func xaAirR1LhFixSlots(ps any, pi int64, vt any, m any) any {
	if (ps == nil) {
		return m
	} else {
		p := alHead(ps)
		pnm := xaAirVDstName(p)
		pty := alStr(xaAirVDstType(p))
		pfs := xaAirVValFacts(pnm, vt)
		return xaAirR1LhFixSlots(
			alTail(ps),
			alWrap((pi + 1)),
			vt,
			func() any { if (alEqual(pty, "val") && alTruthy(xaAirOptTagsHasP(pfs, "fix"))) { return alPut(m, pi, pnm) }; return m }(),
		)
	}
}

// Filter `cand-m` (`pi -> pnm`) to the largest closed set where every `p in cand-m` only passes into slots in `cand-m`.
// local
func xaAirR1LhPruneOne(blocks []any, nb int64, hnm any, ks any, candM any, ncand any, chg any) any {
	if (ks == nil) {
		return alCons(ncand, chg)
	} else {
		pi := alHead(ks)
		pnm := alGet(candM, pi)
		chk := xaAirR1LhCheckP(blocks, 0, nb, pnm, hnm, candM, map[any]any{})
		if (alTruthy(alHead(chk)) && (alLen(alTail(chk)) > 0)) {
			return xaAirR1LhPruneOne(blocks, nb, hnm, alTail(ks), candM, alPut(ncand, pi, pnm), chg)
		} else {
			return xaAirR1LhPruneOne(blocks, nb, hnm, alTail(ks), candM, ncand, true)
		}
	}
}

// Fail closed (return empty map) if closure does not reach fixpoint within fuel.
// local
func xaAirR1LhClose(blocks []any, nb int64, hnm any, candM any, fuel int64) any {
	if (alLen(candM) == 0) {
		return candM
	} else if (fuel <= 0) {
		return map[any]any{}
	} else {
		r := xaAirR1LhPruneOne(blocks, nb, hnm, mapKeys(candM), candM, map[any]any{}, nil)
		if (!alTruthy(alTail(r))) {
			return alHead(r)
		} else {
			return xaAirR1LhClose(blocks, nb, hnm, alHead(r), alWrap((fuel - 1)))
		}
	}
}

// Check whether candidate group `cand-m` is closed and profitable (requires `(car chk)` for every candidate).
// local
func xaAirR1LhGroupProf(blocks []any, nb int64, hnm any, ks any, candM any, edges any, defM any, totGain int64, okAll bool) any {
	if ((ks == nil) || (!alTruthy(okAll))) {
		return alAnd(okAll, func() any { return (totGain >= 1) })
	} else {
		pi := alHead(ks)
		pnm := alGet(candM, pi)
		chk := xaAirR1LhCheckP(blocks, 0, nb, pnm, hnm, candM, map[any]any{})
		bu := xaAirR1LhBuseBlks(blocks, 0, nb, alTail(chk), 0, 0)
		sc := alHead(bu)
		bc := alTail(bu)
		es := xaAirR1LhEdgesScore(edges, pi, pnm, defM, 0, 0)
		gain := alWrap((sc + alHead(es)))
		pOk := alAnd(
			alHead(chk),
			func() any {
				return ((sc >= 1) && ((bc <= 1) || ((bc <= 3) && (alHead(es) >= 2))))
			},
		)
		return xaAirR1LhGroupProf(
			blocks,
			nb,
			hnm,
			alTail(ks),
			candM,
			edges,
			defM,
			alWrap((totGain + gain)),
			alAnd(okAll, func() any { return pOk }),
		)
	}
}

// local
func xaAirR1LhBuildRmaps(ks any, candM any, vt any, taken any, rmap any, pmap any) any {
	if (ks == nil) {
		return alCons(rmap, pmap)
	} else {
		pi := alHead(ks)
		pnm := alGet(candM, pi)
		rnm := xaAirOptLoopFreshBlk(alCat(pnm, "_raw"), "", pi, vt, taken)
		return xaAirR1LhBuildRmaps(
			alTail(ks),
			candM,
			vt,
			alPut(taken, rnm, true),
			alPut(rmap, pi, rnm),
			alPut(pmap, pnm, rnm),
		)
	}
}

// local
func xaAirR1LhScan(blocks []any, b int64, nb int64, inM any, defM any, vt any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		ps := xaAirBlkParams(blk)
		es := alGet(inM, b)
		if ((b == 0) ||
			(ps == nil) ||
			(es == nil) ||
			alEq(es, alSym("sw")) ||
			(!(alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "loop-header"))))) {
			return xaAirR1LhScan(blocks, alWrap((b + 1)), nb, inM, defM, vt)
		} else {
			hnm := xaAirBlkName(blk)
			c0 := xaAirR1LhFixSlots(ps, 0, vt, map[any]any{})
			cm := xaAirR1LhClose(blocks, nb, hnm, c0, alWrap((alLen(c0) + 1)))
			if ((alLen(cm) > 0) &&
				alTruthy(xaAirR1LhGroupProf(blocks, nb, hnm, mapKeys(cm), cm, es, defM, 0, true))) {
				rm := xaAirR1LhBuildRmaps(mapKeys(cm), cm, vt, map[any]any{}, map[any]any{}, map[any]any{})
				return []any{b, hnm, alHead(rm), alTail(rm)}
			} else {
				return xaAirR1LhScan(blocks, alWrap((b + 1)), nb, inM, defM, vt)
			}
		}
	}
}

// local
func xaAirR1LhLoop(fn any, rounds int64) any {
	if (rounds <= 0) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		blkidx := xaAirFnBlkidx(fn)
		vt := xaAirFnValtbl(fn)
		inM := xaAirR1CollectIn(blocks, 0, nb, blkidx, map[any]any{})
		defM := xaAirR1DefmBlks(blocks, 0, nb, map[any]any{})
		hit := xaAirR1LhScan(blocks, 1, nb, inM, defM, vt)
		if (hit == nil) {
			return fn
		} else {
			nfn := xaAirOptRebuildFn(
				fn,
				xaAirR1LhApplyG(
					blocks,
					0,
					nb,
					nth(0, hit),
					nth(1, hit),
					nth(2, hit),
					nth(3, hit),
					defM,
					vt,
					map[any]any{},
					blkidx,
					map[any]any{},
					nb,
					nil,
					nil,
				),
			)
			return xaAirR1LhLoop(nfn, alWrap((rounds - 1)))
		}
	}
}

// Public entry: Unbox profitable `loop-header` `(p val (fix))` param groups into raw `i64` (`l.val.bits p -> l.shl p_raw 3`).
func xaAirOptR1UnboxLhFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR1LhLoop(fn, 4)
	}
}

// === R1-E: LCA-dominator pure non-val-arg branch sinking (`xa-air-opt-r1-sink-br-fn`, sinks `l.shl/add/sub/and/fix.word` to use LCA) ===
// local
func xaAirR1Lca2(a int64, b int64, idom any, nb int64) int64 {
	if (a == b) {
		return a
	} else if alTruthy(xaAirR1DomP(a, b, idom, nb)) {
		return a
	} else if alTruthy(xaAirR1DomP(b, a, idom, nb)) {
		return b
	} else if (a <= 0) {
		return 0
	} else {
		p := alGet(idom, a)
		if ((p == nil) || (p == a)) {
			return 0
		} else {
			return xaAirR1Lca2(p, b, idom, nb)
		}
	}
}

// True when no block strictly below `top` up to and including `cur` carries `loop-header`.
// local
func xaAirR1NoLhPathP(cur int64, top int64, idom any, lhM any, fuel int64) any {
	if (cur == top) {
		return true
	} else if ((fuel <= 0) || (cur <= 0) || alHas(lhM, cur)) {
		return nil
	} else {
		p := alGet(idom, cur)
		if ((p == nil) || (p == cur)) {
			return nil
		} else {
			return xaAirR1NoLhPathP(p, top, idom, lhM, alWrap((fuel - 1)))
		}
	}
}

// local
func xaAirR1LcaMark(v any, b int64, lm any, idom any, nb int64) any {
	cur := alGet(lm, v)
	return alPut(lm, v, func() any { if (cur == nil) { return b }; return xaAirR1Lca2(cur, b, idom, nb) }())
}

// local
func xaAirR1LcaBargs(as any, b int64, lm any, idom any, nb int64) any {
	if (as == nil) {
		return lm
	} else {
		a := alHead(as)
		return xaAirR1LcaBargs(
			alTail(as),
			b,
			func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return xaAirR1LcaMark(xaAirVOpArg1(a), b, lm, idom, nb) }; return lm }(),
			idom,
			nb,
		)
	}
}

// local
func xaAirR1LcaOps(as any, b int64, lm any, idom any, nb int64) any {
	if (as == nil) {
		return lm
	} else {
		a := alHead(as)
		tg := xaAirVOpTag(a)
		if alEq(tg, alSym("var")) {
			return xaAirR1LcaOps(alTail(as), b, xaAirR1LcaMark(xaAirVOpArg1(a), b, lm, idom, nb), idom, nb)
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirR1LcaOps(alTail(as), b, xaAirR1LcaBargs(xaAirVOpArg2(a), b, lm, idom, nb), idom, nb)
		} else if alEq(tg, alSym("sw-arm")) {
			br := xaAirVOpArg2(a)
			return xaAirR1LcaOps(
				alTail(as),
				b,
				func() any { if alEq(xaAirVOpTag(br), alSym("blk-ref")) { return xaAirR1LcaBargs(xaAirVOpArg2(br), b, lm, idom, nb) }; return lm }(),
				idom,
				nb,
			)
		} else {
			return xaAirR1LcaOps(alTail(as), b, lm, idom, nb)
		}
	}
}

// local
func xaAirR1LcaInsts(insts []any, i int64, n int64, b int64, lm any, idom any, nb int64) any {
	if (i >= n) {
		return lm
	} else {
		return xaAirR1LcaInsts(
			insts,
			alWrap((i + 1)),
			n,
			b,
			xaAirR1LcaOps(xaAirInstArgs(alVecRef(insts, i)), b, lm, idom, nb),
			idom,
			nb,
		)
	}
}

// local
func xaAirR1LcaBlks(blocks []any, b int64, nb int64, lm any, idom any) any {
	if (b >= nb) {
		return lm
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		lm1 := xaAirR1LcaInsts(insts, 0, alLen(insts), b, lm, idom, nb)
		lm2 := func() any { if (tm == nil) { return lm1 }; return xaAirR1LcaOps(xaAirTermArgs(tm), b, lm1, idom, nb) }()
		return xaAirR1LcaBlks(blocks, alWrap((b + 1)), nb, lm2, idom)
	}
}

// local
func xaAirR1LhSet(blocks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		isLh := xaAirOptLicmTagP(xaAirBlkAttrs(alVecRef(blocks, b)), "loop-header")
		return xaAirR1LhSet(
			blocks,
			alWrap((b + 1)),
			nb,
			func() any { if alTruthy(isLh) { return alPut(m, b, true) }; return m }(),
		)
	}
}

// True when an inst in `tb` (`insts[i..n)`) reads `dset` and is itself a sink candidate with use LCA outside `tb`.
// local
func xaAirR1SbrUserMovesP(insts []any, i int64, n int64, tb int64, dset any, lm any, vt any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		l := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return alGet(lm, xaAirVDstName(alHead(ds))) }; return nil }()
		if ((!(l == nil)) &&
			(!(l == tb)) &&
			alTruthy(xaAirSbbOpsUsesAnyP(as, dset)) &&
			alTruthy(xaAirR1PureSinkOpP(alStr(xaAirInstOp(ins)))) &&
			alTruthy(xaAirR1NoValArgsP(as, vt))) {
			return true
		} else {
			return xaAirR1SbrUserMovesP(insts, alWrap((i + 1)), n, tb, dset, lm, vt)
		}
	}
}

// Also allow cloning `(l.shl x (i 3))` out of loop-header `B` when used solely in 2 strictly-dominated non-header blocks.
// local
func xaAirR1SbrScan(blocks []any, insts []any, i int64, b int64, lm any, um any, idom any, lhM any, vt any, rawM any, nb int64, taken any, sinkM any, csubM any, sunkFrom any, kept any, chg any) any {
	if (i < 0) {
		return []any{xaAirListToVec(kept), taken, sinkM, csubM, chg}
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		op := alStr(xaAirInstOp(ins))
		dn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		lca := func() any { if (dn == nil) { return nil }; return alGet(lm, dn) }()
		can := alAnd(
			(!(dn == nil)),
			func() any {
				return alAnd(
					(!(alHas(csubM, b))),
					func() any {
						return alAnd(
							xaAirR1PureSinkOpP(op),
							func() any {
								return alAnd(
									xaAirR1NoValArgsP(xaAirInstArgs(ins), vt),
									func() any {
										return (!(alTruthy(xaAirR3sdOpsInP(xaAirInstArgs(ins), rawM))))
									},
								)
							},
						)
					},
				)
			},
		)
		if (alTruthy(can) &&
			(!(lca == nil)) &&
			(!(lca == b)) &&
			(!(alHas(csubM, lca))) &&
			alTruthy(xaAirR1DomP(b, lca, idom, nb)) &&
			alTruthy(xaAirR1NoLhPathP(lca, b, idom, lhM, nb)) &&
			(!(alTruthy(xaAirR1BlkPinnedUsesP(blocks, lca, dn))))) {
			return xaAirR1SbrScan(
				blocks,
				insts,
				alWrap((i - 1)),
				b,
				lm,
				um,
				idom,
				lhM,
				vt,
				rawM,
				nb,
				taken,
				alPut(sinkM, lca, alCons(ins, alGet(sinkM, lca))),
				csubM,
				sunkFrom,
				kept,
				true,
			)
		} else if (alTruthy(can) &&
			alHas(lhM, b) &&
			alEqual(op, "l.shl") &&
			alTruthy(func() any {
				us := alGet(um, dn)
				return alAnd(
					pairp(us),
					func() any {
						return alAnd(
							(!(alEq(us, alSym("many")))),
							func() any {
								return alAnd(
									pairp(alTail(us)),
									func() any {
										return alAnd(
											(alTail(alTail(us)) == nil),
											func() any {
												return alAnd(
													(!(alHead(us) == b)),
													func() any {
														return alAnd(
															(!(alHead(alTail(us)) == b)),
															func() any {
																return alAnd(
																	(!(alHas(sunkFrom, alHead(us)))),
																	func() any {
																		return alAnd(
																			(!(alHas(sunkFrom, alHead(alTail(us))))),
																			func() any {
																				return alAnd(
																					(!(alHas(sinkM, alHead(us)))),
																					func() any {
																						return alAnd(
																							(!(alHas(sinkM, alHead(alTail(us))))),
																							func() any {
																								return alAnd(
																									(!(alHas(csubM, alHead(us)))),
																									func() any {
																										return alAnd(
																											(!(alHas(csubM, alHead(alTail(us))))),
																											func() any {
																												return alAnd(
																													xaAirR1DomP(b, alHead(us), idom, nb),
																													func() any {
																														return alAnd(
																															xaAirR1DomP(b, alHead(alTail(us)), idom, nb),
																															func() any {
																																return alAnd(
																																	xaAirR1NoLhPathP(alHead(us), b, idom, lhM, nb),
																																	func() any {
																																		return alAnd(
																																			xaAirR1NoLhPathP(alHead(alTail(us)), b, idom, lhM, nb),
																																			func() any {
																																				return alAnd(
																																					(!(alTruthy(xaAirR1BlkPinnedUsesP(blocks, alHead(us), dn)))),
																																					func() any {
																																						return alAnd(
																																							(!(alTruthy(xaAirR1BlkPinnedUsesP(blocks, alHead(alTail(us)), dn)))),
																																							func() any {
																																								return func() any {
																																									ti := xaAirBlkInsts(alVecRef(blocks, alHead(alTail(us))))
																																									return (!(alTruthy(xaAirR1SbrUserMovesP(
																																										ti,
																																										0,
																																										alLen(ti),
																																										alHead(alTail(us)),
																																										alPut(map[any]any{}, dn, true),
																																										lm,
																																										vt,
																																									))))
																																								}()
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
			}())) {
			us := alGet(um, dn)
			t0 := alHead(us)
			t1 := alHead(alTail(us))
			dn2 := xaAirOptLoopFreshBlk(alCat("_r1h_", dn, "_"), "", t1, vt, taken)
			ins2 := xaAirMkInst(
				[]any{[]any{dn2, xaAirVDstType(alHead(ds))}},
				op,
				xaAirInstArgs(ins),
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			sm1 := alPut(sinkM, t0, alCons(ins, alGet(sinkM, t0)))
			sm2 := alPut(sm1, t1, alCons(ins2, alGet(sm1, t1)))
			cs1 := alPut(csubM, t1, alPut(func() any { if alHas(csubM, t1) { return alGet(csubM, t1) }; return map[any]any{} }(), dn, []any{alSym("var"), dn2}))
			return xaAirR1SbrScan(
				blocks,
				insts,
				alWrap((i - 1)),
				b,
				lm,
				um,
				idom,
				lhM,
				vt,
				rawM,
				nb,
				alPut(taken, dn2, true),
				sm2,
				cs1,
				sunkFrom,
				kept,
				true,
			)
		} else {
			return xaAirR1SbrScan(
				blocks,
				insts,
				alWrap((i - 1)),
				b,
				lm,
				um,
				idom,
				lhM,
				vt,
				rawM,
				nb,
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
func xaAirR1SbrBlks(blocks []any, rrpo any, nb int64, lm any, um any, idom any, lhM any, vt any, rawM any, taken any, sinkM any, csubM any, sunkFrom any, edits any, chg any) any {
	if (rrpo == nil) {
		return []any{edits, sinkM, csubM, chg}
	} else {
		b := alHead(rrpo)
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		r := xaAirR1SbrScan(
			blocks,
			insts,
			alWrap((alLen(insts) - 1)),
			b,
			lm,
			um,
			idom,
			lhM,
			vt,
			rawM,
			nb,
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
		return xaAirR1SbrBlks(
			blocks,
			alTail(rrpo),
			nb,
			lm,
			um,
			idom,
			lhM,
			vt,
			rawM,
			nth(1, r),
			nth(2, r),
			nth(3, r),
			func() any { if alTruthy(bchg) { return alPut(sunkFrom, b, true) }; return sunkFrom }(),
			ed1,
			alOr(chg, func() any { return bchg }),
		)
	}
}

// local
func xaAirOptR1SinkBrOnce(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	blkidx := xaAirFnBlkidx(fn)
	vt := xaAirFnValtbl(fn)
	if (nb < 3) {
		return fn
	} else {
		pri := xaAirOptBlksPri(blocks, blkidx)
		rpo := nth(1, pri)
		idom := nth(2, pri)
		if (!(xaListLen(rpo) == nb)) {
			return fn
		} else {
			lhM := xaAirR1LhSet(blocks, 0, nb, map[any]any{})
			lm := xaAirR1LcaBlks(blocks, 0, nb, map[any]any{}, idom)
			um := xaAirR1UsesBlks(blocks, 0, nb, map[any]any{})
			rawM := xaAirR3sdRawBlks(rpo, blocks, vt, map[any]any{})
			r := xaAirR1SbrBlks(
				blocks,
				reverse(rpo),
				nb,
				lm,
				um,
				idom,
				lhM,
				vt,
				rawM,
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

// === R1-F: Exact `l.ult`-guarded `(l.sar (l.add (l.shl x 3) (i 8*K)) 3) -> (l.add x (i K))` for `sw(x)<=61, 1<=K<=16, lim<2^56` ===
// True when `v` is proven in `[0, 2^56)` (directly in `len-m` or saturating `l.select (l.uge ln rhs) (l.sub ln rhs) 0`).
// local
func xaAirR1Lim56P(v any, lenM any, defM any) any {
	return alOr(
		alHas(lenM, v),
		func() any {
			return func() any {
				ins := alGet(defM, v)
				if ((ins == nil) || (!(alEqual(alStr(xaAirInstOp(ins)), "l.select")))) {
					return nil
				} else {
					as := xaAirInstArgs(ins)
					return alAnd(
						(xaListLen(as) == 3),
						func() any {
							return alAnd(
								alEq(xaAirVOpTag(nth(0, as)), alSym("var")),
								func() any {
									return alAnd(
										alEq(xaAirVOpTag(nth(1, as)), alSym("var")),
										func() any {
											return alAnd(
												alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")),
												func() any {
													return alAnd(
														alEqual(xaAirVOpArg1(nth(2, as)), 0),
														func() any {
															return func() any {
																ci := alGet(defM, xaAirVOpArg1(nth(0, as)))
																si := alGet(defM, xaAirVOpArg1(nth(1, as)))
																return alAnd(
																	(!(ci == nil)),
																	func() any {
																		return alAnd(
																			alEqual(alStr(xaAirInstOp(ci)), "l.uge"),
																			func() any {
																				return alAnd(
																					(!(si == nil)),
																					func() any {
																						return alAnd(
																							alEqual(alStr(xaAirInstOp(si)), "l.sub"),
																							func() any {
																								return func() any {
																									cas := xaAirInstArgs(ci)
																									sas := xaAirInstArgs(si)
																									return ((xaListLen(cas) == 2) &&
																										(xaListLen(sas) == 2) &&
																										alEq(xaAirVOpTag(nth(0, sas)), alSym("var")) &&
																										alHas(lenM, xaAirVOpArg1(nth(0, sas))) &&
																										alEqual(nth(0, cas), nth(0, sas)) &&
																										alEqual(nth(1, cas), nth(1, sas)))
																								}()
																							},
																						)
																					},
																				)
																			},
																		)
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
						},
					)
				}
			}()
		},
	)
}

// True when `b` only uses `dn` safely (dominated by `safe-m` or only in `l.ult dn lim56` / wrap-len check + true-arm pass).
// local
func xaAirR1UaBlkOkP(blocks []any, nb int64, blk []any, b int64, dn any, safeM any, lenM any, defM any) any {
	if alHas(safeM, b) {
		return true
	} else {
		insts := xaAirBlkInsts(blk)
		n := alLen(insts)
		tm := xaAirBlkTerm(blk)
		okI := xaAirR1UaInstsOkP(blocks, nb, b, insts, 0, n, tm, dn, lenM, defM)
		if (!alTruthy(okI)) {
			return nil
		} else if ((tm == nil) ||
			(!(alTruthy(xaAirSbbOpsUsesAnyP(xaAirTermArgs(tm), alPut(map[any]any{}, dn, true)))))) {
			return true
		} else {
			tas := xaAirTermArgs(tm)
			return alAnd(
				alEqual(alStr(xaAirTermOp(tm)), "br"),
				func() any {
					return alAnd(
						(xaListLen(tas) == 3),
						func() any {
							return alAnd(
								alEq(xaAirVOpTag(nth(0, tas)), alSym("var")),
								func() any {
									return alAnd(
										func() any {
											ci := alGet(defM, xaAirVOpArg1(nth(0, tas)))
											return alAnd(
												(!(ci == nil)),
												func() any {
													return alAnd(
														alEqual(alStr(xaAirInstOp(ci)), "l.ult"),
														func() any {
															return alAnd(
																(xaListLen(xaAirInstArgs(ci)) == 2),
																func() any {
																	return alAnd(
																		alEq(xaAirVOpTag(nth(0, xaAirInstArgs(ci))), alSym("var")),
																		func() any {
																			return alAnd(
																				alEqual(xaAirVOpArg1(nth(0, xaAirInstArgs(ci))), dn),
																				func() any {
																					return alAnd(
																						alEq(xaAirVOpTag(nth(1, xaAirInstArgs(ci))), alSym("var")),
																						func() any {
																							return xaAirR1Lim56P(xaAirVOpArg1(nth(1, xaAirInstArgs(ci))), lenM, defM)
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
										}(),
										func() any {
											return (!(alTruthy(xaAirSbbOpsUsesAnyP([]any{nth(2, tas)}, alPut(map[any]any{}, dn, true)))))
										},
									)
								},
							)
						},
					)
				},
			)
		}
	}
}

// local
func xaAirR1UaInstsOkP(blocks []any, nb int64, b int64, insts []any, i int64, n int64, tm any, dn any, lenM any, defM any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		as := xaAirInstArgs(ins)
		if (!(alTruthy(xaAirSbbOpsUsesAnyP(as, alPut(map[any]any{}, dn, true))))) {
			return xaAirR1UaInstsOkP(blocks, nb, b, insts, alWrap((i + 1)), n, tm, dn, lenM, defM)
		} else {
			op := alStr(xaAirInstOp(ins))
			ds := xaAirInstDsts(ins)
			if (alEqual(op, "l.ult") &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, as)), dn) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
				alTruthy(xaAirR1Lim56P(xaAirVOpArg1(nth(1, as)), lenM, defM))) {
				return xaAirR1UaInstsOkP(blocks, nb, b, insts, alWrap((i + 1)), n, tm, dn, lenM, defM)
			} else if ((i == 0) &&
				(n == 2) &&
				(!(tm == nil)) &&
				alEqual(alStr(xaAirTermOp(tm)), "br") &&
				alEqual(op, "l.add") &&
				pairp(ds) &&
				(alTail(ds) == nil) &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, as)), dn) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
				alHas(lenM, xaAirVOpArg1(nth(1, as))) &&
				alTruthy(func() any {
					ad := xaAirVDstName(alHead(ds))
					ln := xaAirVOpArg1(nth(1, as))
					nx := alVecRef(insts, 1)
					nds := xaAirInstDsts(nx)
					nas := xaAirInstArgs(nx)
					tas := xaAirTermArgs(tm)
					return alAnd(
						alEqual(alStr(xaAirInstOp(nx)), "l.ult"),
						func() any {
							return alAnd(
								pairp(nds),
								func() any {
									return alAnd(
										(alTail(nds) == nil),
										func() any {
											return alAnd(
												(xaListLen(nas) == 2),
												func() any {
													return alAnd(
														alEq(xaAirVOpTag(nth(0, nas)), alSym("var")),
														func() any {
															return alAnd(
																alEqual(xaAirVOpArg1(nth(0, nas)), ad),
																func() any {
																	return alAnd(
																		alEq(xaAirVOpTag(nth(1, nas)), alSym("var")),
																		func() any {
																			return alAnd(
																				alEqual(xaAirVOpArg1(nth(1, nas)), ln),
																				func() any {
																					return alAnd(
																						(xaListLen(tas) == 3),
																						func() any {
																							return alAnd(
																								alEq(xaAirVOpTag(nth(0, tas)), alSym("var")),
																								func() any {
																									return alAnd(
																										alEqual(xaAirVOpArg1(nth(0, tas)), xaAirVDstName(alHead(nds))),
																										func() any {
																											return alAnd(
																												(!(alTruthy(xaAirSbbOpsUsesAnyP([]any{nth(2, tas)}, alPut(map[any]any{}, ad, true))))),
																												func() any {
																													return xaAirSbbNoEscapeP(blocks, 0, nb, alPut(map[any]any{}, b, true), alPut(map[any]any{}, ad, true))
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
								},
							)
						},
					)
				}())) {
				return xaAirR1UaInstsOkP(blocks, nb, b, insts, alWrap((i + 1)), n, tm, dn, lenM, defM)
			} else {
				return nil
			}
		}
	}
}

// Mark all blocks strictly dominated by a single-pred true-arm of `(br (l.ult dn lim56) T F)`.
// local
func xaAirR1UaSafeBlks(blocks []any, b int64, nb int64, tb int64, idom any, sm any) any {
	if (b >= nb) {
		return sm
	} else {
		return xaAirR1UaSafeBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			tb,
			idom,
			func() any { if alTruthy(xaAirR1DomP(tb, b, idom, nb)) { return alPut(sm, b, true) }; return sm }(),
		)
	}
}

// local
func xaAirR1UaAllOkP(blocks []any, b int64, nb int64, dn any, safeM any, lenM any, defM any) any {
	if (b >= nb) {
		return true
	} else if (!(alTruthy(xaAirR1UaBlkOkP(blocks, nb, alVecRef(blocks, b), b, dn, safeM, lenM, defM)))) {
		return nil
	} else {
		return xaAirR1UaAllOkP(blocks, alWrap((b + 1)), nb, dn, safeM, lenM, defM)
	}
}

// Scan `b` for `dn = (l.sar (l.add (l.shl x 3) (i 8*K)) 3)` with `sw(x)<=61, 1<=K<=16` ending in `(br (l.ult dn lim56) T F)`.
// local
func xaAirR1UaRwBlk(blocks []any, b int64, nb int64, blkidx any, predCnt any, idom any, lenM any, defM any, swM any) any {
	blk := alVecRef(blocks, b)
	insts := xaAirBlkInsts(blk)
	n := alLen(insts)
	tm := xaAirBlkTerm(blk)
	if ((n < 2) || (tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "br")))) {
		return nil
	} else {
		last := alVecRef(insts, alWrap((n - 1)))
		ld := xaAirInstDsts(last)
		la := xaAirInstArgs(last)
		tas := xaAirTermArgs(tm)
		okT := alAnd(
			alEqual(alStr(xaAirInstOp(last)), "l.ult"),
			func() any {
				return alAnd(
					pairp(ld),
					func() any {
						return alAnd(
							(alTail(ld) == nil),
							func() any {
								return alAnd(
									(xaListLen(la) == 2),
									func() any {
										return alAnd(
											alEq(xaAirVOpTag(nth(0, la)), alSym("var")),
											func() any {
												return alAnd(
													alEq(xaAirVOpTag(nth(1, la)), alSym("var")),
													func() any {
														return alAnd(
															xaAirR1Lim56P(xaAirVOpArg1(nth(1, la)), lenM, defM),
															func() any {
																return ((xaListLen(tas) == 3) &&
																	alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
																	alEqual(xaAirVOpArg1(nth(0, tas)), xaAirVDstName(alHead(ld))) &&
																	alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")))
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
		if (!alTruthy(okT)) {
			return nil
		} else {
			dn := xaAirVOpArg1(nth(0, la))
			si := alGet(defM, dn)
			sas := func() any { if ((!(si == nil)) && alEqual(alStr(xaAirInstOp(si)), "l.sar")) { return xaAirInstArgs(si) }; return nil }()
			ai := func() any {
				if ((xaListLen(sas) == 2) &&
					alEq(xaAirVOpTag(nth(0, sas)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, sas)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, sas)), 3)) {
					return alGet(defM, xaAirVOpArg1(nth(0, sas)))
				} else {
					return nil
				}
			}()
			aas := func() any { if ((!(ai == nil)) && alEqual(alStr(xaAirInstOp(ai)), "l.add")) { return xaAirInstArgs(ai) }; return nil }()
			k8 := func() any {
				if ((xaListLen(aas) == 2) &&
					alEq(xaAirVOpTag(nth(0, aas)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, aas)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, aas))))) {
					return xaAirVOpArg1(nth(1, aas))
				} else {
					return -1
				}
			}()
			x := func() any { if ((k8 >= 8) && (k8 <= 128) && ((k8 & 7) == 0)) { return xaAirR1Shl3Var(nth(0, aas), defM, swM) }; return nil }()
			if (x == nil) {
				return nil
			} else {
				tid := alGet(blkidx, xaAirVOpArg1(nth(1, tas)))
				sm := func() any { if ((!(tid == nil)) && alEqual(alGet(predCnt, tid), 1)) { return xaAirR1UaSafeBlks(blocks, 0, nb, tid, idom, map[any]any{}) }; return map[any]any{} }()
				if (!(alTruthy(xaAirR1UaAllOkP(blocks, 0, nb, dn, sm, lenM, defM)))) {
					return nil
				} else {
					nins := xaAirMkInst(
						xaAirInstDsts(si),
						"l.add",
						[]any{[]any{alSym("var"), x}, []any{alSym("imm-i"), alShr(k8, 3)}},
						xaAirInstFacts(si),
						xaAirInstSrc(si),
						xaAirInstAttrs(si),
					)
					ni := xaAirR1UaRepInsts(insts, 0, n, dn, nins, nil, nil)
					if (!alTruthy(alTail(ni))) {
						return nil
					} else {
						return xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), alHead(ni), tm, xaAirBlkAttrs(blk))
					}
				}
			}
		}
	}
}

// local
func xaAirR1UaRepInsts(insts []any, i int64, n int64, dn any, nins any, acc any, hitp any) any {
	if (i >= n) {
		return alCons(xaAirListToVec(reverse(acc)), hitp)
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		hit := (pairp(ds) && (alTail(ds) == nil) && alEqual(xaAirVDstName(alHead(ds)), dn))
		return xaAirR1UaRepInsts(
			insts,
			alWrap((i + 1)),
			n,
			dn,
			nins,
			alCons(func() any { if alTruthy(hit) { return nins }; return ins }(), acc),
			alOr(hitp, func() any { return hit }),
		)
	}
}

// local
func xaAirR1UaScan(blocks []any, b int64, nb int64, blkidx any, predCnt any, idom any, lenM any, defM any, swM any, edits any, chg any) any {
	if (b >= nb) {
		return alCons(edits, chg)
	} else {
		nb1 := xaAirR1UaRwBlk(blocks, b, nb, blkidx, predCnt, idom, lenM, defM, swM)
		if (nb1 == nil) {
			return xaAirR1UaScan(blocks, alWrap((b + 1)), nb, blkidx, predCnt, idom, lenM, defM, swM, edits, chg)
		} else {
			return xaAirR1UaScan(
				blocks,
				alWrap((b + 1)),
				nb,
				blkidx,
				predCnt,
				idom,
				lenM,
				defM,
				swM,
				alPut(edits, b, nb1),
				true,
			)
		}
	}
}

// Public entry R1-F: Exact `l.ult`-guarded `(l.sar (l.add (l.shl x 3) (i 8*K)) 3) -> (l.add x (i K))`.
func xaAirOptR1UltAddFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		blkidx := xaAirFnBlkidx(fn)
		vt := xaAirFnValtbl(fn)
		lenM := xaAirBpObjlenDefBlk(blocks, 0, nb, vt, map[any]any{})
		if ((nb < 2) || (alLen(lenM) == 0)) {
			return fn
		} else {
			pri := xaAirOptBlksPri(blocks, blkidx)
			idom := nth(2, pri)
			defM := xaAirR1DefmBlks(blocks, 0, nb, map[any]any{})
			inM := xaAirR1CollectIn(blocks, 0, nb, blkidx, map[any]any{})
			p1 := xaAirR1PropBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, vt)
			sw1 := xaAirR1PropBparams(blocks, 0, nb, inM, alHead(p1))
			p2 := xaAirR1PropBlks(blocks, 0, nb, sw1, alTail(p1), vt)
			sw2 := xaAirR1PropBparams(blocks, 0, nb, inM, alHead(p2))
			predCnt := xaAirOptLDpPredCounts(blocks, 0, nb, blkidx, map[any]any{})
			r := xaAirR1UaScan(blocks, 0, nb, blkidx, predCnt, idom, lenM, defM, sw2, map[any]any{}, nil)
			if (!alTruthy(alTail(r))) {
				return fn
			} else {
				return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, xaAirOptHMergeBlks(blocks, 0, nb, alHead(r), nil)))
			}
		}
	}
}

// Public entry R1-E: Sink pure non-val-arg instructions to lowest-common-dominator across non-loop branches (2 rounds).
func xaAirOptR1SinkBrFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		f1 := xaAirOptR1SinkBrOnce(fn)
		if alEq(f1, fn) {
			return fn
		} else {
			return xaAirOptR1SinkBrOnce(f1)
		}
	}
}

// === R1-G: Multi-use untagged-mirror rewrite (`xa-air-opt-r1-untag-use-fn`, rewrites dominated `l.and/xor v 8*M` to `s=sar v 3`) ===
// local
func xaAirR1UtOkInsts(insts []any, i int64, n int64, v any, s any, b int64, db int64, idom any, nb int64) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		as := xaAirInstArgs(ins)
		if (!(alTruthy(xaAirSbbOpsUsesAnyP(as, alPut(map[any]any{}, v, true))))) {
			return xaAirR1UtOkInsts(insts, alWrap((i + 1)), n, v, s, b, db, idom, nb)
		} else {
			ds := xaAirInstDsts(ins)
			op := alStr(xaAirInstOp(ins))
			if (pairp(ds) && (alTail(ds) == nil) && alEqual(xaAirVDstName(alHead(ds)), s)) {
				return xaAirR1UtOkInsts(insts, alWrap((i + 1)), n, v, s, b, db, idom, nb)
			} else if (alEqual(op, "l.sar") &&
				pairp(ds) &&
				(alTail(ds) == nil) &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, as)), v) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, as)), 3) &&
				(!(b == db)) &&
				alTruthy(xaAirR1DomP(db, b, idom, nb))) {
				return xaAirR1UtOkInsts(insts, alWrap((i + 1)), n, v, s, b, db, idom, nb)
			} else if ((alEqual(op, "l.and") || alEqual(op, "l.xor")) &&
				pairp(ds) &&
				(alTail(ds) == nil) &&
				(xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, as)), v) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
				((xaAirVOpArg1(nth(1, as)) & 7) == 0) &&
				(!(b == db)) &&
				alTruthy(xaAirR1DomP(db, b, idom, nb))) {
				return xaAirR1UtOkInsts(insts, alWrap((i + 1)), n, v, s, b, db, idom, nb)
			} else {
				return nil
			}
		}
	}
}

// local
func xaAirR1UtAllOkP(blocks []any, b int64, nb int64, v any, s any, db int64, idom any) any {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		if (((!(tm == nil)) &&
				alTruthy(xaAirSbbOpsUsesAnyP(xaAirTermArgs(tm), alPut(map[any]any{}, v, true)))) ||
			(!(alTruthy(xaAirR1UtOkInsts(insts, 0, alLen(insts), v, s, b, db, idom, nb))))) {
			return nil
		} else {
			return xaAirR1UtAllOkP(blocks, alWrap((b + 1)), nb, v, s, db, idom)
		}
	}
}

// Find first multi-use `(v, s, db)` where `v` is `l.add`/`l.sub` with `m8(v)`, `sw(v) <= 62`, `s = (l.sar v 3)` in `db`.
// local
func xaAirR1UtFindInsts(insts []any, i int64, n int64, b int64, blocks any, nb int64, defM any, swM any, m8M any, ucnt any, idom any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		if (!(alEqual(alStr(xaAirInstOp(ins)), "l.sar") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3))) {
			return xaAirR1UtFindInsts(insts, alWrap((i + 1)), n, b, blocks, nb, defM, swM, m8M, ucnt, idom)
		} else {
			v := xaAirVOpArg1(nth(0, as))
			s := xaAirVDstName(alHead(ds))
			vi := alGet(defM, v)
			vop := func() any { if (vi == nil) { return "" }; return alStr(xaAirInstOp(vi)) }()
			sw := alGet(swM, v)
			if ((alEqual(vop, "l.add") || alEqual(vop, "l.sub")) &&
				alHas(m8M, v) &&
				(!(sw == nil)) &&
				(sw <= 62) &&
				alEqual(alGet(ucnt, v), 2) &&
				alTruthy(xaAirR1UtAllOkP(blocks, 0, nb, v, s, b, idom))) {
				return []any{v, s, b}
			} else {
				return xaAirR1UtFindInsts(insts, alWrap((i + 1)), n, b, blocks, nb, defM, swM, m8M, ucnt, idom)
			}
		}
	}
}

// local
func xaAirR1UtFindBlks(blocks []any, b int64, nb int64, defM any, swM any, m8M any, ucnt any, idom any) any {
	if (b >= nb) {
		return nil
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		hit := xaAirR1UtFindInsts(insts, 0, alLen(insts), b, blocks, nb, defM, swM, m8M, ucnt, idom)
		if (!(hit == nil)) {
			return hit
		} else {
			return xaAirR1UtFindBlks(blocks, alWrap((b + 1)), nb, defM, swM, m8M, ucnt, idom)
		}
	}
}

// local
func xaAirR1UtRwInsts(insts []any, i int64, n int64, b int64, db int64, v any, s any, vt any, taken any, subM any, acc any) any {
	if (i >= n) {
		return []any{xaAirListToVec(reverse(acc)), taken, subM}
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		op := alStr(xaAirInstOp(ins))
		if ((!(b == db)) &&
			alEqual(op, "l.sar") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), v) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3)) {
			return xaAirR1UtRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				b,
				db,
				v,
				s,
				vt,
				taken,
				alPut(subM, xaAirVDstName(alHead(ds)), []any{alSym("var"), s}),
				acc,
			)
		} else if ((!(b == db)) &&
			(alEqual(op, "l.and") || alEqual(op, "l.xor")) &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, as)), v) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as)))) &&
			((xaAirVOpArg1(nth(1, as)) & 7) == 0)) {
			tn := xaAirOptLoopFreshBlk(alCat("_r1ut_", alStr(b), "_"), "", i, vt, taken)
			i0 := xaAirMkInst(
				[]any{[]any{tn, "i64"}},
				op,
				[]any{[]any{alSym("var"), s}, []any{alSym("imm-i"), alShr(xaAirVOpArg1(nth(1, as)), 3)}},
				nil,
				nil,
				nil,
			)
			i1 := xaAirMkInst(
				ds,
				"l.shl",
				[]any{[]any{alSym("var"), tn}, []any{alSym("imm-i"), 3}},
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaAirR1UtRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				b,
				db,
				v,
				s,
				vt,
				alPut(taken, tn, true),
				subM,
				alCons(i1, alCons(i0, acc)),
			)
		} else {
			return xaAirR1UtRwInsts(insts, alWrap((i + 1)), n, b, db, v, s, vt, taken, subM, alCons(ins, acc))
		}
	}
}

// local
func xaAirR1UtRwBlks(blocks []any, b int64, nb int64, db int64, v any, s any, vt any, taken any, subM any, acc any) any {
	if (b >= nb) {
		return alCons(xaAirListToVec(reverse(acc)), subM)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		r := xaAirR1UtRwInsts(insts, 0, alLen(insts), b, db, v, s, vt, taken, subM, nil)
		nblk := xaAirMkBlk(
			b,
			xaAirBlkName(blk),
			xaAirBlkParams(blk),
			nth(0, r),
			xaAirBlkTerm(blk),
			xaAirBlkAttrs(blk),
		)
		return xaAirR1UtRwBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			db,
			v,
			s,
			vt,
			nth(1, r),
			nth(2, r),
			alCons(nblk, acc),
		)
	}
}

// local
func xaAirR1UtLoop(fn any, rounds int64) any {
	if (rounds <= 0) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		blkidx := xaAirFnBlkidx(fn)
		vt := xaAirFnValtbl(fn)
		if (nb < 3) {
			return fn
		} else {
			pri := xaAirOptBlksPri(blocks, blkidx)
			idom := nth(2, pri)
			sc := xaAirR1ScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{})
			inM := xaAirR1CollectIn(blocks, 0, nb, blkidx, map[any]any{})
			p1 := xaAirR1PropBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, vt)
			sw1 := xaAirR1PropBparams(blocks, 0, nb, inM, alHead(p1))
			p2 := xaAirR1PropBlks(blocks, 0, nb, sw1, alTail(p1), vt)
			sw2 := xaAirR1PropBparams(blocks, 0, nb, inM, alHead(p2))
			ur := xaAirR1UcntBlks(blocks, 0, nb, map[any]any{}, map[any]any{})
			hit := xaAirR1UtFindBlks(blocks, 0, nb, nth(0, sc), sw2, alTail(p2), alHead(ur), idom)
			if (hit == nil) {
				return fn
			} else {
				r := xaAirR1UtRwBlks(
					blocks,
					0,
					nb,
					nth(2, hit),
					nth(0, hit),
					nth(1, hit),
					vt,
					map[any]any{},
					map[any]any{},
					nil,
				)
				blks1 := alHead(r)
				sm := alTail(r)
				blks2 := func() any { if (alLen(sm) == 0) { return blks1 }; return xaAirOptApplySubstBlks(blks1, 0, nb, sm, nil) }()
				return xaAirR1UtLoop(xaAirOptRebuildFn(fn, blks2), alWrap((rounds - 1)))
			}
		}
	}
}

// Public entry R1-G: Rewrite dominated `l.and`/`l.xor` uses of a multiple-of-8 `v` to use `s = (l.sar v 3)`.
func xaAirOptR1UntagUseFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR1UtLoop(fn, 4)
	}
}

// === R1-H: Speculative 2-load window fusion (`xa-air-opt-r1-load2-win-fn`, fuses B1->B2->B3 checks into `x <u max(len-K, 0)`) ===
// Match `(ld = l.loadx ty m p S D; ex = l.sext/l.zext i64 ld)` at indices `off, off+1` of `insts`.
// local
func xaAirR1L2MatchLd2At(insts []any, off int64, pnm any) any {
	if (alLen(insts) < alWrap((off + 2))) {
		return nil
	} else {
		i0 := alVecRef(insts, off)
		i1 := alVecRef(insts, alWrap((off + 1)))
		d0 := xaAirInstDsts(i0)
		d1 := xaAirInstDsts(i1)
		a0 := xaAirInstArgs(i0)
		a1 := xaAirInstArgs(i1)
		op1 := alStr(xaAirInstOp(i1))
		if (alEqual(alStr(xaAirInstOp(i0)), "l.loadx") &&
			pairp(d0) &&
			(alTail(d0) == nil) &&
			(xaListLen(a0) == 5) &&
			alEq(xaAirVOpTag(nth(1, a0)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, a0)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(2, a0)), pnm) &&
			alEq(xaAirVOpTag(nth(3, a0)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(3, a0)))) &&
			alEq(xaAirVOpTag(nth(4, a0)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(4, a0)))) &&
			(alEqual(op1, "l.sext") || alEqual(op1, "l.zext")) &&
			pairp(d1) &&
			(alTail(d1) == nil) &&
			(xaListLen(a1) == 2) &&
			alEqual(alStr(xaAirVDstType(alHead(d1))), "i64") &&
			alEq(xaAirVOpTag(nth(1, a1)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, a1)), xaAirVDstName(alHead(d0)))) {
			return []any{
				nth(0, a0),
				xaAirVOpArg1(nth(1, a0)),
				xaAirVOpArg1(nth(3, a0)),
				xaAirVOpArg1(nth(4, a0)),
				xaAirVDstName(alHead(d0)),
				xaAirVDstType(alHead(d0)),
				op1,
				nth(0, a1),
				xaAirVDstName(alHead(d1)),
				off,
			}
		} else {
			return nil
		}
	}
}

// local
func xaAirR1L2MatchLd2(insts []any, pnm any) any {
	return xaAirR1L2MatchLd2At(insts, 0, pnm)
}

// Match `loadx; ext` in `B3` at index `0` or after 1 pure non-`pnm` prefix inst (e.g., sunk `l.shl` at index 0).
// local
func xaAirR1L2MatchB3(insts []any, pnm any) any {
	m0 := xaAirR1L2MatchLd2At(insts, 0, pnm)
	if (!(m0 == nil)) {
		return m0
	} else if ((alLen(insts) >= 3) &&
		alTruthy(xaAirR1PureSinkOpP(alStr(xaAirInstOp(alVecRef(insts, 0))))) &&
		(!(alTruthy(xaAirSbbOpsUsesAnyP(xaAirInstArgs(alVecRef(insts, 0)), alPut(map[any]any{}, pnm, true)))))) {
		return xaAirR1L2MatchLd2At(insts, 1, pnm)
	} else {
		return nil
	}
}

// Match `B2`: 1 param `(p1 i64)`, 4 insts (`loadx; ext; x2=add x K; c2=ult x2 ln`), `br c2 (B3 x2) F2`.
// local
func xaAirR1L2MatchB2(blk any, x any, ln any) any {
	ps := xaAirBlkParams(blk)
	insts := xaAirBlkInsts(blk)
	tm := xaAirBlkTerm(blk)
	if ((!(xaListLen(ps) == 1)) ||
		(!(alEqual(alStr(xaAirVDstType(alHead(ps))), "i64"))) ||
		(!(alLen(insts) == 4)) ||
		(tm == nil) ||
		(!(alEqual(alStr(xaAirTermOp(tm)), "br")))) {
		return nil
	} else {
		p1 := xaAirVDstName(alHead(ps))
		ml := xaAirR1L2MatchLd2(insts, p1)
		i2 := alVecRef(insts, 2)
		i3 := alVecRef(insts, 3)
		d2 := xaAirInstDsts(i2)
		d3 := xaAirInstDsts(i3)
		a2 := xaAirInstArgs(i2)
		a3 := xaAirInstArgs(i3)
		tas := xaAirTermArgs(tm)
		if ((!(ml == nil)) &&
			alEqual(alStr(xaAirInstOp(i2)), "l.add") &&
			pairp(d2) &&
			(alTail(d2) == nil) &&
			(xaListLen(a2) == 2) &&
			alEq(xaAirVOpTag(nth(0, a2)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, a2)), x) &&
			alEq(xaAirVOpTag(nth(1, a2)), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, a2)))) &&
			(xaAirVOpArg1(nth(1, a2)) >= 1) &&
			(xaAirVOpArg1(nth(1, a2)) <= 8) &&
			alEqual(alStr(xaAirInstOp(i3)), "l.ult") &&
			pairp(d3) &&
			(alTail(d3) == nil) &&
			(xaListLen(a3) == 2) &&
			alEq(xaAirVOpTag(nth(0, a3)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, a3)), xaAirVDstName(alHead(d2))) &&
			alEq(xaAirVOpTag(nth(1, a3)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, a3)), ln) &&
			(xaListLen(tas) == 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, tas)), xaAirVDstName(alHead(d3))) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			(xaListLen(xaAirVOpArg2(nth(1, tas))) == 1) &&
			alEq(xaAirVOpTag(alHead(xaAirVOpArg2(nth(1, tas)))), alSym("var")) &&
			alEqual(xaAirVOpArg1(alHead(xaAirVOpArg2(nth(1, tas)))), xaAirVDstName(alHead(d2))) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref"))) {
			return []any{
				p1,
				ml,
				xaAirVOpArg1(nth(1, a2)),
				xaAirVDstName(alHead(d2)),
				xaAirVDstName(alHead(d3)),
				xaAirVOpArg1(nth(1, tas)),
				nth(2, tas),
			}
		} else {
			return nil
		}
	}
}

// Slice vector `v` from index `i` to `n`.
// local
func xaAirR1VecSlice(v []any, i int64, n int64, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirR1VecSlice(v, alWrap((i + 1)), n, alCons(alVecRef(v, i), acc))
	}
}

// Map every SSA var (block params + inst dsts) to its defining block id.
// local
func xaAirR1VdbPs(ps any, b int64, m any) any {
	if (ps == nil) {
		return m
	} else {
		return xaAirR1VdbPs(alTail(ps), b, alPut(m, xaAirVDstName(alHead(ps)), b))
	}
}

// local
func xaAirR1VdbInsts(insts []any, i int64, n int64, b int64, m any) any {
	if (i >= n) {
		return m
	} else {
		ds := xaAirInstDsts(alVecRef(insts, i))
		return xaAirR1VdbInsts(
			insts,
			alWrap((i + 1)),
			n,
			b,
			func() any { if (pairp(ds) && (alTail(ds) == nil)) { return alPut(m, xaAirVDstName(alHead(ds)), b) }; return m }(),
		)
	}
}

// local
func xaAirR1VdbBlks(blocks []any, b int64, nb int64, m any) any {
	if (b >= nb) {
		return m
	} else {
		blk := alVecRef(blocks, b)
		m1 := xaAirR1VdbPs(xaAirBlkParams(blk), b, m)
		insts := xaAirBlkInsts(blk)
		return xaAirR1VdbBlks(blocks, alWrap((b + 1)), nb, xaAirR1VdbInsts(insts, 0, alLen(insts), b, m1))
	}
}

// True when no predecessor in `ps` lies inside `dom-m` (rejects backedges from `b3`'s dominated subtree into `b2`/`b3`).
// local
func xaAirR1L2NoBackP(ps any, domM any) any {
	if (ps == nil) {
		return true
	} else if alHas(domM, alHead(ps)) {
		return nil
	} else {
		return xaAirR1L2NoBackP(alTail(ps), domM)
	}
}

// True when block `blk` is neither a loop header, exception handler, nor abnormal instruction-edge target.
// local
func xaAirR1L2PlainBlkP(blk any, instTgts any) any {
	return ((!(blk == nil)) &&
		(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "loop-header")))) &&
		(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
		(!(alHas(instTgts, alStr(xaAirBlkName(blk))))))
}

// Find one `B1 -> B2 -> B3` 2-load window candidate (dominance, non-loop/non-reentered B2/B3, and B3-dominated ex1/ex2 uses).
// local
func xaAirR1L2Find(blocks []any, b int64, nb int64, blkidx any, idom any, predsM any, instTgts any, lenM any, vdb any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		n := alLen(insts)
		tm := xaAirBlkTerm(blk)
		if ((n < 1) ||
			(tm == nil) ||
			(!(alEqual(alStr(xaAirTermOp(tm)), "br"))) ||
			alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold"))) {
			return xaAirR1L2Find(blocks, alWrap((b + 1)), nb, blkidx, idom, predsM, instTgts, lenM, vdb)
		} else {
			last := alVecRef(insts, alWrap((n - 1)))
			ld := xaAirInstDsts(last)
			la := xaAirInstArgs(last)
			tas := xaAirTermArgs(tm)
			ok1 := (alEqual(alStr(xaAirInstOp(last)), "l.ult") &&
				pairp(ld) &&
				(alTail(ld) == nil) &&
				(xaListLen(la) == 2) &&
				alEq(xaAirVOpTag(nth(0, la)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, la)), alSym("var")) &&
				alHas(lenM, xaAirVOpArg1(nth(1, la))) &&
				(xaListLen(tas) == 3) &&
				alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, tas)), xaAirVDstName(alHead(ld))) &&
				alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
				(xaListLen(xaAirVOpArg2(nth(1, tas))) == 1) &&
				alEq(xaAirVOpTag(alHead(xaAirVOpArg2(nth(1, tas)))), alSym("var")) &&
				alEqual(xaAirVOpArg1(alHead(xaAirVOpArg2(nth(1, tas)))), xaAirVOpArg1(nth(0, la))) &&
				alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")))
			x := func() any { if alTruthy(ok1) { return xaAirVOpArg1(nth(0, la)) }; return nil }()
			ln := func() any { if alTruthy(ok1) { return xaAirVOpArg1(nth(1, la)) }; return nil }()
			b2id := func() any { if alTruthy(ok1) { return alGet(blkidx, xaAirVOpArg1(nth(1, tas))) }; return nil }()
			b2 := func() any { if ((!(b2id == nil)) && (!(b2id == b)) && alTruthy(xaAirR1DomP(b, b2id, idom, nb))) { return alVecRef(blocks, b2id) }; return nil }()
			m2 := func() any { if alTruthy(xaAirR1L2PlainBlkP(b2, instTgts)) { return xaAirR1L2MatchB2(b2, x, ln) }; return nil }()
			b3id := func() any { if (m2 == nil) { return nil }; return alGet(blkidx, nth(5, m2)) }()
			b3 := func() any {
				if ((!(b3id == nil)) &&
					(!(b3id == b)) &&
					(!(b3id == b2id)) &&
					alTruthy(xaAirR1DomP(b2id, b3id, idom, nb))) {
					return alVecRef(blocks, b3id)
				} else {
					return nil
				}
			}()
			b3ps := func() any { if alTruthy(xaAirR1L2PlainBlkP(b3, instTgts)) { return xaAirBlkParams(b3) }; return nil }()
			m3 := func() any {
				if ((xaListLen(b3ps) == 1) &&
					alEqual(alStr(xaAirVDstType(alHead(b3ps))), "i64") &&
					(alLen(xaAirBlkInsts(b3)) >= 2)) {
					return xaAirR1L2MatchB3(xaAirBlkInsts(b3), xaAirVDstName(alHead(b3ps)))
				} else {
					return nil
				}
			}()
			if (m3 == nil) {
				return xaAirR1L2Find(blocks, alWrap((b + 1)), nb, blkidx, idom, predsM, instTgts, lenM, vdb)
			} else {
				ml1 := nth(1, m2)
				k := nth(2, m2)
				s1 := nth(2, ml1)
				d1 := nth(3, ml1)
				d2 := alWrap((d1 + alWrap((s1 * k))))
				p2nm := xaAirVDstName(alHead(b3ps))
				o3 := nth(9, m3)
				f2id := alGet(blkidx, xaAirVOpArg1(nth(6, m2)))
				ex1 := nth(8, ml1)
				ex2 := nth(8, m3)
				mdb := alGet(vdb, nth(1, ml1))
				b3dom := xaAirR1DomSet(blocks, 0, nb, b3id, idom, map[any]any{})
				b3tail := xaAirR1VecSlice(xaAirBlkInsts(b3), alWrap((o3 + 2)), alLen(xaAirBlkInsts(b3)), nil)
				b2f2 := func() any { if (f2id == nil) { return alPut(map[any]any{}, b2id, true) }; return alPut(alPut(map[any]any{}, b2id, true), f2id, true) }()
				noEsc := alAnd(
					alEqual(nth(1, ml1), nth(1, m3)),
					func() any {
						return alAnd(
							(s1 == nth(2, m3)),
							func() any {
								return alAnd(
									(d1 == nth(3, m3)),
									func() any {
										return alAnd(
											(!(mdb == nil)),
											func() any {
												return alAnd(
													xaAirR1DomP(mdb, b, idom, nb),
													func() any {
														return alAnd(
															xaAirR1L2NoBackP(alGet(predsM, b2id), b3dom),
															func() any {
																return alAnd(
																	xaAirR1L2NoBackP(alGet(predsM, b3id), b3dom),
																	func() any {
																		return alAnd(
																			((s1 == 1) || (s1 == 2) || (s1 == 4) || (s1 == 8)),
																			func() any {
																				return alAnd(
																					(d1 >= 0),
																					func() any {
																						return alAnd(
																							(d2 <= 255),
																							func() any {
																								return alAnd(
																									(!(alTruthy(xaAirSbbBrefUsesAnyP(
																										xaAirVOpArg2(nth(2, tas)),
																										alPut(map[any]any{}, xaAirVDstName(alHead(ld)), true),
																									)))),
																									func() any {
																										return alAnd(
																											(!(alTruthy(xaAirSbbBrefUsesAnyP(xaAirVOpArg2(nth(6, m2)), alPut(map[any]any{}, ex1, true))))),
																											func() any {
																												return alAnd(
																													xaAirSbbNoEscapeP(
																														blocks,
																														0,
																														nb,
																														alPut(map[any]any{}, b, true),
																														alPut(map[any]any{}, xaAirVDstName(alHead(ld)), true),
																													),
																													func() any {
																														return alAnd(
																															xaAirSbbNoEscapeP(
																																blocks,
																																0,
																																nb,
																																alPut(map[any]any{}, b2id, true),
																																alPut(alPut(alPut(map[any]any{}, nth(0, m2), true), nth(4, ml1), true), nth(4, m2), true),
																															),
																															func() any {
																																return alAnd(
																																	xaAirSbbNoEscapeP(blocks, 0, nb, b2f2, alPut(map[any]any{}, nth(3, m2), true)),
																																	func() any {
																																		return alAnd(
																																			xaAirSbbNoEscapeP(
																																				blocks,
																																				0,
																																				nb,
																																				alPut(map[any]any{}, b3id, true),
																																				alPut(alPut(map[any]any{}, p2nm, true), nth(4, m3), true),
																																			),
																																			func() any {
																																				return alAnd(
																																					xaAirSbbNoEscapeP(blocks, 0, nb, b3dom, alPut(alPut(map[any]any{}, ex1, true), ex2, true)),
																																					func() any {
																																						return ((!(alTruthy(xaAirSbbInstsUsesAnyP(
																																								b3tail,
																																								0,
																																								alLen(b3tail),
																																								alPut(alPut(map[any]any{}, p2nm, true), nth(4, m3), true),
																																							)))) &&
																																							((xaAirBlkTerm(b3) == nil) ||
																																								(!(alTruthy(xaAirSbbOpsUsesAnyP(
																																									xaAirTermArgs(xaAirBlkTerm(b3)),
																																									alPut(alPut(map[any]any{}, p2nm, true), nth(4, m3), true),
																																								))))))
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
				if alTruthy(noEsc) {
					return []any{b, b2id, b3id, x, ln, m2, m3, b3dom}
				} else {
					return xaAirR1L2Find(blocks, alWrap((b + 1)), nb, blkidx, idom, predsM, instTgts, lenM, vdb)
				}
			}
		}
	}
}

// Apply one 2-load window fusion `(b1 b2 b3 x ln m2 m3)`.
// local
func xaAirR1L2Apply(fn any, blocks []any, nb int64, blkidx any, vt any, lenM any, hit any) any {
	b1id := nth(0, hit)
	b2id := nth(1, hit)
	b3id := nth(2, hit)
	x := nth(3, hit)
	ln := nth(4, hit)
	m2 := nth(5, hit)
	m3 := nth(6, hit)
	ml1 := nth(1, m2)
	k := nth(2, m2)
	s1 := nth(2, ml1)
	d1 := nth(3, ml1)
	d2 := alWrap((d1 + alWrap((s1 * k))))
	mvar := nth(1, ml1)
	ex1 := nth(8, ml1)
	ex2 := nth(8, m3)
	b1 := alVecRef(blocks, b1id)
	b3 := alVecRef(blocks, b3id)
	i1 := xaAirBlkInsts(b1)
	n1 := alLen(i1)
	tm1 := xaAirBlkTerm(b1)
	tas1 := xaAirTermArgs(tm1)
	i3 := xaAirBlkInsts(b3)
	n3 := alLen(i3)
	geNm := xaAirOptLoopFreshBlk(alCat("_r12g_", ln, "_"), "", k, vt, map[any]any{})
	dmNm := xaAirOptLoopFreshBlk(alCat("_r12d_", ln, "_"), "", k, vt, alPut(map[any]any{}, geNm, true))
	lmNm := xaAirOptLoopFreshBlk(
		alCat("_r12l_", ln, "_"),
		"",
		k,
		vt,
		alPut(alPut(map[any]any{}, geNm, true), dmNm, true),
	)
	tk0 := alPut(alPut(alPut(map[any]any{}, geNm, true), dmNm, true), lmNm, true)
	cfNm := xaAirOptLoopFreshBlk(alCat("_r12f_", alStr(b1id), "_"), "", k, vt, tk0)
	csNm := xaAirOptLoopFreshBlk(alCat("_r12s_", alStr(b1id), "_"), "", k, vt, alPut(tk0, cfNm, true))
	fld1 := xaAirOptLoopFreshBlk(
		alCat("_r12a_", alStr(b1id), "_"),
		"",
		k,
		vt,
		alPut(alPut(tk0, cfNm, true), csNm, true),
	)
	fex1 := xaAirOptLoopFreshBlk(
		alCat("_r12b_", alStr(b1id), "_"),
		"",
		k,
		vt,
		alPut(alPut(alPut(tk0, cfNm, true), csNm, true), fld1, true),
	)
	fld2 := xaAirOptLoopFreshBlk(
		alCat("_r12c_", alStr(b1id), "_"),
		"",
		k,
		vt,
		alPut(alPut(alPut(alPut(tk0, cfNm, true), csNm, true), fld1, true), fex1, true),
	)
	fex2 := xaAirOptLoopFreshBlk(
		alCat("_r12e_", alStr(b1id), "_"),
		"",
		k,
		vt,
		alPut(alPut(alPut(alPut(alPut(tk0, cfNm, true), csNm, true), fld1, true), fex1, true), fld2, true),
	)
	p1j := xaAirOptLoopFreshBlk(
		alCat("_r12p1_", alStr(b3id), "_"),
		"",
		k,
		vt,
		alPut(alPut(alPut(alPut(alPut(alPut(tk0, cfNm, true), csNm, true), fld1, true), fex1, true), fld2, true), fex2, true),
	)
	p2j := xaAirOptLoopFreshBlk(
		alCat("_r12p2_", alStr(b3id), "_"),
		"",
		k,
		vt,
		alPut(alPut(alPut(alPut(alPut(alPut(alPut(tk0, cfNm, true), csNm, true), fld1, true), fex1, true), fld2, true), fex2, true), p1j, true),
	)
	bfNm := xaAirOptLoopFreshBlk(alCat("r12_f_", alStr(b1id), "_"), "", k, blkidx, map[any]any{})
	bsNm := xaAirOptLoopFreshBlk(
		alCat("r12_s_", alStr(b1id), "_"),
		"",
		k,
		blkidx,
		alPut(map[any]any{}, bfNm, true),
	)
	bjNm := xaAirOptLoopFreshBlk(
		alCat("r12_j_", alStr(b3id), "_"),
		"",
		k,
		blkidx,
		alPut(alPut(map[any]any{}, bfNm, true), bsNm, true),
	)
	hoist := []any{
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
	nlast := xaAirMkInst(
		[]any{[]any{cfNm, "b1"}},
		"l.ult",
		[]any{[]any{alSym("var"), x}, []any{alSym("var"), lmNm}},
		nil,
		nil,
		nil,
	)
	hoistLocal := (nb > 80)
	nb1I0 := reverse(alCons(nlast, func() any { if alTruthy(hoistLocal) { return xaRevPrepend(hoist, xaAirOptGvnPrefix(i1, 0, alWrap((n1 - 1)), nil)) }; return xaAirOptGvnPrefix(i1, 0, alWrap((n1 - 1)), nil) }()))
	nb1 := xaAirMkBlk(
		b1id,
		xaAirBlkName(b1),
		xaAirBlkParams(b1),
		xaAirListToVec(nb1I0),
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), cfNm},
				[]any{alSym("blk-ref"), bfNm, nil},
				[]any{alSym("blk-ref"), bsNm, nil},
			},
			xaAirTermSrc(tm1),
			xaAirTermAttrs(tm1),
		),
		xaAirBlkAttrs(b1),
	)
	o3 := nth(9, m3)
	nb3 := xaAirMkBlk(
		b3id,
		xaAirBlkName(b3),
		xaAirBlkParams(b3),
		xaAirListToVec([]any{alVecRef(i3, o3), alVecRef(i3, alWrap((o3 + 1)))}),
		xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), bjNm, []any{[]any{alSym("var"), ex1}, []any{alSym("var"), ex2}}}},
			nil,
			nil,
		),
		[]any{"cold"},
	)
	bf := xaAirMkBlk(
		-1,
		bfNm,
		nil,
		xaAirListToVec(
			[]any{
				xaAirMkInst(
					[]any{[]any{fld1, nth(5, ml1)}},
					"l.loadx",
					[]any{
						nth(0, ml1),
						[]any{alSym("var"), mvar},
						[]any{alSym("var"), x},
						[]any{alSym("imm-i"), s1},
						[]any{alSym("imm-i"), d1},
					},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{fex1, "i64"}},
					nth(6, ml1),
					[]any{nth(7, ml1), []any{alSym("var"), fld1}},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{fld2, nth(5, m3)}},
					"l.loadx",
					[]any{
						nth(0, m3),
						[]any{alSym("var"), mvar},
						[]any{alSym("var"), x},
						[]any{alSym("imm-i"), s1},
						[]any{alSym("imm-i"), d2},
					},
					nil,
					nil,
					nil,
				),
				xaAirMkInst(
					[]any{[]any{fex2, "i64"}},
					nth(6, m3),
					[]any{nth(7, m3), []any{alSym("var"), fld2}},
					nil,
					nil,
					nil,
				),
			},
		),
		xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), bjNm, []any{[]any{alSym("var"), fex1}, []any{alSym("var"), fex2}}}},
			nil,
			nil,
		),
		nil,
	)
	bs := xaAirMkBlk(
		-1,
		bsNm,
		nil,
		xaAirListToVec(
			[]any{
				xaAirMkInst(
					[]any{[]any{csNm, "b1"}},
					"l.ult",
					[]any{[]any{alSym("var"), x}, []any{alSym("var"), ln}},
					nil,
					nil,
					nil,
				),
			},
		),
		xaAirMkTerm(
			"br",
			[]any{[]any{alSym("var"), csNm}, nth(1, tas1), nth(2, tas1)},
			xaAirTermSrc(tm1),
			xaAirTermAttrs(tm1),
		),
		[]any{"cold"},
	)
	sm := alPut(alPut(map[any]any{}, ex1, []any{alSym("var"), p1j}), ex2, []any{alSym("var"), p2j})
	bjI := func() any {
		sl := xaAirR1VecSlice(i3, alWrap((o3 + 2)), n3, nil)
		if (o3 == 0) {
			return sl
		} else {
			return xaAirR1PrependVec([]any{alVecRef(i3, 0)}, sl, 0, alLen(sl), nil)
		}
	}()
	bj := xaAirR1L2SubstBlk(
		xaAirMkBlk(
			-1,
			bjNm,
			[]any{[]any{p1j, "i64"}, []any{p2j, "i64"}},
			bjI,
			xaAirBlkTerm(b3),
			xaAirBlkAttrs(b3),
		),
		sm,
	)
	db := func() any { if alTruthy(hoistLocal) { return -1 }; return alGet(lenM, ln) }()
	blks1 := xaAirR1L2SubstAll(
		blocks,
		0,
		nb,
		b1id,
		b2id,
		b3id,
		nb1,
		nb3,
		db,
		ln,
		hoist,
		sm,
		nth(7, hit),
		nil,
	)
	blks2 := xaAirOptLAppendBlks(blks1, 0, nb, []any{bf, bs, bj}, nil)
	return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, blks2))
}

// local
func xaAirR1L2SubstBlk(blk any, sm any) any {
	insts := xaAirBlkInsts(blk)
	tm := xaAirBlkTerm(blk)
	ni := xaAirR1L2SubInsts(insts, 0, alLen(insts), sm, nil)
	nt := func() any {
		if (tm == nil) {
			return nil
		} else {
			return xaAirMkTerm(
				xaAirTermOp(tm),
				xaAirOptSubstOps(xaAirTermArgs(tm), sm, nil),
				xaAirTermSrc(tm),
				xaAirTermAttrs(tm),
			)
		}
	}()
	return xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), xaAirBlkParams(blk), ni, nt, xaAirBlkAttrs(blk))
}

// local
func xaAirR1L2SubInsts(insts []any, i int64, n int64, sm any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(insts, i)
		return xaAirR1L2SubInsts(
			insts,
			alWrap((i + 1)),
			n,
			sm,
			alCons(xaAirMkInst(
				xaAirInstDsts(ins),
				xaAirInstOp(ins),
				xaAirOptSubstOps(xaAirInstArgs(ins), sm, nil),
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			), acc),
		)
	}
}

// local
func xaAirR1L2SubstAll(blocks []any, b int64, nb int64, b1id int64, b2id int64, b3id int64, nb1 any, nb3 any, db int64, ln any, hoist any, sm any, b3dom any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		b0 := func() any {
			if (b == b1id) {
				return nb1
			} else if (b == b3id) {
				return nb3
			} else if (b == b2id) {
				bk := alVecRef(blocks, b)
				return xaAirMkBlk(
					b,
					xaAirBlkName(bk),
					xaAirBlkParams(bk),
					xaAirBlkInsts(bk),
					xaAirBlkTerm(bk),
					[]any{"cold"},
				)
			} else if alHas(b3dom, b) {
				return xaAirR1L2SubstBlk(alVecRef(blocks, b), sm)
			} else {
				return alVecRef(blocks, b)
			}
		}()
		b1 := func() any {
			if (!(b == db)) {
				return b0
			} else {
				return xaAirMkBlk(
					xaAirBlkId(b0),
					xaAirBlkName(b0),
					xaAirBlkParams(b0),
					xaAirBpApplyIns(xaAirBlkInsts(b0), []any{alCons(ln, hoist)}),
					xaAirBlkTerm(b0),
					xaAirBlkAttrs(b0),
				)
			}
		}()
		return xaAirR1L2SubstAll(
			blocks,
			alWrap((b + 1)),
			nb,
			b1id,
			b2id,
			b3id,
			nb1,
			nb3,
			db,
			ln,
			hoist,
			sm,
			b3dom,
			alCons(b1, acc),
		)
	}
}

// Public entry R1-H: Speculative 2-load window fusion (up to 3 rounds).
// local
func xaAirR1L2Loop(fn any, rounds int64) any {
	if (rounds <= 0) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		blkidx := xaAirFnBlkidx(fn)
		vt := xaAirFnValtbl(fn)
		lenM := xaAirBpObjlenDefBlk(blocks, 0, nb, vt, map[any]any{})
		if ((nb < 4) || (alLen(lenM) == 0)) {
			return fn
		} else {
			pri := xaAirOptBlksPri(blocks, blkidx)
			predsM := nth(0, pri)
			idom := nth(2, pri)
			instTgts := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
			vdb := xaAirR1VdbBlks(blocks, 0, nb, map[any]any{})
			hit := xaAirR1L2Find(blocks, 0, nb, blkidx, idom, predsM, instTgts, lenM, vdb)
			if (hit == nil) {
				return fn
			} else {
				return xaAirR1L2Loop(xaAirR1L2Apply(fn, blocks, nb, blkidx, vt, lenM, hit), alWrap((rounds - 1)))
			}
		}
	}
}

func xaAirOptR1Load2WinFn(fn any) any {
	if (!alTruthy(xaAirOptLoopEnabledP(fn))) {
		return fn
	} else {
		return xaAirR1L2Loop(fn, 3)
	}
}

