// [Alien pure view (rust) | 149 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Joins opaque `"__unk__"` with `other`, preserving closed union only when `other` carries a negative effect obligation or typed pid.
pub fn xa_gtyp_join_unk(d1: Val, d2: Val, subst: Val) -> Val {
    if (al_truthy(&(xa_gtyp_eff_claim_neg_p(d1, subst))) ||
        al_truthy(&(xa_gtyp_eff_claim_neg_p(d2, subst))) ||
        al_truthy(&(xa_gtyp_type_has_typed_pid_p(d1, subst))) ||
        al_truthy(&(xa_gtyp_type_has_typed_pid_p(d2, subst)))) {
        xa_gtyp_mk_or_in(vec![d1, d2], subst)
    } else {
        "__unk__"
    }
}

/// True when two `"fn"` types should route through `xa-gtyp-join-fn`: always for matching arities, and under
/// `--strict-types` for mismatched arities so incompatible joins fail closed instead of erasing to `any`.
// local
fn xa_gtyp_join_fn_ok_p(d1: Val, d2: Val, subst: Val) -> Val {
    if pairp(d1) {
        if pairp(d2) {
            if (head(d1) == "fn") {
                if (head(d2) == "fn") {
                    if (xa_list_len(nth(1, d1)) == xa_list_len(nth(1, d2))) {
                        true
                    } else {
                        xa_gtyp_subst_strict_p(subst)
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

/// Explicit-stack gradual join of two types (bounded by 4x `xa-gtyp-size-lim` visited nodes): widens `(any, T)` to `any`,
/// preserves explicit `(? T)`, joins `"nil"` via `xa-gtyp-join-nil-with`, joins `"values"`, `"g"`, `"fn"` and same-length
/// heterogeneous vector literal slots element-wise, unifies `"uv"`s, rejects two differing nominal effect arguments outright
/// (invariant), splits differing `(pid M)` to a closed union (`xa-gtyp-pid-split-p`), merges heterogeneous list literal
/// element types (`xa-gtyp-het-list-join`), and otherwise keeps the side the other unifies into, bottom-filled.
pub fn xa_gtyp_join_eval(t1: Val, t2: Val, kstk: Val, dyn_: Val, n: Val, strict_p: Val) -> Val {
    let n1 = (n + 1);
    let _c = xa_gtyp_size_chk_in(n1, (4 * xa_gtyp_size_lim()), head(dyn_));
    let subst = head(dyn_);
    let d1 = xa_gtyp_deref_raw(t1, subst);
    let d2 = xa_gtyp_deref_raw(t2, subst);
    if (d1 == "__err__") {
        xa_gtyp_join_cont(d2, kstk, dyn_, n1, strict_p)
    } else if (d2 == "__err__") {
        xa_gtyp_join_cont(d1, kstk, dyn_, n1, strict_p)
    } else if ((d1 == "__unk__") || (d2 == "__unk__")) {
        xa_gtyp_join_cont(xa_gtyp_join_unk(d1, d2, subst), kstk, dyn_, n1, strict_p)
    } else if ((d1.is_none() || al_truthy(&(xa_gtyp_ea_p(d1)))) && pairp(d2) && (head(d2) == "eff")) {
        xa_gtyp_join_cont(d2, kstk, dyn_, n1, strict_p)
    } else if ((d2.is_none() || al_truthy(&(xa_gtyp_ea_p(d2)))) && pairp(d1) && (head(d1) == "eff")) {
        xa_gtyp_join_cont(d1, kstk, dyn_, n1, strict_p)
    } else if (al_truthy(&(xa_gtyp_ea_p(d1))) || al_truthy(&(xa_gtyp_ea_p(d2)))) {
        xa_gtyp_join_cont(xa_gtyp_join_ea(d1, d2, subst), kstk, dyn_, n1, strict_p)
    } else if (d1.is_none() || d2.is_none()) {
        xa_gtyp_join_cont(xa_gtyp_join_any_claim(d1, d2, subst), kstk, dyn_, n1, strict_p)
    } else if (al_truthy(&(xa_gtyp_ja_p(d1))) || al_truthy(&(xa_gtyp_ja_p(d2)))) {
        xa_gtyp_join_cont(xa_gtyp_join_ja(d1, d2, subst), kstk, dyn_, n1, strict_p)
    } else if (d1 == "nil") {
        xa_gtyp_join_cont(xa_gtyp_join_keep_neg(xa_gtyp_join_nil_with(d2, strict_p), d1, d2, subst), kstk, dyn_, n1, strict_p)
    } else if (d2 == "nil") {
        xa_gtyp_join_cont(xa_gtyp_join_keep_neg(xa_gtyp_join_nil_with(d1, strict_p), d1, d2, subst), kstk, dyn_, n1, strict_p)
    } else if (pairp(d1) && (head(d1) == "?") && pairp(d2) && (head(d2) == "?")) {
        xa_gtyp_join_eval(nth(1, d1), nth(1, d2), cons(vec![4, (if al_truthy(&(xa_nth_safe(2, d1))) { xa_nth_safe(2, d2) } else { None })], kstk), dyn_, n1, strict_p)
    } else if (pairp(d1) && (head(d1) == "?")) {
        xa_gtyp_join_eval(nth(1, d1), d2, cons(vec![4, xa_nth_safe(2, d1)], kstk), dyn_, n1, strict_p)
    } else if (pairp(d2) && (head(d2) == "?")) {
        xa_gtyp_join_eval(d1, nth(1, d2), cons(vec![4, xa_nth_safe(2, d2)], kstk), dyn_, n1, strict_p)
    } else if (pairp(d1) && (head(d1) == "values") && pairp(d2) && (head(d2) == "values")) {
        let a1 = nth(1, d1);
        let a2 = nth(1, d2);
        let expl = ((!((xa_nth_safe(2, d1)).is_none())) || (!((xa_nth_safe(2, d2)).is_none())));
        if (a1.is_none() && a2.is_none()) {
            xa_gtyp_join_cont((if al_truthy(&(expl)) { vec!["values", None, true] } else { vec!["values", None] }), kstk, dyn_, n1, strict_p)
        } else if (pairp(a1) && (xa_list_len(a1) == xa_list_len(a2))) {
            xa_gtyp_join_eval(head(a1), head(a2), cons(vec![3, None, tail(a1), tail(a2), expl], kstk), dyn_, n1, strict_p)
        } else {
            xa_gtyp_join_cont(xa_gtyp_join_keep_neg(None, d1, d2, subst), kstk, dyn_, n1, strict_p)
        }
    } else if ((pairp(d1) && (head(d1) == "values")) || (pairp(d2) && (head(d2) == "values"))) {
        xa_gtyp_join_cont(xa_gtyp_join_keep_neg(None, d1, d2, subst), kstk, dyn_, n1, strict_p)
    } else if ((pairp(d1) && (head(d1) == "uv")) || (pairp(d2) && (head(d2) == "uv"))) {
        let ur = xa_gtyp_unify_one(d1, d2, dyn_);
        if al_truthy(&(head(ur))) {
            xa_gtyp_join_cont(xa_gtyp_resolve_eval(d1, head(tail(ur)), None), kstk, tail(ur), n1, strict_p)
        } else {
            xa_gtyp_join_cont(xa_gtyp_join_keep_neg(None, d1, d2, subst), kstk, dyn_, n1, strict_p)
        }
    } else if (al_truthy(&(xa_gtrec_term_p(d1))) || al_truthy(&(xa_gtrec_term_p(d2)))) {
        let jr = xa_gtrec_join(d1, d2, dyn_, strict_p);
        xa_gtyp_join_cont(xa_gtyp_join_keep_neg(head(jr), d1, d2, head(tail(jr))), kstk, tail(jr), n1, strict_p)
    } else if (pairp(d1) && (head(d1) == "eff") && pairp(d2) && (head(d2) == "eff")) {
        if (xa_gtyp_fmt_eff(d1) == xa_gtyp_fmt_eff(d2)) {
            xa_gtyp_join_cont(d1, kstk, dyn_, n1, strict_p)
        } else {
            panic!("{}", concat("Type error: branches disagree on the invariant effect argument ", concat(xa_gtyp_fmt_eff(d1), concat(" vs ", xa_gtyp_fmt_eff(d2)))));
        }
    } else if (al_truthy(&(strict_p)) && al_truthy(&(xa_gtyp_pid_gradual_pair_p(d1, d2)))) {
        xa_gtyp_join_cont(xa_gtyp_pid_strict_join(d1, d2), kstk, dyn_, n1, strict_p)
    } else if (al_truthy(&(xa_gtyp_or_p(d1))) ||
        al_truthy(&(xa_gtyp_or_p(d2))) ||
        (!((xa_sym_join_gen(d1, d2)).is_none()))) {
        xa_gtyp_join_cont(xa_sym_join_or(d1, d2, subst), kstk, dyn_, n1, strict_p)
    } else if (al_truthy(&(xa_gtyp_vn_p(d1))) || al_truthy(&(xa_gtyp_vn_p(d2)))) {
        xa_gtyp_join_cont(xa_gtyp_join_keep_neg(xa_gtyp_join_vn(d1, d2, subst), d1, d2, subst), kstk, dyn_, n1, strict_p)
    } else if (stringp(d1) && stringp(d2)) {
        xa_gtyp_join_cont(xa_gtyp_join_strs_strict(d1, d2, subst), kstk, dyn_, n1, strict_p)
    } else if (pairp(d1) && pairp(d2) && (head(d1) == "tp") && (head(d2) == "tp")) {
        xa_gtyp_join_cont(xa_gtyp_join_keep_neg(xa_gtyp_join_tp_tp(d1, d2, subst), d1, d2, subst), kstk, dyn_, n1, strict_p)
    } else if (xa_gtyp_subst_strict_p(subst).is_none() &&
        ((al_truthy(&(xa_gtyp_vec_tp_p(d1))) && al_truthy(&(xa_gtyp_vec_any_p(d2, subst)))) ||
            (al_truthy(&(xa_gtyp_vec_tp_p(d2))) && al_truthy(&(xa_gtyp_vec_any_p(d1, subst)))))) {
        xa_gtyp_join_cont(xa_gtyp_join_keep_neg("vec", d1, d2, subst), kstk, dyn_, n1, strict_p)
    } else if (al_truthy(&(xa_gtyp_tp_scalar_ref_p(xa_gtyp_tp_ref_kind(d1)))) &&
        (xa_gtyp_tp_ref_kind(d1) == d2)) {
        xa_gtyp_join_cont(d2, kstk, dyn_, n1, strict_p)
    } else if (al_truthy(&(xa_gtyp_tp_scalar_ref_p(xa_gtyp_tp_ref_kind(d2)))) &&
        (xa_gtyp_tp_ref_kind(d2) == d1)) {
        xa_gtyp_join_cont(d1, kstk, dyn_, n1, strict_p)
    } else if al_truthy(&(xa_gtyp_pid_split_p(d1, d2, subst))) {
        xa_gtyp_join_cont(xa_gtyp_mk_or_in(vec![d1, d2], subst), kstk, dyn_, n1, strict_p)
    } else if (pairp(d1) &&
        pairp(d2) &&
        ((head(d1) == "g") || (head(d1) == "m")) &&
        ((head(d2) == "g") || (head(d2) == "m")) &&
        (nth(1, d1) == nth(1, d2)) &&
        (xa_list_len(nth(2, d1)) == xa_list_len(nth(2, d2))) &&
        pairp(nth(2, d1))) {
        let a1 = xa_gtyp_join_ev_args(nth(1, d1), nth(2, d1), nth(2, d2), 0, subst, None);
        let a2 = xa_gtyp_join_ev_args(nth(1, d1), nth(2, d2), nth(2, d1), 0, subst, None);
        let knd = (if ((head(d1) == "m") && (head(d2) == "m")) { 5 } else { 0 });
        xa_gtyp_join_eval(head(a1), head(a2), cons(vec![knd, nth(1, d1), None, tail(a1), tail(a2)], kstk), dyn_, n1, strict_p)
    } else if (pairp(d1) &&
        pairp(d2) &&
        (head(d1) == "g") &&
        (head(d2) == "g") &&
        (nth(1, d1) == "list") &&
        (xa_list_len(nth(2, d1)) == 1) &&
        (nth(1, d2) == "pair") &&
        (xa_list_len(nth(2, d2)) == 2) &&
        (xa_gtyp_deref(nth(1, nth(2, d2)), subst) == "nil")) {
        xa_gtyp_join_eval(head(nth(2, d1)), head(nth(2, d2)), cons(vec![0, "list", None, None, None], kstk), dyn_, n1, strict_p)
    } else if (pairp(d1) &&
        pairp(d2) &&
        (head(d1) == "g") &&
        (head(d2) == "g") &&
        (nth(1, d1) == "pair") &&
        (xa_list_len(nth(2, d1)) == 2) &&
        (xa_gtyp_deref(nth(1, nth(2, d1)), subst) == "nil") &&
        (nth(1, d2) == "list") &&
        (xa_list_len(nth(2, d2)) == 1)) {
        xa_gtyp_join_eval(head(nth(2, d1)), head(nth(2, d2)), cons(vec![0, "list", None, None, None], kstk), dyn_, n1, strict_p)
    } else if (pairp(d1) &&
        pairp(d2) &&
        (head(d1) == "g") &&
        (head(d2) == "g") &&
        (nth(1, d1) == "list") &&
        (xa_list_len(nth(2, d1)) == 1) &&
        (nth(1, d2) == "pair") &&
        (xa_list_len(nth(2, d2)) == 2)) {
        xa_gtyp_join_eval(vec!["g", "pair", vec![head(nth(2, d1)), d1]], d2, kstk, dyn_, n1, strict_p)
    } else if (pairp(d1) &&
        pairp(d2) &&
        (head(d1) == "g") &&
        (head(d2) == "g") &&
        (nth(1, d1) == "pair") &&
        (xa_list_len(nth(2, d1)) == 2) &&
        (nth(1, d2) == "list") &&
        (xa_list_len(nth(2, d2)) == 1)) {
        xa_gtyp_join_eval(d1, vec!["g", "pair", vec![head(nth(2, d2)), d2]], kstk, dyn_, n1, strict_p)
    } else if al_truthy(&(xa_gtyp_join_fn_ok_p(d1, d2, subst))) {
        xa_gtyp_join_fn(d1, d2, subst, kstk, dyn_, n1, strict_p)
    } else if (stringp(d2) &&
        pairp(d1) &&
        ((head(d1) == "g") || (head(d1) == "m")) &&
        al_truthy(&(xa_gtyp_gradual_compat_p(d1, d2)))) {
        xa_gtyp_join_cont((if al_truthy(&(xa_gtyp_eff_erase_bad_p(d1, subst))) { xa_gtyp_mk_or_in(vec![d1, xa_gtyp_norm_base(d2)], subst) } else { (if ((!strict_p.is_none()) &&
            al_eq(xa_gtyp_inv_mode(nth(1, d1)), sym("strict")) &&
            (xa_gtyp_claim_bot_p(vec![d1], subst)).is_none()) { d1 } else { xa_gtyp_join_keep_neg(xa_gtyp_norm_base(d2), d1, d2, subst) }) }), kstk, dyn_, n1, strict_p)
    } else if (stringp(d1) &&
        pairp(d2) &&
        ((head(d2) == "g") || (head(d2) == "m")) &&
        al_truthy(&(xa_gtyp_gradual_compat_p(d2, d1)))) {
        xa_gtyp_join_cont((if al_truthy(&(xa_gtyp_eff_erase_bad_p(d2, subst))) { xa_gtyp_mk_or_in(vec![xa_gtyp_norm_base(d1), d2], subst) } else { (if ((!strict_p.is_none()) &&
            al_eq(xa_gtyp_inv_mode(nth(1, d2)), sym("strict")) &&
            (xa_gtyp_claim_bot_p(vec![d2], subst)).is_none()) { d2 } else { xa_gtyp_join_keep_neg(xa_gtyp_norm_base(d1), d1, d2, subst) }) }), kstk, dyn_, n1, strict_p)
    } else if (stringp(d2) &&
        pairp(d1) &&
        (head(d1) == "h") &&
        al_truthy(&(xa_gtyp_het_compat_str_p(d1, d2)))) {
        xa_gtyp_join_cont(xa_gtyp_join_het_keep(d1, xa_gtyp_norm_base(d2), subst), kstk, dyn_, n1, strict_p)
    } else if (stringp(d1) &&
        pairp(d2) &&
        (head(d2) == "h") &&
        al_truthy(&(xa_gtyp_het_compat_str_p(d2, d1)))) {
        xa_gtyp_join_cont(xa_gtyp_join_het_keep(d2, xa_gtyp_norm_base(d1), subst), kstk, dyn_, n1, strict_p)
    } else if (pairp(d1) &&
        pairp(d2) &&
        (head(d1) == "h") &&
        ((head(d2) == "g") || (head(d2) == "m")) &&
        al_truthy(&(xa_gtyp_het_compat_g_p(d1, d2, head(dyn_))))) {
        xa_gtyp_join_cont(xa_gtyp_join_het_keep(d1, d2, subst), kstk, dyn_, n1, strict_p)
    } else if (pairp(d1) &&
        pairp(d2) &&
        (head(d2) == "h") &&
        ((head(d1) == "g") || (head(d1) == "m")) &&
        al_truthy(&(xa_gtyp_het_compat_g_p(d2, d1, head(dyn_))))) {
        xa_gtyp_join_cont(xa_gtyp_join_het_keep(d2, d1, subst), kstk, dyn_, n1, strict_p)
    } else if (pairp(d1) &&
        pairp(d2) &&
        (head(d1) == "h") &&
        (head(d2) == "h") &&
        (nth(1, d1) == "list") &&
        (nth(1, d2) == "list")) {
        xa_gtyp_join_cont(xa_gtyp_het_list_join(d1, d2, subst), kstk, dyn_, n1, strict_p)
    } else if (al_truthy(&(xa_gtyp_het_vec_slots_p(d1))) &&
        al_truthy(&(xa_gtyp_het_vec_slots_p(d2))) &&
        (xa_list_len(nth(2, d1)) == xa_list_len(nth(2, d2)))) {
        let l1 = nth(2, d1);
        let l2 = nth(2, d2);
        xa_gtyp_join_eval(head(l1), head(l2), cons(vec![6, None, tail(l1), tail(l2)], kstk), dyn_, n1, strict_p)
    } else {
        let jr = xa_gtyp_join_eval_fallback(d1, d2, subst, dyn_, strict_p);
        xa_gtyp_join_cont(xa_gtyp_join_keep_neg(head(jr), d1, d2, subst), kstk, tail(jr), n1, strict_p)
    }
}

/// Join arm for two bare type names: numeric lattice, pair/list -> list, vec/struct -> vec, else nil.
// local
fn xa_gtyp_join_strs(d1: Val, d2: Val) -> Val {
    let s1 = xa_gtyp_norm_base(d1);
    let s2 = xa_gtyp_norm_base(d2);
    if (s1 == s2) {
        s1
    } else if (!((xa_gtyp_num_join_base(s1, s2)).is_none())) {
        xa_gtyp_num_join_base(s1, s2)
    } else if (((s1 == "pair") && (s2 == "list")) || ((s2 == "pair") && (s1 == "list"))) {
        "list"
    } else if (((s1 == "vec") && al_truthy(&(xa_typ_is_struct_p(s2))) && xa_trdyn_cty_name(s2).is_none()) ||
        ((s2 == "vec") && al_truthy(&(xa_typ_is_struct_p(s1))) && xa_trdyn_cty_name(s1).is_none())) {
        "vec"
    } else {
        None
    }
}

/// Join arm for two `(tp ...)` type parameters: identical name keeps matching refined kind, otherwise closes
/// to a union under `--strict-types` or bottoms to `nil` in gradual mode.
// local
fn xa_gtyp_join_tp_tp(d1: Val, d2: Val, subst: Val) -> Val {
    if (!(nth(1, d1) == nth(1, d2))) {
        if al_truthy(&(xa_gtyp_subst_strict_p(subst))) {
            xa_gtyp_mk_or_in(vec![xa_gtyp_strip_vec_tp(d1), xa_gtyp_strip_vec_tp(d2)], subst)
        } else {
            None
        }
    } else if ((!xa_gtyp_tp_ref_kind(d1).is_none()) && (xa_gtyp_tp_ref_kind(d1) == xa_gtyp_tp_ref_kind(d2))) {
        d1
    } else {
        vec!["tp", nth(1, d1)]
    }
}

/// Fallback join arm: try to unify each side into the other and keep the winner's bottom slots filled, or a closed
/// union under `--strict-types` when a typed pid or rigid type parameter would otherwise erase to `any`.
// local
fn xa_gtyp_join_eval_fallback(d1: Val, d2: Val, subst: Val, dyn_: Val, strict_p: Val) -> Val {
    if al_truthy(&(xa_gtyp_ja_wash_p(d1, d2, subst))) {
        cons(None, dyn_)
    } else {
        let ur = xa_gtyp_unify_one(d1, d2, dyn_);
        if al_truthy(&(head(ur))) {
            cons(xa_gtyp_bot_keep(d1, d2, head(tail(ur))), tail(ur))
        } else {
            let ur2 = xa_gtyp_unify_one(d2, d1, dyn_);
            if al_truthy(&(head(ur2))) {
                cons(xa_gtyp_bot_keep(d2, d1, head(tail(ur2))), tail(ur2))
            } else {
                cons(
                    if ((al_truthy(&(strict_p)) &&
                                (al_truthy(&(xa_gtyp_type_has_typed_pid_p(d1, subst))) ||
                                    al_truthy(&(xa_gtyp_type_has_typed_pid_p(d2, subst))))) ||
                            al_truthy(&(xa_gtyp_strict_nt_split_p(d1, d2, subst))) ||
                            (al_truthy(&(xa_gtyp_subst_strict_p(subst))) &&
                                (al_truthy(&(xa_gtyp_tp_closed_join_p(d1))) ||
                                    al_truthy(&(xa_gtyp_tp_closed_join_p(d2))) ||
                                    (al_truthy(&(xa_gtyp_type_has_tp_p(d1, subst))) &&
                                        al_truthy(&(xa_gtyp_type_has_bare_pid_p(d2, subst)))) ||
                                    (al_truthy(&(xa_gtyp_type_has_tp_p(d2, subst))) &&
                                        al_truthy(&(xa_gtyp_type_has_bare_pid_p(d1, subst))))))) {
                        xa_gtyp_mk_or_in(vec![xa_gtyp_strip_vec_tp(d1), xa_gtyp_strip_vec_tp(d2)], subst)
                    } else {
                        None
                    },
                    dyn_
                )
            }
        }
    }
}

/// Branch join `r` of a heterogeneous type `h` with a bare or `any`-element container, kept when `h` owes a negative
/// effect obligation that `r` no longer does: a list joins as an element-less list owing both sides' obligations, any
/// other container as the closed union of both sides, so the obligation survives the join.
pub fn xa_gtyp_join_het_keep(h: Val, r: Val, subst: Val) -> Val {
    if ((xa_gtyp_eff_claim_neg_p(h, subst)).is_none() ||
        al_truthy(&(xa_gtyp_eff_claim_neg_p(r, subst)))) {
        r
    } else if (nth(1, h) == "list") {
        xa_gtyp_mk_h("list", None, xa_gtyp_het_own_obl(h, subst))
    } else {
        xa_gtyp_mk_or_in(vec![h, r], subst)
    }
}

/// Continuation step of `xa-gtyp-join-eval` rebuilding joined `"g"`, `"m"`, `"fn"`, `"values"`, heterogeneous vector and
/// `"?"` type terms while threading node count `n`.
pub fn xa_gtyp_join_cont(val: Val, kstk: Val, dyn_: Val, n: Val, strict_p: Val) -> Val {
    if kstk.is_none() {
        cons(val, dyn_)
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if ((kind == 0) || (kind == 5)) {
            let ndone = cons(val, nth(2, fr));
            let r1 = nth(3, fr);
            let r2 = nth(4, fr);
            if r1.is_none() {
                xa_gtyp_join_cont(vec![(if (kind == 5) { "m" } else { "g" }), nth(1, fr), reverse(ndone)], rem, dyn_, n, strict_p)
            } else {
                xa_gtyp_join_eval(head(r1), head(r2), cons(vec![kind, nth(1, fr), ndone, tail(r1), tail(r2)], rem), dyn_, n, strict_p)
            }
        } else if (kind == 1) {
            let ndone = cons(val, nth(1, fr));
            let r1 = nth(2, fr);
            let r2 = nth(3, fr);
            if r1.is_none() {
                xa_gtyp_join_eval(nth(4, fr), nth(5, fr), cons(vec![2, reverse(ndone), nth(6, fr)], rem), dyn_, n, strict_p)
            } else {
                xa_gtyp_join_eval(head(r1), head(r2), cons(vec![1, ndone, tail(r1), tail(r2), nth(4, fr), nth(5, fr), nth(6, fr)], rem), dyn_, n, strict_p)
            }
        } else if (kind == 2) {
            xa_gtyp_join_cont(xa_gtyp_mk_fn(nth(1, fr), val, nth(2, fr)), rem, dyn_, n, strict_p)
        } else if (kind == 3) {
            let ndone = cons(val, nth(1, fr));
            let r1 = nth(2, fr);
            let r2 = nth(3, fr);
            let expl = nth(4, fr);
            if r1.is_none() {
                xa_gtyp_join_cont(if al_truthy(&(expl)) {
                    vec!["values", reverse(ndone), true]
                } else {
                    vec!["values", reverse(ndone)]
                }, rem, dyn_, n, strict_p)
            } else {
                xa_gtyp_join_eval(head(r1), head(r2), cons(vec![3, ndone, tail(r1), tail(r2), expl], rem), dyn_, n, strict_p)
            }
        } else if (kind == 6) {
            let ndone = cons(val, nth(1, fr));
            let r1 = nth(2, fr);
            let r2 = nth(3, fr);
            if r1.is_none() {
                xa_gtyp_join_cont(vec!["h", "vec", reverse(ndone)], rem, dyn_, n, strict_p)
            } else {
                xa_gtyp_join_eval(head(r1), head(r2), cons(vec![6, ndone, tail(r1), tail(r2)], rem), dyn_, n, strict_p)
            }
        } else {
            xa_gtyp_join_cont(xa_gtyp_mk_opt_k(val, nth(1, fr)), rem, dyn_, n, strict_p)
        }
    }
}

/// Joins two branch types during generic inference: ignores `"__err__"`, unifies UVs, and widens gradual mismatches,
/// except that a side owing a negative effect obligation keeps it (`xa-gtyp-join-top-keep-neg`).
pub fn xa_gtyp_join2(t1: Val, t2: Val, dyn_: Val) -> Val {
    xa_gtyp_join_top_keep_neg(t1, t2, xa_gtyp_join_eval(t1, t2, None, dyn_, 0, None))
}

/// Joins two branch types with explicit strictness flag `strict-p` (`t` promotes `"nil"` + `T` to `(? T)`), keeping a
/// negative effect obligation as `xa-gtyp-join2` does.
pub fn xa_gtyp_join2_strict(t1: Val, t2: Val, dyn_: Val, strict_p: Val) -> Val {
    xa_gtyp_join_top_keep_neg(t1, t2, xa_gtyp_join_eval(t1, t2, None, dyn_, 0, strict_p))
}

/// Rebinds a local and replaces its variant/alias facts while advancing the binding version; a fresh (non-shadowing)
/// name skips the metadata updates, but a shadowing rebind always advances the version so stale aliases stay dead.
pub fn xa_gtyp_env_rebind(vn: Val, tp: Val, alias: Val, env: Val) -> Val {
    let tm0 = head(env);
    let shd = (if (!tm0.is_none()) { xa_sb_has_p(vn, tm0) } else { None });
    let tm = xa_avl_put(vn, tp, tm0);
    let vt0 = tail(env);
    let vempty = (vt0.is_none() || (vt0.len() == 0));
    if (!al_truthy(&(shd))) {
        cons(
            tm,
            (if (!alias.is_none()) { xa_avl_put(concat(" ?al:", vn), alias, vt0) } else { (if vt0.is_none() { HashMap::new() } else { vt0 }) })
        )
    } else if al_truthy(&(vempty)) {
        cons(
            tm,
            map_put(if alias.is_none() {
                HashMap::new()
            } else {
                xa_avl_put(concat(" ?al:", vn), alias, HashMap::new())
            }, concat(" ?ver:", vn), 1)
        )
    } else {
        let vkey = concat(" ?ver:", vn);
        let ver = xa_sb_get_val(vkey, vt0);
        let nver = (if (al_truthy(&(ver)) || al_truthy(&(xa_sb_has_p(vkey, vt0)))) { (ver + 1) } else { 1 });
        let vt1 = (if al_truthy(&(xa_sb_has_p(vn, vt0))) { map_put(vt0, vn, None) } else { vt0 });
        let akey = concat(" ?al:", vn);
        let vt2 = if ((!alias.is_none()) || al_truthy(&(xa_sb_has_p(akey, vt1)))) {
            map_put(vt1, akey, alias)
        } else {
            vt1
        };
        let lkey = concat(" ?le:", vn);
        let vt3 = (if al_truthy(&(xa_sb_has_p(lkey, vt2))) { map_put(vt2, lkey, None) } else { vt2 });
        cons(tm, map_put(vt3, vkey, nver))
    }
}

/// Updates a variable's generic type and invalidates variant facts or aliases from its old binding.
pub fn xa_gtyp_env_put(vn: Val, tp: Val, env: Val) -> Val {
    xa_gtyp_env_rebind(vn, tp, None, env)
}

/// Binds `vn` to `tp` and records a version-checked immutable alias to `rhs` when `rhs` is an unmutated local symbol.
pub fn xa_gtyp_env_put_alias(vn: Val, tp: Val, rhs: Val, evalenv: Val, mset: Val, cenv: Val) -> Val {
    let alias = if (symbolp(rhs) && (!rhs.is_none()) && (xa_sb_has_p(vn, mset)).is_none()) {
        {
            let rnm = rhs.to_string();
            if ((!(rnm == vn)) &&
                (xa_sb_has_p(rnm, mset)).is_none() &&
                al_truthy(&(xa_sb_has_p(rnm, head(evalenv))))) {
                let vt = tail(evalenv);
                if (vt.is_none() || (vt.len() == 0)) {
                    cons(rnm, 0)
                } else {
                    let evh = xa_sb_get(concat(" ?ver:", rnm), vt);
                    cons(rnm, (if evh.is_none() { 0 } else { tail(evh) }))
                }
            } else {
                None
            }
        }
    } else {
        None
    };
    xa_gtyp_env_rebind(vn, tp, alias, cenv)
}

/// Propagates an ADT variant refinement along version-checked immutable `let` aliases (e.g., `match` scrutinee temps).
pub fn xa_gtyp_refine_alias_chain(cur: Val, rt: Val, vfields: Val, env1: Val, vt1: Val, steps: Val) -> Val {
    let env2 = (if rt.is_none() { env1 } else { xa_avl_put(cur, rt, env1) });
    let vt2 = xa_avl_put(cur, vfields, vt1);
    let ahit = (if (steps <= 0) { None } else { xa_avl_get(concat(" ?al:", cur), vt2) });
    if (ahit.is_none() || tail(ahit).is_none()) {
        cons(env2, vt2)
    } else {
        let tgt = head(tail(ahit));
        let ever = tail(tail(ahit));
        let vh = xa_avl_get(concat(" ?ver:", tgt), vt2);
        let aver = (if vh.is_none() { 0 } else { tail(vh) });
        if (aver == ever) {
            xa_gtyp_refine_alias_chain(tgt, rt, vfields, env2, vt2, (steps - 1))
        } else {
            cons(env2, vt2)
        }
    }
}

/// In-place `!map` fast builder for initial function parameter environments when `env` starts empty.
// local
// !unique: tm: !map, -> !map
fn xa_gtyp_env_bind_params_u(params: Val, ptypes: Val, tm: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if params.is_none() {
        tm
    } else {
        xa_gtyp_env_bind_params_u(tail(params), (if ptypes.is_none() { None } else { tail(ptypes) }), map_put(tm, head(params).to_string(), (if ptypes.is_none() { None } else { head(ptypes) })))
    }
}

/// Binds formal parameters to their instantiated generic types in the local generic type environment.
pub fn xa_gtyp_env_bind_params(params: Val, ptypes: Val, env: Val) -> Val {
    if params.is_none() {
        env
    } else if (head(env).is_none() && tail(env).is_none()) {
        cons(xa_gtyp_env_bind_params_u(params, ptypes, HashMap::new()), HashMap::new())
    } else {
        let tp = (if ptypes.is_none() { None } else { head(ptypes) });
        let rp = (if ptypes.is_none() { None } else { tail(ptypes) });
        xa_gtyp_env_bind_params(tail(params), rp, xa_gtyp_env_put(head(params).to_string(), tp, env))
    }
}

/// Tests whether union member `m` is an instance of the ADT `dstr` (`"struct:<name>"`) a variant tag belongs to.
pub fn xa_gtyp_adt_of_tag_p(m: Val, dstr: Val) -> Val {
    (
        (stringp(m) && (m == dstr)) ||
        (pairp(m) && ((head(m) == "g") && (concat("struct:", nth(1, m)) == dstr)))
    )
}

/// Tests whether a closed-union member other than the matched ADT can never pass that ADT's `match` discriminant
/// test (a vector holding the variant's tag fixnum in slot 0): non-vectors fail `vecp`, a struct keeps a header symbol
/// in slot 0, and another ADT's variants carry other tags. A plain vector or tuple may hold that fixnum and a `pvec` is
/// opaque to the test's flat-vector reads (rejected on it), so they (or a member of unknown kind) block narrowing.
pub fn xa_gtyp_adt_tag_other_safe_p(m: Val) -> Val {
    let k = xa_gtyp_member_kind(m);
    ((!k.is_none()) && (!(al_truthy(&(xa_str_in(k, "vec", "tuple", "pvec"))))))
}

/// Scans a closed union's members for the single instance of ADT `dstr`, returning it when every other member
/// is safe per `xa-gtyp-adt-tag-other-safe-p`, else nil. A newtype member is judged by its erased base, so one over
/// `dstr` itself (which passes the discriminant test) keeps the union whole.
pub fn xa_gtyp_adt_tag_member_loop(ms: Val, dstr: Val, subst: Val, hit: Val, st0: Val) -> Val {
    if ms.is_none() {
        hit
    } else {
        let m = xa_gtyp_deref(head(ms), subst);
        let nt = xa_mty_nt_member_p(m, st0);
        let rm = (if al_truthy(&(nt)) { xa_mty_nt_rt_member(m, st0) } else { m });
        if (al_truthy(&(nt)) && al_truthy(&(xa_gtyp_adt_of_tag_p(rm, dstr)))) {
            None
        } else if al_truthy(&(xa_gtyp_adt_of_tag_p(m, dstr))) {
            if hit.is_none() {
                xa_gtyp_adt_tag_member_loop(tail(ms), dstr, subst, m, st0)
            } else {
                None
            }
        } else if al_truthy(&(if al_truthy(&(nt)) {
            xa_gtyp_adt_tag_other_safe_p(xa_mty_nt_base_str(rm))
        } else {
            xa_gtyp_adt_tag_other_safe_p(m)
        })) {
            xa_gtyp_adt_tag_member_loop(tail(ms), dstr, subst, hit, st0)
        } else {
            None
        }
    }
}

/// Member of a closed-union or nullable scrutinee type `vt` that a passed discriminant test for variant tag
/// `tagk` proves the value has (`(? (Opt i64))` or `(or (Opt i64) str)` -> `(Opt i64)`), or nil when `vt`
/// is neither or the tag cannot single one member out soundly.
pub fn xa_gtyp_adt_tag_member(vt: Val, tagk: Val, st0: Val, subst: Val) -> Val {
    let dstr = xa_sb_get_val(concat("datatag:", tagk.to_string()), st0);
    let isopt = (pairp(vt) && (head(vt) == "?"));
    let inner = (if al_truthy(&(isopt)) { xa_gtyp_deref(nth(1, vt), subst) } else { vt });
    if (!stringp(dstr)) {
        None
    } else if al_truthy(&(xa_gtyp_or_p(inner))) {
        xa_gtyp_adt_tag_member_loop(nth(1, inner), dstr, subst, None, st0)
    } else if (al_truthy(&(isopt)) && al_truthy(&(xa_gtyp_adt_of_tag_p(inner, dstr)))) {
        inner
    } else {
        None
    }
}

/// Refines a generic or concrete ADT variable's per-field types in `env` for discriminant `tagk` via `__xa_data_meta`.
/// A nullable or closed-union variable is first narrowed to the ADT member the passed tag test proves.
pub fn xa_gtyp_refine_adt_var(vnm: Val, tagk: Val, env0: Val, state: Val, dyn_: Val) -> Val {
    let vhit = xa_avl_get(vnm, head(env0));
    if vhit.is_none() {
        env0
    } else {
        let vt0 = xa_gtyp_deref(tail(vhit), head(dyn_));
        let um = xa_gtyp_adt_tag_member(vt0, tagk, state[3], head(dyn_));
        let vt = (if um.is_none() { vt0 } else { um });
        let env = (if um.is_none() { env0 } else { xa_gtyp_env_put(vnm, um, env0) });
        if ((pairp(vt) && (head(vt) == "g")) || (stringp(vt) && al_truthy(&(xa_typ_is_struct_p(vt))))) {
            let isgen = (pairp(vt) && (head(vt) == "g"));
            let tname = if al_truthy(&(isgen)) {
                nth(1, vt)
            } else {
                (&vt[7..vt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            };
            let targs = (if al_truthy(&(isgen)) { nth(2, vt) } else { None });
            let st0 = state[3];
            let dthit = xa_sb_get_val(concat("datatag:", tagk.to_string()), st0);
            if ((!dthit.is_none()) && (dthit == concat("struct:", tname))) {
                let dhit = xa_sb_get_val(concat("data:", tname), st0);
                let tm = xa_sb_get_val(concat(" ?typmeta:", tname), st0);
                if ((!dhit.is_none()) && (!tm.is_none())) {
                    let base = head(dhit);
                    let idx = (tagk - base);
                    let tparams = nth(1, tm);
                    let rawvars = nth(2, tm);
                    if ((idx >= 0) && (idx < xa_list_len(rawvars))) {
                        let rawfields = tail(nth(idx, rawvars));
                        let tmap = (if al_truthy(&(isgen)) { xa_gtyp_bind_tmap(tparams, targs, None) } else { None });
                        let vfields = xa_gtyp_raw_list(rawfields, tmap, st0, None);
                        let rt = if al_truthy(&(isgen)) {
                            {
                                let vtmap = xa_gtyp_variant_tmap(tparams, rawfields, tmap);
                                let ntargs = xa_gtyp_uvs_from_tmap(tparams, vtmap, None);
                                vec!["g", tname, ntargs]
                            }
                        } else {
                            None
                        };
                        xa_gtyp_refine_alias_chain(vnm, rt, vfields, head(env), tail(env), 16)
                    } else {
                        env
                    }
                } else {
                    env
                }
            } else {
                env
            }
        } else {
            env
        }
    }
}

/// Verifies a builtin operator symbol in a refinement guard is unshadowed (either a `__xa_b_` alias or absent
/// from lexical `env` and module `funs`).
pub fn xa_gtyp_unshadowed_bi_p(raw_hn: Val, env: Val, state: Val) -> Val {
    al_or(
        xa_bi_alias_p(raw_hn),
        || ((xa_avl_get(raw_hn, head(env))).is_none() && (xa_sb_get(raw_hn, state[1])).is_none())
    )
}

/// Extracts `(var-name . tag-int)` from an unshadowed ADT discriminant equality test `(eq|fx=|= (vec-ref v 0) k)`.
pub fn xa_gtyp_tag_eq_pair(condexpr: Val, env: Val, state: Val) -> Val {
    if (pairp(condexpr) && symbolp(head(condexpr)) && (xa_list_len(tail(condexpr)) == 2)) {
        let rhn = head(condexpr).to_string();
        let hn = xa_bi_name(rhn);
        if (((hn == "eq") || (hn == "fx=") || (hn == "=")) &&
            al_truthy(&(xa_gtyp_unshadowed_bi_p(rhn, env, state)))) {
            let a = nth(1, condexpr);
            let b = nth(2, condexpr);
            if (pairp(a) &&
                symbolp(head(a)) &&
                (xa_bi_name(head(a).to_string()) == "vec-ref") &&
                al_truthy(&(xa_gtyp_unshadowed_bi_p(head(a).to_string(), env, state))) &&
                (xa_list_len(tail(a)) == 2) &&
                symbolp(nth(1, a)) &&
                (nth(2, a) == 0) &&
                numberp(b)) {
                cons((nth(1, a)).to_string(), b)
            } else if (pairp(b) &&
                symbolp(head(b)) &&
                (xa_bi_name(head(b).to_string()) == "vec-ref") &&
                al_truthy(&(xa_gtyp_unshadowed_bi_p(head(b).to_string(), env, state))) &&
                (xa_list_len(tail(b)) == 2) &&
                symbolp(nth(1, b)) &&
                (nth(2, b) == 0) &&
                numberp(a)) {
                cons((nth(1, b)).to_string(), a)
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

/// Tests whether a type is a function type with at least one parameter (never a valid `xa-try` thunk).
pub fn xa_gtyp_fn_arity_pos_p(tp: Val, dyn_: Val) -> Val {
    let d = xa_gtyp_deref(tp, head(dyn_));
    (pairp(d) && ((head(d) == "fn") && (pairp(tail(d)) && pairp(nth(1, d)))))
}

/// A call head still names the builtin (no local binding or module function shadows it), so a type test through it
/// may narrow its argument.
pub fn xa_gtyp_builtin_head_p(hs: Val, env: Val, state: Val) -> Val {
    ((xa_sb_has_p(hs, head(env))).is_none() && (xa_sb_has_p(hs, state[1])).is_none())
}

/// Maps a canonical union member type to the runtime kind name predicate narrowing reasons about (a record is a
/// `map`), or `nil` when the member's runtime kind is not statically known (rigid type parameters, unification variables).
pub fn xa_gtyp_member_kind(m: Val) -> Val {
    if (m == "__unk__") {
        None
    } else if stringp(m) {
        if al_truthy(&(xa_typ_is_struct_p(m))) {
            "struct"
        } else if al_truthy(&(xa_sym_lit_p(m))) {
            "sym"
        } else if (m == "i64b") {
            "int"
        } else {
            m
        }
    } else if pairp(m).is_none() {
        None
    } else if (head(m) == "fn") {
        "fn"
    } else if (head(m) == "vn") {
        nth(1, m)
    } else if al_truthy(&(xa_gtrec_term_p(m))) {
        "map"
    } else if ((head(m) == "g") || (head(m) == "m") || (head(m) == "h")) {
        let c = nth(1, m);
        if al_truthy(&(xa_str_in(c, "list", "vec", "pvec", "map", "pair", "future", "pid", "tuple"))) {
            c
        } else {
            "struct"
        }
    } else {
        None
    }
}

/// `xa-gtyp-member-kind` as the runtime tests see a member: a newtype member (`xa-mty-nt-member-p`) has the kind of
/// its erased base (resolved through `st0`, a record base a `map` and a tuple a `tuple` by `xa-mty-nt-base-str`; `nil`
/// when the base is not known), since every test of the base passes the newtype's values as it passes the base's own.
pub fn xa_gtyp_member_kind_st(m: Val, st0: Val) -> Val {
    if al_truthy(&(xa_mty_nt_member_p(m, st0))) {
        let s = xa_mty_nt_base_str(xa_mty_nt_rt_member(m, st0));
        if s.is_none() {
            None
        } else {
            xa_gtyp_member_kind(s)
        }
    } else {
        xa_gtyp_member_kind(m)
    }
}

/// Tests whether 1-arg builtin predicate `bn` is GUARANTEED true for every value of runtime kind `k`; the
/// conservative gaps (`numberp` vs `f64`, `fixnump` vs a 61..64-bit `allowbig` `i64`, `symbolp` vs `bool`, `pairp`
/// vs a `list`/`pair` that may be the empty list, `vecp` vs `pvec`, `__xa_plain_vec_p` vs raw `f64`/`i64` structs)
/// are what keeps false-branch union narrowing sound.
pub fn xa_gtyp_pred_kind_must_p(bn: Val, k: Val) -> Val {
    if k.is_none() {
        None
    } else if (bn == "stringp") {
        (k == "str")
    } else if (bn == "f64p") {
        (k == "f64")
    } else if (bn == "numberp") {
        ((k == "i64") || (k == "int"))
    } else if (bn == "integerp") {
        ((k == "i64") || (k == "int"))
    } else if (bn == "symbolp") {
        (k == "sym")
    } else if (bn == "slicep") {
        (k == "slice")
    } else if (bn == "strbufp") {
        (k == "strbuf")
    } else if (bn == "ext-bytes-p") {
        (k == "ext-bytes")
    } else if (bn == "mut-bytes-p") {
        (k == "mut-bytes")
    } else if (bn == "pidp") {
        (k == "pid")
    } else if (bn == "pairp") {
        None
    } else if (bn == "mapp") {
        (k == "map")
    } else if (bn == "pvecp") {
        (k == "pvec")
    } else if (bn == "functionp") {
        (k == "fn")
    } else if (bn == "futurep") {
        (k == "future")
    } else if (bn == "vecp") {
        xa_str_in(k, "vec", "tuple", "struct")
    } else if (bn == "__xa_plain_vec_p") {
        xa_str_in(k, "vec", "tuple")
    } else if al_truthy(&(xa_str_in(bn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp"))) {
        (k == (&bn[0..(bn.len() - 1)] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        None
    }
}

/// Tests whether 1-arg builtin predicate `bn` CAN hold for some value of runtime kind `k` (unknown kinds always can).
pub fn xa_gtyp_pred_kind_may_p(bn: Val, k: Val) -> Val {
    if k.is_none() {
        true
    } else if (bn == "numberp") {
        xa_str_in(k, "i64", "int", "num", "f64")
    } else if (bn == "integerp") {
        xa_str_in(k, "i64", "int", "num")
    } else if (bn == "fixnump") {
        xa_str_in(k, "i64", "int", "num")
    } else if (bn == "f64p") {
        ((k == "f64") || (k == "num"))
    } else if (bn == "symbolp") {
        ((k == "sym") || (k == "bool"))
    } else if (bn == "pairp") {
        ((k == "pair") || (k == "list"))
    } else if ((bn == "vecp") || (bn == "__xa_plain_vec_p")) {
        xa_str_in(k, "vec", "tuple", "struct", "pvec")
    } else {
        xa_gtyp_pred_kind_must_p(bn, k)
    }
}

/// Keeps every union member whose runtime kind (`xa-gtyp-member-kind-st`) can satisfy `bn` (the true-branch partition).
pub fn xa_gtyp_or_filter_may(bn: Val, ms: Val, st0: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        xa_gtyp_or_filter_may(bn, tail(ms), st0, if al_truthy(&(xa_gtyp_pred_kind_may_p(bn, xa_gtyp_member_kind_st(head(ms), st0)))) {
            cons(xa_gtyp_or_refine_mem(bn, head(ms), true), acc)
        } else {
            acc
        })
    }
}

/// Keeps every union member for which `bn` is not guaranteed true (the sound false-branch partition), refining a kept
/// `num` member to the half a failed numeric predicate leaves.
pub fn xa_gtyp_or_filter_keep(bn: Val, ms: Val, st0: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        xa_gtyp_or_filter_keep(bn, tail(ms), st0, if al_truthy(&(xa_gtyp_pred_kind_must_p(bn, xa_gtyp_member_kind_st(head(ms), st0)))) {
            acc
        } else {
            cons(xa_gtyp_or_refine_mem(bn, head(ms), None), acc)
        })
    }
}

/// Narrows a closed-union local through a 1-arg builtin predicate, returning `(t . narrowed)` or `nil` when
/// the branch learns nothing; `isopt` re-adds `"nil"` on the false branch because no such predicate holds for `nil`.
pub fn xa_gtyp_narrow_or_pred(bn: Val, ms: Val, isopt: Val, truth: Val, st0: Val) -> Val {
    if al_truthy(&(truth)) {
        let sel = xa_gtyp_or_filter_may(bn, ms, st0, None);
        if sel.is_none() {
            None
        } else if (tail(sel).is_none() && pairp(head(sel)) && (head(head(sel)) == "tp")) {
            let rk = xa_gtyp_tp_pred_kind(bn);
            cons(true, (if rk.is_none() { head(sel) } else { vec!["tp", nth(1, head(sel)), rk] }))
        } else {
            cons(true, xa_gtyp_mk_or(sel))
        }
    } else {
        let sel = xa_gtyp_or_filter_keep(bn, ms, st0, None);
        if (sel == ms) {
            None
        } else if (sel.is_none() && isopt.is_none()) {
            None
        } else {
            cons(true, xa_gtyp_mk_or((if al_truthy(&(isopt)) { cons("nil", sel) } else { sel })))
        }
    }
}

/// Tests whether a union member is exactly the concrete or generic struct/ADT named `base`.
pub fn xa_gtyp_sp_member_must_p(base: Val, m: Val) -> Val {
    ((m == concat("struct:", base)) || (pairp(m) && ((head(m) == "g") && (nth(1, m) == base))))
}

/// Tests whether a union member could be the struct/ADT named `base`: an exact match (a newtype over `base`
/// included, read through its erased base), an unknown runtime kind, or (for a BOXED struct only) a vector/tuple
/// member whose slot-0 header kind can actually hold `base`'s tag (`xa-mty-vec-sym-p`).
pub fn xa_gtyp_sp_member_may_p(base: Val, m: Val, boxed: Val, subst: Val, st0: Val) -> Val {
    let k = xa_gtyp_member_kind_st(m, st0);
    let rm = xa_mty_nt_rt_member(m, st0);
    al_or(
        xa_gtyp_sp_member_must_p(base, rm),
        || if k.is_none() {
            true
        } else {
            if (!boxed.is_none()) {
                if ((k == "vec") || (k == "tuple")) {
                    {
                        let cx = vec![subst, st0];
                        xa_mty_vec_sym_p(rm, xa_mty_hdr_kind(base, cx), cx)
                    }
                } else {
                    None
                }
            } else {
                None
            }
        }
    )
}

/// Reports whether the struct/ADT named `base` is BOXED (a tagged vector) rather than an unboxed raw
/// all-`i64` / all-`f64` struct; unknown names stay boxed, the conservative answer.
pub fn xa_gtyp_struct_boxed_p(base: Val, st0: Val) -> Val {
    let srec = xa_sb_get_val(concat("struct:", base), st0);
    if (srec.is_none() || numberp(head(srec)).is_none()) {
        true
    } else {
        let isgen = (!((xa_sb_get_val(concat(" ?gstruct:", base), st0)).is_none()));
        let isf64 = (if isgen.is_none() { xa_typ_all_f64_fields_p(tail(srec)) } else { None });
        let isi64 = if isgen.is_none() {
            (if isf64.is_none() { xa_typ_all_i64_fields_p(tail(srec)) } else { None })
        } else {
            None
        };
        (isf64.is_none() && isi64.is_none())
    }
}

/// True-branch partition of a union under a `<Struct>-p` / `<Data>-p` predicate. On an unboxed raw struct, which no
/// plain vector can spoof, an opaque `"__unk__"` member becomes the struct itself: the test proves its value is one,
/// but not that it is a value of a newtype member over the struct, so it must not merge into one.
pub fn xa_gtyp_or_filter_sp_may(base: Val, ms: Val, boxed: Val, subst: Val, st0: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        xa_gtyp_or_filter_sp_may(base, tail(ms), boxed, subst, st0, (if (boxed.is_none() && (head(ms) == "__unk__")) { cons(concat("struct:", base), acc) } else { (if al_truthy(&(xa_gtyp_sp_member_may_p(base, head(ms), boxed, subst, st0))) { cons(head(ms), acc) } else { acc }) }))
    }
}

/// False-branch partition of a union under a `<Struct>-p` / `<Data>-p` predicate.
pub fn xa_gtyp_or_filter_sp_keep(base: Val, ms: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        xa_gtyp_or_filter_sp_keep(base, tail(ms), (if al_truthy(&(xa_gtyp_sp_member_must_p(base, head(ms)))) { acc } else { cons(head(ms), acc) }))
    }
}

/// Narrows a closed-union local through a compiler-generated struct/ADT predicate; `boxed` says whether
/// the struct is a tagged vector, which decides if anonymous vector-shaped members survive the true branch.
pub fn xa_gtyp_narrow_or_sp(base: Val, ms: Val, isopt: Val, truth: Val, boxed: Val, subst: Val, st0: Val) -> Val {
    if al_truthy(&(truth)) {
        let sel = xa_gtyp_or_filter_sp_may(base, ms, boxed, subst, st0, None);
        if sel.is_none() {
            None
        } else {
            cons(true, xa_gtyp_mk_or(sel))
        }
    } else {
        let sel = xa_gtyp_or_filter_sp_keep(base, ms, None);
        if (xa_list_len(sel) == xa_list_len(ms)) {
            None
        } else if (sel.is_none() && isopt.is_none()) {
            None
        } else {
            cons(true, xa_gtyp_mk_or((if al_truthy(&(isopt)) { cons("nil", sel) } else { sel })))
        }
    }
}

/// Narrows a local's generic type under a genuine `<Struct>-p` / `<Data>-p` test, covering nullable, closed-union (a
/// fold's two-sided union included, member by member), and rigid `("tp" a)` / `("tp" a "vec")` locals; `strict`
/// requires an admissible source-level positive narrowing, `boxed` marks a tagged-vector layout (which does not narrow
/// rigid params under `--strict-types` because `<base>-p` is a tag-and-length check), and structs with effect claims
/// (or pids/closures/generics for rigid params) are never narrowed into.
pub fn xa_gtyp_narrow_struct_type(base: Val, cur: Val, truth: Val, strict: Val, boxed: Val, subst: Val, st0: Val) -> Val {
    let isopt = (pairp(cur) && (head(cur) == "?"));
    let inner0 = (if al_truthy(&(isopt)) { nth(1, cur) } else { cur });
    let inner = (if al_truthy(&(xa_gtyp_ea_p(inner0))) { None } else { inner0 });
    if al_truthy(&(xa_gtyp_or_p(inner))) {
        xa_gtyp_narrow_or_sp(base, nth(1, inner), isopt, truth, boxed, subst, st0)
    } else if al_truthy(&(xa_gtyp_ja_p(inner))) {
        if (al_truthy(&(xa_gtyp_nom_claim_p(concat("struct:", base), subst))) ||
            al_truthy(&(xa_gtyp_nom_negclaim_p(concat("struct:", base), subst)))) {
            None
        } else {
            xa_gtyp_narrow_struct_type(base, None, truth, strict, boxed, subst, st0)
        }
    } else if (pairp(inner) && (head(inner) == "u")) {
        let ms = xa_gtyp_u_members(vec![inner], None);
        if al_truthy(&(xa_gtyp_u_unk_member_p(ms))) {
            None
        } else {
            xa_gtyp_narrow_or_sp(base, ms, isopt, truth, boxed, subst, st0)
        }
    } else if al_truthy(&(truth)) {
        if al_truthy(&(xa_gtyp_sp_member_must_p(base, inner))) {
            cons(true, inner)
        } else if (pairp(inner) && (head(inner) == "tp")) {
            let rk = xa_gtyp_tp_ref_kind(inner);
            let sstr = concat("struct:", base);
            if (rk == sstr) {
                cons(true, inner)
            } else if ((rk.is_none() || (rk == "vec")) &&
                (xa_gtyp_nom_claim_p(sstr, subst)).is_none() &&
                (strict.is_none() ||
                    ((boxed.is_none() || xa_gtyp_subst_strict_p(subst).is_none()) &&
                        al_truthy(&(xa_gtyp_struct_tp_narrow_ok_p(base, st0, subst)))))) {
                cons(true, vec!["tp", nth(1, inner), sstr])
            } else {
                None
            }
        } else if (al_truthy(&(xa_gtyp_nom_claim_p(concat("struct:", base), subst))) ||
            al_truthy(&(xa_gtyp_nom_negclaim_p(concat("struct:", base), subst)))) {
            None
        } else if (al_truthy(&(boxed)) &&
            (!strict.is_none()) &&
            al_truthy(&(xa_gtyp_subst_strict_p(subst))) &&
            (!(inner == "__err__"))) {
            None
        } else if (strict.is_none() ||
            inner.is_none() ||
            (boxed.is_none() && (inner == "__unk__")) ||
            (inner == "vec") ||
            (inner == "__err__") ||
            (pairp(inner) && ((head(inner) == "uv") || (head(inner) == "u")))) {
            cons(true, concat("struct:", base))
        } else {
            None
        }
    } else if (al_truthy(&(isopt)) && al_truthy(&(xa_gtyp_sp_member_must_p(base, inner)))) {
        cons(true, "nil")
    } else {
        None
    }
}

/// Reports whether `inner` is unknown (`any`/`__unk__`/`uv`/`u`/`__err__`) or already equal to `target` for safe positive narrowing.
pub fn xa_gtyp_narrow_scalar_ok_p(inner: Val, target: Val) -> Val {
    (
        inner.is_none() ||
        (
            (inner == target) ||
            (
                (inner == "__err__") ||
                ((inner == "__unk__") || (pairp(inner) && ((head(inner) == "uv") || (head(inner) == "u"))))
            )
        )
    )
}

/// Tests whether 1-arg builtin predicate `bn` is exactly the kind test of a length-indexed vector term, so
/// narrowing keeps the length index instead of collapsing to the unindexed kind.
pub fn xa_gtyp_vn_pred_match_p(bn: Val, inner: Val) -> Val {
    if al_truthy(&(xa_gtyp_vn_p(inner))) {
        ((bn == concat(nth(1, inner), "p")) || ((nth(1, inner) == "vec") && (bn == "__xa_plain_vec_p")))
    } else {
        None
    }
}

/// Names the 1-argument builtins `xa-gtyp-narrow-pred-type` actually narrows on. Every other builtin
/// (`len`, `f64-vec-len`, `vec-len`, ...) only reads its argument, so a truthy result says nothing about
/// the argument's type and must never narrow it (least of all to the bottom type `"__err__"`).
pub fn xa_gtyp_narrow_pred_bn_p(bn: Val) -> Val {
    if (bn == "strbufp") {
        true
    } else {
        al_or(
            xa_str_in(bn, "stringp", "f64p", "numberp", "integerp", "fixnump", "symbolp", "slicep", "pidp"),
            || al_or(
                xa_str_in(bn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp"),
                || al_or(
                    xa_str_in(bn, "pvecp", "mapp", "pairp", "functionp", "futurep"),
                    || xa_str_in(bn, "vecp", "__xa_plain_vec_p")
                )
            )
        )
    }
}

/// Members of the two-sided union `("u" a b)` a fold builds (`map-fold`, `pfold`), nested two-sided and closed unions
/// flattened in order.
pub fn xa_gtyp_u_members(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        reverse(acc)
    } else if (pairp(head(stk)) && (head(head(stk)) == "u")) {
        xa_gtyp_u_members(cons(nth(1, head(stk)), cons(nth(2, head(stk)), tail(stk))), acc)
    } else if al_truthy(&(xa_gtyp_or_p(head(stk)))) {
        xa_gtyp_u_members(xa_rev_prepend(reverse(nth(1, head(stk))), tail(stk)), acc)
    } else {
        xa_gtyp_u_members(tail(stk), cons(head(stk), acc))
    }
}

/// True when a member list holds an unknown member (`any`), which would absorb a narrowed union into `any`.
pub fn xa_gtyp_u_unk_member_p(ms: Val) -> Val {
    if ms.is_none() {
        None
    } else if head(ms).is_none() {
        true
    } else {
        xa_gtyp_u_unk_member_p(tail(ms))
    }
}

/// Narrows a fold's two-sided union `u` through 1-arg builtin predicate `bn` member by member, as a closed union narrows
/// (`xa-gtyp-narrow-or-pred`): a held `functionp` keeps `(fn (Port) i64)` rather than the bare `fn` that accepts every
/// argument, and a held test no member can pass leaves the branch dead (bottom). A union with an unknown member stays
/// as it is, so every use still checks it member by member.
pub fn xa_gtyp_narrow_u_pred(bn: Val, u: Val, isopt: Val, truth: Val, st0: Val) -> Val {
    let ms = xa_gtyp_u_members(vec![u], None);
    if al_truthy(&(xa_gtyp_u_unk_member_p(ms))) {
        None
    } else if (al_truthy(&(truth)) && (xa_gtyp_or_filter_may(bn, ms, st0, None)).is_none()) {
        cons(true, "__err__")
    } else {
        xa_gtyp_narrow_or_pred(bn, ms, isopt, truth, st0)
    }
}

/// Narrows a nominal newtype local `inner` (`"nt:<n>:<rk>"` or a generic newtype term) through 1-arg builtin predicate
/// `bn` by the runtime kind of its erased base (`xa-gtyp-member-kind-st`), as a closed union narrows a newtype member: a
/// held test keeps the newtype, its identity and the obligations its base owes, unless no base value can pass the test,
/// which leaves the branch dead (bottom); a failed test on `(? N)` leaves `nil` only when every base value passes it.
pub fn xa_gtyp_narrow_nt_pred(bn: Val, inner: Val, isopt: Val, truth: Val, st0: Val) -> Val {
    let k = xa_gtyp_member_kind_st(inner, st0);
    if al_truthy(&(truth)) {
        cons(true, (if al_truthy(&(xa_gtyp_pred_kind_may_p(bn, k))) { inner } else { "__err__" }))
    } else if (al_truthy(&(isopt)) && al_truthy(&(xa_gtyp_pred_kind_must_p(bn, k)))) {
        cons(true, "nil")
    } else {
        None
    }
}

/// Narrows a local variable's type `cur` when a 1-arg builtin predicate `bn` holds (`truth=t`) or fails (`truth=nil` on `(? T)`
/// or a closed union), refining rigid `("tp" a)` to `("tp" a kind)` under non-`pid` positive predicates (through a nullable
/// `(? ("tp" a))` too) while keeping `pidp` closed against `(pid M)` erasure. A fold's two-sided union is filtered
/// member by member and a newtype is read through its erased base (`xa-gtyp-narrow-u-pred`, `xa-gtyp-narrow-nt-pred`),
/// never traded for the predicate's bare kind. A non-predicate builtin narrows nothing.
pub fn xa_gtyp_narrow_pred_type(bn: Val, cur: Val, truth: Val, st0: Val) -> Val {
    let isopt = (pairp(cur) && (head(cur) == "?"));
    let inner0 = (if al_truthy(&(isopt)) { nth(1, cur) } else { cur });
    let inner = (if al_truthy(&(xa_gtyp_ea_p(inner0))) { None } else { inner0 });
    if xa_gtyp_narrow_pred_bn_p(bn).is_none() {
        None
    } else if al_truthy(&(xa_gtyp_or_p(inner))) {
        xa_gtyp_narrow_or_pred(bn, nth(1, inner), isopt, truth, st0)
    } else if al_truthy(&(xa_gtyp_ja_p(inner))) {
        xa_gtyp_narrow_ja_pred(bn, inner, isopt, truth, st0)
    } else if (pairp(inner) && (head(inner) == "u")) {
        xa_gtyp_narrow_u_pred(bn, inner, isopt, truth, st0)
    } else if al_truthy(&(xa_mty_nt_member_p(inner, st0))) {
        xa_gtyp_narrow_nt_pred(bn, inner, isopt, truth, st0)
    } else if (pairp(inner) && (head(inner) == "tp")) {
        let rk = (if al_truthy(&(truth)) { xa_gtyp_tp_pred_kind(bn) } else { None });
        if (!rk.is_none()) {
            cons(true, vec!["tp", nth(1, inner), rk])
        } else {
            None
        }
    } else if truth.is_none() {
        if (al_truthy(&(isopt)) &&
            (((bn == "stringp") && (inner == "str")) ||
                ((bn == "f64p") && (inner == "f64")) ||
                ((bn == "numberp") && al_truthy(&(xa_str_in(inner, "i64", "i64b", "int")))) ||
                ((bn == "integerp") && al_truthy(&(xa_str_in(inner, "i64", "i64b", "int")))) ||
                ((bn == "symbolp") && ((inner == "sym") || al_truthy(&(xa_sym_lit_p(inner))))) ||
                ((bn == "slicep") && (inner == "slice")) ||
                ((bn == "strbufp") && (inner == "strbuf")) ||
                ((bn == "ext-bytes-p") && (inner == "ext-bytes")) ||
                ((bn == "mut-bytes-p") && (inner == "mut-bytes")) ||
                ((bn == "pidp") &&
                    ((inner == "pid") || (pairp(inner) && (head(inner) == "g") && (nth(1, inner) == "pid")))) ||
                al_truthy(&(xa_gtyp_vn_pred_match_p(bn, inner))) ||
                ((bn == "i64-vecp") && (inner == "i64-vec")) ||
                ((bn == "f64-vecp") && (inner == "f64-vec")) ||
                ((bn == "f32-vecp") && (inner == "f32-vec")) ||
                ((bn == "i32-vecp") && (inner == "i32-vec")) ||
                ((bn == "u8-vecp") && (inner == "u8-vec")) ||
                ((bn == "pvecp") &&
                    ((inner == "pvec") || (pairp(inner) && (head(inner) == "g") && (nth(1, inner) == "pvec")))) ||
                ((bn == "mapp") &&
                    ((inner == "map") ||
                        al_truthy(&(xa_gtrec_term_p(inner))) ||
                        (pairp(inner) && ((head(inner) == "g") || (head(inner) == "m")) && (nth(1, inner) == "map")))) ||
                ((bn == "pairp") &&
                    ((inner == "pair") || (pairp(inner) && (head(inner) == "g") && (nth(1, inner) == "pair")))) ||
                ((bn == "functionp") && ((inner == "fn") || (pairp(inner) && (head(inner) == "fn")))) ||
                ((bn == "futurep") &&
                    ((inner == "future") || (pairp(inner) && (head(inner) == "g") && (nth(1, inner) == "future")))) ||
                ((bn == "vecp") &&
                    ((inner == "vec") ||
                        (stringp(inner) && al_truthy(&(xa_typ_is_struct_p(inner)))) ||
                        (pairp(inner) && (head(inner) == "h") && (nth(1, inner) == "vec")) ||
                        (pairp(inner) &&
                            (head(inner) == "g") &&
                            (!(al_truthy(&(xa_gtrec_name_p(nth(1, inner)))))) &&
                            (!(al_truthy(&(xa_str_in(nth(1, inner), "list", "pair", "map", "pvec", "future", "pid")))))))))) {
            cons(true, "nil")
        } else {
            None
        }
    } else if al_truthy(&(xa_gtyp_vn_p(inner))) {
        if al_truthy(&(xa_gtyp_vn_pred_match_p(bn, inner))) {
            cons(true, inner)
        } else {
            cons(true, "__err__")
        }
    } else if (bn == "stringp") {
        if al_truthy(&(xa_gtyp_narrow_scalar_ok_p(inner, "str"))) {
            cons(true, "str")
        } else {
            cons(true, "__err__")
        }
    } else if (bn == "f64p") {
        if ((inner == "num") || al_truthy(&(xa_gtyp_narrow_scalar_ok_p(inner, "f64")))) {
            cons(true, "f64")
        } else {
            cons(true, "__err__")
        }
    } else if (bn == "numberp") {
        if al_truthy(&(xa_str_in(inner, "i64", "i64b", "int", "num", "f64"))) {
            cons(true, inner)
        } else if (inner == "__unk__") {
            cons(true, "int")
        } else {
            None
        }
    } else if (bn == "integerp") {
        if (inner == "i64") {
            cons(true, "i64")
        } else if al_truthy(&(xa_str_in(inner, "i64b", "int", "num"))) {
            cons(true, "int")
        } else if al_truthy(&(xa_gtyp_narrow_scalar_ok_p(inner, "int"))) {
            cons(true, "int")
        } else {
            cons(true, "__err__")
        }
    } else if (bn == "fixnump") {
        if (al_truthy(&(xa_str_in(inner, "i64", "i64b", "int", "num"))) ||
            al_truthy(&(xa_gtyp_narrow_scalar_ok_p(inner, "i64")))) {
            cons(true, "i64")
        } else {
            cons(true, "__err__")
        }
    } else if (bn == "symbolp") {
        if ((inner == "bool") || (inner == "nil")) {
            None
        } else if al_truthy(&(xa_sym_lit_p(inner))) {
            cons(true, inner)
        } else if al_truthy(&(xa_gtyp_narrow_scalar_ok_p(inner, "sym"))) {
            cons(true, "sym")
        } else {
            cons(true, "__err__")
        }
    } else if (bn == "slicep") {
        if al_truthy(&(xa_gtyp_narrow_scalar_ok_p(inner, "slice"))) {
            cons(true, "slice")
        } else {
            cons(true, "__err__")
        }
    } else if (bn == "strbufp") {
        if al_truthy(&(xa_gtyp_narrow_scalar_ok_p(inner, "strbuf"))) {
            cons(true, "strbuf")
        } else {
            cons(true, "__err__")
        }
    } else if (bn == "ext-bytes-p") {
        if al_truthy(&(xa_gtyp_narrow_scalar_ok_p(inner, "ext-bytes"))) {
            cons(true, "ext-bytes")
        } else {
            cons(true, "__err__")
        }
    } else if (bn == "mut-bytes-p") {
        if al_truthy(&(xa_gtyp_narrow_scalar_ok_p(inner, "mut-bytes"))) {
            cons(true, "mut-bytes")
        } else {
            cons(true, "__err__")
        }
    } else if (bn == "pidp") {
        if (inner == "__unk__") {
            cons(true, "__unk__")
        } else if (pairp(inner) && (head(inner) == "g") && (nth(1, inner) == "pid")) {
            cons(true, inner)
        } else if al_truthy(&(xa_gtyp_narrow_scalar_ok_p(inner, "pid"))) {
            cons(true, "pid")
        } else {
            cons(true, "__err__")
        }
    } else if (bn == "i64-vecp") {
        if al_truthy(&(xa_gtyp_narrow_scalar_ok_p(inner, "i64-vec"))) {
            cons(true, "i64-vec")
        } else {
            cons(true, "__err__")
        }
    } else if (bn == "f64-vecp") {
        if al_truthy(&(xa_gtyp_narrow_scalar_ok_p(inner, "f64-vec"))) {
            cons(true, "f64-vec")
        } else {
            cons(true, "__err__")
        }
    } else if (bn == "f32-vecp") {
        if al_truthy(&(xa_gtyp_narrow_scalar_ok_p(inner, "f32-vec"))) {
            cons(true, "f32-vec")
        } else {
            cons(true, "__err__")
        }
    } else if (bn == "i32-vecp") {
        if al_truthy(&(xa_gtyp_narrow_scalar_ok_p(inner, "i32-vec"))) {
            cons(true, "i32-vec")
        } else {
            cons(true, "__err__")
        }
    } else if (bn == "u8-vecp") {
        if al_truthy(&(xa_gtyp_narrow_scalar_ok_p(inner, "u8-vec"))) {
            cons(true, "u8-vec")
        } else {
            cons(true, "__err__")
        }
    } else if (bn == "pvecp") {
        if (inner == "__unk__") {
            cons(true, vec!["g", "pvec", vec!["__unk__"]])
        } else if ((inner == "pvec") || (pairp(inner) && (head(inner) == "g") && (nth(1, inner) == "pvec"))) {
            cons(true, inner)
        } else if inner0.is_none() {
            None
        } else {
            cons(true, "pvec")
        }
    } else if (bn == "mapp") {
        if (inner == "__unk__") {
            cons(true, vec!["g", "map", vec!["__unk__", "__unk__"]])
        } else if ((inner == "map") ||
            al_truthy(&(xa_gtrec_term_p(inner))) ||
            (pairp(inner) && ((head(inner) == "g") || (head(inner) == "m")) && (nth(1, inner) == "map"))) {
            cons(true, inner)
        } else if inner0.is_none() {
            None
        } else {
            cons(true, "map")
        }
    } else if (bn == "pairp") {
        if (inner == "__unk__") {
            cons(true, vec!["g", "pair", vec!["__unk__", "__unk__"]])
        } else if ((inner == "pair") ||
            (inner == "list") ||
            (pairp(inner) &&
                ((head(inner) == "g") || (head(inner) == "h")) &&
                ((nth(1, inner) == "pair") || (nth(1, inner) == "list")))) {
            cons(true, inner)
        } else if inner0.is_none() {
            None
        } else {
            cons(true, "pair")
        }
    } else if (bn == "functionp") {
        if (inner == "__unk__") {
            cons(true, "__unk__")
        } else if ((inner == "fn") || (pairp(inner) && (head(inner) == "fn"))) {
            cons(true, inner)
        } else if inner0.is_none() {
            None
        } else {
            cons(true, "fn")
        }
    } else if (bn == "futurep") {
        if (inner == "__unk__") {
            cons(true, vec!["g", "future", vec!["__unk__"]])
        } else if ((inner == "future") || (pairp(inner) && (head(inner) == "g") && (nth(1, inner) == "future"))) {
            cons(true, inner)
        } else if inner0.is_none() {
            None
        } else {
            cons(true, "future")
        }
    } else if ((bn == "vecp") || (bn == "__xa_plain_vec_p")) {
        if (inner == "__unk__") {
            cons(true, vec!["g", "vec", vec!["__unk__"]])
        } else if ((inner == "vec") ||
            (inner == "pvec") ||
            (stringp(inner) && al_truthy(&(xa_typ_is_struct_p(inner)))) ||
            (pairp(inner) && (head(inner) == "h") && (nth(1, inner) == "vec")) ||
            (pairp(inner) &&
                (head(inner) == "g") &&
                (!(al_truthy(&(xa_gtrec_name_p(nth(1, inner)))))) &&
                (!(al_truthy(&(xa_str_in(nth(1, inner), "list", "pair", "map", "future", "pid"))))))) {
            cons(true, inner)
        } else if inner0.is_none() {
            None
        } else {
            cons(true, "vec")
        }
    } else {
        None
    }
}

/// Verifies that top-level `<base>-p` is the unmodified compiler-generated struct or ADT predicate (not a user redef).
pub fn xa_gtyp_gen_pred_p(rhn: Val, base: Val, funs: Val, st0: Val) -> Val {
    let frec = xa_sb_get_val(rhn, funs);
    if (frec.is_none() ||
        (!(nth(1, frec) == 1)) ||
        (pairp(nth(3, frec))).is_none() ||
        (!((tail(nth(3, frec))).is_none()))) {
        None
    } else {
        let b0 = head(nth(3, frec));
        let srec = xa_sb_get_val(concat("struct:", base), st0);
        if ((!srec.is_none()) && numberp(head(srec)) && (head(srec) >= 0)) {
            let nf = head(srec);
            let tag = string_to_symbol(concat("__struct_", base));
            let isgen = (!((xa_sb_get_val(concat(" ?gstruct:", base), st0)).is_none()));
            let isf64 = (if isgen.is_none() { xa_typ_all_f64_fields_p(tail(srec)) } else { None });
            let isi64 = if isgen.is_none() {
                (if isf64.is_none() { xa_typ_all_i64_fields_p(tail(srec)) } else { None })
            } else {
                None
            };
            if al_truthy(&(isf64)) {
                (b0 == vec![sym("__xa_raw_f64_struct_p"), sym("v"), nf, vec![sym("quote"), tag]])
            } else if al_truthy(&(isi64)) {
                (b0 == vec![sym("__xa_raw_i64_struct_p"), sym("v"), nf, vec![sym("quote"), tag]])
            } else {
                if pairp(b0) {
                    if (head(b0) == sym("and")) {
                        if (xa_list_len(tail(b0)) == 2) {
                            {
                                let p1 = nth(1, b0);
                                let p2 = nth(2, b0);
                                if pairp(p1) {
                                    if symbolp(head(p1)) {
                                        if (xa_list_len(tail(p1)) == 1) {
                                            if (nth(1, p1) == sym("v")) {
                                                if ((head(p1).to_string() == "__xa_plain_vec_p") || (xa_bi_name(head(p1).to_string()) == "vecp")) {
                                                    if pairp(p2) {
                                                        if (head(p2) == sym("and")) {
                                                            if (xa_list_len(tail(p2)) == 2) {
                                                                {
                                                                    let p2a = nth(1, p2);
                                                                    let p2b = nth(2, p2);
                                                                    (
                                                                        pairp(p2a) &&
                                                                        (
                                                                            symbolp(head(p2a)) &&
                                                                            (
                                                                                (xa_bi_name(head(p2a).to_string()) == "fx=") &&
                                                                                (
                                                                                    (xa_list_len(tail(p2a)) == 2) &&
                                                                                    (
                                                                                        (nth(2, p2a) == (nf + 1)) &&
                                                                                        (
                                                                                            pairp(nth(1, p2a)) &&
                                                                                            (
                                                                                                symbolp(head(nth(1, p2a))) &&
                                                                                                (
                                                                                                    (xa_bi_name((head(nth(1, p2a))).to_string()) == "vec-len") &&
                                                                                                    (
                                                                                                        (xa_list_len(tail(nth(1, p2a))) == 1) &&
                                                                                                        (
                                                                                                            (nth(1, nth(1, p2a)) == sym("v")) &&
                                                                                                            (
                                                                                                                pairp(p2b) &&
                                                                                                                (
                                                                                                                    symbolp(head(p2b)) &&
                                                                                                                    (
                                                                                                                        (xa_bi_name(head(p2b).to_string()) == "eq") &&
                                                                                                                        (
                                                                                                                            (xa_list_len(tail(p2b)) == 2) &&
                                                                                                                            (
                                                                                                                                (nth(2, p2b) == vec![sym("quote"), tag]) &&
                                                                                                                                (
                                                                                                                                    pairp(nth(1, p2b)) &&
                                                                                                                                    (
                                                                                                                                        symbolp(head(nth(1, p2b))) &&
                                                                                                                                        (
                                                                                                                                            (xa_bi_name((head(nth(1, p2b))).to_string()) == "vec-ref") &&
                                                                                                                                            (
                                                                                                                                                (xa_list_len(tail(nth(1, p2b))) == 2) &&
                                                                                                                                                ((nth(1, nth(1, p2b)) == sym("v")) && (nth(2, nth(1, p2b)) == 0))
                                                                                                                                            )
                                                                                                                                        )
                                                                                                                                    )
                                                                                                                                )
                                                                                                                            )
                                                                                                                        )
                                                                                                                    )
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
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
                    } else {
                        None
                    }
                } else {
                    None
                }
            }
        } else if ((!srec.is_none()) && numberp(head(srec)) && (head(srec) == -1) && pairp(tail(srec))) {
            let drec = tail(srec);
            let dbase = head(drec);
            let dhi = (dbase + xa_list_len(nth(1, drec)));
            (b0 == vec![
                sym("if"),
                vec![sym("vecp"), sym("x")],
                vec![
                    sym("if"),
                    vec![sym(">="), vec![sym("vec-len"), sym("x")], 1],
                    vec![
                        sym("let"),
                        vec![vec![sym("__dt"), vec![sym("vec-ref"), sym("x"), 0]]],
                        vec![
                            sym("if"),
                            vec![sym("numberp"), sym("__dt")],
                            vec![sym("if"), vec![sym(">="), sym("__dt"), dbase], vec![sym("<"), sym("__dt"), dhi], None],
                            None
                        ]
                    ],
                    None
                ],
                None
            ])
        } else {
            None
        }
    }
}

/// Pushes every condition in `xs` paired with polarity `truth` onto narrowing worklist `stk`.
pub fn xa_gtyp_narrow_push(xs: Val, truth: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else {
        xa_gtyp_narrow_push(tail(xs), truth, cons(cons(head(xs), truth), stk))
    }
}

/// Polarity-aware flow-sensitive type narrowing for `if`, `cond`, `and`, `or` handling nullable vars,
/// `(null x)`, `(not c)`, builtin type predicates, genuine `<struct>-p`/`<data>-p` predicates, and ADT tags.
pub fn xa_gtyp_narrow_env_loop(stk: Val, env: Val, state: Val, dyn_: Val) -> Val {
    if stk.is_none() {
        env
    } else {
        let it = head(stk);
        let c = head(it);
        let truth = tail(it);
        let rem = tail(stk);
        let mset = state[4];
        if (symbolp(c) && (!c.is_none())) {
            let vnm = c.to_string();
            let hit = (if al_truthy(&(xa_sb_has_p(vnm, mset))) { None } else { xa_avl_get(vnm, head(env)) });
            if hit.is_none() {
                xa_gtyp_narrow_env_loop(rem, env, state, dyn_)
            } else {
                let cur = xa_gtyp_deref(tail(hit), head(dyn_));
                if (pairp(cur) && (head(cur) == "?")) {
                    xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, (if al_truthy(&(truth)) { nth(1, cur) } else { "nil" }), env), state, dyn_)
                } else {
                    xa_gtyp_narrow_env_loop(rem, env, state, dyn_)
                }
            }
        } else if (!(pairp(c) && symbolp(head(c)))) {
            xa_gtyp_narrow_env_loop(rem, env, state, dyn_)
        } else {
            let hd = head(c);
            let args = tail(c);
            let __xar_case_k = hd;
            if __xar_case_k == sym("and") {
                if al_truthy(&(truth)) {
                    xa_gtyp_narrow_env_loop(xa_gtyp_narrow_push(reverse(args), true, rem), env, state, dyn_)
                } else {
                    xa_gtyp_narrow_env_loop(rem, env, state, dyn_)
                }
            } else if __xar_case_k == sym("or") {
                if truth.is_none() {
                    xa_gtyp_narrow_env_loop(xa_gtyp_narrow_push(reverse(args), None, rem), env, state, dyn_)
                } else if (pairp(args) && tail(args).is_none()) {
                    xa_gtyp_narrow_env_loop(cons(cons(head(args), true), rem), env, state, dyn_)
                } else {
                    xa_gtyp_narrow_env_loop(rem, env, state, dyn_)
                }
            } else if __xar_case_k == sym("not") {
                if (al_truthy(&(xa_gtyp_unshadowed_bi_p("not", env, state))) &&
                    pairp(args) &&
                    tail(args).is_none()) {
                    xa_gtyp_narrow_env_loop(cons(cons(head(args), (!al_truthy(&(truth)))), rem), env, state, dyn_)
                } else {
                    xa_gtyp_narrow_env_loop(rem, env, state, dyn_)
                }
            } else if __xar_case_k == sym("null") {
                if (al_truthy(&(xa_gtyp_unshadowed_bi_p("null", env, state))) &&
                    pairp(args) &&
                    tail(args).is_none() &&
                    symbolp(head(args)) &&
                    (!head(args).is_none())) {
                    let vnm = head(args).to_string();
                    let hit = (if al_truthy(&(xa_sb_has_p(vnm, mset))) { None } else { xa_avl_get(vnm, head(env)) });
                    if hit.is_none() {
                        xa_gtyp_narrow_env_loop(rem, env, state, dyn_)
                    } else {
                        let cur = xa_gtyp_deref(tail(hit), head(dyn_));
                        if (al_truthy(&(truth)) &&
                            (cur.is_none() ||
                                (cur == "nil") ||
                                (cur == "bool") ||
                                (cur == "__err__") ||
                                (pairp(cur) && ((head(cur) == "?") || (head(cur) == "uv") || (head(cur) == "u"))))) {
                            xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, "nil", env), state, dyn_)
                        } else if (al_truthy(&(truth)) && pairp(cur) && (head(cur) == "tp")) {
                            xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, vec!["tp", nth(1, cur), "nil"], env), state, dyn_)
                        } else if (truth.is_none() && pairp(cur) && (head(cur) == "?")) {
                            xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, nth(1, cur), env), state, dyn_)
                        } else {
                            xa_gtyp_narrow_env_loop(rem, env, state, dyn_)
                        }
                    }
                } else {
                    xa_gtyp_narrow_env_loop(rem, env, state, dyn_)
                }
            } else {
                let rhn = hd.to_string();
                let bn = xa_bi_name(rhn);
                if ((bn == "not") &&
                    al_truthy(&(xa_gtyp_unshadowed_bi_p(rhn, env, state))) &&
                    pairp(args) &&
                    tail(args).is_none()) {
                    xa_gtyp_narrow_env_loop(cons(cons(head(args), (!al_truthy(&(truth)))), rem), env, state, dyn_)
                } else if ((bn == "null") &&
                    al_truthy(&(xa_gtyp_unshadowed_bi_p(rhn, env, state))) &&
                    pairp(args) &&
                    tail(args).is_none() &&
                    symbolp(head(args)) &&
                    (!head(args).is_none())) {
                    let vnm = head(args).to_string();
                    let hit = (if al_truthy(&(xa_sb_has_p(vnm, mset))) { None } else { xa_avl_get(vnm, head(env)) });
                    if hit.is_none() {
                        xa_gtyp_narrow_env_loop(rem, env, state, dyn_)
                    } else {
                        let cur = xa_gtyp_deref(tail(hit), head(dyn_));
                        if (al_truthy(&(truth)) &&
                            (cur.is_none() ||
                                (cur == "nil") ||
                                (cur == "bool") ||
                                (cur == "__err__") ||
                                (pairp(cur) && ((head(cur) == "?") || (head(cur) == "uv") || (head(cur) == "u"))))) {
                            xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, "nil", env), state, dyn_)
                        } else if (al_truthy(&(truth)) && pairp(cur) && (head(cur) == "tp")) {
                            xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, vec!["tp", nth(1, cur), "nil"], env), state, dyn_)
                        } else if (truth.is_none() && pairp(cur) && (head(cur) == "?")) {
                            xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, nth(1, cur), env), state, dyn_)
                        } else {
                            xa_gtyp_narrow_env_loop(rem, env, state, dyn_)
                        }
                    }
                } else if (pairp(args) && tail(args).is_none() && symbolp(head(args)) && (!head(args).is_none())) {
                    let vnm = head(args).to_string();
                    let hit = (if al_truthy(&(xa_sb_has_p(vnm, mset))) { None } else { xa_avl_get(vnm, head(env)) });
                    if hit.is_none() {
                        xa_gtyp_narrow_env_loop(rem, env, state, dyn_)
                    } else {
                        let cur = xa_gtyp_deref_raw(tail(hit), head(dyn_));
                        let is_std_pvecp = (
                            (rhn == "pvecp") &&
                            (
                                (xa_avl_get("pvecp", head(env))).is_none() &&
                                (state[13].is_none() || (xa_sb_get_val(" ?user_std:pvecp", state[3])).is_none())
                            )
                        );
                        let bi_res = if (al_truthy(&(xa_gtyp_unshadowed_bi_p(rhn, env, state))) || al_truthy(&(is_std_pvecp))) {
                            xa_gtyp_narrow_pred_num(bn, cur, truth, state[3])
                        } else {
                            None
                        };
                        if (!bi_res.is_none()) {
                            xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, tail(bi_res), env), state, dyn_)
                        } else {
                            let rlen = rhn.len();
                            if (al_truthy(&(state[14])) &&
                                (rlen > 2) &&
                                (al_at(rhn, al_wrap((rlen - 2))) == 45) &&
                                ((al_at(rhn, al_wrap((rlen - 1))) == 112) || (al_at(rhn, al_wrap((rlen - 1))) == 80)) &&
                                (xa_avl_get(rhn, head(env))).is_none()) {
                                let low = string_downcase(rhn);
                                let st0 = state[3];
                                let base = (&low[0..al_wrap((rlen - 2))] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                                if ((al_truthy(&(xa_sb_has_p(concat("struct:", base), st0))) ||
                                        al_truthy(&(xa_sb_has_p(concat("data:", base), st0)))) &&
                                    al_truthy(&(xa_gtyp_gen_pred_p(rhn, base, state[1], st0)))) {
                                    let sres = xa_gtyp_narrow_struct_type(base, cur, truth, true, xa_gtyp_struct_boxed_p(base, st0), head(dyn_), st0);
                                    if sres.is_none() {
                                        xa_gtyp_narrow_env_loop(rem, env, state, dyn_)
                                    } else {
                                        xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, tail(sres), env), state, dyn_)
                                    }
                                } else {
                                    xa_gtyp_narrow_env_loop(rem, env, state, dyn_)
                                }
                            } else {
                                xa_gtyp_narrow_env_loop(rem, env, state, dyn_)
                            }
                        }
                    }
                } else if (al_truthy(&(truth)) &&
                    al_truthy(&(xa_str_in(bn, "has", "map-has"))) &&
                    al_truthy(&(xa_gtyp_unshadowed_bi_p(rhn, env, state))) &&
                    pairp(args) &&
                    pairp(tail(args)) &&
                    tail(tail(args)).is_none() &&
                    symbolp(head(args)) &&
                    (!head(args).is_none()) &&
                    al_truthy(&(xa_rec_kw_lit_p(nth(1, args)))) &&
                    (xa_sb_has_p(head(args).to_string(), mset)).is_none()) {
                    xa_gtyp_narrow_env_loop(rem, xa_gtrec_narrow_has_env(head(args).to_string(), (nth(1, nth(1, args))).to_string(), env, dyn_), state, dyn_)
                } else if (al_truthy(&(xa_str_in(bn, "eq", "equal"))) &&
                    al_truthy(&(xa_gtyp_unshadowed_bi_p(rhn, env, state))) &&
                    pairp(args) &&
                    pairp(tail(args)) &&
                    tail(tail(args)).is_none() &&
                    (!((xa_sym_eq_test_pair(args, state[4])).is_none()))) {
                    xa_gtyp_narrow_env_loop(rem, xa_sym_narrow_eq_env(args, env, state, dyn_, truth), state, dyn_)
                } else if ((rhn == "__xa_raw_f64_struct_p") || (rhn == "__xa_raw_i64_struct_p")) {
                    let spr = xa_struct_match_test_pair(c);
                    if (spr.is_none() || al_truthy(&(xa_sb_has_p(head(spr), mset)))) {
                        xa_gtyp_narrow_env_loop(rem, env, state, dyn_)
                    } else {
                        let vnm = head(spr);
                        let base = tail(spr);
                        let hit = xa_avl_get(vnm, head(env));
                        if hit.is_none() {
                            xa_gtyp_narrow_env_loop(rem, env, state, dyn_)
                        } else {
                            let cur = xa_gtyp_deref_raw(tail(hit), head(dyn_));
                            let sres = xa_gtyp_narrow_struct_type(base, cur, truth, None, None, head(dyn_), state[3]);
                            if sres.is_none() {
                                xa_gtyp_narrow_env_loop(rem, env, state, dyn_)
                            } else {
                                xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, tail(sres), env), state, dyn_)
                            }
                        }
                    }
                } else if (al_truthy(&(truth)) && (al_truthy(&(state[14])) || (bn == "eq"))) {
                    let pr = (if al_truthy(&(state[14])) { xa_gtyp_tag_eq_pair(c, env, state) } else { None });
                    if (!pr.is_none()) {
                        xa_gtyp_narrow_env_loop(rem, xa_gtyp_refine_adt_var(head(pr), tail(pr), env, state, dyn_), state, dyn_)
                    } else {
                        xa_gtyp_narrow_env_loop(rem, xa_gtyp_narrow_struct_tag_env(c, mset, env, state, dyn_), state, dyn_)
                    }
                } else {
                    xa_gtyp_narrow_env_loop(rem, env, state, dyn_)
                }
            }
        }
    }
}

/// Entry point refining `env` along the truthy branch of `condexpr`.
pub fn xa_gtyp_if_then_env(condexpr: Val, env: Val, state: Val, dyn_: Val) -> Val {
    xa_gtyp_narrow_env_loop(vec![cons(condexpr, true)], env, state, dyn_)
}

/// Entry point refining `env` along the falsy branch of `condexpr` (else-branch of `if`, subsequent `cond` arms, later `or` operands).
pub fn xa_gtyp_if_else_env(condexpr: Val, env: Val, state: Val, dyn_: Val) -> Val {
    xa_gtyp_narrow_env_loop(vec![cons(condexpr, None)], env, state, dyn_)
}

/// Refines a generic or concrete ADT scrutinee's per-field types inside a `case` arm (supporting unshadowed
/// `(vec-ref v 0)` and `match`-generated `(if _ (__xa_b_vec-ref v 0) -1)` scrutinees with non-negative tag).
pub fn xa_gtyp_case_arm_env(scrut: Val, cl: Val, env: Val, state: Val, dyn_: Val) -> Val {
    if (pairp(head(cl)) && tail(head(cl)).is_none() && numberp(head(head(cl)))) {
        let tagk = head(head(cl));
        let is_if = (
            pairp(scrut) &&
            (symbolp(head(scrut)) && ((head(scrut).to_string() == "if") && (xa_list_len(tail(scrut)) == 3)))
        );
        let s0 = if al_truthy(&(is_if)) {
            (if ((tagk >= 0) && (nth(3, scrut) == -1)) { nth(2, scrut) } else { None })
        } else {
            scrut
        };
        let rhn = (if (pairp(s0) && symbolp(head(s0))) { head(s0).to_string() } else { "" });
        let shn = xa_bi_name(rhn);
        if ((shn == "vec-ref") &&
            al_truthy(&(xa_gtyp_unshadowed_bi_p(rhn, env, state))) &&
            (xa_list_len(tail(s0)) == 2) &&
            symbolp(nth(1, s0)) &&
            (nth(2, s0) == 0)) {
            xa_gtyp_refine_adt_var((nth(1, s0)).to_string(), tagk, env, state, dyn_)
        } else {
            env
        }
    } else {
        env
    }
}

/// True when any type-argument position `idx .. n-1` of `name` is non-covariant (`'strict`, `'inv`, or `'contra`).
pub fn xa_gtyp_has_noncov_pos_p(name: Val, mode: Val, idx: Val, n: Val, subst: Val) -> Val {
    if (idx >= n) {
        None
    } else if (!(al_eq(xa_gtyp_inv_mode_at(name, mode, idx, subst), sym("cov")))) {
        true
    } else {
        xa_gtyp_has_noncov_pos_p(name, mode, (idx + 1), n, subst)
    }
}

/// Non-raising pass of `xa-gtyp-chk-arg-pairs` wrapped in a call-level length transaction: returns
/// `(-1 . dyn')` when every argument fits and the length system commits, else `(i . dyn)` rolled back.
pub fn xa_gtyp_arg_pairs_fit(args: Val, exps: Val, dyn_: Val, i: Val) -> Val {
    let r = xa_gtyp_arg_pairs_fit_loop(args, exps, xa_vlu_tx_open(dyn_), i);
    if (head(r) < 0) {
        let cr = xa_vlu_tx_commit(tail(r));
        if al_truthy(&(head(cr))) {
            cons(-1, tail(cr))
        } else {
            cons(0, dyn_)
        }
    } else {
        cons(head(r), dyn_)
    }
}

/// Worker of `xa-gtyp-arg-pairs-fit` collecting length equations and gradual absorptions per argument.
pub fn xa_gtyp_arg_pairs_fit_loop(args: Val, exps: Val, dyn_: Val, i: Val) -> Val {
    if (args.is_none() || exps.is_none()) {
        cons(-1, dyn_)
    } else {
        let ta = head(args);
        let tk = head(exps);
        if al_truthy(&(xa_gtyp_arg_skip_p(ta, tk, dyn_))) {
            xa_gtyp_arg_pairs_fit_loop(tail(args), tail(exps), if ta.is_none() {
                cons(xa_vlu_tx_absorb_type(tk, xa_gtyp_absorb_unk_deep(tk, head(dyn_))), tail(dyn_))
            } else {
                dyn_
            }, (i + 1))
        } else {
            let ur = xa_gtyp_compat_one(ta, tk, dyn_);
            if al_truthy(&(head(ur))) {
                xa_gtyp_arg_pairs_fit_loop(tail(args), tail(exps), tail(ur), (i + 1))
            } else {
                cons(i, dyn_)
            }
        }
    }
}

/// Moves the 0-based element `i` of `xs` to the front while keeping all other elements in their original order.
pub fn xa_gtyp_nth_front(i: Val, xs: Val) -> Val {
    xa_gtyp_nth_front_loop(i, xs, None)
}

/// Tail-recursive worker of `xa-gtyp-nth-front`.
pub fn xa_gtyp_nth_front_loop(i: Val, xs: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        xa_rev_prepend(acc, xs)
    } else if (i <= 0) {
        cons(head(xs), xa_rev_prepend(acc, tail(xs)))
    } else {
        xa_gtyp_nth_front_loop((i - 1), tail(xs), cons(head(xs), acc))
    }
}

/// Unifies actual call argument types against expected parameter types during generic checking, raising capability
/// errors on function sub-effect mismatches and type errors on all other mismatches. A gradual `any` argument skips
/// the check unless the parameter makes a definite effect claim (`xa-gtyp-eff-cast-bad-p`), which it never satisfies;
/// the open parameter variables it meets become `any` (`xa-gtyp-absorb-unk-deep`). Arguments unify left to right; when
/// a failing argument's expected type contains an invariant, contravariant, or function parameter (directly or inside
/// `(? ...)`, `(list ...)`, `(vec ...)`, `(pvec ...)`, `(or ...)`, `(values ...)`), the call is retried from the
/// original substitution first with the failing argument moved to the front (handling e.g. `(two-s (Sink (? i64)) (Sink i64))`)
/// and then with all non-covariant arguments partitioned first. Under `--strict-types` a successful fit then goes through
/// `xa-gtyp-strict-pid-fix`, so a type variable bound to `(self)` first still takes a later `(pid M)` protocol. Message
/// 18 (`xa-nt-gchk-refined-args`) runs on the original substitution and again on the one the left-to-right fit reaches,
/// so an `any` argument also meets the refined newtype a later argument binds its parameter's variable to.
pub fn xa_gtyp_chk_arg_pairs(hn: Val, args: Val, exps: Val, state: Val, dyn_: Val) -> Val {
    let r = if al_truthy(&(xa_nt_gchk_refined_args(args, exps, state, dyn_))) {
        xa_gtyp_arg_pairs_fit(args, exps, dyn_, 0)
    } else {
        None
    };
    let _nt = xa_nt_gchk_refined_args(args, exps, state, tail(r));
    if (head(r) < 0) {
        xa_gtyp_strict_pid_fix(hn, args, exps, state, tail(r))
    } else {
        let r2 = if ((head(r) > 0) && al_truthy(&(xa_gtyp_has_inv_container_p(nth(head(r), exps), head(tail(r)))))) {
            {
                let rf = xa_gtyp_arg_pairs_fit(xa_gtyp_nth_front(head(r), args), xa_gtyp_nth_front(head(r), exps), dyn_, 0);
                if (head(rf) < 0) {
                    rf
                } else {
                    let part = xa_gtyp_partition_inv_args(args, exps, head(dyn_), None, None, None, None);
                    xa_gtyp_arg_pairs_fit(head(part), tail(part), dyn_, 0)
                }
            }
        } else {
            r
        };
        if (head(r2) < 0) {
            xa_gtyp_strict_pid_fix(hn, args, exps, state, tail(r2))
        } else {
            xa_gtyp_chk_arg_pairs_raise(hn, args, exps, state, dyn_)
        }
    }
}

/// Raising left-to-right pass of `xa-gtyp-chk-arg-pairs`: raises capability errors on function sub-effect
/// mismatches, type errors on argument mismatches (message 18 first, on the substitution the earlier arguments
/// reached), and C4/C5/C6/C7 diagnostics on length transaction failure.
pub fn xa_gtyp_chk_arg_pairs_raise(hn: Val, args: Val, exps: Val, state: Val, dyn_: Val) -> Val {
    xa_gtyp_chk_arg_pairs_raise_loop(hn, args, exps, state, xa_vlu_tx_open(dyn_))
}

/// Worker of `xa-gtyp-chk-arg-pairs-raise` running inside the opened call length transaction.
pub fn xa_gtyp_chk_arg_pairs_raise_loop(hn: Val, args: Val, exps: Val, state: Val, dyn_: Val) -> Val {
    if (args.is_none() || exps.is_none()) {
        xa_vlu_tx_commit_or_raise(dyn_)
    } else {
        let ta = head(args);
        let tk = head(exps);
        if al_truthy(&(xa_gtyp_arg_skip_p(ta, tk, dyn_))) {
            xa_gtyp_chk_arg_pairs_raise_loop(hn, tail(args), tail(exps), state, if ta.is_none() {
                cons(xa_vlu_tx_absorb_type(tk, xa_gtyp_absorb_unk_deep(tk, head(dyn_))), tail(dyn_))
            } else {
                dyn_
            })
        } else {
            let ur = xa_gtyp_compat_one(ta, tk, dyn_);
            if al_truthy(&(head(ur))) {
                xa_gtyp_chk_arg_pairs_raise_loop(hn, tail(args), tail(exps), state, tail(ur))
            } else {
                let da = xa_gtyp_deref(ta, head(dyn_));
                let dk = xa_gtyp_deref(tk, head(dyn_));
                if (pairp(da) &&
                    (head(da) == "fn") &&
                    pairp(dk) &&
                    (head(dk) == "fn") &&
                    (xa_list_len(nth(1, da)) == xa_list_len(nth(1, dk))) &&
                    (!(al_truthy(&(xa_gtyp_eff_sub_p(xa_gtyp_fn_eff(da), xa_gtyp_fn_eff(dk))))))) {
                    panic!("{}", concat("Capability error in ", concat(state[0], concat(": function effect ", concat(xa_gtyp_fmt_eff(xa_gtyp_fn_eff(da)), concat(" exceeds expected ", xa_gtyp_fmt_eff(xa_gtyp_fn_eff(dk))))))));
                } else {
                    let _nt = xa_nt_gchk_refined(ta, tk, state, dyn_);
                    let _w = xa_gtrec_raise_why(state, ta, tk, head(dyn_));
                    panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat(" expected ", concat(xa_gtyp_fmt_eval(tk, head(dyn_), None), concat(", got ", concat(xa_gtyp_fmt_eval(ta, head(dyn_), None), xa_vecn_arg_len_note(da, dk, head(dyn_)))))))))));
                }
            }
        }
    }
}

/// Recognizes an unshadowed list/vector literal constructor (`(list ...)`, `(vec ...)`, a quoted proper list or
/// vector, or a `#(...)` literal). The type the checker infers for such an expression lists exactly the element
/// types it is built from, so a heterogeneous one may be checked element by element against its expected type.
pub fn xa_gtyp_lit_ctor_expr_p(e: Val, env: Val, state: Val) -> Val {
    if pairp(e) {
        if al_truthy(&(xa_proper_list_p(e))) {
            if symbolp(head(e)) {
                if (!head(e).is_none()) {
                    {
                        let hs = string_downcase(head(e).to_string());
                        if ((hs == "list") || (hs == "vec")) {
                            xa_gtyp_builtin_head_p(hs, env, state)
                        } else if (hs == "quote") {
                            if pairp(tail(e)) {
                                (if pairp(nth(1, e)) { xa_proper_list_p(nth(1, e)) } else { None })
                            } else {
                                None
                            }
                        } else if (hs == "__xa_vec_lit") {
                            true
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
}

/// Checks a heterogeneous literal's element types `es` one by one against the element type `u` of its expected
/// immutable `(list u)` / `(vec u)` container, returning `(ok . dyn)`.
pub fn xa_gtyp_lit_elems_fit(es: Val, u: Val, dyn_: Val) -> Val {
    if es.is_none() {
        cons(true, dyn_)
    } else {
        let ur = xa_gtyp_lit_elem_fit(head(es), u, dyn_);
        if al_truthy(&(head(ur))) {
            xa_gtyp_lit_elems_fit(tail(es), u, tail(ur))
        } else {
            cons(None, dyn_)
        }
    }
}

/// One literal element type `te` against the expected element type `u` (`(ok . dyn)`): an element owing a negative
/// effect obligation fits only an element type that owes one too (never `any`, a bare container or a bare `fn`, which
/// would erase it); any other element meets `u` as usual (`xa-gtyp-compat-one`).
pub fn xa_gtyp_lit_elem_fit(te: Val, u: Val, dyn_: Val) -> Val {
    if (al_truthy(&(xa_gtyp_eff_claim_neg_p(te, head(dyn_)))) &&
        (xa_gtyp_eff_claim_neg_p(u, head(dyn_))).is_none()) {
        cons(None, dyn_)
    } else {
        xa_gtyp_compat_one(te, u, dyn_)
    }
}

/// Accepts the list/vector literal `e`, whose inferred heterogeneous type is `ta`, as the expected `(list U)` /
/// `(vec U)` type `tk` of the same constructor when every element fits `U`, so `(list 1 "a")` is a
/// `(list (or i64 str))`. Only a literal qualifies: a bound variable's heterogeneous type may come from a join
/// that kept one branch's element types. Returns `(ok . dyn)`, `ok` nil when the rule does not apply.
pub fn xa_gtyp_lit_fit(e: Val, ta: Val, tk: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let da = xa_gtyp_deref(ta, head(dyn_));
    let dk = xa_gtyp_deref(tk, head(dyn_));
    if (pairp(da) &&
        (head(da) == "h") &&
        (!xa_gtyp_het_elems(da).is_none()) &&
        pairp(dk) &&
        (head(dk) == "g") &&
        (nth(1, da) == nth(1, dk)) &&
        ((nth(1, da) == "list") ||
            ((nth(1, da) == "vec") &&
                (!((xa_gtyp_het_distinct(xa_gtyp_het_elems(da), head(dyn_), None, 0)).is_none())))) &&
        (xa_list_len(nth(2, dk)) == 1) &&
        al_truthy(&(xa_gtyp_lit_ctor_expr_p(e, env, state)))) {
        xa_gtyp_lit_elems_fit(xa_gtyp_het_elems(da), head(nth(2, dk)), dyn_)
    } else {
        xa_gtyp_lit_fit_obl_list(e, da, dk, env, state, dyn_)
    }
}

/// `xa-gtyp-lit-fit` for a `(list ...)` literal `e` whose inferred type `da` is an element-less heterogeneous list
/// owing obligations (slot 3) against an expected `(list U)` `dk` (xa-gtyp-lit-fit-obl), else `(nil . dyn)`.
pub fn xa_gtyp_lit_fit_obl_list(e: Val, da: Val, dk: Val, env: Val, state: Val, dyn_: Val) -> Val {
    if (pairp(da) &&
        (head(da) == "h") &&
        (nth(1, da) == "list") &&
        pairp(xa_gtyp_het_obl(da)) &&
        pairp(dk) &&
        (head(dk) == "g") &&
        (nth(1, dk) == "list") &&
        (xa_list_len(nth(2, dk)) == 1) &&
        al_truthy(&(xa_gtyp_lit_ctor_expr_p(e, env, state))) &&
        (xa_bi_name(string_downcase(head(e).to_string())) == "list")) {
        xa_gtyp_lit_fit_obl(tail(e), head(nth(2, dk)), env, state, dyn_)
    } else {
        cons(None, dyn_)
    }
}

/// `xa-gtyp-lit-fit` for an element-less `(list e1 ... en)` literal owing obligations (`("h" "list" nil obl)`): the
/// element forms `es` are typed again one by one and each must fit `u`, so a declared `(list (or i64 (fn ...)))`
/// binder keeps the claim of every element. Returns `(ok . dyn)`.
pub fn xa_gtyp_lit_fit_obl(es: Val, u: Val, env: Val, state: Val, dyn_: Val) -> Val {
    if es.is_none() {
        cons(true, dyn_)
    } else {
        let er = xa_gtyp_eval(head(es), env, None, state, dyn_);
        let ur = xa_gtyp_lit_elem_fit(head(er), u, tail(er));
        if al_truthy(&(head(ur))) {
            xa_gtyp_lit_fit_obl(tail(es), u, env, state, tail(ur))
        } else {
            cons(None, dyn_)
        }
    }
}

/// Replaces the type of every list/vector literal argument that `xa-gtyp-lit-fit` accepts with its expected type,
/// so the ordinary argument check that follows sees a fitting container (under `--strict-types` any typed `(pid M)`
/// inside the literal still updates bare-`pid` type variables before replacement and keeps the original literal type
/// when an un-rebound bare `pid` erasure remains so the call check rejects it), and gives an inline `lambda` argument
/// a provisional result variable (`xa-gtyp-lam-arg-provisional`); returns `(arg-types . dyn)`.
pub fn xa_gtyp_lit_args(exprs: Val, tas: Val, tks: Val, env: Val, state: Val, dyn_: Val, acc: Val) -> Val {
    if (pairp(exprs).is_none() || tas.is_none() || tks.is_none()) {
        cons(xa_append_fast(reverse(acc), tas), dyn_)
    } else {
        let fr = xa_gtyp_lit_fit(head(exprs), head(tas), head(tks), env, state, dyn_);
        if al_truthy(&(head(fr))) {
            let dyn1 = tail(fr);
            let dyn2 = if (al_truthy(&(state[10])) && al_truthy(&(xa_gtyp_type_has_typed_pid_p(head(tas), head(dyn1))))) {
                {
                    let rb = xa_gtyp_strict_pid_rebind_loop(vec![cons(head(tas), head(tks))], dyn1, 0, None);
                    if al_truthy(&(head(rb))) {
                        tail(rb)
                    } else {
                        dyn1
                    }
                }
            } else {
                dyn1
            };
            let keep_orig = if al_truthy(&(state[10])) {
                xa_gtyp_strict_pid_bare_erasure_loop(vec![cons(head(tas), head(tks))], dyn2, 0)
            } else {
                None
            };
            xa_gtyp_lit_args(tail(exprs), tail(tas), tail(tks), env, state, dyn2, cons((if al_truthy(&(keep_orig)) { head(tas) } else { head(tks) }), acc))
        } else {
            let pr = xa_gtyp_lam_arg_provisional(head(exprs), head(tas), head(tks), dyn_);
            xa_gtyp_lit_args(tail(exprs), tail(tas), tail(tks), env, state, tail(pr), cons(head(pr), acc))
        }
    }
}

/// Gives an inline `lambda` argument `e` without a declared return type, whose body's type is still unknown (`nil`),
/// a fresh result variable while it meets an expected function type `tk` of its arity: `xa-gtyp-refine-lambda-args`
/// re-checks that body against the expected result right after the call's arguments unify, so the provisional `nil`
/// must not absorb the expected result's variables into `any` (`xa-gtyp-absorb-unk-deep`) the way a function value
/// of unknown result type does. Returns `(type . dyn)`.
pub fn xa_gtyp_lam_arg_provisional(e: Val, ta: Val, tk: Val, dyn_: Val) -> Val {
    let da = xa_gtyp_deref(ta, head(dyn_));
    let dk = xa_gtyp_unwrap_opt(tk, head(dyn_));
    if (pairp(e) &&
        symbolp(head(e)) &&
        (head(e).to_string() == "lambda") &&
        pairp(tail(e)) &&
        pairp(tail(tail(e))) &&
        pairp(da) &&
        (head(da) == "fn") &&
        (nth(2, da)).is_none() &&
        pairp(dk) &&
        (head(dk) == "fn") &&
        (xa_list_len(nth(1, e)) == xa_list_len(nth(1, dk))) &&
        (nth(2, xa_parse_lambda_hdr(tail(e)))).is_none()) {
        let gid = tail(dyn_);
        cons(xa_gtyp_mk_fn(nth(1, da), vec!["uv", gid], xa_gtyp_fn_eff(da)), cons(head(dyn_), (gid + 1)))
    } else {
        cons(ta, dyn_)
    }
}

/// Unifies builtin call arguments, skipping unconstrained actuals before consulting the signature table.
/// `symbol-to-string` also accepts the bool and nil singletons alongside symbols, and open unification
/// variables stay unbound against widening numeric supertypes (`int`/`num`) so they are not over-widened.
pub fn xa_gtyp_chk_bi_args(hn: Val, argc: Val, args: Val, idx: Val, state: Val, dyn_: Val) -> Val {
    if args.is_none() {
        dyn_
    } else {
        let ta = head(args);
        let tk = (if ta.is_none() { None } else { xa_gtyp_norm_base(xa_typ_builtin_arg_type(hn, argc, idx)) });
        let da = (if tk.is_none() { None } else { xa_gtyp_deref(ta, head(dyn_)) });
        if (tk.is_none() ||
            (((tk == "int") || (tk == "num")) && pairp(da) && (head(da) == "uv")) ||
            ((hn == "symbol-to-string") && (argc == 1) && ((da == "bool") || (da == "nil")))) {
            xa_gtyp_chk_bi_args(hn, argc, tail(args), (idx + 1), state, dyn_)
        } else {
            let ur = xa_gtyp_compat_one(ta, tk, dyn_);
            if al_truthy(&(head(ur))) {
                xa_gtyp_chk_bi_args(hn, argc, tail(args), (idx + 1), state, tail(ur))
            } else {
                panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat(" expected ", concat(xa_gtyp_fmt_eval(tk, head(dyn_), None), concat(", got ", xa_gtyp_fmt_eval(ta, head(dyn_), None)))))))));
            }
        }
    }
}

/// Tests whether a dereferenced type term is any kind of list (`"list"`, `("g" "list" _)`, `("h" "list")`).
pub fn xa_gtyp_is_list_like_p(t0: Val) -> Val {
    (
        (t0 == "list") ||
        (pairp(t0) && (((head(t0) == "g") || (head(t0) == "h")) && (nth(1, t0) == "list")))
    )
}

/// Tests whether a dereferenced type term is any kind of vector (`"vec"`, `("g" "vec"|"tuple" _)`, `("h" "vec" _)`).
pub fn xa_gtyp_is_vec_like_p(t0: Val) -> Val {
    (
        (t0 == "vec") ||
        (
            (pairp(t0) && ((head(t0) == "h") && (nth(1, t0) == "vec"))) ||
            (pairp(t0) && ((head(t0) == "g") && ((nth(1, t0) == "vec") || (nth(1, t0) == "tuple"))))
        )
    )
}

/// Joins a non-empty list of element types under `dyn`, promoting `nil` + `T` to `(? T)`, widening mixed
/// list-of-lists / vec-of-vecs to `"list"` / `"vec"`, keeping typed pids of differing protocols apart as their
/// closed union, and returning `"__het__"` on unrelated concrete conflicts. A kept element type has its bottom slots
/// filled from the other (`xa-gtyp-bot-keep`), and under `--strict-types` (`strict-p`) a typed pid joined with a bare
/// lifecycle-only `pid` keeps its protocol at top level and recursively across nested containers whichever comes first.
pub fn xa_gtyp_join_list_loop(xs: Val, acc: Val, hasany: Val, dyn_: Val, strict_p: Val) -> Val {
    if xs.is_none() {
        cons(
            (if al_eq(hasany, sym("ea")) { vec!["ea"] } else { (if al_truthy(&(hasany)) { None } else { acc }) }),
            dyn_
        )
    } else {
        let subst = head(dyn_);
        let d1 = xa_sym_widen_deep(xa_gtyp_strip_vec_tp(xa_gtyp_deref_raw(acc, subst)));
        let d2 = xa_sym_widen_deep(xa_gtyp_strip_vec_tp(xa_gtyp_deref_raw(head(xs), subst)));
        if (d2 == "__err__") {
            xa_gtyp_join_list_loop(tail(xs), d1, hasany, dyn_, strict_p)
        } else if (d1 == "__err__") {
            xa_gtyp_join_list_loop(tail(xs), d2, hasany, dyn_, strict_p)
        } else if al_truthy(&(xa_gtyp_ea_p(d2))) {
            xa_gtyp_join_list_loop(tail(xs), d1, sym("ea"), dyn_, strict_p)
        } else if al_truthy(&(xa_gtyp_ea_p(d1))) {
            xa_gtyp_join_list_loop(tail(xs), d2, sym("ea"), dyn_, strict_p)
        } else if d2.is_none() {
            xa_gtyp_join_list_loop(tail(xs), d1, (if al_eq(hasany, sym("ea")) { sym("ea") } else { true }), dyn_, strict_p)
        } else if d1.is_none() {
            xa_gtyp_join_list_loop(tail(xs), d2, (if al_eq(hasany, sym("ea")) { sym("ea") } else { true }), dyn_, strict_p)
        } else if al_truthy(&(xa_gtyp_ja_wash_p(d1, d2, subst))) {
            let jr = xa_gtyp_join2_strict(d1, d2, dyn_, strict_p);
            if (head(jr).is_none() || al_truthy(&(xa_gtyp_ja_p(head(jr))))) {
                cons("__het__", tail(jr))
            } else {
                xa_gtyp_join_list_loop(tail(xs), head(jr), hasany, tail(jr), strict_p)
            }
        } else if (al_truthy(&(xa_gtyp_ja_p(d1))) || al_truthy(&(xa_gtyp_ja_p(d2)))) {
            xa_gtyp_join_list_loop(tail(xs), xa_gtyp_mk_ja(vec![d1, d2]), hasany, dyn_, strict_p)
        } else if ((d1 == "nil") && (d2 == "nil")) {
            xa_gtyp_join_list_loop(tail(xs), "nil", hasany, dyn_, strict_p)
        } else if (d1 == "nil") {
            xa_gtyp_join_list_loop(tail(xs), xa_gtyp_mk_opt_k(d2, true), hasany, dyn_, strict_p)
        } else if (d2 == "nil") {
            xa_gtyp_join_list_loop(tail(xs), xa_gtyp_mk_opt_k(d1, true), hasany, dyn_, strict_p)
        } else if (((pairp(d1) && (head(d1) == "uv")) || (pairp(d2) && (head(d2) == "uv"))) && (!(d1 == d2))) {
            xa_gtyp_join_list_loop(tail(xs), d1, (if al_eq(hasany, sym("ea")) { sym("ea") } else { true }), dyn_, strict_p)
        } else if (al_truthy(&(strict_p)) && al_truthy(&(xa_gtyp_pid_gradual_pair_p(d1, d2)))) {
            xa_gtyp_join_list_loop(tail(xs), xa_gtyp_pid_strict_join(d1, d2), hasany, dyn_, strict_p)
        } else {
            let ur = xa_gtyp_unify_one(d1, d2, dyn_);
            if al_truthy(&(head(ur))) {
                let mr = xa_gtyp_strict_pid_merge2(d1, d2, d2, tail(ur), strict_p);
                xa_gtyp_join_list_loop(tail(xs), head(mr), hasany, tail(mr), strict_p)
            } else {
                let ur2 = xa_gtyp_unify_one(d2, d1, dyn_);
                if al_truthy(&(head(ur2))) {
                    let mr = xa_gtyp_strict_pid_merge2(d1, d2, d1, tail(ur2), strict_p);
                    xa_gtyp_join_list_loop(tail(xs), head(mr), hasany, tail(mr), strict_p)
                } else if (al_truthy(&(strict_p)) &&
                    al_truthy(&(xa_gtyp_type_has_typed_pid_p(d1, subst))) &&
                    al_truthy(&(xa_gtyp_type_has_typed_pid_p(d2, subst)))) {
                    let jr = xa_gtyp_join_eval(d1, d2, None, dyn_, 0, true);
                    if ((!head(jr).is_none()) &&
                        (!al_truthy(&(xa_gtyp_ja_p(head(jr))))) &&
                        al_truthy(&(xa_gtyp_type_has_typed_pid_p(head(jr), head(tail(jr)))))) {
                        xa_gtyp_join_list_loop(tail(xs), head(jr), hasany, tail(jr), strict_p)
                    } else if (al_truthy(&(xa_gtyp_is_list_like_p(d1))) && al_truthy(&(xa_gtyp_is_list_like_p(d2)))) {
                        xa_gtyp_join_list_loop(tail(xs), "list", hasany, dyn_, strict_p)
                    } else if (al_truthy(&(xa_gtyp_is_vec_like_p(d1))) && al_truthy(&(xa_gtyp_is_vec_like_p(d2)))) {
                        xa_gtyp_join_list_loop(tail(xs), "vec", hasany, dyn_, strict_p)
                    } else {
                        cons("__het__", dyn_)
                    }
                } else if (al_truthy(&(xa_gtyp_is_list_like_p(d1))) && al_truthy(&(xa_gtyp_is_list_like_p(d2)))) {
                    xa_gtyp_join_list_loop(tail(xs), "list", hasany, dyn_, strict_p)
                } else if (al_truthy(&(xa_gtyp_is_vec_like_p(d1))) && al_truthy(&(xa_gtyp_is_vec_like_p(d2)))) {
                    xa_gtyp_join_list_loop(tail(xs), "vec", hasany, dyn_, strict_p)
                } else if (al_truthy(&(xa_gtyp_typed_pids_p(d1))) && al_truthy(&(xa_gtyp_typed_pids_p(d2)))) {
                    xa_gtyp_join_list_loop(tail(xs), xa_gtyp_mk_or_in(vec![d1, d2], subst), hasany, dyn_, strict_p)
                } else {
                    cons("__het__", dyn_)
                }
            }
        }
    }
}

/// Tests whether a dereferenced type is a typed pid `(pid M)`, a closed union of typed pids, or a nullable one
/// (a `nil` element joined first), so a container literal mixing protocols types its elements as their union
/// instead of the gradual heterogeneous `any`.
pub fn xa_gtyp_typed_pids_p(d: Val) -> Val {
    if al_truthy(&(xa_gtyp_or_p(d))) {
        xa_gtyp_typed_pid_all_p(nth(1, d))
    } else if (pairp(d) && (head(d) == "?") && pairp(tail(d))) {
        xa_gtyp_typed_pids_p(nth(1, d))
    } else {
        (pairp(d) && ((head(d) == "g") && (nth(1, d) == "pid")))
    }
}

/// Tests whether every closed-union member is a typed pid `(pid M)`.
pub fn xa_gtyp_typed_pid_all_p(ms: Val) -> Val {
    if ms.is_none() {
        true
    } else if (pairp(head(ms)) && (head(head(ms)) == "g") && (nth(1, head(ms)) == "pid")) {
        xa_gtyp_typed_pid_all_p(tail(ms))
    } else {
        None
    }
}

/// Entry point joining element types of a container literal into a single element type, `nil`, or `"__het__"`;
/// `strict-p` is the module's `--strict-types` flag (see `xa-gtyp-join-list-loop`).
pub fn xa_gtyp_join_list(xs: Val, dyn_: Val, strict_p: Val) -> Val {
    if xs.is_none() {
        cons(None, dyn_)
    } else {
        let d0 = xa_sym_widen_deep(xa_gtyp_strip_vec_tp(xa_gtyp_deref_raw(head(xs), head(dyn_))));
        xa_gtyp_join_list_keep_neg(xs, xa_gtyp_join_list_loop(tail(xs), d0, (if al_truthy(&(xa_gtyp_ea_p(d0))) { sym("ea") } else { (if d0.is_none() { true } else { None }) }), dyn_, strict_p))
    }
}

/// Join answer `jr` of the element types `xs`, made `"__het__"` when an element owes a negative effect obligation the
/// joined type no longer owes (an `any` sibling, or two list-like or vec-like elements widened to a bare container),
/// so the literal keeps each element's type (`xa-gtyp-mk-het-list` collects the obligation, a vector its slots).
pub fn xa_gtyp_join_list_keep_neg(xs: Val, jr: Val) -> Val {
    let r = head(jr);
    let subst = head(tail(jr));
    if ((r == "__het__") ||
        (r == "__err__") ||
        al_truthy(&(xa_gtyp_eff_claim_neg_p(r, subst))) ||
        (xa_gtyp_any_neg_p(xs, subst)).is_none()) {
        jr
    } else {
        cons("__het__", tail(jr))
    }
}

/// Infers the container type of an untagged `(vec ...)` call from its element types (`("g" "vec" (T) arg_vals)`
/// or `("h" "vec" arg_vals)`), preserving per-slot literal types for fixed-arity `(tuple ...)` checking; `strict-p`
/// is the `--strict-types` flag of the element join.
pub fn xa_gtyp_eval_vec_elems(arg_vals: Val, dyn_: Val, strict_p: Val) -> Val {
    if arg_vals.is_none() {
        let gid = tail(dyn_);
        cons(vec!["g", "vec", vec![vec!["uv", gid]], sym("empty")], cons(head(dyn_), (gid + 1)))
    } else {
        let jr = xa_gtyp_join_list(arg_vals, dyn_, strict_p);
        let jt = head(jr);
        let dyn1 = tail(jr);
        if (jt == "__het__") {
            cons(vec!["h", "vec", arg_vals], dyn1)
        } else if (jt == "__err__") {
            let gid = tail(dyn1);
            cons(vec!["g", "vec", vec![vec!["uv", gid]], arg_vals], cons(head(dyn1), (gid + 1)))
        } else if jt.is_none() {
            cons(vec!["g", "vec", vec![None], arg_vals], dyn1)
        } else {
            cons(vec!["g", "vec", vec![jt], arg_vals], dyn1)
        }
    }
}

/// Replaces any unbound unification variables `("uv" ...)` left after constructor argument unification with
/// `nil` (`any`) while preserving phantom bottom `"__err__"` slots (e.g. `None`) and concrete types.
pub fn xa_gtyp_erase_unbound_uvs(uvs: Val, subst: Val, acc: Val) -> Val {
    if uvs.is_none() {
        reverse(acc)
    } else {
        let d = xa_gtyp_deref(head(uvs), subst);
        xa_gtyp_erase_unbound_uvs(tail(uvs), subst, cons((if (pairp(d) && (head(d) == "uv")) { None } else { d }), acc))
    }
}

/// Checks element-wise whether a candidate `(vec tag ...)` argument type list statically satisfies expected
/// field types without throwing on mismatch; returns `(ok . updated-dyn)`.
pub fn xa_gtyp_vec_fields_fit_loop(vals: Val, exps: Val, dyn_: Val) -> Val {
    if vals.is_none() {
        cons(true, dyn_)
    } else {
        let subst = head(dyn_);
        let da = xa_gtyp_deref(head(vals), subst);
        let dk = xa_gtyp_deref(head(exps), subst);
        if (dk.is_none() || (dk == "bool")) {
            xa_gtyp_vec_fields_fit_loop(tail(vals), tail(exps), dyn_)
        } else if (pairp(dk) && (head(dk) == "uv")) {
            if da.is_none() {
                xa_gtyp_vec_fields_fit_loop(tail(vals), tail(exps), cons(xa_gtyp_absorb_unk_deep(dk, subst), tail(dyn_)))
            } else {
                let ur = xa_gtyp_unify_one(da, dk, dyn_);
                if al_truthy(&(head(ur))) {
                    xa_gtyp_vec_fields_fit_loop(tail(vals), tail(exps), tail(ur))
                } else {
                    cons(None, dyn_)
                }
            }
        } else if (da.is_none() || (da == "__err__")) {
            cons(None, dyn_)
        } else if (stringp(dk) && stringp(da) && (!(dk == da))) {
            cons(None, dyn_)
        } else {
            let ur = xa_gtyp_compat_one(da, dk, dyn_);
            if al_truthy(&(head(ur))) {
                xa_gtyp_vec_fields_fit_loop(tail(vals), tail(exps), tail(ur))
            } else {
                cons(None, dyn_)
            }
        }
    }
}

/// Verifies length parity and element-wise static type fit for a candidate struct/ADT `(vec ...)` call.
pub fn xa_gtyp_vec_fields_fit_p(vals: Val, exps: Val, dyn_: Val) -> Val {
    if (!(xa_list_len(vals) == xa_list_len(exps))) {
        cons(None, dyn_)
    } else {
        xa_gtyp_vec_fields_fit_loop(vals, exps, dyn_)
    }
}

/// Infers struct/ADT/`pvec` types for `(vec tag ...)` and raw struct constructors only when arity, layout,
/// and every element statically fit declared field types; otherwise infers untagged vector element types.
pub fn xa_gtyp_eval_vec(hn: Val, args_orig: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    let st0 = state[3];
    let fb = (if (hn == "vec") { "vec" } else { None });
    if (pairp(args_orig) &&
        pairp(head(args_orig)) &&
        symbolp(head(head(args_orig))) &&
        (head(head(args_orig)).to_string() == "quote") &&
        pairp(tail(head(args_orig))) &&
        tail(tail(head(args_orig))).is_none() &&
        symbolp(nth(1, head(args_orig)))) {
        let qs = string_downcase((nth(1, head(args_orig))).to_string());
        if ((qs == "__pvec") && (hn == "vec") && (xa_list_len(args_orig) == 5)) {
            cons("pvec", dyn_)
        } else if ((qs.len() >= 10) &&
            ((&qs[0..9] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__struct_")) {
            let sname = (&qs[9..qs.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let st = concat("struct:", sname);
            let rec = xa_sb_get_val(st, st0);
            let tm = xa_sb_get_val(concat(" ?typmeta:", sname), st0);
            if (rec.is_none() || (head(rec) < 0) || tm.is_none()) {
                if (hn == "vec") {
                    xa_gtyp_eval_vec_elems(arg_vals, dyn_, state[10])
                } else {
                    cons(None, dyn_)
                }
            } else {
                let nt = nth(0, tm);
                let isgen = (nt > 0);
                let israwf64 = (if isgen.is_none() { xa_typ_all_f64_fields_p(tail(rec)) } else { None });
                let israwi64 = if israwf64.is_none() {
                    (if isgen.is_none() { xa_typ_all_i64_fields_p(tail(rec)) } else { None })
                } else {
                    None
                };
                let repok = (if (hn == "vec") { (israwf64.is_none() && israwi64.is_none()) } else { (if (hn == "__xa_raw_f64_struct") { israwf64 } else { israwi64 }) });
                if repok.is_none() {
                    if (hn == "vec") {
                        xa_gtyp_eval_vec_elems(arg_vals, dyn_, state[10])
                    } else {
                        cons(None, dyn_)
                    }
                } else if isgen.is_none() {
                    let exps = xa_gtyp_raw_list(nth(2, tm), None, st0, None);
                    let fit = xa_gtyp_vec_fields_fit_p(tail(arg_vals), exps, dyn_);
                    if al_truthy(&(head(fit))) {
                        cons(st, tail(fit))
                    } else if (hn == "vec") {
                        xa_gtyp_eval_vec_elems(arg_vals, dyn_, state[10])
                    } else {
                        cons(None, dyn_)
                    }
                } else {
                    let tps = nth(1, tm);
                    let fr = xa_gtyp_fresh_from_list(tps, None, tail(dyn_));
                    let tmap1 = head(fr);
                    let dyn1 = cons(head(dyn_), tail(fr));
                    let uvs = xa_gtyp_uvs_from_tmap(tps, xa_gtyp_variant_tmap(tps, nth(2, tm), tmap1), None);
                    let exps = xa_gtyp_raw_list(nth(2, tm), tmap1, st0, None);
                    let fit0 = xa_gtyp_vec_fields_fit_p(tail(arg_vals), exps, dyn1);
                    let fit = if (al_truthy(&(head(fit0))) &&
                            al_truthy(&(state[10])) &&
                            al_truthy(&(xa_gtyp_any_typed_pid_p(tail(arg_vals), head(tail(fit0)))))) {
                        {
                            let rb = xa_gtyp_strict_pid_rebind_loop(
                                reverse(xa_gtyp_push_pairs(tail(arg_vals), exps, None)),
                                tail(fit0),
                                0,
                                None
                            );
                            if al_truthy(&(head(rb))) {
                                xa_gtyp_vec_fields_fit_p(tail(arg_vals), exps, tail(rb))
                            } else {
                                fit0
                            }
                        }
                    } else {
                        fit0
                    };
                    if al_truthy(&(head(fit))) {
                        let dyn2 = tail(fit);
                        let euvs = xa_gtyp_erase_unbound_uvs(uvs, head(dyn2), None);
                        cons(xa_gtyp_resolve_eval(vec!["g", sname, euvs], head(dyn2), None), dyn2)
                    } else if (hn == "vec") {
                        xa_gtyp_eval_vec_elems(arg_vals, dyn_, state[10])
                    } else {
                        cons(None, dyn_)
                    }
                }
            }
        } else {
            if (hn == "vec") {
                xa_gtyp_eval_vec_elems(arg_vals, dyn_, state[10])
            } else {
                cons(None, dyn_)
            }
        }
    } else if ((hn == "vec") && pairp(args_orig) && numberp(head(args_orig))) {
        let tagk = head(args_orig);
        let dstr = xa_sb_get_val(concat("datatag:", tagk.to_string()), st0);
        if dstr.is_none() {
            xa_gtyp_eval_vec_elems(arg_vals, dyn_, state[10])
        } else {
            let tname = (&dstr[7..dstr.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let dhit = xa_sb_get_val(concat("data:", tname), st0);
            let tm = xa_sb_get_val(concat(" ?typmeta:", tname), st0);
            if (dhit.is_none() || tm.is_none()) {
                xa_gtyp_eval_vec_elems(arg_vals, dyn_, state[10])
            } else {
                let base = head(dhit);
                let vmeta = nth(1, dhit);
                let idx = (tagk - base);
                let rawvars = nth(2, tm);
                if ((idx < 0) || (idx >= xa_list_len(vmeta)) || (idx >= xa_list_len(rawvars))) {
                    xa_gtyp_eval_vec_elems(arg_vals, dyn_, state[10])
                } else {
                    let nt = nth(0, tm);
                    if (nt <= 0) {
                        let exps = xa_gtyp_raw_list(tail(nth(idx, rawvars)), None, st0, None);
                        let fit = xa_gtyp_vec_fields_fit_p(tail(arg_vals), exps, dyn_);
                        if al_truthy(&(head(fit))) {
                            cons(dstr, tail(fit))
                        } else {
                            xa_gtyp_eval_vec_elems(arg_vals, dyn_, state[10])
                        }
                    } else {
                        let tps = nth(1, tm);
                        let fr = xa_gtyp_fresh_from_list(tps, None, tail(dyn_));
                        let tmap1 = head(fr);
                        let dyn1 = cons(head(dyn_), tail(fr));
                        let fields = tail(nth(idx, rawvars));
                        let uvs = xa_gtyp_uvs_from_tmap(tps, xa_gtyp_variant_tmap(tps, fields, tmap1), None);
                        let exps = xa_gtyp_raw_list(fields, tmap1, st0, None);
                        let fit0 = xa_gtyp_vec_fields_fit_p(tail(arg_vals), exps, dyn1);
                        let fit = if (al_truthy(&(head(fit0))) &&
                                al_truthy(&(state[10])) &&
                                al_truthy(&(xa_gtyp_any_typed_pid_p(tail(arg_vals), head(tail(fit0)))))) {
                            {
                                let rb = xa_gtyp_strict_pid_rebind_loop(
                                    reverse(xa_gtyp_push_pairs(tail(arg_vals), exps, None)),
                                    tail(fit0),
                                    0,
                                    None
                                );
                                if al_truthy(&(head(rb))) {
                                    xa_gtyp_vec_fields_fit_p(tail(arg_vals), exps, tail(rb))
                                } else {
                                    fit0
                                }
                            }
                        } else {
                            fit0
                        };
                        if al_truthy(&(head(fit))) {
                            let dyn2 = tail(fit);
                            let euvs = xa_gtyp_erase_unbound_uvs(uvs, head(dyn2), None);
                            cons(xa_gtyp_resolve_eval(vec!["g", tname, euvs], head(dyn2), None), dyn2)
                        } else {
                            xa_gtyp_eval_vec_elems(arg_vals, dyn_, state[10])
                        }
                    }
                }
            }
        }
    } else {
        if (hn == "vec") {
            xa_gtyp_eval_vec_elems(arg_vals, dyn_, state[10])
        } else {
            cons(fb, dyn_)
        }
    }
}

/// Returns the element type (`"i64"` or `"f64"`) for `at`/`vec-ref` on primitive indexable types
/// (`str`, `slice`, and packed typed vectors), `("ja" slots)` for dynamic reads of heterogeneous vector literals,
/// or `nil` otherwise.
pub fn xa_gtyp_eval_vecref_prim(t0: Val, dyn_: Val) -> Val {
    if (stringp(t0) &&
        ((t0 == "str") || (t0 == "slice") || (t0 == "i64-vec") || (t0 == "i32-vec") || (t0 == "u8-vec"))) {
        cons("i64", dyn_)
    } else if ((t0 == "f64-vec") || (t0 == "f32-vec")) {
        cons("f64", dyn_)
    } else if (pairp(t0) && (head(t0) == "h") && (nth(1, t0) == "vec") && pairp(xa_nth_safe(2, t0))) {
        cons(xa_gtyp_mk_ja(xa_gtyp_resolve_list(nth(2, t0), head(dyn_), None)), dyn_)
    } else {
        cons(None, dyn_)
    }
}

/// Merges one key or value slot `t0` into an inferred map builder slot `m0`, preserving join-synthesized `"ja"`
/// provenance on an empty builder's open variable and closing any `"ja"`-vs-negative-obligation slot via join.
// local
fn xa_gtyp_put_inferred_slot(t0: Val, m0: Val, dyn_: Val, strict_p: Val) -> Val {
    let subst = head(dyn_);
    let dm = xa_gtyp_deref_raw(m0, subst);
    if (m0 == "__het__") {
        cons("__het__", dyn_)
    } else if (al_truthy(&(xa_gtyp_open_uv_p(dm))) &&
        (al_truthy(&(xa_gtyp_ja_p(t0))) || al_truthy(&(xa_gtyp_ea_p(t0))))) {
        cons(t0, cons(xa_avl_put(xa_gtyp_uv_key(nth(1, dm)), t0, subst), tail(dyn_)))
    } else if al_truthy(&(xa_gtyp_ja_wash_p(t0, m0, subst))) {
        let jr = xa_gtyp_join2_strict(t0, m0, dyn_, true);
        if (head(jr).is_none() || al_truthy(&(xa_gtyp_ja_p(head(jr))))) {
            cons("__het__", tail(jr))
        } else {
            jr
        }
    } else {
        let ur = xa_gtyp_unify_one(t0, m0, dyn_);
        if al_truthy(&(head(ur))) {
            xa_gtyp_strict_pid_merge2(t0, m0, m0, tail(ur), strict_p)
        } else {
            let jr = xa_gtyp_join2_strict(t0, m0, dyn_, true);
            if (head(jr).is_none() || al_truthy(&(xa_gtyp_ja_p(head(jr))))) {
                cons("__het__", tail(jr))
            } else {
                jr
            }
        }
    }
}

/// Widens an inferred map-literal builder `("m" "map" (K V))` on `put`/`map-put`, promoting `nil` + `T` to `(? T)`,
/// preserving typed `(pid M)` protocols recursively under `--strict-types` (`strict-p`), and marking concrete
/// mismatches as `"__het__"` so heterogeneous option maps remain valid as `map` / `(map K any)`.
pub fn xa_gtyp_put_inferred_map(margs: Val, tk0: Val, tv0: Val, dyn_: Val, strict_p: Val) -> Val {
    let tk = xa_sym_widen_deep(xa_gtyp_deref_raw(tk0, head(dyn_)));
    let tv = xa_sym_widen_deep(xa_gtyp_deref_raw(tv0, head(dyn_)));
    let rk = xa_gtyp_put_inferred_slot(tk, nth(0, margs), dyn_, strict_p);
    let nk = head(rk);
    let dyn1 = tail(rk);
    let rv = xa_gtyp_put_inferred_slot(tv, nth(1, margs), dyn1, strict_p);
    let nv = head(rv);
    let dyn2 = tail(rv);
    cons(xa_gtyp_resolve_eval(vec!["m", "map", vec![nk, nv]], head(dyn2), None), dyn2)
}

/// Tests whether a dereferenced type term is bare `"pvec"` or parameterized `("g" "pvec" ...)`.
pub fn xa_gtyp_is_pvec_type_p(t0: Val) -> Val {
    ((t0 == "pvec") || (pairp(t0) && ((head(t0) == "g") && (nth(1, t0) == "pvec"))))
}

/// Tests whether a base type string names a packed flat vector (`i64-vec`, `f64-vec`, `f32-vec`, `i32-vec`, `u8-vec`).
pub fn xa_gtyp_packed_vec_str_p(t0: Val) -> Val {
    if stringp(t0) {
        xa_str_in(t0, "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec")
    } else {
        None
    }
}

/// Tests whether a base type string names a non-container scalar type rejected by `vec-set`/`put`.
pub fn xa_gtyp_scalar_str_p(t0: Val) -> Val {
    if stringp(t0) {
        al_or(
            xa_sym_lit_p(t0),
            || xa_str_in(
                t0,
                "i64",
                "f64",
                "bool",
                "str",
                "sym",
                "slice",
                "strbuf",
                "ext-bytes",
                "mut-bytes",
                "pid",
                "fn",
                "future",
                "nil"
            )
        )
    } else {
        None
    }
}

/// Length of a literal list argument (`(list e ...)`, `'(e ...)`, `nil`) written at a call site, or `nil`
/// when the argument is anything else or `list` is shadowed by a local or user definition.
pub fn xa_gtyp_lit_list_len(x: Val, env: Val, state: Val) -> Val {
    if x.is_none() {
        0
    } else if (x == vec![sym("quote"), None]) {
        0
    } else if pairp(x).is_none() {
        None
    } else if (symbolp(head(x)) && (head(x).to_string() == "quote") && (xa_list_len(tail(x)) == 1)) {
        let q = nth(1, x);
        if (pairp(q) && al_truthy(&(xa_proper_list_p(q)))) {
            xa_list_len(q)
        } else {
            None
        }
    } else if (symbolp(head(x)) &&
        al_truthy(&(xa_proper_list_p(x))) &&
        (xa_bi_name(head(x).to_string()) == "list") &&
        al_truthy(&(xa_gtyp_unshadowed_bi_p(head(x).to_string(), env, state)))) {
        xa_list_len(tail(x))
    } else {
        None
    }
}

/// Explicit-stack test for effect information anywhere inside an instantiated type term: a function type
/// carrying a non-empty effect annotation, or a bare effect argument. Only such a slot needs the precise
/// closed union below; every other slot keeps the gradual `any` the checker already produced, so inference
/// elsewhere is untouched.
pub fn xa_gtyp_type_has_eff_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let t0 = head(stk);
        let rem = tail(stk);
        if pairp(t0).is_none() {
            xa_gtyp_type_has_eff_p(rem)
        } else if (head(t0) == "eff") {
            true
        } else if ((head(t0) == "fn") && al_truthy(&(xa_gtyp_eff_nonempty_p(xa_gtyp_fn_eff(t0))))) {
            true
        } else {
            xa_gtyp_type_has_eff_p(cons(head(t0), cons(tail(t0), rem)))
        }
    }
}

/// Reports whether a parsed `("eff" mask evars)` record constrains anything at all (a capability bit or an
/// effect variable); `!pure` and a missing annotation both constrain nothing.
pub fn xa_gtyp_eff_nonempty_p(ef: Val) -> Val {
    (pairp(ef) && ((!(nth(1, ef) == 0)) || pairp(nth(2, ef))))
}

/// Slot-`idx` raw field type of every ADT variant, instantiated under `tmap`; `nil` when any variant lacks
/// that slot, because then the read says nothing at all about the value.
pub fn xa_gtyp_adt_slot_types(vars: Val, idx: Val, tmap: Val, st0: Val, acc: Val) -> Val {
    if vars.is_none() {
        reverse(acc)
    } else if pairp(head(vars)).is_none() {
        None
    } else if (xa_list_len(tail(head(vars))) < idx) {
        None
    } else {
        xa_gtyp_adt_slot_types(tail(vars), idx, tmap, st0, cons(xa_gtyp_raw_eval(nth((idx - 1), tail(head(vars))), tmap, st0, None), acc))
    }
}

/// Type of `(at adt idx)` when the variant is not statically known: the closed union of that slot across
/// every variant, so a callback read out of an effect-parameterized ADT keeps its effect instead of
/// decaying to gradual `any` and smuggling the capability past the checker. Slots that carry no effect at
/// all stay `any`, exactly as before, because `match` already refines them far more precisely.
pub fn xa_gtyp_adt_slot_type(vars: Val, idx: Val, tmap: Val, st0: Val) -> Val {
    let ts = xa_gtyp_adt_slot_types(vars, idx, tmap, st0, None);
    if (ts.is_none() || xa_gtyp_type_has_eff_p(ts).is_none()) {
        None
    } else {
        xa_gtyp_mk_or(ts)
    }
}

/// Tests whether a dereferenced type can never hold a flat vector, tuple, struct or ADT value (the only values the
/// runtime `vec-len` accepts), so the call is rejected statically; unknown and rigid types stay gradual.
pub fn xa_gtyp_nonvec_known_p(t0: Val) -> Val {
    if stringp(t0) {
        (!((t0 == "vec") ||
            (t0 == "__err__") ||
            (t0 == "__het__") ||
            al_truthy(&(xa_typ_is_struct_p(t0)))))
    } else if (pairp(t0) && (head(t0) == "fn")) {
        true
    } else if (pairp(t0) && ((head(t0) == "g") || (head(t0) == "m"))) {
        xa_str_in(nth(1, t0), "list", "pair", "map", "pvec", "future", "pid")
    } else if (pairp(t0) && (head(t0) == "h")) {
        (!(nth(1, t0) == "vec"))
    } else if al_truthy(&(xa_gtyp_vn_p(t0))) {
        (!(nth(1, t0) == "vec"))
    } else {
        None
    }
}

/// Tests whether a dereferenced type (or a nullable type's payload) is a scalar, function, future or pid, or a closed
/// union with such a member, which the runtime `len` may reject; strings, slices, lists, maps, vectors and packed
/// vectors stay legal.
pub fn xa_gtyp_nolen_known_p(t0: Val) -> Val {
    if (pairp(t0) && (head(t0) == "?")) {
        xa_gtyp_nolen_known_p(nth(1, t0))
    } else if stringp(t0) {
        xa_str_in(
            t0,
            "i64",
            "f64",
            "bool",
            "sym",
            "strbuf",
            "ext-bytes",
            "mut-bytes",
            "pid",
            "fn",
            "future"
        )
    } else if (pairp(t0) && (head(t0) == "fn")) {
        true
    } else if (pairp(t0) && ((head(t0) == "g") || (head(t0) == "m"))) {
        xa_str_in(nth(1, t0), "future", "pid")
    } else if al_truthy(&(xa_gtyp_or_p(t0))) {
        xa_gtyp_or_non_len_p(nth(1, t0))
    } else {
        None
    }
}

/// Tests whether a dereferenced type is a scalar, function, future, pid or map, or a closed union with a member the
/// runtime `at` never indexes (see `xa-gtyp-or-non-idx-p`); strings, slices, lists, pairs, vectors and packed
/// vectors stay legal.
pub fn xa_gtyp_noidx_known_p(t0: Val) -> Val {
    if stringp(t0) {
        xa_str_in(
            t0,
            "i64",
            "f64",
            "bool",
            "sym",
            "strbuf",
            "ext-bytes",
            "mut-bytes",
            "pid",
            "fn",
            "future",
            "map"
        )
    } else if (pairp(t0) && (head(t0) == "fn")) {
        true
    } else if (pairp(t0) && ((head(t0) == "g") || (head(t0) == "m"))) {
        xa_str_in(nth(1, t0), "map", "future", "pid")
    } else if al_truthy(&(xa_gtyp_or_p(t0))) {
        xa_gtyp_or_non_idx_p(nth(1, t0))
    } else {
        None
    }
}

/// Tests whether the module runs full generic checking (`--strict-types` or any parameterized annotation), where a
/// builtin argument of a statically known wrong kind is rejected instead of left to the runtime check; untyped
/// modules stay gradual even when inference derives a precise type.
pub fn xa_gtyp_gen_ctx_p(state: Val) -> Val {
    (!((xa_sb_has_p(" ?has_gen", state[3])).is_none()))
}

/// Infers element/field types of `vec-ref`/`at`, handling `(tuple T1 ... TN)` constant-index bounds and slot types,
/// rejecting nullable `(? T)` and `pvec` (and non-vec targets on `vec-ref`), plus structs/ADTs/containers.
pub fn xa_gtyp_eval_vecref(hn: Val, args_orig: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let st0 = state[3];
    let arg0 = head(args_orig);
    let idx = nth(1, args_orig);
    let t0 = xa_gtyp_deref(head(arg_vals), head(dyn_));
    let _dop = xa_trdyn_opaque_chk(hn, t0, state);
    if (t0 == "__err__") {
        cons("__err__", dyn_)
    } else if al_truthy(&(xa_gtyp_is_pvec_type_p(t0))) {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat(" does not support pvec (use pvec-ref), got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))))));
    } else if (pairp(t0) && (head(t0) == "?")) {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat(" expected non-nullable container, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))))));
    } else if al_truthy(&(xa_gtyp_vn_p(t0))) {
        if ((hn == "vec-ref") && (nth(1, t0) == "vec").is_none()) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to vec-ref expected vec, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))));
        } else {
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
            let _b = xa_gtyp_chk_vecn_idx(
                hn,
                (if al_truthy(&(xa_gtyp_vn_inferred_p(t0))) { None } else { idx }),
                nth(3, t0),
                state
            );
            cons(xa_gtyp_resolve_eval(nth(2, t0), head(dyn1), None), dyn1)
        }
    } else if (pairp(t0) && (head(t0) == "g") && (nth(1, t0) == "tuple")) {
        xa_gtyp_eval_vecref_tuple(hn, idx, nth(2, t0), arg_vals, state, dyn_)
    } else if (pairp(t0) && (head(t0) == "g") && (xa_list_len(nth(2, t0)) == 1) && (nth(1, t0) == "vec")) {
        let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
        cons(xa_gtyp_resolve_eval(head(nth(2, t0)), head(dyn1), None), dyn1)
    } else if (pairp(t0) && (head(t0) == "g") && (xa_list_len(nth(2, t0)) == 1) && (nth(1, t0) == "list")) {
        if (hn == "at") {
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
            cons(xa_gtyp_resolve_eval(head(nth(2, t0)), head(dyn1), None), dyn1)
        } else {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to vec-ref expected vec, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))));
        }
    } else if (pairp(t0) && (head(t0) == "h")) {
        if ((nth(1, t0) == "vec") || ((hn == "at") && (nth(1, t0) == "list"))) {
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
            let lits = xa_nth_safe(2, t0);
            xa_gtyp_vecref_neg_chk(
                hn,
                t0,
                idx,
                state,
                if ((nth(1, t0) == "vec") && pairp(lits) && numberp(idx) && (!f64p(idx))) {
                    {
                        let n = xa_list_len(lits);
                        let ridx = (if (idx < 0) { (n + idx) } else { idx });
                        if ((ridx >= 0) && (ridx < n)) {
                            cons(xa_gtyp_resolve_eval(nth(ridx, lits), head(dyn1), None), dyn1)
                        } else {
                            cons(None, dyn1)
                        }
                    }
                } else {
                    xa_gtyp_vecref_het_dyn(lits, state, dyn1)
                }
            )
        } else {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat(" expected vec, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))))));
        }
    } else if ((hn == "at") && (t0 == "nil")) {
        let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
        cons("nil", dyn1)
    } else if (t0 == "vec") {
        let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
        xa_gtyp_vecref_neg_chk(hn, t0, idx, state, cons(None, dyn1))
    } else if al_truthy(&(xa_gtyp_vec_tp_p(t0))) {
        let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
        xa_gtyp_vecref_neg_chk(
            hn,
            t0,
            idx,
            state,
            cons((if al_truthy(&(state[10])) { xa_gtyp_tp_elem(t0, "#e") } else { None }), dyn1)
        )
    } else if (stringp(xa_gtyp_tp_ref_kind(t0)) && al_truthy(&(xa_typ_is_struct_p(xa_gtyp_tp_ref_kind(t0))))) {
        let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
        let rk = xa_gtyp_tp_ref_kind(t0);
        if (numberp(idx) && (idx >= 1)) {
            let tm = xa_sb_get_val(
                concat(" ?typmeta:", (&rk[7..rk.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                st0
            );
            if ((!tm.is_none()) && (nth(3, tm)).is_none() && (idx <= xa_list_len(nth(2, tm)))) {
                cons(xa_gtyp_raw_eval(nth((idx - 1), nth(2, tm)), xa_gtyp_tm_own_tmap(tm), st0, None), dyn1)
            } else {
                cons(xa_gtyp_norm_base(xa_typ_st_field(rk, idx, st0)), dyn1)
            }
        } else {
            xa_gtyp_vecref_neg_chk(
                hn,
                t0,
                idx,
                state,
                cons((if al_truthy(&(state[10])) { xa_gtyp_tp_elem(t0, "#e") } else { None }), dyn1)
            )
        }
    } else if ((hn == "at") && (xa_gtyp_tp_ref_kind(t0) == "pair")) {
        let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
        xa_gtyp_vecref_neg_chk(
            hn,
            t0,
            idx,
            state,
            cons((if al_truthy(&(state[10])) { xa_gtyp_tp_elem(t0, "#e") } else { None }), dyn1)
        )
    } else if ((hn == "at") &&
        al_truthy(&(xa_str_in(
            xa_gtyp_tp_ref_kind(t0),
            "nil",
            "str",
            "slice",
            "i64-vec",
            "f64-vec",
            "f32-vec",
            "i32-vec",
            "u8-vec"
        )))) {
        let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
        let rk = xa_gtyp_tp_ref_kind(t0);
        if (rk == "nil") {
            cons("nil", dyn1)
        } else {
            xa_gtyp_eval_vecref_prim(rk, dyn1)
        }
    } else if (pairp(t0) && (head(t0) == "tp")) {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat((if (hn == "at") { " expected indexable, got " } else { " expected vec, got " }), xa_gtyp_fmt_eval(t0, head(dyn_), None)))))));
    } else if ((hn == "at") &&
        ((pairp(t0) && (head(t0) == "fn")) ||
            al_truthy(&(xa_gtyp_no_len_p(t0))) ||
            (al_truthy(&(xa_gtyp_or_p(t0))) && al_truthy(&(xa_gtyp_or_non_len_p(nth(1, t0))))) ||
            (al_truthy(&(xa_gtyp_noidx_known_p(t0))) && al_truthy(&(xa_gtyp_gen_ctx_p(state)))))) {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to at expected str, list, vec, typed vec, or slice, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))));
    } else if ((hn == "vec-ref") &&
        ((pairp(t0) && (head(t0) == "fn")) ||
            (pairp(t0) &&
                ((head(t0) == "g") || (head(t0) == "m")) &&
                al_truthy(&(xa_str_in(nth(1, t0), "map", "pair", "future", "pid")))) ||
            (al_truthy(&(xa_gtyp_or_p(t0))) && al_truthy(&(xa_gtyp_or_non_vec_p(nth(1, t0))))) ||
            (stringp(t0) && (!al_truthy(&(xa_typ_is_struct_p(t0))))))) {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to vec-ref expected vec, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))));
    } else if (numberp(idx) && (idx >= 1)) {
        xa_gtyp_eval_vecref_slot(hn, arg0, idx, t0, args_orig, arg_vals, env, st0, state, dyn_)
    } else {
        let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
        if al_truthy(&(xa_gtyp_or_p(t0))) {
            xa_gtyp_eval_vecref_or(hn, nth(1, t0), t0, idx, args_orig, arg_vals, env, state, dyn1)
        } else {
            xa_gtyp_vecref_nom_dyn(hn, t0, idx, state, dyn1)
        }
    }
}

/// Preserves a nominal struct only for a literal, in-bounds data slot and a value compatible with its field.
/// `vec any` carries no nominal type or field information, including for ADTs whose variant is unknown, and is also
/// the result when the field's type has a bottom slot (a phantom type argument) the stored value may fill.
pub fn xa_gtyp_eval_vecset_struct(hn: Val, tp: Val, name: Val, targs: Val, idx: Val, tidx: Val, tval: Val, state: Val, dyn_: Val) -> Val {
    let st0 = state[3];
    let tm = xa_sb_get_val(concat(" ?typmeta:", name), st0);
    let _seal = (if tm.is_none() { true } else { xa_ref_vecset_seal(hn, name) });
    let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![tidx], vec!["i64"], state, dyn_);
    let wide = vec!["g", "vec", vec![None]];
    if ((!tm.is_none()) &&
        (nth(3, tm)).is_none() &&
        numberp(idx) &&
        al_truthy(&(xa_fixnum_fits(idx))) &&
        (idx >= 1) &&
        (idx <= xa_list_len(nth(2, tm)))) {
        let tmap = xa_gtyp_bind_tmap(nth(1, tm), targs, None);
        let expf = xa_gtyp_raw_eval(nth((idx - 1), nth(2, tm)), tmap, st0, None);
        if ((!((xa_gtyp_deref(expf, head(dyn1))).is_none())) &&
            (xa_gtyp_deref(tval, head(dyn1))).is_none()) {
            cons(wide, dyn1)
        } else {
            let dyn2 = xa_gtyp_chk_arg_pairs(hn, vec![tval], vec![expf], state, dyn1);
            cons(
                if al_truthy(&(xa_gtyp_has_bot_p(expf, head(dyn2)))) {
                    wide
                } else {
                    xa_gtyp_resolve_eval(tp, head(dyn2), None)
                },
                dyn2
            )
        }
    } else {
        cons(wide, dyn1)
    }
}

/// Explicit-stack strict-fit check for variable-index tuple updates: ensures `tval` does not rely on gradual `any` or
/// unparameterized container wildcards (`vec`, `list`, `fn`, `(vec any)`, etc.) to satisfy a more specific slot type.
pub fn xa_gtyp_slot_strict_fit_p(stk: Val, subst: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let pr = head(stk);
        let rem = tail(stk);
        let a = xa_gtyp_deref(head(pr), subst);
        let b = xa_gtyp_deref(tail(pr), subst);
        if (b.is_none() || (b == "__err__") || (a == "__err__")) {
            xa_gtyp_slot_strict_fit_p(rem, subst)
        } else if a.is_none() {
            None
        } else if (pairp(a) && (head(a) == "uv")) {
            xa_gtyp_slot_strict_fit_p(rem, subst)
        } else if (pairp(b) && (head(b) == "uv")) {
            xa_gtyp_slot_strict_fit_p(rem, subst)
        } else if (pairp(a) && (head(a) == "u")) {
            xa_gtyp_slot_strict_fit_p(cons(cons(nth(1, a), b), cons(cons(nth(2, a), b), rem)), subst)
        } else if (pairp(b) && (head(b) == "u")) {
            xa_gtyp_slot_strict_fit_p(cons(cons(a, nth(1, b)), cons(cons(a, nth(2, b)), rem)), subst)
        } else if (pairp(b) && (head(b) == "?")) {
            if (a == "nil") {
                xa_gtyp_slot_strict_fit_p(rem, subst)
            } else if (pairp(a) && (head(a) == "?")) {
                xa_gtyp_slot_strict_fit_p(cons(cons(nth(1, a), nth(1, b)), rem), subst)
            } else {
                xa_gtyp_slot_strict_fit_p(cons(cons(a, nth(1, b)), rem), subst)
            }
        } else if (pairp(a) && (head(a) == "?")) {
            None
        } else if (stringp(a) && pairp(b) && ((head(b) == "g") || (head(b) == "m") || (head(b) == "fn"))) {
            if ((a == "nil") && (head(b) == "g") && (nth(1, b) == "list")) {
                xa_gtyp_slot_strict_fit_p(rem, subst)
            } else if (al_truthy(&(xa_typ_is_struct_p(a))) &&
                (head(b) == "g") &&
                (nth(1, b) == "vec") &&
                (xa_list_len(nth(2, b)) == 1) &&
                (xa_gtyp_deref(head(nth(2, b)), subst)).is_none()) {
                xa_gtyp_slot_strict_fit_p(rem, subst)
            } else {
                None
            }
        } else if (pairp(a) && (head(a) == "h") && pairp(b) && (head(b) == "g")) {
            if ((nth(1, a) == "vec") && (nth(1, b) == "tuple")) {
                let lits = xa_nth_safe(2, a);
                let es = nth(2, b);
                if (pairp(lits) && (xa_list_len(lits) == xa_list_len(es))) {
                    xa_gtyp_slot_strict_fit_p(xa_gtyp_push_pairs(lits, es, rem), subst)
                } else {
                    None
                }
            } else if ((nth(1, a) == nth(1, b)) &&
                (xa_list_len(nth(2, b)) == 1) &&
                (xa_gtyp_deref(head(nth(2, b)), subst)).is_none()) {
                xa_gtyp_slot_strict_fit_p(rem, subst)
            } else {
                None
            }
        } else if (pairp(a) && (head(a) == "fn") && pairp(b) && (head(b) == "fn")) {
            if (xa_list_len(nth(1, a)) == xa_list_len(nth(1, b))) {
                xa_gtyp_slot_strict_fit_p(cons(cons(nth(2, a), nth(2, b)), xa_gtyp_push_pairs(nth(1, b), nth(1, a), rem)), subst)
            } else {
                None
            }
        } else if (pairp(a) &&
            pairp(b) &&
            ((head(a) == "g") || (head(a) == "m")) &&
            ((head(b) == "g") || (head(b) == "m"))) {
            if ((nth(1, a) == nth(1, b)) && (xa_list_len(nth(2, a)) == xa_list_len(nth(2, b)))) {
                xa_gtyp_slot_strict_fit_p(xa_gtyp_push_g_args(nth(1, a), xa_gtyp_inv_mode(nth(1, a)), nth(2, a), nth(2, b), subst, 0, rem), subst)
            } else if ((nth(1, a) == "vec") && (nth(1, b) == "tuple")) {
                let lits = xa_nth_safe(3, a);
                let es = nth(2, b);
                if (pairp(lits) && (xa_list_len(lits) == xa_list_len(es))) {
                    xa_gtyp_slot_strict_fit_p(xa_gtyp_push_pairs(lits, es, rem), subst)
                } else {
                    None
                }
            } else if ((nth(1, a) == "tuple") && (nth(1, b) == "vec") && (xa_list_len(nth(2, b)) == 1)) {
                xa_gtyp_slot_strict_fit_p(xa_gtyp_push_all_to_one(nth(2, a), head(nth(2, b)), rem), subst)
            } else if ((nth(1, a) == "pair") &&
                (xa_list_len(nth(2, a)) == 2) &&
                (nth(1, b) == "list") &&
                (xa_list_len(nth(2, b)) == 1)) {
                xa_gtyp_slot_strict_fit_p(cons(cons(nth(0, nth(2, a)), nth(0, nth(2, b))), cons(cons(nth(1, nth(2, a)), b), rem)), subst)
            } else {
                None
            }
        } else {
            xa_gtyp_slot_strict_fit_p(rem, subst)
        }
    }
}

/// Non-constant-index `vec-set`/`put` on a tuple: `(t . dyn')` when the value strictly fits every slot type without
/// gradual wildcard downcasting (so no slot can be silently retyped), else `(nil . dyn)` to widen to `(vec any)`.
pub fn xa_gtyp_fits_all_slots(ts: Val, tval: Val, dyn_: Val) -> Val {
    if ts.is_none() {
        cons(true, dyn_)
    } else if (xa_gtyp_slot_strict_fit_p(vec![cons(tval, head(ts))], head(dyn_))).is_none() {
        cons(None, dyn_)
    } else {
        let ur = xa_gtyp_compat_one(tval, xa_gtyp_bot_exp(tval, head(ts), head(dyn_)), dyn_);
        if al_truthy(&(head(ur))) {
            xa_gtyp_fits_all_slots(tail(ts), tval, tail(ur))
        } else {
            cons(None, dyn_)
        }
    }
}

/// Obligations a vector update keeps: those of the container `t0` (a heterogeneous vector's own, a tuple's obligated
/// slots, or `t0` itself, as a type parameter marked owing one in a generic re-check) and of the stored value `tval`
/// (`xa-gtyp-het-obl-collect`); nil when none owes a negative effect claim.
pub fn xa_gtyp_vecset_obl(t0: Val, tval: Val, subst: Val) -> Val {
    let own = (if (pairp(t0) && (head(t0) == "h")) { xa_gtyp_het_own_obl(t0, subst) } else { (if (pairp(t0) && (head(t0) == "g") && (nth(1, t0) == "tuple")) { xa_gtyp_het_obl_collect(nth(2, t0), subst, None) } else { xa_gtyp_het_obl_collect(vec![t0], subst, None) }) });
    xa_gtyp_het_obl_union(own, xa_gtyp_het_obl_collect(vec![tval], subst, None))
}

/// Type of a `vec-set`/`put` that widens `t0` to the bare vector `wide`: an element-less heterogeneous vector owing
/// the obligations `xa-gtyp-vecset-obl` collects, so `(vec-set (vec 1 "a") 0 pure-g)` reads back no `any`.
pub fn xa_gtyp_vecset_widen(t0: Val, tval: Val, wide: Val, subst: Val) -> Val {
    let obl = xa_gtyp_vecset_obl(t0, tval, subst);
    if pairp(obl) {
        xa_gtyp_mk_h("vec", None, obl)
    } else {
        wide
    }
}

/// First type of `ts` owing a negative effect obligation (`xa-gtyp-eff-claim-neg-p`), else nil.
pub fn xa_gtyp_first_neg(ts: Val, subst: Val) -> Val {
    if ts.is_none() {
        None
    } else if al_truthy(&(xa_gtyp_eff_claim_neg_p(head(ts), subst))) {
        head(ts)
    } else {
        xa_gtyp_first_neg(tail(ts), subst)
    }
}

/// Refuses a container update `hn` storing the types `ts` into a slot of type `r` when one of them owes a negative
/// effect obligation that `r` does not (a bare `map`, an `any` container or a `"__het__"` slot reads it back as `any`).
/// A slot demanding bottom where the obligation was owed accepts nothing there, so it stands (`xa-gtyp-join-keep-neg`).
pub fn xa_gtyp_neg_kept_chk(hn: Val, ts: Val, r: Val, state: Val, subst: Val) -> Val {
    let bad = xa_gtyp_first_neg(ts, subst);
    if (bad.is_none() ||
        al_truthy(&(xa_gtyp_eff_claim_neg_p(r, subst))) ||
        al_truthy(&(xa_gtyp_bot_pos_loop(vec![cons(r, None)], subst, 0, None)))) {
        true
    } else {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": ", concat(hn, concat(" would widen ", concat(xa_gtyp_fmt_eval(bad, subst, None), ", which owes an effect obligation, to any (give the container a precise element type)")))))));
    }
}

/// Answer `res` (`(type . dyn)`) of a container update `hn` storing `ts`, checked by `xa-gtyp-neg-kept-chk` against
/// the answer's own type (an `"__err__"` answer stands).
pub fn xa_gtyp_upd_keep_neg(hn: Val, ts: Val, res: Val, state: Val) -> Val {
    if ((head(res) == "__err__") || al_truthy(&(xa_gtyp_has_err_p(ts)))) {
        res
    } else {
        let _k = xa_gtyp_neg_kept_chk(hn, ts, head(res), state, head(tail(res)));
        res
    }
}

/// True when a type of `ts` is the diverging `"__err__"`: the update never returns, so nothing is stored.
pub fn xa_gtyp_has_err_p(ts: Val) -> Val {
    if ts.is_none() {
        None
    } else if (head(ts) == "__err__") {
        true
    } else {
        xa_gtyp_has_err_p(tail(ts))
    }
}

/// Record-site answer `res`: a `put`/`map-put`/`map-merge` is checked by `xa-gtyp-upd-keep-neg` over every argument, so
/// a record widened to a bare `map` keeps no obligation it cannot owe, and a `get`/`get-or` read (dynamic key into an
/// open record) by `xa-gtyp-neg-kept-chk` over the record and default, so neither is read back as `any`.
pub fn xa_gtyp_rec_upd_keep_neg(hn: Val, arg_vals: Val, res: Val, state: Val) -> Val {
    if al_truthy(&(xa_str_in(hn, "put", "map-put", "map-merge"))) {
        xa_gtyp_upd_keep_neg(hn, arg_vals, res, state)
    } else if (al_truthy(&(xa_str_in(hn, "get", "map-get", "get-or", "map-get-or"))) && head(res).is_none()) {
        let _k = xa_gtyp_neg_kept_chk(hn, cons(head(arg_vals), tail(tail(arg_vals))), head(res), state, head(tail(res)));
        res
    } else {
        res
    }
}

/// `xa-gtyp-put-inferred-map` with each new key and value slot checked (`xa-gtyp-neg-kept-chk`) against the stored
/// key or value and the builder's old slot, so neither obligation is widened to `"__het__"`.
pub fn xa_gtyp_put_inferred_map_chk(hn: Val, margs: Val, tk: Val, tv: Val, state: Val, dyn_: Val) -> Val {
    let res = xa_gtyp_put_inferred_map(margs, tk, tv, dyn_, state[10]);
    let r = head(res);
    let subst = head(tail(res));
    let sl = if (pairp(r) && al_truthy(&(xa_str_in(head(r), "m", "g"))) && (xa_list_len(nth(2, r)) == 2)) {
        nth(2, r)
    } else {
        vec![r, r]
    };
    let _k = xa_gtyp_neg_kept_chk(hn, vec![tk, nth(0, margs)], nth(0, sl), state, subst);
    let _v = xa_gtyp_neg_kept_chk(hn, vec![tv, nth(1, margs)], nth(1, sl), state, subst);
    res
}

/// `map-merge` of two inferred map builders with slot types `a0`/`a1` (key, value): joins each slot (`"__het__"`
/// when the join fails) and refuses (`xa-gtyp-neg-kept-chk`) a slot whose join drops an obligation one side owes.
pub fn xa_gtyp_merge_inferred_maps(hn: Val, a0: Val, a1: Val, state: Val, dyn_: Val) -> Val {
    let jk = xa_gtyp_join2_strict(nth(0, a0), nth(0, a1), dyn_, true);
    let nk = if (head(jk).is_none() || al_truthy(&(xa_gtyp_ja_p(head(jk))))) {
        "__het__"
    } else {
        head(jk)
    };
    let dyn1 = tail(jk);
    let jv = xa_gtyp_join2_strict(nth(1, a0), nth(1, a1), dyn1, true);
    let nv = if (head(jv).is_none() || al_truthy(&(xa_gtyp_ja_p(head(jv))))) {
        "__het__"
    } else {
        head(jv)
    };
    let dyn2 = tail(jv);
    let _k = xa_gtyp_neg_kept_chk(hn, vec![nth(0, a0), nth(0, a1)], nk, state, head(dyn2));
    let _v = xa_gtyp_neg_kept_chk(hn, vec![nth(1, a0), nth(1, a1)], nv, state, head(dyn2));
    cons(xa_gtyp_resolve_eval(vec!["m", "map", vec![nk, nv]], head(dyn2), None), dyn2)
}

/// Types `vec-set`/`put` updates by collection kind, checking parameterized element types and struct fields; an updated
/// element, slot, key or value type keeps its bottom slots filled from the stored value (`xa-gtyp-bot-keep`).
pub fn xa_gtyp_eval_vecset(hn: Val, args_orig: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    let t0 = xa_gtyp_deref(nth(0, arg_vals), head(dyn_));
    let _dop = xa_trdyn_opaque_chk(hn, t0, state);
    let _useal = xa_ref_vecset_or_seal(hn, t0, state[3]);
    let idx = nth(1, args_orig);
    let t1 = nth(1, arg_vals);
    let tval = nth(2, arg_vals);
    if (t0 == "__err__") {
        cons("__err__", dyn_)
    } else if al_truthy(&(xa_gtyp_is_pvec_type_p(t0))) {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat(" does not support pvec (use pvec-set), got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))))));
    } else if (pairp(t0) && (head(t0) == "?")) {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat(" expected non-nullable container, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))))));
    } else if al_truthy(&(xa_gtyp_vn_p(t0))) {
        let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![t1], vec!["i64"], state, dyn_);
        let _b = xa_gtyp_chk_vecn_idx(
            hn,
            (if al_truthy(&(xa_gtyp_vn_inferred_p(t0))) { None } else { idx }),
            nth(3, t0),
            state
        );
        let dyn2 = xa_gtyp_chk_arg_pairs(hn, vec![tval], vec![xa_gtyp_bot_exp(tval, nth(2, t0), head(dyn1))], state, dyn1);
        if ((hn == "vec-set") && (nth(1, t0) == "vec").is_none()) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to vec-set expected vec, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))));
        } else {
            cons(
                xa_gtyp_resolve_eval(
                    xa_gtyp_mk_vn_k(
                        nth(1, t0),
                        xa_gtyp_bot_keep(tval, nth(2, t0), head(dyn2)),
                        nth(3, t0),
                        xa_nth_safe(4, t0)
                    ),
                    head(dyn2),
                    None
                ),
                dyn2
            )
        }
    } else if (pairp(t0) && (head(t0) == "g") && (nth(1, t0) == "tuple")) {
        xa_gtyp_eval_vecset_tuple(hn, t0, idx, t1, tval, state, dyn_)
    } else if (pairp(t0) && (head(t0) == "g") && (xa_list_len(nth(2, t0)) == 1) && (nth(1, t0) == "vec")) {
        let el0 = head(nth(2, t0));
        let dyn2 = xa_gtyp_chk_arg_pairs(hn, vec![t1, tval], vec!["i64", xa_gtyp_bot_exp(tval, el0, head(dyn_))], state, dyn_);
        let mr = xa_gtyp_strict_pid_merge2(tval, el0, el0, dyn2, state[10]);
        cons(vec!["g", "vec", vec![head(mr)]], tail(mr))
    } else if ((t0 == "vec") || (pairp(t0) && (head(t0) == "h") && (nth(1, t0) == "vec"))) {
        xa_gtyp_vecset_het_arm(hn, t0, t1, tval, state, dyn_)
    } else if (al_truthy(&(xa_gtyp_vec_tp_p(t0))) ||
        (stringp(xa_gtyp_tp_ref_kind(t0)) && al_truthy(&(xa_typ_is_struct_p(xa_gtyp_tp_ref_kind(t0)))))) {
        let dyn2 = xa_gtyp_chk_arg_pairs(hn, vec![t1], vec!["i64"], state, dyn_);
        cons(
            if al_truthy(&(state[10])) {
                xa_gtyp_tp_derived(t0, "#s", "vec")
            } else {
                xa_gtyp_vecset_widen(t0, tval, vec!["g", "vec", vec![None]], head(dyn2))
            },
            dyn2
        )
    } else if (pairp(t0) && (head(t0) == "m") && (nth(1, t0) == "map") && (xa_list_len(nth(2, t0)) == 2)) {
        if (hn == "put") {
            xa_gtyp_put_inferred_map_chk(hn, nth(2, t0), t1, tval, state, dyn_)
        } else {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to vec-set expected vec, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))));
        }
    } else if (pairp(t0) && (head(t0) == "g") && (nth(1, t0) == "map") && (xa_list_len(nth(2, t0)) == 2)) {
        if (hn == "put") {
            let dyn2 = xa_gtyp_chk_arg_pairs(hn, vec![t1, tval], vec![
                xa_gtyp_bot_exp(t1, nth(0, nth(2, t0)), head(dyn_)),
                xa_gtyp_bot_exp(tval, nth(1, nth(2, t0)), head(dyn_))
            ], state, dyn_);
            cons(
                vec![
                    "g",
                    "map",
                    vec![
                        xa_gtyp_bot_keep(t1, nth(0, nth(2, t0)), head(dyn2)),
                        xa_gtyp_bot_keep(tval, nth(1, nth(2, t0)), head(dyn2))
                    ]
                ],
                dyn2
            )
        } else {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to vec-set expected vec, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))));
        }
    } else if (t0 == "map") {
        if (hn == "put") {
            cons("map", dyn_)
        } else {
            panic!("{}", concat("Type error in ", concat(state[0], ": argument to vec-set expected vec, got map")));
        }
    } else if ((hn == "put") && (xa_gtyp_tp_ref_kind(t0) == "map")) {
        cons(xa_gtyp_tp_derived(t0, "#p", "map"), dyn_)
    } else if ((hn == "put") && al_truthy(&(xa_gtyp_packed_vec_str_p(xa_gtyp_tp_ref_kind(t0))))) {
        let rk = xa_gtyp_tp_ref_kind(t0);
        let el = (if ((rk == "f64-vec") || (rk == "f32-vec")) { "f64" } else { "i64" });
        let dyn2 = xa_gtyp_chk_arg_pairs(hn, vec![t1, tval], vec!["i64", el], state, dyn_);
        cons(rk, dyn2)
    } else if ((t0 == "list") ||
        (t0 == "pair") ||
        (pairp(t0) && (head(t0) == "tp")) ||
        (pairp(t0) && (head(t0) == "fn")) ||
        (pairp(t0) && (head(t0) == "h") && (nth(1, t0) == "list")) ||
        (pairp(t0) &&
            (head(t0) == "g") &&
            al_truthy(&(xa_str_in(nth(1, t0), "list", "pair", "future", "pid")))) ||
        (al_truthy(&(xa_gtyp_or_p(t0))) && al_truthy(&(xa_gtyp_or_non_vec_p(nth(1, t0))))) ||
        al_truthy(&(xa_gtyp_scalar_str_p(t0)))) {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat((if (hn == "put") { " expected vec/map/packed-vec, got " } else { " expected vec, got " }), xa_gtyp_fmt_eval(t0, head(dyn_), None)))))));
    } else if al_truthy(&(xa_gtyp_or_p(t0))) {
        xa_gtyp_eval_vecset_or(hn, nth(1, t0), args_orig, arg_vals, state, dyn_)
    } else if al_truthy(&(xa_gtyp_packed_vec_str_p(t0))) {
        if (hn == "put") {
            let el = (if ((t0 == "f64-vec") || (t0 == "f32-vec")) { "f64" } else { "i64" });
            let dyn2 = xa_gtyp_chk_arg_pairs(hn, vec![t1, tval], vec!["i64", el], state, dyn_);
            cons(t0, dyn2)
        } else {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to vec-set expected vec, got ", t0))));
        }
    } else if (pairp(t0) && (head(t0) == "g")) {
        xa_gtyp_eval_vecset_struct(hn, t0, nth(1, t0), nth(2, t0), idx, t1, tval, state, dyn_)
    } else if al_truthy(&(xa_typ_is_struct_p(t0))) {
        xa_gtyp_eval_vecset_struct(hn, t0, (&t0[7..t0.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), None, idx, t1, tval, state, dyn_)
    } else {
        cons((if (hn == "vec-set") { xa_gtyp_vecset_widen(t0, tval, "vec", head(dyn_)) } else { t0 }), dyn_)
    }
}

/// Maps a non-pair, non-vector quoted atom to its static type tag (`nil` for non-fixnum bignums or unknown atoms).
pub fn xa_gtyp_quote_atom_type(x: Val) -> Val {
    if x.is_none() {
        "nil"
    } else if al_eq(x, true) {
        "bool"
    } else if f64p(x) {
        "f64"
    } else if numberp(x) {
        xa_gtyp_int_lit_type(x)
    } else if stringp(x) {
        "str"
    } else if symbolp(x) {
        "sym"
    } else {
        None
    }
}

/// Single-pass zero-frame type inference for a quoted proper list of atoms; returns `'fallback` if any element is
/// compound (`pairp`/`vecp`) or the list is improper.
pub fn xa_gtyp_quote_flat_list(cur: Val, acc: Val, hasany: Val, hds: Val) -> Val {
    if cur.is_none() {
        if (acc == "__het__") {
            if al_eq(hds, sym("bad")) {
                vec!["h", "list"]
            } else {
                vec!["h", "list", reverse(hds)]
            }
        } else if al_truthy(&(hasany)) {
            "list"
        } else {
            vec!["g", "list", vec![acc]]
        }
    } else if (!pairp(cur)) {
        sym("fallback")
    } else {
        let el = head(cur);
        if (pairp(el) || vecp(el)) {
            sym("fallback")
        } else {
            let t1 = xa_gtyp_quote_atom_type(el);
            let nhds = (if al_eq(hds, sym("bad")) { sym("bad") } else { (if t1.is_none() { sym("bad") } else { (if al_truthy(&(xa_str_in_list_p(t1, hds))) { hds } else { cons(t1, hds) }) }) });
            if al_eq(acc, sym("init")) {
                xa_gtyp_quote_flat_list(tail(cur), t1, t1.is_none(), nhds)
            } else if (acc == "__het__") {
                xa_gtyp_quote_flat_list(tail(cur), "__het__", hasany, nhds)
            } else if t1.is_none() {
                xa_gtyp_quote_flat_list(tail(cur), acc, true, nhds)
            } else if acc.is_none() {
                xa_gtyp_quote_flat_list(tail(cur), t1, true, nhds)
            } else if (acc == t1) {
                xa_gtyp_quote_flat_list(tail(cur), acc, hasany, nhds)
            } else if (acc == "nil") {
                xa_gtyp_quote_flat_list(tail(cur), xa_gtyp_mk_opt_k(t1, true), hasany, nhds)
            } else if (t1 == "nil") {
                xa_gtyp_quote_flat_list(tail(cur), xa_gtyp_mk_opt_k(acc, true), hasany, nhds)
            } else if (pairp(acc) && (head(acc) == "?") && (nth(1, acc) == t1)) {
                xa_gtyp_quote_flat_list(tail(cur), acc, hasany, nhds)
            } else {
                xa_gtyp_quote_flat_list(tail(cur), "__het__", hasany, nhds)
            }
        }
    }
}

/// Incrementally tracks distinct closed element types for heterogeneous quoted lists up to `xa-gtyp-or-lim`.
pub fn xa_gtyp_quote_add_hds(val: Val, subst: Val, hds: Val, hn: Val) -> Val {
    if al_eq(hds, sym("bad")) {
        cons(sym("bad"), hn)
    } else {
        let d = (if subst.is_none() { val } else { xa_gtyp_deref(val, subst) });
        if d.is_none() {
            cons(sym("bad"), hn)
        } else if al_truthy(&(xa_gtyp_or_member_p(d, hds))) {
            cons(hds, hn)
        } else if (hn >= xa_gtyp_or_lim()) {
            cons(sym("bad"), hn)
        } else if ((!stringp(d)) && (xa_gtyp_het_closed_p(vec![d], subst, 0)).is_none()) {
            cons(sym("bad"), hn)
        } else {
            cons(cons(d, hds), al_wrap((hn + 1)))
        }
    }
}

/// Widened, vec-tp-stripped and dereferenced form in which a quoted list element (or the running join) is joined.
pub fn xa_gtyp_quote_wd(val: Val, subst: Val) -> Val {
    xa_sym_widen_deep(xa_gtyp_strip_vec_tp(xa_gtyp_deref(val, subst)))
}

/// One incremental join step matching `xa-gtyp-join-list-loop` for a quoted proper list element already widened to
/// `d2` (xa-gtyp-quote-wd); `acc` is never `"__het__"` here. Returns `(nacc nhasany ndyn)`.
pub fn xa_gtyp_quote_join1(acc: Val, hasany: Val, d2: Val, dyn_: Val) -> Val {
    let subst = head(dyn_);
    if al_eq(acc, sym("init")) {
        vec![d2, d2.is_none(), dyn_]
    } else if (d2 == "__err__") {
        vec![acc, hasany, dyn_]
    } else if (acc == "__err__") {
        vec![d2, hasany, dyn_]
    } else if d2.is_none() {
        vec![acc, true, dyn_]
    } else if acc.is_none() {
        vec![d2, true, dyn_]
    } else {
        let d1 = xa_gtyp_quote_wd(acc, subst);
        if ((d1 == "nil") && (d2 == "nil")) {
            vec!["nil", hasany, dyn_]
        } else if (d1 == "nil") {
            vec![xa_gtyp_mk_opt_k(d2, true), hasany, dyn_]
        } else if (d2 == "nil") {
            vec![xa_gtyp_mk_opt_k(d1, true), hasany, dyn_]
        } else if (((pairp(d1) && (head(d1) == "uv")) || (pairp(d2) && (head(d2) == "uv"))) && (!(d1 == d2))) {
            vec![d1, true, dyn_]
        } else if (d1 == d2) {
            vec![d1, hasany, dyn_]
        } else {
            let ur = xa_gtyp_unify_one(d1, d2, dyn_);
            if al_truthy(&(head(ur))) {
                let dyn1 = tail(ur);
                vec![xa_gtyp_resolve_eval(d2, head(dyn1), None), hasany, dyn1]
            } else {
                let ur2 = xa_gtyp_unify_one(d2, d1, dyn_);
                if al_truthy(&(head(ur2))) {
                    let dyn1 = tail(ur2);
                    vec![xa_gtyp_resolve_eval(d1, head(dyn1), None), hasany, dyn1]
                } else if (al_truthy(&(xa_gtyp_is_list_like_p(d1))) && al_truthy(&(xa_gtyp_is_list_like_p(d2)))) {
                    vec!["list", hasany, dyn_]
                } else if (al_truthy(&(xa_gtyp_is_vec_like_p(d1))) && al_truthy(&(xa_gtyp_is_vec_like_p(d2)))) {
                    vec!["vec", hasany, dyn_]
                } else if (al_truthy(&(xa_gtyp_typed_pids_p(d1))) && al_truthy(&(xa_gtyp_typed_pids_p(d2)))) {
                    vec![xa_gtyp_mk_or(vec![d1, d2]), hasany, dyn_]
                } else {
                    vec!["__het__", hasany, dyn_]
                }
            }
        }
    }
}

/// Explicit-stack type evaluator for quoted data literals (`'(...)`, `#(...)`, dotted pairs, atoms),
/// inferring parameterized `(list T)`/`(vec T)`/`(pair A B)` or heterogeneous `("h" C)` types with exact vector slots.
pub fn xa_gtyp_quote_eval(qv: Val, kstk: Val, dyn_: Val) -> Val {
    if qv.is_none() {
        xa_gtyp_quote_cont("nil", kstk, dyn_)
    } else if al_eq(qv, true) {
        xa_gtyp_quote_cont("bool", kstk, dyn_)
    } else if f64p(qv) {
        xa_gtyp_quote_cont("f64", kstk, dyn_)
    } else if numberp(qv) {
        xa_gtyp_quote_cont(xa_gtyp_int_lit_type(qv), kstk, dyn_)
    } else if stringp(qv) {
        xa_gtyp_quote_cont("str", kstk, dyn_)
    } else if symbolp(qv) {
        xa_gtyp_quote_cont(xa_sym_mk(qv.to_string()), kstk, dyn_)
    } else if pairp(qv) {
        if (symbolp(head(qv)) && (head(qv).to_string() == "__xa_vec_lit")) {
            let elems = tail(qv);
            if elems.is_none() {
                let gid = tail(dyn_);
                xa_gtyp_quote_cont(vec!["g", "vec", vec![vec!["uv", gid]], sym("empty")], kstk, cons(head(dyn_), (gid + 1)))
            } else {
                xa_gtyp_quote_eval(head(elems), cons(vec![0, "vec", None, tail(elems)], kstk), dyn_)
            }
        } else {
            let flat = xa_gtyp_quote_flat_list(qv, sym("init"), None, None);
            if (!(al_eq(flat, sym("fallback")))) {
                xa_gtyp_quote_cont(flat, kstk, dyn_)
            } else if al_truthy(&(xa_proper_list_p(qv))) {
                xa_gtyp_quote_eval(head(qv), cons(vec![3, sym("init"), None, None, 0, tail(qv), None], kstk), dyn_)
            } else {
                xa_gtyp_quote_eval(head(qv), cons(vec![1, tail(qv)], kstk), dyn_)
            }
        }
    } else if vecp(qv) {
        xa_gtyp_quote_cont("vec", kstk, dyn_)
    } else {
        xa_gtyp_quote_cont(None, kstk, dyn_)
    }
}

/// Lazily tracks up to `xa-gtyp-or-lim` distinct element types of a quoted list without calling `xa-gtyp-het-closed-p`
/// until a conflict actually produces `"__het__"`.
pub fn xa_gtyp_quote_add_hds_raw(val: Val, subst: Val, hds: Val, hn: Val) -> Val {
    if al_eq(hds, sym("bad")) {
        cons(sym("bad"), hn)
    } else {
        let d = xa_gtyp_deref(val, subst);
        if d.is_none() {
            cons(sym("bad"), hn)
        } else if al_truthy(&(xa_gtyp_or_member_p(d, hds))) {
            cons(hds, hn)
        } else if (hn >= xa_gtyp_or_lim()) {
            cons(sym("bad"), hn)
        } else {
            cons(cons(d, hds), al_wrap((hn + 1)))
        }
    }
}

/// Validates every lazily collected distinct element type with `xa-gtyp-het-closed-p` once a quoted list turns `"__het__"`.
pub fn xa_gtyp_quote_close_hds(xs: Val, subst: Val) -> Val {
    if xs.is_none() {
        true
    } else if (xa_gtyp_het_closed_p(vec![head(xs)], subst, 0)).is_none() {
        None
    } else {
        xa_gtyp_quote_close_hds(tail(xs), subst)
    }
}

/// Next step after a quoted list element left the running join `acc` unchanged: finish the list type or evaluate the
/// next element. `nrm` is `(subst)` once `acc` is known to be its own xa-gtyp-quote-wd form under that substitution.
pub fn xa_gtyp_quote_elem_next(acc: Val, hasany: Val, nhds: Val, nhn: Val, todo: Val, rem: Val, dyn_: Val, nrm: Val) -> Val {
    if todo.is_none() {
        xa_gtyp_quote_cont((if (acc == "__err__") { vec!["g", "list", vec![vec!["uv", tail(dyn_)]]] } else { (if (al_truthy(&(hasany)) || acc.is_none()) { "list" } else { vec!["g", "list", vec![acc]] }) }), rem, (if (acc == "__err__") { cons(head(dyn_), (tail(dyn_) + 1)) } else { dyn_ }))
    } else {
        xa_gtyp_quote_eval(head(todo), cons(vec![3, acc, hasany, nhds, nhn, tail(todo), nrm], rem), dyn_)
    }
}

/// Joins one quoted proper-list element `val` into frame `fr` = `(3 acc hasany hds hn todo nrm)`. An element whose
/// type already equals `acc`, or whose widened type does while `acc` is its own widened form (checked once per
/// substitution), keeps `acc` without a join; `"__het__"` skips widening the element.
pub fn xa_gtyp_quote_cont_elem(fr: Val, rem: Val, val: Val, dyn_: Val) -> Val {
    let acc = nth(1, fr);
    let hasany = nth(2, fr);
    let hds = nth(3, fr);
    let hn = nth(4, fr);
    let todo = nth(5, fr);
    let nrm = nth(6, fr);
    let was_het = (acc == "__het__");
    let sval = (if (al_eq(acc, sym("init")) || al_truthy(&(was_het)) || val.is_none()) { None } else { (if stringp(val) { val } else { xa_gtyp_strip_vec_tp(val) }) });
    if ((!sval.is_none()) && (sval == acc)) {
        let hr = if (al_eq(hds, sym("bad")) || al_truthy(&(xa_gtyp_or_member_p(val, hds)))) {
            cons(hds, hn)
        } else {
            xa_gtyp_quote_add_hds_raw(val, head(dyn_), hds, hn)
        };
        xa_gtyp_quote_elem_next(acc, hasany, head(hr), tail(hr), todo, rem, dyn_, nrm)
    } else {
        let subst = head(dyn_);
        let d2 = (if al_truthy(&(was_het)) { None } else { (if stringp(val) { val } else { xa_gtyp_quote_wd(val, subst) }) });
        if ((!al_truthy(&(was_het))) &&
            (!(al_eq(acc, sym("init")))) &&
            (!acc.is_none()) &&
            (!(acc == "__err__")) &&
            (d2 == acc) &&
            ((pairp(nrm) && al_eq(head(nrm), subst)) || (xa_gtyp_quote_wd(acc, subst) == acc))) {
            let hr = if al_eq(hds, sym("bad")) {
                cons(sym("bad"), hn)
            } else {
                xa_gtyp_quote_add_hds_raw(val, subst, hds, hn)
            };
            xa_gtyp_quote_elem_next(acc, hasany, head(hr), tail(hr), todo, rem, dyn_, vec![subst])
        } else {
            xa_gtyp_quote_join_elem(acc, hasany, hds, hn, todo, rem, val, dyn_, if al_truthy(&(was_het)) {
                vec!["__het__", hasany, dyn_]
            } else {
                xa_gtyp_quote_join1(acc, hasany, d2, dyn_)
            })
        }
    }
}

/// Slow path of xa-gtyp-quote-cont-elem: folds the join result `jr` of one element into the distinct-type tracking
/// and finishes the list type or evaluates the next element.
pub fn xa_gtyp_quote_join_elem(acc: Val, hasany: Val, hds: Val, hn: Val, todo: Val, rem: Val, val: Val, dyn_: Val, jr: Val) -> Val {
    let was_het = (acc == "__het__");
    let nacc = nth(0, jr);
    let nhasany = nth(1, jr);
    let dyn1 = nth(2, jr);
    let hr = (if (nacc == "__het__") { {
        let h0 = if (al_truthy(&(was_het)) ||
                al_eq(hds, sym("bad")) ||
                al_truthy(&(xa_gtyp_quote_close_hds(hds, head(dyn1))))) {
            hds
        } else {
            sym("bad")
        };
        xa_gtyp_quote_add_hds(val, head(dyn1), h0, hn)
    } } else { (if al_eq(hds, sym("bad")) { cons(sym("bad"), hn) } else { xa_gtyp_quote_add_hds_raw(val, head(dyn1), hds, hn) }) });
    let nhds = head(hr);
    let nhn = tail(hr);
    if ((nacc == "__het__") && al_eq(nhds, sym("bad"))) {
        xa_gtyp_quote_cont(vec!["h", "list"], rem, dyn1)
    } else if todo.is_none() {
        if (nacc == "__het__") {
            xa_gtyp_quote_cont(vec!["h", "list", reverse(nhds)], rem, dyn1)
        } else if (nacc == "__err__") {
            let gid = tail(dyn1);
            xa_gtyp_quote_cont(vec!["g", "list", vec![vec!["uv", gid]]], rem, cons(head(dyn1), (gid + 1)))
        } else if (al_truthy(&(nhasany)) || nacc.is_none()) {
            xa_gtyp_quote_cont("list", rem, dyn1)
        } else {
            xa_gtyp_quote_cont(vec!["g", "list", vec![nacc]], rem, dyn1)
        }
    } else {
        xa_gtyp_quote_eval(head(todo), cons(vec![3, nacc, nhasany, nhds, nhn, tail(todo), None], rem), dyn1)
    }
}

/// Continuation step for `xa-gtyp-quote-eval` joining quoted list/vector elements and assembling pair types.
pub fn xa_gtyp_quote_cont(val: Val, kstk: Val, dyn_: Val) -> Val {
    if kstk.is_none() {
        cons(val, dyn_)
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 3) {
            xa_gtyp_quote_cont_elem(fr, rem, val, dyn_)
        } else if (kind == 0) {
            let ctor = nth(1, fr);
            let ndone = cons(val, nth(2, fr));
            let todo = nth(3, fr);
            if todo.is_none() {
                let elems = reverse(ndone);
                let jr = xa_gtyp_join_list(elems, dyn_, None);
                let jt = head(jr);
                let dyn1 = tail(jr);
                if (jt == "__het__") {
                    xa_gtyp_quote_cont((if (ctor == "vec") { vec!["h", ctor, elems] } else { xa_gtyp_mk_het_list(elems, head(dyn1)) }), rem, dyn1)
                } else if (jt == "__err__") {
                    let gid = tail(dyn1);
                    xa_gtyp_quote_cont(if (ctor == "vec") {
                        vec!["g", ctor, vec![vec!["uv", gid]], elems]
                    } else {
                        vec!["g", ctor, vec![vec!["uv", gid]]]
                    }, rem, cons(head(dyn1), (gid + 1)))
                } else if jt.is_none() {
                    xa_gtyp_quote_cont((if (ctor == "vec") { vec!["g", ctor, vec![None], elems] } else { ctor }), rem, dyn1)
                } else {
                    xa_gtyp_quote_cont((if (ctor == "vec") { vec!["g", ctor, vec![jt], elems] } else { vec!["g", ctor, vec![jt]] }), rem, dyn1)
                }
            } else {
                xa_gtyp_quote_eval(head(todo), cons(vec![0, ctor, ndone, tail(todo)], rem), dyn_)
            }
        } else if (kind == 1) {
            xa_gtyp_quote_eval(nth(1, fr), cons(vec![2, val], rem), dyn_)
        } else {
            xa_gtyp_quote_cont(vec!["g", "pair", vec![nth(1, fr), val]], rem, dyn_)
        }
    }
}

/// Predicate returning `t` when every element in a raw parameter type list is `nil` (unannotated).
pub fn xa_gtyp_all_nil_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!head(xs).is_none()) {
        None
    } else {
        xa_gtyp_all_nil_p(tail(xs))
    }
}

/// Tests whether a recorded `" ?gfn:"` raw signature has no declared parameter or return type annotations.
pub fn xa_gtyp_rawsig_untyped_p(ghit: Val) -> Val {
    if ghit.is_none() {
        true
    } else {
        (if tail(ghit).is_none() { xa_gtyp_all_nil_p(head(ghit)) } else { None })
    }
}

/// Erases a freshly allocated unification variable `("uv" gid)` to `nil` (`any`) when it remained unconstrained.
pub fn xa_gtyp_own_uv_or_nil(rt: Val, gid: Val) -> Val {
    if (pairp(rt) && (head(rt) == "uv") && (nth(1, rt) == gid)) {
        None
    } else {
        rt
    }
}

/// Unifies each `append` argument against `("g" "list" (elem-uv))`, returning `(nil . dyn)` on element mismatch
/// or heterogeneous list input.
pub fn xa_gtyp_eval_append_loop(xs: Val, elem_uv: Val, dyn_: Val) -> Val {
    if xs.is_none() {
        cons(true, dyn_)
    } else {
        let a0 = head(xs);
        let d0 = xa_gtyp_deref(a0, head(dyn_));
        if (pairp(d0) && (head(d0) == "h")) {
            cons(None, dyn_)
        } else {
            let ur = xa_gtyp_compat_one(a0, vec!["g", "list", vec![elem_uv]], dyn_);
            if al_truthy(&(head(ur))) {
                xa_gtyp_eval_append_loop(tail(xs), elem_uv, tail(ur))
            } else {
                cons(None, dyn_)
            }
        }
    }
}

/// Infers the result type of `(append ...)`, returning `("g" "list" (T))` when homogeneous, `"list"` if
/// unconstrained, or an element-less `("h" "list")` when operand element types conflict, which owes the union of the
/// operands' obligations (`xa-gtyp-append-obl`). Under `--strict-types` (`strict-p`), typed `(pid M)` protocols and
/// rigid type parameters survive recursively across operands regardless of order.
pub fn xa_gtyp_eval_append(arg_vals: Val, dyn_: Val, strict_p: Val) -> Val {
    if arg_vals.is_none() {
        cons(None, dyn_)
    } else {
        let se = if al_truthy(&(strict_p)) {
            xa_gtyp_append_strict_elems(arg_vals, head(dyn_), None, None)
        } else {
            None
        };
        if (pairp(se) && pairp(head(se))) {
            let elems = head(se);
            let jr = xa_gtyp_join_list(elems, dyn_, true);
            let jt = head(jr);
            let dyn1 = tail(jr);
            if (jt == "__het__") {
                let uj = xa_gtyp_append_join_strict(tail(elems), head(elems), dyn_);
                if (head(uj).is_none() || al_truthy(&(xa_gtyp_ja_p(head(uj))))) {
                    let closed = xa_gtyp_mk_or(xa_gtyp_resolve_list(elems, head(tail(uj)), None));
                    cons(xa_gtyp_append_keep_neg(vec!["g", "list", vec![closed]], arg_vals, head(tail(uj))), tail(uj))
                } else {
                    cons(xa_gtyp_append_keep_neg(vec!["g", "list", vec![head(uj)]], arg_vals, head(tail(uj))), tail(uj))
                }
            } else if jt.is_none() {
                cons(xa_gtyp_append_keep_neg("list", arg_vals, head(dyn1)), dyn1)
            } else {
                cons(xa_gtyp_append_keep_neg(vec!["g", "list", vec![jt]], arg_vals, head(dyn1)), dyn1)
            }
        } else {
            let gid = tail(dyn_);
            let uv = vec!["uv", gid];
            let dyn1 = cons(head(dyn_), (gid + 1));
            let res = xa_gtyp_eval_append_loop(arg_vals, uv, dyn1);
            if head(res).is_none() {
                cons(xa_gtyp_mk_h("list", None, xa_gtyp_append_obl(arg_vals, head(dyn_), None)), dyn_)
            } else {
                let dyn2 = tail(res);
                let rt = xa_gtyp_resolve_eval(uv, head(dyn2), None);
                cons(
                    xa_gtyp_append_keep_neg(if (rt.is_none() || (xa_gtyp_own_uv_or_nil(rt, gid)).is_none()) {
                        "list"
                    } else {
                        vec!["g", "list", vec![rt]]
                    }, arg_vals, head(dyn2)),
                    dyn2
                )
            }
        }
    }
}

/// `append` result `r` kept as an element-less list owing the operands' obligations (`xa-gtyp-append-obl`) when an
/// operand owes one that `r` no longer does (an `any` element slot or a bare `list` absorbed it).
pub fn xa_gtyp_append_keep_neg(r: Val, ts: Val, subst: Val) -> Val {
    if al_truthy(&(xa_gtyp_eff_claim_neg_p(r, subst))) {
        r
    } else {
        let obl = xa_gtyp_append_obl(ts, subst, None);
        if obl.is_none() {
            r
        } else {
            xa_gtyp_mk_h("list", None, obl)
        }
    }
}

/// Union of the obligations the `append` operands `ts` owe: a heterogeneous operand's own (`xa-gtyp-het-own-obl`), the
/// element type of an obligated `(list E)`, or any other obligated operand type itself.
pub fn xa_gtyp_append_obl(ts: Val, subst: Val, acc: Val) -> Val {
    if ts.is_none() {
        acc
    } else {
        let d = xa_gtyp_deref(head(ts), subst);
        xa_gtyp_append_obl(tail(ts), subst, (if (pairp(d) && (head(d) == "h")) { xa_gtyp_het_obl_union(acc, xa_gtyp_het_own_obl(d, subst)) } else { (if (xa_gtyp_eff_claim_neg_p(d, subst)).is_none() { acc } else { (if (pairp(d) && (head(d) == "g") && (nth(1, d) == "list") && (xa_list_len(nth(2, d)) == 1)) { xa_gtyp_het_obl_union(acc, vec![xa_gtyp_resolve_eval(head(nth(2, d)), subst, None)]) } else { xa_gtyp_het_obl_union(acc, vec![xa_gtyp_resolve_eval(d, subst, None)]) }) }) }))
    }
}

pub fn xa_gtyp_non_pair_loop(stk: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let t0 = head(stk);
        let rem = tail(stk);
        if (t0.is_none() || (t0 == "__err__") || (t0 == "nil") || (t0 == "pair") || (t0 == "list")) {
            None
        } else if (pairp(t0) && (head(t0) == "uv")) {
            None
        } else if (pairp(t0) && (head(t0) == "tp")) {
            if ((xa_gtyp_tp_ref_kind(t0) == "pair") || (xa_gtyp_tp_ref_kind(t0) == "nil")) {
                None
            } else {
                xa_gtyp_non_pair_loop(rem)
            }
        } else if (pairp(t0) && (head(t0) == "?") && pairp(tail(t0))) {
            xa_gtyp_non_pair_loop(cons(nth(1, t0), rem))
        } else if (pairp(t0) && (head(t0) == "h")) {
            if ((nth(1, t0) == "list") || (nth(1, t0) == "pair")) {
                None
            } else {
                xa_gtyp_non_pair_loop(rem)
            }
        } else if (pairp(t0) && (head(t0) == "g")) {
            if ((nth(1, t0) == "list") || (nth(1, t0) == "pair")) {
                None
            } else {
                xa_gtyp_non_pair_loop(rem)
            }
        } else if (pairp(t0) && (head(t0) == "u")) {
            xa_gtyp_non_pair_loop(cons(nth(1, t0), cons(nth(2, t0), rem)))
        } else if al_truthy(&(xa_gtyp_or_p(t0))) {
            if al_truthy(&(xa_gtyp_non_pair_any_p(nth(1, t0)))) {
                true
            } else {
                xa_gtyp_non_pair_loop(rem)
            }
        } else {
            xa_gtyp_non_pair_loop(rem)
        }
    }
}

/// Tests whether any member of a closed union is statically known not to be a pair or list, so an
/// un-narrowed union never reaches `car` / `cdr`.
pub fn xa_gtyp_non_pair_any_p(ms: Val) -> Val {
    if ms.is_none() {
        None
    } else if al_truthy(&(xa_gtyp_non_pair_p(head(ms)))) {
        true
    } else {
        xa_gtyp_non_pair_any_p(tail(ms))
    }
}

/// Tests whether a dereferenced generic type term is statically known not to be a pair or list.
pub fn xa_gtyp_non_pair_p(t0: Val) -> Val {
    xa_gtyp_non_pair_loop(vec![t0])
}

/// Unwraps outer `("?" ...)` nullable wrappers through `subst`, returning `(inner . was-opt-p)`.
pub fn xa_gtyp_unwrap_opt_loop(t0: Val, subst: Val, optp: Val) -> Val {
    let d = xa_gtyp_deref(t0, subst);
    if (pairp(d) && (head(d) == "?") && pairp(tail(d))) {
        xa_gtyp_unwrap_opt_loop(nth(1, d), subst, true)
    } else {
        cons(d, optp)
    }
}

/// Wraps a `car`/`cdr`/`cadr`/`cddr` element type with `nil` when its pair/list receiver was nullable (`optp`).
pub fn xa_gtyp_opt_res(res: Val, optp: Val, subst: Val) -> Val {
    if al_truthy(&(optp)) {
        xa_gtyp_join_nil_with(xa_gtyp_deref_raw(res, subst), true)
    } else {
        res
    }
}

/// Tail-recursive explicit-stack helper testing whether any branch of a union/type term is statically non-numeric.
pub fn xa_gtyp_non_num_loop(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let t0 = head(stk);
        let rem = tail(stk);
        if (t0.is_none() ||
            (t0 == "__err__") ||
            (t0 == "i64") ||
            (t0 == "i64b") ||
            (t0 == "f64") ||
            (t0 == "int") ||
            (t0 == "num") ||
            al_truthy(&(xa_gtyp_num_base_p(xa_gtyp_tp_ref_kind(t0))))) {
            xa_gtyp_non_num_loop(rem)
        } else if (pairp(t0) && (head(t0) == "uv")) {
            xa_gtyp_non_num_loop(rem)
        } else if (pairp(t0) && (head(t0) == "u")) {
            xa_gtyp_non_num_loop(cons(nth(1, t0), cons(nth(2, t0), rem)))
        } else if al_truthy(&(xa_gtyp_or_p(t0))) {
            if al_truthy(&(xa_gtyp_non_num_all_p(nth(1, t0)))) {
                true
            } else {
                xa_gtyp_non_num_loop(rem)
            }
        } else {
            true
        }
    }
}

/// Tests whether any member of a closed union is statically known to be non-numeric, so an un-narrowed
/// union never reaches an arithmetic builtin.
pub fn xa_gtyp_non_num_all_p(ms: Val) -> Val {
    if ms.is_none() {
        None
    } else if al_truthy(&(xa_gtyp_non_num_p(head(ms)))) {
        true
    } else {
        xa_gtyp_non_num_all_p(tail(ms))
    }
}

/// Tests whether a dereferenced generic type term is statically known to be non-numeric.
pub fn xa_gtyp_non_num_p(t0: Val) -> Val {
    xa_gtyp_non_num_loop(vec![t0])
}

/// Rejects any known non-numeric argument (including rigid `"tp"` vars) to `+`/`-`/`*`/`/`/`<`/`<=`/`>`/`>=`.
pub fn xa_gtyp_chk_num_args(hn: Val, args: Val, state: Val, dyn_: Val) -> Val {
    if args.is_none() {
        dyn_
    } else {
        let t0 = xa_gtyp_deref(head(args), head(dyn_));
        if al_truthy(&(xa_gtyp_non_num_p(t0))) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat(" expected numeric, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))))));
        } else {
            xa_gtyp_chk_num_args(hn, tail(args), state, dyn_)
        }
    }
}

/// Least upper bound of two numeric scalar result types; `i64` and `f64` keep their legacy `f64` join (f64
/// wins on `+`/`-`/`*`/`/`), while any `int`/`num` operand mixed with `f64` widens to the exact-or-float `num`.
pub fn xa_gtyp_num_res_join(a: Val, b: Val) -> Val {
    if (a == b) {
        a
    } else if al_truthy(&(xa_gtyp_num_widen_ok_p(a, b))) {
        b
    } else if al_truthy(&(xa_gtyp_num_widen_ok_p(b, a))) {
        a
    } else if (((a == "i64") && (b == "f64")) || ((a == "f64") && (b == "i64"))) {
        "f64"
    } else {
        "num"
    }
}

/// Infers the numeric result type by folding `xa-gtyp-num-res-join` over the argument types, starting from the
/// carried accumulator (`"i64"` for an empty argument list); any non-numeric argument makes the result gradual.
pub fn xa_gtyp_num_res_type(args: Val, subst: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else {
        let t0 = xa_gtyp_deref(head(args), subst);
        let b0 = (if al_truthy(&(xa_gtyp_num_base_p(t0))) { t0 } else { xa_gtyp_tp_ref_kind(t0) });
        if al_truthy(&(xa_gtyp_num_base_p(b0))) {
            xa_gtyp_num_res_type(tail(args), subst, xa_gtyp_num_res_join(acc, b0))
        } else {
            None
        }
    }
}

/// Identifies stdlib helpers with built-in polymorphic signatures, avoiding unrelated name comparisons.
pub fn xa_gtyp_std_poly_p(hn: Val) -> Val {
    if (hn.len() < 5) {
        None
    } else {
        match al_at(hn, 0) {
            112 => {
                xa_str_in(hn, "pvec-empty", "pvecp", "pvec-len", "pvec-ref", "pvec-set", "pvec-push", "pvec-get-or")
            }
            109 => {
                (hn == "map-get-or")
            }
            103 => {
                (hn == "get-or")
            }
            118 => {
                (hn == "vec-get-or")
            }
            108 => {
                (hn == "list-head-or")
            }
            116 => {
                (hn == "try-parse-lisp")
            }
            _ => {
                None
            }
        }
    }
}

/// Helper for `*-get-or` / `list-head-or`: checks whether container `t0` had a concrete element type (or was an
/// empty literal `nil` / fresh-uv container) vs a gradual `any`/bare/container-of-`any` whose return stays `any`.
pub fn xa_gtyp_getor_elem_any_p(t0: Val, uv: Val, subst0: Val, subst1: Val) -> Val {
    let d1 = xa_gtyp_deref(uv, subst1);
    (
        pairp(d1) &&
        (
            (head(d1) == "uv") &&
            (
                (nth(1, d1) == nth(1, uv)) &&
                (
                    (!(t0 == "nil")) &&
                    (!(pairp(t0) &&
                        (head(t0) == "g") &&
                        pairp(nth(2, t0)) &&
                        al_truthy(&({
                            let e0 = xa_gtyp_deref(head(nth(2, t0)), subst0);
                            (pairp(e0) && (head(e0) == "uv"))
                        }))))
                )
            )
        )
    )
}

/// Checks the fallback argument of `*-get-or` / `list-head-or` against container element type `ev`:
/// a `nil` fallback yields nullable `(? ev)` (via `xa-gtyp-join-nil-with`), while any other fallback
/// must unify with `ev` (preserving type-mismatch diagnostics), and the result keeps `ev` with its bottom slots
/// filled from the fallback (`xa-gtyp-bot-keep`), which the call returns when the element is missing.
pub fn xa_gtyp_chk_getor_def(hn: Val, tdef: Val, ev: Val, own_gid: Val, state: Val, dyn_: Val) -> Val {
    let ddef = xa_gtyp_deref(tdef, head(dyn_));
    let dev = (if ev.is_none() { None } else { xa_gtyp_deref(ev, head(dyn_)) });
    if ((ddef == "nil") && (!dev.is_none()) && (!(pairp(dev) && (head(dev) == "uv")))) {
        cons(xa_gtyp_join_nil_with(xa_gtyp_resolve_eval(dev, head(dyn_), None), true), dyn_)
    } else if ((!ev.is_none()) && al_truthy(&(xa_gtyp_ja_wash_p(tdef, ev, head(dyn_))))) {
        let jr = xa_gtyp_join2_strict(ev, tdef, dyn_, true);
        let rt = head(jr);
        cons((if own_gid.is_none() { rt } else { xa_gtyp_own_uv_or_nil(rt, own_gid) }), tail(jr))
    } else {
        let dyn2 = xa_gtyp_chk_arg_pairs(hn, vec![tdef], vec![xa_gtyp_bot_exp(tdef, ev, head(dyn_))], state, dyn_);
        let rt0 = (if ev.is_none() { None } else { xa_gtyp_bot_keep(tdef, ev, head(dyn2)) });
        let mr = if rt0.is_none() {
            cons(None, dyn2)
        } else {
            xa_gtyp_strict_pid_merge2(tdef, rt0, rt0, dyn2, state[10])
        };
        let rt = head(mr);
        cons((if own_gid.is_none() { rt } else { xa_gtyp_own_uv_or_nil(rt, own_gid) }), tail(mr))
    }
}

/// Types an in-bounds constant-index tuple `vec-get-or` as the exact slot type `tk`: the exact-length tuple guard means
/// the default is never returned, but a non-`nil` default must still be compatible with `tk` (else a type error).
pub fn xa_gtyp_tuple_getor_slot(hn: Val, tdef: Val, tk: Val, state: Val, dyn_: Val) -> Val {
    if (xa_gtyp_deref(tdef, head(dyn_)) == "nil") {
        cons(xa_gtyp_resolve_eval(tk, head(dyn_), None), dyn_)
    } else {
        let dyn2 = xa_gtyp_chk_arg_pairs(hn, vec![tdef], vec![tk], state, dyn_);
        cons(xa_gtyp_resolve_eval(tk, head(dyn2), None), dyn2)
    }
}

/// Polymorphic type inference and checking for embedded stdlib container helpers (`pvec-*`, `*-get-or`,
/// `list-head-or`, `try-parse-lisp`) when not shadowed by user code. An element read as `any` from a container owing a
/// negative effect obligation (a refined type parameter a generic re-check marks) is refused (`xa-gtyp-vecref-neg-chk`).
pub fn xa_gtyp_eval_std_poly(hn: Val, argc: Val, args_orig: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    if ((hn == "pvec-empty") && (argc == 0)) {
        let gid = tail(dyn_);
        cons(vec!["g", "pvec", vec![vec!["uv", gid]]], cons(head(dyn_), (gid + 1)))
    } else if ((hn == "pvecp") && (argc == 1)) {
        cons("bool", dyn_)
    } else if ((hn == "pvec-len") && (argc == 1)) {
        let gid = tail(dyn_);
        let uv = vec!["uv", gid];
        let __th_1 = cons(head(dyn_), (gid + 1));
        let __th_2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, vec![vec!["g", "pvec", vec![uv]]], state, __th_1);
        cons("i64", __th_2)
    } else if ((hn == "pvec-push") && (argc == 2)) {
        let t0 = xa_gtyp_deref(nth(0, arg_vals), head(dyn_));
        if (xa_gtyp_tp_ref_kind(t0) == "pvec") {
            cons(xa_gtyp_tp_derived(t0, "#p", "pvec"), dyn_)
        } else {
            let gid = tail(dyn_);
            let uv = vec!["uv", gid];
            let pexp = vec!["g", "pvec", vec![uv]];
            let dyn1 = cons(head(dyn_), (gid + 1));
            let dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, vec![pexp, uv], state, dyn1);
            let rt = xa_gtyp_resolve_eval(uv, head(dyn2), None);
            let mr = xa_gtyp_strict_pid_merge2(rt, nth(1, arg_vals), rt, dyn2, state[10]);
            cons(vec!["g", "pvec", vec![head(mr)]], tail(mr))
        }
    } else if ((hn == "pvec-ref") && (argc == 2)) {
        let gid = tail(dyn_);
        let uv = vec!["uv", gid];
        let pexp = vec!["g", "pvec", vec![uv]];
        let dyn1 = cons(head(dyn_), (gid + 1));
        let dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, vec![pexp, "i64"], state, dyn1);
        let rt = xa_gtyp_resolve_eval(uv, head(dyn2), None);
        xa_gtyp_vecref_neg_chk(
            hn,
            xa_gtyp_deref(nth(0, arg_vals), head(dyn_)),
            None,
            state,
            cons(xa_gtyp_own_uv_or_nil(rt, gid), dyn2)
        )
    } else if ((hn == "pvec-set") && (argc == 3)) {
        let t0 = xa_gtyp_deref(nth(0, arg_vals), head(dyn_));
        if (xa_gtyp_tp_ref_kind(t0) == "pvec") {
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
            cons(xa_gtyp_tp_derived(t0, "#p", "pvec"), dyn1)
        } else {
            let gid = tail(dyn_);
            let uv = vec!["uv", gid];
            let pexp = vec!["g", "pvec", vec![uv]];
            let dyn1 = cons(head(dyn_), (gid + 1));
            let dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, vec![pexp, "i64", uv], state, dyn1);
            let rt = xa_gtyp_resolve_eval(uv, head(dyn2), None);
            let mr = xa_gtyp_strict_pid_merge2(rt, nth(2, arg_vals), rt, dyn2, state[10]);
            cons(vec!["g", "pvec", vec![head(mr)]], tail(mr))
        }
    } else if (((hn == "map-get-or") || (hn == "get-or")) && (argc == 3)) {
        let tm = xa_gtyp_deref(nth(0, arg_vals), head(dyn_));
        if (xa_gtyp_tp_ref_kind(tm) == "map") {
            if al_truthy(&(state[10])) {
                let ev = xa_gtyp_tp_elem(tm, "#v");
                let tdef = xa_gtyp_deref(nth(2, arg_vals), head(dyn_));
                if (tdef == "nil") {
                    cons(xa_gtyp_join_nil_with(ev, true), dyn_)
                } else {
                    xa_gtyp_join2_strict(ev, tdef, dyn_, true)
                }
            } else {
                let _k = xa_gtyp_neg_kept_chk(hn, vec![nth(2, arg_vals)], None, state, head(dyn_));
                xa_gtyp_vecref_neg_chk(hn, tm, None, state, cons(None, dyn_))
            }
        } else if (pairp(tm) &&
            ((head(tm) == "m") || (head(tm) == "g")) &&
            (nth(1, tm) == "map") &&
            (xa_list_len(nth(2, tm)) == 2)) {
            let mk0 = xa_gtyp_deref(nth(0, nth(2, tm)), head(dyn_));
            let mv0 = xa_gtyp_deref(nth(1, nth(2, tm)), head(dyn_));
            let ek = (if (mk0 == "__het__") { None } else { mk0 });
            let ev = (if (mv0 == "__het__") { None } else { mv0 });
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec![ek], state, dyn_);
            xa_gtyp_chk_getor_def(hn, nth(2, arg_vals), ev, None, state, dyn1)
        } else {
            let gid = tail(dyn_);
            let uk = vec!["uv", gid];
            let uv = vec!["uv", (gid + 1)];
            let mexp = vec!["g", "map", vec![uk, uv]];
            let dyn1 = cons(head(dyn_), (gid + 2));
            let dyn1a = xa_gtyp_chk_arg_pairs(hn, vec![nth(0, arg_vals), nth(1, arg_vals)], vec![mexp, uk], state, dyn1);
            xa_gtyp_vecref_neg_chk(
                hn,
                tm,
                None,
                state,
                if al_truthy(&(xa_gtyp_getor_elem_any_p(tm, uv, head(dyn_), head(dyn1a)))) {
                    {
                        let _k = xa_gtyp_neg_kept_chk(hn, vec![nth(2, arg_vals)], None, state, head(dyn1a));
                        cons(None, dyn1a)
                    }
                } else {
                    xa_gtyp_chk_getor_def(hn, nth(2, arg_vals), uv, (gid + 1), state, dyn1a)
                }
            )
        }
    } else if ((hn == "vec-get-or") && (argc == 3)) {
        let t0 = xa_gtyp_deref(nth(0, arg_vals), head(dyn_));
        if (pairp(t0) && (head(t0) == "g") && (nth(1, t0) == "tuple")) {
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
            let ts = nth(2, t0);
            let n = xa_list_len(ts);
            let idx = nth(1, args_orig);
            let tdef = nth(2, arg_vals);
            if (numberp(idx) && (!f64p(idx))) {
                let ridx = (if (idx < 0) { (n + idx) } else { idx });
                if ((ridx < 0) || (ridx >= n)) {
                    cons(xa_gtyp_resolve_eval(tdef, head(dyn1), None), dyn1)
                } else {
                    xa_gtyp_tuple_getor_slot(hn, tdef, nth(ridx, ts), state, dyn1)
                }
            } else {
                xa_gtyp_tuple_getor_dyn(hn, t0, ts, tdef, state, dyn1)
            }
        } else {
            let gid = tail(dyn_);
            let uv = vec!["uv", gid];
            let vexp = vec!["g", "vec", vec![uv]];
            let dyn1 = cons(head(dyn_), (gid + 1));
            let dyn1a = xa_gtyp_chk_arg_pairs(hn, vec![nth(0, arg_vals), nth(1, arg_vals)], vec![vexp, "i64"], state, dyn1);
            xa_gtyp_vecref_neg_chk(
                hn,
                t0,
                None,
                state,
                if al_truthy(&(xa_gtyp_getor_elem_any_p(t0, uv, head(dyn_), head(dyn1a)))) {
                    {
                        let _k = xa_gtyp_neg_kept_chk(hn, vec![nth(2, arg_vals)], None, state, head(dyn1a));
                        cons(None, dyn1a)
                    }
                } else {
                    xa_gtyp_chk_getor_def(hn, nth(2, arg_vals), uv, gid, state, dyn1a)
                }
            )
        }
    } else if ((hn == "pvec-get-or") && (argc == 3)) {
        let t0 = xa_gtyp_deref(nth(0, arg_vals), head(dyn_));
        let gid = tail(dyn_);
        let uv = vec!["uv", gid];
        let pexp = vec!["g", "pvec", vec![uv]];
        let dyn1 = cons(head(dyn_), (gid + 1));
        let dyn1a = xa_gtyp_chk_arg_pairs(hn, vec![nth(0, arg_vals), nth(1, arg_vals)], vec![pexp, "i64"], state, dyn1);
        xa_gtyp_vecref_neg_chk(
            hn,
            t0,
            None,
            state,
            if al_truthy(&(xa_gtyp_getor_elem_any_p(t0, uv, head(dyn_), head(dyn1a)))) {
                {
                    let _k = xa_gtyp_neg_kept_chk(hn, vec![nth(2, arg_vals)], None, state, head(dyn1a));
                    cons(None, dyn1a)
                }
            } else {
                xa_gtyp_chk_getor_def(hn, nth(2, arg_vals), uv, gid, state, dyn1a)
            }
        )
    } else if ((hn == "list-head-or") && (argc == 2)) {
        let t0 = xa_gtyp_deref(nth(0, arg_vals), head(dyn_));
        if (pairp(t0) && (head(t0) == "g") && (nth(1, t0) == "pair") && (xa_list_len(nth(2, t0)) == 2)) {
            xa_gtyp_chk_getor_def(hn, nth(1, arg_vals), nth(0, nth(2, t0)), None, state, dyn_)
        } else {
            let gid = tail(dyn_);
            let uv = vec!["uv", gid];
            let lexp = vec!["g", "list", vec![uv]];
            let dyn1 = cons(head(dyn_), (gid + 1));
            let dyn1a = xa_gtyp_chk_arg_pairs(hn, vec![nth(0, arg_vals)], vec![lexp], state, dyn1);
            xa_gtyp_vecref_neg_chk(
                hn,
                t0,
                None,
                state,
                if al_truthy(&(xa_gtyp_getor_elem_any_p(t0, uv, head(dyn_), head(dyn1a)))) {
                    {
                        let _k = xa_gtyp_neg_kept_chk(hn, vec![nth(1, arg_vals)], None, state, head(dyn1a));
                        cons(None, dyn1a)
                    }
                } else {
                    xa_gtyp_chk_getor_def(hn, nth(1, arg_vals), uv, gid, state, dyn1a)
                }
            )
        }
    } else if ((hn == "try-parse-lisp") && (argc == 1)) {
        let dyn1 = xa_gtyp_chk_arg_pairs(hn, arg_vals, vec!["str"], state, dyn_);
        cons("vec", dyn1)
    } else {
        cons(None, dyn_)
    }
}

/// Tests whether an AST expression is a literal empty list (`nil`, `'()`, or `(list)`).
pub fn xa_gtyp_lit_nil_p(e: Val) -> Val {
    (
        e.is_none() ||
        (
            (pairp(e) && ((head(e) == sym("quote")) && (pairp(tail(e)) && (nth(1, e)).is_none()))) ||
            (pairp(e) && ((head(e) == sym("list")) && tail(e).is_none()))
        )
    )
}

/// Tests whether every member of a closed union is a pid (bare or typed), so `send` / `monitor` accept it.
pub fn xa_gtyp_all_pid_p(ms: Val) -> Val {
    if ms.is_none() {
        true
    } else if ((head(ms) == "pid") ||
        (pairp(head(ms)) && (head(head(ms)) == "g") && (nth(1, head(ms)) == "pid"))) {
        xa_gtyp_all_pid_p(tail(ms))
    } else {
        None
    }
}

/// Checks a sent message against the message type of every typed pid member of a union target.
pub fn xa_gtyp_send_or_msg(ms: Val, msg: Val, state: Val, dyn_: Val) -> Val {
    if ms.is_none() {
        dyn_
    } else if (pairp(head(ms)) &&
        (head(head(ms)) == "g") &&
        (nth(1, head(ms)) == "pid") &&
        (xa_list_len(nth(2, head(ms))) == 1)) {
        xa_gtyp_send_or_msg(tail(ms), msg, state, xa_gtyp_chk_arg_pairs("send", vec![msg], vec![head(nth(2, head(ms)))], state, dyn_))
    } else {
        xa_gtyp_send_or_msg(tail(ms), msg, state, dyn_)
    }
}

