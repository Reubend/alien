# [Alien pure view (python) | 170 fns, 0 structs | 0 effectful]
# effects: pmap=2
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Construct a constant linear inequality k <= 0 with empty variable terms.
def xan_lin_const(k):
    return cons(k, None)

# Construct the unit linear expression 1 * x_v <= 0.
def xan_lin_var(v):
    return cons(0, [cons(v, 1)])

# Construct the single-term linear expression c * x_v <= 0 (or 0 <= 0 when c = 0).
def xan_lin_var_c(v, c):
    if al_num_eq(c, 0):
        return cons(0, None)
    else:
        return cons(0, [cons(v, c)])

# Scale every sparse (var . coeff) term by an exact BigInt weight, dropping zeroed terms.
def xan_lin_scale_coeffs(cs, w, acc):
    if (cs is None):
        return reverse(acc)
    else:
        p = head(cs)
        nc = (tail(p) * w)
        if al_num_eq(nc, 0):
            return xan_lin_scale_coeffs(tail(cs), w, acc)
        else:
            return xan_lin_scale_coeffs(tail(cs), w, cons(cons(head(p), nc), acc))

# Multiply a canonical linear inequality by an exact BigInt scalar, sharing it for unit weight.
def xan_lin_scale(lin, w):
    if al_num_eq(w, 0):
        return cons(0, None)
    elif al_eq(w, 1):
        return lin
    else:
        return cons((head(lin) * w), xan_lin_scale_coeffs(tail(lin), w, None))

# Merge two ascending sparse variable-coefficient lists by exact BigInt addition, cancelling zeroes.
def xan_lin_merge_coeffs(a, b, acc):
    if (a is None):
        return xan_rev_append(acc, b)
    elif (b is None):
        return xan_rev_append(acc, a)
    else:
        pa = head(a)
        pb = head(b)
        va = head(pa)
        vb = head(pb)
        if (va < vb):
            return xan_lin_merge_coeffs(tail(a), b, cons(pa, acc))
        elif (va > vb):
            return xan_lin_merge_coeffs(a, tail(b), cons(pb, acc))
        else:
            sc = (tail(pa) + tail(pb))
            if al_num_eq(sc, 0):
                return xan_lin_merge_coeffs(tail(a), tail(b), acc)
            else:
                return xan_lin_merge_coeffs(tail(a), tail(b), cons(cons(va, sc), acc))

# Add two canonical linear inequalities using exact BigInt arithmetic.
def xan_lin_add(l1, l2):
    return cons((head(l1) + head(l2)), xan_lin_merge_coeffs(tail(l1), tail(l2), None))

# Negate ordered exact nonzero coefficients, sharing the last result cell with the final list.
def xan_lin_neg_coeffs(cs, acc):
    if (cs is None):
        return reverse(acc)
    else:
        p = head(cs)
        neg = cons(head(p), (0 - tail(p)))
        rem = tail(cs)
        if (rem is None):
            return xan_rev_append(acc, [neg])
        else:
            return xan_lin_neg_coeffs(rem, cons(neg, acc))

# Negate a canonical linear form directly: exact negation cannot introduce zero coefficients.
def xan_lin_neg(l):
    return cons((0 - head(l)), xan_lin_neg_coeffs(tail(l), None))

# Subtract two canonical linear forms (l1 - l2) in exact BigInt arithmetic.
def xan_lin_sub(l1, l2):
    return xan_lin_add(l1, xan_lin_neg(l2))

# Linear form v1 - v2 over two term variables (v1 <= v2 when asserted as <= 0).
def xan_lin_diff(v1, v2):
    return xan_lin_sub(xan_lin_var(v1), xan_lin_var(v2))

# Linear form v1 - v2 + 1 over two term variables (strict v1 < v2 when asserted as <= 0).
def xan_lin_lt(v1, v2):
    return xan_lin_add(xan_lin_diff(v1, v2), xan_lin_const(1))

# Return true if a canonical linear inequality is a constant contradiction (c0 <= 0 with c0 > 0).
def xan_lin_is_contra_p(l):
    return (al_bool((tail(l) is None)) and al_bool((head(l) > 0)))

# Return true if a canonical linear inequality is a trivial tautology (c0 <= 0 with c0 <= 0).
def xan_lin_is_taut_p(l):
    return (al_bool((tail(l) is None)) and al_bool((head(l) <= 0)))

# Look up the exact BigInt coefficient of a variable in an ascending sparse coefficient list.
def xan_lin_coeff(cs, v):
    if (cs is None):
        return 0
    else:
        p = head(cs)
        if al_num_eq(head(p), v):
            return tail(p)
        elif (head(p) > v):
            return 0
        else:
            return xan_lin_coeff(tail(cs), v)

# Return the gcd across sparse coefficients, stopping at a unit coefficient.
def xan_lin_coeffs_gcd(cs, g):
    if (cs is None):
        return g
    else:
        c = tail(head(cs))
        if (al_eq(c, 1) or al_eq(c, -1)):
            return 1
        else:
            ng = xan_gcd(g, c)
            if al_num_eq(ng, 1):
                return 1
            else:
                return xan_lin_coeffs_gcd(tail(cs), ng)

# Verify that a positive divisor d evenly divides every variable coefficient of a linear form.
def xan_lin_all_div_p(cs, d):
    if (cs is None):
        return True
    elif al_num_eq((tail(head(cs)) % d), 0):
        return xan_lin_all_div_p(tail(cs), d)
    else:
        return None

# Divide every variable coefficient by an exact common divisor d.
def xan_lin_div_coeffs(cs, d, acc):
    if (cs is None):
        return reverse(acc)
    else:
        p = head(cs)
        return xan_lin_div_coeffs(tail(cs), d, cons(cons(head(p), al_div(tail(p), d)), acc))

# Exact CG integer division cut: requires d > 0 and d | c_i for all i
def xan_lin_cg_div(l, d):
    if ((d <= 0) or (not al_truthy(xan_lin_all_div_p(tail(l), d)))):
        return None
    else:
        return cons(xan_ceil_div(head(l), d), xan_lin_div_coeffs(tail(l), d, None))

# Check structural validity of linear form against terms table (all vars must be int terms)
# Look up the semantic kind of a term ID in the terms table (mul/fdiv/fmod are always 'int).
def xan_term_kind(v, terms):
    if ((not numberp(v)) or (not (v in terms))):
        return None
    else:
        d = terms.get(v)
        tag = al_at(d, 0)
        if (al_eq(tag, sym("mul")) or
            al_eq(tag, sym("fdiv-c")) or
            al_eq(tag, sym("fmod-c")) or
            al_eq(tag, sym("fdiv")) or
            al_eq(tag, sym("fmod"))):
            return sym("int")
        elif al_eq(tag, sym("var")):
            return al_at(d, 2)
        elif al_eq(tag, sym("app")):
            return al_at(d, 3)
        else:
            return None

# Return true if a term ID denotes an integer-typed symbolic term.
def xan_term_is_int_p(v, terms):
    return xan_int_k_p(xan_term_kind(v, terms))

# Kernel check verifying sparse coefficients are strictly ascending, non-zero, and reference int terms.
def xan_lin_valid_coeffs_p(cs, prev, terms):
    if (cs is None):
        return True
    elif (not pairp(cs)):
        return None
    else:
        p = head(cs)
        if (not (pairp(p) and
            numberp(head(p)) and
            numberp(tail(p)) and
            (not al_num_eq(tail(p), 0)) and
            ((prev is None) or (prev < head(p))) and
            al_truthy(xan_term_is_int_p(head(p), terms)))):
            return None
        else:
            return xan_lin_valid_coeffs_p(tail(cs), head(p), terms)

# Kernel check verifying a linear inequality is canonically well-formed over integer terms.
def xan_lin_valid_p(l, terms):
    return (
        (xan_lin_valid_coeffs_p(tail(l), None, terms) if numberp(head(l)) else None)
        if pairp(l)
        else None
    )

# Pure lexicographic order on sparse monomials (guarantees multiplicative monotonicity over Z[x]).
def xan_mono_cmp(m1, m2):
    if ((m1 is None) and (m2 is None)):
        return 0
    elif (m1 is None):
        return -1
    elif (m2 is None):
        return 1
    else:
        p1 = head(m1)
        p2 = head(m2)
        v1 = head(p1)
        v2 = head(p2)
        e1 = tail(p1)
        e2 = tail(p2)
        if (v1 < v2):
            return 1
        elif (v1 > v2):
            return -1
        elif (e1 < e2):
            return -1
        elif (e1 > e2):
            return 1
        else:
            return xan_mono_cmp(tail(m1), tail(m2))

# Multiply two canonical sparse monomials by adding exponents of shared variables.
def xan_mono_mul(m1, m2, acc):
    if (m1 is None):
        return xan_rev_append(acc, m2)
    elif (m2 is None):
        return xan_rev_append(acc, m1)
    else:
        p1 = head(m1)
        p2 = head(m2)
        v1 = head(p1)
        v2 = head(p2)
        if (v1 < v2):
            return xan_mono_mul(tail(m1), m2, cons(p1, acc))
        elif (v1 > v2):
            return xan_mono_mul(m1, tail(m2), cons(p2, acc))
        else:
            return xan_mono_mul(tail(m1), tail(m2), cons(cons(v1, (tail(p1) + tail(p2))), acc))

# Construct a constant multivariate integer polynomial (nil for 0).
def xan_poly_const(k):
    if al_num_eq(k, 0):
        return None
    else:
        return [cons(None, k)]

# Construct a single-variable linear polynomial x_v over Z.
def xan_poly_var(v):
    return [cons([cons(v, 1)], 1)]

# Add two canonical lex-sorted multivariate polynomials over Z, cancelling zero terms.
def xan_poly_add(p1, p2, acc):
    if (p1 is None):
        return xan_rev_append(acc, p2)
    elif (p2 is None):
        return xan_rev_append(acc, p1)
    else:
        t1 = head(p1)
        t2 = head(p2)
        c = xan_mono_cmp(head(t1), head(t2))
        if (c < 0):
            return xan_poly_add(tail(p1), p2, cons(t1, acc))
        elif (c > 0):
            return xan_poly_add(p1, tail(p2), cons(t2, acc))
        else:
            sc = (tail(t1) + tail(t2))
            if al_num_eq(sc, 0):
                return xan_poly_add(tail(p1), tail(p2), acc)
            else:
                return xan_poly_add(tail(p1), tail(p2), cons(cons(head(t1), sc), acc))

# Multiply every term of a multivariate polynomial by an exact BigInt scalar.
def xan_poly_scale(p, k, acc):
    if (al_num_eq(k, 0) or (p is None)):
        return reverse(acc)
    else:
        t0 = head(p)
        return xan_poly_scale(tail(p), k, cons(cons(head(t0), (tail(t0) * k)), acc))

# Negate a multivariate integer polynomial.
def xan_poly_neg(p):
    return xan_poly_scale(p, -1, None)

# Subtract two multivariate integer polynomials (p1 - p2).
def xan_poly_sub(p1, p2):
    return xan_poly_add(p1, xan_poly_neg(p2), None)

# Multiply a polynomial by a single (monomial, coefficient) term while preserving lex order.
def xan_poly_mul_term(m, k, p, acc):
    if (p is None):
        return reverse(acc)
    else:
        t0 = head(p)
        return xan_poly_mul_term(m, k, tail(p), cons(cons(xan_mono_mul(m, head(t0), None), (k * tail(t0))), acc))

# Accumulate partial term products for multivariate polynomial multiplication.
def xan_poly_mul_loop(p1, p2, acc):
    if (p1 is None):
        return acc
    else:
        t0 = head(p1)
        prod = xan_poly_mul_term(head(t0), tail(t0), p2, None)
        return xan_poly_mul_loop(tail(p1), p2, xan_poly_add(acc, prod, None))

# Multiply two canonical multivariate integer polynomials over Z.
def xan_poly_mul(p1, p2):
    if ((p1 is None) or (p2 is None)):
        return None
    else:
        return xan_poly_mul_loop(p1, p2, None)

# Standalone Kernel Check for Pure Ring Polynomial Laws (law / bidi-law / verify-theorem)
# Kernel check ensuring a polynomial law variable or let binder is a non-reserved symbol.
def xan_k_poly_valid_binder_p(s):
    return (al_bool((not al_truthy(xan_reserved_op_p(s)))) if al_truthy(xan_name_sym_p(s)) else None)

# Kernel ring evaluator compiling a pure (+, -, *, let, let*, progn) AST into a canonical polynomial over Z.
def xan_k_poly_of_ast(expr, env):
    if numberp(expr):
        return cons(True, xan_poly_const(expr))
    elif symbolp(expr):
        if ((not (expr is None)) and (not al_eq(expr, True)) and (expr in env)):
            return cons(True, env.get(expr))
        else:
            return cons(None, "unbound variable in polynomial law")
    elif (pairp(expr) and al_truthy(xan_proper_list_p(expr)) and symbolp(head(expr))):
        hd = head(expr)
        args = tail(expr)
        n = xan_proper_list_len(args)
        if (hd in env):
            return xan_err_cat("local variable cannot be called in polynomial law: ", str(hd))
        elif al_eq(hd, sym("+")):
            if (n < 2):
                return cons(None, "bad + arity")
            else:
                return xan_k_poly_fold_add(args, env, None)
        elif al_eq(hd, sym("*")):
            if (n < 2):
                return cons(None, "bad * arity")
            else:
                return xan_k_poly_fold_mul(args, env, xan_poly_const(1))
        elif al_eq(hd, sym("-")):
            if al_num_eq(n, 1):
                return xan_let_ok((r(xan_k_poly_of_ast(head(args), env)))(), cons(True, xan_poly_neg(r)))
            elif (n >= 2):
                return xan_let_ok((r0(xan_k_poly_of_ast(head(args), env)))(), xan_k_poly_fold_sub(tail(args), env, r0))
            else:
                return cons(None, "bad - arity")
        elif (al_eq(hd, sym("let")) or al_eq(hd, sym("par-let"))):
            if ((n < 2) or (not al_truthy(xan_proper_list_p(head(args))))):
                return cons(None, "malformed let in law")
            else:
                return xan_let_ok(
                    (br(xan_k_poly_eval_par_binds(head(args), env, env, {})))(),
                    xan_k_poly_progn(tail(args), br)
                )
        elif al_eq(hd, sym("let*")):
            if ((n < 2) or (not al_truthy(xan_proper_list_p(head(args))))):
                return cons(None, "malformed let* in law")
            else:
                return xan_let_ok((br(xan_k_poly_eval_seq_binds(head(args), env)))(), xan_k_poly_progn(tail(args), br))
        elif (al_eq(hd, sym("progn")) or al_eq(hd, sym("with-arena"))):
            if (args is None):
                return cons(None, "empty progn")
            else:
                return xan_k_poly_progn(args, env)
        else:
            return xan_err_cat("non-polynomial op in law: ", str(hd))
    else:
        return cons(None, "non-polynomial expr in law")

# Fold n-ary addition into a canonical polynomial in the kernel ring checker.
def xan_k_poly_fold_add(args, env, acc):
    if (args is None):
        return cons(True, acc)
    else:
        return xan_let_ok(
            (r(xan_k_poly_of_ast(head(args), env)))(),
            xan_k_poly_fold_add(tail(args), env, xan_poly_add(acc, r, None))
        )

# Fold n-ary multiplication into a canonical polynomial in the kernel ring checker.
def xan_k_poly_fold_mul(args, env, acc):
    if (args is None):
        return cons(True, acc)
    else:
        return xan_let_ok(
            (r(xan_k_poly_of_ast(head(args), env)))(),
            xan_k_poly_fold_mul(tail(args), env, xan_poly_mul(acc, r))
        )

# Fold left-associative subtraction into a canonical polynomial in the kernel ring checker.
def xan_k_poly_fold_sub(args, env, acc):
    if (args is None):
        return cons(True, acc)
    else:
        return xan_let_ok(
            (r(xan_k_poly_of_ast(head(args), env)))(),
            xan_k_poly_fold_sub(tail(args), env, xan_poly_sub(acc, r))
        )

# Evaluate parallel let/par-let bindings in the kernel ring evaluator while rejecting duplicate binders.
def xan_k_poly_eval_par_binds(bs, eval_env, out_env, seen):
    if (bs is None):
        return cons(True, out_env)
    else:
        b = head(bs)
        if (not (pairp(b) and
            al_num_eq(xan_proper_list_len(b), 2) and
            al_truthy(xan_k_poly_valid_binder_p(head(b))))):
            return cons(None, "bad let binding")
        elif (head(b) in seen):
            return cons(None, "duplicate let binder")
        else:
            return xan_let_ok(
                (vr(xan_k_poly_of_ast(head(tail(b)), eval_env)))(),
                xan_k_poly_eval_par_binds(tail(bs), eval_env, map_put(out_env, head(b), vr), map_put(seen, head(b), True))
            )

# Evaluate sequential let* bindings in the kernel ring evaluator.
def xan_k_poly_eval_seq_binds(bs, env):
    if (bs is None):
        return cons(True, env)
    else:
        b = head(bs)
        if (not (pairp(b) and
            al_num_eq(xan_proper_list_len(b), 2) and
            al_truthy(xan_k_poly_valid_binder_p(head(b))))):
            return cons(None, "bad let* binding")
        else:
            return xan_let_ok(
                (vr(xan_k_poly_of_ast(head(tail(b)), env)))(),
                xan_k_poly_eval_seq_binds(tail(bs), map_put(env, head(b), vr))
            )

# Evaluate a progn/with-arena sequence in the kernel ring evaluator, checking every expression.
def xan_k_poly_progn(xs, env):
    if (tail(xs) is None):
        return xan_k_poly_of_ast(head(xs), env)
    else:
        return xan_let_ok((r(xan_k_poly_of_ast(head(xs), env)))(), xan_k_poly_progn(tail(xs), env))

# Map distinct law variables to fresh polynomial indeterminate IDs for kernel ring checking.
def xan_k_make_poly_env(vars, idx, env):
    if (vars is None):
        return cons(True, env)
    elif (not pairp(vars)):
        return cons(None, None)
    else:
        v = head(vars)
        if ((not al_truthy(xan_k_poly_valid_binder_p(v))) or (v in env)):
            return cons(None, None)
        else:
            return xan_k_make_poly_env(tail(vars), al_wrap((idx + 1)), map_put(env, v, xan_poly_var(idx)))

# Zero-trust kernel check certifying a ring identity (law/bidi-law/verify-theorem) by canonical polynomial equality.
def xan_k_check_poly_law(vars, lhs, rhs):
    er = xan_k_make_poly_env(vars, 0, {})
    if (head(er) is None):
        return None
    else:
        env = tail(er)
        pl = xan_k_poly_of_ast(lhs, env)
        pr = xan_k_poly_of_ast(rhs, env)
        return (
            (al_equal(tail(pl), tail(pr)) if al_truthy(head(pr)) else None)
            if al_truthy(head(pl))
            else None
        )

# Kernel check for polynomial identity over bank + terms definitions
def xan_k_poly_of_lin_rhs(v, c0, cs, pmap):
    return xan_k_poly_lin_loop(v, cs, pmap, xan_poly_const((0 - c0)))

# Substitute existing polynomial definitions into the remaining terms of a linear equality RHS.
def xan_k_poly_lin_loop(v, cs, pmap, acc):
    if (cs is None):
        return acc
    else:
        p = head(cs)
        u = head(p)
        c = tail(p)
        if al_num_eq(u, v):
            return xan_k_poly_lin_loop(v, tail(cs), pmap, acc)
        else:
            pu = al_map_get_or(pmap, u, xan_poly_var(u))
            term = xan_poly_scale(pu, (0 - c), None)
            return xan_k_poly_lin_loop(v, tail(cs), pmap, xan_poly_add(acc, term, None))

# Zero-trust kernel replayer verifying acyclic lin-def and mul-def polynomial substitutions against the CG bank.
def xan_k_poly_replay_defs(steps, bank, bank_n, terms, pmap):
    if (steps is None):
        return cons(True, pmap)
    else:
        st = head(steps)
        tag = (head(st) if pairp(st) else None)
        if (al_eq(tag, sym("lin-def")) and al_num_eq(xan_proper_list_len(st), 4)):
            v = nth(1, st)
            i1 = nth(2, st)
            i2 = nth(3, st)
            if ((not numberp(v)) or
                (v in pmap) or
                (not al_truthy(xan_term_is_int_p(v, terms))) or
                (not numberp(i1)) or
                (not numberp(i2)) or
                (i1 < 0) or
                (i1 >= bank_n) or
                (i2 < 0) or
                (i2 >= bank_n)):
                return cons(None, None)
            else:
                l1 = bank.get(i1)
                l2 = bank.get(i2)
                s = xan_lin_add(l1, l2)
                if (al_num_eq(head(s), 0) and (tail(s) is None) and al_num_eq(xan_lin_coeff(tail(l1), v), 1)):
                    pv = xan_k_poly_of_lin_rhs(v, head(l1), tail(l1), pmap)
                    return xan_k_poly_replay_defs(tail(steps), bank, bank_n, terms, map_put(pmap, v, pv))
                else:
                    return cons(None, None)
        elif (al_eq(tag, sym("mul-def")) and al_num_eq(xan_proper_list_len(st), 2)):
            v = nth(1, st)
            if ((not numberp(v)) or (v in pmap) or (not (v in terms))):
                return cons(None, None)
            else:
                td = terms.get(v)
                if (not al_eq(al_at(td, 0), sym("mul"))):
                    return cons(None, None)
                else:
                    va = al_at(td, 1)
                    vb = al_at(td, 2)
                    if (al_num_eq(va, v) or
                        al_num_eq(vb, v) or
                        (not al_truthy(xan_term_is_int_p(va, terms))) or
                        (not al_truthy(xan_term_is_int_p(vb, terms)))):
                        return cons(None, None)
                    else:
                        pa = al_map_get_or(pmap, va, xan_poly_var(va))
                        pb = al_map_get_or(pmap, vb, xan_poly_var(vb))
                        pv = xan_poly_mul(pa, pb)
                        return xan_k_poly_replay_defs(tail(steps), bank, bank_n, terms, map_put(pmap, v, pv))
        else:
            return cons(None, None)

# Zero-trust kernel check proving v1 = v2 via replayed linear and multiplicative polynomial definitions.
def xan_k_check_poly_def_eq(bank, bank_n, terms, v1, v2, def_steps):
    if ((not al_truthy(xan_term_is_int_p(v1, terms))) or
        (not al_truthy(xan_term_is_int_p(v2, terms))) or
        (not al_truthy(xan_proper_list_p(def_steps)))):
        return None
    else:
        r = xan_k_poly_replay_defs(def_steps, bank, bank_n, terms, {})
        if (head(r) is None):
            return None
        else:
            pmap = tail(r)
            p1 = al_map_get_or(pmap, v1, xan_poly_var(v1))
            p2 = al_map_get_or(pmap, v2, xan_poly_var(v2))
            return al_equal(p1, p2)

# Helper: check if pair (t1 . t2) or (t2 . t1) is in list of pairs (exact BigInt =)
def xan_pair_mem_sym_p(xs, a, b):
    if (xs is None):
        return None
    else:
        p = head(xs)
        if ((al_num_eq(head(p), a) and al_num_eq(tail(p), b)) or
            (al_num_eq(head(p), b) and al_num_eq(tail(p), a))):
            return True
        else:
            return xan_pair_mem_sym_p(tail(xs), a, b)

# Return true for exact integer vector kinds (i64vec, i32vec, u8vec), excluding quantizing f32vec.
def xan_exact_int_vec_kind_p(vt):
    return (al_eq(vt, sym("i64vec")) or (al_eq(vt, sym("i32vec")) or al_eq(vt, sym("u8vec"))))

# Kernel check proving two terms are semantically disjoint (distinct ADT ctors, bool lits, or exact str/sym lits).
def xan_terms_disjoint_p(t1, t2, terms):
    if ((not numberp(t1)) or (not numberp(t2)) or (not (t1 in terms)) or (not (t2 in terms))):
        return None
    else:
        d1 = terms.get(t1)
        d2 = terms.get(t2)
        if (al_eq(al_at(d1, 0), sym("app")) and al_eq(al_at(d2, 0), sym("app"))):
            op1 = al_at(d1, 1)
            op2 = al_at(d2, 1)
            if (pairp(op1) and al_eq(head(op1), sym("ctor")) and pairp(op2) and al_eq(head(op2), sym("ctor"))):
                return al_bool((not al_eq(tail(op1), tail(op2))))
            elif (pairp(op1) and
                al_eq(head(op1), sym("bool-lit")) and
                pairp(op2) and
                al_eq(head(op2), sym("bool-lit"))):
                return al_bool((not al_eq(tail(op1), tail(op2))))
            elif (pairp(op1) and al_eq(head(op1), sym("lit")) and pairp(op2) and al_eq(head(op2), sym("lit"))):
                k1 = al_at(d1, 3)
                k2 = al_at(d2, 3)
                return (
                    (al_eq(k1, sym("str")) or al_eq(k1, sym("sym"))) and
                    (al_eq(k1, k2) and al_bool((not al_equal(tail(op1), tail(op2)))))
                )
            else:
                return None
        else:
            return None

# Kernel Term-Equality Checker (xan-k-check-teq) -- enforces matching term kinds + exact int checks
# Kernel helper verifying pointwise term-equality proofs across argument lists for congruence.
def xan_k_check_teq_list(hyps_le, hyps_teq, terms, pfs, a1, a2, depth):
    if ((pfs is None) and (a1 is None) and (a2 is None)):
        return True
    elif ((not pairp(pfs)) or (not pairp(a1)) or (not pairp(a2))):
        return None
    else:
        return (
            xan_k_check_teq_list(hyps_le, hyps_teq, terms, tail(pfs), tail(a1), tail(a2), depth)
            if al_truthy(xan_k_check_teq(hyps_le, hyps_teq, terms, head(pfs), head(a1), head(a2), al_wrap((depth + 1))))
            else None
        )

# Zero-trust kernel checker for term-equality proofs (refl, hyp, sym, trans, congr, lia-eq, struct-proj, vec axioms, ctor-inj).
def xan_k_check_teq(hyps_le, hyps_teq, terms, pf, t1, t2, depth):
    if ((depth > 64) or
        (not pairp(pf)) or
        (not al_truthy(xan_proper_list_p(pf))) or
        (not numberp(t1)) or
        (not numberp(t2)) or
        (not (t1 in terms)) or
        (not (t2 in terms)) or
        al_truthy((
            lambda k1, k2:
                al_bool((not (al_equal(k1, k2) or (al_truthy(xan_int_k_p(k1)) and al_truthy(xan_int_k_p(k2))))))
        )(xan_term_kind(t1, terms), xan_term_kind(t2, terms)))):
        return None
    else:
        tag = head(pf)
        if al_eq(tag, sym("refl")):
            return al_bool(al_num_eq(t1, t2))
        elif al_eq(tag, sym("hyp")):
            return xan_pair_mem_sym_p(hyps_teq, t1, t2)
        elif (al_eq(tag, sym("sym")) and al_num_eq(xan_proper_list_len(pf), 2)):
            return xan_k_check_teq(hyps_le, hyps_teq, terms, head(tail(pf)), t2, t1, al_wrap((depth + 1)))
        elif (al_eq(tag, sym("trans")) and al_num_eq(xan_proper_list_len(pf), 4)):
            mid = nth(1, pf)
            return (
                (
                    (
                        xan_k_check_teq(hyps_le, hyps_teq, terms, nth(3, pf), mid, t2, al_wrap((depth + 1)))
                        if al_truthy(xan_k_check_teq(hyps_le, hyps_teq, terms, nth(2, pf), t1, mid, al_wrap((depth + 1))))
                        else None
                    )
                    if (mid in terms)
                    else None
                )
                if numberp(mid)
                else None
            )
        elif (al_eq(tag, sym("congr")) and al_num_eq(xan_proper_list_len(pf), 2)):
            d1 = terms.get(t1)
            d2 = terms.get(t2)
            return (
                (
                    (
                        (
                            xan_k_check_teq_list(hyps_le, hyps_teq, terms, head(tail(pf)), al_at(d1, 2), al_at(d2, 2), depth)
                            if al_truthy(xan_proper_list_p(head(tail(pf))))
                            else None
                        )
                        if al_equal(al_at(d1, 1), al_at(d2, 1))
                        else None
                    )
                    if al_eq(al_at(d2, 0), sym("app"))
                    else None
                )
                if al_eq(al_at(d1, 0), sym("app"))
                else None
            )
        elif (al_eq(tag, sym("lia-eq")) and al_num_eq(xan_proper_list_len(pf), 3)):
            if (not (al_truthy(xan_term_is_int_p(t1, terms)) and al_truthy(xan_term_is_int_p(t2, terms)))):
                return None
            else:
                lt_ineq = xan_lin_lt(t1, t2)
                gt_ineq = xan_lin_lt(t2, t1)
                return (
                    xan_k_check_refutation(cons(gt_ineq, hyps_le), hyps_teq, None, terms, nth(2, pf), al_wrap((depth + 1)))
                    if al_truthy(xan_k_check_refutation(cons(lt_ineq, hyps_le), hyps_teq, None, terms, nth(1, pf), al_wrap((depth + 1))))
                    else None
                )
        elif (al_eq(tag, sym("struct-proj")) and al_num_eq(xan_proper_list_len(pf), 2)):
            idx = head(tail(pf))
            d1 = terms.get(t1)
            if (not (numberp(idx) and
                (idx >= 0) and
                al_eq(al_at(d1, 0), sym("app")) and
                pairp(al_at(d1, 1)) and
                al_eq(head(al_at(d1, 1)), sym("sget")) and
                al_num_eq(xan_proper_list_len(al_at(d1, 2)), 1))):
                return None
            else:
                op1 = tail(al_at(d1, 1))
                sn1 = head(op1)
                fi1 = tail(op1)
                arg = head(al_at(d1, 2))
                if (not (al_num_eq(fi1, idx) and (arg in terms))):
                    return None
                else:
                    da = terms.get(arg)
                    return (
                        al_eq(al_at(da, 0), sym("app")) and
                        (
                            pairp(al_at(da, 1)) and
                            (
                                al_eq(head(al_at(da, 1)), sym("smake")) and
                                (
                                    al_eq(tail(al_at(da, 1)), sn1) and
                                    (
                                        al_bool((idx < xan_proper_list_len(al_at(da, 2)))) and
                                        al_bool(al_num_eq(nth(idx, al_at(da, 2)), t2))
                                    )
                                )
                            )
                        )
                    )
        elif (al_eq(tag, sym("vec-ref-set-same")) and al_num_eq(xan_proper_list_len(pf), 5)):
            eq_ij = nth(1, pf)
            vlen_id = nth(2, pf)
            cert_ge0 = nth(3, pf)
            cert_lt = nth(4, pf)
            d1 = terms.get(t1)
            if (not (al_eq(al_at(d1, 0), sym("app")) and
                pairp(al_at(d1, 1)) and
                al_eq(head(al_at(d1, 1)), sym("vref")) and
                al_truthy(xan_exact_int_vec_kind_p(tail(al_at(d1, 1)))) and
                al_num_eq(xan_proper_list_len(al_at(d1, 2)), 2))):
                return None
            else:
                vt = tail(al_at(d1, 1))
                vs = nth(0, al_at(d1, 2))
                j = nth(1, al_at(d1, 2))
                if (not ((vs in terms) and
                    (vlen_id in terms) and
                    al_truthy(xan_term_is_int_p(j, terms)) and
                    al_truthy(xan_term_is_int_p(vlen_id, terms)))):
                    return None
                else:
                    ds = terms.get(vs)
                    dl = terms.get(vlen_id)
                    if (not (al_eq(al_at(ds, 0), sym("app")) and
                        pairp(al_at(ds, 1)) and
                        al_eq(head(al_at(ds, 1)), sym("vset")) and
                        al_eq(tail(al_at(ds, 1)), vt) and
                        al_num_eq(xan_proper_list_len(al_at(ds, 2)), 3) and
                        al_eq(al_at(dl, 0), sym("app")) and
                        al_eq(al_at(dl, 1), sym("vlen")) and
                        al_num_eq(xan_proper_list_len(al_at(dl, 2)), 1) and
                        al_num_eq(head(al_at(dl, 2)), nth(0, al_at(ds, 2))))):
                        return None
                    else:
                        i = nth(1, al_at(ds, 2))
                        x = nth(2, al_at(ds, 2))
                        return (
                            (
                                (
                                    (
                                        (
                                            xan_k_check_refutation(cons(xan_lin_diff(vlen_id, i), hyps_le), hyps_teq, None, terms, cert_lt, al_wrap((depth + 1)))
                                            if al_truthy(xan_k_check_refutation(cons(xan_lin_add(xan_lin_var(i), xan_lin_const(1)), hyps_le), hyps_teq, None, terms, cert_ge0, al_wrap((depth + 1))))
                                            else None
                                        )
                                        if al_truthy(xan_k_check_teq(hyps_le, hyps_teq, terms, eq_ij, i, j, al_wrap((depth + 1))))
                                        else None
                                    )
                                    if al_truthy(xan_term_is_int_p(x, terms))
                                    else None
                                )
                                if al_truthy(xan_term_is_int_p(i, terms))
                                else None
                            )
                            if al_num_eq(x, t2)
                            else None
                        )
        elif (al_eq(tag, sym("vec-ref-make")) and al_num_eq(xan_proper_list_len(pf), 3)):
            cert_ge0 = nth(1, pf)
            cert_lt = nth(2, pf)
            d1 = terms.get(t1)
            if (not (al_eq(al_at(d1, 0), sym("app")) and
                pairp(al_at(d1, 1)) and
                al_eq(head(al_at(d1, 1)), sym("vref")) and
                al_truthy(xan_exact_int_vec_kind_p(tail(al_at(d1, 1)))) and
                al_num_eq(xan_proper_list_len(al_at(d1, 2)), 2))):
                return None
            else:
                vt = tail(al_at(d1, 1))
                vm = nth(0, al_at(d1, 2))
                j = nth(1, al_at(d1, 2))
                if (not ((vm in terms) and al_truthy(xan_term_is_int_p(j, terms)))):
                    return None
                else:
                    dm = terms.get(vm)
                    if (not (al_eq(al_at(dm, 0), sym("app")) and
                        pairp(al_at(dm, 1)) and
                        al_eq(head(al_at(dm, 1)), sym("vmake")) and
                        al_eq(tail(al_at(dm, 1)), vt) and
                        al_num_eq(xan_proper_list_len(al_at(dm, 2)), 2))):
                        return None
                    else:
                        n = nth(0, al_at(dm, 2))
                        x = nth(1, al_at(dm, 2))
                        return (
                            (
                                (
                                    (
                                        xan_k_check_refutation(cons(xan_lin_diff(n, j), hyps_le), hyps_teq, None, terms, cert_lt, al_wrap((depth + 1)))
                                        if al_truthy(xan_k_check_refutation(cons(xan_lin_add(xan_lin_var(j), xan_lin_const(1)), hyps_le), hyps_teq, None, terms, cert_ge0, al_wrap((depth + 1))))
                                        else None
                                    )
                                    if al_truthy(xan_term_is_int_p(x, terms))
                                    else None
                                )
                                if al_truthy(xan_term_is_int_p(n, terms))
                                else None
                            )
                            if al_num_eq(x, t2)
                            else None
                        )
        elif (al_eq(tag, sym("ctor-inj")) and al_num_eq(xan_proper_list_len(pf), 5)):
            c1 = nth(1, pf)
            c2 = nth(2, pf)
            idx = nth(3, pf)
            eq_c = nth(4, pf)
            if (not (numberp(c1) and
                numberp(c2) and
                (c1 in terms) and
                (c2 in terms) and
                numberp(idx) and
                (idx >= 0))):
                return None
            else:
                d1 = terms.get(c1)
                d2 = terms.get(c2)
                return (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    xan_k_check_teq(hyps_le, hyps_teq, terms, eq_c, c1, c2, al_wrap((depth + 1)))
                                                    if al_num_eq(nth(idx, al_at(d2, 2)), t2)
                                                    else None
                                                )
                                                if al_num_eq(nth(idx, al_at(d1, 2)), t1)
                                                else None
                                            )
                                            if (idx < xan_proper_list_len(al_at(d2, 2)))
                                            else None
                                        )
                                        if (idx < xan_proper_list_len(al_at(d1, 2)))
                                        else None
                                    )
                                    if al_equal(al_at(d1, 1), al_at(d2, 1))
                                    else None
                                )
                                if al_eq(head(al_at(d1, 1)), sym("ctor"))
                                else None
                            )
                            if pairp(al_at(d1, 1))
                            else None
                        )
                        if al_eq(al_at(d2, 0), sym("app"))
                        else None
                    )
                    if al_eq(al_at(d1, 0), sym("app"))
                    else None
                )
        else:
            return None

# Kernel CG Bank Loader & Step Replayer
# Load initial linear inequality hypotheses into the kernel's 0-indexed CG proof bank.
def xan_k_load_bank(hyps, idx, bank):
    if (hyps is None):
        return cons(idx, bank)
    else:
        return xan_k_load_bank(tail(hyps), al_wrap((idx + 1)), map_put(bank, idx, head(hyps)))

# Kernel check computing a strictly positive-weight Farkas linear combination of existing bank inequalities.
def xan_k_eval_comb(wlist, bank, bank_n, acc):
    if (wlist is None):
        return cons(True, acc)
    elif (not pairp(wlist)):
        return cons(None, None)
    else:
        p = head(wlist)
        if (not (pairp(p) and
            numberp(head(p)) and
            numberp(tail(p)) and
            (head(p) >= 0) and
            (head(p) < bank_n) and
            (tail(p) > 0))):
            return cons(None, None)
        else:
            scaled = xan_lin_scale(bank.get(head(p)), tail(p))
            return xan_k_eval_comb(tail(wlist), bank, bank_n, xan_lin_add(acc, scaled))

# Check if inequality is strictly single-variable s*x_v + k <= 0 with s in {1, -1}
def xan_k_extract_unit_bound(lin, expected_v):
    cs = tail(lin)
    if (pairp(cs) and (tail(cs) is None) and al_num_eq(head(head(cs)), expected_v)):
        s = tail(head(cs))
        if (al_num_eq(s, 1) or al_num_eq(s, -1)):
            return cons(s, head(lin))
        else:
            return None
    else:
        return None

# Kernel McCormick step: re-derive the bilinear envelope for mv = va*vb from two unit bounds in the bank (nil rejects).
def xan_k_cg_mccormick(st, bank, bank_n, terms):
    mv = nth(1, st)
    i1 = nth(2, st)
    i2 = nth(3, st)
    if (not (numberp(mv) and
        (mv in terms) and
        numberp(i1) and
        numberp(i2) and
        (i1 >= 0) and
        (i1 < bank_n) and
        (i2 >= 0) and
        (i2 < bank_n))):
        return None
    else:
        td = terms.get(mv)
        if (not al_eq(al_at(td, 0), sym("mul"))):
            return None
        else:
            va = al_at(td, 1)
            vb = al_at(td, 2)
            if (not (al_truthy(xan_term_is_int_p(va, terms)) and al_truthy(xan_term_is_int_p(vb, terms)))):
                return None
            else:
                b1 = xan_k_extract_unit_bound(bank.get(i1), va)
                b2 = xan_k_extract_unit_bound(bank.get(i2), vb)
                if ((b1 is None) or (b2 is None)):
                    return None
                else:
                    s1 = head(b1)
                    k1 = tail(b1)
                    s2 = head(b2)
                    k2 = tail(b2)
                    l0 = xan_lin_const((0 - (k1 * k2)))
                    l1 = xan_lin_add(l0, xan_lin_var_c(mv, (0 - (s1 * s2))))
                    l2 = xan_lin_add(l1, xan_lin_var_c(va, (0 - (s1 * k2))))
                    return xan_lin_add(l2, xan_lin_var_c(vb, (0 - (s2 * k1))))

# Kernel mul-const step: (mul-const mvar which-arg idx-le idx-ge side) pins one factor to c by two opposite unit bounds.
def xan_k_cg_mul_const(st, bank, bank_n, terms):
    mv = nth(1, st)
    wa = nth(2, st)
    i1 = nth(3, st)
    i2 = nth(4, st)
    side = nth(5, st)
    if (not (numberp(mv) and
        (mv in terms) and
        numberp(wa) and
        (al_num_eq(wa, 0) or al_num_eq(wa, 1)) and
        numberp(side) and
        (al_num_eq(side, 1) or al_num_eq(side, -1)) and
        numberp(i1) and
        numberp(i2) and
        (i1 >= 0) and
        (i1 < bank_n) and
        (i2 >= 0) and
        (i2 < bank_n))):
        return None
    else:
        td = terms.get(mv)
        if (not al_eq(al_at(td, 0), sym("mul"))):
            return None
        else:
            va = al_at(td, 1)
            vb = al_at(td, 2)
            if (not (al_truthy(xan_term_is_int_p(va, terms)) and al_truthy(xan_term_is_int_p(vb, terms)))):
                return None
            else:
                vc = (va if al_num_eq(wa, 0) else vb)
                vo = (vb if al_num_eq(wa, 0) else va)
                b1 = xan_k_extract_unit_bound(bank.get(i1), vc)
                b2 = xan_k_extract_unit_bound(bank.get(i2), vc)
                if ((not (b1 is None)) and
                    (not (b2 is None)) and
                    al_num_eq(head(b1), 1) and
                    al_num_eq(head(b2), -1) and
                    al_num_eq((tail(b1) + tail(b2)), 0)):
                    c = tail(b2)
                    eq_lin = xan_lin_sub(xan_lin_var(mv), xan_lin_var_c(vo, c))
                    if al_num_eq(side, 1):
                        return eq_lin
                    else:
                        return xan_lin_neg(eq_lin)
                else:
                    return None

# Kernel mul-sq step: a square term x*x of an integer x yields -mv <= 0 (nil rejects).
def xan_k_cg_mul_sq(st, terms):
    mv = nth(1, st)
    if (not (numberp(mv) and (mv in terms))):
        return None
    else:
        td = terms.get(mv)
        if (al_eq(al_at(td, 0), sym("mul")) and
            al_num_eq(al_at(td, 1), al_at(td, 2)) and
            al_truthy(xan_term_is_int_p(al_at(td, 1), terms))):
            return xan_lin_var_c(mv, -1)
        else:
            return None

# Kernel fdiv-c step: one side (w = 1 or 2) of the floor-division-by-constant bracket for qv = floor(va / d).
def xan_k_cg_fdiv_c(st, terms):
    qv = nth(1, st)
    w = nth(2, st)
    if (not (numberp(qv) and (qv in terms) and numberp(w) and (al_num_eq(w, 1) or al_num_eq(w, 2)))):
        return None
    else:
        td = terms.get(qv)
        if (not al_eq(al_at(td, 0), sym("fdiv-c"))):
            return None
        else:
            va = al_at(td, 1)
            d = al_at(td, 2)
            if ((not al_truthy(xan_term_is_int_p(va, terms))) or (not numberp(d)) or al_num_eq(d, 0)):
                return None
            elif (d > 0):
                if al_num_eq(w, 1):
                    return xan_lin_sub(xan_lin_var_c(qv, d), xan_lin_var(va))
                else:
                    return xan_lin_add(xan_lin_sub(xan_lin_var(va), xan_lin_var_c(qv, d)), xan_lin_const((1 - d)))
            elif al_num_eq(w, 1):
                return xan_lin_sub(xan_lin_var(va), xan_lin_var_c(qv, d))
            else:
                return xan_lin_add(xan_lin_sub(xan_lin_var_c(qv, d), xan_lin_var(va)), xan_lin_const((d + 1)))

# Kernel fmod-c step: one of the four (w = 1..4) floor-mod-by-constant facts linking rv, qv = floor(va / d) and va.
def xan_k_cg_fmod_c(st, terms):
    rv = nth(1, st)
    qv = nth(2, st)
    w = nth(3, st)
    if (not (numberp(rv) and
        numberp(qv) and
        (rv in terms) and
        (qv in terms) and
        numberp(w) and
        (w >= 1) and
        (w <= 4))):
        return None
    else:
        tr = terms.get(rv)
        tq = terms.get(qv)
        if (not (al_eq(al_at(tr, 0), sym("fmod-c")) and
            al_eq(al_at(tq, 0), sym("fdiv-c")) and
            al_num_eq(al_at(tr, 1), al_at(tq, 1)) and
            al_truthy(xan_term_is_int_p(al_at(tr, 1), terms)) and
            numberp(al_at(tr, 2)) and
            numberp(al_at(tq, 2)) and
            al_num_eq(al_at(tr, 2), al_at(tq, 2)) and
            (not al_num_eq(al_at(tr, 2), 0)))):
            return None
        else:
            va = al_at(tr, 1)
            d = al_at(tr, 2)
            if al_num_eq(w, 1):
                return xan_lin_add(xan_lin_diff(rv, va), xan_lin_var_c(qv, d))
            elif al_num_eq(w, 2):
                return xan_lin_sub(xan_lin_diff(va, rv), xan_lin_var_c(qv, d))
            elif al_num_eq(w, 3):
                if (d > 0):
                    return xan_lin_var_c(rv, -1)
                else:
                    return xan_lin_var(rv)
            else:
                if (d > 0):
                    return xan_lin_add(xan_lin_var(rv), xan_lin_const((1 - d)))
                else:
                    return xan_lin_add(xan_lin_var_c(rv, -1), xan_lin_const((d + 1)))

# Kernel fdiv-var step: (fdiv-var qv rv pv idx-sign which) floor division by a sign-bounded variable divisor.
def xan_k_cg_fdiv_var(st, bank, bank_n, terms):
    qv = nth(1, st)
    rv = nth(2, st)
    pv = nth(3, st)
    isign = nth(4, st)
    w = nth(5, st)
    if (not (numberp(qv) and
        numberp(rv) and
        numberp(pv) and
        (qv in terms) and
        (rv in terms) and
        (pv in terms) and
        numberp(isign) and
        (isign >= 0) and
        (isign < bank_n) and
        numberp(w) and
        (w >= 1) and
        (w <= 4))):
        return None
    else:
        tq = terms.get(qv)
        tr = terms.get(rv)
        tp = terms.get(pv)
        if (not (al_eq(al_at(tq, 0), sym("fdiv")) and
            al_eq(al_at(tr, 0), sym("fmod")) and
            al_eq(al_at(tp, 0), sym("mul")) and
            al_num_eq(al_at(tq, 1), al_at(tr, 1)) and
            al_num_eq(al_at(tq, 2), al_at(tr, 2)) and
            al_num_eq(al_at(tp, 1), qv) and
            al_num_eq(al_at(tp, 2), al_at(tq, 2)) and
            al_truthy(xan_term_is_int_p(al_at(tq, 1), terms)) and
            al_truthy(xan_term_is_int_p(al_at(tq, 2), terms)))):
            return None
        else:
            va = al_at(tq, 1)
            vd = al_at(tq, 2)
            sb = xan_k_extract_unit_bound(bank.get(isign), vd)
            is_pos = (
                al_bool((not (sb is None))) and
                (al_bool(al_num_eq(head(sb), -1)) and al_bool((tail(sb) >= 1)))
            )
            is_neg = (al_bool((not (sb is None))) and (al_bool(al_num_eq(head(sb), 1)) and al_bool((tail(sb) >= 1))))
            if (not (al_truthy(is_pos) or al_truthy(is_neg))):
                return None
            elif al_num_eq(w, 1):
                return xan_lin_sub(xan_lin_add(xan_lin_var(pv), xan_lin_var(rv)), xan_lin_var(va))
            elif al_num_eq(w, 2):
                return xan_lin_sub(xan_lin_var(va), xan_lin_add(xan_lin_var(pv), xan_lin_var(rv)))
            elif al_num_eq(w, 3):
                if al_truthy(is_pos):
                    return xan_lin_var_c(rv, -1)
                else:
                    return xan_lin_var(rv)
            else:
                if al_truthy(is_pos):
                    return xan_lin_lt(rv, vd)
                else:
                    return xan_lin_lt(vd, rv)

# Kernel poly-eq / teq-le steps: an equality v1 = v2 justified by polynomial definitions or a term-equality proof.
def xan_k_cg_eq_step(st, tag, bank, bank_n, hyps_le, hyps_teq, terms, depth):
    v1 = nth(1, st)
    v2 = nth(2, st)
    pf = nth(3, st)
    side = nth(4, st)
    if (numberp(side) and
        (al_num_eq(side, 1) or al_num_eq(side, -1)) and
        al_truthy((
            (
                xan_k_check_poly_def_eq(bank, bank_n, terms, v1, v2, pf)
                if al_truthy(xan_proper_list_p(pf))
                else None
            )
            if al_eq(tag, sym("poly-eq"))
            else (
                (
                    xan_k_check_teq(hyps_le, hyps_teq, terms, pf, v1, v2, al_wrap((depth + 1)))
                    if al_truthy(xan_term_is_int_p(v2, terms))
                    else None
                )
                if al_truthy(xan_term_is_int_p(v1, terms))
                else None
            )
        ))):
        if al_num_eq(side, 1):
            return xan_lin_diff(v1, v2)
        else:
            return xan_lin_diff(v2, v1)
    else:
        return None

# Derive the linear fact of one certificate step against the current bank, or nil when the kernel rejects it.
def xan_k_cg_step(st, bank, bank_n, hyps_le, hyps_teq, terms, depth):
    tag = (head(st) if (pairp(st) and al_truthy(xan_proper_list_p(st))) else None)
    n = (xan_proper_list_len(st) if (pairp(st) and al_truthy(xan_proper_list_p(st))) else 0)
    if (al_eq(tag, sym("comb")) and
        al_num_eq(n, 2) and
        pairp(head(tail(st))) and
        al_truthy(xan_proper_list_p(head(tail(st))))):
        cr = xan_k_eval_comb(head(tail(st)), bank, bank_n, xan_lin_const(0))
        if (head(cr) is None):
            return None
        else:
            return tail(cr)
    elif (al_eq(tag, sym("div")) and al_num_eq(n, 3)):
        idx = nth(1, st)
        d = nth(2, st)
        if (not (numberp(idx) and numberp(d) and (idx >= 0) and (idx < bank_n) and (d > 0))):
            return None
        else:
            return xan_lin_cg_div(bank.get(idx), d)
    elif (al_eq(tag, sym("mccormick")) and al_num_eq(n, 4)):
        return xan_k_cg_mccormick(st, bank, bank_n, terms)
    elif (al_eq(tag, sym("mul-const")) and al_num_eq(n, 6)):
        return xan_k_cg_mul_const(st, bank, bank_n, terms)
    elif (al_eq(tag, sym("mul-sq")) and al_num_eq(n, 2)):
        return xan_k_cg_mul_sq(st, terms)
    elif (al_eq(tag, sym("fdiv-c")) and al_num_eq(n, 3)):
        return xan_k_cg_fdiv_c(st, terms)
    elif (al_eq(tag, sym("fmod-c")) and al_num_eq(n, 4)):
        return xan_k_cg_fmod_c(st, terms)
    elif (al_eq(tag, sym("fdiv-var")) and al_num_eq(n, 6)):
        return xan_k_cg_fdiv_var(st, bank, bank_n, terms)
    elif ((al_eq(tag, sym("poly-eq")) or al_eq(tag, sym("teq-le"))) and al_num_eq(n, 5)):
        return xan_k_cg_eq_step(st, tag, bank, bank_n, hyps_le, hyps_teq, terms, depth)
    else:
        return None

# Zero-trust kernel step replayer verifying comb, div, mccormick, mul-const, mul-sq, fdiv/fmod, poly-eq, and teq-le deductions.
def xan_k_replay_cg(steps, bank, bank_n, hyps_le, hyps_teq, terms, depth):
    if (steps is None):
        return cons(True, cons(bank_n, bank))
    elif (not pairp(steps)):
        return cons(None, None)
    else:
        res = xan_k_cg_step(head(steps), bank, bank_n, hyps_le, hyps_teq, terms, depth)
        if (res is None):
            return cons(None, None)
        else:
            return xan_k_replay_cg(tail(steps), map_put(bank, bank_n, res), al_wrap((bank_n + 1)), hyps_le, hyps_teq, terms, depth)

# Index the immutable hypothesis list directly for the sparse, no-derivation proof path.
# local
def xan_k_hyp_at(hyps: list[Any], idx: int) -> Any:
    if (hyps is None):
        return None
    elif al_num_eq(idx, 0):
        return head(hyps)
    else:
        return xan_k_hyp_at(tail(hyps), al_wrap((idx - 1)))

# Replay a single combination using the same positive integral weights and exact linear arithmetic as the bank.
# local
def xan_k_comb_hyps(weights: list[Any], hyps: list[Any], n: int, acc) -> tuple[bool, Any]:
    if (weights is None):
        return cons(True, acc)
    else:
        p = head(weights)
        if (not (pairp(p) and
            numberp(head(p)) and
            numberp(tail(p)) and
            (head(p) >= 0) and
            (head(p) < n) and
            (tail(p) > 0))):
            return cons(None, None)
        else:
            scaled = xan_lin_scale(xan_k_hyp_at(hyps, head(p)), tail(p))
            return xan_k_comb_hyps(tail(weights), hyps, n, xan_lin_add(acc, scaled))

# Main Zero-Trust Proof Kernel Entrypoint
def xan_k_check_refutation(hyps_le, hyps_teq, hyps_tne, terms, cert, depth):
    if ((depth > 64) or (not pairp(cert)) or (not al_truthy(xan_proper_list_p(cert)))):
        return None
    else:
        tag = head(cert)
        if (al_eq(tag, sym("cg")) and al_num_eq(xan_proper_list_len(cert), 3)):
            steps = nth(1, cert)
            cidx = nth(2, cert)
            if (not (numberp(cidx) and (cidx >= 0) and al_truthy(xan_proper_list_p(steps)))):
                return None
            elif (steps is None):
                return (
                    xan_lin_is_contra_p(xan_k_hyp_at(hyps_le, cidx))
                    if (cidx < xan_proper_list_len(hyps_le))
                    else None
                )
            elif ((tail(steps) is None) and
                pairp(head(steps)) and
                al_eq(caar(steps), sym("comb")) and
                al_num_eq(xan_proper_list_len(head(steps)), 2) and
                al_num_eq(cidx, xan_proper_list_len(hyps_le))):
                weights = head(tail(head(steps)))
                return (
                    (
                        (
                            lambda r:
                                (xan_lin_is_contra_p(tail(r)) if al_truthy(head(r)) else None)
                        )(xan_k_comb_hyps(weights, hyps_le, cidx, xan_lin_const(0)))
                        if al_truthy(xan_proper_list_p(weights))
                        else None
                    )
                    if pairp(weights)
                    else None
                )
            else:
                loaded = xan_k_load_bank(hyps_le, 0, {})
                rr = xan_k_replay_cg(steps, tail(loaded), head(loaded), hyps_le, hyps_teq, terms, depth)
                return (
                    (xan_lin_is_contra_p(tail(tail(rr)).get(cidx)) if (cidx < head(tail(rr))) else None)
                    if al_truthy(head(rr))
                    else None
                )
        elif (al_eq(tag, sym("split")) and al_num_eq(xan_proper_list_len(cert), 5)):
            lexpr = nth(1, cert)
            k = nth(2, cert)
            lcert = nth(3, cert)
            rcert = nth(4, cert)
            if (not (al_truthy(xan_lin_valid_p(lexpr, terms)) and numberp(k))):
                return None
            else:
                left_le = xan_lin_add(lexpr, xan_lin_const((0 - k)))
                right_le = xan_lin_add(xan_lin_neg(lexpr), xan_lin_const((k + 1)))
                return (
                    xan_k_check_refutation(cons(right_le, hyps_le), hyps_teq, hyps_tne, terms, rcert, al_wrap((depth + 1)))
                    if al_truthy(xan_k_check_refutation(cons(left_le, hyps_le), hyps_teq, hyps_tne, terms, lcert, al_wrap((depth + 1))))
                    else None
                )
        elif (al_eq(tag, sym("teq-contra")) and al_num_eq(xan_proper_list_len(cert), 4)):
            t1 = nth(1, cert)
            t2 = nth(2, cert)
            epf = nth(3, cert)
            return (
                (
                    (
                        xan_k_check_teq(hyps_le, hyps_teq, terms, epf, t1, t2, al_wrap((depth + 1)))
                        if al_truthy(xan_pair_mem_sym_p(hyps_tne, t1, t2))
                        else None
                    )
                    if numberp(t2)
                    else None
                )
                if numberp(t1)
                else None
            )
        elif (al_eq(tag, sym("ctor-disjoint")) and al_num_eq(xan_proper_list_len(cert), 4)):
            t1 = nth(1, cert)
            t2 = nth(2, cert)
            epf = nth(3, cert)
            return (
                (
                    (
                        xan_k_check_teq(hyps_le, hyps_teq, terms, epf, t1, t2, al_wrap((depth + 1)))
                        if al_truthy(xan_terms_disjoint_p(t1, t2, terms))
                        else None
                    )
                    if numberp(t2)
                    else None
                )
                if numberp(t1)
                else None
            )
        else:
            return None

# Append a directed equality-proof edge to one node's adjacency list in the CC proof graph.
def xan_s_adj_add_one(adj, a, b, pf):
    return map_put(adj, a, cons(cons(b, pf), adj.get(a)))

# Insert a bidirectional equality proof edge (forward and sym) into the CC proof graph.
def xan_s_adj_add(adj, a, b, pf):
    if al_num_eq(a, b):
        return adj
    else:
        return xan_s_adj_add_one(xan_s_adj_add_one(adj, a, b, pf), b, a, [sym("sym"), pf])

# Seed the congruence-closure proof graph with all path term-equality hypotheses.
def xan_s_cc_init_hyps(hyps_teq, adj):
    if (hyps_teq is None):
        return adj
    else:
        p = head(hyps_teq)
        return xan_s_cc_init_hyps(tail(hyps_teq), xan_s_adj_add(adj, head(p), tail(p), [sym("hyp")]))

# O(1) amortized two-stack BFS shortest path from src to dst in adj -> proof or nil
def xan_s_cc_bfs_step(edges, cur: int, pf, qfront, qback, dst: int, adj, visited: XanIntuset):
    if (not (edges is None)):
        e = head(edges)
        nxt = head(e)
        epf = tail(e)
        if (nxt in visited):
            return xan_s_cc_bfs_step(tail(edges), cur, pf, qfront, qback, dst, adj, visited)
        else:
            npf = (epf if al_eq(head(pf), sym("refl")) else [sym("trans"), cur, pf, epf])
            if al_num_eq(nxt, dst):
                return npf
            else:
                return xan_s_cc_bfs_step(tail(edges), cur, pf, qfront, cons(cons(nxt, npf), qback), dst, adj, map_put(visited, nxt, True))
    elif (not (qfront is None)):
        item = head(qfront)
        ncur = head(item)
        npf = tail(item)
        if al_num_eq(ncur, dst):
            return npf
        else:
            return xan_s_cc_bfs_step(adj.get(ncur), ncur, npf, tail(qfront), qback, dst, adj, visited)
    elif (not (qback is None)):
        nf = reverse(qback)
        item = head(nf)
        ncur = head(item)
        npf = tail(item)
        if al_num_eq(ncur, dst):
            return npf
        else:
            return xan_s_cc_bfs_step(adj.get(ncur), ncur, npf, tail(nf), None, dst, adj, visited)
    else:
        return None

# Query the CC proof graph for a shortest certified term-equality proof between two term IDs.
def xan_s_cc_find_proof(adj, src, dst):
    if al_num_eq(src, dst):
        return [sym("refl"), src]
    elif (al_num_eq(al_len(adj), 0) or (adj.get(src) is None) or (adj.get(dst) is None)):
        return None
    else:
        v0: XanIntuset = map_put({}, src, True)
        return xan_s_cc_bfs_step(adj.get(src), src, [sym("refl"), src], None, None, dst, adj, v0)

# Add struct-proj edges directly from terms table
def xan_s_cc_add_struct_projs(tids, terms, adj):
    if (tids is None):
        return adj
    else:
        tid = head(tids)
        td = terms.get(tid)
        if (al_eq(al_at(td, 0), sym("app")) and
            pairp(al_at(td, 1)) and
            al_eq(head(al_at(td, 1)), sym("sget")) and
            al_num_eq(xan_proper_list_len(al_at(td, 2)), 1)):
            op = tail(al_at(td, 1))
            sn = head(op)
            fi = tail(op)
            arg = head(al_at(td, 2))
            if (arg in terms):
                da = terms.get(arg)
                if (al_eq(al_at(da, 0), sym("app")) and
                    pairp(al_at(da, 1)) and
                    al_eq(head(al_at(da, 1)), sym("smake")) and
                    al_eq(tail(al_at(da, 1)), sn) and
                    (fi < xan_proper_list_len(al_at(da, 2)))):
                    return xan_s_cc_add_struct_projs(tail(tids), terms, xan_s_adj_add(adj, tid, nth(fi, al_at(da, 2)), [sym("struct-proj"), fi]))
                else:
                    return xan_s_cc_add_struct_projs(tail(tids), terms, adj)
            else:
                return xan_s_cc_add_struct_projs(tail(tids), terms, adj)
        else:
            return xan_s_cc_add_struct_projs(tail(tids), terms, adj)

# Group app terms by (op . kind), preserving deterministic first-seen tid order (never merging distinct kinds).
def xan_s_cc_group_apps_loop(tids, terms, acc, op_order):
    if (tids is None):
        return cons(acc, op_order)
    else:
        tid = head(tids)
        td = terms.get(tid)
        if al_eq(al_at(td, 0), sym("app")):
            key = cons(al_at(td, 1), al_at(td, 3))
            old = acc.get(key)
            ord1 = (cons(key, op_order) if (old is None) else op_order)
            return xan_s_cc_group_apps_loop(tail(tids), terms, map_put(acc, key, cons(tid, old)), ord1)
        else:
            return xan_s_cc_group_apps_loop(tail(tids), terms, acc, op_order)

# Keep only operator buckets with at least two application terms since singleton buckets can never form a congruence pair.
def xan_s_cc_multi_buckets(ks, opmap, acc):
    if (ks is None):
        return acc
    else:
        b = opmap.get(head(ks))
        if (pairp(b) and pairp(tail(b))):
            return xan_s_cc_multi_buckets(tail(ks), opmap, cons(reverse(b), acc))
        else:
            return xan_s_cc_multi_buckets(tail(ks), opmap, acc)

# Group application term IDs by operator symbol and discard singletons to accelerate congruence-closure pair scanning.
def xan_s_cc_build_buckets(tids, terms):
    gr = xan_s_cc_group_apps_loop(tids, terms, {}, None)
    return xan_s_cc_multi_buckets(tail(gr), head(gr), None)

# Congruence closure step over app terms
# Collect CC equality proofs for every corresponding pair of arguments to derive a 'congr edge.
def xan_s_cc_args_proofs(a1, a2, adj, acc):
    if ((a1 is None) and (a2 is None)):
        return cons(True, reverse(acc))
    elif ((a1 is None) or (a2 is None)):
        return cons(None, None)
    else:
        p = xan_s_cc_find_proof(adj, head(a1), head(a2))
        if (p is None):
            return cons(None, None)
        else:
            return xan_s_cc_args_proofs(tail(a1), tail(a2), adj, cons(p, acc))

# Propagate ADT constructor injectivity by adding 'ctor-inj proof edges between fields of equal constructor terms.
def xan_s_cc_inj_fields(c1, c2, a1, a2, idx, eq_c, adj, changed):
    if ((a1 is None) or (a2 is None)):
        return cons(adj, changed)
    else:
        u1 = head(a1)
        u2 = head(a2)
        if (xan_s_cc_find_proof(adj, u1, u2) is None):
            return xan_s_cc_inj_fields(c1, c2, tail(a1), tail(a2), al_wrap((idx + 1)), eq_c, xan_s_adj_add(adj, u1, u2, [sym("ctor-inj"), c1, c2, idx, eq_c]), True)
        else:
            return xan_s_cc_inj_fields(c1, c2, tail(a1), tail(a2), al_wrap((idx + 1)), eq_c, adj, changed)

# Check one pair of matching-operator app terms for constructor injectivity or congruence closure.
def xan_s_cc_pair_step(id1, d1, rest, terms, adj, changed):
    if (rest is None):
        return cons(adj, changed)
    else:
        id2 = head(rest)
        d2 = terms.get(id2)
        existing = xan_s_cc_find_proof(adj, id1, id2)
        if (not (existing is None)):
            if (pairp(al_at(d1, 1)) and al_eq(head(al_at(d1, 1)), sym("ctor"))):
                ir = xan_s_cc_inj_fields(id1, id2, al_at(d1, 2), al_at(d2, 2), 0, existing, adj, changed)
                return xan_s_cc_pair_step(id1, d1, tail(rest), terms, head(ir), tail(ir))
            else:
                return xan_s_cc_pair_step(id1, d1, tail(rest), terms, adj, changed)
        else:
            ar = xan_s_cc_args_proofs(al_at(d1, 2), al_at(d2, 2), adj, None)
            if al_truthy(head(ar)):
                return xan_s_cc_pair_step(id1, d1, tail(rest), terms, xan_s_adj_add(adj, id1, id2, [sym("congr"), tail(ar)]), True)
            else:
                return xan_s_cc_pair_step(id1, d1, tail(rest), terms, adj, changed)

# Run one pairwise congruence-discovery pass over a single operator bucket, adding newly justified equality edges to `adj`.
def xan_s_cc_round_bucket(tids, terms, adj, changed):
    if ((tids is None) or (tail(tids) is None)):
        return cons(adj, changed)
    else:
        id1 = head(tids)
        d1 = terms.get(id1)
        pr = xan_s_cc_pair_step(id1, d1, tail(tids), terms, adj, changed)
        return xan_s_cc_round_bucket(tail(tids), terms, head(pr), tail(pr))

# Execute one congruence-closure round across all multi-term operator buckets and report whether any equality was added.
def xan_s_cc_round_buckets(buckets, terms, adj, changed):
    if (buckets is None):
        return cons(adj, changed)
    else:
        br = xan_s_cc_round_bucket(head(buckets), terms, adj, changed)
        return xan_s_cc_round_buckets(tail(buckets), terms, head(br), tail(br))

# Repeat bucketed congruence-closure rounds up to `rounds` iterations until a fixed point is reached.
def xan_s_cc_saturate_buckets(buckets, terms, adj, rounds):
    if ((buckets is None) or (rounds <= 0)):
        return adj
    else:
        r = xan_s_cc_round_buckets(buckets, terms, adj, None)
        if (tail(r) is None):
            return head(r)
        else:
            return xan_s_cc_saturate_buckets(buckets, terms, head(r), al_wrap((rounds - 1)))

# Scan disequality hypotheses for any pair proved equal in CC, emitting a 'teq-contra certificate.
def xan_s_cc_check_tne(hyps_tne, adj):
    if (hyps_tne is None):
        return None
    else:
        p = head(hyps_tne)
        pf = xan_s_cc_find_proof(adj, head(p), tail(p))
        if (not (pf is None)):
            return [sym("teq-contra"), head(p), tail(p), pf]
        else:
            return xan_s_cc_check_tne(tail(hyps_tne), adj)

# Search for a CC equality proof between one term and any later semantically disjoint term.
def xan_s_cc_check_disjoint_inner(id1, rest, terms, adj):
    if (rest is None):
        return None
    else:
        id2 = head(rest)
        if al_truthy(xan_terms_disjoint_p(id1, id2, terms)):
            pf = xan_s_cc_find_proof(adj, id1, id2)
            if (not (pf is None)):
                return [sym("ctor-disjoint"), id1, id2, pf]
            else:
                return xan_s_cc_check_disjoint_inner(id1, tail(rest), terms, adj)
        else:
            return xan_s_cc_check_disjoint_inner(id1, tail(rest), terms, adj)

# Check all pairs in a term list for disjoint-constructor/constant conflicts connected in the congruence graph.
def xan_s_cc_check_disjoint_list(tids, terms, adj):
    if ((tids is None) or (tail(tids) is None)):
        return None
    else:
        r = xan_s_cc_check_disjoint_inner(head(tids), tail(tids), terms, adj)
        if (not (r is None)):
            return r
        else:
            return xan_s_cc_check_disjoint_list(tail(tids), terms, adj)

# Scan all term pairs for a CC equality between distinct constructors/literals, emitting 'ctor-disjoint.
def xan_s_cc_check_disjoint(tids, terms, adj):
    if al_num_eq(al_len(adj), 0):
        return None
    else:
        return xan_s_cc_check_disjoint_list(map_keys(adj), terms, adj)

# Collect connected int pairs from CC to bridge into LIA
def xan_s_cc_collect_int_eqs_inner(id1, rest, terms, adj, acc):
    if (rest is None):
        return acc
    else:
        id2 = head(rest)
        if al_truthy(xan_term_is_int_p(id2, terms)):
            pf = xan_s_cc_find_proof(adj, id1, id2)
            if (not (pf is None)):
                return xan_s_cc_collect_int_eqs_inner(id1, tail(rest), terms, adj, cons([id1, id2, pf], acc))
            else:
                return xan_s_cc_collect_int_eqs_inner(id1, tail(rest), terms, adj, acc)
        else:
            return xan_s_cc_collect_int_eqs_inner(id1, tail(rest), terms, adj, acc)

# Collect integer-typed term pairs made equal by congruence closure for Nelson-Oppen propagation into the LIA solver.
def xan_s_cc_collect_int_eqs_list(tids, terms, adj, acc):
    if ((tids is None) or (tail(tids) is None)):
        return acc
    else:
        id1 = head(tids)
        if al_truthy(xan_term_is_int_p(id1, terms)):
            return xan_s_cc_collect_int_eqs_list(tail(tids), terms, adj, xan_s_cc_collect_int_eqs_inner(id1, tail(tids), terms, adj, acc))
        else:
            return xan_s_cc_collect_int_eqs_list(tail(tids), terms, adj, acc)

# Harvest all CC-proved equalities between integer-typed terms to bridge into the LIA solver.
def xan_s_cc_collect_int_eqs(tids, terms, adj, acc):
    if al_num_eq(al_len(adj), 0):
        return acc
    else:
        return xan_s_cc_collect_int_eqs_list(map_keys(adj), terms, adj, acc)

# Solver state: (vec mixes bank-n steps-rev active step-limit)
# The solver never reads bank rows back (live rows travel in `active` as (idx . lin), and the kernel rebuilds its
# own bank from the hypotheses and steps), so only bank-n, the index the next derived row takes, is tracked. Slot 0
# holds the read-only per-refutation term weight table of xan-s-make-mixes.
# Append a derived linear inequality and its kernel-checkable proof step at the next CG bank index.
def xan_s_emit_step(st, step, lin):
    mixes = al_at(st, 0)
    bn = al_at(st, 1)
    srev = al_at(st, 2)
    act = al_at(st, 3)
    lim = al_at(st, 4)
    return [mixes, al_wrap((bn + 1)), cons(step, srev), cons(cons(bn, lin), act), lim]

# Load inequalities in bank order, or return the first constant contradiction without building its suffix.
# local
def xan_s_load_hyps(hyps: list[Any], idx: int, mixes: list[int], act_rev: list[Any]):
    if (hyps is None):
        return cons(None, [mixes, idx, None, reverse(act_rev), 6000])
    else:
        h = head(hyps)
        if al_truthy(xan_lin_is_contra_p(h)):
            return cons(idx, None)
        else:
            return xan_s_load_hyps(tail(hyps), al_wrap((idx + 1)), mixes, cons(cons(idx, h), act_rev))

# Inject CC int equalities into CG bank
def xan_s_inject_cc_eqs(eqs, st):
    if (eqs is None):
        return st
    else:
        e = head(eqs)
        v1 = al_at(e, 0)
        v2 = al_at(e, 1)
        pf = al_at(e, 2)
        st1 = xan_s_emit_step(st, [sym("teq-le"), v1, v2, pf, 1], xan_lin_diff(v1, v2))
        st2 = xan_s_emit_step(st1, [sym("teq-le"), v1, v2, pf, -1], xan_lin_diff(v2, v1))
        return xan_s_inject_cc_eqs(tail(eqs), st2)

# Inject fdiv-c, fmod-c, mul-sq axioms for terms in terms table
# Find the matching constant-divisor 'fdiv-c term ID paired with an 'fmod-c remainder term.
def xan_s_find_fdiv_c_pair(tids, terms, va, d):
    if (tids is None):
        return None
    else:
        tid = head(tids)
        td = terms.get(tid)
        if (al_eq(al_at(td, 0), sym("fdiv-c")) and
            al_num_eq(al_at(td, 1), va) and
            al_num_eq(al_at(td, 2), d)):
            return tid
        else:
            return xan_s_find_fdiv_c_pair(tail(tids), terms, va, d)

# Emit kernel-checkable mul-sq, fdiv-c, and fmod-c defining inequalities for static nonlinear terms.
def xan_s_inject_static_nl(tids, all_tids, terms, st):
    if (tids is None):
        return st
    else:
        tid = head(tids)
        td = terms.get(tid)
        tag = al_at(td, 0)
        if (al_eq(tag, sym("mul")) and al_num_eq(al_at(td, 1), al_at(td, 2))):
            return xan_s_inject_static_nl(tail(tids), all_tids, terms, xan_s_emit_step(st, [sym("mul-sq"), tid], xan_lin_var_c(tid, -1)))
        elif al_eq(tag, sym("fdiv-c")):
            va = al_at(td, 1)
            d = al_at(td, 2)
            if al_num_eq(d, 0):
                return xan_s_inject_static_nl(tail(tids), all_tids, terms, st)
            else:
                l1 = (
                    xan_lin_sub(xan_lin_var_c(tid, d), xan_lin_var(va))
                    if (d > 0)
                    else xan_lin_sub(xan_lin_var(va), xan_lin_var_c(tid, d))
                )
                l2 = (
                    xan_lin_add(xan_lin_sub(xan_lin_var(va), xan_lin_var_c(tid, d)), xan_lin_const((1 - d)))
                    if (d > 0)
                    else xan_lin_add(xan_lin_sub(xan_lin_var_c(tid, d), xan_lin_var(va)), xan_lin_const((d + 1)))
                )
                st1 = xan_s_emit_step(st, [sym("fdiv-c"), tid, 1], l1)
                st2 = xan_s_emit_step(st1, [sym("fdiv-c"), tid, 2], l2)
                return xan_s_inject_static_nl(tail(tids), all_tids, terms, st2)
        elif al_eq(tag, sym("fmod-c")):
            va = al_at(td, 1)
            d = al_at(td, 2)
            qv = (None if al_num_eq(d, 0) else xan_s_find_fdiv_c_pair(all_tids, terms, va, d))
            if (qv is None):
                return xan_s_inject_static_nl(tail(tids), all_tids, terms, st)
            else:
                l1 = xan_lin_add(xan_lin_diff(tid, va), xan_lin_var_c(qv, d))
                l2 = xan_lin_sub(xan_lin_diff(va, tid), xan_lin_var_c(qv, d))
                l3 = (xan_lin_var_c(tid, -1) if (d > 0) else xan_lin_var(tid))
                l4 = (
                    xan_lin_add(xan_lin_var(tid), xan_lin_const((1 - d)))
                    if (d > 0)
                    else xan_lin_add(xan_lin_var_c(tid, -1), xan_lin_const((d + 1)))
                )
                st1 = xan_s_emit_step(st, [sym("fmod-c"), tid, qv, 1], l1)
                st2 = xan_s_emit_step(st1, [sym("fmod-c"), tid, qv, 2], l2)
                st3 = xan_s_emit_step(st2, [sym("fmod-c"), tid, qv, 3], l3)
                st4 = xan_s_emit_step(st3, [sym("fmod-c"), tid, qv, 4], l4)
                return xan_s_inject_static_nl(tail(tids), all_tids, terms, st4)
        else:
            return xan_s_inject_static_nl(tail(tids), all_tids, terms, st)

# GCD normalize active list & deduplicate/subsume identical coeff vectors (keep max c0)
# Rows below the watermark `wm` already passed this loop (gcd 1, neither contradiction nor tautology) and rows are
# immutable, so they are kept as is without recomputing the gcd; every row at or above `wm` is new since that pass.
def xan_s_gcd_norm_loop(act, mixes, bn, srev, out_act, wm: int):
    if (act is None):
        return [None, mixes, bn, srev, reverse(out_act)]
    else:
        item = head(act)
        idx = head(item)
        lin = tail(item)
        if (idx < wm):
            return xan_s_gcd_norm_loop(tail(act), mixes, bn, srev, cons(item, out_act), wm)
        elif (tail(lin) is None):
            if (head(lin) > 0):
                return [idx, mixes, bn, srev, out_act]
            else:
                return xan_s_gcd_norm_loop(tail(act), mixes, bn, srev, out_act, wm)
        else:
            g = xan_s_coeffs_gcd(tail(lin), 0)
            if (g > 1):
                nlin = cons(xan_ceil_div(head(lin), g), xan_lin_div_coeffs(tail(lin), g, None))
                if (not (tail(nlin) is None)):
                    return xan_s_gcd_norm_loop(tail(act), mixes, al_wrap((bn + 1)), cons([sym("div"), idx, g], srev), cons(cons(bn, nlin), out_act), wm)
                elif (head(nlin) > 0):
                    return [bn, mixes, al_wrap((bn + 1)), cons([sym("div"), idx, g], srev), out_act]
                else:
                    return xan_s_gcd_norm_loop(tail(act), mixes, bn, srev, out_act, wm)
            else:
                return xan_s_gcd_norm_loop(tail(act), mixes, bn, srev, cons(item, out_act), wm)

# The exact gcd of a nonempty coefficient list (as xan-lin-coeffs-gcd), stopping at the first unit coefficient or
# unit partial gcd; g is the gcd so far (0 to start).
# local
def xan_s_coeffs_gcd(cs: list[Any], g) -> Any:
    if (cs is None):
        return g
    else:
        c = tail(head(cs))
        if (al_eq(c, 1) or al_eq(c, -1)):
            return 1
        else:
            ac = ((0 - c) if (c < 0) else c)
            ng = (ac if al_num_eq(g, 0) else (g if al_num_eq(ac, 0) else xan_gcd_loop(g, ac)))
            if al_num_eq(ng, 1):
                return 1
            else:
                return xan_s_coeffs_gcd(tail(cs), ng)

# Pseudo-random direction-hash weight of a small term ID (xorshift-multiply mix).
# local
def xan_s_var_mix(v: int) -> int:
    x1 = al_wrap((al_wrap((v + 40503)) * 1024819115206086677))
    x2 = (x1 ^ (x1 >> 29))
    x3 = al_wrap((x2 * 945431628472861957))
    return (x3 ^ (x3 >> 31))

# Fill slots v..n-1 of a weight table with xan-s-var-mix.
# local
# !unique: tb: !i64-vec, -> !i64-vec
def xan_s_fill_mixes(tb: list[int], v: int, n: int) -> list[int]:
    if (v >= n):
        return tb
    else:
        return xan_s_fill_mixes(map_put(tb, v, xan_s_var_mix(v)), al_wrap((v + 1)), n)

# Per-refutation table of the direction-hash weight of every term ID below n (at least one slot). It rides in solver
# state slot 0, and its length also bounds the term IDs counted in a vector by xan-s-count-signs-fused.
# local
def xan_s_make_mixes(n: int) -> list[int]:
    m = (n if (n > 0) else 1)
    return xan_s_fill_mixes(([0] * m), 0, m)

# Linear direction hash sum(c_i * mix(v_i)) of a coefficient vector in wrapping fixnum arithmetic (mix read from the
# table for IDs it covers), so the opposite vector hashes to the exact negation. Returns nil unless every term ID and
# coefficient is an exact integer strictly inside (-2^40, 2^40) (other vectors take the structural path).
# local
def xan_s_cs_hash(cs: list[Any], mixes: list[int], h: int) -> Any:
    if (cs is None):
        return h
    else:
        p = head(cs)
        v = head(p)
        c = tail(p)
        if (numberp(v) and
            numberp(c) and
            (v > -1099511627776) and
            (v < 1099511627776) and
            (c > -1099511627776) and
            (c < 1099511627776)):
            return xan_s_cs_hash(tail(cs), mixes, al_wrap((h + al_wrap((c * (al_at(mixes, v) if ((v >= 0) and (v < al_len(mixes))) else xan_s_var_mix(v)))))))
        else:
            return None

# True when two small-valued coefficient vectors are identical term by term (exact `equal` on hashed vectors).
# local
def xan_s_cs_eq_p(a: list[Any], b: list[Any]) -> bool:
    if (a is None):
        return al_bool((b is None))
    elif (b is None):
        return None
    else:
        pa = head(a)
        pb = head(b)
        if (al_num_eq(head(pa), head(pb)) and al_num_eq(tail(pa), tail(pb))):
            return xan_s_cs_eq_p(tail(a), tail(b))
        else:
            return None

# True when small-valued vector b is exactly the negation of a (same term IDs, opposite coefficients).
# local
def xan_s_cs_neg_p(a: list[Any], b: list[Any]) -> bool:
    if (a is None):
        return al_bool((b is None))
    elif (b is None):
        return None
    else:
        pa = head(a)
        pb = head(b)
        if (al_num_eq(head(pa), head(pb)) and al_num_eq(al_wrap((tail(pa) + tail(pb))), 0)):
            return xan_s_cs_neg_p(tail(a), tail(b))
        else:
            return None

# Table slot where probing for a vector with direction hash h starts: a final xorshift-multiply avalanche (the linear
# hash keeps the low-bit patterns of its coefficients) masked to the table size.
# local
def xan_s_slot(h: int, mask: int) -> int:
    x = al_wrap(((h ^ (h >> 31)) * 945431628472861957))
    return ((x ^ (x >> 29)) & mask)

# Smallest power of two m >= 2n (from the given start): an open-addressing table that is at most half full.
# local
def xan_s_table_size(n: int, m: int) -> int:
    if (m >= al_wrap((2 * n))):
        return m
    else:
        return xan_s_table_size(n, al_wrap((m * 2)))

# One open-addressing pass of the direction dedup. Small vectors live in `tbl` (2^k slots, linear probing), each slot
# holding 1 + the position in `rows` of the current best row of one exact coefficient vector (0 = empty slot); any
# other vector keeps its exact structural key in `slow`. A vector and its negation always take the same path. Modes:
# 0 starts row p, 1 probes from slot s for the opposite vector, 2 probes from slot s for the same vector (s2 is where
# the same-vector probe starts). `key-order` collects the slot (or structural key) of every distinct vector, newest
# first.
# local
# !unique: tbl: !i64-vec
def xan_s_dedup_tbl_loop(act: list[Any], mixes: list[int], p: int, tbl: list[int], rows: list[Any], mask: int, slow: XanAnyumap, key_order: list[Any], mode: int, s: int, s2: int) -> Any:
    if (act is None):
        return cons(None, xan_s_dedup_collect(key_order, tbl, rows, slow, None))
    elif al_num_eq(mode, 0):
        item = head(act)
        lin = tail(item)
        cs = tail(lin)
        hh = xan_s_cs_hash(cs, mixes, 0)
        if (hh is None):
            opp = slow.get(xan_lin_neg_coeffs(cs, None))
            if ((not (opp is None)) and ((head(lin) + head(tail(opp))) > 0)):
                return cons(cons(item, opp), None)
            else:
                prev = slow.get(cs)
                if (prev is None):
                    return xan_s_dedup_tbl_loop(tail(act), mixes, al_wrap((p + 1)), tbl, rows, mask, map_put(slow, cs, item), cons(cs, key_order), 0, 0, 0)
                elif (head(lin) > head(tail(prev))):
                    return xan_s_dedup_tbl_loop(tail(act), mixes, al_wrap((p + 1)), tbl, rows, mask, map_put(slow, cs, item), key_order, 0, 0, 0)
                else:
                    return xan_s_dedup_tbl_loop(tail(act), mixes, al_wrap((p + 1)), tbl, rows, mask, slow, key_order, 0, 0, 0)
        else:
            return xan_s_dedup_tbl_loop(act, mixes, p, tbl, rows, mask, slow, key_order, 1, xan_s_slot(al_wrap((0 - hh)), mask), xan_s_slot(hh, mask))
    elif al_num_eq(mode, 1):
        v = al_at(tbl, s)
        if al_num_eq(v, 0):
            return xan_s_dedup_tbl_loop(act, mixes, p, tbl, rows, mask, slow, key_order, 2, s2, s2)
        else:
            r = al_at(rows, al_wrap((v - 1)))
            item = head(act)
            if (not al_truthy(xan_s_cs_neg_p(tail(tail(r)), tail(tail(item))))):
                return xan_s_dedup_tbl_loop(act, mixes, p, tbl, rows, mask, slow, key_order, 1, (al_wrap((s + 1)) & mask), s2)
            elif ((head(tail(item)) + head(tail(r))) > 0):
                return cons(cons(item, r), None)
            else:
                return xan_s_dedup_tbl_loop(act, mixes, p, tbl, rows, mask, slow, key_order, 2, s2, s2)
    else:
        v = al_at(tbl, s)
        if al_num_eq(v, 0):
            return xan_s_dedup_tbl_loop(tail(act), mixes, al_wrap((p + 1)), map_put(tbl, s, al_wrap((p + 1))), rows, mask, slow, cons(s, key_order), 0, 0, 0)
        else:
            r = al_at(rows, al_wrap((v - 1)))
            item = head(act)
            if (not al_truthy(xan_s_cs_eq_p(tail(tail(r)), tail(tail(item))))):
                return xan_s_dedup_tbl_loop(act, mixes, p, tbl, rows, mask, slow, key_order, 2, (al_wrap((s + 1)) & mask), s2)
            elif (head(tail(item)) > head(tail(r))):
                return xan_s_dedup_tbl_loop(tail(act), mixes, al_wrap((p + 1)), map_put(tbl, s, al_wrap((p + 1))), rows, mask, slow, key_order, 0, 0, 0)
            else:
                return xan_s_dedup_tbl_loop(tail(act), mixes, al_wrap((p + 1)), tbl, rows, mask, slow, key_order, 0, 0, 0)

# Materialize the deduplicated active inequality list (final best row per vector) in first-occurrence order.
# local
# !unique: tbl: !i64-vec
def xan_s_dedup_collect(keys: list[Any], tbl: list[int], rows: list[Any], slow: XanAnyumap, acc: list[Any]) -> list[Any]:
    if (keys is None):
        return acc
    else:
        k = head(keys)
        row = (al_at(rows, al_wrap((al_at(tbl, k) - 1))) if numberp(k) else slow.get(k))
        return xan_s_dedup_collect(tail(keys), tbl, rows, slow, cons(row, acc))

# Deduplicate active inequalities sharing the same coefficient vector, keeping only the tightest constant term (the
# first row on ties) at the vector's first position. Returns (cons nil rows), or (cons (cons row opp) nil) for the
# first row whose opposite vector's current best makes the constant sum positive.
def xan_s_dedup_active(act: list[Any], mixes: list[int]) -> Any:
    n = xan_proper_list_len(act)
    if al_num_eq(n, 0):
        return cons(None, None)
    else:
        m = xan_s_table_size(n, 8)
        return xan_s_dedup_tbl_loop(act, mixes, 0, ([0] * m), vec(*act), al_wrap((m - 1)), {}, None, 0, 0, 0)

# Returns (cons contra-idx-or-nil updated-st); rows of st with bank index below wm are already normalized.
def xan_s_norm_and_dedup(st, wm: int):
    nr = xan_s_gcd_norm_loop(al_at(st, 3), al_at(st, 0), al_at(st, 1), al_at(st, 2), None, wm)
    if (not (al_at(nr, 0) is None)):
        return cons(al_at(nr, 0), [al_at(nr, 1), al_at(nr, 2), al_at(nr, 3), None, al_at(st, 4)])
    else:
        dr = xan_s_dedup_active(al_at(nr, 4), al_at(st, 0))
        if (not (head(dr) is None)):
            pair = head(dr)
            it1 = head(pair)
            it2 = tail(pair)
            bn = al_at(nr, 2)
            step = [sym("comb"), [cons(head(it1), 1), cons(head(it2), 1)]]
            return cons(bn, [al_at(nr, 1), al_wrap((bn + 1)), cons(step, al_at(nr, 3)), None, al_at(st, 4)])
        else:
            return cons(None, [al_at(nr, 1), al_at(nr, 2), al_at(nr, 3), tail(dr), al_at(st, 4)])

# Collect tightest unit single-var bounds from active:
# lo-map: v -> (cons k idx) meaning -v + k <= 0 (v >= k)
# hi-map: v -> (cons k idx) meaning  v + k <= 0 (v <= -k)
def xan_s_collect_bounds(act: list[Any], lom: XanIntanyumap, him: XanIntanyumap):
    if (act is None):
        return cons(lom, him)
    else:
        item = head(act)
        idx = head(item)
        lin = tail(item)
        cs = tail(lin)
        if (pairp(cs) and (tail(cs) is None)):
            v = head(head(cs))
            s = tail(head(cs))
            k = head(lin)
            if al_num_eq(s, -1):
                old = lom.get(v)
                if ((old is None) or (k > head(old))):
                    return xan_s_collect_bounds(tail(act), map_put(lom, v, cons(k, idx)), him)
                else:
                    return xan_s_collect_bounds(tail(act), lom, him)
            elif al_num_eq(s, 1):
                old = him.get(v)
                if ((old is None) or (k > head(old))):
                    return xan_s_collect_bounds(tail(act), lom, map_put(him, v, cons(k, idx)))
                else:
                    return xan_s_collect_bounds(tail(act), lom, him)
            else:
                return xan_s_collect_bounds(tail(act), lom, him)
        else:
            return xan_s_collect_bounds(tail(act), lom, him)

# Emit McCormick + mul-const + fdiv-var steps using discovered bounds
# Emit one McCormick bilinear envelope inequality for a 'mul term from a pair of unit bounds on its factors.
def xan_s_emit_one_mccormick(mv, va, vb, b1, s1, b2, s2, st, done):
    if ((b1 is None) or (b2 is None)):
        return cons(st, done)
    else:
        i1 = tail(b1)
        k1 = head(b1)
        i2 = tail(b2)
        k2 = head(b2)
        dk = ("mc:" + str(mv) + ":" + str(i1) + ":" + str(i2))
        if (dk in done):
            return cons(st, done)
        else:
            l0 = xan_lin_const((0 - (k1 * k2)))
            l1 = xan_lin_add(l0, xan_lin_var_c(mv, (0 - (s1 * s2))))
            l2 = xan_lin_add(l1, xan_lin_var_c(va, (0 - (s1 * k2))))
            l3 = xan_lin_add(l2, xan_lin_var_c(vb, (0 - (s2 * k1))))
            st1 = xan_s_emit_step(st, [sym("mccormick"), mv, i1, i2], l3)
            return cons(st1, map_put(done, dk, True))

# Locate the paired 'fmod remainder and 'mul quotient*divisor terms for a variable-divisor 'fdiv term.
def xan_s_find_fmod_and_mul(tids, terms, va, vd, qv):
    return xan_s_find_fmod_and_mul_loop(tids, terms, va, vd, qv, None, None)

# Scan term descriptors to match 'fmod(a, d) and 'mul(q, d) for a variable floor-division term.
def xan_s_find_fmod_and_mul_loop(tids, terms, va, vd, qv, rv, pv):
    if (tids is None):
        return cons(rv, pv)
    else:
        tid = head(tids)
        td = terms.get(tid)
        tag = al_at(td, 0)
        nrv = (
            tid
            if ((rv is None) and
                al_eq(tag, sym("fmod")) and
                al_num_eq(al_at(td, 1), va) and
                al_num_eq(al_at(td, 2), vd))
            else rv
        )
        npv = (
            tid
            if ((pv is None) and
                al_eq(tag, sym("mul")) and
                al_num_eq(al_at(td, 1), qv) and
                al_num_eq(al_at(td, 2), vd))
            else pv
        )
        return xan_s_find_fmod_and_mul_loop(tail(tids), terms, va, vd, qv, nrv, npv)

# Emit mul-const, McCormick bilinear envelopes, and variable-divisor fdiv-var axioms using discovered unit bounds.
def xan_s_enrich_nl(tids, all_tids, terms, lom, him, st, done):
    if (tids is None):
        return cons(st, done)
    else:
        tid = head(tids)
        td = terms.get(tid)
        tag = al_at(td, 0)
        if al_eq(tag, sym("mul")):
            va = al_at(td, 1)
            vb = al_at(td, 2)
            loa = lom.get(va)
            hia = him.get(va)
            lob = lom.get(vb)
            hib = him.get(vb)
            r0 = (
                (
                    lambda c:
                        (
                            lambda eq_lin:
                                (
                                    lambda s1:
                                        (
                                            lambda s2:
                                                cons(s2, map_put(done, ("mc0:" + str(tid)), True))
                                        )(xan_s_emit_step(s1, [sym("mul-const"), tid, 0, tail(hia), tail(loa), -1], xan_lin_neg(eq_lin)))
                                )(xan_s_emit_step(st, [sym("mul-const"), tid, 0, tail(hia), tail(loa), 1], eq_lin))
                        )(xan_lin_sub(xan_lin_var(tid), xan_lin_var_c(vb, c)))
                )(head(loa))
                if ((not (loa is None)) and
                    (not (hia is None)) and
                    al_num_eq((head(loa) + head(hia)), 0) and
                    (not (("mc0:" + str(tid)) in done)))
                else cons(st, done)
            )
            r1 = (
                (
                    lambda c:
                        (
                            lambda eq_lin:
                                (
                                    lambda s1:
                                        (
                                            lambda s2:
                                                cons(s2, map_put(tail(r0), ("mc1:" + str(tid)), True))
                                        )(xan_s_emit_step(s1, [sym("mul-const"), tid, 1, tail(hib), tail(lob), -1], xan_lin_neg(eq_lin)))
                                )(xan_s_emit_step(head(r0), [sym("mul-const"), tid, 1, tail(hib), tail(lob), 1], eq_lin))
                        )(xan_lin_sub(xan_lin_var(tid), xan_lin_var_c(va, c)))
                )(head(lob))
                if ((not (lob is None)) and
                    (not (hib is None)) and
                    al_num_eq((head(lob) + head(hib)), 0) and
                    (not (("mc1:" + str(tid)) in tail(r0))))
                else r0
            )
            r2 = xan_s_emit_one_mccormick(tid, va, vb, loa, -1, lob, -1, head(r1), tail(r1))
            r3 = xan_s_emit_one_mccormick(tid, va, vb, hia, 1, hib, 1, head(r2), tail(r2))
            r4 = xan_s_emit_one_mccormick(tid, va, vb, loa, -1, hib, 1, head(r3), tail(r3))
            r5 = xan_s_emit_one_mccormick(tid, va, vb, hia, 1, lob, -1, head(r4), tail(r4))
            return xan_s_enrich_nl(tail(tids), all_tids, terms, lom, him, head(r5), tail(r5))
        elif al_eq(tag, sym("fdiv")):
            va = al_at(td, 1)
            vd = al_at(td, 2)
            lod = lom.get(vd)
            hid = him.get(vd)
            is_pos = (al_bool((not (lod is None))) and al_bool((head(lod) >= 1)))
            is_neg = (al_bool((not (hid is None))) and al_bool((head(hid) >= 1)))
            dk = ("fdv:" + str(tid))
            if ((al_truthy(is_pos) or al_truthy(is_neg)) and (not (dk in done))):
                rp = xan_s_find_fmod_and_mul(all_tids, terms, va, vd, tid)
                rv = head(rp)
                pv = tail(rp)
                if ((rv is None) or (pv is None)):
                    return xan_s_enrich_nl(tail(tids), all_tids, terms, lom, him, st, done)
                else:
                    isign = (tail(lod) if al_truthy(is_pos) else tail(hid))
                    l1 = xan_lin_sub(xan_lin_add(xan_lin_var(pv), xan_lin_var(rv)), xan_lin_var(va))
                    l2 = xan_lin_sub(xan_lin_var(va), xan_lin_add(xan_lin_var(pv), xan_lin_var(rv)))
                    l3 = (xan_lin_var_c(rv, -1) if al_truthy(is_pos) else xan_lin_var(rv))
                    l4 = (xan_lin_lt(rv, vd) if al_truthy(is_pos) else xan_lin_lt(vd, rv))
                    s1 = xan_s_emit_step(st, [sym("fdiv-var"), tid, rv, pv, isign, 1], l1)
                    s2 = xan_s_emit_step(s1, [sym("fdiv-var"), tid, rv, pv, isign, 2], l2)
                    s3 = xan_s_emit_step(s2, [sym("fdiv-var"), tid, rv, pv, isign, 3], l3)
                    s4 = xan_s_emit_step(s3, [sym("fdiv-var"), tid, rv, pv, isign, 4], l4)
                    return xan_s_enrich_nl(tail(tids), all_tids, terms, lom, him, s4, map_put(done, dk, True))
            else:
                return xan_s_enrich_nl(tail(tids), all_tids, terms, lom, him, st, done)
        else:
            return xan_s_enrich_nl(tail(tids), all_tids, terms, lom, him, st, done)

# One open-addressing pass of the equality-pair search, keyed exactly like `xan-s-dedup-tbl-loop` (same modes): a row
# whose opposite vector is stored with the negated constant pairs with it (and is not stored); any other row is stored
# under its vector, replacing an earlier row with the same vector.
# local
# !unique: tbl: !i64-vec
def xan_s_eq_tbl_loop(act: list[Any], mixes: list[int], p: int, tbl: list[int], rows: list[Any], mask: int, slow: XanAnyumap, eqs: list[Any], mode: int, s: int, s2: int) -> list[Any]:
    if (act is None):
        return eqs
    elif al_num_eq(mode, 0):
        it = head(act)
        lin = tail(it)
        cs = tail(lin)
        hh = xan_s_cs_hash(cs, mixes, 0)
        if (hh is None):
            hit = slow.get(xan_lin_neg_coeffs(cs, None))
            if ((not (hit is None)) and al_num_eq((head(lin) + head(tail(hit))), 0)):
                return xan_s_eq_tbl_loop(tail(act), mixes, al_wrap((p + 1)), tbl, rows, mask, slow, cons(cons(it, hit), eqs), 0, 0, 0)
            else:
                return xan_s_eq_tbl_loop(tail(act), mixes, al_wrap((p + 1)), tbl, rows, mask, map_put(slow, cs, it), eqs, 0, 0, 0)
        else:
            return xan_s_eq_tbl_loop(act, mixes, p, tbl, rows, mask, slow, eqs, 1, xan_s_slot(al_wrap((0 - hh)), mask), xan_s_slot(hh, mask))
    elif al_num_eq(mode, 1):
        v = al_at(tbl, s)
        if al_num_eq(v, 0):
            return xan_s_eq_tbl_loop(act, mixes, p, tbl, rows, mask, slow, eqs, 2, s2, s2)
        else:
            r = al_at(rows, al_wrap((v - 1)))
            it = head(act)
            if (not al_truthy(xan_s_cs_neg_p(tail(tail(r)), tail(tail(it))))):
                return xan_s_eq_tbl_loop(act, mixes, p, tbl, rows, mask, slow, eqs, 1, (al_wrap((s + 1)) & mask), s2)
            elif al_num_eq((head(tail(it)) + head(tail(r))), 0):
                return xan_s_eq_tbl_loop(tail(act), mixes, al_wrap((p + 1)), tbl, rows, mask, slow, cons(cons(it, r), eqs), 0, 0, 0)
            else:
                return xan_s_eq_tbl_loop(act, mixes, p, tbl, rows, mask, slow, eqs, 2, s2, s2)
    else:
        v = al_at(tbl, s)
        if (al_num_eq(v, 0) or
            al_truthy(xan_s_cs_eq_p(tail(tail(al_at(rows, al_wrap((v - 1))))), tail(tail(head(act)))))):
            return xan_s_eq_tbl_loop(tail(act), mixes, al_wrap((p + 1)), map_put(tbl, s, al_wrap((p + 1))), rows, mask, slow, eqs, 0, 0, 0)
        else:
            return xan_s_eq_tbl_loop(act, mixes, p, tbl, rows, mask, slow, eqs, 2, (al_wrap((s + 1)) & mask), s2)

# Match normalized inequalities by coefficient direction. Dedup leaves at most one row per direction,
# so the constant need not be part of the key, but must be compared exactly before returning a pair.
# local
def xan_s_find_eq_pairs(act: list[Any], mixes: list[int]) -> list[Any]:
    n = xan_proper_list_len(act)
    if al_num_eq(n, 0):
        return None
    else:
        m = xan_s_table_size(n, 8)
        return xan_s_eq_tbl_loop(act, mixes, 0, ([0] * m), vec(*act), al_wrap((m - 1)), {}, None, 0, 0, 0)

# Iteratively extract acyclic lin-def and mul-def polynomial definitions for the polynomial contradiction shortcut.
def xan_s_build_poly_defs(eq_pairs, mul_tids, terms, pmap, dsteps_rev, rounds):
    if (rounds <= 0):
        return cons(pmap, reverse(dsteps_rev))
    else:
        r1 = xan_s_poly_def_pass_eqs(eq_pairs, pmap, dsteps_rev, None)
        r2 = xan_s_poly_def_pass_muls(mul_tids, terms, al_at(r1, 0), al_at(r1, 1), al_at(r1, 2))
        if (al_at(r2, 2) is None):
            return cons(al_at(r2, 0), reverse(al_at(r2, 1)))
        else:
            return xan_s_build_poly_defs(eq_pairs, mul_tids, terms, al_at(r2, 0), al_at(r2, 1), al_wrap((rounds - 1)))

# Choose an undefined variable with coefficient +1 or -1 in a linear equality to turn into a lin-def.
def xan_s_find_undef_unit_var(cs, pmap):
    return xan_s_find_undef_unit_loop(cs, pmap, None)

# Pick the largest-ID undefined unit-coefficient variable in a linear equality.
def xan_s_find_undef_unit_loop(cs, pmap, best):
    if (cs is None):
        return best
    else:
        p = head(cs)
        v = head(p)
        c = tail(p)
        if ((al_num_eq(c, 1) or al_num_eq(c, -1)) and (not (v in pmap))):
            if ((best is None) or (v > head(best))):
                return xan_s_find_undef_unit_loop(tail(cs), pmap, p)
            else:
                return xan_s_find_undef_unit_loop(tail(cs), pmap, best)
        else:
            return xan_s_find_undef_unit_loop(tail(cs), pmap, best)

# Run one pass recording 'lin-def polynomial definitions from discovered linear equalities.
def xan_s_poly_def_pass_eqs(eqs, pmap, dsteps_rev, changed):
    if (eqs is None):
        return [pmap, dsteps_rev, changed]
    else:
        ep = head(eqs)
        it1 = head(ep)
        it2 = tail(ep)
        l1 = tail(it1)
        uv = xan_s_find_undef_unit_var(tail(l1), pmap)
        if (uv is None):
            return xan_s_poly_def_pass_eqs(tail(eqs), pmap, dsteps_rev, changed)
        else:
            v = head(uv)
            c = tail(uv)
            pos_it = (it1 if al_num_eq(c, 1) else it2)
            neg_it = (it2 if al_num_eq(c, 1) else it1)
            pl = tail(pos_it)
            pv = xan_k_poly_of_lin_rhs(v, head(pl), tail(pl), pmap)
            return xan_s_poly_def_pass_eqs(tail(eqs), map_put(pmap, v, pv), cons([sym("lin-def"), v, head(pos_it), head(neg_it)], dsteps_rev), True)

# Run one pass recording 'mul-def polynomial definitions for 'mul terms.
def xan_s_poly_def_pass_muls(tids, terms, pmap, dsteps_rev, changed):
    if (tids is None):
        return [pmap, dsteps_rev, changed]
    else:
        v = head(tids)
        td = terms.get(v)
        if (al_eq(al_at(td, 0), sym("mul")) and (not (v in pmap))):
            va = al_at(td, 1)
            vb = al_at(td, 2)
            pa = al_map_get_or(pmap, va, xan_poly_var(va))
            pb = al_map_get_or(pmap, vb, xan_poly_var(vb))
            pv = xan_poly_mul(pa, pb)
            return xan_s_poly_def_pass_muls(tail(tids), terms, map_put(pmap, v, pv), cons([sym("mul-def"), v], dsteps_rev), True)
        else:
            return xan_s_poly_def_pass_muls(tail(tids), terms, pmap, dsteps_rev, changed)

# Attempt to refute the active set by finding a strict inequality v1 < v2 whose polynomial normal forms are equal.
def xan_s_try_poly_contra(act, all_tids, terms, st):
    eqs = xan_s_find_eq_pairs(act, al_at(st, 0))
    pr = xan_s_build_poly_defs(eqs, all_tids, terms, {}, None, 12)
    pmap = head(pr)
    dsteps = tail(pr)
    return xan_s_scan_poly_strict(act, pmap, dsteps, st)

# Scan active strict difference inequalities (v1 - v2 + k <= 0, k > 0) for matching polynomials and emit 'poly-eq.
def xan_s_scan_poly_strict(act, pmap, dsteps, st):
    if (act is None):
        return None
    else:
        it = head(act)
        idx = head(it)
        lin = tail(it)
        cs = tail(lin)
        if ((head(lin) > 0) and pairp(cs) and pairp(tail(cs)) and (tail(tail(cs)) is None)):
            p1 = head(cs)
            p2 = head(tail(cs))
            v1 = head(p1)
            c1 = tail(p1)
            v2 = head(p2)
            c2 = tail(p2)
            if (al_num_eq((c1 + c2), 0) and (al_num_eq(c1, 1) or al_num_eq(c1, -1))):
                pv1 = al_map_get_or(pmap, v1, xan_poly_var(v1))
                pv2 = al_map_get_or(pmap, v2, xan_poly_var(v2))
                if al_equal(pv1, pv2):
                    side = (-1 if al_num_eq(c1, 1) else 1)
                    peq_lin = (xan_lin_diff(v2, v1) if al_num_eq(c1, 1) else xan_lin_diff(v1, v2))
                    st1 = xan_s_emit_step(st, [sym("poly-eq"), v1, v2, dsteps, side], peq_lin)
                    peq_idx = al_wrap((al_at(st1, 1) - 1))
                    c_lin = xan_lin_add(lin, peq_lin)
                    st2 = xan_s_emit_step(st1, [sym("comb"), [cons(idx, 1), cons(peq_idx, 1)]], c_lin)
                    c_idx = al_wrap((al_at(st2, 1) - 1))
                    return [sym("cg"), reverse(al_at(st2, 2)), c_idx]
                else:
                    return xan_s_scan_poly_strict(tail(act), pmap, dsteps, st)
            else:
                return xan_s_scan_poly_strict(tail(act), pmap, dsteps, st)
        else:
            return xan_s_scan_poly_strict(tail(act), pmap, dsteps, st)

# Collect variables used as operands OR results of mul/fdiv/fmod so unit-eq elim preserves NL structure
def xan_s_collect_nl_vars(tids, terms, m):
    if (tids is None):
        return m
    else:
        tid = head(tids)
        td = terms.get(tid)
        tag = al_at(td, 0)
        if (al_eq(tag, sym("mul")) or al_eq(tag, sym("fdiv")) or al_eq(tag, sym("fmod"))):
            return xan_s_collect_nl_vars(tail(tids), terms, map_put(map_put(map_put(m, tid, True), al_at(td, 1), True), al_at(td, 2), True))
        else:
            return xan_s_collect_nl_vars(tail(tids), terms, m)

# Unit-coefficient equality substitution pass (prefers largest non-NL unit var)
def xan_s_find_unit_eq(eqs, nl_vars):
    if (eqs is None):
        return None
    else:
        ep = head(eqs)
        it1 = head(ep)
        it2 = tail(ep)
        l1 = tail(it1)
        uv = xan_s_pick_unit_var(tail(l1), nl_vars, None)
        if (not (uv is None)):
            return [head(uv), tail(uv), it1, it2]
        else:
            return xan_s_find_unit_eq(tail(eqs), nl_vars)

# Select the largest-ID non-NL variable with coefficient +/-1 for Gaussian unit-equality elimination.
def xan_s_pick_unit_var(cs, nl_vars, best):
    if (cs is None):
        return best
    else:
        p = head(cs)
        if ((al_num_eq(tail(p), 1) or al_num_eq(tail(p), -1)) and (not (head(p) in nl_vars))):
            if ((best is None) or (head(p) > head(best))):
                return xan_s_pick_unit_var(tail(cs), nl_vars, p)
            else:
                return xan_s_pick_unit_var(tail(cs), nl_vars, best)
        else:
            return xan_s_pick_unit_var(tail(cs), nl_vars, best)

# Substitute a unit equality across all other active inequalities using certified positive-weight 'comb steps.
def xan_s_subst_var_loop(act, v, pos_idx, pos_lin, neg_idx, neg_lin, mixes, bn, srev, out_act):
    if (act is None):
        return [None, mixes, bn, srev, reverse(out_act)]
    else:
        it = head(act)
        idx = head(it)
        lin = tail(it)
        if (al_num_eq(idx, pos_idx) or al_num_eq(idx, neg_idx)):
            return xan_s_subst_var_loop(tail(act), v, pos_idx, pos_lin, neg_idx, neg_lin, mixes, bn, srev, out_act)
        else:
            c = xan_lin_coeff(tail(lin), v)
            if al_num_eq(c, 0):
                return xan_s_subst_var_loop(tail(act), v, pos_idx, pos_lin, neg_idx, neg_lin, mixes, bn, srev, cons(it, out_act))
            else:
                use_idx = (neg_idx if (c > 0) else pos_idx)
                use_lin = (neg_lin if (c > 0) else pos_lin)
                w = xan_abs(c)
                nlin = xan_s_lin_comb2(lin, 1, use_lin, w)
                step = [sym("comb"), [cons(idx, 1), cons(use_idx, w)]]
                if al_truthy(xan_lin_is_contra_p(nlin)):
                    return [bn, mixes, al_wrap((bn + 1)), cons(step, srev), out_act]
                elif al_truthy(xan_lin_is_taut_p(nlin)):
                    return xan_s_subst_var_loop(tail(act), v, pos_idx, pos_lin, neg_idx, neg_lin, mixes, bn, srev, out_act)
                else:
                    return xan_s_subst_var_loop(tail(act), v, pos_idx, pos_lin, neg_idx, neg_lin, mixes, al_wrap((bn + 1)), cons(step, srev), cons(cons(bn, nlin), out_act))

# Returns (vec contra-idx-or-nil st eq-trace)
def xan_s_elim_unit_eqs(st, nl_vars, eq_trace, max_iters):
    if (max_iters <= 0):
        return [None, st, eq_trace]
    else:
        eqs = xan_s_find_eq_pairs(al_at(st, 3), al_at(st, 0))
        u = xan_s_find_unit_eq(eqs, nl_vars)
        if (u is None):
            return [None, st, eq_trace]
        else:
            v = al_at(u, 0)
            c = al_at(u, 1)
            it1 = al_at(u, 2)
            it2 = al_at(u, 3)
            pos_it = (it1 if al_num_eq(c, 1) else it2)
            neg_it = (it2 if al_num_eq(c, 1) else it1)
            sr = xan_s_subst_var_loop(al_at(st, 3), v, head(pos_it), tail(pos_it), head(neg_it), tail(neg_it), al_at(st, 0), al_at(st, 1), al_at(st, 2), None)
            if (not (al_at(sr, 0) is None)):
                return [al_at(sr, 0), [al_at(sr, 1), al_at(sr, 2), al_at(sr, 3), None, al_at(st, 4)], eq_trace]
            else:
                st1 = [al_at(sr, 1), al_at(sr, 2), al_at(sr, 3), al_at(sr, 4), al_at(st, 4)]
                nr = xan_s_norm_and_dedup(st1, al_at(st, 1))
                if (not (head(nr) is None)):
                    return [head(nr), tail(nr), eq_trace]
                else:
                    return xan_s_elim_unit_eqs(tail(nr), nl_vars, cons([v, [pos_it], [neg_it]], eq_trace), al_wrap((max_iters - 1)))

# Packed sign counter of one variable: positive count in bits 33 and up, negative count in bits 1..32 (both are
# below the row count) and a seen bit 0, updated for one coefficient c (a zero coefficient only marks it seen).
# local
def xan_s_bump_signs(e: int, c) -> int:
    return ((al_wrap((e + 8589934592)) if (c > 0) else (al_wrap((e + 2)) if (c < 0) else e)) | 1)

# Fourier-Motzkin variable selection (minimum fill-in |pos|*|neg|) with one packed counter per variable, in the
# !i64-vec `cnt` for term IDs below its length and in the linear !map `big` otherwise; the first sighting of a variable
# conses it onto vlist.
# !unique: cnt: !i64-vec
def xan_s_count_signs_fused(act: list[Any], cs: list[Any], cnt: list[int], big: XanIntcntumap, vlist: XanIntlist):
    if (not (cs is None)):
        p = head(cs)
        v = head(p)
        c = tail(p)
        if ((v >= 0) and (v < al_len(cnt))):
            e = al_at(cnt, v)
            return xan_s_count_signs_fused(act, tail(cs), map_put(cnt, v, xan_s_bump_signs(e, c)), big, (cons(v, vlist) if al_num_eq(e, 0) else vlist))
        else:
            e = al_map_get_or(big, v, 0)
            return xan_s_count_signs_fused(act, tail(cs), cnt, map_put(big, v, xan_s_bump_signs(e, c)), (cons(v, vlist) if al_num_eq(e, 0) else vlist))
    elif (not (act is None)):
        return xan_s_count_signs_fused(tail(act), tail(tail(head(act))), cnt, big, vlist)
    else:
        return xan_s_pick_best_var(vlist, cnt, big, None, 0)

# Select the next Fourier-Motzkin elimination variable minimizing |pos| * |neg| fill-in (first minimum in vlist).
def xan_s_pick_best_var(vlist: XanIntlist, cnt: list[int], big: dict[int, int], best_v, best_score):
    if (vlist is None):
        return best_v
    else:
        v = head(vlist)
        e = (al_at(cnt, v) if ((v >= 0) and (v < al_len(cnt))) else al_map_get_or(big, v, 0))
        sc = ((e >> 33) * ((e >> 1) & 4294967295))
        if ((best_v is None) or (sc < best_score)):
            return xan_s_pick_best_var(tail(vlist), cnt, big, v, sc)
        else:
            return xan_s_pick_best_var(tail(vlist), cnt, big, best_v, best_score)

# Partition active inequalities into positive-, negative-, and zero-coefficient buckets for a chosen variable.
def xan_s_part_by_var(act, v, pos, neg, zero):
    if (act is None):
        return [reverse(pos), reverse(neg), reverse(zero)]
    else:
        it = head(act)
        c = xan_lin_coeff(tail(tail(it)), v)
        if (c > 0):
            return xan_s_part_by_var(tail(act), v, cons(it, pos), neg, zero)
        elif (c < 0):
            return xan_s_part_by_var(tail(act), v, pos, cons(it, neg), zero)
        else:
            return xan_s_part_by_var(tail(act), v, pos, neg, cons(it, zero))

# Exact product of a coefficient and a combination weight, keeping the value itself for a unit weight.
# local
def xan_s_mulw(c, w):
    if al_eq(w, 1):
        return c
    else:
        return (c * w)

# Scale the untouched tail of one side of a fused combination exactly like xan-lin-scale: a unit weight shares the
# tail, any other weight copies it with scaled coefficients, dropping zero products.
# local
def xan_s_scale_tail(cs: list[Any], w) -> list[Any]:
    if al_eq(w, 1):
        return cs
    else:
        return xan_lin_scale_coeffs(cs, w, None)

# Merge two ascending sparse coefficient lists scaled by wa and wb in one pass, cancelling zero sums; the result is
# the list xan-lin-add returns for the two scaled forms, without building either scaled list.
# local
def xan_s_merge_scaled(a: list[Any], wa, b: list[Any], wb, acc: list[Any]) -> list[Any]:
    if (a is None):
        return xan_rev_append(acc, xan_s_scale_tail(b, wb))
    elif (b is None):
        return xan_rev_append(acc, xan_s_scale_tail(a, wa))
    else:
        pa = head(a)
        pb = head(b)
        va = head(pa)
        vb = head(pb)
        if (va < vb):
            if al_eq(wa, 1):
                return xan_s_merge_scaled(tail(a), wa, b, wb, cons(pa, acc))
            else:
                x = (tail(pa) * wa)
                return xan_s_merge_scaled(tail(a), wa, b, wb, (acc if al_num_eq(x, 0) else cons(cons(va, x), acc)))
        elif (va > vb):
            if al_eq(wb, 1):
                return xan_s_merge_scaled(a, wa, tail(b), wb, cons(pb, acc))
            else:
                x = (tail(pb) * wb)
                return xan_s_merge_scaled(a, wa, tail(b), wb, (acc if al_num_eq(x, 0) else cons(cons(vb, x), acc)))
        else:
            sc = ((tail(pa) if al_eq(wa, 1) else (tail(pa) * wa)) + (tail(pb) if al_eq(wb, 1) else (tail(pb) * wb)))
            return xan_s_merge_scaled(tail(a), wa, tail(b), wb, (acc if al_num_eq(sc, 0) else cons(cons(va, sc), acc)))

# Fused exact combination l1*w1 + l2*w2 of two canonical forms (w1, w2 >= 1), equal to
# (xan-lin-add (xan-lin-scale l1 w1) (xan-lin-scale l2 w2)).
# local
def xan_s_lin_comb2(l1, w1, l2, w2):
    return cons(
        (xan_s_mulw(head(l1), w1) + xan_s_mulw(head(l2), w2)),
        xan_s_merge_scaled(tail(l1), w1, tail(l2), w2, None)
    )

# Pair every negative row with b, the negated (positive) coefficient of the eliminated variable v, once per step.
# local
def xan_s_neg_weights(negs: list[Any], v, acc: list[Any]) -> list[Any]:
    if (negs is None):
        return reverse(acc)
    else:
        return xan_s_neg_weights(tail(negs), v, cons(cons((0 - xan_lin_coeff(tail(tail(head(negs))), v)), head(negs)), acc))

# Eliminate one variable between a single positive inequality (coefficient a > 0) and all negative inequalities
# (pre-paired with their b > 0 by xan-s-neg-weights) via GCD-scaled 'comb steps.
def xan_s_fm_cross_inner(ip, lp, a, bnegs, mixes, bn, srev, out_act, lim):
    if (bnegs is None):
        return [None, mixes, bn, srev, out_act]
    elif (bn >= lim):
        return [sym("budget"), mixes, bn, srev, out_act]
    else:
        bnit = head(bnegs)
        b = head(bnit)
        nit = tail(bnit)
        in_ = head(nit)
        ln = tail(nit)
        g = xan_gcd_loop(a, b)
        wp = al_div(b, g)
        wq = al_div(a, g)
        nlin = xan_s_lin_comb2(lp, wp, ln, wq)
        step = [sym("comb"), [cons(ip, wp), cons(in_, wq)]]
        if (not (tail(nlin) is None)):
            return xan_s_fm_cross_inner(ip, lp, a, tail(bnegs), mixes, al_wrap((bn + 1)), cons(step, srev), cons(cons(bn, nlin), out_act), lim)
        elif (head(nlin) > 0):
            return [bn, mixes, al_wrap((bn + 1)), cons(step, srev), out_act]
        else:
            return xan_s_fm_cross_inner(ip, lp, a, tail(bnegs), mixes, bn, srev, out_act, lim)

# Compute all pairwise Fourier-Motzkin cross-combinations for one variable elimination step within the budget.
def xan_s_fm_cross(pos, bnegs, v, mixes, bn, srev, out_act, lim):
    if (pos is None):
        return [None, mixes, bn, srev, out_act]
    else:
        pit = head(pos)
        ip = head(pit)
        lp = tail(pit)
        a = xan_lin_coeff(tail(lp), v)
        ir = xan_s_fm_cross_inner(ip, lp, a, bnegs, mixes, bn, srev, out_act, lim)
        if (not (al_at(ir, 0) is None)):
            return ir
        else:
            return xan_s_fm_cross(tail(pos), bnegs, v, al_at(ir, 1), al_at(ir, 2), al_at(ir, 3), al_at(ir, 4), lim)

# FM loop -> (vec status contra-idx-or-nil st trace) where status in 'contra | 'sat | 'budget
def xan_s_fm_loop(st, trace):
    act = al_at(st, 3)
    if (act is None):
        return [sym("sat"), None, st, trace]
    elif (al_at(st, 1) >= al_at(st, 4)):
        return [sym("budget"), None, st, trace]
    else:
        v = xan_s_count_signs_fused(act, None, ([0] * (al_len(al_at(st, 0)))), {}, None)
        if (v is None):
            return [sym("sat"), None, st, trace]
        else:
            pv = xan_s_part_by_var(act, v, None, None, None)
            pos = al_at(pv, 0)
            neg = al_at(pv, 1)
            zero = al_at(pv, 2)
            ntrace = cons([v, pos, neg], trace)
            if ((pos is None) or (neg is None)):
                return xan_s_fm_loop([al_at(st, 0), al_at(st, 1), al_at(st, 2), zero, al_at(st, 4)], ntrace)
            elif (xan_proper_list_len(zero) > 350):
                return [sym("budget"), None, st, trace]
            else:
                cr = xan_s_fm_cross(pos, xan_s_neg_weights(neg, v, None), v, al_at(st, 0), al_at(st, 1), al_at(st, 2), zero, al_at(st, 4))
                if al_eq(al_at(cr, 0), sym("budget")):
                    return [sym("budget"), None, st, trace]
                elif (not (al_at(cr, 0) is None)):
                    return [
                        sym("contra"),
                        al_at(cr, 0),
                        [al_at(cr, 1), al_at(cr, 2), al_at(cr, 3), None, al_at(st, 4)],
                        ntrace
                    ]
                else:
                    st1 = [al_at(cr, 1), al_at(cr, 2), al_at(cr, 3), al_at(cr, 4), al_at(st, 4)]
                    nr = xan_s_norm_and_dedup(st1, al_at(st, 1))
                    if (not (head(nr) is None)):
                        return [sym("contra"), head(nr), tail(nr), ntrace]
                    else:
                        return xan_s_fm_loop(tail(nr), ntrace)

# Exact Rational Witness Back-Substitution to Detect Integer Gaps for Branch-and-Bound
# Rational: (cons num den) with den > 0
def xan_rat_le_p(r1, r2):
    return al_bool(((head(r1) * tail(r2)) <= (head(r2) * tail(r1))))

# Return the larger of two exact rational numbers (treating nil as -infinity).
def xan_rat_max(r1, r2):
    if (r1 is None):
        return r2
    elif (r2 is None):
        return r1
    elif al_truthy(xan_rat_le_p(r1, r2)):
        return r2
    else:
        return r1

# Return the smaller of two exact rational numbers (treating nil as +infinity).
def xan_rat_min(r1, r2):
    if (r1 is None):
        return r2
    elif (r2 is None):
        return r1
    elif al_truthy(xan_rat_le_p(r1, r2)):
        return r1
    else:
        return r2

# Evaluate all already-assigned variables in a linear form during exact rational back-substitution.
def xan_eval_other_vars(cs, skip_v, asgn, acc):
    if (cs is None):
        return acc
    else:
        p = head(cs)
        u = head(p)
        c = tail(p)
        if al_num_eq(u, skip_v):
            return xan_eval_other_vars(tail(cs), skip_v, asgn, acc)
        else:
            val = al_map_get_or(asgn, u, 0)
            return xan_eval_other_vars(tail(cs), skip_v, asgn, (acc + (c * val)))

# For c*v + rest <= 0 with c > 0 => v <= (-rest)/c
def xan_trace_upper(pos, v, asgn, best):
    if (pos is None):
        return best
    else:
        lin = tail(head(pos))
        c = xan_lin_coeff(tail(lin), v)
        rest = (head(lin) + xan_eval_other_vars(tail(lin), v, asgn, 0))
        cand = cons((0 - rest), c)
        return xan_trace_upper(tail(pos), v, asgn, xan_rat_min(best, cand))

# For (-b)*v + rest <= 0 with b > 0 => v >= rest/b
def xan_trace_lower(neg, v, asgn, best):
    if (neg is None):
        return best
    else:
        lin = tail(head(neg))
        b = (0 - xan_lin_coeff(tail(lin), v))
        rest = (head(lin) + xan_eval_other_vars(tail(lin), v, asgn, 0))
        cand = cons(rest, b)
        return xan_trace_lower(tail(neg), v, asgn, xan_rat_max(best, cand))

# Returns (cons 'int-sat asgn) or (cons 'gap (cons v k)) where v has fractional gap at floor(hi)=k
def xan_s_backsub_int(trace, asgn):
    if (trace is None):
        return cons(sym("int-sat"), asgn)
    else:
        fr = head(trace)
        v = al_at(fr, 0)
        lo = xan_trace_lower(al_at(fr, 2), v, asgn, None)
        hi = xan_trace_upper(al_at(fr, 1), v, asgn, None)
        if ((lo is None) and (hi is None)):
            return xan_s_backsub_int(tail(trace), map_put(asgn, v, 0))
        elif (lo is None):
            k = al_div(head(hi), tail(hi))
            return xan_s_backsub_int(tail(trace), map_put(asgn, v, k))
        elif (hi is None):
            k = xan_ceil_div(head(lo), tail(lo))
            return xan_s_backsub_int(tail(trace), map_put(asgn, v, k))
        else:
            ilo = xan_ceil_div(head(lo), tail(lo))
            ihi = al_div(head(hi), tail(hi))
            if (ilo <= ihi):
                return xan_s_backsub_int(tail(trace), map_put(asgn, v, ilo))
            else:
                return cons(sym("gap"), cons(v, ihi))

# Single-pass classification of nonlinear terms:
# (vec static-nl-tids dyn-nl-tids has-mul nl-vars)
def xan_s_classify_nl_loop(tids: XanIntlist, terms: dict[int, Any], snl: XanIntlist, dnl: XanIntlist, has_mul: bool, nlv: XanIntuset) -> list[Any]:
    if (tids is None):
        return [reverse(snl), reverse(dnl), has_mul, nlv]
    else:
        tid = head(tids)
        td = terms.get(tid)
        tag = al_at(td, 0)
        if al_eq(tag, sym("mul")):
            a = al_at(td, 1)
            b = al_at(td, 2)
            snl1 = (cons(tid, snl) if al_num_eq(a, b) else snl)
            m1: XanIntuset = map_put(nlv, tid, True)
            m2: XanIntuset = map_put(m1, a, True)
            m3: XanIntuset = map_put(m2, b, True)
            return xan_s_classify_nl_loop(tail(tids), terms, snl1, cons(tid, dnl), True, m3)
        elif al_eq(tag, sym("fdiv")):
            m1: XanIntuset = map_put(nlv, tid, True)
            m2: XanIntuset = map_put(m1, al_at(td, 1), True)
            m3: XanIntuset = map_put(m2, al_at(td, 2), True)
            return xan_s_classify_nl_loop(tail(tids), terms, snl, cons(tid, dnl), has_mul, m3)
        elif al_eq(tag, sym("fmod")):
            m1: XanIntuset = map_put(nlv, tid, True)
            m2: XanIntuset = map_put(m1, al_at(td, 1), True)
            m3: XanIntuset = map_put(m2, al_at(td, 2), True)
            return xan_s_classify_nl_loop(tail(tids), terms, snl, dnl, has_mul, m3)
        elif (al_eq(tag, sym("fdiv-c")) or al_eq(tag, sym("fmod-c"))):
            return xan_s_classify_nl_loop(tail(tids), terms, cons(tid, snl), dnl, has_mul, nlv)
        else:
            return xan_s_classify_nl_loop(tail(tids), terms, snl, dnl, has_mul, nlv)

# Scan all term IDs to classify nonlinear subterms (squares, products, divisions) for nonlinear bound-tightening lemmas.
def xan_s_classify_nl(all_tids, terms):
    return xan_s_classify_nl_loop(all_tids, terms, None, None, None, {})

# Certifying single-pass interval bound propagation for nonlinear terms:
# Given active inequalities and current single-var bounds (lom/him), derive tighter
# single-var bounds for variables (e.g. from y+z=w or q+r<=K) using exact CG comb/div steps.
# Each bound row scaled by |cu| cancels exactly the u term it is combined with, so the sum of the inequality and
# all scaled bounds is c0 + sum(|cu| * k_u) on the target term alone (pair `tp`, shared from the input row): build it
# directly, without the intermediate forms. Returns (cons weights combined-row), or nil when a bound is missing.
def xan_s_try_bound_comb(cs, target_v, lom, him, acc_w, c0, tp):
    if (cs is None):
        return cons(acc_w, cons(c0, [tp]))
    else:
        p = head(cs)
        u = head(p)
        cu = tail(p)
        if al_num_eq(u, target_v):
            return xan_s_try_bound_comb(tail(cs), target_v, lom, him, acc_w, c0, p)
        else:
            b = (lom.get(u) if (cu > 0) else him.get(u))
            if (b is None):
                return None
            else:
                w = xan_abs(cu)
                return xan_s_try_bound_comb(tail(cs), target_v, lom, him, cons(cons(tail(b), w), acc_w), (c0 + xan_s_mulw(head(b), w)), tp)

# Try tightening each variable's lower or upper bound from one linear inequality by combining it with current bounds on the other variables and emitting proof steps.
def xan_s_prop_one_ineq_vars(cs_rem, idx, lin, lom, him, st, chg):
    if ((cs_rem is None) or (al_at(st, 1) >= al_at(st, 4))):
        return [lom, him, st, chg]
    else:
        p = head(cs_rem)
        v = head(p)
        cv = tail(p)
        res = xan_s_try_bound_comb(tail(lin), v, lom, him, [cons(idx, 1)], head(lin), None)
        if (res is None):
            return xan_s_prop_one_ineq_vars(tail(cs_rem), idx, lin, lom, him, st, chg)
        else:
            wlist = head(res)
            raw_lin = tail(res)
            abs_cv = xan_abs(cv)
            k_final = (xan_ceil_div(head(raw_lin), abs_cv) if (abs_cv > 1) else head(raw_lin))
            is_lo = al_bool((cv < 0))
            old_b = (lom.get(v) if al_truthy(is_lo) else him.get(v))
            if ((not (old_b is None)) and (k_final <= head(old_b))):
                return xan_s_prop_one_ineq_vars(tail(cs_rem), idx, lin, lom, him, st, chg)
            else:
                st1 = xan_s_emit_step(st, [sym("comb"), wlist], raw_lin)
                idx1 = al_wrap((al_at(st1, 1) - 1))
                st2 = (
                    xan_s_emit_step(st1, [sym("div"), idx1, abs_cv], cons(k_final, [cons(v, (-1 if al_truthy(is_lo) else 1))]))
                    if (abs_cv > 1)
                    else st1
                )
                b_idx = al_wrap((al_at(st2, 1) - 1))
                lom1 = (map_put(lom, v, cons(k_final, b_idx)) if al_truthy(is_lo) else lom)
                him1 = (him if al_truthy(is_lo) else map_put(him, v, cons(k_final, b_idx)))
                return xan_s_prop_one_ineq_vars(tail(cs_rem), idx, lin, lom1, him1, st2, True)

# Sweep one bound-propagation pass over active multi-variable inequalities (skipping unit and >32-variable rows) within the step budget.
def xan_s_prop_bounds_pass(act, lom, him, st, chg):
    if ((act is None) or (al_at(st, 1) >= al_at(st, 4))):
        return [lom, him, st, chg]
    else:
        it = head(act)
        idx = head(it)
        lin = tail(it)
        cs = tail(lin)
        if ((cs is None) or (tail(cs) is None) or (xan_proper_list_len(cs) > 32)):
            return xan_s_prop_bounds_pass(tail(act), lom, him, st, chg)
        else:
            r = xan_s_prop_one_ineq_vars(cs, idx, lin, lom, him, st, chg)
            return xan_s_prop_bounds_pass(tail(act), al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))

# Iterate alternating-direction linear bound-propagation passes up to `rounds` times until no bound tightens.
def xan_s_prop_bounds_rounds(act, lom, him, st, rounds):
    if (rounds <= 0):
        return [lom, him, st]
    else:
        r = xan_s_prop_bounds_pass(act, lom, him, st, None)
        if (al_at(r, 3) is None):
            return [al_at(r, 0), al_at(r, 1), al_at(r, 2)]
        else:
            return xan_s_prop_bounds_rounds(reverse(act), al_at(r, 0), al_at(r, 1), al_at(r, 2), al_wrap((rounds - 1)))

# Top-level certifying refutation search (with B&B split depth limit & preclassified NL info)
def xan_s_refute_lia_ex(hyps_le, hyps_teq, all_tids, terms, cc_eqs, nl_info, bb_depth):
    initial = xan_s_load_hyps(hyps_le, 0, xan_s_make_mixes(xan_proper_list_len(all_tids)), None)
    c0 = head(initial)
    if (not (c0 is None)):
        return [sym("cg"), None, c0]
    else:
        st0 = tail(initial)
        static_nl = al_at(nl_info, 0)
        dyn_nl = al_at(nl_info, 1)
        has_mul = al_at(nl_info, 2)
        nl_vars = al_at(nl_info, 3)
        st1 = (st0 if (cc_eqs is None) else xan_s_inject_cc_eqs(cc_eqs, st0))
        st2 = (st1 if (static_nl is None) else xan_s_inject_static_nl(static_nl, all_tids, terms, st1))
        nr0 = xan_s_norm_and_dedup(st2, 0)
        if (not (head(nr0) is None)):
            return [sym("cg"), reverse(al_at(tail(nr0), 2)), head(nr0)]
        else:
            st3 = tail(nr0)
            er0 = (
                cons(st3, {})
                if (dyn_nl is None)
                else (
                    lambda bs0:
                        (
                            lambda pb0:
                                xan_s_enrich_nl(dyn_nl, all_tids, terms, al_at(pb0, 0), al_at(pb0, 1), al_at(pb0, 2), {})
                        )(xan_s_prop_bounds_rounds(al_at(st3, 3), head(bs0), tail(bs0), st3, 6))
                )(xan_s_collect_bounds(al_at(st3, 3), {}, {}))
            )
            nr1 = (
                cons(None, head(er0))
                if al_num_eq(al_at(head(er0), 1), al_at(st3, 1))
                else xan_s_norm_and_dedup(head(er0), al_at(st3, 1))
            )
            if (not (head(nr1) is None)):
                return [sym("cg"), reverse(al_at(tail(nr1), 2)), head(nr1)]
            else:
                poly_hit = (
                    None
                    if (has_mul is None)
                    else xan_s_try_poly_contra(al_at(tail(nr1), 3), dyn_nl, terms, tail(nr1))
                )
                if (not (poly_hit is None)):
                    return poly_hit
                else:
                    ue = xan_s_elim_unit_eqs(tail(nr1), nl_vars, None, 40)
                    if (not (al_at(ue, 0) is None)):
                        return [sym("cg"), reverse(al_at(al_at(ue, 1), 2)), al_at(ue, 0)]
                    else:
                        st4 = al_at(ue, 1)
                        eq_trace = al_at(ue, 2)
                        nr2 = (
                            cons(None, st4)
                            if (dyn_nl is None)
                            else (
                                lambda bs1:
                                    (
                                        lambda pb1:
                                            (
                                                lambda er1:
                                                    (
                                                        cons(None, head(er1))
                                                        if al_num_eq(al_at(head(er1), 1), al_at(st4, 1))
                                                        else xan_s_norm_and_dedup(head(er1), al_at(st4, 1))
                                                    )
                                            )(xan_s_enrich_nl(dyn_nl, all_tids, terms, al_at(pb1, 0), al_at(pb1, 1), al_at(pb1, 2), tail(er0)))
                                    )(xan_s_prop_bounds_rounds(al_at(st4, 3), head(bs1), tail(bs1), st4, 6))
                            )(xan_s_collect_bounds(al_at(st4, 3), {}, {}))
                        )
                        if (not (head(nr2) is None)):
                            return [sym("cg"), reverse(al_at(tail(nr2), 2)), head(nr2)]
                        else:
                            fmr = xan_s_fm_loop(tail(nr2), eq_trace)
                            if al_eq(al_at(fmr, 0), sym("contra")):
                                return [sym("cg"), reverse(al_at(al_at(fmr, 2), 2)), al_at(fmr, 1)]
                            elif (al_eq(al_at(fmr, 0), sym("sat")) and (bb_depth < 8)):
                                bsr = xan_s_backsub_int(al_at(fmr, 3), {})
                                if al_eq(head(bsr), sym("gap")):
                                    gv = head(tail(bsr))
                                    gk = tail(tail(bsr))
                                    lexpr = xan_lin_var(gv)
                                    left_le = xan_lin_add(lexpr, xan_lin_const((0 - gk)))
                                    right_le = xan_lin_add(xan_lin_neg(lexpr), xan_lin_const((gk + 1)))
                                    lcert = xan_s_refute_lia_ex(cons(left_le, hyps_le), hyps_teq, all_tids, terms, cc_eqs, nl_info, al_wrap((bb_depth + 1)))
                                    if (lcert is None):
                                        return None
                                    else:
                                        rcert = xan_s_refute_lia_ex(cons(right_le, hyps_le), hyps_teq, all_tids, terms, cc_eqs, nl_info, al_wrap((bb_depth + 1)))
                                        if (rcert is None):
                                            return None
                                        else:
                                            return [sym("split"), lexpr, gk, lcert, rcert]
                                else:
                                    return None
                            else:
                                return None

# Full VC Refuter: CC + Vector Read-Over-Write + LIA + Mandatory Kernel Gate
# Build the ordered term ID list without allocating a second copy to reverse it.
# local
def xan_s_collect_tids_loop(n: int, acc: XanIntlist) -> XanIntlist:
    if (n <= 0):
        return acc
    else:
        i = al_wrap((n - 1))
        return xan_s_collect_tids_loop(i, cons(i, acc))

# Find an exact opposing coefficient vector in a short hypothesis prefix. A miss still goes to full search.
# local
def xan_s_quick_opposite(hyps: list[Any], idx: int, cs: list[Any], threshold: Any) -> int | None:
    if ((hyps is None) or (idx > 32)):
        return None
    elif ((caar(hyps) > threshold) and al_equal(cdar(hyps), cs)):
        return idx
    else:
        return xan_s_quick_opposite(tail(hyps), al_wrap((idx + 1)), cs, threshold)

# Build a plain CG certificate for a constant contradiction or two exact opposing inequalities.
# Bank indices are in input order; the unmodified kernel replays all arithmetic and checks the conclusion.
# local
def xan_s_quick_cg(hyps: list[Any]) -> Any:
    if (hyps is None):
        return None
    else:
        h = head(hyps)
        if (tail(h) is None):
            if (head(h) > 0):
                return [sym("cg"), None, 0]
            else:
                return None
        elif (tail(hyps) is None):
            return None
        else:
            idx = xan_s_quick_opposite(tail(hyps), 1, xan_lin_neg_coeffs(tail(h), None), (0 - head(h)))
            if (idx is None):
                return None
            else:
                return [sym("cg"), [[sym("comb"), [cons(0, 1), cons(idx, 1)]]], xan_proper_list_len(hyps)]

# Attempt a pure LIA refutation using precomputed nonlinear metadata and return the certificate only if the kernel checker verifies it.
def xan_s_prove_lia_only_ex(hyps_le, hyps_teq, all_tids, terms, nl_info):
    cert = al_or(
        xan_s_quick_cg(hyps_le),
        lambda: xan_s_refute_lia_ex(hyps_le, hyps_teq, all_tids, terms, None, nl_info, 0)
    )
    if ((not (cert is None)) and
        al_truthy(xan_k_check_refutation(hyps_le, hyps_teq, None, terms, cert, 0))):
        return cert
    else:
        return None

# Locate an existing 'vlen(v) term ID in the terms table for vector read-over-write axiom instantiation.
def xan_s_find_vlen_id(tids, terms, v):
    if (tids is None):
        return None
    else:
        tid = head(tids)
        td = terms.get(tid)
        if (al_eq(al_at(td, 0), sym("app")) and
            al_eq(al_at(td, 1), sym("vlen")) and
            al_num_eq(xan_proper_list_len(al_at(td, 2)), 1) and
            al_num_eq(head(al_at(td, 2)), v)):
            return tid
        else:
            return xan_s_find_vlen_id(tail(tids), terms, v)

# Add exact integer-vector edges using the same nonlinear inventory for every bound proof in this VC.
def xan_s_cc_add_vec_axioms(tids, all_tids, hyps_le, hyps_teq, terms, nl_info, adj):
    if (tids is None):
        return adj
    else:
        tid = head(tids)
        td = terms.get(tid)
        if (al_eq(al_at(td, 0), sym("app")) and
            pairp(al_at(td, 1)) and
            al_eq(head(al_at(td, 1)), sym("vref")) and
            al_truthy(xan_exact_int_vec_kind_p(tail(al_at(td, 1)))) and
            al_num_eq(xan_proper_list_len(al_at(td, 2)), 2)):
            vt = tail(al_at(td, 1))
            vs = nth(0, al_at(td, 2))
            j = nth(1, al_at(td, 2))
            ds = terms.get(vs)
            if (al_eq(al_at(ds, 0), sym("app")) and
                pairp(al_at(ds, 1)) and
                al_eq(head(al_at(ds, 1)), sym("vset")) and
                al_eq(tail(al_at(ds, 1)), vt) and
                al_num_eq(xan_proper_list_len(al_at(ds, 2)), 3)):
                v0 = nth(0, al_at(ds, 2))
                i = nth(1, al_at(ds, 2))
                x = nth(2, al_at(ds, 2))
                vlen_id = xan_s_find_vlen_id(all_tids, terms, v0)
                eq_ij = (
                    [sym("refl"), i]
                    if al_num_eq(i, j)
                    else (
                        lambda clt, cgt:
                            ([sym("lia-eq"), clt, cgt] if ((not (clt is None)) and (not (cgt is None))) else None)
                    )(xan_s_prove_lia_only_ex(cons(xan_lin_lt(i, j), hyps_le), hyps_teq, all_tids, terms, nl_info), xan_s_prove_lia_only_ex(cons(xan_lin_lt(j, i), hyps_le), hyps_teq, all_tids, terms, nl_info))
                )
                if ((not (vlen_id is None)) and (not (eq_ij is None))):
                    c_ge0 = xan_s_prove_lia_only_ex(cons(xan_lin_add(xan_lin_var(i), xan_lin_const(1)), hyps_le), hyps_teq, all_tids, terms, nl_info)
                    c_lt = xan_s_prove_lia_only_ex(cons(xan_lin_diff(vlen_id, i), hyps_le), hyps_teq, all_tids, terms, nl_info)
                    if ((not (c_ge0 is None)) and (not (c_lt is None))):
                        return xan_s_cc_add_vec_axioms(tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, xan_s_adj_add(adj, tid, x, [sym("vec-ref-set-same"), eq_ij, vlen_id, c_ge0, c_lt]))
                    else:
                        return xan_s_cc_add_vec_axioms(tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, adj)
                else:
                    return xan_s_cc_add_vec_axioms(tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, adj)
            elif (al_eq(al_at(ds, 0), sym("app")) and
                pairp(al_at(ds, 1)) and
                al_eq(head(al_at(ds, 1)), sym("vmake")) and
                al_eq(tail(al_at(ds, 1)), vt) and
                al_num_eq(xan_proper_list_len(al_at(ds, 2)), 2)):
                n = nth(0, al_at(ds, 2))
                x = nth(1, al_at(ds, 2))
                c_ge0 = xan_s_prove_lia_only_ex(cons(xan_lin_add(xan_lin_var(j), xan_lin_const(1)), hyps_le), hyps_teq, all_tids, terms, nl_info)
                c_lt = xan_s_prove_lia_only_ex(cons(xan_lin_diff(n, j), hyps_le), hyps_teq, all_tids, terms, nl_info)
                if ((not (c_ge0 is None)) and (not (c_lt is None))):
                    return xan_s_cc_add_vec_axioms(tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, xan_s_adj_add(adj, tid, x, [sym("vec-ref-make"), c_ge0, c_lt]))
                else:
                    return xan_s_cc_add_vec_axioms(tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, adj)
            else:
                return xan_s_cc_add_vec_axioms(tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, adj)
        else:
            return xan_s_cc_add_vec_axioms(tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, adj)

# Collect CC-relevant int terms (args of repeated-op app terms, hyps-tne int endpoints, or int nodes already in adj).
# Any int term outside this set has degree 0 in adj, no tne, and no repeated-op app parent, so Nelson-Oppen LIA->CC
# propagation on it can never trigger congr, ctor-inj, ctor-disjoint, or teq-contra.
def xan_s_add_int_args(args: XanIntlist, terms: dict[int, Any], m: XanIntuset) -> XanIntuset:
    if (args is None):
        return m
    else:
        a = head(args)
        if al_truthy(xan_term_is_int_p(a, terms)):
            return xan_s_add_int_args(tail(args), terms, map_put(m, a, True))
        else:
            return xan_s_add_int_args(tail(args), terms, m)

# Record all integer-typed argument term IDs from applications in one congruence bucket for targeted Nelson-Oppen equality probing.
def xan_s_add_bucket_int_args(tids: XanIntlist, terms: dict[int, Any], m: XanIntuset) -> XanIntuset:
    if (tids is None):
        return m
    else:
        td = terms.get(head(tids))
        return xan_s_add_bucket_int_args(tail(tids), terms, xan_s_add_int_args(al_at(td, 2), terms, m))

# Aggregate integer-typed application arguments across all multi-term congruence buckets into `m`.
def xan_s_add_buckets_int_args(buckets: list[XanIntlist], terms: dict[int, Any], m: XanIntuset) -> XanIntuset:
    if (buckets is None):
        return m
    else:
        return xan_s_add_buckets_int_args(tail(buckets), terms, xan_s_add_bucket_int_args(head(buckets), terms, m))

# Record integer-typed endpoints of term-disequality hypotheses in the set of Nelson-Oppen relevant integer terms.
def xan_s_add_tne_ints(hyps_tne: list[tuple[int, int]], terms: dict[int, Any], m: XanIntuset) -> XanIntuset:
    if (hyps_tne is None):
        return m
    else:
        p = head(hyps_tne)
        a = head(p)
        b = tail(p)
        m1: XanIntuset = (map_put(m, a, True) if al_truthy(xan_term_is_int_p(a, terms)) else m)
        m2: XanIntuset = (map_put(m1, b, True) if al_truthy(xan_term_is_int_p(b, terms)) else m1)
        return xan_s_add_tne_ints(tail(hyps_tne), terms, m2)

# Record integer-typed nodes present in the congruence adjacency graph as Nelson-Oppen relevant integer terms.
def xan_s_add_adj_ints(ks: XanIntlist, terms: dict[int, Any], m: XanIntuset) -> XanIntuset:
    if (ks is None):
        return m
    else:
        k = head(ks)
        if al_truthy(xan_term_is_int_p(k, terms)):
            return xan_s_add_adj_ints(tail(ks), terms, map_put(m, k, True))
        else:
            return xan_s_add_adj_ints(tail(ks), terms, m)

# Collect the minimal set of integer term IDs shared across congruence buckets, disequalities, and EUF edges to avoid wasteful Nelson-Oppen probing.
def xan_s_cc_relevant_ints(buckets: list[XanIntlist], hyps_tne: list[tuple[int, int]], adj: dict[int, Any], terms: dict[int, Any]) -> XanIntlist:
    m0: XanIntuset = xan_s_add_buckets_int_args(buckets, terms, {})
    m1: XanIntuset = xan_s_add_tne_ints(hyps_tne, terms, m0)
    m2: XanIntuset = (m1 if al_num_eq(al_len(adj), 0) else xan_s_add_adj_ints(map_keys(adj), terms, m1))
    return map_keys(m2)

# Propagate LIA-proved equalities between CC-relevant int terms into CC (for congruence on app args!)
# Returns (cons changed-p adj)
def xan_s_cc_add_lia_eqs_inner(id1, rest, hyps_le, hyps_teq, all_tids, terms, nl_info, adj, chg):
    if (rest is None):
        return cons(chg, adj)
    else:
        id2 = head(rest)
        if (xan_s_cc_find_proof(adj, id1, id2) is None):
            clt = xan_s_prove_lia_only_ex(cons(xan_lin_lt(id1, id2), hyps_le), hyps_teq, all_tids, terms, nl_info)
            if (clt is None):
                return xan_s_cc_add_lia_eqs_inner(id1, tail(rest), hyps_le, hyps_teq, all_tids, terms, nl_info, adj, chg)
            else:
                cgt = xan_s_prove_lia_only_ex(cons(xan_lin_lt(id2, id1), hyps_le), hyps_teq, all_tids, terms, nl_info)
                if (cgt is None):
                    return xan_s_cc_add_lia_eqs_inner(id1, tail(rest), hyps_le, hyps_teq, all_tids, terms, nl_info, adj, chg)
                else:
                    return xan_s_cc_add_lia_eqs_inner(id1, tail(rest), hyps_le, hyps_teq, all_tids, terms, nl_info, xan_s_adj_add(adj, id1, id2, [sym("lia-eq"), clt, cgt]), True)
        else:
            return xan_s_cc_add_lia_eqs_inner(id1, tail(rest), hyps_le, hyps_teq, all_tids, terms, nl_info, adj, chg)

# Probe pairs of relevant integer terms via LIA for implied equalities and add justified `'lia-eq` edges to the EUF graph.
def xan_s_cc_add_lia_eqs_loop(tids, all_tids, hyps_le, hyps_teq, terms, nl_info, adj, chg):
    if ((tids is None) or (tail(tids) is None)):
        return cons(chg, adj)
    else:
        r = xan_s_cc_add_lia_eqs_inner(head(tids), tail(tids), hyps_le, hyps_teq, all_tids, terms, nl_info, adj, chg)
        return xan_s_cc_add_lia_eqs_loop(tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, tail(r), head(r))

# MANDATORY KERNEL-GATED REFUTATION ENTRYPOINT
# Returns (cons 'ok cert) | (cons 'kernel-err msg) | (cons 'unproved nil)
def xan_prove_refutation_core(hyps_le, hyps_teq, hyps_tne, next_id, terms):
    all_tids = xan_s_collect_tids_loop(next_id, None)
    nl_info = xan_s_classify_nl(all_tids, terms)
    buckets = xan_s_cc_build_buckets(all_tids, terms)
    adj0 = xan_s_cc_init_hyps(hyps_teq, {})
    adj1 = xan_s_cc_add_struct_projs(all_tids, terms, adj0)
    adj2 = xan_s_cc_add_vec_axioms(all_tids, all_tids, hyps_le, hyps_teq, terms, nl_info, adj1)
    adj3 = xan_s_cc_saturate_buckets(buckets, terms, adj2, 5)
    cc_hit = al_or(
        xan_s_cc_check_tne(hyps_tne, adj3),
        lambda: xan_s_cc_check_disjoint(all_tids, terms, adj3)
    )
    if (not (cc_hit is None)):
        if al_truthy(xan_k_check_refutation(hyps_le, hyps_teq, hyps_tne, terms, cc_hit, 0)):
            return cons(sym("ok"), cc_hit)
        else:
            return cons(sym("kernel-err"), "Internal kernel rejection on CC certificate")
    else:
        cc_eqs = xan_s_cc_collect_int_eqs(all_tids, terms, adj3, None)
        lia_cert = xan_s_refute_lia_ex(hyps_le, hyps_teq, all_tids, terms, cc_eqs, nl_info, 0)
        if (not (lia_cert is None)):
            if al_truthy(xan_k_check_refutation(hyps_le, hyps_teq, hyps_tne, terms, lia_cert, 0)):
                return cons(sym("ok"), lia_cert)
            else:
                return cons(sym("kernel-err"), "Internal kernel rejection on LIA certificate")
        else:
            cc_ints = (None if (next_id > 48) else xan_s_cc_relevant_ints(buckets, hyps_tne, adj3, terms))
            if ((cc_ints is None) or (tail(cc_ints) is None)):
                return cons(sym("unproved"), None)
            else:
                no_r = xan_s_cc_add_lia_eqs_loop(cc_ints, all_tids, hyps_le, hyps_teq, terms, nl_info, adj3, None)
                if (head(no_r) is None):
                    return cons(sym("unproved"), None)
                else:
                    adj4 = tail(no_r)
                    adj5 = xan_s_cc_saturate_buckets(buckets, terms, adj4, 4)
                    cc_hit2 = al_or(
                        xan_s_cc_check_tne(hyps_tne, adj5),
                        lambda: xan_s_cc_check_disjoint(all_tids, terms, adj5)
                    )
                    if (not (cc_hit2 is None)):
                        if al_truthy(xan_k_check_refutation(hyps_le, hyps_teq, hyps_tne, terms, cc_hit2, 0)):
                            return cons(sym("ok"), cc_hit2)
                        else:
                            return cons(sym("kernel-err"), "Internal kernel rejection on NO-CC certificate")
                    else:
                        cc_eqs2 = xan_s_cc_collect_int_eqs(all_tids, terms, adj5, None)
                        lia_cert2 = (
                            None
                            if (cc_eqs2 is None)
                            else xan_s_refute_lia_ex(hyps_le, hyps_teq, all_tids, terms, cc_eqs2, nl_info, 0)
                        )
                        if (lia_cert2 is None):
                            return cons(sym("unproved"), None)
                        elif al_truthy(xan_k_check_refutation(hyps_le, hyps_teq, hyps_tne, terms, lia_cert2, 0)):
                            return cons(sym("ok"), lia_cert2)
                        else:
                            return cons(sym("kernel-err"), "Internal kernel rejection on NO-LIA certificate")

# Run the refutation prover in a scratch arena, avoiding graph construction for a direct CG contradiction.
def xan_prove_refutation(hyps_le, hyps_teq, hyps_tne, next_id, terms):
    # with-arena
    cert = xan_s_quick_cg(hyps_le)
    if (cert is None):
        return xan_prove_refutation_core(hyps_le, hyps_teq, hyps_tne, next_id, terms)
    elif al_truthy(xan_k_check_refutation(hyps_le, hyps_teq, hyps_tne, terms, cert, 0)):
        return cons(sym("ok"), cert)
    else:
        return cons(sym("kernel-err"), "Internal kernel rejection on direct CG certificate")

