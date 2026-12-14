// [Alien pure view (go) | 74 fns, 0 structs | 0 effectful]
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

// Tests whether a normalized type code is the canonical singleton symbol descriptor `"sym:<name>"`, the one
// representation both the mono pass and the generic unifier carry for a quoted symbol literal type.
func xaSymLitP(tp any) any {
	return (stringp(tp) && (alLen(tp) > 4) && alEqual(alSub(tp, 0, 4), "sym:"))
}

// Exact symbol name a singleton descriptor carries (the `(symbol->string s)` bytes of the literal).
func xaSymLitName(tp any) any {
	return alSub(tp, 4, alLen(tp))
}

// Builds the canonical singleton descriptor for the symbol named `nm`.
func xaSymMk(nm any) any {
	return alCat("sym:", nm)
}

// Surface spelling of a singleton symbol type for diagnostics (`"sym:get"` reads back as `'get`).
func xaSymDisp(tp any) any {
	return alCat("'", xaSymLitName(tp))
}

// One-way widening of the feature: every singleton symbol type flows into plain `sym` (so no existing `sym`
// code breaks), and `sym` never flows back into a singleton without a flow-sensitive narrowing.
func xaSymWidenOkP(t1 any, t2 any) any {
	return alAnd(xaSymLitP(t1), func() any { return alEqual(t2, "sym") })
}

// Tests whether a generic-pass target type accepts every plain `sym`: `sym` itself, a nullable `(? T)` whose
// inner type does, or a closed union listing `sym` (`(or sym str)`), so a singleton union widens into each.
func xaSymTargetAcceptsSymP(db any) any {
	if alEqual(db, "sym") {
		return true
	} else if (pairp(db) && alEqual(alHead(db), "?") && pairp(alTail(db))) {
		return xaSymTargetAcceptsSymP(nth(1, db))
	} else if (pairp(db) && alEqual(alHead(db), "or") && pairp(alTail(db)) && pairp(nth(1, db))) {
		return xaSymStrMemberP("sym", nth(1, db))
	} else {
		return nil
	}
}

// One-way widening of a closed singleton symbol union (`(or 'ok 'err)`) to a `sym`-accepting target (`sym`,
// `(? sym)`, `(or sym str)`) inside immutable and covariant containers (`pair`, `tuple`, `list`, `vec`, `pvec`,
// `future`, `map`); a nullable `(? (or 'ok 'err))` widens only into a nullable target, so it never reaches a
// non-nullable `sym`. Strict invariant positions (`pid`, user invariant/contravariant generics) use
// `xa-gtyp-inv-eq-loop` and never widen through this helper.
func xaSymUnionWidenOkP(da any, db any) any {
	if (pairp(da) && alEqual(alHead(da), "?") && pairp(alTail(da))) {
		if (pairp(db) && alEqual(alHead(db), "?") && pairp(alTail(db))) {
			return xaSymUnionWidenOkP(nth(1, da), nth(1, db))
		} else {
			return nil
		}
	} else if (xaSymMembersGen(da) == nil) {
		return nil
	} else {
		return xaSymTargetAcceptsSymP(db)
	}
}

// Container element, key and value types, and every type a fresh unification variable absorbs, infer the
// widened `sym`: a literal's exact symbol type survives only where an annotation asks for it, so
// `(list 'a 'b)` stays a `(list sym)` and `(map 'a 1 'b 2)` a `(map sym i64)` exactly as before Wave-T12.
func xaSymWidenElem(tp any) any {
	if alTruthy(xaSymLitP(tp)) {
		return "sym"
	} else {
		return tp
	}
}

// Node budget of the deep widening walk, bounding the work one container element type can cost; a term past
// the budget is handed back unchanged from that node down, which only ever keeps the shallow widening.
func xaSymWdLim() any {
	return 512
}

// Container constructors whose ARGUMENT positions a literal's inferred element type may widen through: the
// builtin covariant product and collection shapes only. `fn`, `pid`, `or`, a rigid `("tp" ...)` parameter, a
// `("uv" ...)` variable, a length-indexed `("vn" ...)` term and every user nominal stay opaque, because
// widening a contravariant or invariant position would let a value reach a callee that never agreed to take
// it (a `(fn ('get) i64)` element of a list must not become a `(fn (sym) i64)`).
func xaSymWdCtorP(c any) any {
	return xaStrIn(c, "pair", "tuple", "list", "vec", "pvec", "map", "future")
}

// Tests whether a type term is a parameterized builtin container node (`("g"|"m" ctor (args ...) ...)`) the
// widening may descend into. Only the argument list is rewritten; the tag, the constructor name and any
// trailing per-slot literal metadata are copied verbatim, so no name slot can be mistaken for a type.
func xaSymWdContNodeP(tp any) any {
	return alAnd(
		pairp(tp),
		func() any {
			return alAnd(
				(alEqual(alHead(tp), "g") || alEqual(alHead(tp), "m")),
				func() any {
					return alAnd(
						pairp(alTail(tp)),
						func() any {
							return alAnd(
								pairp(alTail(alTail(tp))),
								func() any {
									return alAnd(
										xaProperListP(tp),
										func() any {
											return alAnd(
												stringp(nth(1, tp)),
												func() any {
													return alAnd(xaSymWdCtorP(nth(1, tp)), func() any { return pairp(nth(2, tp)) })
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

// Tests whether a type term is a nullable `("?" T ...)` node, whose inner type is a covariant position.
func xaSymWdOptNodeP(tp any) any {
	return alAnd(
		pairp(tp),
		func() any {
			return alAnd(
				alEqual(alHead(tp), "?"),
				func() any {
					return alAnd(pairp(alTail(tp)), func() any { return xaProperListP(tp) })
				},
			)
		},
	)
}

// Tests whether a type term is a multi-value `("values" (T ...) ...)` node, whose slots are covariant.
func xaSymWdValuesNodeP(tp any) any {
	return alAnd(
		pairp(tp),
		func() any {
			return alAnd(
				alEqual(alHead(tp), "values"),
				func() any {
					return alAnd(
						pairp(alTail(tp)),
						func() any {
							return alAnd(xaProperListP(tp), func() any { return pairp(nth(1, tp)) })
						},
					)
				},
			)
		},
	)
}

// Explicit-stack pre-scan over exactly the nodes the rewriter descends into, so a term that would not change
// is returned as is instead of being rebuilt.
func xaSymWdHasP(stk any, n any) any {
	if (stk == nil) {
		return nil
	} else if (n > xaSymWdLim()) {
		return nil
	} else {
		t0 := alHead(stk)
		rem := alTail(stk)
		if alTruthy(xaSymLitP(t0)) {
			return true
		} else if alTruthy(xaSymWdContNodeP(t0)) {
			return xaSymWdHasP(xaRevPrepend(nth(2, t0), rem), (n + 1))
		} else if alTruthy(xaSymWdOptNodeP(t0)) {
			return xaSymWdHasP(alCons(nth(1, t0), rem), (n + 1))
		} else if alTruthy(xaSymWdValuesNodeP(t0)) {
			return xaSymWdHasP(xaRevPrepend(nth(1, t0), rem), (n + 1))
		} else {
			return xaSymWdHasP(rem, (n + 1))
		}
	}
}

// Grammar-aware explicit-stack rewriter replacing every singleton symbol descriptor in a covariant container
// argument with plain `sym`. Frame kind 0 rebuilds a container's argument list, 1 a `("?" ...)` node and 2 a
// `("values" ...)` node; every other term, including a closed symbol union, is handed back untouched.
func xaSymWdEv(tp any, kstk any, n any) any {
	if (n > xaSymWdLim()) {
		return xaSymWdCont(tp, kstk, n)
	} else if alTruthy(xaSymLitP(tp)) {
		return xaSymWdCont("sym", kstk, (n + 1))
	} else if alTruthy(xaSymWdContNodeP(tp)) {
		as := nth(2, tp)
		return xaSymWdEv(
			alHead(as),
			alCons([]any{0, alHead(tp), nth(1, tp), nil, alTail(as), alTail(alTail(alTail(tp)))}, kstk),
			(n + 1),
		)
	} else if alTruthy(xaSymWdOptNodeP(tp)) {
		return xaSymWdEv(nth(1, tp), alCons([]any{1, alTail(alTail(tp))}, kstk), (n + 1))
	} else if alTruthy(xaSymWdValuesNodeP(tp)) {
		ts := nth(1, tp)
		return xaSymWdEv(alHead(ts), alCons([]any{2, nil, alTail(ts), alTail(alTail(tp))}, kstk), (n + 1))
	} else {
		return xaSymWdCont(tp, kstk, (n + 1))
	}
}

// Continuation step of the deep widening rewriter, filling one slot of the node on top of the frame stack and
// rebuilding that node once its last slot is done.
func xaSymWdCont(val any, kstk any, n any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			ndone := alCons(val, nth(3, fr))
			todo := nth(4, fr)
			if pairp(todo) {
				return xaSymWdEv(
					alHead(todo),
					alCons([]any{0, nth(1, fr), nth(2, fr), ndone, alTail(todo), nth(5, fr)}, rem),
					n,
				)
			} else {
				return xaSymWdCont(alCons(nth(1, fr), alCons(nth(2, fr), alCons(reverse(ndone), nth(5, fr)))), rem, n)
			}
		} else if alEqual(kind, 1) {
			return xaSymWdCont(alCons("?", alCons(val, nth(1, fr))), rem, n)
		} else {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if pairp(todo) {
				return xaSymWdEv(alHead(todo), alCons([]any{2, ndone, alTail(todo), nth(3, fr)}, rem), n)
			} else {
				return xaSymWdCont(alCons("values", alCons(reverse(ndone), nth(3, fr))), rem, n)
			}
		}
	}
}

// Deep form of `xa-sym-widen-elem` for container element, key and value types: a literal pair, tuple or
// nested covariant container of quoted symbols infers the same widened `sym` slots it did before Wave-T12, so
// `(list (cons 'x 'fix) (cons 'y 'total))` stays one `(list (pair sym sym))` instead of splitting into a
// heterogeneous list. A closed symbol union is an annotation's type, never a literal's, so it is left exact,
// and so is every contravariant, invariant or opaque position (`xa-sym-wd-ctor-p`).
func xaSymWidenDeep(tp any) any {
	if alTruthy(xaSymLitP(tp)) {
		return "sym"
	} else if (pairp(tp) == nil) {
		return tp
	} else if (xaSymWdHasP([]any{tp}, 0) == nil) {
		return tp
	} else {
		return xaSymWdEv(tp, nil, 0)
	}
}

// Coarse mono-pass symbol compatibility: plain `sym` and a singleton interoperate in BOTH directions, because
// the legacy pass has no flow-sensitive narrowing; `xa-gtyp-check-mod-lim` applies the one-way rule precisely.
func xaSymMonoCompatP(t1 any, t2 any) any {
	return alOr(
		alAnd(xaSymLitP(t1), func() any { return alEqual(t2, "sym") }),
		func() any {
			return alAnd(alEqual(t1, "sym"), func() any { return xaSymLitP(t2) })
		},
	)
}

// Runtime kind a singleton descriptor behaves as, so predicate narrowing and union partitioning keep
// treating `'get` as a `sym` (`nil` for every other type code).
func xaSymKind(m any) any {
	if alTruthy(xaSymLitP(m)) {
		return "sym"
	} else {
		return nil
	}
}

// Tests whether a string already occurs in a plain list of strings.
func xaSymStrMemberP(s any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), s) {
		return true
	} else {
		return xaSymStrMemberP(s, alTail(xs))
	}
}

// Tests whether every member of a union member list is a singleton symbol type, which is what makes the
// union closed enough for exhaustive `case` checking.
func xaSymAllLitP(ms any) any {
	if (ms == nil) {
		return nil
	} else if (xaSymLitP(alHead(ms)) == nil) {
		return nil
	} else if (alTail(ms) == nil) {
		return true
	} else {
		return xaSymAllLitP(alTail(ms))
	}
}

// Tests whether a union member list holds the singleton named `nm`.
func xaSymNameMemberP(nm any, ms any) any {
	if (ms == nil) {
		return nil
	} else if (alTruthy(xaSymLitP(alHead(ms))) && alEqual(xaSymLitName(alHead(ms)), nm)) {
		return true
	} else {
		return xaSymNameMemberP(nm, alTail(ms))
	}
}

// Member list with the singleton named `nm` removed, used by false-branch `(eq x 'nm)` narrowing.
func xaSymDropName(ms any, nm any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else if (alTruthy(xaSymLitP(alHead(ms))) && alEqual(xaSymLitName(alHead(ms)), nm)) {
		return xaSymDropName(alTail(ms), nm, acc)
	} else {
		return xaSymDropName(alTail(ms), nm, alCons(alHead(ms), acc))
	}
}

// Closed singleton symbol members of a GENERIC-pass type (`"sym:x"` or `("or" (...))`), else `nil`.
func xaSymMembersGen(tp any) any {
	if alTruthy(xaSymLitP(tp)) {
		return []any{tp}
	} else if (pairp(tp) && alEqual(alHead(tp), "or") && alTruthy(xaSymAllLitP(nth(1, tp)))) {
		return nth(1, tp)
	} else {
		return nil
	}
}

// Closed singleton symbol members of a MONO-pass type (`"sym:x"`, `(or m ...)`, or narrowed `(or-inf m ...)`), else `nil`.
func xaSymMembersMono(tp any) any {
	if alTruthy(xaSymLitP(tp)) {
		return []any{tp}
	} else if (pairp(tp) &&
		(alEq(alHead(tp), alSym("or")) || alEq(alHead(tp), alSym("or-inf"))) &&
		alTruthy(xaSymAllLitP(alTail(tp)))) {
		return alTail(tp)
	} else {
		return nil
	}
}

// Tests whether a generic closed-union descriptor carries the `'inf` provenance marker added by branch joins
// and flow-sensitive narrowing, distinguishing inferred unions from declared annotations.
func xaSymOrInfP(tp any) any {
	return (pairp(tp) && alEqual(alHead(tp), "or") && (!(xaNthSafe(2, tp) == nil)))
}

// Maximum number of members a joined closed symbol union keeps before widening to plain `sym`, bounding the
// descriptors a long chain of symbol-returning branches can build.
func xaSymJoinLim() any {
	return 24
}

// Folds one member list into a reversed deduplicated accumulator.
func xaSymUnionAdd(ms any, acc any) any {
	if (ms == nil) {
		return acc
	} else if alTruthy(xaSymStrMemberP(alHead(ms), acc)) {
		return xaSymUnionAdd(alTail(ms), acc)
	} else {
		return xaSymUnionAdd(alTail(ms), alCons(alHead(ms), acc))
	}
}

// Deduplicated union of two singleton member lists in first-seen order.
func xaSymUnion2(a any, b any) any {
	return reverse(xaSymUnionAdd(b, xaSymUnionAdd(a, nil)))
}

// Tests whether a generic-pass type is plain `sym` or a closed singleton symbol type or union, the family a
// symbol branch join stays inside.
func xaSymSymishP(tp any) any {
	return (alEqual(tp, "sym") || (!(xaSymMembersGen(tp) == nil)))
}

// Branch join of two generic-pass singleton symbol types or closed symbol unions: `(if c 'get 'post)` joins
// to `("or" ("sym:get" "sym:post") 'inf)`, mixing with non-singleton `sym` (or overflowing the union budget)
// widens cleanly to `sym`, and joining two identical DECLARED closed unions preserves declared provenance.
func xaSymJoinGen(d1 any, d2 any) any {
	if (alEqual(d1, "sym") && alTruthy(xaSymSymishP(d2))) {
		return "sym"
	} else if (alEqual(d2, "sym") && alTruthy(xaSymSymishP(d1))) {
		return "sym"
	} else if (alTruthy(xaGtypOrP(d1)) &&
		alTruthy(xaGtypOrP(d2)) &&
		(xaSymOrInfP(d1) == nil) &&
		(xaSymOrInfP(d2) == nil) &&
		alTruthy(xaSymAllLitP(nth(1, d1))) &&
		alTruthy(xaSymAllLitP(nth(1, d2))) &&
		alTruthy(xaGtypOrSetEqP(nth(1, d1), nth(1, d2)))) {
		return d1
	} else {
		a := xaSymMembersGen(d1)
		b := xaSymMembersGen(d2)
		if ((a == nil) || (b == nil)) {
			return nil
		} else {
			ms := xaSymUnion2(a, b)
			if (xaListLen(ms) > xaSymJoinLim()) {
				return "sym"
			} else if (alTail(ms) == nil) {
				return alHead(ms)
			} else {
				return []any{"or", ms, alSym("inf")}
			}
		}
	}
}

// Branch-join result for the generic join's union arm: the exact closed symbol union when both sides are
// symbol types, else the ordinary `(or d1 d2)` descriptor (preserving `subst` for budget diagnostics).
func xaSymJoinOr(d1 any, d2 any, subst any) any {
	sj := xaSymJoinGen(d1, d2)
	if (sj == nil) {
		return xaGtypMkOrIn([]any{d1, d2}, subst)
	} else {
		return sj
	}
}

// Recognizes `(quote <x>)` written in a type position; the reader parses `'ok` into exactly this shape.
func xaSymTypeQuoteP(typ any) any {
	return (pairp(typ) &&
		symbolp(alHead(typ)) &&
		alEqual(stringDowncase(alStr(alHead(typ))), "quote") &&
		pairp(alTail(typ)) &&
		(alTail(alTail(typ)) == nil))
}

// Exact symbol name of a quoted type literal, rejecting every non-symbol quote (`'123`, `'"s"`, `'(a b)`,
// `'nil`, `'t`) and the EMPTY pipe-quoted symbol `'||` with a `Type error`, because only a non-empty symbol
// names a singleton symbol type (`alien-verify` and `alien-lean` reject `'||` the same way).
func xaSymTypeQuoteName(typ any) any {
	qv := nth(1, typ)
	if (qv == nil) {
		panic("Type error: invalid quoted type 'nil, expected a symbol literal")
	} else if alEq(qv, true) {
		panic("Type error: invalid quoted type 't, expected a symbol literal")
	} else if (symbolp(qv) && (alLen(alStr(qv)) > 0)) {
		return alStr(qv)
	} else {
		panic(alCat("Type error: invalid quoted type '", alCat(formatSexp(qv), ", expected a symbol literal")))
	}
}

// Normalizes a quoted symbol type annotation to its canonical `"sym:<name>"` runtime descriptor.
func xaSymTypeQuoteNorm(typ any) any {
	return xaSymMk(xaSymTypeQuoteName(typ))
}

// Singleton symbol names of a union's member list, in source order; every other member is skipped, so a
// repeat is caught whether or not the union is closed, exactly as `alien-lean` catches it.
func xaSymUnionLitNames(ms any, acc any) any {
	if (pairp(ms) == nil) {
		return reverse(acc)
	} else {
		return xaSymUnionLitNames(
			alTail(ms),
			func() any { if alTruthy(xaSymTypeQuoteP(alHead(ms))) { return alCons(xaSymTypeQuoteName(alHead(ms)), acc) }; return acc }(),
		)
	}
}

// First name of `names` that already appeared, or nil when they are pairwise distinct.
func xaSymFirstDup(names any, seen any) any {
	if (names == nil) {
		return nil
	} else if (!(xaSbHasP(alHead(names), seen) == nil)) {
		return alHead(names)
	} else {
		return xaSymFirstDup(alTail(names), xaAvlPut(alHead(names), true, seen))
	}
}

// Rejects a union that repeats a singleton symbol member. The reader folds symbol case, so `'ok` and `'OK`
// are one and the same member and `(or 'ok 'OK)` is the same mistake as `(or 'ok 'ok)`: the second arm is
// unreachable, and `case` exhaustiveness over the union would otherwise count one member twice. The
// wording matches `alien-verify` and `alien-lean`, so all three tools reject the same source.
func xaSymChkUnionDups(ms any) any {
	dup := xaSymFirstDup(xaSymUnionLitNames(ms, nil), nil)
	if (dup == nil) {
		return true
	} else {
		panic(alCat("Type error: duplicate member '", alCat(dup, alCat(" in singleton symbol union ", formatSexp(alCons(alSym("or"), ms))))))
	}
}

// Runtime guard predicate of a singleton descriptor: the value must be a symbol AND `eq` to that exact
// symbol, so a wrong symbol and every non-symbol both trap with `Runtime type error`.
func xaSymGuardAst(vsym any, nm any) any {
	return []any{
		alSym("and"),
		[]any{alSym("__xa_b_symbolp"), vsym},
		[]any{alSym("__xa_b_eq"), vsym, []any{alSym("quote"), alSym(nm)}},
	}
}

// Guard predicate for a normalized type code when (and only when) it is a singleton symbol descriptor.
func xaSymGuardFor(vsym any, pt any) any {
	if alTruthy(xaSymLitP(pt)) {
		return xaSymGuardAst(vsym, xaSymLitName(pt))
	} else {
		return nil
	}
}

// Symbol name of a `(quote <sym>)` VALUE expression, or `nil` for every other expression, so an equality
// test against a quoted symbol literal can narrow the other operand.
func xaSymQuoteExprName(e any) any {
	if (xaSymTypeQuoteP(e) == nil) {
		return nil
	} else {
		qv := nth(1, e)
		if (symbolp(qv) && (!(qv == nil)) && (!(alEq(qv, true)))) {
			return alStr(qv)
		} else {
			return nil
		}
	}
}

// Positive `(eq x 'name)` narrowing of a plain `sym` (or still-unknown) local to the singleton it must hold,
// matching the mono pass (`xa-typ-pred-refine-one`), which narrows an `any` local the same way.
func xaSymNarrowWide(cur any, nm any, truth any) any {
	if (alTruthy(truth) && ((cur == nil) || alEqual(cur, "sym") || alEqual(cur, "__err__"))) {
		return alCons(true, xaSymMk(nm))
	} else {
		return nil
	}
}

// Narrowing of a non-nullable type through `(eq x 'nm)`: the true branch keeps the single member and the
// false branch drops it (`"__err__"` when nothing survives, which marks the branch unreachable). A multi-member
// narrowed remainder carries the `'inf` provenance marker so a catch-all `case` in that branch stays open.
func xaSymNarrowIn(cur any, nm any, truth any) any {
	ms := xaSymMembersGen(cur)
	if (ms == nil) {
		return xaSymNarrowWide(cur, nm, truth)
	} else if alTruthy(truth) {
		if alTruthy(xaSymNameMemberP(nm, ms)) {
			return alCons(true, xaSymMk(nm))
		} else {
			return alCons(true, "__err__")
		}
	} else {
		rest := xaSymDropName(ms, nm, nil)
		if alEqual(xaListLen(rest), xaListLen(ms)) {
			return nil
		} else if (rest == nil) {
			return alCons(true, "__err__")
		} else if (alTail(rest) == nil) {
			return alCons(true, alHead(rest))
		} else {
			return alCons(true, []any{"or", rest, alSym("inf")})
		}
	}
}

// Flow-sensitive narrowing of a local's generic type through a symbol equality test, carrying a nullable
// `(? T)` wrapper into the false branch (the test says nothing about `nil` there).
func xaSymNarrowEq(cur any, nm any, truth any) any {
	isopt := (pairp(cur) && alEqual(alHead(cur), "?"))
	inner := func() any { if alTruthy(isopt) { return nth(1, cur) }; return cur }()
	r := xaSymNarrowIn(inner, nm, truth)
	if (r == nil) {
		return nil
	} else if (alTruthy(isopt) && (truth == nil)) {
		return alCons(true, xaGtypMkOpt(alTail(r)))
	} else {
		return r
	}
}

// Splits an unshadowed 2-argument `eq`/`equal` test into `(local-name . symbol-name)` when exactly one side
// is a quoted symbol literal and the other an unmutated local variable, else `nil`.
func xaSymEqTestPair(args any, mset any) any {
	a := alHead(args)
	b := nth(1, args)
	an := xaSymQuoteExprName(a)
	bn := xaSymQuoteExprName(b)
	v := func() any {
		if ((an == nil) && (!(bn == nil))) {
			return a
		} else if ((bn == nil) && (!(an == nil))) {
			return b
		} else {
			return nil
		}
	}()
	nm := func() any { if (an == nil) { return bn }; return an }()
	if ((nm == nil) || (v == nil) || (symbolp(v) == nil) || (!(xaSbHasP(alStr(v), mset) == nil))) {
		return nil
	} else {
		return alCons(alStr(v), nm)
	}
}

// Mono-pass fact an unshadowed 2-argument `eq`/`equal` test against a quoted symbol literal proves about an
// unmutated local: `(local . "sym:<name>")` on its TRUE branch and `(local . (sym-not . <name>))` on its FALSE
// branch, or `nil` when the test proves nothing.
func xaSymMonoEqFact(hn any, args any, env any, funs any, mset any, truth any) any {
	if (xaStrIn(xaBiName(hn), "eq", "equal") == nil) {
		return nil
	} else if ((xaBiAliasP(hn) == nil) && (alTruthy(xaSbHasP(hn, env)) || alTruthy(xaSbHasP(hn, funs)))) {
		return nil
	} else if ((pairp(args) && pairp(alTail(args)) && (alTail(alTail(args)) == nil)) == nil) {
		return nil
	} else {
		pr := xaSymEqTestPair(args, mset)
		if ((pr == nil) || (xaSbHasP(alHead(pr), env) == nil)) {
			return nil
		} else {
			return alCons(alHead(pr), func() any { if alTruthy(truth) { return xaSymMk(alTail(pr)) }; return alCons(alSym("sym-not"), alTail(pr)) }())
		}
	}
}

// Narrowing of a mono-pass local descriptor through a positive singleton equality (`"sym:<name>"`) or negative
// subtraction (`(sym-not . <name>)`), preserving an outer `(opt ...)` wrapper on the false branch.
func xaSymMonoRefine(tp any, tgt any) any {
	isopt := (pairp(tp) && alEq(alHead(tp), alSym("opt")))
	isoptS := alAnd(stringp(tp), func() any { return xaTypIsOptP(tp) })
	inner := func() any {
		if alTruthy(isopt) {
			return alTail(tp)
		} else if alTruthy(isoptS) {
			return xaTypOptInner(tp)
		} else {
			return tp
		}
	}()
	ms := xaSymMembersMono(inner)
	if (pairp(tgt) && alEq(alHead(tgt), alSym("sym-not"))) {
		if (ms == nil) {
			return tp
		} else {
			rest := xaSymDropName(ms, alTail(tgt), nil)
			if alEqual(xaListLen(rest), xaListLen(ms)) {
				return tp
			} else if (rest == nil) {
				if (alTruthy(isopt) || alTruthy(isoptS)) {
					return "nil"
				} else {
					return alSym("dead")
				}
			} else if (alTail(rest) == nil) {
				if (alTruthy(isopt) || alTruthy(isoptS)) {
					return alCat("opt:", alHead(rest))
				} else {
					return alHead(rest)
				}
			} else {
				u := alCons(alSym("or-inf"), rest)
				if (alTruthy(isopt) || alTruthy(isoptS)) {
					return alCons(alSym("opt"), u)
				} else {
					return u
				}
			}
		}
	} else {
		nm := xaSymLitName(tgt)
		if (!(ms == nil)) {
			if alTruthy(xaSymNameMemberP(nm, ms)) {
				return tgt
			} else {
				return alSym("dead")
			}
		} else if ((inner == nil) || alEqual(inner, 0) || alEqual(inner, "sym") || alEqual(inner, "__err__")) {
			return tgt
		} else {
			return tp
		}
	}
}

// Refines the flow environment of one branch of an `(eq x 'name)` / `(equal x 'name)` test, leaving it
// untouched when the test names no unmutated local or the local's type learns nothing.
func xaSymNarrowEqEnv(args any, env any, state any, dyn any, truth any) any {
	pr := xaSymEqTestPair(args, alVecRef(state, 4))
	if (pr == nil) {
		return env
	} else {
		hit := xaAvlGet(alHead(pr), alHead(env))
		if (hit == nil) {
			return env
		} else {
			r := xaSymNarrowEq(xaGtypDeref(alTail(hit), alHead(dyn)), alTail(pr), truth)
			if (r == nil) {
				return env
			} else {
				return xaGtypEnvPut(alHead(pr), alTail(r), env)
			}
		}
	}
}

// Surface spelling of a closed singleton symbol scrutinee type for the Wave-T12 `case` diagnostics.
func xaSymDescDisp(ms any) any {
	if (pairp(ms) && (alTail(ms) == nil)) {
		return xaSymDisp(alHead(ms))
	} else {
		return alCat("(or", alCat(xaSymDispJoin(ms, ""), ")"))
	}
}

// Appends space-separated surface spellings of every singleton member onto `acc`.
func xaSymDispJoin(ms any, acc any) any {
	if (ms == nil) {
		return acc
	} else {
		return xaSymDispJoin(alTail(ms), alCat(acc, alCat(" ", xaSymDisp(alHead(ms)))))
	}
}

// Keys a `case` clause head names: a bare atom head is one key, a list head is its key list.
func xaSymCaseKeys(hd any) any {
	if pairp(hd) {
		return hd
	} else {
		return []any{hd}
	}
}

// Displays one `case` key for the unreachable-arm diagnostic (`'geet` for a symbol, the raw datum else).
func xaSymKeyDisp(k any) any {
	if symbolp(k) {
		return alCat("'", alStr(k))
	} else {
		return formatSexp(k)
	}
}

// Tests whether a `case` clause is the `else`/`t` catch-all arm.
func xaSymCaseDefP(cl any) any {
	return alAnd(
		pairp(cl),
		func() any {
			return alAnd(pairp(alTail(cl)), func() any { return xaCaseIsDefHeadP(alHead(cl)) })
		},
	)
}

// A `case` key is an UNEVALUATED datum, so a quoted symbol key `'get` compares against the two-element list
// `(quote get)` and can never match a symbol scrutinee; it is rejected with the spelling the author meant.
func xaSymQuotedKeyErr(k any) any {
	qn := xaSymQuoteExprName(k)
	panic(alCat("Type error: quoted case key '", alCat(qn, alCat(" cannot match symbol scrutinee; write bare key (", alCat(qn, ")")))))
}

// Validates one clause's keys against the scrutinee's closed members, raising `quoted case key`,
// `duplicate case arm` and `unreachable case arm` with the exact Wave-T12 wording, and returns the
// extended covered-name list.
func xaSymCaseKeysScan(ks any, ms any, covered any) any {
	if (pairp(ks) == nil) {
		return covered
	} else {
		k := alHead(ks)
		nm := func() any { if (symbolp(k) && (!(k == nil)) && (!(alEq(k, true)))) { return alStr(k) }; return nil }()
		if ((nm == nil) && (!(xaSymQuoteExprName(k) == nil))) {
			return xaSymQuotedKeyErr(k)
		} else if ((nm == nil) || (xaSymNameMemberP(nm, ms) == nil)) {
			panic(alCat("Type error: unreachable case arm ", alCat(xaSymKeyDisp(k), alCat(" not in ", xaSymDescDisp(ms)))))
		} else if alTruthy(xaSymStrMemberP(nm, covered)) {
			panic(alCat("Type error: duplicate case arm '", nm))
		} else {
			return xaSymCaseKeysScan(alTail(ks), ms, alCons(nm, covered))
		}
	}
}

// Collects one clause's keys WITHOUT raising, used by the inference probe that only needs coverage.
func xaSymCaseKeysSafe(ks any, ms any, covered any) any {
	if (pairp(ks) == nil) {
		return covered
	} else {
		k := alHead(ks)
		nm := func() any { if (symbolp(k) && (!(k == nil)) && (!(alEq(k, true)))) { return alStr(k) }; return nil }()
		return xaSymCaseKeysSafe(
			alTail(ks),
			ms,
			func() any { if ((!(nm == nil)) && alTruthy(xaSymNameMemberP(nm, ms))) { return alCons(nm, covered) }; return covered }(),
		)
	}
}

// Open-dispatch key scan of a `case` that HAS a catch-all over an inferred closed type: a key outside the
// type is dead but legal (a macro-generated dispatch table, or a scrutinee narrowed by `(eq x 'get)`), so only
// an always-wrong quoted key (`'get`, and the never-symbol `'nil`, `'t`, `'3`) and a repeated symbol key are
// rejected. Returns the extended seen-name list.
func xaSymCaseKeysOpen(ks any, ms any, covered any) any {
	if (pairp(ks) == nil) {
		return covered
	} else {
		k := alHead(ks)
		nm := func() any { if (symbolp(k) && (!(k == nil)) && (!(alEq(k, true)))) { return alStr(k) }; return nil }()
		if ((nm == nil) && (!(xaSymQuoteExprName(k) == nil))) {
			return xaSymQuotedKeyErr(k)
		} else if ((nm == nil) && alTruthy(xaSymTypeQuoteP(k))) {
			panic(alCat("Type error: unreachable case arm ", alCat(xaSymKeyDisp(k), alCat(" not in ", xaSymDescDisp(ms)))))
		} else if (nm == nil) {
			return xaSymCaseKeysOpen(alTail(ks), ms, covered)
		} else if alTruthy(xaSymStrMemberP(nm, covered)) {
			panic(alCat("Type error: duplicate case arm '", nm))
		} else {
			return xaSymCaseKeysOpen(alTail(ks), ms, alCons(nm, covered))
		}
	}
}

// Scans every clause of a `case` over a closed singleton symbol scrutinee, returning
// `(covered-names . has-catch-all)`. `mode` 0 raises every diagnostic, 1 is the non-raising inference probe
// and 2 the open-dispatch scan (`xa-sym-case-keys-open`, whose seen names are not a coverage set).
func xaSymCaseScan(cls any, ms any, covered any, hasdef any, mode any) any {
	if (cls == nil) {
		return alCons(covered, hasdef)
	} else if (pairp(alHead(cls)) == nil) {
		return alCons(covered, hasdef)
	} else if alTruthy(xaSymCaseDefP(alHead(cls))) {
		return xaSymCaseScan(alTail(cls), ms, covered, true, mode)
	} else if (pairp(alTail(alHead(cls))) == nil) {
		return alCons(covered, hasdef)
	} else {
		ks := xaSymCaseKeys(alHead(alHead(cls)))
		return xaSymCaseScan(
			alTail(cls),
			ms,
			func() any {
				if alEqual(mode, 1) {
					return xaSymCaseKeysSafe(ks, ms, covered)
				} else if alEqual(mode, 2) {
					return xaSymCaseKeysOpen(ks, ms, covered)
				} else {
					return xaSymCaseKeysScan(ks, ms, covered)
				}
			}(),
			hasdef,
			mode,
		)
	}
}

// Tests whether a `case` reaches a `t`/`else` catch-all arm, stopping at the first malformed clause exactly as
// `xa-sym-case-scan` (and `xa-gtyp-case-has-def-p`) do.
func xaSymCaseAnyDefP(cls any) any {
	if (pairp(cls) == nil) {
		return nil
	} else if (pairp(alHead(cls)) == nil) {
		return nil
	} else if alTruthy(xaSymCaseDefP(alHead(cls))) {
		return true
	} else if (pairp(alTail(alHead(cls))) == nil) {
		return nil
	} else {
		return xaSymCaseAnyDefP(alTail(cls))
	}
}

// First member of the scrutinee's closed union no arm covers, or `nil` when every member is matched.
func xaSymCaseMissing(ms any, covered any) any {
	if (ms == nil) {
		return nil
	} else if alTruthy(xaSymStrMemberP(xaSymLitName(alHead(ms)), covered)) {
		return xaSymCaseMissing(alTail(ms), covered)
	} else {
		return alHead(ms)
	}
}

// A literal `(quote ...)` scrutinee keeps the legacy `case` behaviour: its singleton type IS the literal, so
// every other arm would read as unreachable, which is noise rather than a bug in the program.
func xaSymCaseScrutOkP(scrut any) any {
	return (xaSymTypeQuoteP(scrut) == nil)
}

// Full Wave-T12 `case` check: raises `duplicate case arm`, `unreachable case arm` and `non-exhaustive case`,
// and returns `t` when the form leaves no implicit `nil` fallthrough (statically total, or a catch-all). A
// `case` with a catch-all is an open dispatch: unless `strictdef` says the closed type was declared, its keys
// get only the open scan, so an inferred type never turns a legal legacy arm into a compile error.
func xaSymCaseVerify(ms any, cls any, strictdef any) any {
	isopen := alAnd((strictdef == nil), func() any { return xaSymCaseAnyDefP(cls) })
	sc := xaSymCaseScan(cls, ms, nil, nil, func() any { if alTruthy(isopen) { return 2 }; return 0 }())
	miss := func() any { if alTruthy(isopen) { return nil }; return xaSymCaseMissing(ms, alHead(sc)) }()
	if (miss == nil) {
		return true
	} else if (!(alTail(sc) == nil)) {
		return true
	} else {
		panic(alCat("Type error: non-exhaustive case on ", alCat(xaSymDescDisp(ms), alCat(": missing ", xaSymDisp(miss)))))
	}
}

// Non-raising exhaustiveness probe so type INFERENCE keeps the exact join of a statically total `case`
// (returning `t`) without turning a speculative inference round into a compile error.
func xaSymCaseExhP(ms any, cls any) any {
	sc := xaSymCaseScan(cls, ms, nil, nil, 1)
	return ((!(alTail(sc) == nil)) || (xaSymCaseMissing(ms, alHead(sc)) == nil))
}

// Generic-pass entry: verifies a `case` whose scrutinee has a closed singleton symbol type and reports
// whether the form is total; every other scrutinee keeps the caller's `hasdef`. Declared closed unions of
// two or more members (`("or" ms)` without `'inf`) keep the unreachable-arm typo check even under a catch-all,
// while inferred branch joins and narrowed unions (`("or" ms 'inf)`) and lone singletons keep the open scan.
func xaSymCaseChkGen(scrut any, vt any, cls any, hasdef any) any {
	if (xaSymCaseScrutOkP(scrut) == nil) {
		return hasdef
	} else {
		ms := xaSymMembersGen(vt)
		if (ms == nil) {
			return hasdef
		} else {
			return alOr(
				xaSymCaseVerify(ms, cls, (pairp(alTail(ms)) && (xaSymOrInfP(vt) == nil))),
				func() any {
					return hasdef
				},
			)
		}
	}
}

// Generic-pass inference entry: the non-raising exhaustiveness probe behind the exact `case` join.
func xaSymCaseExhGen(scrut any, vt any, cls any, hasdef any) any {
	if ((!(hasdef == nil)) || (xaSymCaseScrutOkP(scrut) == nil)) {
		return hasdef
	} else {
		ms := xaSymMembersGen(vt)
		if (ms == nil) {
			return hasdef
		} else {
			return xaSymCaseExhP(ms, cls)
		}
	}
}

// Expression-position entry of the generic pass. A `case` in value position is reached through
// `xa-gtyp-eval`, which must raise the same missing / unreachable / quoted-key diagnostics the statement
// position raises; only a SPECULATIVE inference round (`isinf`, the return-type fixpoint and the bottom
// probe, which re-run a body and throw the result away) keeps the non-raising probe, so a round that is
// discarded can never fail a build.
func xaSymCaseChkEval(scrut any, vt any, cls any, hasdef any, isinf any) any {
	if (isinf == nil) {
		return xaSymCaseChkGen(scrut, vt, cls, hasdef)
	} else {
		return xaSymCaseExhGen(scrut, vt, cls, hasdef)
	}
}

// Mono-pass entry: raises the Wave-T12 `case` diagnostics (the legacy pass runs first, so it owns the
// message) and reports that a statically total `case` leaves no implicit `nil` fallthrough to check. Declared
// multi-member unions `(or ...)` keep the unreachable-arm check under a catch-all, while false-branch narrowed
// `(or-inf ...)` unions and lone singletons get the open scan.
func xaSymCaseExhMono(scrut any, cls any, env any, state any) any {
	if (xaSymCaseScrutOkP(scrut) == nil) {
		return nil
	} else {
		vt := xaTypInferVal(scrut, env, state)
		ms := xaSymMembersMono(vt)
		isinf := (pairp(vt) && alEq(alHead(vt), alSym("or-inf")))
		if (ms == nil) {
			return nil
		} else {
			return xaSymCaseVerify(ms, cls, (pairp(alTail(ms)) && (isinf == nil)))
		}
	}
}

// Coarse mono-pass compatibility between a length-indexed vector descriptor and another type code: a
// length-indexed vector interoperates with its own unindexed kind (and `vec` with tuples/structs), while
// precise length agreement is enforced by the generic checker.
func xaTypVecnCompatP(t1 any, t2 any) any {
	k1 := xaTypVecnKind(t1)
	k2 := xaTypVecnKind(t2)
	if ((!(k1 == nil)) && (!(k2 == nil))) {
		return alEqual(k1, k2)
	} else if (!(k1 == nil)) {
		return alOr(
			alEqual(t2, k1),
			func() any {
				return alAnd(
					alEqual(k1, "vec"),
					func() any {
						return alOr(xaTypIsTupP(t2), func() any { return xaTypIsStructP(t2) })
					},
				)
			},
		)
	} else {
		return alOr(
			alEqual(t1, k2),
			func() any {
				return alAnd(
					alEqual(k2, "vec"),
					func() any {
						return alOr(xaTypIsTupP(t1), func() any { return xaTypIsStructP(t1) })
					},
				)
			},
		)
	}
}

// Tests whether `nil` inhabits some member of a mono union descriptor (`nil`, `bool`, `list`, or a
// nullable `opt:` member), so `nil` may flow into `(or (list i64) str)` and `(or bool i64)`.
func xaTypNilOkSomeP(ms any) any {
	if (ms == nil) {
		return nil
	} else if (alEqual(alHead(ms), "nil") ||
		alEqual(alHead(ms), "bool") ||
		alEqual(alHead(ms), "list") ||
		alTruthy(xaTypIsOptP(alHead(ms))) ||
		(pairp(alHead(ms)) && alEq(alHead(alHead(ms)), alSym("opt")))) {
		return true
	} else {
		return xaTypNilOkSomeP(alTail(ms))
	}
}

// Tests whether actual type `ta` is mono-compatible with some member of an expected union descriptor,
// keeping the widening direction (`i64` flows into `(or int str)`, `int` does not flow into `(or i64 str)`).
func xaTypCompatIntoSomeP(ms any, ta any) any {
	if (ms == nil) {
		return nil
	} else if alTruthy(xaTypCompatP(ta, alHead(ms))) {
		return true
	} else {
		return xaTypCompatIntoSomeP(alTail(ms), ta)
	}
}

// Tests whether any member of a union descriptor is mono-compatible with `tk`.
func xaTypCompatSomeP(ms any, tk any) any {
	if (ms == nil) {
		return nil
	} else if alTruthy(xaTypCompatP(alHead(ms), tk)) {
		return true
	} else {
		return xaTypCompatSomeP(alTail(ms), tk)
	}
}

// Exact-integer and numeric widening lattice shared by unification, container element positions and branch
// joins: `i64 <: int <: num` and `f64 <: num` hold one way only, while signed 62..64-bit integer literals
// (`"i64b"`) widen to `i64`, `int`, and `num` without matching non-numeric types or nominal newtypes.
func xaGtypNumWidenOkP(t1 any, t2 any) any {
	if alEqual(t2, "num") {
		return xaStrIn(t1, "i64", "i64b", "int", "f64", "num")
	} else if alEqual(t2, "int") {
		return xaStrIn(t1, "i64", "i64b", "int")
	} else if alEqual(t2, "i64") {
		return alEqual(t1, "i64b")
	} else {
		return nil
	}
}

// Tests whether a normalized base name is one of the numeric scalars (including signed 64-bit literals `"i64b"`).
func xaGtypNumBaseP(s any) any {
	return xaStrIn(s, "i64", "i64b", "int", "f64", "num")
}

// Least upper bound of two numeric scalar bases, or `nil` when the pair has no exact-integer/num join (keeping
// the legacy `i64` vs `f64` join, while joining `"i64"` and `"i64b"` to `"i64"`).
func xaGtypNumJoinBase(s1 any, s2 any) any {
	if (alAnd(xaGtypNumBaseP(s1), func() any { return xaGtypNumBaseP(s2) }) == nil) {
		return nil
	} else if (alTruthy(xaStrIn(s1, "i64", "i64b")) && alTruthy(xaStrIn(s2, "i64", "i64b"))) {
		return "i64"
	} else if ((xaStrIn(s1, "int", "num") == nil) && (xaStrIn(s2, "int", "num") == nil)) {
		return nil
	} else if (alTruthy(xaStrIn(s1, "i64", "i64b", "int")) && alTruthy(xaStrIn(s2, "i64", "i64b", "int"))) {
		return "int"
	} else {
		return "num"
	}
}

