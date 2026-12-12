// [Alien pure view (rust) | 170 fns, 0 structs | 0 effectful]
// effects: pmap=2
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Construct a constant linear inequality k <= 0 with empty variable terms.
pub fn xan_lin_const(k: Val) -> Val {
    cons(k, None)
}

/// Construct the unit linear expression 1 * x_v <= 0.
pub fn xan_lin_var(v: Val) -> Val {
    cons(0, vec![cons(v, 1)])
}

/// Construct the single-term linear expression c * x_v <= 0 (or 0 <= 0 when c = 0).
pub fn xan_lin_var_c(v: Val, c: Val) -> Val {
    if (c == 0) {
        cons(0, None)
    } else {
        cons(0, vec![cons(v, c)])
    }
}

/// Scale every sparse (var . coeff) term by an exact BigInt weight, dropping zeroed terms.
pub fn xan_lin_scale_coeffs(cs: Val, w: Val, acc: Val) -> Val {
    if cs.is_none() {
        reverse(acc)
    } else {
        let p = head(cs);
        let nc = (tail(p) * w);
        if (nc == 0) {
            xan_lin_scale_coeffs(tail(cs), w, acc)
        } else {
            xan_lin_scale_coeffs(tail(cs), w, cons(cons(head(p), nc), acc))
        }
    }
}

/// Multiply a canonical linear inequality by an exact BigInt scalar, sharing it for unit weight.
pub fn xan_lin_scale(lin: Val, w: Val) -> Val {
    if (w == 0) {
        cons(0, None)
    } else if al_eq(w, 1) {
        lin
    } else {
        cons((head(lin) * w), xan_lin_scale_coeffs(tail(lin), w, None))
    }
}

/// Merge two ascending sparse variable-coefficient lists by exact BigInt addition, cancelling zeroes.
pub fn xan_lin_merge_coeffs(a: Val, b: Val, acc: Val) -> Val {
    if a.is_none() {
        xan_rev_append(acc, b)
    } else if b.is_none() {
        xan_rev_append(acc, a)
    } else {
        let pa = head(a);
        let pb = head(b);
        let va = head(pa);
        let vb = head(pb);
        if (va < vb) {
            xan_lin_merge_coeffs(tail(a), b, cons(pa, acc))
        } else if (va > vb) {
            xan_lin_merge_coeffs(a, tail(b), cons(pb, acc))
        } else {
            let sc = (tail(pa) + tail(pb));
            if (sc == 0) {
                xan_lin_merge_coeffs(tail(a), tail(b), acc)
            } else {
                xan_lin_merge_coeffs(tail(a), tail(b), cons(cons(va, sc), acc))
            }
        }
    }
}

/// Add two canonical linear inequalities using exact BigInt arithmetic.
pub fn xan_lin_add(l1: Val, l2: Val) -> Val {
    cons((head(l1) + head(l2)), xan_lin_merge_coeffs(tail(l1), tail(l2), None))
}

/// Negate ordered exact nonzero coefficients, sharing the last result cell with the final list.
pub fn xan_lin_neg_coeffs(cs: Val, acc: Val) -> Val {
    if cs.is_none() {
        reverse(acc)
    } else {
        let p = head(cs);
        let neg = cons(head(p), (0 - tail(p)));
        let rem = tail(cs);
        if rem.is_none() {
            xan_rev_append(acc, vec![neg])
        } else {
            xan_lin_neg_coeffs(rem, cons(neg, acc))
        }
    }
}

/// Negate a canonical linear form directly: exact negation cannot introduce zero coefficients.
pub fn xan_lin_neg(l: Val) -> Val {
    cons((0 - head(l)), xan_lin_neg_coeffs(tail(l), None))
}

/// Subtract two canonical linear forms (l1 - l2) in exact BigInt arithmetic.
pub fn xan_lin_sub(l1: Val, l2: Val) -> Val {
    xan_lin_add(l1, xan_lin_neg(l2))
}

/// Linear form v1 - v2 over two term variables (v1 <= v2 when asserted as <= 0).
pub fn xan_lin_diff(v1: Val, v2: Val) -> Val {
    xan_lin_sub(xan_lin_var(v1), xan_lin_var(v2))
}

/// Linear form v1 - v2 + 1 over two term variables (strict v1 < v2 when asserted as <= 0).
pub fn xan_lin_lt(v1: Val, v2: Val) -> Val {
    xan_lin_add(xan_lin_diff(v1, v2), xan_lin_const(1))
}

/// Return true if a canonical linear inequality is a constant contradiction (c0 <= 0 with c0 > 0).
pub fn xan_lin_is_contra_p(l: Val) -> Val {
    (tail(l).is_none() && (head(l) > 0))
}

/// Return true if a canonical linear inequality is a trivial tautology (c0 <= 0 with c0 <= 0).
pub fn xan_lin_is_taut_p(l: Val) -> Val {
    (tail(l).is_none() && (head(l) <= 0))
}

/// Look up the exact BigInt coefficient of a variable in an ascending sparse coefficient list.
pub fn xan_lin_coeff(cs: Val, v: Val) -> Val {
    if cs.is_none() {
        0
    } else {
        let p = head(cs);
        if (head(p) == v) {
            tail(p)
        } else if (head(p) > v) {
            0
        } else {
            xan_lin_coeff(tail(cs), v)
        }
    }
}

/// Return the gcd across sparse coefficients, stopping at a unit coefficient.
pub fn xan_lin_coeffs_gcd(cs: Val, g: Val) -> Val {
    if cs.is_none() {
        g
    } else {
        let c = tail(head(cs));
        if (al_eq(c, 1) || al_eq(c, -1)) {
            1
        } else {
            let ng = xan_gcd(g, c);
            if (ng == 1) {
                1
            } else {
                xan_lin_coeffs_gcd(tail(cs), ng)
            }
        }
    }
}

/// Verify that a positive divisor d evenly divides every variable coefficient of a linear form.
pub fn xan_lin_all_div_p(cs: Val, d: Val) -> Val {
    if cs.is_none() {
        true
    } else if (al_mod(tail(head(cs)), d) == 0) {
        xan_lin_all_div_p(tail(cs), d)
    } else {
        None
    }
}

/// Divide every variable coefficient by an exact common divisor d.
pub fn xan_lin_div_coeffs(cs: Val, d: Val, acc: Val) -> Val {
    if cs.is_none() {
        reverse(acc)
    } else {
        let p = head(cs);
        xan_lin_div_coeffs(tail(cs), d, cons(cons(head(p), al_div(tail(p), d)), acc))
    }
}

/// Exact CG integer division cut: requires d > 0 and d | c_i for all i
pub fn xan_lin_cg_div(l: Val, d: Val) -> Val {
    if ((d <= 0) || (!(al_truthy(&(xan_lin_all_div_p(tail(l), d)))))) {
        None
    } else {
        cons(xan_ceil_div(head(l), d), xan_lin_div_coeffs(tail(l), d, None))
    }
}

/// Check structural validity of linear form against terms table (all vars must be int terms)
/// Look up the semantic kind of a term ID in the terms table (mul/fdiv/fmod are always 'int).
pub fn xan_term_kind(v: Val, terms: Val) -> Val {
    if ((!numberp(v)) || (!terms.contains_key(v))) {
        None
    } else {
        let d = terms.get(v);
        let tag = al_at(d, 0);
        if (al_eq(tag, sym("mul")) ||
            al_eq(tag, sym("fdiv-c")) ||
            al_eq(tag, sym("fmod-c")) ||
            al_eq(tag, sym("fdiv")) ||
            al_eq(tag, sym("fmod"))) {
            sym("int")
        } else if al_eq(tag, sym("var")) {
            al_at(d, 2)
        } else if al_eq(tag, sym("app")) {
            al_at(d, 3)
        } else {
            None
        }
    }
}

/// Return true if a term ID denotes an integer-typed symbolic term.
pub fn xan_term_is_int_p(v: Val, terms: Val) -> Val {
    xan_int_k_p(xan_term_kind(v, terms))
}

/// Kernel check verifying sparse coefficients are strictly ascending, non-zero, and reference int terms.
pub fn xan_lin_valid_coeffs_p(cs: Val, prev: Val, terms: Val) -> Val {
    if cs.is_none() {
        true
    } else if (!pairp(cs)) {
        None
    } else {
        let p = head(cs);
        if (!(pairp(p) &&
            numberp(head(p)) &&
            numberp(tail(p)) &&
            (!(tail(p) == 0)) &&
            (prev.is_none() || (prev < head(p))) &&
            al_truthy(&(xan_term_is_int_p(head(p), terms))))) {
            None
        } else {
            xan_lin_valid_coeffs_p(tail(cs), head(p), terms)
        }
    }
}

/// Kernel check verifying a linear inequality is canonically well-formed over integer terms.
pub fn xan_lin_valid_p(l: Val, terms: Val) -> Val {
    if pairp(l) {
        (if numberp(head(l)) { xan_lin_valid_coeffs_p(tail(l), None, terms) } else { None })
    } else {
        None
    }
}

/// Pure lexicographic order on sparse monomials (guarantees multiplicative monotonicity over Z[x]).
pub fn xan_mono_cmp(m1: Val, m2: Val) -> Val {
    if (m1.is_none() && m2.is_none()) {
        0
    } else if m1.is_none() {
        -1
    } else if m2.is_none() {
        1
    } else {
        let p1 = head(m1);
        let p2 = head(m2);
        let v1 = head(p1);
        let v2 = head(p2);
        let e1 = tail(p1);
        let e2 = tail(p2);
        if (v1 < v2) {
            1
        } else if (v1 > v2) {
            -1
        } else if (e1 < e2) {
            -1
        } else if (e1 > e2) {
            1
        } else {
            xan_mono_cmp(tail(m1), tail(m2))
        }
    }
}

/// Multiply two canonical sparse monomials by adding exponents of shared variables.
pub fn xan_mono_mul(m1: Val, m2: Val, acc: Val) -> Val {
    if m1.is_none() {
        xan_rev_append(acc, m2)
    } else if m2.is_none() {
        xan_rev_append(acc, m1)
    } else {
        let p1 = head(m1);
        let p2 = head(m2);
        let v1 = head(p1);
        let v2 = head(p2);
        if (v1 < v2) {
            xan_mono_mul(tail(m1), m2, cons(p1, acc))
        } else if (v1 > v2) {
            xan_mono_mul(m1, tail(m2), cons(p2, acc))
        } else {
            xan_mono_mul(tail(m1), tail(m2), cons(cons(v1, (tail(p1) + tail(p2))), acc))
        }
    }
}

/// Construct a constant multivariate integer polynomial (nil for 0).
pub fn xan_poly_const(k: Val) -> Val {
    if (k == 0) {
        None
    } else {
        vec![cons(None, k)]
    }
}

/// Construct a single-variable linear polynomial x_v over Z.
pub fn xan_poly_var(v: Val) -> Val {
    vec![cons(vec![cons(v, 1)], 1)]
}

/// Add two canonical lex-sorted multivariate polynomials over Z, cancelling zero terms.
pub fn xan_poly_add(p1: Val, p2: Val, acc: Val) -> Val {
    if p1.is_none() {
        xan_rev_append(acc, p2)
    } else if p2.is_none() {
        xan_rev_append(acc, p1)
    } else {
        let t1 = head(p1);
        let t2 = head(p2);
        let c = xan_mono_cmp(head(t1), head(t2));
        if (c < 0) {
            xan_poly_add(tail(p1), p2, cons(t1, acc))
        } else if (c > 0) {
            xan_poly_add(p1, tail(p2), cons(t2, acc))
        } else {
            let sc = (tail(t1) + tail(t2));
            if (sc == 0) {
                xan_poly_add(tail(p1), tail(p2), acc)
            } else {
                xan_poly_add(tail(p1), tail(p2), cons(cons(head(t1), sc), acc))
            }
        }
    }
}

/// Multiply every term of a multivariate polynomial by an exact BigInt scalar.
pub fn xan_poly_scale(p: Val, k: Val, acc: Val) -> Val {
    if ((k == 0) || p.is_none()) {
        reverse(acc)
    } else {
        let t0 = head(p);
        xan_poly_scale(tail(p), k, cons(cons(head(t0), (tail(t0) * k)), acc))
    }
}

/// Negate a multivariate integer polynomial.
pub fn xan_poly_neg(p: Val) -> Val {
    xan_poly_scale(p, -1, None)
}

/// Subtract two multivariate integer polynomials (p1 - p2).
pub fn xan_poly_sub(p1: Val, p2: Val) -> Val {
    xan_poly_add(p1, xan_poly_neg(p2), None)
}

/// Multiply a polynomial by a single (monomial, coefficient) term while preserving lex order.
pub fn xan_poly_mul_term(m: Val, k: Val, p: Val, acc: Val) -> Val {
    if p.is_none() {
        reverse(acc)
    } else {
        let t0 = head(p);
        xan_poly_mul_term(m, k, tail(p), cons(cons(xan_mono_mul(m, head(t0), None), (k * tail(t0))), acc))
    }
}

/// Accumulate partial term products for multivariate polynomial multiplication.
pub fn xan_poly_mul_loop(p1: Val, p2: Val, acc: Val) -> Val {
    if p1.is_none() {
        acc
    } else {
        let t0 = head(p1);
        let prod = xan_poly_mul_term(head(t0), tail(t0), p2, None);
        xan_poly_mul_loop(tail(p1), p2, xan_poly_add(acc, prod, None))
    }
}

/// Multiply two canonical multivariate integer polynomials over Z.
pub fn xan_poly_mul(p1: Val, p2: Val) -> Val {
    if (p1.is_none() || p2.is_none()) {
        None
    } else {
        xan_poly_mul_loop(p1, p2, None)
    }
}

/// Standalone Kernel Check for Pure Ring Polynomial Laws (law / bidi-law / verify-theorem)
/// Kernel check ensuring a polynomial law variable or let binder is a non-reserved symbol.
pub fn xan_k_poly_valid_binder_p(s: Val) -> Val {
    (if al_truthy(&(xan_name_sym_p(s))) { (!al_truthy(&(xan_reserved_op_p(s)))) } else { None })
}

/// Kernel ring evaluator compiling a pure (+, -, *, let, let*, progn) AST into a canonical polynomial over Z.
pub fn xan_k_poly_of_ast(expr: Val, env: Val) -> Val {
    if numberp(expr) {
        cons(true, xan_poly_const(expr))
    } else if symbolp(expr) {
        if ((!expr.is_none()) && (!(al_eq(expr, true))) && env.contains_key(expr)) {
            cons(true, env.get(expr))
        } else {
            cons(None, "unbound variable in polynomial law")
        }
    } else if (pairp(expr) && al_truthy(&(xan_proper_list_p(expr))) && symbolp(head(expr))) {
        let hd = head(expr);
        let args = tail(expr);
        let n = xan_proper_list_len(args);
        if env.contains_key(hd) {
            xan_err_cat("local variable cannot be called in polynomial law: ", hd.to_string())
        } else if al_eq(hd, sym("+")) {
            if (n < 2) {
                cons(None, "bad + arity")
            } else {
                xan_k_poly_fold_add(args, env, None)
            }
        } else if al_eq(hd, sym("*")) {
            if (n < 2) {
                cons(None, "bad * arity")
            } else {
                xan_k_poly_fold_mul(args, env, xan_poly_const(1))
            }
        } else if al_eq(hd, sym("-")) {
            if (n == 1) {
                xan_let_ok((r(xan_k_poly_of_ast(head(args), env)))(), cons(true, xan_poly_neg(r)))
            } else if (n >= 2) {
                xan_let_ok((r0(xan_k_poly_of_ast(head(args), env)))(), xan_k_poly_fold_sub(tail(args), env, r0))
            } else {
                cons(None, "bad - arity")
            }
        } else if (al_eq(hd, sym("let")) || al_eq(hd, sym("par-let"))) {
            if ((n < 2) || (!al_truthy(&(xan_proper_list_p(head(args)))))) {
                cons(None, "malformed let in law")
            } else {
                xan_let_ok(
                    (br(xan_k_poly_eval_par_binds(head(args), env, env, HashMap::new())))(),
                    xan_k_poly_progn(tail(args), br)
                )
            }
        } else if al_eq(hd, sym("let*")) {
            if ((n < 2) || (!al_truthy(&(xan_proper_list_p(head(args)))))) {
                cons(None, "malformed let* in law")
            } else {
                xan_let_ok((br(xan_k_poly_eval_seq_binds(head(args), env)))(), xan_k_poly_progn(tail(args), br))
            }
        } else if (al_eq(hd, sym("progn")) || al_eq(hd, sym("with-arena"))) {
            if args.is_none() {
                cons(None, "empty progn")
            } else {
                xan_k_poly_progn(args, env)
            }
        } else {
            xan_err_cat("non-polynomial op in law: ", hd.to_string())
        }
    } else {
        cons(None, "non-polynomial expr in law")
    }
}

/// Fold n-ary addition into a canonical polynomial in the kernel ring checker.
pub fn xan_k_poly_fold_add(args: Val, env: Val, acc: Val) -> Val {
    if args.is_none() {
        cons(true, acc)
    } else {
        xan_let_ok(
            (r(xan_k_poly_of_ast(head(args), env)))(),
            xan_k_poly_fold_add(tail(args), env, xan_poly_add(acc, r, None))
        )
    }
}

/// Fold n-ary multiplication into a canonical polynomial in the kernel ring checker.
pub fn xan_k_poly_fold_mul(args: Val, env: Val, acc: Val) -> Val {
    if args.is_none() {
        cons(true, acc)
    } else {
        xan_let_ok(
            (r(xan_k_poly_of_ast(head(args), env)))(),
            xan_k_poly_fold_mul(tail(args), env, xan_poly_mul(acc, r))
        )
    }
}

/// Fold left-associative subtraction into a canonical polynomial in the kernel ring checker.
pub fn xan_k_poly_fold_sub(args: Val, env: Val, acc: Val) -> Val {
    if args.is_none() {
        cons(true, acc)
    } else {
        xan_let_ok(
            (r(xan_k_poly_of_ast(head(args), env)))(),
            xan_k_poly_fold_sub(tail(args), env, xan_poly_sub(acc, r))
        )
    }
}

/// Evaluate parallel let/par-let bindings in the kernel ring evaluator while rejecting duplicate binders.
pub fn xan_k_poly_eval_par_binds(bs: Val, eval_env: Val, out_env: Val, seen: Val) -> Val {
    if bs.is_none() {
        cons(true, out_env)
    } else {
        let b = head(bs);
        if (!(pairp(b) && (xan_proper_list_len(b) == 2) && al_truthy(&(xan_k_poly_valid_binder_p(head(b)))))) {
            cons(None, "bad let binding")
        } else if seen.contains_key(head(b)) {
            cons(None, "duplicate let binder")
        } else {
            xan_let_ok(
                (vr(xan_k_poly_of_ast(head(tail(b)), eval_env)))(),
                xan_k_poly_eval_par_binds(tail(bs), eval_env, map_put(out_env, head(b), vr), map_put(seen, head(b), true))
            )
        }
    }
}

/// Evaluate sequential let* bindings in the kernel ring evaluator.
pub fn xan_k_poly_eval_seq_binds(bs: Val, env: Val) -> Val {
    if bs.is_none() {
        cons(true, env)
    } else {
        let b = head(bs);
        if (!(pairp(b) && (xan_proper_list_len(b) == 2) && al_truthy(&(xan_k_poly_valid_binder_p(head(b)))))) {
            cons(None, "bad let* binding")
        } else {
            xan_let_ok(
                (vr(xan_k_poly_of_ast(head(tail(b)), env)))(),
                xan_k_poly_eval_seq_binds(tail(bs), map_put(env, head(b), vr))
            )
        }
    }
}

/// Evaluate a progn/with-arena sequence in the kernel ring evaluator, checking every expression.
pub fn xan_k_poly_progn(xs: Val, env: Val) -> Val {
    if tail(xs).is_none() {
        xan_k_poly_of_ast(head(xs), env)
    } else {
        xan_let_ok((r(xan_k_poly_of_ast(head(xs), env)))(), xan_k_poly_progn(tail(xs), env))
    }
}

/// Map distinct law variables to fresh polynomial indeterminate IDs for kernel ring checking.
pub fn xan_k_make_poly_env(vars: Val, idx: Val, env: Val) -> Val {
    if vars.is_none() {
        cons(true, env)
    } else if (!pairp(vars)) {
        cons(None, None)
    } else {
        let v = head(vars);
        if ((!al_truthy(&(xan_k_poly_valid_binder_p(v)))) || env.contains_key(v)) {
            cons(None, None)
        } else {
            xan_k_make_poly_env(tail(vars), al_wrap((idx + 1)), map_put(env, v, xan_poly_var(idx)))
        }
    }
}

/// Zero-trust kernel check certifying a ring identity (law/bidi-law/verify-theorem) by canonical polynomial equality.
pub fn xan_k_check_poly_law(vars: Val, lhs: Val, rhs: Val) -> Val {
    let er = xan_k_make_poly_env(vars, 0, HashMap::new());
    if head(er).is_none() {
        None
    } else {
        let env = tail(er);
        let pl = xan_k_poly_of_ast(lhs, env);
        let pr = xan_k_poly_of_ast(rhs, env);
        if al_truthy(&(head(pl))) {
            (if al_truthy(&(head(pr))) { (tail(pl) == tail(pr)) } else { None })
        } else {
            None
        }
    }
}

/// Kernel check for polynomial identity over bank + terms definitions
pub fn xan_k_poly_of_lin_rhs(v: Val, c0: Val, cs: Val, pmap: Val) -> Val {
    xan_k_poly_lin_loop(v, cs, pmap, xan_poly_const((0 - c0)))
}

/// Substitute existing polynomial definitions into the remaining terms of a linear equality RHS.
pub fn xan_k_poly_lin_loop(v: Val, cs: Val, pmap: Val, acc: Val) -> Val {
    if cs.is_none() {
        acc
    } else {
        let p = head(cs);
        let u = head(p);
        let c = tail(p);
        if (u == v) {
            xan_k_poly_lin_loop(v, tail(cs), pmap, acc)
        } else {
            let pu = al_map_get_or(pmap, u, xan_poly_var(u));
            let term = xan_poly_scale(pu, (0 - c), None);
            xan_k_poly_lin_loop(v, tail(cs), pmap, xan_poly_add(acc, term, None))
        }
    }
}

/// Zero-trust kernel replayer verifying acyclic lin-def and mul-def polynomial substitutions against the CG bank.
pub fn xan_k_poly_replay_defs(steps: Val, bank: Val, bank_n: Val, terms: Val, pmap: Val) -> Val {
    if steps.is_none() {
        cons(true, pmap)
    } else {
        let st = head(steps);
        let tag = (if pairp(st) { head(st) } else { None });
        if (al_eq(tag, sym("lin-def")) && (xan_proper_list_len(st) == 4)) {
            let v = nth(1, st);
            let i1 = nth(2, st);
            let i2 = nth(3, st);
            if ((!numberp(v)) ||
                pmap.contains_key(v) ||
                (!(al_truthy(&(xan_term_is_int_p(v, terms))))) ||
                (!numberp(i1)) ||
                (!numberp(i2)) ||
                (i1 < 0) ||
                (i1 >= bank_n) ||
                (i2 < 0) ||
                (i2 >= bank_n)) {
                cons(None, None)
            } else {
                let l1 = bank.get(i1);
                let l2 = bank.get(i2);
                let s = xan_lin_add(l1, l2);
                if ((head(s) == 0) && tail(s).is_none() && (xan_lin_coeff(tail(l1), v) == 1)) {
                    let pv = xan_k_poly_of_lin_rhs(v, head(l1), tail(l1), pmap);
                    xan_k_poly_replay_defs(tail(steps), bank, bank_n, terms, map_put(pmap, v, pv))
                } else {
                    cons(None, None)
                }
            }
        } else if (al_eq(tag, sym("mul-def")) && (xan_proper_list_len(st) == 2)) {
            let v = nth(1, st);
            if ((!numberp(v)) || pmap.contains_key(v) || (!terms.contains_key(v))) {
                cons(None, None)
            } else {
                let td = terms.get(v);
                if (!(al_eq(al_at(td, 0), sym("mul")))) {
                    cons(None, None)
                } else {
                    let va = al_at(td, 1);
                    let vb = al_at(td, 2);
                    if ((va == v) ||
                        (vb == v) ||
                        (!(al_truthy(&(xan_term_is_int_p(va, terms))))) ||
                        (!(al_truthy(&(xan_term_is_int_p(vb, terms)))))) {
                        cons(None, None)
                    } else {
                        let pa = al_map_get_or(pmap, va, xan_poly_var(va));
                        let pb = al_map_get_or(pmap, vb, xan_poly_var(vb));
                        let pv = xan_poly_mul(pa, pb);
                        xan_k_poly_replay_defs(tail(steps), bank, bank_n, terms, map_put(pmap, v, pv))
                    }
                }
            }
        } else {
            cons(None, None)
        }
    }
}

/// Zero-trust kernel check proving v1 = v2 via replayed linear and multiplicative polynomial definitions.
pub fn xan_k_check_poly_def_eq(bank: Val, bank_n: Val, terms: Val, v1: Val, v2: Val, def_steps: Val) -> Val {
    if ((!(al_truthy(&(xan_term_is_int_p(v1, terms))))) ||
        (!(al_truthy(&(xan_term_is_int_p(v2, terms))))) ||
        (!al_truthy(&(xan_proper_list_p(def_steps))))) {
        None
    } else {
        let r = xan_k_poly_replay_defs(def_steps, bank, bank_n, terms, HashMap::new());
        if head(r).is_none() {
            None
        } else {
            let pmap = tail(r);
            let p1 = al_map_get_or(pmap, v1, xan_poly_var(v1));
            let p2 = al_map_get_or(pmap, v2, xan_poly_var(v2));
            (p1 == p2)
        }
    }
}

/// Helper: check if pair (t1 . t2) or (t2 . t1) is in list of pairs (exact BigInt =)
pub fn xan_pair_mem_sym_p(xs: Val, a: Val, b: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let p = head(xs);
        if (((head(p) == a) && (tail(p) == b)) || ((head(p) == b) && (tail(p) == a))) {
            true
        } else {
            xan_pair_mem_sym_p(tail(xs), a, b)
        }
    }
}

/// Return true for exact integer vector kinds (i64vec, i32vec, u8vec), excluding quantizing f32vec.
pub fn xan_exact_int_vec_kind_p(vt: Val) -> Val {
    (al_eq(vt, sym("i64vec")) || (al_eq(vt, sym("i32vec")) || al_eq(vt, sym("u8vec"))))
}

/// Kernel check proving two terms are semantically disjoint (distinct ADT ctors, bool lits, or exact str/sym lits).
pub fn xan_terms_disjoint_p(t1: Val, t2: Val, terms: Val) -> Val {
    if ((!numberp(t1)) || (!numberp(t2)) || (!terms.contains_key(t1)) || (!terms.contains_key(t2))) {
        None
    } else {
        let d1 = terms.get(t1);
        let d2 = terms.get(t2);
        if (al_eq(al_at(d1, 0), sym("app")) && al_eq(al_at(d2, 0), sym("app"))) {
            let op1 = al_at(d1, 1);
            let op2 = al_at(d2, 1);
            if (pairp(op1) && al_eq(head(op1), sym("ctor")) && pairp(op2) && al_eq(head(op2), sym("ctor"))) {
                (!(al_eq(tail(op1), tail(op2))))
            } else if (pairp(op1) &&
                al_eq(head(op1), sym("bool-lit")) &&
                pairp(op2) &&
                al_eq(head(op2), sym("bool-lit"))) {
                (!(al_eq(tail(op1), tail(op2))))
            } else if (pairp(op1) && al_eq(head(op1), sym("lit")) && pairp(op2) && al_eq(head(op2), sym("lit"))) {
                let k1 = al_at(d1, 3);
                let k2 = al_at(d2, 3);
                (
                    (al_eq(k1, sym("str")) || al_eq(k1, sym("sym"))) &&
                    (al_eq(k1, k2) && (!(tail(op1) == tail(op2))))
                )
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Kernel Term-Equality Checker (xan-k-check-teq) -- enforces matching term kinds + exact int checks
/// Kernel helper verifying pointwise term-equality proofs across argument lists for congruence.
pub fn xan_k_check_teq_list(hyps_le: Val, hyps_teq: Val, terms: Val, pfs: Val, a1: Val, a2: Val, depth: Val) -> Val {
    if (pfs.is_none() && a1.is_none() && a2.is_none()) {
        true
    } else if ((!pairp(pfs)) || (!pairp(a1)) || (!pairp(a2))) {
        None
    } else {
        if al_truthy(&(xan_k_check_teq(hyps_le, hyps_teq, terms, head(pfs), head(a1), head(a2), al_wrap((depth + 1))))) {
            xan_k_check_teq_list(hyps_le, hyps_teq, terms, tail(pfs), tail(a1), tail(a2), depth)
        } else {
            None
        }
    }
}

/// Zero-trust kernel checker for term-equality proofs (refl, hyp, sym, trans, congr, lia-eq, struct-proj, vec axioms, ctor-inj).
pub fn xan_k_check_teq(hyps_le: Val, hyps_teq: Val, terms: Val, pf: Val, t1: Val, t2: Val, depth: Val) -> Val {
    if ((depth > 64) ||
        (!pairp(pf)) ||
        (!al_truthy(&(xan_proper_list_p(pf)))) ||
        (!numberp(t1)) ||
        (!numberp(t2)) ||
        (!terms.contains_key(t1)) ||
        (!terms.contains_key(t2)) ||
        al_truthy(&({
            let k1 = xan_term_kind(t1, terms);
            let k2 = xan_term_kind(t2, terms);
            (!((k1 == k2) || (al_truthy(&(xan_int_k_p(k1))) && al_truthy(&(xan_int_k_p(k2))))))
        }))) {
        None
    } else {
        let tag = head(pf);
        if al_eq(tag, sym("refl")) {
            (t1 == t2)
        } else if al_eq(tag, sym("hyp")) {
            xan_pair_mem_sym_p(hyps_teq, t1, t2)
        } else if (al_eq(tag, sym("sym")) && (xan_proper_list_len(pf) == 2)) {
            xan_k_check_teq(hyps_le, hyps_teq, terms, head(tail(pf)), t2, t1, al_wrap((depth + 1)))
        } else if (al_eq(tag, sym("trans")) && (xan_proper_list_len(pf) == 4)) {
            let mid = nth(1, pf);
            if numberp(mid) {
                if terms.contains_key(mid) {
                    if al_truthy(&(xan_k_check_teq(hyps_le, hyps_teq, terms, nth(2, pf), t1, mid, al_wrap((depth + 1))))) {
                        xan_k_check_teq(hyps_le, hyps_teq, terms, nth(3, pf), mid, t2, al_wrap((depth + 1)))
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else if (al_eq(tag, sym("congr")) && (xan_proper_list_len(pf) == 2)) {
            let d1 = terms.get(t1);
            let d2 = terms.get(t2);
            if al_eq(al_at(d1, 0), sym("app")) {
                if al_eq(al_at(d2, 0), sym("app")) {
                    if (al_at(d1, 1) == al_at(d2, 1)) {
                        if al_truthy(&(xan_proper_list_p(head(tail(pf))))) {
                            xan_k_check_teq_list(hyps_le, hyps_teq, terms, head(tail(pf)), al_at(d1, 2), al_at(d2, 2), depth)
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else if (al_eq(tag, sym("lia-eq")) && (xan_proper_list_len(pf) == 3)) {
            if (!(al_truthy(&(xan_term_is_int_p(t1, terms))) && al_truthy(&(xan_term_is_int_p(t2, terms))))) {
                None
            } else {
                let lt_ineq = xan_lin_lt(t1, t2);
                let gt_ineq = xan_lin_lt(t2, t1);
                if al_truthy(&(xan_k_check_refutation(cons(lt_ineq, hyps_le), hyps_teq, None, terms, nth(1, pf), al_wrap((depth + 1))))) {
                    xan_k_check_refutation(cons(gt_ineq, hyps_le), hyps_teq, None, terms, nth(2, pf), al_wrap((depth + 1)))
                } else {
                    None
                }
            }
        } else if (al_eq(tag, sym("struct-proj")) && (xan_proper_list_len(pf) == 2)) {
            let idx = head(tail(pf));
            let d1 = terms.get(t1);
            if (!(numberp(idx) &&
                (idx >= 0) &&
                al_eq(al_at(d1, 0), sym("app")) &&
                pairp(al_at(d1, 1)) &&
                al_eq(head(al_at(d1, 1)), sym("sget")) &&
                (xan_proper_list_len(al_at(d1, 2)) == 1))) {
                None
            } else {
                let op1 = tail(al_at(d1, 1));
                let sn1 = head(op1);
                let fi1 = tail(op1);
                let arg = head(al_at(d1, 2));
                if (!((fi1 == idx) && terms.contains_key(arg))) {
                    None
                } else {
                    let da = terms.get(arg);
                    (
                        al_eq(al_at(da, 0), sym("app")) &&
                        (
                            pairp(al_at(da, 1)) &&
                            (
                                al_eq(head(al_at(da, 1)), sym("smake")) &&
                                (
                                    al_eq(tail(al_at(da, 1)), sn1) &&
                                    ((idx < xan_proper_list_len(al_at(da, 2))) && (nth(idx, al_at(da, 2)) == t2))
                                )
                            )
                        )
                    )
                }
            }
        } else if (al_eq(tag, sym("vec-ref-set-same")) && (xan_proper_list_len(pf) == 5)) {
            let eq_ij = nth(1, pf);
            let vlen_id = nth(2, pf);
            let cert_ge0 = nth(3, pf);
            let cert_lt = nth(4, pf);
            let d1 = terms.get(t1);
            if (!(al_eq(al_at(d1, 0), sym("app")) &&
                pairp(al_at(d1, 1)) &&
                al_eq(head(al_at(d1, 1)), sym("vref")) &&
                al_truthy(&(xan_exact_int_vec_kind_p(tail(al_at(d1, 1))))) &&
                (xan_proper_list_len(al_at(d1, 2)) == 2))) {
                None
            } else {
                let vt = tail(al_at(d1, 1));
                let vs = nth(0, al_at(d1, 2));
                let j = nth(1, al_at(d1, 2));
                if (!(terms.contains_key(vs) &&
                    terms.contains_key(vlen_id) &&
                    al_truthy(&(xan_term_is_int_p(j, terms))) &&
                    al_truthy(&(xan_term_is_int_p(vlen_id, terms))))) {
                    None
                } else {
                    let ds = terms.get(vs);
                    let dl = terms.get(vlen_id);
                    if (!(al_eq(al_at(ds, 0), sym("app")) &&
                        pairp(al_at(ds, 1)) &&
                        al_eq(head(al_at(ds, 1)), sym("vset")) &&
                        al_eq(tail(al_at(ds, 1)), vt) &&
                        (xan_proper_list_len(al_at(ds, 2)) == 3) &&
                        al_eq(al_at(dl, 0), sym("app")) &&
                        al_eq(al_at(dl, 1), sym("vlen")) &&
                        (xan_proper_list_len(al_at(dl, 2)) == 1) &&
                        (head(al_at(dl, 2)) == nth(0, al_at(ds, 2))))) {
                        None
                    } else {
                        let i = nth(1, al_at(ds, 2));
                        let x = nth(2, al_at(ds, 2));
                        if (x == t2) {
                            if al_truthy(&(xan_term_is_int_p(i, terms))) {
                                if al_truthy(&(xan_term_is_int_p(x, terms))) {
                                    if al_truthy(&(xan_k_check_teq(hyps_le, hyps_teq, terms, eq_ij, i, j, al_wrap((depth + 1))))) {
                                        if al_truthy(&(xan_k_check_refutation(cons(xan_lin_add(xan_lin_var(i), xan_lin_const(1)), hyps_le), hyps_teq, None, terms, cert_ge0, al_wrap((depth + 1))))) {
                                            xan_k_check_refutation(cons(xan_lin_diff(vlen_id, i), hyps_le), hyps_teq, None, terms, cert_lt, al_wrap((depth + 1)))
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    }
                }
            }
        } else if (al_eq(tag, sym("vec-ref-make")) && (xan_proper_list_len(pf) == 3)) {
            let cert_ge0 = nth(1, pf);
            let cert_lt = nth(2, pf);
            let d1 = terms.get(t1);
            if (!(al_eq(al_at(d1, 0), sym("app")) &&
                pairp(al_at(d1, 1)) &&
                al_eq(head(al_at(d1, 1)), sym("vref")) &&
                al_truthy(&(xan_exact_int_vec_kind_p(tail(al_at(d1, 1))))) &&
                (xan_proper_list_len(al_at(d1, 2)) == 2))) {
                None
            } else {
                let vt = tail(al_at(d1, 1));
                let vm = nth(0, al_at(d1, 2));
                let j = nth(1, al_at(d1, 2));
                if (!(terms.contains_key(vm) && al_truthy(&(xan_term_is_int_p(j, terms))))) {
                    None
                } else {
                    let dm = terms.get(vm);
                    if (!(al_eq(al_at(dm, 0), sym("app")) &&
                        pairp(al_at(dm, 1)) &&
                        al_eq(head(al_at(dm, 1)), sym("vmake")) &&
                        al_eq(tail(al_at(dm, 1)), vt) &&
                        (xan_proper_list_len(al_at(dm, 2)) == 2))) {
                        None
                    } else {
                        let n = nth(0, al_at(dm, 2));
                        let x = nth(1, al_at(dm, 2));
                        if (x == t2) {
                            if al_truthy(&(xan_term_is_int_p(n, terms))) {
                                if al_truthy(&(xan_term_is_int_p(x, terms))) {
                                    if al_truthy(&(xan_k_check_refutation(cons(xan_lin_add(xan_lin_var(j), xan_lin_const(1)), hyps_le), hyps_teq, None, terms, cert_ge0, al_wrap((depth + 1))))) {
                                        xan_k_check_refutation(cons(xan_lin_diff(n, j), hyps_le), hyps_teq, None, terms, cert_lt, al_wrap((depth + 1)))
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    }
                }
            }
        } else if (al_eq(tag, sym("ctor-inj")) && (xan_proper_list_len(pf) == 5)) {
            let c1 = nth(1, pf);
            let c2 = nth(2, pf);
            let idx = nth(3, pf);
            let eq_c = nth(4, pf);
            if (!(numberp(c1) &&
                numberp(c2) &&
                terms.contains_key(c1) &&
                terms.contains_key(c2) &&
                numberp(idx) &&
                (idx >= 0))) {
                None
            } else {
                let d1 = terms.get(c1);
                let d2 = terms.get(c2);
                if al_eq(al_at(d1, 0), sym("app")) {
                    if al_eq(al_at(d2, 0), sym("app")) {
                        if pairp(al_at(d1, 1)) {
                            if al_eq(head(al_at(d1, 1)), sym("ctor")) {
                                if (al_at(d1, 1) == al_at(d2, 1)) {
                                    if (idx < xan_proper_list_len(al_at(d1, 2))) {
                                        if (idx < xan_proper_list_len(al_at(d2, 2))) {
                                            if (nth(idx, al_at(d1, 2)) == t1) {
                                                if (nth(idx, al_at(d2, 2)) == t2) {
                                                    xan_k_check_teq(hyps_le, hyps_teq, terms, eq_c, c1, c2, al_wrap((depth + 1)))
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            }
        } else {
            None
        }
    }
}

/// Kernel CG Bank Loader & Step Replayer
/// Load initial linear inequality hypotheses into the kernel's 0-indexed CG proof bank.
pub fn xan_k_load_bank(hyps: Val, idx: Val, bank: Val) -> Val {
    if hyps.is_none() {
        cons(idx, bank)
    } else {
        xan_k_load_bank(tail(hyps), al_wrap((idx + 1)), map_put(bank, idx, head(hyps)))
    }
}

/// Kernel check computing a strictly positive-weight Farkas linear combination of existing bank inequalities.
pub fn xan_k_eval_comb(wlist: Val, bank: Val, bank_n: Val, acc: Val) -> Val {
    if wlist.is_none() {
        cons(true, acc)
    } else if (!pairp(wlist)) {
        cons(None, None)
    } else {
        let p = head(wlist);
        if (!(pairp(p) &&
            numberp(head(p)) &&
            numberp(tail(p)) &&
            (head(p) >= 0) &&
            (head(p) < bank_n) &&
            (tail(p) > 0))) {
            cons(None, None)
        } else {
            let scaled = xan_lin_scale(bank.get(head(p)), tail(p));
            xan_k_eval_comb(tail(wlist), bank, bank_n, xan_lin_add(acc, scaled))
        }
    }
}

/// Check if inequality is strictly single-variable s*x_v + k <= 0 with s in {1, -1}
pub fn xan_k_extract_unit_bound(lin: Val, expected_v: Val) -> Val {
    let cs = tail(lin);
    if (pairp(cs) && tail(cs).is_none() && (head(head(cs)) == expected_v)) {
        let s = tail(head(cs));
        if ((s == 1) || (s == -1)) {
            cons(s, head(lin))
        } else {
            None
        }
    } else {
        None
    }
}

/// Kernel McCormick step: re-derive the bilinear envelope for mv = va*vb from two unit bounds in the bank (nil rejects).
pub fn xan_k_cg_mccormick(st: Val, bank: Val, bank_n: Val, terms: Val) -> Val {
    let mv = nth(1, st);
    let i1 = nth(2, st);
    let i2 = nth(3, st);
    if (!(numberp(mv) &&
        terms.contains_key(mv) &&
        numberp(i1) &&
        numberp(i2) &&
        (i1 >= 0) &&
        (i1 < bank_n) &&
        (i2 >= 0) &&
        (i2 < bank_n))) {
        None
    } else {
        let td = terms.get(mv);
        if (!(al_eq(al_at(td, 0), sym("mul")))) {
            None
        } else {
            let va = al_at(td, 1);
            let vb = al_at(td, 2);
            if (!(al_truthy(&(xan_term_is_int_p(va, terms))) && al_truthy(&(xan_term_is_int_p(vb, terms))))) {
                None
            } else {
                let b1 = xan_k_extract_unit_bound(bank.get(i1), va);
                let b2 = xan_k_extract_unit_bound(bank.get(i2), vb);
                if (b1.is_none() || b2.is_none()) {
                    None
                } else {
                    let s1 = head(b1);
                    let k1 = tail(b1);
                    let s2 = head(b2);
                    let k2 = tail(b2);
                    let l0 = xan_lin_const((0 - (k1 * k2)));
                    let l1 = xan_lin_add(l0, xan_lin_var_c(mv, (0 - (s1 * s2))));
                    let l2 = xan_lin_add(l1, xan_lin_var_c(va, (0 - (s1 * k2))));
                    xan_lin_add(l2, xan_lin_var_c(vb, (0 - (s2 * k1))))
                }
            }
        }
    }
}

/// Kernel mul-const step: (mul-const mvar which-arg idx-le idx-ge side) pins one factor to c by two opposite unit bounds.
pub fn xan_k_cg_mul_const(st: Val, bank: Val, bank_n: Val, terms: Val) -> Val {
    let mv = nth(1, st);
    let wa = nth(2, st);
    let i1 = nth(3, st);
    let i2 = nth(4, st);
    let side = nth(5, st);
    if (!(numberp(mv) &&
        terms.contains_key(mv) &&
        numberp(wa) &&
        ((wa == 0) || (wa == 1)) &&
        numberp(side) &&
        ((side == 1) || (side == -1)) &&
        numberp(i1) &&
        numberp(i2) &&
        (i1 >= 0) &&
        (i1 < bank_n) &&
        (i2 >= 0) &&
        (i2 < bank_n))) {
        None
    } else {
        let td = terms.get(mv);
        if (!(al_eq(al_at(td, 0), sym("mul")))) {
            None
        } else {
            let va = al_at(td, 1);
            let vb = al_at(td, 2);
            if (!(al_truthy(&(xan_term_is_int_p(va, terms))) && al_truthy(&(xan_term_is_int_p(vb, terms))))) {
                None
            } else {
                let vc = (if (wa == 0) { va } else { vb });
                let vo = (if (wa == 0) { vb } else { va });
                let b1 = xan_k_extract_unit_bound(bank.get(i1), vc);
                let b2 = xan_k_extract_unit_bound(bank.get(i2), vc);
                if ((!b1.is_none()) &&
                    (!b2.is_none()) &&
                    (head(b1) == 1) &&
                    (head(b2) == -1) &&
                    ((tail(b1) + tail(b2)) == 0)) {
                    let c = tail(b2);
                    let eq_lin = xan_lin_sub(xan_lin_var(mv), xan_lin_var_c(vo, c));
                    if (side == 1) {
                        eq_lin
                    } else {
                        xan_lin_neg(eq_lin)
                    }
                } else {
                    None
                }
            }
        }
    }
}

/// Kernel mul-sq step: a square term x*x of an integer x yields -mv <= 0 (nil rejects).
pub fn xan_k_cg_mul_sq(st: Val, terms: Val) -> Val {
    let mv = nth(1, st);
    if (!(numberp(mv) && terms.contains_key(mv))) {
        None
    } else {
        let td = terms.get(mv);
        if (al_eq(al_at(td, 0), sym("mul")) &&
            (al_at(td, 1) == al_at(td, 2)) &&
            al_truthy(&(xan_term_is_int_p(al_at(td, 1), terms)))) {
            xan_lin_var_c(mv, -1)
        } else {
            None
        }
    }
}

/// Kernel fdiv-c step: one side (w = 1 or 2) of the floor-division-by-constant bracket for qv = floor(va / d).
pub fn xan_k_cg_fdiv_c(st: Val, terms: Val) -> Val {
    let qv = nth(1, st);
    let w = nth(2, st);
    if (!(numberp(qv) && terms.contains_key(qv) && numberp(w) && ((w == 1) || (w == 2)))) {
        None
    } else {
        let td = terms.get(qv);
        if (!(al_eq(al_at(td, 0), sym("fdiv-c")))) {
            None
        } else {
            let va = al_at(td, 1);
            let d = al_at(td, 2);
            if ((!(al_truthy(&(xan_term_is_int_p(va, terms))))) || (!numberp(d)) || (d == 0)) {
                None
            } else if (d > 0) {
                if (w == 1) {
                    xan_lin_sub(xan_lin_var_c(qv, d), xan_lin_var(va))
                } else {
                    xan_lin_add(xan_lin_sub(xan_lin_var(va), xan_lin_var_c(qv, d)), xan_lin_const((1 - d)))
                }
            } else if (w == 1) {
                xan_lin_sub(xan_lin_var(va), xan_lin_var_c(qv, d))
            } else {
                xan_lin_add(xan_lin_sub(xan_lin_var_c(qv, d), xan_lin_var(va)), xan_lin_const((d + 1)))
            }
        }
    }
}

/// Kernel fmod-c step: one of the four (w = 1..4) floor-mod-by-constant facts linking rv, qv = floor(va / d) and va.
pub fn xan_k_cg_fmod_c(st: Val, terms: Val) -> Val {
    let rv = nth(1, st);
    let qv = nth(2, st);
    let w = nth(3, st);
    if (!(numberp(rv) &&
        numberp(qv) &&
        terms.contains_key(rv) &&
        terms.contains_key(qv) &&
        numberp(w) &&
        (w >= 1) &&
        (w <= 4))) {
        None
    } else {
        let tr = terms.get(rv);
        let tq = terms.get(qv);
        if (!(al_eq(al_at(tr, 0), sym("fmod-c")) &&
            al_eq(al_at(tq, 0), sym("fdiv-c")) &&
            (al_at(tr, 1) == al_at(tq, 1)) &&
            al_truthy(&(xan_term_is_int_p(al_at(tr, 1), terms))) &&
            numberp(al_at(tr, 2)) &&
            numberp(al_at(tq, 2)) &&
            (al_at(tr, 2) == al_at(tq, 2)) &&
            (!(al_at(tr, 2) == 0)))) {
            None
        } else {
            let va = al_at(tr, 1);
            let d = al_at(tr, 2);
            if (w == 1) {
                xan_lin_add(xan_lin_diff(rv, va), xan_lin_var_c(qv, d))
            } else if (w == 2) {
                xan_lin_sub(xan_lin_diff(va, rv), xan_lin_var_c(qv, d))
            } else if (w == 3) {
                if (d > 0) {
                    xan_lin_var_c(rv, -1)
                } else {
                    xan_lin_var(rv)
                }
            } else {
                if (d > 0) {
                    xan_lin_add(xan_lin_var(rv), xan_lin_const((1 - d)))
                } else {
                    xan_lin_add(xan_lin_var_c(rv, -1), xan_lin_const((d + 1)))
                }
            }
        }
    }
}

/// Kernel fdiv-var step: (fdiv-var qv rv pv idx-sign which) floor division by a sign-bounded variable divisor.
pub fn xan_k_cg_fdiv_var(st: Val, bank: Val, bank_n: Val, terms: Val) -> Val {
    let qv = nth(1, st);
    let rv = nth(2, st);
    let pv = nth(3, st);
    let isign = nth(4, st);
    let w = nth(5, st);
    if (!(numberp(qv) &&
        numberp(rv) &&
        numberp(pv) &&
        terms.contains_key(qv) &&
        terms.contains_key(rv) &&
        terms.contains_key(pv) &&
        numberp(isign) &&
        (isign >= 0) &&
        (isign < bank_n) &&
        numberp(w) &&
        (w >= 1) &&
        (w <= 4))) {
        None
    } else {
        let tq = terms.get(qv);
        let tr = terms.get(rv);
        let tp = terms.get(pv);
        if (!(al_eq(al_at(tq, 0), sym("fdiv")) &&
            al_eq(al_at(tr, 0), sym("fmod")) &&
            al_eq(al_at(tp, 0), sym("mul")) &&
            (al_at(tq, 1) == al_at(tr, 1)) &&
            (al_at(tq, 2) == al_at(tr, 2)) &&
            (al_at(tp, 1) == qv) &&
            (al_at(tp, 2) == al_at(tq, 2)) &&
            al_truthy(&(xan_term_is_int_p(al_at(tq, 1), terms))) &&
            al_truthy(&(xan_term_is_int_p(al_at(tq, 2), terms))))) {
            None
        } else {
            let va = al_at(tq, 1);
            let vd = al_at(tq, 2);
            let sb = xan_k_extract_unit_bound(bank.get(isign), vd);
            let is_pos = ((!sb.is_none()) && ((head(sb) == -1) && (tail(sb) >= 1)));
            let is_neg = ((!sb.is_none()) && ((head(sb) == 1) && (tail(sb) >= 1)));
            if (!(al_truthy(&(is_pos)) || al_truthy(&(is_neg)))) {
                None
            } else if (w == 1) {
                xan_lin_sub(xan_lin_add(xan_lin_var(pv), xan_lin_var(rv)), xan_lin_var(va))
            } else if (w == 2) {
                xan_lin_sub(xan_lin_var(va), xan_lin_add(xan_lin_var(pv), xan_lin_var(rv)))
            } else if (w == 3) {
                if al_truthy(&(is_pos)) {
                    xan_lin_var_c(rv, -1)
                } else {
                    xan_lin_var(rv)
                }
            } else {
                if al_truthy(&(is_pos)) {
                    xan_lin_lt(rv, vd)
                } else {
                    xan_lin_lt(vd, rv)
                }
            }
        }
    }
}

/// Kernel poly-eq / teq-le steps: an equality v1 = v2 justified by polynomial definitions or a term-equality proof.
pub fn xan_k_cg_eq_step(st: Val, tag: Val, bank: Val, bank_n: Val, hyps_le: Val, hyps_teq: Val, terms: Val, depth: Val) -> Val {
    let v1 = nth(1, st);
    let v2 = nth(2, st);
    let pf = nth(3, st);
    let side = nth(4, st);
    if (numberp(side) &&
        ((side == 1) || (side == -1)) &&
        al_truthy(&(if al_eq(tag, sym("poly-eq")) {
            if al_truthy(&(xan_proper_list_p(pf))) {
                xan_k_check_poly_def_eq(bank, bank_n, terms, v1, v2, pf)
            } else {
                None
            }
        } else {
            if al_truthy(&(xan_term_is_int_p(v1, terms))) {
                if al_truthy(&(xan_term_is_int_p(v2, terms))) {
                    xan_k_check_teq(hyps_le, hyps_teq, terms, pf, v1, v2, al_wrap((depth + 1)))
                } else {
                    None
                }
            } else {
                None
            }
        }))) {
        if (side == 1) {
            xan_lin_diff(v1, v2)
        } else {
            xan_lin_diff(v2, v1)
        }
    } else {
        None
    }
}

/// Derive the linear fact of one certificate step against the current bank, or nil when the kernel rejects it.
pub fn xan_k_cg_step(st: Val, bank: Val, bank_n: Val, hyps_le: Val, hyps_teq: Val, terms: Val, depth: Val) -> Val {
    let tag = (if (pairp(st) && al_truthy(&(xan_proper_list_p(st)))) { head(st) } else { None });
    let n = (if (pairp(st) && al_truthy(&(xan_proper_list_p(st)))) { xan_proper_list_len(st) } else { 0 });
    if (al_eq(tag, sym("comb")) &&
        (n == 2) &&
        pairp(head(tail(st))) &&
        al_truthy(&(xan_proper_list_p(head(tail(st)))))) {
        let cr = xan_k_eval_comb(head(tail(st)), bank, bank_n, xan_lin_const(0));
        if head(cr).is_none() {
            None
        } else {
            tail(cr)
        }
    } else if (al_eq(tag, sym("div")) && (n == 3)) {
        let idx = nth(1, st);
        let d = nth(2, st);
        if (!(numberp(idx) && numberp(d) && (idx >= 0) && (idx < bank_n) && (d > 0))) {
            None
        } else {
            xan_lin_cg_div(bank.get(idx), d)
        }
    } else if (al_eq(tag, sym("mccormick")) && (n == 4)) {
        xan_k_cg_mccormick(st, bank, bank_n, terms)
    } else if (al_eq(tag, sym("mul-const")) && (n == 6)) {
        xan_k_cg_mul_const(st, bank, bank_n, terms)
    } else if (al_eq(tag, sym("mul-sq")) && (n == 2)) {
        xan_k_cg_mul_sq(st, terms)
    } else if (al_eq(tag, sym("fdiv-c")) && (n == 3)) {
        xan_k_cg_fdiv_c(st, terms)
    } else if (al_eq(tag, sym("fmod-c")) && (n == 4)) {
        xan_k_cg_fmod_c(st, terms)
    } else if (al_eq(tag, sym("fdiv-var")) && (n == 6)) {
        xan_k_cg_fdiv_var(st, bank, bank_n, terms)
    } else if ((al_eq(tag, sym("poly-eq")) || al_eq(tag, sym("teq-le"))) && (n == 5)) {
        xan_k_cg_eq_step(st, tag, bank, bank_n, hyps_le, hyps_teq, terms, depth)
    } else {
        None
    }
}

/// Zero-trust kernel step replayer verifying comb, div, mccormick, mul-const, mul-sq, fdiv/fmod, poly-eq, and teq-le deductions.
pub fn xan_k_replay_cg(steps: Val, bank: Val, bank_n: Val, hyps_le: Val, hyps_teq: Val, terms: Val, depth: Val) -> Val {
    if steps.is_none() {
        cons(true, cons(bank_n, bank))
    } else if (!pairp(steps)) {
        cons(None, None)
    } else {
        let res = xan_k_cg_step(head(steps), bank, bank_n, hyps_le, hyps_teq, terms, depth);
        if res.is_none() {
            cons(None, None)
        } else {
            xan_k_replay_cg(tail(steps), map_put(bank, bank_n, res), al_wrap((bank_n + 1)), hyps_le, hyps_teq, terms, depth)
        }
    }
}

/// Index the immutable hypothesis list directly for the sparse, no-derivation proof path.
// local
fn xan_k_hyp_at(hyps: Vec<Val>, idx: i64) -> Val {
    if hyps.is_none() {
        None
    } else if (idx == 0) {
        head(hyps)
    } else {
        xan_k_hyp_at(tail(hyps), al_wrap((idx - 1)))
    }
}

/// Replay a single combination using the same positive integral weights and exact linear arithmetic as the bank.
// local
fn xan_k_comb_hyps(weights: Vec<Val>, hyps: Vec<Val>, n: i64, acc: Val) -> (bool, Val) {
    if weights.is_none() {
        cons(true, acc)
    } else {
        let p = head(weights);
        if (!(pairp(p) &&
            numberp(head(p)) &&
            numberp(tail(p)) &&
            (head(p) >= 0) &&
            (head(p) < n) &&
            (tail(p) > 0))) {
            cons(None, None)
        } else {
            let scaled = xan_lin_scale(xan_k_hyp_at(hyps, head(p)), tail(p));
            xan_k_comb_hyps(tail(weights), hyps, n, xan_lin_add(acc, scaled))
        }
    }
}

/// Main Zero-Trust Proof Kernel Entrypoint
pub fn xan_k_check_refutation(hyps_le: Val, hyps_teq: Val, hyps_tne: Val, terms: Val, cert: Val, depth: Val) -> Val {
    if ((depth > 64) || (!pairp(cert)) || (!al_truthy(&(xan_proper_list_p(cert))))) {
        None
    } else {
        let tag = head(cert);
        if (al_eq(tag, sym("cg")) && (xan_proper_list_len(cert) == 3)) {
            let steps = nth(1, cert);
            let cidx = nth(2, cert);
            if (!(numberp(cidx) && (cidx >= 0) && al_truthy(&(xan_proper_list_p(steps))))) {
                None
            } else if steps.is_none() {
                if (cidx < xan_proper_list_len(hyps_le)) {
                    xan_lin_is_contra_p(xan_k_hyp_at(hyps_le, cidx))
                } else {
                    None
                }
            } else if (tail(steps).is_none() &&
                pairp(head(steps)) &&
                al_eq(caar(steps), sym("comb")) &&
                (xan_proper_list_len(head(steps)) == 2) &&
                (cidx == xan_proper_list_len(hyps_le))) {
                let weights = head(tail(head(steps)));
                if pairp(weights) {
                    if al_truthy(&(xan_proper_list_p(weights))) {
                        {
                            let r = xan_k_comb_hyps(weights, hyps_le, cidx, xan_lin_const(0));
                            (if al_truthy(&(head(r))) { xan_lin_is_contra_p(tail(r)) } else { None })
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                let loaded = xan_k_load_bank(hyps_le, 0, HashMap::new());
                let rr = xan_k_replay_cg(steps, tail(loaded), head(loaded), hyps_le, hyps_teq, terms, depth);
                if al_truthy(&(head(rr))) {
                    (if (cidx < head(tail(rr))) { xan_lin_is_contra_p(tail(tail(rr)).get(cidx)) } else { None })
                } else {
                    None
                }
            }
        } else if (al_eq(tag, sym("split")) && (xan_proper_list_len(cert) == 5)) {
            let lexpr = nth(1, cert);
            let k = nth(2, cert);
            let lcert = nth(3, cert);
            let rcert = nth(4, cert);
            if (!(al_truthy(&(xan_lin_valid_p(lexpr, terms))) && numberp(k))) {
                None
            } else {
                let left_le = xan_lin_add(lexpr, xan_lin_const((0 - k)));
                let right_le = xan_lin_add(xan_lin_neg(lexpr), xan_lin_const((k + 1)));
                if al_truthy(&(xan_k_check_refutation(cons(left_le, hyps_le), hyps_teq, hyps_tne, terms, lcert, al_wrap((depth + 1))))) {
                    xan_k_check_refutation(cons(right_le, hyps_le), hyps_teq, hyps_tne, terms, rcert, al_wrap((depth + 1)))
                } else {
                    None
                }
            }
        } else if (al_eq(tag, sym("teq-contra")) && (xan_proper_list_len(cert) == 4)) {
            let t1 = nth(1, cert);
            let t2 = nth(2, cert);
            let epf = nth(3, cert);
            if numberp(t1) {
                if numberp(t2) {
                    if al_truthy(&(xan_pair_mem_sym_p(hyps_tne, t1, t2))) {
                        xan_k_check_teq(hyps_le, hyps_teq, terms, epf, t1, t2, al_wrap((depth + 1)))
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else if (al_eq(tag, sym("ctor-disjoint")) && (xan_proper_list_len(cert) == 4)) {
            let t1 = nth(1, cert);
            let t2 = nth(2, cert);
            let epf = nth(3, cert);
            if numberp(t1) {
                if numberp(t2) {
                    if al_truthy(&(xan_terms_disjoint_p(t1, t2, terms))) {
                        xan_k_check_teq(hyps_le, hyps_teq, terms, epf, t1, t2, al_wrap((depth + 1)))
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Append a directed equality-proof edge to one node's adjacency list in the CC proof graph.
pub fn xan_s_adj_add_one(adj: Val, a: Val, b: Val, pf: Val) -> Val {
    map_put(adj, a, cons(cons(b, pf), adj.get(a)))
}

/// Insert a bidirectional equality proof edge (forward and sym) into the CC proof graph.
pub fn xan_s_adj_add(adj: Val, a: Val, b: Val, pf: Val) -> Val {
    if (a == b) {
        adj
    } else {
        xan_s_adj_add_one(xan_s_adj_add_one(adj, a, b, pf), b, a, vec![sym("sym"), pf])
    }
}

/// Seed the congruence-closure proof graph with all path term-equality hypotheses.
pub fn xan_s_cc_init_hyps(hyps_teq: Val, adj: Val) -> Val {
    if hyps_teq.is_none() {
        adj
    } else {
        let p = head(hyps_teq);
        xan_s_cc_init_hyps(tail(hyps_teq), xan_s_adj_add(adj, head(p), tail(p), vec![sym("hyp")]))
    }
}

/// O(1) amortized two-stack BFS shortest path from src to dst in adj -> proof or nil
pub fn xan_s_cc_bfs_step(edges: Val, cur: i64, pf: Val, qfront: Val, qback: Val, dst: i64, adj: Val, visited: XanIntuset) -> Val {
    if (!edges.is_none()) {
        let e = head(edges);
        let nxt = head(e);
        let epf = tail(e);
        if visited.contains_key(nxt) {
            xan_s_cc_bfs_step(tail(edges), cur, pf, qfront, qback, dst, adj, visited)
        } else {
            let npf = (if al_eq(head(pf), sym("refl")) { epf } else { vec![sym("trans"), cur, pf, epf] });
            if (nxt == dst) {
                npf
            } else {
                xan_s_cc_bfs_step(tail(edges), cur, pf, qfront, cons(cons(nxt, npf), qback), dst, adj, map_put(visited, nxt, true))
            }
        }
    } else if (!qfront.is_none()) {
        let item = head(qfront);
        let ncur = head(item);
        let npf = tail(item);
        if (ncur == dst) {
            npf
        } else {
            xan_s_cc_bfs_step(adj.get(ncur), ncur, npf, tail(qfront), qback, dst, adj, visited)
        }
    } else if (!qback.is_none()) {
        let nf = reverse(qback);
        let item = head(nf);
        let ncur = head(item);
        let npf = tail(item);
        if (ncur == dst) {
            npf
        } else {
            xan_s_cc_bfs_step(adj.get(ncur), ncur, npf, tail(nf), None, dst, adj, visited)
        }
    } else {
        None
    }
}

/// Query the CC proof graph for a shortest certified term-equality proof between two term IDs.
pub fn xan_s_cc_find_proof(adj: Val, src: Val, dst: Val) -> Val {
    if (src == dst) {
        vec![sym("refl"), src]
    } else if ((adj.len() == 0) || adj.get(src).is_none() || adj.get(dst).is_none()) {
        None
    } else {
        let v0: XanIntuset = map_put(HashMap::new(), src, true);
        xan_s_cc_bfs_step(adj.get(src), src, vec![sym("refl"), src], None, None, dst, adj, v0)
    }
}

/// Add struct-proj edges directly from terms table
pub fn xan_s_cc_add_struct_projs(tids: Val, terms: Val, adj: Val) -> Val {
    if tids.is_none() {
        adj
    } else {
        let tid = head(tids);
        let td = terms.get(tid);
        if (al_eq(al_at(td, 0), sym("app")) &&
            pairp(al_at(td, 1)) &&
            al_eq(head(al_at(td, 1)), sym("sget")) &&
            (xan_proper_list_len(al_at(td, 2)) == 1)) {
            let op = tail(al_at(td, 1));
            let sn = head(op);
            let fi = tail(op);
            let arg = head(al_at(td, 2));
            if terms.contains_key(arg) {
                let da = terms.get(arg);
                if (al_eq(al_at(da, 0), sym("app")) &&
                    pairp(al_at(da, 1)) &&
                    al_eq(head(al_at(da, 1)), sym("smake")) &&
                    al_eq(tail(al_at(da, 1)), sn) &&
                    (fi < xan_proper_list_len(al_at(da, 2)))) {
                    xan_s_cc_add_struct_projs(tail(tids), terms, xan_s_adj_add(adj, tid, nth(fi, al_at(da, 2)), vec![sym("struct-proj"), fi]))
                } else {
                    xan_s_cc_add_struct_projs(tail(tids), terms, adj)
                }
            } else {
                xan_s_cc_add_struct_projs(tail(tids), terms, adj)
            }
        } else {
            xan_s_cc_add_struct_projs(tail(tids), terms, adj)
        }
    }
}

/// Group app terms by (op . kind), preserving deterministic first-seen tid order (never merging distinct kinds).
pub fn xan_s_cc_group_apps_loop(tids: Val, terms: Val, acc: Val, op_order: Val) -> Val {
    if tids.is_none() {
        cons(acc, op_order)
    } else {
        let tid = head(tids);
        let td = terms.get(tid);
        if al_eq(al_at(td, 0), sym("app")) {
            let key = cons(al_at(td, 1), al_at(td, 3));
            let old = acc.get(key);
            let ord1 = (if old.is_none() { cons(key, op_order) } else { op_order });
            xan_s_cc_group_apps_loop(tail(tids), terms, map_put(acc, key, cons(tid, old)), ord1)
        } else {
            xan_s_cc_group_apps_loop(tail(tids), terms, acc, op_order)
        }
    }
}

/// Keep only operator buckets with at least two application terms since singleton buckets can never form a congruence pair.
pub fn xan_s_cc_multi_buckets(ks: Val, opmap: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let b = opmap.get(head(ks));
        if (pairp(b) && pairp(tail(b))) {
            xan_s_cc_multi_buckets(tail(ks), opmap, cons(reverse(b), acc))
        } else {
            xan_s_cc_multi_buckets(tail(ks), opmap, acc)
        }
    }
}

/// Group application term IDs by operator symbol and discard singletons to accelerate congruence-closure pair scanning.
pub fn xan_s_cc_build_buckets(tids: Val, terms: Val) -> Val {
    let gr = xan_s_cc_group_apps_loop(tids, terms, HashMap::new(), None);
    xan_s_cc_multi_buckets(tail(gr), head(gr), None)
}

/// Congruence closure step over app terms
/// Collect CC equality proofs for every corresponding pair of arguments to derive a 'congr edge.
pub fn xan_s_cc_args_proofs(a1: Val, a2: Val, adj: Val, acc: Val) -> Val {
    if (a1.is_none() && a2.is_none()) {
        cons(true, reverse(acc))
    } else if (a1.is_none() || a2.is_none()) {
        cons(None, None)
    } else {
        let p = xan_s_cc_find_proof(adj, head(a1), head(a2));
        if p.is_none() {
            cons(None, None)
        } else {
            xan_s_cc_args_proofs(tail(a1), tail(a2), adj, cons(p, acc))
        }
    }
}

/// Propagate ADT constructor injectivity by adding 'ctor-inj proof edges between fields of equal constructor terms.
pub fn xan_s_cc_inj_fields(c1: Val, c2: Val, a1: Val, a2: Val, idx: Val, eq_c: Val, adj: Val, changed: Val) -> Val {
    if (a1.is_none() || a2.is_none()) {
        cons(adj, changed)
    } else {
        let u1 = head(a1);
        let u2 = head(a2);
        if (xan_s_cc_find_proof(adj, u1, u2)).is_none() {
            xan_s_cc_inj_fields(c1, c2, tail(a1), tail(a2), al_wrap((idx + 1)), eq_c, xan_s_adj_add(adj, u1, u2, vec![sym("ctor-inj"), c1, c2, idx, eq_c]), true)
        } else {
            xan_s_cc_inj_fields(c1, c2, tail(a1), tail(a2), al_wrap((idx + 1)), eq_c, adj, changed)
        }
    }
}

/// Check one pair of matching-operator app terms for constructor injectivity or congruence closure.
pub fn xan_s_cc_pair_step(id1: Val, d1: Val, rest: Val, terms: Val, adj: Val, changed: Val) -> Val {
    if rest.is_none() {
        cons(adj, changed)
    } else {
        let id2 = head(rest);
        let d2 = terms.get(id2);
        let existing = xan_s_cc_find_proof(adj, id1, id2);
        if (!existing.is_none()) {
            if (pairp(al_at(d1, 1)) && al_eq(head(al_at(d1, 1)), sym("ctor"))) {
                let ir = xan_s_cc_inj_fields(id1, id2, al_at(d1, 2), al_at(d2, 2), 0, existing, adj, changed);
                xan_s_cc_pair_step(id1, d1, tail(rest), terms, head(ir), tail(ir))
            } else {
                xan_s_cc_pair_step(id1, d1, tail(rest), terms, adj, changed)
            }
        } else {
            let ar = xan_s_cc_args_proofs(al_at(d1, 2), al_at(d2, 2), adj, None);
            if al_truthy(&(head(ar))) {
                xan_s_cc_pair_step(id1, d1, tail(rest), terms, xan_s_adj_add(adj, id1, id2, vec![sym("congr"), tail(ar)]), true)
            } else {
                xan_s_cc_pair_step(id1, d1, tail(rest), terms, adj, changed)
            }
        }
    }
}

/// Run one pairwise congruence-discovery pass over a single operator bucket, adding newly justified equality edges to `adj`.
pub fn xan_s_cc_round_bucket(tids: Val, terms: Val, adj: Val, changed: Val) -> Val {
    if (tids.is_none() || tail(tids).is_none()) {
        cons(adj, changed)
    } else {
        let id1 = head(tids);
        let d1 = terms.get(id1);
        let pr = xan_s_cc_pair_step(id1, d1, tail(tids), terms, adj, changed);
        xan_s_cc_round_bucket(tail(tids), terms, head(pr), tail(pr))
    }
}

/// Execute one congruence-closure round across all multi-term operator buckets and report whether any equality was added.
pub fn xan_s_cc_round_buckets(buckets: Val, terms: Val, adj: Val, changed: Val) -> Val {
    if buckets.is_none() {
        cons(adj, changed)
    } else {
        let br = xan_s_cc_round_bucket(head(buckets), terms, adj, changed);
        xan_s_cc_round_buckets(tail(buckets), terms, head(br), tail(br))
    }
}

/// Repeat bucketed congruence-closure rounds up to `rounds` iterations until a fixed point is reached.
pub fn xan_s_cc_saturate_buckets(buckets: Val, terms: Val, adj: Val, rounds: Val) -> Val {
    if (buckets.is_none() || (rounds <= 0)) {
        adj
    } else {
        let r = xan_s_cc_round_buckets(buckets, terms, adj, None);
        if tail(r).is_none() {
            head(r)
        } else {
            xan_s_cc_saturate_buckets(buckets, terms, head(r), al_wrap((rounds - 1)))
        }
    }
}

/// Scan disequality hypotheses for any pair proved equal in CC, emitting a 'teq-contra certificate.
pub fn xan_s_cc_check_tne(hyps_tne: Val, adj: Val) -> Val {
    if hyps_tne.is_none() {
        None
    } else {
        let p = head(hyps_tne);
        let pf = xan_s_cc_find_proof(adj, head(p), tail(p));
        if (!pf.is_none()) {
            vec![sym("teq-contra"), head(p), tail(p), pf]
        } else {
            xan_s_cc_check_tne(tail(hyps_tne), adj)
        }
    }
}

/// Search for a CC equality proof between one term and any later semantically disjoint term.
pub fn xan_s_cc_check_disjoint_inner(id1: Val, rest: Val, terms: Val, adj: Val) -> Val {
    if rest.is_none() {
        None
    } else {
        let id2 = head(rest);
        if al_truthy(&(xan_terms_disjoint_p(id1, id2, terms))) {
            let pf = xan_s_cc_find_proof(adj, id1, id2);
            if (!pf.is_none()) {
                vec![sym("ctor-disjoint"), id1, id2, pf]
            } else {
                xan_s_cc_check_disjoint_inner(id1, tail(rest), terms, adj)
            }
        } else {
            xan_s_cc_check_disjoint_inner(id1, tail(rest), terms, adj)
        }
    }
}

/// Check all pairs in a term list for disjoint-constructor/constant conflicts connected in the congruence graph.
pub fn xan_s_cc_check_disjoint_list(tids: Val, terms: Val, adj: Val) -> Val {
    if (tids.is_none() || tail(tids).is_none()) {
        None
    } else {
        let r = xan_s_cc_check_disjoint_inner(head(tids), tail(tids), terms, adj);
        if (!r.is_none()) {
            r
        } else {
            xan_s_cc_check_disjoint_list(tail(tids), terms, adj)
        }
    }
}

/// Scan all term pairs for a CC equality between distinct constructors/literals, emitting 'ctor-disjoint.
pub fn xan_s_cc_check_disjoint(tids: Val, terms: Val, adj: Val) -> Val {
    if (adj.len() == 0) {
        None
    } else {
        xan_s_cc_check_disjoint_list(map_keys(adj), terms, adj)
    }
}

/// Collect connected int pairs from CC to bridge into LIA
pub fn xan_s_cc_collect_int_eqs_inner(id1: Val, rest: Val, terms: Val, adj: Val, acc: Val) -> Val {
    if rest.is_none() {
        acc
    } else {
        let id2 = head(rest);
        if al_truthy(&(xan_term_is_int_p(id2, terms))) {
            let pf = xan_s_cc_find_proof(adj, id1, id2);
            if (!pf.is_none()) {
                xan_s_cc_collect_int_eqs_inner(id1, tail(rest), terms, adj, cons(vec![id1, id2, pf], acc))
            } else {
                xan_s_cc_collect_int_eqs_inner(id1, tail(rest), terms, adj, acc)
            }
        } else {
            xan_s_cc_collect_int_eqs_inner(id1, tail(rest), terms, adj, acc)
        }
    }
}

/// Collect integer-typed term pairs made equal by congruence closure for Nelson-Oppen propagation into the LIA solver.
pub fn xan_s_cc_collect_int_eqs_list(tids: Val, terms: Val, adj: Val, acc: Val) -> Val {
    if (tids.is_none() || tail(tids).is_none()) {
        acc
    } else {
        let id1 = head(tids);
        if al_truthy(&(xan_term_is_int_p(id1, terms))) {
            xan_s_cc_collect_int_eqs_list(tail(tids), terms, adj, xan_s_cc_collect_int_eqs_inner(id1, tail(tids), terms, adj, acc))
        } else {
            xan_s_cc_collect_int_eqs_list(tail(tids), terms, adj, acc)
        }
    }
}

/// Harvest all CC-proved equalities between integer-typed terms to bridge into the LIA solver.
pub fn xan_s_cc_collect_int_eqs(tids: Val, terms: Val, adj: Val, acc: Val) -> Val {
    if (adj.len() == 0) {
        acc
    } else {
        xan_s_cc_collect_int_eqs_list(map_keys(adj), terms, adj, acc)
    }
}

/// Solver state: (vec mixes bank-n steps-rev active step-limit)
/// The solver never reads bank rows back (live rows travel in `active` as (idx . lin), and the kernel rebuilds its
/// own bank from the hypotheses and steps), so only bank-n, the index the next derived row takes, is tracked. Slot 0
/// holds the read-only per-refutation term weight table of xan-s-make-mixes.
/// Append a derived linear inequality and its kernel-checkable proof step at the next CG bank index.
pub fn xan_s_emit_step(st: Val, step: Val, lin: Val) -> Val {
    let mixes = al_at(st, 0);
    let bn = al_at(st, 1);
    let srev = al_at(st, 2);
    let act = al_at(st, 3);
    let lim = al_at(st, 4);
    vec![mixes, al_wrap((bn + 1)), cons(step, srev), cons(cons(bn, lin), act), lim]
}

/// Load inequalities in bank order, or return the first constant contradiction without building its suffix.
// local
fn xan_s_load_hyps(hyps: Vec<Val>, idx: i64, mixes: Vec<i64>, act_rev: Vec<Val>) -> Val {
    if hyps.is_none() {
        cons(None, vec![mixes, idx, None, reverse(act_rev), 6000])
    } else {
        let h = head(hyps);
        if al_truthy(&(xan_lin_is_contra_p(h))) {
            cons(idx, None)
        } else {
            xan_s_load_hyps(tail(hyps), al_wrap((idx + 1)), mixes, cons(cons(idx, h), act_rev))
        }
    }
}

/// Inject CC int equalities into CG bank
pub fn xan_s_inject_cc_eqs(eqs: Val, st: Val) -> Val {
    if eqs.is_none() {
        st
    } else {
        let e = head(eqs);
        let v1 = al_at(e, 0);
        let v2 = al_at(e, 1);
        let pf = al_at(e, 2);
        let st1 = xan_s_emit_step(st, vec![sym("teq-le"), v1, v2, pf, 1], xan_lin_diff(v1, v2));
        let st2 = xan_s_emit_step(st1, vec![sym("teq-le"), v1, v2, pf, -1], xan_lin_diff(v2, v1));
        xan_s_inject_cc_eqs(tail(eqs), st2)
    }
}

/// Inject fdiv-c, fmod-c, mul-sq axioms for terms in terms table
/// Find the matching constant-divisor 'fdiv-c term ID paired with an 'fmod-c remainder term.
pub fn xan_s_find_fdiv_c_pair(tids: Val, terms: Val, va: Val, d: Val) -> Val {
    if tids.is_none() {
        None
    } else {
        let tid = head(tids);
        let td = terms.get(tid);
        if (al_eq(al_at(td, 0), sym("fdiv-c")) && (al_at(td, 1) == va) && (al_at(td, 2) == d)) {
            tid
        } else {
            xan_s_find_fdiv_c_pair(tail(tids), terms, va, d)
        }
    }
}

/// Emit kernel-checkable mul-sq, fdiv-c, and fmod-c defining inequalities for static nonlinear terms.
pub fn xan_s_inject_static_nl(tids: Val, all_tids: Val, terms: Val, st: Val) -> Val {
    if tids.is_none() {
        st
    } else {
        let tid = head(tids);
        let td = terms.get(tid);
        let tag = al_at(td, 0);
        if (al_eq(tag, sym("mul")) && (al_at(td, 1) == al_at(td, 2))) {
            xan_s_inject_static_nl(tail(tids), all_tids, terms, xan_s_emit_step(st, vec![sym("mul-sq"), tid], xan_lin_var_c(tid, -1)))
        } else if al_eq(tag, sym("fdiv-c")) {
            let va = al_at(td, 1);
            let d = al_at(td, 2);
            if (d == 0) {
                xan_s_inject_static_nl(tail(tids), all_tids, terms, st)
            } else {
                let l1 = if (d > 0) {
                    xan_lin_sub(xan_lin_var_c(tid, d), xan_lin_var(va))
                } else {
                    xan_lin_sub(xan_lin_var(va), xan_lin_var_c(tid, d))
                };
                let l2 = if (d > 0) {
                    xan_lin_add(xan_lin_sub(xan_lin_var(va), xan_lin_var_c(tid, d)), xan_lin_const((1 - d)))
                } else {
                    xan_lin_add(xan_lin_sub(xan_lin_var_c(tid, d), xan_lin_var(va)), xan_lin_const((d + 1)))
                };
                let st1 = xan_s_emit_step(st, vec![sym("fdiv-c"), tid, 1], l1);
                let st2 = xan_s_emit_step(st1, vec![sym("fdiv-c"), tid, 2], l2);
                xan_s_inject_static_nl(tail(tids), all_tids, terms, st2)
            }
        } else if al_eq(tag, sym("fmod-c")) {
            let va = al_at(td, 1);
            let d = al_at(td, 2);
            let qv = (if (d == 0) { None } else { xan_s_find_fdiv_c_pair(all_tids, terms, va, d) });
            if qv.is_none() {
                xan_s_inject_static_nl(tail(tids), all_tids, terms, st)
            } else {
                let l1 = xan_lin_add(xan_lin_diff(tid, va), xan_lin_var_c(qv, d));
                let l2 = xan_lin_sub(xan_lin_diff(va, tid), xan_lin_var_c(qv, d));
                let l3 = (if (d > 0) { xan_lin_var_c(tid, -1) } else { xan_lin_var(tid) });
                let l4 = if (d > 0) {
                    xan_lin_add(xan_lin_var(tid), xan_lin_const((1 - d)))
                } else {
                    xan_lin_add(xan_lin_var_c(tid, -1), xan_lin_const((d + 1)))
                };
                let st1 = xan_s_emit_step(st, vec![sym("fmod-c"), tid, qv, 1], l1);
                let st2 = xan_s_emit_step(st1, vec![sym("fmod-c"), tid, qv, 2], l2);
                let st3 = xan_s_emit_step(st2, vec![sym("fmod-c"), tid, qv, 3], l3);
                let st4 = xan_s_emit_step(st3, vec![sym("fmod-c"), tid, qv, 4], l4);
                xan_s_inject_static_nl(tail(tids), all_tids, terms, st4)
            }
        } else {
            xan_s_inject_static_nl(tail(tids), all_tids, terms, st)
        }
    }
}

/// GCD normalize active list & deduplicate/subsume identical coeff vectors (keep max c0)
/// Rows below the watermark `wm` already passed this loop (gcd 1, neither contradiction nor tautology) and rows are
/// immutable, so they are kept as is without recomputing the gcd; every row at or above `wm` is new since that pass.
pub fn xan_s_gcd_norm_loop(act: Val, mixes: Val, bn: Val, srev: Val, out_act: Val, wm: i64) -> Val {
    if act.is_none() {
        vec![None, mixes, bn, srev, reverse(out_act)]
    } else {
        let item = head(act);
        let idx = head(item);
        let lin = tail(item);
        if (idx < wm) {
            xan_s_gcd_norm_loop(tail(act), mixes, bn, srev, cons(item, out_act), wm)
        } else if tail(lin).is_none() {
            if (head(lin) > 0) {
                vec![idx, mixes, bn, srev, out_act]
            } else {
                xan_s_gcd_norm_loop(tail(act), mixes, bn, srev, out_act, wm)
            }
        } else {
            let g = xan_s_coeffs_gcd(tail(lin), 0);
            if (g > 1) {
                let nlin = cons(xan_ceil_div(head(lin), g), xan_lin_div_coeffs(tail(lin), g, None));
                if (!tail(nlin).is_none()) {
                    xan_s_gcd_norm_loop(tail(act), mixes, al_wrap((bn + 1)), cons(vec![sym("div"), idx, g], srev), cons(cons(bn, nlin), out_act), wm)
                } else if (head(nlin) > 0) {
                    vec![bn, mixes, al_wrap((bn + 1)), cons(vec![sym("div"), idx, g], srev), out_act]
                } else {
                    xan_s_gcd_norm_loop(tail(act), mixes, bn, srev, out_act, wm)
                }
            } else {
                xan_s_gcd_norm_loop(tail(act), mixes, bn, srev, cons(item, out_act), wm)
            }
        }
    }
}

/// The exact gcd of a nonempty coefficient list (as xan-lin-coeffs-gcd), stopping at the first unit coefficient or
/// unit partial gcd; g is the gcd so far (0 to start).
// local
fn xan_s_coeffs_gcd(cs: Vec<Val>, g: Val) -> Val {
    if cs.is_none() {
        g
    } else {
        let c = tail(head(cs));
        if (al_eq(c, 1) || al_eq(c, -1)) {
            1
        } else {
            let ac = (if (c < 0) { (0 - c) } else { c });
            let ng = (if (g == 0) { ac } else { (if (ac == 0) { g } else { xan_gcd_loop(g, ac) }) });
            if (ng == 1) {
                1
            } else {
                xan_s_coeffs_gcd(tail(cs), ng)
            }
        }
    }
}

/// Pseudo-random direction-hash weight of a small term ID (xorshift-multiply mix).
// local
fn xan_s_var_mix(v: i64) -> i64 {
    let x1 = al_wrap((al_wrap((v + 40503)) * 1024819115206086677));
    let x2 = (x1 ^ (x1 >> 29));
    let x3 = al_wrap((x2 * 945431628472861957));
    (x3 ^ (x3 >> 31))
}

/// Fill slots v..n-1 of a weight table with xan-s-var-mix.
// local
// !unique: tb: !i64-vec, -> !i64-vec
fn xan_s_fill_mixes(tb: Vec<i64>, v: i64, n: i64) -> Vec<i64> {
    if (v >= n) {
        tb
    } else {
        xan_s_fill_mixes(map_put(tb, v, xan_s_var_mix(v)), al_wrap((v + 1)), n)
    }
}

/// Per-refutation table of the direction-hash weight of every term ID below n (at least one slot). It rides in solver
/// state slot 0, and its length also bounds the term IDs counted in a vector by xan-s-count-signs-fused.
// local
fn xan_s_make_mixes(n: i64) -> Vec<i64> {
    let m = (if (n > 0) { n } else { 1 });
    xan_s_fill_mixes(vec![0; (m) as usize], 0, m)
}

/// Linear direction hash sum(c_i * mix(v_i)) of a coefficient vector in wrapping fixnum arithmetic (mix read from the
/// table for IDs it covers), so the opposite vector hashes to the exact negation. Returns nil unless every term ID and
/// coefficient is an exact integer strictly inside (-2^40, 2^40) (other vectors take the structural path).
// local
fn xan_s_cs_hash(cs: Vec<Val>, mixes: Vec<i64>, h: i64) -> Val {
    if cs.is_none() {
        h
    } else {
        let p = head(cs);
        let v = head(p);
        let c = tail(p);
        if (numberp(v) &&
            numberp(c) &&
            (v > -1099511627776) &&
            (v < 1099511627776) &&
            (c > -1099511627776) &&
            (c < 1099511627776)) {
            xan_s_cs_hash(tail(cs), mixes, al_wrap((h + al_wrap((c * (if ((v >= 0) && (v < mixes.len())) { al_at(mixes, v) } else { xan_s_var_mix(v) }))))))
        } else {
            None
        }
    }
}

/// True when two small-valued coefficient vectors are identical term by term (exact `equal` on hashed vectors).
// local
fn xan_s_cs_eq_p(a: Vec<Val>, b: Vec<Val>) -> bool {
    if a.is_none() {
        b.is_none()
    } else if b.is_none() {
        None
    } else {
        let pa = head(a);
        let pb = head(b);
        if ((head(pa) == head(pb)) && (tail(pa) == tail(pb))) {
            xan_s_cs_eq_p(tail(a), tail(b))
        } else {
            None
        }
    }
}

/// True when small-valued vector b is exactly the negation of a (same term IDs, opposite coefficients).
// local
fn xan_s_cs_neg_p(a: Vec<Val>, b: Vec<Val>) -> bool {
    if a.is_none() {
        b.is_none()
    } else if b.is_none() {
        None
    } else {
        let pa = head(a);
        let pb = head(b);
        if ((head(pa) == head(pb)) && (al_wrap((tail(pa) + tail(pb))) == 0)) {
            xan_s_cs_neg_p(tail(a), tail(b))
        } else {
            None
        }
    }
}

/// Table slot where probing for a vector with direction hash h starts: a final xorshift-multiply avalanche (the linear
/// hash keeps the low-bit patterns of its coefficients) masked to the table size.
// local
fn xan_s_slot(h: i64, mask: i64) -> i64 {
    let x = al_wrap(((h ^ (h >> 31)) * 945431628472861957));
    ((x ^ (x >> 29)) & mask)
}

/// Smallest power of two m >= 2n (from the given start): an open-addressing table that is at most half full.
// local
fn xan_s_table_size(n: i64, m: i64) -> i64 {
    if (m >= al_wrap((2 * n))) {
        m
    } else {
        xan_s_table_size(n, al_wrap((m * 2)))
    }
}

/// One open-addressing pass of the direction dedup. Small vectors live in `tbl` (2^k slots, linear probing), each slot
/// holding 1 + the position in `rows` of the current best row of one exact coefficient vector (0 = empty slot); any
/// other vector keeps its exact structural key in `slow`. A vector and its negation always take the same path. Modes:
/// 0 starts row p, 1 probes from slot s for the opposite vector, 2 probes from slot s for the same vector (s2 is where
/// the same-vector probe starts). `key-order` collects the slot (or structural key) of every distinct vector, newest
/// first.
// local
// !unique: tbl: !i64-vec
fn xan_s_dedup_tbl_loop(act: Vec<Val>, mixes: Vec<i64>, p: i64, tbl: Vec<i64>, rows: Vec<Val>, mask: i64, slow: XanAnyumap, key_order: Vec<Val>, mode: i64, s: i64, s2: i64) -> Val {
    if act.is_none() {
        cons(None, xan_s_dedup_collect(key_order, tbl, rows, slow, None))
    } else if (mode == 0) {
        let item = head(act);
        let lin = tail(item);
        let cs = tail(lin);
        let hh = xan_s_cs_hash(cs, mixes, 0);
        if hh.is_none() {
            let opp = slow.get(xan_lin_neg_coeffs(cs, None));
            if ((!opp.is_none()) && ((head(lin) + head(tail(opp))) > 0)) {
                cons(cons(item, opp), None)
            } else {
                let prev = slow.get(cs);
                if prev.is_none() {
                    xan_s_dedup_tbl_loop(tail(act), mixes, al_wrap((p + 1)), tbl, rows, mask, map_put(slow, cs, item), cons(cs, key_order), 0, 0, 0)
                } else if (head(lin) > head(tail(prev))) {
                    xan_s_dedup_tbl_loop(tail(act), mixes, al_wrap((p + 1)), tbl, rows, mask, map_put(slow, cs, item), key_order, 0, 0, 0)
                } else {
                    xan_s_dedup_tbl_loop(tail(act), mixes, al_wrap((p + 1)), tbl, rows, mask, slow, key_order, 0, 0, 0)
                }
            }
        } else {
            xan_s_dedup_tbl_loop(act, mixes, p, tbl, rows, mask, slow, key_order, 1, xan_s_slot(al_wrap((0 - hh)), mask), xan_s_slot(hh, mask))
        }
    } else if (mode == 1) {
        let v = al_at(tbl, s);
        if (v == 0) {
            xan_s_dedup_tbl_loop(act, mixes, p, tbl, rows, mask, slow, key_order, 2, s2, s2)
        } else {
            let r = al_at(rows, al_wrap((v - 1)));
            let item = head(act);
            if (!(al_truthy(&(xan_s_cs_neg_p(tail(tail(r)), tail(tail(item))))))) {
                xan_s_dedup_tbl_loop(act, mixes, p, tbl, rows, mask, slow, key_order, 1, (al_wrap((s + 1)) & mask), s2)
            } else if ((head(tail(item)) + head(tail(r))) > 0) {
                cons(cons(item, r), None)
            } else {
                xan_s_dedup_tbl_loop(act, mixes, p, tbl, rows, mask, slow, key_order, 2, s2, s2)
            }
        }
    } else {
        let v = al_at(tbl, s);
        if (v == 0) {
            xan_s_dedup_tbl_loop(tail(act), mixes, al_wrap((p + 1)), map_put(tbl, s, al_wrap((p + 1))), rows, mask, slow, cons(s, key_order), 0, 0, 0)
        } else {
            let r = al_at(rows, al_wrap((v - 1)));
            let item = head(act);
            if (!(al_truthy(&(xan_s_cs_eq_p(tail(tail(r)), tail(tail(item))))))) {
                xan_s_dedup_tbl_loop(act, mixes, p, tbl, rows, mask, slow, key_order, 2, (al_wrap((s + 1)) & mask), s2)
            } else if (head(tail(item)) > head(tail(r))) {
                xan_s_dedup_tbl_loop(tail(act), mixes, al_wrap((p + 1)), map_put(tbl, s, al_wrap((p + 1))), rows, mask, slow, key_order, 0, 0, 0)
            } else {
                xan_s_dedup_tbl_loop(tail(act), mixes, al_wrap((p + 1)), tbl, rows, mask, slow, key_order, 0, 0, 0)
            }
        }
    }
}

/// Materialize the deduplicated active inequality list (final best row per vector) in first-occurrence order.
// local
// !unique: tbl: !i64-vec
fn xan_s_dedup_collect(keys: Vec<Val>, tbl: Vec<i64>, rows: Vec<Val>, slow: XanAnyumap, acc: Vec<Val>) -> Vec<Val> {
    if keys.is_none() {
        acc
    } else {
        let k = head(keys);
        let row = (if numberp(k) { al_at(rows, al_wrap((al_at(tbl, k) - 1))) } else { slow.get(k) });
        xan_s_dedup_collect(tail(keys), tbl, rows, slow, cons(row, acc))
    }
}

/// Deduplicate active inequalities sharing the same coefficient vector, keeping only the tightest constant term (the
/// first row on ties) at the vector's first position. Returns (cons nil rows), or (cons (cons row opp) nil) for the
/// first row whose opposite vector's current best makes the constant sum positive.
pub fn xan_s_dedup_active(act: Vec<Val>, mixes: Vec<i64>) -> Val {
    let n = xan_proper_list_len(act);
    if (n == 0) {
        cons(None, None)
    } else {
        let m = xan_s_table_size(n, 8);
        xan_s_dedup_tbl_loop(act, mixes, 0, vec![0; (m) as usize], apply(vec, act), al_wrap((m - 1)), HashMap::new(), None, 0, 0, 0)
    }
}

/// Returns (cons contra-idx-or-nil updated-st); rows of st with bank index below wm are already normalized.
pub fn xan_s_norm_and_dedup(st: Val, wm: i64) -> Val {
    let nr = xan_s_gcd_norm_loop(al_at(st, 3), al_at(st, 0), al_at(st, 1), al_at(st, 2), None, wm);
    if (!((al_at(nr, 0)).is_none())) {
        cons(al_at(nr, 0), vec![al_at(nr, 1), al_at(nr, 2), al_at(nr, 3), None, al_at(st, 4)])
    } else {
        let dr = xan_s_dedup_active(al_at(nr, 4), al_at(st, 0));
        if (!head(dr).is_none()) {
            let pair = head(dr);
            let it1 = head(pair);
            let it2 = tail(pair);
            let bn = al_at(nr, 2);
            let step = vec![sym("comb"), vec![cons(head(it1), 1), cons(head(it2), 1)]];
            cons(bn, vec![al_at(nr, 1), al_wrap((bn + 1)), cons(step, al_at(nr, 3)), None, al_at(st, 4)])
        } else {
            cons(None, vec![al_at(nr, 1), al_at(nr, 2), al_at(nr, 3), tail(dr), al_at(st, 4)])
        }
    }
}

/// Collect tightest unit single-var bounds from active:
/// lo-map: v -> (cons k idx) meaning -v + k <= 0 (v >= k)
/// hi-map: v -> (cons k idx) meaning  v + k <= 0 (v <= -k)
pub fn xan_s_collect_bounds(act: Vec<Val>, lom: XanIntanyumap, him: XanIntanyumap) -> Val {
    if act.is_none() {
        cons(lom, him)
    } else {
        let item = head(act);
        let idx = head(item);
        let lin = tail(item);
        let cs = tail(lin);
        if (pairp(cs) && tail(cs).is_none()) {
            let v = head(head(cs));
            let s = tail(head(cs));
            let k = head(lin);
            if (s == -1) {
                let old = lom.get(v);
                if (old.is_none() || (k > head(old))) {
                    xan_s_collect_bounds(tail(act), map_put(lom, v, cons(k, idx)), him)
                } else {
                    xan_s_collect_bounds(tail(act), lom, him)
                }
            } else if (s == 1) {
                let old = him.get(v);
                if (old.is_none() || (k > head(old))) {
                    xan_s_collect_bounds(tail(act), lom, map_put(him, v, cons(k, idx)))
                } else {
                    xan_s_collect_bounds(tail(act), lom, him)
                }
            } else {
                xan_s_collect_bounds(tail(act), lom, him)
            }
        } else {
            xan_s_collect_bounds(tail(act), lom, him)
        }
    }
}

/// Emit McCormick + mul-const + fdiv-var steps using discovered bounds
/// Emit one McCormick bilinear envelope inequality for a 'mul term from a pair of unit bounds on its factors.
pub fn xan_s_emit_one_mccormick(mv: Val, va: Val, vb: Val, b1: Val, s1: Val, b2: Val, s2: Val, st: Val, done: Val) -> Val {
    if (b1.is_none() || b2.is_none()) {
        cons(st, done)
    } else {
        let i1 = tail(b1);
        let k1 = head(b1);
        let i2 = tail(b2);
        let k2 = head(b2);
        let dk = concat("mc:", mv.to_string(), ":", i1.to_string(), ":", i2.to_string());
        if done.contains_key(dk) {
            cons(st, done)
        } else {
            let l0 = xan_lin_const((0 - (k1 * k2)));
            let l1 = xan_lin_add(l0, xan_lin_var_c(mv, (0 - (s1 * s2))));
            let l2 = xan_lin_add(l1, xan_lin_var_c(va, (0 - (s1 * k2))));
            let l3 = xan_lin_add(l2, xan_lin_var_c(vb, (0 - (s2 * k1))));
            let st1 = xan_s_emit_step(st, vec![sym("mccormick"), mv, i1, i2], l3);
            cons(st1, map_put(done, dk, true))
        }
    }
}

/// Locate the paired 'fmod remainder and 'mul quotient*divisor terms for a variable-divisor 'fdiv term.
pub fn xan_s_find_fmod_and_mul(tids: Val, terms: Val, va: Val, vd: Val, qv: Val) -> Val {
    xan_s_find_fmod_and_mul_loop(tids, terms, va, vd, qv, None, None)
}

/// Scan term descriptors to match 'fmod(a, d) and 'mul(q, d) for a variable floor-division term.
pub fn xan_s_find_fmod_and_mul_loop(tids: Val, terms: Val, va: Val, vd: Val, qv: Val, rv: Val, pv: Val) -> Val {
    if tids.is_none() {
        cons(rv, pv)
    } else {
        let tid = head(tids);
        let td = terms.get(tid);
        let tag = al_at(td, 0);
        let nrv = if (rv.is_none() && al_eq(tag, sym("fmod")) && (al_at(td, 1) == va) && (al_at(td, 2) == vd)) {
            tid
        } else {
            rv
        };
        let npv = if (pv.is_none() && al_eq(tag, sym("mul")) && (al_at(td, 1) == qv) && (al_at(td, 2) == vd)) {
            tid
        } else {
            pv
        };
        xan_s_find_fmod_and_mul_loop(tail(tids), terms, va, vd, qv, nrv, npv)
    }
}

/// Emit mul-const, McCormick bilinear envelopes, and variable-divisor fdiv-var axioms using discovered unit bounds.
pub fn xan_s_enrich_nl(tids: Val, all_tids: Val, terms: Val, lom: Val, him: Val, st: Val, done: Val) -> Val {
    if tids.is_none() {
        cons(st, done)
    } else {
        let tid = head(tids);
        let td = terms.get(tid);
        let tag = al_at(td, 0);
        if al_eq(tag, sym("mul")) {
            let va = al_at(td, 1);
            let vb = al_at(td, 2);
            let loa = lom.get(va);
            let hia = him.get(va);
            let lob = lom.get(vb);
            let hib = him.get(vb);
            let r0 = if ((!loa.is_none()) &&
                    (!hia.is_none()) &&
                    ((head(loa) + head(hia)) == 0) &&
                    (!(done.contains_key(concat("mc0:", tid.to_string()))))) {
                {
                    let c = head(loa);
                    let eq_lin = xan_lin_sub(xan_lin_var(tid), xan_lin_var_c(vb, c));
                    let s1 = xan_s_emit_step(st, vec![sym("mul-const"), tid, 0, tail(hia), tail(loa), 1], eq_lin);
                    let s2 = xan_s_emit_step(s1, vec![sym("mul-const"), tid, 0, tail(hia), tail(loa), -1], xan_lin_neg(eq_lin));
                    cons(s2, map_put(done, concat("mc0:", tid.to_string()), true))
                }
            } else {
                cons(st, done)
            };
            let r1 = if ((!lob.is_none()) &&
                    (!hib.is_none()) &&
                    ((head(lob) + head(hib)) == 0) &&
                    (!(tail(r0).contains_key(concat("mc1:", tid.to_string()))))) {
                {
                    let c = head(lob);
                    let eq_lin = xan_lin_sub(xan_lin_var(tid), xan_lin_var_c(va, c));
                    let s1 = xan_s_emit_step(head(r0), vec![sym("mul-const"), tid, 1, tail(hib), tail(lob), 1], eq_lin);
                    let s2 = xan_s_emit_step(s1, vec![sym("mul-const"), tid, 1, tail(hib), tail(lob), -1], xan_lin_neg(eq_lin));
                    cons(s2, map_put(tail(r0), concat("mc1:", tid.to_string()), true))
                }
            } else {
                r0
            };
            let r2 = xan_s_emit_one_mccormick(tid, va, vb, loa, -1, lob, -1, head(r1), tail(r1));
            let r3 = xan_s_emit_one_mccormick(tid, va, vb, hia, 1, hib, 1, head(r2), tail(r2));
            let r4 = xan_s_emit_one_mccormick(tid, va, vb, loa, -1, hib, 1, head(r3), tail(r3));
            let r5 = xan_s_emit_one_mccormick(tid, va, vb, hia, 1, lob, -1, head(r4), tail(r4));
            xan_s_enrich_nl(tail(tids), all_tids, terms, lom, him, head(r5), tail(r5))
        } else if al_eq(tag, sym("fdiv")) {
            let va = al_at(td, 1);
            let vd = al_at(td, 2);
            let lod = lom.get(vd);
            let hid = him.get(vd);
            let is_pos = ((!lod.is_none()) && (head(lod) >= 1));
            let is_neg = ((!hid.is_none()) && (head(hid) >= 1));
            let dk = concat("fdv:", tid.to_string());
            if ((al_truthy(&(is_pos)) || al_truthy(&(is_neg))) && (!done.contains_key(dk))) {
                let rp = xan_s_find_fmod_and_mul(all_tids, terms, va, vd, tid);
                let rv = head(rp);
                let pv = tail(rp);
                if (rv.is_none() || pv.is_none()) {
                    xan_s_enrich_nl(tail(tids), all_tids, terms, lom, him, st, done)
                } else {
                    let isign = (if al_truthy(&(is_pos)) { tail(lod) } else { tail(hid) });
                    let l1 = xan_lin_sub(xan_lin_add(xan_lin_var(pv), xan_lin_var(rv)), xan_lin_var(va));
                    let l2 = xan_lin_sub(xan_lin_var(va), xan_lin_add(xan_lin_var(pv), xan_lin_var(rv)));
                    let l3 = (if al_truthy(&(is_pos)) { xan_lin_var_c(rv, -1) } else { xan_lin_var(rv) });
                    let l4 = (if al_truthy(&(is_pos)) { xan_lin_lt(rv, vd) } else { xan_lin_lt(vd, rv) });
                    let s1 = xan_s_emit_step(st, vec![sym("fdiv-var"), tid, rv, pv, isign, 1], l1);
                    let s2 = xan_s_emit_step(s1, vec![sym("fdiv-var"), tid, rv, pv, isign, 2], l2);
                    let s3 = xan_s_emit_step(s2, vec![sym("fdiv-var"), tid, rv, pv, isign, 3], l3);
                    let s4 = xan_s_emit_step(s3, vec![sym("fdiv-var"), tid, rv, pv, isign, 4], l4);
                    xan_s_enrich_nl(tail(tids), all_tids, terms, lom, him, s4, map_put(done, dk, true))
                }
            } else {
                xan_s_enrich_nl(tail(tids), all_tids, terms, lom, him, st, done)
            }
        } else {
            xan_s_enrich_nl(tail(tids), all_tids, terms, lom, him, st, done)
        }
    }
}

/// One open-addressing pass of the equality-pair search, keyed exactly like `xan-s-dedup-tbl-loop` (same modes): a row
/// whose opposite vector is stored with the negated constant pairs with it (and is not stored); any other row is stored
/// under its vector, replacing an earlier row with the same vector.
// local
// !unique: tbl: !i64-vec
fn xan_s_eq_tbl_loop(act: Vec<Val>, mixes: Vec<i64>, p: i64, tbl: Vec<i64>, rows: Vec<Val>, mask: i64, slow: XanAnyumap, eqs: Vec<Val>, mode: i64, s: i64, s2: i64) -> Vec<Val> {
    if act.is_none() {
        eqs
    } else if (mode == 0) {
        let it = head(act);
        let lin = tail(it);
        let cs = tail(lin);
        let hh = xan_s_cs_hash(cs, mixes, 0);
        if hh.is_none() {
            let hit = slow.get(xan_lin_neg_coeffs(cs, None));
            if ((!hit.is_none()) && ((head(lin) + head(tail(hit))) == 0)) {
                xan_s_eq_tbl_loop(tail(act), mixes, al_wrap((p + 1)), tbl, rows, mask, slow, cons(cons(it, hit), eqs), 0, 0, 0)
            } else {
                xan_s_eq_tbl_loop(tail(act), mixes, al_wrap((p + 1)), tbl, rows, mask, map_put(slow, cs, it), eqs, 0, 0, 0)
            }
        } else {
            xan_s_eq_tbl_loop(act, mixes, p, tbl, rows, mask, slow, eqs, 1, xan_s_slot(al_wrap((0 - hh)), mask), xan_s_slot(hh, mask))
        }
    } else if (mode == 1) {
        let v = al_at(tbl, s);
        if (v == 0) {
            xan_s_eq_tbl_loop(act, mixes, p, tbl, rows, mask, slow, eqs, 2, s2, s2)
        } else {
            let r = al_at(rows, al_wrap((v - 1)));
            let it = head(act);
            if (!(al_truthy(&(xan_s_cs_neg_p(tail(tail(r)), tail(tail(it))))))) {
                xan_s_eq_tbl_loop(act, mixes, p, tbl, rows, mask, slow, eqs, 1, (al_wrap((s + 1)) & mask), s2)
            } else if ((head(tail(it)) + head(tail(r))) == 0) {
                xan_s_eq_tbl_loop(tail(act), mixes, al_wrap((p + 1)), tbl, rows, mask, slow, cons(cons(it, r), eqs), 0, 0, 0)
            } else {
                xan_s_eq_tbl_loop(act, mixes, p, tbl, rows, mask, slow, eqs, 2, s2, s2)
            }
        }
    } else {
        let v = al_at(tbl, s);
        if ((v == 0) ||
            al_truthy(&(xan_s_cs_eq_p(tail(tail(al_at(rows, al_wrap((v - 1))))), tail(tail(head(act))))))) {
            xan_s_eq_tbl_loop(tail(act), mixes, al_wrap((p + 1)), map_put(tbl, s, al_wrap((p + 1))), rows, mask, slow, eqs, 0, 0, 0)
        } else {
            xan_s_eq_tbl_loop(act, mixes, p, tbl, rows, mask, slow, eqs, 2, (al_wrap((s + 1)) & mask), s2)
        }
    }
}

/// Match normalized inequalities by coefficient direction. Dedup leaves at most one row per direction,
/// so the constant need not be part of the key, but must be compared exactly before returning a pair.
// local
fn xan_s_find_eq_pairs(act: Vec<Val>, mixes: Vec<i64>) -> Vec<Val> {
    let n = xan_proper_list_len(act);
    if (n == 0) {
        None
    } else {
        let m = xan_s_table_size(n, 8);
        xan_s_eq_tbl_loop(act, mixes, 0, vec![0; (m) as usize], apply(vec, act), al_wrap((m - 1)), HashMap::new(), None, 0, 0, 0)
    }
}

/// Iteratively extract acyclic lin-def and mul-def polynomial definitions for the polynomial contradiction shortcut.
pub fn xan_s_build_poly_defs(eq_pairs: Val, mul_tids: Val, terms: Val, pmap: Val, dsteps_rev: Val, rounds: Val) -> Val {
    if (rounds <= 0) {
        cons(pmap, reverse(dsteps_rev))
    } else {
        let r1 = xan_s_poly_def_pass_eqs(eq_pairs, pmap, dsteps_rev, None);
        let r2 = xan_s_poly_def_pass_muls(mul_tids, terms, al_at(r1, 0), al_at(r1, 1), al_at(r1, 2));
        if (al_at(r2, 2)).is_none() {
            cons(al_at(r2, 0), reverse(al_at(r2, 1)))
        } else {
            xan_s_build_poly_defs(eq_pairs, mul_tids, terms, al_at(r2, 0), al_at(r2, 1), al_wrap((rounds - 1)))
        }
    }
}

/// Choose an undefined variable with coefficient +1 or -1 in a linear equality to turn into a lin-def.
pub fn xan_s_find_undef_unit_var(cs: Val, pmap: Val) -> Val {
    xan_s_find_undef_unit_loop(cs, pmap, None)
}

/// Pick the largest-ID undefined unit-coefficient variable in a linear equality.
pub fn xan_s_find_undef_unit_loop(cs: Val, pmap: Val, best: Val) -> Val {
    if cs.is_none() {
        best
    } else {
        let p = head(cs);
        let v = head(p);
        let c = tail(p);
        if (((c == 1) || (c == -1)) && (!pmap.contains_key(v))) {
            if (best.is_none() || (v > head(best))) {
                xan_s_find_undef_unit_loop(tail(cs), pmap, p)
            } else {
                xan_s_find_undef_unit_loop(tail(cs), pmap, best)
            }
        } else {
            xan_s_find_undef_unit_loop(tail(cs), pmap, best)
        }
    }
}

/// Run one pass recording 'lin-def polynomial definitions from discovered linear equalities.
pub fn xan_s_poly_def_pass_eqs(eqs: Val, pmap: Val, dsteps_rev: Val, changed: Val) -> Val {
    if eqs.is_none() {
        vec![pmap, dsteps_rev, changed]
    } else {
        let ep = head(eqs);
        let it1 = head(ep);
        let it2 = tail(ep);
        let l1 = tail(it1);
        let uv = xan_s_find_undef_unit_var(tail(l1), pmap);
        if uv.is_none() {
            xan_s_poly_def_pass_eqs(tail(eqs), pmap, dsteps_rev, changed)
        } else {
            let v = head(uv);
            let c = tail(uv);
            let pos_it = (if (c == 1) { it1 } else { it2 });
            let neg_it = (if (c == 1) { it2 } else { it1 });
            let pl = tail(pos_it);
            let pv = xan_k_poly_of_lin_rhs(v, head(pl), tail(pl), pmap);
            xan_s_poly_def_pass_eqs(tail(eqs), map_put(pmap, v, pv), cons(vec![sym("lin-def"), v, head(pos_it), head(neg_it)], dsteps_rev), true)
        }
    }
}

/// Run one pass recording 'mul-def polynomial definitions for 'mul terms.
pub fn xan_s_poly_def_pass_muls(tids: Val, terms: Val, pmap: Val, dsteps_rev: Val, changed: Val) -> Val {
    if tids.is_none() {
        vec![pmap, dsteps_rev, changed]
    } else {
        let v = head(tids);
        let td = terms.get(v);
        if (al_eq(al_at(td, 0), sym("mul")) && (!pmap.contains_key(v))) {
            let va = al_at(td, 1);
            let vb = al_at(td, 2);
            let pa = al_map_get_or(pmap, va, xan_poly_var(va));
            let pb = al_map_get_or(pmap, vb, xan_poly_var(vb));
            let pv = xan_poly_mul(pa, pb);
            xan_s_poly_def_pass_muls(tail(tids), terms, map_put(pmap, v, pv), cons(vec![sym("mul-def"), v], dsteps_rev), true)
        } else {
            xan_s_poly_def_pass_muls(tail(tids), terms, pmap, dsteps_rev, changed)
        }
    }
}

/// Attempt to refute the active set by finding a strict inequality v1 < v2 whose polynomial normal forms are equal.
pub fn xan_s_try_poly_contra(act: Val, all_tids: Val, terms: Val, st: Val) -> Val {
    let eqs = xan_s_find_eq_pairs(act, al_at(st, 0));
    let pr = xan_s_build_poly_defs(eqs, all_tids, terms, HashMap::new(), None, 12);
    let pmap = head(pr);
    let dsteps = tail(pr);
    xan_s_scan_poly_strict(act, pmap, dsteps, st)
}

/// Scan active strict difference inequalities (v1 - v2 + k <= 0, k > 0) for matching polynomials and emit 'poly-eq.
pub fn xan_s_scan_poly_strict(act: Val, pmap: Val, dsteps: Val, st: Val) -> Val {
    if act.is_none() {
        None
    } else {
        let it = head(act);
        let idx = head(it);
        let lin = tail(it);
        let cs = tail(lin);
        if ((head(lin) > 0) && pairp(cs) && pairp(tail(cs)) && tail(tail(cs)).is_none()) {
            let p1 = head(cs);
            let p2 = head(tail(cs));
            let v1 = head(p1);
            let c1 = tail(p1);
            let v2 = head(p2);
            let c2 = tail(p2);
            if (((c1 + c2) == 0) && ((c1 == 1) || (c1 == -1))) {
                let pv1 = al_map_get_or(pmap, v1, xan_poly_var(v1));
                let pv2 = al_map_get_or(pmap, v2, xan_poly_var(v2));
                if (pv1 == pv2) {
                    let side = (if (c1 == 1) { -1 } else { 1 });
                    let peq_lin = (if (c1 == 1) { xan_lin_diff(v2, v1) } else { xan_lin_diff(v1, v2) });
                    let st1 = xan_s_emit_step(st, vec![sym("poly-eq"), v1, v2, dsteps, side], peq_lin);
                    let peq_idx = al_wrap((al_at(st1, 1) - 1));
                    let c_lin = xan_lin_add(lin, peq_lin);
                    let st2 = xan_s_emit_step(st1, vec![sym("comb"), vec![cons(idx, 1), cons(peq_idx, 1)]], c_lin);
                    let c_idx = al_wrap((al_at(st2, 1) - 1));
                    vec![sym("cg"), reverse(al_at(st2, 2)), c_idx]
                } else {
                    xan_s_scan_poly_strict(tail(act), pmap, dsteps, st)
                }
            } else {
                xan_s_scan_poly_strict(tail(act), pmap, dsteps, st)
            }
        } else {
            xan_s_scan_poly_strict(tail(act), pmap, dsteps, st)
        }
    }
}

/// Collect variables used as operands OR results of mul/fdiv/fmod so unit-eq elim preserves NL structure
pub fn xan_s_collect_nl_vars(tids: Val, terms: Val, m: Val) -> Val {
    if tids.is_none() {
        m
    } else {
        let tid = head(tids);
        let td = terms.get(tid);
        let tag = al_at(td, 0);
        if (al_eq(tag, sym("mul")) || al_eq(tag, sym("fdiv")) || al_eq(tag, sym("fmod"))) {
            xan_s_collect_nl_vars(tail(tids), terms, map_put(map_put(map_put(m, tid, true), al_at(td, 1), true), al_at(td, 2), true))
        } else {
            xan_s_collect_nl_vars(tail(tids), terms, m)
        }
    }
}

/// Unit-coefficient equality substitution pass (prefers largest non-NL unit var)
pub fn xan_s_find_unit_eq(eqs: Val, nl_vars: Val) -> Val {
    if eqs.is_none() {
        None
    } else {
        let ep = head(eqs);
        let it1 = head(ep);
        let it2 = tail(ep);
        let l1 = tail(it1);
        let uv = xan_s_pick_unit_var(tail(l1), nl_vars, None);
        if (!uv.is_none()) {
            vec![head(uv), tail(uv), it1, it2]
        } else {
            xan_s_find_unit_eq(tail(eqs), nl_vars)
        }
    }
}

/// Select the largest-ID non-NL variable with coefficient +/-1 for Gaussian unit-equality elimination.
pub fn xan_s_pick_unit_var(cs: Val, nl_vars: Val, best: Val) -> Val {
    if cs.is_none() {
        best
    } else {
        let p = head(cs);
        if (((tail(p) == 1) || (tail(p) == -1)) && (!nl_vars.contains_key(head(p)))) {
            if (best.is_none() || (head(p) > head(best))) {
                xan_s_pick_unit_var(tail(cs), nl_vars, p)
            } else {
                xan_s_pick_unit_var(tail(cs), nl_vars, best)
            }
        } else {
            xan_s_pick_unit_var(tail(cs), nl_vars, best)
        }
    }
}

/// Substitute a unit equality across all other active inequalities using certified positive-weight 'comb steps.
pub fn xan_s_subst_var_loop(act: Val, v: Val, pos_idx: Val, pos_lin: Val, neg_idx: Val, neg_lin: Val, mixes: Val, bn: Val, srev: Val, out_act: Val) -> Val {
    if act.is_none() {
        vec![None, mixes, bn, srev, reverse(out_act)]
    } else {
        let it = head(act);
        let idx = head(it);
        let lin = tail(it);
        if ((idx == pos_idx) || (idx == neg_idx)) {
            xan_s_subst_var_loop(tail(act), v, pos_idx, pos_lin, neg_idx, neg_lin, mixes, bn, srev, out_act)
        } else {
            let c = xan_lin_coeff(tail(lin), v);
            if (c == 0) {
                xan_s_subst_var_loop(tail(act), v, pos_idx, pos_lin, neg_idx, neg_lin, mixes, bn, srev, cons(it, out_act))
            } else {
                let use_idx = (if (c > 0) { neg_idx } else { pos_idx });
                let use_lin = (if (c > 0) { neg_lin } else { pos_lin });
                let w = xan_abs(c);
                let nlin = xan_s_lin_comb2(lin, 1, use_lin, w);
                let step = vec![sym("comb"), vec![cons(idx, 1), cons(use_idx, w)]];
                if al_truthy(&(xan_lin_is_contra_p(nlin))) {
                    vec![bn, mixes, al_wrap((bn + 1)), cons(step, srev), out_act]
                } else if al_truthy(&(xan_lin_is_taut_p(nlin))) {
                    xan_s_subst_var_loop(tail(act), v, pos_idx, pos_lin, neg_idx, neg_lin, mixes, bn, srev, out_act)
                } else {
                    xan_s_subst_var_loop(tail(act), v, pos_idx, pos_lin, neg_idx, neg_lin, mixes, al_wrap((bn + 1)), cons(step, srev), cons(cons(bn, nlin), out_act))
                }
            }
        }
    }
}

/// Returns (vec contra-idx-or-nil st eq-trace)
pub fn xan_s_elim_unit_eqs(st: Val, nl_vars: Val, eq_trace: Val, max_iters: Val) -> Val {
    if (max_iters <= 0) {
        vec![None, st, eq_trace]
    } else {
        let eqs = xan_s_find_eq_pairs(al_at(st, 3), al_at(st, 0));
        let u = xan_s_find_unit_eq(eqs, nl_vars);
        if u.is_none() {
            vec![None, st, eq_trace]
        } else {
            let v = al_at(u, 0);
            let c = al_at(u, 1);
            let it1 = al_at(u, 2);
            let it2 = al_at(u, 3);
            let pos_it = (if (c == 1) { it1 } else { it2 });
            let neg_it = (if (c == 1) { it2 } else { it1 });
            let sr = xan_s_subst_var_loop(al_at(st, 3), v, head(pos_it), tail(pos_it), head(neg_it), tail(neg_it), al_at(st, 0), al_at(st, 1), al_at(st, 2), None);
            if (!((al_at(sr, 0)).is_none())) {
                vec![al_at(sr, 0), vec![al_at(sr, 1), al_at(sr, 2), al_at(sr, 3), None, al_at(st, 4)], eq_trace]
            } else {
                let st1 = vec![al_at(sr, 1), al_at(sr, 2), al_at(sr, 3), al_at(sr, 4), al_at(st, 4)];
                let nr = xan_s_norm_and_dedup(st1, al_at(st, 1));
                if (!head(nr).is_none()) {
                    vec![head(nr), tail(nr), eq_trace]
                } else {
                    xan_s_elim_unit_eqs(tail(nr), nl_vars, cons(vec![v, vec![pos_it], vec![neg_it]], eq_trace), al_wrap((max_iters - 1)))
                }
            }
        }
    }
}

/// Packed sign counter of one variable: positive count in bits 33 and up, negative count in bits 1..32 (both are
/// below the row count) and a seen bit 0, updated for one coefficient c (a zero coefficient only marks it seen).
// local
fn xan_s_bump_signs(e: i64, c: Val) -> i64 {
    ((if (c > 0) { al_wrap((e + 8589934592)) } else { (if (c < 0) { al_wrap((e + 2)) } else { e }) }) | 1)
}

/// Fourier-Motzkin variable selection (minimum fill-in |pos|*|neg|) with one packed counter per variable, in the
/// !i64-vec `cnt` for term IDs below its length and in the linear !map `big` otherwise; the first sighting of a variable
/// conses it onto vlist.
// !unique: cnt: !i64-vec
pub fn xan_s_count_signs_fused(act: Vec<Val>, cs: Vec<Val>, cnt: Vec<i64>, big: XanIntcntumap, vlist: XanIntlist) -> Val {
    if (!cs.is_none()) {
        let p = head(cs);
        let v = head(p);
        let c = tail(p);
        if ((v >= 0) && (v < cnt.len())) {
            let e = al_at(cnt, v);
            xan_s_count_signs_fused(act, tail(cs), map_put(cnt, v, xan_s_bump_signs(e, c)), big, (if (e == 0) { cons(v, vlist) } else { vlist }))
        } else {
            let e = al_map_get_or(big, v, 0);
            xan_s_count_signs_fused(act, tail(cs), cnt, map_put(big, v, xan_s_bump_signs(e, c)), (if (e == 0) { cons(v, vlist) } else { vlist }))
        }
    } else if (!act.is_none()) {
        xan_s_count_signs_fused(tail(act), tail(tail(head(act))), cnt, big, vlist)
    } else {
        xan_s_pick_best_var(vlist, cnt, big, None, 0)
    }
}

/// Select the next Fourier-Motzkin elimination variable minimizing |pos| * |neg| fill-in (first minimum in vlist).
pub fn xan_s_pick_best_var(vlist: XanIntlist, cnt: Vec<i64>, big: HashMap<i64, i64>, best_v: Val, best_score: Val) -> Val {
    if vlist.is_none() {
        best_v
    } else {
        let v = head(vlist);
        let e = (if ((v >= 0) && (v < cnt.len())) { al_at(cnt, v) } else { al_map_get_or(big, v, 0) });
        let sc = ((e >> 33) * ((e >> 1) & 4294967295));
        if (best_v.is_none() || (sc < best_score)) {
            xan_s_pick_best_var(tail(vlist), cnt, big, v, sc)
        } else {
            xan_s_pick_best_var(tail(vlist), cnt, big, best_v, best_score)
        }
    }
}

/// Partition active inequalities into positive-, negative-, and zero-coefficient buckets for a chosen variable.
pub fn xan_s_part_by_var(act: Val, v: Val, pos: Val, neg: Val, zero: Val) -> Val {
    if act.is_none() {
        vec![reverse(pos), reverse(neg), reverse(zero)]
    } else {
        let it = head(act);
        let c = xan_lin_coeff(tail(tail(it)), v);
        if (c > 0) {
            xan_s_part_by_var(tail(act), v, cons(it, pos), neg, zero)
        } else if (c < 0) {
            xan_s_part_by_var(tail(act), v, pos, cons(it, neg), zero)
        } else {
            xan_s_part_by_var(tail(act), v, pos, neg, cons(it, zero))
        }
    }
}

/// Exact product of a coefficient and a combination weight, keeping the value itself for a unit weight.
// local
fn xan_s_mulw(c: Val, w: Val) -> Val {
    if al_eq(w, 1) {
        c
    } else {
        (c * w)
    }
}

/// Scale the untouched tail of one side of a fused combination exactly like xan-lin-scale: a unit weight shares the
/// tail, any other weight copies it with scaled coefficients, dropping zero products.
// local
fn xan_s_scale_tail(cs: Vec<Val>, w: Val) -> Vec<Val> {
    if al_eq(w, 1) {
        cs
    } else {
        xan_lin_scale_coeffs(cs, w, None)
    }
}

/// Merge two ascending sparse coefficient lists scaled by wa and wb in one pass, cancelling zero sums; the result is
/// the list xan-lin-add returns for the two scaled forms, without building either scaled list.
// local
fn xan_s_merge_scaled(a: Vec<Val>, wa: Val, b: Vec<Val>, wb: Val, acc: Vec<Val>) -> Vec<Val> {
    if a.is_none() {
        xan_rev_append(acc, xan_s_scale_tail(b, wb))
    } else if b.is_none() {
        xan_rev_append(acc, xan_s_scale_tail(a, wa))
    } else {
        let pa = head(a);
        let pb = head(b);
        let va = head(pa);
        let vb = head(pb);
        if (va < vb) {
            if al_eq(wa, 1) {
                xan_s_merge_scaled(tail(a), wa, b, wb, cons(pa, acc))
            } else {
                let x = (tail(pa) * wa);
                xan_s_merge_scaled(tail(a), wa, b, wb, (if (x == 0) { acc } else { cons(cons(va, x), acc) }))
            }
        } else if (va > vb) {
            if al_eq(wb, 1) {
                xan_s_merge_scaled(a, wa, tail(b), wb, cons(pb, acc))
            } else {
                let x = (tail(pb) * wb);
                xan_s_merge_scaled(a, wa, tail(b), wb, (if (x == 0) { acc } else { cons(cons(vb, x), acc) }))
            }
        } else {
            let sc = ((if al_eq(wa, 1) { tail(pa) } else { (tail(pa) * wa) }) + (if al_eq(wb, 1) { tail(pb) } else { (tail(pb) * wb) }));
            xan_s_merge_scaled(tail(a), wa, tail(b), wb, (if (sc == 0) { acc } else { cons(cons(va, sc), acc) }))
        }
    }
}

/// Fused exact combination l1*w1 + l2*w2 of two canonical forms (w1, w2 >= 1), equal to
/// (xan-lin-add (xan-lin-scale l1 w1) (xan-lin-scale l2 w2)).
// local
fn xan_s_lin_comb2(l1: Val, w1: Val, l2: Val, w2: Val) -> Val {
    cons(
        (xan_s_mulw(head(l1), w1) + xan_s_mulw(head(l2), w2)),
        xan_s_merge_scaled(tail(l1), w1, tail(l2), w2, None)
    )
}

/// Pair every negative row with b, the negated (positive) coefficient of the eliminated variable v, once per step.
// local
fn xan_s_neg_weights(negs: Vec<Val>, v: Val, acc: Vec<Val>) -> Vec<Val> {
    if negs.is_none() {
        reverse(acc)
    } else {
        xan_s_neg_weights(tail(negs), v, cons(cons((0 - xan_lin_coeff(tail(tail(head(negs))), v)), head(negs)), acc))
    }
}

/// Eliminate one variable between a single positive inequality (coefficient a > 0) and all negative inequalities
/// (pre-paired with their b > 0 by xan-s-neg-weights) via GCD-scaled 'comb steps.
pub fn xan_s_fm_cross_inner(ip: Val, lp: Val, a: Val, bnegs: Val, mixes: Val, bn: Val, srev: Val, out_act: Val, lim: Val) -> Val {
    if bnegs.is_none() {
        vec![None, mixes, bn, srev, out_act]
    } else if (bn >= lim) {
        vec![sym("budget"), mixes, bn, srev, out_act]
    } else {
        let bnit = head(bnegs);
        let b = head(bnit);
        let nit = tail(bnit);
        let in_ = head(nit);
        let ln = tail(nit);
        let g = xan_gcd_loop(a, b);
        let wp = al_div(b, g);
        let wq = al_div(a, g);
        let nlin = xan_s_lin_comb2(lp, wp, ln, wq);
        let step = vec![sym("comb"), vec![cons(ip, wp), cons(in_, wq)]];
        if (!tail(nlin).is_none()) {
            xan_s_fm_cross_inner(ip, lp, a, tail(bnegs), mixes, al_wrap((bn + 1)), cons(step, srev), cons(cons(bn, nlin), out_act), lim)
        } else if (head(nlin) > 0) {
            vec![bn, mixes, al_wrap((bn + 1)), cons(step, srev), out_act]
        } else {
            xan_s_fm_cross_inner(ip, lp, a, tail(bnegs), mixes, bn, srev, out_act, lim)
        }
    }
}

/// Compute all pairwise Fourier-Motzkin cross-combinations for one variable elimination step within the budget.
pub fn xan_s_fm_cross(pos: Val, bnegs: Val, v: Val, mixes: Val, bn: Val, srev: Val, out_act: Val, lim: Val) -> Val {
    if pos.is_none() {
        vec![None, mixes, bn, srev, out_act]
    } else {
        let pit = head(pos);
        let ip = head(pit);
        let lp = tail(pit);
        let a = xan_lin_coeff(tail(lp), v);
        let ir = xan_s_fm_cross_inner(ip, lp, a, bnegs, mixes, bn, srev, out_act, lim);
        if (!((al_at(ir, 0)).is_none())) {
            ir
        } else {
            xan_s_fm_cross(tail(pos), bnegs, v, al_at(ir, 1), al_at(ir, 2), al_at(ir, 3), al_at(ir, 4), lim)
        }
    }
}

/// FM loop -> (vec status contra-idx-or-nil st trace) where status in 'contra | 'sat | 'budget
pub fn xan_s_fm_loop(st: Val, trace: Val) -> Val {
    let act = al_at(st, 3);
    if act.is_none() {
        vec![sym("sat"), None, st, trace]
    } else if (al_at(st, 1) >= al_at(st, 4)) {
        vec![sym("budget"), None, st, trace]
    } else {
        let v = xan_s_count_signs_fused(act, None, vec![0; ((al_at(st, 0)).len()) as usize], HashMap::new(), None);
        if v.is_none() {
            vec![sym("sat"), None, st, trace]
        } else {
            let pv = xan_s_part_by_var(act, v, None, None, None);
            let pos = al_at(pv, 0);
            let neg = al_at(pv, 1);
            let zero = al_at(pv, 2);
            let ntrace = cons(vec![v, pos, neg], trace);
            if (pos.is_none() || neg.is_none()) {
                xan_s_fm_loop(vec![al_at(st, 0), al_at(st, 1), al_at(st, 2), zero, al_at(st, 4)], ntrace)
            } else if (xan_proper_list_len(zero) > 350) {
                vec![sym("budget"), None, st, trace]
            } else {
                let cr = xan_s_fm_cross(pos, xan_s_neg_weights(neg, v, None), v, al_at(st, 0), al_at(st, 1), al_at(st, 2), zero, al_at(st, 4));
                if al_eq(al_at(cr, 0), sym("budget")) {
                    vec![sym("budget"), None, st, trace]
                } else if (!((al_at(cr, 0)).is_none())) {
                    vec![
                        sym("contra"),
                        al_at(cr, 0),
                        vec![al_at(cr, 1), al_at(cr, 2), al_at(cr, 3), None, al_at(st, 4)],
                        ntrace
                    ]
                } else {
                    let st1 = vec![al_at(cr, 1), al_at(cr, 2), al_at(cr, 3), al_at(cr, 4), al_at(st, 4)];
                    let nr = xan_s_norm_and_dedup(st1, al_at(st, 1));
                    if (!head(nr).is_none()) {
                        vec![sym("contra"), head(nr), tail(nr), ntrace]
                    } else {
                        xan_s_fm_loop(tail(nr), ntrace)
                    }
                }
            }
        }
    }
}

/// Exact Rational Witness Back-Substitution to Detect Integer Gaps for Branch-and-Bound
/// Rational: (cons num den) with den > 0
pub fn xan_rat_le_p(r1: Val, r2: Val) -> Val {
    ((head(r1) * tail(r2)) <= (head(r2) * tail(r1)))
}

/// Return the larger of two exact rational numbers (treating nil as -infinity).
pub fn xan_rat_max(r1: Val, r2: Val) -> Val {
    if r1.is_none() {
        r2
    } else if r2.is_none() {
        r1
    } else if al_truthy(&(xan_rat_le_p(r1, r2))) {
        r2
    } else {
        r1
    }
}

/// Return the smaller of two exact rational numbers (treating nil as +infinity).
pub fn xan_rat_min(r1: Val, r2: Val) -> Val {
    if r1.is_none() {
        r2
    } else if r2.is_none() {
        r1
    } else if al_truthy(&(xan_rat_le_p(r1, r2))) {
        r1
    } else {
        r2
    }
}

/// Evaluate all already-assigned variables in a linear form during exact rational back-substitution.
pub fn xan_eval_other_vars(cs: Val, skip_v: Val, asgn: Val, acc: Val) -> Val {
    if cs.is_none() {
        acc
    } else {
        let p = head(cs);
        let u = head(p);
        let c = tail(p);
        if (u == skip_v) {
            xan_eval_other_vars(tail(cs), skip_v, asgn, acc)
        } else {
            let val = al_map_get_or(asgn, u, 0);
            xan_eval_other_vars(tail(cs), skip_v, asgn, (acc + (c * val)))
        }
    }
}

/// For c*v + rest <= 0 with c > 0 => v <= (-rest)/c
pub fn xan_trace_upper(pos: Val, v: Val, asgn: Val, best: Val) -> Val {
    if pos.is_none() {
        best
    } else {
        let lin = tail(head(pos));
        let c = xan_lin_coeff(tail(lin), v);
        let rest = (head(lin) + xan_eval_other_vars(tail(lin), v, asgn, 0));
        let cand = cons((0 - rest), c);
        xan_trace_upper(tail(pos), v, asgn, xan_rat_min(best, cand))
    }
}

/// For (-b)*v + rest <= 0 with b > 0 => v >= rest/b
pub fn xan_trace_lower(neg: Val, v: Val, asgn: Val, best: Val) -> Val {
    if neg.is_none() {
        best
    } else {
        let lin = tail(head(neg));
        let b = (0 - xan_lin_coeff(tail(lin), v));
        let rest = (head(lin) + xan_eval_other_vars(tail(lin), v, asgn, 0));
        let cand = cons(rest, b);
        xan_trace_lower(tail(neg), v, asgn, xan_rat_max(best, cand))
    }
}

/// Returns (cons 'int-sat asgn) or (cons 'gap (cons v k)) where v has fractional gap at floor(hi)=k
pub fn xan_s_backsub_int(trace: Val, asgn: Val) -> Val {
    if trace.is_none() {
        cons(sym("int-sat"), asgn)
    } else {
        let fr = head(trace);
        let v = al_at(fr, 0);
        let lo = xan_trace_lower(al_at(fr, 2), v, asgn, None);
        let hi = xan_trace_upper(al_at(fr, 1), v, asgn, None);
        if (lo.is_none() && hi.is_none()) {
            xan_s_backsub_int(tail(trace), map_put(asgn, v, 0))
        } else if lo.is_none() {
            let k = al_div(head(hi), tail(hi));
            xan_s_backsub_int(tail(trace), map_put(asgn, v, k))
        } else if hi.is_none() {
            let k = xan_ceil_div(head(lo), tail(lo));
            xan_s_backsub_int(tail(trace), map_put(asgn, v, k))
        } else {
            let ilo = xan_ceil_div(head(lo), tail(lo));
            let ihi = al_div(head(hi), tail(hi));
            if (ilo <= ihi) {
                xan_s_backsub_int(tail(trace), map_put(asgn, v, ilo))
            } else {
                cons(sym("gap"), cons(v, ihi))
            }
        }
    }
}

/// Single-pass classification of nonlinear terms:
/// (vec static-nl-tids dyn-nl-tids has-mul nl-vars)
pub fn xan_s_classify_nl_loop(tids: XanIntlist, terms: HashMap<i64, Val>, snl: XanIntlist, dnl: XanIntlist, has_mul: bool, nlv: XanIntuset) -> Vec<Val> {
    if tids.is_none() {
        vec![reverse(snl), reverse(dnl), has_mul, nlv]
    } else {
        let tid = head(tids);
        let td = terms.get(tid);
        let tag = al_at(td, 0);
        if al_eq(tag, sym("mul")) {
            let a = al_at(td, 1);
            let b = al_at(td, 2);
            let snl1 = (if (a == b) { cons(tid, snl) } else { snl });
            let m1: XanIntuset = map_put(nlv, tid, true);
            let m2: XanIntuset = map_put(m1, a, true);
            let m3: XanIntuset = map_put(m2, b, true);
            xan_s_classify_nl_loop(tail(tids), terms, snl1, cons(tid, dnl), true, m3)
        } else if al_eq(tag, sym("fdiv")) {
            let m1: XanIntuset = map_put(nlv, tid, true);
            let m2: XanIntuset = map_put(m1, al_at(td, 1), true);
            let m3: XanIntuset = map_put(m2, al_at(td, 2), true);
            xan_s_classify_nl_loop(tail(tids), terms, snl, cons(tid, dnl), has_mul, m3)
        } else if al_eq(tag, sym("fmod")) {
            let m1: XanIntuset = map_put(nlv, tid, true);
            let m2: XanIntuset = map_put(m1, al_at(td, 1), true);
            let m3: XanIntuset = map_put(m2, al_at(td, 2), true);
            xan_s_classify_nl_loop(tail(tids), terms, snl, dnl, has_mul, m3)
        } else if (al_eq(tag, sym("fdiv-c")) || al_eq(tag, sym("fmod-c"))) {
            xan_s_classify_nl_loop(tail(tids), terms, cons(tid, snl), dnl, has_mul, nlv)
        } else {
            xan_s_classify_nl_loop(tail(tids), terms, snl, dnl, has_mul, nlv)
        }
    }
}

/// Scan all term IDs to classify nonlinear subterms (squares, products, divisions) for nonlinear bound-tightening lemmas.
pub fn xan_s_classify_nl(all_tids: Val, terms: Val) -> Val {
    xan_s_classify_nl_loop(all_tids, terms, None, None, None, HashMap::new())
}

/// Certifying single-pass interval bound propagation for nonlinear terms:
/// Given active inequalities and current single-var bounds (lom/him), derive tighter
/// single-var bounds for variables (e.g. from y+z=w or q+r<=K) using exact CG comb/div steps.
/// Each bound row scaled by |cu| cancels exactly the u term it is combined with, so the sum of the inequality and
/// all scaled bounds is c0 + sum(|cu| * k_u) on the target term alone (pair `tp`, shared from the input row): build it
/// directly, without the intermediate forms. Returns (cons weights combined-row), or nil when a bound is missing.
pub fn xan_s_try_bound_comb(cs: Val, target_v: Val, lom: Val, him: Val, acc_w: Val, c0: Val, tp: Val) -> Val {
    if cs.is_none() {
        cons(acc_w, cons(c0, vec![tp]))
    } else {
        let p = head(cs);
        let u = head(p);
        let cu = tail(p);
        if (u == target_v) {
            xan_s_try_bound_comb(tail(cs), target_v, lom, him, acc_w, c0, p)
        } else {
            let b = (if (cu > 0) { lom.get(u) } else { him.get(u) });
            if b.is_none() {
                None
            } else {
                let w = xan_abs(cu);
                xan_s_try_bound_comb(tail(cs), target_v, lom, him, cons(cons(tail(b), w), acc_w), (c0 + xan_s_mulw(head(b), w)), tp)
            }
        }
    }
}

/// Try tightening each variable's lower or upper bound from one linear inequality by combining it with current bounds on the other variables and emitting proof steps.
pub fn xan_s_prop_one_ineq_vars(cs_rem: Val, idx: Val, lin: Val, lom: Val, him: Val, st: Val, chg: Val) -> Val {
    if (cs_rem.is_none() || (al_at(st, 1) >= al_at(st, 4))) {
        vec![lom, him, st, chg]
    } else {
        let p = head(cs_rem);
        let v = head(p);
        let cv = tail(p);
        let res = xan_s_try_bound_comb(tail(lin), v, lom, him, vec![cons(idx, 1)], head(lin), None);
        if res.is_none() {
            xan_s_prop_one_ineq_vars(tail(cs_rem), idx, lin, lom, him, st, chg)
        } else {
            let wlist = head(res);
            let raw_lin = tail(res);
            let abs_cv = xan_abs(cv);
            let k_final = (if (abs_cv > 1) { xan_ceil_div(head(raw_lin), abs_cv) } else { head(raw_lin) });
            let is_lo = (cv < 0);
            let old_b = (if al_truthy(&(is_lo)) { lom.get(v) } else { him.get(v) });
            if ((!old_b.is_none()) && (k_final <= head(old_b))) {
                xan_s_prop_one_ineq_vars(tail(cs_rem), idx, lin, lom, him, st, chg)
            } else {
                let st1 = xan_s_emit_step(st, vec![sym("comb"), wlist], raw_lin);
                let idx1 = al_wrap((al_at(st1, 1) - 1));
                let st2 = if (abs_cv > 1) {
                    xan_s_emit_step(st1, vec![sym("div"), idx1, abs_cv], cons(k_final, vec![cons(v, (if al_truthy(&(is_lo)) { -1 } else { 1 }))]))
                } else {
                    st1
                };
                let b_idx = al_wrap((al_at(st2, 1) - 1));
                let lom1 = (if al_truthy(&(is_lo)) { map_put(lom, v, cons(k_final, b_idx)) } else { lom });
                let him1 = (if al_truthy(&(is_lo)) { him } else { map_put(him, v, cons(k_final, b_idx)) });
                xan_s_prop_one_ineq_vars(tail(cs_rem), idx, lin, lom1, him1, st2, true)
            }
        }
    }
}

/// Sweep one bound-propagation pass over active multi-variable inequalities (skipping unit and >32-variable rows) within the step budget.
pub fn xan_s_prop_bounds_pass(act: Val, lom: Val, him: Val, st: Val, chg: Val) -> Val {
    if (act.is_none() || (al_at(st, 1) >= al_at(st, 4))) {
        vec![lom, him, st, chg]
    } else {
        let it = head(act);
        let idx = head(it);
        let lin = tail(it);
        let cs = tail(lin);
        if (cs.is_none() || tail(cs).is_none() || (xan_proper_list_len(cs) > 32)) {
            xan_s_prop_bounds_pass(tail(act), lom, him, st, chg)
        } else {
            let r = xan_s_prop_one_ineq_vars(cs, idx, lin, lom, him, st, chg);
            xan_s_prop_bounds_pass(tail(act), al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))
        }
    }
}

/// Iterate alternating-direction linear bound-propagation passes up to `rounds` times until no bound tightens.
pub fn xan_s_prop_bounds_rounds(act: Val, lom: Val, him: Val, st: Val, rounds: Val) -> Val {
    if (rounds <= 0) {
        vec![lom, him, st]
    } else {
        let r = xan_s_prop_bounds_pass(act, lom, him, st, None);
        if (al_at(r, 3)).is_none() {
            vec![al_at(r, 0), al_at(r, 1), al_at(r, 2)]
        } else {
            xan_s_prop_bounds_rounds(reverse(act), al_at(r, 0), al_at(r, 1), al_at(r, 2), al_wrap((rounds - 1)))
        }
    }
}

/// Top-level certifying refutation search (with B&B split depth limit & preclassified NL info)
pub fn xan_s_refute_lia_ex(hyps_le: Val, hyps_teq: Val, all_tids: Val, terms: Val, cc_eqs: Val, nl_info: Val, bb_depth: Val) -> Val {
    let initial = xan_s_load_hyps(hyps_le, 0, xan_s_make_mixes(xan_proper_list_len(all_tids)), None);
    let c0 = head(initial);
    if (!c0.is_none()) {
        vec![sym("cg"), None, c0]
    } else {
        let st0 = tail(initial);
        let static_nl = al_at(nl_info, 0);
        let dyn_nl = al_at(nl_info, 1);
        let has_mul = al_at(nl_info, 2);
        let nl_vars = al_at(nl_info, 3);
        let st1 = (if cc_eqs.is_none() { st0 } else { xan_s_inject_cc_eqs(cc_eqs, st0) });
        let st2 = if static_nl.is_none() {
            st1
        } else {
            xan_s_inject_static_nl(static_nl, all_tids, terms, st1)
        };
        let nr0 = xan_s_norm_and_dedup(st2, 0);
        if (!head(nr0).is_none()) {
            vec![sym("cg"), reverse(al_at(tail(nr0), 2)), head(nr0)]
        } else {
            let st3 = tail(nr0);
            let er0 = if dyn_nl.is_none() {
                cons(st3, HashMap::new())
            } else {
                {
                    let bs0 = xan_s_collect_bounds(al_at(st3, 3), HashMap::new(), HashMap::new());
                    let pb0 = xan_s_prop_bounds_rounds(al_at(st3, 3), head(bs0), tail(bs0), st3, 6);
                    xan_s_enrich_nl(dyn_nl, all_tids, terms, al_at(pb0, 0), al_at(pb0, 1), al_at(pb0, 2), HashMap::new())
                }
            };
            let nr1 = if (al_at(head(er0), 1) == al_at(st3, 1)) {
                cons(None, head(er0))
            } else {
                xan_s_norm_and_dedup(head(er0), al_at(st3, 1))
            };
            if (!head(nr1).is_none()) {
                vec![sym("cg"), reverse(al_at(tail(nr1), 2)), head(nr1)]
            } else {
                let poly_hit = if has_mul.is_none() {
                    None
                } else {
                    xan_s_try_poly_contra(al_at(tail(nr1), 3), dyn_nl, terms, tail(nr1))
                };
                if (!poly_hit.is_none()) {
                    poly_hit
                } else {
                    let ue = xan_s_elim_unit_eqs(tail(nr1), nl_vars, None, 40);
                    if (!((al_at(ue, 0)).is_none())) {
                        vec![sym("cg"), reverse(al_at(al_at(ue, 1), 2)), al_at(ue, 0)]
                    } else {
                        let st4 = al_at(ue, 1);
                        let eq_trace = al_at(ue, 2);
                        let nr2 = if dyn_nl.is_none() {
                            cons(None, st4)
                        } else {
                            {
                                let bs1 = xan_s_collect_bounds(al_at(st4, 3), HashMap::new(), HashMap::new());
                                let pb1 = xan_s_prop_bounds_rounds(al_at(st4, 3), head(bs1), tail(bs1), st4, 6);
                                let er1 = xan_s_enrich_nl(dyn_nl, all_tids, terms, al_at(pb1, 0), al_at(pb1, 1), al_at(pb1, 2), tail(er0));
                                if (al_at(head(er1), 1) == al_at(st4, 1)) {
                                    cons(None, head(er1))
                                } else {
                                    xan_s_norm_and_dedup(head(er1), al_at(st4, 1))
                                }
                            }
                        };
                        if (!head(nr2).is_none()) {
                            vec![sym("cg"), reverse(al_at(tail(nr2), 2)), head(nr2)]
                        } else {
                            let fmr = xan_s_fm_loop(tail(nr2), eq_trace);
                            if al_eq(al_at(fmr, 0), sym("contra")) {
                                vec![sym("cg"), reverse(al_at(al_at(fmr, 2), 2)), al_at(fmr, 1)]
                            } else if (al_eq(al_at(fmr, 0), sym("sat")) && (bb_depth < 8)) {
                                let bsr = xan_s_backsub_int(al_at(fmr, 3), HashMap::new());
                                if al_eq(head(bsr), sym("gap")) {
                                    let gv = head(tail(bsr));
                                    let gk = tail(tail(bsr));
                                    let lexpr = xan_lin_var(gv);
                                    let left_le = xan_lin_add(lexpr, xan_lin_const((0 - gk)));
                                    let right_le = xan_lin_add(xan_lin_neg(lexpr), xan_lin_const((gk + 1)));
                                    let lcert = xan_s_refute_lia_ex(cons(left_le, hyps_le), hyps_teq, all_tids, terms, cc_eqs, nl_info, al_wrap((bb_depth + 1)));
                                    if lcert.is_none() {
                                        None
                                    } else {
                                        let rcert = xan_s_refute_lia_ex(cons(right_le, hyps_le), hyps_teq, all_tids, terms, cc_eqs, nl_info, al_wrap((bb_depth + 1)));
                                        if rcert.is_none() {
                                            None
                                        } else {
                                            vec![sym("split"), lexpr, gk, lcert, rcert]
                                        }
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Full VC Refuter: CC + Vector Read-Over-Write + LIA + Mandatory Kernel Gate
/// Build the ordered term ID list without allocating a second copy to reverse it.
// local
fn xan_s_collect_tids_loop(n: i64, acc: XanIntlist) -> XanIntlist {
    if (n <= 0) {
        acc
    } else {
        let i = al_wrap((n - 1));
        xan_s_collect_tids_loop(i, cons(i, acc))
    }
}

/// Find an exact opposing coefficient vector in a short hypothesis prefix. A miss still goes to full search.
// local
fn xan_s_quick_opposite(hyps: Vec<Val>, idx: i64, cs: Vec<Val>, threshold: Val) -> Option<i64> {
    if (hyps.is_none() || (idx > 32)) {
        None
    } else if ((caar(hyps) > threshold) && (cdar(hyps) == cs)) {
        idx
    } else {
        xan_s_quick_opposite(tail(hyps), al_wrap((idx + 1)), cs, threshold)
    }
}

/// Build a plain CG certificate for a constant contradiction or two exact opposing inequalities.
/// Bank indices are in input order; the unmodified kernel replays all arithmetic and checks the conclusion.
// local
fn xan_s_quick_cg(hyps: Vec<Val>) -> Val {
    if hyps.is_none() {
        None
    } else {
        let h = head(hyps);
        if tail(h).is_none() {
            if (head(h) > 0) {
                vec![sym("cg"), None, 0]
            } else {
                None
            }
        } else if tail(hyps).is_none() {
            None
        } else {
            let idx = xan_s_quick_opposite(tail(hyps), 1, xan_lin_neg_coeffs(tail(h), None), (0 - head(h)));
            if idx.is_none() {
                None
            } else {
                vec![sym("cg"), vec![vec![sym("comb"), vec![cons(0, 1), cons(idx, 1)]]], xan_proper_list_len(hyps)]
            }
        }
    }
}

/// Attempt a pure LIA refutation using precomputed nonlinear metadata and return the certificate only if the kernel checker verifies it.
pub fn xan_s_prove_lia_only_ex(hyps_le: Val, hyps_teq: Val, all_tids: Val, terms: Val, nl_info: Val) -> Val {
    let cert = al_or(
        xan_s_quick_cg(hyps_le),
        || xan_s_refute_lia_ex(hyps_le, hyps_teq, all_tids, terms, None, nl_info, 0)
    );
    if ((!cert.is_none()) &&
        al_truthy(&(xan_k_check_refutation(hyps_le, hyps_teq, None, terms, cert, 0)))) {
        cert
    } else {
        None
    }
}

/// Locate an existing 'vlen(v) term ID in the terms table for vector read-over-write axiom instantiation.
pub fn xan_s_find_vlen_id(tids: Val, terms: Val, v: Val) -> Val {
    if tids.is_none() {
        None
    } else {
        let tid = head(tids);
        let td = terms.get(tid);
        if (al_eq(al_at(td, 0), sym("app")) &&
            al_eq(al_at(td, 1), sym("vlen")) &&
            (xan_proper_list_len(al_at(td, 2)) == 1) &&
            (head(al_at(td, 2)) == v)) {
            tid
        } else {
            xan_s_find_vlen_id(tail(tids), terms, v)
        }
    }
}

/// Add exact integer-vector edges using the same nonlinear inventory for every bound proof in this VC.
pub fn xan_s_cc_add_vec_axioms(tids: Val, all_tids: Val, hyps_le: Val, hyps_teq: Val, terms: Val, nl_info: Val, adj: Val) -> Val {
    if tids.is_none() {
        adj
    } else {
        let tid = head(tids);
        let td = terms.get(tid);
        if (al_eq(al_at(td, 0), sym("app")) &&
            pairp(al_at(td, 1)) &&
            al_eq(head(al_at(td, 1)), sym("vref")) &&
            al_truthy(&(xan_exact_int_vec_kind_p(tail(al_at(td, 1))))) &&
            (xan_proper_list_len(al_at(td, 2)) == 2)) {
            let vt = tail(al_at(td, 1));
            let vs = nth(0, al_at(td, 2));
            let j = nth(1, al_at(td, 2));
            let ds = terms.get(vs);
            if (al_eq(al_at(ds, 0), sym("app")) &&
                pairp(al_at(ds, 1)) &&
                al_eq(head(al_at(ds, 1)), sym("vset")) &&
                al_eq(tail(al_at(ds, 1)), vt) &&
                (xan_proper_list_len(al_at(ds, 2)) == 3)) {
                let v0 = nth(0, al_at(ds, 2));
                let i = nth(1, al_at(ds, 2));
                let x = nth(2, al_at(ds, 2));
                let vlen_id = xan_s_find_vlen_id(all_tids, terms, v0);
                let eq_ij = if (i == j) {
                    vec![sym("refl"), i]
                } else {
                    {
                        let clt = xan_s_prove_lia_only_ex(cons(xan_lin_lt(i, j), hyps_le), hyps_teq, all_tids, terms, nl_info);
                        let cgt = xan_s_prove_lia_only_ex(cons(xan_lin_lt(j, i), hyps_le), hyps_teq, all_tids, terms, nl_info);
                        if ((!clt.is_none()) && (!cgt.is_none())) {
                            vec![sym("lia-eq"), clt, cgt]
                        } else {
                            None
                        }
                    }
                };
                if ((!vlen_id.is_none()) && (!eq_ij.is_none())) {
                    let c_ge0 = xan_s_prove_lia_only_ex(cons(xan_lin_add(xan_lin_var(i), xan_lin_const(1)), hyps_le), hyps_teq, all_tids, terms, nl_info);
                    let c_lt = xan_s_prove_lia_only_ex(cons(xan_lin_diff(vlen_id, i), hyps_le), hyps_teq, all_tids, terms, nl_info);
                    if ((!c_ge0.is_none()) && (!c_lt.is_none())) {
                        xan_s_cc_add_vec_axioms(tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, xan_s_adj_add(adj, tid, x, vec![sym("vec-ref-set-same"), eq_ij, vlen_id, c_ge0, c_lt]))
                    } else {
                        xan_s_cc_add_vec_axioms(tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, adj)
                    }
                } else {
                    xan_s_cc_add_vec_axioms(tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, adj)
                }
            } else if (al_eq(al_at(ds, 0), sym("app")) &&
                pairp(al_at(ds, 1)) &&
                al_eq(head(al_at(ds, 1)), sym("vmake")) &&
                al_eq(tail(al_at(ds, 1)), vt) &&
                (xan_proper_list_len(al_at(ds, 2)) == 2)) {
                let n = nth(0, al_at(ds, 2));
                let x = nth(1, al_at(ds, 2));
                let c_ge0 = xan_s_prove_lia_only_ex(cons(xan_lin_add(xan_lin_var(j), xan_lin_const(1)), hyps_le), hyps_teq, all_tids, terms, nl_info);
                let c_lt = xan_s_prove_lia_only_ex(cons(xan_lin_diff(n, j), hyps_le), hyps_teq, all_tids, terms, nl_info);
                if ((!c_ge0.is_none()) && (!c_lt.is_none())) {
                    xan_s_cc_add_vec_axioms(tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, xan_s_adj_add(adj, tid, x, vec![sym("vec-ref-make"), c_ge0, c_lt]))
                } else {
                    xan_s_cc_add_vec_axioms(tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, adj)
                }
            } else {
                xan_s_cc_add_vec_axioms(tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, adj)
            }
        } else {
            xan_s_cc_add_vec_axioms(tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, adj)
        }
    }
}

/// Collect CC-relevant int terms (args of repeated-op app terms, hyps-tne int endpoints, or int nodes already in adj).
/// Any int term outside this set has degree 0 in adj, no tne, and no repeated-op app parent, so Nelson-Oppen LIA->CC
/// propagation on it can never trigger congr, ctor-inj, ctor-disjoint, or teq-contra.
pub fn xan_s_add_int_args(args: XanIntlist, terms: HashMap<i64, Val>, m: XanIntuset) -> XanIntuset {
    if args.is_none() {
        m
    } else {
        let a = head(args);
        if al_truthy(&(xan_term_is_int_p(a, terms))) {
            xan_s_add_int_args(tail(args), terms, map_put(m, a, true))
        } else {
            xan_s_add_int_args(tail(args), terms, m)
        }
    }
}

/// Record all integer-typed argument term IDs from applications in one congruence bucket for targeted Nelson-Oppen equality probing.
pub fn xan_s_add_bucket_int_args(tids: XanIntlist, terms: HashMap<i64, Val>, m: XanIntuset) -> XanIntuset {
    if tids.is_none() {
        m
    } else {
        let td = terms.get(head(tids));
        xan_s_add_bucket_int_args(tail(tids), terms, xan_s_add_int_args(al_at(td, 2), terms, m))
    }
}

/// Aggregate integer-typed application arguments across all multi-term congruence buckets into `m`.
pub fn xan_s_add_buckets_int_args(buckets: Vec<XanIntlist>, terms: HashMap<i64, Val>, m: XanIntuset) -> XanIntuset {
    if buckets.is_none() {
        m
    } else {
        xan_s_add_buckets_int_args(tail(buckets), terms, xan_s_add_bucket_int_args(head(buckets), terms, m))
    }
}

/// Record integer-typed endpoints of term-disequality hypotheses in the set of Nelson-Oppen relevant integer terms.
pub fn xan_s_add_tne_ints(hyps_tne: Vec<(i64, i64)>, terms: HashMap<i64, Val>, m: XanIntuset) -> XanIntuset {
    if hyps_tne.is_none() {
        m
    } else {
        let p = head(hyps_tne);
        let a = head(p);
        let b = tail(p);
        let m1: XanIntuset = (if al_truthy(&(xan_term_is_int_p(a, terms))) { map_put(m, a, true) } else { m });
        let m2: XanIntuset = (if al_truthy(&(xan_term_is_int_p(b, terms))) { map_put(m1, b, true) } else { m1 });
        xan_s_add_tne_ints(tail(hyps_tne), terms, m2)
    }
}

/// Record integer-typed nodes present in the congruence adjacency graph as Nelson-Oppen relevant integer terms.
pub fn xan_s_add_adj_ints(ks: XanIntlist, terms: HashMap<i64, Val>, m: XanIntuset) -> XanIntuset {
    if ks.is_none() {
        m
    } else {
        let k = head(ks);
        if al_truthy(&(xan_term_is_int_p(k, terms))) {
            xan_s_add_adj_ints(tail(ks), terms, map_put(m, k, true))
        } else {
            xan_s_add_adj_ints(tail(ks), terms, m)
        }
    }
}

/// Collect the minimal set of integer term IDs shared across congruence buckets, disequalities, and EUF edges to avoid wasteful Nelson-Oppen probing.
pub fn xan_s_cc_relevant_ints(buckets: Vec<XanIntlist>, hyps_tne: Vec<(i64, i64)>, adj: HashMap<i64, Val>, terms: HashMap<i64, Val>) -> XanIntlist {
    let m0: XanIntuset = xan_s_add_buckets_int_args(buckets, terms, HashMap::new());
    let m1: XanIntuset = xan_s_add_tne_ints(hyps_tne, terms, m0);
    let m2: XanIntuset = (if (adj.len() == 0) { m1 } else { xan_s_add_adj_ints(map_keys(adj), terms, m1) });
    map_keys(m2)
}

/// Propagate LIA-proved equalities between CC-relevant int terms into CC (for congruence on app args!)
/// Returns (cons changed-p adj)
pub fn xan_s_cc_add_lia_eqs_inner(id1: Val, rest: Val, hyps_le: Val, hyps_teq: Val, all_tids: Val, terms: Val, nl_info: Val, adj: Val, chg: Val) -> Val {
    if rest.is_none() {
        cons(chg, adj)
    } else {
        let id2 = head(rest);
        if (xan_s_cc_find_proof(adj, id1, id2)).is_none() {
            let clt = xan_s_prove_lia_only_ex(cons(xan_lin_lt(id1, id2), hyps_le), hyps_teq, all_tids, terms, nl_info);
            if clt.is_none() {
                xan_s_cc_add_lia_eqs_inner(id1, tail(rest), hyps_le, hyps_teq, all_tids, terms, nl_info, adj, chg)
            } else {
                let cgt = xan_s_prove_lia_only_ex(cons(xan_lin_lt(id2, id1), hyps_le), hyps_teq, all_tids, terms, nl_info);
                if cgt.is_none() {
                    xan_s_cc_add_lia_eqs_inner(id1, tail(rest), hyps_le, hyps_teq, all_tids, terms, nl_info, adj, chg)
                } else {
                    xan_s_cc_add_lia_eqs_inner(id1, tail(rest), hyps_le, hyps_teq, all_tids, terms, nl_info, xan_s_adj_add(adj, id1, id2, vec![sym("lia-eq"), clt, cgt]), true)
                }
            }
        } else {
            xan_s_cc_add_lia_eqs_inner(id1, tail(rest), hyps_le, hyps_teq, all_tids, terms, nl_info, adj, chg)
        }
    }
}

/// Probe pairs of relevant integer terms via LIA for implied equalities and add justified `'lia-eq` edges to the EUF graph.
pub fn xan_s_cc_add_lia_eqs_loop(tids: Val, all_tids: Val, hyps_le: Val, hyps_teq: Val, terms: Val, nl_info: Val, adj: Val, chg: Val) -> Val {
    if (tids.is_none() || tail(tids).is_none()) {
        cons(chg, adj)
    } else {
        let r = xan_s_cc_add_lia_eqs_inner(head(tids), tail(tids), hyps_le, hyps_teq, all_tids, terms, nl_info, adj, chg);
        xan_s_cc_add_lia_eqs_loop(tail(tids), all_tids, hyps_le, hyps_teq, terms, nl_info, tail(r), head(r))
    }
}

/// MANDATORY KERNEL-GATED REFUTATION ENTRYPOINT
/// Returns (cons 'ok cert) | (cons 'kernel-err msg) | (cons 'unproved nil)
pub fn xan_prove_refutation_core(hyps_le: Val, hyps_teq: Val, hyps_tne: Val, next_id: Val, terms: Val) -> Val {
    let all_tids = xan_s_collect_tids_loop(next_id, None);
    let nl_info = xan_s_classify_nl(all_tids, terms);
    let buckets = xan_s_cc_build_buckets(all_tids, terms);
    let adj0 = xan_s_cc_init_hyps(hyps_teq, HashMap::new());
    let adj1 = xan_s_cc_add_struct_projs(all_tids, terms, adj0);
    let adj2 = xan_s_cc_add_vec_axioms(all_tids, all_tids, hyps_le, hyps_teq, terms, nl_info, adj1);
    let adj3 = xan_s_cc_saturate_buckets(buckets, terms, adj2, 5);
    let cc_hit = al_or(xan_s_cc_check_tne(hyps_tne, adj3), || xan_s_cc_check_disjoint(all_tids, terms, adj3));
    if (!cc_hit.is_none()) {
        if al_truthy(&(xan_k_check_refutation(hyps_le, hyps_teq, hyps_tne, terms, cc_hit, 0))) {
            cons(sym("ok"), cc_hit)
        } else {
            cons(sym("kernel-err"), "Internal kernel rejection on CC certificate")
        }
    } else {
        let cc_eqs = xan_s_cc_collect_int_eqs(all_tids, terms, adj3, None);
        let lia_cert = xan_s_refute_lia_ex(hyps_le, hyps_teq, all_tids, terms, cc_eqs, nl_info, 0);
        if (!lia_cert.is_none()) {
            if al_truthy(&(xan_k_check_refutation(hyps_le, hyps_teq, hyps_tne, terms, lia_cert, 0))) {
                cons(sym("ok"), lia_cert)
            } else {
                cons(sym("kernel-err"), "Internal kernel rejection on LIA certificate")
            }
        } else {
            let cc_ints = (if (next_id > 48) { None } else { xan_s_cc_relevant_ints(buckets, hyps_tne, adj3, terms) });
            if (cc_ints.is_none() || tail(cc_ints).is_none()) {
                cons(sym("unproved"), None)
            } else {
                let no_r = xan_s_cc_add_lia_eqs_loop(cc_ints, all_tids, hyps_le, hyps_teq, terms, nl_info, adj3, None);
                if head(no_r).is_none() {
                    cons(sym("unproved"), None)
                } else {
                    let adj4 = tail(no_r);
                    let adj5 = xan_s_cc_saturate_buckets(buckets, terms, adj4, 4);
                    let cc_hit2 = al_or(xan_s_cc_check_tne(hyps_tne, adj5), || xan_s_cc_check_disjoint(all_tids, terms, adj5));
                    if (!cc_hit2.is_none()) {
                        if al_truthy(&(xan_k_check_refutation(hyps_le, hyps_teq, hyps_tne, terms, cc_hit2, 0))) {
                            cons(sym("ok"), cc_hit2)
                        } else {
                            cons(sym("kernel-err"), "Internal kernel rejection on NO-CC certificate")
                        }
                    } else {
                        let cc_eqs2 = xan_s_cc_collect_int_eqs(all_tids, terms, adj5, None);
                        let lia_cert2 = if cc_eqs2.is_none() {
                            None
                        } else {
                            xan_s_refute_lia_ex(hyps_le, hyps_teq, all_tids, terms, cc_eqs2, nl_info, 0)
                        };
                        if lia_cert2.is_none() {
                            cons(sym("unproved"), None)
                        } else if al_truthy(&(xan_k_check_refutation(hyps_le, hyps_teq, hyps_tne, terms, lia_cert2, 0))) {
                            cons(sym("ok"), lia_cert2)
                        } else {
                            cons(sym("kernel-err"), "Internal kernel rejection on NO-LIA certificate")
                        }
                    }
                }
            }
        }
    }
}

/// Run the refutation prover in a scratch arena, avoiding graph construction for a direct CG contradiction.
pub fn xan_prove_refutation(hyps_le: Val, hyps_teq: Val, hyps_tne: Val, next_id: Val, terms: Val) -> Val {
    {
        // with-arena
        let cert = xan_s_quick_cg(hyps_le);
        if cert.is_none() {
            xan_prove_refutation_core(hyps_le, hyps_teq, hyps_tne, next_id, terms)
        } else if al_truthy(&(xan_k_check_refutation(hyps_le, hyps_teq, hyps_tne, terms, cert, 0))) {
            cons(sym("ok"), cert)
        } else {
            cons(sym("kernel-err"), "Internal kernel rejection on direct CG certificate")
        }
    }
}

