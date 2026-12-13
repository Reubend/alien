// [Alien pure view (go) | 154 fns, 0 structs | 0 effectful]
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
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic("get: expected map[any]any") }
func alMapGetOr(m any, k any, d any) any {
	mp, ok := m.(map[any]any)
	if !ok {
		panic("map-get-or: expected map")
	}
	if v, found := mp[k]; found {
		return v
	}
	return d
}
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
func alValues(xs ...any) []any { return xs }
func alNarrow[T any](x any) T {
	var zero T
	if x == nil { return zero }
	if v, ok := x.(T); ok { return v }
	switch any(zero).(type) {
	case int64:
		if n, ok := x.(int); ok { return any(int64(n)).(T) }
		if p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }
	case *int64:
		switch n := x.(type) {
		case int64: return any(&n).(T)
		case int: v := int64(n); return any(&v).(T)
		}
	case *string:
		if s, ok := x.(string); ok { return any(&s).(T) }
	case *bool:
		if b, ok := x.(bool); ok { return any(&b).(T) }
	case *float64:
		if f, ok := x.(float64); ok { return any(&f).(T) }
	}
	return x.(T)
}

// Exact match with lib/macros.aln valid-binder-p on lowercased symbol name.
func xafValidMacroBinderP(low any) any {
	if (low == nil) {
		return nil
	} else {
		n := alLen(low)
		if (n == 0) {
			return nil
		} else if alEqual(low, "nil") {
			return nil
		} else if alEqual(low, "|nil") {
			return nil
		} else if alEqual(low, "|") {
			return nil
		} else if alEqual(low, "t") {
			return nil
		} else if (alAt(low, 0) == 58) {
			return nil
		} else if (alAt(low, 0) == 33) {
			return nil
		} else if alEqual(low, "&rest") {
			return nil
		} else if alEqual(low, "quote") {
			return nil
		} else if alEqual(low, "quasiquote") {
			return nil
		} else if alEqual(low, "unquote") {
			return nil
		} else if alEqual(low, "unquote-splicing") {
			return nil
		} else if ((n >= 5) && alEqual(alSub(low, 0, 5), "__xa_")) {
			return nil
		} else if ((n >= 6) && alEqual(alSub(low, 0, 6), "__xam_")) {
			return nil
		} else if ((n >= 7) && alEqual(alSub(low, 0, 7), "xa-std-")) {
			return nil
		} else if (bytesFindByte(low, 0, 47) >= 0) {
			return nil
		} else {
			return true
		}
	}
}

// Check whether a lowercased symbol ends with `#` (auto-gensym suffix syntax).
func xafHasTrailingHashP(low any) any {
	if (low == nil) {
		return nil
	} else {
		n := alLen(low)
		return ((n >= 2) && (alAt(low, alWrap((n - 1))) == 35))
	}
}

// Test whether a CST node is a symbol ending with `#`.
func xafHasTrailingHashNodeP(nd any) any {
	return alAnd(xafIsSymNode(nd), func() any { return xafHasTrailingHashP(alAt(nd, 2)) })
}

// Identify valid auto-gensym names (`foo#`, excluding keywords, caps, and qualified paths).
func xafIsGsSymP(low any) any {
	if (low == nil) {
		return nil
	} else {
		n := alLen(low)
		return ((n >= 2) &&
			(alAt(low, alWrap((n - 1))) == 35) &&
			(!(alAt(low, 0) == 58)) &&
			(!(alAt(low, 0) == 33)) &&
			(bytesFindByte(low, 0, 47) < 0))
	}
}

// Test whether a CST node is a valid auto-gensym symbol.
func xafIsGsNodeP(nd any) any {
	return alAnd(xafIsSymNode(nd), func() any { return xafIsGsSymP(alAt(nd, 2)) })
}

// Extract the parameter name from either a plain symbol or a typed `(name Type)` parameter.
func xafParamLhsSym(nd any) any {
	if alTruthy(xafIsSymNode(nd)) {
		return alAt(nd, 2)
	} else if (alEq(alAt(nd, 0), alSym("list")) &&
		pairp(alAt(nd, 1)) &&
		alTruthy(xafIsSymNode(xafItemNode(alHead(alAt(nd, 1)))))) {
		return alAt(xafItemNode(alHead(alAt(nd, 1))), 2)
	} else {
		return nil
	}
}

// Unwrap the template body of either `` `form `` or `(quasiquote form)`.
func xafQqInner(nd any) any {
	k := alAt(nd, 0)
	if (alEq(k, alSym("quote")) && alEqual(alAt(nd, 1), "`")) {
		return xafItemNode(alAt(nd, 2))
	} else if (alEq(k, alSym("list")) &&
		(xafListLen(alAt(nd, 1)) == 2) &&
		alEqual(xafListHeadLow(nd), "quasiquote")) {
		return xafItemNode(alHead(alTail(alAt(nd, 1))))
	} else {
		return nil
	}
}

// Unwrap the expression inside either `,expr` or `(unquote expr)`.
func xafUnqInner(nd any) any {
	k := alAt(nd, 0)
	if (alEq(k, alSym("quote")) && alEqual(alAt(nd, 1), ",")) {
		return xafItemNode(alAt(nd, 2))
	} else if (alEq(k, alSym("list")) &&
		(xafListLen(alAt(nd, 1)) == 2) &&
		alEqual(xafListHeadLow(nd), "unquote")) {
		return xafItemNode(alHead(alTail(alAt(nd, 1))))
	} else {
		return nil
	}
}

// Detect unquote-splicing forms (`,@x` or `(unquote-splicing x)`), which Tier 2 templates forbid.
func xafIsUnqSpliceP(nd any) any {
	k := alAt(nd, 0)
	return ((alEq(k, alSym("quote")) && alEqual(alAt(nd, 1), ",@")) ||
		(alEq(k, alSym("list")) && alEqual(xafListHeadLow(nd), "unquote-splicing")))
}

// Detect nested quasiquote forms, which Tier 2 template validation rejects.
func xafIsAnyQqP(nd any) any {
	k := alAt(nd, 0)
	return ((alEq(k, alSym("quote")) && alEqual(alAt(nd, 1), "`")) ||
		(alEq(k, alSym("list")) && alEqual(xafListHeadLow(nd), "quasiquote")))
}

// Sum AST node counts across a list of CST items for shrinkage gating.
func xafAstNodeCountItems(items any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		return xafAstNodeCountItems(alTail(items), alWrap((acc + xafAstNodeCount(xafItemNode(alHead(items))))))
	}
}

// Count total CST nodes in a subtree to ensure macro folds strictly reduce AST size.
func xafAstNodeCount(nd any) any {
	k := alAt(nd, 0)
	if alEq(k, alSym("atom")) {
		return 1
	} else if alEq(k, alSym("quote")) {
		return alWrap((1 + xafAstNodeCount(xafItemNode(alAt(nd, 2)))))
	} else if (alEq(k, alSym("list")) || alEq(k, alSym("vec"))) {
		return xafAstNodeCountItems(alAt(nd, 1), 1)
	} else if alEq(k, alSym("dot")) {
		return alWrap((xafAstNodeCountItems(alAt(nd, 1), 1) + xafAstNodeCount(xafItemNode(alAt(nd, 2)))))
	} else {
		return 1
	}
}

// Accumulate comment strings from a trivia list in source order.
func xafCstCmtsAppendTriv(triv any, acc any) any {
	if (triv == nil) {
		return acc
	} else {
		t0 := alHead(triv)
		return xafCstCmtsAppendTriv(
			alTail(triv),
			func() any { if alEq(alHead(t0), alSym("cmt")) { return alCons(alTail(t0), acc) }; return acc }(),
		)
	}
}

// Collect all comments attached to a CST item (leading trivia, inner node, and EOL).
func xafCstItemCmts(it any, acc any) any {
	a1 := xafCstCmtsAppendTriv(xafItemTriv(it), acc)
	a2 := xafCstNodeCmtsAcc(xafItemNode(it), a1)
	eol := xafItemEol(it)
	if (alLen(eol) > 0) {
		return alCons(eol, a2)
	} else {
		return a2
	}
}

// Collect all comments across a sequence of CST items in source order.
func xafCstItemsCmts(items any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		return xafCstItemsCmts(alTail(items), xafCstItemCmts(alHead(items), acc))
	}
}

// Recursively collect every comment inside a CST node to verify lossless preservation.
func xafCstNodeCmtsAcc(nd any, acc any) any {
	k := alAt(nd, 0)
	if alEq(k, alSym("atom")) {
		return acc
	} else if alEq(k, alSym("quote")) {
		return xafCstItemCmts(alAt(nd, 2), acc)
	} else if (alEq(k, alSym("list")) || alEq(k, alSym("vec"))) {
		return xafCstCmtsAppendTriv(alAt(nd, 2), xafCstItemsCmts(alAt(nd, 1), acc))
	} else if alEq(k, alSym("dot")) {
		return xafCstCmtsAppendTriv(
			alAt(nd, 3),
			xafCstItemCmts(alAt(nd, 2), xafCstItemsCmts(alAt(nd, 1), acc)),
		)
	} else {
		return acc
	}
}

// Fast-path check for whether a trivia list holds any `'cmt` entry so macro folding can skip comment-diffing when none exist.
func xafTrivHasCmtP(triv any) any {
	if (triv == nil) {
		return nil
	} else if alEq(alHead(alHead(triv)), alSym("cmt")) {
		return true
	} else {
		return xafTrivHasCmtP(alTail(triv))
	}
}

// Check whether a CST item carries leading, end-of-line, or nested comments so lossless folding can short-circuit on comment-free nodes.
func xafCstItemHasCmtsP(it any) any {
	return alOr(
		xafTrivHasCmtP(xafItemTriv(it)),
		func() any {
			return alOr((alLen(xafItemEol(it)) > 0), func() any { return xafCstHasCmtsP(xafItemNode(it)) })
		},
	)
}

// Return true on the first CST item in a list that contains any comment.
func xafCstItemsHasCmtsP(items any) any {
	if (items == nil) {
		return nil
	} else if alTruthy(xafCstItemHasCmtsP(alHead(items))) {
		return true
	} else {
		return xafCstItemsHasCmtsP(alTail(items))
	}
}

// Recursively detect whether any comment lives inside a CST node (quotes, lists, vectors, and dotted pairs).
func xafCstHasCmtsP(nd any) any {
	k := alAt(nd, 0)
	if alEq(k, alSym("atom")) {
		return nil
	} else if alEq(k, alSym("quote")) {
		return xafCstItemHasCmtsP(alAt(nd, 2))
	} else if (alEq(k, alSym("list")) || alEq(k, alSym("vec"))) {
		return alOr(xafTrivHasCmtP(alAt(nd, 2)), func() any { return xafCstItemsHasCmtsP(alAt(nd, 1)) })
	} else if alEq(k, alSym("dot")) {
		return alOr(
			xafTrivHasCmtP(alAt(nd, 3)),
			func() any {
				return alOr(xafCstItemHasCmtsP(alAt(nd, 2)), func() any { return xafCstItemsHasCmtsP(alAt(nd, 1)) })
			},
		)
	} else {
		return nil
	}
}

// Return the ordered list of all comment strings inside a CST node for equality checking.
func xafCstNodeCmts(nd any) any {
	return reverse(xafCstNodeCmtsAcc(nd, nil))
}

// Check whether a trait method declaration or an impl member definition in this file binds a name.
// This set only ever blocks a fold (a call to such a name resolves to the method, not to a macro);
// it is deliberately separate from `topdefs`, which `xaf-tmpl-sym-mod-unsafe-p` also reads to permit folds.
// local
func xafTimShadowedP(sym any, bound any) any {
	if ((sym == nil) || (bound == nil)) {
		return nil
	} else {
		m := alGet(bound, "__xaf_tim_defs__")
		return ((!(m == nil)) && (!(alGet(m, sym) == nil)))
	}
}

// Verify a core operator or target macro name is not shadowed by locals, top-level defs, or macros.
func xafCoreUnshadowedP(sym any, bound any, fctx any) any {
	topdefs := alAt(fctx, 2)
	mcnts := alAt(fctx, 3)
	return ((alGet(bound, sym) == nil) &&
		(alGet(topdefs, sym) == nil) &&
		(alGet(mcnts, sym) == nil) &&
		(!(alTruthy(xafTimShadowedP(sym, bound)))) &&
		(!(alTruthy(xafHasMacP(sym, bound)))))
}

// Whitelist side-effect-free pure operations safe to duplicate when collapsing repeated macro parameters.
func xafPureOpP(hn any) any {
	return (alEqual(hn, "+") ||
		alEqual(hn, "-") ||
		alEqual(hn, "*") ||
		alEqual(hn, "fx+") ||
		alEqual(hn, "fx-") ||
		alEqual(hn, "fx*") ||
		alEqual(hn, "f64+") ||
		alEqual(hn, "f64-") ||
		alEqual(hn, "f64*") ||
		alEqual(hn, "bitand") ||
		alEqual(hn, "bitor") ||
		alEqual(hn, "bitxor") ||
		alEqual(hn, "shl") ||
		alEqual(hn, "shr") ||
		alEqual(hn, "fxand") ||
		alEqual(hn, "fxor") ||
		alEqual(hn, "fxxor") ||
		alEqual(hn, "fxshl") ||
		alEqual(hn, "fxshr") ||
		alEqual(hn, "=") ||
		alEqual(hn, "<") ||
		alEqual(hn, ">") ||
		alEqual(hn, "<=") ||
		alEqual(hn, ">=") ||
		alEqual(hn, "fx=") ||
		alEqual(hn, "fx<") ||
		alEqual(hn, "fx>") ||
		alEqual(hn, "fx<=") ||
		alEqual(hn, "fx>=") ||
		alEqual(hn, "f64=") ||
		alEqual(hn, "f64<") ||
		alEqual(hn, "f64>") ||
		alEqual(hn, "f64<=") ||
		alEqual(hn, "f64>=") ||
		alEqual(hn, "eq") ||
		alEqual(hn, "equal") ||
		alEqual(hn, "null") ||
		alEqual(hn, "not") ||
		alEqual(hn, "pairp") ||
		alEqual(hn, "symbolp") ||
		alEqual(hn, "stringp") ||
		alEqual(hn, "numberp") ||
		alEqual(hn, "vecp") ||
		alEqual(hn, "mapp") ||
		alEqual(hn, "cons") ||
		alEqual(hn, "list") ||
		alEqual(hn, "vec") ||
		alEqual(hn, "len") ||
		alEqual(hn, "cat") ||
		alEqual(hn, "str") ||
		alEqual(hn, "string-downcase") ||
		alEqual(hn, "string-upcase") ||
		alEqual(hn, "reverse") ||
		alEqual(hn, "append") ||
		alEqual(hn, "and") ||
		alEqual(hn, "or") ||
		alEqual(hn, "if"))
}

// Identify built-in core symbols and keywords that remain safe even in scopes with opaque imports.
func xafIsCoreSymP(s any) any {
	return alOr(
		alEqual(s, "t"),
		func() any {
			return alOr(
				alEqual(s, "nil"),
				func() any {
					return alOr(
						alEqual(s, "else"),
						func() any {
							return alOr(
								alEqual(s, "otherwise"),
								func() any {
									return alOr(
										alEqual(s, "_"),
										func() any {
											return alOr(
												((alLen(s) > 0) && (alAt(s, 0) == 58)),
												func() any {
													return alOr(
														xafThreadBadHeadP(s),
														func() any {
															return alOr(
																xafIsCoreFnP(s),
																func() any {
																	return alOr(
																		xafPureOpP(s),
																		func() any {
																			return alOr(
																				alEqual(s, "f64/"),
																				func() any {
																					return alOr(
																						alEqual(s, "bytes-concat"),
																						func() any {
																							return alOr(
																								alEqual(s, "bytes-find-byte"),
																								func() any {
																									return alOr(
																										alEqual(s, "string-find"),
																										func() any {
																											return alOr(
																												alEqual(s, "char-code-at"),
																												func() any {
																													return alOr(
																														alEqual(s, "read-file"),
																														func() any {
																															return alOr(
																																alEqual(s, "write-file"),
																																func() any {
																																	return alOr(
																																		alEqual(s, "map-keys"),
																																		func() any {
																																			return alOr(
																																				alEqual(s, "map-len"),
																																				func() any {
																																					return alOr(
																																						alEqual(s, "map-get"),
																																						func() any {
																																							return alOr(
																																								alEqual(s, "map-has"),
																																								func() any {
																																									return alOr(
																																										alEqual(s, "map-put"),
																																										func() any {
																																											return alOr(
																																												alEqual(s, "map-del"),
																																												func() any {
																																													return alOr(
																																														alEqual(s, "make-map"),
																																														func() any {
																																															return alOr(
																																																alEqual(s, "vec-len"),
																																																func() any {
																																																	return alOr(
																																																		alEqual(s, "vec-ref"),
																																																		func() any {
																																																			return alOr(
																																																				xafT21VecBuiltinP(s),
																																																				func() any {
																																																					return (alEqual(s, "pvecp") ||
																																																						alEqual(s, "pvec-empty") ||
																																																						alEqual(s, "pvec-len") ||
																																																						alEqual(s, "pvec-ref") ||
																																																						alEqual(s, "pvec-set") ||
																																																						alEqual(s, "pvec-push") ||
																																																						alEqual(s, "i64") ||
																																																						alEqual(s, "f64") ||
																																																						alEqual(s, "num") ||
																																																						alEqual(s, "number") ||
																																																						alEqual(s, "bool") ||
																																																						alEqual(s, "any") ||
																																																						alEqual(s, "pvec") ||
																																																						alEqual(s, "f64-vec") ||
																																																						alEqual(s, "i64-vec") ||
																																																						alEqual(s, "f32-vec") ||
																																																						alEqual(s, "i32-vec") ||
																																																						alEqual(s, "u8-vec"))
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

// Reject template symbols that module qualification or opaque imports could rebind at expansion time.
func xafTmplSymModUnsafeP(sym any, fctx any) any {
	if ((fctx == nil) || (sym == nil)) {
		return nil
	} else {
		sl := xafFindLastSlash(sym, alWrap((alLen(sym) - 1)))
		if ((sl > 0) && (!(alEqual(sym, "/"))) && (!(alEqual(sym, "fx/"))) && (!(alEqual(sym, "f64/")))) {
			return alHas(alAt(fctx, 6), alSub(sym, 0, sl))
		} else {
			modLocals := alAt(fctx, 4)
			impSyms := alAt(fctx, 5)
			hasOpaque := alAt(fctx, 7)
			fileTopdefs := alAt(fctx, 8)
			return alOr(
				((!(modLocals == nil)) && alHas(modLocals, sym)),
				func() any {
					return alOr(
						alHas(impSyms, sym),
						func() any {
							return alAnd(
								hasOpaque,
								func() any {
									return ((!alTruthy(xafIsCoreSymP(sym))) && (!(alHas(fileTopdefs, sym))))
								},
							)
						},
					)
				},
			)
		}
	}
}

// Reject literal binders in templates or `when-let` that would shadow module-local or imported symbols.
func xafBinderModUnsafeP(v any, fctx any) any {
	if ((fctx == nil) || (v == nil)) {
		return nil
	} else {
		modLocals := alAt(fctx, 4)
		impSyms := alAt(fctx, 5)
		hasOpaque := alAt(fctx, 7)
		return alOr(
			hasOpaque,
			func() any {
				return (((!(modLocals == nil)) && alHas(modLocals, v)) || alHas(impSyms, v))
			},
		)
	}
}

// Verify a `match` pattern binds no symbol (including Wave-T18 record puns and typed patterns)
// that collides with module-local or imported names.
func xafPatBindersModOkP(patNd any, fctx any) any {
	if (fctx == nil) {
		return true
	} else {
		return xafAllP(
			mapKeys(xafBindPatVars(patNd, map[any]any{})),
			func(v any) any {
				return (alEqual(v, "t") || (!(alTruthy(xafBinderModUnsafeP(v, fctx)))))
			},
		)
	}
}

// Check that every argument item in a call is provably side-effect-free.
func xafExprPureItemsP(items any, bound any, fctx any) any {
	if (items == nil) {
		return true
	} else if alTruthy(xafExprPureP(xafItemNode(alHead(items)), bound, fctx)) {
		return xafExprPureItemsP(alTail(items), bound, fctx)
	} else {
		return nil
	}
}

// Determine if an expression is provably pure so duplicating it across repeated macro parameters preserves semantics.
func xafExprPureP(nd any, bound any, fctx any) any {
	k := alAt(nd, 0)
	if alEq(k, alSym("atom")) {
		return true
	} else if alEq(k, alSym("quote")) {
		return alEqual(alAt(nd, 1), "'")
	} else if alEq(k, alSym("vec")) {
		return true
	} else if alEq(k, alSym("list")) {
		items := alAt(nd, 1)
		if (items == nil) {
			return nil
		} else {
			hn := xafSymLow(xafItemNode(alHead(items)))
			if (hn == nil) {
				return nil
			} else if alEqual(hn, "quote") {
				return xafCoreUnshadowedP("quote", bound, fctx)
			} else if (alTruthy(xafPureOpP(hn)) &&
				alTruthy(xafCoreUnshadowedP(hn, bound, fctx)) &&
				(!(alTruthy(xafIsUserMacP(hn, bound))))) {
				return xafExprPureItemsP(alTail(items), bound, fctx)
			} else {
				return nil
			}
		}
	} else {
		return nil
	}
}

// Add all pattern-bound variables across a list of sub-patterns to the lexical bound map.
func xafBindPatVarsItems(items any, bound any) any {
	if (items == nil) {
		return bound
	} else {
		return xafBindPatVarsItems(alTail(items), xafBindPatVars(xafItemNode(alHead(items)), bound))
	}
}

// Collect variables bound by a `match` pattern into the lexical scope map.
func xafBindPatVars(patNd any, bound any) any {
	k := alAt(patNd, 0)
	if alEq(k, alSym("atom")) {
		if alTruthy(xafIsSymNode(patNd)) {
			low := alAt(patNd, 2)
			if (alEqual(low, "_") || alEqual(low, "nil") || ((alLen(low) > 0) && (alAt(low, 0) == 58))) {
				return bound
			} else {
				return alPut(bound, low, true)
			}
		} else {
			return bound
		}
	} else if alEq(k, alSym("quote")) {
		return bound
	} else if alEq(k, alSym("vec")) {
		return xafBindPatVarsItems(alAt(patNd, 1), bound)
	} else if alEq(k, alSym("dot")) {
		return xafBindPatVars(xafItemNode(alAt(patNd, 2)), xafBindPatVarsItems(alAt(patNd, 1), bound))
	} else if alEq(k, alSym("list")) {
		items := alAt(patNd, 1)
		if (items == nil) {
			return bound
		} else {
			hn := xafSymLow(xafItemNode(alHead(items)))
			if alEqual(hn, "quote") {
				return bound
			} else if (alEqual(hn, ":") && pairp(alTail(items))) {
				return xafBindPatVars(xafItemNode(alHead(alTail(items))), bound)
			} else if alEqual(hn, "record") {
				return xafT18BindRecPatVars(alTail(items), bound)
			} else {
				return xafBindPatVarsItems(alTail(items), bound)
			}
		}
	} else {
		return bound
	}
}

// Scope definition & macro harvesting for Tier 1 and Tier 2
// Extract the type or field name from either a plain symbol or parameterized `(Name T...)` header.
func xafTypeHdrName(nd any) any {
	if alTruthy(xafIsSymNode(nd)) {
		return alAt(nd, 2)
	} else if (alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1))) {
		return xafSymLow(xafItemNode(alHead(alAt(nd, 1))))
	} else {
		return nil
	}
}

// Resolve one generic header element to its type variable: bare `a` or constrained `(a Ord Show)`.
// Returns nil for `!`-prefixed effect variables and anything that is not a type variable.
// local
func xafTparamName(pn any) any {
	snd := func() any {
		if alTruthy(xafIsSymNode(pn)) {
			return pn
		} else if (alEq(alAt(pn, 0), alSym("list")) && pairp(alAt(pn, 1))) {
			h := xafItemNode(alHead(alAt(pn, 1)))
			if alTruthy(xafIsSymNode(h)) {
				return h
			} else {
				return nil
			}
		} else {
			return nil
		}
	}()
	if (snd == nil) {
		return nil
	} else {
		s := alAt(snd, 2)
		if ((alLen(s) > 0) && (!(alAt(s, 0) == 33))) {
			return s
		} else {
			return nil
		}
	}
}

// Collect value type parameter names from a header list, stopping at `:where` and skipping `!`-prefixed effect variables.
func xafBindTparamsMap(pitems any, bmap any) any {
	if ((pitems == nil) || alEqual(xafSymLow(xafItemNode(alHead(pitems))), ":where")) {
		return bmap
	} else {
		nm := xafTparamName(xafItemNode(alHead(pitems)))
		if (nm == nil) {
			return xafBindTparamsMap(alTail(pitems), bmap)
		} else {
			return xafBindTparamsMap(alTail(pitems), alPut(bmap, nm, true))
		}
	}
}

// Collect generic value type parameter names from a parameterized `def`/`struct`/`data` header (excluding `!e` effect vars).
func xafTypeHdrTparams(nd any) any {
	if (alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1)) && pairp(alTail(alAt(nd, 1)))) {
		return xafBindTparamsMap(alTail(alAt(nd, 1)), map[any]any{})
	} else {
		return map[any]any{}
	}
}

// Recognize built-in, `!Type`, singleton, compound, or type-parameter annotations in struct field specs.
func xafIsBuiltinTypeNodeP(nd any, tparams any) any {
	if alEq(alAt(nd, 0), alSym("list")) {
		return true
	} else if alTruthy(xafIsSingletonTypeP(nd)) {
		return true
	} else if alTruthy(xafIsSymNode(nd)) {
		s := alAt(nd, 2)
		return (alHas(tparams, s) ||
			((alLen(s) > 1) && (alAt(s, 0) == 33)) ||
			alEqual(s, "int") ||
			alEqual(s, "i64") ||
			alEqual(s, "f64") ||
			alEqual(s, "num") ||
			alEqual(s, "number") ||
			alEqual(s, "str") ||
			alEqual(s, "string") ||
			alEqual(s, "bool") ||
			alEqual(s, "any") ||
			alEqual(s, "list") ||
			alEqual(s, "vec") ||
			alEqual(s, "pvec") ||
			alEqual(s, "map") ||
			alEqual(s, "pair") ||
			alEqual(s, "tuple") ||
			alEqual(s, "future") ||
			alEqual(s, "f64-vec") ||
			alEqual(s, "i64-vec") ||
			alEqual(s, "f32-vec") ||
			alEqual(s, "i32-vec") ||
			alEqual(s, "u8-vec") ||
			alEqual(s, "bytes") ||
			alEqual(s, "chan") ||
			alEqual(s, "pid") ||
			alEqual(s, "symbol") ||
			alEqual(s, "sym") ||
			alEqual(s, "fn"))
	} else {
		return nil
	}
}

// Register generated `struct-field` accessor and `struct-with-field` updater names in topdefs.
func xafAddStructField(sname any, fn any, topdefs any) any {
	if (fn == nil) {
		return topdefs
	} else {
		return alPut(alPut(topdefs, alCat(sname, "-", fn), true), alCat(sname, "-with-", fn), true)
	}
}

// Register field accessors/updaters for every field spec in a `struct` definition.
func xafAddStructTopdefs(sname any, fields any, topdefs any) any {
	if (fields == nil) {
		return topdefs
	} else {
		fnd := xafItemNode(alHead(fields))
		fn := xafTypeHdrName(fnd)
		return xafAddStructTopdefs(sname, alTail(fields), xafAddStructField(sname, fn, topdefs))
	}
}

// Register constructor, predicate, and field helpers generated by a `struct`/`defstruct` form.
func xafAddStructFormDefs(sn any, hdrNd any, r2 any, topdefs any) any {
	t1 := alPut(alPut(alPut(topdefs, sn, true), alCat("make-", sn), true), alCat(sn, "-p"), true)
	if (r2 == nil) {
		return t1
	} else if ((alTail(r2) == nil) && alEq(alAt(xafItemNode(alHead(r2)), 0), alSym("list"))) {
		f0its := alAt(xafItemNode(alHead(r2)), 1)
		if (f0its == nil) {
			return t1
		} else if alEq(alAt(xafItemNode(alHead(f0its)), 0), alSym("list")) {
			return xafAddStructTopdefs(sn, f0its, t1)
		} else if (!(xafListLen(f0its) == 2)) {
			return xafAddStructTopdefs(sn, f0its, t1)
		} else {
			tparams := xafTypeHdrTparams(hdrNd)
			a0 := xafSymLow(xafItemNode(alHead(f0its)))
			bNd := xafItemNode(alHead(alTail(f0its)))
			t2 := xafAddStructField(sn, a0, t1)
			if alTruthy(xafIsBuiltinTypeNodeP(bNd, tparams)) {
				return t2
			} else {
				return xafAddStructField(sn, xafSymLow(bNd), t2)
			}
		}
	} else {
		return xafAddStructTopdefs(sn, r2, t1)
	}
}

// Register field accessor names generated for an ADT variant's payload fields.
func xafAddDataVarFields(vname any, fspecs any, topdefs any) any {
	if (fspecs == nil) {
		return topdefs
	} else {
		fnd := xafItemNode(alHead(fspecs))
		fn := xafTypeHdrName(fnd)
		return xafAddDataVarFields(
			vname,
			alTail(fspecs),
			func() any { if (fn == nil) { return topdefs }; return alPut(topdefs, alCat(vname, "-", fn), true) }(),
		)
	}
}

// Register constructors, predicates, and field accessors for every variant of a `data` definition.
func xafAddDataTopdefs(vars any, topdefs any) any {
	if (vars == nil) {
		return topdefs
	} else {
		vnd := xafItemNode(alHead(vars))
		vn := xafTypeHdrName(vnd)
		if (vn == nil) {
			return xafAddDataTopdefs(alTail(vars), topdefs)
		} else {
			t1 := alPut(alPut(topdefs, vn, true), alCat(vn, "-p"), true)
			t2 := func() any { if (alEq(alAt(vnd, 0), alSym("list")) && pairp(alTail(alAt(vnd, 1)))) { return xafAddDataVarFields(vn, alTail(alAt(vnd, 1)), t1) }; return t1 }()
			return xafAddDataTopdefs(alTail(vars), t2)
		}
	}
}

// Harvest all top-level/module value definitions and macro occurrence counts for shadowing checks.
func xafCollectScopeDefs(items any, topdefs any, mcnts any) (any, any) {
	if (items == nil) {
		return topdefs, mcnts
	} else {
		nd := xafItemNode(alHead(items))
		if (alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1))) {
			xs := alAt(nd, 1)
			hn := xafSymLow(xafItemNode(alHead(xs)))
			if (alEqual(hn, "defmacro") && pairp(alTail(xs))) {
				mn := xafSymLow(xafItemNode(alHead(alTail(xs))))
				if (mn == nil) {
					return xafCollectScopeDefs(alTail(items), topdefs, mcnts)
				} else {
					return xafCollectScopeDefs(
						alTail(items),
						topdefs,
						alPut(mcnts, mn, alWrap((alMapGetOr(mcnts, mn, 0) + 1))),
					)
				}
			} else if (alTruthy(xafDefunHeadP(hn)) && pairp(alTail(xs))) {
				fn := xafTypeHdrName(xafItemNode(alHead(alTail(xs))))
				return xafCollectScopeDefs(
					alTail(items),
					func() any { if (fn == nil) { return topdefs }; return alPut(topdefs, fn, true) }(),
					mcnts,
				)
			} else if (alEqual(hn, "defvar") && pairp(alTail(xs))) {
				fn := xafSymLow(xafItemNode(alHead(alTail(xs))))
				return xafCollectScopeDefs(
					alTail(items),
					func() any { if (fn == nil) { return topdefs }; return alPut(topdefs, fn, true) }(),
					mcnts,
				)
			} else if ((alEqual(hn, "struct") || alEqual(hn, "defstruct")) && pairp(alTail(xs))) {
				hdrNd := xafItemNode(alHead(alTail(xs)))
				sn := xafTypeHdrName(hdrNd)
				t2 := func() any { if (sn == nil) { return topdefs }; return xafAddStructFormDefs(sn, hdrNd, alTail(alTail(xs)), topdefs) }()
				return xafCollectScopeDefs(alTail(items), t2, mcnts)
			} else if (alEqual(hn, "newtype") && pairp(alTail(xs))) {
				sn := xafTypeHdrName(xafItemNode(alHead(alTail(xs))))
				t2 := func() any { if (sn == nil) { return topdefs }; return xafT21aAddNewtypeDefs(sn, alTail(alTail(xs)), topdefs) }()
				return xafCollectScopeDefs(alTail(items), t2, mcnts)
			} else if (alEqual(hn, "data") && pairp(alTail(xs))) {
				dn := xafTypeHdrName(xafItemNode(alHead(alTail(xs))))
				t1 := func() any { if (dn == nil) { return topdefs }; return alPut(alPut(topdefs, dn, true), alCat(dn, "-p"), true) }()
				t2 := xafAddDataTopdefs(alTail(alTail(xs)), t1)
				return xafCollectScopeDefs(alTail(items), t2, mcnts)
			} else if (alEqual(hn, "type") && pairp(alTail(xs))) {
				tn := xafTypeHdrName(xafItemNode(alHead(alTail(xs))))
				return xafCollectScopeDefs(
					alTail(items),
					func() any { if (tn == nil) { return topdefs }; return alPut(topdefs, tn, true) }(),
					mcnts,
				)
			} else {
				return xafCollectScopeDefs(alTail(items), topdefs, mcnts)
			}
		} else {
			return xafCollectScopeDefs(alTail(items), topdefs, mcnts)
		}
	}
}

// Insert a list of string keys into a HAMT map with value `t`.
func xafPutStrList(ks XafStrlist, m XafStrset) XafStrset {
	if (ks == nil) {
		return m
	} else {
		return xafPutStrList(alTail(ks), alPut(m, alHead(ks), true))
	}
}

// Return the canonical list of macro names exported by standard `lib/macros.aln`.
func xafMacrosExportsList() XafStrlist {
	return []any{
		"when",
		"unless",
		"if-let",
		"when-let",
		"->",
		"doto",
		"let-ok",
		"cond-let",
		"some->",
		"as->",
		"cond->",
		"and-let*",
		"let-result",
		"let-some",
		"do-with",
	}
}

// Validate a module alias or `:only` symbol name (non-keyword, non-cap, unqualified).
func xafValidAliasSymP(low any) any {
	return ((!(low == nil)) &&
		(alLen(low) > 0) &&
		(!(alAt(low, 0) == 58)) &&
		(!(alAt(low, 0) == 33)) &&
		(bytesFindByte(low, 0, 47) < 0))
}

// Parse the symbol list following `:only` in an `(import ...)` form.
func xafParseOnlySyms(items any, acc any, ks any) (any, any, any) {
	if (items == nil) {
		return true, acc, reverse(ks)
	} else {
		s := xafSymLow(xafItemNode(alHead(items)))
		if ((!(s == nil)) && alTruthy(xafValidAliasSymP(s))) {
			return xafParseOnlySyms(alTail(items), alPut(acc, s, true), alCons(s, ks))
		} else {
			return nil, nil, nil
		}
	}
}

// Parse `:as` and `:only` options on an `(import ...)` form, failing closed on unknown options.
func xafParseMacrosImpOpts(opts any, alias any, onlymap any, onlykeys any, hasOnly any) (any, any, any, any, any) {
	if (opts == nil) {
		return true, alias, onlymap, onlykeys, hasOnly
	} else {
		kw := xafSymLow(xafItemNode(alHead(opts)))
		if alEqual(kw, ":as") {
			if ((!(alias == nil)) || (alTail(opts) == nil)) {
				return nil, nil, nil, nil, nil
			} else {
				al := xafSymLow(xafItemNode(alHead(alTail(opts))))
				if (!alTruthy(xafValidAliasSymP(al))) {
					return nil, nil, nil, nil, nil
				} else {
					return xafParseMacrosImpOpts(alTail(alTail(opts)), al, onlymap, onlykeys, hasOnly)
				}
			}
		} else if alEqual(kw, ":only") {
			if (alTruthy(hasOnly) || (alTail(opts) == nil)) {
				return nil, nil, nil, nil, nil
			} else {
				ond := xafItemNode(alHead(alTail(opts)))
				if (!(alEq(alAt(ond, 0), alSym("list")))) {
					return nil, nil, nil, nil, nil
				} else {
					ok, om, oks := xafParseOnlySyms(alAt(ond, 1), map[any]any{}, nil)
					if (ok == nil) {
						return nil, nil, nil, nil, nil
					} else {
						return xafParseMacrosImpOpts(alTail(alTail(opts)), alias, om, oks, true)
					}
				}
			}
		} else {
			return nil, nil, nil, nil, nil
		}
	}
}

// Extract the `:as` alias symbol from an import option list, if present.
func xafFindImpAlias(opts any) any {
	if (opts == nil) {
		return nil
	} else {
		kw := xafSymLow(xafItemNode(alHead(opts)))
		if (alEqual(kw, ":as") && pairp(alTail(opts))) {
			return xafSymLow(xafItemNode(alHead(alTail(opts))))
		} else {
			return xafFindImpAlias(alTail(opts))
		}
	}
}

// Detect module alias collisions across imports so Tier 1 folding never emits an ambiguous prefix.
func xafCollectAliasConflicts(items any, mmods any, amap any) any {
	if (items == nil) {
		return amap
	} else {
		nd := xafItemNode(alHead(items))
		if (alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1))) {
			xs := alAt(nd, 1)
			hn := xafSymLow(xafItemNode(alHead(xs)))
			if (alEqual(hn, "import") && pairp(alTail(xs))) {
				modn := xafSymLow(xafItemNode(alHead(alTail(xs))))
				if (modn == nil) {
					return xafCollectAliasConflicts(alTail(items), mmods, amap)
				} else {
					al0 := xafFindImpAlias(alTail(alTail(xs)))
					al := func() any { if (al0 == nil) { return modn }; return al0 }()
					prev := alGet(amap, al)
					val := func() any {
						if (alHas(mmods, al) && (!(alEqual(al, modn)))) {
							return "__conflict__"
						} else if ((!(prev == nil)) && (!(alEqual(prev, modn)))) {
							return "__conflict__"
						} else {
							return modn
						}
					}()
					return xafCollectAliasConflicts(alTail(items), mmods, alPut(amap, al, val))
				}
			} else {
				return xafCollectAliasConflicts(alTail(items), mmods, amap)
			}
		} else {
			return xafCollectAliasConflicts(alTail(items), mmods, amap)
		}
	}
}

// Activate a Tier 1 macro (`when`/`unless`/`when-let`/`if-let`) in the fold table unless shadowed or filtered.
func xafT1PutIfAllowed(t1Map XafStrmap, cname string, pfx string, onlymap any, hasOnly any, impSyms XafStrset, alias any) XafStrmap {
	if (alHas(t1Map, cname) ||
		((alias == nil) && alHas(impSyms, cname)) ||
		(alTruthy(hasOnly) && (alGet(onlymap, cname) == nil))) {
		return t1Map
	} else {
		return alNarrow[XafStrmap](alPut(t1Map, cname, alCat(pfx, cname)))
	}
}

// Update the fold context in source order upon encountering an `(import ...)` form.
func xafApplyImportToFctx(nd any, fctx any, mmods any, modExports any, aconf any) any {
	if ((fctx == nil) || (!(alEq(alAt(nd, 0), alSym("list"))))) {
		return fctx
	} else {
		xs := alAt(nd, 1)
		if ((xs == nil) ||
			(alTail(xs) == nil) ||
			(!(alEqual(xafSymLow(xafItemNode(alHead(xs))), "import")))) {
			return fctx
		} else {
			t1Map := alAt(fctx, 0)
			t2List := alAt(fctx, 1)
			topdefs := alAt(fctx, 2)
			mcnts := alAt(fctx, 3)
			modLocals := alAt(fctx, 4)
			impSyms := alAt(fctx, 5)
			impAliases := alAt(fctx, 6)
			hasOpaque := alAt(fctx, 7)
			fileTopdefs := alAt(fctx, 8)
			modn := xafSymLow(xafItemNode(alHead(alTail(xs))))
			if (modn == nil) {
				return []any{t1Map, t2List, topdefs, mcnts, modLocals, impSyms, impAliases, true, fileTopdefs}
			} else {
				ok, alias, onlymap, onlykeys, hasOnly := xafParseMacrosImpOpts(alTail(alTail(xs)), nil, nil, nil, nil)
				if (ok == nil) {
					al0 := xafFindImpAlias(alTail(alTail(xs)))
					aliases2 := func() any { if (al0 == nil) { return impAliases }; return alPut(impAliases, al0, true) }()
					return []any{t1Map, t2List, topdefs, mcnts, modLocals, impSyms, aliases2, true, fileTopdefs}
				} else {
					aliases2 := func() any { if (alias == nil) { return impAliases }; return alPut(impAliases, alias, true) }()
					isLocalMod := alHas(modExports, modn)
					isStdMacros := (alEqual(modn, "macros") && (!(alHas(mmods, "macros"))) && (!alTruthy(isLocalMod)))
					t1New := func() any {
						if (alTruthy(isStdMacros) && ((alias == nil) || alEqual(alGet(aconf, alias), "macros"))) {
							pfx := func() any { if (alias == nil) { return "" }; return alCat(alias, "/") }()
							m1 := xafT1PutIfAllowed(t1Map, "when", pfx, onlymap, hasOnly, impSyms, alias)
							m2 := xafT1PutIfAllowed(m1, "unless", pfx, onlymap, hasOnly, impSyms, alias)
							m3 := xafT1PutIfAllowed(m2, "when-let", pfx, onlymap, hasOnly, impSyms, alias)
							m4 := xafT1PutIfAllowed(m3, "if-let", pfx, onlymap, hasOnly, impSyms, alias)
							return m4
						} else {
							return t1Map
						}
					}()
					if (!(alias == nil)) {
						return []any{t1New, t2List, topdefs, mcnts, modLocals, impSyms, aliases2, hasOpaque, fileTopdefs}
					} else if alTruthy(hasOnly) {
						return []any{
							t1New,
							t2List,
							topdefs,
							mcnts,
							modLocals,
							xafPutStrList(onlykeys, impSyms),
							aliases2,
							hasOpaque,
							fileTopdefs,
						}
					} else if alTruthy(isLocalMod) {
						return []any{
							t1New,
							t2List,
							topdefs,
							mcnts,
							modLocals,
							xafPutStrList(alGet(modExports, modn), impSyms),
							aliases2,
							hasOpaque,
							fileTopdefs,
						}
					} else if alTruthy(isStdMacros) {
						return []any{
							t1New,
							t2List,
							topdefs,
							mcnts,
							modLocals,
							xafPutStrList(xafMacrosExportsList(), impSyms),
							aliases2,
							hasOpaque,
							fileTopdefs,
						}
					} else {
						return []any{t1New, t2List, topdefs, mcnts, modLocals, impSyms, aliases2, true, fileTopdefs}
					}
				}
			}
		}
	}
}

// Check whether a head symbol matches any currently active Tier 1 macro name (bare or aliased).
func xafT1UsesNameP(t1Map XafStrmap, nm string) bool {
	return (alEqual(alGet(t1Map, "when"), nm) ||
		alEqual(alGet(t1Map, "unless"), nm) ||
		alEqual(alGet(t1Map, "when-let"), nm) ||
		alEqual(alGet(t1Map, "if-let"), nm))
}

// Test whether a list head is an active Tier 1 macro in the current lexical scope.
func xafIsT1ActiveHeadP(hn any, bound any) any {
	fctx := alGet(bound, "__xaf_fold_ctx__")
	if ((fctx == nil) || (hn == nil)) {
		return nil
	} else {
		return xafT1UsesNameP(alAt(fctx, 0), hn)
	}
}

// Resolve the emitted name for a Tier 1 macro if imported and unshadowed in the current scope.
func xafT1Target(cname any, bound any, fctx any) any {
	target := alGet(alAt(fctx, 0), cname)
	if (target == nil) {
		return nil
	} else if alTruthy(xafCoreUnshadowedP(target, bound, fctx)) {
		return target
	} else {
		return nil
	}
}

// Tier 2 harvesting: validate pure quasiquote template macros
// Check string membership in a list (used for gensym scope tracking).
func xafListMemStr(xs XafStrlist, s string) bool {
	return xafAnyP(
		xs,
		func(x any) any {
			return alEqual(x, s)
		},
	)
}

// Reject special forms, contracts, and proof directives as Tier 2 foldable macro names.
func xafT2ReservedNameP(nm any) any {
	return alOr(
		xafThreadBadHeadP(nm),
		func() any {
			return (alEqual(nm, "requires") ||
				alEqual(nm, "ensures") ||
				alEqual(nm, "decreases") ||
				alEqual(nm, "invariant") ||
				alEqual(nm, "law") ||
				alEqual(nm, "bidi-law") ||
				alEqual(nm, "verify-theorem") ||
				alEqual(nm, "nil") ||
				alEqual(nm, "t"))
		},
	)
}

// Validate a Tier 2 macro's parameter list (unique plain binders, no `&rest` or `#` suffix).
func xafT2ParseParams(pitems any, seen any, acc any) (any, any, any) {
	if (pitems == nil) {
		if (acc == nil) {
			return nil, nil, nil
		} else {
			return true, reverse(acc), seen
		}
	} else {
		pnd := xafItemNode(alHead(pitems))
		if (!alTruthy(xafIsSymNode(pnd))) {
			return nil, nil, nil
		} else {
			low := alAt(pnd, 2)
			if ((!alTruthy(xafValidMacroBinderP(low))) ||
				alTruthy(xafHasTrailingHashP(low)) ||
				alHas(seen, low)) {
				return nil, nil, nil
			} else {
				return xafT2ParseParams(alTail(pitems), alPut(seen, low, true), alCons(low, acc))
			}
		}
	}
}

// Check that all items inside a quoted list literal in a template contain no unquotes or `#` symbols.
func xafT2QuoteLiteralOkItems(items [][]any) bool {
	return xafAllP(
		items,
		func(it any) any {
			return xafT2QuoteLiteralOkP(xafItemNode(it))
		},
	)
}

// Verify a quoted datum inside a Tier 2 template is a pure constant without unquotes or gensym suffixes.
func xafT2QuoteLiteralOkP(nd any) any {
	k := alAt(nd, 0)
	if alEq(k, alSym("atom")) {
		return (!alTruthy(xafHasTrailingHashNodeP(nd)))
	} else if alEq(k, alSym("quote")) {
		return alAnd(
			alEqual(alAt(nd, 1), "'"),
			func() any {
				return xafT2QuoteLiteralOkP(xafItemNode(alAt(nd, 2)))
			},
		)
	} else if alEq(k, alSym("list")) {
		return alAnd(
			(!alTruthy(xafIsUnqSpliceP(nd))),
			func() any {
				return alAnd(
					(!alTruthy(xafIsAnyQqP(nd))),
					func() any {
						return alAnd((xafUnqInner(nd) == nil), func() any { return xafT2QuoteLiteralOkItems(alAt(nd, 1)) })
					},
				)
			},
		)
	} else {
		return nil
	}
}

// Validate `let`/`let*` bindings in a Tier 2 template, tracking in-scope auto-gensyms and module safety.
func xafT2ValidateLetBnds(bitems any, pset any, gsScope any, seqP any, used any, seenLhs any, newGs any, fctx any) (any, any, any) {
	if (bitems == nil) {
		return true, used, func() any { if alTruthy(seqP) { return gsScope }; return xafAppend(newGs, gsScope) }()
	} else {
		bnd := xafItemNode(alHead(bitems))
		if ((!(alEq(alAt(bnd, 0), alSym("list")))) || (!(xafListLen(alAt(bnd, 1)) == 2))) {
			return nil, nil, nil
		} else {
			lhs := xafItemNode(alHead(alAt(bnd, 1)))
			rhs := xafItemNode(alHead(alTail(alAt(bnd, 1))))
			ok1, u1 := xafT2ValidateTmpl(rhs, pset, gsScope, used, fctx)
			if (ok1 == nil) {
				return nil, nil, nil
			} else if alTruthy(xafIsGsNodeP(lhs)) {
				gs := alAt(lhs, 2)
				if (alTruthy(xafListMemStr(gsScope, gs)) || alTruthy(xafListMemStr(seenLhs, gs))) {
					return nil, nil, nil
				} else {
					return xafT2ValidateLetBnds(
						alTail(bitems),
						pset,
						func() any { if alTruthy(seqP) { return alCons(gs, gsScope) }; return gsScope }(),
						seqP,
						u1,
						alCons(gs, seenLhs),
						alCons(gs, newGs),
						fctx,
					)
				}
			} else {
				ok2, u2 := xafT2ValidateBinderNode(lhs, pset, gsScope, u1, fctx)
				if (ok2 == nil) {
					return nil, nil, nil
				} else {
					return xafT2ValidateLetBnds(alTail(bitems), pset, gsScope, seqP, u2, seenLhs, newGs, fctx)
				}
			}
		}
	}
}

// Verify that a list of CST items inside a Tier-2 static type position is static and module-safe.
func xafT2StaticTypeItemsOkP(items any, fctx any) any {
	if (items == nil) {
		return true
	} else if alTruthy(xafT2StaticTypeOkP(xafItemNode(alHead(items)), fctx)) {
		return xafT2StaticTypeItemsOkP(alTail(items), fctx)
	} else {
		return nil
	}
}

// Verify that a Tier-2 template static type CST node (lambda return type or typed binder annotation)
// is purely static (allowing singleton `'sym` types, rejecting `,`, `,@`, `` ` ``, or `x#`) and module-safe.
func xafT2StaticTypeOkP(nd any, fctx any) any {
	if (!(xafUnqInner(nd) == nil)) {
		return nil
	} else if alTruthy(xafIsUnqSpliceP(nd)) {
		return nil
	} else if alTruthy(xafIsAnyQqP(nd)) {
		return nil
	} else if alTruthy(xafHasTrailingHashNodeP(nd)) {
		return nil
	} else if alEq(alAt(nd, 0), alSym("quote")) {
		return alAnd(
			alEqual(alAt(nd, 1), "'"),
			func() any {
				return func() any {
					inner := xafItemNode(alAt(nd, 2))
					return alAnd(xafIsSymNode(inner), func() any { return (!alTruthy(xafHasTrailingHashNodeP(inner))) })
				}()
			},
		)
	} else if alEq(alAt(nd, 0), alSym("atom")) {
		if alTruthy(xafIsSymNode(nd)) {
			return (!(alTruthy(xafTmplSymModUnsafeP(alAt(nd, 2), fctx))))
		} else {
			return true
		}
	} else if alEq(alAt(nd, 0), alSym("list")) {
		if alEqual(xafListHeadLow(nd), "quote") {
			xs := alAt(nd, 1)
			return alAnd(
				pairp(alTail(xs)),
				func() any {
					return alAnd(
						(alTail(alTail(xs)) == nil),
						func() any {
							return func() any {
								inner := xafItemNode(alHead(alTail(xs)))
								return alAnd(xafIsSymNode(inner), func() any { return (!alTruthy(xafHasTrailingHashNodeP(inner))) })
							}()
						},
					)
				},
			)
		} else {
			return xafT2StaticTypeItemsOkP(alAt(nd, 1), fctx)
		}
	} else if alEq(alAt(nd, 0), alSym("vec")) {
		return xafT2StaticTypeItemsOkP(alAt(nd, 1), fctx)
	} else if alEq(alAt(nd, 0), alSym("dot")) {
		return alAnd(
			xafT2StaticTypeItemsOkP(alAt(nd, 1), fctx),
			func() any {
				return xafT2StaticTypeOkP(xafItemNode(alAt(nd, 2)), fctx)
			},
		)
	} else {
		return nil
	}
}

// Validate a non-gensym, non-&rest Tier-2 binder (unquoted param, plain sym, or typed `(var Type)` with static type).
// local
func xafT2ValidateBinderNode(nd any, pset any, gsScope any, used any, fctx any) any {
	if (!(xafUnqInner(nd) == nil)) {
		return xafT2ValidateTmpl(nd, pset, gsScope, used, fctx)
	} else if alTruthy(xafIsSymNode(nd)) {
		bnm := alAt(nd, 2)
		if (alTruthy(xafValidMacroBinderP(bnm)) &&
			(!alTruthy(xafHasTrailingHashP(bnm))) &&
			(!(alTruthy(xafBinderModUnsafeP(bnm, fctx)))) &&
			(!(alTruthy(xafTmplSymModUnsafeP(bnm, fctx))))) {
			return alValues(true, used)
		} else {
			return alValues(nil, nil)
		}
	} else if (alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1)) && pairp(alTail(alAt(nd, 1)))) {
		v0 := xafItemNode(alHead(alAt(nd, 1)))
		if (!alTruthy(xafIsSymNode(v0))) {
			return alValues(nil, nil)
		} else {
			bnm := alAt(v0, 2)
			if (alTruthy(xafValidMacroBinderP(bnm)) &&
				(!alTruthy(xafHasTrailingHashP(bnm))) &&
				(!(alTruthy(xafBinderModUnsafeP(bnm, fctx)))) &&
				(!(alTruthy(xafTmplSymModUnsafeP(bnm, fctx)))) &&
				alTruthy(xafT2StaticTypeItemsOkP(alTail(alAt(nd, 1)), fctx))) {
				return alValues(true, used)
			} else {
				return alValues(nil, nil)
			}
		}
	} else {
		return alValues(nil, nil)
	}
}

// Validate `lambda`/`bind` parameter lists in a Tier 2 template for unique gensyms, static typed binders, and trailing `&rest`.
func xafT2ValidateSymBinders(vitems any, pset any, gsScope any, used any, seenLhs any, newGs any, fctx any, allowRest any) (any, any, any) {
	if (vitems == nil) {
		return true, used, xafAppend(newGs, gsScope)
	} else {
		vnd := xafItemNode(alHead(vitems))
		if (alTruthy(xafIsSymNode(vnd)) && alEqual(alAt(vnd, 2), "&rest")) {
			if (alTruthy(allowRest) && pairp(alTail(vitems)) && (alTail(alTail(vitems)) == nil)) {
				return xafT2ValidateSymBinders(alTail(vitems), pset, gsScope, used, seenLhs, newGs, fctx, nil)
			} else {
				return nil, nil, nil
			}
		} else if alTruthy(xafIsGsNodeP(vnd)) {
			gs := alAt(vnd, 2)
			if (alTruthy(xafListMemStr(gsScope, gs)) || alTruthy(xafListMemStr(seenLhs, gs))) {
				return nil, nil, nil
			} else {
				return xafT2ValidateSymBinders(
					alTail(vitems),
					pset,
					gsScope,
					used,
					alCons(gs, seenLhs),
					alCons(gs, newGs),
					fctx,
					allowRest,
				)
			}
		} else {
			ok1, u1 := xafT2ValidateBinderNode(vnd, pset, gsScope, used, fctx)
			if (ok1 == nil) {
				return nil, nil, nil
			} else {
				return xafT2ValidateSymBinders(alTail(vitems), pset, gsScope, u1, seenLhs, newGs, fctx, allowRest)
			}
		}
	}
}

// Validate `case` clauses in a Tier 2 template, allowing constant tags or unquoted parameter tags.
func xafT2ValidateCaseCls(cls any, pset any, gsScope any, used any, fctx any) (any, any) {
	if (cls == nil) {
		return true, used
	} else {
		cnd := xafItemNode(alHead(cls))
		if ((!(alEq(alAt(cnd, 0), alSym("list")))) || (alAt(cnd, 1) == nil)) {
			return nil, nil
		} else {
			tag := xafItemNode(alHead(alAt(cnd, 1)))
			body := alTail(alAt(cnd, 1))
			if (!(xafUnqInner(tag) == nil)) {
				okt, ut := xafT2ValidateTmpl(tag, pset, gsScope, used, fctx)
				if (okt == nil) {
					return nil, nil
				} else {
					okb, ub := xafT2ValidateItems(body, pset, gsScope, ut, fctx)
					if (okb == nil) {
						return nil, nil
					} else {
						return xafT2ValidateCaseCls(alTail(cls), pset, gsScope, ub, fctx)
					}
				}
			} else if (!alTruthy(xafT2QuoteLiteralOkP(tag))) {
				return nil, nil
			} else {
				okb, ub := xafT2ValidateItems(body, pset, gsScope, used, fctx)
				if (okb == nil) {
					return nil, nil
				} else {
					return xafT2ValidateCaseCls(alTail(cls), pset, gsScope, ub, fctx)
				}
			}
		}
	}
}

// Validate `match`/`recv-match` clauses in a Tier 2 template, checking pattern binder safety.
func xafT2ValidateMatchCls(cls any, pset any, gsScope any, used any, fctx any, isRecv any) (any, any) {
	if (cls == nil) {
		return true, used
	} else {
		cnd := xafItemNode(alHead(cls))
		if ((!(alEq(alAt(cnd, 0), alSym("list")))) ||
			(alAt(cnd, 1) == nil) ||
			(alTail(alAt(cnd, 1)) == nil)) {
			return nil, nil
		} else {
			pat := xafItemNode(alHead(alAt(cnd, 1)))
			rest := alTail(alAt(cnd, 1))
			isAfter := alAnd(
				isRecv,
				func() any {
					return (alEq(alAt(pat, 0), alSym("list")) &&
						pairp(alAt(pat, 1)) &&
						alEqual(xafSymLow(xafItemNode(alHead(alAt(pat, 1)))), ":after"))
				},
			)
			if ((!alTruthy(isAfter)) && (!(alTruthy(xafPatBindersModOkP(pat, fctx))))) {
				return nil, nil
			} else {
				okp, up := xafT2ValidateTmpl(pat, pset, gsScope, used, fctx)
				if (okp == nil) {
					return nil, nil
				} else {
					okb, ub := xafT2ValidateItems(rest, pset, gsScope, up, fctx)
					if (okb == nil) {
						return nil, nil
					} else {
						return xafT2ValidateMatchCls(alTail(cls), pset, gsScope, ub, fctx, isRecv)
					}
				}
			}
		}
	}
}

// Validate every item in a Tier 2 template list and accumulate which macro parameters are referenced.
func xafT2ValidateItems(items any, pset any, gsScope any, used any, fctx any) (any, any) {
	if (items == nil) {
		return true, used
	} else {
		ok1, u1 := xafT2ValidateTmpl(xafItemNode(alHead(items)), pset, gsScope, used, fctx)
		if (ok1 == nil) {
			return nil, nil
		} else {
			return xafT2ValidateItems(alTail(items), pset, gsScope, u1, fctx)
		}
	}
}

// Certify that a quasiquoted `defmacro` body is a pure, hygienic Tier 2 template safe for anti-unification.
func xafT2ValidateTmpl(nd any, pset any, gsScope any, used any, fctx any) any {
	if (alTruthy(xafIsUnqSpliceP(nd)) || alTruthy(xafIsAnyQqP(nd))) {
		return alValues(nil, nil)
	} else if (!(xafUnqInner(nd) == nil)) {
		u := xafUnqInner(nd)
		if (alTruthy(xafIsSymNode(u)) && alHas(pset, alAt(u, 2))) {
			return alValues(true, alPut(used, alAt(u, 2), true))
		} else {
			return alValues(nil, nil)
		}
	} else {
		k := alAt(nd, 0)
		if alEq(k, alSym("atom")) {
			if alTruthy(xafIsGsNodeP(nd)) {
				if alTruthy(xafListMemStr(gsScope, alAt(nd, 2))) {
					return alValues(true, used)
				} else {
					return alValues(nil, nil)
				}
			} else if alTruthy(xafHasTrailingHashNodeP(nd)) {
				return alValues(nil, nil)
			} else if (alTruthy(xafIsSymNode(nd)) && alTruthy(xafTmplSymModUnsafeP(alAt(nd, 2), fctx))) {
				return alValues(nil, nil)
			} else {
				return alValues(true, used)
			}
		} else if alEq(k, alSym("quote")) {
			if (alEqual(alAt(nd, 1), "'") && alTruthy(xafT2QuoteLiteralOkP(xafItemNode(alAt(nd, 2))))) {
				return alValues(true, used)
			} else {
				return alValues(nil, nil)
			}
		} else if alEq(k, alSym("list")) {
			items := alAt(nd, 1)
			if (items == nil) {
				return alValues(true, used)
			} else {
				hd := xafItemNode(alHead(items))
				hn := xafSymLow(hd)
				if alEqual(hn, "quote") {
					if ((xafListLen(items) == 2) && alTruthy(xafT2QuoteLiteralOkP(xafItemNode(alHead(alTail(items)))))) {
						return alValues(true, used)
					} else {
						return alValues(nil, nil)
					}
				} else if ((alEqual(hn, "let") ||
						alEqual(hn, "let*") ||
						(alEqual(hn, "par-let") &&
							(xafListLen(items) >= 3) &&
							alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list")) &&
							alTruthy(xafAllBndsValidP(alAt(xafItemNode(alHead(alTail(items))), 1))))) &&
					(xafListLen(items) >= 3) &&
					alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
					okb, ub, gs2 := xafT2ValidateLetBnds(
	alAt(xafItemNode(alHead(alTail(items))), 1),
	pset,
	gsScope,
	alEqual(hn, "let*"),
	used,
	nil,
	nil,
	fctx,
)
					if (okb == nil) {
						return alValues(nil, nil)
					} else {
						return xafT2ValidateItems(alTail(alTail(items)), pset, gs2, ub, fctx)
					}
				} else if (alEqual(hn, "lambda") &&
					(xafListLen(items) >= 3) &&
					alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
					okp, up, gs2 := xafT2ValidateSymBinders(
	alAt(xafItemNode(alHead(alTail(items))), 1),
	pset,
	gsScope,
	used,
	nil,
	nil,
	fctx,
	true,
)
					if (okp == nil) {
						return alValues(nil, nil)
					} else {
						lhdr, lbody := xafSkipLambdaHeader(alTail(alTail(items)))
						if (!(alTruthy(xafT2StaticTypeItemsOkP(lhdr, fctx)))) {
							return alValues(nil, nil)
						} else {
							return xafT2ValidateItems(lbody, pset, gs2, up, fctx)
						}
					}
				} else if ((alEqual(hn, "mv-let") || alEqual(hn, "bind")) &&
					(xafListLen(items) >= 4) &&
					alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
					okpr, upr := xafT2ValidateTmpl(xafItemNode(nth(2, items)), pset, gsScope, used, fctx)
					if (okpr == nil) {
						return alValues(nil, nil)
					} else {
						okv, uv, gs2 := xafT2ValidateSymBinders(
	alAt(xafItemNode(alHead(alTail(items))), 1),
	pset,
	gsScope,
	upr,
	nil,
	nil,
	fctx,
	nil,
)
						if (okv == nil) {
							return alValues(nil, nil)
						} else {
							return xafT2ValidateItems(alTail(alTail(alTail(items))), pset, gs2, uv, fctx)
						}
					}
				} else if (alEqual(hn, "case") && (xafListLen(items) >= 2)) {
					okk, uk := xafT2ValidateTmpl(xafItemNode(alHead(alTail(items))), pset, gsScope, used, fctx)
					if (okk == nil) {
						return alValues(nil, nil)
					} else {
						return xafT2ValidateCaseCls(alTail(alTail(items)), pset, gsScope, uk, fctx)
					}
				} else if (alEqual(hn, "match") && (xafListLen(items) >= 2)) {
					oks, us := xafT2ValidateTmpl(xafItemNode(alHead(alTail(items))), pset, gsScope, used, fctx)
					if (oks == nil) {
						return alValues(nil, nil)
					} else {
						return xafT2ValidateMatchCls(alTail(alTail(items)), pset, gsScope, us, fctx, nil)
					}
				} else if alEqual(hn, "recv-match") {
					return xafT2ValidateMatchCls(alTail(items), pset, gsScope, used, fctx, true)
				} else {
					return xafT2ValidateItems(items, pset, gsScope, used, fctx)
				}
			}
		} else {
			return alValues(nil, nil)
		}
	}
}

// Ensure every declared Tier 2 macro parameter appears at least once in its template.
func xafT2AllParamsUsedP(params any, used any) any {
	if (params == nil) {
		return true
	} else if alHas(used, alHead(params)) {
		return xafT2AllParamsUsedP(alTail(params), used)
	} else {
		return nil
	}
}

// Recognize a bare type-variable symbol valid in a parameterized `impl` constraint list
// (plain non-builtin, non-keyword, non-`!`, unqualified identifier).
// local
func xafImplTyvarSymP(nd []any) bool {
	return (alTruthy(xafIsSymNode(nd)) &&
		alTruthy(func() any {
			s := alAt(nd, 2)
			return ((alLen(s) > 0) &&
				(!(alAt(s, 0) == 58)) &&
				(!(alAt(s, 0) == 33)) &&
				(bytesFindByte(s, 0, 47) < 0) &&
				(!alTruthy(xafIsBuiltinTypeNameP(s))))
		}()))
}

// Recognize a trait name symbol inside a `(tyvar Trait ...)` constraint clause.
// local
func xafImplTraitSymP(nd []any) bool {
	return (alTruthy(xafIsSymNode(nd)) &&
		alTruthy(func() any {
			s := alAt(nd, 2)
			return ((alLen(s) > 0) && (!(alAt(s, 0) == 58)) && (!(alAt(s, 0) == 33)))
		}()))
}

// Check whether one element of an `impl` constraint list is `(tyvar Trait ...)`, a bare tyvar, or an `!e` effect var.
// local
func xafImplConsElemP(it []any) bool {
	nd := xafItemNode(it)
	if (alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1))) {
		xs := alAt(nd, 1)
		return (alTruthy(xafImplTyvarSymP(xafItemNode(alHead(xs)))) &&
			alTruthy(xafAllP(
				alTail(xs),
				func(tIt any) any {
					return xafImplTraitSymP(xafItemNode(tIt))
				},
			)))
	} else if alTruthy(xafImplTyvarSymP(nd)) {
		return true
	} else if alTruthy(xafIsSymNode(nd)) {
		s := alAt(nd, 2)
		return ((alLen(s) > 1) && (alAt(s, 0) == 33) && (!alTruthy(xafCapSymP(s))))
	} else {
		return nil
	}
}

// Recognize the leading constraint list `((a Ord) ...)` (or single bare tyvar `(a)`) of a parameterized `impl`,
// distinguishing it from concrete `(Trait Type ...)` headers even when the first body form is a macro call.
// local
func xafImplConsShapeP(nd []any) bool {
	return (alEq(alAt(nd, 0), alSym("list")) &&
		pairp(alAt(nd, 1)) &&
		alTruthy(func() any {
			xs := alAt(nd, 1)
			x0 := xafItemNode(alHead(xs))
			return alAnd(
				(alEq(alAt(x0, 0), alSym("list")) || (alTail(xs) == nil)),
				func() any {
					return xafAllP(
						xs,
						func(it any) any {
							return xafImplConsElemP(it)
						},
					)
				},
			)
		}()))
}

// Split the arguments after `trait` or `impl` into `(values hdr-items member-items)`, keeping
// `:super <arg>` on `trait` and a leading `<constraints> <trait-app>` pair on parameterized `impl` as header.
// local
func xafSplitTraitImplHdr(hn string, args [][]any) (any, any) {
	if (args == nil) {
		return nil, nil
	} else {
		a0 := alHead(args)
		rest := alTail(args)
		if (alEqual(hn, "trait") &&
			pairp(rest) &&
			alEqual(xafSymLow(xafItemNode(alHead(rest))), ":super") &&
			pairp(alTail(rest))) {
			return []any{a0, alHead(rest), alHead(alTail(rest))}, alTail(alTail(rest))
		} else if (alEqual(hn, "impl") &&
			pairp(rest) &&
			alTruthy(xafT15PimplHdrP(xafItemNode(a0), xafItemNode(alHead(rest))))) {
			return []any{a0, alHead(rest)}, alTail(rest)
		} else {
			return []any{a0}, rest
		}
	}
}

// Name bound by one `trait` or `impl` member: the head of a bodyless method declaration, an associated
// type `(:type Name ...)`, or the defined name of a `def`/`def-`/`defun`/`defun-local` member.
// local
func xafTraitImplMemberName(nd any) any {
	if (!(alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1)))) {
		return nil
	} else {
		xs := alAt(nd, 1)
		hn := xafSymLow(xafItemNode(alHead(xs)))
		if (hn == nil) {
			return nil
		} else if alEqual(hn, ":type") {
			return xafT15AssocMemberName(nd)
		} else if alTruthy(xafDefunHeadP(hn)) {
			if pairp(alTail(xs)) {
				return xafTypeHdrName(xafItemNode(alHead(alTail(xs))))
			} else {
				return nil
			}
		} else {
			return hn
		}
	}
}

// Collect the member names declared by every `trait` and defined by every `impl` in top-level and direct
// `(module ...)` bodies (capped at one module level) so folding never emits a call those methods would capture.
// local
func xafCollectTraitImplDefsIn(items any, acc any, inMod bool) any {
	if (items == nil) {
		return acc
	} else {
		nd := xafItemNode(alHead(items))
		if (!(alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1)))) {
			return xafCollectTraitImplDefsIn(alTail(items), acc, inMod)
		} else {
			xs := alAt(nd, 1)
			hn := xafSymLow(xafItemNode(alHead(xs)))
			if ((!alTruthy(inMod)) && alEqual(hn, "module") && pairp(alTail(xs))) {
				return xafCollectTraitImplDefsIn(
					alTail(items),
					xafCollectTraitImplDefsIn(alTail(alTail(xs)), acc, true),
					nil,
				)
			} else if (alTruthy(xafTraitImplHeadP(hn)) && pairp(alTail(xs))) {
				_, members := xafSplitTraitImplHdr(hn, alTail(xs))
				return xafCollectTraitImplDefsIn(alTail(items), xafCollectMemberNames(members, acc), inMod)
			} else {
				return xafCollectTraitImplDefsIn(alTail(items), acc, inMod)
			}
		}
	}
}

// Entry point collecting trait/impl member names for fold-shadowing checks.
// local
func xafCollectTraitImplDefs(items any, acc any) any {
	return xafCollectTraitImplDefsIn(items, acc, nil)
}

// Fold one trait/impl body into the shadow set, skipping members that declare no name.
// local
func xafCollectMemberNames(members any, acc any) any {
	if (members == nil) {
		return acc
	} else {
		nm := xafTraitImplMemberName(xafItemNode(alHead(members)))
		return xafCollectMemberNames(
			alTail(members),
			func() any { if (nm == nil) { return acc }; return alPut(acc, nm, true) }(),
		)
	}
}

// Recognize the `trait` and `impl` declaration heads, whose headers and method declarations
// are never expression sites for rewriting, folding, or discovery.
// local
func xafTraitImplHeadP(name any) any {
	return (alEqual(name, "trait") || alEqual(name, "impl"))
}

// Reject top-level definition forms, quotes, and unquoted heads as Tier 2 template roots.
func xafT2BadTmplHeadP(hd any) any {
	return alOr(
		(!(xafUnqInner(hd) == nil)),
		func() any {
			return alOr(
				xafIsUnqSpliceP(hd),
				func() any {
					return alOr(
						xafIsAnyQqP(hd),
						func() any {
							return alOr(
								xafHasTrailingHashNodeP(hd),
								func() any {
									return func() any {
										hn := xafSymLow(hd)
										return alOr(
											alEqual(hn, "def"),
											func() any {
												return alOr(
													alEqual(hn, "defun"),
													func() any {
														return alOr(
															alEqual(hn, "def-"),
															func() any {
																return alOr(
																	alEqual(hn, "defun-local"),
																	func() any {
																		return alOr(
																			alEqual(hn, "defmacro"),
																			func() any {
																				return alOr(
																					alEqual(hn, "defvar"),
																					func() any {
																						return alOr(
																							alEqual(hn, "struct"),
																							func() any {
																								return alOr(
																									alEqual(hn, "defstruct"),
																									func() any {
																										return alOr(
																											alEqual(hn, "data"),
																											func() any {
																												return alOr(
																													alEqual(hn, "module"),
																													func() any {
																														return alOr(
																															alEqual(hn, "import"),
																															func() any {
																																return alOr(
																																	alEqual(hn, "export"),
																																	func() any {
																																		return alOr(
																																			alEqual(hn, "extern-c"),
																																			func() any {
																																				return alOr(
																																					alEqual(hn, "export-c"),
																																					func() any {
																																						return alOr(
																																							xafTraitImplHeadP(hn),
																																							func() any {
																																								return (alEqual(hn, "pack-dyn") ||
																																									alEqual(hn, "quote") ||
																																									alEqual(hn, "quasiquote") ||
																																									alEqual(hn, "unquote") ||
																																									alEqual(hn, "unquote-splicing"))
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

// Harvest unique, unshadowed pure quasiquote `defmacro` definitions in a scope as Tier 2 fold specs.
func xafCollectT2Macros(items any, topdefs any, mcnts any, fctx0 any, acc any) any {
	if (items == nil) {
		return reverse(acc)
	} else {
		nd := xafItemNode(alHead(items))
		if (alEq(alAt(nd, 0), alSym("list")) &&
			(xafListLen(alAt(nd, 1)) == 4) &&
			alEqual(xafListHeadLow(nd), "defmacro")) {
			xs := alAt(nd, 1)
			mnd := xafItemNode(alHead(alTail(xs)))
			pnd := xafItemNode(nth(2, xs))
			bnd := xafItemNode(nth(3, xs))
			mlow := xafSymLow(mnd)
			if ((!(mlow == nil)) &&
				alTruthy(xafValidMacroBinderP(mlow)) &&
				(!alTruthy(xafT2ReservedNameP(mlow))) &&
				(alGet(mcnts, mlow) == 1) &&
				(alGet(topdefs, mlow) == nil) &&
				alEq(alAt(pnd, 0), alSym("list"))) {
				okp, params, pset := xafT2ParseParams(alAt(pnd, 1), map[any]any{}, nil)
				tmpl := func() any { if alTruthy(okp) { return xafQqInner(bnd) }; return nil }()
				if (alTruthy(okp) &&
					(!(tmpl == nil)) &&
					alEq(alAt(tmpl, 0), alSym("list")) &&
					pairp(alAt(tmpl, 1)) &&
					(!(alTruthy(xafT2BadTmplHeadP(xafItemNode(alHead(alAt(tmpl, 1)))))))) {
					okt, used := xafT2ValidateTmpl(tmpl, pset, nil, map[any]any{}, fctx0)
					if (alTruthy(okt) && alTruthy(xafT2AllParamsUsedP(params, used))) {
						return xafCollectT2Macros(
							alTail(items),
							topdefs,
							mcnts,
							fctx0,
							alCons([]any{alAt(mnd, 1), mlow, params, tmpl, xafDiscTmplFreeSyms(tmpl, map[any]any{}, nil)}, acc),
						)
					} else {
						return xafCollectT2Macros(alTail(items), topdefs, mcnts, fctx0, acc)
					}
				} else {
					return xafCollectT2Macros(alTail(items), topdefs, mcnts, fctx0, acc)
				}
			} else {
				return xafCollectT2Macros(alTail(items), topdefs, mcnts, fctx0, acc)
			}
		} else {
			return xafCollectT2Macros(alTail(items), topdefs, mcnts, fctx0, acc)
		}
	}
}

// Initialize a scope's fold context with harvested definitions, module-local tables, and Tier 2 macro specs.
func xafBuildFoldCtxInit(items any, isMod any, fileTopdefs any) any {
	topdefs, mcnts := xafCollectScopeDefs(items, map[any]any{}, map[any]any{})
	modLocals := func() any { if alTruthy(isMod) { return xafPutStrList(mapKeys(mcnts), topdefs) }; return nil }()
	ftd := func() any { if (fileTopdefs == nil) { return topdefs }; return fileTopdefs }()
	fctx0 := []any{map[any]any{}, nil, topdefs, mcnts, modLocals, map[any]any{}, map[any]any{}, nil, ftd}
	t2List := xafCollectT2Macros(items, topdefs, mcnts, fctx0, nil)
	return []any{map[any]any{}, t2List, topdefs, mcnts, modLocals, map[any]any{}, map[any]any{}, nil, ftd}
}

// Tier 1 Folding: when, unless, when-let, if-let
// Check whether a `(progn ...)` branch can be spliced into `when`/`unless`/`when-let` without losing comments.
func xafPrognUnwrapOkP(nd any, it any, nb any, fctx any) any {
	return alAnd(
		alEq(alAt(nd, 0), alSym("list")),
		func() any {
			return alAnd(
				alEqual(xafListHeadLow(nd), "progn"),
				func() any {
					return alAnd(
						pairp(alTail(alAt(nd, 1))),
						func() any {
							return alAnd(
								xafCoreUnshadowedP("progn", nb, fctx),
								func() any {
									return ((!(alTruthy(xafItemHasCmtsP(alHead(alAt(nd, 1)))))) &&
										(xafStripBlankTriv(alAt(nd, 2), nil) == nil) &&
										(alLen(xafItemEol(it)) == 0))
								},
							)
						},
					)
				},
			)
		},
	)
}

// Tier 1 fold: rewrite `(if c body nil)` to `when` and `(if c nil body)` to `unless` with shrinkage/comment checks.
func xafTryFoldIfT1(nd any, bound any) (any, any) {
	fctx := alGet(bound, "__xaf_fold_ctx__")
	if ((fctx == nil) || (!(alEq(alAt(nd, 0), alSym("list")))) || (!(xafListLen(alAt(nd, 1)) == 4))) {
		return nil, nd
	} else {
		items := alAt(nd, 1)
		hdIt := alHead(items)
		cIt := alHead(alTail(items))
		thnIt := nth(2, items)
		elsIt := nth(3, items)
		thnNd := xafItemNode(thnIt)
		elsNd := xafItemNode(elsIt)
		thnNil := alEqual(xafSymLow(thnNd), "nil")
		elsNil := alEqual(xafSymLow(elsNd), "nil")
		if ((!(alEqual(xafSymLow(xafItemNode(hdIt)), "if"))) ||
			alTruthy(xafItemHasCmtsP(hdIt)) ||
			(!(alTruthy(xafCoreUnshadowedP("if", bound, fctx)))) ||
			(!(alTruthy(xafCoreUnshadowedP("nil", bound, fctx))))) {
			return nil, nd
		} else if (alTruthy(elsNil) && (!alTruthy(thnNil))) {
			tgt := xafT1Target("when", bound, fctx)
			if ((tgt == nil) || alTruthy(xafItemHasCmtsP(elsIt))) {
				return nil, nd
			} else {
				bodyIts := func() any {
					if alTruthy(xafPrognUnwrapOkP(thnNd, thnIt, bound, fctx)) {
						pargs := alTail(alAt(thnNd, 1))
						plead := xafStripBlankTriv(xafItemTriv(thnIt), nil)
						if (plead == nil) {
							return pargs
						} else {
							return alCons(xafPrependTrivToItem(plead, alHead(pargs)), alTail(pargs))
						}
					} else {
						return []any{thnIt}
					}
				}()
				res := xafMkListNode(alCons(xafMkSymItem(tgt), alCons(cIt, bodyIts)), alAt(nd, 2))
				if ((xafAstNodeCount(res) < xafAstNodeCount(nd)) &&
					alEqual(xafCstNodeCmts(nd), xafCstNodeCmts(res))) {
					return true, res
				} else {
					return nil, nd
				}
			}
		} else if (alTruthy(thnNil) && (!alTruthy(elsNil))) {
			tgt := xafT1Target("unless", bound, fctx)
			if ((tgt == nil) || alTruthy(xafItemHasCmtsP(thnIt))) {
				return nil, nd
			} else {
				bodyIts := func() any {
					if alTruthy(xafPrognUnwrapOkP(elsNd, elsIt, bound, fctx)) {
						pargs := alTail(alAt(elsNd, 1))
						plead := xafStripBlankTriv(xafItemTriv(elsIt), nil)
						if (plead == nil) {
							return pargs
						} else {
							return alCons(xafPrependTrivToItem(plead, alHead(pargs)), alTail(pargs))
						}
					} else {
						return []any{elsIt}
					}
				}()
				res := xafMkListNode(alCons(xafMkSymItem(tgt), alCons(cIt, bodyIts)), alAt(nd, 2))
				if ((xafAstNodeCount(res) < xafAstNodeCount(nd)) &&
					alEqual(xafCstNodeCmts(nd), xafCstNodeCmts(res))) {
					return true, res
				} else {
					return nil, nd
				}
			}
		} else {
			return nil, nd
		}
	}
}

// Tier 1 fold: rewrite `(let ((v expr)) (if v then else))` to `when-let` or `if-let` when hygiene and comments hold.
func xafTryFoldLetT1(nd any, bound any, flags any) (any, any) {
	fctx := alGet(bound, "__xaf_fold_ctx__")
	if ((fctx == nil) || (!(alEq(alAt(nd, 0), alSym("list")))) || (!(xafListLen(alAt(nd, 1)) == 3))) {
		return nil, nd
	} else {
		items := alAt(nd, 1)
		hdIt := alHead(items)
		bndsIt := alHead(alTail(items))
		bodyIt := nth(2, items)
		bndsNd := xafItemNode(bndsIt)
		bodyNd := xafItemNode(bodyIt)
		if ((!(alEqual(xafSymLow(xafItemNode(hdIt)), "let"))) ||
			(!(alEq(alAt(bndsNd, 0), alSym("list")))) ||
			(!(xafListLen(alAt(bndsNd, 1)) == 1)) ||
			(!(alEq(alAt(bodyNd, 0), alSym("list")))) ||
			(!(xafListLen(alAt(bodyNd, 1)) == 4)) ||
			(!(alEqual(xafListHeadLow(bodyNd), "if"))) ||
			alTruthy(xafItemHasCmtsP(hdIt)) ||
			alTruthy(xafItemHasCmtsP(bndsIt)) ||
			(!(xafStripBlankTriv(alAt(bndsNd, 2), nil) == nil)) ||
			(alLen(xafItemEol(bodyIt)) > 0) ||
			(!(xafStripBlankTriv(alAt(bodyNd, 2), nil) == nil)) ||
			(!(alTruthy(xafCoreUnshadowedP("let", bound, fctx)))) ||
			(!(alTruthy(xafCoreUnshadowedP("if", bound, fctx)))) ||
			(!(alTruthy(xafCoreUnshadowedP("nil", bound, fctx))))) {
			return nil, nd
		} else {
			bi := alHead(alAt(bndsNd, 1))
			bndNd := xafItemNode(bi)
			v := xafBndPlainSym(bndNd)
			ifIts := alAt(bodyNd, 1)
			ifHdIt := alHead(ifIts)
			condIt := alHead(alTail(ifIts))
			thnIt := nth(2, ifIts)
			elsIt := nth(3, ifIts)
			condSym := xafSymLow(xafItemNode(condIt))
			thnNd := xafItemNode(thnIt)
			elsNd := xafItemNode(elsIt)
			thnNil := alEqual(xafSymLow(thnNd), "nil")
			elsNil := alEqual(xafSymLow(elsNd), "nil")
			if ((v == nil) ||
				(!alTruthy(xafValidMacroBinderP(v))) ||
				alTruthy(xafBinderModUnsafeP(v, fctx)) ||
				alEqual(v, "if") ||
				alEqual(v, "let") ||
				(!(alEqual(condSym, v))) ||
				alTruthy(xafItemHasCmtsP(ifHdIt)) ||
				alTruthy(xafItemHasCmtsP(condIt))) {
				return nil, nd
			} else {
				nb := alPut(bound, v, true)
				lhsIt := alHead(alAt(bndNd, 1))
				rhsIt := alHead(alTail(alAt(bndNd, 1)))
				bodyLead := xafStripBlankTriv(xafItemTriv(bodyIt), nil)
				if (alTruthy(elsNil) && (!alTruthy(thnNil))) {
					tgt := xafT1Target("when-let", bound, fctx)
					if ((tgt == nil) || alTruthy(xafItemHasCmtsP(elsIt))) {
						return nil, nd
					} else {
						rchg, rhs2 := xafXformNode(xafItemNode(rhsIt), bound, flags)
						bi2 := func() any { if alTruthy(rchg) { return xafItemWithNode(bi, xafMkListNode([]any{lhsIt, xafItemWithNode(rhsIt, rhs2)}, alAt(bndNd, 2))) }; return bi }()
						if alTruthy(xafPrognUnwrapOkP(thnNd, thnIt, nb, fctx)) {
							_, pbody2 := xafXformItems(alTail(alAt(thnNd, 1)), nb, flags)
							lead := xafAppend(bodyLead, xafStripBlankTriv(xafItemTriv(thnIt), nil))
							bIts := func() any { if (lead == nil) { return pbody2 }; return alCons(xafPrependTrivToItem(lead, alHead(pbody2)), alTail(pbody2)) }()
							res := xafMkListNode(alCons(xafMkSymItem(tgt), alCons(bi2, bIts)), alAt(nd, 2))
							postCnt := alWrap((9 + alWrap((xafAstNodeCount(xafItemNode(bi2)) + xafAstNodeCountItems(pbody2, 0)))))
							if ((xafAstNodeCount(res) < postCnt) && alEqual(xafCstNodeCmts(nd), xafCstNodeCmts(res))) {
								return true, res
							} else {
								return nil, nd
							}
						} else {
							tchg, thn2 := xafXformNode(thnNd, nb, flags)
							thnIt2 := xafPrependTrivToItem(
								bodyLead,
								func() any { if alTruthy(tchg) { return xafItemWithNode(thnIt, thn2) }; return thnIt }(),
							)
							res := xafMkListNode([]any{xafMkSymItem(tgt), bi2, thnIt2}, alAt(nd, 2))
							postCnt := alWrap((7 + alWrap((xafAstNodeCount(xafItemNode(bi2)) + xafAstNodeCount(thn2)))))
							if ((!(alEqual(xafSymLow(thn2), "nil"))) &&
								(xafAstNodeCount(res) < postCnt) &&
								alEqual(xafCstNodeCmts(nd), xafCstNodeCmts(res))) {
								return true, res
							} else {
								return nil, nd
							}
						}
					}
				} else if (!alTruthy(elsNil)) {
					tgt := xafT1Target("if-let", bound, fctx)
					if ((tgt == nil) ||
						alTruthy(xafMentionsSym(elsNd, v)) ||
						alTruthy(xafHasUserMacCallP(elsNd, bound))) {
						return nil, nd
					} else {
						rchg, rhs2 := xafXformNode(xafItemNode(rhsIt), bound, flags)
						tchg, thn2 := xafXformNode(thnNd, nb, flags)
						echg, els2 := xafXformNode(elsNd, nb, flags)
						if (alEqual(xafSymLow(els2), "nil") || alTruthy(xafMentionsSym(els2, v))) {
							return nil, nd
						} else {
							bi2 := func() any { if alTruthy(rchg) { return xafItemWithNode(bi, xafMkListNode([]any{lhsIt, xafItemWithNode(rhsIt, rhs2)}, alAt(bndNd, 2))) }; return bi }()
							thnIt2 := xafPrependTrivToItem(
								bodyLead,
								func() any { if alTruthy(tchg) { return xafItemWithNode(thnIt, thn2) }; return thnIt }(),
							)
							elsIt2 := func() any { if alTruthy(echg) { return xafItemWithNode(elsIt, els2) }; return elsIt }()
							res := xafMkListNode([]any{xafMkSymItem(tgt), bi2, thnIt2, elsIt2}, alAt(nd, 2))
							postCnt := alWrap((6 + alWrap((xafAstNodeCount(xafItemNode(bi2)) + alWrap((xafAstNodeCount(thn2) + xafAstNodeCount(els2)))))))
							if ((xafAstNodeCount(res) < postCnt) && alEqual(xafCstNodeCmts(nd), xafCstNodeCmts(res))) {
								return true, res
							} else {
								return nil, nd
							}
						}
					}
				} else {
					return nil, nd
				}
			}
		}
	}
}

// Tier 2 Folding: Pure Template Macro Anti-Unification + Self-Certifying Round-Trip
// menv = #(bound fctx gs-scope tloc)
// mst  = #(pmap gsmap revgs)  (pmap maps param -> (cons nd bound))
// Check whether a template literal symbol is shadowed by an in-scope auto-gensym binding.
func xafGsScopeCollidesSymP(sym any, gsScope any, gsmap any) any {
	if (gsScope == nil) {
		return nil
	} else if alEqual(alGet(gsmap, alHead(gsScope)), sym) {
		return true
	} else {
		return xafGsScopeCollidesSymP(sym, alTail(gsScope), gsmap)
	}
}

// Check whether a matched macro argument references a local variable bound by an enclosing template gensym.
func xafGsScopeCapturedByArgP(argNd any, gsScope any, gsmap any) any {
	if (gsScope == nil) {
		return nil
	} else if alTruthy(func() any {
		mapped := alGet(gsmap, alHead(gsScope))
		return alAnd((!(mapped == nil)), func() any { return xafMentionsSym(argNd, mapped) })
	}()) {
		return true
	} else {
		return xafGsScopeCapturedByArgP(argNd, alTail(gsScope), gsmap)
	}
}

// Match a template auto-gensym binder against a source symbol, enforcing a 1-to-1 bijection across bindings.
func xafMatchGsBinder(gs any, candNd any, gsmap any, revgs any, newGs any) (any, any, any, any) {
	if ((!alTruthy(xafIsSymNode(candNd))) || alTruthy(xafListMemStr(newGs, gs))) {
		return nil, nil, nil, nil
	} else {
		sym := alAt(candNd, 2)
		if (!alTruthy(xafValidMacroBinderP(sym))) {
			return nil, nil, nil, nil
		} else {
			prev := alGet(gsmap, gs)
			if (!(prev == nil)) {
				if alEqual(prev, sym) {
					return true, gsmap, revgs, alCons(gs, newGs)
				} else {
					return nil, nil, nil, nil
				}
			} else if alHas(revgs, sym) {
				return nil, nil, nil, nil
			} else {
				return true, alPut(gsmap, gs, sym), alPut(revgs, sym, gs), alCons(gs, newGs)
			}
		}
	}
}

// Match a non-gensym template binder (plain, typed, or unquoted param) against a source binding LHS.
func xafMatchLiteralBinderNode(tlhs any, nlhs any, evalMenv any, mst any) any {
	if (!(xafUnqInner(tlhs) == nil)) {
		name := xafSymLow(nlhs)
		fctx := alAt(evalMenv, 1)
		if ((alTruthy(xafValidMacroBinderP(name)) && (!alTruthy(xafHasTrailingHashP(name)))) ||
			(alEq(alAt(nlhs, 0), alSym("list")) &&
				pairp(alAt(nlhs, 1)) &&
				pairp(alTail(alAt(nlhs, 1))) &&
				alTruthy(func() any {
					pnm := xafParamLhsSym(nlhs)
					return alAnd(xafValidMacroBinderP(pnm), func() any { return (!alTruthy(xafHasTrailingHashP(pnm))) })
				}()) &&
				alTruthy(xafT2StaticTypeItemsOkP(alTail(alAt(nlhs, 1)), fctx)) &&
				(alAt(fctx, 4) == nil) &&
				(alAt(fctx, 7) == nil) &&
				(mapKeys(alAt(fctx, 5)) == nil) &&
				(mapKeys(alAt(fctx, 6)) == nil))) {
			return xafMatchTmpl(tlhs, nlhs, evalMenv, mst, nil)
		} else {
			return nil
		}
	} else if (alEq(alAt(tlhs, 0), alSym("list")) &&
		alEq(alAt(nlhs, 0), alSym("list")) &&
		pairp(alAt(tlhs, 1)) &&
		pairp(alAt(nlhs, 1)) &&
		(xafListLen(alAt(tlhs, 1)) == xafListLen(alAt(nlhs, 1)))) {
		mst1 := xafMatchTmpl(
			xafItemNode(alHead(alAt(tlhs, 1))),
			xafItemNode(alHead(alAt(nlhs, 1))),
			evalMenv,
			mst,
			nil,
		)
		if ((!(mst1 == nil)) &&
			alTruthy(xafNodeStructEqList(alTail(alAt(tlhs, 1)), alTail(alAt(nlhs, 1))))) {
			return mst1
		} else {
			return nil
		}
	} else {
		return xafMatchTmpl(tlhs, nlhs, evalMenv, mst, nil)
	}
}

// Unify `let`/`let*`/`par-let` binding lists between a Tier 2 template and candidate AST while updating scope.
func xafMatchLetBnds(titems any, nitems any, outerMenv any, curMenv any, mst any, seqP any, newGs any, seenPar any) any {
	if ((titems == nil) && (nitems == nil)) {
		ogs := alAt(outerMenv, 2)
		cbound := alAt(curMenv, 0)
		fctx := alAt(curMenv, 1)
		cgs := alAt(curMenv, 2)
		ctloc := alAt(curMenv, 3)
		finGs := func() any { if alTruthy(seqP) { return cgs }; return xafAppend(newGs, ogs) }()
		return alValues(mst, []any{cbound, fctx, finGs, ctloc})
	} else if ((titems == nil) || (nitems == nil)) {
		return alValues(nil, nil)
	} else {
		tb := xafItemNode(alHead(titems))
		nb := xafItemNode(alHead(nitems))
		if ((!(alEq(alAt(tb, 0), alSym("list")))) ||
			(!(alEq(alAt(nb, 0), alSym("list")))) ||
			(!(xafListLen(alAt(tb, 1)) == 2)) ||
			(!(xafListLen(alAt(nb, 1)) == 2))) {
			return alValues(nil, nil)
		} else {
			tlhs := xafItemNode(alHead(alAt(tb, 1)))
			trhs := xafItemNode(alHead(alTail(alAt(tb, 1))))
			nlhs := xafItemNode(alHead(alAt(nb, 1)))
			nrhs := xafItemNode(alHead(alTail(alAt(nb, 1))))
			bnm := xafBndLhsSym(nb)
			fctx := alAt(curMenv, 1)
			if ((!alTruthy(seqP)) && (!(bnm == nil)) && alHas(seenPar, bnm)) {
				return alValues(nil, nil)
			} else {
				seenPar2 := func() any { if (alTruthy(seqP) || (bnm == nil)) { return seenPar }; return alPut(seenPar, bnm, true) }()
				evalMenv := func() any { if alTruthy(seqP) { return curMenv }; return outerMenv }()
				mst1 := xafMatchTmpl(trhs, nrhs, evalMenv, mst, nil)
				if (mst1 == nil) {
					return alValues(nil, nil)
				} else {
					cbound := alAt(curMenv, 0)
					cgs := alAt(curMenv, 2)
					ctloc := alAt(curMenv, 3)
					if alTruthy(xafIsGsNodeP(tlhs)) {
						ok2, g2, r2, ng2 := xafMatchGsBinder(alAt(tlhs, 2), nlhs, alAt(mst1, 1), alAt(mst1, 2), newGs)
						if (ok2 == nil) {
							return alValues(nil, nil)
						} else {
							mst2 := []any{alAt(mst1, 0), g2, r2}
							cbound2 := func() any { if (bnm == nil) { return cbound }; return alPut(cbound, bnm, true) }()
							cgs2 := func() any { if alTruthy(seqP) { return alCons(alAt(tlhs, 2), cgs) }; return cgs }()
							cur2 := []any{cbound2, fctx, cgs2, ctloc}
							return xafMatchLetBnds(alTail(titems), alTail(nitems), outerMenv, cur2, mst2, seqP, ng2, seenPar2)
						}
					} else {
						tbnm := xafBndLhsSym(tb)
						if (((xafUnqInner(tlhs) == nil) && (!(tbnm == nil)) && alTruthy(xafBinderModUnsafeP(tbnm, fctx))) ||
							((!(xafUnqInner(tlhs) == nil)) && (!(bnm == nil)) && alTruthy(xafBinderModUnsafeP(bnm, fctx)))) {
							return alValues(nil, nil)
						} else {
							mst2 := xafMatchLiteralBinderNode(tlhs, nlhs, evalMenv, mst1)
							if (mst2 == nil) {
								return alValues(nil, nil)
							} else {
								cbound2 := func() any { if (bnm == nil) { return cbound }; return alPut(cbound, bnm, true) }()
								ctloc2 := func() any { if ((xafUnqInner(tlhs) == nil) && (!(tbnm == nil))) { return alPut(ctloc, tbnm, true) }; return ctloc }()
								cur2 := []any{cbound2, fctx, cgs, ctloc2}
								return xafMatchLetBnds(alTail(titems), alTail(nitems), outerMenv, cur2, mst2, seqP, newGs, seenPar2)
							}
						}
					}
				}
			}
		}
	}
}

// Unify `lambda`/`mv-let`/`bind` parameter lists between a Tier 2 template and candidate AST.
func xafMatchSymBinders(titems any, nitems any, outerMenv any, curMenv any, mst any, newGs any, seenPar any, allowRest any) any {
	if ((titems == nil) && (nitems == nil)) {
		cbound := alAt(curMenv, 0)
		fctx := alAt(curMenv, 1)
		ctloc := alAt(curMenv, 3)
		return alValues(mst, []any{cbound, fctx, xafAppend(newGs, alAt(outerMenv, 2)), ctloc})
	} else if ((titems == nil) || (nitems == nil)) {
		return alValues(nil, nil)
	} else {
		tn := xafItemNode(alHead(titems))
		nn := xafItemNode(alHead(nitems))
		tRest := alAnd(xafIsSymNode(tn), func() any { return alEqual(alAt(tn, 2), "&rest") })
		nRest := alAnd(xafIsSymNode(nn), func() any { return alEqual(alAt(nn, 2), "&rest") })
		if (alTruthy(tRest) || alTruthy(nRest)) {
			if (alTruthy(allowRest) &&
				alTruthy(tRest) &&
				alTruthy(nRest) &&
				pairp(alTail(titems)) &&
				(alTail(alTail(titems)) == nil) &&
				pairp(alTail(nitems)) &&
				(alTail(alTail(nitems)) == nil)) {
				return xafMatchSymBinders(alTail(titems), alTail(nitems), outerMenv, curMenv, mst, newGs, seenPar, nil)
			} else {
				return alValues(nil, nil)
			}
		} else {
			bnm := xafParamLhsSym(nn)
			cbound := alAt(curMenv, 0)
			fctx := alAt(curMenv, 1)
			cgs := alAt(curMenv, 2)
			ctloc := alAt(curMenv, 3)
			if ((!(bnm == nil)) && alHas(seenPar, bnm)) {
				return alValues(nil, nil)
			} else {
				seenPar2 := func() any { if (bnm == nil) { return seenPar }; return alPut(seenPar, bnm, true) }()
				if alTruthy(xafIsGsNodeP(tn)) {
					ok1, g1, r1, ng1 := xafMatchGsBinder(alAt(tn, 2), nn, alAt(mst, 1), alAt(mst, 2), newGs)
					if (ok1 == nil) {
						return alValues(nil, nil)
					} else {
						mst1 := []any{alAt(mst, 0), g1, r1}
						cbound2 := func() any { if (bnm == nil) { return cbound }; return alPut(cbound, bnm, true) }()
						cur2 := []any{cbound2, fctx, cgs, ctloc}
						return xafMatchSymBinders(
							alTail(titems),
							alTail(nitems),
							outerMenv,
							cur2,
							mst1,
							ng1,
							seenPar2,
							allowRest,
						)
					}
				} else {
					tbnm := xafParamLhsSym(tn)
					if (((xafUnqInner(tn) == nil) && (!(tbnm == nil)) && alTruthy(xafBinderModUnsafeP(tbnm, fctx))) ||
						((!(xafUnqInner(tn) == nil)) && (!(bnm == nil)) && alTruthy(xafBinderModUnsafeP(bnm, fctx)))) {
						return alValues(nil, nil)
					} else {
						mst1 := xafMatchLiteralBinderNode(tn, nn, outerMenv, mst)
						if (mst1 == nil) {
							return alValues(nil, nil)
						} else {
							cbound2 := func() any { if (bnm == nil) { return cbound }; return alPut(cbound, bnm, true) }()
							ctloc2 := func() any { if ((xafUnqInner(tn) == nil) && (!(tbnm == nil))) { return alPut(ctloc, tbnm, true) }; return ctloc }()
							cur2 := []any{cbound2, fctx, cgs, ctloc2}
							return xafMatchSymBinders(
								alTail(titems),
								alTail(nitems),
								outerMenv,
								cur2,
								mst1,
								newGs,
								seenPar2,
								allowRest,
							)
						}
					}
				}
			}
		}
	}
}

// Unify `case` clauses between a Tier 2 template and candidate AST.
func xafMatchCaseCls(tcls any, ncls any, menv any, mst any) any {
	if ((tcls == nil) && (ncls == nil)) {
		return mst
	} else if ((tcls == nil) || (ncls == nil)) {
		return nil
	} else {
		tc := xafItemNode(alHead(tcls))
		nc := xafItemNode(alHead(ncls))
		if ((!(alEq(alAt(tc, 0), alSym("list")))) ||
			(!(alEq(alAt(nc, 0), alSym("list")))) ||
			(alAt(tc, 1) == nil) ||
			(alAt(nc, 1) == nil) ||
			(!(xafListLen(alAt(tc, 1)) == xafListLen(alAt(nc, 1))))) {
			return nil
		} else {
			ttag := xafItemNode(alHead(alAt(tc, 1)))
			ntag := xafItemNode(alHead(alAt(nc, 1)))
			tbody := alTail(alAt(tc, 1))
			nbody := alTail(alAt(nc, 1))
			mst1 := func() any {
				if (!(xafUnqInner(ttag) == nil)) {
					return xafMatchTmpl(ttag, ntag, menv, mst, nil)
				} else if (alTruthy(xafT2QuoteLiteralOkP(ttag)) && alTruthy(xafNodeStructEq(ttag, ntag))) {
					return mst
				} else {
					return nil
				}
			}()
			if (mst1 == nil) {
				return nil
			} else {
				mst2 := xafMatchTmplItems(tbody, nbody, menv, mst1)
				if (mst2 == nil) {
					return nil
				} else {
					return xafMatchCaseCls(alTail(tcls), alTail(ncls), menv, mst2)
				}
			}
		}
	}
}

// Unify `match`/`recv-match` clauses between a Tier 2 template and candidate AST, binding pattern vars.
func xafMatchMatchCls(tcls any, ncls any, menv any, mst any, isRecv any) any {
	if ((tcls == nil) && (ncls == nil)) {
		return mst
	} else if ((tcls == nil) || (ncls == nil)) {
		return nil
	} else {
		tc := xafItemNode(alHead(tcls))
		nc := xafItemNode(alHead(ncls))
		if ((!(alEq(alAt(tc, 0), alSym("list")))) ||
			(!(alEq(alAt(nc, 0), alSym("list")))) ||
			(alAt(tc, 1) == nil) ||
			(alAt(nc, 1) == nil) ||
			(alTail(alAt(tc, 1)) == nil) ||
			(alTail(alAt(nc, 1)) == nil) ||
			(!(xafListLen(alAt(tc, 1)) == xafListLen(alAt(nc, 1))))) {
			return nil
		} else {
			tpat := xafItemNode(alHead(alAt(tc, 1)))
			npat := xafItemNode(alHead(alAt(nc, 1)))
			trest := alTail(alAt(tc, 1))
			nrest := alTail(alAt(nc, 1))
			fctx := alAt(menv, 1)
			isAfter := alAnd(
				isRecv,
				func() any {
					return (alEq(alAt(tpat, 0), alSym("list")) &&
						pairp(alAt(tpat, 1)) &&
						alEqual(xafSymLow(xafItemNode(alHead(alAt(tpat, 1)))), ":after"))
				},
			)
			if ((!alTruthy(isAfter)) &&
				((!(alTruthy(xafPatBindersModOkP(tpat, fctx)))) ||
					(!(alTruthy(xafPatBindersModOkP(npat, fctx)))))) {
				return nil
			} else {
				mst1 := xafMatchTmpl(tpat, npat, menv, mst, nil)
				if (mst1 == nil) {
					return nil
				} else {
					bmenv := func() any {
						if alTruthy(isAfter) {
							return menv
						} else {
							return []any{
								xafBindPatVars(npat, alAt(menv, 0)),
								fctx,
								alAt(menv, 2),
								xafBindPatVars(tpat, alAt(menv, 3)),
							}
						}
					}()
					mst2 := xafMatchTmplItems(trest, nrest, bmenv, mst1)
					if (mst2 == nil) {
						return nil
					} else {
						return xafMatchMatchCls(alTail(tcls), alTail(ncls), menv, mst2, isRecv)
					}
				}
			}
		}
	}
}

// Sequentially unify corresponding items of a template list and candidate list.
func xafMatchTmplItems(titems any, nitems any, menv any, mst any) any {
	if ((titems == nil) && (nitems == nil)) {
		return mst
	} else if ((titems == nil) || (nitems == nil)) {
		return nil
	} else {
		mst1 := xafMatchTmpl(xafItemNode(alHead(titems)), xafItemNode(alHead(nitems)), menv, mst, nil)
		if (mst1 == nil) {
			return nil
		} else {
			return xafMatchTmplItems(alTail(titems), alTail(nitems), menv, mst1)
		}
	}
}

// Match an atom template node against a candidate atom node, checking gensyms, shadowing, and literals.
// local
func xafMatchTmplAtom(tnd any, nd any, menv any, mst any, isHead any) any {
	bound := alAt(menv, 0)
	fctx := alAt(menv, 1)
	gsScope := alAt(menv, 2)
	tloc := alAt(menv, 3)
	gsmap := alAt(mst, 1)
	if alTruthy(xafIsGsNodeP(tnd)) {
		gs := alAt(tnd, 2)
		if (alTruthy(xafListMemStr(gsScope, gs)) &&
			alTruthy(xafIsSymNode(nd)) &&
			((!alTruthy(isHead)) || (!(alTruthy(xafIsCoreSymP(alAt(nd, 2)))))) &&
			alEqual(alAt(nd, 2), alGet(gsmap, gs))) {
			return mst
		} else {
			return nil
		}
	} else if alTruthy(xafHasTrailingHashNodeP(tnd)) {
		return nil
	} else if alTruthy(xafIsSymNode(tnd)) {
		sym := alAt(tnd, 2)
		if (alTruthy(xafIsSymNode(nd)) &&
			alEqual(sym, alAt(nd, 2)) &&
			(!(alTruthy(xafGsScopeCollidesSymP(sym, gsScope, gsmap)))) &&
			((!alTruthy(isHead)) || (alGet(bound, sym) == nil) || alHas(tloc, sym)) &&
			(alHas(tloc, sym) || (!(alTruthy(xafTmplSymModUnsafeP(sym, fctx)))))) {
			return mst
		} else {
			return nil
		}
	} else {
		if ((!alTruthy(xafIsSymNode(nd))) && alEqual(alAt(tnd, 2), alAt(nd, 2))) {
			return mst
		} else {
			return nil
		}
	}
}

// Match a list template node against a candidate list node, extending binder scopes on special forms.
// local
func xafMatchTmplList(tnd any, nd any, menv any, mst any) any {
	bound := alAt(menv, 0)
	fctx := alAt(menv, 1)
	tits := alAt(tnd, 1)
	nits := alAt(nd, 1)
	if ((tits == nil) && (nits == nil)) {
		return mst
	} else if ((tits == nil) || (nits == nil)) {
		return nil
	} else {
		tlen := xafListLen(tits)
		if (!(tlen == xafListLen(nits))) {
			return nil
		} else {
			thd := xafItemNode(alHead(tits))
			nhd := xafItemNode(alHead(nits))
			thn := xafSymLow(thd)
			if alEqual(thn, "quote") {
				if ((tlen == 2) &&
					alTruthy(xafCoreUnshadowedP("quote", bound, fctx)) &&
					alTruthy(xafT2QuoteLiteralOkP(xafItemNode(alHead(alTail(tits))))) &&
					alTruthy(xafNodeStructEq(tnd, nd))) {
					return mst
				} else {
					return nil
				}
			} else {
				mst1 := xafMatchTmpl(thd, nhd, menv, mst, true)
				if (mst1 == nil) {
					return nil
				} else if ((alEqual(thn, "let") ||
						alEqual(thn, "let*") ||
						(alEqual(thn, "par-let") &&
							(tlen >= 3) &&
							alEq(alAt(xafItemNode(alHead(alTail(tits))), 0), alSym("list")) &&
							alEq(alAt(xafItemNode(alHead(alTail(nits))), 0), alSym("list")) &&
							alTruthy(xafAllBndsValidP(alAt(xafItemNode(alHead(alTail(tits))), 1))) &&
							alTruthy(xafAllBndsValidP(alAt(xafItemNode(alHead(alTail(nits))), 1))))) &&
					(tlen >= 3) &&
					alEq(alAt(xafItemNode(alHead(alTail(tits))), 0), alSym("list")) &&
					alEq(alAt(xafItemNode(alHead(alTail(nits))), 0), alSym("list")) &&
					alTruthy(xafCoreUnshadowedP(thn, bound, fctx))) {
					mst2, bmenv := xafMatchLetBnds(
	alAt(xafItemNode(alHead(alTail(tits))), 1),
	alAt(xafItemNode(alHead(alTail(nits))), 1),
	menv,
	menv,
	mst1,
	alEqual(thn, "let*"),
	nil,
	map[any]any{},
)
					if (mst2 == nil) {
						return nil
					} else {
						return xafMatchTmplItems(alTail(alTail(tits)), alTail(alTail(nits)), bmenv, mst2)
					}
				} else if (alEqual(thn, "lambda") &&
					(tlen >= 3) &&
					alEq(alAt(xafItemNode(alHead(alTail(tits))), 0), alSym("list")) &&
					alEq(alAt(xafItemNode(alHead(alTail(nits))), 0), alSym("list")) &&
					alTruthy(xafCoreUnshadowedP("lambda", bound, fctx))) {
					lhdrT, lbodyT := xafSkipLambdaHeader(alTail(alTail(tits)))
					lhdrN, lbodyN := xafSkipLambdaHeader(alTail(alTail(nits)))
					if (!(alTruthy(xafNodeStructEqList(lhdrT, lhdrN)))) {
						return nil
					} else {
						mst2, bmenv := xafMatchSymBinders(
	alAt(xafItemNode(alHead(alTail(tits))), 1),
	alAt(xafItemNode(alHead(alTail(nits))), 1),
	menv,
	menv,
	mst1,
	nil,
	map[any]any{},
	true,
)
						if (mst2 == nil) {
							return nil
						} else {
							return xafMatchTmplItems(lbodyT, lbodyN, bmenv, mst2)
						}
					}
				} else if ((alEqual(thn, "mv-let") || alEqual(thn, "bind")) &&
					(tlen >= 4) &&
					alEq(alAt(xafItemNode(alHead(alTail(tits))), 0), alSym("list")) &&
					alEq(alAt(xafItemNode(alHead(alTail(nits))), 0), alSym("list")) &&
					alTruthy(xafCoreUnshadowedP(thn, bound, fctx))) {
					mst2 := xafMatchTmpl(xafItemNode(nth(2, tits)), xafItemNode(nth(2, nits)), menv, mst1, nil)
					if (mst2 == nil) {
						return nil
					} else {
						mst3, bmenv := xafMatchSymBinders(
	alAt(xafItemNode(alHead(alTail(tits))), 1),
	alAt(xafItemNode(alHead(alTail(nits))), 1),
	menv,
	menv,
	mst2,
	nil,
	map[any]any{},
	nil,
)
						if (mst3 == nil) {
							return nil
						} else {
							return xafMatchTmplItems(alTail(alTail(alTail(tits))), alTail(alTail(alTail(nits))), bmenv, mst3)
						}
					}
				} else if (alEqual(thn, "case") && (tlen >= 2) && alTruthy(xafCoreUnshadowedP("case", bound, fctx))) {
					mst2 := xafMatchTmpl(
						xafItemNode(alHead(alTail(tits))),
						xafItemNode(alHead(alTail(nits))),
						menv,
						mst1,
						nil,
					)
					if (mst2 == nil) {
						return nil
					} else {
						return xafMatchCaseCls(alTail(alTail(tits)), alTail(alTail(nits)), menv, mst2)
					}
				} else if (alEqual(thn, "match") && (tlen >= 2) && alTruthy(xafCoreUnshadowedP("match", bound, fctx))) {
					mst2 := xafMatchTmpl(
						xafItemNode(alHead(alTail(tits))),
						xafItemNode(alHead(alTail(nits))),
						menv,
						mst1,
						nil,
					)
					if (mst2 == nil) {
						return nil
					} else {
						return xafMatchMatchCls(alTail(alTail(tits)), alTail(alTail(nits)), menv, mst2, nil)
					}
				} else if (alEqual(thn, "recv-match") && alTruthy(xafCoreUnshadowedP("recv-match", bound, fctx))) {
					return xafMatchMatchCls(alTail(tits), alTail(nits), menv, mst1, true)
				} else {
					return xafMatchTmplItems(alTail(tits), alTail(nits), menv, mst1)
				}
			}
		}
	}
}

// Anti-unify a Tier 2 macro template against a candidate CST node with capture, purity, and shadowing guards.
func xafMatchTmpl(tnd any, nd any, menv any, mst any, isHead any) any {
	unq := xafUnqInner(tnd)
	bound := alAt(menv, 0)
	fctx := alAt(menv, 1)
	gsScope := alAt(menv, 2)
	if (!(unq == nil)) {
		p := alAt(unq, 2)
		pmap := alAt(mst, 0)
		gsmap := alAt(mst, 1)
		revgs := alAt(mst, 2)
		if (alTruthy(xafGsScopeCapturedByArgP(nd, gsScope, gsmap)) ||
			((!(gsScope == nil)) && alTruthy(xafHasUserMacCallP(nd, bound)))) {
			return nil
		} else if alHas(pmap, p) {
			prev := alGet(pmap, p)
			if (alTruthy(xafNodeStructEq(alHead(prev), nd)) &&
				alTruthy(xafExprPureP(alHead(prev), alTail(prev), fctx)) &&
				alTruthy(xafExprPureP(nd, bound, fctx))) {
				return mst
			} else {
				return nil
			}
		} else {
			return []any{alPut(pmap, p, alCons(nd, bound)), gsmap, revgs}
		}
	} else {
		tk := alAt(tnd, 0)
		nk := alAt(nd, 0)
		if (!(alEq(tk, nk))) {
			return nil
		} else if alEq(tk, alSym("atom")) {
			return xafMatchTmplAtom(tnd, nd, menv, mst, isHead)
		} else if alEq(tk, alSym("quote")) {
			if (alEqual(alAt(tnd, 1), "'") &&
				alTruthy(xafT2QuoteLiteralOkP(xafItemNode(alAt(tnd, 2)))) &&
				alTruthy(xafNodeStructEq(tnd, nd))) {
				return mst
			} else {
				return nil
			}
		} else if alEq(tk, alSym("list")) {
			return xafMatchTmplList(tnd, nd, menv, mst)
		} else {
			return nil
		}
	}
}

// Instantiate every item of a template list for round-trip certification.
func xafInstTmplItems(titems any, pmap any, gsmap any, acc any) any {
	if (titems == nil) {
		return reverse(acc)
	} else {
		nd2 := xafInstTmpl(xafItemNode(alHead(titems)), pmap, gsmap)
		return xafInstTmplItems(alTail(titems), pmap, gsmap, alCons(xafMkItem(nil, nd2, ""), acc))
	}
}

// Re-expand a matched Tier 2 template with its captured arguments and gensyms to certify structural equality.
func xafInstTmpl(tnd any, pmap any, gsmap any) any {
	unq := xafUnqInner(tnd)
	if (!(unq == nil)) {
		return alHead(alGet(pmap, alAt(unq, 2)))
	} else {
		k := alAt(tnd, 0)
		if alEq(k, alSym("atom")) {
			if alTruthy(xafIsGsNodeP(tnd)) {
				mapped := alGet(gsmap, alAt(tnd, 2))
				return []any{alSym("atom"), mapped, mapped, -1, -1, -1, true}
			} else {
				return tnd
			}
		} else if alEq(k, alSym("quote")) {
			return tnd
		} else if alEq(k, alSym("list")) {
			if alEqual(xafListHeadLow(tnd), "quote") {
				return tnd
			} else {
				return xafMkListNode(xafInstTmplItems(alAt(tnd, 1), pmap, gsmap, nil), nil)
			}
		} else {
			return tnd
		}
	}
}

// Assemble the ordered macro call argument items from a matched parameter map.
func xafBuildT2Args(params any, pmap any, acc any) (any, any) {
	if (params == nil) {
		return true, reverse(acc)
	} else {
		p := alHead(params)
		if (!(alHas(pmap, p))) {
			return nil, nil
		} else {
			return xafBuildT2Args(alTail(params), pmap, alCons(xafMkItem(nil, alHead(alGet(pmap, p)), ""), acc))
		}
	}
}

// Core Tier 2 macro-folding matcher that checks shadowing, opaque imports, hygiene, AST shrinkage, comment preservation, and round-trip structural equality.
func xafTryOneT2Core(spec any, nd any, bound any, fctx any, skipTmplInt any, fileHasInt any, siteHasCmts any, knownSz any) (any, any, any) {
	mRaw := alAt(spec, 0)
	mLow := alAt(spec, 1)
	params := alAt(spec, 2)
	tmpl := alAt(spec, 3)
	if ((!(alGet(bound, mLow) == nil)) ||
		alTruthy(xafTimShadowedP(mLow, bound)) ||
		alTruthy(alAt(fctx, 7)) ||
		alTruthy(xafT1UsesNameP(alAt(fctx, 0), mLow)) ||
		alHas(alAt(fctx, 5), mLow)) {
		return nil, nil, 0
	} else {
		em := map[any]any{}
		menv0 := []any{bound, fctx, nil, em}
		mst0 := []any{em, em, em}
		mst := xafMatchTmpl(tmpl, nd, menv0, mst0, nil)
		if ((mst == nil) ||
			alTruthy(xafHasUserMacCallP(tmpl, bound)) ||
			((!alTruthy(skipTmplInt)) && alTruthy(xafHasInternalSymLoop([]any{tmpl})))) {
			return nil, nil, 0
		} else {
			pmap := alAt(mst, 0)
			gsmap := alAt(mst, 1)
			oka, argIts := xafBuildT2Args(params, pmap, nil)
			if ((oka == nil) || (alTruthy(fileHasInt) && alTruthy(xafItemsHaveInternalSymP(argIts)))) {
				return nil, nil, 0
			} else {
				oldCnt := func() any { if (knownSz > 0) { return knownSz }; return xafAstNodeCount(nd) }()
				newCnt := alWrap((2 + xafAstNodeCountItems(argIts, 0)))
				if (!(newCnt < oldCnt)) {
					return nil, nil, 0
				} else {
					callNd := xafMkListNode(alCons(xafMkSymItem(mRaw), argIts), alAt(nd, 2))
					if (alTruthy(siteHasCmts) &&
						alTruthy(xafCstHasCmtsP(nd)) &&
						(!(alEqual(xafCstNodeCmts(nd), xafCstNodeCmts(callNd))))) {
						return nil, nil, 0
					} else {
						inst := xafInstTmpl(tmpl, pmap, gsmap)
						if alTruthy(xafNodeStructEq(inst, nd)) {
							return true, callNd, newCnt
						} else {
							return nil, nil, 0
						}
					}
				}
			}
		}
	}
}

// Attempt to fold a CST node with one Tier 2 macro spec and verify round-trip equality, shrinkage, and comments.
func xafTryOneT2(spec any, nd any, bound any, fctx any) any {
	return xafTryOneT2Core(spec, nd, bound, fctx, nil, true, true, 0)
}

// Try all candidate Tier 2 macros against a node and pick the smallest valid fold.
func xafTryFoldT2Loop(specs any, nd any, bound any, fctx any, discoveryP any, bestNd any, bestCnt any) (any, any) {
	if (specs == nil) {
		if (bestNd == nil) {
			return nil, nd
		} else {
			return true, bestNd
		}
	} else {
		spec := alHead(specs)
		if (alTruthy(discoveryP) && alTruthy(xafDiscCapturesBoundP(alAt(spec, 4), bound))) {
			return xafTryFoldT2Loop(alTail(specs), nd, bound, fctx, discoveryP, bestNd, bestCnt)
		} else {
			ok, cand, cnt := xafTryOneT2(spec, nd, bound, fctx)
			if (alTruthy(ok) && ((bestNd == nil) || (cnt < bestCnt))) {
				return xafTryFoldT2Loop(alTail(specs), nd, bound, fctx, discoveryP, cand, cnt)
			} else {
				return xafTryFoldT2Loop(alTail(specs), nd, bound, fctx, discoveryP, bestNd, bestCnt)
			}
		}
	}
}

// Entry point attempting Tier 2 macro folding on a list node when a fold context is active.
func xafTryFoldT2(nd any, bound any, discoveryP any) (any, any) {
	fctx := alGet(bound, "__xaf_fold_ctx__")
	if ((fctx == nil) || (!(alEq(alAt(nd, 0), alSym("list")))) || (alAt(fctx, 1) == nil)) {
		return nil, nd
	} else {
		return xafTryFoldT2Loop(alAt(fctx, 1), nd, bound, fctx, discoveryP, nil, 0)
	}
}

// Finalize a transformed list node and optionally run Tier 2 macro folding when enabled.
func xafFinishListNode(chg any, items any, trail any, orig any, bound any, flags any) (any, any) {
	cur := func() any { if alTruthy(chg) { return xafMkListNode(items, trail) }; return orig }()
	if (alTruthy(alAt(flags, 4)) && (!(alTruthy(alAt(flags, 5))))) {
		fchg, fnd := xafTryFoldT2(cur, bound, nil)
		if alTruthy(fchg) {
			return true, fnd
		} else {
			return chg, cur
		}
	} else {
		return chg, cur
	}
}

// ->> steps: a symbol-headed step is never macro-expanded by the expander, so only
// transform its arguments, never the step node itself (no fold of the step head).
func xafXformThreadSteps(items any, bound any, flags any, acc any, anyChg any) (any, any) {
	if (items == nil) {
		return anyChg, reverse(acc)
	} else {
		it := alHead(items)
		snd := xafItemNode(it)
		if (alEq(alAt(snd, 0), alSym("list")) &&
			pairp(alAt(snd, 1)) &&
			alTruthy(xafIsSymNode(xafItemNode(alHead(alAt(snd, 1)))))) {
			chg, args2 := xafXformItems(alTail(alAt(snd, 1)), bound, flags)
			it2 := func() any { if alTruthy(chg) { return xafItemWithNode(it, xafMkListNode(alCons(alHead(alAt(snd, 1)), args2), alAt(snd, 2))) }; return it }()
			return xafXformThreadSteps(
				alTail(items),
				bound,
				flags,
				alCons(it2, acc),
				alOr(anyChg, func() any { return chg }),
			)
		} else {
			chg, nd2 := xafXformNode(snd, bound, flags)
			it2 := func() any { if alTruthy(chg) { return xafItemWithNode(it, nd2) }; return it }()
			return xafXformThreadSteps(
				alTail(items),
				bound,
				flags,
				alCons(it2, acc),
				alOr(anyChg, func() any { return chg }),
			)
		}
	}
}

// Transform siblings bottom-up, then reverse the rebuilt list after the first edit.
// local
func xafXformItemsChanged(items [][]any, bound map[any]any, flags []any, acc [][]any) (any, any) {
	if (items == nil) {
		return true, reverse(acc)
	} else {
		it := alHead(items)
		nd := xafItemNode(it)
		if alEq(alAt(nd, 0), alSym("list")) {
			chg, nd2 := xafXformNode(nd, bound, flags)
			return xafXformItemsChanged(
				alTail(items),
				bound,
				flags,
				alCons(func() any { if alTruthy(chg) { return xafItemWithNode(it, nd2) }; return it }(), acc),
			)
		} else {
			return xafXformItemsChanged(alTail(items), bound, flags, alCons(it, acc))
		}
	}
}

// Copy only the prefix that precedes an actual rewrite.
// local
func xafXformItemsPrefix(items [][]any, n int64, acc [][]any) [][]any {
	if (n == 0) {
		return acc
	} else {
		return xafXformItemsPrefix(alTail(items), alWrap((n - 1)), alCons(alHead(items), acc))
	}
}

// Scan unchanged siblings without allocating; only list nodes are transformable.
// local
func xafXformItemsLoop(items [][]any, bound map[any]any, flags []any, orig [][]any, n int64) (any, any) {
	if (items == nil) {
		return nil, orig
	} else {
		it := alHead(items)
		nd := xafItemNode(it)
		if alEq(alAt(nd, 0), alSym("list")) {
			chg, nd2 := func() any { if alTruthy(alAt(flags, 4)) { return xafXformNode(nd, bound, flags) }; return xafXformNodeInner(nd, bound, flags) }()
			if alTruthy(chg) {
				return xafXformItemsChanged(
					alTail(items),
					bound,
					flags,
					alCons(xafItemWithNode(it, nd2), xafXformItemsPrefix(orig, n, nil)),
				)
			} else {
				return xafXformItemsLoop(alTail(items), bound, flags, orig, alWrap((n + 1)))
			}
		} else {
			return xafXformItemsLoop(alTail(items), bound, flags, orig, alWrap((n + 1)))
		}
	}
}

// Transform siblings under one lexical scope, sharing the input list when no node changed.
// local
func xafXformItems(items [][]any, bound map[any]any, flags []any) any {
	return xafXformItemsLoop(items, bound, flags, items, 0)
}

// Recognize function definition heads (`def`, `defun`, `def-`, `defun-local`).
func xafDefunHeadP(name any) any {
	return (alEqual(name, "def") ||
		alEqual(name, "defun") ||
		alEqual(name, "def-") ||
		alEqual(name, "defun-local"))
}

// Mark single-line predicate list items that exceed the column budget as synthetic so the emitter wraps them.
// local
func xafMarkOverColItems(items any, src any, limit any, acc any) any {
	if (items == nil) {
		return reverse(acc)
	} else {
		it := alHead(items)
		nd := xafItemNode(it)
		it2 := func() any {
			if (alEq(alAt(nd, 0), alSym("list")) &&
				pairp(alAt(nd, 1)) &&
				pairp(alTail(alAt(nd, 1))) &&
				alTruthy(xafNodeOverColP(nd, src, limit))) {
				return xafItemWithNode(it, xafMkListNode(alAt(nd, 1), alAt(nd, 2)))
			} else {
				return it
			}
		}()
		return xafMarkOverColItems(alTail(items), src, limit, alCons(it2, acc))
	}
}

// Transform predicate expressions inside a refinement type `(Base b p1 p2 ...)` using ordinary expression rules.
// local
func xafXformRefinementType(nd any, items any, bound any, flags any, src any) (any, any) {
	baseIt := alHead(items)
	bIt := alHead(alTail(items))
	preds := alTail(alTail(items))
	bnm := alAt(xafItemNode(bIt), 2)
	pbound := alPut(bound, bnm, true)
	pflags := []any{alAt(flags, 0), alAt(flags, 1), alAt(flags, 2), alAt(flags, 3), nil, nil}
	pchg, preds2 := xafXformItems(preds, pbound, pflags)
	over := alAnd((!alTruthy(pchg)), func() any { return xafNodeOverColP(nd, src, 88) })
	if (alTruthy(pchg) || alTruthy(over)) {
		preds3 := func() any { if alTruthy(over) { return xafMarkOverColItems(preds2, src, 88, nil) }; return preds2 }()
		return true, xafMkListNode(alCons(baseIt, alCons(bIt, preds3)), alAt(nd, 2))
	} else {
		return nil, nd
	}
}

// Transform a list of sibling type-expression items, preserving unchanged items verbatim.
// local
func xafXformTypeItems(items any, bound any, flags any, acc any, anyChg any) (any, any) {
	if (items == nil) {
		return anyChg, reverse(acc)
	} else {
		it := alHead(items)
		nd := xafItemNode(it)
		if alEq(alAt(nd, 0), alSym("list")) {
			chg, nd2 := xafXformTypeNode(nd, bound, flags)
			it2 := func() any { if alTruthy(chg) { return xafItemWithNode(it, nd2) }; return it }()
			return xafXformTypeItems(
				alTail(items),
				bound,
				flags,
				alCons(it2, acc),
				alOr(anyChg, func() any { return chg }),
			)
		} else {
			return xafXformTypeItems(alTail(items), bound, flags, alCons(it, acc), anyChg)
		}
	}
}

// Transform parameter and return types inside a `(fn (A ...) R [eff])` function type.
// local
func xafXformFnType(nd any, items any, bound any, flags any) any {
	pIt := alHead(alTail(items))
	pNd := xafItemNode(pIt)
	rest := alTail(alTail(items))
	pchg, pIt2 := func() any {
	if alEq(alAt(pNd, 0), alSym("list")) {
		c, ps2 := xafXformTypeItems(alAt(pNd, 1), bound, flags, nil, nil)
		if alTruthy(c) {
			return alValues(true, xafItemWithNode(pIt, xafMkListNode(ps2, alAt(pNd, 2))))
		} else {
			return alValues(nil, pIt)
		}
	} else {
		return alValues(nil, pIt)
	}
}()
	rchg, rest2 := func() any {
	if pairp(rest) {
		c, r2 := xafXformTypeNode(xafItemNode(alHead(rest)), bound, flags)
		if alTruthy(c) {
			return alValues(true, alCons(xafItemWithNode(alHead(rest), r2), alTail(rest)))
		} else {
			return alValues(nil, rest)
		}
	} else {
		return alValues(nil, rest)
	}
}()
	return xafRetListIf(
		alOr(pchg, func() any { return rchg }),
		alCons(alHead(items), alCons(pIt2, rest2)),
		alAt(nd, 2),
		nd,
	)
}

// Transform a type expression: format refinement predicates and wrap over-wide singleton unions at 88 cols.
// local
func xafXformTypeNode(nd any, bound any, flags any) (any, any) {
	if (alTruthy(alAt(flags, 5)) || (!(alEq(alAt(nd, 0), alSym("list"))))) {
		return nil, nd
	} else {
		items := alAt(nd, 1)
		if (items == nil) {
			return nil, nd
		} else {
			tmap := alGet(bound, "__xaf_types__")
			src := alGet(bound, "__xaf_src__")
			hdIt := alHead(items)
			hn := xafSymLow(xafItemNode(hdIt))
			if alTruthy(xafIsRefinementTypeP(nd, tmap)) {
				return xafXformRefinementType(nd, items, bound, flags, src)
			} else if (alEqual(hn, "or") && pairp(alTail(items))) {
				chg, args2 := xafXformTypeItems(alTail(items), bound, flags, nil, nil)
				newArgs := func() any { if alTruthy(chg) { return args2 }; return alTail(items) }()
				hasSing := xafItemsHaveSingletonTypeP(newArgs)
				wrapP := alAnd(
					(!alTruthy(chg)),
					func() any {
						return alAnd(
							pairp(alTail(alTail(items))),
							func() any {
								return alAnd(hasSing, func() any { return xafNodeOverColP(nd, src, 88) })
							},
						)
					},
				)
				if (alTruthy(chg) || alTruthy(wrapP)) {
					return true, func() any { if alTruthy(hasSing) { return xafMkTypeOrNode(alCons(hdIt, newArgs), alAt(nd, 2)) }; return xafMkListNode(alCons(hdIt, newArgs), alAt(nd, 2)) }()
				} else {
					return nil, nd
				}
			} else if alTruthy(xafT15RecordHeadP(hn)) {
				return xafT15XformRecordType(nd, items, bound, flags, src)
			} else if ((!(hn == nil)) && alTruthy(xafT21VecnHeadP(hn))) {
				return xafT21XformVecnType(nd, items, bound, flags, src)
			} else if ((alEqual(hn, "fn") || alEqual(hn, "function")) && pairp(alTail(items))) {
				return xafXformFnType(nd, items, bound, flags)
			} else if alEqual(hn, "quote") {
				return nil, nd
			} else {
				chg, args2 := xafXformTypeItems(alTail(items), bound, flags, nil, nil)
				return xafRetListIf(chg, alCons(hdIt, args2), alAt(nd, 2), nd)
			}
		}
	}
}

// Transform the RHS type of a top-level or module `(type Name RHS)` alias declaration.
func xafXformTypeDeclNode(nd any, bound any, flags any) (any, any) {
	if (alTruthy(alAt(flags, 5)) ||
		(!(alEq(alAt(nd, 0), alSym("list")))) ||
		(!(xafListLen(alAt(nd, 1)) == 3))) {
		return nil, nd
	} else {
		items := alAt(nd, 1)
		hdrNd := xafItemNode(alHead(alTail(items)))
		rhsIt := nth(2, items)
		b1 := func() any {
			if (alEq(alAt(hdrNd, 0), alSym("list")) && pairp(alAt(hdrNd, 1)) && pairp(alTail(alAt(hdrNd, 1)))) {
				return alPut(bound, "__xaf_fn_tparams__", xafBindTparamsMap(
					alTail(alAt(hdrNd, 1)),
					alMapGetOr(bound, "__xaf_fn_tparams__", map[any]any{}),
				))
			} else {
				return bound
			}
		}()
		chg, rhs2 := xafXformTypeNode(xafItemNode(rhsIt), b1, flags)
		return xafRetListIf(
			chg,
			[]any{alHead(items), alHead(alTail(items)), xafItemWithNode(rhsIt, rhs2)},
			alAt(nd, 2),
			nd,
		)
	}
}

// Transform the type annotation inside a single `(var Type)` binder item when present.
// local
func xafXformTypedBinderItem(it any, bound any, flags any) (any, any) {
	nd := xafItemNode(it)
	if (alEq(alAt(nd, 0), alSym("list")) &&
		alTruthy(func() any {
			xs := alAt(nd, 1)
			return alAnd(
				pairp(xs),
				func() any {
					return alAnd(
						pairp(alTail(xs)),
						func() any {
							return alAnd((alTail(alTail(xs)) == nil), func() any { return xafIsSymNode(xafItemNode(alHead(xs))) })
						},
					)
				},
			)
		}())) {
		xs := alAt(nd, 1)
		tyIt := alHead(alTail(xs))
		chg, ty2 := xafXformTypeNode(xafItemNode(tyIt), bound, flags)
		if alTruthy(chg) {
			return true, xafItemWithNode(it, xafMkListNode([]any{alHead(xs), xafItemWithNode(tyIt, ty2)}, alAt(nd, 2)))
		} else {
			return nil, it
		}
	} else {
		return nil, it
	}
}

// Transform type annotations across a list of parameter or `bind` binder items.
// local
func xafXformTypedBindersLoop(items any, bound any, flags any, acc any, anyChg any) (any, any) {
	if (items == nil) {
		return anyChg, reverse(acc)
	} else {
		chg, it2 := xafXformTypedBinderItem(alHead(items), bound, flags)
		return xafXformTypedBindersLoop(
			alTail(items),
			bound,
			flags,
			alCons(it2, acc),
			alOr(anyChg, func() any { return chg }),
		)
	}
}

// Transform type annotations inside a parenthesized parameter or `bind` binder list node.
// local
func xafXformTypedBindersNode(nd any, bound any, flags any) (any, any) {
	if (!(alEq(alAt(nd, 0), alSym("list")))) {
		return nil, nd
	} else {
		chg, xs2 := xafXformTypedBindersLoop(alAt(nd, 1), bound, flags, nil, nil)
		return xafRetListIf(chg, xs2, alAt(nd, 2), nd)
	}
}

// Detect whether a return-type CST node contains a singleton union or refinement under the active scope `tmap`.
// local
func xafTypeHasWrapP(nd any, tmap any) any {
	if (!(alEq(alAt(nd, 0), alSym("list")))) {
		return nil
	} else {
		items := alAt(nd, 1)
		if (items == nil) {
			return nil
		} else {
			hn := xafSymLow(xafItemNode(alHead(items)))
			if (alEqual(hn, "or") &&
				pairp(alTail(items)) &&
				alTruthy(xafItemsHaveSingletonTypeP(alTail(items)))) {
				return true
			} else if alTruthy(xafIsRefinementTypeP(nd, tmap)) {
				return true
			} else if alTruthy(xafT15RecordHeadP(hn)) {
				return true
			} else if ((!(hn == nil)) && alTruthy(xafT21VecnHeadP(hn))) {
				return alAnd(
					xafT21PolyVecHeadP(hn),
					func() any {
						return alAnd(
							pairp(alTail(items)),
							func() any {
								return xafTypeHasWrapP(xafItemNode(alHead(alTail(items))), tmap)
							},
						)
					},
				)
			} else {
				return xafAnyP(
					alTail(items),
					func(it any) any {
						return xafTypeHasWrapP(xafItemNode(it), tmap)
					},
				)
			}
		}
	}
}

// Tag the `->` atom of a rebuilt `def`/`lambda` return header when its return type follows the 88-col budget.
// local
func xafTagT12RetHdr(hdr any, tmap any) any {
	if (pairp(hdr) &&
		pairp(alTail(hdr)) &&
		alEqual(xafSymLow(xafItemNode(alHead(hdr))), "->") &&
		alTruthy(xafTypeHasWrapP(xafItemNode(alHead(alTail(hdr))), tmap))) {
		aIt := alHead(hdr)
		aNd := xafItemNode(aIt)
		tagged := []any{
			alSym("atom"),
			alAt(aNd, 1),
			alAt(aNd, 2),
			alAt(aNd, 3),
			alAt(aNd, 4),
			alAt(aNd, 5),
			alAt(aNd, 6),
			alSym("t12-ret"),
		}
		return alCons(xafItemWithNode(aIt, tagged), alTail(hdr))
	} else {
		return hdr
	}
}

// Test whether a declaration head (`struct`/`defstruct`/`data`) is shadowed by a local binder or top-level def.
// local
func xafDeclShadowedP(hn string, bound map[any]any) bool {
	return ((!(alGet(bound, hn) == nil)) ||
		alTruthy(func() any {
			ls := alGet(bound, "__xaf_ldef_set__")
			return ((!(ls == nil)) && alHas(ls, hn))
		}()))
}

// Transform the return type inside an optional `(-> RetType [!caps])` header list.
// local
func xafXformRetHdr(hdr any, bound any, flags any) (any, any) {
	if (pairp(hdr) && pairp(alTail(hdr)) && alEqual(xafSymLow(xafItemNode(alHead(hdr))), "->")) {
		rIt := alHead(alTail(hdr))
		chg, r2 := xafXformTypeNode(xafItemNode(rIt), bound, flags)
		if alTruthy(chg) {
			return true, alCons(alHead(hdr), alCons(xafItemWithNode(rIt, r2), alTail(alTail(hdr))))
		} else {
			return nil, hdr
		}
	} else {
		return nil, hdr
	}
}

// Transform field type annotations inside a `struct` or `data` variant field list.
// local
func xafXformStructFields(fields any, bound any, flags any, acc any, anyChg any) (any, any) {
	if (fields == nil) {
		return anyChg, reverse(acc)
	} else {
		chg, it2 := xafXformTypedBinderItem(alHead(fields), bound, flags)
		return xafXformStructFields(
			alTail(fields),
			bound,
			flags,
			alCons(it2, acc),
			alOr(anyChg, func() any { return chg }),
		)
	}
}

// Transform field type annotations inside a `struct`/`defstruct` declaration without touching field names.
// local
func xafXformStructForm(nd any, items any, bound any, flags any) (any, any) {
	if ((alTail(items) == nil) || (alTail(alTail(items)) == nil)) {
		return nil, nd
	} else {
		hdrNd := xafItemNode(alHead(alTail(items)))
		fields := alTail(alTail(items))
		b1 := func() any {
			if (alEq(alAt(hdrNd, 0), alSym("list")) && pairp(alAt(hdrNd, 1)) && pairp(alTail(alAt(hdrNd, 1)))) {
				return alPut(bound, "__xaf_fn_tparams__", xafBindTparamsMap(
					alTail(alAt(hdrNd, 1)),
					alMapGetOr(bound, "__xaf_fn_tparams__", map[any]any{}),
				))
			} else {
				return bound
			}
		}()
		if ((alTail(fields) == nil) &&
			alTruthy(func() any {
				f0 := xafItemNode(alHead(fields))
				return (alEq(alAt(f0, 0), alSym("list")) &&
					pairp(alAt(f0, 1)) &&
					alEq(alAt(xafItemNode(alHead(alAt(f0, 1))), 0), alSym("list")))
			}())) {
			f0It := alHead(fields)
			f0Nd := xafItemNode(alHead(fields))
			chg, fs2 := xafXformStructFields(alAt(f0Nd, 1), b1, flags, nil, nil)
			return xafRetListIf(
				chg,
				[]any{
					alHead(items),
					alHead(alTail(items)),
					xafItemWithNode(f0It, xafMkListNode(fs2, alAt(f0Nd, 2))),
				},
				alAt(nd, 2),
				nd,
			)
		} else {
			chg, fs2 := xafXformStructFields(fields, b1, flags, nil, nil)
			return xafRetListIf(chg, alCons(alHead(items), alCons(alHead(alTail(items)), fs2)), alAt(nd, 2), nd)
		}
	}
}

// Transform payload field types across all variants of a `data` declaration.
// local
func xafXformDataVariants(vars any, bound any, flags any, acc any, anyChg any) (any, any) {
	if (vars == nil) {
		return anyChg, reverse(acc)
	} else {
		it := alHead(vars)
		vnd := xafItemNode(it)
		if (alEq(alAt(vnd, 0), alSym("list")) && pairp(alAt(vnd, 1)) && pairp(alTail(alAt(vnd, 1)))) {
			xs := alAt(vnd, 1)
			chg, fs2 := xafXformStructFields(alTail(xs), bound, flags, nil, nil)
			it2 := func() any { if alTruthy(chg) { return xafItemWithNode(it, xafMkListNode(alCons(alHead(xs), fs2), alAt(vnd, 2))) }; return it }()
			return xafXformDataVariants(
				alTail(vars),
				bound,
				flags,
				alCons(it2, acc),
				alOr(anyChg, func() any { return chg }),
			)
		} else {
			return xafXformDataVariants(alTail(vars), bound, flags, alCons(it, acc), anyChg)
		}
	}
}

// Transform variant field type annotations inside a `data` ADT declaration.
// local
func xafXformDataForm(nd any, items any, bound any, flags any) (any, any) {
	if ((alTail(items) == nil) || (alTail(alTail(items)) == nil)) {
		return nil, nd
	} else {
		hdrNd := xafItemNode(alHead(alTail(items)))
		b1 := func() any {
			if (alEq(alAt(hdrNd, 0), alSym("list")) && pairp(alAt(hdrNd, 1)) && pairp(alTail(alAt(hdrNd, 1)))) {
				return alPut(bound, "__xaf_fn_tparams__", xafBindTparamsMap(
					alTail(alAt(hdrNd, 1)),
					alMapGetOr(bound, "__xaf_fn_tparams__", map[any]any{}),
				))
			} else {
				return bound
			}
		}()
		chg, vs2 := xafXformDataVariants(alTail(alTail(items)), b1, flags, nil, nil)
		return xafRetListIf(chg, alCons(alHead(items), alCons(alHead(alTail(items)), vs2)), alAt(nd, 2), nd)
	}
}

// Transform top-level or direct `(module ...)` declaration items, formatting `(type ...)` RHS refinements and unions.
func xafXformDeclItems(items any, bound any, flags any, acc any, anyChg any) (any, any) {
	if (items == nil) {
		return anyChg, reverse(acc)
	} else {
		it := alHead(items)
		nd := xafItemNode(it)
		if alTruthy(xafNodeDepthGtP(nd, 2048)) {
			return xafXformDeclItems(alTail(items), bound, flags, alCons(it, acc), anyChg)
		} else if alEqual(xafListHeadLow(nd), "type") {
			chg, nd2 := xafXformTypeDeclNode(nd, bound, flags)
			it2 := func() any { if alTruthy(chg) { return xafItemWithNode(it, nd2) }; return it }()
			return xafXformDeclItems(
				alTail(items),
				bound,
				flags,
				alCons(it2, acc),
				alOr(anyChg, func() any { return chg }),
			)
		} else {
			chg, nd2 := xafXformNode(nd, bound, flags)
			it2 := func() any { if alTruthy(chg) { return xafItemWithNode(it, nd2) }; return it }()
			return xafXformDeclItems(
				alTail(items),
				bound,
				flags,
				alCons(it2, acc),
				alOr(anyChg, func() any { return chg }),
			)
		}
	}
}

// Transform top-level or module items in source order, updating the fold context at each `import`.
func xafXformScopeItems(items any, bound any, flags any, mmods any, mexports any, aconf any, acc any, anyChg any) (any, any) {
	if (items == nil) {
		return anyChg, reverse(acc)
	} else {
		it := alHead(items)
		nd := xafItemNode(it)
		name := xafListHeadLow(nd)
		if alEqual(name, "import") {
			fctx2 := xafApplyImportToFctx(nd, alGet(bound, "__xaf_fold_ctx__"), mmods, mexports, aconf)
			b2 := alPut(bound, "__xaf_fold_ctx__", fctx2)
			return xafXformScopeItems(alTail(items), b2, flags, mmods, mexports, aconf, alCons(it, acc), anyChg)
		} else if alTruthy(xafNodeDepthGtP(nd, 2048)) {
			return xafXformScopeItems(alTail(items), bound, flags, mmods, mexports, aconf, alCons(it, acc), anyChg)
		} else if alEqual(name, "type") {
			if alTruthy(alAt(flags, 5)) {
				return xafXformScopeItems(alTail(items), bound, flags, mmods, mexports, aconf, alCons(it, acc), anyChg)
			} else {
				chg, nd2 := xafXformTypeDeclNode(nd, bound, flags)
				it2 := func() any { if alTruthy(chg) { return xafItemWithNode(it, nd2) }; return it }()
				return xafXformScopeItems(
					alTail(items),
					bound,
					flags,
					mmods,
					mexports,
					aconf,
					alCons(it2, acc),
					alOr(anyChg, func() any { return chg }),
				)
			}
		} else if (alTruthy(alAt(flags, 5)) && (!alTruthy(xafDefunHeadP(name)))) {
			return xafXformScopeItems(alTail(items), bound, flags, mmods, mexports, aconf, alCons(it, acc), anyChg)
		} else {
			chg, nd2 := xafXformNode(nd, bound, flags)
			it2 := func() any { if alTruthy(chg) { return xafItemWithNode(it, nd2) }; return it }()
			return xafXformScopeItems(
				alTail(items),
				bound,
				flags,
				mmods,
				mexports,
				aconf,
				alCons(it2, acc),
				alOr(anyChg, func() any { return chg }),
			)
		}
	}
}

// Transform typed LHS annotations and RHS expressions of `let`/`let*`/`par-let` bindings under lexical scope.
func xafXformLetBnds(bitems any, evalBound any, curBound any, seqP any, flags any, acc any, anyChg any) (any, any, any) {
	if (bitems == nil) {
		return anyChg, reverse(acc), curBound
	} else {
		bi := alHead(bitems)
		bnd := xafItemNode(bi)
		if (alEq(alAt(bnd, 0), alSym("list")) &&
			alTruthy(func() any {
				bs := alAt(bnd, 1)
				return (pairp(bs) && pairp(alTail(bs)) && (alTail(alTail(bs)) == nil))
			}())) {
			bs := alAt(bnd, 1)
			lhsIt := alHead(bs)
			rhsIt := alHead(alTail(bs))
			lhsNd := xafItemNode(lhsIt)
			rhsNd := xafItemNode(rhsIt)
			nm := func() any {
				if alTruthy(xafIsSymNode(lhsNd)) {
					return alAt(lhsNd, 2)
				} else if (alEq(alAt(lhsNd, 0), alSym("list")) &&
					pairp(alAt(lhsNd, 1)) &&
					alTruthy(xafIsSymNode(xafItemNode(alHead(alAt(lhsNd, 1)))))) {
					return alAt(xafItemNode(alHead(alAt(lhsNd, 1))), 2)
				} else {
					return nil
				}
			}()
			tag := func() any { if (alEq(alAt(lhsNd, 0), alSym("list")) && alTruthy(xafLhsIsUniqP(lhsNd, curBound))) { return alSym("uniq") }; return true }()
			eb := func() any { if alTruthy(seqP) { return curBound }; return evalBound }()
			nb := func() any { if (nm == nil) { return curBound }; return alPut(curBound, nm, tag) }()
			lchg, lhsIt2 := xafXformTypedBinderItem(lhsIt, eb, flags)
			rchg, rhs2 := func() any { if alEq(alAt(rhsNd, 0), alSym("list")) { return xafXformNode(rhsNd, eb, flags) }; return alValues(nil, rhsNd) }()
			chg := alOr(lchg, func() any { return rchg })
			bi2 := func() any {
				if alTruthy(chg) {
					return xafItemWithNode(
						bi,
						xafMkListNode(
							[]any{
								lhsIt2,
								func() any { if alTruthy(rchg) { return xafItemWithNode(rhsIt, rhs2) }; return rhsIt }(),
							},
							alAt(bnd, 2),
						),
					)
				} else {
					return bi
				}
			}()
			return xafXformLetBnds(
				alTail(bitems),
				evalBound,
				nb,
				seqP,
				flags,
				alCons(bi2, acc),
				alOr(anyChg, func() any { return chg }),
			)
		} else {
			return xafXformLetBnds(alTail(bitems), evalBound, curBound, seqP, flags, alCons(bi, acc), anyChg)
		}
	}
}

// Transform clause expressions, skipping the literal key in `case` but visiting the test in `cond`.
// local
func xafXformClauses(keepKey bool, cls [][]any, bound map[any]any, flags []any, acc [][]any, anyChg bool) (any, any) {
	if (cls == nil) {
		return anyChg, reverse(acc)
	} else {
		ci := alHead(cls)
		cnd := xafItemNode(ci)
		if (alEq(alAt(cnd, 0), alSym("list")) && ((!alTruthy(keepKey)) || pairp(alAt(cnd, 1)))) {
			items := alAt(cnd, 1)
			chg, body := xafXformItems(
	func() any { if alTruthy(keepKey) { return alTail(items) }; return items }(),
	bound,
	flags,
)
			ci2 := func() any {
				if alTruthy(chg) {
					return xafItemWithNode(
						ci,
						xafMkListNode(
							func() any { if alTruthy(keepKey) { return alCons(alHead(items), body) }; return body }(),
							alAt(cnd, 2),
						),
					)
				} else {
					return ci
				}
			}()
			return xafXformClauses(
				keepKey,
				alTail(cls),
				bound,
				flags,
				alCons(ci2, acc),
				alOr(anyChg, func() any { return chg }),
			)
		} else {
			return xafXformClauses(keepKey, alTail(cls), bound, flags, alCons(ci, acc), anyChg)
		}
	}
}

// Mark rewrite targets found in a pattern as shadowed in its clause.
// local
func xafBindPatSpecialsLoop(patNd any, bound map[any]any, names XafStrlist) map[any]any {
	if (names == nil) {
		return bound
	} else {
		name := alHead(names)
		return xafBindPatSpecialsLoop(
			patNd,
			func() any { if alTruthy(xafMentionsSym(patNd, name)) { return alPut(bound, name, true) }; return bound }(),
			alTail(names),
		)
	}
}

// Keep formatter-introduced special forms from capturing pattern variables (including record puns).
func xafBindPatSpecials(patNd any, bound any) any {
	return xafT18BindPatPunSpecials(
		patNd,
		xafBindPatSpecialsLoop(patNd, bound, []any{"t", "cond", "and", "or", "->>", "let*"}),
	)
}

// Transform `match`/`recv-match` clause patterns (record/type/defaults), guards, and bodies with pattern variables bound.
func xafXformMatchCls(cls any, bound any, flags any, acc any, anyChg any) (any, any) {
	if (cls == nil) {
		return anyChg, reverse(acc)
	} else {
		ci := alHead(cls)
		cnd := xafItemNode(ci)
		if (alEq(alAt(cnd, 0), alSym("list")) && pairp(alAt(cnd, 1)) && pairp(alTail(alAt(cnd, 1)))) {
			patIt := alHead(alAt(cnd, 1))
			patNd := xafItemNode(patIt)
			b1 := xafBindPatSpecials(patNd, bound)
			b2 := func() any { if alTruthy(alAt(flags, 4)) { return xafBindPatVars(patNd, b1) }; return b1 }()
			rest := alTail(alAt(cnd, 1))
			pchg, patNd2 := xafT18XformPat(patNd, bound, flags)
			patIt2 := func() any { if alTruthy(pchg) { return xafItemWithNode(patIt, patNd2) }; return patIt }()
			if (alEqual(xafSymLow(xafItemNode(alHead(rest))), ":when") &&
				pairp(alTail(rest)) &&
				pairp(alTail(alTail(rest)))) {
				chg1, g2 := xafXformNode(xafItemNode(alHead(alTail(rest))), b2, flags)
				chg2, bd2 := xafXformItems(alTail(alTail(rest)), b2, flags)
				chg := alOr(pchg, func() any { return alOr(chg1, func() any { return chg2 }) })
				ci2 := func() any {
					if alTruthy(chg) {
						return xafItemWithNode(
							ci,
							xafMkListNode(
								alCons(patIt2, alCons(alHead(rest), alCons(xafItemWithNode(alHead(alTail(rest)), g2), bd2))),
								alAt(cnd, 2),
							),
						)
					} else {
						return ci
					}
				}()
				return xafXformMatchCls(
					alTail(cls),
					bound,
					flags,
					alCons(ci2, acc),
					alOr(anyChg, func() any { return chg }),
				)
			} else {
				chg0, bd2 := xafXformItems(rest, b2, flags)
				chg := alOr(pchg, func() any { return chg0 })
				ci2 := func() any { if alTruthy(chg) { return xafItemWithNode(ci, xafMkListNode(alCons(patIt2, bd2), alAt(cnd, 2))) }; return ci }()
				return xafXformMatchCls(
					alTail(cls),
					bound,
					flags,
					alCons(ci2, acc),
					alOr(anyChg, func() any { return chg }),
				)
			}
		} else {
			return xafXformMatchCls(alTail(cls), bound, flags, alCons(ci, acc), anyChg)
		}
	}
}

// Orchestrate Tier 1 let-folding, iterative `let`/`let*` flattening, `->>` threading, and Tier 2 folding on let forms.
func xafXformLetForm(nd any, hn any, bound any, flags any) (any, any) {
	items := alAt(nd, 1)
	bndsIt := alHead(alTail(items))
	bndsNd := xafItemNode(bndsIt)
	body := alTail(alTail(items))
	isStar := alEqual(hn, "let*")
	if (!(alEq(alAt(bndsNd, 0), alSym("list")))) {
		return nil, nd
	} else {
		lt1Chg, lt1Nd := func() any { if (alTruthy(alAt(flags, 4)) && (!(alTruthy(alAt(flags, 5)))) && alEqual(hn, "let")) { return xafTryFoldLetT1(nd, bound, flags) }; return alValues(nil, nd) }()
		if alTruthy(lt1Chg) {
			return true, lt1Nd
		} else {
			flatChg, fnd := func() any {
	if (alTruthy(alAt(flags, 0)) &&
		(!(alHas(bound, "let*"))) &&
		(alEqual(hn, "let") || alEqual(hn, "let*"))) {
		return xafFlattenLetLoop(nd, nil, nil, nil, bound)
	} else {
		return alValues(nil, nd)
	}
}()
			fitems := alAt(fnd, 1)
			fhn := xafSymLow(xafItemNode(alHead(fitems)))
			fbndsIt := alHead(alTail(fitems))
			fbndsNd := xafItemNode(fbndsIt)
			fbody := alTail(alTail(fitems))
			fstar := alEqual(fhn, "let*")
			bchg, b2, nb := xafXformLetBnds(alAt(fbndsNd, 1), bound, bound, fstar, flags, nil, nil)
			bdchg, bd2 := xafXformItems(fbody, nb, flags)
			any1 := alOr(flatChg, func() any { return alOr(bchg, func() any { return bdchg }) })
			cur := func() any {
				if alTruthy(any1) {
					return xafMkListNode(
						alCons(alHead(fitems), alCons(xafItemWithNode(
							fbndsIt,
							func() any { if alTruthy(bchg) { return xafMkListNode(b2, alAt(fbndsNd, 2)) }; return fbndsNd }(),
						), bd2)),
						alAt(fnd, 2),
					)
				} else {
					return nd
				}
			}()
			flat2, fnd2 := func() any {
	if (alTruthy(bdchg) &&
		alTruthy(alAt(flags, 0)) &&
		(!(alHas(bound, "let*"))) &&
		(alEqual(fhn, "let") || alEqual(fhn, "let*"))) {
		return xafFlattenLetLoop(cur, nil, nil, nil, bound)
	} else {
		return alValues(nil, cur)
	}
}()
			any2 := alOr(any1, func() any { return flat2 })
			c2items := alAt(fnd2, 1)
			c2hn := xafSymLow(xafItemNode(alHead(c2items)))
			c2bnds := xafItemNode(alHead(alTail(c2items)))
			c2body := alTail(alTail(c2items))
			resChg, resNd := func() any {
	if (alTruthy(alAt(flags, 1)) &&
		alEqual(c2hn, "let*") &&
		pairp(c2body) &&
		(alTail(c2body) == nil) &&
		alEq(alAt(c2bnds, 0), alSym("list"))) {
		tchg, tnd := xafTryThreadLetstar(
	alHead(c2items),
	alHead(alTail(c2items)),
	alHead(c2body),
	alAt(fnd2, 2),
	bound,
)
		if alTruthy(tchg) {
			return alValues(true, tnd)
		} else {
			return alValues(any2, fnd2)
		}
	} else {
		return alValues(any2, fnd2)
	}
}()
			if (alTruthy(alAt(flags, 4)) && (!(alTruthy(alAt(flags, 5))))) {
				m2chg, m2nd := xafTryFoldT2(resNd, bound, nil)
				if alTruthy(m2chg) {
					return true, m2nd
				} else {
					return resChg, resNd
				}
			} else {
				return resChg, resNd
			}
		}
	}
}

// Orchestrate then-guard `and` folding, else-if `cond` flattening, and Tier 1/Tier 2 folding on `if` forms.
func xafXformIfForm(nd any, bound any, flags any) (any, any) {
	items := alAt(nd, 1)
	achg, a2 := xafXformItems(alTail(items), bound, flags)
	cur := func() any { if alTruthy(achg) { return xafMkListNode(alCons(alHead(items), a2), alAt(nd, 2)) }; return nd }()
	gchg, gnd := func() any { if alTruthy(alAt(flags, 3)) { return xafTryThenGuard(cur, bound) }; return alValues(nil, cur) }()
	cur2 := func() any { if alTruthy(gchg) { return gnd }; return cur }()
	cchg, cnd := func() any { if alTruthy(alAt(flags, 2)) { return xafTryElseifToCond(cur2, bound) }; return alValues(nil, cur2) }()
	cur3 := func() any { if alTruthy(cchg) { return cnd }; return cur2 }()
	any1 := alOr(achg, func() any { return alOr(gchg, func() any { return cchg }) })
	if ((!(alTruthy(alAt(flags, 4)))) || alTruthy(alAt(flags, 5))) {
		return any1, cur3
	} else {
		t1chg, t1nd := func() any { if alEqual(xafListHeadLow(cur3), "if") { return xafTryFoldIfT1(cur3, bound) }; return alValues(nil, cur3) }()
		if alTruthy(t1chg) {
			return true, t1nd
		} else {
			t2chg, t2nd := xafTryFoldT2(cur3, bound, nil)
			if alTruthy(t2chg) {
				return true, t2nd
			} else {
				return any1, cur3
			}
		}
	}
}

// Partition optional `-> RetType` and `!cap` annotations from a function definition's body items.
func xafSkipDefunHeader(rest any) (any, any) {
	h1 := func() any {
		if (pairp(rest) &&
			alEqual(xafSymLow(xafItemNode(alHead(rest))), "->") &&
			pairp(alTail(rest)) &&
			pairp(alTail(alTail(rest)))) {
			return []any{alHead(rest), alHead(alTail(rest))}
		} else {
			return nil
		}
	}()
	r1 := func() any { if (h1 == nil) { return rest }; return alTail(alTail(rest)) }()
	c0 := func() any { if (pairp(r1) && pairp(alTail(r1))) { return xafItemNode(alHead(r1)) }; return nil }()
	isCap := alAnd(
		(!(c0 == nil)),
		func() any {
			return alOr(
				alAnd(
					xafIsSymNode(c0),
					func() any {
						return ((alLen(alAt(c0, 2)) > 0) && (alAt(alAt(c0, 2), 0) == 33))
					},
				),
				func() any {
					return alAnd(
						alEq(alAt(c0, 0), alSym("list")),
						func() any {
							return alAnd(
								pairp(alAt(c0, 1)),
								func() any {
									return func() any {
										s := xafSymLow(xafItemNode(alHead(alAt(c0, 1))))
										return ((!(s == nil)) && (alLen(s) > 0) && (alAt(s, 0) == 33))
									}()
								},
							)
						},
					)
				},
			)
		},
	)
	if alTruthy(isCap) {
		return xafAppend(h1, []any{alHead(r1)}), alTail(r1)
	} else {
		return h1, r1
	}
}

// Partition an optional `-> RetType` return-type annotation from a `lambda` body list.
func xafSkipLambdaHeader(rest any) (any, any) {
	if (pairp(rest) &&
		alEqual(xafSymLow(xafItemNode(alHead(rest))), "->") &&
		pairp(alTail(rest)) &&
		pairp(alTail(alTail(rest)))) {
		return []any{alHead(rest), alHead(alTail(rest))}, alTail(alTail(rest))
	} else {
		return nil, rest
	}
}

// Separate leading `requires`/`ensures`/`decreases`/`invariant` contracts so formatting does not rewrite them.
func xafSkipDefunContracts(rest any, acc any) (any, any) {
	if (pairp(rest) && pairp(alTail(rest))) {
		hn := xafListHeadLow(xafItemNode(alHead(rest)))
		if (alEqual(hn, "requires") ||
			alEqual(hn, "ensures") ||
			alEqual(hn, "decreases") ||
			alEqual(hn, "invariant")) {
			return xafSkipDefunContracts(alTail(rest), alCons(alHead(rest), acc))
		} else {
			return reverse(acc), rest
		}
	} else {
		return reverse(acc), rest
	}
}

// Transform parameter and return type annotations inside a bodyless trait method declaration.
// local
func xafXformTraitMethodDecl(nd any, bound any, flags any) (any, any) {
	xs := alAt(nd, 1)
	if ((alTail(xs) == nil) || (!(alEq(alAt(xafItemNode(alHead(alTail(xs))), 0), alSym("list"))))) {
		return nil, nd
	} else {
		pchg, ps2 := xafXformTypedBindersNode(xafItemNode(alHead(alTail(xs))), bound, flags)
		hchg, rest2 := xafXformRetHdr(alTail(alTail(xs)), bound, flags)
		return xafRetListIf(
			alOr(pchg, func() any { return hchg }),
			alCons(alHead(xs), alCons(func() any { if alTruthy(pchg) { return xafItemWithNode(alHead(alTail(xs)), ps2) }; return alHead(alTail(xs)) }(), rest2)),
			alAt(nd, 2),
			nd,
		)
	}
}

// Transform member definitions (`def`, `def-`, `defun`, `defun-local`) and bodyless `trait` method type
// signatures while leaving `impl` non-def forms untouched.
// local
func xafXformTraitMembers(items any, isTrait any, bound any, flags any, acc any, anyChg any) (any, any) {
	if (items == nil) {
		return anyChg, reverse(acc)
	} else {
		it := alHead(items)
		nd := xafItemNode(it)
		xs := func() any { if (alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1))) { return alAt(nd, 1) }; return nil }()
		defp := alAnd(
			(!(xs == nil)),
			func() any {
				return alAnd(
					xafDefunHeadP(xafSymLow(xafItemNode(alHead(xs)))),
					func() any {
						return alAnd((xafListLen(xs) >= 4), func() any { return xafParamSpecNodeP(xafItemNode(nth(2, xs))) })
					},
				)
			},
		)
		if alTruthy(xafT15AssocEntryP(nd)) {
			return xafXformTraitMembers(alTail(items), isTrait, bound, flags, alCons(it, acc), anyChg)
		} else if alTruthy(defp) {
			chg, nd2 := xafXformNode(nd, bound, flags)
			it2 := func() any { if alTruthy(chg) { return xafItemWithNode(it, nd2) }; return it }()
			return xafXformTraitMembers(
				alTail(items),
				isTrait,
				bound,
				flags,
				alCons(it2, acc),
				alOr(anyChg, func() any { return chg }),
			)
		} else if (alTruthy(isTrait) && (!(xs == nil))) {
			chg, nd2 := xafXformTraitMethodDecl(nd, bound, flags)
			it2 := func() any { if alTruthy(chg) { return xafItemWithNode(it, nd2) }; return it }()
			return xafXformTraitMembers(
				alTail(items),
				isTrait,
				bound,
				flags,
				alCons(it2, acc),
				alOr(anyChg, func() any { return chg }),
			)
		} else {
			return xafXformTraitMembers(alTail(items), isTrait, bound, flags, alCons(it, acc), anyChg)
		}
	}
}

// Declaration-level handler for `(trait (C a) [:super ...] ...)` and `(impl [<constraints>] (C T) ...)`:
// never rewrite or fold the form itself, its header, or a bodyless method declaration; only descend into member bodies.
// local
func xafXformTraitImplForm(nd any, hn any, items any, bound any, flags any) any {
	hdr, members := xafSplitTraitImplHdr(hn, alTail(items))
	h0 := xafItemNode(alHead(hdr))
	b0 := func() any {
		if (alEqual(hn, "trait") &&
			alEq(alAt(h0, 0), alSym("list")) &&
			pairp(alAt(h0, 1)) &&
			pairp(alTail(alAt(h0, 1)))) {
			return alPut(bound, "__xaf_fn_tparams__", xafBindTparamsMap(alTail(alAt(h0, 1)), alMapGetOr(bound, "__xaf_fn_tparams__", map[any]any{})))
		} else if (alEqual(hn, "impl") &&
			pairp(alTail(hdr)) &&
			alEq(alAt(h0, 0), alSym("list")) &&
			pairp(alAt(h0, 1))) {
			return alPut(bound, "__xaf_fn_tparams__", xafBindTparamsMap(alAt(h0, 1), alMapGetOr(bound, "__xaf_fn_tparams__", map[any]any{})))
		} else {
			return bound
		}
	}()
	chg, ms := xafXformTraitMembers(
	members,
	alEqual(hn, "trait"),
	b0,
	func() any { if alTruthy(xafT15NoFoldTraitImplP(hn, hdr, members)) { return xafT15FlagsNoFold(flags) }; return flags }(),
	nil,
	nil,
)
	return xafRetListIf(
		alOr(chg, func() any { return xafT18bTraitHdrChangeP(hdr, bound) }),
		alCons(alHead(items), xafAppend(hdr, ms)),
		alAt(nd, 2),
		nd,
	)
}

// Top-level CST node transformer; folds discovered templates in preorder before descending.
func xafXformNode(nd any, bound any, flags any) (any, any) {
	if (alTruthy(alAt(flags, 5)) && alEq(alAt(nd, 0), alSym("list")) && pairp(alAt(nd, 1))) {
		head := xafItemNode(alHead(alAt(nd, 1)))
		name := xafSymLow(head)
		if ((name == nil) || alTruthy(xafDiscSkipFormP(name, bound)) || alTruthy(xafT2BadTmplHeadP(head))) {
			return xafXformNodeInner(nd, bound, flags)
		} else {
			folded, result := xafTryFoldT2(nd, bound, true)
			if alTruthy(folded) {
				return true, result
			} else {
				return xafXformNodeInner(nd, bound, flags)
			}
		}
	} else {
		return xafXformNodeInner(nd, bound, flags)
	}
}

// Check whether a head symbol belongs to the skip-untouched special/declaration forms (fast first-byte dispatch).
// local
func xafSkipHeadP(hn string, c0 int64) bool {
	__xar_case_k := c0
	switch __xar_case_k {
	case 113:
		return (alEqual(hn, "quote") || alEqual(hn, "quasiquote"))
	case 117:
		return (alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing"))
	case 100:
		return alEqual(hn, "defmacro")
	case 95:
		return alEqual(hn, "__xa_vec_lit")
	case 101:
		return (alEqual(hn, "export") || alEqual(hn, "extern-c") || alEqual(hn, "export-c"))
	case 105:
		return alEqual(hn, "import")
	case 108:
		return alEqual(hn, "law")
	case 98:
		return alEqual(hn, "bidi-law")
	case 118:
		return alEqual(hn, "verify-theorem")
	default:
		return nil
	}
}

// Transform a normal function-call list node, skipping head inspection and `xaf-finish-list-node` in standard mode.
// local
func xafXformCallDefault(nd any, items any, bound any, flags any) (any, any) {
	if ((!(alTruthy(alAt(flags, 4)))) && (!(alEq(alAt(xafItemNode(alHead(items)), 0), alSym("list"))))) {
		chg, xs2 := xafXformItems(alTail(items), bound, flags)
		if alTruthy(chg) {
			return true, xafMkListNode(alCons(alHead(items), xs2), alAt(nd, 2))
		} else {
			return nil, nd
		}
	} else {
		chg, xs2 := xafXformItems(items, bound, flags)
		return xafFinishListNode(chg, xs2, alAt(nd, 2), nd, bound, flags)
	}
}

// Recognize a `def` or `lambda` parameter-list node: a parenthesized list, `nil`, or a bare rest symbol.
// local
func xafParamSpecNodeP(nd any) any {
	return alOr(alEq(alAt(nd, 0), alSym("list")), func() any { return xafIsSymNode(nd) })
}

// Extend `bmap` with all parameter names from a list, empty `nil`, or bare rest-symbol parameter spec.
// local
func xafBindParamSpec(nd any, bmap any) any {
	if alEq(alAt(nd, 0), alSym("list")) {
		return xafBindParamsMap(alAt(nd, 1), bmap)
	} else if alTruthy(xafIsSymNode(nd)) {
		s := alAt(nd, 2)
		if alEqual(s, "nil") {
			return bmap
		} else {
			return alPut(bmap, s, true)
		}
	} else {
		return bmap
	}
}

// Transform a `def`/`def-`/`defun`/`defun-local` parameter types, return type, and body after binding tparams/params.
// local
func xafXformDefunForm(nd any, items any, bound any, flags any) any {
	hdrNd := xafItemNode(alHead(alTail(items)))
	pIt := nth(2, items)
	pNd := xafItemNode(pIt)
	b1 := func() any {
		if (alEq(alAt(hdrNd, 0), alSym("list")) && pairp(alAt(hdrNd, 1)) && pairp(alTail(alAt(hdrNd, 1)))) {
			return alPut(bound, "__xaf_fn_tparams__", xafBindTparamsMap(
				alTail(alAt(hdrNd, 1)),
				alMapGetOr(bound, "__xaf_fn_tparams__", map[any]any{}),
			))
		} else {
			return bound
		}
	}()
	b2 := xafBindParamSpec(pNd, b1)
	wchg, hdrNd2 := xafT15XformWhereHdr(hdrNd, bound)
	pchg, pNd2 := xafXformTypedBindersNode(pNd, b1, flags)
	hdr, rest1 := xafSkipDefunHeader(alTail(alTail(alTail(items))))
	hchg, hdr2 := xafXformRetHdr(hdr, b1, flags)
	ctrs, body := xafSkipDefunContracts(rest1, nil)
	bchg, body2 := xafXformItems(body, b2, flags)
	return xafRetListIf(
		alOr(
			wchg,
			func() any {
				return alOr(pchg, func() any { return alOr(hchg, func() any { return bchg }) })
			},
		),
		alCons(alHead(items), alCons(func() any { if alTruthy(wchg) { return xafItemWithNode(alHead(alTail(items)), hdrNd2) }; return alHead(alTail(items)) }(), alCons(func() any { if alTruthy(pchg) { return xafItemWithNode(pIt, pNd2) }; return pIt }(), xafAppend(xafTagT12RetHdr(hdr2, alGet(b1, "__xaf_types__")), xafAppend(ctrs, body2))))),
		alAt(nd, 2),
		nd,
	)
}

// Transform a `(module name ...)` body with module-scoped macros, types, and optional fold context.
// local
func xafXformModuleForm(nd any, items any, bound any, flags any) any {
	modn := xafSymLow(xafItemNode(alHead(alTail(items))))
	mmacs := xafCollectModMacs(alTail(alTail(items)), nil)
	mtypes := alGet(bound, "__xaf_mtypes__")
	mb00 := xafAddMacNames(nil, mmacs, bound)
	mb0 := func() any { if ((!(modn == nil)) && (!(mtypes == nil)) && alHas(mtypes, modn)) { return alPut(mb00, "__xaf_types__", alGet(mtypes, modn)) }; return mb00 }()
	if alTruthy(alAt(flags, 4)) {
		mmods := alGet(bound, "__xaf_mmods__")
		mexports := alGet(bound, "__xaf_mexports__")
		ftd := alGet(bound, "__xaf_file_topdefs__")
		mfctx := xafBuildFoldCtxInit(alTail(alTail(items)), true, ftd)
		maconf := xafCollectAliasConflicts(alTail(alTail(items)), mmods, map[any]any{})
		mb := alPut(mb0, "__xaf_fold_ctx__", mfctx)
		chg, b2 := xafXformScopeItems(alTail(alTail(items)), mb, flags, mmods, mexports, maconf, nil, nil)
		return xafRetListIf(chg, alCons(alHead(items), alCons(alHead(alTail(items)), b2)), alAt(nd, 2), nd)
	} else {
		chg, b2 := xafXformDeclItems(alTail(alTail(items)), mb0, flags, nil, nil)
		return xafRetListIf(chg, alCons(alHead(items), alCons(alHead(alTail(items)), b2)), alAt(nd, 2), nd)
	}
}

// Transform a `(mv-let ...)` or `(bind ...)` form, formatting typed binders and extending bound for the body.
// local
func xafXformMvletForm(nd any, items any, bound any, flags any) any {
	vIt := alHead(alTail(items))
	vNd := xafItemNode(vIt)
	b2 := xafBindParamsMap(alAt(vNd, 1), bound)
	vchg, vNd2 := xafXformTypedBindersNode(vNd, bound, flags)
	chg1, p2 := xafXformNode(xafItemNode(nth(2, items)), bound, flags)
	chg2, bd2 := xafXformItems(alTail(alTail(alTail(items))), b2, flags)
	return xafFinishListNode(
		alOr(vchg, func() any { return alOr(chg1, func() any { return chg2 }) }),
		alCons(alHead(items), alCons(func() any { if alTruthy(vchg) { return xafItemWithNode(vIt, vNd2) }; return vIt }(), alCons(func() any { if alTruthy(chg1) { return xafItemWithNode(nth(2, items), p2) }; return nth(2, items) }(), bd2))),
		alAt(nd, 2),
		nd,
		bound,
		flags,
	)
}

// Dispatch lexical-scope-aware AST transformations across all Alien special forms and function calls.
func xafXformNodeInner(nd any, bound any, flags any) any {
	k := alAt(nd, 0)
	if (!(alEq(k, alSym("list")))) {
		return alValues(nil, nd)
	} else {
		items := alAt(nd, 1)
		if (items == nil) {
			return alValues(nil, nd)
		} else {
			hn := xafSymLow(xafItemNode(alHead(items)))
			if ((hn == nil) || (alLen(hn) == 0)) {
				return xafXformCallDefault(nd, items, bound, flags)
			} else {
				c0 := alAt(hn, 0)
				if (alTruthy(xafSkipHeadP(hn, c0)) ||
					alTruthy(xafIsUserMacP(hn, bound)) ||
					(alTruthy(alAt(flags, 4)) &&
						(alEqual(hn, "requires") ||
							alEqual(hn, "ensures") ||
							alEqual(hn, "decreases") ||
							alEqual(hn, "invariant") ||
							alTruthy(xafIsT1ActiveHeadP(hn, bound))))) {
					return alValues(nil, nd)
				} else {
					__xar_case_k := c0
					switch __xar_case_k {
					case 100:
						if (alTruthy(xafDefunHeadP(hn)) &&
							(xafListLen(items) >= 4) &&
							alTruthy(xafParamSpecNodeP(xafItemNode(nth(2, items))))) {
							return xafXformDefunForm(nd, items, bound, flags)
						} else if alEqual(hn, "defstruct") {
							if alTruthy(xafDeclShadowedP(hn, bound)) {
								return alValues(nil, nd)
							} else {
								return xafXformStructForm(nd, items, bound, flags)
							}
						} else if alEqual(hn, "data") {
							if alTruthy(xafDeclShadowedP(hn, bound)) {
								return alValues(nil, nd)
							} else {
								return xafXformDataForm(nd, items, bound, flags)
							}
						} else {
							return xafXformCallDefault(nd, items, bound, flags)
						}
					case 110:
						if alEqual(hn, "newtype") {
							if alTruthy(xafDeclShadowedP(hn, bound)) {
								return alValues(nil, nd)
							} else {
								return xafT21aXformNewtype(nd, items, bound, flags)
							}
						} else {
							return xafXformCallDefault(nd, items, bound, flags)
						}
					case 115:
						if alEqual(hn, "struct") {
							if alTruthy(xafDeclShadowedP(hn, bound)) {
								return alValues(nil, nd)
							} else {
								return xafXformStructForm(nd, items, bound, flags)
							}
						} else {
							return xafXformCallDefault(nd, items, bound, flags)
						}
					case 109:
						if (alEqual(hn, "module") && (xafListLen(items) >= 3)) {
							return xafXformModuleForm(nd, items, bound, flags)
						} else if (alEqual(hn, "mv-let") &&
							(xafListLen(items) >= 4) &&
							alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
							return xafXformMvletForm(nd, items, bound, flags)
						} else if (alEqual(hn, "match") && (xafListLen(items) >= 2)) {
							chg1, s2 := xafXformNode(xafItemNode(alHead(alTail(items))), bound, flags)
							chg2, c2 := xafXformMatchCls(alTail(alTail(items)), bound, flags, nil, nil)
							return xafFinishListNode(
								alOr(chg1, func() any { return chg2 }),
								alCons(alHead(items), alCons(xafItemWithNode(alHead(alTail(items)), s2), c2)),
								alAt(nd, 2),
								nd,
								bound,
								flags,
							)
						} else {
							return xafXformCallDefault(nd, items, bound, flags)
						}
					case 108:
						if ((alEqual(hn, "let") || alEqual(hn, "let*")) && (xafListLen(items) >= 3)) {
							return xafXformLetForm(nd, hn, bound, flags)
						} else if (alEqual(hn, "lambda") &&
							(xafListLen(items) >= 3) &&
							alTruthy(xafParamSpecNodeP(xafItemNode(alHead(alTail(items)))))) {
							pIt := alHead(alTail(items))
							pNd := xafItemNode(pIt)
							b2 := xafBindParamSpec(pNd, bound)
							pchg, pNd2 := xafXformTypedBindersNode(pNd, bound, flags)
							lhdr, lbody := xafSkipLambdaHeader(alTail(alTail(items)))
							hchg, lhdr2 := xafXformRetHdr(lhdr, bound, flags)
							chg, bd2 := xafXformItems(lbody, b2, flags)
							any_2 := alOr(pchg, func() any { return alOr(hchg, func() any { return chg }) })
							return xafFinishListNode(
								any_2,
								alCons(alHead(items), alCons(func() any { if alTruthy(pchg) { return xafItemWithNode(pIt, pNd2) }; return pIt }(), xafAppend(
									func() any { if alTruthy(any_2) { return xafTagT12RetHdr(lhdr2, alGet(bound, "__xaf_types__")) }; return lhdr2 }(),
									bd2,
								))),
								alAt(nd, 2),
								nd,
								bound,
								flags,
							)
						} else {
							return xafXformCallDefault(nd, items, bound, flags)
						}
					case 112:
						if alEqual(hn, "pack-dyn") {
							return xafT18bXformPack(nd, items, bound, flags)
						} else if (alEqual(hn, "par-let") && (xafListLen(items) >= 3)) {
							return xafXformLetForm(nd, hn, bound, flags)
						} else {
							return xafXformCallDefault(nd, items, bound, flags)
						}
					case 98:
						if (alEqual(hn, "bind") &&
							(xafListLen(items) >= 4) &&
							alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
							return xafXformMvletForm(nd, items, bound, flags)
						} else {
							return xafXformCallDefault(nd, items, bound, flags)
						}
					case 105:
						if alEqual(hn, "if") {
							return xafXformIfForm(nd, bound, flags)
						} else if (alEqual(hn, "if-some") || alEqual(hn, "if-match")) {
							return xafT18XformForm(nd, hn, items, bound, flags)
						} else if (alEqual(hn, "impl") && (alGet(bound, hn) == nil) && (xafListLen(items) >= 2)) {
							return xafXformTraitImplForm(nd, hn, items, bound, flags)
						} else {
							return xafXformCallDefault(nd, items, bound, flags)
						}
					case 119:
						if (alEqual(hn, "when-some") || alEqual(hn, "when-match")) {
							return xafT18XformForm(nd, hn, items, bound, flags)
						} else {
							return xafXformCallDefault(nd, items, bound, flags)
						}
					case 116:
						if (alEqual(hn, "trait") && (alGet(bound, hn) == nil) && (xafListLen(items) >= 2)) {
							return xafXformTraitImplForm(nd, hn, items, bound, flags)
						} else {
							return xafXformCallDefault(nd, items, bound, flags)
						}
					case 99:
						if alEqual(hn, "cond") {
							chg, cls2 := xafXformClauses(nil, alTail(items), bound, flags, nil, nil)
							return xafFinishListNode(chg, alCons(alHead(items), cls2), alAt(nd, 2), nd, bound, flags)
						} else if (alEqual(hn, "case") && (xafListLen(items) >= 2)) {
							chg1, k2 := xafXformNode(xafItemNode(alHead(alTail(items))), bound, flags)
							chg2, c2 := xafXformClauses(true, alTail(alTail(items)), bound, flags, nil, nil)
							return xafFinishListNode(
								alOr(chg1, func() any { return chg2 }),
								alCons(alHead(items), alCons(xafItemWithNode(alHead(alTail(items)), k2), c2)),
								alAt(nd, 2),
								nd,
								bound,
								flags,
							)
						} else {
							return xafXformCallDefault(nd, items, bound, flags)
						}
					case 114:
						if alEqual(hn, "recv-match") {
							chg, c2 := xafXformMatchCls(alTail(items), bound, flags, nil, nil)
							return xafFinishListNode(chg, alCons(alHead(items), c2), alAt(nd, 2), nd, bound, flags)
						} else {
							return xafXformCallDefault(nd, items, bound, flags)
						}
					case 45:
						if (alEqual(hn, "->>") && pairp(alTail(items))) {
							chg1, init2 := xafXformNode(xafItemNode(alHead(alTail(items))), bound, flags)
							chg2, steps2 := xafXformThreadSteps(alTail(alTail(items)), bound, flags, nil, nil)
							return xafFinishListNode(
								alOr(chg1, func() any { return chg2 }),
								alCons(alHead(items), alCons(func() any { if alTruthy(chg1) { return xafItemWithNode(alHead(alTail(items)), init2) }; return alHead(alTail(items)) }(), steps2)),
								alAt(nd, 2),
								nd,
								bound,
								flags,
							)
						} else {
							return xafXformCallDefault(nd, items, bound, flags)
						}
					case 97, 111:
						if (alTruthy(alAt(flags, 3)) &&
							(alEqual(hn, "and") || alEqual(hn, "or")) &&
							(!(alHas(bound, hn))) &&
							pairp(alTail(items))) {
							achg, a2 := xafXformItems(alTail(items), bound, flags)
							fchg, flatA, ftrail := xafFlattenAndorItems(a2, hn, nil, nil, alAt(nd, 2), nil)
							return xafFinishListNode(
								alOr(achg, func() any { return fchg }),
								alCons(alHead(items), flatA),
								ftrail,
								nd,
								bound,
								flags,
							)
						} else {
							return xafXformCallDefault(nd, items, bound, flags)
						}
					default:
						return xafXformCallDefault(nd, items, bound, flags)
					}
				}
			}
		}
	}
}

// Splice nested same-operator `(and ...)` or `(or ...)` children while preserving comments and skipping 0-arg forms.
func xafFlattenAndorItems(items any, op any, acc any, accTrail any, origTrail any, chg any) (any, any, any) {
	if (items == nil) {
		return chg, reverse(acc), xafAppend(accTrail, origTrail)
	} else {
		it := alHead(items)
		nd := xafItemNode(it)
		if (alEqual(xafListHeadLow(nd), op) && pairp(alTail(alAt(nd, 1)))) {
			cargs := alTail(alAt(nd, 1))
			lead := xafAppend(xafStripBlankTriv(xafItemTriv(it), nil), xafItemExtraCmts(alHead(alAt(nd, 1))))
			eol := xafItemEol(it)
			cargs2 := func() any { if (lead == nil) { return cargs }; return alCons(xafPrependTrivToItem(lead, alHead(cargs)), alTail(cargs)) }()
			ctrail0 := xafStripBlankTriv(alAt(nd, 2), nil)
			ctrail := func() any { if (alLen(eol) > 0) { return xafAppend(ctrail0, []any{alCons(alSym("cmt"), eol)}) }; return ctrail0 }()
			rem := alTail(items)
			if (pairp(rem) && (!(ctrail == nil))) {
				return xafFlattenAndorItems(
					alCons(xafPrependTrivToItem(ctrail, alHead(rem)), alTail(rem)),
					op,
					xafRevAppend(cargs2, acc),
					accTrail,
					origTrail,
					true,
				)
			} else {
				return xafFlattenAndorItems(
					rem,
					op,
					xafRevAppend(cargs2, acc),
					xafAppend(accTrail, ctrail),
					origTrail,
					true,
				)
			}
		} else {
			return xafFlattenAndorItems(alTail(items), op, alCons(it, acc), accTrail, origTrail, chg)
		}
	}
}

