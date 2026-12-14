// [Alien pure view (go) | 246 fns, 0 structs | 0 effectful]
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
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// Lowercased print name of a symbol, the spelling every declaration table in the compiler is keyed by.
func xaRefLow(x any) any {
	return stringDowncase(alStr(x))
}

// `xa-ref-low` for a candidate binder of any shape: a non-symbol can never match a declaration name.
func xaRefLow2(x any) any {
	if symbolp(x) {
		return xaRefLow(x)
	} else {
		return ""
	}
}

// True when `s` starts with `pfx`, used for the generated `<struct>-with-<field>` updater exemption.
func xaRefPrefixP(s any, pfx any) any {
	return alAnd((alLen(s) >= alLen(pfx)), func() any { return stringEqAt(s, 0, pfx) })
}

// True when `x` can bind a refinement predicate: a plain non-reserved symbol, never a keyword, number,
// effect token, qualified name or list.
func xaRefBinderSymP(x any) any {
	return alAnd(
		symbolp(x),
		func() any {
			return alAnd(
				(!(x == nil)),
				func() any {
					return alAnd(
						(!(alEq(x, true))),
						func() any {
							return func() any {
								s := xaRefLow(x)
								return ((alLen(s) > 0) &&
									(!(alEqual(alAt(s, 0), 33))) &&
									(!(alEqual(s, "_"))) &&
									(!(alEqual(s, "nil"))) &&
									(stringFind(s, "/", 0) < 0))
							}()
						},
					)
				},
			)
		},
	)
}

// Binds a refinement predicate's binder to the value it constrains with a `let` instead of renaming the binder
// inside the predicate. That is capture-avoiding in both directions: a binding inside the predicate that
// shadows the binder keeps its own meaning, and a predicate that mentions the target name reads the target it
// always meant, so no rename can turn a predicate into a tautology.
func xaRefBindPred(pred any, bsym any, to any) any {
	if (pred == nil) {
		return nil
	} else {
		return []any{alSym("let"), []any{[]any{bsym, to}}, pred}
	}
}

// Conjoins an alias predicate with an inline one, dropping either side when it is absent.
func xaRefConj(a any, b any) any {
	if (a == nil) {
		return b
	} else if (b == nil) {
		return a
	} else {
		return []any{alSym("and"), a, b}
	}
}

// True when `hd` heads a type expression rather than a predicate call, so `(map k (vec k))` is never read as a
// refinement of `map` and `(> p 0)` always is.
func xaRefTypeHeadP(hd any, tnames any) any {
	return alAnd(
		symbolp(hd),
		func() any {
			return func() any {
				s := xaRefLow(hd)
				return alOr(
					xaBuiltinTypeNameP(s),
					func() any {
						return alOr(xaNumericTypeNameP(s), func() any { return (!(xaSbHasP(s, tnames) == nil)) })
					},
				)
			}()
		},
	)
}

// True when every element of `ps` is a call-shaped predicate form, the locked refinement grammar for the
// predicates of a refinement spec (several predicates mean their conjunction).
func xaRefPredsShapeP(ps any) any {
	if (ps == nil) {
		return true
	} else if (pairp(ps) == nil) {
		return nil
	} else if (pairp(alHead(ps)) && alTruthy(xaAsmProperListP(alHead(ps))) && symbolp(alHead(alHead(ps)))) {
		return xaRefPredsShapeP(alTail(ps))
	} else {
		return nil
	}
}

// Names a type head that takes type arguments or structure, so it can never be the base of a refinement spec;
// `(map k (vec k))` and `(fn (a) bool)` stay type applications; Wave-T18 borrow heads (`&vec`, `&strbuf` ...) too.
func xaRefParamHeadP(s any) any {
	return alOr(
		xaBorHeadP(s),
		func() any {
			return xaStrIn(
				s,
				"fn",
				"function",
				"values",
				"struct",
				"data",
				"type",
				"module",
				"import",
				"?",
				"tuple",
				"or",
				"opt",
				"map",
				"vec",
				"vector",
				"pvec",
				"list",
				"pair",
				"future",
				"pid",
				"t",
				"nil",
				"_",
				"any",
				"record",
				"!record",
			)
		},
	)
}

// True when `hd` can be the base of a refinement spec: a symbol naming an atomic type, a 0-arity declared type
// or another refinement alias, per the locked Wave-T12 refinement grammar (never a compound type expression).
func xaRefBaseOkP(hd any, tnames any) any {
	return alAnd(
		symbolp(hd),
		func() any {
			return alAnd(
				(!(hd == nil)),
				func() any {
					return func() any {
						s := xaRefLow(hd)
						return alAnd(
							(alLen(s) > 0),
							func() any {
								return alAnd(
									(!(alEqual(alAt(s, 0), 33))),
									func() any {
										return alAnd(
											(xaRefParamHeadP(s) == nil),
											func() any {
												return func() any {
													ar := xaSbGetVal(s, tnames)
													return ((ar == nil) || alEqual(ar, 0))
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
		},
	)
}

// True when the base of a refinement spec provably takes no type arguments: an atomic builtin or numeric
// type, or a type this unit declares with arity 0. Such a base can never head a type application, so a
// binder that merely shares a declared type's name (`(type Port (i64 p ...))`, whose own folded name is the
// binder, or a binder named after a sibling struct) is still a binder, not a type argument.
func xaRefBaseAtomicP(hd any, tnames any) any {
	return alAnd(
		symbolp(hd),
		func() any {
			return func() any {
				s := xaRefLow(hd)
				return alOr(
					xaBuiltinTypeNameP(s),
					func() any {
						return alOr(xaNumericTypeNameP(s), func() any { return alEqual(xaSbGetVal(s, tnames), 0) })
					},
				)
			}()
		},
	)
}

// Classifies a type expression: 2 for a well-formed refinement spec `(Base binder pred ...)`, 1 for an attempt
// whose binder is unusable (rejected by the caller), 0 for a plain or parameterized type. A generic type parameter
// of the scope (`tpset`) is no refinement base, exactly as in alien-eval: it names neither an atomic type nor an alias.
func xaRefSpecKind(texpr any, tnames any, tpset any) any {
	if ((pairp(texpr) == nil) || (xaAsmProperListP(texpr) == nil) || (xaListLen(texpr) < 3)) {
		return 0
	} else {
		b := nth(1, texpr)
		ps := alTail(alTail(texpr))
		atomic := xaRefBaseAtomicP(alHead(texpr), tnames)
		if (xaRefBaseOkP(alHead(texpr), tnames) == nil) {
			return 0
		} else if (!(xaSbHasP(xaRefLow2(alHead(texpr)), tpset) == nil)) {
			return 0
		} else if (xaRefPredsShapeP(ps) == nil) {
			return 0
		} else if (!(xaSbHasP(xaRefLow2(b), tpset) == nil)) {
			return 0
		} else if ((atomic == nil) && (!(xaSbHasP(xaRefLow2(b), tnames) == nil))) {
			return 0
		} else if ((atomic == nil) && symbolp(b) && alTruthy(xaRefTypeHeadP(b, tnames))) {
			return 0
		} else if (xaRefBinderSymP(b) == nil) {
			return 1
		} else {
			return 2
		}
	}
}

// Rejects a refinement spec whose binder is not a plain variable symbol, keeping a malformed alias or field
// from silently compiling as an unconstrained type.
func xaRefChkSpec(kind any, texpr any, ctx any) any {
	if alEqual(kind, 1) {
		panic(alCat("Type error: refinement binder must be a variable symbol in ", alCat(ctx, alCat(": ", formatSexp(texpr)))))
	} else {
		return true
	}
}

// Collects every declared struct, ADT and type-alias name of the unit with its arity, the vocabulary that keeps
// a refinement spec apart from a parameterized type application.
func xaRefCollectTnames(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			pairp(alTail(f)) &&
			alTruthy(xaStrIn(xaRefLow(alHead(f)), "type", "struct", "defstruct", "data"))) {
			h := xaParseTypeHdr(nth(1, f), "Type error")
			return xaRefCollectTnames(alTail(forms), xaAvlPut(nth(0, h), nth(1, h), acc))
		} else {
			return xaRefCollectTnames(alTail(forms), acc)
		}
	}
}

// Type parameters of a `(type (Name a) ...)` header as a lookup set, so a generic alias body never reads its own
// parameter as a refinement binder.
func xaRefHdrTpset(hdr any) any {
	return xaStrListToAvl(nth(2, xaParseTypeHdr(hdr, "Type error")), nil)
}

// Node budget of the free-variable scan of an alias predicate; a predicate past the budget is accepted, so
// the check never turns a pathological but legal predicate into a compile error.
func xaRefFvLim() any {
	return 2048
}

// Binding and clause special forms the free-variable scan models exactly: their binders extend the scope and only
// their expression positions are scanned (a `case` key and a `match` pattern are data, never references).
func xaRefFvBinderHeadP(s any) any {
	return xaStrIn(
		s,
		"let",
		"let*",
		"lambda",
		"par-let",
		"bind",
		"mv-let",
		"if-some",
		"when-some",
		"if-match",
		"when-match",
		"case",
		"match",
		"recv-match",
		"cond",
	)
}

// Heads whose sub-expression the free-variable scan skips: `quote` and a vector literal, whose data are not
// expressions at all (a `quasiquote` template is data too, but its holes are code: `xa-ref-qq-code`). Every other form,
// a binding form the scan does not model included, has all of its arguments scanned as expressions, so an unmodelled
// binder fails closed as a free name instead of hiding a real free variable (a skipped `case` or `match` arm let
// `(case p ((0) t) (t (= p y)))` read the use site's `y`).
func xaRefFvOpaqueHeadP(s any) any {
	return xaStrIn(s, "quote", "__xa_vec_lit")
}

// True for a well-formed `(quasiquote T)` form, the one shape the expander lowers as a template.
func xaRefQqFormP(x any) any {
	return (pairp(x) &&
		alEqual(xaRefLow2(alHead(x)), "quasiquote") &&
		pairp(alTail(x)) &&
		(alTail(alTail(x)) == nil))
}

// True for a well-formed `,` or `,@` hole, `(unquote E)` or `(unquote-splicing E)`, of a quasiquote template.
func xaRefQqHoleP(x any) any {
	return alAnd(
		pairp(x),
		func() any {
			return alAnd(
				xaStrIn(xaRefLow2(alHead(x)), "unquote", "unquote-splicing"),
				func() any {
					return (pairp(alTail(x)) && (alTail(alTail(x)) == nil))
				},
			)
		},
	)
}

// The code of a `(quasiquote T)` form: the operands of its depth-0 `,` / `,@` holes, found with the nesting depth the
// expander tracks (`xa-chk-push-qq-unq-raw`), or nil for a malformed form. Every other part of `T` is data, never a
// reference, a call or a `lambda`: scanning `` `(a b) `` as code read the literal `b` as a free variable.
func xaRefQqCode(x any) any {
	if alTruthy(xaRefQqFormP(x)) {
		return xaChkPushQqUnqRaw([]any{alCons(nth(1, x), 0)}, nil)
	} else {
		return nil
	}
}

// Names that are values in their own right rather than references: `t`, `nil`, a keyword, an effect token.
func xaRefFvLiteralSymP(x any) any {
	return alOr(
		(x == nil),
		func() any {
			return alOr(
				alEq(x, true),
				func() any {
					return func() any {
						s := xaRefLow(x)
						return (alEqual(s, "t") ||
							alEqual(s, "nil") ||
							alEqual(s, "_") ||
							((alLen(s) > 0) && (alEqual(alAt(s, 0), 58) || alEqual(alAt(s, 0), 33))))
					}()
				},
			)
		},
	)
}

// Name bound by one `let` binding or `lambda` parameter entry (`x`, `(x e)`, `((x T) e)`, `(x T pred)`).
func xaRefFvBndName(b any) any {
	if symbolp(b) {
		return b
	} else if (pairp(b) == nil) {
		return nil
	} else if symbolp(alHead(b)) {
		return alHead(b)
	} else if (pairp(alHead(b)) && symbolp(alHead(alHead(b)))) {
		return alHead(alHead(b))
	} else {
		return nil
	}
}

// Adds every name a binding or parameter list introduces to the scope set.
func xaRefFvAddNames(bs any, sc any) any {
	if (pairp(bs) == nil) {
		return sc
	} else {
		nm := xaRefFvBndName(alHead(bs))
		return xaRefFvAddNames(
			alTail(bs),
			func() any { if symbolp(nm) { return xaAvlPut(xaRefLow(nm), true, sc) }; return sc }(),
		)
	}
}

// Pushes every initializer expression of a `let` binding list onto the scan worklist under scope `sc`.
func xaRefFvPushInits(bs any, sc any, stk any) any {
	if (pairp(bs) == nil) {
		return stk
	} else {
		b := alHead(bs)
		return xaRefFvPushInits(
			alTail(bs),
			sc,
			func() any { if (pairp(b) && pairp(alTail(b))) { return alCons(alCons(nth(1, b), sc), stk) }; return stk }(),
		)
	}
}

// Pushes every initializer of a `let*` binding list under the scope in effect AT that binding: the names
// earlier bindings introduce and no later one. Extending the scope with all of them upfront would let a
// later binding back-shadow a free name in an earlier initializer, so `(let* ((a y) (y 1)) (= p a))` read
// the use site's `y` while the scan called it bound.
func xaRefFvPushInitsSeq(bs any, sc any, stk any) any {
	if (pairp(bs) == nil) {
		return stk
	} else {
		b := alHead(bs)
		nm := xaRefFvBndName(b)
		nstk := func() any { if (pairp(b) && pairp(alTail(b))) { return alCons(alCons(nth(1, b), sc), stk) }; return stk }()
		return xaRefFvPushInitsSeq(
			alTail(bs),
			func() any { if symbolp(nm) { return xaAvlPut(xaRefLow(nm), true, sc) }; return sc }(),
			nstk,
		)
	}
}

// Body forms of a `lambda`, skipping the parameter list and an optional `-> RetType` annotation, whose two
// tokens are types rather than expressions.
func xaRefFvLamBody(e any) any {
	rest := alTail(alTail(e))
	if (pairp(rest) && symbolp(alHead(rest)) && alEqual(xaRefLow(alHead(rest)), "->")) {
		return alTail(alTail(rest))
	} else {
		return rest
	}
}

// Worklist scan of an alias predicate rejecting any free value name: only the alias binder, a name bound
// inside the predicate and a call head (a function name) may appear. A refined alias is expanded at every
// use site, so a free name would silently capture whatever the use site happens to bind under that name
// (`(type EqY (i64 p (= p y)))` used on `(def f ((x EqY) (y i64)) ...)` would read the caller's `y`). Returns
// the set `hs` extended with every free call head; a nil `ctx` only collects heads and rejects nothing, and a `t`
// `ctx` collects every free value name too (`xa-ref-free-refs`). `tn` is the unit's declared type names plus its
// ADT variants under `__data_var:`.
func xaRefFvScan(stk any, bsym any, ctx any, hs any, tn any, n any) any {
	if (stk == nil) {
		return hs
	} else if (n > xaRefFvLim()) {
		return hs
	} else {
		it := alHead(stk)
		e := alHead(it)
		sc := alTail(it)
		rem := alTail(stk)
		if alTruthy(xaRefFvLiteralSymP(e)) {
			return xaRefFvScan(rem, bsym, ctx, hs, tn, (n + 1))
		} else if (symbolp(e) &&
			((ctx == nil) || alEqual(xaRefLow(e), xaRefLow(bsym)) || (!(xaSbHasP(xaRefLow(e), sc) == nil)))) {
			return xaRefFvScan(rem, bsym, ctx, hs, tn, (n + 1))
		} else if (symbolp(e) && alEq(ctx, true)) {
			return xaRefFvScan(rem, bsym, ctx, xaAvlPut(xaRefLow(e), true, hs), tn, (n + 1))
		} else if symbolp(e) {
			panic(alCat("Type error: refinement predicate in ", alCat(ctx, alCat(" references free variable ", alCat(alStr(e), alCat("; only the binder ", alCat(alStr(bsym), " and function names may appear")))))))
		} else if (pairp(e) == nil) {
			return xaRefFvScan(rem, bsym, ctx, hs, tn, (n + 1))
		} else if (xaAsmProperListP(e) == nil) {
			return xaRefFvScan(rem, bsym, ctx, hs, tn, (n + 1))
		} else if (symbolp(alHead(e)) == nil) {
			return xaRefFvScan(xaNtGrefPushPol(e, sc, rem), bsym, ctx, hs, tn, (n + 1))
		} else if alTruthy(xaRefFvOpaqueHeadP(xaRefLow(alHead(e)))) {
			return xaRefFvScan(rem, bsym, ctx, hs, tn, (n + 1))
		} else if alEqual(xaRefLow(alHead(e)), "quasiquote") {
			return xaRefFvScan(xaNtGrefPushPol(xaRefQqCode(e), sc, rem), bsym, ctx, hs, tn, (n + 1))
		} else if alTruthy(xaRefFvBinderHeadP(xaRefLow(alHead(e)))) {
			return xaRefFvScan(xaRefFvPushBinder(e, sc, tn, rem), bsym, ctx, hs, tn, (n + 1))
		} else {
			return xaRefFvScan(
				xaNtGrefPushPol(alTail(e), sc, rem),
				bsym,
				ctx,
				xaRefFvAddHead(alHead(e), bsym, sc, hs),
				tn,
				(n + 1),
			)
		}
	}
}

// Records call head `h` in the head set unless it names the binder, a name bound inside the predicate or a core
// special form, which no local binding can shadow (`(let ((or f)) (or a b))` still means the special form).
func xaRefFvAddHead(h any, bsym any, sc any, hs any) any {
	s := xaRefLow(h)
	if (alEqual(s, xaRefLow(bsym)) || (!(xaSbHasP(s, sc) == nil)) || alTruthy(xaChkShapeSpecialP(s))) {
		return hs
	} else {
		return xaAvlPut(s, true, hs)
	}
}

// Pushes the expression positions of one modelled binding or clause form under the scopes its binders open, the
// inline refinement spec of a typed `let` / `let*` / `par-let` binder or `bind` / `mv-let` variable included: the
// lambda pass checks each where its binder is bound, so a free `y` in `(let (((a (i64 q (= q y))) p)) a)` read the use
// site's `y` (`xa-ref-fv-push-bnd-specs`).
func xaRefFvPushBinder(e any, sc any, tn any, rem any) any {
	hs := xaRefLow(alHead(e))
	bs := xaNthSafe(1, e)
	nsc := xaRefFvAddNames(bs, sc)
	if alEqual(hs, "lambda") {
		return xaRefFvPushLamRefs(e, nsc, tn, xaNtGrefPushPol(xaRefFvLamBody(e), nsc, rem))
	} else if (alEqual(hs, "let") || alEqual(hs, "par-let")) {
		return xaRefFvPushBndSpecs(
			bs,
			sc,
			nil,
			tn,
			xaRefFvPushInits(bs, sc, xaNtGrefPushPol(alTail(alTail(e)), nsc, rem)),
		)
	} else if alEqual(hs, "let*") {
		return xaRefFvPushBndSpecs(
			bs,
			sc,
			true,
			tn,
			xaRefFvPushInitsSeq(bs, sc, xaNtGrefPushPol(alTail(alTail(e)), nsc, rem)),
		)
	} else if (alEqual(hs, "if-some") || alEqual(hs, "when-some")) {
		sbs := func() any { if (pairp(bs) && symbolp(alHead(bs))) { return []any{bs} }; return bs }()
		snsc := xaRefFvAddNames(sbs, sc)
		rest := alTail(alTail(e))
		thenEs := func() any { if alEqual(hs, "if-some") { return func() any { if pairp(rest) { return []any{alHead(rest)} }; return nil }() }; return rest }()
		elseEs := func() any { if (alEqual(hs, "if-some") && pairp(rest)) { return alTail(rest) }; return nil }()
		return xaRefFvPushBndSpecs(
			sbs,
			sc,
			true,
			tn,
			xaRefFvPushInitsSeq(sbs, sc, xaNtGrefPushPol(thenEs, snsc, xaNtGrefPushPol(elseEs, sc, rem))),
		)
	} else if (alEqual(hs, "if-match") || alEqual(hs, "when-match")) {
		pat := xaNthSafe(1, e)
		scrut := xaNthSafe(2, e)
		rest := xaRefTail(3, e)
		psc := xaRefClauseBinds(pat, tn, sc)
		thenEs := func() any { if alEqual(hs, "if-match") { return func() any { if pairp(rest) { return []any{alHead(rest)} }; return nil }() }; return rest }()
		elseEs := func() any { if (alEqual(hs, "if-match") && pairp(rest)) { return alTail(rest) }; return nil }()
		return xaRefFvPushPatCode(
			pat,
			sc,
			tn,
			alCons(alCons(scrut, sc), xaNtGrefPushPol(thenEs, psc, xaNtGrefPushPol(elseEs, sc, rem))),
		)
	} else if (alEqual(hs, "bind") || alEqual(hs, "mv-let")) {
		return xaRefFvPushVarSpecs(
			bs,
			nsc,
			tn,
			alCons(alCons(xaNthSafe(2, e), sc), xaNtGrefPushPol(alTail(alTail(alTail(e))), nsc, rem)),
		)
	} else if alEqual(hs, "cond") {
		return xaRefFvPushClauses(alTail(e), sc, 0, tn, rem)
	} else if alEqual(hs, "case") {
		return alCons(alCons(bs, sc), xaRefFvPushClauses(alTail(alTail(e)), sc, 1, tn, rem))
	} else if alEqual(hs, "recv-match") {
		return xaRefFvPushClauses(alTail(e), sc, 2, tn, rem)
	} else {
		return alCons(alCons(bs, sc), xaRefFvPushClauses(alTail(alTail(e)), sc, 2, tn, rem))
	}
}

// Pushes the inline refinements of a `lambda` nested in an alias predicate: the `(x T pred)` slot of a parameter and
// every predicate of an inline spec `(Base b pred ...)` on a parameter or on the `->` return, and the predicate of a
// two-element `(Alias pred)` return (`xa-ref-fv-push-lam-ret`). The lambda pass lowers each into an always-on check run
// inside the lambda, so each is scanned like its body, a spec binder in scope on top of the lambda's own parameters (a
// free `y` in `(lambda ((a i64 (= a y))) ...)` read the use site's `y`).
func xaRefFvPushLamRefs(e any, nsc any, tn any, stk any) any {
	sig := xaSplitDefunSig(alTail(alTail(e)))
	return xaRefFvPushParamRefs(
		xaNthSafe(1, e),
		nsc,
		tn,
		func() any { if alTruthy(nth(0, sig)) { return xaRefFvPushLamRet(nth(1, sig), nsc, tn, stk) }; return stk }(),
	)
}

// Pushes the code of a nested `lambda`'s `->` return: the predicate of a two-element `(T pred)` return over a 0-arity
// declared type or a compound type (a refined container or an inline spec), which the always-on return guard checks
// with `result` bound (`xa-ref-lam-ret-pred`), under `sc` plus `result`, with the head's own spec; any other return goes
// through `xa-ref-fv-push-spec`. Read only as a spec, `-> (Port (= result y))` inside a record alias's field spec left
// `y` unscanned, so every `--check-contracts` tier read the caller's `y`.
func xaRefFvPushLamRet(rawret any, sc any, tn any, stk any) any {
	if (pairp(rawret) &&
		alTruthy(xaAsmProperListP(rawret)) &&
		alEqual(xaListLen(rawret), 2) &&
		(pairp(alHead(rawret)) ||
			(symbolp(alHead(rawret)) &&
				(!(alHead(rawret) == nil)) &&
				alEqual(xaSbGetVal(xaRefLow(alHead(rawret)), tn), 0))) &&
		alTruthy(xaRefRetPredFormP(nth(1, rawret), tn, nil))) {
		return xaRefFvPushSpec(
			alHead(rawret),
			sc,
			tn,
			alCons(alCons(nth(1, rawret), xaAvlPut("result", true, sc)), stk),
		)
	} else {
		return xaRefFvPushSpec(rawret, sc, tn, stk)
	}
}

// Pushes the predicates of a refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper as the
// desugaring reads it (`xa-ref-type-pred`), under the scope extended with its binder, and those of every field spec
// of an inline record (`xa-ref-rec-leaves`) or element and key spec of a container (`xa-ref-ctr-elems`), which the
// record or element check runs under the same scope; any other annotation pushes nothing. Stopping at `(? ...)` hid a
// lambda parameter `(a (? (i64 q (= q y))))` from the scan, and stopping at a record hid
// `(let (((r (record (:k (i64 q (= q y))))) p)) t)`.
func xaRefFvPushSpec(texpr any, sc any, tn any, stk any) any {
	u := alHead(xaRefUnwrapOpt(texpr, 0))
	if alEqual(xaRefSpecKind(u, tn, nil), 2) {
		return xaNtGrefPushPol(alTail(alTail(u)), xaAvlPut(xaRefLow(nth(1, u)), true, sc), stk)
	} else if alTruthy(xaRecTypeP(u)) {
		return xaRefFvPushLeaves(xaRefRecLeaves([]any{u}, nil), sc, tn, stk)
	} else if (!(xaRefCtrElems(u, tn) == nil)) {
		return xaRefFvPushLeaves(xaRefCtrElems(u, tn), sc, tn, stk)
	} else {
		return stk
	}
}

// The key and element types of a container annotation `xa-ref-ctr-parts` splits, a nil key type left out, or nil for
// any other type: the types whose specs an element check runs.
func xaRefCtrElems(u any, tn any) any {
	parts := xaRefCtrParts(u, tn)
	if (parts == nil) {
		return nil
	} else if (nth(1, parts) == nil) {
		return []any{nth(2, parts)}
	} else {
		return []any{nth(1, parts), nth(2, parts)}
	}
}

// `xa-ref-fv-push-spec` over the field types of a record (`xa-ref-rec-leaves`), none of them a record.
func xaRefFvPushLeaves(ts any, sc any, tn any, stk any) any {
	if (ts == nil) {
		return stk
	} else {
		return xaRefFvPushLeaves(alTail(ts), sc, tn, xaRefFvPushSpec(alHead(ts), sc, tn, stk))
	}
}

// Field types of the inline records on a worklist, each read through its nullable `(? ...)` wrappers: every `(:k T)` /
// `(:k :opt T)` field type that is no record itself, a nested record contributing its own fields instead. The record
// desugaring checks each of them under the scope of the record's own check (`xa-rec-refine-fields`); an `&open` row
// holds no type, and a record alias is named, not walked, as `xa-ref-alias-part` reads an alias name.
func xaRefRecLeaves(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		u := alHead(xaRefUnwrapOpt(alHead(stk), 0))
		if alTruthy(xaRecTypeP(u)) {
			return xaRefRecLeaves(xaRecRefScanItems(alTail(u), alTail(stk)), acc)
		} else {
			return xaRefRecLeaves(alTail(stk), alCons(u, acc))
		}
	}
}

// Pushes the inline spec predicates of each typed binding `((name T) init)` of a `let` / `par-let` (`seq` nil) or
// `let*` (`seq` t) binding list under the scope its check sees (`xa-ref-rw-let-bnds`, `xa-ref-fold-letstar`): the outer
// scope and the binder itself, plus every earlier binder of a `let*`.
func xaRefFvPushBndSpecs(bs any, sc any, seq any, tn any, stk any) any {
	if (pairp(bs) == nil) {
		return stk
	} else {
		bsc := xaRefFvAddNames([]any{alHead(bs)}, sc)
		return xaRefFvPushBndSpecs(
			alTail(bs),
			func() any { if alTruthy(seq) { return bsc }; return sc }(),
			seq,
			tn,
			func() any { if alTruthy(xaRefTypedBndP(alHead(bs))) { return xaRefFvPushSpec(nth(1, alHead(alHead(bs))), bsc, tn, stk) }; return stk }(),
		)
	}
}

// Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `sc`, which binds
// every variable, as the checks at the head of the body see them (`xa-ref-rw-bind-vars`).
func xaRefFvPushVarSpecs(vs any, sc any, tn any, stk any) any {
	if (pairp(vs) == nil) {
		return stk
	} else if alTruthy(xaRefTypedVarP(alHead(vs))) {
		return xaRefFvPushVarSpecs(alTail(vs), sc, tn, xaRefFvPushSpec(nth(1, alHead(vs)), sc, tn, stk))
	} else {
		return xaRefFvPushVarSpecs(alTail(vs), sc, tn, stk)
	}
}

// Pushes the inline refinements of every `lambda` parameter: the third slot of `(x T pred)` and the predicates of an
// inline spec in the type slot.
func xaRefFvPushParamRefs(ps any, sc any, tn any, stk any) any {
	if (pairp(ps) == nil) {
		return stk
	} else if (pairp(alHead(ps)) && pairp(alTail(alHead(ps)))) {
		p := alHead(ps)
		s1 := xaRefFvPushSpec(nth(1, p), sc, tn, stk)
		return xaRefFvPushParamRefs(
			alTail(ps),
			sc,
			tn,
			func() any { if pairp(alTail(alTail(p))) { return alCons(alCons(nth(2, p), sc), s1) }; return s1 }(),
		)
	} else {
		return xaRefFvPushParamRefs(alTail(ps), sc, tn, stk)
	}
}

// Pushes code inside pattern slots (`("D" expr)` defaults and `("T" texpr)` type specs) under outer scope `sc`.
func xaRefFvPushPatSlots(slots any, sc any, tn any, stk any) any {
	if (slots == nil) {
		return stk
	} else {
		s := alHead(slots)
		return xaRefFvPushPatSlots(
			alTail(slots),
			sc,
			tn,
			func() any {
				if alEqual(alHead(s), "D") {
					return alCons(alCons(nth(1, s), sc), stk)
				} else if alEqual(alHead(s), "T") {
					return xaRefFvPushSpec(nth(1, s), sc, tn, stk)
				} else {
					return stk
				}
			}(),
		)
	}
}

// Pushes record default expressions and inline type-pattern specs of `pat` under outer scope `sc`.
func xaRefFvPushPatCode(pat any, sc any, tn any, stk any) any {
	if (xaMpatPslotsP(pat) == nil) {
		return stk
	} else {
		return xaRefFvPushPatSlots(xaMpatPslots(pat), sc, tn, stk)
	}
}

// Pushes the binder sub-patterns (and punned key binders) of a `(record ...)` pattern onto `stk`, skipping
// `&open`, keyword keys, `:opt` markers, and default expressions.
func xaRefFvPushRecItems(its any, stk any) any {
	if (pairp(its) == nil) {
		return stk
	} else {
		it := alHead(its)
		if ((pairp(it) == nil) || (xaAsmProperListP(it) == nil)) {
			return xaRefFvPushRecItems(alTail(its), stk)
		} else {
			n := xaListLen(it)
			if (alEqual(n, 1) && alTruthy(xaRecKwName(alHead(it)))) {
				kw := xaRecKwName(alHead(it))
				return xaRefFvPushRecItems(alTail(its), alCons(alSym(alSub(kw, 1, alLen(kw))), stk))
			} else if alEqual(n, 2) {
				return xaRefFvPushRecItems(alTail(its), alCons(nth(1, it), stk))
			} else if (alEqual(n, 3) || alEqual(n, 4)) {
				return xaRefFvPushRecItems(alTail(its), alCons(nth(2, it), stk))
			} else {
				return xaRefFvPushRecItems(alTail(its), stk)
			}
		}
	}
}

// Pushes the expression positions of `cond` (mode 0: test and body), `case` (1: body only, the keys are datums) and
// `match` / `recv-match` (2: pattern default/spec code under `sc`, plus guard and body under the scope extended with
// the variables the clause pattern binds; an `(:after ms)` clause binds nothing) clauses.
func xaRefFvPushClauses(cls any, sc any, mode any, tn any, stk any) any {
	if (pairp(cls) == nil) {
		return stk
	} else if (pairp(alHead(cls)) == nil) {
		return xaRefFvPushClauses(alTail(cls), sc, mode, tn, alCons(alCons(alHead(cls), sc), stk))
	} else if alEqual(mode, 0) {
		return xaRefFvPushClauses(
			alTail(cls),
			sc,
			mode,
			tn,
			xaNtGrefPushPol(
				func() any { if alTruthy(xaCaseIsDefHeadP(alHead(alHead(cls)))) { return alTail(alHead(cls)) }; return alHead(cls) }(),
				sc,
				stk,
			),
		)
	} else if alEqual(mode, 1) {
		return xaRefFvPushClauses(alTail(cls), sc, mode, tn, xaNtGrefPushPol(alTail(alHead(cls)), sc, stk))
	} else if alTruthy(xaRefRecvAfterP(alHead(alHead(cls)))) {
		return xaRefFvPushClauses(
			alTail(cls),
			sc,
			mode,
			tn,
			xaNtGrefPushPol(alTail(alHead(alHead(cls))), sc, xaNtGrefPushPol(alTail(alHead(cls)), sc, stk)),
		)
	} else {
		return xaRefFvPushClauses(
			alTail(cls),
			sc,
			mode,
			tn,
			xaRefFvPushPatCode(
				alHead(alHead(cls)),
				sc,
				tn,
				xaNtGrefPushPol(alTail(alHead(cls)), xaRefClauseBinds(alHead(alHead(cls)), tn, sc), stk),
			),
		)
	}
}

// True for the `(:after ms)` head of a `recv-match` timeout clause, which matches no message and binds nothing.
func xaRefRecvAfterP(c0 any) any {
	return (pairp(c0) && symbolp(alHead(c0)) && alEqual(xaRefLow2(alHead(c0)), ":after"))
}

// Scope a `match` / `recv-match` clause guard and body see: `sc` plus the variables the clause pattern binds, and
// nothing more for the bare catch-all `else` (`xa-mac-norm-top-else`).
func xaRefClauseBinds(pat any, tn any, sc any) any {
	if (symbolp(pat) && alEqual(xaRefLow2(pat), "else")) {
		return sc
	} else {
		return xaRefFvPatNames([]any{pat}, tn, sc)
	}
}

// Adds the variables a `match` pattern binds to the scope set, modelling `xa-mac-pat-flat-vars-loop`: a quoted or
// vector-literal datum binds nothing, `record` binds only its field sub-patterns and puns (never keys or defaults),
// `(: pat T)` binds only `pat` (never `T`), other list patterns bind in their arguments, and a bare symbol binds
// unless it is `_`, `t`, `nil`, a keyword, a qualified name or an ADT variant.
func xaRefFvPatNames(stk any, tn any, sc any) any {
	if (stk == nil) {
		return sc
	} else if pairp(alHead(stk)) {
		p := alHead(stk)
		hn := func() any { if symbolp(alHead(p)) { return xaRefLow(alHead(p)) }; return "" }()
		if (alEqual(hn, "") || alTruthy(xaStrIn(hn, "quote", "__xa_vec_lit"))) {
			return xaRefFvPatNames(alTail(stk), tn, sc)
		} else if alEqual(hn, "record") {
			return xaRefFvPatNames(xaRefFvPushRecItems(alTail(p), alTail(stk)), tn, sc)
		} else if (alEqual(hn, ":") && alTruthy(xaAsmProperListP(p)) && alEqual(xaListLen(p), 3)) {
			return xaRefFvPatNames(alCons(nth(1, p), alTail(stk)), tn, sc)
		} else {
			return xaRefFvPatNames(xaTgxPushElems(alTail(p), alTail(stk)), tn, sc)
		}
	} else if alTruthy(xaRefPatVarP(alHead(stk), tn)) {
		return xaRefFvPatNames(alTail(stk), tn, xaAvlPut(xaRefLow(alHead(stk)), true, sc))
	} else {
		return xaRefFvPatNames(alTail(stk), tn, sc)
	}
}

// True when a bare pattern symbol binds a variable: not `_`, `t` or `nil`, not a keyword, no qualified constructor
// name, and no variant of the unit's `data` declarations (`tn` carries those under `__data_var:`, as the macro table does).
func xaRefPatVarP(x any, tn any) any {
	return alAnd(
		symbolp(x),
		func() any {
			return alAnd(
				(!(x == nil)),
				func() any {
					return alAnd(
						(!(alEq(x, true))),
						func() any {
							return func() any {
								s := xaRefLow(x)
								return ((!(alTruthy(xaStrIn(s, "_", "t", "nil")))) &&
									((alLen(s) == 0) || (!(alEqual(alAt(s, 0), 58)))) &&
									(stringFind(s, "/", 0) < 0) &&
									(xaSbHasP(alCat("__data_var:", s), tn) == nil))
							}()
						},
					)
				},
			)
		},
	)
}

// Runs the free-variable check over every predicate of one refined alias.
func xaRefFvChkPreds(ps any, bsym any, ctx any, tn any) any {
	if (pairp(ps) == nil) {
		return true
	} else {
		_r := xaRefFvScan([]any{alCons(alHead(ps), nil)}, bsym, ctx, nil, tn, 0)
		return xaRefFvChkPreds(alTail(ps), bsym, ctx, tn)
	}
}

// Runs the free-variable check over every refinement spec among the field types `ts` of a record alias
// (`xa-ref-rec-leaves`), each spec's predicates against its own binder, under the alias's type parameters `tps`.
func xaRefFvChkRec(ts any, ctx any, tn any, tps any) any {
	if (ts == nil) {
		return true
	} else if alEqual(xaRefSpecKind(alHead(ts), tn, tps), 2) {
		_r := xaRefFvChkPreds(alTail(alTail(alHead(ts))), nth(1, alHead(ts)), ctx, tn)
		return xaRefFvChkRec(alTail(ts), ctx, tn, tps)
	} else {
		return xaRefFvChkRec(alTail(ts), ctx, tn, tps)
	}
}

// Adds the name of every ADT variant the unit's `data` declarations introduce under `__data_var:<name>`, the key
// the macro table uses, so the free-variable scan tells a nullary constructor pattern from a pattern variable.
func xaRefCollectVars(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		return xaRefCollectVars(
			alTail(forms),
			func() any { if (pairp(f) && symbolp(alHead(f)) && alEqual(xaRefLow2(alHead(f)), "data") && pairp(alTail(f))) { return xaRefPutVars(alTail(alTail(f)), acc) }; return acc }(),
		)
	}
}

// Records each variant name of one `data` declaration, bare (`Non`) or with fields (`(Som v)`).
func xaRefPutVars(vs any, acc any) any {
	if (pairp(vs) == nil) {
		return acc
	} else if (symbolp(alHead(vs)) && (!(alHead(vs) == nil))) {
		return xaRefPutVars(alTail(vs), xaAvlPut(alCat("__data_var:", xaRefLow(alHead(vs))), true, acc))
	} else if (pairp(alHead(vs)) && symbolp(alHead(alHead(vs))) && (!(alHead(alHead(vs)) == nil))) {
		return xaRefPutVars(
			alTail(vs),
			xaAvlPut(alCat("__data_var:", xaRefLow(alHead(alHead(vs)))), true, acc),
		)
	} else {
		return xaRefPutVars(alTail(vs), acc)
	}
}

// Collects the unit's refined `(type Name (Base b pred ...))` aliases into `(table plain-table order)`:
// each refined alias records `(binder preds base)` and each plain `(type A B)` records its target, so a plain
// alias of a refined one inherits the refinement. A generic `(type (W a) ...)` alias is left out: its applications
// `(W i64)` never carry a refinement (alien-eval agrees), and its own target `(type (W E) E)` names its parameter,
// so recording it read `-> (W i64)` as a two-element `(Alias pred)` return and `(W E)` as the alias `E`. A record
// alias `(type E (record ...))`, generic or not, is expanded at every use site too, so its field specs take the same
// free-variable check (`xa-ref-fv-chk-rec`): `(:k (i64 q (= q y)))` read the caller's `y`.
func xaRefCollectRefs(forms any, tnames any, tab any, plains any, order any) any {
	if (forms == nil) {
		return []any{tab, plains, reverse(order)}
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(xaRefLow(alHead(f)), "type") &&
			alTruthy(xaAsmProperListP(f)) &&
			alEqual(xaListLen(f), 3)) {
			hdr := nth(1, f)
			nm := nth(0, xaParseTypeHdr(hdr, "Type error"))
			tgt := nth(2, f)
			tps := xaRefHdrTpset(hdr)
			kind := xaRefSpecKind(tgt, tnames, tps)
			_chk := xaRefChkSpec(kind, tgt, alCat("type ", nm))
			_rfv := alOr(
				(xaRecTypeP(tgt) == nil),
				func() any {
					return xaRefFvChkRec(xaRefRecLeaves([]any{tgt}, nil), alCat("type ", nm), tnames, tps)
				},
			)
			if (!(tps == nil)) {
				return xaRefCollectRefs(alTail(forms), tnames, tab, plains, order)
			} else if alEqual(kind, 2) {
				if (!(xaSbHasP(nm, tab) == nil)) {
					panic(alCat("Type error: duplicate type alias ", nm))
				} else {
					_fv := xaRefFvChkPreds(alTail(alTail(tgt)), nth(1, tgt), alCat("type ", nm), tnames)
					return xaRefCollectRefs(
						alTail(forms),
						tnames,
						xaAvlPut(nm, []any{nth(1, tgt), alTail(alTail(tgt)), alHead(tgt)}, tab),
						plains,
						alCons(nm, order),
					)
				}
			} else if (symbolp(tgt) && (!(tgt == nil))) {
				return xaRefCollectRefs(alTail(forms), tnames, tab, xaAvlPut(nm, tgt, plains), alCons(nm, order))
			} else {
				return xaRefCollectRefs(alTail(forms), tnames, tab, plains, order)
			}
		} else {
			return xaRefCollectRefs(alTail(forms), tnames, tab, plains, order)
		}
	}
}

// Walks an alias chain from `nm`, collecting each level as `(binder . predicates)` from the innermost base
// outward; a plain alias is followed through, a chain ending at a foreign refined alias (the `" ?foreign"` table of
// `tab`) takes its serialized levels first, and a repeated name is a cycle and fails closed.
func xaRefChainLoop(nm any, tab any, plains any, seen any, acc any) any {
	if (!(xaSbHasP(nm, seen) == nil)) {
		panic(alCat("Type error: cyclic refined type alias ", nm))
	} else {
		ent := xaSbGetVal(nm, tab)
		pl := xaSbGetVal(nm, plains)
		if (!(ent == nil)) {
			return xaRefChainLoop(
				xaRefLow(nth(2, ent)),
				tab,
				plains,
				xaAvlPut(nm, true, seen),
				alCons(alCons(nth(0, ent), nth(1, ent)), acc),
			)
		} else if (!(pl == nil)) {
			return xaRefChainLoop(xaRefLow(pl), tab, plains, xaAvlPut(nm, true, seen), acc)
		} else {
			return xaAppendFast(xaSbGetVal(nm, xaSbGetVal(" ?foreign", tab)), acc)
		}
	}
}

// Resolves one alias to its base-first list of `(binder . predicates)` levels, so a chained alias such as
// `(type PrivPort (Port p (<= p 1023)))` carries `Port`'s range ahead of its own bound.
func xaRefResolveOne(nm any, tab any, plains any) any {
	return xaRefChainLoop(nm, tab, plains, nil, nil)
}

// Builds the resolved refinement table keyed by alias name; a plain alias of a refined one resolves to the
// same levels, so `(type MyPort Port)` keeps `Port`'s predicate.
func xaRefResolveAll(names any, tab any, plains any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		return xaRefResolveAll(
			alTail(names),
			tab,
			plains,
			xaAvlPut(alHead(names), xaRefResolveOne(alHead(names), tab, plains), acc),
		)
	}
}

// Conjoins the predicates of one chain level under a `let` binding its own binder to `to`.
func xaRefLevelPred(lv any, to any) any {
	return xaRefBindPred(xaVecnConjList(alTail(lv)), alHead(lv), to)
}

// Folds every chain level of a resolved alias into one predicate over `to`.
func xaRefLevelsPred(lvs any, to any, acc any) any {
	if (lvs == nil) {
		return acc
	} else {
		return xaRefLevelsPred(alTail(lvs), to, xaRefConj(acc, xaRefLevelPred(alHead(lvs), to)))
	}
}

// Predicate of refined alias `nm` over the value `to`, or nil when `nm` carries no refinement.
func xaRefAliasPred(nm any, to any, rtab any) any {
	lvs := xaSbGetVal(nm, rtab)
	if (lvs == nil) {
		return nil
	} else {
		return xaRefLevelsPred(lvs, to, nil)
	}
}

// `xa-ref-alias-pred` for a type name read where the generic type parameters `tpset` are in scope: a parameter that
// shares a refined alias's spelling (`(def (id E) ((x E)) -> E x)` beside `(type E (i64 p (even-p p)))`) names the
// parameter, never the alias, so it contributes no predicate.
func xaRefAliasPredTp(nm any, to any, rtab any, tpset any) any {
	if (!(xaSbHasP(nm, tpset) == nil)) {
		return nil
	} else {
		return xaRefAliasPred(nm, to, rtab)
	}
}

// Free call heads of an expanded predicate: the function names its calls reach from the declaration site.
func xaRefHyHeads(pred any, tn any) any {
	return xaRefFvScan([]any{alCons(pred, nil)}, nil, nil, nil, tn, 0)
}

// Free names of an expression: every function it calls and every value name it reads without binding it itself, a
// function passed by value (`(funcall even-p y)`, `(apply1 even-p y)`) included. A binding at the site the expression
// runs in captures any of them, not only a call head.
func xaRefFreeRefs(e any, tn any) any {
	return xaRefFvScan([]any{alCons(e, nil)}, nil, true, nil, tn, 0)
}

// Alias-contributed predicate of a binder or return type over `to`: exactly the part `xa-ref-type-pred`,
// `xa-ref-rw-ret` and `xa-ref-lam-ret-pred` expand from a refined alias declared elsewhere, namely a refined alias
// name, the refined alias base of an inline spec, the inner type of a nullable `(? T)`, that of every field type of an
// inline record (`xa-ref-alias-parts`), that of every element and key type of a container annotation, every element
// check of a container alias (`xa-ref-ctr-alias-part`), or (`ret`) the type heading a two-element `(T pred)` return
// with a predicate-shaped `pred` (`xa-ref-ret-pred-form-p`). A type parameter of `tpset` and any other compound type
// expand nothing; an inline predicate is written at its own use site and may mean that site's locals on purpose.
// Skipping records let `(r (record (:port Even)))` beside a parameter `even-p` waive `Even` on an odd port, and skipping
// containers let `(v (vec Even))` waive it on every element.
func xaRefAliasPart(rawt any, to any, rtab any, tn any, tpset any, ret any) any {
	uw := xaRefUnwrapOpt(rawt, 0)
	rt := xaRefRecalTgt(rawt, xaRefRatab(rtab, tn), tpset)
	if (alTail(uw) > 0) {
		return xaRefAliasPart(alHead(uw), to, rtab, tn, tpset, nil)
	} else if ((!(rt == nil)) && (xaRecTypeP(rawt) == nil)) {
		return xaRefAliasPartsDecl(xaRefRecLeaves([]any{rt}, nil), to, rtab, tn, nil, 0)
	} else if (symbolp(rawt) && (!(rawt == nil))) {
		return alOr(
			xaRefAliasPredTp(xaRefLow(rawt), to, rtab, tpset),
			func() any {
				return xaRefCtrAliasPart(rawt, to, rtab, tn, tpset)
			},
		)
	} else if (pairp(rawt) == nil) {
		return nil
	} else if alTruthy(xaRecTypeP(rawt)) {
		return xaRefAliasParts(xaRefRecLeaves([]any{rawt}, nil), to, rtab, tn, tpset, nil)
	} else if (!(xaRefCtrElems(rawt, tn) == nil)) {
		return xaRefAliasParts(xaRefCtrElems(rawt, tn), xaRefElVar(), rtab, tn, tpset, nil)
	} else if (symbolp(alHead(rawt)) &&
		(!(alHead(rawt) == nil)) &&
		alEqual(xaRefSpecKind(rawt, tn, tpset), 2)) {
		return xaRefAliasPredTp(xaRefLow(alHead(rawt)), to, rtab, tpset)
	} else if (alTruthy(ret) &&
		alTruthy(xaAsmProperListP(rawt)) &&
		alEqual(xaListLen(rawt), 2) &&
		alTruthy(xaRefRetPredFormP(nth(1, rawt), tn, tpset))) {
		return xaRefAliasPart(alHead(rawt), to, rtab, tn, tpset, nil)
	} else {
		return nil
	}
}

// Alias-contributed predicates of a record alias's field types, read in its declaration's scope: an inline spec the
// declaration wrote contributes its own predicates too (the alias's use site did not write them), through nested
// records and container key and element types (bounded worklist).
func xaRefAliasPartsDecl(ts any, to any, rtab any, tn any, acc any, n any) any {
	if ((ts == nil) || (n > 512)) {
		return acc
	} else {
		u := alHead(xaRefUnwrapOpt(alHead(ts), 0))
		els := func() any { if pairp(u) { return xaRefCtrElems(u, tn) }; return nil }()
		if (!(els == nil)) {
			return xaRefAliasPartsDecl(xaAppendFast(els, alTail(ts)), to, rtab, tn, acc, (n + 1))
		} else if alTruthy(xaRecTypeP(u)) {
			return xaRefAliasPartsDecl(
				xaAppendFast(xaRefRecLeaves([]any{u}, nil), alTail(ts)),
				to,
				rtab,
				tn,
				acc,
				(n + 1),
			)
		} else {
			own := func() any { if alEqual(xaRefSpecKind(u, tn, nil), 2) { return alCons(alSym("and"), alTail(alTail(u))) }; return nil }()
			return xaRefAliasPartsDecl(
				alTail(ts),
				to,
				rtab,
				tn,
				xaRefConj(xaRefConj(acc, own), xaRefAliasPart(u, to, rtab, tn, nil, nil)),
				(n + 1),
			)
		}
	}
}

// Record a record alias `rawt` (plain `Cfg` or applied `(Cfg i64)`) names in `ratab` (`xa-rec-refine-target`), or nil
// when its head is a generic type parameter of `tpset`, which shadows an alias of the same spelling.
func xaRefRecalTgt(rawt any, ratab any, tpset any) any {
	h := func() any {
		if (symbolp(rawt) && (!(rawt == nil))) {
			return rawt
		} else if (pairp(rawt) && symbolp(alHead(rawt)) && (!(alHead(rawt) == nil)) && (xaRecTypeP(rawt) == nil)) {
			return alHead(rawt)
		} else {
			return nil
		}
	}()
	if ((!(h == nil)) && (!(xaSbHasP(xaRefLow(h), tpset) == nil))) {
		return nil
	} else {
		return xaRecRefineTarget(rawt, ratab)
	}
}

// The record alias table the desugaring passes along in the refined-alias table or the type-name set.
func xaRefRatab(rtab any, tn any) any {
	a := xaSbGetVal(" ?recalias", rtab)
	if (a == nil) {
		return xaSbGetVal(" ?recalias", tn)
	} else {
		return a
	}
}

// Alias-contributed predicate of a container alias name, every element and key check of its declared target, inline
// element specs included: the declaration is expanded at the use site (`xa-ref-ctr-alias-pred`). nil for a type
// parameter of `tpset` or any other name.
func xaRefCtrAliasPart(rawt any, to any, rtab any, tn any, tpset any) any {
	if (!(xaSbHasP(xaRefLow(rawt), tpset) == nil)) {
		return nil
	} else {
		return alTail(xaRefCtrAliasPred(rawt, to, rtab, tn, tpset, alCat("type ", xaRefLow(rawt))))
	}
}

// Conjoined `xa-ref-alias-part` of the field types of an inline record (`xa-ref-rec-leaves`) or of a container's key and
// element types (a nil key type contributes nothing).
func xaRefAliasParts(ts any, to any, rtab any, tn any, tpset any, acc any) any {
	if (ts == nil) {
		return acc
	} else {
		return xaRefAliasParts(
			alTail(ts),
			to,
			rtab,
			tn,
			tpset,
			xaRefConj(acc, xaRefAliasPart(alHead(ts), to, rtab, tn, tpset, nil)),
		)
	}
}

// Rejects an expansion site where a local binding shares the name of a function the alias predicate calls: the
// synthesized contract or always-on `lambda` guard would call that local instead (a `len` parameter or enclosing
// `let` turned `(> (len s) 0)` into a call of an integer, and a local `even-p` lambda waived the check outright).
func xaRefHyChk(pred any, locals any, ctx any, tn any) any {
	if ((pred == nil) || (locals == nil)) {
		return true
	} else {
		hit := xaVecnRolesClash(xaAvlKeysStk([]any{xaRefHyHeads(pred, tn)}, nil), locals)
		if (hit == nil) {
			return true
		} else {
			panic(alCat("Type error: refinement predicate expanded in ", alCat(ctx, alCat(" calls ", alCat(hit, ", which a local binding of the same name shadows there; rename that local")))))
		}
	}
}

// Hygiene of every refined-alias binder of a parameter or field list against the local set.
func xaRefHyChkBinders(ps any, locals any, rtab any, tn any, tpset any, ctx any) any {
	if (pairp(ps) == nil) {
		return true
	} else if (pairp(alHead(ps)) &&
		pairp(alTail(alHead(ps))) &&
		symbolp(alHead(alHead(ps))) &&
		(!(alHead(alHead(ps)) == nil))) {
		return alAnd(
			xaRefHyChk(
				xaRefAliasPart(nth(1, alHead(ps)), alHead(alHead(ps)), rtab, tn, tpset, nil),
				locals,
				ctx,
				tn,
			),
			func() any {
				return xaRefHyChkBinders(alTail(ps), locals, rtab, tn, tpset, ctx)
			},
		)
	} else {
		return xaRefHyChkBinders(alTail(ps), locals, rtab, tn, tpset, ctx)
	}
}

// Hygiene of a definition's refinements: parameter predicates against the parameter names its synthesized
// `requires` sees, the return predicate against those plus `result`, which its `ensures` binds (a helper named
// `result` was captured by the return value, waiving the check or trapping "Not callable" on valid data).
func xaRefHyChkDef(ps any, sig any, rtab any, tn any, tpset any, ctx any) any {
	locals := xaRefFvAddNames(ps, nil)
	return alAnd(
		xaRefHyChkBinders(ps, locals, rtab, tn, tpset, ctx),
		func() any {
			return alOr(
				(nth(0, sig) == nil),
				func() any {
					return xaRefHyChkRet(nth(1, sig), xaAvlPut("result", true, locals), rtab, tn, tpset, ctx)
				},
			)
		},
	)
}

// Hygiene of a `->` return refinement under `locals`, the names its `ensures` sees: one return type, or every slot of a
// multi-value `(values T0 T1 ...)` return (`xa-ref-rw-values-slots` checks slot `k` over `result` / `__xa_cr<k>`).
func xaRefHyChkRet(rawret any, locals any, rtab any, tn any, tpset any, ctx any) any {
	if alTruthy(xaRefValuesRetP(rawret)) {
		return xaRefHyChkBinders(xaRefSlotSpecs(alTail(rawret), 0, nil), locals, rtab, tn, tpset, ctx)
	} else {
		return xaRefHyChk(xaRefAliasPart(rawret, alSym("result"), rtab, tn, tpset, true), locals, ctx, tn)
	}
}

// The slots of a `(values T0 T1 ...)` return as `(name T)` specs over the names their `ensures` binds.
func xaRefSlotSpecs(slots any, idx any, acc any) any {
	if (pairp(slots) == nil) {
		return reverse(acc)
	} else {
		return xaRefSlotSpecs(
			alTail(slots),
			(idx + 1),
			alCons([]any{
				func() any { if alEqual(idx, 0) { return alSym("result") }; return alSym(alCat("__xa_cr", alStr(idx))) }(),
				alHead(slots),
			}, acc),
		)
	}
}

// Hygiene of a `struct` or ADT variant's refined-alias fields: the generated constructor's `requires` sees every
// field name, and the generated accessor's `ensures` binds `result`.
func xaRefHyChkFields(fs any, rtab any, tn any, tpset any, ctx any) any {
	return xaRefHyChkBinders(fs, xaAvlPut("result", true, xaRefFvAddNames(fs, nil)), rtab, tn, tpset, ctx)
}

// Hygiene of every refined `lambda` of one top-level form, each checked against the binders that actually enclose
// it plus its own parameters: the locals its always-on guards run under. The form is in declaration position.
func xaRefHyChkForm(f any, rtab any, tn any) any {
	return xaRefHyWalk(xaRefHyPushDecl(f, alCons(nil, nil), tn, nil), rtab, tn)
}

// Explicit-stack walk of the code of a top-level form over `(node . (locals . tps))` items: `locals` are the value
// binders in scope at the node and `tps` the generic type parameters, so every `lambda` reached is checked under its
// own sets. Every node is an expression: only `xa-ref-hy-push-decl` reads a declaration head. Quoted data and vector
// literals are skipped and a `quasiquote` template contributes only its holes' code (`xa-ref-qq-code`): a `lambda`
// written as data in `` `(lambda ((x Even)) ...) `` was checked as code and falsely rejected beside a local `even-p`. A
// flat set of every binder anywhere in the form rejected a lambda for a `len` bound only in a sibling `let` or another
// `impl` method.
func xaRefHyWalk(stk any, rtab any, tn any) any {
	if (stk == nil) {
		return true
	} else if (pairp(alHead(alHead(stk))) == nil) {
		return xaRefHyWalk(alTail(stk), rtab, tn)
	} else {
		x := alHead(alHead(stk))
		hs := xaRefLow2(alHead(x))
		env := alTail(alHead(stk))
		if alTruthy(xaStrIn(hs, "quote", "__xa_vec_lit")) {
			return xaRefHyWalk(alTail(stk), rtab, tn)
		} else if alEqual(hs, "quasiquote") {
			return xaRefHyWalk(xaAirLCwTselfSeqAll(xaRefQqCode(x), env, alTail(stk)), rtab, tn)
		} else {
			_l := xaRefHyChkNode(x, hs, env, rtab, tn)
			return xaRefHyWalk(xaRefHyPush(x, hs, env, tn, alTail(stk)), rtab, tn)
		}
	}
}

// The hygiene checks one walked node owes under its scope `env`: a refined `lambda`'s guards under its binders, and the
// contract assertion of each refined typed `let` / `let*` / `par-let` / `bind` / `mv-let` binder under the binders in
// scope where `xa-ref-lam-fix` places it. A function parameter named `even-p` was called by an `Even` binder's check.
// Under generic type parameters each such binder's and `lambda`'s types take `xa-ref-tp-chk-node` first.
func xaRefHyChkNode(x any, hs any, env any, rtab any, tn any) any {
	_tp := func() any { if (alTail(env) == nil) { return true }; return xaRefTpChkNode(x, hs, alTail(env), rtab, tn) }()
	if (alEqual(hs, "lambda") && alTruthy(xaRefLamFormP(x))) {
		return xaRefHyChkLam(x, xaRefFvAddNames(xaNthSafe(1, x), alHead(env)), rtab, tn, alTail(env))
	} else if alTruthy(xaStrIn(hs, "let", "par-let")) {
		return xaRefHyChkLetBnds(xaNthSafe(1, x), hs, alHead(env), rtab, tn, alTail(env))
	} else if alEqual(hs, "let*") {
		return xaRefHyChkSeqBnds(xaNthSafe(1, x), alHead(env), rtab, tn, alTail(env))
	} else if alTruthy(xaStrIn(hs, "if-some", "when-some")) {
		bs := xaNthSafe(1, x)
		if (pairp(bs) && pairp(alHead(bs))) {
			return xaRefHyChkSeqBnds(bs, alHead(env), rtab, tn, alTail(env))
		} else {
			return true
		}
	} else if alTruthy(xaStrIn(hs, "bind", "mv-let")) {
		return xaRefHyChkVars(
			xaNthSafe(1, x),
			hs,
			xaRefFvAddNames(xaNthSafe(1, x), alHead(env)),
			rtab,
			tn,
			alTail(env),
		)
	} else {
		return true
	}
}

// Rejects a typed binder or `lambda` signature whose refinement spec binds a name of the generic type parameters `tps`,
// with the arity diagnostic of the type application the compiler reads it as (`xa-ref-spec-kind`): a `lambda`'s
// parameter and return types (the head of a two-element `(T pred)` return) and each typed `let` / `let*` / `par-let`
// / `if-some` / `when-some` binder and `bind` / `mv-let` variable. alien-eval's declaration walk makes the same check
// (`xae-t12-sc-chk-node`), and inside a generic record alias's field spec nothing else did until a use expanded it.
func xaRefTpChkNode(x any, hs any, tps any, rtab any, tn any) any {
	if (alEqual(hs, "lambda") && alTruthy(xaRefLamFormP(x))) {
		sig := xaSplitDefunSig(alTail(alTail(x)))
		return alAnd(
			xaRefTpChkSpecs(xaNthSafe(1, x), tps, rtab, tn),
			func() any {
				return alOr(
					(nth(0, sig) == nil),
					func() any {
						return xaRefTpChkType(xaRefTpRetHead(nth(1, sig), tn, tps), tps, rtab, tn)
					},
				)
			},
		)
	} else if alTruthy(xaStrIn(hs, "let", "let*", "par-let")) {
		return xaRefTpChkBnds(xaNthSafe(1, x), tps, rtab, tn)
	} else if alTruthy(xaStrIn(hs, "if-some", "when-some")) {
		bs := xaNthSafe(1, x)
		if (pairp(bs) && pairp(alHead(bs))) {
			return xaRefTpChkBnds(bs, tps, rtab, tn)
		} else {
			return true
		}
	} else if alTruthy(xaStrIn(hs, "bind", "mv-let")) {
		return xaRefTpChkSpecs(xaNthSafe(1, x), tps, rtab, tn)
	} else {
		return true
	}
}

// The type a `lambda` return refines: the head of a two-element `(T pred)` return with a predicate-shaped `pred`, else
// the return itself.
func xaRefTpRetHead(rawret any, tn any, tps any) any {
	if (pairp(rawret) &&
		alTruthy(xaAsmProperListP(rawret)) &&
		alEqual(xaListLen(rawret), 2) &&
		alTruthy(xaRefRetPredFormP(nth(1, rawret), tn, tps))) {
		return alHead(rawret)
	} else {
		return rawret
	}
}

// `xa-ref-tp-chk-type` over the type of every `(name T ...)` entry of a parameter or variable list.
func xaRefTpChkSpecs(ps any, tps any, rtab any, tn any) any {
	if (pairp(ps) == nil) {
		return true
	} else if (pairp(alHead(ps)) && pairp(alTail(alHead(ps)))) {
		return alAnd(
			xaRefTpChkType(nth(1, alHead(ps)), tps, rtab, tn),
			func() any {
				return xaRefTpChkSpecs(alTail(ps), tps, rtab, tn)
			},
		)
	} else {
		return xaRefTpChkSpecs(alTail(ps), tps, rtab, tn)
	}
}

// `xa-ref-tp-chk-type` over the type of every typed binding `((name T) init)` of a `let` binding list.
func xaRefTpChkBnds(bs any, tps any, rtab any, tn any) any {
	if (pairp(bs) == nil) {
		return true
	} else if alTruthy(xaRefTypedBndP(alHead(bs))) {
		return alAnd(
			xaRefTpChkType(nth(1, alHead(alHead(bs))), tps, rtab, tn),
			func() any {
				return xaRefTpChkBnds(alTail(bs), tps, rtab, tn)
			},
		)
	} else {
		return xaRefTpChkBnds(alTail(bs), tps, rtab, tn)
	}
}

// Rejects a type annotation, read through `(? ...)` and the field types of an inline record, that spells a refinement
// spec `(Base b pred ...)` over a non-parameter base whose binder `b` is in `tps`: "Type error: Type [alias] <base>
// expects 0 type arguments, got <n>", as the type checks reject it in a generic definition.
func xaRefTpChkType(texpr any, tps any, rtab any, tn any) any {
	u := alHead(xaRefUnwrapOpt(texpr, 0))
	if alTruthy(xaRecTypeP(u)) {
		return xaRefTpChkLeaves(xaRefRecLeaves([]any{u}, nil), tps, rtab, tn)
	} else if (!(xaRefCtrElems(u, tn) == nil)) {
		return xaRefTpChkLeaves(xaRefCtrElems(u, tn), tps, rtab, tn)
	} else if (pairp(u) &&
		alTruthy(xaAsmProperListP(u)) &&
		(xaListLen(u) >= 3) &&
		alTruthy(xaRefBaseOkP(alHead(u), tn)) &&
		alTruthy(xaRefBaseAtomicP(alHead(u), tn)) &&
		(xaSbHasP(xaRefLow2(alHead(u)), tps) == nil) &&
		alTruthy(xaRefPredsShapeP(alTail(alTail(u)))) &&
		symbolp(nth(1, u)) &&
		(!(nth(1, u) == nil)) &&
		(!(xaSbHasP(xaRefLow(nth(1, u)), tps) == nil))) {
		b := xaRefLow(alHead(u))
		panic(alCat("Type error: Type ", alCat(func() any { if (alTruthy(xaSbHasP(b, rtab)) || alTruthy(xaSbHasP(b, xaSbGetVal(" ?recalias", rtab)))) { return "alias " }; return "" }(), alCat(b, alCat(" expects 0 type arguments, got ", alStr((xaListLen(u) - 1)))))))
	} else {
		return true
	}
}

// `xa-ref-tp-chk-type` over the field types of a record (`xa-ref-rec-leaves`), none of them a record.
func xaRefTpChkLeaves(ts any, tps any, rtab any, tn any) any {
	if (ts == nil) {
		return true
	} else {
		return alAnd(
			xaRefTpChkType(alHead(ts), tps, rtab, tn),
			func() any {
				return xaRefTpChkLeaves(alTail(ts), tps, rtab, tn)
			},
		)
	}
}

// True for a typed binding `((name T) init)`, the shape whose refinement `xa-ref-rw-let-bnds` checks.
func xaRefTypedBndP(b any) any {
	return alAnd(
		pairp(b),
		func() any {
			return alAnd(
				xaAsmProperListP(b),
				func() any {
					return alAnd(alEqual(xaListLen(b), 2), func() any { return xaRefTypedVarP(alHead(b)) })
				},
			)
		},
	)
}

// True for a typed binder `(name T)` of a `let` binding or a `bind` / `mv-let` variable list.
func xaRefTypedVarP(v any) any {
	return alAnd(
		pairp(v),
		func() any {
			return alAnd(
				xaAsmProperListP(v),
				func() any {
					return (alEqual(xaListLen(v), 2) && symbolp(alHead(v)) && (!(alHead(v) == nil)))
				},
			)
		},
	)
}

// Hygiene of one typed binder `(name T)` of form `hs`: its alias-contributed predicate against `locals`.
func xaRefHyChkBnd(v any, hs any, locals any, rtab any, tn any, tps any) any {
	return xaRefHyChk(
		xaRefAliasPart(nth(1, v), alHead(v), rtab, tn, tps, nil),
		locals,
		alCat(hs, alCat(" binder ", alStr(alHead(v)))),
		tn,
	)
}

// Hygiene of a parallel `let` / `par-let`: each refined binding is checked inside its own initializer
// (`xa-ref-rw-let-bnds`), where the outer scope `locals` and the binder itself are bound and no sibling is.
func xaRefHyChkLetBnds(bs any, hs any, locals any, rtab any, tn any, tps any) any {
	if (pairp(bs) == nil) {
		return true
	} else if alTruthy(xaRefTypedBndP(alHead(bs))) {
		return alAnd(
			xaRefHyChkBnd(
				alHead(alHead(bs)),
				hs,
				xaAvlPut(xaRefLow(alHead(alHead(alHead(bs)))), true, locals),
				rtab,
				tn,
				tps,
			),
			func() any {
				return xaRefHyChkLetBnds(alTail(bs), hs, locals, rtab, tn, tps)
			},
		)
	} else {
		return xaRefHyChkLetBnds(alTail(bs), hs, locals, rtab, tn, tps)
	}
}

// Hygiene of a `let*`: each refined binding is checked right after it binds (`xa-ref-fold-letstar`), under the outer
// scope, every earlier binder and itself.
func xaRefHyChkSeqBnds(bs any, locals any, rtab any, tn any, tps any) any {
	if (pairp(bs) == nil) {
		return true
	} else {
		nl := xaRefFvAddNames([]any{alHead(bs)}, locals)
		return alAnd(
			alOr(
				(xaRefTypedBndP(alHead(bs)) == nil),
				func() any {
					return xaRefHyChkBnd(alHead(alHead(bs)), "let*", nl, rtab, tn, tps)
				},
			),
			func() any {
				return xaRefHyChkSeqBnds(alTail(bs), nl, rtab, tn, tps)
			},
		)
	}
}

// Hygiene of a `bind` / `mv-let` variable list: every refined variable is checked at the head of the body
// (`xa-ref-rw-bind-vars`), where all of the variables are bound.
func xaRefHyChkVars(vs any, hs any, locals any, rtab any, tn any, tps any) any {
	if (pairp(vs) == nil) {
		return true
	} else if alTruthy(xaRefTypedVarP(alHead(vs))) {
		return alAnd(
			xaRefHyChkBnd(alHead(vs), hs, locals, rtab, tn, tps),
			func() any {
				return xaRefHyChkVars(alTail(vs), hs, locals, rtab, tn, tps)
			},
		)
	} else {
		return xaRefHyChkVars(alTail(vs), hs, locals, rtab, tn, tps)
	}
}

// Checks one `lambda`'s refined-alias parameters and return against the binder set its guards run under.
func xaRefHyChkLam(x any, locs any, rtab any, tn any, tps any) any {
	sig := xaSplitDefunSig(alTail(alTail(x)))
	return alAnd(
		xaRefHyChkBinders(xaNthSafe(1, x), locs, rtab, tn, tps, "lambda"),
		func() any {
			return alOr(
				(nth(0, sig) == nil),
				func() any {
					return xaRefHyChk(
						xaRefAliasPart(nth(1, sig), alSym("__xa_lrr"), rtab, tn, tps, true),
						locs,
						"lambda",
						tn,
					)
				},
			)
		},
	)
}

// Type-parameter names a definition, `trait`, parameterized `impl`, or generic `struct` / `defstruct` / `data` form
// opens for everything inside it, added to the enclosing set `tps`: `(def (id E) ...)`, `(trait (C a) ...)`, `(impl ((a
// Ord)) (Ord (list a)) ...)` and `(struct (Box E) ...)` bind their parameters as types, so a refined alias sharing
// one's spelling is not what that name means there (a field invariant's `(lambda ((y E)) -> E y)` got the alias guard
// `(even-p y)`, a type error under `--check-contracts`, and a hygiene rejection beside a field named `even-p`). Only a
// form in declaration position is such a declaration (`xa-ref-lam-decl`, `xa-ref-hy-push-decl`): `(data (+ 0 Even)
// ...)` in an expression calls a local `data`, and reading `(+ 0 Even)` as its header made `Even` a type parameter of
// the call's arguments, erasing every `Even` guard there.
func xaRefScopeTps(x any, tps any) any {
	hs := xaRefLow2(alHead(x))
	if ((alTruthy(xaRefDefHeadP(hs)) || alTruthy(xaStrIn(hs, "trait", "struct", "defstruct", "data"))) &&
		pairp(alTail(x)) &&
		pairp(nth(1, x))) {
		return xaRefTpNames(alTail(nth(1, x)), tps)
	} else if (alEqual(hs, "impl") && alTruthy(xaTrPimplFormP(x))) {
		return xaRefTpNames(nth(1, x), tps)
	} else {
		return tps
	}
}

// Adds the lowercased name of each bare `a` or constrained `(a Ord ...)` entry of a header parameter list to `tps`.
func xaRefTpNames(ps any, tps any) any {
	if (pairp(ps) == nil) {
		return tps
	} else if (symbolp(alHead(ps)) && (!(alHead(ps) == nil))) {
		return xaRefTpNames(alTail(ps), xaAvlPut(xaRefLow(alHead(ps)), true, tps))
	} else if (pairp(alHead(ps)) && symbolp(alHead(alHead(ps))) && (!(alHead(alHead(ps)) == nil))) {
		return xaRefTpNames(alTail(ps), xaAvlPut(xaRefLow(alHead(alHead(ps))), true, tps))
	} else {
		return xaRefTpNames(alTail(ps), tps)
	}
}

// The walker scope `env` with the names a binder or parameter list introduces added to its value binders.
func xaRefHyEnvAdd(bs any, env any) any {
	return alCons(xaRefFvAddNames(bs, alHead(env)), alTail(env))
}

// The walker scope `env` with the one lowercase name `s` added to its value binders.
func xaRefHyEnvPut(s any, env any) any {
	return alCons(xaAvlPut(s, true, alHead(env)), alTail(env))
}

// Pushes the sub-forms of one expression node with the scope each sees: `let` / `par-let` initializers outside and the
// body inside the binders, `let*` initializers under the binders before them, each typed binder's inline spec under the
// binders its check sees (`xa-ref-hy-push-bnd-specs`), `lambda` parts under the binders its lowering wraps them in
// (`xa-ref-hy-push-lam`), `bind` and `mv-let` bodies and variable specs under their variables, `match` / `recv-match`
// guards and bodies under their pattern variables, `case` bodies (never its datum keys) and every other sub-form under
// the node's own scope. A definition, `trait`, `struct` or `data` head here is a call of a local of that name, whose
// arguments are code: reading it as a declaration dropped `(data (funcall (lambda ((a Even)) -> i64 a) y))`'s argument.
func xaRefHyPush(x any, hs any, env any, tn any, stk any) any {
	if alTruthy(xaStrIn(hs, "let", "par-let")) {
		return xaRefHyPushBndSpecs(
			xaNthSafe(1, x),
			env,
			nil,
			tn,
			xaRefHyPushInits(
				xaNthSafe(1, x),
				env,
				xaAirLCwTselfSeqAll(xaRefTail(2, x), xaRefHyEnvAdd(xaNthSafe(1, x), env), stk),
			),
		)
	} else if alEqual(hs, "let*") {
		return xaRefHyPushBndSpecs(
			xaNthSafe(1, x),
			env,
			true,
			tn,
			xaRefHyPushSeq(xaNthSafe(1, x), env, xaRefTail(2, x), stk),
		)
	} else if alTruthy(xaStrIn(hs, "if-some", "when-some")) {
		bs0 := xaNthSafe(1, x)
		sbs := func() any { if (pairp(bs0) && symbolp(alHead(bs0))) { return []any{bs0} }; return bs0 }()
		rest := xaRefTail(2, x)
		thenEs := func() any { if alEqual(hs, "if-some") { return func() any { if pairp(rest) { return []any{alHead(rest)} }; return nil }() }; return rest }()
		elseEs := func() any { if (alEqual(hs, "if-some") && pairp(rest)) { return alTail(rest) }; return nil }()
		return xaRefHyPushBndSpecs(
			sbs,
			env,
			true,
			tn,
			xaRefHyPushSeq(sbs, env, thenEs, xaAirLCwTselfSeqAll(elseEs, env, stk)),
		)
	} else if alEqual(hs, "lambda") {
		return xaRefHyPushLam(x, env, tn, stk)
	} else if alTruthy(xaStrIn(hs, "bind", "mv-let")) {
		benv := xaRefHyEnvAdd(xaNthSafe(1, x), env)
		return xaRefHyPushVarSpecs(
			xaNthSafe(1, x),
			benv,
			tn,
			alCons(alCons(xaNthSafe(2, x), env), xaAirLCwTselfSeqAll(xaRefTail(3, x), benv, stk)),
		)
	} else if alTruthy(xaStrIn(hs, "if-match", "when-match")) {
		pat := xaNthSafe(1, x)
		scrut := xaNthSafe(2, x)
		rest := xaRefTail(3, x)
		penv := alCons(xaRefClauseBinds(pat, tn, alHead(env)), alTail(env))
		thenEs := func() any { if alEqual(hs, "if-match") { return func() any { if pairp(rest) { return []any{alHead(rest)} }; return nil }() }; return rest }()
		elseEs := func() any { if (alEqual(hs, "if-match") && pairp(rest)) { return alTail(rest) }; return nil }()
		return xaRefHyPushPatCode(
			pat,
			env,
			tn,
			alCons(alCons(scrut, env), xaAirLCwTselfSeqAll(thenEs, penv, xaAirLCwTselfSeqAll(elseEs, env, stk))),
		)
	} else if alEqual(hs, "match") {
		return alCons(alCons(xaNthSafe(1, x), env), xaRefHyPushCls(xaRefTail(2, x), env, tn, stk))
	} else if alEqual(hs, "recv-match") {
		return xaRefHyPushCls(alTail(x), env, tn, stk)
	} else if alEqual(hs, "case") {
		return alCons(alCons(xaNthSafe(1, x), env), xaRefHyPushInits(xaRefTail(2, x), env, stk))
	} else {
		return xaAirLCwTselfSeqAll(x, env, stk)
	}
}

// Pushes the code of one form in declaration position, a top-level form or a member of a top-level `impl` / `trait`
// body, under the scopes its lowering gives it: a definition's parts (`xa-ref-hy-push-def`), a `trait`'s members under
// the scopes their carried contracts see (`xa-ref-hy-push-trait`), an `impl`'s members as declarations in turn, a
// macro's body under its parameters and `struct` / `data` field specs under every field name and `result`, each under
// the type parameters its header opens (`xa-ref-scope-tps`). Any other form is an expression node.
func xaRefHyPushDecl(f any, env any, tn any, stk any) any {
	hs := func() any { if pairp(f) { return xaRefLow2(alHead(f)) }; return "" }()
	if (alOr(
		xaRefDefHeadP(hs),
		func() any {
			return xaStrIn(hs, "trait", "impl", "defmacro", "struct", "defstruct", "data")
		},
	) == nil) {
		return alCons(alCons(f, env), stk)
	} else {
		denv := alCons(alHead(env), xaRefScopeTps(f, alTail(env)))
		if alTruthy(xaRefDefHeadP(hs)) {
			return xaRefHyPushDef(f, denv, tn, stk)
		} else if alEqual(hs, "trait") {
			return xaRefHyPushTrait(xaRefTail(2, f), denv, tn, stk)
		} else if alEqual(hs, "impl") {
			return xaRefHyPushDecls(alTail(f), denv, tn, stk)
		} else if alEqual(hs, "defmacro") {
			return xaAirLCwTselfSeqAll(alTail(f), xaRefHyEnvAdd(xaNthSafe(2, f), denv), stk)
		} else if alEqual(hs, "data") {
			return xaRefHyPushVars(xaRefTail(2, f), denv, tn, stk)
		} else {
			return xaRefHyPushFields(xaRefTail(2, f), denv, tn, stk)
		}
	}
}

// `xa-ref-hy-push-decl` over every element of an `impl` body after its head; an atom tail holds no form.
func xaRefHyPushDecls(ms any, env any, tn any, stk any) any {
	if pairp(ms) {
		return xaRefHyPushDecls(alTail(ms), env, tn, xaRefHyPushDecl(alHead(ms), env, tn, stk))
	} else {
		return stk
	}
}

// Pushes the inline spec predicates of each typed binding `((name T) init)` of a `let` / `par-let` (`seq` nil) or
// `let*` (`seq` t) binding list under the scope its contract assertion sees (`xa-ref-rw-let-bnds`,
// `xa-ref-fold-letstar`): the outer scope and the binder itself, plus every earlier binder of a `let*`. Left out, a
// nested `(let (((w Even) q)) w)` in such a spec escaped the hygiene check, and its `even-p` call reached a local
// `even-p`.
func xaRefHyPushBndSpecs(bs any, env any, seq any, tn any, stk any) any {
	if (pairp(bs) == nil) {
		return stk
	} else {
		benv := xaRefHyEnvAdd([]any{alHead(bs)}, env)
		return xaRefHyPushBndSpecs(
			alTail(bs),
			func() any { if alTruthy(seq) { return benv }; return env }(),
			seq,
			tn,
			func() any { if alTruthy(xaRefTypedBndP(alHead(bs))) { return xaRefHyPushSpec(nth(1, alHead(alHead(bs))), benv, tn, stk) }; return stk }(),
		)
	}
}

// Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `env`, which binds
// every variable, as the checks at the head of the body see them (`xa-ref-rw-bind-vars`).
func xaRefHyPushVarSpecs(vs any, env any, tn any, stk any) any {
	if (pairp(vs) == nil) {
		return stk
	} else if alTruthy(xaRefTypedVarP(alHead(vs))) {
		return xaRefHyPushVarSpecs(alTail(vs), env, tn, xaRefHyPushSpec(nth(1, alHead(vs)), env, tn, stk))
	} else {
		return xaRefHyPushVarSpecs(alTail(vs), env, tn, stk)
	}
}

// Pushes a `lambda`'s code under the scopes its lowering gives it: inline parameter refinements and the body under its
// parameters, its return refinement under the parameters plus what the always-on return guard binds. Pushing the
// whole lambda under its parameters alone let a spec binder `len` or a `result` the guard binds capture a nested
// refined lambda's alias call in every build.
func xaRefHyPushLam(x any, env any, tn any, stk any) any {
	penv := xaRefHyEnvAdd(xaNthSafe(1, x), env)
	sig := xaSplitDefunSig(xaRefTail(2, x))
	s1 := xaRefHyPushSpecs(xaNthSafe(1, x), penv, tn, stk)
	s2 := func() any { if alTruthy(nth(0, sig)) { return xaRefHyPushRet(nth(1, sig), xaRefHyEnvPut("__xa_lrr", penv), tn, true, s1) }; return s1 }()
	return xaAirLCwTselfSeqAll(nth(4, sig), penv, s2)
}

// Pushes a definition's code under the scopes its contract lowering gives it: inline parameter refinements, `requires`
// and `decreases` clauses and the body under the parameters, its `->` return refinement and every leading `ensures`
// clause under the parameters plus `result`, the return value both are checked against.
func xaRefHyPushDef(x any, env any, tn any, stk any) any {
	penv := xaRefHyEnvAdd(xaNthSafe(2, x), env)
	sig := xaSplitDefunSig(xaRefTail(3, x))
	s1 := xaRefHyPushSpecs(xaNthSafe(2, x), penv, tn, stk)
	s2 := func() any { if alTruthy(nth(0, sig)) { return xaRefHyPushRet(nth(1, sig), penv, tn, nil, s1) }; return s1 }()
	return xaRefHyPushBody(nth(4, sig), penv, s2)
}

// Pushes a definition body: each leading contract clause (never the last form, as `xa-split-defun-contracts` peels
// them) under `env`, an `ensures` one under `env` plus `result`, then the remaining forms under `env`.
func xaRefHyPushBody(body any, env any, stk any) any {
	if (pairp(body) &&
		pairp(alTail(body)) &&
		pairp(alHead(body)) &&
		symbolp(alHead(alHead(body))) &&
		alTruthy(xaStrIn(xaRefLow2(alHead(alHead(body))), "requires", "ensures", "decreases"))) {
		return xaRefHyPushBody(
			alTail(body),
			env,
			xaAirLCwTselfSeqAll(
				alTail(alHead(body)),
				func() any { if alEqual(xaRefLow2(alHead(alHead(body))), "ensures") { return xaRefHyEnvPut("result", env) }; return env }(),
				stk,
			),
		)
	} else {
		return xaAirLCwTselfSeqAll(body, env, stk)
	}
}

// True for a required (bodyless) trait method `(m ((x T) ...) -> R ...)`: a symbol head that is no definition keyword,
// a parameter list and the return arrow, the shape `xa-tr-parse-method` accepts.
func xaRefReqMethodP(m any) any {
	return (pairp(m) &&
		symbolp(alHead(m)) &&
		(!(alHead(m) == nil)) &&
		(xaRefDefHeadP(xaRefLow(alHead(m))) == nil) &&
		pairp(alTail(m)) &&
		((nth(1, m) == nil) || pairp(nth(1, m))) &&
		pairp(alTail(alTail(m))) &&
		alEqual(xaRefLow2(nth(2, m)), "->") &&
		pairp(alTail(alTail(alTail(m)))))
}

// Parts of a required trait method `(m ps -> R [!cap] contract ...)` as `(R has-cap cap contracts)`, split as
// `xa-tr-parse-method` splits them: a bodyless method may end right after its return type or capability clause, which
// `xa-split-defun-sig` would take for a missing return type or a body.
func xaRefSigParts(m any) any {
	tl := xaRefTail(4, m)
	if (pairp(tl) && alTruthy(xaTrCapSpecP(alHead(tl)))) {
		return []any{nth(3, m), true, alHead(tl), alTail(tl)}
	} else {
		return []any{nth(3, m), nil, nil, tl}
	}
}

// Pushes the members of a `trait` body after its header and any `:super <spec>` clause: a default `(def m ...)` as a
// declaration of its own (`xa-ref-hy-push-decl`), a required method's code under the scopes its carried contracts see
// (`xa-ref-hy-push-sig`). Walking a required method as plain code left its parameters and `result` out of scope, so a
// `(requires ...)` whose refined lambda's guard calls `len` passed a trait parameter `len` by, which the impl's carried
// copy then called.
func xaRefHyPushTrait(ms any, env any, tn any, stk any) any {
	if (pairp(ms) == nil) {
		return stk
	} else if alEqual(xaRefLow2(alHead(ms)), ":super") {
		return xaRefHyPushTrait(xaRefTail(2, ms), env, tn, stk)
	} else if alTruthy(xaRefReqMethodP(alHead(ms))) {
		return xaRefHyPushTrait(alTail(ms), env, tn, xaRefHyPushSig(alHead(ms), env, tn, stk))
	} else {
		return xaRefHyPushTrait(alTail(ms), env, tn, xaRefHyPushDecl(alHead(ms), env, tn, stk))
	}
}

// Pushes a required trait method's code under the scopes of the impls it is carried onto: inline parameter refinements,
// `requires` and `decreases` clauses under its parameters, its `->` return refinement and every `ensures` clause under
// the parameters plus `result`. A required method has no body: every form after its return type and capability clause
// is a contract clause.
func xaRefHyPushSig(m any, env any, tn any, stk any) any {
	penv := xaRefHyEnvAdd(nth(1, m), env)
	sp := xaRefSigParts(m)
	s1 := xaRefHyPushSpecs(nth(1, m), penv, tn, stk)
	return xaRefHyPushCtrs(nth(3, sp), penv, xaRefHyPushRet(nth(0, sp), penv, tn, nil, s1))
}

// Pushes the contract clauses of a required trait method: an `ensures` clause's predicates under `env` plus `result`, a
// `requires` or `decreases` clause's under `env`, and any other form as one node under `env`.
func xaRefHyPushCtrs(cs any, env any, stk any) any {
	if (pairp(cs) == nil) {
		return stk
	} else if (pairp(alHead(cs)) && alEqual(xaRefLow2(alHead(alHead(cs))), "ensures")) {
		return xaRefHyPushCtrs(
			alTail(cs),
			env,
			xaAirLCwTselfSeqAll(alTail(alHead(cs)), xaRefHyEnvPut("result", env), stk),
		)
	} else if (pairp(alHead(cs)) && alTruthy(xaStrIn(xaRefLow2(alHead(alHead(cs))), "requires", "decreases"))) {
		return xaRefHyPushCtrs(alTail(cs), env, xaAirLCwTselfSeqAll(alTail(alHead(cs)), env, stk))
	} else {
		return xaRefHyPushCtrs(alTail(cs), env, alCons(alCons(alHead(cs), env), stk))
	}
}

// Pushes the code of a `->` return annotation: each slot spec of a definition's multi-value `(values T0 T1 ...)` return
// and an inline spec's predicates read through any nullable `(? ...)` wrapper, an inline record's, record alias's,
// container's or container alias's element specs (`xa-ref-hy-push-spec`), under `env` plus `result`, which the
// synthesized `ensures` binds (`lam` nil), or under `env` alone for a lambda, whose guard binds `__xa_lrr`; and both
// halves of a two-element `(T pred)` return: `pred` under `env` plus `result` and the spec of `T`, which
// `xa-ref-rw-ret` and `xa-ref-lam-ret-pred` conjoin. A lambda's `-> (? (i64 q pred))` return was read as a `(T pred)`
// return, walking its spec as code without its binder, and a one-field `(record (:k T))` was too; a `(map K V)`,
// `(? (vec E))` or `(vec E N)` return, a `values` slot and the `T` of `-> ((i64 q ...) (> result 0))` were never walked,
// so a refined `let` nested there called a parameter `even-p` in every build.
func xaRefHyPushRet(rawret any, env any, tn any, lam any, stk any) any {
	uw := xaRefUnwrapOpt(rawret, 0)
	renv := func() any { if alTruthy(lam) { return env }; return xaRefHyEnvPut("result", env) }()
	if ((lam == nil) && alTruthy(xaRefValuesRetP(rawret))) {
		return xaRefHyPushLeaves(alTail(rawret), renv, tn, stk)
	} else if (alEqual(xaRefSpecKind(alHead(uw), tn, alTail(env)), 2) ||
		alTruthy(xaRecTypeP(alHead(uw))) ||
		(!(xaRefRecalName(alHead(uw), env, tn) == nil)) ||
		(!(xaRefCtralName(alHead(uw), env, tn) == nil)) ||
		(!(xaRefCtrElems(alHead(uw), tn) == nil))) {
		return xaRefHyPushSpec(alHead(uw), renv, tn, stk)
	} else if (alEqual(alTail(uw), 0) &&
		pairp(rawret) &&
		alTruthy(xaAsmProperListP(rawret)) &&
		alEqual(xaListLen(rawret), 2)) {
		return alCons(alCons(nth(1, rawret), xaRefHyEnvPut("result", env)), xaRefHyPushSpec(alHead(rawret), renv, tn, stk))
	} else {
		return stk
	}
}

// Pushes the predicates of an inline refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper
// as the desugaring reads it, under `env` plus its binder `b`, the `let` the desugaring wraps them in, and those of
// every field spec of an inline record under `env` (`xa-ref-rec-leaves`), where its record check runs, of the record
// a record alias names or the container a container alias names (`xa-ref-hy-push-recal`), or of every element and key
// spec of a container (`xa-ref-ctr-elems`); any other type annotation holds no code and pushes nothing. Stopping at
// `(? ...)` left a lambda parameter `(a (? (i64 q pred)))`'s predicate, and every refined lambda inside it, out of the
// check; stopping at a record left a nested `(let (((a Even) p)) ...)` in a typed `let` binder's `(record (:port (i64 p
// ...)))` free to call a local `even-p`, and stopping at a container alias did the same for its element specs.
func xaRefHyPushSpec(texpr any, env any, tn any, stk any) any {
	u := alHead(xaRefUnwrapOpt(texpr, 0))
	if alEqual(xaRefSpecKind(u, tn, alTail(env)), 2) {
		return xaAirLCwTselfSeqAll(alTail(alTail(u)), xaRefHyEnvPut(xaRefLow(nth(1, u)), env), stk)
	} else if alTruthy(xaRecTypeP(u)) {
		return xaRefHyPushLeaves(xaRefRecLeaves([]any{u}, nil), env, tn, stk)
	} else if ((!(xaRefRecalName(u, env, tn) == nil)) || (!(xaRefCtralName(u, env, tn) == nil))) {
		return xaRefHyPushRecal([]any{u}, nil, env, tn, stk, 0)
	} else if (!(xaRefCtrElems(u, tn) == nil)) {
		return xaRefHyPushLeaves(xaRefCtrElems(u, tn), env, tn, stk)
	} else {
		return stk
	}
}

// Lowercased name of the record alias `u` names, plain `Cfg` or applied `(Cfg i64)`, in the record alias table the
// desugaring passes along in `tn` (`xa-rec-refine-target`), or nil; a type parameter of the scope names no alias.
func xaRefRecalName(u any, env any, tn any) any {
	ratab := xaSbGetVal(" ?recalias", tn)
	h := func() any {
		if (symbolp(u) && (!(u == nil))) {
			return u
		} else if (pairp(u) &&
			alTruthy(xaAsmProperListP(u)) &&
			symbolp(alHead(u)) &&
			(!(alHead(u) == nil)) &&
			(xaRecTypeP(u) == nil)) {
			return alHead(u)
		} else {
			return nil
		}
	}()
	if ((h == nil) ||
		(ratab == nil) ||
		(!(xaSbHasP(xaRefLow(h), alTail(env)) == nil)) ||
		(xaRecRefineTarget(u, ratab) == nil)) {
		return nil
	} else {
		return xaRefLow(h)
	}
}

// Lowercased name of the container alias `u` names (`(type Vs (vec ...))`, chained or nullable, a key of the container
// alias table the desugaring passes along in `tn`), or nil; a type parameter of the scope names no alias.
func xaRefCtralName(u any, env any, tn any) any {
	ctab := xaSbGetVal(" ?ctralias", tn)
	if ((ctab == nil) ||
		(symbolp(u) == nil) ||
		(u == nil) ||
		(!(xaSbHasP(xaRefLow(u), alTail(env)) == nil)) ||
		(xaSbGetVal(xaRefLow(u), ctab) == nil)) {
		return nil
	} else {
		return xaRefLow(u)
	}
}

// Pushes the spec code of the record a record alias names or the container a container alias names, as
// `xa-ref-hy-push-spec` pushes an inline record's or container's: a binder typed with the alias has those specs checked
// at its own site, so each refined `let`, `bind` or `lambda` in them takes the hygiene and type-parameter checks there
// (`(let (((a Even) p)) ...)` in an alias's field spec called a parameter `even-p` of the definition whose binder the
// alias typed, in alien-eval). Nested inline records and container key and element types are read in turn
// (`xa-ref-type-kids`), so a spec inside `(:v (vec (i64 p ...)))` is walked too, and a record or container alias found
// there is expanded, each once (`seen`, at most 512 steps).
func xaRefHyPushRecal(todo any, seen any, env any, tn any, stk any, n any) any {
	if ((todo == nil) || (n > 512)) {
		return stk
	} else {
		u := alHead(xaRefUnwrapOpt(alHead(todo), 0))
		nm := xaRefRecalName(u, env, tn)
		cn := func() any { if (nm == nil) { return xaRefCtralName(u, env, tn) }; return nil }()
		al := func() any { if (nm == nil) { return cn }; return nm }()
		if ((!(nm == nil)) && (xaSbHasP(nm, seen) == nil)) {
			return xaRefHyPushRecal(
				xaAppendFast(
					xaRefRecLeaves([]any{xaRecRefineTarget(u, xaSbGetVal(" ?recalias", tn))}, nil),
					alTail(todo),
				),
				xaAvlPut(nm, true, seen),
				env,
				tn,
				stk,
				(n + 1),
			)
		} else if ((!(cn == nil)) && (xaSbHasP(cn, seen) == nil)) {
			return xaRefHyPushRecal(
				alCons(xaSbGetVal(cn, xaSbGetVal(" ?ctralias", tn)), alTail(todo)),
				xaAvlPut(cn, true, seen),
				env,
				tn,
				stk,
				(n + 1),
			)
		} else if (!(al == nil)) {
			return xaRefHyPushRecal(alTail(todo), seen, env, tn, stk, (n + 1))
		} else if alEqual(xaRefSpecKind(u, tn, alTail(env)), 2) {
			return xaRefHyPushRecal(
				alTail(todo),
				seen,
				env,
				tn,
				xaAirLCwTselfSeqAll(alTail(alTail(u)), xaRefHyEnvPut(xaRefLow(nth(1, u)), env), stk),
				(n + 1),
			)
		} else {
			return xaRefHyPushRecal(xaAppendFast(xaRefTypeKids(u, tn), alTail(todo)), seen, env, tn, stk, (n + 1))
		}
	}
}

// `xa-ref-hy-push-spec` over the field types of a record (`xa-ref-rec-leaves`), none of them a record.
func xaRefHyPushLeaves(ts any, env any, tn any, stk any) any {
	if (ts == nil) {
		return stk
	} else {
		return xaRefHyPushLeaves(alTail(ts), env, tn, xaRefHyPushSpec(alHead(ts), env, tn, stk))
	}
}

// Pushes the inline refinements of a parameter or field spec list under `env`: each type annotation's spec
// predicates (`xa-ref-hy-push-spec`) and each `(x T pred)` predicate slot.
func xaRefHyPushSpecs(ps any, env any, tn any, stk any) any {
	if (pairp(ps) == nil) {
		return stk
	} else if (pairp(alHead(ps)) && pairp(alTail(alHead(ps)))) {
		return xaRefHyPushSpecs(
			alTail(ps),
			env,
			tn,
			xaAirLCwTselfSeqAll(
				alTail(alTail(alHead(ps))),
				env,
				xaRefHyPushSpec(nth(1, alHead(ps)), env, tn, stk),
			),
		)
	} else {
		return xaRefHyPushSpecs(alTail(ps), env, tn, stk)
	}
}

// Pushes a `struct` or ADT variant's field specs under the scope its generated helpers check them in: every field
// name (the constructor's parameters) and `result` (the accessor's `ensures`), on top of `env`.
func xaRefHyPushFields(fs any, env any, tn any, stk any) any {
	return xaRefHyPushSpecs(fs, xaRefHyEnvPut("result", xaRefHyEnvAdd(fs, env)), tn, stk)
}

// Pushes the field specs of every `data` variant, each variant under its own field names (`xa-ref-hy-push-fields`).
func xaRefHyPushVars(vs any, env any, tn any, stk any) any {
	if (pairp(vs) == nil) {
		return stk
	} else if pairp(alHead(vs)) {
		return xaRefHyPushVars(alTail(vs), env, tn, xaRefHyPushFields(alTail(alHead(vs)), env, tn, stk))
	} else {
		return xaRefHyPushVars(alTail(vs), env, tn, stk)
	}
}

// The list after the first `k` elements of `x`, or nil when `x` is shorter or dotted before that point.
func xaRefTail(k any, x any) any {
	if alEqual(k, 0) {
		return x
	} else if pairp(x) {
		return xaRefTail((k - 1), alTail(x))
	} else {
		return nil
	}
}

// Pushes the initializers of a `let` / `par-let` binding list under the outer scope.
func xaRefHyPushInits(bs any, env any, stk any) any {
	if (pairp(bs) == nil) {
		return stk
	} else if pairp(alHead(bs)) {
		return xaRefHyPushInits(alTail(bs), env, xaAirLCwTselfSeqAll(alTail(alHead(bs)), env, stk))
	} else {
		return xaRefHyPushInits(alTail(bs), env, stk)
	}
}

// Pushes each `let*` initializer under the binders before it, then the body under all of them.
func xaRefHyPushSeq(bs any, env any, body any, stk any) any {
	if (pairp(bs) == nil) {
		return xaAirLCwTselfSeqAll(body, env, stk)
	} else {
		return xaRefHyPushSeq(
			alTail(bs),
			xaRefHyEnvAdd([]any{alHead(bs)}, env),
			body,
			func() any { if pairp(alHead(bs)) { return xaAirLCwTselfSeqAll(alTail(alHead(bs)), env, stk) }; return stk }(),
		)
	}
}

// Pushes code inside pattern slots (`("D" expr)` defaults and `("T" texpr)` type specs) under outer hygiene scope `env`.
func xaRefHyPushPatSlots(slots any, env any, tn any, stk any) any {
	if (slots == nil) {
		return stk
	} else {
		s := alHead(slots)
		return xaRefHyPushPatSlots(
			alTail(slots),
			env,
			tn,
			func() any {
				if alEqual(alHead(s), "D") {
					return alCons(alCons(nth(1, s), env), stk)
				} else if alEqual(alHead(s), "T") {
					return xaRefHyPushSpec(nth(1, s), env, tn, stk)
				} else {
					return stk
				}
			}(),
		)
	}
}

// Pushes record default expressions and inline type-pattern specs of `pat` under outer hygiene scope `env`.
func xaRefHyPushPatCode(pat any, env any, tn any, stk any) any {
	if (xaMpatPslotsP(pat) == nil) {
		return stk
	} else {
		return xaRefHyPushPatSlots(xaMpatPslots(pat), env, tn, stk)
	}
}

// Pushes `match` / `recv-match` clauses: pattern default/spec code under `env`, guard and body under the variables
// the pattern binds, and an `(:after ms)` timeout clause under the outer scope.
func xaRefHyPushCls(cls any, env any, tn any, stk any) any {
	if (pairp(cls) == nil) {
		return stk
	} else if (pairp(alHead(cls)) == nil) {
		return xaRefHyPushCls(alTail(cls), env, tn, stk)
	} else if alTruthy(xaRefRecvAfterP(alHead(alHead(cls)))) {
		return xaRefHyPushCls(alTail(cls), env, tn, xaAirLCwTselfSeqAll(alHead(cls), env, stk))
	} else {
		return xaRefHyPushCls(
			alTail(cls),
			env,
			tn,
			xaRefHyPushPatCode(
				alHead(alHead(cls)),
				env,
				tn,
				xaAirLCwTselfSeqAll(
					alTail(alHead(cls)),
					alCons(xaRefClauseBinds(alHead(alHead(cls)), tn, alHead(env)), alTail(env)),
					stk,
				),
			),
		)
	}
}

// Peels outer nullable `(? ...)` wrappers off `rawt`, returning `(inner . depth)` tail-recursively.
func xaRefUnwrapOpt(rawt any, depth any) any {
	if (pairp(rawt) &&
		alTruthy(xaAsmProperListP(rawt)) &&
		alEqual(xaListLen(rawt), 2) &&
		symbolp(alHead(rawt)) &&
		alEqual(xaRefLow(alHead(rawt)), "?")) {
		return xaRefUnwrapOpt(nth(1, rawt), (depth + 1))
	} else {
		return alCons(rawt, depth)
	}
}

// Re-applies `depth` nullable `(? ...)` type wrappers around `base` tail-recursively.
func xaRefRewrapOpt(base any, depth any) any {
	if (depth <= 0) {
		return base
	} else {
		return xaRefRewrapOpt([]any{alSym("?"), base}, (depth - 1))
	}
}

// Splits a non-nullable type annotation into `(base-type . predicate-for-target)`, handling a refined alias
// name, an inline refinement spec, an inline spec stacked on a refined alias, and a container annotation or
// container alias whose element types are refined (`xa-ref-ctr-type-pred`, `xa-ref-ctr-alias-pred`); nil when
// unrefined. A name in the scope's generic type parameters `tpset` is that parameter, never a refined or container
// alias of the same spelling.
func xaRefTypePredBase(rawt any, to any, rtab any, tnames any, tpset any, ctx any) any {
	if (!(xaRefRecalTgt(rawt, xaSbGetVal(" ?recalias", rtab), tpset) == nil)) {
		return xaRecRefinePred(rawt, to, rtab, tnames, tpset, ctx, xaSbGetVal(" ?recalias", rtab))
	} else if (symbolp(rawt) && (!(rawt == nil))) {
		p := xaRefAliasPredTp(xaRefLow(rawt), to, rtab, tpset)
		if (!(p == nil)) {
			return alCons(rawt, p)
		} else if (!(xaSbHasP(xaRefLow(rawt), tpset) == nil)) {
			return nil
		} else {
			return xaRefCtrAliasPred(rawt, to, rtab, tnames, tpset, ctx)
		}
	} else if (!(xaRefCtrParts(rawt, tnames) == nil)) {
		return xaRefCtrTypePred(rawt, to, rtab, tnames, tpset, ctx)
	} else {
		kind := xaRefSpecKind(rawt, tnames, tpset)
		_chk := xaRefChkSpec(kind, rawt, ctx)
		if (!(alEqual(kind, 2))) {
			return nil
		} else {
			base := alHead(rawt)
			inner := xaRefBindPred(xaVecnConjList(alTail(alTail(rawt))), nth(1, rawt), to)
			outer := func() any { if symbolp(base) { return xaRefAliasPredTp(xaRefLow(base), to, rtab, tpset) }; return nil }()
			return alCons(base, xaRefConj(outer, inner))
		}
	}
}

// Splits a type annotation into `(base-type . predicate-for-target)`, including nullable `(? T)` wrappers
// whose predicate is guarded by `(if (null to) t <pred>)`; nil when unrefined.
func xaRefTypePred(rawt any, to any, rtab any, tnames any, tpset any, ctx any) any {
	uw := xaRefUnwrapOpt(rawt, 0)
	r := xaRefTypePredBase(alHead(uw), to, rtab, tnames, tpset, ctx)
	if (r == nil) {
		return nil
	} else if (alTail(uw) > 0) {
		return alCons(xaRefRewrapOpt(alHead(r), alTail(uw)), []any{alSym("if"), []any{alSym("null"), to}, true, alTail(r)})
	} else {
		return r
	}
}

// Rewrites one `(x T)` / `(x T pred)` binder spec so a refined type contributes its predicate to the inline
// refinement slot; every other shape is kept verbatim for the existing parameter validation.
func xaRefRwBinder(p any, rtab any, tnames any, tpset any, ctx any) any {
	if ((pairp(p) == nil) ||
		(xaAsmProperListP(p) == nil) ||
		(symbolp(alHead(p)) == nil) ||
		(pairp(alTail(p)) == nil) ||
		(xaListLen(p) > 3) ||
		alTruthy(xaNtNtuP(nth(1, p))) ||
		alTruthy(xaNtNtbP(nth(1, p)))) {
		return p
	} else {
		nm := alHead(p)
		old := func() any { if pairp(alTail(alTail(p))) { return nth(2, p) }; return nil }()
		ntb := xaNtMarkerP(nth(1, p))
		r := xaRefTypePred(
			func() any { if alTruthy(ntb) { return nth(1, nth(1, p)) }; return nth(1, p) }(),
			nm,
			rtab,
			tnames,
			tpset,
			ctx,
		)
		if (r == nil) {
			return p
		} else if alTruthy(ntb) {
			return []any{nm, []any{alSym("__xa_ntbase"), alHead(r)}, xaRefConj(alTail(r), old)}
		} else {
			return []any{nm, alHead(r), xaRefConj(alTail(r), old)}
		}
	}
}

// Rewrites every parameter or field spec of a list, keeping an improper tail or `&rest` marker verbatim.
func xaRefRwBinders(ps any, rtab any, tnames any, tpset any, ctx any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if (pairp(ps) == nil) {
		return xaRevPrepend(acc, ps)
	} else {
		return xaRefRwBinders(
			alTail(ps),
			rtab,
			tnames,
			tpset,
			ctx,
			alCons(xaRefRwBinder(alHead(ps), rtab, tnames, tpset, ctx), acc),
		)
	}
}

// Rewrites a `->` return annotation so a refined return type (including nullable `(? Port)` and a container alias)
// becomes the `(T pred)` refinement the contract lowering already turns into an `ensures` over `result`; a generic
// type parameter of `tpset` stays as written. A two-element `(T p0)` over a refined `T` conjoins `T`'s predicate only
// when `p0` can be a predicate (`xa-ref-ret-pred-form-p`).
func xaRefRwRet(rawret any, rtab any, tnames any, tpset any, ctx any) any {
	if (alTruthy(xaNtNtuP(rawret)) || alTruthy(xaNtNtbP(rawret))) {
		return rawret
	} else if (symbolp(rawret) && (!(rawret == nil))) {
		p := alOr(
			xaRefAliasPredTp(xaRefLow(rawret), alSym("result"), rtab, tpset),
			func() any {
				return alOr(
					alTail(xaRecRefinePred(
						rawret,
						alSym("result"),
						rtab,
						tnames,
						tpset,
						ctx,
						xaSbGetVal(" ?recalias", rtab),
					)),
					func() any {
						return func() any { if (!(xaSbHasP(xaRefLow(rawret), tpset) == nil)) { return nil }; return alTail(xaRefCtrAliasPred(rawret, alSym("result"), rtab, tnames, tpset, ctx)) }()
					},
				)
			},
		)
		if (p == nil) {
			return rawret
		} else {
			return []any{rawret, p}
		}
	} else if (pairp(rawret) &&
		alTruthy(xaAsmProperListP(rawret)) &&
		alEqual(xaListLen(rawret), 2) &&
		alTruthy(xaRefRetPredFormP(nth(1, rawret), tnames, tpset))) {
		r := xaRefTypePred(alHead(rawret), alSym("result"), rtab, tnames, tpset, ctx)
		if (r == nil) {
			return xaRefRwRetSpec(rawret, rtab, tnames, tpset, ctx)
		} else {
			return []any{alHead(r), xaRefConj(alTail(r), nth(1, rawret))}
		}
	} else {
		return xaRefRwRetSpec(rawret, rtab, tnames, tpset, ctx)
	}
}

// True when the second element `p0` of a two-element `(T p0)` return can be its predicate: a call form, or the bare
// symbol `result` unless a 0-arity type or a type parameter of that name hides it, exactly what alien-eval's
// `xae-split-ret-refinement-tp` accepts (a parameterized `(Result a e)`, as `lib/result.aln` declares, stands as no
// type argument, so it hides nothing). Any other atom, and a quoted datum `'foo` (a singleton type, never a
// predicate), leaves `(Port i64)`, `(Port "hello")`, `(Port x)` or `(Port 'foo)` the type application it spells,
// which the type checks reject; conjoined, `(and pred i64)` passed as a predicate, so the ill-formed type compiled
// and ran at every tier while alien-eval, alien-verify and alien-lean refused it.
func xaRefRetPredFormP(p0 any, tnames any, tpset any) any {
	return ((pairp(p0) && (xaSymTypeQuoteP(p0) == nil)) ||
		(symbolp(p0) &&
			(!(p0 == nil)) &&
			alEqual(xaRefLow(p0), "result") &&
			(xaSbHasP("result", tpset) == nil) &&
			(!(alEqual(xaSbGetVal("result", tnames), 0)))))
}

// Return-position half of `xa-ref-type-pred`: rewrites an inline refinement spec in a `->` annotation.
func xaRefRwRetSpec(rawret any, rtab any, tnames any, tpset any, ctx any) any {
	r := xaRefTypePred(rawret, alSym("result"), rtab, tnames, tpset, ctx)
	if (r == nil) {
		return rawret
	} else {
		return []any{alHead(r), alTail(r)}
	}
}

// Rewrites each slot of a `-> (values T0 T1 ...)` return type into `(base-values . ensures-forms)`, binding
// slot `idx` to `result` / `__xa_cr<idx>` to match `xa-contract-result-names`.
func xaRefRwValuesSlots(slots any, idx any, rtab any, tnames any, tpset any, ctx any, bacc any, eacc any) any {
	if (pairp(slots) == nil) {
		return alCons(alCons(alSym("values"), reverse(bacc)), reverse(eacc))
	} else {
		rsym := func() any { if alEqual(idx, 0) { return alSym("result") }; return alSym(alCat("__xa_cr", alStr(idx))) }()
		r := xaRefTypePred(alHead(slots), rsym, rtab, tnames, tpset, ctx)
		if (r == nil) {
			return xaRefRwValuesSlots(
				alTail(slots),
				(idx + 1),
				rtab,
				tnames,
				tpset,
				ctx,
				alCons(alHead(slots), bacc),
				eacc,
			)
		} else {
			return xaRefRwValuesSlots(
				alTail(slots),
				(idx + 1),
				rtab,
				tnames,
				tpset,
				ctx,
				alCons(alHead(r), bacc),
				alCons([]any{alSym("ensures"), alTail(r)}, eacc),
			)
		}
	}
}

// True when `rawret` is a multi-value `(values T0 ...)` return annotation.
func xaRefValuesRetP(rawret any) any {
	return alAnd(
		pairp(rawret),
		func() any {
			return alAnd(
				xaAsmProperListP(rawret),
				func() any {
					return ((xaListLen(rawret) >= 2) &&
						symbolp(alHead(rawret)) &&
						alEqual(xaRefLow(alHead(rawret)), "values"))
				},
			)
		},
	)
}

// Rewrites one `def` / `def-` / `defun` / `defun-local`: parameter refinements and the return refinement
// (including `(? Port)` and multi-value `(values Port ...)` slots), leaving capabilities intact, and wraps the body's
// writes into refined containers with their element checks (`xa-ref-wr-body`). Its generic type parameters are never
// aliases.
func xaRefRwDef(f any, rtab any, tnames any) any {
	hdr := nth(1, f)
	tps := func() any { if pairp(hdr) { return nth(2, xaParseFnHdr(hdr, "Function error")) }; return nil }()
	tpset := xaStrListToAvl(tps, nil)
	ctx := alCat(xaRefLow(alHead(f)), alCat(" ", alStr(xaDefHdrName(hdr))))
	sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
	_hy := xaRefHyChkDef(nth(2, f), sig, rtab, tnames, tpset, ctx)
	nps := xaRefRwBinders(nth(2, f), rtab, tnames, tpset, ctx, nil)
	hasret := nth(0, sig)
	rawret := func() any { if alTruthy(hasret) { return nth(1, sig) }; return nil }()
	isvals := alAnd(hasret, func() any { return xaRefValuesRetP(rawret) })
	vr := func() any { if alTruthy(isvals) { return xaRefRwValuesSlots(alTail(rawret), 0, rtab, tnames, tpset, ctx, nil, nil) }; return nil }()
	nret := func() any {
		if alTruthy(isvals) {
			return alHead(vr)
		} else if alTruthy(hasret) {
			return xaRefRwRet(rawret, rtab, tnames, tpset, ctx)
		} else {
			return nil
		}
	}()
	wbody := xaRefWrBody(nth(4, sig), nth(2, f), rtab, tnames, tpset, ctx)
	body := func() any { if (alTruthy(isvals) && (!(alTail(vr) == nil))) { return xaAppendFast(alTail(vr), wbody) }; return wbody }()
	withcap := func() any { if alTruthy(nth(2, sig)) { return alCons(nth(3, sig), body) }; return body }()
	nrest := func() any { if alTruthy(hasret) { return alCons(alSym("->"), alCons(nret, withcap)) }; return withcap }()
	return alCons(alHead(f), alCons(hdr, alCons(nps, nrest)))
}

// Auto-promotes bare-symbol field specs naming a 0-arity declared type, in-scope value type parameter, or
// nullary builtin value type before refinement hygiene and binder rewriting, preserving improper tails verbatim.
func xaRefPromoteFields(fs any, tnames any, tpset any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else if (!pairp(fs)) {
		return xaRevPrepend(acc, fs)
	} else {
		sp := alHead(fs)
		bare := (symbolp(sp) && (!(sp == nil)) && (!(alEq(sp, true))))
		if (bare == nil) {
			return xaRefPromoteFields(alTail(fs), tnames, tpset, alCons(sp, acc))
		} else {
			fnm := xaRefLow(sp)
			ar := xaSbGetVal(fnm, tnames)
			prom := func() any {
				if numberp(ar) {
					return alEqual(ar, 0)
				} else if ((!(xaSbHasP(fnm, tpset) == nil)) && (alLen(fnm) > 0) && (!(alEqual(alAt(fnm, 0), 33)))) {
					return true
				} else {
					return xaMacPromotableBuiltinP(fnm)
				}
			}()
			return xaRefPromoteFields(
				alTail(fs),
				tnames,
				tpset,
				alCons(func() any { if alTruthy(prom) { return []any{alSym(fnm), sp} }; return sp }(), acc),
			)
		}
	}
}

// Rewrites a `struct` / `defstruct` declaration's field specs, giving every refined field the third-element
// predicate the generated constructor, updater and accessor read. The old grouped field list
// `(defstruct Rec ((len i64) (name Str)))` is spliced into one spec per field first, as module expansion does, so
// its refined fields are neither skipped nor left unchecked for hygiene.
func xaRefRwStruct(f any, rtab any, tnames any) any {
	hdr := nth(1, f)
	tpset := xaRefHdrTpset(hdr)
	ctx := alCat("struct ", nth(0, xaParseTypeHdr(hdr, "Struct error")))
	fs0 := func() any { if alTruthy(xaRefStructGroupedP(f, tnames, tpset)) { return nth(2, f) }; return alTail(alTail(f)) }()
	fs := xaRefPromoteFields(fs0, tnames, tpset, nil)
	_hy := xaRefHyChkFields(fs, rtab, tnames, tpset, ctx)
	return alCons(alHead(f), alCons(hdr, xaRefRwBinders(fs, rtab, tnames, tpset, ctx, nil)))
}

// True for the grouped field-list syntax, decided exactly as `xa-mac-struct-fields-in-with` unwraps it, with the
// unit's declared type names standing in for the struct table: one field element that is not itself a field spec.
func xaRefStructGroupedP(f any, tnames any, tpset any) any {
	r2 := alTail(alTail(f))
	return alAnd(
		pairp(r2),
		func() any {
			return alAnd(
				(alTail(r2) == nil),
				func() any {
					return alAnd(
						pairp(alHead(r2)),
						func() any {
							return func() any {
								f0 := alHead(r2)
								return (alAnd(
									symbolp(alHead(f0)),
									func() any {
										return alAnd(
											pairp(alTail(f0)),
											func() any {
												return alAnd(
													xaRefFieldTailOkP(alTail(alTail(f0))),
													func() any {
														return xaRefFieldTexprP(nth(1, f0), tnames, tpset)
													},
												)
											},
										)
									},
								) == nil)
							}()
						},
					)
				},
			)
		},
	)
}

// `xa-mac-field-texpr-p-in` over the unit's declared type names: a type expression, a symbol-headed list, a
// qualified name or a declared type name.
func xaRefFieldTexprP(texpr any, tnames any, tpset any) any {
	if alTruthy(xaIsTypeExprLoop([]any{alCons(texpr, nil)}, nil, nil, tpset, nil, true)) {
		return true
	} else if (pairp(texpr) && alTruthy(xaAsmProperListP(texpr)) && symbolp(alHead(texpr))) {
		return true
	} else if symbolp(texpr) {
		nm := xaRefLow(texpr)
		return ((stringFind(nm, "/", 0) >= 0) || (!(xaSbHasP(nm, tnames) == nil)))
	} else {
		return nil
	}
}

// Rewrites one ADT variant's field specs; a bare variant symbol and an improper variant tail pass through.
func xaRefRwVariant(v any, rtab any, tnames any, tpset any, ctx any) any {
	if (pairp(v) == nil) {
		return v
	} else {
		fs := xaRefPromoteFields(alTail(v), tnames, tpset, nil)
		_hy := xaRefHyChkFields(fs, rtab, tnames, tpset, ctx)
		return alCons(alHead(v), xaRefRwBinders(fs, rtab, tnames, tpset, ctx, nil))
	}
}

// Rewrites every variant of a `data` declaration.
func xaRefRwVars(vs any, rtab any, tnames any, tpset any, ctx any, acc any) any {
	if (vs == nil) {
		return reverse(acc)
	} else if (pairp(vs) == nil) {
		return xaRevPrepend(acc, vs)
	} else {
		return xaRefRwVars(
			alTail(vs),
			rtab,
			tnames,
			tpset,
			ctx,
			alCons(xaRefRwVariant(alHead(vs), rtab, tnames, tpset, ctx), acc),
		)
	}
}

// Rewrites a `data` declaration's variant field specs so ADT constructors inherit their field invariants.
func xaRefRwData(f any, rtab any, tnames any) any {
	hdr := nth(1, f)
	tpset := xaRefHdrTpset(hdr)
	ctx := alCat("data ", nth(0, xaParseTypeHdr(hdr, "Data error")))
	return alCons(alHead(f), alCons(hdr, xaRefRwVars(alTail(alTail(f)), rtab, tnames, tpset, ctx, nil)))
}

// Replaces a refined `(type Name (Base b pred ...))` declaration with the plain `(type Name Base)` alias the
// existing expander validates and expands; the predicate lives on in the refinement table. A record-valued alias
// keeps its record with inline field refinements stripped (`xa-rec-strip-ref`); the record alias table holds them.
func xaRefRwTypeForm(f any, tnames any) any {
	if ((xaAsmProperListP(f) == nil) || (!(alEqual(xaListLen(f), 3)))) {
		return f
	} else {
		hdr := nth(1, f)
		tgt := nth(2, f)
		tpset := xaRefHdrTpset(hdr)
		kind := xaRefSpecKind(tgt, tnames, tpset)
		if alEqual(kind, 2) {
			return []any{alHead(f), hdr, alHead(tgt)}
		} else if (alTruthy(xaRecTypeP(tgt)) || (!(xaRefCtrParts(tgt, tnames) == nil))) {
			return []any{alHead(f), hdr, xaRecStripRef(tgt, tnames, tpset)}
		} else {
			return f
		}
	}
}

// Builds the always-on parameter check a refined `lambda` binder lowers to. A lambda already validates its
// declared parameter types at run time, so its refinement is checked the same way rather than being skipped.
func xaRefLamGuard(nm any, pred any) any {
	return []any{
		alSym("if"),
		pred,
		nil,
		[]any{
			alSym("__xa_b_error"),
			alCat("Type error: lambda parameter ", alCat(alStr(nm), " failed refinement check")),
		},
	}
}

// Collects the guard statements of a refined lambda parameter list and the de-refined parameter list itself,
// returning `(params . guards)`. `tps` are the generic type parameters enclosing the lambda. The reserved element
// binder of a generated element-check lambda is kept as is: its predicate is the lambda's whole body already.
func xaRefLamParams(ps any, rtab any, tnames any, tps any, pacc any, gacc any) any {
	if (ps == nil) {
		return alCons(reverse(pacc), reverse(gacc))
	} else if (pairp(ps) == nil) {
		return alCons(xaRevPrepend(pacc, ps), reverse(gacc))
	} else if (pairp(alHead(ps)) && alEq(alHead(alHead(ps)), xaRefElVar())) {
		return xaRefLamParams(alTail(ps), rtab, tnames, tps, alCons(alHead(ps), pacc), gacc)
	} else {
		p := alHead(ps)
		np := xaRefRwBinder(p, rtab, tnames, tps, "lambda")
		if ((pairp(np) == nil) || (pairp(alTail(np)) == nil) || (pairp(alTail(alTail(np))) == nil)) {
			return xaRefLamParams(alTail(ps), rtab, tnames, tps, alCons(p, pacc), gacc)
		} else {
			return xaRefLamParams(
				alTail(ps),
				rtab,
				tnames,
				tps,
				alCons([]any{alHead(np), nth(1, np)}, pacc),
				alCons(xaRefLamGuard(alHead(np), nth(2, np)), gacc),
			)
		}
	}
}

// True for a plausible `lambda` parameter list: every entry is a bare symbol or a `(name T [pred])` spec. It
// keeps a `case` clause keyed on the bare symbol `lambda` from being rewritten as a lambda form.
func xaRefLamPlistP(ps any) any {
	if (ps == nil) {
		return true
	} else if (pairp(ps) == nil) {
		return nil
	} else if (symbolp(alHead(ps)) && (!(alHead(ps) == nil))) {
		return xaRefLamPlistP(alTail(ps))
	} else if (pairp(alHead(ps)) &&
		alTruthy(xaAsmProperListP(alHead(ps))) &&
		symbolp(alHead(alHead(ps))) &&
		(!(alHead(alHead(ps)) == nil)) &&
		pairp(alTail(alHead(ps))) &&
		(xaListLen(alHead(ps)) <= 3)) {
		return xaRefLamPlistP(alTail(ps))
	} else {
		return nil
	}
}

// True when `x` is a `lambda` form whose parameter list may carry a refined binder. A null parameter list
// counts: `(lambda () -> Port 0)` carries no refined binder but still declares a refined RETURN, and
// rejecting the form here left that return unenforced.
func xaRefLamFormP(x any) any {
	return alAnd(
		pairp(x),
		func() any {
			return alAnd(
				symbolp(alHead(x)),
				func() any {
					return alAnd(
						alEqual(xaRefLow(alHead(x)), "lambda"),
						func() any {
							return alAnd(
								pairp(alTail(x)),
								func() any {
									return alOr(
										(nth(1, x) == nil),
										func() any {
											return alAnd(pairp(nth(1, x)), func() any { return xaRefLamPlistP(nth(1, x)) })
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

// Wraps a refined `lambda` return in its always-on check, mirroring how a lambda already validates its
// declared return type at run time.
func xaRefLamRetGuard(body any, pred any) any {
	return []any{
		alSym("let"),
		[]any{[]any{alSym("__xa_lrr"), xaMacMkProgn(body)}},
		[]any{
			alSym("if"),
			pred,
			alSym("__xa_lrr"),
			[]any{alSym("__xa_b_error"), "Type error: lambda return failed refinement check"},
		},
	}
}

// Base type and predicate of a `lambda` return annotation. Besides the inline spec `xa-ref-type-pred`
// reads, it accepts the two-element `(T pred)` form a `def` return already accepts (`T` a refined alias, a
// container alias or a refined container), so `-> (Port (>= result 80))` enforces the alias range and the inline
// bound together instead of dropping both. The inline predicate names its value `result`, exactly as on a `def`, and
// must be predicate-shaped (`xa-ref-ret-pred-form-p`): `-> (Port "hello")` stays the ill-formed type it spells.
func xaRefLamRetPred(rawret any, rtab any, tnames any, tps any) any {
	r := xaRefTypePred(rawret, alSym("__xa_lrr"), rtab, tnames, tps, "lambda")
	if (!(r == nil)) {
		return r
	} else if (alAnd(
		pairp(rawret),
		func() any {
			return alAnd(
				xaAsmProperListP(rawret),
				func() any {
					return alAnd(
						alEqual(xaListLen(rawret), 2),
						func() any {
							return alAnd(
								(!(alHead(rawret) == nil)),
								func() any {
									return xaRefRetPredFormP(nth(1, rawret), tnames, tps)
								},
							)
						},
					)
				},
			)
		},
	) == nil) {
		return nil
	} else {
		r2 := xaRefTypePred(alHead(rawret), alSym("__xa_lrr"), rtab, tnames, tps, "lambda")
		if (r2 == nil) {
			return nil
		} else {
			return alCons(alHead(r2), xaRefConj(alTail(r2), xaRefBindPred(nth(1, rawret), alSym("result"), alSym("__xa_lrr"))))
		}
	}
}

// Rewrites one `lambda`: strips refinements off its parameters and its return type and attaches their run-time
// checks, leaving the capability annotation in place.
func xaRefRwLam(x any, rtab any, tnames any, tps any) any {
	r := xaRefLamParams(nth(1, x), rtab, tnames, tps, nil, nil)
	gs := alTail(r)
	sig := xaSplitDefunSig(alTail(alTail(x)))
	rr := func() any { if alTruthy(nth(0, sig)) { return xaRefLamRetPred(nth(1, sig), rtab, tnames, tps) }; return nil }()
	if ((gs == nil) && (rr == nil)) {
		return x
	} else {
		body0 := func() any { if (rr == nil) { return nth(4, sig) }; return []any{xaRefLamRetGuard(nth(4, sig), alTail(rr))} }()
		body := xaAppendFast(gs, body0)
		withcap := func() any { if alTruthy(nth(2, sig)) { return alCons(nth(3, sig), body) }; return body }()
		rett := func() any { if (rr == nil) { return nth(1, sig) }; return alHead(rr) }()
		tail := func() any { if alTruthy(nth(0, sig)) { return alCons(alSym("->"), alCons(rett, withcap)) }; return withcap }()
		return alCons(alHead(x), alCons(alHead(r), tail))
	}
}

// Builds one contract-assertion marker for a refined `let`/`let*`/`bind` binder, lowered to an `if`/`__xa_contract_fail`
// check under `--check-contracts` and erased to `nil` otherwise.
func xaRefMkAssert(pred any, who any, nm any) any {
	return []any{
		alSym("__xa_contract_assert"),
		pred,
		alCat("Contract violation: ", alCat(who, alCat(" binder ", alCat(alStr(nm), " failed refinement check")))),
	}
}

// Rewrites one parallel `let`/`par-let` binding list, checking each refined binding inside its own initializer
// expression `(let (((nm Base) init)) (__xa_contract_assert ...) nm)` so parallel sibling bindings cannot
// capture top-level function calls in the refinement predicate. Returns `(rewritten-bnds . changed-p)`.
func xaRefRwLetBnds(bnds any, who any, rtab any, tnames any, tps any, bacc any, chg any) any {
	if (pairp(bnds) == nil) {
		return alCons(reverse(bacc), chg)
	} else {
		b := alHead(bnds)
		if (pairp(b) &&
			alTruthy(xaAsmProperListP(b)) &&
			alEqual(xaListLen(b), 2) &&
			pairp(alHead(b)) &&
			alTruthy(xaAsmProperListP(alHead(b))) &&
			alEqual(xaListLen(alHead(b)), 2) &&
			symbolp(alHead(alHead(b))) &&
			(!(alHead(alHead(b)) == nil))) {
			nm := alHead(alHead(b))
			r := xaRefTypePred(nth(1, alHead(b)), nm, rtab, tnames, tps, who)
			if (r == nil) {
				return xaRefRwLetBnds(alTail(bnds), who, rtab, tnames, tps, alCons(b, bacc), chg)
			} else {
				wrapped := []any{
					alSym("let"),
					[]any{[]any{[]any{nm, alHead(r)}, nth(1, b)}},
					xaRefMkAssert(alTail(r), who, nm),
					nm,
				}
				return xaRefRwLetBnds(
					alTail(bnds),
					who,
					rtab,
					tnames,
					tps,
					alCons([]any{[]any{nm, alHead(r)}, wrapped}, bacc),
					true,
				)
			}
		} else {
			return xaRefRwLetBnds(alTail(bnds), who, rtab, tnames, tps, alCons(b, bacc), chg)
		}
	}
}

// Wraps sequential `let*` bindings from right to left so each refined binder's assertion runs immediately after
// its own binding, before any subsequent initializer can read it.
func xaRefFoldLetstar(rbnds any, body any, rtab any, tnames any, tps any) any {
	if (rbnds == nil) {
		return body
	} else {
		b := alHead(rbnds)
		g := func() any {
			if (pairp(b) &&
				alTruthy(xaAsmProperListP(b)) &&
				alEqual(xaListLen(b), 2) &&
				pairp(alHead(b)) &&
				alTruthy(xaAsmProperListP(alHead(b))) &&
				alEqual(xaListLen(alHead(b)), 2) &&
				symbolp(alHead(alHead(b))) &&
				(!(alHead(alHead(b)) == nil))) {
				nm := alHead(alHead(b))
				r := xaRefTypePred(nth(1, alHead(b)), nm, rtab, tnames, tps, "let*")
				if (r == nil) {
					return nil
				} else {
					return alCons([]any{[]any{nm, alHead(r)}, nth(1, b)}, xaRefMkAssert(alTail(r), "let*", nm))
				}
			} else {
				return nil
			}
		}()
		nb := func() any { if (g == nil) { return b }; return alHead(g) }()
		nbody := func() any { if (g == nil) { return []any{alCons(alSym("let"), alCons([]any{nb}, body))} }; return []any{alCons(alSym("let"), alCons([]any{nb}, alCons(alTail(g), body)))} }()
		return xaRefFoldLetstar(alTail(rbnds), nbody, rtab, tnames, tps)
	}
}

// Rewrites a `let`, `let*`, or `par-let` form whose typed binders carry refinements, leaving unrefined forms verbatim.
func xaRefRwLetForm(node any, hn any, rtab any, tnames any, tps any) any {
	if ((xaAsmProperListP(node) == nil) ||
		(xaListLen(node) < 3) ||
		(pairp(nth(1, node)) == nil) ||
		(xaAsmProperListP(nth(1, node)) == nil)) {
		return node
	} else {
		r := xaRefRwLetBnds(nth(1, node), hn, rtab, tnames, tps, nil, nil)
		if (alTail(r) == nil) {
			return node
		} else if alEqual(hn, "let*") {
			return alHead(xaRefFoldLetstar(reverse(nth(1, node)), alTail(alTail(node)), rtab, tnames, tps))
		} else {
			return alCons(alHead(node), alCons(alHead(r), alTail(alTail(node))))
		}
	}
}

// Rewrites a `bind`/`mv-let` binder list, returning `(rewritten-vars . guards)`.
func xaRefRwBindVars(vars any, who any, rtab any, tnames any, tps any, vacc any, gacc any) any {
	if (pairp(vars) == nil) {
		return alCons(reverse(vacc), reverse(gacc))
	} else {
		v := alHead(vars)
		if (pairp(v) &&
			alTruthy(xaAsmProperListP(v)) &&
			alEqual(xaListLen(v), 2) &&
			symbolp(alHead(v)) &&
			(!(alHead(v) == nil))) {
			nm := alHead(v)
			r := xaRefTypePred(nth(1, v), nm, rtab, tnames, tps, who)
			if (r == nil) {
				return xaRefRwBindVars(alTail(vars), who, rtab, tnames, tps, alCons(v, vacc), gacc)
			} else {
				return xaRefRwBindVars(
					alTail(vars),
					who,
					rtab,
					tnames,
					tps,
					alCons([]any{nm, alHead(r)}, vacc),
					alCons(xaRefMkAssert(alTail(r), who, nm), gacc),
				)
			}
		} else {
			return xaRefRwBindVars(alTail(vars), who, rtab, tnames, tps, alCons(v, vacc), gacc)
		}
	}
}

// Rewrites a `bind` or `mv-let` form whose typed binders carry refinements, leaving unrefined forms verbatim.
func xaRefRwBindForm(node any, hn any, rtab any, tnames any, tps any) any {
	if ((xaAsmProperListP(node) == nil) ||
		(xaListLen(node) < 4) ||
		(pairp(nth(1, node)) == nil) ||
		(xaAsmProperListP(nth(1, node)) == nil)) {
		return node
	} else {
		r := xaRefRwBindVars(nth(1, node), hn, rtab, tnames, tps, nil, nil)
		if (alTail(r) == nil) {
			return node
		} else {
			return alCons(alHead(node), alCons(alHead(r), alCons(nth(2, node), xaAppendFast(alTail(r), alTail(alTail(alTail(node)))))))
		}
	}
}

// Rewrites refined `if-some`/`when-some` bindings, guarding each non-nil value immediately before binding so `nil`
// still short-circuits to `else` and later initializers never see an unvalidated value.
func xaRefRwSomeBnds(bnds any, who any, rtab any, tnames any, tps any, bacc any, chg any) any {
	if (pairp(bnds) == nil) {
		return alCons(reverse(bacc), chg)
	} else {
		b := alHead(bnds)
		if (pairp(b) &&
			alTruthy(xaAsmProperListP(b)) &&
			alEqual(xaListLen(b), 2) &&
			pairp(alHead(b)) &&
			alTruthy(xaAsmProperListP(alHead(b))) &&
			alEqual(xaListLen(alHead(b)), 2) &&
			symbolp(alHead(alHead(b))) &&
			(!(alHead(alHead(b)) == nil))) {
			nm := alHead(alHead(b))
			r := xaRefTypePred(nth(1, alHead(b)), nm, rtab, tnames, tps, who)
			if (r == nil) {
				return xaRefRwSomeBnds(alTail(bnds), who, rtab, tnames, tps, alCons(b, bacc), chg)
			} else {
				wrapped := []any{
					alSym("let"),
					[]any{[]any{alSym("__xa_sv"), nth(1, b)}},
					[]any{
						alSym("if"),
						[]any{alSym("__xa_b_null"), alSym("__xa_sv")},
						nil,
						[]any{
							alSym("let"),
							[]any{[]any{[]any{nm, alHead(r)}, alSym("__xa_sv")}},
							xaRefMkAssert(alTail(r), who, nm),
							nm,
						},
					},
				}
				return xaRefRwSomeBnds(
					alTail(bnds),
					who,
					rtab,
					tnames,
					tps,
					alCons([]any{[]any{nm, alHead(r)}, wrapped}, bacc),
					true,
				)
			}
		} else {
			return xaRefRwSomeBnds(alTail(bnds), who, rtab, tnames, tps, alCons(b, bacc), chg)
		}
	}
}

// Rewrites an `if-some` or `when-some` form whose multi-binding list carries refined typed binders, leaving others verbatim.
func xaRefRwSomeForm(node any, hn any, rtab any, tnames any, tps any) any {
	if ((xaAsmProperListP(node) == nil) ||
		(xaListLen(node) < 3) ||
		(pairp(nth(1, node)) == nil) ||
		(xaAsmProperListP(nth(1, node)) == nil) ||
		(pairp(alHead(nth(1, node))) == nil)) {
		return node
	} else {
		r := xaRefRwSomeBnds(nth(1, node), hn, rtab, tnames, tps, nil, nil)
		if (alTail(r) == nil) {
			return node
		} else {
			return alCons(alHead(node), alCons(alHead(r), alTail(alTail(node))))
		}
	}
}

// Rewrites a rebuilt node when it is a `lambda` or a refined `let`/`let*`/`par-let`/`if-some`/`when-some`/`bind`/`mv-let`,
// after its own children are done, so guards this pass synthesizes are never walked again. `tps` are the generic type
// parameters in scope, which a binder's type names as the parameter, never as a refined alias.
func xaRefLamFix(node any, rtab any, tnames any, tps any) any {
	if alTruthy(xaRefLamFormP(node)) {
		return xaRefRwLam(node, rtab, tnames, tps)
	} else if (pairp(node) && symbolp(alHead(node))) {
		hn := xaRefLow(alHead(node))
		if alTruthy(xaStrIn(hn, "let", "let*", "par-let")) {
			return xaRefRwLetForm(node, hn, rtab, tnames, tps)
		} else if alTruthy(xaStrIn(hn, "if-some", "when-some")) {
			return xaRefRwSomeForm(node, hn, rtab, tnames, tps)
		} else if alTruthy(xaStrIn(hn, "bind", "mv-let")) {
			return xaRefRwBindForm(node, hn, rtab, tnames, tps)
		} else {
			return node
		}
	} else {
		return node
	}
}

// Explicit-stack post-order walk rewriting every `lambda` and refined `let` / `bind` reachable in an expression tree.
// Quoted data and vector literals are skipped, and a `quasiquote` form is rebuilt by `xa-ref-qq-eval`, which reaches
// code only through its holes: walking a template as code grafted the always-on guard onto a constant
// `` `(lambda ((s Str)) -> i64 7) `` or `#((lambda ...))` and rejected a data literal shaped like a malformed spec. Only
// an element node (`elem`) is ever read as a form, never a list tail: `(f lambda ((x Port)) x)` with a local `lambda`
// had its tail rewritten as a lambda. `tps` are the generic type parameters in scope, opened by the declarations around
// the tree (`xa-ref-lam-decl`), so `(lambda ((y E)) ...)` in `(def (id E) ...)` reads `E` as the parameter: reading it
// as a refined alias `E` guarded a type variable with `even-p` in every build. No node of the tree opens any.
func xaRefLamEval(x any, rtab any, tnames any, tps any, elem any, kstk any) any {
	if (pairp(x) == nil) {
		return xaRefLamCont(x, rtab, tnames, kstk)
	} else if (alTruthy(elem) && alEqual(xaRefLow2(alHead(x)), "quote")) {
		return xaRefLamCont(x, rtab, tnames, kstk)
	} else if (alTruthy(elem) && alEqual(xaRefLow2(alHead(x)), "__xa_vec_lit")) {
		return xaRefLamCont(x, rtab, tnames, kstk)
	} else if (alTruthy(elem) && alTruthy(xaRefQqFormP(x))) {
		return xaRefQqEval(nth(1, x), 0, nil, rtab, tnames, tps, alCons([]any{4, alHead(x)}, kstk))
	} else {
		return xaRefLamEval(alHead(x), rtab, tnames, tps, true, alCons([]any{0, alTail(x), tps, elem}, kstk))
	}
}

// Rewrites one form in declaration position, a top-level form or a member of a top-level `impl` / `trait` body: a
// generic definition, `trait`, parameterized `impl` or generic `struct` / `data` opens its type parameters for
// everything inside it (`xa-ref-scope-tps`), and the members of an `impl` / `trait` body are declarations in turn.
func xaRefLamDecl(f any, rtab any, tnames any, tps any) any {
	if (pairp(f) == nil) {
		return f
	} else {
		ntps := xaRefScopeTps(f, tps)
		if alTruthy(xaStrIn(xaRefLow2(alHead(f)), "impl", "trait")) {
			return alCons(alHead(f), xaRefLamDecls(alTail(f), rtab, tnames, ntps, nil))
		} else {
			return xaRefLamEval(f, rtab, tnames, ntps, true, nil)
		}
	}
}

// `xa-ref-lam-decl` over every member of an `impl` / `trait` body, an improper tail kept verbatim.
func xaRefLamDecls(ms any, rtab any, tnames any, tps any, acc any) any {
	if pairp(ms) {
		return xaRefLamDecls(
			alTail(ms),
			rtab,
			tnames,
			tps,
			alCons(xaRefLamDecl(alHead(ms), rtab, tnames, tps), acc),
		)
	} else {
		return xaRevPrepend(acc, ms)
	}
}

// Template half of `xa-ref-lam-eval`: rebuilds a quasiquote template at nesting depth `qd` (0 directly under the
// outermost backquote) with every `lambda` it holds as data left exactly as written, re-entering code only at a depth-0
// `,` / `,@` hole. The depth follows `xa-qq-eval`: a nested backquote deepens the template and a hole at a positive
// depth only shallows it. `vl` marks the rest of a vector literal's element list, whose elements are each a template
// but whose tail is never itself a hole or a nested form.
func xaRefQqEval(x any, qd any, vl any, rtab any, tnames any, tps any, kstk any) any {
	if (pairp(x) == nil) {
		return xaRefLamCont(x, rtab, tnames, kstk)
	} else if ((vl == nil) && alTruthy(xaRefQqHoleP(x))) {
		if alEqual(qd, 0) {
			return xaRefLamEval(nth(1, x), rtab, tnames, tps, true, alCons([]any{4, alHead(x)}, kstk))
		} else {
			return xaRefQqEval(nth(1, x), (qd - 1), nil, rtab, tnames, tps, alCons([]any{4, alHead(x)}, kstk))
		}
	} else if ((vl == nil) && alTruthy(xaRefQqFormP(x))) {
		return xaRefQqEval(nth(1, x), (qd + 1), nil, rtab, tnames, tps, alCons([]any{4, alHead(x)}, kstk))
	} else if ((vl == nil) && alEqual(xaRefLow2(alHead(x)), "__xa_vec_lit")) {
		return xaRefQqEval(alTail(x), qd, true, rtab, tnames, tps, alCons([]any{3, alHead(x)}, kstk))
	} else {
		return xaRefQqEval(
			alHead(x),
			qd,
			nil,
			rtab,
			tnames,
			tps,
			alCons([]any{2, alTail(x), qd, vl, tps}, kstk),
		)
	}
}

// Continuation machine of `xa-ref-lam-eval` and `xa-ref-qq-eval` rebuilding each visited cons cell: frame 0 walks a code
// cell's tail and frame 1 joins it and, for an element cell, rewrites a completed lambda or typed `let` / `bind`, each
// carrying the type parameters in scope at its cell and whether it is an element; frame 2 walks a template cell's tail
// and frame 3 joins a template cell untouched; frame 4 rewraps a hole or a nested backquote around its rebuilt operand.
func xaRefLamCont(val any, rtab any, tnames any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		k := alHead(fr)
		if alEqual(k, 0) {
			return xaRefLamEval(
				nth(1, fr),
				rtab,
				tnames,
				nth(2, fr),
				nil,
				alCons([]any{1, val, nth(2, fr), nth(3, fr)}, rem),
			)
		} else if alEqual(k, 1) {
			return xaRefLamCont(
				func() any { if alTruthy(nth(3, fr)) { return xaRefLamFix(alCons(nth(1, fr), val), rtab, tnames, nth(2, fr)) }; return alCons(nth(1, fr), val) }(),
				rtab,
				tnames,
				rem,
			)
		} else if alEqual(k, 2) {
			return xaRefQqEval(
				nth(1, fr),
				nth(2, fr),
				nth(3, fr),
				rtab,
				tnames,
				nth(4, fr),
				alCons([]any{3, val}, rem),
			)
		} else if alEqual(k, 3) {
			return xaRefLamCont(alCons(nth(1, fr), val), rtab, tnames, rem)
		} else {
			return xaRefLamCont([]any{nth(1, fr), val}, rtab, tnames, rem)
		}
	}
}

// Rewrites refined `lambda` binders across every top-level form of the unit, each in declaration position.
func xaRefRwLams(forms any, rtab any, tnames any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		_hy := xaRefHyChkForm(alHead(forms), rtab, tnames)
		return xaRefRwLams(
			alTail(forms),
			rtab,
			tnames,
			alCons(xaRefLamDecl(alHead(forms), rtab, tnames, nil), acc),
		)
	}
}

// True for the definition heads whose signature carries refinable parameters and return types.
func xaRefDefHeadP(hn any) any {
	return xaStrIn(hn, "def", "def-", "defun", "defun-local")
}

// True when `ty` could be a refinement spec `(Base b pred ...)` (never false-negative: matches every form for which
// `xa-ref-spec-kind` returns 1 or 2, while rejecting plain compound types like `(map K V)`, `(pair A B)` and `(fn ...)`).
func xaRefSpecMaybeP(ty any) any {
	return alAnd(
		pairp(ty),
		func() any {
			return alAnd(
				xaAsmProperListP(ty),
				func() any {
					return alAnd(
						(xaListLen(ty) >= 3),
						func() any {
							return alAnd(
								symbolp(alHead(ty)),
								func() any {
									return alAnd(
										(!(alHead(ty) == nil)),
										func() any {
											return alAnd(
												func() any {
													s := xaRefLow(alHead(ty))
													return ((alLen(s) > 0) && (!(alEqual(alAt(s, 0), 33))) && (xaRefParamHeadP(s) == nil))
												}(),
												func() any {
													return xaRefPredsShapeP(alTail(alTail(ty)))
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

// Explicit-stack check: true when any type on `stk` may hold an inline refinement spec (directly, inside `values`,
// `?`, `or`, a record field or a container element, or as the compound type heading a two-element `(T pred)` return,
// `-> ((i64 q (> q 0)) (> result 0))`). Conservatively returns `t` if the node budget is exceeded.
func xaRefTyRefinedLoop(stk any, n any) any {
	if (stk == nil) {
		return nil
	} else if (n > 4096) {
		return true
	} else {
		ty := alHead(stk)
		rem := alTail(stk)
		if (!(pairp(ty) && alTruthy(xaAsmProperListP(ty)))) {
			return xaRefTyRefinedLoop(rem, (n + 1))
		} else if alTruthy(xaRefSpecMaybeP(ty)) {
			return true
		} else if (symbolp(alHead(ty)) && alTruthy(xaStrIn(xaRefLow(alHead(ty)), "values", "or", "?"))) {
			return xaRefTyRefinedLoop(xaAppendFast(alTail(ty), rem), (n + 1))
		} else if (alTruthy(xaRecRefScanP(ty)) || alTruthy(xaRefCtrScanP(ty))) {
			return true
		} else if pairp(alHead(ty)) {
			return xaRefTyRefinedLoop(alCons(alHead(ty), rem), (n + 1))
		} else {
			return xaRefTyRefinedLoop(rem, (n + 1))
		}
	}
}

// True when raw type `ty` may hold an inline refinement spec at any depth.
func xaRefTyRefinedP(ty any) any {
	return alAnd(pairp(ty), func() any { return xaRefTyRefinedLoop([]any{ty}, 0) })
}

// True when any binder spec of `ps` nests an inline refinement spec, the shallow signal that makes a unit
// without refined aliases still need the pass.
func xaRefBindersRefinedP(ps any) any {
	if (pairp(ps) == nil) {
		return nil
	} else if (pairp(alHead(ps)) &&
		pairp(alTail(alHead(ps))) &&
		alTruthy(xaRefTyRefinedP(nth(1, alHead(ps))))) {
		return true
	} else {
		return xaRefBindersRefinedP(alTail(ps))
	}
}

// True when a `lambda` parameter list carries refinement syntax: a nested inline spec on a binder type or an
// inline predicate written directly on the binder (`(x Port (> x 1023))`, `(x i64 strict)`).
func xaRefLamBindersNeedP(ps any) any {
	if (pairp(ps) == nil) {
		return nil
	} else if (pairp(alHead(ps)) &&
		alTruthy(xaAsmProperListP(alHead(ps))) &&
		alEqual(xaListLen(alHead(ps)), 3) &&
		symbolp(alHead(alHead(ps)))) {
		return true
	} else if alTruthy(xaRefBindersRefinedP([]any{alHead(ps)})) {
		return true
	} else {
		return xaRefLamBindersNeedP(alTail(ps))
	}
}

// Shape view of a `lambda` parameter list for the pre-macro check: an inline predicate written directly on a
// binder (`(x T pred)`) is dropped so the binder is checked like `(x T)`; the refinement pass rewrites the
// predicate into the lambda's always-on entry check later. Every other entry, and an improper tail, is kept.
func xaRefLamStripPreds(ps any) any {
	return xaRefLamStripLoop(ps, nil)
}

// Worker of `xa-ref-lam-strip-preds`.
func xaRefLamStripLoop(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if (pairp(ps) == nil) {
		return xaRevPrepend(acc, ps)
	} else if (pairp(alHead(ps)) &&
		alTruthy(xaAsmProperListP(alHead(ps))) &&
		alEqual(xaListLen(alHead(ps)), 3) &&
		symbolp(alHead(alHead(ps)))) {
		return xaRefLamStripLoop(alTail(ps), alCons([]any{alHead(alHead(ps)), nth(1, alHead(ps))}, acc))
	} else {
		return xaRefLamStripLoop(alTail(ps), alCons(alHead(ps), acc))
	}
}

// True when any variant of a `data` form nests an inline refined field spec.
func xaRefVarsRefinedP(vs any) any {
	if (pairp(vs) == nil) {
		return nil
	} else if (pairp(alHead(vs)) && alTruthy(xaRefBindersRefinedP(alTail(alHead(vs))))) {
		return true
	} else {
		return xaRefVarsRefinedP(alTail(vs))
	}
}

// True when a definition's `->` return annotation nests an inline refinement spec (also on a record field).
func xaRefRetRefinedP(rest any) any {
	sig := xaSplitDefunSig(rest)
	return alAnd(nth(0, sig), func() any { return xaRefTyRefinedP(nth(1, sig)) })
}

// Shallow scan of the unit's top-level declarations for refinement syntax: a refined alias (or an alias whose
// container elements are refined), struct, ADT, or a refined parameter or return on a definition.
func xaRefNeedsTopP(forms any) any {
	if (forms == nil) {
		return nil
	} else {
		f := alHead(forms)
		if ((pairp(f) == nil) || (symbolp(alHead(f)) == nil) || (pairp(alTail(f)) == nil)) {
			return xaRefNeedsTopP(alTail(forms))
		} else {
			hn := xaRefLow(alHead(f))
			if (alEqual(hn, "type") &&
				alTruthy(xaAsmProperListP(f)) &&
				alEqual(xaListLen(f), 3) &&
				alTruthy(xaRefTyRefinedP(nth(2, f)))) {
				return true
			} else if (alTruthy(xaStrIn(hn, "struct", "defstruct")) &&
				(alTruthy(xaRefBindersRefinedP(alTail(alTail(f)))) ||
					(pairp(alTail(alTail(f))) && alTruthy(xaRefBindersRefinedP(nth(2, f)))))) {
				return true
			} else if (alEqual(hn, "data") && alTruthy(xaRefVarsRefinedP(alTail(alTail(f))))) {
				return true
			} else if (alTruthy(xaRefDefHeadP(hn)) && alTruthy(xaRefDefRefinedP(f))) {
				return true
			} else if (alTruthy(xaStrIn(hn, "impl", "trait")) && alTruthy(xaRefMembersRefinedP(alTail(f)))) {
				return true
			} else {
				return xaRefNeedsTopP(alTail(forms))
			}
		}
	}
}

// True when a definition form carries an inline refinement on a parameter or on its `->` return.
func xaRefDefRefinedP(f any) any {
	return alAnd(
		pairp(alTail(f)),
		func() any {
			return alAnd(
				pairp(alTail(alTail(f))),
				func() any {
					return alOr(
						xaRefBindersRefinedP(nth(2, f)),
						func() any {
							return xaRefRetRefinedP(alTail(alTail(alTail(f))))
						},
					)
				},
			)
		},
	)
}

// True when any definition member of a `trait` or `impl` body, or any required trait method, carries an inline
// refinement. Only the desugaring turns it into the contract and base type the trait lowering compares, so an `impl`
// whose unit had no other refinement syntax failed "must return i64" on `-> (i64 r (> r 0))` in every compiled build
// while alien-eval ran it.
func xaRefMembersRefinedP(ms any) any {
	if (pairp(ms) == nil) {
		return nil
	} else if (pairp(alHead(ms)) &&
		symbolp(alHead(alHead(ms))) &&
		alTruthy(xaRefDefHeadP(xaRefLow(alHead(alHead(ms))))) &&
		alTruthy(xaRefDefRefinedP(alHead(ms)))) {
		return true
	} else if (alTruthy(xaRefReqMethodP(alHead(ms))) &&
		(alTruthy(xaRefBindersRefinedP(nth(1, alHead(ms)))) ||
			alTruthy(xaRefTyRefinedP(nth(3, alHead(ms)))))) {
		return true
	} else {
		return xaRefMembersRefinedP(alTail(ms))
	}
}

// True when string `s` contains an ASCII uppercase letter from index `i` onward.
func xaRefHasUpperP(s any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		c := alAt(s, i)
		return ((c >= 65) && (c <= 90))
	}()) {
		return true
	} else {
		return xaRefHasUpperP(s, alWrap((i + 1)), n)
	}
}

// Classifies a form head symbol for `xa-ref-lam-refined-p` without allocating on common lowercase symbols:
// 1 quote/quasiquote, 2 lambda, 3 let/let*/par-let, 4 bind/mv-let, 5 if-some/when-some, 0 other.
func xaRefLamHeadKind(c any) any {
	if ((c == nil) || (!symbolp(c))) {
		return 0
	} else if (alEq(c, alSym("quote")) || alEq(c, alSym("quasiquote"))) {
		return 1
	} else if alEq(c, alSym("lambda")) {
		return 2
	} else if (alEq(c, alSym("let")) || alEq(c, alSym("let*")) || alEq(c, alSym("par-let"))) {
		return 3
	} else if (alEq(c, alSym("bind")) || alEq(c, alSym("mv-let"))) {
		return 4
	} else if (alEq(c, alSym("if-some")) || alEq(c, alSym("when-some"))) {
		return 5
	} else {
		s := alStr(c)
		n := alLen(s)
		if ((n >= 3) && (n <= 10) && alTruthy(xaRefHasUpperP(s, 0, n))) {
			hs := stringDowncase(s)
			if alTruthy(xaStrIn(hs, "quote", "quasiquote")) {
				return 1
			} else if alEqual(hs, "lambda") {
				return 2
			} else if alTruthy(xaStrIn(hs, "let", "let*", "par-let")) {
				return 3
			} else if alTruthy(xaStrIn(hs, "bind", "mv-let")) {
				return 4
			} else if alTruthy(xaStrIn(hs, "if-some", "when-some")) {
				return 5
			} else {
				return 0
			}
		} else {
			return 0
		}
	}
}

// Pushes every compound element (and improper pair tail) of list spine `xs` onto `rem`, never treating spine tails
// as form heads.
func xaRefLamPushSpine(xs any, rem any) any {
	if (xs == nil) {
		return rem
	} else if (!pairp(xs)) {
		return rem
	} else if pairp(alHead(xs)) {
		return xaRefLamPushSpine(alTail(xs), alCons(alHead(xs), rem))
	} else {
		return xaRefLamPushSpine(alTail(xs), rem)
	}
}

// True when some `lambda` or typed `let` / `bind` binder ANYWHERE in the unit carries an inline refinement
// (`xa-ref-node-refined-p`). A unit whose top level declares no refined alias, struct, ADT or definition can still write
// one there, and only this deeper worklist scan sees it; without it the pass never ran and the refinement was silently
// dropped, or rejected as a malformed type. The worklist holds element forms only (`xa-ref-lam-push-spine`): every
// element of a node is pushed on its own, never a list tail, which `(list quasiquote (lambda ...))` made read as a
// quasiquote. Quoted data and vector literals are skipped and a `quasiquote` contributes only its holes' code
// (`xa-ref-qq-code`); heads are classified without allocating (`xa-ref-lam-head-kind`).
func xaRefLamRefinedP(stk any) any {
	if (stk == nil) {
		return nil
	} else if (pairp(alHead(stk)) == nil) {
		return xaRefLamRefinedP(alTail(stk))
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		hk := xaRefLamHeadKind(alHead(x))
		if ((hk == 1) && alEqual(xaRefLow(alHead(x)), "quasiquote")) {
			return xaRefLamRefinedP(xaAppendFast(xaRefQqCode(x), rem))
		} else if ((hk == 1) || alEq(alHead(x), alSym("__xa_vec_lit"))) {
			return xaRefLamRefinedP(rem)
		} else if alTruthy(xaRefNodeRefinedP(x, hk)) {
			return true
		} else {
			rem1 := xaRefLamPushSpine(alTail(x), rem)
			return xaRefLamRefinedP(func() any { if pairp(alHead(x)) { return alCons(alHead(x), rem1) }; return rem1 }())
		}
	}
}

// True when one code node, its head classified by `xa-ref-lam-head-kind` as `hk`, carries an inline refinement the
// desugaring reads: a `lambda` parameter or `->` return (over a parameter list `xa-ref-lam-form-p` accepts), or a
// typed binder of a `let` / `let*` / `par-let` binding list or of a `bind` / `mv-let` variable list.
func xaRefNodeRefinedP(x any, hk any) any {
	if (pairp(alTail(x)) == nil) {
		return nil
	} else if (hk == 2) {
		return alAnd(
			pairp(alTail(alTail(x))),
			func() any {
				return alAnd(
					xaRefLamPlistP(nth(1, x)),
					func() any {
						return alOr(xaRefLamBindersNeedP(nth(1, x)), func() any { return xaRefRetRefinedP(alTail(alTail(x))) })
					},
				)
			},
		)
	} else if (hk == 3) {
		return alAnd(pairp(alTail(alTail(x))), func() any { return xaRefBndsRefinedP(nth(1, x)) })
	} else if (hk == 4) {
		return alAnd(
			pairp(alTail(alTail(x))),
			func() any {
				return alAnd(pairp(alTail(alTail(alTail(x)))), func() any { return xaRefBindersRefinedP(nth(1, x)) })
			},
		)
	} else if (hk == 5) {
		return alAnd(
			pairp(alTail(alTail(x))),
			func() any {
				return alAnd(
					pairp(nth(1, x)),
					func() any {
						return alAnd(pairp(alHead(nth(1, x))), func() any { return xaRefBndsRefinedP(nth(1, x)) })
					},
				)
			},
		)
	} else {
		return nil
	}
}

// True when a `let` binding list holds a typed binding `((name T) init)` whose `T` may spell a refinement.
func xaRefBndsRefinedP(bs any) any {
	if (pairp(bs) == nil) {
		return nil
	} else if (alTruthy(xaRefTypedBndP(alHead(bs))) && alTruthy(xaRefTyRefinedP(nth(1, alHead(alHead(bs)))))) {
		return true
	} else {
		return xaRefBndsRefinedP(alTail(bs))
	}
}

// Decides whether a unit uses any refinement syntax at all, so an ordinary program pays one top-level pass
// and, only when that finds nothing, one read-only tree scan for inline `lambda` refinements.
func xaRefNeedsP(forms any) any {
	if (xaRefNeedsTopP(forms) == nil) {
		return xaRefLamRefinedP(forms)
	} else {
		return true
	}
}

// Rewrites all top-level declarations of the unit under the resolved refinement table.
func xaRefRwTop(forms any, rtab any, tnames any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if ((pairp(f) == nil) || (symbolp(alHead(f)) == nil) || (pairp(alTail(f)) == nil)) {
			return xaRefRwTop(alTail(forms), rtab, tnames, alCons(f, acc))
		} else {
			hn := xaRefLow(alHead(f))
			if alEqual(hn, "type") {
				return xaRefRwTop(alTail(forms), rtab, tnames, alCons(xaRefRwTypeForm(f, tnames), acc))
			} else if alTruthy(xaStrIn(hn, "struct", "defstruct")) {
				return xaRefRwTop(alTail(forms), rtab, tnames, alCons(xaRefRwStruct(f, rtab, tnames), acc))
			} else if alEqual(hn, "data") {
				return xaRefRwTop(alTail(forms), rtab, tnames, alCons(xaRefRwData(f, rtab, tnames), acc))
			} else if (alTruthy(xaRefDefHeadP(hn)) && pairp(alTail(alTail(f)))) {
				return xaRefRwTop(alTail(forms), rtab, tnames, alCons(xaRefRwDef(f, rtab, tnames), acc))
			} else if alEqual(hn, "impl") {
				return xaRefRwTop(
					alTail(forms),
					rtab,
					tnames,
					alCons(xaRefRwMembers(f, rtab, tnames, xaRefScopeTps(f, nil), nil), acc),
				)
			} else if alEqual(hn, "trait") {
				return xaRefRwTop(
					alTail(forms),
					rtab,
					tnames,
					alCons(xaRefRwTrait(f, rtab, tnames, xaRefScopeTps(f, nil)), acc),
				)
			} else {
				return xaRefRwTop(alTail(forms), rtab, tnames, alCons(f, acc))
			}
		}
	}
}

// Scans a worklist of element forms for a symbol naming a refined alias, skipping quoted data, vector literals, the
// template part of a `quasiquote` (only its holes are code, `xa-ref-qq-code`) and the level's own binder, whose name may
// legitimately coincide with a declared alias (`(type P (i64 p (>= p 1)))` folds both to `p`). Each element of a node
// is pushed on its own and a list tail never is, so `(list quasiquote (lambda ((z Even)) z))` cannot pass for a template.
func xaRefNamesAliasLoop(stk any, rtab any, skip any) any {
	if (stk == nil) {
		return nil
	} else if pairp(alHead(stk)) {
		x := alHead(stk)
		hs := xaRefLow2(alHead(x))
		if alTruthy(xaStrIn(hs, "quote", "__xa_vec_lit")) {
			return xaRefNamesAliasLoop(alTail(stk), rtab, skip)
		} else if alEqual(hs, "quasiquote") {
			return xaRefNamesAliasLoop(xaAppendFast(xaRefQqCode(x), alTail(stk)), rtab, skip)
		} else {
			return xaRefNamesAliasLoop(xaTgxPushElems(x, alTail(stk)), rtab, skip)
		}
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		(alEqual(xaRefLow(alHead(stk)), skip) == nil) &&
		(!(xaSbHasP(xaRefLow(alHead(stk)), rtab) == nil))) {
		return xaRefLow(alHead(stk))
	} else {
		return xaRefNamesAliasLoop(alTail(stk), rtab, skip)
	}
}

// Scans one resolved alias level by level, so each level's predicates are checked with that level's own
// binder exempted; returns the offending alias name or nil.
func xaRefSelfHitLvs(lvs any, fset any) any {
	if (lvs == nil) {
		return nil
	} else {
		hit := xaRefNamesAliasLoop(alTail(alHead(lvs)), fset, xaRefLow(alHead(alHead(lvs))))
		if (hit == nil) {
			return xaRefSelfHitLvs(alTail(lvs), fset)
		} else {
			return hit
		}
	}
}

// Rejects a refinement predicate that names a refined alias or a record alias (`fset`, the unit's refined and plain
// aliases plus `xa-ref-rec-alias-set`). Such a predicate is only meaningful as an annotation inside the predicate
// itself (a `lambda` binder, say), and expanding it would re-enter the very alias being expanded, so it fails closed
// instead of growing without bound: `(type Bad (i64 q (let (((r RecA) ...)) t)))` beside a record alias `RecA` naming
// `Bad` overflowed alien-eval's stack under `--check-contracts`. `rtab` holds each alias's resolved levels.
func xaRefChkNoSelf(names any, rtab any, fset any) any {
	if (names == nil) {
		return true
	} else {
		nm := alHead(names)
		lvs := xaSbGetVal(nm, rtab)
		hit := xaRefSelfHitLvs(lvs, fset)
		if (hit == nil) {
			return xaRefChkNoSelf(alTail(names), rtab, fset)
		} else {
			panic(alCat("Type error: refinement predicate of ", alCat(nm, alCat(" may not name the refined type alias ", hit))))
		}
	}
}

// True for a record alias declaration `(type Name (record ...))`, generic `(type (Name a) ...)` included.
func xaRefRecAliasFormP(f any) any {
	return alAnd(
		pairp(f),
		func() any {
			return alAnd(
				symbolp(alHead(f)),
				func() any {
					return alAnd(
						alEqual(xaRefLow2(alHead(f)), "type"),
						func() any {
							return alAnd(
								xaAsmProperListP(f),
								func() any {
									return alAnd(alEqual(xaListLen(f), 3), func() any { return xaRecTypeP(nth(2, f)) })
								},
							)
						},
					)
				},
			)
		},
	)
}

// Lowercased name a `type` header declares, plain `Name` or generic `(Name a ...)`, or "" for any other shape.
func xaRefTypeFormName(hdr any) any {
	if (symbolp(hdr) && (!(hdr == nil))) {
		return xaRefLow(hdr)
	} else if (pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) {
		return xaRefLow(alHead(hdr))
	} else {
		return ""
	}
}

// Lowercased names of the record aliases a unit sees, the names whose use expands a record's field contracts: every
// `(type Name (record ...))`, generic or not, the record aliases `extra` imported from other units, and to a fixed
// point every alias whose target is one of them (`(type Cfg2 Cfg)`). nil when there is none.
func xaRefRecAliasSet(forms any, extra any) any {
	seed := xaStrListToAvl(extra, xaRefRecAliasSeed(forms, nil))
	if (seed == nil) {
		return nil
	} else {
		return xaRefRecAliasFix(forms, seed, 0)
	}
}

// The names of the record alias declarations among `forms` added to `acc`.
func xaRefRecAliasSeed(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else if alTruthy(xaRefRecAliasFormP(alHead(forms))) {
		return xaRefRecAliasSeed(alTail(forms), xaAvlPut(xaRefTypeFormName(nth(1, alHead(forms))), true, acc))
	} else {
		return xaRefRecAliasSeed(alTail(forms), acc)
	}
}

// Adds every alias whose symbol target is in `set` until a pass adds none (at most 64 passes, one per chain link).
func xaRefRecAliasFix(forms any, set any, n any) any {
	r := xaRefRecAliasStep(forms, set, 0)
	if (alEqual(alTail(r), 0) || (n > 64)) {
		return alHead(r)
	} else {
		return xaRefRecAliasFix(forms, alHead(r), (n + 1))
	}
}

// One pass of `xa-ref-rec-alias-fix` as `(set . added-count)`.
func xaRefRecAliasStep(forms any, set any, added any) any {
	if (forms == nil) {
		return alCons(set, added)
	} else {
		f := alHead(forms)
		nm := func() any {
			if (pairp(f) &&
				symbolp(alHead(f)) &&
				alEqual(xaRefLow2(alHead(f)), "type") &&
				alTruthy(xaAsmProperListP(f)) &&
				alEqual(xaListLen(f), 3) &&
				symbolp(nth(2, f)) &&
				(!(nth(2, f) == nil)) &&
				(!(xaSbHasP(xaRefLow(nth(2, f)), set) == nil))) {
				return xaRefTypeFormName(nth(1, f))
			} else {
				return ""
			}
		}()
		if (alEqual(nm, "") || (!(xaSbHasP(nm, set) == nil))) {
			return xaRefRecAliasStep(alTail(forms), set, added)
		} else {
			return xaRefRecAliasStep(alTail(forms), xaAvlPut(nm, true, set), (added + 1))
		}
	}
}

// Rejects a record alias whose field types reach the alias again (`(type L (record (:v i64) (:next :opt (? L))))`,
// directly or through another record, container or plain alias), in declaration order, with the type-alias expander's
// own message. The expander runs after this pass, so the record contracts expanded such an alias at its first use
// without bound and the compiler died with a stack overflow; alien-eval reports the cycle at the declaration.
func xaRefChkRecCycles(forms any, ratab any, ctab any, tnames any) any {
	if ((forms == nil) || (ratab == nil)) {
		return true
	} else if (alTruthy(xaRefRecAliasFormP(alHead(forms))) &&
		alTruthy(xaRefRecCycWalk(
			[]any{nth(2, alHead(forms))},
			xaRefTypeFormName(nth(1, alHead(forms))),
			nil,
			ratab,
			ctab,
			tnames,
			0,
		))) {
		panic(alCat("Type error: cyclic type alias ", xaRefTypeFormName(nth(1, alHead(forms)))))
	} else {
		return xaRefChkRecCycles(alTail(forms), ratab, ctab, tnames)
	}
}

// True when a type position on the worklist reaches the record alias `start`: through `(? ...)`, the field types of a
// record (`xa-ref-rec-leaves`), the key and element types of a container (`xa-ref-ctr-elems`), the target of a record,
// container or parameterized record alias, each alias followed once (`seen`, at most 4096 steps). Predicates are code,
// never followed (`xa-ref-chk-rec-self` bans a record alias there).
func xaRefRecCycWalk(todo any, start any, seen any, ratab any, ctab any, tnames any, n any) any {
	if ((todo == nil) || (n > 4096)) {
		return nil
	} else {
		u := alHead(xaRefUnwrapOpt(alHead(todo), 0))
		h := func() any {
			if (symbolp(u) && (!(u == nil))) {
				return xaRefLow(u)
			} else if (pairp(u) &&
				alTruthy(xaAsmProperListP(u)) &&
				symbolp(alHead(u)) &&
				(!(alHead(u) == nil)) &&
				(xaRecTypeP(u) == nil)) {
				return xaRefLow(alHead(u))
			} else {
				return nil
			}
		}()
		rest := alTail(todo)
		if ((!(h == nil)) && (alEqual(h, start) || alTruthy(xaRefRecChainHitP(h, start, ratab, 0)))) {
			return true
		} else if alTruthy(xaRecTypeP(u)) {
			return xaRefRecCycWalk(
				xaAppendFast(xaRefRecLeaves([]any{u}, nil), rest),
				start,
				seen,
				ratab,
				ctab,
				tnames,
				(n + 1),
			)
		} else if (!(xaRefCtrElems(u, tnames) == nil)) {
			return xaRefRecCycWalk(
				xaAppendFast(xaRefCtrElems(u, tnames), rest),
				start,
				seen,
				ratab,
				ctab,
				tnames,
				(n + 1),
			)
		} else if ((h == nil) || (!(xaSbHasP(h, seen) == nil))) {
			return xaRefRecCycWalk(rest, start, seen, ratab, ctab, tnames, (n + 1))
		} else {
			rt := xaRecRefineTarget(u, ratab)
			ct := func() any { if symbolp(u) { return xaSbGetVal(h, ctab) }; return nil }()
			nxt := func() any {
				if (!(rt == nil)) {
					return []any{rt}
				} else if (!(ct == nil)) {
					return []any{ct}
				} else {
					return nil
				}
			}()
			return xaRefRecCycWalk(
				xaAppendFast(nxt, rest),
				start,
				xaAvlPut(h, true, seen),
				ratab,
				ctab,
				tnames,
				(n + 1),
			)
		}
	}
}

// True when the plain alias chain from `nm` (`(type L2 L)`, at most 16 hops) passes through the alias `start`.
func xaRefRecChainHitP(nm any, start any, ratab any, n any) any {
	e := xaSbGetVal(nm, ratab)
	if ((n > 16) || (e == nil) || (symbolp(e) == nil)) {
		return nil
	} else if alEqual(xaRefLow(e), start) {
		return true
	} else {
		return xaRefRecChainHitP(xaRefLow(e), start, ratab, (n + 1))
	}
}

// Rejects a record alias whose field spec predicates name a record alias (`rset`), itself included: each use expands
// those specs, so `(type L (record (:k (i64 p (let (((r L) (map ':k p))) t)))))` re-entered `L` and overflowed
// alien-eval's stack under `--check-contracts`. A refined alias stays nameable there (`(let (((z Even) p)) t)` checks
// `Even`), and a refined alias's predicate may name neither kind (`xa-ref-chk-no-self`), so no cycle runs through one.
// The specs are read through container key and element types and nested records too (`xa-ref-spec-leaves`): `(:v (vec
// (i64 p (let (((r L) ...)) t))))` slipped past, and `rset` carries every container alias that reaches a record alias.
func xaRefChkRecSelf(forms any, rset any, tn any) any {
	if ((forms == nil) || (rset == nil)) {
		return true
	} else if alTruthy(xaRefRecAliasFormP(alHead(forms))) {
		f := alHead(forms)
		hit := xaRefRecSelfHit(xaRefSpecLeaves([]any{nth(2, f)}, tn, nil), rset, tn, xaRefHdrTpset(nth(1, f)))
		if (hit == nil) {
			return xaRefChkRecSelf(alTail(forms), rset, tn)
		} else {
			panic(alCat("Type error: refinement predicate of ", alCat(xaRefTypeFormName(nth(1, f)), alCat(" may not name the refined type alias ", hit))))
		}
	} else {
		return xaRefChkRecSelf(alTail(forms), rset, tn)
	}
}

// First name of `rset` that the predicates of a refinement spec among the field types `ts` mention, each spec's own
// binder exempted (`xa-ref-names-alias-loop`), or nil.
func xaRefRecSelfHit(ts any, rset any, tn any, tps any) any {
	if (ts == nil) {
		return nil
	} else if alEqual(xaRefSpecKind(alHead(ts), tn, tps), 2) {
		hit := xaRefNamesAliasLoop(alTail(alTail(alHead(ts))), rset, xaRefLow(nth(1, alHead(ts))))
		if (hit == nil) {
			return xaRefRecSelfHit(alTail(ts), rset, tn, tps)
		} else {
			return hit
		}
	} else {
		return xaRefRecSelfHit(alTail(ts), rset, tn, tps)
	}
}

// Rewrites one `impl` member definition. Parameter refinements are desugared exactly as on a
// top-level definition. A refined RETURN becomes a leading `ensures` instead of the `(T pred)` return slot:
// the slot changes the member's declared return type, which both the trait/impl signature comparison and
// the type-alias expander read verbatim (`-> Port` would turn into the type application `(Port pred)`),
// while an `ensures` leaves the declared type byte-identical and reaches the same contract lowering. So
// `(impl (HasPort Svc) (def get-port ((x Svc)) -> Port ...))` enforces `Port` under `--check-contracts`
// exactly as the same definition does at top level. `ctps` holds the type parameters of the enclosing
// parameterized impl, which a member's `(x a)` names as surely as its own generic header. Writes into refined
// containers in the body get their element checks (`xa-ref-wr-body`).
func xaRefRwMemberDef(f any, rtab any, tnames any, ctps any) any {
	hdr := nth(1, f)
	tps := func() any { if pairp(hdr) { return nth(2, xaParseFnHdr(hdr, "Function error")) }; return nil }()
	tpset := xaStrListToAvl(tps, ctps)
	ctx := alCat(xaRefLow(alHead(f)), alCat(" ", alStr(xaDefHdrName(hdr))))
	sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
	_hy := xaRefHyChkDef(nth(2, f), sig, rtab, tnames, tpset, ctx)
	nps := xaRefRwBinders(nth(2, f), rtab, tnames, tpset, ctx, nil)
	hasret := nth(0, sig)
	rawret := func() any { if alTruthy(hasret) { return nth(1, sig) }; return nil }()
	isvals := alAnd(hasret, func() any { return xaRefValuesRetP(rawret) })
	vr := func() any { if alTruthy(isvals) { return xaRefRwValuesSlots(alTail(rawret), 0, rtab, tnames, tpset, ctx, nil, nil) }; return nil }()
	nr := func() any { if (alTruthy(hasret) && (isvals == nil)) { return xaRefRwRet(rawret, rtab, tnames, tpset, ctx) }; return nil }()
	refined := alAnd(
		hasret,
		func() any {
			return alAnd(
				(isvals == nil),
				func() any {
					return alAnd(
						(alEqual(nr, rawret) == nil),
						func() any {
							return alAnd(
								pairp(nr),
								func() any {
									return alAnd(xaAsmProperListP(nr), func() any { return alEqual(xaListLen(nr), 2) })
								},
							)
						},
					)
				},
			)
		},
	)
	wbody := xaRefWrBody(nth(4, sig), nth(2, f), rtab, tnames, tpset, ctx)
	body := func() any {
		if (alTruthy(isvals) && (!(alTail(vr) == nil))) {
			return xaAppendFast(alTail(vr), wbody)
		} else if alTruthy(refined) {
			return alCons([]any{alSym("ensures"), nth(1, nr)}, wbody)
		} else {
			return wbody
		}
	}()
	withcap := func() any { if alTruthy(nth(2, sig)) { return alCons(nth(3, sig), body) }; return body }()
	nret := func() any {
		if alTruthy(isvals) {
			return alHead(vr)
		} else if alTruthy(refined) {
			return alHead(nr)
		} else {
			return rawret
		}
	}()
	nrest := func() any { if alTruthy(hasret) { return alCons(alSym("->"), alCons(nret, withcap)) }; return withcap }()
	return alCons(alHead(f), alCons(hdr, alCons(nps, nrest)))
}

// Rewrites the member definitions of an `impl` body, so an `impl` method carries the same synthesized contracts a
// top-level definition does, parameters and return alike.
func xaRefRwMembers(f any, rtab any, tnames any, ctps any, acc any) any {
	if (f == nil) {
		return reverse(acc)
	} else {
		m := alHead(f)
		return xaRefRwMembers(
			alTail(f),
			rtab,
			tnames,
			ctps,
			alCons(func() any {
				if (pairp(m) &&
					symbolp(alHead(m)) &&
					alTruthy(xaRefDefHeadP(xaRefLow(alHead(m)))) &&
					pairp(alTail(m)) &&
					pairp(alTail(alTail(m)))) {
					return xaRefRwMemberDef(m, rtab, tnames, ctps)
				} else {
					return m
				}
			}(), acc),
		)
	}
}

// Rewrites a `trait` for its lowering, which reads two-element `(x T)` parameters only: in a default `(def m ...)` and
// a required `(m ((x T) ...) -> R ...)` method alike, each refined parameter keeps its base type and its refinement
// becomes a `(requires pred)` clause, and a refined return its base type plus an `(ensures pred)` clause, ahead of the
// method's own contracts. The lowering carries those clauses onto every impl of the method, overriding or inheriting,
// and compares each impl signature with the base types: a required method kept its refinements in the signature (an
// impl typed `i64` failed "must have type (i64 p (> p 0))", a refined alias `Even` was silently dropped), and a default
// method's refined parameter became the three-element entry the trait parser rejects.
func xaRefRwTrait(f any, rtab any, tnames any, ctps any) any {
	return alCons(alHead(f), alCons(nth(1, f), xaRefRwTraitMs(xaRefTail(2, f), rtab, tnames, ctps, nil)))
}

// Rewrites each member of a trait body (`xa-ref-rw-trait`); a `:super <spec>` clause and any other entry stay verbatim.
func xaRefRwTraitMs(ms any, rtab any, tnames any, ctps any, acc any) any {
	if (pairp(ms) == nil) {
		return xaRevPrepend(acc, ms)
	} else if (alEqual(xaRefLow2(alHead(ms)), ":super") && pairp(alTail(ms))) {
		return xaRefRwTraitMs(
			alTail(alTail(ms)),
			rtab,
			tnames,
			ctps,
			alCons(nth(1, ms), alCons(alHead(ms), acc)),
		)
	} else if (pairp(alHead(ms)) &&
		symbolp(alHead(alHead(ms))) &&
		alTruthy(xaRefDefHeadP(xaRefLow(alHead(alHead(ms))))) &&
		pairp(alTail(alHead(ms))) &&
		pairp(alTail(alTail(alHead(ms))))) {
		return xaRefRwTraitMs(
			alTail(ms),
			rtab,
			tnames,
			ctps,
			alCons(xaRefRwTraitDef(alHead(ms), rtab, tnames, ctps), acc),
		)
	} else if alTruthy(xaRefReqMethodP(alHead(ms))) {
		return xaRefRwTraitMs(
			alTail(ms),
			rtab,
			tnames,
			ctps,
			alCons(xaRefRwTraitSig(alHead(ms), rtab, tnames, ctps), acc),
		)
	} else {
		return xaRefRwTraitMs(alTail(ms), rtab, tnames, ctps, alCons(alHead(ms), acc))
	}
}

// One default `(def m ((x T) ...) -> R [!cap] body ...)` of a trait with its refinements lowered into leading contract
// clauses, which the trait parser reads as the method's own contracts (`xa-ref-rw-trait`).
func xaRefRwTraitDef(f any, rtab any, tnames any, ctps any) any {
	hdr := nth(1, f)
	tps := func() any { if pairp(hdr) { return nth(2, xaParseFnHdr(hdr, "Function error")) }; return nil }()
	tpset := xaStrListToAvl(tps, ctps)
	ctx := alCat(xaRefLow(alHead(f)), alCat(" ", alStr(xaDefHdrName(hdr))))
	sig := xaSplitDefunSig(xaRefTail(3, f))
	_hy := xaRefHyChkDef(nth(2, f), sig, rtab, tnames, tpset, ctx)
	pr := xaRefTraitParams(nth(2, f), rtab, tnames, tpset, ctx, nil, nil)
	rr := func() any { if alTruthy(nth(0, sig)) { return xaRefTraitRet(nth(1, sig), rtab, tnames, tpset, ctx) }; return nil }()
	body := xaAppendFast(alTail(pr), xaAppendFast(alTail(rr), nth(4, sig)))
	withcap := func() any { if alTruthy(nth(2, sig)) { return alCons(nth(3, sig), body) }; return body }()
	nrest := func() any { if alTruthy(nth(0, sig)) { return alCons(alSym("->"), alCons(func() any { if (rr == nil) { return nth(1, sig) }; return alHead(rr) }(), withcap)) }; return withcap }()
	return alCons(alHead(f), alCons(hdr, alCons(alHead(pr), nrest)))
}

// One required `(m ((x T) ...) -> R [!cap] contract ...)` method of a trait with its refinements lowered into contract
// clauses ahead of its own (`xa-ref-rw-trait`), after the hygiene check those clauses need: in every impl they are
// carried onto, the trait's parameters are in scope of each `requires` and `result` too of each `ensures`.
func xaRefRwTraitSig(m any, rtab any, tnames any, ctps any) any {
	ctx := alCat("method ", xaRefLow(alHead(m)))
	sp := xaRefSigParts(m)
	_hy := xaRefHyChkDef(nth(1, m), []any{true, nth(0, sp)}, rtab, tnames, ctps, ctx)
	pr := xaRefTraitParams(nth(1, m), rtab, tnames, ctps, ctx, nil, nil)
	rr := xaRefTraitRet(nth(0, sp), rtab, tnames, ctps, ctx)
	ctrs := xaAppendFast(alTail(pr), xaAppendFast(alTail(rr), nth(3, sp)))
	tail := func() any { if alTruthy(nth(1, sp)) { return alCons(nth(2, sp), ctrs) }; return ctrs }()
	return alCons(alHead(m), alCons(alHead(pr), alCons(nth(2, m), alCons(func() any { if (rr == nil) { return nth(0, sp) }; return alHead(rr) }(), tail))))
}

// The parameters of a trait method with every refined two-element `(x T)` entry at its base type, consed onto one
// `(requires pred)` clause per refined entry in order; any other entry stays verbatim for the trait parser.
func xaRefTraitParams(ps any, rtab any, tnames any, tpset any, ctx any, pacc any, racc any) any {
	if (pairp(ps) == nil) {
		return alCons(xaRevPrepend(pacc, ps), reverse(racc))
	} else {
		p := alHead(ps)
		r := func() any {
			if (pairp(p) &&
				alTruthy(xaAsmProperListP(p)) &&
				symbolp(alHead(p)) &&
				(!(alHead(p) == nil)) &&
				pairp(alTail(p)) &&
				(alTail(alTail(p)) == nil)) {
				return xaRefTypePred(nth(1, p), alHead(p), rtab, tnames, tpset, ctx)
			} else {
				return nil
			}
		}()
		if (r == nil) {
			return xaRefTraitParams(alTail(ps), rtab, tnames, tpset, ctx, alCons(p, pacc), racc)
		} else {
			return xaRefTraitParams(
				alTail(ps),
				rtab,
				tnames,
				tpset,
				ctx,
				alCons([]any{alHead(p), alHead(r)}, pacc),
				alCons([]any{alSym("requires"), alTail(r)}, racc),
			)
		}
	}
}

// Base type and `(ensures pred)` clauses of a refined trait method return, exactly as `xa-ref-rw-ret` rewrites it (a
// refined alias, an inline spec, a nullable `(? T)`, or a two-element `(Alias pred)` over a refined alias) and as
// `xa-ref-rw-values-slots` rewrites each slot of a multi-value `(values T0 T1 ...)` return, or nil when it carries none:
// a plain two-element `(T pred)` return stays in the signature, where the trait lowering compares it as written.
func xaRefTraitRet(rawret any, rtab any, tnames any, tpset any, ctx any) any {
	if alTruthy(xaRefValuesRetP(rawret)) {
		vr := xaRefRwValuesSlots(alTail(rawret), 0, rtab, tnames, tpset, ctx, nil, nil)
		if (alTail(vr) == nil) {
			return nil
		} else {
			return vr
		}
	} else {
		nr := xaRefRwRet(rawret, rtab, tnames, tpset, ctx)
		if ((alEqual(nr, rawret) == nil) &&
			pairp(nr) &&
			alTruthy(xaAsmProperListP(nr)) &&
			alEqual(xaListLen(nr), 2)) {
			return alCons(alHead(nr), []any{[]any{alSym("ensures"), nth(1, nr)}})
		} else {
			return nil
		}
	}
}

// Lowercased names of the unit's own REFINED `(type Name (Base b pred ...))` aliases, read from the RAW
// forms. The desugaring rewrites each into a plain `(type Name Base)`, so the interface writer has no other
// way to tell a published refined alias apart from a plain one.
func xaRefRefinedNames(forms any) any {
	return xaRefRefinedNamesLoop(forms, xaRefCollectTnames(forms, nil), nil)
}

// Worker of `xa-ref-refined-names` with the unit's declared type names resolved once.
func xaRefRefinedNamesLoop(forms any, tnames any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(xaRefLow(alHead(f)), "type") &&
			alTruthy(xaAsmProperListP(f)) &&
			alEqual(xaListLen(f), 3) &&
			alEqual(xaRefSpecKind(nth(2, f), tnames, xaRefHdrTpset(nth(1, f))), 2)) {
			return xaRefRefinedNamesLoop(
				alTail(forms),
				tnames,
				alCons(stringDowncase(nth(0, xaParseTypeHdr(nth(1, f), "Type error"))), acc),
			)
		} else {
			return xaRefRefinedNamesLoop(alTail(forms), tnames, acc)
		}
	}
}

// Desugars every refinement type alias, refined parameter, return and struct/ADT field of a unit into the
// inline refinement slots the rest of the pipeline already lowers, before type-alias expansion and therefore
// before contract lowering. Idempotent: a desugared unit declares no refined alias and is returned unchanged.
func xaRefDesugar(forms any) any {
	return xaRefDesugarIf(forms, nil)
}

// Lowers every refined `lambda` nested in an alias predicate once, up front, so each expansion carries the checks
// the lambda pass gives any other lambda. The guards a refined `lambda` binder synthesizes are never walked again,
// so such an inner refinement went unchecked at -O1 and reached the -O2 pre-checks as a malformed parameter.
func xaRefLowerLams(names any, src any, tnames any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		return xaRefLowerLams(
			alTail(names),
			src,
			tnames,
			xaAvlPut(alHead(names), xaRefLowerLvs(xaSbGetVal(alHead(names), src), tnames, nil), acc),
		)
	}
}

// `xa-ref-lower-lams` over the `(binder . predicates)` levels of one resolved alias.
func xaRefLowerLvs(lvs any, tnames any, acc any) any {
	if (lvs == nil) {
		return reverse(acc)
	} else {
		return xaRefLowerLvs(
			alTail(lvs),
			tnames,
			alCons(alCons(alHead(alHead(lvs)), xaRefLamEval(alTail(alHead(lvs)), nil, tnames, nil, nil, nil)), acc),
		)
	}
}

// The record alias table with the field spec predicates of every record lowered up front, as `xa-ref-lower-lams` lowers
// a refined alias's, a generic alias's under its own type parameters. The lambda pass synthesizes a `let`, `bind` or
// `lambda` binder's record check from this table and never walks that check again, so `(let (((z Even) p)) t)` or a
// refined `lambda` in a record alias's field spec waived `Even` on such a binder. The definition contracts read the
// table as written: the lambda pass walks them afterwards. A record alias's predicates name no record alias and no
// container alias that reaches one (`xa-ref-chk-rec-self`), so `rtab1`, the lowered refined aliases with the lowered
// container alias table (`xa-ref-lower-ctab`), is all they need: lowered without the container table, a field spec's
// `(let (((v Evens) ...)) t)` checked no element of `v`.
func xaRefLowerRatab(ks any, ratab any, rtab1 any, tnames any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		e := xaSbGetVal(alHead(ks), ratab)
		return xaRefLowerRatab(
			alTail(ks),
			ratab,
			rtab1,
			tnames,
			xaAvlPut(
				alHead(ks),
				func() any {
					if alTruthy(xaRecTypeP(e)) {
						return xaRefLowerRec(e, rtab1, tnames, nil)
					} else if (alTruthy(xaRecPaliasP(e)) && alTruthy(xaRecTypeP(nth(2, e)))) {
						return []any{
							nth(0, e),
							nth(1, e),
							xaRefLowerRec(nth(2, e), rtab1, tnames, xaStrListToAvl(nth(1, e), nil)),
						}
					} else {
						return e
					}
				}(),
				acc,
			),
		)
	}
}

// A record or container type with every refinement spec among its field and element types, at any depth and under
// `(? ...)`, lowered by the lambda pass under the spec's own scope; every other type is kept as it is (`xa-rec-strip-ref`
// shape).
func xaRefLowerRec(typ any, rtab any, tnames any, tps any) any {
	uw := xaRefUnwrapOpt(typ, 0)
	return xaRefRewrapOpt(xaRefLowerRecCore(alHead(uw), rtab, tnames, tps), alTail(uw))
}

// `xa-ref-lower-rec` of a type with its `(? ...)` wrappers already peeled: a record's field types and a container's
// type arguments are lowered in turn, so a spec inside `(:v (vec (i64 p (let (((z Even) p)) t))))` is lowered too
// (left as written, a `let` or `lambda` binder typed with such a record alias waived `Even`).
func xaRefLowerRecCore(typ any, rtab any, tnames any, tps any) any {
	if alTruthy(xaRecTypeP(typ)) {
		return alCons(alHead(typ), xaRefLowerRecItems(alTail(typ), rtab, tnames, tps, nil))
	} else if (!(xaRefCtrParts(typ, tnames) == nil)) {
		return alCons(alHead(typ), xaRefLowerRecList(alTail(typ), rtab, tnames, tps, nil))
	} else if alEqual(xaRefSpecKind(typ, tnames, tps), 2) {
		return alCons(alHead(typ), alCons(nth(1, typ), xaRefLamEval(alTail(alTail(typ)), rtab, tnames, tps, nil, nil)))
	} else {
		return typ
	}
}

// `xa-ref-lower-rec` over each type argument of a container annotation (a length index is kept as it is).
func xaRefLowerRecList(xs any, rtab any, tnames any, tps any, acc any) any {
	if (pairp(xs) == nil) {
		return xaRevPrepend(acc, xs)
	} else {
		return xaRefLowerRecList(
			alTail(xs),
			rtab,
			tnames,
			tps,
			alCons(xaRefLowerRec(alHead(xs), rtab, tnames, tps), acc),
		)
	}
}

// Lowers the field types of a record form's items (`(:k T)`, `(:k :opt T)`), keeping `&open` and its row.
func xaRefLowerRecItems(items any, rtab any, tnames any, tps any, acc any) any {
	if (pairp(items) == nil) {
		return xaRevPrepend(acc, items)
	} else if alTruthy(xaRecSymIsP(alHead(items), "&open")) {
		return xaRevPrepend(acc, items)
	} else if (pairp(alHead(items)) &&
		alTruthy(xaAsmProperListP(alHead(items))) &&
		alEqual(xaListLen(alHead(items)), 2)) {
		return xaRefLowerRecItems(
			alTail(items),
			rtab,
			tnames,
			tps,
			alCons([]any{alHead(alHead(items)), xaRefLowerRec(nth(1, alHead(items)), rtab, tnames, tps)}, acc),
		)
	} else if (pairp(alHead(items)) &&
		alTruthy(xaAsmProperListP(alHead(items))) &&
		alEqual(xaListLen(alHead(items)), 3)) {
		return xaRefLowerRecItems(
			alTail(items),
			rtab,
			tnames,
			tps,
			alCons([]any{
				alHead(alHead(items)),
				nth(1, alHead(items)),
				xaRefLowerRec(nth(2, alHead(items)), rtab, tnames, tps),
			}, acc),
		)
	} else {
		return xaRefLowerRecItems(alTail(items), rtab, tnames, tps, alCons(alHead(items), acc))
	}
}

// Audits the field specs of every record alias declaration under the alias's own scope, as alien-eval walks its
// declarations (`xae-t12-sc-push-decl`): each refined `let`, `bind` or `lambda` nested in them takes the hygiene and
// type-parameter checks (`xa-ref-hy-walk`), so `(type (R a) (record (:k (i64 p (let (((b (i64 a (> a 0))) p)) t)))))`
// fails at its declaration, as the same spec in a generic definition does, and not only where `(R (list i64))` expands
// it. `tn` carries no record alias table, so a field naming another record alias is left to that alias's own audit.
func xaRefChkRecDecls(forms any, rtab any, tn any) any {
	if (forms == nil) {
		return true
	} else if alTruthy(xaRefRecAliasFormP(alHead(forms))) {
		_w := xaRefHyWalk(
			xaRefHyPushSpec(
				nth(2, alHead(forms)),
				alCons(nil, xaRefHdrTpset(nth(1, alHead(forms)))),
				tn,
				nil,
			),
			rtab,
			tn,
		)
		return xaRefChkRecDecls(alTail(forms), rtab, tn)
	} else {
		return xaRefChkRecDecls(alTail(forms), rtab, tn)
	}
}

// Rejects an exported refined alias whose predicate reaches a name its module keeps private. The predicate is
// expanded at every use site, and code outside the module may not name a non-exported symbol, so exporting `Even`
// over a `def-` helper `even-p` compiled yet left `geo/Even` unusable everywhere outside `geo`. An exported record or
// container alias takes the same check over the field and element specs its uses expand (`xa-ref-chk-exported-recs`).
func xaRefChkExported(forms any, names any, rtab any, tn any) any {
	pm := nth(1, xaModFindPrivmeta(forms, nil, nil, nil, nil))
	if (pm == nil) {
		return true
	} else {
		return alAnd(
			xaRefChkExportedLoop(names, rtab, pm),
			func() any {
				return xaRefChkExportedRecs(forms, rtab, tn, pm)
			},
		)
	}
}

// Worker of `xa-ref-chk-exported` over the unit's alias names; a top-level or private alias is exempt.
func xaRefChkExportedLoop(names any, rtab any, pm any) any {
	if (names == nil) {
		return true
	} else {
		nm := stringDowncase(alHead(names))
		sl := xaModLastSlash(nm, 0, -1)
		hit := func() any { if ((sl < 0) || (!(xaModPrivHit(nm, pm) == nil))) { return nil }; return xaRefPrivHit([]any{xaSbGetVal(alHead(names), rtab)}, pm) }()
		if (hit == nil) {
			return xaRefChkExportedLoop(alTail(names), rtab, pm)
		} else {
			return xaRefExportedErr(nm, hit)
		}
	}
}

// Raises the diagnostic for exported alias `nm` reaching the private `(name . module)` symbol `hit`.
func xaRefExportedErr(nm any, hit any) any {
	pn := alHead(hit)
	psl := xaModLastSlash(pn, 0, -1)
	mem := func() any { if (psl < 0) { return pn }; return alSub(pn, (psl + 1), alLen(pn)) }()
	panic(alCat("Module error: exported refined type alias ", alCat(nm, alCat(" calls private symbol ", alCat(mem, alCat(" of module ", alCat(alTail(hit), alCat("; export ", alCat(mem, " or keep the alias private")))))))))
}

// Rejects an exported record alias or container alias whose field or element specs reach a name its module keeps private
// (`xa-ref-rec-reach`), as `xa-ref-chk-exported-loop` rejects a refined alias: every use outside the module expands
// them, so `(type Cfg (record (:port (i64 p (pos-p p)))))` over a `def-` helper `pos-p` failed "symbol pos-p is not
// exported" in every single-unit build while `--xao-cache` and alien-eval called the private helper from outside the
// module, and an exported `(type Evens (vec PrivEven))` or `(:v (vec PrivEven))` field went unaudited.
func xaRefChkExportedRecs(forms any, rtab any, tn any, pm any) any {
	if (forms == nil) {
		return true
	} else if (alTruthy(xaRefRecAliasFormP(alHead(forms))) ||
		alTruthy(xaRefCtrAliasFormP(alHead(forms), rtab))) {
		f := alHead(forms)
		nm := xaRefTypeFormName(nth(1, f))
		hit := func() any {
			if ((xaModLastSlash(nm, 0, -1) < 0) || (!(xaModPrivHit(nm, pm) == nil))) {
				return nil
			} else {
				return xaRefPrivHit(
					xaRefRecReach([]any{nth(2, f)}, nil, rtab, tn, xaRefHdrTpset(nth(1, f)), nil, 0),
					pm,
				)
			}
		}()
		if (hit == nil) {
			return xaRefChkExportedRecs(alTail(forms), rtab, tn, pm)
		} else {
			return xaRefExportedErr(nm, hit)
		}
	} else {
		return xaRefChkExportedRecs(alTail(forms), rtab, tn, pm)
	}
}

// True for a `(type Name T)` declaration of a container alias the table of `rtab` keeps (`xa-ref-collect-ctr-aliases`).
func xaRefCtrAliasFormP(f any, rtab any) any {
	return alAnd(
		pairp(f),
		func() any {
			return alAnd(
				symbolp(alHead(f)),
				func() any {
					return alAnd(
						alEqual(xaRefLow2(alHead(f)), "type"),
						func() any {
							return alAnd(
								xaAsmProperListP(f),
								func() any {
									return (alEqual(xaListLen(f), 3) &&
										symbolp(nth(1, f)) &&
										(!(nth(1, f) == nil)) &&
										(!(xaSbGetVal(xaRefLow(nth(1, f)), xaSbGetVal(" ?ctralias", rtab)) == nil)))
								},
							)
						},
					)
				},
			)
		},
	)
}

// The code a record or container type's check expands, as a list of predicate trees: the predicates of each refinement
// spec among its field, key and element types plus the levels of its refined alias base, the levels of each refined
// alias field type, and those of every record alias (`xa-rec-refine-target`) and container alias a field or element
// names, each alias expanded once (at most 512 steps); a container's key and element types are read in turn.
func xaRefRecReach(todo any, seen any, rtab any, tn any, tps any, acc any, n any) any {
	if ((todo == nil) || (n > 512)) {
		return acc
	} else {
		u := alHead(xaRefUnwrapOpt(alHead(todo), 0))
		rt := func() any { if alTruthy(xaRecTypeP(u)) { return nil }; return xaRecRefineTarget(u, xaSbGetVal(" ?recalias", rtab)) }()
		key := xaRefLow2(func() any { if pairp(u) { return alHead(u) }; return u }())
		ct := func() any { if ((!(rt == nil)) || (symbolp(u) == nil) || (!(xaSbHasP(key, tps) == nil))) { return nil }; return xaSbGetVal(key, xaSbGetVal(" ?ctralias", rtab)) }()
		if (alTruthy(xaRecTypeP(u)) || (!(xaRefCtrElems(u, tn) == nil))) {
			return xaRefRecReach(
				xaAppendFast(xaRefTypeKids(u, tn), alTail(todo)),
				seen,
				rtab,
				tn,
				tps,
				acc,
				(n + 1),
			)
		} else if (((!(rt == nil)) || (!(ct == nil))) && (!(xaSbHasP(key, seen) == nil))) {
			return xaRefRecReach(alTail(todo), seen, rtab, tn, tps, acc, (n + 1))
		} else if (!(rt == nil)) {
			return xaRefRecReach(
				xaAppendFast(xaRefRecLeaves([]any{rt}, nil), alTail(todo)),
				xaAvlPut(key, true, seen),
				rtab,
				tn,
				tps,
				acc,
				(n + 1),
			)
		} else if (!(ct == nil)) {
			return xaRefRecReach(alCons(ct, alTail(todo)), xaAvlPut(key, true, seen), rtab, tn, tps, acc, (n + 1))
		} else if alEqual(xaRefSpecKind(u, tn, tps), 2) {
			return xaRefRecReach(
				alTail(todo),
				seen,
				rtab,
				tn,
				tps,
				alCons(alTail(alTail(u)), alCons(xaSbGetVal(key, rtab), acc)),
				(n + 1),
			)
		} else if (symbolp(u) && (!(u == nil))) {
			return xaRefRecReach(alTail(todo), seen, rtab, tn, tps, alCons(xaSbGetVal(key, rtab), acc), (n + 1))
		} else {
			return xaRefRecReach(alTail(todo), seen, rtab, tn, tps, acc, (n + 1))
		}
	}
}

// First symbol of a tree that the module privacy map marks private, as its `(name . module)` hit, or nil.
func xaRefPrivHit(stk any, pm any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		if pairp(x) {
			return xaRefPrivHit(alCons(alHead(x), alCons(alTail(x), alTail(stk))), pm)
		} else if (symbolp(x) && (!(x == nil)) && (!(xaModPrivHit(xaRefLow(x), pm) == nil))) {
			return xaModPrivHit(xaRefLow(x), pm)
		} else {
			return xaRefPrivHit(alTail(stk), pm)
		}
	}
}

// `xa-ref-desugar` seeded with the sibling interface metas `ifm`, so an alias refined in another compilation unit
// keeps its predicate here; a unit with foreign refinement marks always runs the pass, which also validates them.
// Top-level forms are rewritten with the plain tables (`xa-ref-rw-top`); the lambda pass then reads the record aliases
// with their field specs lowered and the record alias table in its type names (`xa-ref-build-tabs`), for the use-site
// walk of those field specs (`xa-ref-hy-push-recal`).
func xaRefDesugarIf(forms any, ifm any) any {
	ft := xaRefForeignTabs(ifm, nil, nil)
	if ((alHead(ft) == nil) && (alTail(ft) == nil) && (xaRefNeedsP(forms) == nil)) {
		return forms
	} else {
		bt := xaRefBuildTabs(forms, ft, xaRefForeignTnames(ifm, nil))
		top := xaRefRwTop(forms, nth(0, bt), nth(1, bt), nil)
		return xaMpatRefMark(xaRefCtrAddHelpers(xaRefRwLams(top, nth(2, bt), nth(3, bt), nil)), nth(0, bt))
	}
}

// True for the field-spec tail shapes `xa-mac-validate-fields` accepts: nothing, or exactly one refinement
// predicate.
func xaRefFieldTailOkP(tl any) any {
	return ((tl == nil) || (pairp(tl) && (alTail(tl) == nil) && pairp(alHead(tl))))
}

// Constructor parameter of one field spec, carrying the field invariant as an inline refinement so the
// generated `make-<T>` gets a `requires` for every refined field.
func xaRefMkParam(sp any) any {
	if ((pairp(sp) && pairp(alTail(sp))) == nil) {
		return xaMacFieldName(sp)
	} else if (xaAirVParamFacts(sp) == nil) {
		return []any{alHead(sp), nth(1, sp)}
	} else {
		return []any{alHead(sp), nth(1, sp), xaAirVParamFacts(sp)}
	}
}

// Accessor return annotation of one field spec: a refined field returns `(T pred)`, which the contract lowering
// turns into an `ensures` over `result`.
func xaRefAccRet(sp any) any {
	p := xaAirVParamFacts(sp)
	if (p == nil) {
		return nth(1, sp)
	} else {
		return []any{nth(1, sp), xaRefBindPred(p, alHead(sp), alSym("result"))}
	}
}

// Updater value parameter of one field spec: a refined field gives `<T>-with-<field>` a `requires` on the new
// value under the updater's own binder name.
func xaRefUpdParam(sp any, vsym any) any {
	p := xaAirVParamFacts(sp)
	if (p == nil) {
		return []any{vsym, nth(1, sp)}
	} else {
		return []any{vsym, nth(1, sp), xaRefBindPred(p, alHead(sp), vsym)}
	}
}

// Declared type name inside a `"struct:<name>"` tag, the spelling the encapsulation diagnostic names.
func xaRefTypeNm(v any) any {
	if (stringp(v) && (alLen(v) >= 7) && alTruthy(stringEqAt(v, 0, "struct:"))) {
		return alSub(v, 7, alLen(v))
	} else {
		return v
	}
}

// Rejects `vec-set` / `put` into a declared struct or ADT value, sealing the forgery hole that let a write
// build a value of a declared type that its constructor would never produce. No caller is exempt: the
// generated updater rebuilds the value through its constructor op instead of storing into it.
func xaRefVecsetSeal(hn any, name any) any {
	panic(alCat("Type error: ", alCat(hn, alCat(" cannot mutate or forge struct/ADT value of type ", alCat(name, alCat("; use constructor or ", alCat(name, "-with-<field>")))))))
}

// Declared struct or ADT name of one closed-union member, or nil when the member names no declared type.
func xaRefUnionMemNm(m any, st0 any) any {
	nm := func() any {
		if (stringp(m) && alTruthy(xaRefPrefixP(m, "struct:"))) {
			return alSub(m, 7, alLen(m))
		} else if (pairp(m) && alEqual(alHead(m), "g") && stringp(nth(1, m))) {
			return nth(1, m)
		} else {
			return nil
		}
	}()
	if ((nm == nil) || (xaSbGetVal(alCat(" ?typmeta:", nm), st0) == nil)) {
		return nil
	} else {
		return nm
	}
}

// Node budget of the write-seal type walk, so a pathological type code can never make the seal loop.
func xaRefSealLim() any {
	return 4096
}

// Direct children of a union-shaped type code: the member list of a closed union `("or" (m ...))`, both
// sides of the two-sided join `("u" t1 t2)` that `pfold` and friends build, and the inner type of a
// nullable `("?" t)`. Nil for every other type code, which the struct and ADT paths own.
func xaRefUnionParts(t0 any) any {
	if (pairp(t0) == nil) {
		return nil
	} else if (alEqual(alHead(t0), "or") && pairp(alTail(t0)) && pairp(nth(1, t0))) {
		return nth(1, t0)
	} else if (alEqual(alHead(t0), "u") && pairp(alTail(t0))) {
		return alTail(t0)
	} else if (alEqual(alHead(t0), "?") && pairp(alTail(t0))) {
		return alTail(t0)
	} else {
		return nil
	}
}

// Seals the first declared struct or ADT reachable through the union wrappers of a written type, opening
// `("or" ...)`, `("u" t1 t2)` and `("?" ...)` as it goes. A worklist rather than recursion, so a union
// nested inside a union (a `pfold` accumulator joined with an optional, say) is opened to the same depth.
func xaRefVecsetSealStk(stk any, hn any, st0 any, n any) any {
	if (stk == nil) {
		return true
	} else if (n > xaRefSealLim()) {
		return true
	} else {
		m := alHead(stk)
		nm := xaRefUnionMemNm(m, st0)
		if (nm == nil) {
			return xaRefVecsetSealStk(xaAppendFast(xaRefUnionParts(m), alTail(stk)), hn, st0, (n + 1))
		} else {
			return xaRefVecsetSeal(hn, nm)
		}
	}
}

// Union entry point of the write seal; a non-union type is left to the struct and ADT paths.
func xaRefVecsetOrSeal(hn any, t0 any, st0 any) any {
	return xaRefVecsetSealStk(xaRefUnionParts(t0), hn, st0, 0)
}

// Resolves one `!e` token of an alias body against the substitution map, returning the effect argument the
// instantiation bound to it, or the token unchanged when the alias does not parameterize it.
func xaTaSubEffTok(x any, submap any) any {
	if (symbolp(x) == nil) {
		return x
	} else {
		hit := xaAvlGet(stringDowncase(alStr(x)), submap)
		if (hit == nil) {
			return x
		} else {
			return alTail(hit)
		}
	}
}

// Substitutes effect arguments into every item of an `(!c1 !e ...)` effect list, splicing a list-valued
// argument in place and dropping `!pure` (the empty effect), which may not appear inside an effect list.
func xaTaSubEffList(xs any, submap any, acc any) any {
	if (pairp(xs) == nil) {
		return reverse(acc)
	} else {
		v := xaTaSubEffTok(alHead(xs), submap)
		if (v == nil) {
			return xaTaSubEffList(alTail(xs), submap, acc)
		} else if (symbolp(v) && alEqual(stringDowncase(alStr(v)), "!pure")) {
			return xaTaSubEffList(alTail(xs), submap, acc)
		} else if (pairp(v) && alTruthy(xaAsmProperListP(v))) {
			return xaTaSubEffList(alTail(xs), submap, xaRevPrepend(v, acc))
		} else {
			return xaTaSubEffList(alTail(xs), submap, alCons(v, acc))
		}
	}
}

// Substitutes the instantiated effect arguments into the `eff` slot of a `(fn (A ...) R eff)` inside a type
// alias body, so `(type (Handler !e) (fn (i64) i64 !e))` expands to `(fn (i64) i64 !pure)` at `(Handler !pure)`
// and to `(fn (i64) i64 !io)` at `(Handler !io)`. Without it the alias leaves an out-of-scope `!e` behind,
// which both rejects legitimate parameters and silently casts an effectful callback to a pure one.
func xaTaSubEff(eff any, submap any) any {
	if (submap == nil) {
		return eff
	} else {
		r := func() any {
			if symbolp(eff) {
				return xaTaSubEffTok(eff, submap)
			} else if (pairp(eff) && alTruthy(xaAsmProperListP(eff))) {
				l := xaTaSubEffList(eff, submap, nil)
				if (l == nil) {
					return alSym("!pure")
				} else {
					return l
				}
			} else {
				return eff
			}
		}()
		if alTruthy(xaFnEffSyntaxP(r)) {
			return r
		} else {
			panic("Type error: a type alias effect parameter needs an effect argument")
		}
	}
}

// Fast pre-scan checking whether an expression tree contains any `__xa_contract_assert` or `__xa_contract_check`
// marker. The worklist holds element forms only, so a list tail such as the `(quasiquote ...)` of
// `(list quasiquote (let ...))` is never read as a form and skipped with the marker inside it.
func xaRefHasAssertP(stk any) any {
	if (stk == nil) {
		return nil
	} else if (pairp(alHead(stk)) == nil) {
		return xaRefHasAssertP(alTail(stk))
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		hd := alHead(x)
		if (alEq(hd, alSym("quote")) || alEq(hd, alSym("quasiquote"))) {
			return xaRefHasAssertP(rem)
		} else if (alEq(hd, alSym("__xa_contract_assert")) || alEq(hd, alSym("__xa_contract_check"))) {
			return true
		} else if (symbolp(hd) && (!(hd == nil)) && (xaRefLamHeadKind(hd) == 1)) {
			return xaRefHasAssertP(rem)
		} else {
			rem1 := xaRefLamPushSpine(alTail(x), rem)
			return xaRefHasAssertP(func() any { if pairp(hd) { return alCons(hd, rem1) }; return rem1 }())
		}
	}
}

// Explicit-stack post-order walk lowering every `(__xa_contract_assert pred msg)` marker to an active
// `(if pred nil (__xa_contract_fail msg))` check when `check-p` is non-nil, or erasing it to `nil` otherwise, and
// every `__xa_contract_check` write-check marker through `xa-ref-lower-check`. `elem` marks an element form: only one
// is a quoted datum or a marker, never a list tail.
func xaRefLowerAssertEv(x any, checkP any, elem any, kstk any) any {
	if (pairp(x) == nil) {
		return xaRefLowerAssertCont(x, checkP, kstk)
	} else if (alTruthy(elem) &&
		symbolp(alHead(x)) &&
		alTruthy(xaStrIn(xaRefLow(alHead(x)), "quote", "quasiquote"))) {
		return xaRefLowerAssertCont(x, checkP, kstk)
	} else {
		return xaRefLowerAssertEv(alHead(x), checkP, true, alCons([]any{0, alTail(x), elem}, kstk))
	}
}

// Continuation machine of `xa-ref-lower-assert-ev`, rewriting completed `__xa_contract_assert` and
// `__xa_contract_check` element nodes.
func xaRefLowerAssertCont(val any, checkP any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		if alEqual(alHead(fr), 0) {
			return xaRefLowerAssertEv(nth(1, fr), checkP, nil, alCons([]any{1, val, nth(2, fr)}, rem))
		} else {
			node := alCons(nth(1, fr), val)
			out := func() any {
				if (alTruthy(nth(2, fr)) &&
					symbolp(alHead(node)) &&
					alEqual(alStr(alHead(node)), "__xa_contract_assert") &&
					pairp(alTail(node)) &&
					pairp(alTail(alTail(node)))) {
					if alTruthy(checkP) {
						return []any{alSym("if"), nth(1, node), nil, []any{alSym("__xa_contract_fail"), nth(2, node)}}
					} else {
						return nil
					}
				} else if (alTruthy(nth(2, fr)) &&
					symbolp(alHead(node)) &&
					alEqual(alStr(alHead(node)), "__xa_contract_check") &&
					alTruthy(xaAsmProperListP(node)) &&
					alEqual(xaListLen(node), 5)) {
					return xaRefLowerCheck(node, checkP)
				} else {
					return node
				}
			}()
			return xaRefLowerAssertCont(out, checkP, rem)
		}
	}
}

// Lowers one `(__xa_contract_check expr var pred msg)` write-check marker: under `--check-contracts` the value is
// bound once to `var` and returned only when `pred` holds, otherwise the marker erases to `expr` itself.
func xaRefLowerCheck(node any, checkP any) any {
	if alTruthy(checkP) {
		return []any{
			alSym("let"),
			[]any{[]any{nth(2, node), nth(1, node)}},
			[]any{alSym("if"), nth(3, node), nth(2, node), []any{alSym("__xa_contract_fail"), nth(4, node)}},
		}
	} else {
		return nth(1, node)
	}
}

// Entry point lowering `__xa_contract_assert` markers inside `x` only when the fast pre-scan finds one.
func xaRefLowerAsserts(x any, checkP any) any {
	if alTruthy(xaRefHasAssertP([]any{x})) {
		return xaRefLowerAssertEv(x, checkP, true, nil)
	} else {
		return x
	}
}

// `xa-ref-lower-asserts` over each expression of a contract clause list (`requires`, `ensures`, `decreases` and the
// inline parameter and return refinements folded into them), in order. A refined typed `let` or `bind` inside a
// contract, or inside an alias predicate a contract carries, leaves its marker there: lowering only the body spliced
// the bare marker into every `--check-contracts` build ("Unbound variable: __xa_contract_assert").
func xaRefLowerAssertList(xs any, checkP any, acc any) any {
	if (pairp(xs) == nil) {
		return xaRevPrepend(acc, xs)
	} else {
		return xaRefLowerAssertList(alTail(xs), checkP, alCons(xaRefLowerAsserts(alHead(xs), checkP), acc))
	}
}

// Parses a decimal non-negative integer string `s` starting at `idx`, returning the integer value.
func xaParseUintStr(s any, idx any, acc any) any {
	if (idx >= alLen(s)) {
		return acc
	} else {
		c := (charCode(alSub(s, idx, (idx + 1))) - 48)
		if ((c >= 0) && (c <= 9)) {
			return xaParseUintStr(s, (idx + 1), ((acc * 10) + c))
		} else {
			return acc
		}
	}
}

