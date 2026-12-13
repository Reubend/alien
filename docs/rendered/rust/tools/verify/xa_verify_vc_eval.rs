// [Alien pure view (rust) | 140 fns, 0 structs | 0 effectful]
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

/// Evaluate all expressions in a (decreases ...) tuple into non-negative integer measure term IDs.
pub fn xan_vc_eval_measures(decs: Val, env: Val, st: Val, genv: Val, acc: Val) -> Val {
    if decs.is_none() {
        cons(true, cons(reverse(acc), st))
    } else {
        xan_let_ok(
            (r(xan_vc_eval_measure_expr(head(decs), env, st, genv)))(),
            xan_vc_eval_measures(tail(decs), env, tail(r), genv, cons(head(r), acc))
        )
    }
}

/// Build lexicographic strict decrease negated states:
/// Must prove: all cur_j >= 0, all arg_j >= 0, AND (arg_0 < cur_0 \/ (arg_0 = cur_0 /\ arg_1 < cur_1) \/ ...)
pub fn xan_vc_prove_all_nonneg(ids: Val, st: Val, desc: Val) -> Val {
    if ids.is_none() {
        cons(true, st)
    } else {
        xan_let_ok(
            (r(xan_vc_prove_le(st, xan_lin_var_c(head(ids), -1), concat(desc, " >= 0"))))(),
            xan_vc_prove_all_nonneg(tail(ids), r, desc)
        )
    }
}

/// V-06: the compiled `decreases` check traps unless every int measure is >= 0 on entry, so prove that under the
/// requires for recursive and non-recursive functions alike (list/vector lengths and ADT sizes are never negative).
pub fn xan_vc_prove_entry_measures(decs: Val, env: Val, st: Val, genv: Val, nm: Val) -> Val {
    if decs.is_none() {
        cons(true, st)
    } else {
        xan_let_ok(
            (er(xan_vc_eval(head(decs), env, st, genv, None)))(),
            if (!(xan_proper_list_len(er) == 1)) {
                cons(None, "decreases measure must be deterministic (single branch)")
            } else {
                {
                    let b = head(er);
                    let id = al_at(b, 0);
                    let k = al_at(b, 1);
                    let s1 = al_at(b, 2);
                    if al_truthy(&(xan_int_k_p(k))) {
                        xan_let_ok(
                            (s2(
                                xan_vc_prove_le(
                                    s1,
                                    xan_lin_var_c(id, -1),
                                    concat("decreases measure >= 0 on entry to ", nm.to_string())
                                )
                            ))(),
                            xan_vc_prove_entry_measures(tail(decs), env, s2, genv, nm)
                        )
                    } else {
                        xan_vc_prove_entry_measures(tail(decs), env, s1, genv, nm)
                    }
                }
            }
        )
    }
}

/// Preserve updated VC and certificate counters from a sub-proof without leaking temporary path hypotheses.
pub fn xan_st_with_counts(st: Val, n_vc: Val, n_cert: Val) -> Val {
    vec![
        al_at(st, 0),
        al_at(st, 1),
        al_at(st, 2),
        al_at(st, 3),
        al_at(st, 4),
        al_at(st, 5),
        n_vc,
        n_cert,
        xan_st_evs(st),
        xan_st_mode(st)
    ]
}

/// Lex decrease check: cur-ids and arg-ids (non-empty same length).
/// To prove (a0 < c0 \/ (a0 = c0 /\ rest)):
/// Refute (a0 > c0) AND refute (a0 = c0 /\ ~rest), NEVER leaking temporary a0 = c0 into returned state!
pub fn xan_vc_prove_lex_dec(cur_ids: Val, arg_ids: Val, st: Val) -> Val {
    if cur_ids.is_none() {
        cons(None, "Verification failed: decreases measure did not strictly decrease")
    } else {
        let c0 = head(cur_ids);
        let a0 = head(arg_ids);
        xan_let_ok(
            (st1(xan_vc_prove_le(st, xan_lin_diff(a0, c0), "decreases measure <= previous")))(),
            {
                let st_eq = xan_st_add_eq_int(st1, xan_lin_diff(a0, c0));
                if tail(cur_ids).is_none() {
                    let dr = xan_st_check_dead(st_eq);
                    if al_eq(head(dr), sym("dead")) {
                        cons(true, xan_st_bump_vc(st1, 1, 1))
                    } else if al_eq(head(dr), sym("kernel-err")) {
                        cons(None, tail(dr))
                    } else {
                        cons(None, "Verification failed: decreases measure not strictly smaller")
                    }
                } else {
                    xan_let_ok(
                        (r2(xan_vc_prove_lex_dec(tail(cur_ids), tail(arg_ids), st_eq)))(),
                        cons(true, xan_st_with_counts(st1, al_at(r2, 6), al_at(r2, 7)))
                    )
                }
            }
        )
    }
}

/// Collect entry and recursive-call sizeof term IDs for all ADT parameters in fixed parameter order.
pub fn xan_vc_collect_adt_sizes(adt_ps: Val, arg_ids: Val, st: Val, c_acc: Val, a_acc: Val) -> Val {
    if adt_ps.is_none() {
        vec![reverse(c_acc), reverse(a_acc), st]
    } else {
        let p = head(adt_ps);
        let pidx = head(p);
        let pvid = tail(p);
        let avid = nth(pidx, arg_ids);
        let sr1 = xan_st_sizeof(st, pvid);
        let sr2 = xan_st_sizeof(tail(sr1), avid);
        xan_vc_collect_adt_sizes(tail(adt_ps), arg_ids, tail(sr2), cons(head(sr1), c_acc), cons(head(sr2), a_acc))
    }
}

/// Structural ADT termination: FIXED global lexicographic order over (sizeof(adt_0), ..., sizeof(adt_{k-1})).
/// Every sizeof(t) >= 1 >= 0, so lex order over Nat^k is strictly well-founded across all call sites!
pub fn xan_vc_prove_adt_dec(adt_ps: Val, arg_ids: Val, st: Val) -> Val {
    if adt_ps.is_none() {
        cons(None, "Verification failed: recursive call requires (decreases ...) or ADT structural param")
    } else {
        let sv = xan_vc_collect_adt_sizes(adt_ps, arg_ids, st, None, None);
        let cids = al_at(sv, 0);
        let aids = al_at(sv, 1);
        let st1 = al_at(sv, 2);
        xan_vc_prove_lex_dec(cids, aids, st1)
    }
}

/// Return true if any type expression in a list mentions a symbol from tps.
pub fn xan_type_list_has_tparam_p(xs: Val, tps: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(xan_type_has_tparam_p(head(xs), tps))) {
        true
    } else {
        xan_type_list_has_tparam_p(tail(xs), tps)
    }
}

/// Return true if a type expression mentions any function type parameter from tps (recursively).
pub fn xan_type_has_tparam_p(ty: Val, tps: Val) -> Val {
    if tps.is_none() {
        None
    } else if symbolp(ty) {
        (!((member(ty, tps)).is_none()))
    } else if (pairp(ty) && al_truthy(&(xan_proper_list_p(ty))) && symbolp(head(ty))) {
        let hd = head(ty);
        let s = string_downcase(head(ty).to_string());
        if (al_eq(hd, sym("__xan_nom")) || (s == "struct")) {
            None
        } else if ((s == "fn") &&
            ((xan_proper_list_len(ty) == 3) || (xan_proper_list_len(ty) == 4)) &&
            al_truthy(&(xan_proper_list_p(head(tail(ty)))))) {
            al_or(
                xan_type_list_has_tparam_p(head(tail(ty)), tps),
                || xan_type_has_tparam_p(nth(2, ty), tps)
            )
        } else {
            xan_type_list_has_tparam_p(tail(ty), tps)
        }
    } else {
        None
    }
}

/// Apply per-slot utd wrapping to a polymorphic (values ...) return kind for slots mentioning tps.
pub fn xan_mark_poly_ret_list(raw_tys: Val, inst_ks: Val, tps: Val, acc: Val) -> Val {
    if (raw_tys.is_none() || inst_ks.is_none()) {
        reverse(acc)
    } else {
        xan_mark_poly_ret_list(tail(raw_tys), tail(inst_ks), tps, cons(xan_mark_poly_ret_kind(head(raw_tys), head(inst_ks), tps), acc))
    }
}

/// Return true if any semantic kind in a list contains an abstract (tparam . sym) kind.
pub fn xan_kind_list_has_tparam_p(ks: Val) -> Val {
    if ks.is_none() {
        None
    } else if al_truthy(&(xan_kind_has_tparam_p(head(ks)))) {
        true
    } else {
        xan_kind_list_has_tparam_p(tail(ks))
    }
}

/// Return true if a semantic kind contains an abstract (tparam . sym) kind.
pub fn xan_kind_has_tparam_p(k: Val) -> Val {
    if (!pairp(k)) {
        None
    } else if al_eq(head(k), sym("tparam")) {
        true
    } else if (al_eq(head(k), sym("utd")) ||
        al_eq(head(k), sym("list")) ||
        al_eq(head(k), sym("vec")) ||
        al_eq(head(k), sym("pvec")) ||
        al_eq(head(k), sym("opt")) ||
        al_eq(head(k), sym("pid"))) {
        xan_kind_has_tparam_p(tail(k))
    } else if (al_eq(head(k), sym("tuple")) || al_eq(head(k), sym("values")) || al_eq(head(k), sym("union"))) {
        xan_kind_list_has_tparam_p(tail(k))
    } else if (al_eq(head(k), sym("map")) || al_eq(head(k), sym("pair"))) {
        al_or(xan_kind_has_tparam_p(head(tail(k))), || xan_kind_has_tparam_p(tail(tail(k))))
    } else if al_eq(head(k), sym("fn")) {
        al_or(xan_kind_list_has_tparam_p(head(tail(k))), || xan_kind_has_tparam_p(tail(tail(k))))
    } else if al_eq(head(k), sym("fn-eff")) {
        al_or(
            xan_kind_list_has_tparam_p(head(tail(tail(k)))),
            || xan_kind_has_tparam_p(tail(tail(tail(k))))
        )
    } else if (al_eq(head(k), sym("struct")) || al_eq(head(k), sym("data"))) {
        xan_kind_list_has_tparam_p(tail(tail(k)))
    } else {
        None
    }
}

/// Mark instantiated return kinds (and individual (values ...) slots) mentioning unguarded type parameters as utd (C6).
pub fn xan_mark_poly_ret_kind(raw_rt: Val, inst_k: Val, tps: Val) -> Val {
    if tps.is_none() {
        inst_k
    } else if (al_truthy(&(xan_values_kind_p(inst_k))) &&
        pairp(raw_rt) &&
        symbolp(head(raw_rt)) &&
        (string_downcase(head(raw_rt).to_string()) == "values")) {
        cons(sym("values"), xan_mark_poly_ret_list(tail(raw_rt), tail(inst_k), tps, None))
    } else if (al_truthy(&(xan_type_has_tparam_p(raw_rt, tps))) &&
        (!al_truthy(&(xan_kind_has_tparam_p(inst_k))))) {
        xan_utd_kind(inst_k)
    } else {
        inst_k
    }
}

/// Bind callee params to argument ids/kinds: a guarded scalar/non-bool/non-opt/non-tuple param (gs flag) binds an
/// unvalidated argument with the formal kind; polymorphic, bool, (? T), and tuple params keep their actual kind.
pub fn xan_vc_bind_call_env(pnames: Val, aids: Val, aks: Val, pks: Val, gs: Val, env: Val) -> Val {
    if pnames.is_none() {
        env
    } else {
        let ak = head(aks);
        let pk = head(pks);
        let bk = if (al_truthy(&(xan_utd_p(ak))) &&
                al_truthy(&(head(gs))) &&
                (!pk.is_none()) &&
                (!al_truthy(&(xan_bool_or_opt_bool_p(pk)))) &&
                (!al_truthy(&(xan_opt_kind_p(pk)))) &&
                (!al_truthy(&(xan_union_kind_p(pk)))) &&
                (!al_truthy(&(xan_tuple_kind_p(pk))))) {
            pk
        } else {
            ak
        };
        xan_vc_bind_call_env(tail(pnames), tail(aids), tail(aks), tail(pks), tail(gs), map_put(env, head(pnames), cons(head(aids), bk)))
    }
}

/// Per-parameter validation flags of a signature (xan-vc-bind-call-env, xan-vc-guard-int-args): a parameter mentioning a
/// function type parameter is never trusted as its formal kind, since its guard checks only the outer shape.
pub fn xan_sig_param_guards(sig: Val) -> Val {
    let tps = al_at(sig, 8);
    let ptys = al_at(sig, 9);
    if tps.is_none() {
        xan_repeat_kind(xan_proper_list_len(al_at(sig, 0)), true, None)
    } else {
        xan_list_map(
            (|pt| {
                (!(al_truthy(&(xan_type_has_tparam_p(pt, tps)))))
            }),
            ptys
        )
    }
}

/// Per-parameter runtime-guard flags of a signature for xan-vc-contract-guard-check: the compiler emits an entry guard for
/// every parameter whose declared type has a checked code (xan-field-type-guarded-p mirrors xa-norm-type-in), so a
/// polymorphic `(list a)`, `(vec a)`, `(G a)`, `(tuple a i64)`, `(map k v)`, `(pair a b)` or `(fn (a) b)` parameter is
/// guarded too; only a bare type parameter, `any`, `bool` and their `(? T)` forms are not.
pub fn xan_sig_param_guarded_p(sig: Val) -> Val {
    let tps = al_at(sig, 8);
    let ptys = al_at(sig, 9);
    if tps.is_none() {
        xan_repeat_kind(xan_proper_list_len(al_at(sig, 0)), true, None)
    } else {
        xan_list_map(
            (|pt| {
                xan_field_type_guarded_p(pt, tps)
            }),
            ptys
        )
    }
}

/// Does a signature's return type mention any function type parameter (unguarded polymorphic return, C6)?
pub fn xan_sig_ret_bare_tparam_p(sig: Val) -> Val {
    xan_type_has_tparam_p(al_at(sig, 10), al_at(sig, 8))
}

/// Trap-event kind of a runtime return/field guard check: fix61 for i64, else the guarded kind's printed form.
pub fn xan_ev_guard_kind(k: Val) -> Val {
    if al_eq(k, sym("int")) {
        sym("fix")
    } else if al_eq(k, sym("exint")) {
        sym("int")
    } else {
        cons(sym("ret"), format_sexp(k))
    }
}

/// Apply an inlined callee's runtime return guard to its result branches: an unvalidated result of a guarded concrete
/// non-values/non-bool/non-opt/non-tuple kind is validated by the return guard (a trap event); unguarded, values, bool,
/// (? T) and tuple results, and every result inside a contract (mode 'off, where no guard runs), stay utd.
pub fn xan_vc_guard_ret_brs(brs: Val, ret_k: Val, guarded: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let k = al_at(b, 1);
        let eff_ret = xan_unwrap_single_val(ret_k);
        if (al_truthy(&(guarded)) &&
            (!al_truthy(&(xan_values_kind_p(ret_k)))) &&
            al_truthy(&(xan_utd_p(k))) &&
            (!(al_eq(xan_st_mode(al_at(b, 2)), sym("off")))) &&
            (!al_truthy(&(xan_bool_or_opt_bool_p(eff_ret)))) &&
            (!al_truthy(&(xan_opt_kind_p(eff_ret)))) &&
            (!al_truthy(&(xan_union_kind_p(eff_ret)))) &&
            (!al_truthy(&(xan_tuple_kind_p(eff_ret)))) &&
            al_truthy(&(xan_kind_compat_p(tail(k), eff_ret)))) {
            xan_let_ok(
                (se(xan_st_event(al_at(b, 2), xan_ev_guard_kind(eff_ret), vec![al_at(b, 0)])))(),
                xan_vc_guard_ret_brs(tail(brs), ret_k, guarded, cons(
                    vec![
                        al_at(b, 0),
                        eff_ret,
                        if al_eq(eff_ret, sym("int")) {
                            xan_st_assume_range(se, al_at(b, 0), xan_fx_min(), xan_fx_max())
                        } else {
                            se
                        }
                    ],
                    acc
                ))
            )
        } else {
            xan_vc_guard_ret_brs(tail(brs), ret_k, guarded, cons(b, acc))
        }
    }
}

/// Verify call argument count and kind compatibility against a function or constructor signature; the callee's
/// or constructor's runtime guard re-validates an unvalidated (utd) argument's top-level shape.
pub fn xan_vc_check_arg_kinds(aks: Val, pkinds: Val, fn_nm: Val) -> Val {
    if (aks.is_none() && pkinds.is_none()) {
        cons(true, None)
    } else if (aks.is_none() || pkinds.is_none()) {
        xan_err_cat("Arity mismatch in call to ", fn_nm.to_string())
    } else if (!(al_truthy(&(xan_kind_guard_compat_p(head(aks), head(pkinds), true))))) {
        cons(
            None,
            concat("Type mismatch in call to ", fn_nm.to_string(), ": expected ", head(pkinds).to_string(), ", got ", head(aks).to_string())
        )
    } else {
        xan_vc_check_arg_kinds(tail(aks), tail(pkinds), fn_nm)
    }
}

/// Constant vector literals #(...) / (__xa_vec_lit ...) have kind 'vec and exact length n.
/// Elements can be heterogeneous quoted datums, so do NOT assert element types.
pub fn xan_vc_eval_vec_lit(st: Val, n: Val) -> Val {
    let ar = xan_st_alloc_fresh(st, vec![sym("var"), "__vec_lit", sym("vec")]);
    cons(true, vec![vec![head(ar), sym("vec"), xan_st_assume_vlen(tail(ar), head(ar), n)]])
}

/// Evaluate one quoted datum inside a vector literal against an expected tuple slot kind.
pub fn xan_vc_eval_vec_lit_datum(el: Val, ek: Val, st: Val) -> Val {
    if numberp(el) {
        let cr = xan_st_int_const(st, el);
        let id = head(cr);
        let s1 = tail(cr);
        if (!(al_truthy(&(xan_kind_compat_p(sym("int"), ek))))) {
            cons(None, concat("Tuple literal element type mismatch: expected ", ek.to_string(), ", got int"))
        } else {
            xan_let_ok(
                (s2(
                    if (al_eq(ek, sym("int")) || al_truthy(&(xan_kind_opt_or_union_has_int_p(ek)))) {
                        xan_vc_prove_range(s1, id, xan_fx_min(), xan_fx_max(), "tuple literal i64 element fix61")
                    } else {
                        cons(true, s1)
                    }
                ))(),
                cons(true, cons(id, s2))
            )
        }
    } else if stringp(el) {
        if (!(al_truthy(&(xan_kind_compat_p(sym("str"), ek))))) {
            cons(None, concat("Tuple literal element type mismatch: expected ", ek.to_string(), ", got str"))
        } else {
            let ar = xan_st_lit(st, el, sym("str"));
            let lr = xan_st_vlen(tail(ar), head(ar));
            let s2 = xan_st_add_eq_int(tail(lr), xan_lin_add(xan_lin_var(head(lr)), xan_lin_const((0 - el.len()))));
            cons(true, cons(head(ar), s2))
        }
    } else if al_eq(el, true) {
        if (!(al_truthy(&(xan_kind_compat_p(sym("bool"), ek))))) {
            cons(None, concat("Tuple literal element type mismatch: expected ", ek.to_string(), ", got bool"))
        } else {
            cons(true, cons(xan_st_true_id(), st))
        }
    } else if el.is_none() {
        if al_truthy(&(xan_list_kind_p(ek))) {
            let ar = xan_st_lit(st, None, ek);
            let lr = xan_st_vlen(tail(ar), head(ar));
            let s2 = xan_st_add_eq_int(tail(lr), xan_lin_var(head(lr)));
            cons(true, cons(head(ar), s2))
        } else if al_truthy(&(xan_opt_kind_p(ek))) {
            let ar = xan_st_lit(st, None, ek);
            cons(true, cons(head(ar), tail(ar)))
        } else if al_eq(ek, sym("bool")) {
            cons(true, cons(xan_st_false_id(), st))
        } else {
            cons(None, concat("Tuple literal element type mismatch: expected ", ek.to_string(), ", got nil"))
        }
    } else if symbolp(el) {
        if (!(al_truthy(&(xan_kind_compat_p(sym("sym"), ek))))) {
            cons(None, concat("Tuple literal element type mismatch: expected ", ek.to_string(), ", got sym"))
        } else {
            let ar = xan_st_lit(st, el, sym("sym"));
            cons(true, cons(head(ar), tail(ar)))
        }
    } else if vecp(el) {
        xan_let_ok(
            (brs(xan_vc_eval_vec_lit_typed(st, xan_vec_to_list(el), ek)))(),
            {
                let b = head(brs);
                if (!(al_truthy(&(xan_kind_compat_p(al_at(b, 1), ek))))) {
                    cons(
                        None,
                        concat("Tuple literal nested vector mismatch: expected ", ek.to_string(), ", got ", (al_at(b, 1)).to_string())
                    )
                } else {
                    cons(true, cons(al_at(b, 0), al_at(b, 2)))
                }
            }
        )
    } else {
        cons(None, "Unsupported datum in tuple vector literal")
    }
}

/// Check all quoted elements of a vector literal against expected tuple element kinds.
pub fn xan_vc_eval_tuple_lit_elems(els: Val, eks: Val, st: Val, acc: Val) -> Val {
    if (els.is_none() && eks.is_none()) {
        cons(true, cons(reverse(acc), st))
    } else if (els.is_none() || eks.is_none()) {
        cons(None, "Tuple literal arity mismatch")
    } else {
        xan_let_ok(
            (r(xan_vc_eval_vec_lit_datum(head(els), head(eks), st)))(),
            xan_vc_eval_tuple_lit_elems(tail(els), tail(eks), tail(r), cons(head(r), acc))
        )
    }
}

/// Evaluate a vector literal against an optional expected tuple kind, verifying arity and per-slot types.
pub fn xan_vc_eval_vec_lit_typed(st: Val, els: Val, exp_k: Val) -> Val {
    let tup_k = (if al_truthy(&(xan_tuple_kind_p(exp_k))) { exp_k } else { (if (al_truthy(&(xan_opt_kind_p(exp_k))) && al_truthy(&(xan_tuple_kind_p(tail(exp_k))))) { tail(exp_k) } else { None }) });
    if tup_k.is_none() {
        xan_vc_eval_vec_lit(st, xan_proper_list_len(els))
    } else {
        let eks = tail(tup_k);
        let m = xan_proper_list_len(eks);
        let n = xan_proper_list_len(els);
        if (!(n == m)) {
            cons(
                None,
                concat("Tuple literal arity mismatch: expected ", m.to_string(), ", got ", n.to_string())
            )
        } else {
            xan_let_ok(
                (er(xan_vc_eval_tuple_lit_elems(els, eks, st, None)))(),
                {
                    let ids = head(er);
                    let s1 = tail(er);
                    let ar = xan_st_app(s1, "tuple", sym("tuple"), ids, tup_k);
                    let tid = head(ar);
                    let s2 = xan_st_assume_tuple_len(tail(ar), tid, tup_k);
                    cons(true, vec![vec![tid, tup_k, s2]])
                }
            )
        }
    }
}

/// Verify every element kind in a (vec ...) construction fits an expected homogeneous element kind and fix61 bounds.
pub fn xan_vc_check_vec_homog_elems(aids: Val, aks: Val, ek: Val, st: Val) -> Val {
    if aids.is_none() {
        cons(true, st)
    } else {
        let aid = head(aids);
        let ak = head(aks);
        if (!(al_truthy(&(xan_kind_guard_compat_p(ak, ek, true))))) {
            cons(None, concat("vec element type mismatch: expected ", ek.to_string(), ", got ", ak.to_string()))
        } else {
            xan_let_ok(
                (s1(
                    if (al_eq(ak, sym("int")) &&
                            (al_eq(ek, sym("int")) || al_truthy(&(xan_kind_opt_or_union_has_int_p(ek))))) {
                        xan_vc_prove_range(st, aid, xan_fx_min(), xan_fx_max(), "vec i64 element fix61")
                    } else {
                        cons(true, st)
                    }
                ))(),
                xan_vc_check_vec_homog_elems(tail(aids), tail(aks), ek, s1)
            )
        }
    }
}

/// Check whether any kind in a list is unvalidated (utd) or invalid for an inferred tuple slot.
pub fn xan_vc_infer_tuple_kinds(aks: Val, has_utd: Val, acc: Val) -> Val {
    if aks.is_none() {
        cons(true, cons(reverse(acc), has_utd))
    } else {
        let ak = head(aks);
        if (al_truthy(&(xan_kind_has_any_p(ak))) || al_truthy(&(xan_values_kind_p(ak)))) {
            cons(None, "vec element has unmodeled/multi-value kind")
        } else {
            xan_vc_infer_tuple_kinds(tail(aks), (if al_truthy(&(has_utd)) { has_utd } else { xan_utd_p(ak) }), cons(xan_strip_utd(ak), acc))
        }
    }
}

/// Prove fix61 bounds on every validated int slot of a constructed tuple.
pub fn xan_vc_prove_tuple_slot_ranges(aids: Val, aks: Val, eks: Val, st: Val) -> Val {
    if aids.is_none() {
        cons(true, st)
    } else {
        let aid = head(aids);
        let ak = head(aks);
        let ek = head(eks);
        xan_let_ok(
            (s1(
                if (al_eq(ak, sym("int")) &&
                        (al_eq(ek, sym("int")) || al_truthy(&(xan_kind_opt_or_union_has_int_p(ek))))) {
                    xan_vc_prove_range(st, aid, xan_fx_min(), xan_fx_max(), "tuple i64 element fix61")
                } else {
                    cons(true, st)
                }
            ))(),
            xan_vc_prove_tuple_slot_ranges(tail(aids), tail(aks), tail(eks), s1)
        )
    }
}

/// Return true if any semantic kind in a list is unvalidated (utd).
pub fn xan_any_utd_p(ks: Val) -> Val {
    if ks.is_none() {
        None
    } else if al_truthy(&(xan_utd_p(head(ks)))) {
        true
    } else {
        xan_any_utd_p(tail(ks))
    }
}

/// Build symbolic tuple or vector terms across all branches of a (vec e1 ... eN) call.
pub fn xan_vc_eval_vec_ctor_brs(brs: Val, mode: Val, target_k: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let aids = al_at(b, 0);
        let aks = al_at(b, 1);
        let st = al_at(b, 2);
        let n = xan_proper_list_len(aids);
        if al_eq(mode, sym("tuple")) {
            let eks = tail(target_k);
            xan_let_ok(
                (_tc(xan_vc_check_arg_kinds(aks, eks, sym("tuple"))))(s1(xan_vc_prove_tuple_slot_ranges(aids, aks, eks, st))),
                {
                    let ar = xan_st_app(xan_t12_add_utd_facts(s1, aids, aks), "tuple", sym("tuple"), aids, target_k);
                    let tid = head(ar);
                    let s2 = xan_st_assume_tuple_len(tail(ar), tid, target_k);
                    let rk = (if al_truthy(&(xan_any_utd_p(aks))) { xan_utd_kind(target_k) } else { target_k });
                    xan_vc_eval_vec_ctor_brs(tail(brs), mode, target_k, cons(vec![tid, rk, s2], acc))
                }
            )
        } else if al_eq(mode, sym("pvec-typed")) {
            let ek = tail(target_k);
            xan_let_ok(
                (s1(xan_vc_check_vec_homog_elems(aids, aks, ek, st)))(),
                {
                    let ar = xan_st_app(xan_t12_add_utd_facts(s1, aids, aks), "vec", sym("vec"), aids, target_k);
                    xan_vc_eval_vec_ctor_brs(tail(brs), mode, target_k, cons(vec![head(ar), target_k, xan_st_assume_vlen(tail(ar), head(ar), n)], acc))
                }
            )
        } else if al_eq(mode, sym("raw-vec")) {
            let ar = xan_st_alloc_fresh(st, vec![sym("var"), "__vec", sym("vec")]);
            xan_vc_eval_vec_ctor_brs(tail(brs), mode, target_k, cons(vec![head(ar), sym("vec"), xan_st_assume_vlen(tail(ar), head(ar), n)], acc))
        } else {
            xan_let_ok(
                (ir(xan_vc_infer_tuple_kinds(aks, None, None)))(),
                {
                    let eks = head(ir);
                    let has_utd = tail(ir);
                    let tup_k = cons(sym("tuple"), eks);
                    xan_let_ok(
                        (s1(xan_vc_prove_tuple_slot_ranges(aids, aks, eks, st)))(),
                        {
                            let ar = xan_st_app(xan_t12_add_utd_facts(s1, aids, aks), "tuple", sym("tuple"), aids, tup_k);
                            let tid = head(ar);
                            let s2 = xan_st_assume_tuple_len(tail(ar), tid, tup_k);
                            let rk = (if al_truthy(&(has_utd)) { xan_utd_kind(tup_k) } else { tup_k });
                            xan_vc_eval_vec_ctor_brs(tail(brs), mode, target_k, cons(vec![tid, rk, s2], acc))
                        }
                    )
                }
            )
        }
    }
}

/// Symbolically evaluate (vec e1 ... eN), validating tuple arity/slots when expected or inferring a tuple/vec kind.
pub fn xan_vc_eval_vec_ctor(args: Val, env: Val, st: Val, genv: Val, exp_k: Val) -> Val {
    let alen = xan_proper_list_len(args);
    let inner_ek = (if al_truthy(&(xan_opt_kind_p(exp_k))) { tail(exp_k) } else { exp_k });
    if al_truthy(&(xan_tuple_kind_p(inner_ek))) {
        let m = xan_proper_list_len(tail(inner_ek));
        if (!(alen == m)) {
            cons(
                None,
                concat("Tuple arity mismatch: expected ", m.to_string(), " elements, got ", alen.to_string())
            )
        } else {
            xan_let_ok(
                (ar(xan_vc_eval_args_typed(args, tail(inner_ek), env, st, genv)))(),
                xan_vc_eval_vec_ctor_brs(ar, sym("tuple"), inner_ek, None)
            )
        }
    } else if (pairp(inner_ek) && al_eq(head(inner_ek), sym("vec"))) {
        if al_truthy(&(xan_t18_ref_container_kind_p(inner_ek))) {
            xan_t18_eval_vec_ctor_ref(args, env, st, genv, inner_ek)
        } else {
            xan_let_ok(
                (ar(xan_vc_eval_args_typed(args, xan_repeat_kind(alen, tail(inner_ek), None), env, st, genv)))(),
                xan_vc_eval_vec_ctor_brs(ar, sym("pvec-typed"), inner_ek, None)
            )
        }
    } else if (al_eq(inner_ek, sym("vec")) || (alen == 0)) {
        xan_let_ok(
            (ar(xan_vc_eval_args(args, env, st, genv)))(),
            xan_vc_eval_vec_ctor_brs(ar, sym("raw-vec"), sym("vec"), None)
        )
    } else {
        xan_let_ok(
            (ar(xan_vc_eval_args(args, env, st, genv)))(),
            xan_vc_eval_vec_ctor_brs(ar, sym("infer"), None, None)
        )
    }
}

/// Peel any synthetic narrowing wrapper (opt-unwrap / union-narrow) to obtain the underlying symbolic root term ID.
pub fn xan_vc_narrow_root_vid(vid: Val, terms: Val) -> Val {
    if (!terms.contains_key(vid)) {
        vid
    } else {
        let d = terms.get(vid);
        if (al_eq(al_at(d, 0), sym("app")) &&
            (al_eq(al_at(d, 1), sym("opt-unwrap")) ||
                (pairp(al_at(d, 1)) && al_eq(head(al_at(d, 1)), sym("union-narrow")))) &&
            pairp(al_at(d, 2))) {
            head(al_at(d, 2))
        } else {
            vid
        }
    }
}

/// Narrow a union or nullable (? T) variable binding under predicate op with branch polarity across (env . state) pairs.
pub fn xan_vc_narrow_var_pred_in_ests(sym_2: Val, op: Val, polarity: Val, ests: Val, acc: Val) -> Val {
    if ests.is_none() {
        reverse(acc)
    } else {
        let es = head(ests);
        let env1 = head(es);
        let st1 = tail(es);
        if (!env1.contains_key(sym_2)) {
            xan_vc_narrow_var_pred_in_ests(sym_2, op, polarity, tail(ests), cons(es, acc))
        } else {
            let bk = env1.get(sym_2);
            let vid = head(bk);
            let k = tail(bk);
            let was_utd = xan_utd_p(k);
            let base_k = xan_strip_utd(k);
            if (!(al_truthy(&(xan_opt_kind_p(base_k))) || al_truthy(&(xan_union_kind_p(base_k))))) {
                xan_vc_narrow_var_pred_in_ests(sym_2, op, polarity, tail(ests), cons(es, acc))
            } else {
                let new_k = xan_narrow_kind_by_pred(op, polarity, base_k);
                if (new_k.is_none() || (new_k == base_k)) {
                    xan_vc_narrow_var_pred_in_ests(sym_2, op, polarity, tail(ests), cons(es, acc))
                } else {
                    let eff_utd = (if al_truthy(&(was_utd)) { was_utd } else { xan_bool_or_opt_bool_p(new_k) });
                    let nk = (if al_truthy(&(eff_utd)) { xan_utd_kind(new_k) } else { new_k });
                    let root_vid = xan_vc_narrow_root_vid(vid, al_at(st1, 1));
                    let uid_pair = if al_eq(new_k, sym("null")) {
                        cons(vid, st1)
                    } else {
                        xan_st_app(
                            st1,
                            concat("union-narrow:", new_k.to_string()),
                            cons(sym("union-narrow"), new_k),
                            vec![root_vid],
                            new_k
                        )
                    };
                    let uid = head(uid_pair);
                    let s2 = tail(uid_pair);
                    let s3 = (if ((!al_truthy(&(eff_utd))) && al_eq(new_k, sym("int"))) { xan_st_assume_range(s2, uid, xan_fx_min(), xan_fx_max()) } else { (if ((!al_truthy(&(eff_utd))) && al_truthy(&(xan_tuple_kind_p(new_k)))) { xan_st_assume_tuple_len(s2, uid, new_k) } else { (if ((!al_truthy(&(eff_utd))) &&
                        al_truthy(&(xan_list_kind_p(new_k))) &&
                        ((al_eq(op, sym("pairp")) && al_truthy(&(polarity))) ||
                            (al_eq(op, sym("null")) && (!al_truthy(&(polarity)))))) { {
                        let lr = xan_st_vlen(s2, uid);
                        xan_st_add_le(tail(lr), xan_lin_add(xan_lin_var_c(head(lr), -1), xan_lin_const(1)))
                    } } else { (if ((!al_truthy(&(eff_utd))) &&
                        al_truthy(&(xan_list_kind_p(new_k))) &&
                        al_eq(op, sym("null")) &&
                        al_truthy(&(polarity))) { {
                        let lr = xan_st_vlen(s2, uid);
                        xan_st_add_eq_int(tail(lr), xan_lin_var(head(lr)))
                    } } else { s2 }) }) }) });
                    xan_vc_narrow_var_pred_in_ests(sym_2, op, polarity, tail(ests), cons(cons(map_put(env1, sym_2, cons(uid, nk)), s3), acc))
                }
            }
        }
    }
}

/// Narrow one `(env . state)` pair under `(fixnump x)`. In the TRUE branch an `int`, `num` or
/// untyped receiver becomes the bounded `i64` kind, carrying the tagged-fixnum range and (when the
/// receiver was already an exact integer) an equality with the value it narrows. The FALSE branch is
/// returned untouched: `(not (fixnump x))` proves nothing about a value that need not be an integer.
pub fn xan_vc_narrow_fixnum_in_ests(sym_2: Val, polarity: Val, ests: Val, acc: Val) -> Val {
    if ests.is_none() {
        reverse(acc)
    } else {
        let es = head(ests);
        let env1 = head(es);
        let st1 = tail(es);
        if ((!al_truthy(&(polarity))) || (!env1.contains_key(sym_2))) {
            xan_vc_narrow_fixnum_in_ests(sym_2, polarity, tail(ests), cons(es, acc))
        } else {
            let bk = env1.get(sym_2);
            let vid = head(bk);
            let k = tail(bk);
            let new_k = xan_fixnump_true_kind(k);
            if new_k.is_none() {
                xan_vc_narrow_fixnum_in_ests(sym_2, polarity, tail(ests), cons(es, acc))
            } else {
                let root_vid = xan_vc_narrow_root_vid(vid, al_at(st1, 1));
                let ur = xan_st_app(st1, "fixnum-narrow", cons(sym("fixnum-narrow"), new_k), vec![root_vid], new_k);
                let uid = head(ur);
                let s2 = xan_st_assume_range(tail(ur), uid, xan_fx_min(), xan_fx_max());
                let s3 = if al_truthy(&(xan_fixnump_int_src_p(k))) {
                    xan_st_add_eq_int(s2, xan_lin_add(xan_lin_var(uid), xan_lin_var_c(vid, -1)))
                } else {
                    s2
                };
                xan_vc_narrow_fixnum_in_ests(sym_2, polarity, tail(ests), cons(cons(map_put(env1, sym_2, cons(uid, new_k)), s3), acc))
            }
        }
    }
}

/// Fold flow-sensitive narrowing over conjuncts of (and c1 c2 ...).
pub fn xan_vc_narrow_nonnull_and(cs: Val, ests: Val) -> Val {
    if cs.is_none() {
        ests
    } else {
        xan_vc_narrow_nonnull_and(tail(cs), xan_vc_narrow_nonnull_ests(head(cs), true, ests))
    }
}

/// Fold flow-sensitive narrowing over falsy disjuncts of (or c1 c2 ...).
pub fn xan_vc_narrow_nonnull_or_false(cs: Val, ests: Val) -> Val {
    if cs.is_none() {
        ests
    } else {
        xan_vc_narrow_nonnull_or_false(tail(cs), xan_vc_narrow_nonnull_ests(head(cs), None, ests))
    }
}

/// Narrow union (or ...) and nullable (? T) variables in (env . state) pairs under discriminating predicates and boolean connectives.
pub fn xan_vc_narrow_nonnull_ests(cond_e: Val, polarity: Val, ests: Val) -> Val {
    if (ests.is_none() ||
        (!pairp(cond_e)) ||
        (!al_truthy(&(xan_proper_list_p(cond_e)))) ||
        (!symbolp(head(cond_e)))) {
        ests
    } else {
        let hd = head(cond_e);
        let args = tail(cond_e);
        let n = xan_proper_list_len(args);
        let env0 = head(head(ests));
        if (al_eq(hd, sym("not")) && (n == 1) && (!env0.contains_key(sym("not")))) {
            xan_vc_narrow_nonnull_ests(head(args), (!al_truthy(&(polarity))), ests)
        } else if (al_eq(hd, sym("and")) && al_truthy(&(polarity)) && (!env0.contains_key(sym("and")))) {
            xan_vc_narrow_nonnull_and(args, ests)
        } else if (al_eq(hd, sym("or")) && (!al_truthy(&(polarity))) && (!env0.contains_key(sym("or")))) {
            xan_vc_narrow_nonnull_or_false(args, ests)
        } else if (al_truthy(&(xan_narrow_pred_op_p(hd))) &&
            (n == 1) &&
            symbolp(head(args)) &&
            (!env0.contains_key(hd))) {
            if al_eq(hd, sym("fixnump")) {
                xan_vc_narrow_fixnum_in_ests(head(args), polarity, ests, None)
            } else {
                xan_vc_narrow_var_pred_in_ests(head(args), hd, polarity, ests, None)
            }
        } else if ((al_eq(hd, sym("eq")) || al_eq(hd, sym("equal"))) && (n == 2) && (!env0.contains_key(hd))) {
            xan_t12_narrow_sym_eq_ests(head(args), head(tail(args)), polarity, ests, None)
        } else {
            ests
        }
    }
}

/// Return true if any kind in a list is a multi-value (values ...) kind (nested values are forbidden).
pub fn xan_vc_has_values_kind_p(ks: Val) -> Val {
    if ks.is_none() {
        None
    } else if al_truthy(&(xan_values_kind_p(head(ks)))) {
        true
    } else {
        xan_vc_has_values_kind_p(tail(ks))
    }
}

/// Ensure every branch produced by a 1-arg (values e) wrapper is a single value (never forwarding multi-value (values ...)).
pub fn xan_vc_check_single_value_brs(brs: Val) -> Val {
    if brs.is_none() {
        cons(true, None)
    } else if al_truthy(&(xan_values_kind_p(al_at(head(brs), 1)))) {
        cons(None, "Nested multi-value (values ...) cannot be wrapped inside 1-arg (values ...)")
    } else {
        xan_vc_check_single_value_brs(tail(brs))
    }
}

/// Pack evaluated multi-arg (values e1 ... eN) branches into symbolic (app 'values aids (values k1 ... kN)) terms.
pub fn xan_vc_eval_values_brs(brs: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let aids = al_at(b, 0);
        let aks = al_at(b, 1);
        let st = al_at(b, 2);
        if al_truthy(&(xan_vc_has_values_kind_p(aks))) {
            cons(None, "Nested (values ...) is not allowed inside (values ...)")
        } else {
            let vk = cons(sym("values"), aks);
            let ar = xan_st_app(st, "values", sym("values"), aids, vk);
            xan_vc_eval_values_brs(tail(brs), cons(vec![head(ar), vk, tail(ar)], acc))
        }
    }
}

/// Resolve typed bind/mv-let binder specs into expected kinds (nil for bare binders), rejecting unique '!' and future.
pub fn xan_vc_resolve_bind_specs(pspecs: Val, genv: Val, ctx: Val, acc: Val) -> Val {
    if pspecs.is_none() {
        cons(true, reverse(acc))
    } else {
        let sp = head(pspecs);
        if (!(al_truthy(&(al_at(sp, 1))))) {
            xan_vc_resolve_bind_specs(tail(pspecs), genv, ctx, cons(None, acc))
        } else {
            xan_let_ok(
                (rk(
                    xan_vc_resolve_local_kind(
                        al_at(sp, 2),
                        genv,
                        None,
                        concat(ctx, " binder '", (al_at(sp, 0)).to_string(), "'")
                    )
                ))(),
                if al_truthy(&(xan_type_is_unique_p(head(rk)))) {
                    cons(
                        None,
                        concat("Unique '!' type is forbidden in ", ctx, " binder '", (al_at(sp, 0)).to_string(), "'")
                    )
                } else {
                    xan_vc_resolve_bind_specs(tail(pspecs), genv, ctx, cons(tail(rk), acc))
                }
            )
        }
    }
}

/// Return true if every entry in a binder-kind list carries an explicit resolved kind.
pub fn xan_vc_all_nonnull_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if head(xs).is_none() {
        None
    } else {
        xan_vc_all_nonnull_p(tail(xs))
    }
}

/// Project opaque multi-value return slots into deterministic (val-slot i) symbolic terms, preserving utd/bool/opt-bool.
/// Inside a contract (mode 'off) the producing call never runs, so no slot inherits the callee's verified fix61/tuple
/// facts: each slot is an unvalidated term (an actual bind of the same call in a body hash-conses to that term and adds
/// its facts there).
pub fn xan_vc_project_val_slots(vid: Val, slot_ks: Val, idx: Val, st: Val, ids_acc: Val, ks_acc: Val) -> Val {
    if slot_ks.is_none() {
        vec![reverse(ids_acc), reverse(ks_acc), st]
    } else {
        let sk = head(slot_ks);
        let base_sk = xan_strip_utd(sk);
        let in_contract = al_eq(xan_st_mode(st), sym("off"));
        let bk = (if al_truthy(&(xan_utd_p(sk))) { sk } else { (if al_truthy(&(in_contract)) { xan_utd_kind(base_sk) } else { (if al_truthy(&(xan_bool_or_opt_bool_p(sk))) { xan_utd_kind(sk) } else { sk }) }) });
        let ar = xan_st_app(st, concat("val-slot:", idx.to_string()), cons(sym("val-slot"), idx), vec![vid], base_sk);
        let sid = head(ar);
        let s1 = tail(ar);
        let s2 = (if al_truthy(&(in_contract)) { s1 } else { (if al_eq(bk, sym("int")) { xan_st_assume_range(s1, sid, xan_fx_min(), xan_fx_max()) } else { (if al_truthy(&(xan_tuple_kind_p(bk))) { xan_st_assume_tuple_len(s1, sid, bk) } else { s1 }) }) });
        xan_vc_project_val_slots(vid, tail(slot_ks), al_wrap((idx + 1)), s2, cons(sid, ids_acc), cons(bk, ks_acc))
    }
}

/// Bind extracted multi-value slot terms into env while checking explicit binder type annotations and fix61 bounds.
pub fn xan_vc_bind_one_slot_list(names: Val, bks: Val, slot_ids: Val, slot_ks: Val, env: Val, st: Val, ctx: Val) -> Val {
    if (names.is_none() && slot_ids.is_none()) {
        cons(true, cons(env, st))
    } else if (names.is_none() || slot_ids.is_none()) {
        cons(None, concat("Arity mismatch in ", ctx))
    } else {
        let nm = head(names);
        let bk = head(bks);
        let sid = head(slot_ids);
        let sk = head(slot_ks);
        if bk.is_none() {
            xan_vc_bind_one_slot_list(tail(names), tail(bks), tail(slot_ids), tail(slot_ks), map_put(env, nm, cons(sid, sk)), st, ctx)
        } else if (!(al_truthy(&(xan_kind_guard_compat_p(sk, bk, true))))) {
            cons(
                None,
                concat("Type mismatch in ", ctx, " for binder '", nm.to_string(), "': expected ", bk.to_string(), ", got ", sk.to_string())
            )
        } else {
            xan_let_ok(
                (s1(
                    if (al_eq(sk, sym("int")) &&
                            (al_eq(bk, sym("int")) || al_truthy(&(xan_kind_opt_or_union_has_int_p(bk))))) {
                        xan_vc_prove_range(st, sid, xan_fx_min(), xan_fx_max(), concat(ctx, " i64 binder fix61"))
                    } else {
                        cons(true, st)
                    }
                ))(),
                {
                    let bound_k = (if (al_eq(bk, sym("exint")) || al_eq(bk, sym("num"))) { (if al_truthy(&(xan_utd_p(sk))) { cons(sym("utd"), bk) } else { bk }) } else { (if al_truthy(&(xan_utd_p(sk))) { sk } else { (if (al_truthy(&(xan_opt_kind_p(bk))) || al_truthy(&(xan_union_kind_p(bk)))) { bk } else { (if al_eq(bk, sym("bool")) { (if al_eq(sk, sym("null")) { sym("bool") } else { sk }) } else { sk }) }) }) });
                    xan_vc_bind_one_slot_list(tail(names), tail(bks), tail(slot_ids), tail(slot_ks), map_put(env, nm, cons(sid, bound_k)), s1, ctx)
                }
            )
        }
    }
}

/// Convert direct (values ...) producer arg branches into bound (env . state) pairs for bind/mv-let.
pub fn xan_vc_bind_from_arg_brs(names: Val, bks: Val, abrs: Val, env: Val, ctx: Val, acc: Val) -> Val {
    if abrs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(abrs);
        xan_let_ok(
            (es(xan_vc_bind_one_slot_list(names, bks, al_at(b, 0), al_at(b, 1), env, al_at(b, 2), ctx)))(),
            xan_vc_bind_from_arg_brs(names, bks, tail(abrs), env, ctx, cons(es, acc))
        )
    }
}

/// Convert general producer evaluation branches into bound (env . state) pairs for bind/mv-let.
pub fn xan_vc_bind_from_prod_brs(names: Val, bks: Val, pbrs: Val, env: Val, ctx: Val, acc: Val) -> Val {
    if pbrs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(pbrs);
        let pid = al_at(b, 0);
        let pk = al_at(b, 1);
        let st = al_at(b, 2);
        let pd = (al_at(st, 1)).get(pid);
        let pv = (if (al_eq(al_at(pd, 0), sym("app")) &&
            al_eq(al_at(pd, 1), sym("values")) &&
            al_truthy(&(xan_values_kind_p(pk)))) { vec![al_at(pd, 2), tail(pk), st] } else { (if al_truthy(&(xan_values_kind_p(pk))) { xan_vc_project_val_slots(pid, tail(pk), 0, st, None, None) } else { vec![vec![pid], vec![pk], st] }) });
        xan_let_ok(
            (es(xan_vc_bind_one_slot_list(names, bks, al_at(pv, 0), al_at(pv, 1), env, al_at(pv, 2), ctx)))(),
            xan_vc_bind_from_prod_brs(names, bks, tail(pbrs), env, ctx, cons(es, acc))
        )
    }
}

/// Symbolically evaluate (bind specs prod body...) and (mv-let specs prod body...) with full (values ...) propagation.
pub fn xan_vc_eval_bind(hd: Val, args: Val, env: Val, st: Val, genv: Val, exp_k: Val) -> Val {
    if (xan_proper_list_len(args) < 3) {
        xan_err_cat("Malformed ", hd.to_string())
    } else {
        let ctx = hd.to_string();
        let raw_specs = nth(0, args);
        let prod = nth(1, args);
        let body = tail(tail(args));
        xan_let_ok(
            (bv(xan_parse_bind_specs(raw_specs, ctx)))(bks(xan_vc_resolve_bind_specs(al_at(bv, 1), genv, ctx, None))),
            {
                let names = al_at(bv, 0);
                let nb = xan_proper_list_len(names);
                if (pairp(prod) && al_truthy(&(xan_proper_list_p(prod))) && al_eq(head(prod), sym("values"))) {
                    if (!(xan_proper_list_len(tail(prod)) == nb)) {
                        cons(
                            None,
                            concat("Arity mismatch in ", ctx, ": expected ", nb.to_string(), " value(s), got ", xan_proper_list_len(tail(prod)).to_string())
                        )
                    } else {
                        xan_let_ok(
                            (abrs(xan_vc_eval_args_typed(tail(prod), bks, env, st, genv)))(ests(xan_vc_bind_from_arg_brs(names, bks, abrs, env, ctx, None))),
                            xan_vc_eval_over_ests(body, ests, genv, exp_k, None)
                        )
                    }
                } else {
                    let prod_ek = if al_truthy(&(xan_vc_all_nonnull_p(bks))) {
                        (if (nb == 1) { head(bks) } else { cons(sym("values"), bks) })
                    } else {
                        None
                    };
                    xan_let_ok(
                        (pbrs(xan_vc_eval(prod, env, st, genv, prod_ek)))(ests(xan_vc_bind_from_prod_brs(names, bks, pbrs, env, ctx, None))),
                        xan_vc_eval_over_ests(body, ests, genv, exp_k, None)
                    )
                }
            }
        )
    }
}

/// Resolve mixed bare/typed lambda parameter specs against optional expected fn parameter kinds, rejecting unique '!'.
/// Returns `(cons t (cons fn-pkinds env-pkinds))`: unannotated params emit zero AOT entry guard, so `env-pkinds` binds them as unvalidated (`utd`).
pub fn xan_vc_resolve_lambda_params(pspecs: Val, exp_pks: Val, genv: Val, fn_acc: Val, env_acc: Val) -> Val {
    if pspecs.is_none() {
        cons(true, cons(reverse(fn_acc), reverse(env_acc)))
    } else {
        let sp = head(pspecs);
        let epk = (if pairp(exp_pks) { head(exp_pks) } else { None });
        let next_epks = (if pairp(exp_pks) { tail(exp_pks) } else { None });
        if al_truthy(&(al_at(sp, 1))) {
            xan_let_ok(
                (rk(
                    xan_vc_resolve_local_kind(
                        al_at(sp, 2),
                        genv,
                        None,
                        concat("lambda parameter '", (al_at(sp, 0)).to_string(), "'")
                    )
                ))(),
                if al_truthy(&(xan_type_is_unique_p(head(rk)))) {
                    cons(
                        None,
                        concat("Unique '!' type is forbidden in lambda parameter '", (al_at(sp, 0)).to_string(), "'")
                    )
                } else {
                    xan_vc_resolve_lambda_params(tail(pspecs), next_epks, genv, cons(tail(rk), fn_acc), cons(tail(rk), env_acc))
                }
            )
        } else {
            let fk = (if epk.is_none() { sym("any") } else { epk });
            let ek = (if epk.is_none() { sym("any") } else { xan_utd_kind(epk) });
            xan_vc_resolve_lambda_params(tail(pspecs), next_epks, genv, cons(fk, fn_acc), cons(ek, env_acc))
        }
    }
}

/// Return per-parameter runtime-guard booleans for lambda specs (t only for explicitly annotated ((x T)) params).
pub fn xan_vc_lambda_param_guards(pspecs: Val, acc: Val) -> Val {
    if pspecs.is_none() {
        reverse(acc)
    } else {
        xan_vc_lambda_param_guards(tail(pspecs), cons((!((al_at(head(pspecs), 1)).is_none())), acc))
    }
}

/// Validate one exit branch against an expected return kind (handling 1-arg/multi-arg values, (? i64), utd, and fix61).
/// `guarded-ret-p` is true only when AOT emits a runtime return guard (`def` non-`values` return or `lambda` with explicit
/// `-> RetType`); without it an unvalidated (utd) result is rejected instead of being promoted.
/// True when `body` is a synthesized erased bool-newtype identity helper `((__xan_nt_bool_id x))`.
// local
fn xan_vc_bool_nt_id_body_p(body: Val) -> bool {
    (
        pairp(body) &&
        (
            tail(body).is_none() &&
            (pairp(head(body)) && al_eq(head(head(body)), sym("__xan_nt_bool_id")))
        )
    )
}

/// Check return-value compatibility, runtime return-guard trap events, and fix61 bounds against `ret-k`.
pub fn xan_vc_check_ret_value_ex(rid: Val, rk: Val, ret_k: Val, guarded_ret_p: Val, allow_bool_id: Val, st: Val, nm: Val) -> Val {
    let eff_ret = xan_unwrap_single_val(ret_k);
    let eff_rk = xan_unwrap_single_val(rk);
    if (guarded_ret_p.is_none() &&
        (al_truthy(&(xan_utd_p(eff_rk))) ||
            (al_truthy(&(xan_values_kind_p(eff_rk))) && al_truthy(&(xan_any_utd_p(tail(eff_rk))))))) {
        cons(
            None,
            concat("Unvalidated value cannot be returned across unguarded return in ", nm, ": ", rk.to_string())
        )
    } else if (!(al_truthy(&(xan_kind_guard_compat_p(
        eff_rk,
        eff_ret,
        (if al_truthy(&(allow_bool_id)) { xan_bool_or_opt_bool_p(eff_ret) } else { None })
    ))))) {
        cons(
            None,
            concat("Return type mismatch in ", nm, ": expected ", ret_k.to_string(), ", got ", rk.to_string())
        )
    } else if (al_truthy(&(xan_values_kind_p(eff_ret))) && al_truthy(&(xan_values_kind_p(eff_rk)))) {
        let rd = (al_at(st, 1)).get(rid);
        if (al_eq(al_at(rd, 0), sym("app")) && al_eq(al_at(rd, 1), sym("values"))) {
            xan_vc_check_values_ret_ranges(al_at(rd, 2), tail(eff_rk), tail(eff_ret), guarded_ret_p, st, nm)
        } else if (guarded_ret_p.is_none() && al_truthy(&(xan_any_utd_p(tail(eff_rk))))) {
            cons(None, concat("Unvalidated value cannot be returned in unguarded (values ...) in ", nm))
        } else if al_truthy(&(guarded_ret_p)) {
            let pv = xan_vc_project_val_slots(rid, tail(eff_rk), 0, st, None, None);
            xan_vc_check_values_ret_ranges(al_at(pv, 0), al_at(pv, 1), tail(eff_ret), guarded_ret_p, al_at(pv, 2), nm)
        } else {
            cons(true, st)
        }
    } else if al_truthy(&(xan_kind_opt_or_union_has_int_p(eff_ret))) {
        if al_eq(eff_rk, sym("int")) {
            xan_vc_prove_range(
                st,
                rid,
                xan_fx_min(),
                xan_fx_max(),
                concat("return ", eff_ret.to_string(), " fix61 in ", nm)
            )
        } else if al_truthy(&(xan_utd_p(eff_rk))) {
            cons(None, concat("Unvalidated value cannot be returned as ", eff_ret.to_string(), " in ", nm))
        } else {
            cons(true, st)
        }
    } else if (guarded_ret_p.is_none() &&
        al_truthy(&(xan_utd_p(eff_rk))) &&
        (!al_truthy(&(xan_bool_or_opt_bool_p(eff_ret))))) {
        cons(None, concat("Unvalidated value cannot be returned without runtime return guard in ", nm))
    } else if (!(al_eq(eff_ret, sym("int")))) {
        if (al_truthy(&(guarded_ret_p)) &&
            al_truthy(&(xan_utd_p(eff_rk))) &&
            (!al_truthy(&(xan_bool_or_opt_bool_p(eff_ret))))) {
            xan_st_event(st, xan_ev_guard_kind(eff_ret), vec![rid])
        } else {
            cons(true, st)
        }
    } else if al_truthy(&(xan_utd_p(eff_rk))) {
        if al_truthy(&(guarded_ret_p)) {
            xan_let_ok(
                (se(xan_st_event(st, sym("fix"), vec![rid])))(),
                cons(true, xan_st_assume_range(se, rid, xan_fx_min(), xan_fx_max()))
            )
        } else {
            cons(None, concat("Unvalidated value cannot be returned across unguarded i64 return in ", nm))
        }
    } else {
        xan_vc_prove_range(st, rid, xan_fx_min(), xan_fx_max(), concat("return i64 fix61 in ", nm))
    }
}

/// Wrapper preserving the 6-argument `xan-vc-check-ret-value` signature with `allow-bool-id = nil`.
pub fn xan_vc_check_ret_value(rid: Val, rk: Val, ret_k: Val, guarded_ret_p: Val, st: Val, nm: Val) -> Val {
    xan_vc_check_ret_value_ex(rid, rk, ret_k, guarded_ret_p, None, st, nm)
}

/// Verify all exit branches of a lambda body against an explicit or inferred return kind, utd soundness, and fix61 bounds.
pub fn xan_vc_check_lambda_brs(brs: Val, ret_k: Val, has_ret: Val, inf_k: Val, vc_acc: Val, cert_acc: Val) -> Val {
    if brs.is_none() {
        if inf_k.is_none() {
            cons(None, "Lambda body produced no reachable branches")
        } else {
            cons(true, vec![inf_k, vc_acc, cert_acc])
        }
    } else {
        let b = head(brs);
        let rid = al_at(b, 0);
        let rk = al_at(b, 1);
        let st = al_at(b, 2);
        if (!ret_k.is_none()) {
            xan_let_ok(
                (st_r(xan_vc_check_ret_value(rid, rk, ret_k, has_ret, st, "lambda")))(),
                xan_vc_check_lambda_brs(tail(brs), ret_k, has_ret, ret_k, al_wrap((vc_acc + al_at(st_r, 6))), al_wrap((cert_acc + al_at(st_r, 7))))
            )
        } else {
            let eff_rk = xan_unwrap_single_val(rk);
            if (al_truthy(&(xan_utd_p(eff_rk))) ||
                (al_truthy(&(xan_values_kind_p(eff_rk))) && al_truthy(&(xan_any_utd_p(tail(eff_rk)))))) {
                cons(None, concat("Unvalidated value cannot be returned from unannotated lambda: ", rk.to_string()))
            } else {
                let next_k = (if inf_k.is_none() { eff_rk } else { (if al_truthy(&(xan_kind_compat_p(eff_rk, inf_k))) { inf_k } else { (if al_truthy(&(xan_kind_compat_p(inf_k, eff_rk))) { eff_rk } else { None }) }) });
                if (next_k.is_none() || al_truthy(&(xan_kind_has_any_p(next_k)))) {
                    cons(
                        None,
                        concat("Lambda branches have incompatible or unmodeled return types: ", inf_k.to_string(), " vs ", rk.to_string())
                    )
                } else {
                    xan_let_ok(
                        (st_r(xan_vc_check_ret_value(rid, eff_rk, next_k, None, st, "lambda")))(),
                        xan_vc_check_lambda_brs(tail(brs), None, None, next_k, al_wrap((vc_acc + al_at(st_r, 6))), al_wrap((cert_acc + al_at(st_r, 7))))
                    )
                }
            }
        }
    }
}

/// Symbolically verify (lambda params [-> RetType] body...) and return a pure fn-typed term without leaking inner hyps.
pub fn xan_vc_eval_lambda(expr: Val, env: Val, st: Val, genv: Val, exp_k: Val) -> Val {
    xan_let_ok(
        (lv(xan_split_lambda(expr, "verified function")))(),
        if al_truthy(&(al_at(lv, 6))) {
            cons(
                None,
                "Verification error: variadic &rest lambda is not modeled in verified pure code (fails closed)"
            )
        } else {
            {
                let pnames = al_at(lv, 0);
                let pspecs = al_at(lv, 1);
                let has_ret = al_at(lv, 3);
                let raw_ret = al_at(lv, 4);
                let body = al_at(lv, 5);
                let np = xan_proper_list_len(pnames);
                let pguards = xan_vc_lambda_param_guards(pspecs, None);
                let inner_ek = (if al_truthy(&(xan_opt_kind_p(exp_k))) { tail(exp_k) } else { exp_k });
                let ek_body = (if (pairp(inner_ek) && al_eq(head(inner_ek), sym("fn"))) { tail(inner_ek) } else { (if (pairp(inner_ek) && al_eq(head(inner_ek), sym("fn-eff"))) { tail(tail(inner_ek)) } else { None }) });
                let exp_pks = if (pairp(ek_body) && (xan_proper_list_len(head(ek_body)) == np)) {
                    head(ek_body)
                } else {
                    None
                };
                let exp_rk = (if pairp(ek_body) { tail(ek_body) } else { None });
                xan_let_ok(
                    (pk_pair(xan_vc_resolve_lambda_params(pspecs, exp_pks, genv, None, None)))(
                        ret_k(
                            if al_truthy(&(has_ret)) {
                                xan_let_ok(
                                    (rk(xan_vc_resolve_local_kind(raw_ret, genv, true, "lambda return type")))(),
                                    if al_truthy(&(xan_type_is_unique_p(head(rk)))) {
                                        cons(None, concat("Unique '!' type is forbidden in lambda return type: ", head(rk).to_string()))
                                    } else {
                                        cons(true, tail(rk))
                                    }
                                )
                            } else {
                                cons(true, exp_rk)
                            }
                        )
                    ),
                    {
                        let pkinds = head(pk_pair);
                        let env_pkinds = tail(pk_pair);
                        let base_vc = al_at(st, 6);
                        let base_cert = al_at(st, 7);
                        let st_in = xan_st_with_evs(xan_st_with_counts(st, 0, 0), None, None);
                        let pv = xan_vc_alloc_params_g(pnames, env_pkinds, pguards, 0, st_in, env, None, None, true);
                        let st1 = al_at(pv, 0);
                        let lam_env = al_at(pv, 1);
                        let g_lam = xan_ge_for_lambda(genv);
                        xan_let_ok(
                            (brs(xan_vc_eval_progn(body, lam_env, st1, g_lam, ret_k)))(chk(xan_vc_check_lambda_brs(brs, ret_k, has_ret, None, 0, 0))),
                            {
                                let final_rk = al_at(chk, 0);
                                let fn_k = cons(sym("fn"), cons(pkinds, final_rk));
                                let st_cnt = xan_st_with_counts(st, al_wrap((base_vc + al_at(chk, 1))), al_wrap((base_cert + al_at(chk, 2))));
                                let lam_desc = vec![pnames, pkinds, pguards, has_ret, final_rk, body, env];
                                let ar = xan_st_alloc_fresh(st_cnt, vec![sym("var"), "__lambda", xan_t12_term_kind_view(fn_k), lam_desc]);
                                cons(true, vec![vec![head(ar), fn_k, tail(ar)]])
                            }
                        )
                    }
                )
            }
        }
    )
}

/// Partition symbolic `or` operand branches into truthy short-circuit results and falsy continuation states.
pub fn xan_vc_eval_or_split_brs(brs: Val, tbr_acc: Val, fst_acc: Val) -> Val {
    if brs.is_none() {
        cons(true, cons(reverse(tbr_acc), reverse(fst_acc)))
    } else {
        let b = head(brs);
        let vid = al_at(b, 0);
        let k = al_at(b, 1);
        let s1 = al_at(b, 2);
        if (!al_truthy(&(xan_boolish_kind_p(k)))) {
            xan_err_cat("Expected bool operand in value-position 'or', got ", k.to_string())
        } else {
            xan_let_ok(
                (t_pr(xan_vc_prune_states(vec![xan_st_add_tne(s1, vid, xan_st_false_id())], None)))(f_pr(xan_vc_prune_states(vec![xan_st_add_teq(s1, vid, xan_st_false_id())], None))),
                {
                    let tbrs = xan_vc_sts_to_brs(t_pr, vid, k, None);
                    xan_vc_eval_or_split_brs(tail(brs), xan_rev_append(tbrs, tbr_acc), xan_rev_append(f_pr, fst_acc))
                }
            )
        }
    }
}

/// Evaluate remaining value-position `or` operands across every narrowed falsy (env . state) pair.
pub fn xan_vc_eval_or_on_ests(args: Val, ests: Val, genv: Val, exp_k: Val, acc: Val) -> Val {
    if ests.is_none() {
        cons(true, reverse(acc))
    } else {
        let es = head(ests);
        xan_let_ok(
            (r(xan_vc_eval_or(args, head(es), tail(es), genv, exp_k)))(),
            xan_vc_eval_or_on_ests(args, tail(ests), genv, exp_k, xan_rev_append(r, acc))
        )
    }
}

/// Symbolically evaluate short-circuiting value-position `(or ...)` without duplicating operand effects or capturing temps.
pub fn xan_vc_eval_or(args: Val, env: Val, st: Val, genv: Val, exp_k: Val) -> Val {
    if args.is_none() {
        cons(true, vec![vec![xan_st_false_id(), sym("bool"), st]])
    } else if tail(args).is_none() {
        xan_vc_eval(head(args), env, st, genv, exp_k)
    } else {
        xan_let_ok(
            (er(xan_vc_eval(head(args), env, st, genv, None)))(
                sp(xan_vc_eval_or_split_brs(er, None, None)),
                fbrs(xan_vc_eval_or_on_ests(tail(args), xan_vc_narrow_nonnull_ests(head(args), None, xan_vc_tag_env(env, tail(sp), None)), genv, exp_k, None))
            ),
            cons(true, xan_append_fast(head(sp), fbrs))
        )
    }
}

/// Evaluate remaining value-position `and` operands across every narrowed truthy (env . state) pair.
pub fn xan_vc_eval_and_on_ests(args: Val, ests: Val, genv: Val, exp_k: Val, acc: Val) -> Val {
    if ests.is_none() {
        cons(true, reverse(acc))
    } else {
        let es = head(ests);
        xan_let_ok(
            (r(xan_vc_eval_and(args, head(es), tail(es), genv, exp_k)))(),
            xan_vc_eval_and_on_ests(args, tail(ests), genv, exp_k, xan_rev_append(r, acc))
        )
    }
}

/// Symbolically evaluate short-circuiting value-position `(and ...)` returning the final operand or false on short-circuit.
pub fn xan_vc_eval_and(args: Val, env: Val, st: Val, genv: Val, exp_k: Val) -> Val {
    if args.is_none() {
        cons(true, vec![vec![xan_st_true_id(), sym("bool"), st]])
    } else if tail(args).is_none() {
        xan_vc_eval(head(args), env, st, genv, exp_k)
    } else {
        xan_let_ok(
            (cr(xan_vc_eval_cond(head(args), env, st, genv)))(
                tbrs(xan_vc_eval_and_on_ests(tail(args), xan_vc_narrow_nonnull_ests(head(args), true, xan_vc_tag_env(env, head(cr), None)), genv, exp_k, None)),
                fbrs(xan_vc_eval_on_sts(None, env, tail(cr), genv, exp_k, None))
            ),
            cons(true, xan_append_fast(tbrs, fbrs))
        )
    }
}

/// Main Symbolic Expression Evaluator -> (cons t (list (vec val-id kind st))) | (cons nil err)
pub fn xan_vc_eval(expr: Val, env: Val, st: Val, genv: Val, exp_k: Val) -> Val {
    if numberp(expr) {
        let cr = xan_st_int_const(st, expr);
        cons(true, vec![vec![head(cr), sym("int"), tail(cr)]])
    } else if al_eq(expr, true) {
        cons(true, vec![vec![xan_st_true_id(), sym("bool"), st]])
    } else if expr.is_none() {
        if ((!exp_k.is_none()) && al_truthy(&(xan_list_kind_p(exp_k)))) {
            let ar = xan_st_lit(st, None, exp_k);
            let lr = xan_st_vlen(tail(ar), head(ar));
            let s2 = xan_st_add_eq_int(tail(lr), xan_lin_var(head(lr)));
            cons(true, vec![vec![head(ar), exp_k, s2]])
        } else if ((!exp_k.is_none()) && al_truthy(&(xan_opt_kind_p(exp_k)))) {
            let ar = xan_st_lit(st, None, exp_k);
            cons(true, vec![vec![head(ar), exp_k, tail(ar)]])
        } else if al_eq(exp_k, sym("bool")) {
            cons(true, vec![vec![xan_st_false_id(), sym("bool"), st]])
        } else {
            cons(true, vec![vec![xan_st_false_id(), sym("null"), st]])
        }
    } else if stringp(expr) {
        let ar = xan_st_lit(st, expr, sym("str"));
        let lr = xan_st_vlen(tail(ar), head(ar));
        let s2 = xan_st_add_eq_int(tail(lr), xan_lin_add(xan_lin_var(head(lr)), xan_lin_const((0 - expr.len()))));
        cons(true, vec![vec![head(ar), sym("str"), s2]])
    } else if vecp(expr) {
        if (pairp(exp_k) &&
            al_eq(head(exp_k), sym("vec")) &&
            al_truthy(&(xan_t18_ref_container_kind_p(exp_k)))) {
            xan_t18_eval_vec_lit_ref(st, xan_vec_to_list(expr), exp_k, genv)
        } else {
            xan_vc_eval_vec_lit_typed(st, xan_vec_to_list(expr), exp_k)
        }
    } else if symbolp(expr) {
        if env.contains_key(expr) {
            let bk = env.get(expr);
            cons(true, vec![vec![head(bk), tail(bk), st]])
        } else if (xan_ge_vmap(genv).contains_key(expr) && (al_at(xan_ge_vmap(genv).get(expr), 2)).is_none()) {
            cons(
                None,
                concat("Nullary ADT constructor '", expr.to_string(), "' must be called as (", expr.to_string(), ") in expression position")
            )
        } else {
            xan_err_cat("Unbound variable in verified function: ", expr.to_string())
        }
    } else if (pairp(expr) && al_truthy(&(xan_proper_list_p(expr))) && symbolp(head(expr))) {
        xan_vc_eval_app(head(expr), tail(expr), xan_proper_list_len(tail(expr)), expr, env, st, genv, exp_k)
    } else {
        cons(None, "Unsupported expression in verified function")
    }
}

/// Symbolically evaluate a two-way `(if c then [else])`, narrowing each arm and inferring a shared kind when exp-k is nil.
pub fn xan_vc_eval_if(args: Val, alen: Val, env: Val, st: Val, genv: Val, exp_k: Val) -> Val {
    let cond_e = nth(0, args);
    let t_e = nth(1, args);
    let e_e = (if (alen == 3) { nth(2, args) } else { None });
    xan_let_ok(
        (cr(xan_vc_eval_cond(cond_e, env, st, genv)))(),
        {
            let t_ests = xan_vc_narrow_nonnull_ests(cond_e, true, xan_vc_tag_env(env, head(cr), None));
            let f_ests = xan_vc_narrow_nonnull_ests(cond_e, None, xan_vc_tag_env(env, tail(cr), None));
            let tr0 = xan_vc_eval_over_ests(vec![t_e], t_ests, genv, exp_k, None);
            if al_truthy(&(head(tr0))) {
                let tk = if (exp_k.is_none() &&
                        pairp(tail(tr0)) &&
                        (!(al_eq(al_at(head(tail(tr0)), 1), sym("empty-list"))))) {
                    xan_strip_utd(al_at(head(tail(tr0)), 1))
                } else {
                    exp_k
                };
                let er0 = xan_vc_eval_over_ests(vec![e_e], f_ests, genv, tk, None);
                let er1 = if (head(er0).is_none() && exp_k.is_none() && (!tk.is_none())) {
                    xan_vc_eval_over_ests(vec![e_e], f_ests, genv, None, None)
                } else {
                    er0
                };
                if al_truthy(&(head(er1))) {
                    cons(true, xan_append_fast(tail(tr0), tail(er1)))
                } else {
                    er1
                }
            } else if (!exp_k.is_none()) {
                tr0
            } else {
                xan_let_ok(
                    (er0(xan_vc_eval_over_ests(vec![e_e], f_ests, genv, None, None)))(),
                    {
                        let ek = if (pairp(er0) && (!(al_eq(al_at(head(er0), 1), sym("empty-list"))))) {
                            xan_strip_utd(al_at(head(er0), 1))
                        } else {
                            None
                        };
                        if ek.is_none() {
                            tr0
                        } else {
                            xan_let_ok(
                                (tr1(xan_vc_eval_over_ests(vec![t_e], t_ests, genv, ek, None)))(),
                                cons(true, xan_append_fast(tr1, er0))
                            )
                        }
                    }
                )
            }
        }
    )
}

/// Evaluate an application whose head is a symbol: literals, and/or, conditions, arithmetic and control flow.
pub fn xan_vc_eval_app(hd: Val, args: Val, alen: Val, expr: Val, env: Val, st: Val, genv: Val, exp_k: Val) -> Val {
    if env.contains_key(hd) {
        cons(None, concat("Hygiene violation: cannot call local variable '", hd.to_string(), "'"))
    } else if al_eq(hd, sym("__xan_float")) {
        cons(None, "Unsupported float literal syntax in Alien")
    } else if (al_eq(hd, sym("__xan_nt_bool_id")) && (alen == 1)) {
        xan_vc_eval(head(args), env, st, genv, exp_k)
    } else if ((al_eq(hd, sym("vec-set")) || al_eq(hd, sym("pvec-set")) || al_eq(hd, sym("put"))) &&
        (alen >= 1) &&
        al_truthy(&(xan_t12_struct_valued_p(head(args), env, xan_ge_smap(genv), xan_ge_dmap(genv))))) {
        cons(
            None,
            concat("Raw positional write (", hd.to_string(), ") on a declared struct/ADT value is rejected: ", "it could install a field violating that type's declared invariant")
        )
    } else if (al_eq(hd, sym("quote")) && (alen == 1)) {
        let qv = head(args);
        if symbolp(qv) {
            let ar = xan_st_lit(st, qv, sym("sym"));
            cons(true, vec![vec![head(ar), xan_t12_sym_lit_kind(qv), tail(ar)]])
        } else if qv.is_none() {
            let lk = if ((!exp_k.is_none()) && al_truthy(&(xan_list_kind_p(exp_k)))) {
                exp_k
            } else {
                sym("empty-list")
            };
            let ar = xan_st_lit(st, None, lk);
            let lr = xan_st_vlen(tail(ar), head(ar));
            let s2 = xan_st_add_eq_int(tail(lr), xan_lin_var(head(lr)));
            cons(true, vec![vec![head(ar), lk, s2]])
        } else {
            cons(None, "Unsupported quoted literal in verified contract")
        }
    } else if al_eq(hd, sym("__xa_vec_lit")) {
        if (pairp(exp_k) &&
            al_eq(head(exp_k), sym("vec")) &&
            al_truthy(&(xan_t18_ref_container_kind_p(exp_k)))) {
            xan_t18_eval_vec_lit_ref(st, args, exp_k, genv)
        } else {
            xan_vc_eval_vec_lit_typed(st, args, exp_k)
        }
    } else if al_eq(hd, sym("and")) {
        xan_vc_eval_and(args, env, st, genv, exp_k)
    } else if al_eq(hd, sym("or")) {
        xan_vc_eval_or(args, env, st, genv, exp_k)
    } else if (al_eq(hd, sym("<")) ||
        al_eq(hd, sym("<=")) ||
        al_eq(hd, sym(">")) ||
        al_eq(hd, sym(">=")) ||
        al_eq(hd, sym("=")) ||
        al_eq(hd, sym("fx<")) ||
        al_eq(hd, sym("fx<=")) ||
        al_eq(hd, sym("fx>")) ||
        al_eq(hd, sym("fx>=")) ||
        al_eq(hd, sym("fx=")) ||
        al_eq(hd, sym("equal")) ||
        al_eq(hd, sym("eq")) ||
        al_eq(hd, sym("not")) ||
        al_eq(hd, sym("null")) ||
        al_eq(hd, sym("pairp")) ||
        al_eq(hd, sym("fixnump")) ||
        al_truthy(&(xan_type_pred_op_p(hd)))) {
        xan_let_ok(
            (cr(xan_vc_eval_cond(expr, env, st, genv)))(),
            {
                let tbrs = xan_vc_sts_to_brs(head(cr), xan_st_true_id(), sym("bool"), None);
                let fbrs = xan_vc_sts_to_brs(tail(cr), xan_st_false_id(), sym("bool"), None);
                cons(true, xan_append_fast(tbrs, fbrs))
            }
        )
    } else if (al_eq(hd, sym("-")) && (alen == 1)) {
        xan_vc_eval(vec![sym("-"), 0, head(args)], env, st, genv, exp_k)
    } else if ((al_eq(hd, sym("+")) || al_eq(hd, sym("*")) || al_eq(hd, sym("-"))) && (alen >= 2)) {
        if (alen == 2) {
            xan_let_ok((ar(xan_vc_eval_args(args, env, st, genv)))(), xan_vc_eval_arith_op(hd, None, ar, None))
        } else {
            xan_vc_eval(cons(hd, cons(vec![hd, nth(0, args), nth(1, args)], tail(tail(args)))), env, st, genv, exp_k)
        }
    } else if ((al_eq(hd, sym("/")) || al_eq(hd, sym("mod"))) && (alen == 2)) {
        xan_let_ok((ar(xan_vc_eval_args(args, env, st, genv)))(), xan_vc_eval_arith_op(hd, None, ar, None))
    } else if ((al_eq(hd, sym("fx+")) ||
            al_eq(hd, sym("fx-")) ||
            al_eq(hd, sym("fx*")) ||
            al_eq(hd, sym("fx/")) ||
            al_eq(hd, sym("fxmod")) ||
            al_eq(hd, sym("fxshl"))) &&
        (alen == 2)) {
        xan_let_ok((ar(xan_vc_eval_args(args, env, st, genv)))(), xan_vc_eval_arith_op(hd, true, ar, None))
    } else if (al_eq(hd, sym("if")) && ((alen == 2) || (alen == 3))) {
        xan_vc_eval_if(args, alen, env, st, genv, exp_k)
    } else if al_eq(hd, sym("cond")) {
        xan_vc_eval_cond_clauses(args, vec![cons(env, st)], genv, exp_k, None)
    } else if (al_eq(hd, sym("case")) && (alen >= 2)) {
        xan_let_ok(
            (ccr(xan_case_validate_clauses(tail(args), None, None)))(sr(xan_vc_eval(head(args), env, st, genv, None))),
            xan_vc_eval_case_brs(tail(args), sr, env, genv, exp_k, None)
        )
    } else if (al_eq(hd, sym("match")) && (alen >= 2)) {
        xan_let_ok(
            (sr(xan_vc_eval(head(args), env, st, genv, None)))(),
            xan_vc_eval_match_brs(tail(args), sr, env, genv, exp_k, None)
        )
    } else {
        xan_vc_eval_app_b(hd, args, alen, expr, env, st, genv, exp_k)
    }
}

/// Map membership is an opaque boolean over already-validated map and key terms. It never reads a value slot.
// local
fn xan_vc_map_membership(brs: Val, acc: Vec<Val>) -> XanRespair {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let br = head(brs);
        let ids = al_at(br, 0);
        let ks = al_at(br, 1);
        let mk = head(ks);
        let kk = head(tail(ks));
        if (pairp(mk) &&
            al_eq(head(mk), sym("map")) &&
            pairp(tail(mk)) &&
            (al_eq(kk, sym("str")) || al_eq(kk, sym("sym")) || al_eq(kk, sym("int"))) &&
            (kk == head(tail(mk)))) {
            let ar = xan_st_app(al_at(br, 2), "map-has", sym("map-has"), ids, sym("bool"));
            xan_vc_map_membership(tail(brs), cons(vec![head(ar), sym("bool"), tail(ar)], acc))
        } else {
            cons(None, "map-has requires a typed map and a validated scalar key")
        }
    }
}

/// Evaluate bindings, values, lambdas, constructors, vector/stdlib ops and user calls, rejecting unmodeled ops.
pub fn xan_vc_eval_app_b(hd: Val, args: Val, alen: Val, expr: Val, env: Val, st: Val, genv: Val, exp_k: Val) -> Val {
    if (al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) {
        if (alen < 2) {
            xan_err_cat("Malformed ", hd.to_string())
        } else {
            xan_let_ok(
                (br(xan_vc_eval_let_binds(head(args), env, vec![cons(env, st)], al_eq(hd, sym("let*")), genv)))(),
                xan_vc_eval_over_ests(tail(args), br, genv, exp_k, None)
            )
        }
    } else if (al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let"))) {
        xan_vc_eval_bind(hd, args, env, st, genv, exp_k)
    } else if al_eq(hd, sym("values")) {
        if (alen == 0) {
            cons(None, "Malformed (values): requires at least 1 argument")
        } else if (alen == 1) {
            let ek1 = if (al_truthy(&(xan_values_kind_p(exp_k))) && (xan_proper_list_len(tail(exp_k)) == 1)) {
                head(tail(exp_k))
            } else {
                exp_k
            };
            xan_let_ok(
                (er(xan_vc_eval(head(args), env, st, genv, ek1)))(_sv(xan_vc_check_single_value_brs(er))),
                cons(true, er)
            )
        } else {
            let slot_eks = if (al_truthy(&(xan_values_kind_p(exp_k))) && (xan_proper_list_len(tail(exp_k)) == alen)) {
                tail(exp_k)
            } else {
                None
            };
            xan_let_ok(
                (ar(xan_vc_eval_args_typed(args, slot_eks, env, st, genv)))(),
                xan_vc_eval_values_brs(ar, None)
            )
        }
    } else if al_eq(hd, sym("lambda")) {
        xan_vc_eval_lambda(expr, env, st, genv, exp_k)
    } else if (al_eq(hd, sym("progn")) || al_eq(hd, sym("with-arena"))) {
        xan_vc_eval_progn(args, env, st, genv, exp_k)
    } else if (al_eq(hd, sym("cons")) && (alen == 2)) {
        let is_pair = (pairp(exp_k) && al_eq(head(exp_k), sym("pair")));
        let head_ek = (if al_truthy(&(is_pair)) { head(tail(exp_k)) } else { (if (pairp(exp_k) && al_eq(head(exp_k), sym("list"))) { if al_truthy(&(xan_t12_ref_k_p(tail(exp_k)))) {
            xan_t12_ref_k_base(tail(exp_k))
        } else {
            tail(exp_k)
        } } else { None }) });
        let tail_ek = (if al_truthy(&(is_pair)) { tail(tail(exp_k)) } else { (if ((!exp_k.is_none()) && al_truthy(&(xan_list_kind_p(exp_k)))) { exp_k } else { sym("empty-list") }) });
        xan_let_ok(
            (ar(xan_vc_eval_args_typed(args, vec![head_ek, tail_ek], env, st, genv)))(),
            xan_t18_eval_cons_brs(ar, exp_k, genv, None)
        )
    } else if al_eq(hd, sym("list")) {
        if args.is_none() {
            xan_vc_eval(None, env, st, genv, if ((!exp_k.is_none()) && al_truthy(&(xan_list_kind_p(exp_k)))) {
                exp_k
            } else {
                sym("empty-list")
            })
        } else {
            xan_vc_eval(vec![sym("cons"), head(args), cons(sym("list"), tail(args))], env, st, genv, exp_k)
        }
    } else if al_eq(hd, sym("vec")) {
        xan_vc_eval_vec_ctor(args, env, st, genv, exp_k)
    } else if (al_eq(hd, sym("i64-vec-len")) ||
        al_eq(hd, sym("i32-vec-len")) ||
        al_eq(hd, sym("u8-vec-len")) ||
        al_eq(hd, sym("f32-vec-len")) ||
        al_eq(hd, sym("i64-vec-make")) ||
        al_eq(hd, sym("i32-vec-make")) ||
        al_eq(hd, sym("u8-vec-make")) ||
        al_eq(hd, sym("f32-vec-make")) ||
        al_eq(hd, sym("i64-vec-ref")) ||
        al_eq(hd, sym("i32-vec-ref")) ||
        al_eq(hd, sym("u8-vec-ref")) ||
        al_eq(hd, sym("f32-vec-ref")) ||
        al_eq(hd, sym("i64-vec-set")) ||
        al_eq(hd, sym("i32-vec-set")) ||
        al_eq(hd, sym("u8-vec-set")) ||
        al_eq(hd, sym("f32-vec-set")) ||
        al_eq(hd, sym("i32-vec-add")) ||
        al_eq(hd, sym("f32-vec-add")) ||
        al_eq(hd, sym("i32-vec-dot")) ||
        al_eq(hd, sym("f32-vec-scale")) ||
        al_eq(hd, sym("u8-vec-find")) ||
        al_eq(hd, sym("i64-vec-sum")) ||
        al_eq(hd, sym("i32-vec-sum")) ||
        al_eq(hd, sym("u8-vec-sum")) ||
        al_eq(hd, sym("vec-len")) ||
        al_eq(hd, sym("len")) ||
        al_eq(hd, sym("length"))) {
        xan_let_ok((ar(xan_vc_eval_args(args, env, st, genv)))(), xan_vc_eval_vec_op(hd, ar, None))
    } else if al_truthy(&(xan_t21c_vecx_op_p(hd))) {
        xan_t21c_eval_vecx(hd, args, alen, env, st, genv, exp_k)
    } else if (al_eq(hd, sym("vec-ref")) ||
        al_eq(hd, sym("at")) ||
        al_eq(hd, sym("vec-make")) ||
        al_eq(hd, sym("vec-set")) ||
        al_eq(hd, sym("car")) ||
        al_eq(hd, sym("cdr")) ||
        al_eq(hd, sym("nth")) ||
        al_eq(hd, sym("pvec-empty")) ||
        al_eq(hd, sym("pvec-len")) ||
        al_eq(hd, sym("pvec-ref")) ||
        al_eq(hd, sym("pvec-set")) ||
        al_eq(hd, sym("pvec-push")) ||
        al_eq(hd, sym("make-map")) ||
        al_eq(hd, sym("map")) ||
        al_eq(hd, sym("has")) ||
        al_eq(hd, sym("map-has")) ||
        al_eq(hd, sym("get")) ||
        al_eq(hd, sym("map-get")) ||
        al_eq(hd, sym("put")) ||
        al_eq(hd, sym("map-put")) ||
        al_eq(hd, sym("del")) ||
        al_eq(hd, sym("map-del"))) {
        xan_t18_eval_op(hd, args, alen, env, st, genv, exp_k)
    } else if ((al_eq(hd, sym("has")) || al_eq(hd, sym("map-has"))) && (alen == 2)) {
        xan_let_ok((ar(xan_vc_eval_args(args, env, st, genv)))(), xan_vc_map_membership(ar, None))
    } else if (al_eq(hd, sym("map-get-or")) ||
        al_eq(hd, sym("get-or")) ||
        al_eq(hd, sym("vec-get-or")) ||
        al_eq(hd, sym("pvec-get-or"))) {
        xan_let_ok(
            (ar(xan_vc_eval_args_typed(args, vec![None, None, exp_k], env, st, genv)))(),
            xan_t18_eval_get_or_ref(hd, ar, genv, None)
        )
    } else if al_eq(hd, sym("list-head-or")) {
        xan_let_ok(
            (ar(xan_vc_eval_args_typed(args, vec![sym("empty-list"), exp_k], env, st, genv)))(),
            xan_t18_eval_get_or_ref(hd, ar, genv, None)
        )
    } else if al_eq(hd, sym("try-parse-lisp")) {
        xan_let_ok((ar(xan_vc_eval_args(args, env, st, genv)))(), xan_vc_eval_safe_stdlib(hd, ar, None))
    } else if xan_ge_vmap(genv).contains_key(hd) {
        let eks = xan_vc_expected_adt_arg_ks(hd, genv, exp_k);
        xan_let_ok(
            (ar(xan_vc_eval_args_typed(args, eks, env, st, genv)))(),
            xan_vc_eval_adt_ctor(hd, ar, genv, exp_k, None)
        )
    } else if xan_ge_sopmap(genv).contains_key(hd) {
        let sinfo = xan_ge_sopmap(genv).get(hd);
        let eks = xan_vc_expected_struct_arg_ks(sinfo, genv, exp_k);
        xan_let_ok(
            (ar(xan_vc_eval_args_typed(args, eks, env, st, genv)))(),
            xan_vc_eval_struct_op(sinfo, ar, genv, exp_k, None)
        )
    } else if xan_ge_tsigs(genv).contains_key(hd) {
        let sig = xan_ge_tsigs(genv).get(hd);
        let pkinds = (if (al_at(sig, 8)).is_none() { al_at(sig, 1) } else { None });
        xan_let_ok(
            (ar(xan_vc_eval_args_typed(args, pkinds, env, st, genv)))(),
            xan_vc_eval_fn_call(hd, ar, genv, exp_k, None)
        )
    } else if ((alen == 1) &&
        (!((xan_t21a_nom_pred_target(hd, xan_ge_smap(genv), xan_ge_dmap(genv))).is_none()))) {
        xan_t21a_eval_nom_pred(
            xan_t21a_nom_pred_target(hd, xan_ge_smap(genv), xan_ge_dmap(genv)),
            hd,
            args,
            env,
            st,
            genv
        )
    } else {
        cons(
            None,
            concat("Unsupported or unmodeled op in verified contract/body: (", hd.to_string(), " ...)")
        )
    }
}

/// Wrap each path state in a list with a shared symbolic result term ID and kind.
pub fn xan_vc_sts_to_brs(sts: Val, vid: Val, k: Val, acc: Val) -> Val {
    if sts.is_none() {
        reverse(acc)
    } else {
        xan_vc_sts_to_brs(tail(sts), vid, k, cons(vec![vid, k, head(sts)], acc))
    }
}

/// Symbolically evaluate an expression on every state in a list while enforcing the 128-branch cap.
pub fn xan_vc_eval_on_sts(expr: Val, env: Val, sts: Val, genv: Val, exp_k: Val, acc: Val) -> Val {
    if sts.is_none() {
        cons(true, reverse(acc))
    } else {
        xan_let_ok(
            (r(xan_vc_eval(expr, env, head(sts), genv, exp_k)))(),
            {
                let nacc = xan_rev_append(r, acc);
                if (xan_proper_list_len(nacc) > 128) {
                    cons(None, "Verification failed: branch limit (128) exceeded")
                } else {
                    xan_vc_eval_on_sts(expr, env, tail(sts), genv, exp_k, nacc)
                }
            }
        )
    }
}

/// Evaluate a cond test predicate across (env . state) pairs, returning narrowed true and false (env . state) lists.
pub fn xan_vc_cond_map_ests(pred: Val, ests: Val, genv: Val, tacc: Val, facc: Val) -> Val {
    if ests.is_none() {
        cons(true, cons(reverse(tacc), reverse(facc)))
    } else {
        let es = head(ests);
        let env1 = head(es);
        let st1 = tail(es);
        xan_let_ok(
            (r(xan_vc_eval_cond(pred, env1, st1, genv)))(),
            xan_vc_cond_map_ests(pred, tail(ests), genv, xan_rev_append(xan_vc_narrow_nonnull_ests(pred, true, xan_vc_tag_env(env1, head(r), None)), tacc), xan_rev_append(xan_vc_narrow_nonnull_ests(pred, None, xan_vc_tag_env(env1, tail(r), None)), facc))
        )
    }
}

/// Convert fallthrough (env . state) pairs of a cond expression into nil/false return branches.
pub fn xan_vc_ests_to_false_brs(ests: Val, acc: Val) -> Val {
    if ests.is_none() {
        reverse(acc)
    } else {
        xan_vc_ests_to_false_brs(tail(ests), cons(vec![xan_st_false_id(), sym("bool"), tail(head(ests))], acc))
    }
}

/// Symbolically evaluate cond clauses sequentially with nullable narrowing, returning false/nil on fallthrough.
pub fn xan_vc_eval_cond_clauses(cls: Val, ests: Val, genv: Val, exp_k: Val, acc: Val) -> Val {
    if ests.is_none() {
        cons(true, reverse(acc))
    } else if cls.is_none() {
        if ((!exp_k.is_none()) &&
            (al_truthy(&(xan_list_kind_p(exp_k))) || al_truthy(&(xan_opt_kind_p(exp_k))))) {
            xan_let_ok(
                (fr(xan_vc_eval_over_ests(vec![None], ests, genv, exp_k, None)))(),
                cons(true, xan_rev_append(acc, fr))
            )
        } else {
            cons(true, xan_rev_append(acc, xan_vc_ests_to_false_brs(ests, None)))
        }
    } else {
        let cl = head(cls);
        let test = head(cl);
        let body = tail(cl);
        xan_let_ok(
            (cr(xan_vc_cond_map_ests(test, ests, genv, None, None)))(),
            {
                let tests = head(cr);
                let fests = tail(cr);
                xan_let_ok(
                    (tr(xan_vc_eval_over_ests(body, tests, genv, exp_k, None)))(),
                    xan_vc_eval_cond_clauses(tail(cls), fests, genv, exp_k, xan_rev_append(tr, acc))
                )
            }
        )
    }
}

/// Validate case clause structure and reject duplicate default (t/else) branches or improper datum lists.
pub fn xan_case_validate_clauses(cls: Val, seen_def: Val, seen_keys: Val) -> Val {
    if cls.is_none() {
        cons(true, None)
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xan_proper_list_p(cl))) && (xan_proper_list_len(cl) >= 2))) {
            cons(None, "Malformed case clause")
        } else {
            let keys = head(cl);
            if (al_eq(keys, sym("else")) || al_eq(keys, true)) {
                if al_truthy(&(seen_def)) {
                    cons(None, "Duplicate else clause in case")
                } else {
                    xan_case_validate_clauses(tail(cls), true, seen_keys)
                }
            } else if (pairp(keys) && (!al_truthy(&(xan_proper_list_p(keys))))) {
                cons(None, "Malformed case datum list")
            } else {
                xan_let_ok(
                    (sk2(xan_case_add_keys((if pairp(keys) { keys } else { (if keys.is_none() { None } else { vec![keys] }) }), seen_keys)))(),
                    xan_case_validate_clauses(tail(cls), seen_def, sk2)
                )
            }
        }
    }
}

/// Type-prefixed tag of a case datum (compiler parity with xa-chk-case-key-tag: distinct types never collide).
pub fn xan_case_key_tag(k: Val) -> Val {
    if k.is_none() {
        "o:nil"
    } else if symbolp(k) {
        concat("y:", string_downcase(k.to_string()))
    } else if numberp(k) {
        concat("n:", k.to_string())
    } else if stringp(k) {
        concat("s:", k)
    } else {
        concat("o:", format_sexp(k))
    }
}

/// Add a clause's datums to the seen tags, failing like the compiler on any key repeated across or within arms.
pub fn xan_case_add_keys(ks: Val, seen: Val) -> Val {
    if (!pairp(ks)) {
        cons(true, seen)
    } else {
        let tag = xan_case_key_tag(head(ks));
        if al_truthy(&(member(tag, seen))) {
            cons(
                None,
                concat("Duplicate case key ", (if head(ks).is_none() { "nil" } else { head(ks).to_string() }))
            )
        } else {
            xan_case_add_keys(tail(ks), cons(tag, seen))
        }
    }
}

/// Split a state across a case clause's default marker, single datum, or datum list.
pub fn xan_vc_case_match_keys(keys: Val, sv: Val, sk: Val, st: Val) -> Val {
    if (al_eq(keys, sym("else")) || al_eq(keys, true)) {
        cons(true, cons(vec![st], None))
    } else if keys.is_none() {
        cons(true, cons(None, vec![st]))
    } else if (pairp(keys) && al_truthy(&(xan_proper_list_p(keys)))) {
        xan_vc_case_match_key_list(keys, sv, sk, vec![st], None)
    } else {
        xan_vc_case_match_key_list(vec![keys], sv, sk, vec![st], None)
    }
}

/// Match a case clause's list of literal datums sequentially, accumulating matched and unmatched states.
pub fn xan_vc_case_match_key_list(ks: Val, sv: Val, sk: Val, rem_sts: Val, macc: Val) -> Val {
    if (ks.is_none() || rem_sts.is_none()) {
        cons(true, cons(reverse(macc), rem_sts))
    } else {
        let k = head(ks);
        xan_let_ok(
            (r(xan_vc_case_one_key(k, sv, sk, rem_sts, None, None)))(),
            xan_vc_case_match_key_list(tail(ks), sv, sk, tail(r), xan_rev_append(head(r), macc))
        )
    }
}

/// Split states on equality/disequality against one integer, symbol, or string case datum.
pub fn xan_vc_case_one_key(k: Val, sv: Val, sk: Val, sts: Val, macc: Val, facc: Val) -> Val {
    if sts.is_none() {
        xan_let_ok(
            (mp(xan_vc_prune_states(reverse(macc), None)))(fp(xan_vc_prune_states(reverse(facc), None))),
            cons(true, cons(mp, fp))
        )
    } else {
        let st = head(sts);
        if (numberp(k) && al_truthy(&(xan_int_k_p(sk)))) {
            xan_vc_case_one_key(k, sv, sk, tail(sts), cons(xan_st_add_eq_int(st, xan_lin_add(xan_lin_var(sv), xan_lin_const((0 - k)))), macc), cons(
                xan_st_add_le(st, xan_lin_add(xan_lin_var_c(sv, -1), xan_lin_const((k + 1)))),
                cons(xan_st_add_le(st, xan_lin_add(xan_lin_var(sv), xan_lin_const((1 + (0 - k))))), facc)
            ))
        } else if (symbolp(k) && al_eq(xan_t12_sym_view(xan_strip_utd(sk)), sym("sym"))) {
            let lr = xan_st_lit(st, k, sym("sym"));
            xan_vc_case_one_key(k, sv, sk, tail(sts), cons(xan_st_add_teq(tail(lr), sv, head(lr)), macc), cons(xan_st_add_tne(tail(lr), sv, head(lr)), facc))
        } else if (stringp(k) && al_eq(sk, sym("str"))) {
            let lr = xan_st_lit(st, k, sym("str"));
            xan_vc_case_one_key(k, sv, sk, tail(sts), cons(xan_st_add_teq(tail(lr), sv, head(lr)), macc), cons(xan_st_add_tne(tail(lr), sv, head(lr)), facc))
        } else {
            cons(None, "Unsupported case key type in verified function")
        }
    }
}

/// Symbolically evaluate case clauses across surviving scrutinee states, returning nil on fallthrough.
pub fn xan_vc_eval_case_clauses(cls: Val, sv: Val, sk: Val, env: Val, sts: Val, genv: Val, exp_k: Val, acc: Val) -> Val {
    if sts.is_none() {
        cons(true, reverse(acc))
    } else if cls.is_none() {
        if ((!exp_k.is_none()) && al_truthy(&(xan_list_kind_p(exp_k)))) {
            xan_let_ok(
                (fr(xan_vc_eval_on_sts(None, env, sts, genv, exp_k, None)))(),
                cons(true, xan_rev_append(acc, fr))
            )
        } else {
            cons(true, xan_rev_append(acc, xan_vc_sts_to_brs(sts, xan_st_false_id(), sym("bool"), None)))
        }
    } else {
        let cl = head(cls);
        let keys = head(cl);
        let body = tail(cl);
        xan_let_ok(
            (mr(xan_vc_case_split_sts(keys, sv, sk, sts, None, None)))(br(xan_vc_eval_over_ests(body, xan_vc_tag_env(env, head(mr), None), genv, exp_k, None))),
            xan_vc_eval_case_clauses(tail(cls), sv, sk, env, tail(mr), genv, exp_k, xan_rev_append(br, acc))
        )
    }
}

/// Partition a list of scrutinee states into those matching a case clause's keys and those falling through.
pub fn xan_vc_case_split_sts(keys: Val, sv: Val, sk: Val, sts: Val, macc: Val, facc: Val) -> Val {
    if sts.is_none() {
        cons(true, cons(reverse(macc), reverse(facc)))
    } else {
        xan_let_ok(
            (r(xan_vc_case_match_keys(keys, sv, sk, head(sts))))(),
            xan_vc_case_split_sts(keys, sv, sk, tail(sts), xan_rev_append(head(r), macc), xan_rev_append(tail(r), facc))
        )
    }
}

/// Dispatch symbolic case evaluation across every branch returned by evaluating the scrutinee.
/// The Wave-T12 arm audit (closed-union membership and exhaustiveness) belongs to the scrutinee's DECLARED
/// type, so it runs only at inline depth 0, on the function's own specification. Inside an inlined callee the
/// scrutinee kind is narrowed by the call site (a literal `(idem 'get)` argument makes it the singleton
/// `'get`), under which every arm for another member would read as unreachable; each callee is audited on its
/// own spec pass instead, so nothing is lost by skipping it here.
pub fn xan_vc_eval_case_brs(cls: Val, sbrs: Val, env: Val, genv: Val, exp_k: Val, acc: Val) -> Val {
    if sbrs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(sbrs);
        if al_truthy(&(xan_values_kind_p(al_at(b, 1)))) {
            cons(None, "Multi-value (values ...) cannot be used as case scrutinee")
        } else {
            xan_let_ok(
                (_ex(
                    if (xan_ge_idepth(genv) == 0) {
                        xan_t12_case_symset_check(cls, al_at(b, 1))
                    } else {
                        cons(true, None)
                    }
                ))(r(xan_vc_eval_case_clauses(cls, al_at(b, 0), al_at(b, 1), env, vec![al_at(b, 2)], genv, exp_k, None))),
                xan_vc_eval_case_brs(cls, tail(sbrs), env, genv, exp_k, xan_rev_append(r, acc))
            )
        }
    }
}

/// Dispatch symbolic match evaluation across every branch returned by evaluating the scrutinee.
pub fn xan_vc_eval_match_brs(cls: Val, sbrs: Val, env: Val, genv: Val, exp_k: Val, acc: Val) -> Val {
    if sbrs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(sbrs);
        if al_truthy(&(xan_values_kind_p(al_at(b, 1)))) {
            cons(None, "Multi-value (values ...) cannot be used as match scrutinee")
        } else {
            xan_let_ok(
                (r(
                    xan_vc_eval_match_clauses(
                        cls,
                        al_at(b, 0),
                        al_at(b, 1),
                        env,
                        vec![al_at(b, 2)],
                        HashMap::new(),
                        genv,
                        exp_k,
                        None
                    )
                ))(),
                xan_vc_eval_match_brs(cls, tail(sbrs), env, genv, exp_k, xan_rev_append(r, acc))
            )
        }
    }
}

/// Symbolically evaluate (cons h t), supporting typed `(pair A B)` construction as well as proper lists with vlen(cons) = vlen(t) + 1.
pub fn xan_vc_eval_cons_brs(brs: Val, exp_k: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let hid = nth(0, al_at(b, 0));
        let tid = nth(1, al_at(b, 0));
        let hk = nth(0, al_at(b, 1));
        let tk = nth(1, al_at(b, 1));
        let st = al_at(b, 2);
        if (pairp(exp_k) && al_eq(head(exp_k), sym("pair"))) {
            let ak = head(tail(exp_k));
            let bk = tail(tail(exp_k));
            if (!(al_truthy(&(xan_kind_compat_p(xan_strip_utd(hk), ak))))) {
                cons(
                    None,
                    concat("cons pair car type mismatch: expected ", ak.to_string(), ", got ", hk.to_string())
                )
            } else if (!(al_truthy(&(xan_kind_compat_p(xan_strip_utd(tk), bk))))) {
                cons(
                    None,
                    concat("cons pair cdr type mismatch: expected ", bk.to_string(), ", got ", tk.to_string())
                )
            } else {
                xan_let_ok(
                    (s0(
                        if (al_eq(hk, sym("int")) &&
                                (al_eq(ak, sym("int")) || al_truthy(&(xan_kind_opt_or_union_has_int_p(ak))))) {
                            xan_vc_prove_range(st, hid, xan_fx_min(), xan_fx_max(), "cons pair car i64 fix61")
                        } else {
                            cons(true, st)
                        }
                    ))(
                        s1(
                            if (al_eq(tk, sym("int")) &&
                                    (al_eq(bk, sym("int")) || al_truthy(&(xan_kind_opt_or_union_has_int_p(bk))))) {
                                xan_vc_prove_range(s0, tid, xan_fx_min(), xan_fx_max(), "cons pair cdr i64 fix61")
                            } else {
                                cons(true, s0)
                            }
                        )
                    ),
                    {
                        let ar = xan_st_app(s1, "cons", sym("cons"), vec![hid, tid], exp_k);
                        xan_vc_eval_cons_brs(tail(brs), exp_k, cons(vec![head(ar), exp_k, tail(ar)], acc))
                    }
                )
            }
        } else if (!al_truthy(&(xan_list_kind_p(tk)))) {
            xan_err_cat("cons tail must be a list in verified function, got ", tk.to_string())
        } else if (pairp(tk) &&
            al_eq(head(tk), sym("list")) &&
            (!(al_truthy(&(xan_kind_compat_p(xan_strip_utd(hk), tail(tk))))))) {
            cons(
                None,
                concat("cons element type mismatch: expected ", tail(tk).to_string(), ", got ", hk.to_string())
            )
        } else {
            let lk = (if al_eq(tk, sym("empty-list")) { cons(sym("list"), xan_strip_utd(hk)) } else { (if al_eq(tk, sym("list")) { sym("list") } else { tk }) });
            xan_let_ok(
                (s0(
                    if (pairp(lk) &&
                            al_eq(head(lk), sym("list")) &&
                            (al_eq(tail(lk), sym("int")) || al_truthy(&(xan_kind_opt_or_union_has_int_p(tail(lk))))) &&
                            al_eq(hk, sym("int"))) {
                        xan_vc_prove_range(st, hid, xan_fx_min(), xan_fx_max(), "cons i64 element fix61")
                    } else {
                        cons(true, st)
                    }
                ))(),
                {
                    let ar = xan_st_app(s0, "cons", sym("cons"), vec![hid, tid], lk);
                    let cid = head(ar);
                    let l1 = xan_st_vlen(tail(ar), tid);
                    let l2 = xan_st_vlen(tail(l1), cid);
                    let s3 = xan_st_add_eq_int(
                        tail(l2),
                        xan_lin_sub(xan_lin_var(head(l2)), xan_lin_add(xan_lin_var(head(l1)), xan_lin_const(1)))
                    );
                    xan_vc_eval_cons_brs(tail(brs), exp_k, cons(vec![cid, lk, s3], acc))
                }
            )
        }
    }
}

/// Does the compiler emit a runtime check for a declared struct/ADT field type (on the generated accessor's return, the
/// constructor's parameter and the updater's new value)? Mirrors `xa-norm-type-in`: only a type parameter of the
/// declaration, `any`/`val`, `bool` and their `(? T)` forms erase to an unchecked code; every other field type is checked,
/// in generic declarations too (a concrete `i64`, `str`, `(list a)`, `(? i64)` or `(tuple ...)` field of `(G a)`).
pub fn xan_field_type_guarded_p(ty0: Val, tps: Val) -> Val {
    let ty = xan_t12_fty_base(ty0);
    if symbolp(ty) {
        let s = string_downcase(ty.to_string());
        (!((!((member(ty, tps)).is_none())) ||
            (s == "any") ||
            (s == "val") ||
            (s == "t") ||
            (s == "nil") ||
            (s == "bool") ||
            (s == "boolean")))
    } else if (pairp(ty) &&
        al_truthy(&(xan_proper_list_p(ty))) &&
        symbolp(head(ty)) &&
        (xan_proper_list_len(ty) == 2) &&
        (string_downcase(head(ty).to_string()) == "?")) {
        xan_field_type_guarded_p(head(tail(ty)), tps)
    } else {
        true
    }
}

/// Per-field runtime-guard flags (`xan-field-type-guarded-p`) of a struct's or ADT variant's `(name . type)` field specs,
/// used for constructor/updater range assumptions, contract fail-closed checks and accessor trap events.
pub fn xan_field_guards(fspecs: Val, tps: Val, acc: Val) -> Val {
    if fspecs.is_none() {
        reverse(acc)
    } else {
        xan_field_guards(tail(fspecs), tps, cons(xan_field_type_guarded_p(tail(head(fspecs)), tps), acc))
    }
}

/// ADT constructor call (C a1 ... ak)
pub fn xan_vc_eval_adt_ctor(cname: Val, brs: Val, genv: Val, exp_k: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let aids = al_at(b, 0);
        let aks = al_at(b, 1);
        let st = al_at(b, 2);
        let vrec = xan_ge_vmap(genv).get(cname);
        let dname = al_at(vrec, 0);
        let fspecs = al_at(vrec, 2);
        let drec = xan_ge_dmap(genv).get(dname);
        let tps = al_at(drec, 0);
        if al_truthy(&(xan_type_mentions_future_p(dname, xan_ge_smap(genv), xan_ge_dmap(genv), HashMap::new()))) {
            cons(
                None,
                concat("Verification error: ADT '", dname.to_string(), "' contains future/(future T) and fails closed in pure verification")
            )
        } else if (!(xan_proper_list_len(aids) == xan_proper_list_len(fspecs))) {
            xan_err_cat("Arity mismatch in ADT constructor ", cname.to_string())
        } else {
            let tp_set = xan_mod_bind_syms(tps, HashMap::new());
            let init_bind = if (pairp(exp_k) && al_eq(head(exp_k), sym("data")) && al_eq(head(tail(exp_k)), dname)) {
                xan_bind_tparams(tps, tail(tail(exp_k)), HashMap::new())
            } else {
                HashMap::new()
            };
            let ftys = xan_extract_field_types(fspecs, None);
            let ur = xan_unify_list(ftys, aks, tp_set, init_bind);
            if head(ur).is_none() {
                xan_err_cat("Type mismatch in ADT constructor ", cname.to_string())
            } else {
                let tr = xan_resolve_tp_args(tps, tail(ur), None);
                if head(tr).is_none() {
                    xan_err_cat("Cannot infer type parameters for ADT constructor ", cname.to_string())
                } else {
                    let targs = tail(tr);
                    let tp_bind = xan_bind_tparams(tps, targs, HashMap::new());
                    let fkr = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind, None);
                    if (head(fkr).is_none() || (head(xan_vc_check_arg_kinds(aks, tail(fkr), cname))).is_none()) {
                        xan_err_cat("Field type mismatch in ADT constructor ", cname.to_string())
                    } else {
                        let rk = cons(sym("data"), cons(dname, targs));
                        let gs = xan_field_guards(fspecs, tps, None);
                        let ar = xan_st_app(st, concat("ctor:", cname.to_string()), cons(sym("ctor"), cname), aids, rk);
                        let cid = head(ar);
                        xan_let_ok(
                            (_ul(
                                xan_t14_utd_inv_args(
                                    aks,
                                    aids,
                                    st,
                                    tail(fkr),
                                    xan_ge_smap(genv),
                                    xan_ge_dmap(genv),
                                    concat("constructor ", cname.to_string())
                                )
                            ))(
                                cchk(
                                    if al_eq(xan_st_mode(st), sym("off")) {
                                        xan_vc_contract_guard_check(aks, tail(fkr), gs, cname)
                                    } else {
                                        cons(true, None)
                                    }
                                ),
                                se(
                                    if al_truthy(&(xan_any_utd_p(aks))) {
                                        xan_st_event(tail(ar), sym("ctor"), vec![cid])
                                    } else {
                                        cons(true, tail(ar))
                                    }
                                ),
                                brng(
                                    xan_vc_guard_int_args(
                                        aids,
                                        aks,
                                        tail(fkr),
                                        gs,
                                        xan_fx_min(),
                                        xan_fx_max(),
                                        xan_t12_add_utd_facts(xan_st_add_int_facts(se, aids, aks), aids, aks),
                                        concat("ADT ", cname.to_string(), " i64 field fix61")
                                    )
                                ),
                                finv(xan_t12_prove_field_invs_in(fspecs, tp_bind, aids, aks, brng, genv, cname.to_string()))
                            ),
                            {
                                let sr = xan_st_sizeof(finv, cid);
                                let s2 = xan_vc_add_adt_sizeof_eq(
                                    head(sr),
                                    aids,
                                    xan_list_map(
                                        (|k| {
                                            xan_strip_utd(k)
                                        }),
                                        aks
                                    ),
                                    tail(sr)
                                );
                                xan_vc_eval_adt_ctor(cname, tail(brs), genv, exp_k, cons(vec![cid, rk, s2], acc))
                            }
                        )
                    }
                }
            }
        }
    }
}

/// Struct ops: make-S, S-f, S-with-f
/// Populate the struct-op lookup map with accessor ('get) and updater ('with) descriptors for a struct's fields.
pub fn xan_build_sopmap_fields(sn: Val, sstr: Val, srec: Val, fields: Val, idx: Val, m: Val) -> Val {
    if fields.is_none() {
        m
    } else {
        let f = head(fields);
        let fstr = string_downcase(head(f).to_string());
        let m1 = map_put(m, string_to_symbol(concat(sstr, "-", fstr)), vec![sym("get"), sn, srec, idx, tail(f)]);
        let m2 = map_put(m1, string_to_symbol(concat(sstr, "-with-", fstr)), vec![sym("with"), sn, srec, idx, tail(f)]);
        xan_build_sopmap_fields(sn, sstr, srec, tail(fields), al_wrap((idx + 1)), m2)
    }
}

/// Map every symbol alias in a list to a shared descriptor value.
pub fn xan_put_sym_list(syms: Val, val: Val, m: Val) -> Val {
    if syms.is_none() {
        m
    } else {
        xan_put_sym_list(tail(syms), val, map_put(m, head(syms), val))
    }
}

/// Build the complete struct-op lookup table mapping make-S, S-f, and S-with-f to their descriptors.
pub fn xan_build_sopmap(snames: Val, smap: Val, m: Val) -> Val {
    if snames.is_none() {
        m
    } else {
        let sn = head(snames);
        let sstr = string_downcase(sn.to_string());
        let srec = smap.get(sn);
        let __th_1 = m;
        let __th_2 = xan_put_sym_list(xan_struct_make_syms(sn), vec![sym("make"), sn, srec], __th_1);
        let __th_3 = xan_build_sopmap_fields(sn, sstr, srec, al_at(srec, 1), 0, __th_2);
        xan_build_sopmap(tail(snames), smap, __th_3)
    }
}

/// Return true if every field of a struct has integer kind 'int.
pub fn xan_struct_fields_all_int_p(fspecs: Val, smap: Val, dmap: Val) -> Val {
    if fspecs.is_none() {
        true
    } else if al_eq(xan_type_kind(tail(head(fspecs)), smap, dmap, None), sym("int")) {
        xan_struct_fields_all_int_p(tail(fspecs), smap, dmap)
    } else {
        None
    }
}

/// Detect monomorphic 1..6-field all-i64 structs that the compiler stores as raw 64-bit integers instead of fix61.
pub fn xan_struct_is_raw_i64_p(srec: Val, smap: Val, dmap: Val) -> Val {
    let tps = al_at(srec, 0);
    let fspecs = al_at(srec, 1);
    let nf = xan_proper_list_len(fspecs);
    if tps.is_none() {
        if (nf >= 1) {
            (if (nf <= 6) { xan_struct_fields_all_int_p(fspecs, smap, dmap) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Symbolically evaluate make-S, S-f, and S-with-f (lowering updaters to make-S), checking field types and int bounds.
pub fn xan_vc_eval_struct_op(sinfo: Val, brs: Val, genv: Val, exp_k: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let aids = al_at(b, 0);
        let aks = al_at(b, 1);
        let st = al_at(b, 2);
        let kind = al_at(sinfo, 0);
        let sn = al_at(sinfo, 1);
        let srec = al_at(sinfo, 2);
        let tps = al_at(srec, 0);
        let fspecs = al_at(srec, 1);
        let is_raw = if (!(al_truthy(&(string_eq_at(string_downcase(sn.to_string()), 0, xan_t15_rec_pfx()))))) {
            xan_struct_is_raw_i64_p(srec, xan_ge_smap(genv), xan_ge_dmap(genv))
        } else {
            None
        };
        let int_lo = (if al_truthy(&(is_raw)) { xan_i64_raw_min() } else { xan_fx_min() });
        let int_hi = (if al_truthy(&(is_raw)) { xan_i64_raw_max() } else { xan_fx_max() });
        if al_truthy(&(xan_type_mentions_future_p(sn, xan_ge_smap(genv), xan_ge_dmap(genv), HashMap::new()))) {
            cons(
                None,
                concat("Verification error: struct '", sn.to_string(), "' contains future/(future T) and fails closed in pure verification")
            )
        } else if al_eq(kind, sym("make")) {
            if (!(xan_proper_list_len(aids) == xan_proper_list_len(fspecs))) {
                xan_err_cat("Arity mismatch in make-", sn.to_string())
            } else {
                let tp_set = xan_mod_bind_syms(tps, HashMap::new());
                let init_bind = if (pairp(exp_k) && al_eq(head(exp_k), sym("struct")) && al_eq(head(tail(exp_k)), sn)) {
                    xan_bind_tparams(tps, tail(tail(exp_k)), HashMap::new())
                } else {
                    HashMap::new()
                };
                let ftys = xan_extract_field_types(fspecs, None);
                let ur = xan_unify_list(ftys, aks, tp_set, init_bind);
                if head(ur).is_none() {
                    xan_err_cat("Type mismatch in make-", sn.to_string())
                } else {
                    let tr = xan_resolve_tp_args(tps, tail(ur), None);
                    if head(tr).is_none() {
                        xan_err_cat("Cannot infer type params for make-", sn.to_string())
                    } else {
                        let targs = tail(tr);
                        let tp_bind = xan_bind_tparams(tps, targs, HashMap::new());
                        let fkr = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind, None);
                        if (head(fkr).is_none() || (head(xan_vc_check_arg_kinds(aks, tail(fkr), sn))).is_none()) {
                            xan_err_cat("Field type mismatch in make-", sn.to_string())
                        } else {
                            let rk = cons(sym("struct"), cons(sn, targs));
                            let gs = xan_field_guards(fspecs, tps, None);
                            let ar = xan_st_app(st, concat("smake:", sn.to_string()), cons(sym("smake"), sn), aids, rk);
                            xan_let_ok(
                                (_ul(
                                    xan_t14_utd_inv_args(
                                        aks,
                                        aids,
                                        st,
                                        tail(fkr),
                                        xan_ge_smap(genv),
                                        xan_ge_dmap(genv),
                                        concat("make-", sn.to_string())
                                    )
                                ))(
                                    cchk(
                                        if al_eq(xan_st_mode(st), sym("off")) {
                                            xan_vc_contract_guard_check(aks, tail(fkr), gs, concat("make-", sn.to_string()))
                                        } else {
                                            cons(true, None)
                                        }
                                    ),
                                    se(
                                        if al_truthy(&(xan_any_utd_p(aks))) {
                                            xan_st_event(tail(ar), sym("make"), vec![head(ar)])
                                        } else {
                                            cons(true, tail(ar))
                                        }
                                    ),
                                    brng(
                                        xan_vc_guard_int_args(
                                            aids,
                                            aks,
                                            tail(fkr),
                                            gs,
                                            int_lo,
                                            int_hi,
                                            xan_st_add_int_facts(se, aids, aks),
                                            concat("make-", sn.to_string(), (if al_truthy(&(is_raw)) { " i64 raw64" } else { " i64 fix61" }))
                                        )
                                    ),
                                    finv(xan_t12_prove_field_invs(fspecs, aids, aks, brng, genv, concat("make-", sn.to_string())))
                                ),
                                xan_vc_eval_struct_op(sinfo, tail(brs), genv, exp_k, cons(vec![head(ar), rk, finv], acc))
                            )
                        }
                    }
                }
            }
        } else if al_eq(kind, sym("get")) {
            if (!(xan_proper_list_len(aids) == 1)) {
                xan_err_cat("Struct accessor expects 1 arg for ", sn.to_string())
            } else {
                let sk = xan_strip_utd(nth(0, aks));
                let sid = nth(0, aids);
                let fidx = al_at(sinfo, 3);
                let fty = al_at(sinfo, 4);
                if (!(pairp(sk) && al_eq(head(sk), sym("struct")) && al_eq(head(tail(sk)), sn))) {
                    xan_err_cat("Struct accessor type mismatch for ", sn.to_string())
                } else {
                    let tp_bind = xan_bind_tparams(tps, tail(tail(sk)), HashMap::new());
                    let fk = xan_type_kind(fty, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind);
                    if fk.is_none() {
                        cons(None, "Could not resolve struct field type")
                    } else {
                        let in_contract = al_eq(xan_st_mode(st), sym("off"));
                        let checked = (
                            tps.is_none() &&
                            (
                                (!al_truthy(&(xan_bool_or_opt_bool_p(fk)))) &&
                                (
                                    (!al_truthy(&(xan_opt_kind_p(fk)))) &&
                                    (
                                        (!al_truthy(&(xan_union_kind_p(fk)))) &&
                                        (
                                            (!al_truthy(&(xan_tuple_kind_p(fk)))) &&
                                            (!(al_truthy(&(xan_utd_p(nth(0, aks)))) &&
                                                al_truthy(&(xan_t12_kind_has_inv_p(fk, xan_ge_smap(genv), xan_ge_dmap(genv))))))
                                        )
                                    )
                                )
                            )
                        );
                        let field_guarded = xan_field_type_guarded_p(fty, tps);
                        let rk = (if (al_truthy(&(checked)) && (!al_truthy(&(in_contract)))) { fk } else { xan_utd_kind(fk) });
                        let ar = xan_st_app(
                            st,
                            concat("sget:", sn.to_string(), ":", fidx.to_string()),
                            cons(sym("sget"), cons(sn, fidx)),
                            vec![sid],
                            fk
                        );
                        let gid = head(ar);
                        let s1 = tail(ar);
                        let may_trap = al_or(
                            xan_utd_p(nth(0, aks)),
                            || (if al_truthy(&(field_guarded)) { (!al_truthy(&(is_raw))) } else { None })
                        );
                        xan_let_ok(
                            (s1e(
                                if al_truthy(&(may_trap)) {
                                    xan_st_event(s1, cons(sym("acc"), concat(sn.to_string(), ":", fidx.to_string())), vec![sid])
                                } else {
                                    cons(true, s1)
                                }
                            ))(),
                            {
                                let s1b = if (al_truthy(&(checked)) && al_eq(fk, sym("int")) && (!al_truthy(&(in_contract)))) {
                                    xan_st_assume_range(s1e, gid, int_lo, int_hi)
                                } else {
                                    s1e
                                };
                                let sd = (al_at(s1b, 1)).get(sid);
                                let s2 = if (al_eq(al_at(sd, 0), sym("app")) &&
                                        pairp(al_at(sd, 1)) &&
                                        al_eq(head(al_at(sd, 1)), sym("smake")) &&
                                        al_eq(tail(al_at(sd, 1)), sn)) {
                                    xan_t18_link_opt_smake(s1b, gid, nth(fidx, al_at(sd, 2)), fk)
                                } else {
                                    s1b
                                };
                                xan_let_ok(
                                    (asts(
                                        xan_t12_accessor_sts(
                                            (if al_truthy(&(xan_utd_p(nth(0, aks)))) { None } else { fty }),
                                            gid,
                                            rk,
                                            s2,
                                            genv
                                        )
                                    ))(),
                                    xan_vc_eval_struct_op(sinfo, tail(brs), genv, exp_k, xan_rev_append(xan_vc_sts_to_brs(asts, gid, rk, None), acc))
                                )
                            }
                        )
                    }
                }
            }
        } else if al_eq(kind, sym("with")) {
            xan_vc_eval_struct_with(sinfo, brs, genv, exp_k, acc, aids, aks, st, sn, tps, fspecs, is_raw, int_lo, int_hi)
        } else {
            cons(None, "Unknown struct op")
        }
    }
}

/// Symbolically evaluates one `S-with-f` updater branch for `xan-vc-eval-struct-op`, lowering it to `make-S` over the
/// projected fields so every accessor keeps working.
pub fn xan_vc_eval_struct_with(sinfo: Val, brs: Val, genv: Val, exp_k: Val, acc: Val, aids: Val, aks: Val, st: Val, sn: Val, tps: Val, fspecs: Val, is_raw: Val, int_lo: Val, int_hi: Val) -> Val {
    if (!(xan_proper_list_len(aids) == 2)) {
        xan_err_cat("Struct updater expects 2 args for ", sn.to_string())
    } else {
        let sk = xan_strip_utd(nth(0, aks));
        let sid = nth(0, aids);
        let vid = nth(1, aids);
        let vk = nth(1, aks);
        let fidx = al_at(sinfo, 3);
        let fty = al_at(sinfo, 4);
        if (!(pairp(sk) && al_eq(head(sk), sym("struct")) && al_eq(head(tail(sk)), sn))) {
            xan_err_cat("Struct updater type mismatch for ", sn.to_string())
        } else {
            let tp_bind = xan_bind_tparams(tps, tail(tail(sk)), HashMap::new());
            let fk = xan_type_kind(fty, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind);
            let fg = xan_field_type_guarded_p(fty, tps);
            if (fk.is_none() || (!(al_truthy(&(xan_kind_guard_compat_p(vk, fk, true)))))) {
                xan_err_cat("Struct updater value type mismatch for ", sn.to_string())
            } else {
                xan_let_ok(
                    (_ul(
                        xan_t14_utd_inv_args(
                            vec![vk],
                            vec![vid],
                            st,
                            vec![fk],
                            xan_ge_smap(genv),
                            xan_ge_dmap(genv),
                            concat(sn.to_string(), "-with")
                        )
                    ))(
                        cchk(
                            if al_eq(xan_st_mode(st), sym("off")) {
                                xan_vc_contract_guard_check(vec![nth(0, aks), vk], vec![sk, fk], vec![true, fg], concat(string_downcase(sn.to_string()), "-with-", (head(nth(fidx, fspecs))).to_string()))
                            } else {
                                cons(true, None)
                            }
                        ),
                        se(
                            if (al_truthy(&(xan_utd_p(nth(0, aks)))) || al_truthy(&(xan_utd_p(vk)))) {
                                xan_st_event(st, cons(sym("with"), concat(sn.to_string(), ":", fidx.to_string())), vec![sid, vid])
                            } else {
                                cons(true, st)
                            }
                        ),
                        brng(
                            xan_vc_guard_int_args(
                                vec![vid],
                                vec![vk],
                                vec![fk],
                                vec![fg],
                                int_lo,
                                int_hi,
                                se,
                                concat(sn.to_string(), "-with i64", (if al_truthy(&(is_raw)) { " raw64" } else { " fix61" }))
                            )
                        ),
                        finv(
                            xan_t12_prove_field_invs(
                                vec![nth(fidx, fspecs)],
                                vec![vid],
                                vec![vk],
                                brng,
                                genv,
                                concat(string_downcase(sn.to_string()), "-with-", (head(nth(fidx, fspecs))).to_string())
                            )
                        ),
                        fr(xan_vc_build_updated_fields(sn, fspecs, tp_bind, sid, fidx, vid, 0, finv, genv, None))
                    ),
                    {
                        let fids = head(fr);
                        let s1 = tail(fr);
                        let rk2 = (if al_truthy(&(xan_utd_p(nth(0, aks)))) { xan_utd_kind(sk) } else { sk });
                        let ar = xan_st_app(s1, concat("smake:", sn.to_string()), cons(sym("smake"), sn), fids, sk);
                        xan_vc_eval_struct_op(sinfo, tail(brs), genv, exp_k, cons(vec![head(ar), rk2, tail(ar)], acc))
                    }
                )
            }
        }
    }
}

/// Build the field-ID vector for S-with-f(s, v) by projecting unchanged fields via sget and substituting v at fidx.
pub fn xan_vc_build_updated_fields(sn: Val, fspecs: Val, tp_bind: Val, sid: Val, fidx: Val, vid: Val, cur: Val, st: Val, genv: Val, acc: Val) -> Val {
    if fspecs.is_none() {
        cons(true, cons(reverse(acc), st))
    } else if (cur == fidx) {
        xan_vc_build_updated_fields(sn, tail(fspecs), tp_bind, sid, fidx, vid, al_wrap((cur + 1)), st, genv, cons(vid, acc))
    } else {
        let fk = xan_type_kind(tail(head(fspecs)), xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind);
        if fk.is_none() {
            cons(None, "Could not resolve struct field type")
        } else {
            let ar = xan_st_app(
                st,
                concat("sget:", sn.to_string(), ":", cur.to_string()),
                cons(sym("sget"), cons(sn, cur)),
                vec![sid],
                fk
            );
            xan_vc_build_updated_fields(sn, tail(fspecs), tp_bind, sid, fidx, vid, al_wrap((cur + 1)), tail(ar), genv, cons(head(ar), acc))
        }
    }
}

/// Instantiate a monomorphic or polymorphic function signature against call-site argument and expected return kinds.
pub fn xan_vc_inst_fn_sig(sig: Val, aks: Val, exp_k: Val, smap: Val, dmap: Val, fname: Val) -> Val {
    let fn_tps = al_at(sig, 8);
    if fn_tps.is_none() {
        cons(true, vec![al_at(sig, 1), al_at(sig, 2), None])
    } else {
        let ptypes = al_at(sig, 9);
        let ret_ty = al_at(sig, 10);
        let tp_set = xan_mod_bind_syms(fn_tps, HashMap::new());
        let ur0 = xan_unify_list(ptypes, aks, tp_set, HashMap::new());
        if head(ur0).is_none() {
            xan_err_cat("Type mismatch in polymorphic call to ", fname.to_string())
        } else {
            let ur1 = (if (!exp_k.is_none()) { xan_unify_one(ret_ty, exp_k, tp_set, tail(ur0)) } else { ur0 });
            if head(ur1).is_none() {
                xan_err_cat("Return type mismatch in polymorphic call to ", fname.to_string())
            } else {
                let tr = xan_resolve_tp_args(fn_tps, xan_t12_bind_length_tps(ptypes, ret_ty, fn_tps, tail(ur1)), None);
                if head(tr).is_none() {
                    xan_err_cat("Cannot infer type parameters in call to ", fname.to_string())
                } else if al_truthy(&(xan_t12_kinds_have_ref_p(tail(tr)))) {
                    xan_err_cat(
                        "Cannot instantiate polymorphic function with refined type argument: ",
                        fname.to_string()
                    )
                } else {
                    let tp_bind = xan_bind_tparams(fn_tps, tail(tr), HashMap::new());
                    let pkr = xan_typed_param_kinds_in(ptypes, smap, dmap, tp_bind, None);
                    let rk = xan_type_kind(ret_ty, smap, dmap, tp_bind);
                    if (head(pkr).is_none() || rk.is_none()) {
                        xan_err_cat("Could not instantiate polymorphic signature of ", fname.to_string())
                    } else {
                        cons(true, vec![tail(pkr), rk, tp_bind])
                    }
                }
            }
        }
    }
}

/// Contracts never run, so a call inside a requires/ensures/decreases/law predicate must not lean on its parameter guards:
/// an unvalidated argument for a runtime-guarded (non-bool, non-any) parameter fails closed instead of being assumed.
pub fn xan_vc_contract_guard_check(aks: Val, pkinds: Val, gs: Val, fname: Val) -> Val {
    if (aks.is_none() || pkinds.is_none() || gs.is_none()) {
        cons(true, None)
    } else if (al_truthy(&(head(gs))) &&
        al_truthy(&(xan_utd_p(head(aks)))) &&
        (!(al_eq(head(pkinds), sym("any")))) &&
        (!al_truthy(&(xan_bool_or_opt_bool_p(head(pkinds)))))) {
        cons(
            None,
            concat("Contract calls ", fname.to_string(), " with an unvalidated argument for a runtime-guarded parameter; ", "contracts never run that guard, so the call is unmodeled (validate the value first)")
        )
    } else {
        xan_vc_contract_guard_check(tail(aks), tail(pkinds), tail(gs), fname)
    }
}

/// User Function Call Evaluator (Preconditions, Termination, IH / Non-Rec Inlining)
pub fn xan_vc_eval_fn_call(fname: Val, brs: Val, genv: Val, exp_k: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(brs);
        let aids = al_at(b, 0);
        let aks = al_at(b, 1);
        let st0 = al_at(b, 2);
        let sig = xan_ge_tsigs(genv).get(fname);
        let pnames = al_at(sig, 0);
        let formal_ret_k = al_at(sig, 2);
        let reqs = al_at(sig, 3);
        let ens = al_at(sig, 4);
        let decs = al_at(sig, 5);
        let is_rec = al_at(sig, 6);
        xan_let_ok(
            (inst(xan_vc_inst_fn_sig(sig, aks, exp_k, xan_ge_smap(genv), xan_ge_dmap(genv), fname)))(),
            {
                let pkinds = al_at(inst, 0);
                let raw_ret_k = al_at(inst, 1);
                let ret_k = xan_unwrap_single_val(raw_ret_k);
                let inst_tp_bind = al_at(inst, 2);
                let g_call = if xan_ge_fnmap(genv).contains_key(fname) {
                    {
                        let dc = xan_ge_fnmap(genv).get(fname);
                        let otctx = xan_ge_tctx(genv);
                        let ntctx = vec![
                            al_at(otctx, 0),
                            al_at(otctx, 1),
                            inst_tp_bind,
                            xan_mod_bind_syms(al_at(dc, 10), HashMap::new()),
                            xan_mod_bind_syms(al_at(dc, 11), HashMap::new())
                        ];
                        xan_ge_with_inline(genv, xan_ge_idepth(genv), ntctx)
                    }
                } else {
                    xan_ge_with_scope(genv, xan_ge_idepth(genv), inst_tp_bind)
                };
                let gs = xan_sig_param_guards(sig);
                let ret_guarded = (
                    (!al_truthy(&(xan_sig_ret_bare_tparam_p(sig)))) &&
                    (!al_truthy(&(xan_values_kind_p(formal_ret_k))))
                );
                let res_k = xan_unwrap_single_val(xan_mark_poly_ret_kind(al_at(sig, 10), raw_ret_k, al_at(sig, 8)));
                let in_contract = al_eq(xan_st_mode(st0), sym("off"));
                let bool_nt_id = if xan_ge_fnmap(genv).contains_key(fname) {
                    xan_vc_bool_nt_id_body_p(al_at(xan_ge_fnmap(genv).get(fname), 9))
                } else {
                    None
                };
                let out_k = if ((al_truthy(&(in_contract)) && (!al_truthy(&(xan_values_kind_p(res_k))))) ||
                        (al_truthy(&(bool_nt_id)) && (!al_truthy(&(xan_values_kind_p(res_k)))))) {
                    xan_utd_kind(res_k)
                } else {
                    res_k
                };
                xan_let_ok(
                    (c_ar(xan_t18_check_container_args(aids, aks, pkinds, st0, g_call, fname, None)))(),
                    {
                        let st0_2 = head(c_ar);
                        let aks_2 = tail(c_ar);
                        xan_let_ok(
                            (tchk(xan_vc_check_arg_kinds(aks_2, pkinds, fname)))(
                                _ul(
                                    xan_t14_utd_inv_args(
                                        aks_2,
                                        aids,
                                        st0_2,
                                        pkinds,
                                        xan_ge_smap(genv),
                                        xan_ge_dmap(genv),
                                        concat("call to ", fname.to_string())
                                    )
                                ),
                                cchk(
                                    if al_truthy(&(in_contract)) {
                                        xan_vc_contract_guard_check(aks_2, pkinds, xan_sig_param_guarded_p(sig), fname)
                                    } else {
                                        cons(true, None)
                                    }
                                ),
                                st_a0(
                                    xan_vc_guard_int_args(
                                        aids,
                                        aks_2,
                                        pkinds,
                                        gs,
                                        xan_fx_min(),
                                        xan_fx_max(),
                                        st0_2,
                                        concat("call to ", fname.to_string(), " i64 arg fix61")
                                    )
                                ),
                                st_a(
                                    if inst_tp_bind.is_none() {
                                        cons(true, st_a0)
                                    } else {
                                        xan_t12_prove_symset_args(aids, aks_2, pkinds, st_a0, g_call, fname)
                                    }
                                )
                            ),
                            {
                                let cenv = xan_vc_bind_call_env(pnames, aids, aks_2, pkinds, gs, HashMap::new());
                                xan_let_ok(
                                    (st1r(
                                        xan_vc_prove_preds_on_st(
                                            reqs,
                                            cenv,
                                            xan_st_ev_off(st_a),
                                            g_call,
                                            concat("requires of ", fname.to_string())
                                        )
                                    ))(),
                                    {
                                        let st1 = xan_st_ev_restore(st1r, st_a);
                                        if al_eq(fname, xan_ge_cur_fn(genv)) {
                                            xan_let_ok(
                                                (s3r(
                                                    if (!xan_ge_cur_decs(genv).is_none()) {
                                                        xan_let_ok(
                                                            (mr(xan_vc_eval_measures(decs, cenv, xan_st_ev_off(st1), g_call, None)))(),
                                                            {
                                                                let arg_decs = head(mr);
                                                                let s2 = tail(mr);
                                                                xan_let_ok(
                                                                    (nn1(xan_vc_prove_all_nonneg(xan_ge_cur_decs(genv), s2, "decreases current")))(nn2(xan_vc_prove_all_nonneg(arg_decs, nn1, "decreases recursive"))),
                                                                    xan_vc_prove_lex_dec(xan_ge_cur_decs(genv), arg_decs, nn2)
                                                                )
                                                            }
                                                        )
                                                    } else {
                                                        xan_vc_prove_adt_dec(xan_ge_cur_adts(genv), aids, st1)
                                                    }
                                                ))(),
                                                {
                                                    let s3 = xan_st_ev_restore(s3r, st1);
                                                    let ar = xan_st_app(s3, concat("fn:", fname.to_string()), cons(sym("fn"), fname), aids, ret_k);
                                                    let rid = head(ar);
                                                    xan_let_ok(
                                                        (s4e(xan_st_event(tail(ar), cons(sym("call"), fname.to_string()), aids)))(),
                                                        {
                                                            let s4 = (if al_truthy(&(in_contract)) { s4e } else { (if al_eq(xan_unwrap_single_val(formal_ret_k), sym("int")) { xan_st_assume_range(s4e, rid, xan_fx_min(), xan_fx_max()) } else { (if (al_truthy(&(ret_guarded)) && al_truthy(&(xan_tuple_kind_p(res_k)))) { xan_st_assume_tuple_len(s4e, rid, res_k) } else { s4e }) }) });
                                                            let ih_env = map_put(cenv, sym("result"), cons(rid, res_k));
                                                            xan_let_ok(
                                                                (ihr(
                                                                    xan_vc_assume_preds(
                                                                        (if al_truthy(&(in_contract)) { None } else { ens }),
                                                                        ih_env,
                                                                        vec![xan_st_ev_off(s4)],
                                                                        g_call
                                                                    )
                                                                ))(),
                                                                xan_vc_eval_fn_call(fname, tail(brs), genv, exp_k, xan_rev_append(xan_vc_sts_to_brs(xan_st_ev_restore_list(ihr, s4, None), rid, out_k, None), acc))
                                                            )
                                                        }
                                                    )
                                                }
                                            )
                                        } else if ((!al_truthy(&(is_rec))) && (xan_ge_idepth(genv) < 4) && xan_ge_fnmap(genv).contains_key(fname)) {
                                            let d = xan_ge_fnmap(genv).get(fname);
                                            let genv_in = xan_ge_with_inline(g_call, al_wrap((xan_ge_idepth(genv) + 1)), xan_ge_tctx(g_call));
                                            xan_let_ok(
                                                (ir(xan_vc_eval_progn(al_at(d, 9), cenv, st1, genv_in, ret_k)))(gr(xan_vc_guard_ret_brs(ir, ret_k, ret_guarded, None))),
                                                xan_vc_eval_fn_call(fname, tail(brs), genv, exp_k, xan_rev_append(gr, acc))
                                            )
                                        } else {
                                            let ar = xan_st_app(st1, concat("fn:", fname.to_string()), cons(sym("fn"), fname), aids, ret_k);
                                            let rid = head(ar);
                                            xan_let_ok(
                                                (s2e(xan_st_event(tail(ar), cons(sym("call"), fname.to_string()), aids)))(),
                                                {
                                                    let s2 = (if al_truthy(&(in_contract)) { s2e } else { (if al_eq(xan_unwrap_single_val(formal_ret_k), sym("int")) { xan_st_assume_range(s2e, rid, xan_fx_min(), xan_fx_max()) } else { (if (al_truthy(&(ret_guarded)) && al_truthy(&(xan_tuple_kind_p(res_k)))) { xan_st_assume_tuple_len(s2e, rid, res_k) } else { s2e }) }) });
                                                    let e_env = map_put(cenv, sym("result"), cons(rid, res_k));
                                                    xan_let_ok(
                                                        (er(
                                                            xan_vc_assume_preds(
                                                                (if al_truthy(&(in_contract)) { None } else { ens }),
                                                                e_env,
                                                                vec![xan_st_ev_off(s2)],
                                                                g_call
                                                            )
                                                        ))(),
                                                        xan_vc_eval_fn_call(fname, tail(brs), genv, exp_k, xan_rev_append(xan_vc_sts_to_brs(xan_st_ev_restore_list(er, s2, None), rid, out_k, None), acc))
                                                    )
                                                }
                                            )
                                        }
                                    }
                                )
                            }
                        )
                    }
                )
            }
        )
    }
}

/// Allocate fresh symbolic variables for a function's or lambda's parameters with per-param runtime-guard flags;
/// unguarded (bare lambda) and bool/(? bool) parameters are bound as unvalidated (utd) without fix61/tuple assumptions.
pub fn xan_vc_alloc_params_g(pnames: Val, pkinds: Val, pguards: Val, idx: Val, st: Val, env: Val, pids: Val, adt_ps: Val, bound_i64_p: Val) -> Val {
    if pnames.is_none() {
        vec![st, env, reverse(pids), reverse(adt_ps)]
    } else {
        let pn = head(pnames);
        let pk = head(pkinds);
        let pg = (if pairp(pguards) { head(pguards) } else { true });
        let next_pgs = (if pairp(pguards) { tail(pguards) } else { None });
        let ar = xan_st_alloc_fresh(st, vec![sym("var"), pn.to_string(), xan_t12_term_kind_view(xan_strip_utd(pk))]);
        let vid = head(ar);
        let s1 = (if (al_truthy(&(pg)) && al_truthy(&(bound_i64_p)) && al_eq(pk, sym("int"))) { xan_st_assume_range(tail(ar), vid, xan_fx_min(), xan_fx_max()) } else { (if (al_truthy(&(pg)) && al_truthy(&(xan_tuple_kind_p(pk)))) { xan_st_assume_tuple_len(tail(ar), vid, pk) } else { tail(ar) }) });
        let bk = (if (!al_truthy(&(pg))) { xan_utd_kind(pk) } else { (if (al_truthy(&(xan_bool_or_opt_bool_p(pk))) || al_truthy(&(xan_kind_has_any_p(pk)))) { xan_utd_kind(pk) } else { pk }) });
        let nadt = if (al_truthy(&(pg)) && pairp(pk) && al_eq(head(pk), sym("data"))) {
            cons(cons(idx, vid), adt_ps)
        } else {
            adt_ps
        };
        xan_vc_alloc_params_g(tail(pnames), tail(pkinds), next_pgs, al_wrap((idx + 1)), s1, map_put(env, pn, cons(vid, bk)), cons(vid, pids), nadt, bound_i64_p)
    }
}

/// Allocate fresh symbolic variables for a function's parameters, assuming fix61 bounds on i64 and exact vlen on tuples;
/// `bool` and `(? bool)` parameters are never canonicalized at entry, so they are bound as unvalidated (V-04/H2).
pub fn xan_vc_alloc_params(pnames: Val, pkinds: Val, idx: Val, st: Val, env: Val, pids: Val, adt_ps: Val, bound_i64_p: Val) -> Val {
    xan_vc_alloc_params_g(pnames, pkinds, None, idx, st, env, pids, adt_ps, bound_i64_p)
}

/// Discharge return compatibility and fix61 bounds across all slots of a multi-value (values T1 ... TN) return.
/// Only guarded lambda `-> (values ...)` may promote `(utd . int)` via its runtime slot guard (a logged or justified 'fix
/// trap event; any other checked slot's guard on an unvalidated value is a trap event too); unguarded
/// `def -> (values ...)` rejects unvalidated slots.
pub fn xan_vc_check_values_ret_ranges(aids: Val, aks: Val, rks: Val, guarded_ret_p: Val, st: Val, nm: Val) -> Val {
    if (aids.is_none() && rks.is_none()) {
        cons(true, st)
    } else if (aids.is_none() || rks.is_none()) {
        cons(None, concat("Return values arity mismatch in ", nm))
    } else {
        let aid = head(aids);
        let ak = head(aks);
        let rk = head(rks);
        if (!(al_truthy(&(xan_kind_guard_compat_p(ak, rk, None))))) {
            cons(
                None,
                concat("Return values slot type mismatch in ", nm, ": expected ", rk.to_string(), ", got ", ak.to_string())
            )
        } else if (al_truthy(&(xan_kind_opt_or_union_has_int_p(rk))) && al_truthy(&(xan_utd_p(ak)))) {
            cons(None, concat("Unvalidated value cannot be returned as ", rk.to_string(), " in ", nm))
        } else if (guarded_ret_p.is_none() && al_truthy(&(xan_utd_p(ak)))) {
            cons(None, concat("Unvalidated value cannot be returned in unguarded (values ...) slot in ", nm))
        } else {
            xan_let_ok(
                (s1(
                    (if (al_truthy(&(guarded_ret_p)) && al_eq(rk, sym("int")) && al_truthy(&(xan_utd_p(ak)))) { xan_let_ok(
                        (se(xan_st_event(st, sym("fix"), vec![aid])))(),
                        cons(true, xan_st_assume_range(se, aid, xan_fx_min(), xan_fx_max()))
                    ) } else { (if (al_truthy(&(guarded_ret_p)) &&
                        al_truthy(&(xan_utd_p(ak))) &&
                        (!(al_eq(rk, sym("any")))) &&
                        (!al_truthy(&(xan_bool_or_opt_bool_p(rk))))) { xan_st_event(st, xan_ev_guard_kind(rk), vec![aid]) } else { (if (al_eq(ak, sym("int")) &&
                        (al_eq(rk, sym("int")) || al_truthy(&(xan_kind_opt_or_union_has_int_p(rk))))) { xan_vc_prove_range(st, aid, xan_fx_min(), xan_fx_max(), concat("return values i64 fix61 in ", nm)) } else { cons(true, st) }) }) })
                ))(),
                xan_vc_check_values_ret_ranges(tail(aids), tail(aks), tail(rks), guarded_ret_p, s1, nm)
            )
        }
    }
}

/// Check return type, fix61 return bounds and ensures on every exit branch; rejects ensures on multi-value returns.
pub fn xan_vc_check_ensures_on_brs(brs: Val, ret_k: Val, ens: Val, base_env: Val, genv: Val, nm: Val, allow_bool_id: Val, vc_acc: Val, cert_acc: Val) -> Val {
    if brs.is_none() {
        cons(true, cons(vc_acc, cert_acc))
    } else {
        let b = head(brs);
        let rid = al_at(b, 0);
        let rk = al_at(b, 1);
        let st = al_at(b, 2);
        let eff_ret = xan_unwrap_single_val(ret_k);
        let guarded_ret_p = (!al_truthy(&(xan_values_kind_p(ret_k))));
        xan_let_ok(
            (c_rr(xan_t18_check_container_ret(rid, rk, ret_k, st, genv, nm.to_string())))(st_r(xan_vc_check_ret_value_ex(rid, tail(c_rr), ret_k, guarded_ret_p, allow_bool_id, head(c_rr), nm.to_string()))),
            (if ens.is_none() { xan_vc_check_ensures_on_brs(tail(brs), ret_k, ens, base_env, genv, nm, allow_bool_id, al_wrap((vc_acc + al_at(st_r, 6))), al_wrap((cert_acc + al_at(st_r, 7)))) } else { (if al_truthy(&(xan_multi_values_kind_p(eff_ret))) { cons(
                None,
                concat("Verification error in ", nm.to_string(), ": ensures is not supported on multi-value (values ...) return")
            ) } else { {
                let res_env_k = (if (al_truthy(&(xan_opt_kind_p(eff_ret))) &&
                    (al_eq(rk, sym("null")) || al_truthy(&(xan_nonnull_validated_kind_p(rk))))) { rk } else { (if (al_truthy(&(xan_union_kind_p(eff_ret))) && (!al_truthy(&(xan_utd_p(rk))))) { rk } else { eff_ret }) });
                let eenv = map_put(base_env, sym("result"), cons(rid, res_env_k));
                xan_let_ok(
                    (sf(
                        xan_vc_prove_preds_on_st(
                            ens,
                            eenv,
                            xan_st_ev_off(st_r),
                            genv,
                            concat("ensures in ", nm.to_string())
                        )
                    ))(),
                    xan_vc_check_ensures_on_brs(tail(brs), ret_k, ens, base_env, genv, nm, allow_bool_id, al_wrap((vc_acc + al_at(sf, 6))), al_wrap((cert_acc + al_at(sf, 7))))
                )
            } }) })
        )
    }
}

/// Progressively assume requires predicates across (env . state) pairs while narrowing non-null (? T) vars.
pub fn xan_vc_assume_preds_ests(preds: Val, ests: Val, genv: Val) -> Val {
    if preds.is_none() {
        cons(true, ests)
    } else {
        xan_let_ok(
            (r(xan_vc_cond_map_ests(head(preds), ests, genv, None, None)))(),
            xan_vc_assume_preds_ests(tail(preds), head(r), genv)
        )
    }
}

/// Evaluate a function's own `requires` clauses as a contract (mode 'off: no guard is assumed and no trap event is
/// logged, since compiled code never runs them), then reset every resulting (env . state) pair to an empty trap-event log
/// in normal mode, so the body (or each --equiv-orig pass) starts from the facts alone and never from a requires event.
pub fn xan_vc_assume_requires_ests(reqs: Val, env0: Val, st: Val, genv: Val) -> Val {
    xan_let_ok(
        (ests(xan_vc_assume_preds_ests(reqs, vec![cons(env0, xan_st_ev_off(st))], genv)))(),
        cons(true, xan_st_ev_reset_ests(ests, None))
    )
}

/// Verify a single typed defun -> (cons t (vec has-spec vc-cnt cert-cnt)) | (cons nil err)
pub fn xan_vc_verify_typed_defun(d: Val, sig: Val, smap: Val, dmap: Val, vmap: Val, fnmap: Val, tsigs: Val, cg: Val, sopmap: Val, tmap: Val, norm_amap: Val) -> Val {
    let nm = al_at(d, 0);
    let pnames = al_at(sig, 0);
    let pkinds = al_at(sig, 1);
    let ret_k = al_at(sig, 2);
    let reqs = al_at(sig, 3);
    let ens = al_at(sig, 4);
    let decs = al_at(sig, 5);
    let is_rec = al_at(sig, 6);
    let in_mut = al_at(sig, 7);
    let fn_tps = al_at(d, 10);
    let fn_eps = al_at(d, 11);
    let bnd = xan_mod_bind_syms(pnames, HashMap::new());
    let ebnd = map_put(bnd, sym("result"), true);
    let c_calls = xan_collect_calls_list(
        reqs,
        fnmap,
        bnd,
        xan_collect_calls_list(ens, fnmap, ebnd, xan_collect_calls_list(decs, fnmap, bnd, None))
    );
    if (al_truthy(&(is_rec)) && al_truthy(&(in_mut))) {
        cons(
            None,
            concat("Verification error in ", nm.to_string(), ": mutually recursive typed function is not supported")
        )
    } else if (al_truthy(&(is_rec)) && decs.is_none() && (!al_truthy(&(xan_has_adt_kind_p(pkinds))))) {
        cons(
            None,
            concat("Verification error in ", nm.to_string(), ": recursive typed function requires (decreases ...) or ADT structural param")
        )
    } else if al_truthy(&(member(nm, c_calls))) {
        cons(
            None,
            concat("Verification error in ", nm.to_string(), ": function cannot call itself (or mutual cycle) inside requires/ensures/decreases")
        )
    } else {
        let st0 = xan_st_init();
        let pv = xan_vc_alloc_params(pnames, pkinds, 0, st0, HashMap::new(), None, None, true);
        let st1 = al_at(pv, 0);
        let env0 = al_at(pv, 1);
        let pids = al_at(pv, 2);
        let adt_ps = al_at(pv, 3);
        let tp_bind = (if fn_tps.is_none() { None } else { xan_bind_fn_tparams(fn_tps, HashMap::new()) });
        let tctx = vec![
            tmap,
            norm_amap,
            tp_bind,
            xan_mod_bind_syms(fn_tps, HashMap::new()),
            xan_mod_bind_syms(fn_eps, HashMap::new())
        ];
        let g_ct = vec![smap, dmap, vmap, fnmap, tsigs, cg, None, pids, None, adt_ps, 0, sopmap, tctx];
        let g0 = vec![smap, dmap, vmap, fnmap, tsigs, cg, nm, pids, None, adt_ps, 0, sopmap, tctx];
        xan_let_ok(
            (req_ests(xan_vc_assume_requires_ests(reqs, env0, st1, g_ct)))(),
            if req_ests.is_none() {
                cons(
                    None,
                    concat("Verification error in ", nm.to_string(), ": requires precondition is unsatisfiable (vacuous contract rejected)")
                )
            } else {
                xan_vc_verify_defun_on_req_sts(d, sig, req_ests, g0, g_ct, decs, ens, ret_k, 0, 0)
            }
        )
    }
}

/// Return true if any parameter kind in a list is an ADT ('data) eligible for structural recursion.
pub fn xan_has_adt_kind_p(ks: Val) -> Val {
    if ks.is_none() {
        None
    } else if (pairp(head(ks)) && al_eq(head(head(ks)), sym("data"))) {
        true
    } else {
        xan_has_adt_kind_p(tail(ks))
    }
}

/// Evaluate entry decreases measures, symbolically run a defun body, and prove ensures over each requires branch.
pub fn xan_vc_verify_defun_on_req_sts(d: Val, sig: Val, req_ests: Val, g0: Val, g_ct: Val, decs: Val, ens: Val, ret_k: Val, vc_acc: Val, cert_acc: Val) -> Val {
    if req_ests.is_none() {
        cons(
            true,
            vec![((!((al_at(sig, 3)).is_none())) || ((!ens.is_none()) || (!decs.is_none()))), vc_acc, cert_acc]
        )
    } else {
        let nm = al_at(d, 0);
        let es = head(req_ests);
        let env0 = head(es);
        let st = tail(es);
        xan_let_ok(
            (mr(
                if (!decs.is_none()) {
                    xan_vc_eval_measures(decs, env0, xan_st_ev_off(st), g_ct, None)
                } else {
                    cons(true, cons(None, st))
                }
            ))(
                st_m0(
                    if decs.is_none() {
                        cons(true, tail(mr))
                    } else {
                        xan_vc_prove_entry_measures(decs, env0, tail(mr), g_ct, nm)
                    }
                ),
                st_m(cons(true, xan_st_ev_restore(st_m0, st)))
            ),
            {
                let cur_decs = head(mr);
                let g1 = vec![
                    al_at(g0, 0),
                    al_at(g0, 1),
                    al_at(g0, 2),
                    al_at(g0, 3),
                    al_at(g0, 4),
                    al_at(g0, 5),
                    al_at(g0, 6),
                    al_at(g0, 7),
                    cur_decs,
                    al_at(g0, 9),
                    0,
                    al_at(g0, 11),
                    al_at(g0, 12)
                ];
                xan_let_ok(
                    (br(xan_vc_eval_progn(al_at(d, 9), env0, st_m, g1, ret_k)))(er(xan_vc_check_ensures_on_brs(br, ret_k, ens, env0, g_ct, nm, xan_vc_bool_nt_id_body_p(al_at(d, 9)), 0, 0))),
                    xan_vc_verify_defun_on_req_sts(d, sig, tail(req_ests), g0, g_ct, decs, ens, ret_k, al_wrap((vc_acc + head(er))), al_wrap((cert_acc + tail(er))))
                )
            }
        )
    }
}

/// Safety check for untyped pure functions (strict fail-closed whitelist: rejects trapping ops,
/// unproved arithmetic/vec/fx ops, bare nullary ADTs, non-values bind, non-exhaustive match,
/// recursion, and calls to typed/contracted functions)
/// Remove shadowed variable names from the untyped safety checker's constant-vector environment.
pub fn xan_del_syms(syms: Val, env: Val) -> Val {
    if syms.is_none() {
        env
    } else {
        xan_del_syms(tail(syms), map_del(env, head(syms)))
    }
}

/// Recognize a constant (f64 <number>) literal form in the untyped safety checker.
pub fn xan_untyped_f64_lit_p(e: Val) -> Val {
    if pairp(e) {
        if al_truthy(&(xan_proper_list_p(e))) {
            (al_eq(head(e), sym("f64")) && ((xan_proper_list_len(tail(e)) == 1) && numberp(head(tail(e)))))
        } else {
            None
        }
    } else {
        None
    }
}

/// Verify a compile-time constant vector element satisfies its typed-vector domain in untyped code.
pub fn xan_untyped_elem_const_ok_p(vt: Val, e: Val) -> Val {
    if al_eq(vt, sym("u8vec")) {
        (numberp(e) && ((e >= 0) && (e <= 255)))
    } else if al_eq(vt, sym("i32vec")) {
        (numberp(e) && ((e >= xan_i32_min()) && (e <= xan_i32_max())))
    } else if al_eq(vt, sym("i64vec")) {
        (numberp(e) && ((e >= xan_i64_raw_min()) && (e <= xan_i64_raw_max())))
    } else if (al_eq(vt, sym("f32vec")) || al_eq(vt, sym("f64vec"))) {
        (if numberp(e) { true } else { xan_untyped_f64_lit_p(e) })
    } else {
        None
    }
}

/// Verify every constant element in a literal list fits its target typed-vector domain.
pub fn xan_untyped_elem_list_ok_p(vt: Val, xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if al_truthy(&(xan_untyped_elem_const_ok_p(vt, head(xs)))) {
        xan_untyped_elem_list_ok_p(vt, tail(xs))
    } else {
        None
    }
}

/// Return true if a literal is an integer within signed 61-bit fixnum bounds.
pub fn xan_untyped_is_fx_lit(x: Val) -> Val {
    (numberp(x) && ((x >= xan_fx_min()) && (x <= xan_fx_max())))
}

/// Check that every argument in a list is a provably safe integer-constant expression.
pub fn xan_untyped_int_const_list_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if al_truthy(&(xan_untyped_int_const_expr_p(head(xs)))) {
        xan_untyped_int_const_list_p(tail(xs))
    } else {
        None
    }
}

/// Check that an untyped arithmetic expression consists solely of integer constants with non-zero divisors.
pub fn xan_untyped_int_const_expr_p(e: Val) -> Val {
    if numberp(e) {
        true
    } else if (pairp(e) && al_truthy(&(xan_proper_list_p(e))) && symbolp(head(e))) {
        let hd = head(e);
        let args = tail(e);
        let alen = xan_proper_list_len(tail(e));
        if ((al_eq(hd, sym("+")) || al_eq(hd, sym("*"))) && (alen >= 2)) {
            xan_untyped_int_const_list_p(args)
        } else if (al_eq(hd, sym("-")) && ((alen == 1) || (alen == 2))) {
            xan_untyped_int_const_list_p(args)
        } else if ((al_eq(hd, sym("/")) || al_eq(hd, sym("mod"))) &&
            (alen == 2) &&
            numberp(nth(1, args)) &&
            (!(nth(1, args) == 0))) {
            xan_untyped_int_const_expr_p(nth(0, args))
        } else {
            None
        }
    } else {
        None
    }
}

/// Verify that a fixnum operation in untyped code operates on constant fixnums with no overflow or div-by-zero.
pub fn xan_untyped_fx_const_ok_p(op: Val, args: Val) -> Val {
    if (!(xan_proper_list_len(args) == 2)) {
        None
    } else {
        let a = nth(0, args);
        let b = nth(1, args);
        if (!(al_truthy(&(xan_untyped_is_fx_lit(a))) && al_truthy(&(xan_untyped_is_fx_lit(b))))) {
            None
        } else if al_eq(op, sym("fx+")) {
            xan_untyped_is_fx_lit((a + b))
        } else if al_eq(op, sym("fx-")) {
            xan_untyped_is_fx_lit((a - b))
        } else if al_eq(op, sym("fx*")) {
            xan_untyped_is_fx_lit((a * b))
        } else if al_eq(op, sym("fx/")) {
            (if (!(b == 0)) { xan_untyped_is_fx_lit(al_div(a, b)) } else { None })
        } else if al_eq(op, sym("fxmod")) {
            (if (!(b == 0)) { xan_untyped_is_fx_lit(al_mod(a, b)) } else { None })
        } else if (al_eq(op, sym("fx<")) ||
            al_eq(op, sym("fx<=")) ||
            al_eq(op, sym("fx>")) ||
            al_eq(op, sym("fx>=")) ||
            al_eq(op, sym("fx=")) ||
            al_eq(op, sym("fxand")) ||
            al_eq(op, sym("fxor")) ||
            al_eq(op, sym("fxxor"))) {
            true
        } else if al_eq(op, sym("fxshl")) {
            if (b >= 0) {
                (if (b <= 60) { xan_untyped_is_fx_lit((a * xan_pow2_loop(b, 1))) } else { None })
            } else {
                None
            }
        } else if al_eq(op, sym("fxshr")) {
            ((b >= 0) && (b <= 60))
        } else {
            None
        }
    }
}

/// Recognize any i64-vec-*, i32-vec-*, u8-vec-*, f32-vec-*, or f64-vec-* operator name.
pub fn xan_is_typed_vec_op_p(hd: Val) -> Val {
    let s = string_downcase(hd.to_string());
    al_or(
        xan_str_starts_with_p(s, "i64-vec-"),
        || al_or(
            xan_str_starts_with_p(s, "i32-vec-"),
            || al_or(
                xan_str_starts_with_p(s, "u8-vec-"),
                || al_or(xan_str_starts_with_p(s, "f32-vec-"), || xan_str_starts_with_p(s, "f64-vec-"))
            )
        )
    )
}

/// Returns (cons vec-kind len) or nil
pub fn xan_untyped_const_vec_info(expr: Val, env: HashMap<Symbol, Val>) -> Val {
    if symbolp(expr) {
        al_map_get_or(env, expr, None)
    } else if (pairp(expr) && al_truthy(&(xan_proper_list_p(expr))) && symbolp(head(expr))) {
        let hd = head(expr);
        let args = tail(expr);
        if ((al_eq(hd, sym("i64-vec-make")) ||
                al_eq(hd, sym("i32-vec-make")) ||
                al_eq(hd, sym("u8-vec-make")) ||
                al_eq(hd, sym("f32-vec-make")) ||
                al_eq(hd, sym("f64-vec-make"))) &&
            (xan_proper_list_len(args) == 2)) {
            let vt = {
                let __xar_case_k = hd;
                if __xar_case_k == sym("i64-vec-make") {
                    sym("i64vec")
                } else if __xar_case_k == sym("i32-vec-make") {
                    sym("i32vec")
                } else if __xar_case_k == sym("u8-vec-make") {
                    sym("u8vec")
                } else if __xar_case_k == sym("f32-vec-make") {
                    sym("f32vec")
                } else {
                    sym("f64vec")
                }
            };
            let n = nth(0, args);
            let v = nth(1, args);
            if (numberp(n) &&
                (n >= 0) &&
                (n <= xan_vc_vec_cap_for(vt)) &&
                al_truthy(&(xan_untyped_elem_const_ok_p(vt, v)))) {
                cons(vt, n)
            } else {
                None
            }
        } else if ((al_eq(hd, sym("i64-vec-set")) ||
                al_eq(hd, sym("i32-vec-set")) ||
                al_eq(hd, sym("u8-vec-set")) ||
                al_eq(hd, sym("f32-vec-set")) ||
                al_eq(hd, sym("f64-vec-set"))) &&
            (xan_proper_list_len(args) == 3)) {
            let want = {
                let __xar_case_k = hd;
                if __xar_case_k == sym("i64-vec-set") {
                    sym("i64vec")
                } else if __xar_case_k == sym("i32-vec-set") {
                    sym("i32vec")
                } else if __xar_case_k == sym("u8-vec-set") {
                    sym("u8vec")
                } else if __xar_case_k == sym("f32-vec-set") {
                    sym("f32vec")
                } else {
                    sym("f64vec")
                }
            };
            let vi = xan_untyped_const_vec_info(head(args), env);
            if ((!vi.is_none()) && al_eq(head(vi), want)) {
                vi
            } else {
                None
            }
        } else if ((al_eq(hd, sym("i64-vec-from-list")) ||
                al_eq(hd, sym("i32-vec-from-list")) ||
                al_eq(hd, sym("u8-vec-from-list")) ||
                al_eq(hd, sym("f32-vec-from-list")) ||
                al_eq(hd, sym("f64-vec-from-list"))) &&
            (xan_proper_list_len(args) == 1)) {
            let vt = {
                let __xar_case_k = hd;
                if __xar_case_k == sym("i64-vec-from-list") {
                    sym("i64vec")
                } else if __xar_case_k == sym("i32-vec-from-list") {
                    sym("i32vec")
                } else if __xar_case_k == sym("u8-vec-from-list") {
                    sym("u8vec")
                } else if __xar_case_k == sym("f32-vec-from-list") {
                    sym("f32vec")
                } else {
                    sym("f64vec")
                }
            };
            let a = head(args);
            let els = (if (pairp(a) && al_eq(head(a), sym("quote")) && al_truthy(&(xan_proper_list_p(head(tail(a)))))) { head(tail(a)) } else { (if (pairp(a) && al_eq(head(a), sym("list")) && al_truthy(&(xan_proper_list_p(tail(a))))) { tail(a) } else { sym("bad") }) });
            if ((!(al_eq(els, sym("bad")))) &&
                (xan_proper_list_len(els) <= xan_vc_vec_cap_for(vt)) &&
                al_truthy(&(xan_untyped_elem_list_ok_p(vt, els)))) {
                cons(vt, xan_proper_list_len(els))
            } else {
                None
            }
        } else if ((al_eq(hd, sym("i32-vec-add")) ||
                al_eq(hd, sym("f32-vec-add")) ||
                al_eq(hd, sym("f64-vec-add"))) &&
            (xan_proper_list_len(args) == 2)) {
            let want = {
                let __xar_case_k = hd;
                if __xar_case_k == sym("i32-vec-add") {
                    sym("i32vec")
                } else if __xar_case_k == sym("f32-vec-add") {
                    sym("f32vec")
                } else {
                    sym("f64vec")
                }
            };
            let v1 = xan_untyped_const_vec_info(nth(0, args), env);
            let v2 = xan_untyped_const_vec_info(nth(1, args), env);
            if ((!v1.is_none()) &&
                (!v2.is_none()) &&
                al_eq(head(v1), want) &&
                al_eq(head(v2), want) &&
                (tail(v1) == tail(v2))) {
                v1
            } else {
                None
            }
        } else if ((al_eq(hd, sym("f32-vec-scale")) || al_eq(hd, sym("f64-vec-scale"))) &&
            (xan_proper_list_len(args) == 2)) {
            let want = (if al_eq(hd, sym("f32-vec-scale")) { sym("f32vec") } else { sym("f64vec") });
            let vi = xan_untyped_const_vec_info(nth(0, args), env);
            let k = nth(1, args);
            if ((!vi.is_none()) && al_eq(head(vi), want) && al_truthy(&(xan_untyped_f64_lit_p(k)))) {
                vi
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

/// Require untyped match expressions to include at least one unguarded irrefutable catch-all clause.
pub fn xan_untyped_match_has_catchall_p(cls: Val, vmap: Val) -> Val {
    if cls.is_none() {
        None
    } else {
        let sr = xan_split_match_clause(head(cls));
        if (al_truthy(&(al_at(sr, 0))) &&
            (!(al_truthy(&(al_at(sr, 2))))) &&
            al_truthy(&(xan_pat_irrefutable_p(al_at(sr, 1), vmap)))) {
            true
        } else {
            xan_untyped_match_has_catchall_p(tail(cls), vmap)
        }
    }
}

/// Run the fail-closed untyped safety whitelist across a sequence of expressions.
pub fn xan_untyped_safety_list(xs: Val, bvars: Val, env: Val, tsigs: Val, vmap: Val, sopmap: Val, fnmap: Val, ctx: Val) -> Val {
    if xs.is_none() {
        cons(true, None)
    } else {
        xan_let_ok(
            (r(xan_untyped_safety_expr(head(xs), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
            xan_untyped_safety_list(tail(xs), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        )
    }
}

/// Audit untyped let/let*/par-let bindings while tracking statically known constant-vector lengths.
pub fn xan_untyped_safety_binds(bs: Val, bvars: Val, out_bvars: Val, env: Val, out_env: Val, seq_p: Val, tsigs: Val, vmap: Val, sopmap: Val, fnmap: Val, ctx: Val) -> Val {
    if bs.is_none() {
        cons(true, cons(out_bvars, out_env))
    } else {
        let b = head(bs);
        let lp = xan_let_lhs_parts(head(b));
        let nm = head(lp);
        let ty = tail(lp);
        let rhs = head(tail(b));
        let cur_bv = (if al_truthy(&(seq_p)) { out_bvars } else { bvars });
        let cur_env = (if al_truthy(&(seq_p)) { out_env } else { env });
        xan_let_ok(
            (r(xan_untyped_safety_expr(rhs, cur_bv, cur_env, tsigs, vmap, sopmap, fnmap, ctx)))(),
            {
                let vi = xan_untyped_const_vec_info(rhs, cur_env);
                let want = (if al_truthy(&(ty)) { xan_type_kind(ty, None, None, None) } else { None });
                let got = (if (!vi.is_none()) { head(vi) } else { (if stringp(rhs) { sym("str") } else { (if (rhs.is_none() || al_eq(rhs, true)) { sym("bool") } else { (if al_truthy(&(xan_untyped_int_const_expr_p(rhs))) { sym("int") } else { None }) }) }) });
                let nbv = map_put(out_bvars, nm, true);
                let nenv = (if (!vi.is_none()) { map_put(out_env, nm, vi) } else { map_del(out_env, nm) });
                if (al_truthy(&(ty)) &&
                    (!(al_eq(want, sym("any")) ||
                        (al_truthy(&(want)) && al_truthy(&(got)) && al_truthy(&(xan_kind_compat_p(got, want))))))) {
                    cons(None, concat("Cannot verify typed let binding ", nm.to_string(), " in untyped ", ctx))
                } else {
                    xan_untyped_safety_binds(tail(bs), bvars, nbv, env, nenv, seq_p, tsigs, vmap, sopmap, fnmap, ctx)
                }
            }
        )
    }
}

/// Fail an untyped-function safety audit with a "Safety error in untyped <ctx>: <msg>" Result.
// local
fn xan_us_fail(ctx: Val, msg: Val) -> Val {
    cons(None, concat("Safety error in untyped ", ctx, ": ", msg))
}

/// Strict fail-closed safety checker for untyped pure functions, rejecting trapping ops, recursion, and typed-callee calls.
pub fn xan_untyped_safety_expr(expr: Val, bvars: Val, env: Val, tsigs: Val, vmap: Val, sopmap: Val, fnmap: Val, ctx: Val) -> Val {
    if (numberp(expr) || stringp(expr) || expr.is_none() || al_eq(expr, true) || vecp(expr)) {
        cons(true, None)
    } else if symbolp(expr) {
        if bvars.contains_key(expr) {
            cons(true, None)
        } else if vmap.contains_key(expr) {
            xan_us_fail(ctx, concat("nullary/ADT constructor '", expr.to_string(), "' cannot be used bare in expression position"))
        } else {
            xan_us_fail(ctx, concat("unbound or unverified symbol '", expr.to_string(), "'"))
        }
    } else if (!pairp(expr)) {
        xan_us_fail(ctx, "unsupported literal value")
    } else if (!al_truthy(&(xan_proper_list_p(expr)))) {
        xan_us_fail(ctx, "improper list expression")
    } else {
        let hd = head(expr);
        let args = tail(expr);
        let alen = xan_proper_list_len(args);
        if (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit"))) {
            cons(true, None)
        } else if al_eq(hd, sym("__xan_float")) {
            xan_us_fail(ctx, "unsupported float literal syntax in Alien")
        } else if (al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) {
            xan_let_ok(
                (br(xan_untyped_safety_binds(head(args), bvars, bvars, env, env, al_eq(hd, sym("let*")), tsigs, vmap, sopmap, fnmap, ctx)))(),
                xan_untyped_safety_list(tail(args), head(br), tail(br), tsigs, vmap, sopmap, fnmap, ctx)
            )
        } else if (al_eq(hd, sym("bind")) || al_eq(hd, sym("mv-let"))) {
            let raw_vars = head(args);
            let prod = head(tail(args));
            let body = tail(tail(args));
            xan_let_ok(
                (bv(xan_parse_bind_specs(raw_vars, concat(hd.to_string(), " in ", ctx))))(),
                (if al_truthy(&(al_at(bv, 2))) { xan_us_fail(ctx, concat("typed ", hd.to_string(), " binders require type annotations on enclosing function")) } else { (if (!(pairp(prod) &&
                    al_eq(head(prod), sym("values")) &&
                    al_truthy(&(xan_proper_list_p(prod))) &&
                    (xan_proper_list_len(al_at(bv, 0)) == xan_proper_list_len(tail(prod))))) { xan_us_fail(ctx, concat(hd.to_string(), " requires (values ...) producer with matching arity")) } else { xan_let_ok(
                    (pr(xan_untyped_safety_list(tail(prod), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
                    xan_untyped_safety_list(body, xan_mod_bind_syms(al_at(bv, 0), bvars), xan_del_syms(al_at(bv, 0), env), tsigs, vmap, sopmap, fnmap, ctx)
                ) }) })
            )
        } else if (al_eq(hd, sym("if")) && ((alen == 2) || (alen == 3))) {
            xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        } else if ((al_eq(hd, sym("progn")) || al_eq(hd, sym("with-arena"))) && (alen >= 1)) {
            xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        } else if (al_eq(hd, sym("and")) || al_eq(hd, sym("or"))) {
            xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        } else if (al_eq(hd, sym("not")) && (alen == 1)) {
            xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        } else if al_eq(hd, sym("cond")) {
            xan_untyped_safety_cond(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        } else if (al_eq(hd, sym("case")) && (alen >= 2)) {
            xan_let_ok(
                (ccr(xan_case_validate_clauses(tail(args), None, None)))(sr(xan_untyped_safety_expr(head(args), bvars, env, tsigs, vmap, sopmap, fnmap, ctx))),
                xan_untyped_safety_case(tail(args), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
            )
        } else if (al_eq(hd, sym("match")) && (alen >= 2)) {
            if (!(al_truthy(&(xan_untyped_match_has_catchall_p(tail(args), vmap))))) {
                xan_us_fail(ctx, "match requires an unconditional wildcard/variable catch-all clause")
            } else {
                xan_let_ok(
                    (sr(xan_untyped_safety_expr(head(args), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
                    xan_untyped_safety_match(tail(args), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
                )
            }
        } else if tsigs.contains_key(hd) {
            let sig = tsigs.get(hd);
            if ((al_at(sig, 0)).is_none() &&
                (al_at(sig, 3)).is_none() &&
                (al_at(sig, 8)).is_none() &&
                (alen == 0)) {
                cons(true, None)
            } else {
                xan_us_fail(ctx, concat("cannot call typed/contracted function '", hd.to_string(), "' from untyped function (add type annotations to caller)"))
            }
        } else if ((al_eq(hd, sym("null")) ||
                al_eq(hd, sym("pairp")) ||
                al_eq(hd, sym("numberp")) ||
                al_eq(hd, sym("fixnump")) ||
                al_eq(hd, sym("stringp")) ||
                al_eq(hd, sym("symbolp")) ||
                al_eq(hd, sym("vecp")) ||
                al_eq(hd, sym("pvecp")) ||
                al_eq(hd, sym("mapp")) ||
                al_eq(hd, sym("pidp")) ||
                al_eq(hd, sym("f64p")) ||
                al_eq(hd, sym("slicep")) ||
                al_eq(hd, sym("strbufp")) ||
                al_eq(hd, sym("ext-bytes-p")) ||
                al_eq(hd, sym("mut-bytes-p")) ||
                al_eq(hd, sym("functionp")) ||
                al_eq(hd, sym("i64-vecp")) ||
                al_eq(hd, sym("f64-vecp")) ||
                al_eq(hd, sym("f32-vecp")) ||
                al_eq(hd, sym("i32-vecp")) ||
                al_eq(hd, sym("u8-vecp")) ||
                al_eq(hd, sym("str"))) &&
            (alen == 1)) {
            xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        } else if ((al_eq(hd, sym("equal")) || al_eq(hd, sym("cons"))) && (alen == 2)) {
            xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        } else if (al_eq(hd, sym("list")) || al_eq(hd, sym("vec"))) {
            xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        } else if (al_eq(hd, sym("map")) && (al_mod(alen, 2) == 0)) {
            xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        } else if ((al_eq(hd, sym("make-map")) || al_eq(hd, sym("pvec-empty"))) && (alen == 0)) {
            cons(true, None)
        } else if (al_eq(hd, sym("f64")) && (alen == 1) && numberp(head(args))) {
            cons(true, None)
        } else if (al_eq(hd, sym("fx+")) ||
            al_eq(hd, sym("fx-")) ||
            al_eq(hd, sym("fx*")) ||
            al_eq(hd, sym("fx/")) ||
            al_eq(hd, sym("fxmod")) ||
            al_eq(hd, sym("fx<")) ||
            al_eq(hd, sym("fx<=")) ||
            al_eq(hd, sym("fx>")) ||
            al_eq(hd, sym("fx>=")) ||
            al_eq(hd, sym("fx=")) ||
            al_eq(hd, sym("fxand")) ||
            al_eq(hd, sym("fxor")) ||
            al_eq(hd, sym("fxxor")) ||
            al_eq(hd, sym("fxshl")) ||
            al_eq(hd, sym("fxshr"))) {
            if al_truthy(&(xan_untyped_fx_const_ok_p(hd, args))) {
                xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
            } else {
                xan_us_fail(ctx, concat("unprovable fixnum bounds/overflow in (", hd.to_string(), " ...)"))
            }
        } else if (al_eq(hd, sym("+")) ||
            al_eq(hd, sym("-")) ||
            al_eq(hd, sym("*")) ||
            al_eq(hd, sym("/")) ||
            al_eq(hd, sym("mod"))) {
            if al_truthy(&(xan_untyped_int_const_expr_p(expr))) {
                xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
            } else {
                xan_us_fail(ctx, concat("unprovable integer operands/divisor in (", hd.to_string(), " ...)"))
            }
        } else if (al_eq(hd, sym("<")) ||
            al_eq(hd, sym("<=")) ||
            al_eq(hd, sym(">")) ||
            al_eq(hd, sym(">=")) ||
            al_eq(hd, sym("="))) {
            if ((alen == 2) && al_truthy(&(xan_untyped_int_const_list_p(args)))) {
                xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
            } else {
                xan_us_fail(ctx, concat("unprovable integer comparison in (", hd.to_string(), " ...)"))
            }
        } else if (al_eq(hd, sym("eq")) && (alen == 2)) {
            let a = nth(0, args);
            let b = nth(1, args);
            if ((pairp(a) && al_eq(head(a), sym("quote")) && symbolp(head(tail(a)))) ||
                (pairp(b) && al_eq(head(b), sym("quote")) && symbolp(head(tail(b)))) ||
                a.is_none() ||
                b.is_none() ||
                al_eq(a, true) ||
                al_eq(b, true) ||
                al_truthy(&(xan_untyped_is_fx_lit(a))) ||
                al_truthy(&(xan_untyped_is_fx_lit(b)))) {
                xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
            } else {
                xan_us_fail(ctx, "eq on potentially heap/bigint values")
            }
        } else {
            xan_untyped_safety_ops(hd, args, alen, expr, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        }
    }
}

/// Untyped safety audit of typed vector ops (constant caps, kinds and bounds) and arity-checked untyped user calls,
/// failing closed on every other unverified or potentially trapping op.
pub fn xan_untyped_safety_ops(hd: Val, args: Val, alen: Val, expr: Val, bvars: Val, env: Val, tsigs: Val, vmap: Val, sopmap: Val, fnmap: Val, ctx: Val) -> Val {
    if (al_eq(hd, sym("i64-vec-make")) ||
        al_eq(hd, sym("i32-vec-make")) ||
        al_eq(hd, sym("u8-vec-make")) ||
        al_eq(hd, sym("f32-vec-make")) ||
        al_eq(hd, sym("f64-vec-make"))) {
        let vt = {
            let __xar_case_k = hd;
            if __xar_case_k == sym("i64-vec-make") {
                sym("i64vec")
            } else if __xar_case_k == sym("i32-vec-make") {
                sym("i32vec")
            } else if __xar_case_k == sym("u8-vec-make") {
                sym("u8vec")
            } else if __xar_case_k == sym("f32-vec-make") {
                sym("f32vec")
            } else {
                sym("f64vec")
            }
        };
        if ((alen == 2) &&
            numberp(nth(0, args)) &&
            (nth(0, args) >= 0) &&
            (nth(0, args) <= xan_vc_vec_cap_for(vt)) &&
            al_truthy(&(xan_untyped_elem_const_ok_p(vt, nth(1, args))))) {
            xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        } else {
            xan_us_fail(ctx, concat("unprovable cap/element domain in ", hd.to_string()))
        }
    } else if (al_eq(hd, sym("i64-vec-from-list")) ||
        al_eq(hd, sym("i32-vec-from-list")) ||
        al_eq(hd, sym("u8-vec-from-list")) ||
        al_eq(hd, sym("f32-vec-from-list")) ||
        al_eq(hd, sym("f64-vec-from-list"))) {
        if (!((xan_untyped_const_vec_info(expr, env)).is_none())) {
            xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        } else {
            xan_us_fail(ctx, concat("unprovable literal list/domain in ", hd.to_string()))
        }
    } else if (al_eq(hd, sym("i64-vec-len")) ||
        al_eq(hd, sym("i32-vec-len")) ||
        al_eq(hd, sym("u8-vec-len")) ||
        al_eq(hd, sym("f32-vec-len")) ||
        al_eq(hd, sym("f64-vec-len")) ||
        al_eq(hd, sym("i64-vec-sum")) ||
        al_eq(hd, sym("i32-vec-sum")) ||
        al_eq(hd, sym("u8-vec-sum")) ||
        al_eq(hd, sym("f32-vec-sum")) ||
        al_eq(hd, sym("f64-vec-sum"))) {
        let want = {
            let __xar_case_k = hd;
            if __xar_case_k == sym("i64-vec-len") || __xar_case_k == sym("i64-vec-sum") {
                sym("i64vec")
            } else if __xar_case_k == sym("i32-vec-len") || __xar_case_k == sym("i32-vec-sum") {
                sym("i32vec")
            } else if __xar_case_k == sym("u8-vec-len") || __xar_case_k == sym("u8-vec-sum") {
                sym("u8vec")
            } else if __xar_case_k == sym("f32-vec-len") || __xar_case_k == sym("f32-vec-sum") {
                sym("f32vec")
            } else {
                sym("f64vec")
            }
        };
        let vi = (if (alen == 1) { xan_untyped_const_vec_info(nth(0, args), env) } else { None });
        if ((!vi.is_none()) && al_eq(head(vi), want)) {
            xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        } else {
            xan_us_fail(ctx, concat("unprovable vector type in ", hd.to_string()))
        }
    } else if (al_eq(hd, sym("i64-vec-ref")) ||
        al_eq(hd, sym("i32-vec-ref")) ||
        al_eq(hd, sym("u8-vec-ref")) ||
        al_eq(hd, sym("f32-vec-ref")) ||
        al_eq(hd, sym("f64-vec-ref"))) {
        let want = {
            let __xar_case_k = hd;
            if __xar_case_k == sym("i64-vec-ref") {
                sym("i64vec")
            } else if __xar_case_k == sym("i32-vec-ref") {
                sym("i32vec")
            } else if __xar_case_k == sym("u8-vec-ref") {
                sym("u8vec")
            } else if __xar_case_k == sym("f32-vec-ref") {
                sym("f32vec")
            } else {
                sym("f64vec")
            }
        };
        let vi = (if (alen == 2) { xan_untyped_const_vec_info(nth(0, args), env) } else { None });
        let idx = (if (alen == 2) { nth(1, args) } else { None });
        if ((!vi.is_none()) && al_eq(head(vi), want) && numberp(idx) && (idx >= 0) && (idx < tail(vi))) {
            xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        } else {
            xan_us_fail(ctx, concat("unprovable kind/bounds in ", hd.to_string()))
        }
    } else if (al_eq(hd, sym("i64-vec-set")) ||
        al_eq(hd, sym("i32-vec-set")) ||
        al_eq(hd, sym("u8-vec-set")) ||
        al_eq(hd, sym("f32-vec-set")) ||
        al_eq(hd, sym("f64-vec-set"))) {
        let want = {
            let __xar_case_k = hd;
            if __xar_case_k == sym("i64-vec-set") {
                sym("i64vec")
            } else if __xar_case_k == sym("i32-vec-set") {
                sym("i32vec")
            } else if __xar_case_k == sym("u8-vec-set") {
                sym("u8vec")
            } else if __xar_case_k == sym("f32-vec-set") {
                sym("f32vec")
            } else {
                sym("f64vec")
            }
        };
        let vi = (if (alen == 3) { xan_untyped_const_vec_info(nth(0, args), env) } else { None });
        let idx = (if (alen == 3) { nth(1, args) } else { None });
        let val = (if (alen == 3) { nth(2, args) } else { None });
        if ((!vi.is_none()) &&
            al_eq(head(vi), want) &&
            numberp(idx) &&
            (idx >= 0) &&
            (idx < tail(vi)) &&
            al_truthy(&(xan_untyped_elem_const_ok_p(want, val)))) {
            xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        } else {
            xan_us_fail(ctx, concat("unprovable kind/bounds/domain in ", hd.to_string()))
        }
    } else if (al_eq(hd, sym("i32-vec-add")) ||
        al_eq(hd, sym("f32-vec-add")) ||
        al_eq(hd, sym("f64-vec-add")) ||
        al_eq(hd, sym("i32-vec-dot")) ||
        al_eq(hd, sym("f32-vec-dot")) ||
        al_eq(hd, sym("f64-vec-dot"))) {
        let want = {
            let __xar_case_k = hd;
            if __xar_case_k == sym("i32-vec-add") || __xar_case_k == sym("i32-vec-dot") {
                sym("i32vec")
            } else if __xar_case_k == sym("f32-vec-add") || __xar_case_k == sym("f32-vec-dot") {
                sym("f32vec")
            } else {
                sym("f64vec")
            }
        };
        let v1 = (if (alen == 2) { xan_untyped_const_vec_info(nth(0, args), env) } else { None });
        let v2 = (if (alen == 2) { xan_untyped_const_vec_info(nth(1, args), env) } else { None });
        if ((!v1.is_none()) &&
            (!v2.is_none()) &&
            al_eq(head(v1), want) &&
            al_eq(head(v2), want) &&
            (tail(v1) == tail(v2))) {
            xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        } else {
            xan_us_fail(ctx, concat("unprovable kind/equal lengths in ", hd.to_string()))
        }
    } else if (al_eq(hd, sym("f32-vec-scale")) || al_eq(hd, sym("f64-vec-scale"))) {
        let want = (if al_eq(hd, sym("f32-vec-scale")) { sym("f32vec") } else { sym("f64vec") });
        let vi = (if (alen == 2) { xan_untyped_const_vec_info(nth(0, args), env) } else { None });
        let k = (if (alen == 2) { nth(1, args) } else { None });
        if ((!vi.is_none()) && al_eq(head(vi), want) && al_truthy(&(xan_untyped_f64_lit_p(k)))) {
            xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        } else {
            xan_us_fail(ctx, concat("unprovable kind/float scalar in ", hd.to_string()))
        }
    } else if al_eq(hd, sym("u8-vec-find")) {
        let vi = (if (alen == 3) { xan_untyped_const_vec_info(nth(0, args), env) } else { None });
        let b = (if (alen == 3) { nth(1, args) } else { None });
        let s = (if (alen == 3) { nth(2, args) } else { None });
        if ((!vi.is_none()) &&
            al_eq(head(vi), sym("u8vec")) &&
            numberp(b) &&
            (b >= 0) &&
            (b <= 255) &&
            numberp(s) &&
            (s >= 0) &&
            (s <= tail(vi))) {
            xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        } else {
            xan_us_fail(ctx, "unprovable kind/bounds in u8-vec-find")
        }
    } else if al_truthy(&(xan_is_typed_vec_op_p(hd))) {
        xan_us_fail(ctx, concat("unverified typed vector op ", hd.to_string()))
    } else if (fnmap.contains_key(hd) &&
        (!tsigs.contains_key(hd)) &&
        (!sopmap.contains_key(hd)) &&
        (!vmap.contains_key(hd))) {
        let fd = fnmap.get(hd);
        let want_n = xan_proper_list_len(al_at(fd, 1));
        if al_truthy(&(al_at(fd, 12))) {
            xan_us_fail(ctx, concat("cannot call variadic &rest function ", hd.to_string()))
        } else if (!(alen == want_n)) {
            xan_us_fail(ctx, concat("arity mismatch calling ", hd.to_string()))
        } else {
            xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        }
    } else {
        xan_us_fail(ctx, concat("unverified or potentially trapping op (", hd.to_string(), " ...) requires type annotations"))
    }
}

/// Audit all cond clauses under the untyped safety whitelist.
pub fn xan_untyped_safety_cond(cls: Val, bvars: Val, env: Val, tsigs: Val, vmap: Val, sopmap: Val, fnmap: Val, ctx: Val) -> Val {
    if cls.is_none() {
        cons(true, None)
    } else {
        xan_let_ok(
            (r(xan_untyped_safety_list(head(cls), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
            xan_untyped_safety_cond(tail(cls), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        )
    }
}

/// Audit all case branch bodies under the untyped safety whitelist.
pub fn xan_untyped_safety_case(cls: Val, bvars: Val, env: Val, tsigs: Val, vmap: Val, sopmap: Val, fnmap: Val, ctx: Val) -> Val {
    if cls.is_none() {
        cons(true, None)
    } else {
        xan_let_ok(
            (r(xan_untyped_safety_list(tail(head(cls)), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
            xan_untyped_safety_case(tail(cls), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        )
    }
}

/// Audit match :when guards and bodies under the untyped safety whitelist while tracking shadowed pattern variables.
pub fn xan_untyped_safety_match(cls: Val, bvars: Val, env: Val, tsigs: Val, vmap: Val, sopmap: Val, fnmap: Val, ctx: Val) -> Val {
    if cls.is_none() {
        cons(true, None)
    } else {
        let sr = xan_split_match_clause(head(cls));
        let pvars = xan_pat_var_list(al_at(sr, 1), vmap, None);
        let bv1 = xan_mod_bind_syms(pvars, bvars);
        let env1 = xan_del_syms(pvars, env);
        xan_let_ok(
            (gr(
                if al_truthy(&(al_at(sr, 2))) {
                    xan_untyped_safety_expr(al_at(sr, 3), bv1, env1, tsigs, vmap, sopmap, fnmap, ctx)
                } else {
                    cons(true, None)
                }
            ))(br(xan_untyped_safety_list(al_at(sr, 4), bv1, env1, tsigs, vmap, sopmap, fnmap, ctx))),
            xan_untyped_safety_match(tail(cls), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        )
    }
}

/// Verify a law / bidi-law / verify-theorem
pub fn xan_vc_verify_law(law_form: Val, smap: Val, dmap: Val, vmap: Val, fnmap: Val, tsigs: Val, cg: Val, sopmap: Val, tmap: Val, norm_amap: Val) -> Val {
    let lnm = nth(1, law_form);
    let lvars = nth(2, law_form);
    let lhs = nth(3, law_form);
    let rhs = nth(4, law_form);
    if al_truthy(&(xan_k_check_poly_law(lvars, lhs, rhs))) {
        cons(true, cons(1, 1))
    } else {
        let pkinds = xan_repeat_kind(xan_proper_list_len(lvars), sym("int"), None);
        let st0 = xan_st_init();
        let pv = xan_vc_alloc_params(lvars, pkinds, 0, st0, HashMap::new(), None, None, None);
        let st1 = al_at(pv, 0);
        let env0 = al_at(pv, 1);
        let tctx = vec![tmap, norm_amap, None, HashMap::new(), HashMap::new()];
        let g0 = vec![smap, dmap, vmap, fnmap, tsigs, cg, None, al_at(pv, 2), None, None, 0, sopmap, tctx];
        xan_let_ok(
            (sf(
                xan_vc_prove_pred(
                    vec![sym("equal"), lhs, rhs],
                    env0,
                    xan_st_ev_off(st1),
                    g0,
                    concat("law ", lnm.to_string())
                )
            ))(),
            cons(true, cons(al_at(sf, 6), al_at(sf, 7)))
        )
    }
}

/// Build a list repeating a single semantic kind n times (for universally quantified law variables).
pub fn xan_repeat_kind(n: Val, k: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xan_repeat_kind(al_wrap((n - 1)), k, cons(k, acc))
    }
}

/// Return true if any element in a parameter-type list carries an explicit type annotation.
pub fn xan_has_any_nonnull_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (!head(xs).is_none()) {
        true
    } else {
        xan_has_any_nonnull_p(tail(xs))
    }
}

/// Bind a function's explicit type parameters to distinct opaque (tparam . sym) kinds for parametric verification.
pub fn xan_bind_fn_tparams(tps: Val, m: Val) -> Val {
    if tps.is_none() {
        m
    } else {
        xan_bind_fn_tparams(tail(tps), map_put(m, head(tps), cons(sym("tparam"), head(tps))))
    }
}

/// Resolve every parameter type annotation in a typed signature under a type-parameter binding map.
pub fn xan_typed_param_kinds_in(ptypes: Val, smap: Val, dmap: Val, tp_bind: Val, acc: Val) -> Val {
    if ptypes.is_none() {
        cons(true, reverse(acc))
    } else {
        let k = xan_type_kind(head(ptypes), smap, dmap, tp_bind);
        if k.is_none() {
            cons(None, None)
        } else {
            xan_typed_param_kinds_in(tail(ptypes), smap, dmap, tp_bind, cons(k, acc))
        }
    }
}

/// Build typed signatures table for all fully-typed pure defuns (reject partially-typed signatures and pure future types!)
/// Build a typed signature vector for a defun; when allow-eff-p is true, also builds signatures for typed !e functions.
pub fn xan_try_build_tsig_core(d: Val, smap: Val, dmap: Val, recursion: Val, allow_eff_p: Val) -> Val {
    let nm = al_at(d, 0);
    let pnames = al_at(d, 1);
    let ptypes = al_at(d, 2);
    let ret_ty = al_at(d, 3);
    let cap_mode = al_at(d, 4);
    let reqs = al_at(d, 6);
    let ens = al_at(d, 7);
    let decs = al_at(d, 8);
    let fn_tps = al_at(d, 10);
    let fn_eps = al_at(d, 11);
    let has_c = ((!reqs.is_none()) || ((!ens.is_none()) || (!decs.is_none())));
    let has_t = if (!ret_ty.is_none()) {
        true
    } else {
        al_or(xan_has_any_nonnull_p(ptypes), || ((!fn_tps.is_none()) || (!fn_eps.is_none())))
    };
    if (((!al_truthy(&(allow_eff_p))) && al_eq(cap_mode, sym("effect"))) ||
        (!(al_truthy(&(has_c)) || al_truthy(&(has_t))))) {
        cons(true, None)
    } else if al_truthy(&(al_at(d, 12))) {
        cons(
            None,
            concat("Verification error in ", nm.to_string(), ": variadic &rest function is not modeled in pure verification (fails closed)")
        )
    } else if (((!ret_ty.is_none()) &&
            al_truthy(&(xan_type_mentions_future_p(ret_ty, smap, dmap, HashMap::new())))) ||
        al_truthy(&(xan_type_list_mentions_future_p(ptypes, smap, dmap, HashMap::new())))) {
        cons(
            None,
            concat("Verification error in ", nm.to_string(), ": future / (future T) is impure concurrency and fails closed in pure verification")
        )
    } else {
        let tp_bind = (if fn_tps.is_none() { None } else { xan_bind_fn_tparams(fn_tps, HashMap::new()) });
        let ret_k = (if ret_ty.is_none() { None } else { xan_type_kind(ret_ty, smap, dmap, tp_bind) });
        let pkr = xan_typed_param_kinds_in(ptypes, smap, dmap, tp_bind, None);
        if (ret_k.is_none() || head(pkr).is_none()) {
            cons(
                None,
                concat("Verification error in ", nm.to_string(), ": cannot verify contract or partially-typed/unmodeled signature")
            )
        } else {
            let kind = recursion.get(nm);
            cons(
                true,
                vec![
                    pnames,
                    tail(pkr),
                    ret_k,
                    reqs,
                    ens,
                    decs,
                    (al_eq(kind, sym("self")) || al_eq(kind, sym("mutual"))),
                    al_eq(kind, sym("mutual")),
                    fn_tps,
                    ptypes,
                    ret_ty
                ]
            )
        }
    }
}

/// Build a typed signature vector for a pure defun, skipping effectful and untyped functions.
pub fn xan_try_build_tsig(d: Val, smap: Val, dmap: Val, recursion: Val) -> Val {
    xan_try_build_tsig_core(d, smap, dmap, recursion, None)
}

/// Build the verified typed-signature table for all fully-typed pure defuns, rejecting partially-typed signatures.
pub fn xan_build_tsigs(defuns: Val, smap: Val, dmap: Val, recursion: Val, tsigs: Val) -> Val {
    if defuns.is_none() {
        cons(true, tsigs)
    } else {
        let d = head(defuns);
        xan_let_ok(
            (r(xan_try_build_tsig(d, smap, dmap, recursion)))(),
            {
                let tsigs1 = (if r.is_none() { tsigs } else { map_put(tsigs, al_at(d, 0), r) });
                xan_build_tsigs(tail(defuns), smap, dmap, recursion, tsigs1)
            }
        )
    }
}

/// Audit all pure defuns for purity, caps, hygiene, typed bind/lambda, and match exhaustiveness (and validate typed bind/lambda in effectful bodies).
pub fn xan_audit_all_defuns(defuns: Val, allowed: Val, effects: Val, dmap: Val, smap: Val, vmap: Val, tmap: Val, norm_amap: Val) -> Val {
    if defuns.is_none() {
        cons(true, None)
    } else {
        let d = head(defuns);
        let nm = al_at(d, 0);
        let cap_mode = al_at(d, 4);
        let name = nm.to_string();
        let tctx = vec![
            tmap,
            norm_amap,
            xan_mod_bind_syms(al_at(d, 10), HashMap::new()),
            xan_mod_bind_syms(al_at(d, 11), HashMap::new())
        ];
        if al_eq(cap_mode, sym("effect")) {
            xan_let_ok(
                (_er(xan_audit_eff_expr_list(al_at(d, 9), xan_mod_bind_syms(al_at(d, 1), HashMap::new()), tctx, name)))(),
                xan_audit_all_defuns(tail(defuns), allowed, effects, dmap, smap, vmap, tmap, norm_amap)
            )
        } else if al_truthy(&(al_at(d, 12))) {
            cons(
                None,
                concat("Verification error in ", name, ": variadic &rest function is not modeled in pure verification (fails closed)")
            )
        } else {
            let bnd = xan_mod_bind_syms(al_at(d, 1), HashMap::new());
            let reqs = al_at(d, 6);
            let ens = al_at(d, 7);
            let decs = al_at(d, 8);
            let empty = cons(true, None);
            xan_let_ok(
                (r1(
                    if reqs.is_none() {
                        empty
                    } else {
                        xan_audit_expr_list(
                            reqs,
                            bnd,
                            concat("requires of ", name),
                            allowed,
                            effects,
                            dmap,
                            smap,
                            vmap,
                            tctx
                        )
                    }
                ))(
                    r2(
                        if ens.is_none() {
                            empty
                        } else {
                            xan_audit_expr_list(
                                ens,
                                map_put(bnd, sym("result"), true),
                                concat("ensures of ", name),
                                allowed,
                                effects,
                                dmap,
                                smap,
                                vmap,
                                tctx
                            )
                        }
                    ),
                    r3(
                        if decs.is_none() {
                            empty
                        } else {
                            xan_audit_expr_list(
                                decs,
                                bnd,
                                concat("decreases of ", name),
                                allowed,
                                effects,
                                dmap,
                                smap,
                                vmap,
                                tctx
                            )
                        }
                    ),
                    r4(xan_audit_expr_list(al_at(d, 9), bnd, name, allowed, effects, dmap, smap, vmap, tctx))
                ),
                xan_audit_all_defuns(tail(defuns), allowed, effects, dmap, smap, vmap, tmap, norm_amap)
            )
        }
    }
}

/// Audit all top-level law/bidi-law/verify-theorem forms for duplicate names, purity, and hygiene.
pub fn xan_audit_all_laws(laws: Val, allowed: Val, effects: Val, dmap: Val, smap: Val, vmap: Val, seen: Val, tmap: Val, norm_amap: Val) -> Val {
    if laws.is_none() {
        cons(true, None)
    } else {
        let f = head(laws);
        let name = nth(1, f);
        let lnm = name.to_string();
        let bnd = xan_mod_bind_syms(nth(2, f), HashMap::new());
        let tctx = vec![tmap, norm_amap, HashMap::new(), HashMap::new()];
        if seen.contains_key(name) {
            cons(None, concat("Duplicate law name '", lnm, "'"))
        } else {
            xan_let_ok(
                (r1(xan_audit_expr(nth(3, f), bnd, concat("law ", lnm), allowed, effects, dmap, smap, vmap, tctx)))(r2(xan_audit_expr(nth(4, f), bnd, concat("law ", lnm), allowed, effects, dmap, smap, vmap, tctx))),
                xan_audit_all_laws(tail(laws), allowed, effects, dmap, smap, vmap, map_put(seen, name, true), tmap, norm_amap)
            )
        }
    }
}

/// Verify every pure defun (full certifying VC verification for typed defuns; fail-closed whitelist for untyped).
pub fn xan_verify_all_defuns(defuns: Val, smap: Val, dmap: Val, vmap: Val, fnmap: Val, tsigs: Val, cg: Val, sopmap: Val, recursion: Val, tmap: Val, norm_amap: Val, specs: Val, vcs: Val, certs: Val) -> Val {
    if defuns.is_none() {
        cons(true, vec![specs, vcs, certs])
    } else {
        let d = head(defuns);
        let nm = al_at(d, 0);
        let cap_mode = al_at(d, 4);
        if al_eq(cap_mode, sym("effect")) {
            xan_verify_all_defuns(tail(defuns), smap, dmap, vmap, fnmap, tsigs, cg, sopmap, recursion, tmap, norm_amap, specs, vcs, certs)
        } else if tsigs.contains_key(nm) {
            xan_let_ok(
                (res(xan_vc_verify_typed_defun(d, tsigs.get(nm), smap, dmap, vmap, fnmap, tsigs, cg, sopmap, tmap, norm_amap)))(),
                xan_verify_all_defuns(tail(defuns), smap, dmap, vmap, fnmap, tsigs, cg, sopmap, recursion, tmap, norm_amap, (if al_truthy(&(al_at(res, 0))) { al_wrap((specs + 1)) } else { specs }), al_wrap((vcs + al_at(res, 1))), al_wrap((certs + al_at(res, 2))))
            )
        } else {
            let known = recursion.get(nm);
            let outgoing = (if known.is_none() { cg.get(nm) } else { None });
            let direct_self = member(nm, outgoing);
            let next = if (outgoing.is_none() || al_truthy(&(direct_self))) {
                recursion
            } else {
                xan_cg_scan_root(nm, outgoing, cg, recursion)
            };
            let kind = (if known.is_none() { next.get(nm) } else { known });
            if (al_truthy(&(direct_self)) || al_eq(kind, sym("self")) || al_eq(kind, sym("mutual"))) {
                cons(
                    None,
                    concat("Verification error in ", nm.to_string(), ": recursive untyped pure function is not supported (add type annotations and decreases/ADT measure)")
                )
            } else {
                let bvars = xan_mod_bind_syms(al_at(d, 1), HashMap::new());
                xan_let_ok(
                    (sr(xan_untyped_safety_list(al_at(d, 9), bvars, HashMap::new(), tsigs, vmap, sopmap, fnmap, nm.to_string())))(),
                    xan_verify_all_defuns(tail(defuns), smap, dmap, vmap, fnmap, tsigs, cg, sopmap, next, tmap, norm_amap, specs, vcs, certs)
                )
            }
        }
    }
}

/// Verify every law, bidi-law, and verify-theorem via kernel polynomial equality or certifying LIA/CC VCs.
pub fn xan_verify_all_laws(laws: Val, smap: Val, dmap: Val, vmap: Val, fnmap: Val, tsigs: Val, cg: Val, sopmap: Val, tmap: Val, norm_amap: Val, lcnt: Val, vcs: Val, certs: Val) -> Val {
    if laws.is_none() {
        cons(true, vec![lcnt, vcs, certs])
    } else {
        xan_let_ok(
            (vr(xan_vc_verify_law(head(laws), smap, dmap, vmap, fnmap, tsigs, cg, sopmap, tmap, norm_amap)))(),
            xan_verify_all_laws(tail(laws), smap, dmap, vmap, fnmap, tsigs, cg, sopmap, tmap, norm_amap, al_wrap((lcnt + 1)), al_wrap((vcs + head(vr))), al_wrap((certs + tail(vr))))
        )
    }
}

/// Normalize one struct/defstruct form's parenthesized field list `(struct S ((f T) ...))` (as emitted by the
/// `newtype` macro) into the flat `(struct S (f T) ...)` shape, mirroring the compiler's field-list reader.
pub fn xan_norm_struct_form(f: Val) -> Val {
    if (pairp(f) &&
        (al_eq(head(f), sym("struct")) || al_eq(head(f), sym("defstruct"))) &&
        pairp(tail(f)) &&
        pairp(tail(tail(f))) &&
        tail(tail(tail(f))).is_none()) {
        let f0 = head(tail(tail(f)));
        if (pairp(f0) && al_truthy(&(xan_proper_list_p(f0))) && pairp(head(f0))) {
            cons(head(f), cons(head(tail(f)), f0))
        } else {
            f
        }
    } else {
        f
    }
}

/// Apply xan-norm-struct-form to every top-level form and to every form directly inside a module body.
pub fn xan_norm_struct_forms(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        reverse(acc)
    } else {
        let f = head(forms);
        xan_norm_struct_forms(tail(forms), cons(
            if (pairp(f) &&
                    al_eq(head(f), sym("module")) &&
                    pairp(tail(f)) &&
                    al_truthy(&(xan_proper_list_p(f)))) {
                cons(sym("module"), cons(head(tail(f)), xan_norm_struct_forms(tail(tail(f)), None)))
            } else {
                xan_norm_struct_form(f)
            },
            acc
        ))
    }
}

/// Compiler match semantics: a bare top-level `else` clause head is the non-binding catch-all, so it is rewritten to
/// `_` once up front and every later pattern pass treats any remaining `else` as an ordinary binder.
pub fn xan_mnorm_clauses(cls: Val, racc: Val) -> Val {
    if cls.is_none() {
        cons(true, reverse(racc))
    } else if (!pairp(cls)) {
        cons(true, xan_rev_append(racc, cls))
    } else if (pairp(head(cls)) &&
        symbolp(head(head(cls))) &&
        (!head(head(cls)).is_none()) &&
        (string_downcase(head(head(cls)).to_string()) == "else")) {
        xan_mnorm_clauses(tail(cls), cons(cons(sym("_"), tail(head(cls))), racc))
    } else {
        xan_mnorm_clauses(tail(cls), cons(head(cls), racc))
    }
}

/// Normalizes the clause heads of one `match`/`recv-match` form.
pub fn xan_mnorm_match_form(e: Val) -> Val {
    if al_eq(head(e), sym("recv-match")) {
        xan_let_ok((ncls(xan_mnorm_clauses(tail(e), None)))(), cons(true, cons(head(e), ncls)))
    } else if pairp(tail(e)) {
        xan_let_ok(
            (ncls(xan_mnorm_clauses(tail(tail(e)), None)))(),
            cons(true, cons(head(e), cons(head(tail(e)), ncls)))
        )
    } else {
        cons(true, e)
    }
}

/// Explicit-stack rewriter applying `xan-mnorm-match-form` to every `match`/`recv-match` in an expression tree;
/// quoted data is left untouched. Returns `(t . expr)`.
pub fn xan_mnorm_eval(e: Val, kstk: Val) -> Val {
    if ((!pairp(e)) ||
        (!al_truthy(&(xan_proper_list_p(e)))) ||
        al_eq(head(e), sym("quote")) ||
        al_eq(head(e), sym("__xa_vec_lit")) ||
        al_eq(head(e), sym("__xan_float")) ||
        al_eq(head(e), sym("quasiquote"))) {
        xan_mnorm_cont(cons(true, e), kstk)
    } else {
        let r = if (al_eq(head(e), sym("match")) || al_eq(head(e), sym("recv-match"))) {
            xan_mnorm_match_form(e)
        } else {
            cons(true, e)
        };
        if head(r).is_none() {
            r
        } else {
            xan_mnorm_eval(head(tail(r)), cons(vec![None, tail(tail(r))], kstk))
        }
    }
}

/// Continuation step of `xan-mnorm-eval` rebuilding normalized lists bottom-up.
pub fn xan_mnorm_cont(res: Val, kstk: Val) -> Val {
    if head(res).is_none() {
        res
    } else if kstk.is_none() {
        res
    } else {
        let fr = head(kstk);
        let done = cons(tail(res), al_at(fr, 0));
        let todo = al_at(fr, 1);
        if todo.is_none() {
            xan_mnorm_cont(cons(true, reverse(done)), tail(kstk))
        } else {
            xan_mnorm_eval(head(todo), cons(vec![done, tail(todo)], tail(kstk)))
        }
    }
}

/// Most files have no match syntax; skip the rebuilding traversal unless a match head may be present.
// local
fn xan_mnorm_needed_p(e: Val, pending: Vec<Val>) -> bool {
    if pairp(e) {
        let hd = head(e);
        if al_eq(hd, sym("match")) {
            true
        } else {
            if al_eq(hd, sym("recv-match")) {
                true
            } else {
                xan_mnorm_needed_p(hd, cons(tail(e), pending))
            }
        }
    } else if pending.is_none() {
        None
    } else {
        xan_mnorm_needed_p(head(pending), tail(pending))
    }
}

