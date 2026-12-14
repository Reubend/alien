// [Alien pure view (rust) | 66 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Surface parse node cap per linear length expression (Wave-T21 Section 4.2).
pub fn xal_t21c_max_nodes() -> i64 {
    32
}

/// Surface parse nesting depth cap per linear length expression.
pub fn xal_t21c_max_depth() -> i64 {
    8
}

/// Distinct length variable cap per linear length expression.
pub fn xal_t21c_max_vars() -> i64 {
    8
}

/// Surface literal and final canonical coefficient bound ([-1048576, 1048576]).
pub fn xal_t21c_max_lit() -> i64 {
    1048576
}

/// Intermediate exact arithmetic work bound ([-2^30, 2^30]).
pub fn xal_t21c_max_work() -> i64 {
    1073741824
}

/// True when a type-position length expression is a compound list rather than an atom.
pub fn xal_t21c_lin_shape_p(x: Val) -> bool {
    if pairp(x) {
        if al_truthy(&(xal_proper_list_p(x))) {
            (symbolp(head(x)) && ((!head(x).is_none()) && (!(al_eq(head(x), true)))))
        } else {
            None
        }
    } else {
        None
    }
}

/// Build a C10 fail-closed diagnostic for an unmodelled linear-length obligation.
pub fn xal_t21c_c10(ctx: String, reason: String) -> (bool, Val) {
    cons(None, concat("Unmodelled length obligation in ", ctx, ": ", reason))
}

/// Test whether an exact integer lies within [-lim, lim].
// local
fn xal_t21c_in_bound_p(v: Val, lim: i64) -> bool {
    ((v >= (0 - lim)) && (v <= lim))
}

/// Compare two symbols by lowercased string name.
// local
fn xal_t21c_sym_lt_p(a: Symbol, b: Symbol) -> bool {
    let sa = string_downcase(a.to_string());
    let sb = string_downcase(b.to_string());
    xal_t12_str_lt_loop(sa, sb, 0, sa.len(), sb.len())
}

/// Merge two sorted (sym . coeff) lists with exact addition, checking intermediate bounds.
// local
fn xal_t21c_merge_terms(as_: Val, bs: Val, acc: Vec<Val>) -> (bool, Val) {
    if (as_.is_none() && bs.is_none()) {
        cons(true, reverse(acc))
    } else if as_.is_none() {
        cons(true, xal_rev_append(acc, bs))
    } else if bs.is_none() {
        cons(true, xal_rev_append(acc, as_))
    } else {
        let a = head(as_);
        let b = head(bs);
        let va = head(a);
        let vb = head(b);
        if al_eq(va, vb) {
            let c = (tail(a) + tail(b));
            if (!(al_truthy(&(xal_t21c_in_bound_p(c, xal_t21c_max_work()))))) {
                cons(None, "budget")
            } else {
                xal_t21c_merge_terms(tail(as_), tail(bs), (if (c == 0) { acc } else { cons(cons(va, c), acc) }))
            }
        } else if al_truthy(&(xal_t21c_sym_lt_p(va, vb))) {
            xal_t21c_merge_terms(tail(as_), bs, cons(a, acc))
        } else {
            xal_t21c_merge_terms(as_, tail(bs), cons(b, acc))
        }
    }
}

/// Scale every coefficient in a term list by non-negative integer k.
// local
fn xal_t21c_scale_terms(ts: Val, k: Val, acc: Vec<Val>) -> (bool, Val) {
    if ts.is_none() {
        cons(true, reverse(acc))
    } else if (k == 0) {
        cons(true, None)
    } else {
        let c = (tail(head(ts)) * k);
        if (!(al_truthy(&(xal_t21c_in_bound_p(c, xal_t21c_max_work()))))) {
            cons(None, "budget")
        } else {
            xal_t21c_scale_terms(tail(ts), k, cons(cons(head(head(ts)), c), acc))
        }
    }
}

/// Negate every coefficient in a term list, checking intermediate bounds.
// local
fn xal_t21c_neg_terms(ts: Val, acc: Vec<Val>) -> (bool, Val) {
    if ts.is_none() {
        cons(true, reverse(acc))
    } else {
        let c = (0 - tail(head(ts)));
        if (!(al_truthy(&(xal_t21c_in_bound_p(c, xal_t21c_max_work()))))) {
            cons(None, "budget")
        } else {
            xal_t21c_neg_terms(tail(ts), cons(cons(head(head(ts)), c), acc))
        }
    }
}

/// Add two canonical linear forms (c0 . terms) within intermediate work and variable caps.
// local
fn xal_t21c_lin_add(l1: Val, l2: Val) -> (bool, Val) {
    let c0 = (head(l1) + head(l2));
    if (!(al_truthy(&(xal_t21c_in_bound_p(c0, xal_t21c_max_work()))))) {
        cons(None, "budget")
    } else {
        xal_let_ok(
            (ts(xal_t21c_merge_terms(tail(l1), tail(l2), None)))(),
            if (xal_proper_list_len(ts) > xal_t21c_max_vars()) {
                cons(None, "budget")
            } else {
                cons(true, cons(c0, ts))
            }
        )
    }
}

/// Subtract canonical linear form l2 from l1.
// local
fn xal_t21c_lin_sub(l1: Val, l2: Val) -> (bool, Val) {
    let c0 = (0 - head(l2));
    if (!(al_truthy(&(xal_t21c_in_bound_p(c0, xal_t21c_max_work()))))) {
        cons(None, "budget")
    } else {
        xal_let_ok((nts(xal_t21c_neg_terms(tail(l2), None)))(), xal_t21c_lin_add(l1, cons(c0, nts)))
    }
}

/// Scale canonical linear form l by non-negative integer k.
// local
fn xal_t21c_lin_scale(l: Val, k: Val) -> (bool, Val) {
    let c0 = (head(l) * k);
    if (!(al_truthy(&(xal_t21c_in_bound_p(c0, xal_t21c_max_work()))))) {
        cons(None, "budget")
    } else {
        xal_let_ok((ts(xal_t21c_scale_terms(tail(l), k, None)))(), cons(true, cons(c0, ts)))
    }
}

/// Check that every final canonical coefficient lies within [-1048576, 1048576].
// local
fn xal_t21c_canon_bounds_ok_p(ts: Val) -> bool {
    if ts.is_none() {
        true
    } else if (!(al_truthy(&(xal_t21c_in_bound_p(tail(head(ts)), xal_t21c_max_lit()))))) {
        None
    } else {
        xal_t21c_canon_bounds_ok_p(tail(ts))
    }
}

/// Parse + operands and accumulate their canonical sum and AST node count.
// local
fn xal_t21c_parse_sum(args: Val, tparams: Val, depth: i64, nodes: i64, acc: Val, root: Val) -> (bool, Val) {
    if args.is_none() {
        cons(true, cons(acc, nodes))
    } else {
        xal_let_ok(
            (r(xal_t21c_parse_rec(head(args), tparams, depth, nodes, root)))(),
            {
                let sr = xal_t21c_lin_add(acc, head(r));
                if head(sr).is_none() {
                    cons(None, concat("Type error: length ", format_sexp(root), " exceeds the length budget"))
                } else {
                    xal_t21c_parse_sum(tail(args), tparams, depth, tail(r), tail(sr), root)
                }
            }
        )
    }
}

/// Parse (* a b): at least one operand must be a non-negative integer literal within budget.
// local
fn xal_t21c_parse_mul(a: Val, b: Val, tparams: Val, depth: i64, nodes: i64, root: Val) -> (bool, Val) {
    let a_lit = (numberp(a) && (!f64p(a)));
    let b_lit = (numberp(b) && (!f64p(b)));
    if ((!al_truthy(&(a_lit))) && (!al_truthy(&(b_lit)))) {
        cons(
            None,
            concat("Type error: nonlinear length ", format_sexp(root), ": a length may multiply a variable only by a non-negative integer literal")
        )
    } else if ((al_truthy(&(a_lit)) && (a < 0)) || (al_truthy(&(b_lit)) && (b < 0))) {
        cons(
            None,
            concat("Type error: nonlinear length ", format_sexp(root), ": a length may multiply a variable only by a non-negative integer literal")
        )
    } else if ((al_truthy(&(a_lit)) && (a > xal_t21c_max_lit())) ||
        (al_truthy(&(b_lit)) && (b > xal_t21c_max_lit()))) {
        cons(None, concat("Type error: length ", format_sexp(root), " exceeds the length budget"))
    } else if al_truthy(&(a_lit)) {
        xal_let_ok(
            (r(xal_t21c_parse_rec(b, tparams, depth, al_wrap((nodes + 1)), root)))(),
            {
                let sr = xal_t21c_lin_scale(head(r), a);
                if head(sr).is_none() {
                    cons(None, concat("Type error: length ", format_sexp(root), " exceeds the length budget"))
                } else {
                    cons(true, cons(tail(sr), tail(r)))
                }
            }
        )
    } else {
        xal_let_ok(
            (r(xal_t21c_parse_rec(a, tparams, depth, al_wrap((nodes + 1)), root)))(),
            {
                let sr = xal_t21c_lin_scale(head(r), b);
                if head(sr).is_none() {
                    cons(None, concat("Type error: length ", format_sexp(root), " exceeds the length budget"))
                } else {
                    cons(true, cons(tail(sr), tail(r)))
                }
            }
        )
    }
}

/// Recursively parse and fold one length expression under node and depth caps.
// local
fn xal_t21c_parse_rec(e: Val, tparams: Val, depth: i64, nodes: i64, root: Val) -> (bool, Val) {
    let n1 = al_wrap((nodes + 1));
    if ((depth > xal_t21c_max_depth()) || (n1 > xal_t21c_max_nodes())) {
        cons(None, concat("Type error: length ", format_sexp(root), " exceeds the length budget"))
    } else if f64p(e) {
        cons(None, concat("Type error: length ", format_sexp(root), " exceeds the length budget"))
    } else if numberp(e) {
        if (e < 0) {
            cons(None, concat("Type error: length ", format_sexp(e), " is negative"))
        } else if (e > xal_t21c_max_lit()) {
            cons(None, concat("Type error: length ", format_sexp(root), " exceeds the length budget"))
        } else {
            cons(true, cons(cons(e, None), n1))
        }
    } else if (symbolp(e) && (!e.is_none()) && (!(al_eq(e, true))) && (!(al_eq(e, sym("_"))))) {
        if (!((member(e, tparams)).is_none())) {
            cons(true, cons(cons(0, vec![cons(e, 1)]), n1))
        } else {
            cons(None, concat("Type error: undeclared length parameter ", e.to_string()))
        }
    } else if (!al_truthy(&(xal_t21c_lin_shape_p(e)))) {
        cons(None, concat("Type error: invalid length expression ", format_sexp(e)))
    } else {
        let op = head(e);
        let args = tail(e);
        let argc = xal_proper_list_len(args);
        let d1 = al_wrap((depth + 1));
        if al_eq(op, sym("+")) {
            if ((argc < 2) || (argc > 8)) {
                cons(None, concat("Type error: length ", format_sexp(root), " exceeds the length budget"))
            } else {
                xal_t21c_parse_sum(args, tparams, d1, n1, cons(0, None), root)
            }
        } else if al_eq(op, sym("-")) {
            if (!(argc == 2)) {
                cons(None, concat("Type error: length ", format_sexp(root), " exceeds the length budget"))
            } else {
                xal_let_ok(
                    (r1(xal_t21c_parse_rec(nth(0, args), tparams, d1, n1, root)))(r2(xal_t21c_parse_rec(nth(1, args), tparams, d1, tail(r1), root))),
                    {
                        let sr = xal_t21c_lin_sub(head(r1), head(r2));
                        if head(sr).is_none() {
                            cons(None, concat("Type error: length ", format_sexp(root), " exceeds the length budget"))
                        } else {
                            cons(true, cons(tail(sr), tail(r2)))
                        }
                    }
                )
            }
        } else if al_eq(op, sym("*")) {
            if (!(argc == 2)) {
                cons(None, concat("Type error: length ", format_sexp(root), " exceeds the length budget"))
            } else {
                xal_t21c_parse_mul(nth(0, args), nth(1, args), tparams, d1, n1, root)
            }
        } else {
            cons(
                None,
                concat("Type error: ", op.to_string(), " is not a length operator; lengths use +, - and * by an integer literal")
            )
        }
    }
}

/// Parse and canonicalize a surface length expression, enforcing final bounds and non-negative constants.
pub fn xal_t21c_parse_lin(expr: Val, tparams: Val) -> (bool, Val) {
    xal_let_ok(
        (r(xal_t21c_parse_rec(expr, tparams, 0, 0, expr)))(),
        {
            let lin = head(r);
            let c0 = head(lin);
            let ts = tail(lin);
            if ((!(al_truthy(&(xal_t21c_in_bound_p(c0, xal_t21c_max_lit()))))) ||
                (!al_truthy(&(xal_t21c_canon_bounds_ok_p(ts)))) ||
                (xal_proper_list_len(ts) > xal_t21c_max_vars())) {
                cons(None, concat("Type error: length ", format_sexp(expr), " exceeds the length budget"))
            } else if (ts.is_none() && (c0 < 0)) {
                cons(None, concat("Type error: length ", format_sexp(expr), " is negative"))
            } else {
                cons(true, lin)
            }
        }
    )
}

/// Collect all 0-arity type-parameter symbols from tmap for type-expression validation.
// local
fn xal_t21c_tmap_zero_syms(ks: Val, tmap: Val, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(ks)) {
        acc
    } else {
        xal_t21c_tmap_zero_syms(tail(ks), tmap, if al_truthy(&(xal_tmap_entry_is_zero_p(tmap.get(head(ks))))) {
            cons(head(ks), acc)
        } else {
            acc
        })
    }
}

/// True when x is a valid compound linear length slot under tmap (admitted by xal-t12-vlen-slot-ok-p).
pub fn xal_t21c_lin_slot_ok_p(x: Val, tmap: Val) -> bool {
    if (!al_truthy(&(xal_t21c_lin_shape_p(x)))) {
        None
    } else {
        let tps = (if tmap.is_none() { None } else { xal_t21c_tmap_zero_syms(map_keys(tmap), tmap, None) });
        (!((head(xal_t21c_parse_lin(x, tps))).is_none()))
    }
}

/// True when a type expression contains a compound linear vector length anywhere (used to fail closed on let/mv-let).
pub fn xal_t21c_type_has_lin_p(ty: Val) -> bool {
    if (!pairp(ty)) {
        None
    } else if (!al_truthy(&(xal_proper_list_p(ty)))) {
        None
    } else if al_truthy(&({
        let p = xal_t12_vec_type_parts(ty);
        (if (!p.is_none()) { xal_t21c_lin_shape_p(tail(p)) } else { None })
    })) {
        true
    } else {
        xal_t21c_list_has_lin_p(tail(ty))
    }
}

/// True when any element of a type-argument list contains a compound linear vector length.
// local
fn xal_t21c_list_has_lin_p(xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xal_t21c_type_has_lin_p(head(xs)))) {
        true
    } else {
        xal_t21c_list_has_lin_p(tail(xs))
    }
}

/// True when a length slot is a literal, symbolic variable, or compound linear expression.
pub fn xal_t21c_len_slot_k_p(x: Val) -> bool {
    if (!xal_vec_len_lit_p(x).is_none()) {
        true
    } else {
        al_or(xal_t12_len_sym_p(x), || xal_t21c_lin_shape_p(x))
    }
}

/// True when any parameter or return type has a compound length slot.
pub fn xal_t21c_sig_has_compound_p(types: Val, rawret: Val) -> bool {
    if pairp(types) {
        let p = xal_t12_vec_type_parts(head(types));
        if ((!p.is_none()) && al_truthy(&(xal_t21c_lin_shape_p(tail(p))))) {
            true
        } else {
            xal_t21c_sig_has_compound_p(tail(types), rawret)
        }
    } else {
        let p = xal_t12_vec_type_parts(rawret);
        (if (!p.is_none()) { xal_t21c_lin_shape_p(tail(p)) } else { None })
    }
}

/// True when canonical form c0 + sum(ci * vi) is syntactically non-negative.
// local
fn xal_t21c_nonneg_syn_p(lin: Val) -> bool {
    (if (head(lin) >= 0) { xal_t21c_coeffs_nonneg_p(tail(lin)) } else { None })
}

/// True when every coefficient in a canonical term list is non-negative.
// local
fn xal_t21c_coeffs_nonneg_p(ts: Val) -> bool {
    if ts.is_none() {
        true
    } else if (tail(head(ts)) < 0) {
        None
    } else {
        xal_t21c_coeffs_nonneg_p(tail(ts))
    }
}

/// Build a positive Alien arithmetic term for (v . c) with c > 0 using anchor-expr.
// local
fn xal_t21c_pos_term_expr(c: Val, aexpr: Val) -> Val {
    if (c == 1) {
        aexpr
    } else {
        vec![sym("*"), c, aexpr]
    }
}

/// Partition canonical terms into positive and negated-negative Alien arithmetic operand lists.
// local
fn xal_t21c_split_expr_terms(ts: Val, amap: HashMap<Val, Val>, pos: Vec<Val>, neg: Vec<Val>) -> (Val, Val) {
    if ts.is_none() {
        cons(reverse(pos), reverse(neg))
    } else {
        let v = head(head(ts));
        let c = tail(head(ts));
        let ae = al_at(amap.get(v), 2);
        if (c > 0) {
            xal_t21c_split_expr_terms(tail(ts), amap, cons(xal_t21c_pos_term_expr(c, ae), pos), neg)
        } else {
            xal_t21c_split_expr_terms(tail(ts), amap, pos, cons(xal_t21c_pos_term_expr((0 - c), ae), neg))
        }
    }
}

/// Fold a non-empty list of Alien terms into binary + expressions.
// local
fn xal_t21c_fold_plus(xs: Val) -> Val {
    if xs.is_none() {
        0
    } else if tail(xs).is_none() {
        head(xs)
    } else {
        vec![sym("+"), head(xs), xal_t21c_fold_plus(tail(xs))]
    }
}

/// Instantiate a canonical linear form over the anchor map as an Alien arithmetic expression.
// local
fn xal_t21c_subst_lin(lin: Val, amap: HashMap<Val, Val>) -> Val {
    let c0 = head(lin);
    let sp = xal_t21c_split_expr_terms(tail(lin), amap, None, None);
    let pos0 = head(sp);
    let neg0 = tail(sp);
    let pos = (if (c0 > 0) { cons(c0, pos0) } else { pos0 });
    let neg = (if (c0 < 0) { cons((0 - c0), neg0) } else { neg0 });
    if (pos.is_none() && neg.is_none()) {
        0
    } else if neg.is_none() {
        xal_t21c_fold_plus(pos)
    } else if pos.is_none() {
        vec![sym("-"), 0, xal_t21c_fold_plus(neg)]
    } else {
        vec![sym("-"), xal_t21c_fold_plus(pos), xal_t21c_fold_plus(neg)]
    }
}

/// True when any nested (non-top-level) position carries a vector length slot (atomic or compound).
// local
fn xal_t21c_nested_len_p(ty: Val, top_p: bool, tparams: Val) -> bool {
    if (!pairp(ty)) {
        None
    } else if (!al_truthy(&(xal_proper_list_p(ty)))) {
        None
    } else {
        let parts = xal_t12_vec_type_parts(ty);
        if ((!parts.is_none()) &&
            (!al_truthy(&(top_p))) &&
            ((!xal_vec_len_lit_p(tail(parts)).is_none()) ||
                al_truthy(&(xal_t21c_lin_shape_p(tail(parts)))) ||
                (symbolp(tail(parts)) && (!((member(tail(parts), tparams)).is_none()))))) {
            true
        } else if ((!parts.is_none()) && al_truthy(&(top_p))) {
            if (head(parts) == "vec") {
                xal_t21c_nested_len_p(head(tail(ty)), None, tparams)
            } else {
                None
            }
        } else {
            xal_t21c_nested_len_list(tail(ty), tparams)
        }
    }
}

/// Scan a type-argument list for nested vector length indices.
// local
fn xal_t21c_nested_len_list(xs: Val, tparams: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xal_t21c_nested_len_p(head(xs), None, tparams))) {
        true
    } else {
        xal_t21c_nested_len_list(tail(xs), tparams)
    }
}

/// Check that no parameter or return type carries a nested length index.
// local
fn xal_t21c_check_no_nested(types: Val, rawret: Val, tparams: Val) -> Option<String> {
    if pairp(types) {
        if al_truthy(&(xal_t21c_nested_len_p(head(types), true, tparams))) {
            "Type error: a length index is only allowed at the top level of a parameter or return type"
        } else {
            xal_t21c_check_no_nested(tail(types), rawret, tparams)
        }
    } else if al_truthy(&(xal_t21c_nested_len_p(rawret, true, tparams))) {
        "Type error: a length index is only allowed at the top level of a parameter or return type"
    } else {
        None
    }
}

/// Parse every parameter's length slot into entries (vec pname fam op lin is-compound).
// local
fn xal_t21c_collect_param_lens(names: Val, types: Val, tparams: Val, acc: Vec<Val>) -> (bool, Val) {
    if ((!pairp(names)) || (!pairp(types))) {
        cons(true, reverse(acc))
    } else {
        let ty = head(types);
        let parts = xal_t12_vec_type_parts(ty);
        if parts.is_none() {
            xal_t21c_collect_param_lens(tail(names), tail(types), tparams, acc)
        } else {
            xal_let_ok(
                (lin(xal_t21c_parse_lin(tail(parts), tparams)))(),
                {
                    let fam = head(parts);
                    let op = xal_t12_family_lenop(head(parts));
                    xal_t21c_collect_param_lens(tail(names), tail(types), tparams, cons(vec![head(names), fam, op, lin, xal_t21c_lin_shape_p(tail(parts))], acc))
                }
            )
        }
    }
}

/// Collect distinct length variables from all parsed parameter entries and an optional return lin.
// local
fn xal_t21c_collect_all_lvs(pents: Val, ret_lin: Val, acc: Vec<Val>) -> Vec<Val> {
    if pairp(pents) {
        xal_t21c_collect_all_lvs(tail(pents), ret_lin, xal_t21c_add_term_vars(tail(al_at(head(pents), 3)), acc))
    } else if (!ret_lin.is_none()) {
        xal_t21c_add_term_vars(tail(ret_lin), acc)
    } else {
        reverse(acc)
    }
}

/// Push variable names from a canonical term list onto acc without duplicates.
// local
fn xal_t21c_add_term_vars(ts: Val, acc: Vec<Val>) -> Vec<Val> {
    if ts.is_none() {
        acc
    } else {
        let v = head(head(ts));
        xal_t21c_add_term_vars(tail(ts), (if (!((member(v, acc)).is_none())) { acc } else { cons(v, acc) }))
    }
}

/// Check whether any collected length variable clashes with an ordinary element/type variable position.
// local
fn xal_t21c_check_lv_clashes(lvs: Val, types: Val, rawret: Val) -> Option<String> {
    if lvs.is_none() {
        None
    } else if al_truthy(&(xal_t12_lenvar_elem_clash(types, head(lvs), rawret))) {
        concat("Type error: header parameter ", head(lvs).to_string(), " is used as both a length variable and an element type variable")
    } else {
        xal_t21c_check_lv_clashes(tail(lvs), types, rawret)
    }
}

/// Count how many parameter length entries mention variable v.
// local
fn xal_t21c_count_var_params(pents: Val, v: Val, n: i64) -> i64 {
    if pents.is_none() {
        n
    } else {
        let has_v = (!((assoc(v, tail(al_at(head(pents), 3)))).is_none()));
        xal_t21c_count_var_params(tail(pents), v, (if al_truthy(&(has_v)) { al_wrap((n + 1)) } else { n }))
    }
}

/// Find leftmost atomic parameter (c0=0, terms=((v . 1))) for v, preferring modelled families.
// local
fn xal_t21c_find_atomic_anchor(pents: Val, v: Val, want_modelled: bool) -> Val {
    if pents.is_none() {
        None
    } else {
        let e = head(pents);
        let op = al_at(e, 2);
        let lin = al_at(e, 3);
        let ts = tail(lin);
        let is_atom = (
            (head(lin) == 0) &&
            (pairp(ts) && (tail(ts).is_none() && (al_eq(head(head(ts)), v) && (tail(head(ts)) == 1))))
        );
        if (al_truthy(&(is_atom)) && ((!al_truthy(&(want_modelled))) || (!op.is_none()))) {
            e
        } else {
            xal_t21c_find_atomic_anchor(tail(pents), v, want_modelled)
        }
    }
}

/// Find a unique self-anchor parameter for v: terms=((v . k)) with k >= 1 and v in no other param.
// local
fn xal_t21c_find_self_anchor(pents: Val, v: Val) -> Val {
    if (!(xal_t21c_count_var_params(pents, v, 0) == 1)) {
        None
    } else {
        xal_t21c_find_self_anchor_loop(pents, v)
    }
}

/// Scan parameter entries for the unique single-variable linear entry mentioning v with k > 0.
// local
fn xal_t21c_find_self_anchor_loop(pents: Val, v: Val) -> Val {
    if pents.is_none() {
        None
    } else {
        let e = head(pents);
        let ts = tail(al_at(e, 3));
        if (pairp(ts) && tail(ts).is_none() && al_eq(head(head(ts)), v) && (tail(head(ts)) > 0)) {
            e
        } else {
            xal_t21c_find_self_anchor_loop(tail(pents), v)
        }
    }
}

/// Resolve the anchor for one length variable v, failing closed with C10 when unmodelled.
// local
fn xal_t21c_resolve_one_anchor(v: Val, pents: Val, ctx: String) -> (bool, Val) {
    let mod_at = xal_t21c_find_atomic_anchor(pents, v, true);
    if (!mod_at.is_none()) {
        cons(
            true,
            cons(vec![sym("atomic"), al_at(mod_at, 0), vec![al_at(mod_at, 2), al_at(mod_at, 0)]], None)
        )
    } else {
        let flt_at = xal_t21c_find_atomic_anchor(pents, v, None);
        if (!flt_at.is_none()) {
            cons(true, cons(vec![sym("float"), al_at(flt_at, 0), None], None))
        } else {
            let sa = xal_t21c_find_self_anchor(pents, v);
            if sa.is_none() {
                xal_t21c_c10(ctx, concat("length variable ", v.to_string(), " has no modelled anchor parameter"))
            } else {
                let pname = al_at(sa, 0);
                let op = al_at(sa, 2);
                let lin = al_at(sa, 3);
                let c0 = head(lin);
                let k = tail(head(tail(lin)));
                if (k > 1) {
                    xal_t21c_c10(ctx, concat("self-anchor for ", v.to_string(), " requires divisibility by ", k.to_string()))
                } else if op.is_none() {
                    xal_t21c_c10(ctx, concat("self-anchor for ", v.to_string(), " depends on an unmodelled float lane"))
                } else {
                    let lt = vec![op, pname];
                    let aexpr = (if (c0 == 0) { lt } else { (if (c0 > 0) { vec![sym("-"), lt, c0] } else { vec![sym("+"), lt, (0 - c0)] }) });
                    let req = (if (c0 > 0) { vec![vec![sym(">="), lt, c0]] } else { None });
                    cons(true, cons(vec![sym("self"), pname, aexpr], req))
                }
            }
        }
    }
}

/// Resolve anchors for all length variables in a signature.
// local
fn xal_t21c_build_anchors(lvs: Val, pents: Val, ctx: String, amap: HashMap<Val, Val>, reqs: Vec<Val>) -> (bool, Val) {
    if lvs.is_none() {
        cons(true, cons(amap, reverse(reqs)))
    } else {
        xal_let_ok(
            (r(xal_t21c_resolve_one_anchor(head(lvs), pents, ctx)))(),
            xal_t21c_build_anchors(tail(lvs), pents, ctx, map_put(amap, head(lvs), head(r)), xal_rev_append(tail(r), reqs))
        )
    }
}

/// Verify no variable in a canonical term list depends on a float-lane anchor.
// local
fn xal_t21c_check_no_float_anchor(ts: Val, amap: HashMap<Val, Val>, ctx: String) -> (bool, Val) {
    if ts.is_none() {
        cons(true, None)
    } else {
        let v = head(head(ts));
        let a = amap.get(v);
        if (a.is_none() || al_eq(al_at(a, 0), sym("float"))) {
            xal_t21c_c10(ctx, concat("length variable ", v.to_string(), " depends on an unmodelled float-lane anchor"))
        } else {
            xal_t21c_check_no_float_anchor(tail(ts), amap, ctx)
        }
    }
}

/// True when parameter entry e is the atomic or self anchor for its sole variable.
// local
fn xal_t21c_is_anchor_param_p(e: Val, amap: HashMap<Val, Val>) -> bool {
    let ts = tail(al_at(e, 3));
    let v = (if (pairp(ts) && tail(ts).is_none()) { head(head(ts)) } else { None });
    let a = (if v.is_none() { None } else { amap.get(v) });
    ((!a.is_none()) && al_eq(al_at(a, 1), al_at(e, 0)))
}

/// Emit implicit linear entry preconditions for each parameter length entry.
// local
fn xal_t21c_emit_param_facts(pents: Val, amap: HashMap<Val, Val>, ctx: String, acc: Vec<Val>) -> (bool, Val) {
    if pents.is_none() {
        cons(true, reverse(acc))
    } else {
        let e = head(pents);
        let pname = al_at(e, 0);
        let fam = al_at(e, 1);
        let op = al_at(e, 2);
        let lin = al_at(e, 3);
        let is_cmp = al_at(e, 4);
        if op.is_none() {
            if al_truthy(&(is_cmp)) {
                xal_t21c_c10(ctx, concat("compound length on unmodelled float lane ", fam))
            } else {
                xal_t21c_emit_param_facts(tail(pents), amap, ctx, acc)
            }
        } else if (tail(lin).is_none() && (!al_truthy(&(is_cmp)))) {
            xal_t21c_emit_param_facts(tail(pents), amap, ctx, acc)
        } else {
            xal_let_ok(
                (_f(xal_t21c_check_no_float_anchor(tail(lin), amap, ctx)))(),
                {
                    let expr = xal_t21c_subst_lin(lin, amap);
                    let acc1 = if al_truthy(&(xal_t21c_is_anchor_param_p(e, amap))) {
                        acc
                    } else {
                        cons(vec![sym("="), vec![op, pname], expr], acc)
                    };
                    let acc2 = if (al_truthy(&(xal_t21c_nonneg_syn_p(lin))) || al_truthy(&(xal_t21c_is_anchor_param_p(e, amap)))) {
                        acc1
                    } else {
                        cons(vec![sym(">="), expr, 0], acc1)
                    };
                    xal_t21c_emit_param_facts(tail(pents), amap, ctx, acc2)
                }
            )
        }
    }
}

/// Emit implicit return length obligation and any return-only L >= 0 entry guard.
// local
fn xal_t21c_emit_ret_facts(rawret: Val, ret_lin: Val, amap: HashMap<Val, Val>, ctx: String) -> (bool, Val) {
    if ret_lin.is_none() {
        cons(true, cons(None, None))
    } else {
        let parts = xal_t12_vec_type_parts(rawret);
        let fam = head(parts);
        let op = xal_t12_family_lenop(fam);
        let is_cmp = xal_t21c_lin_shape_p(tail(parts));
        if op.is_none() {
            xal_t21c_c10(ctx, concat("return length on unmodelled float lane ", fam))
        } else if (tail(ret_lin).is_none() && (!al_truthy(&(is_cmp)))) {
            cons(true, cons(None, None))
        } else {
            xal_let_ok(
                (_f(xal_t21c_check_no_float_anchor(tail(ret_lin), amap, ctx)))(),
                {
                    let expr = xal_t21c_subst_lin(ret_lin, amap);
                    let req = if al_truthy(&(xal_t21c_nonneg_syn_p(ret_lin))) {
                        None
                    } else {
                        vec![vec![sym(">="), expr, 0]]
                    };
                    let ens = vec![vec![sym("="), vec![op, sym("result")], expr]];
                    cons(true, cons(req, ens))
                }
            )
        }
    }
}

/// Whole-signature Pillar C length-fact builder called from xal-t12-pass when a compound length appears.
pub fn xal_t21c_vlen_sig_facts(names: Val, types: Val, rawret: Val, tparams: Val, ctx: String) -> (bool, Val) {
    let nest_msg = xal_t21c_check_no_nested(types, rawret, tparams);
    if (!nest_msg.is_none()) {
        cons(None, nest_msg)
    } else {
        xal_let_ok(
            (pents(xal_t21c_collect_param_lens(names, types, tparams, None)))(
                ret_lin(
                    {
                        let rp = xal_t12_vec_type_parts(rawret);
                        if rp.is_none() {
                            cons(true, None)
                        } else {
                            xal_t21c_parse_lin(tail(rp), tparams)
                        }
                    }
                )
            ),
            {
                let lvs = xal_t21c_collect_all_lvs(pents, ret_lin, None);
                let clash = xal_t21c_check_lv_clashes(lvs, types, rawret);
                if (!clash.is_none()) {
                    cons(None, clash)
                } else {
                    xal_let_ok(
                        (ar(xal_t21c_build_anchors(lvs, pents, ctx, HashMap::new(), None)))(
                            preqs(xal_t21c_emit_param_facts(pents, head(ar), ctx, None)),
                            rres(xal_t21c_emit_ret_facts(rawret, ret_lin, head(ar), ctx))
                        ),
                        cons(true, cons(xal_append_fast(tail(ar), xal_append_fast(preqs, head(rres))), tail(rres)))
                    )
                }
            }
        )
    }
}

/// Emit AVal definitions for vec-append, vec-push, vec-sub, vec-take, vec-drop and vec-tail.
// local
fn xal_emit_prelude_t21c_aval() -> String {
    bytes_concat(
        vec![
            "@[simp] def aVecAppend : AVal -> AVal -> AVal\n",
            "  | AVal.vec xs, AVal.vec ys => if xs.length + ys.length ≤ 33554432 then AVal.vec (xs ++ ys) else AVal.err \"oob\"\n",
            "  | AVal.i64vec xs, AVal.i64vec ys => if xs.length + ys.length ≤ 33554432 then AVal.i64vec (xs ++ ys) else AVal.err \"oob\"\n",
            "  | AVal.i32vec xs, AVal.i32vec ys => if xs.length + ys.length ≤ 134217724 then AVal.i32vec (xs ++ ys) else AVal.err \"oob\"\n",
            "  | AVal.u8vec xs, AVal.u8vec ys => if xs.length + ys.length ≤ 268435456 then AVal.u8vec (xs ++ ys) else AVal.err \"oob\"\n",
            "  | AVal.f32vec xs, AVal.f32vec ys => if xs.length + ys.length ≤ 134217724 then AVal.f32vec (xs ++ ys) else AVal.err \"oob\"\n",
            "  | AVal.f64vec xs, AVal.f64vec ys => if xs.length + ys.length ≤ 33554432 then AVal.f64vec (xs ++ ys) else AVal.err \"oob\"\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aVecPush : AVal -> AVal -> AVal\n",
            "  | AVal.vec xs, x => if xs.length + 1 ≤ 33554432 then AVal.vec (xs ++ [x]) else AVal.err \"oob\"\n",
            "  | AVal.i64vec xs, AVal.int n =>\n",
            "    if -9223372036854775808 ≤ n ∧ n ≤ 9223372036854775807 then\n",
            "      if xs.length + 1 ≤ 33554432 then AVal.i64vec (xs ++ [n]) else AVal.err \"oob\"\n",
            "    else AVal.err \"type\"\n",
            "  | AVal.i32vec xs, AVal.int n =>\n",
            "    if -2147483648 ≤ n ∧ n ≤ 2147483647 then\n",
            "      if xs.length + 1 ≤ 134217724 then AVal.i32vec (xs ++ [n]) else AVal.err \"oob\"\n",
            "    else AVal.err \"i32-range\"\n",
            "  | AVal.u8vec xs, AVal.int n =>\n",
            "    if 0 ≤ n ∧ n ≤ 255 then\n",
            "      if xs.length + 1 ≤ 268435456 then AVal.u8vec (xs ++ [n]) else AVal.err \"oob\"\n",
            "    else AVal.err \"u8-range\"\n",
            "  | AVal.f32vec xs, x =>\n",
            "    if aIsNum x then\n",
            "      if xs.length + 1 ≤ 134217724 then AVal.f32vec (xs ++ [aValToF32Bits x]) else AVal.err \"oob\"\n",
            "    else AVal.err \"type\"\n",
            "  | AVal.f64vec xs, x =>\n",
            "    if aIsNum x then\n",
            "      if xs.length + 1 ≤ 33554432 then AVal.f64vec (xs ++ [aValToF64Bits x]) else AVal.err \"oob\"\n",
            "    else AVal.err \"type\"\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aVecSub : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.vec xs, AVal.int lo, AVal.int hi =>\n",
            "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
            "  | AVal.i64vec xs, AVal.int lo, AVal.int hi =>\n",
            "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.i64vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
            "  | AVal.i32vec xs, AVal.int lo, AVal.int hi =>\n",
            "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.i32vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
            "  | AVal.u8vec xs, AVal.int lo, AVal.int hi =>\n",
            "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.u8vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
            "  | AVal.f32vec xs, AVal.int lo, AVal.int hi =>\n",
            "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.f32vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
            "  | AVal.f64vec xs, AVal.int lo, AVal.int hi =>\n",
            "    if 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length then AVal.f64vec ((xs.drop lo.toNat).take (hi - lo).toNat) else AVal.err \"oob\"\n",
            "  | _, _, _ => AVal.err \"type\"\n",
            "@[simp] def aVecTake (v k : AVal) : AVal := aVecSub v (AVal.int 0) k\n",
            "@[simp] def aVecDrop (v k : AVal) : AVal := aVecSub v k (aLen v)\n",
            "@[simp] def aVecTail (v : AVal) : AVal := aVecSub v (AVal.int 1) (aLen v)\n"
        ]
    )
}

/// Emit proved 0-sorry AVal length lemmas for aVecAppend, aVecPush and aVecSub.
// local
fn xal_emit_prelude_t21c_aval_lemmas() -> String {
    bytes_concat(
        vec![
            "theorem aVecAppend_vec_len (xs ys : List AVal) (h : xs.length + ys.length ≤ 33554432) :\n",
            "    aLen (aVecAppend (AVal.vec xs) (AVal.vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
            "  simp [aVecAppend, h, aLen]\n",
            "theorem aVecAppend_i64_len (xs ys : List Int) (h : xs.length + ys.length ≤ 33554432) :\n",
            "    aLen (aVecAppend (AVal.i64vec xs) (AVal.i64vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
            "  simp [aVecAppend, h, aLen]\n",
            "theorem aVecAppend_i32_len (xs ys : List Int) (h : xs.length + ys.length ≤ 134217724) :\n",
            "    aLen (aVecAppend (AVal.i32vec xs) (AVal.i32vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
            "  simp [aVecAppend, h, aLen]\n",
            "theorem aVecAppend_u8_len (xs ys : List Int) (h : xs.length + ys.length ≤ 268435456) :\n",
            "    aLen (aVecAppend (AVal.u8vec xs) (AVal.u8vec ys)) = AVal.int (Int.ofNat xs.length + Int.ofNat ys.length) := by\n",
            "  simp [aVecAppend, h, aLen]\n",
            "theorem aVecPush_vec_len (xs : List AVal) (x : AVal) (h : xs.length + 1 ≤ 33554432) :\n",
            "    aLen (aVecPush (AVal.vec xs) x) = AVal.int (Int.ofNat xs.length + 1) := by\n",
            "  simp [aVecPush, h, aLen]\n",
            "theorem aVecPush_i64_len (xs : List Int) (n : Int)\n",
            "    (hr : -9223372036854775808 ≤ n ∧ n ≤ 9223372036854775807) (h : xs.length + 1 ≤ 33554432) :\n",
            "    aLen (aVecPush (AVal.i64vec xs) (AVal.int n)) = AVal.int (Int.ofNat xs.length + 1) := by\n",
            "  simp [aVecPush, hr, h, aLen]\n",
            "theorem aVecPush_i32_len (xs : List Int) (n : Int)\n",
            "    (hr : -2147483648 ≤ n ∧ n ≤ 2147483647) (h : xs.length + 1 ≤ 134217724) :\n",
            "    aLen (aVecPush (AVal.i32vec xs) (AVal.int n)) = AVal.int (Int.ofNat xs.length + 1) := by\n",
            "  simp [aVecPush, hr, h, aLen]\n",
            "theorem aVecPush_u8_len (xs : List Int) (n : Int)\n",
            "    (hr : 0 ≤ n ∧ n ≤ 255) (h : xs.length + 1 ≤ 268435456) :\n",
            "    aLen (aVecPush (AVal.u8vec xs) (AVal.int n)) = AVal.int (Int.ofNat xs.length + 1) := by\n",
            "  simp [aVecPush, hr, h, aLen]\n",
            "theorem aVecSub_vec_len (xs : List AVal) (lo hi : Int)\n",
            "    (h : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length) :\n",
            "    aLen (aVecSub (AVal.vec xs) (AVal.int lo) (AVal.int hi)) = AVal.int (hi - lo) := by\n",
            "  simp only [Int.ofNat_eq_natCast] at h; simp [aVecSub, h, aLen]; omega\n",
            "theorem aVecSub_i64_len (xs : List Int) (lo hi : Int)\n",
            "    (h : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length) :\n",
            "    aLen (aVecSub (AVal.i64vec xs) (AVal.int lo) (AVal.int hi)) = AVal.int (hi - lo) := by\n",
            "  simp only [Int.ofNat_eq_natCast] at h; simp [aVecSub, h, aLen]; omega\n"
        ]
    )
}

/// Emit proof-carrying checked typed vector operations and @[simp] .length lemmas discharged by omega.
// local
fn xal_emit_prelude_t21c_checked() -> String {
    bytes_concat(
        vec![
            "def aVecAppendChecked {α : Type} (cap : Int) (xs ys : List α)\n",
            "    (_h_size : Int.ofNat xs.length + Int.ofNat ys.length ≤ cap := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
            "  xs ++ ys\n",
            "@[simp] theorem aVecAppendChecked_length {α : Type} (cap : Int) (xs ys : List α)\n",
            "    (h : Int.ofNat xs.length + Int.ofNat ys.length ≤ cap) :\n",
            "    (aVecAppendChecked cap xs ys h).length = xs.length + ys.length := by\n",
            "  simp [aVecAppendChecked]\n",
            "def aVecPushChecked {α : Type} (cap : Int) (xs : List α) (x : α)\n",
            "    (_h_size : Int.ofNat xs.length + 1 ≤ cap := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
            "  xs ++ [x]\n",
            "@[simp] theorem aVecPushChecked_length {α : Type} (cap : Int) (xs : List α) (x : α)\n",
            "    (h : Int.ofNat xs.length + 1 ≤ cap) :\n",
            "    (aVecPushChecked cap xs x h).length = xs.length + 1 := by\n",
            "  simp [aVecPushChecked]\n",
            "def aVecPushIntChecked (cap lo hi : Int) (xs : List Int) (x : Int)\n",
            "    (_h_size : Int.ofNat xs.length + 1 ≤ cap := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega))\n",
            "    (_h_elem : lo ≤ x ∧ x ≤ hi := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List Int :=\n",
            "  xs ++ [x]\n",
            "@[simp] theorem aVecPushIntChecked_length (cap lo hi : Int) (xs : List Int) (x : Int)\n",
            "    (hs : Int.ofNat xs.length + 1 ≤ cap) (he : lo ≤ x ∧ x ≤ hi) :\n",
            "    (aVecPushIntChecked cap lo hi xs x hs he).length = xs.length + 1 := by\n",
            "  simp [aVecPushIntChecked]\n",
            "def aVecSubChecked {α : Type} (xs : List α) (lo hi : Int)\n",
            "    (_h_bounds : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
            "  (xs.drop lo.toNat).take (hi - lo).toNat\n",
            "@[simp] theorem aVecSubChecked_length {α : Type} (xs : List α) (lo hi : Int)\n",
            "    (h : 0 ≤ lo ∧ lo ≤ hi ∧ hi ≤ Int.ofNat xs.length) :\n",
            "    (aVecSubChecked xs lo hi h).length = (hi - lo).toNat := by\n",
            "  simp only [aVecSubChecked, List.length_take, List.length_drop]; simp only [Int.ofNat_eq_natCast] at *; omega\n",
            "def aVecTakeChecked {α : Type} (xs : List α) (k : Int)\n",
            "    (_h_bounds : 0 ≤ k ∧ k ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
            "  xs.take k.toNat\n",
            "@[simp] theorem aVecTakeChecked_length {α : Type} (xs : List α) (k : Int)\n",
            "    (h : 0 ≤ k ∧ k ≤ Int.ofNat xs.length) :\n",
            "    (aVecTakeChecked xs k h).length = k.toNat := by\n",
            "  simp only [aVecTakeChecked, List.length_take]; simp only [Int.ofNat_eq_natCast] at *; omega\n",
            "def aVecDropChecked {α : Type} (xs : List α) (k : Int)\n",
            "    (_h_bounds : 0 ≤ k ∧ k ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
            "  xs.drop k.toNat\n",
            "@[simp] theorem aVecDropChecked_length {α : Type} (xs : List α) (k : Int)\n",
            "    (h : 0 ≤ k ∧ k ≤ Int.ofNat xs.length) :\n",
            "    (aVecDropChecked xs k h).length = xs.length - k.toNat := by\n",
            "  simp only [aVecDropChecked, List.length_drop]\n",
            "def aVecTailChecked {α : Type} (xs : List α)\n",
            "    (_h_nonempty : 1 ≤ Int.ofNat xs.length := by first | omega | ((try simp [Int.ofNat_eq_natCast]); (try simp_all [Int.ofNat_eq_natCast]); all_goals omega)) : List α :=\n",
            "  xs.drop 1\n",
            "@[simp] theorem aVecTailChecked_length {α : Type} (xs : List α)\n",
            "    (h : 1 ≤ Int.ofNat xs.length) :\n",
            "    (aVecTailChecked xs h).length = xs.length - 1 := by\n",
            "  simp only [aVecTailChecked, List.length_drop]\n"
        ]
    )
}

/// Concatenates all Pillar C prelude definitions and proved 0-sorry lemmas.
pub fn xal_emit_prelude_t21c() -> String {
    bytes_concat(
        vec![
            xal_emit_prelude_t21c_aval(),
            xal_emit_prelude_t21c_aval_lemmas(),
            xal_emit_prelude_t21c_checked()
        ]
    )
}

/// Export list of all Pillar C prelude declarations re-exported into each self-test namespace.
pub fn xal_emit_prelude_t21c_exports() -> String {
    bytes_concat(
        vec![
            " aVecAppend aVecPush aVecSub aVecTake aVecDrop aVecTail ",
            "aVecAppend_vec_len aVecAppend_i64_len aVecAppend_i32_len aVecAppend_u8_len ",
            "aVecPush_vec_len aVecPush_i64_len aVecPush_i32_len aVecPush_u8_len ",
            "aVecSub_vec_len aVecSub_i64_len ",
            "aVecAppendChecked aVecAppendChecked_length aVecPushChecked aVecPushChecked_length ",
            "aVecPushIntChecked aVecPushIntChecked_length aVecSubChecked aVecSubChecked_length ",
            "aVecTakeChecked aVecTakeChecked_length aVecDropChecked aVecDropChecked_length ",
            "aVecTailChecked aVecTailChecked_length"
        ]
    )
}

/// True when a typed function body contains a proof-carrying Pillar C checked vector call.
pub fn xal_t21c_checked_body_p(s: String) -> bool {
    al_or(
        xal_str_contains_p(s, "aVecAppendChecked"),
        || al_or(
            xal_str_contains_p(s, "aVecPushChecked"),
            || al_or(
                xal_str_contains_p(s, "aVecPushIntChecked"),
                || al_or(
                    xal_str_contains_p(s, "aVecSubChecked"),
                    || al_or(
                        xal_str_contains_p(s, "aVecTakeChecked"),
                        || al_or(xal_str_contains_p(s, "aVecDropChecked"), || xal_str_contains_p(s, "aVecTailChecked"))
                    )
                )
            )
        )
    )
}

/// True when op is one of the six Wave-T21 Pillar C vector builtins.
pub fn xal_t21c_vecx_op_p(op: Val) -> bool {
    (
        al_eq(op, sym("vec-append")) ||
        (
            al_eq(op, sym("vec-push")) ||
            (
                al_eq(op, sym("vec-sub")) ||
                (al_eq(op, sym("vec-take")) || (al_eq(op, sym("vec-drop")) || al_eq(op, sym("vec-tail"))))
            )
        )
    )
}

/// Maximum runtime vector length cap for a typed vector kind, or 0 for unmodelled/non-vector kinds.
// local
fn xal_t21c_kind_cap(k: Val) -> i64 {
    if (al_eq(k, sym("i64vec")) || al_eq(k, sym("bvec"))) {
        xal_i64vec_max_len()
    } else if (al_eq(k, sym("i32vec")) || al_eq(k, sym("f32vec"))) {
        xal_i32vec_max_len()
    } else if al_eq(k, sym("u8vec")) {
        xal_u8vec_max_len()
    } else {
        0
    }
}

/// True when k is one of the five modelled typed-vector kinds (f64vec fails closed with C10).
// local
fn xal_t21c_modelled_vec_kind_p(k: Val) -> bool {
    (
        al_eq(k, sym("i64vec")) ||
        (
            al_eq(k, sym("i32vec")) ||
            (al_eq(k, sym("u8vec")) || (al_eq(k, sym("f32vec")) || al_eq(k, sym("bvec"))))
        )
    )
}

/// Translate a subexpression in either contract mode (in-c = t) or typed-body mode (in-c = nil).
// local
fn xal_t21c_sub(e: Val, vt: Val, tsigs: Val, tenv: Val, exp_k: Val, in_c: bool) -> Val {
    if al_truthy(&(in_c)) {
        xal_contract_term(e, vt, tsigs, tenv, exp_k)
    } else {
        xal_typed_expr(e, vt, tsigs, tenv, None, exp_k)
    }
}

/// Lower (vec-push v x) onto the exact checked helper for each vector family.
// local
fn xal_t21c_lower_push(v_expr: Val, x_expr: Val, rv: Val, vt: Val, tsigs: Val, tenv: Val, in_c: bool) -> Val {
    let vk = head(rv);
    let vs = tail(rv);
    if al_eq(vk, sym("i64vec")) {
        let rx = xal_t21c_sub(x_expr, vt, tsigs, tenv, sym("int"), in_c);
        if (rx.is_none() || (!(al_truthy(&(xaln_tag_p(rx, sym("int"))))))) {
            None
        } else if al_truthy(&(xal_fix61_expr_p(x_expr, vt))) {
            cons(sym("i64vec"), concat("(aVecPushChecked 33554432 ", vs, " ", tail(rx), ")"))
        } else {
            cons(
                sym("i64vec"),
                concat("(aVecPushIntChecked 33554432 (-9223372036854775808) 9223372036854775807 ", vs, " ", tail(rx), ")")
            )
        }
    } else if al_eq(vk, sym("i32vec")) {
        let rx = xal_t21c_sub(x_expr, vt, tsigs, tenv, sym("int"), in_c);
        if (rx.is_none() || (!(al_truthy(&(xaln_tag_p(rx, sym("int"))))))) {
            None
        } else {
            cons(
                sym("i32vec"),
                concat("(aVecPushIntChecked 134217724 (-2147483648) 2147483647 ", vs, " ", tail(rx), ")")
            )
        }
    } else if al_eq(vk, sym("u8vec")) {
        let rx = xal_t21c_sub(x_expr, vt, tsigs, tenv, sym("int"), in_c);
        if (rx.is_none() || (!(al_truthy(&(xaln_tag_p(rx, sym("int"))))))) {
            None
        } else {
            cons(sym("u8vec"), concat("(aVecPushIntChecked 268435456 0 255 ", vs, " ", tail(rx), ")"))
        }
    } else if al_eq(vk, sym("f32vec")) {
        let fx = if al_truthy(&(in_c)) {
            xal_contract_as_float(x_expr, vt, tsigs, tenv)
        } else {
            xal_typed_as_float(x_expr, vt, tsigs, tenv)
        };
        if fx.is_none() {
            None
        } else {
            cons(sym("f32vec"), concat("(aVecPushChecked 134217724 ", vs, " (aF32Cast ", fx, "))"))
        }
    } else if al_eq(vk, sym("bvec")) {
        let rx = xal_t21c_sub(x_expr, vt, tsigs, tenv, None, in_c);
        if rx.is_none() {
            None
        } else {
            let bx = xal_t18_box(head(rx), tail(rx));
            if bx.is_none() {
                None
            } else {
                cons(sym("bvec"), concat("(aVecPushChecked 33554432 ", vs, " ", bx, ")"))
            }
        }
    } else {
        None
    }
}

/// Lower any of the six Pillar C vector builtins in typed expressions or contract terms.
pub fn xal_t21c_typed_expr(hd: Symbol, args: Val, alen: i64, vt: Val, tsigs: Val, tenv: Val, in_c: bool) -> Val {
    if (al_eq(hd, sym("vec-append")) && (alen == 2)) {
        let ra = xal_t21c_sub(nth(0, args), vt, tsigs, tenv, None, in_c);
        let rb = xal_t21c_sub(nth(1, args), vt, tsigs, tenv, None, in_c);
        if ((!ra.is_none()) &&
            (!rb.is_none()) &&
            al_eq(head(ra), head(rb)) &&
            al_truthy(&(xal_t21c_modelled_vec_kind_p(head(ra))))) {
            cons(
                head(ra),
                concat("(aVecAppendChecked ", xal_t21c_kind_cap(head(ra)).to_string(), " ", tail(ra), " ", tail(rb), ")")
            )
        } else {
            None
        }
    } else if (al_eq(hd, sym("vec-push")) && (alen == 2)) {
        let rv = xal_t21c_sub(nth(0, args), vt, tsigs, tenv, None, in_c);
        if rv.is_none() {
            None
        } else {
            xal_t21c_lower_push(nth(0, args), nth(1, args), rv, vt, tsigs, tenv, in_c)
        }
    } else if (al_eq(hd, sym("vec-sub")) && (alen == 3)) {
        let rv = xal_t21c_sub(nth(0, args), vt, tsigs, tenv, None, in_c);
        let rlo = xal_t21c_sub(nth(1, args), vt, tsigs, tenv, sym("int"), in_c);
        let rhi = xal_t21c_sub(nth(2, args), vt, tsigs, tenv, sym("int"), in_c);
        if ((!rv.is_none()) &&
            al_truthy(&(xal_t21c_modelled_vec_kind_p(head(rv)))) &&
            (!rlo.is_none()) &&
            al_truthy(&(xaln_tag_p(rlo, sym("int")))) &&
            (!rhi.is_none()) &&
            al_truthy(&(xaln_tag_p(rhi, sym("int"))))) {
            cons(head(rv), concat("(aVecSubChecked ", tail(rv), " ", tail(rlo), " ", tail(rhi), ")"))
        } else {
            None
        }
    } else if ((al_eq(hd, sym("vec-take")) || al_eq(hd, sym("vec-drop"))) && (alen == 2)) {
        let rv = xal_t21c_sub(nth(0, args), vt, tsigs, tenv, None, in_c);
        let rk = xal_t21c_sub(nth(1, args), vt, tsigs, tenv, sym("int"), in_c);
        if ((!rv.is_none()) &&
            al_truthy(&(xal_t21c_modelled_vec_kind_p(head(rv)))) &&
            (!rk.is_none()) &&
            al_truthy(&(xaln_tag_p(rk, sym("int"))))) {
            cons(
                head(rv),
                concat("(", (if al_eq(hd, sym("vec-take")) { "aVecTakeChecked" } else { "aVecDropChecked" }), " ", tail(rv), " ", tail(rk), ")")
            )
        } else {
            None
        }
    } else if (al_eq(hd, sym("vec-tail")) && (alen == 1)) {
        let rv = xal_t21c_sub(nth(0, args), vt, tsigs, tenv, None, in_c);
        if ((!rv.is_none()) && al_truthy(&(xal_t21c_modelled_vec_kind_p(head(rv))))) {
            cons(head(rv), concat("(aVecTailChecked ", tail(rv), ")"))
        } else {
            None
        }
    } else {
        None
    }
}

/// Infer the vector kind of a simple expression during the standalone safety audit.
// local
fn xal_t21c_audit_vec_kind(e: Val, vt: Val) -> Val {
    if symbolp(e) {
        vt.get(e)
    } else if (pairp(e) && al_truthy(&(xal_proper_list_p(e))) && symbolp(head(e))) {
        let h = head(e);
        if (al_eq(h, sym("i64-vec-make")) ||
            al_eq(h, sym("i64-vec-from-list")) ||
            al_eq(h, sym("i64-vec-set"))) {
            sym("i64vec")
        } else if (al_eq(h, sym("i32-vec-make")) ||
            al_eq(h, sym("i32-vec-from-list")) ||
            al_eq(h, sym("i32-vec-set")) ||
            al_eq(h, sym("i32-vec-add"))) {
            sym("i32vec")
        } else if (al_eq(h, sym("u8-vec-make")) ||
            al_eq(h, sym("u8-vec-from-list")) ||
            al_eq(h, sym("u8-vec-set")) ||
            al_eq(h, sym("u8-vec-set-u16")) ||
            al_eq(h, sym("u8-vec-set-u32")) ||
            al_eq(h, sym("u8-vec-set-u56")) ||
            al_eq(h, sym("u8-vec-copy")) ||
            al_eq(h, sym("u8-vec-fill"))) {
            sym("u8vec")
        } else if (al_eq(h, sym("f32-vec-make")) ||
            al_eq(h, sym("f32-vec-from-list")) ||
            al_eq(h, sym("f32-vec-set")) ||
            al_eq(h, sym("f32-vec-add")) ||
            al_eq(h, sym("f32-vec-scale"))) {
            sym("f32vec")
        } else if (al_eq(h, sym("f64-vec-make")) ||
            al_eq(h, sym("f64-vec-from-list")) ||
            al_eq(h, sym("f64-vec-set"))) {
            sym("f64vec")
        } else if (al_truthy(&(xal_t21c_vecx_op_p(h))) && pairp(tail(e))) {
            xal_t21c_audit_vec_kind(head(tail(e)), vt)
        } else {
            None
        }
    } else {
        None
    }
}

/// Standalone safety audit for Pillar C vector builtins: fail closed C10 on f64-vec and obvious mismatches.
pub fn xal_t21c_audit_vecx_expr(hd: Symbol, args: Val, vt: Val, fn_name: String) -> (bool, Val) {
    let k0 = (if pairp(args) { xal_t21c_audit_vec_kind(nth(0, args), vt) } else { None });
    let k1 = if (pairp(args) && pairp(tail(args))) {
        xal_t21c_audit_vec_kind(nth(1, args), vt)
    } else {
        None
    };
    if (al_eq(k0, sym("f64vec")) || (al_eq(hd, sym("vec-append")) && al_eq(k1, sym("f64vec")))) {
        xal_t21c_c10(fn_name, "f64-vec is an unmodelled float lane")
    } else if (al_eq(hd, sym("vec-append")) && (!k0.is_none()) && (!k1.is_none()) && (!(al_eq(k0, k1)))) {
        cons(
            None,
            concat("Lean verify error: vec-append family mismatch in ", fn_name, ": ", k0.to_string(), " vs ", k1.to_string())
        )
    } else if (al_eq(hd, sym("vec-push")) &&
        pairp(tail(args)) &&
        (al_eq(k0, sym("i64vec")) ||
            al_eq(k0, sym("i32vec")) ||
            al_eq(k0, sym("u8vec")) ||
            al_eq(k0, sym("f32vec"))) &&
        (stringp(nth(1, args)) || (nth(1, args)).is_none() || al_eq(nth(1, args), true))) {
        cons(
            None,
            concat("Lean verify error: vec-push element type mismatch in ", fn_name, " for ", k0.to_string())
        )
    } else {
        cons(true, None)
    }
}

/// Propagate exact constant length for literal-length return checks (xal-expr-exact-vec-len).
pub fn xal_t21c_exact_vec_len(hd: Symbol, args: Val, vt: Val, tsigs: Val) -> Val {
    let alen = xal_proper_list_len(args);
    if (al_eq(hd, sym("vec-append")) && (alen == 2)) {
        let la = xal_expr_exact_vec_len(nth(0, args), vt, tsigs);
        let lb = xal_expr_exact_vec_len(nth(1, args), vt, tsigs);
        if ((!la.is_none()) && (!lb.is_none())) {
            (la + lb)
        } else {
            None
        }
    } else if (al_eq(hd, sym("vec-push")) && (alen == 2)) {
        let lv = xal_expr_exact_vec_len(nth(0, args), vt, tsigs);
        if (!lv.is_none()) {
            (lv + 1)
        } else {
            None
        }
    } else if (al_eq(hd, sym("vec-sub")) && (alen == 3)) {
        let lv = xal_expr_exact_vec_len(nth(0, args), vt, tsigs);
        let lo = xal_expr_ibound(nth(1, args), vt);
        let hi = xal_expr_ibound(nth(2, args), vt);
        if ((!lv.is_none()) &&
            (!head(lo).is_none()) &&
            (head(lo) == tail(lo)) &&
            (!head(hi).is_none()) &&
            (head(hi) == tail(hi)) &&
            (head(lo) >= 0) &&
            (head(lo) <= head(hi)) &&
            (head(hi) <= lv)) {
            (head(hi) - head(lo))
        } else {
            None
        }
    } else if (al_eq(hd, sym("vec-take")) && (alen == 2)) {
        let lv = xal_expr_exact_vec_len(nth(0, args), vt, tsigs);
        let kb = xal_expr_ibound(nth(1, args), vt);
        if ((!lv.is_none()) &&
            (!head(kb).is_none()) &&
            (head(kb) == tail(kb)) &&
            (head(kb) >= 0) &&
            (head(kb) <= lv)) {
            head(kb)
        } else {
            None
        }
    } else if (al_eq(hd, sym("vec-drop")) && (alen == 2)) {
        let lv = xal_expr_exact_vec_len(nth(0, args), vt, tsigs);
        let kb = xal_expr_ibound(nth(1, args), vt);
        if ((!lv.is_none()) &&
            (!head(kb).is_none()) &&
            (head(kb) == tail(kb)) &&
            (head(kb) >= 0) &&
            (head(kb) <= lv)) {
            (lv - head(kb))
        } else {
            None
        }
    } else if (al_eq(hd, sym("vec-tail")) && (alen == 1)) {
        let lv = xal_expr_exact_vec_len(nth(0, args), vt, tsigs);
        if ((!lv.is_none()) && (lv >= 1)) {
            (lv - 1)
        } else {
            None
        }
    } else {
        None
    }
}

/// Compute (min-len . exact-len) for Pillar C vector builtins in xal-vec-known-len-range.
pub fn xal_t21c_vec_known_len_range(hd: Symbol, args: Val, vt: Val) -> (Val, Val) {
    let alen = xal_proper_list_len(args);
    if (al_eq(hd, sym("vec-append")) && (alen == 2)) {
        let ra = xal_vec_known_len_range(nth(0, args), vt);
        let rb = xal_vec_known_len_range(nth(1, args), vt);
        cons(
            (head(ra) + head(rb)),
            (if ((!tail(ra).is_none()) && (!tail(rb).is_none())) { (tail(ra) + tail(rb)) } else { None })
        )
    } else if (al_eq(hd, sym("vec-push")) && (alen == 2)) {
        let rv = xal_vec_known_len_range(nth(0, args), vt);
        cons((head(rv) + 1), (if (!tail(rv).is_none()) { (tail(rv) + 1) } else { None }))
    } else if (al_eq(hd, sym("vec-tail")) && (alen == 1)) {
        let rv = xal_vec_known_len_range(nth(0, args), vt);
        cons(
            (if (head(rv) >= 1) { (head(rv) - 1) } else { 0 }),
            (if ((!tail(rv).is_none()) && (tail(rv) >= 1)) { (tail(rv) - 1) } else { None })
        )
    } else {
        cons(0, None)
    }
}

