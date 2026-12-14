// [Alien pure view (go) | 220 fns, 0 structs | 0 effectful]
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
func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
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

// Rejects special forms and declarations from being used as thread-last (`->>`) pipeline steps.
func xalThreadBadHeadP(hn any) any {
	return (alEqual(hn, "quote") ||
		alEqual(hn, "__xa_vec_lit") ||
		alEqual(hn, "if") ||
		alEqual(hn, "cond") ||
		alEqual(hn, "case") ||
		alEqual(hn, "match") ||
		alEqual(hn, "recv-match") ||
		alEqual(hn, "if-some") ||
		alEqual(hn, "when-some") ||
		alEqual(hn, "if-match") ||
		alEqual(hn, "when-match") ||
		alEqual(hn, "pack-dyn") ||
		alEqual(hn, "let") ||
		alEqual(hn, "let*") ||
		alEqual(hn, "par-let") ||
		alEqual(hn, "mv-let") ||
		alEqual(hn, "bind") ||
		alEqual(hn, "lambda") ||
		alEqual(hn, "progn") ||
		alEqual(hn, "and") ||
		alEqual(hn, "or") ||
		alEqual(hn, "def") ||
		alEqual(hn, "defun") ||
		alEqual(hn, "def-") ||
		alEqual(hn, "defun-local") ||
		alEqual(hn, "struct") ||
		alEqual(hn, "defstruct") ||
		alEqual(hn, "newtype") ||
		alEqual(hn, "data") ||
		alEqual(hn, "module") ||
		alEqual(hn, "import") ||
		alEqual(hn, "export") ||
		alEqual(hn, "setq") ||
		alEqual(hn, "defvar") ||
		alEqual(hn, "while") ||
		alEqual(hn, "with-arena") ||
		alEqual(hn, "catch-return") ||
		alEqual(hn, "return-val") ||
		alEqual(hn, "values") ||
		alEqual(hn, "future") ||
		alEqual(hn, "map") ||
		alEqual(hn, "->>") ||
		alEqual(hn, "quasiquote") ||
		alEqual(hn, "unquote") ||
		alEqual(hn, "unquote-splicing") ||
		alEqual(hn, "defmacro") ||
		alEqual(hn, "nil") ||
		alEqual(hn, "t"))
}

// Fast scan checking whether any form in the program mentions the `->>` threading macro.
func xalHasThreadLoop(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if alEq(e, alSym("->>")) {
			return true
		} else if pairp(e) {
			return xalHasThreadLoop(alCons(alHead(e), alCons(alTail(e), rem)))
		} else {
			return xalHasThreadLoop(rem)
		}
	}
}

// Collects every symbol appearing in the program so fresh `->>` temp bindings (`__th_N`) cannot capture user vars.
func xalThreadUsedLoop(stk any, used any) any {
	if (stk == nil) {
		return used
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if symbolp(e) {
			return xalThreadUsedLoop(rem, alPut(used, stringDowncase(alStr(e)), true))
		} else if pairp(e) {
			return xalThreadUsedLoop(alCons(alHead(e), alCons(alTail(e), rem)), used)
		} else {
			return xalThreadUsedLoop(rem, used)
		}
	}
}

// Allocates the next hygienic `__th_N` temporary symbol not present in the program's used-symbol set.
func xalThreadFresh(n any, used any) (any, any, any) {
	nm := alCat("__th_", alStr(n))
	if alHas(used, nm) {
		return xalThreadFresh(alWrap((n + 1)), used)
	} else {
		return alSym(nm), alWrap((n + 1)), alPut(used, nm, true)
	}
}

// Appends the threaded temporary symbol as the last argument of one `->>` step (bare fn or call list).
func xalThreadApplyStep(st any, tsym any) any {
	if symbolp(st) {
		if ((st == nil) || alEq(st, true) || alTruthy(xalThreadBadHeadP(stringDowncase(alStr(st))))) {
			return alCons(nil, alCat("Invalid ->> step: ", formatSexp(st)))
		} else {
			return alCons(true, []any{st, tsym})
		}
	} else if (pairp(st) && alTruthy(xalProperListP(st))) {
		shd := alHead(st)
		if (pairp(shd) ||
			(symbolp(shd) &&
				(!(shd == nil)) &&
				(!(alEq(shd, true))) &&
				(!alTruthy(xalThreadBadHeadP(stringDowncase(alStr(shd))))))) {
			return alCons(true, append(st, []any{tsym}))
		} else {
			return alCons(nil, alCat("Invalid ->> step: ", formatSexp(st)))
		}
	} else {
		return alCons(nil, alCat("Invalid ->> step: ", formatSexp(st)))
	}
}

// Lowers a multi-step `->>` pipeline into a hygienic `let*` chain matching the compiler's `->>` expansion.
func xalThreadBuildLetstar(steps any, prevSym any, n any, used any, acc any) any {
	ar := xalThreadApplyStep(alHead(steps), prevSym)
	if (alHead(ar) == nil) {
		return alValues(nil, alTail(ar), n, used)
	} else if (alTail(steps) == nil) {
		return alValues(true, []any{alSym("let*"), reverse(acc), alTail(ar)}, n, used)
	} else {
		nsym, n1, u1 := xalThreadFresh(n, used)
		return xalThreadBuildLetstar(alTail(steps), nsym, n1, u1, alCons([]any{nsym, alTail(ar)}, acc))
	}
}

// Expands `->>` forms across a list of argument or body expressions while threading the hygiene counter.
func xalThreadExpandList(xs any, n any, used any, acc any) (any, any, any, any) {
	if (xs == nil) {
		return true, reverse(acc), n, used
	} else {
		ok, v, n1, u1 := xalThreadExpandExpr(alHead(xs), n, used)
		if (ok == nil) {
			return nil, v, n1, u1
		} else {
			return xalThreadExpandList(alTail(xs), n1, u1, alCons(v, acc))
		}
	}
}

// Expands `->>` forms inside `let`/`let*`/`par-let` initializer expressions.
func xalThreadExpandBnds(bnds any, n any, used any, acc any) (any, any, any, any) {
	if (bnds == nil) {
		return true, reverse(acc), n, used
	} else {
		b := alHead(bnds)
		if (pairp(b) && alTruthy(xalProperListP(b)) && (xalProperListLen(b) == 2)) {
			ok, rv, n1, u1 := xalThreadExpandExpr(alHead(alTail(b)), n, used)
			if (ok == nil) {
				return nil, rv, n1, u1
			} else {
				return xalThreadExpandBnds(alTail(bnds), n1, u1, alCons([]any{alHead(b), rv}, acc))
			}
		} else {
			return xalThreadExpandBnds(alTail(bnds), n, used, alCons(b, acc))
		}
	}
}

// Expands `->>` forms across all test and body expressions of `cond` clauses.
func xalThreadExpandCond(cls any, n any, used any, acc any) (any, any, any, any) {
	if (cls == nil) {
		return true, reverse(acc), n, used
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xalProperListP(cl))) {
			ok, cl2, n1, u1 := xalThreadExpandList(cl, n, used, nil)
			if (ok == nil) {
				return nil, cl2, n1, u1
			} else {
				return xalThreadExpandCond(alTail(cls), n1, u1, alCons(cl2, acc))
			}
		} else {
			return xalThreadExpandCond(alTail(cls), n, used, alCons(cl, acc))
		}
	}
}

// Expands `->>` forms inside `case` clause bodies without altering datum key lists.
func xalThreadExpandCase(cls any, n any, used any, acc any) (any, any, any, any) {
	if (cls == nil) {
		return true, reverse(acc), n, used
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xalProperListP(cl))) {
			ok, b2, n1, u1 := xalThreadExpandList(alTail(cl), n, used, nil)
			if (ok == nil) {
				return nil, b2, n1, u1
			} else {
				return xalThreadExpandCase(alTail(cls), n1, u1, alCons(alCons(alHead(cl), b2), acc))
			}
		} else {
			return xalThreadExpandCase(alTail(cls), n, used, alCons(cl, acc))
		}
	}
}

// Expands `->>` forms inside `match` `:when` guards and arm bodies while leaving patterns intact.
func xalThreadExpandMatch(cls any, n any, used any, acc any) (any, any, any, any) {
	if (cls == nil) {
		return true, reverse(acc), n, used
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xalProperListP(cl)) && pairp(alTail(cl))) {
			pat := alHead(cl)
			rest := alTail(cl)
			if (symbolp(alHead(rest)) &&
				alEqual(stringDowncase(alStr(alHead(rest))), ":when") &&
				pairp(alTail(rest)) &&
				pairp(alTail(alTail(rest)))) {
				ok, g2, n1, u1 := xalThreadExpandExpr(alHead(alTail(rest)), n, used)
				if (ok == nil) {
					return nil, g2, n1, u1
				} else {
					ok2, b2, n2, u2 := xalThreadExpandList(alTail(alTail(rest)), n1, u1, nil)
					if (ok2 == nil) {
						return nil, b2, n2, u2
					} else {
						return xalThreadExpandMatch(
							alTail(cls),
							n2,
							u2,
							alCons(alCons(pat, alCons(alHead(rest), alCons(g2, b2))), acc),
						)
					}
				}
			} else {
				ok, b2, n1, u1 := xalThreadExpandList(rest, n, used, nil)
				if (ok == nil) {
					return nil, b2, n1, u1
				} else {
					return xalThreadExpandMatch(alTail(cls), n1, u1, alCons(alCons(pat, b2), acc))
				}
			}
		} else {
			return xalThreadExpandMatch(alTail(cls), n, used, alCons(cl, acc))
		}
	}
}

// Recursively expands every `->>` expression into hygienic `let*` chains while skipping quoted datums.
func xalThreadExpandExpr(expr any, n any, used any) any {
	if (!pairp(expr)) {
		return alValues(true, expr, n, used)
	} else if (!alTruthy(xalProperListP(expr))) {
		if (symbolp(alHead(expr)) && alEqual(stringDowncase(alStr(alHead(expr))), "->>")) {
			return alValues(nil, "Malformed ->>: improper argument list", n, used)
		} else {
			return alValues(true, expr, n, used)
		}
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (!symbolp(hd)) {
			return xalThreadExpandList(expr, n, used, nil)
		} else {
			hn := stringDowncase(alStr(hd))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return alValues(true, expr, n, used)
			} else if alEqual(hn, "->>") {
				if (args == nil) {
					return alValues(nil, "Syntax error: ->> requires at least 1 argument", n, used)
				} else if (alTail(args) == nil) {
					return xalThreadExpandExpr(alHead(args), n, used)
				} else {
					tsym, n1, u1 := xalThreadFresh(n, used)
					ok, built, n2, u2 := xalThreadBuildLetstar(alTail(args), tsym, n1, u1, []any{[]any{tsym, alHead(args)}})
					if (ok == nil) {
						return alValues(nil, built, n2, u2)
					} else {
						return xalThreadExpandExpr(built, n2, u2)
					}
				}
			} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) &&
				pairp(args) &&
				alTruthy(xalProperListP(alHead(args)))) {
				ok, b2, n1, u1 := xalThreadExpandBnds(alHead(args), n, used, nil)
				if (ok == nil) {
					return alValues(nil, b2, n1, u1)
				} else {
					ok2, bd2, n2, u2 := xalThreadExpandList(alTail(args), n1, u1, nil)
					if (ok2 == nil) {
						return alValues(nil, bd2, n2, u2)
					} else {
						return alValues(true, alCons(hd, alCons(b2, bd2)), n2, u2)
					}
				}
			} else if ((alEqual(hn, "mv-let") || alEqual(hn, "bind")) && pairp(args) && pairp(alTail(args))) {
				ok, p2, n1, u1 := xalThreadExpandExpr(alHead(alTail(args)), n, used)
				if (ok == nil) {
					return alValues(nil, p2, n1, u1)
				} else {
					ok2, bd2, n2, u2 := xalThreadExpandList(alTail(alTail(args)), n1, u1, nil)
					if (ok2 == nil) {
						return alValues(nil, bd2, n2, u2)
					} else {
						return alValues(true, alCons(hd, alCons(alHead(args), alCons(p2, bd2))), n2, u2)
					}
				}
			} else if (alEqual(hn, "lambda") && pairp(args)) {
				rest := alTail(args)
				if (pairp(rest) &&
					alTruthy(xalArrowSymP(alHead(rest))) &&
					pairp(alTail(rest)) &&
					pairp(alTail(alTail(rest)))) {
					ok, bd2, n1, u1 := xalThreadExpandList(alTail(alTail(rest)), n, used, nil)
					if (ok == nil) {
						return alValues(nil, bd2, n1, u1)
					} else {
						return alValues(true, alCons(hd, alCons(alHead(args), alCons(alHead(rest), alCons(alHead(alTail(rest)), bd2)))), n1, u1)
					}
				} else {
					ok, bd2, n1, u1 := xalThreadExpandList(rest, n, used, nil)
					if (ok == nil) {
						return alValues(nil, bd2, n1, u1)
					} else {
						return alValues(true, alCons(hd, alCons(alHead(args), bd2)), n1, u1)
					}
				}
			} else if alEqual(hn, "cond") {
				ok, c2, n1, u1 := xalThreadExpandCond(args, n, used, nil)
				if (ok == nil) {
					return alValues(nil, c2, n1, u1)
				} else {
					return alValues(true, alCons(hd, c2), n1, u1)
				}
			} else if (alEqual(hn, "case") && pairp(args)) {
				ok, k2, n1, u1 := xalThreadExpandExpr(alHead(args), n, used)
				if (ok == nil) {
					return alValues(nil, k2, n1, u1)
				} else {
					ok2, c2, n2, u2 := xalThreadExpandCase(alTail(args), n1, u1, nil)
					if (ok2 == nil) {
						return alValues(nil, c2, n2, u2)
					} else {
						return alValues(true, alCons(hd, alCons(k2, c2)), n2, u2)
					}
				}
			} else if (alEqual(hn, "match") && pairp(args)) {
				ok, s2, n1, u1 := xalThreadExpandExpr(alHead(args), n, used)
				if (ok == nil) {
					return alValues(nil, s2, n1, u1)
				} else {
					ok2, c2, n2, u2 := xalThreadExpandMatch(alTail(args), n1, u1, nil)
					if (ok2 == nil) {
						return alValues(nil, c2, n2, u2)
					} else {
						return alValues(true, alCons(hd, alCons(s2, c2)), n2, u2)
					}
				}
			} else {
				ok, a2, n1, u1 := xalThreadExpandList(args, n, used, nil)
				if (ok == nil) {
					return alValues(nil, a2, n1, u1)
				} else {
					return alValues(true, alCons(hd, a2), n1, u1)
				}
			}
		}
	}
}

// Expands `->>` forms appearing inside parameter refinement predicates `(x ty pred)`.
func xalThreadExpandParams(ps any, n any, used any, acc any) (any, any, any, any) {
	if (ps == nil) {
		return true, reverse(acc), n, used
	} else {
		p := alHead(ps)
		if (pairp(p) && alTruthy(xalProperListP(p)) && (xalProperListLen(p) == 3)) {
			ok, pr2, n1, u1 := xalThreadExpandExpr(nth(2, p), n, used)
			if (ok == nil) {
				return nil, pr2, n1, u1
			} else {
				return xalThreadExpandParams(alTail(ps), n1, u1, alCons([]any{alHead(p), alHead(alTail(p)), pr2}, acc))
			}
		} else {
			return xalThreadExpandParams(alTail(ps), n, used, alCons(p, acc))
		}
	}
}

// Expands `->>` forms across a function's return refinement, contracts, and body after its parameter list.
func xalThreadExpandRest(rest any, n any, used any) any {
	if (pairp(rest) &&
		symbolp(alHead(rest)) &&
		alEqual(stringDowncase(alStr(alHead(rest))), "->") &&
		pairp(alTail(rest)) &&
		pairp(alTail(alTail(rest)))) {
		rt := alHead(alTail(rest))
		after := alTail(alTail(rest))
		ok, rt2, n1, u1 := func() any {
	if (pairp(rt) &&
		alTruthy(xalProperListP(rt)) &&
		(xalProperListLen(rt) == 2) &&
		pairp(alHead(alTail(rt)))) {
		okp, pr2, np, up := xalThreadExpandExpr(alHead(alTail(rt)), n, used)
		if (okp == nil) {
			return alValues(nil, pr2, np, up)
		} else {
			return alValues(true, []any{alHead(rt), pr2}, np, up)
		}
	} else {
		return alValues(true, rt, n, used)
	}
}()
		if (ok == nil) {
			return alValues(nil, rt2, n1, u1)
		} else if (pairp(after) && alTruthy(xalCapFormP(alHead(after))) && pairp(alTail(after))) {
			ok2, b2, n2, u2 := xalThreadExpandList(alTail(after), n1, u1, nil)
			if (ok2 == nil) {
				return alValues(nil, b2, n2, u2)
			} else {
				return alValues(true, alCons(alHead(rest), alCons(rt2, alCons(alHead(after), b2))), n2, u2)
			}
		} else {
			ok2, b2, n2, u2 := xalThreadExpandList(after, n1, u1, nil)
			if (ok2 == nil) {
				return alValues(nil, b2, n2, u2)
			} else {
				return alValues(true, alCons(alHead(rest), alCons(rt2, b2)), n2, u2)
			}
		}
	} else if (pairp(rest) && alTruthy(xalCapFormP(alHead(rest))) && pairp(alTail(rest))) {
		ok, b2, n1, u1 := xalThreadExpandList(alTail(rest), n, used, nil)
		if (ok == nil) {
			return alValues(nil, b2, n1, u1)
		} else {
			return alValues(true, alCons(alHead(rest), b2), n1, u1)
		}
	} else {
		return xalThreadExpandList(rest, n, used, nil)
	}
}

// Expands `->>` across all top-level functions, laws, and expressions while leaving type declarations untouched.
func xalThreadExpandTopLoop(forms any, n any, used any, acc any) any {
	if (forms == nil) {
		return alCons(true, reverse(acc))
	} else {
		f := alHead(forms)
		if (pairp(f) && alTruthy(xalProperListP(f)) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "struct") ||
				alEqual(hn, "defstruct") ||
				alEqual(hn, "data") ||
				alEqual(hn, "type") ||
				alEqual(hn, "export") ||
				alEqual(hn, "extern-c") ||
				alEqual(hn, "export-c")) {
				return xalThreadExpandTopLoop(alTail(forms), n, used, alCons(f, acc))
			} else if ((alEqual(hn, "def") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun-local")) &&
				pairp(alTail(f)) &&
				pairp(alTail(alTail(f))) &&
				alTruthy(xalProperListP(nth(2, f)))) {
				ok, ps2, n1, u1 := xalThreadExpandParams(nth(2, f), n, used, nil)
				if (ok == nil) {
					return alCons(nil, ps2)
				} else {
					ok2, r2, n2, u2 := xalThreadExpandRest(alTail(alTail(alTail(f))), n1, u1)
					if (ok2 == nil) {
						return alCons(nil, r2)
					} else {
						return xalThreadExpandTopLoop(
							alTail(forms),
							n2,
							u2,
							alCons(alCons(alHead(f), alCons(alHead(alTail(f)), alCons(ps2, r2))), acc),
						)
					}
				}
			} else if ((alEqual(hn, "law") || alEqual(hn, "bidi-law") || alEqual(hn, "verify-theorem")) &&
				(xalProperListLen(f) >= 5) &&
				symbolp(alHead(alTail(f))) &&
				alTruthy(xalProperListP(nth(2, f)))) {
				ok1, l2, n1, u1 := xalThreadExpandExpr(nth(3, f), n, used)
				if (ok1 == nil) {
					return alCons(nil, l2)
				} else {
					ok2, r2, n2, u2 := xalThreadExpandExpr(nth(4, f), n1, u1)
					if (ok2 == nil) {
						return alCons(nil, r2)
					} else {
						return xalThreadExpandTopLoop(
							alTail(forms),
							n2,
							u2,
							alCons(alCons(alHead(f), alCons(alHead(alTail(f)), alCons(nth(2, f), alCons(l2, alCons(r2, alTail(alTail(alTail(alTail(alTail(f)))))))))), acc),
						)
					}
				}
			} else {
				ok, f2, n1, u1 := xalThreadExpandExpr(f, n, used)
				if (ok == nil) {
					return alCons(nil, f2)
				} else {
					return xalThreadExpandTopLoop(alTail(forms), n1, u1, alCons(f2, acc))
				}
			}
		} else if (pairp(f) && symbolp(alHead(f)) && alEqual(stringDowncase(alStr(alHead(f))), "->>")) {
			return alCons(nil, "Malformed ->>: improper argument list")
		} else {
			return xalThreadExpandTopLoop(alTail(forms), n, used, alCons(f, acc))
		}
	}
}

// Top-level `->>` expansion pass running after module flattening so extractor and compiler desugar identically.
func xalExpandThreadForms(forms any) any {
	if (!alTruthy(xalHasThreadLoop([]any{forms}))) {
		return alCons(true, forms)
	} else {
		used := xalThreadUsedLoop([]any{forms}, map[any]any{})
		return xalThreadExpandTopLoop(forms, 1, used, nil)
	}
}

// Returns a 4-value failure tuple `(nil msg 0 0)` for `xal-translate-program`.
func xalFailMv4(msg any) (any, any, any, any) {
	return nil, msg, 0, 0
}

// Tests whether a pattern contains an `or` sub-pattern outside quoted data.
func xalPatHasOrP(pat any) any {
	if (!pairp(pat)) {
		return nil
	} else if (!alTruthy(xalProperListP(pat))) {
		return nil
	} else if (alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit"))) {
		return nil
	} else if alEq(alHead(pat), alSym("or")) {
		return true
	} else {
		return xalPatsHaveOrP(alTail(pat))
	}
}

// Tests whether any pattern in a list contains an `or` sub-pattern.
func xalPatsHaveOrP(pats any) any {
	if (!pairp(pats)) {
		return nil
	} else if alTruthy(xalPatHasOrP(alHead(pats))) {
		return true
	} else {
		return xalPatsHaveOrP(alTail(pats))
	}
}

// Counts the or-free disjuncts of a pattern, saturating at 129 so huge products are never built.
func xalPatDisjCount(pat any) any {
	if ((!pairp(pat)) ||
		(!alTruthy(xalProperListP(pat))) ||
		alEq(alHead(pat), alSym("quote")) ||
		alEq(alHead(pat), alSym("__xa_vec_lit"))) {
		return 1
	} else if alEq(alHead(pat), alSym("or")) {
		return xalPatDisjCountSum(alTail(pat), 0)
	} else {
		return xalPatDisjCountProd(alTail(pat), 1)
	}
}

// Saturating sum of the disjunct counts of `or` alternatives.
func xalPatDisjCountSum(alts any, acc any) any {
	if (acc > 128) {
		return 129
	} else if (alts == nil) {
		return acc
	} else {
		return xalPatDisjCountSum(alTail(alts), alWrap((acc + xalPatDisjCount(alHead(alts)))))
	}
}

// Saturating product of the disjunct counts of compound-pattern arguments (0 when an argument is an empty `or`).
func xalPatDisjCountProd(args any, acc any) any {
	if (acc == 0) {
		return 0
	} else if (acc > 128) {
		return 129
	} else if (args == nil) {
		return acc
	} else {
		return xalPatDisjCountProd(alTail(args), alWrap((acc * xalPatDisjCount(alHead(args)))))
	}
}

// Lists a pattern's or-free disjuncts, leftmost `or` varying slowest (the compiler's distribution order).
func xalPatDisjuncts(pat any) any {
	if ((!pairp(pat)) ||
		(!alTruthy(xalProperListP(pat))) ||
		alEq(alHead(pat), alSym("quote")) ||
		alEq(alHead(pat), alSym("__xa_vec_lit"))) {
		return []any{pat}
	} else if alEq(alHead(pat), alSym("or")) {
		return xalPatDisjunctsAlts(alTail(pat), nil)
	} else {
		return xalConsEach(alHead(pat), xalPatCombos(alTail(pat)))
	}
}

// Concatenates the disjuncts of each `or` alternative in order.
func xalPatDisjunctsAlts(alts any, racc any) any {
	if (alts == nil) {
		return reverse(racc)
	} else {
		return xalPatDisjunctsAlts(alTail(alts), xalRevAppend(xalPatDisjuncts(alHead(alts)), racc))
	}
}

// Cartesian product of the arguments' disjunct lists, leftmost argument varying slowest.
func xalPatCombos(args any) any {
	if (args == nil) {
		return []any{nil}
	} else {
		rest := xalPatCombos(alTail(args))
		return xalPatCombosEach(xalPatDisjuncts(alHead(args)), rest, nil)
	}
}

// Prefixes every combination in `rest` with each disjunct of the current argument, in order.
func xalPatCombosEach(ds any, rest any, racc any) any {
	if (ds == nil) {
		return reverse(racc)
	} else {
		return xalPatCombosEach(alTail(ds), rest, xalRevAppend(xalConsEach(alHead(ds), rest), racc))
	}
}

// Conses `x` onto every list in `xss`.
func xalConsEach(x any, xss any) any {
	if (xss == nil) {
		return nil
	} else {
		return alCons(alCons(x, alHead(xss)), xalConsEach(x, alTail(xss)))
	}
}

// Normalizes one match clause pattern: bare `else` -> `_`; nested `or`s distributed (empty `or`s are left for the
// validator to reject; more than 128 disjuncts fails closed like the compiler).
func xalMnormPat(pat any) any {
	if (symbolp(pat) && (!(pat == nil)) && alEqual(stringDowncase(alStr(pat)), "else")) {
		return alCons(true, alSym("_"))
	} else if (!alTruthy(xalPatHasOrP(pat))) {
		return alCons(true, pat)
	} else {
		n := xalPatDisjCount(pat)
		if (n == 0) {
			return alCons(true, pat)
		} else if (n > 128) {
			return alCons(nil, "Match error: or-pattern expansion exceeds 128 branches")
		} else {
			ds := xalPatDisjuncts(pat)
			return alCons(true, func() any { if (alTail(ds) == nil) { return alHead(ds) }; return alCons(alSym("or"), ds) }())
		}
	}
}

// Normalizes the pattern of every clause in a `match`/`recv-match` clause list (non-pattern entries kept).
func xalMnormClauses(cls any, racc any) any {
	if (cls == nil) {
		return alCons(true, reverse(racc))
	} else if (!pairp(cls)) {
		return alCons(true, xalRevAppend(racc, cls))
	} else if (!pairp(alHead(cls))) {
		return xalMnormClauses(alTail(cls), alCons(alHead(cls), racc))
	} else if (pairp(alHead(alHead(cls))) &&
		symbolp(alHead(alHead(alHead(cls)))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(alHead(cls))))), ":after")) {
		return xalMnormClauses(alTail(cls), alCons(alHead(cls), racc))
	} else {
		return xalLetOk(
			np(xalMnormPat(alHead(alHead(cls))))(),
			xalMnormClauses(alTail(cls), alCons(alCons(np, alTail(alHead(cls))), racc)),
		)
	}
}

// Normalizes the clause patterns of one `match`/`recv-match` form.
func xalMnormMatchForm(e any) any {
	if alEq(alHead(e), alSym("recv-match")) {
		return xalLetOk((ncls(xalMnormClauses(alTail(e), nil)))(), alCons(true, alCons(alHead(e), ncls)))
	} else if pairp(alTail(e)) {
		return xalLetOk(
			(ncls(xalMnormClauses(alTail(alTail(e)), nil)))(),
			alCons(true, alCons(alHead(e), alCons(alHead(alTail(e)), ncls))),
		)
	} else {
		return alCons(true, e)
	}
}

// Explicit-stack rewriter applying `xal-mnorm-match-form` to every `match`/`recv-match` in an expression tree;
// quoted data and `case` clause key datum lists are left untouched. Returns `(t . expr)` or `(nil . err)`.
func xalMnormEval(e any, kstk any) any {
	if ((!pairp(e)) ||
		(!alTruthy(xalProperListP(e))) ||
		alEq(alHead(e), alSym("quote")) ||
		alEq(alHead(e), alSym("__xa_vec_lit")) ||
		alEq(alHead(e), alSym("quasiquote"))) {
		return xalMnormCont(alCons(true, e), kstk)
	} else if (alEq(alHead(e), alSym("case")) && pairp(alTail(e))) {
		return xalMnormEval(alHead(alTail(e)), alCons([]any{[]any{alHead(e)}, alTail(alTail(e)), true}, kstk))
	} else {
		r := func() any { if (alEq(alHead(e), alSym("match")) || alEq(alHead(e), alSym("recv-match"))) { return xalMnormMatchForm(e) }; return alCons(true, e) }()
		if (alHead(r) == nil) {
			return r
		} else {
			return xalMnormEval(alHead(alTail(r)), alCons([]any{nil, alTail(alTail(r)), nil}, kstk))
		}
	}
}

// Continuation step of `xal-mnorm-eval` rebuilding normalized lists bottom-up while keeping `case` key datums verbatim.
func xalMnormCont(res any, kstk any) any {
	if (alHead(res) == nil) {
		return res
	} else if (kstk == nil) {
		return res
	} else {
		fr := alHead(kstk)
		done := alCons(alTail(res), alAt(fr, 0))
		todo := alAt(fr, 1)
		isCase := alAt(fr, 2)
		if (todo == nil) {
			return xalMnormCont(alCons(true, reverse(done)), alTail(kstk))
		} else if alTruthy(isCase) {
			cl := alHead(todo)
			rem := alTail(todo)
			if (pairp(cl) && alTruthy(xalProperListP(cl)) && pairp(alTail(cl))) {
				return xalMnormEval(
					alHead(alTail(cl)),
					alCons([]any{[]any{alHead(cl)}, alTail(alTail(cl)), nil}, alCons([]any{done, rem, true}, alTail(kstk))),
				)
			} else {
				return xalMnormCont(alCons(true, cl), alCons([]any{done, rem, true}, alTail(kstk)))
			}
		} else {
			return xalMnormEval(alHead(todo), alCons([]any{done, alTail(todo), nil}, alTail(kstk)))
		}
	}
}

// Packs a 4-slot failure vector `(vec nil msg 0 0)` for arena-wrapped translation steps.
func xalFailVec4(msg any) any {
	return []any{nil, msg, 0, 0}
}

// Push all defun bodies and `requires`/`ensures`/`decreases` clauses onto one flat worklist for shared static soundness gates.
func xalCollectStkFromDefuns(defuns any, acc any) any {
	if (defuns == nil) {
		return acc
	} else {
		drec := alHead(defuns)
		return xalCollectStkFromDefuns(
			alTail(defuns),
			xalRevAppend(
				alAt(drec, 6),
				xalRevAppend(alAt(drec, 7), xalRevAppend(alAt(drec, 8), xalRevAppend(alAt(drec, 2), acc))),
			),
		)
	}
}

// Push both sides of every parsed law onto the shared static-validation expression worklist.
func xalCollectStkFromLaws(laws any, acc any) any {
	if (laws == nil) {
		return acc
	} else {
		f := alHead(laws)
		return xalCollectStkFromLaws(alTail(laws), alCons(nth(3, f), alCons(nth(4, f), acc)))
	}
}

// Runs all static soundness and hygiene gates (duplicates, collisions, matches, div0, typed-vecs, type topo-sort).
func xalTranslateValidate(tdecls any, defuns any, laws any, topOther any, tenv any) any {
	stk0 := xalRevAppend(topOther, nil)
	stk1 := xalCollectStkFromLaws(laws, stk0)
	stk2 := xalCollectStkFromDefuns(defuns, stk1)
	return xalLetOk(
		(_dup(xalCheckDupTdeclsLoop(tdecls, map[any]any{}, map[any]any{})))(
			_col(xalCheckLeanCollisions(tdecls, defuns, laws, tenv)),
			_mat(xalCheckMatchDupsLoop(stk2, tenv)),
			_dz(xalCheckDiv0Loop(stk2)),
			_iv(xalCheckI64vecParsed(defuns, laws, topOther, tenv)),
			_in(xalCheckIntnumParsed(defuns, laws, topOther, tenv)),
		),
		xalTopoSortTdecls(tdecls),
	)
}

// PROOF-2: a function with `requires` carries a proof obligation at every call site, which only the
// typed extraction generates (_h_req).  An untyped function (extracted to the AVal model) that calls
// or references such a function would silently skip the obligation, so fail closed (same rule as
// alien-verify: "cannot call typed/contracted function ... from untyped function").
// Lists functions whose preconditions or proof-carrying signatures require a checked caller.
func xalCollectReqNames(defuns any, tenv any, acc any) any {
	if (defuns == nil) {
		return acc
	} else if ((!(alAt(alHead(defuns), 6) == nil)) || alTruthy(xalT14SignatureProofP(alHead(defuns), tenv))) {
		return xalCollectReqNames(alTail(defuns), tenv, alPut(acc, alAt(alHead(defuns), 0), true))
	} else {
		return xalCollectReqNames(alTail(defuns), tenv, acc)
	}
}

// Scans an untyped function body for any call or reference to a precondition-bearing function.
func xalFindReqMention(stk any, reqs any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		if (e == nil) {
			return xalFindReqMention(alTail(stk), reqs)
		} else if symbolp(e) {
			if alHas(reqs, e) {
				return e
			} else {
				return xalFindReqMention(alTail(stk), reqs)
			}
		} else if pairp(e) {
			return xalFindReqMention(alCons(alHead(e), alCons(alTail(e), alTail(stk))), reqs)
		} else if vecp(e) {
			return xalFindReqMention(alTail(stk), reqs)
		} else {
			return xalFindReqMention(alTail(stk), reqs)
		}
	}
}

// Enforces PROOF-2 by rejecting untyped functions that call or mention functions with unchecked `requires` contracts.
func xalCheckUntypedReqCalls(defuns any, tsigs any, reqs any) any {
	if (defuns == nil) {
		return alCons(true, nil)
	} else if alHas(tsigs, alAt(alHead(defuns), 0)) {
		return xalCheckUntypedReqCalls(alTail(defuns), tsigs, reqs)
	} else {
		hit := xalFindReqMention(alAt(alHead(defuns), 2), reqs)
		if (hit == nil) {
			return xalCheckUntypedReqCalls(alTail(defuns), tsigs, reqs)
		} else {
			return alCons(nil, alCat("Lean verify error: untyped function '", alStr(alAt(alHead(defuns), 0)), "' calls or references '", alStr(hit), "' which has requires or a proof-carrying signature; add type annotations to the caller so the precondition is checked"))
		}
	}
}

// Reject precondition-bearing references in laws: their AVal backend has no call-site proof arguments.
// local
func xalCheckLawReqCalls(laws []any, reqs map[AlSym]bool) struct{ Head bool; Tail any } {
	if (laws == nil) {
		return struct{ Head bool; Tail any }{Head: true, Tail: nil}
	} else {
		law := alHead(laws)
		hit := xalFindReqMention([]any{nth(3, law), nth(4, law)}, reqs)
		if (hit == nil) {
			return xalCheckLawReqCalls(alTail(laws), reqs)
		} else {
			return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("Lean verify error: law '", alStr(nth(1, law)), "' calls or references '", alStr(hit), "' which has requires; use a typed ensures instead")}
		}
	}
}

// Returns the theorem name declared on the line starting at i (`theorem n` or `@[attr] theorem n`), or nil.
// local
func xalLineTheoremName(s string, i int64, eol int64) any {
	atP := stringEqAt(s, i, "@[")
	k := func() any {
		if alTruthy(stringEqAt(s, i, "theorem ")) {
			return alWrap((i + 8))
		} else if alTruthy(atP) {
			j := stringFind(s, "] theorem ", i)
			if ((j >= 0) && (j < eol)) {
				return alWrap((j + 10))
			} else {
				return -1
			}
		} else {
			return -1
		}
	}()
	if (k < 0) {
		return nil
	} else {
		e := stringFind(s, " ", k)
		if ((e < 0) || (e > eol) || (e == k)) {
			return nil
		} else {
			return alSub(s, k, e)
		}
	}
}

// Renders one `#print axioms` line per name, in reverse list order onto acc.
// local
func xalAxiomAuditLines(names []string, acc []string) []string {
	if (names == nil) {
		return acc
	} else {
		return xalAxiomAuditLines(alTail(names), alCons(alCat("#print axioms ", alHead(names), "\n"), acc))
	}
}

// Collects, in reverse order, the public theorem names declared at line starts of s from byte i on.
// local
func xalCollectTheoremNames(s string, i int64, acc []string) []string {
	if (i >= alLen(s)) {
		return acc
	} else {
		nl := bytesFindByte(s, i, 10)
		eol := func() any { if (nl < 0) { return alLen(s) }; return nl }()
		nm := xalLineTheoremName(s, i, eol)
		acc2 := func() any { if (nm == nil) { return acc }; return alCons(nm, acc) }()
		if (nl < 0) {
			return acc2
		} else {
			return xalCollectTheoremNames(s, alWrap((nl + 1)), acc2)
		}
	}
}

// Renders a `#print axioms` line for each inlined prelude theorem when the body already audits its own theorems,
// so a file that carries any audit command audits every public theorem it declares (full-coverage proof gate).
// local
func xalPreludeAxiomAudits(sPre string, body string, usePre any) string {
	if (alTruthy(usePre) || (!(alTruthy(xalStrContainsP(body, "\n#print axioms "))))) {
		return ""
	} else {
		rnames := xalCollectTheoremNames(sPre, 0, nil)
		if (rnames == nil) {
			return ""
		} else {
			return alCat("-- Axiom audits of the inlined prelude theorems\n", stringJoin(xalAxiomAuditLines(rnames, nil), ""), "\n")
		}
	}
}

// Runs call-graph/SCC/fuel analysis and emits the Lean 4 namespace with either inline prelude or AlienPrelude .olean import;
// `rec-preds` is the Lean text of the Wave-T15 record shape predicates, emitted after the type declarations.
func xalTranslateEmitOpts(modName any, defuns any, tdeclsOrd any, laws any, defMap any, tenv any, usePre any, recPreds any) any {
	cg := xalBuildCallgraphLoop(defuns, defMap, map[any]any{})
	cyc := xalFindCycles(defuns, cg)
	nf, mut := xalFuelClosures(cg, cyc)
	nonf, mutf, wrapf := xalSplitDefunsLoop(defuns, nf, mut, nil, nil, nil)
	nonfOrd := xalTopoSort(nonf, cg)
	wrapfOrd := xalTopoSort(wrapf, cg)
	cgNoself := xalBuildNoselfCgLoop(mutf, cg, map[any]any{})
	mutfOrd := xalTopoSort(mutf, cgNoself)
	sPre := func() any {
		if alEq(usePre, alSym("open")) {
			return xalEmitPreludeOpen(modName)
		} else if alTruthy(usePre) {
			return xalEmitPreludeImport(modName)
		} else {
			return xalEmitPrelude(modName)
		}
	}()
	sTypes := xalEmitTypeDeclsLoop(tdeclsOrd, xalTenvSmap(tenv), xalTenvDmap(tenv), nil)
	nonfRes := xalEmitNonfuelDefunsLoop(nonfOrd, nf, map[any]any{}, tenv, cg, nil)
	if (alAt(nonfRes, 0) == nil) {
		return []any{nil, alAt(nonfRes, 1), 0, 0}
	} else {
		sNonf := alAt(nonfRes, 1)
		tsigs1 := alAt(nonfRes, 2)
		sMut := func() any {
			if (mutf == nil) {
				return ""
			} else if (alTail(mutf) == nil) {
				return xalEmitMutualDefun(alHead(mutf), nf, tenv)
			} else {
				return alCat("mutual\n", xalEmitDefunsLoop(mutf, 2, nf, tenv, nil), "end\n\n")
			}
		}()
		sWrap := xalEmitDefunsLoop(wrapfOrd, 3, nf, tenv, nil)
		mutTRes := xalEmitRecTypedLoop(mutfOrd, cyc, cg, nf, tsigs1, tenv, nil)
		if (alAt(mutTRes, 0) == nil) {
			return []any{nil, alAt(mutTRes, 1), 0, 0}
		} else {
			wrapTRes := xalEmitRecTypedLoop(wrapfOrd, cyc, cg, nf, alAt(mutTRes, 2), tenv, nil)
			if (alAt(wrapTRes, 0) == nil) {
				return []any{nil, alAt(wrapTRes, 1), 0, 0}
			} else {
				reqs := xalCollectReqNames(defuns, tenv, map[any]any{})
				rq := xalLetOk(
					(_c(xalT14CheckUntypedCtors(defuns, alAt(wrapTRes, 2), tenv)))(),
					func() any {
						if (alLen(reqs) == 0) {
							return alCons(true, nil)
						} else {
							return xalLetOk(
								(_r(xalCheckLawReqCalls(laws, reqs)))(),
								xalCheckUntypedReqCalls(defuns, alAt(wrapTRes, 2), reqs),
							)
						}
					}(),
				)
				if (alHead(rq) == nil) {
					return []any{nil, alTail(rq), 0, 0}
				} else {
					sRecT := alCat(alAt(mutTRes, 1), alAt(wrapTRes, 1))
					sLaws := xalEmitLawsLoop(laws, nf, defMap, cg, tenv, nil)
					body := bytesConcat([]any{sTypes, recPreds, sNonf, sMut, sWrap, sRecT, sLaws})
					out := bytesConcat([]any{sPre, body, xalPreludeAxiomAudits(sPre, body, usePre), "end ", modName, "\n"})
					dcnt := xalProperListLen(defuns)
					lcnt := xalCountLines(out)
					return []any{true, out, dcnt, lcnt}
				}
			}
		}
	}
}

// Runs call-graph/SCC/fuel analysis and emits the standalone Lean 4 namespace with inline prelude.
func xalTranslateEmit(modName any, defuns any, tdeclsOrd any, laws any, defMap any, tenv any) any {
	return xalTranslateEmitOpts(modName, defuns, tdeclsOrd, laws, defMap, tenv, nil, "")
}

// Test for a possible normalizer target before rebuilding ordinary programs. Dotted and quoted data can
// trigger the slow path, but no match/recv-match head that the rewriter could visit is missed.
// local
func xalMnormNeededP(e any, pending []any) bool {
	if pairp(e) {
		hd := alHead(e)
		return (alEq(hd, alSym("match")) ||
			alEq(hd, alSym("recv-match")) ||
			alTruthy(func() any { if pairp(hd) { return xalMnormNeededP(hd, alCons(alTail(e), pending)) }; return xalMnormNeededP(alTail(e), pending) }()))
	} else if (pending == nil) {
		return nil
	} else {
		return xalMnormNeededP(alHead(pending), alTail(pending))
	}
}

// Name of a top-level definition form (generic `(name a !e)` headers included), or nil for any other form.
// local
func xalRootsDefName(f any) any {
	if (pairp(f) &&
		pairp(alTail(f)) &&
		(alEq(alHead(f), alSym("def")) ||
			alEq(alHead(f), alSym("def-")) ||
			alEq(alHead(f), alSym("defun")) ||
			alEq(alHead(f), alSym("defun-local")))) {
		h := alHead(alTail(f))
		if symbolp(h) {
			return h
		} else if (pairp(h) && symbolp(alHead(h))) {
			return alHead(h)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Indexes the definitions of a flattened program by name.
// local
func xalRootsDefMap(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		nm := xalRootsDefName(alHead(forms))
		return xalRootsDefMap(
			alTail(forms),
			func() any { if (nm == nil) { return acc }; return alPut(acc, nm, alHead(forms)) }(),
		)
	}
}

// Definition names matching one requested root: the exact name, or a module-qualified `m/name` for `name`.
// local
func xalRootsMatches(root any, keys any, acc any) any {
	if (keys == nil) {
		return acc
	} else {
		k := alStr(alHead(keys))
		hit := (alEqual(k, root) ||
			((alLen(k) > alLen(root)) &&
				alEqual(alSub(k, alWrap((alLen(k) - alWrap((alLen(root) + 1)))), alLen(k)), alCat("/", root))))
		return xalRootsMatches(
			root,
			alTail(keys),
			func() any { if alTruthy(hit) { return alCons(alHead(keys), acc) }; return acc }(),
		)
	}
}

// Resolves every root to exactly one definition, failing closed on a missing or ambiguous name.
// local
func xalRootsResolveAll(roots any, keys any, acc any) any {
	if (roots == nil) {
		return alCons(true, reverse(acc))
	} else {
		ms := xalRootsMatches(alHead(roots), keys, nil)
		if (ms == nil) {
			return alCons(nil, alCat("--roots: no definition named ", alHead(roots)))
		} else if (!(alTail(ms) == nil)) {
			return alCons(nil, alCat("--roots: ambiguous definition name ", alHead(roots)))
		} else {
			return xalRootsResolveAll(alTail(roots), keys, alCons(alHead(ms), acc))
		}
	}
}

// Marks every definition reachable from the worklist: any symbol occurring in a kept body that names a definition
// is kept (a conservative over-approximation of the call graph, so no callee is ever dropped).
// local
func xalRootsClose(stk any, defs any, keep any) any {
	if (stk == nil) {
		return keep
	} else {
		x := alHead(stk)
		rest := alTail(stk)
		if pairp(x) {
			return xalRootsClose(alCons(alHead(x), alCons(alTail(x), rest)), defs, keep)
		} else if vecp(x) {
			return xalRootsClose(xalRevAppend(reverse(xalVecToList(x)), rest), defs, keep)
		} else if (symbolp(x) && (!(x == nil)) && alHas(defs, x) && (!(alHas(keep, x)))) {
			return xalRootsClose(alCons(alGet(defs, x), rest), defs, alPut(keep, x, true))
		} else {
			return xalRootsClose(rest, defs, keep)
		}
	}
}

// Keeps every non-definition form and exactly the definitions reachable from the roots, in source order.
// local
func xalRootsFilter(forms any, keep any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		nm := xalRootsDefName(alHead(forms))
		return xalRootsFilter(
			alTail(forms),
			keep,
			func() any { if ((nm == nil) || alHas(keep, nm)) { return alCons(alHead(forms), acc) }; return acc }(),
		)
	}
}

// `--roots` slicing: prunes a flattened program to the call-graph closure of the named roots, failing closed on an
// unknown root and re-running the non-UTF-8 literal check over what is kept (only pruned code may hold such bytes).
func xalRootsPrune(forms any, roots any) any {
	defs := xalRootsDefMap(forms, map[any]any{})
	return xalLetOk(
		(resolved(xalRootsResolveAll(roots, mapKeys(defs), nil)))(),
		func() any {
			keep := xalRootsClose(
				xalListMap(
					func(k any) any {
						return alGet(defs, k)
					},
					resolved,
				),
				defs,
				xalRootsMark(resolved, map[any]any{}),
			)
			kept := xalRootsFilter(forms, keep, nil)
			if alTruthy(xalHasNonUtf8P([]any{kept})) {
				return alCons(nil, xalNonUtf8Msg())
			} else {
				return alCons(true, kept)
			}
		}(),
	)
}

// Seeds the reachability set with the resolved roots themselves.
// local
func xalRootsMark(names any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		return xalRootsMark(alTail(names), alPut(acc, alHead(names), true))
	}
}

// End-to-end AST-to-Lean 4 pipeline with optional precompiled AlienPrelude import (for --self-test).
func xalTranslateProgramOpts(forms0 any, modName any, usePre any) any {
	return xalTranslateProgramRoots(forms0, modName, usePre, nil)
}

// Pipeline core: `roots` (a list of definition names, or nil for the whole program) slices the flattened program
// before the purity audit, so only the named definitions and their callees must have a Lean model.
func xalTranslateProgramRoots(forms0 any, modName any, usePre any, roots any) any {
	return xalLetOkOr(
		xalFailMv4,
		(_internal(
			func() any {
				if alTruthy(xalHasSymLoop([]any{forms0}, alSym("__xat_match_field"))) {
					return alCons(nil, "Type error: reserved ADT field marker")
				} else if (!(xalT15FindSym([]any{forms0}, "__xal_t18_") == nil)) {
					return alCons(nil, "Reserved extractor name is not allowed in source: __xal_t18_")
				} else {
					return alCons(true, nil)
				}
			}(),
		))(
			t21af(xalT21aDesugar(forms0)),
			rf0(xalT21RefineDesugar(t21af)),
			t18f(xalT18aDesugar(xalMvBoxForms(rf0))),
			nforms(func() any { if alTruthy(xalMnormNeededP(t18f, nil)) { return xalMnormEval(t18f, nil) }; return alCons(true, t18f) }()),
			_pc(xalT9cPrecheckRaw(nforms)),
			mforms(xalExpandModules(nforms)),
			t21f(xalT21DynDesugar(mforms, nforms, roots)),
			t18bf(xalT18bDesugar(t21f, roots)),
			t15(xalT15Desugar(t18bf)),
			tforms(xalT9cDesugar(alAt(t15, 0))),
			forms1(xalExpandThreadForms(tforms)),
			forms(func() any { if (roots == nil) { return alCons(true, forms1) }; return xalRootsPrune(forms1, roots) }()),
			pinfo(xalVerifyPurityAndParse(forms)),
		),
		func() any {
			parsed := alTail(pinfo)
			defuns, tdecls0, laws, defMap, tenv00, topOther := xalCollectParsedLoop(
			parsed,
			nil,
			nil,
			nil,
			nil,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
		)
			tdecls, tenv0 := xalT21aResolveTenv(tdecls0, tenv00)
			tenv := xalTenvWithRmap(tenv0, alAt(t15, 2))
			vres := func() any {
				// with-arena
				return xalTranslateValidate(tdecls, defuns, laws, topOther, tenv)
			}()
			if (alHead(vres) == nil) {
				return alValues(nil, alTail(vres), 0, 0)
			} else {
				t14 := xalT14CheckUnextracted(parsed, topOther, defuns, tenv, xalT12CtorRefNames(forms))
				if (alHead(t14) == nil) {
					return alValues(nil, alTail(t14), 0, 0)
				} else {
					r := xalTranslateEmitOpts(modName, defuns, alTail(vres), laws, defMap, tenv, usePre, alAt(t15, 1))
					return alValues(alAt(r, 0), alAt(r, 1), alAt(r, 2), alAt(r, 3))
				}
			}
		}(),
	)
}

// End-to-end AST-to-Lean 4 pipeline: module expansion, `->>` desugaring, purity/soundness audits, and standalone emission.
func xalTranslateProgram(forms0 any, modName any) any {
	return xalTranslateProgramOpts(forms0, modName, nil)
}

// Lowercased head symbol of a list form; the empty string marks anything that is not a symbol-headed list.
// local
func xalT9cHead(f any) string {
	if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil))) {
		return stringDowncase(alStr(alHead(f)))
	} else {
		return ""
	}
}

// Push vector elements onto a worklist so the reserved-namespace scan inspects vector literals too.
// local
func xalT9cPushVec(v any, i int64, stk []any) []any {
	if (i < 0) {
		return stk
	} else {
		return xalT9cPushVec(v, alWrap((i - 1)), alCons(alAt(v, i), stk))
	}
}

// First symbol anywhere in the worklist that invades the generated `__xat_` namespace, or nil when user code
// leaves the reserved namespace alone.
// local
func xalT9cReservedHit(stk []any) *string {
	if (stk == nil) {
		return nil
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		alTruthy(xalStrContainsP(stringDowncase(alStr(alHead(stk))), "__xat_"))) {
		return alStr(alHead(stk))
	} else if pairp(alHead(stk)) {
		return xalT9cReservedHit(alCons(caar(stk), alCons(cdar(stk), alTail(stk))))
	} else if vecp(alHead(stk)) {
		return xalT9cReservedHit(xalT9cPushVec(alHead(stk), alWrap((alLen(alHead(stk)) - 1)), alTail(stk)))
	} else {
		return xalT9cReservedHit(alTail(stk))
	}
}

// Reports whether any `!`-sigil symbol occurs in a form, the gate that keeps trait methods and impl members pure.
// local
func xalT9cHasBang(stk []any) bool {
	if (stk == nil) {
		return nil
	} else if alTruthy(xalSymBangP(alHead(stk))) {
		return true
	} else if pairp(alHead(stk)) {
		return xalT9cHasBang(alCons(caar(stk), alCons(cdar(stk), alTail(stk))))
	} else {
		return xalT9cHasBang(alTail(stk))
	}
}

// A 2+-element list anywhere in a def header tail is the `(tyvar Trait ...)` marker of a constrained generic.
// local
func xalT9cHasConstraintP(xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if (pairp(alHead(xs)) &&
		alTruthy(xalProperListP(alHead(xs))) &&
		(xalProperListLen(alHead(xs)) >= 2)) {
		return true
	} else {
		return xalT9cHasConstraintP(alTail(xs))
	}
}

// Classifies a form as one of the three T9C constructs, returning nil for every ordinary top-level form.
// local
func xalT9cKind(f any) any {
	hn := xalT9cHead(f)
	if alEqual(hn, "trait") {
		return alSym("trait")
	} else if alEqual(hn, "impl") {
		return alSym("impl")
	} else if ((alEqual(hn, "def") ||
			alEqual(hn, "def-") ||
			alEqual(hn, "defun") ||
			alEqual(hn, "defun-local")) &&
		pairp(alTail(f)) &&
		pairp(alHead(alTail(f))) &&
		alTruthy(xalProperListP(alHead(alTail(f)))) &&
		alTruthy(xalT9cHasConstraintP(alTail(alHead(alTail(f)))))) {
		return alSym("generic")
	} else {
		return nil
	}
}

// Lets programs without any trait construct skip the whole pass unchanged.
// local
func xalT9cAnyP(forms any) bool {
	if (!pairp(forms)) {
		return nil
	} else if (!(xalT9cKind(alHead(forms)) == nil)) {
		return true
	} else {
		return xalT9cAnyP(alTail(forms))
	}
}

// Residual guard against an UNFLATTENED module form reaching the trait pass. Module-scoped `(trait ...)` and
// `(impl ...)` are fully modelled: the module flattener runs first and hands this pass the qualified `m/Name`
// declarations, so this check can only fire on a module body the flattener did not rewrite.
// local
func xalT9cCheckModules(forms any, inmod bool) XalRespair {
	if (!pairp(forms)) {
		return alCons(true, nil)
	} else {
		f := alHead(forms)
		k := xalT9cKind(f)
		if (alTruthy(inmod) && (!(k == nil))) {
			return alCons(nil, alCat("Trait error: ", alStr(k), " declarations inside a module are not yet modelled by Lean 4 extraction"))
		} else if (alEqual(xalT9cHead(f), "module") && alTruthy(xalProperListP(f)) && pairp(alTail(f))) {
			return xalLetOk(
				(_r(xalT9cCheckModules(alTail(alTail(f)), true)))(),
				xalT9cCheckModules(alTail(forms), inmod),
			)
		} else {
			return xalT9cCheckModules(alTail(forms), inmod)
		}
	}
}

// Splits a list after `n` elements so a def's signature prefix can be kept verbatim.
// local
func xalT9cSplitAt(xs any, n int64, acc []any) struct{ Head any; Tail any } {
	if ((n <= 0) || (!pairp(xs))) {
		return struct{ Head any; Tail any }{Head: reverse(acc), Tail: xs}
	} else {
		return xalT9cSplitAt(alTail(xs), alWrap((n - 1)), alCons(alHead(xs), acc))
	}
}

// Recognizes a def's effect annotation, either one `!tag` symbol or a parenthesized list of them.
// local
func xalT9cEffSpecP(x any) bool {
	return (alTruthy(xalSymBangP(x)) ||
		(pairp(x) &&
			alTruthy(xalProperListP(x)) &&
			alTruthy(xalListAllP(
				func(y any) any {
					return xalSymBangP(y)
				},
				x,
			))))
}

// Structural type comparison with ASCII case folding: an impl signature must equal the trait signature with
// the trait type variable substituted.
// local
func xalT9cTypeEqP(a any, b any) bool {
	if (symbolp(a) && symbolp(b)) {
		return alEqual(stringDowncase(alStr(a)), stringDowncase(alStr(b)))
	} else if (pairp(a) && pairp(b)) {
		return (alTruthy(xalT9cTypeEqP(alHead(a), alHead(b))) && alTruthy(xalT9cTypeEqP(alTail(a), alTail(b))))
	} else {
		return alEqual(a, b)
	}
}

// Compares two typed parameter lists position by position, ignoring the parameter names.
// local
func xalT9cParamTypesEqP(a any, b any) bool {
	if ((!pairp(a)) && (!pairp(b))) {
		return true
	} else if ((!pairp(a)) || (!pairp(b))) {
		return nil
	} else if (!(alTruthy(xalT9cTypeEqP(nth(1, alHead(a)), nth(1, alHead(b)))))) {
		return nil
	} else {
		return xalT9cParamTypesEqP(alTail(a), alTail(b))
	}
}

// Parallel symbol substitution over a form tree, used for type instantiation and positional contract renaming;
// quoted data is never rewritten.
// local
func xalT9cSubst(e any, sub map[string]any) any {
	if (symbolp(e) && (!(e == nil))) {
		low := stringDowncase(alStr(e))
		if alHas(sub, low) {
			return sub[low]
		} else {
			return e
		}
	} else if (!pairp(e)) {
		return e
	} else if (alEq(alHead(e), alSym("quote")) || alEq(alHead(e), alSym("quasiquote"))) {
		return e
	} else {
		return xalT9cSubstList(e, sub, nil)
	}
}

// Spine-iterative helper of the substituting tree walk, preserving any dotted tail.
// local
func xalT9cSubstList(xs any, sub map[string]any, acc []any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (!pairp(xs)) {
		return xalRevAppend(acc, xs)
	} else {
		return xalT9cSubstList(alTail(xs), sub, alCons(xalT9cSubst(alHead(xs), sub), acc))
	}
}

// Parses a typed parameter list into `(name type)` pairs, rejecting bare or malformed trait parameters.
// local
func xalT9cParseParams(ps any, what string, seen map[string]bool, acc []any) XalRespair {
	if (ps == nil) {
		return alCons(true, reverse(acc))
	} else if (!pairp(ps)) {
		return alCons(nil, alCat("Trait error: malformed parameter list in ", what))
	} else {
		p := alHead(ps)
		if (!(pairp(p) &&
			alTruthy(xalProperListP(p)) &&
			(xalProperListLen(p) == 2) &&
			symbolp(alHead(p)) &&
			(!(alHead(p) == nil)))) {
			return alCons(nil, alCat("Trait error: every parameter of ", what, " must be a typed (name type) pair"))
		} else {
			low := stringDowncase(alStr(alHead(p)))
			if alHas(seen, low) {
				return alCons(nil, alCat("Trait error: duplicate parameter ", low, " in ", what))
			} else if alEqual(low, "result") {
				return alCons(nil, alCat("Trait error: ", what, " may not name a parameter result (result names the return value in contracts)"))
			} else {
				return xalT9cParseParams(alTail(ps), what, alPut(seen, low, true), alCons(p, acc))
			}
		}
	}
}

// A trait method spec is bodyless: everything after the return type must be a `requires` or `ensures` contract.
// local
func xalT9cOnlyContracts(xs any, what string) XalRespair {
	if (xs == nil) {
		return alCons(true, true)
	} else if (!pairp(xs)) {
		return alCons(nil, alCat("Trait error: malformed contract list in ", what))
	} else if alTruthy(func() any {
		hn := xalT9cHead(alHead(xs))
		return (alEqual(hn, "requires") || alEqual(hn, "ensures"))
	}()) {
		return xalT9cOnlyContracts(alTail(xs), what)
	} else {
		return alCons(nil, alCat("Trait error: ", what, " must be bodyless with only requires/ensures contracts"))
	}
}

// Splits a def tail into its leading contracts and the remaining body forms.
// local
func xalT9cSplitContracts(xs any, acc []any) struct{ Head any; Tail any } {
	if (pairp(xs) &&
		alTruthy(func() any {
			hn := xalT9cHead(alHead(xs))
			return (alEqual(hn, "requires") || alEqual(hn, "ensures"))
		}())) {
		return xalT9cSplitContracts(alTail(xs), alCons(alHead(xs), acc))
	} else {
		return struct{ Head any; Tail any }{Head: reverse(acc), Tail: xs}
	}
}

// A punctuation-only head is an operator spelling, never a legal trait method or constrained generic name,
// so the reserved-name test requires at least one ASCII letter.
// local
func xalT9cHasLetterP(s string, i int64) bool {
	if (i >= alLen(s)) {
		return nil
	} else if ((alAt(s, i) >= 97) && (alAt(s, i) <= 122)) {
		return true
	} else if ((alAt(s, i) >= 65) && (alAt(s, i) <= 90)) {
		return true
	} else {
		return xalT9cHasLetterP(s, alWrap((i + 1)))
	}
}

// A trait method or constrained generic name becomes a call head during resolution, so a name that shadows a
// builtin, special form, declaration keyword, contract clause or type name would redirect unrelated calls
// into an impl and model a program the compiler never produces; such names are refused.
// Rejects a name that would capture an unrelated call: a builtin, special form, declaration keyword, type
// name, punctuation-only or `__` name.  A module-qualified `m/cmp` produced by the flattener is exempt from
// the builtin and type-name checks (qualification already prevents capture) but keeps the `__` and
// has-a-letter rules.
// local
func xalT9cReservedNameP(nm any) bool {
	if (!(symbolp(nm) && (!(nm == nil)) && (!(alEq(nm, true))))) {
		return true
	} else {
		low := stringDowncase(alStr(nm))
		if alTruthy(xalT9cQualNameP(low)) {
			return xalT9cReservedBaseP(xalT9cBaseName(low))
		} else {
			return (alTruthy(xalT9cReservedBaseP(low)) || (xalLastSlashLoop(low, 0, -1) >= 0))
		}
	}
}

// The reserved-name test on one unqualified name, applied to the BASE component of a flattened `m/cmp`
// exactly as the compiler's own trait-method check does, so a module trait may not name a method `len`.
// local
func xalT9cReservedBaseP(low string) bool {
	nm := alSym(low)
	return (alTruthy(xalImpureOpP(nm)) ||
		alTruthy(xalPureBuiltinP(nm)) ||
		alTruthy(xalThreadBadHeadP(low)) ||
		alTruthy(xalKnownTypeSymP(nm)) ||
		alTruthy(xalReservedTypeNameP(nm)) ||
		alTruthy(xalRestSymP(nm)) ||
		alEqual(low, "type") ||
		alEqual(low, "trait") ||
		alEqual(low, "impl") ||
		alEqual(low, "result") ||
		alEqual(low, "->") ||
		alEqual(low, "_") ||
		alEqual(low, "law") ||
		alEqual(low, "bidi-law") ||
		alEqual(low, "verify-theorem") ||
		alEqual(low, "requires") ||
		alEqual(low, "ensures") ||
		alEqual(low, "decreases") ||
		alEqual(low, "extern-c") ||
		alEqual(low, "export-c") ||
		alEqual(low, "recv-match") ||
		alEqual(low, "when") ||
		alEqual(low, "unless") ||
		alEqual(low, "assert") ||
		alEqual(low, "unquote") ||
		alEqual(low, "unquote-splicing") ||
		alEqual(low, "quasiquote") ||
		alTruthy(xalStrStartsWithP(low, "__")) ||
		(!(alTruthy(xalT9cHasLetterP(low, 0)))))
}

// Registers one struct field's generated accessor and `-with-` updater names.
// local
func xalT9cPutField(sn any, fn any, acc map[string]bool) map[string]bool {
	return alNarrow[map[string]bool](alPut(alPut(acc, stringDowncase(alStr(xalStructOpSymGet(sn, fn))), true), stringDowncase(alStr(xalStructOpSymSet(sn, fn))), true))
}

// Registers every symbol of an `export` list so a module export cannot be captured after an unqualified import.
// local
func xalT9cPutSyms(xs any, acc map[string]bool) map[string]bool {
	if (!pairp(xs)) {
		return acc
	} else if (symbolp(alHead(xs)) && (!(alHead(xs) == nil)) && (!(alEq(alHead(xs), true)))) {
		return xalT9cPutSyms(alTail(xs), alPut(acc, stringDowncase(alStr(alHead(xs))), true))
	} else {
		return xalT9cPutSyms(alTail(xs), acc)
	}
}

// Collects a struct's field operator names in both the flat and parenthesized field-list spellings; a field
// entry this pass cannot read fails the program closed rather than leaving a capturable free name.
// local
func xalT9cStructOps(sn any, flds any, acc map[string]bool) XalRespair {
	if (flds == nil) {
		return alCons(true, acc)
	} else if (!pairp(flds)) {
		return alCons(nil, "Trait error: unreadable struct field list; a trait method could capture its operators")
	} else {
		fd := alHead(flds)
		if (symbolp(fd) && (!(fd == nil)) && (!(alEq(fd, true)))) {
			return xalT9cStructOps(sn, alTail(flds), xalT9cPutField(sn, fd, acc))
		} else if (pairp(fd) && symbolp(alHead(fd)) && (!(alHead(fd) == nil))) {
			return xalT9cStructOps(sn, alTail(flds), xalT9cPutField(sn, alHead(fd), acc))
		} else if (pairp(fd) && pairp(alHead(fd))) {
			return xalLetOk((inner(xalT9cStructOps(sn, fd, acc)))(), xalT9cStructOps(sn, alTail(flds), inner))
		} else {
			return alCons(nil, "Trait error: unreadable struct field; a trait method could capture its operators")
		}
	}
}

// Collects a `data` declaration's variant constructor names, bare nullary variants included, with each variant's
// generated `<variant>-p` predicate (as the native verifier's `xan-t9c-sop-var` does); an unreadable variant fails the
// program closed.
// local
func xalT9cDataOps(vs any, acc map[string]bool) XalRespair {
	if (vs == nil) {
		return alCons(true, acc)
	} else if (!pairp(vs)) {
		return alCons(nil, "Trait error: unreadable data variant list; a trait method could capture its constructors")
	} else {
		v := alHead(vs)
		if (symbolp(v) && (!(v == nil)) && (!(alEq(v, true)))) {
			vlow := stringDowncase(alStr(v))
			return xalT9cDataOps(alTail(vs), alPut(alPut(acc, vlow, true), alCat(vlow, "-p"), true))
		} else if (pairp(v) && symbolp(alHead(v)) && (!(alHead(v) == nil))) {
			vlow := stringDowncase(alStr(alHead(v)))
			return xalLetOk(
				(a(xalT9cVarFieldOps(vlow, alTail(v), alPut(alPut(acc, vlow, true), alCat(vlow, "-p"), true))))(),
				xalT9cDataOps(alTail(vs), a),
			)
		} else {
			return alCons(nil, "Trait error: unreadable data variant; a trait method could capture its constructors")
		}
	}
}

// Registers the accessor names one data variant's fields generate, so no trait method can capture one.
// local
func xalT9cVarFieldOps(vlow string, fs any, acc map[string]bool) XalRespair {
	if (fs == nil) {
		return alCons(true, acc)
	} else if (!pairp(fs)) {
		return alCons(nil, "Trait error: unreadable data variant field list; a trait method could capture its accessors")
	} else if (pairp(alHead(fs)) && pairp(alHead(alHead(fs)))) {
		return xalLetOk(
			(inner(xalT9cVarFieldOps(vlow, alHead(fs), acc)))(),
			xalT9cVarFieldOps(vlow, alTail(fs), inner),
		)
	} else if (pairp(alHead(fs)) && symbolp(alHead(alHead(fs))) && (!(alHead(alHead(fs)) == nil))) {
		return xalT9cVarFieldOps(
			vlow,
			alTail(fs),
			alPut(acc, alCat(vlow, "-", stringDowncase(alStr(alHead(alHead(fs))))), true),
		)
	} else if (symbolp(alHead(fs)) && (!(alHead(fs) == nil)) && (!(alEq(alHead(fs), true)))) {
		return xalT9cVarFieldOps(
			vlow,
			alTail(fs),
			alPut(acc, alCat(vlow, "-", stringDowncase(alStr(alHead(fs)))), true),
		)
	} else {
		return alCons(nil, "Trait error: unreadable data variant field; a trait method could capture its accessors")
	}
}

// Collects every call head a program's declarations introduce, generated struct and data operators, FFI
// bindings, export lists and module bodies included (an unqualified import lands those at top level), so no
// trait method or constrained generic can capture one of them.
// local
func xalT9cDeclNames(forms any, acc map[string]bool) XalRespair {
	if (!pairp(forms)) {
		return alCons(true, acc)
	} else {
		f := alHead(forms)
		hn := xalT9cHead(f)
		hdr := func() any { if (pairp(f) && pairp(alTail(f))) { return alHead(alTail(f)) }; return nil }()
		nm := func() any {
			if (symbolp(hdr) && (!(hdr == nil)) && (!(alEq(hdr, true)))) {
				return hdr
			} else if (pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) {
				return alHead(hdr)
			} else {
				return nil
			}
		}()
		acc1 := func() any { if (nm == nil) { return acc }; return alPut(acc, stringDowncase(alStr(nm)), true) }()
		if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
			if (nm == nil) {
				return alCons(nil, "Trait error: unreadable struct declaration; a trait method could capture its operators")
			} else {
				return xalLetOk(
					(a(
						xalT9cStructOps(
							nm,
							alTail(alTail(f)),
							alPut(alPut(acc1, stringDowncase(alStr(xalStructOpSymMake(nm))), true), stringDowncase(alStr(xalStructOpSymPred(nm))), true),
						),
					))(),
					xalT9cDeclNames(alTail(forms), a),
				)
			}
		} else if alEqual(hn, "data") {
			if (nm == nil) {
				return alCons(nil, "Trait error: unreadable data declaration; a trait method could capture its constructors")
			} else {
				return xalLetOk(
					(a(
						xalT9cDataOps(
							alTail(alTail(f)),
							alPut(acc1, stringDowncase(alStr(xalStructOpSymPred(nm))), true),
						),
					))(),
					xalT9cDeclNames(alTail(forms), a),
				)
			}
		} else if alEqual(hn, "module") {
			return xalLetOk((a(xalT9cDeclNames(alTail(alTail(f)), acc1)))(), xalT9cDeclNames(alTail(forms), a))
		} else if alEqual(hn, "export") {
			return xalT9cDeclNames(alTail(forms), xalT9cPutSyms(alTail(f), acc))
		} else if (alEqual(hn, "type") ||
			alEqual(hn, "extern-c") ||
			alEqual(hn, "export-c") ||
			alEqual(hn, "defvar")) {
			return xalT9cDeclNames(alTail(forms), acc1)
		} else if ((alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "defun-local")) &&
			(xalT9cKind(f) == nil)) {
			return xalT9cDeclNames(alTail(forms), acc1)
		} else {
			return xalT9cDeclNames(alTail(forms), acc)
		}
	}
}

// True when at least one typed parameter of a trait method carries the trait's type variable.
// local
func xalT9cParamsHaveTvP(ps any, tvlow string) bool {
	if (!pairp(ps)) {
		return nil
	} else if alTruthy(func() any {
		ty := nth(1, alHead(ps))
		return (symbolp(ty) && (!(ty == nil)) && alEqual(stringDowncase(alStr(ty)), tvlow))
	}()) {
		return true
	} else {
		return xalT9cParamsHaveTvP(alTail(ps), tvlow)
	}
}

// True when a lowercased name is a module-qualified `mod/base` produced by the flattener: exactly one `/`,
// with a non-empty module prefix and a non-empty base component.
// local
func xalT9cQualNameP(low string) bool {
	sl := xalLastSlashLoop(low, 0, -1)
	return ((sl > 0) && (alWrap((sl + 1)) < alLen(low)) && (sl == xalT9cFirstSlash(low, 0)))
}

// Index of the first `/` byte of a name, or -1 when it has none.
// local
func xalT9cFirstSlash(s string, i int64) int64 {
	if (i >= alLen(s)) {
		return -1
	} else if (alAt(s, i) == 47) {
		return i
	} else {
		return xalT9cFirstSlash(s, alWrap((i + 1)))
	}
}

// The unqualified base component of a flattened `mod/name`, the spelling the compiler's naming contract
// uses for the METHOD component of an `__xat_impl_...` helper.
// local
func xalT9cBaseName(low string) string {
	sl := xalLastSlashLoop(low, 0, -1)
	if (sl < 0) {
		return low
	} else {
		return alSub(low, alWrap((sl + 1)), alLen(low))
	}
}

// Tests whether a symbol carries a `/`, the marker of a module-qualified name.
// local
func xalT9cSlashSymP(s any) bool {
	return (symbolp(s) &&
		(!(s == nil)) &&
		(!(alEq(s, true))) &&
		(xalLastSlashLoop(stringDowncase(alStr(s)), 0, -1) >= 0))
}

// Rejects a hand-written `/` in a trait or trait-method declaration name before module flattening: only the
// flattener may introduce the qualified `m/ord` spelling, so `(trait (Ord/x a) ...)` stays rejected.
// local
func xalT9cPrecheckTraitBody(xs any) XalRespair {
	if (!pairp(xs)) {
		return alCons(true, nil)
	} else if alTruthy(xalModSuperKwP(alHead(xs))) {
		if pairp(alTail(xs)) {
			return xalT9cPrecheckTraitBody(alTail(alTail(xs)))
		} else {
			return alCons(true, nil)
		}
	} else if (pairp(alHead(xs)) &&
		alTruthy(xalProperListP(alHead(xs))) &&
		pairp(alTail(alHead(xs))) &&
		symbolp(alHead(alHead(xs))) &&
		(!(alHead(alHead(xs)) == nil))) {
		m := alHead(xs)
		h := stringDowncase(alStr(alHead(m)))
		nm := func() any {
			if (alEqual(h, "def") || alEqual(h, "defun")) {
				if pairp(alHead(alTail(m))) {
					return alHead(alHead(alTail(m)))
				} else {
					return alHead(alTail(m))
				}
			} else if alEqual(h, ":type") {
				return alHead(alTail(m))
			} else {
				return alHead(m)
			}
		}()
		if alTruthy(xalT9cSlashSymP(nm)) {
			return alCons(nil, alCat("Trait error: invalid trait method name ", alStr(nm)))
		} else {
			return xalT9cPrecheckTraitBody(alTail(xs))
		}
	} else {
		return xalT9cPrecheckTraitBody(alTail(xs))
	}
}

// Pre-flattening scan of one form (recursing into module bodies) for hand-written qualified trait names.
// local
func xalT9cPrecheckForm(f any) XalRespair {
	hn := xalT9cHead(f)
	if alEqual(hn, "module") {
		if alTruthy(xalProperListP(f)) {
			return xalT9cPrecheckList(alTail(alTail(f)))
		} else {
			return alCons(true, nil)
		}
	} else if alEqual(hn, "trait") {
		hdr := func() any { if (alTruthy(xalProperListP(f)) && pairp(alTail(f))) { return alHead(alTail(f)) }; return nil }()
		if alTruthy(xalT9cSlashSymP(func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }())) {
			return alCons(nil, alCat("Trait error: invalid trait name ", alStr(func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }())))
		} else if alTruthy(xalProperListP(f)) {
			return xalT9cPrecheckTraitBody(alTail(alTail(f)))
		} else {
			return alCons(true, nil)
		}
	} else {
		return alCons(true, nil)
	}
}

// Threads the pre-flattening trait-name scan across a list of forms.
// local
func xalT9cPrecheckList(forms any) XalRespair {
	if (!pairp(forms)) {
		return alCons(true, nil)
	} else {
		return xalLetOk(r(xalT9cPrecheckForm(alHead(forms)))(), xalT9cPrecheckList(alTail(forms)))
	}
}

// Wave-T11 entry point: refuses hand-written module-qualified trait and trait-method declaration names
// before `xal-expand-modules` introduces the flattener's own `m/ord` and `m/cmp` spellings.
func xalT9cPrecheckRaw(forms any) XalRespair {
	return xalT9cPrecheckList(forms)
}

// Validates one bodyless trait method spec and records its name, parameters, return type, contracts and an
// empty default body.
// local
func xalT9cParseMethod(m any, tname AlSym, tvlow string, decls map[string]bool) XalRespair {
	if (!(pairp(m) && alTruthy(xalProperListP(m)) && (xalProperListLen(m) >= 4))) {
		return alCons(nil, alCat("Trait error: malformed method spec in trait ", alStr(tname)))
	} else if (!(symbolp(alHead(m)) && (!(alHead(m) == nil)) && (!(alEq(alHead(m), true))))) {
		return alCons(nil, alCat("Trait error: a method name in trait ", alStr(tname), " must be a symbol"))
	} else if alTruthy(xalT9cReservedNameP(alHead(m))) {
		return alCons(nil, alCat("Trait error: reserved name: method ", alStr(alHead(m)), " of trait ", alStr(tname), " shadows a builtin, special form, declaration keyword or type name"))
	} else if alHas(decls, stringDowncase(alStr(alHead(m)))) {
		return alCons(nil, alCat("Trait error: reserved name: method ", alStr(alHead(m)), " of trait ", alStr(tname), " collides with a declaration or generated operator of this program"))
	} else if (!(alEq(nth(2, m), alSym("->")))) {
		return alCons(nil, alCat("Trait error: method ", alStr(alHead(m)), " of trait ", alStr(tname), " needs an explicit -> return type"))
	} else if alTruthy(xalT9cHasBang(m)) {
		return alCons(nil, alCat("Trait error: method ", alStr(alHead(m)), " of trait ", alStr(tname), " may not carry an effect tag"))
	} else {
		what := alCat("method ", alStr(alHead(m)), " of trait ", alStr(tname))
		cs := alTail(alTail(alTail(alTail(m))))
		return xalLetOk(
			(ps(xalT9cParseParams(alHead(alTail(m)), what, map[any]any{}, nil)))(_c(xalT9cOnlyContracts(cs, what))),
			func() any { if (!(alTruthy(xalT9cParamsHaveTvP(ps, tvlow)))) { return alCons(nil, alCat("Trait error: ", what, " has no receiver parameter of type ", tvlow)) }; return alCons(true, []any{alHead(m), ps, nth(3, m), cs, nil}) }(),
		)
	}
}

// Validates a trait DEFAULT method `(def m ((x a) ...) -> R contracts... body...)`: an impl that omits the
// method inherits this body, instantiated and verified at the impl's concrete type.
// local
func xalT9cParseDefaultMethod(d any, tname AlSym, tvlow string, decls map[string]bool) XalRespair {
	if (!(pairp(d) && alTruthy(xalProperListP(d)) && (xalProperListLen(d) >= 5))) {
		return alCons(nil, alCat("Trait error: malformed default method in trait ", alStr(tname)))
	} else if (!(symbolp(alHead(alTail(d))) &&
		(!(alHead(alTail(d)) == nil)) &&
		(!(alEq(alHead(alTail(d)), true))))) {
		return alCons(nil, alCat("Trait error: a default method of trait ", alStr(tname), " needs a plain symbol name (no type parameters)"))
	} else if alTruthy(xalT9cHasBang(d)) {
		return alCons(nil, alCat("Trait error: default method ", alStr(alHead(alTail(d))), " of trait ", alStr(tname), " may not carry an effect tag"))
	} else {
		nm := alHead(alTail(d))
		rest := alTail(alTail(alTail(alTail(alTail(d)))))
		sp := xalT9cSplitContracts(rest, nil)
		cs := alHead(sp)
		body := alTail(sp)
		hdr := alCons(nm, alCons(nth(2, d), alCons(alSym("->"), alCons(nth(4, d), cs))))
		if (!(alEq(nth(3, d), alSym("->")))) {
			return alCons(nil, alCat("Trait error: default method ", alStr(nm), " of trait ", alStr(tname), " needs an explicit -> return type"))
		} else if (body == nil) {
			return alCons(nil, alCat("Trait error: default method ", alStr(nm), " of trait ", alStr(tname), " has no body"))
		} else {
			return xalLetOk(
				(mr(xalT9cParseMethod(hdr, tname, tvlow, decls)))(),
				alCons(true, []any{alAt(mr, 0), alAt(mr, 1), alAt(mr, 2), alAt(mr, 3), body}),
			)
		}
	}
}

// Collects a trait's method specs and default methods, enforcing name uniqueness inside the trait and across
// every declared trait.
// local
func xalT9cParseMethods(ms any, tname AlSym, tvlow string, owners map[string]string, decls map[string]bool, acc []any) XalRespair {
	if (ms == nil) {
		return alCons(true, alCons(reverse(acc), owners))
	} else if (!pairp(ms)) {
		return alCons(nil, alCat("Trait error: malformed method list in trait ", alStr(tname)))
	} else {
		return xalLetOk(
			(mr(func() any { if alTruthy(xalT9cDfltMethodP(alHead(ms))) { return xalT9cParseDefaultMethod(alHead(ms), tname, tvlow, decls) }; return xalT9cParseMethod(alHead(ms), tname, tvlow, decls) }()))(),
			func() any {
				low := stringDowncase(alStr(alAt(mr, 0)))
				if alHas(owners, low) {
					return alCons(nil, alCat("Trait error: duplicate trait method name ", low))
				} else {
					return xalT9cParseMethods(
						alTail(ms),
						tname,
						tvlow,
						alPut(owners, low, stringDowncase(alStr(tname))),
						decls,
						alCons(mr, acc),
					)
				}
			}(),
		)
	}
}

// Recognizes a trait body element written as a full `(def ...)`, which declares a DEFAULT method.
// local
func xalT9cDfltMethodP(m any) bool {
	h := xalT9cHead(m)
	return (alEqual(h, "def") || alEqual(h, "defun"))
}

// Splits an optional leading `:super <supertraits>` option off a trait body, returning the lowercased
// supertrait names and the remaining method list.
// local
func xalT9cSplitSuper(xs any, tname AlSym, tvlow string) XalRespair {
	if (!(pairp(xs) && alTruthy(xalModSuperKwP(alHead(xs))))) {
		return alCons(true, alCons(nil, xs))
	} else if (!pairp(alTail(xs))) {
		return alCons(nil, alCat("Trait error: :super of trait ", alStr(tname), " needs a supertrait list"))
	} else {
		return xalLetOk(
			(_a(xalT9cSuperArgsOkP(alHead(alTail(xs)), tname, tvlow)))(ss(xalT9cSuperNames(alHead(alTail(xs)), tname, nil))),
			alCons(true, alCons(ss, alTail(alTail(xs)))),
		)
	}
}

// A supertrait must be applied to the trait's OWN type variable: `:super (Eq a)` on `(trait (Ord a) ...)`,
// never `(Eq i64)` or `(Eq b)`, which would name an unrelated instance.
// local
func xalT9cSuperArgsOkP(ss any, tname AlSym, tvlow string) XalRespair {
	if (!pairp(ss)) {
		return alCons(true, nil)
	} else if (symbolp(alHead(ss)) && (!(alHead(ss) == nil)) && (!(alEq(alHead(ss), true)))) {
		if ((xalProperListLen(ss) == 2) &&
			symbolp(nth(1, ss)) &&
			alEqual(stringDowncase(alStr(nth(1, ss))), tvlow)) {
			return alCons(true, nil)
		} else {
			return alCons(nil, alCat("Trait error: supertrait ", formatSexp(ss), " of trait ", alStr(tname), " must be applied to the trait type parameter ", tvlow))
		}
	} else {
		return xalT9cSuperArgsListOkP(ss, tname, tvlow)
	}
}

// Checks every element of a `:super ((Eq a) (Show a))` list.
// local
func xalT9cSuperArgsListOkP(ss any, tname AlSym, tvlow string) XalRespair {
	if (!pairp(ss)) {
		return alCons(true, nil)
	} else {
		return xalLetOk(
			(_r(xalT9cSuperArgsOkP(alHead(ss), tname, tvlow)))(),
			xalT9cSuperArgsListOkP(alTail(ss), tname, tvlow),
		)
	}
}

// Reads one `:super` argument, accepting a single `(Eq a)` application or a list of them, and returning the
// lowercased supertrait names.
// local
func xalT9cSuperNames(ss any, tname AlSym, acc []string) XalRespair {
	if (pairp(ss) &&
		alTruthy(xalProperListP(ss)) &&
		symbolp(alHead(ss)) &&
		(!(alHead(ss) == nil)) &&
		(!(alEq(alHead(ss), true)))) {
		return alCons(true, []any{stringDowncase(alStr(alHead(ss)))})
	} else if (ss == nil) {
		return alCons(nil, alCat("Trait error: empty :super list on trait ", alStr(tname)))
	} else if pairp(ss) {
		return xalT9cSuperNamesLoop(ss, tname, nil)
	} else if (symbolp(ss) && (!(ss == nil))) {
		return alCons(true, []any{stringDowncase(alStr(ss))})
	} else {
		return alCons(nil, alCat("Trait error: malformed :super list on trait ", alStr(tname)))
	}
}

// Reads every element of a `:super ((Eq a) (Show a))` list.
// local
func xalT9cSuperNamesLoop(ss any, tname AlSym, acc []string) XalRespair {
	if (ss == nil) {
		return alCons(true, reverse(acc))
	} else if (!pairp(ss)) {
		return alCons(nil, alCat("Trait error: malformed :super list on trait ", alStr(tname)))
	} else {
		s := alHead(ss)
		if (pairp(s) && alTruthy(xalProperListP(s)) && symbolp(alHead(s)) && (!(alHead(s) == nil))) {
			return xalT9cSuperNamesLoop(alTail(ss), tname, alCons(stringDowncase(alStr(alHead(s))), acc))
		} else if (symbolp(s) && (!(s == nil)) && (!(alEq(s, true)))) {
			return xalT9cSuperNamesLoop(alTail(ss), tname, alCons(stringDowncase(alStr(s)), acc))
		} else {
			return alCons(nil, alCat("Trait error: malformed supertrait in :super of trait ", alStr(tname)))
		}
	}
}

// Validates a `(trait (Name tyvar) [:super ...] spec ...)` declaration and returns its record with the updated owner map.
// local
func xalT9cParseTrait(f any, owners map[string]string, decls map[string]bool) XalRespair {
	hdr := func() any { if (alTruthy(xalProperListP(f)) && pairp(alTail(f))) { return alHead(alTail(f)) }; return nil }()
	if (!(alTruthy(xalProperListP(f)) && (xalProperListLen(f) >= 3))) {
		return alCons(nil, "Trait error: a trait needs a (TraitName tyvar) header and at least one method spec")
	} else if (!(pairp(hdr) &&
		alTruthy(xalProperListP(hdr)) &&
		(xalProperListLen(hdr) == 2) &&
		symbolp(alHead(hdr)) &&
		(!(alHead(hdr) == nil)) &&
		(!(alEq(alHead(hdr), true))))) {
		return alCons(nil, "Trait error: malformed trait header, expected (TraitName tyvar)")
	} else if (alTruthy(xalDeclReservedTypeNameP(alHead(hdr))) ||
		(alTruthy(xalKnownTypeSymP(alHead(hdr))) && (!alTruthy(xalNumTypeP(alHead(hdr))))) ||
		alTruthy(func() any {
			low := stringDowncase(alStr(alHead(hdr)))
			return ((xalLastSlashLoop(low, 0, -1) >= 0) && (!alTruthy(xalT9cQualNameP(low))))
		}())) {
		return alCons(nil, alCat("Trait error: invalid trait name ", alStr(alHead(hdr))))
	} else if (!alTruthy(xalTparamSymValidP(alHead(alTail(hdr))))) {
		return alCons(nil, alCat("Trait error: invalid trait type parameter ", alStr(alHead(alTail(hdr)))))
	} else {
		return xalLetOk(
			(sr(xalT9cSplitSuper(alTail(alTail(f)), alHead(hdr), stringDowncase(alStr(alHead(alTail(hdr)))))))(),
			func() any {
				if (alTail(sr) == nil) {
					return alCons(nil, alCat("Trait error: trait ", alStr(alHead(hdr)), " declares no method"))
				} else {
					return xalLetOk(
						mr(
							xalT9cParseMethods(
								alTail(sr),
								alHead(hdr),
								stringDowncase(alStr(alHead(alTail(hdr)))),
								owners,
								decls,
								nil,
							),
						)(),
						alCons(true, alCons([]any{alHead(hdr), alHead(alTail(hdr)), alHead(mr), alHead(sr)}, alTail(mr))),
					)
				}
			}(),
		)
	}
}

// First T9C pass: builds the trait table and the global method-to-trait owner map.
// local
func xalT9cCollectTraits(forms any, traits map[string]any, owners map[string]string, decls map[string]bool) XalRespair {
	if (!pairp(forms)) {
		return alCons(true, alCons(traits, owners))
	} else if alEq(xalT9cKind(alHead(forms)), alSym("trait")) {
		return xalLetOk(
			(tr(xalT9cParseTrait(alHead(forms), owners, decls)))(),
			func() any {
				low := stringDowncase(alStr(alAt(alHead(tr), 0)))
				if alHas(traits, low) {
					return alCons(nil, alCat("Trait error: duplicate trait declaration ", low))
				} else {
					return xalT9cCollectTraits(alTail(forms), alPut(traits, low, alHead(tr)), alTail(tr), decls)
				}
			}(),
		)
	} else {
		return xalT9cCollectTraits(alTail(forms), traits, owners, decls)
	}
}

// Finds a trait method record by its lowercased name.
// local
func xalT9cFindMethod(ms []any, low string) any {
	if (ms == nil) {
		return nil
	} else if alEqual(stringDowncase(alStr(alAt(alHead(ms), 0))), low) {
		return alHead(ms)
	} else {
		return xalT9cFindMethod(alTail(ms), low)
	}
}

// Reports the first trait method an impl failed to define, so a partial impl can never reach the kernel.
// local
func xalT9cMissingMethod(ms []any, got map[string]bool) *string {
	if (ms == nil) {
		return nil
	} else if alHas(got, stringDowncase(alStr(alAt(alHead(ms), 0)))) {
		return xalT9cMissingMethod(alTail(ms), got)
	} else {
		return stringDowncase(alStr(alAt(alHead(ms), 0)))
	}
}

// Splits an impl member def into its name, parameters, return type, own contracts and body forms.
// local
func xalT9cParseMember(d any, what string) XalRespair {
	if (!(alEqual(xalT9cHead(d), "def"))) {
		return alCons(nil, alCat("Trait error: every member of ", what, " must be a `def` form"))
	} else if (!(alTruthy(xalProperListP(d)) && (xalProperListLen(d) >= 5))) {
		return alCons(nil, alCat("Trait error: malformed member def in ", what))
	} else if (!(symbolp(alHead(alTail(d))) &&
		(!(alHead(alTail(d)) == nil)) &&
		(!(alEq(alHead(alTail(d)), true))))) {
		return alCons(nil, alCat("Trait error: a member of ", what, " must have a plain method name"))
	} else if (!(alEq(nth(3, d), alSym("->")))) {
		return alCons(nil, alCat("Trait error: member ", alStr(alHead(alTail(d))), " of ", what, " needs an explicit -> return type"))
	} else if alTruthy(xalT9cHasBang(d)) {
		return alCons(nil, alCat("Trait error: member ", alStr(alHead(alTail(d))), " of ", what, " may not carry an effect tag"))
	} else {
		rest := alTail(alTail(alTail(alTail(alTail(d)))))
		sp := xalT9cSplitContracts(rest, nil)
		if (!pairp(alTail(sp))) {
			return alCons(nil, alCat("Trait error: member ", alStr(alHead(alTail(d))), " of ", what, " has no body"))
		} else {
			return xalLetOk(
				(ps(
					xalT9cParseParams(
						nth(2, d),
						alCat("member ", alStr(alHead(alTail(d))), " of ", what),
						map[any]any{},
						nil,
					),
				))(),
				alCons(true, []any{alHead(alTail(d)), ps, nth(4, d), alHead(sp), alTail(sp)}),
			)
		}
	}
}

// Builds the positional rename carrying a trait method's parameter names onto one impl's parameter names,
// keeping parameter renaming separate from type-variable substitution so value binders never become type names.
// local
func xalT9cContractSub(tps any, ips any, sub map[string]any) map[string]any {
	if ((!pairp(tps)) || (!pairp(ips))) {
		return sub
	} else {
		return xalT9cContractSub(
			alTail(tps),
			alTail(ips),
			alPut(sub, stringDowncase(alStr(alHead(alHead(tps)))), alHead(alHead(ips))),
		)
	}
}

// Collects the lowercase target names of a parameter rename map so inner binders colliding with them can be
// alpha-renamed away instead of capturing free occurrences of the renamed trait parameters.
// local
func xalT9cContractTargets(ips any, acc map[string]bool) map[string]bool {
	if (!pairp(ips)) {
		return acc
	} else {
		return xalT9cContractTargets(alTail(ips), alPut(acc, stringDowncase(alStr(alHead(alHead(ips)))), true))
	}
}

// Alpha-renames one local binder `(name [ty])` or `name` if it collides with `targets`, otherwise drops it from
// `psub` when it shadows a renamed trait parameter, and substitutes any type annotation with `tsub` only.
// local
func xalT9cScBinder(bv any, psub map[string]any, tsub map[string]any, targets map[string]bool, seq int64) []any {
	typed := alAnd(
		pairp(bv),
		func() any {
			return alAnd(
				xalProperListP(bv),
				func() any {
					return ((xalProperListLen(bv) == 2) && symbolp(alHead(bv)) && (!(alHead(bv) == nil)))
				},
			)
		},
	)
	nm := func() any {
		if alTruthy(typed) {
			return alHead(bv)
		} else if (symbolp(bv) && (!(bv == nil))) {
			return bv
		} else {
			return nil
		}
	}()
	if (nm == nil) {
		return []any{bv, psub, targets, seq}
	} else {
		low := stringDowncase(alStr(nm))
		nt := func() any { if alTruthy(typed) { return xalT9cSubst(nth(1, bv), tsub) }; return nil }()
		if alHas(targets, low) {
			fresh := alSym(alCat("__xat_cv_", alStr(seq)))
			nbv := func() any { if alTruthy(typed) { return []any{fresh, nt} }; return fresh }()
			return []any{
				nbv,
				alPut(psub, low, fresh),
				alPut(targets, stringDowncase(alStr(fresh)), true),
				alWrap((seq + 1)),
			}
		} else {
			nbv := func() any { if alTruthy(typed) { return []any{nm, nt} }; return nm }()
			return []any{
				nbv,
				func() any { if alHas(psub, low) { return alDel(psub, low) }; return psub }(),
				targets,
				seq,
			}
		}
	}
}

// Alpha-renames a list of parameter/bind binders for capture-avoiding contract substitution.
// local
func xalT9cScBinders(ps any, psub map[string]any, tsub map[string]any, targets map[string]bool, seq int64, acc []any) []any {
	if (!pairp(ps)) {
		return []any{xalRevAppend(acc, ps), psub, targets, seq}
	} else {
		r := xalT9cScBinder(alHead(ps), psub, tsub, targets, seq)
		return xalT9cScBinders(alTail(ps), alAt(r, 1), tsub, alAt(r, 2), alAt(r, 3), alCons(alAt(r, 0), acc))
	}
}

// Alpha-renames variables bound inside a `match` pattern while leaving constructor heads and literals untouched.
// local
func xalT9cScPat(pat any, psub map[string]any, targets map[string]bool, seq int64) []any {
	if (symbolp(pat) && (!(pat == nil)) && (!(alEq(pat, true))) && (!(alEqual(alStr(pat), "_")))) {
		low := stringDowncase(alStr(pat))
		if alHas(targets, low) {
			fresh := alSym(alCat("__xat_cv_", alStr(seq)))
			return []any{
				fresh,
				alPut(psub, low, fresh),
				alPut(targets, stringDowncase(alStr(fresh)), true),
				alWrap((seq + 1)),
			}
		} else {
			return []any{
				pat,
				func() any { if alHas(psub, low) { return alDel(psub, low) }; return psub }(),
				targets,
				seq,
			}
		}
	} else if (pairp(pat) && alTruthy(xalProperListP(pat))) {
		if (symbolp(alHead(pat)) &&
			(!(alHead(pat) == nil)) &&
			(alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("quasiquote")))) {
			return []any{pat, psub, targets, seq}
		} else {
			r := xalT9cScPatList(alTail(pat), psub, targets, seq, nil)
			return []any{alCons(alHead(pat), alAt(r, 0)), alAt(r, 1), alAt(r, 2), alAt(r, 3)}
		}
	} else {
		return []any{pat, psub, targets, seq}
	}
}

// Alpha-renames each subpattern of a constructor pattern in order.
// local
func xalT9cScPatList(ps any, psub map[string]any, targets map[string]bool, seq int64, acc []any) []any {
	if (!pairp(ps)) {
		return []any{xalRevAppend(acc, ps), psub, targets, seq}
	} else {
		r := xalT9cScPat(alHead(ps), psub, targets, seq)
		return xalT9cScPatList(alTail(ps), alAt(r, 1), alAt(r, 2), alAt(r, 3), alCons(alAt(r, 0), acc))
	}
}

// Capture-avoidingly substitutes a list of contract expressions, threading the fresh-binder counter.
// local
func xalT9cScList(xs any, psub map[string]any, tsub map[string]any, targets map[string]bool, seq int64, acc []any) struct{ Head any; Tail int64 } {
	if (xs == nil) {
		return struct{ Head any; Tail int64 }{Head: reverse(acc), Tail: seq}
	} else if (!pairp(xs)) {
		return struct{ Head any; Tail int64 }{Head: xalRevAppend(acc, xs), Tail: seq}
	} else {
		r := xalT9cSubstContract(alHead(xs), psub, tsub, targets, seq)
		return xalT9cScList(alTail(xs), psub, tsub, targets, alTail(r), alCons(alHead(r), acc))
	}
}

// Capture-avoidingly substitutes `let`/`let*`/`par-let` bindings in a trait contract.
// local
func xalT9cScBinds(bs any, ipsub map[string]any, cpsub map[string]any, tsub map[string]any, targets map[string]bool, seq bool, cnt int64, acc []any) []any {
	if (!pairp(bs)) {
		return []any{xalRevAppend(acc, bs), cpsub, targets, cnt}
	} else if (!(pairp(alHead(bs)) &&
		alTruthy(xalProperListP(alHead(bs))) &&
		(xalProperListLen(alHead(bs)) == 2))) {
		return xalT9cScBinds(alTail(bs), ipsub, cpsub, tsub, targets, seq, cnt, alCons(alHead(bs), acc))
	} else {
		b := alHead(bs)
		ir := xalT9cSubstContract(nth(1, b), ipsub, tsub, targets, cnt)
		br := xalT9cScBinder(alHead(b), cpsub, tsub, targets, alTail(ir))
		return xalT9cScBinds(
			alTail(bs),
			func() any { if alTruthy(seq) { return alAt(br, 1) }; return ipsub }(),
			alAt(br, 1),
			tsub,
			alAt(br, 2),
			seq,
			alAt(br, 3),
			alCons([]any{alAt(br, 0), alHead(ir)}, acc),
		)
	}
}

// Capture-avoidingly substitutes `match` clauses in a trait contract.
// local
func xalT9cScMatchCls(cls any, psub map[string]any, tsub map[string]any, targets map[string]bool, seq int64, acc []any) struct{ Head any; Tail int64 } {
	if (cls == nil) {
		return struct{ Head any; Tail int64 }{Head: reverse(acc), Tail: seq}
	} else if (!pairp(cls)) {
		return struct{ Head any; Tail int64 }{Head: xalRevAppend(acc, cls), Tail: seq}
	} else {
		sp := xalSplitMatchClause(alHead(cls))
		if (alAt(sp, 0) == nil) {
			return xalT9cScMatchCls(alTail(cls), psub, tsub, targets, seq, alCons(alHead(cls), acc))
		} else {
			pr := xalT9cScPat(alAt(sp, 1), psub, targets, seq)
			gr := func() any { if alTruthy(alAt(sp, 2)) { return xalT9cSubstContract(alAt(sp, 3), alAt(pr, 1), tsub, alAt(pr, 2), alAt(pr, 3)) }; return alCons(nil, alAt(pr, 3)) }()
			br := xalT9cScList(alAt(sp, 4), alAt(pr, 1), tsub, alAt(pr, 2), alTail(gr), nil)
			cl2 := func() any { if alTruthy(alAt(sp, 2)) { return alCons(alAt(pr, 0), alCons(alHead(alTail(alHead(cls))), alCons(alHead(gr), alHead(br)))) }; return alCons(alAt(pr, 0), alHead(br)) }()
			return xalT9cScMatchCls(alTail(cls), psub, tsub, targets, alTail(br), alCons(cl2, acc))
		}
	}
}

// Capture-avoidingly substitutes `case` clause bodies in a trait contract without touching literal datum keys.
// local
func xalT9cScCaseCls(cls any, psub map[string]any, tsub map[string]any, targets map[string]bool, seq int64, acc []any) struct{ Head any; Tail int64 } {
	if (cls == nil) {
		return struct{ Head any; Tail int64 }{Head: reverse(acc), Tail: seq}
	} else if (!pairp(cls)) {
		return struct{ Head any; Tail int64 }{Head: xalRevAppend(acc, cls), Tail: seq}
	} else if (!(pairp(alHead(cls)) && alTruthy(xalProperListP(alHead(cls))))) {
		return xalT9cScCaseCls(alTail(cls), psub, tsub, targets, seq, alCons(alHead(cls), acc))
	} else {
		br := xalT9cScList(alTail(alHead(cls)), psub, tsub, targets, seq, nil)
		return xalT9cScCaseCls(
			alTail(cls),
			psub,
			tsub,
			targets,
			alTail(br),
			alCons(alCons(alHead(alHead(cls)), alHead(br)), acc),
		)
	}
}

// Capture-avoidingly substitutes `cond` clauses in a trait contract.
// local
func xalT9cScCondCls(cls any, psub map[string]any, tsub map[string]any, targets map[string]bool, seq int64, acc []any) struct{ Head any; Tail int64 } {
	if (cls == nil) {
		return struct{ Head any; Tail int64 }{Head: reverse(acc), Tail: seq}
	} else if (!pairp(cls)) {
		return struct{ Head any; Tail int64 }{Head: xalRevAppend(acc, cls), Tail: seq}
	} else if (!(pairp(alHead(cls)) && alTruthy(xalProperListP(alHead(cls))))) {
		return xalT9cScCondCls(alTail(cls), psub, tsub, targets, seq, alCons(alHead(cls), acc))
	} else {
		br := xalT9cScList(alHead(cls), psub, tsub, targets, seq, nil)
		return xalT9cScCondCls(alTail(cls), psub, tsub, targets, alTail(br), alCons(alHead(br), acc))
	}
}

// Capture-avoiding, scope-aware substitution for trait contracts: renames free trait parameters via `psub`
// (alpha-renaming any colliding local binder), substitutes type annotations via `tsub` only, and preserves quotes.
// local
func xalT9cSubstContract(e any, psub map[string]any, tsub map[string]any, targets map[string]bool, seq int64) struct{ Head any; Tail int64 } {
	if (symbolp(e) && (!(e == nil))) {
		low := stringDowncase(alStr(e))
		return struct{ Head any; Tail int64 }{Head: func() any { if alHas(psub, low) { return psub[low] }; return e }(), Tail: seq}
	} else if (!pairp(e)) {
		return struct{ Head any; Tail int64 }{Head: e, Tail: seq}
	} else if (!alTruthy(xalProperListP(e))) {
		return struct{ Head any; Tail int64 }{Head: e, Tail: seq}
	} else if (alEq(alHead(e), alSym("quote")) ||
		alEq(alHead(e), alSym("quasiquote")) ||
		alEq(alHead(e), alSym("__xa_vec_lit"))) {
		return struct{ Head any; Tail int64 }{Head: e, Tail: seq}
	} else {
		hn := xalT9cHead(e)
		if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) && pairp(alTail(e))) {
			br := xalT9cScBinds(alHead(alTail(e)), psub, psub, tsub, targets, alEqual(hn, "let*"), seq, nil)
			bod := xalT9cScList(alTail(alTail(e)), alAt(br, 1), tsub, alAt(br, 2), alAt(br, 3), nil)
			return struct{ Head any; Tail int64 }{Head: alCons(alHead(e), alCons(alAt(br, 0), alHead(bod))), Tail: alTail(bod)}
		} else if (alEqual(hn, "lambda") && pairp(alTail(e))) {
			pr := xalT9cScBinders(alHead(alTail(e)), psub, tsub, targets, seq, nil)
			rest := alTail(alTail(e))
			hasr := (pairp(rest) && alEq(alHead(rest), alSym("->")) && pairp(alTail(rest)))
			pre := func() any { if alTruthy(hasr) { return []any{alSym("->"), xalT9cSubst(nth(1, rest), tsub)} }; return nil }()
			bod := xalT9cScList(
				func() any { if alTruthy(hasr) { return alTail(alTail(rest)) }; return rest }(),
				alAt(pr, 1),
				tsub,
				alAt(pr, 2),
				alAt(pr, 3),
				nil,
			)
			return struct{ Head any; Tail int64 }{Head: alCons(alHead(e), alCons(alAt(pr, 0), xalAppendFast(pre, alHead(bod)))), Tail: alTail(bod)}
		} else if ((alEqual(hn, "bind") || alEqual(hn, "mv-let")) && pairp(alTail(e)) && pairp(alTail(alTail(e)))) {
			prod := xalT9cSubstContract(nth(2, e), psub, tsub, targets, seq)
			pr := xalT9cScBinders(alHead(alTail(e)), psub, tsub, targets, alTail(prod), nil)
			bod := xalT9cScList(alTail(alTail(alTail(e))), alAt(pr, 1), tsub, alAt(pr, 2), alAt(pr, 3), nil)
			return struct{ Head any; Tail int64 }{Head: alCons(alHead(e), alCons(alAt(pr, 0), alCons(alHead(prod), alHead(bod)))), Tail: alTail(bod)}
		} else if (alEqual(hn, "match") && pairp(alTail(e))) {
			sr := xalT9cSubstContract(alHead(alTail(e)), psub, tsub, targets, seq)
			cr := xalT9cScMatchCls(alTail(alTail(e)), psub, tsub, targets, alTail(sr), nil)
			return struct{ Head any; Tail int64 }{Head: alCons(alHead(e), alCons(alHead(sr), alHead(cr))), Tail: alTail(cr)}
		} else if (alEqual(hn, "case") && pairp(alTail(e))) {
			sr := xalT9cSubstContract(alHead(alTail(e)), psub, tsub, targets, seq)
			cr := xalT9cScCaseCls(alTail(alTail(e)), psub, tsub, targets, alTail(sr), nil)
			return struct{ Head any; Tail int64 }{Head: alCons(alHead(e), alCons(alHead(sr), alHead(cr))), Tail: alTail(cr)}
		} else if alEqual(hn, "cond") {
			cr := xalT9cScCondCls(alTail(e), psub, tsub, targets, seq, nil)
			return struct{ Head any; Tail int64 }{Head: alCons(alHead(e), alHead(cr)), Tail: alTail(cr)}
		} else if symbolp(alHead(e)) {
			ar := xalT9cScList(alTail(e), psub, tsub, targets, seq, nil)
			return struct{ Head any; Tail int64 }{Head: alCons(alHead(e), alHead(ar)), Tail: alTail(ar)}
		} else {
			return xalT9cScList(e, psub, tsub, targets, seq, nil)
		}
	}
}

// Lowercase hex digit of one nibble, the alphabet of the `z<hh>` escape of the shared naming contract.
// local
func xalT9cHex(v int64) string {
	return alSub("0123456789abcdef", v, alWrap((v + 1)))
}

// Z-encodes one lowercased name component in O(N) time using chunk accumulation and `bytes-concat`.
// local
func xalT9cZencLoop(s string, i int64, n int64, seg int64, acc any) string {
	if (i >= n) {
		if ((acc == nil) && (seg == 0)) {
			return s
		} else {
			return bytesConcat(reverse(func() any { if (seg < n) { return alCons(alSub(s, seg, n), acc) }; return acc }()))
		}
	} else {
		c := alAt(s, i)
		if ((!(c == 122)) && (((c >= 97) && (c <= 122)) || ((c >= 48) && (c <= 57)))) {
			return xalT9cZencLoop(s, alWrap((i + 1)), n, seg, acc)
		} else {
			acc1 := func() any { if (i > seg) { return alCons(alSub(s, seg, i), acc) }; return acc }()
			esc := func() any { if (c == 122) { return "zz" }; return alCat("z", xalT9cHex(alShr(c, 4)), xalT9cHex((c & 15))) }()
			return xalT9cZencLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons(esc, acc1))
		}
	}
}

// Z-encoded component of a generated name.
// local
func xalT9cZenc(s string) string {
	return xalT9cZencLoop(s, 0, alLen(s), 0, nil)
}

// The compiler's impl helper name `__xat_impl_<trait>_<type>_<method>`, so an extracted theorem names the very
// function the compiled binary calls.  The trait component carries the qualified `m/ord`, while the method
// component uses the unqualified BASE name `cmp`, matching `xa-tr-base-name`.
// local
func xalT9cImplName(tlow string, ty string, mlow string) AlSym {
	return alSym(alCat("__xat_impl_", xalT9cZenc(tlow), "_", xalT9cZenc(ty), "_", xalT9cZenc(xalT9cBaseName(mlow))))
}

// Checks one impl member against its trait method and lowers it to a concrete `__xat_impl_...` defun whose
// trait contracts, renamed positionally without variable capture, precede the impl's own contracts and body.
// local
func xalT9cLowerMember(mem any, trec []any, tlow string, ctys string, hty any, what string) XalRespair {
	return xalLetOk(
		(mr(xalT9cParseMember(mem, what)))(),
		func() any {
			mlow := stringDowncase(alStr(alAt(mr, 0)))
			tm := xalT9cFindMethod(alAt(trec, 2), mlow)
			if (tm == nil) {
				return alCons(nil, alCat("Trait error: ", what, " defines unknown method ", mlow))
			} else if (!(xalProperListLen(alAt(mr, 1)) == xalProperListLen(alAt(tm, 1)))) {
				return alCons(nil, alCat("Trait error: ", what, " method ", mlow, " has the wrong parameter count"))
			} else {
				tsub := alPut(map[any]any{}, stringDowncase(alStr(alAt(trec, 1))), hty)
				wantp := xalT9cSubst(alAt(tm, 1), tsub)
				wantr := xalT9cSubst(alAt(tm, 2), tsub)
				if (!(alTruthy(xalT9cParamTypesEqP(wantp, alAt(mr, 1))))) {
					return alCons(nil, alCat("Trait error: ", what, " method ", mlow, " has a parameter type that differs from the trait signature"))
				} else if (!(alTruthy(xalT9cTypeEqP(wantr, alAt(mr, 2))))) {
					return alCons(nil, alCat("Trait error: ", what, " method ", mlow, " has a return type that differs from the trait signature"))
				} else {
					psub := xalT9cContractSub(alAt(tm, 1), alAt(mr, 1), map[any]any{})
					targets := xalT9cContractTargets(alAt(mr, 1), map[any]any{})
					tcs := alHead(xalT9cScList(alAt(tm, 3), psub, tsub, targets, 0, nil))
					nm := xalT9cImplName(tlow, ctys, mlow)
					return alCons(true, alCons(mlow, alCons(alSym("def"), alCons(nm, alCons(alAt(mr, 1), alCons(alSym("->"), alCons(alAt(mr, 2), xalAppendFast(tcs, xalAppendFast(alAt(mr, 3), alAt(mr, 4))))))))))
				}
			}
		}(),
	)
}

// Lowers every member of one impl block in source order, rejecting duplicate members.
// local
func xalT9cLowerMembers(ms any, trec []any, tlow string, ctys string, hty any, what string, got map[string]bool, acc []any) XalRespair {
	if (ms == nil) {
		return alCons(true, alCons(reverse(acc), got))
	} else if (!pairp(ms)) {
		return alCons(nil, alCat("Trait error: malformed member list in ", what))
	} else {
		return xalLetOk(
			(lr(xalT9cLowerMember(alHead(ms), trec, tlow, ctys, hty, what)))(),
			func() any {
				if alHas(got, alHead(lr)) {
					return alCons(nil, alCat("Trait error: duplicate member ", alHead(lr), " in ", what))
				} else {
					return xalT9cLowerMembers(
						alTail(ms),
						trec,
						tlow,
						ctys,
						hty,
						what,
						alPut(got, alHead(lr), true),
						alCons(alTail(lr), acc),
					)
				}
			}(),
		)
	}
}

// The lowercased supertrait names of a parsed trait record (empty for a trait with no `:super`).
// local
func xalT9cTraitSupers(trec []any) []string {
	if (alLen(trec) >= 4) {
		return alAt(trec, 3)
	} else {
		panic("non-exhaustive")
	}
}

// The default body of a trait method record, or nil for a bodyless spec.
// local
func xalT9cMethodBody(m []any) any {
	if (alLen(m) >= 5) {
		return alAt(m, 4)
	} else {
		return nil
	}
}

// Worklist closure over the supertrait relation: every name must be a declared trait, and the bounded fuel
// makes the walk total even on a malformed table.
// local
func xalT9cClosureLoop(work []string, traits map[string]any, fuel int64, seen map[string]bool, acc []string) XalRespair {
	if (work == nil) {
		return alCons(true, reverse(acc))
	} else if (fuel <= 0) {
		return alCons(nil, "Trait error: supertrait chain is too deep")
	} else if (!(alHas(traits, alHead(work)))) {
		return alCons(nil, alCat("Trait error: undeclared supertrait ", alHead(work)))
	} else if alHas(seen, alHead(work)) {
		return xalT9cClosureLoop(alTail(work), traits, alWrap((fuel - 1)), seen, acc)
	} else {
		return xalT9cClosureLoop(
			xalAppendFast(xalT9cTraitSupers(traits[alHead(work)]), alTail(work)),
			traits,
			alWrap((fuel - 1)),
			alPut(seen, alHead(work), true),
			alCons(alHead(work), acc),
		)
	}
}

// Transitive supertrait closure of one trait's direct supertraits.
// local
func xalT9cSupersOf(tlow string, traits map[string]any) XalRespair {
	return xalT9cClosureLoop(xalT9cTraitSupers(traits[tlow]), traits, 512, map[any]any{}, nil)
}

// Rejects an undeclared supertrait and any supertrait cycle (a trait that is its own supertrait).
// local
func xalT9cCheckSupers(keys []string, traits map[string]any) XalRespair {
	if (keys == nil) {
		return alCons(true, nil)
	} else {
		return xalLetOk(
			(cl(xalT9cSupersOf(alHead(keys), traits)))(),
			func() any { if alTruthy(xalT9cStrMemP(alHead(keys), cl)) { return alCons(nil, alCat("Trait error: supertrait cycle involving trait ", alHead(keys))) }; return xalT9cCheckSupers(alTail(keys), traits) }(),
		)
	}
}

// Collects every `(impl (Trait Ty) ...)` pair of the program, so an impl's supertrait obligations can be
// checked against impls declared later in the file.
// local
func xalT9cImplPairs(forms any, mts map[string]bool, acc []any) []any {
	if (!pairp(forms)) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if ((!(alEq(xalT9cKind(f), alSym("impl")))) || alTruthy(xalT9cParamImplP(f))) {
			return xalT9cImplPairs(alTail(forms), mts, acc)
		} else {
			hdr := func() any { if (alTruthy(xalProperListP(f)) && pairp(alTail(f))) { return alHead(alTail(f)) }; return nil }()
			return xalT9cImplPairs(
				alTail(forms),
				mts,
				func() any {
					if (!(pairp(hdr) &&
						alTruthy(xalProperListP(hdr)) &&
						(xalProperListLen(hdr) == 2) &&
						symbolp(alHead(hdr)) &&
						(!(alHead(hdr) == nil)))) {
						return acc
					} else if (symbolp(nth(1, hdr)) && (!(nth(1, hdr) == nil))) {
						return alCons(alCons(stringDowncase(alStr(alHead(hdr))), stringDowncase(alStr(nth(1, hdr)))), acc)
					} else if pairp(nth(1, hdr)) {
						return alCons(alCons(stringDowncase(alStr(alHead(hdr))), xalT9cTyKey(xalT9cTyOf(nth(1, hdr), map[any]any{}, mts))), acc)
					} else {
						return acc
					}
				}(),
			)
		}
	}
}

// Tests membership of a `(trait . type)` impl pair in the program's collected impl list.
// local
func xalT9cPairMemP(tlow string, ty string, ps []any) bool {
	if (ps == nil) {
		return nil
	} else if (alEqual(alHead(alHead(ps)), tlow) && alEqual(alTail(alHead(ps)), ty)) {
		return true
	} else {
		return xalT9cPairMemP(tlow, ty, alTail(ps))
	}
}

// Every supertrait of an implemented trait must itself be implemented for the same concrete type.
// local
func xalT9cCheckSuperImpls1(sups []string, ty string, tlow string, ps []any) XalRespair {
	if (sups == nil) {
		return alCons(true, nil)
	} else if alTruthy(xalT9cPairMemP(alHead(sups), ty, ps)) {
		return xalT9cCheckSuperImpls1(alTail(sups), ty, tlow, ps)
	} else {
		return alCons(nil, alCat("Trait error: impl of trait ", tlow, " for ", ty, " needs an impl of its supertrait ", alHead(sups), " for ", ty))
	}
}

// Checks the supertrait obligation of every impl in the program.
// local
func xalT9cCheckSuperImpls(ps []any, all []any, traits map[string]any) XalRespair {
	if (ps == nil) {
		return alCons(true, nil)
	} else {
		tlow := alHead(alHead(ps))
		if (!(alHas(traits, tlow))) {
			return xalT9cCheckSuperImpls(alTail(ps), all, traits)
		} else {
			return xalLetOk(
				(sups(xalT9cSupersOf(tlow, traits)))(_r(xalT9cCheckSuperImpls1(sups, alTail(alHead(ps)), tlow, all))),
				xalT9cCheckSuperImpls(alTail(ps), all, traits),
			)
		}
	}
}

// Instantiates every trait default method an impl omitted, at the impl's concrete type, and lowers it like an
// ordinary member so the trait's contracts are verified at that type; a bodyless method stays mandatory.
// local
func xalT9cAddDefaults(ms []any, trec []any, tlow string, ctys string, hty any, what string, got map[string]bool, acc []any) XalRespair {
	if (ms == nil) {
		return alCons(true, reverse(acc))
	} else if alHas(got, stringDowncase(alStr(alAt(alHead(ms), 0)))) {
		return xalT9cAddDefaults(alTail(ms), trec, tlow, ctys, hty, what, got, acc)
	} else if (xalT9cMethodBody(alHead(ms)) == nil) {
		return alCons(nil, alCat("Trait error: ", what, " is missing method ", stringDowncase(alStr(alAt(alHead(ms), 0)))))
	} else {
		m := alHead(ms)
		tvlow := stringDowncase(alStr(alAt(trec, 1)))
		tsub := alPut(map[any]any{}, tvlow, hty)
		tvset := alPut(map[any]any{}, tvlow, true)
		nps := xalT9cSubstBinders(alAt(m, 1), tsub, nil)
		nret := xalT9cSubst(alAt(m, 2), tsub)
		return xalLetOk(
			(nbody(xalT9cInstList(xalT9cMethodBody(m), tsub, tvset, nil)))(),
			func() any {
				synth := alCons(alSym("def"), alCons(alAt(m, 0), alCons(nps, alCons(alSym("->"), alCons(nret, nbody)))))
				return xalLetOk(
					(lr(xalT9cLowerMember(synth, trec, tlow, ctys, hty, what)))(),
					xalT9cAddDefaults(alTail(ms), trec, tlow, ctys, hty, what, got, alCons(alTail(lr), acc)),
				)
			}(),
		)
	}
}

// Validates an `(impl (Trait Ty) def ...)` block and returns its key together with the generated defuns.
// `Ty` is a type NAME or, for a monomorphized parameterized impl, a concrete container type expression
// whose canonical key (`(list i64)`) becomes the type component of the lowered helper names.
// local
func xalT9cLowerImpl(f any, traits map[string]any, impls map[string]bool, mts map[string]bool, gen bool) XalRespair {
	hdr := func() any { if (alTruthy(xalProperListP(f)) && pairp(alTail(f))) { return alHead(alTail(f)) }; return nil }()
	if (!(alTruthy(xalProperListP(f)) && (xalProperListLen(f) >= 2))) {
		return alCons(nil, "Trait error: malformed impl block")
	} else if (!(pairp(hdr) &&
		alTruthy(xalProperListP(hdr)) &&
		(xalProperListLen(hdr) == 2) &&
		symbolp(alHead(hdr)) &&
		(!(alHead(hdr) == nil)) &&
		((symbolp(nth(1, hdr)) && (!(nth(1, hdr) == nil))) ||
			(pairp(nth(1, hdr)) && alTruthy(xalProperListP(nth(1, hdr))))))) {
		return alCons(nil, "Trait error: malformed impl header, expected (TraitName ConcreteType)")
	} else {
		tlow := stringDowncase(alStr(alHead(hdr)))
		hty := nth(1, hdr)
		cty := xalT9cTyOf(hty, map[any]any{}, mts)
		ctys := func() any {
			if symbolp(hty) {
				return stringDowncase(alStr(hty))
			} else if (cty == nil) {
				return formatSexp(hty)
			} else {
				return xalT9cTyKey(cty)
			}
		}()
		what := alCat("impl (", tlow, " ", ctys, ")")
		key := alCat(tlow, "/", ctys)
		if (!(alHas(traits, tlow))) {
			return alCons(nil, alCat("Trait error: impl of undeclared trait ", tlow))
		} else if (!(alTruthy(xalT9cConcreteTyP(cty, mts)) ||
			(alTruthy(gen) && alTruthy(xalT9cContainerTyP(cty, mts))))) {
			return alCons(nil, alCat("Trait error: unmodeled trait type ", ctys, "; only i64, bool, str and declared pure struct or data types whose fields are", " themselves modelled may carry an impl, and a container type only through a", " parameterized impl"))
		} else if alHas(impls, key) {
			return alCons(nil, alCat("Trait error: duplicate impl of trait ", tlow, " for ", ctys))
		} else {
			trec := traits[tlow]
			return xalLetOk(
				(lr(xalT9cLowerMembers(alTail(alTail(f)), trec, tlow, ctys, hty, what, map[any]any{}, nil)))(),
				xalLetOk(
					(dr(xalT9cAddDefaults(alAt(trec, 2), trec, tlow, ctys, hty, what, alTail(lr), nil)))(),
					alCons(true, alCons(key, xalAppendFast(alHead(lr), dr))),
				),
			)
		}
	}
}

// Validates one type variable's list of trait bounds `(Trait1 Trait2 ...)`, rejecting undeclared or duplicate bounds.
// local
func xalT9cParseBounds(ts any, fname AlSym, tv any, traits map[string]any, seen map[string]bool, acc []string) XalRespair {
	if (!pairp(ts)) {
		return alCons(true, reverse(acc))
	} else {
		tn := alHead(ts)
		tlow := func() any { if (symbolp(tn) && (!(tn == nil))) { return stringDowncase(alStr(tn)) }; return "" }()
		if (!(alHas(traits, tlow))) {
			return alCons(nil, alCat("Trait error: generic ", alStr(fname), " constrains ", alStr(tv), " by undeclared trait ", alStr(tn)))
		} else if alHas(seen, tlow) {
			return alCons(nil, alCat("Trait error: duplicate trait constraint ", tlow, " on ", alStr(tv), " in generic ", alStr(fname)))
		} else {
			return xalT9cParseBounds(alTail(ts), fname, tv, traits, alPut(seen, tlow, true), alCons(tlow, acc))
		}
	}
}

// Closes a type variable's declared trait bounds under the supertrait relation: a bound `Ord` whose
// `:super` names `Eq` grants `Eq` on that variable inside the constrained generic.
// local
func xalT9cCloseBounds(bs []string, traits map[string]any) XalRespair {
	if (bs == nil) {
		return alCons(true, bs)
	} else {
		return xalT9cClosureLoop(bs, traits, 512, map[any]any{}, nil)
	}
}

// Parses a constrained generic header, partitioning `(tyvar Trait ...)` constraints from preserved `!e` binders
// and rejecting a bare value type parameter or a constraint naming an undeclared or duplicate trait.
// local
func xalT9cParseHdr(xs any, fname AlSym, traits map[string]any, seen map[string]bool, cacc []any, eacc []any) XalRespair {
	if (xs == nil) {
		return alCons(true, alCons(reverse(cacc), reverse(eacc)))
	} else if (!pairp(xs)) {
		return alCons(nil, alCat("Trait error: malformed header of generic ", alStr(fname)))
	} else if alTruthy(xalSymBangP(alHead(xs))) {
		if (!alTruthy(xalEffVarSymP(alHead(xs)))) {
			return alCons(nil, alCat("Trait error: invalid effect binder ", alStr(alHead(xs)), " in generic ", alStr(fname)))
		} else {
			return xalT9cParseHdr(alTail(xs), fname, traits, seen, cacc, alCons(alHead(xs), eacc))
		}
	} else if (!(pairp(alHead(xs)) &&
		alTruthy(xalProperListP(alHead(xs))) &&
		(xalProperListLen(alHead(xs)) >= 2))) {
		return alCons(nil, alCat("Trait error: every type parameter of constrained generic ", alStr(fname), " must be a (tyvar Trait ...) constraint"))
	} else {
		tv := alHead(alHead(xs))
		if (!alTruthy(xalTparamSymValidP(tv))) {
			return alCons(nil, alCat("Trait error: invalid constrained type parameter ", alStr(tv), " in generic ", alStr(fname)))
		} else if alHas(seen, stringDowncase(alStr(tv))) {
			return alCons(nil, alCat("Trait error: duplicate type parameter ", alStr(tv), " in generic ", alStr(fname)))
		} else {
			return xalLetOk(
				(bnds0(xalT9cParseBounds(alTail(alHead(xs)), fname, tv, traits, map[any]any{}, nil)))(bnds(xalT9cCloseBounds(bnds0, traits))),
				xalT9cParseHdr(
					alTail(xs),
					fname,
					traits,
					alPut(seen, stringDowncase(alStr(tv)), true),
					alCons(alCons(tv, bnds), cacc),
					eacc,
				),
			)
		}
	}
}

// True for a type expression built only from proper lists: a dotted one is refused rather than carried into
// substitution, where it would crash the pass instead of failing closed.
// local
func xalT9cTyProperP(ty any) bool {
	if (!pairp(ty)) {
		return true
	} else if (!alTruthy(xalProperListP(ty))) {
		return nil
	} else {
		return xalT9cTyProperListP(ty)
	}
}

// Component check of `xal-t9c-ty-proper-p`.
// local
func xalT9cTyProperListP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else if (!alTruthy(xalT9cTyProperP(alHead(xs)))) {
		return nil
	} else {
		return xalT9cTyProperListP(alTail(xs))
	}
}

// Refuses a constrained generic whose parameter list carries a type expression this pass cannot substitute.
// local
func xalT9cParamsProperP(ps any, fname AlSym) XalRespair {
	if (!pairp(ps)) {
		return alCons(true, true)
	} else if (pairp(alHead(ps)) &&
		alTruthy(xalProperListP(alHead(ps))) &&
		(xalProperListLen(alHead(ps)) >= 2) &&
		(!(alTruthy(xalT9cTyProperP(nth(1, alHead(ps))))))) {
		return alCons(nil, alCat("Trait error: malformed parameter type in constrained generic ", alStr(fname)))
	} else {
		return xalT9cParamsProperP(alTail(ps), fname)
	}
}

// Parses a constrained generic def into `(vec keyword name constraints effects params signature tail)`.
// local
func xalT9cParseGeneric(f any, traits map[string]any, decls map[string]bool) XalRespair {
	hdr := func() any { if (alTruthy(xalProperListP(f)) && pairp(alTail(f))) { return alHead(alTail(f)) }; return nil }()
	if (!(alTruthy(xalProperListP(f)) &&
		(xalProperListLen(f) >= 4) &&
		pairp(hdr) &&
		alTruthy(xalProperListP(hdr)) &&
		symbolp(alHead(hdr)) &&
		(!(alHead(hdr) == nil)) &&
		(!(alEq(alHead(hdr), true))))) {
		return alCons(nil, "Trait error: malformed constrained generic def")
	} else {
		fname := alHead(hdr)
		if (alTruthy(xalT9cReservedNameP(fname)) || alHas(decls, stringDowncase(alStr(fname)))) {
			return alCons(nil, alCat("Trait error: reserved name: constrained generic ", alStr(fname), " shadows a builtin, special form, declaration keyword, type name", " or another declaration of this program"))
		} else {
			return xalLetOk(
				(_pp(xalT9cParamsProperP(nth(2, f), fname)))(hr(xalT9cParseHdr(alTail(hdr), fname, traits, map[any]any{}, nil, nil))),
				func() any {
					rest := alTail(alTail(alTail(f)))
					n1 := func() any { if (pairp(rest) && alEq(alHead(rest), alSym("->")) && pairp(alTail(rest))) { return 2 }; return 0 }()
					sp1 := xalT9cSplitAt(rest, n1, nil)
					n2 := func() any { if (pairp(alTail(sp1)) && alTruthy(xalT9cEffSpecP(alHead(alTail(sp1))))) { return 1 }; return 0 }()
					sp2 := xalT9cSplitAt(alTail(sp1), n2, nil)
					return alCons(true, []any{
						alHead(f),
						fname,
						alHead(hr),
						alTail(hr),
						nth(2, f),
						xalAppendFast(alHead(sp1), alHead(sp2)),
						alTail(sp2),
					})
				}(),
			)
		}
	}
}

// Maps each constrained type variable to its concrete instantiation for one product combination.
// local
func xalT9cBuildSub(cs []any, tys []string, sub map[string]any) map[string]any {
	if ((cs == nil) || (tys == nil)) {
		return sub
	} else {
		return xalT9cBuildSub(
			alTail(cs),
			alTail(tys),
			alPut(sub, stringDowncase(alStr(alHead(alHead(cs)))), alSym(alHead(tys))),
		)
	}
}

// Set of a generic's constrained type variables mapped to their lists of required trait names.
// local
func xalT9cTvset(cs []any, acc map[string]any) map[string]any {
	if (cs == nil) {
		return acc
	} else {
		return xalT9cTvset(
			alTail(cs),
			alPut(acc, stringDowncase(alStr(alHead(alHead(cs)))), alTail(alHead(cs))),
		)
	}
}

// Collects z-encoded instance type suffixes in O(N) time.
// local
func xalT9cInstParts(tys []string, acc any) []string {
	if (tys == nil) {
		return reverse(acc)
	} else {
		return xalT9cInstParts(alTail(tys), alCons(xalT9cZenc(alHead(tys)), alCons("_", acc)))
	}
}

// Builds the locked instance name `<fname>__xat_<ty1>[_<ty2>...]`.
// local
func xalT9cInstName(fname AlSym, tys []string, acc string) string {
	return bytesConcat(alCons(alStr(fname), alCons("__xat", alCons(acc, xalT9cInstParts(tys, nil)))))
}

// Rewrites a binder's declared type while leaving the bound name alone (supporting inline-refined params too).
// local
func xalT9cSubstBinder(bv any, sub map[string]any) any {
	if (pairp(bv) && alTruthy(xalProperListP(bv)) && (xalProperListLen(bv) == 2)) {
		return []any{alHead(bv), xalT9cSubst(nth(1, bv), sub)}
	} else if (pairp(bv) && alTruthy(xalProperListP(bv)) && (xalProperListLen(bv) == 3)) {
		return []any{alHead(bv), xalT9cSubst(nth(1, bv), sub), nth(2, bv)}
	} else {
		return bv
	}
}

// Substitutes the declared type of every typed entry in a parameter or binder list.
// local
func xalT9cSubstBinders(ps any, sub map[string]any, acc []any) any {
	if (!pairp(ps)) {
		return xalRevAppend(acc, ps)
	} else {
		return xalT9cSubstBinders(alTail(ps), sub, alCons(xalT9cSubstBinder(alHead(ps), sub), acc))
	}
}

// Instantiates a generic body: type variables are replaced inside type annotations only, and one found in a
// value position fails closed instead of silently becoming a concrete type name.
// local
func xalT9cInstExpr(e any, sub map[string]any, tvset map[string]any) XalRespair {
	if (symbolp(e) && (!(e == nil)) && alHas(tvset, stringDowncase(alStr(e)))) {
		return alCons(nil, alCat("Trait error: type variable ", stringDowncase(alStr(e)), " used in a value position of a constrained generic"))
	} else if (!pairp(e)) {
		return alCons(true, e)
	} else if (alEq(alHead(e), alSym("quote")) || alEq(alHead(e), alSym("quasiquote"))) {
		return alCons(true, e)
	} else {
		hn := xalT9cHead(e)
		if (alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) {
			return xalT9cInstLet(e, sub, tvset)
		} else if alEqual(hn, "lambda") {
			return xalT9cInstLambda(e, sub, tvset)
		} else if (alEqual(hn, "bind") || alEqual(hn, "mv-let")) {
			return xalT9cInstBind(e, sub, tvset)
		} else {
			return xalT9cInstList(e, sub, tvset, nil)
		}
	}
}

// Instantiates each element of a form list, preserving any dotted tail.
// local
func xalT9cInstList(xs any, sub map[string]any, tvset map[string]any, acc []any) XalRespair {
	if (xs == nil) {
		return alCons(true, reverse(acc))
	} else if (!pairp(xs)) {
		return alCons(true, xalRevAppend(acc, xs))
	} else {
		return xalLetOk(
			(r(xalT9cInstExpr(alHead(xs), sub, tvset)))(),
			xalT9cInstList(alTail(xs), sub, tvset, alCons(r, acc)),
		)
	}
}

// Instantiates a `let`-family form: binder annotations are substituted, initializers and body are walked.
// local
func xalT9cInstLet(e any, sub map[string]any, tvset map[string]any) XalRespair {
	if (!pairp(alTail(e))) {
		return xalT9cInstList(e, sub, tvset, nil)
	} else {
		return xalLetOk(
			(bs(xalT9cInstBinds(alHead(alTail(e)), sub, tvset, nil)))(body(xalT9cInstList(alTail(alTail(e)), sub, tvset, nil))),
			alCons(true, alCons(alHead(e), alCons(bs, body))),
		)
	}
}

// Substitutes each typed binder's annotation and instantiates its initializer.
// local
func xalT9cInstBinds(bs any, sub map[string]any, tvset map[string]any, acc []any) XalRespair {
	if (!pairp(bs)) {
		return alCons(true, xalRevAppend(acc, bs))
	} else if (!(pairp(alHead(bs)) &&
		alTruthy(xalProperListP(alHead(bs))) &&
		(xalProperListLen(alHead(bs)) == 2))) {
		return xalLetOk(
			(r(xalT9cInstExpr(alHead(bs), sub, tvset)))(),
			xalT9cInstBinds(alTail(bs), sub, tvset, alCons(r, acc)),
		)
	} else {
		return xalLetOk(
			(ir(xalT9cInstExpr(nth(1, alHead(bs)), sub, tvset)))(),
			xalT9cInstBinds(
				alTail(bs),
				sub,
				tvset,
				alCons([]any{xalT9cSubstBinder(alHead(alHead(bs)), sub), ir}, acc),
			),
		)
	}
}

// Instantiates a lambda: parameter and return annotations are substituted, the body is walked.
// local
func xalT9cInstLambda(e any, sub map[string]any, tvset map[string]any) XalRespair {
	if (!pairp(alTail(e))) {
		return alCons(true, e)
	} else {
		ps := xalT9cSubstBinders(alHead(alTail(e)), sub, nil)
		rest := alTail(alTail(e))
		hasr := (pairp(rest) && alEq(alHead(rest), alSym("->")) && pairp(alTail(rest)))
		pre := func() any { if alTruthy(hasr) { return []any{alSym("->"), xalT9cSubst(nth(1, rest), sub)} }; return nil }()
		body := func() any { if alTruthy(hasr) { return alTail(alTail(rest)) }; return rest }()
		return xalLetOk(
			(br(xalT9cInstList(body, sub, tvset, nil)))(),
			alCons(true, alCons(alHead(e), alCons(ps, xalAppendFast(pre, br)))),
		)
	}
}

// Instantiates `bind` / `mv-let`: binder annotations are substituted, producer and body are walked.
// local
func xalT9cInstBind(e any, sub map[string]any, tvset map[string]any) XalRespair {
	if (!(pairp(alTail(e)) && pairp(alTail(alTail(e))))) {
		return xalT9cInstList(e, sub, tvset, nil)
	} else {
		return xalLetOk(
			(pr(xalT9cInstExpr(nth(2, e), sub, tvset)))(br(xalT9cInstList(alTail(alTail(alTail(e))), sub, tvset, nil))),
			alCons(true, alCons(alHead(e), alCons(xalT9cSubstBinders(alHead(alTail(e)), sub, nil), alCons(pr, br)))),
		)
	}
}

// Builds one monomorphic instance of a constrained generic for a concrete type assignment.
// local
func xalT9cMakeInstance(g []any, tys []string) XalRespair {
	sub := xalT9cBuildSub(alAt(g, 2), tys, map[any]any{})
	tvset := xalT9cTvset(alAt(g, 2), map[any]any{})
	nm := alSym(xalT9cInstName(alAt(g, 1), tys, ""))
	hdr := func() any { if (alAt(g, 3) == nil) { return nm }; return alCons(nm, alAt(g, 3)) }()
	ps := xalT9cSubstBinders(alAt(g, 4), sub, nil)
	pre := xalT9cSubst(alAt(g, 5), sub)
	return xalLetOk(
		(tail(xalT9cInstList(alAt(g, 6), sub, tvset, nil)))(),
		alCons(true, alCons(alAt(g, 0), alCons(hdr, alCons(ps, xalAppendFast(pre, tail))))),
	)
}

// True when `ty` implements every trait in `tr-list`.
// local
func xalT9cHasAllImplsP(trList []string, ty string, impls map[string]bool) bool {
	if (trList == nil) {
		return true
	} else if (!(alHas(impls, alCat(alHead(trList), "/", ty)))) {
		return nil
	} else {
		return xalT9cHasAllImplsP(alTail(trList), ty, impls)
	}
}

// Concrete types implementing every trait in `tr-list`, in the locked i64, bool, str order.
// local
func xalT9cImplTypes(trList []string, impls map[string]bool, cands []string, acc []string) []string {
	if (cands == nil) {
		return reverse(acc)
	} else if alTruthy(xalT9cHasAllImplsP(trList, alHead(cands), impls)) {
		return xalT9cImplTypes(trList, impls, alTail(cands), alCons(alHead(cands), acc))
	} else {
		return xalT9cImplTypes(trList, impls, alTail(cands), acc)
	}
}

// Per-constraint candidate type lists in header order; a constraint set with no common impl fails closed.
// local
func xalT9cCandLists(cs []any, impls map[string]bool, cands []string, acc []any) XalRespair {
	if (cs == nil) {
		return alCons(true, reverse(acc))
	} else {
		trList := alTail(alHead(cs))
		tys := xalT9cImplTypes(trList, impls, cands, nil)
		if (tys == nil) {
			return alCons(nil, alCat("Trait error: missing impl: trait ", alHead(trList), " has no matching impl"))
		} else {
			return xalT9cCandLists(alTail(cs), impls, cands, alCons(tys, acc))
		}
	}
}

// Prefixes one concrete type onto every tail combination of the cartesian product.
// local
func xalT9cProdCons(h string, tails []any, acc []any) []any {
	if (tails == nil) {
		return reverse(acc)
	} else {
		return xalT9cProdCons(h, alTail(tails), alCons(alCons(h, alHead(tails)), acc))
	}
}

// Joins each head type's expansions so the first type variable varies slowest.
// local
func xalT9cProdJoin(heads []string, tails []any, acc []any) []any {
	if (heads == nil) {
		return acc
	} else {
		return xalT9cProdJoin(
			alTail(heads),
			tails,
			xalAppendFast(acc, xalT9cProdCons(alHead(heads), tails, nil)),
		)
	}
}

// Cartesian product of the per-constraint type lists, in header order.
// local
func xalT9cProd(lists []any) []any {
	if (lists == nil) {
		return []any{nil}
	} else {
		return xalT9cProdJoin(alHead(lists), xalT9cProd(alTail(lists)), nil)
	}
}

// Builds every instance of one combination list, keeping product order.
// local
func xalT9cMakeInstances(g []any, combos []any, acc []any) XalRespair {
	if (combos == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xalLetOk(
			(inst(xalT9cMakeInstance(g, alHead(combos))))(),
			xalT9cMakeInstances(g, alTail(combos), alCons(inst, acc)),
		)
	}
}

// Expands one constrained generic into its instances while enforcing the 64-instance per-program cap.
// local
func xalT9cExpandGeneric(g []any, impls map[string]bool, cands []string, budget int64) XalRespair {
	return xalLetOk(
		(lists(xalT9cCandLists(alAt(g, 2), impls, cands, nil)))(),
		func() any {
			if (xalT9cProdCount(lists, 1, budget) > budget) {
				return alCons(nil, "Trait error: constrained generic expansion exceeds the 64-instance per-program cap")
			} else {
				combos := xalT9cProd(lists)
				n := xalProperListLen(combos)
				if (n > budget) {
					return alCons(nil, "Trait error: constrained generic expansion exceeds the 64-instance per-program cap")
				} else {
					return xalLetOk(
						(insts(xalT9cMakeInstances(g, combos, nil)))(),
						alCons(true, alCons(insts, alWrap((budget - n)))),
					)
				}
			}
		}(),
	)
}

// Size of the cartesian product, saturating at `cap` so a huge count is reported without being built.
// local
func xalT9cProdCount(lists []any, acc int64, cap_2 int64) int64 {
	if (lists == nil) {
		return acc
	} else if (acc > cap_2) {
		return acc
	} else {
		return xalT9cProdCount(alTail(lists), alWrap((acc * xalProperListLen(alHead(lists)))), cap_2)
	}
}

// Membership check for a trait name inside one type variable's list of required trait bounds.
// local
func xalT9cStrMemP(s string, xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alEqual(s, alHead(xs)) {
		return true
	} else {
		return xalT9cStrMemP(s, alTail(xs))
	}
}

// True when every trait in `req` appears in `have`.
// local
func xalT9cBoundsSubsetP(req []string, have any) bool {
	if (req == nil) {
		return true
	} else if (!(alTruthy(xalT9cStrMemP(alHead(req), have)))) {
		return nil
	} else {
		return xalT9cBoundsSubsetP(alTail(req), have)
	}
}

// The scalars this extractor models exactly, the base case of every modelled type.
// local
func xalT9cScalarTyP(s any) bool {
	return (stringp(s) &&
		(alEqual(s, "i64") || alEqual(s, "int") || alEqual(s, "bool") || alEqual(s, "str")))
}

// Canonical name of a declared type, type variable or scalar, or nil when the extractor does not model it.
// local
func xalT9cNamedTy(ty any, tvmap map[string]any, mts map[string]bool) *string {
	if (!(symbolp(ty) && (!(ty == nil)) && (!(alEq(ty, true))))) {
		return nil
	} else {
		s := stringDowncase(alStr(ty))
		if alTruthy(xalT9cScalarTyP(s)) {
			return s
		} else if alHas(tvmap, s) {
			return s
		} else if alHas(mts, s) {
			return s
		} else {
			return nil
		}
	}
}

// Static type of a declared annotation for T9C dispatch: a scalar, a declared pure struct or data type, a
// header type variable while checking a generic pre-substitution, one of the container shapes an element is
// read back out of (`("list" T)`, `("vec" T)`, `("pair" A B)`), an optional `("?" T)` or map `("map" K V)` that
// constrained-generic solving matches structurally, or nil (unknown), which fails closed.
// local
func xalT9cTyOf(ty any, tvmap map[string]any, mts map[string]bool) any {
	if symbolp(ty) {
		return xalT9cNamedTy(ty, tvmap, mts)
	} else if (!(pairp(ty) && alTruthy(xalProperListP(ty)) && symbolp(alHead(ty)) && (!(alHead(ty) == nil)))) {
		return nil
	} else {
		h := stringDowncase(alStr(alHead(ty)))
		n := xalProperListLen(ty)
		if ((n == 2) && alEqual(h, "list")) {
			e := xalT9cTyOf(nth(1, ty), tvmap, mts)
			if (e == nil) {
				return nil
			} else {
				return []any{"list", e}
			}
		} else if ((n == 2) && alEqual(h, "pvec")) {
			e := xalT9cTyOf(nth(1, ty), tvmap, mts)
			if (e == nil) {
				return nil
			} else {
				return []any{"pvec", e}
			}
		} else if ((n == 2) && alEqual(h, "vec")) {
			e := xalT9cTyOf(nth(1, ty), tvmap, mts)
			if (e == nil) {
				return nil
			} else {
				return []any{"vec", e}
			}
		} else if ((n == 3) && alEqual(h, "vec") && numberp(nth(2, ty))) {
			e := xalT9cTyOf(nth(1, ty), tvmap, mts)
			if (e == nil) {
				return nil
			} else {
				return []any{"vec", e}
			}
		} else if ((n == 3) && alEqual(h, "pair")) {
			a := xalT9cTyOf(nth(1, ty), tvmap, mts)
			b := xalT9cTyOf(nth(2, ty), tvmap, mts)
			if ((a == nil) || (b == nil)) {
				return nil
			} else {
				return []any{"pair", a, b}
			}
		} else if ((n == 2) && alEqual(h, "?")) {
			e := xalT9cTyOf(nth(1, ty), tvmap, mts)
			if (e == nil) {
				return nil
			} else {
				return []any{"?", e}
			}
		} else if ((n == 3) && alEqual(h, "map")) {
			k := xalT9cTyOf(nth(1, ty), tvmap, mts)
			v := xalT9cTyOf(nth(2, ty), tvmap, mts)
			if ((k == nil) || (v == nil)) {
				return nil
			} else {
				return []any{"map", k, v}
			}
		} else if ((n == 2) && pairp(alHead(alTail(ty)))) {
			return xalT9cNamedTy(alHead(ty), tvmap, mts)
		} else {
			return nil
		}
	}
}

// Head of a container type value produced by `xal-t9c-ty-of`, or the empty string for a named type.
// local
func xalT9cCtyHead(ty any) string {
	if (pairp(ty) && alTruthy(xalProperListP(ty)) && stringp(alHead(ty))) {
		return alHead(ty)
	} else {
		return ""
	}
}

// Type `car` reads: the element of a list, or the left component of a pair.
// local
func xalT9cCarTy(ty any) any {
	h := xalT9cCtyHead(ty)
	if (alEqual(h, "list") || alEqual(h, "pvec")) {
		return nth(1, ty)
	} else if alEqual(h, "pair") {
		return nth(1, ty)
	} else {
		return nil
	}
}

// Type `cdr` returns: a list spine keeps its own type, a pair yields its right component.
// local
func xalT9cCdrTy(ty any) any {
	h := xalT9cCtyHead(ty)
	if alEqual(h, "list") {
		return ty
	} else if alEqual(h, "pair") {
		return nth(2, ty)
	} else {
		return nil
	}
}

// Element type `at` and `vec-ref` read out of a vector.
// local
func xalT9cVecElemTy(ty any) any {
	h := xalT9cCtyHead(ty)
	if (alEqual(h, "vec") || alEqual(h, "pvec")) {
		return nth(1, ty)
	} else {
		return nil
	}
}

// True for a concrete type a trait may be implemented at: a modelled scalar or a declared pure struct or
// data type, never a container and never a type variable.
// local
func xalT9cConcreteTyP(s any, mts map[string]bool) bool {
	return (stringp(s) && (alTruthy(xalT9cScalarTyP(s)) || alHas(mts, s)))
}

// Field types one struct declaration declares, with a readability flag: an unreadable field spec leaves the
// whole declaration unmodelled rather than modelled with a guessed field.
// local
func xalT9cMtsSfields(fs any, acc []any) struct{ Head bool; Tail any } {
	if (fs == nil) {
		return struct{ Head bool; Tail any }{Head: true, Tail: reverse(acc)}
	} else if (pairp(fs) && pairp(alHead(fs)) && pairp(alHead(alHead(fs)))) {
		inner := xalT9cMtsSfields(alHead(fs), nil)
		if (alHead(inner) == nil) {
			return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
		} else {
			rest := xalT9cMtsSfields(alTail(fs), nil)
			if (alHead(rest) == nil) {
				return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
			} else {
				return struct{ Head bool; Tail any }{Head: true, Tail: xalAppendFast(reverse(acc), xalAppendFast(alTail(inner), alTail(rest)))}
			}
		}
	} else if (!(pairp(fs) &&
		pairp(alHead(fs)) &&
		alTruthy(xalProperListP(alHead(fs))) &&
		(xalProperListLen(alHead(fs)) >= 2) &&
		symbolp(alHead(alHead(fs))) &&
		(!(alHead(alHead(fs)) == nil)))) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
	} else {
		return xalT9cMtsSfields(alTail(fs), alCons(xalT21aStripNtbase(nth(1, alHead(fs))), acc))
	}
}

// Flattens a grouped field list into the flat `(name type ...)` specs the operation tables index.
// local
func xalT9cFlatFields(fs any, acc []any) []any {
	if (!pairp(fs)) {
		return reverse(acc)
	} else if (pairp(alHead(fs)) && pairp(alHead(alHead(fs)))) {
		return xalT9cFlatFields(alTail(fs), xalRevAppend(xalT9cFlatFields(alHead(fs), nil), acc))
	} else {
		return xalT9cFlatFields(alTail(fs), alCons(xalT21aFlatField(alHead(fs)), acc))
	}
}

// Field types of every variant of one data declaration, with the same readability flag.
// local
func xalT9cMtsDfields(vars any, acc []any) struct{ Head bool; Tail any } {
	if (vars == nil) {
		return struct{ Head bool; Tail any }{Head: true, Tail: acc}
	} else if (symbolp(alHead(vars)) && (!(alHead(vars) == nil)) && (!(alEq(alHead(vars), true)))) {
		return xalT9cMtsDfields(alTail(vars), acc)
	} else if (pairp(alHead(vars)) &&
		alTruthy(xalProperListP(alHead(vars))) &&
		symbolp(alHead(alHead(vars))) &&
		(!(alHead(alHead(vars)) == nil))) {
		r := xalT9cMtsSfields(alTail(alHead(vars)), nil)
		if (alHead(r) == nil) {
			return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
		} else {
			return xalT9cMtsDfields(alTail(vars), xalAppendFast(acc, alTail(r)))
		}
	} else {
		return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
	}
}

// Candidate declared types with their field types, in declaration order. A parameterized header or an
// unreadable field shape is left out, so such a type is never modelled and every impl on it fails closed.
// local
func xalT9cMtsCands(forms any, acc map[string]any, order []string) struct{ Head any; Tail any } {
	if (!pairp(forms)) {
		return struct{ Head any; Tail any }{Head: acc, Tail: reverse(order)}
	} else {
		f := alHead(forms)
		hn := xalT9cHead(f)
		nm := func() any {
			if (pairp(f) &&
				pairp(alTail(f)) &&
				symbolp(alHead(alTail(f))) &&
				(!(alHead(alTail(f)) == nil)) &&
				(!(alEq(alHead(alTail(f)), true)))) {
				return alHead(alTail(f))
			} else {
				return nil
			}
		}()
		r := func() any {
			if (nm == nil) {
				return alCons(nil, nil)
			} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
				return xalT9cMtsSfields(alTail(alTail(f)), nil)
			} else if alEqual(hn, "data") {
				return xalT9cMtsDfields(alTail(alTail(f)), nil)
			} else {
				return alCons(nil, nil)
			}
		}()
		if (alHead(r) == nil) {
			return xalT9cMtsCands(alTail(forms), acc, order)
		} else {
			return xalT9cMtsCands(
				alTail(forms),
				alPut(acc, stringDowncase(alStr(nm)), alTail(r)),
				alCons(stringDowncase(alStr(nm)), order),
			)
		}
	}
}

// True when every field type of one candidate is a modelled scalar or a type still in the candidate set.
// local
func xalT9cMtsFieldsOkP(tys any, cur map[string]bool) bool {
	if (tys == nil) {
		return true
	} else if (!(symbolp(alHead(tys)) &&
		(!(alHead(tys) == nil)) &&
		(!(alEq(alHead(tys), true))) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(alHead(tys)))
			return alOr(xalT9cScalarTyP(s), func() any { return alHas(cur, s) })
		}()))) {
		return nil
	} else {
		return xalT9cMtsFieldsOkP(alTail(tys), cur)
	}
}

// One removal round over the surviving set, dropping every type that declares an unmodelled field type.
// local
func xalT9cMtsRound(keys []string, cands map[string]any, cur map[string]bool, acc map[string]bool) map[string]bool {
	if (keys == nil) {
		return acc
	} else {
		return xalT9cMtsRound(
			alTail(keys),
			cands,
			cur,
			func() any { if alTruthy(xalT9cMtsFieldsOkP(alMapGetOr(cands, alHead(keys), nil), cur)) { return alPut(acc, alHead(keys), true) }; return acc }(),
		)
	}
}

// Greatest fixpoint of the removal round: one unmodelled field (a float, a container, an unknown name)
// removes its owner and every type that reaches it, while recursive declarations of modelled fields survive.
// local
func xalT9cMtsFix(cands map[string]any, cur map[string]bool, fuel int64) map[string]bool {
	nxt := xalT9cMtsRound(mapKeys(cur), cands, cur, map[any]any{})
	if ((alLen(nxt) == alLen(cur)) || (fuel <= 0)) {
		return nxt
	} else {
		return xalT9cMtsFix(cands, nxt, alWrap((fuel - 1)))
	}
}

// Seeds the fixpoint with every candidate name.
// local
func xalT9cMtsSeed(keys []string, acc map[string]bool) map[string]bool {
	if (keys == nil) {
		return acc
	} else {
		return xalT9cMtsSeed(alTail(keys), alPut(acc, alHead(keys), true))
	}
}

// Keeps the declaration order of the modelled types, so monomorphization order stays deterministic.
// local
func xalT9cMtsKeep(order []string, mts map[string]bool, acc []string) []string {
	if (order == nil) {
		return reverse(acc)
	} else if alHas(mts, alHead(order)) {
		return xalT9cMtsKeep(alTail(order), mts, alCons(alHead(order), acc))
	} else {
		return xalT9cMtsKeep(alTail(order), mts, acc)
	}
}

// Declared struct and data types this extractor models exactly, as a set and in declaration order.
// local
func xalT9cMts(forms any) struct{ Head any; Tail any } {
	cr := xalT9cMtsCands(forms, map[any]any{}, nil)
	mts := xalT9cMtsFix(alHead(cr), xalT9cMtsSeed(alTail(cr), map[any]any{}), xalProperListLen(alTail(cr)))
	return struct{ Head any; Tail any }{Head: mts, Tail: xalT9cMtsKeep(alTail(cr), mts, nil)}
}

// Result types of the accessors and functional updaters one struct declaration generates.
// local
func xalT9cSopFields(nstr string, nm any, fs any, tvmap map[string]any, mts map[string]bool, acc map[string]any) map[string]any {
	if (fs == nil) {
		return acc
	} else {
		fnm := stringDowncase(alStr(alHead(alHead(fs))))
		fty := xalT9cTyOf(nth(1, alHead(fs)), tvmap, mts)
		return xalT9cSopFields(
			nstr,
			nm,
			alTail(fs),
			tvmap,
			mts,
			alPut(func() any { if (fty == nil) { return acc }; return alPut(acc, alCat(nstr, "-", fnm), fty) }(), alCat(nstr, "-with-", fnm), nstr),
		)
	}
}

// Result types of the operations one data variant generates: its constructor, predicate and accessors.
// local
func xalT9cSopVar(nstr string, v any, tvmap map[string]any, mts map[string]bool, acc map[string]any) map[string]any {
	if (symbolp(v) && (!(v == nil)) && (!(alEq(v, true)))) {
		return alNarrow[map[string]any](alPut(alPut(acc, stringDowncase(alStr(v)), nstr), alCat(stringDowncase(alStr(v)), "-p"), "bool"))
	} else {
		vstr := stringDowncase(alStr(alHead(v)))
		return xalT9cSopVfields(
			vstr,
			xalT9cFlatFields(alTail(v), nil),
			tvmap,
			mts,
			alPut(alPut(acc, vstr, nstr), alCat(vstr, "-p"), "bool"),
		)
	}
}

// Accessor result types of one data variant's fields.
// local
func xalT9cSopVfields(vstr string, fs any, tvmap map[string]any, mts map[string]bool, acc map[string]any) map[string]any {
	if (fs == nil) {
		return acc
	} else {
		fnm := stringDowncase(alStr(alHead(alHead(fs))))
		fty := xalT9cTyOf(nth(1, alHead(fs)), tvmap, mts)
		return xalT9cSopVfields(
			vstr,
			alTail(fs),
			tvmap,
			mts,
			func() any { if (fty == nil) { return acc }; return alPut(acc, alCat(vstr, "-", fnm), fty) }(),
		)
	}
}

// Result types of every operation the readable struct and data declarations generate, so a trait call on a
// field read or on a freshly constructed record resolves at the type the compiler gives it.
// local
func xalT9cSops(forms any, mts map[string]bool, acc map[string]any) map[string]any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		hn := xalT9cHead(f)
		nm := func() any {
			if (pairp(f) &&
				pairp(alTail(f)) &&
				symbolp(alHead(alTail(f))) &&
				(!(alHead(alTail(f)) == nil)) &&
				(!(alEq(alHead(alTail(f)), true)))) {
				return alHead(alTail(f))
			} else {
				return nil
			}
		}()
		nstr := func() any { if (nm == nil) { return "" }; return stringDowncase(alStr(nm)) }()
		if (nm == nil) {
			return xalT9cSops(alTail(forms), mts, acc)
		} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
			r := xalT9cMtsSfields(alTail(alTail(f)), nil)
			if (alHead(r) == nil) {
				return xalT9cSops(alTail(forms), mts, acc)
			} else {
				return xalT9cSops(
					alTail(forms),
					mts,
					xalT9cSopFields(
						nstr,
						nm,
						xalT9cFlatFields(alTail(alTail(f)), nil),
						map[any]any{},
						mts,
						alPut(alPut(acc, stringDowncase(alStr(xalStructOpSymMake(nm))), nstr), alCat(nstr, "-p"), "bool"),
					),
				)
			}
		} else if alEqual(hn, "data") {
			r := xalT9cMtsDfields(alTail(alTail(f)), nil)
			if (alHead(r) == nil) {
				return xalT9cSops(alTail(forms), mts, acc)
			} else {
				return xalT9cSops(
					alTail(forms),
					mts,
					xalT9cSopVars(nstr, alTail(alTail(f)), mts, alPut(acc, alCat(nstr, "-p"), "bool")),
				)
			}
		} else {
			return xalT9cSops(alTail(forms), mts, acc)
		}
	}
}

// Walks every variant of one data declaration.
// local
func xalT9cSopVars(nstr string, vars any, mts map[string]bool, acc map[string]any) map[string]any {
	if (vars == nil) {
		return acc
	} else {
		return xalT9cSopVars(
			nstr,
			alTail(vars),
			mts,
			xalT9cSopVar(nstr, alHead(vars), map[any]any{}, mts, acc),
		)
	}
}

// Declared parameters of every plain (non-parameterized) def and of the constructors, accessors and updaters the
// readable struct and data declarations generate, one `(type . annotation)` pair per parameter (an untyped one is
// `(nil . nil)`), so a generic body cannot pass a value of a caller type variable where one declares a concrete type.
// local
func xalT9cPsigs(forms any, mts map[string]bool, acc map[string]any) map[string]any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		hn := xalT9cHead(f)
		nm := func() any {
			if (pairp(f) &&
				pairp(alTail(f)) &&
				symbolp(alHead(alTail(f))) &&
				(!(alHead(alTail(f)) == nil)) &&
				(!(alEq(alHead(alTail(f)), true)))) {
				return alHead(alTail(f))
			} else {
				return nil
			}
		}()
		nstr := func() any { if (nm == nil) { return "" }; return stringDowncase(alStr(nm)) }()
		if (nm == nil) {
			return xalT9cPsigs(alTail(forms), mts, acc)
		} else if ((alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "defun-local")) &&
			pairp(alTail(alTail(f)))) {
			return xalT9cPsigs(alTail(forms), mts, alPut(acc, nstr, xalT9cPsigParams(nth(2, f), mts, nil)))
		} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
			fs := xalT9cFlatFields(alTail(alTail(f)), nil)
			self := alCons(nstr, nm)
			return xalT9cPsigs(
				alTail(forms),
				mts,
				xalT9cPsigSfields(
					nstr,
					self,
					fs,
					mts,
					alPut(alPut(acc, alCat("make-", nstr), xalT9cPsigParams(fs, mts, nil)), stringDowncase(alStr(xalStructOpSymMake(nm))), xalT9cPsigParams(fs, mts, nil)),
				),
			)
		} else if alEqual(hn, "data") {
			return xalT9cPsigs(alTail(forms), mts, xalT9cPsigVars(alCons(nstr, nm), alTail(alTail(f)), mts, acc))
		} else {
			return xalT9cPsigs(alTail(forms), mts, acc)
		}
	}
}

// `(type . annotation)` pairs of one parameter or field list, in order.
// local
func xalT9cPsigParams(ps any, mts map[string]bool, acc []any) []any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xalT9cPsigParams(
			alTail(ps),
			mts,
			alCons(func() any { if (pairp(p) && pairp(alTail(p)) && symbolp(alHead(p))) { return alCons(xalT9cTyOf(nth(1, p), map[any]any{}, mts), nth(1, p)) }; return alCons(nil, nil) }(), acc),
		)
	}
}

// Accessor and updater parameters of one struct's fields: `<s>-<f>` takes the struct, `<s>-with-<f>` the struct and
// the field's type.
// local
func xalT9cPsigSfields(nstr string, self any, fs any, mts map[string]bool, acc map[string]any) map[string]any {
	if (!pairp(fs)) {
		return acc
	} else {
		fd := alHead(fs)
		ok := (pairp(fd) && pairp(alTail(fd)) && symbolp(alHead(fd)) && (!(alHead(fd) == nil)))
		fnm := func() any { if alTruthy(ok) { return stringDowncase(alStr(alHead(fd))) }; return "" }()
		return xalT9cPsigSfields(
			nstr,
			self,
			alTail(fs),
			mts,
			func() any { if (!alTruthy(ok)) { return acc }; return alPut(alPut(acc, alCat(nstr, "-", fnm), []any{self}), alCat(nstr, "-with-", fnm), []any{self, alCons(xalT9cTyOf(nth(1, fd), map[any]any{}, mts), nth(1, fd))}) }(),
		)
	}
}

// Constructor and accessor parameters of every variant of one data declaration: a variant constructor takes its
// fields and a field accessor `<v>-<f>` the data type.
// local
func xalT9cPsigVars(self any, vars any, mts map[string]bool, acc map[string]any) map[string]any {
	if (!pairp(vars)) {
		return acc
	} else {
		v := alHead(vars)
		return xalT9cPsigVars(
			self,
			alTail(vars),
			mts,
			func() any {
				if (pairp(v) && symbolp(alHead(v)) && (!(alHead(v) == nil))) {
					vstr := stringDowncase(alStr(alHead(v)))
					fs := xalT9cFlatFields(alTail(v), nil)
					return xalT9cPsigVfields(vstr, self, fs, alPut(acc, vstr, xalT9cPsigParams(fs, mts, nil)))
				} else {
					return acc
				}
			}(),
		)
	}
}

// Field accessor parameters `<v>-<f>` of one data variant.
// local
func xalT9cPsigVfields(vstr string, self any, fs any, acc map[string]any) map[string]any {
	if (!pairp(fs)) {
		return acc
	} else {
		return xalT9cPsigVfields(
			vstr,
			self,
			alTail(fs),
			func() any { if (pairp(alHead(fs)) && symbolp(alHead(alHead(fs))) && (!(alHead(alHead(fs)) == nil))) { return alPut(acc, alCat(vstr, "-", stringDowncase(alStr(alHead(alHead(fs))))), []any{self}) }; return acc }(),
		)
	}
}

// Carries the declaration-generated operation types into the return-type table, never over a type a
// definition of the same name already supplied.
// local
func xalT9cDefretSops(keys []string, sops map[string]any, acc map[string]any) map[string]any {
	if (keys == nil) {
		return acc
	} else {
		return xalT9cDefretSops(
			alTail(keys),
			sops,
			func() any { if (alMapGetOr(acc, alHead(keys), nil) == nil) { return alPut(acc, alHead(keys), sops[alHead(keys)]) }; return acc }(),
		)
	}
}

// Collects all binder names from a parameter or `bind` list so shadowing checks can reject colliding locals.
// local
func xalT9cBinderNames(ps any, acc []any) []any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xalT9cBinderNames(
			alTail(ps),
			func() any {
				if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
					return alCons(alHead(p), acc)
				} else if (symbolp(p) && (!(p == nil))) {
					return alCons(p, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Collects every symbol in a pattern tree so `match` arms cannot shadow trait methods or constrained generics.
// local
func xalT9cPatNames(stk []any, acc []any) []any {
	if (stk == nil) {
		return acc
	} else if (symbolp(alHead(stk)) && (!(alHead(stk) == nil))) {
		return xalT9cPatNames(alTail(stk), alCons(alHead(stk), acc))
	} else if pairp(alHead(stk)) {
		return xalT9cPatNames(alCons(caar(stk), alCons(cdar(stk), alTail(stk))), acc)
	} else {
		return xalT9cPatNames(alTail(stk), acc)
	}
}

// Refuses any local binder that shadows a trait method or constrained generic name, preventing silent mis-dispatch
// into an impl when runtime calls would resolve to the local binding instead.
// local
func xalT9cCheckShadow(names []any, ctx []any) XalRespair {
	if (names == nil) {
		return alCons(true, true)
	} else {
		nm := alHead(names)
		if (!(symbolp(nm) && (!(nm == nil)))) {
			return xalT9cCheckShadow(alTail(names), ctx)
		} else {
			low := stringDowncase(alStr(nm))
			if alHas(alAt(ctx, 0), low) {
				return alCons(nil, alCat("Trait error: binder ", low, " may not shadow trait method ", low))
			} else if alHas(alAt(ctx, 3), low) {
				return alCons(nil, alCat("Trait error: binder ", low, " may not shadow constrained generic ", low))
			} else {
				return xalT9cCheckShadow(alTail(names), ctx)
			}
		}
	}
}

// Clears every symbol a pattern or binder list can bind: this pass types only a def's own parameters and
// `let` binders, so a shadowed name must lose its declared type rather than keep a stale one.
// local
func xalT9cClearPat(stk []any, env map[string]any) map[string]any {
	if (stk == nil) {
		return env
	} else if (symbolp(alHead(stk)) && (!(alHead(stk) == nil))) {
		return xalT9cClearPat(alTail(stk), alPut(env, stringDowncase(alStr(alHead(stk))), nil))
	} else if pairp(alHead(stk)) {
		return xalT9cClearPat(alCons(caar(stk), alCons(cdar(stk), alTail(stk))), env)
	} else {
		return xalT9cClearPat(alTail(stk), env)
	}
}

// Seeds a def body's static type environment from its typed or refined parameters; untyped ones stay unknown.
// local
func xalT9cParamEnv(ps any, tvmap map[string]any, mts map[string]bool, env map[string]any) map[string]any {
	if (!pairp(ps)) {
		return env
	} else {
		p := alHead(ps)
		if (pairp(p) &&
			alTruthy(xalProperListP(p)) &&
			alTruthy(func() any {
				n := xalProperListLen(p)
				return ((n == 2) || (n == 3))
			}()) &&
			symbolp(alHead(p)) &&
			(!(alHead(p) == nil))) {
			return xalT9cParamEnv(
				alTail(ps),
				tvmap,
				mts,
				alPut(env, stringDowncase(alStr(alHead(p))), xalT9cTyOf(nth(1, p), tvmap, mts)),
			)
		} else if (symbolp(p) && (!(p == nil))) {
			return xalT9cParamEnv(alTail(ps), tvmap, mts, alPut(env, stringDowncase(alStr(p)), nil))
		} else {
			return xalT9cParamEnv(alTail(ps), tvmap, mts, env)
		}
	}
}

// Rewrites a call's arguments, returning the rewritten list together with their inferred static types.
// local
func xalT9cRwArgs(xs any, env map[string]any, ctx []any, aacc []any, tacc []any) XalRespair {
	if (!pairp(xs)) {
		return alCons(true, []any{reverse(aacc), reverse(tacc)})
	} else {
		return xalLetOk(
			(r(xalT9cRw(alHead(xs), env, ctx)))(),
			xalT9cRwArgs(alTail(xs), env, ctx, alCons(alAt(r, 0), aacc), alCons(alAt(r, 1), tacc)),
		)
	}
}

// Rewrites every expression of a form list under one environment, preserving order and any dotted tail.
// local
func xalT9cRwList(xs any, env map[string]any, ctx []any, acc []any) XalRespair {
	if (xs == nil) {
		return alCons(true, reverse(acc))
	} else if (!pairp(xs)) {
		return alCons(true, xalRevAppend(acc, xs))
	} else {
		return xalLetOk(
			(r(xalT9cRw(alHead(xs), env, ctx)))(),
			xalT9cRwList(alTail(xs), env, ctx, alCons(alAt(r, 0), acc)),
		)
	}
}

// True when every inferred argument type in `tys` is `"i64"`.
// local
func xalT9cAllI64TysP(tys []any) bool {
	if (tys == nil) {
		return true
	} else if (!(alEqual(alHead(tys), "i64"))) {
		return nil
	} else {
		return xalT9cAllI64TysP(alTail(tys))
	}
}

// Infers the static result type of a plain call to a total builtin or declared def, returning nil when unknown.
// `string-length` and `char-code` stay unknown: the compiler's resolver does not type them as receivers either. Inside
// a generic body (`'check` mode), operand-typed builtins (`fx*`, `<`/`>`/`<=`/`>=`, `cat`/`string-append`) and plain
// defs or struct/data ops with non-`any` parameters stay unknown if any required operand has unknown type, since that
// operand may hide a caller type variable (for example `(car (list x))`) that the compiler rejects there.
// local
func xalT9cPlainRetTy(hn string, atys []any, ctx []any) any {
	dr := alMapGetOr(alAt(ctx, 4), hn, nil)
	chk := alEq(alAt(ctx, 6), alSym("check"))
	if (!(dr == nil)) {
		if (alTruthy(chk) &&
			alHas(alAt(ctx, 8), hn) &&
			(!(alTruthy(xalT9cPsigAllKnownP(alGet(alAt(ctx, 8), hn), atys))))) {
			return nil
		} else {
			return dr
		}
	} else if (alEqual(hn, "car") && (xalProperListLen(atys) == 1)) {
		return xalT9cCarTy(alHead(atys))
	} else if (alEqual(hn, "cdr") && (xalProperListLen(atys) == 1)) {
		return xalT9cCdrTy(alHead(atys))
	} else if ((alEqual(hn, "at") || alEqual(hn, "vec-ref")) && (xalProperListLen(atys) == 2)) {
		return xalT9cVecElemTy(alHead(atys))
	} else if (alEqual(hn, "fx+") ||
		alEqual(hn, "fx-") ||
		alEqual(hn, "fx*") ||
		alEqual(hn, "fxand") ||
		alEqual(hn, "fxor") ||
		alEqual(hn, "fxxor") ||
		alEqual(hn, "fxshl") ||
		alEqual(hn, "fxshr") ||
		alEqual(hn, "fxmulhi")) {
		if (alTruthy(chk) && (!alTruthy(xalT9cAllKnownP(atys)))) {
			return nil
		} else {
			return "i64"
		}
	} else if alEqual(hn, "len") {
		return "i64"
	} else if ((alEqual(hn, "+") || alEqual(hn, "-") || alEqual(hn, "*")) &&
		pairp(atys) &&
		alTruthy(xalT9cAllI64TysP(atys))) {
		return "i64"
	} else if (alEqual(hn, "not") ||
		alEqual(hn, "null") ||
		alEqual(hn, "=") ||
		alEqual(hn, "equal") ||
		alEqual(hn, "eq")) {
		return "bool"
	} else if (alEqual(hn, "<") ||
		alEqual(hn, ">") ||
		alEqual(hn, "<=") ||
		alEqual(hn, ">=") ||
		alEqual(hn, "fx=") ||
		alEqual(hn, "fx<") ||
		alEqual(hn, "fx>") ||
		alEqual(hn, "fx<=") ||
		alEqual(hn, "fx>=")) {
		if (alTruthy(chk) && (!alTruthy(xalT9cAllKnownP(atys)))) {
			return nil
		} else {
			return "bool"
		}
	} else if alEqual(hn, "str") {
		return "str"
	} else if (alEqual(hn, "cat") || alEqual(hn, "string-append")) {
		if (alTruthy(chk) && (!alTruthy(xalT9cAllKnownP(atys)))) {
			return nil
		} else {
			return "str"
		}
	} else if (alEqual(hn, "if") && (xalProperListLen(atys) == 3)) {
		return xalT9cJoinTy(nth(1, atys), nth(2, atys))
	} else if (alEqual(hn, "progn") && pairp(atys)) {
		return nth(alWrap((xalProperListLen(atys) - 1)), atys)
	} else if alEqual(hn, "list") {
		return xalT9cLitTy("list-lit", atys)
	} else if alEqual(hn, "vec") {
		return xalT9cLitTy("vec-lit", atys)
	} else if (alEqual(hn, "cons") && (xalProperListLen(atys) == 2)) {
		return xalT9cConsLitTy(alHead(atys), nth(1, atys))
	} else if (alEqual(hn, "reverse") && (xalProperListLen(atys) == 1)) {
		return xalT9cAsLitTy("list", alHead(atys))
	} else if (alEqual(hn, "append") && pairp(atys)) {
		return xalT9cAppendLitTy(atys, []any{"list-lit"})
	} else {
		return nil
	}
}

// True when no inferred type in `tys` is unknown.
// local
func xalT9cAllKnownP(tys []any) bool {
	if (tys == nil) {
		return true
	} else if (alHead(tys) == nil) {
		return nil
	} else {
		return xalT9cAllKnownP(alTail(tys))
	}
}

// Type of an `if` whose branches have types `t1` and `t2`: their common type, or the literal form of a list or
// vector both branches are (a declared `(list T)` joins a `(list ...)` literal of T, or nil, as `("list-lit" T)`).
// local
func xalT9cJoinTy(t1 any, t2 any) any {
	if ((!(t1 == nil)) && alEqual(t1, t2)) {
		return t1
	} else if ((t1 == nil) || (t2 == nil)) {
		return nil
	} else {
		l1 := xalT9cAsLitTy("list", t1)
		l2 := xalT9cAsLitTy("list", t2)
		v1 := xalT9cAsLitTy("vec", t1)
		v2 := xalT9cAsLitTy("vec", t2)
		if ((!(l1 == nil)) && (!(l2 == nil))) {
			return xalT9cMeetLitTy(l1, l2)
		} else if ((!(v1 == nil)) && (!(v2 == nil))) {
			return xalT9cMeetLitTy(v1, v2)
		} else {
			return nil
		}
	}
}

// Literal form `("list-lit" ...)` (or `("vec-lit" ...)` for `kind` "vec") of a declared or literal container type of
// that kind, else nil.
// local
func xalT9cAsLitTy(kind string, ty any) any {
	h := xalT9cCtyHead(ty)
	lit := alCat(kind, "-lit")
	if alEqual(h, lit) {
		return ty
	} else if (alEqual(h, kind) && (xalProperListLen(ty) == 2)) {
		return []any{lit, nth(1, ty)}
	} else {
		return nil
	}
}

// Common literal type of two literal container types of one kind: an empty literal takes the other's element type,
// equal element types are kept, and different ones are unknown.
// local
func xalT9cMeetLitTy(a any, b any) any {
	if (alTail(a) == nil) {
		return b
	} else if (alTail(b) == nil) {
		return a
	} else if alEqual(nth(1, a), nth(1, b)) {
		return a
	} else {
		return nil
	}
}

// Type of `(append l ...)`: the literal list type every argument shares, or nil when one is not a list of the
// common element type.
// local
func xalT9cAppendLitTy(tys []any, acc any) any {
	if (tys == nil) {
		return acc
	} else {
		l := xalT9cAsLitTy("list", alHead(tys))
		if (l == nil) {
			return nil
		} else {
			m := xalT9cMeetLitTy(acc, l)
			if (m == nil) {
				return nil
			} else {
				return xalT9cAppendLitTy(alTail(tys), m)
			}
		}
	}
}

// Literal container type `(head T)` when every element type is the one named type T, `(head)` when there are no
// elements, else nil (unknown).
// local
func xalT9cLitTy(head string, atys []any) any {
	if (atys == nil) {
		return []any{head}
	} else if (stringp(alHead(atys)) && alTruthy(xalT9cAllTyP(alTail(atys), alHead(atys)))) {
		return []any{head, alHead(atys)}
	} else {
		return nil
	}
}

// True when every type in `tys` is the named type `ty`.
// local
func xalT9cAllTyP(tys []any, ty string) bool {
	if (tys == nil) {
		return true
	} else if (!(alEqual(alHead(tys), ty))) {
		return nil
	} else {
		return xalT9cAllTyP(alTail(tys), ty)
	}
}

// Type of `(cons e l)`: a literal list of e's named type when l is a list (literal or declared) of that type or the
// empty literal, a literal pair `("pair-lit" E L)` when l has a known non-list type, else nil (unknown).
// local
func xalT9cConsLitTy(ety any, lty any) any {
	h := xalT9cCtyHead(lty)
	if ((ety == nil) || (lty == nil)) {
		return nil
	} else if (alEqual(h, "list") || alEqual(h, "list-lit")) {
		if (!stringp(ety)) {
			return nil
		} else if (alEqual(h, "list-lit") && (alTail(lty) == nil)) {
			return []any{"list-lit", ety}
		} else if alEqual(nth(1, lty), ety) {
			return []any{"list-lit", ety}
		} else {
			return nil
		}
	} else {
		return []any{"pair-lit", ety, lty}
	}
}

// Collects def parameters whose static type is a runtime-guarded non-callable scalar (`i64` or `str`; never `bool`,
// container elements, or local bindings), used solely to restrict `xal-t9c-fold-functionp-p` to sound cases.
// local
func xalT9cGuardedParams(ps any, tvmap map[string]any, mts map[string]bool, acc map[string]bool) map[string]bool {
	if (!pairp(ps)) {
		return acc
	} else {
		p := alHead(ps)
		if (pairp(p) &&
			alTruthy(xalProperListP(p)) &&
			alTruthy(func() any {
				n := xalProperListLen(p)
				return ((n == 2) || (n == 3))
			}()) &&
			symbolp(alHead(p)) &&
			(!(alHead(p) == nil))) {
			ty := xalT9cTyOf(nth(1, p), tvmap, mts)
			return xalT9cGuardedParams(
				alTail(ps),
				tvmap,
				mts,
				func() any { if (alEqual(ty, "i64") || alEqual(ty, "str")) { return alPut(acc, stringDowncase(alStr(alHead(p))), true) }; return acc }(),
			)
		} else {
			return xalT9cGuardedParams(alTail(ps), tvmap, mts, acc)
		}
	}
}

// True when any top-level, module, or progn declaration introduces a macro or name matching `target`.
// local
func xalT9cMacroOrPrognDefinesP(forms any, target string) bool {
	if (!pairp(forms)) {
		return nil
	} else {
		f := alHead(forms)
		hn := xalT9cHead(f)
		hdr := func() any { if (pairp(f) && pairp(alTail(f))) { return alHead(alTail(f)) }; return nil }()
		nm := func() any {
			if (symbolp(hdr) && (!(hdr == nil)) && (!(alEq(hdr, true)))) {
				return hdr
			} else if (pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) {
				return alHead(hdr)
			} else {
				return nil
			}
		}()
		if (alEqual(hn, "defmacro") && (!(nm == nil)) && alEqual(stringDowncase(alStr(nm)), target)) {
			return true
		} else if alEqual(hn, "module") {
			return (alTruthy(xalT9cMacroOrPrognDefinesP(alTail(alTail(f)), target)) ||
				alTruthy(xalT9cMacroOrPrognDefinesP(alTail(forms), target)))
		} else if alEqual(hn, "progn") {
			pr := xalT9cDeclNames(alTail(f), map[any]any{})
			return ((alHead(pr) == nil) ||
				alHas(alTail(pr), target) ||
				alTruthy(xalT9cMacroOrPrognDefinesP(alTail(f), target)) ||
				alTruthy(xalT9cMacroOrPrognDefinesP(alTail(forms), target)))
		} else {
			return xalT9cMacroOrPrognDefinesP(alTail(forms), target)
		}
	}
}

// Replaces slot 10 (the runtime-guarded scalar parameter set) in T9C rewrite context `ctx`.
// local
func xalT9cWithGuarded(ctx []any, gp map[string]bool) []any {
	return []any{
		alAt(ctx, 0),
		alAt(ctx, 1),
		alAt(ctx, 2),
		alAt(ctx, 3),
		alAt(ctx, 4),
		alAt(ctx, 5),
		alAt(ctx, 6),
		alAt(ctx, 7),
		alAt(ctx, 8),
		alAt(ctx, 9),
		gp,
		alAt(ctx, 11),
	}
}

// Deletes every symbol name in `names` from guarded-parameter map `gp`.
// local
func xalT9cDelGuarded(names []any, gp map[string]bool) map[string]bool {
	if ((names == nil) || (alLen(gp) == 0)) {
		return gp
	} else {
		nm := alHead(names)
		return xalT9cDelGuarded(
			alTail(names),
			func() any { if (symbolp(nm) && (!(nm == nil))) { return alDel(gp, stringDowncase(alStr(nm))) }; return gp }(),
		)
	}
}

// Drops shadowed binder names from slot 10 of `ctx`, returning `ctx` unchanged in O(1) when no guarded params remain.
// local
func xalT9cDropGuarded(names []any, ctx []any) []any {
	gp := alAt(ctx, 10)
	if ((names == nil) || (alLen(gp) == 0)) {
		return ctx
	} else {
		return xalT9cWithGuarded(ctx, xalT9cDelGuarded(names, gp))
	}
}

// Folds functionp only when unshadowed globally and locally on a runtime-guarded scalar def parameter (`i64` or `str`).
// local
func xalT9cFoldFunctionpP(hn string, args any, argTypes []any, env map[string]any, ctx []any) bool {
	return (alEq(alAt(ctx, 6), alSym("rw")) &&
		alTruthy(alAt(ctx, 11)) &&
		alEqual(hn, "functionp") &&
		(!(alHas(env, hn))) &&
		(!(alHas(alAt(ctx, 8), hn))) &&
		pairp(args) &&
		(alTail(args) == nil) &&
		symbolp(alHead(args)) &&
		(!(alHead(args) == nil)) &&
		alHas(alAt(ctx, 10), stringDowncase(alStr(alHead(args)))))
}

// Rewrites an ordinary call or special form, inferring concrete scalar types from known defs, `if`, and total builtins.
// Inside a generic body (`'check` mode) a named call's arguments are first checked by `xal-t9c-check-plain-args`.
// local
func xalT9cRwPlain(e any, hn string, env map[string]any, ctx []any) XalRespair {
	return xalLetOk(
		(hr(func() any { if symbolp(alHead(e)) { return alCons(true, []any{alHead(e), nil}) }; return xalT9cRw(alHead(e), env, ctx) }()))(
			ar(xalT9cRwArgs(alTail(e), env, ctx, nil, nil)),
			_ck(func() any { if (alEq(alAt(ctx, 6), alSym("check")) && symbolp(alHead(e)) && (!(alHas(env, hn)))) { return xalT9cCheckPlainArgs(hn, alAt(ar, 1), ctx) }; return alCons(true, true) }()),
		),
		func() any { if alTruthy(xalT9cFoldFunctionpP(hn, alAt(ar, 0), alAt(ar, 1), env, ctx)) { return alCons(true, []any{nil, "bool"}) }; return alCons(true, []any{alCons(alAt(hr, 0), alAt(ar, 0)), xalT9cPlainRetTy(hn, alAt(ar, 1), ctx)}) }(),
	)
}

