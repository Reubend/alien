// [Alien pure view (go) | 214 fns, 0 structs | 0 effectful]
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
func alVecGetOr(v any, i any, d any) any {
	xs, ok := v.([]any)
	if !ok {
		panic("vec-get-or: expected vec")
	}
	var idx int64
	switch iv := i.(type) {
	case int64:
		idx = iv
	case int:
		idx = int64(iv)
	default:
		panic("vec-get-or: expected integer index")
	}
	if idx < 0 {
		idx += int64(len(xs))
	}
	if idx < 0 || idx >= int64(len(xs)) {
		return d
	}
	return xs[idx]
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
func alApply(fn any, args any) any { _ = args; return fn }
func alCatchReturn(fn func() any) (res any) {
	defer func() {
		if r := recover(); r != nil {
			res = r
		}
	}()
	return fn()
}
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

// ---- flow analysis: which quasiquote nodes / quoted symbols of a module's macros (and of the helper functions
// whose result reaches a macro result) can become part of an expansion ----
// fl is t when the value of the expression may reach the macro result (the default for anything the analysis does
// not positively know to be consumed as data). The only constructs that stop the flow are listed in
// xae-mfl-consume-p (comparisons, predicates, arithmetic, string builders), conditions of if/cond, case keys and
// the key/probe arguments of lookups (assoc/member/map-get/get). acc collects the nodes (pairs) that are
// templates and, as strings, the names of variables and functions that were seen in a flowing position (fv, the
// set of those names from the previous pass, makes let-bound variables and helper results flow: fixpoint).
// Identifies data-consuming primitives (comparisons, predicates, math, string builders) that halt template flow.
func xaeMflConsumeP(hn any) any {
	return (alEqual(hn, "equal") ||
		alEqual(hn, "eq") ||
		alEqual(hn, "null") ||
		alEqual(hn, "not") ||
		alEqual(hn, "pairp") ||
		alEqual(hn, "symbolp") ||
		alEqual(hn, "numberp") ||
		alEqual(hn, "stringp") ||
		alEqual(hn, "atom") ||
		alEqual(hn, "length") ||
		alEqual(hn, "len") ||
		alEqual(hn, "has") ||
		alEqual(hn, "map-has") ||
		alEqual(hn, "str") ||
		alEqual(hn, "cat") ||
		alEqual(hn, "format-sexp") ||
		alEqual(hn, "error") ||
		alEqual(hn, "=") ||
		alEqual(hn, "<") ||
		alEqual(hn, ">") ||
		alEqual(hn, "<=") ||
		alEqual(hn, ">=") ||
		alEqual(hn, "+") ||
		alEqual(hn, "-") ||
		alEqual(hn, "*") ||
		alEqual(hn, "/") ||
		alEqual(hn, "mod") ||
		alEqual(hn, "fx=") ||
		alEqual(hn, "fx<") ||
		alEqual(hn, "fx>") ||
		alEqual(hn, "fx<=") ||
		alEqual(hn, "fx>=") ||
		alEqual(hn, "fx+") ||
		alEqual(hn, "fx-"))
}

// results are (parts of) their arguments: the arguments flow when the call's value does
func xaeMflDeriveP(hn any) any {
	return (alEqual(hn, "car") ||
		alEqual(hn, "cdr") ||
		alEqual(hn, "cadr") ||
		alEqual(hn, "cddr") ||
		alEqual(hn, "caar") ||
		alEqual(hn, "nth") ||
		alEqual(hn, "first") ||
		alEqual(hn, "second") ||
		alEqual(hn, "third") ||
		alEqual(hn, "rest") ||
		alEqual(hn, "last"))
}

// Recognizes lookup primitives (assoc, member, map-get, get) whose quoted probe keys are data, not templates.
func xaeMflLookupP(hn any) any {
	return (alEqual(hn, "assoc") || alEqual(hn, "member") || alEqual(hn, "map-get") || alEqual(hn, "get"))
}

// Pointer-identity membership test used to recognize flow-tagged AST template nodes without structural equality.
func xaeMflMemq[A any](x A, xs []A) bool {
	if (xs == nil) {
		return nil
	} else if alEq(x, alHead(xs)) {
		return true
	} else {
		return xaeMflMemq(x, alTail(xs))
	}
}

// Checks whether a symbol's lowercase name is in the set of flowing variable/helper names.
func xaeMflNameInP(v any, fv any) any {
	return (symbolp(v) && (!(v == nil)) && (!(alGet(fv, stringDowncase(alStr(v))) == nil)))
}

// Checks whether any variable in a bind/mv-let target list (bare or typed pair) is in the flowing-names set.
func xaeMflNamesInP(vs any, fv any) any {
	if (pairp(vs) == nil) {
		return nil
	} else if alTruthy(xaeMflNameInP(
		func() any { if pairp(alHead(vs)) { return alHead(alHead(vs)) }; return alHead(vs) }(),
		fv,
	)) {
		return true
	} else {
		return xaeMflNamesInP(alTail(vs), fv)
	}
}

// Recognizes (quote ...) AST nodes during macro template flow analysis.
func xaeMflQuoteFormP(x any) any {
	return (pairp(x) &&
		symbolp(alHead(x)) &&
		alEqual(stringDowncase(alStr(alHead(x))), "quote") &&
		pairp(alTail(x)))
}

// Recognizes quoted def/defun/def-/defun-local/defmacro keywords so emitted definition names stay use-site local.
func xaeMflDefinerQuoteP(x any) any {
	return alAnd(
		xaeMflQuoteFormP(x),
		func() any {
			return alAnd(
				symbolp(nth(1, x)),
				func() any {
					return func() any {
						s := stringDowncase(alStr(nth(1, x)))
						return (alEqual(s, "def") ||
							alEqual(s, "defun") ||
							alEqual(s, "def-") ||
							alEqual(s, "defun-local") ||
							alEqual(s, "defmacro"))
					}()
				},
			)
		},
	)
}

// Mutual-recursion helper dispatching sub-expression flow analysis to xae-mfl-expr.
func xaeMflSub(e any, fl any, fv any, acc any) any {
	return xaeMflExpr(e, fl, fv, acc)
}

// Runs flow analysis across every expression in a list with a uniform flowing flag.
func xaeMflList(xs any, fl any, fv any, acc any) any {
	if pairp(xs) {
		return xaeMflList(alTail(xs), fl, fv, xaeMflSub(alHead(xs), fl, fv, acc))
	} else {
		return acc
	}
}

// lookup arguments: quoted probes are only compared, the other arguments (the table) flow with the call
// a table that is itself computed (a call) and probed with a quoted key is data: its quoted keys must keep matching the
// plain probe, so it is not a template and the helpers building it keep their run-time values
// Recognizes non-quote call expressions when detecting computed lookup tables probed by quoted keys.
func xaeMflCallFormP(x any) any {
	return (pairp(x) && symbolp(alHead(x)) && (!alTruthy(xaeMflQuoteFormP(x))))
}

// Checks whether any argument to a lookup call is a quoted probe literal.
func xaeMflAnyQuoteP(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xaeMflQuoteFormP(alHead(xs))) {
		return true
	} else {
		return xaeMflAnyQuoteP(alTail(xs))
	}
}

// Analyzes lookup arguments so quoted probes and computed tables probed by quoted keys do not flow as templates.
func xaeMflLookupArgsIn(xs any, fl any, qp any, fv any, acc any) any {
	if pairp(xs) {
		return xaeMflLookupArgsIn(
			alTail(xs),
			fl,
			qp,
			fv,
			xaeMflSub(
				alHead(xs),
				alAnd(
					fl,
					func() any {
						return ((!alTruthy(xaeMflQuoteFormP(alHead(xs)))) &&
							(!(alTruthy(qp) && alTruthy(xaeMflCallFormP(alHead(xs))))))
					},
				),
				fv,
				acc,
			),
		)
	} else {
		return acc
	}
}

// Entry wrapper analyzing assoc/member/map-get/get arguments for data-vs-template flow.
func xaeMflLookupArgs(xs any, fl any, fv any, acc any) any {
	return xaeMflLookupArgsIn(xs, fl, xaeMflAnyQuoteP(xs), fv, acc)
}

// (list 'def 'name ...) builds a definition: the quoted name belongs to the use site
func xaeMflListArgs(xs any, fv any, acc any) any {
	if (pairp(xs) && alTruthy(xaeMflDefinerQuoteP(alHead(xs))) && pairp(alTail(xs))) {
		return xaeMflList(
			alTail(alTail(xs)),
			true,
			fv,
			xaeMflSub(nth(1, xs), (!(alTruthy(xaeMflQuoteFormP(nth(1, xs))))), fv, acc),
		)
	} else {
		return xaeMflList(xs, true, fv, acc)
	}
}

// Pushes elements of a quasiquoted vector onto the macro-hygiene flow worklist at the same nesting depth.
func xaeMflPushVec(v any, i any, depth any, stk any) any {
	if (i < 0) {
		return stk
	} else {
		return xaeMflPushVec(v, alWrap((i - 1)), depth, alCons(alCons(alAt(v, i), depth), stk))
	}
}

// Iterative quasiquote walker that propagates flow into depth-0 unquote holes except under quoted holes ',x.
func xaeMflQqLoop(stk any, fl any, fv any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		top := alHead(stk)
		q := alHead(top)
		depth := alTail(top)
		rem := alTail(stk)
		if vecp(q) {
			return xaeMflQqLoop(xaeMflPushVec(q, alWrap((alLen(q) - 1)), depth, rem), fl, fv, acc)
		} else if (pairp(q) == nil) {
			return xaeMflQqLoop(rem, fl, fv, acc)
		} else {
			hd := alHead(q)
			tl := alTail(q)
			if (symbolp(hd) &&
				(alEqual(stringDowncase(alStr(hd)), "unquote") ||
					alEqual(stringDowncase(alStr(hd)), "unquote-splicing")) &&
				pairp(tl) &&
				(alTail(tl) == nil)) {
				if alEqual(depth, 0) {
					return xaeMflQqLoop(rem, fl, fv, xaeMflSub(alHead(tl), fl, fv, acc))
				} else {
					return xaeMflQqLoop(alCons(alCons(alHead(tl), (depth - 1)), rem), fl, fv, acc)
				}
			} else if (symbolp(hd) &&
				alEqual(stringDowncase(alStr(hd)), "quasiquote") &&
				pairp(tl) &&
				(alTail(tl) == nil)) {
				return xaeMflQqLoop(alCons(alCons(alHead(tl), (depth + 1)), rem), fl, fv, acc)
			} else if (symbolp(hd) &&
				alEqual(stringDowncase(alStr(hd)), "quote") &&
				alEqual(depth, 0) &&
				pairp(tl) &&
				(alTail(tl) == nil) &&
				alTruthy(xaeMtpHoleP(alHead(tl)))) {
				return xaeMflQqLoop(rem, fl, fv, xaeMflSub(nth(1, alHead(tl)), nil, fv, acc))
			} else {
				return xaeMflQqLoop(alCons(alCons(hd, depth), alCons(alCons(tl, depth), rem)), fl, fv, acc)
			}
		}
	}
}

// Analyzes cond clauses treating tests as non-flowing conditions and trailing bodies as flowing with the cond.
func xaeMflClauses(cls any, fl any, fv any, acc any) any {
	if (pairp(cls) == nil) {
		return acc
	} else {
		cl := alHead(cls)
		return xaeMflClauses(
			alTail(cls),
			fl,
			fv,
			func() any {
				if (pairp(cl) == nil) {
					return acc
				} else if (pairp(alTail(cl)) == nil) {
					return xaeMflSub(alHead(cl), fl, fv, acc)
				} else {
					return xaeMflList(alTail(cl), fl, fv, xaeMflSub(alHead(cl), nil, fv, acc))
				}
			}(),
		)
	}
}

// Analyzes case/match/recv-match arm bodies while ignoring pattern/key heads.
func xaeMflBodyClauses(cls any, fl any, fv any, acc any) any {
	if (pairp(cls) == nil) {
		return acc
	} else {
		cl := alHead(cls)
		return xaeMflBodyClauses(
			alTail(cls),
			fl,
			fv,
			func() any { if pairp(cl) { return xaeMflList(alTail(cl), fl, fv, acc) }; return acc }(),
		)
	}
}

// Propagates flow to a let binding's initializer only if the bound variable itself is in the flowing-names set.
func xaeMflLetBnds(bnds any, fv any, acc any) any {
	if (pairp(bnds) == nil) {
		return acc
	} else {
		b := alHead(bnds)
		return xaeMflLetBnds(
			alTail(bnds),
			fv,
			func() any {
				if (pairp(b) && pairp(alTail(b))) {
					return xaeMflSub(
						nth(1, b),
						xaeMflNameInP(
							func() any { if pairp(alHead(b)) { return alHead(alHead(b)) }; return alHead(b) }(),
							fv,
						),
						fv,
						acc,
					)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Records flowing call nodes/callee names and routes argument flow according to consume/derive/lookup/list rules.
func xaeMflCall(e any, hd any, hn any, tl any, fl any, fv any, acc any) any {
	acc1 := func() any { if (alTruthy(fl) && (!(hd == nil))) { return alCons(e, alCons(hn, acc)) }; return acc }()
	if alTruthy(xaeMflConsumeP(hn)) {
		return xaeMflList(tl, nil, fv, acc1)
	} else if alTruthy(xaeMflDeriveP(hn)) {
		return xaeMflList(tl, fl, fv, acc1)
	} else if alTruthy(xaeMflLookupP(hn)) {
		return xaeMflLookupArgs(tl, fl, fv, acc1)
	} else if (alEqual(hn, "map-get-or") || alEqual(hn, "get-or")) {
		if (pairp(tl) && pairp(alTail(tl))) {
			acc2 := xaeMflLookupArgs([]any{alHead(tl), alHead(alTail(tl))}, fl, fv, acc1)
			return xaeMflList(alTail(alTail(tl)), fl, fv, acc2)
		} else {
			return xaeMflList(tl, fl, fv, acc1)
		}
	} else if alEqual(hn, "list") {
		return xaeMflListArgs(tl, fv, acc1)
	} else {
		return xaeMflList(tl, true, fv, acc1)
	}
}

// Core flow-analysis visitor collecting quasiquote/quoted-symbol template nodes and flowing variable/helper names.
func xaeMflExpr(e any, fl any, fv any, acc any) any {
	if symbolp(e) {
		if (alTruthy(fl) && (!(e == nil))) {
			return alCons(stringDowncase(alStr(e)), acc)
		} else {
			return acc
		}
	} else if (pairp(e) == nil) {
		return acc
	} else {
		hd := alHead(e)
		tl := alTail(e)
		if (symbolp(hd) == nil) {
			return xaeMflList(e, true, fv, acc)
		} else {
			hn := stringDowncase(alStr(hd))
			if alEqual(hn, "__xa_vec_lit") {
				return acc
			} else if alEqual(hn, "quote") {
				if (alTruthy(fl) && pairp(tl) && symbolp(alHead(tl)) && (!(alHead(tl) == nil))) {
					return alCons(e, acc)
				} else {
					return acc
				}
			} else if alEqual(hn, "quasiquote") {
				if (pairp(tl) && (alTail(tl) == nil)) {
					return xaeMflQqLoop(
						[]any{alCons(alHead(tl), 0)},
						fl,
						fv,
						func() any { if alTruthy(fl) { return alCons(e, acc) }; return acc }(),
					)
				} else {
					return acc
				}
			} else if alEqual(hn, "if") {
				if pairp(tl) {
					return xaeMflList(alTail(tl), fl, fv, xaeMflSub(alHead(tl), nil, fv, acc))
				} else {
					return acc
				}
			} else if alEqual(hn, "cond") {
				return xaeMflClauses(tl, fl, fv, acc)
			} else if (alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) {
				if pairp(tl) {
					return xaeMflList(alTail(tl), fl, fv, xaeMflLetBnds(alHead(tl), fv, acc))
				} else {
					return acc
				}
			} else if (alEqual(hn, "bind") || alEqual(hn, "mv-let")) {
				if (pairp(tl) && pairp(alTail(tl))) {
					return xaeMflList(
						alTail(alTail(tl)),
						fl,
						fv,
						xaeMflSub(nth(1, tl), xaeMflNamesInP(alHead(tl), fv), fv, acc),
					)
				} else {
					return acc
				}
			} else if alEqual(hn, "lambda") {
				if pairp(tl) {
					after := alTail(tl)
					body := func() any {
						if (pairp(after) &&
							symbolp(alHead(after)) &&
							alEqual(stringDowncase(alStr(alHead(after))), "->") &&
							pairp(alTail(after))) {
							return alTail(alTail(after))
						} else {
							return after
						}
					}()
					return xaeMflList(body, fl, fv, acc)
				} else {
					return acc
				}
			} else if alEqual(hn, "case") {
				if pairp(tl) {
					return xaeMflBodyClauses(alTail(tl), fl, fv, xaeMflSub(alHead(tl), nil, fv, acc))
				} else {
					return acc
				}
			} else if alEqual(hn, "match") {
				if pairp(tl) {
					return xaeMflBodyClauses(alTail(tl), fl, fv, xaeMflSub(alHead(tl), true, fv, acc))
				} else {
					return acc
				}
			} else if alEqual(hn, "recv-match") {
				return xaeMflBodyClauses(tl, fl, fv, acc)
			} else if (alEqual(hn, "and") ||
				alEqual(hn, "or") ||
				alEqual(hn, "progn") ||
				alEqual(hn, "values") ||
				alEqual(hn, "catch-return") ||
				alEqual(hn, "return-val") ||
				alEqual(hn, "with-arena") ||
				alEqual(hn, "future") ||
				alEqual(hn, "->>")) {
				return xaeMflList(tl, fl, fv, acc)
			} else {
				return xaeMflCall(e, hd, hn, tl, fl, fv, acc)
			}
		}
	}
}

// Analyzes a function/macro body so only the final tail expression flows into its return value.
func xaeMflBodyLoop(xs any, fv any, acc any) any {
	if (pairp(xs) == nil) {
		return acc
	} else if (pairp(alTail(xs)) == nil) {
		return xaeMflSub(alHead(xs), true, fv, acc)
	} else {
		return xaeMflBodyLoop(alTail(xs), fv, xaeMflSub(alHead(xs), nil, fv, acc))
	}
}

// body forms of a (def name params [-> ret] [!caps] body...) form
func xaeMflDefBody(f any) any {
	after := alTail(alTail(alTail(f)))
	hasret := (pairp(after) && symbolp(alHead(after)) && alEqual(stringDowncase(alStr(alHead(after))), "->"))
	after1 := func() any { if alTruthy(hasret) { return alTail(alTail(after)) }; return after }()
	hascap := alAnd(
		pairp(after1),
		func() any {
			return alAnd(
				pairp(alTail(after1)),
				func() any {
					return alOr(
						xaeSymBangP(alHead(after1)),
						func() any {
							return alAnd(pairp(alHead(after1)), func() any { return xaeSymBangP(alHead(alHead(after1))) })
						},
					)
				},
			)
		},
	)
	if alTruthy(hascap) {
		return alTail(after1)
	} else {
		return after1
	}
}

// the analysable functions of a module: (macro-p name body-forms); macros always return their body's value,
// helper functions only when some flowing position names them (name in fv)
func xaeMflSpecs(forms any, acc any) any {
	if (pairp(forms) == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		return xaeMflSpecs(
			alTail(forms),
			func() any {
				if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
					hn := stringDowncase(alStr(alHead(f)))
					if (alEqual(hn, "defmacro") && symbolp(nth(1, f))) {
						return alCons([]any{true, "", alTail(alTail(alTail(f)))}, acc)
					} else if ((alEqual(hn, "def") ||
							alEqual(hn, "defun") ||
							alEqual(hn, "def-") ||
							alEqual(hn, "defun-local")) &&
						(!(xaeDefHdrName(nth(1, f)) == nil))) {
						return alCons([]any{nil, stringDowncase(alStr(xaeDefHdrName(nth(1, f)))), xaeMflDefBody(f)}, acc)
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

// Checks whether a module defines at least one defmacro so hygiene flow analysis can be skipped otherwise.
func xaeMflHasMacroP(specs any) any {
	if (specs == nil) {
		return nil
	} else if alTruthy(alHead(alHead(specs))) {
		return true
	} else {
		return xaeMflHasMacroP(alTail(specs))
	}
}

// Runs one flow-analysis pass over all module macros and any helper functions currently marked flowing.
func xaeMflPass(specs any, fv any, acc any) any {
	if (specs == nil) {
		return acc
	} else {
		sp := alHead(specs)
		return xaeMflPass(
			alTail(specs),
			fv,
			func() any { if (alTruthy(nth(0, sp)) || (!(alGet(fv, nth(1, sp)) == nil))) { return xaeMflBodyLoop(nth(2, sp), fv, acc) }; return acc }(),
		)
	}
}

// Adds newly discovered flowing variable and helper names into the fixpoint set fv.
func xaeMflGrow(acc any, fv any) any {
	if (acc == nil) {
		return fv
	} else if (stringp(alHead(acc)) && (alGet(fv, alHead(acc)) == nil)) {
		return xaeMflGrow(alTail(acc), alPut(fv, alHead(acc), true))
	} else {
		return xaeMflGrow(alTail(acc), fv)
	}
}

// Filters collected flow-analysis entries down to the pair AST nodes representing hygienic templates.
func xaeMflNodes(acc any, out any) any {
	if (acc == nil) {
		return out
	} else if pairp(alHead(acc)) {
		return xaeMflNodes(alTail(acc), alCons(alHead(acc), out))
	} else {
		return xaeMflNodes(alTail(acc), out)
	}
}

// Iterates flow-analysis passes until the flowing-names set reaches a fixpoint, returning (fv . template-nodes).
func xaeMflFix(specs any, fv any) any {
	acc := xaeMflPass(specs, fv, nil)
	nf := xaeMflGrow(acc, fv)
	if alEq(nf, fv) {
		return alCons(fv, xaeMflNodes(acc, nil))
	} else {
		return xaeMflFix(specs, nf)
	}
}

// (flowing-names . template-nodes) of a module body (list of forms)
func xaeMflModule(forms any) any {
	specs := xaeMflSpecs(forms, nil)
	if alTruthy(xaeMflHasMacroP(specs)) {
		return xaeMflFix(specs, map[any]any{})
	} else {
		return alCons(map[any]any{}, nil)
	}
}

// ---- scope-aware template walker ----
// Recognizes unary (unquote ...) and (unquote-splicing ...) holes inside a quasiquote template.
func xaeMtpHoleP(x any) any {
	return alAnd(
		pairp(x),
		func() any {
			return alAnd(
				symbolp(alHead(x)),
				func() any {
					return alAnd(
						pairp(alTail(x)),
						func() any {
							return alAnd(
								(alTail(alTail(x)) == nil),
								func() any {
									return func() any {
										hn := stringDowncase(alStr(alHead(x)))
										return (alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing"))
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

// Rewrites the expression inside an unquote/unquote-splicing hole using the macro's own lexical scope.
func xaeMtpHole(x any, mlex any, env any) any {
	return []any{alHead(x), xaeModRwExpr(nth(1, x), mlex, env)}
}

// template data / unsupported shapes: nothing is renamed, only unquote holes are processed
func xaeMtpOpaque(f any, mlex any, env any) any {
	return xaeModRwQq(f, 0, mlex, env)
}

// Qualifies a free template symbol in the defining module, leaving unknown-prefix slash symbols untouched.
func xaeMtpSym(s any, sc any, env any) any {
	nm := stringDowncase(alStr(s))
	sl := xaeModLastSlash(nm, 0, -1)
	if ((sl >= 0) && ((sl <= 0) || (alGet(alAt(env, 5), alSub(nm, 0, sl)) == nil))) {
		return s
	} else {
		return xaeModRwSym(s, sc, nil, env)
	}
}

// Records a template-introduced binder (skipping &rest and unquote holes) into the template lexical scope.
func xaeMtpBind(x any, sc any) any {
	s := func() any { if (pairp(x) && (xaeMtpHoleP(x) == nil)) { return alHead(x) }; return x }()
	if (symbolp(s) && (!(s == nil)) && (!(alEqual(stringDowncase(alStr(s)), "&rest")))) {
		return alPut(sc, stringDowncase(alStr(s)), true)
	} else {
		return sc
	}
}

// Reverses accumulated template elements onto a possibly dotted tail without losing improper-list shape.
func xaeMtpRevOnto(acc any, tail any) any {
	if (acc == nil) {
		return tail
	} else {
		return xaeMtpRevOnto(alTail(acc), alCons(alHead(acc), tail))
	}
}

// Mutual-recursion helper dispatching template sub-form rewriting to xae-mtp-expr.
func xaeMtpSub(f any, sc any, mlex any, env any) any {
	return xaeMtpExpr(f, sc, mlex, env)
}

// Rewrites a sequence of template expressions while preserving dotted tails and tail unquote holes.
func xaeMtpListLoop(xs any, sc any, mlex any, env any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) == nil) {
		return xaeMtpRevOnto(acc, xs)
	} else if alTruthy(xaeMtpHoleP(xs)) {
		return xaeMtpRevOnto(acc, xaeMtpHole(xs, mlex, env))
	} else {
		return xaeMtpListLoop(alTail(xs), sc, mlex, env, alCons(xaeMtpSub(alHead(xs), sc, mlex, env), acc))
	}
}

// Rewrites a list of template sub-expressions under the current template and macro lexical scopes.
func xaeMtpList(xs any, sc any, mlex any, env any) any {
	return xaeMtpListLoop(xs, sc, mlex, env, nil)
}

// names a (proper) parameter / variable list binds; nil when the shape is not a plain list of symbols,
// typed pairs (name type [default]) whose name may be an unquote hole, and unquote holes
func xaeMtpParamsOk(ps any) any {
	if (ps == nil) {
		return true
	} else if (pairp(ps) == nil) {
		return nil
	} else if alTruthy(xaeMtpHoleP(ps)) {
		return true
	} else {
		p := alHead(ps)
		if (symbolp(p) ||
			alTruthy(xaeMtpHoleP(p)) ||
			(pairp(p) &&
				(symbolp(alHead(p)) || alTruthy(xaeMtpHoleP(alHead(p)))) &&
				pairp(alTail(p)) &&
				alTruthy(xaeProperListP(p)) &&
				(xaeProperListLenLoop(p, 0) <= 3))) {
			return xaeMtpParamsOk(alTail(ps))
		} else {
			return nil
		}
	}
}

// Maps xae-mtp-rw-type across compound type arguments inside a hygienic macro template.
func xaeMtpRwTypeList(xs any, mlex any, env any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaeMtpRwTypeList(alTail(xs), mlex, env, alCons(xaeMtpRwType(alHead(xs), mlex, env), acc))
	}
}

// Rewrites a type expression inside a macro template, honoring unquote holes, active generic tparams, and fn effect clauses.
func xaeMtpRwType(texpr any, mlex any, env any) any {
	if (texpr == nil) {
		return nil
	} else if alTruthy(xaeMtpHoleP(texpr)) {
		return xaeMtpHole(texpr, mlex, env)
	} else if symbolp(texpr) {
		return xaeModRwType(texpr, xaeModEnvTpset(env), env)
	} else if alTruthy(xaeT12QuoteTypeP(texpr)) {
		return xaeMtpOpaque(texpr, mlex, env)
	} else if (alTruthy(xaeT12RefineShapeP(texpr)) &&
		alTruthy(xaeT12ModRefineBaseP(alHead(texpr), xaeModEnvTpset(env), env))) {
		return alCons(xaeMtpRwType(alHead(texpr), mlex, env), xaeMtpOpaque(alTail(texpr), mlex, env))
	} else if (pairp(texpr) && alTruthy(xaeProperListP(texpr))) {
		hd := alHead(texpr)
		args := alTail(texpr)
		if (symbolp(hd) &&
			(!(hd == nil)) &&
			alTruthy(func() any {
				hs := stringDowncase(alStr(hd))
				return (alEqual(hs, "fn") || alEqual(hs, "function"))
			}()) &&
			pairp(args) &&
			pairp(alTail(args)) &&
			((alTail(alTail(args)) == nil) || (alTail(alTail(alTail(args))) == nil))) {
			ps := alHead(args)
			rps := func() any {
				if alTruthy(xaeMtpHoleP(ps)) {
					return xaeMtpHole(ps, mlex, env)
				} else if (pairp(ps) && alTruthy(xaeProperListP(ps))) {
					return xaeMtpRwTypeList(ps, mlex, env, nil)
				} else {
					return xaeMtpRwType(ps, mlex, env)
				}
			}()
			rret := xaeMtpRwType(alHead(alTail(args)), mlex, env)
			if (alTail(alTail(args)) == nil) {
				return []any{hd, rps, rret}
			} else {
				return []any{hd, rps, rret, xaeMtpOpaque(nth(2, args), mlex, env)}
			}
		} else {
			return xaeMtpRwTypeList(texpr, mlex, env, nil)
		}
	} else {
		return xaeMtpOpaque(texpr, mlex, env)
	}
}

// Checks that every type parameter entry in a template generic def header is a non-nil symbol or unquote hole.
func xaeMtpHdrTpsOk(tps any) any {
	if (tps == nil) {
		return true
	} else if (pairp(tps) == nil) {
		return nil
	} else if ((symbolp(alHead(tps)) && (!(alHead(tps) == nil))) || alTruthy(xaeMtpHoleP(alHead(tps)))) {
		return xaeMtpHdrTpsOk(alTail(tps))
	} else {
		return nil
	}
}

// Checks whether a template def header is a valid plain name, unquote hole, or generic (name tp1 ...) list.
func xaeMtpHdrOk(hdr any) any {
	return alOr(
		(symbolp(hdr) && (!(hdr == nil))),
		func() any {
			return alOr(
				xaeMtpHoleP(hdr),
				func() any {
					return alAnd(
						pairp(hdr),
						func() any {
							return alAnd(
								xaeProperListP(hdr),
								func() any {
									return alAnd(
										pairp(alTail(hdr)),
										func() any {
											return alAnd(
												alOr(
													(symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))),
													func() any {
														return xaeMtpHoleP(alHead(hdr))
													},
												),
												func() any {
													return xaeMtpHdrTpsOk(alTail(hdr))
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

// Collects literal value type-parameter names (skipping ! effect params) from a template generic def header into a tpset map.
func xaeMtpHdrTpset(tps any, acc XaeStrSet) XaeStrSet {
	if (pairp(tps) == nil) {
		return acc
	} else if (symbolp(alHead(tps)) && (!(alHead(tps) == nil)) && (!alTruthy(xaeSymBangP(alHead(tps))))) {
		return xaeMtpHdrTpset(alTail(tps), alPut(acc, stringDowncase(alStr(alHead(tps))), true))
	} else {
		return xaeMtpHdrTpset(alTail(tps), acc)
	}
}

// Rewrites unquote holes inside a generic template def header while leaving literal name and tparams intact.
func xaeMtpRwHdrList(xs any, mlex any, env any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		x := alHead(xs)
		return xaeMtpRwHdrList(
			alTail(xs),
			mlex,
			env,
			alCons(func() any { if alTruthy(xaeMtpHoleP(x)) { return xaeMtpHole(x, mlex, env) }; return x }(), acc),
		)
	}
}

// Rewrites a plain or generic template def header, processing only unquote holes.
func xaeMtpRwHdr(hdr any, mlex any, env any) any {
	if alTruthy(xaeMtpHoleP(hdr)) {
		return xaeMtpHole(hdr, mlex, env)
	} else if pairp(hdr) {
		return xaeMtpRwHdrList(hdr, mlex, env, nil)
	} else {
		return hdr
	}
}

// Rewrites a template def's -> return type or (T pred) refinement hygienically under the def's tpset and scope. A
// refinement spec, behind `(? ...)` / `(values ...)` or heading a two-element `(T pred)`, goes through
// `xae-mtp-rw-rtype` with `result` in scope, as `xae-mod-rw-ret-sig` and the compiler's `xa-mtp-ret` read it: rewritten
// as a plain type, its module helper stayed bare and called a top-level function of the same name at the use site. A
// compound head is tested before an unquoted `pred`, so `-> ((i64 p (pos-p p)) ,pred)` qualifies `m/pos-p` too, and it
// needs a predicate-shaped `pred` (a call form, a hole or `result` that no type parameter or 0-arity type hides, never a
// quoted datum), as `xae-split-ret-refinement-tp` does. Every predicate sees `result` (`rsc`), also from a `lambda`,
// whose scope lacks it: a module's `(def- result ...)` turned a lambda's `(Pos (< result 10))` into the private
// `m/result`. Behind a hole head `(,ty p0)`, a call form `p0` is a predicate only as the compiler's
// `xa-mtp-ret-refined-p` reads one (`xae-mtp-pred-call-p`), whether or not it mentions `result`, else a type argument
// read with `xae-mtp-rw-rtype`: rewritten as code, `(Box i64)` met a parameter `Box`, `(list i64)` a private `i64`, and
// `(Box Result)` or `(i64 result (pos-p result))` crashed. A record is no `(T pred)`. A container return that is no
// `(T pred)`, including one whose element types reach a spec reading `result` (`xae-t12-mod-ctr-spec-p`), goes through
// `xae-mtp-rw-rtype` too: read as a plain type, `-> (vec (i64 p (pos-p p)))` left the module helper bare.
func xaeMtpRwRet(rawret any, sc any, mlex any, env any) any {
	if alTruthy(xaeMtpHoleP(rawret)) {
		return xaeMtpHole(rawret, mlex, env)
	} else {
		typs := xaeModAllTypesMap(env)
		aliases := alAt(env, 5)
		modmap := alAt(env, 6)
		tpset := xaeModEnvTpset(env)
		rsc := alPut(sc, "result", true)
		if (pairp(rawret) && (xaeProperListLenLoop(rawret, 0) == 2)) {
			t0 := alHead(rawret)
			p0 := alHead(alTail(rawret))
			resTp := alHas(tpset, "result")
			resTy := func() any {
				ar := xaeModLookupTypeArity("result", typs, aliases, modmap)
				return ((!(ar == nil)) && (ar == 0))
			}()
			t0NonAtomic := alAnd(
				symbolp(t0),
				func() any {
					return alAnd(
						(!(t0 == nil)),
						func() any {
							return func() any {
								ts := stringDowncase(alStr(t0))
								return alOr(
									alEqual(ts, "values"),
									func() any {
										return alOr(
											alEqual(ts, "fn"),
											func() any {
												return alOr(
													alEqual(ts, "function"),
													func() any {
														return alOr(
															alEqual(ts, "struct"),
															func() any {
																return alOr(
																	alEqual(ts, "?"),
																	func() any {
																		return alOr(alEqual(ts, "tuple"), func() any { return xaeT15RecordHeadP(ts) })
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
			hasRes := alAnd((!alTruthy(resTp)), func() any { return xaeRetMentionsResultP(p0) })
			if (pairp(t0) &&
				(!alTruthy(xaeMtpHoleP(t0))) &&
				((pairp(p0) && (!alTruthy(xaeT12QuoteTypeP(p0)))) ||
					(alEq(p0, alSym("result")) && (!alTruthy(resTp)) && (!alTruthy(resTy))))) {
				return []any{xaeMtpRwRtype(t0, mlex, env, rsc), xaeMtpSub(p0, rsc, mlex, env)}
			} else if alTruthy(xaeMtpHoleP(p0)) {
				return xaeMtpRwType(rawret, mlex, env)
			} else if ((!alTruthy(resTp)) &&
				(!alTruthy(resTy)) &&
				(!alTruthy(t0NonAtomic)) &&
				alEq(p0, alSym("result"))) {
				return []any{xaeMtpRwType(t0, mlex, env), xaeMtpSub(p0, rsc, mlex, env)}
			} else if (!pairp(p0)) {
				return xaeMtpRwType(rawret, mlex, env)
			} else if alTruthy(xaeMtpHoleP(t0)) {
				if alTruthy(xaeMtpPredCallP(p0, typs, aliases, modmap, tpset)) {
					return []any{xaeMtpHole(t0, mlex, env), xaeMtpSub(p0, rsc, mlex, env)}
				} else {
					return xaeMtpRwRtype(rawret, mlex, env, rsc)
				}
			} else if (symbolp(t0) && (!(t0 == nil))) {
				ts := stringDowncase(alStr(t0))
				if (alEqual(ts, "values") || alEqual(ts, "?") || alTruthy(xaeT15RecordHeadP(ts))) {
					return xaeMtpRwRtype(rawret, mlex, env, rsc)
				} else if (alEqual(ts, "fn") || alEqual(ts, "function") || alEqual(ts, "struct") || alEqual(ts, "tuple")) {
					return xaeMtpRwType(rawret, mlex, env)
				} else if (alEqual(ts, "list") ||
					alEqual(ts, "vec") ||
					alEqual(ts, "pvec") ||
					alEqual(ts, "!vec") ||
					alEqual(ts, "map") ||
					alEqual(ts, "!map") ||
					alEqual(ts, "pair") ||
					alEqual(ts, "future")) {
					if ((alTruthy(hasRes) || alTruthy(xaeRetPredHeadP(p0))) &&
						(!(alTruthy(xaeT12ModCtrSpecP(rawret, tpset, env))))) {
						return []any{xaeMtpRwType(t0, mlex, env), xaeMtpSub(p0, rsc, mlex, env)}
					} else {
						return xaeMtpRwRtype(rawret, mlex, env, rsc)
					}
				} else {
					ar := xaeModLookupTypeArity(ts, typs, aliases, modmap)
					if ((!(ar == nil)) && (ar > 0)) {
						if ((ar == 1) &&
							(!alTruthy(hasRes)) &&
							alTruthy(xaeModTypeExprP(p0, typs, aliases, modmap, tpset))) {
							return xaeMtpRwType(rawret, mlex, env)
						} else if alTruthy(hasRes) {
							return []any{xaeMtpRwType(t0, mlex, env), xaeMtpSub(p0, rsc, mlex, env)}
						} else {
							return xaeMtpRwType(rawret, mlex, env)
						}
					} else if alTruthy(xaeModTypeExprP(rawret, typs, aliases, modmap, tpset)) {
						return xaeMtpRwType(rawret, mlex, env)
					} else {
						return []any{xaeMtpRwType(t0, mlex, env), xaeMtpSub(p0, rsc, mlex, env)}
					}
				}
			} else {
				return []any{xaeMtpRwType(t0, mlex, env), xaeMtpSub(p0, rsc, mlex, env)}
			}
		} else {
			return xaeMtpRwRtype(rawret, mlex, env, rsc)
		}
	}
}

// True when the call form `p0` behind a hole return head `(,ty p0)` is a predicate rather than a type argument, as the
// compiler's `xa-mtp-ret-refined-p` reads it: a predicate-head call other than an `(or ...)` union of types
// (`xae-mtp-or-type-p`), or a call whose head names no type (`xa-mtp-type-call-p`): it is a symbol, no builtin or `!`
// type, no `record`, no keyword (a `(:k T)` field item), no `quote` / `opt`, no type parameter and no type the module
// sees.
func xaeMtpPredCallP(p0 any, typs any, aliases any, modmap any, tpset any) bool {
	h := alHead(p0)
	s := func() any { if (symbolp(h) && (!(h == nil))) { return stringDowncase(alStr(h)) }; return "" }()
	if alTruthy(xaeRetPredHeadP(p0)) {
		return (!(alTruthy(xaeMtpOrTypeP(p0, typs, aliases, modmap))))
	} else if alEqual(s, "") {
		return nil
	} else {
		return (!(alTruthy(xaeSymBangP(h)) ||
			alTruthy(xaeKnownTypeSymP(h)) ||
			alTruthy(xaeT15RecordHeadP(s)) ||
			alTruthy(xaeT15KwSymP(s)) ||
			alEqual(s, "quote") ||
			alEqual(s, "opt") ||
			alEqual(s, "or") ||
			alHas(tpset, s) ||
			(!(xaeModLookupTypeArity(s, typs, aliases, modmap) == nil))))
	}
}

// True for an `(or T1 T2 ...)` union of types: every member `nil`, a symbol, a quoted singleton, a nested union or an
// application of a builtin or parameterized module type, never a predicate call. Mirrors `xa-ret-or-type-union-p`.
func xaeMtpOrTypeP(p0 any, typs any, aliases any, modmap any) bool {
	return (alTruthy(xaeOrHeadP(p0)) &&
		alTruthy(xaeProperListP(p0)) &&
		(xaeProperListLenLoop(alTail(p0), 0) >= 2) &&
		alTruthy(xaeMtpOrArgsP(alTail(p0), typs, aliases, modmap)))
}

// Member loop of `xae-mtp-or-type-p`.
func xaeMtpOrArgsP(xs any, typs any, aliases any, modmap any) bool {
	if (!pairp(xs)) {
		return true
	} else {
		a := alHead(xs)
		return (((a == nil) ||
				symbolp(a) ||
				alTruthy(xaeT12QuoteTypeP(a)) ||
				alTruthy(xaeMtpOrTypeP(a, typs, aliases, modmap)) ||
				(pairp(a) &&
					symbolp(alHead(a)) &&
					(!(alHead(a) == nil)) &&
					(!alTruthy(xaeRetPredHeadP(a))) &&
					(alTruthy(xaeKnownTypeSymP(alHead(a))) ||
						alTruthy(xaeSymBangP(alHead(a))) ||
						alTruthy(func() any {
							ar := xaeModLookupTypeArity(stringDowncase(alStr(alHead(a))), typs, aliases, modmap)
							return ((!(ar == nil)) && (ar > 0))
						}())))) &&
			alTruthy(xaeMtpOrArgsP(alTail(xs), typs, aliases, modmap)))
	}
}

// Collects literal parameter names before rewriting refinements, leaving unquote holes opaque.
func xaeMtpParamsScope(ps any, sc any) any {
	if ((pairp(ps) == nil) || alTruthy(xaeMtpHoleP(ps))) {
		return sc
	} else {
		return xaeMtpParamsScope(alTail(ps), xaeMtpBind(alHead(ps), sc))
	}
}

// Rewrites template parameter types, in-scope refinements, and unquote holes, an unquoted typed name `(,p T)`
// included (in the macro's lexical environment, as the compiler's `xa-mtp-params-loop` does).
func xaeMtpParamsLoop(ps any, sc any, mlex any, env any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if (pairp(ps) == nil) {
		return xaeMtpRevOnto(acc, ps)
	} else if alTruthy(xaeMtpHoleP(ps)) {
		return xaeMtpRevOnto(acc, xaeMtpHole(ps, mlex, env))
	} else {
		p := alHead(ps)
		return xaeMtpParamsLoop(
			alTail(ps),
			sc,
			mlex,
			env,
			alCons(func() any {
				if alTruthy(xaeMtpHoleP(p)) {
					return xaeMtpHole(p, mlex, env)
				} else if pairp(p) {
					pn := func() any { if alTruthy(xaeMtpHoleP(alHead(p))) { return xaeMtpHole(alHead(p), mlex, env) }; return alHead(p) }()
					if pairp(alTail(alTail(p))) {
						return []any{pn, xaeMtpRwRtype(nth(1, p), mlex, env, sc), xaeMtpSub(nth(2, p), sc, mlex, env)}
					} else {
						return []any{pn, xaeMtpRwRtype(nth(1, p), mlex, env, sc)}
					}
				} else {
					return p
				}
			}(), acc),
		)
	}
}

// Returns rewritten template parameters and their scope for the surrounding body and contracts.
func xaeMtpParams(ps any, sc any, mlex any, env any) any {
	psc := xaeMtpParamsScope(ps, sc)
	return alCons(xaeMtpParamsLoop(ps, psc, mlex, env, nil), psc)
}

// Scope-aware template rewriter for (lambda params [-> RetType] body...), falling back to opaque on non-standard shapes.
func xaeMtpLambda(f any, sc any, mlex any, env any) any {
	if (pairp(alTail(f)) && alTruthy(xaeMtpParamsOk(nth(1, f)))) {
		pr := xaeMtpParams(nth(1, f), sc, mlex, env)
		after := alTail(alTail(f))
		hasret := (pairp(after) &&
			symbolp(alHead(after)) &&
			alEqual(stringDowncase(alStr(alHead(after))), "->") &&
			pairp(alTail(after)) &&
			pairp(alTail(alTail(after))))
		if alTruthy(hasret) {
			return alCons(alHead(f), alCons(alHead(pr), alCons(alHead(after), alCons(xaeMtpRwRet(alHead(alTail(after)), alTail(pr), mlex, env), xaeMtpList(alTail(alTail(after)), alTail(pr), mlex, env)))))
		} else {
			return alCons(alHead(f), alCons(alHead(pr), xaeMtpList(after, alTail(pr), mlex, env)))
		}
	} else {
		return xaeMtpOpaque(f, mlex, env)
	}
}

// Rewrites leading requires/ensures/decreases clauses of a template def body, scoping result only inside ensures.
func xaeMtpContractsBody(xs any, sc any, mlex any, env any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) == nil) {
		return xaeMtpRevOnto(acc, xs)
	} else if alTruthy(xaeMtpHoleP(xs)) {
		return xaeMtpRevOnto(acc, xaeMtpHole(xs, mlex, env))
	} else {
		f := alHead(xs)
		if alTruthy(xaeMtpHoleP(f)) {
			return xaeMtpContractsBody(alTail(xs), sc, mlex, env, alCons(xaeMtpHole(f, mlex, env), acc))
		} else if ((!(alTail(xs) == nil)) && pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "ensures") {
				return xaeMtpContractsBody(
					alTail(xs),
					sc,
					mlex,
					env,
					alCons(alCons(alHead(f), xaeMtpList(alTail(f), alPut(sc, "result", true), mlex, env)), acc),
				)
			} else if (alEqual(hn, "requires") || alEqual(hn, "decreases")) {
				return xaeMtpContractsBody(
					alTail(xs),
					sc,
					mlex,
					env,
					alCons(alCons(alHead(f), xaeMtpList(alTail(f), sc, mlex, env)), acc),
				)
			} else {
				return xaeMtpListLoop(xs, sc, mlex, env, acc)
			}
		} else {
			return xaeMtpListLoop(xs, sc, mlex, env, acc)
		}
	}
}

// (def name|(name tp1 ...) params [-> ret] [!caps] body...) emitted by a template: name/tparams belong to use site; params scope contracts/body (`result` only in return refinements and `ensures`).
func xaeMtpDef(f any, sc any, mlex any, env any) any {
	hdr := func() any { if pairp(alTail(f)) { return nth(1, f) }; return nil }()
	after := func() any { if (pairp(alTail(f)) && pairp(alTail(alTail(f)))) { return alTail(alTail(alTail(f))) }; return nil }()
	isdm := alEqual(stringDowncase(alStr(alHead(f))), "defmacro")
	if (pairp(alTail(f)) &&
		pairp(alTail(alTail(f))) &&
		alTruthy(xaeMtpHdrOk(hdr)) &&
		(symbolp(hdr) || alTruthy(xaeMtpHoleP(hdr)) || (!alTruthy(isdm))) &&
		alTruthy(xaeMtpParamsOk(nth(2, f)))) {
		hasret := ((!alTruthy(isdm)) &&
			pairp(after) &&
			symbolp(alHead(after)) &&
			alEqual(stringDowncase(alStr(alHead(after))), "->"))
		retok := ((!alTruthy(hasret)) || (pairp(alTail(after)) && pairp(alTail(alTail(after)))))
		if (!alTruthy(retok)) {
			return xaeMtpOpaque(f, mlex, env)
		} else {
			tpset := func() any { if (pairp(hdr) && (!alTruthy(xaeMtpHoleP(hdr)))) { return xaeMtpHdrTpset(alTail(hdr), map[any]any{}) }; return map[any]any{} }()
			env1 := xaeModEnvWithTpset(env, tpset)
			pr := xaeMtpParams(nth(2, f), sc, mlex, env1)
			bsc := alTail(pr)
			nhdr := xaeMtpRwHdr(hdr, mlex, env)
			nret := func() any { if alTruthy(hasret) { return xaeMtpRwRet(alHead(alTail(after)), alPut(bsc, "result", true), mlex, env1) }; return nil }()
			after1 := func() any { if alTruthy(hasret) { return alTail(alTail(after)) }; return after }()
			hascap := alAnd(
				(!alTruthy(isdm)),
				func() any {
					return alAnd(
						pairp(after1),
						func() any {
							return alAnd(
								pairp(alTail(after1)),
								func() any {
									return alOr(
										xaeSymBangP(alHead(after1)),
										func() any {
											return alAnd(pairp(alHead(after1)), func() any { return xaeSymBangP(alHead(alHead(after1))) })
										},
									)
								},
							)
						},
					)
				},
			)
			rem := func() any { if alTruthy(hascap) { return alTail(after1) }; return after1 }()
			nbody := func() any { if alTruthy(isdm) { return xaeMtpList(rem, bsc, mlex, env1) }; return xaeMtpContractsBody(rem, bsc, mlex, env1, nil) }()
			wcap := func() any { if alTruthy(hascap) { return alCons(alHead(after1), nbody) }; return nbody }()
			nrest := func() any { if alTruthy(hasret) { return alCons(alHead(after), alCons(nret, wcap)) }; return wcap }()
			return alCons(alHead(f), alCons(nhdr, alCons(alHead(pr), nrest)))
		}
	} else {
		return xaeMtpOpaque(f, mlex, env)
	}
}

// Validates that a template let/let* binding list has standard symbol, hole, or (lhs init) entries.
func xaeMtpBndsOk(bnds any) any {
	if (bnds == nil) {
		return true
	} else if (pairp(bnds) == nil) {
		return nil
	} else {
		b := alHead(bnds)
		if ((symbolp(b) && (!(b == nil))) ||
			alTruthy(xaeMtpHoleP(b)) ||
			(pairp(b) &&
				alTruthy(xaeProperListP(b)) &&
				pairp(alTail(b)) &&
				(alTail(alTail(b)) == nil) &&
				(symbolp(alHead(b)) ||
					alTruthy(xaeMtpHoleP(alHead(b))) ||
					(pairp(alHead(b)) &&
						(symbolp(alHead(alHead(b))) || alTruthy(xaeMtpHoleP(alHead(alHead(b))))) &&
						pairp(alTail(alHead(b))) &&
						(alTail(alTail(alHead(b))) == nil))))) {
			return xaeMtpBndsOk(alTail(bnds))
		} else {
			return nil
		}
	}
}

// rewrite the inits of a let-style binding list; returns (rewritten-bindings . scope-for-body). A typed binder's spec
// sees the binder itself as well (`xae-mod-rw-bnd-pair`).
func xaeMtpBndsLoop(bnds any, sc any, isstar any, nsc any, mlex any, env any, acc any) any {
	if (pairp(bnds) == nil) {
		return alCons(reverse(acc), nsc)
	} else {
		b := alHead(bnds)
		if alTruthy(xaeMtpHoleP(b)) {
			return xaeMtpBndsLoop(alTail(bnds), sc, isstar, nsc, mlex, env, alCons(xaeMtpHole(b, mlex, env), acc))
		} else if pairp(b) {
			lhs := alHead(b)
			init := xaeMtpSub(nth(1, b), func() any { if alTruthy(isstar) { return nsc }; return sc }(), mlex, env)
			nlhs := func() any {
				if alTruthy(xaeMtpHoleP(lhs)) {
					return xaeMtpHole(lhs, mlex, env)
				} else if pairp(lhs) {
					return []any{
						func() any { if alTruthy(xaeMtpHoleP(alHead(lhs))) { return xaeMtpHole(alHead(lhs), mlex, env) }; return alHead(lhs) }(),
						xaeMtpRwRtype(
							nth(1, lhs),
							mlex,
							env,
							xaeMtpBind(lhs, func() any { if alTruthy(isstar) { return nsc }; return sc }()),
						),
					}
				} else {
					return lhs
				}
			}()
			return xaeMtpBndsLoop(
				alTail(bnds),
				sc,
				isstar,
				xaeMtpBind(lhs, nsc),
				mlex,
				env,
				alCons([]any{nlhs, init}, acc),
			)
		} else {
			return xaeMtpBndsLoop(alTail(bnds), sc, isstar, xaeMtpBind(b, nsc), mlex, env, alCons(b, acc))
		}
	}
}

// Scope-aware template rewriter for let/let*/par-let, propagating sequential vs parallel binder scopes.
func xaeMtpLet(f any, sc any, mlex any, env any) any {
	bnds := nth(1, f)
	if (pairp(alTail(f)) == nil) {
		return xaeMtpOpaque(f, mlex, env)
	} else if alTruthy(xaeMtpHoleP(bnds)) {
		return alCons(alHead(f), alCons(xaeMtpHole(bnds, mlex, env), xaeMtpList(alTail(alTail(f)), sc, mlex, env)))
	} else if alTruthy(xaeMtpBndsOk(bnds)) {
		isstar := alEqual(stringDowncase(alStr(alHead(f))), "let*")
		br := xaeMtpBndsLoop(bnds, sc, isstar, sc, mlex, env, nil)
		return alCons(alHead(f), alCons(alHead(br), xaeMtpList(alTail(alTail(f)), alTail(br), mlex, env)))
	} else {
		return xaeMtpOpaque(f, mlex, env)
	}
}

// Scope-aware template rewriter for (bind/mv-let vars producer body...), scoping vars only over body.
func xaeMtpBindForm(f any, sc any, mlex any, env any) any {
	if (pairp(alTail(f)) && pairp(alTail(alTail(f))) && alTruthy(xaeMtpParamsOk(nth(1, f)))) {
		pr := xaeMtpParams(nth(1, f), sc, mlex, env)
		return alCons(alHead(f), alCons(alHead(pr), alCons(xaeMtpSub(nth(2, f), sc, mlex, env), xaeMtpList(alTail(alTail(alTail(f))), alTail(pr), mlex, env))))
	} else {
		return xaeMtpOpaque(f, mlex, env)
	}
}

// Rewrites template cond clauses while preserving unquote holes and dotted tails.
func xaeMtpCondCls(cls any, sc any, mlex any, env any, acc any) any {
	if (cls == nil) {
		return reverse(acc)
	} else if (pairp(cls) == nil) {
		return xaeMtpRevOnto(acc, cls)
	} else if alTruthy(xaeMtpHoleP(cls)) {
		return xaeMtpRevOnto(acc, xaeMtpHole(cls, mlex, env))
	} else {
		cl := alHead(cls)
		return xaeMtpCondCls(
			alTail(cls),
			sc,
			mlex,
			env,
			alCons(func() any { if alTruthy(xaeMtpHoleP(cl)) { return xaeMtpHole(cl, mlex, env) }; return xaeMtpList(cl, sc, mlex, env) }(), acc),
		)
	}
}

// Rewrites template case clauses keeping datum keys opaque (holes only) and rewriting arm bodies.
func xaeMtpCaseCls(cls any, sc any, mlex any, env any, acc any) any {
	if (cls == nil) {
		return reverse(acc)
	} else if (pairp(cls) == nil) {
		return xaeMtpRevOnto(acc, cls)
	} else if alTruthy(xaeMtpHoleP(cls)) {
		return xaeMtpRevOnto(acc, xaeMtpHole(cls, mlex, env))
	} else {
		cl := alHead(cls)
		return xaeMtpCaseCls(
			alTail(cls),
			sc,
			mlex,
			env,
			alCons(func() any {
				if alTruthy(xaeMtpHoleP(cl)) {
					return xaeMtpHole(cl, mlex, env)
				} else if pairp(cl) {
					return alCons(xaeMtpOpaque(alHead(cl), mlex, env), xaeMtpList(alTail(cl), sc, mlex, env))
				} else {
					return cl
				}
			}(), acc),
		)
	}
}

// Iteratively detects whether a match pattern contains any unquote/unquote-splicing hole.
func xaeMtpPatHasHole(stk any) any {
	if (stk == nil) {
		return nil
	} else if alTruthy(xaeMtpHoleP(alHead(stk))) {
		return true
	} else if pairp(alHead(stk)) {
		return xaeMtpPatHasHole(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))))
	} else {
		return xaeMtpPatHasHole(alTail(stk))
	}
}

// Variables an opaque (hole-carrying) pattern may bind: every binder symbol (including record pun `(:k)` and
// `(: pat T)` / `(:k :opt pat [dflt])`) except list heads, quoted data, `_`, `t`, and `nil`.
func xaeMtpPatSyms(stk any, sc any) any {
	if (stk == nil) {
		return sc
	} else if symbolp(alHead(stk)) {
		s := stringDowncase(alStr(alHead(stk)))
		if ((alHead(stk) == nil) || alEqual(s, "_") || alEqual(s, "t")) {
			return xaeMtpPatSyms(alTail(stk), sc)
		} else {
			return xaeMtpPatSyms(alTail(stk), alPut(sc, s, true))
		}
	} else if pairp(alHead(stk)) {
		p := alHead(stk)
		rem := alTail(stk)
		if (symbolp(alHead(p)) && (!(alHead(p) == nil))) {
			hs := stringDowncase(alStr(alHead(p)))
			if (alEqual(hs, "quote") || alEqual(hs, "__xa_vec_lit")) {
				return xaeMtpPatSyms(rem, sc)
			} else if (alEqual(hs, ":") && pairp(alTail(p))) {
				return xaeMtpPatSyms(alCons(alHead(alTail(p)), rem), sc)
			} else if ((alLen(hs) > 1) && (alAt(hs, 0) == 58)) {
				if (alTail(p) == nil) {
					pun := alSub(hs, 1, alLen(hs))
					if (alEqual(pun, "_") || alEqual(pun, "t") || alEqual(pun, "nil")) {
						return xaeMtpPatSyms(rem, sc)
					} else {
						return xaeMtpPatSyms(rem, alPut(sc, pun, true))
					}
				} else if (pairp(alTail(p)) &&
					symbolp(alHead(alTail(p))) &&
					alEqual(stringDowncase(alStr(alHead(alTail(p)))), ":opt") &&
					pairp(alTail(alTail(p)))) {
					return xaeMtpPatSyms(alCons(alHead(alTail(alTail(p))), rem), sc)
				} else {
					return xaeMtpPatSyms(alCons(alTail(p), rem), sc)
				}
			} else {
				return xaeMtpPatSyms(alCons(alTail(p), rem), sc)
			}
		} else {
			return xaeMtpPatSyms(alCons(alHead(p), alCons(alTail(p), rem)), sc)
		}
	} else {
		return xaeMtpPatSyms(alTail(stk), sc)
	}
}

// Rewrites template match/recv-match clauses (including :after and hole-carrying patterns) with per-arm scopes.
func xaeMtpMatchCls(cls any, isrecv any, sc any, mlex any, env any, acc any) any {
	if (cls == nil) {
		return reverse(acc)
	} else if (pairp(cls) == nil) {
		return xaeMtpRevOnto(acc, cls)
	} else if alTruthy(xaeMtpHoleP(cls)) {
		return xaeMtpRevOnto(acc, xaeMtpHole(cls, mlex, env))
	} else {
		cl := alHead(cls)
		return xaeMtpMatchCls(
			alTail(cls),
			isrecv,
			sc,
			mlex,
			env,
			alCons(func() any {
				if alTruthy(xaeMtpHoleP(cl)) {
					return xaeMtpHole(cl, mlex, env)
				} else if (pairp(cl) == nil) {
					return cl
				} else if (alTruthy(isrecv) &&
					pairp(alHead(cl)) &&
					symbolp(alHead(alHead(cl))) &&
					alEqual(stringDowncase(alStr(alHead(alHead(cl)))), ":after") &&
					pairp(alTail(alHead(cl)))) {
					return alCons([]any{alHead(alHead(cl)), xaeMtpSub(nth(1, alHead(cl)), sc, mlex, env)}, xaeMtpList(alTail(cl), sc, mlex, env))
				} else if alTruthy(xaeMtpPatHasHole([]any{alHead(cl)})) {
					return alCons(xaeMtpOpaque(alHead(cl), mlex, env), xaeMtpList(alTail(cl), xaeMtpPatSyms([]any{alHead(cl)}, sc), mlex, env))
				} else {
					pr := xaeModPatEval(alHead(cl), nil, env, sc)
					return alCons(alHead(pr), xaeMtpList(alTail(cl), alTail(pr), mlex, env))
				}
			}(), acc),
		)
	}
}

// Qualifies a macro-template call head, rewriting unshadowed control/effectful builtins to unshadowable __xa_b_* aliases.
func xaeMtpCallHead(s any, sc any, env any) any {
	r := xaeMtpSym(s, sc, env)
	if (symbolp(r) && alEq(r, s) && (!(s == nil))) {
		nm := stringDowncase(alStr(s))
		if ((alHas(sc, nm) == nil) && alTruthy(xaeMtpShieldedBiP(nm))) {
			return alSym(alCat("__xa_b_", nm))
		} else {
			return r
		}
	} else {
		return r
	}
}

// Scope-aware template rewriter for (if-some/when-some bnds body...), scoping binders over then/body only.
func xaeMtpSomeForm(f any, isIf any, sc any, mlex any, env any) any {
	if (pairp(alTail(f)) == nil) {
		return xaeMtpOpaque(f, mlex, env)
	} else {
		spec := nth(1, f)
		rest := alTail(alTail(f))
		if alTruthy(xaeMtpHoleP(spec)) {
			return alCons(alHead(f), alCons(xaeMtpHole(spec, mlex, env), xaeMtpList(rest, sc, mlex, env)))
		} else if (pairp(spec) &&
			(symbolp(alHead(spec)) || alTruthy(xaeMtpHoleP(alHead(spec)))) &&
			alTruthy(xaeProperListP(spec)) &&
			(xaeProperListLenLoop(spec, 0) == 2)) {
			br := xaeMtpBndsLoop([]any{spec}, sc, true, sc, mlex, env, nil)
			nspec := alHead(alHead(br))
			bsc := alTail(br)
			if (alTruthy(isIf) && pairp(rest)) {
				return alCons(alHead(f), alCons(nspec, alCons(xaeMtpSub(alHead(rest), bsc, mlex, env), xaeMtpList(alTail(rest), sc, mlex, env))))
			} else {
				return alCons(alHead(f), alCons(nspec, xaeMtpList(rest, bsc, mlex, env)))
			}
		} else if (pairp(spec) && alTruthy(xaeMtpBndsOk(spec))) {
			br := xaeMtpBndsLoop(spec, sc, true, sc, mlex, env, nil)
			bsc := alTail(br)
			if (alTruthy(isIf) && pairp(rest)) {
				return alCons(alHead(f), alCons(alHead(br), alCons(xaeMtpSub(alHead(rest), bsc, mlex, env), xaeMtpList(alTail(rest), sc, mlex, env))))
			} else {
				return alCons(alHead(f), alCons(alHead(br), xaeMtpList(rest, bsc, mlex, env)))
			}
		} else {
			return xaeMtpOpaque(f, mlex, env)
		}
	}
}

// Scope-aware template rewriter for (if-match/when-match pat scrut body...), scoping pattern binders over then/body only.
func xaeMtpIfmatchForm(f any, isIf any, sc any, mlex any, env any) any {
	if ((pairp(alTail(f)) == nil) || (pairp(alTail(alTail(f))) == nil)) {
		return xaeMtpOpaque(f, mlex, env)
	} else {
		pat := nth(1, f)
		nscrut := xaeMtpSub(nth(2, f), sc, mlex, env)
		rest := alTail(alTail(alTail(f)))
		pr := func() any { if alTruthy(xaeMtpPatHasHole([]any{pat})) { return alCons(xaeMtpOpaque(pat, mlex, env), xaeMtpPatSyms([]any{pat}, sc)) }; return xaeModPatEval(pat, nil, env, sc) }()
		npat := alHead(pr)
		psc := alTail(pr)
		if (alTruthy(isIf) && pairp(rest)) {
			return alCons(alHead(f), alCons(npat, alCons(nscrut, alCons(xaeMtpSub(alHead(rest), psc, mlex, env), xaeMtpList(alTail(rest), sc, mlex, env)))))
		} else {
			return alCons(alHead(f), alCons(npat, alCons(nscrut, xaeMtpList(rest, psc, mlex, env))))
		}
	}
}

// Main scope-aware quasiquote template rewriter qualifying free module symbols without capturing template binders.
func xaeMtpExpr(f any, sc any, mlex any, env any) any {
	if vecp(f) {
		return xaeMtpOpaque(f, mlex, env)
	} else if (pairp(f) == nil) {
		if (symbolp(f) && (!(f == nil))) {
			return xaeMtpSym(f, sc, env)
		} else {
			return f
		}
	} else if alTruthy(xaeMtpHoleP(f)) {
		return xaeMtpHole(f, mlex, env)
	} else if (xaeProperListP(f) == nil) {
		return xaeMtpOpaque(f, mlex, env)
	} else if (symbolp(alHead(f)) == nil) {
		return xaeMtpList(f, sc, mlex, env)
	} else {
		hn := stringDowncase(alStr(alHead(f)))
		if (alEqual(hn, "quote") ||
			alEqual(hn, "__xa_vec_lit") ||
			alEqual(hn, "quasiquote") ||
			alEqual(hn, "unquote") ||
			alEqual(hn, "unquote-splicing") ||
			alEqual(hn, "struct") ||
			alEqual(hn, "defstruct") ||
			alEqual(hn, "data") ||
			alEqual(hn, "type") ||
			alEqual(hn, "module") ||
			alEqual(hn, "import") ||
			alEqual(hn, "export")) {
			return xaeMtpOpaque(f, mlex, env)
		} else if (alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) {
			return xaeMtpLet(f, sc, mlex, env)
		} else if alEqual(hn, "lambda") {
			return xaeMtpLambda(f, sc, mlex, env)
		} else if (alEqual(hn, "bind") || alEqual(hn, "mv-let")) {
			return xaeMtpBindForm(f, sc, mlex, env)
		} else if (alEqual(hn, "if-some") || alEqual(hn, "when-some")) {
			return xaeMtpSomeForm(f, alEqual(hn, "if-some"), sc, mlex, env)
		} else if (alEqual(hn, "if-match") || alEqual(hn, "when-match")) {
			return xaeMtpIfmatchForm(f, alEqual(hn, "if-match"), sc, mlex, env)
		} else if (alEqual(hn, "def") ||
			alEqual(hn, "defun") ||
			alEqual(hn, "def-") ||
			alEqual(hn, "defun-local") ||
			alEqual(hn, "defmacro")) {
			return xaeMtpDef(f, sc, mlex, env)
		} else if alEqual(hn, "cond") {
			return alCons(alHead(f), xaeMtpCondCls(alTail(f), sc, mlex, env, nil))
		} else if alEqual(hn, "case") {
			if pairp(alTail(f)) {
				return alCons(alHead(f), alCons(xaeMtpSub(nth(1, f), sc, mlex, env), xaeMtpCaseCls(alTail(alTail(f)), sc, mlex, env, nil)))
			} else {
				return f
			}
		} else if alEqual(hn, "match") {
			if pairp(alTail(f)) {
				return alCons(alHead(f), alCons(xaeMtpSub(nth(1, f), sc, mlex, env), xaeMtpMatchCls(alTail(alTail(f)), nil, sc, mlex, env, nil)))
			} else {
				return f
			}
		} else if alEqual(hn, "recv-match") {
			return alCons(alHead(f), xaeMtpMatchCls(alTail(f), true, sc, mlex, env, nil))
		} else if (alEqual(hn, "if") ||
			alEqual(hn, "and") ||
			alEqual(hn, "or") ||
			alEqual(hn, "progn") ||
			alEqual(hn, "__xa_while") ||
			alEqual(hn, "catch-return") ||
			alEqual(hn, "return-val") ||
			alEqual(hn, "values") ||
			alEqual(hn, "with-arena") ||
			alEqual(hn, "future") ||
			alEqual(hn, "->>")) {
			return alCons(alHead(f), xaeMtpList(alTail(f), sc, mlex, env))
		} else {
			return alCons(xaeMtpCallHead(alHead(f), sc, env), xaeMtpList(alTail(f), sc, mlex, env))
		}
	}
}

// names a template defines itself (def/defun/defmacro heads at any depth): they belong to the use site
func xaeMtpDefNames(stk any, sc any) any {
	if (stk == nil) {
		return sc
	} else if (pairp(alHead(stk)) == nil) {
		return xaeMtpDefNames(alTail(stk), sc)
	} else {
		x := alHead(stk)
		hd := alHead(x)
		hn := func() any { if symbolp(hd) { return stringDowncase(alStr(hd)) }; return "" }()
		dnm := func() any {
			if ((alEqual(hn, "def") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun-local") ||
					alEqual(hn, "defmacro")) &&
				pairp(alTail(x))) {
				return xaeDefHdrName(nth(1, x))
			} else {
				return nil
			}
		}()
		sc2 := func() any { if (!(dnm == nil)) { return alPut(sc, stringDowncase(alStr(dnm)), true) }; return sc }()
		return xaeMtpDefNames(alCons(alHead(x), alCons(alTail(x), alTail(stk))), sc2)
	}
}

// Entry point for hygienic module template rewriting, pre-seeding scope with use-site def names in the template.
func xaeModTplRoot(form any, mlex any, env any) any {
	return xaeMtpExpr(form, xaeMtpDefNames([]any{form}, map[any]any{}), mlex, env)
}

// Rewrites expressions inside unquote holes within a quasiquoted vector literal.
func xaeModRwQqVec(v any, i any, n any, depth any, lex any, env any, acc any) any {
	if (i >= n) {
		return alApply(vec, reverse(acc))
	} else {
		return xaeModRwQqVec(
			v,
			alWrap((i + 1)),
			n,
			depth,
			lex,
			env,
			alCons(xaeModRwQq(alAt(v, i), depth, lex, env), acc),
		)
	}
}

// Non-template quasiquote rewriter that leaves template data untouched and rewrites only depth-0 unquote holes.
func xaeModRwQq(form any, depth any, lex any, env any) any {
	if vecp(form) {
		return xaeModRwQqVec(form, 0, alLen(form), depth, lex, env, nil)
	} else if (!pairp(form)) {
		return form
	} else {
		hd := alHead(form)
		tl := alTail(form)
		if (symbolp(hd) &&
			(alEqual(stringDowncase(alStr(hd)), "unquote") ||
				alEqual(stringDowncase(alStr(hd)), "unquote-splicing")) &&
			pairp(tl) &&
			(alTail(tl) == nil)) {
			if (depth == 0) {
				return []any{hd, xaeModRwExpr(alHead(tl), lex, env)}
			} else {
				return []any{hd, xaeModRwQq(alHead(tl), alWrap((depth - 1)), lex, env)}
			}
		} else if (symbolp(hd) &&
			alEqual(stringDowncase(alStr(hd)), "quasiquote") &&
			pairp(tl) &&
			(alTail(tl) == nil)) {
			return []any{hd, xaeModRwQq(alHead(tl), alWrap((depth + 1)), lex, env)}
		} else {
			return alCons(xaeModRwQq(hd, depth, lex, env), xaeModRwQq(tl, depth, lex, env))
		}
	}
}

// macro-time code (a defmacro body, a macro-time helper copy) calls a flowing module helper through its
// macro-time copy `<mod>/__xa_mh_<name>`; the helper's own run-time definition is never altered
func xaeModRwCsym(s any, lex any, env any, callp any) any {
	r := xaeModRwSym(s, lex, nil, env)
	if (alTruthy(callp) &&
		(alLen(env) > 10) &&
		(!(alAt(env, 7) == nil)) &&
		(!(alAt(env, 0) == nil)) &&
		symbolp(s) &&
		(!(s == nil))) {
		nm := stringDowncase(alStr(s))
		if ((!(alHas(lex, nm))) &&
			alHas(alAt(env, 10), nm) &&
			alEqual(stringDowncase(alStr(r)), alCat(alAt(env, 0), "/", nm))) {
			return alSym(alCat(alAt(env, 0), "/__xa_mh_", nm))
		} else {
			return r
		}
	} else {
		return r
	}
}

// A let-shaped datum is rewritten as a binding form only if every entry is (lhs rhs).
func xaeModBndsPairListP(xs any) any {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else {
		b := alHead(xs)
		return alAnd(
			pairp(b),
			func() any {
				return alAnd(
					pairp(alTail(b)),
					func() any {
						return alAnd((alTail(alTail(b)) == nil), func() any { return xaeModBndsPairListP(alTail(xs)) })
					},
				)
			},
		)
	}
}

// Clause walkers require a proper list of nonempty proper clauses, not raw macro data.
func xaeModAllProperPairsP(xs any) any {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else if (pairp(alHead(xs)) && alTruthy(xaeProperListP(alHead(xs)))) {
		return xaeModAllProperPairsP(alTail(xs))
	} else {
		return nil
	}
}

// Rewrites module expressions without applying special-form walkers to opaque macro arguments.
func xaeModRwExpr(expr any, lex any, env any) any {
	if (!pairp(expr)) {
		if symbolp(expr) {
			return xaeModRwCsym(expr, lex, env, true)
		} else {
			return expr
		}
	} else if (!alTruthy(xaeProperListP(alTail(expr)))) {
		return expr
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (!symbolp(hd)) {
			return xaeModRwExprs(expr, lex, env)
		} else {
			hn := stringDowncase(alStr(hd))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				if (alEqual(hn, "quote") &&
					(alLen(env) > 7) &&
					(!(alAt(env, 7) == nil)) &&
					pairp(args) &&
					alTruthy(xaeMflMemq(expr, alAt(env, 8)))) {
					return []any{hd, xaeMtpSym(alHead(args), map[any]any{}, env)}
				} else {
					return expr
				}
			} else if alEqual(hn, "quasiquote") {
				if (!(pairp(args) && (alTail(args) == nil))) {
					return xaeRaise("Malformed quasiquote: expects 1 argument")
				} else {
					return []any{
						hd,
						func() any { if ((alLen(env) > 7) && (!(alAt(env, 7) == nil)) && alTruthy(xaeMflMemq(expr, alAt(env, 8)))) { return xaeModTplRoot(alHead(args), lex, env) }; return xaeModRwQq(alHead(args), 0, lex, env) }(),
					}
				}
			} else if alEqual(hn, "module") {
				return xaeRaise("Module error: module must be at top level")
			} else if alEqual(hn, "import") {
				return xaeRaise("Module error: (import ...) is only allowed at top level or inside (module ...)")
			} else if ((alEqual(hn, "let") || alEqual(hn, "par-let") || alEqual(hn, "let*")) &&
				pairp(args) &&
				alTruthy(xaeModBndsPairListP(alHead(args)))) {
				br := xaeModRwLetBnds(alHead(args), lex, lex, alEqual(hn, "let*"), env, nil)
				rbnds := alHead(br)
				blex := alTail(br)
				return alCons(hd, alCons(rbnds, xaeModRwExprs(alTail(args), blex, env)))
			} else if ((alEqual(hn, "mv-let") || alEqual(hn, "bind")) &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alTruthy(xaeProperListP(alHead(args)))) {
				pr := xaeModRwParams(alHead(args), lex, env)
				nbnds := alHead(pr)
				nlex := alTail(pr)
				return alCons(hd, alCons(nbnds, alCons(xaeModRwExpr(alHead(alTail(args)), lex, env), xaeModRwExprs(alTail(alTail(args)), nlex, env))))
			} else if (alEqual(hn, "lambda") && pairp(args) && alTruthy(xaeProperListP(alHead(args)))) {
				pr := xaeModRwParams(alHead(args), lex, env)
				nparams := alHead(pr)
				nlex := alTail(pr)
				after := alTail(args)
				hasret := (pairp(after) &&
					symbolp(alHead(after)) &&
					alEqual(stringDowncase(alStr(alHead(after))), "->") &&
					pairp(alTail(after)))
				if alTruthy(hasret) {
					nret := xaeModRwRetSig(alHead(alTail(after)), nlex, env)
					return alCons(hd, alCons(nparams, alCons(alHead(after), alCons(nret, xaeModRwExprs(alTail(alTail(after)), nlex, env)))))
				} else {
					return alCons(hd, alCons(nparams, xaeModRwExprs(after, nlex, env)))
				}
			} else if (alEqual(hn, "case") && pairp(args) && alTruthy(xaeModAllProperPairsP(alTail(args)))) {
				return alCons(hd, alCons(xaeModRwExpr(alHead(args), lex, env), xaeModRwCaseCls(alTail(args), lex, env, nil)))
			} else if (alEqual(hn, "cond") && alTruthy(xaeModAllProperPairsP(args))) {
				return alCons(hd, xaeModRwCondCls(args, lex, env, nil))
			} else if (alEqual(hn, "match") && pairp(args) && alTruthy(xaeModAllProperPairsP(alTail(args)))) {
				return alCons(hd, alCons(xaeModRwExpr(alHead(args), lex, env), xaeModRwMatchCls(alTail(args), nil, lex, env, nil)))
			} else if (alEqual(hn, "recv-match") && alTruthy(xaeModAllProperPairsP(args))) {
				return alCons(hd, xaeModRwMatchCls(args, true, lex, env, nil))
			} else if ((alEqual(hn, "if-some") || alEqual(hn, "when-some")) && pairp(args) && pairp(alTail(args))) {
				return xaeT18ModRwSome(hd, hn, args, lex, env)
			} else if ((alEqual(hn, "if-match") || alEqual(hn, "when-match")) &&
				pairp(args) &&
				pairp(alTail(args)) &&
				pairp(alTail(alTail(args)))) {
				return xaeT18ModRwIfmatch(hd, hn, args, lex, env)
			} else if alEqual(hn, "pack-dyn") {
				return xaeT18bModRwPackDyn(hd, args, lex, env)
			} else if (alEqual(hn, "if") ||
				alEqual(hn, "and") ||
				alEqual(hn, "or") ||
				alEqual(hn, "progn") ||
				alEqual(hn, "catch-return") ||
				alEqual(hn, "return-val") ||
				alEqual(hn, "values") ||
				alEqual(hn, "with-arena") ||
				alEqual(hn, "future") ||
				alEqual(hn, "->>") ||
				alEqual(hn, "let") ||
				alEqual(hn, "let*") ||
				alEqual(hn, "par-let") ||
				alEqual(hn, "mv-let") ||
				alEqual(hn, "bind") ||
				alEqual(hn, "lambda") ||
				alEqual(hn, "case") ||
				alEqual(hn, "cond") ||
				alEqual(hn, "match") ||
				alEqual(hn, "recv-match") ||
				alEqual(hn, "if-some") ||
				alEqual(hn, "when-some") ||
				alEqual(hn, "if-match") ||
				alEqual(hn, "when-match")) {
				return alCons(hd, xaeModRwExprs(args, lex, env))
			} else if (alEqual(hn, "setq") || alEqual(hn, "defvar") || alEqual(hn, "while")) {
				return xaeRaise(alCat("Pure error: Alien is strictly pure; ", hn, " is not supported"))
			} else {
				nhd := xaeModRwCsym(hd, lex, env, xaeMflMemq(expr, alAt(env, 8)))
				return alCons(nhd, xaeModRwExprs(args, lex, env))
			}
		}
	}
}

// Tail-recursively applies xae-mod-rw-expr across a list of expressions.
func xaeModRwExprsLoop(xs any, lex any, env any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaeModRwExprsLoop(alTail(xs), lex, env, alCons(xaeModRwExpr(alHead(xs), lex, env), acc))
	}
}

// Rewrites a list of module expressions under the current lexical shadowing map.
func xaeModRwExprs(xs any, lex any, env any) any {
	if (xs == nil) {
		return nil
	} else {
		return xaeModRwExprsLoop(xs, lex, env, nil)
	}
}

// Merges local module type arities with exported types brought in via unqualified imports.
func xaeModAllTypesMap(env []any) XaeStrIntMap {
	typmap := alAt(env, 2)
	unqual := alAt(env, 4)
	modmap := alAt(env, 6)
	return xaeModCollectTypsUnqual(mapKeys(unqual), unqual, modmap, typmap)
}

// Populates a type-arity map with every unqualified-imported symbol that names an exported struct or data type.
func xaeModCollectTypsUnqual(ks XaeStrList, unqual map[string]XaeStrPair, modmap map[string][]any, acc XaeStrIntMap) XaeStrIntMap {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		tmod := alHead(unqual[k])
		if alTruthy(xaeModIsExportedTypeP(tmod, k, modmap)) {
			mrec := modmap[tmod]
			ar0 := func() any { if (mrec == nil) { return 0 }; return alGet(alAt(mrec, 2), k) }()
			ar := func() any { if numberp(ar0) { return ar0 }; return 0 }()
			return xaeModCollectTypsUnqual(alTail(ks), unqual, modmap, alPut(acc, k, ar))
		} else {
			return xaeModCollectTypsUnqual(alTail(ks), unqual, modmap, acc)
		}
	}
}

// Resolves the generic parameter arity of a local or alias/module-qualified type name.
func xaeModLookupTypeArity(hs any, typs any, aliases any, modmap any) any {
	sl := xaeModLastSlash(hs, 0, -1)
	if ((sl > 0) && (alWrap((sl + 1)) < alLen(hs))) {
		pfx := alSub(hs, 0, sl)
		mem := alSub(hs, alWrap((sl + 1)), alLen(hs))
		ah := func() any { if (aliases == nil) { return nil }; return alGet(aliases, pfx) }()
		tm := func() any { if (ah == nil) { return pfx }; return alAt(ah, 0) }()
		mrec := func() any { if (modmap == nil) { return nil }; return alGet(modmap, tm) }()
		if (mrec == nil) {
			return nil
		} else {
			return alGet(alAt(mrec, 2), mem)
		}
	} else {
		return alGet(typs, hs)
	}
}

// Checks that every argument in a module-level compound type expression is a valid type expression.
func xaeModTypeExprListP(xs any, typs any, aliases any, modmap any, tpset any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && alTruthy(xaeModTypeExprP(alHead(xs), typs, aliases, modmap, tpset))) {
		return xaeModTypeExprListP(alTail(xs), typs, aliases, modmap, tpset)
	} else {
		return nil
	}
}

// Module-pass predicate distinguishing valid type expressions from return-type refinement pairs (T pred).
func xaeModTypeExprP(expr any, typs any, aliases any, modmap any, tpset any) any {
	if symbolp(expr) {
		ls := func() any { if alTruthy(xaeT21aSymAmpP(expr)) { return alSub(stringDowncase(alStr(expr)), 1, alLen(alStr(expr))) }; return xaeUnbangTypeStr(expr) }()
		return alOr(
			xaeAtomicTypeSymP(expr),
			func() any {
				return alOr(
					alAnd(xaeSymBangP(expr), func() any { return xaeTypeFbipBaseP(ls) }),
					func() any {
						return alOr(
							alHas(tpset, stringDowncase(alStr(expr))),
							func() any {
								return func() any {
									ar := xaeModLookupTypeArity(ls, typs, aliases, modmap)
									return ((!(ar == nil)) && (ar == 0))
								}()
							},
						)
					},
				)
			},
		)
	} else if alTruthy(xaeT12QuoteTypeP(expr)) {
		return (!(xaeT12SingletonName(expr) == nil))
	} else if (alTruthy(xaeT12RefineShapeP(expr)) &&
		alTruthy(xaeT12ModRefineBaseArityP(alHead(expr), typs, aliases, modmap, tpset))) {
		return true
	} else if (pairp(expr) &&
		(xaeProperListLenLoop(expr, 0) >= 0) &&
		symbolp(alHead(expr)) &&
		(!(alHead(expr) == nil)) &&
		(!(alEq(alHead(expr), true)))) {
		hd := alHead(expr)
		args := alTail(expr)
		rawS := stringDowncase(alStr(hd))
		isBang := xaeSymBangP(hd)
		s := xaeUnbangTypeStr(hd)
		n := xaeProperListLenLoop(args, 0)
		if alTruthy(xaeT15RecordHeadP(s)) {
			return true
		} else if alEqual(s, "dyn") {
			return (n == 1)
		} else if (alTruthy(isBang) && alEqual(s, "vec")) {
			return alAnd(
				alOr(
					(n == 1),
					func() any {
						return alAnd((n == 2), func() any { return xaeVecLenOkP(alHead(alTail(args))) })
					},
				),
				func() any {
					return xaeModTypeExprP(alHead(args), typs, aliases, modmap, tpset)
				},
			)
		} else if (alTruthy(isBang) && alEqual(s, "map")) {
			return alAnd((n == 2), func() any { return xaeModTypeExprListP(args, typs, aliases, modmap, tpset) })
		} else if (alTruthy(isBang) && alTruthy(xaeTypedVecHeadP(s))) {
			return alAnd((n == 1), func() any { return xaeVecLenOkP(alHead(args)) })
		} else if ((alTruthy(isBang) || alTruthy(xaeT21aSymAmpP(hd))) &&
			alTruthy(func() any {
				ar := xaeModLookupTypeArity(alSub(rawS, 1, alLen(rawS)), typs, aliases, modmap)
				return ((!(ar == nil)) && (ar > 0) && (n == ar))
			}())) {
			return xaeModTypeExprListP(args, typs, aliases, modmap, tpset)
		} else if alTruthy(isBang) {
			return nil
		} else if alEqual(s, "vec") {
			return alAnd(
				alOr(
					(n == 1),
					func() any {
						return alAnd((n == 2), func() any { return xaeVecLenOkP(alHead(alTail(args))) })
					},
				),
				func() any {
					return xaeModTypeExprP(alHead(args), typs, aliases, modmap, tpset)
				},
			)
		} else if alTruthy(xaeTypedVecHeadP(s)) {
			return alAnd((n == 1), func() any { return xaeVecLenOkP(alHead(args)) })
		} else if (alEqual(s, "list") || alEqual(s, "pvec") || alEqual(s, "?") || alEqual(s, "future")) {
			return alAnd(
				(n == 1),
				func() any {
					return xaeModTypeExprP(alHead(args), typs, aliases, modmap, tpset)
				},
			)
		} else if (alEqual(s, "map") || alEqual(s, "pair")) {
			return alAnd((n == 2), func() any { return xaeModTypeExprListP(args, typs, aliases, modmap, tpset) })
		} else if (alEqual(s, "values") || alEqual(s, "tuple")) {
			return alAnd((n >= 1), func() any { return xaeModTypeExprListP(args, typs, aliases, modmap, tpset) })
		} else if alEqual(s, "struct") {
			return alAnd(
				(n == 1),
				func() any {
					return xaeModTypeExprP(alHead(args), typs, aliases, modmap, tpset)
				},
			)
		} else if (alEqual(s, "fn") || alEqual(s, "function")) {
			return alAnd(
				alOr(
					(n == 2),
					func() any {
						return alAnd((n == 3), func() any { return xaeFnEffShapeP(nth(2, args)) })
					},
				),
				func() any {
					return alAnd(
						(xaeProperListLenLoop(alHead(args), 0) >= 0),
						func() any {
							return alAnd(
								xaeModTypeExprListP(alHead(args), typs, aliases, modmap, tpset),
								func() any {
									return xaeModTypeExprP(alHead(alTail(args)), typs, aliases, modmap, tpset)
								},
							)
						},
					)
				},
			)
		} else {
			ar := xaeModLookupTypeArity(rawS, typs, aliases, modmap)
			return alAnd(
				(!(ar == nil)),
				func() any {
					return alAnd(
						(ar > 0),
						func() any {
							return alAnd((n == ar), func() any { return xaeModTypeExprListP(args, typs, aliases, modmap, tpset) })
						},
					)
				},
			)
		}
	} else {
		return nil
	}
}

// Rewrites a function's -> return type and optional refinement predicate (binding result in scope). A compound head
// (an inline spec, `(? spec)`) heads no type application, so `(T pred)` with one and a predicate-shaped `pred` (a call
// form, never a quoted datum, or a `result` that no type parameter or 0-arity type hides) is a refinement whose head
// keeps the parameters and `result` in scope too, as the compiler's `xa-mod-rw-ret-sig` reads it: qualified with an
// empty scope, a parameter `lim` read by `-> ((i64 p (funcall lim p)) (< result 10))` became the module helper `m/lim`.
// A record return keeps that scope for its field specs (`xae-mod-rw-type-lex`), and so does a container return, whose
// element specs read `lim` in `-> (vec (i64 p (funcall lim p)))`; a container whose element types reach a spec
// (`xae-t12-mod-ctr-spec-p`) is that type even when the spec reads `result`: as a predicate, `(i64 p (> p (len result)))`
// had its binder `p` qualified like a module helper.
func xaeModRwRetSig(rawret any, lex any, env any) any {
	typs := xaeModAllTypesMap(env)
	aliases := alAt(env, 5)
	modmap := alAt(env, 6)
	tpset := xaeModEnvTpset(env)
	if (pairp(rawret) && (xaeProperListLenLoop(rawret, 0) == 2)) {
		t0 := alHead(rawret)
		p0 := alHead(alTail(rawret))
		resTp := alHas(tpset, "result")
		resTy := func() any {
			ar := xaeModLookupTypeArity("result", typs, aliases, modmap)
			return ((!(ar == nil)) && (ar == 0))
		}()
		t0NonAtomic := alAnd(
			symbolp(t0),
			func() any {
				return alAnd(
					(!(t0 == nil)),
					func() any {
						return func() any {
							ts := stringDowncase(alStr(t0))
							return alOr(
								alEqual(ts, "values"),
								func() any {
									return alOr(
										alEqual(ts, "fn"),
										func() any {
											return alOr(
												alEqual(ts, "function"),
												func() any {
													return alOr(
														alEqual(ts, "struct"),
														func() any {
															return alOr(
																alEqual(ts, "dyn"),
																func() any {
																	return alOr(
																		alEqual(ts, "?"),
																		func() any {
																			return alOr(alEqual(ts, "tuple"), func() any { return xaeT15RecordHeadP(ts) })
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
		hasRes := alAnd((!alTruthy(resTp)), func() any { return xaeRetMentionsResultP(p0) })
		if (pairp(t0) &&
			((pairp(p0) && (!alTruthy(xaeT12QuoteTypeP(p0)))) ||
				(alEq(p0, alSym("result")) && (!alTruthy(resTp)) && (!alTruthy(resTy))))) {
			return []any{
				xaeModRwTypeLex(t0, tpset, env, alPut(lex, "result", true)),
				xaeModRwExpr(p0, alPut(lex, "result", true), env),
			}
		} else if ((!alTruthy(resTp)) &&
			(!alTruthy(resTy)) &&
			(!alTruthy(t0NonAtomic)) &&
			alEq(p0, alSym("result"))) {
			return []any{xaeModRwType(t0, tpset, env), xaeModRwExpr(p0, alPut(lex, "result", true), env)}
		} else if (!pairp(p0)) {
			return xaeModRwType(rawret, tpset, env)
		} else if (symbolp(t0) && (!(t0 == nil))) {
			ts := stringDowncase(alStr(t0))
			if (alEqual(ts, "values") || alEqual(ts, "?") || alTruthy(xaeT15RecordHeadP(ts))) {
				return xaeModRwTypeLex(rawret, tpset, env, alPut(lex, "result", true))
			} else if (alEqual(ts, "fn") ||
				alEqual(ts, "function") ||
				alEqual(ts, "struct") ||
				alEqual(ts, "dyn") ||
				alEqual(ts, "tuple")) {
				return xaeModRwType(rawret, tpset, env)
			} else if (alEqual(ts, "list") ||
				alEqual(ts, "vec") ||
				alEqual(ts, "pvec") ||
				alEqual(ts, "!vec") ||
				alEqual(ts, "map") ||
				alEqual(ts, "!map") ||
				alEqual(ts, "pair") ||
				alEqual(ts, "future")) {
				if ((alTruthy(hasRes) || alTruthy(xaeRetPredHeadP(p0))) &&
					(!(alTruthy(xaeT12ModCtrSpecP(rawret, tpset, env))))) {
					return []any{xaeModRwType(t0, tpset, env), xaeModRwExpr(p0, alPut(lex, "result", true), env)}
				} else {
					return xaeModRwTypeLex(rawret, tpset, env, alPut(lex, "result", true))
				}
			} else {
				ar := xaeModLookupTypeArity(ts, typs, aliases, modmap)
				if ((!(ar == nil)) && (ar > 0)) {
					if ((ar == 1) &&
						(!alTruthy(hasRes)) &&
						alTruthy(xaeModTypeExprP(p0, typs, aliases, modmap, tpset))) {
						return xaeModRwType(rawret, tpset, env)
					} else if alTruthy(hasRes) {
						return []any{xaeModRwType(t0, tpset, env), xaeModRwExpr(p0, alPut(lex, "result", true), env)}
					} else {
						return xaeModRwType(rawret, tpset, env)
					}
				} else if alTruthy(xaeModTypeExprP(rawret, typs, aliases, modmap, tpset)) {
					return xaeModRwType(rawret, tpset, env)
				} else {
					return []any{xaeModRwType(t0, tpset, env), xaeModRwExpr(p0, alPut(lex, "result", true), env)}
				}
			}
		} else {
			return []any{xaeModRwType(t0, tpset, env), xaeModRwExpr(p0, alPut(lex, "result", true), env)}
		}
	} else {
		return xaeModRwTypeLex(rawret, tpset, env, alPut(lex, "result", true))
	}
}

// Rewrites leading requires/decreases/ensures contract clauses (binding result in ensures) followed by body forms.
func xaeModRwContractsBody(xs any, lex any, env any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		f := alHead(xs)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "ensures") {
				return xaeModRwContractsBody(
					alTail(xs),
					lex,
					env,
					alCons(alCons(alHead(f), xaeModRwExprs(alTail(f), alPut(lex, "result", true), env)), acc),
				)
			} else if (alEqual(hn, "requires") || alEqual(hn, "decreases")) {
				return xaeModRwContractsBody(
					alTail(xs),
					lex,
					env,
					alCons(alCons(alHead(f), xaeModRwExprs(alTail(f), lex, env)), acc),
				)
			} else {
				return append(reverse(acc), xaeModRwExprs(xs, lex, env))
			}
		} else {
			return append(reverse(acc), xaeModRwExprs(xs, lex, env))
		}
	}
}

// the same environment in macro-time mode: templates are qualified and flowing helpers are called through their copies
func xaeModEnvMt(env any) any {
	return []any{
		alAt(env, 0),
		alAt(env, 1),
		alAt(env, 2),
		alAt(env, 3),
		alAt(env, 4),
		alAt(env, 5),
		alAt(env, 6),
		true,
		alAt(env, 8),
		alAt(env, 9),
		alAt(env, 10),
		xaeModEnvTpset(env),
		alVecGetOr(env, 12, map[any]any{}),
	}
}

// names of the module's function definitions that some flowing position names (they get a macro-time copy)
func xaeMflCopyset(forms any, fv any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		return xaeMflCopyset(
			alTail(forms),
			fv,
			func() any {
				dnm := func() any {
					if (pairp(f) &&
						symbolp(alHead(f)) &&
						pairp(alTail(f)) &&
						pairp(alTail(alTail(f))) &&
						alTruthy(func() any {
							hn := stringDowncase(alStr(alHead(f)))
							return (alEqual(hn, "def") ||
								alEqual(hn, "defun") ||
								alEqual(hn, "def-") ||
								alEqual(hn, "defun-local"))
						}())) {
						return xaeDefHdrName(alHead(alTail(f)))
					} else {
						return nil
					}
				}()
				if ((!(dnm == nil)) && alHas(fv, stringDowncase(alStr(dnm)))) {
					return alPut(acc, stringDowncase(alStr(dnm)), true)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Rewrites a def/defun/def-/defun-local definition, qualifying its name, params, return sig, contracts, and body.
func xaeModRwDefForm(f any, env any) any {
	curmod := alAt(env, 0)
	hdr := alHead(alTail(f))
	hinfo := xaeParseFnHdr(hdr)
	fnm := alAt(hinfo, 0)
	tpset := alAt(hinfo, 2)
	nfnm := func() any { if (curmod == nil) { return fnm }; return alSym(alCat(curmod, "/", stringDowncase(alStr(fnm)))) }()
	nhdr := func() any { if pairp(hdr) { return alCons(nfnm, alTail(xaeModRwDefHdrCons(hdr, env))) }; return nfnm }()
	env1 := xaeModEnvWithTpset(env, tpset)
	pr := xaeModRwParams(nth(2, f), map[any]any{}, env1)
	nparams := alHead(pr)
	lex0 := alTail(pr)
	after := alTail(alTail(alTail(f)))
	hasret := (pairp(after) && symbolp(alHead(after)) && alEqual(stringDowncase(alStr(alHead(after))), "->"))
	nret := func() any { if alTruthy(hasret) { return xaeModRwRetSig(alHead(alTail(after)), lex0, env1) }; return nil }()
	after1 := func() any { if alTruthy(hasret) { return alTail(alTail(after)) }; return after }()
	hascap := alAnd(
		pairp(after1),
		func() any {
			return alAnd(
				pairp(alTail(after1)),
				func() any {
					return alOr(
						xaeSymBangP(alHead(after1)),
						func() any {
							return alAnd(pairp(alHead(after1)), func() any { return xaeSymBangP(alHead(alHead(after1))) })
						},
					)
				},
			)
		},
	)
	rawcap := func() any { if alTruthy(hascap) { return alHead(after1) }; return nil }()
	rem := func() any { if alTruthy(hascap) { return alTail(after1) }; return after1 }()
	nbody := xaeModRwContractsBody(rem, lex0, env1, nil)
	withcap := func() any { if alTruthy(hascap) { return alCons(rawcap, nbody) }; return nbody }()
	nrest := func() any { if alTruthy(hasret) { return alCons(alSym("->"), alCons(nret, withcap)) }; return withcap }()
	return alCons(alHead(f), alCons(nhdr, alCons(nparams, nrest)))
}

// Rewrites field type annotations inside a module struct or ADT variant declaration, keeping extra spec elements and an
// improper tail verbatim so the expanded declaration is still rejected exactly as it would be at top level.
func xaeModRwStructFields(fields any, tpset any, env any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else if (!pairp(fields)) {
		return xaeRevOnto(acc, fields)
	} else {
		sp := alHead(fields)
		if (pairp(sp) && pairp(alTail(sp))) {
			return xaeModRwStructFields(
				alTail(fields),
				tpset,
				env,
				alCons(alCons(alHead(sp), alCons(xaeModRwTypeLex(alHead(alTail(sp)), tpset, env, xaeT12FieldLex(sp)), xaeT12ModRwFieldTail(sp, env))), acc),
			)
		} else {
			return xaeModRwStructFields(alTail(fields), tpset, env, alCons(sp, acc))
		}
	}
}

// Prepends the reversed accumulator onto tail (restoring source order before an improper tail).
func xaeRevOnto(acc any, tail any) any {
	if pairp(acc) {
		return xaeRevOnto(alTail(acc), alCons(alHead(acc), tail))
	} else {
		return tail
	}
}

// Auto-promotes bare-symbol field specs naming a 0-arity module/imported/outer type, in-scope value generic
// type parameter, or nullary builtin value type to `(<low> <Type>)` before module qualification, preserving
// improper tails verbatim so malformed field lists stay rejected.
func xaeModPromoteFields(fields any, typs any, tpset any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else if (!pairp(fields)) {
		return xaeRevOnto(acc, fields)
	} else {
		sp := alHead(fields)
		bare := (symbolp(sp) && (!(sp == nil)) && (!(alEq(sp, true))))
		if (bare == nil) {
			return xaeModPromoteFields(alTail(fields), typs, tpset, alCons(sp, acc))
		} else {
			fnm := stringDowncase(alStr(sp))
			ar := alGet(typs, fnm)
			prom := func() any {
				if numberp(ar) {
					return (ar == 0)
				} else if (alHas(tpset, fnm) && (alLen(fnm) > 0) && (!(alAt(fnm, 0) == 33))) {
					return true
				} else {
					return xaePromotableBuiltinP(sp)
				}
			}()
			return xaeModPromoteFields(
				alTail(fields),
				typs,
				tpset,
				alCons(func() any { if alTruthy(prom) { return []any{alSym(fnm), sp} }; return sp }(), acc),
			)
		}
	}
}

// Rewrites ADT variant constructors and field types, auto-promoting bare 0-arity type fields before qualifying
// variant names and field types, and keeping malformed variants and improper tails verbatim.
func xaeModRwDataVars(vars any, curmod any, typs any, tpset any, env any, acc any) any {
	if (vars == nil) {
		return reverse(acc)
	} else if (!pairp(vars)) {
		return xaeRevOnto(acc, vars)
	} else {
		v := alHead(vars)
		if symbolp(v) {
			vn := stringDowncase(alStr(v))
			nv := func() any { if (curmod == nil) { return v }; return alSym(alCat(curmod, "/", vn)) }()
			return xaeModRwDataVars(alTail(vars), curmod, typs, tpset, env, alCons(nv, acc))
		} else if pairp(v) {
			vn := stringDowncase(alStr(alHead(v)))
			nv := func() any { if (curmod == nil) { return alHead(v) }; return alSym(alCat(curmod, "/", vn)) }()
			fspecs := xaeModPromoteFields(alTail(v), typs, tpset, nil)
			rfs := xaeModRwStructFields(fspecs, tpset, env, nil)
			return xaeModRwDataVars(alTail(vars), curmod, typs, tpset, env, alCons(alCons(nv, rfs), acc))
		} else {
			return xaeModRwDataVars(alTail(vars), curmod, typs, tpset, env, alCons(v, acc))
		}
	}
}

// Qualifies a bare or generic struct/data header type name with the enclosing module prefix.
func xaeModRwTopHdr(hdr any, curmod any) any {
	if (curmod == nil) {
		return hdr
	} else if symbolp(hdr) {
		return alSym(alCat(curmod, "/", stringDowncase(alStr(hdr))))
	} else {
		return alCons(alSym(alCat(curmod, "/", stringDowncase(alStr(alHead(hdr))))), alTail(hdr))
	}
}

// the macro-time copy of a flowing helper definition: same source, qualified templates, copy-calling, fresh name
func xaeModRwDefCopy(f any, env any) any {
	curmod := alAt(env, 0)
	hdr := alHead(alTail(f))
	fnm := xaeDefHdrName(hdr)
	lowfn := func() any { if (fnm == nil) { return "" }; return stringDowncase(alStr(fnm)) }()
	if ((!(curmod == nil)) && (!(fnm == nil)) && (alLen(env) > 10) && alHas(alAt(env, 10), lowfn)) {
		mhsym := alSym(alCat("__xa_mh_", lowfn))
		mhhdr := func() any { if pairp(hdr) { return alCons(mhsym, alTail(hdr)) }; return mhsym }()
		cf := xaeModRwDefForm(alCons(alHead(f), alCons(mhhdr, alTail(alTail(f)))), xaeModEnvMt(env))
		return alCons(alSym("defun-local"), alTail(cf))
	} else {
		return nil
	}
}

// Qualifies a trait binder or a method of the named trait under the declaring module.
// Rejects a source slash rather than letting a binder claim another module's name.
// local
func xaeModQualifyTraitBinder(s AlSym, curmod any, tdisp any) AlSym {
	nm := stringDowncase(alStr(s))
	if (stringFind(nm, "/", 0) >= 0) {
		return xaeRaise(func() any { if (tdisp == nil) { return alCat("Trait error: invalid trait name ", nm) }; return alCat("Trait error: invalid method name ", nm, " in trait ", tdisp) }())
	} else if (curmod == nil) {
		return alSym(nm)
	} else {
		return alSym(alCat(curmod, "/", nm))
	}
}

// Qualifies the `requires` / `ensures` / `decreases` clauses of a trait method signature (no body follows them,
// so unlike a function's contracts every remaining clause is one).
func xaeModRwTraitCtrs(cs any, lex any, env any, acc any) any {
	if (!pairp(cs)) {
		return reverse(acc)
	} else {
		c := alHead(cs)
		if (pairp(c) && symbolp(alHead(c)) && alTruthy(xaeProperListP(c))) {
			elex := func() any { if alEqual(stringDowncase(alStr(alHead(c))), "ensures") { return alPut(lex, "result", true) }; return lex }()
			return xaeModRwTraitCtrs(
				alTail(cs),
				lex,
				env,
				alCons(alCons(alHead(c), xaeModRwExprs(alTail(c), elex, env)), acc),
			)
		} else {
			return xaeModRwTraitCtrs(alTail(cs), lex, env, alCons(c, acc))
		}
	}
}

// Qualifies the `-> R [!eff] [contracts ...]` tail of one trait method signature, leaving a malformed tail for
// the trait validator to report. The return goes through `xae-mod-rw-ret-sig`, as an impl method's does (`tpset` rides
// on the env): read as a plain type, a `-> (i64 (pos-p result))` return left `pos-p` bare while the impl's became
// `m/pos-p`, and every impl was rejected for returning a different type.
func xaeModRwTraitMsig(rest any, lex any, tpset any, env any) any {
	if (!(pairp(rest) &&
		symbolp(alHead(rest)) &&
		(!(alHead(rest) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(rest))), "->") &&
		pairp(alTail(rest)))) {
		return rest
	} else {
		nret := xaeModRwRetSig(alHead(alTail(rest)), lex, xaeModEnvWithTpset(env, tpset))
		tail := alTail(alTail(rest))
		has := alAnd(pairp(tail), func() any { return xaeTraitCapFormP(alHead(tail)) })
		ctrs := xaeModRwTraitCtrs(
			func() any { if alTruthy(has) { return alTail(tail) }; return tail }(),
			lex,
			env,
			nil,
		)
		wcap := func() any { if alTruthy(has) { return alCons(alHead(tail), ctrs) }; return ctrs }()
		return alCons(alHead(rest), alCons(nret, wcap))
	}
}

// Qualifies one `(m ((x a) ...) -> R ...)` trait method declaration: its name becomes a member of the enclosing
// module and every type and contract expression is resolved in the module's scope. A default `(def m ...)` method
// is qualified like an impl method, with the trait's type parameter kept unqualified.
func xaeModRwTraitMethod(m any, curmod any, tpset any, env any, tdisp string) any {
	if alTruthy(xaeT15AssocFormP(m)) {
		return xaeT15ModRwAssocDecl(m, curmod, env, tdisp)
	} else if (pairp(m) && alTruthy(xaeImplDefHeadP(alHead(m)))) {
		return xaeModRwImplMethod(m, curmod, xaeModEnvWithTpset(env, tpset), tdisp)
	} else if (!(pairp(m) &&
		symbolp(alHead(m)) &&
		(!(alHead(m) == nil)) &&
		alTruthy(xaeProperListP(m)) &&
		pairp(alTail(m)))) {
		return m
	} else {
		nm := xaeModQualifyTraitBinder(alHead(m), curmod, tdisp)
		env1 := xaeModEnvWithTpset(env, tpset)
		pr := xaeModRwParams(alHead(alTail(m)), map[any]any{}, env1)
		nsig := xaeModRwTraitMsig(alTail(alTail(m)), alTail(pr), tpset, env1)
		return alCons(nm, alCons(alHead(pr), nsig))
	}
}

// Resolves the trait names of a `:super` spec (one `(Eq a)` entry or a list of them) in the module's scope.
func xaeModRwSuperSpec(spec any, env any) any {
	if (pairp(spec) && symbolp(alHead(spec)) && (!(alHead(spec) == nil))) {
		return alCons(xaeModRwSym(alHead(spec), map[any]any{}, nil, env), alTail(spec))
	} else if (pairp(spec) && alTruthy(xaeProperListP(spec))) {
		return xaeModRwSuperList(spec, env, nil)
	} else {
		return spec
	}
}

// Resolves each entry of a supertrait list.
func xaeModRwSuperList(es any, env any, acc any) any {
	if (!pairp(es)) {
		return reverse(acc)
	} else {
		return xaeModRwSuperList(
			alTail(es),
			env,
			alCons(func() any { if (pairp(alHead(es)) && symbolp(alHead(alHead(es))) && (!(alHead(alHead(es)) == nil))) { return alCons(xaeModRwSym(alHead(alHead(es)), map[any]any{}, nil, env), alTail(alHead(es))) }; return alHead(es) }(), acc),
		)
	}
}

// Qualifies every method declaration of one trait.
func xaeModRwTraitMethods(ms any, curmod any, tpset any, env any, tdisp string, acc any) any {
	if (!pairp(ms)) {
		return reverse(acc)
	} else {
		return xaeModRwTraitMethods(
			alTail(ms),
			curmod,
			tpset,
			env,
			tdisp,
			alCons(xaeModRwTraitMethod(alHead(ms), curmod, tpset, env, tdisp), acc),
		)
	}
}

// Qualifies a `(trait (Name a) ...)` declaration written inside `(module m ...)`: the trait becomes `m/Name`
// and each method `m/<method>`, the names an importer of `m` reaches them by, so a trait is exported, kept
// private and aliased exactly as a struct or a function of the same module is.
func xaeModRwTraitForm(f any, env any) any {
	curmod := alAt(env, 0)
	hdr := func() any { if pairp(alTail(f)) { return alHead(alTail(f)) }; return nil }()
	if (!(alTruthy(xaeProperListP(f)) &&
		pairp(hdr) &&
		alTruthy(xaeProperListP(hdr)) &&
		symbolp(alHead(hdr)) &&
		(!(alHead(hdr) == nil)))) {
		return xaeRaise("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...)")
	} else {
		tdisp := stringDowncase(alStr(alHead(hdr)))
		nname := xaeModQualifyTraitBinder(alHead(hdr), curmod, nil)
		tpset := xaeModTpSet(alTail(hdr), map[any]any{})
		body := alTail(alTail(f))
		sup := alAnd(
			pairp(body),
			func() any {
				return alAnd(xaeSuperKwP(alHead(body)), func() any { return pairp(alTail(body)) })
			},
		)
		nsup := func() any { if alTruthy(sup) { return []any{alHead(body), xaeModRwSuperSpec(alHead(alTail(body)), env)} }; return nil }()
		nms := xaeModRwTraitMethods(
			func() any { if alTruthy(sup) { return alTail(alTail(body)) }; return body }(),
			curmod,
			tpset,
			env,
			tdisp,
			nil,
		)
		return alCons(alHead(f), alCons(alCons(nname, alTail(hdr)), append(nsup, nms)))
	}
}

// Collects the type-parameter names of a `(Name a)` trait header, so the trait's own type parameter stays
// unqualified in every method signature.
func xaeModTpSet(ps any, acc XaeStrSet) XaeStrSet {
	if (!pairp(ps)) {
		return acc
	} else {
		return xaeModTpSet(
			alTail(ps),
			func() any { if (symbolp(alHead(ps)) && (!(alHead(ps) == nil))) { return alPut(acc, stringDowncase(alStr(alHead(ps))), true) }; return acc }(),
		)
	}
}

// Qualifies one `(def method ((x T) ...) -> R body)` of an impl block: the method name is qualified by the
// module writing the impl, and its signature, contracts and body are resolved in that module's scope.
func xaeModRwImplMethod(d any, curmod any, env any, tdisp string) any {
	if alTruthy(xaeT15AssocFormP(d)) {
		return xaeT15ModRwAssocBind(d, env)
	} else if (!(pairp(d) &&
		symbolp(alHead(d)) &&
		alTruthy(xaeProperListP(d)) &&
		alTruthy(xaeImplDefHeadP(alHead(d))) &&
		pairp(alTail(d)) &&
		symbolp(alHead(alTail(d))) &&
		(!(alHead(alTail(d)) == nil)) &&
		pairp(alTail(alTail(d))))) {
		return d
	} else {
		nm := xaeModQualifyTraitBinder(alHead(alTail(d)), curmod, tdisp)
		pr := xaeModRwParams(nth(2, d), map[any]any{}, env)
		lex := alTail(pr)
		after := alTail(alTail(alTail(d)))
		hasret := (pairp(after) &&
			symbolp(alHead(after)) &&
			(!(alHead(after) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(after))), "->"))
		nret := func() any { if alTruthy(hasret) { return xaeModRwRetSig(alHead(alTail(after)), lex, env) }; return nil }()
		after1 := func() any { if alTruthy(hasret) { return alTail(alTail(after)) }; return after }()
		hascap := alAnd(
			pairp(after1),
			func() any {
				return alAnd(pairp(alTail(after1)), func() any { return xaeTraitCapFormP(alHead(after1)) })
			},
		)
		rawcap := func() any { if alTruthy(hascap) { return alHead(after1) }; return nil }()
		rem := func() any { if alTruthy(hascap) { return alTail(after1) }; return after1 }()
		nbody := xaeModRwContractsBody(rem, lex, env, nil)
		withcap := func() any { if alTruthy(hascap) { return alCons(rawcap, nbody) }; return nbody }()
		nrest := func() any { if alTruthy(hasret) { return alCons(alSym("->"), alCons(nret, withcap)) }; return withcap }()
		return alCons(alHead(d), alCons(nm, alCons(alHead(pr), nrest)))
	}
}

// Qualifies every method of one impl block.
func xaeModRwImplMethods(ds any, curmod any, env any, tdisp string, acc any) any {
	if (!pairp(ds)) {
		return reverse(acc)
	} else {
		return xaeModRwImplMethods(
			alTail(ds),
			curmod,
			env,
			tdisp,
			alCons(xaeModRwImplMethod(alHead(ds), curmod, env, tdisp), acc),
		)
	}
}

// Qualifies an `(impl (Trait Type) ...)` declaration: the trait name resolves through the module's own
// declarations and imports to the one canonical identity `m/Trait` (rejecting a trait module `m` keeps
// private), and the target type through the same type scope every signature uses, so one `(trait, type)` pair
// names one impl across the whole program wherever either side was declared.
func xaeModRwImplForm(f any, env any) any {
	if alTruthy(xaeImplParFormP(alTail(f))) {
		return xaeModRwImplParForm(f, env)
	} else {
		return xaeModRwImplPlainForm(f, env)
	}
}

// Type-parameter names of a parameterized impl's `(a (b Ord) ...)` list.
func xaeModCsTpSet(cs any, acc XaeStrSet) XaeStrSet {
	if (!pairp(cs)) {
		return acc
	} else if (symbolp(alHead(cs)) &&
		(!(alHead(cs) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(cs))), ":where")) {
		return acc
	} else {
		return xaeModCsTpSet(
			alTail(cs),
			func() any {
				if (symbolp(alHead(cs)) && (!(alHead(cs) == nil))) {
					return alPut(acc, stringDowncase(alStr(alHead(cs))), true)
				} else if (pairp(alHead(cs)) && symbolp(alHead(alHead(cs))) && (!(alHead(alHead(cs)) == nil))) {
					return alPut(acc, stringDowncase(alStr(alHead(alHead(cs)))), true)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Qualifies a parameterized `(impl ((a Ord) ...) (Trait (Ctor a ...)) defs ...)`: constraint and trait names resolve
// in the module's scope, the target and method signatures keep the impl's type parameters unqualified.
func xaeModRwImplParForm(f any, env any) any {
	curmod := alAt(env, 0)
	cs := alHead(alTail(f))
	h := nth(2, f)
	tdisp := stringDowncase(alStr(alHead(h)))
	tpset := xaeModCsTpSet(cs, map[any]any{})
	env1 := xaeModEnvWithTpset(env, tpset)
	ncs := xaeModRwHdrTcons(cs, env, nil)
	ntr := xaeModRwSym(alHead(h), map[any]any{}, nil, env)
	ntys := xaeModRwTypeList(alTail(h), tpset, env1, nil)
	nds := xaeModRwImplMethods(alTail(alTail(alTail(f))), curmod, env1, tdisp, nil)
	return alCons(alHead(f), alCons(ncs, alCons(alCons(ntr, ntys), nds)))
}

// Qualifies a plain `(impl (Trait Type ...) defs ...)` (see xae-mod-rw-impl-form).
func xaeModRwImplPlainForm(f any, env any) any {
	curmod := alAt(env, 0)
	hdr := func() any { if pairp(alTail(f)) { return alHead(alTail(f)) }; return nil }()
	if (!(alTruthy(xaeProperListP(f)) &&
		pairp(hdr) &&
		(xaeProperListLenLoop(hdr, 0) >= 2) &&
		symbolp(alHead(hdr)) &&
		(!(alHead(hdr) == nil)))) {
		return xaeRaise("Impl error: expected (impl (Trait Type) (def method ((x Type) ...) -> R body ...) ...)")
	} else {
		tdisp := stringDowncase(alStr(alHead(hdr)))
		ntr := xaeModRwSym(alHead(hdr), map[any]any{}, nil, env)
		ntys := xaeModRwTypeList(alTail(hdr), map[any]any{}, env, nil)
		nds := xaeModRwImplMethods(alTail(alTail(f)), curmod, env, tdisp, nil)
		return alCons(alHead(f), alCons(alCons(ntr, ntys), nds))
	}
}

// Resolves the trait names of one `(a Ord ...)` constrained type parameter of a def header in the module's
// scope, so a generic constrained by a module trait names the one canonical trait `m/Ord`.
func xaeModRwHdrTnames(ts any, env any, acc any) any {
	if (ts == nil) {
		return reverse(acc)
	} else if (!pairp(ts)) {
		return xaeRevOnto(acc, ts)
	} else {
		return xaeModRwHdrTnames(
			alTail(ts),
			env,
			alCons(func() any { if (symbolp(alHead(ts)) && (!(alHead(ts) == nil))) { return xaeModRwSym(alHead(ts), map[any]any{}, nil, env) }; return alHead(ts) }(), acc),
		)
	}
}

// Resolves the trait constraints of one header type parameter, leaving a plain or malformed one untouched.
func xaeModRwHdrTcon(p any, env any) any {
	if (pairp(p) &&
		alTruthy(xaeProperListP(p)) &&
		symbolp(alHead(p)) &&
		(!(alHead(p) == nil)) &&
		pairp(alTail(p))) {
		return alCons(alHead(p), xaeModRwHdrTnames(alTail(p), env, nil))
	} else {
		return p
	}
}

// Resolves every trait constraint of a `(f (a Ord) !e)` generic header; a plain `f` header has none.
func xaeModRwHdrTcons(ps any, env any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if (!pairp(ps)) {
		return xaeRevOnto(acc, ps)
	} else if (symbolp(alHead(ps)) &&
		(!(alHead(ps) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(ps))), ":where")) {
		return append(reverse(acc), alCons(alHead(ps), xaeT15ModRwWhereList(alTail(ps), env, nil)))
	} else {
		return xaeModRwHdrTcons(alTail(ps), env, alCons(xaeModRwHdrTcon(alHead(ps), env), acc))
	}
}

// Resolves the trait constraints of a definition header before it is qualified.
func xaeModRwDefHdrCons(hdr any, env any) any {
	if (pairp(hdr) && alTruthy(xaeProperListP(hdr)) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) {
		return alCons(alHead(hdr), xaeModRwHdrTcons(alTail(hdr), env, nil))
	} else {
		return hdr
	}
}

// Flattens modules and imports into top-level qualified forms, returning `(rewritten-forms . top-unqual)` so trait
// checks can reject unqualified top-level imports colliding with trait methods (including macro-generated traits).
func xaeModRwTopListU(outerTypes any, forms any, env any, stk any, acc any) any {
	if (forms == nil) {
		if (stk == nil) {
			return alCons(reverse(acc), alAt(env, 4))
		} else {
			top := alHead(stk)
			return xaeModRwTopListU(outerTypes, alTail(top), alHead(top), alTail(stk), acc)
		}
	} else {
		f := alHead(forms)
		curmod := alAt(env, 0)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "module") {
				mname := stringDowncase(alStr(alHead(alTail(f))))
				mrec := alGet(alAt(env, 6), mname)
				mfl := xaeMflModule(alTail(alTail(f)))
				menv := []any{
					mname,
					alAt(mrec, 1),
					alAt(mrec, 2),
					alAt(mrec, 3),
					map[any]any{},
					map[any]any{},
					alAt(env, 6),
					nil,
					alTail(mfl),
					alHead(mfl),
					func() any { if (alLen(alHead(mfl)) == 0) { return map[any]any{} }; return xaeMflCopyset(alTail(alTail(f)), alHead(mfl), map[any]any{}) }(),
					map[any]any{},
					outerTypes,
				}
				return xaeModRwTopListU(
					outerTypes,
					alTail(alTail(f)),
					menv,
					alCons(alCons(env, alTail(forms)), stk),
					acc,
				)
			} else if alEqual(hn, "import") {
				res := xaeModProcessImport(f, curmod, alAt(env, 1), alAt(env, 4), alAt(env, 5), alAt(env, 6))
				nenv := []any{
					curmod,
					alAt(env, 1),
					alAt(env, 2),
					alAt(env, 3),
					alHead(res),
					alTail(res),
					alAt(env, 6),
					nil,
					alAt(env, 8),
					alAt(env, 9),
					alAt(env, 10),
					alVecGetOr(env, 11, map[any]any{}),
					alVecGetOr(env, 12, map[any]any{}),
				}
				return xaeModRwTopListU(outerTypes, alTail(forms), nenv, stk, acc)
			} else if alEqual(hn, "export") {
				if (curmod == nil) {
					return xaeModRwTopListU(outerTypes, alTail(forms), env, stk, alCons(f, acc))
				} else {
					return xaeModRwTopListU(outerTypes, alTail(forms), env, stk, acc)
				}
			} else if (alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "defun-local")) {
				cp := xaeModRwDefCopy(f, env)
				return xaeModRwTopListU(
					outerTypes,
					alTail(forms),
					env,
					stk,
					func() any { if (cp == nil) { return alCons(xaeModRwDefForm(f, env), acc) }; return alCons(cp, alCons(xaeModRwDefForm(f, env), acc)) }(),
				)
			} else if alEqual(hn, "defmacro") {
				if ((!alTruthy(xaeProperListP(f))) ||
					(xaeProperListLenLoop(f, 0) < 4) ||
					(!symbolp(alHead(alTail(f))))) {
					return xaeRaise("Malformed defmacro")
				} else {
					fnm := alHead(alTail(f))
					nfnm := func() any { if (curmod == nil) { return fnm }; return alSym(alCat(curmod, "/", stringDowncase(alStr(fnm)))) }()
					ps := nth(2, f)
					mlex := xaeMacBindPs(ps, map[any]any{})
					menv2 := func() any { if ((curmod == nil) && (alLen(alAt(env, 4)) == 0) && (alLen(alAt(env, 5)) == 0)) { return env }; return xaeModEnvMt(env) }()
					nbody := xaeModRwExprs(alTail(alTail(alTail(f))), mlex, menv2)
					return xaeModRwTopListU(
						outerTypes,
						alTail(forms),
						env,
						stk,
						alCons(alCons(alSym("defmacro"), alCons(nfnm, alCons(ps, nbody))), acc),
					)
				}
			} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
				hinfo := xaeParseTypeHdr(alHead(alTail(f)), "Struct error")
				_pchk := func() any { if alTruthy(xaeProperListP(f)) { return true }; return xaeRaise("Struct error: malformed struct form") }()
				tpset := xaeTparamSet(alAt(hinfo, 2), map[any]any{})
				typs := mapMerge(outerTypes, xaeModAllTypesMap(env))
				fields0 := xaeModRawStructFields(alTail(alTail(f)), tpset, typs)
				fields := xaeModPromoteFields(fields0, typs, tpset, nil)
				qname := func() any { if (curmod == nil) { return alAt(hinfo, 0) }; return alCat(curmod, "/", alAt(hinfo, 0)) }()
				_fchk := xaeValidateFields(fields, "Struct error", qname, map[any]any{})
				nhdr := xaeModRwTopHdr(alHead(alTail(f)), curmod)
				nfs := xaeModRwStructFields(fields, tpset, env, nil)
				return xaeModRwTopListU(
					outerTypes,
					alTail(forms),
					env,
					stk,
					alCons(alCons(alHead(f), alCons(nhdr, nfs)), acc),
				)
			} else if alEqual(hn, "data") {
				hinfo := xaeParseTypeHdr(alHead(alTail(f)), "Data error")
				tpset := xaeTparamSet(alAt(hinfo, 2), map[any]any{})
				typs := mapMerge(outerTypes, xaeModAllTypesMap(env))
				nhdr := xaeModRwTopHdr(alHead(alTail(f)), curmod)
				nvs := xaeModRwDataVars(alTail(alTail(f)), curmod, typs, tpset, env, nil)
				return xaeModRwTopListU(
					outerTypes,
					alTail(forms),
					env,
					stk,
					alCons(alCons(alSym("data"), alCons(nhdr, nvs)), acc),
				)
			} else if alEqual(hn, "type") {
				if (!(xaeProperListLenLoop(f, 0) == 3)) {
					return xaeRaise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))")
				} else {
					hinfo := xaeParseTypeAliasHdr(alHead(alTail(f)))
					tpset := xaeTparamSet(alAt(hinfo, 2), map[any]any{})
					nhdr := xaeModRwTopHdr(alHead(alTail(f)), curmod)
					nrhs := xaeModRwType(nth(2, f), tpset, env)
					return xaeModRwTopListU(
						outerTypes,
						alTail(forms),
						env,
						stk,
						alCons([]any{alSym("type"), nhdr, nrhs}, acc),
					)
				}
			} else if alEqual(hn, "defvar") {
				return xaeRaise("Pure error: Alien is strictly pure; defvar is not supported")
			} else if alEqual(hn, "trait") {
				rw := xaeModRwTraitForm(f, env)
				outf := func() any { if (curmod == nil) { return rw }; return []any{alSym("__xa_mod_top"), curmod, rw} }()
				return xaeModRwTopListU(outerTypes, alTail(forms), env, stk, alCons(outf, acc))
			} else if alEqual(hn, "impl") {
				rw := xaeModRwImplForm(f, env)
				outf := func() any { if (curmod == nil) { return rw }; return []any{alSym("__xa_mod_top"), curmod, rw} }()
				return xaeModRwTopListU(outerTypes, alTail(forms), env, stk, alCons(outf, acc))
			} else {
				rw := xaeModRwExpr(f, map[any]any{}, env)
				outf := func() any { if (curmod == nil) { return rw }; return []any{alSym("__xa_mod_top"), curmod, rw} }()
				return xaeModRwTopListU(outerTypes, alTail(forms), env, stk, alCons(outf, acc))
			}
		} else {
			rw := xaeModRwExpr(f, map[any]any{}, env)
			outf := func() any { if (curmod == nil) { return rw }; return []any{alSym("__xa_mod_top"), curmod, rw} }()
			return xaeModRwTopListU(outerTypes, alTail(forms), env, stk, alCons(outf, acc))
		}
	}
}

// Increments an authorization count for one legitimate module-flattened qualified declaration.
func xaeModAcInc(k string, acc XaeStrIntMap) XaeStrIntMap {
	return alNarrow[XaeStrIntMap](alPut(acc, k, alWrap((alMapGetOr(acc, k, 0) + 1))))
}

// Consumes one authorization count for a qualified declaration, returning `(ok . updated-counts)`.
func xaeModAcConsume(k string, acc XaeStrIntMap) any {
	n := alMapGetOr(acc, k, 0)
	if (n > 0) {
		return alCons(true, alPut(acc, k, alWrap((n - 1))))
	} else {
		return alCons(nil, acc)
	}
}

// Tallies legitimate module-qualified defs, macros, structs, ADTs, type aliases, traits (`trt:<name>`) and impls
// (`imp:<module>`, one per impl block a module writes, which flattening wraps in `__xa_mod_top`) emitted by module
// flattening so post-macro enforcement blocks forged `/` declarations.
func xaeModBuildAuthcounts(forms []any, acc XaeStrIntMap) XaeStrIntMap {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "trait") || alEqual(hn, "impl") || alEqual(hn, "__xa_mod_top")) {
				return xaeModBuildAuthcounts(alTail(forms), xaeModAcDecl(xaeUnwrapModTop(f), acc))
			} else if ((alEqual(hn, "def") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun-local")) &&
				(!alTruthy(xaeMhCopyFormP(f))) &&
				(!(xaeDefHdrName(alHead(alTail(f))) == nil))) {
				low := stringDowncase(alStr(xaeDefHdrName(alHead(alTail(f)))))
				return xaeModBuildAuthcounts(
					alTail(forms),
					func() any { if (stringFind(low, "/", 0) >= 0) { return xaeModAcInc(alCat("fn:", low), acc) }; return acc }(),
				)
			} else if (alEqual(hn, "defmacro") && symbolp(alHead(alTail(f))) && (!(alHead(alTail(f)) == nil))) {
				low := stringDowncase(alStr(alHead(alTail(f))))
				return xaeModBuildAuthcounts(
					alTail(forms),
					func() any { if (stringFind(low, "/", 0) >= 0) { return xaeModAcInc(alCat("mac:", low), acc) }; return acc }(),
				)
			} else if ((alEqual(hn, "struct") ||
					alEqual(hn, "defstruct") ||
					alEqual(hn, "data") ||
					alEqual(hn, "type")) &&
				(!(xaeDefHdrName(alHead(alTail(f))) == nil))) {
				low := stringDowncase(alStr(xaeDefHdrName(alHead(alTail(f)))))
				return xaeModBuildAuthcounts(
					alTail(forms),
					func() any { if (stringFind(low, "/", 0) >= 0) { return xaeModAcInc(alCat("typ:", low), acc) }; return acc }(),
				)
			} else {
				return xaeModBuildAuthcounts(alTail(forms), acc)
			}
		} else {
			return xaeModBuildAuthcounts(alTail(forms), acc)
		}
	}
}

// Rejects definitions emitted inside `__xa_mod_top` whose names contain `/` (forged cross-module definitions): the
// definition or type name, the variant and field names a declaration derives definitions from
// (`xae-mod-chk-mtop-members`) and an `extern-c` binding. Module flattening wraps a module's own trait and impl
// declarations, so those are authorized by `xae-mod-decl-auth` instead.
func xaeModChkMtopInnerDef(inner any) bool {
	if (pairp(inner) && symbolp(alHead(inner)) && pairp(alTail(inner))) {
		hn := stringDowncase(alStr(alHead(inner)))
		if (alEqual(hn, "def") ||
			alEqual(hn, "defun") ||
			alEqual(hn, "def-") ||
			alEqual(hn, "defun-local") ||
			alEqual(hn, "defmacro") ||
			alEqual(hn, "struct") ||
			alEqual(hn, "defstruct") ||
			alEqual(hn, "data") ||
			alEqual(hn, "type")) {
			nm0 := xaeDefHdrName(alHead(alTail(inner)))
			if ((!(nm0 == nil)) && (stringFind(stringDowncase(alStr(nm0)), "/", 0) >= 0)) {
				return xaeRaise(alCat("Module error: identifier cannot contain '/': ", alStr(nm0)))
			} else {
				return xaeModChkMtopMembers(hn, inner)
			}
		} else if alEqual(hn, "extern-c") {
			return xaeModChkNamesOwn(xaeModDeclNames(hn, inner), nil)
		} else {
			return true
		}
	} else {
		return true
	}
}

// The `xae-mod-chk-decl-members` check of a macro-generated declaration `f` (head `hn`, unqualified type) over the
// member names that are names under every struct reading (`xae-mod-gen-sure-fields`; xa-mod-chk-mtop-members).
func xaeModChkMtopMembers(hn string, f any) bool {
	if alEqual(hn, "data") {
		return xaeModChkVariantMembers(alTail(alTail(f)), "")
	} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
		return xaeModChkNoSlashNames(xaeModGenSureFields(alTail(alTail(f))))
	} else {
		return true
	}
}

// The lowercase names declaration `f` (head `hn`) binds globally, in order (xa-mod-decl-names): a trait's name (`""`
// when its header is malformed) and then its members, an impl's methods, or an `extern-c` binding.
func xaeModDeclNames(hn string, f any) []string {
	a1 := func() any { if pairp(alTail(f)) { return alHead(alTail(f)) }; return nil }()
	if alEqual(hn, "trait") {
		return alCons(func() any { if (pairp(a1) && symbolp(alHead(a1)) && (!(alHead(a1) == nil))) { return stringDowncase(alStr(alHead(a1))) }; return "" }(), reverse(
			xaeModTraitMembers(
				func() any { if pairp(alTail(f)) { return alTail(alTail(f)) }; return nil }(),
				nil,
			),
		))
	} else if alEqual(hn, "impl") {
		return reverse(xaeModImplMembers(alTail(f), nil))
	} else if (symbolp(a1) && (!(a1 == nil))) {
		return []any{stringDowncase(alStr(a1))}
	} else {
		return nil
	}
}

// The lowercase member names trait body `ms` binds, onto `acc` (reversed): each required method `(m ...)`, default
// method (`xae-impl-def-head-p`, as module flattening reads it) and associated type `(:type Name ...)`; the `:super`
// clause names other traits and is skipped (xa-mod-trait-members).
func xaeModTraitMembers(ms any, acc []string) []string {
	if (!pairp(ms)) {
		return acc
	} else if (alTruthy(xaeSuperKwP(alHead(ms))) && pairp(alTail(ms))) {
		return xaeModTraitMembers(alTail(alTail(ms)), acc)
	} else {
		m := alHead(ms)
		s := func() any {
			if (!pairp(m)) {
				return nil
			} else if (alTruthy(xaeT15AssocFormP(m)) || alTruthy(xaeImplDefHeadP(alHead(m)))) {
				if pairp(alTail(m)) {
					return alHead(alTail(m))
				} else {
					return nil
				}
			} else {
				return alHead(m)
			}
		}()
		return xaeModTraitMembers(
			alTail(ms),
			func() any { if (symbolp(s) && (!(s == nil))) { return alCons(stringDowncase(alStr(s)), acc) }; return acc }(),
		)
	}
}

// The lowercase names of the method definitions among impl entries `xs`, onto `acc` (reversed); the first one's module
// owns the impl (xa-mod-impl-members).
func xaeModImplMembers(xs any, acc []string) []string {
	if (!pairp(xs)) {
		return acc
	} else {
		x := alHead(xs)
		return xaeModImplMembers(
			alTail(xs),
			func() any {
				if (pairp(x) &&
					alTruthy(xaeImplDefHeadP(alHead(x))) &&
					pairp(alTail(x)) &&
					symbolp(alHead(alTail(x))) &&
					(!(alHead(alTail(x)) == nil))) {
					return alCons(stringDowncase(alStr(alHead(alTail(x)))), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Rejects the first of `names` (lowercase binder names) that is no member of module `own`: a name carrying `/` must be
// `own/<member>`, so nil `own` admits `/`-free names only (xa-mod-chk-names-own).
func xaeModChkNamesOwn(names any, own any) bool {
	if (!pairp(names)) {
		return true
	} else if ((stringFind(alHead(names), "/", 0) >= 0) &&
		((own == nil) || (!(alEqual(xaeNameMod(alHead(names)), own))))) {
		return xaeRaise(alCat("Module error: identifier cannot contain '/': ", alHead(names)))
	} else {
		return xaeModChkNamesOwn(alTail(names), own)
	}
}

// Counts one module-flattened trait (`trt:<name>`) or impl (`imp:<module>`) form `f` into `acc`.
func xaeModAcDecl(f any, acc XaeStrIntMap) XaeStrIntMap {
	hn := xaeModGenHead(f)
	names := func() any { if (alEqual(hn, "trait") || alEqual(hn, "impl")) { return xaeModDeclNames(hn, f) }; return nil }()
	own := func() any { if pairp(names) { return xaeNameMod(alHead(names)) }; return nil }()
	if (own == nil) {
		return acc
	} else if alEqual(hn, "trait") {
		return xaeModAcInc(alCat("trt:", alHead(names)), acc)
	} else {
		return xaeModAcInc(alCat("imp:", own), acc)
	}
}

// Authorizes trait, impl or `extern-c` form `f` (head `hn`) that module `wown` wraps (nil at top level), returning
// `(ok . counts)`: its names must be members of its owner (the trait's module, or the module of the impl's first
// method), and a module-owned one must sit in that module's own wrapper and consume the count flattening gave it; an
// `extern-c` binding is never module-qualified (xa-mod-enforce-loop).
func xaeModDeclAuth(hn string, f any, wown any, hasauth bool, ac XaeStrIntMap) any {
	names := xaeModDeclNames(hn, f)
	own := func() any { if ((!pairp(names)) || alEqual(hn, "extern-c")) { return nil }; return xaeNameMod(alHead(names)) }()
	_m := xaeModChkNamesOwn(names, own)
	cr := func() any {
		if (own == nil) {
			return alCons(true, ac)
		} else if (!(alEqual(own, wown))) {
			return alCons(nil, ac)
		} else if (!alTruthy(hasauth)) {
			return alCons(true, ac)
		} else {
			return xaeModAcConsume(
				func() any { if alEqual(hn, "trait") { return alCat("trt:", alHead(names)) }; return alCat("imp:", own) }(),
				ac,
			)
		}
	}()
	if alTruthy(alHead(cr)) {
		return cr
	} else {
		return xaeRaise(alCat("Module error: identifier cannot contain '/': ", alHead(names)))
	}
}

// Records all non-exported module definitions as qualified private keys mapped to their owning module.
func xaeModAddPrivsFor(mname string, ks XaeStrList, expmap XaeStrSet, acc XaeStrMap) XaeStrMap {
	if (ks == nil) {
		return acc
	} else {
		d := alHead(ks)
		if alHas(expmap, d) {
			return xaeModAddPrivsFor(mname, alTail(ks), expmap, acc)
		} else {
			return xaeModAddPrivsFor(mname, alTail(ks), expmap, alPut(acc, alCat(mname, "/", d), mname))
		}
	}
}

// Builds the global map of private qualified module symbols used to enforce encapsulation after macro expansion.
func xaeModBuildPrivmapLoop(mns XaeStrList, modmap map[string][]any, acc XaeStrMap) XaeStrMap {
	if (mns == nil) {
		return acc
	} else {
		mn := alHead(mns)
		mrec := modmap[mn]
		expmap := alAt(mrec, 0)
		defmap := alAt(mrec, 1)
		return xaeModBuildPrivmapLoop(alTail(mns), modmap, xaeModAddPrivsFor(mn, mapKeys(defmap), expmap, acc))
	}
}

// Iteratively scans an AST tree and raises a Module error if any private symbol is referenced outside its owning module.
// Impl helpers and specializations are checked as the names they are as private as (`xae-mod-priv-hit`).
func xaeModChkPrivStk(stk []any, privmap XaeStrMap, ownmod any) bool {
	if ((alLen(privmap) == 0) || (stk == nil)) {
		return true
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			hit := xaeModPrivHit(stringDowncase(alStr(x)), privmap)
			if ((!(hit == nil)) && ((ownmod == nil) || (!(alEqual(alTail(hit), ownmod))))) {
				low := alHead(hit)
				sl := xaeModLastSlash(low, 0, -1)
				mem := func() any { if (sl < 0) { return low }; return alSub(low, alWrap((sl + 1)), alLen(low)) }()
				return xaeRaise(alCat("Module error: symbol ", mem, " is not exported by module ", alTail(hit)))
			} else {
				return xaeModChkPrivStk(rem, privmap, ownmod)
			}
		} else if pairp(x) {
			return xaeModChkPrivStk(alCons(alHead(x), alCons(alTail(x), rem)), privmap, ownmod)
		} else if vecp(x) {
			return xaeModChkPrivStk(xaePushVecWork(x, alWrap((alLen(x) - 1)), rem), privmap, ownmod)
		} else {
			return xaeModChkPrivStk(rem, privmap, ownmod)
		}
	}
}

// Generated-name collision guard (twin of the compiler's xa-mod-chk-gen-collisions). Macro output in a `__xa_mod_top`
// wrapper defines global names, so a same-named definition with a different form from another scope (a module, or
// top-level code) would silently rebind the first scope's calls; such a pair is rejected. Tracked: every `/`-free
// `def`/`def-`/`defun`/`defun-local` name and every helper a `/`-free `struct`/`defstruct`/`data` declaration
// generates. One scope may repeat a name (last wins) until a second scope binds it; from then on every definition of
// it, from any scope, must be equivalent. Every declaration's member names are checked for a forged `/` too
// (`xae-mod-chk-decl-members`).
func xaeModChkGenCollisions(forms []any, seen map[string]any) bool {
	units := xaeModGenUnits(xaeModGenOwnAll(nil, forms, nil), nil)
	return xaeModGenScan(units, units, seen, nil, xaeModGenDecls(forms, map[any]any{}))
}

// Prepends `(own . x)` for every form x of `xs` (in order) onto `rest`.
func xaeModGenOwnAll(own any, xs any, rest []any) []any {
	return append(xaeModGenOwnRev(own, xs, nil), rest)
}

// `(own . x)` for each form x of `xs`, preserving order.
func xaeModGenOwnRev(own any, xs any, acc []any) []any {
	if pairp(xs) {
		return xaeModGenOwnRev(own, alTail(xs), alCons(alCons(own, alHead(xs)), acc))
	} else {
		return reverse(acc)
	}
}

// Lowercase head of a top-level form with at least one argument, or "".
func xaeModGenHead(f any) string {
	if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)) && pairp(alTail(f))) {
		return stringDowncase(alStr(alHead(f)))
	} else {
		return ""
	}
}

// Whether `hn` is a definition head (`def`, `def-`, `defun`, `defun-local`).
func xaeModGenDefHeadP(hn string) bool {
	return (alEqual(hn, "def") ||
		alEqual(hn, "def-") ||
		alEqual(hn, "defun") ||
		alEqual(hn, "defun-local"))
}

// Whether `hn` is a struct/data declaration head (`struct`, `defstruct`, `data`).
func xaeModGenDeclHeadP(hn string) bool {
	return (alEqual(hn, "struct") || alEqual(hn, "defstruct") || alEqual(hn, "data"))
}

// The `(own . form)` units of the work list `stk`, in order: a `progn` body is spliced under its owner and the form of
// a `(__xa_mod_top mod form)` wrapper belongs to module `mod` (nil owns top-level code).
func xaeModGenUnits(stk []any, acc []any) []any {
	if (stk == nil) {
		return reverse(acc)
	} else {
		u := alHead(stk)
		f := alTail(u)
		hn := xaeModGenHead(f)
		if (alEqual(hn, "__xa_mod_top") && pairp(alTail(alTail(f)))) {
			return xaeModGenUnits(alCons(alCons(alHead(alTail(f)), nth(2, f)), alTail(stk)), acc)
		} else if (alEqual(hn, "progn") && alTruthy(xaeProperListP(f))) {
			return xaeModGenUnits(xaeModGenOwnAll(alHead(u), alTail(f), alTail(stk)), acc)
		} else {
			return xaeModGenUnits(alTail(stk), alCons(u, acc))
		}
	}
}

// Lowercase header name of a definition or type declaration `f`, or "" when it has none.
func xaeModGenHdrStr(f any) string {
	nm0 := xaeDefHdrName(alHead(alTail(f)))
	if (nm0 == nil) {
		return ""
	} else {
		return stringDowncase(alStr(nm0))
	}
}

// Folds the guard over `rest`, a suffix of `units`; `seen` and `pins` as in `xae-mod-gen-note`, `decls` the declared
// types of `xae-mod-gen-decls`.
func xaeModGenScan(rest []any, units []any, seen map[string]any, pins any, decls any) bool {
	if (rest == nil) {
		return true
	} else {
		own := alHead(alHead(rest))
		f := alTail(alHead(rest))
		hn := xaeModGenHead(f)
		r := func() any {
			if alTruthy(xaeModGenDefHeadP(hn)) {
				nm := xaeModGenHdrStr(f)
				if (alEqual(nm, "") || (stringFind(nm, "/", 0) >= 0)) {
					return alCons(seen, pins)
				} else {
					return xaeModGenNote(
						nm,
						own,
						alCons(func() any { if (alEqual(hn, "def") || alEqual(hn, "defun")) { return alSym("def") }; return alSym("def-") }(), alTail(f)),
						units,
						seen,
						pins,
						decls,
					)
				}
			} else if alTruthy(xaeModGenDeclHeadP(hn)) {
				_m := xaeModChkDeclMembers(hn, f, decls)
				return xaeModGenNoteAll(
					xaeModGenDeclNames(hn, f, decls),
					own,
					[]any{
						alSym("__xa_gen_decl"),
						alCons(func() any { if alEqual(hn, "data") { return alSym("data") }; return alSym("struct") }(), alTail(f)),
					},
					units,
					seen,
					pins,
					decls,
				)
			} else {
				return alCons(seen, pins)
			}
		}()
		return xaeModGenScan(alTail(rest), units, alHead(r), alTail(r), decls)
	}
}

// `xae-mod-gen-note` for each of `names` with one shared `form`; returns `(seen . pins)`.
func xaeModGenNoteAll(names any, own any, form any, units []any, seen map[string]any, pins any, decls any) any {
	if (names == nil) {
		return alCons(seen, pins)
	} else {
		r := xaeModGenNote(alHead(names), own, form, units, seen, pins, decls)
		return xaeModGenNoteAll(alTail(names), own, form, units, alHead(r), alTail(r), decls)
	}
}

// Records definition `form` of global name `nm` from scope `own` (a module name, nil for top-level code); returns
// `(seen . pins)`. `seen` maps a name to `(first-own shared other-own form)`: while one scope owns the name it may
// redefine it (last wins); an equivalent definition from another scope makes the name shared, and from then on every
// definition from any scope must stay equivalent. Anything else raises, naming a scope other than `own`. `pins` is nil
// until a comparison first needs `(list (xae-mod-gen-pins units (map) decls))` (xa-mod-gen-note).
func xaeModGenNote(nm string, own any, form any, units []any, seen map[string]any, pins any, decls any) any {
	if (!(alHas(seen, nm))) {
		return alCons(alPut(seen, nm, []any{own, nil, nil, form}), pins)
	} else if ((nth(1, seen[nm]) == nil) && alEqual(own, nth(0, seen[nm]))) {
		return alCons(alPut(seen, nm, []any{own, nil, nil, form}), pins)
	} else {
		e := seen[nm]
		pins1 := func() any { if ((!(pins == nil)) || alEqual(nth(3, e), form)) { return pins }; return []any{xaeModGenPins(units, map[any]any{}, decls)} }()
		if alTruthy(xaeModGenSameP(nth(3, e), form, alHead(pins1))) {
			return alCons(func() any { if alTruthy(nth(1, e)) { return seen }; return alPut(seen, nm, []any{nth(0, e), true, own, nth(3, e)}) }(), pins1)
		} else {
			return xaeRaise(alCat("Module error: generated definition `", nm, "` in ", xaeModGenScope(own), " conflicts with the one in ", xaeModGenScope(func() any { if (alTruthy(nth(1, e)) && alEqual(own, nth(0, e))) { return nth(2, e) }; return nth(0, e) }()), " (macro-generated definition names are global; give each expansion a distinct name)"))
		}
	}
}

// Diagnostic name of a definition scope: `module NAME`, or `top-level code` for nil.
func xaeModGenScope(own any) string {
	if (own == nil) {
		return "top-level code"
	} else {
		return alCat("module ", alStr(own))
	}
}

// The global helper names (lowercase) a `/`-free struct/defstruct (`hn`) or data declaration `f` generates; nil for a
// qualified or unnamed one; `decls` as in `xae-mod-gen-sfields` (xa-mod-gen-decl-names).
func xaeModGenDeclNames(hn string, f any, decls any) []string {
	nm := xaeModGenHdrStr(f)
	if (alEqual(nm, "") || (stringFind(nm, "/", 0) >= 0)) {
		return nil
	} else if alEqual(hn, "data") {
		return xaeModGenVariantNames(alTail(alTail(f)), []any{alCat(nm, "-p")})
	} else {
		return xaeMresFieldNames(
			nm,
			xaeModGenSfields(alHead(alTail(f)), alTail(alTail(f)), decls),
			[]any{alCat("make-", nm), alCat(nm, "-p")},
		)
	}
}

// Field specs of struct specs `r2` (header `hdr`), read as `xae-defstruct-raw-fields` does: a lone list spec `(a X)`
// is the typed field `a` when X is surely a type (`xae-mod-gen-sure-type-p`, with the declared types `decls`);
// otherwise it may be the old-syntax field list `a X ...`, decided later against the type table, whose names include
// the typed reading's, so its elements are returned (xa-mod-gen-sfields, which also takes an inline refinement).
func xaeModGenSfields(hdr any, r2 any, decls any) any {
	f0 := func() any { if (pairp(r2) && (alTail(r2) == nil)) { return alHead(r2) }; return nil }()
	if (!pairp(f0)) {
		return r2
	} else if (symbolp(alHead(f0)) &&
		pairp(alTail(f0)) &&
		(alTail(alTail(f0)) == nil) &&
		alTruthy(xaeModGenSureTypeP(alHead(alTail(f0)), hdr, decls))) {
		return r2
	} else {
		return f0
	}
}

// Whether field type `x` is a type to the struct reader whatever else the program declares: a type application
// `(C ...)`, a `/`-qualified name, a `!` name (a unique container), a builtin type both readers take bare
// (`xae-mod-gen-builtin-type-p`), a declared type of `decls` or one of header `hdr`'s type parameters
// (xa-mod-gen-sure-type-p).
func xaeModGenSureTypeP(x any, hdr any, decls any) bool {
	if alTruthy(xaeT21aNtbaseP(x)) {
		return true
	} else if pairp(x) {
		return (symbolp(alHead(x)) && (!(alHead(x) == nil)) && alTruthy(xaeProperListP(x)))
	} else if (symbolp(x) && (!(x == nil))) {
		s := stringDowncase(alStr(x))
		return ((stringFind(s, "/", 0) >= 0) ||
			((alLen(s) > 1) && (alAt(s, 0) == 33)) ||
			alTruthy(xaeModGenBuiltinTypeP(x, s)) ||
			alHas(decls, s) ||
			(pairp(hdr) && alTruthy(xaeModGenSymInP(s, alTail(hdr)))))
	} else {
		return nil
	}
}

// Builtin type names (`s`, lowercase of symbol `x`) both struct readers take as a bare field type: the known type names
// but the keywords and non-type spellings the compiler's reader refuses (xa-mod-gen-builtin-type-p).
func xaeModGenBuiltinTypeP(x any, s string) bool {
	return (alTruthy(xaeKnownTypeSymP(x)) &&
		(!(alEqual(s, "values") ||
			alEqual(s, "struct") ||
			alEqual(s, "data") ||
			alEqual(s, "type") ||
			alEqual(s, "module") ||
			alEqual(s, "import") ||
			alEqual(s, "t") ||
			alEqual(s, "nil") ||
			alEqual(s, "_") ||
			alEqual(s, "?") ||
			alEqual(s, "tuple"))))
}

// The lowercase names (a set) of the struct, defstruct, data and type declarations written directly at top level or as
// the form of a `(__xa_mod_top mod form)` wrapper, all registered by the prescan before any struct is read; the
// compiler's reader leaves a `progn` body's declarations unknown, so neither tool counts them (xa-mod-gen-decls).
func xaeModGenDecls(forms []any, acc map[string]any) map[string]any {
	if (!pairp(forms)) {
		return acc
	} else {
		f0 := alHead(forms)
		f := func() any {
			if (alEqual(xaeModGenHead(f0), "__xa_mod_top") &&
				pairp(alTail(alTail(f0))) &&
				(alTail(alTail(alTail(f0))) == nil)) {
				return nth(2, f0)
			} else {
				return f0
			}
		}()
		hn := xaeModGenHead(f)
		hdr := func() any { if alEqual(hn, "") { return nil }; return alHead(alTail(f)) }()
		ok := func() any {
			if alEqual(hn, "type") {
				return (xaeProperListLenLoop(f, 0) == 3)
			} else if alTruthy(xaeModGenDeclHeadP(hn)) {
				return (symbolp(hdr) || (pairp(hdr) && (xaeProperListLenLoop(alTail(hdr), 0) > 0)))
			} else {
				return nil
			}
		}()
		nm := func() any { if alTruthy(ok) { return xaeModGenHdrStr(f) }; return "" }()
		return xaeModGenDecls(
			alTail(forms),
			func() any { if alEqual(nm, "") { return acc }; return alPut(acc, nm, true) }(),
		)
	}
}

// Rejects a forged `/` in a member name of struct/defstruct/data declaration `f` (head `hn`): every struct field (read
// with `decls`) and variant field must be `/`-free under any type name, and every variant too under an unqualified type;
// a module's own flattened `(data m/T m/V ...)` keeps each variant under its type's prefix `m/` (xa-mod-chk-decl-members).
func xaeModChkDeclMembers(hn string, f any, decls any) bool {
	nm := xaeModGenHdrStr(f)
	sl := xaeModLastSlash(nm, 0, -1)
	if alEqual(hn, "data") {
		return xaeModChkVariantMembers(
			alTail(alTail(f)),
			func() any { if (sl < 0) { return "" }; return alSub(nm, 0, alWrap((sl + 1))) }(),
		)
	} else {
		return xaeModChkNoSlashNames(xaeModGenSfields(alHead(alTail(f)), alTail(alTail(f)), decls))
	}
}

// Checks data variants `vars` for `xae-mod-chk-decl-members`: a variant name may carry `/` only inside the prefix `pfx`
// of its qualified type (empty for an unqualified type), and a variant field never.
func xaeModChkVariantMembers(vars any, pfx string) bool {
	if (!pairp(vars)) {
		return true
	} else {
		v := alHead(vars)
		vs := func() any { if pairp(v) { return alHead(v) }; return v }()
		vn := func() any { if (symbolp(vs) && (!(vs == nil))) { return stringDowncase(alStr(vs)) }; return "" }()
		ownP := ((alLen(pfx) > 0) && (alLen(vn) >= alLen(pfx)) && alEqual(alSub(vn, 0, alLen(pfx)), pfx))
		_vn := func() any { if (stringFind(vn, "/", func() any { if alTruthy(ownP) { return alLen(pfx) }; return 0 }()) >= 0) { return xaeRaise(alCat("Module error: identifier cannot contain '/': ", alStr(vs))) }; return true }()
		_vf := func() any { if pairp(v) { return xaeModChkNoSlashNames(alTail(v)) }; return true }()
		return xaeModChkVariantMembers(alTail(vars), pfx)
	}
}

// Rejects a `/` in the name of any field spec of `specs` (a bare name or `(name T ...)`).
func xaeModChkNoSlashNames(specs any) bool {
	if (!pairp(specs)) {
		return true
	} else {
		fs := xaeMresFieldSym(alHead(specs))
		_ok := func() any { if (symbolp(fs) && (!(fs == nil)) && (stringFind(alStr(fs), "/", 0) >= 0)) { return xaeRaise(alCat("Module error: identifier cannot contain '/': ", alStr(fs))) }; return true }()
		return xaeModChkNoSlashNames(alTail(specs))
	}
}

// The field specs of struct specs `r2` that name a field however the reader takes a lone list spec: a lone `(a X)`
// gives only `a` (X is a field only when it is no type, so then it carries no `/`); every other spec list is all
// fields (xa-mod-gen-sure-fields).
func xaeModGenSureFields(r2 any) any {
	f0 := func() any { if (pairp(r2) && (alTail(r2) == nil)) { return alHead(r2) }; return nil }()
	if (!pairp(f0)) {
		return r2
	} else if (symbolp(alHead(f0)) && pairp(alTail(f0)) && (alTail(alTail(f0)) == nil)) {
		return []any{alHead(f0)}
	} else {
		return f0
	}
}

// Whether some symbol of list `xs` has the lowercase name `s`.
func xaeModGenSymInP(s string, xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if (symbolp(alHead(xs)) && (!(alHead(xs) == nil)) && alEqual(stringDowncase(alStr(alHead(xs))), s)) {
		return true
	} else {
		return xaeModGenSymInP(s, alTail(xs))
	}
}

// The `/`-free constructor, predicate and field accessor names of data variants `vars`, onto `acc`.
func xaeModGenVariantNames(vars any, acc []string) []string {
	if (!pairp(vars)) {
		return acc
	} else {
		v := alHead(vars)
		vs := func() any { if pairp(v) { return alHead(v) }; return v }()
		vn := func() any { if (symbolp(vs) && (!(vs == nil))) { return stringDowncase(alStr(vs)) }; return "" }()
		return xaeModGenVariantNames(
			alTail(vars),
			func() any {
				if (alEqual(vn, "") || (stringFind(vn, "/", 0) >= 0)) {
					return acc
				} else if pairp(v) {
					return xaeMresVfieldNames(vn, alTail(v), alCons(vn, alCons(alCat(vn, "-p"), acc)))
				} else {
					return alCons(vn, alCons(alCat(vn, "-p"), acc))
				}
			}(),
		)
	}
}

// True when generated definitions `a` and `b` are equal up to a consistent renaming of the gensym ids (`__mg_<id>_`) of
// their local names; a gensym in `pins` (it names a global or is used as data) must match exactly (xa-mod-gen-same-p).
func xaeModGenSameP(a any, b any, pins any) bool {
	return (alEqual(a, b) ||
		alEqual(xaeModGenCanon([]any{a}, nil, map[any]any{}, 0, pins), xaeModGenCanon([]any{b}, nil, map[any]any{}, 0, pins)))
}

// Gensym id span of a lowercase symbol name: `(start . end)` of `__mg_<digits>` (end at the `_` after the digits), or
// nil when the name carries no gensym (the compiler's xa-mpm-mg-span).
func xaeModGenMgSpan(s string) any {
	i := stringFind(s, "__mg_", 0)
	if (i < 0) {
		return nil
	} else {
		j := xaeModGenDigitsEnd(s, alWrap((i + 5)), alLen(s))
		if ((j > alWrap((i + 5))) && (j < alLen(s)) && (alAt(s, j) == 95)) {
			return alCons(i, j)
		} else {
			return nil
		}
	}
}

// Index of the first non-digit byte of `s` at or after `i`.
func xaeModGenDigitsEnd(s string, i int64, n int64) int64 {
	if ((i < n) && (alAt(s, i) >= 48) && (alAt(s, i) <= 57)) {
		return xaeModGenDigitsEnd(s, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Flattens a work list of forms into canonical tokens (reversed), renumbering gensym ids by first occurrence (tag "g")
// except in the names of `pins`, which stay plain symbols (tag "s", exact case) like every other symbol.
func xaeModGenCanon(stk []any, acc []any, idmap any, nid int64, pins any) []any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (x == nil) {
			return xaeModGenCanon(rem, alCons(alCons("n", nil), acc), idmap, nid, pins)
		} else if symbolp(x) {
			s := alStr(x)
			ls := stringDowncase(s)
			sp := func() any { if ((!(pins == nil)) && alHas(pins, ls)) { return nil }; return xaeModGenMgSpan(ls) }()
			if (sp == nil) {
				return xaeModGenCanon(rem, alCons(alCons("s", s), acc), idmap, nid, pins)
			} else {
				id := alSub(s, alWrap((alHead(sp) + 5)), alTail(sp))
				k := func() any { if alHas(idmap, id) { return alGet(idmap, id) }; return nid }()
				return xaeModGenCanon(
					rem,
					alCons(alCons("g", alCat(alSub(s, 0, alHead(sp)), "__mg_c", alStr(k), alSub(s, alTail(sp), alLen(s)))), acc),
					func() any { if alHas(idmap, id) { return idmap }; return alPut(idmap, id, k) }(),
					func() any { if alHas(idmap, id) { return nid }; return alWrap((nid + 1)) }(),
					pins,
				)
			}
		} else if pairp(x) {
			return xaeModGenCanon(
				alCons(alHead(x), alCons(alTail(x), rem)),
				alCons(alCons("p", nil), acc),
				idmap,
				nid,
				pins,
			)
		} else if vecp(x) {
			return xaeModGenCanon(
				xaePushVecWork(x, alWrap((alLen(x) - 1)), rem),
				alCons(alCons("v", alLen(x)), acc),
				idmap,
				nid,
				pins,
			)
		} else {
			return xaeModGenCanon(rem, alCons(alCons("a", x), acc), idmap, nid, pins)
		}
	}
}

// The gensym-bearing (`__mg_`) names (lowercase set) that `xae-mod-gen-same-p` must compare exactly, over the top-level
// `units`: global names (definition names, struct/data type and helper names, read with the declared types `decls`)
// and every gensym used as data (`xae-mod-gen-pin-walk`); in any other top-level form, every gensym (xa-mod-gen-pins).
func xaeModGenPins(units []any, acc any, decls any) any {
	if (units == nil) {
		return acc
	} else {
		f := alTail(alHead(units))
		hn := xaeModGenHead(f)
		return xaeModGenPins(
			alTail(units),
			func() any {
				if alTruthy(xaeModGenDefHeadP(hn)) {
					return xaeModGenPinWalk([]any{alCons(f, nil)}, xaeModGenPinStrs([]any{xaeModGenHdrStr(f)}, acc))
				} else if alTruthy(xaeModGenDeclHeadP(hn)) {
					return xaeModGenPinWalk(
						[]any{alCons(f, nil)},
						xaeModGenPinStrs(alCons(xaeModGenHdrStr(f), xaeModGenDeclNames(hn, f, decls)), acc),
					)
				} else {
					return xaeModGenPinWalk([]any{alCons(f, true)}, acc)
				}
			}(),
			decls,
		)
	}
}

// Adds each gensym-bearing name of `strs` to the set `acc`.
func xaeModGenPinStrs(strs any, acc any) any {
	if (strs == nil) {
		return acc
	} else if (stringFind(alHead(strs), "__mg_", 0) >= 0) {
		return xaeModGenPinStrs(alTail(strs), alPut(acc, alHead(strs), true))
	} else {
		return xaeModGenPinStrs(alTail(strs), acc)
	}
}

// Adds to the set `acc` the lowercase name of every gensym-bearing symbol of the work list `stk` of `(x . data)` items
// that sits in a data position (`data` non-nil): under `quote`, in a vector literal (a raw vector or its `__xa_vec_lit`
// form), among `case` keys, as the key of a `(record ...)` / `(!record ...)` field (a map key), or inside a `quasiquote`
// template, whose depth `data` counts so an evaluated `,x` / `,@x` hole stays code (xa-mod-gen-pin-walk).
func xaeModGenPinWalk(stk []any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(alHead(stk))
		d := alTail(alHead(stk))
		rem := alTail(stk)
		hn := func() any { if (pairp(x) && symbolp(alHead(x)) && (!(alHead(x) == nil))) { return stringDowncase(alStr(alHead(x))) }; return "" }()
		if (symbolp(x) && (!(x == nil))) {
			return xaeModGenPinWalk(
				rem,
				func() any { if alTruthy(d) { return xaeModGenPinStrs([]any{stringDowncase(alStr(x))}, acc) }; return acc }(),
			)
		} else if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
			return xaeModGenPinWalk(alCons(alCons(alTail(x), true), rem), acc)
		} else if alEqual(hn, "quasiquote") {
			return xaeModGenPinWalk(
				alCons(alCons(alTail(x), func() any {
					if (d == nil) {
						return 1
					} else if alEq(d, true) {
						return true
					} else {
						return alWrap((d + 1))
					}
				}()), rem),
				acc,
			)
		} else if ((alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing")) && numberp(d)) {
			return xaeModGenPinWalk(
				alCons(alCons(alTail(x), func() any { if (d > 1) { return alWrap((d - 1)) }; return nil }()), rem),
				acc,
			)
		} else if (alEqual(hn, "case") && pairp(alTail(x))) {
			return xaeModGenPinWalk(
				alCons(alCons(alHead(alTail(x)), d), xaeModGenPinClauses(alTail(alTail(x)), d, rem)),
				acc,
			)
		} else if (alEqual(hn, "record") || alEqual(hn, "!record")) {
			return xaeModGenPinWalk(xaeModGenPinRec(alTail(x), d, rem), acc)
		} else if pairp(x) {
			return xaeModGenPinWalk(alCons(alCons(alHead(x), d), alCons(alCons(alTail(x), d), rem)), acc)
		} else if vecp(x) {
			return xaeModGenPinWalk(xaeModGenPinVec(x, 0, alLen(x), rem), acc)
		} else {
			return xaeModGenPinWalk(rem, acc)
		}
	}
}

// Pushes the items `its` of a record type onto `rem` for `xae-mod-gen-pin-walk`: each field's key as data, the rest of
// the field (`:opt` and its type) and every other item (`&open` and a row variable) as `d` (xa-mod-gen-pin-rec).
func xaeModGenPinRec(its any, d any, rem []any) []any {
	if (!pairp(its)) {
		return alCons(alCons(its, d), rem)
	} else if pairp(alHead(its)) {
		return xaeModGenPinRec(
			alTail(its),
			d,
			alCons(alCons(alHead(alHead(its)), true), alCons(alCons(alTail(alHead(its)), d), rem)),
		)
	} else {
		return xaeModGenPinRec(alTail(its), d, alCons(alCons(alHead(its), d), rem))
	}
}

// Pushes the elements of vector `v` from index `i` onto `rem` as data items.
func xaeModGenPinVec(v any, i int64, n int64, rem []any) []any {
	if (i >= n) {
		return rem
	} else {
		return xaeModGenPinVec(v, alWrap((i + 1)), n, alCons(alCons(alAt(v, i), true), rem))
	}
}

// Pushes the `case` clauses `cls` onto `rem` for `xae-mod-gen-pin-walk`: each clause's keys as data, its body as `d`.
func xaeModGenPinClauses(cls any, d any, rem []any) []any {
	if (!pairp(cls)) {
		return alCons(alCons(cls, d), rem)
	} else if pairp(alHead(cls)) {
		return xaeModGenPinClauses(
			alTail(cls),
			d,
			alCons(alCons(alHead(alHead(cls)), true), alCons(alCons(alTail(alHead(cls)), d), rem)),
		)
	} else {
		return xaeModGenPinClauses(alTail(cls), d, alCons(alCons(alHead(cls), d), rem))
	}
}

// Enforces module privacy and authorized qualified declarations across top-level forms, unwrapping `__xa_mod_top` markers
// and splicing every proper `progn` body (wrapped bodies stay with their module), whose declarations the evaluator runs
// as top-level ones.
func xaeModEnforcePrivsLoop(forms []any, privmap XaeStrMap, hasauth bool, authcounts XaeStrIntMap, acc []any) []any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "progn") && alTruthy(xaeProperListP(f))) {
				return xaeModEnforcePrivsLoop(append(alTail(f), alTail(forms)), privmap, hasauth, authcounts, acc)
			} else if (alEqual(hn, "__xa_mod_top") &&
				pairp(alTail(f)) &&
				pairp(alTail(alTail(f))) &&
				(alTail(alTail(alTail(f))) == nil) &&
				alEqual(xaeModGenHead(nth(2, f)), "progn") &&
				alTruthy(xaeProperListP(nth(2, f)))) {
				return xaeModEnforcePrivsLoop(
					append(reverse(xaeMacWrapMtopOnto(alHead(alTail(f)), alTail(nth(2, f)), nil)), alTail(forms)),
					privmap,
					hasauth,
					authcounts,
					acc,
				)
			} else if (alEqual(hn, "__xa_mod_top") &&
				pairp(alTail(f)) &&
				pairp(alTail(alTail(f))) &&
				(alTail(alTail(alTail(f))) == nil)) {
				own := alHead(alTail(f))
				inn := nth(2, f)
				ihn := xaeModGenHead(inn)
				_ns := xaeModChkMtopInnerDef(inn)
				cr := func() any { if (alEqual(ihn, "trait") || alEqual(ihn, "impl")) { return xaeModDeclAuth(ihn, inn, own, hasauth, authcounts) }; return alCons(true, authcounts) }()
				_ok := xaeModChkPrivStk([]any{inn}, privmap, own)
				return xaeModEnforcePrivsLoop(alTail(forms), privmap, hasauth, alTail(cr), alCons(inn, acc))
			} else if (alEqual(hn, "trait") || alEqual(hn, "impl") || alEqual(hn, "extern-c")) {
				cr := xaeModDeclAuth(hn, f, nil, hasauth, authcounts)
				_ok := xaeModChkPrivStk([]any{f}, privmap, nil)
				return xaeModEnforcePrivsLoop(alTail(forms), privmap, hasauth, alTail(cr), alCons(f, acc))
			} else if ((alEqual(hn, "def") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun-local")) &&
				pairp(alTail(f)) &&
				(!(xaeDefHdrName(alHead(alTail(f))) == nil))) {
				fn0 := xaeDefHdrName(alHead(alTail(f)))
				lowfn := stringDowncase(alStr(fn0))
				hassl := (stringFind(lowfn, "/", 0) >= 0)
				cr := func() any { if (alTruthy(hassl) && alTruthy(hasauth)) { return xaeModAcConsume(alCat("fn:", lowfn), authcounts) }; return alCons(true, authcounts) }()
				_auth := func() any { if alTruthy(alHead(cr)) { return true }; return xaeRaise(alCat("Module error: identifier cannot contain '/': ", alStr(fn0))) }()
				own := func() any { if alTruthy(hassl) { return xaeModPrivOfFn(lowfn) }; return nil }()
				chk := func() any { if pairp(alHead(alTail(f))) { return alCons(alTail(alHead(alTail(f))), alTail(alTail(f))) }; return alTail(alTail(f)) }()
				_ok := xaeModChkPrivStk([]any{chk}, privmap, own)
				return xaeModEnforcePrivsLoop(alTail(forms), privmap, hasauth, alTail(cr), alCons(f, acc))
			} else if (alEqual(hn, "defmacro") &&
				pairp(alTail(f)) &&
				symbolp(alHead(alTail(f))) &&
				(!(alHead(alTail(f)) == nil))) {
				fn0 := alHead(alTail(f))
				lowfn := stringDowncase(alStr(fn0))
				hassl := (stringFind(lowfn, "/", 0) >= 0)
				cr := func() any { if (alTruthy(hassl) && alTruthy(hasauth)) { return xaeModAcConsume(alCat("mac:", lowfn), authcounts) }; return alCons(true, authcounts) }()
				_auth := func() any { if alTruthy(alHead(cr)) { return true }; return xaeRaise(alCat("Module error: identifier cannot contain '/': ", alStr(fn0))) }()
				own := func() any { if alTruthy(hassl) { return xaeModPrivOfFn(lowfn) }; return nil }()
				_ok := xaeModChkPrivStk([]any{alTail(alTail(f))}, privmap, own)
				return xaeModEnforcePrivsLoop(alTail(forms), privmap, hasauth, alTail(cr), alCons(f, acc))
			} else if ((alEqual(hn, "struct") ||
					alEqual(hn, "defstruct") ||
					alEqual(hn, "data") ||
					alEqual(hn, "type")) &&
				pairp(alTail(f)) &&
				(!(xaeDefHdrName(alHead(alTail(f))) == nil))) {
				tn0 := xaeDefHdrName(alHead(alTail(f)))
				lowt := stringDowncase(alStr(tn0))
				hassl := (stringFind(lowt, "/", 0) >= 0)
				cr := func() any { if (alTruthy(hassl) && alTruthy(hasauth)) { return xaeModAcConsume(alCat("typ:", lowt), authcounts) }; return alCons(true, authcounts) }()
				_auth := func() any { if alTruthy(alHead(cr)) { return true }; return xaeRaise(alCat("Module error: identifier cannot contain '/': ", lowt)) }()
				own := func() any { if alTruthy(hassl) { return xaeModPrivOfFn(lowt) }; return nil }()
				_ok := xaeModChkPrivStk([]any{alTail(alTail(f))}, privmap, own)
				return xaeModEnforcePrivsLoop(alTail(forms), privmap, hasauth, alTail(cr), alCons(f, acc))
			} else if alEqual(hn, "export") {
				_ok := xaeModChkExportPriv(alTail(f), privmap)
				return xaeModEnforcePrivsLoop(alTail(forms), privmap, hasauth, authcounts, alCons(f, acc))
			} else {
				_ok := xaeModChkPrivStk([]any{f}, privmap, nil)
				return xaeModEnforcePrivsLoop(alTail(forms), privmap, hasauth, authcounts, alCons(f, acc))
			}
		} else {
			_ok := xaeModChkPrivStk([]any{f}, privmap, nil)
			return xaeModEnforcePrivsLoop(alTail(forms), privmap, hasauth, authcounts, alCons(f, acc))
		}
	}
}

// True for an XAO prelude-mangled name `__xam_p<digit>...` (xa-mod-xam-mangled-p).
func xaeMresXamMangledP(nm any) any {
	return alAnd(
		(alLen(nm) >= 8),
		func() any {
			return alAnd(
				alEqual(alSub(nm, 0, 7), "__xam_p"),
				func() any {
					return func() any {
						c := alAt(nm, 7)
						return ((c >= 48) && (c <= 57))
					}()
				},
			)
		},
	)
}

// `(module . member)` of a lowercase `<mod>/<name>` definition name; nil for an unqualified name, a name with an empty
// part or an XAO prelude mangling.
func xaeMresSplit(nm any) any {
	sl := xaeModLastSlash(nm, 0, -1)
	if ((sl < 1) || (alWrap((sl + 1)) == alLen(nm)) || alTruthy(xaeMresXamMangledP(nm))) {
		return nil
	} else {
		return alCons(alSub(nm, 0, sl), alSub(nm, alWrap((sl + 1)), alLen(nm)))
	}
}

// Member part of a lowercase, possibly `<mod>/`-qualified, name.
func xaeMresMember(nm any) any {
	sl := xaeModLastSlash(nm, 0, -1)
	if (sl < 0) {
		return nm
	} else {
		return alSub(nm, alWrap((sl + 1)), alLen(nm))
	}
}

// Name symbol of a struct or variant field spec (a bare symbol or `(name type ...)`).
func xaeMresFieldSym(spec any) any {
	if pairp(spec) {
		return alHead(spec)
	} else {
		return spec
	}
}

// The accessor and updater names `<s>-<field>` and `<s>-with-<field>` of a struct's fields, onto `acc`.
func xaeMresFieldNames(s any, fields any, acc any) any {
	if (!pairp(fields)) {
		return acc
	} else {
		fs := xaeMresFieldSym(alHead(fields))
		return xaeMresFieldNames(
			s,
			alTail(fields),
			func() any {
				if (symbolp(fs) && (!(fs == nil))) {
					fnm := stringDowncase(alStr(fs))
					return alCons(alCat(s, "-", fnm), alCons(alCat(s, "-with-", fnm), acc))
				} else {
					return acc
				}
			}(),
		)
	}
}

// The accessor names `<v>-<field>` of a data variant's fields, onto `acc`.
func xaeMresVfieldNames(v any, fields any, acc any) any {
	if (!pairp(fields)) {
		return acc
	} else {
		fs := xaeMresFieldSym(alHead(fields))
		return xaeMresVfieldNames(
			v,
			alTail(fields),
			func() any { if (symbolp(fs) && (!(fs == nil))) { return alCons(alCat(v, "-", stringDowncase(alStr(fs))), acc) }; return acc }(),
		)
	}
}

// The constructor, predicate and accessor names of data variants, onto `acc`.
func xaeMresVariantNames(vars any, acc any) any {
	if (!pairp(vars)) {
		return acc
	} else {
		v := alHead(vars)
		vs := func() any { if pairp(v) { return alHead(v) }; return v }()
		vn := func() any { if (symbolp(vs) && (!(vs == nil))) { return xaeMresMember(stringDowncase(alStr(vs))) }; return nil }()
		return xaeMresVariantNames(
			alTail(vars),
			func() any {
				if (vn == nil) {
					return acc
				} else if pairp(v) {
					return xaeMresVfieldNames(vn, alTail(v), alCons(vn, alCons(alCat(vn, "-p"), acc)))
				} else {
					return alCons(vn, alCons(alCat(vn, "-p"), acc))
				}
			}(),
		)
	}
}

// The function names a module definition form with head `hn` and member name `nm` binds: the name of a definition,
// or the helpers a struct/defstruct or data declaration generates.
func xaeMresFormNames(hn any, f any, nm any) any {
	if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
		return xaeMresFieldNames(nm, alTail(alTail(f)), []any{alCat("make-", nm), alCat(nm, "-p")})
	} else if alEqual(hn, "data") {
		return xaeMresVariantNames(alTail(alTail(f)), []any{alCat(nm, "-p")})
	} else {
		return []any{nm}
	}
}

// Add each of `names` to the set `acc`, skipping macro-time helper copies (`__xa_mh_*`).
func xaeMresPutAll(names any, acc any) any {
	if (names == nil) {
		return acc
	} else if ((alLen(alHead(names)) >= 8) && alEqual(alSub(alHead(names), 0, 8), "__xa_mh_")) {
		return xaeMresPutAll(alTail(names), acc)
	} else {
		return xaeMresPutAll(alTail(names), alPut(acc, alHead(names), true))
	}
}

// Index the module function names of the top-level forms: each module maps to the names its own `<mod>/<name>`
// definitions and struct/data declarations bind. Macro output in a `__xa_mod_top` wrapper defines global names and
// belongs to no module (xa-mres-index).
func xaeMresIndex(stk any, mods any) any {
	if (stk == nil) {
		return mods
	} else {
		f := alHead(stk)
		rem := alTail(stk)
		hn := func() any { if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)) && pairp(alTail(f))) { return stringDowncase(alStr(alHead(f))) }; return "" }()
		decl := (alEqual(hn, "def") ||
			alEqual(hn, "defun") ||
			alEqual(hn, "def-") ||
			alEqual(hn, "defun-local") ||
			alEqual(hn, "struct") ||
			alEqual(hn, "defstruct") ||
			alEqual(hn, "data"))
		hd := func() any { if alTruthy(decl) { return xaeDefHdrName(alHead(alTail(f))) }; return nil }()
		sp := func() any { if (symbolp(hd) && (!(hd == nil))) { return xaeMresSplit(stringDowncase(alStr(hd))) }; return nil }()
		if (alEqual(hn, "progn") && alTruthy(xaeProperListP(f))) {
			return xaeMresIndex(xaeMacPushAny(alTail(f), rem), mods)
		} else if (sp == nil) {
			return xaeMresIndex(rem, mods)
		} else {
			m := alHead(sp)
			return xaeMresIndex(
				rem,
				alPut(mods, m, xaeMresPutAll(xaeMresFormNames(hn, f, alTail(sp)), alMapGetOr(mods, m, map[any]any{}))),
			)
		}
	}
}

// The candidate map of the program `forms` one macro wave expands: each module with at least one function name -> that
// name set (xae-mres-index).
func xaeMresCands(forms any) any {
	return xaeMresIndex(forms, map[any]any{})
}

// Module context of a definition the top-level expander walks: `own` inside a module's top-level form, else the module
// prefix of the definition's name; nil for a macro-time helper copy or an expander-internal name (__xam_def_ctx).
func xaeMresDefMod(own any, hdr any) any {
	if (!(own == nil)) {
		return own
	} else {
		s := func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }()
		if ((s == nil) || (!symbolp(s))) {
			return nil
		} else {
			nm := stringDowncase(alStr(s))
			n := alLen(nm)
			i := xaeModLastSlash(nm, 0, -1)
			mb := func() any { if (i > 0) { return alSub(nm, alWrap((i + 1)), n) }; return "" }()
			if ((i <= 0) ||
				(alWrap((i + 1)) >= n) ||
				((n >= 6) && alEqual(alSub(nm, 0, 6), "__xam_")) ||
				((alLen(mb) >= 8) && alEqual(alSub(mb, 0, 8), "__xa_mh_"))) {
				return nil
			} else {
				return alSub(nm, 0, i)
			}
		}
	}
}

// Lexical seed of a top-level form expanded in module `m`: a map whose key 0 carries `(m . candidates)` when `m` has
// resolvable names in `cmap` (the shadowing checks only read string keys), else an empty map.
func xaeMresCtx(m any, cmap any) any {
	if (stringp(m) && alHas(cmap, m)) {
		return alPut(map[any]any{}, 0, alCons(m, alGet(cmap, m)))
	} else {
		return map[any]any{}
	}
}

// Output `ex` of the macro `mrec` expanded in lexical scope `lex`, resolved when the macro belongs to the module the
// expansion site is in (__xam_mres_out).
func xaeMresOut(ex any, mrec any, lex any) any {
	ctx := alMapGetOr(lex, 0, nil)
	if (pairp(ctx) && alEqual(alHead(ctx), alVecGetOr(mrec, 6, nil))) {
		return xaeMresRun([]any{[]any{0, ex, lex}}, nil, alHead(ctx), alTail(ctx))
	} else {
		return ex
	}
}

// A free name naming a candidate of module `m` that scope `sc` does not bind becomes `m/<name>`.
func xaeMresSym(s any, sc any, m any, cands any) any {
	if (s == nil) {
		return s
	} else {
		nm := stringDowncase(alStr(s))
		if ((!(alHas(sc, nm))) && alHas(cands, nm)) {
			return alSym(alCat(m, "/", nm))
		} else {
			return s
		}
	}
}

// Heads of quoted data, declarations and metadata records, kept as written with all their subforms.
func xaeMresOpqP(hn any) any {
	return (alEqual(hn, "quote") ||
		alEqual(hn, "__xa_vec_lit") ||
		alEqual(hn, "unquote") ||
		alEqual(hn, "unquote-splicing") ||
		alEqual(hn, "struct") ||
		alEqual(hn, "defstruct") ||
		alEqual(hn, "data") ||
		alEqual(hn, "type") ||
		alEqual(hn, "trait") ||
		alEqual(hn, "impl") ||
		alEqual(hn, "defmacro") ||
		alEqual(hn, "module") ||
		alEqual(hn, "import") ||
		alEqual(hn, "export") ||
		alEqual(hn, "export-c") ||
		alEqual(hn, "extern-c") ||
		alEqual(hn, "law") ||
		alEqual(hn, "bidi-law") ||
		alEqual(hn, "verify-theorem") ||
		((alLen(hn) > 5) && alEqual(alSub(hn, 0, 5), "__xa_") && (stringFind(hn, "meta", 0) >= 0)))
}

// Special forms whose head stays as written (a module function may share the name) while every argument resolves.
func xaeMresSpfP(hn any) any {
	return (alEqual(hn, "if") ||
		alEqual(hn, "and") ||
		alEqual(hn, "or") ||
		alEqual(hn, "progn") ||
		alEqual(hn, "values") ||
		alEqual(hn, "with-arena") ||
		alEqual(hn, "catch-return") ||
		alEqual(hn, "return-val") ||
		alEqual(hn, "future") ||
		alEqual(hn, "->>") ||
		alEqual(hn, "__xa_while") ||
		alEqual(hn, "__xa_setq"))
}

// Contract clause heads recognized at the start of a definition body.
func xaeMresCtrP(hn any) any {
	return (alEqual(hn, "requires") || alEqual(hn, "ensures") || alEqual(hn, "decreases"))
}

// Capability annotation: a `!name` symbol or a list headed by one (__xam_cap_p).
func xaeMresCapP(x any) any {
	s := func() any { if pairp(x) { return alHead(x) }; return x }()
	return (symbolp(s) && (!(s == nil)) && (alLen(alStr(s)) > 1) && (alAt(alStr(s), 0) == 33))
}

// Proper-list length, or -1 for an improper list.
func xaeMresLen(x any) any {
	return xaeProperListLenLoop(x, 0)
}

// Reverse the work items of `racc` onto `tl`.
func xaeMresRevon(racc any, tl any) any {
	if (racc == nil) {
		return tl
	} else {
		return xaeMresRevon(alTail(racc), alCons(alHead(racc), tl))
	}
}

// Push a resolve item for each of the reversed expressions `rxs` onto the work list.
func xaeMresXr(rxs any, sc any, wk any) any {
	if (rxs == nil) {
		return wk
	} else {
		return xaeMresXr(alTail(rxs), sc, alCons([]any{0, alHead(rxs), sc}, wk))
	}
}

// Work items resolving each expression of the proper list `xs` in order, on top of `wk`.
func xaeMresXs(xs any, sc any, wk any) any {
	return xaeMresXr(reverse(xs), sc, wk)
}

// Pop `n` values into a list ending in `acc`, keeping their push order; returns the new value stack (list . rest).
func xaeMresPop(n any, vs any, acc any) any {
	if (n <= 0) {
		return alCons(acc, vs)
	} else {
		return xaeMresPop(alWrap((n - 1)), alTail(vs), alCons(alHead(vs), acc))
	}
}

// Work items building a parameter list (reversed in `rps`) whose refinement predicates `(x T pred ...)` resolve in the
// parameter scope `psc`; every other parameter stays as written.
func xaeMresPr(rps any, psc any, wk any) any {
	if (rps == nil) {
		return wk
	} else {
		p := alHead(rps)
		return xaeMresPr(
			alTail(rps),
			psc,
			func() any { if (pairp(p) && pairp(alTail(p)) && pairp(alTail(alTail(p)))) { return alCons([]any{1, alHead(p)}, alCons([]any{1, alHead(alTail(p))}, alCons([]any{0, nth(2, p), psc}, alCons([]any{1, alTail(alTail(alTail(p)))}, alCons([]any{4}, alCons([]any{4}, alCons([]any{4}, wk))))))) }; return alCons([]any{1, p}, wk) }(),
		)
	}
}

// Work items building one parameter list value (an improper list stays as written).
func xaeMresPs(ps any, psc any, wk any) any {
	if (xaeMresLen(ps) < 0) {
		return alCons([]any{1, ps}, wk)
	} else {
		return xaeMresPr(reverse(ps), psc, alCons([]any{2, xaeMresLen(ps), nil}, wk))
	}
}

// Work items for a return type: a refinement `(T pred)` resolves `pred` with `result` in scope.
func xaeMresRt(rt any, psc any, wk any) any {
	if alTruthy(xaeMacRetRefinementP(rt)) {
		return alCons([]any{1, alHead(rt)}, alCons([]any{0, alHead(alTail(rt)), alPut(psc, "result", true)}, alCons([]any{2, 2, nil}, wk)))
	} else {
		return alCons([]any{1, rt}, wk)
	}
}

// Work items for a definition body: leading `requires`/`ensures`/`decreases` clauses followed by more forms keep their
// head (`result` in scope for `ensures` only), then every remaining form resolves in the parameter scope.
func xaeMresCb(xs any, psc any, racc any, wk any) any {
	if (pairp(xs) &&
		pairp(alTail(xs)) &&
		pairp(alHead(xs)) &&
		symbolp(caar(xs)) &&
		(xaeMresLen(alHead(xs)) >= 1) &&
		alTruthy(xaeMresCtrP(stringDowncase(alStr(caar(xs)))))) {
		return xaeMresCb(
			alTail(xs),
			psc,
			alCons([]any{
				6,
				alHead(xs),
				func() any { if alEqual(stringDowncase(alStr(caar(xs))), "ensures") { return alPut(psc, "result", true) }; return psc }(),
			}, racc),
			wk,
		)
	} else {
		return xaeMresRevon(racc, xaeMresXs(xs, psc, wk))
	}
}

// Work items for a def-family form: its name, a `-> T` return type and capability annotations stay; parameter
// refinements, a return refinement, contract clauses and the body resolve with the parameters in scope.
func xaeMresDef(x any, sc any, wk any) any {
	if (xaeMresLen(x) < 3) {
		return alCons([]any{1, x}, wk)
	} else {
		ps := nth(2, x)
		psc := xaeMacBindPs(ps, sc)
		rest := alTail(alTail(alTail(x)))
		hasr := (pairp(rest) &&
			symbolp(alHead(rest)) &&
			alEqual(alStr(alHead(rest)), "->") &&
			pairp(alTail(rest)) &&
			pairp(alTail(alTail(rest))))
		aft := func() any { if alTruthy(hasr) { return alTail(alTail(rest)) }; return rest }()
		hasc := alAnd(
			pairp(aft),
			func() any {
				return alAnd(xaeMresCapP(alHead(aft)), func() any { return pairp(alTail(aft)) })
			},
		)
		tl := xaeMresCb(
			func() any { if alTruthy(hasc) { return alTail(aft) }; return aft }(),
			psc,
			nil,
			alCons([]any{2, xaeMresLen(x), nil}, wk),
		)
		tl2 := func() any { if alTruthy(hasc) { return alCons([]any{1, alHead(aft)}, tl) }; return tl }()
		tl3 := func() any { if alTruthy(hasr) { return alCons([]any{1, alHead(rest)}, xaeMresRt(alHead(alTail(rest)), psc, tl2)) }; return tl2 }()
		return alCons([]any{1, alHead(x)}, alCons([]any{1, alHead(alTail(x))}, xaeMresPs(ps, psc, tl3)))
	}
}

// Work items for `(lambda params [-> T] body...)`: the parameters scope the refinements and the body.
func xaeMresLam(x any, sc any, wk any) any {
	if (xaeMresLen(x) < 2) {
		return alCons([]any{1, x}, wk)
	} else {
		ps := alHead(alTail(x))
		psc := xaeMacBindPs(ps, sc)
		aft := alTail(alTail(x))
		hasr := (pairp(aft) && symbolp(alHead(aft)) && alEqual(alStr(alHead(aft)), "->") && pairp(alTail(aft)))
		tl := xaeMresXs(
			func() any { if alTruthy(hasr) { return alTail(alTail(aft)) }; return aft }(),
			psc,
			alCons([]any{2, xaeMresLen(x), nil}, wk),
		)
		tl2 := func() any { if alTruthy(hasr) { return alCons([]any{1, alHead(aft)}, alCons([]any{1, alHead(alTail(aft))}, tl)) }; return tl }()
		return alCons([]any{1, alHead(x)}, xaeMresPs(ps, psc, tl2))
	}
}

// Let-binding loop: a `(name init)` binding resolves `init` in the outer scope `osc` (the growing scope `nsc` for
// `let*`) and binds `name`; any other shape stays and binds its name. Then the body resolves in the scope of every binder.
func xaeMresBn(bs any, osc any, isstar any, nsc any, racc any, nb any, x any, wk any) any {
	if (bs == nil) {
		return xaeMresRevon(
			racc,
			alCons([]any{2, nb, nil}, xaeMresXs(alTail(alTail(x)), nsc, alCons([]any{2, xaeMresLen(x), nil}, wk))),
		)
	} else {
		b := alHead(bs)
		if (pairp(b) && (xaeMresLen(b) == 2)) {
			return xaeMresBn(
				alTail(bs),
				osc,
				isstar,
				xaeMacBindOne(alHead(b), nsc),
				alCons([]any{2, 2, nil}, alCons([]any{0, alHead(alTail(b)), func() any { if alTruthy(isstar) { return nsc }; return osc }()}, alCons([]any{1, alHead(b)}, racc))),
				alWrap((nb + 1)),
				x,
				wk,
			)
		} else {
			return xaeMresBn(
				alTail(bs),
				osc,
				isstar,
				xaeMacBindOne(b, nsc),
				alCons([]any{1, b}, racc),
				alWrap((nb + 1)),
				x,
				wk,
			)
		}
	}
}

// Work items for `let`/`let*`/`par-let` (a malformed form stays as written).
func xaeMresLet(x any, isstar any, sc any, wk any) any {
	if ((xaeMresLen(x) < 2) || (xaeMresLen(alHead(alTail(x))) < 0)) {
		return alCons([]any{1, x}, wk)
	} else {
		return xaeMresBn(alHead(alTail(x)), sc, isstar, sc, []any{[]any{1, alHead(x)}}, 0, x, wk)
	}
}

// True for a `recv-match` timeout pattern `(:after ms ...)`.
func xaeMresAftP(pat any) any {
	return (pairp(pat) &&
		symbolp(alHead(pat)) &&
		(!(alHead(pat) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(pat))), ":after") &&
		pairp(alTail(pat)))
}

// Work items for one clause (mode 0 `cond`: every element; 1 `case`: keys stay; 2 `match` and 3 `recv-match`: the
// pattern stays and its names scope the arm, a `(:after ms)` timeout resolves in the outer scope).
func xaeMresCl(cl any, sc any, mode any, wk any) any {
	if (xaeMresLen(cl) < 1) {
		return alCons([]any{1, cl}, wk)
	} else if (mode == 0) {
		return alCons([]any{5, cl, sc}, wk)
	} else if (mode == 1) {
		return alCons([]any{1, alHead(cl)}, xaeMresXs(alTail(cl), sc, alCons([]any{2, xaeMresLen(cl), nil}, wk)))
	} else if ((mode == 3) && alTruthy(xaeMresAftP(alHead(cl)))) {
		return alCons([]any{1, caar(cl)}, alCons([]any{0, alHead(alTail(alHead(cl))), sc}, alCons([]any{1, alTail(alTail(alHead(cl)))}, alCons([]any{4}, alCons([]any{4}, xaeMresXs(alTail(cl), sc, alCons([]any{2, xaeMresLen(cl), nil}, wk)))))))
	} else {
		return alCons([]any{1, alHead(cl)}, xaeMresXs(
			alTail(cl),
			xaeMacClausePatLex(alHead(cl), sc),
			alCons([]any{2, xaeMresLen(cl), nil}, wk),
		))
	}
}

// Work items for the clauses (reversed in `rcls`), one value each, on top of `wk`.
func xaeMresClr(rcls any, sc any, mode any, wk any) any {
	if (rcls == nil) {
		return wk
	} else {
		return xaeMresClr(alTail(rcls), sc, mode, xaeMresCl(alHead(rcls), sc, mode, wk))
	}
}

// Work items resolving a proper list headed by the symbol named `hn`.
func xaeMresForm(x any, hn any, sc any, wk any) any {
	if alTruthy(xaeMresOpqP(hn)) {
		return alCons([]any{1, x}, wk)
	} else if alEqual(hn, "quasiquote") {
		if (xaeMresLen(x) == 2) {
			return alCons([]any{1, alHead(x)}, alCons([]any{3, alHead(alTail(x)), 0, sc}, alCons([]any{2, 2, nil}, wk)))
		} else {
			return alCons([]any{1, x}, wk)
		}
	} else if (alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) {
		return xaeMresLet(x, alEqual(hn, "let*"), sc, wk)
	} else if alEqual(hn, "lambda") {
		return xaeMresLam(x, sc, wk)
	} else if (alEqual(hn, "bind") || alEqual(hn, "mv-let")) {
		if (xaeMresLen(x) >= 3) {
			return alCons([]any{1, alHead(x)}, alCons([]any{1, alHead(alTail(x))}, alCons([]any{0, nth(2, x), sc}, xaeMresXs(
				alTail(alTail(alTail(x))),
				xaeMacBindPs(alHead(alTail(x)), sc),
				alCons([]any{2, xaeMresLen(x), nil}, wk),
			))))
		} else {
			return alCons([]any{1, x}, wk)
		}
	} else if (alEqual(hn, "def") ||
		alEqual(hn, "defun") ||
		alEqual(hn, "def-") ||
		alEqual(hn, "defun-local")) {
		return xaeMresDef(x, sc, wk)
	} else if alEqual(hn, "cond") {
		return alCons([]any{1, alHead(x)}, xaeMresClr(reverse(alTail(x)), sc, 0, alCons([]any{2, xaeMresLen(x), nil}, wk)))
	} else if (alEqual(hn, "case") || alEqual(hn, "match")) {
		if (xaeMresLen(x) >= 2) {
			return alCons([]any{1, alHead(x)}, alCons([]any{0, alHead(alTail(x)), sc}, xaeMresClr(
				reverse(alTail(alTail(x))),
				sc,
				func() any { if alEqual(hn, "case") { return 1 }; return 2 }(),
				alCons([]any{2, xaeMresLen(x), nil}, wk),
			)))
		} else {
			return alCons([]any{1, x}, wk)
		}
	} else if alEqual(hn, "recv-match") {
		return alCons([]any{1, alHead(x)}, xaeMresClr(reverse(alTail(x)), sc, 3, alCons([]any{2, xaeMresLen(x), nil}, wk)))
	} else if alTruthy(xaeMresSpfP(hn)) {
		return alCons([]any{6, x, sc}, wk)
	} else {
		return alCons([]any{5, x, sc}, wk)
	}
}

// Work items resolving one expression `x` in scope `sc`.
func xaeMresEx(x any, sc any, m any, cands any, wk any) any {
	if symbolp(x) {
		return alCons([]any{1, xaeMresSym(x, sc, m, cands)}, wk)
	} else if ((!pairp(x)) || (xaeMresLen(x) < 0)) {
		return alCons([]any{1, x}, wk)
	} else if ((alHead(x) == nil) || (!symbolp(alHead(x)))) {
		return alCons([]any{5, x, sc}, wk)
	} else {
		return xaeMresForm(x, stringDowncase(alStr(alHead(x))), sc, wk)
	}
}

// Work items walking quasiquote template `q` at nesting depth `d`: only the expressions of depth-0 unquote holes resolve.
func xaeMresQq(q any, d any, sc any, wk any) any {
	if (!pairp(q)) {
		return alCons([]any{1, q}, wk)
	} else {
		hd := alHead(q)
		hn := func() any { if (symbolp(hd) && (!(hd == nil))) { return stringDowncase(alStr(hd)) }; return "" }()
		one := (pairp(alTail(q)) && (alTail(alTail(q)) == nil))
		if (alTruthy(one) && (alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing"))) {
			return alCons([]any{1, hd}, alCons(func() any { if (d == 0) { return []any{0, alHead(alTail(q)), sc} }; return []any{3, alHead(alTail(q)), alWrap((d - 1)), sc} }(), alCons([]any{2, 2, nil}, wk)))
		} else if (alTruthy(one) && alEqual(hn, "quasiquote")) {
			return alCons([]any{1, hd}, alCons([]any{3, alHead(alTail(q)), alWrap((d + 1)), sc}, alCons([]any{2, 2, nil}, wk)))
		} else {
			return alCons([]any{3, hd, d, sc}, alCons([]any{3, alTail(q), d, sc}, alCons([]any{4}, wk)))
		}
	}
}

// Work-stack resolver (no native recursion over the output): item kinds 0 resolve an expression, 1 push a value,
// 2 build a list from the top n values, 3 walk a quasiquote template, 4 cons the top two values, 5 resolve every
// element of a list, 6 keep a list's head and resolve the rest. Returns the last value left.
func xaeMresRun(wk any, vs any, m any, cands any) any {
	if (wk == nil) {
		return alHead(vs)
	} else {
		it := alHead(wk)
		rem := alTail(wk)
		k := alHead(it)
		if (k == 0) {
			return xaeMresRun(xaeMresEx(alHead(alTail(it)), nth(2, it), m, cands, rem), vs, m, cands)
		} else if (k == 1) {
			return xaeMresRun(rem, alCons(alHead(alTail(it)), vs), m, cands)
		} else if (k == 2) {
			return xaeMresRun(rem, xaeMresPop(alHead(alTail(it)), vs, nth(2, it)), m, cands)
		} else if (k == 3) {
			return xaeMresRun(xaeMresQq(alHead(alTail(it)), nth(2, it), nth(3, it), rem), vs, m, cands)
		} else if (k == 4) {
			return xaeMresRun(rem, alCons(alCons(alHead(alTail(vs)), alHead(vs)), alTail(alTail(vs))), m, cands)
		} else if (k == 5) {
			return xaeMresRun(
				xaeMresXs(
					alHead(alTail(it)),
					nth(2, it),
					alCons([]any{2, xaeMresLen(alHead(alTail(it))), nil}, rem),
				),
				vs,
				m,
				cands,
			)
		} else {
			return xaeMresRun(
				alCons([]any{1, alHead(alHead(alTail(it)))}, xaeMresXs(
					alTail(alHead(alTail(it))),
					nth(2, it),
					alCons([]any{2, xaeMresLen(alHead(alTail(it))), nil}, rem),
				)),
				vs,
				m,
				cands,
			)
		}
	}
}

// Collects lowercase symbol names from a top-level import's :only list without raising on malformed input.
func xaeModImpOnlySet(syms any, acc any) any {
	if (syms == nil) {
		return alCons(true, acc)
	} else if (pairp(syms) && symbolp(alHead(syms)) && (!(alHead(syms) == nil))) {
		return xaeModImpOnlySet(alTail(syms), alPut(acc, stringDowncase(alStr(alHead(syms))), true))
	} else {
		return nil
	}
}

// Parses top-level import options to detect unqualified imports (:as absent) and any :only filter without raising.
func xaeModImpUnqualOpts(opts any, hasonly any, onlyset any) any {
	if (opts == nil) {
		return []any{true, hasonly, onlyset}
	} else if (!symbolp(alHead(opts))) {
		return nil
	} else {
		ks := stringDowncase(alStr(alHead(opts)))
		if alEqual(ks, ":as") {
			return nil
		} else if alEqual(ks, ":only") {
			if (alTruthy(hasonly) ||
				(!pairp(alTail(opts))) ||
				(!alTruthy(xaeProperListP(alHead(alTail(opts)))))) {
				return nil
			} else {
				os := xaeModImpOnlySet(alHead(alTail(opts)), map[any]any{})
				if (os == nil) {
					return nil
				} else {
					return xaeModImpUnqualOpts(alTail(alTail(opts)), true, alTail(os))
				}
			}
		} else {
			return nil
		}
	}
}

// Adds unqualified-imported exported type arities from one module into the top-level type map for struct parsing.
func xaeModImpAddTypes(ks any, expmap any, typmap any, hasonly any, onlyset any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		if (alHas(expmap, k) && ((hasonly == nil) || alHas(onlyset, k))) {
			ar0 := alGet(typmap, k)
			ar := func() any { if numberp(ar0) { return ar0 }; return 0 }()
			return xaeModImpAddTypes(alTail(ks), expmap, typmap, hasonly, onlyset, alPut(acc, k, ar))
		} else {
			return xaeModImpAddTypes(alTail(ks), expmap, typmap, hasonly, onlyset, acc)
		}
	}
}

// Extends top-level type arities with exported types brought into scope by an unqualified top-level (import ...).
func xaeModImpTypesStep(impform any, modmap any, typs any) any {
	if ((!alTruthy(xaeProperListP(impform))) ||
		(!pairp(alTail(impform))) ||
		(!symbolp(alHead(alTail(impform))))) {
		return typs
	} else {
		mrec := alGet(modmap, stringDowncase(alStr(alHead(alTail(impform)))))
		if (mrec == nil) {
			return typs
		} else {
			opts := xaeModImpUnqualOpts(alTail(alTail(impform)), nil, map[any]any{})
			if (opts == nil) {
				return typs
			} else {
				typmap := alAt(mrec, 2)
				return xaeModImpAddTypes(mapKeys(typmap), alAt(mrec, 0), typmap, alAt(opts, 1), alAt(opts, 2), typs)
			}
		}
	}
}

// Adds the names a top-level struct/data/type/trait declaration defines (type or trait name, constructor, predicate,
// accessors, updaters) to the top-level definition set, tracking unqualified imported types in source order so
// single-field structs referencing imported types parse accurately before collision checks.
func xaeModTopDeclDefs(forms any, modmap any, toptypes any, defs any) any {
	if (forms == nil) {
		return defs
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "import") {
				return xaeModTopDeclDefs(alTail(forms), modmap, xaeModImpTypesStep(f, modmap, toptypes), defs)
			} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
				hinfo := xaeParseTypeHdr(alHead(alTail(f)), "Struct error")
				sname := alAt(hinfo, 0)
				d0 := alPut(alPut(alPut(defs, sname, true), alCat("make-", sname), true), alCat(sname, "-p"), true)
				d1 := func() any {
					if alTruthy(xaeProperListP(f)) {
						fields := xaeModRawStructFields(alTail(alTail(f)), xaeTparamSet(alAt(hinfo, 2), map[any]any{}), toptypes)
						if alTruthy(xaeProperListP(fields)) {
							return xaeModAddStructDefs(sname, fields, d0)
						} else {
							return d0
						}
					} else {
						return d0
					}
				}()
				return xaeModTopDeclDefs(alTail(forms), modmap, toptypes, d1)
			} else if alEqual(hn, "data") {
				tname := alAt(xaeParseTypeHdr(alHead(alTail(f)), "Data error"), 0)
				return xaeModTopDeclDefs(
					alTail(forms),
					modmap,
					toptypes,
					alPut(alPut(defs, tname, true), alCat(tname, "-p"), true),
				)
			} else if alEqual(hn, "type") {
				aname := alAt(xaeParseTypeAliasHdr(alHead(alTail(f))), 0)
				return xaeModTopDeclDefs(alTail(forms), modmap, toptypes, alPut(defs, aname, true))
			} else if (alEqual(hn, "trait") &&
				pairp(alHead(alTail(f))) &&
				symbolp(alHead(alHead(alTail(f)))) &&
				(!(alHead(alHead(alTail(f))) == nil))) {
				return xaeModTopDeclDefs(
					alTail(forms),
					modmap,
					toptypes,
					alPut(defs, stringDowncase(alStr(alHead(alHead(alTail(f))))), true),
				)
			} else {
				return xaeModTopDeclDefs(alTail(forms), modmap, toptypes, defs)
			}
		} else {
			return xaeModTopDeclDefs(alTail(forms), modmap, toptypes, defs)
		}
	}
}

// Runs module collection, rewriting, and privacy/auth map construction, returning
// `#(rewritten-forms privmap top-unqual authcounts modmap)`.
func xaeExpandModulesWithPrivsU(forms any) any {
	outerTypes := xaeModPrescanTypes(forms, map[any]any{})
	modExptyps := xaeModPrescanModExptyps(forms, map[any]any{})
	col := xaeModCollectLoop(
		outerTypes,
		modExptyps,
		forms,
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
	)
	modmap := alAt(col, 0)
	privmap := xaeModBuildPrivmapLoop(mapKeys(modmap), modmap, map[any]any{})
	topdefs := xaeModTopDeclDefs(forms, modmap, alAt(col, 2), alAt(col, 1))
	topmfl := func() any { if (alLen(modmap) == 0) { return alCons(map[any]any{}, nil) }; return xaeMflModule(forms) }()
	env0 := []any{
		nil,
		topdefs,
		alAt(col, 2),
		alAt(col, 3),
		map[any]any{},
		map[any]any{},
		modmap,
		nil,
		alTail(topmfl),
		alHead(topmfl),
		map[any]any{},
		map[any]any{},
		outerTypes,
	}
	rwp := xaeModRwTopListU(outerTypes, forms, env0, nil, nil)
	authcounts := func() any { if (alLen(modmap) == 0) { return map[any]any{} }; return xaeModBuildAuthcounts(alHead(rwp), map[any]any{}) }()
	return []any{alHead(rwp), privmap, alTail(rwp), authcounts, modmap}
}

// Pass 1 of type prescanning: indexes struct, data, and type alias arities/bodies while rejecting alias name collisions.
func xaePrescanCollectLoop(forms any, smap any, sdSeen any, alSeen any, alNames any) any {
	if (forms == nil) {
		return alCons(smap, reverse(alNames))
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "progn") && alTruthy(xaeProperListP(f))) {
				return xaePrescanCollectLoop(append(alTail(f), alTail(forms)), smap, sdSeen, alSeen, alNames)
			} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct") || alEqual(hn, "data")) {
				hdr := alHead(alTail(f))
				if (symbolp(hdr) && (!(hdr == nil))) {
					nm := stringDowncase(alStr(hdr))
					if alHas(alSeen, nm) {
						return xaeRaise(alCat("Type error: duplicate type definition ", nm))
					} else {
						return xaePrescanCollectLoop(
							alTail(forms),
							xaeT21aPrescanCarrier(f, nm, nil, alPut(smap, alSym(alCat("__typ_decl:", nm)), 0)),
							alPut(sdSeen, nm, true),
							alSeen,
							alNames,
						)
					}
				} else if (pairp(hdr) &&
					symbolp(alHead(hdr)) &&
					(!(alHead(hdr) == nil)) &&
					(xaeProperListLenLoop(alTail(hdr), 0) > 0)) {
					nm := stringDowncase(alStr(alHead(hdr)))
					ar := xaeProperListLenLoop(alTail(hdr), 0)
					tps := xaeCollectSymStrs(alTail(hdr), nil)
					if alHas(alSeen, nm) {
						return xaeRaise(alCat("Type error: duplicate type definition ", nm))
					} else {
						return xaePrescanCollectLoop(
							alTail(forms),
							xaeT21aPrescanCarrier(
								f,
								nm,
								reverse(tps),
								xaeSmapAddAllTparams(
									alPut(alPut(smap, alSym(alCat("__typ_decl:", nm)), ar), alSym(alCat("__typ_params:", nm)), reverse(tps)),
									tps,
								),
							),
							alPut(sdSeen, nm, true),
							alSeen,
							alNames,
						)
					}
				} else {
					return xaePrescanCollectLoop(alTail(forms), smap, sdSeen, alSeen, alNames)
				}
			} else if alEqual(hn, "type") {
				if (!(xaeProperListLenLoop(f, 0) == 3)) {
					return xaeRaise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))")
				} else {
					hinfo := xaeParseTypeAliasHdr(alHead(alTail(f)))
					nm := alAt(hinfo, 0)
					ar := alAt(hinfo, 1)
					tps := alAt(hinfo, 2)
					rhs := nth(2, f)
					if alHas(alSeen, nm) {
						return xaeRaise(alCat("Type error: duplicate type alias ", nm))
					} else if alHas(sdSeen, nm) {
						return xaeRaise(alCat("Type error: duplicate type definition ", nm))
					} else {
						sm1 := alPut(alPut(alPut(alPut(smap, alSym("__xae_has_alias"), true), alSym(alCat("__typ_decl:", nm)), ar), alSym(alCat("__typ_params:", nm)), tps), alSym(alCat("__typ_alias:", nm)), []any{tps, rhs})
						return xaePrescanCollectLoop(alTail(forms), sm1, sdSeen, alPut(alSeen, nm, true), alCons(nm, alNames))
					}
				}
			} else {
				return xaePrescanCollectLoop(alTail(forms), smap, sdSeen, alSeen, alNames)
			}
		} else {
			return xaePrescanCollectLoop(alTail(forms), smap, sdSeen, alSeen, alNames)
		}
	}
}

// Pass 2 of type prescanning: validates every collected type alias RHS for boundness, arities, and expanded validity.
func xaePrescanValidateAliases(alNames any, smap any) any {
	if (alNames == nil) {
		return true
	} else {
		arec := xaeLookupAlias(alHead(alNames), smap)
		if (!(arec == nil)) {
			xaeValidateAndExpandRetType(
				alAt(arec, 1),
				smap,
				xaeTparamSet(alAt(arec, 0), map[any]any{}),
				xaeTparamSet(alAt(arec, 0), map[any]any{}),
			)
		} else {
			_ = true
		}
		return xaePrescanValidateAliases(alTail(alNames), smap)
	}
}

// Lenient type prescan for intermediate macro-expansion waves where macro-emitted types may not yet be expanded.
func xaePrescanTypeDeclsSoft(forms any, smap any) any {
	res := alCatchReturn(func() any {
		return alCons(xaeOkSentinel, alHead(xaePrescanCollectLoop(forms, smap, map[any]any{}, map[any]any{}, nil)))
	})
	if (pairp(res) && alEq(alHead(res), xaeOkSentinel)) {
		return alTail(res)
	} else {
		return smap
	}
}

// Pre-populates struct, data, and type alias declarations into smap and verifies alias acyclicity and well-formedness.
func xaePrescanTypeDeclsLoop(forms any, smap any) any {
	res := xaePrescanCollectLoop(forms, smap, map[any]any{}, map[any]any{}, nil)
	sm1 := alHead(res)
	alNames := alTail(res)
	if (!(alNames == nil)) {
		xaeAliasCheckAll(alNames, map[any]any{}, sm1)
		xaePrescanValidateAliases(alNames, sm1)
	} else {
		_ = true
	}
	return xaeT21aFinalizePrescan(reverse(alMapGetOr(sm1, alSym("__nt_names"), nil)), sm1)
}

