// [Alien pure view (go) | 37 fns, 0 structs | 0 effectful]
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
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
func alValues(xs ...any) []any { return xs }

// True when `pat` is a `(record ...)` pattern form.
func xaoT18RecPatP(pat any) bool {
	return (pairp(pat) &&
		alTruthy(xaoProperListP(pat)) &&
		alTruthy(xaoNonNilSymP(alHead(pat))) &&
		alEqual(stringDowncase(alStr(alHead(pat))), "record"))
}

// True when `pat` is a `(: ...)` type pattern form.
func xaoT18TyPatP(pat any) bool {
	return (pairp(pat) &&
		alTruthy(xaoProperListP(pat)) &&
		alTruthy(xaoNonNilSymP(alHead(pat))) &&
		alEqual(stringDowncase(alStr(alHead(pat))), ":"))
}

// True when `x` is the keyword symbol `:opt` (case-insensitive).
func xaoT18OptKwP(x any) bool {
	return (alTruthy(xaoNonNilSymP(x)) && alEqual(stringDowncase(alStr(x)), ":opt"))
}

// True when `x` is a keyword symbol (`:foo`, length >= 2).
func xaoT18KwSymP(x any) bool {
	return (alTruthy(xaoNonNilSymP(x)) &&
		alTruthy(func() any {
			s := alStr(x)
			return ((alLen(s) > 1) && (alAt(s, 0) == 58))
		}()))
}

// Extracts the bound variable symbol from a pun key `:host` -> `host`, or nil for `:_`/`:t`/`:nil`.
func xaoT18PunSym(k any) any {
	if (!alTruthy(xaoT18KwSymP(k))) {
		return nil
	} else {
		ks := alStr(k)
		bstr := alSub(ks, 1, alLen(ks))
		blow := stringDowncase(bstr)
		if (alEqual(blow, "_") || alEqual(blow, "t") || alEqual(blow, "nil")) {
			return nil
		} else {
			return alSym(bstr)
		}
	}
}

// True when `x` is a valid non-nil, non-t, non-keyword variable symbol for binding forms.
func xaoT18ValidVarSymP(x any) bool {
	if ((!alTruthy(xaoNonNilSymP(x))) || alEq(x, true)) {
		return nil
	} else {
		s := stringDowncase(alStr(x))
		return ((!(alEqual(s, "nil"))) && (!(alEqual(s, "t"))) && (!alTruthy(xaoT18KwSymP(x))))
	}
}

// Collects bound variables from `(record fpat ... [&open])` args: puns, sub-pattern binders, and default binders
// (never keys, `:opt`, `&open`, or default expressions).
func xaoT18CollectRecPatVars(args any, acc any) any {
	if (!pairp(args)) {
		return acc
	} else {
		el := alHead(args)
		return xaoT18CollectRecPatVars(
			alTail(args),
			func() any {
				if (pairp(el) && alTruthy(xaoProperListP(el))) {
					n := xaoProperListLen(el)
					if (n == 1) {
						bs := xaoT18PunSym(alHead(el))
						if (bs == nil) {
							return acc
						} else {
							return alCons(bs, acc)
						}
					} else if ((n == 2) && (!alTruthy(xaoT18OptKwP(alHead(alTail(el)))))) {
						return xaoCollectMatchSubpatVars(alHead(alTail(el)), acc)
					} else if ((n == 3) && alTruthy(xaoT18OptKwP(alHead(alTail(el))))) {
						return xaoCollectMatchSubpatVars(nth(2, el), acc)
					} else if ((n == 4) && alTruthy(xaoT18OptKwP(alHead(alTail(el)))) && alTruthy(xaoNonNilSymP(nth(2, el)))) {
						bx := nth(2, el)
						blow := stringDowncase(alStr(bx))
						if (alEqual(blow, "_") || alEqual(blow, "t") || alEqual(blow, "nil")) {
							return acc
						} else {
							return alCons(bx, acc)
						}
					} else {
						return acc
					}
				} else {
					return acc
				}
			}(),
		)
	}
}

// Collects every record default expression nested inside `pat`, skipping quoted data, types in `(: p T)`, and keys.
func xaoT18CollectPatDflts(pat any, acc any) any {
	if (!(pairp(pat) && alTruthy(xaoProperListP(pat)) && alTruthy(xaoNonNilSymP(alHead(pat))))) {
		return acc
	} else if (alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit"))) {
		return acc
	} else if alTruthy(xaoT18TyPatP(pat)) {
		if (pairp(alTail(pat)) && pairp(alTail(alTail(pat)))) {
			return xaoT18CollectPatDflts(alHead(alTail(pat)), acc)
		} else {
			return acc
		}
	} else if alTruthy(xaoT18RecPatP(pat)) {
		return xaoT18CollectRecDflts(alTail(pat), acc)
	} else {
		return xaoT18CollectPatsDflts(alTail(pat), acc)
	}
}

// Helper collecting default expressions from record field patterns.
// local
func xaoT18CollectRecDflts(args any, acc any) any {
	if (!pairp(args)) {
		return acc
	} else {
		el := alHead(args)
		return xaoT18CollectRecDflts(
			alTail(args),
			func() any {
				if (pairp(el) && alTruthy(xaoProperListP(el))) {
					n := xaoProperListLen(el)
					if ((n == 2) && (!alTruthy(xaoT18OptKwP(alHead(alTail(el)))))) {
						return xaoT18CollectPatDflts(alHead(alTail(el)), acc)
					} else if ((n == 3) && alTruthy(xaoT18OptKwP(alHead(alTail(el))))) {
						return xaoT18CollectPatDflts(nth(2, el), acc)
					} else if ((n == 4) && alTruthy(xaoT18OptKwP(alHead(alTail(el))))) {
						return alCons(nth(3, el), acc)
					} else {
						return acc
					}
				} else {
					return acc
				}
			}(),
		)
	}
}

// Helper collecting default expressions across a list of sub-patterns.
// local
func xaoT18CollectPatsDflts(ps any, acc any) any {
	if (!pairp(ps)) {
		return acc
	} else {
		return xaoT18CollectPatsDflts(alTail(ps), xaoT18CollectPatDflts(alHead(ps), acc))
	}
}

// Verifies every binding in a multi-binding `if-some`/`when-some` list has a valid variable symbol.
// local
func xaoT18SomeBndsVarsOkP(bnds any) bool {
	if (bnds == nil) {
		return true
	} else {
		b := alHead(bnds)
		v := xaoBindVarSym(b)
		if alTruthy(xaoT18ValidVarSymP(v)) {
			return xaoT18SomeBndsVarsOkP(alTail(bnds))
		} else {
			panic("non-exhaustive")
		}
	}
}

// Parses `(if-some bnds then [else])` or `(when-some bnds body ...)` into
// `#(is-single norm-bnds body-list has-else else-expr)`, or nil if malformed.
func xaoT18ParseSome(expr any, tctx any) any {
	if (!(pairp(expr) && alTruthy(xaoProperListP(expr)) && alTruthy(xaoNonNilSymP(alHead(expr))))) {
		return nil
	} else {
		hd := alHead(expr)
		isIf := alEq(hd, alSym("if-some"))
		isWh := alEq(hd, alSym("when-some"))
		args := alTail(expr)
		n := xaoProperListLen(args)
		if (!(alTruthy(isIf) || alTruthy(isWh))) {
			return nil
		} else if (alTruthy(isIf) && ((n < 2) || (n > 3))) {
			return nil
		} else if (alTruthy(isWh) && (n < 2)) {
			return nil
		} else {
			bnds := alHead(args)
			if (!(pairp(bnds) && alTruthy(xaoProperListP(bnds)))) {
				return nil
			} else {
				nb := func() any {
					if symbolp(alHead(bnds)) {
						if ((xaoProperListLen(bnds) == 2) && alTruthy(xaoT18ValidVarSymP(alHead(bnds)))) {
							return alCons(true, []any{[]any{alHead(bnds), alHead(alTail(bnds))}})
						} else {
							return nil
						}
					} else if pairp(alHead(bnds)) {
						if (alTruthy(xaoValidLetBindsWithP(bnds, nil, tctx)) && alTruthy(xaoT18SomeBndsVarsOkP(bnds))) {
							return alCons(nil, bnds)
						} else {
							return nil
						}
					} else {
						return nil
					}
				}()
				if (nb == nil) {
					return nil
				} else if alTruthy(isIf) {
					return []any{
						alHead(nb),
						alTail(nb),
						[]any{alHead(alTail(args))},
						(n == 3),
						func() any { if (n == 3) { return nth(2, args) }; return nil }(),
					}
				} else {
					return []any{alHead(nb), alTail(nb), alTail(args), nil, nil}
				}
			}
		}
	}
}

// Parses `(if-match pat e then [else])` or `(when-match pat e body ...)` into
// `#(pat e body-list has-else else-expr)`, or nil if malformed.
func xaoT18ParseIfmatch(expr any) any {
	if (!(pairp(expr) && alTruthy(xaoProperListP(expr)) && alTruthy(xaoNonNilSymP(alHead(expr))))) {
		return nil
	} else {
		hd := alHead(expr)
		isIf := alEq(hd, alSym("if-match"))
		isWh := alEq(hd, alSym("when-match"))
		args := alTail(expr)
		n := xaoProperListLen(args)
		if (!(alTruthy(isIf) || alTruthy(isWh))) {
			return nil
		} else if (alTruthy(isIf) && ((n < 3) || (n > 4))) {
			return nil
		} else if (alTruthy(isWh) && (n < 3)) {
			return nil
		} else if alTruthy(isIf) {
			return []any{
				alHead(args),
				alHead(alTail(args)),
				[]any{nth(2, args)},
				(n == 4),
				func() any { if (n == 4) { return nth(3, args) }; return nil }(),
			}
		} else {
			return []any{alHead(args), alHead(alTail(args)), alTail(alTail(args)), nil, nil}
		}
	}
}

// Pushes record default expressions from `pat` onto `xao-improper-loop`'s worklist at depth 0.
func xaoT18ImproperPushPat(pat any, stk any) any {
	return xaoImproperPush(xaoT18CollectPatDflts(pat, nil), 0, stk)
}

// Validates `->>` steps inside record pattern default expressions of `pat`.
func xaoT18CheckThreadPat(pat any, macros any) any {
	return xaoCheckThreadList(xaoT18CollectPatDflts(pat, nil), macros)
}

// Validates `->>` steps across `if-some`/`when-some` initializers and branch bodies.
func xaoT18CheckThreadSome(args any, macros any) any {
	if (!(pairp(args) && pairp(alTail(args)))) {
		return nil
	} else {
		bnds := alHead(args)
		err := func() any {
			if (!(pairp(bnds) && alTruthy(xaoProperListP(bnds)))) {
				return nil
			} else if symbolp(alHead(bnds)) {
				if pairp(alTail(bnds)) {
					return xaoCheckThreadExpr(alHead(alTail(bnds)), macros)
				} else {
					return nil
				}
			} else {
				return xaoCheckThreadBnds(bnds, macros)
			}
		}()
		if (err == nil) {
			return xaoCheckThreadList(alTail(args), macros)
		} else {
			return err
		}
	}
}

// Validates `->>` steps across `if-match`/`when-match` scrutinee, pattern defaults, and branch bodies.
func xaoT18CheckThreadIfmatch(args any, macros any) any {
	if (!(pairp(args) && pairp(alTail(args)))) {
		return nil
	} else {
		e0 := xaoT18CheckThreadPat(alHead(args), macros)
		if (!(e0 == nil)) {
			return e0
		} else {
			e1 := xaoCheckThreadExpr(alHead(alTail(args)), macros)
			if (e1 == nil) {
				return xaoCheckThreadList(alTail(alTail(args)), macros)
			} else {
				return e1
			}
		}
	}
}

// Pushes record defaults inside `pat` paired with enclosing `sh` onto the purity worklist.
func xaoT18PushPatDfltsSh(pat any, sh any, stk any) any {
	return xaoPushExprsSh(xaoT18CollectPatDflts(pat, nil), sh, stk)
}

// Purity worklist expansion for `if-some`/`when-some` (sequential binders over then/body; enclosing `sh` for else).
func xaoT18PushSomeSh(expr any, sh any, rem any, tctx any) any {
	sp := xaoT18ParseSome(expr, tctx)
	if (sp == nil) {
		return nil
	} else {
		__th_1 := func() any { if alTruthy(alAt(sp, 3)) { return alCons(alCons(alAt(sp, 4), sh), rem) }; return rem }()
		__th_2 := xaoPushLetstarSh(alAt(sp, 1), sh, alAt(sp, 2), __th_1)
		return alCons(true, __th_2)
	}
}

// Purity worklist expansion for `if-match`/`when-match` (pat binders over then/body; enclosing `sh` for e, defaults, else).
func xaoT18PushIfmatchSh(expr any, sh any, rem any) any {
	sp := xaoT18ParseIfmatch(expr)
	if (sp == nil) {
		return nil
	} else {
		pat := alAt(sp, 0)
		pvars := xaoCollectMatchPatVars(pat, nil)
		csh := xaoShadowAddSyms(pvars, sh)
		__th_1 := func() any { if alTruthy(alAt(sp, 3)) { return alCons(alCons(alAt(sp, 4), sh), rem) }; return rem }()
		__th_2 := xaoPushExprsSh(alAt(sp, 2), csh, __th_1)
		__th_3 := xaoT18PushPatDfltsSh(pat, sh, __th_2)
		__th_4 := alCons(alCons(alAt(sp, 1), sh), __th_3)
		return alCons(true, __th_4)
	}
}

// Walks a `(record ...)` pattern in `xao-pat-walk`: puns and default binders taint as `'num`; sub-patterns walk with
// unknown field type (fail-closed); keys and default expressions are never binders.
func xaoT18PatWalkRec(args any, ctors any, aliases any, acc any) any {
	if (!pairp(args)) {
		return acc
	} else {
		el := alHead(args)
		return xaoT18PatWalkRec(
			alTail(args),
			ctors,
			aliases,
			func() any {
				if (pairp(el) && alTruthy(xaoProperListP(el))) {
					n := xaoProperListLen(el)
					if (n == 1) {
						bs := xaoT18PunSym(alHead(el))
						if (bs == nil) {
							return acc
						} else {
							return xaoPatAccPut(acc, bs, alSym("num"))
						}
					} else if ((n == 2) && (!alTruthy(xaoT18OptKwP(alHead(alTail(el)))))) {
						return xaoPatWalk(alHead(alTail(el)), nil, nil, nil, nil, ctors, aliases, acc)
					} else if ((n == 3) && alTruthy(xaoT18OptKwP(alHead(alTail(el))))) {
						return xaoPatWalk(nth(2, el), nil, nil, nil, nil, ctors, aliases, acc)
					} else if ((n == 4) && alTruthy(xaoT18OptKwP(alHead(alTail(el)))) && alTruthy(xaoNonNilSymP(nth(2, el)))) {
						bx := nth(2, el)
						blow := stringDowncase(alStr(bx))
						if (alEqual(blow, "_") || alEqual(blow, "t") || alEqual(blow, "nil")) {
							return acc
						} else {
							return xaoPatAccPut(acc, bx, alSym("num"))
						}
					} else {
						return acc
					}
				} else {
					return acc
				}
			}(),
		)
	}
}

// Walks a `(: p T)` pattern in `xao-pat-walk`: only `p` is walked (under type `T`); `T` is never a binder.
func xaoT18PatWalkTy(args any, ctors any, aliases any, acc any) any {
	if (pairp(args) && pairp(alTail(args)) && (alTail(alTail(args)) == nil)) {
		return xaoPatWalk(alHead(args), alHead(alTail(args)), aliases, nil, nil, ctors, aliases, acc)
	} else {
		return acc
	}
}

// Pushes record defaults inside `pat` paired with enclosing `iv0` onto the taint worklist.
func xaoT18TaintPushPatDflts(pat any, iv0 any, stk any) any {
	return xaoTaintPushList(xaoT18CollectPatDflts(pat, nil), iv0, stk)
}

// Pushes `if-some`/`when-some` initializers, then/body, and optional else onto the taint worklist.
func xaoT18TaintPushSome(e any, shadow any, iv any, tctx any, rem any) any {
	sp := xaoT18ParseSome(e, tctx)
	if (sp == nil) {
		return alCons(alCons(alHead(e), iv), alCons(alCons(alTail(e), iv), rem))
	} else {
		bnds := alAt(sp, 1)
		body := alAt(sp, 2)
		allEs := func() any { if alTruthy(alAt(sp, 3)) { return alCons(alAt(sp, 4), body) }; return body }()
		muts := xaoCollectSetqVarsList(allEs, xaoBindsRhsSetqSyms(bnds, nil))
		iv0 := xaoIntvarsDelMutSyms(muts, iv)
		stk0 := func() any { if alTruthy(alAt(sp, 3)) { return alCons(alCons(alAt(sp, 4), iv0), rem) }; return rem }()
		return xaoTaintPushLetstar(bnds, body, shadow, iv0, muts, tctx, stk0)
	}
}

// Pushes `if-match`/`when-match` scrutinee, defaults, then/body, and optional else onto the taint worklist.
func xaoT18TaintPushIfmatch(e any, shadow any, iv any, tctx any, rem any) any {
	sp := xaoT18ParseIfmatch(e)
	if (sp == nil) {
		return alCons(alCons(alHead(e), iv), alCons(alCons(alTail(e), iv), rem))
	} else {
		pat := alAt(sp, 0)
		scrut := alAt(sp, 1)
		scrutK := xaoScrutineePvarKindCtx(
			scrut,
			xaoExprMayBeNonIntCtxP(scrut, shadow, iv, tctx),
			shadow,
			iv,
			tctx,
		)
		iv0 := xaoIntvarsDelMutSyms(xaoCollectSetqVars(scrut, nil), iv)
		civ := xaoMatchClauseIv(pat, scrut, scrutK, shadow, iv0, tctx)
		__th_1 := func() any { if alTruthy(alAt(sp, 3)) { return alCons(alCons(alAt(sp, 4), iv0), rem) }; return rem }()
		__th_2 := xaoTaintPushList(alAt(sp, 2), civ, __th_1)
		__th_3 := xaoT18TaintPushPatDflts(pat, iv0, __th_2)
		return alCons(alCons(scrut, iv), __th_3)
	}
}

// Non-int branch push for `if-some`/`when-some` (`when-some` and 2-arg `if-some` may return nil, hence non-int).
func xaoT18NiPushSome(e any, sh any, iv any, tctx any, rem any) any {
	sp := xaoT18ParseSome(e, tctx)
	if ((sp == nil) || (!(alTruthy(alAt(sp, 3))))) {
		return alCons(nil, nil)
	} else {
		bnds := alAt(sp, 1)
		thenE := alHead(alAt(sp, 2))
		elseE := alAt(sp, 4)
		muts := xaoCollectSetqVarsList([]any{thenE, elseE}, xaoBindsRhsSetqSyms(bnds, nil))
		iv0 := xaoIntvarsDelMutSyms(muts, iv)
		bsh, biv := xaoLetstarFinalEnvsCtx(bnds, sh, iv0, muts, tctx)
		return alCons(true, alCons([]any{thenE, bsh, biv}, alCons([]any{elseE, sh, iv0}, rem)))
	}
}

// Non-int branch push for `if-match`/`when-match` (`when-match` and 3-arg `if-match` may return nil, hence non-int).
func xaoT18NiPushIfmatch(e any, sh any, iv any, tctx any, rem any) any {
	sp := xaoT18ParseIfmatch(e)
	if ((sp == nil) || (!(alTruthy(alAt(sp, 3))))) {
		return alCons(nil, nil)
	} else {
		pat := alAt(sp, 0)
		scrut := alAt(sp, 1)
		thenE := alHead(alAt(sp, 2))
		elseE := alAt(sp, 4)
		scrutK := xaoScrutineePvarKindCtx(scrut, xaoExprMayBeNonIntCtxP(scrut, sh, iv, tctx), sh, iv, tctx)
		iv0 := xaoIntvarsDelMutSyms(xaoCollectSetqVars(scrut, nil), iv)
		pvars := xaoCollectMatchPatVars(pat, nil)
		csh := xaoShadowAddSyms(pvars, sh)
		civ := xaoMatchClauseIv(pat, scrut, scrutK, sh, iv0, tctx)
		return alCons(true, alCons([]any{thenE, csh, civ}, alCons([]any{elseE, sh, iv0}, rem)))
	}
}

// Depth-bounded pattern default optimizer (capped at depth 256 so hostile deep patterns stay untouched without stack overflow).
func xaoT18OptPatD(pat any, laws any, maxIters int64, nodeCap int64, impureFns any, shadow any, intVars any, hasSetq bool, epset any, depth int64) any {
	if (depth >= 256) {
		return alValues(pat, true, nil, nil)
	} else if (!(pairp(pat) && alTruthy(xaoProperListP(pat)) && alTruthy(xaoNonNilSymP(alHead(pat))))) {
		return alValues(pat, true, nil, nil)
	} else if (alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit"))) {
		return alValues(pat, true, nil, nil)
	} else if alTruthy(xaoT18TyPatP(pat)) {
		if (pairp(alTail(pat)) && pairp(alTail(alTail(pat)))) {
			op, ok, chg, certs := xaoT18OptPatD(
	alHead(alTail(pat)),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	alWrap((depth + 1)),
)
			return alValues(func() any { if alTruthy(chg) { return alCons(alHead(pat), alCons(op, alTail(alTail(pat)))) }; return pat }(), ok, chg, certs)
		} else {
			return alValues(pat, true, nil, nil)
		}
	} else if alTruthy(xaoT18RecPatP(pat)) {
		oflds, ok, chg, certs := xaoT18OptRecFields(
	alTail(pat),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	alWrap((depth + 1)),
	nil,
	nil,
	true,
	nil,
)
		return alValues(func() any { if alTruthy(chg) { return alCons(alHead(pat), oflds) }; return pat }(), ok, chg, certs)
	} else {
		osubs, ok, chg, certs := xaoT18OptPatList(
	alTail(pat),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	alWrap((depth + 1)),
	nil,
	nil,
	true,
	nil,
)
		return alValues(func() any { if alTruthy(chg) { return alCons(alHead(pat), osubs) }; return pat }(), ok, chg, certs)
	}
}

// Optimizes ONLY default expressions `dflt` inside `(:k :opt x dflt)` anywhere in `pat`, using the enclosing
// `shadow` and `int-vars`; never rewrites inside `T` of `(: p T)`, record keys, or binders.
func xaoT18OptPat(pat any, laws any, maxIters int64, nodeCap int64, impureFns any, shadow any, intVars any, hasSetq bool, epset any) any {
	return xaoT18OptPatD(pat, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, 0)
}

// Helper optimizing default expressions and nested sub-patterns across `(record ...)` field patterns.
// local
func xaoT18OptRecFields(xs any, laws any, maxIters int64, nodeCap int64, impureFns any, shadow any, intVars any, hasSetq bool, epset any, depth int64, acc any, certs any, allOk bool, anyChg bool) (any, any, any, any) {
	if (xs == nil) {
		return reverse(acc), allOk, anyChg, certs
	} else {
		el := alHead(xs)
		nel, ok, chg, lcerts := func() any {
	if (pairp(el) && alTruthy(xaoProperListP(el))) {
		n := xaoProperListLen(el)
		if ((n == 2) && (!alTruthy(xaoT18OptKwP(alHead(alTail(el)))))) {
			op, ok1, chg1, cs1 := xaoT18OptPatD(
	alHead(alTail(el)),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	depth,
)
			return alValues(func() any { if alTruthy(chg1) { return []any{alHead(el), op} }; return el }(), ok1, chg1, cs1)
		} else if ((n == 3) && alTruthy(xaoT18OptKwP(alHead(alTail(el))))) {
			op, ok1, chg1, cs1 := xaoT18OptPatD(
	nth(2, el),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	depth,
)
			return alValues(func() any { if alTruthy(chg1) { return []any{alHead(el), alHead(alTail(el)), op} }; return el }(), ok1, chg1, cs1)
		} else if ((n == 4) && alTruthy(xaoT18OptKwP(alHead(alTail(el))))) {
			od, _, ok1, chg1, pc1 := xaoOptimizeExprRecD(
	nth(3, el),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	depth,
)
			return alValues(func() any { if alTruthy(chg1) { return []any{alHead(el), alHead(alTail(el)), nth(2, el), od} }; return el }(), ok1, chg1, func() any { if alTruthy(chg1) { return []any{pc1} }; return nil }())
		} else {
			return alValues(el, true, nil, nil)
		}
	} else {
		return alValues(el, true, nil, nil)
	}
}()
		return xaoT18OptRecFields(
			alTail(xs),
			laws,
			maxIters,
			nodeCap,
			impureFns,
			shadow,
			intVars,
			hasSetq,
			epset,
			depth,
			alCons(nel, acc),
			xaoAppendFast(lcerts, certs),
			alAnd(allOk, func() any { return ok }),
			alOr(anyChg, func() any { return chg }),
		)
	}
}

// Helper mapping `xao-t18-opt-pat-d` across sub-patterns of a compound pattern.
// local
func xaoT18OptPatList(xs any, laws any, maxIters int64, nodeCap int64, impureFns any, shadow any, intVars any, hasSetq bool, epset any, depth int64, acc any, certs any, allOk bool, anyChg bool) (any, any, any, any) {
	if (xs == nil) {
		return reverse(acc), allOk, anyChg, certs
	} else {
		op, ok, chg, lcerts := xaoT18OptPatD(
	alHead(xs),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	depth,
)
		return xaoT18OptPatList(
			alTail(xs),
			laws,
			maxIters,
			nodeCap,
			impureFns,
			shadow,
			intVars,
			hasSetq,
			epset,
			depth,
			alCons(op, acc),
			xaoAppendFast(lcerts, certs),
			alAnd(allOk, func() any { return ok }),
			alOr(anyChg, func() any { return chg }),
		)
	}
}

// Optimizes `(if-some bnds then [else])` or `(when-some bnds body ...)` with sequential binder scoping.
func xaoT18OptSome(hd any, expr any, laws any, maxIters int64, nodeCap int64, impureFns any, shadow any, intVars any, hasSetq bool, epset any, depth int64) (any, any, any, any, any) {
	sp := xaoT18ParseSome(expr, epset)
	if (sp == nil) {
		return expr, nil, true, nil, nil
	} else {
		isSingle := alAt(sp, 0)
		bnds := alAt(sp, 1)
		body := alAt(sp, 2)
		hasElse := alAt(sp, 3)
		elseE := alAt(sp, 4)
		allEs := func() any { if alTruthy(hasElse) { return alCons(elseE, body) }; return body }()
		muts := func() any { if alTruthy(hasSetq) { return xaoCollectSetqVarsList(allEs, xaoBindsRhsSetqSyms(bnds, nil)) }; return nil }()
		iv0 := func() any { if (muts == nil) { return intVars }; return xaoIntvarsDelMutSyms(muts, intVars) }()
		obnds, bsh, biv, binfo := xaoOptLetstarBindings(
	bnds,
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	iv0,
	hasSetq,
	epset,
	muts,
	depth,
	nil,
	nil,
	true,
	nil,
)
		ok1 := alAt(binfo, 0)
		chg1 := alAt(binfo, 1)
		bcerts := alAt(binfo, 2)
		obody, ok2, chg2, bodyCerts := xaoOptExprListD(
	body,
	laws,
	maxIters,
	nodeCap,
	impureFns,
	bsh,
	biv,
	hasSetq,
	epset,
	depth,
	nil,
	nil,
	true,
	nil,
)
		oelse, ok3, chg3, ecert := func() any {
	if alTruthy(hasElse) {
		oe, _, okc, chgc, epc := xaoOptimizeExprRecD(
	elseE,
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	iv0,
	hasSetq,
	epset,
	depth,
)
		return alValues(oe, okc, chgc, []any{epc})
	} else {
		return alValues(nil, true, nil, nil)
	}
}()
		anyc := alOr(chg1, func() any { return alOr(chg2, func() any { return chg3 }) })
		rbnds := func() any { if alTruthy(isSingle) { return alHead(obnds) }; return obnds }()
		tail := func() any { if alTruthy(hasElse) { return []any{alHead(obody), oelse} }; return obody }()
		out := func() any { if alTruthy(anyc) { return alCons(hd, alCons(rbnds, tail)) }; return expr }()
		certs := xaoAppendFast(xaoBcertsPcerts(bcerts, nil), xaoAppendFast(bodyCerts, ecert))
		return out, nil, alAnd(ok1, func() any { return alAnd(ok2, func() any { return ok3 }) }), anyc, func() any { if alTruthy(anyc) { return []any{alSym("opaque"), certs} }; return nil }()
	}
}

// Optimizes `(if-match pat e then [else])` or `(when-match pat e body ...)` with pattern scoping over then/body only.
func xaoT18OptIfmatch(hd any, expr any, laws any, maxIters int64, nodeCap int64, impureFns any, shadow any, intVars any, hasSetq bool, epset any, depth int64) (any, any, any, any, any) {
	sp := xaoT18ParseIfmatch(expr)
	if (sp == nil) {
		return expr, nil, true, nil, nil
	} else {
		pat := alAt(sp, 0)
		scrut := alAt(sp, 1)
		body := alAt(sp, 2)
		hasElse := alAt(sp, 3)
		elseE := alAt(sp, 4)
		oscrut, _, ok0, chg0, spc := xaoOptimizeExprRecD(
	scrut,
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	depth,
)
		scrutK := xaoScrutineePvarKindCtx(
			scrut,
			xaoExprMayBeNonIntCtxP(scrut, shadow, intVars, epset),
			shadow,
			intVars,
			epset,
		)
		iv0 := xaoDropSetqIv(scrut, hasSetq, intVars)
		opat, ok1, chg1, pcerts := xaoT18OptPatD(pat, laws, maxIters, nodeCap, impureFns, shadow, iv0, hasSetq, epset, depth)
		iv1 := xaoDropSetqIvList(xaoT18CollectPatDflts(pat, nil), hasSetq, iv0)
		pvars := xaoCollectMatchPatVars(pat, nil)
		csh := xaoShadowAddSyms(pvars, shadow)
		civ := xaoMatchClauseIv(pat, scrut, scrutK, shadow, iv1, epset)
		obody, ok2, chg2, bcerts := xaoOptExprListD(
	body,
	laws,
	maxIters,
	nodeCap,
	impureFns,
	csh,
	civ,
	hasSetq,
	epset,
	depth,
	nil,
	nil,
	true,
	nil,
)
		oelse, ok3, chg3, ecert := func() any {
	if alTruthy(hasElse) {
		oe, _, okc, chgc, epc := xaoOptimizeExprRecD(
	elseE,
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	iv0,
	hasSetq,
	epset,
	depth,
)
		return alValues(oe, okc, chgc, []any{epc})
	} else {
		return alValues(nil, true, nil, nil)
	}
}()
		anyc := alOr(
			chg0,
			func() any {
				return alOr(chg1, func() any { return alOr(chg2, func() any { return chg3 }) })
			},
		)
		tail := func() any { if alTruthy(hasElse) { return []any{alHead(obody), oelse} }; return obody }()
		out := func() any { if alTruthy(anyc) { return alCons(hd, alCons(opat, alCons(oscrut, tail))) }; return expr }()
		certs := alCons(spc, xaoAppendFast(pcerts, xaoAppendFast(bcerts, ecert)))
		return out, nil, alAnd(
			ok0,
			func() any {
				return alAnd(ok1, func() any { return alAnd(ok2, func() any { return ok3 }) })
			},
		), anyc, func() any { if alTruthy(anyc) { return []any{alSym("opaque"), certs} }; return nil }()
	}
}

// Verifies that two patterns `p1` and `p2` differ ONLY in one record default expression, justified in enclosing `shadow`/`int-vars`.
func xaoT18VstepPat(p1 any, p2 any, ruleName any, dir any, lawMap any, impureFns any, shadow any, intVars any, tctx any) bool {
	if alEqual(p1, p2) {
		return nil
	} else if (!(pairp(p1) &&
		pairp(p2) &&
		alTruthy(xaoProperListP(p1)) &&
		alTruthy(xaoProperListP(p2)) &&
		alTruthy(xaoNonNilSymP(alHead(p1))) &&
		alEq(alHead(p1), alHead(p2)) &&
		alTruthy(xaoListLenEq(p1, xaoProperListLen(p2))))) {
		return nil
	} else if (alEq(alHead(p1), alSym("quote")) || alEq(alHead(p1), alSym("__xa_vec_lit"))) {
		return nil
	} else if alTruthy(xaoT18TyPatP(p1)) {
		return (alTruthy(xaoListLenEq(p1, 3)) &&
			alEqual(nth(2, p1), nth(2, p2)) &&
			alTruthy(xaoT18VstepPat(
				alHead(alTail(p1)),
				alHead(alTail(p2)),
				ruleName,
				dir,
				lawMap,
				impureFns,
				shadow,
				intVars,
				tctx,
			)))
	} else if alTruthy(xaoT18RecPatP(p1)) {
		d := xaoFindSingleDiffLoop(alTail(p1), alTail(p2), nil)
		return ((!(d == nil)) &&
			alTruthy(xaoT18VstepRecField(
				alHead(alTail(d)),
				alTail(alTail(d)),
				ruleName,
				dir,
				lawMap,
				impureFns,
				shadow,
				intVars,
				tctx,
			)))
	} else {
		d := xaoFindSingleDiffLoop(alTail(p1), alTail(p2), nil)
		return ((!(d == nil)) &&
			alTruthy(xaoT18VstepPat(
				alHead(alTail(d)),
				alTail(alTail(d)),
				ruleName,
				dir,
				lawMap,
				impureFns,
				shadow,
				intVars,
				tctx,
			)))
	}
}

// Verifies a single-field difference in a `(record ...)` pattern: only sub-patterns or the default expression may differ
// (keys, `:opt`, and binders must match verbatim).
// local
func xaoT18VstepRecField(f1 any, f2 any, ruleName any, dir any, lawMap any, impureFns any, shadow any, intVars any, tctx any) bool {
	if (!(pairp(f1) &&
		pairp(f2) &&
		alTruthy(xaoProperListP(f1)) &&
		alTruthy(xaoProperListP(f2)) &&
		alTruthy(xaoListLenEq(f1, xaoProperListLen(f2))) &&
		alEqual(alHead(f1), alHead(f2)))) {
		return nil
	} else {
		n := xaoProperListLen(f1)
		if ((n == 2) && (!alTruthy(xaoT18OptKwP(alHead(alTail(f1)))))) {
			return xaoT18VstepPat(
				alHead(alTail(f1)),
				alHead(alTail(f2)),
				ruleName,
				dir,
				lawMap,
				impureFns,
				shadow,
				intVars,
				tctx,
			)
		} else if ((n == 3) &&
			alTruthy(xaoT18OptKwP(alHead(alTail(f1)))) &&
			alEqual(alHead(alTail(f1)), alHead(alTail(f2)))) {
			return xaoT18VstepPat(nth(2, f1), nth(2, f2), ruleName, dir, lawMap, impureFns, shadow, intVars, tctx)
		} else if ((n == 4) &&
			alTruthy(xaoT18OptKwP(alHead(alTail(f1)))) &&
			alEqual(alHead(alTail(f1)), alHead(alTail(f2))) &&
			alEqual(nth(2, f1), nth(2, f2))) {
			return xaoVerifyOneStepCtxEff(
				nth(3, f1),
				nth(3, f2),
				ruleName,
				dir,
				lawMap,
				impureFns,
				shadow,
				intVars,
				tctx,
			)
		} else {
			return nil
		}
	}
}

// Congruence step verifier for `if-some` and `when-some` (bindings sequentially, then/body under final envs, else under enclosing envs).
func xaoT18VstepSome(hd any, from any, to_2 any, ruleName any, dir any, lawMap any, impureFns any, shadow any, intVars any, tctx any) bool {
	sp1 := xaoT18ParseSome(from, tctx)
	sp2 := xaoT18ParseSome(to_2, tctx)
	if ((sp1 == nil) ||
		(sp2 == nil) ||
		(!(alEq(alAt(sp1, 0), alAt(sp2, 0)))) ||
		(!(alEq(alAt(sp1, 3), alAt(sp2, 3))))) {
		return nil
	} else {
		b1 := alAt(sp1, 1)
		b2 := alAt(sp2, 1)
		bd1 := alAt(sp1, 2)
		bd2 := alAt(sp2, 2)
		hasElse := alAt(sp1, 3)
		el1 := alAt(sp1, 4)
		el2 := alAt(sp2, 4)
		allEs := func() any { if alTruthy(hasElse) { return alCons(el1, bd1) }; return bd1 }()
		muts := xaoCollectSetqVarsList(allEs, xaoBindsRhsSetqSyms(b1, nil))
		iv0 := xaoIntvarsDelMutSyms(muts, intVars)
		if (alEqual(b1, b2) && alEqual(bd1, bd2) && alTruthy(hasElse)) {
			return xaoVerifyOneStepCtxEff(el1, el2, ruleName, dir, lawMap, impureFns, shadow, iv0, tctx)
		} else if (alEqual(b1, b2) && alEqual(el1, el2)) {
			bsh, biv := xaoLetstarFinalEnvsCtx(b1, shadow, iv0, muts, tctx)
			d := xaoFindSingleDiffPrefix(bd1, bd2, biv, nil)
			return ((!(d == nil)) &&
				alTruthy(func() any {
					rec := alTail(d)
					return xaoVerifyOneStepCtxEff(
						alAt(rec, 0),
						alAt(rec, 1),
						ruleName,
						dir,
						lawMap,
						impureFns,
						bsh,
						alAt(rec, 2),
						tctx,
					)
				}()))
		} else if (alEqual(bd1, bd2) && alEqual(el1, el2)) {
			d := xaoFindLetstarBindDiffCtx(b1, b2, shadow, iv0, muts, nil, tctx)
			return ((!(d == nil)) &&
				alTruthy(func() any {
					rec := alTail(d)
					return xaoVerifyOneStepCtxEff(
						alAt(rec, 0),
						alAt(rec, 1),
						ruleName,
						dir,
						lawMap,
						impureFns,
						alAt(rec, 2),
						alAt(rec, 3),
						tctx,
					)
				}()))
		} else {
			return nil
		}
	}
}

// Congruence step verifier for `if-match` and `when-match`.
func xaoT18VstepIfmatch(hd any, from any, to_2 any, ruleName any, dir any, lawMap any, impureFns any, shadow any, intVars any, tctx any) bool {
	sp1 := xaoT18ParseIfmatch(from)
	sp2 := xaoT18ParseIfmatch(to_2)
	if ((sp1 == nil) || (sp2 == nil) || (!(alEq(alAt(sp1, 3), alAt(sp2, 3))))) {
		return nil
	} else {
		p1 := alAt(sp1, 0)
		p2 := alAt(sp2, 0)
		s1 := alAt(sp1, 1)
		s2 := alAt(sp2, 1)
		bd1 := alAt(sp1, 2)
		bd2 := alAt(sp2, 2)
		hasElse := alAt(sp1, 3)
		el1 := alAt(sp1, 4)
		el2 := alAt(sp2, 4)
		iv0 := xaoIntvarsDelMutSyms(xaoCollectSetqVars(s1, nil), intVars)
		if (alEqual(p1, p2) && alEqual(bd1, bd2) && alEqual(el1, el2)) {
			return xaoVerifyOneStepCtxEff(s1, s2, ruleName, dir, lawMap, impureFns, shadow, intVars, tctx)
		} else if (alEqual(s1, s2) && alEqual(bd1, bd2) && alEqual(el1, el2)) {
			return xaoT18VstepPat(p1, p2, ruleName, dir, lawMap, impureFns, shadow, iv0, tctx)
		} else if (alEqual(p1, p2) && alEqual(s1, s2) && alEqual(bd1, bd2) && alTruthy(hasElse)) {
			return xaoVerifyOneStepCtxEff(el1, el2, ruleName, dir, lawMap, impureFns, shadow, iv0, tctx)
		} else if (alEqual(p1, p2) && alEqual(s1, s2) && alEqual(el1, el2)) {
			pvars := xaoCollectMatchPatVars(p1, nil)
			csh := xaoShadowAddSyms(pvars, shadow)
			iv1 := xaoIntvarsDelMutSyms(xaoCollectSetqVarsList(xaoT18CollectPatDflts(p1, nil), nil), iv0)
			scrutK := xaoScrutineePvarKindCtx(
				s1,
				xaoExprMayBeNonIntCtxP(s1, shadow, intVars, tctx),
				shadow,
				intVars,
				tctx,
			)
			civ := xaoMatchClauseIv(p1, s1, scrutK, shadow, iv1, tctx)
			d := xaoFindSingleDiffPrefix(bd1, bd2, civ, nil)
			return ((!(d == nil)) &&
				alTruthy(func() any {
					rec := alTail(d)
					return xaoVerifyOneStepCtxEff(
						alAt(rec, 0),
						alAt(rec, 1),
						ruleName,
						dir,
						lawMap,
						impureFns,
						csh,
						alAt(rec, 2),
						tctx,
					)
				}()))
		} else {
			return nil
		}
	}
}

