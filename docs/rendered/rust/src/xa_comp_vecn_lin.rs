// [Alien pure view (rust) | 120 fns, 0 structs | 0 effectful]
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

/// Identifies the compound slot; atomic counts and type parameter terms are unchanged.
pub fn xa_vlin_p(x: Val) -> Val {
    (pairp(x) && (head(x) == "lin"))
}

/// Gives every variable an identity independent of its diagnostic spelling.
pub fn xa_vlin_key(v: Val) -> Val {
    if al_truthy(&(xa_vecn_len_var_p(v))) {
        let k = xa_gtyp_uv_key(nth(1, v));
        concat((if numberp(k) { "un:" } else { "us:" }), k.to_string())
    } else if al_truthy(&(xa_vecn_len_rigid_p(v))) {
        concat("r:", xa_std_format_sexp(nth(1, v)))
    } else {
        concat("s:", v)
    }
}

/// Expands a valid slot into its constant and coefficient list for bounded arithmetic.
pub fn xa_vlin_parts(x: Val) -> Val {
    if al_truthy(&(xa_vlin_p(x))) {
        tail(x)
    } else if al_truthy(&(xa_vecn_int_lit_p(x))) {
        vec![x, None]
    } else if (stringp(x) || al_truthy(&(xa_vecn_len_var_p(x))) || al_truthy(&(xa_vecn_len_rigid_p(x)))) {
        vec![0, vec![cons(x, 1)]]
    } else {
        None
    }
}

/// Checks signed bounds without negating an arbitrary input first.
pub fn xa_vlin_in_bound_p(x: Val, lim: Val) -> Val {
    (if al_truthy(&(xa_vecn_int_lit_p(x))) { ((x >= (0 - lim)) && (x <= lim)) } else { None })
}

/// Adds signed coefficients by identity and drops zero terms immediately; `vk` is `v`'s identity key, computed once
/// per insertion by the caller rather than on every step of the sorted walk.
pub fn xa_vlin_insert(v: Val, vk: Val, c: Val, ts: Val, acc: Val) -> Val {
    if (c == 0) {
        cons(true, xa_append_fast(reverse(acc), ts))
    } else if ts.is_none() {
        cons(true, reverse(cons(cons(v, c), acc)))
    } else {
        let e = head(ts);
        let ek = xa_vlin_key(head(e));
        if al_truthy(&(xa_rec_str_lt(vk, ek))) {
            cons(true, xa_append_fast(reverse(cons(cons(v, c), acc)), ts))
        } else if al_truthy(&(xa_rec_str_lt(ek, vk))) {
            xa_vlin_insert(v, vk, c, tail(ts), cons(e, acc))
        } else {
            let n = (c + tail(e));
            if (xa_vlin_in_bound_p(n, 1073741824)).is_none() {
                None
            } else if (n == 0) {
                cons(true, xa_append_fast(reverse(acc), tail(ts)))
            } else {
                cons(true, xa_append_fast(reverse(cons(cons(v, n), acc)), tail(ts)))
            }
        }
    }
}

/// Merges a bounded list of terms; a tagged result distinguishes cancellation from overflow.
pub fn xa_vlin_insert_all(xs: Val, ts: Val) -> Val {
    if xs.is_none() {
        cons(true, ts)
    } else {
        let v = head(head(xs));
        let c = tail(head(xs));
        let r = if al_truthy(&(xa_vlin_in_bound_p(c, 1073741824))) {
            xa_vlin_insert(v, xa_vlin_key(v), c, ts, None)
        } else {
            None
        };
        if r.is_none() {
            None
        } else {
            xa_vlin_insert_all(tail(xs), tail(r))
        }
    }
}

/// Checks the canonical coefficient budget after cancellations have been folded.
pub fn xa_vlin_coeffs_in_bound_p(ts: Val, lim: Val) -> Val {
    if ts.is_none() {
        true
    } else if al_truthy(&(xa_vlin_in_bound_p(tail(head(ts)), lim))) {
        xa_vlin_coeffs_in_bound_p(tail(ts), lim)
    } else {
        None
    }
}

/// Collapses a canonical coefficient list to an atomic slot whenever possible.
pub fn xa_vlin_collapse(c: Val, ts: Val) -> Val {
    if ts.is_none() {
        c
    } else if ((c == 0) && tail(ts).is_none() && (tail(head(ts)) == 1)) {
        head(head(ts))
    } else {
        vec!["lin", c, ts]
    }
}

/// Canonicalizes a sum, widening rather than returning an over-budget inferred slot.
pub fn xa_vlin_pack(c: Val, terms: Val) -> Val {
    if (al_truthy(&(xa_vlin_in_bound_p(c, 1048576))) && (xa_list_len(terms) <= 16)) {
        let r = xa_vlin_insert_all(terms, None);
        if (al_truthy(&(r)) && al_truthy(&(xa_vlin_coeffs_in_bound_p(tail(r), 1048576)))) {
            xa_vlin_collapse(c, tail(r))
        } else {
            None
        }
    } else {
        None
    }
}

/// Scales already bounded work terms; no unchecked wide multiplication can reach the compiler.
pub fn xa_vlin_scale_terms(ts: Val, k: Val, acc: Val) -> Val {
    if ts.is_none() {
        cons(true, reverse(acc))
    } else {
        let n = (k * tail(head(ts)));
        if al_truthy(&(xa_vlin_in_bound_p(n, 1073741824))) {
            xa_vlin_scale_terms(tail(ts), k, (if (n == 0) { acc } else { cons(cons(head(head(ts)), n), acc) }))
        } else {
            None
        }
    }
}

/// Combines work forms before imposing the final canonical scale limit.
pub fn xa_vlin_work_add(a: Val, b: Val) -> Val {
    if (al_truthy(&(a)) && al_truthy(&(b))) {
        let c = (head(a) + head(b));
        let r = xa_vlin_insert_all(nth(1, b), nth(1, a));
        if (al_truthy(&(r)) &&
            al_truthy(&(xa_vlin_in_bound_p(c, 1073741824))) &&
            (xa_list_len(tail(r)) <= 16)) {
            vec![c, tail(r)]
        } else {
            None
        }
    } else {
        None
    }
}

/// Scales a work form within the intermediate limit, not the final declaration limit.
pub fn xa_vlin_work_scale(a: Val, k: Val) -> Val {
    if (al_truthy(&(a)) && al_truthy(&(xa_vlin_in_bound_p(k, 1073741824)))) {
        let c = (head(a) * k);
        let r = xa_vlin_scale_terms(nth(1, a), k, None);
        if (al_truthy(&(r)) && al_truthy(&(xa_vlin_in_bound_p(c, 1073741824)))) {
            vec![c, tail(r)]
        } else {
            None
        }
    } else {
        None
    }
}

/// Reifies a work result only when it is small enough to remain a static slot.
pub fn xa_vlin_work_slot(w: Val) -> Val {
    if (al_truthy(&(w)) &&
        al_truthy(&(xa_vlin_in_bound_p(head(w), 1048576))) &&
        al_truthy(&(xa_vlin_coeffs_in_bound_p(nth(1, w), 1048576)))) {
        xa_vlin_collapse(head(w), nth(1, w))
    } else {
        None
    }
}

/// Computes a bounded affine sum for length inference.
pub fn xa_vlin_add(a: Val, b: Val) -> Val {
    xa_vlin_work_slot(xa_vlin_work_add(xa_vlin_parts(a), xa_vlin_parts(b)))
}

/// Computes a bounded affine difference for inference and entailment.
pub fn xa_vlin_sub(a: Val, b: Val) -> Val {
    xa_vlin_work_slot(xa_vlin_work_add(xa_vlin_parts(a), xa_vlin_work_scale(xa_vlin_parts(b), -1)))
}

/// Computes a bounded affine multiple for length inference.
pub fn xa_vlin_scale(a: Val, k: Val) -> Val {
    xa_vlin_work_slot(xa_vlin_work_scale(xa_vlin_parts(a), k))
}

/// C7 keeps budget failures identical across the parser and canonicalizer.
pub fn xa_vlin_budget_error(expr: Val) -> Val {
    panic!("{}", concat("Type error: length ", concat(xa_std_format_sexp(expr), " exceeds the length budget")));
}

/// Names a negative literal or folded constant in a C1 diagnostic.
pub fn xa_vlin_negative_error(n: Val) -> Val {
    panic!("{}", concat("Type error: length ", concat(n.to_string(), " is negative")));
}

/// Scans operand nodes and source variable names, even variables that later cancel.
pub fn xa_vlin_scan(pending: Val, count: Val, names: Val, expr: Val, signed: Val) -> Val {
    if pending.is_none() {
        let ks = xa_avl_keys_stk(vec![names], None);
        if (xa_list_len(ks) > 8) {
            xa_vlin_budget_error(expr)
        } else {
            ks
        }
    } else if ((count >= 32) || (tail(head(pending)) > 8)) {
        xa_vlin_budget_error(expr)
    } else {
        let node = head(head(pending));
        let depth = tail(head(pending));
        let r = tail(pending);
        let nm = xa_vecn_len_sym_name(node);
        if (pairp(node) && al_truthy(&(xa_proper_list_p(node)))) {
            xa_vlin_scan(xa_vlin_push_nodes(tail(node), (depth + 1), r), (count + 1), names, expr, signed)
        } else if (al_truthy(&(xa_vecn_int_lit_p(node))) && (!al_truthy(&(signed))) && (node < 0)) {
            xa_vlin_negative_error(node)
        } else {
            xa_vlin_scan(r, (count + 1), (if al_truthy(&(nm)) { xa_avl_put(nm, true, names) } else { names }), expr, signed)
        }
    }
}

/// Adds the operands of one application to the bounded parser worklist.
pub fn xa_vlin_push_nodes(xs: Val, depth: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_vlin_push_nodes(tail(xs), depth, cons(cons(head(xs), depth), acc))
    }
}

/// Normalizes a subexpression while preserving the larger intermediate limit.
pub fn xa_vlin_parse_work(x: Val, expr: Val, signed: Val) -> Val {
    let nm = xa_vecn_len_sym_name(x);
    if al_truthy(&(xa_vlin_in_bound_p(x, 1048576))) {
        vec![x, None]
    } else if al_truthy(&(xa_vecn_int_lit_p(x))) {
        xa_vlin_budget_error(expr)
    } else if al_truthy(&(nm)) {
        vec![0, vec![cons(nm, 1)]]
    } else if (pairp(x) && al_truthy(&(xa_proper_list_p(x)))) {
        xa_vlin_parse_op(x, expr, signed)
    } else {
        panic!("{}", concat("Type error: ", concat(xa_std_format_sexp(x), " is not a length operator; lengths use +, - and * by an integer literal")));
    }
}

/// Reduces a variadic sum after syntactic arity has been checked.
pub fn xa_vlin_parse_sum(xs: Val, w: Val, expr: Val, signed: Val) -> Val {
    if (xs.is_none() || w.is_none()) {
        w
    } else {
        xa_vlin_parse_sum(tail(xs), xa_vlin_work_add(w, xa_vlin_parse_work(head(xs), expr, signed)), expr, signed)
    }
}

/// Enforces the only three operations permitted in a vector length expression.
pub fn xa_vlin_parse_op(x: Val, expr: Val, signed: Val) -> Val {
    let op = head(x).to_string();
    let xs = tail(x);
    let n = xa_list_len(xs);
    if (op == "+") {
        if ((n >= 2) && (n <= 8)) {
            xa_vlin_parse_sum(xs, vec![0, None], expr, signed)
        } else {
            xa_vlin_budget_error(expr)
        }
    } else if (op == "-") {
        if (n == 2) {
            xa_vlin_work_add(xa_vlin_parse_work(head(xs), expr, signed), xa_vlin_work_scale(xa_vlin_parse_work(nth(1, xs), expr, signed), -1))
        } else {
            xa_vlin_budget_error(expr)
        }
    } else if (op == "*") {
        if (!(n == 2)) {
            xa_vlin_budget_error(expr)
        } else if al_truthy(&(xa_vlin_in_bound_p(head(xs), 1048576))) {
            xa_vlin_work_scale(xa_vlin_parse_work(nth(1, xs), expr, signed), head(xs))
        } else if al_truthy(&(xa_vlin_in_bound_p(nth(1, xs), 1048576))) {
            xa_vlin_work_scale(xa_vlin_parse_work(head(xs), expr, signed), nth(1, xs))
        } else if (al_truthy(&(xa_vecn_int_lit_p(head(xs)))) || al_truthy(&(xa_vecn_int_lit_p(nth(1, xs))))) {
            xa_vlin_budget_error(expr)
        } else {
            panic!("{}", concat("Type error: nonlinear length ", concat(xa_std_format_sexp(x), ": a length may multiply a variable only by a non-negative integer literal")));
        }
    } else {
        panic!("{}", concat("Type error: ", concat(op, " is not a length operator; lengths use +, - and * by an integer literal")));
    }
}

/// Parses a declaration and retains its original variables for declaration and role checks.
pub fn xa_vlin_parse_data(expr: Val, signed: Val) -> Val {
    let names = xa_vlin_scan(vec![cons(expr, 1)], 0, None, expr, signed);
    let slot = xa_vlin_work_slot(xa_vlin_parse_work(expr, expr, signed));
    if slot.is_none() {
        xa_vlin_budget_error(expr)
    } else if ((!al_truthy(&(signed))) && numberp(slot) && (slot < 0)) {
        xa_vlin_negative_error(slot)
    } else {
        vec![slot, names]
    }
}

/// Normalizes a surface length with the declaration grammar and work budget.
pub fn xa_vlin_parse(expr: Val) -> Val {
    head(xa_vlin_parse_data(expr, None))
}

/// Prints the stable name of a term; flexible ids without a source name stay anonymous.
pub fn xa_vlin_name(v: Val) -> Val {
    if stringp(v) {
        v
    } else if (al_truthy(&(xa_vecn_len_rigid_p(v))) && stringp(nth(1, v))) {
        nth(1, v)
    } else {
        "_"
    }
}

/// Builds a sum of at most eight operands per node via right-associated chunks of seven.
pub fn xa_vlin_sum_tail(xs: Val, n: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (n == 0) {
        reverse(cons(xa_vlin_sum_tree(xs), acc))
    } else {
        xa_vlin_sum_tail(tail(xs), (n - 1), cons(head(xs), acc))
    }
}

/// Gives zero and singleton sums their atomic spelling.
pub fn xa_vlin_sum_tree(xs: Val) -> Val {
    if xs.is_none() {
        0
    } else if tail(xs).is_none() {
        head(xs)
    } else if (xa_list_len(xs) <= 8) {
        cons(sym("+"), xs)
    } else {
        cons(sym("+"), xa_vlin_sum_tail(xs, 7, None))
    }
}

/// Generates one of the signed, positive or negated-negative term lists.
pub fn xa_vlin_print_terms(ts: Val, sign: Val, acc: Val) -> Val {
    if ts.is_none() {
        reverse(acc)
    } else {
        let it = head(ts);
        let c = tail(it);
        let v = string_to_symbol(xa_vlin_name(head(it)));
        let k = (if (sign == -1) { (0 - c) } else { c });
        xa_vlin_print_terms(tail(ts), sign, if ((sign == 0) || (k > 0)) {
            cons((if (k == 1) { v } else { vec![sym("*"), k, v] }), acc)
        } else {
            acc
        })
    }
}

/// Separates negative terms so all surface literals and multipliers stay non-negative.
pub fn xa_vlin_user_tree(x: Val) -> Val {
    let w = xa_vlin_parts(x);
    let c = head(w);
    let ts = nth(1, w);
    let ps = xa_vlin_print_terms(ts, 1, (if (c > 0) { vec![c] } else { None }));
    let ns = xa_vlin_print_terms(ts, -1, (if (c < 0) { vec![(0 - c)] } else { None }));
    if ns.is_none() {
        xa_vlin_sum_tree(ps)
    } else {
        vec![sym("-"), xa_vlin_sum_tree(ps), xa_vlin_sum_tree(ns)]
    }
}

/// Produces parser-valid diagnostic and XIF text without exposing the descriptor format.
pub fn xa_vlin_fmt_user(x: Val) -> Val {
    xa_std_format_sexp(xa_vlin_user_tree(x))
}

/// Encodes a canonical slot using the uppercase prefix unreachable by lowercase names.
pub fn xa_vlin_desc_suffix(x: Val) -> Val {
    let c = nth(1, x);
    let ts = nth(2, x);
    let xs = xa_vlin_print_terms(ts, 0, (if (c == 0) { None } else { vec![c] }));
    concat("#L:", xa_std_format_sexp(xa_vlin_sum_tree(xs)))
}

/// Detects the compound encoding without confusing it with a bar-quoted length name.
pub fn xa_vlin_desc_suffix_p(s: Val) -> Val {
    if stringp(s) {
        (if (s.len() >= 3) { string_eq_at(s, 0, "#L:") } else { None })
    } else {
        None
    }
}

/// Reads only a compound descriptor's suffix, never source text supplied by a user.
pub fn xa_vlin_desc_parse(s: Val) -> Val {
    if al_truthy(&(xa_vlin_desc_suffix_p(s))) {
        head(xa_vlin_parse_data(head(xa_std_parse_lisp((&s[3..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))), true))
    } else {
        None
    }
}

/// Recognizes a sum whose constant and every coefficient are non-negative.
pub fn xa_vlin_work_nonneg_p(w: Val) -> Val {
    if al_truthy(&(w)) {
        (if (head(w) >= 0) { xa_vlin_terms_nonneg_p(nth(1, w)) } else { None })
    } else {
        None
    }
}

/// Tests positivity over length variables, all of which denote non-negative integers.
pub fn xa_vlin_terms_nonneg_p(ts: Val) -> Val {
    if ts.is_none() {
        true
    } else if (tail(head(ts)) > 0) {
        xa_vlin_terms_nonneg_p(tail(ts))
    } else {
        None
    }
}

/// Tests a length for non-negativity without any other signature hypothesis.
pub fn xa_vlin_nonneg_syn_p(x: Val) -> Val {
    xa_vlin_work_nonneg_p(xa_vlin_parts(x))
}

/// Uses one signature fact at a time, avoiding optimistic combinations of inequalities.
pub fn xa_vlin_nonneg_facts(w: Val, fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if al_truthy(&(xa_vlin_work_nonneg_p(xa_vlin_work_add(w, xa_vlin_work_scale(xa_vlin_parts(head(fs)), -1))))) {
        true
    } else {
        xa_vlin_nonneg_facts(w, tail(fs))
    }
}

/// Entails non-negativity from the orthant or one already established signature fact.
pub fn xa_vlin_nonneg_p(x: Val, facts: Val) -> Val {
    let w = xa_vlin_parts(x);
    al_or(xa_vlin_work_nonneg_p(w), || xa_vlin_nonneg_facts(w, facts))
}

/// Rejects a compound length anywhere inside a record field before record metadata is normalized.
pub fn xa_vlin_check_record_fields(pending: Val) -> Val {
    if pending.is_none() {
        true
    } else {
        let x = head(pending);
        let r = tail(pending);
        let p = xa_vecn_parse(x);
        if (al_truthy(&(p)) && pairp(nth(2, p))) {
            panic!("{}", concat("Type error: record field length ", concat(xa_std_format_sexp(nth(2, p)), " must be a length variable or a literal")));
        } else if pairp(x) {
            xa_vlin_check_record_fields(cons(head(x), cons(tail(x), r)))
        } else {
            xa_vlin_check_record_fields(r)
        }
    }
}

/// Validates every source variable, including one cancelled by canonicalization.
pub fn xa_vlin_check_names(ns: Val, typ: Val, stbl: Val, isstypes: Val, tpset: Val, allow_alltp: Val) -> Val {
    if ns.is_none() {
        true
    } else if al_truthy(&(xa_vecn_len_declared_p(head(ns), stbl, isstypes, tpset, allow_alltp))) {
        xa_vlin_check_names(tail(ns), typ, stbl, isstypes, tpset, allow_alltp)
    } else {
        panic!("{}", concat("Type error: undeclared length parameter ", concat(head(ns), concat(" in ", xa_std_format_sexp(typ)))));
    }
}

/// Encodes the normalized surface length with the old encodings for atomic results.
pub fn xa_vlin_norm_len(expr: Val, typ: Val, stbl: Val, isstypes: Val, tpset: Val, allow_alltp: Val) -> Val {
    let parsed = xa_vlin_parse_data(expr, None);
    let x = head(parsed);
    let _ = xa_vlin_check_names(nth(1, parsed), typ, stbl, isstypes, tpset, allow_alltp);
    if al_truthy(&(xa_vlin_p(x))) {
        xa_vlin_desc_suffix(x)
    } else if stringp(x) {
        xa_vecn_sym_suffix(x)
    } else {
        x
    }
}

/// Pushes all names of a compound length into the existing type-parameter role scan.
pub fn xa_vlin_role_items(names: Val, rem: Val) -> Val {
    if names.is_none() {
        rem
    } else {
        xa_vlin_role_items(tail(names), cons(cons(string_to_symbol(head(names)), true), rem))
    }
}

/// Converts a canonical surface name to the enclosing unifier's rigid or flexible identity.
pub fn xa_vlin_raw_name(nm: Val, rawt: Val, tmap: Val, st0: Val) -> Val {
    let hit = xa_gtyp_lr_get(nm, tmap);
    if al_truthy(&(hit)) {
        tail(hit)
    } else if al_truthy(&(xa_sb_has_p(nm, xa_sb_get_val(" ?all_tparams", st0)))) {
        vec!["tp", nm]
    } else {
        panic!("{}", concat("Type error: undeclared length parameter ", concat(nm, concat(" in ", xa_std_format_sexp(rawt)))));
    }
}

/// Maps each declared coefficient onto a unifier term before sorting by identity again.
pub fn xa_vlin_raw_terms(ts: Val, rawt: Val, tmap: Val, st0: Val, acc: Val) -> Val {
    if ts.is_none() {
        acc
    } else {
        let it = head(ts);
        xa_vlin_raw_terms(tail(ts), rawt, tmap, st0, cons(cons(xa_vlin_raw_name(head(it), rawt, tmap, st0), tail(it)), acc))
    }
}

/// Normalizes a raw length in the generic checker and looks up all its source names.
pub fn xa_vlin_raw_len(expr: Val, rawt: Val, tmap: Val, st0: Val) -> Val {
    let parsed = xa_vlin_parse_data(expr, None);
    let x = head(parsed);
    if al_truthy(&(xa_vlin_p(x))) {
        xa_vlin_pack(nth(1, x), xa_vlin_raw_terms(nth(2, x), rawt, tmap, st0, None))
    } else if stringp(x) {
        xa_vlin_raw_name(x, rawt, tmap, st0)
    } else {
        x
    }
}

/// Recovers a compound slot from a normalized vector kind, looking through nullability.
pub fn xa_vlin_ptype_lin(pt: Val) -> Val {
    xa_vlin_desc_parse(xa_vecn_desc_suffix(
        if al_truthy(&(xa_vecn_ptype_opt_p(pt))) {
            (&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            pt
        }
    ))
}

/// Recognizes normalized unions, including nullable unions represented as a pair.
pub fn xa_vlin_ptype_union_p(pt: Val) -> Val {
    al_or(xa_air_l_ty_or_p(pt), || xa_air_l_ty_opt_p(pt))
}

/// Collects normalized compound members from a type with runtime union dispatch.
pub fn xa_vlin_union_slots(members: Val, acc: Val) -> Val {
    if members.is_none() {
        reverse(acc)
    } else {
        let x = xa_vlin_ptype_lin(head(members));
        xa_vlin_union_slots(tail(members), (if al_truthy(&(x)) { cons(x, acc) } else { acc }))
    }
}

/// Lists all vector lengths directly guarded by a normalized parameter or return type.
pub fn xa_vlin_ptype_slots(pt: Val) -> Val {
    let x = xa_vlin_ptype_lin(pt);
    if al_truthy(&(x)) {
        vec![x]
    } else if al_truthy(&(xa_vlin_ptype_union_p(pt))) {
        xa_vlin_union_slots(tail(xa_air_l_ty_flatten(pt)), None)
    } else {
        None
    }
}

/// Marks union occurrences as conditional so they cannot anchor an unrelated comparison.
pub fn xa_vlin_union_occs(slots: Val, p: Val, acc: Val) -> Val {
    if slots.is_none() {
        acc
    } else {
        xa_vlin_union_occs(tail(slots), p, cons(vec![p, head(slots), true, sym("union")], acc))
    }
}

/// Validates all variables before dead function elimination, with the declared type in diagnostics.
pub fn xa_vlin_chk_anchored(slots: Val, tbl: Val, raw: Val) -> Val {
    if slots.is_none() {
        true
    } else {
        let _ = xa_vlin_chk_anchor_names(nth(2, head(slots)), tbl, raw);
        xa_vlin_chk_anchored(tail(slots), tbl, raw)
    }
}

/// Verifies each variable in one signature length has a guaranteed-present anchor.
pub fn xa_vlin_chk_anchor_names(terms: Val, tbl: Val, raw: Val) -> Val {
    if terms.is_none() {
        true
    } else {
        let v = head(head(terms));
        if al_truthy(&(xa_avl_get(v, tbl))) {
            xa_vlin_chk_anchor_names(tail(terms), tbl, raw)
        } else {
            panic!("{}", concat("Type error: length parameter ", concat(v, concat(" in ", concat(xa_std_format_sexp(raw), concat(" has no guaranteed-present anchor; give some non-nullable parameter the length ", v))))));
        }
    }
}

/// Walks the parameter list with raw syntax for any missing-anchor diagnostic.
pub fn xa_vlin_chk_param_anchors(pts: Val, rawpts: Val, tbl: Val) -> Val {
    if pts.is_none() {
        true
    } else {
        let _ = xa_vlin_chk_anchored(xa_vlin_ptype_slots(head(pts)), tbl, (if al_truthy(&(rawpts)) { head(rawpts) } else { head(pts) }));
        xa_vlin_chk_param_anchors(tail(pts), (if al_truthy(&(rawpts)) { tail(rawpts) } else { None }), tbl)
    }
}

/// Checks the complete declared signature even if a private function is never called.
pub fn xa_vlin_check_signature(params: Val, pts: Val, rtype: Val, rawpts: Val, rawret: Val) -> Val {
    let rl = xa_vlin_ptype_slots(rtype);
    if (al_truthy(&(rl)) || al_truthy(&(xa_vlin_params_p(pts)))) {
        let rp = xa_air_l_cmod_rev_param_types(params, pts, None, None);
        let tbl = xa_vlin_anchor_map(params, pts, xa_vecn_prefix_occs(head(rp), tail(rp), None));
        let _ = xa_vlin_chk_param_anchors(pts, rawpts, tbl);
        let rn = xa_vecn_ptype_sym(rtype);
        if al_truthy(&(rn)) {
            xa_vlin_chk_anchor_names(vec![cons(rn, 1)], tbl, rawret)
        } else {
            xa_vlin_chk_anchored(rl, tbl, rawret)
        }
    } else {
        true
    }
}

/// Distinguishes direct record fields from nested reads that cannot introduce an anchor.
pub fn xa_vlin_direct_p(exp: Val, param: Val) -> Val {
    (
        (exp == param) ||
        (pairp(exp) && (al_eq(head(exp), sym("__xa_b_map-get")) && (nth(1, exp) == param)))
    )
}

/// Collects the leftmost guaranteed atomic anchor for each name.
pub fn xa_vlin_atomic_anchors(occs: Val, p: Val, tbl: Val) -> Val {
    if occs.is_none() {
        tbl
    } else {
        let o = head(occs);
        let v = nth(1, o);
        let e = nth(0, o);
        xa_vlin_atomic_anchors(tail(occs), p, if (stringp(v) &&
                (nth(2, o)).is_none() &&
                al_truthy(&(xa_vlin_direct_p(e, p))) &&
                (xa_avl_get(v, tbl)).is_none()) {
            xa_avl_put(v, vec![vec![sym("__xa_b_len"), e], None, None], tbl)
        } else {
            tbl
        })
    }
}

/// Counts occurrences in the other parameters, excluding the potential self-anchor.
pub fn xa_vlin_mentioned_p(v: Val, occs: Val) -> Val {
    if occs.is_none() {
        None
    } else {
        let x = nth(1, head(occs));
        if (v == x) {
            true
        } else {
            al_or(
                (if al_truthy(&(xa_vlin_p(x))) { assoc(v, nth(2, x)) } else { None }),
                || xa_vlin_mentioned_p(v, tail(occs))
            )
        }
    }
}

/// Installs a self-anchor only for a sole positive multiple of a single name.
pub fn xa_vlin_self_anchor(o: Val, os: Val, tbl: Val) -> Val {
    let x = nth(1, o);
    let ts = (if al_truthy(&(xa_vlin_p(x))) { nth(2, x) } else { None });
    if (pairp(ts) &&
        tail(ts).is_none() &&
        (nth(2, o)).is_none() &&
        (tail(head(ts)) > 0) &&
        (xa_avl_get(head(head(ts)), tbl)).is_none() &&
        (xa_vlin_mentioned_p(head(head(ts)), os)).is_none()) {
        let v = head(head(ts));
        let k = tail(head(ts));
        let c = nth(1, x);
        let p = nth(0, o);
        let n = vec![sym("__xa_b_len"), p];
        let d = vec![sym("__xa_b_fx-"), n, c];
        let g = vec![sym("__xa_b_fx>="), n, c];
        let test = if (k == 1) {
            g
        } else {
            vec![sym("and"), g, vec![sym("__xa_b_fx="), vec![sym("__xa_b_fxmod"), d, k], 0]]
        };
        let value = (if (k == 1) { d } else { vec![sym("__xa_b_fx/"), d, k] });
        xa_avl_put(v, vec![value, p, test], tbl)
    } else {
        tbl
    }
}

/// Scans the full signature for required atomic anchors before considering self-anchors.
pub fn xa_vlin_anchor_atoms(params: Val, pts: Val, tbl: Val) -> Val {
    if (params.is_none() || pts.is_none()) {
        tbl
    } else {
        xa_vlin_anchor_atoms(tail(params), tail(pts), xa_vlin_atomic_anchors(xa_vecn_occs_of(head(params), head(pts)), head(params), tbl))
    }
}

/// Looks for self-anchors in source order and excludes every other signature occurrence.
pub fn xa_vlin_anchor_selves(os: Val, before: Val, tbl: Val) -> Val {
    if os.is_none() {
        tbl
    } else {
        let o = head(os);
        let tbl1 = if al_truthy(&(xa_vlin_p(nth(1, o)))) {
            xa_vlin_self_anchor(o, xa_append_fast(before, tail(os)), tbl)
        } else {
            tbl
        };
        xa_vlin_anchor_selves(tail(os), cons(o, before), tbl1)
    }
}

/// Maps each established length name to (value, self-anchor parameter, prerequisite guard).
pub fn xa_vlin_anchor_map(params: Val, pts: Val, os: Val) -> Val {
    xa_vlin_anchor_selves(os, None, xa_vlin_anchor_atoms(params, pts, None))
}

/// Reports C3 rather than letting any nullable or missing parameter fabricate a length.
pub fn xa_vlin_anchor_value(v: Val, tbl: Val, x: Val) -> Val {
    let entry = xa_avl_get(v, tbl);
    if al_truthy(&(entry)) {
        nth(1, entry)
    } else {
        panic!("{}", concat("Type error: length parameter ", concat(v, concat(" in ", concat(xa_vlin_fmt_user(x), concat(" has no guaranteed-present anchor; give some non-nullable parameter the length ", v))))));
    }
}

/// Expands each product with exact integer arithmetic, never wrapping fixnum multiplication.
pub fn xa_vlin_guard_terms(ts: Val, tbl: Val, x: Val, acc: Val) -> Val {
    if ts.is_none() {
        reverse(acc)
    } else {
        let it = head(ts);
        let v = xa_vlin_anchor_value(head(it), tbl, x);
        let k = tail(it);
        xa_vlin_guard_terms(tail(ts), tbl, x, cons((if (k == 1) { v } else { vec![sym("__xa_b_*"), k, v] }), acc))
    }
}

/// Builds binary exact addition so the lowering can recognize every runtime relation.
pub fn xa_vlin_guard_sum(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_vlin_guard_sum(tail(xs), (if (acc == 0) { head(xs) } else { vec![sym("__xa_b_+"), acc, head(xs)] }))
    }
}

/// Substitutes the established anchors into a canonical runtime length relation.
pub fn xa_vlin_guard_expr(x: Val, tbl: Val) -> Val {
    let w = xa_vlin_parts(x);
    xa_vlin_guard_sum(xa_vlin_guard_terms(nth(1, w), tbl, x, None), head(w))
}

/// Finds the prerequisite of a self-anchor, if this occurrence introduced one.
pub fn xa_vlin_self_guard(o: Val, tbl: Val) -> Val {
    let x = nth(1, o);
    let ts = (if al_truthy(&(xa_vlin_p(x))) { nth(2, x) } else { None });
    let ent = (if (al_truthy(&(ts)) && tail(ts).is_none()) { xa_avl_get(head(head(ts)), tbl) } else { None });
    if (al_truthy(&(ent)) && (nth(2, ent) == nth(0, o))) {
        nth(3, ent)
    } else {
        None
    }
}

/// Keeps bounds comparisons behind their vector kind and any nullable presence check.
pub fn xa_vlin_param_relation(o: Val, tbl: Val) -> Val {
    let p = nth(0, o);
    let x = nth(1, o);
    let e = xa_vlin_guard_expr(x, tbl);
    let eqg = vec![sym("__xa_b_="), vec![sym("__xa_b_len"), p], e];
    let g = (if al_truthy(&(nth(2, o))) { vec![sym("or"), vec![sym("__xa_b_null"), p], eqg] } else { eqg });
    if al_truthy(&(xa_vlin_nonneg_syn_p(x))) {
        g
    } else {
        vec![sym("and"), vec![sym("__xa_b_>="), e, 0], g]
    }
}

/// Adds return-only non-negativity after validating that all its variables are anchored.
pub fn xa_vlin_return_pre(x: Val, tbl: Val) -> Val {
    if x.is_none() {
        None
    } else {
        let e = xa_vlin_guard_expr(x, tbl);
        if al_truthy(&(xa_vlin_nonneg_syn_p(x))) {
            None
        } else {
            vec![sym("__xa_b_>="), e, 0]
        }
    }
}

/// Accumulates the two phases separately so source parameter order cannot affect anchors.
pub fn xa_vlin_param_guards(os: Val, tbl: Val, as_: Val, rs: Val) -> Val {
    if os.is_none() {
        cons(reverse(as_), reverse(rs))
    } else {
        let o = head(os);
        let x = nth(1, o);
        let s = xa_vlin_self_guard(o, tbl);
        if al_truthy(&(s)) {
            xa_vlin_param_guards(tail(os), tbl, cons(s, as_), rs)
        } else if al_eq(xa_nth_safe(3, o), sym("union")) {
            xa_vlin_param_guards(tail(os), tbl, as_, rs)
        } else if al_truthy(&(xa_vlin_p(x))) {
            xa_vlin_param_guards(tail(os), tbl, as_, cons(xa_vlin_param_relation(o, tbl), rs))
        } else {
            xa_vlin_param_guards(tail(os), tbl, as_, rs)
        }
    }
}

/// Wraps a phase's checks around the body without evaluating it on failure.
pub fn xa_vlin_wrap_check(gs: Val, body: Val) -> Val {
    let g = xa_vecn_conj_list(gs);
    if g.is_none() {
        body
    } else {
        vec![vec![sym("if"), g, xa_air_l_cmod_body_expr(body), vec![sym("__xa_b_error"), "Runtime type error\n"]]]
    }
}

/// Tests whether any normalized parameter type carries a compound length.
pub fn xa_vlin_params_p(pts: Val) -> Val {
    if al_truthy(&(pts)) {
        al_or(xa_vlin_ptype_slots(head(pts)), || xa_vlin_params_p(tail(pts)))
    } else {
        None
    }
}

/// Guards a union alternative's kind before reading a vector length for that alternative.
pub fn xa_vlin_union_guards(p: Val, ms: Val, tbl: Val, captures: Val, cmod: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        let m = head(ms);
        let x = xa_vlin_ptype_lin(m);
        let g = xa_air_l_cmod_member_guard_expr(p, m, cmod);
        if g.is_none() {
            vec![true]
        } else {
            let e = (if x.is_none() { None } else { (if al_truthy(&(captures)) { tail(xa_avl_get(xa_vlin_desc_suffix(x), captures)) } else { xa_vlin_guard_expr(x, tbl) }) });
            let h = if e.is_none() {
                g
            } else {
                vec![sym("and"), g, vec![sym("__xa_b_="), vec![sym("__xa_b_len"), p], e]]
            };
            xa_vlin_union_guards(p, tail(ms), tbl, captures, cmod, cons(h, acc))
        }
    }
}

/// Retains nullable short-circuiting and the normal union member order.
pub fn xa_vlin_union_guard(p: Val, pt: Val, tbl: Val, captures: Val, cmod: Val) -> Val {
    let fl = xa_air_l_ty_flatten(pt);
    let gs = xa_vlin_union_guards(p, tail(fl), tbl, captures, cmod, None);
    cons(sym("or"), (if al_truthy(&(head(fl))) { cons(vec![sym("__xa_b_null"), p], gs) } else { gs }))
}

/// Builds the entry checks for compound lengths nested in guarded union alternatives.
pub fn xa_vlin_union_param_guards(ps: Val, pts: Val, tbl: Val, cmod: Val, acc: Val) -> Val {
    if (ps.is_none() || pts.is_none()) {
        reverse(acc)
    } else {
        let pt = head(pts);
        let xs = (if al_truthy(&(xa_vlin_ptype_union_p(pt))) { xa_vlin_ptype_slots(pt) } else { None });
        xa_vlin_union_param_guards(tail(ps), tail(pts), tbl, cmod, if al_truthy(&(xs)) {
            cons(
                xa_vlin_union_guard(head(ps), pt, tbl, None, cmod),
                xa_append_fast(reverse(xa_vlin_return_pres(xs, tbl, None)), acc)
            )
        } else {
            acc
        })
    }
}

/// Builds a non-negative precondition for each required return length.
pub fn xa_vlin_return_pres(xs: Val, tbl: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let g = xa_vlin_return_pre(head(xs), tbl);
        xa_vlin_return_pres(tail(xs), tbl, (if al_truthy(&(g)) { cons(g, acc) } else { acc }))
    }
}

/// Wraps a whole mixed signature in kind, anchor and relational checks, in that order.
pub fn xa_vlin_wrap_param_guards(rparams: Val, rptypes: Val, body: Val, cmod: Val, rtype: Val) -> Val {
    let rl = xa_vlin_ptype_slots(rtype);
    if (!(al_truthy(&(rl)) || al_truthy(&(xa_vlin_params_p(rptypes))))) {
        xa_air_l_cmod_wrap_param_guards_rev(rparams, rptypes, body, cmod)
    } else {
        let ps = reverse(rparams);
        let pts = reverse(rptypes);
        let os = xa_vecn_prefix_occs(rparams, rptypes, None);
        let tbl = xa_vlin_anchor_map(ps, pts, os);
        let phases = xa_vlin_param_guards(os, tbl, None, None);
        let unions = xa_vlin_union_param_guards(ps, pts, tbl, cmod, None);
        let relations = xa_append_fast(tail(phases), xa_append_fast(unions, xa_vlin_return_pres(rl, tbl, None)));
        xa_air_l_cmod_wrap_param_guards_rev(
            rparams,
            rptypes,
            xa_vlin_wrap_check(head(phases), xa_vlin_wrap_check(relations, body)),
            cmod
        )
    }
}

/// Snapshots the expected lengths once before any union-returning body can rebind its arguments.
pub fn xa_vlin_union_captures(xs: Val, tbl: Val, gid: Val, bindings: Val, captures: Val) -> Val {
    if xs.is_none() {
        cons(reverse(bindings), captures)
    } else {
        let x = head(xs);
        let key = xa_vlin_desc_suffix(x);
        let sym_2 = string_to_symbol(concat("__xa_vlin_expected_", gid.to_string()));
        xa_vlin_union_captures(tail(xs), tbl, (gid + 1), cons(vec![sym_2, xa_vlin_guard_expr(x, tbl)], bindings), xa_avl_put(key, sym_2, captures))
    }
}

/// Enforces a compound length on the chosen return alternative, keeping the value single-evaluated.
pub fn xa_vlin_wrap_ret_union(body: Val, rtype: Val, params: Val, pts: Val, cmod: Val) -> Val {
    let xs = (if al_truthy(&(xa_vlin_ptype_union_p(rtype))) { xa_vlin_ptype_slots(rtype) } else { None });
    if xs.is_none() {
        body
    } else {
        let rp = xa_air_l_cmod_rev_param_types(params, pts, None, None);
        let tbl = xa_vlin_anchor_map(params, pts, xa_vecn_prefix_occs(head(rp), tail(rp), None));
        let lns = xa_vlin_union_captures(xs, tbl, 0, None, None);
        let guard = xa_vlin_union_guard(sym("__air_ret"), rtype, tbl, tail(lns), cmod);
        vec![
            vec![
                sym("let"),
                head(lns),
                vec![
                    sym("let"),
                    vec![vec![sym("__air_ret"), xa_air_l_cmod_body_expr(body)]],
                    vec![sym("if"), guard, sym("__air_ret"), vec![sym("__xa_b_error"), "Runtime type error\n"]]
                ]
            ]
        ]
    }
}

/// Finds the expected return length even when its atomic name was introduced by a self-anchor.
pub fn xa_vlin_ret_expected(rtype: Val, params: Val, pts: Val) -> Val {
    let rl = xa_vlin_ptype_lin(rtype);
    let rn = xa_vecn_ptype_sym(rtype);
    if (al_truthy(&(rl)) || (al_truthy(&(rn)) && al_truthy(&(xa_vlin_params_p(pts))))) {
        let rp = xa_air_l_cmod_rev_param_types(params, pts, None, None);
        let tbl = xa_vlin_anchor_map(params, pts, xa_vecn_prefix_occs(head(rp), tail(rp), None));
        let ent = (if al_truthy(&(rn)) { xa_avl_get(rn, tbl) } else { None });
        if al_truthy(&(rl)) {
            xa_vlin_guard_expr(rl, tbl)
        } else if al_truthy(&(ent)) {
            nth(1, ent)
        } else {
            None
        }
    } else {
        None
    }
}

/// Captures the expected return length before the body could rebind an input parameter.
pub fn xa_vlin_wrap_ret_expected(body: Val, rtype: Val, expected: Val) -> Val {
    let pt = if al_truthy(&(xa_vecn_ptype_opt_p(rtype))) {
        (&rtype[4..rtype.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        rtype
    };
    let kind = xa_typ_vecn_kind(pt);
    let kguard = if (kind == "vec") {
        vec![sym("__xa_plain_vec_p"), sym("__air_ret")]
    } else {
        vec![string_to_symbol(concat("__xa_b_", concat(kind, "p"))), sym("__air_ret")]
    };
    let g0 = vec![
        sym("and"),
        kguard,
        vec![sym("__xa_b_="), vec![sym("__xa_b_len"), sym("__air_ret")], sym("__xa_vlin_expected")]
    ];
    let g = if al_truthy(&(xa_vecn_ptype_opt_p(rtype))) {
        vec![sym("or"), vec![sym("__xa_b_null"), sym("__air_ret")], g0]
    } else {
        g0
    };
    vec![
        vec![
            sym("let"),
            vec![vec![sym("__xa_vlin_expected"), expected]],
            vec![
                sym("let"),
                vec![vec![sym("__air_ret"), xa_air_l_cmod_body_expr(body)]],
                vec![sym("if"), g, sym("__air_ret"), vec![sym("__xa_b_error"), "Runtime type error\n"]]
            ]
        ]
    ]
}

/// Maps a vector family name to its heap header subtag, or nil for non-vector kinds.
pub fn xa_vlin_sv_kind_subtag(k: Val) -> Val {
    if (k == "f64-vec") {
        56
    } else if (k == "i64-vec") {
        136
    } else if (k == "f32-vec") {
        88
    } else if (k == "i32-vec") {
        184
    } else if (k == "u8-vec") {
        248
    } else if (k == "vec") {
        104
    } else {
        None
    }
}

/// Maps a vector family header subtag back to its AIR kind name, or nil.
pub fn xa_vlin_sv_subtag_kind(sub: Val) -> Val {
    if (sub == 56) {
        "f64-vec"
    } else if (sub == 136) {
        "i64-vec"
    } else if (sub == 88) {
        "f32-vec"
    } else if (sub == 184) {
        "i32-vec"
    } else if (sub == 248) {
        "u8-vec"
    } else if (sub == 104) {
        "vec"
    } else {
        None
    }
}

/// Returns the byte stride per lane for a vector family header subtag.
pub fn xa_vlin_sv_subtag_stride(sub: Val) -> Val {
    if ((sub == 56) || (sub == 136) || (sub == 104)) {
        8
    } else if ((sub == 88) || (sub == 184)) {
        4
    } else {
        1
    }
}

/// Returns the runtime maximum element count enforced by vec-append/vec-sub for subtag `sub`.
pub fn xa_vlin_sv_max_len(sub: Val) -> Val {
    if ((sub == 56) || (sub == 136) || (sub == 104)) {
        33554432
    } else if ((sub == 88) || (sub == 184)) {
        134217724
    } else {
        268435456
    }
}

/// Maps a `rt_b_*_vec_make` constructor routine to its vector family subtag, or nil.
pub fn xa_vlin_sv_make_subtag(rtn: Val) -> Val {
    if (rtn == "rt_b_f64_vec_make") {
        56
    } else if (rtn == "rt_b_i64_vec_make") {
        136
    } else if (rtn == "rt_b_f32_vec_make") {
        88
    } else if (rtn == "rt_b_i32_vec_make") {
        184
    } else if (rtn == "rt_b_u8_vec_make") {
        248
    } else if (rtn == "rt_b_vec_make") {
        104
    } else {
        None
    }
}

/// Maps a `rt_{b,fbip}_*_vec_set` updater routine to its vector family subtag, or nil.
pub fn xa_vlin_sv_set_subtag(rtn: Val) -> Val {
    if ((rtn == "rt_b_f64_vec_set") || (rtn == "rt_fbip_f64_vec_set")) {
        56
    } else if ((rtn == "rt_b_i64_vec_set") ||
        (rtn == "rt_fbip_i64_vec_set") ||
        (rtn == "rt_b_i64_vec_jpeg_fdct8x8") ||
        (rtn == "rt_fbip_i64_vec_jpeg_fdct8x8")) {
        136
    } else if ((rtn == "rt_b_f32_vec_set") || (rtn == "rt_fbip_f32_vec_set")) {
        88
    } else if ((rtn == "rt_b_i32_vec_set") ||
        (rtn == "rt_fbip_i32_vec_set") ||
        (rtn == "rt_b_u8_vec_resample_h") ||
        (rtn == "rt_fbip_u8_vec_resample_h") ||
        (rtn == "rt_b_i32_vec_argon2_fill_block") ||
        (rtn == "rt_fbip_i32_vec_argon2_fill_block") ||
        (rtn == "rt_b_i32_vec_vp8l_xform") ||
        (rtn == "rt_fbip_i32_vec_vp8l_xform") ||
        (rtn == "rt_b_i32_vec_jpeg_idct8x8") ||
        (rtn == "rt_fbip_i32_vec_jpeg_idct8x8")) {
        184
    } else if ((rtn == "rt_b_u8_vec_set") ||
        (rtn == "rt_fbip_u8_vec_set") ||
        (rtn == "rt_b_u8_vec_set_u16") ||
        (rtn == "rt_fbip_u8_vec_set_u16") ||
        (rtn == "rt_b_u8_vec_set_u32") ||
        (rtn == "rt_fbip_u8_vec_set_u32") ||
        (rtn == "rt_b_u8_vec_set_u56") ||
        (rtn == "rt_fbip_u8_vec_set_u56") ||
        (rtn == "rt_b_u8_vec_copy") ||
        (rtn == "rt_fbip_u8_vec_copy") ||
        (rtn == "rt_b_u8_vec_fill") ||
        (rtn == "rt_fbip_u8_vec_fill") ||
        (rtn == "rt_b_secret_slot_aead_seal_into") ||
        (rtn == "rt_fbip_secret_slot_aead_seal_into") ||
        (rtn == "rt_b_u8_vec_lut256") ||
        (rtn == "rt_fbip_u8_vec_lut256") ||
        (rtn == "rt_b_u8_vec_swizzle4") ||
        (rtn == "rt_fbip_u8_vec_swizzle4") ||
        (rtn == "rt_b_u8_vec_deinterleave") ||
        (rtn == "rt_fbip_u8_vec_deinterleave") ||
        (rtn == "rt_b_u8_vec_interleave") ||
        (rtn == "rt_fbip_u8_vec_interleave") ||
        (rtn == "rt_b_u8_vec_macc_u8") ||
        (rtn == "rt_fbip_u8_vec_macc_u8") ||
        (rtn == "rt_b_u8_vec_resample_v16") ||
        (rtn == "rt_fbip_u8_vec_resample_v16") ||
        (rtn == "rt_b_u8_vec_png_unfilter_row") ||
        (rtn == "rt_fbip_u8_vec_png_unfilter_row") ||
        (stringp(rtn) &&
            (al_truthy(&(string_eq_at(rtn, 0, "rt_b_r5_"))) ||
                al_truthy(&(string_eq_at(rtn, 0, "rt_fbip_r5_"))))) ||
        (rtn == "rt_b_u8_vec_vp8_lpf") ||
        (rtn == "rt_fbip_u8_vec_vp8_lpf")) {
        248
    } else if ((rtn == "rt_b_vec_set") || (rtn == "rt_fbip_vec_set")) {
        104
    } else {
        None
    }
}

/// Returns the lowering state's known-shape map (FBIP slot 2), or nil when absent.
pub fn xa_vlin_sv_km(st: Val) -> Val {
    xa_air_l_nth_or_nil(xa_air_l_st_fbip(st), 2)
}

/// True when lowering runs under `--no-typecheck`, disabling the small-vector fast path completely.
pub fn xa_vlin_sv_notc_p(st: Val) -> Val {
    let km = xa_vlin_sv_km(st);
    (if (!km.is_none()) { xa_sb_has_p(" ?notc", km) } else { None })
}

/// Builds the known-shape map key storing an SSA value's proven `(subtag . len)` pair.
pub fn xa_vlin_sv_vs_key(v: Val) -> Val {
    concat(v, " vs")
}

/// Builds the known-shape map key storing an SSA value's proven constant fixnum value.
pub fn xa_vlin_sv_ci_key(v: Val) -> Val {
    concat(v, " ci")
}

/// Stores a key-value entry into the lowering state's known-shape map (FBIP slot 2).
pub fn xa_vlin_sv_put_km(k: Val, val: Val, st: Val) -> Val {
    let km = xa_vlin_sv_km(st);
    xa_air_l_st_set_fbip_at(st, 2, xa_sb_put(k, val, (if km.is_none() { HashMap::new() } else { km })))
}

/// Looks up the first dominating `(subtag . len)` proof of SSA value `v` in `ps`, returning `(pair-or-nil . st)`.
pub fn xa_vlin_sv_find_vs_loop(ps: Val, st: Val) -> Val {
    if (!pairp(ps)) {
        cons(None, st)
    } else {
        let p = head(ps);
        let dom = nth(2, p);
        if dom.is_none() {
            cons(cons(nth(0, p), nth(1, p)), st)
        } else {
            let dr = xa_air_opt_kb_sp_dom_p(None, dom, st);
            if al_truthy(&(head(dr))) {
                cons(cons(nth(0, p), nth(1, p)), tail(dr))
            } else {
                xa_vlin_sv_find_vs_loop(tail(ps), tail(dr))
            }
        }
    }
}

/// Looks up the proven `(subtag . len)` pair of SSA value `v`, or nil under `--no-typecheck` or when unproven.
pub fn xa_vlin_sv_get_vs(v: Val, st: Val) -> Val {
    if ((!stringp(v)) || al_truthy(&(xa_vlin_sv_notc_p(st)))) {
        None
    } else {
        let km = xa_vlin_sv_km(st);
        let hit = (if km.is_none() { None } else { xa_sb_get_val(xa_vlin_sv_vs_key(v), km) });
        if (!pairp(hit)) {
            None
        } else if numberp(head(hit)) {
            if numberp(tail(hit)) {
                hit
            } else {
                None
            }
        } else {
            head(xa_vlin_sv_find_vs_loop(hit, st))
        }
    }
}

/// Records a proven `(subtag . len)` pair for SSA value `v` (globally when `dom` is nil, else dominated by block `dom`).
pub fn xa_vlin_sv_put_vs_dom(v: Val, sub: Val, n: Val, dom: Val, st: Val) -> Val {
    if ((!stringp(v)) ||
        (!numberp(sub)) ||
        (!numberp(n)) ||
        f64p(n) ||
        (n < 0) ||
        (n > xa_vlin_sv_max_len(sub)) ||
        al_truthy(&(xa_vlin_sv_notc_p(st)))) {
        st
    } else if dom.is_none() {
        xa_vlin_sv_put_km(xa_vlin_sv_vs_key(v), cons(sub, n), st)
    } else {
        let km = xa_vlin_sv_km(st);
        let k = xa_vlin_sv_vs_key(v);
        let old = (if km.is_none() { None } else { xa_sb_get_val(k, km) });
        let ent = vec![sub, n, dom];
        if (pairp(old) && numberp(head(old))) {
            st
        } else {
            xa_vlin_sv_put_km(k, cons(ent, xa_air_opt_kb_sp_take(old, 7, None)), st)
        }
    }
}

/// Records a globally proven `(subtag . len)` pair for SSA value `v` when typechecking is active.
pub fn xa_vlin_sv_put_vs(v: Val, sub: Val, n: Val, st: Val) -> Val {
    xa_vlin_sv_put_vs_dom(v, sub, n, None, st)
}

/// Records a constant fixnum value for SSA value `v` when typechecking is active.
pub fn xa_vlin_sv_put_ci(v: Val, n: Val, st: Val) -> Val {
    if ((!stringp(v)) || (!numberp(n)) || f64p(n) || al_truthy(&(xa_vlin_sv_notc_p(st)))) {
        st
    } else {
        xa_vlin_sv_put_km(xa_vlin_sv_ci_key(v), n, st)
    }
}

/// Looks up the constant fixnum value recorded for SSA value `v`, or nil when unknown or under `--no-typecheck`.
pub fn xa_vlin_sv_get_ci(v: Val, st: Val) -> Val {
    if ((!stringp(v)) || al_truthy(&(xa_vlin_sv_notc_p(st)))) {
        None
    } else {
        let km = xa_vlin_sv_km(st);
        let hit = (if km.is_none() { None } else { xa_sb_get_val(xa_vlin_sv_ci_key(v), km) });
        if (numberp(hit) && (!f64p(hit))) {
            hit
        } else {
            None
        }
    }
}

/// Copies any globally proven `(sub . N)` vector-shape fact from SSA value `v` to its refinement `nv`.
pub fn xa_vlin_sv_copy_vs(v: Val, nv: Val, st: Val) -> Val {
    let km = xa_vlin_sv_km(st);
    if (km.is_none() || (!stringp(v)) || (!stringp(nv))) {
        st
    } else {
        let vs = xa_sb_get_val(xa_vlin_sv_vs_key(v), km);
        if (pairp(vs) && numberp(head(vs))) {
            xa_air_l_st_set_fbip_at(st, 2, xa_sb_put(xa_vlin_sv_vs_key(nv), vs, km))
        } else {
            st
        }
    }
}

/// Marks every definition in `defs` with a `'notc` kst sentinel so `--no-typecheck` propagates into every worker.
pub fn xa_vlin_sv_mark_notc_defs(defs: Val, acc: Val) -> Val {
    if defs.is_none() {
        reverse(acc)
    } else {
        let d = head(defs);
        let d12 = xa_air_l_cw_first_n(d, 12, None);
        let nd = xa_append_fast(
            xa_air_l_cw_first_n(d12, 10, None),
            xa_air_l_cw_append_kst(xa_air_l_def_tail(d12, 10), vec![vec![" ?notc", sym("notc"), true]])
        );
        xa_vlin_sv_mark_notc_defs(tail(defs), cons(xa_dws_def_keep(d, nd), acc))
    }
}

/// Strips closed-world metadata from `defs` and attaches the `'notc` sentinel when `--no-typecheck` is set.
pub fn xa_vlin_sv_strip_defs(defs: Val, cmod: Val) -> Val {
    let ds = xa_air_l_cw_strip_defs(defs, None);
    if al_truthy(&(xa_cmod_no_typecheck_p(cmod))) {
        xa_vlin_sv_mark_notc_defs(ds, None)
    } else {
        ds
    }
}

/// Adds a `'vs` kst entry for a CW-dropped length-indexed typed vector parameter `(S tvec kind N)`.
pub fn xa_vlin_sv_cw_dropped_vs(pn: Val, g: Val, ok: Val, acc: Val) -> Val {
    if (al_truthy(&(ok)) &&
        stringp(pn) &&
        al_truthy(&(xa_air_l_cw_st_p(g))) &&
        al_eq(head(g), sym("s")) &&
        al_eq(nth(1, g), sym("tvec")) &&
        numberp(nth(3, g))) {
        let sub = xa_vlin_sv_kind_subtag(nth(2, g));
        if numberp(sub) {
            cons(vec![pn, sym("vs"), cons(sub, nth(3, g))], acc)
        } else {
            acc
        }
    } else {
        acc
    }
}

/// Resolves a predicate head symbol to the exact vector subtag it enforces (never `vecp`, which accepts raw structs).
pub fn xa_vlin_sv_pred_head_subtag(hd: Val, env: Val, fn_sigs: Val) -> Val {
    if (!symbolp(hd)) {
        None
    } else {
        let raw = symbol_to_string(hd);
        let is_alias = xa_bi_alias_p(raw);
        let bn = (if al_truthy(&(is_alias)) { xa_bi_name(raw) } else { raw });
        if (raw == "__xa_plain_vec_p") {
            104
        } else if ((!al_truthy(&(is_alias))) && (!(al_truthy(&(xa_air_l_kw_free_p(raw, env, fn_sigs)))))) {
            None
        } else if (bn == "f64-vecp") {
            56
        } else if (bn == "i64-vecp") {
            136
        } else if (bn == "f32-vecp") {
            88
        } else if (bn == "i32-vecp") {
            184
        } else if (bn == "u8-vecp") {
            248
        } else {
            None
        }
    }
}

/// True when `e` is a call reading the exact element count of symbol `p` for vector family `sub`.
pub fn xa_vlin_sv_len_call_p(e: Val, p: Val, sub: Val, env: Val, fn_sigs: Val) -> Val {
    if pairp(e) {
        if al_truthy(&(xa_air_proper_list_p(e))) {
            if (xa_list_len(e) == 2) {
                if symbolp(head(e)) {
                    if al_eq(nth(1, e), p) {
                        {
                            let raw = symbol_to_string(head(e));
                            let is_alias = xa_bi_alias_p(raw);
                            let bn = (if al_truthy(&(is_alias)) { xa_bi_name(raw) } else { raw });
                            let ks = xa_vlin_sv_subtag_kind(sub);
                            if al_truthy(&((if al_truthy(&(is_alias)) { is_alias } else { xa_air_l_kw_free_p(raw, env, fn_sigs) }))) {
                                ((bn == "len") || (stringp(ks) && (bn == concat(ks, "-len"))))
                            } else {
                                None
                            }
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

/// Extracts constant non-negative length `N` from `(fx= (len p) N)` or `(= (len p) N)` (either operand order).
pub fn xa_vlin_sv_len_eq_n(e: Val, p: Val, sub: Val, env: Val, fn_sigs: Val) -> Val {
    if (!(pairp(e) && al_truthy(&(xa_air_proper_list_p(e))) && (xa_list_len(e) == 3) && symbolp(head(e)))) {
        None
    } else {
        let raw = symbol_to_string(head(e));
        let is_alias = xa_bi_alias_p(raw);
        let bn = (if al_truthy(&(is_alias)) { xa_bi_name(raw) } else { raw });
        let a1 = nth(1, e);
        let a2 = nth(2, e);
        if ((al_truthy(&(is_alias)) || al_truthy(&(xa_air_l_kw_free_p(raw, env, fn_sigs)))) &&
            ((bn == "fx=") || (bn == "="))) {
            if (al_truthy(&(xa_vlin_sv_len_call_p(a1, p, sub, env, fn_sigs))) &&
                numberp(a2) &&
                (!f64p(a2)) &&
                (a2 >= 0) &&
                (a2 <= xa_vlin_sv_max_len(sub))) {
                a2
            } else if (al_truthy(&(xa_vlin_sv_len_call_p(a2, p, sub, env, fn_sigs))) &&
                numberp(a1) &&
                (!f64p(a1)) &&
                (a1 >= 0) &&
                (a1 <= xa_vlin_sv_max_len(sub))) {
                a1
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Recognizes an `if` test `(and (PRED p) (fx= (len p) N))` on an immutable local `p`, returning `(pname sub N)` or nil.
pub fn xa_vlin_sv_if_guard(tst: Val, env: Val, fn_sigs: Val, st: Val) -> Val {
    if (al_truthy(&(xa_vlin_sv_notc_p(st))) ||
        (!(pairp(tst) &&
            al_truthy(&(xa_air_proper_list_p(tst))) &&
            (xa_list_len(tst) == 3) &&
            symbolp(head(tst)) &&
            (symbol_to_string(head(tst)) == "and") &&
            al_truthy(&(xa_air_l_kw_free_p("and", env, fn_sigs)))))) {
        None
    } else {
        let g1 = nth(1, tst);
        let g2 = nth(2, tst);
        if (!(pairp(g1) &&
            al_truthy(&(xa_air_proper_list_p(g1))) &&
            (xa_list_len(g1) == 2) &&
            symbolp(nth(1, g1)) &&
            (!((nth(1, g1)).is_none())) &&
            (!(al_eq(nth(1, g1), true))))) {
            None
        } else {
            let p = nth(1, g1);
            let pn = symbol_to_string(p);
            let vh = xa_sb_get_val(pn, env);
            let sub = (if stringp(vh) { xa_vlin_sv_pred_head_subtag(head(g1), env, fn_sigs) } else { None });
            let n = (if numberp(sub) { xa_vlin_sv_len_eq_n(g2, p, sub, env, fn_sigs) } else { None });
            if numberp(n) {
                vec![pn, sub, n]
            } else {
                None
            }
        }
    }
}

/// Installs a block-dominated `(sub . N)` proof at the entry of an `if` true branch without emitting extra IR.
pub fn xa_vlin_sv_apply_if_guard(vg: Val, env: Val, st: Val) -> Val {
    let b = xa_air_l_st_bname(st);
    if (vg.is_none() || (!stringp(b)) || al_truthy(&(xa_vlin_sv_notc_p(st)))) {
        cons(env, st)
    } else {
        let cur_v = xa_sb_get_val(nth(0, vg), env);
        if (!stringp(cur_v)) {
            cons(env, st)
        } else {
            cons(env, xa_vlin_sv_put_vs_dom(cur_v, nth(1, vg), nth(2, vg), b, st))
        }
    }
}

/// Notes a proven vector shape from a direct callee's single return-guard descriptor `(tvec kind N)` or `(tup N)`.
pub fn xa_vlin_sv_note_retguard(v: Val, rg0: Val, st: Val) -> Val {
    if ((!stringp(v)) || (!pairp(rg0)) || al_truthy(&(xa_vlin_sv_notc_p(st)))) {
        st
    } else if (al_eq(head(rg0), sym("tvec")) && numberp(nth(2, rg0))) {
        xa_vlin_sv_put_vs(v, xa_vlin_sv_kind_subtag(nth(1, rg0)), nth(2, rg0), st)
    } else if (al_eq(head(rg0), sym("tup")) && numberp(nth(1, rg0))) {
        xa_vlin_sv_put_vs(v, 104, nth(1, rg0), st)
    } else {
        st
    }
}

/// Notes proven vector shapes produced by `rt_b_*_vec_make` (constant length) and `rt_{b,fbip}_*_vec_set` (preserved).
pub fn xa_vlin_sv_note_rt_res(rt_name: Val, vnames: Val, res_v: Val, st: Val) -> Val {
    let rlen = (if stringp(rt_name) { rt_name.len() } else { 0 });
    if ((rlen < 12) ||
        (!stringp(res_v)) ||
        al_truthy(&(xa_vlin_sv_notc_p(st))) ||
        vnames.is_none() ||
        (!(al_truthy(&(string_eq_at(rt_name, al_wrap((rlen - 9)), "_vec_make"))) ||
            al_truthy(&(string_eq_at(rt_name, al_wrap((rlen - 8)), "_vec_set")))))) {
        st
    } else {
        let msub = xa_vlin_sv_make_subtag(rt_name);
        if numberp(msub) {
            let n = xa_vlin_sv_get_ci(head(vnames), st);
            if (numberp(n) && (n >= 0) && (n <= xa_vlin_sv_max_len(msub))) {
                xa_vlin_sv_put_vs(res_v, msub, n, st)
            } else {
                st
            }
        } else {
            let ssub = xa_vlin_sv_set_subtag(rt_name);
            if numberp(ssub) {
                let sv = xa_vlin_sv_get_vs(head(vnames), st);
                if (pairp(sv) && (head(sv) == ssub)) {
                    xa_vlin_sv_put_vs(res_v, ssub, tail(sv), st)
                } else {
                    st
                }
            } else {
                st
            }
        }
    }
}

/// Loads boxed `val` elements `[idx, end)` from plain vector SSA `src`, prepending them in reverse onto `acc`.
pub fn xa_vlin_sv_load_val_elems(src: Val, idx: Val, end: Val, acc: Val, st: Val) -> Val {
    if (idx >= end) {
        cons(acc, st)
    } else {
        let r = xa_air_l_emit1(
            "ve",
            "val",
            "l.load",
            vec![
                vec![sym("imm-type"), "val"],
                vec![sym("var"), src],
                vec![sym("imm-i"), al_wrap((11 + al_wrap((8 * idx))))]
            ],
            st
        );
        xa_vlin_sv_load_val_elems(src, al_wrap((idx + 1)), end, cons(vec![sym("var"), head(r)], acc), tail(r))
    }
}

/// Loads boxed `val` elements across `(src lo hi)` segments and constructs a fresh plain vector via `h.vec.new`.
pub fn xa_vlin_sv_emit_boxed_segs(out: Val, segs: Val, acc: Val, st: Val) -> Val {
    if segs.is_none() {
        let r = xa_air_l_emit1("vn", "val", "h.vec.new", reverse(acc), st);
        cons(head(r), xa_vlin_sv_put_vs(head(r), 104, out, tail(r)))
    } else {
        let seg = head(segs);
        let lr = xa_vlin_sv_load_val_elems(nth(0, seg), nth(1, seg), nth(2, seg), acc, st);
        xa_vlin_sv_emit_boxed_segs(out, tail(segs), head(lr), tail(lr))
    }
}

/// Copies `nbytes` from tagged vector `src` at `src-off` to untagged alloc `p` at `dst-off` using 8/4/1-byte moves.
pub fn xa_vlin_sv_copy_bytes(p: Val, dst_off: Val, src: Val, src_off: Val, nbytes: Val, st: Val) -> Val {
    if (nbytes <= 0) {
        st
    } else if (nbytes >= 8) {
        let lr = xa_air_l_emit1(
            "vw",
            "i64",
            "l.load",
            vec![vec![sym("imm-type"), "i64"], vec![sym("var"), src], vec![sym("imm-i"), src_off]],
            st
        );
        let st1 = xa_air_l_emit_0(
            "l.store",
            vec![
                vec![sym("imm-type"), "i64"],
                vec![sym("var"), p],
                vec![sym("imm-i"), dst_off],
                vec![sym("var"), head(lr)]
            ],
            tail(lr)
        );
        xa_vlin_sv_copy_bytes(p, al_wrap((dst_off + 8)), src, al_wrap((src_off + 8)), al_wrap((nbytes - 8)), st1)
    } else if (nbytes >= 4) {
        let lr = xa_air_l_emit1(
            "vd",
            "i32",
            "l.load",
            vec![vec![sym("imm-type"), "i32"], vec![sym("var"), src], vec![sym("imm-i"), src_off]],
            st
        );
        let st1 = xa_air_l_emit_0(
            "l.store",
            vec![
                vec![sym("imm-type"), "i32"],
                vec![sym("var"), p],
                vec![sym("imm-i"), dst_off],
                vec![sym("var"), head(lr)]
            ],
            tail(lr)
        );
        xa_vlin_sv_copy_bytes(p, al_wrap((dst_off + 4)), src, al_wrap((src_off + 4)), al_wrap((nbytes - 4)), st1)
    } else {
        let lr = xa_air_l_emit1(
            "vb",
            "i8",
            "l.load",
            vec![vec![sym("imm-type"), "i8"], vec![sym("var"), src], vec![sym("imm-i"), src_off]],
            st
        );
        let st1 = xa_air_l_emit_0(
            "l.store",
            vec![
                vec![sym("imm-type"), "i8"],
                vec![sym("var"), p],
                vec![sym("imm-i"), dst_off],
                vec![sym("var"), head(lr)]
            ],
            tail(lr)
        );
        xa_vlin_sv_copy_bytes(p, al_wrap((dst_off + 1)), src, al_wrap((src_off + 1)), al_wrap((nbytes - 1)), st1)
    }
}

/// Copies packed `(src byte-off nbytes)` segments sequentially into untagged alloc `p` starting at `dst-off`.
pub fn xa_vlin_sv_copy_segs(p: Val, dst_off: Val, segs: Val, st: Val) -> Val {
    if segs.is_none() {
        st
    } else {
        let seg = head(segs);
        let nb = nth(2, seg);
        let st1 = xa_vlin_sv_copy_bytes(p, dst_off, nth(0, seg), nth(1, seg), nb, st);
        xa_vlin_sv_copy_segs(p, al_wrap((dst_off + nb)), tail(segs), st1)
    }
}

/// Allocates a packed vector of `(sub . out)`, zeros any trailing padding word, copies `segs`, and tags with `(kind K)`.
pub fn xa_vlin_sv_emit_packed_segs(sub: Val, out: Val, segs: Val, st: Val) -> Val {
    let stride = xa_vlin_sv_subtag_stride(sub);
    let kind_str = xa_vlin_sv_subtag_kind(sub);
    let rawb = al_wrap((16 + al_wrap((out * stride))));
    let totb = (al_wrap((rawb + 7)) & -8);
    let hdr = al_wrap((al_wrap((totb * 256)) + sub));
    let pr = xa_air_l_emit1("vp", "ptr", "l.alloc", vec![vec![sym("imm-i"), totb], vec![sym("imm-i"), hdr]], st);
    let p = head(pr);
    let st1 = xa_air_l_emit_0(
        "l.store",
        vec![
            vec![sym("imm-type"), "i64"],
            vec![sym("var"), p],
            vec![sym("imm-i"), 8],
            vec![sym("imm-i"), out]
        ],
        tail(pr)
    );
    let st2 = if (rawb < totb) {
        xa_air_l_emit_0(
            "l.store",
            vec![
                vec![sym("imm-type"), "i64"],
                vec![sym("var"), p],
                vec![sym("imm-i"), al_wrap((totb - 8))],
                vec![sym("imm-i"), 0]
            ],
            st1
        )
    } else {
        st1
    };
    let st3 = xa_vlin_sv_copy_segs(p, 16, segs, st2);
    let tr = xa_air_l_emit1_facts(
        "vr",
        "val",
        "l.tag",
        vec![vec![sym("var"), p], vec![sym("imm-i"), 5]],
        vec![vec!["kind", kind_str]],
        st3
    );
    cons(head(tr), xa_vlin_sv_put_vs(head(tr), sub, out, tail(tr)))
}

/// Emits a small constant-length slice `[lo, hi)` of proven vector `(v, sub, n)` when within the inline cap, else nil.
pub fn xa_vlin_sv_try_slice(v: Val, sub: Val, n: Val, lo: Val, hi: Val, st: Val) -> Val {
    let out = (if (numberp(lo) && numberp(hi)) { (hi - lo) } else { -1 });
    let cap = (if (sub == 104) { 12 } else { 16 });
    if (numberp(lo) &&
        numberp(hi) &&
        (lo >= 0) &&
        (lo <= hi) &&
        (hi <= n) &&
        (out >= 0) &&
        (out <= cap)) {
        if (sub == 104) {
            xa_vlin_sv_emit_boxed_segs(out, vec![vec![v, lo, hi]], None, st)
        } else {
            let stride = xa_vlin_sv_subtag_stride(sub);
            xa_vlin_sv_emit_packed_segs(sub, out, vec![vec![v, al_wrap((11 + al_wrap((lo * stride)))), al_wrap((out * stride))]], st)
        }
    } else {
        None
    }
}

/// Attempts inline AIR-H lowering for small constant-length `vec-append`, `vec-sub`, `vec-take`, `vec-drop`, `vec-tail`.
pub fn xa_vlin_sv_try_call_rt(rt_name: Val, vnames: Val, st: Val) -> Val {
    if (al_truthy(&(xa_vlin_sv_notc_p(st))) || vnames.is_none()) {
        None
    } else if ((rt_name == "rt_b_vecx_append") && (xa_list_len(vnames) == 2)) {
        let va = nth(0, vnames);
        let vb = nth(1, vnames);
        let sa = xa_vlin_sv_get_vs(va, st);
        let sb = xa_vlin_sv_get_vs(vb, st);
        if (pairp(sa) && pairp(sb) && (head(sa) == head(sb)) && (al_wrap((tail(sa) + tail(sb))) <= 12)) {
            let sub = head(sa);
            let m = tail(sa);
            let n = tail(sb);
            let out = al_wrap((m + n));
            if (sub == 104) {
                xa_vlin_sv_emit_boxed_segs(out, vec![vec![va, 0, m], vec![vb, 0, n]], None, st)
            } else {
                let stride = xa_vlin_sv_subtag_stride(sub);
                xa_vlin_sv_emit_packed_segs(sub, out, vec![vec![va, 11, al_wrap((m * stride))], vec![vb, 11, al_wrap((n * stride))]], st)
            }
        } else {
            None
        }
    } else if ((rt_name == "rt_b_vecx_sub") && (xa_list_len(vnames) == 3)) {
        let sv = xa_vlin_sv_get_vs(nth(0, vnames), st);
        if pairp(sv) {
            xa_vlin_sv_try_slice(nth(0, vnames), head(sv), tail(sv), xa_vlin_sv_get_ci(nth(1, vnames), st), xa_vlin_sv_get_ci(nth(2, vnames), st), st)
        } else {
            None
        }
    } else if ((rt_name == "rt_b_vecx_take") && (xa_list_len(vnames) == 2)) {
        let sv = xa_vlin_sv_get_vs(nth(0, vnames), st);
        if pairp(sv) {
            xa_vlin_sv_try_slice(nth(0, vnames), head(sv), tail(sv), 0, xa_vlin_sv_get_ci(nth(1, vnames), st), st)
        } else {
            None
        }
    } else if ((rt_name == "rt_b_vecx_drop") && (xa_list_len(vnames) == 2)) {
        let sv = xa_vlin_sv_get_vs(nth(0, vnames), st);
        if pairp(sv) {
            xa_vlin_sv_try_slice(nth(0, vnames), head(sv), tail(sv), xa_vlin_sv_get_ci(nth(1, vnames), st), tail(sv), st)
        } else {
            None
        }
    } else if ((rt_name == "rt_b_vecx_tail") && (xa_list_len(vnames) == 1)) {
        let sv = xa_vlin_sv_get_vs(nth(0, vnames), st);
        if pairp(sv) {
            xa_vlin_sv_try_slice(nth(0, vnames), head(sv), tail(sv), 1, tail(sv), st)
        } else {
            None
        }
    } else {
        None
    }
}

/// Builds a closed-world frame `'vop` for constant-length vector append/slice builtins, or nil for other builtins.
pub fn xa_vlin_sv_cw_frame(bn: Val, args: Val, argc: Val) -> Val {
    if ((bn == "vec-append") && (argc == 2)) {
        vec![sym("vop"), sym("append"), 0, 0, 2]
    } else if ((bn == "vec-tail") && (argc == 1)) {
        vec![sym("vop"), sym("tail"), 1, 0, 1]
    } else if ((bn == "vec-sub") &&
        (argc == 3) &&
        numberp(nth(1, args)) &&
        (!(f64p(nth(1, args)))) &&
        numberp(nth(2, args)) &&
        (!(f64p(nth(2, args))))) {
        vec![sym("vop"), sym("sub"), nth(1, args), nth(2, args), 3]
    } else if ((bn == "vec-take") && (argc == 2) && numberp(nth(1, args)) && (!(f64p(nth(1, args))))) {
        vec![sym("vop"), sym("take"), 0, nth(1, args), 2]
    } else if ((bn == "vec-drop") && (argc == 2) && numberp(nth(1, args)) && (!(f64p(nth(1, args))))) {
        vec![sym("vop"), sym("drop"), nth(1, args), 0, 2]
    } else {
        None
    }
}

/// Extracts `(air-kind . N)` from a closed-world fixed-length vector kind `(S tvec k N)` or plain-vec kind, else nil.
pub fn xa_vlin_sv_cw_vec_shape(k: Val) -> Val {
    if (al_truthy(&(xa_air_l_cw_st_p(k))) &&
        al_eq(head(k), sym("s")) &&
        al_eq(nth(1, k), sym("tvec")) &&
        numberp(nth(3, k))) {
        cons(nth(2, k), nth(3, k))
    } else {
        let pl = xa_air_l_cw_st_plain_len(k);
        if numberp(pl) {
            cons("vec", pl)
        } else {
            None
        }
    }
}

/// Builds a closed-world fixed-length vector kind `(S tvec k N)` or `(S tup N)` for valid length `n`, else `'none`.
pub fn xa_vlin_sv_cw_mk_kind(k: Val, n: Val) -> Val {
    let sub = xa_vlin_sv_kind_subtag(k);
    if (sub.is_none() || (n < 0) || (n > xa_vlin_sv_max_len(sub))) {
        sym("none")
    } else if (k == "vec") {
        vec![sym("s"), sym("tup"), n]
    } else {
        vec![sym("s"), sym("tvec"), k, n]
    }
}

/// Evaluates a `'vop` closed-world frame over kind stack `vs`, preserving exact `(S tvec k N)`/`(S tup N)` shapes.
pub fn xa_vlin_sv_cw_step(fr: Val, vs: Val, ctx: Val) -> Val {
    let op = nth(1, fr);
    let a = nth(2, fr);
    let b = nth(3, fr);
    let pr = xa_air_l_cw_take(vs, nth(4, fr), None);
    let ks = xa_air_l_cw_k1_all(head(pr), None);
    let k0 = head(ks);
    let s0 = xa_vlin_sv_cw_vec_shape(k0);
    let res = (if al_eq(k0, sym("bot")) { sym("bot") } else { (if s0.is_none() { sym("none") } else { (if al_eq(op, sym("append")) { {
        let s1 = xa_vlin_sv_cw_vec_shape(nth(1, ks));
        if (pairp(s1) && (head(s0) == head(s1))) {
            xa_vlin_sv_cw_mk_kind(head(s0), (tail(s0) + tail(s1)))
        } else {
            sym("none")
        }
    } } else { (if al_eq(op, sym("sub")) { if ((a >= 0) && (a <= b) && (b <= tail(s0))) {
        xa_vlin_sv_cw_mk_kind(head(s0), (b - a))
    } else {
        sym("none")
    } } else { (if al_eq(op, sym("take")) { (if ((b >= 0) && (b <= tail(s0))) { xa_vlin_sv_cw_mk_kind(head(s0), b) } else { sym("none") }) } else { (if (al_eq(op, sym("drop")) || al_eq(op, sym("tail"))) { if ((a >= 0) && (a <= tail(s0))) {
        xa_vlin_sv_cw_mk_kind(head(s0), (tail(s0) - a))
    } else {
        sym("none")
    } } else { sym("none") }) }) }) }) }) });
    cons(cons(res, tail(pr)), ctx)
}

