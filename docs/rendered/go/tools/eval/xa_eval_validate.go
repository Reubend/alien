// [Alien pure view (go) | 149 fns, 0 structs | 18 effectful]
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
func alValues(xs ...any) []any { return xs }

// Up-front program validation (parity with the compiler's xa-check-no-internal-ops): the whole program is walked
// before anything runs, so malformed special-form shapes (let/case/cond/lambda/... anywhere in a body, reachable or not),
// duplicate else clauses and forbidden internal compiler names are rejected exactly like the compilers do.
// Returns proper list length or -1 for improper tails during up-front AST validation.
func xaePvPlen(xs any, n any) any {
	if pairp(xs) {
		return xaePvPlen(alTail(xs), (n + 1))
	} else if (xs == nil) {
		return n
	} else {
		return -1
	}
}

// String-equality membership check over small fixed keyword and internal-op lists.
func xaePvMember(s string, names XaeStrList) bool {
	return xaeListAnyP(
		func(nm any) any {
			return alEqual(s, nm)
		},
		names,
	)
}

// Recognizes compiler-internal __xa_* operator names forbidden in user code.
func xaePvInternalOpP(hn any) any {
	return xaePvMember(
		hn,
		[]any{
			"__xa_raw_f64_struct",
			"__xa_raw_f64_ref",
			"__xa_raw_i64_struct",
			"__xa_raw_i64_ref",
			"__xa_recv_stash_take",
			"__xa_recv_stash_put",
			"__xa_recv_deadline",
			"__xa_recv_mbox_raw",
			"__xa_uniq",
			"__xa_while",
			"__xa_setq",
			"__xa_str_range_to_sym",
			"__xa_map_get_str_range",
			"__xa_mod_priv_meta",
			"__xa_mod_top",
			"__xa_contract_fail",
			"__xa_contract_nonnegative",
			"__xa_str_range_eq",
			"__xa_str_range_to_str",
			"__xa_slice_chk",
			"__xa_struct_meta",
			"__xa_data_meta",
			"__xa_par_run",
			"__xa_future",
			"__xa_par_vec",
			"__xa_par_ref",
		},
	)
}

// Checks whether a symbol name carries the reserved __xa_ compiler prefix.
func xaePvXaPfxP(s any) any {
	return ((alLen(s) >= 5) && alEqual(alSub(stringDowncase(s), 0, 5), "__xa_"))
}

// Checks whether a symbol name carries the __xa_licm_ loop-invariant code motion prefix allowed in let/setq.
func xaePvLicmPfxP(s any) any {
	return ((alLen(s) >= 10) && alEqual(alSub(stringDowncase(s), 0, 10), "__xa_licm_"))
}

// Rejects forbidden internal names (__xa_*, __xae_b_*, __xam_*, quote, __xa_vec_lit) in binder positions.
func xaePvBadBindP(s any, allowLicm any) any {
	low := stringDowncase(s)
	if (alEqual(low, "quote") || alEqual(low, "__xa_vec_lit")) {
		return true
	} else if alTruthy(xaePvInternalOpP(low)) {
		return true
	} else if alTruthy(xaeMacXamPfxP(low)) {
		return true
	} else if ((alLen(low) >= 8) && alEqual(alSub(low, 0, 8), "__xae_b_")) {
		return true
	} else if alTruthy(xaePvXaPfxP(low)) {
		if alTruthy(allowLicm) {
			return (xaePvLicmPfxP(low) == nil)
		} else {
			return true
		}
	} else {
		return nil
	}
}

// Rejects forbidden internal compiler symbols appearing in expression value positions.
func xaePvBadValSymP(s any) any {
	low := stringDowncase(s)
	return alOr(
		alEqual(low, "__xa_vec_lit"),
		func() any {
			return alOr(
				xaePvInternalOpP(low),
				func() any {
					return alOr(
						xaeMacXamPfxP(low),
						func() any {
							return alOr(
								((alLen(low) >= 8) && alEqual(alSub(low, 0, 8), "__xae_b_")),
								func() any {
									return alAnd(xaePvXaPfxP(low), func() any { return (xaePvLicmPfxP(low) == nil) })
								},
							)
						},
					)
				},
			)
		},
	)
}

// Rejects forbidden internal compiler symbols in call-head position (permitting __xa_vec_lit and shielded hygienic builtin aliases).
func xaePvBadOpHeadP(s any) any {
	low := stringDowncase(s)
	return alOr(
		xaePvInternalOpP(low),
		func() any {
			return alOr(
				xaeMacXamPfxP(low),
				func() any {
					return alOr(
						((alLen(low) >= 8) && alEqual(alSub(low, 0, 8), "__xae_b_")),
						func() any {
							return alAnd(
								xaePvXaPfxP(low),
								func() any {
									return ((!(alEqual(low, "__xa_vec_lit"))) && (xaeShieldedBiAliasName(low) == nil))
								},
							)
						},
					)
				},
			)
		},
	)
}

// Raises the compiler-parity error for forbidden internal compiler operators in user code.
func xaePvForbid(s any) any {
	return xaeRaise(alCat("Forbidden internal compiler op in user code: ", s))
}

// Recognizes case default clause heads else and t for duplicate-else detection.
func xaePvCaseElseP(hd any) any {
	if (symbolp(hd) == nil) {
		return nil
	} else {
		nm := alStr(hd)
		return (alEqual(nm, "else") || alEqual(nm, "t"))
	}
}

// Identifies special forms whose argument list shape is validated up front before execution.
func xaePvShapeSpecialP(hn any) any {
	return xaePvMember(
		hn,
		[]any{
			"if",
			"let",
			"par-let",
			"let*",
			"quote",
			"setq",
			"while",
			"lambda",
			"bind",
			"mv-let",
			"case",
			"cond",
			"defvar",
			"match",
			"recv-match",
			"if-some",
			"when-some",
			"if-match",
			"when-match",
			"def",
			"defun",
			"def-",
			"defun-local",
			"return-val",
			"progn",
			"and",
			"or",
			"with-arena",
			"catch-return",
			"values",
			"future",
			"->>",
		},
	)
}

// Validates that every let/par-let/let* binding entry is a proper 2-element (lhs init) pair.
func xaePvShapeLetBnds(bnds any, hn any) any {
	if (bnds == nil) {
		return true
	} else if (pairp(bnds) == nil) {
		return xaeRaise(alCat("Malformed ", hn, " bindings list"))
	} else {
		b := alHead(bnds)
		n := func() any { if pairp(b) { return xaePvPlen(b, 0) }; return -1 }()
		if (alEqual(n, 2) &&
			((alHead(b) == nil) == nil) &&
			(symbolp(alHead(b)) || (pairp(alHead(b)) && symbolp(alHead(alHead(b)))))) {
			return xaePvShapeLetBnds(alTail(bnds), hn)
		} else {
			return xaeRaise(alCat("Invalid ", hn, " binding: ", xaeFormatSexp(b)))
		}
	}
}

// Validates that a parameter/binder list is a proper list of non-nil symbols or (name ...) pairs.
func xaePvShapeParams(ps any) any {
	if (ps == nil) {
		return true
	} else if (pairp(ps) == nil) {
		return xaeRaise("Malformed argument list")
	} else {
		p := alHead(ps)
		if ((symbolp(p) && ((p == nil) == nil)) || (pairp(p) && symbolp(alHead(p)))) {
			return xaePvShapeParams(alTail(ps))
		} else {
			return xaeRaise("Malformed argument list")
		}
	}
}

// Validates lambda binders (bare non-nil symbol, 2-elem (sym Type), or 3-elem (sym Type pred)) while rejecting top-level ! unique types.
func xaePvShapeLambdaParams(ps any) any {
	if (ps == nil) {
		return true
	} else if (pairp(ps) == nil) {
		return xaeRaise("Malformed argument list")
	} else {
		p := alHead(ps)
		if (symbolp(p) && (!(p == nil))) {
			if alEqual(stringDowncase(alStr(p)), "&rest") {
				return xaePvShapeLambdaBindParams(alTail(ps))
			} else {
				return xaePvShapeLambdaParams(alTail(ps))
			}
		} else if (pairp(p) &&
			symbolp(alHead(p)) &&
			(!(alHead(p) == nil)) &&
			pairp(alTail(p)) &&
			((alTail(alTail(p)) == nil) ||
				(pairp(alTail(alTail(p))) && (alTail(alTail(alTail(p))) == nil) && pairp(nth(2, p))))) {
			if alTruthy(xaeTypeHasTopBangP(alHead(alTail(p)))) {
				return xaeRaise("Type error: uniqueness annotation ! is not supported in lambda/bind")
			} else {
				return xaePvShapeLambdaParams(alTail(ps))
			}
		} else {
			return xaeRaise("Malformed argument list")
		}
	}
}

// Validates bind/mv-let binders (bare non-nil symbol or 2-elem (sym Type)) while rejecting top-level ! unique types.
func xaePvShapeLambdaBindParams(ps any) any {
	if (ps == nil) {
		return true
	} else if (pairp(ps) == nil) {
		return xaeRaise("Malformed argument list")
	} else {
		p := alHead(ps)
		if (symbolp(p) && (!(p == nil))) {
			return xaePvShapeLambdaBindParams(alTail(ps))
		} else if (pairp(p) &&
			symbolp(alHead(p)) &&
			(!(alHead(p) == nil)) &&
			pairp(alTail(p)) &&
			(alTail(alTail(p)) == nil)) {
			if alTruthy(xaeTypeHasTopBangP(alHead(alTail(p)))) {
				return xaeRaise("Type error: uniqueness annotation ! is not supported in lambda/bind")
			} else {
				return xaePvShapeLambdaBindParams(alTail(ps))
			}
		} else {
			return xaeRaise("Malformed argument list")
		}
	}
}

// Validates case clause shapes, proper datum lists, and rejects duplicate else/t clauses.
func xaePvShapeCaseCls(cls any, seen any) any {
	if (cls == nil) {
		return true
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return xaeRaise("Malformed case clauses")
		} else if (xaePvPlen(cl, 0) < 1) {
			return xaeRaise("Malformed case clauses")
		} else if (pairp(alHead(cl)) && (xaePvPlen(alHead(cl), 0) < 0)) {
			return xaeRaise("Malformed case datum list")
		} else if alTruthy(xaePvCaseElseP(alHead(cl))) {
			if alTruthy(seen) {
				return xaeRaise("Duplicate else clause in case")
			} else {
				return xaePvShapeCaseCls(alTail(cls), true)
			}
		} else {
			return xaePvShapeCaseCls(alTail(cls), seen)
		}
	}
}

// Validates that every cond clause is a non-empty proper list.
func xaePvShapeCondCls(cls any) any {
	if (cls == nil) {
		return true
	} else {
		cl := alHead(cls)
		if (cl == nil) {
			return xaeRaise("Empty cond clause")
		} else if (xaePvPlen(cl, 0) < 1) {
			return xaeRaise("Malformed cond clauses")
		} else {
			return xaePvShapeCondCls(alTail(cls))
		}
	}
}

// Validates that every match clause is a non-empty proper list.
func xaePvShapeMatchCls(cls any) any {
	if (cls == nil) {
		return true
	} else if (xaePvPlen(alHead(cls), 0) < 1) {
		return xaeRaise("Malformed match clauses")
	} else if (symbolp(alHead(alHead(cls))) &&
		(!(alHead(alHead(cls)) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(alHead(cls)))), "quote")) {
		return xaePvForbid("quote")
	} else {
		return xaePvShapeMatchCls(alTail(cls))
	}
}

// Validates arity and sub-clause structure for case, cond, defvar, match, recv-match, def*, return-val, future, and ->>.
func xaePvShapeFormB(hn any, args any, n any) any {
	if alEqual(hn, "case") {
		if (n < 1) {
			return xaeRaise("case requires a key expression")
		} else {
			return xaePvShapeCaseCls(alTail(args), nil)
		}
	} else if alEqual(hn, "cond") {
		return xaePvShapeCondCls(args)
	} else if alEqual(hn, "defvar") {
		if (alEqual(n, 2) && symbolp(alHead(args)) && ((alHead(args) == nil) == nil)) {
			return true
		} else {
			return xaeRaise("defvar requires name and value")
		}
	} else if alEqual(hn, "match") {
		if (n < 1) {
			return xaeRaise("match requires a scrutinee expression")
		} else {
			return xaePvShapeMatchCls(alTail(args))
		}
	} else if alEqual(hn, "recv-match") {
		if (n < 1) {
			return xaeRaise("recv-match: expected at least one clause")
		} else {
			return xaePvShapeMatchCls(args)
		}
	} else if (alEqual(hn, "if-some") || alEqual(hn, "when-some")) {
		xaeT18ParseSome(hn, args)
		return true
	} else if (alEqual(hn, "if-match") || alEqual(hn, "when-match")) {
		xaeT18ParseIfmatch(hn, args)
		return true
	} else if (alEqual(hn, "def") ||
		alEqual(hn, "defun") ||
		alEqual(hn, "def-") ||
		alEqual(hn, "defun-local")) {
		if (n < 3) {
			return xaeRaise("defun requires name, params, and body")
		} else {
			_h := xaeParseFnHdr(alHead(args))
			return xaePvShapeParams(nth(1, args))
		}
	} else if alEqual(hn, "return-val") {
		if (n > 1) {
			return xaeRaise("return-val expects at most 1 arg")
		} else {
			return true
		}
	} else if alEqual(hn, "future") {
		if alEqual(n, 1) {
			return true
		} else {
			return xaeRaise("future expects 1 arg")
		}
	} else if alEqual(hn, "->>") {
		if (n < 1) {
			return xaeRaise("Syntax error: ->> requires at least 1 argument")
		} else {
			return xaeThreadValidateSteps(alTail(args))
		}
	} else {
		return true
	}
}

// Validates arity and binder structure for if, let*, quote, setq, while, lambda, and bind/mv-let.
func xaePvShapeFormA(hn any, args any, n any) any {
	if alEqual(hn, "if") {
		if ((n < 2) || (n > 3)) {
			return xaeRaise("Malformed if")
		} else {
			return true
		}
	} else if (alEqual(hn, "let") || alEqual(hn, "par-let") || alEqual(hn, "let*")) {
		if (n < 2) {
			return xaeRaise(alCat("Malformed ", hn))
		} else {
			return xaePvShapeLetBnds(alHead(args), hn)
		}
	} else if alEqual(hn, "quote") {
		if alEqual(n, 1) {
			return true
		} else {
			return xaeRaise("quote expects 1 arg")
		}
	} else if alEqual(hn, "setq") {
		if (alEqual(n, 2) == nil) {
			return xaeRaise("Malformed setq")
		} else if (symbolp(alHead(args)) && ((alHead(args) == nil) == nil)) {
			return true
		} else {
			return xaeRaise(alCat("setq target must be symbol: ", xaeFormatSexp(alHead(args))))
		}
	} else if alEqual(hn, "while") {
		if (n < 1) {
			return xaeRaise("Malformed while")
		} else {
			return true
		}
	} else if alEqual(hn, "lambda") {
		if (n < 2) {
			return xaeRaise("lambda requires params and body")
		} else {
			_p := xaePvShapeLambdaParams(alHead(args))
			after := alTail(args)
			hasRet := (pairp(after) && symbolp(alHead(after)) && alEqual(stringDowncase(alStr(alHead(after))), "->"))
			if alTruthy(hasRet) {
				if (n < 4) {
					return xaeRaise("lambda -> requires return type and body")
				} else if alTruthy(xaeTypeHasTopBangP(alHead(alTail(after)))) {
					return xaeRaise("Type error: uniqueness annotation ! is not supported in lambda/bind")
				} else {
					return true
				}
			} else {
				return true
			}
		}
	} else if (alEqual(hn, "bind") || alEqual(hn, "mv-let")) {
		if (n < 3) {
			return xaeRaise("mv-let requires vars, producer, and body")
		} else {
			return xaePvShapeLambdaBindParams(alHead(args))
		}
	} else {
		return xaePvShapeFormB(hn, args, n)
	}
}

// Rejects impure setq/while/defvar up front and delegates remaining special-form shape checks.
func xaePvShapeForm(hn any, args any) any {
	if (alEqual(hn, "setq") || alEqual(hn, "while") || alEqual(hn, "defvar")) {
		return xaeRaise(alCat("Pure error: Alien is strictly pure; ", hn, " is not supported"))
	} else {
		return xaePvShapeFormC(hn, args)
	}
}

// Verifies proper argument lists on recognized special forms before dispatching shape validation.
func xaePvShapeFormC(hn any, args any) any {
	if alTruthy(xaePvShapeSpecialP(hn)) {
		n := xaePvPlen(args, 0)
		if (n < 0) {
			return xaeRaise(alCat("Malformed ", hn, ": improper argument list"))
		} else {
			return xaePvShapeFormA(hn, args, n)
		}
	} else {
		return true
	}
}

// declarations (type names, binder heads, and vector literals inside refinement predicates): every symbol is checked
// as a binder name, skipping quoted payloads (a normalized `(quote <f64>)` literal and a Wave-T12 singleton symbol type).
func xaePvDecl(d any) any {
	if symbolp(d) {
		if alTruthy(xaePvBadBindP(alStr(d), nil)) {
			return xaePvForbid(alStr(d))
		} else {
			return true
		}
	} else if vecp(d) {
		return xaePvDeclVec(d, 0, alLen(d))
	} else if (pairp(d) && alEq(alHead(d), alSym("quote")) && pairp(alTail(d)) && (alTail(alTail(d)) == nil)) {
		return true
	} else if pairp(d) {
		return xaePvDeclList(d)
	} else {
		return true
	}
}

// Walks elements of a vector literal inside a declaration with xae-pv-decl.
func xaePvDeclVec(v any, i int64, n int64) any {
	if (i >= n) {
		return true
	} else {
		_a := xaePvDecl(alAt(v, i))
		return xaePvDeclVec(v, alWrap((i + 1)), n)
	}
}

// Walks a declaration list or dotted pair validating every symbol with xae-pv-decl.
func xaePvDeclList(d any) any {
	if pairp(d) {
		_a := xaePvDecl(alHead(d))
		return xaePvDeclList(alTail(d))
	} else if (d == nil) {
		return true
	} else {
		return xaePvDecl(d)
	}
}

// Recursively runs up-front program validation over every expression in a list.
func xaePvExprs(xs any, istop any) any {
	if pairp(xs) {
		_a := xaePvExpr(alHead(xs), istop)
		return xaePvExprs(alTail(xs), istop)
	} else if (xs == nil) {
		return true
	} else {
		return xaePvExpr(xs, istop)
	}
}

// Validates only the body expressions of case/match clauses (skipping literal keys/patterns).
func xaePvClausesBodies(cls any) any {
	if pairp(cls) {
		cl := alHead(cls)
		_a := func() any { if pairp(cl) { return xaePvExprs(alTail(cl), nil) }; return xaePvExpr(cl, nil) }()
		return xaePvClausesBodies(alTail(cls))
	} else {
		return true
	}
}

// Validates both test and body expressions of every cond clause.
func xaePvClausesAll(cls any) any {
	if pairp(cls) {
		cl := alHead(cls)
		_a := func() any { if pairp(cl) { return xaePvExprs(cl, nil) }; return xaePvExpr(cl, nil) }()
		return xaePvClausesAll(alTail(cls))
	} else {
		return true
	}
}

// Validates recv-match clause timeouts (:after), guards (:when), and bodies while skipping pattern heads.
func xaePvRecvClauses(cls any) any {
	if pairp(cls) {
		cl := alHead(cls)
		_a := func() any {
			if (pairp(cl) == nil) {
				return xaePvExpr(cl, nil)
			} else {
				pat := alHead(cl)
				if (pairp(pat) && symbolp(alHead(pat)) && alEqual(stringDowncase(alStr(alHead(pat))), ":after")) {
					_b := xaePvExprs(alTail(pat), nil)
					return xaePvExprs(alTail(cl), nil)
				} else {
					rest := alTail(cl)
					return xaePvExprs(
						func() any { if (pairp(rest) && symbolp(alHead(rest)) && alEqual(stringDowncase(alStr(alHead(rest))), ":when")) { return alTail(rest) }; return rest }(),
						nil,
					)
				}
			}
		}()
		return xaePvRecvClauses(alTail(cls))
	} else {
		return true
	}
}

// Validates let/par-let/let* binding names against forbidden internal symbols and checks initializer expressions.
func xaePvLetBnds(bnds any) any {
	if pairp(bnds) {
		b := alHead(bnds)
		_a := func() any {
			if pairp(b) {
				v := alHead(b)
				_n := func() any {
					if symbolp(v) {
						if alTruthy(xaePvBadBindP(alStr(v), true)) {
							return xaePvForbid(alStr(v))
						} else {
							return true
						}
					} else if (pairp(v) && symbolp(alHead(v))) {
						_h := func() any { if alTruthy(xaePvBadBindP(alStr(alHead(v)), true)) { return xaePvForbid(alStr(alHead(v))) }; return true }()
						return xaePvDeclList(alTail(v))
					} else if pairp(v) {
						return xaePvDecl(v)
					} else {
						return true
					}
				}()
				return xaePvExprs(alTail(b), nil)
			} else if (symbolp(b) && alTruthy(xaePvBadBindP(alStr(b), true))) {
				return xaePvForbid(alStr(b))
			} else {
				return true
			}
		}()
		return xaePvLetBnds(alTail(bnds))
	} else {
		return true
	}
}

// Validates lambda/mv-let/bind/export binder lists against forbidden internal symbols.
func xaePvSymsOrExprs(xs any, allowLicm any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) == nil) {
		if symbolp(xs) {
			if alTruthy(xaePvBadBindP(alStr(xs), allowLicm)) {
				return xaePvForbid(alStr(xs))
			} else {
				return true
			}
		} else {
			return xaePvExpr(xs, nil)
		}
	} else {
		x := alHead(xs)
		_a := func() any { if symbolp(x) { return func() any { if alTruthy(xaePvBadBindP(alStr(x), allowLicm)) { return xaePvForbid(alStr(x)) }; return true }() }; return xaePvExpr(x, nil) }()
		return xaePvSymsOrExprs(alTail(xs), allowLicm)
	}
}

// Validates def/defun typed parameter lists (plain, (name type), or (name type pred)) against forbidden internal names.
func xaePvTypedParams(ps any) any {
	if (ps == nil) {
		return true
	} else if (pairp(ps) == nil) {
		if (symbolp(ps) && alTruthy(xaePvBadBindP(alStr(ps), nil))) {
			return xaePvForbid(alStr(ps))
		} else {
			return true
		}
	} else {
		p := alHead(ps)
		_a := func() any {
			if symbolp(p) {
				if alTruthy(xaePvBadBindP(alStr(p), nil)) {
					return xaePvForbid(alStr(p))
				} else {
					return true
				}
			} else if (pairp(p) && pairp(alTail(p)) && pairp(alTail(alTail(p))) && (alTail(alTail(alTail(p))) == nil)) {
				_n := func() any { if symbolp(alHead(p)) { return func() any { if alTruthy(xaePvBadBindP(alStr(alHead(p)), nil)) { return xaePvForbid(alStr(alHead(p))) }; return true }() }; return xaePvDecl(alHead(p)) }()
				_t := xaePvDecl(alHead(alTail(p)))
				return xaePvExpr(nth(2, p), nil)
			} else if pairp(p) {
				return xaePvDecl(p)
			} else {
				return true
			}
		}()
		return xaePvTypedParams(alTail(ps))
	}
}

// Checks whether a def parameter list has valid bare-symbol, (name type), or (name type pred) entries.
func xaePvParamListP(ps any) any {
	if (ps == nil) {
		return true
	} else if (pairp(ps) == nil) {
		return nil
	} else {
		p := alHead(ps)
		if (symbolp(p) ||
			(pairp(p) && symbolp(alHead(p)) && pairp(alTail(p)) && (alTail(alTail(p)) == nil)) ||
			(pairp(p) &&
				symbolp(alHead(p)) &&
				pairp(alTail(p)) &&
				pairp(alTail(alTail(p))) &&
				(alTail(alTail(alTail(p))) == nil))) {
			return xaePvParamListP(alTail(ps))
		} else {
			return nil
		}
	}
}

// Fails closed when user source defines a name inside the `__xat_` namespace the trait lowering owns: such a
// definition would silently take the place of a generated impl helper or specialization. Calls stay legal.
func xaePvChkXatName(s string) bool {
	low := stringDowncase(s)
	if (stringFind(low, "__xat_", 0) >= 0) {
		return xaeRaise(alCat("Trait error: forbidden internal compiler name ", low, ": the __xat_ prefix is reserved for trait lowering"))
	} else {
		return true
	}
}

// Validates a top-level def/defun name (or generic header), parameter list, optional -> return type, and body expressions;
// a dotted parameter entry such as `(x i64 . 3)` gets the compiler frontend scan's improper-list diagnostic.
func xaePvDefForm(args any) any {
	fn := func() any { if pairp(args) { return xaeDefHdrName(alHead(args)) }; return nil }()
	_x := func() any { if (fn == nil) { return true }; return xaePvChkXatName(alStr(fn)) }()
	if ((!(fn == nil)) && pairp(alTail(args)) && alTruthy(xaePvParamListP(nth(1, args)))) {
		_f := func() any { if alTruthy(xaePvBadBindP(alStr(fn), nil)) { return xaePvForbid(alStr(fn)) }; return true }()
		_tp := func() any { if pairp(alHead(args)) { return xaePvDeclList(alTail(alHead(args))) }; return true }()
		_p := xaePvTypedParams(nth(1, args))
		rest := alTail(alTail(args))
		if (pairp(rest) &&
			symbolp(alHead(rest)) &&
			alEqual(alStr(alHead(rest)), "->") &&
			pairp(alTail(rest))) {
			_r := xaePvDecl(nth(1, rest))
			return xaePvExprs(alTail(alTail(rest)), nil)
		} else {
			return xaePvExprs(rest, nil)
		}
	} else {
		_d := func() any { if pairp(args) { return xaePvChkDottedParams(alTail(args)) }; return true }()
		return xaePvExprs(args, nil)
	}
}

// Rejects a dotted entry in a proper def parameter list (the head of the forms after the def name) with the compiler's message.
func xaePvChkDottedParams(rest any) any {
	if (pairp(rest) && alTruthy(xaeProperListP(alHead(rest)))) {
		return xaePvChkDottedEntries(alHead(rest))
	} else {
		return true
	}
}

// Walks parameter entries, raising "Malformed expression: improper argument list" at the first improper pair.
func xaePvChkDottedEntries(ps any) any {
	if (!pairp(ps)) {
		return true
	} else if (pairp(alHead(ps)) && (!alTruthy(xaeProperListP(alHead(ps))))) {
		return xaeRaise("Malformed expression: improper argument list")
	} else {
		return xaePvChkDottedEntries(alTail(ps))
	}
}

// Body forms of one impl method clause, skipping its `-> Type` return annotation.
func xaePvImplBody(after any) any {
	if (pairp(after) &&
		symbolp(alHead(after)) &&
		alEqual(stringDowncase(alStr(alHead(after))), "->") &&
		pairp(alTail(after))) {
		return alTail(alTail(after))
	} else {
		return after
	}
}

// Validates the executable bodies of every impl method clause up front, like any other top-level code.
func xaePvImplClauses(cls any) any {
	if (!pairp(cls)) {
		return true
	} else {
		if (pairp(alHead(cls)) && (xaePvPlen(alHead(cls), 0) >= 4)) {
			xaePvExprs(xaePvImplBody(alTail(alTail(alTail(alHead(cls))))), nil)
		} else {
			_ = true
		}
		return xaePvImplClauses(alTail(cls))
	}
}

// Up-front validation of a Wave-T9C declaration: a trait block holds signatures and (Wave-T11) default method
// bodies, an impl holds method bodies; every body is validated like any other top-level code.
func xaePvTraitForm(hn any, args any) any {
	if alEqual(hn, "trait") {
		return xaePvImplClauses(
			xaePvDefItems(
				xaeTraitBodyItems(func() any { if pairp(args) { return alTail(args) }; return nil }()),
				nil,
			),
		)
	} else {
		return xaePvImplClauses(xaePvDefItems(func() any { if pairp(args) { return alTail(args) }; return nil }(), nil))
	}
}

// The `(def ...)` default-method items of a trait body.
func xaePvDefItems(xs any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else if (pairp(alHead(xs)) && alTruthy(xaeImplDefHeadP(alHead(alHead(xs))))) {
		return xaePvDefItems(alTail(xs), alCons(alHead(xs), acc))
	} else {
		return xaePvDefItems(alTail(xs), acc)
	}
}

// Dispatches AST validation for lambda, bind, setq/defvar, top-level defs, struct/data/type, export, and module forms.
func xaePvFormB(hn any, args any, istop any) any {
	if alEqual(hn, "lambda") {
		if pairp(args) {
			_a := xaePvTypedParams(alHead(args))
			after := alTail(args)
			if (pairp(after) &&
				symbolp(alHead(after)) &&
				alEqual(stringDowncase(alStr(alHead(after))), "->") &&
				pairp(alTail(after))) {
				_r := xaePvDecl(alHead(alTail(after)))
				return xaePvExprs(alTail(alTail(after)), nil)
			} else {
				return xaePvExprs(after, nil)
			}
		} else {
			return xaePvExprs(args, nil)
		}
	} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
		if pairp(args) {
			_a := xaePvTypedParams(alHead(args))
			return xaePvExprs(alTail(args), nil)
		} else {
			return xaePvExprs(args, nil)
		}
	} else if (alEqual(hn, "setq") || alEqual(hn, "defvar")) {
		if (pairp(args) && symbolp(alHead(args))) {
			if alTruthy(xaePvBadBindP(alStr(alHead(args)), alEqual(hn, "setq"))) {
				return xaePvForbid(alStr(alHead(args)))
			} else {
				return xaePvExprs(alTail(args), nil)
			}
		} else {
			return xaePvExprs(args, nil)
		}
	} else if (alTruthy(istop) && alEqual(hn, "progn")) {
		return xaePvExprs(args, true)
	} else if (alTruthy(istop) &&
		(alEqual(hn, "defun") ||
			alEqual(hn, "def") ||
			alEqual(hn, "def-") ||
			alEqual(hn, "defun-local"))) {
		return xaePvDefForm(args)
	} else if (alTruthy(istop) && (alEqual(hn, "defstruct") || alEqual(hn, "struct") || alEqual(hn, "data"))) {
		return xaePvDeclList(args)
	} else if (alTruthy(istop) && (alEqual(hn, "trait") || alEqual(hn, "impl"))) {
		return xaePvTraitForm(hn, args)
	} else if (alEqual(hn, "pack-dyn") && pairp(args)) {
		xaePvDecl(alHead(args))
		return xaePvExprs(alTail(args), nil)
	} else if (alTruthy(istop) && alEqual(hn, "type")) {
		n := xaePvPlen(args, 0)
		if (!(alEqual(n, 2))) {
			return xaeRaise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))")
		} else {
			_h := xaeParseTypeAliasHdr(alHead(args))
			return xaePvDeclList(args)
		}
	} else if (alTruthy(istop) && alEqual(hn, "export")) {
		return xaePvSymsOrExprs(args, nil)
	} else if (alTruthy(istop) && alEqual(hn, "module")) {
		return xaePvExprs(func() any { if pairp(args) { return alTail(args) }; return args }(), true)
	} else {
		return xaePvExprs(args, nil)
	}
}

// Walks elements of a quasiquote list during up-front program validation.
func xaePvQqList(xs any, depth any) any {
	if pairp(xs) {
		_a := xaePvQqWalk(alHead(xs), depth)
		return xaePvQqList(alTail(xs), depth)
	} else if (xs == nil) {
		return true
	} else {
		return xaePvQqWalk(xs, depth)
	}
}

// Walks elements of a quasiquote vector during up-front program validation.
func xaePvQqVec(v any, i any, n any, depth any) any {
	if (i >= n) {
		return true
	} else {
		_a := xaePvQqWalk(alAt(v, i), depth)
		return xaePvQqVec(v, alWrap((i + 1)), n, depth)
	}
}

// Tracks quasiquote nesting depth so only depth-0 unquote/unquote-splicing holes are validated as code.
func xaePvQqWalk(e any, depth any) any {
	if vecp(e) {
		return xaePvQqVec(e, 0, alLen(e), depth)
	} else if (pairp(e) == nil) {
		return true
	} else {
		hd := alHead(e)
		tl := alTail(e)
		if symbolp(hd) {
			hn := stringDowncase(alStr(hd))
			if ((alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing")) &&
				pairp(tl) &&
				(alTail(tl) == nil)) {
				if (depth == 0) {
					return xaePvExpr(alHead(tl), nil)
				} else {
					return xaePvQqWalk(alHead(tl), alWrap((depth - 1)))
				}
			} else if (alEqual(hn, "quasiquote") && pairp(tl) && (alTail(tl) == nil)) {
				return xaePvQqWalk(alHead(tl), alWrap((depth + 1)))
			} else {
				_a := xaePvQqWalk(hd, depth)
				return xaePvQqList(tl, depth)
			}
		} else {
			_a := xaePvQqWalk(hd, depth)
			return xaePvQqList(tl, depth)
		}
	}
}

// Duplicate binder / case-key checks (mirror of the compiler's xa-chk-dup-form; same messages)
// Extracts the bare symbol name from a plain or (name ...) binder form for duplicate-binder checking.
func xaePvBinderName(b any) any {
	if symbolp(b) {
		return b
	} else if (pairp(b) && symbolp(alHead(b))) {
		return alHead(b)
	} else {
		return nil
	}
}

// Rejects case-insensitive duplicate parameter or variable names in def/lambda/bind/mv-let forms.
func xaePvDupBinders(xs any, seen any, what any, ctx any) any {
	if (pairp(xs) == nil) {
		return true
	} else {
		nm := xaePvBinderName(alHead(xs))
		if (nm == nil) {
			return xaePvDupBinders(alTail(xs), seen, what, ctx)
		} else {
			key := stringDowncase(alStr(nm))
			if alHas(seen, key) {
				return xaeRaise(alCat("Duplicate ", what, " ", alStr(nm), " in ", ctx))
			} else {
				return xaePvDupBinders(alTail(xs), alPut(seen, key, true), what, ctx)
			}
		}
	}
}

// Rejects case-insensitive duplicate binding names in let and par-let forms.
func xaePvDupLetBnds(bnds any, seen any, hn any) any {
	if (pairp(bnds) == nil) {
		return true
	} else {
		b := alHead(bnds)
		nm := func() any { if pairp(b) { return xaePvBinderName(alHead(b)) }; return xaePvBinderName(b) }()
		if (nm == nil) {
			return xaePvDupLetBnds(alTail(bnds), seen, hn)
		} else {
			key := stringDowncase(alStr(nm))
			if alHas(seen, key) {
				return xaeRaise(alCat("Duplicate binding ", alStr(nm), " in ", hn))
			} else {
				return xaePvDupLetBnds(alTail(bnds), alPut(seen, key, true), hn)
			}
		}
	}
}

// Encodes a case datum with a type prefix (y:/n:/s:/o:) so distinct types with matching string forms do not collide.
func xaePvCaseKeyTag(k any) any {
	if (k == nil) {
		return "o:nil"
	} else if symbolp(k) {
		return alCat("y:", stringDowncase(alStr(k)))
	} else if numberp(k) {
		return alCat("n:", alStr(k))
	} else if stringp(k) {
		return alCat("s:", k)
	} else {
		return alCat("o:", alStr(k))
	}
}

// Checks a clause's case keys against already-seen tags, raising on duplicate case keys.
func xaePvCaseKeys(ks any, seen any) any {
	if (pairp(ks) == nil) {
		return seen
	} else {
		tag := xaePvCaseKeyTag(alHead(ks))
		if alHas(seen, tag) {
			return xaeRaise(alCat("Duplicate case key ", func() any { if (alHead(ks) == nil) { return "nil" }; return alStr(alHead(ks)) }()))
		} else {
			return xaePvCaseKeys(alTail(ks), alPut(seen, tag, true))
		}
	}
}

// Scans all non-else clauses of a case form to reject duplicate datum keys across arms.
func xaePvCaseDups(cls any, seen any) any {
	if (pairp(cls) == nil) {
		return true
	} else {
		cl := alHead(cls)
		if (pairp(cl) && (xaePvCaseElseP(alHead(cl)) == nil)) {
			hd := alHead(cl)
			return xaePvCaseDups(
				alTail(cls),
				xaePvCaseKeys(
					func() any {
						if pairp(hd) {
							return hd
						} else if (hd == nil) {
							return nil
						} else {
							return []any{hd}
						}
					}(),
					seen,
				),
			)
		} else {
			return xaePvCaseDups(alTail(cls), seen)
		}
	}
}

// Dispatches up-front duplicate binder and duplicate case-key checks for binding and case forms.
func xaePvDupForm(hn any, args any) any {
	if (alEqual(hn, "def") ||
		alEqual(hn, "defun") ||
		alEqual(hn, "def-") ||
		alEqual(hn, "defun-local")) {
		fn := func() any { if pairp(args) { return xaeDefHdrName(alHead(args)) }; return nil }()
		if ((!(fn == nil)) && pairp(alTail(args))) {
			return xaePvDupBinders(nth(1, args), map[any]any{}, "parameter", alStr(fn))
		} else {
			return true
		}
	} else if alEqual(hn, "lambda") {
		if pairp(args) {
			return xaePvDupBinders(alHead(args), map[any]any{}, "parameter", "lambda")
		} else {
			return true
		}
	} else if (alEqual(hn, "bind") || alEqual(hn, "mv-let")) {
		if pairp(args) {
			return xaePvDupBinders(alHead(args), map[any]any{}, "variable", hn)
		} else {
			return true
		}
	} else if (alEqual(hn, "let") || alEqual(hn, "par-let")) {
		if pairp(args) {
			return xaePvDupLetBnds(alHead(args), map[any]any{}, hn)
		} else {
			return true
		}
	} else if (alEqual(hn, "case") && pairp(args)) {
		return xaePvCaseDups(alTail(args), map[any]any{})
	} else {
		return true
	}
}

// Validates one special form or call expression for shape, duplicates, forbidden ops, and sub-expressions.
func xaePvForm(hd any, hn any, args any, istop any) any {
	_shape := xaePvShapeForm(hn, args)
	_dup := func() any { if alEqual(hn, "quote") { return true }; return xaePvDupForm(hn, args) }()
	if alEqual(hn, "quote") {
		return true
	} else if alEqual(hn, "quasiquote") {
		if (pairp(args) && (alTail(args) == nil)) {
			return xaePvQqWalk(alHead(args), 0)
		} else {
			return xaeRaise("quasiquote expects 1 arg")
		}
	} else if alEqual(hn, "__xa_vec_lit") {
		if (xaePvPlen(args, 0) < 0) {
			return xaeRaise("Malformed vector literal: improper argument list")
		} else {
			return true
		}
	} else if alTruthy(xaePvBadOpHeadP(hn)) {
		return xaePvForbid(alStr(hd))
	} else if (alEqual(hn, "let") || alEqual(hn, "par-let") || alEqual(hn, "let*")) {
		if pairp(args) {
			_a := xaePvLetBnds(alHead(args))
			return xaePvExprs(alTail(args), nil)
		} else {
			return xaePvExprs(args, nil)
		}
	} else if alEqual(hn, "cond") {
		return xaePvClausesAll(args)
	} else if alEqual(hn, "case") {
		if pairp(args) {
			_a := xaePvExpr(alHead(args), nil)
			return xaePvClausesBodies(alTail(args))
		} else {
			return xaePvExprs(args, nil)
		}
	} else if alEqual(hn, "match") {
		if pairp(args) {
			_a := xaePvExpr(alHead(args), nil)
			_d := xaeT18WalkClsDflts(
				alTail(args),
				func(e any) any {
					return xaePvExpr(e, nil)
				},
			)
			return xaePvClausesBodies(alTail(args))
		} else {
			return xaePvExprs(args, nil)
		}
	} else if alEqual(hn, "recv-match") {
		xaeT18WalkClsDflts(
			args,
			func(e any) any {
				return xaePvExpr(e, nil)
			},
		)
		return xaePvRecvClauses(args)
	} else if (alEqual(hn, "if-some") || alEqual(hn, "when-some")) {
		return xaeT18PvSome(hn, args)
	} else if (alEqual(hn, "if-match") || alEqual(hn, "when-match")) {
		return xaeT18PvIfmatch(hn, args)
	} else {
		return xaePvFormB(hn, args, istop)
	}
}

// Recursively validates a single expression node for forbidden symbols and malformed special forms.
func xaePvExpr(e any, istop any) any {
	if symbolp(e) {
		if (((e == nil) == nil) && alTruthy(xaePvBadValSymP(alStr(e)))) {
			return xaePvForbid(alStr(e))
		} else {
			return true
		}
	} else if (pairp(e) == nil) {
		return true
	} else if symbolp(alHead(e)) {
		return xaePvForm(alHead(e), stringDowncase(alStr(alHead(e))), alTail(e), istop)
	} else {
		return xaePvExprs(e, nil)
	}
}

// Entry point running full up-front compiler-parity program validation across top-level forms.
func xaePrevalidate(forms any) any {
	return xaePvExprs(forms, true)
}

// Pre-macro internal-op scan (runs even when defmacro is present so unexpanded
// defmacro bodies, discarded macro args, and def/def- __xam_* names are checked).
// Walks a quasiquote list during the pre-macro internal-op scan.
func xaePviQqList(xs any, depth any) any {
	if pairp(xs) {
		_a := xaePviQqWalk(alHead(xs), depth)
		return xaePviQqList(alTail(xs), depth)
	} else if (xs == nil) {
		return true
	} else {
		return xaePviQqWalk(xs, depth)
	}
}

// Walks a quasiquote vector during the pre-macro internal-op scan.
func xaePviQqVec(v any, i any, n any, depth any) any {
	if (i >= n) {
		return true
	} else {
		_a := xaePviQqWalk(alAt(v, i), depth)
		return xaePviQqVec(v, alWrap((i + 1)), n, depth)
	}
}

// Tracks quasiquote nesting depth during the pre-macro scan to check depth-0 unquote holes for forbidden ops.
func xaePviQqWalk(e any, depth any) any {
	if vecp(e) {
		return xaePviQqVec(e, 0, alLen(e), depth)
	} else if (pairp(e) == nil) {
		return true
	} else {
		hd := alHead(e)
		tl := alTail(e)
		if symbolp(hd) {
			hn := stringDowncase(alStr(hd))
			if ((alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing")) &&
				pairp(tl) &&
				(alTail(tl) == nil)) {
				if (depth == 0) {
					return xaePviExpr(alHead(tl))
				} else {
					return xaePviQqWalk(alHead(tl), alWrap((depth - 1)))
				}
			} else if (alEqual(hn, "quasiquote") && pairp(tl) && (alTail(tl) == nil)) {
				return xaePviQqWalk(alHead(tl), alWrap((depth + 1)))
			} else {
				_a := xaePviQqWalk(hd, depth)
				return xaePviQqList(tl, depth)
			}
		} else {
			_a := xaePviQqWalk(hd, depth)
			return xaePviQqList(tl, depth)
		}
	}
}

// Checks let/par-let/let* bindings for forbidden __xa_/__xam_ symbols before macro expansion runs.
func xaePviLetBnds(bnds any) any {
	if pairp(bnds) {
		b := alHead(bnds)
		_a := func() any {
			if pairp(b) {
				v := alHead(b)
				_n := func() any {
					if symbolp(v) {
						if alTruthy(xaePvBadBindP(alStr(v), true)) {
							return xaePvForbid(alStr(v))
						} else {
							return true
						}
					} else if (pairp(v) && symbolp(alHead(v))) {
						_h := func() any { if alTruthy(xaePvBadBindP(alStr(alHead(v)), true)) { return xaePvForbid(alStr(alHead(v))) }; return true }()
						return xaePvDeclList(alTail(v))
					} else if pairp(v) {
						return xaePvDecl(v)
					} else {
						return true
					}
				}()
				return xaePviList(alTail(b))
			} else if (symbolp(b) && alTruthy(xaePvBadBindP(alStr(b), true))) {
				return xaePvForbid(alStr(b))
			} else {
				return true
			}
		}()
		return xaePviLetBnds(alTail(bnds))
	} else {
		return true
	}
}

// Runs the pre-macro internal-op scan across every form in a list.
func xaePviList(xs any) any {
	if pairp(xs) {
		_a := xaePviExpr(alHead(xs))
		return xaePviList(alTail(xs))
	} else if (xs == nil) {
		return true
	} else {
		return xaePviExpr(xs)
	}
}

// Rejects forbidden internal prefixes in defmacro parameter lists before macro registration.
func xaePviMacParams(ps any) any {
	if (ps == nil) {
		return true
	} else if symbolp(ps) {
		low := stringDowncase(alStr(ps))
		if (alTruthy(xaePvXaPfxP(low)) || alTruthy(xaeMacXamPfxP(low)) || alTruthy(xaePvInternalOpP(low))) {
			return xaePvForbid(alStr(ps))
		} else {
			return true
		}
	} else if pairp(ps) {
		_a := xaePviMacParams(alHead(ps))
		return xaePviMacParams(alTail(ps))
	} else {
		return true
	}
}

// Rejects forbidden internal prefixes in def/defun parameter names, types, and refinement predicates pre-macro.
func xaePviDefParams(ps any) any {
	if (ps == nil) {
		return true
	} else if symbolp(ps) {
		if alTruthy(xaePvBadBindP(alStr(ps), nil)) {
			return xaePvForbid(alStr(ps))
		} else {
			return true
		}
	} else if pairp(ps) {
		p := alHead(ps)
		_a := func() any {
			if symbolp(p) {
				if alTruthy(xaePvBadBindP(alStr(p), nil)) {
					return xaePvForbid(alStr(p))
				} else {
					return true
				}
			} else if (pairp(p) && pairp(alTail(p)) && pairp(alTail(alTail(p)))) {
				_n := func() any { if symbolp(alHead(p)) { return func() any { if alTruthy(xaePvBadBindP(alStr(alHead(p)), nil)) { return xaePvForbid(alStr(alHead(p))) }; return true }() }; return xaePvDecl(alHead(p)) }()
				_t := xaePvDecl(alHead(alTail(p)))
				return xaePviList(alTail(alTail(p)))
			} else if pairp(p) {
				return xaePvDecl(p)
			} else {
				return true
			}
		}()
		return xaePviDefParams(alTail(ps))
	} else {
		return true
	}
}

// Pre-macro AST walker rejecting forbidden internal ops and malformed quote/quasiquote/vector literals even in unexpanded code.
func xaePviExpr(e any) any {
	if symbolp(e) {
		if ((!(e == nil)) && alTruthy(xaePvBadValSymP(alStr(e)))) {
			return xaePvForbid(alStr(e))
		} else {
			return true
		}
	} else if (!pairp(e)) {
		return true
	} else if symbolp(alHead(e)) {
		hd := alHead(e)
		hn := stringDowncase(alStr(hd))
		tl := alTail(e)
		if alEqual(hn, "quote") {
			if (pairp(tl) && (alTail(tl) == nil)) {
				return true
			} else {
				return xaeRaise("Malformed quote: expects 1 argument")
			}
		} else if alEqual(hn, "__xa_vec_lit") {
			if (xaePvPlen(tl, 0) < 0) {
				return xaeRaise("Malformed vector literal: improper argument list")
			} else {
				return true
			}
		} else if alEqual(hn, "quasiquote") {
			if (pairp(tl) && (alTail(tl) == nil)) {
				return xaePviQqWalk(alHead(tl), 0)
			} else {
				return xaeRaise("quasiquote expects 1 arg")
			}
		} else if alTruthy(xaePvBadOpHeadP(hn)) {
			return xaePvForbid(alStr(hd))
		} else if (alEqual(hn, "let") || alEqual(hn, "par-let") || alEqual(hn, "let*")) {
			if pairp(tl) {
				_a := xaePviLetBnds(alHead(tl))
				return xaePviList(alTail(tl))
			} else {
				return xaePviList(tl)
			}
		} else if alEqual(hn, "defmacro") {
			_n := func() any { if (pairp(tl) && symbolp(alHead(tl)) && alTruthy(xaePvBadBindP(alStr(alHead(tl)), nil))) { return xaePvForbid(alStr(alHead(tl))) }; return true }()
			if (pairp(tl) && pairp(alTail(tl))) {
				_p := xaePviMacParams(alHead(alTail(tl)))
				return xaePviList(alTail(alTail(tl)))
			} else {
				return xaePviList(func() any { if pairp(tl) { return alTail(tl) }; return tl }())
			}
		} else if (alEqual(hn, "def") ||
			alEqual(hn, "defun") ||
			alEqual(hn, "def-") ||
			alEqual(hn, "defun-local")) {
			fn := func() any { if pairp(tl) { return xaeDefHdrName(alHead(tl)) }; return nil }()
			_n := func() any { if ((!(fn == nil)) && alTruthy(xaePvBadBindP(alStr(fn), nil))) { return xaePvForbid(alStr(fn)) }; return true }()
			_tp := func() any { if (pairp(tl) && pairp(alHead(tl))) { return xaePvDeclList(alTail(alHead(tl))) }; return true }()
			if (pairp(tl) && pairp(alTail(tl))) {
				_p := xaePviDefParams(alHead(alTail(tl)))
				return xaePviList(alTail(alTail(tl)))
			} else {
				return xaePviList(func() any { if pairp(tl) { return alTail(tl) }; return tl }())
			}
		} else {
			return xaePviList(tl)
		}
	} else {
		return xaePviList(e)
	}
}

// Pre-macro internal-op scan for one top-level form, treating only top-level/module/progn `(type ...)` as declarations.
func xaePviTop(e any) any {
	if (pairp(e) && symbolp(alHead(e))) {
		hn := stringDowncase(alStr(alHead(e)))
		tl := alTail(e)
		if alEqual(hn, "type") {
			return xaePvDeclList(tl)
		} else if alEqual(hn, "progn") {
			return xaePviTopList(tl)
		} else if (alEqual(hn, "module") && pairp(tl)) {
			return xaePviTopList(alTail(tl))
		} else {
			return xaePviExpr(e)
		}
	} else {
		return xaePviExpr(e)
	}
}

// Runs the top-level pre-macro internal-op scan across a sequence of top-level forms.
func xaePviTopList(xs any) any {
	if pairp(xs) {
		_a := xaePviTop(alHead(xs))
		return xaePviTopList(alTail(xs))
	} else if (xs == nil) {
		return true
	} else {
		return xaePviExpr(xs)
	}
}

// Entry point running the pre-macro internal-op scan over a raw program before defmacro expansion.
func xaePviForms(forms any) any {
	return xaePviTopList(forms)
}

// Evaluates a sequence of top-level forms in order, threading genv and returning the final form's value.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeEvalFormsLoop(forms any, genv any, last any) (any, any) {
	if (forms == nil) {
		return last, genv
	} else {
		v, ng := xaeEval(alHead(forms), genv)
		return xaeEvalFormsLoop(alTail(forms), ng, v)
	}
}

// Adds one non-&rest parameter or binding symbol into a macro-shadowing lexical map.
func xaeMacBindOne(p any, lex any) any {
	s := func() any { if pairp(p) { return alHead(p) }; return p }()
	if (symbolp(s) && (!(s == nil)) && (!(alEq(s, alSym("&rest"))))) {
		return alPut(lex, stringDowncase(alStr(s)), true)
	} else {
		return lex
	}
}

// Adds a proper or dotted parameter list into a macro-shadowing lexical map.
func xaeMacBindPs(ps any, lex any) any {
	if (ps == nil) {
		return lex
	} else if pairp(ps) {
		return xaeMacBindPs(alTail(ps), xaeMacBindOne(alHead(ps), lex))
	} else {
		return xaeMacBindOne(ps, lex)
	}
}

// Fast-path check testing whether a program (including inside modules) defines any defmacro.
func xaeHasDefmacroP(forms any) any {
	if (!pairp(forms)) {
		return nil
	} else if (pairp(alHead(forms)) && symbolp(alHead(alHead(forms)))) {
		hn := stringDowncase(alStr(alHead(alHead(forms))))
		if alEqual(hn, "defmacro") {
			return true
		} else if (alEqual(hn, "module") && pairp(alTail(alHead(forms))) && pairp(alTail(alTail(alHead(forms))))) {
			return alOr(
				xaeHasDefmacroP(alTail(alTail(alHead(forms)))),
				func() any {
					return xaeHasDefmacroP(alTail(forms))
				},
			)
		} else {
			return xaeHasDefmacroP(alTail(forms))
		}
	} else {
		return xaeHasDefmacroP(alTail(forms))
	}
}

// Detects !cap annotations on defmacro bodies so impure macros can be rejected.
func xaeMacCapSpecP(x any) any {
	return alOr(
		xaeSymBangP(x),
		func() any {
			return alAnd(pairp(x), func() any { return xaeSymBangP(alHead(x)) })
		},
	)
}

// Checks whether a symbol carries the reserved __xam_ internal macro-expander prefix.
func xaeMacXamPfxP(s any) any {
	low := stringDowncase(s)
	return ((alLen(low) >= 6) && alEqual(alSub(low, 0, 6), "__xam_"))
}

// Lists special forms, contract/proof keywords, and reserved prefixes that cannot be named by defmacro.
func xaeMacReservedP(hn any) any {
	return (alEqual(hn, "nil") ||
		alEqual(hn, "t") ||
		alEqual(hn, "quote") ||
		alEqual(hn, "quasiquote") ||
		alEqual(hn, "unquote") ||
		alEqual(hn, "unquote-splicing") ||
		alEqual(hn, "if") ||
		alEqual(hn, "cond") ||
		alEqual(hn, "case") ||
		alEqual(hn, "match") ||
		alEqual(hn, "recv-match") ||
		alEqual(hn, "if-some") ||
		alEqual(hn, "when-some") ||
		alEqual(hn, "if-match") ||
		alEqual(hn, "when-match") ||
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
		alEqual(hn, "defmacro") ||
		alEqual(hn, "struct") ||
		alEqual(hn, "defstruct") ||
		alEqual(hn, "data") ||
		alEqual(hn, "newtype") ||
		alEqual(hn, "type") ||
		alEqual(hn, "trait") ||
		alEqual(hn, "impl") ||
		alEqual(hn, "pack-dyn") ||
		alEqual(hn, "module") ||
		alEqual(hn, "import") ||
		alEqual(hn, "export") ||
		alEqual(hn, "law") ||
		alEqual(hn, "bidi-law") ||
		alEqual(hn, "verify-theorem") ||
		alEqual(hn, "requires") ||
		alEqual(hn, "ensures") ||
		alEqual(hn, "decreases") ||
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
		((alLen(hn) >= 5) && alEqual(alSub(hn, 0, 5), "__xa_")) ||
		((alLen(hn) >= 6) && alEqual(alSub(hn, 0, 6), "__xam_")) ||
		((alLen(hn) >= 7) && alEqual(alSub(hn, 0, 7), "xa-std-")) ||
		((alLen(hn) >= 8) && alEqual(alSub(hn, 0, 8), "xa-pvec-")))
}

// Parses the numeric expansion id out of a __mg_<id>_... gensym name (bounded 61-bit fixnum), returning -1 if malformed or overflow.
func xaeMacMgidLoop(s string, i int64, n int64, acc int64) int64 {
	if (i >= n) {
		return -1
	} else {
		c := alAt(s, i)
		if (c == 95) {
			if (i > 5) {
				return acc
			} else {
				return -1
			}
		} else if ((c >= 48) && (c <= 57)) {
			d := alWrap((c - 48))
			if ((acc > 115292150460684697) || ((acc == 115292150460684697) && (d > 5))) {
				return -1
			} else {
				return xaeMacMgidLoop(s, alWrap((i + 1)), n, alWrap((alWrap((acc * 10)) + d)))
			}
		} else {
			return -1
		}
	}
}

// Collects all __mg_<id>_... gensym symbols passed into a macro via its arguments as legitimate pass-throughs.
func xaeMacMgCollect(stk []any, am XaeStrSet) XaeStrSet {
	if (stk == nil) {
		return am
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			s := stringDowncase(alStr(x))
			if ((alLen(s) >= 7) &&
				alEqual(alSub(s, 0, 5), "__mg_") &&
				(xaeMacMgidLoop(s, 5, alLen(s), 0) >= 0)) {
				return xaeMacMgCollect(rem, alPut(am, s, true))
			} else {
				return xaeMacMgCollect(rem, am)
			}
		} else if pairp(x) {
			return xaeMacMgCollect(alCons(alHead(x), alCons(alTail(x), rem)), am)
		} else if vecp(x) {
			return xaeMacMgCollect(xaePushVecWork(x, alWrap((alLen(x) - 1)), rem), am)
		} else {
			return xaeMacMgCollect(rem, am)
		}
	}
}

// Macro output may only contain gensym-prefixed (__mg_<id>_...) symbols that this expansion generated itself
// (id == its own expansion id) or that were handed to it in its arguments; anything else is a forged name.
// Inserts a list of allowed keys into a membership set map.
func xaeMacIdsPut[K any](ids []K, am map[K]bool) map[K]bool {
	if (ids == nil) {
		return am
	} else {
		return xaeMacIdsPut(alTail(ids), alPut(am, alHead(ids), true))
	}
}

// a name derived from a received/defined gensym: the full name followed by a suffix whose first character is not alphanumeric
func xaeMacDerivedP(s string, am XaeStrSet, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		c := alAt(s, i)
		return (!(((c >= 48) && (c <= 57)) || ((c >= 97) && (c <= 122)) || ((c >= 65) && (c <= 90))))
	}()) {
		if alHas(am, alSub(s, 0, i)) {
			return true
		} else {
			return xaeMacDerivedP(s, am, alWrap((i + 1)), n)
		}
	} else {
		return xaeMacDerivedP(s, am, alWrap((i + 1)), n)
	}
}

// Checks whether a lowercased symbol name already appears anywhere in a macro's call arguments (pass-through check).
func xaeMacSymInLoop(stk []any, target string) bool {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			if alEqual(stringDowncase(alStr(x)), target) {
				return true
			} else {
				return xaeMacSymInLoop(rem, target)
			}
		} else if pairp(x) {
			return xaeMacSymInLoop(alCons(alHead(x), alCons(alTail(x), rem)), target)
		} else if alTruthy(xaeRawStructP(x)) {
			return xaeMacSymInLoop(alCons(xaeRawStructInner(x), rem), target)
		} else if vecp(x) {
			return xaeMacSymInLoop(xaePushVecWork(x, alWrap((alLen(x) - 1)), rem), target)
		} else {
			return xaeMacSymInLoop(rem, target)
		}
	}
}

// Audits macro expansion output, rejecting emitted __xa_/__xam_ internals, another module's private symbols not passed
// in args, forged/colliding __mg_ gensyms and values with no source syntax; returns the gensym map.
func xaeMacChkOutLoop(stk []any, args any, mid any, am any, dids XaeStrList, gm map[string]any, privmap XaeStrMap, macOwn any) map[string]any {
	if (stk == nil) {
		return gm
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			s := stringDowncase(alStr(x))
			if (((alLen(s) >= 5) && alEqual(alSub(s, 0, 5), "__xa_")) ||
				((alLen(s) >= 6) && alEqual(alSub(s, 0, 6), "__xam_"))) {
				return xaeRaise(alCat("Macro output cannot emit internal symbol ", alStr(x)))
			} else if ((alLen(privmap) > 0) &&
				alTruthy(func() any {
					pm := alGet(privmap, s)
					return ((!(pm == nil)) &&
						((macOwn == nil) || (!(alEqual(pm, macOwn)))) &&
						(!(alTruthy(xaeMacSymInLoop([]any{args}, s)))))
				}())) {
				pm := alGet(privmap, s)
				return xaeRaise(alCat("Module error: symbol ", alSub(s, alWrap((alLen(pm) + 1)), alLen(s)), " is not exported by module ", pm))
			} else if ((alLen(s) >= 7) && alEqual(alSub(s, 0, 5), "__mg_")) {
				id := xaeMacMgidLoop(s, 5, alLen(s), 0)
				if (id < 0) {
					return xaeMacChkOutLoop(rem, args, mid, am, dids, gm, privmap, macOwn)
				} else if (id == mid) {
					return xaeMacChkOutLoop(rem, args, mid, am, dids, alPut(gm, s, mid), privmap, macOwn)
				} else {
					am2 := func() any { if numberp(am) { return xaeMacIdsPut(dids, xaeMacMgCollect([]any{args}, map[any]any{})) }; return am }()
					if alHas(am2, s) {
						return xaeMacChkOutLoop(rem, args, mid, am2, dids, gm, privmap, macOwn)
					} else if (alTruthy(xaeMacDerivedP(s, am2, 7, alLen(s))) &&
						alTruthy(func() any {
							ow := gm[s]
							return ((ow == nil) || alEqual(ow, mid))
						}())) {
						return xaeMacChkOutLoop(rem, args, mid, am2, dids, alPut(gm, s, mid), privmap, macOwn)
					} else {
						return xaeRaise(alCat("Macro output cannot emit reserved gensym symbol ", alStr(x)))
					}
				}
			} else {
				return xaeMacChkOutLoop(rem, args, mid, am, dids, gm, privmap, macOwn)
			}
		} else if pairp(x) {
			if (symbolp(alHead(x)) &&
				alTruthy(func() any {
					sh := stringDowncase(alStr(alHead(x)))
					return (alEqual(sh, "__xa_vec_lit") || (!(xaeShieldedBiAliasName(sh) == nil)))
				}())) {
				return xaeMacChkOutLoop(alCons(alTail(x), rem), args, mid, am, dids, gm, privmap, macOwn)
			} else {
				return xaeMacChkOutLoop(
					alCons(alHead(x), alCons(alTail(x), rem)),
					args,
					mid,
					am,
					dids,
					gm,
					privmap,
					macOwn,
				)
			}
		} else if alTruthy(xaeRawStructP(x)) {
			return xaeMacChkOutLoop(alCons(xaeRawStructInner(x), rem), args, mid, am, dids, gm, privmap, macOwn)
		} else if vecp(x) {
			return xaeMacChkOutLoop(
				xaePushVecWork(x, alWrap((alLen(x) - 1)), rem),
				args,
				mid,
				am,
				dids,
				gm,
				privmap,
				macOwn,
			)
		} else if ((x == nil) || numberp(x) || f64p(x) || stringp(x)) {
			return xaeMacChkOutLoop(rem, args, mid, am, dids, gm, privmap, macOwn)
		} else {
			return xaeRaise(alCat("Macro output cannot contain a value with no source syntax: ", func() any { if alTruthy(xaeFuturep(x)) { return "#<future>" }; return formatSexp(x) }()))
		}
	}
}

// Push each form of a proper or dotted list onto `stk` as `(in-progn . form)` for `xae-mac-chk-progn-defmacro`.
func xaeMacTagForms(xs any, inPg any, stk any) any {
	if pairp(xs) {
		return xaeMacTagForms(alTail(xs), inPg, alCons(alCons(inPg, alHead(xs)), stk))
	} else if (xs == nil) {
		return stk
	} else {
		return alCons(alCons(inPg, xs), stk)
	}
}

// Splices every proper `progn` nested in forms the macro expander walks, as the compiler's walker splices each progn
// it reaches (`__xam_tl`); only a top-level progn mentioning a macro of the current wave enters it (a user progn that
// mentions none stays one top-level expression, see `xae-chk-top-progn-decls`).
func xaeMacFlatProgns(xs any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else if (alEqual(xaeTopHead(alHead(xs)), "progn") && alTruthy(xaeProperListP(alHead(xs)))) {
		return xaeMacFlatProgns(append(alTail(alHead(xs)), alTail(xs)), acc)
	} else {
		return xaeMacFlatProgns(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Top-level-only declaration heads: one directly inside a top-level progn that is no macro-expansion container is
// compiled as a call of that unbound name (a top-level user function of the same name is called instead).
func xaePrognDeclHeadP(hn string, defs XaeStrSet) bool {
	return ((!(alHas(defs, hn))) &&
		(alEqual(hn, "def") ||
			alEqual(hn, "def-") ||
			alEqual(hn, "defun") ||
			alEqual(hn, "defun-local") ||
			alEqual(hn, "struct") ||
			alEqual(hn, "defstruct") ||
			alEqual(hn, "data") ||
			alEqual(hn, "type") ||
			alEqual(hn, "export") ||
			alEqual(hn, "extern-c") ||
			alEqual(hn, "export-c")))
}

// Names of the top-level definitions among `forms` (module-wrapped ones included), lowercased.
func xaeTopDefNames(forms any, acc XaeStrSet) XaeStrSet {
	if (!pairp(forms)) {
		return acc
	} else {
		f := xaeUnwrapModTop(alHead(forms))
		nm := func() any {
			if (alTruthy(xaeImplDefHeadP(func() any { if pairp(f) { return alHead(f) }; return nil }())) &&
				pairp(alTail(f))) {
				return xaeDefHdrName(alHead(alTail(f)))
			} else {
				return nil
			}
		}()
		return xaeTopDefNames(
			alTail(forms),
			func() any { if (symbolp(nm) && (!(nm == nil))) { return alPut(acc, stringDowncase(alStr(nm)), true) }; return acc }(),
		)
	}
}

// Rejects a declaration inside a user-written top-level or module-level `(progn ...)` left after macro expansion. The
// compiler splices a progn only when its macro expander walks it (it mentions a macro); any other progn is one
// top-level expression, so `(progn (def f () 1))` fails with `Unbound variable: def` instead of defining `f`.
func xaeChkTopPrognDecls(forms any, defs XaeStrSet) bool {
	if (!pairp(forms)) {
		return true
	} else {
		f := xaeUnwrapModTop(alHead(forms))
		if (alEqual(xaeTopHead(f), "progn") && alTruthy(xaeProperListP(f))) {
			xaeChkPrognBody(alTail(f), defs)
		} else {
			_ = true
		}
		return xaeChkTopPrognDecls(alTail(forms), defs)
	}
}

// Walks the elements of a non-spliced progn, nested progns included, for a top-level-only declaration head.
func xaeChkPrognBody(xs any, defs XaeStrSet) bool {
	if (!pairp(xs)) {
		return true
	} else {
		x := alHead(xs)
		hn := xaeTopHead(x)
		if (alEqual(hn, "progn") && alTruthy(xaeProperListP(x))) {
			return xaeChkPrognBody(append(alTail(x), alTail(xs)), defs)
		} else if alTruthy(xaePrognDeclHeadP(hn, defs)) {
			return xaeRaise(alCat("Unbound variable: ", hn))
		} else {
			return xaeChkPrognBody(alTail(xs), defs)
		}
	}
}

// Rejects a user `defmacro`, `trait`, or `impl` inside a top-level or module-level `(progn ...)` with the compiler's
// diagnostic (`xa-umac-chk-progn-defmacro-loop`); macro-emitted progns are spliced and collected later.
func xaeMacChkPrognDefmacro(stk any) any {
	if (!pairp(stk)) {
		return true
	} else {
		it := alHead(stk)
		f := alTail(it)
		rem := alTail(stk)
		if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alTruthy(alHead(it)) && alEqual(hn, "defmacro")) {
				return xaeRaise(alCat("defmacro must be a top-level form, not inside (progn ...): ", formatSexp(alHead(alTail(f)))))
			} else if (alTruthy(alHead(it)) && (alEqual(hn, "trait") || alEqual(hn, "impl"))) {
				return xaeRaise(alCat("Trait error: ", hn, " must be a top-level form, not inside (progn ...)"))
			} else if (alEqual(hn, "module") && pairp(alTail(alTail(f)))) {
				return xaeMacChkPrognDefmacro(xaeMacTagForms(alTail(alTail(f)), alHead(it), rem))
			} else if alEqual(hn, "progn") {
				return xaeMacChkPrognDefmacro(xaeMacTagForms(alTail(f), true, rem))
			} else {
				return xaeMacChkPrognDefmacro(rem)
			}
		} else {
			return xaeMacChkPrognDefmacro(rem)
		}
	}
}

// Verifies user source code contains no forbidden __xam_ internal macro symbols.
func xaeMacChkNoXam(stk any) any {
	if (stk == nil) {
		return true
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			if alTruthy(xaeMacXamPfxP(alStr(x))) {
				return xaeRaise(alCat("Forbidden internal macro symbol in user code: ", alStr(x)))
			} else {
				return xaeMacChkNoXam(rem)
			}
		} else if pairp(x) {
			return xaeMacChkNoXam(alCons(alHead(x), alCons(alTail(x), rem)))
		} else if vecp(x) {
			return xaeMacChkNoXam(xaePushVecWork(x, alWrap((alLen(x) - 1)), rem))
		} else {
			return xaeMacChkNoXam(rem)
		}
	}
}

// Parses defmacro fixed and &rest/dotted parameters, rejecting reserved, internal, and duplicate names.
func xaeMacParseParams(ps any, seen any, fixed any, mname any) any {
	if (ps == nil) {
		return alCons(reverse(fixed), nil)
	} else if symbolp(ps) {
		pn := stringDowncase(alStr(ps))
		if (alEqual(pn, "nil") ||
			alEqual(pn, "t") ||
			alEqual(pn, "&rest") ||
			alTruthy(xaeMacXamPfxP(pn)) ||
			alTruthy(xaePvBadBindP(pn, nil))) {
			return xaeRaise(alCat("Invalid defmacro rest parameter in ", mname))
		} else if alHas(seen, pn) {
			return xaeRaise(alCat("Duplicate defmacro parameter ", pn, " in ", mname))
		} else {
			return alCons(reverse(fixed), ps)
		}
	} else if pairp(ps) {
		p := alHead(ps)
		tl := alTail(ps)
		if ((symbolp(p) == nil) || (p == nil) || alEq(p, true)) {
			return xaeRaise(alCat("Invalid defmacro parameter in ", mname))
		} else {
			pn := stringDowncase(alStr(p))
			if alEqual(pn, "&rest") {
				if ((!pairp(tl)) ||
					(!(alTail(tl) == nil)) ||
					(!symbolp(alHead(tl))) ||
					(alHead(tl) == nil) ||
					alEq(alHead(tl), true)) {
					return xaeRaise(alCat("Malformed &rest parameter in defmacro ", mname))
				} else {
					rn := stringDowncase(alStr(alHead(tl)))
					if (alEqual(rn, "&rest") || alTruthy(xaeMacXamPfxP(rn)) || alTruthy(xaePvBadBindP(rn, nil))) {
						return xaeRaise(alCat("Invalid &rest parameter name in defmacro ", mname))
					} else if alHas(seen, rn) {
						return xaeRaise(alCat("Duplicate defmacro parameter ", rn, " in ", mname))
					} else {
						return alCons(reverse(fixed), alHead(tl))
					}
				}
			} else if (alTruthy(xaeMacXamPfxP(pn)) || alTruthy(xaePvBadBindP(pn, nil))) {
				return xaeRaise(alCat("Invalid defmacro parameter ", pn, " in ", mname))
			} else if alHas(seen, pn) {
				return xaeRaise(alCat("Duplicate defmacro parameter ", pn, " in ", mname))
			} else {
				return xaeMacParseParams(tl, alPut(seen, pn, true), alCons(p, fixed), mname)
			}
		}
	} else {
		return xaeRaise(alCat("Malformed parameter list in defmacro ", mname))
	}
}

// Rewrites auto-gensym foo# symbols inside quasiquoted vectors within a defmacro body.
func xaeMacRwGsVec(v any, i any, n any, depth any, acc any) any {
	if (i >= n) {
		return alApply(vec, reverse(acc))
	} else {
		return xaeMacRwGsVec(v, alWrap((i + 1)), n, depth, alCons(xaeMacRwGs(alAt(v, i), true, depth), acc))
	}
}

// Rewrites depth-0 quasiquoted foo# symbols into ,(sym (cat "__mg_" (str __xam_mid) "_foo")) hygiene forms.
func xaeMacRwGs(form any, inQq any, depth any) any {
	if symbolp(form) {
		if (alTruthy(inQq) && (depth == 0)) {
			st := alStr(form)
			n := alLen(st)
			if ((n >= 2) && (alAt(st, alWrap((n - 1))) == 35)) {
				return []any{
					alSym("unquote"),
					[]any{
						alSym("sym"),
						[]any{
							alSym("cat"),
							"__mg_",
							[]any{alSym("str"), alSym("__xam_mid")},
							alCat("_", alSub(st, 0, alWrap((n - 1)))),
						},
					},
				}
			} else {
				return form
			}
		} else {
			return form
		}
	} else if vecp(form) {
		if alTruthy(inQq) {
			return xaeMacRwGsVec(form, 0, alLen(form), depth, nil)
		} else {
			return form
		}
	} else if (!pairp(form)) {
		return form
	} else {
		hd := alHead(form)
		tl := alTail(form)
		if (!alTruthy(inQq)) {
			if (symbolp(hd) &&
				alTruthy(func() any {
					hn := stringDowncase(alStr(hd))
					return (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit"))
				}())) {
				return form
			} else if (symbolp(hd) &&
				alEqual(stringDowncase(alStr(hd)), "quasiquote") &&
				pairp(tl) &&
				(alTail(tl) == nil)) {
				return []any{hd, xaeMacRwGs(alHead(tl), true, 0)}
			} else {
				return alCons(xaeMacRwGs(hd, nil, 0), xaeMacRwGs(tl, nil, 0))
			}
		} else if (symbolp(hd) &&
			alTruthy(func() any {
				hn := stringDowncase(alStr(hd))
				return (alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing"))
			}()) &&
			pairp(tl) &&
			(alTail(tl) == nil)) {
			if (depth == 0) {
				return []any{hd, xaeMacRwGs(alHead(tl), nil, 0)}
			} else {
				return []any{hd, xaeMacRwGs(alHead(tl), true, alWrap((depth - 1)))}
			}
		} else if (symbolp(hd) &&
			alEqual(stringDowncase(alStr(hd)), "quasiquote") &&
			pairp(tl) &&
			(alTail(tl) == nil)) {
			return []any{hd, xaeMacRwGs(alHead(tl), true, alWrap((depth + 1)))}
		} else {
			return alCons(xaeMacRwGs(hd, true, depth), xaeMacRwGs(tl, true, depth))
		}
	}
}

// Parses the numeric expansion id from a __mg_<id>_... symbol (bounded 61-bit fixnum), returning -1 on overflow.
func xaeMacParseMgId(s string, i int64, n int64, acc int64) int64 {
	return xaeMacMgidLoop(s, i, n, acc)
}

// Collects all pre-existing __mg_<id>_... symbol names embedded in a defmacro's own definition body.
func xaeMacMgIds(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			s := stringDowncase(alStr(x))
			n := alLen(s)
			v := func() any { if ((n > 6) && alEqual(alSub(s, 0, 5), "__mg_")) { return xaeMacParseMgId(s, 5, n, 0) }; return -1 }()
			return xaeMacMgIds(rem, func() any { if (v >= 0) { return alCons(s, acc) }; return acc }())
		} else if pairp(x) {
			return xaeMacMgIds(alCons(alHead(x), alCons(alTail(x), rem)), acc)
		} else if vecp(x) {
			return xaeMacMgIds(xaePushVecWork(x, alWrap((alLen(x) - 1)), rem), acc)
		} else {
			return xaeMacMgIds(rem, acc)
		}
	}
}

// Finds the highest __mg_<id>_... expansion id already present in source so fresh gensym ids never collide.
func xaeMacMaxMg(stk any, best any) any {
	if (stk == nil) {
		return best
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			s := stringDowncase(alStr(x))
			n := alLen(s)
			if ((n > 6) && alEqual(alSub(s, 0, 5), "__mg_")) {
				v := xaeMacParseMgId(s, 5, n, 0)
				return xaeMacMaxMg(rem, func() any { if (v > best) { return v }; return best }())
			} else {
				return xaeMacMaxMg(rem, best)
			}
		} else if pairp(x) {
			return xaeMacMaxMg(alCons(alHead(x), alCons(alTail(x), rem)), best)
		} else if vecp(x) {
			return xaeMacMaxMg(xaePushVecWork(x, alWrap((alLen(x) - 1)), rem), best)
		} else {
			return xaeMacMaxMg(rem, best)
		}
	}
}

// Checks whether any depth-0 unquote hole inside a quasiquoted vector references a macro in mset.
func xaeMacUsesCodeQqVec(v any, i any, n any, depth any, mset any, lex any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaeMacUsesCodeQq(alAt(v, i), depth, mset, lex)) {
		return true
	} else {
		return xaeMacUsesCodeQqVec(v, alWrap((i + 1)), n, depth, mset, lex)
	}
}

// Walks a quasiquote template to detect unshadowed macro references inside evaluated unquote holes.
func xaeMacUsesCodeQq(form any, depth any, mset any, lex any) any {
	if vecp(form) {
		return xaeMacUsesCodeQqVec(form, 0, alLen(form), depth, mset, lex)
	} else if (!pairp(form)) {
		return nil
	} else {
		hd := alHead(form)
		tl := alTail(form)
		if (symbolp(hd) &&
			alTruthy(func() any {
				hn := stringDowncase(alStr(hd))
				return (alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing"))
			}()) &&
			pairp(tl) &&
			(alTail(tl) == nil)) {
			if (depth == 0) {
				return xaeMacUsesCode([]any{alCons(alHead(tl), lex)}, mset)
			} else {
				return xaeMacUsesCodeQq(alHead(tl), alWrap((depth - 1)), mset, lex)
			}
		} else if (symbolp(hd) &&
			alEqual(stringDowncase(alStr(hd)), "quasiquote") &&
			pairp(tl) &&
			(alTail(tl) == nil)) {
			return xaeMacUsesCodeQq(alHead(tl), alWrap((depth + 1)), mset, lex)
		} else {
			return alOr(
				xaeMacUsesCodeQq(hd, depth, mset, lex),
				func() any {
					return xaeMacUsesCodeQq(tl, depth, mset, lex)
				},
			)
		}
	}
}

// Pushes each sub-expression paired with the current lexical map onto the macro-usage search work stack.
func xaeMacPushLex(xs any, lex any, stk any) any {
	if (xs == nil) {
		return stk
	} else if pairp(xs) {
		return xaeMacPushLex(alTail(xs), lex, alCons(alCons(alHead(xs), lex), stk))
	} else {
		return alCons(alCons(xs, lex), stk)
	}
}

// Pushes let/let*/par-let initializers with appropriate shadowing maps onto the macro-usage work stack.
func xaeMacUsesLetBnds(bnds any, lex any, blex any, isStar any, stk any) any {
	if (!pairp(bnds)) {
		return alCons(stk, blex)
	} else {
		b := alHead(bnds)
		if (pairp(b) && pairp(alTail(b)) && (alTail(alTail(b)) == nil)) {
			return xaeMacUsesLetBnds(
				alTail(bnds),
				lex,
				xaeMacBindOne(alHead(b), blex),
				isStar,
				alCons(alCons(alHead(alTail(b)), func() any { if alTruthy(isStar) { return blex }; return lex }()), stk),
			)
		} else {
			nb := func() any { if pairp(b) { return xaeMacBindOne(alHead(b), blex) }; return xaeMacBindOne(b, blex) }()
			return xaeMacUsesLetBnds(alTail(bnds), lex, nb, isStar, stk)
		}
	}
}

// Pushes case clause bodies (skipping literal keys) onto the macro-usage work stack.
func xaeMacUsesCaseCls(cls any, lex any, stk any) any {
	if (!pairp(cls)) {
		return stk
	} else {
		cl := alHead(cls)
		return xaeMacUsesCaseCls(
			alTail(cls),
			lex,
			func() any { if pairp(cl) { return xaeMacPushLex(alTail(cl), lex, stk) }; return stk }(),
		)
	}
}

// Pushes match/recv-match arm bodies (and :after timeouts) with pattern-bound shadowing onto the work stack.
func xaeMacUsesMatchCls(cls any, isrecv any, lex any, stk any) any {
	if (!pairp(cls)) {
		return stk
	} else {
		cl := alHead(cls)
		if (!pairp(cl)) {
			return xaeMacUsesMatchCls(alTail(cls), isrecv, lex, stk)
		} else {
			pat := alHead(cl)
			crem := alTail(cl)
			if (alTruthy(isrecv) &&
				pairp(pat) &&
				symbolp(alHead(pat)) &&
				alEqual(stringDowncase(alStr(alHead(pat))), ":after") &&
				pairp(alTail(pat))) {
				return xaeMacUsesMatchCls(
					alTail(cls),
					isrecv,
					lex,
					alCons(alCons(alHead(alTail(pat)), lex), xaeMacPushLex(crem, lex, stk)),
				)
			} else {
				nlex := xaeMacClausePatLex(pat, lex)
				s0 := xaeT18MacUsesPatDflts(pat, lex, stk)
				return xaeMacUsesMatchCls(alTail(cls), isrecv, lex, xaeMacPushLex(crem, nlex, s0))
			}
		}
	}
}

// Scope-aware check testing whether an AST contains any unshadowed reference to a macro in mset.
func xaeMacUsesCode(stk any, mset any) any {
	if (stk == nil) {
		return nil
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		x := alHead(it)
		lex := alTail(it)
		if symbolp(x) {
			sn := stringDowncase(alStr(x))
			if (alHas(mset, sn) && (!(alHas(lex, sn)))) {
				return true
			} else {
				return xaeMacUsesCode(rem, mset)
			}
		} else if (!pairp(x)) {
			return xaeMacUsesCode(rem, mset)
		} else if (!symbolp(alHead(x))) {
			return xaeMacUsesCode(xaeMacPushLex(x, lex, rem), mset)
		} else {
			hd := alHead(x)
			tl := alTail(x)
			hn := stringDowncase(alStr(alHead(x)))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xaeMacUsesCode(rem, mset)
			} else if (alEqual(hn, "quasiquote") && pairp(tl) && (alTail(tl) == nil)) {
				if alTruthy(xaeMacUsesCodeQq(alHead(tl), 0, mset, lex)) {
					return true
				} else {
					return xaeMacUsesCode(rem, mset)
				}
			} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) && pairp(tl)) {
				pr := xaeMacUsesLetBnds(alHead(tl), lex, lex, alEqual(hn, "let*"), rem)
				return xaeMacUsesCode(xaeMacPushLex(alTail(tl), alTail(pr), alHead(pr)), mset)
			} else if ((alEqual(hn, "mv-let") || alEqual(hn, "bind")) && pairp(tl) && pairp(alTail(tl))) {
				nlex := xaeMacBindPs(alHead(tl), lex)
				return xaeMacUsesCode(
					alCons(alCons(alHead(alTail(tl)), lex), xaeMacPushLex(alTail(alTail(tl)), nlex, rem)),
					mset,
				)
			} else if (alEqual(hn, "lambda") && pairp(tl)) {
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
				return xaeMacUsesCode(xaeMacPushLex(body, xaeMacBindPs(alHead(tl), lex), rem), mset)
			} else if (alEqual(hn, "case") && pairp(tl)) {
				return xaeMacUsesCode(alCons(alCons(alHead(tl), lex), xaeMacUsesCaseCls(alTail(tl), lex, rem)), mset)
			} else if (alEqual(hn, "match") && pairp(tl)) {
				return xaeMacUsesCode(
					alCons(alCons(alHead(tl), lex), xaeMacUsesMatchCls(alTail(tl), nil, lex, rem)),
					mset,
				)
			} else if alEqual(hn, "recv-match") {
				return xaeMacUsesCode(xaeMacUsesMatchCls(tl, true, lex, rem), mset)
			} else if ((alEqual(hn, "if-some") || alEqual(hn, "when-some")) && pairp(tl)) {
				return xaeMacUsesCode(xaeT18MacUsesSome(hn, tl, lex, rem), mset)
			} else if ((alEqual(hn, "if-match") || alEqual(hn, "when-match")) &&
				pairp(tl) &&
				pairp(alTail(tl)) &&
				pairp(alTail(alTail(tl)))) {
				return xaeMacUsesCode(xaeT18MacUsesIfmatch(hn, tl, lex, rem), mset)
			} else {
				return xaeMacUsesCode(alCons(alCons(hd, lex), xaeMacPushLex(tl, lex, rem)), mset)
			}
		}
	}
}

// Fast syntactic pre-check testing whether any symbol in an AST matches a registered macro name.
func xaeMacUsesAny(stk []any, mset XaeStrSet) bool {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			if alHas(mset, stringDowncase(alStr(x))) {
				return true
			} else {
				return xaeMacUsesAny(rem, mset)
			}
		} else if pairp(x) {
			return xaeMacUsesAny(alCons(alHead(x), alCons(alTail(x), rem)), mset)
		} else if vecp(x) {
			return xaeMacUsesAny(xaePushVecWork(x, alWrap((alLen(x) - 1)), rem), mset)
		} else {
			return xaeMacUsesAny(rem, mset)
		}
	}
}

// Pre-scans top-level defmacro forms to validate names, purity, uniqueness, and parameters before expansion.
func xaeMacCollectSet(forms []any, acc XaeStrSet) XaeStrSet {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && alEqual(stringDowncase(alStr(alHead(f))), "defmacro")) {
			if ((!alTruthy(xaeProperListP(f))) ||
				(xaeProperListLenLoop(f, 0) < 4) ||
				(!symbolp(alHead(alTail(f))))) {
				return xaeRaise("Malformed defmacro")
			} else {
				mn := stringDowncase(alStr(alHead(alTail(f))))
				body := alTail(alTail(alTail(f)))
				if alTruthy(xaeMacReservedP(mn)) {
					return xaeRaise(alCat("Cannot define defmacro with reserved name: ", mn))
				} else if alHas(acc, mn) {
					return xaeRaise(alCat("Duplicate defmacro: ", mn))
				} else if (pairp(alTail(body)) && alTruthy(xaeMacCapSpecP(alHead(body)))) {
					return xaeRaise(alCat("defmacro must be pure; capability annotations are not allowed on ", mn))
				} else {
					_p := xaeMacParseParams(nth(2, f), map[any]any{}, nil, mn)
					return xaeMacCollectSet(alTail(forms), alPut(acc, mn, true))
				}
			}
		} else {
			return xaeMacCollectSet(alTail(forms), acc)
		}
	}
}

// Binds macro call arguments to fixed parameters and an optional &rest parameter, raising on arity mismatch.
func xaeMacBindArgs(fixed any, restSym any, args any, lenv any, mname any) any {
	if (fixed == nil) {
		if (restSym == nil) {
			if (args == nil) {
				return lenv
			} else {
				return xaeRaise(alCat("Macro ", mname, " arity mismatch"))
			}
		} else {
			return alCons(alCons(restSym, args), lenv)
		}
	} else if (!pairp(args)) {
		return xaeRaise(alCat("Macro ", mname, " expects more arguments"))
	} else {
		return xaeMacBindArgs(
			alTail(fixed),
			restSym,
			alTail(args),
			alCons(alCons(alHead(fixed), alHead(args)), lenv),
			mname,
		)
	}
}

// Executes one defmacro invocation in the sandboxed macro env with a fresh __xam_mid and audits its output against gm.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeMacApply(mrec any, args any, mid any, menv any, gm any) (any, any) {
	mname := alAt(mrec, 0)
	fixed := alAt(mrec, 1)
	restSym := alAt(mrec, 2)
	body := alAt(mrec, 3)
	lenv0 := []any{alCons(alSym("__xam_mid"), mid)}
	nargs := xaeProperListLenLoop(args, 0)
	nfix := xaeProperListLenLoop(fixed, 0)
	_arity := func() any {
		if (nargs < 0) {
			return true
		} else if ((restSym == nil) && (!(nargs == nfix))) {
			return xaeRaise(alCat("Macro ", mname, " expects ", alStr(nfix), " arg(s)"))
		} else if ((!(restSym == nil)) && (nargs < nfix)) {
			return xaeRaise(alCat("Macro ", mname, " expects at least ", alStr(nfix), " arg(s)"))
		} else {
			return true
		}
	}()
	lenv := xaeMacBindArgs(fixed, restSym, args, lenv0, mname)
	res, _ := xaeEvalNt(body, lenv, menv)
	gm2 := xaeMacChkOutLoop(
		[]any{res},
		args,
		mid,
		0,
		alVecGetOr(mrec, 4, nil),
		gm,
		alVecGetOr(mrec, 5, map[any]any{}),
		alVecGetOr(mrec, 6, nil),
	)
	return res, gm2
}

// Macro-expands a list of expressions left-to-right, preserving any improper tail for downstream validation.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeMacExpList(xs any, mmap any, lex any, mid any, tot any, menv any, acc any) (any, any, any) {
	if (!pairp(xs)) {
		return xaeRevAppendTail(acc, xs), mid, tot
	} else {
		v, m1, t1 := xaeMacExpExpr(alHead(xs), mmap, lex, 0, mid, tot, menv)
		return xaeMacExpList(alTail(xs), mmap, lex, m1, t1, menv, alCons(v, acc))
	}
}

// Macro-expands unquote holes inside a quasiquoted vector literal.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeMacExpQqVec(v any, i any, n any, depth any, mmap any, lex any, mid any, tot any, menv any, acc any) (any, any, any) {
	if (i >= n) {
		return alApply(vec, reverse(acc)), mid, tot
	} else {
		ev, m1, t1 := xaeMacExpQq(alAt(v, i), depth, mmap, lex, mid, tot, menv)
		return xaeMacExpQqVec(v, alWrap((i + 1)), n, depth, mmap, lex, m1, t1, menv, alCons(ev, acc))
	}
}

// Macro-expands only depth-0 unquote/unquote-splicing holes inside quasiquote templates.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeMacExpQq(form any, depth any, mmap any, lex any, mid any, tot any, menv any) any {
	if vecp(form) {
		return xaeMacExpQqVec(form, 0, alLen(form), depth, mmap, lex, mid, tot, menv, nil)
	} else if (!pairp(form)) {
		return alValues(form, mid, tot)
	} else {
		hd := alHead(form)
		tl := alTail(form)
		if (symbolp(hd) &&
			alTruthy(func() any {
				hn := stringDowncase(alStr(hd))
				return (alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing"))
			}()) &&
			pairp(tl) &&
			(alTail(tl) == nil)) {
			if (depth == 0) {
				v, m1, t1 := xaeMacExpExpr(alHead(tl), mmap, lex, 0, mid, tot, menv)
				return alValues([]any{hd, v}, m1, t1)
			} else {
				v, m1, t1 := xaeMacExpQq(alHead(tl), alWrap((depth - 1)), mmap, lex, mid, tot, menv)
				return alValues([]any{hd, v}, m1, t1)
			}
		} else if (symbolp(hd) &&
			alEqual(stringDowncase(alStr(hd)), "quasiquote") &&
			pairp(tl) &&
			(alTail(tl) == nil)) {
			v, m1, t1 := xaeMacExpQq(alHead(tl), alWrap((depth + 1)), mmap, lex, mid, tot, menv)
			return alValues([]any{hd, v}, m1, t1)
		} else {
			a, m1, t1 := xaeMacExpQq(hd, depth, mmap, lex, mid, tot, menv)
			d, m2, t2 := xaeMacExpQq(tl, depth, mmap, lex, m1, t1, menv)
			return alValues(alCons(a, d), m2, t2)
		}
	}
}

// Macro-expands let/let*/par-let initializers while tracking shadowing and preserving any improper tail for validation.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeMacExpLetBnds(bnds any, mmap any, lex any, blex any, isStar any, mid any, tot any, menv any, acc any) (any, any, any, any) {
	if (!pairp(bnds)) {
		return xaeRevAppendTail(acc, bnds), blex, mid, tot
	} else {
		b := alHead(bnds)
		if (pairp(b) && pairp(alTail(b)) && (alTail(alTail(b)) == nil)) {
			v, m1, t1 := xaeMacExpExpr(
	alHead(alTail(b)),
	mmap,
	func() any { if alTruthy(isStar) { return blex }; return lex }(),
	0,
	mid,
	tot,
	menv,
)
			return xaeMacExpLetBnds(
				alTail(bnds),
				mmap,
				lex,
				xaeMacBindOne(alHead(b), blex),
				isStar,
				m1,
				t1,
				menv,
				alCons([]any{alHead(b), v}, acc),
			)
		} else if (pairp(b) && (alTail(b) == nil)) {
			return xaeMacExpLetBnds(
				alTail(bnds),
				mmap,
				lex,
				xaeMacBindOne(alHead(b), blex),
				isStar,
				mid,
				tot,
				menv,
				alCons(b, acc),
			)
		} else if symbolp(b) {
			return xaeMacExpLetBnds(
				alTail(bnds),
				mmap,
				lex,
				xaeMacBindOne(b, blex),
				isStar,
				mid,
				tot,
				menv,
				alCons(b, acc),
			)
		} else {
			return xaeMacExpLetBnds(alTail(bnds), mmap, lex, blex, isStar, mid, tot, menv, alCons(b, acc))
		}
	}
}

// Macro-expands test and body forms across all clauses of a cond expression, preserving any improper tail.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeMacExpCond(cls any, mmap any, lex any, mid any, tot any, menv any, acc any) (any, any, any) {
	if (!pairp(cls)) {
		return xaeRevAppendTail(acc, cls), mid, tot
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			ncl, m1, t1 := xaeMacExpList(cl, mmap, lex, mid, tot, menv, nil)
			return xaeMacExpCond(alTail(cls), mmap, lex, m1, t1, menv, alCons(ncl, acc))
		} else {
			return xaeMacExpCond(alTail(cls), mmap, lex, mid, tot, menv, alCons(cl, acc))
		}
	}
}

// Macro-expands body expressions of case clauses while leaving datum keys unexpanded and preserving improper tails.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeMacExpCase(cls any, mmap any, lex any, mid any, tot any, menv any, acc any) (any, any, any) {
	if (!pairp(cls)) {
		return xaeRevAppendTail(acc, cls), mid, tot
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			nb, m1, t1 := xaeMacExpList(alTail(cl), mmap, lex, mid, tot, menv, nil)
			return xaeMacExpCase(alTail(cls), mmap, lex, m1, t1, menv, alCons(alCons(alHead(cl), nb), acc))
		} else {
			return xaeMacExpCase(alTail(cls), mmap, lex, mid, tot, menv, alCons(cl, acc))
		}
	}
}

// Pushes all elements (and dotted tail) of a pattern list onto the pattern-binder extraction stack.
func xaeMacPushAny(xs any, stk any) any {
	if (xs == nil) {
		return stk
	} else if pairp(xs) {
		return xaeMacPushAny(alTail(xs), alCons(alHead(xs), stk))
	} else {
		return alCons(xs, stk)
	}
}

// Extracts pattern-bound variable names into the lexical map so macro calls shadowed by match vars are skipped; a
// nested `else` binds like any name (a bare top-level `else` head is handled by `xae-mac-clause-pat-lex`).
func xaeMacPatLex(stk any, lex any) any {
	if (stk == nil) {
		return lex
	} else {
		p := alHead(stk)
		rem := alTail(stk)
		if ((p == nil) || alEq(p, true) || numberp(p) || stringp(p)) {
			return xaeMacPatLex(rem, lex)
		} else if symbolp(p) {
			s := stringDowncase(alStr(p))
			if alEqual(s, "_") {
				return xaeMacPatLex(rem, lex)
			} else {
				return xaeMacPatLex(rem, alPut(lex, s, true))
			}
		} else if pairp(p) {
			if (symbolp(alHead(p)) &&
				(alEq(alHead(p), alSym("quote")) || alEq(alHead(p), alSym("__xa_vec_lit")))) {
				return xaeMacPatLex(rem, lex)
			} else if alTruthy(xaeT18TyPatP(p)) {
				return xaeMacPatLex(
					func() any { if pairp(alTail(p)) { return alCons(alHead(alTail(p)), rem) }; return rem }(),
					lex,
				)
			} else if alTruthy(xaeT18RecPatP(p)) {
				it := xaeT18RecExtractItems(alTail(p), nil, nil)
				return xaeMacPatLex(xaeMacPushAny(alTail(it), rem), xaeT18AddBindersSet(alHead(it), lex))
			} else {
				return xaeMacPatLex(xaeMacPushAny(alTail(p), rem), lex)
			}
		} else {
			return xaeMacPatLex(rem, lex)
		}
	}
}

// Shadowing scope of one clause pattern: a bare top-level `else` catch-all binds nothing, mirroring the compiler.
func xaeMacClausePatLex(pat any, lex any) any {
	if (symbolp(pat) && (!(pat == nil)) && alEqual(stringDowncase(alStr(pat)), "else")) {
		return lex
	} else {
		return xaeMacPatLex([]any{pat}, lex)
	}
}

// Macro-expands match/recv-match guards, bodies, and :after timeouts under per-arm scopes, preserving improper tails.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeMacExpMatch(cls any, isrecv any, mmap any, lex any, mid any, tot any, menv any, acc any) (any, any, any) {
	if (!pairp(cls)) {
		return xaeRevAppendTail(acc, cls), mid, tot
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && pairp(alTail(cl)))) {
			return xaeMacExpMatch(alTail(cls), isrecv, mmap, lex, mid, tot, menv, alCons(cl, acc))
		} else {
			pat := alHead(cl)
			crem := alTail(cl)
			if (alTruthy(isrecv) &&
				pairp(pat) &&
				symbolp(alHead(pat)) &&
				alEqual(stringDowncase(alStr(alHead(pat))), ":after") &&
				pairp(alTail(pat))) {
				nt, m1, t1 := xaeMacExpExpr(alHead(alTail(pat)), mmap, lex, 0, mid, tot, menv)
				nb, m2, t2 := xaeMacExpList(crem, mmap, lex, m1, t1, menv, nil)
				return xaeMacExpMatch(
					alTail(cls),
					isrecv,
					mmap,
					lex,
					m2,
					t2,
					menv,
					alCons(alCons([]any{alHead(pat), nt}, nb), acc),
				)
			} else {
				npat, m0, t0 := xaeT18MacExpPat(pat, mmap, lex, mid, tot, menv)
				nlex := xaeMacClausePatLex(npat, lex)
				if (symbolp(alHead(crem)) &&
					alEqual(stringDowncase(alStr(alHead(crem))), ":when") &&
					pairp(alTail(crem)) &&
					pairp(alTail(alTail(crem)))) {
					ng, m1, t1 := xaeMacExpExpr(alHead(alTail(crem)), mmap, nlex, 0, m0, t0, menv)
					nb, m2, t2 := xaeMacExpList(alTail(alTail(crem)), mmap, nlex, m1, t1, menv, nil)
					return xaeMacExpMatch(
						alTail(cls),
						isrecv,
						mmap,
						lex,
						m2,
						t2,
						menv,
						alCons(alCons(npat, alCons(alHead(crem), alCons(ng, nb))), acc),
					)
				} else {
					nb, m1, t1 := xaeMacExpList(crem, mmap, nlex, m0, t0, menv, nil)
					return xaeMacExpMatch(alTail(cls), isrecv, mmap, lex, m1, t1, menv, alCons(alCons(npat, nb), acc))
				}
			}
		}
	}
}

// Macro-expands ->> pipeline steps, preserving any improper tail for downstream validation.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeMacExpTsteps(sts any, mmap any, lex any, mid any, tot any, menv any, acc any) (any, any, any) {
	if (!pairp(sts)) {
		return xaeRevAppendTail(acc, sts), mid, tot
	} else {
		st := alHead(sts)
		if (pairp(st) && symbolp(alHead(st))) {
			na, m1, t1 := xaeMacExpList(alTail(st), mmap, lex, mid, tot, menv, nil)
			return xaeMacExpTsteps(alTail(sts), mmap, lex, m1, t1, menv, alCons(alCons(alHead(st), na), acc))
		} else if (pairp(st) && pairp(alHead(st)) && alTruthy(xaeProperListP(st))) {
			ns, m1, t1 := xaeMacExpList(st, mmap, lex, mid, tot, menv, nil)
			return xaeMacExpTsteps(alTail(sts), mmap, lex, m1, t1, menv, alCons(ns, acc))
		} else {
			return xaeMacExpTsteps(alTail(sts), mmap, lex, mid, tot, menv, alCons(st, acc))
		}
	}
}

// Core recursive macro expander enforcing lexical shadowing, depth limit (256), and total count limit (200,000).
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeMacExpExpr(expr any, mmap any, lex any, step any, mid any, tot any, menv any) any {
	if (!pairp(expr)) {
		return alValues(expr, mid, tot)
	} else if ((step == 0) && (!(alTruthy(xaeMacUsesAny([]any{expr}, mmap))))) {
		return alValues(expr, mid, tot)
	} else if (!alTruthy(xaeProperListP(expr))) {
		if (symbolp(alHead(expr)) &&
			alTruthy(func() any {
				hn := stringDowncase(alStr(alHead(expr)))
				return (alHas(mmap, hn) && (!(alHas(lex, hn))))
			}())) {
			return xaeRaise(alCat("Malformed macro call: improper argument list in ", alStr(alHead(expr))))
		} else {
			return alValues(expr, mid, tot)
		}
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (!symbolp(hd)) {
			return xaeMacExpList(expr, mmap, lex, mid, tot, menv, nil)
		} else {
			hn := stringDowncase(alStr(hd))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return alValues(expr, mid, tot)
			} else if (alEqual(hn, "quasiquote") && pairp(args) && (alTail(args) == nil)) {
				v, m1, t1 := xaeMacExpQq(alHead(args), 0, mmap, lex, mid, tot, menv)
				return alValues([]any{hd, v}, m1, t1)
			} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) && pairp(args)) {
				nb, blex, m1, t1 := xaeMacExpLetBnds(alHead(args), mmap, lex, lex, alEqual(hn, "let*"), mid, tot, menv, nil)
				nbody, m2, t2 := xaeMacExpList(alTail(args), mmap, blex, m1, t1, menv, nil)
				return alValues(alCons(hd, alCons(nb, nbody)), m2, t2)
			} else if ((alEqual(hn, "bind") || alEqual(hn, "mv-let")) && pairp(args) && pairp(alTail(args))) {
				np, m1, t1 := xaeMacExpExpr(alHead(alTail(args)), mmap, lex, 0, mid, tot, menv)
				nbody, m2, t2 := xaeMacExpList(alTail(alTail(args)), mmap, xaeMacBindPs(alHead(args), lex), m1, t1, menv, nil)
				return alValues(alCons(hd, alCons(alHead(args), alCons(np, nbody))), m2, t2)
			} else if (alEqual(hn, "lambda") && pairp(args)) {
				after := alTail(args)
				hasret := (pairp(after) &&
					symbolp(alHead(after)) &&
					alEqual(stringDowncase(alStr(alHead(after))), "->") &&
					pairp(alTail(after)))
				nlex := xaeMacBindPs(alHead(args), lex)
				if alTruthy(hasret) {
					nbody, m1, t1 := xaeMacExpList(alTail(alTail(after)), mmap, nlex, mid, tot, menv, nil)
					return alValues(alCons(hd, alCons(alHead(args), alCons(alHead(after), alCons(alHead(alTail(after)), nbody)))), m1, t1)
				} else {
					nbody, m1, t1 := xaeMacExpList(after, mmap, nlex, mid, tot, menv, nil)
					return alValues(alCons(hd, alCons(alHead(args), nbody)), m1, t1)
				}
			} else if alEqual(hn, "cond") {
				ncls, m1, t1 := xaeMacExpCond(args, mmap, lex, mid, tot, menv, nil)
				return alValues(alCons(hd, ncls), m1, t1)
			} else if (alEqual(hn, "case") && pairp(args)) {
				nk, m1, t1 := xaeMacExpExpr(alHead(args), mmap, lex, 0, mid, tot, menv)
				ncls, m2, t2 := xaeMacExpCase(alTail(args), mmap, lex, m1, t1, menv, nil)
				return alValues(alCons(hd, alCons(nk, ncls)), m2, t2)
			} else if (alEqual(hn, "match") && pairp(args)) {
				ns, m1, t1 := xaeMacExpExpr(alHead(args), mmap, lex, 0, mid, tot, menv)
				ncls, m2, t2 := xaeMacExpMatch(alTail(args), nil, mmap, lex, m1, t1, menv, nil)
				return alValues(alCons(hd, alCons(ns, ncls)), m2, t2)
			} else if alEqual(hn, "recv-match") {
				ncls, m1, t1 := xaeMacExpMatch(args, true, mmap, lex, mid, tot, menv, nil)
				return alValues(alCons(hd, ncls), m1, t1)
			} else if ((alEqual(hn, "if-some") || alEqual(hn, "when-some")) && pairp(args)) {
				return xaeT18MacExpSome(hd, hn, args, mmap, lex, mid, tot, menv)
			} else if ((alEqual(hn, "if-match") || alEqual(hn, "when-match")) &&
				pairp(args) &&
				pairp(alTail(args)) &&
				pairp(alTail(alTail(args)))) {
				return xaeT18MacExpIfmatch(hd, hn, args, mmap, lex, mid, tot, menv)
			} else if (alEqual(hn, "->>") && pairp(args)) {
				nf, m1, t1 := xaeMacExpExpr(alHead(args), mmap, lex, 0, mid, tot, menv)
				nsts, m2, t2 := xaeMacExpTsteps(alTail(args), mmap, lex, m1, t1, menv, nil)
				return alValues(alCons(hd, alCons(nf, nsts)), m2, t2)
			} else if (alHas(mmap, hn) && (!(alHas(lex, hn)))) {
				if (step >= 256) {
					return xaeRaise(alCat("Macro expansion depth limit exceeded in ", hn))
				} else if (alHead(tot) >= 200000) {
					return xaeRaise("Macro expansion count limit exceeded")
				} else {
					ex, gm2 := xaeMacApply(alGet(mmap, hn), args, mid, menv, alTail(tot))
					return xaeMacExpExpr(
						xaeMresOut(ex, alGet(mmap, hn), lex),
						mmap,
						lex,
						alWrap((step + 1)),
						(mid + 1),
						alCons(alWrap((alHead(tot) + 1)), gm2),
						menv,
					)
				}
			} else {
				na, m1, t1 := xaeMacExpList(args, mmap, lex, mid, tot, menv, nil)
				return alValues(alCons(hd, na), m1, t1)
			}
		}
	}
}

// Repeatedly expands a top-level macro call until its head is no longer a macro, enforcing depth/count limits; each
// output of a macro of the module the call sits in resolves against `lex` (xae-mres-out).
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeMacExpTopMac(f any, mmap any, step any, mid any, tot any, menv any, lex any) (any, any, any) {
	if (pairp(f) && symbolp(alHead(f)) && alHas(mmap, stringDowncase(alStr(alHead(f))))) {
		hn := stringDowncase(alStr(alHead(f)))
		if (!alTruthy(xaeProperListP(f))) {
			return xaeRaise(alCat("Malformed macro call in ", hn))
		} else if (step >= 256) {
			return xaeRaise(alCat("Macro expansion depth limit exceeded in ", hn))
		} else if (alHead(tot) >= 200000) {
			return xaeRaise("Macro expansion count limit exceeded")
		} else {
			ex, gm2 := xaeMacApply(alGet(mmap, hn), alTail(f), mid, menv, alTail(tot))
			return xaeMacExpTopMac(
				xaeMresOut(ex, alGet(mmap, hn), lex),
				mmap,
				alWrap((step + 1)),
				(mid + 1),
				alCons(alWrap((alHead(tot) + 1)), gm2),
				menv,
				lex,
			)
		}
	} else {
		return f, mid, tot
	}
}

// Macro-expands inline refinement predicates on typed (name type pred) parameters.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeMacExpParams(ps any, mmap any, lex any, mid any, tot any, menv any, acc any) (any, any, any) {
	if (!pairp(ps)) {
		return reverse(acc), mid, tot
	} else {
		p := alHead(ps)
		if (pairp(p) && (xaeProperListLenLoop(p, 0) == 3)) {
			np, m1, t1 := xaeMacExpExpr(nth(2, p), mmap, lex, 0, mid, tot, menv)
			return xaeMacExpParams(
				alTail(ps),
				mmap,
				lex,
				m1,
				t1,
				menv,
				alCons([]any{alHead(p), alHead(alTail(p)), np}, acc),
			)
		} else {
			return xaeMacExpParams(alTail(ps), mmap, lex, mid, tot, menv, alCons(p, acc))
		}
	}
}

// Re-wraps macro-expanded forms emitted inside a module body with __xa_mod_top ownership tags.
func xaeMacWrapMtopOnto(own any, xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaeMacWrapMtopOnto(own, alTail(xs), alCons([]any{alSym("__xa_mod_top"), own, alHead(xs)}, acc))
	}
}

// Checks whether a 2-element return-type form (t0 p0) carries a refinement predicate eligible for macro expansion rather than a compound type constructor.
func xaeMacRetRefinementP(rawret any) bool {
	if (pairp(rawret) && (xaeProperListLenLoop(rawret, 0) == 2) && pairp(alHead(alTail(rawret)))) {
		t0 := alHead(rawret)
		p0 := alHead(alTail(rawret))
		if (symbolp(t0) && (!(t0 == nil))) {
			ts := stringDowncase(alStr(t0))
			if (alEqual(ts, "values") ||
				alEqual(ts, "fn") ||
				alEqual(ts, "function") ||
				alEqual(ts, "struct") ||
				alEqual(ts, "?") ||
				alEqual(ts, "tuple")) {
				return nil
			} else if (alEqual(ts, "list") ||
				alEqual(ts, "vec") ||
				alEqual(ts, "pvec") ||
				alEqual(ts, "!vec") ||
				alEqual(ts, "map") ||
				alEqual(ts, "!map") ||
				alEqual(ts, "pair") ||
				alEqual(ts, "future")) {
				return (alTruthy(xaeRetMentionsResultP(p0)) || alTruthy(xaeRetPredHeadP(p0)))
			} else {
				return true
			}
		} else {
			return true
		}
	} else {
		panic("non-exhaustive")
	}
}

// Expands user macros inside every `def` member of an impl block (its parameters, return refinement and body),
// leaving any other member for the impl validation to reject, as the compiler expands an impl method once Pass A
// has lowered it to an ordinary definition.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeMacExpImplMembers(ms any, mmap any, mid any, tot any, menv any, acc any, own any, cmap any) (any, any, any) {
	if (!pairp(ms)) {
		return reverse(acc), mid, tot
	} else {
		m := alHead(ms)
		if (pairp(m) && alTruthy(xaeImplDefHeadP(alHead(m)))) {
			out, m1, t1 := xaeMacExpTopLoop([]any{m}, mmap, mid, tot, menv, nil, own, cmap)
			return xaeMacExpImplMembers(alTail(ms), mmap, m1, t1, menv, xaeRevAppend(out, acc), own, cmap)
		} else {
			return xaeMacExpImplMembers(alTail(ms), mmap, mid, tot, menv, alCons(m, acc), own, cmap)
		}
	}
}

// Expands top-level forms (splicing progn outputs, rejecting emitted modules and imports, and expanding defs/laws).
// `own` names the module whose `__xa_mod_top` form is being expanded (nil elsewhere) and `cmap` is the wave's
// resolution candidate map (xae-mres-cands): together they seed the module context of each definition and expression.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeMacExpTopLoop(todo any, mmap any, mid any, tot any, menv any, acc any, own any, cmap any) (any, any, any) {
	if (todo == nil) {
		return reverse(acc), mid, tot
	} else {
		f := alHead(todo)
		rem := alTail(todo)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "module") {
				return xaeRaise("Macro expansion cannot emit (module ...) declarations")
			} else if alEqual(hn, "import") {
				return xaeRaise("Macro expansion cannot emit (import ...) declarations")
			} else if alEqual(hn, "defmacro") {
				if (pairp(alTail(f)) &&
					symbolp(alHead(alTail(f))) &&
					alHas(mmap, stringDowncase(alStr(alHead(alTail(f)))))) {
					return xaeMacExpTopLoop(rem, mmap, mid, tot, menv, acc, own, cmap)
				} else if (alTruthy(xaeMacUsesAny([]any{f}, mmap)) && (xaeProperListLenLoop(f, 0) >= 4)) {
					mlex := xaeMacBindPs(nth(2, f), map[any]any{})
					nb, m1, t1 := xaeMacExpList(alTail(alTail(alTail(f))), mmap, mlex, mid, tot, menv, nil)
					return xaeMacExpTopLoop(
						rem,
						mmap,
						m1,
						t1,
						menv,
						alCons(alCons(alHead(f), alCons(alHead(alTail(f)), alCons(nth(2, f), nb))), acc),
						own,
						cmap,
					)
				} else {
					return xaeMacExpTopLoop(rem, mmap, mid, tot, menv, alCons(f, acc), own, cmap)
				}
			} else if alHas(mmap, hn) {
				ef, m1, t1 := xaeMacExpTopMac(f, mmap, 0, mid, tot, menv, xaeMresCtx(own, cmap))
				if (pairp(ef) &&
					symbolp(alHead(ef)) &&
					alEqual(stringDowncase(alStr(alHead(ef))), "progn") &&
					alTruthy(xaeProperListP(ef))) {
					return xaeMacExpTopLoop(
						append(xaeMacFlatProgns(alTail(ef), nil), rem),
						mmap,
						m1,
						t1,
						menv,
						acc,
						own,
						cmap,
					)
				} else {
					return xaeMacExpTopLoop(alCons(ef, rem), mmap, m1, t1, menv, acc, own, cmap)
				}
			} else if (alEqual(hn, "progn") && alTruthy(xaeProperListP(f)) && alTruthy(xaeMacUsesAny([]any{f}, mmap))) {
				return xaeMacExpTopLoop(
					append(xaeMacFlatProgns(alTail(f), nil), rem),
					mmap,
					mid,
					tot,
					menv,
					acc,
					own,
					cmap,
				)
			} else if ((alEqual(hn, "impl") || alEqual(hn, "trait")) &&
				alTruthy(xaeProperListP(f)) &&
				pairp(alTail(f)) &&
				alTruthy(xaeMacUsesAny([]any{f}, mmap))) {
				ms, m1, t1 := xaeMacExpImplMembers(alTail(alTail(f)), mmap, mid, tot, menv, nil, own, cmap)
				return xaeMacExpTopLoop(
					rem,
					mmap,
					m1,
					t1,
					menv,
					alCons(alCons(alHead(f), alCons(alHead(alTail(f)), ms)), acc),
					own,
					cmap,
				)
			} else if (alEqual(hn, "struct") ||
				alEqual(hn, "defstruct") ||
				alEqual(hn, "data") ||
				alEqual(hn, "type") ||
				alEqual(hn, "export") ||
				alEqual(hn, "extern-c") ||
				alEqual(hn, "export-c") ||
				alEqual(hn, "trait") ||
				alEqual(hn, "impl")) {
				return xaeMacExpTopLoop(rem, mmap, mid, tot, menv, alCons(f, acc), own, cmap)
			} else if (!(alTruthy(xaeMacUsesAny([]any{f}, mmap)))) {
				return xaeMacExpTopLoop(rem, mmap, mid, tot, menv, alCons(f, acc), own, cmap)
			} else if (alEqual(hn, "__xa_mod_top") && (xaeProperListLenLoop(f, 0) == 3)) {
				own2 := alHead(alTail(f))
				inn := nth(2, f)
				eout, m1, t1 := xaeMacExpTopLoop([]any{inn}, mmap, mid, tot, menv, nil, own2, cmap)
				return xaeMacExpTopLoop(rem, mmap, m1, t1, menv, xaeMacWrapMtopOnto(own2, eout, acc), own, cmap)
			} else if ((alEqual(hn, "law") || alEqual(hn, "bidi-law") || alEqual(hn, "verify-theorem")) &&
				(xaeProperListLenLoop(f, 0) == 5)) {
				lex := xaeMacBindPs(nth(2, f), xaeMresCtx(own, cmap))
				e1, m1, t1 := xaeMacExpExpr(nth(3, f), mmap, lex, 0, mid, tot, menv)
				e2, m2, t2 := xaeMacExpExpr(nth(4, f), mmap, lex, 0, m1, t1, menv)
				return xaeMacExpTopLoop(
					rem,
					mmap,
					m2,
					t2,
					menv,
					alCons([]any{alHead(f), alHead(alTail(f)), nth(2, f), e1, e2}, acc),
					own,
					cmap,
				)
			} else if ((alEqual(hn, "def") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun-local")) &&
				pairp(alTail(f)) &&
				pairp(alTail(alTail(f))) &&
				pairp(alTail(alTail(alTail(f))))) {
				ps := nth(2, f)
				lex := xaeMacBindPs(ps, xaeMresCtx(xaeMresDefMod(own, alHead(alTail(f))), cmap))
				after := alTail(alTail(alTail(f)))
				hasRet := (pairp(after) &&
					symbolp(alHead(after)) &&
					alEqual(stringDowncase(alStr(alHead(after))), "->") &&
					pairp(alTail(after)) &&
					pairp(alTail(alTail(after))))
				after1 := func() any { if alTruthy(hasRet) { return alTail(alTail(after)) }; return after }()
				hasCap := alAnd(
					pairp(after1),
					func() any {
						return alAnd(pairp(alTail(after1)), func() any { return xaeMacCapSpecP(alHead(after1)) })
					},
				)
				body := func() any { if alTruthy(hasCap) { return alTail(after1) }; return after1 }()
				nps, m0, t0 := xaeMacExpParams(ps, mmap, lex, mid, tot, menv, nil)
				nret, m1, t1 := func() any {
	if (alTruthy(hasRet) && alTruthy(xaeMacRetRefinementP(alHead(alTail(after))))) {
		rp, mr, tr := xaeMacExpExpr(
	alHead(alTail(alHead(alTail(after)))),
	mmap,
	alPut(lex, "result", true),
	0,
	m0,
	t0,
	menv,
)
		return alValues([]any{alHead(alHead(alTail(after))), rp}, mr, tr)
	} else {
		return alValues(func() any { if alTruthy(hasRet) { return alHead(alTail(after)) }; return nil }(), m0, t0)
	}
}()
				nb, m2, t2 := xaeMacExpList(body, mmap, lex, m1, t1, menv, nil)
				wcap := func() any { if alTruthy(hasCap) { return alCons(alHead(after1), nb) }; return nb }()
				wret := func() any { if alTruthy(hasRet) { return alCons(alHead(after), alCons(nret, wcap)) }; return wcap }()
				nf := alCons(alHead(f), alCons(alHead(alTail(f)), alCons(nps, wret)))
				return xaeMacExpTopLoop(rem, mmap, m2, t2, menv, alCons(nf, acc), own, cmap)
			} else {
				ef, m1, t1 := xaeMacExpExpr(f, mmap, xaeMresCtx(own, cmap), 0, mid, tot, menv)
				return xaeMacExpTopLoop(rem, mmap, m1, t1, menv, alCons(ef, acc), own, cmap)
			}
		} else {
			return xaeMacExpTopLoop(rem, mmap, mid, tot, menv, alCons(f, acc), own, cmap)
		}
	}
}

// Checks whether a def/defun carries a capability annotation so impure helpers are excluded from the macro env.
func xaeMacDefHasCapP(f any) any {
	after := alTail(alTail(alTail(f)))
	hasRet := (pairp(after) &&
		symbolp(alHead(after)) &&
		alEqual(stringDowncase(alStr(alHead(after))), "->") &&
		pairp(alTail(after)) &&
		pairp(alTail(alTail(after))))
	after1 := func() any { if alTruthy(hasRet) { return alTail(alTail(after)) }; return after }()
	return alAnd(
		pairp(after1),
		func() any {
			return alAnd(pairp(alTail(after1)), func() any { return xaeMacCapSpecP(alHead(after1)) })
		},
	)
}

// Single pass marking helper functions as blocked if they reference any currently blocked macro or helper.
func xaeMacBlockedPass(forms any, blocked any, changed any) any {
	if (forms == nil) {
		return alCons(blocked, changed)
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			pairp(alTail(f)) &&
			(!(xaeDefHdrName(alHead(alTail(f))) == nil))) {
			hn := stringDowncase(alStr(alHead(f)))
			if ((alEqual(hn, "def") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun-local")) &&
				pairp(alTail(alTail(f))) &&
				pairp(alTail(alTail(alTail(f))))) {
				nm := stringDowncase(alStr(xaeDefHdrName(alHead(alTail(f)))))
				hlex := xaeMacBindPs(nth(2, f), map[any]any{})
				if ((!(alHas(blocked, nm))) &&
					alTruthy(xaeMacUsesCode(xaeMacPushLex(alTail(alTail(alTail(f))), hlex, nil), blocked))) {
					return xaeMacBlockedPass(alTail(forms), alPut(blocked, nm, true), true)
				} else {
					return xaeMacBlockedPass(alTail(forms), blocked, changed)
				}
			} else {
				return xaeMacBlockedPass(alTail(forms), blocked, changed)
			}
		} else {
			return xaeMacBlockedPass(alTail(forms), blocked, changed)
		}
	}
}

// Computes the transitive closure of definitions depending on active macros so wave expansion orders dependencies.
func xaeMacBlockedClosure(forms any, blocked any) any {
	r := xaeMacBlockedPass(forms, blocked, nil)
	if alTruthy(alTail(r)) {
		return xaeMacBlockedClosure(forms, alHead(r))
	} else {
		return alHead(r)
	}
}

// Evaluates a pure helper or type form into the sandboxed macro env, skipping forms that depend on unexpanded macro types.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeMacTryEval(f any, menv any) any {
	res := alCatchReturn(func() any {
		_, ng := xaeEval(f, menv)
		return alCons(xaeOkSentinel, ng)
	})
	if (pairp(res) && alEq(alHead(res), xaeOkSentinel)) {
		return alTail(res)
	} else {
		return menv
	}
}

// Registers unblocked defmacros (consuming `mac:` authcounts and rejecting forged `/` macros) and evaluates pure helpers into the macro env.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeMacPrepWave(forms any, blocked any, menv any, mmap any, privmap any, hasauth any, authcounts any) (any, any, any) {
	if (forms == nil) {
		return menv, mmap, authcounts
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "defmacro") {
				mname := stringDowncase(alStr(alHead(alTail(f))))
				rawBody := alTail(alTail(alTail(f)))
				body0 := func() any { if (alTail(rawBody) == nil) { return alHead(rawBody) }; return alCons(alSym("progn"), rawBody) }()
				mlex := xaeMacBindPs(nth(2, f), map[any]any{})
				if alTruthy(xaeMacUsesCode([]any{alCons(body0, mlex)}, blocked)) {
					return xaeMacPrepWave(alTail(forms), blocked, menv, mmap, privmap, hasauth, authcounts)
				} else {
					_nx := xaeMacChkNoXam([]any{f})
					ps := xaeMacParseParams(nth(2, f), map[any]any{}, nil, mname)
					body1 := xaeMacRwGs(body0, nil, 0)
					own0 := xaeModPrivOfFn(mname)
					mkey := func() any { if ((!(own0 == nil)) && alTruthy(hasauth)) { return alCat("mac:", mname) }; return "" }()
					hasMkey := ((alLen(mkey) > 0) && alHas(authcounts, mkey))
					mcnt := func() any { if alTruthy(hasMkey) { return alGet(authcounts, mkey) }; return 0 }()
					_redef := func() any { if (alTruthy(hasMkey) && (mcnt <= 0)) { return xaeRaise(alCat("Module error: identifier cannot contain '/': ", alStr(alHead(alTail(f))))) }; return true }()
					macOwn := func() any { if (alTruthy(hasMkey) && (mcnt > 0)) { return own0 }; return nil }()
					ac2 := func() any { if (macOwn == nil) { return authcounts }; return alPut(authcounts, mkey, alWrap((mcnt - 1))) }()
					return xaeMacPrepWave(
						alTail(forms),
						blocked,
						menv,
						alPut(mmap, mname, []any{mname, alHead(ps), alTail(ps), body1, xaeMacMgIds([]any{body0}, nil), privmap, macOwn}),
						privmap,
						hasauth,
						ac2,
					)
				}
			} else if (alEqual(hn, "def") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun-local")) {
				fnm := func() any { if pairp(alTail(f)) { return xaeDefHdrName(alHead(alTail(f))) }; return nil }()
				nm := func() any { if (!(fnm == nil)) { return stringDowncase(alStr(fnm)) }; return "" }()
				if (alTruthy(xaeMacXamPfxP(nm)) ||
					alTruthy(xaeMacDefHasCapP(f)) ||
					(pairp(alTail(alTail(f))) &&
						pairp(alTail(alTail(alTail(f)))) &&
						alTruthy(xaeMacUsesCode(
							xaeMacPushLex(alTail(alTail(alTail(f))), xaeMacBindPs(nth(2, f), map[any]any{}), nil),
							blocked,
						)))) {
					return xaeMacPrepWave(alTail(forms), blocked, menv, mmap, privmap, hasauth, authcounts)
				} else {
					return xaeMacPrepWave(
						alTail(forms),
						blocked,
						xaeMacTryEval(f, menv),
						mmap,
						privmap,
						hasauth,
						authcounts,
					)
				}
			} else if (alEqual(hn, "struct") ||
				alEqual(hn, "defstruct") ||
				alEqual(hn, "data") ||
				alEqual(hn, "type")) {
				if alTruthy(xaeMacUsesCode([]any{alCons(f, map[any]any{})}, blocked)) {
					return xaeMacPrepWave(alTail(forms), blocked, menv, mmap, privmap, hasauth, authcounts)
				} else {
					return xaeMacPrepWave(
						alTail(forms),
						blocked,
						xaeMacTryEval(f, menv),
						mmap,
						privmap,
						hasauth,
						authcounts,
					)
				}
			} else {
				return xaeMacPrepWave(alTail(forms), blocked, menv, mmap, privmap, hasauth, authcounts)
			}
		} else {
			return xaeMacPrepWave(alTail(forms), blocked, menv, mmap, privmap, hasauth, authcounts)
		}
	}
}

// Rejects programs that define the same symbol as both a function and a defmacro.
func xaeMacChkFnClash(forms any, mset any) any {
	if (!pairp(forms)) {
		return true
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			pairp(alTail(f)) &&
			(!(xaeDefHdrName(alHead(alTail(f))) == nil))) {
			hn := stringDowncase(alStr(alHead(f)))
			nm := stringDowncase(alStr(xaeDefHdrName(alHead(alTail(f)))))
			if ((alEqual(hn, "def") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun-local")) &&
				alHas(mset, nm)) {
				return xaeRaise(alCat("Name defined as both a function and a macro: ", nm))
			} else {
				return xaeMacChkFnClash(alTail(forms), mset)
			}
		} else {
			return xaeMacChkFnClash(alTail(forms), mset)
		}
	}
}

// Iterates multi-wave macro expansion (up to 16 meta-passes), consuming `mac:` authcounts per wave, enforcing
// per-expansion module privacy, and returning `(values final-forms remaining-authcounts)`.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeMacRunWavesAcc(forms any, startId any, passNum any, seenMacs any, unqual any, privmap any, hasauth any, authcounts any) any {
	seen2 := xaeTraitMacroNames(forms, seenMacs)
	_tchk := func() any {
		if alTruthy(xaeHasTraitP(forms)) {
			if (alLen(seen2) > 0) {
				xaeTraitChkMacros(forms, seen2)
			} else {
				_ = true
			}
			if (alLen(unqual) > 0) {
				xaeTraitChkUnqualImports(forms, unqual)
			} else {
				_ = true
			}
			if (alLen(unqual) > 0) {
				return xaeTraitChkUnqualNames(forms, unqual)
			} else {
				return true
			}
		} else {
			return true
		}
	}()
	if (!alTruthy(xaeHasDefmacroP(forms))) {
		return alValues(forms, authcounts)
	} else if (passNum >= 16) {
		return xaeRaise("Macro expansion meta-pass limit exceeded (max 16)")
	} else {
		allMset := xaeMacCollectSet(forms, map[any]any{})
		_clash := xaeMacChkFnClash(forms, allMset)
		blocked := xaeMacBlockedClosure(forms, allMset)
		menv0 := xaeMakePureEnv()
		menv1 := xaeGenvWithStructs(menv0, xaePrescanTypeDeclsSoft(forms, xaeGenvStructs(menv0)))
		menv, mmap, ac2 := xaeMacPrepWave(forms, blocked, menv1, map[any]any{}, privmap, hasauth, authcounts)
		if (alLen(mmap) == 0) {
			return xaeRaise("Macro dependency cycle: no defmacro can expand without another active defmacro")
		} else {
			nforms, nid, _ := xaeMacExpTopLoop(
	forms,
	mmap,
	startId,
	alCons(0, xaeMacMgCollect([]any{forms}, map[any]any{})),
	menv,
	nil,
	nil,
	xaeMresCands(forms),
)
			return xaeMacRunWavesAcc(nforms, nid, alWrap((passNum + 1)), seen2, unqual, privmap, hasauth, ac2)
		}
	}
}

// Rejects a top-level `(export ...)` of a private module symbol (impl helpers and specializations included, through
// `xae-mod-priv-hit`) with the compiler's `xa-mod-chk-export-priv` diagnostic.
func xaeModChkExportPriv(syms any, privmap XaeStrMap) bool {
	if (!pairp(syms)) {
		return true
	} else if (symbolp(alHead(syms)) &&
		(!(alHead(syms) == nil)) &&
		(!(xaeModPrivHit(stringDowncase(alStr(alHead(syms))), privmap) == nil))) {
		return xaeRaise(alCat("Module error: cannot export private module symbol ", alStr(alHead(syms))))
	} else {
		return xaeModChkExportPriv(alTail(syms), privmap)
	}
}

// Normalize f64 literals in code position -> (quote <f64>) before macro expansion
// (matching the compiler's xa-norm-vec-lits AST view while keeping vecp as vecp).
// Iteratively scans an AST to check whether any f64 literal is present before running normalization.
func xaeNflHasF64(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		if pairp(x) {
			return xaeNflHasF64(alCons(alHead(x), alCons(alTail(x), alTail(stk))))
		} else if vecp(x) {
			return xaeNflHasF64(xaePushVecWork(x, alWrap((alLen(x) - 1)), alTail(stk)))
		} else if f64p(x) {
			return true
		} else {
			return xaeNflHasF64(alTail(stk))
		}
	}
}

// Pushes vector elements in index order paired with their normalization mode onto the iterative f64-literal stack.
func xaeNflPushVecElems(v any, i any, mode any, acc any) any {
	if (i < 0) {
		return acc
	} else {
		return xaeNflPushVecElems(v, alWrap((i - 1)), mode, alCons(alCons(mode, alAt(v, i)), acc))
	}
}

// Collects pair-chain elements in reverse order for iterative f64-literal AST traversal.
func xaeNflRevKids(x any, acc any) any {
	if pairp(x) {
		return xaeNflRevKids(alTail(x), alCons(alHead(x), acc))
	} else {
		return acc
	}
}

// Pushes reversed list children onto the f64-literal normalization stack with distinct modes for positions 0, 1, and >=2.
func xaeNflPk3(rev any, i any, ma any, mb any, mc any, stk any) any {
	if (rev == nil) {
		return stk
	} else {
		m := func() any {
			if (i == 0) {
				return ma
			} else if (i == 1) {
				return mb
			} else {
				return mc
			}
		}()
		return xaeNflPk3(alTail(rev), alWrap((i - 1)), ma, mb, mc, alCons(alCons(m, alHead(rev)), stk))
	}
}

// Counts cons cells along the spine of a possibly improper list for iterative f64-literal reconstruction.
func xaeNflListLen(x any, n any) any {
	if pairp(x) {
		return xaeNflListLen(alTail(x), alWrap((n + 1)))
	} else {
		return n
	}
}

// Returns the terminating tail (nil or dotted cdr) of a pair chain for f64-literal reconstruction.
func xaeNflListTail(x any) any {
	if pairp(x) {
		return xaeNflListTail(alTail(x))
	} else {
		return x
	}
}

// Pops n reconstructed child values from a value stack onto a target tail (list or dotted atom).
func xaeNflPopN(n int64, vals []any, acc any) AlPair {
	if (n == 0) {
		return alCons(acc, vals)
	} else {
		return xaeNflPopN(alWrap((n - 1)), alTail(vals), alCons(alHead(vals), acc))
	}
}

// True when rebuilt spine `a` has every element and its terminal tail `eq` to `b` (for O(n) copy-on-write).
func xaeNflSameP(a any, b any) any {
	if alEq(a, b) {
		return true
	} else if (pairp(a) && pairp(b) && alEq(alHead(a), alHead(b))) {
		return xaeNflSameP(alTail(a), alTail(b))
	} else {
		return nil
	}
}

// True when rebuilt element list `xs` matches vector `v` from index `i` elementwise by `eq`.
func xaeNflVecSameP(xs any, v any, i any) any {
	if (xs == nil) {
		return true
	} else {
		return alAnd(
			alEq(alHead(xs), alAt(v, i)),
			func() any {
				return xaeNflVecSameP(alTail(xs), v, alWrap((i + 1)))
			},
		)
	}
}

// Wraps an f64 literal as (quote x) in code position, leaves it bare in quoted data and quasiquote templates, and rejects it as a case key.
func xaeNflF64Atom(kind any, x any) any {
	if ((kind == 4) || (kind >= 10)) {
		return x
	} else if (kind == 6) {
		return xaeRaise("Float literal not allowed as a case key (case keys are symbols, integers and strings; compare floats with f64= in an if)")
	} else {
		return []any{alSym("quote"), x}
	}
}

// Keeps case-key rejection mode and quasiquote nesting mode inside vectors while treating other vector contents as quoted data.
func xaeNflVecMode(kind any) any {
	if (kind == 6) {
		return kind
	} else if (kind >= 10) {
		return kind
	} else {
		return 4
	}
}

// Selects child traversal modes (code, quoted data, quasiquote template, case clause, case key) based on parent mode and head symbol.
func xaeNflModes(kind any, hn any) any {
	if (kind == 4) {
		return []any{4, 4, 4}
	} else if (kind == 6) {
		return []any{6, 6, 6}
	} else if (kind == 5) {
		return []any{6, 1, 1}
	} else if alEqual(hn, "quote") {
		return []any{1, 4, 4}
	} else if alEqual(hn, "quasiquote") {
		return []any{1, 10, 10}
	} else if alEqual(hn, "case") {
		return []any{1, 1, 5}
	} else if alEqual(hn, "__xa_vec_lit") {
		return []any{4, 4, 4}
	} else {
		return []any{1, 1, 1}
	}
}

// Schedules child normalization for a pair inside a quasiquote template (kind >= 10), keeping __xa_vec_lit
// elements at kind, stepping depth on 1-arg unquote/unquote-splicing/quasiquote, and walking ordinary pairs cons-by-cons.
func xaeNflVisitQqPair(kind any, x any, stk any, vals any) any {
	hd := alHead(x)
	tl := alTail(x)
	hn := func() any { if symbolp(hd) { return stringDowncase(alStr(hd)) }; return "" }()
	if alEqual(hn, "__xa_vec_lit") {
		n := xaeNflListLen(x, 0)
		dtl := xaeNflListTail(x)
		stk1 := func() any { if (!(dtl == nil)) { return alCons(alCons(kind, dtl), alCons(alCons(7, alCons(n, x)), stk)) }; return alCons(alCons(2, []any{n, nil, x}), stk) }()
		return xaeNflLoop(xaeNflPk3(xaeNflRevKids(x, nil), alWrap((n - 1)), kind, kind, kind, stk1), vals)
	} else if ((alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing")) &&
		pairp(tl) &&
		(alTail(tl) == nil)) {
		nk := func() any { if (kind == 10) { return 1 }; return alWrap((kind - 1)) }()
		return xaeNflLoop(
			alCons(alCons(1, hd), alCons(alCons(nk, alHead(tl)), alCons(alCons(2, []any{2, nil, x}), stk))),
			vals,
		)
	} else if (alEqual(hn, "quasiquote") && pairp(tl) && (alTail(tl) == nil)) {
		return xaeNflLoop(
			alCons(alCons(1, hd), alCons(alCons(alWrap((kind + 1)), alHead(tl)), alCons(alCons(2, []any{2, nil, x}), stk))),
			vals,
		)
	} else {
		return xaeNflLoop(alCons(alCons(kind, hd), alCons(alCons(kind, tl), alCons(alCons(8, x), stk))), vals)
	}
}

// Expands a pair node into child work items and a reconstruction frame on the iterative f64-literal normalizer stack.
func xaeNflVisitPair(kind any, x any, stk any, vals any) any {
	if (kind >= 10) {
		return xaeNflVisitQqPair(kind, x, stk, vals)
	} else {
		n := xaeNflListLen(x, 0)
		tl := xaeNflListTail(x)
		hn := func() any { if symbolp(alHead(x)) { return stringDowncase(alStr(alHead(x))) }; return "" }()
		md := xaeNflModes(kind, hn)
		stk1 := func() any { if ((!(tl == nil)) && ((kind == 4) || ((kind == 6) && f64p(tl)))) { return alCons(alCons(nth(2, md), tl), alCons(alCons(7, alCons(n, x)), stk)) }; return alCons(alCons(2, []any{n, tl, x}), stk) }()
		return xaeNflLoop(
			xaeNflPk3(xaeNflRevKids(x, nil), alWrap((n - 1)), alHead(md), nth(1, md), nth(2, md), stk1),
			vals,
		)
	}
}

// Dispatches a single node (pair, vector, f64, or other atom) during iterative f64-literal normalization.
func xaeNflVisit(kind any, x any, stk any, vals any) any {
	if pairp(x) {
		return xaeNflVisitPair(kind, x, stk, vals)
	} else if vecp(x) {
		n := alLen(x)
		return xaeNflLoop(
			xaeNflPushVecElems(
				x,
				alWrap((n - 1)),
				xaeNflVecMode(kind),
				alCons(alCons(3, alCons(n, x)), stk),
			),
			vals,
		)
	} else if f64p(x) {
		return xaeNflLoop(stk, alCons(xaeNflF64Atom(kind, x), vals))
	} else {
		return xaeNflLoop(stk, alCons(x, vals))
	}
}

// Iterative stack machine normalizing code-position f64 literals to (quote <f64>) and rejecting float case keys,
// reusing unchanged pairs and vectors by identity (`eq`) so shared datums never split.
func xaeNflLoop(stk any, vals any) any {
	if (stk == nil) {
		return alHead(vals)
	} else {
		fr := alHead(stk)
		kind := alHead(fr)
		x := alTail(fr)
		if (kind == 2) {
			pr := xaeNflPopN(alHead(x), vals, nth(1, x))
			return xaeNflLoop(
				alTail(stk),
				alCons(func() any { if alTruthy(xaeNflSameP(alHead(pr), nth(2, x))) { return nth(2, x) }; return alHead(pr) }(), alTail(pr)),
			)
		} else if (kind == 3) {
			pr := xaeNflPopN(alHead(x), vals, nil)
			return xaeNflLoop(
				alTail(stk),
				alCons(func() any { if alTruthy(xaeNflVecSameP(alHead(pr), alTail(x), 0)) { return alTail(x) }; return alApply(vec, alHead(pr)) }(), alTail(pr)),
			)
		} else if (kind == 7) {
			pr := xaeNflPopN(alHead(x), alTail(vals), alHead(vals))
			return xaeNflLoop(
				alTail(stk),
				alCons(func() any { if alTruthy(xaeNflSameP(alHead(pr), alTail(x))) { return alTail(x) }; return alHead(pr) }(), alTail(pr)),
			)
		} else if (kind == 8) {
			a := alHead(alTail(vals))
			d := alHead(vals)
			return xaeNflLoop(
				alTail(stk),
				alCons(func() any { if (alEq(a, alHead(x)) && alEq(d, alTail(x))) { return x }; return alCons(a, d) }(), alTail(alTail(vals))),
			)
		} else {
			return xaeNflVisit(kind, x, alTail(stk), vals)
		}
	}
}

// Fast-path entry normalizing code-position f64 literals only when the program actually contains an f64 value.
func xaeNormF64Lits(forms any) any {
	if alTruthy(xaeNflHasF64([]any{forms})) {
		return xaeNflLoop([]any{alCons(1, forms)}, nil)
	} else {
		return forms
	}
}

// macro-time helper copies only serve the macro expansion: drop them from the expanded program
func xaeMhCopyFormP(f any) any {
	fnm := func() any { if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) { return xaeDefHdrName(alHead(alTail(f))) }; return nil }()
	return alAnd(
		(!(fnm == nil)),
		func() any {
			return alAnd(
				func() any {
					hn := stringDowncase(alStr(alHead(f)))
					return (alEqual(hn, "def") ||
						alEqual(hn, "defun") ||
						alEqual(hn, "def-") ||
						alEqual(hn, "defun-local"))
				}(),
				func() any {
					return (stringFind(stringDowncase(alStr(fnm)), "/__xa_mh_", 0) >= 0)
				},
			)
		},
	)
}

// Strips temporary /__xa_mh_* macro-time helper copies out of the form list after macro expansion completes.
func xaeMhStripLoop(forms any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else if alTruthy(xaeMhCopyFormP(alHead(forms))) {
		return xaeMhStripLoop(alTail(forms), acc)
	} else {
		return xaeMhStripLoop(alTail(forms), alCons(alHead(forms), acc))
	}
}

