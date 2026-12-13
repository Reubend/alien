// [Alien pure view (go) | 24 fns, 0 structs | 4 effectful]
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

// True when `hn` names a structural record type head (`record` or `!record`).
func xafT15RecordHeadP(hn any) bool {
	return (alEqual(hn, "record") || alEqual(hn, "!record"))
}

// True when `s` is a keyword symbol name (`:foo`, length >= 2).
func xafT15KwSymP(s any) bool {
	return (stringp(s) && (alLen(s) > 1) && (alAt(s, 0) == 58))
}

// True when `nd` is an associated type entry `(:type Name ...)` inside a `trait` or `impl`.
func xafT15AssocEntryP(nd any) bool {
	return (alEq(alAt(nd, 0), alSym("list")) &&
		pairp(alAt(nd, 1)) &&
		alEqual(xafSymLow(xafItemNode(alHead(alAt(nd, 1)))), ":type"))
}

// Lowercase associated type member name declared by `(:type Name ...)`, or nil.
func xafT15AssocMemberName(nd any) any {
	if (alTruthy(xafT15AssocEntryP(nd)) && pairp(alTail(alAt(nd, 1)))) {
		return xafSymLow(xafItemNode(alHead(alTail(alAt(nd, 1)))))
	} else {
		return nil
	}
}

// Collect bare lowercase type variable names from a list of symbol items into a map.
// local
func xafT15BareTyvarSet(items any, acc any) any {
	if (items == nil) {
		return acc
	} else if alTruthy(xafImplTyvarSymP(xafItemNode(alHead(items)))) {
		return xafT15BareTyvarSet(alTail(items), alPut(acc, xafSymLow(xafItemNode(alHead(items))), true))
	} else {
		return nil
	}
}

// True when any CST node under `nd` mentions a symbol present in `vset`.
// local
func xafT15NodeUsesVarP(nd any, vset any) bool {
	if alTruthy(xafIsSymNode(nd)) {
		return alHas(vset, alAt(nd, 2))
	} else if alEq(alAt(nd, 0), alSym("list")) {
		return xafAnyP(
			alAt(nd, 1),
			func(it any) any {
				return xafT15NodeUsesVarP(xafItemNode(it), vset)
			},
		)
	} else {
		return nil
	}
}

// Shared parameterized-impl header predicate (Section 2.2): `a1` must be a list whose head is neither a
// defun head nor a keyword (`:type`), and `a0` must be a constraint list `((a T) ...)` / `(a)` or bare
// tyvar list `(a b ...)` whose variables appear in an N-ary trait target `a1`.
func xafT15PimplHdrP(a0 []any, a1 []any) bool {
	return (alEq(alAt(a1, 0), alSym("list")) &&
		pairp(alAt(a1, 1)) &&
		pairp(alTail(alAt(a1, 1))) &&
		alTruthy(func() any {
			h1 := xafSymLow(xafItemNode(alHead(alAt(a1, 1))))
			return alAnd(
				(!(h1 == nil)),
				func() any {
					return alAnd(
						(!alTruthy(xafDefunHeadP(h1))),
						func() any {
							return alAnd(
								(!alTruthy(xafT15KwSymP(h1))),
								func() any {
									return alOr(
										xafT18bImplPrefixP(a0),
										func() any {
											return alOr(
												xafImplConsShapeP(a0),
												func() any {
													return alAnd(
														alEq(alAt(a0, 0), alSym("list")),
														func() any {
															return alAnd(
																pairp(alAt(a0, 1)),
																func() any {
																	return alAnd(
																		pairp(alTail(alAt(a0, 1))),
																		func() any {
																			return func() any {
																				vset := xafT15BareTyvarSet(alAt(a0, 1), map[any]any{})
																				return alAnd(
																					(!(vset == nil)),
																					func() any {
																						return xafAnyP(
																							alTail(alAt(a1, 1)),
																							func(it any) any {
																								return xafT15NodeUsesVarP(xafItemNode(it), vset)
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
								},
							)
						},
					)
				},
			)
		}()))
}

// True when a trait or impl form is N-ary (>= 2 type arguments) or carries `:type` associated-type entries,
// preventing macro folding inside its members while preserving Wave-T11 unary folding behavior.
func xafT15NoFoldTraitImplP(hn string, hdr [][]any, members [][]any) bool {
	return (alTruthy(xafAnyP(
			members,
			func(it any) any {
				return xafT15AssocEntryP(xafItemNode(it))
			},
		)) ||
		alTruthy(func() any {
			appIt := func() any { if (alEqual(hn, "impl") && pairp(alTail(hdr))) { return alHead(alTail(hdr)) }; return alHead(hdr) }()
			appNd := xafItemNode(appIt)
			return (alEq(alAt(appNd, 0), alSym("list")) && (xafListLen(alAt(appNd, 1)) >= 3))
		}()))
}

// Return a copy of `flags` with macro folding (slots 4 and 5) disabled for protected Wave-T15 trait/impl bodies.
func xafT15FlagsNoFold(flags []any) []any {
	return []any{alAt(flags, 0), alAt(flags, 1), alAt(flags, 2), alAt(flags, 3), nil, nil}
}

// Construct a rebuilt record type CST list node tagged `'type-rec` so the emitter formats it with record layout.
// local
func xafT15MkRecNode(items any, trail any) any {
	return []any{alSym("list"), items, trail, -1, -1, -1, alSym("type-rec")}
}

// Construct a rebuilt generic header CST list node tagged `'t15-where-hdr` so the emitter wraps `:where` clauses.
// local
func xafT15MkWhereHdrNode(items any, trail any) any {
	return []any{alSym("list"), items, trail, -1, -1, -1, alSym("t15-where-hdr")}
}

// Transform one field entry `(:k T)` or `(:k :opt T)` inside a `(record ...)` type node.
// local
func xafT15XformRecField(it any, bound any, flags any) (any, any) {
	nd := xafItemNode(it)
	if (!(alEq(alAt(nd, 0), alSym("list")))) {
		return nil, it
	} else {
		xs := alAt(nd, 1)
		if ((xafListLen(xs) == 2) && alTruthy(xafT15KwSymP(xafSymLow(xafItemNode(alHead(xs)))))) {
			chg, ty2 := xafXformTypeNode(xafItemNode(alHead(alTail(xs))), bound, flags)
			if alTruthy(chg) {
				return true, xafItemWithNode(
					it,
					xafMkListNode([]any{alHead(xs), xafItemWithNode(alHead(alTail(xs)), ty2)}, alAt(nd, 2)),
				)
			} else {
				return nil, it
			}
		} else if ((xafListLen(xs) == 3) &&
			alTruthy(xafT15KwSymP(xafSymLow(xafItemNode(alHead(xs))))) &&
			alEqual(xafSymLow(xafItemNode(alHead(alTail(xs)))), ":opt")) {
			chg, ty2 := xafXformTypeNode(xafItemNode(nth(2, xs)), bound, flags)
			if alTruthy(chg) {
				return true, xafItemWithNode(
					it,
					xafMkListNode(
						[]any{alHead(xs), alHead(alTail(xs)), xafItemWithNode(nth(2, xs), ty2)},
						alAt(nd, 2),
					),
				)
			} else {
				return nil, it
			}
		} else {
			return nil, it
		}
	}
}

// Transform every field entry of a `(record ...)` or `(!record ...)` argument list.
// local
func xafT15XformRecArgs(args any, bound any, flags any, acc any, anyChg any) (any, any) {
	if (args == nil) {
		return anyChg, reverse(acc)
	} else {
		chg, it2 := xafT15XformRecField(alHead(args), bound, flags)
		return xafT15XformRecArgs(
			alTail(args),
			bound,
			flags,
			alCons(it2, acc),
			alOr(anyChg, func() any { return chg }),
		)
	}
}

// Transform a `(record ...)` or `(!record ...)` type node, wrapping multi-field forms that exceed 88 columns.
func xafT15XformRecordType(nd any, items any, bound any, flags any, src any) (any, any) {
	hdIt := alHead(items)
	args := alTail(items)
	chg, args2 := xafT15XformRecArgs(args, bound, flags, nil, nil)
	newArgs := func() any { if alTruthy(chg) { return args2 }; return args }()
	wrapP := alAnd(
		(!alTruthy(chg)),
		func() any {
			return alAnd(
				pairp(args),
				func() any {
					return alAnd(pairp(alTail(args)), func() any { return xafNodeOverColP(nd, src, 88) })
				},
			)
		},
	)
	if (alTruthy(chg) || alTruthy(wrapP)) {
		return true, xafT15MkRecNode(alCons(hdIt, newArgs), alAt(nd, 2))
	} else {
		return nil, nd
	}
}

// Split a generic header item list at `:where`, returning `(values before where-it constraints)`.
func xafT15SplitWhere(items any, acc any) any {
	if (items == nil) {
		return alValues(reverse(acc), nil, nil)
	} else if alEqual(xafSymLow(xafItemNode(alHead(items))), ":where") {
		return alValues(reverse(acc), alHead(items), alTail(items))
	} else {
		return xafT15SplitWhere(alTail(items), alCons(alHead(items), acc))
	}
}

// Tag a generic `def` header containing `:where` when its single-line span exceeds 80 columns so `:where` wraps.
func xafT15XformWhereHdr(hdrNd any, bound any) (any, any) {
	if (!(alEq(alAt(hdrNd, 0), alSym("list")) && pairp(alAt(hdrNd, 1)))) {
		return nil, hdrNd
	} else {
		pre, wIt, ctrs := xafT15SplitWhere(alAt(hdrNd, 1), nil)
		if (pairp(pre) &&
			(!(wIt == nil)) &&
			pairp(ctrs) &&
			(alTruthy(xafNodeOverColP(hdrNd, alGet(bound, "__xaf_src__"), 80)) ||
				alTruthy(xafT18bTraitHdrChangeP(ctrs, bound)))) {
			return true, xafT15MkWhereHdrNode(alAt(hdrNd, 1), alAt(hdrNd, 2))
		} else {
			return nil, hdrNd
		}
	}
}

// Emit record field lines at `fcol`, keeping `&open` and an optional row variable `r` together on the final line.
// local
func xafT15EmitRecLines(src any, args any, fcol any, acc any) any {
	if (args == nil) {
		return stringJoin(reverse(acc), "\n")
	} else {
		it := alHead(args)
		rem := alTail(args)
		hn := xafSymLow(xafItemNode(it))
		if (alEqual(hn, "&open") &&
			pairp(rem) &&
			(alTail(rem) == nil) &&
			(alLen(xafItemEol(it)) == 0) &&
			(xafItemTriv(alHead(rem)) == nil)) {
			tr := xafEmitTriv(xafItemTriv(it), fcol, nil)
			aS := xafEmitItemBody(src, it, fcol)
			rS := xafEmitItemBody(src, alHead(rem), alWrap((fcol + alWrap((alLen(aS) + 1)))))
			return xafT15EmitRecLines(src, nil, fcol, alCons(alCat(tr, xafSpaces(fcol), aS, " ", rS), acc))
		} else {
			tr := xafEmitTriv(xafItemTriv(it), fcol, nil)
			bs := xafEmitItemBody(src, it, fcol)
			return xafT15EmitRecLines(src, rem, fcol, alCons(alCat(tr, xafSpaces(fcol), bs), acc))
		}
	}
}

// Pretty-print a `(record ...)` or `(!record ...)` node inline when <= 88 columns, else one field per line.
func xafT15EmitRecord(src any, nd any, hdS any, args any, trail any, col any) any {
	inl := func() any { if ((trail == nil) && (!alTruthy(xafHasNl(hdS)))) { return xafTryEmitInlineArgs(src, args, (col + 1 + alLen(hdS)), 87, nil) }; return nil }()
	if ((!(inl == nil)) && ((col + 2 + alLen(hdS) + alLen(inl)) <= 88)) {
		return alCat("(", hdS, inl, ")")
	} else if (args == nil) {
		return xafEmitClose(alCat("(", hdS), trail, alWrap((col + 2)))
	} else {
		return xafEmitClose(
			alCat("(", hdS, "\n", xafT15EmitRecLines(src, args, alWrap((col + 2)), nil)),
			trail,
			alWrap((col + 2)),
		)
	}
}

// Emit `:where` constraints one per line aligned at `ccol`.
// local
func xafT15EmitWhereCtrs(src any, ctrs any, ccol any, acc any) any {
	if (ctrs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		it := alHead(ctrs)
		tr := xafEmitTriv(xafItemTriv(it), ccol, nil)
		bs := xafT18bEmitTraitHdrItem(src, it, ccol)
		return xafT15EmitWhereCtrs(src, alTail(ctrs), ccol, alCons(alCat("\n", tr, xafSpaces(ccol), bs), acc))
	}
}

// Pretty-print a generic `def` header `(name tp ... :where c1 c2 ...)` inline when <= 80 cols, else one
// constraint per line aligned under the first constraint.
func xafT15EmitWhereHdr(src any, nd any, col any) any {
	items := alAt(nd, 1)
	trail := alAt(nd, 2)
	flat := xafT18bFlatEffectHeader(src, nd, col)
	inl := func() any { if (trail == nil) { return xafTryEmitInlineArgs(src, items, alWrap((col + 1)), 80, nil) }; return nil }()
	if ((!(flat == nil)) && (alWrap((col + alLen(flat))) <= 80)) {
		return flat
	} else if ((!(inl == nil)) && ((col + 1 + alLen(inl)) <= 80)) {
		return alCat("(", alSub(inl, 1, alLen(inl)), ")")
	} else {
		pre, wIt, ctrs := xafT15SplitWhere(items, nil)
		preInl := func() any { if (pre == nil) { return nil }; return xafTryEmitInlineArgs(src, pre, alWrap((col + 1)), -1, nil) }()
		preS := func() any {
			if (pre == nil) {
				return ""
			} else if ((!(preInl == nil)) && (alLen(preInl) > 0)) {
				return alSub(preInl, 1, alLen(preInl))
			} else {
				return xafEmitLinesLoop(src, pre, alWrap((col + 2)), nil)
			}
		}()
		wS := xafEmitItemBody(src, wIt, alWrap((col + 2)))
		c0 := alHead(ctrs)
		onSameCol := (col + 3 + alLen(preS) + alLen(wS))
		c0Same := func() any {
			if ((!(preInl == nil)) &&
				(xafItemTriv(wIt) == nil) &&
				(xafItemTriv(c0) == nil) &&
				(alLen(xafItemEol(wIt)) == 0)) {
				return xafT18bEmitTraitHdrItem(src, c0, onSameCol)
			} else {
				return nil
			}
		}()
		sameOk := ((!(c0Same == nil)) &&
			(!alTruthy(xafHasNl(c0Same))) &&
			(alWrap((onSameCol + alLen(c0Same))) <= 80))
		if alTruthy(sameOk) {
			restS := xafT15EmitWhereCtrs(src, alTail(ctrs), onSameCol, nil)
			return xafEmitClose(alCat("(", preS, " ", wS, " ", c0Same, restS), trail, onSameCol)
		} else {
			wcol := alWrap((col + 2))
			openP := func() any { if ((preInl == nil) && (!(pre == nil))) { return "(\n" }; return "(" }()
			wtr := xafEmitTriv(xafItemTriv(wIt), wcol, nil)
			if ((alLen(xafItemEol(wIt)) > 0) || (!(xafItemTriv(c0) == nil))) {
				ccol := alWrap((wcol + 2))
				allS := xafT15EmitWhereCtrs(src, ctrs, ccol, nil)
				return xafEmitClose(alCat(openP, preS, "\n", wtr, xafSpaces(wcol), wS, allS), trail, ccol)
			} else {
				ccol := alWrap((wcol + alWrap((alLen(wS) + 1))))
				c0S := xafT18bEmitTraitHdrItem(src, c0, ccol)
				restS := xafT15EmitWhereCtrs(src, alTail(ctrs), ccol, nil)
				return xafEmitClose(alCat(openP, preS, "\n", wtr, xafSpaces(wcol), wS, " ", c0S, restS), trail, ccol)
			}
		}
	}
}

// Self-test part 1: multi-parameter traits, N-ary concrete and parameterized impls, `(def- ...)` concrete impl,
// and `:where` constraints (both short inline and long wrapped) stay clean and idempotent.
// local
// !caps: (!io !fs !exec)
func xafStT15Traits() any {
	all := []any{true, true, true, true, nil, nil}
	allFold := []any{true, true, true, true, true, nil}
	return xafAllPass(
		xafStUnchanged(
			"t15-mp-trait-impl-where-inline",
			alCat("(trait (Convert a b)\n", "  (convert ((x a)) -> b))\n", "(impl (Convert i64 str)\n", "  (def convert ((x i64)) -> str (number-to-string x)))\n", "(impl ((a Show) (b Show)) (Convert (pair a b) str)\n", "  (def convert ((x (pair a b))) -> str (cat (shw (car x)) (shw (cdr x)))))\n", "(impl (a b) (Convert (pair a b) i64)\n", "  (def convert ((x (pair a b))) -> i64 0))\n", "(impl (a b) (Show (pair a b))\n", "  (def show ((x (pair a b))) -> str \"p\"))\n", "(trait (Bijection a b) :super ((Convert a b) (Convert b a))\n", "  (def consistent-p ((x a) (y b)) -> bool\n", "    (and (equal (convert x) y) (equal (convert y) x))))\n", "(def (to-pair a b :where (Convert a b)) ((x a)) -> (pair a b)\n", "  (cons x (convert x)))\n"),
			all,
		),
		xafStCase(
			"t15-impl-defminus-is-concrete",
			alCat("(impl (Show i64)\n", "  (def- helper ((x i64)) -> str (let ((s (number-to-string x))) (let ((t2 (cat s \"!\"))) t2)))\n", "  (def show ((x i64)) -> str (helper x)))\n"),
			alCat("(impl (Show i64)\n", "  (def- helper ((x i64)) -> str\n", "    (let* ((s (number-to-string x))\n", "           (t2 (cat s \"!\")))\n", "      t2))\n", "  (def show ((x i64)) -> str (helper x)))\n"),
			all,
		),
		xafStCase(
			"t15-where-long-wraps-under-first",
			alCat("(def (transform-seq-values a b c :where (Convert a b) (Convert b c) (Show a) (Show c)) ((x a)) -> c\n", "  (convert (convert x)))\n"),
			alCat("(def (transform-seq-values a b c :where (Convert a b)\n", "                                        (Convert b c)\n", "                                        (Show a)\n", "                                        (Show c))\n", "  ((x a)) -> c\n", "  (convert (convert x)))\n"),
			all,
		),
		xafStUnchanged(
			"t15-where-empty-prefix-malformed-no-corrupt",
			"(def (:where (Show a) (Eq b) (Ord c) (Convert a b) (Convert b c) (Show d) (Show e) (Show f)) ((x a)) -> a x)\n",
			all,
		),
		xafStUnchanged(
			"t15-nary-impl-no-fold",
			alCat("(defmacro inc1 (x) `(+ (* ,x 2) 1))\n", "(impl (Convert i64 i64)\n", "  (def convert ((x i64)) -> i64 (+ (* x 2) 1)))\n", "(impl ((a Show) (b Show)) (Convert (pair a b) i64)\n", "  (def convert ((x (pair a b))) -> i64 (+ (* 3 2) 1)))\n"),
			allFold,
		),
	)
}

// Self-test part 2: associated types `(:type Elem)`, bounds, bindings, `(Elem c)` projections,
// equality constraints, member shadowing, and no false discovery.
// local
// !caps: (!io !fs !exec)
func xafStT15Assoc() any {
	all := []any{true, true, true, true, nil, nil}
	allFold := []any{true, true, true, true, true, nil}
	dcfgLow := []any{true, "auto-mac-", 1, 15, nil}
	dcfgHo := []any{true, "auto-mac-", 1, 15, true}
	return xafAllPass(
		xafStUnchanged(
			"t15-assoc-types-and-eq-constraints",
			alCat("(trait (Seq c)\n", "  (:type Elem Show)\n", "  (seq-head ((xs c)) -> (? Elem))\n", "  (seq-len ((xs c)) -> i64))\n", "(impl (a) (Seq (list a))\n", "  (:type Elem a)\n", "  (def seq-head ((xs (list a))) -> (? a) (if (null xs) nil (car xs)))\n", "  (def seq-len ((xs (list a))) -> i64 (len xs)))\n", "(impl (Seq str)\n", "  (:type Elem i64)\n", "  (def seq-head ((xs str)) -> (? i64) (if (fx= (len xs) 0) nil (byte xs 0)))\n", "  (def seq-len ((xs str)) -> i64 (len xs)))\n", "(def (first-or c :where (Seq c)) ((xs c) (d (Elem c))) -> (Elem c)\n", "  (let ((h (seq-head xs))) (if (null h) d h)))\n", "(def (sum-seq c :where (Seq c) (= (Elem c) i64)) ((xs c)) -> i64\n", "  (seq-len xs))\n"),
			all,
		),
		xafStUnchanged(
			"t15-assoc-no-fold-and-member-shadow",
			alCat("(defmacro inc1 (x) `(+ (* ,x 2) 1))\n", "(defmacro elem (x) `(+ ,x 10))\n", "(trait (Seq c)\n", "  (:type Elem)\n", "  (seq-len ((xs c)) -> i64))\n", "(impl (Seq str)\n", "  (:type Elem i64)\n", "  (def seq-len ((xs str)) -> i64 (+ (* (len xs) 2) 1)))\n", "(def use-it ((x i64)) -> i64 (+ x 10))\n"),
			allFold,
		),
		xafStNoTypeCandidates(
			"t15-assoc-no-false-discover",
			"t15-assoc.aln",
			alCat("(trait (Seq c)\n", "  (:type Elem Show)\n", "  (seq-head ((xs c)) -> (? Elem)))\n", "(impl (Seq str)\n", "  (:type Elem i64)\n", "  (def seq-head ((xs str)) -> (? i64) nil))\n"),
			dcfgLow,
			dcfgHo,
		),
	)
}

// Self-test part 3: typed structural records `(record ...)` and `(!record ...)`, optional keys, `&open r`,
// wrapping when over 88 cols, uniqueness threading safety, comment preservation, and stream-mode parity.
// local
// !caps: (!io !fs !exec)
func xafStT15Records() any {
	all := []any{true, true, true, true, nil, nil}
	sRecInline := alCat("(type Port (i64 p (and (>= p 1) (<= p 65535))))\n", "(type Config (record (:host str) (:port Port) (:tls (? bool)) (:timeout :opt i64)))\n", "(def (get-host r) ((cfg (record (:host str) &open r))) -> str (get cfg ':host))\n", "(def (with-host r) ((cfg (record (:host str) &open r)) (h str))\n", "  -> (record (:host str) &open r)\n", "  (put cfg ':host h))\n", "(def bump ((c (!record (:host str) (:port i64)))) -> (!record (:host str) (:port i64))\n", "  (put c ':port 443))\n")
	sRecLong := "(type BigCfg (record (:host str) (:port i64) (:tls (? bool)) (:timeout :opt i64) (:retries :opt i64) &open r))\n"
	sRecLongOut := alCat("(type BigCfg\n", "  (record\n", "    (:host str)\n", "    (:port i64)\n", "    (:tls (? bool))\n", "    (:timeout :opt i64)\n", "    (:retries :opt i64)\n", "    &open r))\n")
	return xafAllPass(
		xafStUnchanged("t15-records-inline-and-open-row", sRecInline, all),
		xafStCase("t15-records-long-wraps-with-open-last", sRecLong, sRecLongOut, all),
		xafStThreadTyping(
			"t15-record-uniq-threading-safety",
			all,
			"(import ext)\n",
			("(def f-rec ((c (record (:k str)))) -> (record (:k str))")("c", "a", "b", nil),
			("(def f-urec ((c (!record (:k str)))) -> (!record (:k str))")("c", "a", "b", true),
		),
		xafStCmtOk(
			"t15-records-and-where-comments-preserved",
			alCat(";; Config record\n", "(type Cfg (record (:host str) ; hostname\n", "                  (:timeout :opt i64) ; ms\n", "                  &open r))\n", "(def (f a b :where (Convert a b)) ((x a)) -> b ; return-only\n", "  (let ((y (convert x))) (let ((z y)) z)))\n"),
			all,
		),
		xafStCmtOk(
			"t15-where-eol-and-c0-leading-comments-preserved",
			alCat("(def (load-a s :where ; where eol\n", "  (Store s\n", "    (!io !fs))\n", "  (Show s)) ((x s)) -> str\n", "  (store-get x))\n", "(def (load-b s :where\n", "  ; c0 leading\n", "  (Show s)\n", "  (Store s\n", "    (!io !fs))) ((x s)) -> str\n", "  (store-get x))\n"),
			all,
		),
		xafStCase(
			"t15-where-pre-comment-breaks-after-open-paren",
			alCat("(def (load-a s ; cmt\n", "  :where (Store s\n", "    (!io !fs))) ((x s)) -> str\n", "  (store-get x))\n"),
			alCat("(def (\n", "       load-a\n", "       s ; cmt\n", "       :where (Store s (!io !fs)))\n", "  ((x s)) -> str\n", "  (store-get x))\n"),
			all,
		),
		func() any {
			pad := xafStRepeat(
				60,
				";; xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n",
				nil,
			)
			bigSrc := alCat(pad, sRecLong)
			ok1, chg1, out1 := xafFormatSource(bigSrc, all)
			ok2, chg2, out2 := xafFormatSource(out1, all)
			if (alTruthy(ok1) &&
				alTruthy(chg1) &&
				alEqual(out1, alCat(pad, sRecLongOut)) &&
				alTruthy(ok2) &&
				(!alTruthy(chg2)) &&
				alEqual(out2, out1)) {
				print("  [PASS] t15-stream-mode-parity-and-idempotence")
				return true
			} else {
				print(alCat("[FAIL] t15-stream-mode-parity-and-idempotence:\n", out1))
				return nil
			}
		}(),
	)
}

// Run all Wave-T15 formatting self-test groups.
// !caps: (!io !fs !exec)
func xafRunWaveT15SelfTests() any {
	return xafAllPass(xafStT15Traits(), xafStT15Assoc(), xafStT15Records())
}

