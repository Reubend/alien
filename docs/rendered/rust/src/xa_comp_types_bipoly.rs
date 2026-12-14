// [Alien pure view (rust) | 123 fns, 0 structs | 0 effectful]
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

/// Polymorphic type inference and checking for built-in length, list, pair, and map primitives (`vec-len`, `len`,
/// `list`, `cons`, `car`/`cdr`/`cadr`/`cddr`, `nth`/`elt`, `reverse`, `append`, `make-map`/`map-*`); returns `nil` if unhandled.
pub fn xa_gtyp_eval_bi_poly(hn: Val, argc: Val, args_orig: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    al_or(
        xa_gtyp_eval_bi_poly_vec(hn, argc, arg_vals, state, dyn_),
        || al_or(
            xa_gtyp_eval_bi_poly_actor(hn, argc, arg_vals, state, dyn_),
            || al_or(
                xa_gtyp_eval_bi_poly_cons(hn, argc, args_orig, arg_vals, state, dyn_),
                || al_or(
                    xa_gtyp_read_neg_chk(hn, head(arg_vals), state, xa_gtyp_eval_bi_poly_cxr(hn, argc, arg_vals, state, dyn_)),
                    || al_or(
                        xa_gtyp_read_neg_chk(hn, head(arg_vals), state, xa_gtyp_eval_bi_poly_caar(hn, argc, arg_vals, state, dyn_)),
                        || al_or(
                            xa_gtyp_read_neg_chk(hn, (if (hn == "nth") { nth(1, arg_vals) } else { head(arg_vals) }), state, xa_gtyp_eval_bi_poly_seq(hn, argc, args_orig, arg_vals, state, dyn_)),
                            || xa_gtyp_eval_bi_poly_map(hn, argc, args_orig, arg_vals, state, dyn_)
                        )
                    )
                )
            )
        )
    )
}

/// `eval-bi-poly` answer `res` of a read (`car`/`cdr`/`cadr`/`cddr`, `nth`, `elt`) from the container type `tc`, refused
/// when it is `any` while `tc` owes a negative effect obligation (`xa-gtyp-vecref-neg-chk`), as a heterogeneous
/// `(list 1 pure-g)` does; nil when the bucket did not handle the call.
// local
fn xa_gtyp_read_neg_chk(hn: Val, tc: Val, state: Val, res: Val) -> Val {
    if res.is_none() {
        None
    } else {
        xa_gtyp_vecref_neg_chk(hn, tc, None, state, res)
    }
}

/// `eval-bi-poly` bucket for `vec-len`/`len`: bare-tagged arguments raise, every other shape resolves to `i64`.
// local
fn xa_gtyp_eval_bi_poly_vec(hn: Val, argc: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    if ((hn == "vec-len") && (argc == 1)) {
        let t0 = xa_gtyp_deref(head(arg_vals), head(dyn_));
        if (pairp(t0) && (head(t0) == "?")) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to vec-len expected non-nullable vec, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))));
        } else if al_truthy(&(xa_gtyp_is_pvec_type_p(t0))) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to vec-len expected vec, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))));
        } else if (al_truthy(&(xa_gtyp_no_len_p(t0))) ||
            (al_truthy(&(xa_gtyp_or_p(t0))) && al_truthy(&(xa_gtyp_or_non_vec_p(nth(1, t0)))))) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to vec-len expected vec, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))));
        } else if (al_truthy(&(xa_gtyp_vec_tp_p(t0))) ||
            (stringp(xa_gtyp_tp_ref_kind(t0)) && al_truthy(&(xa_typ_is_struct_p(xa_gtyp_tp_ref_kind(t0))))) ||
            (t0 == "__err__") ||
            (pairp(t0) &&
                (head(t0) == "g") &&
                (!(al_truthy(&(xa_str_in(nth(1, t0), "list", "pair", "map", "pvec", "future", "pid"))))))) {
            cons("i64", dyn_)
        } else if (pairp(t0) && (head(t0) == "tp")) {
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, arg_vals, vec!["vec"], state, dyn_);
            cons("i64", dyn1)
        } else if (al_truthy(&(xa_gtyp_nonvec_known_p(t0))) && al_truthy(&(xa_gtyp_gen_ctx_p(state)))) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to vec-len expected vec, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))));
        } else {
            cons("i64", dyn_)
        }
    } else if ((hn == "len") && (argc == 1)) {
        let t0 = xa_gtyp_deref(head(arg_vals), head(dyn_));
        if (al_truthy(&(xa_gtyp_no_len_p(t0))) ||
            (al_truthy(&(xa_gtyp_or_p(t0))) && al_truthy(&(xa_gtyp_or_non_len_p(nth(1, t0))))) ||
            (al_truthy(&(xa_gtyp_nolen_known_p(t0))) && al_truthy(&(xa_gtyp_gen_ctx_p(state))))) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to len expected str, vec, map, slice, or list, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))));
        } else {
            cons("i64", dyn_)
        }
    } else {
        None
    }
}

/// `eval-bi-poly` bucket for concurrency ops (`force`, `send`, `monitor`): verifies `(future T)` / `(pid M)` shapes
/// and feeds unknown destinations through unification variables so later calls narrow them.
// local
fn xa_gtyp_eval_bi_poly_actor(hn: Val, argc: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    if ((hn == "force") && (argc == 1)) {
        let t0 = xa_gtyp_deref(head(arg_vals), head(dyn_));
        if (t0.is_none() || (t0 == "__err__") || (t0 == "future")) {
            cons(None, dyn_)
        } else if (xa_gtyp_tp_ref_kind(t0) == "future") {
            xa_gtyp_vecref_neg_chk(
                hn,
                t0,
                None,
                state,
                cons((if al_truthy(&(state[10])) { xa_gtyp_tp_elem(t0, "#v") } else { None }), dyn_)
            )
        } else if (pairp(t0) && (head(t0) == "g") && (nth(1, t0) == "future") && (xa_list_len(nth(2, t0)) == 1)) {
            cons(xa_gtyp_resolve_eval(head(nth(2, t0)), head(dyn_), None), dyn_)
        } else if (pairp(t0) && (head(t0) == "uv")) {
            let gid = tail(dyn_);
            let uv = vec!["uv", gid];
            let dyn1 = cons(head(dyn_), (gid + 1));
            let dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, vec![vec!["g", "future", vec![uv]]], state, dyn1);
            cons(xa_gtyp_resolve_eval(uv, head(dyn2), None), dyn2)
        } else {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to force expected future, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))));
        }
    } else if ((hn == "send") && (argc == 2)) {
        let t0 = xa_gtyp_deref(nth(0, arg_vals), head(dyn_));
        if (t0.is_none() || (t0 == "__err__") || (t0 == "pid")) {
            cons(None, dyn_)
        } else if (pairp(t0) && (head(t0) == "uv")) {
            let gid = tail(dyn_);
            let uv = vec!["uv", gid];
            let __th_1 = cons(head(dyn_), (gid + 1));
            let __th_2 = xa_gtyp_chk_arg_pairs(hn, vec![nth(0, arg_vals)], vec![vec!["g", "pid", vec![uv]]], state, __th_1);
            let __th_3 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec![uv], state, __th_2);
            cons(None, __th_3)
        } else if (pairp(t0) && (head(t0) == "g") && (nth(1, t0) == "pid") && (xa_list_len(nth(2, t0)) == 1)) {
            cons(None, xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec![head(nth(2, t0))], state, dyn_))
        } else if (al_truthy(&(xa_gtyp_or_p(t0))) && al_truthy(&(xa_gtyp_all_pid_p(nth(1, t0))))) {
            cons(None, xa_gtyp_send_or_msg(nth(1, t0), nth(1, arg_vals), state, dyn_))
        } else {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to send expected pid, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))));
        }
    } else if ((hn == "monitor") && (argc == 1)) {
        let t0 = xa_gtyp_deref(head(arg_vals), head(dyn_));
        if (t0.is_none() || (t0 == "__err__") || (t0 == "pid")) {
            cons(None, dyn_)
        } else if (pairp(t0) && (head(t0) == "uv")) {
            cons(None, dyn_)
        } else if (pairp(t0) && (head(t0) == "g") && (nth(1, t0) == "pid")) {
            cons(None, dyn_)
        } else if (al_truthy(&(xa_gtyp_or_p(t0))) && al_truthy(&(xa_gtyp_all_pid_p(nth(1, t0))))) {
            cons(None, dyn_)
        } else {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to monitor expected pid, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))));
        }
    } else {
        None
    }
}

/// `eval-bi-poly` bucket for `list`/`cons`: builds a closed union for a `list`, specializes `cons` into `(list E)`
/// when the tail is a known list (filling bottom slots), otherwise forms `(pair A B)`.
// local
fn xa_gtyp_eval_bi_poly_cons(hn: Val, argc: Val, args_orig: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    if (hn == "list") {
        if arg_vals.is_none() {
            cons("nil", dyn_)
        } else {
            let jr = xa_gtyp_join_list(arg_vals, dyn_, state[10]);
            let jt = head(jr);
            let dyn1 = tail(jr);
            if (jt == "__het__") {
                let sub1 = head(dyn1);
                let hl = xa_gtyp_mk_het_list(arg_vals, sub1);
                if (al_truthy(&(state[10])) &&
                    (xa_nth_safe(2, hl)).is_none() &&
                    al_truthy(&(xa_gtyp_any_fn_p(arg_vals, sub1))) &&
                    (xa_gtyp_any_tp_p(arg_vals, sub1)).is_none()) {
                    cons(vec!["g", "list", vec![xa_gtyp_mk_or(xa_gtyp_resolve_list(arg_vals, sub1, None))]], dyn1)
                } else {
                    cons(hl, dyn1)
                }
            } else if (jt == "__err__") {
                let gid = tail(dyn1);
                cons(vec!["g", "list", vec![vec!["uv", gid]]], cons(head(dyn1), (gid + 1)))
            } else if jt.is_none() {
                cons("list", dyn1)
            } else {
                cons(vec!["g", "list", vec![jt]], dyn1)
            }
        }
    } else if ((hn == "cons") && (argc == 2)) {
        xa_gtyp_eval_bi_cons_arm(args_orig, arg_vals, state, dyn_)
    } else {
        None
    }
}

/// `cons` arm helper: keeps the `(list E)` shape when consing onto a known list (filling `E`'s bottoms from the head,
/// and strict-joining typed pids when compatible), and otherwise synthesizes `(pair A B)`.
// local
fn xa_gtyp_eval_bi_cons_arm(args_orig: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    let ta0 = xa_gtyp_deref_raw(nth(0, arg_vals), head(dyn_));
    let ta = xa_gtyp_strip_vec_tp(ta0);
    let tb = xa_gtyp_deref_raw(nth(1, arg_vals), head(dyn_));
    if (al_truthy(&(xa_gtyp_lit_nil_p(nth(1, args_orig)))) || (tb == "nil")) {
        if (ta.is_none() || (ta == "__err__")) {
            cons("pair", dyn_)
        } else {
            cons(vec!["g", "pair", vec![ta, "nil"]], dyn_)
        }
    } else if (pairp(tb) && (head(tb) == "g") && (nth(1, tb) == "list") && (xa_list_len(nth(2, tb)) == 1)) {
        let eb = xa_gtyp_deref(head(nth(2, tb)), head(dyn_));
        let sp = state[10];
        if al_truthy(&(xa_gtyp_ja_wash_p(ta, head(nth(2, tb)), head(dyn_)))) {
            cons(vec!["g", "pair", vec![ta, tb]], dyn_)
        } else if (al_truthy(&(sp)) &&
            (al_truthy(&(xa_gtyp_type_has_typed_pid_p(ta, head(dyn_)))) ||
                al_truthy(&(xa_gtyp_type_has_typed_pid_p(eb, head(dyn_))))) &&
            al_truthy(&(head(xa_gtyp_compat_one(ta0, xa_gtyp_bot_exp(ta, head(nth(2, tb)), head(dyn_)), dyn_))))) {
            let jr = xa_gtyp_join_list(vec![ta, eb], dyn_, true);
            if (head(jr).is_none() || (head(jr) == "__het__")) {
                cons(vec!["g", "pair", vec![ta, tb]], dyn_)
            } else {
                cons(vec!["g", "list", vec![head(jr)]], tail(jr))
            }
        } else {
            let ur = xa_gtyp_compat_one(ta0, xa_gtyp_bot_exp(ta, head(nth(2, tb)), head(dyn_)), dyn_);
            if al_truthy(&(head(ur))) {
                let dyn1 = tail(ur);
                let rt = xa_gtyp_resolve_eval(tb, head(dyn1), None);
                cons(
                    if al_truthy(&(xa_gtyp_lit_bot_p(rt))) {
                        vec!["g", "list", vec![xa_gtyp_bot_keep(ta, head(nth(2, rt)), head(dyn1))]]
                    } else {
                        rt
                    },
                    dyn1
                )
            } else {
                cons(vec!["g", "pair", vec![ta, tb]], dyn_)
            }
        }
    } else {
        cons(vec!["g", "pair", vec![ta, tb]], dyn_)
    }
}

/// `eval-bi-poly` bucket for `car`/`cdr`/`cadr`/`cddr`: shared pair/list projection semantics with `opt`-aware wrap
/// and gen-ctx strict-type errors for statically non-pair arguments.
// local
fn xa_gtyp_eval_bi_poly_cxr(hn: Val, argc: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    if ((hn == "car") && (argc == 1)) {
        let subst = head(dyn_);
        let t0 = xa_gtyp_deref(head(arg_vals), subst);
        let uw = xa_gtyp_unwrap_opt_loop(t0, subst, None);
        let base = head(uw);
        let optp = tail(uw);
        if ((base == "nil") || (xa_gtyp_tp_ref_kind(base) == "nil")) {
            cons("nil", dyn_)
        } else if (xa_gtyp_tp_ref_kind(base) == "pair") {
            cons(
                if al_truthy(&(state[10])) {
                    xa_gtyp_opt_res(xa_gtyp_tp_elem(base, "#0"), optp, subst)
                } else {
                    None
                },
                dyn_
            )
        } else if (pairp(base) &&
            (head(base) == "g") &&
            (nth(1, base) == "pair") &&
            (xa_list_len(nth(2, base)) == 2)) {
            cons(xa_gtyp_opt_res(nth(0, nth(2, base)), optp, subst), dyn_)
        } else if (pairp(base) &&
            (head(base) == "g") &&
            (nth(1, base) == "list") &&
            (xa_list_len(nth(2, base)) == 1)) {
            cons(xa_gtyp_opt_res(nth(0, nth(2, base)), optp, subst), dyn_)
        } else if (pairp(base) && (head(base) == "h") && (nth(1, base) == "list")) {
            xa_gtyp_hlist_car_res(base, optp, state, dyn_)
        } else if (al_truthy(&(xa_gtyp_non_pair_p(base))) &&
            ((!((xa_sb_has_p(" ?has_gen", state[3])).is_none())) ||
                (!((xa_sb_get_val(state[0], state[2])).is_none())) ||
                (!((xa_sb_get_val(concat(" ?gfn:", state[0]), state[3])).is_none())))) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to car expected pair/list, got ", xa_gtyp_fmt_eval(t0, subst, None)))));
        } else {
            cons(None, dyn_)
        }
    } else if ((hn == "cdr") && (argc == 1)) {
        let subst = head(dyn_);
        let t0 = xa_gtyp_deref(head(arg_vals), subst);
        let uw = xa_gtyp_unwrap_opt_loop(t0, subst, None);
        let base = head(uw);
        let optp = tail(uw);
        if ((base == "nil") || (xa_gtyp_tp_ref_kind(base) == "nil")) {
            cons("nil", dyn_)
        } else if (xa_gtyp_tp_ref_kind(base) == "pair") {
            cons(
                if al_truthy(&(state[10])) {
                    xa_gtyp_opt_res(xa_gtyp_tp_elem(base, "#1"), optp, subst)
                } else {
                    None
                },
                dyn_
            )
        } else if (pairp(base) &&
            (head(base) == "g") &&
            (nth(1, base) == "pair") &&
            (xa_list_len(nth(2, base)) == 2)) {
            cons(xa_gtyp_opt_res(nth(1, nth(2, base)), optp, subst), dyn_)
        } else if (pairp(base) &&
            (head(base) == "g") &&
            (nth(1, base) == "list") &&
            (xa_list_len(nth(2, base)) == 1)) {
            cons(xa_gtyp_opt_res(base, optp, subst), dyn_)
        } else if al_truthy(&(xa_gtyp_hlist_cdr_keep_p(base, state, subst))) {
            cons(xa_gtyp_opt_res(base, optp, subst), dyn_)
        } else if (al_truthy(&(xa_gtyp_non_pair_p(base))) &&
            ((!((xa_sb_has_p(" ?has_gen", state[3])).is_none())) ||
                (!((xa_sb_get_val(state[0], state[2])).is_none())) ||
                (!((xa_sb_get_val(concat(" ?gfn:", state[0]), state[3])).is_none())))) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to cdr expected pair/list, got ", xa_gtyp_fmt_eval(t0, subst, None)))));
        } else {
            cons(None, dyn_)
        }
    } else if ((hn == "cadr") && (argc == 1)) {
        let subst = head(dyn_);
        let t0 = xa_gtyp_deref(head(arg_vals), subst);
        let uw = xa_gtyp_unwrap_opt_loop(t0, subst, None);
        let base = head(uw);
        let optp = tail(uw);
        if ((base == "nil") || (xa_gtyp_tp_ref_kind(base) == "nil")) {
            cons("nil", dyn_)
        } else if (xa_gtyp_tp_ref_kind(base) == "pair") {
            cons(
                if al_truthy(&(state[10])) {
                    xa_gtyp_opt_res(xa_gtyp_tp_elem(base, "#1#0"), optp, subst)
                } else {
                    None
                },
                dyn_
            )
        } else if (pairp(base) &&
            (head(base) == "g") &&
            (nth(1, base) == "list") &&
            (xa_list_len(nth(2, base)) == 1)) {
            cons(xa_gtyp_opt_res(nth(0, nth(2, base)), optp, subst), dyn_)
        } else if (pairp(base) && (head(base) == "h") && (nth(1, base) == "list")) {
            xa_gtyp_hlist_car_res(base, optp, state, dyn_)
        } else if (pairp(base) &&
            (head(base) == "g") &&
            (nth(1, base) == "pair") &&
            (xa_list_len(nth(2, base)) == 2)) {
            let bw = xa_gtyp_unwrap_opt_loop(nth(1, nth(2, base)), subst, optp);
            let tb = head(bw);
            let opt2 = tail(bw);
            if ((tb == "nil") || (xa_gtyp_tp_ref_kind(tb) == "nil")) {
                cons("nil", dyn_)
            } else if (xa_gtyp_tp_ref_kind(tb) == "pair") {
                cons(
                    if al_truthy(&(state[10])) {
                        xa_gtyp_opt_res(xa_gtyp_tp_elem(tb, "#0"), opt2, subst)
                    } else {
                        None
                    },
                    dyn_
                )
            } else if (pairp(tb) && (head(tb) == "g") && (nth(1, tb) == "pair") && (xa_list_len(nth(2, tb)) == 2)) {
                cons(xa_gtyp_opt_res(nth(0, nth(2, tb)), opt2, subst), dyn_)
            } else if (pairp(tb) && (head(tb) == "g") && (nth(1, tb) == "list") && (xa_list_len(nth(2, tb)) == 1)) {
                cons(xa_gtyp_opt_res(nth(0, nth(2, tb)), opt2, subst), dyn_)
            } else if (al_truthy(&(xa_gtyp_non_pair_p(tb))) &&
                ((!((xa_sb_has_p(" ?has_gen", state[3])).is_none())) ||
                    (!((xa_sb_get_val(state[0], state[2])).is_none())) ||
                    (!((xa_sb_get_val(concat(" ?gfn:", state[0]), state[3])).is_none())))) {
                panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to cadr expected pair/list, got ", xa_gtyp_fmt_eval(t0, subst, None)))));
            } else {
                cons(None, dyn_)
            }
        } else if (al_truthy(&(xa_gtyp_non_pair_p(base))) &&
            ((!((xa_sb_has_p(" ?has_gen", state[3])).is_none())) ||
                (!((xa_sb_get_val(state[0], state[2])).is_none())) ||
                (!((xa_sb_get_val(concat(" ?gfn:", state[0]), state[3])).is_none())))) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to cadr expected pair/list, got ", xa_gtyp_fmt_eval(t0, subst, None)))));
        } else {
            cons(None, dyn_)
        }
    } else if ((hn == "cddr") && (argc == 1)) {
        let subst = head(dyn_);
        let t0 = xa_gtyp_deref(head(arg_vals), subst);
        let uw = xa_gtyp_unwrap_opt_loop(t0, subst, None);
        let base = head(uw);
        let optp = tail(uw);
        if ((base == "nil") || (xa_gtyp_tp_ref_kind(base) == "nil")) {
            cons("nil", dyn_)
        } else if (xa_gtyp_tp_ref_kind(base) == "pair") {
            cons(
                if al_truthy(&(state[10])) {
                    xa_gtyp_opt_res(xa_gtyp_tp_elem(base, "#1#1"), optp, subst)
                } else {
                    None
                },
                dyn_
            )
        } else if (pairp(base) &&
            (head(base) == "g") &&
            (nth(1, base) == "list") &&
            (xa_list_len(nth(2, base)) == 1)) {
            cons(xa_gtyp_opt_res(base, optp, subst), dyn_)
        } else if al_truthy(&(xa_gtyp_hlist_cdr_keep_p(base, state, subst))) {
            cons(xa_gtyp_opt_res(base, optp, subst), dyn_)
        } else if (pairp(base) &&
            (head(base) == "g") &&
            (nth(1, base) == "pair") &&
            (xa_list_len(nth(2, base)) == 2)) {
            let bw = xa_gtyp_unwrap_opt_loop(nth(1, nth(2, base)), subst, optp);
            let tb = head(bw);
            let opt2 = tail(bw);
            if ((tb == "nil") || (xa_gtyp_tp_ref_kind(tb) == "nil")) {
                cons("nil", dyn_)
            } else if (xa_gtyp_tp_ref_kind(tb) == "pair") {
                cons(
                    if al_truthy(&(state[10])) {
                        xa_gtyp_opt_res(xa_gtyp_tp_elem(tb, "#1"), opt2, subst)
                    } else {
                        None
                    },
                    dyn_
                )
            } else if (pairp(tb) && (head(tb) == "g") && (nth(1, tb) == "pair") && (xa_list_len(nth(2, tb)) == 2)) {
                cons(xa_gtyp_opt_res(nth(1, nth(2, tb)), opt2, subst), dyn_)
            } else if (pairp(tb) && (head(tb) == "g") && (nth(1, tb) == "list") && (xa_list_len(nth(2, tb)) == 1)) {
                cons(xa_gtyp_opt_res(tb, opt2, subst), dyn_)
            } else if (al_truthy(&(xa_gtyp_non_pair_p(tb))) &&
                ((!((xa_sb_has_p(" ?has_gen", state[3])).is_none())) ||
                    (!((xa_sb_get_val(state[0], state[2])).is_none())) ||
                    (!((xa_sb_get_val(concat(" ?gfn:", state[0]), state[3])).is_none())))) {
                panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to cddr expected pair/list, got ", xa_gtyp_fmt_eval(t0, subst, None)))));
            } else {
                cons(None, dyn_)
            }
        } else if (al_truthy(&(xa_gtyp_non_pair_p(base))) &&
            ((!((xa_sb_has_p(" ?has_gen", state[3])).is_none())) ||
                (!((xa_sb_get_val(state[0], state[2])).is_none())) ||
                (!((xa_sb_get_val(concat(" ?gfn:", state[0]), state[3])).is_none())))) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to cddr expected pair/list, got ", xa_gtyp_fmt_eval(t0, subst, None)))));
        } else {
            cons(None, dyn_)
        }
    } else {
        None
    }
}

/// `eval-bi-poly` bucket for `caar`/`cdar` and rigid-tp `assoc`/`member`: preserves opaque derived element types
/// under `--strict-types` so narrowed rigid pair/list parameters never erase to `any`.
// local
fn xa_gtyp_eval_bi_poly_caar(hn: Val, argc: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    if (((hn == "caar") || (hn == "cdar")) && (argc == 1)) {
        let subst = head(dyn_);
        let t0 = xa_gtyp_deref(head(arg_vals), subst);
        let uw = xa_gtyp_unwrap_opt_loop(t0, subst, None);
        let base = head(uw);
        let optp = tail(uw);
        let is_caar = (hn == "caar");
        if ((base == "nil") || (xa_gtyp_tp_ref_kind(base) == "nil")) {
            cons("nil", dyn_)
        } else if (xa_gtyp_tp_ref_kind(base) == "pair") {
            cons(
                if al_truthy(&(state[10])) {
                    xa_gtyp_opt_res(
                        xa_gtyp_tp_elem(base, (if al_truthy(&(is_caar)) { "#0#0" } else { "#0#1" })),
                        optp,
                        subst
                    )
                } else {
                    None
                },
                dyn_
            )
        } else if (pairp(base) &&
            (head(base) == "g") &&
            (((nth(1, base) == "list") && (xa_list_len(nth(2, base)) == 1)) ||
                ((nth(1, base) == "pair") && (xa_list_len(nth(2, base)) == 2)))) {
            let aw = xa_gtyp_unwrap_opt_loop(nth(0, nth(2, base)), subst, optp);
            let ta = head(aw);
            let opt2 = tail(aw);
            if ((ta == "nil") || (xa_gtyp_tp_ref_kind(ta) == "nil")) {
                cons("nil", dyn_)
            } else if (xa_gtyp_tp_ref_kind(ta) == "pair") {
                cons(
                    if al_truthy(&(state[10])) {
                        xa_gtyp_opt_res(xa_gtyp_tp_elem(ta, (if al_truthy(&(is_caar)) { "#0" } else { "#1" })), opt2, subst)
                    } else {
                        None
                    },
                    dyn_
                )
            } else if (pairp(ta) && (head(ta) == "g") && (nth(1, ta) == "pair") && (xa_list_len(nth(2, ta)) == 2)) {
                cons(
                    xa_gtyp_opt_res(nth((if al_truthy(&(is_caar)) { 0 } else { 1 }), nth(2, ta)), opt2, subst),
                    dyn_
                )
            } else if (pairp(ta) && (head(ta) == "g") && (nth(1, ta) == "list") && (xa_list_len(nth(2, ta)) == 1)) {
                cons(
                    xa_gtyp_opt_res((if al_truthy(&(is_caar)) { nth(0, nth(2, ta)) } else { ta }), opt2, subst),
                    dyn_
                )
            } else if (al_truthy(&(xa_gtyp_non_pair_p(ta))) &&
                ((!((xa_sb_has_p(" ?has_gen", state[3])).is_none())) ||
                    (!((xa_sb_get_val(state[0], state[2])).is_none())) ||
                    (!((xa_sb_get_val(concat(" ?gfn:", state[0]), state[3])).is_none())))) {
                panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat(" expected nested pair/list, got ", xa_gtyp_fmt_eval(t0, subst, None)))))));
            } else {
                cons(None, dyn_)
            }
        } else if (al_truthy(&(xa_gtyp_non_pair_p(base))) &&
            ((!((xa_sb_has_p(" ?has_gen", state[3])).is_none())) ||
                (!((xa_sb_get_val(state[0], state[2])).is_none())) ||
                (!((xa_sb_get_val(concat(" ?gfn:", state[0]), state[3])).is_none())))) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat(" expected pair/list, got ", xa_gtyp_fmt_eval(t0, subst, None)))))));
        } else {
            cons(None, dyn_)
        }
    } else if (((hn == "assoc") || (hn == "member")) && (argc == 2)) {
        xa_gtyp_eval_assoc_member(hn, xa_gtyp_deref(nth(1, arg_vals), head(dyn_)), state, dyn_)
    } else {
        None
    }
}

/// `eval-bi-poly` bucket for sequence ops (`nth`, `elt`, `reverse`, `append`): carries indexed element types, tuples
/// delegate to `vecref`, and reverse keeps the full list shape.
// local
fn xa_gtyp_eval_bi_poly_seq(hn: Val, argc: Val, args_orig: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    if ((hn == "nth") && (argc == 2)) {
        let t1 = xa_gtyp_deref(nth(1, arg_vals), head(dyn_));
        if (pairp(t1) && (head(t1) == "g") && (nth(1, t1) == "list") && (xa_list_len(nth(2, t1)) == 1)) {
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(0, arg_vals)], vec!["i64"], state, dyn_);
            cons(xa_gtyp_resolve_eval(head(nth(2, t1)), head(dyn1), None), dyn1)
        } else if (pairp(t1) && (head(t1) == "g") && (nth(1, t1) == "pair") && (xa_list_len(nth(2, t1)) == 2)) {
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(0, arg_vals)], vec!["i64"], state, dyn_);
            xa_gtyp_pair_nth(head(args_orig), t1, state, dyn1)
        } else if ((t1 == "nil") || (xa_gtyp_tp_ref_kind(t1) == "nil")) {
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(0, arg_vals)], vec!["i64"], state, dyn_);
            cons("nil", dyn1)
        } else if (pairp(t1) && (head(t1) == "h") && (nth(1, t1) == "list")) {
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(0, arg_vals)], vec!["i64"], state, dyn_);
            xa_gtyp_hlist_elem(xa_nth_safe(2, t1), state, dyn1)
        } else {
            let gid = tail(dyn_);
            let uv = vec!["uv", gid];
            let dyn1 = cons(head(dyn_), (gid + 1));
            let dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, vec!["i64", vec!["g", "list", vec![uv]]], state, dyn1);
            let rt = xa_gtyp_resolve_eval(uv, head(dyn2), None);
            cons(xa_gtyp_own_uv_or_nil(rt, gid), dyn2)
        }
    } else if ((hn == "elt") && (argc == 2)) {
        let t0 = xa_gtyp_deref(nth(0, arg_vals), head(dyn_));
        if (pairp(t0) &&
            (head(t0) == "g") &&
            (xa_list_len(nth(2, t0)) == 1) &&
            ((nth(1, t0) == "list") || (nth(1, t0) == "vec"))) {
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
            cons(xa_gtyp_resolve_eval(head(nth(2, t0)), head(dyn1), None), dyn1)
        } else if (pairp(t0) && (head(t0) == "g") && (nth(1, t0) == "pair") && (xa_list_len(nth(2, t0)) == 2)) {
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
            xa_gtyp_pair_nth(nth(1, args_orig), t0, state, dyn1)
        } else if (pairp(t0) && (head(t0) == "h") && ((nth(1, t0) == "list") || (nth(1, t0) == "vec"))) {
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
            let idx = nth(1, args_orig);
            let lits = xa_nth_safe(2, t0);
            if ((nth(1, t0) == "vec") && pairp(lits) && numberp(idx) && (!f64p(idx))) {
                let n = xa_list_len(lits);
                let ridx = (if (idx < 0) { (n + idx) } else { idx });
                if ((ridx >= 0) && (ridx < n)) {
                    cons(xa_gtyp_resolve_eval(nth(ridx, lits), head(dyn1), None), dyn1)
                } else {
                    xa_gtyp_vecref_het_dyn(lits, state, dyn1)
                }
            } else if (nth(1, t0) == "list") {
                xa_gtyp_hlist_elem(lits, state, dyn1)
            } else {
                xa_gtyp_vecref_het_dyn(lits, state, dyn1)
            }
        } else if ((t0 == "str") || (xa_gtyp_tp_ref_kind(t0) == "str")) {
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
            cons("str", dyn1)
        } else if (xa_gtyp_tp_ref_kind(t0) == "nil") {
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
            cons("nil", dyn1)
        } else if al_truthy(&(xa_str_in(xa_gtyp_tp_ref_kind(t0), "vec", "pair"))) {
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
            cons((if al_truthy(&(state[10])) { xa_gtyp_tp_elem(t0, "#e") } else { None }), dyn1)
        } else if ((pairp(t0) && (head(t0) == "g") && (nth(1, t0) == "tuple")) ||
            al_truthy(&(xa_gtyp_nom_struct_or_adt_p(t0)))) {
            xa_gtyp_eval_vecref("at", args_orig, arg_vals, cons(None, None), state, dyn_)
        } else if (pairp(t0) && (head(t0) == "?")) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to elt expected non-nullable sequence, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))));
        } else if (al_truthy(&(xa_gtyp_is_pvec_type_p(t0))) ||
            (t0 == "map") ||
            (al_truthy(&(xa_gtyp_scalar_str_p(t0))) && (!(t0 == "str")) && (!(t0 == "nil"))) ||
            (pairp(t0) && (head(t0) == "fn")) ||
            (pairp(t0) &&
                (head(t0) == "tp") &&
                (!(al_truthy(&(xa_str_in(xa_gtyp_tp_ref_kind(t0), "vec", "str", "pair", "nil")))))) ||
            (al_truthy(&(xa_gtyp_or_p(t0))) && al_truthy(&(xa_gtyp_or_non_idx_p(nth(1, t0))))) ||
            (pairp(t0) &&
                ((head(t0) == "g") || (head(t0) == "m")) &&
                ((nth(1, t0) == "map") || (nth(1, t0) == "future")))) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to elt expected sequence, got ", xa_gtyp_fmt_eval(t0, head(dyn_), None)))));
        } else {
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec!["i64"], state, dyn_);
            cons(None, dyn1)
        }
    } else if ((hn == "reverse") && (argc == 1)) {
        let t0 = xa_gtyp_deref(head(arg_vals), head(dyn_));
        if ((t0 == "nil") || (xa_gtyp_tp_ref_kind(t0) == "nil")) {
            cons("nil", dyn_)
        } else if (xa_gtyp_tp_ref_kind(t0) == "pair") {
            cons(xa_gtyp_tp_derived(t0, "#rev", "pair"), dyn_)
        } else if (pairp(t0) && (head(t0) == "g") && (nth(1, t0) == "list") && (xa_list_len(nth(2, t0)) == 1)) {
            cons(t0, dyn_)
        } else if (pairp(t0) && (head(t0) == "g") && (nth(1, t0) == "pair") && (xa_list_len(nth(2, t0)) == 2)) {
            xa_gtyp_reverse_pair(t0, state, dyn_)
        } else if (pairp(t0) && (head(t0) == "h") && (nth(1, t0) == "list")) {
            cons(t0, dyn_)
        } else {
            cons(None, dyn_)
        }
    } else if (hn == "append") {
        let _ok = xa_gtyp_chk_append_args(arg_vals, state, head(dyn_));
        xa_gtyp_eval_append(arg_vals, dyn_, state[10])
    } else {
        None
    }
}

/// `eval-bi-poly` bucket for `map` ops (make-map/map, map-put, map-get/get, map-has/has, map-del/del, map-keys,
/// map-merge, map-from-pairs): generic unification with k/v uvars seeded on unknown destinations.
// local
fn xa_gtyp_eval_bi_poly_map(hn: Val, argc: Val, args_orig: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    if (((hn == "make-map") || (hn == "map")) && (argc == 0)) {
        let gid = tail(dyn_);
        cons(vec!["m", "map", vec![vec!["uv", gid], vec!["uv", (gid + 1)]]], cons(head(dyn_), (gid + 2)))
    } else if ((hn == "map-put") && (argc == 3)) {
        let tm = xa_gtyp_deref(nth(0, arg_vals), head(dyn_));
        if (tm.is_none() || (tm == "map")) {
            xa_gtyp_upd_keep_neg(hn, tail(arg_vals), cons("map", dyn_), state)
        } else if (xa_gtyp_tp_ref_kind(tm) == "map") {
            xa_gtyp_upd_keep_neg(hn, tail(arg_vals), cons(xa_gtyp_tp_derived(tm, "#p", "map"), dyn_), state)
        } else if (pairp(tm) && (head(tm) == "m") && (nth(1, tm) == "map") && (xa_list_len(nth(2, tm)) == 2)) {
            xa_gtyp_put_inferred_map_chk(hn, nth(2, tm), nth(1, arg_vals), nth(2, arg_vals), state, dyn_)
        } else {
            let gid = tail(dyn_);
            let uk = vec!["uv", gid];
            let uv = vec!["uv", (gid + 1)];
            let mexp = vec!["g", "map", vec![uk, uv]];
            let dyn1 = cons(head(dyn_), (gid + 2));
            let dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, vec![mexp, uk, uv], state, dyn1);
            cons(xa_gtyp_resolve_eval(mexp, head(dyn2), None), dyn2)
        }
    } else if (((hn == "map-get") || (hn == "get")) && (argc == 2)) {
        let tm = xa_gtyp_deref(nth(0, arg_vals), head(dyn_));
        if (xa_gtyp_tp_ref_kind(tm) == "map") {
            xa_gtyp_vecref_neg_chk(
                hn,
                tm,
                None,
                state,
                cons((if al_truthy(&(state[10])) { xa_gtyp_tp_elem(tm, "#v") } else { None }), dyn_)
            )
        } else if (pairp(tm) && (head(tm) == "m") && (nth(1, tm) == "map") && (xa_list_len(nth(2, tm)) == 2)) {
            let mk0 = xa_gtyp_deref(nth(0, nth(2, tm)), head(dyn_));
            let ek = (if (mk0 == "__het__") { None } else { mk0 });
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, tail(arg_vals), vec![ek], state, dyn_);
            cons(xa_gtyp_get_claim_val(nth(1, nth(2, tm)), head(dyn1)), dyn1)
        } else {
            let gid = tail(dyn_);
            let uk = vec!["uv", gid];
            let uv = vec!["uv", (gid + 1)];
            let mexp = vec!["g", "map", vec![uk, uv]];
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, arg_vals, vec![mexp, uk], state, cons(head(dyn_), (gid + 2)));
            cons(xa_gtyp_get_claim_val(uv, head(dyn1)), dyn1)
        }
    } else if (((hn == "map-has") || (hn == "has")) && (argc == 2)) {
        let tm = xa_gtyp_deref(nth(0, arg_vals), head(dyn_));
        if (xa_gtyp_tp_ref_kind(tm) == "map") {
            cons("bool", dyn_)
        } else if (pairp(tm) && (head(tm) == "m") && (nth(1, tm) == "map") && (xa_list_len(nth(2, tm)) == 2)) {
            let mk0 = xa_gtyp_deref(nth(0, nth(2, tm)), head(dyn_));
            let ek = (if (mk0 == "__het__") { None } else { mk0 });
            cons("bool", xa_gtyp_chk_arg_pairs(hn, tail(arg_vals), vec![ek], state, dyn_))
        } else {
            let gid = tail(dyn_);
            let uk = vec!["uv", gid];
            let uv = vec!["uv", (gid + 1)];
            let mexp = vec!["g", "map", vec![uk, uv]];
            let __th_1 = cons(head(dyn_), (gid + 2));
            let __th_2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, vec![mexp, uk], state, __th_1);
            cons("bool", __th_2)
        }
    } else if (((hn == "map-del") || (hn == "del")) && (argc == 2)) {
        let tm = xa_gtyp_deref(nth(0, arg_vals), head(dyn_));
        if (tm.is_none() || (tm == "map")) {
            cons("map", dyn_)
        } else if (xa_gtyp_tp_ref_kind(tm) == "map") {
            cons(xa_gtyp_tp_derived(tm, "#d", "map"), dyn_)
        } else if (pairp(tm) && (head(tm) == "m") && (nth(1, tm) == "map") && (xa_list_len(nth(2, tm)) == 2)) {
            let mk0 = xa_gtyp_deref(nth(0, nth(2, tm)), head(dyn_));
            let ek = (if (mk0 == "__het__") { None } else { mk0 });
            let dyn1 = xa_gtyp_chk_arg_pairs(hn, tail(arg_vals), vec![ek], state, dyn_);
            cons(xa_gtyp_resolve_eval(tm, head(dyn1), None), dyn1)
        } else {
            let gid = tail(dyn_);
            let uk = vec!["uv", gid];
            let uv = vec!["uv", (gid + 1)];
            let mexp = vec!["g", "map", vec![uk, uv]];
            let dyn1 = cons(head(dyn_), (gid + 2));
            let dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, vec![mexp, uk], state, dyn1);
            cons(xa_gtyp_resolve_eval(mexp, head(dyn2), None), dyn2)
        }
    } else if ((hn == "map-keys") && (argc == 1)) {
        let gid = tail(dyn_);
        let uk = vec!["uv", gid];
        let uv = vec!["uv", (gid + 1)];
        let mexp = vec!["g", "map", vec![uk, uv]];
        let dyn1 = cons(head(dyn_), (gid + 2));
        let dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, vec![mexp], state, dyn1);
        let rk = xa_gtyp_resolve_eval(uk, head(dyn2), None);
        if ((xa_gtyp_own_uv_or_nil(rk, gid)).is_none() || (rk == "__het__")) {
            let _n = xa_gtyp_vecref_neg_chk(hn, xa_gtyp_deref(head(arg_vals), head(dyn_)), None, state, cons(None, dyn2));
            cons("list", dyn2)
        } else {
            cons(vec!["g", "list", vec![rk]], dyn2)
        }
    } else if ((hn == "map-merge") && (argc == 2)) {
        xa_gtyp_eval_bi_poly_map_merge(hn, arg_vals, state, dyn_)
    } else if ((hn == "map-from-pairs") && (argc == 1)) {
        let t0 = xa_gtyp_deref(head(arg_vals), head(dyn_));
        if (pairp(t0) &&
            (head(t0) == "h") &&
            (nth(1, t0) == "list") &&
            al_truthy(&(state[10])) &&
            pairp(xa_nth_safe(2, t0))) {
            let hr = xa_gtyp_map_from_pairs_hlist(xa_nth_safe(2, t0), state, dyn_);
            if (!hr.is_none()) {
                xa_gtyp_upd_keep_neg(hn, arg_vals, hr, state)
            } else {
                let gid = tail(dyn_);
                let pexp = vec!["g", "list", vec![vec!["g", "pair", vec![vec!["uv", gid], vec!["uv", (gid + 1)]]]]];
                let dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, vec![pexp], state, cons(head(dyn_), (gid + 2)));
                xa_gtyp_upd_keep_neg(hn, arg_vals, cons("map", dyn2), state)
            }
        } else if (t0.is_none() ||
            (t0 == "__err__") ||
            (t0 == "list") ||
            (pairp(t0) && (head(t0) == "h") && (nth(1, t0) == "list"))) {
            xa_gtyp_upd_keep_neg(hn, arg_vals, cons("map", dyn_), state)
        } else {
            let gid = tail(dyn_);
            let uk = vec!["uv", gid];
            let uv = vec!["uv", (gid + 1)];
            let pexp = vec!["g", "list", vec![vec!["g", "pair", vec![uk, uv]]]];
            let dyn1 = cons(head(dyn_), (gid + 2));
            let dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, vec![pexp], state, dyn1);
            let rk = xa_gtyp_resolve_eval(uk, head(dyn2), None);
            let rv = xa_gtyp_resolve_eval(uv, head(dyn2), None);
            if ((xa_gtyp_own_uv_or_nil(rk, gid)).is_none() || (xa_gtyp_own_uv_or_nil(rv, (gid + 1))).is_none()) {
                xa_gtyp_upd_keep_neg(hn, arg_vals, cons("map", dyn2), state)
            } else {
                cons(vec!["g", "map", vec![rk, rv]], dyn2)
            }
        }
    } else {
        None
    }
}

/// `map-merge` arm of `xa-gtyp-eval-bi-poly-map`: preserves refined rigid-map provenance and strict-mode typed-pid
/// protocols across merged maps.
// local
fn xa_gtyp_eval_bi_poly_map_merge(hn: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    let t0 = xa_gtyp_deref(nth(0, arg_vals), head(dyn_));
    let t1 = xa_gtyp_deref(nth(1, arg_vals), head(dyn_));
    if ((t0 == "__err__") || (t1 == "__err__")) {
        cons("__err__", dyn_)
    } else if ((xa_gtyp_tp_ref_kind(t0) == "map") || (xa_gtyp_tp_ref_kind(t1) == "map")) {
        let gid = tail(dyn_);
        let m0 = vec!["g", "map", vec![vec!["uv", gid], vec!["uv", (gid + 1)]]];
        let m1 = vec!["g", "map", vec![vec!["uv", (gid + 2)], vec!["uv", (gid + 3)]]];
        let dyn1 = xa_gtyp_chk_arg_pairs(hn, arg_vals, vec![m0, m1], state, cons(head(dyn_), (gid + 4)));
        let base = (if (xa_gtyp_tp_ref_kind(t0) == "map") { t0 } else { t1 });
        xa_gtyp_upd_keep_neg(hn, vec![t0, t1], cons(xa_gtyp_tp_derived(base, "#m", "map"), dyn1), state)
    } else if (t0.is_none() || (t0 == "map") || t1.is_none() || (t1 == "map")) {
        let gid = tail(dyn_);
        let m0 = vec!["g", "map", vec![vec!["uv", gid], vec!["uv", (gid + 1)]]];
        let m1 = vec!["g", "map", vec![vec!["uv", (gid + 2)], vec!["uv", (gid + 3)]]];
        xa_gtyp_upd_keep_neg(
            hn,
            vec![t0, t1],
            {
                let __th_1 = cons(head(dyn_), (gid + 4));
                let __th_2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, vec![m0, m1], state, __th_1);
                cons("map", __th_2)
            },
            state
        )
    } else if (pairp(t0) &&
        (head(t0) == "m") &&
        (nth(1, t0) == "map") &&
        pairp(t1) &&
        (head(t1) == "m") &&
        (nth(1, t1) == "map")) {
        xa_gtyp_merge_inferred_maps(hn, nth(2, t0), nth(2, t1), state, dyn_)
    } else {
        let gid = tail(dyn_);
        let uk = vec!["uv", gid];
        let uv = vec!["uv", (gid + 1)];
        let mexp = vec!["g", "map", vec![uk, uv]];
        let dyn1 = cons(head(dyn_), (gid + 2));
        let dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, vec![mexp, mexp], state, dyn1);
        let rm = xa_gtyp_resolve_eval(mexp, head(dyn2), None);
        xa_gtyp_strict_pid_merge2(nth(0, arg_vals), nth(1, arg_vals), rm, dyn2, state[10])
    }
}

/// Normalizes a list of gradual base types into generic-unifier base terms.
pub fn xa_gtyp_norm_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_gtyp_norm_list(tail(xs), cons(xa_gtyp_norm_base(head(xs)), acc))
    }
}

/// Replaces the slot at index `k` with gradual `(list any)` when the rest parameter carries no annotation.
pub fn xa_rest_fix_loop(ts: Val, k: Val, i: Val, acc: Val) -> Val {
    if ts.is_none() {
        reverse(acc)
    } else if ((i == k) && head(ts).is_none()) {
        xa_rest_fix_loop(tail(ts), k, (i + 1), cons(vec!["g", "list", vec![None]], acc))
    } else {
        xa_rest_fix_loop(tail(ts), k, (i + 1), cons(head(ts), acc))
    }
}

/// Types an unannotated `&rest xs` binder as gradual `(list any)` inside the function body, using the
/// rest index recorded at scan time (the compiled parameter list no longer carries the `&rest` marker).
pub fn xa_rest_fix_ptypes(fname: Val, st0: Val, ptypes: Val) -> Val {
    let rhit = (if al_truthy(&(xa_rest_any_p(st0))) { xa_sb_get(concat(" ?rest:", fname), st0) } else { None });
    if rhit.is_none() {
        ptypes
    } else {
        xa_rest_fix_loop(ptypes, tail(rhit), 0, None)
    }
}

/// Continuation step of `xa-gtyp-fresh-uvs-eval` rebuilding instantiated `"g"`, `"m"`, `"h"`, `"values"`, `"?"`, `"fn"`, and `"u"` terms.
pub fn xa_gtyp_fresh_uvs_cont(val: Val, tmap: Val, uvmap: Val, kstk: Val, gid: Val) -> Val {
    if kstk.is_none() {
        vec![val, uvmap, gid]
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            let ndone = cons(val, nth(3, fr));
            let todo = nth(4, fr);
            if todo.is_none() {
                xa_gtyp_fresh_uvs_cont(vec![nth(1, fr), nth(2, fr), reverse(ndone)], tmap, uvmap, rem, gid)
            } else {
                xa_gtyp_fresh_uvs_eval(head(todo), tmap, uvmap, cons(vec![0, nth(1, fr), nth(2, fr), ndone, tail(todo)], rem), gid)
            }
        } else if (kind == 1) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_gtyp_fresh_uvs_eval(nth(3, fr), tmap, uvmap, cons(vec![2, reverse(ndone), nth(4, fr)], rem), gid)
            } else {
                xa_gtyp_fresh_uvs_eval(head(todo), tmap, uvmap, cons(vec![1, ndone, tail(todo), nth(3, fr), nth(4, fr)], rem), gid)
            }
        } else if (kind == 2) {
            xa_gtyp_fresh_uvs_cont(xa_gtyp_mk_fn(nth(1, fr), val, nth(2, fr)), tmap, uvmap, rem, gid)
        } else if (kind == 3) {
            xa_gtyp_fresh_uvs_eval(nth(1, fr), tmap, uvmap, cons(vec![4, val], rem), gid)
        } else if (kind == 4) {
            xa_gtyp_fresh_uvs_cont(vec!["u", nth(1, fr), val], tmap, uvmap, rem, gid)
        } else if (kind == 5) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            let expl = nth(3, fr);
            if todo.is_none() {
                xa_gtyp_fresh_uvs_cont(if al_truthy(&(expl)) {
                    vec!["values", reverse(ndone), true]
                } else {
                    vec!["values", reverse(ndone)]
                }, tmap, uvmap, rem, gid)
            } else {
                xa_gtyp_fresh_uvs_eval(head(todo), tmap, uvmap, cons(vec![5, ndone, tail(todo), expl], rem), gid)
            }
        } else if (kind == 9) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            let inf = nth(3, fr);
            if todo.is_none() {
                xa_gtyp_fresh_uvs_cont(xa_gtyp_mk_or_k(reverse(ndone), inf), tmap, uvmap, rem, gid)
            } else {
                xa_gtyp_fresh_uvs_eval(head(todo), tmap, uvmap, cons(vec![9, ndone, tail(todo), inf], rem), gid)
            }
        } else if (kind == 10) {
            xa_gtyp_fresh_uvs_cont(if (nth(2, fr)).is_none() {
                (if (nth(1, fr) == "vec") { vec!["g", "vec", vec![val]] } else { nth(1, fr) })
            } else {
                xa_gtyp_mk_vn_k(nth(1, fr), val, nth(2, fr), nth(3, fr))
            }, tmap, uvmap, rem, gid)
        } else if (kind == 11) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_gtyp_fresh_uvs_cont(xa_gtyp_mk_ja(reverse(ndone)), tmap, uvmap, rem, gid)
            } else {
                xa_gtyp_fresh_uvs_eval(head(todo), tmap, uvmap, cons(vec![11, ndone, tail(todo)], rem), gid)
            }
        } else {
            xa_gtyp_fresh_uvs_cont(xa_gtyp_mk_opt(val), tmap, uvmap, rem, gid)
        }
    }
}

/// Refreshes skolem `"tp"` parameters and `"uv"` variables in an inferred generic/function/nullable/values/union type at each call site.
pub fn xa_gtyp_fresh_uvs_eval(tp: Val, tmap: Val, uvmap: Val, kstk: Val, gid: Val) -> Val {
    if (pairp(tp) && (head(tp) == "tp") && (!tmap.is_none())) {
        let th = (if stringp(nth(1, tp)) { xa_gtyp_lr_get(nth(1, tp), tmap) } else { None });
        xa_gtyp_fresh_uvs_cont((if th.is_none() { tp } else { tail(th) }), tmap, uvmap, kstk, gid)
    } else if (pairp(tp) && (head(tp) == "uv")) {
        let uk = (nth(1, tp)).to_string();
        let uh = xa_avl_get(uk, uvmap);
        if (!uh.is_none()) {
            xa_gtyp_fresh_uvs_cont(tail(uh), tmap, uvmap, kstk, gid)
        } else {
            let nv = vec!["uv", gid];
            xa_gtyp_fresh_uvs_cont(nv, tmap, xa_avl_put(uk, nv, uvmap), kstk, (gid + 1))
        }
    } else if (pairp(tp) && ((head(tp) == "g") || (head(tp) == "m")) && pairp(nth(2, tp))) {
        let args = nth(2, tp);
        xa_gtyp_fresh_uvs_eval(head(args), tmap, uvmap, cons(vec![0, head(tp), nth(1, tp), None, tail(args)], kstk), gid)
    } else if (pairp(tp) && (head(tp) == "values") && pairp(nth(1, tp))) {
        let ts = nth(1, tp);
        xa_gtyp_fresh_uvs_eval(head(ts), tmap, uvmap, cons(vec![5, None, tail(ts), xa_nth_safe(2, tp)], kstk), gid)
    } else if al_truthy(&(xa_gtyp_or_p(tp))) {
        let ms = nth(1, tp);
        xa_gtyp_fresh_uvs_eval(head(ms), tmap, uvmap, cons(vec![9, None, tail(ms), xa_nth_safe(2, tp)], kstk), gid)
    } else if (al_truthy(&(xa_gtyp_ja_p(tp))) && pairp(nth(1, tp))) {
        let ms = nth(1, tp);
        xa_gtyp_fresh_uvs_eval(head(ms), tmap, uvmap, cons(vec![11, None, tail(ms)], kstk), gid)
    } else if (pairp(tp) && (head(tp) == "?")) {
        xa_gtyp_fresh_uvs_eval(nth(1, tp), tmap, uvmap, cons(vec![6], kstk), gid)
    } else if (pairp(tp) && (head(tp) == "fn")) {
        let fps = nth(1, tp);
        let fret = nth(2, tp);
        let feff = xa_gtyp_fn_eff(tp);
        if fps.is_none() {
            xa_gtyp_fresh_uvs_eval(fret, tmap, uvmap, cons(vec![2, None, feff], kstk), gid)
        } else {
            xa_gtyp_fresh_uvs_eval(head(fps), tmap, uvmap, cons(vec![1, None, tail(fps), fret, feff], kstk), gid)
        }
    } else if (pairp(tp) && (head(tp) == "u")) {
        xa_gtyp_fresh_uvs_eval(nth(1, tp), tmap, uvmap, cons(vec![3, nth(2, tp)], kstk), gid)
    } else if al_truthy(&(xa_gtyp_vn_p(tp))) {
        let lr = xa_vecn_fresh_len(nth(3, tp), tmap, uvmap, gid);
        xa_gtyp_fresh_uvs_eval(nth(2, tp), tmap, nth(1, lr), cons(vec![10, nth(1, tp), nth(0, lr), xa_nth_safe(4, tp)], kstk), nth(2, lr))
    } else {
        xa_gtyp_fresh_uvs_cont(tp, tmap, uvmap, kstk, gid)
    }
}

/// Continuation step of `xa-gtyp-inst-poly-eval` rebuilding instantiated let-polymorphic terms.
pub fn xa_gtyp_inst_poly_cont(val: Val, min_gid: Val, uvmap: Val, kstk: Val, gid: Val) -> Val {
    if kstk.is_none() {
        vec![val, uvmap, gid]
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            let ndone = cons(val, nth(3, fr));
            let todo = nth(4, fr);
            if todo.is_none() {
                xa_gtyp_inst_poly_cont(vec![nth(1, fr), nth(2, fr), reverse(ndone)], min_gid, uvmap, rem, gid)
            } else {
                xa_gtyp_inst_poly_eval(head(todo), min_gid, uvmap, cons(vec![0, nth(1, fr), nth(2, fr), ndone, tail(todo)], rem), gid)
            }
        } else if (kind == 1) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_gtyp_inst_poly_eval(nth(3, fr), min_gid, uvmap, cons(vec![2, reverse(ndone), nth(4, fr)], rem), gid)
            } else {
                xa_gtyp_inst_poly_eval(head(todo), min_gid, uvmap, cons(vec![1, ndone, tail(todo), nth(3, fr), nth(4, fr)], rem), gid)
            }
        } else if (kind == 2) {
            xa_gtyp_inst_poly_cont(xa_gtyp_mk_fn(nth(1, fr), val, nth(2, fr)), min_gid, uvmap, rem, gid)
        } else if (kind == 3) {
            xa_gtyp_inst_poly_eval(nth(1, fr), min_gid, uvmap, cons(vec![4, val], rem), gid)
        } else if (kind == 4) {
            xa_gtyp_inst_poly_cont(vec!["u", nth(1, fr), val], min_gid, uvmap, rem, gid)
        } else if (kind == 5) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            let expl = nth(3, fr);
            if todo.is_none() {
                xa_gtyp_inst_poly_cont(if al_truthy(&(expl)) {
                    vec!["values", reverse(ndone), true]
                } else {
                    vec!["values", reverse(ndone)]
                }, min_gid, uvmap, rem, gid)
            } else {
                xa_gtyp_inst_poly_eval(head(todo), min_gid, uvmap, cons(vec![5, ndone, tail(todo), expl], rem), gid)
            }
        } else if (kind == 9) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            let inf = nth(3, fr);
            if todo.is_none() {
                xa_gtyp_inst_poly_cont(xa_gtyp_mk_or_k(reverse(ndone), inf), min_gid, uvmap, rem, gid)
            } else {
                xa_gtyp_inst_poly_eval(head(todo), min_gid, uvmap, cons(vec![9, ndone, tail(todo), inf], rem), gid)
            }
        } else if (kind == 10) {
            xa_gtyp_inst_poly_cont(if (nth(2, fr)).is_none() {
                (if (nth(1, fr) == "vec") { vec!["g", "vec", vec![val]] } else { nth(1, fr) })
            } else {
                xa_gtyp_mk_vn_k(nth(1, fr), val, nth(2, fr), nth(3, fr))
            }, min_gid, uvmap, rem, gid)
        } else if (kind == 11) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_gtyp_inst_poly_cont(xa_gtyp_mk_ja(reverse(ndone)), min_gid, uvmap, rem, gid)
            } else {
                xa_gtyp_inst_poly_eval(head(todo), min_gid, uvmap, cons(vec![11, ndone, tail(todo)], rem), gid)
            }
        } else {
            xa_gtyp_inst_poly_cont(xa_gtyp_mk_opt(val), min_gid, uvmap, rem, gid)
        }
    }
}

/// Instantiates only lambda-local unification variables (`uid >= min_gid`) of a let-bound polymorphic function type.
pub fn xa_gtyp_inst_poly_eval(tp: Val, min_gid: Val, uvmap: Val, kstk: Val, gid: Val) -> Val {
    if (pairp(tp) && (head(tp) == "uv") && (nth(1, tp) >= min_gid)) {
        let uk = (nth(1, tp)).to_string();
        let uh = xa_avl_get(uk, uvmap);
        if (!uh.is_none()) {
            xa_gtyp_inst_poly_cont(tail(uh), min_gid, uvmap, kstk, gid)
        } else {
            let nv = vec!["uv", gid];
            xa_gtyp_inst_poly_cont(nv, min_gid, xa_avl_put(uk, nv, uvmap), kstk, (gid + 1))
        }
    } else if (pairp(tp) && ((head(tp) == "g") || (head(tp) == "m")) && pairp(nth(2, tp))) {
        let args = nth(2, tp);
        xa_gtyp_inst_poly_eval(head(args), min_gid, uvmap, cons(vec![0, head(tp), nth(1, tp), None, tail(args)], kstk), gid)
    } else if (pairp(tp) && (head(tp) == "values") && pairp(nth(1, tp))) {
        let ts = nth(1, tp);
        xa_gtyp_inst_poly_eval(head(ts), min_gid, uvmap, cons(vec![5, None, tail(ts), xa_nth_safe(2, tp)], kstk), gid)
    } else if al_truthy(&(xa_gtyp_or_p(tp))) {
        let ms = nth(1, tp);
        xa_gtyp_inst_poly_eval(head(ms), min_gid, uvmap, cons(vec![9, None, tail(ms), xa_nth_safe(2, tp)], kstk), gid)
    } else if (al_truthy(&(xa_gtyp_ja_p(tp))) && pairp(nth(1, tp))) {
        let ms = nth(1, tp);
        xa_gtyp_inst_poly_eval(head(ms), min_gid, uvmap, cons(vec![11, None, tail(ms)], kstk), gid)
    } else if (pairp(tp) && (head(tp) == "?")) {
        xa_gtyp_inst_poly_eval(nth(1, tp), min_gid, uvmap, cons(vec![6], kstk), gid)
    } else if (pairp(tp) && (head(tp) == "fn")) {
        let fps = nth(1, tp);
        let fret = nth(2, tp);
        let feff = xa_gtyp_fn_eff(tp);
        if fps.is_none() {
            xa_gtyp_inst_poly_eval(fret, min_gid, uvmap, cons(vec![2, None, feff], kstk), gid)
        } else {
            xa_gtyp_inst_poly_eval(head(fps), min_gid, uvmap, cons(vec![1, None, tail(fps), fret, feff], kstk), gid)
        }
    } else if (pairp(tp) && (head(tp) == "u")) {
        xa_gtyp_inst_poly_eval(nth(1, tp), min_gid, uvmap, cons(vec![3, nth(2, tp)], kstk), gid)
    } else if al_truthy(&(xa_gtyp_vn_p(tp))) {
        let lr = xa_vlu_inst_poly_len(nth(3, tp), min_gid, uvmap, gid);
        xa_gtyp_inst_poly_eval(nth(2, tp), min_gid, nth(1, lr), cons(vec![10, nth(1, tp), nth(0, lr), xa_nth_safe(4, tp)], kstk), nth(2, lr))
    } else {
        xa_gtyp_inst_poly_cont(tp, min_gid, uvmap, kstk, gid)
    }
}

/// Checks whether any type term in `stk` contains an unbound unification variable with `uid >= min_gid`.
pub fn xa_gtyp_has_uv_ge_p(stk: Val, min_gid: Val, subst: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let t0 = xa_gtyp_deref_raw(head(stk), subst);
        let rem = tail(stk);
        if (pairp(t0) && (head(t0) == "uv")) {
            if (nth(1, t0) >= min_gid) {
                true
            } else {
                xa_gtyp_has_uv_ge_p(rem, min_gid, subst)
            }
        } else if (pairp(t0) && ((head(t0) == "g") || (head(t0) == "m"))) {
            xa_gtyp_has_uv_ge_p(xa_rev_prepend(nth(2, t0), rem), min_gid, subst)
        } else if (pairp(t0) && (head(t0) == "values")) {
            xa_gtyp_has_uv_ge_p(xa_rev_prepend(nth(1, t0), rem), min_gid, subst)
        } else if al_truthy(&(xa_gtyp_or_p(t0))) {
            xa_gtyp_has_uv_ge_p(xa_rev_prepend(nth(1, t0), rem), min_gid, subst)
        } else if (al_truthy(&(xa_gtyp_ja_p(t0))) && pairp(nth(1, t0))) {
            xa_gtyp_has_uv_ge_p(xa_rev_prepend(nth(1, t0), rem), min_gid, subst)
        } else if (pairp(t0) && (head(t0) == "?")) {
            xa_gtyp_has_uv_ge_p(cons(nth(1, t0), rem), min_gid, subst)
        } else if (pairp(t0) && (head(t0) == "fn")) {
            xa_gtyp_has_uv_ge_p(cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)), min_gid, subst)
        } else if (pairp(t0) && (head(t0) == "u")) {
            xa_gtyp_has_uv_ge_p(cons(nth(1, t0), cons(nth(2, t0), rem)), min_gid, subst)
        } else if al_truthy(&(xa_gtyp_vn_p(t0))) {
            if al_truthy(&(xa_vlu_len_has_uv_ge_p(nth(3, t0), min_gid, subst))) {
                true
            } else {
                xa_gtyp_has_uv_ge_p(cons(nth(2, t0), rem), min_gid, subst)
            }
        } else {
            xa_gtyp_has_uv_ge_p(rem, min_gid, subst)
        }
    }
}

/// Tests whether the current function being checked has no declared parameter or return type annotations
/// and `--strict-types` is not active (gradual untyped legacy mode).
pub fn xa_gtyp_curfn_untyped_p(state: Val) -> Val {
    let fn_ = state[0];
    if state[10].is_none() {
        if (!(fn_ == "<top>")) {
            xa_gtyp_rawsig_untyped_p(xa_gtyp_raw_signature(fn_, state))
        } else {
            None
        }
    } else {
        None
    }
}

/// Widens one inferred (non-explicit) `"nil"`, `("?" T 'inf)`, or single-arg container carrying it.
pub fn xa_gtyp_widen_inf_opt_one(t0: Val) -> Val {
    if (t0 == "nil") {
        None
    } else if (pairp(t0) && (head(t0) == "?") && (!((xa_nth_safe(2, t0)).is_none()))) {
        None
    } else if (pairp(t0) &&
        (head(t0) == "g") &&
        ((nth(1, t0) == "list") || (nth(1, t0) == "vec")) &&
        pairp(nth(2, t0)) &&
        al_truthy(&({
            let e0 = head(nth(2, t0));
            (pairp(e0) && ((head(e0) == "?") && (!((xa_nth_safe(2, e0)).is_none()))))
        }))) {
        nth(1, t0)
    } else {
        t0
    }
}

/// Maps `xa-gtyp-widen-inf-opt-one` across every slot of an inferred `("values" ts)` list.
pub fn xa_gtyp_widen_inf_opt_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_gtyp_widen_inf_opt_list(tail(xs), cons(xa_gtyp_widen_inf_opt_one(head(xs)), acc))
    }
}

/// Widens inferred (non-explicit) `"nil"`, `("?" T 'inf)`, single-arg containers carrying it, and
/// unannotated `("values" ts)` slots for unannotated gradual defs.
pub fn xa_gtyp_widen_inf_opt(t0: Val) -> Val {
    if (pairp(t0) && (head(t0) == "values") && (xa_nth_safe(2, t0)).is_none()) {
        vec!["values", xa_gtyp_widen_inf_opt_list(nth(1, t0), None)]
    } else {
        xa_gtyp_widen_inf_opt_one(t0)
    }
}

/// Generalizes an unmutated `let`/`let*`-bound `("fn" ...)` carrying local UVs (`uid >= bgid`) into `("poly" bgid fn)`,
/// widening inferred (not explicit) `("?" T 'inf)` bindings only in unannotated `let`s of completely untyped gradual defs.
pub fn xa_gtyp_bind_val_type(vn: Val, val: Val, bgid: Val, mset: Val, subst: Val, state: Val) -> Val {
    if ((val == "__err__") || (!((xa_sb_has_p(vn, mset)).is_none()))) {
        None
    } else {
        let rval = xa_gtyp_resolve_eval(val, subst, None);
        if (pairp(rval) &&
            (head(rval) == "fn") &&
            al_truthy(&(xa_gtyp_has_uv_ge_p(vec![rval], bgid, subst)))) {
            let refs = (if subst.is_none() { None } else { subst.get(" ?efftp-refs") });
            let prefs = (if refs.is_none() { None } else { xa_gtyp_eff_refs_ge(refs, bgid, subst, None) });
            if prefs.is_none() {
                vec!["poly", bgid, rval]
            } else {
                vec!["poly", bgid, rval, prefs]
            }
        } else if al_truthy(&(xa_gtyp_curfn_untyped_p(state))) {
            xa_gtyp_widen_inf_opt(rval)
        } else {
            rval
        }
    }
}

/// Instantiates a `("poly" min_gid tp)` local binding on use, or returns a monomorphic binding unchanged.
pub fn xa_gtyp_env_lookup_inst(tp: Val, dyn_: Val) -> Val {
    if (pairp(tp) && (head(tp) == "poly")) {
        let ir = xa_gtyp_inst_poly_eval(nth(2, tp), nth(1, tp), None, None, tail(dyn_));
        let prefs = xa_nth_safe(3, tp);
        let s0 = head(dyn_);
        let s1 = if prefs.is_none() {
            s0
        } else {
            xa_avl_put(
                " ?efftp-refs",
                xa_gtyp_eff_remap_refs(
                    prefs,
                    nth(1, ir),
                    s0,
                    (if s0.is_none() { None } else { s0.get(" ?efftp-refs") })
                ),
                s0
            )
        };
        cons(nth(0, ir), cons(s1, nth(2, ir)))
    } else {
        cons(tp, dyn_)
    }
}

/// Reports whether any type in `xs` derefs to a concrete/rigid type (neither `nil` nor an unbound `"uv"`).
pub fn xa_gtyp_any_concrete_p(xs: Val, subst: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let d = xa_gtyp_deref(head(xs), subst);
        if ((!d.is_none()) && (!(pairp(d) && (head(d) == "uv")))) {
            true
        } else {
            xa_gtyp_any_concrete_p(tail(xs), subst)
        }
    }
}

/// Reports whether a function type `("fn" fps fret)` carries at least one concrete/rigid parameter or return type.
pub fn xa_gtyp_fn_has_concrete_p(ft: Val, subst: Val) -> Val {
    if pairp(ft) {
        if (head(ft) == "fn") {
            xa_gtyp_any_concrete_p(cons(nth(2, ft), nth(1, ft)), subst)
        } else {
            None
        }
    } else {
        None
    }
}

/// Checks whether an `ft2` gradual signature `(ptypes . rtype)` has all-0 (completely unannotated) types.
pub fn xa_gtyp_fhit_untyped_p(fhit: Val) -> Val {
    if fhit.is_none() {
        true
    } else {
        (if (tail(fhit) == 0) { xa_gtyp_all_zero_p(head(fhit)) } else { None })
    }
}

/// Predicate returning `t` when every element in a normalized parameter type list is `0` (`any`).
pub fn xa_gtyp_all_zero_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!(head(xs) == 0)) {
        None
    } else {
        xa_gtyp_all_zero_p(tail(xs))
    }
}

/// Builds a list of `n` `nil` (`any`) parameter slots for unannotated fixed-arity user functions.
pub fn xa_gtyp_mk_nils(n: i64, acc: Vec<Val>) -> Vec<Val> {
    if (n <= 0) {
        acc
    } else {
        xa_gtyp_mk_nils((n - 1), cons(None, acc))
    }
}

/// Generic return type of builtin `hn` at arity `argc`, preserving multi-value builtins like `ffi-f64-dot-norm-ptr`.
pub fn xa_gtyp_bi_ret_type(hn: Val, argc: Val) -> Val {
    if ((argc == 3) && (hn == "ffi-f64-dot-norm-ptr")) {
        vec!["values", vec!["f64", "f64"], true]
    } else if ((argc == 2) && (hn == "mod")) {
        "int"
    } else {
        xa_gtyp_norm_base(xa_typ_builtin_ret(hn, argc))
    }
}

/// Collects expected normalized parameter types for a fixed-arity builtin used as a first-class value.
pub fn xa_gtyp_bi_arg_types(bi: Val, arity: Val, idx: Val, acc: Val) -> Val {
    if (idx >= arity) {
        reverse(acc)
    } else {
        xa_gtyp_bi_arg_types(bi, arity, (idx + 1), cons(xa_gtyp_norm_base(xa_typ_builtin_arg_type(bi, arity, idx)), acc))
    }
}

/// Extracts the primary (first) value type when a multi-value `("values" ts ...)` appears in a single-value position.
pub fn xa_gtyp_primary_type(val: Val, subst: Val) -> Val {
    let d = xa_gtyp_deref(val, subst);
    if (pairp(d) && (head(d) == "values")) {
        if pairp(nth(1, d)) {
            head(nth(1, d))
        } else {
            "nil"
        }
    } else {
        val
    }
}

/// Fast predicate testing whether any argument type in `xs` resolves to a multi-value `("values" ...)` tuple.
pub fn xa_gtyp_primary_list_need_p(xs: Val, subst: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let x = head(xs);
        if (pairp(x) &&
            al_truthy(&({
                let d = xa_gtyp_deref(x, subst);
                (pairp(d) && (head(d) == "values"))
            }))) {
            true
        } else {
            xa_gtyp_primary_list_need_p(tail(xs), subst)
        }
    }
}

/// Applies `xa-gtyp-primary-type` to every element of a call-argument type list, reusing `xs` when none is `"values"`.
pub fn xa_gtyp_primary_list(xs: Val, subst: Val, acc: Val) -> Val {
    if (acc.is_none() && (xa_gtyp_primary_list_need_p(xs, subst)).is_none()) {
        xs
    } else {
        xa_gtyp_primary_list_loop(xs, subst, acc)
    }
}

/// Rebuilding loop for `xa-gtyp-primary-list` when at least one element resolves to `"values"`.
pub fn xa_gtyp_primary_list_loop(xs: Val, subst: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_gtyp_primary_list_loop(tail(xs), subst, cons(xa_gtyp_primary_type(head(xs), subst), acc))
    }
}

/// Looks up a module or external `.xao2` function's computed capability effect `("eff" mask efdecl)` from ` ?xfglobs` (` ?xf`/` ?xc`) and ` ?fneffdecl:` in `st0`.
pub fn xa_gtyp_fn_cap_eff(nm: Val, st0: Val) -> Val {
    if st0.is_none() {
        None
    } else {
        let globs = xa_sb_get_val(" ?xfglobs", st0);
        let hit = (if globs.is_none() { None } else { xa_sb_get(concat(" ?xf ", string_downcase(nm)), globs) });
        let efdecl = if al_truthy(&(xa_sb_has_p(" ?has_fneffdecl", st0))) {
            xa_sb_get_val(concat(" ?fneffdecl:", nm), st0)
        } else {
            None
        };
        if (!hit.is_none()) {
            vec!["eff", tail(hit), efdecl]
        } else {
            let xhit = (if globs.is_none() { None } else { xa_fncap_ext_lookup(nm, globs) });
            if (!xhit.is_none()) {
                vec!["eff", tail(xhit), efdecl]
            } else if (!efdecl.is_none()) {
                vec!["eff", 0, efdecl]
            } else {
                None
            }
        }
    }
}

/// Replaces rigid effect variable names belonging to `fneff` with named `("euv" ev)` placeholders at a polymorphic call site.
pub fn xa_gtyp_inst_eff_vars(evs: Val, fneff: Val, acc: Val) -> Val {
    if evs.is_none() {
        reverse(acc)
    } else {
        let ev = head(evs);
        xa_gtyp_inst_eff_vars(tail(evs), fneff, cons(
            (if (stringp(ev) && al_truthy(&(xa_str_in_list_p(ev, fneff)))) { vec!["euv", ev] } else { ev }),
            acc
        ))
    }
}

/// Checks whether any rigid effect variable name in `evs` belongs to `fneff`.
pub fn xa_gtyp_evars_any_in_p(evs: Val, fneff: Val) -> Val {
    if evs.is_none() {
        None
    } else if (stringp(head(evs)) && al_truthy(&(xa_str_in_list_p(head(evs), fneff)))) {
        true
    } else {
        xa_gtyp_evars_any_in_p(tail(evs), fneff)
    }
}

/// Substitutes each rigid effect variable in `evs` using `emap`. A variable bound to an UNKNOWN effect stands for
/// `!dyn` (bit 256): always for `'ndyn` (an argument of unknown type met it where nothing but this checker
/// accounts for it, such as the nominal `!e` of `(Router !e)`) and, for a nominal effect argument of a TYPE
/// (`nomty`), for `'dyn` too, so an unknown effect never reads back as a definite one a later `(Router !pure)`
/// could claim. An unbound variable (no argument mentions it, or the argument was the `nil` literal) and any
/// other `'dyn` binding (whose callable the capability pass's typed-effect argument checks account for)
/// contribute nothing; when nothing else remains (`open`) the result is `nil`, the unconstrained effect.
pub fn xa_gtyp_subst_eff_vars_loop(evs: Val, fneff: Val, emap: Val, mask: Val, outevs: Val, nomty: Val, open: Val) -> Val {
    if evs.is_none() {
        if (al_truthy(&(open)) && (mask == 0) && outevs.is_none()) {
            None
        } else {
            vec!["eff", mask, outevs]
        }
    } else {
        let ev = head(evs);
        if (stringp(ev) && al_truthy(&(xa_str_in_list_p(ev, fneff)))) {
            let hit = xa_avl_get(ev, emap);
            let hv = (if hit.is_none() { None } else { tail(hit) });
            if (al_eq(hv, sym("ndyn")) || (al_truthy(&(nomty)) && al_eq(hv, sym("dyn")))) {
                xa_gtyp_subst_eff_vars_loop(tail(evs), fneff, emap, (mask | 256), outevs, nomty, open)
            } else if (hv.is_none() || al_eq(hv, sym("dyn"))) {
                xa_gtyp_subst_eff_vars_loop(tail(evs), fneff, emap, mask, outevs, nomty, true)
            } else {
                xa_gtyp_subst_eff_vars_loop(tail(evs), fneff, emap, (mask | nth(1, hv)), xa_fncap_union_caps(nth(2, hv), outevs), nomty, open)
            }
        } else {
            xa_gtyp_subst_eff_vars_loop(tail(evs), fneff, emap, mask, if (stringp(ev) && al_truthy(&(xa_str_in_list_p(ev, outevs)))) {
                outevs
            } else {
                cons(ev, outevs)
            }, nomty, open)
        }
    }
}

/// Drops the effect variables of `fneff` from `evs`, keeping every other entry in order.
pub fn xa_gtyp_evars_minus(evs: Val, fneff: Val, acc: Val) -> Val {
    if evs.is_none() {
        reverse(acc)
    } else if (stringp(head(evs)) && al_truthy(&(xa_str_in_list_p(head(evs), fneff)))) {
        xa_gtyp_evars_minus(tail(evs), fneff, acc)
    } else {
        xa_gtyp_evars_minus(tail(evs), fneff, cons(head(evs), acc))
    }
}

/// Rewrites one `("eff" mask evars)` record under `mode`: `'inst` (call-site placeholders), `'erase` (a
/// first-class reference, which no call instantiates), `'subst` (a call's charge via `emap`) or `'substt` (an
/// instantiated TYPE via `emap`). `nomp` marks a nominal effect argument (`!e` of `(Router !e)`) rather than a
/// function type's effect slot: erasing one, or substituting a `'dyn` binding into one, yields `!dyn` instead of
/// the unconstrained `nil`, which would let the value pass for `(Router !pure)` and charge nothing.
pub fn xa_gtyp_eff_subst_one(ef: Val, fneff: Val, emap: Val, mode: Val, nomp: Val) -> Val {
    if (ef.is_none() || fneff.is_none()) {
        ef
    } else if al_eq(mode, sym("inst")) {
        vec!["eff", nth(1, ef), xa_gtyp_inst_eff_vars(nth(2, ef), fneff, None)]
    } else if al_eq(mode, sym("erase")) {
        if (xa_gtyp_evars_any_in_p(nth(2, ef), fneff)).is_none() {
            ef
        } else if al_truthy(&(nomp)) {
            vec!["eff", (nth(1, ef) | 256), xa_gtyp_evars_minus(nth(2, ef), fneff, None)]
        } else {
            None
        }
    } else {
        if al_truthy(&(xa_gtyp_evars_any_in_p(nth(2, ef), fneff))) {
            xa_gtyp_subst_eff_vars_loop(nth(2, ef), fneff, emap, nth(1, ef), None, (if al_truthy(&(nomp)) { al_eq(mode, sym("substt")) } else { None }), None)
        } else {
            ef
        }
    }
}

/// Explicit-stack type rewriter instantiating, substituting, or erasing `fneff` effect vars anywhere in `ty`.
pub fn xa_gtyp_rw_eff_eval(ty: Val, fneff: Val, emap: Val, mode: Val, kstk: Val) -> Val {
    if (ty.is_none() || fneff.is_none() || pairp(ty).is_none()) {
        xa_gtyp_rw_eff_cont(ty, fneff, emap, mode, kstk)
    } else {
        let tg = head(ty);
        if (tg == "fn") {
            let ps = nth(1, ty);
            let rt = nth(2, ty);
            let ef = xa_gtyp_eff_subst_one(xa_gtyp_fn_eff(ty), fneff, emap, mode, None);
            if ps.is_none() {
                xa_gtyp_rw_eff_eval(rt, fneff, emap, mode, cons(vec![1, None, ef], kstk))
            } else {
                xa_gtyp_rw_eff_eval(head(ps), fneff, emap, mode, cons(vec![0, None, tail(ps), rt, ef], kstk))
            }
        } else if (tg == "?") {
            xa_gtyp_rw_eff_eval(nth(1, ty), fneff, emap, mode, cons(vec![2, xa_nth_safe(2, ty)], kstk))
        } else if (tg == "values") {
            let ts = nth(1, ty);
            let fl = xa_nth_safe(2, ty);
            if ts.is_none() {
                xa_gtyp_rw_eff_cont(ty, fneff, emap, mode, kstk)
            } else {
                xa_gtyp_rw_eff_eval(head(ts), fneff, emap, mode, cons(vec![3, None, tail(ts), fl], kstk))
            }
        } else if ((tg == "g") || (tg == "m")) {
            let args = nth(2, ty);
            let lits = xa_nth_safe(3, ty);
            if args.is_none() {
                xa_gtyp_rw_eff_cont(ty, fneff, emap, mode, kstk)
            } else {
                xa_gtyp_rw_eff_eval(head(args), fneff, emap, mode, cons(vec![4, tg, nth(1, ty), None, tail(args), lits], kstk))
            }
        } else if (tg == "or") {
            let ms = nth(1, ty);
            if pairp(ms).is_none() {
                xa_gtyp_rw_eff_cont(ty, fneff, emap, mode, kstk)
            } else {
                xa_gtyp_rw_eff_eval(head(ms), fneff, emap, mode, cons(vec![5, None, tail(ms), xa_nth_safe(2, ty)], kstk))
            }
        } else if (tg == "u") {
            xa_gtyp_rw_eff_eval(nth(1, ty), fneff, emap, mode, cons(vec![6, nth(2, ty)], kstk))
        } else if (tg == "eff") {
            xa_gtyp_rw_eff_cont(xa_gtyp_eff_subst_one(ty, fneff, emap, mode, true), fneff, emap, mode, kstk)
        } else if (tg == "vn") {
            xa_gtyp_rw_eff_eval(nth(2, ty), fneff, emap, mode, cons(vec![8, nth(1, ty), nth(3, ty), xa_nth_safe(4, ty)], kstk))
        } else {
            xa_gtyp_rw_eff_cont(ty, fneff, emap, mode, kstk)
        }
    }
}

/// Continuation step for `xa-gtyp-rw-eff-eval` rebuilding rewritten function, optional, values, unique, union, and container types.
pub fn xa_gtyp_rw_eff_cont(val: Val, fneff: Val, emap: Val, mode: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let k = head(fr);
        if (k == 0) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_gtyp_rw_eff_eval(nth(3, fr), fneff, emap, mode, cons(vec![1, reverse(ndone), nth(4, fr)], rem))
            } else {
                xa_gtyp_rw_eff_eval(head(todo), fneff, emap, mode, cons(vec![0, ndone, tail(todo), nth(3, fr), nth(4, fr)], rem))
            }
        } else if (k == 1) {
            xa_gtyp_rw_eff_cont(xa_gtyp_mk_fn(nth(1, fr), val, nth(2, fr)), fneff, emap, mode, rem)
        } else if (k == 2) {
            let inf = nth(1, fr);
            xa_gtyp_rw_eff_cont((if inf.is_none() { vec!["?", val] } else { vec!["?", val, inf] }), fneff, emap, mode, rem)
        } else if (k == 3) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                let fl = nth(3, fr);
                xa_gtyp_rw_eff_cont((if fl.is_none() { vec!["values", reverse(ndone)] } else { vec!["values", reverse(ndone), fl] }), fneff, emap, mode, rem)
            } else {
                xa_gtyp_rw_eff_eval(head(todo), fneff, emap, mode, cons(vec![3, ndone, tail(todo), nth(3, fr)], rem))
            }
        } else if (k == 5) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            let inf = nth(3, fr);
            if todo.is_none() {
                xa_gtyp_rw_eff_cont(xa_gtyp_mk_or_k(reverse(ndone), inf), fneff, emap, mode, rem)
            } else {
                xa_gtyp_rw_eff_eval(head(todo), fneff, emap, mode, cons(vec![5, ndone, tail(todo), inf], rem))
            }
        } else if (k == 6) {
            xa_gtyp_rw_eff_eval(nth(1, fr), fneff, emap, mode, cons(vec![7, val], rem))
        } else if (k == 7) {
            xa_gtyp_rw_eff_cont(vec!["u", nth(1, fr), val], fneff, emap, mode, rem)
        } else if (k == 8) {
            xa_gtyp_rw_eff_cont(xa_gtyp_mk_vn_k(nth(1, fr), val, nth(2, fr), nth(3, fr)), fneff, emap, mode, rem)
        } else {
            let ndone = cons(val, nth(3, fr));
            let todo = nth(4, fr);
            if todo.is_none() {
                let lits = nth(5, fr);
                xa_gtyp_rw_eff_cont(if lits.is_none() {
                    vec![nth(1, fr), nth(2, fr), reverse(ndone)]
                } else {
                    vec![nth(1, fr), nth(2, fr), reverse(ndone), lits]
                }, fneff, emap, mode, rem)
            } else {
                xa_gtyp_rw_eff_eval(head(todo), fneff, emap, mode, cons(vec![4, nth(1, fr), nth(2, fr), ndone, tail(todo), nth(5, fr)], rem))
            }
        }
    }
}

/// Applies `xa-gtyp-rw-eff-eval` to every type in `pts`.
pub fn xa_gtyp_rw_eff_list(pts: Val, fneff: Val, emap: Val, mode: Val, acc: Val) -> Val {
    if pts.is_none() {
        reverse(acc)
    } else {
        xa_gtyp_rw_eff_list(tail(pts), fneff, emap, mode, cons(xa_gtyp_rw_eff_eval(head(pts), fneff, emap, mode, None), acc))
    }
}

/// Merges an actual effect `aef` (or `'dyn` when `nil`) into `emap` for each effect variable in `pevs` belonging to
/// `fneff`. A non-nil `invp` marks an INVARIANT occurrence (the effect argument of a nominal type such as `(Sink !e)`),
/// where a second, different actual effect is a type error rather than a bitwise union: `(Sink !pure)` and `(Sink !io)`
/// are unrelated types, so one `!e` can never stand for both.
pub fn xa_gtyp_bind_eff_evars_k(pevs: Val, aef: Val, fneff: Val, emap: Val, invp: Val) -> Val {
    if pevs.is_none() {
        emap
    } else {
        let ev = head(pevs);
        if (stringp(ev) && al_truthy(&(xa_str_in_list_p(ev, fneff)))) {
            let hit = xa_avl_get(ev, emap);
            let _ic = xa_gtyp_chk_eff_invariant(ev, hit, aef, invp);
            let nval = (if ((!hit.is_none()) && al_eq(tail(hit), sym("ndyn"))) { sym("ndyn") } else { (if aef.is_none() { sym("dyn") } else { (if hit.is_none() { aef } else { (if al_eq(tail(hit), sym("dyn")) { sym("dyn") } else { vec!["eff", (nth(1, tail(hit)) | nth(1, aef)), xa_fncap_union_caps(nth(2, aef), nth(2, tail(hit)))] }) }) }) });
            xa_gtyp_bind_eff_evars_k(tail(pevs), aef, fneff, xa_avl_put(ev, nval, emap), invp)
        } else {
            xa_gtyp_bind_eff_evars_k(tail(pevs), aef, fneff, emap, invp)
        }
    }
}

/// Rejects a second, different effect bound to the same effect variable at an invariant occurrence, comparing
/// effect sets order-insensitively and rejecting a definite non-!dyn effect paired with an unknown/dynamic one.
pub fn xa_gtyp_chk_eff_invariant(ev: Val, hit: Val, aef: Val, invp: Val) -> Val {
    if (invp.is_none() || hit.is_none() || aef.is_none()) {
        true
    } else if (al_eq(tail(hit), sym("dyn")) || al_eq(tail(hit), sym("ndyn"))) {
        if al_truthy(&(xa_gtyp_eff_definite_p(aef))) {
            panic!("{}", concat("Type error: effect argument !", concat(ev, concat(" of an invariant type is bound to both !dyn and ", xa_gtyp_fmt_eff(aef)))));
        } else {
            true
        }
    } else if (xa_gtyp_eff_eq_p(tail(hit), aef)).is_none() {
        panic!("{}", concat("Type error: effect argument !", concat(ev, concat(" of an invariant type is bound to both ", concat(xa_gtyp_fmt_eff(tail(hit)), concat(" and ", xa_gtyp_fmt_eff(aef)))))));
    } else {
        true
    }
}

/// Marks each effect variable of `fneff` in `evs` as `'ndyn` in invariant map `imap`, rejecting a conflict with an
/// already-pinned definite non-!dyn invariant effect.
pub fn xa_gtyp_bind_eff_inv_unk(evs: Val, fneff: Val, imap: Val) -> Val {
    if evs.is_none() {
        imap
    } else {
        let ev = head(evs);
        if (stringp(ev) && al_truthy(&(xa_str_in_list_p(ev, fneff)))) {
            let hit = xa_avl_get(ev, imap);
            if ((!hit.is_none()) && pairp(tail(hit)) && al_truthy(&(xa_gtyp_eff_definite_p(tail(hit))))) {
                panic!("{}", concat("Type error: effect argument !", concat(ev, concat(" of an invariant type is bound to both ", concat(xa_gtyp_fmt_eff(tail(hit)), " and !dyn")))));
            } else {
                xa_gtyp_bind_eff_inv_unk(tail(evs), fneff, xa_avl_put(ev, sym("ndyn"), imap))
            }
        } else {
            xa_gtyp_bind_eff_inv_unk(tail(evs), fneff, imap)
        }
    }
}

/// Covariant binding of effect variables, used where a wider effect still accepts a narrower actual one
/// (a callback parameter's own `(fn ... !e)` annotation).
pub fn xa_gtyp_bind_eff_evars(pevs: Val, aef: Val, fneff: Val, emap: Val) -> Val {
    xa_gtyp_bind_eff_evars_k(pevs, aef, fneff, emap, None)
}

/// Pushes parallel `(param-type . actual-type)` pairs onto a worklist `stk`.
pub fn xa_gtyp_push_type_pairs(ps: Val, as_: Val, stk: Val) -> Val {
    if (ps.is_none() || as_.is_none()) {
        stk
    } else {
        xa_gtyp_push_type_pairs(tail(ps), tail(as_), cons(cons(head(ps), head(as_)), stk))
    }
}

/// Pushes parallel `(list param-type actual-type invp)` items onto the effect-binding worklist `stk`.
pub fn xa_gtyp_push_eff_pairs(ps: Val, as_: Val, invp: Val, stk: Val) -> Val {
    if (ps.is_none() || as_.is_none()) {
        stk
    } else {
        xa_gtyp_push_eff_pairs(tail(ps), tail(as_), invp, cons(vec![head(ps), head(as_), invp], stk))
    }
}

/// Pushes `(list pt at_i invp)` for every actual type in `ats` onto `stk`.
pub fn xa_gtyp_push_eff_one_to_all(pt: Val, ats: Val, invp: Val, stk: Val) -> Val {
    if ats.is_none() {
        stk
    } else {
        xa_gtyp_push_eff_one_to_all(pt, tail(ats), invp, cons(vec![pt, head(ats), invp], stk))
    }
}

/// Pushes `(list pt_i at invp)` for every parameter type in `pts` onto `stk`.
pub fn xa_gtyp_push_eff_all_to_one(pts: Val, at: Val, invp: Val, stk: Val) -> Val {
    if pts.is_none() {
        stk
    } else {
        xa_gtyp_push_eff_all_to_one(tail(pts), at, invp, cons(vec![head(pts), at, invp], stk))
    }
}

/// Tests whether a union member has the same head shape as the actual argument type, so only the member
/// that can really be instantiated at this call site contributes effect bindings.
pub fn xa_gtyp_eff_or_shape_p(m: Val, at: Val) -> Val {
    (pairp(m) && (pairp(at) && (head(m) == head(at))))
}

/// Pushes the shape-matching members of a closed union onto the effect-binding worklist, carrying `invp`
/// so a union-wrapped callback (`(or (fn (i64) i64 !e) i64)`) still binds `!e` from the actual argument.
pub fn xa_gtyp_push_eff_or(ms: Val, at: Val, invp: Val, stk: Val) -> Val {
    if ms.is_none() {
        stk
    } else if al_truthy(&(xa_gtyp_eff_or_shape_p(head(ms), at))) {
        xa_gtyp_push_eff_or(tail(ms), at, invp, cons(vec![head(ms), at, invp], stk))
    } else {
        xa_gtyp_push_eff_or(tail(ms), at, invp, stk)
    }
}

/// Pushes the shape-matching cross product of a union parameter's members and a union ACTUAL's members, so
/// `(or (Router !e) i64)` still binds `!e` when the argument is itself the union `(or (Router !io) i64)`.
pub fn xa_gtyp_push_eff_or_ors(ms: Val, ats: Val, invp: Val, stk: Val) -> Val {
    if ats.is_none() {
        stk
    } else {
        xa_gtyp_push_eff_or_ors(ms, tail(ats), invp, xa_gtyp_push_eff_or(ms, head(ats), invp, stk))
    }
}

/// Element terms an actual vector-like type offers to one parameter element position: `(vec T)` and
/// `(vec T N)` offer their element, a heterogeneous or tuple term offers each slot, so a cross-tag
/// coercion (`(vec (fn ... !e))` from `(vec (fn ... !io) 2)`) never drops the effect binding.
pub fn xa_gtyp_eff_vec_elems(at: Val) -> Val {
    if pairp(at).is_none() {
        None
    } else if (head(at) == "vn") {
        vec![nth(2, at)]
    } else if ((head(at) == "g") && al_truthy(&(xa_str_in(nth(1, at), "vec", "tuple", "list", "pvec")))) {
        nth(2, at)
    } else if ((head(at) == "h") && al_truthy(&(xa_str_in(nth(1, at), "vec", "list")))) {
        nth(2, at)
    } else {
        None
    }
}

/// Tests whether a parameter type tag names a sequence container whose single element position accepts
/// every slot of a differently tagged actual sequence (`(list T)` from a `(pair A B)`, `(vec T)` from a tuple).
pub fn xa_gtyp_eff_seq_tag_p(nm: Val) -> Val {
    xa_str_in(nm, "vec", "list", "pvec", "tuple")
}

/// Marks every effect variable of `fneff` in `evs` as bound to an UNKNOWN effect `val` (`'dyn` or `'ndyn`, see
/// `xa-gtyp-subst-eff-vars-loop`); `'ndyn` absorbs every other binding and `'dyn` absorbs all but `'ndyn`.
pub fn xa_gtyp_bind_eff_mark(evs: Val, fneff: Val, emap: Val, val: Val) -> Val {
    if evs.is_none() {
        emap
    } else {
        let ev = head(evs);
        if (stringp(ev) && al_truthy(&(xa_str_in_list_p(ev, fneff)))) {
            let hit = xa_avl_get(ev, emap);
            xa_gtyp_bind_eff_mark(tail(evs), fneff, if ((!hit.is_none()) && al_eq(tail(hit), sym("ndyn"))) {
                emap
            } else {
                xa_avl_put(ev, val, emap)
            }, val)
        } else {
            xa_gtyp_bind_eff_mark(tail(evs), fneff, emap, val)
        }
    }
}

/// Tags every type in `pts` with invariant flag `invp`, prepending `(cons ty invp)` items onto `acc`.
pub fn xa_gtyp_tag_inv_list(pts: Val, invp: Val, acc: Val) -> Val {
    if pairp(pts).is_none() {
        acc
    } else {
        xa_gtyp_tag_inv_list(tail(pts), invp, cons(cons(head(pts), invp), acc))
    }
}

/// Tags each type argument of a `("g"/"m" name args)` term with per-position invariance (`'strict` and `'contra`
/// force `t`), prepending `(cons arg ninv)` items onto `acc`.
pub fn xa_gtyp_tag_inv_g(name: Val, mode: Val, args: Val, invp: Val, idx: Val, subst: Val, acc: Val) -> Val {
    if pairp(args).is_none() {
        acc
    } else {
        let m = xa_gtyp_inv_mode_at(name, mode, idx, subst);
        let ninv = (if al_truthy(&(invp)) { invp } else { (al_eq(m, sym("strict")) || al_eq(m, sym("contra"))) });
        xa_gtyp_tag_inv_g(name, mode, tail(args), invp, (idx + 1), subst, cons(cons(head(args), ninv), acc))
    }
}

/// Pushes paired `("g"/"m" name args)` parameter and actual types onto `xa-gtyp-bind-eff-work`'s worklist using
/// each argument position's computed variance (`'strict` and `'contra` force `ninv = t`).
pub fn xa_gtyp_push_eff_g_pairs(name: Val, mode: Val, pts: Val, ats: Val, invp: Val, idx: Val, subst: Val, acc: Val) -> Val {
    if (pairp(pts).is_none() || pairp(ats).is_none()) {
        acc
    } else {
        let m = xa_gtyp_inv_mode_at(name, mode, idx, subst);
        let ninv = (if (invp.is_none() && al_truthy(&(xa_gtyp_eff_cov_at_p(name, idx, subst)))) { sym("cov") } else { (if (al_truthy(&(invp)) || al_eq(m, sym("strict")) || al_eq(m, sym("contra"))) { true } else { None }) });
        xa_gtyp_push_eff_g_pairs(name, mode, tail(pts), tail(ats), invp, (idx + 1), subst, cons(vec![head(pts), head(ats), ninv], acc))
    }
}

/// Splits the effect variables a worklist of `(type . invp)` items mentions into `(fnevs . nomevs)`:
/// covariant callback effect slots go to `fnevs`, while nominal effect arguments (`!e` of `(Router !e)`),
/// function parameter types, and anything nested inside an invariant (`'strict`) or contravariant (`'contra`)
/// container/nominal position go to `nomevs`.
pub fn xa_gtyp_type_evars_split(stk: Val, fnevs: Val, nomevs: Val, subst: Val) -> Val {
    if stk.is_none() {
        cons(fnevs, nomevs)
    } else {
        let it = head(stk);
        let t0 = head(it);
        let invp = tail(it);
        let rem = tail(stk);
        if pairp(t0).is_none() {
            xa_gtyp_type_evars_split(rem, fnevs, nomevs, subst)
        } else if (head(t0) == "eff") {
            xa_gtyp_type_evars_split(rem, fnevs, xa_fncap_union_caps(nth(2, t0), nomevs), subst)
        } else if (head(t0) == "fn") {
            let ef = xa_gtyp_fn_eff(t0);
            let r1 = cons(cons(nth(2, t0), invp), xa_gtyp_tag_inv_list(nth(1, t0), true, rem));
            if al_truthy(&(invp)) {
                xa_gtyp_type_evars_split(r1, fnevs, (if pairp(ef) { xa_fncap_union_caps(nth(2, ef), nomevs) } else { nomevs }), subst)
            } else {
                xa_gtyp_type_evars_split(r1, (if pairp(ef) { xa_fncap_union_caps(nth(2, ef), fnevs) } else { fnevs }), nomevs, subst)
            }
        } else if ((head(t0) == "g") || (head(t0) == "m")) {
            let lits = xa_nth_safe(3, t0);
            let nm = nth(1, t0);
            xa_gtyp_type_evars_split(xa_gtyp_tag_inv_g(nm, xa_gtyp_inv_mode(nm), nth(2, t0), invp, 0, subst, (if pairp(lits) { xa_gtyp_tag_inv_list(lits, invp, rem) } else { rem })), fnevs, nomevs, subst)
        } else if (head(t0) == "h") {
            let lits = xa_nth_safe(2, t0);
            xa_gtyp_type_evars_split((if pairp(lits) { xa_gtyp_tag_inv_list(lits, invp, rem) } else { rem }), fnevs, nomevs, subst)
        } else if ((head(t0) == "or") || (head(t0) == "values")) {
            xa_gtyp_type_evars_split(xa_gtyp_tag_inv_list(nth(1, t0), invp, rem), fnevs, nomevs, subst)
        } else if (head(t0) == "?") {
            xa_gtyp_type_evars_split(cons(cons(nth(1, t0), invp), rem), fnevs, nomevs, subst)
        } else if (head(t0) == "u") {
            xa_gtyp_type_evars_split(cons(cons(nth(1, t0), invp), cons(cons(nth(2, t0), invp), rem)), fnevs, nomevs, subst)
        } else if (head(t0) == "vn") {
            xa_gtyp_type_evars_split(cons(cons(nth(2, t0), invp), rem), fnevs, nomevs, subst)
        } else {
            xa_gtyp_type_evars_split(rem, fnevs, nomevs, subst)
        }
    }
}

/// Binds every effect variable of `fneff` mentioned in `pts` (under invariant flag `invp` and substitution `subst`)
/// to an unknown effect, updating `(emap . imap)`: covariant slots mark `'dyn` in `emap`, nominal/invariant/
/// contravariant slots mark `'ndyn` in `imap`.
pub fn xa_gtyp_bind_eff_unknown_pair(pts: Val, invp: Val, fneff: Val, subst: Val, emap: Val, imap: Val) -> Val {
    let sp = xa_gtyp_type_evars_split(xa_gtyp_tag_inv_list(pts, invp, None), None, None, subst);
    cons(
        xa_gtyp_bind_eff_mark(head(sp), fneff, emap, sym("dyn")),
        xa_gtyp_bind_eff_inv_unk(tail(sp), fneff, imap)
    )
}

/// Reconciles invariant (`imap`) and covariant (`emap`) effect bindings for every callee effect parameter:
/// each invariant binding pins the parameter's exact effect, and any covariant binding must be a sub-effect of it.
pub fn xa_gtyp_reconcile_eff_maps(fneff: Val, emap: Val, imap: Val) -> Val {
    if fneff.is_none() {
        emap
    } else {
        let ev = head(fneff);
        let ihit = xa_avl_get(ev, imap);
        let chit = xa_avl_get(ev, emap);
        if ihit.is_none() {
            xa_gtyp_reconcile_eff_maps(tail(fneff), emap, imap)
        } else if (al_eq(tail(ihit), sym("ndyn")) || al_eq(tail(ihit), sym("dyn"))) {
            let nval = if (al_eq(tail(ihit), sym("ndyn")) || ((!chit.is_none()) && al_eq(tail(chit), sym("ndyn")))) {
                sym("ndyn")
            } else {
                sym("dyn")
            };
            xa_gtyp_reconcile_eff_maps(tail(fneff), xa_avl_put(ev, nval, emap), imap)
        } else if chit.is_none() {
            xa_gtyp_reconcile_eff_maps(tail(fneff), xa_avl_put(ev, tail(ihit), emap), imap)
        } else if (al_eq(tail(chit), sym("dyn")) || al_eq(tail(chit), sym("ndyn"))) {
            if al_truthy(&(xa_gtyp_eff_definite_p(tail(ihit)))) {
                panic!("{}", concat("Type error: effect argument !", concat(ev, concat(" of an invariant type is bound to both ", concat(xa_gtyp_fmt_eff(tail(ihit)), " and !dyn")))));
            } else {
                xa_gtyp_reconcile_eff_maps(tail(fneff), xa_avl_put(ev, tail(ihit), emap), imap)
            }
        } else if al_truthy(&(xa_gtyp_eff_sub_p(tail(chit), tail(ihit)))) {
            xa_gtyp_reconcile_eff_maps(tail(fneff), xa_avl_put(ev, tail(ihit), emap), imap)
        } else {
            panic!("{}", concat("Type error: effect argument !", concat(ev, concat(" of an invariant type is bound to both ", concat(xa_gtyp_fmt_eff(tail(ihit)), concat(" and ", xa_gtyp_fmt_eff(tail(chit))))))));
        }
    }
}

/// Effect variables of `fneff` that no raw parameter type in `rawps` mentions: only the return type publishes
/// them, so no argument can bind them.
pub fn xa_gtyp_ret_only_evars(rawps: Val, fneff: Val) -> Val {
    if fneff.is_none() {
        None
    } else {
        xa_gtyp_evars_minus(fneff, xa_fncap_rawt_evars(rawps, None), None)
    }
}

/// The `("eff" mask nil)` record of `fn`'s own inferred capabilities when it has return-only effect variables
/// and some capability, else nil. Every callable `fn`'s body builds into its result is charged to `fn`, so those
/// capabilities bound what a callback typed with such a variable can do; a function with none keeps the variable
/// polymorphic, as the phantom effect argument of a generated constructor (`make-Phantom`) needs.
pub fn xa_gtyp_ret_only_eff(fn_: Val, rawps: Val, fneff: Val, st0: Val) -> Val {
    if (xa_gtyp_ret_only_evars(rawps, fneff)).is_none() {
        None
    } else {
        let ce = xa_gtyp_fn_cap_eff(fn_, st0);
        let m = (if pairp(ce) { nth(1, ce) } else { 0 });
        if (numberp(m) && (!(m == 0))) {
            vec!["eff", m, None]
        } else {
            None
        }
    }
}

/// Binds each effect variable of `evs` the call left unbound in `emap` to `eff`.
pub fn xa_gtyp_bind_ro_loop(evs: Val, eff: Val, emap: Val) -> Val {
    if evs.is_none() {
        emap
    } else if (!((xa_avl_get(head(evs), emap)).is_none())) {
        xa_gtyp_bind_ro_loop(tail(evs), eff, emap)
    } else {
        xa_gtyp_bind_ro_loop(tail(evs), eff, xa_avl_put(head(evs), eff, emap))
    }
}

/// Binds the return-only effect variables of a call to `hn` to `hn`'s own capabilities (`xa-gtyp-ret-only-eff`),
/// so `(specs ls)` of `(def (specs !e) ((ls (list i64))) -> (list (ChildSpec sym sym !e)) (!io !actors !e) ...)`
/// reads back as `(list (ChildSpec sym sym (!io !actors)))`, never as a polymorphic result passing for `!pure`.
pub fn xa_gtyp_bind_ret_only(hn: Val, rawps: Val, fneff: Val, st0: Val, emap: Val) -> Val {
    let eff = xa_gtyp_ret_only_eff(hn, rawps, fneff, st0);
    if eff.is_none() {
        emap
    } else {
        xa_gtyp_bind_ro_loop(xa_gtyp_ret_only_evars(rawps, fneff), eff, emap)
    }
}

/// Extends the skolem type map of `fn`'s body check so each return-only effect variable reads as `fn`'s own
/// capabilities (`xa-gtyp-ret-only-eff`), exactly what every call site binds it to.
pub fn xa_gtyp_ret_only_tmap(fn_: Val, rawps: Val, st0: Val, tmap: Val) -> Val {
    let fneff = (if st0.is_none() { None } else { xa_sb_get_val(concat(" ?gfneff:", fn_), st0) });
    let eff = xa_gtyp_ret_only_eff(fn_, rawps, fneff, st0);
    if eff.is_none() {
        tmap
    } else {
        xa_gtyp_ro_tmap_loop(xa_gtyp_ret_only_evars(rawps, fneff), eff, tmap)
    }
}

/// Maps the effect token `!ev` of each `ev` in `evs` to `eff` in `tmap`.
pub fn xa_gtyp_ro_tmap_loop(evs: Val, eff: Val, tmap: Val) -> Val {
    if evs.is_none() {
        tmap
    } else {
        xa_gtyp_ro_tmap_loop(tail(evs), eff, xa_avl_put(concat("!", head(evs)), eff, tmap))
    }
}

/// True when actual type `at` says nothing about the effects the structured parameter type `pt` carries: gradual
/// `any`, an unbound unification variable, the heterogeneous-slot marker, a heterogeneous literal that records no
/// element types, or a bare container name standing for any instance of `pt`. A `(Router !e)` parameter met by
/// such an argument cannot bind `!e`; leaving it unbound would charge nothing for the callbacks inside.
pub fn xa_gtyp_eff_at_unknown_p(pt: Val, at: Val) -> Val {
    if at.is_none() {
        true
    } else if (at == "__het__") {
        true
    } else if stringp(at) {
        (if ((head(pt) == "g") || (head(pt) == "m")) { xa_gtyp_gradual_compat_p(pt, at) } else { None })
    } else if (head(at) == "uv") {
        true
    } else if (head(at) == "h") {
        xa_gtyp_het_elems(at).is_none()
    } else {
        None
    }
}

/// Explicit-worklist matcher binding callee effect parameters `fneff` from instantiated param types and actual arg
/// types. Each worklist entry carries `(list pt at invp)` so nominal effect arguments and types nested inside a
/// strict invariant container (`(pid M)`) pin exact bindings in `imap`, while covariant callback occurrences collect
/// lower bounds in `emap` checked as sub-effects by `xa-gtyp-reconcile-eff-maps`.
pub fn xa_gtyp_bind_eff_work(stk: Val, fneff: Val, subst: Val, emap: Val, imap: Val) -> Val {
    if stk.is_none() {
        xa_gtyp_reconcile_eff_maps(fneff, emap, imap)
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let pt = nth(0, it);
        let at = xa_gtyp_deref(nth(1, it), subst);
        let invp = nth(2, it);
        if (pt.is_none() || pairp(pt).is_none() || (at == "nil") || (at == "__err__")) {
            xa_gtyp_bind_eff_work(rem, fneff, subst, emap, imap)
        } else {
            let tg = head(pt);
            if ((xa_str_in(tg, "eff", "fn", "?", "or")).is_none() &&
                al_truthy(&(xa_gtyp_eff_at_unknown_p(pt, at)))) {
                let res = xa_gtyp_bind_eff_unknown_pair(vec![pt], invp, fneff, subst, emap, imap);
                xa_gtyp_bind_eff_work(rem, fneff, subst, head(res), tail(res))
            } else if (pairp(at) && (head(at) == "u")) {
                xa_gtyp_bind_eff_work(cons(vec![pt, nth(1, at), invp], cons(vec![pt, nth(2, at), invp], rem)), fneff, subst, emap, imap)
            } else if ((!(tg == "or")) && al_truthy(&(xa_gtyp_or_p(at)))) {
                xa_gtyp_bind_eff_work(xa_gtyp_push_eff_one_to_all(pt, nth(1, at), invp, rem), fneff, subst, emap, imap)
            } else if ((!(tg == "?")) && pairp(at) && (head(at) == "?")) {
                xa_gtyp_bind_eff_work(cons(vec![pt, nth(1, at), invp], rem), fneff, subst, emap, imap)
            } else if (tg == "fn") {
                let pef = xa_gtyp_fn_eff(pt);
                let atfn = (pairp(at) && (head(at) == "fn"));
                let aef0 = (if al_truthy(&(atfn)) { xa_gtyp_fn_eff(at) } else { None });
                let aef = (if (pairp(aef0) && al_truthy(&(xa_gtyp_evars_has_euv_p(nth(2, aef0))))) { None } else { aef0 });
                let hasp = (if (!pef.is_none()) { xa_gtyp_evars_any_in_p(nth(2, pef), fneff) } else { None });
                let emap1 = if (invp.is_none() && al_truthy(&(hasp))) {
                    xa_gtyp_bind_eff_evars(nth(2, pef), aef, fneff, emap)
                } else {
                    emap
                };
                let imap1 = if ((!invp.is_none()) && al_truthy(&(hasp))) {
                    if (!aef.is_none()) {
                        xa_gtyp_bind_eff_evars_k(nth(2, pef), aef, fneff, imap, true)
                    } else {
                        xa_gtyp_bind_eff_inv_unk(nth(2, pef), fneff, imap)
                    }
                } else {
                    imap
                };
                if al_truthy(&(atfn)) {
                    xa_gtyp_bind_eff_work(xa_gtyp_push_eff_pairs(nth(1, pt), nth(1, at), true, cons(vec![nth(2, pt), nth(2, at), invp], rem)), fneff, subst, emap1, imap1)
                } else {
                    let r1 = xa_gtyp_bind_eff_unknown_pair(vec![nth(2, pt)], invp, fneff, subst, emap1, imap1);
                    let r2 = xa_gtyp_bind_eff_unknown_pair(nth(1, pt), true, fneff, subst, head(r1), tail(r1));
                    xa_gtyp_bind_eff_work(rem, fneff, subst, head(r2), tail(r2))
                }
            } else if (tg == "?") {
                if (pairp(at) && (head(at) == "?")) {
                    xa_gtyp_bind_eff_work(cons(vec![nth(1, pt), nth(1, at), invp], rem), fneff, subst, emap, imap)
                } else if (at == "nil") {
                    xa_gtyp_bind_eff_work(rem, fneff, subst, emap, imap)
                } else {
                    xa_gtyp_bind_eff_work(cons(vec![nth(1, pt), at, invp], rem), fneff, subst, emap, imap)
                }
            } else if (((tg == "g") || (tg == "m")) &&
                pairp(at) &&
                ((head(at) == "g") || (head(at) == "m")) &&
                (nth(1, pt) == nth(1, at))) {
                xa_gtyp_bind_eff_work(xa_gtyp_push_eff_g_pairs(nth(1, pt), xa_gtyp_inv_mode(nth(1, pt)), nth(2, pt), nth(2, at), invp, 0, subst, rem), fneff, subst, emap, imap)
            } else if ((tg == "g") &&
                (nth(1, pt) == "pair") &&
                (xa_list_len(nth(2, pt)) == 2) &&
                pairp(at) &&
                ((head(at) == "g") || (head(at) == "h")) &&
                (nth(1, at) == "list") &&
                pairp(nth(2, at))) {
                xa_gtyp_bind_eff_work(cons(
                    vec![nth(0, nth(2, pt)), head(nth(2, at)), invp],
                    cons(vec![nth(1, nth(2, pt)), at, invp], rem)
                ), fneff, subst, emap, imap)
            } else if ((tg == "g") &&
                (nth(1, pt) == "list") &&
                (xa_list_len(nth(2, pt)) == 1) &&
                pairp(at) &&
                (head(at) == "g") &&
                (nth(1, at) == "pair") &&
                (xa_list_len(nth(2, at)) == 2)) {
                xa_gtyp_bind_eff_work(cons(
                    vec![head(nth(2, pt)), nth(0, nth(2, at)), invp],
                    cons(vec![pt, nth(1, nth(2, at)), invp], rem)
                ), fneff, subst, emap, imap)
            } else if ((tg == "g") &&
                (nth(1, pt) == "tuple") &&
                pairp(nth(2, pt)) &&
                pairp(xa_gtyp_eff_vec_elems(at))) {
                let es = xa_gtyp_eff_vec_elems(at);
                xa_gtyp_bind_eff_work(if (xa_list_len(es) == xa_list_len(nth(2, pt))) {
                    xa_gtyp_push_eff_pairs(nth(2, pt), es, invp, rem)
                } else {
                    xa_gtyp_push_eff_all_to_one(nth(2, pt), head(es), invp, rem)
                }, fneff, subst, emap, imap)
            } else if ((tg == "g") &&
                al_truthy(&(xa_gtyp_eff_seq_tag_p(nth(1, pt)))) &&
                (xa_list_len(nth(2, pt)) == 1) &&
                pairp(xa_gtyp_eff_vec_elems(at))) {
                xa_gtyp_bind_eff_work(xa_gtyp_push_eff_one_to_all(head(nth(2, pt)), xa_gtyp_eff_vec_elems(at), invp, rem), fneff, subst, emap, imap)
            } else if (tg == "or") {
                let ats = (if (pairp(at) && (head(at) == "or")) { nth(1, at) } else { vec![at] });
                let sel = xa_gtyp_push_eff_or_ors(nth(1, pt), ats, invp, None);
                xa_gtyp_bind_eff_work(xa_rev_prepend(
                    (if sel.is_none() { xa_gtyp_push_eff_all_to_one(nth(1, pt), at, invp, None) } else { sel }),
                    rem
                ), fneff, subst, emap, imap)
            } else if ((tg == "values") && pairp(at) && (head(at) == "values")) {
                xa_gtyp_bind_eff_work(xa_gtyp_push_eff_pairs(nth(1, pt), nth(1, at), invp, rem), fneff, subst, emap, imap)
            } else if (tg == "vn") {
                let es = xa_gtyp_eff_vec_elems(at);
                xa_gtyp_bind_eff_work((if es.is_none() { rem } else { xa_gtyp_push_eff_one_to_all(nth(2, pt), es, invp, rem) }), fneff, subst, emap, imap)
            } else if ((tg == "eff") && al_eq(invp, sym("cov"))) {
                let defp = (pairp(at) && ((head(at) == "eff") && (xa_gtyp_evars_has_euv_p(nth(2, at))).is_none()));
                let inp = xa_gtyp_evars_any_in_p(nth(2, pt), fneff);
                xa_gtyp_bind_eff_work(rem, fneff, subst, if (al_truthy(&(defp)) && al_truthy(&(inp))) {
                    xa_gtyp_bind_eff_evars(nth(2, pt), at, fneff, emap)
                } else {
                    emap
                }, (if (at.is_none() || inp.is_none()) { imap } else { (if al_truthy(&(defp)) { imap } else { xa_gtyp_bind_eff_inv_unk(nth(2, pt), fneff, imap) }) }))
            } else if (tg == "eff") {
                xa_gtyp_bind_eff_work(rem, fneff, subst, emap, (if (at.is_none() || (xa_gtyp_evars_any_in_p(nth(2, pt), fneff)).is_none()) { imap } else { (if (pairp(at) && (head(at) == "eff") && (xa_gtyp_evars_has_euv_p(nth(2, at))).is_none()) { xa_gtyp_bind_eff_evars_k(nth(2, pt), at, fneff, imap, true) } else { xa_gtyp_bind_eff_inv_unk(nth(2, pt), fneff, imap) }) }))
            } else {
                let res = xa_gtyp_bind_eff_unknown_pair(vec![pt], invp, fneff, subst, emap, imap);
                xa_gtyp_bind_eff_work(rem, fneff, subst, head(res), tail(res))
            }
        }
    }
}

/// Instantiates rigid effect parameters `fneff` inside instantiated callee parameter types `iptypes` at a call site.
pub fn xa_gtyp_inst_eff_ptypes(pts: Val, fneff: Val, acc: Val) -> Val {
    xa_gtyp_rw_eff_list(pts, fneff, None, sym("inst"), acc)
}

/// Unwraps an optional `("p" min_gid inner)` poly-scheme wrapper when inspecting local function types.
pub fn xa_gtyp_unwrap_poly(vt: Val) -> Val {
    if (pairp(vt) && (head(vt) == "p")) {
        nth(2, vt)
    } else {
        vt
    }
}

/// Analyzes a callable argument executed by a higher-order form (`xa-try`, `spawn`, `pmap*`, `pfold`, `__xa_future`,
/// `__xa_par_run`, `funcall`/`apply`, or an effect-polymorphic callee) inside a lambda body, returning
/// `(list nstk nmask nevs)` or `nil` when the callee is dynamic/unknown (an `extern-c` name is never a builtin).
pub fn xa_gtyp_lam_eff_ho_arg(targ: Val, shad: Val, env: Val, state: Val, subst: Val, rem: Val, mask: Val, evs: Val) -> Val {
    if al_truthy(&(xa_fncap_is_inline_lam_p(targ))) {
        let lh = xa_parse_lambda_hdr(tail(targ));
        let nshad = xa_sym_set_add_list(nth(1, lh), shad);
        vec![xa_push_exprs_with(nshad, rem, nth(4, lh)), mask, evs]
    } else if symbolp(targ) {
        let tn = targ.to_string();
        if al_truthy(&(xa_sb_has_p(tn, shad))) {
            None
        } else if (!((xa_avl_get(tn, head(env))).is_none())) {
            let vt = xa_gtyp_deref(xa_gtyp_unwrap_poly(tail(xa_avl_get(tn, head(env)))), subst);
            if (pairp(vt) && (head(vt) == "fn") && (!xa_gtyp_fn_eff(vt).is_none())) {
                let ve = xa_gtyp_fn_eff(vt);
                if al_truthy(&(xa_gtyp_evars_has_euv_p(nth(2, ve)))) {
                    None
                } else {
                    vec![rem, (mask | nth(1, ve)), xa_fncap_union_caps(nth(2, ve), evs)]
                }
            } else {
                None
            }
        } else if al_truthy(&(xa_sb_has_p(tn, state[1]))) {
            if ((!((xa_sb_get_val(concat(" ?fneffdecl:", tn), state[3])).is_none())) ||
                (!((xa_fncap_callee_eff_params(tn, state[3])).is_none()))) {
                None
            } else {
                let fe = xa_gtyp_fn_cap_eff(tn, state[3]);
                if fe.is_none() {
                    None
                } else {
                    vec![rem, (mask | nth(1, fe)), evs]
                }
            }
        } else if ((xa_extern_c_p(tn, state[3])).is_none() && (!xa_builtin_info(xa_bi_name(tn)).is_none())) {
            let bn = xa_bi_name(tn);
            let thk = xa_fncap_ho_kind(bn);
            if (!thk.is_none()) {
                None
            } else {
                let rc = xa_op_required_cap(bn);
                vec![rem, (if rc.is_none() { mask } else { (mask | xa_cap_one_mask(rc)) }), evs]
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Explicit-stack predicate testing whether a raw type mentions an effect var in `efdecl`, either on a nested
/// `(fn ... eff)` annotation or as the effect ARGUMENT of an effect-parameterized nominal type (`(Router !e)`);
/// missing the second form made every lambda that captures such a value look dynamic-effect.
pub fn xa_gtyp_rawt_has_evar_p(stk: Val, efdecl: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let t0 = head(stk);
        let rem = tail(stk);
        if (pairp(t0) && al_truthy(&(xa_proper_list_p(t0))) && symbolp(head(t0))) {
            let hs = string_downcase(head(t0).to_string());
            let as_ = tail(t0);
            if ((hs == "fn") && (xa_list_len(as_) == 3) && al_truthy(&(xa_proper_list_p(nth(0, as_))))) {
                let pe = xa_parse_fn_type_eff(nth(2, as_), None, None);
                if ((!pe.is_none()) && al_truthy(&(xa_fncap_any_in_list_p(nth(2, pe), efdecl)))) {
                    true
                } else {
                    xa_gtyp_rawt_has_evar_p(cons(nth(1, as_), xa_rev_prepend(nth(0, as_), rem)), efdecl)
                }
            } else if ((hs == "fn") && (xa_list_len(as_) == 2) && al_truthy(&(xa_proper_list_p(nth(0, as_))))) {
                xa_gtyp_rawt_has_evar_p(cons(nth(1, as_), xa_rev_prepend(nth(0, as_), rem)), efdecl)
            } else if al_truthy(&(xa_eff_list_targ_p(t0))) {
                xa_gtyp_rawt_has_evar_p(xa_rev_prepend(t0, rem), efdecl)
            } else {
                xa_gtyp_rawt_has_evar_p(xa_rev_prepend(as_, rem), efdecl)
            }
        } else {
            let ev = xa_eff_token_name(t0);
            if (stringp(ev) && al_truthy(&(xa_str_in_list_p(ev, efdecl)))) {
                true
            } else {
                xa_gtyp_rawt_has_evar_p(rem, efdecl)
            }
        }
    }
}

/// Verifies that every declared effect variable in `efdecl` occurs somewhere inside callee raw parameter types `rawps`.
pub fn xa_gtyp_rawps_cover_efdecl_p(efdecl: Val, rawps: Val) -> Val {
    if efdecl.is_none() {
        true
    } else if al_truthy(&(xa_gtyp_rawt_has_evar_p(rawps, vec![head(efdecl)]))) {
        xa_gtyp_rawps_cover_efdecl_p(tail(efdecl), rawps)
    } else {
        None
    }
}

/// Pushes `(rawp . elem)` pairs for every element of `xs` onto a poly-arg matching worklist `stk`.
pub fn xa_gtyp_lam_eff_push_one_to_all(rawp: Val, xs: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else {
        xa_gtyp_lam_eff_push_one_to_all(rawp, tail(xs), cons(cons(rawp, head(xs)), stk))
    }
}

/// Pushes all non-tail expressions of a non-empty `progn` onto `rem`, returning `(last-expr . new-rem)`.
pub fn xa_gtyp_lam_eff_push_progn(xs: Val, shad: Val, rem: Val) -> Val {
    if tail(xs).is_none() {
        cons(head(xs), rem)
    } else {
        xa_gtyp_lam_eff_push_progn(tail(xs), shad, cons(cons(head(xs), shad), rem))
    }
}

/// Explicit-stack folder extracting `(mask . evs)` contributed to `efdecl` from `(raw-param-type . var-type)` pairs for
/// local variables passed to top-level or nested (`?`, `list`, `vec`, `pair`, `tuple`, etc.) effect-polymorphic params.
pub fn xa_gtyp_lam_eff_ty_fold(stk: Val, efdecl: Val, subst: Val, mask: Val, evs: Val) -> Val {
    if stk.is_none() {
        cons(mask, evs)
    } else {
        let pr = head(stk);
        let rem = tail(stk);
        let rawp = head(pr);
        let vt = xa_gtyp_deref(xa_gtyp_unwrap_poly(tail(pr)), subst);
        if (!(al_truthy(&(xa_gtyp_rawt_has_evar_p(vec![rawp], efdecl))))) {
            xa_gtyp_lam_eff_ty_fold(rem, efdecl, subst, mask, evs)
        } else if (pairp(vt) && (head(vt) == "u")) {
            xa_gtyp_lam_eff_ty_fold(cons(cons(rawp, nth(1, vt)), cons(cons(rawp, nth(2, vt)), rem)), efdecl, subst, mask, evs)
        } else if ((!xa_eff_token_name(rawp).is_none()) || al_truthy(&(xa_eff_list_targ_p(rawp)))) {
            if (pairp(vt) && (head(vt) == "eff") && (xa_gtyp_evars_has_euv_p(nth(2, vt))).is_none()) {
                xa_gtyp_lam_eff_ty_fold(rem, efdecl, subst, (mask | nth(1, vt)), xa_fncap_union_caps(nth(2, vt), evs))
            } else {
                None
            }
        } else if (!(pairp(rawp) && al_truthy(&(xa_proper_list_p(rawp))) && symbolp(head(rawp)))) {
            None
        } else {
            let hs0 = string_downcase(head(rawp).to_string());
            let hs = if ((hs0.len() > 1) && (al_at(hs0, 0) == 33)) {
                (&hs0[1..hs0.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            } else {
                hs0
            };
            let as_ = tail(rawp);
            if ((hs == "fn") && (xa_list_len(as_) == 3) && al_truthy(&(xa_proper_list_p(nth(0, as_))))) {
                if (!(pairp(vt) && (head(vt) == "fn"))) {
                    None
                } else {
                    let pe = xa_parse_fn_type_eff(nth(2, as_), None, None);
                    let has_out = (if (!pe.is_none()) { xa_fncap_any_in_list_p(nth(2, pe), efdecl) } else { None });
                    let has_in = xa_gtyp_rawt_has_evar_p(cons(nth(1, as_), nth(0, as_)), efdecl);
                    let ve = xa_gtyp_fn_eff(vt);
                    if (al_truthy(&(has_out)) && (ve.is_none() || al_truthy(&(xa_gtyp_evars_has_euv_p(nth(2, ve)))))) {
                        None
                    } else {
                        let m1 = (if al_truthy(&(has_out)) { (mask | nth(1, ve)) } else { mask });
                        let e1 = (if al_truthy(&(has_out)) { xa_fncap_union_caps(nth(2, ve), evs) } else { evs });
                        if al_truthy(&(has_in)) {
                            if (!(xa_list_len(nth(0, as_)) == xa_list_len(nth(1, vt)))) {
                                None
                            } else {
                                xa_gtyp_lam_eff_ty_fold(cons(cons(nth(1, as_), nth(2, vt)), xa_gtyp_push_type_pairs(nth(0, as_), nth(1, vt), rem)), efdecl, subst, m1, e1)
                            }
                        } else {
                            xa_gtyp_lam_eff_ty_fold(rem, efdecl, subst, m1, e1)
                        }
                    }
                }
            } else if ((hs == "fn") && (xa_list_len(as_) == 2) && al_truthy(&(xa_proper_list_p(nth(0, as_))))) {
                if (pairp(vt) && (head(vt) == "fn") && (xa_list_len(nth(0, as_)) == xa_list_len(nth(1, vt)))) {
                    xa_gtyp_lam_eff_ty_fold(cons(cons(nth(1, as_), nth(2, vt)), xa_gtyp_push_type_pairs(nth(0, as_), nth(1, vt), rem)), efdecl, subst, mask, evs)
                } else {
                    None
                }
            } else if ((hs == "?") && (xa_list_len(as_) == 1)) {
                if (vt == "nil") {
                    xa_gtyp_lam_eff_ty_fold(rem, efdecl, subst, mask, evs)
                } else if (pairp(vt) && (head(vt) == "?")) {
                    xa_gtyp_lam_eff_ty_fold(cons(cons(head(as_), nth(1, vt)), rem), efdecl, subst, mask, evs)
                } else {
                    xa_gtyp_lam_eff_ty_fold(cons(cons(head(as_), vt), rem), efdecl, subst, mask, evs)
                }
            } else if ((hs == "list") && (xa_list_len(as_) == 1) && (vt == "nil")) {
                xa_gtyp_lam_eff_ty_fold(rem, efdecl, subst, mask, evs)
            } else if ((hs == "list") &&
                (xa_list_len(as_) == 1) &&
                pairp(vt) &&
                (head(vt) == "g") &&
                (nth(1, vt) == "pair") &&
                (xa_list_len(nth(2, vt)) == 2)) {
                xa_gtyp_lam_eff_ty_fold(cons(cons(head(as_), nth(0, nth(2, vt))), cons(cons(rawp, nth(1, nth(2, vt))), rem)), efdecl, subst, mask, evs)
            } else if ((hs == "vec") &&
                (xa_list_len(as_) == 1) &&
                pairp(vt) &&
                (head(vt) == "g") &&
                (nth(1, vt) == "tuple")) {
                xa_gtyp_lam_eff_ty_fold(xa_gtyp_lam_eff_push_one_to_all(head(as_), nth(2, vt), rem), efdecl, subst, mask, evs)
            } else if ((hs == "tuple") &&
                pairp(vt) &&
                (head(vt) == "g") &&
                (nth(1, vt) == "vec") &&
                pairp(xa_nth_safe(3, vt)) &&
                (xa_list_len(nth(3, vt)) == xa_list_len(as_))) {
                xa_gtyp_lam_eff_ty_fold(xa_gtyp_push_type_pairs(as_, nth(3, vt), rem), efdecl, subst, mask, evs)
            } else if (pairp(vt) && (head(vt) == "h") && pairp(xa_nth_safe(2, vt))) {
                if ((hs == nth(1, vt)) && (xa_list_len(as_) == 1)) {
                    xa_gtyp_lam_eff_ty_fold(xa_gtyp_lam_eff_push_one_to_all(head(as_), nth(2, vt), rem), efdecl, subst, mask, evs)
                } else if ((hs == "tuple") && (nth(1, vt) == "vec") && (xa_list_len(as_) == xa_list_len(nth(2, vt)))) {
                    xa_gtyp_lam_eff_ty_fold(xa_gtyp_push_type_pairs(as_, nth(2, vt), rem), efdecl, subst, mask, evs)
                } else {
                    None
                }
            } else if (pairp(vt) &&
                ((head(vt) == "g") || (head(vt) == "m")) &&
                (nth(1, vt) == hs) &&
                (xa_list_len(nth(2, vt)) == xa_list_len(as_))) {
                xa_gtyp_lam_eff_ty_fold(xa_gtyp_push_type_pairs(as_, nth(2, vt), rem), efdecl, subst, mask, evs)
            } else {
                None
            }
        }
    }
}

/// Explicit-stack worker matching call arguments against effect-polymorphic raw parameter types (including nested
/// `(? (fn ... !e))`, `(list (fn ... !e))`, `(vec ...)`, `(pair ...)`, `(tuple ...)`, and typed local vars).
pub fn xa_gtyp_lam_eff_poly_work(stk: Val, efdecl: Val, shad: Val, env: Val, state: Val, subst: Val, rem: Val, mask: Val, evs: Val) -> Val {
    if stk.is_none() {
        vec![rem, mask, evs]
    } else {
        let pr = head(stk);
        let srem = tail(stk);
        let rawp = head(pr);
        let arg = tail(pr);
        if (!(al_truthy(&(xa_gtyp_rawt_has_evar_p(vec![rawp], efdecl))))) {
            xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, cons(cons(arg, shad), rem), mask, evs)
        } else if (pairp(arg) &&
            al_truthy(&(xa_proper_list_p(arg))) &&
            symbolp(head(arg)) &&
            (head(arg).to_string() == "if") &&
            (xa_list_len(tail(arg)) == 3)) {
            xa_gtyp_lam_eff_poly_work(cons(cons(rawp, nth(2, arg)), cons(cons(rawp, nth(3, arg)), srem)), efdecl, shad, env, state, subst, cons(cons(nth(1, arg), shad), rem), mask, evs)
        } else if (pairp(arg) &&
            al_truthy(&(xa_proper_list_p(arg))) &&
            symbolp(head(arg)) &&
            (head(arg).to_string() == "progn") &&
            pairp(tail(arg))) {
            let pgr = xa_gtyp_lam_eff_push_progn(tail(arg), shad, rem);
            xa_gtyp_lam_eff_poly_work(cons(cons(rawp, head(pgr)), srem), efdecl, shad, env, state, subst, tail(pgr), mask, evs)
        } else if (!(pairp(rawp) && al_truthy(&(xa_proper_list_p(rawp))) && symbolp(head(rawp)))) {
            None
        } else {
            let hs0 = string_downcase(head(rawp).to_string());
            let hs = if ((hs0.len() > 1) && (al_at(hs0, 0) == 33)) {
                (&hs0[1..hs0.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            } else {
                hs0
            };
            let as_ = tail(rawp);
            let lhit = if (symbolp(arg) && (!arg.is_none()) && (xa_sb_has_p(arg.to_string(), shad)).is_none()) {
                xa_avl_get(arg.to_string(), head(env))
            } else {
                None
            };
            if ((hs == "fn") && (xa_list_len(as_) == 3) && al_truthy(&(xa_proper_list_p(nth(0, as_))))) {
                if al_truthy(&(xa_gtyp_rawt_has_evar_p(cons(nth(1, as_), nth(0, as_)), efdecl))) {
                    if lhit.is_none() {
                        None
                    } else {
                        let tr = xa_gtyp_lam_eff_ty_fold(vec![cons(rawp, tail(lhit))], efdecl, subst, mask, evs);
                        if tr.is_none() {
                            None
                        } else {
                            xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr))
                        }
                    }
                } else {
                    let r = xa_gtyp_lam_eff_ho_arg(arg, shad, env, state, subst, rem, mask, evs);
                    if r.is_none() {
                        None
                    } else {
                        xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, nth(0, r), nth(1, r), nth(2, r))
                    }
                }
            } else if ((hs == "?") && (xa_list_len(as_) == 1)) {
                if (arg.is_none() || (arg == vec![sym("quote"), None])) {
                    xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, rem, mask, evs)
                } else if (!lhit.is_none()) {
                    let tr = xa_gtyp_lam_eff_ty_fold(vec![cons(rawp, tail(lhit))], efdecl, subst, mask, evs);
                    if tr.is_none() {
                        None
                    } else {
                        xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr))
                    }
                } else {
                    xa_gtyp_lam_eff_poly_work(cons(cons(head(as_), arg), srem), efdecl, shad, env, state, subst, rem, mask, evs)
                }
            } else if ((hs == "list") && (xa_list_len(as_) == 1)) {
                if (arg.is_none() || (arg == vec![sym("quote"), None])) {
                    xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, rem, mask, evs)
                } else if (!lhit.is_none()) {
                    let tr = xa_gtyp_lam_eff_ty_fold(vec![cons(rawp, tail(lhit))], efdecl, subst, mask, evs);
                    if tr.is_none() {
                        None
                    } else {
                        xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr))
                    }
                } else if (pairp(arg) && al_truthy(&(xa_proper_list_p(arg))) && symbolp(head(arg))) {
                    let ahn = head(arg).to_string();
                    let abn = xa_bi_name(ahn);
                    if (al_truthy(&(xa_sb_has_p(ahn, shad))) ||
                        al_truthy(&(xa_sb_has_p(ahn, state[1]))) ||
                        (!((xa_avl_get(ahn, head(env))).is_none())) ||
                        al_truthy(&(xa_extern_c_p(ahn, state[3])))) {
                        None
                    } else if (abn == "list") {
                        xa_gtyp_lam_eff_poly_work(xa_gtyp_lam_eff_push_one_to_all(head(as_), tail(arg), srem), efdecl, shad, env, state, subst, rem, mask, evs)
                    } else if ((abn == "cons") && (xa_list_len(tail(arg)) == 2)) {
                        xa_gtyp_lam_eff_poly_work(cons(cons(head(as_), nth(1, arg)), cons(cons(rawp, nth(2, arg)), srem)), efdecl, shad, env, state, subst, rem, mask, evs)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else if ((hs == "vec") && (xa_list_len(as_) == 1)) {
                if (!lhit.is_none()) {
                    let tr = xa_gtyp_lam_eff_ty_fold(vec![cons(rawp, tail(lhit))], efdecl, subst, mask, evs);
                    if tr.is_none() {
                        None
                    } else {
                        xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr))
                    }
                } else if (pairp(arg) && al_truthy(&(xa_proper_list_p(arg))) && symbolp(head(arg))) {
                    let ahn = head(arg).to_string();
                    let abn = xa_bi_name(ahn);
                    if ((xa_sb_has_p(ahn, shad)).is_none() &&
                        (xa_sb_has_p(ahn, state[1])).is_none() &&
                        (xa_avl_get(ahn, head(env))).is_none() &&
                        (xa_extern_c_p(ahn, state[3])).is_none() &&
                        (abn == "vec")) {
                        xa_gtyp_lam_eff_poly_work(xa_gtyp_lam_eff_push_one_to_all(head(as_), tail(arg), srem), efdecl, shad, env, state, subst, rem, mask, evs)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else if ((hs == "pair") && (xa_list_len(as_) == 2)) {
                if (!lhit.is_none()) {
                    let tr = xa_gtyp_lam_eff_ty_fold(vec![cons(rawp, tail(lhit))], efdecl, subst, mask, evs);
                    if tr.is_none() {
                        None
                    } else {
                        xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr))
                    }
                } else if (pairp(arg) &&
                    al_truthy(&(xa_proper_list_p(arg))) &&
                    symbolp(head(arg)) &&
                    (xa_list_len(tail(arg)) == 2)) {
                    let ahn = head(arg).to_string();
                    let abn = xa_bi_name(ahn);
                    if ((xa_sb_has_p(ahn, shad)).is_none() &&
                        (xa_sb_has_p(ahn, state[1])).is_none() &&
                        (xa_avl_get(ahn, head(env))).is_none() &&
                        (xa_extern_c_p(ahn, state[3])).is_none() &&
                        (abn == "cons")) {
                        xa_gtyp_lam_eff_poly_work(cons(cons(nth(0, as_), nth(1, arg)), cons(cons(nth(1, as_), nth(2, arg)), srem)), efdecl, shad, env, state, subst, rem, mask, evs)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else if (hs == "tuple") {
                if (!lhit.is_none()) {
                    let tr = xa_gtyp_lam_eff_ty_fold(vec![cons(rawp, tail(lhit))], efdecl, subst, mask, evs);
                    if tr.is_none() {
                        None
                    } else {
                        xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr))
                    }
                } else if (pairp(arg) &&
                    al_truthy(&(xa_proper_list_p(arg))) &&
                    symbolp(head(arg)) &&
                    (xa_list_len(tail(arg)) == xa_list_len(as_))) {
                    let ahn = head(arg).to_string();
                    let abn = xa_bi_name(ahn);
                    if ((xa_sb_has_p(ahn, shad)).is_none() &&
                        (xa_sb_has_p(ahn, state[1])).is_none() &&
                        (xa_avl_get(ahn, head(env))).is_none() &&
                        (xa_extern_c_p(ahn, state[3])).is_none() &&
                        (abn == "vec")) {
                        xa_gtyp_lam_eff_poly_work(xa_gtyp_push_type_pairs(as_, tail(arg), srem), efdecl, shad, env, state, subst, rem, mask, evs)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                if lhit.is_none() {
                    None
                } else {
                    let tr = xa_gtyp_lam_eff_ty_fold(vec![cons(rawp, tail(lhit))], efdecl, subst, mask, evs);
                    if tr.is_none() {
                        None
                    } else {
                        xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr))
                    }
                }
            }
        }
    }
}

/// Analyzes positional call arguments to an effect-polymorphic callee inside `xa-gtyp-lam-eff-loop`, folding top-level
/// and nested (`?`, `list`, `vec`, `pair`, `tuple`, etc.) effect-variable args into `(mask, evs)` or returning `nil`.
pub fn xa_gtyp_lam_eff_poly_args(args: Val, rawps: Val, efdecl: Val, shad: Val, env: Val, state: Val, subst: Val, rem: Val, mask: Val, evs: Val) -> Val {
    xa_gtyp_lam_eff_poly_work(xa_gtyp_push_type_pairs(rawps, args, None), efdecl, shad, env, state, subst, rem, mask, evs)
}

/// Scans every thunk inside `(__xa_par_vec ...)` for `xa-gtyp-lam-eff-loop`, returning `nil` if any thunk is dynamic.
pub fn xa_gtyp_lam_eff_par_vec(elems: Val, shad: Val, env: Val, state: Val, subst: Val, rem: Val, mask: Val, evs: Val) -> Val {
    if elems.is_none() {
        vec![rem, mask, evs]
    } else {
        let r = xa_gtyp_lam_eff_ho_arg(head(elems), shad, env, state, subst, rem, mask, evs);
        if r.is_none() {
            None
        } else {
            xa_gtyp_lam_eff_par_vec(tail(elems), shad, env, state, subst, nth(0, r), nth(1, r), nth(2, r))
        }
    }
}

/// Explicit-stack fast scanner computing `("eff" mask evars)` of a lambda body under `env` and `state` (`nil` if dynamic/unknown).
pub fn xa_gtyp_lam_eff_loop(stk: Val, env: Val, state: Val, subst: Val, mask: Val, evs: Val) -> Val {
    if stk.is_none() {
        vec!["eff", mask, evs]
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let expr = head(it);
        let shad = tail(it);
        if pairp(expr).is_none() {
            xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                None
            } else {
                let hn = hd.to_string();
                if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                    xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs)
                } else if (hn == "let") {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                        xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs)
                    } else {
                        let bnds = head(args);
                        let s1 = xa_fncap_push_let_rhss(bnds, shad, rem);
                        let nshad = xa_sym_set_add_list(xa_o2_let_bnd_names(bnds, None), shad);
                        xa_gtyp_lam_eff_loop(xa_push_exprs_with(nshad, s1, tail(args)), env, state, subst, mask, evs)
                    }
                } else if (hn == "let*") {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                        xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs)
                    } else {
                        let lr = xa_fncap_push_letstar(head(args), shad, rem);
                        xa_gtyp_lam_eff_loop(xa_push_exprs_with(head(lr), tail(lr), tail(args)), env, state, subst, mask, evs)
                    }
                } else if ((hn == "mv-let") || (hn == "bind")) {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none() || pairp(tail(tail(args))).is_none()) {
                        xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs)
                    } else {
                        let nshad = xa_sym_set_add_list(xa_pure_param_names(head(args), None), shad);
                        let s1 = cons(cons(nth(1, args), shad), xa_push_exprs_with(nshad, rem, tail(tail(args))));
                        xa_gtyp_lam_eff_loop(s1, env, state, subst, mask, evs)
                    }
                } else if (hn == "lambda") {
                    xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs)
                } else if (hn == "cond") {
                    xa_gtyp_lam_eff_loop(xa_fncap_push_cond(args, shad, rem), env, state, subst, mask, evs)
                } else if (hn == "case") {
                    if pairp(args).is_none() {
                        xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs)
                    } else {
                        xa_gtyp_lam_eff_loop(cons(cons(head(args), shad), xa_fncap_push_case(tail(args), shad, rem)), env, state, subst, mask, evs)
                    }
                } else if ((hn == "if") ||
                    (hn == "and") ||
                    (hn == "or") ||
                    (hn == "progn") ||
                    (hn == "values") ||
                    (hn == "with-arena") ||
                    (hn == "catch-return") ||
                    (hn == "return-val") ||
                    (hn == "__xa_while")) {
                    xa_gtyp_lam_eff_loop(xa_push_exprs_with(shad, rem, args), env, state, subst, mask, evs)
                } else if ((hn == "__xa_uniq") || (hn == "__xa_setq")) {
                    xa_gtyp_lam_eff_loop((if pairp(tail(args)) { cons(cons(nth(1, args), shad), rem) } else { rem }), env, state, subst, mask, evs)
                } else if al_truthy(&(xa_sb_has_p(hn, shad))) {
                    None
                } else if (!((xa_avl_get(hn, head(env))).is_none())) {
                    let vt = xa_gtyp_deref(xa_gtyp_unwrap_poly(tail(xa_avl_get(hn, head(env)))), subst);
                    if (pairp(vt) && (head(vt) == "fn") && (!xa_gtyp_fn_eff(vt).is_none())) {
                        let ve = xa_gtyp_fn_eff(vt);
                        if al_truthy(&(xa_gtyp_evars_has_euv_p(nth(2, ve)))) {
                            None
                        } else {
                            xa_gtyp_lam_eff_loop(xa_push_exprs_with(shad, rem, args), env, state, subst, (mask | nth(1, ve)), xa_fncap_union_caps(nth(2, ve), evs))
                        }
                    } else {
                        None
                    }
                } else if al_truthy(&(xa_sb_has_p(hn, state[1]))) {
                    let st0 = state[3];
                    let fe = xa_gtyp_fn_cap_eff(hn, st0);
                    let efdecl = xa_sb_get_val(concat(" ?fneffdecl:", hn), st0);
                    if fe.is_none() {
                        None
                    } else if efdecl.is_none() {
                        xa_gtyp_lam_eff_loop(xa_push_exprs_with(shad, rem, args), env, state, subst, (mask | nth(1, fe)), evs)
                    } else {
                        let ghit = xa_gtyp_raw_signature(hn, state);
                        let rawps = (if ghit.is_none() { None } else { head(ghit) });
                        if (ghit.is_none() ||
                            (!(xa_list_len(args) == xa_list_len(rawps))) ||
                            (!(al_truthy(&(xa_gtyp_rawps_cover_efdecl_p(efdecl, rawps)))))) {
                            None
                        } else {
                            let pr = xa_gtyp_lam_eff_poly_args(args, rawps, efdecl, shad, env, state, subst, rem, (mask | nth(1, fe)), evs);
                            if pr.is_none() {
                                None
                            } else {
                                xa_gtyp_lam_eff_loop(nth(0, pr), env, state, subst, nth(1, pr), nth(2, pr))
                            }
                        }
                    }
                } else if al_truthy(&(xa_extern_c_p(hn, state[3]))) {
                    xa_gtyp_lam_eff_loop(xa_push_exprs_with(shad, rem, args), env, state, subst, (mask | xa_cap_one_mask("ffi")), evs)
                } else {
                    let bn = xa_bi_name(hn);
                    let rc = xa_op_call_required_cap(bn, args);
                    let hk = xa_fncap_ho_kind(bn);
                    if (hk == 3) {
                        if pairp(args).is_none() {
                            None
                        } else {
                            let sr0 = xa_push_exprs_with(shad, rem, tail(args));
                            let r0 = xa_gtyp_lam_eff_ho_arg(head(args), shad, env, state, subst, sr0, mask, evs);
                            if r0.is_none() {
                                None
                            } else {
                                xa_gtyp_lam_eff_loop(nth(0, r0), env, state, subst, nth(1, r0), nth(2, r0))
                            }
                        }
                    } else if (!hk.is_none()) {
                        let hrc = xa_fncap_ho_req(hk);
                        let m0 = (if hrc.is_none() { mask } else { (mask | xa_cap_one_mask(hrc)) });
                        if (hk == 7) {
                            if (pairp(args) &&
                                tail(args).is_none() &&
                                pairp(head(args)) &&
                                symbolp(head(head(args))) &&
                                (head(head(args)).to_string() == "__xa_par_vec")) {
                                let pr = xa_gtyp_lam_eff_par_vec(tail(head(args)), shad, env, state, subst, rem, m0, evs);
                                if pr.is_none() {
                                    None
                                } else {
                                    xa_gtyp_lam_eff_loop(nth(0, pr), env, state, subst, nth(1, pr), nth(2, pr))
                                }
                            } else {
                                None
                            }
                        } else if (hk == 5) {
                            if (pairp(args) && pairp(tail(args))) {
                                let sr0 = xa_push_exprs_with(shad, rem, tail(tail(args)));
                                let r0 = xa_gtyp_lam_eff_ho_arg(head(args), shad, env, state, subst, sr0, m0, evs);
                                if r0.is_none() {
                                    None
                                } else {
                                    let r1 = xa_gtyp_lam_eff_ho_arg(nth(1, args), shad, env, state, subst, nth(0, r0), nth(1, r0), nth(2, r0));
                                    if r1.is_none() {
                                        None
                                    } else {
                                        xa_gtyp_lam_eff_loop(nth(0, r1), env, state, subst, nth(1, r1), nth(2, r1))
                                    }
                                }
                            } else {
                                None
                            }
                        } else {
                            if pairp(args).is_none() {
                                None
                            } else {
                                let sr0 = xa_push_exprs_with(shad, rem, tail(args));
                                let r0 = xa_gtyp_lam_eff_ho_arg(head(args), shad, env, state, subst, sr0, m0, evs);
                                if r0.is_none() {
                                    None
                                } else {
                                    xa_gtyp_lam_eff_loop(nth(0, r0), env, state, subst, nth(1, r0), nth(2, r0))
                                }
                            }
                        }
                    } else if (!rc.is_none()) {
                        xa_gtyp_lam_eff_loop(xa_push_exprs_with(shad, rem, args), env, state, subst, (mask | xa_cap_one_mask(rc)), evs)
                    } else {
                        xa_gtyp_lam_eff_loop(xa_push_exprs_with(shad, rem, args), env, state, subst, mask, evs)
                    }
                }
            }
        }
    }
}

/// Computes the static capability effect `("eff" mask evars)` of a lambda body (or `nil` if it performs dynamic calls).
pub fn xa_gtyp_lam_eff_body(body: Val, env: Val, state: Val, subst: Val) -> Val {
    xa_gtyp_lam_eff_loop(xa_push_exprs_with(None, None, body), env, state, subst, 0, None)
}

/// Validates an inline surface type annotation inside a `lambda`/`bind`/`mv-let` against `st0`, function type params, and effect vars.
pub fn xa_gtyp_validate_body_type(rawt: Val, state: Val) -> Val {
    let curfn = state[0];
    let st0 = state[3];
    let fntps = xa_sb_get_val(concat(" ?gfntp:", curfn), st0);
    let tpset = (if fntps.is_none() { None } else { xa_str_list_to_avl(fntps, None) });
    let fneff = xa_sb_get_val(concat(" ?gfneff:", curfn), st0);
    let effset = (if fneff.is_none() { None } else { xa_str_list_to_avl(fneff, None) });
    let _v1 = xa_norm_type_validate_loop(vec![cons(rawt, None)], st0, true, tpset, true);
    xa_validate_fn_type_effs(vec![rawt], effset)
}

/// `xa-gtyp-validate-body-type` for a `lambda` parameter or `bind`/`mv-let` binder, where `(values ...)` is never valid.
pub fn xa_gtyp_validate_binder_type(rawt: Val, state: Val) -> Val {
    let _vchk = xa_chk_not_values_type(rawt);
    xa_gtyp_validate_body_type(rawt, state)
}

/// Allocates parameter bindings for a `(lambda rawps ...)`: typed params use their declared types,
/// while untyped params allocate fresh UVs (or raise under `--strict-types` when `check-strict` is set).
pub fn xa_gtyp_alloc_lam_params(rawps: Val, env: Val, gid: Val, acc: Val, state: Val, check_strict: Val) -> Val {
    if rawps.is_none() {
        vec![env, reverse(acc), gid]
    } else {
        let p = head(rawps);
        let st0 = state[3];
        let strict_p = if al_truthy(&(check_strict)) {
            ((!st0.is_none()) && (!((xa_sb_get_val(" ?strict_tc", st0)).is_none())))
        } else {
            None
        };
        if al_truthy(&(xa_rest_marker_p(p))) {
            let _rok = xa_chk_rest_tail_type(tail(rawps));
            let rp = (if pairp(tail(rawps)) { head(tail(rawps)) } else { None });
            if rp.is_none() {
                vec![env, reverse(acc), gid]
            } else if pairp(rp) {
                xa_gtyp_alloc_lam_params(tail(rawps), env, gid, acc, state, check_strict)
            } else {
                let lt = vec!["g", "list", vec![None]];
                xa_gtyp_alloc_lam_params(tail(tail(rawps)), xa_gtyp_env_put(rp.to_string(), lt, env), gid, cons(lt, acc), state, check_strict)
            }
        } else if pairp(p) {
            let nm = head(p).to_string();
            let rawt = nth(1, p);
            let _v = xa_gtyp_validate_binder_type(rawt, state);
            let pt = xa_gtyp_raw_eval(rawt, state[7], st0, None);
            xa_gtyp_alloc_lam_params(tail(rawps), xa_gtyp_env_put(nm, pt, env), gid, cons(pt, acc), state, check_strict)
        } else {
            let nm = p.to_string();
            if al_truthy(&(strict_p)) {
                panic!("{}", concat("Strict type error in ", concat(state[0], concat(": untyped lambda parameter ", nm))));
            } else {
                let uv = vec!["uv", gid];
                xa_gtyp_alloc_lam_params(tail(rawps), xa_gtyp_env_put(nm, uv, env), (gid + 1), cons(uv, acc), state, check_strict)
            }
        }
    }
}

/// Binds `lambda` parameters against expected `(fn (fps...) ...)` parameter types, checking explicit annotations
/// contravariantly (`expected <: declared`) and enforcing `--strict-types` when expected param is `any`.
pub fn xa_gtyp_bind_lam_expected(rawps: Val, fps: Val, env: Val, state: Val, dyn_: Val) -> Val {
    if (rawps.is_none() || fps.is_none()) {
        cons(env, dyn_)
    } else {
        let p = head(rawps);
        let fp = head(fps);
        let st0 = state[3];
        let strict_p = ((!st0.is_none()) && (!((xa_sb_get_val(" ?strict_tc", st0)).is_none())));
        if al_truthy(&(xa_rest_marker_p(p))) {
            xa_gtyp_bind_lam_expected(tail(rawps), fps, env, state, dyn_)
        } else if pairp(p) {
            let nm = head(p).to_string();
            let rawt = nth(1, p);
            let _v = xa_gtyp_validate_binder_type(rawt, state);
            let pt = xa_gtyp_raw_eval(rawt, state[7], st0, None);
            let ur = xa_gtyp_unify_one(fp, pt, dyn_);
            if al_truthy(&(head(ur))) {
                xa_gtyp_bind_lam_expected(tail(rawps), tail(fps), xa_gtyp_env_put(nm, pt, env), state, tail(ur))
            } else {
                panic!("{}", concat("Type error in ", concat(state[0], concat(": lambda parameter ", concat(nm, concat(" declared ", concat(xa_gtyp_fmt_eval(pt, head(dyn_), None), concat(" incompatible with expected ", xa_gtyp_fmt_eval(fp, head(dyn_), None)))))))));
            }
        } else {
            let nm = p.to_string();
            let dfp = xa_gtyp_deref(fp, head(dyn_));
            if (al_truthy(&(strict_p)) && dfp.is_none()) {
                panic!("{}", concat("Strict type error in ", concat(state[0], concat(": untyped lambda parameter ", nm))));
            } else {
                xa_gtyp_bind_lam_expected(tail(rawps), tail(fps), xa_gtyp_env_put(nm, fp, env), state, dyn_)
            }
        }
    }
}

/// Binds `mv-let`/`bind` variables slot-by-slot against `ts` (`nil` pads extra untyped slots), validating explicit
/// annotations and unifying each annotated slot against its produced type.
pub fn xa_gtyp_bind_mvlet_slots(vars: Val, ts: Val, env: Val, state: Val, dyn_: Val) -> Val {
    if vars.is_none() {
        cons(env, dyn_)
    } else {
        let v = head(vars);
        let nm = xa_chk_binder_name(v).to_string();
        let st = (if pairp(ts) { head(ts) } else { "nil" });
        let rts = (if pairp(ts) { tail(ts) } else { None });
        let st0 = state[3];
        if pairp(v) {
            let rawt = nth(1, v);
            let _v = xa_gtyp_validate_binder_type(rawt, state);
            let declt = xa_gtyp_raw_eval(rawt, state[7], st0, None);
            if (declt.is_none() || (st == "__err__")) {
                xa_gtyp_bind_mvlet_slots(tail(vars), rts, xa_gtyp_env_put(nm, declt, env), state, dyn_)
            } else {
                let dst = xa_gtyp_deref(st, head(dyn_));
                let _sa = if (al_truthy(&(state[10])) && dst.is_none() && xa_gtyp_ea_p(declt).is_none()) {
                    panic!("{}", concat("Type error in ", concat(state[0], concat(": bind variable ", concat(nm, concat(" expected ", concat(xa_gtyp_fmt_eval(declt, head(dyn_), None), ", got any")))))))
                } else {
                    true
                };
                let _pe = xa_gtyp_strict_pid_chk_erasure(concat("bind ", nm), vec![st], vec![declt], state, dyn_);
                let _bc = xa_gtrec_chk_binder_cast(st, declt, head(dyn_), "bind binder");
                let _nt = xa_nt_gchk_refined(st, declt, state, dyn_);
                let ur = xa_gtyp_unify_one(st, declt, dyn_);
                if al_truthy(&(head(ur))) {
                    let dyn1 = tail(ur);
                    xa_gtyp_bind_mvlet_slots(tail(vars), rts, xa_gtyp_env_put(nm, xa_gtyp_resolve_eval(declt, head(dyn1), None), env), state, dyn1)
                } else {
                    panic!("{}", concat("Type error in ", concat(state[0], concat(": bind variable ", concat(nm, concat(" expected ", concat(xa_gtyp_fmt_eval(declt, head(dyn_), None), concat(", got ", xa_gtyp_fmt_eval(st, head(dyn_), None)))))))));
                }
            }
        } else {
            xa_gtyp_bind_mvlet_slots(tail(vars), rts, xa_gtyp_env_put(
                nm,
                (if (st == "__err__") { None } else { xa_gtyp_resolve_eval(st, head(dyn_), None) }),
                env
            ), state, dyn_)
        }
    }
}

/// Binds `mv-let`/`bind` variables when the producer type `prod` is unknown (`any`/`"__err__"`/`"uv"`), validating
/// any explicit annotations and binding unannotated variables to `nil`. Effects are erased at runtime, so a binder
/// annotated with a definite effect claim (`(r (Router !pure))`) never accepts a producer of unknown type; under
/// `--strict-types`, no typed binder accepts an `any` producer.
pub fn xa_gtyp_bind_mvlet_any(vars: Val, prod: Val, env: Val, state: Val, dyn_: Val) -> Val {
    if vars.is_none() {
        cons(env, dyn_)
    } else {
        let v = head(vars);
        let nm = xa_chk_binder_name(v).to_string();
        let st0 = state[3];
        if pairp(v) {
            let rawt = nth(1, v);
            let _v = xa_gtyp_validate_binder_type(rawt, state);
            let declt = xa_gtyp_raw_eval(rawt, state[7], st0, None);
            let _rc = if (prod == "__err__") {
                true
            } else {
                xa_gtrec_chk_binder_cast(None, declt, head(dyn_), "bind binder")
            };
            let _nt = (if (prod == "__err__") { true } else { xa_nt_gchk_refined(None, declt, state, dyn_) });
            let _c = if ((!(prod == "__err__")) &&
                    (al_truthy(&(xa_gtyp_eff_cast_bad_p(declt, head(dyn_)))) ||
                        (al_truthy(&(state[10])) && (!declt.is_none()) && xa_gtyp_ea_p(declt).is_none()))) {
                panic!("{}", concat("Type error in ", concat(state[0], concat(": bind/mv-let binder ", concat(nm, concat(" expected ", concat(xa_gtyp_fmt_eval(declt, head(dyn_), None), ", got any")))))))
            } else {
                true
            };
            xa_gtyp_bind_mvlet_any(tail(vars), prod, xa_gtyp_env_put(nm, declt, env), state, dyn_)
        } else {
            xa_gtyp_bind_mvlet_any(tail(vars), prod, xa_gtyp_env_put(
                nm,
                if (al_truthy(&(state[10])) && prod.is_none() && xa_gtyp_curfn_untyped_p(state).is_none()) {
                    "__unk__"
                } else {
                    None
                },
                env
            ), state, dyn_)
        }
    }
}

/// Type-checks `mv-let`/`bind` binders against producer type `pt`, enforcing slot arity on typed `bind`, declared
/// `-> (values ...)`, and `--strict-types` while keeping legacy untyped nil-padding semantics intact.
pub fn xa_gtyp_bind_mvlet(vars: Val, pt: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let dpt = xa_gtyp_deref(pt, head(dyn_));
    let nvars = xa_list_len(vars);
    let has_ann = xa_pure_typed_binder_p(vars);
    let st0 = state[3];
    let strict_p = ((!st0.is_none()) && (!((xa_sb_get_val(" ?strict_tc", st0)).is_none())));
    if (pairp(dpt) && (head(dpt) == "values")) {
        let ts = nth(1, dpt);
        let nts = xa_list_len(ts);
        let expl = (!((xa_nth_safe(2, dpt)).is_none()));
        if ((!(nvars == nts)) && (al_truthy(&(has_ann)) || al_truthy(&(strict_p)) || al_truthy(&(expl)))) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": bind/mv-let expected ", concat(nvars.to_string(), concat(" values, got ", nts.to_string()))))));
        } else {
            xa_gtyp_bind_mvlet_slots(vars, ts, env, state, dyn_)
        }
    } else if (dpt.is_none() || (dpt == "__err__") || (pairp(dpt) && (head(dpt) == "uv"))) {
        if ((nvars == 1) && pairp(dpt) && (head(dpt) == "uv") && pairp(head(vars))) {
            xa_gtyp_bind_mvlet_slots(vars, vec![dpt], env, state, dyn_)
        } else {
            xa_gtyp_bind_mvlet_any(vars, dpt, env, state, dyn_)
        }
    } else if (nvars == 1) {
        xa_gtyp_bind_mvlet_slots(vars, vec![dpt], env, state, dyn_)
    } else if (al_truthy(&(has_ann)) || al_truthy(&(strict_p))) {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": bind/mv-let expected ", concat(nvars.to_string(), concat(" values, got single value ", xa_gtyp_fmt_eval(dpt, head(dyn_), None)))))));
    } else {
        xa_gtyp_bind_mvlet_slots(vars, vec![dpt], env, state, dyn_)
    }
}

/// Looks up a raw signature without constructing a prefixed string at each call or function reference.
pub fn xa_gtyp_raw_signature(nm: Val, state: Val) -> Val {
    xa_sb_get_val(nm, state[9])
}

/// Infers a first-class function type `("fn" params ret [eff])` for a top-level function or builtin reference.
pub fn xa_gtyp_fn_ref_type(nm: Val, state: Val, dyn_: Val) -> Val {
    let funs = state[1];
    let ft2 = state[2];
    let st0 = state[3];
    let grtbl = state[5];
    let frec = xa_sb_get_val(nm, funs);
    let ghit = xa_gtyp_raw_signature(nm, state);
    let fhit = xa_sb_get_val(nm, ft2);
    let grhit0 = xa_sb_get_val(nm, grtbl);
    let grw = xa_gtyp_widened_p(grhit0);
    let grhit = (if al_truthy(&(grw)) { None } else { grhit0 });
    let feff = xa_gtyp_fn_cap_eff(nm, st0);
    if ((!ghit.is_none()) && (!al_truthy(&(xa_gtyp_rawsig_untyped_p(ghit))))) {
        let rawps = head(ghit);
        let rawret = tail(ghit);
        let fntps = xa_sb_get_val(concat(" ?gfntp:", nm), st0);
        let fneff = xa_sb_get_val(concat(" ?gfneff:", nm), st0);
        let fr0 = xa_gtyp_fresh_from_list(fntps, None, tail(dyn_));
        let alltp = xa_sb_get_val(" ?all_tparams", st0);
        let fr = xa_gtyp_fresh_tmap_loop(vec![rawps, rawret], alltp, head(fr0), tail(fr0), st0);
        let tmap1 = head(fr);
        let gid1 = tail(fr);
        let subst1 = xa_vlu_note_tmap_names(
            tmap1,
            head(xa_gtyp_eff_tp_note_ref(nm, xa_gtyp_tmap_names(tmap1), tmap1, state, dyn_))
        );
        let iptypes0 = xa_gtyp_raw_list(rawps, tmap1, st0, None);
        let iptypes = (if fneff.is_none() { iptypes0 } else { xa_gtyp_inst_eff_ptypes(iptypes0, fneff, None) });
        let feff1 = if fneff.is_none() {
            feff
        } else {
            xa_gtyp_eff_subst_one(feff, fneff, None, sym("erase"), None)
        };
        if (!rawret.is_none()) {
            let iret0 = xa_gtyp_raw_eval(rawret, tmap1, st0, None);
            let iret = if fneff.is_none() {
                iret0
            } else {
                xa_gtyp_rw_eff_eval(iret0, fneff, None, sym("erase"), None)
            };
            cons(xa_gtyp_mk_fn(iptypes, iret, feff1), cons(subst1, gid1))
        } else if (!grhit.is_none()) {
            let ufr = xa_gtyp_fresh_uvs_eval(grhit, tmap1, None, None, gid1);
            let iret = if fneff.is_none() {
                nth(0, ufr)
            } else {
                xa_gtyp_rw_eff_eval(nth(0, ufr), fneff, None, sym("erase"), None)
            };
            cons(xa_gtyp_mk_fn(iptypes, iret, feff1), cons(subst1, nth(2, ufr)))
        } else if al_truthy(&(grw)) {
            cons(xa_gtyp_mk_fn(iptypes, None, feff1), cons(subst1, gid1))
        } else {
            let rbase = (if fhit.is_none() { None } else { xa_gtyp_norm_base(tail(fhit)) });
            let iret = (if al_truthy(&(xa_typ_stypes_generic_p(rbase, st0))) { None } else { rbase });
            cons(xa_gtyp_mk_fn(iptypes, iret, feff1), cons(subst1, gid1))
        }
    } else if ((!fhit.is_none()) && (!al_truthy(&(xa_gtyp_fhit_untyped_p(fhit))))) {
        let ptypes = xa_gtyp_norm_list(head(fhit), None);
        if (!grhit.is_none()) {
            let ufr = xa_gtyp_fresh_uvs_eval(grhit, None, None, None, tail(dyn_));
            cons(xa_gtyp_mk_fn(ptypes, nth(0, ufr), feff), cons(head(dyn_), nth(2, ufr)))
        } else if al_truthy(&(grw)) {
            cons(xa_gtyp_mk_fn(ptypes, None, feff), dyn_)
        } else {
            let rbase = xa_gtyp_norm_base(tail(fhit));
            let iret = (if al_truthy(&(xa_typ_stypes_generic_p(rbase, st0))) { None } else { rbase });
            cons(xa_gtyp_mk_fn(ptypes, iret, feff), dyn_)
        }
    } else if (!frec.is_none()) {
        if ((!grhit.is_none()) && (!(grhit == "fn"))) {
            let ptypes = xa_gtyp_mk_nils(nth(1, frec), None);
            let ufr = xa_gtyp_fresh_uvs_eval(grhit, None, None, None, tail(dyn_));
            cons(xa_gtyp_mk_fn(ptypes, nth(0, ufr), feff), cons(head(dyn_), nth(2, ufr)))
        } else {
            cons(xa_gtyp_mk_fn(xa_gtyp_mk_nils(nth(1, frec), None), None, feff), dyn_)
        }
    } else {
        let bi = xa_bi_name(nm);
        let binfo = xa_builtin_info(bi);
        if binfo.is_none() {
            cons(None, dyn_)
        } else if (al_truthy(&(state[10])) &&
            state[6].is_none() &&
            ((bi == "funcall") || (bi == "apply") || (bi == "spawn"))) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": cannot use higher-order builtin ", concat(bi, " as a first-class value under --strict-types")))));
        } else if (head(binfo) < 0) {
            cons("fn", dyn_)
        } else {
            let ar = head(binfo);
            let ps = xa_gtyp_bi_arg_types(bi, ar, 0, None);
            let rt = xa_gtyp_bi_ret_type(bi, ar);
            let rc = xa_op_required_cap(bi);
            let beff = if (!xa_fncap_ho_kind(bi).is_none()) {
                None
            } else {
                vec!["eff", (if rc.is_none() { 0 } else { xa_cap_one_mask(rc) }), None]
            };
            cons(xa_gtyp_mk_fn(ps, rt, beff), dyn_)
        }
    }
}

/// Verifies that calling a function value with declared effect `feff` is permitted by the enclosing function's declared caps and effect vars.
pub fn xa_gtyp_chk_call_eff_allowed(callee: Val, feff: Val, state: Val) -> Val {
    let curfn = state[0];
    let st0 = state[3];
    if (feff.is_none() || st0.is_none() || (curfn == "<top>") || al_truthy(&(state[6]))) {
        true
    } else {
        let globs = xa_sb_get_val(" ?xfglobs", st0);
        let dhit = (if globs.is_none() { None } else { xa_sb_get(concat(" ?xd ", string_downcase(curfn)), globs) });
        if dhit.is_none() {
            true
        } else {
            let dmask = tail(dhit);
            if (!((dmask & 256) == 0)) {
                true
            } else {
                let efdecl = xa_sb_get_val(concat(" ?fneffdecl:", curfn), st0);
                let allowed = vec!["eff", dmask, efdecl];
                if al_truthy(&(xa_gtyp_eff_sub_p(feff, allowed))) {
                    true
                } else {
                    panic!("{}", concat("Capability error in ", concat(curfn, concat(": calling ", concat(callee, concat(" requires effect ", concat(xa_gtyp_fmt_eff(feff), concat(" not declared on ", curfn))))))));
                }
            }
        }
    }
}

/// Effect parameters of the function being checked. They are rigid inside its body, so a call through a callback
/// typed with one is charged that very variable instead of instantiating it from the call's own arguments (which
/// would let `(funcall (R2-h x) pure-router)` read `x`'s `!e` as `!pure`).
pub fn xa_gtyp_scope_evars(state: Val) -> Val {
    let st0 = state[3];
    if st0.is_none() {
        None
    } else {
        xa_sb_get_val(concat(" ?gfneff:", state[0]), st0)
    }
}

/// Checks a higher-order call (`funcall`, local fn variable, or direct expression call) against a callee type: exact
/// arity for every `("fn" ...)` term, argument types (fitting list/vector literals as direct calls do via
/// `xa-gtyp-lit-args`), effect bounds, and bidirectional checking of literal lambda arguments. An unknown or bare `fn`
/// callee checks nothing, so an argument owing a negative effect obligation is refused (`xa-gtyp-chk-any-args`), and a
/// `functionp`-refined type parameter whose instance owes one is not called at all (`xa-gtyp-tp-fn-neg-chk`).
pub fn xa_gtyp_call_fn_type(callee: Val, ftype: Val, arg_vals: Val, args_orig: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let ft = xa_gtyp_deref(ftype, head(dyn_));
    if (ft.is_none() || (ft == "fn") || (ft == "__err__")) {
        if (al_truthy(&(state[10])) &&
            (!(ft == "__err__")) &&
            al_truthy(&(xa_gtyp_any_typed_pid_p(arg_vals, head(dyn_))))) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": cannot pass typed (pid ...) argument to untyped callable ", concat(callee, " under --strict-types")))));
        } else {
            let _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn_);
            cons(
                None,
                (if (ft == "__err__") { dyn_ } else { xa_gtyp_chk_any_args(callee, arg_vals, state, dyn_) })
            )
        }
    } else if (xa_gtyp_tp_ref_kind(ft) == "fn") {
        if (al_truthy(&(state[10])) && pairp(arg_vals)) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": cannot call functionp-refined type parameter ", concat(callee, concat(" of type ", concat(xa_gtyp_fmt_eval(ft, head(dyn_), None), " with arguments under --strict-types")))))));
        } else {
            let _ng = xa_gtyp_tp_fn_neg_chk(callee, ft, state, head(dyn_));
            let _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn_);
            cons(
                (if al_truthy(&(state[10])) { xa_gtyp_tp_elem(ft, "#r") } else { None }),
                xa_gtyp_chk_any_args(callee, arg_vals, state, dyn_)
            )
        }
    } else if (pairp(ft) && (head(ft) == "fn")) {
        let fps = nth(1, ft);
        let fret = nth(2, ft);
        let feff = xa_gtyp_fn_eff(ft);
        let want = xa_list_len(fps);
        let got = xa_list_len(arg_vals);
        if (!(want == got)) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": call to ", concat(callee, concat(" expects ", concat(want.to_string(), concat((if (want == 1) { " argument, got " } else { " arguments, got " }), got.to_string()))))))));
        } else {
            let evs = xa_gtyp_evars_minus((if feff.is_none() { None } else { nth(2, feff) }), xa_gtyp_scope_evars(state), None);
            let has_ev = pairp(evs);
            let fps1 = (if al_truthy(&(has_ev)) { xa_gtyp_inst_eff_ptypes(fps, evs, None) } else { fps });
            let la = xa_gtyp_lit_args(args_orig, arg_vals, fps1, env, state, dyn_, None);
            let dyn1 = xa_gtyp_chk_arg_pairs(callee, head(la), fps1, state, tail(la));
            let _bs = xa_gtyp_chk_bot_sinks(callee, head(la), fps1, state, dyn1);
            let _pe = xa_gtyp_strict_pid_chk_erasure(callee, head(la), fps1, state, dyn1);
            let _sl = xa_gtyp_chk_strict_lam_args(args_orig, fps1, state, dyn1);
            let dyn2 = xa_gtyp_refine_lambda_args(callee, args_orig, arg_vals, fps1, env, state, dyn1);
            let emap = if al_truthy(&(has_ev)) {
                xa_gtyp_bind_eff_work(xa_gtyp_push_eff_pairs(fps, arg_vals, None, None), evs, head(dyn2), None, None)
            } else {
                None
            };
            let feff2 = (if emap.is_none() { feff } else { xa_gtyp_eff_subst_one(feff, evs, emap, sym("subst"), None) });
            let _efok = xa_gtyp_chk_call_eff_allowed(callee, feff2, state);
            let fret2 = (if emap.is_none() { fret } else { xa_gtyp_rw_eff_eval(fret, evs, emap, sym("substt"), None) });
            cons(xa_vlu_widen_call_ret(xa_gtyp_resolve_eval(fret2, head(dyn2), None), cons(fret2, fps1)), dyn2)
        }
    } else if (pairp(ft) && (head(ft) == "uv")) {
        let _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn_);
        let gid = tail(dyn_);
        let ruv = vec!["uv", gid];
        let dyn1 = cons(head(dyn_), (gid + 1));
        let ur = xa_gtyp_unify_one(ft, vec!["fn", arg_vals, ruv], dyn1);
        if al_truthy(&(head(ur))) {
            cons(xa_gtyp_resolve_eval(ruv, head(tail(ur)), None), tail(ur))
        } else {
            cons(None, dyn1)
        }
    } else {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": cannot call non-function ", concat(callee, concat(" of type ", xa_gtyp_fmt_eval(ft, head(dyn_), None)))))));
    }
}

/// Counts occurrences of an unbound unification variable `uid` across a worklist of type terms.
pub fn xa_gtyp_count_uv(uid: Val, stk: Val, subst: Val, cnt: Val) -> Val {
    if stk.is_none() {
        cnt
    } else {
        let t0 = xa_gtyp_deref(head(stk), subst);
        let rem = tail(stk);
        if (pairp(t0) && (head(t0) == "uv")) {
            xa_gtyp_count_uv(uid, rem, subst, (if (nth(1, t0) == uid) { (cnt + 1) } else { cnt }))
        } else if (pairp(t0) && ((head(t0) == "g") || (head(t0) == "m"))) {
            let s1 = xa_rev_prepend(nth(2, t0), rem);
            let lits = xa_nth_safe(3, t0);
            let s2 = (if pairp(lits) { xa_rev_prepend(lits, s1) } else { s1 });
            xa_gtyp_count_uv(uid, s2, subst, cnt)
        } else if (pairp(t0) && (head(t0) == "h")) {
            let lits = xa_nth_safe(2, t0);
            xa_gtyp_count_uv(uid, (if pairp(lits) { xa_rev_prepend(lits, rem) } else { rem }), subst, cnt)
        } else if (pairp(t0) && (head(t0) == "values")) {
            xa_gtyp_count_uv(uid, xa_rev_prepend(nth(1, t0), rem), subst, cnt)
        } else if al_truthy(&(xa_gtyp_or_p(t0))) {
            xa_gtyp_count_uv(uid, xa_rev_prepend(nth(1, t0), rem), subst, cnt)
        } else if (pairp(t0) && (head(t0) == "?")) {
            xa_gtyp_count_uv(uid, cons(nth(1, t0), rem), subst, cnt)
        } else if (pairp(t0) && (head(t0) == "u")) {
            xa_gtyp_count_uv(uid, cons(nth(1, t0), cons(nth(2, t0), rem)), subst, cnt)
        } else if (pairp(t0) && (head(t0) == "fn")) {
            xa_gtyp_count_uv(uid, cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)), subst, cnt)
        } else if al_truthy(&(xa_gtyp_vn_p(t0))) {
            xa_gtyp_count_uv(uid, cons(nth(2, t0), cons(nth(3, t0), rem)), subst, cnt)
        } else if al_truthy(&(xa_vlin_p(t0))) {
            xa_gtyp_count_uv(uid, xa_vlu_push_vars(nth(2, t0), rem), subst, cnt)
        } else {
            xa_gtyp_count_uv(uid, rem, subst, cnt)
        }
    }
}

/// Widens unconstrained, disconnected lambda-parameter UVs (count == 1) to `nil` (`any`) for gradual interop.
pub fn xa_gtyp_clean_orphan_uvs(puvs: Val, rparams: Val, allterms: Val, subst: Val, acc: Val) -> Val {
    if (puvs.is_none() || rparams.is_none()) {
        reverse(acc)
    } else {
        let ou = head(puvs);
        let rp = head(rparams);
        if (pairp(ou) &&
            (head(ou) == "uv") &&
            pairp(rp) &&
            (head(rp) == "uv") &&
            (nth(1, ou) == nth(1, rp)) &&
            (xa_gtyp_count_uv(nth(1, ou), allterms, subst, 0) == 1)) {
            xa_gtyp_clean_orphan_uvs(tail(puvs), tail(rparams), allterms, subst, cons(None, acc))
        } else {
            xa_gtyp_clean_orphan_uvs(tail(puvs), tail(rparams), allterms, subst, cons(rp, acc))
        }
    }
}

/// Checks whether a `(lambda ...)` expression has any unannotated parameter, returning the first such name or `nil`.
pub fn xa_gtyp_first_untyped_param(rawps: Val) -> Val {
    if rawps.is_none() {
        None
    } else if al_truthy(&(xa_rest_marker_p(head(rawps)))) {
        xa_gtyp_first_untyped_param(tail(rawps))
    } else if symbolp(head(rawps)) {
        head(rawps).to_string()
    } else {
        xa_gtyp_first_untyped_param(tail(rawps))
    }
}

/// Finds the first unannotated parameter in `rawps` whose corresponding expected type in `fps` is `any` or an unbound UV.
pub fn xa_gtyp_first_unconcrete_param(rawps: Val, fps: Val, subst: Val) -> Val {
    if rawps.is_none() {
        None
    } else if symbolp(head(rawps)) {
        let ft = (if pairp(fps) { xa_gtyp_deref(head(fps), subst) } else { None });
        if (ft.is_none() || (pairp(ft) && (head(ft) == "uv"))) {
            head(rawps).to_string()
        } else {
            xa_gtyp_first_unconcrete_param(tail(rawps), (if pairp(fps) { tail(fps) } else { None }), subst)
        }
    } else {
        xa_gtyp_first_unconcrete_param(tail(rawps), (if pairp(fps) { tail(fps) } else { None }), subst)
    }
}

/// Dereferences `t0` and strips one or more enclosing `("?" ...)` optional wrappers for bidirectional checking.
pub fn xa_gtyp_unwrap_opt(t0: Val, subst: Val) -> Val {
    let d = xa_gtyp_deref(t0, subst);
    if (pairp(d) && (head(d) == "?")) {
        xa_gtyp_unwrap_opt(nth(1, d), subst)
    } else {
        d
    }
}

/// Enforces under `--strict-types` that any inline `(lambda ...)` call argument without concrete `(fn (E ...) R)`
/// expected parameter types cannot omit explicit parameter type annotations.
pub fn xa_gtyp_chk_strict_lam_args(args_orig: Val, exps: Val, state: Val, dyn_: Val) -> Val {
    if (state[10].is_none() || args_orig.is_none()) {
        true
    } else {
        let ao = head(args_orig);
        let et = (if pairp(exps) { xa_gtyp_unwrap_opt(head(exps), head(dyn_)) } else { None });
        let rexp = (if pairp(exps) { tail(exps) } else { None });
        if (pairp(ao) && symbolp(head(ao)) && (head(ao).to_string() == "lambda") && pairp(tail(ao))) {
            let rawps = nth(1, ao);
            let bad = if (pairp(et) && (head(et) == "fn") && (xa_list_len(rawps) == xa_list_len(nth(1, et)))) {
                xa_gtyp_first_unconcrete_param(rawps, nth(1, et), head(dyn_))
            } else {
                xa_gtyp_first_untyped_param(rawps)
            };
            if (!bad.is_none()) {
                panic!("{}", concat("Strict type error in ", concat(state[0], concat(": untyped lambda parameter ", bad))));
            } else {
                xa_gtyp_chk_strict_lam_args(tail(args_orig), rexp, state, dyn_)
            }
        } else {
            xa_gtyp_chk_strict_lam_args(tail(args_orig), rexp, state, dyn_)
        }
    }
}

/// Unconditionally re-checks literal `(lambda ...)` call arguments against resolved expected parameter and return types
/// (supporting optional typed lambda params and `-> RetType`); also re-checks branch expressions with tail lambdas.
pub fn xa_gtyp_refine_lambda_args(hn: Val, args_orig: Val, arg_vals: Val, exps: Val, env: Val, state: Val, dyn_: Val) -> Val {
    if (args_orig.is_none() || arg_vals.is_none() || exps.is_none()) {
        dyn_
    } else {
        let ao = head(args_orig);
        let et = (if pairp(ao) { xa_gtyp_unwrap_opt(head(exps), head(dyn_)) } else { None });
        if (pairp(et) &&
            (head(et) == "fn") &&
            pairp(ao) &&
            symbolp(head(ao)) &&
            (head(ao).to_string() == "lambda") &&
            pairp(tail(ao)) &&
            pairp(tail(tail(ao))) &&
            (xa_list_len(nth(1, ao)) == xa_list_len(nth(1, et)))) {
            let lh = xa_parse_lambda_hdr(tail(ao));
            let rawps = nth(0, lh);
            let hasret = nth(2, lh);
            let rawret = nth(3, lh);
            let lbody = nth(4, lh);
            let fps = xa_gtyp_resolve_list(nth(1, et), head(dyn_), None);
            let fret = xa_gtyp_deref(nth(2, et), head(dyn_));
            let br = xa_gtyp_bind_lam_expected(rawps, fps, env, state, dyn_);
            let nenv = head(br);
            let dyn0 = tail(br);
            if al_truthy(&(hasret)) {
                let _rv = xa_gtyp_validate_body_type(rawret, state);
                let declret = xa_gtyp_raw_eval(rawret, state[7], state[3], None);
                let dyn1 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, declret, None), state, dyn0);
                if fret.is_none() {
                    xa_gtyp_refine_lambda_args(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn1)
                } else {
                    let dyn1b = if (al_truthy(&(state[10])) &&
                            al_truthy(&(xa_gtyp_type_has_bare_pid_p(fret, head(dyn1)))) &&
                            al_truthy(&(xa_gtyp_type_has_typed_pid_p(declret, head(dyn1))))) {
                        {
                            let rb = xa_gtyp_strict_pid_rebind_loop(vec![cons(declret, nth(2, et))], dyn1, 0, None);
                            if al_truthy(&(head(rb))) {
                                tail(rb)
                            } else {
                                dyn1
                            }
                        }
                    } else {
                        dyn1
                    };
                    let fretb = xa_gtyp_deref(nth(2, et), head(dyn1b));
                    let ur = xa_gtyp_compat_one(declret, fretb, dyn1b);
                    if (al_truthy(&(head(ur))) &&
                        (state[10].is_none() ||
                            (xa_gtyp_strict_pid_bare_erasure_loop(vec![cons(declret, fretb)], tail(ur), 0)).is_none())) {
                        xa_gtyp_refine_lambda_args(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, tail(ur))
                    } else {
                        panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat(" expected return ", concat(xa_gtyp_fmt_eval(fretb, head(dyn1b), None), concat(", got ", xa_gtyp_fmt_eval(declret, head(dyn1b), None)))))))));
                    }
                }
            } else if ((!fret.is_none()) && (!(pairp(fret) && (head(fret) == "uv")))) {
                if (al_truthy(&(state[10])) && al_truthy(&(xa_gtyp_type_has_bare_pid_p(fret, head(dyn0))))) {
                    let er = xa_gtyp_eval(xa_mac_mk_progn(lbody), nenv, None, state, dyn0);
                    let tr = head(er);
                    let dyn1 = tail(er);
                    if ((!tr.is_none()) &&
                        (!(tr == "__err__")) &&
                        al_truthy(&(xa_gtyp_type_has_typed_pid_p(tr, head(dyn1))))) {
                        let rb = xa_gtyp_strict_pid_rebind_loop(vec![cons(tr, nth(2, et))], dyn1, 0, None);
                        if al_truthy(&(head(rb))) {
                            let dyn2 = tail(rb);
                            let nfret = xa_gtyp_deref(nth(2, et), head(dyn2));
                            let dyn3 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, nfret, None), state, dyn2);
                            xa_gtyp_refine_lambda_args(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn3)
                        } else if al_truthy(&(xa_gtyp_strict_pid_bare_erasure_loop(vec![cons(tr, fret)], dyn1, 0))) {
                            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat(" expected return ", concat(xa_gtyp_fmt_eval(fret, head(dyn1), None), concat(", got ", xa_gtyp_fmt_eval(tr, head(dyn1), None)))))))));
                        } else {
                            let dyn2 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, fret, None), state, dyn1);
                            xa_gtyp_refine_lambda_args(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn2)
                        }
                    } else {
                        let dyn2 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, fret, None), state, dyn1);
                        xa_gtyp_refine_lambda_args(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn2)
                    }
                } else {
                    let dyn1 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, fret, None), state, dyn0);
                    xa_gtyp_refine_lambda_args(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn1)
                }
            } else {
                let er = xa_gtyp_eval(xa_mac_mk_progn(lbody), nenv, None, state, dyn0);
                let tr = head(er);
                let dyn1 = tail(er);
                if (tr.is_none() || (tr == "__err__") || fret.is_none()) {
                    xa_gtyp_refine_lambda_args(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, if (tr.is_none() && (!fret.is_none())) {
                        cons(xa_gtyp_absorb_unk_deep(fret, head(dyn1)), tail(dyn1))
                    } else {
                        dyn1
                    })
                } else {
                    let ur = xa_gtyp_compat_one(tr, fret, dyn1);
                    if al_truthy(&(head(ur))) {
                        xa_gtyp_refine_lambda_args(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, tail(ur))
                    } else {
                        panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat(" expected return ", concat(xa_gtyp_fmt_eval(fret, head(dyn1), None), concat(", got ", xa_gtyp_fmt_eval(tr, head(dyn1), None)))))))));
                    }
                }
            }
        } else if (pairp(et) &&
            (head(et) == "fn") &&
            pairp(ao) &&
            al_truthy(&(xa_gtyp_tail_lambda_p(vec![ao]))) &&
            al_truthy(&(xa_gtyp_fn_has_concrete_p(et, head(dyn_))))) {
            let dyn1 = xa_gtyp_chk_loop(vec![vec![ao, env, xa_gtyp_resolve_eval(et, head(dyn_), None)]], state, dyn_);
            xa_gtyp_refine_lambda_args(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn1)
        } else {
            xa_gtyp_refine_lambda_args(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn_)
        }
    }
}

/// Rejects a parallel worker (a `pmap`/`pmap-vec`/`pfold` callable, a `par-let` thunk or a `future` body) whose type
/// `wt` carries a definite effect other than `!pure`. Workers run on other threads with no capability at all, so an
/// effect a worker body performs, such as the instantiated `!io` of `(dispatch r x)` on an `(Router !io)`, is an
/// error rather than a charge on the enclosing function. An unknown effect is left to the capability pass.
pub fn xa_gtyp_chk_worker_pure(hn: Val, wt: Val, state: Val, dyn_: Val) -> Val {
    let ft = xa_gtyp_deref(wt, head(dyn_));
    if (pairp(ft) && (head(ft) == "fn")) {
        xa_gtyp_chk_worker_eff(hn, xa_gtyp_fn_eff(ft), state)
    } else if al_truthy(&(xa_gtyp_or_p(ft))) {
        xa_gtyp_chk_workers_pure(hn, nth(1, ft), state, dyn_)
    } else {
        true
    }
}

/// `xa-gtyp-chk-worker-pure` for a worker whose static effect `ef` is already known (`nil` when unknown).
pub fn xa_gtyp_chk_worker_eff(hn: Val, ef: Val, state: Val) -> Val {
    if (pairp(ef) && (head(ef) == "eff") && ((!(nth(1, ef) == 0)) || (!((nth(2, ef)).is_none())))) {
        panic!("{}", concat("Capability error in ", concat(state[0], concat(": parallel worker of ", concat(hn, concat(" must be pure, got effect ", xa_gtyp_fmt_eff(ef)))))));
    } else {
        true
    }
}

/// Applies `xa-gtyp-chk-worker-pure` to every worker type in `wts`.
pub fn xa_gtyp_chk_workers_pure(hn: Val, wts: Val, state: Val, dyn_: Val) -> Val {
    if wts.is_none() {
        true
    } else {
        let _w = xa_gtyp_chk_worker_pure(hn, head(wts), state, dyn_);
        xa_gtyp_chk_workers_pure(hn, tail(wts), state, dyn_)
    }
}

/// `(list T)` when `(apply vec lst)` spreads a list `lst` of element type `T` into the unshadowed `vec` builtin, else
/// nil. The vector holds exactly the list's elements, so it is typed `(vec T)` rather than `any`, which a binding
/// such as `((entries (vec (Route v w !e))) (apply vec routes))` could not accept for its definite effect claim.
pub fn xa_gtyp_apply_vec_elem(args_orig: Val, arg_vals: Val, env: Val, state: Val, subst: Val) -> Val {
    if (pairp(args_orig) &&
        symbolp(head(args_orig)) &&
        (xa_bi_name(head(args_orig).to_string()) == "vec") &&
        al_truthy(&(xa_gtyp_builtin_head_p(head(args_orig).to_string(), env, state)))) {
        let lt = xa_gtyp_deref(nth(1, arg_vals), subst);
        if (pairp(lt) && (head(lt) == "g") && (nth(1, lt) == "list") && (xa_list_len(nth(2, lt)) == 1)) {
            vec![xa_gtyp_resolve_eval(head(nth(2, lt)), subst, None)]
        } else {
            None
        }
    } else {
        None
    }
}

/// Result type of `(get m k)`: `any`, as for every map lookup, except that a value type `vt` making a definite effect
/// claim (`xa-gtyp-eff-claim-p`), owing one (`xa-gtyp-eff-claim-neg-p`), or under `--strict-types` carrying a typed
/// `(pid M)`, nominal newtype, function type, or rigid type parameter (`xa-gtyp-strict-keep-val-p`) is kept.
pub fn xa_gtyp_get_claim_val(vt: Val, subst: Val) -> Val {
    let r = xa_gtyp_resolve_eval(vt, subst, None);
    if ((!r.is_none()) &&
        (al_truthy(&(xa_gtyp_eff_claim_p(vec![r], subst, 0))) ||
            al_truthy(&(xa_gtyp_eff_claim_neg_p(r, subst))) ||
            al_truthy(&(xa_gtyp_strict_keep_val_p(r, subst))))) {
        r
    } else {
        None
    }
}

/// At a direct call of `hn`, a verified pure higher-order function (`" ?xsafe <hn>"` from the capability pass: its
/// dynamic calls of the parameters at those indices need no `!dyn`), refuses an argument there whose function type
/// trusts a parameter making a definite effect claim (`xa-gtyp-eff-claim-p`), such as `(r (Router !pure))` or an
/// unannotated lambda parameter inferred as one: `hn` calls it with values of unchecked type, so an `!io` router
/// could run inside that "pure" function uncharged.
pub fn xa_gtyp_chk_pure_ho_args(hn: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    let st0 = state[3];
    let globs = (if st0.is_none() { None } else { xa_sb_get_val(" ?xfglobs", st0) });
    let pidxs = if globs.is_none() {
        None
    } else {
        xa_sb_get_val(concat(" ?xsafe ", string_downcase(hn)), globs)
    };
    if pidxs.is_none() {
        true
    } else {
        xa_gtyp_chk_pure_ho_idxs(hn, pidxs, arg_vals, state, dyn_)
    }
}

/// Worker of `xa-gtyp-chk-pure-ho-args` over the dynamically called parameter indices `pidxs`.
pub fn xa_gtyp_chk_pure_ho_idxs(hn: Val, pidxs: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    if pidxs.is_none() {
        true
    } else {
        let at = xa_gtyp_deref(xa_nth_safe(head(pidxs), arg_vals), head(dyn_));
        if (pairp(at) &&
            (head(at) == "fn") &&
            al_truthy(&(xa_gtyp_eff_claim_p(nth(1, at), head(dyn_), 0)))) {
            panic!("{}", concat("Capability error in ", concat(hn, concat(": dynamic closure call requires !dyn when module has escaping effectful closures (argument ", concat((head(pidxs) + 1).to_string(), concat(" passed in ", concat(state[0], concat(" has type ", concat(xa_gtyp_fmt_eval(at, head(dyn_), None), ", whose parameter types make effect claims the dynamic call cannot check)")))))))));
        } else {
            xa_gtyp_chk_pure_ho_idxs(hn, tail(pidxs), arg_vals, state, dyn_)
        }
    }
}

/// Checks the arguments `avs` (source forms `aos`) of `(apply f a1 ... an xs)`, or of `(spawn f xs)`, against `f`'s
/// parameter types `ps` as a direct call would (`xa-gtyp-chk-apply-each-claim`): builtin `hn` hands them over
/// unchecked (`apply` types its result from `ps` themselves), so a positional argument meets the parameter it fills, and
/// every element the spread list `xs` may hold meets each parameter it may fill (`xa-gtyp-chk-apply-rest-claims`).
/// Returns the updated `dyn`.
pub fn xa_gtyp_chk_apply_claims(hn: Val, avs: Val, aos: Val, ps: Val, env: Val, state: Val, dyn_: Val) -> Val {
    if (avs.is_none() || ps.is_none()) {
        dyn_
    } else if tail(avs).is_none() {
        xa_gtyp_chk_apply_rest_claims(hn, xa_gtyp_deref(head(avs), head(dyn_)), (if pairp(aos) { head(aos) } else { None }), ps, env, state, dyn_)
    } else {
        xa_gtyp_chk_apply_claims(hn, tail(avs), (if pairp(aos) { tail(aos) } else { None }), tail(ps), env, state, xa_gtyp_chk_claim_arg(hn, head(avs), head(ps), state, dyn_))
    }
}

/// Checks one argument type `ta` (nil when unknown) that builtin `hn` passes to the parameter type `tk` it fills
/// (`xa-gtyp-chk-apply-each-claim`).
pub fn xa_gtyp_chk_claim_arg(hn: Val, ta: Val, tk: Val, state: Val, dyn_: Val) -> Val {
    xa_gtyp_chk_apply_each_claim(hn, vec![ta], tk, state, dyn_)
}

/// `xa-gtyp-chk-apply-claims` for the spread list of type `lt` and source form `lo` against the parameters `ps` it
/// fills: `nil` fills nothing, a literal `(list e1 ... en)` fills them in order (each element typed on its own), a
/// `(pair A B)` fills one with `A` and the rest from `B`, a `(list E)` fills each with `E`, a heterogeneous list of
/// recorded element types may put any of them anywhere, an element-less one owing obligations (slot 3) may put any of
/// them or an unknown value anywhere, a union or `(? L)` may be any of its lists, and any other list holds elements of
/// unknown type (a refined type parameter owing an obligation is refused there, `xa-gtyp-vecref-neg-chk`).
pub fn xa_gtyp_chk_apply_rest_claims(hn: Val, lt: Val, lo: Val, ps: Val, env: Val, state: Val, dyn_: Val) -> Val {
    if (ps.is_none() || (lt == "nil") || (xa_gtyp_tp_ref_kind(lt) == "nil")) {
        dyn_
    } else if al_truthy(&(xa_gtyp_or_p(lt))) {
        xa_gtyp_chk_apply_rest_or(hn, nth(1, lt), ps, env, state, dyn_)
    } else if (pairp(lt) && (head(lt) == "?")) {
        xa_gtyp_chk_apply_rest_claims(hn, xa_gtyp_deref(nth(1, lt), head(dyn_)), None, ps, env, state, dyn_)
    } else if (pairp(lo) &&
        symbolp(head(lo)) &&
        (xa_bi_name(head(lo).to_string()) == "list") &&
        al_truthy(&(xa_gtyp_builtin_head_p(head(lo).to_string(), env, state))) &&
        al_truthy(&(xa_proper_list_p(lo)))) {
        xa_gtyp_chk_apply_lit_claims(hn, tail(lo), ps, env, state, dyn_)
    } else if (pairp(lt) && (head(lt) == "tp")) {
        let _n = if al_truthy(&(state[10])) {
            true
        } else {
            xa_gtyp_vecref_neg_chk(hn, lt, None, state, cons(None, dyn_))
        };
        xa_gtyp_chk_apply_same_claims(hn, vec![(if al_truthy(&(state[10])) { xa_gtyp_tp_elem(lt, "#e") } else { None })], ps, state, dyn_)
    } else if (pairp(lt) && (head(lt) == "g") && (nth(1, lt) == "pair") && (xa_list_len(nth(2, lt)) == 2)) {
        let dyn1 = xa_gtyp_chk_claim_arg(hn, nth(0, nth(2, lt)), head(ps), state, dyn_);
        xa_gtyp_chk_apply_rest_claims(hn, xa_gtyp_deref(nth(1, nth(2, lt)), head(dyn1)), None, tail(ps), env, state, dyn1)
    } else if (pairp(lt) && (head(lt) == "g") && (nth(1, lt) == "list") && (xa_list_len(nth(2, lt)) == 1)) {
        xa_gtyp_chk_apply_same_claims(hn, vec![head(nth(2, lt))], ps, state, dyn_)
    } else if (pairp(lt) && (head(lt) == "h") && (nth(1, lt) == "list") && pairp(xa_nth_safe(2, lt))) {
        xa_gtyp_chk_apply_same_claims(hn, nth(2, lt), ps, state, dyn_)
    } else if (pairp(lt) && (head(lt) == "h") && pairp(xa_gtyp_het_obl(lt))) {
        xa_gtyp_chk_apply_same_claims(hn, cons(None, xa_gtyp_het_obl(lt)), ps, state, dyn_)
    } else {
        xa_gtyp_chk_apply_same_claims(hn, vec![None], ps, state, dyn_)
    }
}

/// `xa-gtyp-chk-apply-rest-claims` for each member type of a spread list union `ms`, any of which `hn` may spread.
pub fn xa_gtyp_chk_apply_rest_or(hn: Val, ms: Val, ps: Val, env: Val, state: Val, dyn_: Val) -> Val {
    if ms.is_none() {
        dyn_
    } else {
        xa_gtyp_chk_apply_rest_or(hn, tail(ms), ps, env, state, xa_gtyp_chk_apply_rest_claims(hn, xa_gtyp_deref(head(ms), head(dyn_)), None, ps, env, state, dyn_))
    }
}

/// Types each element form of a literal spread list in `env` and checks it against the parameter it fills.
pub fn xa_gtyp_chk_apply_lit_claims(hn: Val, es: Val, ps: Val, env: Val, state: Val, dyn_: Val) -> Val {
    if (es.is_none() || ps.is_none()) {
        dyn_
    } else {
        let er = xa_gtyp_eval(head(es), env, None, state, dyn_);
        xa_gtyp_chk_apply_lit_claims(hn, tail(es), tail(ps), env, state, xa_gtyp_chk_claim_arg(hn, head(er), head(ps), state, tail(er)))
    }
}

/// Checks every possible spread-list element type in `ets` (nil when unknown) against every parameter in `ps`.
pub fn xa_gtyp_chk_apply_same_claims(hn: Val, ets: Val, ps: Val, state: Val, dyn_: Val) -> Val {
    if ps.is_none() {
        dyn_
    } else {
        xa_gtyp_chk_apply_same_claims(hn, ets, tail(ps), state, xa_gtyp_chk_apply_each_claim(hn, ets, head(ps), state, dyn_))
    }
}

/// Checks the possible types `ets` (nil when unknown) of the value builtin `hn` passes to a parameter of type `tk`, as
/// a direct call checks its argument. A parameter making a definite effect claim (`xa-gtyp-eff-claim-p`), or under
/// `--strict-types` carrying a typed `(pid M)` protocol (`xa-gtyp-type-has-typed-pid-p`, including through generic
/// struct/ADT fields) or a `fn` type (`xa-gtyp-type-has-fn-p`), is unified with each of them and raises the direct
/// call's type error on a mismatch, and so is every one of them that owes a negative effect obligation
/// (`xa-gtyp-eff-claim-neg-p`). Any other value is unified with the parameter in turn (`xa-gtyp-apply-soft-loop`),
/// so its open variables, such as the `A` of `(def (id A) ((x A)) -> A x)`, are bound to the types they receive:
/// `(apply id (list r))` then types as `r` does, never as an open variable a later use could claim as `(Router !pure)`.
pub fn xa_gtyp_chk_apply_each_claim(hn: Val, ets: Val, tk: Val, state: Val, dyn_: Val) -> Val {
    let _bs = xa_gtyp_chk_apply_sinks(hn, ets, tk, state, dyn_);
    let sp = state[10];
    if (al_truthy(&(xa_gtyp_eff_claim_p(vec![tk], head(dyn_), 0))) ||
        al_truthy(&(xa_gtyp_type_has_nt_p(tk, state[3], head(dyn_)))) ||
        (al_truthy(&(sp)) &&
            (al_truthy(&(xa_gtyp_type_has_typed_pid_p(tk, head(dyn_)))) ||
                al_truthy(&(xa_gtyp_type_has_fn_p(tk, head(dyn_))))))) {
        xa_gtyp_chk_apply_hard_loop(hn, ets, tk, state, dyn_)
    } else {
        let neg = xa_gtyp_apply_neg_ets(ets, head(dyn_), true, None);
        let dyn1 = (if neg.is_none() { dyn_ } else { xa_gtyp_chk_apply_hard_loop(hn, neg, tk, state, dyn_) });
        let rest = (if neg.is_none() { ets } else { xa_gtyp_apply_neg_ets(ets, head(dyn_), None, None) });
        xa_gtyp_apply_soft_loop(rest, tk, dyn1, dyn1, sp)
    }
}

/// The members of `ets` that owe a negative effect obligation (`want` t) or that owe none (`want` nil), in order.
pub fn xa_gtyp_apply_neg_ets(ets: Val, subst: Val, want: Val, acc: Val) -> Val {
    if ets.is_none() {
        reverse(acc)
    } else {
        xa_gtyp_apply_neg_ets(tail(ets), subst, want, if al_eq((!(al_truthy(&(xa_gtyp_eff_claim_neg_p(head(ets), subst))))), (!al_truthy(&(want)))) {
            cons(head(ets), acc)
        } else {
            acc
        })
    }
}

/// Rejects a value of `ets` that builtin `hn` would pass into a bottom slot of the parameter type `tk`
/// (`xa-gtyp-chk-bot-sinks`); returns nil when none does.
pub fn xa_gtyp_chk_apply_sinks(hn: Val, ets: Val, tk: Val, state: Val, dyn_: Val) -> Val {
    if ets.is_none() {
        None
    } else {
        let _bs = xa_gtyp_chk_bot_sinks(hn, vec![head(ets)], vec![tk], state, dyn_);
        xa_gtyp_chk_apply_sinks(hn, tail(ets), tk, state, dyn_)
    }
}

/// Worker of `xa-gtyp-chk-apply-each-claim` for a claiming, newtype, strict typed-pid, or strict function parameter `tk`.
pub fn xa_gtyp_chk_apply_hard_loop(hn: Val, ets: Val, tk: Val, state: Val, dyn_: Val) -> Val {
    if ets.is_none() {
        dyn_
    } else {
        let ta = head(ets);
        if (ta.is_none() &&
            al_truthy(&(state[10])) &&
            (al_truthy(&(xa_gtyp_type_has_typed_pid_p(tk, head(dyn_)))) ||
                al_truthy(&(xa_gtyp_type_has_fn_p(tk, head(dyn_)))) ||
                al_truthy(&(xa_gtyp_type_has_nt_p(tk, state[3], head(dyn_)))))) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(hn, concat(" expected ", concat(xa_gtyp_fmt_eval(tk, head(dyn_), None), ", got any")))))));
        } else {
            xa_gtyp_chk_apply_hard_loop(hn, tail(ets), tk, state, xa_gtyp_chk_arg_pairs(hn, vec![ta], vec![tk], state, dyn_))
        }
    }
}

/// Worker of `xa-gtyp-chk-apply-each-claim` for a non-claiming parameter type `tk`: unifies it with each of `ets` in
/// turn. Under `--strict-types`, an unknown (`nil`) or mismatching argument drops bindings made since `dyn0` and binds
/// open variables of `tk` to fresh unforgeable opaque rigid types (`xa-gtyp-absorb-opaque-deep`) so `apply` never erases
/// a generic or heterogeneous argument's protocol to `any`; in gradual mode, open variables absorb gradual `any`.
pub fn xa_gtyp_apply_soft_loop(ets: Val, tk: Val, dyn0: Val, dyn_: Val, strict_p: Val) -> Val {
    if ets.is_none() {
        dyn_
    } else if (al_truthy(&(strict_p)) && head(ets).is_none()) {
        xa_gtyp_absorb_opaque_deep(tk, cons(head(dyn0), tail(dyn_)))
    } else {
        let ur = xa_gtyp_compat_one(head(ets), tk, dyn_);
        if al_truthy(&(head(ur))) {
            xa_gtyp_apply_soft_loop(tail(ets), tk, dyn0, tail(ur), strict_p)
        } else if al_truthy(&(strict_p)) {
            xa_gtyp_absorb_opaque_deep(tk, cons(head(dyn0), tail(dyn_)))
        } else {
            cons(xa_gtyp_absorb_unk_deep(tk, head(dyn0)), tail(dyn_))
        }
    }
}

