// [Alien pure view (go) | 36 fns, 0 structs | 4 effectful]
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

// True when CST node `nd` is a `(record ...)` pattern list.
func xafT18RecPatP(nd any) bool {
	return (alEq(alAt(nd, 0), alSym("list")) &&
		pairp(alAt(nd, 1)) &&
		alEqual(xafSymLow(xafItemNode(alHead(alAt(nd, 1)))), "record"))
}

// True when CST node `nd` is a `(: ...)` type pattern list.
func xafT18TyPatP(nd any) bool {
	return (alEq(alAt(nd, 0), alSym("list")) &&
		pairp(alAt(nd, 1)) &&
		alEqual(xafSymLow(xafItemNode(alHead(alAt(nd, 1)))), ":"))
}

// True when CST node `nd` is the keyword symbol `:opt`.
// local
func xafT18OptKwP(nd any) bool {
	return alEqual(xafSymLow(nd), ":opt")
}

// Lowercase variable name bound by a record pun key `:host` -> `"host"`, or nil for `:_`/`:t`/`:nil`.
func xafT18PunLow(nd any) any {
	k := xafSymLow(nd)
	if (!alTruthy(xafT15KwSymP(k))) {
		return nil
	} else {
		b := alSub(k, 1, alLen(k))
		if (alEqual(b, "_") || alEqual(b, "t") || alEqual(b, "nil")) {
			return nil
		} else {
			return b
		}
	}
}

// True when `s` is a valid non-nil, non-t, non-keyword binder name.
// local
func xafT18ValidBinderP(s any) bool {
	return (stringp(s) &&
		(alLen(s) > 0) &&
		(!(alEqual(s, "_"))) &&
		(!(alEqual(s, "nil"))) &&
		(!(alEqual(s, "t"))) &&
		(!alTruthy(xafT15KwSymP(s))))
}

// Adds all variables bound by a `(record ...)` pattern's field items into `bound` (puns, subpats, default binders).
func xafT18BindRecPatVars(args any, bound any) any {
	if (args == nil) {
		return bound
	} else {
		nd := xafItemNode(alHead(args))
		return xafT18BindRecPatVars(
			alTail(args),
			func() any {
				if (!(alEq(alAt(nd, 0), alSym("list")))) {
					return bound
				} else {
					xs := alAt(nd, 1)
					n := xafListLen(xs)
					if (n == 1) {
						p := xafT18PunLow(xafItemNode(alHead(xs)))
						if (p == nil) {
							return bound
						} else {
							return alPut(bound, p, true)
						}
					} else if ((n == 2) && (!alTruthy(xafT18OptKwP(xafItemNode(alHead(alTail(xs))))))) {
						return xafBindPatVars(xafItemNode(alHead(alTail(xs))), bound)
					} else if ((n == 3) && alTruthy(xafT18OptKwP(xafItemNode(alHead(alTail(xs)))))) {
						return xafBindPatVars(xafItemNode(nth(2, xs)), bound)
					} else if ((n == 4) && alTruthy(xafT18OptKwP(xafItemNode(alHead(alTail(xs)))))) {
						b := xafSymLow(xafItemNode(nth(2, xs)))
						if alTruthy(xafT18ValidBinderP(b)) {
							return alPut(bound, b, true)
						} else {
							return bound
						}
					} else {
						return bound
					}
				}
			}(),
		)
	}
}

// Removes all variables bound by a `(record ...)` pattern's field items from alpha-renaming map `rmap`.
func xafT18DelRecPatVars(args any, rmap any) any {
	if (args == nil) {
		return rmap
	} else {
		nd := xafItemNode(alHead(args))
		return xafT18DelRecPatVars(
			alTail(args),
			func() any {
				if (!(alEq(alAt(nd, 0), alSym("list")))) {
					return rmap
				} else {
					xs := alAt(nd, 1)
					n := xafListLen(xs)
					if (n == 1) {
						p := xafT18PunLow(xafItemNode(alHead(xs)))
						if (p == nil) {
							return rmap
						} else {
							return xafDiscDelIfHas(rmap, p)
						}
					} else if ((n == 2) && (!alTruthy(xafT18OptKwP(xafItemNode(alHead(alTail(xs))))))) {
						return xafDiscDelPatVars(xafItemNode(alHead(alTail(xs))), rmap)
					} else if ((n == 3) && alTruthy(xafT18OptKwP(xafItemNode(alHead(alTail(xs)))))) {
						return xafDiscDelPatVars(xafItemNode(nth(2, xs)), rmap)
					} else if ((n == 4) && alTruthy(xafT18OptKwP(xafItemNode(alHead(alTail(xs)))))) {
						b := xafSymLow(xafItemNode(nth(2, xs)))
						if alTruthy(xafT18ValidBinderP(b)) {
							return xafDiscDelIfHas(rmap, b)
						} else {
							return rmap
						}
					} else {
						return rmap
					}
				}
			}(),
		)
	}
}

// Marks rewrite targets (`t`, `cond`, `and`, `or`, `->>`, `let*`) shadowed by record puns inside `pat-nd`.
func xafT18BindPatPunSpecials(patNd any, bound any) any {
	pv := xafBindPatVars(patNd, map[any]any{})
	return xafT18CopySpecials([]any{"t", "cond", "and", "or", "->>", "let*"}, pv, bound)
}

// Helper copying shadowed rewrite-target names from `pv` into `bound`.
// local
func xafT18CopySpecials(names XafStrlist, pv any, bound any) any {
	if (names == nil) {
		return bound
	} else {
		return xafT18CopySpecials(
			alTail(names),
			pv,
			func() any { if alHas(pv, alHead(names)) { return alPut(bound, alHead(names), true) }; return bound }(),
		)
	}
}

// Construct a rebuilt record pattern CST node tagged `'type-rec` (reuses the 88-col inline/per-field emitter).
// local
func xafT18MkRecPatNode(items any, trail any) any {
	return []any{alSym("list"), items, trail, -1, -1, -1, alSym("type-rec")}
}

// Construct a rebuilt type pattern CST node tagged `'t18-ty-pat` so the emitter keeps `(: p T)` on one line.
// local
func xafT18MkTyPatNode(items any, trail any) any {
	return []any{alSym("list"), items, trail, -1, -1, -1, alSym("t18-ty-pat")}
}

// Construct a rebuilt binding-form CST node tagged `'t18-bind-form`.
// local
func xafT18MkBindFormNode(items any, trail any) any {
	return []any{alSym("list"), items, trail, -1, -1, -1, alSym("t18-bind-form")}
}

// True when untouched CST list `nd` spans multiple lines and carries no comments or trailing trivia.
// local
func xafT18MultilineNoCmtP(nd any, src any) bool {
	st := xafNodeStart(nd)
	return ((st >= 0) &&
		(!(src == nil)) &&
		alTruthy(func() any {
			nl := bytesFindByte(src, st, 10)
			return ((nl >= 0) &&
				(nl < xafNodeEnd(nd)) &&
				(alAt(nd, 2) == nil) &&
				(!(alTruthy(xafAnyP(
					alAt(nd, 1),
					func(it any) any {
						return xafItemHasCmtsP(it)
					},
				)))))
		}()))
}

// Transform one field pattern item inside `(record ...)`: recurse into `(:k p)`/`(:k :opt p)` sub-patterns
// and transform `(:k :opt x dflt)` defaults as expressions in enclosing `bound`.
// local
func xafT18XformRecFpat(it any, bound any, flags any) (any, any) {
	nd := xafItemNode(it)
	if (!(alEq(alAt(nd, 0), alSym("list")))) {
		return nil, it
	} else {
		xs := alAt(nd, 1)
		n := xafListLen(xs)
		if ((n == 2) && (!alTruthy(xafT18OptKwP(xafItemNode(alHead(alTail(xs))))))) {
			chg, p2 := xafT18XformPat(xafItemNode(alHead(alTail(xs))), bound, flags)
			if alTruthy(chg) {
				return true, xafItemWithNode(
					it,
					xafMkListNode([]any{alHead(xs), xafItemWithNode(alHead(alTail(xs)), p2)}, alAt(nd, 2)),
				)
			} else {
				return nil, it
			}
		} else if ((n == 3) && alTruthy(xafT18OptKwP(xafItemNode(alHead(alTail(xs)))))) {
			chg, p2 := xafT18XformPat(xafItemNode(nth(2, xs)), bound, flags)
			if alTruthy(chg) {
				return true, xafItemWithNode(
					it,
					xafMkListNode(
						[]any{alHead(xs), alHead(alTail(xs)), xafItemWithNode(nth(2, xs), p2)},
						alAt(nd, 2),
					),
				)
			} else {
				return nil, it
			}
		} else if ((n == 4) && alTruthy(xafT18OptKwP(xafItemNode(alHead(alTail(xs)))))) {
			chg, d2 := xafXformNode(xafItemNode(nth(3, xs)), bound, flags)
			if alTruthy(chg) {
				return true, xafItemWithNode(
					it,
					xafMkListNode(
						[]any{alHead(xs), alHead(alTail(xs)), nth(2, xs), xafItemWithNode(nth(3, xs), d2)},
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

// Transform every field pattern of a `(record ...)` pattern argument list.
// local
func xafT18XformRecFpats(args any, bound any, flags any, acc any, anyChg any) (any, any) {
	if (args == nil) {
		return anyChg, reverse(acc)
	} else {
		chg, it2 := xafT18XformRecFpat(alHead(args), bound, flags)
		return xafT18XformRecFpats(
			alTail(args),
			bound,
			flags,
			alCons(it2, acc),
			alOr(anyChg, func() any { return chg }),
		)
	}
}

// Transform a sub-pattern list (for `cons`, `list`, `vec`, `or`, struct, and variant patterns).
// local
func xafT18XformPatItems(xs any, bound any, flags any, acc any, anyChg any) (any, any) {
	if (xs == nil) {
		return anyChg, reverse(acc)
	} else {
		it := alHead(xs)
		chg, nd2 := xafT18XformPat(xafItemNode(it), bound, flags)
		return xafT18XformPatItems(
			alTail(xs),
			bound,
			flags,
			alCons(func() any { if alTruthy(chg) { return xafItemWithNode(it, nd2) }; return it }(), acc),
			alOr(anyChg, func() any { return chg }),
		)
	}
}

// Transform a match pattern CST node: wrap long `(record ...)` patterns, keep `(: p T)` on one line,
// format types inside `(: p T)` via `xaf-xform-type-node`, and format defaults as expressions in enclosing `bound`.
func xafT18XformPat(patNd any, bound any, flags any) (any, any) {
	if (!(alEq(alAt(patNd, 0), alSym("list")))) {
		return nil, patNd
	} else {
		items := alAt(patNd, 1)
		if (items == nil) {
			return nil, patNd
		} else {
			hn := xafSymLow(xafItemNode(alHead(items)))
			src := alGet(bound, "__xaf_src__")
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return nil, patNd
			} else if alEqual(hn, "record") {
				args := alTail(items)
				chg, args2 := xafT18XformRecFpats(args, bound, flags, nil, nil)
				wrapP := alAnd(
					(!alTruthy(chg)),
					func() any {
						return alAnd(
							pairp(args),
							func() any {
								return alAnd(pairp(alTail(args)), func() any { return xafNodeOverColP(patNd, src, 88) })
							},
						)
					},
				)
				if (alTruthy(chg) || alTruthy(wrapP)) {
					return true, xafT18MkRecPatNode(
						alCons(alHead(items), func() any { if alTruthy(chg) { return args2 }; return args }()),
						alAt(patNd, 2),
					)
				} else {
					return nil, patNd
				}
			} else if (alEqual(hn, ":") && (xafListLen(items) == 3)) {
				chg1, p2 := xafT18XformPat(xafItemNode(alHead(alTail(items))), bound, flags)
				chg2, t2 := xafXformTypeNode(xafItemNode(nth(2, items)), bound, flags)
				joinP := xafT18MultilineNoCmtP(patNd, src)
				if (alTruthy(chg1) || alTruthy(chg2) || alTruthy(joinP)) {
					return true, xafT18MkTyPatNode(
						[]any{
							alHead(items),
							func() any { if alTruthy(chg1) { return xafItemWithNode(alHead(alTail(items)), p2) }; return alHead(alTail(items)) }(),
							func() any { if alTruthy(chg2) { return xafItemWithNode(nth(2, items), t2) }; return nth(2, items) }(),
						},
						alAt(patNd, 2),
					)
				} else {
					return nil, patNd
				}
			} else {
				chg, subs2 := xafT18XformPatItems(alTail(items), bound, flags, nil, nil)
				if alTruthy(chg) {
					return true, xafMkListNode(alCons(alHead(items), subs2), alAt(patNd, 2))
				} else {
					return nil, patNd
				}
			}
		}
	}
}

// Transform `if-some`/`when-some` bindings sequentially, returning `(values chg new-bnds-nd final-bound)`.
// local
func xafT18XformSomeBnds(bndsNd any, bound any, flags any) (any, any, any) {
	if (!(alEq(alAt(bndsNd, 0), alSym("list")) && pairp(alAt(bndsNd, 1)))) {
		return nil, bndsNd, bound
	} else {
		xs := alAt(bndsNd, 1)
		firstNd := xafItemNode(alHead(xs))
		if alTruthy(xafIsSymNode(firstNd)) {
			if (xafListLen(xs) == 2) {
				chg, e2 := xafXformNode(xafItemNode(alHead(alTail(xs))), bound, flags)
				b2 := alPut(bound, alAt(firstNd, 2), true)
				if alTruthy(chg) {
					return true, xafMkListNode([]any{alHead(xs), xafItemWithNode(alHead(alTail(xs)), e2)}, alAt(bndsNd, 2)), b2
				} else {
					return nil, bndsNd, b2
				}
			} else {
				return nil, bndsNd, bound
			}
		} else {
			chg, xs2, b2 := xafT18XformSomeBndsLoop(xs, bound, flags, nil, nil)
			if alTruthy(chg) {
				return true, xafMkListNode(xs2, alAt(bndsNd, 2)), b2
			} else {
				return nil, bndsNd, b2
			}
		}
	}
}

// Helper transforming multi-binding `((x e) ((y T) e2) ...)` sequentially.
// local
func xafT18XformSomeBndsLoop(xs any, bound any, flags any, acc any, anyChg any) (any, any, any) {
	if (xs == nil) {
		return anyChg, reverse(acc), bound
	} else {
		bi := alHead(xs)
		bnd := xafItemNode(bi)
		if (alEq(alAt(bnd, 0), alSym("list")) && (xafListLen(alAt(bnd, 1)) == 2)) {
			lhsIt := alHead(alAt(bnd, 1))
			rhsIt := alHead(alTail(alAt(bnd, 1)))
			lhsNd := xafItemNode(lhsIt)
			vname := func() any {
				if alTruthy(xafIsSymNode(lhsNd)) {
					return alAt(lhsNd, 2)
				} else if (alEq(alAt(lhsNd, 0), alSym("list")) && (xafListLen(alAt(lhsNd, 1)) == 2)) {
					return xafSymLow(xafItemNode(alHead(alAt(lhsNd, 1))))
				} else {
					return nil
				}
			}()
			tchg, lhs2 := func() any {
	if (alEq(alAt(lhsNd, 0), alSym("list")) && (xafListLen(alAt(lhsNd, 1)) == 2)) {
		tc, ty2 := xafXformTypeNode(xafItemNode(alHead(alTail(alAt(lhsNd, 1)))), bound, flags)
		if alTruthy(tc) {
			return alValues(true, xafMkListNode(
				[]any{alHead(alAt(lhsNd, 1)), xafItemWithNode(alHead(alTail(alAt(lhsNd, 1))), ty2)},
				alAt(lhsNd, 2),
			))
		} else {
			return alValues(nil, lhsNd)
		}
	} else {
		return alValues(nil, lhsNd)
	}
}()
			echg, rhs2 := xafXformNode(xafItemNode(rhsIt), bound, flags)
			chg := alOr(tchg, func() any { return echg })
			bi2 := func() any {
				if alTruthy(chg) {
					return xafItemWithNode(
						bi,
						xafMkListNode(
							[]any{
								func() any { if alTruthy(tchg) { return xafItemWithNode(lhsIt, lhs2) }; return lhsIt }(),
								func() any { if alTruthy(echg) { return xafItemWithNode(rhsIt, rhs2) }; return rhsIt }(),
							},
							alAt(bnd, 2),
						),
					)
				} else {
					return bi
				}
			}()
			b2 := func() any { if alTruthy(xafT18ValidBinderP(vname)) { return alPut(bound, vname, true) }; return bound }()
			return xafT18XformSomeBndsLoop(
				alTail(xs),
				b2,
				flags,
				alCons(bi2, acc),
				alOr(anyChg, func() any { return chg }),
			)
		} else {
			return xafT18XformSomeBndsLoop(alTail(xs), bound, flags, alCons(bi, acc), anyChg)
		}
	}
}

// Transform `if-some`, `when-some`, `if-match`, or `when-match` with exact binder scoping.
func xafT18XformForm(nd any, hn string, items any, bound any, flags any) any {
	n := xafListLen(items)
	src := alGet(bound, "__xaf_src__")
	if ((alEqual(hn, "if-some") || alEqual(hn, "when-some")) && (n >= 3)) {
		isIf := alEqual(hn, "if-some")
		chg1, bnds2, b2 := xafT18XformSomeBnds(xafItemNode(alHead(alTail(items))), bound, flags)
		if (alTruthy(isIf) && (n == 4)) {
			chg2, t2 := xafXformNode(xafItemNode(nth(2, items)), b2, flags)
			chg3, e2 := xafXformNode(xafItemNode(nth(3, items)), bound, flags)
			any_2 := alOr(
				chg1,
				func() any {
					return alOr(chg2, func() any { return alOr(chg3, func() any { return xafNodeOverColP(nd, src, 80) }) })
				},
			)
			if alTruthy(any_2) {
				return alValues(true, xafT18MkBindFormNode(
					[]any{
						alHead(items),
						func() any { if alTruthy(chg1) { return xafItemWithNode(alHead(alTail(items)), bnds2) }; return alHead(alTail(items)) }(),
						func() any { if alTruthy(chg2) { return xafItemWithNode(nth(2, items), t2) }; return nth(2, items) }(),
						func() any { if alTruthy(chg3) { return xafItemWithNode(nth(3, items), e2) }; return nth(3, items) }(),
					},
					alAt(nd, 2),
				))
			} else {
				return alValues(nil, nd)
			}
		} else {
			chg2, bd2 := xafXformItems(alTail(alTail(items)), b2, flags)
			any_2 := alOr(chg1, func() any { return alOr(chg2, func() any { return xafNodeOverColP(nd, src, 80) }) })
			if alTruthy(any_2) {
				return alValues(true, xafT18MkBindFormNode(
					alCons(alHead(items), alCons(func() any { if alTruthy(chg1) { return xafItemWithNode(alHead(alTail(items)), bnds2) }; return alHead(alTail(items)) }(), bd2)),
					alAt(nd, 2),
				))
			} else {
				return alValues(nil, nd)
			}
		}
	} else if ((alEqual(hn, "if-match") || alEqual(hn, "when-match")) && (n >= 4)) {
		isIf := alEqual(hn, "if-match")
		patIt := alHead(alTail(items))
		patNd := xafItemNode(patIt)
		b1 := xafBindPatSpecials(patNd, bound)
		b2 := xafBindPatVars(patNd, b1)
		chg1, p2 := xafT18XformPat(patNd, bound, flags)
		chg2, e2 := xafXformNode(xafItemNode(nth(2, items)), bound, flags)
		if (alTruthy(isIf) && (n == 5)) {
			chg3, t2 := xafXformNode(xafItemNode(nth(3, items)), b2, flags)
			chg4, el2 := xafXformNode(xafItemNode(nth(4, items)), bound, flags)
			any_2 := alOr(
				chg1,
				func() any {
					return alOr(
						chg2,
						func() any {
							return alOr(chg3, func() any { return alOr(chg4, func() any { return xafNodeOverColP(nd, src, 80) }) })
						},
					)
				},
			)
			if alTruthy(any_2) {
				return alValues(true, xafT18MkBindFormNode(
					[]any{
						alHead(items),
						func() any { if alTruthy(chg1) { return xafItemWithNode(patIt, p2) }; return patIt }(),
						func() any { if alTruthy(chg2) { return xafItemWithNode(nth(2, items), e2) }; return nth(2, items) }(),
						func() any { if alTruthy(chg3) { return xafItemWithNode(nth(3, items), t2) }; return nth(3, items) }(),
						func() any { if alTruthy(chg4) { return xafItemWithNode(nth(4, items), el2) }; return nth(4, items) }(),
					},
					alAt(nd, 2),
				))
			} else {
				return alValues(nil, nd)
			}
		} else {
			chg3, bd2 := xafXformItems(alTail(alTail(alTail(items))), b2, flags)
			any_2 := alOr(
				chg1,
				func() any {
					return alOr(chg2, func() any { return alOr(chg3, func() any { return xafNodeOverColP(nd, src, 80) }) })
				},
			)
			if alTruthy(any_2) {
				return alValues(true, xafT18MkBindFormNode(
					alCons(alHead(items), alCons(func() any { if alTruthy(chg1) { return xafItemWithNode(patIt, p2) }; return patIt }(), alCons(func() any { if alTruthy(chg2) { return xafItemWithNode(nth(2, items), e2) }; return nth(2, items) }(), bd2))),
					alAt(nd, 2),
				))
			} else {
				return alValues(nil, nd)
			}
		}
	} else {
		return xafXformCallDefault(nd, items, bound, flags)
	}
}

// Pretty-print a `(: p T)` type pattern on one line whenever comments permit.
func xafT18EmitTyPat(src any, nd any, hdS any, args any, trail any, col any) any {
	inl := func() any { if ((trail == nil) && (!alTruthy(xafHasNl(hdS)))) { return xafTryEmitInlineArgs(src, args, (col + 1 + alLen(hdS)), -1, nil) }; return nil }()
	if (!(inl == nil)) {
		return alCat("(", hdS, inl, ")")
	} else {
		return xafEmitListDefault(src, nd, hdS, args, trail, col)
	}
}

// Pretty-print `if-some`/`when-some`/`if-match`/`when-match`: inline if <= 80 cols, else header + indented body.
func xafT18EmitBindForm(src any, nd any, hdS any, hn string, args any, trail any, col any) any {
	inl := func() any { if ((trail == nil) && (!alTruthy(xafHasNl(hdS)))) { return xafTryEmitInlineArgs(src, args, (col + 1 + alLen(hdS)), 79, nil) }; return nil }()
	if ((!(inl == nil)) && ((col + 2 + alLen(hdS) + alLen(inl)) <= 80)) {
		return alCat("(", hdS, inl, ")")
	} else if (alEqual(hn, "if-some") || alEqual(hn, "when-some")) {
		a0It := alHead(args)
		a0S := func() any { if (xafItemTriv(a0It) == nil) { return xafTryEmitItemSingle(src, a0It, (col + 2 + alLen(hdS)), 75, true) }; return nil }()
		if ((!(a0S == nil)) && ((col + 3 + alLen(hdS) + alLen(a0S)) <= 76)) {
			restS := xafEmitLinesLoop(src, alTail(args), alWrap((col + 2)), nil)
			return xafEmitClose(alCat("(", hdS, " ", a0S, "\n", restS), trail, alWrap((col + 2)))
		} else {
			return xafEmitClose(
				alCat("(", hdS, "\n", xafEmitLinesLoop(src, args, alWrap((col + 2)), nil)),
				trail,
				alWrap((col + 2)),
			)
		}
	} else {
		pIt := alHead(args)
		eIt := alHead(alTail(args))
		pCol := (col + 2 + alLen(hdS))
		pS := func() any { if (xafItemTriv(pIt) == nil) { return xafTryEmitItemSingle(src, pIt, pCol, 80, true) }; return nil }()
		eCol := func() any { if (pS == nil) { return 0 }; return (col + 3 + alLen(hdS) + alLen(pS)) }()
		eS := func() any {
			if ((!(pS == nil)) &&
				(xafItemTriv(eIt) == nil) &&
				(alLen(xafItemEol(pIt)) == 0) &&
				(!alTruthy(xafHasTrailingLineCmt(pS)))) {
				return xafTryEmitItemSingle(src, eIt, eCol, 80, true)
			} else {
				return nil
			}
		}()
		if ((!(eS == nil)) && (alWrap((eCol + alLen(eS))) <= 80)) {
			restS := xafEmitLinesLoop(src, alTail(alTail(args)), alWrap((col + 2)), nil)
			return xafEmitClose(alCat("(", hdS, " ", pS, " ", eS, "\n", restS), trail, alWrap((col + 2)))
		} else if ((!(pS == nil)) && ((col + 3 + alLen(hdS) + alLen(pS)) <= 76)) {
			return xafEmitClose(
				alCat("(", hdS, " ", pS, "\n", xafEmitLinesLoop(src, alTail(args), alWrap((col + 2)), nil)),
				trail,
				alWrap((col + 2)),
			)
		} else {
			return xafEmitClose(
				alCat("(", hdS, "\n", xafEmitLinesLoop(src, args, alWrap((col + 2)), nil)),
				trail,
				alWrap((col + 2)),
			)
		}
	}
}

// Alpha-normalizes record default expressions inside `pat` under enclosing `rmap`, stripping non-default spans.
func xafT18DiscAlphaPat(pat any, rmap any, usedOrig any, gcnt any) (any, any, any) {
	if (!(alEq(alAt(pat, 0), alSym("list")))) {
		return xafDiscStripSpans(pat), usedOrig, gcnt
	} else {
		items := alAt(pat, 1)
		if (items == nil) {
			return xafDiscStripSpans(pat), usedOrig, gcnt
		} else {
			hn := xafSymLow(xafItemNode(alHead(items)))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xafDiscStripSpans(pat), usedOrig, gcnt
			} else if (alEqual(hn, ":") && (xafListLen(items) == 3)) {
				p2, u1, g1 := xafT18DiscAlphaPat(xafItemNode(alHead(alTail(items))), rmap, usedOrig, gcnt)
				return xafMkListNode(
					[]any{
						xafMkItem(nil, xafDiscStripSpans(xafItemNode(alHead(items))), ""),
						xafMkItem(nil, p2, ""),
						xafMkItem(nil, xafDiscStripSpans(xafItemNode(nth(2, items))), ""),
					},
					nil,
				), u1, g1
			} else if alEqual(hn, "record") {
				fs2, u1, g1 := xafT18DiscAlphaRecFpats(alTail(items), rmap, usedOrig, gcnt, nil)
				return xafMkListNode(
					alCons(xafMkItem(nil, xafDiscStripSpans(xafItemNode(alHead(items))), ""), fs2),
					nil,
				), u1, g1
			} else {
				ss2, u1, g1 := xafT18DiscAlphaPatList(alTail(items), rmap, usedOrig, gcnt, nil)
				return xafMkListNode(
					alCons(xafMkItem(nil, xafDiscStripSpans(xafItemNode(alHead(items))), ""), ss2),
					nil,
				), u1, g1
			}
		}
	}
}

// Helper alpha-normalizing `(record ...)` field sub-patterns and default expressions.
// local
func xafT18DiscAlphaRecFpats(args any, rmap any, usedOrig any, gcnt any, acc any) (any, any, any) {
	if (args == nil) {
		return reverse(acc), usedOrig, gcnt
	} else {
		nd := xafItemNode(alHead(args))
		if (!(alEq(alAt(nd, 0), alSym("list")))) {
			return xafT18DiscAlphaRecFpats(
				alTail(args),
				rmap,
				usedOrig,
				gcnt,
				alCons(xafMkItem(nil, xafDiscStripSpans(nd), ""), acc),
			)
		} else {
			xs := alAt(nd, 1)
			n := xafListLen(xs)
			if ((n == 2) && (!alTruthy(xafT18OptKwP(xafItemNode(alHead(alTail(xs))))))) {
				p2, u1, g1 := xafT18DiscAlphaPat(xafItemNode(alHead(alTail(xs))), rmap, usedOrig, gcnt)
				return xafT18DiscAlphaRecFpats(
					alTail(args),
					rmap,
					u1,
					g1,
					alCons(xafMkItem(
						nil,
						xafMkListNode(
							[]any{xafMkItem(nil, xafDiscStripSpans(xafItemNode(alHead(xs))), ""), xafMkItem(nil, p2, "")},
							nil,
						),
						"",
					), acc),
				)
			} else if ((n == 3) && alTruthy(xafT18OptKwP(xafItemNode(alHead(alTail(xs)))))) {
				p2, u1, g1 := xafT18DiscAlphaPat(xafItemNode(nth(2, xs)), rmap, usedOrig, gcnt)
				return xafT18DiscAlphaRecFpats(
					alTail(args),
					rmap,
					u1,
					g1,
					alCons(xafMkItem(
						nil,
						xafMkListNode(
							[]any{
								xafMkItem(nil, xafDiscStripSpans(xafItemNode(alHead(xs))), ""),
								xafMkItem(nil, xafDiscStripSpans(xafItemNode(alHead(alTail(xs)))), ""),
								xafMkItem(nil, p2, ""),
							},
							nil,
						),
						"",
					), acc),
				)
			} else if ((n == 4) && alTruthy(xafT18OptKwP(xafItemNode(alHead(alTail(xs)))))) {
				d2, u1, g1 := xafDiscAlphaNode(xafItemNode(nth(3, xs)), rmap, usedOrig, gcnt)
				return xafT18DiscAlphaRecFpats(
					alTail(args),
					rmap,
					u1,
					g1,
					alCons(xafMkItem(
						nil,
						xafMkListNode(
							[]any{
								xafMkItem(nil, xafDiscStripSpans(xafItemNode(alHead(xs))), ""),
								xafMkItem(nil, xafDiscStripSpans(xafItemNode(alHead(alTail(xs)))), ""),
								xafMkItem(nil, xafDiscStripSpans(xafItemNode(nth(2, xs))), ""),
								xafMkItem(nil, d2, ""),
							},
							nil,
						),
						"",
					), acc),
				)
			} else {
				return xafT18DiscAlphaRecFpats(
					alTail(args),
					rmap,
					usedOrig,
					gcnt,
					alCons(xafMkItem(nil, xafDiscStripSpans(nd), ""), acc),
				)
			}
		}
	}
}

// Helper mapping `xaf-t18-disc-alpha-pat` over a sub-pattern item list.
// local
func xafT18DiscAlphaPatList(xs any, rmap any, usedOrig any, gcnt any, acc any) (any, any, any) {
	if (xs == nil) {
		return reverse(acc), usedOrig, gcnt
	} else {
		p2, u1, g1 := xafT18DiscAlphaPat(xafItemNode(alHead(xs)), rmap, usedOrig, gcnt)
		return xafT18DiscAlphaPatList(alTail(xs), rmap, u1, g1, alCons(xafMkItem(nil, p2, ""), acc))
	}
}

// Collects default-expression CST items inside `pat-nd` for discovery DFS pushing under enclosing `bound`.
func xafT18PatDfltItems(patNd any, acc any) any {
	if (!(alEq(alAt(patNd, 0), alSym("list")))) {
		return acc
	} else {
		items := alAt(patNd, 1)
		if (items == nil) {
			return acc
		} else {
			hn := xafSymLow(xafItemNode(alHead(items)))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return acc
			} else if (alEqual(hn, ":") && (xafListLen(items) == 3)) {
				return xafT18PatDfltItems(xafItemNode(alHead(alTail(items))), acc)
			} else if alEqual(hn, "record") {
				return xafT18RecDfltItems(alTail(items), acc)
			} else {
				return xafT18PatListDfltItems(alTail(items), acc)
			}
		}
	}
}

// Helper collecting default-expression items from `(record ...)` fields.
// local
func xafT18RecDfltItems(args any, acc any) any {
	if (args == nil) {
		return acc
	} else {
		nd := xafItemNode(alHead(args))
		return xafT18RecDfltItems(
			alTail(args),
			func() any {
				if (!(alEq(alAt(nd, 0), alSym("list")))) {
					return acc
				} else {
					xs := alAt(nd, 1)
					n := xafListLen(xs)
					if ((n == 2) && (!alTruthy(xafT18OptKwP(xafItemNode(alHead(alTail(xs))))))) {
						return xafT18PatDfltItems(xafItemNode(alHead(alTail(xs))), acc)
					} else if ((n == 3) && alTruthy(xafT18OptKwP(xafItemNode(alHead(alTail(xs)))))) {
						return xafT18PatDfltItems(xafItemNode(nth(2, xs)), acc)
					} else if ((n == 4) && alTruthy(xafT18OptKwP(xafItemNode(alHead(alTail(xs)))))) {
						return alCons(nth(3, xs), acc)
					} else {
						return acc
					}
				}
			}(),
		)
	}
}

// Helper collecting default-expression items across sub-patterns.
// local
func xafT18PatListDfltItems(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xafT18PatListDfltItems(alTail(xs), xafT18PatDfltItems(xafItemNode(alHead(xs)), acc))
	}
}

// Extracts template holes from record default expressions inside `tpat`/`npat` under enclosing `cur-b`.
func xafT18DiscExtractPat(tpat any, npat any, gsMap any, curB any, hmap any) (any, any) {
	tds := reverse(xafT18PatDfltItems(tpat, nil))
	nds := reverse(xafT18PatDfltItems(npat, nil))
	if (!(xafListLen(tds) == xafListLen(nds))) {
		return nil, nil
	} else {
		return xafDiscExtractItems(tds, nds, gsMap, curB, hmap)
	}
}

// Alpha-normalizes `if-some`/`when-some`/`if-match`/`when-match` in `xaf-disc-alpha-node`.
func xafT18DiscAlphaForm(hn string, items any, rmap any, usedOrig any, gcnt any) any {
	n := xafListLen(items)
	hdIt := xafMkItem(nil, xafDiscStripSpans(xafItemNode(alHead(items))), "")
	if ((alEqual(hn, "if-some") || alEqual(hn, "when-some")) &&
		(n >= 3) &&
		alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
		isIf := alEqual(hn, "if-some")
		bxs := alAt(xafItemNode(alHead(alTail(items))), 1)
		isSingle := alAnd(
			pairp(bxs),
			func() any {
				return alAnd(xafIsSymNode(xafItemNode(alHead(bxs))), func() any { return (xafListLen(bxs) == 2) })
			},
		)
		normBxs := func() any { if alTruthy(isSingle) { return []any{alHead(alTail(items))} }; return bxs }()
		b2, r2, u1, g1 := xafDiscAlphaLetBnds(normBxs, rmap, rmap, usedOrig, gcnt, true, nil)
		bItem := func() any { if alTruthy(isSingle) { return alHead(b2) }; return xafMkItem(nil, xafMkListNode(b2, nil), "") }()
		if (alTruthy(isIf) && (n == 4)) {
			t2, u2, g2 := xafDiscAlphaNode(xafItemNode(nth(2, items)), r2, u1, g1)
			e2, u3, g3 := xafDiscAlphaNode(xafItemNode(nth(3, items)), rmap, u2, g2)
			return alValues(xafMkListNode([]any{hdIt, bItem, xafMkItem(nil, t2, ""), xafMkItem(nil, e2, "")}, nil), u3, g3)
		} else {
			bd2, u2, g2 := xafDiscAlphaItems(alTail(alTail(items)), r2, u1, g1, nil)
			return alValues(xafMkListNode(alCons(hdIt, alCons(bItem, bd2)), nil), u2, g2)
		}
	} else if ((alEqual(hn, "if-match") || alEqual(hn, "when-match")) && (n >= 4)) {
		isIf := alEqual(hn, "if-match")
		pat := xafItemNode(alHead(alTail(items)))
		rmap2 := xafDiscDelPatVars(pat, rmap)
		p2, u0, g0 := xafT18DiscAlphaPat(pat, rmap, usedOrig, gcnt)
		s2, u1, g1 := xafDiscAlphaNode(xafItemNode(nth(2, items)), rmap, u0, g0)
		if (alTruthy(isIf) && (n == 5)) {
			t2, u2, g2 := xafDiscAlphaNode(xafItemNode(nth(3, items)), rmap2, u1, g1)
			el2, u3, g3 := xafDiscAlphaNode(xafItemNode(nth(4, items)), rmap, u2, g2)
			return alValues(xafMkListNode(
				[]any{
					hdIt,
					xafMkItem(nil, p2, ""),
					xafMkItem(nil, s2, ""),
					xafMkItem(nil, t2, ""),
					xafMkItem(nil, el2, ""),
				},
				nil,
			), u3, g3)
		} else {
			bd2, u2, g2 := xafDiscAlphaItems(alTail(alTail(alTail(items))), rmap2, u1, g1, nil)
			return alValues(xafMkListNode(
				alCons(hdIt, alCons(xafMkItem(nil, p2, ""), alCons(xafMkItem(nil, s2, ""), bd2))),
				nil,
			), u2, g2)
		}
	} else {
		xs2, u1, g1 := xafDiscAlphaItems(items, rmap, usedOrig, gcnt, nil)
		return alValues(xafMkListNode(xs2, nil), u1, g1)
	}
}

// Pushes discovery DFS frames for `if-some`/`when-some`/`if-match`/`when-match` with exact binder scoping.
func xafT18DiscPushForm(hn string, items any, bound any, fctx any, rem1 any) any {
	n := xafListLen(items)
	if ((alEqual(hn, "if-some") || alEqual(hn, "when-some")) &&
		(n >= 3) &&
		alEq(alAt(xafItemNode(alHead(alTail(items))), 0), alSym("list"))) {
		isIf := alEqual(hn, "if-some")
		bxs := alAt(xafItemNode(alHead(alTail(items))), 1)
		isSingle := alAnd(
			pairp(bxs),
			func() any {
				return alAnd(xafIsSymNode(xafItemNode(alHead(bxs))), func() any { return (xafListLen(bxs) == 2) })
			},
		)
		normBxs := func() any { if alTruthy(isSingle) { return []any{alHead(alTail(items))} }; return bxs }()
		rhsPairs, nb := xafDiscPrepLetBnds(normBxs, bound, bound, true, nil)
		s0 := func() any { if (alTruthy(isIf) && (n == 4)) { return alCons([]any{alSym("enter"), xafItemNode(nth(3, items)), bound, fctx}, rem1) }; return rem1 }()
		s1 := func() any { if (alTruthy(isIf) && (n == 4)) { return alCons([]any{alSym("enter"), xafItemNode(nth(2, items)), nb, fctx}, s0) }; return xafDiscPushItems(alTail(alTail(items)), nb, fctx, s0) }()
		return xafDiscPushPairsRev(reverse(rhsPairs), fctx, s1)
	} else if ((alEqual(hn, "if-match") || alEqual(hn, "when-match")) && (n >= 4)) {
		isIf := alEqual(hn, "if-match")
		patNd := xafItemNode(alHead(alTail(items)))
		b1 := xafBindPatSpecials(patNd, bound)
		b2 := xafBindPatVars(patNd, b1)
		dflts := reverse(xafT18PatDfltItems(patNd, nil))
		s0 := func() any { if (alTruthy(isIf) && (n == 5)) { return alCons([]any{alSym("enter"), xafItemNode(nth(4, items)), bound, fctx}, rem1) }; return rem1 }()
		__th_1 := func() any { if (alTruthy(isIf) && (n == 5)) { return alCons([]any{alSym("enter"), xafItemNode(nth(3, items)), b2, fctx}, s0) }; return xafDiscPushItems(alTail(alTail(alTail(items))), b2, fctx, s0) }()
		__th_2 := xafDiscPushItems(dflts, bound, fctx, __th_1)
		return alCons([]any{alSym("enter"), xafItemNode(nth(2, items)), bound, fctx}, __th_2)
	} else {
		return xafDiscPushItems(alTail(items), bound, fctx, rem1)
	}
}

// Extracts template holes for `if-some`/`when-some`/`if-match`/`when-match` in `xaf-disc-extract-holes`.
func xafT18DiscExtractForm(thn string, tits any, nits any, gsMap any, curB any, hmap any) any {
	n := xafListLen(tits)
	if ((alEqual(thn, "if-some") || alEqual(thn, "when-some")) &&
		(n >= 3) &&
		alEq(alAt(xafItemNode(alHead(alTail(tits))), 0), alSym("list")) &&
		alEq(alAt(xafItemNode(alHead(alTail(nits))), 0), alSym("list"))) {
		isIf := alEqual(thn, "if-some")
		tbxs := alAt(xafItemNode(alHead(alTail(tits))), 1)
		nbxs := alAt(xafItemNode(alHead(alTail(nits))), 1)
		isSingle := alAnd(
			pairp(nbxs),
			func() any {
				return alAnd(xafIsSymNode(xafItemNode(alHead(nbxs))), func() any { return (xafListLen(nbxs) == 2) })
			},
		)
		tn := func() any { if alTruthy(isSingle) { return []any{alHead(alTail(tits))} }; return tbxs }()
		nn := func() any { if alTruthy(isSingle) { return []any{alHead(alTail(nits))} }; return nbxs }()
		okb, hm1, gs2, b2 := xafDiscExtractLetBnds(tn, nn, gsMap, curB, curB, true, gsMap, hmap)
		if (okb == nil) {
			return alValues(nil, nil)
		} else if (alTruthy(isIf) && (n == 4)) {
			okt, hm2 := xafDiscExtractHoles(xafItemNode(nth(2, tits)), xafItemNode(nth(2, nits)), gs2, b2, hm1)
			if (okt == nil) {
				return alValues(nil, nil)
			} else {
				return xafDiscExtractHoles(xafItemNode(nth(3, tits)), xafItemNode(nth(3, nits)), gsMap, curB, hm2)
			}
		} else {
			return xafDiscExtractItems(alTail(alTail(tits)), alTail(alTail(nits)), gs2, b2, hm1)
		}
	} else if ((alEqual(thn, "if-match") || alEqual(thn, "when-match")) && (n >= 4)) {
		isIf := alEqual(thn, "if-match")
		tpat := xafItemNode(alHead(alTail(tits)))
		npat := xafItemNode(alHead(alTail(nits)))
		b2 := xafBindPatVars(npat, curB)
		okp, hm0 := xafT18DiscExtractPat(tpat, npat, gsMap, curB, hmap)
		if (okp == nil) {
			return alValues(nil, nil)
		} else {
			oks, hm1 := xafDiscExtractHoles(xafItemNode(nth(2, tits)), xafItemNode(nth(2, nits)), gsMap, curB, hm0)
			if (oks == nil) {
				return alValues(nil, nil)
			} else if (alTruthy(isIf) && (n == 5)) {
				okt, hm2 := xafDiscExtractHoles(xafItemNode(nth(3, tits)), xafItemNode(nth(3, nits)), gsMap, b2, hm1)
				if (okt == nil) {
					return alValues(nil, nil)
				} else {
					return xafDiscExtractHoles(xafItemNode(nth(4, tits)), xafItemNode(nth(4, nits)), gsMap, curB, hm2)
				}
			} else {
				return xafDiscExtractItems(alTail(alTail(alTail(tits))), alTail(alTail(alTail(nits))), gsMap, b2, hm1)
			}
		}
	} else {
		return xafDiscExtractItems(tits, nits, gsMap, curB, hmap)
	}
}

// Self-test part 1: record patterns (inline when <= 88 cols, wrapped one field per line when long),
// `(: p T)` kept on one line, and idempotence on Contract Section 7 examples.
// local
// !caps: (!io !fs !exec)
func xafStT18Patterns() any {
	all := []any{true, true, true, true, nil, nil}
	return xafAllPass(
		xafStUnchanged(
			"t18-contract-examples-idempotent",
			alCat("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n", "(def route ((q Req)) -> i64\n", "  (match q\n", "    ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))\n", "    ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n", "(def describe (v)\n", "  (match v\n", "    (nil 0)\n", "    ((: n i64) n)\n", "    ((: s str) (len s))\n", "    ((record (:path p) &open) (len p))))\n"),
			all,
		),
		xafStCase(
			"t18-long-record-pattern-wraps-one-per-line",
			alCat("(def handle (req)\n", "  (match req\n", "    ((record (:method \"POST\") (:path p) (:host) (:timeout :opt tmo 5000) (:retries :opt r 3) &open)\n", "     (list p host tmo r))))\n"),
			alCat("(def handle (req)\n", "  (match req\n", "    ((record\n", "       (:method \"POST\")\n", "       (:path p)\n", "       (:host)\n", "       (:timeout :opt tmo 5000)\n", "       (:retries :opt r 3)\n", "       &open)\n", "      (list p host tmo r))))\n"),
			all,
		),
		xafStCase(
			"t18-type-pattern-joins-one-line",
			alCat("(def classify (v)\n", "  (match v\n", "    ((:\n", "       n\n", "       i64)\n", "     n)))\n"),
			alCat("(def classify (v)\n", "  (match v\n", "    ((: n i64) n)))\n"),
			all,
		),
		xafStCase(
			"t18-record-default-formatted-as-expr",
			alCat("(def dflt-fmt (v a b c)\n", "  (match v\n", "    ((record (:a x) (:b :opt y (and (and a b) c))) (list x y))))\n"),
			alCat("(def dflt-fmt (v a b c)\n", "  (match v\n", "    ((record (:a x) (:b :opt y (and a b c))) (list x y))))\n"),
			all,
		),
		xafStCase(
			"t18-long-if-some-and-if-match-wrap",
			alCat("(def long-forms (v a b)\n", "  (if-some ((first-val (compute-first a)) (second-val (compute-second first-val b))) (combine first-val second-val) (fallback-value a b))\n", "  (if-match (record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) v (+ (len p) tmo) -1))\n"),
			alCat("(def long-forms (v a b)\n", "  (if-some\n", "    ((first-val (compute-first a)) (second-val (compute-second first-val b)))\n", "    (combine first-val second-val)\n", "    (fallback-value a b))\n", "  (if-match (record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) v\n", "    (+ (len p) tmo)\n", "    -1))\n"),
			all,
		),
	)
}

// Boolean self-test assertion printing PASS/FAIL like `xaf-st-case`.
// local
// !caps: !io
func xafStT18Bool(name string, ok bool, msg string) bool {
	if alTruthy(ok) {
		print(alCat("  [PASS] ", name))
		return true
	} else {
		print(alCat("  [FAIL] ", name, ": ", msg))
		return nil
	}
}

// Self-test part 2: if-some, when-some, if-match, when-match formatting, ->> bad heads, and discovery binders.
// local
// !caps: (!io !fs !exec)
func xafStT18FormsAndDiscovery() any {
	all := []any{true, true, true, true, nil, nil}
	return xafAllPass(
		xafStUnchanged(
			"t18-binding-forms-inline-and-multiline",
			alCat("(def g (v)\n", "  (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n", "(def h (a b)\n", "  (if-some ((x a) (y (+ x b))) (list x y) 'none))\n", "(def w1 (a)\n", "  (when-some (x a)\n", "    (print x)\n", "    (+ x 1)))\n", "(def w2 (v)\n", "  (when-match (record (:host) &open) v\n", "    (print host)\n", "    (len host)))\n"),
			all,
		),
		xafStT18Bool(
			"t18-thread-bad-heads-include-four-forms",
			alAnd(
				xafThreadBadHeadP("if-some"),
				func() any {
					return alAnd(
						xafThreadBadHeadP("when-some"),
						func() any {
							return alAnd(xafThreadBadHeadP("if-match"), func() any { return xafThreadBadHeadP("when-match") })
						},
					)
				},
			),
			"if-some/when-some/if-match/when-match rejected as ->> heads",
		),
		xafStT18Bool(
			"t18-binder-discovery-puns-types-defaults",
			func() any {
				_, its1, _ := xafParseCst("(record (:host) (:port p) (:tmo :opt tmo (+ z 1)) &open)")
				_, its2, _ := xafParseCst("(: x (or i64 str))")
				pnd := xafItemNode(alHead(its1))
				b := xafBindPatVars(pnd, map[any]any{})
				pnd2 := xafItemNode(alHead(its2))
				b2 := xafBindPatVars(pnd2, map[any]any{})
				dflts := xafT18PatDfltItems(pnd, nil)
				return (alHas(b, "host") &&
					alHas(b, "p") &&
					alHas(b, "tmo") &&
					(!(alHas(b, ":host"))) &&
					(!(alHas(b, "z"))) &&
					(!(alHas(b, "&open"))) &&
					alHas(b2, "x") &&
					(!(alHas(b2, "i64"))) &&
					(!(alHas(b2, "str"))) &&
					(!(alHas(b2, "or"))) &&
					(xafListLen(dflts) == 1))
			}(),
			"record puns/binders discovered, types/keys/defaults excluded, default item found",
		),
		xafStUnchanged(
			"t18-pun-shadows-and-or-no-bogus-flatten",
			alCat("(def f (v)\n", "  (match v\n", "    ((record (:and)) (and (and 1 2) 3))))\n"),
			all,
		),
		xafStUnchanged(
			"t18-fold-record-pun-shadows-import-blocked",
			alCat("(module foo (export bar) (def bar () -> i64 999))\n", "(import foo)\n", "(defmacro match-bar (x b)\n", "  `(match ,x\n", "     ((record (:bar)) ,b)))\n", "(def main (r)\n", "  (match r\n", "    ((record (:bar)) (+ bar 1))))\n"),
			[]any{true, true, true, true, true, nil},
		),
		xafStCmtOk(
			"t18-if-when-match-pattern-eol-comment-preserved",
			alCat("(def f1 ((v any)) -> i64\n", "  (if-match (Some x) ; pattern comment\n", "    v\n", "    (let ((a 1)) (let ((b 2)) (+ x a b)))\n", "    0))\n", "(def f2 ((v any)) -> i64\n", "  (when-match (Some x) ; pattern comment\n", "    v\n", "    (let ((a 1)) (let ((b 2)) (+ x a b)))\n", "    99))\n"),
			all,
		),
		xafStT18Bool(
			"t18-disc-alpha-default-uses-outer-binder",
			func() any {
				_, its, _ := xafParseCst("(let ((a 1)) (match v ((record (:a) (:b :opt b (+ a 1))) (+ a b))))")
				nd := xafItemNode(alHead(its))
				an := xafDiscAlphaNorm(nd, nil)
				out := xafEmitNode("", an, 0)
				return ((!(alEqual(out, ""))) &&
					(stringFind(out, "(:b :opt b (+ v0# 1))", 0) >= 0) &&
					(stringFind(out, "(+ a b)", 0) >= 0))
			}(),
			"default (+ a 1) renames outer a -> v0# while body (+ a b) keeps pun-shadowed a",
		),
	)
}

// Master Wave-T18 self-test entry point called from `xaf-run-self-test`.
// !caps: (!io !fs !exec)
func xafRunWaveT18SelfTests() any {
	return xafAllPass(xafStT18Patterns(), xafStT18FormsAndDiscovery())
}

