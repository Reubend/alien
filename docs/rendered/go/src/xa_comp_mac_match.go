// [Alien pure view (go) | 162 fns, 0 structs | 0 effectful]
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

// Wraps multiple forms in `progn`, returning `nil` or the single form directly when no wrapper is needed.
func xaMacMkProgn(xs any) any {
	if (xs == nil) {
		return nil
	} else if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return alCons(alSym("progn"), xs)
	}
}

// Right-folds a reversed list of test expressions into nested binary `(and ...)` forms.
func xaMacMkAndLoop(rxs any, acc any) any {
	if (rxs == nil) {
		return acc
	} else {
		return xaMacMkAndLoop(alTail(rxs), []any{alSym("and"), alHead(rxs), acc})
	}
}

// Conjoins pattern test expressions into nested `and` forms (`t` when empty).
func xaMacMkAnd(xs any) any {
	if (xs == nil) {
		return true
	} else if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		rxs := reverse(xs)
		return xaMacMkAndLoop(alTail(rxs), alHead(rxs))
	}
}

// Checks whether any disjunct is constant `t` so `xa-mac-mk-or` can collapse the whole disjunction to `t`.
func xaMacHasTrueP(xs any) any {
	if (xs == nil) {
		return nil
	} else if alEq(alHead(xs), true) {
		return true
	} else {
		return xaMacHasTrueP(alTail(xs))
	}
}

// Right-folds a reversed list of test expressions into nested binary `(or ...)` forms.
func xaMacMkOrLoop(rxs any, acc any) any {
	if (rxs == nil) {
		return acc
	} else {
		return xaMacMkOrLoop(alTail(rxs), []any{alSym("or"), alHead(rxs), acc})
	}
}

// Disjoins pattern test expressions into nested `or` forms, collapsing to `t` if any branch is trivially true.
func xaMacMkOr(xs any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(xaMacHasTrueP(xs)) {
		return true
	} else if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		rxs := reverse(xs)
		return xaMacMkOrLoop(alTail(rxs), alHead(rxs))
	}
}

// Right-folds reversed `(list ...)` pattern elements into nested `(cons ... nil)` patterns.
func xaMacDesugarListLoop(rpats any, acc any) any {
	if (rpats == nil) {
		return acc
	} else {
		return xaMacDesugarListLoop(alTail(rpats), []any{alSym("cons"), alHead(rpats), acc})
	}
}

// Lowers a `(list p1 ... pn)` match pattern into nested `cons` patterns.
func xaMacDesugarList(pats any) any {
	return xaMacDesugarListLoop(reverse(pats), nil)
}

// Tests whether a pattern atom is a binding variable (excluding wildcard `_` and literals `nil`, `t`); `else`
// binds like any name, only a bare top-level `else` clause head is a catch-all (`xa-mac-norm-top-else`).
func xaMacPatIsVarP(pat any) any {
	if (symbolp(pat) == nil) {
		return nil
	} else {
		nm := stringDowncase(alStr(pat))
		return ((!(alEqual(nm, "_"))) && (!(alEqual(nm, "nil"))) && (!(alEqual(nm, "t"))))
	}
}

// Explicit-stack walk testing whether a pattern contains any binding variables outside quoted literals.
func xaMacPatHasVarsLoop(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		p := alHead(stk)
		rem := alTail(stk)
		if alTruthy(xaMacPatIsVarP(p)) {
			return true
		} else if (pairp(p) == nil) {
			return xaMacPatHasVarsLoop(rem)
		} else {
			hd := alHead(p)
			if (symbolp(hd) &&
				(alEqual(stringDowncase(alStr(hd)), "quote") || alEqual(alStr(hd), "__xa_vec_lit"))) {
				return xaMacPatHasVarsLoop(rem)
			} else {
				return xaMacPatHasVarsLoop(xaRevPrepend(alTail(p), rem))
			}
		}
	}
}

// Predicate reporting whether a match pattern binds at least one variable.
func xaMacPatHasVarsP(pat any) any {
	return xaMacPatHasVarsLoop([]any{pat})
}

// The user-form preflight reserves __xa_ binders before match expansion.
// Generated tests and projections can therefore call __xa_b_ aliases directly.
// Pairs each vector, struct, or ADT subpattern with its `__xa_b_vec-ref` projection expression.
func xaMacPtVecItems(args any, vs any, idx any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		return xaMacPtVecItems(
			alTail(args),
			vs,
			(idx + 1),
			alCons(alCons(alHead(args), []any{alSym("__xa_b_vec-ref"), vs, idx}), acc),
		)
	}
}

// Pairs every alternative of an `or`-pattern with the same scrutinee symbol for test compilation.
func xaMacPtOrItems(args any, vs any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		return xaMacPtOrItems(alTail(args), vs, alCons(alCons(alHead(args), vs), acc))
	}
}

// Emits the tightest equality test (`__xa_b_null`, `__xa_b_eq` for symbols/fixnums, else `__xa_b_equal`)
// for a quote pattern.
func xaMacPtQuote(pat any, qv any, vexpr any) any {
	if (qv == nil) {
		return []any{alSym("__xa_b_null"), vexpr}
	} else if (symbolp(qv) || (numberp(qv) && alTruthy(xaFixnumFits(qv)))) {
		return []any{alSym("__xa_b_eq"), vexpr, pat}
	} else {
		return []any{alSym("__xa_b_equal"), vexpr, pat}
	}
}

// Explicit-stack continuation compiler lowering a `match` pattern to a boolean predicate over a scrutinee.
func xaMacPtEval(pat any, vexpr any, allowAdt any, kstk any, stbl any, gid any) any {
	if (pat == nil) {
		return xaMacPtCont([]any{alSym("__xa_b_null"), vexpr}, allowAdt, kstk, stbl, gid)
	} else if alEq(pat, true) {
		return xaMacPtCont(
			[]any{alSym("__xa_b_eq"), vexpr, []any{alSym("quote"), true}},
			allowAdt,
			kstk,
			stbl,
			gid,
		)
	} else if numberp(pat) {
		if alTruthy(xaFixnumFits(pat)) {
			return xaMacPtCont([]any{alSym("__xa_b_eq"), vexpr, pat}, allowAdt, kstk, stbl, gid)
		} else {
			return xaMacPtCont([]any{alSym("__xa_b_equal"), vexpr, pat}, allowAdt, kstk, stbl, gid)
		}
	} else if stringp(pat) {
		return xaMacPtCont([]any{alSym("__xa_b_equal"), vexpr, pat}, allowAdt, kstk, stbl, gid)
	} else if symbolp(pat) {
		nm := stringDowncase(alStr(pat))
		if alEqual(nm, "nil") {
			return xaMacPtCont([]any{alSym("__xa_b_null"), vexpr}, allowAdt, kstk, stbl, gid)
		} else if alEqual(nm, "t") {
			return xaMacPtCont(
				[]any{alSym("__xa_b_eq"), vexpr, []any{alSym("quote"), true}},
				allowAdt,
				kstk,
				stbl,
				gid,
			)
		} else {
			vhit := func() any { if alTruthy(allowAdt) { return xaAvlGet(alCat("__data_var:", nm), stbl) }; return nil }()
			if (vhit == nil) {
				return xaMacPtCont(true, allowAdt, kstk, stbl, gid)
			} else {
				vrec := alTail(vhit)
				nf := xaListLen(nth(3, vrec))
				if (!(alEqual(nf, 0))) {
					panic(alCat("Match error: variant ", alCat(nm, alCat(" expects ", alCat(alStr(nf), " fields, got 0")))))
				} else {
					tagk := nth(2, vrec)
					if symbolp(vexpr) {
						return xaMacPtCont(
							[]any{
								alSym("and"),
								[]any{alSym("__xa_b_vecp"), vexpr},
								[]any{
									alSym("and"),
									[]any{alSym("__xa_b_fx="), []any{alSym("__xa_b_vec-len"), vexpr}, 1},
									[]any{alSym("__xa_b_eq"), []any{alSym("__xa_b_vec-ref"), vexpr, 0}, tagk},
								},
							},
							allowAdt,
							kstk,
							stbl,
							gid,
						)
					} else {
						gp := xaMacGensym(gid)
						vs := alHead(gp)
						gid1 := alTail(gp)
						hdr := []any{
							alSym("and"),
							[]any{alSym("__xa_b_vecp"), vs},
							[]any{
								alSym("and"),
								[]any{alSym("__xa_b_fx="), []any{alSym("__xa_b_vec-len"), vs}, 1},
								[]any{alSym("__xa_b_eq"), []any{alSym("__xa_b_vec-ref"), vs, 0}, tagk},
							},
						}
						return xaMacPtCont(hdr, allowAdt, alCons([]any{2, vs, vexpr}, kstk), stbl, gid1)
					}
				}
			}
		}
	} else if (pairp(pat) == nil) {
		return xaMacPtCont([]any{alSym("__xa_b_equal"), vexpr, pat}, allowAdt, kstk, stbl, gid)
	} else {
		hd := alHead(pat)
		args := alTail(pat)
		if (symbolp(hd) == nil) {
			panic("match: invalid pattern")
		} else {
			hn := stringDowncase(alStr(hd))
			if alEqual(hn, "quote") {
				if (pairp(args) && (alTail(args) == nil)) {
					return xaMacPtCont(xaMacPtQuote(pat, alHead(args), vexpr), allowAdt, kstk, stbl, gid)
				} else {
					panic("Match error: quote pattern expects 1 argument")
				}
			} else if alEqual(hn, "__xa_vec_lit") {
				return xaMacPtCont([]any{alSym("__xa_b_equal"), vexpr, pat}, allowAdt, kstk, stbl, gid)
			} else if alEqual(hn, "list") {
				return xaMacPtEval(xaMacDesugarList(args), vexpr, allowAdt, kstk, stbl, gid)
			} else {
				return xaMacPtCompound(hn, args, vexpr, allowAdt, kstk, stbl, gid)
			}
		}
	}
}

// Hoists a non-symbol scrutinee into a fresh gensym before compiling compound pattern tests so it evaluates once.
func xaMacPtCompound(hn any, args any, vexpr any, allowAdt any, kstk any, stbl any, gid any) any {
	if symbolp(vexpr) {
		return xaMacPtCompoundSym(hn, args, vexpr, allowAdt, kstk, stbl, gid)
	} else {
		gp := xaMacGensym(gid)
		vs := alHead(gp)
		gid1 := alTail(gp)
		return xaMacPtCompoundSym(hn, args, vs, allowAdt, alCons([]any{2, vs, vexpr}, kstk), stbl, gid1)
	}
}

// Compiles structural predicates for `cons`, `vec`, `or`, struct, and ADT variant patterns with arity checking.
func xaMacPtCompoundSym(hn any, args any, vs any, allowAdt any, kstk any, stbl any, gid any) any {
	if alEqual(hn, "cons") {
		if (!(alEqual(xaListLen(args), 2))) {
			panic("match: cons pattern expects 2 args")
		} else {
			p1 := alHead(args)
			p2 := nth(1, args)
			fr := []any{
				0,
				[]any{[]any{alSym("__xa_b_pairp"), vs}},
				[]any{alCons(p2, []any{alSym("__xa_b_cdr"), vs})},
			}
			return xaMacPtEval(p1, []any{alSym("__xa_b_car"), vs}, allowAdt, alCons(fr, kstk), stbl, gid)
		}
	} else if alEqual(hn, "vec") {
		k := xaListLen(args)
		hdr := []any{
			alSym("and"),
			[]any{alSym("__xa_b_vecp"), vs},
			[]any{alSym("__xa_b_fx="), []any{alSym("__xa_b_vec-len"), vs}, k},
		}
		if (args == nil) {
			return xaMacPtCont(hdr, allowAdt, kstk, stbl, gid)
		} else {
			items := xaMacPtVecItems(args, vs, 0, nil)
			fr := []any{0, []any{hdr}, alTail(items)}
			return xaMacPtEval(alHead(alHead(items)), alTail(alHead(items)), allowAdt, alCons(fr, kstk), stbl, gid)
		}
	} else if alEqual(hn, "or") {
		if (args == nil) {
			return xaMacPtCont(nil, allowAdt, kstk, stbl, gid)
		} else {
			items := xaMacPtOrItems(args, vs, nil)
			fr := []any{1, nil, alTail(items)}
			return xaMacPtEval(alHead(alHead(items)), alTail(alHead(items)), allowAdt, alCons(fr, kstk), stbl, gid)
		}
	} else {
		shit := xaAvlGet(stringDowncase(hn), stbl)
		if (shit == nil) {
			vhit := xaAvlGet(alCat("__data_var:", stringDowncase(hn)), stbl)
			if (vhit == nil) {
				panic(alCat("match: unknown pattern head: ", hn))
			} else {
				vrec := alTail(vhit)
				tagk := nth(2, vrec)
				nf := xaListLen(nth(3, vrec))
				if (!(alEqual(xaListLen(args), nf))) {
					panic(alCat("Match error: variant ", alCat(stringDowncase(hn), alCat(" expects ", alCat(alStr(nf), alCat(" fields, got ", alStr(xaListLen(args))))))))
				} else {
					hdr := []any{
						alSym("and"),
						[]any{alSym("__xa_plain_vec_p"), vs},
						[]any{
							alSym("and"),
							[]any{alSym("__xa_b_fx="), []any{alSym("__xa_b_vec-len"), vs}, (nf + 1)},
							[]any{alSym("__xa_b_eq"), []any{alSym("__xa_b_vec-ref"), vs, 0}, tagk},
						},
					}
					if (args == nil) {
						return xaMacPtCont(hdr, allowAdt, kstk, stbl, gid)
					} else {
						items := xaMacPtVecItems(args, vs, 1, nil)
						fr := []any{0, []any{hdr}, alTail(items)}
						return xaMacPtEval(alHead(alHead(items)), alTail(alHead(items)), allowAdt, alCons(fr, kstk), stbl, gid)
					}
				}
			}
		} else {
			tag := alHead(alTail(shit))
			nf := alTail(alTail(shit))
			rhit := xaAvlGet(alCat("__struct_raw:", stringDowncase(hn)), stbl)
			rk := func() any { if (rhit == nil) { return nil }; return alTail(rhit) }()
			if (!(alEqual(xaListLen(args), nf))) {
				panic(alCat("match: wrong arity for struct ", hn))
			} else {
				hdr := func() any {
					if alEq(rk, alSym("f64")) {
						return []any{alSym("__xa_raw_f64_struct_p"), vs, nf, []any{alSym("quote"), tag}}
					} else if alEq(rk, alSym("i64")) {
						return []any{alSym("__xa_raw_i64_struct_p"), vs, nf, []any{alSym("quote"), tag}}
					} else {
						return []any{
							alSym("and"),
							[]any{alSym("__xa_plain_vec_p"), vs},
							[]any{
								alSym("and"),
								[]any{alSym("__xa_b_fx="), []any{alSym("__xa_b_vec-len"), vs}, (nf + 1)},
								[]any{alSym("__xa_b_eq"), []any{alSym("__xa_b_vec-ref"), vs, 0}, []any{alSym("quote"), tag}},
							},
						}
					}
				}()
				if (args == nil) {
					return xaMacPtCont(hdr, allowAdt, kstk, stbl, gid)
				} else {
					items := xaMacPtVecItems(args, vs, 1, nil)
					fr := []any{0, []any{hdr}, alTail(items)}
					return xaMacPtEval(alHead(alHead(items)), alTail(alHead(items)), allowAdt, alCons(fr, kstk), stbl, gid)
				}
			}
		}
	}
}

// Continuation handler for `xa-mac-pt-eval` combining tests with `and`, `or`, or hoisted scrutinee `let` bindings.
func xaMacPtCont(val any, allowAdt any, kstk any, stbl any, gid any) any {
	if (kstk == nil) {
		return alCons(val, gid)
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			done := nth(1, fr)
			todo := nth(2, fr)
			ndone := func() any { if alEq(val, true) { return done }; return alCons(val, done) }()
			if (todo == nil) {
				return xaMacPtCont(xaMacMkAnd(reverse(ndone)), allowAdt, rem, stbl, gid)
			} else {
				nxt := alHead(todo)
				return xaMacPtEval(
					alHead(nxt),
					alTail(nxt),
					allowAdt,
					alCons([]any{0, ndone, alTail(todo)}, rem),
					stbl,
					gid,
				)
			}
		} else if alEqual(kind, 1) {
			done := nth(1, fr)
			todo := nth(2, fr)
			ndone := alCons(val, done)
			if (todo == nil) {
				return xaMacPtCont(xaMacMkOr(reverse(ndone)), allowAdt, rem, stbl, gid)
			} else {
				nxt := alHead(todo)
				return xaMacPtEval(
					alHead(nxt),
					alTail(nxt),
					allowAdt,
					alCons([]any{1, ndone, alTail(todo)}, rem),
					stbl,
					gid,
				)
			}
		} else {
			vs := nth(1, fr)
			vexpr := nth(2, fr)
			wrapped := func() any { if alEq(val, true) { return true }; return []any{alSym("let"), []any{[]any{vs, vexpr}}, val} }()
			return xaMacPtCont(wrapped, allowAdt, rem, stbl, gid)
		}
	}
}

// Pushes variable-bearing vector/struct/variant subpatterns onto the binding worklist with `__xa_b_vec-ref`
// projections.
func xaMacPbPushVec(pats any, vs any, idx any, stk any) any {
	if (pats == nil) {
		return stk
	} else {
		p := alHead(pats)
		nstk := func() any { if alTruthy(xaMacPatHasVarsP(p)) { return alCons(alCons(p, []any{alSym("__xa_b_vec-ref"), vs, idx}), stk) }; return stk }()
		return xaMacPbPushVec(alTail(pats), vs, (idx - 1), nstk)
	}
}

// Field read of slot `idx` (1-based) of a matched ADT variant `vname` held in `vs`. A field with a declared type
// reads through a 4-slot `(__xa_uniq nil read nil (quote (accessor type)))` marker: `xa-gtyp-eval-uniq` types the
// binder exactly like the accessor call `(<variant>-<field> vs)`, and the annotation strip drops it before codegen.
func xaMacAdtFldProj(vs any, idx any, vname any, stbl any) any {
	proj := []any{alSym("__xa_b_vec-ref"), vs, idx}
	vrec := func() any { if ((vname == nil) || (symbolp(vs) == nil)) { return nil }; return xaSbGetVal(alCat("__data_var:", vname), stbl) }()
	fnm := func() any { if (vrec == nil) { return nil }; return xaNthSafe((idx - 1), nth(3, vrec)) }()
	drec := func() any { if (fnm == nil) { return nil }; return xaSbGetVal(alCat("__data_type:", nth(0, vrec)), stbl) }()
	raws := func() any { if (drec == nil) { return nil }; return alTail(assoc(vname, nth(5, drec))) }()
	rawt := func() any { if pairp(raws) { return xaNthSafe((idx - 1), raws) }; return 0 }()
	if ((fnm == nil) || (rawt == nil) || alEqual(rawt, 0)) {
		return proj
	} else {
		acc := alSym(alCat(vname, alCat("-", stringDowncase(alStr(fnm)))))
		hint := func() any { if (nth(4, drec) == nil) { return nil }; return xaMacMfldHint(rawt, nth(0, vrec), nth(4, drec), vs, stbl) }()
		return []any{
			alSym("__xa_uniq"),
			nil,
			proj,
			nil,
			[]any{
				alSym("quote"),
				func() any { if (hint == nil) { return []any{acc, nth(0, vrec)} }; return []any{acc, nth(0, vrec), hint} }(),
			},
		}
	}
}

// Instantiated raw field type of a generic ADT's field for the legacy mono pass, which cannot instantiate generic
// accessors: the ADT parameters are replaced by the matched value's declared type arguments (` ?mvty:<v>`); nil when
// any parameter stays unknown or the type mentions an effect token (only the generic checker models effects).
func xaMacMfldHint(rawt any, tname any, tps any, vs any, stbl any) any {
	srt := xaSbGetVal(alCat(" ?mvty:", alStr(vs)), stbl)
	targs := func() any {
		if (pairp(srt) &&
			symbolp(alHead(srt)) &&
			(!(alHead(srt) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(srt))), tname)) {
			return alTail(srt)
		} else {
			return nil
		}
	}()
	h := xaMacTySubstEval(rawt, tps, targs, nil)
	if alTruthy(xaMacTyOpaqueP([]any{h}, stbl)) {
		return nil
	} else {
		return h
	}
}

// True when a raw type worklist holds an unknown (0) slot, an effect token, or a type parameter of the enclosing
// definition (a trait specialization rewrites those only inside type annotations) outside a quoted symbol.
func xaMacTyOpaqueP(stk any, stbl any) any {
	if (stk == nil) {
		return nil
	} else if alEqual(alHead(stk), 0) {
		return true
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		(alEqual(alAt(alStr(alHead(stk)), 0), 33) ||
			alTruthy(xaMacFnTparamP(stringDowncase(alStr(alHead(stk))), stbl)))) {
		return true
	} else if (pairp(alHead(stk)) && alEqual(alHead(alHead(stk)), alSym("quote"))) {
		return xaMacTyOpaqueP(alTail(stk), stbl)
	} else if pairp(alHead(stk)) {
		return xaMacTyOpaqueP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), stbl)
	} else {
		return xaMacTyOpaqueP(alTail(stk), stbl)
	}
}

// Explicit-stack substitution of ADT type parameters `tps` by `targs` at every position of a raw type (an
// unbound parameter becomes 0); quoted symbols are left alone.
func xaMacTySubstEval(rt any, tps any, targs any, kstk any) any {
	if (symbolp(rt) && (!(rt == nil))) {
		return xaMacTySubstCont(xaMacMatTargFor(stringDowncase(alStr(rt)), rt, tps, targs), tps, targs, kstk)
	} else if (pairp(rt) && alEqual(alHead(rt), alSym("quote"))) {
		return xaMacTySubstCont(rt, tps, targs, kstk)
	} else if pairp(rt) {
		return xaMacTySubstEval(alHead(rt), tps, targs, alCons([]any{nil, alTail(rt)}, kstk))
	} else {
		return xaMacTySubstCont(rt, tps, targs, kstk)
	}
}

// Continuation step of `xa-mac-ty-subst-eval` rebuilding each list once its elements are substituted.
func xaMacTySubstCont(val any, tps any, targs any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		ndone := alCons(val, nth(0, fr))
		todo := nth(1, fr)
		if pairp(todo) {
			return xaMacTySubstEval(alHead(todo), tps, targs, alCons([]any{ndone, alTail(todo)}, alTail(kstk)))
		} else {
			return xaMacTySubstCont(xaRevPrepend(ndone, todo), tps, targs, alTail(kstk))
		}
	}
}

// Records the declared raw type of a bound match value `vs` as ` ?mvty:<vs>` (from a typed scrutinee parameter or
// from a field-read marker's instantiated hint), so nested field reads can instantiate generic field types.
func xaMacMvtyNote(vs any, ve any, stbl any) any {
	spec := func() any { if (pairp(ve) && alEqual(alHead(ve), alSym("__xa_uniq"))) { return xaGtypMfldSpec(alTail(ve)) }; return nil }()
	if (pairp(spec) && pairp(alTail(alTail(spec)))) {
		return xaAvlPut(alCat(" ?mvty:", alStr(vs)), nth(2, spec), stbl)
	} else {
		return stbl
	}
}

// Pushes variable-bearing ADT variant field subpatterns (last field first) paired with typed field reads.
func xaMacPbPushAdt(pats any, vs any, idx any, vname any, stbl any, stk any) any {
	if (pats == nil) {
		return stk
	} else {
		p := alHead(pats)
		nstk := func() any { if alTruthy(xaMacPatHasVarsP(p)) { return alCons(alCons(p, xaMacAdtFldProj(vs, idx, vname, stbl)), stk) }; return stk }()
		return xaMacPbPushAdt(alTail(pats), vs, (idx - 1), vname, stbl, nstk)
	}
}

// Explicit-stack extractor producing `let*` variable bindings from a matched pattern without re-testing structure.
func xaMacPbLoop(stk any, allowAdt any, bnds any, stbl any, gid any) any {
	if (stk == nil) {
		return alCons(reverse(bnds), gid)
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		p := alHead(top)
		ve := alTail(top)
		if alTruthy(func() any { if alTruthy(xaMacPatIsVarP(p)) { return ((allowAdt == nil) || (xaSbHasP(alCat("__data_var:", stringDowncase(alStr(p))), stbl) == nil)) }; return nil }()) {
			return xaMacPbLoop(rem, allowAdt, alCons([]any{p, ve}, bnds), stbl, gid)
		} else if (pairp(p) == nil) {
			return xaMacPbLoop(rem, allowAdt, bnds, stbl, gid)
		} else {
			hd := alHead(p)
			args := alTail(p)
			if (symbolp(hd) == nil) {
				return xaMacPbLoop(rem, allowAdt, bnds, stbl, gid)
			} else {
				hn := stringDowncase(alStr(hd))
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit") || alEqual(hn, "or")) {
					return xaMacPbLoop(rem, allowAdt, bnds, stbl, gid)
				} else if alEqual(hn, "list") {
					return xaMacPbLoop(alCons(alCons(xaMacDesugarList(args), ve), rem), allowAdt, bnds, stbl, gid)
				} else if (xaMacPatHasVarsP(p) == nil) {
					return xaMacPbLoop(rem, allowAdt, bnds, stbl, gid)
				} else {
					return xaMacPbCompound(hn, args, ve, rem, allowAdt, bnds, stbl, gid)
				}
			}
		}
	}
}

// Binds a non-symbol projection expression to a gensym before destructuring its subpatterns.
func xaMacPbCompound(hn any, args any, ve any, rem any, allowAdt any, bnds any, stbl any, gid any) any {
	if symbolp(ve) {
		return xaMacPbCompoundSym(hn, args, ve, rem, allowAdt, bnds, stbl, gid)
	} else {
		gp := xaMacGensym(gid)
		vs := alHead(gp)
		gid1 := alTail(gp)
		return xaMacPbCompoundSym(
			hn,
			args,
			vs,
			rem,
			allowAdt,
			alCons([]any{vs, ve}, bnds),
			xaMacMvtyNote(vs, ve, stbl),
			gid1,
		)
	}
}

// Dispatches subpattern binding extraction for `cons`, `vec`, struct, and ADT variant patterns.
func xaMacPbCompoundSym(hn any, args any, vs any, rem any, allowAdt any, bnds any, stbl any, gid any) any {
	if alEqual(hn, "cons") {
		p1 := alHead(args)
		p2 := nth(1, args)
		s1 := func() any { if alTruthy(xaMacPatHasVarsP(p2)) { return alCons(alCons(p2, []any{alSym("__xa_b_cdr"), vs}), rem) }; return rem }()
		s2 := func() any { if alTruthy(xaMacPatHasVarsP(p1)) { return alCons(alCons(p1, []any{alSym("__xa_b_car"), vs}), s1) }; return s1 }()
		return xaMacPbLoop(s2, allowAdt, bnds, stbl, gid)
	} else if alEqual(hn, "vec") {
		k := xaListLen(args)
		s1 := xaMacPbPushVec(reverse(args), vs, (k - 1), rem)
		return xaMacPbLoop(s1, allowAdt, bnds, stbl, gid)
	} else {
		shit := xaAvlGet(stringDowncase(hn), stbl)
		if (shit == nil) {
			vhit := xaAvlGet(alCat("__data_var:", stringDowncase(hn)), stbl)
			if (vhit == nil) {
				return xaMacPbLoop(rem, allowAdt, bnds, stbl, gid)
			} else {
				nf := xaListLen(nth(3, alTail(vhit)))
				s1 := xaMacPbPushAdt(reverse(args), vs, nf, stringDowncase(hn), stbl, rem)
				return xaMacPbLoop(s1, allowAdt, bnds, stbl, gid)
			}
		} else {
			nf := alTail(alTail(shit))
			s1 := xaMacPbPushVec(reverse(args), vs, nf, rem)
			return xaMacPbLoop(s1, allowAdt, bnds, stbl, gid)
		}
	}
}

// Wraps a match arm body in a `let*` for all bindings of an `or`-free pattern (no-op when no variables are bound).
func xaMacBindSimple(pat any, vsym any, allowAdt any, body any, stbl any, gid any) any {
	if (xaMacPatHasVarsP(pat) == nil) {
		return alCons(body, gid)
	} else {
		res := xaMacPbLoop([]any{alCons(pat, vsym)}, allowAdt, nil, stbl, gid)
		bnds := alHead(res)
		gid1 := alTail(res)
		if (bnds == nil) {
			return alCons(body, gid1)
		} else {
			return alCons([]any{alSym("let*"), bnds, body}, gid1)
		}
	}
}

// Rewrites a bare top-level `else` clause head to the non-binding wildcard `_` (in every `match` and
// `recv-match`); an `else` nested inside a pattern stays an ordinary binding variable.
func xaMacNormTopElse(pat any) any {
	if (symbolp(pat) && (!(pat == nil)) && alEqual(stringDowncase(alStr(pat)), "else")) {
		return alSym("_")
	} else {
		return pat
	}
}

// Splits a `match` clause `(pat [:when guard] body...)` into `(pat has-guard guard body)` and validates its shape.
func xaMacSplitMatchClause(cl any) any {
	if ((pairp(cl) == nil) || (xaMacProperListP(cl) == nil)) {
		panic("Match error: invalid match clause")
	} else {
		pat := xaMacNormTopElse(alHead(cl))
		crest := alTail(cl)
		if (pairp(crest) &&
			symbolp(alHead(crest)) &&
			alEqual(stringDowncase(alStr(alHead(crest))), ":when")) {
			if (pairp(alTail(crest)) == nil) {
				panic("Match error: :when expects guard expression")
			} else if (pairp(alTail(alTail(crest))) == nil) {
				panic("Match error: missing body after :when guard")
			} else {
				return []any{pat, true, nth(1, crest), alTail(alTail(crest))}
			}
		} else {
			return []any{pat, nil, true, crest}
		}
	}
}

// Checks whether every key in a list is present in an AVL set for `or`-pattern binder equality verification.
func xaMacAvlSubsetP(ks any, b any) any {
	if (ks == nil) {
		return true
	} else if (xaSbHasP(alHead(ks), b) == nil) {
		return nil
	} else {
		return xaMacAvlSubsetP(alTail(ks), b)
	}
}

// Tests whether two AVL variable sets contain identical keys.
func xaMacAvlSetEqP(a any, b any) any {
	la := func() any { if (a == nil) { return 0 }; return alLen(a) }()
	lb := func() any { if (b == nil) { return 0 }; return alLen(b) }()
	if (!(la == lb)) {
		return nil
	} else if (la == 0) {
		return true
	} else {
		return xaMacAvlSubsetP(mapKeys(a), b)
	}
}

// Distinguishes a pattern binding variable from a nullary ADT variant constructor name.
func xaMacPatVarSymP(p any, allowAdt any, stbl any) any {
	if alTruthy(xaMacPatIsVarP(p)) {
		if alTruthy(allowAdt) {
			return (xaSbHasP(alCat("__data_var:", stringDowncase(alStr(p))), stbl) == nil)
		} else {
			return true
		}
	} else {
		return nil
	}
}

// Collects the AVL set of variables bound by a pattern (sampling the first alternative of each `or`-pattern).
func xaMacPatFlatVarsLoop(stk any, allowAdt any, stbl any, vset any) any {
	if (stk == nil) {
		return vset
	} else {
		p := alHead(stk)
		rem := alTail(stk)
		if alTruthy(xaMacPatVarSymP(p, allowAdt, stbl)) {
			return xaMacPatFlatVarsLoop(rem, allowAdt, stbl, xaAvlPut(stringDowncase(alStr(p)), alStr(p), vset))
		} else if (pairp(p) == nil) {
			return xaMacPatFlatVarsLoop(rem, allowAdt, stbl, vset)
		} else {
			hd := alHead(p)
			if (symbolp(hd) == nil) {
				return xaMacPatFlatVarsLoop(rem, allowAdt, stbl, vset)
			} else {
				hn := stringDowncase(alStr(hd))
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaMacPatFlatVarsLoop(rem, allowAdt, stbl, vset)
				} else if alEqual(hn, "or") {
					if pairp(alTail(p)) {
						return xaMacPatFlatVarsLoop(alCons(alHead(alTail(p)), rem), allowAdt, stbl, vset)
					} else {
						return xaMacPatFlatVarsLoop(rem, allowAdt, stbl, vset)
					}
				} else {
					return xaMacPatFlatVarsLoop(xaRevPrepend(alTail(p), rem), allowAdt, stbl, vset)
				}
			}
		}
	}
}

// Prepends all values for the given key list from a map/tree onto the accumulator for `xa-mac-avl-vals-stk`.
func xaMacAvlValsCollect(ks any, tr any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaMacAvlValsCollect(alTail(ks), tr, alCons(alGet(tr, alHead(ks)), acc))
	}
}

// Explicit-stack traversal returning all values stored in an AVL tree.
func xaMacAvlValsStk(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		tr := alHead(stk)
		rem := alTail(stk)
		if (tr == nil) {
			return xaMacAvlValsStk(rem, acc)
		} else {
			return xaMacAvlValsStk(rem, xaMacAvlValsCollect(mapKeys(tr), tr, acc))
		}
	}
}

// Explicit-stack scan collecting the alternative lists of every `or`-subpattern for binder consistency checks.
func xaMacCollectOrsLoop(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		p := alHead(stk)
		rem := alTail(stk)
		if ((pairp(p) == nil) || (symbolp(alHead(p)) == nil)) {
			return xaMacCollectOrsLoop(rem, acc)
		} else {
			hn := stringDowncase(alStr(alHead(p)))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xaMacCollectOrsLoop(rem, acc)
			} else {
				nacc := func() any { if alEqual(hn, "or") { return alCons(alTail(p), acc) }; return acc }()
				return xaMacCollectOrsLoop(xaRevPrepend(alTail(p), rem), nacc)
			}
		}
	}
}

// Verifies every remaining alternative of an `or`-pattern binds the exact same variable set as the first.
func xaMacCheckOrAltsLoop(alts any, ref any, allowAdt any, stbl any) any {
	if (alts == nil) {
		return true
	} else {
		vi := xaMacPatFlatVarsLoop([]any{alHead(alts)}, allowAdt, stbl, nil)
		if alTruthy(xaMacAvlSetEqP(ref, vi)) {
			return xaMacCheckOrAltsLoop(alTail(alts), ref, allowAdt, stbl)
		} else {
			panic("Match error: or-pattern alternatives must bind identical variables")
		}
	}
}

// Validates one `or`-pattern is a non-empty proper list whose alternatives all bind identical variables.
func xaMacCheckOneOr(args any, allowAdt any, stbl any) any {
	if ((xaMacProperListP(args) == nil) || (args == nil)) {
		panic("Match error: invalid or-pattern")
	} else {
		ref := xaMacPatFlatVarsLoop([]any{alHead(args)}, allowAdt, stbl, nil)
		return xaMacCheckOrAltsLoop(alTail(args), ref, allowAdt, stbl)
	}
}

// Iteratively validates all `or`-subpatterns collected from a match arm.
func xaMacCheckOrListLoop(ors any, allowAdt any, stbl any) any {
	if (ors == nil) {
		return true
	} else {
		_ok := xaMacCheckOneOr(alHead(ors), allowAdt, stbl)
		return xaMacCheckOrListLoop(alTail(ors), allowAdt, stbl)
	}
}

// Enforces the invariant that all alternatives of every `or`-pattern in a clause bind the same variables.
func xaMacCheckOrVarsPat(pat any, allowAdt any, stbl any) any {
	return xaMacCheckOrListLoop(xaMacCollectOrsLoop([]any{pat}, nil), allowAdt, stbl)
}

// Explicit-stack scan detecting whether any `or`-subpattern binds variables.
func xaMacPatHasOrVarsLoop(stk any, allowAdt any, stbl any) any {
	if (stk == nil) {
		return nil
	} else {
		p := alHead(stk)
		rem := alTail(stk)
		if ((pairp(p) == nil) || (symbolp(alHead(p)) == nil)) {
			return xaMacPatHasOrVarsLoop(rem, allowAdt, stbl)
		} else {
			hn := stringDowncase(alStr(alHead(p)))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xaMacPatHasOrVarsLoop(rem, allowAdt, stbl)
			} else if alEqual(hn, "or") {
				if (!(xaMacPatFlatVarsLoop([]any{p}, allowAdt, stbl, nil) == nil)) {
					return true
				} else {
					return xaMacPatHasOrVarsLoop(rem, allowAdt, stbl)
				}
			} else {
				return xaMacPatHasOrVarsLoop(xaRevPrepend(alTail(p), rem), allowAdt, stbl)
			}
		}
	}
}

// Predicate deciding whether a pattern needs `or`-pattern binding distribution.
func xaMacPatHasOrVarsP(pat any, allowAdt any, stbl any) any {
	return xaMacPatHasOrVarsLoop([]any{pat}, allowAdt, stbl)
}

// Substitutes each alternative of a located `or`-subpattern back into its surrounding zipper context.
func xaMacPatPlugOrAlts(alts any, ctx any, acc any) any {
	if (alts == nil) {
		return reverse(acc)
	} else {
		return xaMacPatPlugOrAlts(alTail(alts), ctx, alCons(xaMacPatPlugCtx(alHead(alts), ctx), acc))
	}
}

// Rebuilds a pattern by zipping a replacement subpattern back through its enclosing list frames.
func xaMacPatPlugCtx(val any, ctx any) any {
	if (ctx == nil) {
		return val
	} else {
		fr := alHead(ctx)
		done := nth(0, fr)
		todo := nth(1, fr)
		return xaMacPatPlugCtx(xaRevPrepend(done, alCons(val, todo)), alTail(ctx))
	}
}

// Explicit-zipper search finding the leftmost `or`-subpattern and returning its one-step distributed expansion.
func xaMacPatFindOr(cur any, ctx any, stk any) any {
	if pairp(cur) {
		hd := alHead(cur)
		if (symbolp(hd) &&
			(alEqual(stringDowncase(alStr(hd)), "quote") || alEqual(alStr(hd), "__xa_vec_lit"))) {
			return xaMacPatFindOrCont(cur, ctx, stk)
		} else if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "or")) {
			return xaMacPatPlugOrAlts(alTail(cur), ctx, nil)
		} else {
			return xaMacPatFindOr(alHead(cur), alCons([]any{nil, alTail(cur)}, ctx), stk)
		}
	} else {
		return xaMacPatFindOrCont(cur, ctx, stk)
	}
}

// Continuation step of `xa-mac-pat-find-or` moving across sibling pattern elements and ascending zipper frames.
func xaMacPatFindOrCont(val any, ctx any, stk any) any {
	if (ctx == nil) {
		return nil
	} else {
		fr := alHead(ctx)
		ndone := alCons(val, nth(0, fr))
		todo := nth(1, fr)
		if pairp(todo) {
			return xaMacPatFindOr(alHead(todo), alCons([]any{ndone, alTail(todo)}, alTail(ctx)), stk)
		} else {
			return xaMacPatFindOrCont(reverse(ndone), alTail(ctx), stk)
		}
	}
}

// Distributes nested `or`-patterns into a flat disjunct list, rejecting expansions exceeding 128 branches.
func xaMacPatDistOrs(todo any, done any, cnt any) any {
	if (todo == nil) {
		return reverse(done)
	} else {
		p := alHead(todo)
		expanded := xaMacPatFindOr(p, nil, nil)
		if (expanded == nil) {
			return xaMacPatDistOrs(alTail(todo), alCons(p, done), cnt)
		} else {
			nc := (cnt + xaListLen(expanded))
			if (nc > 128) {
				panic("Match error: or-pattern expansion exceeds 128 branches")
			} else {
				return xaMacPatDistOrs(xaAppendFast(expanded, alTail(todo)), done, nc)
			}
		}
	}
}

// Converts a list of variable-name strings into symbols for multi-value `or`-pattern bindings.
func xaMacStrsToSyms(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaMacStrsToSyms(alTail(xs), alCons(alSym(alHead(xs)), acc))
	}
}

// Constructs a list of `n` `nil` values used as failure defaults in `mv-let` `or`-pattern matching.
func xaMacMkNils(n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaMacMkNils((n - 1), alCons(nil, acc))
	}
}

// Builds `let` bindings unpacking matched `or`-pattern variables from a boxed vector when > 7 variables are bound.
func xaMacVecPackBnds(vsyms any, pkgsym any, idx any, acc any) any {
	if (vsyms == nil) {
		return reverse(acc)
	} else {
		return xaMacVecPackBnds(
			alTail(vsyms),
			pkgsym,
			(idx + 1),
			alCons([]any{alHead(vsyms), []any{alSym("__xa_b_vec-ref"), pkgsym, idx}}, acc),
		)
	}
}

// Generates an `if` cascade testing each `or` disjunct and returning bound variables on the first match.
func xaMacOrValsLoop(rdisjs any, vsym any, allowAdt any, succVals any, stbl any, gid any, acc any) any {
	if (rdisjs == nil) {
		return alCons(acc, gid)
	} else {
		dj := alHead(rdisjs)
		tr := xaMacPtEval(dj, vsym, allowAdt, nil, stbl, gid)
		tst := alHead(tr)
		gid1 := alTail(tr)
		br := xaMacBindSimple(dj, vsym, allowAdt, succVals, stbl, gid1)
		bexpr := alHead(br)
		gid2 := alTail(br)
		nacc := func() any { if alEq(tst, true) { return bexpr }; return []any{alSym("if"), tst, bexpr, acc} }()
		return xaMacOrValsLoop(alTail(rdisjs), vsym, allowAdt, succVals, stbl, gid2, nacc)
	}
}

// Compiles a disjunction of variable-free ADT variant field tests into a single boolean predicate.
func xaMacAdtOrTests(disjs any, vsym any, stbl any, gid any, acc any) any {
	if (disjs == nil) {
		return alCons(xaMacMkOr(reverse(acc)), gid)
	} else {
		fr := xaMacAdtFieldsEval(alHead(disjs), vsym, 1, stbl, gid, nil)
		return xaMacAdtOrTests(alTail(disjs), vsym, stbl, alTail(fr), alCons(alHead(fr), acc))
	}
}

// Gives each selected pattern value a hidden slot so fallthrough retains the enclosing lexical scope.
func xaMacOrMvSlots(vars any, gid any, slots any, bnds any) any {
	if (vars == nil) {
		return []any{reverse(slots), reverse(bnds), gid}
	} else {
		gp := xaMacGensym(gid)
		return xaMacOrMvSlots(
			alTail(vars),
			alTail(gp),
			alCons(alHead(gp), slots),
			alCons([]any{alHead(vars), alHead(gp)}, bnds),
		)
	}
}

// Projects the immutable bindings for the guard and accepted body while keeping both continuations in tail position.
func xaMacOrSelectedArm(ok any, bnds any, hasg any, guard any, body any, fallback any) any {
	test := func() any { if alTruthy(hasg) { return []any{alSym("if"), ok, []any{alSym("let"), bnds, guard}, nil} }; return ok }()
	return []any{alSym("if"), test, []any{alSym("let"), bnds, body}, fallback}
}

// Compiles a variable-bearing `or`-pattern without duplicating the arm body (`mv-let` for <= 7 vars, packed vec above).
func xaMacOrBindOnce(disjs any, vsym any, allowAdt any, vnames any, hasg any, guard any, body any, nextAcc any, stbl any, gid any, isadt any) any {
	vsyms := xaMacStrsToSyms(vnames, nil)
	if (vsyms == nil) {
		tr := func() any {
			if alTruthy(isadt) {
				return xaMacAdtOrTests(disjs, vsym, stbl, gid, nil)
			} else {
				return xaMacPtEval(
					func() any { if (alTail(disjs) == nil) { return alHead(disjs) }; return alCons(alSym("or"), disjs) }(),
					vsym,
					allowAdt,
					nil,
					stbl,
					gid,
				)
			}
		}()
		tst := alHead(tr)
		gid1 := alTail(tr)
		ft := func() any { if alTruthy(hasg) { return func() any { if alEq(tst, true) { return guard }; return []any{alSym("and"), tst, guard} }() }; return tst }()
		return alCons(func() any { if alEq(ft, true) { return body }; return []any{alSym("if"), ft, body, nextAcc} }(), gid1)
	} else if (xaListLen(vsyms) <= 7) {
		gp := xaMacGensym(gid)
		oksym := alHead(gp)
		gid1 := alTail(gp)
		defvals := alCons(alSym("values"), xaMacMkNils((xaListLen(vsyms) + 1), nil))
		succvals := alCons(alSym("values"), alCons([]any{alSym("quote"), true}, vsyms))
		mr := func() any { if alTruthy(isadt) { return xaMacAdtSubOrVals(reverse(disjs), vsym, succvals, stbl, gid1, defvals) }; return xaMacOrValsLoop(reverse(disjs), vsym, allowAdt, succvals, stbl, gid1, defvals) }()
		slots := xaMacOrMvSlots(vsyms, alTail(mr), nil, nil)
		arm := xaMacOrSelectedArm(oksym, nth(1, slots), hasg, guard, body, nextAcc)
		return alCons([]any{alSym("mv-let"), alCons(oksym, alHead(slots)), alHead(mr), arm}, nth(2, slots))
	} else {
		gp := xaMacGensym(gid)
		pkgsym := alHead(gp)
		gid1 := alTail(gp)
		succpkg := alCons(alSym("__xa_b_vec"), alCons([]any{alSym("quote"), true}, vsyms))
		mr := func() any { if alTruthy(isadt) { return xaMacAdtSubOrVals(reverse(disjs), vsym, succpkg, stbl, gid1, nil) }; return xaMacOrValsLoop(reverse(disjs), vsym, allowAdt, succpkg, stbl, gid1, nil) }()
		bnds := xaMacVecPackBnds(vsyms, pkgsym, 1, nil)
		return alCons([]any{
			alSym("let"),
			[]any{[]any{pkgsym, alHead(mr)}},
			xaMacOrSelectedArm(pkgsym, bnds, hasg, guard, body, nextAcc),
		}, alTail(mr))
	}
}

// Top-level pattern binder for `bind` and match arms, routing variable-bearing `or`-patterns through
// `xa-mac-or-bind-once`.
func xaMacPatBind(pat any, vsym any, allowAdt any, body any, stbl any, gid any) any {
	if (xaMacPatHasVarsP(pat) == nil) {
		return alCons(body, gid)
	} else if alTruthy(xaMacPatHasOrVarsP(pat, allowAdt, stbl)) {
		disjs := xaMacPatDistOrs([]any{pat}, nil, 0)
		vnames := reverse(xaMacAvlValsStk([]any{xaMacPatFlatVarsLoop([]any{pat}, allowAdt, stbl, nil)}, nil))
		return xaMacOrBindOnce(disjs, vsym, allowAdt, vnames, nil, true, body, nil, stbl, gid, nil)
	} else {
		return xaMacBindSimple(pat, vsym, allowAdt, body, stbl, gid)
	}
}

// Compiles one `match` arm (plain, `:when`-guarded, or variable-bearing `or`-pattern) into an `if`/`let*` branch.
func xaMacMatchClauseOne(pat any, hasg any, guard any, body any, vsym any, allowAdt any, stbl any, gid any, nextAcc any) any {
	if (xaMacPatHasOrVarsP(pat, allowAdt, stbl) == nil) {
		tr := xaMacPtEval(pat, vsym, allowAdt, nil, stbl, gid)
		tst := alHead(tr)
		gid1 := alTail(tr)
		if (hasg == nil) {
			br := xaMacPatBind(pat, vsym, allowAdt, body, stbl, gid1)
			bexpr := alHead(br)
			gid2 := alTail(br)
			return alCons(func() any { if alEq(tst, true) { return bexpr }; return []any{alSym("if"), tst, bexpr, nextAcc} }(), gid2)
		} else {
			res := xaMacPbLoop([]any{alCons(pat, vsym)}, allowAdt, nil, stbl, gid1)
			bnds := alHead(res)
			gid2 := alTail(res)
			if (bnds == nil) {
				ft := func() any { if alEq(tst, true) { return guard }; return []any{alSym("and"), tst, guard} }()
				return alCons([]any{alSym("if"), ft, body, nextAcc}, gid2)
			} else {
				gc := []any{alSym("let*"), bnds, []any{alSym("if"), guard, true, nil}}
				ft := func() any { if alEq(tst, true) { return gc }; return []any{alSym("if"), tst, gc, nil} }()
				tb := []any{alSym("let*"), bnds, body}
				return alCons([]any{alSym("if"), ft, tb, nextAcc}, gid2)
			}
		}
	} else {
		disjs := xaMacPatDistOrs([]any{pat}, nil, 0)
		vnames := reverse(xaMacAvlValsStk([]any{xaMacPatFlatVarsLoop([]any{pat}, allowAdt, stbl, nil)}, nil))
		return xaMacOrBindOnce(disjs, vsym, allowAdt, vnames, hasg, guard, body, nextAcc, stbl, gid, nil)
	}
}

// Right-folds reversed split `match` clauses into an `if` chain while enforcing sandbox AST size caps per arm.
func xaMacMatchSclsLoop(rscls any, vsym any, allowAdt any, stbl any, gid any, acc any) any {
	if (rscls == nil) {
		return alCons(acc, gid)
	} else {
		scl := alHead(rscls)
		pat := nth(0, scl)
		hasg := nth(1, scl)
		guard := nth(2, scl)
		body := xaMacMkProgn(nth(3, scl))
		mr := xaMacMatchClauseOne(pat, hasg, guard, body, vsym, allowAdt, stbl, gid, acc)
		_chk := xaMacSbxChk(alHead(mr), stbl)
		return xaMacMatchSclsLoop(alTail(rscls), vsym, allowAdt, stbl, alTail(mr), alHead(mr))
	}
}

// Pre-parses all raw `match` clauses into `(pat has-guard guard body)` tuples.
func xaMacSplitAllClauses(clauses any, acc any) any {
	if (clauses == nil) {
		return reverse(acc)
	} else {
		return xaMacSplitAllClauses(alTail(clauses), alCons(xaMacSplitMatchClause(alHead(clauses)), acc))
	}
}

// Tail-recursive proper-list predicate used across `match` and ADT pattern validation.
func xaMacProperListP(xs any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		return xaMacProperListP(alTail(xs))
	} else {
		return nil
	}
}

// Explicit-stack scan finding whether a top-level pattern (including `or` branches) names an ADT variant.
func xaMacAdtDetectPat(stk any, stbl any) any {
	if (stk == nil) {
		return nil
	} else {
		pat := alHead(stk)
		rem := alTail(stk)
		if (pairp(pat) && symbolp(alHead(pat))) {
			hn := stringDowncase(alStr(alHead(pat)))
			if alEqual(hn, "or") {
				return xaMacAdtDetectPat(
					xaAppendFast(
						func() any { if alTruthy(xaMacProperListP(alTail(pat))) { return alTail(pat) }; return nil }(),
						rem,
					),
					stbl,
				)
			} else {
				vhit := xaAvlGet(alCat("__data_var:", hn), stbl)
				if (vhit == nil) {
					return xaMacAdtDetectPat(rem, stbl)
				} else {
					vrec := alTail(vhit)
					return []any{alHead(vrec), nth(5, vrec)}
				}
			}
		} else if symbolp(pat) {
			sn := stringDowncase(alStr(pat))
			if (alEqual(sn, "_") || alEqual(sn, "else") || alEqual(sn, "t") || alEqual(sn, "nil")) {
				return xaMacAdtDetectPat(rem, stbl)
			} else {
				vhit := xaAvlGet(alCat("__data_var:", sn), stbl)
				if (vhit == nil) {
					return xaMacAdtDetectPat(rem, stbl)
				} else {
					vrec := alTail(vhit)
					return []any{alHead(vrec), nth(5, vrec)}
				}
			}
		} else {
			return xaMacAdtDetectPat(rem, stbl)
		}
	}
}

// Detects whether a `match` targets an ADT so exhaustiveness checking and `case` jump-table lowering can run.
func xaMacAdtDetect(clauses any, stbl any) any {
	if (clauses == nil) {
		return nil
	} else {
		cl := alHead(clauses)
		hit := func() any { if pairp(cl) { return xaMacAdtDetectPat([]any{alHead(cl)}, stbl) }; return nil }()
		if (hit == nil) {
			return xaMacAdtDetect(alTail(clauses), stbl)
		} else {
			return hit
		}
	}
}

// Explicit-stack scan checking whether an ADT variant appears at any depth inside a pattern.
func xaMacHasAnyAdtPat(stk any, stbl any) any {
	if (stk == nil) {
		return nil
	} else {
		pat := alHead(stk)
		rem := alTail(stk)
		if (pairp(pat) && symbolp(alHead(pat))) {
			hn := stringDowncase(alStr(alHead(pat)))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xaMacHasAnyAdtPat(rem, stbl)
			} else if (!(xaSbHasP(alCat("__data_var:", hn), stbl) == nil)) {
				return true
			} else {
				return xaMacHasAnyAdtPat(
					xaAppendFast(
						func() any { if alTruthy(xaMacProperListP(alTail(pat))) { return alTail(pat) }; return nil }(),
						rem,
					),
					stbl,
				)
			}
		} else if symbolp(pat) {
			sn := stringDowncase(alStr(pat))
			if (alEqual(sn, "_") || alEqual(sn, "else") || alEqual(sn, "t") || alEqual(sn, "nil")) {
				return xaMacHasAnyAdtPat(rem, stbl)
			} else if (!(xaSbHasP(alCat("__data_var:", sn), stbl) == nil)) {
				return true
			} else {
				return xaMacHasAnyAdtPat(rem, stbl)
			}
		} else {
			return xaMacHasAnyAdtPat(rem, stbl)
		}
	}
}

// Reports whether any clause in a `match` mentions an ADT variant anywhere inside its pattern.
func xaMacHasAnyAdtP(clauses any, stbl any) any {
	if (clauses == nil) {
		return nil
	} else {
		cl := alHead(clauses)
		if (pairp(cl) && alTruthy(xaMacHasAnyAdtPat([]any{alHead(cl)}, stbl))) {
			return true
		} else {
			return xaMacHasAnyAdtP(alTail(clauses), stbl)
		}
	}
}

// Reports whether any parsed `recv-match` clause mentions an ADT variant anywhere inside its pattern.
func xaMacHasAnyAdtRecv(pcls any, stbl any) any {
	if (pcls == nil) {
		return nil
	} else {
		cl := alHead(pcls)
		if (pairp(cl) && pairp(alHead(cl)) && alTruthy(xaMacHasAnyAdtPat([]any{alHead(alHead(cl))}, stbl))) {
			return true
		} else {
			return xaMacHasAnyAdtRecv(alTail(pcls), stbl)
		}
	}
}

// Structural equality check detecting duplicate unguarded ADT variant patterns in earlier match arms.
func xaMacAdtPatInListP(p any, ps any) any {
	if (ps == nil) {
		return nil
	} else if alEqual(p, alHead(ps)) {
		return true
	} else {
		return xaMacAdtPatInListP(p, alTail(ps))
	}
}

// Checks whether an ADT variant pattern's fields are all plain variables/wildcards (no literals or nested
// constructors).
func xaMacAdtSimpleFieldsP(pats any, stbl any) any {
	if (pats == nil) {
		return true
	} else {
		p := alHead(pats)
		if symbolp(p) {
			nm := stringDowncase(alStr(p))
			if (alEqual(nm, "nil") || alEqual(nm, "t")) {
				return nil
			} else if (!(xaSbHasP(alCat("__data_var:", nm), stbl) == nil)) {
				return nil
			} else {
				return xaMacAdtSimpleFieldsP(alTail(pats), stbl)
			}
		} else {
			return nil
		}
	}
}

// Normalizes top-level `t`/`else` catch-all patterns in an ADT `match` to `_` before validation and
// exhaustiveness checks.
func xaMacAdtNormScls(scls any, acc any) any {
	if (scls == nil) {
		return reverse(acc)
	} else {
		scl := alHead(scls)
		pat := nth(0, scl)
		npat := func() any {
			if (symbolp(pat) &&
				(alEqual(stringDowncase(alStr(pat)), "t") || alEqual(stringDowncase(alStr(pat)), "else"))) {
				return alSym("_")
			} else {
				return pat
			}
		}()
		return xaMacAdtNormScls(alTail(scls), alCons([]any{npat, nth(1, scl), nth(2, scl), nth(3, scl)}, acc))
	}
}

// Generates `let` bindings projecting each non-wildcard field of a simple ADT variant pattern via typed field reads.
func xaMacAdtBuildBnds(pats any, vsym any, idx any, vname any, stbl any, acc any) any {
	if (pats == nil) {
		return reverse(acc)
	} else {
		p := alHead(pats)
		nacc := func() any { if alEqual(alStr(p), "_") { return acc }; return alCons([]any{p, xaMacAdtFldProj(vsym, idx, vname, stbl)}, acc) }()
		return xaMacAdtBuildBnds(alTail(pats), vsym, (idx + 1), vname, stbl, nacc)
	}
}

// Tests whether a Maranget pattern-matrix cell is a wildcard/binding variable rather than a literal or nullary variant.
func xaMacMatIsWildP(p any, stbl any) any {
	if symbolp(p) {
		sn := stringDowncase(alStr(p))
		if alEqual(sn, "_") {
			return true
		} else if (alEqual(sn, "nil") || alEqual(sn, "t")) {
			return nil
		} else {
			return (xaSbHasP(alCat("__data_var:", sn), stbl) == nil)
		}
	} else {
		return nil
	}
}

// Checks whether every cell in a pattern-matrix row is a wildcard, making that row unconditionally matching.
func xaMacMatRowWildP(row any, stbl any) any {
	if (row == nil) {
		return true
	} else if alTruthy(xaMacMatIsWildP(alHead(row), stbl)) {
		return xaMacMatRowWildP(alTail(row), stbl)
	} else {
		return nil
	}
}

// Reports whether a pattern matrix contains an all-wildcard row that satisfies exhaustiveness.
func xaMacMatAnyWildRowP(rows any, stbl any) any {
	if (rows == nil) {
		return nil
	} else if alTruthy(xaMacMatRowWildP(alHead(rows), stbl)) {
		return true
	} else {
		return xaMacMatAnyWildRowP(alTail(rows), stbl)
	}
}

// Builds `n` `_` wildcards used when specializing a wildcard cell for an `n`-ary ADT constructor.
func xaMacMatMkWilds(n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaMacMatMkWilds((n - 1), alCons(alSym("_"), acc))
	}
}

// Replaces column `c` in a pattern-matrix row with a subpattern list during specialization or `or` expansion.
func xaMacMatReplaceCol(row any, c any, sub any, acc any) any {
	if (row == nil) {
		return reverse(acc)
	} else if alEqual(c, 0) {
		return xaMacMatReplaceCol(alTail(row), (c - 1), sub, xaRevPrepend(sub, acc))
	} else {
		return xaMacMatReplaceCol(alTail(row), (c - 1), sub, alCons(alHead(row), acc))
	}
}

// Flattens nested `(or ...)` patterns in a matrix cell into a flat list of alternatives.
func xaMacMatFlatOrs(stk any, acc any) any {
	if (stk == nil) {
		return reverse(acc)
	} else {
		p := alHead(stk)
		rem := alTail(stk)
		if (pairp(p) && symbolp(alHead(p)) && alEqual(stringDowncase(alStr(alHead(p))), "or")) {
			return xaMacMatFlatOrs(xaAppendFast(alTail(p), rem), acc)
		} else {
			return xaMacMatFlatOrs(rem, alCons(p, acc))
		}
	}
}

// Duplicates a pattern-matrix row once per flattened `or`-alternative at column `c`.
func xaMacMatExpandColAlts(row any, c any, alts any, acc any) any {
	if (alts == nil) {
		return acc
	} else {
		return xaMacMatExpandColAlts(
			row,
			c,
			alTail(alts),
			alCons(xaMacMatReplaceCol(row, c, []any{alHead(alts)}, nil), acc),
		)
	}
}

// Expands all `or`-patterns in column `c` across a pattern matrix prior to constructor specialization.
func xaMacMatExpandColRows(rows any, c any, acc any) any {
	if (rows == nil) {
		return reverse(acc)
	} else {
		row := alHead(rows)
		pc := nth(c, row)
		if (pairp(pc) && symbolp(alHead(pc)) && alEqual(stringDowncase(alStr(alHead(pc))), "or")) {
			alts := xaMacMatFlatOrs(alTail(pc), nil)
			return xaMacMatExpandColRows(alTail(rows), c, xaMacMatExpandColAlts(row, c, reverse(alts), acc))
		} else {
			return xaMacMatExpandColRows(alTail(rows), c, alCons(row, acc))
		}
	}
}

// Checks whether column `c` of a pattern matrix contains at least one non-wildcard constructor.
func xaMacMatColHasNonwildP(rows any, c any, stbl any) any {
	if (rows == nil) {
		return nil
	} else if alTruthy(xaMacMatIsWildP(nth(c, alHead(rows)), stbl)) {
		return xaMacMatColHasNonwildP(alTail(rows), c, stbl)
	} else {
		return true
	}
}

// Picks the leftmost column with a non-wildcard pattern for Maranget matrix splitting (or `-1` if all wild).
func xaMacMatFindCol(rows any, c any, ncols any, stbl any) any {
	if (c >= ncols) {
		return -1
	} else if alTruthy(xaMacMatColHasNonwildP(rows, c, stbl)) {
		return c
	} else {
		return xaMacMatFindCol(rows, (c + 1), ncols, stbl)
	}
}

// Tests whether a name is an explicit type parameter of the enclosing function (`(def (name tp ...) ...)`), recorded
// under "__fn_tparams" in the definition-scoped macro table.
func xaMacFnTparamP(s any, stbl any) any {
	h := func() any { if (stbl == nil) { return nil }; return xaAvlGet("__fn_tparams", stbl) }()
	if (h == nil) {
		return nil
	} else {
		return (!(xaSbHasP(s, alTail(h)) == nil))
	}
}

// Resolves an instantiated raw (or normalized "struct:") column type to `(data-record . type-args)` for a declared
// ADT; type variables, builtins, structs and unknown instantiations (0) yield nil, an open domain.
func xaMacMatResolve(rt any, stbl any) any {
	if (rt == nil) {
		return nil
	} else if symbolp(rt) {
		s := stringDowncase(alStr(rt))
		if (alTruthy(xaAllTparamsTypeP(s, stbl, nil)) || alTruthy(xaMacFnTparamP(s, stbl))) {
			return nil
		} else {
			d := xaSbGetVal(alCat("__data_type:", s), stbl)
			if (d == nil) {
				return nil
			} else {
				return alCons(d, nil)
			}
		}
	} else if (pairp(rt) && symbolp(alHead(rt)) && (!(alHead(rt) == nil)) && alTruthy(xaProperListP(rt))) {
		d := xaSbGetVal(alCat("__data_type:", stringDowncase(alStr(alHead(rt)))), stbl)
		if (d == nil) {
			return nil
		} else {
			return alCons(d, alTail(rt))
		}
	} else if alTruthy(xaTypIsStructP(rt)) {
		d := xaSbGetVal(alCat("__data_type:", alSub(rt, 7, alLen(rt))), stbl)
		if (d == nil) {
			return nil
		} else {
			return alCons(d, nil)
		}
	} else {
		return nil
	}
}

// Returns the type argument bound to the ADT type parameter `s` (0 when the instantiation is unknown), or
// `rt` unchanged when `s` is not one of the ADT's parameters.
func xaMacMatTargFor(s any, rt any, tps any, targs any) any {
	if (tps == nil) {
		return rt
	} else if alEqual(s, alHead(tps)) {
		if pairp(targs) {
			return alHead(targs)
		} else {
			return 0
		}
	} else {
		return xaMacMatTargFor(
			s,
			rt,
			alTail(tps),
			func() any { if pairp(targs) { return alTail(targs) }; return nil }(),
		)
	}
}

// Explicit-stack substitution of an ADT's type parameters inside a raw field type, so nested generic fields
// carry the scrutinee's instantiation (an unknown parameter becomes 0, an open domain).
func xaMacMatSubstEval(rt any, tps any, targs any, kstk any) any {
	if (symbolp(rt) && (!(rt == nil))) {
		return xaMacMatSubstCont(xaMacMatTargFor(stringDowncase(alStr(rt)), rt, tps, targs), tps, targs, kstk)
	} else if (pairp(rt) && pairp(alTail(rt)) && alTruthy(xaProperListP(rt))) {
		return xaMacMatSubstEval(
			alHead(alTail(rt)),
			tps,
			targs,
			alCons([]any{alHead(rt), nil, alTail(alTail(rt))}, kstk),
		)
	} else {
		return xaMacMatSubstCont(rt, tps, targs, kstk)
	}
}

// Continuation step of `xa-mac-mat-subst-eval` rebuilding substituted `(Head arg...)` type applications.
func xaMacMatSubstCont(val any, tps any, targs any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		ndone := alCons(val, nth(1, fr))
		todo := nth(2, fr)
		if (todo == nil) {
			return xaMacMatSubstCont(alCons(nth(0, fr), reverse(ndone)), tps, targs, alTail(kstk))
		} else {
			return xaMacMatSubstEval(
				alHead(todo),
				tps,
				targs,
				alCons([]any{nth(0, fr), ndone, alTail(todo)}, alTail(kstk)),
			)
		}
	}
}

// Instantiates a variant's field domains for the exhaustiveness matrix from its raw field types under the
// column's type arguments, falling back to the normalized field type when no raw type was recorded.
func xaMacMatFieldDomains(types any, raw any, tps any, targs any, acc any) any {
	if (types == nil) {
		return reverse(acc)
	} else {
		return xaMacMatFieldDomains(
			alTail(types),
			func() any { if pairp(raw) { return alTail(raw) }; return nil }(),
			tps,
			targs,
			alCons(func() any { if pairp(raw) { return xaMacMatSubstEval(alHead(raw), tps, targs, nil) }; return alHead(types) }(), acc),
		)
	}
}

// Specializes a pattern matrix on column `c` for one ADT variant, keeping matching rows and expanding wildcards.
func xaMacMatSpecRows(rows any, c any, vname any, varity any, stbl any, acc any) any {
	if (rows == nil) {
		return reverse(acc)
	} else {
		row := alHead(rows)
		pc := nth(c, row)
		if alTruthy(xaMacMatIsWildP(pc, stbl)) {
			nr := xaMacMatReplaceCol(row, c, xaMacMatMkWilds(varity, nil), nil)
			return xaMacMatSpecRows(alTail(rows), c, vname, varity, stbl, alCons(nr, acc))
		} else if (alTruthy(vname) &&
			pairp(pc) &&
			symbolp(alHead(pc)) &&
			alEqual(stringDowncase(alStr(alHead(pc))), vname) &&
			alEqual(xaListLen(alTail(pc)), varity)) {
			nr := xaMacMatReplaceCol(row, c, alTail(pc), nil)
			return xaMacMatSpecRows(alTail(rows), c, vname, varity, stbl, alCons(nr, acc))
		} else if (alTruthy(vname) &&
			symbolp(pc) &&
			alEqual(stringDowncase(alStr(pc)), vname) &&
			alEqual(varity, 0)) {
			nr := xaMacMatReplaceCol(row, c, nil, nil)
			return xaMacMatSpecRows(alTail(rows), c, vname, varity, stbl, alCons(nr, acc))
		} else {
			return xaMacMatSpecRows(alTail(rows), c, vname, varity, stbl, acc)
		}
	}
}

// Pushes each constructor's specialized rows with the corresponding field types.
func xaMacMatPushVmeta(vmeta any, drec any, targs any, rows any, types any, c any, stbl any, work any) any {
	if (vmeta == nil) {
		return work
	} else {
		vent := alHead(vmeta)
		raw := alTail(assoc(alHead(vent), nth(5, drec)))
		fields := xaMacMatFieldDomains(nth(3, vent), raw, nth(4, drec), targs, nil)
		srows := xaMacMatSpecRows(rows, c, alHead(vent), xaListLen(fields), stbl, nil)
		stypes := xaMacMatReplaceCol(types, c, fields, nil)
		return xaMacMatPushVmeta(
			alTail(vmeta),
			drec,
			targs,
			rows,
			types,
			c,
			stbl,
			alCons(alCons(srows, stypes), work),
		)
	}
}

// Proves nested ADT coverage over declared field domains using a pattern-matrix worklist.
func xaMacMatExhaustLoop(work any, stbl any) any {
	if (work == nil) {
		return true
	} else {
		rows := alHead(alHead(work))
		types := alTail(alHead(work))
		rem := alTail(work)
		if (rows == nil) {
			return nil
		} else if alTruthy(xaMacMatAnyWildRowP(rows, stbl)) {
			return xaMacMatExhaustLoop(rem, stbl)
		} else {
			c := xaMacMatFindCol(rows, 0, xaListLen(types), stbl)
			erows := xaMacMatExpandColRows(rows, c, nil)
			dr := xaMacMatResolve(nth(c, types), stbl)
			if alTruthy(dr) {
				return xaMacMatExhaustLoop(
					xaMacMatPushVmeta(nth(2, alHead(dr)), alHead(dr), alTail(dr), erows, types, c, stbl, rem),
					stbl,
				)
			} else {
				defaults := xaMacMatSpecRows(erows, c, nil, 0, stbl, nil)
				stypes := xaMacMatReplaceCol(types, c, nil, nil)
				return xaMacMatExhaustLoop(alCons(alCons(defaults, stypes), rem), stbl)
			}
		}
	}
}

// Gathers unguarded field-pattern rows for one ADT variant to prove exhaustiveness of nested subpatterns.
func xaMacAdtUngVrows(scls any, vn any, acc any) any {
	if (scls == nil) {
		return reverse(acc)
	} else {
		scl := alHead(scls)
		if alTruthy(nth(1, scl)) {
			return xaMacAdtUngVrows(alTail(scls), vn, acc)
		} else {
			subs := xaMacAdtCollectSubs([]any{scl}, vn, nil)
			return xaMacAdtUngVrows(alTail(scls), vn, xaMacAdtUngSubsRows(subs, acc))
		}
	}
}

// Extracts field-pattern lists from collected unguarded variant sub-clauses into pattern-matrix rows.
func xaMacAdtUngSubsRows(subs any, acc any) any {
	if (subs == nil) {
		return acc
	} else {
		return xaMacAdtUngSubsRows(alTail(subs), alCons(nth(0, alHead(subs)), acc))
	}
}

// Declared raw type of a scrutinee naming a typed, never-rebound parameter of the enclosing definition (see
// `xa-mac-def-scope-stbl`), or nil.
func xaMacScrutRawt(scrut any, stbl any) any {
	pm := func() any { if (symbolp(scrut) && (!(scrut == nil))) { return xaSbGetVal(" ?mtparams", stbl) }; return nil }()
	if (pm == nil) {
		return nil
	} else {
		return xaSbGetVal(stringDowncase(alStr(scrut)), pm)
	}
}

// Finds the declared type arguments of a scrutinee naming a typed, never-rebound parameter of the enclosing
// definition (see `xa-mac-def-scope-stbl`) whose type is the matched ADT; nil leaves type parameters open.
func xaMacScrutTargs(scrut any, tname any, stbl any) any {
	pm := func() any { if (symbolp(scrut) && (!(scrut == nil))) { return xaSbGetVal(" ?mtparams", stbl) }; return nil }()
	if (pm == nil) {
		return nil
	} else {
		rt := xaSbGetVal(stringDowncase(alStr(scrut)), pm)
		if (pairp(rt) &&
			symbolp(alHead(rt)) &&
			(!(alHead(rt) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(rt))), tname)) {
			return alTail(rt)
		} else {
			return nil
		}
	}
}

// Enforces ADT match exhaustiveness across all declared variants via direct hits or Maranget matrix solving.
// `targs` are the scrutinee's declared type arguments (nil when unknown, leaving type-parameter fields open).
func xaMacAdtCheckExhaust(vmeta any, seen any, tname any, scls any, targs any, stbl any) any {
	if (vmeta == nil) {
		return true
	} else {
		vn := alHead(alHead(vmeta))
		if (!(xaSbHasP(vn, seen) == nil)) {
			return xaMacAdtCheckExhaust(alTail(vmeta), seen, tname, scls, targs, stbl)
		} else {
			rows := xaMacAdtUngVrows(scls, vn, nil)
			drec := xaSbGetVal(alCat("__data_type:", tname), stbl)
			raw := alTail(assoc(vn, nth(5, drec)))
			types := xaMacMatFieldDomains(nth(3, alHead(vmeta)), raw, nth(4, drec), targs, nil)
			if ((!(rows == nil)) && alTruthy(xaMacMatExhaustLoop([]any{alCons(rows, types)}, stbl))) {
				return xaMacAdtCheckExhaust(alTail(vmeta), seen, tname, scls, targs, stbl)
			} else {
				panic(alCat("Non-exhaustive match on ", alCat(tname, alCat(": missing variant ", vn))))
			}
		}
	}
}

// Validates ADT `or`-pattern branches for variant membership, field arity, duplicates, and wildcard mixing.
func xaMacAdtOrCheck2(stk any, tname any, stbl any, hasg any, preseen any, seen any, seenpats any, owild any, ohasvar any) any {
	if (stk == nil) {
		return []any{seen, seenpats, owild, ohasvar}
	} else {
		p := alHead(stk)
		rem := alTail(stk)
		if ((p == nil) || (symbolp(p) && alEqual(stringDowncase(alStr(p)), "nil"))) {
			panic("Match error: invalid nil pattern in data match")
		} else if (pairp(p) && symbolp(alHead(p))) {
			hn := stringDowncase(alStr(alHead(p)))
			fargs := alTail(p)
			if (xaMacProperListP(fargs) == nil) {
				panic("Match error: invalid pattern list in data match")
			} else if alEqual(hn, "or") {
				if (fargs == nil) {
					panic("Match error: empty or-pattern in data match")
				} else {
					return xaMacAdtOrCheck2(
						xaAppendFast(fargs, rem),
						tname,
						stbl,
						hasg,
						preseen,
						seen,
						seenpats,
						owild,
						ohasvar,
					)
				}
			} else {
				vhit := xaAvlGet(alCat("__data_var:", hn), stbl)
				if (vhit == nil) {
					panic(alCat("Match error: unknown variant ", hn))
				} else {
					vrec := alTail(vhit)
					vtname := alHead(vrec)
					if (!(alEqual(vtname, tname))) {
						panic(alCat("Match error: variant ", alCat(hn, alCat(" does not belong to data type ", tname))))
					} else {
						exp := xaListLen(nth(3, vrec))
						got := xaListLen(fargs)
						if (!(alEqual(got, exp))) {
							panic(alCat("Match error: variant ", alCat(hn, alCat(" expects ", alCat(alStr(exp), alCat(" fields, got ", alStr(got)))))))
						} else if (!(xaSbHasP(hn, preseen) == nil)) {
							panic(alCat("Match error: duplicate pattern for variant ", hn))
						} else if ((hasg == nil) && alTruthy(xaMacAdtPatInListP(p, seenpats))) {
							panic(alCat("Match error: duplicate pattern for variant ", hn))
						} else {
							nseen := func() any { if ((hasg == nil) && alTruthy(xaMacAdtSimpleFieldsP(fargs, stbl))) { return xaAvlPut(hn, true, seen) }; return seen }()
							nspats := func() any { if alTruthy(hasg) { return seenpats }; return alCons(p, seenpats) }()
							return xaMacAdtOrCheck2(rem, tname, stbl, hasg, preseen, nseen, nspats, owild, true)
						}
					}
				}
			}
		} else if symbolp(p) {
			sn := stringDowncase(alStr(p))
			if alEqual(sn, "t") {
				return xaMacAdtOrCheck2(rem, tname, stbl, hasg, preseen, seen, seenpats, owild, ohasvar)
			} else {
				vhit := xaAvlGet(alCat("__data_var:", sn), stbl)
				if (vhit == nil) {
					return xaMacAdtOrCheck2(rem, tname, stbl, hasg, preseen, seen, seenpats, true, ohasvar)
				} else {
					vrec := alTail(vhit)
					vtname := alHead(vrec)
					if (!(alEqual(vtname, tname))) {
						panic(alCat("Match error: variant ", alCat(sn, alCat(" does not belong to data type ", tname))))
					} else {
						exp := xaListLen(nth(3, vrec))
						if (!(alEqual(exp, 0))) {
							panic(alCat("Match error: variant ", alCat(sn, alCat(" expects ", alCat(alStr(exp), " fields, got 0")))))
						} else if (!(xaSbHasP(sn, preseen) == nil)) {
							panic(alCat("Match error: duplicate pattern for variant ", sn))
						} else if ((hasg == nil) && alTruthy(xaMacAdtPatInListP(p, seenpats))) {
							panic(alCat("Match error: duplicate pattern for variant ", sn))
						} else {
							nseen := func() any { if alTruthy(hasg) { return seen }; return xaAvlPut(sn, true, seen) }()
							nspats := func() any { if alTruthy(hasg) { return seenpats }; return alCons(p, seenpats) }()
							return xaMacAdtOrCheck2(rem, tname, stbl, hasg, preseen, nseen, nspats, owild, true)
						}
					}
				}
			}
		} else {
			panic("Match error: invalid pattern in data match")
		}
	}
}

// Validates ADT `match` clauses (forbidding `nil`, foreign variants, duplicates, unreachable arms) and
// jump-table eligibility.
func xaMacAdtValidateScls(scls any, tname any, stbl any, seen any, seenpats any, haswild any, sawgwild any, canjtbl any) any {
	if (scls == nil) {
		return []any{seen, haswild, canjtbl}
	} else if alTruthy(haswild) {
		panic("Match error: unreachable arm after wildcard")
	} else {
		scl := alHead(scls)
		pat := nth(0, scl)
		hasg := nth(1, scl)
		if ((pat == nil) || (symbolp(pat) && alEqual(stringDowncase(alStr(pat)), "nil"))) {
			panic("Match error: invalid nil pattern in data match")
		} else if (pairp(pat) && symbolp(alHead(pat))) {
			hn := stringDowncase(alStr(alHead(pat)))
			fargs := alTail(pat)
			if (xaMacProperListP(fargs) == nil) {
				panic("Match error: invalid pattern list in data match")
			} else if alEqual(hn, "or") {
				if (fargs == nil) {
					panic("Match error: empty or-pattern in data match")
				} else {
					ores := xaMacAdtOrCheck2(fargs, tname, stbl, hasg, seen, seen, seenpats, nil, nil)
					nseen := nth(0, ores)
					nseenpats := nth(1, ores)
					owild := nth(2, ores)
					ohasvar := nth(3, ores)
					nj := func() any { if (alTruthy(sawgwild) || (alTruthy(owild) && alTruthy(ohasvar))) { return nil }; return canjtbl }()
					nsgw := alOr(sawgwild, func() any { return alAnd(hasg, func() any { return owild }) })
					nhw := func() any { if ((hasg == nil) && alTruthy(owild)) { return true }; return haswild }()
					return xaMacAdtValidateScls(alTail(scls), tname, stbl, nseen, nseenpats, nhw, nsgw, nj)
				}
			} else {
				vhit := xaAvlGet(alCat("__data_var:", hn), stbl)
				if (vhit == nil) {
					panic(alCat("Match error: unknown variant ", hn))
				} else {
					vrec := alTail(vhit)
					vtname := alHead(vrec)
					if (!(alEqual(vtname, tname))) {
						panic(alCat("Match error: variant ", alCat(hn, alCat(" does not belong to data type ", tname))))
					} else {
						exp := xaListLen(nth(3, vrec))
						got := xaListLen(fargs)
						if (!(alEqual(got, exp))) {
							panic(alCat("Match error: variant ", alCat(hn, alCat(" expects ", alCat(alStr(exp), alCat(" fields, got ", alStr(got)))))))
						} else if (!(xaSbHasP(hn, seen) == nil)) {
							panic(alCat("Match error: duplicate pattern for variant ", hn))
						} else if ((hasg == nil) && alTruthy(xaMacAdtPatInListP(pat, seenpats))) {
							panic(alCat("Match error: duplicate pattern for variant ", hn))
						} else {
							nj := func() any { if alTruthy(sawgwild) { return nil }; return canjtbl }()
							nseen := func() any { if ((hasg == nil) && alTruthy(xaMacAdtSimpleFieldsP(fargs, stbl))) { return xaAvlPut(hn, true, seen) }; return seen }()
							nspats := func() any { if alTruthy(hasg) { return seenpats }; return alCons(pat, seenpats) }()
							return xaMacAdtValidateScls(alTail(scls), tname, stbl, nseen, nspats, haswild, sawgwild, nj)
						}
					}
				}
			}
		} else if symbolp(pat) {
			sn := stringDowncase(alStr(pat))
			if (alEqual(sn, "_") || alEqual(sn, "else") || alEqual(sn, "t")) {
				if alTruthy(hasg) {
					return xaMacAdtValidateScls(alTail(scls), tname, stbl, seen, seenpats, haswild, true, canjtbl)
				} else {
					return xaMacAdtValidateScls(alTail(scls), tname, stbl, seen, seenpats, true, sawgwild, canjtbl)
				}
			} else {
				vhit := xaAvlGet(alCat("__data_var:", sn), stbl)
				if (vhit == nil) {
					if alTruthy(hasg) {
						return xaMacAdtValidateScls(alTail(scls), tname, stbl, seen, seenpats, haswild, true, canjtbl)
					} else {
						return xaMacAdtValidateScls(alTail(scls), tname, stbl, seen, seenpats, true, sawgwild, canjtbl)
					}
				} else {
					vrec := alTail(vhit)
					vtname := alHead(vrec)
					if (!(alEqual(vtname, tname))) {
						panic(alCat("Match error: variant ", alCat(sn, alCat(" does not belong to data type ", tname))))
					} else {
						exp := xaListLen(nth(3, vrec))
						if (!(alEqual(exp, 0))) {
							panic(alCat("Match error: variant ", alCat(sn, alCat(" expects ", alCat(alStr(exp), " fields, got 0")))))
						} else if (!(xaSbHasP(sn, seen) == nil)) {
							panic(alCat("Match error: duplicate pattern for variant ", sn))
						} else if ((hasg == nil) && alTruthy(xaMacAdtPatInListP(pat, seenpats))) {
							panic(alCat("Match error: duplicate pattern for variant ", sn))
						} else {
							nj := func() any { if alTruthy(sawgwild) { return nil }; return canjtbl }()
							nseen := func() any { if alTruthy(hasg) { return seen }; return xaAvlPut(sn, true, seen) }()
							nspats := func() any { if alTruthy(hasg) { return seenpats }; return alCons(pat, seenpats) }()
							return xaMacAdtValidateScls(alTail(scls), tname, stbl, nseen, nspats, haswild, sawgwild, nj)
						}
					}
				}
			}
		} else {
			panic("Match error: invalid pattern in data match")
		}
	}
}

// Checks whether a top-level ADT pattern (or any `or` branch inside it) acts as a wildcard catch-all.
func xaMacAdtPatHasWildLoop(stk any, stbl any) any {
	if (stk == nil) {
		return nil
	} else {
		p := alHead(stk)
		rem := alTail(stk)
		if symbolp(p) {
			sn := stringDowncase(alStr(p))
			if (alEqual(sn, "_") ||
				alEqual(sn, "else") ||
				alEqual(sn, "t") ||
				(xaSbHasP(alCat("__data_var:", sn), stbl) == nil)) {
				return true
			} else {
				return xaMacAdtPatHasWildLoop(rem, stbl)
			}
		} else if (pairp(p) && symbolp(alHead(p)) && alEqual(stringDowncase(alStr(alHead(p))), "or")) {
			return xaMacAdtPatHasWildLoop(xaAppendFast(alTail(p), rem), stbl)
		} else {
			return xaMacAdtPatHasWildLoop(rem, stbl)
		}
	}
}

// Splits ADT `match` clauses at the first wildcard into leading variant arms (for `case`) and trailing fallbacks.
func xaMacAdtSplitWilds(scls any, stbl any, vacc any) any {
	if (scls == nil) {
		return alCons(reverse(vacc), nil)
	} else {
		scl := alHead(scls)
		if alTruthy(xaMacAdtPatHasWildLoop([]any{nth(0, scl)}, stbl)) {
			return alCons(reverse(vacc), scls)
		} else {
			return xaMacAdtSplitWilds(alTail(scls), stbl, alCons(scl, vacc))
		}
	}
}

// Flattens an `or`-pattern in an ADT arm and extracts field sub-clauses belonging to one variant.
func xaMacAdtCollectSubOr(alts any, vname any, hasg any, guard any, body any, acc any) any {
	if (alts == nil) {
		return acc
	} else {
		p := alHead(alts)
		if (pairp(p) && symbolp(alHead(p)) && alEqual(stringDowncase(alStr(alHead(p))), "or")) {
			return xaMacAdtCollectSubOr(xaAppendFast(alTail(p), alTail(alts)), vname, hasg, guard, body, acc)
		} else if (pairp(p) && symbolp(alHead(p)) && alEqual(stringDowncase(alStr(alHead(p))), vname)) {
			return xaMacAdtCollectSubOr(
				alTail(alts),
				vname,
				hasg,
				guard,
				body,
				alCons([]any{alTail(p), hasg, guard, body}, acc),
			)
		} else if (symbolp(p) && alEqual(stringDowncase(alStr(p)), vname)) {
			return xaMacAdtCollectSubOr(
				alTail(alts),
				vname,
				hasg,
				guard,
				body,
				alCons([]any{nil, hasg, guard, body}, acc),
			)
		} else {
			return xaMacAdtCollectSubOr(alTail(alts), vname, hasg, guard, body, acc)
		}
	}
}

// Collects all variant-prefix sub-clauses matching a specific ADT variant name.
func xaMacAdtCollectSubs(vcls any, vname any, acc any) any {
	if (vcls == nil) {
		return reverse(acc)
	} else {
		scl := alHead(vcls)
		pat := nth(0, scl)
		hasg := nth(1, scl)
		guard := nth(2, scl)
		body := nth(3, scl)
		if (pairp(pat) && symbolp(alHead(pat))) {
			hn := stringDowncase(alStr(alHead(pat)))
			if alEqual(hn, "or") {
				return xaMacAdtCollectSubs(
					alTail(vcls),
					vname,
					xaMacAdtCollectSubOr(alTail(pat), vname, hasg, guard, body, acc),
				)
			} else if alEqual(hn, vname) {
				return xaMacAdtCollectSubs(alTail(vcls), vname, alCons([]any{alTail(pat), hasg, guard, body}, acc))
			} else {
				return xaMacAdtCollectSubs(alTail(vcls), vname, acc)
			}
		} else if (symbolp(pat) && alEqual(stringDowncase(alStr(pat)), vname)) {
			return xaMacAdtCollectSubs(alTail(vcls), vname, alCons([]any{nil, hasg, guard, body}, acc))
		} else {
			return xaMacAdtCollectSubs(alTail(vcls), vname, acc)
		}
	}
}

// Compiles conjunctive field-pattern predicates for an ADT variant arm over `__xa_b_vec-ref` slots starting at 1.
func xaMacAdtFieldsEval(fargs any, vsym any, idx any, stbl any, gid any, tests any) any {
	if (fargs == nil) {
		return alCons(xaMacMkAnd(reverse(tests)), gid)
	} else {
		tr := xaMacPtEval(alHead(fargs), []any{alSym("__xa_b_vec-ref"), vsym, idx}, true, nil, stbl, gid)
		ntests := func() any { if alEq(alHead(tr), true) { return tests }; return alCons(alHead(tr), tests) }()
		return xaMacAdtFieldsEval(alTail(fargs), vsym, (idx + 1), stbl, alTail(tr), ntests)
	}
}

// Pushes variable-bearing ADT field subpatterns onto the binding worklist paired with typed field reads.
func xaMacAdtFieldsPush(fargs any, vsym any, idx any, vname any, stbl any, stk any) any {
	if (fargs == nil) {
		return stk
	} else {
		fa := alHead(fargs)
		nstk := func() any { if alTruthy(xaMacPatHasVarsP(fa)) { return alCons(alCons(fa, xaMacAdtFldProj(vsym, idx, vname, stbl)), stk) }; return stk }()
		return xaMacAdtFieldsPush(alTail(fargs), vsym, (idx + 1), vname, stbl, nstk)
	}
}

// Extracts `let*` variable bindings for all fields of the matched ADT variant that `xa-mac-adt-build-arms`
// records under `" ?mvar"`.
func xaMacAdtFieldsBnds(fargs any, vsym any, stbl any, gid any) any {
	stk := reverse(xaMacAdtFieldsPush(fargs, vsym, 1, xaSbGetVal(" ?mvar", stbl), stbl, nil))
	if (stk == nil) {
		return alCons(nil, gid)
	} else {
		return xaMacPbLoop(stk, true, nil, stbl, gid)
	}
}

// Checks whether any field pattern of an ADT variant arm contains a variable-bearing `or`-pattern.
func xaMacAdtFieldsHasOrVarsP(fargs any, stbl any) any {
	if (fargs == nil) {
		return nil
	} else if alTruthy(xaMacPatHasOrVarsP(alHead(fargs), true, stbl)) {
		return true
	} else {
		return xaMacAdtFieldsHasOrVarsP(alTail(fargs), stbl)
	}
}

// Compiles one `or`-free ADT variant sub-clause (with optional `:when` guard) into a conditional branch.
func xaMacAdtSubOneFlat(fargs any, hasg any, guard any, body any, vsym any, stbl any, gid any, nextAcc any) any {
	fr := xaMacAdtFieldsEval(fargs, vsym, 1, stbl, gid, nil)
	tst := alHead(fr)
	gid1 := alTail(fr)
	br := xaMacAdtFieldsBnds(fargs, vsym, stbl, gid1)
	bnds := alHead(br)
	gid2 := alTail(br)
	if (hasg == nil) {
		bexpr := func() any { if (bnds == nil) { return body }; return []any{alSym("let*"), bnds, body} }()
		return alCons(func() any { if alEq(tst, true) { return bexpr }; return []any{alSym("if"), tst, bexpr, nextAcc} }(), gid2)
	} else if (bnds == nil) {
		ft := func() any { if alEq(tst, true) { return guard }; return []any{alSym("and"), tst, guard} }()
		return alCons([]any{alSym("if"), ft, body, nextAcc}, gid2)
	} else {
		gc := []any{alSym("let*"), bnds, []any{alSym("if"), guard, true, nil}}
		ft := func() any { if alEq(tst, true) { return gc }; return []any{alSym("if"), tst, gc, nil} }()
		tb := []any{alSym("let*"), bnds, body}
		return alCons([]any{alSym("if"), ft, tb, nextAcc}, gid2)
	}
}

// Builds an `if` cascade over distributed ADT field-pattern disjuncts returning matched bindings on first hit.
func xaMacAdtSubOrVals(rfpats any, vsym any, succVals any, stbl any, gid any, acc any) any {
	if (rfpats == nil) {
		return alCons(acc, gid)
	} else {
		fa := alHead(rfpats)
		fr := xaMacAdtFieldsEval(fa, vsym, 1, stbl, gid, nil)
		tst := alHead(fr)
		gid1 := alTail(fr)
		br := xaMacAdtFieldsBnds(fa, vsym, stbl, gid1)
		bnds := alHead(br)
		gid2 := alTail(br)
		bexpr := func() any { if (bnds == nil) { return succVals }; return []any{alSym("let*"), bnds, succVals} }()
		nacc := func() any { if alEq(tst, true) { return bexpr }; return []any{alSym("if"), tst, bexpr, acc} }()
		return xaMacAdtSubOrVals(alTail(rfpats), vsym, succVals, stbl, gid2, nacc)
	}
}

// Strips the temporary `__xa_flds` wrapper symbol from distributed ADT field-list disjuncts.
func xaMacAdtSubDisjArgs(fdisjs any, acc any) any {
	if (fdisjs == nil) {
		return reverse(acc)
	} else {
		return xaMacAdtSubDisjArgs(alTail(fdisjs), alCons(alTail(alHead(fdisjs)), acc))
	}
}

// Lowers one ADT variant sub-clause, routing variable-bearing field `or`-patterns through `xa-mac-or-bind-once`.
func xaMacAdtSubOne(fargs any, hasg any, guard any, body any, vsym any, stbl any, gid any, nextAcc any) any {
	if (xaMacAdtFieldsHasOrVarsP(fargs, stbl) == nil) {
		return xaMacAdtSubOneFlat(fargs, hasg, guard, body, vsym, stbl, gid, nextAcc)
	} else {
		fpat := alCons(alSym("__xa_flds"), fargs)
		fdisjs := xaMacAdtSubDisjArgs(xaMacPatDistOrs([]any{fpat}, nil, 0), nil)
		vnames := reverse(xaMacAvlValsStk([]any{xaMacPatFlatVarsLoop(fargs, true, stbl, nil)}, nil))
		return xaMacOrBindOnce(fdisjs, vsym, true, vnames, hasg, guard, body, nextAcc, stbl, gid, true)
	}
}

// Bounded AST node counter. Walk each cdr spine directly and queue only nested pair heads.
func xaMacCountNodesSpine(e any, stk any, cnt any, maxcnt any) any {
	if (cnt > maxcnt) {
		return cnt
	} else if (!pairp(e)) {
		return xaMacCountNodesLim(stk, (cnt + 1), maxcnt)
	} else if pairp(alHead(e)) {
		return xaMacCountNodesSpine(alTail(e), alCons(alHead(e), stk), (cnt + 1), maxcnt)
	} else {
		return xaMacCountNodesSpine(alTail(e), stk, (cnt + 2), maxcnt)
	}
}

// Bounded explicit-stack AST node counter used to short-circuit sandbox size checks.
func xaMacCountNodesLim(stk any, cnt any, maxcnt any) any {
	if (stk == nil) {
		return cnt
	} else if (cnt > maxcnt) {
		return cnt
	} else {
		return xaMacCountNodesSpine(alHead(stk), alTail(stk), cnt, maxcnt)
	}
}

// Enforces the sandbox expansion size limit (`__sbx_nodelim`) to block exponential macro-expansion bombs.
func xaMacSbxChk(expr any, stbl any) any {
	hit := xaAvlGet("__sbx_nodelim", stbl)
	if (hit == nil) {
		return true
	} else {
		lim := alTail(hit)
		if (xaMacCountNodesLim([]any{expr}, 0, lim) > lim) {
			panic("Sandbox error: expanded expression too large")
		} else {
			return true
		}
	}
}

// Right-folds multiple sub-clauses for the same ADT variant into a fallback chain ending at `elsebody`.
func xaMacAdtSubchainLoop(rsubs any, vsym any, stbl any, gid any, acc any) any {
	if (rsubs == nil) {
		return alCons(acc, gid)
	} else {
		sc := alHead(rsubs)
		fargs := nth(0, sc)
		hasg := nth(1, sc)
		guard := nth(2, sc)
		body := xaMacMkProgn(nth(3, sc))
		sr := xaMacAdtSubOne(fargs, hasg, guard, body, vsym, stbl, gid, acc)
		_chk := xaMacSbxChk(alHead(sr), stbl)
		return xaMacAdtSubchainLoop(alTail(rsubs), vsym, stbl, alTail(sr), alHead(sr))
	}
}

// Emits `case` jump-table arms per ADT variant with runtime arity-corruption guards and fast direct `let` bindings.
func xaMacAdtBuildArms(vmeta any, vcls any, vsym any, stbl any, elsebody any, gid any, arms any) any {
	if (vmeta == nil) {
		return alCons(reverse(arms), gid)
	} else {
		vent := alHead(vmeta)
		vname := nth(0, vent)
		tagk := nth(1, vent)
		exp := xaListLen(nth(2, vent))
		subs := xaMacAdtCollectSubs(vcls, vname, nil)
		if (subs == nil) {
			return xaMacAdtBuildArms(alTail(vmeta), vcls, vsym, stbl, elsebody, gid, arms)
		} else {
			s0 := alHead(subs)
			if ((alTail(subs) == nil) &&
				(nth(1, s0) == nil) &&
				alTruthy(xaMacAdtSimpleFieldsP(nth(0, s0), stbl))) {
				bnds := xaMacAdtBuildBnds(nth(0, s0), vsym, 1, vname, stbl, nil)
				bexpr := xaMacMkProgn(nth(3, s0))
				armbody0 := func() any { if (bnds == nil) { return bexpr }; return []any{alSym("let"), bnds, bexpr} }()
				armbody := []any{
					alSym("if"),
					[]any{alSym("__xa_b_fx="), []any{alSym("__xa_b_vec-len"), vsym}, (exp + 1)},
					armbody0,
					[]any{alSym("__xa_b_error"), "Match error: corrupted ADT arity"},
				}
				arm := []any{[]any{tagk}, armbody}
				return xaMacAdtBuildArms(alTail(vmeta), vcls, vsym, stbl, elsebody, gid, alCons(arm, arms))
			} else {
				cr := xaMacAdtSubchainLoop(reverse(subs), vsym, xaAvlPut(" ?mvar", vname, stbl), gid, elsebody)
				armbody := []any{
					alSym("if"),
					[]any{alSym("__xa_b_fx="), []any{alSym("__xa_b_vec-len"), vsym}, (exp + 1)},
					alHead(cr),
					[]any{alSym("__xa_b_error"), "Match error: corrupted ADT arity"},
				}
				arm := []any{[]any{tagk}, armbody}
				return xaMacAdtBuildArms(alTail(vmeta), vcls, vsym, stbl, elsebody, alTail(cr), alCons(arm, arms))
			}
		}
	}
}

// Pushes `or`-pattern alternatives onto the duplicate-variable checker worklist, capping expansion at 64 branches.
func xaMacPatDupPushOr(args any, rem any, seen any, alts any, brcnt any) any {
	if (args == nil) {
		return alCons(alts, brcnt)
	} else {
		nb := (brcnt + 1)
		if (nb > 64) {
			panic("Match error: pattern or-expansion limit exceeded")
		} else {
			return xaMacPatDupPushOr(
				alTail(args),
				rem,
				seen,
				alCons(alCons(alCons(alHead(args), rem), seen), alts),
				nb,
			)
		}
	}
}

// Explicit-stack checker verifying no match pattern binds the same variable twice along any `or` path.
func xaMacPatDupLoop(stk any, seen any, alts any, allowAdt any, stbl any, brcnt any, orsteps any, steps any) any {
	if (steps > 65536) {
		panic("Match pattern complexity limit exceeded")
	} else {
		nsteps := (steps + 1)
		if (stk == nil) {
			if (alts == nil) {
				return true
			} else {
				nx := alHead(alts)
				return xaMacPatDupLoop(alHead(nx), alTail(nx), alTail(alts), allowAdt, stbl, brcnt, orsteps, nsteps)
			}
		} else {
			p := alHead(stk)
			rem := alTail(stk)
			if alTruthy(func() any { if alTruthy(xaMacPatIsVarP(p)) { return func() any { if alTruthy(allowAdt) { return (xaSbHasP(alCat("__data_var:", stringDowncase(alStr(p))), stbl) == nil) }; return true }() }; return nil }()) {
				nm := alStr(p)
				low := stringDowncase(nm)
				if (!(xaSbHasP(low, seen) == nil)) {
					panic(alCat("Match error: duplicate pattern variable ", nm))
				} else {
					return xaMacPatDupLoop(rem, xaAvlPut(low, true, seen), alts, allowAdt, stbl, brcnt, orsteps, nsteps)
				}
			} else if (pairp(p) == nil) {
				return xaMacPatDupLoop(rem, seen, alts, allowAdt, stbl, brcnt, orsteps, nsteps)
			} else {
				hd := alHead(p)
				if (symbolp(hd) == nil) {
					return xaMacPatDupLoop(rem, seen, alts, allowAdt, stbl, brcnt, orsteps, nsteps)
				} else {
					hn := stringDowncase(alStr(hd))
					if (xaProperListP(alTail(p)) == nil) {
						panic(func() any { if alEqual(hn, "or") { return "match: invalid or pattern" }; return "match: invalid pattern list" }())
					} else if alEqual(hn, "quote") {
						if (pairp(alTail(p)) && (alTail(alTail(p)) == nil)) {
							return xaMacPatDupLoop(rem, seen, alts, allowAdt, stbl, brcnt, orsteps, nsteps)
						} else {
							panic("Match error: quote pattern expects 1 argument")
						}
					} else if alEqual(hn, "__xa_vec_lit") {
						return xaMacPatDupLoop(rem, seen, alts, allowAdt, stbl, brcnt, orsteps, nsteps)
					} else if alEqual(hn, "or") {
						nos := (orsteps + 1)
						if (nos > 512) {
							panic("Match error: pattern or-expansion limit exceeded")
						} else if (alTail(p) == nil) {
							return xaMacPatDupLoop(rem, seen, alts, allowAdt, stbl, brcnt, nos, nsteps)
						} else {
							pr := xaMacPatDupPushOr(alTail(alTail(p)), rem, seen, alts, brcnt)
							return xaMacPatDupLoop(
								alCons(alHead(alTail(p)), rem),
								seen,
								alHead(pr),
								allowAdt,
								stbl,
								alTail(pr),
								nos,
								nsteps,
							)
						}
					} else {
						return xaMacPatDupLoop(
							xaRevPrepend(alTail(p), rem),
							seen,
							alts,
							allowAdt,
							stbl,
							brcnt,
							orsteps,
							nsteps,
						)
					}
				}
			}
		}
	}
}

// Enforces duplicate-variable and `or`-variable-consistency invariants across every clause of a `match`.
func xaMacCheckClauseDups(scls any, allowAdt any, stbl any) any {
	if (scls == nil) {
		return true
	} else {
		cl := alHead(scls)
		_ok := func() any { if pairp(cl) { return xaMacPatDupLoop([]any{alHead(cl)}, nil, nil, allowAdt, stbl, 1, 0, 0) }; return true }()
		_orok := func() any { if pairp(cl) { return xaMacCheckOrVarsPat(alHead(cl), allowAdt, stbl) }; return true }()
		return xaMacCheckClauseDups(alTail(scls), allowAdt, stbl)
	}
}

// Tests whether an ADT `or`-pattern spans more than one variant, disabling single-variant `case` grouping.
func xaMacAdtOrMultiP(alts any, seen any) any {
	if (alts == nil) {
		return nil
	} else {
		p := alHead(alts)
		if (pairp(p) && symbolp(alHead(p))) {
			hn := stringDowncase(alStr(alHead(p)))
			if alEqual(hn, "or") {
				return xaMacAdtOrMultiP(xaAppendFast(alTail(p), alTail(alts)), seen)
			} else if (seen == nil) {
				return xaMacAdtOrMultiP(alTail(alts), hn)
			} else if alEqual(hn, seen) {
				return xaMacAdtOrMultiP(alTail(alts), seen)
			} else {
				return true
			}
		} else if symbolp(p) {
			sn := stringDowncase(alStr(p))
			if (seen == nil) {
				return xaMacAdtOrMultiP(alTail(alts), sn)
			} else if alEqual(sn, seen) {
				return xaMacAdtOrMultiP(alTail(alts), seen)
			} else {
				return true
			}
		} else {
			return true
		}
	}
}

// Forces sequential lowering when grouping an OR arm by tag could change its guard or alternative order.
func xaMacAdtNeedsSequentialOrP(vcls any, stbl any) any {
	if (vcls == nil) {
		return nil
	} else {
		pat := nth(0, alHead(vcls))
		if (pairp(pat) && symbolp(alHead(pat)) && alEqual(stringDowncase(alStr(alHead(pat))), "or")) {
			if (alTruthy(nth(1, alHead(vcls))) || alTruthy(xaMacAdtOrMultiP(alTail(pat), nil))) {
				return true
			} else {
				return xaMacAdtNeedsSequentialOrP(alTail(vcls), stbl)
			}
		} else {
			return xaMacAdtNeedsSequentialOrP(alTail(vcls), stbl)
		}
	}
}

// Counts unquoted occurrences of a placeholder symbol to check whether `case` arms fall back to the `else` expression.
func xaMacCountSymLoop(stk any, target any, cnt any) any {
	if (stk == nil) {
		return cnt
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if alEq(e, target) {
			return xaMacCountSymLoop(rem, target, (cnt + 1))
		} else if pairp(e) {
			hd := alHead(e)
			if (symbolp(hd) &&
				(alEqual(stringDowncase(alStr(hd)), "quote") || alEqual(alStr(hd), "__xa_vec_lit"))) {
				return xaMacCountSymLoop(rem, target, cnt)
			} else {
				return xaMacCountSymLoop(alCons(alHead(e), alCons(alTail(e), rem)), target, cnt)
			}
		} else {
			return xaMacCountSymLoop(rem, target, cnt)
		}
	}
}

// Explicit-stack rewriter substituting the `else` placeholder symbol inside generated ADT `case` arms.
func xaMacSubstSymEval(expr any, target any, rep any, kstk any) any {
	if alEq(expr, target) {
		return xaMacSubstSymCont(rep, target, rep, kstk)
	} else if pairp(expr) {
		hd := alHead(expr)
		if (symbolp(hd) &&
			(alEqual(stringDowncase(alStr(hd)), "quote") || alEqual(alStr(hd), "__xa_vec_lit"))) {
			return xaMacSubstSymCont(expr, target, rep, kstk)
		} else {
			return xaMacSubstSymEval(hd, target, rep, alCons([]any{0, alTail(expr)}, kstk))
		}
	} else {
		return xaMacSubstSymCont(expr, target, rep, kstk)
	}
}

// Continuation step of `xa-mac-subst-sym-eval` rebuilding cons cells bottom-up.
func xaMacSubstSymCont(val any, target any, rep any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		if alEqual(alHead(fr), 0) {
			return xaMacSubstSymEval(nth(1, fr), target, rep, alCons([]any{1, val}, rem))
		} else {
			return xaMacSubstSymCont(alCons(nth(1, fr), val), target, rep, rem)
		}
	}
}

// Main `match` macro expander: typed matches and arms with record or type patterns go to `xa-mpat-expand-match`;
// every other match expands exactly as before through `xa-mac-expand-match-base`.
func xaMacExpandMatch(scrut any, clauses any, stbl any, gid any) any {
	scls := xaMacSplitAllClauses(clauses, nil)
	kind := xaMpatMatchKind(scls, stbl)
	if (kind == nil) {
		return xaMacExpandMatchBase(scrut, xaMpatDesynClauses(clauses, nil), stbl, gid)
	} else {
		return xaMpatExpandMatch(scrut, scls, stbl, gid, kind)
	}
}

// Untyped `match` expander: validates patterns, checks ADT exhaustiveness, and emits a tag `case` table
// or `if` chain.
func xaMacExpandMatchBase(scrut any, clauses any, stbl0 any, gid0 any) any {
	scls0 := xaMacSplitAllClauses(clauses, nil)
	adt := xaMacAdtDetect(clauses, stbl0)
	allowAdt := alOr((!(adt == nil)), func() any { return xaMacHasAnyAdtP(clauses, stbl0) })
	_dup := xaMacCheckClauseDups(scls0, allowAdt, stbl0)
	gp := xaMacGensym(gid0)
	vsym := alHead(gp)
	gid1 := alTail(gp)
	srt := xaMacScrutRawt(scrut, stbl0)
	stbl := func() any { if (srt == nil) { return stbl0 }; return xaAvlPut(alCat(" ?mvty:", alStr(vsym)), srt, stbl0) }()
	res := func() any {
		if (adt == nil) {
			cr := xaMacMatchSclsLoop(reverse(scls0), vsym, allowAdt, stbl, gid1, nil)
			return alCons([]any{alSym("let"), []any{[]any{vsym, scrut}}, alHead(cr)}, alTail(cr))
		} else {
			tname := alHead(adt)
			vmeta := nth(1, adt)
			scls := xaMacAdtNormScls(scls0, nil)
			vres := xaMacAdtValidateScls(scls, tname, stbl, nil, nil, nil, nil, true)
			seen := nth(0, vres)
			haswild := nth(1, vres)
			canjtbl := nth(2, vres)
			targs := xaMacScrutTargs(scrut, tname, stbl)
			_ok := func() any { if (haswild == nil) { return xaMacAdtCheckExhaust(vmeta, seen, tname, scls, targs, stbl) }; return true }()
			sp := func() any { if alTruthy(canjtbl) { return xaMacAdtSplitWilds(scls, stbl, nil) }; return nil }()
			if ((canjtbl == nil) || alTruthy(xaMacAdtNeedsSequentialOrP(alHead(sp), stbl))) {
				cr := xaMacMatchSclsLoop(
					reverse(scls),
					vsym,
					true,
					stbl,
					gid1,
					func() any { if alTruthy(haswild) { return nil }; return []any{alSym("__xa_b_error"), "Match failure"} }(),
				)
				return alCons([]any{alSym("let"), []any{[]any{vsym, scrut}}, alHead(cr)}, alTail(cr))
			} else {
				vcls := alHead(sp)
				wcls := alTail(sp)
				egp := xaMacGensym(gid1)
				esym := alHead(egp)
				ar := xaMacAdtBuildArms(vmeta, vcls, vsym, stbl, esym, alTail(egp), nil)
				scnt := xaMacCountSymLoop([]any{alHead(ar)}, esym, 0)
				if ((scnt > 0) && (!(wcls == nil))) {
					cr := xaMacMatchSclsLoop(
						reverse(scls),
						vsym,
						true,
						stbl,
						alTail(egp),
						func() any { if alTruthy(haswild) { return nil }; return []any{alSym("__xa_b_error"), "Match failure"} }(),
					)
					return alCons([]any{alSym("let"), []any{[]any{vsym, scrut}}, alHead(cr)}, alTail(cr))
				} else {
					er := func() any {
						if (wcls == nil) {
							return alCons([]any{alSym("__xa_b_error"), "Match failure"}, alTail(ar))
						} else {
							return xaMacMatchSclsLoop(
								reverse(wcls),
								vsym,
								true,
								stbl,
								alTail(ar),
								func() any { if alTruthy(haswild) { return nil }; return []any{alSym("__xa_b_error"), "Match failure"} }(),
							)
						}
					}()
					elsebody := alHead(er)
					arms2 := func() any { if alEqual(scnt, 0) { return alHead(ar) }; return xaMacSubstSymEval(alHead(ar), esym, elsebody, nil) }()
					tagexpr := []any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("__xa_b_vecp"), vsym},
							[]any{alSym("__xa_b_fx>="), []any{alSym("__xa_b_vec-len"), vsym}, 1},
						},
						[]any{alSym("__xa_b_vec-ref"), vsym, 0},
						-1,
					}
					caseexpr := alCons(alSym("case"), alCons(tagexpr, xaAppendFast(arms2, []any{[]any{alSym("else"), elsebody}})))
					return alCons([]any{alSym("let"), []any{[]any{vsym, scrut}}, caseexpr}, alTail(er))
				}
			}
		}
	}()
	_chk := xaMacSbxChk(alHead(res), stbl)
	return res
}

// Explicit-stack continuation helper recursively macro-expanding every element of a list.
func xaMacRwList(xs any, kstk any, stbl any, gid any) any {
	if (xs == nil) {
		return xaMacRwCont(nil, kstk, stbl, gid)
	} else {
		return xaMacRwEval(alHead(xs), alCons([]any{0, nil, alTail(xs)}, kstk), stbl, gid)
	}
}

// Explicit-stack continuation helper macro-expanding `case` clause bodies while leaving key datums intact.
// Delegates to `xa-mac-rw-clauses-mode` with `pat-p` nil so literal `case` datum keys never shadow `map`.
func xaMacRwClauses(cls any, kstk any, stbl any, gid any) any {
	if (cls == nil) {
		return xaMacRwCont(nil, kstk, stbl, gid)
	} else {
		return xaMacRwClausesMode(cls, nil, kstk, stbl, gid)
	}
}

// Validates a typed `let`/`let*` binder `((x T) init)` and returns `(unique-base . raw-type)` so macro
// expansion preserves the declared type for `xa-gtyp-*` checking.
// Strips a leading `!` from a unique container type symbol or parameterized form (for `(? !T)` binders).
// local
func xaStripUniqType(typ any) any {
	if symbolp(typ) {
		return alSym(alSub(alStr(typ), 1, alLen(alStr(typ))))
	} else if (pairp(typ) && symbolp(alHead(typ))) {
		return alCons(alSym(alSub(alStr(alHead(typ)), 1, alLen(alStr(alHead(typ))))), alTail(typ))
	} else {
		return typ
	}
}

// Validates a typed `let`/`let*` binder `((x T) init)` and returns `(cons utyp stripped-type)` (`utyp` is the
// base container name for `!T` and `(? !T)`, else nil).
func xaMacRwBndTypeIn(b any, stbl any) any {
	if (pairp(b) && pairp(alHead(b))) {
		lhs := alHead(b)
		if ((symbolp(alHead(lhs)) == nil) ||
			(pairp(alTail(lhs)) == nil) ||
			(!(alTail(alTail(lhs)) == nil))) {
			panic("Invalid typed binding in let/let*")
		} else {
			rawt := nth(1, lhs)
			_vchk := xaChkNotValuesType(rawt)
			fntp := func() any {
				if (stbl == nil) {
					return nil
				} else {
					h := xaAvlGet("__fn_tparams", stbl)
					if (h == nil) {
						return nil
					} else {
						return alTail(h)
					}
				}
			}()
			optU := alAnd(
				pairp(rawt),
				func() any {
					return alAnd(
						symbolp(alHead(rawt)),
						func() any {
							return alAnd(
								alEqual(alStr(alHead(rawt)), "?"),
								func() any {
									return alAnd(
										pairp(alTail(rawt)),
										func() any {
											return alAnd((alTail(alTail(rawt)) == nil), func() any { return xaTypeIsUniqueP(nth(1, rawt)) })
										},
									)
								},
							)
						},
					)
				},
			)
			chkT := func() any { if alTruthy(optU) { return []any{alSym("?"), xaStripUniqType(nth(1, rawt))} }; return rawt }()
			_chk := xaNormTypeValIn(chkT, stbl, nil, fntp, true)
			_bchk := xaBorChkNotHere(rawt)
			utyp := func() any {
				if alTruthy(optU) {
					return xaTypeUniqueBase(nth(1, rawt))
				} else if alTruthy(xaTypeIsUniqueP(rawt)) {
					return xaTypeUniqueBase(rawt)
				} else {
					return nil
				}
			}()
			return alCons(utyp, chkT)
		}
	} else {
		return nil
	}
}

// Validates a typed `let`/`let*` binder `((x T) init)` and returns the base container name when `T` is `!T`.
func xaMacRwBndUniqueIn(b any, stbl any) any {
	ti := xaMacRwBndTypeIn(b, stbl)
	if (ti == nil) {
		return nil
	} else {
		return alHead(ti)
	}
}

// Explicit-stack macro rewriter for `let`/`let*` that strips/checks binder types and tags `!T` bindings
// with `__xa_uniq`.
func xaMacRwLet(hd any, args any, kstk any, stbl any, gid any) any {
	bnds := alHead(args)
	body := alTail(args)
	if (bnds == nil) {
		return xaMacRwList(body, alCons([]any{1, []any{hd, nil}}, kstk), stbl, gid)
	} else {
		b0 := alHead(bnds)
		return xaMacRwEval(
			nth(1, b0),
			alCons([]any{2, hd, nil, alTail(bnds), body, xaMacBndVar(b0), xaMacRwBndTypeIn(b0, stbl)}, kstk),
			stbl,
			gid,
		)
	}
}

// Explicit-stack macro rewriter expanding all test and body expressions of a `cond` form.
func xaMacRwCond(hd any, args any, kstk any, stbl any, gid any) any {
	if (args == nil) {
		return xaMacRwCont([]any{hd}, kstk, stbl, gid)
	} else {
		k1 := alCons([]any{1, []any{hd}}, kstk)
		return xaMacRwList(alHead(args), alCons([]any{3, nil, alTail(args)}, k1), stbl, gid)
	}
}

// Parses `recv-match` clauses (patterns, `:when` guards, and final `((:after ms) ...)` timeout) with syntax checks.
func xaMacParseRecvRaw(clauses any, seenAfter any, pcls any, afterSpec any) any {
	if (clauses == nil) {
		if ((pcls == nil) && (seenAfter == nil)) {
			panic("recv-match: expected at least one clause")
		} else {
			return []any{reverse(pcls), seenAfter, afterSpec}
		}
	} else if (pairp(clauses) == nil) {
		panic("Malformed recv-match: improper argument list")
	} else {
		cl := alHead(clauses)
		if ((pairp(cl) == nil) || (xaProperListP(cl) == nil)) {
			panic("recv-match: invalid clause")
		} else if alTruthy(seenAfter) {
			panic("recv-match: :after clause must be last")
		} else {
			c0 := alHead(cl)
			if (symbolp(c0) && alEqual(stringDowncase(alStr(c0)), ":after")) {
				panic("recv-match: :after clause must be ((:after timeout-ms) body...)")
			} else if (pairp(c0) && symbolp(alHead(c0)) && alEqual(stringDowncase(alStr(alHead(c0))), ":after")) {
				if ((pairp(alTail(c0)) == nil) || (!(alTail(alTail(c0)) == nil))) {
					panic("recv-match: :after expects 1 timeout expression")
				} else {
					return xaMacParseRecvRaw(alTail(clauses), true, pcls, alCons(nth(1, c0), alTail(cl)))
				}
			} else {
				crest := alTail(cl)
				if (pairp(crest) &&
					symbolp(alHead(crest)) &&
					alEqual(stringDowncase(alStr(alHead(crest))), ":when")) {
					if (pairp(alTail(crest)) == nil) {
						panic("recv-match: :when expects guard expression")
					} else {
						item := []any{xaMacNormTopElse(c0), true, nth(1, crest), alTail(alTail(crest))}
						return xaMacParseRecvRaw(alTail(clauses), nil, alCons(item, pcls), afterSpec)
					}
				} else {
					item := []any{xaMacNormTopElse(c0), nil, true, crest}
					return xaMacParseRecvRaw(alTail(clauses), nil, alCons(item, pcls), afterSpec)
				}
			}
		}
	}
}

// Encodes parsed `recv-match` clauses as pseudo-clauses so `xa-mac-rw-clauses` expands guards and bodies uniformly.
func xaMacRecvToClausesLoop(pcls any, acc any) any {
	if (pcls == nil) {
		return reverse(acc)
	} else {
		cl := alHead(pcls)
		enc := alCons([]any{alHead(cl), nth(1, cl)}, alCons(nth(2, cl), nth(3, cl)))
		return xaMacRecvToClausesLoop(alTail(pcls), alCons(enc, acc))
	}
}

// Appends any `:after` timeout arm under `__xa_after_tag` onto the encoded `recv-match` clause list.
func xaMacRecvToClauses(parsed any) any {
	base := xaMacRecvToClausesLoop(alHead(parsed), nil)
	if alTruthy(nth(1, parsed)) {
		return xaAppendFast(base, []any{alCons([]any{alSym("__xa_after_tag")}, nth(2, parsed))})
	} else {
		return base
	}
}

// Scans `recv-match` pattern heads for ADT variants to enable ADT pattern matching on mailbox messages.
func xaMacAdtDetectRecv(pcls any, stbl any) any {
	if (pcls == nil) {
		return nil
	} else {
		cl := alHead(pcls)
		hit := xaMacAdtDetectPat([]any{alHead(alHead(cl))}, stbl)
		if (hit == nil) {
			return xaMacAdtDetectRecv(alTail(pcls), stbl)
		} else {
			return hit
		}
	}
}

// Separates expanded `recv-match` pattern clauses from the optional `__xa_after_tag` timeout arm.
func xaMacRecvSplitAfter(rws any, pacc any) any {
	if (rws == nil) {
		return []any{reverse(pacc), nil, nil}
	} else {
		cl := alHead(rws)
		if alEqual(alHead(alHead(cl)), alSym("__xa_after_tag")) {
			return []any{reverse(pacc), true, alTail(cl)}
		} else {
			return xaMacRecvSplitAfter(alTail(rws), alCons(cl, pacc))
		}
	}
}

// Emits the AST loop restoring skipped message envelopes to the actor stash in original arrival order.
func xaMacRecvStashExpr(qsym any, sksym any) any {
	return []any{
		alSym("progn"),
		[]any{
			alSym("__xa_while"),
			[]any{alSym("__xa_b_pairp"), sksym},
			[]any{
				alSym("progn"),
				[]any{
					alSym("__xa_setq"),
					qsym,
					[]any{alSym("__xa_b_cons"), []any{alSym("__xa_b_car"), sksym}, qsym},
				},
				[]any{alSym("__xa_setq"), sksym, []any{alSym("__xa_b_cdr"), sksym}},
			},
		},
		[]any{alSym("__xa_recv_stash_put"), qsym},
	}
}

// Wraps a `recv-match` `:when` guard: installs the skipped, peeked and remaining stash envelopes in `TLS[65480]` FIFO
// order (enveloping an MPSC message once), then reconciles the post-guard stash purely by envelope identity. The
// installed view is cached in the view symbol (rsyms 10) and reused while it stays exact (skipping a message keeps
// its content), so a scan of N messages whose guards all run builds the view once instead of N times.
func xaMacRecvGuardWrap(rguard any, rsyms any, gid any) any {
	mgsym := nth(0, rsyms)
	qsym := nth(1, rsyms)
	sksym := nth(2, rsyms)
	stlsym := nth(5, rsyms)
	q0oksym := nth(7, rsyms)
	mesym := nth(9, rsyms)
	vwsym := nth(10, rsyms)
	g0 := xaMacGensym(gid)
	accsym := alHead(g0)
	g1 := xaMacGensym(alTail(g0))
	tmpsym := alHead(g1)
	g2 := xaMacGensym(alTail(g1))
	savedsym := alHead(g2)
	g3 := xaMacGensym(alTail(g2))
	gvsym := alHead(g3)
	g4 := xaMacGensym(alTail(g3))
	postsym := alHead(g4)
	g5 := xaMacGensym(alTail(g4))
	sfsym := alHead(g5)
	g6 := xaMacGensym(alTail(g5))
	cursym := alHead(g6)
	g7 := xaMacGensym(alTail(g6))
	nsksym := alHead(g7)
	buildSaved := []any{
		alSym("let"),
		[]any{[]any{accsym, []any{alSym("__xa_b_cons"), mesym, qsym}}, []any{tmpsym, sksym}},
		[]any{
			alSym("__xa_while"),
			[]any{alSym("__xa_b_pairp"), tmpsym},
			[]any{
				alSym("progn"),
				[]any{
					alSym("__xa_setq"),
					accsym,
					[]any{alSym("__xa_b_cons"), []any{alSym("__xa_b_car"), tmpsym}, accsym},
				},
				[]any{alSym("__xa_setq"), tmpsym, []any{alSym("__xa_b_cdr"), tmpsym}},
			},
		},
		accsym,
	}
	reconcile := []any{
		alSym("let"),
		[]any{[]any{sfsym, savedsym}, []any{cursym, postsym}, []any{nsksym, nil}},
		[]any{alSym("__xa_setq"), q0oksym, nil},
		[]any{alSym("__xa_setq"), vwsym, nil},
		[]any{
			alSym("__xa_while"),
			[]any{
				alSym("and"),
				[]any{alSym("__xa_b_pairp"), cursym},
				[]any{alSym("__xa_b_not"), []any{alSym("__xa_b_eq"), []any{alSym("__xa_b_car"), sfsym}, mesym}},
			},
			[]any{
				alSym("if"),
				[]any{alSym("__xa_b_eq"), []any{alSym("__xa_b_car"), cursym}, []any{alSym("__xa_b_car"), sfsym}},
				[]any{
					alSym("progn"),
					[]any{
						alSym("__xa_setq"),
						nsksym,
						[]any{alSym("__xa_b_cons"), []any{alSym("__xa_b_car"), cursym}, nsksym},
					},
					[]any{alSym("__xa_setq"), cursym, []any{alSym("__xa_b_cdr"), cursym}},
					[]any{alSym("__xa_setq"), sfsym, []any{alSym("__xa_b_cdr"), sfsym}},
				},
				[]any{alSym("__xa_setq"), sfsym, []any{alSym("__xa_b_cdr"), sfsym}},
			},
		},
		[]any{alSym("__xa_setq"), sksym, nsksym},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("__xa_b_pairp"), cursym},
				[]any{alSym("__xa_b_eq"), []any{alSym("__xa_b_car"), cursym}, mesym},
			},
			[]any{alSym("__xa_setq"), qsym, []any{alSym("__xa_b_cdr"), cursym}},
			[]any{
				alSym("progn"),
				[]any{alSym("__xa_setq"), stlsym, true},
				[]any{alSym("__xa_setq"), qsym, cursym},
			},
		},
	}
	wrapped := []any{
		alSym("progn"),
		[]any{
			alSym("if"),
			mesym,
			nil,
			[]any{alSym("__xa_setq"), mesym, []any{alSym("__xa_b_cons"), mgsym, nil}},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					savedsym,
					[]any{
						alSym("progn"),
						[]any{alSym("if"), vwsym, nil, []any{alSym("__xa_setq"), vwsym, buildSaved}},
						vwsym,
					},
				},
			},
			[]any{alSym("__xa_recv_stash_put"), savedsym},
			[]any{
				alSym("let"),
				[]any{[]any{gvsym, rguard}},
				[]any{
					alSym("let"),
					[]any{[]any{postsym, []any{alSym("__xa_recv_stash_take")}}},
					[]any{alSym("if"), []any{alSym("__xa_b_eq"), postsym, savedsym}, nil, reconcile},
				},
				gvsym,
			},
		},
	}
	return alCons(wrapped, alTail(g7))
}

// Checks whether any parsed `recv-match` pattern clause carries a `:when` guard.
func xaMacRecvHasGuardP(pcls any) any {
	if (pcls == nil) {
		return nil
	} else if alTruthy(nth(1, alHead(alHead(pcls)))) {
		return true
	} else {
		return xaMacRecvHasGuardP(alTail(pcls))
	}
}

// Returns list of pattern variable symbols for a `recv-match` pattern.
func xaMacRecvPvars(pat any, allowAdt any, stbl any) any {
	return xaMacStrsToSyms(
		reverse(xaMacAvlValsStk([]any{xaMacPatFlatVarsLoop([]any{pat}, allowAdt, stbl, nil)}, nil)),
		nil,
	)
}

// Generates gensym capture temporaries for each pattern variable.
func xaMacRecvGenCaps(pvars any, gid any, acc any) any {
	if (pvars == nil) {
		return alCons(reverse(acc), gid)
	} else {
		g := xaMacGensym(gid)
		return xaMacRecvGenCaps(alTail(pvars), alTail(g), alCons(alHead(g), acc))
	}
}

// Builds `__xa_setq` capture chain copying pattern variables into their capture temps.
func xaMacRecvCapSetqs(pvars any, caps any, acc any) any {
	if (pvars == nil) {
		return reverse(acc)
	} else {
		return xaMacRecvCapSetqs(
			alTail(pvars),
			alTail(caps),
			alCons([]any{alSym("__xa_setq"), alHead(caps), alHead(pvars)}, acc),
		)
	}
}

// Accumulates `(cap nil)` let-bindings for capture temporaries.
func xaMacRecvAccCapbnds(caps any, acc any) any {
	if (caps == nil) {
		return acc
	} else {
		return xaMacRecvAccCapbnds(alTail(caps), alCons([]any{alHead(caps), nil}, acc))
	}
}

// Zips pattern variable symbols and capture temps into `((v1 cap1) ...)` let-bindings.
func xaMacRecvZipBnds(pvars any, caps any, acc any) any {
	if (pvars == nil) {
		return reverse(acc)
	} else {
		return xaMacRecvZipBnds(alTail(pvars), alTail(caps), alCons([]any{alHead(pvars), alHead(caps)}, acc))
	}
}

// Wraps a clause body in a `let` rebinding pattern variables from their capture temporaries.
func xaMacRecvRebindBody(pvars any, caps any, bexpr any) any {
	if (pvars == nil) {
		return bexpr
	} else {
		return []any{alSym("let"), xaMacRecvZipBnds(pvars, caps, nil), bexpr}
	}
}

// Tail-recursively folds reversed dispatch entries into an `if`-chain dispatching on `armsym`.
func xaMacRecvBuildDispatchLoop(rdinfo any, armsym any, acc any) any {
	if (rdinfo == nil) {
		return acc
	} else {
		entry := alHead(rdinfo)
		aidx := alHead(entry)
		pvars := nth(1, entry)
		caps := nth(2, entry)
		bexpr := nth(3, entry)
		rbody := xaMacRecvRebindBody(pvars, caps, bexpr)
		return xaMacRecvBuildDispatchLoop(
			alTail(rdinfo),
			armsym,
			[]any{alSym("if"), []any{alSym("__xa_b_eq"), armsym, aidx}, rbody, acc},
		)
	}
}

// Builds an `if`-chain dispatching on `armsym` to evaluate each clause body in tail position.
// When `has-fb` is nil, the last arm becomes the unconditional else branch (no dead-nil residual).
func xaMacRecvBuildDispatch(dinfo any, armsym any, hasFb any, fallback any) any {
	if (dinfo == nil) {
		return fallback
	} else {
		rd := reverse(dinfo)
		if alTruthy(hasFb) {
			return xaMacRecvBuildDispatchLoop(rd, armsym, fallback)
		} else {
			lastE := alHead(rd)
			lastBody := xaMacRecvRebindBody(nth(1, lastE), nth(2, lastE), nth(3, lastE))
			return xaMacRecvBuildDispatchLoop(alTail(rd), armsym, lastBody)
		}
	}
}

// Compiles `recv-match` arms with TCO: pattern tests capture variables and set an arm index inside the loop,
// then clause bodies execute in tail position after the loop via dispatch on the arm index.
func xaMacRecvClausesLoop(rcls any, rsyms any, anyG any, allowAdt any, stbl any, gid any, acc any, aidx any, dacc any, capbnds any) any {
	if (rcls == nil) {
		mexpr := func() any {
			if (acc == nil) {
				return nil
			} else if (alTail(acc) == nil) {
				return alHead(acc)
			} else {
				return alCons(alSym("or"), acc)
			}
		}()
		return []any{mexpr, gid, reverse(dacc), reverse(capbnds)}
	} else {
		mgsym := nth(0, rsyms)
		qsym := nth(1, rsyms)
		sksym := nth(2, rsyms)
		rssym := nth(3, rsyms)
		dnsym := nth(4, rsyms)
		stlsym := nth(5, rsyms)
		q0sym := nth(6, rsyms)
		q0oksym := nth(7, rsyms)
		fromqsym := nth(8, rsyms)
		cl := alHead(rcls)
		hdr := alHead(cl)
		pat := alHead(hdr)
		hasg := nth(1, hdr)
		rguard0 := alHead(alTail(cl))
		rbody := alTail(alTail(cl))
		_dup := xaMacPatDupLoop([]any{pat}, nil, nil, allowAdt, stbl, 1, 0, 0)
		_orok := xaMacCheckOrVarsPat(pat, allowAdt, stbl)
		bexpr0 := xaMacMkProgn(rbody)
		pvars := xaMacRecvPvars(pat, allowAdt, stbl)
		gc := xaMacRecvGenCaps(pvars, gid, nil)
		caps := alHead(gc)
		gid1 := alTail(gc)
		capSetqs := xaMacRecvCapSetqs(pvars, caps, nil)
		act := alCons(alSym("progn"), alCons([]any{
			alSym("if"),
			[]any{alSym("and"), []any{alSym("__xa_b_not"), fromqsym}, q0oksym},
			[]any{alSym("__xa_recv_stash_put"), q0sym},
			xaMacRecvStashExpr(qsym, sksym),
		}, xaAppendFast(
			capSetqs,
			[]any{[]any{alSym("__xa_setq"), rssym, aidx}, []any{alSym("__xa_setq"), dnsym, true}, true},
		)))
		gw := func() any { if alTruthy(hasg) { return xaMacRecvGuardWrap(rguard0, rsyms, gid1) }; return alCons(rguard0, gid1) }()
		mr := xaMacMatchClauseOne(pat, hasg, alHead(gw), act, mgsym, allowAdt, stbl, alTail(gw), nil)
		clExpr := func() any { if alTruthy(anyG) { return []any{alSym("if"), stlsym, nil, alHead(mr)} }; return alHead(mr) }()
		dentry := []any{aidx, pvars, caps, bexpr0}
		newCapbnds := xaMacRecvAccCapbnds(caps, capbnds)
		return xaMacRecvClausesLoop(
			alTail(rcls),
			rsyms,
			anyG,
			allowAdt,
			stbl,
			alTail(mr),
			alCons(clExpr, acc),
			(aidx + 1),
			alCons(dentry, dacc),
			newCapbnds,
		)
	}
}

// Emits the guarded `recv-match` mailbox drain run after each blocking pull: it invalidates the cached guard view and
// moves up to 64 + (messages drained so far) further already-queued messages into the scan queue as envelopes, so the
// view is rebuilt once per batch rather than once per message. Draining stops at an empty mailbox (never blocks).
func xaMacRecvDrainExprs(qsym any, q0oksym any, vwsym any, dtsym any, dasym any, dcsym any, dmsym any, dgsym any) any {
	return []any{
		[]any{alSym("__xa_setq"), vwsym, nil},
		[]any{
			alSym("let"),
			[]any{[]any{dasym, nil}, []any{dcsym, 0}, []any{dmsym, true}},
			[]any{
				alSym("__xa_while"),
				dmsym,
				[]any{
					alSym("if"),
					[]any{alSym("__xa_b_fx<"), dcsym, []any{alSym("__xa_b_fx+"), dtsym, 64}},
					[]any{
						alSym("let"),
						[]any{[]any{dgsym, []any{alSym("__xa_recv_mbox_raw"), 0}}},
						[]any{
							alSym("if"),
							[]any{alSym("__xa_b_null"), dgsym},
							[]any{alSym("__xa_setq"), dmsym, nil},
							[]any{
								alSym("progn"),
								[]any{
									alSym("__xa_setq"),
									dasym,
									[]any{
										alSym("__xa_b_cons"),
										[]any{alSym("__xa_b_cons"), []any{alSym("__xa_b_cdr"), dgsym}, nil},
										dasym,
									},
								},
								[]any{alSym("__xa_setq"), dcsym, []any{alSym("__xa_b_fx+"), dcsym, 1}},
							},
						},
					},
					[]any{alSym("__xa_setq"), dmsym, nil},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("__xa_b_null"), dasym},
				nil,
				[]any{
					alSym("progn"),
					[]any{alSym("__xa_setq"), qsym, []any{alSym("__xa_b_reverse"), dasym}},
					[]any{alSym("__xa_setq"), q0oksym, nil},
					[]any{alSym("__xa_setq"), dtsym, []any{alSym("__xa_b_fx+"), dtsym, dcsym}},
				},
			},
		},
	}
}

// Lowers `recv-match` into an actor mailbox-scanning `__xa_while` loop with TCO: clause bodies execute in tail
// position after the loop via arm-index dispatch, enabling self-recursive actor loops without stack overflow.
func xaMacExpandRecvMatch(rws any, stbl any, gid any) any {
	sp := xaMacRecvSplitAfter(rws, nil)
	pcls := alHead(sp)
	hasafter := nth(1, sp)
	aspec := nth(2, sp)
	anyG := xaMacRecvHasGuardP(pcls)
	allowAdt := alOr(
		(!(xaMacAdtDetectRecv(pcls, stbl) == nil)),
		func() any {
			return xaMacHasAnyAdtRecv(pcls, stbl)
		},
	)
	g0 := xaMacGensym(gid)
	dlsym := alHead(g0)
	g1 := xaMacGensym(alTail(g0))
	q0sym := alHead(g1)
	g2 := xaMacGensym(alTail(g1))
	qsym := alHead(g2)
	g3 := xaMacGensym(alTail(g2))
	q0oksym := alHead(g3)
	g4 := xaMacGensym(alTail(g3))
	fromqsym := alHead(g4)
	g5 := xaMacGensym(alTail(g4))
	sksym := alHead(g5)
	g6 := xaMacGensym(alTail(g5))
	rssym := alHead(g6)
	g7 := xaMacGensym(alTail(g6))
	dnsym := alHead(g7)
	g8 := xaMacGensym(alTail(g7))
	hvsym := alHead(g8)
	g9 := xaMacGensym(alTail(g8))
	mgsym := alHead(g9)
	g10 := xaMacGensym(alTail(g9))
	gotsym := alHead(g10)
	g11 := xaMacGensym(alTail(g10))
	stlsym := alHead(g11)
	g12 := xaMacGensym(alTail(g11))
	mesym := alHead(g12)
	g13 := func() any { if alTruthy(anyG) { return xaMacGensym(alTail(g12)) }; return g12 }()
	vwsym := func() any { if alTruthy(anyG) { return alHead(g13) }; return nil }()
	rsyms := []any{mgsym, qsym, sksym, rssym, dnsym, stlsym, q0sym, q0oksym, fromqsym, mesym, vwsym}
	cr := xaMacRecvClausesLoop(reverse(pcls), rsyms, anyG, allowAdt, stbl, alTail(g13), nil, 1, nil, nil)
	matchExpr := alHead(cr)
	gd0 := func() any { if alTruthy(anyG) { return xaMacGensym(nth(1, cr)) }; return nil }()
	dtsym := func() any { if alTruthy(anyG) { return alHead(gd0) }; return nil }()
	gd1 := func() any { if alTruthy(anyG) { return xaMacGensym(alTail(gd0)) }; return nil }()
	dasym := func() any { if alTruthy(anyG) { return alHead(gd1) }; return nil }()
	gd2 := func() any { if alTruthy(anyG) { return xaMacGensym(alTail(gd1)) }; return nil }()
	dcsym := func() any { if alTruthy(anyG) { return alHead(gd2) }; return nil }()
	gd3 := func() any { if alTruthy(anyG) { return xaMacGensym(alTail(gd2)) }; return nil }()
	dmsym := func() any { if alTruthy(anyG) { return alHead(gd3) }; return nil }()
	gd4 := func() any { if alTruthy(anyG) { return xaMacGensym(alTail(gd3)) }; return nil }()
	dgsym := func() any { if alTruthy(anyG) { return alHead(gd4) }; return nil }()
	gidF := func() any { if alTruthy(anyG) { return alTail(gd4) }; return nth(1, cr) }()
	dispatchInfo := nth(2, cr)
	captureBnds := nth(3, cr)
	ams := func() any { if alTruthy(hasafter) { return alHead(aspec) }; return nil }()
	abody := func() any { if alTruthy(hasafter) { return xaMacMkProgn(alTail(aspec)) }; return nil }()
	afterFallback := func() any { if alTruthy(hasafter) { return abody }; return nil }()
	dispatch := xaMacRecvBuildDispatch(dispatchInfo, rssym, hasafter, afterFallback)
	toAct := []any{
		alSym("progn"),
		[]any{
			alSym("__xa_recv_stash_put"),
			[]any{
				alSym("if"),
				q0oksym,
				q0sym,
				[]any{
					alSym("if"),
					[]any{alSym("__xa_b_null"), sksym},
					nil,
					[]any{alSym("__xa_b_reverse"), sksym},
				},
			},
		},
		[]any{alSym("__xa_setq"), rssym, 0},
		[]any{alSym("__xa_setq"), hvsym, nil},
		[]any{alSym("__xa_setq"), dnsym, true},
	}
	popOrWait := []any{
		alSym("if"),
		[]any{alSym("__xa_b_pairp"), qsym},
		[]any{
			alSym("progn"),
			[]any{alSym("__xa_setq"), mesym, []any{alSym("__xa_b_car"), qsym}},
			[]any{alSym("__xa_setq"), mgsym, []any{alSym("__xa_b_car"), mesym}},
			[]any{alSym("__xa_setq"), qsym, []any{alSym("__xa_b_cdr"), qsym}},
			[]any{alSym("__xa_setq"), fromqsym, true},
			[]any{alSym("__xa_setq"), stlsym, nil},
			[]any{alSym("__xa_setq"), hvsym, true},
		},
		[]any{
			alSym("let"),
			[]any{[]any{gotsym, []any{alSym("__xa_recv_mbox_raw"), dlsym}}},
			[]any{
				alSym("if"),
				[]any{alSym("__xa_b_null"), gotsym},
				toAct,
				xaAppendFast(
					[]any{
						alSym("progn"),
						[]any{alSym("__xa_setq"), mgsym, []any{alSym("__xa_b_cdr"), gotsym}},
						[]any{alSym("__xa_setq"), mesym, nil},
						[]any{alSym("__xa_setq"), fromqsym, nil},
						[]any{alSym("__xa_setq"), stlsym, nil},
						[]any{alSym("__xa_setq"), hvsym, true},
					},
					func() any { if alTruthy(anyG) { return xaMacRecvDrainExprs(qsym, q0oksym, vwsym, dtsym, dasym, dcsym, dmsym, dgsym) }; return nil }(),
				),
			},
		},
	}
	skipAct := []any{
		alSym("progn"),
		[]any{alSym("if"), fromqsym, nil, []any{alSym("__xa_setq"), q0oksym, nil}},
		[]any{
			alSym("__xa_setq"),
			sksym,
			[]any{
				alSym("__xa_b_cons"),
				[]any{alSym("if"), mesym, mesym, []any{alSym("__xa_b_cons"), mgsym, nil}},
				sksym,
			},
		},
	}
	disp := func() any {
		if (matchExpr == nil) {
			return skipAct
		} else {
			return []any{
				alSym("if"),
				matchExpr,
				nil,
				func() any { if alTruthy(anyG) { return []any{alSym("if"), stlsym, nil, skipAct} }; return skipAct }(),
			}
		}
	}()
	wloop := []any{
		alSym("__xa_while"),
		[]any{alSym("__xa_b_not"), dnsym},
		[]any{alSym("progn"), popOrWait, []any{alSym("if"), hvsym, disp, nil}},
	}
	form := []any{
		alSym("let"),
		[]any{
			[]any{dlsym, []any{alSym("__xa_recv_deadline"), ams}},
			[]any{q0sym, []any{alSym("__xa_recv_stash_take")}},
		},
		[]any{
			alSym("let"),
			xaAppendFast(
				[]any{
					[]any{qsym, q0sym},
					[]any{q0oksym, true},
					[]any{fromqsym, nil},
					[]any{sksym, nil},
					[]any{dnsym, nil},
					[]any{rssym, nil},
					[]any{hvsym, nil},
					[]any{mgsym, nil},
					[]any{mesym, nil},
					[]any{stlsym, nil},
				},
				xaAppendFast(
					func() any { if alTruthy(anyG) { return []any{[]any{vwsym, q0sym}, []any{dtsym, 0}} }; return nil }(),
					captureBnds,
				),
			),
			wloop,
			dispatch,
		},
	}
	_chk := xaMacSbxChk(form, stbl)
	return alCons(form, gidF)
}

// Validates `par-let` binding list shapes and any typed/`!T` binder annotations before thunk generation.
func xaMacParValidateBnds(bnds any, stbl any) any {
	if (bnds == nil) {
		return true
	} else {
		b := alHead(bnds)
		if ((pairp(b) == nil) ||
			(xaProperListP(b) == nil) ||
			(pairp(alTail(b)) == nil) ||
			(!(alTail(alTail(b)) == nil))) {
			panic("par-let: expected bindings and body")
		} else {
			lhs := alHead(b)
			if symbolp(lhs) {
				return xaMacParValidateBnds(alTail(bnds), stbl)
			} else if pairp(lhs) {
				_chk := xaMacRwBndUniqueIn(b, stbl)
				return xaMacParValidateBnds(alTail(bnds), stbl)
			} else {
				panic("par-let: expected bindings and body")
			}
		}
	}
}

// Wraps each `par-let` initializer in a zero-arg lambda thunk (preserving `__xa_uniq` wrappers) for `__xa_par_run`.
func xaMacParBuildThunks(lhss any, vals any, stbl any, acc any) any {
	if (lhss == nil) {
		return reverse(acc)
	} else {
		lhs := alHead(lhss)
		val0 := alHead(vals)
		tinfo := xaMacRwBndTypeIn([]any{lhs, nil}, stbl)
		tbody := func() any { if (tinfo == nil) { return val0 }; return []any{alSym("__xa_uniq"), alHead(tinfo), val0, []any{alSym("quote"), alTail(tinfo)}} }()
		return xaMacParBuildThunks(
			alTail(lhss),
			alTail(vals),
			stbl,
			alCons([]any{alSym("lambda"), nil, tbody}, acc),
		)
	}
}

// Builds `let` bindings extracting each `par-let` result via `__xa_par_ref` and re-applying `__xa_uniq` tags.
func xaMacParBuildExtracts(lhss any, gsym any, idx any, stbl any, acc any) any {
	if (lhss == nil) {
		return reverse(acc)
	} else {
		lhs := alHead(lhss)
		rawrhs := []any{alSym("__xa_par_ref"), gsym, idx}
		tinfo := xaMacRwBndTypeIn([]any{lhs, nil}, stbl)
		bvar := xaMacBndVar([]any{lhs, nil})
		vrhs := func() any { if (tinfo == nil) { return rawrhs }; return []any{alSym("__xa_uniq"), alHead(tinfo), rawrhs, []any{alSym("quote"), alTail(tinfo)}} }()
		return xaMacParBuildExtracts(alTail(lhss), gsym, (idx + 1), stbl, alCons([]any{bvar, vrhs}, acc))
	}
}

// Explicit-stack macro rewriter lowering `par-let` into parallel thunk execution via `__xa_par_run`.
func xaMacRwParLet(args any, kstk any, stbl any, gid any) any {
	if ((pairp(args) == nil) ||
		(xaProperListP(args) == nil) ||
		(pairp(alTail(args)) == nil) ||
		(xaProperListP(alHead(args)) == nil)) {
		panic("par-let: expected bindings and body")
	} else {
		bnds := alHead(args)
		body := alTail(args)
		_ok := xaMacParValidateBnds(bnds, stbl)
		if (bnds == nil) {
			return xaMacRwList(body, alCons([]any{12, nil, nil}, kstk), stbl, gid)
		} else {
			b0 := alHead(bnds)
			return xaMacRwEval(
				nth(1, b0),
				alCons([]any{11, nil, alTail(bnds), []any{alHead(b0)}, body}, kstk),
				stbl,
				gid,
			)
		}
	}
}

// Explicit-stack macro rewriter validating 1-arg `(future e)` and lowering it to `(__xa_future (lambda () e))`.
func xaMacRwFuture(args any, kstk any, stbl any, gid any) any {
	if ((pairp(args) == nil) || (xaProperListP(args) == nil) || (!(alTail(args) == nil))) {
		panic("future expects 1 argument")
	} else {
		return xaMacRwEval(alHead(args), alCons([]any{10}, kstk), stbl, gid)
	}
}

// Rejects special forms and macro/definition heads as `->>` pipeline steps (preserving One Reader parity).
func xaMacThreadBadHeadP(hn any) any {
	return xaStrIn(
		hn,
		"quote",
		"__xa_vec_lit",
		"if",
		"cond",
		"case",
		"match",
		"recv-match",
		"let",
		"let*",
		"par-let",
		"mv-let",
		"bind",
		"lambda",
		"progn",
		"and",
		"or",
		"def",
		"defun",
		"def-",
		"defun-local",
		"struct",
		"defstruct",
		"data",
		"module",
		"import",
		"export",
		"setq",
		"defvar",
		"while",
		"with-arena",
		"catch-return",
		"return-val",
		"values",
		"future",
		"map",
		"->>",
		"quasiquote",
		"unquote",
		"unquote-splicing",
		"defmacro",
		"if-some",
		"when-some",
		"if-match",
		"when-match",
		"pack-dyn",
		"newtype",
	)
}

// Validates every `->>` pipeline step is a callable symbol or proper list with a non-special-form head.
func xaChkShapeThreadSteps(steps any) any {
	if (steps == nil) {
		return true
	} else {
		st := alHead(steps)
		if symbolp(st) {
			if ((st == nil) || alTruthy(xaMacThreadBadHeadP(stringDowncase(alStr(st))))) {
				panic(alCat("Invalid ->> step: ", formatSexp(st)))
			} else {
				return xaChkShapeThreadSteps(alTail(steps))
			}
		} else if (pairp(st) && (xaChkPlen(st, 0) > 0)) {
			shd := alHead(st)
			if (pairp(shd) || (symbolp(shd) && (xaMacThreadBadHeadP(stringDowncase(alStr(shd))) == nil))) {
				return xaChkShapeThreadSteps(alTail(steps))
			} else {
				panic(alCat("Invalid ->> step: ", formatSexp(st)))
			}
		} else {
			panic(alCat("Invalid ->> step: ", formatSexp(st)))
		}
	}
}

// Appends the threaded temp after the shape pass has validated every pipeline step.
func xaMacThreadApply(step any, tsym any) any {
	if symbolp(step) {
		return []any{step, tsym}
	} else {
		return xaAppendFast(step, []any{tsym})
	}
}

// Builds the `let*` chain threading a single hygienic `__th_` variable left-to-right through `->>` steps.
func xaMacThreadBuild(steps any, tsym any, acc any) any {
	if (alTail(steps) == nil) {
		return []any{alSym("let*"), reverse(acc), xaMacThreadApply(alHead(steps), tsym)}
	} else {
		return xaMacThreadBuild(
			alTail(steps),
			tsym,
			alCons([]any{tsym, xaMacThreadApply(alHead(steps), tsym)}, acc),
		)
	}
}

// Expands `->>` thread-last pipelines with sandbox size checks and recursively expands the result.
func xaMacRwThread(args any, kstk any, stbl any, gid any) any {
	if ((pairp(args) == nil) || (xaProperListP(args) == nil)) {
		panic("Syntax error: ->> requires at least 1 argument")
	} else {
		_chk := xaChkShapeThreadSteps(alTail(args))
		if (alTail(args) == nil) {
			return xaMacRwEval(alHead(args), kstk, stbl, gid)
		} else {
			gs := xaMacGensymPfx("__th_", gid)
			tsym := alHead(gs)
			gid1 := alTail(gs)
			form := xaMacThreadBuild(alTail(args), tsym, []any{[]any{tsym, alHead(args)}})
			_sbx := xaMacSbxChk(form, stbl)
			return xaMacRwEval(form, kstk, stbl, gid1)
		}
	}
}

// Continuation helper for `case` (`pat-p` nil) and `match`/`recv-match` (`pat-p` t) clauses; when a pattern
// binds `map`, shadows `map` for that clause's guard and body while restoring the outer `stbl` before the next clause.
func xaMacRwClausesMode(cls any, patP any, kstk any, stbl any, gid any) any {
	if (cls == nil) {
		return xaMacRwCont(nil, kstk, stbl, gid)
	} else {
		cl0 := alHead(cls)
		k1 := alCons([]any{4, nil, alTail(cls), alHead(cl0), patP}, kstk)
		sc := xaMacWithMapShad(alAnd(patP, func() any { return xaMacPatBindsMapP(alHead(cl0)) }), stbl, k1)
		return xaMacRwList(alTail(cl0), alTail(sc), alHead(sc), gid)
	}
}

