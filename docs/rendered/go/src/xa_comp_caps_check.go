// [Alien pure view (go) | 168 fns, 0 structs | 0 effectful]
// effects: pmap=2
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
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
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
func alVecPush[T any](v []T, x T) []T {
	if len(v) >= 33554432 {
		panic("vector size limit exceeded")
	}
	out := make([]T, len(v)+1)
	copy(out, v)
	out[len(v)] = x
	return out
}

// Seeds candidate non-`!dyn` indirect-calling functions whose only dynamic calls target unshadowed parameters
// (a function passing an unchecked `'dyn` value to an effect-typed callback parameter never qualifies).
func xaFncapInitCands(names any, fncaps any, funs any, info any, globs any, stypes any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		fn := alHead(names)
		rec := xaSbGetVal(fn, info)
		if ((rec == nil) || (nth(1, rec) == nil) || alTruthy(xaFncapTargsHasDynP(nth(10, rec)))) {
			return xaFncapInitCands(alTail(names), fncaps, funs, info, globs, stypes, acc)
		} else {
			chit := xaSbGet(fn, fncaps)
			cspec := func() any { if ((chit == nil) || (alTail(chit) == nil)) { return nil }; return alTail(chit) }()
			dcaps := func() any { if (cspec == nil) { return nil }; return alHead(cspec) }()
			hasdyn := xaStrInListP("dyn", dcaps)
			if alTruthy(hasdyn) {
				return xaFncapInitCands(alTail(names), fncaps, funs, info, globs, stypes, acc)
			} else {
				frec := xaSbGetVal(fn, funs)
				if ((frec == nil) || (nth(3, frec) == nil)) {
					return xaFncapInitCands(alTail(names), fncaps, funs, info, globs, stypes, acc)
				} else {
					pnames := xaPureParamNames(nth(2, frec), nil)
					pmap := xaFncapParamIdxMap(pnames, 0, nil)
					pidxs := xaFncapParamIndLoop(
						xaPushExprsWith(nil, nil, nth(3, frec)),
						pmap,
						pnames,
						funs,
						info,
						globs,
						stypes,
						nil,
					)
					if (alEq(pidxs, alSym("bad")) || (pidxs == nil)) {
						return xaFncapInitCands(alTail(names), fncaps, funs, info, globs, stypes, acc)
					} else {
						return xaFncapInitCands(
							alTail(names),
							fncaps,
							funs,
							info,
							globs,
							stypes,
							xaSbPut(fn, alCons(true, pidxs), acc),
						)
					}
				}
			}
		}
	}
}

// Pushes a list of expressions tagged with `(sh . all-lex)` onto the call-site verification stack.
func xaFncapSPush(exprs any, sh any, allLex any, stk any) any {
	if (exprs == nil) {
		return stk
	} else {
		return xaFncapSPush(alTail(exprs), sh, allLex, alCons([]any{alHead(exprs), sh, allLex}, stk))
	}
}

// Pushes `let` RHS expressions onto the call-site verification stack.
func xaFncapSPushLetRhss(bnds any, sh any, allLex any, stk any) any {
	if (bnds == nil) {
		return stk
	} else {
		b := alHead(bnds)
		s1 := func() any { if (pairp(b) && pairp(alTail(b))) { return alCons([]any{nth(1, b), sh, allLex}, stk) }; return stk }()
		return xaFncapSPushLetRhss(alTail(bnds), sh, allLex, s1)
	}
}

// Pushes sequential `let*` RHS expressions onto the call-site verification stack, returning `(final-sh final-lex . stk)`.
func xaFncapSPushLetstar(bnds any, sh any, allLex any, stk any) any {
	if (bnds == nil) {
		return alCons(alCons(sh, allLex), stk)
	} else {
		b := alHead(bnds)
		s1 := func() any { if (pairp(b) && pairp(alTail(b))) { return alCons([]any{nth(1, b), sh, allLex}, stk) }; return stk }()
		bns := xaO2LetBndNames([]any{b}, nil)
		nsh := xaSymSetAddList(bns, sh)
		nlex := xaSymSetAddList(bns, allLex)
		return xaFncapSPushLetstar(alTail(bnds), nsh, nlex, s1)
	}
}

// Pushes `cond` clause expressions onto the call-site verification stack.
func xaFncapSPushCond(cls any, sh any, allLex any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		s1 := func() any { if pairp(cl) { return xaFncapSPush(cl, sh, allLex, stk) }; return stk }()
		return xaFncapSPushCond(alTail(cls), sh, allLex, s1)
	}
}

// Pushes `case` arm bodies onto the call-site verification stack.
func xaFncapSPushCase(cls any, sh any, allLex any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		s1 := func() any { if pairp(cl) { return xaFncapSPush(alTail(cl), sh, allLex, stk) }; return stk }()
		return xaFncapSPushCase(alTail(cls), sh, allLex, s1)
	}
}

// Tests whether one argument passed to a candidate pure HO function is statically pure and indirection-free (a function
// with effect-typed callback parameters never is: the candidate calls it with unchecked arguments).
func xaFncapPureHoArgP(arg any, sh any, allLex any, curFn any, curPmap any, targetFn any, targetIdx any, funs any, info any, globs any, fncaps any, stypes any) any {
	if ((!(curFn == nil)) &&
		alEqual(curFn, targetFn) &&
		symbolp(arg) &&
		(xaSbHasP(alStr(arg), sh) == nil)) {
		ph := xaAvlGet(alStr(arg), curPmap)
		return ((!(ph == nil)) && alEqual(alTail(ph), targetIdx))
	} else if alTruthy(xaFncapIsInlineLamP(arg)) {
		lh := xaParseLambdaHdr(alTail(arg))
		nbnd := xaSymSetAddList(nth(1, lh), allLex)
		lr := xaFncapAnalyzeLamWork(
			[]any{[]any{nbnd, nth(4, lh)}},
			funs,
			0,
			nil,
			nil,
			nil,
			nil,
			nil,
			nil,
			nil,
			0,
			nil,
			nil,
			nil,
			[]any{stypes, func() any { if (curFn == nil) { return "<top-level>" }; return curFn }(), nil},
		)
		return ((nth(1, lr) == nil) &&
			(xaFncapLamEffP(lr, funs, info, globs, fncaps, stypes) == nil) &&
			(xaFncapHasUnknownExtP(nth(3, lr), funs, globs) == nil))
	} else if (symbolp(arg) && (xaSbHasP(alStr(arg), allLex) == nil)) {
		anm := alStr(arg)
		if alTruthy(xaSbHasP(anm, funs)) {
			arec := xaSbGetVal(anm, info)
			return (alEqual(xaFncapFnMask(anm, info, globs), 0) &&
				(xaFncapUnknownExtP(anm, funs, info, globs) == nil) &&
				(xaFncapFnHasdynP(anm, fncaps, info, globs) == nil) &&
				((stypes == nil) || (xaSbGetVal(alCat(" ?fneffdecl:", anm), stypes) == nil)) &&
				(!(arec == nil)) &&
				(nth(1, arec) == nil) &&
				(xaFncapCalleeEffParams(anm, stypes) == nil))
		} else {
			return ((!(xaBuiltinInfo(xaBiName(anm)) == nil)) &&
				(xaExternCP(anm, stypes) == nil) &&
				(xaOpRequiredCap(anm) == nil) &&
				(xaFncapHoKind(anm) == nil))
		}
	} else {
		return nil
	}
}

// Verifies every dynamically-called parameter index of `target-fn` receives a statically pure argument at one call site.
func xaFncapCandArgsOkP(pidxs any, args any, sh any, allLex any, curFn any, curPmap any, targetFn any, funs any, info any, globs any, fncaps any, stypes any) any {
	if (pidxs == nil) {
		return true
	} else if alTruthy(xaFncapPureHoArgP(
		nth(alHead(pidxs), args),
		sh,
		allLex,
		curFn,
		curPmap,
		targetFn,
		alHead(pidxs),
		funs,
		info,
		globs,
		fncaps,
		stypes,
	)) {
		return xaFncapCandArgsOkP(
			alTail(pidxs),
			args,
			sh,
			allLex,
			curFn,
			curPmap,
			targetFn,
			funs,
			info,
			globs,
			fncaps,
			stypes,
		)
	} else {
		return nil
	}
}

// Walks expressions to disqualify any candidate HO function that escapes as a value or receives a non-pure arg.
func xaFncapVerifySitesLoop(stk any, curFn any, curPmap any, funs any, info any, globs any, fncaps any, stypes any, cands any) any {
	if ((stk == nil) || (cands == nil)) {
		return cands
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		expr := nth(0, it)
		sh := nth(1, it)
		allLex := nth(2, it)
		if symbolp(expr) {
			nm := alStr(expr)
			if ((xaSbHasP(nm, allLex) == nil) && (!(xaSbGetVal(nm, cands) == nil))) {
				return xaFncapVerifySitesLoop(
					rem,
					curFn,
					curPmap,
					funs,
					info,
					globs,
					fncaps,
					stypes,
					xaSbPut(nm, nil, cands),
				)
			} else {
				return xaFncapVerifySitesLoop(rem, curFn, curPmap, funs, info, globs, fncaps, stypes, cands)
			}
		} else if (pairp(expr) == nil) {
			return xaFncapVerifySitesLoop(rem, curFn, curPmap, funs, info, globs, fncaps, stypes, cands)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaFncapVerifySitesLoop(
					xaFncapSPush(expr, sh, allLex, rem),
					curFn,
					curPmap,
					funs,
					info,
					globs,
					fncaps,
					stypes,
					cands,
				)
			} else {
				__xar_case_k := hd
				switch __xar_case_k {
				case alSym("quote"):
					return xaFncapVerifySitesLoop(rem, curFn, curPmap, funs, info, globs, fncaps, stypes, cands)
				case alSym("let"):
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return xaFncapVerifySitesLoop(rem, curFn, curPmap, funs, info, globs, fncaps, stypes, cands)
					} else {
						bnds := alHead(args)
						s1 := xaFncapSPushLetRhss(bnds, sh, allLex, rem)
						bns := xaO2LetBndNames(bnds, nil)
						nsh := xaSymSetAddList(bns, sh)
						nlex := xaSymSetAddList(bns, allLex)
						return xaFncapVerifySitesLoop(
							xaFncapSPush(alTail(args), nsh, nlex, s1),
							curFn,
							curPmap,
							funs,
							info,
							globs,
							fncaps,
							stypes,
							cands,
						)
					}
				case alSym("let*"):
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return xaFncapVerifySitesLoop(rem, curFn, curPmap, funs, info, globs, fncaps, stypes, cands)
					} else {
						lr := xaFncapSPushLetstar(alHead(args), sh, allLex, rem)
						nsh := alHead(alHead(lr))
						nlex := alTail(alHead(lr))
						return xaFncapVerifySitesLoop(
							xaFncapSPush(alTail(args), nsh, nlex, alTail(lr)),
							curFn,
							curPmap,
							funs,
							info,
							globs,
							fncaps,
							stypes,
							cands,
						)
					}
				case alSym("mv-let"), alSym("bind"):
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil) || (pairp(alTail(alTail(args))) == nil)) {
						return xaFncapVerifySitesLoop(rem, curFn, curPmap, funs, info, globs, fncaps, stypes, cands)
					} else {
						pns := xaPureParamNames(alHead(args), nil)
						nsh := xaSymSetAddList(pns, sh)
						nlex := xaSymSetAddList(pns, allLex)
						s1 := alCons([]any{nth(1, args), sh, allLex}, xaFncapSPush(alTail(alTail(args)), nsh, nlex, rem))
						return xaFncapVerifySitesLoop(s1, curFn, curPmap, funs, info, globs, fncaps, stypes, cands)
					}
				case alSym("lambda"):
					if (pairp(args) == nil) {
						return xaFncapVerifySitesLoop(rem, curFn, curPmap, funs, info, globs, fncaps, stypes, cands)
					} else {
						lh := xaParseLambdaHdr(args)
						pns := nth(1, lh)
						nsh := xaSymSetAddList(pns, sh)
						nlex := xaSymSetAddList(pns, allLex)
						return xaFncapVerifySitesLoop(
							xaFncapSPush(nth(4, lh), nsh, nlex, rem),
							curFn,
							curPmap,
							funs,
							info,
							globs,
							fncaps,
							stypes,
							cands,
						)
					}
				case alSym("cond"):
					return xaFncapVerifySitesLoop(
						xaFncapSPushCond(args, sh, allLex, rem),
						curFn,
						curPmap,
						funs,
						info,
						globs,
						fncaps,
						stypes,
						cands,
					)
				case alSym("case"):
					if (pairp(args) == nil) {
						return xaFncapVerifySitesLoop(rem, curFn, curPmap, funs, info, globs, fncaps, stypes, cands)
					} else {
						return xaFncapVerifySitesLoop(
							alCons([]any{alHead(args), sh, allLex}, xaFncapSPushCase(alTail(args), sh, allLex, rem)),
							curFn,
							curPmap,
							funs,
							info,
							globs,
							fncaps,
							stypes,
							cands,
						)
					}
				case alSym("if"), alSym("and"), alSym("or"), alSym("progn"), alSym("catch-return"), alSym("return-val"), alSym("values"), alSym("with-arena"):
					return xaFncapVerifySitesLoop(
						xaFncapSPush(args, sh, allLex, rem),
						curFn,
						curPmap,
						funs,
						info,
						globs,
						fncaps,
						stypes,
						cands,
					)
				default:
					hn := alStr(hd)
					if alEqual(hn, "__xa_vec_lit") {
						return xaFncapVerifySitesLoop(rem, curFn, curPmap, funs, info, globs, fncaps, stypes, cands)
					} else if (alEqual(hn, "__xa_setq") || alEqual(hn, "__xa_uniq")) {
						s1 := func() any { if pairp(alTail(args)) { return alCons([]any{nth(1, args), sh, allLex}, rem) }; return rem }()
						return xaFncapVerifySitesLoop(s1, curFn, curPmap, funs, info, globs, fncaps, stypes, cands)
					} else if alEqual(hn, "__xa_while") {
						return xaFncapVerifySitesLoop(
							xaFncapSPush(args, sh, allLex, rem),
							curFn,
							curPmap,
							funs,
							info,
							globs,
							fncaps,
							stypes,
							cands,
						)
					} else if ((xaSbHasP(hn, allLex) == nil) && (!(xaSbGetVal(hn, cands) == nil))) {
						ce := xaSbGetVal(hn, cands)
						frec := xaSbGetVal(hn, funs)
						ok := alAnd(
							(!(frec == nil)),
							func() any {
								return alAnd(
									(xaListLen(args) == nth(1, frec)),
									func() any {
										return xaFncapCandArgsOkP(
											alTail(ce),
											args,
											sh,
											allLex,
											curFn,
											curPmap,
											hn,
											funs,
											info,
											globs,
											fncaps,
											stypes,
										)
									},
								)
							},
						)
						cands1 := func() any { if alTruthy(ok) { return cands }; return xaSbPut(hn, nil, cands) }()
						return xaFncapVerifySitesLoop(
							xaFncapSPush(args, sh, allLex, rem),
							curFn,
							curPmap,
							funs,
							info,
							globs,
							fncaps,
							stypes,
							cands1,
						)
					} else {
						return xaFncapVerifySitesLoop(
							xaFncapSPush(args, sh, allLex, rem),
							curFn,
							curPmap,
							funs,
							info,
							globs,
							fncaps,
							stypes,
							cands,
						)
					}
				}
			}
		}
	}
}

// Runs call-site and escape verification for candidate pure HO functions across all module function bodies.
func xaFncapVerifyAllFns(names any, funs any, info any, globs any, fncaps any, stypes any, cands any) any {
	if ((names == nil) || (cands == nil)) {
		return cands
	} else {
		fn := alHead(names)
		frec := xaSbGetVal(fn, funs)
		if ((frec == nil) || (nth(3, frec) == nil)) {
			return xaFncapVerifyAllFns(alTail(names), funs, info, globs, fncaps, stypes, cands)
		} else {
			pnames := xaPureParamNames(nth(2, frec), nil)
			pmap := xaFncapParamIdxMap(pnames, 0, nil)
			plex := xaSymSetAddList(pnames, nil)
			cands1 := xaFncapVerifySitesLoop(
				xaFncapSPush(nth(3, frec), nil, plex, nil),
				fn,
				pmap,
				funs,
				info,
				globs,
				fncaps,
				stypes,
				cands,
			)
			return xaFncapVerifyAllFns(alTail(names), funs, info, globs, fncaps, stypes, cands1)
		}
	}
}

// Computes verified pure-HO candidates for whole-program `has-ee` builds (functions whose only dynamic calls
// target unshadowed parameters, never escape as values, and receive only statically pure indirection-free args).
func xaFncapSafeIndInfo(names any, funs any, info any, globs any, fncaps any, stypes any, xcmtops any) any {
	__th_1 := nil
	__th_2 := xaFncapInitCands(names, fncaps, funs, info, globs, stypes, __th_1)
	__th_3 := xaFncapVerifyAllFns(names, funs, info, globs, fncaps, stypes, __th_2)
	return xaFncapVerifySitesLoop(
		xaFncapSPush(xcmtops, nil, nil, nil),
		nil,
		nil,
		funs,
		info,
		globs,
		fncaps,
		stypes,
		__th_3,
	)
}

// Pass 2 of capability enforcement: requires `!dyn` on any function making an UNACCOUNTED dynamic closure
// call when `has-ee` is set. A call whose target the effect checker already charges (`'tracked`, a callback
// read out of an effect-parameterized container or struct field) is exempt, and never counts as the
// `PURE_IND_CALL` an escaping effectful closure may not be linked against.
func xaFncapPass2Loop(names any, fncaps any, info any, stypes any, hasEe any, hasPi any, safeInfo any) any {
	if (names == nil) {
		return hasPi
	} else {
		fn := alHead(names)
		rec := xaSbGetVal(fn, info)
		if (rec == nil) {
			return xaFncapPass2Loop(alTail(names), fncaps, info, stypes, hasEe, hasPi, safeInfo)
		} else {
			pi0 := xaFncapCheckPmapInd(fn, nth(6, rec), nth(7, rec), info, stypes, hasEe, hasPi)
			if (nth(1, rec) == nil) {
				return xaFncapPass2Loop(alTail(names), fncaps, info, stypes, hasEe, pi0, safeInfo)
			} else {
				chit := xaSbGet(fn, fncaps)
				cspec := func() any { if ((chit == nil) || (alTail(chit) == nil)) { return nil }; return alTail(chit) }()
				dcaps := func() any { if (cspec == nil) { return nil }; return alHead(cspec) }()
				trkd := alEq(nth(1, rec), alSym("tracked"))
				hasdyn := xaStrInListP("dyn", dcaps)
				if alTruthy(hasEe) {
					if (alTruthy(hasdyn) ||
						alTruthy(trkd) ||
						((!(safeInfo == nil)) && (!(xaSbGetVal(fn, safeInfo) == nil)))) {
						return xaFncapPass2Loop(alTail(names), fncaps, info, stypes, hasEe, pi0, safeInfo)
					} else {
						panic(alCat("Capability error in ", alCat(fn, ": dynamic closure call requires !dyn when module has escaping effectful closures")))
					}
				} else {
					return xaFncapPass2Loop(
						alTail(names),
						fncaps,
						info,
						stypes,
						hasEe,
						alOr(pi0, func() any { return ((hasdyn == nil) && (trkd == nil)) }),
						safeInfo,
					)
				}
			}
		}
	}
}

// Collects verified non-escaping `'fn` target names from `targs` (recursing into `'lamrec`) into `globs` as `" ?xcok <name>" -> mask`.
func xaFncapMarkTargsCloOk(stk any, info any, globs any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		ta := alHead(stk)
		rem := alTail(stk)
		kind := nth(3, ta)
		aval := nth(4, ta)
		if alEq(kind, alSym("fn")) {
			m := xaFncapFnMask(aval, info, globs)
			return xaFncapMarkTargsCloOk(
				rem,
				info,
				globs,
				func() any { if (!(alEqual(m, 0))) { return xaSbPut(alCat(" ?xcok ", stringDowncase(aval)), m, acc) }; return acc }(),
			)
		} else if alEq(kind, alSym("lamrec")) {
			return xaFncapMarkTargsCloOk(xaAppendFast(nth(9, aval), rem), info, globs, acc)
		} else {
			return xaFncapMarkTargsCloOk(rem, info, globs, acc)
		}
	}
}

// Records `" ?xcok <name>"` for every verified effect-typed/effect-poly `'fn` argument across all functions in `info`.
func xaFncapMarkAllCloOk(names any, info any, globs any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		rec := xaSbGetVal(alHead(names), info)
		return xaFncapMarkAllCloOk(
			alTail(names),
			info,
			globs,
			func() any { if ((rec == nil) || (nth(10, rec) == nil)) { return acc }; return xaFncapMarkTargsCloOk(nth(10, rec), info, globs, acc) }(),
		)
	}
}

// Records `" ?xsafe <fn>" -> pidxs` in `globs` for every verified pure higher-order candidate in `safe-info` (its
// dynamically called parameter indices), so `xa-gtyp-chk-pure-ho-args` checks each argument passed there against the
// types the checker inferred, including the parameters of an unannotated lambda, which this pass cannot see.
func xaFncapMarkSafe(names any, safeInfo any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		ce := xaSbGetVal(alHead(names), safeInfo)
		return xaFncapMarkSafe(
			alTail(names),
			safeInfo,
			func() any { if (pairp(ce) && pairp(alTail(ce))) { return xaSbPut(alCat(" ?xsafe ", stringDowncase(alHead(names))), alTail(ce), acc) }; return acc }(),
		)
	}
}

// Top-level per-function capability verifier enforcing pure-by-default, effect-annotated/polymorphic function
// bounds, `!dyn` isolation, worker purity, and `.xao2` ` ?xf`/` ?xe`/` ?xi` metadata.
func xaCheckFnCapsMod(mod any, checkModP any) any {
	_ = "Enforce pure-by-default functions, effect-checked closures, !dyn, and cross-XAO2 caps across module."
	_cbv := xaFfiCheckCallbacksEarly(mod)
	names := xaCmodXcmfunord(mod)
	funs := xaCmodXcmfuns(mod)
	globs0 := xaCmodXcmglobs(mod)
	fncaps := xaCmodFncaps(mod)
	tt0 := xaCmodTyptbl(mod)
	stypes := func() any { if (tt0 == nil) { return nil }; return alHead(alTail(tt0)) }()
	modcaps := xaCmodCaps(mod)
	hasmc := (!(modcaps == nil))
	allowed := func() any { if alTruthy(hasmc) { return alTail(modcaps) }; return nil }()
	notc := (!(xaNthSafe(6, xaCmodCflags(mod)) == nil))
	utPre := xaUqBuildTbl(funs, xaCmodUtbl(mod), globs0)
	upstr := xaFncapBuildUpstr(utPre)
	fidx := xaFncapBuildIdx(stypes, upstr)
	ir := xaFncapInitInfoPar(names, fncaps, funs, globs0, stypes, notc, fidx, xaCmodSandboxP(mod))
	info0 := nth(0, ir)
	depnames := nth(1, ir)
	hasu0 := nth(2, ir)
	uqfns := nth(3, ir)
	lafns := nth(4, ir)
	sqfns := nth(5, ir)
	info1 := xaFncapFpLoop(depnames, fncaps, info0, globs0, stypes)
	trec := xaFncapScanExprs(
		xaCmodXcmtops(mod),
		nil,
		funs,
		globs0,
		[]any{stypes, "<top-level>", nil, notc, nil, nil, fidx},
	)
	hasu := (hasu0 | nth(9, trec))
	p1 := xaFncapPass1Loop(names, fncaps, funs, info1, globs0, stypes, checkModP, allowed, hasmc, nil)
	ee1 := alHead(p1)
	globs1 := alTail(p1)
	_ttg := xaFncapCheckTargsLoop("<top-level>", nil, nth(10, trec), funs, fncaps, info1, globs0, stypes)
	_tpf := xaFncapCheckPmapfns("<top-level>", nth(6, trec), funs, info1, globs0)
	_tpl := xaFncapCheckPelams("<top-level>", nth(7, trec), funs, info1, globs0, fncaps, stypes)
	ee2 := xaFncapCheckEscbis("<top-level>", nil, true, nth(8, trec), ee1)
	ee3 := xaFncapCheckEscfns("<top-level>", nil, true, nth(4, trec), funs, info1, globs0, ee2)
	ee4 := xaFncapCheckElams(
		"<top-level>",
		nil,
		true,
		nth(5, trec),
		funs,
		info1,
		globs0,
		fncaps,
		stypes,
		ee3,
	)
	hasEe := alOr(
		ee4,
		func() any {
			return alOr(
				xaFncapTargsDynEeP(nth(10, trec), funs, fncaps, info1, globs0, stypes),
				func() any {
					return alOr(
						xaFncapDepsExtDyneffP(nth(2, trec), info1, globs0),
						func() any {
							return alOr(
								xaFncapTargsContEeP(nth(10, trec), nil, funs, info1, globs0, stypes),
								func() any {
									return xaFncapAnyContEeP(names, funs, info1, globs0, stypes)
								},
							)
						},
					)
				},
			)
		},
	)
	pi0 := xaFncapCheckPmapInd("<top-level>", nth(6, trec), nth(7, trec), info1, stypes, hasEe, nil)
	_tind := func() any {
		if (alEq(nth(1, trec), true) && alTruthy(hasEe)) {
			panic("Capability error: top-level dynamic closure call not allowed when module has escaping effectful closures")
		} else {
			tmask0 := xaFncapMergeDeps(nth(2, trec), info1, globs0, nth(0, trec))
			tmask := xaFncapMergeTargs(nth(10, trec), fncaps, info1, globs0, stypes, tmask0)
			if (!(alEqual((tmask & 256), 0))) {
				panic("Capability error in <top-level>: requires !dyn (top-level has no !dyn declaration)")
			} else {
				return true
			}
		}
	}()
	safeInfo := func() any { if (alTruthy(hasEe) && alEqual(xaCmodXcmobjpfx(mod), "")) { return xaFncapSafeIndInfo(names, funs, info1, globs0, fncaps, stypes, xaCmodXcmtops(mod)) }; return nil }()
	pi1 := xaFncapPass2Loop(names, fncaps, info1, stypes, hasEe, pi0, safeInfo)
	hasPi := alOr(pi1, func() any { return alEq(nth(1, trec), true) })
	globs1b := xaFncapMarkTargsCloOk(
		nth(10, trec),
		info1,
		globs0,
		xaFncapMarkAllCloOk(names, info1, globs0, globs1),
	)
	globs1c := func() any { if (safeInfo == nil) { return globs1b }; return xaFncapMarkSafe(mapKeys(safeInfo), safeInfo, globs1b) }()
	globs2 := xaSbPut(
		" ?xi ",
		func() any { if alTruthy(hasPi) { return 1 }; return 0 }(),
		xaSbPut(" ?xe ", func() any { if alTruthy(hasEe) { return 1 }; return 0 }(), globs1c),
	)
	mod1 := xaCmodWithV(mod, alPut(alTail(alTail(alTail(mod))), 2, globs2))
	hasRealU := (!(alEqual((hasu & 1), 0)))
	hasLetAnn := (!(alEqual((hasu & 2), 0)))
	ut0 := xaCmodUtbl(mod1)
	ut1 := func() any { if alTruthy(xaSbHasP(" ?saw_uq_scan", ut0)) { return ut0 }; return xaSbPut(" ?saw_uq_scan", true, ut0) }()
	ut2 := func() any { if (alTruthy(hasRealU) && (xaSbHasP(" ?has_uniq_use", ut1) == nil)) { return xaSbPut(" ?has_uniq_use", true, ut1) }; return ut1 }()
	ut3 := func() any { if ((globs0 == nil) && (xaSbHasP(" ?no_xu", ut2) == nil)) { return xaSbPut(" ?no_xu", true, ut2) }; return ut2 }()
	ut4 := xaSbPut(
		" ?saw_uq_mentions",
		true,
		xaSbPut(
			" ?uq_hasu_funs",
			func() any { if (alLen(uqfns) == 0) { return nil }; return uqfns }(),
			xaSbPut(
				" ?saw_uq_hasu",
				true,
				xaSbPut(" ?setq_fns", sqfns, xaSbPut(" ?saw_setq_scan", true, ut3)),
			),
		),
	)
	mod2 := xaCmodSetUtbl(mod1, ut4)
	if alTruthy(hasLetAnn) {
		tt := xaCmodTyptbl(mod2)
		ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
		__th_1 := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
		__th_2 := xaSbPut(" ?has_gen", true, __th_1)
		__th_3 := xaSbPut(" ?has_let_ann", true, __th_2)
		__th_4 := xaSbPut(" ?let_ann_fns", lafns, __th_3)
		__th_5 := []any{ft, __th_4}
		return xaCmodSetTyptbl(mod2, __th_5)
	} else {
		return mod2
	}
}

// Tests whether unique variable id `uid` has already been consumed in the `dead` state `(map . uid-list)`.
func xaUqDeadHasP(uid any, dead any) any {
	return xaSbHasP(uid, alHead(dead))
}

// Marks unique variable id `uid` as consumed in `dead` (idempotently recording it in both map and branch log).
func xaUqDeadMark(uid any, dead any) any {
	if alTruthy(xaUqDeadHasP(uid, dead)) {
		return dead
	} else {
		return alCons(xaSbPut(uid, true, alHead(dead)), alCons(uid, alTail(dead)))
	}
}

// Joins consumed uids produced inside a branch (stopping at pre-branch tail) into acc.
func xaUqDeadJoin(brUids any, stopUids any, acc any) any {
	if ((brUids == nil) || alEq(brUids, stopUids)) {
		return acc
	} else {
		return xaUqDeadJoin(alTail(brUids), stopUids, xaUqDeadMark(alHead(brUids), acc))
	}
}

// Extracts the lexical variable ownership AVL map from slot 0 of a uniqueness environment.
func xaUqEnvVars(env any) any {
	return nth(0, env)
}

// Extracts the enclosing `__xa_while` loop nesting depth from slot 1 of a uniqueness environment.
func xaUqEnvLdepth(env any) any {
	return nth(1, env)
}

// Extracts the enclosing `with-arena` nesting depth from slot 2 of a uniqueness environment.
func xaUqEnvAdepth(env any) any {
	return nth(2, env)
}

// Extracts the closure-entry `uid` floor from slot 3 of a uniqueness environment: the first uid the innermost closure
// binds, so only an outer `!T` variable (uid below it) counts as captured.
func xaUqEnvLamfloor(env any) any {
	return nth(3, env)
}

// Replaces slot 0 (`vars`) in a uniqueness environment while preserving loop/arena/lambda depths.
func xaUqEnvSetVars(env any, nvars any) any {
	return []any{nvars, xaUqEnvLdepth(env), xaUqEnvAdepth(env), xaUqEnvLamfloor(env)}
}

// Binds a list of non-unique (shared) variables into `vars` with monotonically increasing uids.
func xaUqBindSharedList(syms any, vars any, ld any, ad any, uid any) any {
	if (syms == nil) {
		return alCons(vars, uid)
	} else {
		nm := alStr(alHead(syms))
		return xaUqBindSharedList(alTail(syms), xaAvlPut(nm, []any{nil, ld, ad, uid}, vars), ld, ad, (uid + 1))
	}
}

// Binds a function's formal parameters with their optional `!T` unique container base types at depth 0.
func xaUqBindParams(params any, puniques any, vars any, uid any) any {
	if (params == nil) {
		return alCons(vars, uid)
	} else {
		nm := alStr(alHead(params))
		ub := func() any { if (puniques == nil) { return nil }; return alHead(puniques) }()
		rpu := func() any { if (puniques == nil) { return nil }; return alTail(puniques) }()
		ent := []any{ub, 0, 0, uid}
		return xaUqBindParams(alTail(params), rpu, xaAvlPut(nm, ent, vars), (uid + 1))
	}
}

// Consumes a `'uvar` ownership token into `'ufresh` (rejecting double-use or consuming outer unique vars inside loops).
func xaUqConsumeAny(val any, env any, dead any, fn any) any {
	if (pairp(val) && alEq(alHead(val), alSym("uvar"))) {
		ubase := nth(1, val)
		vuid := nth(2, val)
		vnm := nth(3, val)
		vbld := nth(4, val)
		if alTruthy(xaUqDeadHasP(vuid, dead)) {
			panic(alCat("Uniqueness error: aliased/double use of unique variable ", vnm))
		} else if (vbld < xaUqEnvLdepth(env)) {
			panic(alCat("Uniqueness error: cannot consume outer unique variable ", alCat(vnm, " inside loop")))
		} else {
			return alCons([]any{alSym("ufresh"), ubase}, xaUqDeadMark(vuid, dead))
		}
	} else {
		return alCons(val, dead)
	}
}

// True when `base` is one of the six vector container bases produced by the family-polymorphic `vec-*` builtins.
func xaUqVecxBaseP(base any) any {
	return xaStrIn(base, "vec", "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec")
}

// Exact vector family base of a polymorphic `vec-*` call's first argument when it is a `!T`/`&T` variable, else `"!vecx"`.
func xaUqVecxResBase(args any, env any) any {
	if (pairp(args) && symbolp(alHead(args))) {
		hit := xaAvlGet(alStr(alHead(args)), xaUqEnvVars(env))
		if (hit == nil) {
			return "!vecx"
		} else {
			slot := nth(0, alTail(hit))
			b := func() any {
				if stringp(slot) {
					return slot
				} else if alTruthy(xaBorSlotP(slot)) {
					return nth(1, slot)
				} else {
					return nil
				}
			}()
			if (stringp(b) && alTruthy(xaUqVecxBaseP(b))) {
				return b
			} else {
				return "!vecx"
			}
		}
	} else {
		return "!vecx"
	}
}

// Requires a value to be an unconsumed unique handle matching `want` (or `"!any"`), consuming `'uvar` and
// verifying container base type.
func xaUqConsumeToUniq(val any, want any, msg any, env any, dead any) any {
	if alEq(val, alSym("err")) {
		return alCons(func() any { if alEqual(want, "!any") { return alSym("err") }; return []any{alSym("ufresh"), want} }(), dead)
	} else if (pairp(val) && alEq(alHead(val), alSym("uvar"))) {
		ubase := nth(1, val)
		vuid := nth(2, val)
		vnm := nth(3, val)
		vbld := nth(4, val)
		if (!(alEqual(want, "!any") || alEqual(ubase, want))) {
			panic(alCat(msg, alCat(" (expected !", alCat(want, alCat(", got !", alCat(ubase, ")"))))))
		} else if alTruthy(xaUqDeadHasP(vuid, dead)) {
			panic(alCat("Uniqueness error: aliased/double use of unique variable ", vnm))
		} else if (vbld < xaUqEnvLdepth(env)) {
			panic(alCat("Uniqueness error: cannot consume outer unique variable ", alCat(vnm, " inside loop")))
		} else {
			return alCons([]any{alSym("ufresh"), ubase}, xaUqDeadMark(vuid, dead))
		}
	} else if (pairp(val) && alEq(alHead(val), alSym("ufresh"))) {
		ubase := nth(1, val)
		if (alEqual(want, "!any") || alEqual(ubase, want)) {
			return alCons(val, dead)
		} else if (alEqual(ubase, "!vecx") && alTruthy(xaUqVecxBaseP(want))) {
			return alCons([]any{alSym("ufresh"), want}, dead)
		} else {
			panic(alCat(msg, alCat(" (expected !", alCat(want, alCat(", got !", alCat(ubase, ")"))))))
		}
	} else {
		panic(msg)
	}
}

// Joins uniqueness ownership results across control-flow branches: preserves `'ufresh` only when both
// reachable branches yield the same `!T`; a borrowed (`ubor`) arm makes the whole join borrowed.
func xaUqJoinVals(v1 any, v2 any) any {
	if alTruthy(xaBorValP(v1)) {
		return v1
	} else if alTruthy(xaBorValP(v2)) {
		return v2
	} else if alEq(v1, alSym("err")) {
		return v2
	} else if alEq(v2, alSym("err")) {
		return v1
	} else if (pairp(v1) &&
		pairp(v2) &&
		alEq(alHead(v1), alSym("ufresh")) &&
		alEq(alHead(v2), alSym("ufresh"))) {
		b1 := nth(1, v1)
		b2 := nth(1, v2)
		if alEqual(b1, b2) {
			return v1
		} else if (alEqual(b1, "!vecx") && alTruthy(xaUqVecxBaseP(b2))) {
			return v2
		} else if (alEqual(b2, "!vecx") && alTruthy(xaUqVecxBaseP(b1))) {
			return v1
		} else {
			return alSym("shared")
		}
	} else {
		return alSym("shared")
	}
}

// Unary read-only builtins (predicates, lengths, sums) that borrow a `!T` argument without consuming ownership.
func xaUqRo1argP(hn any) any {
	return xaStrIn(
		hn,
		"null",
		"not",
		"pairp",
		"symbolp",
		"stringp",
		"numberp",
		"functionp",
		"futurep",
		"vecp",
		"pvecp",
		"__xa_plain_vec_p",
		"mapp",
		"pidp",
		"slicep",
		"f64p",
		"i64-vecp",
		"f64-vecp",
		"f32-vecp",
		"i32-vecp",
		"u8-vecp",
		"len",
		"length",
		"vec-len",
		"i64-vec-len",
		"f64-vec-len",
		"f32-vec-len",
		"i32-vec-len",
		"u8-vec-len",
		"map-len",
		"map-keys",
		"strbuf-len",
		"strbuf-to-str",
		"strbufp",
		"i64-vec-sum",
		"f64-vec-sum",
		"f32-vec-sum",
		"i32-vec-sum",
		"u8-vec-sum",
	)
}

// Binary read-only builtins (indexing, map lookups, equality, dot products) that borrow `!T` arguments
// without consuming ownership.
func xaUqRo2argP(hn any) any {
	return xaStrIn(
		hn,
		"vec-ref",
		"__xa_par_ref",
		"i64-vec-ref",
		"f64-vec-ref",
		"f32-vec-ref",
		"i32-vec-ref",
		"u8-vec-ref",
		"u8-vec-u16-at",
		"u8-vec-u32-at",
		"u8-vec-u56-at",
		"at",
		"get",
		"has",
		"map-get",
		"map-has",
		"eq",
		"equal",
		"f64-vec-dot",
		"f32-vec-dot",
		"i32-vec-dot",
		"__xa_raw_f64_ref",
		"__xa_raw_i64_ref",
	)
}

// Maps fresh-allocating container constructors (`vec`, `make-map`, non-empty `map` literals,
// `*-vec-make`/`from-list`/`add`/`scale`) to their `!T` base type.
func xaUqFreshProdType(hn any, argc any) any {
	if (alEqual(argc, 1) && alEqual(hn, "strbuf-new")) {
		return "strbuf"
	} else if alTruthy(xaStrIn(hn, "vec", "__xa_par_vec")) {
		return "vec"
	} else if (alEqual(hn, "make-map") && alEqual(argc, 0)) {
		return "map"
	} else if (alEqual(hn, "map") && alEqual(alMod(argc, 2), 0)) {
		return "map"
	} else if ((alEqual(argc, 2) && alTruthy(xaStrIn(hn, "i64-vec-make", "ffi-read-i64-vec"))) ||
		(alEqual(argc, 1) && alEqual(hn, "i64-vec-from-list"))) {
		return "i64-vec"
	} else if ((alEqual(argc, 1) && alEqual(hn, "f64-vec-from-list")) ||
		(alEqual(argc, 2) &&
			alTruthy(xaStrIn(hn, "f64-vec-make", "f64-vec-add", "f64-vec-mul", "f64-vec-scale", "ffi-read-f64-vec")))) {
		return "f64-vec"
	} else if ((alEqual(argc, 1) && alEqual(hn, "f32-vec-from-list")) ||
		(alEqual(argc, 2) && alTruthy(xaStrIn(hn, "f32-vec-make", "f32-vec-add", "f32-vec-scale")))) {
		return "f32-vec"
	} else if ((alEqual(argc, 1) && alEqual(hn, "i32-vec-from-list")) ||
		(alEqual(argc, 2) && alTruthy(xaStrIn(hn, "i32-vec-make", "i32-vec-add")))) {
		return "i32-vec"
	} else if ((alEqual(argc, 1) && alEqual(hn, "u8-vec-from-list")) ||
		(alEqual(argc, 2) &&
			alTruthy(xaStrIn(hn, "u8-vec-make", "ffi-read-bytes", "sys-fd-read-bytes")))) {
		return "u8-vec"
	} else if ((alEqual(argc, 2) && alTruthy(xaStrIn(hn, "vec-append", "vec-push", "vec-take", "vec-drop"))) ||
		(alEqual(argc, 3) && alEqual(hn, "vec-sub")) ||
		(alEqual(argc, 1) && alEqual(hn, "vec-tail"))) {
		return "!vecx"
	} else {
		return nil
	}
}

// Recognizes fresh-allocating vector/SIMD builtins that only borrow all their input arguments read-only.
func xaUqFreshRoP(hn any, argc any) any {
	return alOr(
		alAnd(
			alEqual(argc, 2),
			func() any {
				return xaStrIn(
					hn,
					"f64-vec-add",
					"f64-vec-mul",
					"f64-vec-scale",
					"f32-vec-add",
					"f32-vec-scale",
					"i32-vec-add",
					"vec-append",
					"vec-take",
					"vec-drop",
				)
			},
		),
		func() any {
			return ((alEqual(argc, 3) && alEqual(hn, "vec-sub")) || (alEqual(argc, 1) && alEqual(hn, "vec-tail")))
		},
	)
}

// Index of the packed vector an in-place SIMD builtin updates while only borrowing its other arguments (the f32
// gather-dot builtins update their trailing out f64-vec, the f64 beam builtins and beam step their leading f64-vec,
// the diversity selection its leading i32-vec and `u8-vec-blit-2d` its destination u8-vec), else -1.
func xaUqRoUpdIdx(hn any, argc any) any {
	if (alEqual(argc, 8) && alEqual(hn, "f32-vec-dot-batch")) {
		return 7
	} else if (alEqual(argc, 9) && alEqual(hn, "ext-bytes-f32-dot-batch")) {
		return 8
	} else if (alEqual(argc, 4) && alEqual(hn, "ext-bytes-f32-beam-search")) {
		return 3
	} else if (alEqual(argc, 9) && alEqual(hn, "u8-vec-png-unfilter-row")) {
		return 2
	} else if ((alEqual(argc, 8) && alEqual(hn, "u8-vec-byte-op")) ||
		(alEqual(argc, 6) && alTruthy(xaStrIn(hn, "i32-vec-vp8l-xform", "u8-vec-vp8-lpf")))) {
		return 1
	} else if ((alEqual(argc, 8) &&
			alTruthy(xaStrIn(hn, "u8-vec-blit-2d", "u8-vec-macc-u8", "u8-vec-resample-h", "u8-vec-resample-v16"))) ||
		(alEqual(argc, 7) &&
			alTruthy(xaStrIn(
				hn,
				"u8-vec-deinterleave",
				"u8-vec-interleave",
				"secret-slot-aead-seal-into",
				"secret-slot-aead-open-into",
				"i32-vec-argon2-fill-block",
				"i64-vec-jpeg-fdct8x8",
			))) ||
		(alEqual(argc, 6) && alTruthy(xaStrIn(hn, "u8-vec-lut256", "u8-vec-swizzle4"))) ||
		(alEqual(argc, 5) && alTruthy(xaStrIn(hn, "u8-vec-copy", "i32-vec-jpeg-idct8x8")))) {
		return 0
	} else if (alEqual(argc, 7) && alEqual(hn, "f32-vec-dot-rows")) {
		return 6
	} else if (alEqual(argc, 6) && alTruthy(xaStrIn(hn, "u8-vec-hamming-rows", "u8-vec-adc-rows"))) {
		return 5
	} else if ((alEqual(argc, 4) && alEqual(hn, "f64-beam-reset")) ||
		(alEqual(argc, 7) && alEqual(hn, "f64-beam-merge")) ||
		(alEqual(argc, 2) && alEqual(hn, "f64-beam-pop")) ||
		(alEqual(argc, 3) && alEqual(hn, "f64-beam-sort")) ||
		(alEqual(argc, 10) && alEqual(hn, "f32-vec-rng-select")) ||
		(alEqual(argc, 10) && alEqual(hn, "f32-beam-step")) ||
		(alEqual(argc, 10) && alEqual(hn, "f32-beam-search")) ||
		(alEqual(argc, 4) && alTruthy(xaStrIn(hn, "i64-vec-ntt", "i64-vec-pqmul", "i64-vec-ecc")))) {
		return 0
	} else {
		return -1
	}
}

// Arguments of a call except the one at index tidx, in order.
func xaUqDropNth(args any, tidx any, i any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else if alEqual(i, tidx) {
		return xaUqDropNth(alTail(args), tidx, (i + 1), acc)
	} else {
		return xaUqDropNth(alTail(args), tidx, (i + 1), alCons(alHead(args), acc))
	}
}

// Borrow pairs `bs` without those naming variable `nm`, in order.
func xaUqDropBorrowNm(bs any, nm any, acc any) any {
	if (bs == nil) {
		return reverse(acc)
	} else if alEqual(alTail(alHead(bs)), nm) {
		return xaUqDropBorrowNm(alTail(bs), nm, acc)
	} else {
		return xaUqDropBorrowNm(alTail(bs), nm, alCons(alHead(bs), acc))
	}
}

// Borrows the sibling arguments `ro` of an xa-uq-ro-upd-idx updater must keep alive. `u8-vec-blit-2d` and
// `u8-vec-copy` may also read their own bare-symbol destination as the source (an in-place move/scroll): the runtime
// reads every source byte before the call's writes reach it, so that borrow is exempt from the consumed-in-sibling check.
func xaUqRoUpdBorrows(hn any, ro any, targ any, env any) any {
	bs := xaUqCollectRoBorrows(ro, env, nil)
	if (alTruthy(xaStrIn(
			hn,
			"u8-vec-blit-2d",
			"u8-vec-copy",
			"u8-vec-byte-op",
			"u8-vec-lut256",
			"u8-vec-swizzle4",
			"u8-vec-deinterleave",
			"u8-vec-interleave",
			"u8-vec-macc-u8",
			"u8-vec-png-unfilter-row",
			"i32-vec-vp8l-xform",
			"i64-vec-jpeg-fdct8x8",
			"secret-slot-aead-seal-into",
			"secret-slot-aead-open-into",
			"i32-vec-argon2-fill-block",
		)) &&
		symbolp(targ) &&
		(!(targ == nil))) {
		return xaUqDropBorrowNm(bs, alStr(targ), nil)
	} else {
		return bs
	}
}

// Evaluates an xa-uq-ro-upd-idx updater: borrow the other arguments read-only, then consume the updated packed vector
// (uniqueness flows to the result, as for `f64-vec-axpy`) and reject a borrowed `!T` consumed by that target.
func xaUqEvalRoUpd(hn any, args any, tidx any, env any, dead any, uid any, kstk any, state any) any {
	ro := xaUqDropNth(args, tidx, 0, nil)
	targ := nth(tidx, args)
	bs := xaUqRoUpdBorrows(hn, ro, targ, env)
	k3 := func() any { if (bs == nil) { return kstk }; return alCons([]any{alSym("chk-borrows"), bs}, kstk) }()
	k2 := alCons([]any{alSym("ro-upd-done"), env, xaAirLRoUpdBase(hn), hn}, k3)
	return xaUqEvalRoArgsLoop(
		ro,
		env,
		dead,
		uid,
		alCons([]any{alSym("ro-upd-target"), targ, env}, k2),
		state,
	)
}

// Maps an in-place container updater (`*-vec-set`, `f64-vec-axpy`, `map-put`, `map-del`, `put`) to the `!T`
// base type it returns.
func xaUqUpdResultBase(hn any, vbase any) any {
	if alEqual(hn, "i64-vec-set") {
		return "i64-vec"
	} else if (alEqual(hn, "f64-vec-set") ||
		alEqual(hn, "f64-vec-axpy") ||
		alEqual(hn, "ffi-read-f64-vec-into!")) {
		return "f64-vec"
	} else if alEqual(hn, "f32-vec-set") {
		return "f32-vec"
	} else if alEqual(hn, "i32-vec-set") {
		return "i32-vec"
	} else if alTruthy(xaStrIn(
		hn,
		"u8-vec-set",
		"u8-vec-set-u16",
		"u8-vec-set-u32",
		"u8-vec-set-u56",
		"u8-vec-copy-str",
		"u8-vec-copy-str-2d",
		"u8-vec-fill",
	)) {
		return "u8-vec"
	} else if alEqual(hn, "vec-set") {
		return "vec"
	} else if (alEqual(hn, "map-put") || alEqual(hn, "map-del") || alEqual(hn, "del")) {
		return "map"
	} else {
		return vbase
	}
}

// Returns the argument index of the consumed container target for an in-place updater (`2` for
// `f64-vec-axpy`, `0` for `*-set`/`put`/`del`, else `-1`).
func xaUqUpdTargetIdx(hn any, argc any) any {
	if (alTruthy(xaStrbufUpdateP(hn, argc)) || (alEqual(argc, 1) && alEqual(hn, "strbuf-clear!"))) {
		return 0
	} else if (alEqual(argc, 3) && alEqual(hn, "f64-vec-axpy")) {
		return 2
	} else if ((alEqual(argc, 3) &&
			(alEqual(hn, "put") ||
				alEqual(hn, "vec-set") ||
				alEqual(hn, "i64-vec-set") ||
				alEqual(hn, "f64-vec-set") ||
				alEqual(hn, "f32-vec-set") ||
				alEqual(hn, "i32-vec-set") ||
				alEqual(hn, "u8-vec-set") ||
				alEqual(hn, "u8-vec-set-u16") ||
				alEqual(hn, "u8-vec-set-u32") ||
				alEqual(hn, "u8-vec-set-u56") ||
				alEqual(hn, "u8-vec-copy-str") ||
				alEqual(hn, "map-put") ||
				alEqual(hn, "ffi-read-f64-vec-into!"))) ||
		(alEqual(argc, 4) && alEqual(hn, "u8-vec-fill")) ||
		(alEqual(argc, 5) && alEqual(hn, "u8-vec-copy-str-2d")) ||
		(alEqual(argc, 2) && (alEqual(hn, "map-del") || alEqual(hn, "del")))) {
		return 0
	} else {
		return -1
	}
}

// Looks up a variable in the uniqueness env, rejecting use-after-consume and closure capture, returning
// `'shared` on borrow or `'uvar` on move.
func xaUqSymReadableEnt(nm any, borrowP any, env any, dead any) any {
	hit := xaAvlGet(nm, xaUqEnvVars(env))
	if (hit == nil) {
		return alSym("shared")
	} else {
		ent := alTail(hit)
		ubase := nth(0, ent)
		if ((ubase == nil) || alTruthy(xaBorSlotP(ubase))) {
			if (ubase == nil) {
				return alSym("shared")
			} else {
				return xaBorRead(nm, ubase, nth(3, ent), borrowP, env)
			}
		} else {
			vbld := nth(1, ent)
			vbad := nth(2, ent)
			vuid := nth(3, ent)
			if alTruthy(xaUqDeadHasP(vuid, dead)) {
				panic(alCat(func() any { if alTruthy(borrowP) { return "Uniqueness error: use after consume of " }; return "Uniqueness error: aliased/double use of unique variable " }(), nm))
			} else if (vuid < xaUqEnvLamfloor(env)) {
				panic(alCat("Uniqueness error: cannot capture unique variable in closure: ", nm))
			} else if alTruthy(borrowP) {
				return alSym("shared")
			} else {
				return []any{alSym("uvar"), ubase, vuid, nm, vbld, vbad}
			}
		}
	}
}

// Tests whether a function's parameter-uniqueness list contains at least one `!T` parameter (a base string; a
// `(bor . base)` borrow slot never counts, so a borrowing function stays first-class and host-callable).
func xaUqAnyNonnullP(xs any) any {
	if (xs == nil) {
		return nil
	} else if stringp(alHead(xs)) {
		return true
	} else {
		return xaUqAnyNonnullP(alTail(xs))
	}
}

// Looks up a function's uniqueness signature in `utbl` (trying exact name then lowercased name).
func xaUqUtblGet(fname any, utbl any) any {
	h := xaSbGet(fname, utbl)
	if (h == nil) {
		return xaSbGet(stringDowncase(fname), utbl)
	} else {
		return h
	}
}

// Checks whether a named function requires any `!unique` parameter in `utbl`.
func xaUqHasUniqParamP(fname any, state any) any {
	uhit := xaUqUtblGet(fname, nth(1, state))
	return alAnd(
		(!(uhit == nil)),
		func() any {
			return alAnd((!(alTail(uhit) == nil)), func() any { return xaUqAnyNonnullP(alHead(alTail(uhit))) })
		},
	)
}

// Rejects first-class value references to functions with `!unique` parameters (which cannot be checked
// across `funcall`/`apply`).
func xaUqChkFnVal(sym any, env any, state any) any {
	nm := alStr(sym)
	if ((xaSbHasP(nm, xaUqEnvVars(env)) == nil) && alTruthy(xaUqHasUniqParamP(nm, state))) {
		panic(alCat("Uniqueness error: function with !unique parameter cannot escape as a first-class value or be called via funcall/apply: ", nm))
	} else {
		return true
	}
}

// Rejects `(function 'fn)` references to functions with `!unique` parameters.
func xaUqChkQuoteFn(arg any, env any, state any) any {
	if (pairp(arg) &&
		symbolp(alHead(arg)) &&
		alEqual(alStr(alHead(arg)), "quote") &&
		pairp(alTail(arg)) &&
		symbolp(nth(1, arg))) {
		qnm := alStr(nth(1, arg))
		if alTruthy(xaUqHasUniqParamP(qnm, state)) {
			panic(alCat("Uniqueness error: function with !unique parameter cannot escape as a first-class value or be called via funcall/apply: ", qnm))
		} else {
			return true
		}
	} else {
		return true
	}
}

// Evaluates a sequence of forms in the uniqueness checker, forwarding only the final form's ownership result.
func xaUqEvalSeq(forms any, env any, dead any, uid any, kstk any, state any) any {
	if (forms == nil) {
		return xaUqCont(alSym("shared"), dead, uid, kstk, state)
	} else if (alTail(forms) == nil) {
		return xaUqEval(alHead(forms), nil, env, dead, uid, kstk, state)
	} else {
		return xaUqEval(
			alHead(forms),
			nil,
			env,
			dead,
			uid,
			alCons([]any{alSym("seq"), alTail(forms), env}, kstk),
			state,
		)
	}
}

// Core explicit-stack affine/linear uniqueness checker evaluating literals, variable borrows/moves, and
// special/call forms.
func xaUqEval(expr any, borrowP any, env any, dead any, uid any, kstk any, state any) any {
	if ((expr == nil) || numberp(expr) || stringp(expr) || alEq(expr, true)) {
		return xaUqCont(alSym("shared"), dead, uid, kstk, state)
	} else if symbolp(expr) {
		_fchk := xaUqChkFnVal(expr, env, state)
		return xaUqCont(xaUqSymReadableEnt(alStr(expr), borrowP, env, dead), dead, uid, kstk, state)
	} else if (pairp(expr) == nil) {
		return xaUqCont(alSym("shared"), dead, uid, kstk, state)
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (symbolp(hd) == nil) {
			return xaUqEvalFnArgs(expr, 0, nil, nil, env, dead, uid, kstk, state)
		} else {
			hn := alStr(hd)
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xaUqCont(alSym("shared"), dead, uid, kstk, state)
			} else {
				return xaUqEvalForm(hn, args, borrowP, env, dead, uid, kstk, state)
			}
		}
	}
}

// Recognizes compiler-generated `(__xa_par_ref gsym idx)` extraction forms inside `par-let` to restore `!T`
// fresh ownership.
func xaUqParRefFormP(rhs any) any {
	return (pairp(rhs) &&
		symbolp(alHead(rhs)) &&
		alEqual(alStr(alHead(rhs)), "__xa_par_ref") &&
		pairp(alTail(rhs)) &&
		symbolp(alHead(alTail(rhs))) &&
		pairp(alTail(alTail(rhs))) &&
		numberp(alHead(alTail(alTail(rhs)))) &&
		(alTail(alTail(alTail(rhs))) == nil))
}

// Special-form dispatcher for the uniqueness checker handling `__xa_uniq`, `with-arena`, `let*`, `mv-let`,
// `lambda`, loops, branches, and calls.
func xaUqEvalForm(hn any, args any, borrowP any, env any, dead any, uid any, kstk any, state any) any {
	if alEqual(hn, "__xa_uniq") {
		ubase := func() any { if pairp(args) { return alHead(args) }; return nil }()
		rhs := func() any { if pairp(alTail(args)) { return nth(1, args) }; return nil }()
		if alTruthy(xaCcCopyTagP(xaNthSafe(2, args))) {
			return xaUqEval(rhs, nil, env, dead, uid, alCons([]any{alSym("ret-fresh"), ubase}, kstk), state)
		} else if ((ubase == nil) && alEq(xaNthSafe(2, args), alSym("cc-borrow"))) {
			return xaUqEval(rhs, true, env, dead, uid, alCons([]any{alSym("ret-shared")}, kstk), state)
		} else if (ubase == nil) {
			if pairp(alTail(args)) {
				return xaUqEval(rhs, borrowP, env, dead, uid, kstk, state)
			} else {
				return xaUqCont(alSym("shared"), dead, uid, kstk, state)
			}
		} else if (pairp(alTail(args)) && alTruthy(xaUqParRefFormP(rhs))) {
			return xaUqEvalRoArgs(
				alTail(rhs),
				env,
				dead,
				uid,
				alCons([]any{alSym("ret-fresh"), ubase}, kstk),
				state,
			)
		} else {
			return xaUqEval(rhs, nil, env, dead, uid, alCons([]any{alSym("uniq-cast"), ubase, env}, kstk), state)
		}
	} else if alEqual(hn, "progn") {
		return xaUqEvalSeq(args, env, dead, uid, kstk, state)
	} else if alEqual(hn, "with-arena") {
		aenv := []any{xaUqEnvVars(env), xaUqEnvLdepth(env), (xaUqEnvAdepth(env) + 1), xaUqEnvLamfloor(env)}
		return xaUqEvalSeq(args, aenv, dead, uid, kstk, state)
	} else if alEqual(hn, "let") {
		if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
			return xaUqCont(alSym("shared"), dead, uid, kstk, state)
		} else {
			return xaUqEvalLet(alHead(args), alTail(args), env, dead, uid, kstk, state)
		}
	} else if alEqual(hn, "let*") {
		if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
			return xaUqCont(alSym("shared"), dead, uid, kstk, state)
		} else {
			return xaUqEvalLetstar(alHead(args), alTail(args), env, dead, uid, kstk, state)
		}
	} else if alEqual(hn, "mv-let") {
		if ((pairp(args) == nil) || (pairp(alTail(args)) == nil) || (pairp(alTail(alTail(args))) == nil)) {
			return xaUqCont(alSym("shared"), dead, uid, kstk, state)
		} else {
			return xaUqEval(
				nth(1, args),
				nil,
				env,
				dead,
				uid,
				alCons([]any{alSym("mvlet"), alHead(args), alTail(alTail(args)), env}, kstk),
				state,
			)
		}
	} else if alEqual(hn, "lambda") {
		if (pairp(args) == nil) {
			return xaUqCont(alSym("shared"), dead, uid, kstk, state)
		} else {
			lh := xaParseLambdaHdr(args)
			ps := nth(0, lh)
			_lchk := func() any { if alTruthy(alTail(xaParseParamUniques(ps, nil, nil))) { return func() any { panic("Uniqueness error: lambda cannot have !unique parameters") }() }; return true }()
			pnames := nth(1, lh)
			pr := xaUqBindSharedList(pnames, xaUqEnvVars(env), xaUqEnvLdepth(env), xaUqEnvAdepth(env), uid)
			lenv := []any{alHead(pr), xaUqEnvLdepth(env), xaUqEnvAdepth(env), uid}
			return xaUqEvalSeq(
				nth(4, lh),
				lenv,
				dead,
				alTail(pr),
				alCons([]any{alSym("lambda-done")}, kstk),
				state,
			)
		}
	} else if alEqual(hn, "__xa_while") {
		wenv := []any{xaUqEnvVars(env), (xaUqEnvLdepth(env) + 1), xaUqEnvAdepth(env), xaUqEnvLamfloor(env)}
		if (pairp(args) == nil) {
			return xaUqCont(alSym("shared"), dead, uid, kstk, state)
		} else {
			tst := alHead(args)
			return xaUqEval(
				tst,
				symbolp(tst),
				wenv,
				dead,
				uid,
				alCons([]any{alSym("while-body"), alTail(args), wenv}, kstk),
				state,
			)
		}
	} else if alEqual(hn, "if") {
		return xaUqEvalIf(args, env, dead, uid, kstk, state)
	} else if alEqual(hn, "cond") {
		return xaUqEvalCond(args, env, dead, alTail(dead), nil, alSym("err"), uid, kstk, state)
	} else if alEqual(hn, "case") {
		return xaUqEvalCase(args, env, dead, uid, kstk, state)
	} else if alEqual(hn, "and") {
		return xaUqEvalAndor(true, args, borrowP, env, dead, uid, kstk, state)
	} else if alEqual(hn, "or") {
		return xaUqEvalAndor(nil, args, nil, env, dead, uid, kstk, state)
	} else if alEqual(hn, "__xa_setq") {
		return xaUqEvalSetq(args, env, dead, uid, kstk, state)
	} else if alEqual(hn, "function") {
		_fnchk := func() any { if pairp(args) { return func() any { if symbolp(alHead(args)) { return xaUqChkFnVal(alHead(args), env, state) }; return xaUqChkQuoteFn(alHead(args), env, state) }() }; return true }()
		return xaUqCont(alSym("shared"), dead, uid, kstk, state)
	} else if (alEqual(hn, "catch-return") || alEqual(hn, "return-val") || alEqual(hn, "values")) {
		if alEqual(hn, "return-val") {
			return xaUqEvalFnArgs(args, 0, nil, hn, env, dead, uid, alCons([]any{alSym("ret-err")}, kstk), state)
		} else {
			return xaUqEvalFnArgs(
				args,
				0,
				nil,
				hn,
				env,
				dead,
				uid,
				alCons([]any{alSym("drop-shared"), env}, kstk),
				state,
			)
		}
	} else {
		return xaUqEvalCall(hn, args, borrowP, env, dead, uid, kstk, state)
	}
}

// Initiates parallel `let` uniqueness checking by evaluating initializers sequentially under outer `env`
// before binding all vars.
func xaUqEvalLet(bnds any, body any, env any, dead any, uid any, kstk any, state any) any {
	if (bnds == nil) {
		return xaUqEvalSeq(body, env, dead, uid, kstk, state)
	} else {
		b0 := alHead(bnds)
		if ((pairp(b0) == nil) || (pairp(alTail(b0)) == nil)) {
			return xaUqEvalLet(alTail(bnds), body, env, dead, uid, kstk, state)
		} else {
			return xaUqEval(
				nth(1, b0),
				nil,
				env,
				dead,
				uid,
				alCons([]any{alSym("let-bnd"), b0, nil, alTail(bnds), body, env}, kstk),
				state,
			)
		}
	}
}

// Initiates sequential `let*` uniqueness checking binding each initializer's ownership before evaluating the next.
func xaUqEvalLetstar(bnds any, body any, env any, dead any, uid any, kstk any, state any) any {
	if (bnds == nil) {
		return xaUqEvalSeq(body, env, dead, uid, kstk, state)
	} else {
		b0 := alHead(bnds)
		if ((pairp(b0) == nil) || (pairp(alTail(b0)) == nil)) {
			return xaUqEvalLetstar(alTail(bnds), body, env, dead, uid, kstk, state)
		} else {
			return xaUqEval(
				nth(1, b0),
				nil,
				env,
				dead,
				uid,
				alCons([]any{alSym("letstar-bnd"), b0, alTail(bnds), body, env}, kstk),
				state,
			)
		}
	}
}

// Uniqueness checker step for `if`: borrows bare-symbol conditions and branches on the pre-branch `dead` state.
func xaUqEvalIf(args any, env any, dead any, uid any, kstk any, state any) any {
	argc := xaListLen(args)
	if ((argc < 2) || (argc > 3)) {
		return xaUqEvalFnArgs(
			args,
			0,
			nil,
			nil,
			env,
			dead,
			uid,
			alCons([]any{alSym("drop-shared"), env}, kstk),
			state,
		)
	} else {
		tst := alHead(args)
		els := func() any { if alEqual(argc, 3) { return nth(2, args) }; return nil }()
		return xaUqEval(
			tst,
			symbolp(tst),
			env,
			dead,
			uid,
			alCons([]any{alSym("if-thn"), nth(1, args), els, alEqual(argc, 3), env}, kstk),
			state,
		)
	}
}

// Uniqueness checker driver for `cond` threading test-consumed `dead` states and joining consumed uids across arms.
func xaUqEvalCond(cls any, env any, tdead any, rootuids any, accdead any, accval any, uid any, kstk any, state any) any {
	if (cls == nil) {
		fdead := func() any { if (accdead == nil) { return tdead }; return xaUqDeadJoin(alTail(tdead), rootuids, accdead) }()
		return xaUqCont(
			func() any { if (accdead == nil) { return alSym("shared") }; return xaUqJoinVals(accval, alSym("shared")) }(),
			fdead,
			uid,
			kstk,
			state,
		)
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return xaUqEvalCond(alTail(cls), env, tdead, rootuids, accdead, accval, uid, kstk, state)
		} else {
			tst := alHead(cl)
			hasb := pairp(alTail(cl))
			isdef := alAnd(
				hasb,
				func() any {
					return alAnd(
						(alTail(cls) == nil),
						func() any {
							return xaTypCondCatchAllP(tst, xaUqEnvVars(env), nth(0, state))
						},
					)
				},
			)
			return xaUqEval(
				tst,
				func() any { if alTruthy(hasb) { return symbolp(tst) }; return nil }(),
				env,
				tdead,
				uid,
				alCons([]any{alSym("cond-tst"), cl, alTail(cls), isdef, env, rootuids, accdead, accval}, kstk),
				state,
			)
		}
	}
}

// Uniqueness checker entry for `case`: borrows bare-symbol keys before branching across arms via `xa-uq-eval-case-cls`.
func xaUqEvalCase(args any, env any, dead any, uid any, kstk any, state any) any {
	if (pairp(args) == nil) {
		return xaUqCont(alSym("shared"), dead, uid, kstk, state)
	} else {
		keye := alHead(args)
		return xaUqEval(
			keye,
			symbolp(keye),
			env,
			dead,
			uid,
			alCons([]any{alSym("case-key"), alTail(args), env}, kstk),
			state,
		)
	}
}

// Evaluates every `case` clause against the pre-branch `dead` state and joins their consumed sets and ownership values.
func xaUqEvalCaseCls(cls any, hasdef any, predead any, accdead any, accval any, env any, uid any, kstk any, state any) any {
	if (cls == nil) {
		fdead := func() any {
			if (accdead == nil) {
				return predead
			} else if alTruthy(hasdef) {
				return accdead
			} else {
				return xaUqDeadJoin(alTail(predead), alTail(predead), accdead)
			}
		}()
		fval := func() any {
			if (accdead == nil) {
				return alSym("shared")
			} else if alTruthy(hasdef) {
				return accval
			} else {
				return xaUqJoinVals(accval, alSym("shared"))
			}
		}()
		return xaUqCont(fval, fdead, uid, kstk, state)
	} else {
		cl := alHead(cls)
		if ((pairp(cl) == nil) || (pairp(alTail(cl)) == nil)) {
			return xaUqEvalCaseCls(alTail(cls), hasdef, predead, accdead, accval, env, uid, kstk, state)
		} else {
			nd := alOr(hasdef, func() any { return xaCaseIsDefHeadP(alHead(cl)) })
			return xaUqEvalSeq(
				alTail(cl),
				env,
				predead,
				uid,
				alCons([]any{alSym("case-cl"), alTail(cls), nd, predead, accdead, accval, env}, kstk),
				state,
			)
		}
	}
}

// Uniqueness checker step for short-circuiting `and`/`or` (borrowing prefix symbol tests in `and` and
// joining consumed sets).
func xaUqEvalAndor(isand any, args any, borrowP any, env any, dead any, uid any, kstk any, state any) any {
	if (args == nil) {
		return xaUqCont(alSym("shared"), dead, uid, kstk, state)
	} else if (alTail(args) == nil) {
		return xaUqEval(
			alHead(args),
			func() any { if alTruthy(isand) { return borrowP }; return nil }(),
			env,
			dead,
			uid,
			kstk,
			state,
		)
	} else {
		e0 := alHead(args)
		return xaUqEval(
			e0,
			func() any { if alTruthy(isand) { return symbolp(e0) }; return nil }(),
			env,
			dead,
			uid,
			alCons([]any{
				alSym("andor"),
				isand,
				alTail(args),
				func() any { if alTruthy(isand) { return borrowP }; return nil }(),
				env,
			}, kstk),
			state,
		)
	}
}

// Enforces `with-arena` outer-mutation bans and rejects assigning to `!unique` variables in `__xa_setq`.
func xaUqEvalSetq(args any, env any, dead any, uid any, kstk any, state any) any {
	if (pairp(args) == nil) {
		return xaUqCont(alSym("shared"), dead, uid, kstk, state)
	} else {
		v := alHead(args)
		if symbolp(v) {
			vn := alStr(v)
			hit := xaAvlGet(vn, xaUqEnvVars(env))
			_pchk := xaBorpChkSetq(vn, hit, kstk)
			if ((xaUqEnvAdepth(env) > 0) && ((hit == nil) || (nth(2, alTail(hit)) < xaUqEnvAdepth(env)))) {
				panic("with-arena forbids mutating outer/global state")
			} else if ((!(hit == nil)) && alTruthy(xaBorSlotP(nth(0, alTail(hit))))) {
				return xaBorErrSlot(vn, nth(0, alTail(hit)), "be assigned")
			} else if ((!(hit == nil)) && (!(nth(0, alTail(hit)) == nil))) {
				panic(alCat("Uniqueness error: cannot assign to unique variable ", vn))
			} else if pairp(alTail(args)) {
				return xaUqEval(
					nth(1, args),
					nil,
					env,
					dead,
					uid,
					alCons([]any{alSym("drop-shared"), env, alSym("setq")}, kstk),
					state,
				)
			} else {
				return xaUqCont(alSym("shared"), dead, uid, kstk, state)
			}
		} else if pairp(alTail(args)) {
			return xaUqEval(
				nth(1, args),
				nil,
				env,
				dead,
				uid,
				alCons([]any{alSym("drop-shared"), env, alSym("setq")}, kstk),
				state,
			)
		} else {
			return xaUqCont(alSym("shared"), dead, uid, kstk, state)
		}
	}
}

// Evaluates call arguments left-to-right in the uniqueness checker, validating each `!T` parameter slot via `call-arg`;
// a bare symbol lent to a `&` borrow slot is read in borrow mode, so a lent `!T` variable stays owned.
func xaUqEvalFnArgs(args any, idx any, pu any, fname any, env any, dead any, uid any, kstk any, state any) any {
	if (args == nil) {
		return xaUqCont(alSym("shared"), dead, uid, kstk, state)
	} else {
		pt := func() any { if (pu == nil) { return nil }; return alHead(pu) }()
		rpu := func() any { if (pu == nil) { return nil }; return alTail(pu) }()
		a0 := func() any { if alTruthy(xaBorSlotP(pt)) { return alHead(xaNtUnprojArgs([]any{alHead(args)}, xaNthSafe(4, state), xaUqEnvVars(env), nil)) }; return alHead(args) }()
		return xaUqEval(
			a0,
			alAnd(xaBorSlotP(pt), func() any { return symbolp(a0) }),
			env,
			dead,
			uid,
			alCons([]any{alSym("call-arg"), pt, alTail(args), (idx + 1), rpu, fname, env}, kstk),
			state,
		)
	}
}

// Collects `(vuid . var-name)` pairs for every bare-symbol `!T` argument borrowed by a call so sibling args cannot consume them.
func xaUqCollectRoBorrows(args any, env any, acc any) any {
	if (args == nil) {
		return acc
	} else {
		a0 := alHead(args)
		if symbolp(a0) {
			nm := alStr(a0)
			hit := xaAvlGet(nm, xaUqEnvVars(env))
			if ((!(hit == nil)) && (!(nth(0, alTail(hit)) == nil))) {
				return xaUqCollectRoBorrows(alTail(args), env, alCons(alCons(nth(3, alTail(hit)), nm), acc))
			} else {
				return xaUqCollectRoBorrows(alTail(args), env, acc)
			}
		} else {
			return xaUqCollectRoBorrows(alTail(args), env, acc)
		}
	}
}

// Verifies that no `!T` variable borrowed by an earlier argument of a call was consumed by a later sibling argument.
func xaUqCheckBorrows(borrows any, dead any) any {
	if (borrows == nil) {
		return true
	} else {
		b := alHead(borrows)
		if alTruthy(xaUqDeadHasP(alHead(b), dead)) {
			panic(alCat("Uniqueness error: cannot consume borrowed unique variable ", alCat(alTail(b), " in sibling argument")))
		} else {
			return xaUqCheckBorrows(alTail(borrows), dead)
		}
	}
}

// Evaluates read-only builtin arguments, borrowing bare-symbol `!T` variables while rejecting consumption in sibling args.
func xaUqEvalRoArgsLoop(args any, env any, dead any, uid any, kstk any, state any) any {
	if (args == nil) {
		return xaUqCont(alSym("shared"), dead, uid, kstk, state)
	} else {
		a0 := alHead(args)
		return xaUqEval(
			a0,
			symbolp(a0),
			env,
			dead,
			uid,
			alCons([]any{alSym("ro-arg"), alTail(args), env}, kstk),
			state,
		)
	}
}

// Entry point for read-only builtin argument evaluation that guards all borrowed `!T` symbols against sibling consumption.
func xaUqEvalRoArgs(args0 any, env any, dead any, uid any, kstk any, state any) any {
	args := xaNtUnprojArgs(args0, xaNthSafe(4, state), xaUqEnvVars(env), nil)
	bs := xaUqCollectRoBorrows(args, env, nil)
	return xaUqEvalRoArgsLoop(
		args,
		env,
		dead,
		uid,
		func() any { if (bs == nil) { return kstk }; return alCons([]any{alSym("chk-borrows"), bs}, kstk) }(),
		state,
	)
}

// Evaluates `(vec-push v x)`: borrows only the receiver `v` read-only (a newtype field projection `(buf-val b)`
// borrows its owner `b`), treats the pushed element `x` as a storing position (rejecting `&T` borrows and consuming
// `!T` owners), guards `v` against sibling consumption, and returns fresh.
func xaUqEvalVecPush(bhn any, args any, env any, dead any, uid any, kstk any, state any) any {
	roArg := xaNtUnprojArgs([]any{nth(0, args)}, xaNthSafe(4, state), xaUqEnvVars(env), nil)
	bs := xaUqCollectRoBorrows(roArg, env, nil)
	rbase := xaUqVecxResBase(args, env)
	k1 := alCons([]any{alSym("ret-fresh"), rbase}, kstk)
	k2 := func() any { if (bs == nil) { return k1 }; return alCons([]any{alSym("chk-borrows"), bs}, k1) }()
	return xaUqEvalRoArgsLoop(
		roArg,
		env,
		dead,
		uid,
		alCons([]any{alSym("call-arg"), nil, []any{nth(1, args)}, 1, nil, bhn, env}, k2),
		state,
	)
}

// Call dispatcher for the uniqueness checker handling parallel ops, user fns with `!T` params/returns,
// read-only borrows, updaters, and fresh constructors.
func xaUqEvalCall(hn any, args any, borrowP any, env any, dead any, uid any, kstk any, state any) any {
	if (alTruthy(xaNtCastHeadP(hn)) && pairp(alTail(args))) {
		return xaUqEval(nth(1, args), borrowP, env, dead, uid, kstk, state)
	} else if alEqual(hn, "__xa_par_vec") {
		return xaUqEvalFnArgs(
			args,
			0,
			nil,
			hn,
			env,
			dead,
			uid,
			alCons([]any{alSym("ret-fresh"), "vec"}, kstk),
			state,
		)
	} else if alEqual(hn, "__xa_par_ref") {
		if alEqual(xaListLen(args), 2) {
			return xaUqEvalRoArgs(args, env, dead, uid, kstk, state)
		} else {
			return xaUqEvalFnArgs(
				args,
				0,
				nil,
				hn,
				env,
				dead,
				uid,
				alCons([]any{alSym("ret-shared")}, kstk),
				state,
			)
		}
	} else if (alEqual(hn, "__xa_par_run") && alTruthy(xaBorpShapeP(args))) {
		return xaBorpEval(args, env, dead, uid, kstk, state)
	} else if (alEqual(hn, "__xa_par_run") || alEqual(hn, "__xa_future")) {
		return xaUqEvalFnArgs(
			args,
			0,
			nil,
			hn,
			env,
			dead,
			uid,
			alCons([]any{alSym("ret-shared")}, kstk),
			state,
		)
	} else {
		isBi := xaBiAliasP(hn)
		bhn := func() any { if alTruthy(isBi) { return xaBiName(hn) }; return hn }()
		vars := xaUqEnvVars(env)
		funs := nth(0, state)
		if ((isBi == nil) && (!(xaSbHasP(hn, vars) == nil))) {
			_chk := xaUqSymReadableEnt(hn, nil, env, dead)
			return xaUqEvalFnArgs(
				args,
				0,
				nil,
				bhn,
				env,
				dead,
				uid,
				alCons([]any{alSym("ret-shared")}, kstk),
				state,
			)
		} else {
			stypes := xaNthSafe(4, state)
			if ((alEqual(bhn, "map-get-or") || alEqual(bhn, "get-or") || alEqual(bhn, "vec-get-or")) &&
				alEqual(xaListLen(args), 3) &&
				(alTruthy(isBi) || (stypes == nil) || (xaSbGetVal(alCat(" ?user_std:", bhn), stypes) == nil))) {
				roPair := alCons(alHead(xaNtUnprojArgs([]any{nth(0, args)}, stypes, vars, nil)), []any{nth(1, args)})
				bs := xaUqCollectRoBorrows(roPair, env, nil)
				k1 := alCons([]any{alSym("ret-shared")}, kstk)
				k2 := func() any { if (bs == nil) { return k1 }; return alCons([]any{alSym("chk-borrows"), bs}, k1) }()
				return xaUqEvalRoArgsLoop(
					roPair,
					env,
					dead,
					uid,
					alCons([]any{alSym("call-arg"), nil, []any{nth(2, args)}, 2, nil, bhn, env}, k2),
					state,
				)
			} else {
				frec := func() any {
					if alTruthy(isBi) {
						return nil
					} else {
						fh0 := xaSbGetVal(hn, funs)
						if (fh0 == nil) {
							return xaSbGetVal(stringDowncase(hn), funs)
						} else {
							return fh0
						}
					}
				}()
				if (!(frec == nil)) {
					utbl := nth(1, state)
					uhit := xaUqUtblGet(hn, utbl)
					pu := func() any { if ((uhit == nil) || (alTail(uhit) == nil)) { return nil }; return alHead(alTail(uhit)) }()
					ru := func() any { if ((uhit == nil) || (alTail(uhit) == nil)) { return nil }; return alTail(alTail(uhit)) }()
					bs := xaBorCollectLent(xaNtUnprojArgs(args, xaNthSafe(4, state), vars, nil), pu, env, nil)
					k1 := alCons([]any{alSym("ret-fn"), ru}, kstk)
					return xaUqEvalFnArgs(
						args,
						0,
						pu,
						hn,
						env,
						dead,
						uid,
						func() any { if (bs == nil) { return k1 }; return alCons([]any{alSym("chk-borrows"), bs}, k1) }(),
						state,
					)
				} else {
					argc := xaListLen(args)
					if (alEqual(bhn, "error") || alEqual(bhn, "__xa_contract_fail")) {
						return xaUqEvalFnArgs(args, 0, nil, bhn, env, dead, uid, alCons([]any{alSym("ret-err")}, kstk), state)
					} else if (alEqual(argc, 2) && alEqual(bhn, "vec-make")) {
						return xaUqEvalFnArgs(
							[]any{alHead(args)},
							0,
							nil,
							bhn,
							env,
							dead,
							uid,
							alCons([]any{alSym("vmk-init"), nth(1, args), env}, kstk),
							state,
						)
					} else if (alEqual(argc, 2) && alEqual(bhn, "vec-push")) {
						return xaUqEvalVecPush(bhn, args, env, dead, uid, kstk, state)
					} else if alTruthy(xaUqApplyVecP(bhn, args, env, state)) {
						return xaUqEvalFnArgs(
							args,
							0,
							nil,
							bhn,
							env,
							dead,
							uid,
							alCons([]any{alSym("ret-fresh"), "vec"}, kstk),
							state,
						)
					} else if ((alEqual(argc, 1) && alTruthy(xaUqRo1argP(bhn))) ||
						(alEqual(argc, 2) && alTruthy(xaUqRo2argP(bhn))) ||
						(alEqual(argc, 3) &&
							alTruthy(xaStrIn(bhn, "u8-vec-find", "__xa_raw_f64_struct_p", "__xa_raw_i64_struct_p"))) ||
						(alEqual(argc, 4) &&
							alTruthy(xaStrIn(
								bhn,
								"crc32c-u8-vec",
								"crc32-ieee-u8-vec",
								"adler32-update",
								"ext-bytes-f32-dot-at",
								"ext-bytes-f32-l2-at",
							))) ||
						(alEqual(argc, 5) &&
							alTruthy(xaStrIn(bhn, "fd-pwrite-u8", "fd-pwrite-u8-slice", "f32-vec-dot-at", "u8-vec-eq-range")))) {
						return xaUqEvalRoArgs(args, env, dead, uid, kstk, state)
					} else if (xaUqRoUpdIdx(bhn, argc) >= 0) {
						return xaUqEvalRoUpd(bhn, args, xaUqRoUpdIdx(bhn, argc), env, dead, uid, kstk, state)
					} else {
						tidx := xaUqUpdTargetIdx(bhn, argc)
						if (tidx >= 0) {
							return xaUqEvalUpd(bhn, args, argc, tidx, env, dead, uid, kstk, state)
						} else {
							fprod := xaUqFreshProdType(bhn, argc)
							if (!(fprod == nil)) {
								rbase := func() any { if alEqual(fprod, "!vecx") { return xaUqVecxResBase(args, env) }; return fprod }()
								if alTruthy(xaUqFreshRoP(bhn, argc)) {
									return xaUqEvalRoArgs(args, env, dead, uid, alCons([]any{alSym("ret-fresh"), rbase}, kstk), state)
								} else {
									return xaUqEvalFnArgs(
										args,
										0,
										nil,
										bhn,
										env,
										dead,
										uid,
										alCons([]any{alSym("ret-fresh"), rbase}, kstk),
										state,
									)
								}
							} else {
								_qchk := func() any { if ((alEqual(bhn, "funcall") || alEqual(bhn, "apply")) && pairp(args)) { return xaUqChkQuoteFn(alHead(args), env, state) }; return true }()
								return xaUqEvalFnArgs(
									args,
									0,
									nil,
									bhn,
									env,
									dead,
									uid,
									alCons([]any{alSym("ret-shared")}, kstk),
									state,
								)
							}
						}
					}
				}
			}
		}
	}
}

// `(apply vec ...)` whose callee is the builtin `vec` (the `__xa_b_vec` alias, or a bare `vec` no local, user
// function or global shadows): rt_b_apply always returns a freshly allocated vector, an empty one included, and the
// spread list's elements are shared values (a list never holds a live `!T` handle), so the result is a fresh `!vec`.
func xaUqApplyVecP(bhn any, args any, env any, state any) any {
	return alAnd(
		alEqual(bhn, "apply"),
		func() any {
			return alAnd(
				pairp(args),
				func() any {
					return alAnd(
						pairp(alTail(args)),
						func() any {
							return alAnd(
								symbolp(alHead(args)),
								func() any {
									return func() any {
										fnm := alStr(alHead(args))
										return (alEqual(fnm, "__xa_b_vec") ||
											(alEqual(fnm, "vec") &&
												(xaSbHasP(fnm, xaUqEnvVars(env)) == nil) &&
												(xaSbGetVal(fnm, nth(0, state)) == nil) &&
												(xaSbHasP(fnm, nth(2, state)) == nil)))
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

// True when `e` is a direct call of a builtin fresh constructor (`vec`, `vec-make`, `(apply vec ...)`, `make-map`,
// `*-vec-make` ...) no local or user function shadows: a plain-typed fresh value nobody else names, which a
// vec-make fill may share across its slots (each slot then holds a shared, never `!T`, reference).
func xaUqPlainFreshCallP(e any, env any, state any) any {
	return alAnd(
		pairp(e),
		func() any {
			return alAnd(
				symbolp(alHead(e)),
				func() any {
					return alAnd(
						(!(alHead(e) == nil)),
						func() any {
							return func() any {
								hn := alStr(alHead(e))
								bhn := xaBiName(hn)
								args := alTail(e)
								argc := xaListLen(args)
								return alAnd(
									alOr(
										xaBiAliasP(hn),
										func() any {
											return ((xaSbHasP(hn, xaUqEnvVars(env)) == nil) && (xaSbGetVal(hn, nth(0, state)) == nil))
										},
									),
									func() any {
										return alOr(
											(!(xaUqFreshProdType(bhn, argc) == nil)),
											func() any {
												return alOr(
													(alEqual(argc, 2) && alEqual(bhn, "vec-make")),
													func() any {
														return xaUqApplyVecP(bhn, args, env, state)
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
}

// `vec-make` continuations: after the count, evaluate the fill (`vmk-init`), then reject a fill of `!T` type (a
// unique variable, an update of one or a `-> !T` call), since every one of the n slots would alias that unique
// handle, and return a fresh `!vec` (`vmk-chk`). A direct builtin fresh-constructor fill stays allowed.
func xaUqContVmk(kind any, fr any, val any, dead any, uid any, rem any, state any) any {
	if alEq(kind, alSym("vmk-init")) {
		c := xaUqConsumeAny(val, nth(2, fr), dead, nth(3, state))
		plain := xaUqPlainFreshCallP(nth(1, fr), nth(2, fr), state)
		return xaUqEval(
			nth(1, fr),
			nil,
			nth(2, fr),
			alTail(c),
			uid,
			alCons([]any{alSym("vmk-chk"), nth(2, fr), plain}, rem),
			state,
		)
	} else if alTruthy(xaBorValP(val)) {
		return xaBorErr(val, "be stored in vec-make")
	} else if (pairp(val) &&
		(alEq(alHead(val), alSym("uvar")) ||
			(alEq(alHead(val), alSym("ufresh")) && (nth(2, fr) == nil)))) {
		panic(alCat("Uniqueness error: vec-make cannot replicate unique value !", alCat(alStr(nth(1, val)), " into every slot")))
	} else {
		c := xaUqConsumeAny(val, nth(1, fr), dead, nth(3, state))
		return xaUqCont([]any{alSym("ufresh"), "vec"}, alTail(c), uid, rem, state)
	}
}

// Evaluates in-place container updaters (`*-vec-set`, `f64-vec-axpy`, `map-put`, `map-del`, `put`),
// consuming the target and propagating `'ufresh`.
func xaUqEvalUpd(hn any, args any, argc any, tidx any, env any, dead any, uid any, kstk any, state any) any {
	targ := nth(tidx, args)
	if symbolp(targ) {
		_fchk := xaUqChkFnVal(targ, env, state)
		_alive := xaUqSymReadableEnt(alStr(targ), nil, env, dead)
		_bchk := func() any { if alTruthy(xaBorValP(_alive)) { return xaBorErr(_alive, alCat("be updated by ", hn)) }; return true }()
		if alEqual(hn, "f64-vec-axpy") {
			return xaUqEval(
				nth(0, args),
				nil,
				env,
				dead,
				uid,
				alCons([]any{alSym("upd-sym-axpy"), targ, nth(1, args), env}, kstk),
				state,
			)
		} else {
			return xaUqEvalFnArgs(
				alTail(args),
				0,
				nil,
				hn,
				env,
				dead,
				uid,
				alCons([]any{alSym("upd-sym-finish"), hn, targ, env}, kstk),
				state,
			)
		}
	} else if alEqual(hn, "f64-vec-axpy") {
		return xaUqEval(
			nth(0, args),
			nil,
			env,
			dead,
			uid,
			alCons([]any{alSym("upd-cmpd-axpy"), nth(1, args), nth(2, args), env}, kstk),
			state,
		)
	} else {
		return xaUqEval(
			alHead(args),
			nil,
			env,
			dead,
			uid,
			alCons([]any{alSym("upd-cmpd-target"), hn, alTail(args), env}, kstk),
			state,
		)
	}
}

// Primary continuation handler for `xa-uq-eval` managing sequences, `__xa_uniq` casts, `let`/`let*`,
// `mv-let`, `lambda`, and loops.
func xaUqCont(val any, dead any, uid any, kstk any, state any) any {
	if (kstk == nil) {
		return []any{val, dead, uid}
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEq(kind, alSym("seq")) {
			c := xaUqConsumeAny(val, nth(2, fr), dead, nth(3, state))
			return xaUqEvalSeq(nth(1, fr), nth(2, fr), alTail(c), uid, rem, state)
		} else if alEq(kind, alSym("uniq-cast")) {
			ubase := nth(1, fr)
			msg := alCat("Uniqueness error: non-unique value bound to !", ubase)
			_bchk := func() any { if alTruthy(xaBorValP(val)) { return xaBorErr(val, alCat("be bound to the unique binder ", xaBorCastBinder(rem))) }; return true }()
			c := xaUqConsumeToUniq(val, ubase, msg, nth(2, fr), dead)
			return xaUqCont(alHead(c), alTail(c), uid, rem, state)
		} else if alEq(kind, alSym("let-bnd")) {
			b0 := nth(1, fr)
			done := nth(2, fr)
			btodo := nth(3, fr)
			body := nth(4, fr)
			env := nth(5, fr)
			c := xaUqConsumeAny(val, env, dead, nth(3, state))
			vn := alStr(xaMacBndVar(b0))
			rhs := nth(1, b0)
			isuniq := (pairp(rhs) && symbolp(alHead(rhs)) && alEqual(alStr(alHead(rhs)), "__xa_uniq"))
			ubase := func() any { if alTruthy(isuniq) { return alHead(alTail(rhs)) }; return nil }()
			ndone := alCons([]any{
				vn,
				func() any { if alTruthy(xaBorValP(val)) { return xaBorAliasSlot(val) }; return ubase }(),
			}, done)
			if (btodo == nil) {
				pr := xaUqBindLetList(reverse(ndone), xaUqEnvVars(env), xaUqEnvLdepth(env), xaUqEnvAdepth(env), uid)
				return xaUqEvalSeq(body, xaUqEnvSetVars(env, alHead(pr)), alTail(c), alTail(pr), rem, state)
			} else {
				bn := alHead(btodo)
				return xaUqEval(
					nth(1, bn),
					nil,
					env,
					alTail(c),
					uid,
					alCons([]any{alSym("let-bnd"), bn, ndone, alTail(btodo), body, env}, rem),
					state,
				)
			}
		} else if alEq(kind, alSym("letstar-bnd")) {
			b0 := nth(1, fr)
			btodo := nth(2, fr)
			body := nth(3, fr)
			env := nth(4, fr)
			c := xaUqConsumeAny(val, env, dead, nth(3, state))
			vn := alStr(xaMacBndVar(b0))
			rhs := nth(1, b0)
			ubase := func() any { if (pairp(rhs) && symbolp(alHead(rhs)) && alEqual(alStr(alHead(rhs)), "__xa_uniq")) { return alHead(alTail(rhs)) }; return nil }()
			ent := []any{
				func() any { if alTruthy(xaBorValP(val)) { return xaBorAliasSlot(val) }; return ubase }(),
				xaUqEnvLdepth(env),
				xaUqEnvAdepth(env),
				uid,
			}
			nenv := xaUqEnvSetVars(env, xaAvlPut(vn, ent, xaUqEnvVars(env)))
			return xaUqEvalLetstar(btodo, body, nenv, alTail(c), (uid + 1), rem, state)
		} else if alEq(kind, alSym("mvlet")) {
			env := nth(3, fr)
			c := xaUqConsumeAny(val, env, dead, nth(3, state))
			pnames := xaPureParamNames(nth(1, fr), nil)
			pr := func() any {
				if alTruthy(xaBorValP(val)) {
					return xaBorBindAliasList(
						pnames,
						xaUqEnvVars(env),
						xaUqEnvLdepth(env),
						xaUqEnvAdepth(env),
						uid,
						xaBorAliasSlot(val),
					)
				} else {
					return xaUqBindSharedList(pnames, xaUqEnvVars(env), xaUqEnvLdepth(env), xaUqEnvAdepth(env), uid)
				}
			}()
			return xaUqEvalSeq(nth(2, fr), xaUqEnvSetVars(env, alHead(pr)), alTail(c), alTail(pr), rem, state)
		} else if alEq(kind, alSym("lambda-done")) {
			return xaUqCont(alSym("shared"), dead, uid, rem, state)
		} else if alEq(kind, alSym("while-body")) {
			wenv := nth(2, fr)
			c := xaUqConsumeAny(val, wenv, dead, nth(3, state))
			return xaUqEvalSeq(
				nth(1, fr),
				wenv,
				alTail(c),
				uid,
				alCons([]any{alSym("drop-shared"), wenv}, rem),
				state,
			)
		} else if alEq(kind, alSym("par-branch")) {
			return xaBorpCont(fr, val, dead, uid, rem, state)
		} else if alEq(kind, alSym("drop-shared")) {
			c := xaUqConsumeAny(val, nth(1, fr), dead, nth(3, state))
			return xaUqCont(xaBorDrop(val, xaNthSafe(2, fr)), alTail(c), uid, rem, state)
		} else {
			return xaUqCont2(kind, fr, val, dead, uid, rem, state)
		}
	}
}

// Branch continuation handler for `xa-uq-eval` joining consumed uid sets and ownership tokens across `if`,
// `cond`, and `case` arms.
func xaUqCont2(kind any, fr any, val any, dead any, uid any, rem any, state any) any {
	if alEq(kind, alSym("if-thn")) {
		env := nth(4, fr)
		c := xaUqConsumeAny(val, env, dead, nth(3, state))
		predead := alTail(c)
		return xaUqEval(
			nth(1, fr),
			nil,
			env,
			predead,
			uid,
			alCons([]any{alSym("if-els"), nth(2, fr), nth(3, fr), predead, env}, rem),
			state,
		)
	} else if alEq(kind, alSym("if-els")) {
		env := nth(4, fr)
		c := xaUqConsumeAny(val, env, dead, nth(3, state))
		predead := nth(3, fr)
		if alTruthy(nth(2, fr)) {
			return xaUqEval(
				nth(1, fr),
				nil,
				env,
				predead,
				uid,
				alCons([]any{alSym("if-done"), alHead(c), alTail(c), predead, env}, rem),
				state,
			)
		} else {
			return xaUqCont(xaUqJoinVals(alHead(c), alSym("shared")), alTail(c), uid, rem, state)
		}
	} else if alEq(kind, alSym("if-done")) {
		env := nth(4, fr)
		c := xaUqConsumeAny(val, env, dead, nth(3, state))
		predead := nth(3, fr)
		jdead := xaUqDeadJoin(alTail(alTail(c)), alTail(predead), nth(2, fr))
		return xaUqCont(xaUqJoinVals(nth(1, fr), alHead(c)), jdead, uid, rem, state)
	} else if alEq(kind, alSym("cond-tst")) {
		cl := nth(1, fr)
		rest := nth(2, fr)
		isdef := nth(3, fr)
		env := nth(4, fr)
		rootuids := nth(5, fr)
		accdead := nth(6, fr)
		accval := nth(7, fr)
		hasb := pairp(alTail(cl))
		ctst := func() any { if alTruthy(hasb) { return alCons(val, dead) }; return xaUqConsumeAny(val, env, dead, nth(3, state)) }()
		ntdead := alTail(ctst)
		if alTruthy(hasb) {
			return xaUqEvalSeq(
				alTail(cl),
				env,
				ntdead,
				uid,
				alCons([]any{alSym("cond-arm"), rest, isdef, ntdead, rootuids, accdead, accval, env}, rem),
				state,
			)
		} else {
			naccdead := func() any { if (accdead == nil) { return ntdead }; return xaUqDeadJoin(alTail(ntdead), rootuids, accdead) }()
			naccval := func() any { if (accdead == nil) { return xaBorTv(val) }; return xaUqJoinVals(accval, xaBorTv(val)) }()
			return xaUqEvalCond(rest, env, ntdead, rootuids, naccdead, naccval, uid, rem, state)
		}
	} else if alEq(kind, alSym("cond-arm")) {
		rest := nth(1, fr)
		isdef := nth(2, fr)
		ntdead := nth(3, fr)
		rootuids := nth(4, fr)
		accdead := nth(5, fr)
		accval := nth(6, fr)
		env := nth(7, fr)
		c := xaUqConsumeAny(val, env, dead, nth(3, state))
		naccdead := func() any { if (accdead == nil) { return alTail(c) }; return xaUqDeadJoin(alTail(alTail(c)), rootuids, accdead) }()
		naccval := func() any { if (accdead == nil) { return alHead(c) }; return xaUqJoinVals(accval, alHead(c)) }()
		if alTruthy(isdef) {
			fdead := xaUqDeadJoin(alTail(ntdead), rootuids, naccdead)
			return xaUqCont(naccval, fdead, uid, rem, state)
		} else {
			return xaUqEvalCond(rest, env, ntdead, rootuids, naccdead, naccval, uid, rem, state)
		}
	} else if alEq(kind, alSym("case-key")) {
		env := nth(2, fr)
		c := xaUqConsumeAny(val, env, dead, nth(3, state))
		return xaUqEvalCaseCls(nth(1, fr), nil, alTail(c), nil, alSym("err"), env, uid, rem, state)
	} else if alEq(kind, alSym("case-cl")) {
		env := nth(6, fr)
		c := xaUqConsumeAny(val, env, dead, nth(3, state))
		predead := nth(3, fr)
		accdead := nth(4, fr)
		accval := nth(5, fr)
		naccdead := func() any { if (accdead == nil) { return alTail(c) }; return xaUqDeadJoin(alTail(alTail(c)), alTail(predead), accdead) }()
		naccval := func() any { if (accdead == nil) { return alHead(c) }; return xaUqJoinVals(accval, alHead(c)) }()
		return xaUqEvalCaseCls(nth(1, fr), nth(2, fr), predead, naccdead, naccval, env, uid, rem, state)
	} else {
		return xaUqCont3(kind, fr, val, dead, uid, rem, state)
	}
}

// Call/short-circuit continuation handler for `xa-uq-eval` managing `and`/`or`, `!T` call arguments,
// borrows, and return-ownership frames.
func xaUqCont3(kind any, fr any, val any, dead any, uid any, rem any, state any) any {
	if alEq(kind, alSym("andor")) {
		isand := nth(1, fr)
		rest := nth(2, fr)
		borrowP := nth(3, fr)
		env := nth(4, fr)
		c := func() any { if alTruthy(isand) { return alCons(val, dead) }; return xaUqConsumeAny(val, env, dead, nth(3, state)) }()
		rem2 := func() any { if ((isand == nil) && alTruthy(xaBorValP(val))) { return alCons([]any{alSym("bor-join"), val}, rem) }; return rem }()
		if (alTail(rest) == nil) {
			return xaUqEval(
				alHead(rest),
				borrowP,
				env,
				alTail(c),
				uid,
				func() any { if alTruthy(borrowP) { return rem2 }; return alCons([]any{alSym("drop-shared"), env, alSym("andor")}, rem2) }(),
				state,
			)
		} else {
			return xaUqEvalAndor(isand, rest, borrowP, env, alTail(c), uid, rem2, state)
		}
	} else if alEq(kind, alSym("call-arg")) {
		pt := nth(1, fr)
		rest := nth(2, fr)
		idx := nth(3, fr)
		rpu := nth(4, fr)
		fname := nth(5, fr)
		env := nth(6, fr)
		_bchk := func() any { if alTruthy(xaBorValP(val)) { return xaBorCallArg(val, pt, idx, fname) }; return true }()
		c := func() any {
			if ((pt == nil) || alTruthy(xaBorSlotP(pt))) {
				return xaUqConsumeAny(val, env, dead, nth(3, state))
			} else {
				emsg := func() any { if alEqual(pt, "!any") { return alCat("Uniqueness error: non-unique value passed to !T param of ", fname) }; return alCat("Uniqueness error: non-unique value passed to !param of ", alCat(fname, alCat(" (expected !", alCat(pt, ")")))) }()
				return xaUqConsumeToUniq(val, pt, emsg, env, dead)
			}
		}()
		return xaUqEvalFnArgs(rest, idx, rpu, fname, env, alTail(c), uid, rem, state)
	} else if alEq(kind, alSym("ro-arg")) {
		rest := nth(1, fr)
		env := nth(2, fr)
		c := xaUqConsumeAny(val, env, dead, nth(3, state))
		return xaUqEvalRoArgsLoop(rest, env, alTail(c), uid, rem, state)
	} else if alEq(kind, alSym("chk-borrows")) {
		_ok := xaUqCheckBorrows(nth(1, fr), dead)
		return xaUqCont(val, dead, uid, rem, state)
	} else if alEq(kind, alSym("ro-upd-target")) {
		return xaUqEval(nth(1, fr), nil, nth(2, fr), dead, uid, rem, state)
	} else if alEq(kind, alSym("ro-upd-done")) {
		_bchk := func() any { if alTruthy(xaBorValP(val)) { return xaBorErr(val, alCat("be updated by ", nth(3, fr))) }; return true }()
		c := xaUqConsumeAny(val, nth(1, fr), dead, nth(3, state))
		wasu := (pairp(alHead(c)) && alEq(alHead(alHead(c)), alSym("ufresh")))
		return xaUqCont(
			func() any { if alTruthy(wasu) { return []any{alSym("ufresh"), nth(2, fr)} }; return alSym("shared") }(),
			alTail(c),
			uid,
			rem,
			state,
		)
	} else if alEq(kind, alSym("ret-shared")) {
		return xaUqCont(alSym("shared"), dead, uid, rem, state)
	} else if alEq(kind, alSym("bor-join")) {
		return xaUqCont(xaUqJoinVals(nth(1, fr), val), dead, uid, rem, state)
	} else if alEq(kind, alSym("ret-err")) {
		return xaUqCont(alSym("err"), dead, uid, rem, state)
	} else if alEq(kind, alSym("ret-fresh")) {
		return xaUqCont([]any{alSym("ufresh"), nth(1, fr)}, dead, uid, rem, state)
	} else if alEq(kind, alSym("ret-fn")) {
		ru := nth(1, fr)
		return xaUqCont(
			func() any { if (ru == nil) { return alSym("shared") }; return []any{alSym("ufresh"), ru} }(),
			dead,
			uid,
			rem,
			state,
		)
	} else {
		return xaUqCont4(kind, fr, val, dead, uid, rem, state)
	}
}

// Updater continuation handler for `xa-uq-eval` completing symbol and compound-target `f64-vec-axpy` and
// `*-set`/`put` ownership transfers. An `f64-vec-axpy` result is always unique: a consumed unique `y` is updated in
// place (`rt_fbip_f64_vec_axpy`), and a shared one is never written, since `rt_b_f64_vec_axpy` (the FBIP routine's
// own fallback too) always returns a freshly allocated vector, an empty one included.
func xaUqCont4(kind any, fr any, val any, dead any, uid any, rem any, state any) any {
	if alEq(kind, alSym("upd-sym-axpy")) {
		targ := nth(1, fr)
		a1 := nth(2, fr)
		env := nth(3, fr)
		c := xaUqConsumeAny(val, env, dead, nth(3, state))
		return xaUqEval(
			a1,
			symbolp(a1),
			env,
			alTail(c),
			uid,
			alCons([]any{alSym("upd-sym-finish"), "f64-vec-axpy", targ, env}, rem),
			state,
		)
	} else if alEq(kind, alSym("upd-sym-finish")) {
		hn := nth(1, fr)
		targ := nth(2, fr)
		env := nth(3, fr)
		cs := func() any { if alEqual(hn, "f64-vec-axpy") { return alCons(val, dead) }; return xaUqConsumeAny(val, env, dead, nth(3, state)) }()
		c1 := xaUqSymReadableEnt(alStr(targ), nil, env, alTail(cs))
		if (pairp(c1) && alEq(alHead(c1), alSym("uvar"))) {
			cu := xaUqConsumeAny(c1, env, alTail(cs), nth(3, state))
			return xaUqCont([]any{alSym("ufresh"), xaUqUpdResultBase(hn, nth(1, c1))}, alTail(cu), uid, rem, state)
		} else if alEqual(hn, "f64-vec-axpy") {
			return xaUqCont([]any{alSym("ufresh"), "f64-vec"}, alTail(cs), uid, rem, state)
		} else {
			return xaUqCont(alSym("shared"), alTail(cs), uid, rem, state)
		}
	} else if alEq(kind, alSym("upd-cmpd-axpy")) {
		a1 := nth(1, fr)
		a2 := nth(2, fr)
		env := nth(3, fr)
		c := xaUqConsumeAny(val, env, dead, nth(3, state))
		bs := xaUqCollectRoBorrows([]any{a1}, env, nil)
		return xaUqEval(
			a1,
			symbolp(a1),
			env,
			alTail(c),
			uid,
			alCons([]any{alSym("upd-cmpd-axpy2"), a2, env, bs}, rem),
			state,
		)
	} else if alEq(kind, alSym("upd-cmpd-axpy2")) {
		env := nth(2, fr)
		bs := nth(3, fr)
		c := xaUqConsumeAny(val, env, dead, nth(3, state))
		k3 := alCons([]any{alSym("upd-cmpd-axpy3"), env}, rem)
		return xaUqEval(
			nth(1, fr),
			nil,
			env,
			alTail(c),
			uid,
			func() any { if (bs == nil) { return k3 }; return alCons([]any{alSym("chk-borrows"), bs}, k3) }(),
			state,
		)
	} else if alEq(kind, alSym("upd-cmpd-axpy3")) {
		c := xaUqConsumeAny(val, nth(1, fr), dead, nth(3, state))
		_bchk := func() any { if alTruthy(xaBorValP(val)) { return xaBorErr(val, "be updated by f64-vec-axpy") }; return true }()
		return xaUqCont([]any{alSym("ufresh"), "f64-vec"}, alTail(c), uid, rem, state)
	} else if alEq(kind, alSym("upd-cmpd-target")) {
		hn := nth(1, fr)
		rest := nth(2, fr)
		env := nth(3, fr)
		_bchk := func() any { if alTruthy(xaBorValP(val)) { return xaBorErr(val, alCat("be updated by ", hn)) }; return true }()
		c := xaUqConsumeAny(val, env, dead, nth(3, state))
		v0 := alHead(c)
		resbase := func() any { if (pairp(v0) && alEq(alHead(v0), alSym("ufresh"))) { return xaUqUpdResultBase(hn, nth(1, v0)) }; return nil }()
		return xaUqEvalFnArgs(
			rest,
			0,
			nil,
			hn,
			env,
			alTail(c),
			uid,
			alCons([]any{alSym("upd-cmpd-done"), resbase}, rem),
			state,
		)
	} else if (alEq(kind, alSym("vmk-init")) || alEq(kind, alSym("vmk-chk"))) {
		return xaUqContVmk(kind, fr, val, dead, uid, rem, state)
	} else {
		resbase := nth(1, fr)
		return xaUqCont(
			func() any { if (resbase == nil) { return alSym("shared") }; return []any{alSym("ufresh"), resbase} }(),
			dead,
			uid,
			rem,
			state,
		)
	}
}

// Binds all parallel `let` variables (shared or `!T`) into `vars` with fresh monotonic uids.
func xaUqBindLetList(pairs any, vars any, ld any, ad any, uid any) any {
	if (pairs == nil) {
		return alCons(vars, uid)
	} else {
		p := alHead(pairs)
		vn := nth(0, p)
		ub := nth(1, p)
		ent := []any{ub, ld, ad, uid}
		return xaUqBindLetList(alTail(pairs), xaAvlPut(vn, ent, vars), ld, ad, (uid + 1))
	}
}

// Checks whether a function name in `utbl` declares at least one `!unique` parameter.
func xaUqFnHasUparamP(nm any, utbl any) any {
	uhit := xaUqUtblGet(nm, utbl)
	return alAnd(
		(!(uhit == nil)),
		func() any {
			return alAnd((!(alTail(uhit) == nil)), func() any { return xaUqAnyNonnullP(alHead(alTail(uhit))) })
		},
	)
}

// Inserts `nm` and its lowercased spelling into the `(sym-map . low-map)` lookup pair for `!unique`-param functions.
func xaUqUpsetAdd(nm any, sm any, lm any) any {
	low := stringDowncase(nm)
	sm1 := alPut(sm, alSym(nm), true)
	sm2 := func() any { if alEqual(low, nm) { return sm1 }; return alPut(sm1, alSym(low), true) }()
	return alCons(sm2, alPut(lm, low, true))
}

// Builds the `(sym-map . low-map)` pair from an explicit list of candidate `!unique`-param function names.
func xaUqUpsetFromList(fns any, utbl any, sm any, lm any) any {
	if (fns == nil) {
		if (alLen(sm) == 0) {
			return nil
		} else {
			return alCons(sm, lm)
		}
	} else {
		fn := alHead(fns)
		if alTruthy(xaUqFnHasUparamP(fn, utbl)) {
			pr := xaUqUpsetAdd(fn, sm, lm)
			return xaUqUpsetFromList(alTail(fns), utbl, alHead(pr), alTail(pr))
		} else {
			return xaUqUpsetFromList(alTail(fns), utbl, sm, lm)
		}
	}
}

// Fallback builder scanning all non-metadata keys of `utbl` for `!unique`-param functions.
func xaUqUpsetFromKeys(ks any, utbl any, sm any, lm any) any {
	if (ks == nil) {
		if (alLen(sm) == 0) {
			return nil
		} else {
			return alCons(sm, lm)
		}
	} else {
		k := alHead(ks)
		if (stringp(k) &&
			(!((alLen(k) >= 2) && alTruthy(stringEqAt(k, 0, " ?")))) &&
			alTruthy(xaUqFnHasUparamP(k, utbl))) {
			pr := xaUqUpsetAdd(k, sm, lm)
			return xaUqUpsetFromKeys(alTail(ks), utbl, alHead(pr), alTail(pr))
		} else {
			return xaUqUpsetFromKeys(alTail(ks), utbl, sm, lm)
		}
	}
}

// Builds the module's `(sym-map . low-map)` of `!unique`-param functions (or `nil` when none exist).
func xaUqBuildUpset(utbl any) any {
	if (utbl == nil) {
		return nil
	} else if alTruthy(xaSbHasP(" ?saw_fnmeta", utbl)) {
		return xaUqUpsetFromList(xaSbGetVal(" ?uq_pfns", utbl), utbl, map[any]any{}, map[any]any{})
	} else {
		return xaUqUpsetFromKeys(mapKeys(utbl), utbl, map[any]any{}, map[any]any{})
	}
}

// Tests whether symbol `a` matches any `!unique`-param function name (exact or case-folded).
func xaUqSymInUpsetP(a any, sm any, lm any) any {
	if alHas(sm, a) {
		return true
	} else {
		s := alStr(a)
		n := alLen(s)
		return alAnd(xaStrHasUpperP(s, 0, n), func() any { return alHas(lm, stringDowncase(s)) })
	}
}

// Spine-walking step testing whether any symbol in a non-datum expression list mentions a `!unique`-param function.
func xaUqMentionsSpine(e any, stk any, sm any, lm any) any {
	if pairp(e) {
		a := alHead(e)
		if pairp(a) {
			return xaUqMentionsSpine(alTail(e), alCons(a, stk), sm, lm)
		} else if symbolp(a) {
			if alTruthy(xaUqSymInUpsetP(a, sm, lm)) {
				return true
			} else {
				return xaUqMentionsSpine(alTail(e), stk, sm, lm)
			}
		} else {
			return xaUqMentionsSpine(alTail(e), stk, sm, lm)
		}
	} else if (symbolp(e) && alTruthy(xaUqSymInUpsetP(e, sm, lm))) {
		return true
	} else {
		return xaUqMentionsLoop(stk, sm, lm)
	}
}

// Explicit-stack scan testing whether an expression list mentions any `!unique`-param function (including `(quote f)`).
func xaUqMentionsLoop(stk any, sm any, lm any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		if (pairp(e) == nil) {
			if (symbolp(e) && alTruthy(xaUqSymInUpsetP(e, sm, lm))) {
				return true
			} else {
				return xaUqMentionsLoop(alTail(stk), sm, lm)
			}
		} else if alEq(alHead(e), alSym("quote")) {
			if (pairp(alTail(e)) &&
				symbolp(alHead(alTail(e))) &&
				alTruthy(xaUqSymInUpsetP(alHead(alTail(e)), sm, lm))) {
				return true
			} else {
				return xaUqMentionsLoop(alTail(stk), sm, lm)
			}
		} else if alEq(alHead(e), alSym("__xa_vec_lit")) {
			return xaUqMentionsLoop(alTail(stk), sm, lm)
		} else {
			return xaUqMentionsSpine(e, alTail(stk), sm, lm)
		}
	}
}

// Runs affine/linear uniqueness and `with-arena` purity checking on a slice of function names, skipping functions
// proven free of `!unique` signatures, `with-arena`/`__xa_uniq`/unique lambdas, and `!unique`-param references.
func xaUqCheckFunsFast(names any, funs any, utbl any, globs any, stypes any, sawHasu any, hasuMap any, upset any) any {
	if (names == nil) {
		return true
	} else {
		fn := alHead(names)
		frec := xaSbGetVal(fn, funs)
		if ((frec == nil) || (nth(3, frec) == nil)) {
			return xaUqCheckFunsFast(alTail(names), funs, utbl, globs, stypes, sawHasu, hasuMap, upset)
		} else {
			params := nth(2, frec)
			body := nth(3, frec)
			uhit := xaUqUtblGet(fn, utbl)
			pu := func() any { if ((uhit == nil) || (alTail(uhit) == nil)) { return nil }; return alHead(alTail(uhit)) }()
			ru := func() any { if ((uhit == nil) || (alTail(uhit) == nil)) { return nil }; return alTail(alTail(uhit)) }()
			need := alOr(
				(!(pu == nil)),
				func() any {
					return alOr(
						(!(ru == nil)),
						func() any {
							return alOr(
								func() any { if alTruthy(sawHasu) { return ((!(hasuMap == nil)) && alHas(hasuMap, fn)) }; return xaUqScanExprsP(body) }(),
								func() any {
									return alAnd(
										(!(upset == nil)),
										func() any {
											return xaUqMentionsLoop(body, alHead(upset), alTail(upset))
										},
									)
								},
							)
						},
					)
				},
			)
			if (need == nil) {
				return xaUqCheckFunsFast(alTail(names), funs, utbl, globs, stypes, sawHasu, hasuMap, upset)
			} else {
				bp := xaUqBindParams(params, xaBorEnvPu(pu, fn, nil), nil, 1)
				env0 := []any{alHead(bp), 0, 0, 0}
				res := xaUqEvalSeq(body, env0, alCons(nil, nil), alTail(bp), nil, []any{funs, utbl, globs, fn, stypes})
				_bret := func() any { if alTruthy(xaBorValP(nth(0, res))) { return xaBorErr(nth(0, res), "be returned") }; return true }()
				_rchk := func() any {
					if (ru == nil) {
						return true
					} else {
						return xaUqConsumeToUniq(
							nth(0, res),
							ru,
							alCat("Uniqueness error in ", alCat(fn, alCat(": return must be unique !", ru))),
							env0,
							nth(1, res),
						)
					}
				}()
				return xaUqCheckFunsFast(alTail(names), funs, utbl, globs, stypes, sawHasu, hasuMap, upset)
			}
		}
	}
}

// `pmap-vec` worker entry checking uniqueness over one slice of functions (returns `t` or raises on first error).
func xaUqCheckChunkWorker(task any) any {
	return xaUqCheckFunsFast(
		alAt(task, 0),
		alAt(task, 1),
		alAt(task, 2),
		alAt(task, 3),
		alAt(task, 4),
		alAt(task, 5),
		alAt(task, 6),
		alAt(task, 7),
	)
}

// Builds the vector of chunk tasks for parallel `xa-uq-check-funs-par`.
func xaUqMkCheckTasks(chunks any, funs any, utbl any, globs any, stypes any, sawHasu any, hasuMap any, upset any, acc any) any {
	if (chunks == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaUqMkCheckTasks(
			alTail(chunks),
			funs,
			utbl,
			globs,
			stypes,
			sawHasu,
			hasuMap,
			upset,
			alCons([]any{alHead(chunks), funs, utbl, globs, stypes, sawHasu, hasuMap, upset}, acc),
		)
	}
}

// Runs uniqueness checking across `names`, parallelizing via `pmap-vec` only for large modules (>=1024 non-sandbox
// functions) so smaller compiles never pay an early multicore promotion barrier.
func xaUqCheckFunsPar(names any, funs any, utbl any, globs any, stypes any, sb any) any {
	sawHasu := xaSbHasP(" ?saw_uq_hasu", utbl)
	sawMent := xaSbHasP(" ?saw_uq_mentions", utbl)
	hasuMap := func() any { if alTruthy(sawHasu) { return xaSbGetVal(" ?uq_hasu_funs", utbl) }; return nil }()
	upset := func() any { if alTruthy(sawMent) { return nil }; return xaUqBuildUpset(utbl) }()
	n := xaListLen(names)
	if ((sb == nil) && (!(upset == nil)) && (n >= 1024)) {
		nw := 8
		chunks := xaO2SplitNamesLoop(names, nw, alWrap(alDiv(n, nw)), alMod(n, nw), nil)
		tasks := xaUqMkCheckTasks(chunks, funs, utbl, globs, stypes, sawHasu, hasuMap, upset, nil)
		_rv := pmapVec(xaUqCheckChunkWorker, tasks)
		return true
	} else {
		return xaUqCheckFunsFast(names, funs, utbl, globs, stypes, sawHasu, hasuMap, upset)
	}
}

// Runs affine/linear uniqueness and `with-arena` purity checking on every function body, verifying `!T`
// return annotations.
func xaUqCheckFunsLoop(names any, funs any, utbl any, globs any, stypes any) any {
	return xaUqCheckFunsPar(names, funs, utbl, globs, stypes, true)
}

// Runs affine/linear uniqueness and `with-arena` purity checking across top-level expressions.
func xaUqCheckTopsLoop(tops any, funs any, utbl any, globs any, stypes any, dead any, uid any) any {
	if (tops == nil) {
		return true
	} else {
		e := alHead(tops)
		res := xaUqEval(
			e,
			nil,
			[]any{nil, 0, 0, 0},
			dead,
			uid,
			nil,
			[]any{funs, utbl, globs, "<top-level>", stypes},
		)
		c := xaUqConsumeAny(nth(0, res), []any{nil, 0, 0, 0}, nth(1, res), "<top-level>")
		return xaUqCheckTopsLoop(alTail(tops), funs, utbl, globs, stypes, alTail(c), nth(2, res))
	}
}

// Decodes an external `.xao2` ` ?xu <fn>` bitmask into a parameter-uniqueness list (`"!any"` for set bits).
func xaUqMaskToPu(umask any, idx any, ar any, acc any) any {
	if (idx >= ar) {
		return reverse(acc)
	} else {
		isU := func() any { if (idx < 60) { return (!(alEqual((umask & alWrap(alShl(1, idx))), 0))) }; return nil }()
		return xaUqMaskToPu(
			umask,
			(idx + 1),
			ar,
			alCons(func() any { if alTruthy(isU) { return "!any" }; return nil }(), acc),
		)
	}
}

// Populates `utbl` with external `.xao2` ` ?xu <fn>` uniqueness parameter masks so cross-module calls
// enforce `!T` ownership.
func xaUqBuildTblLoop(ks any, globs any, funs any, utbl any) any {
	if (ks == nil) {
		return utbl
	} else {
		k := alHead(ks)
		if ((alLen(k) >= 6) && alTruthy(stringEqAt(k, 0, " ?xu "))) {
			nm := alSub(k, 5, alLen(k))
			vhit := xaSbGet(k, globs)
			umask := func() any { if (vhit == nil) { return 0 }; return alTail(vhit) }()
			if (numberp(umask) && (umask > 0)) {
				fhit := xaSbGet(nm, funs)
				if ((!(fhit == nil)) && (xaSbHasP(nm, utbl) == nil)) {
					ar := nth(1, alTail(fhit))
					if (ar > 0) {
						pu := xaUqMaskToPu(umask, 0, ar, nil)
						ut1 := xaSbPut(" ?has_uniq", true, xaSbPut(nm, alCons(pu, nil), utbl))
						ut2 := func() any { if alTruthy(xaSbHasP(" ?saw_fnmeta", ut1)) { return xaSbPut(" ?uq_pfns", alCons(nm, xaSbGetVal(" ?uq_pfns", ut1)), ut1) }; return ut1 }()
						return xaUqBuildTblLoop(alTail(ks), globs, funs, ut2)
					} else {
						return xaUqBuildTblLoop(alTail(ks), globs, funs, utbl)
					}
				} else {
					return xaUqBuildTblLoop(alTail(ks), globs, funs, utbl)
				}
			} else {
				return xaUqBuildTblLoop(alTail(ks), globs, funs, utbl)
			}
		} else {
			return xaUqBuildTblLoop(alTail(ks), globs, funs, utbl)
		}
	}
}

// Augments the module's uniqueness table with external `.xao2` uniqueness metadata from `globs`.
func xaUqBuildTbl(funs any, utbl any, globs any) any {
	if ((globs == nil) || alTruthy(xaSbHasP(" ?no_xu", utbl))) {
		return utbl
	} else {
		ks := mapKeys(globs)
		return xaBorBuildExt(ks, globs, funs, utbl, xaUqBuildTblLoop(ks, globs, funs, utbl))
	}
}

// Fallback scan checking whether any entry in `utbl` holds a non-nil uniqueness signature.
func xaUqUtblAnyNonnilP(ks any, utbl any) any {
	if (ks == nil) {
		return nil
	} else if (!(xaSbGetVal(alHead(ks), utbl) == nil)) {
		return true
	} else {
		return xaUqUtblAnyNonnilP(alTail(ks), utbl)
	}
}

// Fast-path check testing whether the module has any `!T`-annotated function signatures.
func xaUqUtblNonemptyP(utbl any) any {
	if (utbl == nil) {
		return nil
	} else if (alTruthy(xaSbHasP(" ?saw_fnmeta", utbl)) || alTruthy(xaSbHasP(" ?saw_uq_scan", utbl))) {
		return xaSbHasP(" ?has_uniq", utbl)
	} else {
		return xaUqUtblAnyNonnilP(mapKeys(utbl), utbl)
	}
}

// Checks whether a `lambda` parameter list contains any `!T` uniqueness annotation (which triggers
// uniqueness checking to reject it).
func xaUqPsHasUniqP(ps any) any {
	if (pairp(ps) == nil) {
		return nil
	} else {
		p := alHead(ps)
		if (pairp(p) && pairp(alTail(p)) && alTruthy(xaTypeIsUniqueP(nth(1, p)))) {
			return true
		} else {
			return xaUqPsHasUniqP(alTail(ps))
		}
	}
}

// Fast-path scan detecting whether an expression tree uses `__xa_uniq`, `with-arena`, or `!T` lambda params.
func xaUqScanExprsP(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (pairp(e) == nil) {
			return xaUqScanExprsP(rem)
		} else {
			hd := alHead(e)
			args := alTail(e)
			if symbolp(hd) {
				hn := alStr(hd)
				if (alEqual(hn, "with-arena") || alEqual(hn, "vec-make") || alEqual(hn, "__xa_b_vec-make")) {
					return true
				} else if alEqual(hn, "__xa_uniq") {
					if (pairp(args) && (!(alHead(args) == nil))) {
						return true
					} else {
						return xaUqScanExprsP(func() any { if pairp(alTail(args)) { return alCons(nth(1, args), rem) }; return rem }())
					}
				} else if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaUqScanExprsP(rem)
				} else if alEqual(hn, "lambda") {
					if (pairp(args) && alTruthy(xaUqPsHasUniqP(alHead(args)))) {
						return true
					} else {
						lbody := func() any { if pairp(args) { return nth(4, xaParseLambdaHdr(args)) }; return nil }()
						return xaUqScanExprsP(func() any { if pairp(lbody) { return alCons(lbody, rem) }; return rem }())
					}
				} else {
					return xaUqScanExprsP(func() any { if pairp(args) { return alCons(args, rem) }; return rem }())
				}
			} else {
				s1 := func() any { if pairp(args) { return alCons(args, rem) }; return rem }()
				s2 := func() any { if pairp(hd) { return alCons(hd, s1) }; return s1 }()
				return xaUqScanExprsP(s2)
			}
		}
	}
}

// Fast-path scan checking whether any function body in the module requires running the uniqueness/arena checker.
func xaUqScanFunsUsesP(names any, funs any) any {
	if (names == nil) {
		return nil
	} else {
		frec := xaSbGetVal(alHead(names), funs)
		if ((!(frec == nil)) && (!(nth(3, frec) == nil)) && alTruthy(xaUqScanExprsP(nth(3, frec)))) {
			return true
		} else {
			return xaUqScanFunsUsesP(alTail(names), funs)
		}
	}
}

// Top-level uniqueness (`!vec`/`!map`/`!*-vec`) and `with-arena` purity verifier, fast-skipping modules
// with no unique or arena constructs.
func xaCheckUniqueMod(mod any) any {
	_ = "Enforce linear uniqueness (!vec/!map/!*-vec) and with-arena purity across module."
	names := xaCmodXcmfunord(mod)
	funs := xaCmodXcmfuns(mod)
	globs := xaCmodXcmglobs(mod)
	utbl := xaUqBuildTbl(funs, xaCmodUtbl(mod), globs)
	tops := xaCmodXcmtops(mod)
	if ((xaUqUtblNonemptyP(utbl) == nil) &&
		alTruthy(func() any { if alTruthy(xaSbHasP(" ?saw_uq_scan", utbl)) { return (xaSbHasP(" ?has_uniq_use", utbl) == nil) }; return ((xaUqScanFunsUsesP(names, funs) == nil) && (xaUqScanExprsP(tops) == nil)) }())) {
		return mod
	} else {
		tt := xaCmodTyptbl(mod)
		stypes := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
		_ok1 := xaUqCheckFunsPar(names, funs, utbl, globs, stypes, xaCmodSandboxP(mod))
		_ok2 := xaUqCheckTopsLoop(tops, funs, utbl, globs, stypes, alCons(nil, nil), 1)
		return mod
	}
}

// Rest-map entry of a name: `(fixed-count . lambda-p)`, or `nil` when the name is not a variadic callee.
func xaRstlGet(nm any, rmap any) any {
	hit := xaSbGet(nm, rmap)
	if (hit == nil) {
		return nil
	} else {
		return alTail(hit)
	}
}

// Fixed-parameter count of a rest-map entry, or `-1` for a plain or shadowed name.
func xaRstlK(ent any) any {
	if (ent == nil) {
		return -1
	} else {
		return alHead(ent)
	}
}

// Shadows a binder name so a local binding of a variadic function name never packs its call sites.
func xaRstlMask(nm any, rmap any) any {
	return xaSbPut(nm, alCons(-1, nil), rmap)
}

// Shadows one binder spec (bare `x` or typed `(x T)`) in the rest map.
func xaRstlMaskBinder(b any, rmap any) any {
	nm := xaChkBinderName(b)
	if (nm == nil) {
		return rmap
	} else {
		return xaRstlMask(alStr(nm), rmap)
	}
}

// Shadows every binder of a `lambda`, `bind`, or `mv-let` parameter list.
func xaRstlMaskBinders(bs any, rmap any) any {
	if (pairp(bs) == nil) {
		return rmap
	} else {
		return xaRstlMaskBinders(alTail(bs), xaRstlMaskBinder(alHead(bs), rmap))
	}
}

// Drops the `&rest` marker from a parameter list, leaving the rest binder as the final fixed parameter.
func xaRstlStripLoop(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else if alTruthy(xaRestMarkerP(alHead(ps))) {
		return xaRstlStripLoop(alTail(ps), acc)
	} else {
		return xaRstlStripLoop(alTail(ps), alCons(alHead(ps), acc))
	}
}

// Compiled parameter list of a variadic function or lambda: the `&rest` marker names no slot of its own.
func xaRstlStripParams(ps any) any {
	if (xaRestMarkerIdx(ps, 0) < 0) {
		return ps
	} else {
		return xaRstlStripLoop(ps, nil)
	}
}

// Fixed-parameter count a `(lambda ...)` literal declares before `&rest`, or `-1` when it is not variadic.
func xaRstlLamRidx(e any) any {
	if (pairp(e) &&
		alTruthy(xaProperListP(e)) &&
		symbolp(alHead(e)) &&
		alEqual(stringDowncase(alStr(alHead(e))), "lambda") &&
		pairp(alTail(e)) &&
		alTruthy(xaProperListP(nth(1, e)))) {
		return xaRestMarkerIdx(nth(1, e), 0)
	} else {
		return -1
	}
}

// Builds the rest list of one call site: `nil` for no extra arguments, else a shadow-proof `list` call.
func xaRstlPack(xs any) any {
	if (xs == nil) {
		return nil
	} else {
		return alCons(alSym("__xa_b_list"), xs)
	}
}

// Splits a call's argument list after the `k` fixed arguments, returning `(fixed . extra)`.
func xaRstlSplit(args any, k any, acc any) any {
	if ((k <= 0) || (pairp(args) == nil)) {
		return alCons(reverse(acc), args)
	} else {
		return xaRstlSplit(alTail(args), (k - 1), alCons(alHead(args), acc))
	}
}

// Rebuilds a variadic call from its final argument list: `("d" . hd)` is a direct call and
// `("f" hd . callee)` a `funcall`/`apply` head whose callee expression is already rewritten.
func xaRstlRebuild(shape any, args any) any {
	if alEqual(alHead(shape), "d") {
		return alCons(alTail(shape), args)
	} else {
		return alCons(alHead(alTail(shape)), alCons(alTail(alTail(shape)), args))
	}
}

// True when a rewritten `apply` tail is syntactically a proper list, so the lowering can skip the runtime
// check: the shadow-proof `__xa_b_list` the packer emits, a literal `nil`, a `list` call naming the builtin
// (no local binder and no module function or global called `list`, see `xa-rstl-mask-user-builtins`), and
// a quoted proper list are the only shapes proven here.
func xaRstlTailProperP(e any, rmap any) any {
	if (e == nil) {
		return true
	} else if (pairp(e) == nil) {
		return nil
	} else if (xaProperListP(e) == nil) {
		return nil
	} else if (symbolp(alHead(e)) == nil) {
		return nil
	} else {
		hn := stringDowncase(alStr(alHead(e)))
		if alEqual(hn, "__xa_b_list") {
			return true
		} else if alEqual(hn, "quote") {
			return alAnd(pairp(alTail(e)), func() any { return xaProperListP(nth(1, e)) })
		} else if alEqual(hn, "list") {
			return (xaRstlGet("list", rmap) == nil)
		} else {
			return nil
		}
	}
}

// Re-raises `apply`'s own diagnostic for a tail the guard has just proved is not a proper list. The packed
// call shape has no runtime `apply` op left to raise it, so the runtime one is called on a tail that is
// certain to fail, which words the error exactly as the evaluator does. `error` and `str` never run: they
// only give this branch the diverging type the call's result type needs.
func xaRstlApplyRaise() any {
	return []any{
		alSym("__xa_b_error"),
		[]any{
			alSym("__xa_b_str"),
			[]any{alSym("__xa_b_apply"), alSym("__xa_b_list"), alSym("__xa_rest_apply_tail")},
		},
	}
}

// Wraps a lowered `apply` body in the proper-list guard, leaving a statically proven tail untouched.
func xaRstlApplyGuard(body any, proper any) any {
	if alTruthy(proper) {
		return body
	} else {
		return []any{
			alSym("if"),
			[]any{alSym("xa-std-proper-list-p"), alSym("__xa_rest_apply_tail")},
			body,
			xaRstlApplyRaise(),
		}
	}
}

// Rewrites `(apply f a1 ... an L)` when every fixed argument is supplied syntactically: the surplus
// leading arguments are appended in front of `L` to form the packed rest list.
func xaRstlApplyWide(shape any, lead any, k any, tail any) any {
	sp := xaRstlSplit(lead, k, nil)
	extra := alTail(sp)
	rst := func() any { if (extra == nil) { return tail }; return []any{alSym("__xa_b_append"), xaRstlPack(extra), tail} }()
	return xaRstlRebuild(shape, xaAppendFast(alHead(sp), []any{rst}))
}

// Temporary name holding the i-th leading argument of a narrow `apply` rewrite.
func xaRstlTmpSym(i any) any {
	return alSym(alCat("__xa_rest_apply_a", alStr(i)))
}

// Binds each leading `apply` argument to its own temporary, in source order, so hoisting the rest list
// out in front of them cannot reorder their side effects.
func xaRstlApplyBnds(lead any, i any, acc any) any {
	if (pairp(lead) == nil) {
		return reverse(acc)
	} else {
		return xaRstlApplyBnds(alTail(lead), (i + 1), alCons([]any{xaRstlTmpSym(i), alHead(lead)}, acc))
	}
}

// The temporaries standing in for the leading `apply` arguments, in order.
func xaRstlApplyNames(lead any, i any, acc any) any {
	if (pairp(lead) == nil) {
		return reverse(acc)
	} else {
		return xaRstlApplyNames(alTail(lead), (i + 1), alCons(xaRstlTmpSym(i), acc))
	}
}

// Temporary symbol holding the i-th tail cursor (`__xa_rest_apply_tail` for 0, `__xa_rest_apply_t<i>` for i > 0).
func xaRstlTailSym(i any) any {
	if (i == 0) {
		return alSym("__xa_rest_apply_tail")
	} else {
		return alSym(alCat("__xa_rest_apply_t", alStr(i)))
	}
}

// Builds the fixed-argument extractions `(__xa_b_car t_0) ... (__xa_b_car t_{n-1})` from the narrowed tail cursors.
func xaRstlStepCars(i any, n any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaRstlStepCars((i + 1), n, alCons([]any{alSym("__xa_b_car"), xaRstlTailSym(i)}, acc))
	}
}

// Diagnostic for an `apply` whose rest list is too short to cover the callee's fixed parameters, worded
// exactly as the evaluator and the runtime's own arity errors word it, trailing newline included, so an
// `xa-try` sees the same message in every mode. Using the constant count `got` avoids emitting a `len` call
// on an un-narrowed non-list tail inside dead branches.
func xaRstlApplyErrN(shape any, k any, got any) any {
	return []any{
		alSym("__xa_b_error"),
		alCat("Arity mismatch: ", alCat(func() any { if alEqual(alHead(shape), "d") { return alStr(alTail(shape)) }; return "function" }(), alCat(" expects at least ", alCat(alStr(k), alCat(func() any { if alEqual(k, 1) { return " argument, got " }; return " arguments, got " }(), alCat(alStr(got), "\n")))))),
	}
}

// Tail-recursively builds the nested `let` + `pairp` ladder from `i = need - 1` down to `0` so each cursor
// variable is narrowed to `pair` before its `car`/`cdr` and short proper lists report exact constant count `nlead + i`.
func xaRstlApplyShortLoop(shape any, k any, nlead any, i any, acc any) any {
	if (i < 0) {
		return acc
	} else {
		ti := xaRstlTailSym(i)
		chk := []any{
			alSym("if"),
			[]any{alSym("__xa_b_pairp"), ti},
			acc,
			xaRstlApplyErrN(shape, k, (nlead + i)),
		}
		step := func() any { if (i > 0) { return []any{alSym("let"), []any{[]any{ti, []any{alSym("__xa_b_cdr"), xaRstlTailSym((i - 1))}}}, chk} }; return chk }()
		return xaRstlApplyShortLoop(shape, k, nlead, (i - 1), step)
	}
}

// Rewrites `(apply f a1 ... an L)` when `L` still has to supply `need` fixed arguments: temporaries bind
// the leading arguments and then `L`, the proper-list guard rejects a tail `apply` would reject, a nested
// `pairp` ladder narrows each cursor and rejects a short list, and each cursor supplies one fixed argument
// plus the final packed rest list.
func xaRstlApplyNarrow(shape any, lead any, need any, tail any, proper any) any {
	nlead := xaListLen(lead)
	bnds := xaAppendFast(xaRstlApplyBnds(lead, 0, nil), []any{[]any{alSym("__xa_rest_apply_tail"), tail}})
	call := xaRstlRebuild(
		shape,
		xaAppendFast(
			xaRstlApplyNames(lead, 0, nil),
			xaAppendFast(
				xaRstlStepCars(0, need, nil),
				[]any{[]any{alSym("__xa_b_cdr"), xaRstlTailSym((need - 1))}},
			),
		),
	)
	short := xaRstlApplyShortLoop(shape, (nlead + need), nlead, (need - 1), call)
	return []any{alSym("let*"), bnds, xaRstlApplyGuard(short, proper)}
}

// Rewrites one `apply` argument list `(a1 ... an L)` against a variadic callee with `k` fixed parameters.
// A tail that is not statically a proper list is bound to a temporary and checked once before it is
// sliced or forwarded: the packed call shape replaces the runtime `apply` op, so without that check a
// non-list or dotted tail would silently land in the rest slot instead of raising.
func xaRstlMkApply(shape any, args any, k any, rmap any) any {
	n := (xaListLen(args) - 1)
	sp := xaRstlSplit(args, n, nil)
	lead := alHead(sp)
	tl := alHead(alTail(sp))
	proper := xaRstlTailProperP(tl, rmap)
	if (alTruthy(proper) &&
		pairp(tl) &&
		symbolp(alHead(tl)) &&
		(!(alEqual(stringDowncase(alStr(alHead(tl))), "quote"))) &&
		((n + xaListLen(alTail(tl))) >= k)) {
		return xaRstlMkCall(shape, xaAppendFast(lead, alTail(tl)), k)
	} else if (n < k) {
		return xaRstlApplyNarrow(shape, lead, (k - n), tl, proper)
	} else if alTruthy(proper) {
		return xaRstlApplyWide(shape, lead, k, tl)
	} else {
		return []any{
			alSym("let*"),
			xaAppendFast(xaRstlApplyBnds(lead, 0, nil), []any{[]any{alSym("__xa_rest_apply_tail"), tl}}),
			xaRstlApplyGuard(
				xaRstlApplyWide(shape, xaRstlApplyNames(lead, 0, nil), k, alSym("__xa_rest_apply_tail")),
				nil,
			),
		}
	}
}

// Packs a direct or `funcall` variadic call site from its rewritten argument list.
func xaRstlMkCall(shape any, args any, k any) any {
	sp := xaRstlSplit(args, k, nil)
	return xaRstlRebuild(shape, xaAppendFast(alHead(sp), []any{xaRstlPack(alTail(sp))}))
}

// Raises the diagnostic for a `&rest` function or lambda value that leaves the statically packable call
// positions. Its compiled signature is the packed `fixed + 1` one, so letting the reference escape would
// call it against the un-packed source shape.
func xaRstlEscapeErr() any {
	panic(alCat("Type error: a &rest function or lambda must be called directly, through funcall/apply, ", "or bound by let/let*; it cannot escape as a value"))
}

// Rewrites a list of expressions, then hands the rebuilt list to the frame on top of the stack.
func xaRstlList(xs any, rmap any, kstk any) any {
	if (pairp(xs) == nil) {
		return xaRstlCont(nil, kstk)
	} else {
		return xaRstlExpr(alHead(xs), rmap, alCons([]any{0, nil, alTail(xs), rmap}, kstk))
	}
}

// Rewrites the callee of a `funcall`/`apply`, where a `&rest` lambda name or literal is a legal operand.
func xaRstlCallee(e any, rmap any, kstk any) any {
	if symbolp(e) {
		return xaRstlCont(e, kstk)
	} else if (xaRstlLamRidx(e) >= 0) {
		return xaRstlLambda(e, rmap, kstk)
	} else {
		return xaRstlExpr(e, rmap, kstk)
	}
}

// Rewrites a `(lambda params . body)` literal, dropping its `&rest` marker and masking its parameters.
// The marker is validated here because stripping it runs before the typechecker sees the lambda. The
// `-> RetType` and capability prefixes are spliced back untouched: a type expression is not an expression,
// so walking it would pack or reject a type whose head happens to name a variadic function.
func xaRstlLambda(e any, rmap any, kstk any) any {
	ps := nth(1, e)
	ridx := xaRestMarkerIdx(ps, 0)
	_sh := func() any { if (ridx < 0) { return true }; return xaChkRestTail(xaNthCdrSafe((ridx + 1), ps)) }()
	_ty := func() any { if (ridx < 0) { return true }; return xaChkRestTailType(xaNthCdrSafe((ridx + 1), ps)) }()
	sig := xaSplitDefunSig(alTail(alTail(e)))
	pre0 := []any{alHead(e), xaRstlStripParams(ps)}
	pre1 := func() any { if alTruthy(alHead(sig)) { return xaAppendFast(pre0, []any{alSym("->"), nth(1, sig)}) }; return pre0 }()
	pre := func() any { if alTruthy(nth(2, sig)) { return xaAppendFast(pre1, []any{nth(3, sig)}) }; return pre1 }()
	return xaRstlList(nth(4, sig), xaRstlMaskBinders(ps, rmap), alCons([]any{1, pre}, kstk))
}

// The `n`-th tail of a list, or `nil` when the list is shorter (used to reach a `&rest` tail).
func xaNthCdrSafe(n any, xs any) any {
	if (n <= 0) {
		return xs
	} else if pairp(xs) {
		return xaNthCdrSafe((n - 1), alTail(xs))
	} else {
		return nil
	}
}

// Rewrites `let`/`let*` bindings left to right, threading `&rest` lambda bindings into the body scope.
func xaRstlLet(hd any, bnds any, body any, rmapInit any, rmapBody any, star any, kstk any) any {
	if (pairp(bnds) == nil) {
		return xaRstlList(body, rmapBody, alCons([]any{1, []any{hd, nil}}, kstk))
	} else {
		b0 := alHead(bnds)
		return xaRstlInit(
			nth(1, b0),
			rmapInit,
			alCons([]any{
				2,
				hd,
				nil,
				alTail(bnds),
				body,
				rmapInit,
				rmapBody,
				star,
				alHead(b0),
				xaRstlInitRidx(nth(1, b0)),
			}, kstk),
		)
	}
}

// Unwraps the `__xa_uniq` tag the macro rewriter puts around a typed `let`/`let*` initializer, returning
// the initializer it wraps or `nil` when the expression is not such a wrapper.
func xaRstlUniqInner(e any) any {
	if (pairp(e) &&
		alTruthy(xaProperListP(e)) &&
		symbolp(alHead(e)) &&
		alEqual(alStr(alHead(e)), "__xa_uniq") &&
		alEqual(xaListLen(e), 4)) {
		return nth(2, e)
	} else {
		return nil
	}
}

// Fixed-parameter count a `let`/`let*` initializer declares, seen through the `__xa_uniq` tag a typed
// binder adds, or `-1` when the initializer is not a `&rest` lambda.
func xaRstlInitRidx(e any) any {
	k := xaRstlLamRidx(e)
	if (k >= 0) {
		return k
	} else {
		return xaRstlLamRidx(xaRstlUniqInner(e))
	}
}

// Rewrites a `let` binding initializer, where a `&rest` lambda literal is a legal right-hand side, both
// bare and inside the `__xa_uniq` tag a typed binder wraps it in.
func xaRstlInit(e any, rmap any, kstk any) any {
	inner := xaRstlUniqInner(e)
	if (xaRstlLamRidx(e) >= 0) {
		return xaRstlLambda(e, rmap, kstk)
	} else if (xaRstlLamRidx(inner) >= 0) {
		return xaRstlLambda(inner, rmap, alCons([]any{9, []any{alHead(e), nth(1, e)}, []any{nth(3, e)}}, kstk))
	} else {
		return xaRstlExpr(e, rmap, kstk)
	}
}

// Binds one `let`/`let*` variable in the body scope: a `&rest` lambda initializer records its fixed
// count so its call sites pack, every other initializer only shadows the name.
func xaRstlBindVar(bvar any, k any, rmap any) any {
	nm := xaChkBinderName(bvar)
	if (nm == nil) {
		return rmap
	} else if (k >= 0) {
		return xaSbPut(alStr(nm), alCons(k, true), rmap)
	} else {
		return xaRstlMask(alStr(nm), rmap)
	}
}

// Rewrites `case` clause bodies, keeping each clause's datum head intact.
func xaRstlCaseCls(pfx any, done any, todo any, rmap any, kstk any) any {
	if (pairp(todo) == nil) {
		return xaRstlCont(xaAppendFast(pfx, reverse(done)), kstk)
	} else {
		cl := alHead(todo)
		if (pairp(cl) == nil) {
			return xaRstlCaseCls(pfx, alCons(cl, done), alTail(todo), rmap, kstk)
		} else {
			return xaRstlList(alTail(cl), rmap, alCons([]any{5, pfx, done, alTail(todo), rmap, alHead(cl)}, kstk))
		}
	}
}

// Rewrites `cond` clauses, where the test and every body form is an ordinary expression.
func xaRstlCondCls(pfx any, done any, todo any, rmap any, kstk any) any {
	if (pairp(todo) == nil) {
		return xaRstlCont(xaAppendFast(pfx, reverse(done)), kstk)
	} else {
		cl := alHead(todo)
		if (pairp(cl) == nil) {
			return xaRstlCondCls(pfx, alCons(cl, done), alTail(todo), rmap, kstk)
		} else {
			return xaRstlList(cl, rmap, alCons([]any{7, pfx, done, alTail(todo), rmap}, kstk))
		}
	}
}

// Fixed-parameter count of a `funcall`/`apply` callee expression, or `-1` when it is not variadic.
func xaRstlCalleeK(e any, rmap any) any {
	if symbolp(e) {
		return xaRstlK(xaRstlGet(alStr(e), rmap))
	} else if pairp(e) {
		return xaRstlLamRidx(e)
	} else {
		return -1
	}
}

// Call shape a rewritten variadic callee rebuilds into: a direct call for a module function named by a
// symbol, otherwise a shadow-proof `funcall` on the closure value.
func xaRstlCalleeShape(orig any, rewritten any, rmap any) any {
	ent := func() any { if symbolp(orig) { return xaRstlGet(alStr(orig), rmap) }; return nil }()
	if (symbolp(orig) && (!(ent == nil)) && (alTail(ent) == nil)) {
		return alCons("d", orig)
	} else {
		return alCons("f", alCons(alSym("__xa_b_funcall"), rewritten))
	}
}

// Rejects a `&rest` function used as a `->>` pipeline step, where the threaded value would silently
// become one more fixed argument instead of a packed rest element.
func xaRstlThreadChk(steps any, rmap any) any {
	if (pairp(steps) == nil) {
		return true
	} else {
		s := alHead(steps)
		nm := func() any {
			if symbolp(s) {
				return alStr(s)
			} else if (pairp(s) && symbolp(alHead(s))) {
				return alStr(alHead(s))
			} else {
				return nil
			}
		}()
		if ((!(nm == nil)) && (xaRstlK(xaRstlGet(nm, rmap)) >= 0)) {
			panic(alCat("Type error: &rest function ", alCat(nm, " cannot be a ->> pipeline step")))
		} else {
			return xaRstlThreadChk(alTail(steps), rmap)
		}
	}
}

// Rewrites one expression, packing every statically known variadic call site it contains. A `&rest`
// lambda literal in head position is an immediate application, so it packs like a `funcall` instead of
// being walked as an escaping operand.
func xaRstlExpr(e any, rmap any, kstk any) any {
	if symbolp(e) {
		if (xaRstlK(xaRstlGet(alStr(e), rmap)) >= 0) {
			return xaRstlEscapeErr()
		} else {
			return xaRstlCont(e, kstk)
		}
	} else if (pairp(e) == nil) {
		return xaRstlCont(e, kstk)
	} else if (xaProperListP(e) == nil) {
		return xaRstlCont(e, kstk)
	} else if (xaRstlLamRidx(alHead(e)) >= 0) {
		return xaRstlCallee(
			alHead(e),
			rmap,
			alCons([]any{8, alTail(e), rmap, xaRstlLamRidx(alHead(e)), nil, alHead(e)}, kstk),
		)
	} else if (symbolp(alHead(e)) == nil) {
		return xaRstlList(e, rmap, kstk)
	} else {
		return xaRstlForm(alHead(e), alStr(alHead(e)), alTail(e), rmap, kstk)
	}
}

// True when a name is bound by an enclosing binder or masked as a module definition, so a head spelled
// `funcall` or `apply` names that value instead of the builtin.
func xaRstlShadowedP(nm any, rmap any) any {
	return (!(xaSbGet(nm, rmap) == nil))
}

// Dispatches one compound form: `quote` and `#(...)` literals are data and stay untouched, binding forms
// rescope the rest map, an unshadowed `funcall`/`apply` resolves its callee first, and every other head
// falls through to a plain argument rewrite. A shadowed `funcall`/`apply` (a local binder, or a module
// function masked by `xa-rstl-mask-user-builtins`) names that value, not the builtin: the call is an
// ordinary call whose operands are all ordinary arguments, so a `&rest` name among them escapes exactly
// as it would into any other function.
func xaRstlForm(hd any, hn any, args any, rmap any, kstk any) any {
	if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
		return xaRstlCont(alCons(hd, args), kstk)
	} else if alEqual(hn, "lambda") {
		if (xaRestMarkerIdx(func() any { if pairp(args) { return alHead(args) }; return nil }(), 0) >= 0) {
			return xaRstlEscapeErr()
		} else {
			return xaRstlLambda(alCons(hd, args), rmap, kstk)
		}
	} else if ((alEqual(hn, "let") || alEqual(hn, "let*")) && pairp(args)) {
		return xaRstlLet(hd, alHead(args), alTail(args), rmap, rmap, alEqual(hn, "let*"), kstk)
	} else if ((alEqual(hn, "bind") || alEqual(hn, "mv-let")) && pairp(args) && pairp(alTail(args))) {
		return xaRstlExpr(
			nth(1, args),
			rmap,
			alCons([]any{6, hd, alHead(args), alTail(alTail(args)), rmap}, kstk),
		)
	} else if (alEqual(hn, "case") && pairp(args)) {
		return xaRstlExpr(alHead(args), rmap, alCons([]any{4, hd, alTail(args), rmap}, kstk))
	} else if alEqual(hn, "cond") {
		return xaRstlCondCls([]any{hd}, nil, args, rmap, kstk)
	} else if alEqual(hn, "->>") {
		_ok := xaRstlThreadChk(func() any { if pairp(args) { return alTail(args) }; return nil }(), rmap)
		return xaRstlList(args, rmap, alCons([]any{1, []any{hd}}, kstk))
	} else if ((alEqual(hn, "funcall") || alEqual(hn, "apply")) &&
		pairp(args) &&
		(xaRstlShadowedP(hn, rmap) == nil) &&
		(xaRstlCalleeK(alHead(args), rmap) >= 0) &&
		(alEqual(hn, "funcall") || pairp(alTail(args)))) {
		return xaRstlCallee(
			alHead(args),
			rmap,
			alCons([]any{
				8,
				alTail(args),
				rmap,
				xaRstlCalleeK(alHead(args), rmap),
				alEqual(hn, "apply"),
				alHead(args),
			}, kstk),
		)
	} else {
		k := xaRstlK(xaRstlGet(hn, rmap))
		if (k < 0) {
			return xaRstlList(args, rmap, alCons([]any{1, []any{hd}}, kstk))
		} else {
			return xaRstlList(args, rmap, alCons([]any{3, alCons("d", hd), k, nil, rmap}, kstk))
		}
	}
}

// Continuation handler rebuilding each rewritten form and packing the variadic call sites.
func xaRstlCont(val any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (pairp(todo) == nil) {
				return xaRstlCont(reverse(ndone), rem)
			} else {
				return xaRstlExpr(alHead(todo), nth(3, fr), alCons([]any{0, ndone, alTail(todo), nth(3, fr)}, rem))
			}
		} else if alEqual(kind, 1) {
			return xaRstlCont(xaAppendFast(nth(1, fr), val), rem)
		} else if alEqual(kind, 2) {
			hd := nth(1, fr)
			bvar := nth(8, fr)
			ndone := alCons([]any{bvar, val}, nth(2, fr))
			btodo := nth(3, fr)
			body := nth(4, fr)
			star := nth(7, fr)
			nbodyMap := xaRstlBindVar(bvar, nth(9, fr), nth(6, fr))
			ninitMap := func() any { if alTruthy(star) { return nbodyMap }; return nth(5, fr) }()
			if (pairp(btodo) == nil) {
				return xaRstlList(body, nbodyMap, alCons([]any{1, []any{hd, reverse(ndone)}}, rem))
			} else {
				return xaRstlInit(
					nth(1, alHead(btodo)),
					ninitMap,
					alCons([]any{
						2,
						hd,
						ndone,
						alTail(btodo),
						body,
						ninitMap,
						nbodyMap,
						star,
						alHead(alHead(btodo)),
						xaRstlInitRidx(nth(1, alHead(btodo))),
					}, rem),
				)
			}
		} else if alEqual(kind, 3) {
			return xaRstlCont(
				func() any { if (nth(3, fr) == nil) { return xaRstlMkCall(nth(1, fr), val, nth(2, fr)) }; return xaRstlMkApply(nth(1, fr), val, nth(2, fr), nth(4, fr)) }(),
				rem,
			)
		} else if alEqual(kind, 4) {
			return xaRstlCaseCls([]any{nth(1, fr), val}, nil, nth(2, fr), nth(3, fr), rem)
		} else if alEqual(kind, 5) {
			return xaRstlCaseCls(
				nth(1, fr),
				alCons(alCons(nth(5, fr), val), nth(2, fr)),
				nth(3, fr),
				nth(4, fr),
				rem,
			)
		} else if alEqual(kind, 6) {
			return xaRstlList(
				nth(3, fr),
				xaRstlMaskBinders(nth(2, fr), nth(4, fr)),
				alCons([]any{1, []any{nth(1, fr), nth(2, fr), val}}, rem),
			)
		} else if alEqual(kind, 7) {
			return xaRstlCondCls(nth(1, fr), alCons(val, nth(2, fr)), nth(3, fr), nth(4, fr), rem)
		} else if alEqual(kind, 8) {
			return xaRstlList(
				nth(1, fr),
				nth(2, fr),
				alCons([]any{3, xaRstlCalleeShape(nth(5, fr), val, nth(2, fr)), nth(3, fr), nth(4, fr), nth(2, fr)}, rem),
			)
		} else {
			return xaRstlCont(xaAppendFast(nth(1, fr), alCons(val, nth(2, fr))), rem)
		}
	}
}

// Rewrites one top-level expression or function body form list.
func xaRstlBody(body any, rmap any) any {
	return xaRstlList(body, rmap, nil)
}

// Collects variadic functions as rest-map entries keyed by function name, reading the fixed-parameter
// counts `xa-scan-record-rest` (own definitions) and `xa-xif-apply-sig-if` (imported sibling signatures)
// stored under `" ?rest:<name>"`. A name already in `acc` that carries no entry is masked, so a local
// non-variadic definition shadows a same-named imported variadic one instead of packing its call sites.
func xaRstlCollect(names any, st0 any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		fn := alHead(names)
		rhit := xaSbGet(alCat(" ?rest:", fn), st0)
		return xaRstlCollect(
			alTail(names),
			st0,
			func() any {
				if (!(rhit == nil)) {
					return xaSbPut(fn, alCons(alTail(rhit), nil), acc)
				} else if (xaRstlGet(fn, acc) == nil) {
					return acc
				} else {
					return xaRstlMask(fn, acc)
				}
			}(),
		)
	}
}

// Cheap structural pre-check for a `&rest` marker anywhere in code, so a module with no variadic function
// and no `&rest` lambda skips the rewrite entirely. `quote` and `#(...)` data are skipped: a datum is never a
// parameter list, and `quote` / `__xa_vec_lit` are rejected as binder names, so no parameter list starts
// with them. A `quasiquote` template is not data (its unquoted operands are code), so `xa-rstl-has-rest-qq`
// searches it whole. Atoms are tested in place by the spine walker below (the inline `eq` is
// `xa-rest-marker-p`), so the scan allocates one stack cell per nested list rather than two per cons.
func xaRstlHasRestLoop(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		if (pairp(e) == nil) {
			if alEq(e, alSym("&rest")) {
				return true
			} else {
				return xaRstlHasRestLoop(alTail(stk))
			}
		} else if alTruthy(xaRstlDatumFormP(e)) {
			return xaRstlHasRestLoop(alTail(stk))
		} else if alEq(alHead(e), alSym("quasiquote")) {
			return xaRstlHasRestQq(alTail(e), nil, alTail(stk))
		} else if (alEq(alHead(e), alSym("case")) && pairp(alTail(e))) {
			return xaRstlHasRestCase(alTail(alTail(e)), alCons(alHead(alTail(e)), alTail(stk)))
		} else {
			return xaRstlHasRestSpine(e, alTail(stk))
		}
	}
}

// Searches an unexpanded `quasiquote` template for `xa-rstl-has-rest-loop`, then resumes its stack `stk`.
// The pre-check of `xa-air-rest-apply-plp-p` runs before quasiquote expansion, and a `,`/`,@` operand is code
// even inside a `quote` or `#(...)` sub-template (`` `#(,x) `` and `` `(quote ,x) `` both evaluate `x`), so
// nothing in the template is skipped as a datum: every atom is tested, and nested lists and raw vectors wait on
// the template's own worklist `qs`. A `&rest` symbol that is only template data is a harmless false positive.
func xaRstlHasRestQq(e any, qs any, stk any) any {
	if pairp(e) {
		a := alHead(e)
		if (pairp(a) || vecp(a)) {
			return xaRstlHasRestQq(alTail(e), alCons(a, qs), stk)
		} else if alEq(a, alSym("&rest")) {
			return true
		} else {
			return xaRstlHasRestQq(alTail(e), qs, stk)
		}
	} else if vecp(e) {
		return xaRstlHasRestQq(xaQqVecToList(e, (alLen(e) - 1), nil), qs, stk)
	} else if alEq(e, alSym("&rest")) {
		return true
	} else if pairp(qs) {
		return xaRstlHasRestQq(alHead(qs), alTail(qs), stk)
	} else {
		return xaRstlHasRestLoop(stk)
	}
}

// Walks the clauses of a `case` form for `xa-rstl-has-rest-loop`, mirroring `xa-rstl-case-cls`: a clause head
// is a datum, possibly the symbol `quote` (a clause written `'(...)` matches the symbol `quote`), so only that
// head is skipped and every body form is pushed as code instead of the clause being skipped as a quoted list.
func xaRstlHasRestCase(cls any, stk any) any {
	if (pairp(cls) == nil) {
		if alEq(cls, alSym("&rest")) {
			return true
		} else {
			return xaRstlHasRestLoop(stk)
		}
	} else if pairp(alHead(cls)) {
		return xaRstlHasRestCase(alTail(cls), xaRstlPushForms(alTail(alHead(cls)), stk))
	} else if alEq(alHead(cls), alSym("&rest")) {
		return true
	} else {
		return xaRstlHasRestCase(alTail(cls), stk)
	}
}

// Pushes every form of a body list (and a dotted tail atom) onto the `xa-rstl-has-rest-loop` stack.
func xaRstlPushForms(xs any, stk any) any {
	if pairp(xs) {
		return xaRstlPushForms(alTail(xs), alCons(alHead(xs), stk))
	} else if (xs == nil) {
		return stk
	} else {
		return alCons(xs, stk)
	}
}

// Walks one list spine for `xa-rstl-has-rest-loop`: an atom element or dotted tail is tested on the spot and
// every nested list is pushed for the outer loop.
func xaRstlHasRestSpine(e any, stk any) any {
	if pairp(e) {
		a := alHead(e)
		if pairp(a) {
			return xaRstlHasRestSpine(alTail(e), alCons(a, stk))
		} else if alEq(a, alSym("&rest")) {
			return true
		} else {
			return xaRstlHasRestSpine(alTail(e), stk)
		}
	} else if alEq(e, alSym("&rest")) {
		return true
	} else {
		return xaRstlHasRestLoop(stk)
	}
}

// True for a `(quote ...)` or `(__xa_vec_lit ...)` literal, whose contents are data rather than code.
func xaRstlDatumFormP(e any) any {
	h := alHead(e)
	return (alEq(h, alSym("quote")) || alEq(h, alSym("__xa_vec_lit")))
}

// True when any function body or top-level form still contains a `&rest` lambda.
func xaRstlAnyLamRestP(names any, funs any, tops any) any {
	if alTruthy(xaRstlHasRestLoop(tops)) {
		return true
	} else if (names == nil) {
		return nil
	} else {
		frec := xaSbGetVal(alHead(names), funs)
		if ((!(frec == nil)) && alTruthy(xaRstlHasRestLoop(nth(3, frec)))) {
			return true
		} else {
			return xaRstlAnyLamRestP(alTail(names), funs, tops)
		}
	}
}

// Lowers one function record: compiled parameters lose the `&rest` marker, the recorded arity becomes
// `fixed + 1`, and the body's variadic call sites pack their extra arguments.
func xaRstlFnLoop(names any, funs any, rmap any) any {
	if (names == nil) {
		return funs
	} else {
		fn := alHead(names)
		frec := xaSbGetVal(fn, funs)
		if (frec == nil) {
			return xaRstlFnLoop(alTail(names), funs, rmap)
		} else {
			ps := xaRstlStripParams(nth(2, frec))
			nbody := xaRstlBody(nth(3, frec), xaRstlMaskBinders(nth(2, frec), rmap))
			nrec := []any{nth(0, frec), xaListLen(ps), ps, nbody}
			return xaRstlFnLoop(alTail(names), xaSbPut(fn, nrec, funs), rmap)
		}
	}
}

// Masks one builtin name the module redefines as a function or global (a variadic user definition keeps its
// own rest-map entry).
func xaRstlMaskUserName(nm any, funs any, globs any, rmap any) any {
	if ((alTruthy(xaSbHasP(nm, funs)) || alTruthy(xaSbHasP(nm, globs))) &&
		(xaRstlGet(nm, rmap) == nil)) {
		return xaRstlMask(nm, rmap)
	} else {
		return rmap
	}
}

// Rest map the rewrite runs with: a module function or global named `list`, `apply` or `funcall` shadows
// the builtin, so the name is masked. `xa-rstl-tail-proper-p` then stops taking a `(list ...)` tail of
// `apply` as a proven proper list, and a call through a user `apply`/`funcall` is an ordinary call.
func xaRstlMaskUserBuiltins(funs any, globs any, rmap any) any {
	return xaRstlMaskUserName(
		"funcall",
		funs,
		globs,
		xaRstlMaskUserName("apply", funs, globs, xaRstlMaskUserName("list", funs, globs, rmap)),
	)
}

// Lowers every `&rest` function, lambda and call site of a scanned module to fixed arity, leaving the
// module unchanged when it declares no variadic function, imports none, and contains no `&rest` lambda.
// Imported variadic siblings (` ?rest_ext`, filled from their XIF1 stubs) are collected first so a
// cross-unit call packs exactly like a same-file one; the module's own definitions override them. The
// pass runs once per module: `" ?rest_lowered"` records that its variadic call sites are packed, so the
// safety-net call in `xa-air-l-scan-cmod` never packs a second rest list around the first, and the soft
// `" ?rest_none"` (which `xa-typ-st-has-only-ho-p` ignores, so no typing decision changes) records that the
// scan found nothing, so that call does not rescan the module either.
func xaRstlLowerCmod(cmod any) any {
	tt := xaCmodTyptbl(cmod)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	st0 := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	if (alTruthy(xaSbHasP(" ?rest_lowered", st0)) || alTruthy(xaSbHasP(" ?rest_none", st0))) {
		return cmod
	} else {
		names := xaCmodXcmfunord(cmod)
		funs := xaCmodXcmfuns(cmod)
		tops := xaCmodXcmtops(cmod)
		rmap := func() any { if alTruthy(xaRestAnyP(st0)) { return xaRstlCollect(names, st0, xaRstlCollect(xaSbGetVal(" ?rest_ext", st0), st0, nil)) }; return nil }()
		if ((!(rmap == nil)) || alTruthy(xaRstlAnyLamRestP(names, funs, tops))) {
			rmap1 := xaRstlMaskUserBuiltins(funs, xaCmodXcmglobs(cmod), rmap)
			return xaCmodUpd(
				xaCmodSetTyptbl(cmod, []any{ft, xaSbPut(" ?rest_lowered", true, st0)}),
				_funs,
				xaRstlFnLoop(names, funs, rmap1),
				_tops,
				xaRstlBody(tops, rmap1),
			)
		} else if (st0 == nil) {
			return cmod
		} else {
			return xaCmodSetTyptbl(cmod, []any{ft, xaSbPut(" ?rest_none", true, st0)})
		}
	}
}

// Splits a `(trait ...)` form's arguments for `xa-check-internal-loop`: validates the header, `:super` clauses
// and body-less method headers with `xa-chk-decl-loop`, while pushing default `(def ...)` / `(defun ...)`
// members onto `rem` as top-level forms so quoted literals (`'ok`) and expressions in their bodies are checked
// as code rather than rejected as declaration binders.
func xaChkTraitArgs(args any, rem any) any {
	if (pairp(args) == nil) {
		return rem
	} else {
		it := alHead(args)
		if (pairp(it) &&
			symbolp(alHead(it)) &&
			alTruthy(func() any {
				h := stringDowncase(alStr(alHead(it)))
				return (alEqual(h, "def") || alEqual(h, "defun"))
			}())) {
			return xaChkTraitArgs(alTail(args), alCons(alCons(it, true), rem))
		} else {
			_dok := xaChkDeclLoop([]any{it})
			return xaChkTraitArgs(alTail(args), rem)
		}
	}
}

// Counts the `!`-prefixed effect parameters of one declaration's type-parameter list.
func xaGtypEvNeff(tps any, n any) any {
	if (pairp(tps) == nil) {
		return n
	} else {
		return xaGtypEvNeff(
			alTail(tps),
			func() any { if (stringp(alHead(tps)) && (alLen(alHead(tps)) > 1) && (alAt(alHead(tps), 0) == 33)) { return (n + 1) }; return n }(),
		)
	}
}

// Total effect parameters across every variance declaration: each changing fixpoint pass demotes at least one of
// them, so this count plus one bounds `xa-gtyp-ev-fix` without ever truncating a converging iteration.
func xaGtypEvNparams(decls any, n any) any {
	if (decls == nil) {
		return n
	} else {
		return xaGtypEvNparams(alTail(decls), xaGtypEvNeff(nth(1, alHead(decls)), n))
	}
}

// Folds one normalized operand base into the exactness class of an arithmetic or comparison call: `exact` while
// every known operand is `i64`/`int`, `f64` while every one is `f64`, nil while none is known, and `bad` on a
// `num` operand or an exact-with-float mix, both of which the runtime, `alien-verify` and Lean 4 reject.
func xaNumExactJoin(acc any, t0 any) any {
	if alEq(acc, alSym("bad")) {
		return alSym("bad")
	} else if alEqual(t0, "num") {
		return alSym("bad")
	} else if alTruthy(xaStrIn(t0, "i64", "i64b", "int")) {
		if ((acc == nil) || alEq(acc, alSym("exact"))) {
			return alSym("exact")
		} else {
			return alSym("bad")
		}
	} else if alEqual(t0, "f64") {
		if ((acc == nil) || alEq(acc, alSym("f64"))) {
			return alSym("f64")
		} else {
			return alSym("bad")
		}
	} else {
		return acc
	}
}

// The one diagnostic both passes raise when an arithmetic or comparison call mixes exactness.
func xaNumExactErr(fname any, hn any) any {
	panic(alCat("Type error in ", alCat(fname, alCat(": operands of ", alCat(hn, " must be all exact integers or all f64")))))
}

// Exactness class of a generic-pass builtin call's already-inferred argument types (a flow-refined rigid
// parameter `("tp" a kind)` counts as its refined kind, so a `numberp`-refined `int` never mixes with `f64`).
func xaGtypNumFold(args any, subst any, acc any) any {
	if (args == nil) {
		return acc
	} else {
		t0 := xaGtypDeref(alHead(args), subst)
		return xaGtypNumFold(
			alTail(args),
			subst,
			xaNumExactJoin(acc, alOr(xaGtypTpRefKind(t0), func() any { return t0 })),
		)
	}
}

// Argument gate of the generic arithmetic and comparison builtins: the exactness rule, then the known-non-numeric
// check (`=` keeps its gradual argument contract and is held only to exactness).
func xaGtypChkNumOps(hn any, args any, state any, dyn any) any {
	_x := func() any { if alEq(xaGtypNumFold(args, alHead(dyn), nil), alSym("bad")) { return xaNumExactErr(alVecRef(state, 0), hn) }; return true }()
	if alEqual(hn, "=") {
		return dyn
	} else {
		return xaGtypChkNumArgs(hn, args, state, dyn)
	}
}

// Exactness class of a Pass A builtin call's operands, read through the generic checker's base normalization.
func xaTypNumFold(args any, env any, state any, acc any) any {
	if (pairp(args) == nil) {
		return acc
	} else {
		return xaTypNumFold(
			alTail(args),
			env,
			state,
			xaNumExactJoin(acc, xaGtypNormBase(xaTypInferVal(alHead(args), env, state))),
		)
	}
}

// Expected argument type at position `idx` of a builtin call, gated by the all-operand exactness rule of the
// arithmetic and comparison builtins: at position 0 a `num` operand or an exact-with-float mix is rejected
// before any single position is checked, because the runtime traps on both.
func xaTypBiArgk(hn any, argc any, args any, idx any, env any, state any) any {
	_x := func() any {
		if (alEqual(idx, 0) &&
			alTruthy(xaStrIn(hn, "+", "-", "*", "/", "<", "<=", ">", ">=", "=")) &&
			alEq(xaTypNumFold(args, env, state, nil), alSym("bad"))) {
			return xaNumExactErr(alHead(state), hn)
		} else {
			return true
		}
	}()
	return xaTypBuiltinArgType(hn, argc, idx)
}

// Lowercase names of a symbol list, dropping every element that is not a symbol.
func xaTrLows(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return reverse(acc)
	} else {
		return xaTrLows(
			alTail(xs),
			func() any { if symbolp(alHead(xs)) { return alCons(stringDowncase(alStr(alHead(xs))), acc) }; return acc }(),
		)
	}
}

// Constraint slot of a blanket-impl coherence record: one `("<tparam>" "<trait>" ...)` entry per constrained type
// parameter, the shape `xal-xif-impl-constraints-p` validates (an unconstrained parameter contributes none). The walk
// stops at `:where`: a constraint there names its trait first, and the impl's transported templates carry it.
func xaTrBimplCons(xs any, acc any) any {
	if ((pairp(xs) == nil) || alTruthy(xaTrefWhereKwP(alHead(xs)))) {
		return reverse(acc)
	} else {
		e := func() any { if (pairp(alHead(xs)) && alTruthy(xaProperListP(alHead(xs)))) { return xaTrLows(alHead(xs), nil) }; return nil }()
		return xaTrBimplCons(
			alTail(xs),
			func() any { if (xaListLen(e) >= 2) { return alCons(e, acc) }; return acc }(),
		)
	}
}

// Validates the optional constraint slot of a seeded `__xa_impl_meta` record, mirroring
// `xal-xif-impl-constraints-p` in `tools/xa_xao_linker.aln` so both ends accept the same records.
func xaTrValidImplConsP(cs any) any {
	if (cs == nil) {
		return true
	} else if (pairp(cs) == nil) {
		return nil
	} else if (pairp(alHead(cs)) &&
		alTruthy(xaProperListP(alHead(cs))) &&
		(xaListLen(alHead(cs)) >= 2) &&
		alTruthy(xaTrValidSupersP(alHead(cs)))) {
		return xaTrValidImplConsP(alTail(cs))
	} else {
		return nil
	}
}

