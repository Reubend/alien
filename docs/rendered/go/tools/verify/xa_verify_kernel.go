// [Alien pure view (go) | 170 fns, 0 structs | 0 effectful]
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
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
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

// Construct a constant linear inequality k <= 0 with empty variable terms.
func xanLinConst(k any) any {
	return alCons(k, nil)
}

// Construct the unit linear expression 1 * x_v <= 0.
func xanLinVar(v any) any {
	return alCons(0, []any{alCons(v, 1)})
}

// Construct the single-term linear expression c * x_v <= 0 (or 0 <= 0 when c = 0).
func xanLinVarC(v any, c any) any {
	if (c == 0) {
		return alCons(0, nil)
	} else {
		return alCons(0, []any{alCons(v, c)})
	}
}

// Scale every sparse (var . coeff) term by an exact BigInt weight, dropping zeroed terms.
func xanLinScaleCoeffs(cs any, w any, acc any) any {
	if (cs == nil) {
		return reverse(acc)
	} else {
		p := alHead(cs)
		nc := (alTail(p) * w)
		if (nc == 0) {
			return xanLinScaleCoeffs(alTail(cs), w, acc)
		} else {
			return xanLinScaleCoeffs(alTail(cs), w, alCons(alCons(alHead(p), nc), acc))
		}
	}
}

// Multiply a canonical linear inequality by an exact BigInt scalar, sharing it for unit weight.
func xanLinScale(lin any, w any) any {
	if (w == 0) {
		return alCons(0, nil)
	} else if alEq(w, 1) {
		return lin
	} else {
		return alCons((alHead(lin) * w), xanLinScaleCoeffs(alTail(lin), w, nil))
	}
}

// Merge two ascending sparse variable-coefficient lists by exact BigInt addition, cancelling zeroes.
func xanLinMergeCoeffs(a any, b any, acc any) any {
	if (a == nil) {
		return xanRevAppend(acc, b)
	} else if (b == nil) {
		return xanRevAppend(acc, a)
	} else {
		pa := alHead(a)
		pb := alHead(b)
		va := alHead(pa)
		vb := alHead(pb)
		if (va < vb) {
			return xanLinMergeCoeffs(alTail(a), b, alCons(pa, acc))
		} else if (va > vb) {
			return xanLinMergeCoeffs(a, alTail(b), alCons(pb, acc))
		} else {
			sc := (alTail(pa) + alTail(pb))
			if (sc == 0) {
				return xanLinMergeCoeffs(alTail(a), alTail(b), acc)
			} else {
				return xanLinMergeCoeffs(alTail(a), alTail(b), alCons(alCons(va, sc), acc))
			}
		}
	}
}

// Add two canonical linear inequalities using exact BigInt arithmetic.
func xanLinAdd(l1 any, l2 any) any {
	return alCons((alHead(l1) + alHead(l2)), xanLinMergeCoeffs(alTail(l1), alTail(l2), nil))
}

// Negate ordered exact nonzero coefficients, sharing the last result cell with the final list.
func xanLinNegCoeffs(cs any, acc any) any {
	if (cs == nil) {
		return reverse(acc)
	} else {
		p := alHead(cs)
		neg := alCons(alHead(p), (0 - alTail(p)))
		rem := alTail(cs)
		if (rem == nil) {
			return xanRevAppend(acc, []any{neg})
		} else {
			return xanLinNegCoeffs(rem, alCons(neg, acc))
		}
	}
}

// Negate a canonical linear form directly: exact negation cannot introduce zero coefficients.
func xanLinNeg(l any) any {
	return alCons((0 - alHead(l)), xanLinNegCoeffs(alTail(l), nil))
}

// Subtract two canonical linear forms (l1 - l2) in exact BigInt arithmetic.
func xanLinSub(l1 any, l2 any) any {
	return xanLinAdd(l1, xanLinNeg(l2))
}

// Linear form v1 - v2 over two term variables (v1 <= v2 when asserted as <= 0).
func xanLinDiff(v1 any, v2 any) any {
	return xanLinSub(xanLinVar(v1), xanLinVar(v2))
}

// Linear form v1 - v2 + 1 over two term variables (strict v1 < v2 when asserted as <= 0).
func xanLinLt(v1 any, v2 any) any {
	return xanLinAdd(xanLinDiff(v1, v2), xanLinConst(1))
}

// Return true if a canonical linear inequality is a constant contradiction (c0 <= 0 with c0 > 0).
func xanLinIsContraP(l any) any {
	return ((alTail(l) == nil) && (alHead(l) > 0))
}

// Return true if a canonical linear inequality is a trivial tautology (c0 <= 0 with c0 <= 0).
func xanLinIsTautP(l any) any {
	return ((alTail(l) == nil) && (alHead(l) <= 0))
}

// Look up the exact BigInt coefficient of a variable in an ascending sparse coefficient list.
func xanLinCoeff(cs any, v any) any {
	if (cs == nil) {
		return 0
	} else {
		p := alHead(cs)
		if (alHead(p) == v) {
			return alTail(p)
		} else if (alHead(p) > v) {
			return 0
		} else {
			return xanLinCoeff(alTail(cs), v)
		}
	}
}

// Return the gcd across sparse coefficients, stopping at a unit coefficient.
func xanLinCoeffsGcd(cs any, g any) any {
	if (cs == nil) {
		return g
	} else {
		c := alTail(alHead(cs))
		if (alEq(c, 1) || alEq(c, -1)) {
			return 1
		} else {
			ng := xanGcd(g, c)
			if (ng == 1) {
				return 1
			} else {
				return xanLinCoeffsGcd(alTail(cs), ng)
			}
		}
	}
}

// Verify that a positive divisor d evenly divides every variable coefficient of a linear form.
func xanLinAllDivP(cs any, d any) any {
	if (cs == nil) {
		return true
	} else if (alMod(alTail(alHead(cs)), d) == 0) {
		return xanLinAllDivP(alTail(cs), d)
	} else {
		return nil
	}
}

// Divide every variable coefficient by an exact common divisor d.
func xanLinDivCoeffs(cs any, d any, acc any) any {
	if (cs == nil) {
		return reverse(acc)
	} else {
		p := alHead(cs)
		return xanLinDivCoeffs(alTail(cs), d, alCons(alCons(alHead(p), alDiv(alTail(p), d)), acc))
	}
}

// Exact CG integer division cut: requires d > 0 and d | c_i for all i
func xanLinCgDiv(l any, d any) any {
	if ((d <= 0) || (!(alTruthy(xanLinAllDivP(alTail(l), d))))) {
		return nil
	} else {
		return alCons(xanCeilDiv(alHead(l), d), xanLinDivCoeffs(alTail(l), d, nil))
	}
}

// Check structural validity of linear form against terms table (all vars must be int terms)
// Look up the semantic kind of a term ID in the terms table (mul/fdiv/fmod are always 'int).
func xanTermKind(v any, terms any) any {
	if ((!numberp(v)) || (!(alHas(terms, v)))) {
		return nil
	} else {
		d := alGet(terms, v)
		tag := alAt(d, 0)
		if (alEq(tag, alSym("mul")) ||
			alEq(tag, alSym("fdiv-c")) ||
			alEq(tag, alSym("fmod-c")) ||
			alEq(tag, alSym("fdiv")) ||
			alEq(tag, alSym("fmod"))) {
			return alSym("int")
		} else if alEq(tag, alSym("var")) {
			return alAt(d, 2)
		} else if alEq(tag, alSym("app")) {
			return alAt(d, 3)
		} else {
			return nil
		}
	}
}

// Return true if a term ID denotes an integer-typed symbolic term.
func xanTermIsIntP(v any, terms any) any {
	return xanIntKP(xanTermKind(v, terms))
}

// Kernel check verifying sparse coefficients are strictly ascending, non-zero, and reference int terms.
func xanLinValidCoeffsP(cs any, prev any, terms any) any {
	if (cs == nil) {
		return true
	} else if (!pairp(cs)) {
		return nil
	} else {
		p := alHead(cs)
		if (!(pairp(p) &&
			numberp(alHead(p)) &&
			numberp(alTail(p)) &&
			(!(alTail(p) == 0)) &&
			((prev == nil) || (prev < alHead(p))) &&
			alTruthy(xanTermIsIntP(alHead(p), terms)))) {
			return nil
		} else {
			return xanLinValidCoeffsP(alTail(cs), alHead(p), terms)
		}
	}
}

// Kernel check verifying a linear inequality is canonically well-formed over integer terms.
func xanLinValidP(l any, terms any) any {
	return alAnd(
		pairp(l),
		func() any {
			return alAnd(numberp(alHead(l)), func() any { return xanLinValidCoeffsP(alTail(l), nil, terms) })
		},
	)
}

// Pure lexicographic order on sparse monomials (guarantees multiplicative monotonicity over Z[x]).
func xanMonoCmp(m1 any, m2 any) any {
	if ((m1 == nil) && (m2 == nil)) {
		return 0
	} else if (m1 == nil) {
		return -1
	} else if (m2 == nil) {
		return 1
	} else {
		p1 := alHead(m1)
		p2 := alHead(m2)
		v1 := alHead(p1)
		v2 := alHead(p2)
		e1 := alTail(p1)
		e2 := alTail(p2)
		if (v1 < v2) {
			return 1
		} else if (v1 > v2) {
			return -1
		} else if (e1 < e2) {
			return -1
		} else if (e1 > e2) {
			return 1
		} else {
			return xanMonoCmp(alTail(m1), alTail(m2))
		}
	}
}

// Multiply two canonical sparse monomials by adding exponents of shared variables.
func xanMonoMul(m1 any, m2 any, acc any) any {
	if (m1 == nil) {
		return xanRevAppend(acc, m2)
	} else if (m2 == nil) {
		return xanRevAppend(acc, m1)
	} else {
		p1 := alHead(m1)
		p2 := alHead(m2)
		v1 := alHead(p1)
		v2 := alHead(p2)
		if (v1 < v2) {
			return xanMonoMul(alTail(m1), m2, alCons(p1, acc))
		} else if (v1 > v2) {
			return xanMonoMul(m1, alTail(m2), alCons(p2, acc))
		} else {
			return xanMonoMul(alTail(m1), alTail(m2), alCons(alCons(v1, (alTail(p1) + alTail(p2))), acc))
		}
	}
}

// Construct a constant multivariate integer polynomial (nil for 0).
func xanPolyConst(k any) any {
	if (k == 0) {
		return nil
	} else {
		return []any{alCons(nil, k)}
	}
}

// Construct a single-variable linear polynomial x_v over Z.
func xanPolyVar(v any) any {
	return []any{alCons([]any{alCons(v, 1)}, 1)}
}

// Add two canonical lex-sorted multivariate polynomials over Z, cancelling zero terms.
func xanPolyAdd(p1 any, p2 any, acc any) any {
	if (p1 == nil) {
		return xanRevAppend(acc, p2)
	} else if (p2 == nil) {
		return xanRevAppend(acc, p1)
	} else {
		t1 := alHead(p1)
		t2 := alHead(p2)
		c := xanMonoCmp(alHead(t1), alHead(t2))
		if (c < 0) {
			return xanPolyAdd(alTail(p1), p2, alCons(t1, acc))
		} else if (c > 0) {
			return xanPolyAdd(p1, alTail(p2), alCons(t2, acc))
		} else {
			sc := (alTail(t1) + alTail(t2))
			if (sc == 0) {
				return xanPolyAdd(alTail(p1), alTail(p2), acc)
			} else {
				return xanPolyAdd(alTail(p1), alTail(p2), alCons(alCons(alHead(t1), sc), acc))
			}
		}
	}
}

// Multiply every term of a multivariate polynomial by an exact BigInt scalar.
func xanPolyScale(p any, k any, acc any) any {
	if ((k == 0) || (p == nil)) {
		return reverse(acc)
	} else {
		t0 := alHead(p)
		return xanPolyScale(alTail(p), k, alCons(alCons(alHead(t0), (alTail(t0) * k)), acc))
	}
}

// Negate a multivariate integer polynomial.
func xanPolyNeg(p any) any {
	return xanPolyScale(p, -1, nil)
}

// Subtract two multivariate integer polynomials (p1 - p2).
func xanPolySub(p1 any, p2 any) any {
	return xanPolyAdd(p1, xanPolyNeg(p2), nil)
}

// Multiply a polynomial by a single (monomial, coefficient) term while preserving lex order.
func xanPolyMulTerm(m any, k any, p any, acc any) any {
	if (p == nil) {
		return reverse(acc)
	} else {
		t0 := alHead(p)
		return xanPolyMulTerm(
			m,
			k,
			alTail(p),
			alCons(alCons(xanMonoMul(m, alHead(t0), nil), (k * alTail(t0))), acc),
		)
	}
}

// Accumulate partial term products for multivariate polynomial multiplication.
func xanPolyMulLoop(p1 any, p2 any, acc any) any {
	if (p1 == nil) {
		return acc
	} else {
		t0 := alHead(p1)
		prod := xanPolyMulTerm(alHead(t0), alTail(t0), p2, nil)
		return xanPolyMulLoop(alTail(p1), p2, xanPolyAdd(acc, prod, nil))
	}
}

// Multiply two canonical multivariate integer polynomials over Z.
func xanPolyMul(p1 any, p2 any) any {
	if ((p1 == nil) || (p2 == nil)) {
		return nil
	} else {
		return xanPolyMulLoop(p1, p2, nil)
	}
}

// Standalone Kernel Check for Pure Ring Polynomial Laws (law / bidi-law / verify-theorem)
// Kernel check ensuring a polynomial law variable or let binder is a non-reserved symbol.
func xanKPolyValidBinderP(s any) any {
	return alAnd(xanNameSymP(s), func() any { return (!alTruthy(xanReservedOpP(s))) })
}

// Kernel ring evaluator compiling a pure (+, -, *, let, let*, progn) AST into a canonical polynomial over Z.
func xanKPolyOfAst(expr any, env any) any {
	if numberp(expr) {
		return alCons(true, xanPolyConst(expr))
	} else if symbolp(expr) {
		if ((!(expr == nil)) && (!(alEq(expr, true))) && alHas(env, expr)) {
			return alCons(true, alGet(env, expr))
		} else {
			return alCons(nil, "unbound variable in polynomial law")
		}
	} else if (pairp(expr) && alTruthy(xanProperListP(expr)) && symbolp(alHead(expr))) {
		hd := alHead(expr)
		args := alTail(expr)
		n := xanProperListLen(args)
		if alHas(env, hd) {
			return xanErrCat("local variable cannot be called in polynomial law: ", alStr(hd))
		} else if alEq(hd, alSym("+")) {
			if (n < 2) {
				return alCons(nil, "bad + arity")
			} else {
				return xanKPolyFoldAdd(args, env, nil)
			}
		} else if alEq(hd, alSym("*")) {
			if (n < 2) {
				return alCons(nil, "bad * arity")
			} else {
				return xanKPolyFoldMul(args, env, xanPolyConst(1))
			}
		} else if alEq(hd, alSym("-")) {
			if (n == 1) {
				return xanLetOk((r(xanKPolyOfAst(alHead(args), env)))(), alCons(true, xanPolyNeg(r)))
			} else if (n >= 2) {
				return xanLetOk((r0(xanKPolyOfAst(alHead(args), env)))(), xanKPolyFoldSub(alTail(args), env, r0))
			} else {
				return alCons(nil, "bad - arity")
			}
		} else if (alEq(hd, alSym("let")) || alEq(hd, alSym("par-let"))) {
			if ((n < 2) || (!alTruthy(xanProperListP(alHead(args))))) {
				return alCons(nil, "malformed let in law")
			} else {
				return xanLetOk(
					(br(xanKPolyEvalParBinds(alHead(args), env, env, map[any]any{})))(),
					xanKPolyProgn(alTail(args), br),
				)
			}
		} else if alEq(hd, alSym("let*")) {
			if ((n < 2) || (!alTruthy(xanProperListP(alHead(args))))) {
				return alCons(nil, "malformed let* in law")
			} else {
				return xanLetOk((br(xanKPolyEvalSeqBinds(alHead(args), env)))(), xanKPolyProgn(alTail(args), br))
			}
		} else if (alEq(hd, alSym("progn")) || alEq(hd, alSym("with-arena"))) {
			if (args == nil) {
				return alCons(nil, "empty progn")
			} else {
				return xanKPolyProgn(args, env)
			}
		} else {
			return xanErrCat("non-polynomial op in law: ", alStr(hd))
		}
	} else {
		return alCons(nil, "non-polynomial expr in law")
	}
}

// Fold n-ary addition into a canonical polynomial in the kernel ring checker.
func xanKPolyFoldAdd(args any, env any, acc any) any {
	if (args == nil) {
		return alCons(true, acc)
	} else {
		return xanLetOk(
			(r(xanKPolyOfAst(alHead(args), env)))(),
			xanKPolyFoldAdd(alTail(args), env, xanPolyAdd(acc, r, nil)),
		)
	}
}

// Fold n-ary multiplication into a canonical polynomial in the kernel ring checker.
func xanKPolyFoldMul(args any, env any, acc any) any {
	if (args == nil) {
		return alCons(true, acc)
	} else {
		return xanLetOk(
			(r(xanKPolyOfAst(alHead(args), env)))(),
			xanKPolyFoldMul(alTail(args), env, xanPolyMul(acc, r)),
		)
	}
}

// Fold left-associative subtraction into a canonical polynomial in the kernel ring checker.
func xanKPolyFoldSub(args any, env any, acc any) any {
	if (args == nil) {
		return alCons(true, acc)
	} else {
		return xanLetOk(
			(r(xanKPolyOfAst(alHead(args), env)))(),
			xanKPolyFoldSub(alTail(args), env, xanPolySub(acc, r)),
		)
	}
}

// Evaluate parallel let/par-let bindings in the kernel ring evaluator while rejecting duplicate binders.
func xanKPolyEvalParBinds(bs any, evalEnv any, outEnv any, seen any) any {
	if (bs == nil) {
		return alCons(true, outEnv)
	} else {
		b := alHead(bs)
		if (!(pairp(b) && (xanProperListLen(b) == 2) && alTruthy(xanKPolyValidBinderP(alHead(b))))) {
			return alCons(nil, "bad let binding")
		} else if alHas(seen, alHead(b)) {
			return alCons(nil, "duplicate let binder")
		} else {
			return xanLetOk(
				(vr(xanKPolyOfAst(alHead(alTail(b)), evalEnv)))(),
				xanKPolyEvalParBinds(
					alTail(bs),
					evalEnv,
					alPut(outEnv, alHead(b), vr),
					alPut(seen, alHead(b), true),
				),
			)
		}
	}
}

// Evaluate sequential let* bindings in the kernel ring evaluator.
func xanKPolyEvalSeqBinds(bs any, env any) any {
	if (bs == nil) {
		return alCons(true, env)
	} else {
		b := alHead(bs)
		if (!(pairp(b) && (xanProperListLen(b) == 2) && alTruthy(xanKPolyValidBinderP(alHead(b))))) {
			return alCons(nil, "bad let* binding")
		} else {
			return xanLetOk(
				(vr(xanKPolyOfAst(alHead(alTail(b)), env)))(),
				xanKPolyEvalSeqBinds(alTail(bs), alPut(env, alHead(b), vr)),
			)
		}
	}
}

// Evaluate a progn/with-arena sequence in the kernel ring evaluator, checking every expression.
func xanKPolyProgn(xs any, env any) any {
	if (alTail(xs) == nil) {
		return xanKPolyOfAst(alHead(xs), env)
	} else {
		return xanLetOk((r(xanKPolyOfAst(alHead(xs), env)))(), xanKPolyProgn(alTail(xs), env))
	}
}

// Map distinct law variables to fresh polynomial indeterminate IDs for kernel ring checking.
func xanKMakePolyEnv(vars any, idx any, env any) any {
	if (vars == nil) {
		return alCons(true, env)
	} else if (!pairp(vars)) {
		return alCons(nil, nil)
	} else {
		v := alHead(vars)
		if ((!alTruthy(xanKPolyValidBinderP(v))) || alHas(env, v)) {
			return alCons(nil, nil)
		} else {
			return xanKMakePolyEnv(alTail(vars), alWrap((idx + 1)), alPut(env, v, xanPolyVar(idx)))
		}
	}
}

// Zero-trust kernel check certifying a ring identity (law/bidi-law/verify-theorem) by canonical polynomial equality.
func xanKCheckPolyLaw(vars any, lhs any, rhs any) any {
	er := xanKMakePolyEnv(vars, 0, map[any]any{})
	if (alHead(er) == nil) {
		return nil
	} else {
		env := alTail(er)
		pl := xanKPolyOfAst(lhs, env)
		pr := xanKPolyOfAst(rhs, env)
		return alAnd(
			alHead(pl),
			func() any {
				return alAnd(alHead(pr), func() any { return alEqual(alTail(pl), alTail(pr)) })
			},
		)
	}
}

// Kernel check for polynomial identity over bank + terms definitions
func xanKPolyOfLinRhs(v any, c0 any, cs any, pmap any) any {
	return xanKPolyLinLoop(v, cs, pmap, xanPolyConst((0 - c0)))
}

// Substitute existing polynomial definitions into the remaining terms of a linear equality RHS.
func xanKPolyLinLoop(v any, cs any, pmap any, acc any) any {
	if (cs == nil) {
		return acc
	} else {
		p := alHead(cs)
		u := alHead(p)
		c := alTail(p)
		if (u == v) {
			return xanKPolyLinLoop(v, alTail(cs), pmap, acc)
		} else {
			pu := alMapGetOr(pmap, u, xanPolyVar(u))
			term := xanPolyScale(pu, (0 - c), nil)
			return xanKPolyLinLoop(v, alTail(cs), pmap, xanPolyAdd(acc, term, nil))
		}
	}
}

// Zero-trust kernel replayer verifying acyclic lin-def and mul-def polynomial substitutions against the CG bank.
func xanKPolyReplayDefs(steps any, bank any, bankN any, terms any, pmap any) any {
	if (steps == nil) {
		return alCons(true, pmap)
	} else {
		st := alHead(steps)
		tag := func() any { if pairp(st) { return alHead(st) }; return nil }()
		if (alEq(tag, alSym("lin-def")) && (xanProperListLen(st) == 4)) {
			v := nth(1, st)
			i1 := nth(2, st)
			i2 := nth(3, st)
			if ((!numberp(v)) ||
				alHas(pmap, v) ||
				(!(alTruthy(xanTermIsIntP(v, terms)))) ||
				(!numberp(i1)) ||
				(!numberp(i2)) ||
				(i1 < 0) ||
				(i1 >= bankN) ||
				(i2 < 0) ||
				(i2 >= bankN)) {
				return alCons(nil, nil)
			} else {
				l1 := alGet(bank, i1)
				l2 := alGet(bank, i2)
				s := xanLinAdd(l1, l2)
				if ((alHead(s) == 0) && (alTail(s) == nil) && (xanLinCoeff(alTail(l1), v) == 1)) {
					pv := xanKPolyOfLinRhs(v, alHead(l1), alTail(l1), pmap)
					return xanKPolyReplayDefs(alTail(steps), bank, bankN, terms, alPut(pmap, v, pv))
				} else {
					return alCons(nil, nil)
				}
			}
		} else if (alEq(tag, alSym("mul-def")) && (xanProperListLen(st) == 2)) {
			v := nth(1, st)
			if ((!numberp(v)) || alHas(pmap, v) || (!(alHas(terms, v)))) {
				return alCons(nil, nil)
			} else {
				td := alGet(terms, v)
				if (!(alEq(alAt(td, 0), alSym("mul")))) {
					return alCons(nil, nil)
				} else {
					va := alAt(td, 1)
					vb := alAt(td, 2)
					if ((va == v) ||
						(vb == v) ||
						(!(alTruthy(xanTermIsIntP(va, terms)))) ||
						(!(alTruthy(xanTermIsIntP(vb, terms))))) {
						return alCons(nil, nil)
					} else {
						pa := alMapGetOr(pmap, va, xanPolyVar(va))
						pb := alMapGetOr(pmap, vb, xanPolyVar(vb))
						pv := xanPolyMul(pa, pb)
						return xanKPolyReplayDefs(alTail(steps), bank, bankN, terms, alPut(pmap, v, pv))
					}
				}
			}
		} else {
			return alCons(nil, nil)
		}
	}
}

// Zero-trust kernel check proving v1 = v2 via replayed linear and multiplicative polynomial definitions.
func xanKCheckPolyDefEq(bank any, bankN any, terms any, v1 any, v2 any, defSteps any) any {
	if ((!(alTruthy(xanTermIsIntP(v1, terms)))) ||
		(!(alTruthy(xanTermIsIntP(v2, terms)))) ||
		(!alTruthy(xanProperListP(defSteps)))) {
		return nil
	} else {
		r := xanKPolyReplayDefs(defSteps, bank, bankN, terms, map[any]any{})
		if (alHead(r) == nil) {
			return nil
		} else {
			pmap := alTail(r)
			p1 := alMapGetOr(pmap, v1, xanPolyVar(v1))
			p2 := alMapGetOr(pmap, v2, xanPolyVar(v2))
			return alEqual(p1, p2)
		}
	}
}

// Helper: check if pair (t1 . t2) or (t2 . t1) is in list of pairs (exact BigInt =)
func xanPairMemSymP(xs any, a any, b any) any {
	if (xs == nil) {
		return nil
	} else {
		p := alHead(xs)
		if (((alHead(p) == a) && (alTail(p) == b)) || ((alHead(p) == b) && (alTail(p) == a))) {
			return true
		} else {
			return xanPairMemSymP(alTail(xs), a, b)
		}
	}
}

// Return true for exact integer vector kinds (i64vec, i32vec, u8vec), excluding quantizing f32vec.
func xanExactIntVecKindP(vt any) any {
	return (alEq(vt, alSym("i64vec")) || alEq(vt, alSym("i32vec")) || alEq(vt, alSym("u8vec")))
}

// Kernel check proving two terms are semantically disjoint (distinct ADT ctors, bool lits, or exact str/sym lits).
func xanTermsDisjointP(t1 any, t2 any, terms any) any {
	if ((!numberp(t1)) || (!numberp(t2)) || (!(alHas(terms, t1))) || (!(alHas(terms, t2)))) {
		return nil
	} else {
		d1 := alGet(terms, t1)
		d2 := alGet(terms, t2)
		if (alEq(alAt(d1, 0), alSym("app")) && alEq(alAt(d2, 0), alSym("app"))) {
			op1 := alAt(d1, 1)
			op2 := alAt(d2, 1)
			if (pairp(op1) &&
				alEq(alHead(op1), alSym("ctor")) &&
				pairp(op2) &&
				alEq(alHead(op2), alSym("ctor"))) {
				return (!(alEq(alTail(op1), alTail(op2))))
			} else if (pairp(op1) &&
				alEq(alHead(op1), alSym("bool-lit")) &&
				pairp(op2) &&
				alEq(alHead(op2), alSym("bool-lit"))) {
				return (!(alEq(alTail(op1), alTail(op2))))
			} else if (pairp(op1) && alEq(alHead(op1), alSym("lit")) && pairp(op2) && alEq(alHead(op2), alSym("lit"))) {
				k1 := alAt(d1, 3)
				k2 := alAt(d2, 3)
				return ((alEq(k1, alSym("str")) || alEq(k1, alSym("sym"))) &&
					alEq(k1, k2) &&
					(!(alEqual(alTail(op1), alTail(op2)))))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Kernel Term-Equality Checker (xan-k-check-teq) -- enforces matching term kinds + exact int checks
// Kernel helper verifying pointwise term-equality proofs across argument lists for congruence.
func xanKCheckTeqList(hypsLe any, hypsTeq any, terms any, pfs any, a1 any, a2 any, depth any) any {
	if ((pfs == nil) && (a1 == nil) && (a2 == nil)) {
		return true
	} else if ((!pairp(pfs)) || (!pairp(a1)) || (!pairp(a2))) {
		return nil
	} else {
		return alAnd(
			xanKCheckTeq(hypsLe, hypsTeq, terms, alHead(pfs), alHead(a1), alHead(a2), alWrap((depth + 1))),
			func() any {
				return xanKCheckTeqList(hypsLe, hypsTeq, terms, alTail(pfs), alTail(a1), alTail(a2), depth)
			},
		)
	}
}

// Zero-trust kernel checker for term-equality proofs (refl, hyp, sym, trans, congr, lia-eq, struct-proj, vec axioms, ctor-inj).
func xanKCheckTeq(hypsLe any, hypsTeq any, terms any, pf any, t1 any, t2 any, depth any) any {
	if ((depth > 64) ||
		(!pairp(pf)) ||
		(!alTruthy(xanProperListP(pf))) ||
		(!numberp(t1)) ||
		(!numberp(t2)) ||
		(!(alHas(terms, t1))) ||
		(!(alHas(terms, t2))) ||
		alTruthy(func() any {
			k1 := xanTermKind(t1, terms)
			k2 := xanTermKind(t2, terms)
			return (!(alEqual(k1, k2) || (alTruthy(xanIntKP(k1)) && alTruthy(xanIntKP(k2)))))
		}())) {
		return nil
	} else {
		tag := alHead(pf)
		if alEq(tag, alSym("refl")) {
			return (t1 == t2)
		} else if alEq(tag, alSym("hyp")) {
			return xanPairMemSymP(hypsTeq, t1, t2)
		} else if (alEq(tag, alSym("sym")) && (xanProperListLen(pf) == 2)) {
			return xanKCheckTeq(hypsLe, hypsTeq, terms, alHead(alTail(pf)), t2, t1, alWrap((depth + 1)))
		} else if (alEq(tag, alSym("trans")) && (xanProperListLen(pf) == 4)) {
			mid := nth(1, pf)
			return alAnd(
				numberp(mid),
				func() any {
					return alAnd(
						alHas(terms, mid),
						func() any {
							return alAnd(
								xanKCheckTeq(hypsLe, hypsTeq, terms, nth(2, pf), t1, mid, alWrap((depth + 1))),
								func() any {
									return xanKCheckTeq(hypsLe, hypsTeq, terms, nth(3, pf), mid, t2, alWrap((depth + 1)))
								},
							)
						},
					)
				},
			)
		} else if (alEq(tag, alSym("congr")) && (xanProperListLen(pf) == 2)) {
			d1 := alGet(terms, t1)
			d2 := alGet(terms, t2)
			return alAnd(
				alEq(alAt(d1, 0), alSym("app")),
				func() any {
					return alAnd(
						alEq(alAt(d2, 0), alSym("app")),
						func() any {
							return alAnd(
								alEqual(alAt(d1, 1), alAt(d2, 1)),
								func() any {
									return alAnd(
										xanProperListP(alHead(alTail(pf))),
										func() any {
											return xanKCheckTeqList(hypsLe, hypsTeq, terms, alHead(alTail(pf)), alAt(d1, 2), alAt(d2, 2), depth)
										},
									)
								},
							)
						},
					)
				},
			)
		} else if (alEq(tag, alSym("lia-eq")) && (xanProperListLen(pf) == 3)) {
			if (!(alTruthy(xanTermIsIntP(t1, terms)) && alTruthy(xanTermIsIntP(t2, terms)))) {
				return nil
			} else {
				ltIneq := xanLinLt(t1, t2)
				gtIneq := xanLinLt(t2, t1)
				return alAnd(
					xanKCheckRefutation(
						alCons(ltIneq, hypsLe),
						hypsTeq,
						nil,
						terms,
						nth(1, pf),
						alWrap((depth + 1)),
					),
					func() any {
						return xanKCheckRefutation(
							alCons(gtIneq, hypsLe),
							hypsTeq,
							nil,
							terms,
							nth(2, pf),
							alWrap((depth + 1)),
						)
					},
				)
			}
		} else if (alEq(tag, alSym("struct-proj")) && (xanProperListLen(pf) == 2)) {
			idx := alHead(alTail(pf))
			d1 := alGet(terms, t1)
			if (!(numberp(idx) &&
				(idx >= 0) &&
				alEq(alAt(d1, 0), alSym("app")) &&
				pairp(alAt(d1, 1)) &&
				alEq(alHead(alAt(d1, 1)), alSym("sget")) &&
				(xanProperListLen(alAt(d1, 2)) == 1))) {
				return nil
			} else {
				op1 := alTail(alAt(d1, 1))
				sn1 := alHead(op1)
				fi1 := alTail(op1)
				arg := alHead(alAt(d1, 2))
				if (!((fi1 == idx) && alHas(terms, arg))) {
					return nil
				} else {
					da := alGet(terms, arg)
					return (alEq(alAt(da, 0), alSym("app")) &&
						pairp(alAt(da, 1)) &&
						alEq(alHead(alAt(da, 1)), alSym("smake")) &&
						alEq(alTail(alAt(da, 1)), sn1) &&
						(idx < xanProperListLen(alAt(da, 2))) &&
						(nth(idx, alAt(da, 2)) == t2))
				}
			}
		} else if (alEq(tag, alSym("vec-ref-set-same")) && (xanProperListLen(pf) == 5)) {
			eqIj := nth(1, pf)
			vlenId := nth(2, pf)
			certGe0 := nth(3, pf)
			certLt := nth(4, pf)
			d1 := alGet(terms, t1)
			if (!(alEq(alAt(d1, 0), alSym("app")) &&
				pairp(alAt(d1, 1)) &&
				alEq(alHead(alAt(d1, 1)), alSym("vref")) &&
				alTruthy(xanExactIntVecKindP(alTail(alAt(d1, 1)))) &&
				(xanProperListLen(alAt(d1, 2)) == 2))) {
				return nil
			} else {
				vt := alTail(alAt(d1, 1))
				vs := nth(0, alAt(d1, 2))
				j := nth(1, alAt(d1, 2))
				if (!(alHas(terms, vs) &&
					alHas(terms, vlenId) &&
					alTruthy(xanTermIsIntP(j, terms)) &&
					alTruthy(xanTermIsIntP(vlenId, terms)))) {
					return nil
				} else {
					ds := alGet(terms, vs)
					dl := alGet(terms, vlenId)
					if (!(alEq(alAt(ds, 0), alSym("app")) &&
						pairp(alAt(ds, 1)) &&
						alEq(alHead(alAt(ds, 1)), alSym("vset")) &&
						alEq(alTail(alAt(ds, 1)), vt) &&
						(xanProperListLen(alAt(ds, 2)) == 3) &&
						alEq(alAt(dl, 0), alSym("app")) &&
						alEq(alAt(dl, 1), alSym("vlen")) &&
						(xanProperListLen(alAt(dl, 2)) == 1) &&
						(alHead(alAt(dl, 2)) == nth(0, alAt(ds, 2))))) {
						return nil
					} else {
						i := nth(1, alAt(ds, 2))
						x := nth(2, alAt(ds, 2))
						return alAnd(
							(x == t2),
							func() any {
								return alAnd(
									xanTermIsIntP(i, terms),
									func() any {
										return alAnd(
											xanTermIsIntP(x, terms),
											func() any {
												return alAnd(
													xanKCheckTeq(hypsLe, hypsTeq, terms, eqIj, i, j, alWrap((depth + 1))),
													func() any {
														return alAnd(
															xanKCheckRefutation(
																alCons(xanLinAdd(xanLinVar(i), xanLinConst(1)), hypsLe),
																hypsTeq,
																nil,
																terms,
																certGe0,
																alWrap((depth + 1)),
															),
															func() any {
																return xanKCheckRefutation(
																	alCons(xanLinDiff(vlenId, i), hypsLe),
																	hypsTeq,
																	nil,
																	terms,
																	certLt,
																	alWrap((depth + 1)),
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
				}
			}
		} else if (alEq(tag, alSym("vec-ref-make")) && (xanProperListLen(pf) == 3)) {
			certGe0 := nth(1, pf)
			certLt := nth(2, pf)
			d1 := alGet(terms, t1)
			if (!(alEq(alAt(d1, 0), alSym("app")) &&
				pairp(alAt(d1, 1)) &&
				alEq(alHead(alAt(d1, 1)), alSym("vref")) &&
				alTruthy(xanExactIntVecKindP(alTail(alAt(d1, 1)))) &&
				(xanProperListLen(alAt(d1, 2)) == 2))) {
				return nil
			} else {
				vt := alTail(alAt(d1, 1))
				vm := nth(0, alAt(d1, 2))
				j := nth(1, alAt(d1, 2))
				if (!(alHas(terms, vm) && alTruthy(xanTermIsIntP(j, terms)))) {
					return nil
				} else {
					dm := alGet(terms, vm)
					if (!(alEq(alAt(dm, 0), alSym("app")) &&
						pairp(alAt(dm, 1)) &&
						alEq(alHead(alAt(dm, 1)), alSym("vmake")) &&
						alEq(alTail(alAt(dm, 1)), vt) &&
						(xanProperListLen(alAt(dm, 2)) == 2))) {
						return nil
					} else {
						n := nth(0, alAt(dm, 2))
						x := nth(1, alAt(dm, 2))
						return alAnd(
							(x == t2),
							func() any {
								return alAnd(
									xanTermIsIntP(n, terms),
									func() any {
										return alAnd(
											xanTermIsIntP(x, terms),
											func() any {
												return alAnd(
													xanKCheckRefutation(
														alCons(xanLinAdd(xanLinVar(j), xanLinConst(1)), hypsLe),
														hypsTeq,
														nil,
														terms,
														certGe0,
														alWrap((depth + 1)),
													),
													func() any {
														return xanKCheckRefutation(
															alCons(xanLinDiff(n, j), hypsLe),
															hypsTeq,
															nil,
															terms,
															certLt,
															alWrap((depth + 1)),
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
				}
			}
		} else if (alEq(tag, alSym("ctor-inj")) && (xanProperListLen(pf) == 5)) {
			c1 := nth(1, pf)
			c2 := nth(2, pf)
			idx := nth(3, pf)
			eqC := nth(4, pf)
			if (!(numberp(c1) &&
				numberp(c2) &&
				alHas(terms, c1) &&
				alHas(terms, c2) &&
				numberp(idx) &&
				(idx >= 0))) {
				return nil
			} else {
				d1 := alGet(terms, c1)
				d2 := alGet(terms, c2)
				return alAnd(
					alEq(alAt(d1, 0), alSym("app")),
					func() any {
						return alAnd(
							alEq(alAt(d2, 0), alSym("app")),
							func() any {
								return alAnd(
									pairp(alAt(d1, 1)),
									func() any {
										return alAnd(
											alEq(alHead(alAt(d1, 1)), alSym("ctor")),
											func() any {
												return alAnd(
													alEqual(alAt(d1, 1), alAt(d2, 1)),
													func() any {
														return alAnd(
															(idx < xanProperListLen(alAt(d1, 2))),
															func() any {
																return alAnd(
																	(idx < xanProperListLen(alAt(d2, 2))),
																	func() any {
																		return alAnd(
																			(nth(idx, alAt(d1, 2)) == t1),
																			func() any {
																				return alAnd(
																					(nth(idx, alAt(d2, 2)) == t2),
																					func() any {
																						return xanKCheckTeq(hypsLe, hypsTeq, terms, eqC, c1, c2, alWrap((depth + 1)))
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
		} else {
			return nil
		}
	}
}

// Kernel CG Bank Loader & Step Replayer
// Load initial linear inequality hypotheses into the kernel's 0-indexed CG proof bank.
func xanKLoadBank(hyps any, idx any, bank any) any {
	if (hyps == nil) {
		return alCons(idx, bank)
	} else {
		return xanKLoadBank(alTail(hyps), alWrap((idx + 1)), alPut(bank, idx, alHead(hyps)))
	}
}

// Kernel check computing a strictly positive-weight Farkas linear combination of existing bank inequalities.
func xanKEvalComb(wlist any, bank any, bankN any, acc any) any {
	if (wlist == nil) {
		return alCons(true, acc)
	} else if (!pairp(wlist)) {
		return alCons(nil, nil)
	} else {
		p := alHead(wlist)
		if (!(pairp(p) &&
			numberp(alHead(p)) &&
			numberp(alTail(p)) &&
			(alHead(p) >= 0) &&
			(alHead(p) < bankN) &&
			(alTail(p) > 0))) {
			return alCons(nil, nil)
		} else {
			scaled := xanLinScale(alGet(bank, alHead(p)), alTail(p))
			return xanKEvalComb(alTail(wlist), bank, bankN, xanLinAdd(acc, scaled))
		}
	}
}

// Check if inequality is strictly single-variable s*x_v + k <= 0 with s in {1, -1}
func xanKExtractUnitBound(lin any, expectedV any) any {
	cs := alTail(lin)
	if (pairp(cs) && (alTail(cs) == nil) && (alHead(alHead(cs)) == expectedV)) {
		s := alTail(alHead(cs))
		if ((s == 1) || (s == -1)) {
			return alCons(s, alHead(lin))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Kernel McCormick step: re-derive the bilinear envelope for mv = va*vb from two unit bounds in the bank (nil rejects).
func xanKCgMccormick(st any, bank any, bankN any, terms any) any {
	mv := nth(1, st)
	i1 := nth(2, st)
	i2 := nth(3, st)
	if (!(numberp(mv) &&
		alHas(terms, mv) &&
		numberp(i1) &&
		numberp(i2) &&
		(i1 >= 0) &&
		(i1 < bankN) &&
		(i2 >= 0) &&
		(i2 < bankN))) {
		return nil
	} else {
		td := alGet(terms, mv)
		if (!(alEq(alAt(td, 0), alSym("mul")))) {
			return nil
		} else {
			va := alAt(td, 1)
			vb := alAt(td, 2)
			if (!(alTruthy(xanTermIsIntP(va, terms)) && alTruthy(xanTermIsIntP(vb, terms)))) {
				return nil
			} else {
				b1 := xanKExtractUnitBound(alGet(bank, i1), va)
				b2 := xanKExtractUnitBound(alGet(bank, i2), vb)
				if ((b1 == nil) || (b2 == nil)) {
					return nil
				} else {
					s1 := alHead(b1)
					k1 := alTail(b1)
					s2 := alHead(b2)
					k2 := alTail(b2)
					l0 := xanLinConst((0 - (k1 * k2)))
					l1 := xanLinAdd(l0, xanLinVarC(mv, (0 - (s1 * s2))))
					l2 := xanLinAdd(l1, xanLinVarC(va, (0 - (s1 * k2))))
					return xanLinAdd(l2, xanLinVarC(vb, (0 - (s2 * k1))))
				}
			}
		}
	}
}

// Kernel mul-const step: (mul-const mvar which-arg idx-le idx-ge side) pins one factor to c by two opposite unit bounds.
func xanKCgMulConst(st any, bank any, bankN any, terms any) any {
	mv := nth(1, st)
	wa := nth(2, st)
	i1 := nth(3, st)
	i2 := nth(4, st)
	side := nth(5, st)
	if (!(numberp(mv) &&
		alHas(terms, mv) &&
		numberp(wa) &&
		((wa == 0) || (wa == 1)) &&
		numberp(side) &&
		((side == 1) || (side == -1)) &&
		numberp(i1) &&
		numberp(i2) &&
		(i1 >= 0) &&
		(i1 < bankN) &&
		(i2 >= 0) &&
		(i2 < bankN))) {
		return nil
	} else {
		td := alGet(terms, mv)
		if (!(alEq(alAt(td, 0), alSym("mul")))) {
			return nil
		} else {
			va := alAt(td, 1)
			vb := alAt(td, 2)
			if (!(alTruthy(xanTermIsIntP(va, terms)) && alTruthy(xanTermIsIntP(vb, terms)))) {
				return nil
			} else {
				vc := func() any { if (wa == 0) { return va }; return vb }()
				vo := func() any { if (wa == 0) { return vb }; return va }()
				b1 := xanKExtractUnitBound(alGet(bank, i1), vc)
				b2 := xanKExtractUnitBound(alGet(bank, i2), vc)
				if ((!(b1 == nil)) &&
					(!(b2 == nil)) &&
					(alHead(b1) == 1) &&
					(alHead(b2) == -1) &&
					((alTail(b1) + alTail(b2)) == 0)) {
					c := alTail(b2)
					eqLin := xanLinSub(xanLinVar(mv), xanLinVarC(vo, c))
					if (side == 1) {
						return eqLin
					} else {
						return xanLinNeg(eqLin)
					}
				} else {
					return nil
				}
			}
		}
	}
}

// Kernel mul-sq step: a square term x*x of an integer x yields -mv <= 0 (nil rejects).
func xanKCgMulSq(st any, terms any) any {
	mv := nth(1, st)
	if (!(numberp(mv) && alHas(terms, mv))) {
		return nil
	} else {
		td := alGet(terms, mv)
		if (alEq(alAt(td, 0), alSym("mul")) &&
			(alAt(td, 1) == alAt(td, 2)) &&
			alTruthy(xanTermIsIntP(alAt(td, 1), terms))) {
			return xanLinVarC(mv, -1)
		} else {
			return nil
		}
	}
}

// Kernel fdiv-c step: one side (w = 1 or 2) of the floor-division-by-constant bracket for qv = floor(va / d).
func xanKCgFdivC(st any, terms any) any {
	qv := nth(1, st)
	w := nth(2, st)
	if (!(numberp(qv) && alHas(terms, qv) && numberp(w) && ((w == 1) || (w == 2)))) {
		return nil
	} else {
		td := alGet(terms, qv)
		if (!(alEq(alAt(td, 0), alSym("fdiv-c")))) {
			return nil
		} else {
			va := alAt(td, 1)
			d := alAt(td, 2)
			if ((!(alTruthy(xanTermIsIntP(va, terms)))) || (!numberp(d)) || (d == 0)) {
				return nil
			} else if (d > 0) {
				if (w == 1) {
					return xanLinSub(xanLinVarC(qv, d), xanLinVar(va))
				} else {
					return xanLinAdd(xanLinSub(xanLinVar(va), xanLinVarC(qv, d)), xanLinConst((1 - d)))
				}
			} else if (w == 1) {
				return xanLinSub(xanLinVar(va), xanLinVarC(qv, d))
			} else {
				return xanLinAdd(xanLinSub(xanLinVarC(qv, d), xanLinVar(va)), xanLinConst((d + 1)))
			}
		}
	}
}

// Kernel fmod-c step: one of the four (w = 1..4) floor-mod-by-constant facts linking rv, qv = floor(va / d) and va.
func xanKCgFmodC(st any, terms any) any {
	rv := nth(1, st)
	qv := nth(2, st)
	w := nth(3, st)
	if (!(numberp(rv) &&
		numberp(qv) &&
		alHas(terms, rv) &&
		alHas(terms, qv) &&
		numberp(w) &&
		(w >= 1) &&
		(w <= 4))) {
		return nil
	} else {
		tr := alGet(terms, rv)
		tq := alGet(terms, qv)
		if (!(alEq(alAt(tr, 0), alSym("fmod-c")) &&
			alEq(alAt(tq, 0), alSym("fdiv-c")) &&
			(alAt(tr, 1) == alAt(tq, 1)) &&
			alTruthy(xanTermIsIntP(alAt(tr, 1), terms)) &&
			numberp(alAt(tr, 2)) &&
			numberp(alAt(tq, 2)) &&
			(alAt(tr, 2) == alAt(tq, 2)) &&
			(!(alAt(tr, 2) == 0)))) {
			return nil
		} else {
			va := alAt(tr, 1)
			d := alAt(tr, 2)
			if (w == 1) {
				return xanLinAdd(xanLinDiff(rv, va), xanLinVarC(qv, d))
			} else if (w == 2) {
				return xanLinSub(xanLinDiff(va, rv), xanLinVarC(qv, d))
			} else if (w == 3) {
				if (d > 0) {
					return xanLinVarC(rv, -1)
				} else {
					return xanLinVar(rv)
				}
			} else {
				if (d > 0) {
					return xanLinAdd(xanLinVar(rv), xanLinConst((1 - d)))
				} else {
					return xanLinAdd(xanLinVarC(rv, -1), xanLinConst((d + 1)))
				}
			}
		}
	}
}

// Kernel fdiv-var step: (fdiv-var qv rv pv idx-sign which) floor division by a sign-bounded variable divisor.
func xanKCgFdivVar(st any, bank any, bankN any, terms any) any {
	qv := nth(1, st)
	rv := nth(2, st)
	pv := nth(3, st)
	isign := nth(4, st)
	w := nth(5, st)
	if (!(numberp(qv) &&
		numberp(rv) &&
		numberp(pv) &&
		alHas(terms, qv) &&
		alHas(terms, rv) &&
		alHas(terms, pv) &&
		numberp(isign) &&
		(isign >= 0) &&
		(isign < bankN) &&
		numberp(w) &&
		(w >= 1) &&
		(w <= 4))) {
		return nil
	} else {
		tq := alGet(terms, qv)
		tr := alGet(terms, rv)
		tp := alGet(terms, pv)
		if (!(alEq(alAt(tq, 0), alSym("fdiv")) &&
			alEq(alAt(tr, 0), alSym("fmod")) &&
			alEq(alAt(tp, 0), alSym("mul")) &&
			(alAt(tq, 1) == alAt(tr, 1)) &&
			(alAt(tq, 2) == alAt(tr, 2)) &&
			(alAt(tp, 1) == qv) &&
			(alAt(tp, 2) == alAt(tq, 2)) &&
			alTruthy(xanTermIsIntP(alAt(tq, 1), terms)) &&
			alTruthy(xanTermIsIntP(alAt(tq, 2), terms)))) {
			return nil
		} else {
			va := alAt(tq, 1)
			vd := alAt(tq, 2)
			sb := xanKExtractUnitBound(alGet(bank, isign), vd)
			isPos := ((!(sb == nil)) && (alHead(sb) == -1) && (alTail(sb) >= 1))
			isNeg := ((!(sb == nil)) && (alHead(sb) == 1) && (alTail(sb) >= 1))
			if (!(alTruthy(isPos) || alTruthy(isNeg))) {
				return nil
			} else if (w == 1) {
				return xanLinSub(xanLinAdd(xanLinVar(pv), xanLinVar(rv)), xanLinVar(va))
			} else if (w == 2) {
				return xanLinSub(xanLinVar(va), xanLinAdd(xanLinVar(pv), xanLinVar(rv)))
			} else if (w == 3) {
				if alTruthy(isPos) {
					return xanLinVarC(rv, -1)
				} else {
					return xanLinVar(rv)
				}
			} else {
				if alTruthy(isPos) {
					return xanLinLt(rv, vd)
				} else {
					return xanLinLt(vd, rv)
				}
			}
		}
	}
}

// Kernel poly-eq / teq-le steps: an equality v1 = v2 justified by polynomial definitions or a term-equality proof.
func xanKCgEqStep(st any, tag any, bank any, bankN any, hypsLe any, hypsTeq any, terms any, depth any) any {
	v1 := nth(1, st)
	v2 := nth(2, st)
	pf := nth(3, st)
	side := nth(4, st)
	if (numberp(side) &&
		((side == 1) || (side == -1)) &&
		alTruthy(func() any {
			if alEq(tag, alSym("poly-eq")) {
				return alAnd(
					xanProperListP(pf),
					func() any {
						return xanKCheckPolyDefEq(bank, bankN, terms, v1, v2, pf)
					},
				)
			} else {
				return alAnd(
					xanTermIsIntP(v1, terms),
					func() any {
						return alAnd(
							xanTermIsIntP(v2, terms),
							func() any {
								return xanKCheckTeq(hypsLe, hypsTeq, terms, pf, v1, v2, alWrap((depth + 1)))
							},
						)
					},
				)
			}
		}())) {
		if (side == 1) {
			return xanLinDiff(v1, v2)
		} else {
			return xanLinDiff(v2, v1)
		}
	} else {
		return nil
	}
}

// Derive the linear fact of one certificate step against the current bank, or nil when the kernel rejects it.
func xanKCgStep(st any, bank any, bankN any, hypsLe any, hypsTeq any, terms any, depth any) any {
	tag := func() any { if (pairp(st) && alTruthy(xanProperListP(st))) { return alHead(st) }; return nil }()
	n := func() any { if (pairp(st) && alTruthy(xanProperListP(st))) { return xanProperListLen(st) }; return 0 }()
	if (alEq(tag, alSym("comb")) &&
		(n == 2) &&
		pairp(alHead(alTail(st))) &&
		alTruthy(xanProperListP(alHead(alTail(st))))) {
		cr := xanKEvalComb(alHead(alTail(st)), bank, bankN, xanLinConst(0))
		if (alHead(cr) == nil) {
			return nil
		} else {
			return alTail(cr)
		}
	} else if (alEq(tag, alSym("div")) && (n == 3)) {
		idx := nth(1, st)
		d := nth(2, st)
		if (!(numberp(idx) && numberp(d) && (idx >= 0) && (idx < bankN) && (d > 0))) {
			return nil
		} else {
			return xanLinCgDiv(alGet(bank, idx), d)
		}
	} else if (alEq(tag, alSym("mccormick")) && (n == 4)) {
		return xanKCgMccormick(st, bank, bankN, terms)
	} else if (alEq(tag, alSym("mul-const")) && (n == 6)) {
		return xanKCgMulConst(st, bank, bankN, terms)
	} else if (alEq(tag, alSym("mul-sq")) && (n == 2)) {
		return xanKCgMulSq(st, terms)
	} else if (alEq(tag, alSym("fdiv-c")) && (n == 3)) {
		return xanKCgFdivC(st, terms)
	} else if (alEq(tag, alSym("fmod-c")) && (n == 4)) {
		return xanKCgFmodC(st, terms)
	} else if (alEq(tag, alSym("fdiv-var")) && (n == 6)) {
		return xanKCgFdivVar(st, bank, bankN, terms)
	} else if ((alEq(tag, alSym("poly-eq")) || alEq(tag, alSym("teq-le"))) && (n == 5)) {
		return xanKCgEqStep(st, tag, bank, bankN, hypsLe, hypsTeq, terms, depth)
	} else {
		return nil
	}
}

// Zero-trust kernel step replayer verifying comb, div, mccormick, mul-const, mul-sq, fdiv/fmod, poly-eq, and teq-le deductions.
func xanKReplayCg(steps any, bank any, bankN any, hypsLe any, hypsTeq any, terms any, depth any) any {
	if (steps == nil) {
		return alCons(true, alCons(bankN, bank))
	} else if (!pairp(steps)) {
		return alCons(nil, nil)
	} else {
		res := xanKCgStep(alHead(steps), bank, bankN, hypsLe, hypsTeq, terms, depth)
		if (res == nil) {
			return alCons(nil, nil)
		} else {
			return xanKReplayCg(
				alTail(steps),
				alPut(bank, bankN, res),
				alWrap((bankN + 1)),
				hypsLe,
				hypsTeq,
				terms,
				depth,
			)
		}
	}
}

// Index the immutable hypothesis list directly for the sparse, no-derivation proof path.
// local
func xanKHypAt(hyps []any, idx int64) any {
	if (hyps == nil) {
		return nil
	} else if (idx == 0) {
		return alHead(hyps)
	} else {
		return xanKHypAt(alTail(hyps), alWrap((idx - 1)))
	}
}

// Replay a single combination using the same positive integral weights and exact linear arithmetic as the bank.
// local
func xanKCombHyps(weights []any, hyps []any, n int64, acc any) struct{ Head bool; Tail any } {
	if (weights == nil) {
		return struct{ Head bool; Tail any }{Head: true, Tail: acc}
	} else {
		p := alHead(weights)
		if (!(pairp(p) &&
			numberp(alHead(p)) &&
			numberp(alTail(p)) &&
			(alHead(p) >= 0) &&
			(alHead(p) < n) &&
			(alTail(p) > 0))) {
			return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
		} else {
			scaled := xanLinScale(xanKHypAt(hyps, alHead(p)), alTail(p))
			return xanKCombHyps(alTail(weights), hyps, n, xanLinAdd(acc, scaled))
		}
	}
}

// Main Zero-Trust Proof Kernel Entrypoint
func xanKCheckRefutation(hypsLe any, hypsTeq any, hypsTne any, terms any, cert any, depth any) any {
	if ((depth > 64) || (!pairp(cert)) || (!alTruthy(xanProperListP(cert)))) {
		return nil
	} else {
		tag := alHead(cert)
		if (alEq(tag, alSym("cg")) && (xanProperListLen(cert) == 3)) {
			steps := nth(1, cert)
			cidx := nth(2, cert)
			if (!(numberp(cidx) && (cidx >= 0) && alTruthy(xanProperListP(steps)))) {
				return nil
			} else if (steps == nil) {
				return alAnd(
					(cidx < xanProperListLen(hypsLe)),
					func() any {
						return xanLinIsContraP(xanKHypAt(hypsLe, cidx))
					},
				)
			} else if ((alTail(steps) == nil) &&
				pairp(alHead(steps)) &&
				alEq(caar(steps), alSym("comb")) &&
				(xanProperListLen(alHead(steps)) == 2) &&
				(cidx == xanProperListLen(hypsLe))) {
				weights := alHead(alTail(alHead(steps)))
				return alAnd(
					pairp(weights),
					func() any {
						return alAnd(
							xanProperListP(weights),
							func() any {
								return func() any {
									r := xanKCombHyps(weights, hypsLe, cidx, xanLinConst(0))
									return alAnd(alHead(r), func() any { return xanLinIsContraP(alTail(r)) })
								}()
							},
						)
					},
				)
			} else {
				loaded := xanKLoadBank(hypsLe, 0, map[any]any{})
				rr := xanKReplayCg(steps, alTail(loaded), alHead(loaded), hypsLe, hypsTeq, terms, depth)
				return alAnd(
					alHead(rr),
					func() any {
						return alAnd(
							(cidx < alHead(alTail(rr))),
							func() any {
								return xanLinIsContraP(alGet(alTail(alTail(rr)), cidx))
							},
						)
					},
				)
			}
		} else if (alEq(tag, alSym("split")) && (xanProperListLen(cert) == 5)) {
			lexpr := nth(1, cert)
			k := nth(2, cert)
			lcert := nth(3, cert)
			rcert := nth(4, cert)
			if (!(alTruthy(xanLinValidP(lexpr, terms)) && numberp(k))) {
				return nil
			} else {
				leftLe := xanLinAdd(lexpr, xanLinConst((0 - k)))
				rightLe := xanLinAdd(xanLinNeg(lexpr), xanLinConst((k + 1)))
				return alAnd(
					xanKCheckRefutation(alCons(leftLe, hypsLe), hypsTeq, hypsTne, terms, lcert, alWrap((depth + 1))),
					func() any {
						return xanKCheckRefutation(
							alCons(rightLe, hypsLe),
							hypsTeq,
							hypsTne,
							terms,
							rcert,
							alWrap((depth + 1)),
						)
					},
				)
			}
		} else if (alEq(tag, alSym("teq-contra")) && (xanProperListLen(cert) == 4)) {
			t1 := nth(1, cert)
			t2 := nth(2, cert)
			epf := nth(3, cert)
			return alAnd(
				numberp(t1),
				func() any {
					return alAnd(
						numberp(t2),
						func() any {
							return alAnd(
								xanPairMemSymP(hypsTne, t1, t2),
								func() any {
									return xanKCheckTeq(hypsLe, hypsTeq, terms, epf, t1, t2, alWrap((depth + 1)))
								},
							)
						},
					)
				},
			)
		} else if (alEq(tag, alSym("ctor-disjoint")) && (xanProperListLen(cert) == 4)) {
			t1 := nth(1, cert)
			t2 := nth(2, cert)
			epf := nth(3, cert)
			return alAnd(
				numberp(t1),
				func() any {
					return alAnd(
						numberp(t2),
						func() any {
							return alAnd(
								xanTermsDisjointP(t1, t2, terms),
								func() any {
									return xanKCheckTeq(hypsLe, hypsTeq, terms, epf, t1, t2, alWrap((depth + 1)))
								},
							)
						},
					)
				},
			)
		} else {
			return nil
		}
	}
}

// Append a directed equality-proof edge to one node's adjacency list in the CC proof graph.
func xanSAdjAddOne(adj any, a any, b any, pf any) any {
	return alPut(adj, a, alCons(alCons(b, pf), alGet(adj, a)))
}

// Insert a bidirectional equality proof edge (forward and sym) into the CC proof graph.
func xanSAdjAdd(adj any, a any, b any, pf any) any {
	if (a == b) {
		return adj
	} else {
		return xanSAdjAddOne(xanSAdjAddOne(adj, a, b, pf), b, a, []any{alSym("sym"), pf})
	}
}

// Seed the congruence-closure proof graph with all path term-equality hypotheses.
func xanSCcInitHyps(hypsTeq any, adj any) any {
	if (hypsTeq == nil) {
		return adj
	} else {
		p := alHead(hypsTeq)
		return xanSCcInitHyps(alTail(hypsTeq), xanSAdjAdd(adj, alHead(p), alTail(p), []any{alSym("hyp")}))
	}
}

// O(1) amortized two-stack BFS shortest path from src to dst in adj -> proof or nil
func xanSCcBfsStep(edges any, cur int64, pf any, qfront any, qback any, dst int64, adj any, visited XanIntuset) any {
	if (!(edges == nil)) {
		e := alHead(edges)
		nxt := alHead(e)
		epf := alTail(e)
		if alHas(visited, nxt) {
			return xanSCcBfsStep(alTail(edges), cur, pf, qfront, qback, dst, adj, visited)
		} else {
			npf := func() any { if alEq(alHead(pf), alSym("refl")) { return epf }; return []any{alSym("trans"), cur, pf, epf} }()
			if (nxt == dst) {
				return npf
			} else {
				return xanSCcBfsStep(
					alTail(edges),
					cur,
					pf,
					qfront,
					alCons(alCons(nxt, npf), qback),
					dst,
					adj,
					alPut(visited, nxt, true),
				)
			}
		}
	} else if (!(qfront == nil)) {
		item := alHead(qfront)
		ncur := alHead(item)
		npf := alTail(item)
		if (ncur == dst) {
			return npf
		} else {
			return xanSCcBfsStep(alGet(adj, ncur), ncur, npf, alTail(qfront), qback, dst, adj, visited)
		}
	} else if (!(qback == nil)) {
		nf := reverse(qback)
		item := alHead(nf)
		ncur := alHead(item)
		npf := alTail(item)
		if (ncur == dst) {
			return npf
		} else {
			return xanSCcBfsStep(alGet(adj, ncur), ncur, npf, alTail(nf), nil, dst, adj, visited)
		}
	} else {
		return nil
	}
}

// Query the CC proof graph for a shortest certified term-equality proof between two term IDs.
func xanSCcFindProof(adj any, src any, dst any) any {
	if (src == dst) {
		return []any{alSym("refl"), src}
	} else if ((alLen(adj) == 0) || (alGet(adj, src) == nil) || (alGet(adj, dst) == nil)) {
		return nil
	} else {
		var v0 XanIntuset = alPut(map[any]any{}, src, true)
		return xanSCcBfsStep(alGet(adj, src), src, []any{alSym("refl"), src}, nil, nil, dst, adj, v0)
	}
}

// Add struct-proj edges directly from terms table
func xanSCcAddStructProjs(tids any, terms any, adj any) any {
	if (tids == nil) {
		return adj
	} else {
		tid := alHead(tids)
		td := alGet(terms, tid)
		if (alEq(alAt(td, 0), alSym("app")) &&
			pairp(alAt(td, 1)) &&
			alEq(alHead(alAt(td, 1)), alSym("sget")) &&
			(xanProperListLen(alAt(td, 2)) == 1)) {
			op := alTail(alAt(td, 1))
			sn := alHead(op)
			fi := alTail(op)
			arg := alHead(alAt(td, 2))
			if alHas(terms, arg) {
				da := alGet(terms, arg)
				if (alEq(alAt(da, 0), alSym("app")) &&
					pairp(alAt(da, 1)) &&
					alEq(alHead(alAt(da, 1)), alSym("smake")) &&
					alEq(alTail(alAt(da, 1)), sn) &&
					(fi < xanProperListLen(alAt(da, 2)))) {
					return xanSCcAddStructProjs(
						alTail(tids),
						terms,
						xanSAdjAdd(adj, tid, nth(fi, alAt(da, 2)), []any{alSym("struct-proj"), fi}),
					)
				} else {
					return xanSCcAddStructProjs(alTail(tids), terms, adj)
				}
			} else {
				return xanSCcAddStructProjs(alTail(tids), terms, adj)
			}
		} else {
			return xanSCcAddStructProjs(alTail(tids), terms, adj)
		}
	}
}

// Group app terms by (op . kind), preserving deterministic first-seen tid order (never merging distinct kinds).
func xanSCcGroupAppsLoop(tids any, terms any, acc any, opOrder any) any {
	if (tids == nil) {
		return alCons(acc, opOrder)
	} else {
		tid := alHead(tids)
		td := alGet(terms, tid)
		if alEq(alAt(td, 0), alSym("app")) {
			key := alCons(alAt(td, 1), alAt(td, 3))
			old := alGet(acc, key)
			ord1 := func() any { if (old == nil) { return alCons(key, opOrder) }; return opOrder }()
			return xanSCcGroupAppsLoop(alTail(tids), terms, alPut(acc, key, alCons(tid, old)), ord1)
		} else {
			return xanSCcGroupAppsLoop(alTail(tids), terms, acc, opOrder)
		}
	}
}

// Keep only operator buckets with at least two application terms since singleton buckets can never form a congruence pair.
func xanSCcMultiBuckets(ks any, opmap any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		b := alGet(opmap, alHead(ks))
		if (pairp(b) && pairp(alTail(b))) {
			return xanSCcMultiBuckets(alTail(ks), opmap, alCons(reverse(b), acc))
		} else {
			return xanSCcMultiBuckets(alTail(ks), opmap, acc)
		}
	}
}

// Group application term IDs by operator symbol and discard singletons to accelerate congruence-closure pair scanning.
func xanSCcBuildBuckets(tids any, terms any) any {
	gr := xanSCcGroupAppsLoop(tids, terms, map[any]any{}, nil)
	return xanSCcMultiBuckets(alTail(gr), alHead(gr), nil)
}

// Congruence closure step over app terms
// Collect CC equality proofs for every corresponding pair of arguments to derive a 'congr edge.
func xanSCcArgsProofs(a1 any, a2 any, adj any, acc any) any {
	if ((a1 == nil) && (a2 == nil)) {
		return alCons(true, reverse(acc))
	} else if ((a1 == nil) || (a2 == nil)) {
		return alCons(nil, nil)
	} else {
		p := xanSCcFindProof(adj, alHead(a1), alHead(a2))
		if (p == nil) {
			return alCons(nil, nil)
		} else {
			return xanSCcArgsProofs(alTail(a1), alTail(a2), adj, alCons(p, acc))
		}
	}
}

// Propagate ADT constructor injectivity by adding 'ctor-inj proof edges between fields of equal constructor terms.
func xanSCcInjFields(c1 any, c2 any, a1 any, a2 any, idx any, eqC any, adj any, changed any) any {
	if ((a1 == nil) || (a2 == nil)) {
		return alCons(adj, changed)
	} else {
		u1 := alHead(a1)
		u2 := alHead(a2)
		if (xanSCcFindProof(adj, u1, u2) == nil) {
			return xanSCcInjFields(
				c1,
				c2,
				alTail(a1),
				alTail(a2),
				alWrap((idx + 1)),
				eqC,
				xanSAdjAdd(adj, u1, u2, []any{alSym("ctor-inj"), c1, c2, idx, eqC}),
				true,
			)
		} else {
			return xanSCcInjFields(c1, c2, alTail(a1), alTail(a2), alWrap((idx + 1)), eqC, adj, changed)
		}
	}
}

// Check one pair of matching-operator app terms for constructor injectivity or congruence closure.
func xanSCcPairStep(id1 any, d1 any, rest any, terms any, adj any, changed any) any {
	if (rest == nil) {
		return alCons(adj, changed)
	} else {
		id2 := alHead(rest)
		d2 := alGet(terms, id2)
		existing := xanSCcFindProof(adj, id1, id2)
		if (!(existing == nil)) {
			if (pairp(alAt(d1, 1)) && alEq(alHead(alAt(d1, 1)), alSym("ctor"))) {
				ir := xanSCcInjFields(id1, id2, alAt(d1, 2), alAt(d2, 2), 0, existing, adj, changed)
				return xanSCcPairStep(id1, d1, alTail(rest), terms, alHead(ir), alTail(ir))
			} else {
				return xanSCcPairStep(id1, d1, alTail(rest), terms, adj, changed)
			}
		} else {
			ar := xanSCcArgsProofs(alAt(d1, 2), alAt(d2, 2), adj, nil)
			if alTruthy(alHead(ar)) {
				return xanSCcPairStep(
					id1,
					d1,
					alTail(rest),
					terms,
					xanSAdjAdd(adj, id1, id2, []any{alSym("congr"), alTail(ar)}),
					true,
				)
			} else {
				return xanSCcPairStep(id1, d1, alTail(rest), terms, adj, changed)
			}
		}
	}
}

// Run one pairwise congruence-discovery pass over a single operator bucket, adding newly justified equality edges to `adj`.
func xanSCcRoundBucket(tids any, terms any, adj any, changed any) any {
	if ((tids == nil) || (alTail(tids) == nil)) {
		return alCons(adj, changed)
	} else {
		id1 := alHead(tids)
		d1 := alGet(terms, id1)
		pr := xanSCcPairStep(id1, d1, alTail(tids), terms, adj, changed)
		return xanSCcRoundBucket(alTail(tids), terms, alHead(pr), alTail(pr))
	}
}

// Execute one congruence-closure round across all multi-term operator buckets and report whether any equality was added.
func xanSCcRoundBuckets(buckets any, terms any, adj any, changed any) any {
	if (buckets == nil) {
		return alCons(adj, changed)
	} else {
		br := xanSCcRoundBucket(alHead(buckets), terms, adj, changed)
		return xanSCcRoundBuckets(alTail(buckets), terms, alHead(br), alTail(br))
	}
}

// Repeat bucketed congruence-closure rounds up to `rounds` iterations until a fixed point is reached.
func xanSCcSaturateBuckets(buckets any, terms any, adj any, rounds any) any {
	if ((buckets == nil) || (rounds <= 0)) {
		return adj
	} else {
		r := xanSCcRoundBuckets(buckets, terms, adj, nil)
		if (alTail(r) == nil) {
			return alHead(r)
		} else {
			return xanSCcSaturateBuckets(buckets, terms, alHead(r), alWrap((rounds - 1)))
		}
	}
}

// Scan disequality hypotheses for any pair proved equal in CC, emitting a 'teq-contra certificate.
func xanSCcCheckTne(hypsTne any, adj any) any {
	if (hypsTne == nil) {
		return nil
	} else {
		p := alHead(hypsTne)
		pf := xanSCcFindProof(adj, alHead(p), alTail(p))
		if (!(pf == nil)) {
			return []any{alSym("teq-contra"), alHead(p), alTail(p), pf}
		} else {
			return xanSCcCheckTne(alTail(hypsTne), adj)
		}
	}
}

// Search for a CC equality proof between one term and any later semantically disjoint term.
func xanSCcCheckDisjointInner(id1 any, rest any, terms any, adj any) any {
	if (rest == nil) {
		return nil
	} else {
		id2 := alHead(rest)
		if alTruthy(xanTermsDisjointP(id1, id2, terms)) {
			pf := xanSCcFindProof(adj, id1, id2)
			if (!(pf == nil)) {
				return []any{alSym("ctor-disjoint"), id1, id2, pf}
			} else {
				return xanSCcCheckDisjointInner(id1, alTail(rest), terms, adj)
			}
		} else {
			return xanSCcCheckDisjointInner(id1, alTail(rest), terms, adj)
		}
	}
}

// Check all pairs in a term list for disjoint-constructor/constant conflicts connected in the congruence graph.
func xanSCcCheckDisjointList(tids any, terms any, adj any) any {
	if ((tids == nil) || (alTail(tids) == nil)) {
		return nil
	} else {
		r := xanSCcCheckDisjointInner(alHead(tids), alTail(tids), terms, adj)
		if (!(r == nil)) {
			return r
		} else {
			return xanSCcCheckDisjointList(alTail(tids), terms, adj)
		}
	}
}

// Scan all term pairs for a CC equality between distinct constructors/literals, emitting 'ctor-disjoint.
func xanSCcCheckDisjoint(tids any, terms any, adj any) any {
	if (alLen(adj) == 0) {
		return nil
	} else {
		return xanSCcCheckDisjointList(mapKeys(adj), terms, adj)
	}
}

// Collect connected int pairs from CC to bridge into LIA
func xanSCcCollectIntEqsInner(id1 any, rest any, terms any, adj any, acc any) any {
	if (rest == nil) {
		return acc
	} else {
		id2 := alHead(rest)
		if alTruthy(xanTermIsIntP(id2, terms)) {
			pf := xanSCcFindProof(adj, id1, id2)
			if (!(pf == nil)) {
				return xanSCcCollectIntEqsInner(id1, alTail(rest), terms, adj, alCons([]any{id1, id2, pf}, acc))
			} else {
				return xanSCcCollectIntEqsInner(id1, alTail(rest), terms, adj, acc)
			}
		} else {
			return xanSCcCollectIntEqsInner(id1, alTail(rest), terms, adj, acc)
		}
	}
}

// Collect integer-typed term pairs made equal by congruence closure for Nelson-Oppen propagation into the LIA solver.
func xanSCcCollectIntEqsList(tids any, terms any, adj any, acc any) any {
	if ((tids == nil) || (alTail(tids) == nil)) {
		return acc
	} else {
		id1 := alHead(tids)
		if alTruthy(xanTermIsIntP(id1, terms)) {
			return xanSCcCollectIntEqsList(
				alTail(tids),
				terms,
				adj,
				xanSCcCollectIntEqsInner(id1, alTail(tids), terms, adj, acc),
			)
		} else {
			return xanSCcCollectIntEqsList(alTail(tids), terms, adj, acc)
		}
	}
}

// Harvest all CC-proved equalities between integer-typed terms to bridge into the LIA solver.
func xanSCcCollectIntEqs(tids any, terms any, adj any, acc any) any {
	if (alLen(adj) == 0) {
		return acc
	} else {
		return xanSCcCollectIntEqsList(mapKeys(adj), terms, adj, acc)
	}
}

// Solver state: (vec mixes bank-n steps-rev active step-limit)
// The solver never reads bank rows back (live rows travel in `active` as (idx . lin), and the kernel rebuilds its
// own bank from the hypotheses and steps), so only bank-n, the index the next derived row takes, is tracked. Slot 0
// holds the read-only per-refutation term weight table of xan-s-make-mixes.
// Append a derived linear inequality and its kernel-checkable proof step at the next CG bank index.
func xanSEmitStep(st any, step any, lin any) any {
	mixes := alAt(st, 0)
	bn := alAt(st, 1)
	srev := alAt(st, 2)
	act := alAt(st, 3)
	lim := alAt(st, 4)
	return []any{mixes, alWrap((bn + 1)), alCons(step, srev), alCons(alCons(bn, lin), act), lim}
}

// Load inequalities in bank order, or return the first constant contradiction without building its suffix.
// local
func xanSLoadHyps(hyps []any, idx int64, mixes []int64, actRev []any) any {
	if (hyps == nil) {
		return alCons(nil, []any{mixes, idx, nil, reverse(actRev), 6000})
	} else {
		h := alHead(hyps)
		if alTruthy(xanLinIsContraP(h)) {
			return alCons(idx, nil)
		} else {
			return xanSLoadHyps(alTail(hyps), alWrap((idx + 1)), mixes, alCons(alCons(idx, h), actRev))
		}
	}
}

// Inject CC int equalities into CG bank
func xanSInjectCcEqs(eqs any, st any) any {
	if (eqs == nil) {
		return st
	} else {
		e := alHead(eqs)
		v1 := alAt(e, 0)
		v2 := alAt(e, 1)
		pf := alAt(e, 2)
		st1 := xanSEmitStep(st, []any{alSym("teq-le"), v1, v2, pf, 1}, xanLinDiff(v1, v2))
		st2 := xanSEmitStep(st1, []any{alSym("teq-le"), v1, v2, pf, -1}, xanLinDiff(v2, v1))
		return xanSInjectCcEqs(alTail(eqs), st2)
	}
}

// Inject fdiv-c, fmod-c, mul-sq axioms for terms in terms table
// Find the matching constant-divisor 'fdiv-c term ID paired with an 'fmod-c remainder term.
func xanSFindFdivCPair(tids any, terms any, va any, d any) any {
	if (tids == nil) {
		return nil
	} else {
		tid := alHead(tids)
		td := alGet(terms, tid)
		if (alEq(alAt(td, 0), alSym("fdiv-c")) && (alAt(td, 1) == va) && (alAt(td, 2) == d)) {
			return tid
		} else {
			return xanSFindFdivCPair(alTail(tids), terms, va, d)
		}
	}
}

// Emit kernel-checkable mul-sq, fdiv-c, and fmod-c defining inequalities for static nonlinear terms.
func xanSInjectStaticNl(tids any, allTids any, terms any, st any) any {
	if (tids == nil) {
		return st
	} else {
		tid := alHead(tids)
		td := alGet(terms, tid)
		tag := alAt(td, 0)
		if (alEq(tag, alSym("mul")) && (alAt(td, 1) == alAt(td, 2))) {
			return xanSInjectStaticNl(
				alTail(tids),
				allTids,
				terms,
				xanSEmitStep(st, []any{alSym("mul-sq"), tid}, xanLinVarC(tid, -1)),
			)
		} else if alEq(tag, alSym("fdiv-c")) {
			va := alAt(td, 1)
			d := alAt(td, 2)
			if (d == 0) {
				return xanSInjectStaticNl(alTail(tids), allTids, terms, st)
			} else {
				l1 := func() any { if (d > 0) { return xanLinSub(xanLinVarC(tid, d), xanLinVar(va)) }; return xanLinSub(xanLinVar(va), xanLinVarC(tid, d)) }()
				l2 := func() any { if (d > 0) { return xanLinAdd(xanLinSub(xanLinVar(va), xanLinVarC(tid, d)), xanLinConst((1 - d))) }; return xanLinAdd(xanLinSub(xanLinVarC(tid, d), xanLinVar(va)), xanLinConst((d + 1))) }()
				st1 := xanSEmitStep(st, []any{alSym("fdiv-c"), tid, 1}, l1)
				st2 := xanSEmitStep(st1, []any{alSym("fdiv-c"), tid, 2}, l2)
				return xanSInjectStaticNl(alTail(tids), allTids, terms, st2)
			}
		} else if alEq(tag, alSym("fmod-c")) {
			va := alAt(td, 1)
			d := alAt(td, 2)
			qv := func() any { if (d == 0) { return nil }; return xanSFindFdivCPair(allTids, terms, va, d) }()
			if (qv == nil) {
				return xanSInjectStaticNl(alTail(tids), allTids, terms, st)
			} else {
				l1 := xanLinAdd(xanLinDiff(tid, va), xanLinVarC(qv, d))
				l2 := xanLinSub(xanLinDiff(va, tid), xanLinVarC(qv, d))
				l3 := func() any { if (d > 0) { return xanLinVarC(tid, -1) }; return xanLinVar(tid) }()
				l4 := func() any { if (d > 0) { return xanLinAdd(xanLinVar(tid), xanLinConst((1 - d))) }; return xanLinAdd(xanLinVarC(tid, -1), xanLinConst((d + 1))) }()
				st1 := xanSEmitStep(st, []any{alSym("fmod-c"), tid, qv, 1}, l1)
				st2 := xanSEmitStep(st1, []any{alSym("fmod-c"), tid, qv, 2}, l2)
				st3 := xanSEmitStep(st2, []any{alSym("fmod-c"), tid, qv, 3}, l3)
				st4 := xanSEmitStep(st3, []any{alSym("fmod-c"), tid, qv, 4}, l4)
				return xanSInjectStaticNl(alTail(tids), allTids, terms, st4)
			}
		} else {
			return xanSInjectStaticNl(alTail(tids), allTids, terms, st)
		}
	}
}

// GCD normalize active list & deduplicate/subsume identical coeff vectors (keep max c0)
// Rows below the watermark `wm` already passed this loop (gcd 1, neither contradiction nor tautology) and rows are
// immutable, so they are kept as is without recomputing the gcd; every row at or above `wm` is new since that pass.
func xanSGcdNormLoop(act any, mixes any, bn any, srev any, outAct any, wm int64) any {
	if (act == nil) {
		return []any{nil, mixes, bn, srev, reverse(outAct)}
	} else {
		item := alHead(act)
		idx := alHead(item)
		lin := alTail(item)
		if (idx < wm) {
			return xanSGcdNormLoop(alTail(act), mixes, bn, srev, alCons(item, outAct), wm)
		} else if (alTail(lin) == nil) {
			if (alHead(lin) > 0) {
				return []any{idx, mixes, bn, srev, outAct}
			} else {
				return xanSGcdNormLoop(alTail(act), mixes, bn, srev, outAct, wm)
			}
		} else {
			g := xanSCoeffsGcd(alTail(lin), 0)
			if (g > 1) {
				nlin := alCons(xanCeilDiv(alHead(lin), g), xanLinDivCoeffs(alTail(lin), g, nil))
				if (!(alTail(nlin) == nil)) {
					return xanSGcdNormLoop(
						alTail(act),
						mixes,
						alWrap((bn + 1)),
						alCons([]any{alSym("div"), idx, g}, srev),
						alCons(alCons(bn, nlin), outAct),
						wm,
					)
				} else if (alHead(nlin) > 0) {
					return []any{bn, mixes, alWrap((bn + 1)), alCons([]any{alSym("div"), idx, g}, srev), outAct}
				} else {
					return xanSGcdNormLoop(alTail(act), mixes, bn, srev, outAct, wm)
				}
			} else {
				return xanSGcdNormLoop(alTail(act), mixes, bn, srev, alCons(item, outAct), wm)
			}
		}
	}
}

// The exact gcd of a nonempty coefficient list (as xan-lin-coeffs-gcd), stopping at the first unit coefficient or
// unit partial gcd; g is the gcd so far (0 to start).
// local
func xanSCoeffsGcd(cs []any, g any) any {
	if (cs == nil) {
		return g
	} else {
		c := alTail(alHead(cs))
		if (alEq(c, 1) || alEq(c, -1)) {
			return 1
		} else {
			ac := func() any { if (c < 0) { return (0 - c) }; return c }()
			ng := func() any {
				if (g == 0) {
					return ac
				} else if (ac == 0) {
					return g
				} else {
					return xanGcdLoop(g, ac)
				}
			}()
			if (ng == 1) {
				return 1
			} else {
				return xanSCoeffsGcd(alTail(cs), ng)
			}
		}
	}
}

// Pseudo-random direction-hash weight of a small term ID (xorshift-multiply mix).
// local
func xanSVarMix(v int64) int64 {
	x1 := alWrap((alWrap((v + 40503)) * 1024819115206086677))
	x2 := (x1 ^ alShr(x1, 29))
	x3 := alWrap((x2 * 945431628472861957))
	return (x3 ^ alShr(x3, 31))
}

// Fill slots v..n-1 of a weight table with xan-s-var-mix.
// local
// !unique: tb: !i64-vec, -> !i64-vec
func xanSFillMixes(tb []int64, v int64, n int64) []int64 {
	if (v >= n) {
		return tb
	} else {
		return xanSFillMixes(alPut(tb, v, xanSVarMix(v)), alWrap((v + 1)), n)
	}
}

// Per-refutation table of the direction-hash weight of every term ID below n (at least one slot). It rides in solver
// state slot 0, and its length also bounds the term IDs counted in a vector by xan-s-count-signs-fused.
// local
func xanSMakeMixes(n int64) []int64 {
	m := func() any { if (n > 0) { return n }; return 1 }()
	return xanSFillMixes(i64VecMake(m, 0), 0, m)
}

// Linear direction hash sum(c_i * mix(v_i)) of a coefficient vector in wrapping fixnum arithmetic (mix read from the
// table for IDs it covers), so the opposite vector hashes to the exact negation. Returns nil unless every term ID and
// coefficient is an exact integer strictly inside (-2^40, 2^40) (other vectors take the structural path).
// local
func xanSCsHash(cs []any, mixes []int64, h int64) any {
	if (cs == nil) {
		return h
	} else {
		p := alHead(cs)
		v := alHead(p)
		c := alTail(p)
		if (numberp(v) &&
			numberp(c) &&
			(v > -1099511627776) &&
			(v < 1099511627776) &&
			(c > -1099511627776) &&
			(c < 1099511627776)) {
			return xanSCsHash(
				alTail(cs),
				mixes,
				alWrap((h + alWrap((c * func() any { if ((v >= 0) && (v < alLen(mixes))) { return alAt(mixes, v) }; return xanSVarMix(v) }())))),
			)
		} else {
			return nil
		}
	}
}

// True when two small-valued coefficient vectors are identical term by term (exact `equal` on hashed vectors).
// local
func xanSCsEqP(a []any, b []any) bool {
	if (a == nil) {
		return (b == nil)
	} else if (b == nil) {
		return nil
	} else {
		pa := alHead(a)
		pb := alHead(b)
		if ((alHead(pa) == alHead(pb)) && (alTail(pa) == alTail(pb))) {
			return xanSCsEqP(alTail(a), alTail(b))
		} else {
			panic("non-exhaustive")
		}
	}
}

// True when small-valued vector b is exactly the negation of a (same term IDs, opposite coefficients).
// local
func xanSCsNegP(a []any, b []any) bool {
	if (a == nil) {
		return (b == nil)
	} else if (b == nil) {
		return nil
	} else {
		pa := alHead(a)
		pb := alHead(b)
		if ((alHead(pa) == alHead(pb)) && (alWrap((alTail(pa) + alTail(pb))) == 0)) {
			return xanSCsNegP(alTail(a), alTail(b))
		} else {
			panic("non-exhaustive")
		}
	}
}

// Table slot where probing for a vector with direction hash h starts: a final xorshift-multiply avalanche (the linear
// hash keeps the low-bit patterns of its coefficients) masked to the table size.
// local
func xanSSlot(h int64, mask int64) int64 {
	x := alWrap(((h ^ alShr(h, 31)) * 945431628472861957))
	return ((x ^ alShr(x, 29)) & mask)
}

// Smallest power of two m >= 2n (from the given start): an open-addressing table that is at most half full.
// local
func xanSTableSize(n int64, m int64) int64 {
	if (m >= alWrap((2 * n))) {
		return m
	} else {
		return xanSTableSize(n, alWrap((m * 2)))
	}
}

// One open-addressing pass of the direction dedup. Small vectors live in `tbl` (2^k slots, linear probing), each slot
// holding 1 + the position in `rows` of the current best row of one exact coefficient vector (0 = empty slot); any
// other vector keeps its exact structural key in `slow`. A vector and its negation always take the same path. Modes:
// 0 starts row p, 1 probes from slot s for the opposite vector, 2 probes from slot s for the same vector (s2 is where
// the same-vector probe starts). `key-order` collects the slot (or structural key) of every distinct vector, newest
// first.
// local
// !unique: tbl: !i64-vec
func xanSDedupTblLoop(act []any, mixes []int64, p int64, tbl []int64, rows []any, mask int64, slow XanAnyumap, keyOrder []any, mode int64, s int64, s2 int64) any {
	if (act == nil) {
		return alCons(nil, xanSDedupCollect(keyOrder, tbl, rows, slow, nil))
	} else if (mode == 0) {
		item := alHead(act)
		lin := alTail(item)
		cs := alTail(lin)
		hh := xanSCsHash(cs, mixes, 0)
		if (hh == nil) {
			opp := alGet(slow, xanLinNegCoeffs(cs, nil))
			if ((!(opp == nil)) && ((alHead(lin) + alHead(alTail(opp))) > 0)) {
				return alCons(alCons(item, opp), nil)
			} else {
				prev := alGet(slow, cs)
				if (prev == nil) {
					return xanSDedupTblLoop(
						alTail(act),
						mixes,
						alWrap((p + 1)),
						tbl,
						rows,
						mask,
						alPut(slow, cs, item),
						alCons(cs, keyOrder),
						0,
						0,
						0,
					)
				} else if (alHead(lin) > alHead(alTail(prev))) {
					return xanSDedupTblLoop(
						alTail(act),
						mixes,
						alWrap((p + 1)),
						tbl,
						rows,
						mask,
						alPut(slow, cs, item),
						keyOrder,
						0,
						0,
						0,
					)
				} else {
					return xanSDedupTblLoop(alTail(act), mixes, alWrap((p + 1)), tbl, rows, mask, slow, keyOrder, 0, 0, 0)
				}
			}
		} else {
			return xanSDedupTblLoop(
				act,
				mixes,
				p,
				tbl,
				rows,
				mask,
				slow,
				keyOrder,
				1,
				xanSSlot(alWrap((0 - hh)), mask),
				xanSSlot(hh, mask),
			)
		}
	} else if (mode == 1) {
		v := alAt(tbl, s)
		if (v == 0) {
			return xanSDedupTblLoop(act, mixes, p, tbl, rows, mask, slow, keyOrder, 2, s2, s2)
		} else {
			r := alAt(rows, alWrap((v - 1)))
			item := alHead(act)
			if (!(alTruthy(xanSCsNegP(alTail(alTail(r)), alTail(alTail(item)))))) {
				return xanSDedupTblLoop(
					act,
					mixes,
					p,
					tbl,
					rows,
					mask,
					slow,
					keyOrder,
					1,
					(alWrap((s + 1)) & mask),
					s2,
				)
			} else if ((alHead(alTail(item)) + alHead(alTail(r))) > 0) {
				return alCons(alCons(item, r), nil)
			} else {
				return xanSDedupTblLoop(act, mixes, p, tbl, rows, mask, slow, keyOrder, 2, s2, s2)
			}
		}
	} else {
		v := alAt(tbl, s)
		if (v == 0) {
			return xanSDedupTblLoop(
				alTail(act),
				mixes,
				alWrap((p + 1)),
				alPut(tbl, s, alWrap((p + 1))),
				rows,
				mask,
				slow,
				alCons(s, keyOrder),
				0,
				0,
				0,
			)
		} else {
			r := alAt(rows, alWrap((v - 1)))
			item := alHead(act)
			if (!(alTruthy(xanSCsEqP(alTail(alTail(r)), alTail(alTail(item)))))) {
				return xanSDedupTblLoop(
					act,
					mixes,
					p,
					tbl,
					rows,
					mask,
					slow,
					keyOrder,
					2,
					(alWrap((s + 1)) & mask),
					s2,
				)
			} else if (alHead(alTail(item)) > alHead(alTail(r))) {
				return xanSDedupTblLoop(
					alTail(act),
					mixes,
					alWrap((p + 1)),
					alPut(tbl, s, alWrap((p + 1))),
					rows,
					mask,
					slow,
					keyOrder,
					0,
					0,
					0,
				)
			} else {
				return xanSDedupTblLoop(alTail(act), mixes, alWrap((p + 1)), tbl, rows, mask, slow, keyOrder, 0, 0, 0)
			}
		}
	}
}

// Materialize the deduplicated active inequality list (final best row per vector) in first-occurrence order.
// local
// !unique: tbl: !i64-vec
func xanSDedupCollect(keys []any, tbl []int64, rows []any, slow XanAnyumap, acc []any) []any {
	if (keys == nil) {
		return acc
	} else {
		k := alHead(keys)
		row := func() any { if numberp(k) { return alAt(rows, alWrap((alAt(tbl, k) - 1))) }; return alGet(slow, k) }()
		return xanSDedupCollect(alTail(keys), tbl, rows, slow, alCons(row, acc))
	}
}

// Deduplicate active inequalities sharing the same coefficient vector, keeping only the tightest constant term (the
// first row on ties) at the vector's first position. Returns (cons nil rows), or (cons (cons row opp) nil) for the
// first row whose opposite vector's current best makes the constant sum positive.
func xanSDedupActive(act []any, mixes []int64) any {
	n := xanProperListLen(act)
	if (n == 0) {
		return alCons(nil, nil)
	} else {
		m := xanSTableSize(n, 8)
		return xanSDedupTblLoop(
			act,
			mixes,
			0,
			i64VecMake(m, 0),
			alApply(vec, act),
			alWrap((m - 1)),
			map[any]any{},
			nil,
			0,
			0,
			0,
		)
	}
}

// Returns (cons contra-idx-or-nil updated-st); rows of st with bank index below wm are already normalized.
func xanSNormAndDedup(st any, wm int64) any {
	nr := xanSGcdNormLoop(alAt(st, 3), alAt(st, 0), alAt(st, 1), alAt(st, 2), nil, wm)
	if (!(alAt(nr, 0) == nil)) {
		return alCons(alAt(nr, 0), []any{alAt(nr, 1), alAt(nr, 2), alAt(nr, 3), nil, alAt(st, 4)})
	} else {
		dr := xanSDedupActive(alAt(nr, 4), alAt(st, 0))
		if (!(alHead(dr) == nil)) {
			pair := alHead(dr)
			it1 := alHead(pair)
			it2 := alTail(pair)
			bn := alAt(nr, 2)
			step := []any{alSym("comb"), []any{alCons(alHead(it1), 1), alCons(alHead(it2), 1)}}
			return alCons(bn, []any{alAt(nr, 1), alWrap((bn + 1)), alCons(step, alAt(nr, 3)), nil, alAt(st, 4)})
		} else {
			return alCons(nil, []any{alAt(nr, 1), alAt(nr, 2), alAt(nr, 3), alTail(dr), alAt(st, 4)})
		}
	}
}

// Collect tightest unit single-var bounds from active:
// lo-map: v -> (cons k idx) meaning -v + k <= 0 (v >= k)
// hi-map: v -> (cons k idx) meaning  v + k <= 0 (v <= -k)
func xanSCollectBounds(act []any, lom XanIntanyumap, him XanIntanyumap) any {
	if (act == nil) {
		return alCons(lom, him)
	} else {
		item := alHead(act)
		idx := alHead(item)
		lin := alTail(item)
		cs := alTail(lin)
		if (pairp(cs) && (alTail(cs) == nil)) {
			v := alHead(alHead(cs))
			s := alTail(alHead(cs))
			k := alHead(lin)
			if (s == -1) {
				old := alGet(lom, v)
				if ((old == nil) || (k > alHead(old))) {
					return xanSCollectBounds(alTail(act), alPut(lom, v, alCons(k, idx)), him)
				} else {
					return xanSCollectBounds(alTail(act), lom, him)
				}
			} else if (s == 1) {
				old := alGet(him, v)
				if ((old == nil) || (k > alHead(old))) {
					return xanSCollectBounds(alTail(act), lom, alPut(him, v, alCons(k, idx)))
				} else {
					return xanSCollectBounds(alTail(act), lom, him)
				}
			} else {
				return xanSCollectBounds(alTail(act), lom, him)
			}
		} else {
			return xanSCollectBounds(alTail(act), lom, him)
		}
	}
}

// Emit McCormick + mul-const + fdiv-var steps using discovered bounds
// Emit one McCormick bilinear envelope inequality for a 'mul term from a pair of unit bounds on its factors.
func xanSEmitOneMccormick(mv any, va any, vb any, b1 any, s1 any, b2 any, s2 any, st any, done any) any {
	if ((b1 == nil) || (b2 == nil)) {
		return alCons(st, done)
	} else {
		i1 := alTail(b1)
		k1 := alHead(b1)
		i2 := alTail(b2)
		k2 := alHead(b2)
		dk := alCat("mc:", alStr(mv), ":", alStr(i1), ":", alStr(i2))
		if alHas(done, dk) {
			return alCons(st, done)
		} else {
			l0 := xanLinConst((0 - (k1 * k2)))
			l1 := xanLinAdd(l0, xanLinVarC(mv, (0 - (s1 * s2))))
			l2 := xanLinAdd(l1, xanLinVarC(va, (0 - (s1 * k2))))
			l3 := xanLinAdd(l2, xanLinVarC(vb, (0 - (s2 * k1))))
			st1 := xanSEmitStep(st, []any{alSym("mccormick"), mv, i1, i2}, l3)
			return alCons(st1, alPut(done, dk, true))
		}
	}
}

// Locate the paired 'fmod remainder and 'mul quotient*divisor terms for a variable-divisor 'fdiv term.
func xanSFindFmodAndMul(tids any, terms any, va any, vd any, qv any) any {
	return xanSFindFmodAndMulLoop(tids, terms, va, vd, qv, nil, nil)
}

// Scan term descriptors to match 'fmod(a, d) and 'mul(q, d) for a variable floor-division term.
func xanSFindFmodAndMulLoop(tids any, terms any, va any, vd any, qv any, rv any, pv any) any {
	if (tids == nil) {
		return alCons(rv, pv)
	} else {
		tid := alHead(tids)
		td := alGet(terms, tid)
		tag := alAt(td, 0)
		nrv := func() any { if ((rv == nil) && alEq(tag, alSym("fmod")) && (alAt(td, 1) == va) && (alAt(td, 2) == vd)) { return tid }; return rv }()
		npv := func() any { if ((pv == nil) && alEq(tag, alSym("mul")) && (alAt(td, 1) == qv) && (alAt(td, 2) == vd)) { return tid }; return pv }()
		return xanSFindFmodAndMulLoop(alTail(tids), terms, va, vd, qv, nrv, npv)
	}
}

// Emit mul-const, McCormick bilinear envelopes, and variable-divisor fdiv-var axioms using discovered unit bounds.
func xanSEnrichNl(tids any, allTids any, terms any, lom any, him any, st any, done any) any {
	if (tids == nil) {
		return alCons(st, done)
	} else {
		tid := alHead(tids)
		td := alGet(terms, tid)
		tag := alAt(td, 0)
		if alEq(tag, alSym("mul")) {
			va := alAt(td, 1)
			vb := alAt(td, 2)
			loa := alGet(lom, va)
			hia := alGet(him, va)
			lob := alGet(lom, vb)
			hib := alGet(him, vb)
			r0 := func() any {
				if ((!(loa == nil)) &&
					(!(hia == nil)) &&
					((alHead(loa) + alHead(hia)) == 0) &&
					(!(alHas(done, alCat("mc0:", alStr(tid)))))) {
					c := alHead(loa)
					eqLin := xanLinSub(xanLinVar(tid), xanLinVarC(vb, c))
					s1 := xanSEmitStep(st, []any{alSym("mul-const"), tid, 0, alTail(hia), alTail(loa), 1}, eqLin)
					s2 := xanSEmitStep(
						s1,
						[]any{alSym("mul-const"), tid, 0, alTail(hia), alTail(loa), -1},
						xanLinNeg(eqLin),
					)
					return alCons(s2, alPut(done, alCat("mc0:", alStr(tid)), true))
				} else {
					return alCons(st, done)
				}
			}()
			r1 := func() any {
				if ((!(lob == nil)) &&
					(!(hib == nil)) &&
					((alHead(lob) + alHead(hib)) == 0) &&
					(!(alHas(alTail(r0), alCat("mc1:", alStr(tid)))))) {
					c := alHead(lob)
					eqLin := xanLinSub(xanLinVar(tid), xanLinVarC(va, c))
					s1 := xanSEmitStep(alHead(r0), []any{alSym("mul-const"), tid, 1, alTail(hib), alTail(lob), 1}, eqLin)
					s2 := xanSEmitStep(
						s1,
						[]any{alSym("mul-const"), tid, 1, alTail(hib), alTail(lob), -1},
						xanLinNeg(eqLin),
					)
					return alCons(s2, alPut(alTail(r0), alCat("mc1:", alStr(tid)), true))
				} else {
					return r0
				}
			}()
			r2 := xanSEmitOneMccormick(tid, va, vb, loa, -1, lob, -1, alHead(r1), alTail(r1))
			r3 := xanSEmitOneMccormick(tid, va, vb, hia, 1, hib, 1, alHead(r2), alTail(r2))
			r4 := xanSEmitOneMccormick(tid, va, vb, loa, -1, hib, 1, alHead(r3), alTail(r3))
			r5 := xanSEmitOneMccormick(tid, va, vb, hia, 1, lob, -1, alHead(r4), alTail(r4))
			return xanSEnrichNl(alTail(tids), allTids, terms, lom, him, alHead(r5), alTail(r5))
		} else if alEq(tag, alSym("fdiv")) {
			va := alAt(td, 1)
			vd := alAt(td, 2)
			lod := alGet(lom, vd)
			hid := alGet(him, vd)
			isPos := ((!(lod == nil)) && (alHead(lod) >= 1))
			isNeg := ((!(hid == nil)) && (alHead(hid) >= 1))
			dk := alCat("fdv:", alStr(tid))
			if ((alTruthy(isPos) || alTruthy(isNeg)) && (!(alHas(done, dk)))) {
				rp := xanSFindFmodAndMul(allTids, terms, va, vd, tid)
				rv := alHead(rp)
				pv := alTail(rp)
				if ((rv == nil) || (pv == nil)) {
					return xanSEnrichNl(alTail(tids), allTids, terms, lom, him, st, done)
				} else {
					isign := func() any { if alTruthy(isPos) { return alTail(lod) }; return alTail(hid) }()
					l1 := xanLinSub(xanLinAdd(xanLinVar(pv), xanLinVar(rv)), xanLinVar(va))
					l2 := xanLinSub(xanLinVar(va), xanLinAdd(xanLinVar(pv), xanLinVar(rv)))
					l3 := func() any { if alTruthy(isPos) { return xanLinVarC(rv, -1) }; return xanLinVar(rv) }()
					l4 := func() any { if alTruthy(isPos) { return xanLinLt(rv, vd) }; return xanLinLt(vd, rv) }()
					s1 := xanSEmitStep(st, []any{alSym("fdiv-var"), tid, rv, pv, isign, 1}, l1)
					s2 := xanSEmitStep(s1, []any{alSym("fdiv-var"), tid, rv, pv, isign, 2}, l2)
					s3 := xanSEmitStep(s2, []any{alSym("fdiv-var"), tid, rv, pv, isign, 3}, l3)
					s4 := xanSEmitStep(s3, []any{alSym("fdiv-var"), tid, rv, pv, isign, 4}, l4)
					return xanSEnrichNl(alTail(tids), allTids, terms, lom, him, s4, alPut(done, dk, true))
				}
			} else {
				return xanSEnrichNl(alTail(tids), allTids, terms, lom, him, st, done)
			}
		} else {
			return xanSEnrichNl(alTail(tids), allTids, terms, lom, him, st, done)
		}
	}
}

// One open-addressing pass of the equality-pair search, keyed exactly like `xan-s-dedup-tbl-loop` (same modes): a row
// whose opposite vector is stored with the negated constant pairs with it (and is not stored); any other row is stored
// under its vector, replacing an earlier row with the same vector.
// local
// !unique: tbl: !i64-vec
func xanSEqTblLoop(act []any, mixes []int64, p int64, tbl []int64, rows []any, mask int64, slow XanAnyumap, eqs []any, mode int64, s int64, s2 int64) []any {
	if (act == nil) {
		return eqs
	} else if (mode == 0) {
		it := alHead(act)
		lin := alTail(it)
		cs := alTail(lin)
		hh := xanSCsHash(cs, mixes, 0)
		if (hh == nil) {
			hit := alGet(slow, xanLinNegCoeffs(cs, nil))
			if ((!(hit == nil)) && ((alHead(lin) + alHead(alTail(hit))) == 0)) {
				return xanSEqTblLoop(
					alTail(act),
					mixes,
					alWrap((p + 1)),
					tbl,
					rows,
					mask,
					slow,
					alCons(alCons(it, hit), eqs),
					0,
					0,
					0,
				)
			} else {
				return xanSEqTblLoop(
					alTail(act),
					mixes,
					alWrap((p + 1)),
					tbl,
					rows,
					mask,
					alPut(slow, cs, it),
					eqs,
					0,
					0,
					0,
				)
			}
		} else {
			return xanSEqTblLoop(
				act,
				mixes,
				p,
				tbl,
				rows,
				mask,
				slow,
				eqs,
				1,
				xanSSlot(alWrap((0 - hh)), mask),
				xanSSlot(hh, mask),
			)
		}
	} else if (mode == 1) {
		v := alAt(tbl, s)
		if (v == 0) {
			return xanSEqTblLoop(act, mixes, p, tbl, rows, mask, slow, eqs, 2, s2, s2)
		} else {
			r := alAt(rows, alWrap((v - 1)))
			it := alHead(act)
			if (!(alTruthy(xanSCsNegP(alTail(alTail(r)), alTail(alTail(it)))))) {
				return xanSEqTblLoop(act, mixes, p, tbl, rows, mask, slow, eqs, 1, (alWrap((s + 1)) & mask), s2)
			} else if ((alHead(alTail(it)) + alHead(alTail(r))) == 0) {
				return xanSEqTblLoop(
					alTail(act),
					mixes,
					alWrap((p + 1)),
					tbl,
					rows,
					mask,
					slow,
					alCons(alCons(it, r), eqs),
					0,
					0,
					0,
				)
			} else {
				return xanSEqTblLoop(act, mixes, p, tbl, rows, mask, slow, eqs, 2, s2, s2)
			}
		}
	} else {
		v := alAt(tbl, s)
		if ((v == 0) ||
			alTruthy(xanSCsEqP(alTail(alTail(alAt(rows, alWrap((v - 1))))), alTail(alTail(alHead(act)))))) {
			return xanSEqTblLoop(
				alTail(act),
				mixes,
				alWrap((p + 1)),
				alPut(tbl, s, alWrap((p + 1))),
				rows,
				mask,
				slow,
				eqs,
				0,
				0,
				0,
			)
		} else {
			return xanSEqTblLoop(act, mixes, p, tbl, rows, mask, slow, eqs, 2, (alWrap((s + 1)) & mask), s2)
		}
	}
}

// Match normalized inequalities by coefficient direction. Dedup leaves at most one row per direction,
// so the constant need not be part of the key, but must be compared exactly before returning a pair.
// local
func xanSFindEqPairs(act []any, mixes []int64) []any {
	n := xanProperListLen(act)
	if (n == 0) {
		return nil
	} else {
		m := xanSTableSize(n, 8)
		return xanSEqTblLoop(
			act,
			mixes,
			0,
			i64VecMake(m, 0),
			alApply(vec, act),
			alWrap((m - 1)),
			map[any]any{},
			nil,
			0,
			0,
			0,
		)
	}
}

// Iteratively extract acyclic lin-def and mul-def polynomial definitions for the polynomial contradiction shortcut.
func xanSBuildPolyDefs(eqPairs any, mulTids any, terms any, pmap any, dstepsRev any, rounds any) any {
	if (rounds <= 0) {
		return alCons(pmap, reverse(dstepsRev))
	} else {
		r1 := xanSPolyDefPassEqs(eqPairs, pmap, dstepsRev, nil)
		r2 := xanSPolyDefPassMuls(mulTids, terms, alAt(r1, 0), alAt(r1, 1), alAt(r1, 2))
		if (alAt(r2, 2) == nil) {
			return alCons(alAt(r2, 0), reverse(alAt(r2, 1)))
		} else {
			return xanSBuildPolyDefs(eqPairs, mulTids, terms, alAt(r2, 0), alAt(r2, 1), alWrap((rounds - 1)))
		}
	}
}

// Choose an undefined variable with coefficient +1 or -1 in a linear equality to turn into a lin-def.
func xanSFindUndefUnitVar(cs any, pmap any) any {
	return xanSFindUndefUnitLoop(cs, pmap, nil)
}

// Pick the largest-ID undefined unit-coefficient variable in a linear equality.
func xanSFindUndefUnitLoop(cs any, pmap any, best any) any {
	if (cs == nil) {
		return best
	} else {
		p := alHead(cs)
		v := alHead(p)
		c := alTail(p)
		if (((c == 1) || (c == -1)) && (!(alHas(pmap, v)))) {
			if ((best == nil) || (v > alHead(best))) {
				return xanSFindUndefUnitLoop(alTail(cs), pmap, p)
			} else {
				return xanSFindUndefUnitLoop(alTail(cs), pmap, best)
			}
		} else {
			return xanSFindUndefUnitLoop(alTail(cs), pmap, best)
		}
	}
}

// Run one pass recording 'lin-def polynomial definitions from discovered linear equalities.
func xanSPolyDefPassEqs(eqs any, pmap any, dstepsRev any, changed any) any {
	if (eqs == nil) {
		return []any{pmap, dstepsRev, changed}
	} else {
		ep := alHead(eqs)
		it1 := alHead(ep)
		it2 := alTail(ep)
		l1 := alTail(it1)
		uv := xanSFindUndefUnitVar(alTail(l1), pmap)
		if (uv == nil) {
			return xanSPolyDefPassEqs(alTail(eqs), pmap, dstepsRev, changed)
		} else {
			v := alHead(uv)
			c := alTail(uv)
			posIt := func() any { if (c == 1) { return it1 }; return it2 }()
			negIt := func() any { if (c == 1) { return it2 }; return it1 }()
			pl := alTail(posIt)
			pv := xanKPolyOfLinRhs(v, alHead(pl), alTail(pl), pmap)
			return xanSPolyDefPassEqs(
				alTail(eqs),
				alPut(pmap, v, pv),
				alCons([]any{alSym("lin-def"), v, alHead(posIt), alHead(negIt)}, dstepsRev),
				true,
			)
		}
	}
}

// Run one pass recording 'mul-def polynomial definitions for 'mul terms.
func xanSPolyDefPassMuls(tids any, terms any, pmap any, dstepsRev any, changed any) any {
	if (tids == nil) {
		return []any{pmap, dstepsRev, changed}
	} else {
		v := alHead(tids)
		td := alGet(terms, v)
		if (alEq(alAt(td, 0), alSym("mul")) && (!(alHas(pmap, v)))) {
			va := alAt(td, 1)
			vb := alAt(td, 2)
			pa := alMapGetOr(pmap, va, xanPolyVar(va))
			pb := alMapGetOr(pmap, vb, xanPolyVar(vb))
			pv := xanPolyMul(pa, pb)
			return xanSPolyDefPassMuls(
				alTail(tids),
				terms,
				alPut(pmap, v, pv),
				alCons([]any{alSym("mul-def"), v}, dstepsRev),
				true,
			)
		} else {
			return xanSPolyDefPassMuls(alTail(tids), terms, pmap, dstepsRev, changed)
		}
	}
}

// Attempt to refute the active set by finding a strict inequality v1 < v2 whose polynomial normal forms are equal.
func xanSTryPolyContra(act any, allTids any, terms any, st any) any {
	eqs := xanSFindEqPairs(act, alAt(st, 0))
	pr := xanSBuildPolyDefs(eqs, allTids, terms, map[any]any{}, nil, 12)
	pmap := alHead(pr)
	dsteps := alTail(pr)
	return xanSScanPolyStrict(act, pmap, dsteps, st)
}

// Scan active strict difference inequalities (v1 - v2 + k <= 0, k > 0) for matching polynomials and emit 'poly-eq.
func xanSScanPolyStrict(act any, pmap any, dsteps any, st any) any {
	if (act == nil) {
		return nil
	} else {
		it := alHead(act)
		idx := alHead(it)
		lin := alTail(it)
		cs := alTail(lin)
		if ((alHead(lin) > 0) && pairp(cs) && pairp(alTail(cs)) && (alTail(alTail(cs)) == nil)) {
			p1 := alHead(cs)
			p2 := alHead(alTail(cs))
			v1 := alHead(p1)
			c1 := alTail(p1)
			v2 := alHead(p2)
			c2 := alTail(p2)
			if (((c1 + c2) == 0) && ((c1 == 1) || (c1 == -1))) {
				pv1 := alMapGetOr(pmap, v1, xanPolyVar(v1))
				pv2 := alMapGetOr(pmap, v2, xanPolyVar(v2))
				if alEqual(pv1, pv2) {
					side := func() any { if (c1 == 1) { return -1 }; return 1 }()
					peqLin := func() any { if (c1 == 1) { return xanLinDiff(v2, v1) }; return xanLinDiff(v1, v2) }()
					st1 := xanSEmitStep(st, []any{alSym("poly-eq"), v1, v2, dsteps, side}, peqLin)
					peqIdx := alWrap((alAt(st1, 1) - 1))
					cLin := xanLinAdd(lin, peqLin)
					st2 := xanSEmitStep(st1, []any{alSym("comb"), []any{alCons(idx, 1), alCons(peqIdx, 1)}}, cLin)
					cIdx := alWrap((alAt(st2, 1) - 1))
					return []any{alSym("cg"), reverse(alAt(st2, 2)), cIdx}
				} else {
					return xanSScanPolyStrict(alTail(act), pmap, dsteps, st)
				}
			} else {
				return xanSScanPolyStrict(alTail(act), pmap, dsteps, st)
			}
		} else {
			return xanSScanPolyStrict(alTail(act), pmap, dsteps, st)
		}
	}
}

// Collect variables used as operands OR results of mul/fdiv/fmod so unit-eq elim preserves NL structure
func xanSCollectNlVars(tids any, terms any, m any) any {
	if (tids == nil) {
		return m
	} else {
		tid := alHead(tids)
		td := alGet(terms, tid)
		tag := alAt(td, 0)
		if (alEq(tag, alSym("mul")) || alEq(tag, alSym("fdiv")) || alEq(tag, alSym("fmod"))) {
			return xanSCollectNlVars(
				alTail(tids),
				terms,
				alPut(alPut(alPut(m, tid, true), alAt(td, 1), true), alAt(td, 2), true),
			)
		} else {
			return xanSCollectNlVars(alTail(tids), terms, m)
		}
	}
}

// Unit-coefficient equality substitution pass (prefers largest non-NL unit var)
func xanSFindUnitEq(eqs any, nlVars any) any {
	if (eqs == nil) {
		return nil
	} else {
		ep := alHead(eqs)
		it1 := alHead(ep)
		it2 := alTail(ep)
		l1 := alTail(it1)
		uv := xanSPickUnitVar(alTail(l1), nlVars, nil)
		if (!(uv == nil)) {
			return []any{alHead(uv), alTail(uv), it1, it2}
		} else {
			return xanSFindUnitEq(alTail(eqs), nlVars)
		}
	}
}

// Select the largest-ID non-NL variable with coefficient +/-1 for Gaussian unit-equality elimination.
func xanSPickUnitVar(cs any, nlVars any, best any) any {
	if (cs == nil) {
		return best
	} else {
		p := alHead(cs)
		if (((alTail(p) == 1) || (alTail(p) == -1)) && (!(alHas(nlVars, alHead(p))))) {
			if ((best == nil) || (alHead(p) > alHead(best))) {
				return xanSPickUnitVar(alTail(cs), nlVars, p)
			} else {
				return xanSPickUnitVar(alTail(cs), nlVars, best)
			}
		} else {
			return xanSPickUnitVar(alTail(cs), nlVars, best)
		}
	}
}

// Substitute a unit equality across all other active inequalities using certified positive-weight 'comb steps.
func xanSSubstVarLoop(act any, v any, posIdx any, posLin any, negIdx any, negLin any, mixes any, bn any, srev any, outAct any) any {
	if (act == nil) {
		return []any{nil, mixes, bn, srev, reverse(outAct)}
	} else {
		it := alHead(act)
		idx := alHead(it)
		lin := alTail(it)
		if ((idx == posIdx) || (idx == negIdx)) {
			return xanSSubstVarLoop(alTail(act), v, posIdx, posLin, negIdx, negLin, mixes, bn, srev, outAct)
		} else {
			c := xanLinCoeff(alTail(lin), v)
			if (c == 0) {
				return xanSSubstVarLoop(
					alTail(act),
					v,
					posIdx,
					posLin,
					negIdx,
					negLin,
					mixes,
					bn,
					srev,
					alCons(it, outAct),
				)
			} else {
				useIdx := func() any { if (c > 0) { return negIdx }; return posIdx }()
				useLin := func() any { if (c > 0) { return negLin }; return posLin }()
				w := xanAbs(c)
				nlin := xanSLinComb2(lin, 1, useLin, w)
				step := []any{alSym("comb"), []any{alCons(idx, 1), alCons(useIdx, w)}}
				if alTruthy(xanLinIsContraP(nlin)) {
					return []any{bn, mixes, alWrap((bn + 1)), alCons(step, srev), outAct}
				} else if alTruthy(xanLinIsTautP(nlin)) {
					return xanSSubstVarLoop(alTail(act), v, posIdx, posLin, negIdx, negLin, mixes, bn, srev, outAct)
				} else {
					return xanSSubstVarLoop(
						alTail(act),
						v,
						posIdx,
						posLin,
						negIdx,
						negLin,
						mixes,
						alWrap((bn + 1)),
						alCons(step, srev),
						alCons(alCons(bn, nlin), outAct),
					)
				}
			}
		}
	}
}

// Returns (vec contra-idx-or-nil st eq-trace)
func xanSElimUnitEqs(st any, nlVars any, eqTrace any, maxIters any) any {
	if (maxIters <= 0) {
		return []any{nil, st, eqTrace}
	} else {
		eqs := xanSFindEqPairs(alAt(st, 3), alAt(st, 0))
		u := xanSFindUnitEq(eqs, nlVars)
		if (u == nil) {
			return []any{nil, st, eqTrace}
		} else {
			v := alAt(u, 0)
			c := alAt(u, 1)
			it1 := alAt(u, 2)
			it2 := alAt(u, 3)
			posIt := func() any { if (c == 1) { return it1 }; return it2 }()
			negIt := func() any { if (c == 1) { return it2 }; return it1 }()
			sr := xanSSubstVarLoop(
				alAt(st, 3),
				v,
				alHead(posIt),
				alTail(posIt),
				alHead(negIt),
				alTail(negIt),
				alAt(st, 0),
				alAt(st, 1),
				alAt(st, 2),
				nil,
			)
			if (!(alAt(sr, 0) == nil)) {
				return []any{alAt(sr, 0), []any{alAt(sr, 1), alAt(sr, 2), alAt(sr, 3), nil, alAt(st, 4)}, eqTrace}
			} else {
				st1 := []any{alAt(sr, 1), alAt(sr, 2), alAt(sr, 3), alAt(sr, 4), alAt(st, 4)}
				nr := xanSNormAndDedup(st1, alAt(st, 1))
				if (!(alHead(nr) == nil)) {
					return []any{alHead(nr), alTail(nr), eqTrace}
				} else {
					return xanSElimUnitEqs(
						alTail(nr),
						nlVars,
						alCons([]any{v, []any{posIt}, []any{negIt}}, eqTrace),
						alWrap((maxIters - 1)),
					)
				}
			}
		}
	}
}

// Packed sign counter of one variable: positive count in bits 33 and up, negative count in bits 1..32 (both are
// below the row count) and a seen bit 0, updated for one coefficient c (a zero coefficient only marks it seen).
// local
func xanSBumpSigns(e int64, c any) int64 {
	return (func() any {
		if (c > 0) {
			return alWrap((e + 8589934592))
		} else if (c < 0) {
			return alWrap((e + 2))
		} else {
			return e
		}
	}() | 1)
}

// Fourier-Motzkin variable selection (minimum fill-in |pos|*|neg|) with one packed counter per variable, in the
// !i64-vec `cnt` for term IDs below its length and in the linear !map `big` otherwise; the first sighting of a variable
// conses it onto vlist.
// !unique: cnt: !i64-vec
func xanSCountSignsFused(act []any, cs []any, cnt []int64, big XanIntcntumap, vlist XanIntlist) any {
	if (!(cs == nil)) {
		p := alHead(cs)
		v := alHead(p)
		c := alTail(p)
		if ((v >= 0) && (v < alLen(cnt))) {
			e := alAt(cnt, v)
			return xanSCountSignsFused(
				act,
				alTail(cs),
				alPut(cnt, v, xanSBumpSigns(e, c)),
				big,
				func() any { if (e == 0) { return alCons(v, vlist) }; return vlist }(),
			)
		} else {
			e := alMapGetOr(big, v, 0)
			return xanSCountSignsFused(
				act,
				alTail(cs),
				cnt,
				alPut(big, v, xanSBumpSigns(e, c)),
				func() any { if (e == 0) { return alCons(v, vlist) }; return vlist }(),
			)
		}
	} else if (!(act == nil)) {
		return xanSCountSignsFused(alTail(act), alTail(alTail(alHead(act))), cnt, big, vlist)
	} else {
		return xanSPickBestVar(vlist, cnt, big, nil, 0)
	}
}

// Select the next Fourier-Motzkin elimination variable minimizing |pos| * |neg| fill-in (first minimum in vlist).
func xanSPickBestVar(vlist XanIntlist, cnt []int64, big map[int64]int64, bestV any, bestScore any) any {
	if (vlist == nil) {
		return bestV
	} else {
		v := alHead(vlist)
		e := func() any { if ((v >= 0) && (v < alLen(cnt))) { return alAt(cnt, v) }; return alMapGetOr(big, v, 0) }()
		sc := (alShr(e, 33) * (alShr(e, 1) & 4294967295))
		if ((bestV == nil) || (sc < bestScore)) {
			return xanSPickBestVar(alTail(vlist), cnt, big, v, sc)
		} else {
			return xanSPickBestVar(alTail(vlist), cnt, big, bestV, bestScore)
		}
	}
}

// Partition active inequalities into positive-, negative-, and zero-coefficient buckets for a chosen variable.
func xanSPartByVar(act any, v any, pos any, neg any, zero any) any {
	if (act == nil) {
		return []any{reverse(pos), reverse(neg), reverse(zero)}
	} else {
		it := alHead(act)
		c := xanLinCoeff(alTail(alTail(it)), v)
		if (c > 0) {
			return xanSPartByVar(alTail(act), v, alCons(it, pos), neg, zero)
		} else if (c < 0) {
			return xanSPartByVar(alTail(act), v, pos, alCons(it, neg), zero)
		} else {
			return xanSPartByVar(alTail(act), v, pos, neg, alCons(it, zero))
		}
	}
}

// Exact product of a coefficient and a combination weight, keeping the value itself for a unit weight.
// local
func xanSMulw(c any, w any) any {
	if alEq(w, 1) {
		return c
	} else {
		return (c * w)
	}
}

// Scale the untouched tail of one side of a fused combination exactly like xan-lin-scale: a unit weight shares the
// tail, any other weight copies it with scaled coefficients, dropping zero products.
// local
func xanSScaleTail(cs []any, w any) []any {
	if alEq(w, 1) {
		return cs
	} else {
		return xanLinScaleCoeffs(cs, w, nil)
	}
}

// Merge two ascending sparse coefficient lists scaled by wa and wb in one pass, cancelling zero sums; the result is
// the list xan-lin-add returns for the two scaled forms, without building either scaled list.
// local
func xanSMergeScaled(a []any, wa any, b []any, wb any, acc []any) []any {
	if (a == nil) {
		return xanRevAppend(acc, xanSScaleTail(b, wb))
	} else if (b == nil) {
		return xanRevAppend(acc, xanSScaleTail(a, wa))
	} else {
		pa := alHead(a)
		pb := alHead(b)
		va := alHead(pa)
		vb := alHead(pb)
		if (va < vb) {
			if alEq(wa, 1) {
				return xanSMergeScaled(alTail(a), wa, b, wb, alCons(pa, acc))
			} else {
				x := (alTail(pa) * wa)
				return xanSMergeScaled(
					alTail(a),
					wa,
					b,
					wb,
					func() any { if (x == 0) { return acc }; return alCons(alCons(va, x), acc) }(),
				)
			}
		} else if (va > vb) {
			if alEq(wb, 1) {
				return xanSMergeScaled(a, wa, alTail(b), wb, alCons(pb, acc))
			} else {
				x := (alTail(pb) * wb)
				return xanSMergeScaled(
					a,
					wa,
					alTail(b),
					wb,
					func() any { if (x == 0) { return acc }; return alCons(alCons(vb, x), acc) }(),
				)
			}
		} else {
			sc := (func() any { if alEq(wa, 1) { return alTail(pa) }; return (alTail(pa) * wa) }() + func() any { if alEq(wb, 1) { return alTail(pb) }; return (alTail(pb) * wb) }())
			return xanSMergeScaled(
				alTail(a),
				wa,
				alTail(b),
				wb,
				func() any { if (sc == 0) { return acc }; return alCons(alCons(va, sc), acc) }(),
			)
		}
	}
}

// Fused exact combination l1*w1 + l2*w2 of two canonical forms (w1, w2 >= 1), equal to
// (xan-lin-add (xan-lin-scale l1 w1) (xan-lin-scale l2 w2)).
// local
func xanSLinComb2(l1 any, w1 any, l2 any, w2 any) any {
	return alCons((xanSMulw(alHead(l1), w1) + xanSMulw(alHead(l2), w2)), xanSMergeScaled(alTail(l1), w1, alTail(l2), w2, nil))
}

// Pair every negative row with b, the negated (positive) coefficient of the eliminated variable v, once per step.
// local
func xanSNegWeights(negs []any, v any, acc []any) []any {
	if (negs == nil) {
		return reverse(acc)
	} else {
		return xanSNegWeights(
			alTail(negs),
			v,
			alCons(alCons((0 - xanLinCoeff(alTail(alTail(alHead(negs))), v)), alHead(negs)), acc),
		)
	}
}

// Eliminate one variable between a single positive inequality (coefficient a > 0) and all negative inequalities
// (pre-paired with their b > 0 by xan-s-neg-weights) via GCD-scaled 'comb steps.
func xanSFmCrossInner(ip any, lp any, a any, bnegs any, mixes any, bn any, srev any, outAct any, lim any) any {
	if (bnegs == nil) {
		return []any{nil, mixes, bn, srev, outAct}
	} else if (bn >= lim) {
		return []any{alSym("budget"), mixes, bn, srev, outAct}
	} else {
		bnit := alHead(bnegs)
		b := alHead(bnit)
		nit := alTail(bnit)
		in := alHead(nit)
		ln := alTail(nit)
		g := xanGcdLoop(a, b)
		wp := alDiv(b, g)
		wq := alDiv(a, g)
		nlin := xanSLinComb2(lp, wp, ln, wq)
		step := []any{alSym("comb"), []any{alCons(ip, wp), alCons(in, wq)}}
		if (!(alTail(nlin) == nil)) {
			return xanSFmCrossInner(
				ip,
				lp,
				a,
				alTail(bnegs),
				mixes,
				alWrap((bn + 1)),
				alCons(step, srev),
				alCons(alCons(bn, nlin), outAct),
				lim,
			)
		} else if (alHead(nlin) > 0) {
			return []any{bn, mixes, alWrap((bn + 1)), alCons(step, srev), outAct}
		} else {
			return xanSFmCrossInner(ip, lp, a, alTail(bnegs), mixes, bn, srev, outAct, lim)
		}
	}
}

// Compute all pairwise Fourier-Motzkin cross-combinations for one variable elimination step within the budget.
func xanSFmCross(pos any, bnegs any, v any, mixes any, bn any, srev any, outAct any, lim any) any {
	if (pos == nil) {
		return []any{nil, mixes, bn, srev, outAct}
	} else {
		pit := alHead(pos)
		ip := alHead(pit)
		lp := alTail(pit)
		a := xanLinCoeff(alTail(lp), v)
		ir := xanSFmCrossInner(ip, lp, a, bnegs, mixes, bn, srev, outAct, lim)
		if (!(alAt(ir, 0) == nil)) {
			return ir
		} else {
			return xanSFmCross(alTail(pos), bnegs, v, alAt(ir, 1), alAt(ir, 2), alAt(ir, 3), alAt(ir, 4), lim)
		}
	}
}

// FM loop -> (vec status contra-idx-or-nil st trace) where status in 'contra | 'sat | 'budget
func xanSFmLoop(st any, trace any) any {
	act := alAt(st, 3)
	if (act == nil) {
		return []any{alSym("sat"), nil, st, trace}
	} else if (alAt(st, 1) >= alAt(st, 4)) {
		return []any{alSym("budget"), nil, st, trace}
	} else {
		v := xanSCountSignsFused(act, nil, i64VecMake(alLen(alAt(st, 0)), 0), map[any]any{}, nil)
		if (v == nil) {
			return []any{alSym("sat"), nil, st, trace}
		} else {
			pv := xanSPartByVar(act, v, nil, nil, nil)
			pos := alAt(pv, 0)
			neg := alAt(pv, 1)
			zero := alAt(pv, 2)
			ntrace := alCons([]any{v, pos, neg}, trace)
			if ((pos == nil) || (neg == nil)) {
				return xanSFmLoop([]any{alAt(st, 0), alAt(st, 1), alAt(st, 2), zero, alAt(st, 4)}, ntrace)
			} else if (xanProperListLen(zero) > 350) {
				return []any{alSym("budget"), nil, st, trace}
			} else {
				cr := xanSFmCross(
					pos,
					xanSNegWeights(neg, v, nil),
					v,
					alAt(st, 0),
					alAt(st, 1),
					alAt(st, 2),
					zero,
					alAt(st, 4),
				)
				if alEq(alAt(cr, 0), alSym("budget")) {
					return []any{alSym("budget"), nil, st, trace}
				} else if (!(alAt(cr, 0) == nil)) {
					return []any{
						alSym("contra"),
						alAt(cr, 0),
						[]any{alAt(cr, 1), alAt(cr, 2), alAt(cr, 3), nil, alAt(st, 4)},
						ntrace,
					}
				} else {
					st1 := []any{alAt(cr, 1), alAt(cr, 2), alAt(cr, 3), alAt(cr, 4), alAt(st, 4)}
					nr := xanSNormAndDedup(st1, alAt(st, 1))
					if (!(alHead(nr) == nil)) {
						return []any{alSym("contra"), alHead(nr), alTail(nr), ntrace}
					} else {
						return xanSFmLoop(alTail(nr), ntrace)
					}
				}
			}
		}
	}
}

// Exact Rational Witness Back-Substitution to Detect Integer Gaps for Branch-and-Bound
// Rational: (cons num den) with den > 0
func xanRatLeP(r1 any, r2 any) any {
	return ((alHead(r1) * alTail(r2)) <= (alHead(r2) * alTail(r1)))
}

// Return the larger of two exact rational numbers (treating nil as -infinity).
func xanRatMax(r1 any, r2 any) any {
	if (r1 == nil) {
		return r2
	} else if (r2 == nil) {
		return r1
	} else if alTruthy(xanRatLeP(r1, r2)) {
		return r2
	} else {
		return r1
	}
}

// Return the smaller of two exact rational numbers (treating nil as +infinity).
func xanRatMin(r1 any, r2 any) any {
	if (r1 == nil) {
		return r2
	} else if (r2 == nil) {
		return r1
	} else if alTruthy(xanRatLeP(r1, r2)) {
		return r1
	} else {
		return r2
	}
}

// Evaluate all already-assigned variables in a linear form during exact rational back-substitution.
func xanEvalOtherVars(cs any, skipV any, asgn any, acc any) any {
	if (cs == nil) {
		return acc
	} else {
		p := alHead(cs)
		u := alHead(p)
		c := alTail(p)
		if (u == skipV) {
			return xanEvalOtherVars(alTail(cs), skipV, asgn, acc)
		} else {
			val := alMapGetOr(asgn, u, 0)
			return xanEvalOtherVars(alTail(cs), skipV, asgn, (acc + (c * val)))
		}
	}
}

// For c*v + rest <= 0 with c > 0 => v <= (-rest)/c
func xanTraceUpper(pos any, v any, asgn any, best any) any {
	if (pos == nil) {
		return best
	} else {
		lin := alTail(alHead(pos))
		c := xanLinCoeff(alTail(lin), v)
		rest := (alHead(lin) + xanEvalOtherVars(alTail(lin), v, asgn, 0))
		cand := alCons((0 - rest), c)
		return xanTraceUpper(alTail(pos), v, asgn, xanRatMin(best, cand))
	}
}

// For (-b)*v + rest <= 0 with b > 0 => v >= rest/b
func xanTraceLower(neg any, v any, asgn any, best any) any {
	if (neg == nil) {
		return best
	} else {
		lin := alTail(alHead(neg))
		b := (0 - xanLinCoeff(alTail(lin), v))
		rest := (alHead(lin) + xanEvalOtherVars(alTail(lin), v, asgn, 0))
		cand := alCons(rest, b)
		return xanTraceLower(alTail(neg), v, asgn, xanRatMax(best, cand))
	}
}

// Returns (cons 'int-sat asgn) or (cons 'gap (cons v k)) where v has fractional gap at floor(hi)=k
func xanSBacksubInt(trace any, asgn any) any {
	if (trace == nil) {
		return alCons(alSym("int-sat"), asgn)
	} else {
		fr := alHead(trace)
		v := alAt(fr, 0)
		lo := xanTraceLower(alAt(fr, 2), v, asgn, nil)
		hi := xanTraceUpper(alAt(fr, 1), v, asgn, nil)
		if ((lo == nil) && (hi == nil)) {
			return xanSBacksubInt(alTail(trace), alPut(asgn, v, 0))
		} else if (lo == nil) {
			k := alDiv(alHead(hi), alTail(hi))
			return xanSBacksubInt(alTail(trace), alPut(asgn, v, k))
		} else if (hi == nil) {
			k := xanCeilDiv(alHead(lo), alTail(lo))
			return xanSBacksubInt(alTail(trace), alPut(asgn, v, k))
		} else {
			ilo := xanCeilDiv(alHead(lo), alTail(lo))
			ihi := alDiv(alHead(hi), alTail(hi))
			if (ilo <= ihi) {
				return xanSBacksubInt(alTail(trace), alPut(asgn, v, ilo))
			} else {
				return alCons(alSym("gap"), alCons(v, ihi))
			}
		}
	}
}

// Single-pass classification of nonlinear terms:
// (vec static-nl-tids dyn-nl-tids has-mul nl-vars)
func xanSClassifyNlLoop(tids XanIntlist, terms map[int64]any, snl XanIntlist, dnl XanIntlist, hasMul bool, nlv XanIntuset) []any {
	if (tids == nil) {
		return []any{reverse(snl), reverse(dnl), hasMul, nlv}
	} else {
		tid := alHead(tids)
		td := terms[tid]
		tag := alAt(td, 0)
		if alEq(tag, alSym("mul")) {
			a := alAt(td, 1)
			b := alAt(td, 2)
			snl1 := func() any { if (a == b) { return alCons(tid, snl) }; return snl }()
			var m1 XanIntuset = alPut(nlv, tid, true)
			var m2 XanIntuset = alPut(m1, a, true)
			var m3 XanIntuset = alPut(m2, b, true)
			return xanSClassifyNlLoop(alTail(tids), terms, snl1, alCons(tid, dnl), true, m3)
		} else if alEq(tag, alSym("fdiv")) {
			var m1 XanIntuset = alPut(nlv, tid, true)
			var m2 XanIntuset = alPut(m1, alAt(td, 1), true)
			var m3 XanIntuset = alPut(m2, alAt(td, 2), true)
			return xanSClassifyNlLoop(alTail(tids), terms, snl, alCons(tid, dnl), hasMul, m3)
		} else if alEq(tag, alSym("fmod")) {
			var m1 XanIntuset = alPut(nlv, tid, true)
			var m2 XanIntuset = alPut(m1, alAt(td, 1), true)
			var m3 XanIntuset = alPut(m2, alAt(td, 2), true)
			return xanSClassifyNlLoop(alTail(tids), terms, snl, dnl, hasMul, m3)
		} else if (alEq(tag, alSym("fdiv-c")) || alEq(tag, alSym("fmod-c"))) {
			return xanSClassifyNlLoop(alTail(tids), terms, alCons(tid, snl), dnl, hasMul, nlv)
		} else {
			return xanSClassifyNlLoop(alTail(tids), terms, snl, dnl, hasMul, nlv)
		}
	}
}

// Scan all term IDs to classify nonlinear subterms (squares, products, divisions) for nonlinear bound-tightening lemmas.
func xanSClassifyNl(allTids any, terms any) any {
	return xanSClassifyNlLoop(allTids, terms, nil, nil, nil, map[any]any{})
}

// Certifying single-pass interval bound propagation for nonlinear terms:
// Given active inequalities and current single-var bounds (lom/him), derive tighter
// single-var bounds for variables (e.g. from y+z=w or q+r<=K) using exact CG comb/div steps.
// Each bound row scaled by |cu| cancels exactly the u term it is combined with, so the sum of the inequality and
// all scaled bounds is c0 + sum(|cu| * k_u) on the target term alone (pair `tp`, shared from the input row): build it
// directly, without the intermediate forms. Returns (cons weights combined-row), or nil when a bound is missing.
func xanSTryBoundComb(cs any, targetV any, lom any, him any, accW any, c0 any, tp any) any {
	if (cs == nil) {
		return alCons(accW, alCons(c0, []any{tp}))
	} else {
		p := alHead(cs)
		u := alHead(p)
		cu := alTail(p)
		if (u == targetV) {
			return xanSTryBoundComb(alTail(cs), targetV, lom, him, accW, c0, p)
		} else {
			b := func() any { if (cu > 0) { return alGet(lom, u) }; return alGet(him, u) }()
			if (b == nil) {
				return nil
			} else {
				w := xanAbs(cu)
				return xanSTryBoundComb(
					alTail(cs),
					targetV,
					lom,
					him,
					alCons(alCons(alTail(b), w), accW),
					(c0 + xanSMulw(alHead(b), w)),
					tp,
				)
			}
		}
	}
}

// Try tightening each variable's lower or upper bound from one linear inequality by combining it with current bounds on the other variables and emitting proof steps.
func xanSPropOneIneqVars(csRem any, idx any, lin any, lom any, him any, st any, chg any) any {
	if ((csRem == nil) || (alAt(st, 1) >= alAt(st, 4))) {
		return []any{lom, him, st, chg}
	} else {
		p := alHead(csRem)
		v := alHead(p)
		cv := alTail(p)
		res := xanSTryBoundComb(alTail(lin), v, lom, him, []any{alCons(idx, 1)}, alHead(lin), nil)
		if (res == nil) {
			return xanSPropOneIneqVars(alTail(csRem), idx, lin, lom, him, st, chg)
		} else {
			wlist := alHead(res)
			rawLin := alTail(res)
			absCv := xanAbs(cv)
			kFinal := func() any { if (absCv > 1) { return xanCeilDiv(alHead(rawLin), absCv) }; return alHead(rawLin) }()
			isLo := (cv < 0)
			oldB := func() any { if alTruthy(isLo) { return alGet(lom, v) }; return alGet(him, v) }()
			if ((!(oldB == nil)) && (kFinal <= alHead(oldB))) {
				return xanSPropOneIneqVars(alTail(csRem), idx, lin, lom, him, st, chg)
			} else {
				st1 := xanSEmitStep(st, []any{alSym("comb"), wlist}, rawLin)
				idx1 := alWrap((alAt(st1, 1) - 1))
				st2 := func() any {
					if (absCv > 1) {
						return xanSEmitStep(
							st1,
							[]any{alSym("div"), idx1, absCv},
							alCons(kFinal, []any{alCons(v, func() any { if alTruthy(isLo) { return -1 }; return 1 }())}),
						)
					} else {
						return st1
					}
				}()
				bIdx := alWrap((alAt(st2, 1) - 1))
				lom1 := func() any { if alTruthy(isLo) { return alPut(lom, v, alCons(kFinal, bIdx)) }; return lom }()
				him1 := func() any { if alTruthy(isLo) { return him }; return alPut(him, v, alCons(kFinal, bIdx)) }()
				return xanSPropOneIneqVars(alTail(csRem), idx, lin, lom1, him1, st2, true)
			}
		}
	}
}

// Sweep one bound-propagation pass over active multi-variable inequalities (skipping unit and >32-variable rows) within the step budget.
func xanSPropBoundsPass(act any, lom any, him any, st any, chg any) any {
	if ((act == nil) || (alAt(st, 1) >= alAt(st, 4))) {
		return []any{lom, him, st, chg}
	} else {
		it := alHead(act)
		idx := alHead(it)
		lin := alTail(it)
		cs := alTail(lin)
		if ((cs == nil) || (alTail(cs) == nil) || (xanProperListLen(cs) > 32)) {
			return xanSPropBoundsPass(alTail(act), lom, him, st, chg)
		} else {
			r := xanSPropOneIneqVars(cs, idx, lin, lom, him, st, chg)
			return xanSPropBoundsPass(alTail(act), alAt(r, 0), alAt(r, 1), alAt(r, 2), alAt(r, 3))
		}
	}
}

// Iterate alternating-direction linear bound-propagation passes up to `rounds` times until no bound tightens.
func xanSPropBoundsRounds(act any, lom any, him any, st any, rounds any) any {
	if (rounds <= 0) {
		return []any{lom, him, st}
	} else {
		r := xanSPropBoundsPass(act, lom, him, st, nil)
		if (alAt(r, 3) == nil) {
			return []any{alAt(r, 0), alAt(r, 1), alAt(r, 2)}
		} else {
			return xanSPropBoundsRounds(reverse(act), alAt(r, 0), alAt(r, 1), alAt(r, 2), alWrap((rounds - 1)))
		}
	}
}

// Top-level certifying refutation search (with B&B split depth limit & preclassified NL info)
func xanSRefuteLiaEx(hypsLe any, hypsTeq any, allTids any, terms any, ccEqs any, nlInfo any, bbDepth any) any {
	initial := xanSLoadHyps(hypsLe, 0, xanSMakeMixes(xanProperListLen(allTids)), nil)
	c0 := alHead(initial)
	if (!(c0 == nil)) {
		return []any{alSym("cg"), nil, c0}
	} else {
		st0 := alTail(initial)
		staticNl := alAt(nlInfo, 0)
		dynNl := alAt(nlInfo, 1)
		hasMul := alAt(nlInfo, 2)
		nlVars := alAt(nlInfo, 3)
		st1 := func() any { if (ccEqs == nil) { return st0 }; return xanSInjectCcEqs(ccEqs, st0) }()
		st2 := func() any { if (staticNl == nil) { return st1 }; return xanSInjectStaticNl(staticNl, allTids, terms, st1) }()
		nr0 := xanSNormAndDedup(st2, 0)
		if (!(alHead(nr0) == nil)) {
			return []any{alSym("cg"), reverse(alAt(alTail(nr0), 2)), alHead(nr0)}
		} else {
			st3 := alTail(nr0)
			er0 := func() any {
				if (dynNl == nil) {
					return alCons(st3, map[any]any{})
				} else {
					bs0 := xanSCollectBounds(alAt(st3, 3), map[any]any{}, map[any]any{})
					pb0 := xanSPropBoundsRounds(alAt(st3, 3), alHead(bs0), alTail(bs0), st3, 6)
					return xanSEnrichNl(dynNl, allTids, terms, alAt(pb0, 0), alAt(pb0, 1), alAt(pb0, 2), map[any]any{})
				}
			}()
			nr1 := func() any { if (alAt(alHead(er0), 1) == alAt(st3, 1)) { return alCons(nil, alHead(er0)) }; return xanSNormAndDedup(alHead(er0), alAt(st3, 1)) }()
			if (!(alHead(nr1) == nil)) {
				return []any{alSym("cg"), reverse(alAt(alTail(nr1), 2)), alHead(nr1)}
			} else {
				polyHit := func() any { if (hasMul == nil) { return nil }; return xanSTryPolyContra(alAt(alTail(nr1), 3), dynNl, terms, alTail(nr1)) }()
				if (!(polyHit == nil)) {
					return polyHit
				} else {
					ue := xanSElimUnitEqs(alTail(nr1), nlVars, nil, 40)
					if (!(alAt(ue, 0) == nil)) {
						return []any{alSym("cg"), reverse(alAt(alAt(ue, 1), 2)), alAt(ue, 0)}
					} else {
						st4 := alAt(ue, 1)
						eqTrace := alAt(ue, 2)
						nr2 := func() any {
							if (dynNl == nil) {
								return alCons(nil, st4)
							} else {
								bs1 := xanSCollectBounds(alAt(st4, 3), map[any]any{}, map[any]any{})
								pb1 := xanSPropBoundsRounds(alAt(st4, 3), alHead(bs1), alTail(bs1), st4, 6)
								er1 := xanSEnrichNl(dynNl, allTids, terms, alAt(pb1, 0), alAt(pb1, 1), alAt(pb1, 2), alTail(er0))
								if (alAt(alHead(er1), 1) == alAt(st4, 1)) {
									return alCons(nil, alHead(er1))
								} else {
									return xanSNormAndDedup(alHead(er1), alAt(st4, 1))
								}
							}
						}()
						if (!(alHead(nr2) == nil)) {
							return []any{alSym("cg"), reverse(alAt(alTail(nr2), 2)), alHead(nr2)}
						} else {
							fmr := xanSFmLoop(alTail(nr2), eqTrace)
							if alEq(alAt(fmr, 0), alSym("contra")) {
								return []any{alSym("cg"), reverse(alAt(alAt(fmr, 2), 2)), alAt(fmr, 1)}
							} else if (alEq(alAt(fmr, 0), alSym("sat")) && (bbDepth < 8)) {
								bsr := xanSBacksubInt(alAt(fmr, 3), map[any]any{})
								if alEq(alHead(bsr), alSym("gap")) {
									gv := alHead(alTail(bsr))
									gk := alTail(alTail(bsr))
									lexpr := xanLinVar(gv)
									leftLe := xanLinAdd(lexpr, xanLinConst((0 - gk)))
									rightLe := xanLinAdd(xanLinNeg(lexpr), xanLinConst((gk + 1)))
									lcert := xanSRefuteLiaEx(
										alCons(leftLe, hypsLe),
										hypsTeq,
										allTids,
										terms,
										ccEqs,
										nlInfo,
										alWrap((bbDepth + 1)),
									)
									if (lcert == nil) {
										return nil
									} else {
										rcert := xanSRefuteLiaEx(
											alCons(rightLe, hypsLe),
											hypsTeq,
											allTids,
											terms,
											ccEqs,
											nlInfo,
											alWrap((bbDepth + 1)),
										)
										if (rcert == nil) {
											return nil
										} else {
											return []any{alSym("split"), lexpr, gk, lcert, rcert}
										}
									}
								} else {
									return nil
								}
							} else {
								return nil
							}
						}
					}
				}
			}
		}
	}
}

// Full VC Refuter: CC + Vector Read-Over-Write + LIA + Mandatory Kernel Gate
// Build the ordered term ID list without allocating a second copy to reverse it.
// local
func xanSCollectTidsLoop(n int64, acc XanIntlist) XanIntlist {
	if (n <= 0) {
		return acc
	} else {
		i := alWrap((n - 1))
		return xanSCollectTidsLoop(i, alCons(i, acc))
	}
}

// Find an exact opposing coefficient vector in a short hypothesis prefix. A miss still goes to full search.
// local
func xanSQuickOpposite(hyps []any, idx int64, cs []any, threshold any) *int64 {
	if ((hyps == nil) || (idx > 32)) {
		return nil
	} else if ((caar(hyps) > threshold) && alEqual(cdar(hyps), cs)) {
		return idx
	} else {
		return xanSQuickOpposite(alTail(hyps), alWrap((idx + 1)), cs, threshold)
	}
}

// Build a plain CG certificate for a constant contradiction or two exact opposing inequalities.
// Bank indices are in input order; the unmodified kernel replays all arithmetic and checks the conclusion.
// local
func xanSQuickCg(hyps []any) any {
	if (hyps == nil) {
		return nil
	} else {
		h := alHead(hyps)
		if (alTail(h) == nil) {
			if (alHead(h) > 0) {
				return []any{alSym("cg"), nil, 0}
			} else {
				return nil
			}
		} else if (alTail(hyps) == nil) {
			return nil
		} else {
			idx := xanSQuickOpposite(alTail(hyps), 1, xanLinNegCoeffs(alTail(h), nil), (0 - alHead(h)))
			if (idx == nil) {
				return nil
			} else {
				return []any{
					alSym("cg"),
					[]any{[]any{alSym("comb"), []any{alCons(0, 1), alCons(idx, 1)}}},
					xanProperListLen(hyps),
				}
			}
		}
	}
}

// Attempt a pure LIA refutation using precomputed nonlinear metadata and return the certificate only if the kernel checker verifies it.
func xanSProveLiaOnlyEx(hypsLe any, hypsTeq any, allTids any, terms any, nlInfo any) any {
	cert := alOr(
		xanSQuickCg(hypsLe),
		func() any {
			return xanSRefuteLiaEx(hypsLe, hypsTeq, allTids, terms, nil, nlInfo, 0)
		},
	)
	if ((!(cert == nil)) && alTruthy(xanKCheckRefutation(hypsLe, hypsTeq, nil, terms, cert, 0))) {
		return cert
	} else {
		return nil
	}
}

// Locate an existing 'vlen(v) term ID in the terms table for vector read-over-write axiom instantiation.
func xanSFindVlenId(tids any, terms any, v any) any {
	if (tids == nil) {
		return nil
	} else {
		tid := alHead(tids)
		td := alGet(terms, tid)
		if (alEq(alAt(td, 0), alSym("app")) &&
			alEq(alAt(td, 1), alSym("vlen")) &&
			(xanProperListLen(alAt(td, 2)) == 1) &&
			(alHead(alAt(td, 2)) == v)) {
			return tid
		} else {
			return xanSFindVlenId(alTail(tids), terms, v)
		}
	}
}

// Add exact integer-vector edges using the same nonlinear inventory for every bound proof in this VC.
func xanSCcAddVecAxioms(tids any, allTids any, hypsLe any, hypsTeq any, terms any, nlInfo any, adj any) any {
	if (tids == nil) {
		return adj
	} else {
		tid := alHead(tids)
		td := alGet(terms, tid)
		if (alEq(alAt(td, 0), alSym("app")) &&
			pairp(alAt(td, 1)) &&
			alEq(alHead(alAt(td, 1)), alSym("vref")) &&
			alTruthy(xanExactIntVecKindP(alTail(alAt(td, 1)))) &&
			(xanProperListLen(alAt(td, 2)) == 2)) {
			vt := alTail(alAt(td, 1))
			vs := nth(0, alAt(td, 2))
			j := nth(1, alAt(td, 2))
			ds := alGet(terms, vs)
			if (alEq(alAt(ds, 0), alSym("app")) &&
				pairp(alAt(ds, 1)) &&
				alEq(alHead(alAt(ds, 1)), alSym("vset")) &&
				alEq(alTail(alAt(ds, 1)), vt) &&
				(xanProperListLen(alAt(ds, 2)) == 3)) {
				v0 := nth(0, alAt(ds, 2))
				i := nth(1, alAt(ds, 2))
				x := nth(2, alAt(ds, 2))
				vlenId := xanSFindVlenId(allTids, terms, v0)
				eqIj := func() any {
					if (i == j) {
						return []any{alSym("refl"), i}
					} else {
						clt := xanSProveLiaOnlyEx(alCons(xanLinLt(i, j), hypsLe), hypsTeq, allTids, terms, nlInfo)
						cgt := xanSProveLiaOnlyEx(alCons(xanLinLt(j, i), hypsLe), hypsTeq, allTids, terms, nlInfo)
						if ((!(clt == nil)) && (!(cgt == nil))) {
							return []any{alSym("lia-eq"), clt, cgt}
						} else {
							return nil
						}
					}
				}()
				if ((!(vlenId == nil)) && (!(eqIj == nil))) {
					cGe0 := xanSProveLiaOnlyEx(
						alCons(xanLinAdd(xanLinVar(i), xanLinConst(1)), hypsLe),
						hypsTeq,
						allTids,
						terms,
						nlInfo,
					)
					cLt := xanSProveLiaOnlyEx(alCons(xanLinDiff(vlenId, i), hypsLe), hypsTeq, allTids, terms, nlInfo)
					if ((!(cGe0 == nil)) && (!(cLt == nil))) {
						return xanSCcAddVecAxioms(
							alTail(tids),
							allTids,
							hypsLe,
							hypsTeq,
							terms,
							nlInfo,
							xanSAdjAdd(adj, tid, x, []any{alSym("vec-ref-set-same"), eqIj, vlenId, cGe0, cLt}),
						)
					} else {
						return xanSCcAddVecAxioms(alTail(tids), allTids, hypsLe, hypsTeq, terms, nlInfo, adj)
					}
				} else {
					return xanSCcAddVecAxioms(alTail(tids), allTids, hypsLe, hypsTeq, terms, nlInfo, adj)
				}
			} else if (alEq(alAt(ds, 0), alSym("app")) &&
				pairp(alAt(ds, 1)) &&
				alEq(alHead(alAt(ds, 1)), alSym("vmake")) &&
				alEq(alTail(alAt(ds, 1)), vt) &&
				(xanProperListLen(alAt(ds, 2)) == 2)) {
				n := nth(0, alAt(ds, 2))
				x := nth(1, alAt(ds, 2))
				cGe0 := xanSProveLiaOnlyEx(
					alCons(xanLinAdd(xanLinVar(j), xanLinConst(1)), hypsLe),
					hypsTeq,
					allTids,
					terms,
					nlInfo,
				)
				cLt := xanSProveLiaOnlyEx(alCons(xanLinDiff(n, j), hypsLe), hypsTeq, allTids, terms, nlInfo)
				if ((!(cGe0 == nil)) && (!(cLt == nil))) {
					return xanSCcAddVecAxioms(
						alTail(tids),
						allTids,
						hypsLe,
						hypsTeq,
						terms,
						nlInfo,
						xanSAdjAdd(adj, tid, x, []any{alSym("vec-ref-make"), cGe0, cLt}),
					)
				} else {
					return xanSCcAddVecAxioms(alTail(tids), allTids, hypsLe, hypsTeq, terms, nlInfo, adj)
				}
			} else {
				return xanSCcAddVecAxioms(alTail(tids), allTids, hypsLe, hypsTeq, terms, nlInfo, adj)
			}
		} else {
			return xanSCcAddVecAxioms(alTail(tids), allTids, hypsLe, hypsTeq, terms, nlInfo, adj)
		}
	}
}

// Collect CC-relevant int terms (args of repeated-op app terms, hyps-tne int endpoints, or int nodes already in adj).
// Any int term outside this set has degree 0 in adj, no tne, and no repeated-op app parent, so Nelson-Oppen LIA->CC
// propagation on it can never trigger congr, ctor-inj, ctor-disjoint, or teq-contra.
func xanSAddIntArgs(args XanIntlist, terms map[int64]any, m XanIntuset) XanIntuset {
	if (args == nil) {
		return m
	} else {
		a := alHead(args)
		if alTruthy(xanTermIsIntP(a, terms)) {
			return xanSAddIntArgs(alTail(args), terms, alPut(m, a, true))
		} else {
			return xanSAddIntArgs(alTail(args), terms, m)
		}
	}
}

// Record all integer-typed argument term IDs from applications in one congruence bucket for targeted Nelson-Oppen equality probing.
func xanSAddBucketIntArgs(tids XanIntlist, terms map[int64]any, m XanIntuset) XanIntuset {
	if (tids == nil) {
		return m
	} else {
		td := terms[alHead(tids)]
		return xanSAddBucketIntArgs(alTail(tids), terms, xanSAddIntArgs(alAt(td, 2), terms, m))
	}
}

// Aggregate integer-typed application arguments across all multi-term congruence buckets into `m`.
func xanSAddBucketsIntArgs(buckets []XanIntlist, terms map[int64]any, m XanIntuset) XanIntuset {
	if (buckets == nil) {
		return m
	} else {
		return xanSAddBucketsIntArgs(alTail(buckets), terms, xanSAddBucketIntArgs(alHead(buckets), terms, m))
	}
}

// Record integer-typed endpoints of term-disequality hypotheses in the set of Nelson-Oppen relevant integer terms.
func xanSAddTneInts(hypsTne []struct{ Head int64; Tail int64 }, terms map[int64]any, m XanIntuset) XanIntuset {
	if (hypsTne == nil) {
		return m
	} else {
		p := alHead(hypsTne)
		a := alHead(p)
		b := alTail(p)
		var m1 XanIntuset = func() any { if alTruthy(xanTermIsIntP(a, terms)) { return alPut(m, a, true) }; return m }()
		var m2 XanIntuset = func() any { if alTruthy(xanTermIsIntP(b, terms)) { return alPut(m1, b, true) }; return m1 }()
		return xanSAddTneInts(alTail(hypsTne), terms, m2)
	}
}

// Record integer-typed nodes present in the congruence adjacency graph as Nelson-Oppen relevant integer terms.
func xanSAddAdjInts(ks XanIntlist, terms map[int64]any, m XanIntuset) XanIntuset {
	if (ks == nil) {
		return m
	} else {
		k := alHead(ks)
		if alTruthy(xanTermIsIntP(k, terms)) {
			return xanSAddAdjInts(alTail(ks), terms, alPut(m, k, true))
		} else {
			return xanSAddAdjInts(alTail(ks), terms, m)
		}
	}
}

// Collect the minimal set of integer term IDs shared across congruence buckets, disequalities, and EUF edges to avoid wasteful Nelson-Oppen probing.
func xanSCcRelevantInts(buckets []XanIntlist, hypsTne []struct{ Head int64; Tail int64 }, adj map[int64]any, terms map[int64]any) XanIntlist {
	var m0 XanIntuset = xanSAddBucketsIntArgs(buckets, terms, map[any]any{})
	var m1 XanIntuset = xanSAddTneInts(hypsTne, terms, m0)
	var m2 XanIntuset = func() any { if (alLen(adj) == 0) { return m1 }; return xanSAddAdjInts(mapKeys(adj), terms, m1) }()
	return mapKeys(m2)
}

// Propagate LIA-proved equalities between CC-relevant int terms into CC (for congruence on app args!)
// Returns (cons changed-p adj)
func xanSCcAddLiaEqsInner(id1 any, rest any, hypsLe any, hypsTeq any, allTids any, terms any, nlInfo any, adj any, chg any) any {
	if (rest == nil) {
		return alCons(chg, adj)
	} else {
		id2 := alHead(rest)
		if (xanSCcFindProof(adj, id1, id2) == nil) {
			clt := xanSProveLiaOnlyEx(alCons(xanLinLt(id1, id2), hypsLe), hypsTeq, allTids, terms, nlInfo)
			if (clt == nil) {
				return xanSCcAddLiaEqsInner(id1, alTail(rest), hypsLe, hypsTeq, allTids, terms, nlInfo, adj, chg)
			} else {
				cgt := xanSProveLiaOnlyEx(alCons(xanLinLt(id2, id1), hypsLe), hypsTeq, allTids, terms, nlInfo)
				if (cgt == nil) {
					return xanSCcAddLiaEqsInner(id1, alTail(rest), hypsLe, hypsTeq, allTids, terms, nlInfo, adj, chg)
				} else {
					return xanSCcAddLiaEqsInner(
						id1,
						alTail(rest),
						hypsLe,
						hypsTeq,
						allTids,
						terms,
						nlInfo,
						xanSAdjAdd(adj, id1, id2, []any{alSym("lia-eq"), clt, cgt}),
						true,
					)
				}
			}
		} else {
			return xanSCcAddLiaEqsInner(id1, alTail(rest), hypsLe, hypsTeq, allTids, terms, nlInfo, adj, chg)
		}
	}
}

// Probe pairs of relevant integer terms via LIA for implied equalities and add justified `'lia-eq` edges to the EUF graph.
func xanSCcAddLiaEqsLoop(tids any, allTids any, hypsLe any, hypsTeq any, terms any, nlInfo any, adj any, chg any) any {
	if ((tids == nil) || (alTail(tids) == nil)) {
		return alCons(chg, adj)
	} else {
		r := xanSCcAddLiaEqsInner(
			alHead(tids),
			alTail(tids),
			hypsLe,
			hypsTeq,
			allTids,
			terms,
			nlInfo,
			adj,
			chg,
		)
		return xanSCcAddLiaEqsLoop(alTail(tids), allTids, hypsLe, hypsTeq, terms, nlInfo, alTail(r), alHead(r))
	}
}

// MANDATORY KERNEL-GATED REFUTATION ENTRYPOINT
// Returns (cons 'ok cert) | (cons 'kernel-err msg) | (cons 'unproved nil)
func xanProveRefutationCore(hypsLe any, hypsTeq any, hypsTne any, nextId any, terms any) any {
	allTids := xanSCollectTidsLoop(nextId, nil)
	nlInfo := xanSClassifyNl(allTids, terms)
	buckets := xanSCcBuildBuckets(allTids, terms)
	adj0 := xanSCcInitHyps(hypsTeq, map[any]any{})
	adj1 := xanSCcAddStructProjs(allTids, terms, adj0)
	adj2 := xanSCcAddVecAxioms(allTids, allTids, hypsLe, hypsTeq, terms, nlInfo, adj1)
	adj3 := xanSCcSaturateBuckets(buckets, terms, adj2, 5)
	ccHit := alOr(
		xanSCcCheckTne(hypsTne, adj3),
		func() any {
			return xanSCcCheckDisjoint(allTids, terms, adj3)
		},
	)
	if (!(ccHit == nil)) {
		if alTruthy(xanKCheckRefutation(hypsLe, hypsTeq, hypsTne, terms, ccHit, 0)) {
			return alCons(alSym("ok"), ccHit)
		} else {
			return alCons(alSym("kernel-err"), "Internal kernel rejection on CC certificate")
		}
	} else {
		ccEqs := xanSCcCollectIntEqs(allTids, terms, adj3, nil)
		liaCert := xanSRefuteLiaEx(hypsLe, hypsTeq, allTids, terms, ccEqs, nlInfo, 0)
		if (!(liaCert == nil)) {
			if alTruthy(xanKCheckRefutation(hypsLe, hypsTeq, hypsTne, terms, liaCert, 0)) {
				return alCons(alSym("ok"), liaCert)
			} else {
				return alCons(alSym("kernel-err"), "Internal kernel rejection on LIA certificate")
			}
		} else {
			ccInts := func() any { if (nextId > 48) { return nil }; return xanSCcRelevantInts(buckets, hypsTne, adj3, terms) }()
			if ((ccInts == nil) || (alTail(ccInts) == nil)) {
				return alCons(alSym("unproved"), nil)
			} else {
				noR := xanSCcAddLiaEqsLoop(ccInts, allTids, hypsLe, hypsTeq, terms, nlInfo, adj3, nil)
				if (alHead(noR) == nil) {
					return alCons(alSym("unproved"), nil)
				} else {
					adj4 := alTail(noR)
					adj5 := xanSCcSaturateBuckets(buckets, terms, adj4, 4)
					ccHit2 := alOr(
						xanSCcCheckTne(hypsTne, adj5),
						func() any {
							return xanSCcCheckDisjoint(allTids, terms, adj5)
						},
					)
					if (!(ccHit2 == nil)) {
						if alTruthy(xanKCheckRefutation(hypsLe, hypsTeq, hypsTne, terms, ccHit2, 0)) {
							return alCons(alSym("ok"), ccHit2)
						} else {
							return alCons(alSym("kernel-err"), "Internal kernel rejection on NO-CC certificate")
						}
					} else {
						ccEqs2 := xanSCcCollectIntEqs(allTids, terms, adj5, nil)
						liaCert2 := func() any { if (ccEqs2 == nil) { return nil }; return xanSRefuteLiaEx(hypsLe, hypsTeq, allTids, terms, ccEqs2, nlInfo, 0) }()
						if (liaCert2 == nil) {
							return alCons(alSym("unproved"), nil)
						} else if alTruthy(xanKCheckRefutation(hypsLe, hypsTeq, hypsTne, terms, liaCert2, 0)) {
							return alCons(alSym("ok"), liaCert2)
						} else {
							return alCons(alSym("kernel-err"), "Internal kernel rejection on NO-LIA certificate")
						}
					}
				}
			}
		}
	}
}

// Run the refutation prover in a scratch arena, avoiding graph construction for a direct CG contradiction.
func xanProveRefutation(hypsLe any, hypsTeq any, hypsTne any, nextId any, terms any) any {
	// with-arena
	cert := xanSQuickCg(hypsLe)
	if (cert == nil) {
		return xanProveRefutationCore(hypsLe, hypsTeq, hypsTne, nextId, terms)
	} else if alTruthy(xanKCheckRefutation(hypsLe, hypsTeq, hypsTne, terms, cert, 0)) {
		return alCons(alSym("ok"), cert)
	} else {
		return alCons(alSym("kernel-err"), "Internal kernel rejection on direct CG certificate")
	}
}

