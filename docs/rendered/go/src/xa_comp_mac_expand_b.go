// [Alien pure view (go) | 107 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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

// Recognizes reserved `xa-std-*`, `xa-pvec-*`, and `__xa_*` internal names that sandboxed code may not redefine.
func xaSbStdOrIntNameP(s any) any {
	low := stringDowncase(s)
	return (((alLen(low) >= 7) && alEqual(alSub(low, 0, 7), "xa-std-")) ||
		((alLen(low) >= 8) && alEqual(alSub(low, 0, 8), "xa-pvec-")) ||
		((alLen(low) >= 5) && alEqual(alSub(low, 0, 5), "__xa_")))
}

// Sandbox preflight rejecting top-level definitions that attempt to shadow `xa-std-*` or `__xa_*` names.
func xaSbCheckNoStdRedef(forms any) any {
	if (forms == nil) {
		return true
	} else {
		f0 := alHead(forms)
		f := func() any { if (pairp(f0) && alEqual(alHead(f0), alSym("__xa_mod_top")) && pairp(alTail(alTail(f0)))) { return nth(2, f0) }; return f0 }()
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "defun") ||
				alEqual(hn, "defun-local") ||
				alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defvar")) {
				nm := func() any { if pairp(alTail(f)) { return xaDefHdrName(nth(1, f)) }; return nil }()
				if ((!(nm == nil)) && alTruthy(xaSbStdOrIntNameP(alStr(nm)))) {
					panic("Sandbox forbids redefining stdlib/internal functions")
				} else {
					return xaSbCheckNoStdRedef(alTail(forms))
				}
			} else {
				return xaSbCheckNoStdRedef(alTail(forms))
			}
		} else {
			return xaSbCheckNoStdRedef(alTail(forms))
		}
	}
}

// Verifies a list is proper and bounded by `lim` elements under sandbox AST resource limits.
func xaSbCheckProperList(xs any, lim any) any {
	if (xs == nil) {
		return true
	} else if (lim <= 0) {
		panic("Sandbox quoted literal too large")
	} else if pairp(xs) {
		return xaSbCheckProperList(alTail(xs), (lim - 1))
	} else {
		panic("Sandbox improper list in code position")
	}
}

// Explicit-stack quota checker bounding quoted-datum size (<=4096 conses) and nesting depth (<=128) in sandbox mode.
func xaSbCheckQuotedLoop(qstk any, qcnt any) any {
	if (qcnt > 4096) {
		panic("Sandbox quoted literal too large")
	} else if (qstk == nil) {
		return qcnt
	} else {
		top := alHead(qstk)
		rem := alTail(qstk)
		val := alHead(top)
		d := alTail(top)
		if (d > 128) {
			panic("Sandbox AST depth limit exceeded")
		} else if pairp(val) {
			s1 := alCons(alCons(alTail(val), d), rem)
			return xaSbCheckQuotedLoop(alCons(alCons(alHead(val), (d + 1)), s1), (qcnt + 1))
		} else {
			return xaSbCheckQuotedLoop(rem, qcnt)
		}
	}
}

// Validates a quoted literal against sandbox depth/size caps and charges its nodes to the 32,768 total AST budget.
func xaSbCheckQuoted(datum any, depth any, nodes any) any {
	qcnt := xaSbCheckQuotedLoop([]any{alCons(datum, depth)}, 0)
	nn := (nodes + (qcnt + 1))
	if (nn > 32768) {
		panic("Sandbox AST node limit exceeded")
	} else {
		return nn
	}
}

// Walks a quasiquoted `__xa_vec_lit` element list under sandbox quotas, queueing depth-0 `,@` splices as code
// and other elements individually without treating tail sublists as dotted unquote/quasiquote forms.
func xaSbCheckQqVec(xs any, d any, qqd any, qstk any, astk any, nodes any, qcnt any) any {
	if (qcnt > 4096) {
		panic("Sandbox quoted literal too large")
	} else if (nodes > 32768) {
		panic("Sandbox AST node limit exceeded")
	} else if (xs == nil) {
		return xaSbCheckQqLoop(qstk, astk, nodes, qcnt)
	} else if (pairp(xs) == nil) {
		panic("Malformed vector literal")
	} else {
		el := alHead(xs)
		rest := alTail(xs)
		if (alEqual(qqd, 0) &&
			pairp(el) &&
			symbolp(alHead(el)) &&
			alEqual(stringDowncase(alStr(alHead(el))), "unquote-splicing")) {
			if (xaQqOneArgP(alTail(el)) == nil) {
				panic("Sandbox improper list in code position")
			} else {
				return xaSbCheckQqVec(
					rest,
					d,
					qqd,
					qstk,
					alCons(alCons(nth(1, el), (d + 1)), astk),
					(nodes + 2),
					(qcnt + 1),
				)
			}
		} else {
			return xaSbCheckQqVec(
				rest,
				d,
				qqd,
				alCons([]any{el, (d + 1), qqd}, qstk),
				astk,
				(nodes + 1),
				(qcnt + 1),
			)
		}
	}
}

// Sandbox AST quota validator for `quasiquote` templates that bounds literal nodes while queueing depth-0 unquotes.
func xaSbCheckQqLoop(qstk any, astk any, nodes any, qcnt any) any {
	if (qcnt > 4096) {
		panic("Sandbox quoted literal too large")
	} else if (nodes > 32768) {
		panic("Sandbox AST node limit exceeded")
	} else if (qstk == nil) {
		return alCons(astk, nodes)
	} else {
		top := alHead(qstk)
		rem := alTail(qstk)
		val := nth(0, top)
		d := nth(1, top)
		qqd := nth(2, top)
		if (d > 128) {
			panic("Sandbox AST depth limit exceeded")
		} else if (pairp(val) == nil) {
			return xaSbCheckQqLoop(rem, astk, (nodes + 1), qcnt)
		} else {
			hd := alHead(val)
			tl := alTail(val)
			if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "__xa_vec_lit")) {
				return xaSbCheckQqVec(tl, d, qqd, rem, astk, (nodes + 1), (qcnt + 1))
			} else if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "unquote")) {
				if (xaQqOneArgP(tl) == nil) {
					panic("Sandbox improper list in code position")
				} else if alEqual(qqd, 0) {
					return xaSbCheckQqLoop(rem, alCons(alCons(alHead(tl), (d + 1)), astk), (nodes + 2), qcnt)
				} else {
					return xaSbCheckQqLoop(
						alCons([]any{alHead(tl), (d + 1), (qqd - 1)}, rem),
						astk,
						(nodes + 1),
						(qcnt + 1),
					)
				}
			} else if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "unquote-splicing")) {
				if (xaQqOneArgP(tl) == nil) {
					panic("Sandbox improper list in code position")
				} else if alEqual(qqd, 0) {
					panic("unquote-splicing (,@) only valid inside list quasiquote")
				} else {
					return xaSbCheckQqLoop(
						alCons([]any{alHead(tl), (d + 1), (qqd - 1)}, rem),
						astk,
						(nodes + 1),
						(qcnt + 1),
					)
				}
			} else if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "quasiquote")) {
				if (xaQqOneArgP(tl) == nil) {
					panic("Sandbox improper list in code position")
				} else {
					return xaSbCheckQqLoop(
						alCons([]any{alHead(tl), (d + 1), (qqd + 1)}, rem),
						astk,
						(nodes + 1),
						(qcnt + 1),
					)
				}
			} else if (alEqual(qqd, 0) &&
				pairp(hd) &&
				symbolp(alHead(hd)) &&
				alEqual(stringDowncase(alStr(alHead(hd))), "unquote-splicing")) {
				if (xaQqOneArgP(alTail(hd)) == nil) {
					panic("Sandbox improper list in code position")
				} else {
					return xaSbCheckQqLoop(
						alCons([]any{tl, d, 0}, rem),
						alCons(alCons(nth(1, hd), (d + 1)), astk),
						(nodes + 2),
						(qcnt + 1),
					)
				}
			} else {
				s1 := alCons([]any{tl, d, qqd}, rem)
				return xaSbCheckQqLoop(alCons([]any{hd, (d + 1), qqd}, s1), astk, (nodes + 1), (qcnt + 1))
			}
		}
	}
}

// Pushes a proper list's elements onto the sandbox AST check stack while enforcing the 32,768-node budget.
func xaSbPushListChecked(xs any, depth any, stk any, nodes any) any {
	if (nodes > 32768) {
		panic("Sandbox AST node limit exceeded")
	} else if (xs == nil) {
		return alCons(stk, nodes)
	} else if (pairp(xs) == nil) {
		panic("Sandbox improper list in code position")
	} else {
		return xaSbPushListChecked(alTail(xs), depth, alCons(alCons(alHead(xs), depth), stk), (nodes + 1))
	}
}

// Validates type/struct declaration subtrees against sandbox proper-list, depth (<=128), and total node limits.
func xaSbCheckDeclLoop(dstk any, nodes any) any {
	if (nodes > 32768) {
		panic("Sandbox AST node limit exceeded")
	} else if (dstk == nil) {
		return nodes
	} else {
		top := alHead(dstk)
		rem := alTail(dstk)
		node := alHead(top)
		d := alTail(top)
		if (d > 128) {
			panic("Sandbox AST depth limit exceeded")
		} else if (pairp(node) == nil) {
			return xaSbCheckDeclLoop(rem, (nodes + 1))
		} else {
			pr := xaSbPushListChecked(node, (d + 1), rem, (nodes + 1))
			return xaSbCheckDeclLoop(alHead(pr), alTail(pr))
		}
	}
}

// Validates `let`/`let*` bindings and optional type annotations under sandbox AST depth and node caps.
func xaSbCheckLetBnds(bnds any, depth any, stk any, nodes any) any {
	if (nodes > 32768) {
		panic("Sandbox AST node limit exceeded")
	} else if (bnds == nil) {
		return alCons(stk, nodes)
	} else if (pairp(bnds) == nil) {
		panic("Sandbox improper list in code position")
	} else {
		b := alHead(bnds)
		if ((pairp(b) == nil) || (pairp(alTail(b)) == nil) || (!(alTail(alTail(b)) == nil))) {
			panic("Sandbox improper list in code position")
		} else {
			lhs := alHead(b)
			rhs := nth(1, b)
			if symbolp(lhs) {
				return xaSbCheckLetBnds(alTail(bnds), depth, alCons(alCons(rhs, (depth + 2)), stk), (nodes + 2))
			} else if (pairp(lhs) && symbolp(alHead(lhs)) && pairp(alTail(lhs)) && (alTail(alTail(lhs)) == nil)) {
				nn := xaSbCheckDeclLoop([]any{alCons(nth(1, lhs), (depth + 2))}, (nodes + 2))
				return xaSbCheckLetBnds(alTail(bnds), depth, alCons(alCons(rhs, (depth + 2)), stk), nn)
			} else {
				panic("Sandbox improper list in code position")
			}
		}
	}
}

// Validates `cond` clause shapes and charges their subexpressions to the sandbox AST node budget.
func xaSbCheckCondCls(cls any, depth any, stk any, nodes any) any {
	if (nodes > 32768) {
		panic("Sandbox AST node limit exceeded")
	} else if (cls == nil) {
		return alCons(stk, nodes)
	} else if (pairp(cls) == nil) {
		panic("Sandbox improper list in code position")
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			panic("Sandbox improper list in code position")
		} else {
			pr := xaSbPushListChecked(cl, (depth + 2), stk, (nodes + 1))
			return xaSbCheckCondCls(alTail(cls), depth, alHead(pr), alTail(pr))
		}
	}
}

// Validates `case` key datums as quoted literals and queues clause bodies under sandbox AST caps.
func xaSbCheckCaseCls(cls any, depth any, stk any, nodes any) any {
	if (nodes > 32768) {
		panic("Sandbox AST node limit exceeded")
	} else if (cls == nil) {
		return alCons(stk, nodes)
	} else if (pairp(cls) == nil) {
		panic("Sandbox improper list in code position")
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			panic("Sandbox improper list in code position")
		} else {
			nn := xaSbCheckQuoted(alHead(cl), (depth + 2), (nodes + 1))
			pr := xaSbPushListChecked(alTail(cl), (depth + 2), stk, nn)
			return xaSbCheckCaseCls(alTail(cls), depth, alHead(pr), alTail(pr))
		}
	}
}

// Pushes pattern constructor arguments onto the sandbox pattern-complexity stack while counting `or` arity.
func xaSbPushPatArgs(xs any, depth any, ordepth any, pstk any, nodes any, arms any) any {
	if (nodes > 32768) {
		panic("Sandbox AST node limit exceeded")
	} else if (xs == nil) {
		return []any{pstk, nodes, arms}
	} else if (pairp(xs) == nil) {
		panic("Sandbox improper list in code position")
	} else {
		return xaSbPushPatArgs(
			alTail(xs),
			depth,
			ordepth,
			alCons([]any{alHead(xs), depth, ordepth}, pstk),
			(nodes + 1),
			(arms + 1),
		)
	}
}

// Enforces sandbox limits on match patterns: depth <=128, `or` arity <=16, `or` nesting <=4, and Cartesian
// product <=64.
func xaSbCheckPatLoop(pstk any, nodes any, orprod any) any {
	if (nodes > 32768) {
		panic("Sandbox AST node limit exceeded")
	} else if (pstk == nil) {
		return alCons(nodes, orprod)
	} else {
		top := alHead(pstk)
		rem := alTail(pstk)
		pat := nth(0, top)
		d := nth(1, top)
		od := nth(2, top)
		if (d > 128) {
			panic("Sandbox AST depth limit exceeded")
		} else if (pairp(pat) == nil) {
			return xaSbCheckPatLoop(rem, (nodes + 1), orprod)
		} else {
			hd := alHead(pat)
			if symbolp(hd) {
				hn := stringDowncase(alStr(hd))
				if alEqual(hn, "quote") {
					if ((pairp(alTail(pat)) == nil) || (!(alTail(alTail(pat)) == nil))) {
						panic("Sandbox improper list in code position")
					} else {
						nn := xaSbCheckQuoted(nth(1, pat), (d + 1), (nodes + 1))
						return xaSbCheckPatLoop(rem, nn, orprod)
					}
				} else if alEqual(hn, "__xa_vec_lit") {
					_ok := xaSbCheckProperList(alTail(pat), 4096)
					nn := xaSbCheckQuoted(alTail(pat), (d + 1), (nodes + 1))
					return xaSbCheckPatLoop(rem, nn, orprod)
				} else if alEqual(hn, "or") {
					nod := (od + 1)
					pr := xaSbPushPatArgs(alTail(pat), (d + 1), nod, rem, (nodes + 1), 0)
					arms := nth(2, pr)
					mult := func() any { if (arms > 1) { return arms }; return 1 }()
					nprod := (orprod * mult)
					if ((arms > 16) || (nod > 4) || (nprod > 64)) {
						panic("Sandbox match complexity limit exceeded: pattern or-expansion limit exceeded")
					} else {
						return xaSbCheckPatLoop(alHead(pr), nth(1, pr), nprod)
					}
				} else {
					pr := xaSbPushPatArgs(alTail(pat), (d + 1), od, rem, (nodes + 1), 0)
					return xaSbCheckPatLoop(alHead(pr), nth(1, pr), orprod)
				}
			} else {
				pr := xaSbPushPatArgs(pat, (d + 1), od, rem, (nodes + 1), 0)
				return xaSbCheckPatLoop(alHead(pr), nth(1, pr), orprod)
			}
		}
	}
}

// Validates all `match` clauses under sandbox pattern-expansion (total product <=256) and AST node caps.
func xaSbCheckMatchCls(cls any, depth any, stk any, nodes any, ormult any) any {
	if (nodes > 32768) {
		panic("Sandbox AST node limit exceeded")
	} else if (cls == nil) {
		return []any{stk, nodes, ormult}
	} else if (pairp(cls) == nil) {
		panic("Sandbox improper list in code position")
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			panic("Sandbox improper list in code position")
		} else {
			ppr := xaSbCheckPatLoop([]any{[]any{alHead(cl), (depth + 2), 0}}, (nodes + 1), 1)
			nn := alHead(ppr)
			nm := func() any { if (alTail(ppr) > 1) { return (ormult + alTail(ppr)) }; return ormult }()
			if (nm > 256) {
				panic("Sandbox match complexity limit exceeded")
			} else {
				pr := xaSbPushListChecked(alTail(cl), (depth + 2), stk, nn)
				return xaSbCheckMatchCls(alTail(cls), depth, alHead(pr), alTail(pr), nm)
			}
		}
	}
}

// Validates `recv-match` patterns, `:when` guards, bodies, and `:after` arms under sandbox complexity limits.
func xaSbCheckRecvCls(cls any, depth any, stk any, nodes any, ormult any) any {
	if (nodes > 32768) {
		panic("Sandbox AST node limit exceeded")
	} else if (cls == nil) {
		return []any{stk, nodes, ormult}
	} else if (pairp(cls) == nil) {
		panic("Sandbox improper list in code position")
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			panic("Sandbox improper list in code position")
		} else {
			pat := alHead(cl)
			if (pairp(pat) && symbolp(alHead(pat)) && alEqual(stringDowncase(alStr(alHead(pat))), ":after")) {
				pr1 := xaSbPushListChecked(alTail(pat), (depth + 2), stk, (nodes + 1))
				pr2 := xaSbPushListChecked(alTail(cl), (depth + 2), alHead(pr1), alTail(pr1))
				return xaSbCheckRecvCls(alTail(cls), depth, alHead(pr2), alTail(pr2), ormult)
			} else {
				ppr := xaSbCheckPatLoop([]any{[]any{pat, (depth + 2), 0}}, (nodes + 1), 1)
				nn := alHead(ppr)
				nm := func() any { if (alTail(ppr) > 1) { return (ormult + alTail(ppr)) }; return ormult }()
				if (nm > 256) {
					panic("Sandbox match complexity limit exceeded")
				} else {
					rest := alTail(cl)
					exprs := func() any { if (pairp(rest) && symbolp(alHead(rest)) && alEqual(stringDowncase(alStr(alHead(rest))), ":when")) { return alTail(rest) }; return rest }()
					pr := xaSbPushListChecked(exprs, (depth + 2), stk, nn)
					return xaSbCheckRecvCls(alTail(cls), depth, alHead(pr), alTail(pr), nm)
				}
			}
		}
	}
}

// Validates typed `lambda`/`bind`/`mv-let` binders (bare symbols or 2-element `(sym Type)` pairs) under sandbox AST limits.
func xaSbCheckLamParams(ps any, depth any, nodes any) any {
	if (nodes > 32768) {
		panic("Sandbox AST node limit exceeded")
	} else if (ps == nil) {
		return nodes
	} else if (pairp(ps) == nil) {
		panic("Sandbox improper list in code position")
	} else {
		p := alHead(ps)
		if symbolp(p) {
			return xaSbCheckLamParams(alTail(ps), depth, (nodes + 1))
		} else if (pairp(p) && symbolp(alHead(p)) && pairp(alTail(p)) && (alTail(alTail(p)) == nil)) {
			nn := xaSbCheckDeclLoop([]any{alCons(nth(1, p), (depth + 2))}, (nodes + 1))
			return xaSbCheckLamParams(alTail(ps), depth, nn)
		} else {
			panic("Sandbox improper list in code position")
		}
	}
}

// Validates typed `defun` parameters (including optional type expressions and refinement predicates) under
// sandbox caps.
func xaSbCheckTypedParams(ps any, depth any, nodes any) any {
	if (nodes > 32768) {
		panic("Sandbox AST node limit exceeded")
	} else if (ps == nil) {
		return nodes
	} else if (pairp(ps) == nil) {
		panic("Sandbox improper list in code position")
	} else {
		p := alHead(ps)
		if symbolp(p) {
			return xaSbCheckTypedParams(alTail(ps), depth, (nodes + 1))
		} else if (pairp(p) && symbolp(alHead(p)) && pairp(alTail(p))) {
			if (alTail(alTail(p)) == nil) {
				nn := xaSbCheckDeclLoop([]any{alCons(nth(1, p), (depth + 2))}, (nodes + 1))
				return xaSbCheckTypedParams(alTail(ps), depth, nn)
			} else if (alTail(alTail(alTail(p))) == nil) {
				nn := xaSbCheckDeclLoop([]any{alCons(nth(1, p), (depth + 2))}, (nodes + 1))
				nn2 := xaSbAstLoop([]any{alCons(nth(2, p), (depth + 2))}, nn, 0)
				return xaSbCheckTypedParams(alTail(ps), depth, nn2)
			} else {
				panic("Sandbox improper list in code position")
			}
		} else {
			panic("Sandbox improper list in code position")
		}
	}
}

// Ensures sandboxed `data` declarations do not define ADT variants shadowing `xa-std-*` or `__xa_*` names.
func xaSbCheckDataVars(vs any) any {
	if (vs == nil) {
		return true
	} else if (pairp(vs) == nil) {
		panic("Sandbox improper list in code position")
	} else {
		v := alHead(vs)
		vn := func() any {
			if symbolp(v) {
				return alStr(v)
			} else if (pairp(v) && symbolp(alHead(v))) {
				return alStr(alHead(v))
			} else {
				return ""
			}
		}()
		if ((alLen(vn) > 0) && alTruthy(xaSbStdOrIntNameP(vn))) {
			panic("Sandbox forbids redefining stdlib/internal functions")
		} else {
			return xaSbCheckDataVars(alTail(vs))
		}
	}
}

// Per-special-form sandbox AST validator checking proper-list shapes, stdlib redefinition bans, and complexity caps.
func xaSbAstForm(hd any, hn any, args any, depth any, rem any, nodes any, ormult any) any {
	if alEqual(hn, "quote") {
		if ((pairp(args) == nil) || (!(alTail(args) == nil))) {
			panic("Sandbox improper list in code position")
		} else {
			nn := xaSbCheckQuoted(alHead(args), (depth + 1), nodes)
			return xaSbAstLoop(rem, nn, ormult)
		}
	} else if alEqual(hn, "quasiquote") {
		if ((pairp(args) == nil) || (!(alTail(args) == nil))) {
			panic("Sandbox improper list in code position")
		} else {
			qpr := xaSbCheckQqLoop([]any{[]any{alHead(args), (depth + 1), 0}}, rem, (nodes + 1), 0)
			return xaSbAstLoop(alHead(qpr), alTail(qpr), ormult)
		}
	} else if alEqual(hn, "__xa_vec_lit") {
		_ok := xaSbCheckProperList(args, 4096)
		nn := xaSbCheckQuoted(args, (depth + 1), nodes)
		return xaSbAstLoop(rem, nn, ormult)
	} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
		if (pairp(args) == nil) {
			panic("Sandbox improper list in code position")
		} else {
			bpr := xaSbCheckLetBnds(alHead(args), depth, rem, nodes)
			pr := xaSbPushListChecked(alTail(args), (depth + 1), alHead(bpr), alTail(bpr))
			return xaSbAstLoop(alHead(pr), alTail(pr), ormult)
		}
	} else if alEqual(hn, "cond") {
		pr := xaSbCheckCondCls(args, depth, rem, nodes)
		return xaSbAstLoop(alHead(pr), alTail(pr), ormult)
	} else if alEqual(hn, "case") {
		if (pairp(args) == nil) {
			panic("Sandbox improper list in code position")
		} else {
			cpr := xaSbCheckCaseCls(
				alTail(args),
				depth,
				alCons(alCons(alHead(args), (depth + 1)), rem),
				(nodes + 1),
			)
			return xaSbAstLoop(alHead(cpr), alTail(cpr), ormult)
		}
	} else if alEqual(hn, "match") {
		if (pairp(args) == nil) {
			panic("Sandbox improper list in code position")
		} else {
			mpr := xaSbCheckMatchCls(
				alTail(args),
				depth,
				alCons(alCons(alHead(args), (depth + 1)), rem),
				(nodes + 1),
				ormult,
			)
			return xaSbAstLoop(nth(0, mpr), nth(1, mpr), nth(2, mpr))
		}
	} else if alEqual(hn, "recv-match") {
		rpr := xaSbCheckRecvCls(args, depth, rem, (nodes + 1), ormult)
		return xaSbAstLoop(nth(0, rpr), nth(1, rpr), nth(2, rpr))
	} else if alEqual(hn, "lambda") {
		if (pairp(args) == nil) {
			panic("Sandbox improper list in code position")
		} else {
			nn := xaSbCheckLamParams(alHead(args), depth, nodes)
			lh := xaParseLambdaHdr(args)
			rn := func() any { if alTruthy(nth(2, lh)) { return xaSbCheckDeclLoop([]any{alCons(nth(3, lh), (depth + 1))}, nn) }; return nn }()
			pr := xaSbPushListChecked(nth(4, lh), (depth + 1), rem, rn)
			return xaSbAstLoop(alHead(pr), alTail(pr), ormult)
		}
	} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
		if (pairp(args) == nil) {
			panic("Sandbox improper list in code position")
		} else {
			nn := xaSbCheckLamParams(alHead(args), depth, nodes)
			pr := xaSbPushListChecked(alTail(args), (depth + 1), rem, nn)
			return xaSbAstLoop(alHead(pr), alTail(pr), ormult)
		}
	} else if (alEqual(hn, "defun") ||
		alEqual(hn, "def") ||
		alEqual(hn, "def-") ||
		alEqual(hn, "defun-local")) {
		fn0 := func() any { if pairp(args) { return xaDefHdrName(alHead(args)) }; return nil }()
		if ((pairp(args) == nil) || (fn0 == nil) || (pairp(alTail(args)) == nil)) {
			panic("Sandbox improper list in code position")
		} else if alTruthy(xaSbStdOrIntNameP(alStr(fn0))) {
			panic("Sandbox forbids redefining stdlib/internal functions")
		} else {
			hn0 := func() any { if pairp(alHead(args)) { return xaSbCheckDeclLoop([]any{alCons(alHead(args), (depth + 1))}, (nodes + 1)) }; return (nodes + 1) }()
			pn := xaSbCheckTypedParams(nth(1, args), depth, hn0)
			rest := alTail(alTail(args))
			if alTruthy(xaDefunHasRetP(rest)) {
				rn := xaSbCheckDeclLoop([]any{alCons(nth(1, rest), (depth + 1))}, pn)
				pr := xaSbPushListChecked(alTail(alTail(rest)), (depth + 1), rem, rn)
				return xaSbAstLoop(alHead(pr), alTail(pr), ormult)
			} else {
				pr := xaSbPushListChecked(rest, (depth + 1), rem, pn)
				return xaSbAstLoop(alHead(pr), alTail(pr), ormult)
			}
		}
	} else if alEqual(hn, "defvar") {
		if ((pairp(args) == nil) || (symbolp(alHead(args)) == nil)) {
			panic("Sandbox improper list in code position")
		} else if alTruthy(xaSbStdOrIntNameP(alStr(alHead(args)))) {
			panic("Sandbox forbids redefining stdlib/internal functions")
		} else {
			pr := xaSbPushListChecked(alTail(args), (depth + 1), rem, (nodes + 1))
			return xaSbAstLoop(alHead(pr), alTail(pr), ormult)
		}
	} else if (alEqual(hn, "defstruct") ||
		alEqual(hn, "struct") ||
		alEqual(hn, "data") ||
		alEqual(hn, "type")) {
		if ((pairp(args) == nil) ||
			((symbolp(alHead(args)) == nil) && (!(pairp(alHead(args)) && symbolp(alHead(alHead(args))))))) {
			panic("Sandbox improper list in code position")
		} else {
			tn0 := func() any { if symbolp(alHead(args)) { return alHead(args) }; return alHead(alHead(args)) }()
			if alTruthy(xaSbStdOrIntNameP(alStr(tn0))) {
				panic("Sandbox forbids redefining stdlib/internal functions")
			} else {
				_dok := func() any { if alEqual(hn, "data") { return xaSbCheckDataVars(alTail(args)) }; return true }()
				dpr := xaSbPushListChecked(
					func() any { if pairp(alHead(args)) { return args }; return alTail(args) }(),
					(depth + 1),
					nil,
					(nodes + 1),
				)
				nn := xaSbCheckDeclLoop(alHead(dpr), alTail(dpr))
				return xaSbAstLoop(rem, nn, ormult)
			}
		}
	} else {
		pr := xaSbPushListChecked(args, (depth + 1), rem, nodes)
		return xaSbAstLoop(alHead(pr), alTail(pr), ormult)
	}
}

// Explicit-stack sandbox AST validation driver enforcing max depth (128), max nodes (32,768), and match expansion caps.
func xaSbAstLoop(stk any, nodes any, ormult any) any {
	if (nodes > 32768) {
		panic("Sandbox AST node limit exceeded")
	} else if (stk == nil) {
		return nodes
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		node := alHead(top)
		depth := alTail(top)
		if (depth > 128) {
			panic("Sandbox AST depth limit exceeded")
		} else if (pairp(node) == nil) {
			return xaSbAstLoop(rem, nodes, ormult)
		} else {
			hd := alHead(node)
			if symbolp(hd) {
				return xaSbAstForm(hd, stringDowncase(alStr(hd)), alTail(node), depth, rem, nodes, ormult)
			} else {
				pr := xaSbPushListChecked(node, (depth + 1), rem, nodes)
				return xaSbAstLoop(alHead(pr), alTail(pr), ormult)
			}
		}
	}
}

// Entry point validating raw user forms against all sandbox AST resource and redefinition invariants.
func xaSbValidateAst(forms any) any {
	init := xaSbPushListChecked(forms, 0, nil, 0)
	return xaSbAstLoop(alHead(init), alTail(init), 0)
}

// Pushes expressions tagged with lexical bound-var set and top-level flag onto the `--pure` syntax check stack.
func xaPurePushItems(xs any, bnd any, istop any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaPurePushItems(alTail(xs), bnd, istop, alCons([]any{alHead(xs), bnd, istop}, stk))
	}
}

// Extracts parameter symbol names (from bare or typed specs) to extend lexical scope during `--pure` checking.
func xaPureParamNames(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		sym0 := func() any { if pairp(p) { return alHead(p) }; return p }()
		nacc := func() any { if symbolp(sym0) { return alCons(sym0, acc) }; return acc }()
		return xaPureParamNames(alTail(ps), nacc)
	}
}

// Queues parameter refinement predicates onto the `--pure` syntax check stack under the function's parameter scope.
func xaPurePushParamPreds(ps any, bnd any, stk any) any {
	if (ps == nil) {
		return stk
	} else {
		p := alHead(ps)
		ns := func() any { if (pairp(p) && pairp(alTail(p)) && pairp(alTail(alTail(p)))) { return alCons([]any{nth(2, p), bnd, nil}, stk) }; return stk }()
		return xaPurePushParamPreds(alTail(ps), bnd, ns)
	}
}

// Queues `let`/`par-let` initializer RHSs under outer scope and body forms under the extended lexical scope.
func xaPurePushLet(bnds any, bnd any, body any, stk any, acc any) any {
	if (bnds == nil) {
		return xaPurePushItems(body, xaSymSetAddList(acc, bnd), nil, stk)
	} else {
		b := alHead(bnds)
		if (pairp(b) && pairp(alTail(b))) {
			bv := xaMacBndVar(b)
			nacc := func() any { if symbolp(bv) { return alCons(bv, acc) }; return acc }()
			return xaPurePushLet(alTail(bnds), bnd, body, alCons([]any{nth(1, b), bnd, nil}, stk), nacc)
		} else {
			return xaPurePushLet(alTail(bnds), bnd, body, stk, acc)
		}
	}
}

// Queues `let*` initializer RHSs sequentially with incrementally extended lexical scope before checking the body.
func xaPurePushLetstar(bnds any, bnd any, body any, stk any) any {
	if (bnds == nil) {
		return xaPurePushItems(body, bnd, nil, stk)
	} else {
		b := alHead(bnds)
		if (pairp(b) && pairp(alTail(b))) {
			bv := xaMacBndVar(b)
			nbnd := func() any { if symbolp(bv) { return xaAvlPut(alStr(bv), true, bnd) }; return bnd }()
			return xaPurePushLetstar(alTail(bnds), nbnd, body, alCons([]any{nth(1, b), bnd, nil}, stk))
		} else {
			return xaPurePushLetstar(alTail(bnds), bnd, body, stk)
		}
	}
}

// Queues all test and body subforms of `cond` clauses onto the `--pure` syntax check stack.
func xaPurePushCond(cls any, bnd any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		ns := func() any { if pairp(cl) { return xaPurePushItems(cl, bnd, nil, stk) }; return stk }()
		return xaPurePushCond(alTail(cls), bnd, ns)
	}
}

// Queues `case` clause body expressions for `--pure` syntax checking while skipping datum keys.
func xaPurePushCase(cls any, bnd any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		ns := func() any { if pairp(cl) { return xaPurePushItems(alTail(cl), bnd, nil, stk) }; return stk }()
		return xaPurePushCase(alTail(cls), bnd, ns)
	}
}

// Queues `match`/`recv-match` clause guards, bodies, and `:after` timeouts with pattern-bound variables in scope.
func xaPurePushMatch(cls any, bnd any, isrecv any, stk any) any {
	if (cls == nil) {
		return stk
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return xaPurePushMatch(alTail(cls), bnd, isrecv, stk)
		} else {
			pat := alHead(cl)
			crest := alTail(cl)
			if (alTruthy(isrecv) &&
				pairp(pat) &&
				symbolp(alHead(pat)) &&
				alEqual(stringDowncase(alStr(alHead(pat))), ":after")) {
				s1 := func() any { if pairp(alTail(pat)) { return alCons([]any{nth(1, pat), bnd, nil}, stk) }; return stk }()
				return xaPurePushMatch(alTail(cls), bnd, isrecv, xaPurePushItems(crest, bnd, nil, s1))
			} else {
				pvs := xaMacAvlValsStk([]any{xaMacPatFlatVarsLoop([]any{pat}, nil, nil, nil)}, nil)
				pbnd := xaSymSetAddList(pvs, bnd)
				exprs := func() any {
					if (pairp(crest) &&
						symbolp(alHead(crest)) &&
						alEqual(stringDowncase(alStr(alHead(crest))), ":when")) {
						return alTail(crest)
					} else {
						return crest
					}
				}()
				return xaPurePushMatch(alTail(cls), bnd, isrecv, xaPurePushItems(exprs, pbnd, nil, stk))
			}
		}
	}
}

// Recognizes declarative top-level forms (`import`, `export`, `struct`, `data`, internal metas) skipped by
// `--pure` checking.
func xaPureTopSkipP(hn any) any {
	return (alEqual(hn, "import") ||
		alEqual(hn, "export") ||
		alEqual(hn, "extern-c") ||
		alEqual(hn, "export-c") ||
		alEqual(hn, "defstruct") ||
		alEqual(hn, "struct") ||
		alEqual(hn, "data") ||
		alEqual(hn, "type") ||
		alEqual(hn, "__xa_struct_meta") ||
		alEqual(hn, "__xa_data_meta") ||
		alEqual(hn, "__xa_type_meta") ||
		alEqual(hn, "__xa_newtype_meta") ||
		alEqual(hn, "__xa_mod_priv_meta"))
}

// Explicit-stack `--pure` syntax gate rejecting imperative forms (`defvar`, `setq`, `while`) and typed
// `lambda`/`bind` params.
func xaPureSyntaxLoop(stk any) any {
	if (stk == nil) {
		return true
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		expr := nth(0, it)
		bnd := nth(1, it)
		istop := nth(2, it)
		if (pairp(expr) == nil) {
			return xaPureSyntaxLoop(rem)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaPureSyntaxLoop(xaPurePushItems(expr, bnd, nil, rem))
			} else {
				raw := alStr(hd)
				hn := stringDowncase(raw)
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaPureSyntaxLoop(rem)
				} else if alEqual(hn, "quasiquote") {
					if (pairp(args) && (alTail(args) == nil)) {
						return xaPureSyntaxLoop(alCons([]any{xaQqExpandArgs(args), bnd, nil}, rem))
					} else {
						return xaPureSyntaxLoop(rem)
					}
				} else if (alTruthy(istop) && alEqual(hn, "defmacro")) {
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil) || (pairp(alTail(alTail(args))) == nil)) {
						return xaPureSyntaxLoop(rem)
					} else {
						return xaPureSyntaxLoop(xaPurePushItems(alTail(alTail(args)), bnd, nil, rem))
					}
				} else if (alTruthy(istop) && alEqual(hn, "module")) {
					if (pairp(args) && pairp(alTail(args))) {
						return xaPureSyntaxLoop(xaPurePushItems(alTail(args), bnd, true, rem))
					} else {
						return xaPureSyntaxLoop(rem)
					}
				} else if (alTruthy(istop) && alEqual(hn, "__xa_mod_top")) {
					if (pairp(args) && pairp(alTail(args))) {
						return xaPureSyntaxLoop(alCons([]any{nth(1, args), bnd, true}, rem))
					} else {
						return xaPureSyntaxLoop(rem)
					}
				} else if (alTruthy(istop) && alTruthy(xaPureTopSkipP(hn))) {
					return xaPureSyntaxLoop(rem)
				} else if alEqual(hn, "defvar") {
					panic("Pure error: Alien is strictly pure; defvar is not supported")
				} else if alEqual(hn, "setq") {
					panic("Pure error: Alien is strictly pure; setq is not supported")
				} else if alEqual(hn, "while") {
					panic("Pure error: Alien is strictly pure; while is not supported")
				} else if (alEqual(hn, "defun") ||
					alEqual(hn, "defun-local") ||
					alEqual(hn, "def") ||
					alEqual(hn, "def-")) {
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil) || (pairp(alTail(alTail(args))) == nil)) {
						return xaPureSyntaxLoop(rem)
					} else {
						ps := nth(1, args)
						fntps := func() any { if pairp(alHead(args)) { return xaStrListToAvl(nth(2, xaParseFnHdr(alHead(args), "Function error")), nil) }; return nil }()
						nbnd := xaSymSetAddList(xaPureParamNames(ps, nil), bnd)
						sig := xaSplitDefunSig(alTail(alTail(args)))
						s1 := xaPurePushItems(nth(4, sig), nbnd, nil, xaPurePushParamPreds(ps, nbnd, rem))
						sp := func() any { if (alTruthy(alHead(sig)) && pairp(nth(1, sig))) { return xaSplitRetRefinementTp(nth(1, sig), nil, nil, fntps) }; return alCons(nil, nil) }()
						s2 := func() any { if (alTail(sp) == nil) { return s1 }; return alCons([]any{alTail(sp), xaAvlPut("result", true, nbnd), nil}, s1) }()
						return xaPureSyntaxLoop(s2)
					}
				} else if (alEqual(hn, "let") || alEqual(hn, "par-let")) {
					if (pairp(args) == nil) {
						return xaPureSyntaxLoop(rem)
					} else if alTruthy(xaProperListP(alHead(args))) {
						return xaPureSyntaxLoop(xaPurePushLet(alHead(args), bnd, alTail(args), rem, nil))
					} else {
						return xaPureSyntaxLoop(xaPurePushItems(args, bnd, nil, rem))
					}
				} else if alEqual(hn, "let*") {
					if (pairp(args) == nil) {
						return xaPureSyntaxLoop(rem)
					} else {
						return xaPureSyntaxLoop(xaPurePushLetstar(alHead(args), bnd, alTail(args), rem))
					}
				} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
					if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
						return xaPureSyntaxLoop(rem)
					} else {
						nbnd := xaSymSetAddList(xaPureParamNames(xaPureIdChk(alHead(args)), nil), bnd)
						return xaPureSyntaxLoop(alCons([]any{nth(1, args), bnd, nil}, xaPurePushItems(alTail(alTail(args)), nbnd, nil, rem)))
					}
				} else if alEqual(hn, "lambda") {
					if (pairp(args) == nil) {
						return xaPureSyntaxLoop(rem)
					} else {
						_idok := xaPureIdChk(xaRefLamStripPreds(alHead(args)))
						lh := xaParseLambdaHdr(args)
						_retok := func() any { if (alTruthy(nth(2, lh)) && alTruthy(xaLamRetHasUniqP(nth(3, lh)))) { return func() any { panic("Type error: uniqueness annotation ! is not supported in lambda return type") }() }; return true }()
						nbnd := xaSymSetAddList(nth(1, lh), bnd)
						return xaPureSyntaxLoop(xaPurePushItems(nth(4, lh), nbnd, nil, rem))
					}
				} else if alEqual(hn, "cond") {
					return xaPureSyntaxLoop(xaPurePushCond(args, bnd, rem))
				} else if alEqual(hn, "case") {
					if (pairp(args) == nil) {
						return xaPureSyntaxLoop(rem)
					} else {
						return xaPureSyntaxLoop(alCons([]any{alHead(args), bnd, nil}, xaPurePushCase(alTail(args), bnd, rem)))
					}
				} else if alEqual(hn, "match") {
					if (pairp(args) == nil) {
						return xaPureSyntaxLoop(rem)
					} else {
						return xaPureSyntaxLoop(alCons([]any{alHead(args), bnd, nil}, xaPurePushMatch(alTail(args), bnd, nil, rem)))
					}
				} else if alEqual(hn, "recv-match") {
					return xaPureSyntaxLoop(xaPurePushMatch(args, bnd, true, rem))
				} else {
					return xaPureSyntaxLoop(xaPurePushItems(args, bnd, nil, rem))
				}
			}
		}
	}
}

// Reports whether any binder in a `lambda`/`bind`/`mv-let` binder list carries a `(var Type)` annotation.
func xaPureTypedBinderP(ps any) any {
	if pairp(ps) {
		if pairp(alHead(ps)) {
			return true
		} else {
			return xaPureTypedBinderP(alTail(ps))
		}
	} else {
		return nil
	}
}

// Tail-recursive validator for `lambda`/`bind`/`mv-let` binder lists accepting bare non-nil symbols or 2-elem `(sym Type)` without `!` unique types.
func xaPureIdChkLoop(ps any) any {
	if (ps == nil) {
		return true
	} else if (pairp(ps) == nil) {
		panic("Malformed lambda/bind parameter specification")
	} else {
		p := alHead(ps)
		if (symbolp(p) && ((p == nil) == nil)) {
			return xaPureIdChkLoop(alTail(ps))
		} else if (pairp(p) &&
			alTruthy(xaProperListP(p)) &&
			symbolp(alHead(p)) &&
			((alHead(p) == nil) == nil) &&
			pairp(alTail(p)) &&
			(alTail(alTail(p)) == nil)) {
			if alTruthy(xaTypeIsUniqueP(nth(1, p))) {
				panic("Type error: uniqueness annotation ! is not supported in lambda/bind (unique typed parameters are not supported)")
			} else {
				_b := xaBorChkLambdaParam(nth(1, p))
				return xaPureIdChkLoop(alTail(ps))
			}
		} else {
			panic("Malformed lambda/bind parameter specification")
		}
	}
}

// Validates `lambda`/`bind`/`mv-let` binder lists, allowing optional 2-elem `(var Type)` annotations while rejecting `!` unique types and malformed binders.
func xaPureIdChk(ps any) any {
	_ok := xaPureIdChkLoop(ps)
	return ps
}

// Post-alias-expansion twin of the `!` check in `xa-pure-id-chk-loop` for `lambda`/`bind`/`mv-let` binders, so a binder
// typed through `(type UV (!vec i64))` is rejected at every optimization level (and on every target) with the same message.
func xaChkBinderUniqLoop(ps any) any {
	if (pairp(ps) == nil) {
		return true
	} else if (pairp(alHead(ps)) &&
		pairp(alTail(alHead(ps))) &&
		alTruthy(xaTypeIsUniqueP(nth(1, alHead(ps))))) {
		panic("Type error: uniqueness annotation ! is not supported in lambda/bind (unique typed parameters are not supported)")
	} else if (pairp(alHead(ps)) && pairp(alTail(alHead(ps)))) {
		_b := xaBorChkLambdaParam(nth(1, alHead(ps)))
		return xaChkBinderUniqLoop(alTail(ps))
	} else {
		return xaChkBinderUniqLoop(alTail(ps))
	}
}

// Post-alias-expansion check rejecting `(values ...)` annotations on `lambda`/`bind`/`mv-let` binders even under
// `--no-typecheck`.
func xaChkBinderNotValuesLoop(ps any) any {
	if (pairp(ps) == nil) {
		return true
	} else if (pairp(alHead(ps)) && pairp(alTail(alHead(ps)))) {
		_ok := xaChkNotValuesType(nth(1, alHead(ps)))
		return xaChkBinderNotValuesLoop(alTail(ps))
	} else {
		return xaChkBinderNotValuesLoop(alTail(ps))
	}
}

// Post-alias-expansion validation for `lambda` headers: rejects `!` unique parameter or return annotations and
// `(values ...)` parameter annotations uniformly across optimization levels and `--no-typecheck`.
func xaChkLamHdrTypes(lh any) any {
	ps := nth(0, lh)
	_uq := xaChkBinderUniqLoop(ps)
	_nv := xaChkBinderNotValuesLoop(ps)
	if (alTruthy(nth(2, lh)) && alTruthy(xaLamRetHasUniqP(nth(3, lh)))) {
		panic("Type error: uniqueness annotation ! is not supported in lambda/bind")
	} else if alTruthy(nth(2, lh)) {
		return xaBorChkNotHere(nth(3, lh))
	} else {
		return true
	}
}

// Entry point verifying that all user forms obey Alien's pure-functional syntax subset (`--pure`).
func xaCheckPureSyntax(forms any) any {
	return xaPureSyntaxLoop(xaPurePushItems(forms, nil, true, nil))
}

// True when raw AST worklist `stk` holds a vector object, `__xa_vec_lit`, `__xa_qs`, or the empty symbol `||` (failing
// closed to sandbox: quoted vectors compile as vectors, only quasiquote `__xa_qs` binders are admitted, and the sandbox
// types `'||` as the singleton `sym:` that never widens to `sym`).
// local
func xaFevHasVeclitP(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if vecp(x) {
			return true
		} else if symbolp(x) {
			s := stringDowncase(alStr(x))
			if (alEqual(s, "__xa_vec_lit") || alEqual(s, "__xa_qs") || alEqual(s, "")) {
				return true
			} else {
				return xaFevHasVeclitP(rem)
			}
		} else if pairp(x) {
			return xaFevHasVeclitP(alCons(alHead(x), alCons(alTail(x), rem)))
		} else {
			return xaFevHasVeclitP(rem)
		}
	}
}

// Verify a quasiquote template is structurally valid (and contains no vector literals) before calling `xa-qq-expand-args`.
// local
func xaFevQqOkP(stk any) any {
	if (stk == nil) {
		return true
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		e := alHead(it)
		d := alTail(it)
		if vecp(e) {
			return nil
		} else if (!pairp(e)) {
			return xaFevQqOkP(rem)
		} else {
			hd := alHead(e)
			tl := alTail(e)
			if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "__xa_vec_lit")) {
				return nil
			} else if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "unquote")) {
				if (pairp(tl) && (alTail(tl) == nil)) {
					if (d == 0) {
						return xaFevQqOkP(rem)
					} else {
						return xaFevQqOkP(alCons(alCons(alHead(tl), alWrap((d - 1))), rem))
					}
				} else {
					return nil
				}
			} else if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "unquote-splicing")) {
				if (pairp(tl) && (alTail(tl) == nil) && (d > 0)) {
					return xaFevQqOkP(alCons(alCons(alHead(tl), alWrap((d - 1))), rem))
				} else {
					return nil
				}
			} else if (symbolp(hd) && alEqual(stringDowncase(alStr(hd)), "quasiquote")) {
				if (pairp(tl) && (alTail(tl) == nil)) {
					return xaFevQqOkP(alCons(alCons(alHead(tl), alWrap((d + 1))), rem))
				} else {
					return nil
				}
			} else if ((d == 0) &&
				pairp(hd) &&
				symbolp(alHead(hd)) &&
				alEqual(stringDowncase(alStr(alHead(hd))), "unquote-splicing")) {
				if (pairp(alTail(hd)) && (alTail(alTail(hd)) == nil)) {
					return xaFevQqOkP(alCons(alCons(tl, 0), rem))
				} else {
					return nil
				}
			} else {
				return xaFevQqOkP(alCons(alCons(hd, d), alCons(alCons(tl, d), rem)))
			}
		}
	}
}

// Lower a `->>` pipeline `(x step1 ...)` into nested calls; returns `(t . lowered)` or `nil` on malformed step.
// local
func xaFevThreadLoop(cur any, steps any) any {
	if (steps == nil) {
		return alCons(true, cur)
	} else {
		st := alHead(steps)
		if (symbolp(st) && (!(st == nil)) && (!(alEq(st, true)))) {
			return xaFevThreadLoop([]any{st, cur}, alTail(steps))
		} else if (pairp(st) && (xaFevPlen(st, 0) >= 1)) {
			return xaFevThreadLoop(xaAppendFast(st, []any{cur}), alTail(steps))
		} else {
			return nil
		}
	}
}

// True when `hn` is a supported direct-host builtin and `argc` matches its exact arity.
// local
func xaFevBiArityOkP(hn any, argc any) any {
	if alTruthy(xaStrIn(hn, "list", "append", "cat", "string-append")) {
		return true
	} else if alTruthy(xaStrIn(
		hn,
		"car",
		"cdr",
		"caar",
		"cadr",
		"cdar",
		"cddr",
		"reverse",
		"null",
		"not",
		"pairp",
		"symbolp",
		"stringp",
		"numberp",
		"f64p",
		"vecp",
		"str",
		"symbol-to-string",
		"sym",
		"string-to-symbol",
		"string-downcase",
		"len",
		"length",
		"string-length",
		"bytes-concat",
		"bytes-byte",
		"bytes-u32",
		"format-sexp",
		"error",
		"__xam_spl",
		"xa-std-proper-list-p",
	)) {
		return (argc == 1)
	} else if alTruthy(xaStrIn(
		hn,
		"cons",
		"nth",
		"eq",
		"equal",
		"member",
		"assoc",
		"char-code-at",
		"at",
		"byte",
		"fx+",
		"fx-",
		"fx*",
		"fx/",
		"fxmod",
		"fx=",
		"fx<",
		"fx>",
		"fx<=",
		"fx>=",
		"-",
		"/",
		"mod",
		"=",
		"<",
		">",
		"<=",
		">=",
		"__xam_mg",
		"__xam_len",
		"__xam_drop",
	)) {
		return (argc == 2)
	} else if (alEqual(hn, "+") || alEqual(hn, "*")) {
		return (argc >= 2)
	} else if alTruthy(xaStrIn(hn, "sub", "substring", "string-find", "string-eq-at")) {
		return (argc == 3)
	} else {
		return nil
	}
}

// True when every binding in a `let`/`let*` header is a plain `(sym init)` form (rejecting duplicate binders in `let`).
// local
func xaFevLetBndsOkP(bs any, isStar any, seen any) any {
	if (bs == nil) {
		return true
	} else if (pairp(bs) &&
		pairp(alHead(bs)) &&
		(xaFevPlen(alHead(bs), 0) == 2) &&
		symbolp(alHead(alHead(bs))) &&
		(!(alHead(alHead(bs)) == nil)) &&
		(!(alEq(alHead(alHead(bs)), true)))) {
		bn := stringDowncase(alStr(alHead(alHead(bs))))
		if ((alTruthy(xaChkBadBindP(bn, nil)) && (!(alEqual(bn, "__xa_qs")))) ||
			((!alTruthy(isStar)) && alHas(seen, bn))) {
			return nil
		} else {
			return xaFevLetBndsOkP(
				alTail(bs),
				isStar,
				func() any { if alTruthy(isStar) { return seen }; return alPut(seen, bn, true) }(),
			)
		}
	} else {
		return nil
	}
}

// Validate plain unannotated `lambda` parameter list into `(t . lowercase-symbols)`, or `nil` on invalid/duplicate params.
// local
func xaFevLamParamsOk(ps any, seen any, acc any) any {
	if (ps == nil) {
		return alCons(true, reverse(acc))
	} else if (pairp(ps) && symbolp(alHead(ps)) && (!(alHead(ps) == nil)) && (!(alEq(alHead(ps), true)))) {
		bn := stringDowncase(alStr(alHead(ps)))
		if (alEqual(bn, "&rest") || alTruthy(xaChkBadBindP(bn, nil)) || alHas(seen, bn)) {
			return nil
		} else {
			return xaFevLamParamsOk(alTail(ps), alPut(seen, bn, true), alCons(alSym(bn), acc))
		}
	} else {
		return nil
	}
}

// Bind lowercase symbols `xs` into lowercase-string lexical scope map `lex` (allowing shadowing of outer names).
// local
func xaFevShadowNames(xs any, lex any) any {
	if (xs == nil) {
		return lex
	} else {
		return xaFevShadowNames(alTail(xs), alPut(lex, alStr(alHead(xs)), true))
	}
}

// Insert a list of lowercase variable names into lexical scope map `lex`, returning `nil` on duplicates.
// local
func xaFevPutNames(xs any, lex any) any {
	if (xs == nil) {
		return lex
	} else if alHas(lex, alHead(xs)) {
		return nil
	} else {
		return xaFevPutNames(alTail(xs), alPut(lex, alHead(xs), true))
	}
}

// Record one atomic `case` datum key into `seen`, returning `nil` on duplicate or unsupported key so the sandbox handles it.
// local
func xaFevCaseAddAtom(k any, seen any) any {
	if ((k == nil) || pairp(k) || vecp(k)) {
		return nil
	} else if (symbolp(k) || numberp(k) || f64p(k) || stringp(k)) {
		nk := func() any { if symbolp(k) { return alSym(stringDowncase(alStr(k))) }; return k }()
		if alHas(seen, nk) {
			return nil
		} else {
			return alPut(seen, nk, true)
		}
	} else {
		return nil
	}
}

// Record a list of `case` datum keys into `seen`, returning updated `seen` or `nil` on duplicate/malformed key.
// local
func xaFevCaseAddList(ks any, seen any) any {
	if (ks == nil) {
		return seen
	} else if (!pairp(ks)) {
		return nil
	} else {
		s1 := xaFevCaseAddAtom(alHead(ks), seen)
		if (s1 == nil) {
			return nil
		} else {
			return xaFevCaseAddList(alTail(ks), s1)
		}
	}
}

// Validate one `case` clause key spec (atom, proper key list, or last-only `t`/`else`) and update duplicate-key set `seen`.
// local
func xaFevCaseKeyAdd(k any, isLast any, seen any) any {
	if (k == nil) {
		return seen
	} else if (symbolp(k) && (alEq(k, true) || alEqual(stringDowncase(alStr(k)), "else"))) {
		if alTruthy(isLast) {
			return seen
		} else {
			return nil
		}
	} else if pairp(k) {
		return xaFevCaseAddList(k, seen)
	} else {
		return xaFevCaseAddAtom(k, seen)
	}
}

// Pre-pass one expression for the direct host macro evaluator, lowering `quasiquote` and `->>`, normalizing variable and
// call-head symbols to lowercase interned symbols, and checking bindings, shadowing, and exact arities; returns `(t . expr)` or `nil`.
// local
func xaFevPrepEv(e any, lex any, harity any, kstk any) any {
	if ((e == nil) || alEq(e, true) || numberp(e) || f64p(e) || stringp(e)) {
		return xaFevPrepCo(e, harity, kstk)
	} else if symbolp(e) {
		nm := stringDowncase(alStr(e))
		if alHas(lex, nm) {
			return xaFevPrepCo(alSym(nm), harity, kstk)
		} else {
			return nil
		}
	} else if (!pairp(e)) {
		return nil
	} else if ((!symbolp(alHead(e))) || (alHead(e) == nil) || (xaFevPlen(e, 0) < 1)) {
		return nil
	} else {
		args := alTail(e)
		hn := stringDowncase(alStr(alHead(e)))
		hd := alSym(hn)
		if alEqual(hn, "quote") {
			if (pairp(args) && (alTail(args) == nil) && (!alTruthy(xaFevHasVeclitP([]any{alHead(args)})))) {
				return xaFevPrepCo(alCons(alSym("quote"), args), harity, kstk)
			} else {
				return nil
			}
		} else if alEqual(hn, "quasiquote") {
			if (pairp(args) && (alTail(args) == nil) && alTruthy(xaFevQqOkP([]any{alCons(alHead(args), 0)}))) {
				return xaFevPrepEv(xaQqExpandArgs(args), lex, harity, kstk)
			} else {
				return nil
			}
		} else if alEqual(hn, "->>") {
			if pairp(args) {
				th := xaFevThreadLoop(alHead(args), alTail(args))
				if (th == nil) {
					return nil
				} else {
					return xaFevPrepEv(alTail(th), lex, harity, kstk)
				}
			} else {
				return nil
			}
		} else if alEqual(hn, "if") {
			n := xaFevPlen(args, 0)
			if ((n == 2) || (n == 3)) {
				return xaFevPrepList(args, lex, harity, alCons([]any{1, hd}, kstk))
			} else {
				return nil
			}
		} else if (alEqual(hn, "and") || alEqual(hn, "or") || alEqual(hn, "progn")) {
			return xaFevPrepList(args, lex, harity, alCons([]any{1, hd}, kstk))
		} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
			isSt := alEqual(hn, "let*")
			if (pairp(args) &&
				pairp(alTail(args)) &&
				alTruthy(xaFevLetBndsOkP(alHead(args), isSt, map[any]any{}))) {
				return xaFevPrepBnds(alHead(args), nil, alTail(args), hd, lex, lex, isSt, harity, kstk)
			} else {
				return nil
			}
		} else if alEqual(hn, "cond") {
			return xaFevPrepCond(args, nil, hd, lex, harity, kstk)
		} else if alEqual(hn, "case") {
			if pairp(args) {
				return xaFevPrepEv(alHead(args), lex, harity, alCons([]any{4, hd, alTail(args), lex}, kstk))
			} else {
				return nil
			}
		} else if alEqual(hn, "lambda") {
			if (pairp(args) &&
				pairp(alTail(args)) &&
				(!(symbolp(nth(1, args)) && alEqual(stringDowncase(alStr(nth(1, args))), "->")))) {
				pr := xaFevLamParamsOk(alHead(args), map[any]any{}, nil)
				if (pr == nil) {
					return nil
				} else {
					pnames := alTail(pr)
					body := alTail(args)
					b0 := func() any { if (alTail(body) == nil) { return alHead(body) }; return alCons(alSym("progn"), body) }()
					return xaFevPrepEv(b0, xaFevShadowNames(pnames, lex), harity, alCons([]any{7, hd, pnames}, kstk))
				}
			} else {
				return nil
			}
		} else if alHas(lex, hn) {
			return xaFevPrepList(args, lex, harity, alCons([]any{1, hd}, kstk))
		} else if alHas(harity, hn) {
			if (xaFevPlen(args, 0) == alGet(harity, hn)) {
				return xaFevPrepList(args, lex, harity, alCons([]any{1, hd}, kstk))
			} else {
				return nil
			}
		} else if alTruthy(xaFevBiArityOkP(hn, xaFevPlen(args, 0))) {
			return xaFevPrepList(args, lex, harity, alCons([]any{1, hd}, kstk))
		} else {
			return nil
		}
	}
}

// Pre-pass a list of argument/body expressions under `lex` onto continuation stack `kstk`.
// local
func xaFevPrepList(xs any, lex any, harity any, kstk any) any {
	if (xs == nil) {
		return xaFevPrepCo(nil, harity, kstk)
	} else {
		return xaFevPrepEv(alHead(xs), lex, harity, alCons([]any{0, nil, alTail(xs), lex}, kstk))
	}
}

// Pre-pass `let`/`let*` binding initializers then body expressions tracking static lexical bindings.
// local
func xaFevPrepBnds(bs any, done any, body any, hd any, olex any, blex any, isSt any, harity any, kstk any) any {
	if (bs == nil) {
		return xaFevPrepList(body, blex, harity, alCons([]any{2, hd, reverse(done)}, kstk))
	} else {
		b := alHead(bs)
		bn := stringDowncase(alStr(alHead(b)))
		ilev := func() any { if alTruthy(isSt) { return blex }; return olex }()
		return xaFevPrepEv(
			nth(1, b),
			ilev,
			harity,
			alCons([]any{3, hd, alSym(bn), done, alTail(bs), body, olex, alPut(blex, bn, true), isSt}, kstk),
		)
	}
}

// Pre-pass `cond` clauses validating non-empty clauses and honoring lexical shadowing of `else`.
// local
func xaFevPrepCond(cls any, done any, hd any, lex any, harity any, kstk any) any {
	if (cls == nil) {
		return xaFevPrepCo(alCons(hd, reverse(done)), harity, kstk)
	} else {
		cl := alHead(cls)
		if (pairp(cl) && (xaFevPlen(cl, 0) >= 1)) {
			ct := alHead(cl)
			if (symbolp(ct) && alEqual(stringDowncase(alStr(ct)), "else") && (!(alHas(lex, "else")))) {
				if (alTail(cl) == nil) {
					return nil
				} else {
					return xaFevPrepList(
						alTail(cl),
						lex,
						harity,
						alCons([]any{1, alSym("else")}, alCons([]any{5, hd, done, alTail(cls), lex}, kstk)),
					)
				}
			} else {
				return xaFevPrepList(cl, lex, harity, alCons([]any{5, hd, done, alTail(cls), lex}, kstk))
			}
		} else {
			return nil
		}
	}
}

// Pre-pass `case` clauses validating key specs (rejecting duplicates) and pre-passing clause body forms under `lex`.
// local
func xaFevPrepCase(cls any, done any, hd any, scrut any, lex any, harity any, seen any, kstk any) any {
	if (cls == nil) {
		return xaFevPrepCo(alCons(hd, alCons(scrut, reverse(done))), harity, kstk)
	} else {
		cl := alHead(cls)
		rest := alTail(cls)
		if (pairp(cl) && (xaFevPlen(cl, 0) >= 2)) {
			s1 := xaFevCaseKeyAdd(alHead(cl), (rest == nil), seen)
			if (s1 == nil) {
				return nil
			} else {
				return xaFevPrepList(
					alTail(cl),
					lex,
					harity,
					alCons([]any{6, hd, scrut, alHead(cl), done, rest, lex, s1}, kstk),
				)
			}
		} else {
			return nil
		}
	}
}

// Continuation dispatcher for `xa-fev-prep-ev`.
// local
func xaFevPrepCo(val any, harity any, kstk any) any {
	if (kstk == nil) {
		return alCons(true, val)
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		k := alHead(fr)
		if (k == 0) {
			nd := alCons(val, nth(1, fr))
			td := nth(2, fr)
			if (td == nil) {
				return xaFevPrepCo(reverse(nd), harity, rem)
			} else {
				return xaFevPrepEv(alHead(td), nth(3, fr), harity, alCons([]any{0, nd, alTail(td), nth(3, fr)}, rem))
			}
		} else if (k == 1) {
			return xaFevPrepCo(alCons(nth(1, fr), val), harity, rem)
		} else if (k == 2) {
			return xaFevPrepCo(alCons(nth(1, fr), alCons(nth(2, fr), val)), harity, rem)
		} else if (k == 3) {
			return xaFevPrepBnds(
				nth(4, fr),
				alCons([]any{nth(2, fr), val}, nth(3, fr)),
				nth(5, fr),
				nth(1, fr),
				nth(6, fr),
				nth(7, fr),
				nth(8, fr),
				harity,
				rem,
			)
		} else if (k == 4) {
			return xaFevPrepCase(nth(2, fr), nil, nth(1, fr), val, nth(3, fr), harity, map[any]any{}, rem)
		} else if (k == 5) {
			return xaFevPrepCond(nth(3, fr), alCons(val, nth(2, fr)), nth(1, fr), nth(4, fr), harity, rem)
		} else if (k == 6) {
			return xaFevPrepCase(
				nth(5, fr),
				alCons(alCons(nth(3, fr), val), nth(4, fr)),
				nth(1, fr),
				nth(2, fr),
				nth(6, fr),
				harity,
				nth(7, fr),
				rem,
			)
		} else {
			return xaFevPrepCo([]any{nth(1, fr), nth(2, fr), val}, harity, rem)
		}
	}
}

// Wrap base type tag `ty` in `d` nested `(list-of ...)` constructors.
// local
func xaFevWrapListTy(ty any, d int64) any {
	if (d <= 0) {
		return ty
	} else {
		return xaFevWrapListTy(alCons(alSym("list-of"), ty), alWrap((d - 1)))
	}
}

// Tail-recursive parser for scalar/list or nested `(list T)` type annotations (up to depth 4), else `nil`.
// local
func xaFevScalarTyLoop(rawt any, d int64) any {
	if (symbolp(rawt) && (!(rawt == nil))) {
		s := stringDowncase(alStr(rawt))
		if (alEqual(s, "i64") ||
			alEqual(s, "str") ||
			alEqual(s, "bool") ||
			alEqual(s, "sym") ||
			alEqual(s, "any") ||
			alEqual(s, "list")) {
			return xaFevWrapListTy(s, d)
		} else {
			return nil
		}
	} else if ((d < 4) &&
		pairp(rawt) &&
		(xaFevPlen(rawt, 0) == 2) &&
		symbolp(alHead(rawt)) &&
		alEqual(stringDowncase(alStr(alHead(rawt))), "list")) {
		return xaFevScalarTyLoop(nth(1, rawt), alWrap((d + 1)))
	} else {
		return nil
	}
}

// Normalize a simple scalar/list or nested `(list T)` type annotation to a tag, else `nil`.
// local
func xaFevScalarTy(rawt any) any {
	return xaFevScalarTyLoop(rawt, 0)
}

// Parse helper parameter specs (bare symbols or 2-elem `(sym ScalarType)`) into `(names . tys)`, else `nil`.
// local
func xaFevParseHparams(ps any, nacc any, tacc any) any {
	if (ps == nil) {
		return alCons(reverse(nacc), reverse(tacc))
	} else if (!pairp(ps)) {
		return nil
	} else {
		p := alHead(ps)
		if (symbolp(p) &&
			(!(p == nil)) &&
			(!(alEq(p, true))) &&
			(!(alEqual(stringDowncase(alStr(p)), "&rest")))) {
			bn := stringDowncase(alStr(p))
			if alTruthy(xaChkBadBindP(bn, nil)) {
				return nil
			} else {
				return xaFevParseHparams(alTail(ps), alCons(bn, nacc), alCons(nil, tacc))
			}
		} else if (pairp(p) &&
			(xaFevPlen(p, 0) == 2) &&
			symbolp(alHead(p)) &&
			(!(alHead(p) == nil)) &&
			(!(alEq(alHead(p), true)))) {
			bn := stringDowncase(alStr(alHead(p)))
			ty := xaFevScalarTy(nth(1, p))
			if ((ty == nil) || alTruthy(xaChkBadBindP(bn, nil))) {
				return nil
			} else {
				return xaFevParseHparams(alTail(ps), alCons(bn, nacc), alCons(ty, tacc))
			}
		} else {
			return nil
		}
	}
}

// True when helper form head `hhd` is a type/data/struct declaration ignored unless its ops are actually called.
// local
func xaFevTypeDeclP(hhd any) any {
	return (alEqual(hhd, "struct") ||
		alEqual(hhd, "defstruct") ||
		alEqual(hhd, "data") ||
		alEqual(hhd, "type"))
}

// Collect eligible helper names and exact arities into `harity`, recording struct/data generated ops as `-1`
// (so any call fails closed to sandbox) and returning `nil` on duplicate or malformed helpers.
// local
func xaFevCollectHnames(helpers any, harity any) any {
	if ((helpers == nil) || (harity == nil)) {
		return harity
	} else {
		hf := alHead(helpers)
		if (pairp(hf) && symbolp(alHead(hf))) {
			hhd := stringDowncase(alStr(alHead(hf)))
			if alTruthy(xaFevTypeDeclP(hhd)) {
				return xaFevCollectHnames(alTail(helpers), xaUmacFevAddTdecl(hhd, hf, harity))
			} else if ((xaFevPlen(hf, 0) >= 4) &&
				symbolp(nth(1, hf)) &&
				(!(nth(1, hf) == nil)) &&
				(alEqual(hhd, "def") ||
					alEqual(hhd, "defun") ||
					alEqual(hhd, "def-") ||
					alEqual(hhd, "defun-local"))) {
				hnm := stringDowncase(alStr(nth(1, hf)))
				np := xaFevPlen(nth(2, hf), 0)
				if ((np < 0) || alHas(harity, hnm)) {
					return nil
				} else {
					return xaFevCollectHnames(alTail(helpers), alPut(harity, hnm, np))
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// True when any helper parameter type list contains an explicit non-nil type annotation.
// local
func xaFevAnyTyP(tys any) any {
	if (tys == nil) {
		return nil
	} else if (!(alHead(tys) == nil)) {
		return true
	} else {
		return xaFevAnyTyP(alTail(tys))
	}
}

// Convert a list of lowercase string names to interned symbols for zero-alloc symbol-keyed `xa-fev-eval` envs.
// local
func xaFevStrsToSyms(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaFevStrsToSyms(alTail(xs), alCons(alSym(alHead(xs)), acc))
	}
}

// Index eligible pure helpers into `(fn-map . has-typed-p)`, checking lexical scope, arity, and rejecting vector literals.
// local
func xaFevIndexHelpers(helpers any, harity any, fnMap any, typedP any) any {
	if (helpers == nil) {
		return alCons(fnMap, typedP)
	} else {
		hf := alHead(helpers)
		hhd := stringDowncase(alStr(alHead(hf)))
		if alTruthy(xaFevTypeDeclP(hhd)) {
			return xaFevIndexHelpers(alTail(helpers), harity, fnMap, typedP)
		} else {
			hnm := stringDowncase(alStr(nth(1, hf)))
			pinfo := xaFevParseHparams(nth(2, hf), nil, nil)
			lex0 := func() any { if (pinfo == nil) { return nil }; return xaFevPutNames(alHead(pinfo), map[any]any{}) }()
			sig := xaSplitDefunSig(alTail(alTail(alTail(hf))))
			cs := xaSplitDefunContracts(nth(4, sig), nil, nil, nil)
			rty := func() any { if alTruthy(alHead(sig)) { return xaFevScalarTy(nth(1, sig)) }; return alSym("none") }()
			body := nth(4, sig)
			if ((lex0 == nil) ||
				(rty == nil) ||
				alTruthy(nth(2, sig)) ||
				alTruthy(xaFevHasVeclitP(body)) ||
				(!(nth(0, cs) == nil)) ||
				(!(nth(1, cs) == nil)) ||
				(!(nth(2, cs) == nil)) ||
				(body == nil)) {
				return nil
			} else {
				b0 := func() any { if (alTail(body) == nil) { return alHead(body) }; return alCons(alSym("progn"), body) }()
				bp := xaFevPrepEv(b0, lex0, harity, nil)
				if (bp == nil) {
					return nil
				} else {
					rty1 := func() any { if alEq(rty, alSym("none")) { return nil }; return rty }()
					return xaFevIndexHelpers(
						alTail(helpers),
						harity,
						alPut(fnMap, alSym(hnm), []any{xaFevStrsToSyms(alHead(pinfo), nil), alTail(pinfo), rty1, alTail(bp)}),
						alOr(
							typedP,
							func() any {
								return alOr((!(rty1 == nil)), func() any { return xaFevAnyTyP(alTail(pinfo)) })
							},
						),
					)
				}
			}
		}
	}
}

// Lower symbolic names in a `defmacro` fixed parameter list to lowercase strings.
// local
func xaFevSymNames(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaFevSymNames(alTail(xs), alCons(stringDowncase(alStr(alHead(xs))), acc))
	}
}

// Index eligible ready `defmacro` definitions into `mac-map`, rejecting empty macro names and vector literals.
// local
func xaFevIndexMacros(ready any, harity any, macMap any) any {
	if (ready == nil) {
		return macMap
	} else {
		mf := alHead(ready)
		mname := stringDowncase(alStr(nth(1, mf)))
		ps := xaUmacParseParamsLoop(nth(2, mf), nil, nil, mname)
		fixed := xaFevSymNames(alHead(ps), nil)
		rname := func() any { if (alTail(ps) == nil) { return nil }; return stringDowncase(alStr(alTail(ps))) }()
		lex0 := xaFevPutNames(
			fixed,
			func() any { if (rname == nil) { return alPut(map[any]any{}, "__xam_mid", true) }; return alPut(alPut(map[any]any{}, "__xam_mid", true), rname, true) }(),
		)
		rawBody := alTail(alTail(alTail(mf)))
		b0 := func() any { if (alTail(rawBody) == nil) { return alHead(rawBody) }; return alCons(alSym("progn"), rawBody) }()
		b1 := xaUmacRwGsEval(b0, nil, 0, nil)
		bp := func() any { if ((alLen(mname) == 0) || (lex0 == nil) || alTruthy(xaFevHasVeclitP(rawBody))) { return nil }; return xaFevPrepEv(b1, lex0, harity, nil) }()
		if (bp == nil) {
			return nil
		} else {
			return xaFevIndexMacros(
				alTail(ready),
				harity,
				alPut(macMap, mname, []any{
					xaFevStrsToSyms(fixed, nil),
					func() any { if (rname == nil) { return nil }; return alSym(rname) }(),
					xaFevPlen(fixed, 0),
					alTail(bp),
				}),
			)
		}
	}
}

// True when static type `act` is compatible with declared target type `exp` under Alien gradual typing.
// True when static type `ty` is a `lambda` function descriptor `('fn arity . ret)`.
// local
func xaFevFnTyP(ty any) any {
	return (pairp(ty) && alEq(alHead(ty), alSym("fn")))
}

// Check whether actual static type `act` is compatible with expected `exp` (treating `"lam-p"` like `"any"` for builtins).
// local
func xaFevTyCompatP(act any, exp any) any {
	if ((exp == nil) ||
		alEqual(exp, "any") ||
		alEqual(act, "any") ||
		alEqual(act, "lam-p") ||
		alEqual(act, "bot") ||
		alEqual(act, exp)) {
		return true
	} else if (alEqual(act, "nil") &&
		(alEqual(exp, "bool") ||
			alEqual(exp, "list") ||
			(pairp(exp) && alEq(alHead(exp), alSym("list-of"))))) {
		return true
	} else if (alEqual(act, "pair") && alEqual(exp, "list")) {
		return true
	} else if (pairp(act) && alEq(alHead(act), alSym("list-of")) && alEqual(exp, "list")) {
		return true
	} else {
		return nil
	}
}

// Check helper-call argument types `atys` against `ptys`, rejecting unannotated lambda parameters (`"lam-p"`) into
// concrete typed helper parameters so dead-branch call mismatches fall back to the sandbox compiler.
// local
func xaFevTchkUargsP(atys any, ptys any) any {
	if ((atys == nil) && (ptys == nil)) {
		return true
	} else if ((atys == nil) || (ptys == nil)) {
		return nil
	} else if (alEqual(alHead(atys), "lam-p") &&
		(!(alHead(ptys) == nil)) &&
		(!(alEqual(alHead(ptys), "any")))) {
		return nil
	} else if alTruthy(xaFevTyCompatP(alHead(atys), alHead(ptys))) {
		return xaFevTchkUargsP(alTail(atys), alTail(ptys))
	} else {
		return nil
	}
}

// Join two branch static types conservatively, preserving `"lam-p"` polymorphism taint as `"unk"` when mixed.
// local
func xaFevTyJoin(t1 any, t2 any) any {
	if alEqual(t1, "bot") {
		return t2
	} else if alEqual(t2, "bot") {
		return t1
	} else if alEqual(t1, t2) {
		return t1
	} else if (alEqual(t1, "unk") || alEqual(t2, "unk") || alEqual(t1, "lam-p") || alEqual(t2, "lam-p")) {
		return "unk"
	} else if ((alEqual(t1, "pair") ||
			alEqual(t1, "list") ||
			(pairp(t1) && alEq(alHead(t1), alSym("list-of")))) &&
		(alEqual(t2, "pair") ||
			alEqual(t2, "list") ||
			(pairp(t2) && alEq(alHead(t2), alSym("list-of"))))) {
		return "list"
	} else if (alEqual(t1, "nil") &&
		(alEqual(t2, "bool") ||
			alEqual(t2, "list") ||
			(pairp(t2) && alEq(alHead(t2), alSym("list-of"))))) {
		return t2
	} else if (alEqual(t2, "nil") &&
		(alEqual(t1, "bool") ||
			alEqual(t1, "list") ||
			(pairp(t1) && alEq(alHead(t1), alSym("list-of"))))) {
		return t1
	} else {
		return "any"
	}
}

// Join a list of branch static types conservatively into `acc`.
// local
func xaFevTyJoinAll(ts any, acc any) any {
	if (ts == nil) {
		return acc
	} else {
		return xaFevTyJoinAll(alTail(ts), xaFevTyJoin(acc, alHead(ts)))
	}
}

// Check every argument type in `atys` against helper parameter types `ptys`.
// local
func xaFevTchkArgsP(atys any, ptys any) any {
	if ((atys == nil) && (ptys == nil)) {
		return true
	} else if ((atys == nil) || (ptys == nil)) {
		return nil
	} else if alTruthy(xaFevTyCompatP(alHead(atys), alHead(ptys))) {
		return xaFevTchkArgsP(alTail(atys), alTail(ptys))
	} else {
		return nil
	}
}

// Check every argument type in `atys` against a uniform expected type `exp`.
// local
func xaFevTchkAllP(atys any, exp any) any {
	if (atys == nil) {
		return true
	} else if alTruthy(xaFevTyCompatP(alHead(atys), exp)) {
		return xaFevTchkAllP(alTail(atys), exp)
	} else {
		return nil
	}
}

// Static result type for list/pair accessors (`car`/`cdr`/`caar`/`cadr`/`cdar`/`cddr`) preserving `(list T)` element types
// and tainting unannotated lambda parameters (`"lam-p"`) as `"unk"` so polymorphic dead-branch mismatches fall back.
// local
func xaFevBiListAcc(hn any, ty any) any {
	if alEqual(ty, "lam-p") {
		return "unk"
	} else if alEqual(ty, "unk") {
		return "unk"
	} else if (pairp(ty) && alEq(alHead(ty), alSym("list-of"))) {
		el := alTail(ty)
		if (alEqual(hn, "car") || alEqual(hn, "cadr")) {
			return el
		} else if (alEqual(hn, "cdr") || alEqual(hn, "cddr")) {
			return ty
		} else if alEqual(hn, "caar") {
			if (pairp(el) && alEq(alHead(el), alSym("list-of"))) {
				return alTail(el)
			} else if (alEqual(el, "any") || alEqual(el, "list") || alEqual(el, "pair") || alEqual(el, "bot")) {
				return "any"
			} else {
				return nil
			}
		} else {
			if (pairp(el) && alEq(alHead(el), alSym("list-of"))) {
				return el
			} else if (alEqual(el, "any") || alEqual(el, "list") || alEqual(el, "pair") || alEqual(el, "bot")) {
				return "any"
			} else {
				return nil
			}
		}
	} else if (alEqual(ty, "any") ||
		alEqual(ty, "list") ||
		alEqual(ty, "pair") ||
		alEqual(ty, "nil") ||
		alEqual(ty, "bot")) {
		return "any"
	} else {
		return nil
	}
}

// Static type check + result type for builtin `hn` applied to `atys`; returns type string or `nil` on mismatch.
// local
func xaFevBiTchk(hn any, atys any) any {
	if alEqual(hn, "error") {
		return "bot"
	} else if alTruthy(xaStrIn(hn, "cat", "string-append", "string-downcase")) {
		if alTruthy(xaFevTchkAllP(atys, "str")) {
			return "str"
		} else {
			return nil
		}
	} else if alTruthy(xaStrIn(hn, "sub", "substring")) {
		if alTruthy(xaFevTchkArgsP(atys, []any{"str", "i64", "i64"})) {
			return "str"
		} else {
			return nil
		}
	} else if alEqual(hn, "string-find") {
		if alTruthy(xaFevTchkArgsP(atys, []any{"str", "str", "i64"})) {
			return "i64"
		} else {
			return nil
		}
	} else if alEqual(hn, "string-eq-at") {
		if alTruthy(xaFevTchkArgsP(atys, []any{"str", "i64", "str"})) {
			return "bool"
		} else {
			return nil
		}
	} else if alTruthy(xaStrIn(hn, "char-code-at", "byte")) {
		if alTruthy(xaFevTchkArgsP(atys, []any{"str", "i64"})) {
			return "i64"
		} else {
			return nil
		}
	} else if alEqual(hn, "string-length") {
		if alTruthy(xaFevTchkArgsP(atys, []any{"str"})) {
			return "i64"
		} else {
			return nil
		}
	} else if alTruthy(xaStrIn(hn, "len", "length")) {
		if alTruthy(xaFevFnTyP(alHead(atys))) {
			return nil
		} else {
			return "i64"
		}
	} else if alEqual(hn, "at") {
		if ((!alTruthy(xaFevFnTyP(alHead(atys)))) && alTruthy(xaFevTyCompatP(nth(1, atys), "i64"))) {
			a0 := alHead(atys)
			if alEqual(a0, "str") {
				return "i64"
			} else if (pairp(a0) && alEq(alHead(a0), alSym("list-of"))) {
				return alTail(a0)
			} else if (alEqual(a0, "unk") || alEqual(a0, "lam-p")) {
				return "unk"
			} else {
				return "any"
			}
		} else {
			return nil
		}
	} else if alTruthy(xaStrIn(hn, "str", "format-sexp")) {
		return "str"
	} else if alEqual(hn, "symbol-to-string") {
		if alTruthy(xaFevTchkArgsP(atys, []any{"sym"})) {
			return "str"
		} else {
			return nil
		}
	} else if alTruthy(xaStrIn(hn, "bytes-byte", "bytes-u32")) {
		if alTruthy(xaFevTchkArgsP(atys, []any{"i64"})) {
			return "str"
		} else {
			return nil
		}
	} else if alEqual(hn, "bytes-concat") {
		if alTruthy(xaFevTchkArgsP(atys, []any{"list"})) {
			return "str"
		} else {
			return nil
		}
	} else if alTruthy(xaStrIn(hn, "sym", "string-to-symbol")) {
		return "sym"
	} else if alTruthy(xaStrIn(hn, "fx+", "fx-", "fx*", "fx/", "fxmod", "-", "/", "mod")) {
		if alTruthy(xaFevTchkArgsP(atys, []any{"i64", "i64"})) {
			return "i64"
		} else {
			return nil
		}
	} else if (alEqual(hn, "+") || alEqual(hn, "*")) {
		if alTruthy(xaFevTchkAllP(atys, "i64")) {
			return "i64"
		} else {
			return nil
		}
	} else if alTruthy(xaStrIn(hn, "fx=", "fx<", "fx>", "fx<=", "fx>=", "=", "<", ">", "<=", ">=")) {
		if alTruthy(xaFevTchkArgsP(atys, []any{"i64", "i64"})) {
			return "bool"
		} else {
			return nil
		}
	} else if alTruthy(xaStrIn(
		hn,
		"null",
		"not",
		"pairp",
		"symbolp",
		"stringp",
		"numberp",
		"f64p",
		"vecp",
		"eq",
		"equal",
		"xa-std-proper-list-p",
	)) {
		return "bool"
	} else if alEqual(hn, "nth") {
		if alTruthy(xaFevTyCompatP(alHead(atys), "i64")) {
			a1 := nth(1, atys)
			if (pairp(a1) && alEq(alHead(a1), alSym("list-of"))) {
				return alTail(a1)
			} else if (alEqual(a1, "unk") || alEqual(a1, "lam-p")) {
				return "unk"
			} else {
				return "any"
			}
		} else {
			return nil
		}
	} else if alTruthy(xaStrIn(hn, "car", "cdr", "caar", "cadr", "cdar", "cddr")) {
		return xaFevBiListAcc(hn, alHead(atys))
	} else if alEqual(hn, "__xam_mg") {
		if alTruthy(xaFevTchkArgsP(atys, []any{"i64", "str"})) {
			return "sym"
		} else {
			return nil
		}
	} else if alEqual(hn, "__xam_len") {
		if alTruthy(xaFevTyCompatP(nth(1, atys), "i64")) {
			return "i64"
		} else {
			return nil
		}
	} else if alEqual(hn, "__xam_drop") {
		if alTruthy(xaFevTyCompatP(alHead(atys), "i64")) {
			return "any"
		} else {
			return nil
		}
	} else if alEqual(hn, "reverse") {
		a0 := alHead(atys)
		if (pairp(a0) && alEq(alHead(a0), alSym("list-of"))) {
			return a0
		} else {
			return "list"
		}
	} else if alEqual(hn, "list") {
		return "list"
	} else if alEqual(hn, "cons") {
		return "pair"
	} else {
		return "any"
	}
}

// Tail-recursive conservative static type checker over pre-passed expressions (invoked only when typed helpers exist
// so dead-branch call/return mismatches fall back cleanly to the sandbox compiler).
// local
func xaFevTchkEv(e any, tenv any, fnMap any, req any, kstk any) any {
	if (e == nil) {
		return xaFevTchkCo("nil", fnMap, req, kstk)
	} else if alEq(e, true) {
		return xaFevTchkCo("bool", fnMap, req, kstk)
	} else if f64p(e) {
		return xaFevTchkCo("f64", fnMap, req, kstk)
	} else if numberp(e) {
		return xaFevTchkCo(
			func() any {
				d := xaTypIntLitType(e)
				if alEqual(d, 1) {
					return "i64"
				} else if (alEqual(d, 0) || alEqual(d, "i64b")) {
					return "any"
				} else {
					return "int"
				}
			}(),
			fnMap,
			req,
			kstk,
		)
	} else if stringp(e) {
		return xaFevTchkCo("str", fnMap, req, kstk)
	} else if symbolp(e) {
		return xaFevTchkCo(
			func() any {
				v := alGet(tenv, e)
				if (v == nil) {
					return "any"
				} else {
					return v
				}
			}(),
			fnMap,
			req,
			kstk,
		)
	} else {
		hd := alHead(e)
		args := alTail(e)
		if alEq(hd, alSym("quote")) {
			q := alHead(args)
			return xaFevTchkCo(
				func() any {
					if (pairp(req) && alEq(alHead(req), alSym("list-of")) && (xaFevValTyFuel(q, req, 65536) > 0)) {
						return req
					} else if (q == nil) {
						return "nil"
					} else if alEq(q, true) {
						return "bool"
					} else if symbolp(q) {
						return "sym"
					} else if stringp(q) {
						return "str"
					} else if f64p(q) {
						return "f64"
					} else if numberp(q) {
						d := xaTypIntLitType(q)
						if alEqual(d, 1) {
							return "i64"
						} else if (alEqual(d, 0) || alEqual(d, "i64b")) {
							return "any"
						} else {
							return "int"
						}
					} else if pairp(q) {
						return "list"
					} else {
						return "any"
					}
				}(),
				fnMap,
				req,
				kstk,
			)
		} else if alEq(hd, alSym("lambda")) {
			pnames := alHead(args)
			body := nth(1, args)
			return xaFevTchkEv(
				body,
				xaFevTchkLamPenv(pnames, tenv),
				fnMap,
				nil,
				alCons([]any{12, xaFevPlen(pnames, 0), req}, kstk),
			)
		} else if alEq(hd, alSym("if")) {
			return xaFevTchkEv(
				alHead(args),
				tenv,
				fnMap,
				nil,
				alCons([]any{
					0,
					nth(1, args),
					func() any { if pairp(alTail(alTail(args))) { return nth(2, args) }; return nil }(),
					tenv,
					req,
				}, kstk),
			)
		} else if alEq(hd, alSym("progn")) {
			return xaFevTchkSeq(args, tenv, fnMap, req, kstk)
		} else if (alEq(hd, alSym("and")) || alEq(hd, alSym("or"))) {
			if (args == nil) {
				return xaFevTchkCo("bool", fnMap, req, kstk)
			} else {
				return xaFevTchkList(args, tenv, fnMap, alCons([]any{7, alEq(hd, alSym("or")), req}, kstk))
			}
		} else if (alEq(hd, alSym("let")) || alEq(hd, alSym("let*"))) {
			bs := alHead(args)
			body := alTail(args)
			if (bs == nil) {
				return xaFevTchkSeq(body, tenv, fnMap, req, kstk)
			} else {
				return xaFevTchkEv(
					nth(1, alHead(bs)),
					tenv,
					fnMap,
					nil,
					alCons([]any{2, alHead(alHead(bs)), alTail(bs), body, tenv, tenv, alEq(hd, alSym("let*")), req}, kstk),
				)
			}
		} else if alEq(hd, alSym("cond")) {
			if (args == nil) {
				return xaFevTchkCo("nil", fnMap, req, kstk)
			} else {
				return xaFevTchkCond(args, "bot", nil, tenv, fnMap, req, kstk)
			}
		} else if alEq(hd, alSym("case")) {
			return xaFevTchkEv(alHead(args), tenv, fnMap, nil, alCons([]any{4, alTail(args), tenv, req}, kstk))
		} else if alHas(tenv, hd) {
			tv := alGet(tenv, hd)
			if (alEqual(tv, "any") || alEqual(tv, "lam-p")) {
				if (args == nil) {
					return xaFevTchkCo("any", fnMap, req, kstk)
				} else {
					return xaFevTchkList(args, tenv, fnMap, alCons([]any{13, "any", req}, kstk))
				}
			} else if (pairp(tv) && alEq(alHead(tv), alSym("fn")) && (alHead(alTail(tv)) == xaFevPlen(args, 0))) {
				rt0 := alTail(alTail(tv))
				rt := func() any { if alEqual(rt0, "lam-p") { return "unk" }; return rt0 }()
				if (args == nil) {
					return xaFevTchkCo(rt, fnMap, req, kstk)
				} else {
					return xaFevTchkList(args, tenv, fnMap, alCons([]any{13, rt, req}, kstk))
				}
			} else {
				return nil
			}
		} else if (args == nil) {
			return xaFevTchkCall(hd, nil, fnMap, req, kstk)
		} else {
			return xaFevTchkList(args, tenv, fnMap, alCons([]any{6, hd, req}, kstk))
		}
	}
}

// Type-check a sequence of body expressions, enforcing `req` only on the tail expression.
// local
func xaFevTchkSeq(xs any, tenv any, fnMap any, req any, kstk any) any {
	if (xs == nil) {
		return xaFevTchkCo("nil", fnMap, req, kstk)
	} else if (alTail(xs) == nil) {
		return xaFevTchkEv(alHead(xs), tenv, fnMap, req, kstk)
	} else {
		return xaFevTchkEv(alHead(xs), tenv, fnMap, nil, alCons([]any{8, alTail(xs), tenv, req}, kstk))
	}
}

// Type-check a list of expressions under `tenv`, delivering reversed types to `kstk`.
// local
func xaFevTchkList(xs any, tenv any, fnMap any, kstk any) any {
	if (xs == nil) {
		return xaFevTchkCo(nil, fnMap, nil, kstk)
	} else {
		return xaFevTchkEv(alHead(xs), tenv, fnMap, nil, alCons([]any{5, nil, alTail(xs), tenv}, kstk))
	}
}

// Type-check `cond` clauses, checking each clause body against `req` and accounting for implicit nil fallthrough.
// local
func xaFevTchkCond(cls any, accTy any, hasDef any, tenv any, fnMap any, req any, kstk any) any {
	if (cls == nil) {
		if ((!alTruthy(hasDef)) && (!(req == nil)) && (!(alTruthy(xaFevTyCompatP("nil", req))))) {
			return nil
		} else {
			return xaFevTchkCo(
				func() any { if alTruthy(hasDef) { return func() any { if alEqual(accTy, "bot") { return "nil" }; return accTy }() }; return xaFevTyJoin(accTy, "nil") }(),
				fnMap,
				req,
				kstk,
			)
		}
	} else {
		cl := alHead(cls)
		ct := alHead(cl)
		cb := alTail(cl)
		if (alEq(ct, alSym("else")) && (!(alHas(tenv, alSym("else"))))) {
			return xaFevTchkSeq(cb, tenv, fnMap, req, alCons([]any{3, alTail(cls), accTy, true, tenv, req}, kstk))
		} else {
			return xaFevTchkEv(
				ct,
				tenv,
				fnMap,
				nil,
				alCons([]any{9, cb, alTail(cls), accTy, alOr(hasDef, func() any { return alEq(ct, true) }), tenv, req}, kstk),
			)
		}
	}
}

// Type-check `case` clause bodies against `req` and account for implicit nil fallthrough when no default clause exists.
// local
func xaFevTchkCase(cls any, accTy any, hasDef any, tenv any, fnMap any, req any, kstk any) any {
	if (cls == nil) {
		if ((!alTruthy(hasDef)) && (!(req == nil)) && (!(alTruthy(xaFevTyCompatP("nil", req))))) {
			return nil
		} else {
			return xaFevTchkCo(
				func() any { if alTruthy(hasDef) { return func() any { if alEqual(accTy, "bot") { return "nil" }; return accTy }() }; return xaFevTyJoin(accTy, "nil") }(),
				fnMap,
				req,
				kstk,
			)
		}
	} else {
		cl := alHead(cls)
		ck := alHead(cl)
		defP := alOr(
			hasDef,
			func() any {
				return (symbolp(ck) && (alEq(ck, true) || alEqual(stringDowncase(alStr(ck)), "else")))
			},
		)
		return xaFevTchkSeq(
			alTail(cl),
			tenv,
			fnMap,
			req,
			alCons([]any{10, alTail(cls), accTy, defP, tenv, req}, kstk),
		)
	}
}

// Verify call `(hd . atys)` against helper signature or builtin table.
// local
func xaFevTchkCall(hd any, atys any, fnMap any, req any, kstk any) any {
	if alHas(fnMap, hd) {
		hf := alGet(fnMap, hd)
		if alTruthy(xaFevTchkUargsP(atys, nth(1, hf))) {
			return xaFevTchkCo(
				func() any {
					rt := nth(2, hf)
					if (rt == nil) {
						it := nth(4, hf)
						if (it == nil) {
							return "bot"
						} else {
							return it
						}
					} else {
						return rt
					}
				}(),
				fnMap,
				req,
				kstk,
			)
		} else {
			return nil
		}
	} else {
		rt := xaFevBiTchk(alStr(hd), atys)
		if (rt == nil) {
			return nil
		} else {
			return xaFevTchkCo(rt, fnMap, req, kstk)
		}
	}
}

// Continuation dispatcher for `xa-fev-tchk-ev`, failing closed (`nil`) on any type mismatch against `req`.
// local
func xaFevTchkCo(ty any, fnMap any, req any, kstk any) any {
	if ((!(req == nil)) && (!(alTruthy(xaFevTyCompatP(ty, req))))) {
		return nil
	} else if (kstk == nil) {
		return ty
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		k := alHead(fr)
		if (k == 0) {
			return xaFevTchkEv(
				nth(1, fr),
				nth(3, fr),
				fnMap,
				nth(4, fr),
				alCons([]any{1, nth(2, fr), nth(3, fr), nth(4, fr)}, rem),
			)
		} else if (k == 1) {
			return xaFevTchkEv(nth(1, fr), nth(2, fr), fnMap, nth(3, fr), alCons([]any{11, ty, nth(3, fr)}, rem))
		} else if (k == 2) {
			isSt := nth(6, fr)
			td := nth(2, fr)
			nenv := alPut(nth(5, fr), nth(1, fr), ty)
			if (td == nil) {
				return xaFevTchkSeq(nth(3, fr), nenv, fnMap, nth(7, fr), rem)
			} else {
				return xaFevTchkEv(
					nth(1, alHead(td)),
					func() any { if alTruthy(isSt) { return nenv }; return nth(4, fr) }(),
					fnMap,
					nil,
					alCons([]any{2, alHead(alHead(td)), alTail(td), nth(3, fr), nth(4, fr), nenv, isSt, nth(7, fr)}, rem),
				)
			}
		} else if (k == 3) {
			return xaFevTchkCond(
				nth(1, fr),
				xaFevTyJoin(nth(2, fr), ty),
				nth(3, fr),
				nth(4, fr),
				fnMap,
				nth(5, fr),
				rem,
			)
		} else if (k == 4) {
			return xaFevTchkCase(nth(1, fr), "bot", nil, nth(2, fr), fnMap, nth(3, fr), rem)
		} else if (k == 5) {
			nd := alCons(ty, nth(1, fr))
			td := nth(2, fr)
			if (td == nil) {
				return xaFevTchkCo(reverse(nd), fnMap, nil, rem)
			} else {
				return xaFevTchkEv(
					alHead(td),
					nth(3, fr),
					fnMap,
					nil,
					alCons([]any{5, nd, alTail(td), nth(3, fr)}, rem),
				)
			}
		} else if (k == 6) {
			return xaFevTchkCall(nth(1, fr), ty, fnMap, nth(2, fr), rem)
		} else if (k == 7) {
			return xaFevTchkCo(
				func() any {
					if alTruthy(nth(1, fr)) {
						return xaFevTyJoinAll(ty, "bot")
					} else if alEqual(alHead(reverse(ty)), "bool") {
						return "bool"
					} else {
						return "any"
					}
				}(),
				fnMap,
				nth(2, fr),
				rem,
			)
		} else if (k == 8) {
			return xaFevTchkSeq(nth(1, fr), nth(2, fr), fnMap, nth(3, fr), rem)
		} else if (k == 9) {
			if (nth(1, fr) == nil) {
				return xaFevTchkCond(
					nth(2, fr),
					xaFevTyJoin(nth(3, fr), ty),
					nth(4, fr),
					nth(5, fr),
					fnMap,
					nth(6, fr),
					rem,
				)
			} else {
				return xaFevTchkSeq(
					nth(1, fr),
					nth(5, fr),
					fnMap,
					nth(6, fr),
					alCons([]any{3, nth(2, fr), nth(3, fr), nth(4, fr), nth(5, fr), nth(6, fr)}, rem),
				)
			}
		} else if (k == 10) {
			return xaFevTchkCase(
				nth(1, fr),
				xaFevTyJoin(nth(2, fr), ty),
				nth(3, fr),
				nth(4, fr),
				fnMap,
				nth(5, fr),
				rem,
			)
		} else if (k == 11) {
			return xaFevTchkCo(xaFevTyJoin(nth(1, fr), ty), fnMap, nth(2, fr), rem)
		} else if (k == 12) {
			return xaFevTchkCo(alCons(alSym("fn"), alCons(nth(1, fr), ty)), fnMap, nth(2, fr), rem)
		} else {
			return xaFevTchkCo(nth(1, fr), fnMap, nth(2, fr), rem)
		}
	}
}

// Bind unannotated `lambda` parameters to `"lam-p"` in `tenv` so typed user helper calls on them fall back cleanly.
// local
func xaFevTchkLamPenv(pnames any, env any) any {
	if (pnames == nil) {
		return env
	} else {
		return xaFevTchkLamPenv(alTail(pnames), alPut(env, alHead(pnames), "lam-p"))
	}
}

// Push every element of list `xs` onto stack `stk` (elements only, never list tails).
// local
func xaFevPushElems(xs any, stk any) any {
	if pairp(xs) {
		return xaFevPushElems(alTail(xs), alCons(alHead(xs), stk))
	} else {
		return stk
	}
}

// True when any non-quoted subexpression in element stack `stk` is a `(lambda ...)` form.
// local
func xaFevExprHasLamP(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (!pairp(e)) {
			return xaFevExprHasLamP(rem)
		} else if alEq(alHead(e), alSym("quote")) {
			return xaFevExprHasLamP(rem)
		} else if alEq(alHead(e), alSym("lambda")) {
			return true
		} else {
			return xaFevExprHasLamP(xaFevPushElems(e, rem))
		}
	}
}

// True when any indexed helper or macro body contains a `(lambda ...)` form.
// local
func xaFevEnvHasLamP(fks any, fnMap any, mks any, macMap any) any {
	if pairp(fks) {
		if alTruthy(xaFevExprHasLamP([]any{nth(3, alGet(fnMap, alHead(fks)))})) {
			return true
		} else {
			return xaFevEnvHasLamP(alTail(fks), fnMap, mks, macMap)
		}
	} else if pairp(mks) {
		if alTruthy(xaFevExprHasLamP([]any{nth(3, alGet(macMap, alHead(mks)))})) {
			return true
		} else {
			return xaFevEnvHasLamP(nil, fnMap, alTail(mks), macMap)
		}
	} else {
		return nil
	}
}

// Build initial parameter type map for `xa-fev-tchk-ev`.
// local
func xaFevTchkPenv(pnames any, ptys any, env any) any {
	if (pnames == nil) {
		return env
	} else {
		return xaFevTchkPenv(
			alTail(pnames),
			func() any { if (ptys == nil) { return nil }; return alTail(ptys) }(),
			alPut(env, alHead(pnames), func() any { if ((ptys == nil) || (alHead(ptys) == nil)) { return "any" }; return alHead(ptys) }()),
		)
	}
}

// Type-check every indexed helper body in `fn-map`.
// local
func xaFevTchkHelpers(ks any, fnMap any) any {
	if (ks == nil) {
		return true
	} else {
		hf := alGet(fnMap, alHead(ks))
		tenv := xaFevTchkPenv(nth(0, hf), nth(1, hf), map[any]any{})
		if (xaFevTchkEv(nth(3, hf), tenv, fnMap, nth(2, hf), nil) == nil) {
			return nil
		} else {
			return xaFevTchkHelpers(alTail(ks), fnMap)
		}
	}
}

// Type-check every indexed macro body in `mac-map` against `fn-map`.
// local
func xaFevTchkMacros(ks any, macMap any, fnMap any) any {
	if (ks == nil) {
		return true
	} else {
		mf := alGet(macMap, alHead(ks))
		t0 := alPut(map[any]any{}, alSym("__xam_mid"), "i64")
		t1 := func() any { if (nth(1, mf) == nil) { return t0 }; return alPut(t0, nth(1, mf), "list") }()
		tenv := xaFevTchkPenv(nth(0, mf), nil, t1)
		if (xaFevTchkEv(nth(3, mf), tenv, fnMap, nil, nil) == nil) {
			return nil
		} else {
			return xaFevTchkMacros(alTail(ks), macMap, fnMap)
		}
	}
}

// One untyped-helper inference pass: slot 4 := body type under `src` (`unk` on error; uninferred callees read `bot`).
// local
func xaFevInferPass(ks any, src any, fm any, chg any) any {
	if (ks == nil) {
		return alCons(fm, chg)
	} else {
		hf := alGet(src, alHead(ks))
		ty := func() any { if (nth(2, hf) == nil) { return xaFevTchkEv(nth(3, hf), xaFevTchkPenv(nth(0, hf), nth(1, hf), map[any]any{}), src, nil, nil) }; return true }()
		it := func() any { if (ty == nil) { return "unk" }; return ty }()
		if alEq(ty, true) {
			return xaFevInferPass(alTail(ks), src, fm, chg)
		} else {
			return xaFevInferPass(
				alTail(ks),
				src,
				alPut(fm, alHead(ks), []any{nth(0, hf), nth(1, hf), nil, nth(3, hf), it}),
				alOr(chg, func() any { return (!(alEqual(it, nth(4, hf)))) }),
			)
		}
	}
}

// Infer untyped helper result types (the sandbox compiler infers them) to a fixpoint within `n` passes, else `nil`.
// local
func xaFevInferRtys(fm any, n any) any {
	r := xaFevInferPass(mapKeys(fm), fm, fm, nil)
	if (!alTruthy(alTail(r))) {
		return alHead(r)
	} else if (n > 0) {
		return xaFevInferRtys(alHead(r), alWrap((n - 1)))
	} else {
		return nil
	}
}

// Build `(fn-map . mac-map)` for direct host macro evaluation when no builtins are shadowed, all ready macros and
// helpers lie inside the pure Stage-0 subset, and static checks pass; returns `nil` to fall back to sandbox JIT.
func xaFevBuildEnv(ready any, helpers any, forms any) any {
	if (!(xaPrepShadowNames(forms, nil) == nil)) {
		return nil
	} else {
		hset := xaFevCollectHnames(helpers, map[any]any{})
		if (hset == nil) {
			return nil
		} else {
			hres := xaFevIndexHelpers(helpers, hset, map[any]any{}, nil)
			if (hres == nil) {
				return nil
			} else {
				typedP := alTail(hres)
				fnMap := func() any { if alTruthy(typedP) { return xaFevInferRtys(alHead(hres), 6) }; return alHead(hres) }()
				macMap := xaFevIndexMacros(ready, hset, map[any]any{})
				if ((fnMap == nil) || (macMap == nil)) {
					return nil
				} else if ((alTruthy(typedP) || alTruthy(xaFevEnvHasLamP(mapKeys(fnMap), fnMap, mapKeys(macMap), macMap))) &&
					((xaFevTchkHelpers(mapKeys(fnMap), fnMap) == nil) ||
						(xaFevTchkMacros(mapKeys(macMap), macMap, fnMap) == nil))) {
					return nil
				} else {
					return alCons(fnMap, macMap)
				}
			}
		}
	}
}

// Iterative fuel-charged runtime value guard supporting scalar, `list`, and nested `(list-of T)` specs; returns remaining fuel or -1.
// local
func xaFevValTyStk(stk any, fuel any) any {
	if (fuel <= 0) {
		return -1
	} else if (stk == nil) {
		return fuel
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		v := alHead(it)
		ty := alTail(it)
		if ((ty == nil) || alEqual(ty, "any")) {
			return xaFevValTyStk(rem, fuel)
		} else if alEqual(ty, "bool") {
			if ((v == nil) || alEq(v, true)) {
				return xaFevValTyStk(rem, fuel)
			} else {
				return -1
			}
		} else if alEqual(ty, "i64") {
			if (numberp(v) && (!f64p(v)) && alTruthy(xaFixnumFits(v))) {
				return xaFevValTyStk(rem, fuel)
			} else {
				return -1
			}
		} else if alEqual(ty, "str") {
			if stringp(v) {
				return xaFevValTyStk(rem, fuel)
			} else {
				return -1
			}
		} else if alEqual(ty, "sym") {
			if symbolp(v) {
				return xaFevValTyStk(rem, fuel)
			} else {
				return -1
			}
		} else if alEqual(ty, "list") {
			pl := xaFevPlenLim(v, 0, fuel)
			if (pl >= 0) {
				return xaFevValTyStk(rem, alWrap((fuel - alWrap((pl + 1)))))
			} else {
				return -1
			}
		} else if (pairp(ty) && alEq(alHead(ty), alSym("list-of"))) {
			if (v == nil) {
				return xaFevValTyStk(rem, alWrap((fuel - 1)))
			} else if pairp(v) {
				return xaFevValTyStk(
					alCons(alCons(alHead(v), alTail(ty)), alCons(alCons(alTail(v), ty), rem)),
					alWrap((fuel - 1)),
				)
			} else {
				return -1
			}
		} else {
			return -1
		}
	}
}

// Check whether runtime value `v` satisfies scalar/list/`(list T)` guard `ty`, charging fuel; returns remaining fuel or -1.
// local
func xaFevValTyFuel(v any, ty any, fuel any) any {
	if ((ty == nil) || alEqual(ty, "any")) {
		return fuel
	} else if pairp(ty) {
		return xaFevValTyStk([]any{alCons(v, ty)}, fuel)
	} else if alEqual(ty, "bool") {
		if ((v == nil) || alEq(v, true)) {
			return fuel
		} else {
			return -1
		}
	} else if alEqual(ty, "i64") {
		if (numberp(v) && (!f64p(v)) && alTruthy(xaFixnumFits(v))) {
			return fuel
		} else {
			return -1
		}
	} else if alEqual(ty, "str") {
		if stringp(v) {
			return fuel
		} else {
			return -1
		}
	} else if alEqual(ty, "sym") {
		if symbolp(v) {
			return fuel
		} else {
			return -1
		}
	} else if alEqual(ty, "list") {
		pl := xaFevPlenLim(v, 0, fuel)
		if (pl >= 0) {
			return alWrap((fuel - alWrap((pl + 1))))
		} else {
			return -1
		}
	} else {
		return -1
	}
}

// Fast pointer-`eq` lookup of interned symbol `sy` in alist `env`, returning the `(sy . val)` cell or `nil`.
// local
func xaFevEnvFind(sy any, env any) any {
	if (env == nil) {
		return nil
	} else if alEq(alHead(alHead(env)), sy) {
		return alHead(env)
	} else {
		return xaFevEnvFind(sy, alTail(env))
	}
}

// Bind helper arguments `vals` to `pnames` checking scalar/list guards and charging fuel; returns `(cons env rem-fuel)` or `nil`.
// local
func xaFevBindHargs(pnames any, ptys any, vals any, env any, fuel any) any {
	if ((pnames == nil) && (vals == nil)) {
		return alCons(env, fuel)
	} else if ((pnames == nil) || (vals == nil)) {
		return nil
	} else {
		f1 := xaFevValTyFuel(alHead(vals), alHead(ptys), fuel)
		if (f1 <= 0) {
			return nil
		} else {
			return xaFevBindHargs(
				alTail(pnames),
				alTail(ptys),
				alTail(vals),
				alCons(alCons(alHead(pnames), alHead(vals)), env),
				f1,
			)
		}
	}
}

// Bind macro call arguments `args` against `(fixed-names rest-name)` plus `__xam_mid`, returning alist env or `'bad` on arity error.
// local
func xaFevBindMargs(fixed any, restName any, args any, env any) any {
	if (fixed == nil) {
		if (!(restName == nil)) {
			return alCons(alCons(restName, args), env)
		} else if (args == nil) {
			return env
		} else {
			return alSym("bad")
		}
	} else if (pairp(args) == nil) {
		return alSym("bad")
	} else {
		return xaFevBindMargs(
			alTail(fixed),
			restName,
			alTail(args),
			alCons(alCons(alHead(fixed), alHead(args)), env),
		)
	}
}

// Fuel-charged `case` key match: returns `(list t matched-bool rem-fuel)` or `nil` on fuel exhaustion (NEVER silently returns miss!).
// local
func xaFevCaseMatch(k any, v any, fuel any) any {
	if (fuel <= 0) {
		return nil
	} else if (k == nil) {
		return []any{true, nil, alWrap((fuel - 1))}
	} else if (symbolp(k) && (alEq(k, true) || alEqual(stringDowncase(alStr(k)), "else"))) {
		return []any{true, true, alWrap((fuel - 1))}
	} else if pairp(k) {
		m := xaFevSafeMember(v, k, fuel)
		if (m == nil) {
			return nil
		} else {
			return []any{true, (!(nth(1, m) == nil)), nth(2, m)}
		}
	} else {
		return xaFevSafeEqual([]any{alCons(k, v)}, fuel)
	}
}

// Dispatch a `case` scrutinee value `v` against `clauses` in the CESK evaluator, bailing to sandbox on fuel exhaustion.
// local
func xaFevCaseStep(v any, cls any, env any, fnMap any, fuel any, mem any, depth any, kstk any) any {
	if (cls == nil) {
		return xaFevCo(nil, fnMap, fuel, mem, depth, kstk)
	} else {
		cl := alHead(cls)
		mr := xaFevCaseMatch(alHead(cl), v, fuel)
		if (mr == nil) {
			return nil
		} else if alTruthy(nth(1, mr)) {
			return xaFevEvalSeq(alTail(cl), env, fnMap, nth(2, mr), mem, depth, kstk)
		} else {
			return xaFevCaseStep(v, alTail(cls), env, fnMap, nth(2, mr), mem, depth, kstk)
		}
	}
}

// Evaluate a non-empty sequence of body expressions in tail position (only the last expression is in tail position).
// local
func xaFevEvalSeq(xs any, env any, fnMap any, fuel any, mem any, depth any, kstk any) any {
	if (xs == nil) {
		return xaFevCo(nil, fnMap, fuel, mem, depth, kstk)
	} else if (alTail(xs) == nil) {
		return xaFevEval(alHead(xs), env, fnMap, fuel, mem, depth, kstk)
	} else {
		return xaFevEval(alHead(xs), env, fnMap, fuel, mem, depth, alCons([]any{4, alTail(xs), env}, kstk))
	}
}

// Tail-recursive fuel- and memory-bounded CESK expression evaluator for pure Stage-0 macro bodies and helpers.
// local
func xaFevEval(e any, env any, fnMap any, fuel any, mem any, depth any, kstk any) any {
	if ((fuel <= 0) || (mem <= 0)) {
		return nil
	} else {
		f1 := alWrap((fuel - 1))
		if ((e == nil) || alEq(e, true) || numberp(e) || f64p(e) || stringp(e)) {
			return xaFevCo(e, fnMap, f1, mem, depth, kstk)
		} else if symbolp(e) {
			hit := xaFevEnvFind(e, env)
			if (!(hit == nil)) {
				return xaFevCo(alTail(hit), fnMap, f1, mem, depth, kstk)
			} else {
				return nil
			}
		} else if (!pairp(e)) {
			return nil
		} else {
			hd := alHead(e)
			args := alTail(e)
			if alEq(hd, alSym("quote")) {
				return xaFevCo(alHead(args), fnMap, f1, mem, depth, kstk)
			} else if alEq(hd, alSym("lambda")) {
				m1 := alWrap((mem - 64))
				if (m1 <= 0) {
					return nil
				} else {
					return xaFevCo([]any{alSym("__fev_clo"), alHead(args), nth(1, args), env}, fnMap, f1, m1, depth, kstk)
				}
			} else if alEq(hd, alSym("if")) {
				return xaFevEval(
					alHead(args),
					env,
					fnMap,
					f1,
					mem,
					depth,
					alCons([]any{
						0,
						nth(1, args),
						func() any { if pairp(alTail(alTail(args))) { return nth(2, args) }; return nil }(),
						env,
					}, kstk),
				)
			} else if alEq(hd, alSym("cond")) {
				if (args == nil) {
					return xaFevCo(nil, fnMap, f1, mem, depth, kstk)
				} else {
					ct := alHead(alHead(args))
					cb := alTail(alHead(args))
					if (alEq(ct, alSym("else")) && (xaFevEnvFind(alSym("else"), env) == nil)) {
						return xaFevEvalSeq(cb, env, fnMap, f1, mem, depth, kstk)
					} else {
						return xaFevEval(ct, env, fnMap, f1, mem, depth, alCons([]any{1, cb, alTail(args), env}, kstk))
					}
				}
			} else if alEq(hd, alSym("and")) {
				if (args == nil) {
					return xaFevCo(true, fnMap, f1, mem, depth, kstk)
				} else if (alTail(args) == nil) {
					return xaFevEval(alHead(args), env, fnMap, f1, mem, depth, kstk)
				} else {
					return xaFevEval(alHead(args), env, fnMap, f1, mem, depth, alCons([]any{2, alTail(args), env}, kstk))
				}
			} else if alEq(hd, alSym("or")) {
				if (args == nil) {
					return xaFevCo(nil, fnMap, f1, mem, depth, kstk)
				} else if (alTail(args) == nil) {
					return xaFevEval(alHead(args), env, fnMap, f1, mem, depth, kstk)
				} else {
					return xaFevEval(alHead(args), env, fnMap, f1, mem, depth, alCons([]any{3, alTail(args), env}, kstk))
				}
			} else if alEq(hd, alSym("progn")) {
				return xaFevEvalSeq(args, env, fnMap, f1, mem, depth, kstk)
			} else if (alEq(hd, alSym("let")) || alEq(hd, alSym("let*"))) {
				bs := alHead(args)
				body := alTail(args)
				if (bs == nil) {
					return xaFevEvalSeq(body, env, fnMap, f1, mem, depth, kstk)
				} else {
					return xaFevEval(
						nth(1, alHead(bs)),
						env,
						fnMap,
						f1,
						alWrap((mem - 64)),
						depth,
						alCons([]any{5, alHead(alHead(bs)), nil, alTail(bs), body, env, env, alEq(hd, alSym("let*"))}, kstk),
					)
				}
			} else if alEq(hd, alSym("case")) {
				return xaFevEval(alHead(args), env, fnMap, f1, mem, depth, alCons([]any{6, alTail(args), env}, kstk))
			} else if (args == nil) {
				return xaFevApplyCall(hd, nil, env, fnMap, f1, mem, depth, kstk)
			} else {
				return xaFevEval(
					alHead(args),
					env,
					fnMap,
					f1,
					mem,
					depth,
					alCons([]any{7, hd, nil, alTail(args), env}, kstk),
				)
			}
		}
	}
}

// Bind parallel `let` results `(name . val)` onto alist `env`.
// local
func xaFevBindPairs(ps any, env any) any {
	if (ps == nil) {
		return env
	} else {
		return xaFevBindPairs(alTail(ps), alCons(alHead(ps), env))
	}
}

// Bind unannotated lambda parameter list `pnames` to `vals` on captured alist `env`, returning `'bad` on arity mismatch.
// local
func xaFevBindCargs(pnames any, vals any, env any) any {
	if ((pnames == nil) && (vals == nil)) {
		return env
	} else if ((pnames == nil) || (vals == nil)) {
		return alSym("bad")
	} else {
		return xaFevBindCargs(alTail(pnames), alTail(vals), alCons(alCons(alHead(pnames), alHead(vals)), env))
	}
}

// Apply evaluated call `(hd . vals)` to a lexical closure, helper in `fn-map`, or pure builtin with tail-call frame reuse.
// local
func xaFevApplyCall(hd any, vals any, env any, fnMap any, fuel any, mem any, depth any, kstk any) any {
	ehit := xaFevEnvFind(hd, env)
	if (!(ehit == nil)) {
		clo := alTail(ehit)
		if (!alTruthy(xaFevCloP(clo))) {
			return nil
		} else {
			nenv := xaFevBindCargs(alVecRef(clo, 1), vals, alVecRef(clo, 3))
			if alEq(nenv, alSym("bad")) {
				return nil
			} else if ((kstk == nil) || (alHead(alHead(kstk)) == 8)) {
				return xaFevEval(alVecRef(clo, 2), nenv, fnMap, fuel, mem, depth, kstk)
			} else if ((depth >= 256) || (mem <= 64)) {
				return nil
			} else {
				return xaFevEval(
					alVecRef(clo, 2),
					nenv,
					fnMap,
					fuel,
					alWrap((mem - 64)),
					alWrap((depth + 1)),
					alCons([]any{8, nil, depth}, kstk),
				)
			}
		}
	} else if alHas(fnMap, hd) {
		hf := alGet(fnMap, hd)
		br := xaFevBindHargs(nth(0, hf), nth(1, hf), vals, nil, fuel)
		if (br == nil) {
			return nil
		} else {
			nenv := alHead(br)
			f1 := alTail(br)
			rty := nth(2, hf)
			tailOk := ((rty == nil) ||
				(pairp(kstk) && (alHead(alHead(kstk)) == 8) && alEqual(nth(1, alHead(kstk)), rty)))
			if (alTruthy(tailOk) && ((kstk == nil) || (alHead(alHead(kstk)) == 8))) {
				return xaFevEval(nth(3, hf), nenv, fnMap, f1, mem, depth, kstk)
			} else if ((depth >= 256) || (mem <= 64)) {
				return nil
			} else {
				return xaFevEval(
					nth(3, hf),
					nenv,
					fnMap,
					f1,
					alWrap((mem - 64)),
					alWrap((depth + 1)),
					alCons([]any{8, rty, depth}, kstk),
				)
			}
		}
	} else {
		r := xaFevApplyBiSym(hd, vals, fuel, mem)
		if (r == nil) {
			return nil
		} else {
			return xaFevCo(nth(1, r), fnMap, nth(2, r), nth(3, r), depth, kstk)
		}
	}
}

// Continuation dispatcher for `xa-fev-eval`; returns `(list t val rem-fuel rem-mem)` on success or `nil` on fallback.
// local
func xaFevCo(val any, fnMap any, fuel any, mem any, depth any, kstk any) any {
	if (kstk == nil) {
		return []any{true, val, fuel, mem}
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		k := alHead(fr)
		if (k == 0) {
			return xaFevEval(
				func() any { if (val == nil) { return nth(2, fr) }; return nth(1, fr) }(),
				nth(3, fr),
				fnMap,
				fuel,
				mem,
				depth,
				rem,
			)
		} else if (k == 1) {
			if (!(val == nil)) {
				cb := nth(1, fr)
				if (cb == nil) {
					return xaFevCo(val, fnMap, fuel, mem, depth, rem)
				} else {
					return xaFevEvalSeq(cb, nth(3, fr), fnMap, fuel, mem, depth, rem)
				}
			} else {
				rc := nth(2, fr)
				if (rc == nil) {
					return xaFevCo(nil, fnMap, fuel, mem, depth, rem)
				} else {
					ct := alHead(alHead(rc))
					cb := alTail(alHead(rc))
					if (alEq(ct, alSym("else")) && (xaFevEnvFind(alSym("else"), nth(3, fr)) == nil)) {
						return xaFevEvalSeq(cb, nth(3, fr), fnMap, fuel, mem, depth, rem)
					} else {
						return xaFevEval(
							ct,
							nth(3, fr),
							fnMap,
							fuel,
							mem,
							depth,
							alCons([]any{1, cb, alTail(rc), nth(3, fr)}, rem),
						)
					}
				}
			}
		} else if (k == 2) {
			if (val == nil) {
				return xaFevCo(nil, fnMap, fuel, mem, depth, rem)
			} else {
				rs := nth(1, fr)
				if (alTail(rs) == nil) {
					return xaFevEval(alHead(rs), nth(2, fr), fnMap, fuel, mem, depth, rem)
				} else {
					return xaFevEval(
						alHead(rs),
						nth(2, fr),
						fnMap,
						fuel,
						mem,
						depth,
						alCons([]any{2, alTail(rs), nth(2, fr)}, rem),
					)
				}
			}
		} else if (k == 3) {
			if (!(val == nil)) {
				return xaFevCo(val, fnMap, fuel, mem, depth, rem)
			} else {
				rs := nth(1, fr)
				if (alTail(rs) == nil) {
					return xaFevEval(alHead(rs), nth(2, fr), fnMap, fuel, mem, depth, rem)
				} else {
					return xaFevEval(
						alHead(rs),
						nth(2, fr),
						fnMap,
						fuel,
						mem,
						depth,
						alCons([]any{3, alTail(rs), nth(2, fr)}, rem),
					)
				}
			}
		} else if (k == 4) {
			return xaFevEvalSeq(nth(1, fr), nth(2, fr), fnMap, fuel, mem, depth, rem)
		} else if (k == 5) {
			isSt := nth(7, fr)
			td := nth(3, fr)
			nenv := func() any { if alTruthy(isSt) { return alCons(alCons(nth(1, fr), val), nth(6, fr)) }; return nth(6, fr) }()
			nd := func() any { if alTruthy(isSt) { return nil }; return alCons(alCons(nth(1, fr), val), nth(2, fr)) }()
			if (td == nil) {
				return xaFevEvalSeq(
					nth(4, fr),
					func() any { if alTruthy(isSt) { return nenv }; return xaFevBindPairs(reverse(nd), nth(5, fr)) }(),
					fnMap,
					fuel,
					mem,
					depth,
					rem,
				)
			} else {
				b := alHead(td)
				return xaFevEval(
					nth(1, b),
					func() any { if alTruthy(isSt) { return nenv }; return nth(5, fr) }(),
					fnMap,
					fuel,
					mem,
					depth,
					alCons([]any{5, alHead(b), nd, alTail(td), nth(4, fr), nth(5, fr), nenv, isSt}, rem),
				)
			}
		} else if (k == 6) {
			return xaFevCaseStep(val, nth(1, fr), nth(2, fr), fnMap, fuel, mem, depth, rem)
		} else if (k == 7) {
			nd := alCons(val, nth(2, fr))
			td := nth(3, fr)
			if (td == nil) {
				return xaFevApplyCall(nth(1, fr), reverse(nd), nth(4, fr), fnMap, fuel, mem, depth, rem)
			} else {
				return xaFevEval(
					alHead(td),
					nth(4, fr),
					fnMap,
					fuel,
					mem,
					depth,
					alCons([]any{7, nth(1, fr), nd, alTail(td), nth(4, fr)}, rem),
				)
			}
		} else {
			f1 := xaFevValTyFuel(val, nth(1, fr), fuel)
			if (f1 <= 0) {
				return nil
			} else {
				return xaFevCo(val, fnMap, f1, mem, nth(2, fr), rem)
			}
		}
	}
}

// Invoke macro `mname` directly on raw unevaluated `args` at gensym id `mid` under step budget `fuel` and allocation
// byte cap `mem`; returns `(list t expanded-form rem-fuel rem-mem)` on success or `nil` to fall back to sandbox JIT.
func xaFevCallMacro(mname any, args any, mid any, fenv any, fuel any, mem any) any {
	fnMap := alHead(fenv)
	macMap := alTail(fenv)
	mspec := alGet(macMap, mname)
	if (mspec == nil) {
		return nil
	} else {
		menv := xaFevBindMargs(nth(0, mspec), nth(1, mspec), args, []any{alCons(alSym("__xam_mid"), mid)})
		if alEq(menv, alSym("bad")) {
			return nil
		} else {
			r := xaFevEval(nth(3, mspec), menv, fnMap, fuel, mem, 0, nil)
			if ((r == nil) || alTruthy(xaFevHasCloP([]any{nth(1, r)}))) {
				return nil
			} else {
				return r
			}
		}
	}
}

