// [Alien pure view (go) | 163 fns, 0 structs | 0 effectful]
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

// Scans all module functions to detect whether any raw unboxed struct is constructed.
func xaO2HasRawStructDefuns(names any, funs any) any {
	if (names == nil) {
		return nil
	} else {
		frec := alTail(xaSbGet(alHead(names), funs))
		if alTruthy(xaO2HasRawStructLoop(nth(3, frec))) {
			return true
		} else {
			return xaO2HasRawStructDefuns(alTail(names), funs)
		}
	}
}

// Reports whether the module (or separate `.xao` build) may hold raw unboxed structs, guarding generic
// `vec-ref` assumptions.
func xaO2ModHasRawStructP(mod any) any {
	return alOr(
		(alLen(xaCmodXcmobjpfx(mod)) > 0),
		func() any {
			return alOr(
				xaO2HasRawStructDefuns(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod)),
				func() any {
					return xaO2HasRawStructLoop(xaCmodXcmtops(mod))
				},
			)
		},
	)
}

// Unary builtins guaranteed never to allocate heap memory or trigger GC.
func xaO2NoallocBuiltin1P(hn any) any {
	return xaStrIn(
		hn,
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
		"slicep",
		"pidp",
		"f64p",
		"i64-vecp",
		"f64-vecp",
		"f32-vecp",
		"i32-vecp",
		"u8-vecp",
		"functionp",
		"futurep",
		"fx-",
		"string-length",
		"vec-len",
		"map-len",
		"slice-len",
		"i64-vec-len",
		"f64-vec-len",
		"f32-vec-len",
		"i32-vec-len",
		"u8-vec-len",
		"u8-vec-sum",
		"len",
		"length",
		"char-code",
	)
}

// Binary builtins guaranteed never to allocate heap memory (limiting `vec-ref` to slot 0 tag reads where
// boxing cannot occur).
func xaO2NoallocBuiltin2P(hn any, args any, hasraw any) any {
	if alEqual(hn, "vec-ref") {
		return alEqual(nth(1, args), 0)
	} else {
		return alOr(
			xaWordPure2P(hn),
			func() any {
				return xaStrIn(
					hn,
					"eq",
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
					"char-code-at",
					"byte",
					"bytes-skip-ws",
					"bytes-scan-atom",
					"bytes-find-html-special",
					"i32-vec-ref",
					"u8-vec-ref",
				)
			},
		)
	}
}

// Dispatches non-allocating builtin checks by arity (1-arg, 2-arg, and 3-arg byte/u8-vec find).
func xaO2NoallocBuiltinP(hn any, args any, hasraw any) any {
	argc := xaListLen(args)
	if alEqual(argc, 1) {
		return xaO2NoallocBuiltin1P(hn)
	} else if alEqual(argc, 2) {
		return xaO2NoallocBuiltin2P(hn, args, hasraw)
	} else if (alEqual(argc, 5) && alEqual(hn, "u8-vec-eq-range")) {
		return true
	} else {
		return alAnd(
			alEqual(argc, 3),
			func() any {
				return xaStrIn(hn, "bytes-find-byte", "u8-vec-find", "__xa_raw_f64_struct_p", "__xa_raw_i64_struct_p")
			},
		)
	}
}

// Validates and pushes all `cond` test and body expressions onto the `-O2` non-allocating checker stack.
func xaO2NoallocPushCond(cls any, shad any, stk any) any {
	if (cls == nil) {
		return alCons(true, stk)
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return nil
		} else {
			return xaO2NoallocPushCond(alTail(cls), shad, xaPushExprsWith(shad, stk, cl))
		}
	}
}

// Validates and pushes all `case` clause bodies onto the `-O2` non-allocating checker stack.
func xaO2NoallocPushCase(cls any, shad any, stk any) any {
	if (cls == nil) {
		return alCons(true, stk)
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return nil
		} else {
			return xaO2NoallocPushCase(alTail(cls), shad, xaPushExprsWith(shad, stk, alTail(cl)))
		}
	}
}

// Sequentially pushes `let*` RHSs and extends `shad` for `-O2` non-allocating body analysis.
func xaO2NoallocLetstarStep(bnds any, lbody any, shad any, rem any) any {
	if (bnds == nil) {
		return alCons(true, xaPushExprsWith(shad, rem, lbody))
	} else {
		b0 := alHead(bnds)
		if ((pairp(b0) == nil) || (symbolp(alHead(b0)) == nil) || (pairp(alTail(b0)) == nil)) {
			return nil
		} else {
			nshad := xaAvlPut(alStr(alHead(b0)), true, shad)
			return xaO2NoallocLetstarStep(alTail(bnds), lbody, nshad, alCons(alCons(nth(1, b0), shad), rem))
		}
	}
}

// Explicit-stack verifier checking that every call in a function body is a non-allocating builtin or in `curset`.
func xaO2NoallocBodyLoop(stk any, funs any, curset any, hasraw any) any {
	if (stk == nil) {
		return true
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		expr := alHead(top)
		shad := alTail(top)
		if (pairp(expr) == nil) {
			return xaO2NoallocBodyLoop(rem, funs, curset, hasraw)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return nil
			} else {
				hn := alStr(hd)
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaO2NoallocBodyLoop(rem, funs, curset, hasraw)
				} else if (alEqual(hn, "if") ||
					alEqual(hn, "progn") ||
					alEqual(hn, "and") ||
					alEqual(hn, "or") ||
					alEqual(hn, "values") ||
					alEqual(hn, "__xa_while")) {
					return xaO2NoallocBodyLoop(xaPushExprsWith(shad, rem, args), funs, curset, hasraw)
				} else if alEqual(hn, "cond") {
					cr := xaO2NoallocPushCond(args, shad, rem)
					if (cr == nil) {
						return nil
					} else {
						return xaO2NoallocBodyLoop(alTail(cr), funs, curset, hasraw)
					}
				} else if alEqual(hn, "case") {
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return nil
					} else {
						cr := xaO2NoallocPushCase(alTail(args), shad, alCons(alCons(alHead(args), shad), rem))
						if (cr == nil) {
							return nil
						} else {
							return xaO2NoallocBodyLoop(alTail(cr), funs, curset, hasraw)
						}
					}
				} else if alEqual(hn, "let") {
					if ((pairp(args) == nil) ||
						(pairp(alTail(args)) == nil) ||
						(xaO2VlinLetBndsOkP(alHead(args)) == nil)) {
						return nil
					} else {
						bnds := alHead(args)
						s1 := xaPushLetRhss(bnds, shad, rem)
						nshad := xaSymSetAddList(xaCapLetNames(bnds, nil), shad)
						return xaO2NoallocBodyLoop(xaPushExprsWith(nshad, s1, alTail(args)), funs, curset, hasraw)
					}
				} else if alEqual(hn, "let*") {
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return nil
					} else {
						lr := xaO2NoallocLetstarStep(alHead(args), alTail(args), shad, rem)
						if (lr == nil) {
							return nil
						} else {
							return xaO2NoallocBodyLoop(alTail(lr), funs, curset, hasraw)
						}
					}
				} else if alEqual(hn, "mv-let") {
					if ((pairp(args) == nil) ||
						(pairp(alTail(args)) == nil) ||
						(pairp(alTail(alTail(args))) == nil) ||
						(xaO2ScAllSymsP(alHead(args)) == nil)) {
						return nil
					} else {
						nshad := xaSymSetAddList(alHead(args), shad)
						s1 := xaPushExprsWith(nshad, alCons(alCons(nth(1, args), shad), rem), alTail(alTail(args)))
						return xaO2NoallocBodyLoop(s1, funs, curset, hasraw)
					}
				} else if alEqual(hn, "__xa_setq") {
					if ((pairp(args) == nil) ||
						(symbolp(alHead(args)) == nil) ||
						(pairp(alTail(args)) == nil) ||
						(!(alTail(alTail(args)) == nil))) {
						return nil
					} else {
						return xaO2NoallocBodyLoop(alCons(alCons(nth(1, args), shad), rem), funs, curset, hasraw)
					}
				} else if (alEqual(hn, "lambda") ||
					alEqual(hn, "catch-return") ||
					alEqual(hn, "return-val") ||
					alEqual(hn, "funcall") ||
					alEqual(hn, "apply")) {
					return nil
				} else if (!(xaSbHasP(hn, shad) == nil)) {
					return nil
				} else {
					frec := xaSbGetVal(hn, funs)
					if (!(frec == nil)) {
						if (!(alEqual(xaListLen(args), nth(1, frec)))) {
							return nil
						} else if (curset == nil) {
							if ((!(alEqual(alHead(frec), 0))) && (!(nth(3, frec) == nil))) {
								return xaO2NoallocBodyLoop(xaPushExprsWith(shad, rem, args), funs, curset, hasraw)
							} else {
								return nil
							}
						} else if alTruthy(xaSbHasP(hn, curset)) {
							return xaO2NoallocBodyLoop(xaPushExprsWith(shad, rem, args), funs, curset, hasraw)
						} else {
							return nil
						}
					} else if alTruthy(xaO2NoallocBuiltinP(hn, args, hasraw)) {
						return xaO2NoallocBodyLoop(xaPushExprsWith(shad, rem, args), funs, curset, hasraw)
					} else {
						return nil
					}
				}
			}
		}
	}
}

// Checks whether a function body performs zero heap allocations under the current candidate `noalloc` set.
func xaO2NoallocBodyOkP(params any, body any, funs any, curset any, hasraw any) any {
	shad0 := xaSymSetAddList(params, nil)
	return xaO2NoallocBodyLoop(xaPushExprsWith(shad0, nil, body), funs, curset, hasraw)
}

// Builds a per-function `(boxed cset mset)` cache table once for all non-empty function bodies in the module.
func xaO2MresBuild(names any, funs any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		fn := alHead(names)
		frec := xaSbGetVal(fn, funs)
		body := func() any { if (frec == nil) { return nil }; return nth(3, frec) }()
		if (body == nil) {
			return xaO2MresBuild(alTail(names), funs, acc)
		} else {
			return xaO2MresBuild(alTail(names), funs, xaSbPut(fn, xaAnalyzeFnBodyWith(nth(2, frec), body), acc))
		}
	}
}

// Optimistically seeds unmutated, uncaptured functions whose bodies use only non-allocating builtins and
// direct user calls, reusing precomputed `mres-tbl` entries when available.
func xaO2NoallocSeedWith(names any, funs any, hasraw any, mresTbl any, cands any, candlist any) any {
	if (names == nil) {
		return alCons(cands, candlist)
	} else {
		fn := alHead(names)
		if alEqual(alLen(fn), 0) {
			return xaO2NoallocSeedWith(alTail(names), funs, hasraw, mresTbl, cands, candlist)
		} else {
			frec := xaSbGetVal(fn, funs)
			if (alEqual(alHead(frec), 0) || (nth(3, frec) == nil)) {
				return xaO2NoallocSeedWith(alTail(names), funs, hasraw, mresTbl, cands, candlist)
			} else {
				params := nth(2, frec)
				body := nth(3, frec)
				mhit := xaSbGetVal(fn, mresTbl)
				mres := func() any { if (!(mhit == nil)) { return mhit }; return xaAnalyzeFnBodyWith(params, body) }()
				if ((alHead(mres) == nil) &&
					(nth(1, mres) == nil) &&
					alTruthy(xaO2NoallocBodyOkP(params, body, funs, nil, hasraw))) {
					return xaO2NoallocSeedWith(
						alTail(names),
						funs,
						hasraw,
						mresTbl,
						xaSbPut(fn, true, cands),
						alCons(fn, candlist),
					)
				} else {
					return xaO2NoallocSeedWith(alTail(names), funs, hasraw, mresTbl, cands, candlist)
				}
			}
		}
	}
}

// Prunes any candidate function that calls a callee no longer in the `noalloc` set, tracking whether the set shrank.
func xaO2NoallocFixptStep(todo any, funs any, curset any, hasraw any, nextset any, nextlist any, changed any) any {
	if (todo == nil) {
		if alTruthy(changed) {
			return xaO2NoallocFixpt(nextlist, funs, nextset, hasraw)
		} else {
			return curset
		}
	} else {
		fn := alHead(todo)
		frec := xaSbGetVal(fn, funs)
		if alTruthy(xaO2NoallocBodyOkP(nth(2, frec), nth(3, frec), funs, curset, hasraw)) {
			return xaO2NoallocFixptStep(
				alTail(todo),
				funs,
				curset,
				hasraw,
				xaSbPut(fn, true, nextset),
				alCons(fn, nextlist),
				changed,
			)
		} else {
			return xaO2NoallocFixptStep(alTail(todo), funs, curset, hasraw, nextset, nextlist, true)
		}
	}
}

// Greatest-fixpoint loop converging on the exact set of inter-procedurally non-allocating functions.
func xaO2NoallocFixpt(candlist any, funs any, curset any, hasraw any) any {
	if (candlist == nil) {
		return nil
	} else {
		return xaO2NoallocFixptStep(candlist, funs, curset, hasraw, nil, nil, nil)
	}
}

// Top-level `-O2` non-allocating function analysis (`noalloc`) reusing precomputed `mres-tbl` entries.
func xaO2ComputeNoallocWith(mod any, hasraw any, mresTbl any) any {
	sr := xaO2NoallocSeedWith(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod), hasraw, mresTbl, nil, nil)
	return xaO2NoallocFixpt(alTail(sr), xaCmodXcmfuns(mod), alHead(sr), hasraw)
}

// Seeds pure, unmutated, uncaptured functions whose return types match their bodies into the totality worklist,
// reusing precomputed `mres-tbl` entries when available.
func xaO2TotalSeedCandsWith(names any, funs any, fncaps any, globs any, tfn any, ftypes any, stypes any, mresTbl any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		fn := alHead(names)
		if (xaO2FunsPureRawP(fn, funs, fncaps, globs, tfn) == nil) {
			return xaO2TotalSeedCandsWith(alTail(names), funs, fncaps, globs, tfn, ftypes, stypes, mresTbl, acc)
		} else {
			frec := xaSbGetVal(fn, funs)
			params := nth(2, frec)
			body := nth(3, frec)
			if (xaAsmProperListP(body) == nil) {
				return xaO2TotalSeedCandsWith(alTail(names), funs, fncaps, globs, tfn, ftypes, stypes, mresTbl, acc)
			} else {
				mhit := xaSbGetVal(fn, mresTbl)
				mres := func() any { if (!(mhit == nil)) { return mhit }; return xaAnalyzeFnBodyWith(params, body) }()
				if ((!(alHead(mres) == nil)) || (!(nth(1, mres) == nil)) || (!(nth(2, mres) == nil))) {
					return xaO2TotalSeedCandsWith(alTail(names), funs, fncaps, globs, tfn, ftypes, stypes, mresTbl, acc)
				} else {
					fhit := xaSbGetVal(fn, ftypes)
					ptypes := func() any { if (fhit == nil) { return nil }; return alHead(fhit) }()
					rtype := func() any { if (fhit == nil) { return 0 }; return alTail(fhit) }()
					tenv0 := xaTypEnvBindParams(params, ptypes, nil)
					retok := func() any {
						if ((rtype == nil) || alEqual(rtype, 0) || alEqual(rtype, "bool")) {
							return true
						} else {
							return alEqual(xaTypInferVal(
								xaTypLastExpr(body),
								tenv0,
								[]any{fn, ftypes, stypes, nth(2, mres), alSym("sound"), funs},
							), rtype)
						}
					}()
					if (retok == nil) {
						return xaO2TotalSeedCandsWith(alTail(names), funs, fncaps, globs, tfn, ftypes, stypes, mresTbl, acc)
					} else {
						lex0 := xaSymSetAddList(params, nil)
						allowbig := xaO2RawI64CtorBodyP(fn, body, []any{ftypes, stypes})
						sfenv0 := xaO2SfenvInitParams(params, ptypes, allowbig, nil, nil)
						return xaO2TotalSeedCandsWith(
							alTail(names),
							funs,
							fncaps,
							globs,
							tfn,
							ftypes,
							stypes,
							mresTbl,
							alCons([]any{fn, body, lex0, tenv0, sfenv0, rtype}, acc),
						)
					}
				}
			}
		}
	}
}

// Build a lookup set of all candidate function names for monotonic upper-bound filtering before least-fixpoint iteration.
func xaO2TotalCandsetLoop(cands any, acc any) any {
	if (cands == nil) {
		return acc
	} else {
		return xaO2TotalCandsetLoop(alTail(cands), xaSbPut(nth(0, alHead(cands)), true, acc))
	}
}

// Test whether one totality candidate is trap-free (and strict-fixnum if returning `i64`) under `tset`.
func xaO2TotalCandOkP(it any, tset any, funs any, ftypes any, stypes any, globs any) any {
	fn := nth(0, it)
	body := nth(1, it)
	lex0 := nth(2, it)
	tenv0 := nth(3, it)
	sfenv0 := nth(4, it)
	rtype := nth(5, it)
	tstate := []any{fn, ftypes, stypes, nil, alSym("sound"), funs}
	return alAnd(
		xaO2TfLoop(
			xaO2TfPushXs(body, lex0, tenv0, sfenv0, nil),
			tset,
			tstate,
			funs,
			ftypes,
			stypes,
			globs,
			nil,
		),
		func() any {
			return alOr(
				(!(alEqual(rtype, 1))),
				func() any {
					return xaO2StrictFixnumP(xaTypLastExpr(body), sfenv0, lex0, tenv0, tstate, tset, globs)
				},
			)
		},
	)
}

// Single-pass monotonic upper-bound pre-filter: excludes self-calls (via `tstate` `curfn`) and drops every
// permanently-trapping or self-recursive candidate in one walk instead of up to 8 fixpoint rounds.
func xaO2TotalPrefilter(cands any, candset any, funs any, ftypes any, stypes any, globs any, acc any) any {
	if (cands == nil) {
		return reverse(acc)
	} else {
		it := alHead(cands)
		if alTruthy(xaO2TotalCandOkP(it, candset, funs, ftypes, stypes, globs)) {
			return xaO2TotalPrefilter(alTail(cands), candset, funs, ftypes, stypes, globs, alCons(it, acc))
		} else {
			return xaO2TotalPrefilter(alTail(cands), candset, funs, ftypes, stypes, globs, acc)
		}
	}
}

// Promotes candidate functions whose bodies are provably trap-free (and strict-fixnum if returning `i64`)
// into `totaltbl`.
func xaO2TotalRoundStep(todo any, curset any, funs any, ftypes any, stypes any, globs any, nextset any, remcands any, changed any) any {
	if (todo == nil) {
		return []any{changed, nextset, reverse(remcands)}
	} else {
		it := alHead(todo)
		fn := nth(0, it)
		if alTruthy(xaO2TotalCandOkP(it, curset, funs, ftypes, stypes, globs)) {
			return xaO2TotalRoundStep(
				alTail(todo),
				curset,
				funs,
				ftypes,
				stypes,
				globs,
				xaSbPut(fn, true, nextset),
				remcands,
				true,
			)
		} else {
			return xaO2TotalRoundStep(
				alTail(todo),
				curset,
				funs,
				ftypes,
				stypes,
				globs,
				nextset,
				alCons(it, remcands),
				changed,
			)
		}
	}
}

// Least-fixpoint loop (up to 8 rounds) growing the set of inter-procedurally total, trap-free pure functions.
func xaO2TotalRounds(todo any, curset any, round any, funs any, ftypes any, stypes any, globs any) any {
	if ((todo == nil) || (round >= 8)) {
		return curset
	} else {
		sr := xaO2TotalRoundStep(todo, curset, funs, ftypes, stypes, globs, curset, nil, nil)
		if (nth(0, sr) == nil) {
			return nth(1, sr)
		} else {
			return xaO2TotalRounds(nth(2, sr), nth(1, sr), (round + 1), funs, ftypes, stypes, globs)
		}
	}
}

// Top-level `-O2` totality analysis (`totaltbl`) using two-pass self-excluding monotonic upper-bound pre-filtering
// before least-fixpoint rounds.
func xaO2ComputeTotaltblWith(mod any, mresTbl any) any {
	names := xaCmodXcmfunord(mod)
	funs := xaCmodXcmfuns(mod)
	globs := xaCmodXcmglobs(mod)
	tt := xaCmodTyptbl(mod)
	ftypes := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	stypes := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	cands := xaO2TotalSeedCandsWith(
		names,
		funs,
		xaCmodFncaps(mod),
		globs,
		xaCmodTraceFn(mod),
		ftypes,
		stypes,
		mresTbl,
		nil,
	)
	if (cands == nil) {
		return nil
	} else {
		candset := xaO2TotalCandsetLoop(cands, nil)
		viable1 := xaO2TotalPrefilter(cands, candset, funs, ftypes, stypes, globs, nil)
		if (viable1 == nil) {
			return nil
		} else {
			candset2 := xaO2TotalCandsetLoop(viable1, nil)
			viable2 := xaO2TotalPrefilter(viable1, candset2, funs, ftypes, stypes, globs, nil)
			if (viable2 == nil) {
				return nil
			} else {
				return xaO2TotalRounds(viable2, nil, 0, funs, ftypes, stypes, globs)
			}
		}
	}
}

// True iff no declared parameter type in `ptypes` carries a runtime guard: absent or `0` is `any`, and `bool`
// accepts every value, so the compiled entry checks nothing.
func xaO2PtypesGuardFreeP(ptypes any) any {
	if (ptypes == nil) {
		return true
	} else if ((alHead(ptypes) == nil) || alEqual(alHead(ptypes), 0) || alEqual(alHead(ptypes), "bool")) {
		return xaO2PtypesGuardFreeP(alTail(ptypes))
	} else {
		return nil
	}
}

// Restricts `totaltbl` to callees whose declared parameters carry no runtime guard. A `--no-typecheck` rewriter
// runs without a type table, so it cannot match call arguments against parameter guards that every compiled
// build still emits; a call to a guarded total function stays (its guard may trap) instead of being dropped.
func xaO2TotalGuardFree(names any, totaltbl any, ftypes any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		fn := alHead(names)
		fhit := xaSbGetVal(fn, ftypes)
		keep := alAnd(
			xaSbHasP(fn, totaltbl),
			func() any {
				return xaO2PtypesGuardFreeP(func() any { if (fhit == nil) { return nil }; return alHead(fhit) }())
			},
		)
		return xaO2TotalGuardFree(
			alTail(names),
			totaltbl,
			ftypes,
			func() any { if alTruthy(keep) { return xaSbPut(fn, true, acc) }; return acc }(),
		)
	}
}

// Recognizes indexed container types (`str`, `vec`, typed numeric vecs, `slice`) tracked by `-O2`
// bounds-check elimination.
func xaO2BceCtrTypP(tp any) any {
	return (alEqual(tp, "str") ||
		alEqual(tp, "vec") ||
		alEqual(tp, "i64-vec") ||
		alEqual(tp, "f64-vec") ||
		alEqual(tp, "f32-vec") ||
		alEqual(tp, "i32-vec") ||
		alEqual(tp, "u8-vec") ||
		alEqual(tp, "slice"))
}

// Maps each length builtin to the container type whose length it returns (`"any"` for polymorphic `len`).
func xaO2BceLenOpTyp(hn any) any {
	if alEqual(hn, "len") {
		return "any"
	} else if alEqual(hn, "string-length") {
		return "str"
	} else if alEqual(hn, "vec-len") {
		return "vec"
	} else if alEqual(hn, "i64-vec-len") {
		return "i64-vec"
	} else if alEqual(hn, "f64-vec-len") {
		return "f64-vec"
	} else if alEqual(hn, "f32-vec-len") {
		return "f32-vec"
	} else if alEqual(hn, "i32-vec-len") {
		return "i32-vec"
	} else if alEqual(hn, "u8-vec-len") {
		return "u8-vec"
	} else if alEqual(hn, "slice-len") {
		return "slice"
	} else {
		return nil
	}
}

// Identifies length builtins (`*-len`, `string-length`, `map-len`) whose result is guaranteed `>= 0`.
func xaO2BceGe0LenOpP(hn any) any {
	return ((!(xaO2BceLenOpTyp(hn) == nil)) || alEqual(hn, "map-len"))
}

// Verifies a builtin name is shadowed by neither local binders nor user function definitions during BCE.
func xaO2BceUnshadBiP(hn any, shad any, funs any) any {
	return ((xaSbHasP(hn, shad) == nil) && (xaSbHasP(hn, funs) == nil))
}

// Tests whether an AVL map entry exists and stores a non-nil boolean fact.
func xaO2BceAvlTrue(nm any, set any) any {
	return (!(xaSbGetVal(nm, set) == nil))
}

// Removes a key from a BCE fact map if present and collapses an empty result back to `nil` to keep empty tables canonical.
func xaO2BceDelKey(m any, nm any) any {
	if (m == nil) {
		return nil
	} else if alHas(m, nm) {
		m2 := alDel(m, nm)
		if (alLen(m2) == 0) {
			return nil
		} else {
			return m2
		}
	} else {
		return m
	}
}

// Extracts the shadowed-names AVL set from slot 0 of a BCE refinement environment (`benv`).
func xaO2BceEnvShad(benv any) any {
	return nth(0, benv)
}

// Extracts the local gradual type environment from slot 1 of a BCE environment (`benv`).
func xaO2BceEnvTenv(benv any) any {
	return nth(1, benv)
}

// Extracts the proven non-negative (`>= 0`) variable set from slot 2 of a BCE environment (`benv`).
func xaO2BceEnvGe0(benv any) any {
	return nth(2, benv)
}

// Extracts the `var <= (len ctr)` relation map from slot 3 of a BCE environment (`benv`).
func xaO2BceEnvLelen(benv any) any {
	return nth(3, benv)
}

// Extracts the strict upper-bound (`var < bnd`) map from slot 4 of a BCE environment (`benv`).
func xaO2BceEnvLtbnd(benv any) any {
	return nth(4, benv)
}

// Extracts the proven constant upper-bound (`var <= k`) map from slot 5 of a BCE environment (`benv`).
func xaO2BceEnvMaxk(benv any) any {
	return nth(5, benv)
}

// Constructs a 6-slot BCE path-refinement environment `(shad tenv ge0 lelen ltbnd maxk)`.
func xaO2BceEnvMk(shad any, tenv any, ge0 any, lelen any, ltbnd any, maxk any) any {
	return []any{shad, tenv, ge0, lelen, ltbnd, maxk}
}

// Maps container type predicates (`stringp`, `vecp`, `*-vecp`, `slicep`) to the container type they refine
// on true paths.
func xaO2BcePredTyp(hn any) any {
	if alEqual(hn, "stringp") {
		return "str"
	} else if alEqual(hn, "vecp") {
		return "vec"
	} else if alEqual(hn, "i64-vecp") {
		return "i64-vec"
	} else if alEqual(hn, "f64p") {
		return "f64"
	} else if alEqual(hn, "f64-vecp") {
		return "f64-vec"
	} else if alEqual(hn, "f32-vecp") {
		return "f32-vec"
	} else if alEqual(hn, "i32-vecp") {
		return "i32-vec"
	} else if alEqual(hn, "u8-vecp") {
		return "u8-vec"
	} else if alEqual(hn, "slicep") {
		return "slice"
	} else {
		return nil
	}
}

// Records a strict upper-bound relation `nm < bnd` (`('var . v)` or `('len . ctr)`) in `ltbnd`.
func xaO2BceAddLtbnd(nm any, bnd any, ltbnd any) any {
	cur := xaSbGetVal(nm, ltbnd)
	return xaAvlPut(nm, alCons(bnd, cur), ltbnd)
}

// Records that integer variable `nm <= (len vk)` in `lelen`, deduplicating container names.
func xaO2BceAddLelen(nm any, vk any, lelen any) any {
	cur := xaSbGetVal(nm, lelen)
	if alTruthy(xaStrInListP(vk, cur)) {
		return lelen
	} else {
		return xaAvlPut(nm, alCons(vk, cur), lelen)
	}
}

// Tightens a variable's proven constant upper bound `nm <= k` in `maxk` when `k` is within safe fixnum limits.
func xaO2BceAddMaxk(nm any, k any, maxk any) any {
	if ((numberp(k) == nil) || (k < -1048576) || (k > 1000000000)) {
		return maxk
	} else {
		v := xaSbGetVal(nm, maxk)
		if ((!(v == nil)) && numberp(v) && (v <= k)) {
			return maxk
		} else {
			return xaAvlPut(nm, k, maxk)
		}
	}
}

// Normalizes comparison ops (`<`, `<=`, `>`, `>=`, `=`, and `fx*` variants) under branch truth polarity `wt`.
func xaO2BceCmpOp(hn any, wt any) any {
	if (alEqual(hn, "fx<") || alEqual(hn, "<")) {
		if alTruthy(wt) {
			return alSym("lt")
		} else {
			return alSym("ge")
		}
	} else if (alEqual(hn, "fx<=") || alEqual(hn, "<=")) {
		if alTruthy(wt) {
			return alSym("le")
		} else {
			return alSym("gt")
		}
	} else if (alEqual(hn, "fx>") || alEqual(hn, ">")) {
		if alTruthy(wt) {
			return alSym("gt")
		} else {
			return alSym("le")
		}
	} else if (alEqual(hn, "fx>=") || alEqual(hn, ">=")) {
		if alTruthy(wt) {
			return alSym("ge")
		} else {
			return alSym("lt")
		}
	} else if (alTruthy(wt) && (alEqual(hn, "fx=") || alEqual(hn, "="))) {
		return alSym("eq")
	} else {
		return nil
	}
}

// Tests whether a comparison builtin is a fixnum-only `fx*` comparison (which also refines operands to `i64`).
func xaO2BceFxCmpOpP(hn any) any {
	return (alEqual(hn, "fx<") ||
		alEqual(hn, "fx<=") ||
		alEqual(hn, "fx>") ||
		alEqual(hn, "fx>=") ||
		alEqual(hn, "fx="))
}

// Checks whether a variable is already proven to be a fixnum (via `tenv=1` or membership in `ge0`).
func xaO2BceKnownFixP(nm any, benv any) any {
	return alOr(
		alEqual(xaTypEnvGet(nm, xaO2BceEnvTenv(benv)), 1),
		func() any {
			return xaO2BceAvlTrue(nm, xaO2BceEnvGe0(benv))
		},
	)
}

// Recognizes an unshadowed `(<len-op> ctr)` call on an unmutated variable and returns `(ctr-type . var-name)`.
func xaO2BceLenCallVar(expr any, shad any, funs any, mset any) any {
	if (pairp(expr) && symbolp(alHead(expr)) && pairp(alTail(expr)) && (alTail(alTail(expr)) == nil)) {
		hn := alStr(alHead(expr))
		a0 := nth(1, expr)
		ltp := xaO2BceLenOpTyp(hn)
		if ((!(ltp == nil)) &&
			alTruthy(xaO2BceUnshadBiP(hn, shad, funs)) &&
			symbolp(a0) &&
			(!(alEqual(alStr(a0), "t"))) &&
			(!(alEqual(alStr(a0), "nil"))) &&
			(xaSbHasP(alStr(a0), mset) == nil)) {
			return alCons(ltp, alStr(a0))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Path-refines `benv` from an `e1 < e2` or `e1 <= e2` fact (deriving `ge0`, `maxk`, `lelen`, and `ltbnd`
// including `len - k`).
func xaO2BceNarrowCmpLt(cop any, isfx any, e1 any, e2 any, benv any, funs any, mset any) any {
	shad := xaO2BceEnvShad(benv)
	tenv := xaO2BceEnvTenv(benv)
	ge0 := xaO2BceEnvGe0(benv)
	lelen := xaO2BceEnvLelen(benv)
	ltbnd := xaO2BceEnvLtbnd(benv)
	maxk := xaO2BceEnvMaxk(benv)
	if (numberp(e1) && alTruthy(xaFixnumFits(e1))) {
		if (symbolp(e2) && (xaSbHasP(alStr(e2), mset) == nil)) {
			nm2 := alStr(e2)
			ntenv2 := func() any { if alTruthy(isfx) { return xaAvlPut(nm2, 1, tenv) }; return tenv }()
			nge2 := func() any {
				if ((alTruthy(isfx) || alTruthy(xaO2BceKnownFixP(nm2, benv))) &&
					((alEq(cop, alSym("lt")) && (e1 >= -1)) || (alEq(cop, alSym("le")) && (e1 >= 0)))) {
					return xaAvlPut(nm2, true, ge0)
				} else {
					return ge0
				}
			}()
			return xaO2BceEnvMk(shad, ntenv2, nge2, lelen, ltbnd, maxk)
		} else {
			return benv
		}
	} else if ((symbolp(e1) == nil) || (!(xaSbHasP(alStr(e1), mset) == nil))) {
		return benv
	} else {
		nm := alStr(e1)
		ntenv := func() any { if alTruthy(isfx) { return xaAvlPut(nm, 1, tenv) }; return tenv }()
		isfix := alOr(isfx, func() any { return xaO2BceKnownFixP(nm, benv) })
		if (numberp(e2) && alTruthy(xaFixnumFits(e2))) {
			ub := func() any { if alEq(cop, alSym("lt")) { return (e2 - 1) }; return e2 }()
			return xaO2BceEnvMk(
				shad,
				ntenv,
				ge0,
				lelen,
				ltbnd,
				func() any { if alTruthy(isfix) { return xaO2BceAddMaxk(nm, ub, maxk) }; return maxk }(),
			)
		} else if symbolp(e2) {
			nltb := func() any { if (xaSbHasP(alStr(e2), mset) == nil) { return xaO2BceAddLtbnd(nm, alCons(alSym("var"), alStr(e2)), ltbnd) }; return ltbnd }()
			return xaO2BceEnvMk(shad, ntenv, ge0, lelen, nltb, maxk)
		} else {
			lc := xaO2BceLenCallVar(e2, shad, funs, mset)
			if (!(lc == nil)) {
				nlel := func() any { if alTruthy(isfix) { return xaO2BceAddLelen(nm, alTail(lc), lelen) }; return lelen }()
				return xaO2BceEnvMk(
					shad,
					ntenv,
					ge0,
					nlel,
					xaO2BceAddLtbnd(nm, alCons(alSym("len"), alTail(lc)), ltbnd),
					maxk,
				)
			} else if (pairp(e2) && symbolp(alHead(e2)) && alEqual(xaListLen(alTail(e2)), 2)) {
				rhn := alStr(alHead(e2))
				if ((alEqual(rhn, "fx-") || alEqual(rhn, "-")) && alTruthy(xaO2BceUnshadBiP(rhn, shad, funs))) {
					ra0 := nth(1, e2)
					rk := nth(2, e2)
					if (numberp(rk) && (rk >= 0) && alTruthy(xaFixnumFits(rk))) {
						rlc := xaO2BceLenCallVar(ra0, shad, funs, mset)
						if (!(rlc == nil)) {
							nlel := func() any { if alTruthy(isfix) { return xaO2BceAddLelen(nm, alTail(rlc), lelen) }; return lelen }()
							return xaO2BceEnvMk(
								shad,
								ntenv,
								ge0,
								nlel,
								xaO2BceAddLtbnd(nm, alCons(alSym("len"), alTail(rlc)), ltbnd),
								maxk,
							)
						} else if (symbolp(ra0) &&
							(xaSbHasP(alStr(ra0), mset) == nil) &&
							alTruthy(xaO2BceAvlTrue(alStr(ra0), ge0))) {
							return xaO2BceEnvMk(
								shad,
								ntenv,
								ge0,
								lelen,
								xaO2BceAddLtbnd(nm, alCons(alSym("var"), alStr(ra0)), ltbnd),
								maxk,
							)
						} else {
							return xaO2BceEnvMk(shad, ntenv, ge0, lelen, ltbnd, maxk)
						}
					} else {
						return xaO2BceEnvMk(shad, ntenv, ge0, lelen, ltbnd, maxk)
					}
				} else {
					return xaO2BceEnvMk(shad, ntenv, ge0, lelen, ltbnd, maxk)
				}
			} else {
				return xaO2BceEnvMk(shad, ntenv, ge0, lelen, ltbnd, maxk)
			}
		}
	}
}

// Path-refines `benv` from an `e1 = e2` equality against a non-negative constant or container `(len ctr)`.
func xaO2BceNarrowCmpEq(isfx any, e1 any, e2 any, benv any, funs any, mset any) any {
	shad := xaO2BceEnvShad(benv)
	tenv := xaO2BceEnvTenv(benv)
	ge0 := xaO2BceEnvGe0(benv)
	lelen := xaO2BceEnvLelen(benv)
	maxk := xaO2BceEnvMaxk(benv)
	if (symbolp(e1) &&
		(xaSbHasP(alStr(e1), mset) == nil) &&
		numberp(e2) &&
		(e2 >= 0) &&
		alTruthy(xaFixnumFits(e2))) {
		nm := alStr(e1)
		ntenv := func() any { if alTruthy(isfx) { return xaAvlPut(nm, 1, tenv) }; return tenv }()
		if (alTruthy(isfx) || alTruthy(xaO2BceKnownFixP(nm, benv))) {
			return xaO2BceEnvMk(
				shad,
				ntenv,
				xaAvlPut(nm, true, ge0),
				lelen,
				xaO2BceEnvLtbnd(benv),
				xaO2BceAddMaxk(nm, e2, maxk),
			)
		} else {
			return benv
		}
	} else if (symbolp(e2) &&
		(xaSbHasP(alStr(e2), mset) == nil) &&
		numberp(e1) &&
		(e1 >= 0) &&
		alTruthy(xaFixnumFits(e1))) {
		nm := alStr(e2)
		ntenv := func() any { if alTruthy(isfx) { return xaAvlPut(nm, 1, tenv) }; return tenv }()
		if (alTruthy(isfx) || alTruthy(xaO2BceKnownFixP(nm, benv))) {
			return xaO2BceEnvMk(
				shad,
				ntenv,
				xaAvlPut(nm, true, ge0),
				lelen,
				xaO2BceEnvLtbnd(benv),
				xaO2BceAddMaxk(nm, e1, maxk),
			)
		} else {
			return benv
		}
	} else {
		lc2 := func() any { if (symbolp(e1) && (xaSbHasP(alStr(e1), mset) == nil)) { return xaO2BceLenCallVar(e2, shad, funs, mset) }; return nil }()
		if (!(lc2 == nil)) {
			nm := alStr(e1)
			ntenv := func() any { if alTruthy(isfx) { return xaAvlPut(nm, 1, tenv) }; return tenv }()
			if (alTruthy(isfx) || alTruthy(xaO2BceKnownFixP(nm, benv))) {
				return xaO2BceEnvMk(
					shad,
					ntenv,
					xaAvlPut(nm, true, ge0),
					xaO2BceAddLelen(nm, alTail(lc2), lelen),
					xaO2BceEnvLtbnd(benv),
					maxk,
				)
			} else {
				return benv
			}
		} else {
			lc1 := func() any { if (symbolp(e2) && (xaSbHasP(alStr(e2), mset) == nil)) { return xaO2BceLenCallVar(e1, shad, funs, mset) }; return nil }()
			if (!(lc1 == nil)) {
				nm := alStr(e2)
				ntenv := func() any { if alTruthy(isfx) { return xaAvlPut(nm, 1, tenv) }; return tenv }()
				if (alTruthy(isfx) || alTruthy(xaO2BceKnownFixP(nm, benv))) {
					return xaO2BceEnvMk(
						shad,
						ntenv,
						xaAvlPut(nm, true, ge0),
						xaO2BceAddLelen(nm, alTail(lc1), lelen),
						xaO2BceEnvLtbnd(benv),
						maxk,
					)
				} else {
					return benv
				}
			} else {
				return benv
			}
		}
	}
}

// Explicit-stack path-refiner propagating `and`/`or`/`not`, container predicates, and integer comparisons into `benv`.
func xaO2BceNarrowLoop(wl any, benv any, funs any, mset any) any {
	if (wl == nil) {
		return benv
	} else {
		it := alHead(wl)
		rem := alTail(wl)
		e := alHead(it)
		wt := alTail(it)
		if ((pairp(e) == nil) || (symbolp(alHead(e)) == nil)) {
			return xaO2BceNarrowLoop(rem, benv, funs, mset)
		} else {
			hn := alStr(alHead(e))
			args := alTail(e)
			shad := xaO2BceEnvShad(benv)
			if (alTruthy(wt) && alEqual(hn, "and")) {
				return xaO2BceNarrowLoop(xaAirOptKdAddRefAliases(reverse(args), true, rem), benv, funs, mset)
			} else if ((wt == nil) && alEqual(hn, "or")) {
				return xaO2BceNarrowLoop(xaAirOptKdAddRefAliases(reverse(args), nil, rem), benv, funs, mset)
			} else if ((alEqual(hn, "not") || alEqual(hn, "null")) &&
				pairp(args) &&
				(alTail(args) == nil) &&
				alTruthy(xaO2BceUnshadBiP(hn, shad, funs))) {
				return xaO2BceNarrowLoop(alCons(alCons(alHead(args), (wt == nil)), rem), benv, funs, mset)
			} else if (xaO2BceUnshadBiP(hn, shad, funs) == nil) {
				return xaO2BceNarrowLoop(rem, benv, funs, mset)
			} else {
				pt := func() any { if (alTruthy(wt) && pairp(args) && (alTail(args) == nil)) { return xaO2BcePredTyp(hn) }; return nil }()
				if ((!(pt == nil)) && symbolp(alHead(args)) && (xaSbHasP(alStr(alHead(args)), mset) == nil)) {
					nbenv := xaO2BceEnvMk(
						shad,
						xaAvlPut(alStr(alHead(args)), pt, xaO2BceEnvTenv(benv)),
						xaO2BceEnvGe0(benv),
						xaO2BceEnvLelen(benv),
						xaO2BceEnvLtbnd(benv),
						xaO2BceEnvMaxk(benv),
					)
					return xaO2BceNarrowLoop(rem, nbenv, funs, mset)
				} else if alEqual(xaListLen(args), 2) {
					cop := xaO2BceCmpOp(hn, wt)
					if (cop == nil) {
						return xaO2BceNarrowLoop(rem, benv, funs, mset)
					} else {
						isfx := xaO2BceFxCmpOpP(hn)
						nbenv := func() any {
							if (alEq(cop, alSym("lt")) || alEq(cop, alSym("le"))) {
								return xaO2BceNarrowCmpLt(cop, isfx, alHead(args), nth(1, args), benv, funs, mset)
							} else if alEq(cop, alSym("gt")) {
								return xaO2BceNarrowCmpLt(alSym("lt"), isfx, nth(1, args), alHead(args), benv, funs, mset)
							} else if alEq(cop, alSym("ge")) {
								return xaO2BceNarrowCmpLt(alSym("le"), isfx, nth(1, args), alHead(args), benv, funs, mset)
							} else {
								return xaO2BceNarrowCmpEq(isfx, alHead(args), nth(1, args), benv, funs, mset)
							}
						}()
						return xaO2BceNarrowLoop(rem, nbenv, funs, mset)
					}
				} else {
					return xaO2BceNarrowLoop(rem, benv, funs, mset)
				}
			}
		}
	}
}

// Refines `benv` along the true (`wt=t`) or false (`wt=nil`) branch of a condition expression `tst`.
func xaO2BceNarrow(tst any, wt any, benv any, funs any, mset any) any {
	return xaO2BceNarrowLoop([]any{alCons(tst, wt)}, benv, funs, mset)
}

// Checks whether a variable has an upper bound (`lelen`, `maxk`, or `ltbnd`) preventing `i + k` fixnum overflow.
func xaO2BceVarBoundedP(nm any, benv any) any {
	if (alTruthy(xaO2BceAvlTrue(nm, xaO2BceEnvLelen(benv))) ||
		alTruthy(xaO2BceAvlTrue(nm, xaO2BceEnvMaxk(benv)))) {
		return true
	} else {
		hit := xaAvlGet(nm, xaO2BceEnvLtbnd(benv))
		if ((hit == nil) || (alTail(hit) == nil)) {
			return nil
		} else {
			return xaO2BceLtbndBoundedP(alTail(hit), benv)
		}
	}
}

// Checks whether any `ltbnd` target of a variable is a container length or itself upper-bounded in `lelen`/`maxk`.
func xaO2BceLtbndBoundedP(bnds any, benv any) any {
	if (bnds == nil) {
		return nil
	} else {
		b := alHead(bnds)
		if alEq(alHead(b), alSym("len")) {
			return true
		} else {
			bnm := alTail(b)
			if (alTruthy(xaO2BceAvlTrue(bnm, xaO2BceEnvLelen(benv))) ||
				alTruthy(xaO2BceAvlTrue(bnm, xaO2BceEnvMaxk(benv)))) {
				return true
			} else {
				return xaO2BceLtbndBoundedP(alTail(bnds), benv)
			}
		}
	}
}

// Checks whether an operand is bounded above (safe fixnum constant, bounded variable, or length call) so `+
// k` cannot overflow.
func xaO2BceExprBoundedP(expr any, benv any, funs any, mset any) any {
	if numberp(expr) {
		return alAnd(xaFixnumFits(expr), func() any { return (expr <= 1000000000000) })
	} else if symbolp(expr) {
		return xaO2BceVarBoundedP(alStr(expr), benv)
	} else if (pairp(expr) && symbolp(alHead(expr)) && pairp(alTail(expr)) && (alTail(alTail(expr)) == nil)) {
		hn := alStr(alHead(expr))
		return alAnd(
			xaO2BceGe0LenOpP(hn),
			func() any {
				return xaO2BceUnshadBiP(hn, xaO2BceEnvShad(benv), funs)
			},
		)
	} else {
		return nil
	}
}

// Proves `(+ a k) >= 0` without fixnum overflow when `a` is non-negative/bounded and `0 <= k <= 1024`.
func xaO2BceAddGe0PairP(a any, k any, benv any, funs any, mset any) any {
	if ((numberp(k) == nil) || (k < 0) || (xaFixnumFits(k) == nil)) {
		return nil
	} else if numberp(a) {
		return alAnd(
			(a >= 0),
			func() any {
				return alAnd(
					xaFixnumFits(a),
					func() any {
						return func() any {
							s := (a + k)
							return alAnd((s >= 0), func() any { return xaFixnumFits(s) })
						}()
					},
				)
			},
		)
	} else {
		return alAnd(
			(k <= 1024),
			func() any {
				return alAnd(
					xaO2BceExprBoundedP(a, benv, funs, mset),
					func() any {
						return func() any { if symbolp(a) { return xaO2BceAvlTrue(alStr(a), xaO2BceEnvGe0(benv)) }; return pairp(a) }()
					},
				)
			},
		)
	}
}

// Proves an argument expression is statically `>= 0` (non-negative constant, `ge0` var, length call, or
// bounded `a + k`).
func xaO2BceArgGe0P(expr any, benv any, funs any, mset any) any {
	if numberp(expr) {
		return alAnd((expr >= 0), func() any { return xaFixnumFits(expr) })
	} else if symbolp(expr) {
		return xaO2BceAvlTrue(alStr(expr), xaO2BceEnvGe0(benv))
	} else if ((pairp(expr) == nil) || (symbolp(alHead(expr)) == nil)) {
		return nil
	} else {
		hn := alStr(alHead(expr))
		args := alTail(expr)
		argc := xaListLen(args)
		if (xaO2BceUnshadBiP(hn, xaO2BceEnvShad(benv), funs) == nil) {
			return nil
		} else if alEqual(argc, 1) {
			return xaO2BceGe0LenOpP(hn)
		} else if (alEqual(argc, 2) && (alEqual(hn, "fx+") || alEqual(hn, "+"))) {
			return alOr(
				xaO2BceAddGe0PairP(alHead(args), nth(1, args), benv, funs, mset),
				func() any {
					return xaO2BceAddGe0PairP(nth(1, args), alHead(args), benv, funs, mset)
				},
			)
		} else {
			return nil
		}
	}
}

// Collects `(ctr-type . ctr-var)` pairs proving `expr <= (len ctr)` (handling `(len v)`, `lelen` vars, and `x - c`).
func xaO2BceExprLelenPairs(expr any, benv any, funs any, mset any) any {
	lc := xaO2BceLenCallVar(expr, xaO2BceEnvShad(benv), funs, mset)
	if (!(lc == nil)) {
		return []any{lc}
	} else if symbolp(expr) {
		hit := xaAvlGet(alStr(expr), xaO2BceEnvLelen(benv))
		if (hit == nil) {
			return nil
		} else {
			return xaO2BceWrapAnyVars(alTail(hit), nil)
		}
	} else if (pairp(expr) && symbolp(alHead(expr)) && alEqual(xaListLen(alTail(expr)), 2)) {
		hn := alStr(alHead(expr))
		if ((alEqual(hn, "fx-") || alEqual(hn, "-")) &&
			alTruthy(xaO2BceUnshadBiP(hn, xaO2BceEnvShad(benv), funs))) {
			c := nth(2, expr)
			if (numberp(c) && (c >= 0) && (c <= 1024)) {
				a0 := nth(1, expr)
				lc0 := xaO2BceLenCallVar(a0, xaO2BceEnvShad(benv), funs, mset)
				if (!(lc0 == nil)) {
					return []any{lc0}
				} else if symbolp(a0) {
					hit := xaAvlGet(alStr(a0), xaO2BceEnvLelen(benv))
					if ((!(hit == nil)) && alTruthy(xaO2BceAvlTrue(alStr(a0), xaO2BceEnvGe0(benv)))) {
						return xaO2BceWrapAnyVars(alTail(hit), nil)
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
	} else {
		return nil
	}
}

// Wraps bare container variable names as `("any" . var)` pairs for uniform `lelen` matching.
func xaO2BceWrapAnyVars(vs any, acc any) any {
	if (vs == nil) {
		return acc
	} else {
		return xaO2BceWrapAnyVars(alTail(vs), alCons(alCons("any", alHead(vs)), acc))
	}
}

// Verifies an argument's `lelen` proof matches container argument `vnm` and confirms `vnm` has a valid
// indexed container type.
func xaO2BceLelenMatchVkP(pairs any, vnm any, pt_k any, tenv any) any {
	if (pairs == nil) {
		return nil
	} else {
		p := alHead(pairs)
		ltp := alHead(p)
		lvn := alTail(p)
		if alEqual(lvn, vnm) {
			if alTruthy(xaO2BceCtrTypP(pt_k)) {
				return true
			} else if ((!(alEqual(ltp, "any"))) && alTruthy(xaO2BceCtrTypP(ltp))) {
				return true
			} else {
				thit := xaAvlGet(vnm, tenv)
				return alAnd((!(thit == nil)), func() any { return xaO2BceCtrTypP(alTail(thit)) })
			}
		} else {
			return xaO2BceLelenMatchVkP(alTail(pairs), vnm, pt_k, tenv)
		}
	}
}

// Builds an AVL set of shadowed variable names to purge stale relational BCE facts.
func xaO2BceNamesToSet(names any, acc any) any {
	if ((names == nil) || (pairp(names) == nil)) {
		return acc
	} else {
		x := alHead(names)
		nacc := func() any {
			if symbolp(x) {
				return xaAvlPut(alStr(x), true, acc)
			} else if stringp(x) {
				return xaAvlPut(x, true, acc)
			} else {
				return acc
			}
		}()
		return xaO2BceNamesToSet(alTail(names), nacc)
	}
}

// Removes shadowed container variable names from one variable's `lelen` target list.
func xaO2BceFilterLelenVals(vs any, badset any, acc any) any {
	if (vs == nil) {
		return reverse(acc)
	} else {
		v := alHead(vs)
		return xaO2BceFilterLelenVals(
			alTail(vs),
			badset,
			func() any { if (xaSbHasP(v, badset) == nil) { return alCons(v, acc) }; return acc }(),
		)
	}
}

// Removes bounds referencing shadowed variables from one variable's `ltbnd` target list.
func xaO2BceFilterLtbndVals(bs any, badset any, acc any) any {
	if (bs == nil) {
		return reverse(acc)
	} else {
		b := alHead(bs)
		return xaO2BceFilterLtbndVals(
			alTail(bs),
			badset,
			func() any { if (xaSbHasP(alTail(b), badset) == nil) { return alCons(b, acc) }; return acc }(),
		)
	}
}

// Prunes invalidated variables from each key's `ltbnd` or `lelen` fact list in a BCE map, dropping keys whose entries empty out.
func xaO2BcePurgeKeys(ks any, tr any, islt any, badset any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		val := alGet(tr, k)
		if (val == nil) {
			return xaO2BcePurgeKeys(alTail(ks), tr, islt, badset, acc)
		} else {
			fval := func() any { if alTruthy(islt) { return xaO2BceFilterLtbndVals(val, badset, nil) }; return xaO2BceFilterLelenVals(val, badset, nil) }()
			nacc := func() any {
				if alEqual(fval, val) {
					return acc
				} else if (fval == nil) {
					return xaO2BceDelKey(acc, k)
				} else {
					return xaAvlPut(k, fval, acc)
				}
			}()
			return xaO2BcePurgeKeys(alTail(ks), tr, islt, badset, nacc)
		}
	}
}

// Purges all relational `lelen`/`ltbnd` facts targeting any variable in `names` when those names are rebound.
func xaO2BcePurgeTargetsBenv(names any, benv any) any {
	olel := xaO2BceEnvLelen(benv)
	oltb := xaO2BceEnvLtbnd(benv)
	if ((olel == nil) && (oltb == nil)) {
		return benv
	} else {
		badset := xaO2BceNamesToSet(names, nil)
		if (badset == nil) {
			return benv
		} else {
			nlel := func() any { if (olel == nil) { return nil }; return xaO2BcePurgeKeys(mapKeys(olel), olel, nil, badset, olel) }()
			nltb := func() any { if (oltb == nil) { return nil }; return xaO2BcePurgeKeys(mapKeys(oltb), oltb, true, badset, oltb) }()
			if (alEq(nlel, olel) && alEq(nltb, oltb)) {
				return benv
			} else {
				return xaO2BceEnvMk(
					xaO2BceEnvShad(benv),
					xaO2BceEnvTenv(benv),
					xaO2BceEnvGe0(benv),
					nlel,
					nltb,
					xaO2BceEnvMaxk(benv),
				)
			}
		}
	}
}

// Clears all direct `tenv`/`ge0`/`lelen`/`ltbnd`/`maxk` facts for newly bound/shadowed variable names in `benv`.
func xaO2BceClearNamesBenv(names any, benv any) any {
	if ((names == nil) || (pairp(names) == nil)) {
		return benv
	} else {
		x := alHead(names)
		nm := func() any {
			if symbolp(x) {
				return alStr(x)
			} else if stringp(x) {
				return x
			} else {
				return nil
			}
		}()
		if (nm == nil) {
			return xaO2BceClearNamesBenv(alTail(names), benv)
		} else {
			nshad := xaAvlPut(nm, true, xaO2BceEnvShad(benv))
			ntenv := xaAvlPut(nm, 0, xaO2BceEnvTenv(benv))
			nge0 := xaO2BceDelKey(xaO2BceEnvGe0(benv), nm)
			nlel := xaO2BceDelKey(xaO2BceEnvLelen(benv), nm)
			nltb := xaO2BceDelKey(xaO2BceEnvLtbnd(benv), nm)
			nmx := xaO2BceDelKey(xaO2BceEnvMaxk(benv), nm)
			return xaO2BceClearNamesBenv(alTail(names), xaO2BceEnvMk(nshad, ntenv, nge0, nlel, nltb, nmx))
		}
	}
}

// Soundly updates `benv` on lexical rebinding by clearing direct facts and purging relational bounds on shadowed names.
func xaO2BceShadowNamesBenv(names any, mset any, benv any) any {
	return xaO2BcePurgeTargetsBenv(names, xaO2BceClearNamesBenv(names, benv))
}

// Propagates gradual type, `ge0`, `lelen`, `ltbnd`, and `maxk` facts from an unmutated `let`/`let*` RHS
// into `cur-benv`.
func xaO2BceBindOneFact(vn any, rhs any, outerBenv any, curBenv any, tstate any, funs any, mset any) any {
	if (!(xaSbHasP(vn, mset) == nil)) {
		return curBenv
	} else {
		rt := xaTypInferVal(rhs, xaO2BceEnvTenv(outerBenv), tstate)
		ntenv := xaAvlPut(vn, rt, xaO2BceEnvTenv(curBenv))
		nge0 := func() any { if alTruthy(xaO2BceArgGe0P(rhs, outerBenv, funs, mset)) { return xaAvlPut(vn, true, xaO2BceEnvGe0(curBenv)) }; return xaO2BceEnvGe0(curBenv) }()
		ps := xaO2BceExprLelenPairs(rhs, outerBenv, funs, mset)
		nlel := xaO2BceAddLelenList(vn, ps, xaO2BceEnvLelen(curBenv))
		nltb := func() any {
			if (symbolp(rhs) && (xaSbHasP(alStr(rhs), mset) == nil)) {
				rhit := xaAvlGet(alStr(rhs), xaO2BceEnvLtbnd(outerBenv))
				if ((rhit == nil) || (alTail(rhit) == nil)) {
					return xaO2BceEnvLtbnd(curBenv)
				} else {
					return xaAvlPut(vn, alTail(rhit), xaO2BceEnvLtbnd(curBenv))
				}
			} else {
				return xaO2BceEnvLtbnd(curBenv)
			}
		}()
		nmx := func() any {
			if (numberp(rhs) && alTruthy(xaFixnumFits(rhs))) {
				return xaO2BceAddMaxk(vn, rhs, xaO2BceEnvMaxk(curBenv))
			} else if (symbolp(rhs) && (xaSbHasP(alStr(rhs), mset) == nil)) {
				mhit := xaAvlGet(alStr(rhs), xaO2BceEnvMaxk(outerBenv))
				if ((!(mhit == nil)) && numberp(alTail(mhit))) {
					return xaO2BceAddMaxk(vn, alTail(mhit), xaO2BceEnvMaxk(curBenv))
				} else {
					return xaO2BceEnvMaxk(curBenv)
				}
			} else {
				return xaO2BceEnvMaxk(curBenv)
			}
		}()
		return xaO2BceEnvMk(xaO2BceEnvShad(curBenv), ntenv, nge0, nlel, nltb, nmx)
	}
}

// Inserts every container variable from a list of `lelen` pairs into `vn`'s `lelen` entry.
func xaO2BceAddLelenList(vn any, ps any, lelen any) any {
	if (ps == nil) {
		return lelen
	} else {
		return xaO2BceAddLelenList(vn, alTail(ps), xaO2BceAddLelen(vn, alTail(alHead(ps)), lelen))
	}
}

// Counts occurrences of variable `nm` in a `let` binding list to guard against duplicate-binder unsoundness.
func xaO2BceCountBnd(bnds any, nm any, cnt any) any {
	if (bnds == nil) {
		return cnt
	} else if alEqual(alStr(xaMacBndVar(alHead(bnds))), nm) {
		return xaO2BceCountBnd(alTail(bnds), nm, (cnt + 1))
	} else {
		return xaO2BceCountBnd(alTail(bnds), nm, cnt)
	}
}

// Propagates BCE facts across all non-duplicate parallel `let` bindings.
func xaO2BceBindLetFacts(bnds any, allb any, outerBenv any, curBenv any, tstate any, funs any, mset any) any {
	if (bnds == nil) {
		return curBenv
	} else {
		b0 := alHead(bnds)
		if ((pairp(b0) == nil) || (pairp(alTail(b0)) == nil)) {
			return xaO2BceBindLetFacts(alTail(bnds), allb, outerBenv, curBenv, tstate, funs, mset)
		} else {
			vn := alStr(xaMacBndVar(b0))
			nb := func() any { if (xaO2BceCountBnd(allb, vn, 0) > 1) { return curBenv }; return xaO2BceBindOneFact(vn, nth(1, b0), outerBenv, curBenv, tstate, funs, mset) }()
			return xaO2BceBindLetFacts(alTail(bnds), allb, outerBenv, nb, tstate, funs, mset)
		}
	}
}

// Checks that a self-recursive call passes both bound parameter `j` and container parameter `k` unchanged
// and unshadowed.
func xaO2BceSelfPairOkP(args any, pnames any, j any, k any, pshad any) any {
	pnj := nth(j, pnames)
	pnk := nth(k, pnames)
	aj := nth(j, args)
	ak := nth(k, args)
	return (symbolp(aj) &&
		alEqual(alStr(aj), pnj) &&
		(xaSbHasP(pnj, pshad) == nil) &&
		symbolp(ak) &&
		alEqual(alStr(ak), pnk) &&
		(xaSbHasP(pnk, pshad) == nil))
}

// Retains only `(j . k)` `lelen` candidate pairs that a self-recursive call preserves unchanged.
func xaO2BceSelfFilterLelen(pairs any, args any, pnames any, pshad any, acc any) any {
	if (pairs == nil) {
		return reverse(acc)
	} else {
		pr := alHead(pairs)
		if alTruthy(xaO2BceSelfPairOkP(args, pnames, alHead(pr), alTail(pr), pshad)) {
			return xaO2BceSelfFilterLelen(alTail(pairs), args, pnames, pshad, alCons(pr, acc))
		} else {
			return xaO2BceSelfFilterLelen(alTail(pairs), args, pnames, pshad, acc)
		}
	}
}

// Filters `(j . k)` `lelen` candidate pairs against an external call site's proven `arg_j <= (len arg_k)` facts.
func xaO2BceFilterExtLelen(pairs any, args any, ptypes any, benv any, funs any, mset any, acc any) any {
	if (pairs == nil) {
		return reverse(acc)
	} else {
		pr := alHead(pairs)
		j := alHead(pr)
		k := alTail(pr)
		ak := nth(k, args)
		ok := alAnd(
			symbolp(ak),
			func() any {
				return func() any {
					vnm := alStr(ak)
					return alAnd(
						(!(alEqual(vnm, "t"))),
						func() any {
							return alAnd(
								(!(alEqual(vnm, "nil"))),
								func() any {
									return alAnd(
										(xaSbHasP(vnm, mset) == nil),
										func() any {
											return func() any {
												ps := xaO2BceExprLelenPairs(nth(j, args), benv, funs, mset)
												pt_k := func() any { if (ptypes == nil) { return 0 }; return nth(k, ptypes) }()
												return xaO2BceLelenMatchVkP(ps, vnm, pt_k, xaO2BceEnvTenv(benv))
											}()
										},
									)
								},
							)
						},
					)
				}()
			},
		)
		if alTruthy(ok) {
			return xaO2BceFilterExtLelen(alTail(pairs), args, ptypes, benv, funs, mset, alCons(pr, acc))
		} else {
			return xaO2BceFilterExtLelen(alTail(pairs), args, ptypes, benv, funs, mset, acc)
		}
	}
}

// Verifies an incremented loop index `i + k` is guarded by `i < (len ctr)` or `i < bound_j` for a proven `lelen` pair.
func xaO2BceSelfLelenUbP(ltb any, pshad any, ge0 any, lepairs any, pnames any) any {
	if (ltb == nil) {
		return nil
	} else {
		b := alHead(ltb)
		if alEq(alHead(b), alSym("len")) {
			if (alTruthy(xaStrInListP(alTail(b), pnames)) && (xaSbHasP(alTail(b), pshad) == nil)) {
				return true
			} else {
				return xaO2BceSelfLelenUbP(alTail(ltb), pshad, ge0, lepairs, pnames)
			}
		} else {
			bj := alTail(b)
			if ((xaSbHasP(bj, pshad) == nil) &&
				alTruthy(xaO2BceAvlTrue(bj, ge0)) &&
				alTruthy(xaO2BceHasPjInPairsP(bj, pnames, lepairs))) {
				return true
			} else {
				return xaO2BceSelfLelenUbP(alTail(ltb), pshad, ge0, lepairs, pnames)
			}
		}
	}
}

// Checks whether parameter name `pj` is the upper-bound variable of any active `(j . k)` `lelen` pair.
func xaO2BceHasPjInPairsP(pj any, pnames any, lepairs any) any {
	if (lepairs == nil) {
		return nil
	} else {
		pr := alHead(lepairs)
		if alEqual(nth(alHead(pr), pnames), pj) {
			return true
		} else {
			return xaO2BceHasPjInPairsP(pj, pnames, alTail(lepairs))
		}
	}
}

// Proves a self-recursive step `(fx+ i k)` (`1 <= k <= 1024`) stays `>= 0` without overflow because `i` is
// `ge0` and upper-bounded (by a parameter's length, a bounded parameter, or a constant `maxk`).
func xaO2BceSelfStepGe0P(arg any, pn any, pshad any, benv any, lepairs any, funs any, pnames any) any {
	if ((pairp(arg) == nil) || (symbolp(alHead(arg)) == nil)) {
		return nil
	} else {
		hn := alStr(alHead(arg))
		args := alTail(arg)
		if ((!(alEqual(xaListLen(args), 2))) || (xaO2BceUnshadBiP(hn, xaO2BceEnvShad(benv), funs) == nil)) {
			return nil
		} else if (alEqual(hn, "fx+") || alEqual(hn, "+")) {
			a0 := alHead(args)
			a1 := nth(1, args)
			k := func() any {
				if (symbolp(a0) && alEqual(alStr(a0), pn) && (xaSbHasP(pn, pshad) == nil)) {
					return a1
				} else if (symbolp(a1) && alEqual(alStr(a1), pn) && (xaSbHasP(pn, pshad) == nil)) {
					return a0
				} else {
					return nil
				}
			}()
			if (numberp(k) && (k >= 1) && (k <= 1024)) {
				lhit := xaAvlGet(pn, xaO2BceEnvLtbnd(benv))
				ge0 := xaO2BceEnvGe0(benv)
				return alAnd(
					xaO2BceAvlTrue(pn, ge0),
					func() any {
						return alOr(
							xaO2BceAvlTrue(pn, xaO2BceEnvMaxk(benv)),
							func() any {
								return alAnd(
									(!(lhit == nil)),
									func() any {
										return xaO2BceSelfLelenUbP(alTail(lhit), pshad, ge0, lepairs, pnames)
									},
								)
							},
						)
					},
				)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Intersects `ge0` parameter flags on a self-recursive call, allowing unchanged pass-through, `>= 0` const,
// or guarded `i + k` steps. `ps` walks the parameter names in step with `flags` and `args`; `pnames` stays the
// whole list, which the step bound check searches.
func xaO2BceMergeSelfGe0(flags any, args any, ps any, pnames any, pshad any, benv any, lepairs any, funs any, acc any) any {
	if (flags == nil) {
		return reverse(acc)
	} else {
		flg := alHead(flags)
		if alEqual(flg, 0) {
			return xaO2BceMergeSelfGe0(
				alTail(flags),
				alTail(args),
				alTail(ps),
				pnames,
				pshad,
				benv,
				lepairs,
				funs,
				alCons(0, acc),
			)
		} else {
			a0 := alHead(args)
			pn := alHead(ps)
			ok := alOr(
				(symbolp(a0) && alEqual(alStr(a0), pn) && (xaSbHasP(pn, pshad) == nil)),
				func() any {
					return alOr(
						alAnd(
							numberp(a0),
							func() any {
								return alAnd((a0 >= 0), func() any { return xaFixnumFits(a0) })
							},
						),
						func() any {
							return xaO2BceSelfStepGe0P(a0, pn, pshad, benv, lepairs, funs, pnames)
						},
					)
				},
			)
			return xaO2BceMergeSelfGe0(
				alTail(flags),
				alTail(args),
				alTail(ps),
				pnames,
				pshad,
				benv,
				lepairs,
				funs,
				alCons(func() any { if alTruthy(ok) { return 1 }; return 0 }(), acc),
			)
		}
	}
}

// Intersects `ge0` parameter flags on an external call site using `xa-o2-bce-arg-ge0-p`.
func xaO2BceMergeExtGe0(flags any, args any, benv any, funs any, mset any, acc any) any {
	if (flags == nil) {
		return reverse(acc)
	} else {
		flg := alHead(flags)
		if alEqual(flg, 0) {
			return xaO2BceMergeExtGe0(alTail(flags), alTail(args), benv, funs, mset, alCons(0, acc))
		} else {
			ok := xaO2BceArgGe0P(alHead(args), benv, funs, mset)
			return xaO2BceMergeExtGe0(
				alTail(flags),
				alTail(args),
				benv,
				funs,
				mset,
				alCons(func() any { if alTruthy(ok) { return 1 }; return 0 }(), acc),
			)
		}
	}
}

// Marks a function as escaped (first-class value or arity mismatch) in the BCE table, clearing all its
// range invariants.
func xaO2BceMarkEsc(nm any, tbl any) any {
	ent := xaSbGetVal(nm, tbl)
	if (ent == nil) {
		return tbl
	} else if alTruthy(nth(0, ent)) {
		return tbl
	} else {
		return xaSbPut(nm, []any{true, nth(1, ent), nil, nil, nil, nil}, tbl)
	}
}

// Return true if every flag in a BCE `ge0` flag list is already `0`.
func xaO2BceFlagsAllZeroP(fs any) any {
	if (fs == nil) {
		return true
	} else if alEqual(alHead(fs), 1) {
		return nil
	} else {
		return xaO2BceFlagsAllZeroP(alTail(fs))
	}
}

// Records a direct call site against the BCE table in `lelen`, `ge0`, or `both` mode for fixpoint convergence.
func xaO2BceRecordCall(hn any, args any, curfn any, mode any, benv any, pshad any, mset any, funs any, finfo any, tstate any, tbl any) any {
	ent := xaSbGetVal(hn, tbl)
	if (ent == nil) {
		return tbl
	} else if alTruthy(nth(0, ent)) {
		return tbl
	} else {
		frec := xaSbGetVal(hn, funs)
		if (!(alEqual(xaListLen(args), nth(1, frec)))) {
			return xaO2BceMarkEsc(hn, tbl)
		} else {
			olel := nth(2, ent)
			oge0 := nth(3, ent)
			oseen := nth(1, ent)
			if (alTruthy(oseen) &&
				(olel == nil) &&
				alTruthy(xaO2BceFlagsAllZeroP(oge0)) &&
				(nth(4, ent) == nil) &&
				(nth(5, ent) == nil)) {
				return tbl
			} else {
				fi := xaSbGetVal(hn, finfo)
				pnames := nth(0, fi)
				ptypes := nth(1, fi)
				rel := xaO2BceRelMerge(hn, args, curfn, ent, pshad, mset, funs, finfo, tstate)
				if alEq(mode, alSym("both")) {
					nlel := func() any {
						if (olel == nil) {
							return nil
						} else if alEqual(hn, curfn) {
							return xaO2BceSelfFilterLelen(olel, args, pnames, pshad, nil)
						} else {
							return xaO2BceFilterExtLelen(olel, args, ptypes, benv, funs, mset, nil)
						}
					}()
					nge0 := func() any { if alEqual(hn, curfn) { return xaO2BceMergeSelfGe0(oge0, args, pnames, pnames, pshad, benv, nlel, funs, nil) }; return xaO2BceMergeExtGe0(oge0, args, benv, funs, mset, nil) }()
					nseen := alOr(oseen, func() any { return (!(alEqual(hn, curfn))) })
					return xaSbPut(hn, xaAppendFast([]any{nil, nseen, nlel, nge0}, rel), tbl)
				} else if alEq(mode, alSym("lelen")) {
					nlel := func() any {
						if (olel == nil) {
							return nil
						} else if alEqual(hn, curfn) {
							return xaO2BceSelfFilterLelen(olel, args, pnames, pshad, nil)
						} else {
							return xaO2BceFilterExtLelen(olel, args, ptypes, benv, funs, mset, nil)
						}
					}()
					nseen := alOr(oseen, func() any { return (!(alEqual(hn, curfn))) })
					return xaSbPut(hn, xaAppendFast([]any{nil, nseen, nlel, oge0}, rel), tbl)
				} else {
					nge0 := func() any { if alEqual(hn, curfn) { return xaO2BceMergeSelfGe0(oge0, args, pnames, pnames, pshad, benv, olel, funs, nil) }; return xaO2BceMergeExtGe0(oge0, args, benv, funs, mset, nil) }()
					nseen := alOr(oseen, func() any { return (!(alEqual(hn, curfn))) })
					return xaSbPut(hn, xaAppendFast([]any{nil, nseen, olel, nge0}, rel), tbl)
				}
			}
		}
	}
}

// Pushes `and`/`or` operands onto the BCE stack, refining `benv` across short-circuiting left-to-right conditions.
func xaO2BcePushAndor(args any, isand any, benv any, pshad any, funs any, mset any, stk any) any {
	if (args == nil) {
		return stk
	} else if (alTail(args) == nil) {
		return alCons([]any{alHead(args), benv, pshad}, stk)
	} else {
		a0 := alHead(args)
		nb := xaO2BceNarrow(a0, isand, benv, funs, mset)
		return xaO2BcePushAndor(
			alTail(args),
			isand,
			nb,
			pshad,
			funs,
			mset,
			alCons([]any{a0, benv, pshad}, stk),
		)
	}
}

// Pushes `cond` clauses onto the BCE stack, refining each body with its test true and later clauses with
// earlier tests false.
func xaO2BcePushCond(cls any, benv any, pshad any, funs any, globs any, mset any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return xaO2BcePushCond(alTail(cls), benv, pshad, funs, globs, mset, stk)
		} else {
			tst := alHead(cl)
			cbody := alTail(cl)
			isdef := xaO2TfCondKwP(tst, xaO2BceEnvShad(benv), funs, globs)
			tbenv := func() any { if alTruthy(isdef) { return benv }; return xaO2BceNarrow(tst, true, benv, funs, mset) }()
			nbenv := func() any { if (alTruthy(isdef) || alTruthy(xaCondIsDefaultP(tst, xaAvlGet("t", xaO2BceEnvShad(benv))))) { return benv }; return xaO2BceNarrow(tst, nil, benv, funs, mset) }()
			s1 := xaPurePushItems(cbody, tbenv, pshad, stk)
			s2 := func() any { if alTruthy(isdef) { return s1 }; return alCons([]any{tst, benv, pshad}, s1) }()
			return xaO2BcePushCond(alTail(cls), nbenv, pshad, funs, globs, mset, s2)
		}
	}
}

// Pushes `case` clause bodies onto the BCE call-site scanner stack.
func xaO2BcePushCase(cls any, benv any, pshad any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		s1 := func() any { if pairp(cl) { return xaPurePushItems(alTail(cl), benv, pshad, stk) }; return stk }()
		return xaO2BcePushCase(alTail(cls), benv, pshad, s1)
	}
}

// Sequentially pushes `let*` RHSs, shadowing and propagating BCE facts into each subsequent binding and body.
func xaO2BcePushLetstar(bnds any, lbody any, benv any, pshad any, tstate any, funs any, mset any, stk any) any {
	if (bnds == nil) {
		return xaPurePushItems(lbody, benv, pshad, stk)
	} else {
		b0 := alHead(bnds)
		if ((pairp(b0) == nil) || (pairp(alTail(b0)) == nil) || (symbolp(xaMacBndVar(b0)) == nil)) {
			return xaO2BcePushLetstar(alTail(bnds), lbody, benv, pshad, tstate, funs, mset, stk)
		} else {
			vsym := xaMacBndVar(b0)
			vn := alStr(vsym)
			rhs := nth(1, b0)
			s1 := alCons([]any{rhs, benv, pshad}, stk)
			b1 := xaO2BceShadowNamesBenv([]any{vsym}, mset, benv)
			nb0 := xaO2BceBindOneFact(vn, rhs, benv, b1, tstate, funs, mset)
			nb := xaO2BcePurgeTargetsBenv([]any{vn}, nb0)
			return xaO2BcePushLetstar(alTail(bnds), lbody, nb, xaAvlPut(vn, true, pshad), tstate, funs, mset, s1)
		}
	}
}

// Pushes only compound expressions and symbols present in `tbl` onto the BCE call-site scanner stack.
func xaO2BcePushListTbl(xs any, benv any, pshad any, tbl any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		x := alHead(xs)
		return xaO2BcePushListTbl(
			alTail(xs),
			benv,
			pshad,
			tbl,
			func() any { if (pairp(x) || (symbolp(x) && alTruthy(xaSbHasP(alStr(x), tbl)))) { return alCons([]any{x, benv, pshad}, stk) }; return stk }(),
		)
	}
}

// Explicit-stack BCE call-site scanner tracking flow-sensitive `>= 0` and `< (len c)` facts across `if`, `cond`,
// `and`/`or`, `let`/`let*`, and `while`.
func xaO2BceScanLoop(stk any, curfn any, mode any, tstate any, funs any, globs any, mset any, finfo any, tbl any) any {
	if (stk == nil) {
		return tbl
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		expr := nth(0, top)
		benv := nth(1, top)
		pshad := nth(2, top)
		shad := xaO2BceEnvShad(benv)
		if symbolp(expr) {
			nm := alStr(expr)
			if (alTruthy(xaSbHasP(nm, tbl)) && (xaSbHasP(nm, shad) == nil)) {
				return xaO2BceScanLoop(rem, curfn, mode, tstate, funs, globs, mset, finfo, xaO2BceMarkEsc(nm, tbl))
			} else {
				return xaO2BceScanLoop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
			}
		} else if (pairp(expr) == nil) {
			return xaO2BceScanLoop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaO2BceScanLoop(
					xaO2BcePushListTbl(expr, benv, pshad, tbl, rem),
					curfn,
					mode,
					tstate,
					funs,
					globs,
					mset,
					finfo,
					tbl,
				)
			} else {
				__xar_case_k := hd
				switch __xar_case_k {
				case alSym("quote"):
					return xaO2BceScanLoop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
				case alSym("if"):
					argc := xaListLen(args)
					if ((argc < 2) || (argc > 3)) {
						return xaO2BceScanLoop(
							xaO2BcePushListTbl(args, benv, pshad, tbl, rem),
							curfn,
							mode,
							tstate,
							funs,
							globs,
							mset,
							finfo,
							tbl,
						)
					} else {
						tst := alHead(args)
						s1 := func() any {
							if (argc == 3) {
								e2 := nth(2, args)
								if (pairp(e2) || (symbolp(e2) && alTruthy(xaSbHasP(alStr(e2), tbl)))) {
									return alCons([]any{e2, xaO2BceNarrow(tst, nil, benv, funs, mset), pshad}, rem)
								} else {
									return rem
								}
							} else {
								return rem
							}
						}()
						e1 := nth(1, args)
						s2 := func() any { if (pairp(e1) || (symbolp(e1) && alTruthy(xaSbHasP(alStr(e1), tbl)))) { return alCons([]any{e1, xaO2BceNarrow(tst, true, benv, funs, mset), pshad}, s1) }; return s1 }()
						return xaO2BceScanLoop(
							func() any { if (pairp(tst) || (symbolp(tst) && alTruthy(xaSbHasP(alStr(tst), tbl)))) { return alCons([]any{tst, benv, pshad}, s2) }; return s2 }(),
							curfn,
							mode,
							tstate,
							funs,
							globs,
							mset,
							finfo,
							tbl,
						)
					}
				case alSym("and"):
					return xaO2BceScanLoop(
						xaO2BcePushAndor(args, true, benv, pshad, funs, mset, rem),
						curfn,
						mode,
						tstate,
						funs,
						globs,
						mset,
						finfo,
						tbl,
					)
				case alSym("or"):
					return xaO2BceScanLoop(
						xaO2BcePushAndor(args, nil, benv, pshad, funs, mset, rem),
						curfn,
						mode,
						tstate,
						funs,
						globs,
						mset,
						finfo,
						tbl,
					)
				case alSym("cond"):
					return xaO2BceScanLoop(
						xaO2BcePushCond(args, benv, pshad, funs, globs, mset, rem),
						curfn,
						mode,
						tstate,
						funs,
						globs,
						mset,
						finfo,
						tbl,
					)
				case alSym("case"):
					s1 := func() any { if pairp(args) { return alCons([]any{alHead(args), benv, pshad}, xaO2BcePushCase(alTail(args), benv, pshad, rem)) }; return rem }()
					return xaO2BceScanLoop(s1, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
				case alSym("let"):
					if ((pairp(args) == nil) ||
						(pairp(alTail(args)) == nil) ||
						(xaO2ScLetBndsOkP(alHead(args)) == nil)) {
						return xaO2BceScanLoop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
					} else {
						bnds := alHead(args)
						bnames := xaCapLetNames(bnds, nil)
						b1 := xaO2BceShadowNamesBenv(bnames, mset, benv)
						nb0 := xaO2BceBindLetFacts(bnds, bnds, benv, b1, tstate, funs, mset)
						nb := xaO2BcePurgeTargetsBenv(bnames, nb0)
						s1 := xaO2BcePushListTbl(alTail(args), nb, xaSymSetAddList(bnames, pshad), tbl, rem)
						return xaO2BceScanLoop(
							xaO2BcePushListTbl(xaO2CollectRhss(bnds, nil), benv, pshad, tbl, s1),
							curfn,
							mode,
							tstate,
							funs,
							globs,
							mset,
							finfo,
							tbl,
						)
					}
				case alSym("let*"):
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return xaO2BceScanLoop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
					} else {
						return xaO2BceScanLoop(
							xaO2BcePushLetstar(alHead(args), alTail(args), benv, pshad, tstate, funs, mset, rem),
							curfn,
							mode,
							tstate,
							funs,
							globs,
							mset,
							finfo,
							tbl,
						)
					}
				case alSym("mv-let"):
					if ((pairp(args) == nil) ||
						(pairp(alTail(args)) == nil) ||
						(xaAsmProperListP(alHead(args)) == nil) ||
						(xaO2ScAllSymsP(alHead(args)) == nil)) {
						return xaO2BceScanLoop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
					} else {
						vars := alHead(args)
						nb := xaO2BceShadowNamesBenv(vars, mset, benv)
						s1 := alCons([]any{nth(1, args), benv, pshad}, xaO2BcePushListTbl(alTail(alTail(args)), nb, xaSymSetAddList(vars, pshad), tbl, rem))
						return xaO2BceScanLoop(s1, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
					}
				case alSym("lambda"):
					if ((pairp(args) == nil) ||
						(xaAsmProperListP(alHead(args)) == nil) ||
						(xaO2ScAllSymsP(alHead(args)) == nil)) {
						return xaO2BceScanLoop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
					} else {
						ps := alHead(args)
						nb := xaO2BceShadowNamesBenv(ps, mset, benv)
						return xaO2BceScanLoop(
							xaO2BcePushListTbl(alTail(args), nb, xaSymSetAddList(ps, pshad), tbl, rem),
							curfn,
							mode,
							tstate,
							funs,
							globs,
							mset,
							finfo,
							tbl,
						)
					}
				default:
					hn := alStr(hd)
					if ((alLen(hn) > 0) && (alAt(hn, 0) == 95)) {
						if alEqual(hn, "__xa_vec_lit") {
							return xaO2BceScanLoop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
						} else if alEqual(hn, "__xa_while") {
							if (pairp(args) == nil) {
								return xaO2BceScanLoop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
							} else {
								s1 := xaO2BcePushListTbl(
									alTail(args),
									xaO2BceNarrow(alHead(args), true, benv, funs, mset),
									pshad,
									tbl,
									rem,
								)
								return xaO2BceScanLoop(
									alCons([]any{alHead(args), benv, pshad}, s1),
									curfn,
									mode,
									tstate,
									funs,
									globs,
									mset,
									finfo,
									tbl,
								)
							}
						} else if (alEqual(hn, "__xa_setq") || alEqual(hn, "__xa_uniq")) {
							return xaO2BceScanLoop(
								func() any { if pairp(alTail(args)) { return alCons([]any{nth(1, args), benv, pshad}, rem) }; return rem }(),
								curfn,
								mode,
								tstate,
								funs,
								globs,
								mset,
								finfo,
								tbl,
							)
						} else {
							tbl2 := func() any { if (alTruthy(xaSbHasP(hn, tbl)) && (xaSbHasP(hn, shad) == nil)) { return xaO2BceRecordCall(hn, args, curfn, mode, benv, pshad, mset, funs, finfo, tstate, tbl) }; return tbl }()
							return xaO2BceScanLoop(
								xaO2BcePushListTbl(args, benv, pshad, tbl2, rem),
								curfn,
								mode,
								tstate,
								funs,
								globs,
								mset,
								finfo,
								tbl2,
							)
						}
					} else {
						tbl2 := func() any { if (alTruthy(xaSbHasP(hn, tbl)) && (xaSbHasP(hn, shad) == nil)) { return xaO2BceRecordCall(hn, args, curfn, mode, benv, pshad, mset, funs, finfo, tstate, tbl) }; return tbl }()
						return xaO2BceScanLoop(
							xaO2BcePushListTbl(args, benv, pshad, tbl2, rem),
							curfn,
							mode,
							tstate,
							funs,
							globs,
							mset,
							finfo,
							tbl2,
						)
					}
				}
			}
		}
	}
}

// Generates all candidate `(bound-param-idx . ctr-param-idx)` `lelen` pairs for unmutated parameters of a
// `def-` function.
func xaO2BceSeedLelen(pnames any, ptypes any, idx any, allnames any, alltypes any, mset any, seen any, acc any) any {
	if (pnames == nil) {
		return reverse(acc)
	} else {
		pn := alHead(pnames)
		pt := func() any { if (ptypes == nil) { return 0 }; return alHead(ptypes) }()
		rpt := func() any { if (ptypes == nil) { return nil }; return alTail(ptypes) }()
		okj := ((!(alEqual(pn, "nil"))) &&
			(!(alEqual(pn, "t"))) &&
			(xaSbHasP(pn, seen) == nil) &&
			(xaSbHasP(pn, mset) == nil) &&
			(alEqual(pt, 0) || alEqual(pt, 1)))
		nacc := func() any { if alTruthy(okj) { return xaO2BceSeedLelenK(idx, pn, allnames, alltypes, 0, mset, acc) }; return acc }()
		return xaO2BceSeedLelen(
			alTail(pnames),
			rpt,
			(idx + 1),
			allnames,
			alltypes,
			mset,
			xaAvlPut(pn, true, seen),
			nacc,
		)
	}
}

// Pairs candidate bound parameter `j` with every distinct unmutated container-compatible parameter `k`.
func xaO2BceSeedLelenK(j any, pnj any, klist any, ktypes any, k any, mset any, acc any) any {
	if (klist == nil) {
		return acc
	} else {
		pnk := alHead(klist)
		ptk := func() any { if (ktypes == nil) { return 0 }; return alHead(ktypes) }()
		rptk := func() any { if (ktypes == nil) { return nil }; return alTail(ktypes) }()
		okk := alAnd(
			(!(alEqual(j, k))),
			func() any {
				return alAnd(
					(!(alEqual(pnk, "nil"))),
					func() any {
						return alAnd(
							(!(alEqual(pnk, "t"))),
							func() any {
								return alAnd(
									(xaSbHasP(pnk, mset) == nil),
									func() any {
										return alOr(alEqual(ptk, 0), func() any { return xaO2BceCtrTypP(ptk) })
									},
								)
							},
						)
					},
				)
			},
		)
		return xaO2BceSeedLelenK(
			j,
			pnj,
			alTail(klist),
			rptk,
			(k + 1),
			mset,
			func() any { if alTruthy(okk) { return alCons(alCons(j, k), acc) }; return acc }(),
		)
	}
}

// Initializes per-parameter `ge0` candidate flags (`1` for unique unmutated `any`/`i64` params, `0` otherwise).
func xaO2BceSeedGe0(pnames any, ptypes any, mset any, seen any, acc any) any {
	if (pnames == nil) {
		return reverse(acc)
	} else {
		pn := alHead(pnames)
		pt := func() any { if (ptypes == nil) { return 0 }; return alHead(ptypes) }()
		rpt := func() any { if (ptypes == nil) { return nil }; return alTail(ptypes) }()
		ok := ((!(alEqual(pn, "nil"))) &&
			(!(alEqual(pn, "t"))) &&
			(xaSbHasP(pn, seen) == nil) &&
			(xaSbHasP(pn, mset) == nil) &&
			(alEqual(pt, 0) || alEqual(pt, 1)))
		return xaO2BceSeedGe0(
			alTail(pnames),
			rpt,
			mset,
			xaAvlPut(pn, true, seen),
			alCons(func() any { if alTruthy(ok) { return 1 }; return 0 }(), acc),
		)
	}
}

// True for a parameter type that may hold a vector (untyped, an indexed container, or a length-indexed vector).
func xaO2BceVecTypP(pt any) any {
	return alOr(
		alEqual(pt, 0),
		func() any {
			return alOr(
				xaO2BceCtrTypP(pt),
				func() any {
					return alAnd(stringp(pt), func() any { return xaTypIsVecnP(pt) })
				},
			)
		},
	)
}

// Candidate `eql` pairs over the unique, unmutated vector-typed parameters (none past 8 parameters).
func xaO2BceSeedEql(pnames any, ptypes any, mset any) any {
	if (xaListLen(pnames) > 8) {
		return nil
	} else {
		return xaO2BceSeedEqlJ(pnames, ptypes, 0, pnames, ptypes, mset, nil)
	}
}

// Pairs parameter `j` (and each later one) with every later vector-typed parameter.
func xaO2BceSeedEqlJ(ps any, pts any, j any, allnames any, alltypes any, mset any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaO2BceSeedEqlJ(
			alTail(ps),
			func() any { if pairp(pts) { return alTail(pts) }; return nil }(),
			alWrap((j + 1)),
			allnames,
			alltypes,
			mset,
			func() any {
				if alTruthy(xaO2BceRelParamOkP(
					alHead(ps),
					func() any { if pairp(pts) { return alHead(pts) }; return 0 }(),
					allnames,
					mset,
				)) {
					return xaO2BceSeedEqlK(
						alTail(ps),
						func() any { if pairp(pts) { return alTail(pts) }; return nil }(),
						j,
						alWrap((j + 1)),
						allnames,
						mset,
						acc,
					)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Adds the pairs `(j . k)` for every eligible parameter `k` of `ps`.
func xaO2BceSeedEqlK(ps any, pts any, j any, k any, allnames any, mset any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		return xaO2BceSeedEqlK(
			alTail(ps),
			func() any { if pairp(pts) { return alTail(pts) }; return nil }(),
			j,
			alWrap((k + 1)),
			allnames,
			mset,
			func() any {
				if alTruthy(xaO2BceRelParamOkP(
					alHead(ps),
					func() any { if pairp(pts) { return alHead(pts) }; return 0 }(),
					allnames,
					mset,
				)) {
					return alCons(alCons(j, k), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// A parameter may carry a length relation: a vector-typed name occurring once and never mutated.
func xaO2BceRelParamOkP(pn any, pt any, allnames any, mset any) any {
	return alAnd(
		(!(alEqual(pn, "nil"))),
		func() any {
			return alAnd(
				(!(alEqual(pn, "t"))),
				func() any {
					return alAnd(
						(xaSbHasP(pn, mset) == nil),
						func() any {
							return alAnd((xaO2BceNameCount(pn, allnames, 0) == 1), func() any { return xaO2BceVecTypP(pt) })
						},
					)
				},
			)
		},
	)
}

// Occurrences of name `nm` in a parameter name list.
func xaO2BceNameCount(nm any, names any, n any) any {
	if (names == nil) {
		return n
	} else if alEqual(alHead(names), nm) {
		return xaO2BceNameCount(nm, alTail(names), alWrap((n + 1)))
	} else {
		return xaO2BceNameCount(nm, alTail(names), n)
	}
}

// Candidate `lenk` entries `(j . nil)` over the eligible vector-typed parameters.
func xaO2BceSeedLenk(ps any, pts any, j any, allnames any, mset any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaO2BceSeedLenk(
			alTail(ps),
			func() any { if pairp(pts) { return alTail(pts) }; return nil }(),
			alWrap((j + 1)),
			allnames,
			mset,
			func() any {
				if alTruthy(xaO2BceRelParamOkP(
					alHead(ps),
					func() any { if pairp(pts) { return alHead(pts) }; return 0 }(),
					allnames,
					mset,
				)) {
					return alCons(alCons(j, nil), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// `(pnames . ptypes)` of the calling definition `curfn` (nil at top level or without a type table).
func xaO2BceCallerInfo(curfn any, tstate any, funs any) any {
	frec := func() any { if alEqual(curfn, "") { return nil }; return xaSbGetVal(curfn, funs) }()
	fth := func() any { if (frec == nil) { return nil }; return xaSbGetVal(curfn, nth(1, tstate)) }()
	if ((frec == nil) || (fth == nil)) {
		return nil
	} else {
		return alCons(xaBeLeafSpTyList(nth(2, frec), nil), alHead(fth))
	}
}

// Declared type of the caller parameter that argument `arg` names, when the name is a unique caller parameter that
// no inner binder (`pshad`) or assignment (`mset`) rebinds; else nil.
func xaO2BceArgPtype(arg any, pshad any, mset any, cinfo any) any {
	if ((cinfo == nil) || (symbolp(arg) == nil)) {
		return nil
	} else {
		nm := alStr(arg)
		if (alTruthy(xaSbHasP(nm, pshad)) ||
			alTruthy(xaSbHasP(nm, mset)) ||
			(!(xaO2BceNameCount(nm, alHead(cinfo), 0) == 1))) {
			return nil
		} else {
			return xaO2BcePtypeOf(nm, alHead(cinfo), alTail(cinfo))
		}
	}
}

// Type paired with name `nm` in parallel name/type lists.
func xaO2BcePtypeOf(nm any, pnames any, ptypes any) any {
	if ((pnames == nil) || (!pairp(ptypes))) {
		return nil
	} else if alEqual(alHead(pnames), nm) {
		return alHead(ptypes)
	} else {
		return xaO2BcePtypeOf(nm, alTail(pnames), alTail(ptypes))
	}
}

// True when two call arguments are the same unmutated variable.
func xaO2BceSameVarP(a1 any, a2 any, mset any) any {
	return (symbolp(a1) &&
		symbolp(a2) &&
		alEqual(alStr(a1), alStr(a2)) &&
		(!(alEqual(alStr(a1), "nil"))) &&
		(!(alEqual(alStr(a1), "t"))) &&
		(xaSbHasP(alStr(a1), mset) == nil))
}

// True when an outside call's arguments `a1`, `a2` are provably equally long (see the section comment).
func xaO2BceExtEqlP(a1 any, a2 any, pshad any, mset any, cinfo any) any {
	return alOr(
		xaO2BceSameVarP(a1, a2, mset),
		func() any {
			return func() any {
				t1 := xaO2BceArgPtype(a1, pshad, mset, cinfo)
				t2 := xaO2BceArgPtype(a2, pshad, mset, cinfo)
				return alAnd(
					stringp(t1),
					func() any {
						return alAnd(
							stringp(t2),
							func() any {
								return func() any {
									s1 := xaVecnDescSymName(t1)
									s2 := xaVecnDescSymName(t2)
									l1 := xaTypVecnLen(t1)
									l2 := xaTypVecnLen(t2)
									return ((stringp(s1) && alEqual(s1, s2)) || (numberp(l1) && numberp(l2) && (l1 == l2)))
								}()
							},
						)
					},
				)
			}()
		},
	)
}

// True when a self call passes parameter `j` through unchanged (its own unrebound name).
func xaO2BceSelfPassP(args any, pnames any, j any, pshad any) any {
	a := nth(j, args)
	pn := nth(j, pnames)
	return (symbolp(a) && alEqual(alStr(a), pn) && (xaSbHasP(pn, pshad) == nil))
}

// `eql` pairs one call keeps.
func xaO2BceEqlFilter(prs any, args any, pnames any, self any, pshad any, mset any, cinfo any, acc any) any {
	if (prs == nil) {
		return reverse(acc)
	} else {
		j := alHead(alHead(prs))
		k := alTail(alHead(prs))
		ok := func() any {
			if alTruthy(self) {
				return alOr(
					alAnd(
						xaO2BceSelfPassP(args, pnames, j, pshad),
						func() any {
							return xaO2BceSelfPassP(args, pnames, k, pshad)
						},
					),
					func() any {
						return xaO2BceSameVarP(nth(j, args), nth(k, args), mset)
					},
				)
			} else {
				return xaO2BceExtEqlP(nth(j, args), nth(k, args), pshad, mset, cinfo)
			}
		}()
		return xaO2BceEqlFilter(
			alTail(prs),
			args,
			pnames,
			self,
			pshad,
			mset,
			cinfo,
			func() any { if alTruthy(ok) { return alCons(alHead(prs), acc) }; return acc }(),
		)
	}
}

// `lenk` entries one call keeps: a self call must pass the parameter through, and an outside call must pass a caller
// parameter of literal length `L`, which fixes an unset `K` and must equal a set one.
func xaO2BceLenkFilter(ens any, args any, pnames any, self any, pshad any, mset any, cinfo any, acc any) any {
	if (ens == nil) {
		return reverse(acc)
	} else {
		j := alHead(alHead(ens))
		k := alTail(alHead(ens))
		l := func() any {
			if alTruthy(self) {
				return nil
			} else {
				pt := xaO2BceArgPtype(nth(j, args), pshad, mset, cinfo)
				if stringp(pt) {
					return xaTypVecnLen(pt)
				} else {
					return nil
				}
			}
		}()
		nk := func() any {
			if alTruthy(self) {
				if alTruthy(xaO2BceSelfPassP(args, pnames, j, pshad)) {
					return alCons(alSym("keep"), k)
				} else {
					return nil
				}
			} else if (!numberp(l)) {
				return nil
			} else if (k == nil) {
				return alCons(alSym("keep"), l)
			} else if (k == l) {
				return alCons(alSym("keep"), k)
			} else {
				return nil
			}
		}()
		return xaO2BceLenkFilter(
			alTail(ens),
			args,
			pnames,
			self,
			pshad,
			mset,
			cinfo,
			func() any { if (nk == nil) { return acc }; return alCons(alCons(j, alTail(nk)), acc) }(),
		)
	}
}

// New `(eql lenk)` slots of callee entry `ent` after one direct call `(hn args...)` from `curfn`.
func xaO2BceRelMerge(hn any, args any, curfn any, ent any, pshad any, mset any, funs any, finfo any, tstate any) any {
	oeq := nth(4, ent)
	olk := nth(5, ent)
	if ((oeq == nil) && (olk == nil)) {
		return []any{nil, nil}
	} else {
		pnames := nth(0, xaSbGetVal(hn, finfo))
		self := alEqual(hn, curfn)
		cinfo := func() any { if alTruthy(self) { return nil }; return xaO2BceCallerInfo(curfn, tstate, funs) }()
		return []any{
			xaO2BceEqlFilter(oeq, args, pnames, self, pshad, mset, cinfo, nil),
			xaO2BceLenkFilter(olk, args, pnames, self, pshad, mset, cinfo, nil),
		}
	}
}

// Maps finalized `eql` index pairs to parameter-name pairs.
func xaO2BceCollectEql(pnames any, prs any, acc any) any {
	if (prs == nil) {
		return reverse(acc)
	} else {
		return xaO2BceCollectEql(
			pnames,
			alTail(prs),
			alCons(alCons(nth(alHead(alHead(prs)), pnames), nth(alTail(alHead(prs)), pnames)), acc),
		)
	}
}

// Maps finalized `lenk` entries with a fixed length to `(param-name . K)`.
func xaO2BceCollectLenk(pnames any, ens any, acc any) any {
	if (ens == nil) {
		return reverse(acc)
	} else if numberp(alTail(alHead(ens))) {
		return xaO2BceCollectLenk(
			pnames,
			alTail(ens),
			alCons(alCons(nth(alHead(alHead(ens)), pnames), alTail(alHead(ens))), acc),
		)
	} else {
		return xaO2BceCollectLenk(pnames, alTail(ens), acc)
	}
}

// Seeds untraced, non-exported `defun-local` functions with initial `lelen` and `ge0` candidate invariants for BCE,
// skipping functions with no candidate facts and reusing precomputed `mres-tbl` entries when available.
func xaO2BceInitCandsWith(names any, mod any, hasexps any, expset any, tfn any, funs any, ftypes any, mresTbl any, finfo any, tbl any) any {
	if (names == nil) {
		return alCons(finfo, tbl)
	} else {
		fn := alHead(names)
		frec := xaSbGetVal(fn, funs)
		if (frec == nil) {
			return xaO2BceInitCandsWith(
				alTail(names),
				mod,
				hasexps,
				expset,
				tfn,
				funs,
				ftypes,
				mresTbl,
				finfo,
				tbl,
			)
		} else {
			fid := alHead(frec)
			arity := nth(1, frec)
			params := nth(2, frec)
			body := nth(3, frec)
			lhit := xaSbGet(fn, xaCmodXcmlocals(mod))
			isloc := alAnd((!(lhit == nil)), func() any { return alTail(lhit) })
			isexp := (!(xaSbHasP(fn, expset) == nil))
			if ((isloc == nil) ||
				alTruthy(isexp) ||
				(fid <= 0) ||
				(arity <= 0) ||
				(body == nil) ||
				alTruthy(xaTraceMatchesP(tfn, fn)) ||
				alEqual(fn, "xa-std-lparen") ||
				alEqual(fn, "xa-std-rparen") ||
				alTruthy(xaAirLCwHookNameP(fn))) {
				return xaO2BceInitCandsWith(
					alTail(names),
					mod,
					hasexps,
					expset,
					tfn,
					funs,
					ftypes,
					mresTbl,
					finfo,
					tbl,
				)
			} else {
				mhit := xaSbGetVal(fn, mresTbl)
				mres := func() any { if (!(mhit == nil)) { return mhit }; return xaAnalyzeFnBodyWith(params, body) }()
				mset := nth(2, mres)
				pnames := xaBeLeafSpTyList(params, nil)
				fthit := xaSbGetVal(fn, ftypes)
				ptypes := func() any { if (fthit == nil) { return nil }; return alHead(fthit) }()
				le0 := xaO2BceSeedLelen(pnames, ptypes, 0, pnames, ptypes, mset, nil, nil)
				ge0 := xaO2BceSeedGe0(pnames, ptypes, mset, nil, nil)
				eq0 := xaO2BceSeedEql(pnames, ptypes, mset)
				lk0 := xaO2BceSeedLenk(pnames, ptypes, 0, pnames, mset, nil)
				if ((le0 == nil) && (xaTypHasOneP(ge0) == nil) && (eq0 == nil) && (lk0 == nil)) {
					return xaO2BceInitCandsWith(
						alTail(names),
						mod,
						hasexps,
						expset,
						tfn,
						funs,
						ftypes,
						mresTbl,
						finfo,
						tbl,
					)
				} else {
					shad0 := xaSymSetAddList(params, nil)
					tenv0 := xaTypEnvBindParams(params, ptypes, nil)
					nfinfo := xaSbPut(fn, []any{pnames, ptypes, mset, shad0, tenv0}, finfo)
					ntbl := xaSbPut(fn, []any{nil, nil, le0, ge0, eq0, lk0}, tbl)
					return xaO2BceInitCandsWith(
						alTail(names),
						mod,
						hasexps,
						expset,
						tfn,
						funs,
						ftypes,
						mresTbl,
						nfinfo,
						ntbl,
					)
				}
			}
		}
	}
}

// Populates a function's entry `benv` `lelen` map from its currently proven `(j . k)` parameter pairs.
func xaO2BceSeedFnLelen(pairs any, pnames any, lelen any) any {
	if (pairs == nil) {
		return lelen
	} else {
		pr := alHead(pairs)
		return xaO2BceSeedFnLelen(
			alTail(pairs),
			pnames,
			xaO2BceAddLelen(nth(alHead(pr), pnames), nth(alTail(pr), pnames), lelen),
		)
	}
}

// Populates a function's entry `benv` `ge0` set from its currently proven `ge0` parameter flags.
func xaO2BceSeedFnGe0(pnames any, flags any, ge0 any) any {
	if ((pnames == nil) || (flags == nil)) {
		return ge0
	} else if alEqual(alHead(flags), 1) {
		return xaO2BceSeedFnGe0(alTail(pnames), alTail(flags), xaAvlPut(alHead(pnames), true, ge0))
	} else {
		return xaO2BceSeedFnGe0(alTail(pnames), alTail(flags), ge0)
	}
}

// Constructs a function's entry BCE environment (`benv`) combining parameter types with current
// inter-procedural `ge0`/`lelen` proofs.
func xaO2BceFnBenv0(fn any, funs any, ftypes any, tbl any, finfo any) any {
	fi := xaSbGetVal(fn, finfo)
	if (!(fi == nil)) {
		pnames := nth(0, fi)
		shad0 := nth(3, fi)
		tenv0 := nth(4, fi)
		ent := xaSbGetVal(fn, tbl)
		if ((ent == nil) || alTruthy(nth(0, ent))) {
			return xaO2BceEnvMk(shad0, tenv0, nil, nil, nil, nil)
		} else {
			ge0 := xaO2BceSeedFnGe0(pnames, nth(3, ent), nil)
			lelen := xaO2BceSeedFnLelen(nth(2, ent), pnames, nil)
			return xaO2BceEnvMk(shad0, tenv0, ge0, lelen, nil, nil)
		}
	} else {
		frec := xaSbGetVal(fn, funs)
		params := nth(2, frec)
		fthit := xaSbGetVal(fn, ftypes)
		ptypes := func() any { if (fthit == nil) { return nil }; return alHead(fthit) }()
		shad0 := xaSymSetAddList(params, nil)
		tenv0 := xaTypEnvBindParams(params, ptypes, nil)
		return xaO2BceEnvMk(shad0, tenv0, nil, nil, nil, nil)
	}
}

// Runs one BCE call-site/escape scan sweep across function bodies mentioning any BCE candidate, reusing `mres-tbl`.
func xaO2BceScanDefunsWith(names any, mode any, funs any, globs any, ftypes any, stypes any, finfo any, mresTbl any, tbl any) any {
	if (names == nil) {
		return tbl
	} else {
		fn := alHead(names)
		frec := xaSbGetVal(fn, funs)
		body := nth(3, frec)
		if ((body == nil) || (xaO2BodyMentionsTblLoop(body, tbl) == nil)) {
			return xaO2BceScanDefunsWith(alTail(names), mode, funs, globs, ftypes, stypes, finfo, mresTbl, tbl)
		} else {
			params := nth(2, frec)
			fi := xaSbGetVal(fn, finfo)
			mset := func() any {
				if (!(fi == nil)) {
					return nth(2, fi)
				} else if (!(xaSbGetVal(fn, mresTbl) == nil)) {
					return nth(2, xaSbGetVal(fn, mresTbl))
				} else {
					return nth(2, xaAnalyzeFnBodyWith(params, body))
				}
			}()
			benv0 := xaO2BceFnBenv0(fn, funs, ftypes, tbl, finfo)
			tstate := []any{fn, ftypes, stypes, mset, alSym("sound"), funs}
			ntbl := xaO2BceScanLoop(
				xaPurePushItems(body, benv0, nil, nil),
				fn,
				mode,
				tstate,
				funs,
				globs,
				mset,
				finfo,
				tbl,
			)
			return xaO2BceScanDefunsWith(alTail(names), mode, funs, globs, ftypes, stypes, finfo, mresTbl, ntbl)
		}
	}
}

// Executes one full BCE analysis sweep across all module functions and top-level forms with optional `mres-tbl`.
func xaO2BceRunPassWith(names any, tops any, mode any, funs any, globs any, ftypes any, stypes any, finfo any, mresTbl any, tbl any) any {
	t1 := xaO2BceScanDefunsWith(names, mode, funs, globs, ftypes, stypes, finfo, mresTbl, tbl)
	if ((tops == nil) || (xaO2BodyMentionsTblLoop(tops, t1) == nil)) {
		return t1
	} else {
		tmset := xaTypScanMsetLoop(tops, nil)
		benv0 := xaO2BceEnvMk(nil, nil, nil, nil, nil, nil)
		tstate := []any{"", ftypes, stypes, tmset, alSym("sound"), funs}
		return xaO2BceScanLoop(
			xaPurePushItems(tops, benv0, nil, nil),
			"",
			mode,
			tstate,
			funs,
			globs,
			tmset,
			finfo,
			t1,
		)
	}
}

// Diffs two BCE summary tables over the function list and returns names whose entry-env facts (`esc`, `lelen`, `ge0`)
// actually changed (ignoring the `called` bit, which does not affect `xa-o2-bce-fn-benv0`).
func xaO2BceChangedNames(names any, t1 any, t2 any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		fn := alHead(names)
		h1 := xaSbGetVal(fn, t1)
		h2 := xaSbGetVal(fn, t2)
		if (alEqual(h1, h2) ||
			((!(h1 == nil)) &&
				(!(h2 == nil)) &&
				alEqual(nth(0, h1), nth(0, h2)) &&
				alEqual(nth(2, h1), nth(2, h2)) &&
				alEqual(nth(3, h1), nth(3, h2)) &&
				alEqual(nth(4, h1), nth(4, h2)) &&
				alEqual(nth(5, h1), nth(5, h2)))) {
			return xaO2BceChangedNames(alTail(names), t1, t2, acc)
		} else {
			return xaO2BceChangedNames(alTail(names), t1, t2, alCons(fn, acc))
		}
	}
}

// Iterates BCE inter-procedural analysis over only the dirty function subset (up to 64 rounds), reusing `mres-tbl`.
func xaO2BceFixptDirtyWith(allnames any, dirty any, mode any, round any, funs any, globs any, ftypes any, stypes any, finfo any, mresTbl any, tbl any) any {
	if (round >= 64) {
		return nil
	} else {
		ntbl := xaO2BceScanDefunsWith(dirty, mode, funs, globs, ftypes, stypes, finfo, mresTbl, tbl)
		ndirty := xaO2BceChangedNames(allnames, tbl, ntbl, nil)
		if (ndirty == nil) {
			return ntbl
		} else {
			return xaO2BceFixptDirtyWith(
				allnames,
				ndirty,
				mode,
				(round + 1),
				funs,
				globs,
				ftypes,
				stypes,
				finfo,
				mresTbl,
				ntbl,
			)
		}
	}
}

// Iterates `xa-o2-bce-run-pass-with` up to 64 rounds until inter-procedural `ge0`/`lelen` invariants stabilize.
func xaO2BceFixptWith(names any, tops any, mode any, round any, funs any, globs any, ftypes any, stypes any, finfo any, mresTbl any, tbl any) any {
	if (round >= 64) {
		return nil
	} else {
		ntbl := xaO2BceRunPassWith(names, tops, mode, funs, globs, ftypes, stypes, finfo, mresTbl, tbl)
		dirty := xaO2BceChangedNames(names, tbl, ntbl, nil)
		if (dirty == nil) {
			return ntbl
		} else {
			return xaO2BceFixptDirtyWith(
				names,
				dirty,
				mode,
				(round + 1),
				funs,
				globs,
				ftypes,
				stypes,
				finfo,
				mresTbl,
				ntbl,
			)
		}
	}
}

// Extracts parameter names whose finalized BCE `ge0` flag remained `1`.
func xaO2BceCollectGe0(pnames any, flags any, acc any) any {
	if ((pnames == nil) || (flags == nil)) {
		return reverse(acc)
	} else {
		return xaO2BceCollectGe0(
			alTail(pnames),
			alTail(flags),
			func() any { if alEqual(alHead(flags), 1) { return alCons(alHead(pnames), acc) }; return acc }(),
		)
	}
}

// Maps finalized `(bound-idx . ctr-idx)` BCE `lelen` pairs into `(bound-name . ctr-name)` pairs.
func xaO2BceCollectLelen(pnames any, pairs any, acc any) any {
	if (pairs == nil) {
		return reverse(acc)
	} else {
		pr := alHead(pairs)
		return xaO2BceCollectLelen(
			pnames,
			alTail(pairs),
			alCons(alCons(nth(alHead(pr), pnames), nth(alTail(pr), pnames)), acc),
		)
	}
}

// Builds the final `bcetbl` mapping called, non-escaped local functions to `(ge0-params lelen-pairs eql-pairs lenk-pairs)`.
func xaO2BceFinalize(names any, tbl any, finfo any, out any) any {
	if (names == nil) {
		return out
	} else {
		fn := alHead(names)
		ent := xaSbGetVal(fn, tbl)
		if (ent == nil) {
			return xaO2BceFinalize(alTail(names), tbl, finfo, out)
		} else if (alTruthy(nth(0, ent)) || (nth(1, ent) == nil)) {
			return xaO2BceFinalize(alTail(names), tbl, finfo, out)
		} else {
			pnames := nth(0, xaSbGetVal(fn, finfo))
			ge0s := xaO2BceCollectGe0(pnames, nth(3, ent), nil)
			lelens := xaO2BceCollectLelen(pnames, nth(2, ent), nil)
			eqls := xaO2BceCollectEql(pnames, nth(4, ent), nil)
			lenks := xaO2BceCollectLenk(pnames, nth(5, ent), nil)
			if ((ge0s == nil) && (lelens == nil) && (eqls == nil) && (lenks == nil)) {
				return xaO2BceFinalize(alTail(names), tbl, finfo, out)
			} else {
				return xaO2BceFinalize(alTail(names), tbl, finfo, xaSbPut(fn, []any{ge0s, lelens, eqls, lenks}, out))
			}
		}
	}
}

// Top-level `-O2` inter-procedural BCE analysis reusing precomputed `expset` and `mres-tbl`.
func xaO2ComputeBcetblWith(mod any, hasexps any, expset any, mresTbl any) any {
	names := xaCmodXcmfunord(mod)
	funs := xaCmodXcmfuns(mod)
	globs := xaCmodXcmglobs(mod)
	tt := xaCmodTyptbl(mod)
	ftypes := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	stypes := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	sr := xaO2BceInitCandsWith(
		names,
		mod,
		hasexps,
		expset,
		xaCmodTraceFn(mod),
		funs,
		ftypes,
		mresTbl,
		nil,
		nil,
	)
	finfo := alHead(sr)
	tbl0 := alTail(sr)
	if (tbl0 == nil) {
		return nil
	} else {
		tops := xaCmodXcmtops(mod)
		tbl1 := xaO2BceFixptWith(
			names,
			tops,
			alSym("both"),
			0,
			funs,
			globs,
			ftypes,
			stypes,
			finfo,
			mresTbl,
			tbl0,
		)
		if (tbl1 == nil) {
			return nil
		} else {
			return xaO2BceFinalize(names, tbl1, finfo, nil)
		}
	}
}

// Single-pass bitmask-filtered FBIP candidate seeder populating `cons`, `vec`, `map`, and `rev` candidate tables
// simultaneously while reusing `fseed` and cached `mres-tbl`.
func xaO2FbipSeedAll(names any, mod any, funs any, hasexps any, expset any, fseed any, doC any, doR any, mresTbl any, c0 any, v0 any, m0 any, r0 any) any {
	if (names == nil) {
		return []any{c0, v0, m0, r0}
	} else {
		fn := alHead(names)
		if (xaFpCanSeedP(fn, mod, hasexps, expset) == nil) {
			return xaO2FbipSeedAll(
				alTail(names),
				mod,
				funs,
				hasexps,
				expset,
				fseed,
				doC,
				doR,
				mresTbl,
				c0,
				v0,
				m0,
				r0,
			)
		} else {
			frec := xaSbGetVal(fn, funs)
			arity := nth(1, frec)
			if alEqual(arity, 0) {
				return xaO2FbipSeedAll(
					alTail(names),
					mod,
					funs,
					hasexps,
					expset,
					fseed,
					doC,
					doR,
					mresTbl,
					c0,
					v0,
					m0,
					r0,
				)
			} else {
				params := nth(2, frec)
				body := nth(3, frec)
				mask := xaO2FbipBodyMaskLoop(body, fn, 0)
				needC := alAnd(doC, func() any { return ((mask & 3) == 3) })
				needV := ((mask & 5) == 5)
				needM := ((mask & 9) == 9)
				needR := alAnd(doR, func() any { return (!((mask & 16) == 0)) })
				if (alOr(
					needC,
					func() any {
						return alOr(needV, func() any { return alOr(needM, func() any { return needR }) })
					},
				) == nil) {
					return xaO2FbipSeedAll(
						alTail(names),
						mod,
						funs,
						hasexps,
						expset,
						fseed,
						doC,
						doR,
						mresTbl,
						c0,
						v0,
						m0,
						r0,
					)
				} else {
					mhit := xaSbGetVal(fn, mresTbl)
					mres := func() any { if (!(mhit == nil)) { return mhit }; return xaAnalyzeFnBodyWith(params, body) }()
					cset := nth(1, mres)
					mset := nth(2, mres)
					nc := func() any {
						if alTruthy(needC) {
							bs := xaO2BshadLoop(body, xaO2BshadNames(params, fseed))
							fres := xaO2LinInitFlags(fn, arity, params, 0, params, body, mset, cset, nil, nil, bs)
							if (fres == nil) {
								return c0
							} else {
								return xaSbPut(fn, []any{0, 0, alTail(fres)}, c0)
							}
						} else {
							return c0
						}
					}()
					nv := func() any {
						if alTruthy(needV) {
							fres := xaO2VlinInitFlags(fn, arity, params, 0, params, body, mset, cset, nil, funs, nil)
							if (fres == nil) {
								return v0
							} else {
								return xaSbPut(fn, []any{0, 0, alTail(fres)}, v0)
							}
						} else {
							return v0
						}
					}()
					bmset := func() any { if (alTruthy(needM) || alTruthy(needR)) { return xaO2BorrowMset(fn, params, mod, mset) }; return mset }()
					nm := func() any {
						if alTruthy(needM) {
							fres := xaO2MlinInitFlags(fn, arity, params, 0, params, body, bmset, cset, nil, funs, nil)
							if (fres == nil) {
								return m0
							} else {
								return xaSbPut(fn, []any{0, 0, alTail(fres)}, m0)
							}
						} else {
							return m0
						}
					}()
					nr := func() any {
						if alTruthy(needR) {
							fres := xaO2RlinInitFlags(fn, arity, params, 0, params, body, bmset, cset, nil, nil)
							if (fres == nil) {
								return r0
							} else {
								return xaSbPut(fn, []any{0, 0, alTail(fres)}, r0)
							}
						} else {
							return r0
						}
					}()
					return xaO2FbipSeedAll(
						alTail(names),
						mod,
						funs,
						hasexps,
						expset,
						fseed,
						doC,
						doR,
						mresTbl,
						nc,
						nv,
						nm,
						nr,
					)
				}
			}
		}
	}
}

// Build union lookup table of all seeded FBIP candidates (`ccand`, `vcand`, `mcand`, `rcand`) for single-pass caller filtering.
func xaO2FbipUnionCands(names any, ccand any, vcand any, mcand any, rcand any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		fn := alHead(names)
		if ((alTruthy(ccand) && alTruthy(xaSbHasP(fn, ccand))) ||
			(alTruthy(vcand) && alTruthy(xaSbHasP(fn, vcand))) ||
			(alTruthy(mcand) && alTruthy(xaSbHasP(fn, mcand))) ||
			(alTruthy(rcand) && alTruthy(xaSbHasP(fn, rcand)))) {
			return xaO2FbipUnionCands(alTail(names), ccand, vcand, mcand, rcand, xaSbPut(fn, true, acc))
		} else {
			return xaO2FbipUnionCands(alTail(names), ccand, vcand, mcand, rcand, acc)
		}
	}
}

// Pre-filter module functions once to those whose body mentions any FBIP candidate, avoiding up to 4 full-module AST scans.
func xaO2FbipFilterCallers(names any, funs any, unionTbl any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		fn := alHead(names)
		frec := xaSbGetVal(fn, funs)
		body := func() any { if (frec == nil) { return nil }; return nth(3, frec) }()
		if ((!(body == nil)) && alTruthy(xaO2BodyMentionsTblLoop(body, unionTbl))) {
			return xaO2FbipFilterCallers(alTail(names), funs, unionTbl, alCons(fn, acc))
		} else {
			return xaO2FbipFilterCallers(alTail(names), funs, unionTbl, acc)
		}
	}
}

// FBIP linearity tables `(ctbl vtbl mtbl rtbl)` from unified single-pass seeding and caller pre-filtering, reusing the
// precomputed `fseed`/`mres-tbl`.
func xaO2LintblFbip(mod any, names any, funs any, tops any, hasexps any, expset any, fseed any, mresTbl any) any {
	doC := (xaO2LinOpsShadowedP(funs) == nil)
	doR := (xaO2RlinOpsShadowedP(funs) == nil)
	seeds := xaO2FbipSeedAll(names, mod, funs, hasexps, expset, fseed, doC, doR, mresTbl, nil, nil, nil, nil)
	ccand := nth(0, seeds)
	vcand := nth(1, seeds)
	mcand := nth(2, seeds)
	rcand := nth(3, seeds)
	nActive := alWrap((func() any { if (ccand == nil) { return 0 }; return 1 }() + alWrap((func() any { if (vcand == nil) { return 0 }; return 1 }() + alWrap((func() any { if (mcand == nil) { return 0 }; return 1 }() + func() any { if (rcand == nil) { return 0 }; return 1 }()))))))
	scanNames := func() any {
		if (nActive >= 2) {
			return xaO2FbipFilterCallers(
				names,
				funs,
				xaO2FbipUnionCands(names, ccand, vcand, mcand, rcand, nil),
				nil,
			)
		} else {
			return names
		}
	}()
	ctbl := func() any {
		if (ccand == nil) {
			return nil
		} else {
			t1 := xaO2LinScanDefuns(scanNames, mod, ccand)
			t2 := func() any { if ((tops == nil) || (xaO2BodyMentionsTblLoop(tops, t1) == nil)) { return t1 }; return xaO2LinScanLoop(xaPushExprsWith(nil, nil, tops), "", mod, t1) }()
			return xaO2LinFinalize(names, funs, t2, nil)
		}
	}()
	vtbl := func() any {
		if (vcand == nil) {
			return nil
		} else {
			t1 := xaO2VlinScanDefuns(scanNames, mod, vcand)
			t2 := func() any { if ((tops == nil) || (xaO2BodyMentionsTblLoop(tops, t1) == nil)) { return t1 }; return xaO2VlinScanLoop(xaPurePushItems(tops, nil, nil, nil), "", mod, t1) }()
			return xaO2LinFinalize(names, funs, t2, nil)
		}
	}()
	mtbl := func() any {
		if (mcand == nil) {
			return nil
		} else {
			t1 := xaO2MlinScanDefuns(scanNames, mod, mcand)
			t2 := func() any { if ((tops == nil) || (xaO2BodyMentionsTblLoop(tops, t1) == nil)) { return t1 }; return xaO2MlinScanLoop(xaPurePushItems(tops, nil, nil, nil), "", mod, t1) }()
			return xaO2LinFinalize(names, funs, t2, nil)
		}
	}()
	rtbl := func() any {
		if (rcand == nil) {
			return nil
		} else {
			t1 := xaO2RlinScanDefuns(scanNames, mod, rcand)
			t2 := func() any { if ((tops == nil) || (xaO2BodyMentionsTblLoop(tops, t1) == nil)) { return t1 }; return xaO2RlinScanLoop(xaPurePushItems(tops, nil, nil, nil), "", mod, t1) }()
			return xaO2LinFinalize(names, funs, t2, nil)
		}
	}()
	return []any{ctbl, vtbl, mtbl, rtbl}
}

// `pmap-vec` worker running one independent `-O2` lintbl analysis: the FBIP tables, `noalloc`, `totaltbl`, the
// bounds-check table, or a no-op filler (`nil`) that keeps the wave at the pool's 4-task minimum.
func xaO2LintblTask(task any) any {
	tag := alHead(task)
	a := alTail(task)
	if alEq(tag, alSym("fbip")) {
		return xaO2LintblFbip(
			nth(0, a),
			nth(1, a),
			nth(2, a),
			nth(3, a),
			nth(4, a),
			nth(5, a),
			nth(6, a),
			nth(7, a),
		)
	} else if alEq(tag, alSym("na")) {
		return xaO2ComputeNoallocWith(nth(0, a), nth(1, a), nth(2, a))
	} else if alEq(tag, alSym("tt")) {
		return xaO2ComputeTotaltblWith(nth(0, a), nth(1, a))
	} else if alEq(tag, alSym("bce")) {
		return xaO2ComputeBcetblWith(nth(0, a), nth(1, a), nth(2, a), nth(3, a))
	} else {
		return nil
	}
}

// Builds the 7-table `-O2` inter-procedural analysis bundle (FBIP linearity, `noalloc`, `totaltbl`, `bcetbl`),
// using unified single-pass FBIP seeding and caller pre-filtering, precomputed `fseed`/`hasraw`/`mres-tbl`, and reusing
// `noalloc`/`totaltbl` when AST rewriting made no changes. The analyses are mutually independent, so non-sandbox
// modules with >=32 defs run them as one 4-task `pmap-vec` wave (in sequential order, so traps keep their precedence).
func xaO2ComputeLintblMres(mod any, reuse any, noalloc0 any, totaltbl0 any, fseed any, hasraw any, mresTbl any) any {
	names := xaCmodXcmfunord(mod)
	funs := xaCmodXcmfuns(mod)
	tops := xaCmodXcmtops(mod)
	exps := xaCmodXcmexports(mod)
	hasexps := ((exps == nil) == nil)
	expset := xaStrListToAvl(exps, nil)
	parP := ((xaCmodSandboxP(mod) == nil) && (xaListLen(names) >= 32))
	rv := func() any {
		if alTruthy(parP) {
			return pmapVec(
				xaO2LintblTask,
				[]any{
					[]any{alSym("fbip"), mod, names, funs, tops, hasexps, expset, fseed, mresTbl},
					func() any { if alTruthy(reuse) { return []any{alSym("nop")} }; return []any{alSym("na"), mod, hasraw, mresTbl} }(),
					func() any { if alTruthy(reuse) { return []any{alSym("nop")} }; return []any{alSym("tt"), mod, mresTbl} }(),
					[]any{alSym("bce"), mod, hasexps, expset, mresTbl},
				},
			)
		} else {
			return nil
		}
	}()
	fb := func() any { if alTruthy(parP) { return alAt(rv, 0) }; return xaO2LintblFbip(mod, names, funs, tops, hasexps, expset, fseed, mresTbl) }()
	ctbl := nth(0, fb)
	vtbl := nth(1, fb)
	mtbl := nth(2, fb)
	rtbl := nth(3, fb)
	noalloc := func() any {
		if alTruthy(reuse) {
			return noalloc0
		} else if alTruthy(parP) {
			return alAt(rv, 1)
		} else {
			return xaO2ComputeNoallocWith(mod, hasraw, mresTbl)
		}
	}()
	totaltbl := func() any {
		if alTruthy(reuse) {
			return totaltbl0
		} else if alTruthy(parP) {
			return alAt(rv, 2)
		} else {
			return xaO2ComputeTotaltblWith(mod, mresTbl)
		}
	}()
	bcetbl := func() any { if alTruthy(parP) { return alAt(rv, 3) }; return xaO2ComputeBcetblWith(mod, hasexps, expset, mresTbl) }()
	if ((ctbl == nil) &&
		(vtbl == nil) &&
		(mtbl == nil) &&
		(rtbl == nil) &&
		(noalloc == nil) &&
		(totaltbl == nil) &&
		(bcetbl == nil)) {
		return nil
	} else {
		return []any{ctbl, vtbl, mtbl, rtbl, noalloc, totaltbl, bcetbl}
	}
}

// Push all elements of a vector onto the depth-check worklist at depth `d`.
func xaAstDepthPushVec(v any, i any, d any, stk any) any {
	if (i < 0) {
		return stk
	} else {
		return xaAstDepthPushVec(v, alWrap((i - 1)), d, alCons(alCons(alAt(v, i), d), stk))
	}
}

// Walk a list spine iteratively at depth `d` (matching `rt_msg_encode`/`rt_w2p_enc_val` spine encoding),
// pushing nested pair/vector elements at depth `d + 1` onto `stk`.
func xaAstDepthScanList(xs any, d any, lim any, stk any) any {
	if pairp(xs) {
		hd := alHead(xs)
		if (pairp(hd) || vecp(hd)) {
			if (d >= lim) {
				return true
			} else {
				return xaAstDepthScanList(alTail(xs), d, lim, alCons(alCons(hd, alWrap((d + 1))), stk))
			}
		} else {
			return xaAstDepthScanList(alTail(xs), d, lim, stk)
		}
	} else if vecp(xs) {
		if (d >= lim) {
			return true
		} else {
			return xaAstDepthLoop(alCons(alCons(xs, alWrap((d + 1))), stk), lim)
		}
	} else {
		return xaAstDepthLoop(stk, lim)
	}
}

// Explicit-stack traversal checking whether an S-expression / vector tree exceeds `lim` IPC nesting depth.
func xaAstDepthLoop(stk any, lim any) any {
	if (stk == nil) {
		return nil
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		x := alHead(it)
		d := alTail(it)
		if (d > lim) {
			return true
		} else if pairp(x) {
			return xaAstDepthScanList(x, d, lim, rem)
		} else if vecp(x) {
			if (d >= lim) {
				return true
			} else {
				return xaAstDepthLoop(xaAstDepthPushVec(x, alWrap((alLen(x) - 1)), alWrap((d + 1)), rem), lim)
			}
		} else {
			return xaAstDepthLoop(rem, lim)
		}
	}
}

// Return true if `x` exceeds `lim` nesting depth (matching `pmap-vec` IPC's spine-iterative encoding).
func xaAstExceedsDepthP(x any, lim any) any {
	if (pairp(x) || vecp(x)) {
		return xaAstDepthLoop([]any{alCons(x, 0)}, lim)
	} else {
		return nil
	}
}

// Explicit-stack structural equality step for arbitrarily deep ASTs, avoiding runtime `equal`'s 512-level cap.
func xaAstEqualStep(a any, b any, stk any) any {
	if alEq(a, b) {
		if f64p(a) {
			if alEqual(a, b) {
				if (stk == nil) {
					return true
				} else {
					return xaAstEqualStep(alHead(alHead(stk)), alTail(alHead(stk)), alTail(stk))
				}
			} else {
				return nil
			}
		} else if (stk == nil) {
			return true
		} else {
			return xaAstEqualStep(alHead(alHead(stk)), alTail(alHead(stk)), alTail(stk))
		}
	} else if (pairp(a) && pairp(b)) {
		ha := alHead(a)
		hb := alHead(b)
		ta := alTail(a)
		tb := alTail(b)
		if alEq(ha, hb) {
			if f64p(ha) {
				if alEqual(ha, hb) {
					return xaAstEqualStep(ta, tb, stk)
				} else {
					return nil
				}
			} else {
				return xaAstEqualStep(ta, tb, stk)
			}
		} else if ((pairp(ha) && pairp(hb)) || (vecp(ha) && vecp(hb))) {
			if ((ta == nil) && (tb == nil)) {
				return xaAstEqualStep(ha, hb, stk)
			} else {
				return xaAstEqualStep(ha, hb, alCons(alCons(ta, tb), stk))
			}
		} else if (pairp(ha) || pairp(hb) || vecp(ha) || vecp(hb)) {
			return nil
		} else if alEqual(ha, hb) {
			return xaAstEqualStep(ta, tb, stk)
		} else {
			return nil
		}
	} else if (vecp(a) && vecp(b)) {
		na := alLen(a)
		if (!(na == alLen(b))) {
			return nil
		} else {
			nstk := xaStdPushElems(a, b, alWrap((na - 1)), stk)
			if (nstk == nil) {
				return true
			} else {
				return xaAstEqualStep(alHead(alHead(nstk)), alTail(alHead(nstk)), alTail(nstk))
			}
		}
	} else if (pairp(a) || pairp(b) || vecp(a) || vecp(b)) {
		return nil
	} else if alEqual(a, b) {
		if (stk == nil) {
			return true
		} else {
			return xaAstEqualStep(alHead(alHead(stk)), alTail(alHead(stk)), alTail(stk))
		}
	} else {
		return nil
	}
}

// Structural equality for AST expressions and bodies of arbitrary depth without hitting `equal`'s 512-level cap.
func xaAstEqualP(a any, b any) any {
	return xaAstEqualStep(a, b, nil)
}

// Decide whether a function's 1-expression body may be inlined by `xa-o2-try-inline-ctor-acc` or `xa-typ-fn-returns-raw-i64-p`
// so `stub-funs` retains it verbatim for parallel `-O2` workers while stripping all other function bodies.
func xaO2RwKeepFrecP(frec any) any {
	body := nth(3, frec)
	if ((body == nil) || (!(alTail(body) == nil))) {
		return nil
	} else {
		b0 := alHead(body)
		if ((pairp(b0) == nil) || (symbolp(alHead(b0)) == nil)) {
			return nil
		} else {
			bh := alStr(alHead(b0))
			arity := nth(1, frec)
			params := nth(2, frec)
			if (alEqual(bh, "vec") ||
				alEqual(bh, "__xa_raw_f64_struct") ||
				alEqual(bh, "__xa_raw_i64_struct") ||
				alEqual(bh, "vec-ref") ||
				alEqual(bh, "__xa_raw_f64_ref") ||
				alEqual(bh, "__xa_raw_i64_ref")) {
				return (xaAstExceedsDepthP(body, 200) == nil)
			} else if (alEqual(arity, 1) &&
				pairp(params) &&
				symbolp(alHead(params)) &&
				(alTruthy(xaO2AdtAccBodyP(b0, alStr(alHead(params)), nil)) ||
					alTruthy(xaO2PredBodyP(b0, alStr(alHead(params)), nil)))) {
				return (xaAstExceedsDepthP(body, 200) == nil)
			} else {
				return nil
			}
		}
	}
}

// Build a compact stub function table for parallel `-O2` rewrite workers (keeping inlineable ctor/acc/pred bodies,
// stripping all other AST bodies to `(list 0)` so IPC never ships the full module AST to every worker).
func xaO2RwBuildStubs(names any, funs any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		fn := alHead(names)
		frec := xaSbGetVal(fn, funs)
		if (frec == nil) {
			return xaO2RwBuildStubs(alTail(names), funs, acc)
		} else {
			stub := func() any {
				if alTruthy(xaO2RwKeepFrecP(frec)) {
					return frec
				} else {
					return []any{
						alHead(frec),
						nth(1, frec),
						nil,
						func() any { if (nth(3, frec) == nil) { return nil }; return []any{0} }(),
					}
				}
			}()
			return xaO2RwBuildStubs(alTail(names), funs, xaSbPut(fn, stub, acc))
		}
	}
}

// Precompute single-return status (`1` vs `2`) for every `noalloc0` function so parallel CSE never needs callee AST bodies.
func xaO2PrecomputeNoallocRetcnts(names any, noalloc0 any, funs any, globs any, retcnts any) any {
	if (names == nil) {
		return retcnts
	} else {
		fn := alHead(names)
		if (alTruthy(xaSbHasP(fn, noalloc0)) && (xaSbGetVal(fn, retcnts) == nil)) {
			v := func() any { if alTruthy(xaO2FunctionSingleRetP(fn, funs, globs, retcnts)) { return 1 }; return 2 }()
			return xaO2PrecomputeNoallocRetcnts(alTail(names), noalloc0, funs, globs, xaSbPut(fn, v, retcnts))
		} else {
			return xaO2PrecomputeNoallocRetcnts(alTail(names), noalloc0, funs, globs, retcnts)
		}
	}
}

// Partition functions into depth-safe `(fn frec mres)` items (<=200) for parallel `-O2` rewriting and `deep` names for sequential fallback.
func xaO2RwCollectItems(names any, funs any, mresTbl any, safe any, deep any) any {
	if (names == nil) {
		return alCons(reverse(safe), reverse(deep))
	} else {
		fn := alHead(names)
		frec := xaSbGetVal(fn, funs)
		body := func() any { if (frec == nil) { return nil }; return nth(3, frec) }()
		if ((frec == nil) || (body == nil)) {
			return xaO2RwCollectItems(alTail(names), funs, mresTbl, safe, deep)
		} else if alTruthy(xaAstExceedsDepthP(body, 200)) {
			return xaO2RwCollectItems(alTail(names), funs, mresTbl, safe, alCons(fn, deep))
		} else {
			return xaO2RwCollectItems(
				alTail(names),
				funs,
				mresTbl,
				alCons([]any{fn, frec, xaSbGetVal(fn, mresTbl)}, safe),
				deep,
			)
		}
	}
}

// Worker running `-O2` AST rewrites over one chunk of `(fn frec mres)` items using compact `stub-funs` and computing
// updated `mres` in parallel; returns `(fn nfrec nmres)` or `(deep . fn)` for >200-deep rewritten bodies.
func xaO2RwChunkLoop(items any, stubs any, globs any, fseed any, tfn any, typtbl any, totaltbl0 any, noalloc0 any, fncaps any, hasraw any, retcnts any, utbl any, acc any) any {
	if (items == nil) {
		return reverse(acc)
	} else {
		it := alHead(items)
		fn := nth(0, it)
		frec := nth(1, it)
		mhit := nth(2, it)
		params := nth(2, frec)
		body := nth(3, frec)
		ft0 := func() any { if (typtbl == nil) { return nil }; return alHead(typtbl) }()
		fhit := xaSbGetVal(fn, ft0)
		ptypes := func() any { if (fhit == nil) { return nil }; return alHead(fhit) }()
		mset := nth(
			2,
			func() any { if (!(mhit == nil)) { return mhit }; return xaAnalyzeFnBodyWith(params, body) }(),
		)
		allowbig := xaO2RawI64CtorBodyP(fn, body, typtbl)
		tenv0 := xaTypEnvBindParams(params, ptypes, nil)
		sfenv0 := xaO2SfenvInitParams(params, ptypes, allowbig, mset, nil)
		ctxinfo := []any{
			fn,
			stubs,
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
		rw := xaO2RwFixptPseed(body, pseed, stubs, mset, globs, ctxinfo, tenv0, sfenv0, 0, nil)
		nbody := alHead(rw)
		fchg := alTail(rw)
		nacc := func() any {
			if alTruthy(fchg) {
				if alTruthy(xaAstExceedsDepthP(nbody, 200)) {
					return alCons(alCons(alSym("deep"), fn), acc)
				} else {
					nfrec := []any{nth(0, frec), nth(1, frec), params, nbody}
					nmres := xaAnalyzeFnBodyWith(params, nbody)
					return alCons([]any{fn, nfrec, nmres}, acc)
				}
			} else {
				return acc
			}
		}()
		return xaO2RwChunkLoop(
			alTail(items),
			stubs,
			globs,
			fseed,
			tfn,
			typtbl,
			totaltbl0,
			noalloc0,
			fncaps,
			hasraw,
			retcnts,
			utbl,
			nacc,
		)
	}
}

// `pmap-vec` worker entry rewriting one slice of functions under `-O2`.
func xaO2RwChunkWorker(task any) any {
	return xaO2RwChunkLoop(
		nth(0, task),
		nth(1, task),
		nth(2, task),
		nth(3, task),
		nth(4, task),
		nth(5, task),
		nth(6, task),
		nth(7, task),
		nth(8, task),
		nth(9, task),
		nth(10, task),
		nth(11, task),
		nil,
	)
}

// Split a name list into `k` contiguous slices for parallel `-O2` AST rewriting.
func xaO2SplitNamesLoop(names any, remk any, q any, r any, acc any) any {
	if (remk <= 0) {
		return reverse(acc)
	} else {
		sz := alWrap((q + func() any { if (r > 0) { return 1 }; return 0 }()))
		sp := xaBeA64ParTakeDrop(names, sz, nil)
		return xaO2SplitNamesLoop(
			alTail(sp),
			alWrap((remk - 1)),
			q,
			func() any { if (r > 0) { return alWrap((r - 1)) }; return 0 }(),
			alCons(alHead(sp), acc),
		)
	}
}

// Build a vector of parallel worker tasks from split `(fn frec mres)` chunks and compact `stub-funs`.
func xaO2MkRwTasksLoop(chunks any, stubs any, globs any, fseed any, tfn any, typtbl any, totaltbl0 any, noalloc0 any, fncaps any, hasraw any, retcnts any, utbl any, acc any) any {
	if (chunks == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaO2MkRwTasksLoop(
			alTail(chunks),
			stubs,
			globs,
			fseed,
			tfn,
			typtbl,
			totaltbl0,
			noalloc0,
			fncaps,
			hasraw,
			retcnts,
			utbl,
			alCons([]any{
				alHead(chunks),
				stubs,
				globs,
				fseed,
				tfn,
				typtbl,
				totaltbl0,
				noalloc0,
				fncaps,
				hasraw,
				retcnts,
				utbl,
			}, acc),
		)
	}
}

// Apply one worker's `(fn nfrec nmres)` updates onto `funs` and `mres`, collecting `(deep . fn)` names for sequential fallback.
func xaO2ApplyRwUpdatesMres(upds any, funs any, mres any, chg any, deep any) any {
	if (upds == nil) {
		return []any{funs, chg, deep, mres}
	} else {
		u := alHead(upds)
		if alEq(alHead(u), alSym("deep")) {
			return xaO2ApplyRwUpdatesMres(alTail(upds), funs, mres, true, alCons(alTail(u), deep))
		} else {
			fn := nth(0, u)
			nfrec := nth(1, u)
			wmr := nth(2, u)
			nmres := func() any { if (mres == nil) { return nil }; return xaSbPut(fn, wmr, mres) }()
			return xaO2ApplyRwUpdatesMres(alTail(upds), xaSbPut(fn, nfrec, funs), nmres, true, deep)
		}
	}
}

// Merge all parallel `-O2` worker update lists into `funs` and `mres` in deterministic chunk order.
func xaO2MergeRwVecMres(resVec any, idx any, n any, funs any, mres any, chg any, deep any) any {
	if (idx >= n) {
		return []any{funs, chg, reverse(deep), mres}
	} else {
		pr := xaO2ApplyRwUpdatesMres(alAt(resVec, idx), funs, mres, chg, deep)
		return xaO2MergeRwVecMres(resVec, alWrap((idx + 1)), n, nth(0, pr), nth(3, pr), nth(1, pr), nth(2, pr))
	}
}

// Run `-O2` AST rewrites across all functions (parallelizing via `pmap-vec` with compact `stub-funs` and 4/8/16 workers
// for non-sandbox modules with >=160 defs), reusing and updating `mres-tbl` and returning `(list funs chg mres1)`.
// The two paths are not interchangeable: the sequential loop lets later functions see earlier rewritten bodies (e.g.
// generated constructors/accessors), while workers see the original stubs, so moving this threshold changes `-O2` code.
func xaO2RwDefunsParMres(names any, funs any, globs any, fseed any, tfn any, typtbl any, totaltbl0 any, noalloc0 any, fncaps any, hasraw any, retcnts any, mresTbl any, sb any, utbl any) any {
	n := xaListLen(names)
	if ((sb == nil) && (n >= 160)) {
		pr := xaO2RwCollectItems(names, funs, mresTbl, nil, nil)
		safe := alHead(pr)
		deep0 := alTail(pr)
		ns := xaListLen(safe)
		if (ns < 80) {
			return xaO2RwDefunsLoopMres(
				names,
				funs,
				globs,
				fseed,
				tfn,
				typtbl,
				totaltbl0,
				noalloc0,
				fncaps,
				hasraw,
				retcnts,
				mresTbl,
				nil,
				utbl,
			)
		} else {
			stubs := xaO2RwBuildStubs(names, funs, nil)
			retcnts1 := func() any { if (noalloc0 == nil) { return retcnts }; return xaO2PrecomputeNoallocRetcnts(names, noalloc0, funs, globs, retcnts) }()
			nw := func() any {
				if (ns >= 640) {
					return 16
				} else if (ns >= 320) {
					return 8
				} else {
					return 4
				}
			}()
			chunks := xaO2SplitNamesLoop(safe, nw, alWrap(alDiv(ns, nw)), alMod(ns, nw), nil)
			tasks := xaO2MkRwTasksLoop(
				chunks,
				stubs,
				globs,
				fseed,
				tfn,
				typtbl,
				totaltbl0,
				noalloc0,
				fncaps,
				hasraw,
				retcnts1,
				utbl,
				nil,
			)
			resVec := pmapVec(xaO2RwChunkWorker, tasks)
			mr := xaO2MergeRwVecMres(resVec, 0, alLen(resVec), funs, mresTbl, nil, nil)
			funs1 := nth(0, mr)
			chg1 := nth(1, mr)
			deep := xaAppendFast(deep0, nth(2, mr))
			mres1 := nth(3, mr)
			if (deep == nil) {
				return []any{funs1, chg1, mres1}
			} else {
				return xaO2RwDefunsLoopMres(
					deep,
					funs1,
					globs,
					fseed,
					tfn,
					typtbl,
					totaltbl0,
					noalloc0,
					fncaps,
					hasraw,
					retcnts1,
					mres1,
					chg1,
					utbl,
				)
			}
		}
	} else {
		return xaO2RwDefunsLoopMres(
			names,
			funs,
			globs,
			fseed,
			tfn,
			typtbl,
			totaltbl0,
			noalloc0,
			fncaps,
			hasraw,
			retcnts,
			mresTbl,
			nil,
			utbl,
		)
	}
}

// Top-level `-O2` AST optimization driver reusing precomputed `mres0` (also after a stripping pass that left the function
// table and order untouched), optionally skipping redundant generic pre-check when callers already ran
// `xa-o2-precheck-types-with`, and returning `(list mod2 rwchg mres1)`.
func xaO2TransformModMresOpts(mod0 any, mres0 any, skipGchk any) any {
	tt0 := xaCmodTyptbl(mod0)
	st0 := func() any { if (tt0 == nil) { return nil }; return alHead(alTail(tt0)) }()
	notc := (!(xaNthSafe(6, xaCmodCflags(mod0)) == nil))
	hasgen0 := alOr(
		xaCmodStrictTypesP(mod0),
		func() any {
			return alAnd(
				(!(st0 == nil)),
				func() any {
					return alOr(
						xaSbHasP(" ?has_gen", st0),
						func() any {
							return alOr(
								alAnd(
									xaSbHasP(" ?has_ho_strong", st0),
									func() any {
										return ((!alTruthy(xaTypTableEmptyP(tt0))) || (xaCmodSandboxP(mod0) == nil))
									},
								),
								func() any {
									return alAnd(xaSbHasP(" ?has_ho", st0), func() any { return (!alTruthy(xaTypTableEmptyP(tt0))) })
								},
							)
						},
					)
				},
			)
		},
	)
	_gchk := func() any {
		if ((skipGchk == nil) &&
			(notc == nil) &&
			alTruthy(hasgen0) &&
			(xaSbHasP(" ?o2_transformed", st0) == nil)) {
			return xaInferTypesModOpts(xaInferFixparamsWith(mod0, mres0), true, nil)
		} else {
			return nil
		}
	}()
	mod := xaStripLetAnnMod(mod0)
	names := xaCmodXcmfunord(mod)
	funs0 := xaCmodXcmfuns(mod)
	sb := xaCmodSandboxP(mod)
	mr0 := func() any {
		if ((!(mres0 == nil)) &&
			(alEq(mod, mod0) || (alEq(funs0, xaCmodXcmfuns(mod0)) && alEq(names, xaCmodXcmfunord(mod0))))) {
			return mres0
		} else {
			return xaO2MresBuild(names, funs0, nil)
		}
	}()
	fseed := xaO2BshadFns(names, nil)
	totaltbl0 := xaO2ComputeTotaltblWith(mod, mr0)
	rwTotal := func() any {
		if alTruthy(notc) {
			tt := xaCmodTyptbl(mod)
			return xaO2TotalGuardFree(
				names,
				totaltbl0,
				func() any { if (tt == nil) { return nil }; return alHead(tt) }(),
				nil,
			)
		} else {
			return totaltbl0
		}
	}()
	hasraw := xaO2ModHasRawStructP(mod)
	sr0 := xaO2NoallocSeedWith(names, funs0, hasraw, mr0, nil, nil)
	noalloc0 := xaO2NoallocFixpt(alTail(sr0), funs0, alHead(sr0), hasraw)
	rwr := xaO2RwDefunsParMres(
		names,
		funs0,
		xaCmodXcmglobs(mod),
		fseed,
		xaCmodTraceFn(mod),
		func() any { if alTruthy(notc) { return nil }; return xaCmodTyptbl(mod) }(),
		rwTotal,
		noalloc0,
		xaCmodFncaps(mod),
		hasraw,
		xaNthSafe(5, xaCmodCflags(mod)),
		mr0,
		sb,
		xaCmodUtbl(mod),
	)
	nfuns := nth(0, rwr)
	rwchg := nth(1, rwr)
	mres1 := nth(2, rwr)
	v := alTail(alTail(alTail(mod)))
	mod1a := func() any { if alTruthy(rwchg) { return xaCmodWithV(mod, alPut(v, 0, nfuns)) }; return mod }()
	tt1 := xaCmodTyptbl(mod1a)
	st1 := func() any { if (tt1 == nil) { return nil }; return alHead(alTail(tt1)) }()
	mod1 := func() any { if ((!(st1 == nil)) && alTruthy(hasgen0)) { return xaCmodSetTyptbl(mod1a, []any{alHead(tt1), xaSbPut(" ?o2_transformed", true, st1)}) }; return mod1a }()
	lintbl := xaO2ComputeLintblMres(mod1, (rwchg == nil), noalloc0, totaltbl0, fseed, hasraw, mres1)
	mod2 := xaCmodSetLintbl(
		xaCmodSetO2(
			mod1,
			[]any{
				true,
				nil,
				xaCmodTyptbl(mod1),
				xaCmodCflags(mod1),
				xaCmodRetguard(mod1),
				xaCmodExtra(mod1),
			},
		),
		lintbl,
	)
	return []any{mod2, rwchg, mres1}
}

// Queries whether a function parameter is certified for FBIP in-place HAMT map updates in `lintbl` (never a `&`
// borrow parameter, whose caller still owns the map).
func xaO2ParamMlinP(fname any, pname any, mod any) any {
	mtbl := xaLintblMap(xaCmodLintbl(mod))
	if (mtbl == nil) {
		return nil
	} else {
		hit := xaSbGetVal(fname, mtbl)
		return alAnd(
			(!(hit == nil)),
			func() any {
				return alAnd(
					xaStrInListP(pname, hit),
					func() any {
						return (xaO2ParamBorrowP(fname, pname, mod) == nil)
					},
				)
			},
		)
	}
}

// Queries whether a function parameter is certified for FBIP in-place destructive `reverse` in `lintbl` (never a `&`
// borrow parameter).
func xaO2ParamRlinP(fname any, pname any, mod any) any {
	rtbl := xaLintblRev(xaCmodLintbl(mod))
	if (rtbl == nil) {
		return nil
	} else {
		hit := xaSbGetVal(fname, rtbl)
		return alAnd(
			(!(hit == nil)),
			func() any {
				return alAnd(
					xaStrInListP(pname, hit),
					func() any {
						return (xaO2ParamBorrowP(fname, pname, mod) == nil)
					},
				)
			},
		)
	}
}

// True when a declared raw parameter type is a `&` borrow (Wave-T18): a symbol named exactly one of the borrow
// container types, or a list headed by one. Whole names only, so `&rest`, `&open` and other markers never match.
func xaO2BorrowRawtP(rawt any) any {
	h := func() any { if pairp(rawt) { return alHead(rawt) }; return rawt }()
	return alAnd(
		symbolp(h),
		func() any {
			return alAnd(
				(!(h == nil)),
				func() any {
					return xaStrIn(
						stringDowncase(alStr(h)),
						"&vec",
						"&map",
						"&record",
						"&strbuf",
						"&i64-vec",
						"&f64-vec",
						"&f32-vec",
						"&i32-vec",
						"&u8-vec",
					)
				},
			)
		},
	)
}

// Element `i` of a list, or nil past its end (or for a non-list).
func xaO2NthOrNil(xs any, i any) any {
	if (pairp(xs) == nil) {
		return nil
	} else if (i <= 0) {
		return alHead(xs)
	} else {
		return xaO2NthOrNil(alTail(xs), (i - 1))
	}
}

// Index of the parameter named `pname` in `params` from `i`, or -1.
func xaO2ParamIndex(params any, pname any, i any) any {
	if (pairp(params) == nil) {
		return -1
	} else if alEqual(alStr(alHead(params)), pname) {
		return i
	} else {
		return xaO2ParamIndex(alTail(params), pname, (i + 1))
	}
}

// True when parameter `pname` of module function `fname` is a `&` borrow: its uniqueness slot is `(bor . base)`, or
// its raw type (kept under `" ?gfn:<name>"` in generic modules) is a borrow type (xa-o2-borrow-rawt-p).
func xaO2ParamBorrowP(fname any, pname any, mod any) any {
	frec := xaSbGetVal(fname, xaCmodXcmfuns(mod))
	idx := func() any { if pairp(frec) { return xaO2ParamIndex(nth(2, frec), pname, 0) }; return -1 }()
	uh := xaUqUtblGet(fname, xaCmodUtbl(mod))
	slot := func() any { if (pairp(uh) && pairp(alTail(uh))) { return xaO2NthOrNil(alHead(alTail(uh)), idx) }; return nil }()
	tt := xaCmodTyptbl(mod)
	st := func() any { if pairp(tt) { return alHead(alTail(tt)) }; return nil }()
	gf := func() any { if (st == nil) { return nil }; return xaSbGetVal(alCat(" ?gfn:", fname), st) }()
	return alAnd(
		(idx >= 0),
		func() any {
			return alOr(
				(pairp(slot) && alEq(alHead(slot), alSym("bor"))),
				func() any {
					return alAnd(pairp(gf), func() any { return xaO2BorrowRawtP(xaO2NthOrNil(alHead(gf), idx)) })
				},
			)
		},
	)
}

// `mset` extended with every `&` borrow parameter of `fname` (xa-o2-param-borrow-p), so the HAMT map and `reverse`
// linear-ownership seeds (xa-o2-mlin-init-flags, xa-o2-rlin-init-flags) never take a borrowed parameter as a candidate.
func xaO2BorrowMset(fname any, params any, mod any, mset any) any {
	if (pairp(params) == nil) {
		return mset
	} else if alTruthy(xaO2ParamBorrowP(fname, alStr(alHead(params)), mod)) {
		return xaO2BorrowMset(fname, alTail(params), mod, xaAvlPut(alStr(alHead(params)), true, mset))
	} else {
		return xaO2BorrowMset(fname, alTail(params), mod, mset)
	}
}

// Enforces static `--caps` permission for a builtin during `-O2` precheck to match `-O1` codegen rejections.
func xaO2PreCapGuard(hname any, cspec any) any {
	if (cspec == nil) {
		return true
	} else {
		rc := xaOpRequiredCap(hname)
		if ((!(rc == nil)) && (xaCapAllowedP(rc, alTail(cspec)) == nil)) {
			panic(alCat("Capability error in codegen: ", alCat(hname, alCat(" requires capability ", rc))))
		} else {
			return true
		}
	}
}

// `xa-o2-pre-cap-guard` for a direct builtin call, using its call-site capability (`xa-op-call-required-cap`).
func xaO2PreCallCapGuard(hname any, args any, cspec any) any {
	if (cspec == nil) {
		return true
	} else {
		rc := xaOpCallRequiredCap(hname, args)
		if ((!(rc == nil)) && (xaCapAllowedP(rc, alTail(cspec)) == nil)) {
			panic(alCat("Capability error in codegen: ", alCat(hname, alCat(" requires capability ", rc))))
		} else {
			return true
		}
	}
}

// Validates `let`/`let*` binding lists are proper lists of 2-element `(sym expr)` pairs during `-O2` precheck.
func xaO2PreLetBndsOkP(bnds any) any {
	if (bnds == nil) {
		return true
	} else if (pairp(bnds) == nil) {
		return nil
	} else {
		b := alHead(bnds)
		if (pairp(b) &&
			alTruthy(xaAsmProperListP(b)) &&
			symbolp(alHead(b)) &&
			pairp(alTail(b)) &&
			(alTail(alTail(b)) == nil)) {
			return xaO2PreLetBndsOkP(alTail(bnds))
		} else {
			return nil
		}
	}
}

// Queues `let*` RHSs and body with sequentially extended lexical scope for `-O2` precheck.
func xaO2PrePushLetstar(bnds any, body any, lex any, stk any) any {
	if (bnds == nil) {
		return xaPushExprsWith(lex, stk, body)
	} else {
		b := alHead(bnds)
		s1 := alCons(alCons(nth(1, b), lex), stk)
		return xaO2PrePushLetstar(alTail(bnds), body, xaAvlPut(alStr(alHead(b)), true, lex), s1)
	}
}

// Validates `cond` clauses and queues expressions up to the first unconditional catch-all (`t`/`else`/`otherwise`).
func xaO2PrePushCond(cls any, lex any, funs any, globs any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if ((pairp(cl) == nil) || (xaAsmProperListP(cl) == nil)) {
			panic("Malformed cond clause")
		} else {
			tst := alHead(cl)
			iscatch := alOr(
				(alEqual(tst, true) && (xaSbHasP("t", lex) == nil)),
				func() any {
					return alAnd(
						(alEqual(tst, alSym("else")) || alEqual(tst, alSym("otherwise"))),
						func() any {
							return xaO2TfCondKwP(tst, lex, funs, globs)
						},
					)
				},
			)
			if alTruthy(iscatch) {
				return xaPushExprsWith(lex, stk, alTail(cl))
			} else {
				return xaO2PrePushCond(alTail(cls), lex, funs, globs, xaPushExprsWith(lex, stk, cl))
			}
		}
	}
}

// Validates `case` clauses and queues bodies up to the first default arm (`else`/`t`) during `-O2` precheck.
func xaO2PrePushCase(cls any, lex any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if ((pairp(cl) == nil) || (xaAsmProperListP(cl) == nil)) {
			panic("Malformed case clause")
		} else {
			s1 := xaPushExprsWith(lex, stk, alTail(cl))
			if alTruthy(xaCaseIsDefHeadP(alHead(cl))) {
				return s1
			} else {
				return xaO2PrePushCase(alTail(cls), lex, s1)
			}
		}
	}
}

// Whitelist of compiler-synthesized internal range/paren/subtag helpers accepted by `-O2` precheck at fixed arities.
func xaO2PreSpecialCallP(hn any, argc any) any {
	return ((alEqual(hn, "xa-std-lparen") && alEqual(argc, 0)) ||
		(alEqual(hn, "xa-std-rparen") && alEqual(argc, 0)) ||
		(alEqual(hn, "__xa_plain_vec_p") && alEqual(argc, 1)) ||
		(alEqual(hn, "__xa_raw_f64_struct_p") && alEqual(argc, 3)) ||
		(alEqual(hn, "__xa_raw_i64_struct_p") && alEqual(argc, 3)) ||
		(alEqual(hn, "__xa_str_range_to_sym") && alEqual(argc, 3)) ||
		(alEqual(hn, "__xa_str_range_to_str") && alEqual(argc, 3)) ||
		(alEqual(hn, "__xa_slice_chk") && alEqual(argc, 3)) ||
		(alEqual(hn, "__xa_map_get_str_range") && alEqual(argc, 4)) ||
		(alEqual(hn, "__xa_str_range_eq") && alEqual(argc, 4)))
}

// Validates call arity (<=1030 args), capability permission, and binding existence for `-O2` == `-O1` error parity.
func xaO2PreCheckCall(hn any, args any, argc any, lex any, rem any, funs any, globs any, cspec any, intop any) any {
	if (alEqual(hn, "__xa_par_vec") ||
		alEqual(hn, "__xa_par_ref") ||
		alEqual(hn, "__xa_par_run") ||
		alEqual(hn, "__xa_future") ||
		alEqual(hn, "__xa_ffi_cb")) {
		_ac := func() any {
			if alEqual(hn, "__xa_par_vec") {
				return true
			} else if alEqual(hn, "__xa_par_ref") {
				return xaArityCheck(hn, alCons(2, 2), argc)
			} else if alEqual(hn, "__xa_ffi_cb") {
				xaO2PreCapGuard(hn, cspec)
				return xaArityCheck(hn, alCons(3, 3), argc)
			} else {
				return xaArityCheck(hn, alCons(1, 1), argc)
			}
		}()
		return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop)
	} else if (!(xaSbHasP(hn, lex) == nil)) {
		return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop)
	} else if (alTruthy(xaNtCastHeadP(hn)) && alEqual(argc, 2)) {
		return xaO2PreLoop(xaPushExprsWith(lex, rem, alTail(args)), funs, globs, cspec, intop)
	} else if alTruthy(xaO2PreSpecialCallP(hn, argc)) {
		return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop)
	} else {
		fhit := xaSbGet(hn, funs)
		if ((fhit == nil) == nil) {
			frec := alTail(fhit)
			ar := nth(1, frec)
			_ac := func() any { if (ar < 0) { return true }; return xaArityCheck(hn, alCons(ar, ar), argc) }()
			if (argc > 1030) {
				panic("Too many call arguments (max 1030)")
			} else {
				return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop)
			}
		} else {
			bn := xaBiName(hn)
			binfo := xaBuiltinInfo(bn)
			if ((binfo == nil) == nil) {
				_cg := xaO2PreCallCapGuard(bn, args, cspec)
				_ac := xaArityCheck(bn, xaBuiltinArityRange(bn, alHead(binfo)), argc)
				return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop)
			} else if (alEqual(hn, "t") || alEqual(hn, "nil")) {
				return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop)
			} else {
				panic(alCat("Unbound variable: ", hn))
			}
		}
	}
}

// Single-pass explicit-stack validator matching every `-O1` compile-time rejection before `-O2` DCE/folding
// can erase dead errors.
func xaO2PreLoop(stk any, funs any, globs any, cspec any, intop any) any {
	if (stk == nil) {
		return true
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		expr := alHead(top)
		lex := alTail(top)
		if ((expr == nil) || numberp(expr) || stringp(expr) || alEq(expr, true)) {
			return xaO2PreLoop(rem, funs, globs, cspec, intop)
		} else if symbolp(expr) {
			nm := alStr(expr)
			if (alTruthy(xaSbHasP(nm, lex)) ||
				alEqual(nm, "t") ||
				alEqual(nm, "nil") ||
				alTruthy(xaSbHasP(nm, funs))) {
				return xaO2PreLoop(rem, funs, globs, cspec, intop)
			} else {
				bn := xaBiName(nm)
				if (!(xaBuiltinInfo(bn) == nil)) {
					_cg := xaO2PreCapGuard(bn, cspec)
					return xaO2PreLoop(rem, funs, globs, cspec, intop)
				} else {
					panic(alCat("Unbound variable: ", nm))
				}
			}
		} else if (pairp(expr) == nil) {
			return xaO2PreLoop(rem, funs, globs, cspec, intop)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			argc := xaChkPlen(args, 0)
			if (argc < 0) {
				panic("Malformed form: improper list")
			} else if (symbolp(hd) == nil) {
				return xaO2PreLoop(xaPushExprsWith(lex, rem, expr), funs, globs, cspec, intop)
			} else {
				__xar_case_k := hd
				switch __xar_case_k {
				case alSym("quote"):
					if (!(argc == 1)) {
						panic("Malformed quote form")
					} else {
						return xaO2PreLoop(rem, funs, globs, cspec, intop)
					}
				case alSym("if"):
					if ((argc < 2) || (argc > 3)) {
						panic("Malformed if form")
					} else {
						return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop)
					}
				case alSym("let"):
					if ((argc < 1) || (xaO2PreLetBndsOkP(alHead(args)) == nil)) {
						panic("Malformed let form")
					} else {
						bnds := alHead(args)
						s1 := xaPushLetRhss(bnds, lex, rem)
						nlex := xaSymSetAddList(xaCapLetNames(bnds, nil), lex)
						return xaO2PreLoop(xaPushExprsWith(nlex, s1, alTail(args)), funs, globs, cspec, intop)
					}
				case alSym("let*"):
					if ((argc < 1) || (xaO2PreLetBndsOkP(alHead(args)) == nil)) {
						panic("Malformed let* form")
					} else {
						return xaO2PreLoop(xaO2PrePushLetstar(alHead(args), alTail(args), lex, rem), funs, globs, cspec, intop)
					}
				case alSym("mv-let"):
					if ((argc < 2) || (xaAsmProperListP(alHead(args)) == nil)) {
						panic("Malformed mv-let form")
					} else {
						_idok := xaPureIdChk(alHead(args))
						pns := xaPureParamNames(alHead(args), nil)
						nlex := xaSymSetAddList(pns, lex)
						return xaO2PreLoop(
							alCons(alCons(nth(1, args), lex), xaPushExprsWith(nlex, rem, alTail(alTail(args)))),
							funs,
							globs,
							cspec,
							intop,
						)
					}
				case alSym("lambda"):
					if ((argc < 1) || (xaAsmProperListP(alHead(args)) == nil)) {
						panic("Malformed lambda form")
					} else if (xaListLen(alHead(args)) > 1030) {
						panic("Too many function parameters (max 1030)")
					} else {
						_idok := xaPureIdChk(alHead(args))
						lh := xaParseLambdaHdr(args)
						pns := nth(1, lh)
						lbody := nth(4, lh)
						_lmc := func() any { if alTruthy(intop) { return xaAnalyzeFnBodyWith(xaAppendFast(pns, xaAvlKeysStk([]any{lex}, nil)), lbody) }; return nil }()
						if (alTruthy(intop) && ((alHead(_lmc) == nil) == nil)) {
							panic("Pure error: TAG_CELL mutable closure box is not supported")
						} else {
							nlex := xaSymSetAddList(pns, lex)
							return xaO2PreLoop(xaPushExprsWith(nlex, rem, lbody), funs, globs, cspec, intop)
						}
					}
				case alSym("case"):
					if (argc < 1) {
						panic("Malformed case form")
					} else {
						return xaO2PreLoop(
							xaO2PrePushCase(alTail(args), lex, alCons(alCons(alHead(args), lex), rem)),
							funs,
							globs,
							cspec,
							intop,
						)
					}
				case alSym("cond"):
					return xaO2PreLoop(xaO2PrePushCond(args, lex, funs, globs, rem), funs, globs, cspec, intop)
				case alSym("setq"):
					panic("Pure error: Alien is strictly pure; setq is not supported")
				case alSym("while"):
					panic("Pure error: Alien is strictly pure; while is not supported")
				case alSym("defvar"):
					panic("Pure error: Alien is strictly pure; defvar is not supported")
				case alSym("return-val"):
					return xaO2PreLoop(
						func() any { if pairp(args) { return alCons(alCons(alHead(args), lex), rem) }; return rem }(),
						funs,
						globs,
						cspec,
						intop,
					)
				case alSym("progn"), alSym("and"), alSym("or"), alSym("values"), alSym("with-arena"), alSym("catch-return"):
					return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop)
				default:
					hn := alStr(hd)
					if ((alLen(hn) > 0) && (alAt(hn, 0) == 95)) {
						if alEqual(hn, "__xa_vec_lit") {
							return xaO2PreLoop(rem, funs, globs, cspec, intop)
						} else if alEqual(hn, "__xa_contract_fail") {
							return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop)
						} else if alEqual(hn, "__xa_contract_nonnegative") {
							_ac := xaArityCheck(">=", alCons(2, 2), argc)
							return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop)
						} else if (alEqual(hn, "__xa_raw_f64_struct") || alEqual(hn, "__xa_raw_i64_struct")) {
							if (argc < 1) {
								panic(alCat("Malformed ", hn))
							} else {
								return xaO2PreLoop(xaPushExprsWith(lex, rem, alTail(args)), funs, globs, cspec, intop)
							}
						} else if (alEqual(hn, "__xa_raw_f64_ref") || alEqual(hn, "__xa_raw_i64_ref")) {
							if (!(argc == 2)) {
								panic(alCat("Malformed ", hn))
							} else {
								return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop)
							}
						} else if alEqual(hn, "__xa_plain_vec_p") {
							if (!(argc == 1)) {
								panic("Malformed __xa_plain_vec_p")
							} else {
								return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop)
							}
						} else if (alEqual(hn, "__xa_raw_f64_struct_p") || alEqual(hn, "__xa_raw_i64_struct_p")) {
							if (!(argc == 3)) {
								panic(alCat("Malformed ", hn))
							} else {
								return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop)
							}
						} else if alEqual(hn, "__xa_lam_ret") {
							if ((!(argc == 1)) || (stringp(alHead(args)) == nil)) {
								panic("Malformed __xa_lam_ret")
							} else {
								return xaO2PreLoop(rem, funs, globs, cspec, intop)
							}
						} else if alEqual(hn, "__xa_setq") {
							if ((!(argc == 2)) || (symbolp(alHead(args)) == nil)) {
								panic("Malformed __xa_setq form")
							} else {
								vnm := alStr(alHead(args))
								if (xaSbHasP(vnm, lex) == nil) {
									panic(alCat("Pure error: __xa_setq requires unboxed local slot: ", vnm))
								} else {
									return xaO2PreLoop(alCons(alCons(nth(1, args), lex), rem), funs, globs, cspec, intop)
								}
							}
						} else if alEqual(hn, "__xa_uniq") {
							if ((argc < 2) || (argc > 4)) {
								panic("Malformed __xa_uniq form")
							} else {
								return xaO2PreLoop(alCons(alCons(nth(1, args), lex), rem), funs, globs, cspec, intop)
							}
						} else if alEqual(hn, "__xa_while") {
							if (argc < 1) {
								panic("Malformed __xa_while form")
							} else {
								return xaO2PreLoop(xaPushExprsWith(lex, rem, args), funs, globs, cspec, intop)
							}
						} else {
							return xaO2PreCheckCall(hn, args, argc, lex, rem, funs, globs, cspec, intop)
						}
					} else {
						return xaO2PreCheckCall(hn, args, argc, lex, rem, funs, globs, cspec, intop)
					}
				}
			}
		}
	}
}

// Validates parameter counts (<=1030), form shapes, `TAG_CELL` bans, and bodies for all module functions in
// `-O2` precheck, reusing precomputed `mres-tbl` entries when available.
func xaO2PreCheckDefunsWith(names any, funs any, globs any, cspec any, mresTbl any) any {
	if (names == nil) {
		return true
	} else {
		fn := alHead(names)
		frec := xaSbGetVal(fn, funs)
		if (frec == nil) {
			return xaO2PreCheckDefunsWith(alTail(names), funs, globs, cspec, mresTbl)
		} else {
			params := nth(2, frec)
			body := nth(3, frec)
			if (body == nil) {
				return xaO2PreCheckDefunsWith(alTail(names), funs, globs, cspec, mresTbl)
			} else if (xaListLen(params) > 1030) {
				panic("Too many function parameters (max 1030)")
			} else if ((xaAsmProperListP(params) == nil) ||
				(xaO2ScAllSymsP(params) == nil) ||
				(xaAsmProperListP(body) == nil)) {
				panic(alCat("Malformed defun form: ", fn))
			} else {
				mhit := xaSbGetVal(fn, mresTbl)
				mc := func() any { if (!(mhit == nil)) { return mhit }; return xaAnalyzeFnBodyWith(params, body) }()
				if ((alHead(mc) == nil) == nil) {
					panic("Pure error: TAG_CELL mutable closure box is not supported")
				} else {
					lex0 := xaSymSetAddList(params, nil)
					_ok := xaO2PreLoop(xaPushExprsWith(lex0, nil, body), funs, globs, cspec, nil)
					return xaO2PreCheckDefunsWith(alTail(names), funs, globs, cspec, mresTbl)
				}
			}
		}
	}
}

// Seed -O2 pre-check function table with (extern-c ...) declarations so FFI calls validate arity cleanly.
func xaO2PreSeedFfiExterns(exts any, funs any) any {
	if (exts == nil) {
		return funs
	} else {
		d := alHead(exts)
		anm := xaFfiExtAlienName(d)
		ar := xaFfiListLen(xaFfiExtParams(d))
		return xaO2PreSeedFfiExterns(alTail(exts), xaSbPut(anm, []any{nil, ar}, funs))
	}
}

// Entry point running `-O1`-equivalent compile-time validation reusing precomputed `mres-tbl`.
func xaO2PrecheckModWith(mod any, mresTbl any) any {
	gord := xaCmodXcmglobord(mod)
	if (!(gord == nil)) {
		panic(alCat("Pure error: mutable globals are not supported: ", alTail(alHead(gord))))
	} else {
		ffi := xaCmodFfi(mod)
		exts := func() any { if pairp(ffi) { return alHead(ffi) }; return nil }()
		funs := xaO2PreSeedFfiExterns(exts, xaCmodXcmfuns(mod))
		globs := xaCmodXcmglobs(mod)
		cspec := xaCmodCaps(mod)
		_ok1 := xaO2PreCheckDefunsWith(xaCmodXcmfunord(mod), funs, globs, cspec, mresTbl)
		_ok2 := xaO2PreLoop(xaPushExprsWith(nil, nil, xaCmodXcmtops(mod)), funs, globs, cspec, true)
		return mod
	}
}

// Verifies a function has unique non-reserved parameter names and 1–4 `f64`-typed parameters for `$f64` ABI
// eligibility.
func xaO2F64abiCountF64(params any, ptypes any, seen any, nf64 any) any {
	if (params == nil) {
		return ((nf64 >= 1) && (nf64 <= 4))
	} else {
		p := alStr(alHead(params))
		if (alEqual(p, "nil") || alEqual(p, "t") || (!(xaSbHasP(p, seen) == nil))) {
			return nil
		} else {
			pt := func() any { if (ptypes == nil) { return 0 }; return alHead(ptypes) }()
			rpt := func() any { if (ptypes == nil) { return nil }; return alTail(ptypes) }()
			if alEqual(pt, "f64") {
				if (nf64 >= 4) {
					return nil
				} else {
					return xaO2F64abiCountF64(alTail(params), rpt, xaAvlPut(p, true, seen), (nf64 + 1))
				}
			} else {
				return xaO2F64abiCountF64(alTail(params), rpt, xaAvlPut(p, true, seen), nf64)
			}
		}
	}
}

