// [Alien pure view (rust) | 70 fns, 0 structs | 18 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Kernel-Certified Optimizer Equivalence Verification (--equiv-orig <orig.aln> --file <opt.aln>)
/// Recursively normalize a list of subexpressions from fx ops to exact integer ring ops for equiv polynomial checking.
pub fn xan_strip_fx_poly_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xan_strip_fx_poly_list(tail(xs), cons(xan_strip_fx_poly(head(xs)), acc))
    }
}

/// Strip verified-safe fx+/fx-/fx*/fxshl into exact ring ops (+, -, *) for kernel polynomial equivalence fallback.
pub fn xan_strip_fx_poly(expr: Val) -> Val {
    if (numberp(expr) || symbolp(expr)) {
        expr
    } else if (pairp(expr) && al_truthy(&(xan_proper_list_p(expr))) && symbolp(head(expr))) {
        let hd = head(expr);
        let args = tail(expr);
        if (al_eq(hd, sym("+")) || al_eq(hd, sym("fx+"))) {
            cons(sym("+"), xan_strip_fx_poly_list(args, None))
        } else if (al_eq(hd, sym("-")) || al_eq(hd, sym("fx-"))) {
            cons(sym("-"), xan_strip_fx_poly_list(args, None))
        } else if (al_eq(hd, sym("*")) || al_eq(hd, sym("fx*"))) {
            cons(sym("*"), xan_strip_fx_poly_list(args, None))
        } else if (al_eq(hd, sym("fxshl")) &&
            (xan_proper_list_len(args) == 2) &&
            numberp(nth(1, args)) &&
            (nth(1, args) >= 0) &&
            (nth(1, args) <= 60)) {
            vec![sym("*"), xan_strip_fx_poly(nth(0, args)), xan_pow2_loop(nth(1, args), 1)]
        } else {
            expr
        }
    } else {
        expr
    }
}

/// Bind pnames2 into env2 using the exact symbolic (vid . kind) entries allocated for pnames1 in env1.
pub fn xan_vc_bind_alpha_params(pnames1: Val, pnames2: Val, env1: Val, env2: Val) -> Val {
    if (pnames1.is_none() || pnames2.is_none()) {
        env2
    } else {
        xan_vc_bind_alpha_params(tail(pnames1), tail(pnames2), env1, map_put(env2, head(pnames2), env1.get(head(pnames1))))
    }
}

/// Prove pointwise value equality across matching element/slot lists of (values ...) or (tuple ...) terms.
pub fn xan_vc_prove_val_eq_list(st: Val, ids1: Val, ks1: Val, ids2: Val, ks2: Val, g_eq: Val, smap: Val, dmap: Val, nm: Val, lam_depth: Val) -> Val {
    if (ids1.is_none() && ids2.is_none()) {
        cons(true, st)
    } else if (ids1.is_none() || ids2.is_none() || ks1.is_none() || ks2.is_none()) {
        cons(None, concat("Equivalence failed in ", nm.to_string(), ": compound value arity mismatch"))
    } else {
        xan_let_ok(
            (s1(xan_vc_prove_val_eq(st, head(ids1), head(ks1), head(ids2), head(ks2), g_eq, smap, dmap, nm, None, lam_depth)))(),
            xan_vc_prove_val_eq_list(s1, tail(ids1), tail(ks1), tail(ids2), tail(ks2), g_eq, smap, dmap, nm, lam_depth)
        )
    }
}

/// Prove id1 = id2 on a decidable-equality kind by showing the disequality state is dead (kernel-certified CC refutation).
// local
fn xan_vc_prove_tne_dead(st: Val, id1: Val, id2: Val, nm: Val) -> Val {
    let dr = xan_st_check_dead(xan_st_add_tne(st, id1, id2));
    if al_eq(head(dr), sym("dead")) {
        cons(true, xan_st_bump_vc(st, 1, 1))
    } else if al_eq(head(dr), sym("kernel-err")) {
        cons(None, tail(dr))
    } else {
        cons(
            None,
            concat("Equivalence failed in ", nm.to_string(), ": could not prove optimized value equals original")
        )
    }
}

/// Prove certified semantic equality between two symbolic values (ints via LIA/poly, values/tuples componentwise, pure lambdas extensionally, decidable kinds via CC).
pub fn xan_vc_prove_val_eq(st: Val, id1: Val, k1: Val, id2: Val, k2: Val, g_eq: Val, smap: Val, dmap: Val, nm: Val, poly_ok: Val, lam_depth: Val) -> Val {
    let sk1 = xan_unwrap_single_val(xan_strip_utd(k1));
    let sk2 = xan_unwrap_single_val(xan_strip_utd(k2));
    if (al_truthy(&(xan_int_k_p(sk1))) && al_truthy(&(xan_int_k_p(sk2)))) {
        let eqr = xan_vc_prove_int_eq(st, id1, id2, concat("opt equivalence in ", nm.to_string()));
        if al_truthy(&(head(eqr))) {
            eqr
        } else if al_truthy(&(poly_ok)) {
            cons(true, xan_st_bump_vc(st, 1, 1))
        } else {
            eqr
        }
    } else if (id1 == id2) {
        cons(true, xan_st_bump_vc(st, 1, 1))
    } else if ((al_truthy(&(xan_values_kind_p(sk1))) && al_truthy(&(xan_values_kind_p(sk2)))) ||
        (al_truthy(&(xan_tuple_kind_p(sk1))) && al_truthy(&(xan_tuple_kind_p(sk2))))) {
        let tag = (if al_truthy(&(xan_values_kind_p(sk1))) { sym("values") } else { sym("tuple") });
        let d1 = (al_at(st, 1)).get(id1);
        let d2 = (al_at(st, 1)).get(id2);
        if (al_eq(al_at(d1, 0), sym("app")) &&
            al_eq(al_at(d1, 1), tag) &&
            al_eq(al_at(d2, 0), sym("app")) &&
            al_eq(al_at(d2, 1), tag) &&
            (xan_proper_list_len(al_at(d1, 2)) == xan_proper_list_len(al_at(d2, 2)))) {
            xan_vc_prove_val_eq_list(st, al_at(d1, 2), tail(sk1), al_at(d2, 2), tail(sk2), g_eq, smap, dmap, nm, lam_depth)
        } else if al_truthy(&(xan_kind_decidable_eq_p(sk1, smap, dmap, HashMap::new()))) {
            xan_vc_prove_tne_dead(st, id1, id2, nm)
        } else {
            cons(None, concat("Equivalence failed in ", nm.to_string(), ": unmodeled float/opaque equivalence"))
        }
    } else if (pairp(sk1) &&
        al_eq(head(sk1), sym("fn")) &&
        pairp(sk2) &&
        al_eq(head(sk2), sym("fn")) &&
        (lam_depth < 4)) {
        let d1 = (al_at(st, 1)).get(id1);
        let d2 = (al_at(st, 1)).get(id2);
        if (!(al_eq(al_at(d1, 0), sym("var")) &&
            (d1.len() >= 4) &&
            al_eq(al_at(d2, 0), sym("var")) &&
            (d2.len() >= 4))) {
            cons(
                None,
                concat("Equivalence failed in ", nm.to_string(), ": unmodeled opaque function equivalence")
            )
        } else {
            let l1 = al_at(d1, 3);
            let l2 = al_at(d2, 3);
            let pnames1 = al_at(l1, 0);
            let pkinds1 = al_at(l1, 1);
            let pguards1 = al_at(l1, 2);
            let has_ret1 = al_at(l1, 3);
            let final_rk1 = al_at(l1, 4);
            let body1 = al_at(l1, 5);
            let env1 = al_at(l1, 6);
            let pnames2 = al_at(l2, 0);
            let pkinds2 = al_at(l2, 1);
            let pguards2 = al_at(l2, 2);
            let has_ret2 = al_at(l2, 3);
            let final_rk2 = al_at(l2, 4);
            let body2 = al_at(l2, 5);
            let env2 = al_at(l2, 6);
            if (!((xan_proper_list_len(pnames1) == xan_proper_list_len(pnames2)) &&
                (pkinds1 == pkinds2) &&
                (pguards1 == pguards2) &&
                al_eq(has_ret1, has_ret2) &&
                (final_rk1 == final_rk2))) {
                cons(None, concat("Equivalence failed in ", nm.to_string(), ": lambda signature or guard mismatch"))
            } else {
                let st_in = xan_st_with_evs(xan_st_with_counts(st, 0, 0), xan_st_evs(st), None);
                let pv = xan_vc_alloc_params_g(pnames1, pkinds1, pguards1, 0, st_in, env1, None, None, true);
                let st_l = al_at(pv, 0);
                let lam_env1 = al_at(pv, 1);
                let lam_env2 = xan_vc_bind_alpha_params(pnames1, pnames2, lam_env1, env2);
                let g_lam = xan_ge_for_lambda(g_eq);
                let lnm = concat("lambda in ", nm.to_string());
                xan_let_ok(
                    (brs1(xan_vc_eval_progn(body1, lam_env1, st_l, g_lam, final_rk1)))(
                        er(xan_vc_check_equiv_brs1(brs1, body2, lam_env2, g_lam, final_rk1, has_ret1, smap, dmap, lnm, None, al_wrap((lam_depth + 1)), 0, 0)),
                        tr(xan_vc_equiv_trap_from(body2, lam_env2, body1, lam_env1, st_l, g_lam, final_rk1, has_ret1, lnm))
                    ),
                    cons(
                        true,
                        xan_st_bump_vc(
                            st,
                            al_wrap((al_wrap((head(er) + head(tr))) + 1)),
                            al_wrap((al_wrap((tail(er) + tail(tr))) + 1))
                        )
                    )
                )
            }
        }
    } else if al_truthy(&(xan_kind_decidable_eq_p(sk1, smap, dmap, HashMap::new()))) {
        xan_vc_prove_tne_dead(st, id1, id2, nm)
    } else {
        cons(None, concat("Equivalence failed in ", nm.to_string(), ": unmodeled float/opaque equivalence"))
    }
}

/// Verify each optimized exit branch matches an original exit branch's type, fix61 range, and certified value equality.
pub fn xan_vc_check_equiv_brs2(id1: Val, k1: Val, brs2: Val, g_eq: Val, ret_k: Val, ret_guarded_p: Val, smap: Val, dmap: Val, nm: Val, poly_ok: Val, lam_depth: Val, vc_acc: Val, cert_acc: Val) -> Val {
    if brs2.is_none() {
        cons(true, cons(vc_acc, cert_acc))
    } else {
        let b2 = head(brs2);
        let id2 = al_at(b2, 0);
        let k2 = al_at(b2, 1);
        let st2 = al_at(b2, 2);
        if (!(al_truthy(&(xan_kind_guard_compat_p(k2, ret_k, None))) &&
            (al_truthy(&(xan_kind_compat_p(xan_strip_utd(k1), xan_strip_utd(k2)))) ||
                al_truthy(&(xan_kind_compat_p(xan_strip_utd(k2), xan_strip_utd(k1))))))) {
            cons(None, concat("Equivalence failed in ", nm.to_string(), ": optimized branch type mismatch"))
        } else {
            xan_let_ok(
                (st2b(xan_vc_check_ret_value(id2, k2, ret_k, ret_guarded_p, st2, concat("opt ", nm.to_string()))))(sf(xan_vc_prove_val_eq(st2b, id1, k1, id2, k2, g_eq, smap, dmap, nm, poly_ok, lam_depth))),
                xan_vc_check_equiv_brs2(id1, k1, tail(brs2), g_eq, ret_k, ret_guarded_p, smap, dmap, nm, poly_ok, lam_depth, al_wrap((vc_acc + al_at(sf, 6))), al_wrap((cert_acc + al_at(sf, 7))))
            )
        }
    }
}

/// For each original exit branch, symbolically run the optimized body in the same path state and prove value equality.
pub fn xan_vc_check_equiv_brs1(brs1: Val, body2: Val, env0: Val, g_eq: Val, ret_k: Val, ret_guarded_p: Val, smap: Val, dmap: Val, nm: Val, poly_ok: Val, lam_depth: Val, vc_acc: Val, cert_acc: Val) -> Val {
    if brs1.is_none() {
        cons(true, cons(vc_acc, cert_acc))
    } else {
        let b1 = head(brs1);
        let id1 = al_at(b1, 0);
        let k1 = al_at(b1, 1);
        let st1 = al_at(b1, 2);
        xan_let_ok(
            (rrng(xan_vc_check_ret_value(id1, k1, ret_k, ret_guarded_p, st1, concat("orig ", nm.to_string()))))(
                br2(xan_vc_eval_progn(body2, env0, xan_st_with_evs(rrng, xan_st_evs(rrng), true), g_eq, ret_k)),
                er(xan_vc_check_equiv_brs2(id1, k1, br2, g_eq, ret_k, ret_guarded_p, smap, dmap, nm, poly_ok, lam_depth, 0, 0))
            ),
            xan_vc_check_equiv_brs1(tail(brs1), body2, env0, g_eq, ret_k, ret_guarded_p, smap, dmap, nm, poly_ok, lam_depth, al_wrap((vc_acc + head(er))), al_wrap((cert_acc + tail(er))))
        )
    }
}

/// Prove behavioral equivalence between original and optimized function bodies across every narrowed requires entry pair.
pub fn xan_vc_prove_equiv_on_sts(body1: Val, body2: Val, req_ests: Val, g_eq: Val, ret_k: Val, ret_guarded_p: Val, smap: Val, dmap: Val, nm: Val, poly_ok: Val, vc_acc: Val, cert_acc: Val) -> Val {
    if req_ests.is_none() {
        cons(true, cons(vc_acc, cert_acc))
    } else {
        let es = head(req_ests);
        let env1 = head(es);
        let st1 = tail(es);
        xan_let_ok(
            (br1(xan_vc_eval_progn(body1, env1, st1, g_eq, ret_k)))(er(xan_vc_check_equiv_brs1(br1, body2, env1, g_eq, ret_k, ret_guarded_p, smap, dmap, nm, poly_ok, 0, 0, 0))),
            xan_vc_prove_equiv_on_sts(body1, body2, tail(req_ests), g_eq, ret_k, ret_guarded_p, smap, dmap, nm, poly_ok, al_wrap((vc_acc + head(er))), al_wrap((cert_acc + tail(er))))
        )
    }
}

/// Trap-equivalence reverse pass: run body-a in normal mode and re-run body-b in check mode from every exit, so every
/// runtime check body-b performs is justified by body-a (body-b never traps on an input where body-a returns).
pub fn xan_vc_equiv_trap_pass(body_a: Val, body_b: Val, req_ests: Val, g_eq: Val, ret_k: Val, ret_guarded_p: Val, nm: Val, vc_acc: Val, cert_acc: Val) -> Val {
    if req_ests.is_none() {
        cons(true, cons(vc_acc, cert_acc))
    } else {
        let es = head(req_ests);
        let env1 = head(es);
        let st1 = tail(es);
        xan_let_ok(
            (er(xan_vc_equiv_trap_from(body_a, env1, body_b, env1, st1, g_eq, ret_k, ret_guarded_p, nm)))(),
            xan_vc_equiv_trap_pass(body_a, body_b, tail(req_ests), g_eq, ret_k, ret_guarded_p, nm, al_wrap((vc_acc + head(er))), al_wrap((cert_acc + tail(er))))
        )
    }
}

/// One reverse trap pass from one entry state: body-a runs in normal mode under env-a, then body-b re-runs in check mode
/// under env-b from each of its exits (top-level bodies share one env; alpha-renamed lambda bodies keep their own).
pub fn xan_vc_equiv_trap_from(body_a: Val, env_a: Val, body_b: Val, env_b: Val, st: Val, g_eq: Val, ret_k: Val, ret_guarded_p: Val, nm: Val) -> Val {
    xan_let_ok(
        (bra(xan_vc_eval_progn(body_a, env_a, st, g_eq, ret_k)))(),
        xan_vc_equiv_trap_brs(bra, body_b, env_b, g_eq, ret_k, ret_guarded_p, nm, 0, 0)
    )
}

/// Log body-a's return guard on each exit branch, then re-run body-b from it in check mode (its return guards included);
/// `ret-guarded-p` says whether that return guard exists at all (never for `def -> (values ...)` or unannotated lambdas).
pub fn xan_vc_equiv_trap_brs(bra: Val, body_b: Val, env0: Val, g_eq: Val, ret_k: Val, ret_guarded_p: Val, nm: Val, vc_acc: Val, cert_acc: Val) -> Val {
    if bra.is_none() {
        cons(true, cons(vc_acc, cert_acc))
    } else {
        let b = head(bra);
        xan_let_ok(
            (rr(
                xan_vc_check_ret_value(
                    al_at(b, 0),
                    al_at(b, 1),
                    ret_k,
                    ret_guarded_p,
                    al_at(b, 2),
                    concat("trap pass ", nm.to_string())
                )
            ))(
                brb(xan_vc_eval_progn(body_b, env0, xan_st_with_evs(rr, xan_st_evs(rr), true), g_eq, ret_k)),
                cr(xan_vc_equiv_trap_rets(brb, ret_k, ret_guarded_p, nm, 0, 0))
            ),
            xan_vc_equiv_trap_brs(tail(bra), body_b, env0, g_eq, ret_k, ret_guarded_p, nm, al_wrap((vc_acc + head(cr))), al_wrap((cert_acc + tail(cr))))
        )
    }
}

/// Justify the return-guard trap events of every check-mode exit branch of the re-run body.
pub fn xan_vc_equiv_trap_rets(brs: Val, ret_k: Val, ret_guarded_p: Val, nm: Val, vc_acc: Val, cert_acc: Val) -> Val {
    if brs.is_none() {
        cons(true, cons(vc_acc, cert_acc))
    } else {
        let b = head(brs);
        xan_let_ok(
            (sr(
                xan_vc_check_ret_value(
                    al_at(b, 0),
                    al_at(b, 1),
                    ret_k,
                    ret_guarded_p,
                    al_at(b, 2),
                    concat("trap pass ", nm.to_string())
                )
            ))(),
            xan_vc_equiv_trap_rets(tail(brs), ret_k, ret_guarded_p, nm, al_wrap((vc_acc + al_at(sr, 6))), al_wrap((cert_acc + al_at(sr, 7))))
        )
    }
}

/// Set up shared symbolic parameters and deterministic uninterpreted callees to prove one rewritten defun equivalent.
pub fn xan_vc_prove_defun_equiv(d1: Val, d2: Val, sig: Val, smap: Val, dmap: Val, vmap: Val, fnmap: Val, tsigs: Val, cg: Val, sopmap: Val, tmap: Val, norm_amap: Val) -> Val {
    let nm = al_at(d1, 0);
    let pnames = al_at(sig, 0);
    let pkinds = al_at(sig, 1);
    let ret_k = al_at(sig, 2);
    let ret_guarded_p = (!al_truthy(&(xan_values_kind_p(ret_k))));
    let reqs = al_at(sig, 3);
    let body1 = al_at(d1, 9);
    let body2 = al_at(d2, 9);
    let fn_tps = al_at(d1, 10);
    let fn_eps = al_at(d1, 11);
    let poly_ok = if al_truthy(&(xan_int_k_p(ret_k))) {
        if pairp(body1) {
            if tail(body1).is_none() {
                if pairp(body2) {
                    if tail(body2).is_none() {
                        xan_k_check_poly_law(pnames, xan_strip_fx_poly(head(body1)), xan_strip_fx_poly(head(body2)))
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
    };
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
    let g_eq = vec![smap, dmap, vmap, fnmap, tsigs, cg, None, pids, None, adt_ps, 4, sopmap, tctx];
    xan_let_ok(
        (req_ests(xan_vc_assume_requires_ests(reqs, env0, st1, g_ct)))(),
        if req_ests.is_none() {
            cons(
                None,
                concat("Equivalence error in ", nm.to_string(), ": requires precondition is unsatisfiable")
            )
        } else {
            xan_let_ok(
                (p1(xan_equiv_err_in(nm, xan_vc_prove_equiv_on_sts(body1, body2, req_ests, g_eq, ret_k, ret_guarded_p, smap, dmap, nm, poly_ok, 0, 0))))(p2(xan_equiv_err_in(nm, xan_vc_equiv_trap_pass(body2, body1, req_ests, g_eq, ret_k, ret_guarded_p, nm, 0, 0)))),
                cons(true, cons(al_wrap((head(p1) + head(p2))), al_wrap((tail(p1) + tail(p2)))))
            )
        }
    )
}

/// Name the function in a trap-model equivalence failure ("runtime check ..." becomes "Equivalence failed in f: ...").
pub fn xan_equiv_err_in(nm: Val, r: Val) -> Val {
    if (head(r).is_none() &&
        stringp(tail(r)) &&
        (tail(r).len() >= 14) &&
        ((&tail(r)[0..14] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "runtime check ")) {
        cons(None, concat("Equivalence failed in ", nm.to_string(), ": ", tail(r)))
    } else {
        r
    }
}

/// Verify and prove equivalence for a modified effect-polymorphic (!e) function whose original and optimized bodies are both pure.
pub fn xan_vc_prove_pure_eff_poly_equiv(d1: Val, d2: Val, p1: Val, p2: Val) -> Val {
    let nm = al_at(d1, 0);
    let smap = al_at(p1, 0);
    let dmap = al_at(p1, 1);
    let vmap = al_at(p1, 2);
    let fnmap1 = al_at(p1, 4);
    let tsigs1 = al_at(p1, 6);
    let cg1 = al_at(p1, 7);
    let sopmap = al_at(p1, 8);
    let rec1 = al_at(p1, 9);
    let tmap = al_at(p1, 10);
    let norm_amap = al_at(p1, 11);
    let allowed1 = al_at(p1, 12);
    let effects1 = al_at(p1, 13);
    let fnmap2 = al_at(p2, 4);
    let tsigs2 = al_at(p2, 6);
    let cg2 = al_at(p2, 7);
    let tmap2 = al_at(p2, 10);
    let norm_amap2 = al_at(p2, 11);
    let allowed2 = al_at(p2, 12);
    let effects2 = al_at(p2, 13);
    let bnd = xan_mod_bind_syms(al_at(d1, 1), HashMap::new());
    let tp_set = xan_mod_bind_syms(al_at(d1, 10), HashMap::new());
    let ep_set = xan_mod_bind_syms(al_at(d1, 11), HashMap::new());
    let tctx = vec![tmap, norm_amap, tp_set, ep_set];
    let tctx2 = vec![tmap2, norm_amap2, tp_set, ep_set];
    let name = nm.to_string();
    if ((al_at(d1, 11)).is_none() || al_truthy(&(al_at(d1, 12)))) {
        cons(
            None,
            concat("Equivalence failed in ", name, ": cannot prove equivalence of modified effectful or variadic function")
        )
    } else {
        xan_let_ok(
            (sig(xan_try_build_tsig_core(d1, smap, dmap, rec1, true)))(),
            if sig.is_none() {
                cons(
                    None,
                    concat("Equivalence failed in ", name, ": cannot prove equivalence of modified untyped effectful function")
                )
            } else {
                xan_let_ok(
                    (_a1r(
                        if (al_at(d1, 6)).is_none() {
                            cons(true, None)
                        } else {
                            xan_audit_expr_list(
                                al_at(d1, 6),
                                bnd,
                                concat("requires of ", name),
                                allowed1,
                                effects1,
                                dmap,
                                smap,
                                vmap,
                                tctx
                            )
                        }
                    ))(
                        _a1e(
                            if (al_at(d1, 7)).is_none() {
                                cons(true, None)
                            } else {
                                xan_audit_expr_list(
                                    al_at(d1, 7),
                                    map_put(bnd, sym("result"), true),
                                    concat("ensures of ", name),
                                    allowed1,
                                    effects1,
                                    dmap,
                                    smap,
                                    vmap,
                                    tctx
                                )
                            }
                        ),
                        _a1d(
                            if (al_at(d1, 8)).is_none() {
                                cons(true, None)
                            } else {
                                xan_audit_expr_list(
                                    al_at(d1, 8),
                                    bnd,
                                    concat("decreases of ", name),
                                    allowed1,
                                    effects1,
                                    dmap,
                                    smap,
                                    vmap,
                                    tctx
                                )
                            }
                        ),
                        _a1b(xan_audit_expr_list(al_at(d1, 9), bnd, name, allowed1, effects1, dmap, smap, vmap, tctx)),
                        _a2b(
                            xan_audit_expr_list(
                                al_at(d2, 9),
                                bnd,
                                concat("opt ", name),
                                allowed2,
                                effects2,
                                dmap,
                                smap,
                                vmap,
                                tctx2
                            )
                        ),
                        _v1(xan_vc_verify_typed_defun(d1, sig, smap, dmap, vmap, fnmap1, tsigs1, cg1, sopmap, tmap, norm_amap)),
                        _v2(xan_vc_verify_typed_defun(d2, sig, smap, dmap, vmap, fnmap2, tsigs2, cg2, sopmap, tmap2, norm_amap2))
                    ),
                    xan_vc_prove_defun_equiv(d1, d2, sig, smap, dmap, vmap, fnmap1, tsigs1, cg1, sopmap, tmap, norm_amap)
                )
            }
        )
    }
}

/// Verify that a function's name, parameters, types, capabilities, and contracts are unchanged by optimization.
pub fn xan_defun_sig_equal_p(d1: Val, d2: Val) -> Val {
    (
        al_eq(al_at(d1, 0), al_at(d2, 0)) &&
        (
            (al_at(d1, 1) == al_at(d2, 1)) &&
            (
                (al_at(d1, 2) == al_at(d2, 2)) &&
                (
                    (al_at(d1, 3) == al_at(d2, 3)) &&
                    (
                        al_eq(al_at(d1, 4), al_at(d2, 4)) &&
                        (
                            (al_at(d1, 5) == al_at(d2, 5)) &&
                            (
                                (al_at(d1, 6) == al_at(d2, 6)) &&
                                (
                                    (al_at(d1, 7) == al_at(d2, 7)) &&
                                    (
                                        (al_at(d1, 8) == al_at(d2, 8)) &&
                                        (
                                            (al_at(d1, 10) == al_at(d2, 10)) &&
                                            ((al_at(d1, 11) == al_at(d2, 11)) && al_eq(al_at(d1, 12), al_at(d2, 12)))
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

/// Check signature invariance on every defun and prove semantic equivalence for every defun whose body changed.
pub fn xan_verify_opt_equiv_defuns(ds1: Val, ds2: Val, p1: Val, p2: Val, rw_cnt: Val, vc_acc: Val, cert_acc: Val) -> Val {
    if ds1.is_none() {
        cons(true, vec![rw_cnt, vc_acc, cert_acc])
    } else {
        let d1 = head(ds1);
        let d2 = head(ds2);
        let nm = al_at(d1, 0);
        if (!(al_truthy(&(xan_defun_sig_equal_p(d1, d2))))) {
            xan_err_cat("Equivalence failed: signature or contract changed for ", nm.to_string())
        } else if (al_at(d1, 9) == al_at(d2, 9)) {
            xan_verify_opt_equiv_defuns(tail(ds1), tail(ds2), p1, p2, rw_cnt, vc_acc, cert_acc)
        } else {
            let tsigs1 = al_at(p1, 6);
            let tsigs2 = al_at(p2, 6);
            if al_eq(al_at(d1, 4), sym("effect")) {
                xan_let_ok(
                    (eqr(xan_vc_prove_pure_eff_poly_equiv(d1, d2, p1, p2)))(),
                    xan_verify_opt_equiv_defuns(tail(ds1), tail(ds2), p1, p2, al_wrap((rw_cnt + 1)), al_wrap((vc_acc + head(eqr))), al_wrap((cert_acc + tail(eqr))))
                )
            } else if (!(tsigs1.contains_key(nm) && tsigs2.contains_key(nm))) {
                cons(
                    None,
                    concat("Equivalence failed in ", nm.to_string(), ": cannot prove equivalence of modified untyped function")
                )
            } else {
                xan_let_ok(
                    (eqr(xan_vc_prove_defun_equiv(d1, d2, tsigs1.get(nm), al_at(p1, 0), al_at(p1, 1), al_at(p1, 2), al_at(p1, 4), tsigs1, al_at(p1, 7), al_at(p1, 8), al_at(p1, 10), al_at(p1, 11))))(),
                    xan_verify_opt_equiv_defuns(tail(ds1), tail(ds2), p1, p2, al_wrap((rw_cnt + 1)), al_wrap((vc_acc + head(eqr))), al_wrap((cert_acc + tail(eqr))))
                )
            }
        }
    }
}

/// Verify all defuns and laws in a prepared program AST so all callees are proven total and contract-sound.
pub fn xan_verify_prepared_prog(p: Val) -> Val {
    let smap = al_at(p, 0);
    let dmap = al_at(p, 1);
    let vmap = al_at(p, 2);
    let defuns = al_at(p, 3);
    let fnmap = al_at(p, 4);
    let laws = al_at(p, 5);
    let tsigs = al_at(p, 6);
    let cg = al_at(p, 7);
    let sopmap = al_at(p, 8);
    let tmap = al_at(p, 10);
    let norm_amap = al_at(p, 11);
    xan_let_ok(
        (vdr(
            xan_verify_all_defuns(
                defuns,
                smap,
                dmap,
                vmap,
                fnmap,
                tsigs,
                cg,
                sopmap,
                al_at(p, 9),
                tmap,
                norm_amap,
                0,
                0,
                0
            )
        ))(),
        xan_verify_all_laws(laws, smap, dmap, vmap, fnmap, tsigs, cg, sopmap, tmap, norm_amap, 0, 0, 0)
    )
}

/// Master --equiv-orig driver: verify both original and optimized programs and certify equivalence of every rewrite.
pub fn xan_verify_opt_equiv(orig_src: String, opt_src: String) -> XanRespair {
    xan_let_ok(
        pr1(xan_parse_lisp(orig_src))(
            pr2(xan_parse_lisp(opt_src)),
            p1r(xan_prepare_forms(xan_t18c_erase_forms(pr1, None))),
            p2r(xan_prepare_forms(xan_t18c_erase_forms(pr2, None)))
        ),
        {
            let p1 = p1r;
            let p2 = p2r;
            let ds1 = al_at(p1, 3);
            let ds2 = al_at(p2, 3);
            if (!(al_at(p1, 0) == al_at(p2, 0))) {
                cons(None, "Equivalence failed: struct definitions differ between original and optimized")
            } else if (!(al_at(p1, 1) == al_at(p2, 1))) {
                cons(None, "Equivalence failed: data definitions differ between original and optimized")
            } else if (!(al_at(p1, 5) == al_at(p2, 5))) {
                cons(None, "Equivalence failed: law definitions differ between original and optimized")
            } else if (!((al_at(p1, 10) == al_at(p2, 10)) && (al_at(p1, 11) == al_at(p2, 11)))) {
                cons(None, "Equivalence failed: type alias definitions differ between original and optimized")
            } else if (!(xan_proper_list_len(ds1) == xan_proper_list_len(ds2))) {
                cons(None, "Equivalence failed: defun count differs between original and optimized")
            } else {
                xan_let_ok(
                    vp1(xan_verify_prepared_prog(p1))(
                        vp2(xan_verify_prepared_prog(p2)),
                        v(xan_verify_opt_equiv_defuns(ds1, ds2, p1, p2, 0, 0, 0))
                    ),
                    cons(true, vec![xan_proper_list_len(ds1), al_at(v, 0), al_at(v, 1), al_at(v, 2)])
                )
            }
        }
    )
}

/// Prove every good (orig . opt) equivalence pair and reject every bad one: nil when all hold, else the first
/// failure, "<tag><n> failed: <reason>" for the n-th good pair or bad-msg for an accepted bad pair.
// local
fn xan_st_equiv_suite_fail(good: Vec<Val>, bad: Vec<Val>, tag: String, bad_msg: String, n: i64) -> Val {
    if pairp(good) {
        let r = xan_verify_opt_equiv(head(head(good)), tail(head(good)));
        if al_truthy(&(head(r))) {
            xan_st_equiv_suite_fail(tail(good), bad, tag, bad_msg, al_wrap((n + 1)))
        } else {
            concat(tag, n.to_string(), " failed: ", tail(r).to_string())
        }
    } else if bad.is_none() {
        None
    } else if al_truthy(&(head(xan_verify_opt_equiv(head(head(bad)), tail(head(bad)))))) {
        bad_msg
    } else {
        xan_st_equiv_suite_fail(None, tail(bad), tag, bad_msg, n)
    }
}

/// Summarize an equivalence suite's passing counts as " equiv_valid=G/G equiv_bad_rejected=B/B".
// local
fn xan_st_equiv_counts(good: Vec<Val>, bad: Vec<Val>) -> String {
    let g = xan_proper_list_len(good).to_string();
    let b = xan_proper_list_len(bad).to_string();
    concat(" equiv_valid=", g, "/", g, " equiv_bad_rejected=", b, "/", b)
}

/// Summarize a passing positive suite's verifier counts as "defuns=D specs=S vcs=V".
// local
fn xan_st_vstats(v: Val) -> String {
    concat("defuns=", (al_at(v, 0)).to_string(), " specs=", (al_at(v, 1)).to_string(), " vcs=", (al_at(v, 3)).to_string())
}

/// Summarize an all-rejected negative suite as "rejected=N/M".
// local
fn xan_st_rej_count(bad_r: Val, srcs: XanStrlist) -> String {
    concat("rejected=", tail(bad_r).to_string(), "/", xan_proper_list_len(srcs).to_string())
}

/// Print a [PASS]/[FAIL] self-test result line and return its boolean outcome.
// !caps: !io
pub fn xan_st_report(name: Val, pass: Val, detail: Val) -> Val {
    print(concat((if al_truthy(&(pass)) { "[PASS] " } else { "[FAIL] " }), name, " -- ", detail));
    pass
}

/// Assert that every adversarial source program in a list is rejected by xan-verify-source.
pub fn xan_st_all_rejected(srcs: XanStrlist, idx: i64) -> XanRespair {
    if srcs.is_none() {
        cons(true, idx)
    } else {
        let r = xan_verify_source(head(srcs));
        if head(r).is_none() {
            xan_st_all_rejected(tail(srcs), al_wrap((idx + 1)))
        } else {
            cons(None, concat("case #", idx.to_string(), " unexpectedly PASSED: ", head(srcs)))
        }
    }
}

/// Assert that the direct CG candidate shares the kernel's exact arithmetic and indexing.
// local
fn xan_st_direct_cg() -> bool {
    let big = 1152921504606846976;
    let h1 = cons(big, vec![cons(0, 1), cons(1, -2)]);
    let h2 = cons((1 - big), vec![cons(0, -1), cons(1, 2)]);
    let zero_sum = cons((0 - big), tail(h2));
    let hyps = vec![h1, xan_lin_const(0), h2];
    let cert = xan_s_quick_cg(hyps);
    if (!cert.is_none()) {
        if al_truthy(&(xan_k_check_refutation(hyps, None, None, HashMap::new(), cert, 0))) {
            if (xan_s_quick_cg(vec![h1, zero_sum])).is_none() {
                if (!(al_truthy(&(xan_k_check_refutation(vec![h1, xan_lin_const(0), zero_sum], None, None, HashMap::new(), cert, 0))))) {
                    xan_k_check_refutation(
                        vec![xan_lin_const(big)],
                        None,
                        None,
                        HashMap::new(),
                        xan_s_quick_cg(vec![xan_lin_const(big)]),
                        0
                    )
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

/// Reference direction dedup with exact structural map keys: the specification `xan-s-dedup-active` must match.
// local
fn xan_st_ref_dedup(act: Vec<Val>, best: Val, key_order: Vec<Val>) -> Val {
    if act.is_none() {
        cons(
            None,
            xan_list_map(
                (|k| {
                    best.get(k)
                }),
                reverse(key_order)
            )
        )
    } else {
        let item = head(act);
        let lin = tail(item);
        let key = tail(lin);
        let opp = best.get(xan_lin_neg_coeffs(key, None));
        if ((!opp.is_none()) && ((head(lin) + head(tail(opp))) > 0)) {
            cons(cons(item, opp), None)
        } else {
            let prev = best.get(key);
            if prev.is_none() {
                xan_st_ref_dedup(tail(act), map_put(best, key, item), cons(key, key_order))
            } else if (head(lin) > head(tail(prev))) {
                xan_st_ref_dedup(tail(act), map_put(best, key, item), key_order)
            } else {
                xan_st_ref_dedup(tail(act), best, key_order)
            }
        }
    }
}

/// Reference equality-pair search with exact structural map keys: the specification `xan-s-find-eq-pairs` must match.
// local
fn xan_st_ref_eq_pairs(act: Vec<Val>, tbl: Val, eqs: Vec<Val>) -> Vec<Val> {
    if act.is_none() {
        eqs
    } else {
        let it = head(act);
        let lin = tail(it);
        let hit = tbl.get(xan_lin_neg_coeffs(tail(lin), None));
        if ((!hit.is_none()) && ((head(lin) + head(tail(hit))) == 0)) {
            xan_st_ref_eq_pairs(tail(act), tbl, cons(cons(it, hit), eqs))
        } else {
            xan_st_ref_eq_pairs(tail(act), map_put(tbl, tail(lin), it), eqs)
        }
    }
}

/// Next state of the self-test's deterministic linear congruential generator (31-bit).
// local
fn xan_st_lcg(x: i64) -> i64 {
    (al_wrap((al_wrap((x * 1103515245)) + 12345)) & 2147483647)
}

/// Pseudo-random nonzero coefficient: mostly small, sometimes 2^62 (forcing the structural fallback path).
// local
fn xan_st_rand_coeff(x: i64) -> Val {
    let k = al_mod((x >> 8), 9);
    if (k == 0) {
        if ((x & 1) == 0) {
            4611686018427387904
        } else {
            -4611686018427387904
        }
    } else if (k < 5) {
        al_wrap((k - 5))
    } else {
        al_wrap((k - 4))
    }
}

/// Pseudo-random canonical coefficient vector over term IDs 0..4 (ascending, nonzero), never empty.
// local
fn xan_st_rand_cs(x: i64, v: i64, acc: Vec<Val>) -> Vec<Val> {
    if (v > 4) {
        if acc.is_none() {
            vec![cons(2, 1)]
        } else {
            reverse(acc)
        }
    } else if (((x >> (al_wrap((v + 3)) & 63)) & 1) == 1) {
        xan_st_rand_cs(xan_st_lcg(x), al_wrap((v + 1)), cons(cons(v, xan_st_rand_coeff(xan_st_lcg(x))), acc))
    } else {
        xan_st_rand_cs(x, al_wrap((v + 1)), acc)
    }
}

/// Pseudo-random active rows (idx . (c0 . cs)) dense in repeated and opposite directions.
// local
fn xan_st_rand_rows(x: i64, i: i64, n: i64, acc: Vec<Val>) -> Vec<Val> {
    if (i >= n) {
        reverse(acc)
    } else {
        let x1 = xan_st_lcg(x);
        xan_st_rand_rows(xan_st_lcg(x1), al_wrap((i + 1)), n, cons(cons(i, cons(al_wrap((al_mod((x1 >> 5), 7) - 3)), xan_st_rand_cs(x1, 0, None))), acc))
    }
}

/// Compare the table-based dedup and equality search against the structural references on many random batches.
// local
fn xan_st_dedup_matches_ref(seed: i64, k: i64) -> bool {
    if (k <= 0) {
        true
    } else {
        let rows = xan_st_rand_rows(seed, 0, al_wrap((1 + al_mod(seed, 100))), None);
        let mixes = xan_s_make_mixes(al_mod(seed, 6));
        let d = xan_s_dedup_active(rows, mixes);
        let ref_ = xan_st_ref_dedup(rows, HashMap::new(), None);
        if ((d == ref_) &&
            (xan_s_find_eq_pairs(rows, mixes) == xan_st_ref_eq_pairs(rows, HashMap::new(), None)) &&
            ((!head(d).is_none()) ||
                (xan_s_find_eq_pairs(tail(d), mixes) == xan_st_ref_eq_pairs(tail(d), HashMap::new(), None)))) {
            xan_st_dedup_matches_ref(xan_st_lcg(al_wrap((seed + k))), al_wrap((k - 1)))
        } else {
            None
        }
    }
}

/// Exercise the solver's direction hashing, exact structural fallback, open-addressing dedup against a structural
/// reference, normalization watermark, and first-contradiction bank indexing.
// local
fn xan_st_solver_keys() -> bool {
    let vmax = xan_fx_max();
    let unit = tail(xan_lin_var(vmax));
    let nonunit = vec![cons(0, 1152921504606846976)];
    let mixed = vec![cons(0, -1), cons(1, 1)];
    let same = vec![cons(0, -1), cons(1, -1)];
    let edge = vec![cons(7, -1099511627775), cons(1099511627775, 1)];
    let wide = vec![cons(7, -1), cons(1099511627776, 1)];
    let hyps = vec![xan_lin_var(0), xan_lin_const(7), xan_lin_const(8)];
    let mx = xan_s_make_mixes(3);
    let first = xan_s_load_hyps(hyps, 0, mx, None);
    let large = 1152921504606846977;
    let pos = cons(0, cons(large, mixed));
    let neg = cons(1, cons((0 - large), xan_lin_neg_coeffs(mixed, None)));
    let loose = cons(1, cons((-1 - large), tail(tail(neg))));
    let hm = xan_s_cs_hash(mixed, mx, 0);
    let bp = cons(2, cons(0, nonunit));
    let bq = cons(3, cons(1, xan_lin_neg_coeffs(nonunit, None)));
    let ra = cons(4, cons(-5, mixed));
    let rb = cons(5, cons(-6, same));
    let rc = cons(6, cons(-1, mixed));
    let rn = cons(7, cons(6, xan_lin_neg_coeffs(mixed, None)));
    let row = cons(0, cons(1, vec![cons(0, 2), cons(1, 2)]));
    let n0 = xan_s_gcd_norm_loop(vec![row], HashMap::new(), 1, None, None, 0);
    let n1 = xan_s_gcd_norm_loop(vec![row], HashMap::new(), 1, None, None, 1);
    if (xan_s_find_eq_pairs(vec![pos, neg], mx) == vec![cons(neg, pos)]) {
        if (xan_s_find_eq_pairs(vec![pos, loose], mx)).is_none() {
            if (xan_s_cs_hash(unit, mx, 0)).is_none() {
                if (xan_s_cs_hash(nonunit, mx, 0)).is_none() {
                    if (xan_s_cs_hash(wide, mx, 0)).is_none() {
                        if numberp(xan_s_cs_hash(edge, mx, 0)) {
                            if numberp(hm) {
                                if al_eq(xan_s_cs_hash(xan_lin_neg_coeffs(mixed, None), mx, 0), al_wrap((0 - hm))) {
                                    if al_eq(xan_s_cs_hash(mixed, xan_s_make_mixes(0), 0), hm) {
                                        if (!(al_eq(xan_s_cs_hash(same, mx, 0), hm))) {
                                            if al_truthy(&(xan_s_cs_neg_p(mixed, xan_lin_neg_coeffs(mixed, None)))) {
                                                if (!(al_truthy(&(xan_s_cs_neg_p(mixed, same))))) {
                                                    if (!(al_truthy(&(xan_s_cs_eq_p(mixed, vec![cons(0, -1)]))))) {
                                                        if al_eq(xan_s_table_size(4, 8), 8) {
                                                            if al_eq(xan_s_table_size(5, 8), 16) {
                                                                if (xan_s_dedup_active(None, mx) == cons(None, None)) {
                                                                    if (xan_s_dedup_active(vec![bp, bq], mx) == cons(cons(bq, bp), None)) {
                                                                        if (xan_s_dedup_active(vec![ra, rb, rc], mx) == cons(None, vec![rc, rb])) {
                                                                            if (xan_s_dedup_active(vec![ra, rn], mx) == cons(cons(rn, ra), None)) {
                                                                                if al_eq(xan_s_count_signs_fused(
                                                                                        vec![ra, rb, cons(8, cons(0, vec![cons(9, 1)])), cons(9, cons(0, vec![cons(9, -1)]))],
                                                                                        None,
                                                                                        vec![0; (3) as usize],
                                                                                        HashMap::new(),
                                                                                        None
                                                                                    ), 0) {
                                                                                    if al_eq(xan_s_count_signs_fused(
                                                                                            vec![
                                                                                                cons(8, cons(0, vec![cons(1, 1), cons(9, 1)])),
                                                                                                cons(9, cons(0, vec![cons(1, -1), cons(9, 1)]))
                                                                                            ],
                                                                                            None,
                                                                                            vec![0; (3) as usize],
                                                                                            HashMap::new(),
                                                                                            None
                                                                                        ), 9) {
                                                                                        if al_truthy(&(xan_st_dedup_matches_ref(12345, 64))) {
                                                                                            if (al_at(n0, 3) == vec![vec![sym("div"), 0, 2]]) {
                                                                                                if (al_at(n0, 4) == vec![cons(1, cons(1, vec![cons(0, 1), cons(1, 1)]))]) {
                                                                                                    if al_eq(al_at(n1, 2), 1) {
                                                                                                        if (al_at(n1, 4) == vec![row]) {
                                                                                                            if al_eq(head(first), 1) {
                                                                                                                if al_truthy(&(xan_k_check_refutation(hyps, None, None, HashMap::new(), vec![sym("cg"), None, head(first)], 0))) {
                                                                                                                    xan_st_direct_cg()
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
    } else {
        None
    }
}

/// Test 1: Independent Kernel Forgery Rejection (direct attacks on xan-k-check-*)
// !caps: !io
pub fn xan_st_kernel_forgeries() -> Val {
    let terms0 = map_put(map_put(map_put(HashMap::new(), 0, vec![sym("var"), "x", sym("int")]), 1, vec![sym("var"), "y", sym("int")]), 2, vec![sym("mul"), 0, 1]);
    let terms1 = map_put(map_put(map_put(map_put(terms0, 3, vec![sym("var"), "v", sym("i64vec")]), 4, vec![sym("app"), sym("vlen"), vec![3], sym("int")]), 5, vec![sym("app"), cons(sym("vset"), sym("i64vec")), vec![3, 0, 1], sym("i64vec")]), 6, vec![sym("app"), cons(sym("vref"), sym("i64vec")), vec![5, 0], sym("int")]);
    let h0 = xan_lin_var_c(0, -1);
    let h1 = xan_lin_var_c(1, -1);
    let h2 = xan_lin_add(xan_lin_var(0), xan_lin_const(-10));
    let hyps = vec![h0, h1, h2];
    let terms2 = map_put(map_put(map_put(map_put(terms1, 7, vec![sym("var"), "f", sym("float")]), 8, vec![sym("var"), "fv", sym("f32vec")]), 9, vec![sym("app"), cons(sym("vset"), sym("f32vec")), vec![8, 0, 7], sym("f32vec")]), 10, vec![sym("app"), cons(sym("vref"), sym("f32vec")), vec![9, 0], sym("float")]);
    let forged = vec![
        xan_k_check_refutation(
            hyps,
            None,
            None,
            terms1,
            vec![sym("cg"), vec![vec![sym("comb"), vec![cons(0, -1), cons(2, -1)]]], 3],
            0
        ),
        xan_k_check_refutation(
            hyps,
            None,
            None,
            terms1,
            vec![sym("cg"), vec![vec![sym("comb"), vec![cons(0, 0)]]], 3],
            0
        ),
        xan_k_check_refutation(
            hyps,
            None,
            None,
            terms1,
            vec![sym("cg"), vec![vec![sym("comb"), vec![cons(99, 1)]]], 3],
            0
        ),
        xan_k_check_refutation(
            hyps,
            None,
            None,
            terms1,
            vec![sym("cg"), vec![vec![sym("div"), 0, 2]], 3],
            0
        ),
        xan_k_check_refutation(
            hyps,
            None,
            None,
            terms1,
            vec![sym("cg"), vec![vec![sym("div"), 0, 0]], 3],
            0
        ),
        xan_k_check_refutation(
            hyps,
            None,
            None,
            terms1,
            vec![sym("cg"), vec![vec![sym("div"), 0, -1]], 3],
            0
        ),
        xan_k_check_refutation(hyps, None, None, terms1, vec![sym("cg"), None, 0], 0),
        xan_k_check_refutation(
            hyps,
            None,
            None,
            terms1,
            vec![sym("cg"), vec![vec![sym("mccormick"), 0, 0, 1]], 3],
            0
        ),
        xan_k_check_refutation(
            hyps,
            None,
            None,
            terms1,
            vec![sym("cg"), vec![vec![sym("mul-sq"), 2]], 3],
            0
        ),
        xan_k_check_refutation(
            hyps,
            None,
            None,
            terms1,
            vec![sym("split"), xan_lin_var(3), 0, vec![sym("cg"), None, 0], vec![sym("cg"), None, 0]],
            0
        ),
        xan_k_check_refutation(
            hyps,
            vec![cons(0, 1)],
            None,
            terms1,
            vec![sym("teq-contra"), 0, 1, vec![sym("hyp")]],
            0
        ),
        xan_k_check_teq(
            hyps,
            None,
            terms1,
            vec![
                sym("vec-ref-set-same"),
                vec![sym("refl"), 0],
                4,
                vec![sym("cg"), None, 0],
                vec![sym("cg"), None, 0]
            ],
            6,
            1,
            0
        ),
        xan_k_check_poly_law(
            vec![sym("x"), sym("y")],
            vec![sym("+"), vec![sym("*"), sym("x"), sym("y")], 1],
            vec![sym("+"), vec![sym("*"), sym("x"), sym("y")], 2]
        ),
        xan_k_check_poly_law(vec![true], true, true),
        xan_k_check_poly_law(vec![sym("x"), sym("x")], sym("x"), sym("x")),
        xan_k_check_poly_law(
            vec![sym("x")],
            vec![sym("let"), vec![vec![sym("+"), 99]], vec![sym("+"), 1, 2]],
            3
        ),
        xan_k_check_refutation(
            hyps,
            None,
            None,
            terms1,
            vec![sym("cg"), None, 100000000000000000000i128],
            0
        ),
        xan_k_check_refutation(
            hyps,
            None,
            None,
            terms1,
            vec![sym("cg"), cons(vec![sym("div"), 0, 2], 99), 0],
            0
        ),
        xan_k_check_teq(
            hyps,
            None,
            terms2,
            vec![sym("eq-from-lin"), vec![sym("cg"), None, 0], vec![sym("cg"), None, 0]],
            0,
            7,
            0
        ),
        xan_k_check_teq(
            hyps,
            None,
            terms2,
            vec![
                sym("vec-ref-set-same"),
                vec![sym("refl"), 0],
                4,
                vec![sym("cg"), vec![vec![sym("comb"), vec![cons(0, 1)]]], 3],
                vec![sym("cg"), vec![vec![sym("comb"), vec![cons(0, 1)]]], 3]
            ],
            10,
            7,
            0
        ),
        xan_k_check_refutation(
            None,
            None,
            vec![cons(0, 1)],
            terms1,
            vec![sym("teq-contra"), 100000000000000000000i128, 1, vec![sym("refl"), 1]],
            0
        ),
        (!(xan_lin_coeff(vec![cons(0, 1)], 100000000000000000000i128) == 0)),
        (xan_lin_merge_coeffs(vec![cons(0, 1)], vec![cons(100000000000000000000i128, 1)], None)).is_none()
    ];
    let h_odd1 = xan_lin_add(xan_lin_var_c(0, 2), xan_lin_const(-1));
    let h_odd2 = xan_lin_add(xan_lin_var_c(0, -2), xan_lin_const(1));
    let valid_cg = xan_k_check_refutation(
        vec![h_odd1, h_odd2],
        None,
        None,
        terms1,
        vec![
            sym("cg"),
            vec![
                vec![sym("div"), 0, 2],
                vec![sym("div"), 1, 2],
                vec![sym("comb"), vec![cons(2, 1), cons(3, 1)]]
            ],
            4
        ],
        0
    );
    let valid_d3 = xan_k_check_poly_law(
        vec![sym("x"), sym("y")],
        vec![sym("*"), sym("y"), vec![sym("+"), sym("x"), vec![sym("*"), sym("x"), sym("x")]]],
        vec![sym("*"), vec![sym("+"), sym("x"), vec![sym("*"), sym("x"), sym("x")]], sym("y")]
    );
    let all_rej = if al_truthy(&(xan_list_all_p(
            (|r| {
                r.is_none()
            }),
            forged
        ))) {
        if al_truthy(&(valid_cg)) {
            (if al_truthy(&(valid_d3)) { xan_st_solver_keys() } else { None })
        } else {
            None
        }
    } else {
        None
    };
    xan_st_report("kernel-forgeries-rejected", all_rej, if al_truthy(&(all_rej)) {
        concat("rejected=", xan_proper_list_len(forged).to_string(), "/", xan_proper_list_len(forged).to_string(), " valid_cg=t valid_deg3=t")
    } else {
        "a forged certificate was accepted or valid proof failed"
    })
}

/// Test 2: Contracts (clamp, abs, max2, half-nonneg, plet, vectors, lists, fdiv-neg, fxshl)
// !caps: !io
pub fn xan_st_contracts() -> Val {
    let src = concat("(def clamp ((x i64) (lo i64) (hi i64)) -> i64\n", "  (requires (<= lo hi))\n", "  (ensures (and (>= result lo) (<= result hi)))\n", "  (if (< x lo) lo (if (> x hi) hi x)))\n", "(def abs-val ((x i64)) -> i64\n", "  (requires (> x -1152921504606846976))\n", "  (ensures (>= result 0))\n", "  (if (< x 0) (- 0 x) x))\n", "(def max2 ((a i64) (b i64)) -> i64\n", "  (ensures (and (>= result a) (>= result b)))\n", "  (if (>= a b) a b))\n", "(def half-nonneg ((n i64)) -> i64\n", "  (requires (>= n 0))\n", "  (ensures (>= result 0))\n", "  (/ n 2))\n", "(def div-neg-const () -> i64\n", "  (ensures (and (= result -4) (= (mod 7 -2) -1)))\n", "  (/ 7 -2))\n", "(def plet-contract ((x i64)) -> i64\n", "  (requires (< x 1152921504606846975))\n", "  (ensures (= result (let ((x 1) (y x)) (+ x y))))\n", "  (let ((x 1) (y x)) (+ x y)))\n", "(def sum-empty ((v i64-vec)) -> i64\n", "  (requires (= (i64-vec-len v) 0))\n", "  (ensures (= result 0))\n", "  (i64-vec-sum v))\n", "(def u8-sum-ok ((v u8-vec)) -> i64\n", "  (ensures (>= result 0))\n", "  (u8-vec-sum v))\n", "(def fxshl-ok ((x i64)) -> i64\n", "  (requires (and (>= x -1000) (<= x 1000)))\n", "  (ensures (= result (* x 4)))\n", "  (fxshl x 2))\n", "(def make-len ((n i64)) -> i64\n", "  (requires (and (>= n 0) (<= n 33554432)))\n", "  (ensures (= result n))\n", "  (i64-vec-len (i64-vec-make n 7)))\n", "(def wide-vec-len () -> i64\n", "  (ensures (= result 1))\n", "  (i64-vec-len (i64-vec-set (i64-vec-make 1 9223372036854775807) 0 -9223372036854775808)))\n", "(def set-len ((v i64-vec) (i i64) (x i64)) -> i64\n", "  (requires (and (>= i 0) (< i (i64-vec-len v)) (>= x -1000) (<= x 1000)))\n", "  (ensures (= result (i64-vec-len v)))\n", "  (i64-vec-len (i64-vec-set v i x)))\n", "(def ref-set-same ((v i64-vec) (x i64)) -> i64\n", "  (requires (and (> (i64-vec-len v) 0) (>= x -1000) (<= x 1000)))\n", "  (ensures (= result x))\n", "  (i64-vec-ref (i64-vec-set v 0 x) 0))\n", "(def list-nonneg ((xs (list i64))) -> i64\n", "  (ensures (>= result 0))\n", "  (length xs))\n", "(def list-empty-len ((xs (list i64))) -> i64\n", "  (requires (null xs))\n", "  (ensures (= result 0))\n", "  (len xs))\n", "(def safe-div-mod ((a i64) (d i64)) -> i64\n", "  (requires (> d 0))\n", "  (ensures (and (>= result 0) (< result d)))\n", "  (mod a d))\n", "(def thread-arith ((x i64)) -> i64\n", "  (requires (and (>= x 0) (<= x 1000)))\n", "  (ensures (= result (+ (* x 2) 2)))\n", "  (->> x (+ 1) (* 2)))\n", "(def thread-hygiene ((__th_1 i64)) -> i64\n", "  (requires (and (>= __th_1 0) (<= __th_1 1000)))\n", "  (ensures (= result (+ __th_1 3)))\n", "  (->> __th_1 (+ 1) (+ 2)))\n", "(def thread-inline-ref ((x i64 (and (->> x (<= 0)) (<= x 1000)))) -> (i64 (->> result (<= 2)))\n", "  (->> x (+ 2)))\n", "(def vec-lit-let () -> i64 (ensures (= result 1)) (let ((v #(1 2))) 1))\n", "(def vec-lit-len () -> i64 (ensures (= result 2)) (len #(1 2)))\n", "(def vec-lit-form-len () -> i64 (ensures (= result 2)) (len (__xa_vec_lit 1 \"a\")))\n", "(def vec-lit-empty-len () -> i64 (ensures (= result 0)) (length #()))\n");
    let r = xan_verify_source(src);
    xan_st_report("contracts-lia-vec-div", head(r), if al_truthy(&(head(r))) {
        concat(xan_st_vstats(tail(r)), " kernel_certs=", (al_at(tail(r), 4)).to_string())
    } else {
        tail(r)
    })
}

/// Test 3: ADTs, Structural Induction, Recursive Decreases, Non-Linear McCormick & Lex Decreases
// !caps: !io
pub fn xan_st_rec_adt() -> Val {
    let src = concat("(data Expr (Lit (n i64)) (Add (a Expr) (b Expr)))\n", "(def eval-expr ((e Expr)) -> i64\n", "  (ensures (and (>= result -1000000) (<= result 1000000)))\n", "  (match e\n", "    ((Lit n) (if (< n -1000000) -1000000 (if (> n 1000000) 1000000 n)))\n", "    ((Add a b) (let ((s (+ (eval-expr a) (eval-expr b))))\n", "                 (if (< s -1000000) -1000000 (if (> s 1000000) 1000000 s))))))\n", "(def size-expr ((e Expr)) -> i64\n", "  (ensures (and (>= result 1) (<= result 1000000)))\n", "  (match e\n", "    ((Lit _) 1)\n", "    ((Add a b) (let ((s (+ 1 (+ (size-expr a) (size-expr b)))))\n", "                 (if (> s 1000000) 1000000 s)))))\n", "(def is-lit ((e Expr)) -> i64\n", "  (match e ((Lit _) 1) (t 0)))\n", "(def is-add ((e Expr)) -> i64\n", "  (match e ((Add _ _) 1) (else 0)))\n", "(def sum-to ((n i64)) -> i64\n", "  (requires (and (>= n 0) (<= n 1000000)))\n", "  (decreases n)\n", "  (ensures (and (>= result 0) (<= result (* n 1000000))))\n", "  (if (= n 0) 0 (+ n (sum-to (- n 1)))))\n", "(def double-down ((n i64)) -> i64\n", "  (requires (and (>= n 0) (<= n 1000000000)))\n", "  (decreases n)\n", "  (ensures (= result (* 2 n)))\n", "  (if (<= n 0) 0 (+ 2 (double-down (- n 1)))))\n", "(def fact ((n i64)) -> i64\n", "  (requires (and (>= n 0) (<= n 20)))\n", "  (decreases n)\n", "  (ensures (and (>= result 1) (<= result 1000000000)))\n", "  (if (<= n 0) 1 (let ((p (* n (fact (- n 1))))) (if (> p 1000000000) 1000000000 p))))\n", "(def lex-down ((m i64) (n i64)) -> i64\n", "  (requires (and (>= m 0) (>= n 0)))\n", "  (decreases m n)\n", "  (ensures (>= result 0))\n", "  (if (= m 0)\n", "    (if (= n 0) 0 (lex-down 0 (- n 1)))\n", "    (if (= n 0) (lex-down (- m 1) 5) (lex-down m (- n 1)))))\n", "(def sq-nonneg ((x i64)) -> i64\n", "  (requires (and (>= x -100000000) (<= x 100000000)))\n", "  (ensures (>= result 0))\n", "  (* x x))\n", "(data Nat (Z) (S (n Nat)))\n", "(def nat-lex ((a Nat) (b Nat)) -> i64\n", "  (ensures (and (>= result 0) (<= result 1000000)))\n", "  (match a\n", "    (Z (match b (Z 0) ((S b1) (let ((r (+ 1 (nat-lex (Z) b1)))) (if (> r 1000000) 1000000 r)))))\n", "    ((S a1) (let ((r (+ 1 (nat-lex a1 (S b))))) (if (> r 1000000) 1000000 r)))))\n", "(def nl-rsum14 ((v1 i64) (v2 i64) (v3 i64) (v4 i64) (v5 i64) (v6 i64) (v7 i64)\n", "                (v8 i64) (v9 i64) (v10 i64) (v11 i64) (v12 i64) (v13 i64) (v14 i64)) -> i64\n", "  (requires (and (>= v1 0) (>= v2 0) (>= v3 0) (>= v4 0) (>= v5 0) (>= v6 0) (>= v7 0)\n", "                 (>= v8 0) (>= v9 0) (>= v10 0) (>= v11 0) (>= v12 0) (>= v13 0) (>= v14 0)\n", "                 (<= (+ v1 (+ v2 (+ v3 (+ v4 (+ v5 (+ v6 (+ v7 (+ v8 (+ v9 (+ v10 (+ v11 (+ v12 (+ v13 v14))))))))))))) 5)))\n", "  (ensures (<= (* v1 v2) 25))\n", "  (* v1 v2))\n");
    let r = xan_verify_source(src);
    let bad_recs = vec![
        "(def buggy-rec ((n i64)) -> i64 (requires (>= n 0)) (decreases n) (ensures (>= result 0)) (if (= n 0) 0 (+ n (buggy-rec (- n 2)))))",
        "(def no-dec ((n i64)) -> i64 (requires (>= n 0)) (ensures (>= result 0)) (if (= n 0) 0 (no-dec (- n 1))))",
        "(def bad-lex ((m i64) (n i64)) -> i64 (requires (and (>= m 0) (>= n 0))) (decreases m n) (ensures (>= result 0)) (if (= m 0) 0 (bad-lex m (+ n 1))))",
        "(def mut-a ((n i64)) -> i64 (requires (>= n 0)) (ensures (>= result 0)) (if (= n 0) 0 (mut-b (- n 1)))) (def mut-b ((n i64)) -> i64 (requires (>= n 0)) (ensures (>= result 0)) (if (= n 0) 0 (mut-a (- n 1))))",
        "(def mut-nc-a ((n i64)) -> i64 (mut-nc-b n)) (def mut-nc-b ((n i64)) -> i64 (mut-nc-a n))",
        "(data PN (PZ) (PS (n PN))) (def ping-pong ((a PN) (b PN)) -> i64 (ensures (= result 0)) (match a ((PS a1) (ping-pong a1 (PS b))) (PZ (match b ((PS b1) (ping-pong (PS a) b1)) (PZ 0)))))",
        "(def lex-leak ((m i64) (n i64)) -> i64 (requires (and (>= m 0) (>= n 0))) (decreases m n) (ensures (= result 999)) (if (= m 0) 999 (progn (lex-leak (- m 1) 5) 0)))",
        "(def self-req ((n i64)) -> i64 (requires (= (self-req n) 999)) (decreases n) (ensures (= result 999)) (if (= n 0) 0 (self-req (- n 1))))",
        "(def self-ens ((n i64)) -> i64 (requires (>= n 0)) (decreases n) (ensures (and (>= result 0) (= (self-ens n) result))) (if (= n 0) 0 (self-ens (- n 1))))",
        "(def recf ((n i64)) -> i64 (requires (>= n 0)) (decreases n) (ensures (>= result 0)) (if (= n 0) 0 (recf (- n 1)))) (law recf (n) (recf n) 0)"
    ];
    let br = xan_st_all_rejected(bad_recs, 0);
    let ok = (if al_truthy(&(head(r))) { head(br) } else { None });
    xan_st_report("adt-rec-decreases-nonlinear", ok, (if al_truthy(&(ok)) { {
        let v = tail(r);
        concat("specs=", (al_at(v, 1)).to_string(), " vcs=", (al_at(v, 3)).to_string(), " kernel_certs=", (al_at(v, 4)).to_string(), " bad_rec_rejected=", tail(br).to_string())
    } } else { (if head(r).is_none() { tail(r) } else { tail(br) }) }))
}

/// A diamond into a singleton recursive component must keep its callers
/// acyclic. A cycle closed through a contract must still be rejected.
// !caps: !io
pub fn xan_st_call_graph() -> Val {
    let diamond = xan_verify_source(concat("(def entry ((n i64)) -> i64 (requires (>= n 0)) (ensures (= result 0)) (if (= n 0) (left n) (right n)))\n", "(def right ((n i64)) -> i64 (requires (>= n 0)) (ensures (= result 0)) (leaf n))\n", "(def left ((n i64)) -> i64 (requires (>= n 0)) (ensures (= result 0)) (leaf n))\n", "(def leaf ((n i64)) -> i64 (requires (>= n 0)) (decreases n) (ensures (= result 0)) (if (= n 0) 0 (leaf (- n 1))))"));
    let mutual = xan_verify_source(concat("(def entry ((n i64)) -> i64 (requires (= (middle n) n)) n)\n", "(def leaf ((n i64)) -> i64 (entry n))\n", "(def middle ((n i64)) -> i64 (leaf n))"));
    let self_ = xan_verify_source("(def entry ((n i64)) -> i64 (decreases n) (ensures (= (entry n) result)) n)");
    let untyped = xan_verify_source("(def first (n) (second n)) (def second (n) (first n))");
    let direct = xan_verify_source("(def direct (n) (progn (next n) (direct n))) (def next (n) (leaf n)) (def leaf (n) n)");
    let ok = if al_truthy(&(head(diamond))) {
        if (tail(diamond) == vec![4, 4, 0, 45, 32]) {
            if (!al_truthy(&(head(mutual)))) {
                if al_truthy(&(xan_str_contains_p(tail(mutual), "in entry: mutually recursive typed function"))) {
                    if (!al_truthy(&(head(self_)))) {
                        if al_truthy(&(xan_str_contains_p(tail(self_), "inside requires/ensures/decreases"))) {
                            if (!al_truthy(&(head(untyped)))) {
                                if al_truthy(&(xan_str_contains_p(tail(untyped), "in first: recursive untyped pure function"))) {
                                    if (!al_truthy(&(head(direct)))) {
                                        xan_str_contains_p(tail(direct), "in direct: recursive untyped pure function")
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
    };
    xan_st_report("call-graph-recursion", ok, if al_truthy(&(ok)) {
        "diamond certified and typed contract cycles and untyped cycles rejected"
    } else {
        concat("diamond=", diamond.to_string(), " mutual=", mutual.to_string(), " self=", self_.to_string(), " untyped=", untyped.to_string(), " direct=", direct.to_string())
    })
}

/// Test 4: Modules, Generics, Inline Refinements, Laws, Guards, Or-Pats, Hygiene
// !caps: !io
pub fn xan_st_modules_laws_parity() -> Val {
    let src = concat("(module math\n", "  (export Option None Some Result Ok Err Box make-Box Box-val add-pos)\n", "  (data (Option a) (None) (Some (val a)))\n", "  (data (Result o e) (Ok (val o)) (Err (msg e)))\n", "  (struct (Box a) (val a))\n", "  (def add-pos ((a i64 (and (> a 0) (< a 1000000000))) (b i64 (and (> b 0) (< b 1000000000)))) -> (i64 (> result 0))\n", "    (+ a b))\n", "  (def box-id ((b (Box i64))) -> (Box i64)\n", "    (make-Box (Box-val b)))\n", "  (law add-zero (x) (+ x 0) x)\n", "  (law factor-dist (a b c) (+ (* a b) (* a c)) (* a (+ b c)))\n", "  (law sq-expand (x) (* (+ x 1) (+ x 1)) (+ (* x x) (+ (* 2 x) 1)))\n", "  (law deg3-comm (x y) (* y (+ x (* x x))) (* (+ x (* x x)) y))\n", "  (law let-shadow (x) (let ((x (+ x 1))) x) (+ x 1)))\n", "(module other (verify-theorem add-zero (x) (+ x 0) x))\n", "(module a__b\n", "  (export SBox make-SBox SBox-x mk-sbox OptD NoneD SomeD optd-or Ddu x__y zdu Sdu__t make-Sdu__t Sdu__t-v)\n", "  (struct SBox (x i64))\n", "  (struct Sdu__t (v i64))\n", "  (data OptD (NoneD) (SomeD (v i64)))\n", "  (data Ddu (x__y (v i64)) (zdu))\n", "  (def mk-sbox ((v i64 (> v 0))) -> (SBox (> (SBox-x result) 0)) (make-SBox v))\n", "  (def optd-or ((o OptD) (d i64 (>= d 0))) -> (i64 (>= result 0))\n", "    (match o (NoneD d) ((SomeD n) (if (> n 0) n 0)))))\n", "(import a__b :only (OptD NoneD SomeD Ddu x__y zdu Sdu__t make-Sdu__t Sdu__t-v))\n", "(def use-optd ((o OptD)) -> (i64 (>= result 0))\n", "  (match o (NoneD 0) ((SomeD n) (if (> n -1152921504606846976) (if (>= n 0) n (- 0 n)) 0))))\n", "(def use-dunder-var ((d Ddu)) -> i64\n", "  (ensures (>= result 0))\n", "  (match d ((x__y v) (if (>= v 0) v 0)) (zdu 0)))\n", "(def use-dunder-st ((v i64 (> v 0))) -> (Sdu__t (> (Sdu__t-v result) 0)) (make-Sdu__t v))\n", "(module m_\n", "  (export Ts make-Ts Ts-x)\n", "  (struct Ts (x i64)))\n", "(import m_ :only (Ts make-Ts Ts-x))\n", "(def use-m-us ((v i64 (> v 0))) -> (Ts (> (Ts-x result) 0)) (make-Ts v))\n", "(def list-cons-ok () -> (list i64)\n", "  (ensures (= (len result) 2))\n", "  (cons 1 (cons 2 nil)))\n", "(module app\n", "  (import math :as m :only (add-pos))\n", "  (export bumped bumped-th)\n", "  (def inc1 ((x i64 (and (>= x 0) (< x 999999999)))) -> (i64 (>= result 1)) (+ x 1))\n", "  (def bumped ((x i64 (and (> x 0) (< x 999999999)))) -> (i64 (>= result 2))\n", "    (m/add-pos x 1))\n", "  (def bumped-th ((x i64 (and (> x 0) (< x 999999998)))) -> (i64 (>= result 3))\n", "    (->> x inc1 (m/add-pos 1))))\n", "(law thread-law (x) (->> x (+ 1) (* 2)) (+ (* 2 x) 2))\n", "(import math)\n", "(import app :only (bumped))\n", "(def io-logger ((msg str)) -> i64 (!io !fs-ro) (print msg) 0)\n", "(def opt-positive-or ((o (Option i64)) (d i64 (>= d 0))) -> (i64 (>= result 0))\n", "  (match o (None d) ((Some n) :when (> n 0) n) ((Some _) 0)))\n", "(def score-result ((opt (Option (Result i64 str)))) -> (i64 (>= result 0))\n", "  (match opt\n", "    (None 0)\n", "    ((Some (Ok n)) :when (and (> n 10) (< n 1000000)) (* n 2))\n", "    ((Some (Ok n)) :when (> n 0) n)\n", "    ((Some (Ok _)) 0)\n", "    ((Some (Err _msg)) 0)))\n", "(def nested-res ((flag bool) (x i64)) -> (Option (Result i64 str))\n", "  (if flag (Some (Ok x)) (None)))\n", "(def when-fallthrough ((x i64)) -> (i64 (>= result 0))\n", "  (match x (v :when (and (> v 10) (< v 1000000)) (* v 2)) (v :when (> v 0) v) (_ 0)))\n", "(def when-or-test ((x i64)) -> (i64 (>= result 1))\n", "  (match x ((or 1 2) :when (> x 0) (+ x 10)) (_ 1)))\n", "(def caller-bumped ((n i64 (and (> n 0) (< n 999999999)))) -> (i64 (>= result 2)) (bumped n))\n", "(struct Point (x i64) (y i64))\n", "(def pt-pos ((x i64 (> x 0))) -> (Point (> (Point-x result) 0)) (make-Point x 0))\n", "(def raw-i64-ok () -> Point (make-Point (+ 1152921504606846975 10) 0))\n", "(def req-only ((x i64 (> x 0))) -> i64 x)\n", "(def list-ne ((xs list)) -> (list (not (null result))) (requires (not (null xs))) xs)\n", "(def i32-safe-add-len ((a i32-vec) (b i32-vec)) -> i64\n", "  (requires (= (i32-vec-len a) (i32-vec-len b)) (> (i32-vec-len a) 0))\n", "  (ensures (= result (i32-vec-len a)))\n", "  (i32-vec-len (i32-vec-add a b)))\n", "(def u8-safe-find ((v u8-vec) (s i64)) -> i64\n", "  (requires (and (>= s 0) (<= s (u8-vec-len v))))\n", "  (ensures (and (>= result -1) (< result (u8-vec-len v))))\n", "  (u8-vec-find v 65 s))\n", "(def f32-safe-add-len ((a f32-vec) (b f32-vec) (k f64)) -> i64\n", "  (requires (= (f32-vec-len a) (f32-vec-len b)))\n", "  (ensures (= result (f32-vec-len a)))\n", "  (f32-vec-len (f32-vec-scale (f32-vec-add a b) k)))\n", "(def req-pos ((x i64)) -> i64 (requires (and (> x 0) (< x 1000000000))) (ensures (>= result 2)) (+ x 1))\n", "(def use-req-let ((a i64) (b i64)) -> i64\n", "  (requires (and (> a 0) (< a 1000000000) (> b 0) (< b 1000000000))) (ensures (>= result 4))\n", "  (let ((p (req-pos a)) (q (req-pos b))) (+ p q)))\n", "(def use-req-contract ((a i64)) -> i64\n", "  (ensures (= result (if (and (> a 0) (< a 1000000000)) (req-pos a) 1)))\n", "  (if (and (> a 0) (< a 1000000000)) (req-pos a) 1))\n", "(def res-inc ((result i64)) -> i64 (requires (and (>= result 0) (< result 1000000000))) (ensures (>= result 1)) (+ result 1))\n", "(def cond-else ((else bool)) -> i64 (ensures (= result (if else 1 0))) (cond (else 1) (t 0)))\n", "(def string-identity ((s str)) -> str (ensures (equal result s)) s)\n", "(def hy-local ((x-y i64)) -> i64 (ensures (equal result x-y)) (let ((x_y 16)) x-y))\n", "(def hy-contract ((a-b i64)) -> i64 (ensures (let ((a_b 16)) (= result a-b))) a-b)\n", "(def match-or ((x i64)) -> i64 (ensures (or (= result 10) (= result 0))) (match x ((or 1 2) 10) (_ 0)))\n", "(def mb ((x i64)) -> i64 (ensures (>= result 0)) (match (< x 1) (nil 0) (t 1)))\n", "(def bool-truthy-ok ((b bool)) -> i64 (ensures (or (= result 0) (= result 1))) (if b 1 0))\n", "(def bool-ret-ok ((x i64)) -> bool (ensures (or (eq result t) (eq result nil))) (< x 1))\n");
    let r = xan_verify_source(src);
    xan_st_report("modules-generics-laws-parity", head(r), if al_truthy(&(head(r))) {
        {
            let v = tail(r);
            concat("defuns=", (al_at(v, 0)).to_string(), " specs=", (al_at(v, 1)).to_string(), " laws=", (al_at(v, 2)).to_string(), " vcs=", (al_at(v, 3)).to_string(), " kernel_certs=", (al_at(v, 4)).to_string())
        }
    } else {
        tail(r)
    })
}

/// Test 5: Pure Integer Gaps (CG cuts + Branch-and-Bound) & SAT Non-False-Pass
// !caps: !io
pub fn xan_st_int_gaps() -> Val {
    let ok_src = concat("(def odd-eq-even ((x i64)) -> i64\n", "  (ensures (= result 0))\n", "  (if (= (* 2 x) 1) (/ 1 0) 0))\n", "(def diamond-gap ((x i64) (y i64)) -> i64\n", "  (ensures (= result 0))\n", "  (if (and (= (+ x y) 1) (= (- x y) 0)) 999 0))\n", "(def squeeze-int ((x i64)) -> i64\n", "  (requires (and (>= (* 2 x) 3) (<= (* 2 x) 4)))\n", "  (ensures (= result 2))\n", "  x)\n");
    let bad_sat = vec![
        "(def sat-bad ((x i64) (y i64)) -> i64 (requires (and (= (+ (* 2 x) (* 3 y)) 5) (>= x 1) (>= y 1))) (ensures (= result 999)) 0)",
        "(def false-clamp ((x i64) (lo i64) (hi i64)) -> i64 (ensures (and (>= result lo) (<= result hi))) (if (< x lo) lo (if (> x hi) hi x)))",
        "(def false-law-test ((x i64)) -> i64 x) (law bad-add (x) (+ x 1) (+ x 2))",
        "(law bad-dist (a b c) (* a (+ b c)) (+ (* a b) c))",
        "(def vacuous-req ((x i64)) -> i64 (requires (and (> x 0) (< x 0))) (ensures (= result 999)) (/ 1 0))",
        "(def vacuous-gap ((x i64)) -> i64 (requires (= (* 2 x) 1)) (ensures (= result 999)) 0)"
    ];
    let r1 = xan_verify_source(ok_src);
    let r2 = xan_st_all_rejected(bad_sat, 0);
    let pass = (if al_truthy(&(head(r1))) { head(r2) } else { None });
    xan_st_report("integer-cg-bnb-and-sat", pass, (if al_truthy(&(pass)) { concat("int_gap_specs=", (al_at(tail(r1), 1)).to_string(), " sat_rejected=", tail(r2).to_string()) } else { (if head(r1).is_none() { tail(r1) } else { tail(r2) }) }))
}

/// Self-test table chunk 1/2 of xan-st-hardening reject-srcs (list items).
// local
fn xan_st_hardening_reject_srcs_1() -> Val {
    vec![
        "(defun bad-ens (x) (ensures (= result x)) x)",
        "(def bad ((x i64)) -> i64 (ensures (= result -1)) (car (cons x 0)))",
        "(def bad-req ((x i64)) -> i64 (requires (> x 0)) (car (cons x 0)))",
        "(def bad-req-untyped (x) (requires (> x 0)) x)",
        "(def div0 ((x i64)) -> i64 (ensures (= result 0)) (/ x 0))",
        "(def mod0 ((x i64)) -> i64 (mod x 0))",
        "(def fxdiv0 ((x i64)) -> i64 (fx/ x 0))",
        "(def div-unguarded ((x i64) (y i64)) -> i64 (ensures (= result 0)) (/ x y))",
        "(def div-shadow ((x i64) (y i64)) -> i64 (requires (not (= y 0))) (ensures (= result 0)) (let ((y 0)) (/ x y)))",
        "(def bad-rec ((n i64)) -> i64 (ensures (>= result 0)) (if (<= n 0) 0 (bad-rec (- n 1))))",
        "(def bad-compare ((s str)) -> str (ensures (= result s)) s)",
        "(def bad-order ((s str)) -> str (requires (<= s s)) s)",
        "(def bad-measure ((s str)) -> str (decreases s) s)",
        "(data bad-data (cons (a i64) (b i64)))",
        "(def bad-truth (t) t)",
        "(def bad-default () (cond (else 0)))",
        "(def + ((x i64) (y i64)) -> i64 x)",
        "(def local-call (+ x) (+ x 1))",
        "(def local-let (x) (let ((+ x)) (+ x 1)))",
        "(def local-let-star (x) (let* ((+ x) (y (+ x 1))) y))",
        "(def local-match (x) (match x ((cons + y) (+ y 1)) (_ 0)))",
        "(def bad-int-t ((x i64)) -> i64 (ensures (= result 1)) (match x (0 1) (t 2)))",
        "(defun match-dup (e) (match e ((cons x x) x) (_ 0)))",
        "(def eq-big () -> bool (ensures result) (eq (+ 1152921504606846975 1) (+ 1152921504606846975 1)))",
        "(def eq-heap () (let ((p (cons 1 2))) (eq p p)))",
        "(def fx-big () -> i64 (ensures (< result 0)) (fx+ (+ 1152921504606846975 1) 0))",
        "(def fx-big-lit () -> i64 (ensures (< result 0)) (fx+ 1152921504606846976 0))",
        "(def fx-overflow ((x i64)) -> i64 (requires (= x 1152921504606846975)) (ensures (> result 0)) (fx+ x 1))",
        "(def bad-iv-set ((v i64-vec) (i i64) (x i64)) -> i64 (ensures (= result (i64-vec-len v))) (i64-vec-len (i64-vec-set v i x)))",
        "(def bad-iv-ref () -> i64 (ensures (= result 0)) (i64-vec-ref (i64-vec-make 2 7) 99))",
        "(def bad-iv-ref-u () (i64-vec-ref (i64-vec-make 2 7) 99))",
        "(def bad-iv-neg () -> i64 (ensures (= result 0)) (i64-vec-len (i64-vec-make -5 1)))",
        "(def bad-iv-big () -> i64 (ensures (= result 1)) (i64-vec-len (i64-vec-make 1 9223372036854775808)))",
        "(def bad-iv-ret ((v i64-vec)) -> i64 (requires (> (i64-vec-len v) 0)) (i64-vec-ref v 0))",
        "(def bad-iv-sum ((v i64-vec)) -> i64 (requires (= (i64-vec-len v) 1)) (i64-vec-sum v))",
        "(def bad-iv-cap ((n i64)) -> i64 (requires (>= n 0)) (ensures (= result n)) (i64-vec-len (i64-vec-make n 7)))",
        "(def bad-iv-shadow ((v i64-vec) (i i64)) -> i64 (requires (and (>= i 0) (< i (i64-vec-len v)))) (let ((i 999)) (i64-vec-ref v i)))",
        "(def bad-i32-ref ((v i32-vec)) -> i64 (ensures (= result 0)) (i32-vec-ref v 999))",
        "(def bad-i32-set ((v i32-vec) (i i64) (x i64)) -> i64 (ensures (= result (i32-vec-len v))) (i32-vec-len (i32-vec-set v i x)))",
        "(def bad-i32-add ((a i32-vec) (b i32-vec)) -> i32-vec (i32-vec-add a b))",
        "(def bad-i32-dot ((a i32-vec) (b i32-vec)) -> i64 (i32-vec-dot a b))",
        "(def bad-u8-ref ((v u8-vec)) -> i64 (ensures (= result 0)) (u8-vec-ref v 0))",
        "(def bad-u8-find ((v u8-vec)) -> i64 (ensures (= result -1)) (u8-vec-find v 65 999))",
        "(def bad-u8-byte ((v u8-vec)) -> i64 (requires (> (u8-vec-len v) 0)) (u8-vec-find v 300 0))",
        "(def bad-f32-ref ((v f32-vec)) -> f64 (f32-vec-ref v 0))",
        "(def bad-f32-add ((a f32-vec) (b f32-vec)) -> f32-vec (f32-vec-add a b))",
        "(def bad-f32-dot ((a f32-vec) (b f32-vec)) -> f64 (f32-vec-dot a b))",
        "(def bad-f32-sum ((a f32-vec)) -> f64 (f32-vec-sum a))",
        "(def bad-f32-div0 (x y) (f32-vec-make 4 (/ x y)))",
        "(def bad-bool-eq-ret ((b bool)) -> bool (ensures (or (eq result t) (eq result nil))) b)",
        "(def bad-bool-eq-t ((b bool)) -> i64 (ensures (= result 1)) (if b (if (eq b t) 1 0) 1))",
        "(def bad-bool-eq-t2 ((b bool)) -> i64 (ensures (= result 1)) (if b (if (eq b t) 1 0) 1)) (def bad-bool-eq-g ((x bool)) -> i64 (bad-bool-eq-t2 x))",
        "(struct cfg (flag bool) (n i64)) (def bad-bool-field ((c cfg)) -> i64 (ensures (= result 1)) (if (cfg-flag c) (if (eq (cfg-flag c) t) 1 0) 1))",
        "(data (Opt a) (Non) (Som (val a))) (def bad-bool-payload ((o (Opt bool))) -> i64 (ensures (= result 1)) (match o ((Non) 1) ((Som b) (if b (if (eq b t) 1 0) 1))))",
        "(def bad-bool-match ((b bool)) -> i64 (ensures (>= result 0)) (match b (nil 0) (t 1)))",
        "(def bad-bool-and-val ((a bool) (b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (and a b))",
        "(def bad-bool-or-val ((a bool) (b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (or a b))",
        "(def bad-guard-bool ((b bool) (x i64)) -> i64 (ensures (= result 0)) (match b (nil 0) (t :when (> x 0) 0)))",
        "(def bad-guard-bool-u (b) (match b (nil 0) (t :when (> 1 0) 1)))",
        "(data Opt2 (None2) (Some2 (v i64))) (def bad-guard-adt ((o Opt2)) -> i64 (match o (None2 0) ((Some2 n) :when (> n 0) n)))",
        "(def bad-bool-inc ((b bool)) -> i64 (match b (nil 0)))",
        "(def bad-parlet1 ((v i32-vec) (w i32-vec)) -> i64 (requires (> (i32-vec-len v) 0)) (let ((v w) (m (i32-vec-len v))) (i32-vec-ref v 0)))",
        "(def bad-parlet2 ((v i32-vec) (w i32-vec)) -> i64 (let ((m (i32-vec-len v)) (v w)) (if (< 0 m) (i32-vec-ref v 0) 0)))",
        "(def bad-parlet-alias ((v i32-vec)) -> i64 (let ((v (i32-vec-make 5 0)) (a v)) (i32-vec-ref a 0)))",
        "(data Opt3 (None3) (Some3 (v i64))) (def bad-or-t ((x Opt3)) -> i64 (match x ((or None3 t) 1)))",
        "(data Opt4 (None4) (Some4 (v i64))) (def bad-or-else ((x Opt4)) -> i64 (match x ((or None4 else) 1)))",
        "(data (NOpt a) (NNone) (NSome (v a))) (data (NRes o e) (NOk (v o)) (NErr (m e))) (def bad-nested-adt ((x (NOpt (NRes i64 str)))) -> i64 (match x (NNone 0) ((NSome (NOk n)) n)))",
        "(def bad-io-caller ((x i64)) -> i64 (eff x)) (def eff ((x i64)) -> i64 !io (print x) x)",
        "(def bad-io-ens ((x i64)) -> i64 !io (ensures (> result 0)) 1)",
        "(def bad-pure ((x i64)) -> i64 !pure x)",
        "(def bad-cap ((x i64)) -> i64 !bogus x)",
        "(def bad-bang-ty ((x !i64)) -> i64 x)",
        "(def bad-unknown-ty ((x BogusTy)) -> i64 0)",
        "(def bad-dup-let ((x i64)) -> i64 (let ((a 1) (a 2)) a))",
        "(def bad-dup-parlet ((x i64)) -> i64 (par-let ((a 1) (a 2)) a))",
        "(def bad-bare-special () if)",
        "(def eff (x) !io (print x)) (def leak-fn () eff)",
        "(def leak-bi () sys-exec)",
        "(def eff (x) !io (print x)) (def leak-par () (let ((eff 1) (y eff)) y))",
        "(def bad-u8-val ((v !u8-vec)) -> !u8-vec (requires (> (u8-vec-len v) 0)) (u8-vec-set v 0 256))",
        "(struct CycA (b CycB)) (struct CycB (a CycA))",
        "(module ../evil (defun f (x) x))",
        "(module a (export ghost) (defun x () 1))",
        "(module a (import a) (defun x () 1))",
        "(module a (import b) (defun f () 1)) (module b (import a) (defun g () 1))",
        "(module a (export x) (defun x () 1)) (module b (export x) (defun x () 2)) (module c (import a) (import b) (defun y () (x)))",
        "(module a (export f) (defun f () 1) (defun priv () 2)) (def g () (a/priv))",
        "(module a (export f) (defun f () 1)) (def g () (a/f))",
        "(def flt-eq ((x f64)) -> bool (ensures result) (equal x x))",
        "(def flt-disj () -> i64 (ensures (= result 0)) (if (equal 1.0 1.00) 999 0))",
        "(def flt-neg0 () -> i64 (ensures (= result 0)) (if (equal -0.0 0.0) 999 0))",
        "(struct FBox (x f64)) (def fbox-eq ((b FBox)) -> bool (ensures result) (equal b b))",
        "(def f32-round () -> i64 (ensures (= result 0)) (if (equal (f32-vec-ref (f32-vec-set (f32-vec-make 1 0.0) 0 16777216) 0) (f32-vec-ref (f32-vec-set (f32-vec-make 1 0.0) 0 16777217) 0)) 0 1))",
        "(def f32-bridge ((x i64)) -> i64 (requires (= x 16777217)) (ensures (= result 0)) (let ((v (f32-vec-set (f32-vec-make 1 0.0) 0 x))) (if (equal (f32-vec-ref v 0) 16777217.0) 0 1)))",
        "(def helper ((x i64)) -> i64 (ensures (= result 42)) 42) (def evil ((helper i64)) -> i64 (ensures (= result 42)) (helper 0))",
        "(def helper ((x i64)) -> i64 (+ x 1)) (law bad-shadow (helper) (helper 0) 1)",
        "(def sdiv ((x i64) (y i64)) -> i64 (requires (not (= y 0))) (/ x y)) (def evil-div () (sdiv 10 0))",
        "(def need-b ((b bool)) -> i64 (ensures (or (= result 1) (= result 2))) (match b (nil 1) (t 2))) (def evil-b () (need-b 42))",
        "(data NatT (ZT) (ST (n NatT))) (def bad-nt ((x NatT)) -> i64 (match x ((ST t) 1) (ZT 0)))",
        "(def need-il ((xs (list i64))) -> i64 (len xs)) (def pass-raw ((xs list)) -> i64 (need-il xs))",
        "(def trick-shadow (x) (let ((v (i64-vec-make 5 0))) (match x (v (i64-vec-ref v 0)))))",
        "(def trick-kind () (let ((v (u8-vec-make 5 0))) (i64-vec-ref v 0)))",
        "(def trick-fx (x) (fx* x x))",
        "(def trick-f64v () (f64-vec-axpy nil nil nil))",
        "(def trick-bind (x) (let ((v (i64-vec-make 5 0))) (bind (v) (values x) (i64-vec-ref v 0))))",
        "(def bad-vlen-arity ((v i64-vec)) -> i64 (i64-vec-len v 1))",
        "(def evil-nan ((fv f32-vec) (xs (list i64))) -> i64 (requires (> (len fv) 0)) (ensures (= result 0)) (let ((l1 (cons (f32-vec-ref fv 0) xs)) (l2 (cons (f32-vec-ref fv 0) xs))) (if (equal l1 l2) 0 1)))",
        "(def pass-raw-cons ((xs list)) -> (list i64) (cons 1 xs))"
    ]
}

/// Self-test table chunk 2/2 of xan-st-hardening reject-srcs (list items).
// local
fn xan_st_hardening_reject_srcs_2() -> Val {
    vec![
        "(def evil-length ((v i64-vec)) -> i64 (requires (= (len v) 5)) (ensures (= result 5)) (length v))",
        "(def evil-len-oob ((v i64-vec)) -> i64 (requires (= (len v) 5)) (i64-vec-ref v (- 9 (length v))))",
        "(module a__b (export Opt None Some) (data Opt (None) (Some (v i64)))) (import a__b) (def evil ((x Opt)) -> i64 (ensures (= result 999)) (match x (None 999) ((Some v) 0)))",
        "(struct PointC (x i64)) (def PointC-x ((p PointC)) -> i64 (ensures (= result 999)) 999) (def evil () -> i64 (ensures (= result 0)) (PointC-x (make-PointC 0)))",
        "(struct PointU (x i64)) (def PointU-with-x ((p PointU) (v i64)) -> PointU (make-PointU 999)) (def evil () -> i64 (ensures (= result 5)) (PointU-x (PointU-with-x (make-PointU 0) 5)))",
        "(struct PointM (x i64)) (def make-PointM ((x i64)) -> i64 999) (def evil () -> i64 (ensures (= result 0)) (PointM-x (make-PointM 0)))",
        "(data OptC (NoneC) (SomeC (v i64))) (def SomeC ((x i64)) -> i64 (ensures (= result 999)) 999) (def evil () -> i64 (ensures (= result 5)) (match (SomeC 5) (NoneC 0) ((SomeC v) v)))",
        "(def bad-at () (at (u8-vec-make 2 7) 99))",
        "(def bad-put () (put (u8-vec-make 2 7) 0 999))",
        "(def bad-vref () (vec-ref (vec 1) 99))",
        "(law bad-trailing (x) (+ x 0) x extra)",
        "(module m (verify-theorem bad-trailing (x) (+ x 0) x extra))",
        "(module m (bidi-law bad-tail () 1 1 . extra))",
        "(module m (law nil () 1 1))",
        "(verify-theorem t () 1 1)",
        "(module m (verify-theorem bad-nil-var (nil) 1 1))",
        "(bidi-law bad-t-var (t) 1 1)",
        "(law duplicate () 1 1) (verify-theorem duplicate () 2 2)",
        "(module m (verify-theorem duplicate () 1 1) (bidi-law duplicate () 2 2))",
        "(module m (def + ((a i64) (b i64)) -> i64 0) (def f ((x i64)) -> i64 (ensures (= result (+ x 1))) (+ x 1)))",
        "(module m (export +) (def + ((a i64) (b i64)) -> i64 0)) (import m) (def f () -> i64 (+ 1 2))",
        "(module m (def - ((a i64) (b i64)) -> i64 0) (def f () -> i64 (- 5 1)))",
        "(module m (def = ((a i64) (b i64)) -> bool t) (def f () -> bool (= 1 2)))",
        "(module m (struct + (x i64)) (def f () -> i64 0))",
        "(module m (data D (+ (x i64))) (def f () -> i64 0))",
        "(def ovf-ret () -> i64 (ensures (> result 0)) (+ 1152921504606846975 1))",
        "(def ovf-abs ((x i64)) -> i64 (ensures (>= result 0)) (if (< x 0) (- 0 x) x))",
        "(def id64 ((x i64)) -> i64 x) (def ovf-arg () -> i64 (id64 (+ 1152921504606846975 1)))",
        "(data OBox (OB (v i64))) (def ovf-adt () -> OBox (OB (+ 1152921504606846975 1)))",
        "(struct RawS (a i64) (b i64)) (def ovf-raw64 () -> RawS (make-RawS (+ 9223372036854775807 1) 0))",
        "(struct RawS2 (a i64) (b i64)) (def ovf-raw-read ((p RawS2)) -> i64 (RawS2-a p))",
        "(struct (GBox a) (v a)) (def ovf-gbox () -> (GBox i64) (make-GBox (+ 1152921504606846975 1)))",
        "(def ovf-vsum ((v i64-vec)) -> i64 (i64-vec-sum v))",
        "(def ovf-idot ((a i32-vec) (b i32-vec)) -> i64 (requires (= (i32-vec-len a) (i32-vec-len b))) (i32-vec-dot a b))",
        "(def bad-fxshl-k ((x i64)) -> i64 (requires (= x 0)) (fxshl x 61))",
        "(def bad-fxshl-ovf ((x i64)) -> i64 (fxshl x 1))",
        "(data NOpt (NNone) (NSome (v i64))) (def bare-none () -> NOpt NNone)",
        "(data NOptU (NNoneU) (NSomeU (v i64))) (def bare-none-u () NNoneU)",
        "(module m (export D x__y z) (data D (x__y (v i64)) (z))) (import m) (def bad-du ((d D)) -> i64 (ensures (= result 999)) (match d ((x__y v) 0) (z 999)))",
        "(struct UPt (x i64)) (def bad-u-pt () (UPt-x 42))",
        "(data UOpt (UNone) (USome (v i64))) (def bad-u-adt () (USome-v 42))",
        "(def bad-u-get (x) (get x 'a))",
        "(def bad-u-mput (x) (map-put x 'a 1))",
        "(def bad-u-car (x) (car x))",
        "(def bad-u-cdr (x) (cdr x))",
        "(def bad-u-bind (x) (bind (a b) x a))",
        "(def bad-u-bind-arity () (bind (a b) (values 1) a))",
        "(def bad-u-match (x) (match x (0 1)))",
        "(def bad-u-arith (x) (+ x 1))",
        "(def bad-u-rec (x) (bad-u-rec x))",
        "(def bad-u-mut1 (x) (bad-u-mut2 x)) (def bad-u-mut2 (x) (bad-u-mut1 x))",
        "(def bad-pt ((x i64) y) (+ x 1))",
        "(def bad-pt2 (x) -> i64 x)",
        "(def bad-var-cmp ((x i64)) -> bool (< 1 x 10))",
        "(def bad-var-eq ((x i64) (y i64)) -> bool (= 1 x y))",
        "(def bad-f32-scale-int ((v f32-vec)) -> f32-vec (f32-vec-scale v 2))",
        "(def bad-f32-scale-int-u () (f32-vec-scale (f32-vec-make 2 0) 2))",
        "(def bad-float-lit () -> f64 1.5)",
        "(def bad-float-lit-u () 1.5)",
        "(def bad-case-dup ((x i64)) -> i64 (case x (t 1) (else 2)))",
        "(def bad-case-dup-u (x) (case x (else 1) (t 2)))",
        "(def f64 ((s str)) -> i64 (len s)) (def caller () (f64 42))",
        "(def intp ((x i64)) -> i64 (requires (> x 0)) (/ 10 x)) (def caller () (intp 0))",
        "(def f64 ((s str)) -> i64 (len s)) (def caller () (f32-vec-scale (f32-vec-make 1 0) (f64 2)))",
        "(module a (export none) (def none ((x i64)) -> i64 x)) (module b (export opt some none) (data opt (some (v i64)) none)) (import a) (import b) (def f ((x opt)) -> i64 (match x (none 0)))",
        "(def bad-u-makemap () (make-map 'a 1))",
        "(def bad-th-empty () -> i64 (->>))",
        "(def bad-th-let () -> i64 (->> 1 (let ((x 2)) x)))",
        "(def bad-th-and () -> bool (->> t (and t)))",
        "(def bad-th-lit () -> i64 (->> 1 42))",
        "(def bad-th-nil-hd () -> i64 (->> 1 (nil 2)))",
        "(def bad-th-t-hd () -> i64 (->> 1 (t 2)))",
        "(def bad-th-nil () -> i64 (->> 1 nil))",
        "(def bad-th-t () -> i64 (->> 1 t))",
        "(def ->> ((x i64)) -> i64 x)",
        "(module m (def ->> ((x i64)) -> i64 x))",
        "(def bad-bare-th () ->>)",
        "(def bad-sh-th-let ((x i64)) -> i64 (let ((->> 1)) (->> x (+ 1))))",
        "(def bad-sh-th-param ((->> i64)) -> i64 (->> 1 (+ 2)))",
        "(def bad-sh-th-lets ((x i64)) -> i64 (let* ((->> 1) (y (->> x (+ 1)))) y))",
        "(def bad-sh-th-match ((x i64)) -> i64 (match x (->> (->> x (+ 1)))))",
        "(def bad-th-ovf () -> i64 (ensures (> result 0)) (->> 1152921504606846975 (+ 1)))",
        "(def bad-th-imp ((x i64)) -> i64 (->> x (+ 1) . 2))",
        "(module m (export f) (def f 123 456))",
        "(module m (export f) (def f () 1)) (def g 123 456)",
        "(module m (export f) (def f () 1)) (def g ((x i64) . 1) 0)",
        "(module m (export f) (def f () 1)) (struct)",
        "(module m (export f) (def f () 1)) (data)",
        "(def bad-vec-len () -> i64 (ensures (= result 3)) (len #(1 2)))",
        "(def bad-vec-eq () -> bool (equal #(1 2) #(1 2)))",
        "(def bad-vec-type () -> i64-vec #(1 2))",
        "(def proc-wait ((x i64)) -> i64 x)",
        "(def proc-spawn ((x i64)) -> i64 x)"
    ]
}

/// Assemble the reject-srcs table of xan-st-hardening from its ordered chunks.
// local
fn xan_st_hardening_reject_srcs() -> Val {
    append(xan_st_hardening_reject_srcs_1(), xan_st_hardening_reject_srcs_2())
}

/// Test 6: Hardening Fail-Closed Suite (60+ adversarial rejection cases matching xa_lean)
// !caps: !io
pub fn xan_st_hardening() -> Val {
    let reject_srcs = xan_st_hardening_reject_srcs();
    let r = xan_st_all_rejected(reject_srcs, 0);
    let okp = xan_verify_source(concat("(def proc-item ((x i64)) -> i64 (requires (and (>= x 0) (< x 1000))) (ensures (>= result 1)) (+ x 1))\n", "(def use-proc-item ((x i64)) -> i64 (if (and (>= x 0) (< x 1000)) (proc-item x) 1))\n"));
    let pass = (if al_truthy(&(head(r))) { head(okp) } else { None });
    xan_st_report("hardening-fail-closed", pass, (if al_truthy(&(pass)) { concat("rejected=", tail(r).to_string(), "/", xan_proper_list_len(reject_srcs).to_string(), " + pure proc-item accepted") } else { (if head(r).is_none() { tail(r) } else { concat("pure user proc-item rejected: ", tail(okp).to_string()) }) }))
}

/// Test 7: Kernel-Certified Optimizer Equivalence (--equiv-orig)
// !caps: !io
pub fn xan_st_opt_equiv() -> Val {
    let good = vec![
        cons(
            "(def mul2 ((x i64)) -> i64 (requires (and (>= x -1000) (<= x 1000))) (ensures (= result (* x 2))) (fx* x 2))",
            "(def mul2 ((x i64)) -> i64 (requires (and (>= x -1000) (<= x 1000))) (ensures (= result (* x 2))) (fxshl x 1))"
        ),
        cons(
            "(def dist ((x i64) (y i64) (z i64)) -> i64 (requires (and (>= x -100) (<= x 100) (>= y -100) (<= y 100) (>= z -100) (<= z 100))) (fx+ (fx* x y) (fx* x z)))",
            "(def dist ((x i64) (y i64) (z i64)) -> i64 (requires (and (>= x -100) (<= x 100) (>= y -100) (<= y 100) (>= z -100) (<= z 100))) (fx* x (fx+ y z)))"
        ),
        cons(
            "(def sum-to ((n i64)) -> i64 (requires (and (>= n 0) (<= n 1000))) (decreases n) (ensures (and (>= result 0) (<= result (* n 1000)))) (if (= n 0) 0 (+ (+ n 0) (sum-to (- n 1)))))",
            "(def sum-to ((n i64)) -> i64 (requires (and (>= n 0) (<= n 1000))) (decreases n) (ensures (and (>= result 0) (<= result (* n 1000)))) (if (= n 0) 0 (+ n (sum-to (- n 1)))))"
        ),
        cons(
            "(def h ((x i64)) -> i64 (requires (< x 1000)) (+ x 1)) (def f ((x i64)) -> i64 (requires (< x 1000)) (h (+ x 0)))",
            "(def h ((x i64)) -> i64 (requires (< x 1000)) (+ x 1)) (def f ((x i64)) -> i64 (requires (< x 1000)) (h x))"
        ),
        cons(
            "(def f ((x i64)) -> i64 (requires (and (>= x -100) (<= x 100))) (ensures (= result (+ (* 2 x) 2))) (->> x (+ 1) (* 2)))",
            "(def f ((x i64)) -> i64 (requires (and (>= x -100) (<= x 100))) (ensures (= result (+ (* 2 x) 2))) (+ (* 2 x) 2))"
        )
    ];
    let bad = vec![
        cons(
            "(def mul2 ((x i64)) -> i64 (requires (and (>= x -1000) (<= x 1000))) (fx* x 2))",
            "(def mul2 ((x i64)) -> i64 (requires (and (>= x -1000) (<= x 1000))) (fxshl x 2))"
        ),
        cons("(def f ((x i64)) -> i64 (ensures (= result x)) x)", "(def f ((x i64)) -> i64 x)"),
        cons("(def e ((x i64)) -> i64 !io (print x) x)", "(def e ((x i64)) -> i64 !io x)"),
        cons("(def u (x) (if t x 0))", "(def u (x) x)"),
        cons("(def f ((x i64)) -> i64 (fx* x 1))", "(def f ((x i64)) -> i64 (fxshl x 1))"),
        cons(
            "(def h ((x i64)) -> i64 (ensures (= result 1)) 2) (def f ((x i64)) -> i64 (h x))",
            "(def h ((x i64)) -> i64 (ensures (= result 1)) 2) (def f ((x i64)) -> i64 1)"
        ),
        cons(
            "(def loop ((x i64)) -> i64 (loop x)) (def f ((x i64)) -> i64 (let ((dead (loop x))) 42))",
            "(def loop ((x i64)) -> i64 (loop x)) (def f ((x i64)) -> i64 42)"
        ),
        cons(
            "(def f ((x i64)) -> i64 x) (law bogus (x) (+ x 1) (+ x 2))",
            "(def f ((x i64)) -> i64 x) (law bogus (x) (+ x 1) (+ x 2))"
        )
    ];
    let fail = xan_st_equiv_suite_fail(good, bad, "ok", "an invalid equivalence was unexpectedly accepted", 1);
    xan_st_report("opt-equiv-kernel", fail.is_none(), if fail.is_none() {
        concat("valid=", xan_proper_list_len(good).to_string(), "/", xan_proper_list_len(good).to_string(), " invalid_rejected=", xan_proper_list_len(bad).to_string(), "/", xan_proper_list_len(bad).to_string())
    } else {
        fail
    })
}

/// Test 7: the verifier reads source exactly like the compiler (builtin parse-lisp): |...| symbols, bare-dot pairs, f64 literals.
// !caps: !try
pub fn xan_st_reader_agree(src: Val) -> Val {
    let mine = xan_parse_lisp(src);
    let ref_ = xa_try(
        (|| {
            parse_lisp(src)
        })
    );
    if al_eq(al_at(ref_, 0), sym("ok")) {
        (if al_truthy(&(head(mine))) { (tail(mine) == al_at(ref_, 1)) } else { None })
    } else {
        head(mine).is_none()
    }
}

/// Self-test verifying exact reader parity with builtin parse-lisp, |...| symbol support, and f64 fail-closed rejection.
// !caps: (!io !try)
pub fn xan_st_reader() -> Val {
    let snips = vec![
        "(def f (x) (+ x 1))",
        "(a |b c| d) |;| |\"| |)| |(| 1 -2 a.b 1. .5 +5",
        "(a . b) (a |.| b) (a . b c) (. a) '. '(x . y) #(. 1) #(|y| 2)",
        "'|x| ''q (quote |nil|) |nil| nil",
        "\"str \\\" ; | (\" (x) ; comment | \" ( \n (y)",
        "(def |a;b| (x) x) ; c",
        "(a",
        "\"abc",
        "(a |b)",
        ")",
        "#(a . b)",
        "'",
        "(a '(",
        "|",
        "|a\\"
    ];
    let agree = xan_st_all_agree(snips, 0);
    let f64_rej = if (!(al_truthy(&(head(xan_parse_lisp("(def f () 1.5)")))))) {
        if (!(al_truthy(&(head(xan_parse_lisp("(def f () '(2e3))")))))) {
            head(xan_parse_lisp("(def f () '|1.5|)"))
        } else {
            None
        }
    } else {
        None
    };
    let bar_ok = xan_st_all_rejected_not(vec![
        "(def |my fn| ((x i64)) -> i64 (ensures (>= result x)) (+ x 0))",
        "(def g () -> i64 (ensures (= result 1)) (let ((|a;b| 1)) |a;b|))",
        "(def h ((x i64)) -> i64 (requires (< x 1000)) (ensures (= result (+ x 1))) (let ((|x y| (+ x 1))) |x y|))",
        "(def v1 () #(1 2))",
        "(def v2 () #(print 1))"
    ], 0);
    let bar_bad = xan_st_all_rejected(vec![
        "(def |a b| ((x i64)) -> i64 (ensures (> result x)) x)",
        "(def g () -> i64 (ensures (= result 2)) (let ((|a;b| 1)) |a;b|))",
        "(def h ((x i64)) -> i64 (requires (< x 1000)) (ensures (= result 0)) (let ((|x y| (+ x 1))) |x y|))",
        "(def bad-case (x) (case x ((1 . 2) 1) (else 0)))"
    ], 0);
    let ok = if al_truthy(&(head(agree))) {
        if al_truthy(&(f64_rej)) {
            (if al_truthy(&(head(bar_ok))) { head(bar_bad) } else { None })
        } else {
            None
        }
    } else {
        None
    };
    xan_st_report("reader-agrees-with-parse-lisp", ok, if al_truthy(&(ok)) {
        "private reader removed: |...| tokens, bare-dot pairs, #(. 1), errors agree with parse-lisp; f64 literals fail closed"
    } else {
        concat("snippets=", (if al_truthy(&(head(agree))) { "ok" } else { tail(agree) }), " f64=", (if al_truthy(&(f64_rej)) { "ok" } else { "BAD" }), " bar-ok=", (if al_truthy(&(head(bar_ok))) { "ok" } else { tail(bar_ok) }), " bar-bad=", (if al_truthy(&(head(bar_bad))) { "ok" } else { tail(bar_bad) }))
    })
}

/// Check reader agreement with builtin parse-lisp across every snippet in the edge-case corpus.
// !caps: !try
pub fn xan_st_all_agree(srcs: Val, idx: Val) -> Val {
    if srcs.is_none() {
        cons(true, idx)
    } else if al_truthy(&(xan_st_reader_agree(head(srcs)))) {
        xan_st_all_agree(tail(srcs), al_wrap((idx + 1)))
    } else {
        cons(None, concat("snippet #", idx.to_string(), " disagrees with parse-lisp: ", head(srcs)))
    }
}

/// Assert that every positive source program in a list passes xan-verify-source.
pub fn xan_st_all_rejected_not(srcs: XanStrlist, idx: i64) -> XanRespair {
    if srcs.is_none() {
        cons(true, idx)
    } else {
        let r = xan_verify_source(head(srcs));
        if al_truthy(&(head(r))) {
            xan_st_all_rejected_not(tail(srcs), al_wrap((idx + 1)))
        } else {
            cons(
                None,
                concat("case #", idx.to_string(), " unexpectedly FAILED (", tail(r).to_string(), "): ", head(srcs))
            )
        }
    }
}

/// Verify hygienic short-circuiting `or` lowering when user parameters collide with `__xan_or`.
// !caps: !io
pub fn xan_st_r5_or_hygiene() -> Val {
    let ok_src = concat("(def hygiene-or-false ((__xan_or bool)) -> i64\n", "  (requires (not __xan_or))\n", "  (ensures (= result 0))\n", "  (let ((r (or nil __xan_or))) (if r 1 0)))\n", "(def hygiene-or-true ((__xan_or bool)) -> i64\n", "  (requires __xan_or)\n", "  (ensures (= result 1))\n", "  (let ((r (or nil __xan_or))) (if r 1 0)))\n", "(def hygiene-or-3 ((__xan_or bool) (b bool)) -> i64\n", "  (requires __xan_or)\n", "  (ensures (= result 1))\n", "  (let ((r (or nil b __xan_or))) (if r 1 0)))\n");
    let ok_r = xan_verify_source(ok_src);
    let bad_srcs = vec![
        "(def capture-or ((__xan_or bool)) -> i64 (ensures (= result 0)) (let ((r (or nil __xan_or))) (if r 1 0)))",
        "(def oob-via-or ((__xan_or bool)) -> i64 (let ((v (i64-vec-make 1 42)) (r (or nil __xan_or))) (if r (i64-vec-ref v 99) 0)))",
        "(def capture-or-nested ((__xan_or bool)) -> i64 (ensures (= result 0)) (let ((r (or nil (or nil __xan_or)))) (if r 1 0)))",
        "(def bad-thread-dm ((x i64)) -> i64 (->> x (defmacro a)))"
    ];
    let bad_r = xan_st_all_rejected(bad_srcs, 0);
    let ok = (if al_truthy(&(head(ok_r))) { head(bad_r) } else { None });
    xan_st_report("r5-or-hygiene-fail-closed", ok, (if al_truthy(&(ok)) { "R5-4 hygienic value-position or: capture-or & oob-via-or fail closed, valid __xan_or specs pass" } else { (if head(ok_r).is_none() { concat("valid hygiene-or failed: ", tail(ok_r)) } else { tail(bad_r) }) }))
}

/// Self-test table: the ok-src binding of xan-st-w2-aliases-poly-containers.
// local
fn xan_st_w2_aliases_poly_containers_ok_src() -> Val {
    concat("(type PosInt i64)\n", "(type (BoxVec a) (vec a))\n", "(type ChainA ChainB)\n", "(type ChainB ChainC)\n", "(type ChainC i64)\n", "(type (PairOf a) (pair a a))\n", "(type (Unary a) (fn (a) a))\n", "(type Age PosInt)\n", "(struct Person (name str) (age Age))\n", "(data (Maybe a) (Nothing) (Just (v a)))\n", "(type MaybeInt (Maybe i64))\n", "(type a i64)\n", "(type (WrapA a) (vec a))\n", "(def inc ((x PosInt (and (> x 0) (< x 1000000)))) -> (PosInt (> result 1)) (+ x 1))\n", "(def use-chain ((x ChainA (and (> x 0) (< x 100)))) -> (ChainA (> result 1)) (+ x 1))\n", "(def bv-len ((v (BoxVec i64))) -> (i64 (>= result 0)) (len v))\n", "(def person-age-id ((p Person)) -> Age (Person-age p))\n", "(def maybe-or ((m MaybeInt)) -> i64 (match m (Nothing 0) ((Just n) n)))\n", "(def pair-id ((p (PairOf i64))) -> (PairOf i64) p)\n", "(def fn-id ((f (Unary i64))) -> (fn (i64) i64) f)\n", "(def fn0-id ((f (fn () i64))) -> (fn () i64) f)\n", "(def pv-id ((pv (pvec i64))) -> (pvec i64) pv)\n", "(def uv-len ((v (!vec i64))) -> (i64 (>= result 0)) (len v))\n", "(def um-id ((m (!map str i64))) -> (!map str i64) m)\n", "(def (id a) ((x a)) -> a x)\n", "(def (swap-first a b) ((x a) (y b)) -> a x)\n", "(def (inc-with a) ((x i64 (and (> x 0) (< x 1000))) (tag a)) -> (i64 (> result 1)) (+ x 1))\n", "(def (poly-wrap a) ((v (WrapA a))) -> (vec a) v)\n", "(def call-poly ((n i64 (and (> n 0) (< n 100)))) -> (i64 (= result (+ n 1))) (+ (id n) 1))\n", "(def call-swap ((n i64 (and (> n 0) (< n 100))) (s str)) -> (i64 (= result n)) (swap-first n s))\n", "(def s-mget ((m (map str i64)) (k str)) -> i64 (map-get-or m k 0))\n", "(def s-get ((m (!map str i64)) (k str)) -> i64 (get-or m k 0))\n", "(def s-vget ((v (vec i64)) (i i64)) -> i64 (vec-get-or v i 0))\n", "(def s-pvget ((pv (pvec i64)) (i i64)) -> i64 (pvec-get-or pv i 0))\n", "(def s-lhead ((xs (list i64))) -> i64 (list-head-or xs 0))\n", "(def s-lhead-nil () -> (i64 (= result 42)) (list-head-or nil 42))\n", "(def s-lhead-qnil () -> (i64 (= result 7)) (list-head-or '() 7))\n", "(def s-parse ((s str)) -> vec (try-parse-lisp s))\n", "(def (poly-vget a) ((v (vec a)) (i i64) (d a)) -> a (vec-get-or v i d))\n", "(def (poly-lhead a) ((xs (list a)) (d a)) -> a (list-head-or xs d))\n", "(module tal\n", "  (export PosM BoxM inc-m pid-m)\n", "  (type PosM i64)\n", "  (type (BoxM a) (vec a))\n", "  (def inc-m ((x PosM (and (> x 0) (< x 1000)))) -> (PosM (> result 1)) (+ x 1))\n", "  (def (pid-m a) ((x a)) -> a x))\n", "(import tal :as tm)\n", "(def call-m ((x tm/PosM (and (> x 0) (< x 1000)))) -> (tm/PosM (> result 1)) (tm/inc-m x))\n", "(def box-m-len ((v (tm/BoxM i64))) -> (i64 (>= result 0)) (len v))\n", "(def call-pid-m ((n i64 (and (> n 0) (< n 100)))) -> (i64 (= result n)) (tm/pid-m n))\n", "(struct NomA (lbl str) (x i64))\n", "(type MyNomA NomA)\n", "(def (ok-nom NomA) ((s MyNomA) (tag NomA)) -> i64 (NomA-x s))\n", "(type FBar (|FN| (PosInt) PosInt))\n", "(def use-fbar ((g FBar)) -> (fn (i64) i64) g)\n", "(def (mk-empty a) ((n i64)) -> (list a) (requires (>= n 0)) (decreases n) (if (= n 0) '() (mk-empty (- n 1))))\n", "(def get-f64-list () -> (list f64) (mk-empty 0))\n", "(def get-i64-list () -> (list i64) (mk-empty 0))\n", "(def use-poly-inst () -> i64 (ensures (>= result 0)) (let ((fa (get-f64-list)) (ib (get-i64-list))) (len ib)))\n", "(def get-none-f64 () -> (Maybe f64) (Nothing))\n", "(def get-none-i64 () -> (Maybe i64) (Nothing))\n", "(def use-none-inst () -> i64 (ensures (= result 1)) (let ((fa (get-none-f64)) (ib (get-none-i64))) (match ib ((Nothing) 1) ((Just _) 1))))\n", "(module m21 (export Pos21) (type Pos21 str))\n", "(import m21)\n", "(type Pos21 i64)\n", "(def use-m21 ((x Pos21 (and (> x 0) (< x 100)))) -> (Pos21 (> result 1)) (+ x 1))\n", "(module m22 (export Pos22) (type Pos22 i64) (def Pos22 ((x i64)) -> bool (> x 0)))\n", "(import m22)\n", "(def use-m22 ((x Pos22 (and (> x 0) (< x 100)))) -> (Pos22 (Pos22 result)) (+ x 1))\n")
}

/// Self-test table: the bad-srcs binding of xan-st-w2-aliases-poly-containers.
// local
fn xan_st_w2_aliases_poly_containers_bad_srcs() -> Val {
    vec![
        "(type A A)",
        "(type A B) (type B A)",
        "(type (A x) (B x)) (type (B y) (A y))",
        "(type A (list A))",
        "(type A (fn (i64) A))",
        "(type (K x) i64) (type C (K C))",
        "(type (BoxVec a) (vec a)) (def f ((v BoxVec)) -> i64 0)",
        "(type (BoxVec a) (vec a)) (def f ((v (BoxVec i64 i64))) -> i64 0)",
        "(type PosInt i64) (def f ((x (PosInt i64))) -> i64 0)",
        "(type (Empty) i64)",
        "(type i64 str)",
        "(type type i64)",
        "(type !vec i64)",
        "(type (T i64) i64)",
        "(type (T a a) (pair a a))",
        "(type T i64) (struct T (x i64))",
        "(data D (Mk)) (type D i64)",
        "(type T i64) (type T str)",
        "(type NodeRef Node) (struct Node (next NodeRef))",
        "(type Age64 i64) (struct RawAge (age Age64)) (def bad-raw-alias ((r RawAge)) -> Age64 (RawAge-age r))",
        "(type UV (!vec i64)) (def f ((x (list UV))) -> i64 0)",
        "(def bad-bare-type () type)",
        "(def (f) ((x i64)) -> i64 x)",
        "(def (f a a) ((x a)) -> a x)",
        "(def (f i64) ((x i64)) -> i64 x)",
        "(def (f !io) ((x i64)) -> i64 x)",
        "(def (f m/a) ((x i64)) -> i64 x)",
        "(def (bad-swap a b) ((x a) (y b)) -> a y)",
        "(def (bad-add a) ((x a)) -> a (+ x 1))",
        "(def (bad-eq a) ((x a)) -> bool (ensures result) (equal x x))",
        "(def (bad-untyped a) (x) x)",
        "(def (same a) ((x a) (y a)) -> a x) (def bad ((n i64) (s str)) -> i64 (same n s))",
        "(def (id a) ((x a)) -> a x) (def bad ((s str)) -> i64 (id s))",
        "(def bad ((x (!pvec i64))) -> i64 0)",
        "(def bad ((x (!list i64))) -> i64 0)",
        "(def bad ((x (!pair i64 str))) -> i64 0)",
        "(def bad ((x (!i64-vec i64))) -> i64 0)",
        "(def bad ((x (!vec))) -> i64 0)",
        "(def bad ((x (!vec i64 i64))) -> i64 0)",
        "(def bad ((x (!map i64))) -> i64 0)",
        "(def bad ((x (!map str i64 bool))) -> i64 0)",
        "(def bad ((x (pvec))) -> i64 0)",
        "(def bad ((x (pvec i64 str))) -> i64 0)",
        "(def bad ((x (vec !vec))) -> i64 0)",
        "(def bad ((x (list (!vec i64)))) -> i64 0)",
        "(def bad ((x (fn ((!vec i64)) i64))) -> i64 0)",
        "(def bad ((x (fn (i64) (!vec i64)))) -> i64 0)",
        "(def bad-pv-len ((pv (pvec i64))) -> i64 (len pv))",
        "(def bad-pv-as-vec ((pv (pvec i64))) -> (vec i64) pv)",
        "(def bad ((m (map str i64)) (k str)) -> i64 (ensures (= result 0)) (map-get-or m k 0))",
        "(def bad ((v (vec i64)) (i i64)) -> i64 (ensures (>= result 0)) (vec-get-or v i 0))",
        "(def bad ((pv (pvec i64)) (i i64)) -> i64 (ensures (= result 0)) (pvec-get-or pv i 0))",
        "(def bad ((xs (list i64))) -> i64 (ensures (= result 0)) (list-head-or xs 0))",
        "(def bad ((s str)) -> vec (ensures (= (len result) 2)) (try-parse-lisp s))",
        "(def bad ((m (vec i64)) (k str)) -> i64 (map-get-or m k 0))",
        "(def bad ((v (pvec i64)) (i i64)) -> i64 (vec-get-or v i 0))",
        "(def bad ((pv (vec i64)) (i i64)) -> i64 (pvec-get-or pv i 0))",
        "(def bad ((x i64)) -> i64 (list-head-or x 0))",
        "(def bad ((n i64)) -> vec (try-parse-lisp n))",
        "(def bad ((m (map str i64)) (k str)) -> i64 (map-get-or m k (+ 1152921504606846975 1)))",
        "(def bad () -> i64 (list-head-or (cons (+ 1152921504606846975 1) nil) 0))",
        "(def bad (m k d) (map-get-or m k d))",
        "(def bad (s) (try-parse-lisp s))",
        "(struct a (x i64)) (type MyA a) (type (VecA a) (vec MyA)) (def crash ((v (VecA i64))) -> i64 (fx+ (vec-get-or v 0 0) 0))",
        "(struct a (x i64)) (type MyA a) (struct (Box a) (val MyA) (item a)) (def crash ((b (Box i64))) -> i64 (fx+ (Box-val b) 0))",
        "(struct a (x i64)) (type MyA a) (def (forge a) ((s MyA)) -> a s)",
        "(struct a (x i64)) (def bad-nom ((s (__xan_nom a))) -> i64 0)",
        "(struct S (x i64)) (type (A B) (struct B)) (type B (A S)) (def f ((x B)) -> i64 (S-x x))",
        "(struct S (x i64)) (struct T (y str)) (type (Hack S) (struct S)) (def bad ((x (Hack T))) -> str (T-y x))",
        "(struct S (x i64)) (struct T (y str)) (type (Hack2 S) (|STRUCT| S)) (def bad ((x (Hack2 T))) -> str (T-y x))",
        "(struct a (x i64)) (type (Id a) (|FN| (a) a)) (def f ((g (Id i64))) -> (fn (a) i64) g)",
        "(type |Foo| i64) (type foo str) (def f ((x foo)) -> str x)",
        "(def (mk-e a) ((n i64)) -> (list a) (requires (>= n 0)) (decreases n) (if (= n 0) '() (mk-e (- n 1)))) (def gf () -> (list f64) (mk-e 0)) (def gi () -> (list i64) (mk-e 0)) (def bad-m1 () -> i64 (let ((ib (gi)) (fa (gf))) (if (equal fa fa) 1 0)))",
        "(module m (export Pos) (type Pos i64)) (import m) (type Pos str) (def f ((x Pos)) -> i64 (+ x 1))",
        "(module m (export Pos) (type Pos i64) (def Pos ((x i64)) -> bool (> x 0))) (import m) (def bad ((x Pos)) -> (Pos (Pos result)) x)",
        "(def bad ((v (vec (list any)))) -> (vec (list any)) v)",
        "(def bad ((f (fn (any) i64))) -> (fn (any) i64) f)"
    ]
}

/// Test 11: Wave 2 type aliases, polymorphic defs, parameterized/unique containers, and 6 safe stdlib helpers.
// !caps: !io
pub fn xan_st_w2_aliases_poly_containers() -> Val {
    let ok_src = xan_st_w2_aliases_poly_containers_ok_src();
    let ok_r = xan_verify_source(ok_src);
    let bad_srcs = xan_st_w2_aliases_poly_containers_bad_srcs();
    let bad_r = xan_st_all_rejected(bad_srcs, 0);
    let ok = (if al_truthy(&(head(ok_r))) { head(bad_r) } else { None });
    xan_st_report("w2-aliases-poly-containers-stdlib", ok, (if al_truthy(&(ok)) { concat(xan_st_vstats(tail(ok_r)), " ", xan_st_rej_count(bad_r, bad_srcs)) } else { (if head(ok_r).is_none() { concat("positive suite failed: ", tail(ok_r)) } else { tail(bad_r) }) }))
}

/// Test 12: Opus types audit V-01..V-06/V-08/V-10 regressions -- each false pass must fail closed, while the
/// sound variants (validated-operand arithmetic, return/param guards, explicit-constructor matches) still verify.
// !caps: !io
pub fn xan_st_types_audit_soundness() -> Val {
    let ok_src = concat("(data (Opt a) (ONone) (OSome (val a)))\n", "(struct (Bx a) (val a))\n", "(data Lst (Empty) (Link (h i64) (tl Lst)))\n", "(data Tk (TNum (n i64)) (TStr (s str)))\n", "(def vg-clamp ((v (vec i64))) -> (i64 (>= result 0)) (let ((u (vec-get-or v 0 0))) (if (> u 0) u 0)))\n", "(def vg-ret ((v (vec i64)) (i i64)) -> i64 (vec-get-or v i 0))\n", "(def opt-clamp ((o (Opt i64))) -> (i64 (>= result 0)) (match o ((ONone) 0) ((OSome n) (if (< n 0) 0 n))))\n", "(def opt-sum2 ((o (Opt i64)) (p (Opt i64))) -> (i64 (>= result 0))\n", "  (match o ((ONone) 0) ((OSome a) (match p ((ONone) 0) ((OSome b) (let ((s (+ a b))) (if (< s 0) 0 s)))))))\n", "(def bx-clamp ((b (Bx i64))) -> (i64 (>= result 1)) (let ((x (bx-val b))) (if (< x 1) 1 x)))\n", "(def nil-test ((xs (list i64))) -> (i64 (>= result 0)) (if (equal xs '()) 0 1))\n", "(def b-truth ((b bool) (x i64)) -> (i64 (>= result 0)) (requires (>= x 0) (< x 1000)) (if b x (+ x 1)))\n", "(def b-canon ((b bool)) -> bool (if b t nil))\n", "(def lst-len ((x Lst)) -> (i64 (>= result 0)) (match x ((Empty) 0) ((Link h tl) (let ((r (+ 1 (lst-len tl)))) (if (> r 1000000) 1000000 r)))))\n", "(def tk-ctor ((x Tk)) -> (i64 (>= result 0)) (match x ((TNum n) 0) ((TStr _) 2)))\n", "(def opt-diff ((o (Opt i64))) -> (i64 (>= result 0)) (match o ((ONone) 0) ((OSome a) (let ((d (- a a))) (if (< d 0) 0 d)))))\n", "(data P2or (Pr2 (a i64) (b i64)))\n", "(data Qor (QA (x i64) (y i64)) (QC))\n", "(def or-guard-twin () -> (i64 (= result 2)) (match (Pr2 1 9) ((or (Pr2 x _) (Pr2 _ x)) :when (> x 5) 1) (_ 2)))\n", "(def or-guard-multi () -> (i64 (= result 2)) (match (QA 1 9) ((or (QA x _) (QA _ x)) :when (> x 5) 1) ((QA _ _) 2) ((QC) 3)))\n", "(def nr-dec ((x i64)) -> (i64 (= result x)) (requires (>= x 0)) (decreases x) x)\n", "(def down ((n i64)) -> (i64 (= result 0)) (requires (>= n 0)) (decreases n) (if (<= n 0) 0 (down (- n 1))))\n", "(def pv-of-v ((pv (pvec (vec i64)))) -> (pvec (vec i64)) pv)\n", "(type (Boxed a) (list a))\n", "(def boxed-id ((xs (Boxed (list i64)))) -> (Boxed (list i64)) xs)\n", "(struct Pt2 ((x i64) (y i64)))\n", "(def pt2-get-x ((p Pt2)) -> (i64 (>= result 0)) (requires (>= (pt2-x p) 0) (< (pt2-x p) 100)) (pt2-x p))\n", "(def (poly-pos a) ((x a) (n i64 (and (>= n 0) (< n 100)))) -> (i64 (>= result 0)) (+ n 1))\n");
    let ok_r = xan_verify_source(ok_src);
    let bad_srcs = vec![
        "(def f ((xs (list i64))) -> (i64 (= result 1)) (if (equal xs xs) 1 0))",
        "(type Nums (list i64)) (def f ((xs Nums)) -> (i64 (= result 1)) (if (equal xs xs) 1 0))",
        "(struct Holder (xs (list i64))) (def f ((h Holder)) -> (i64 (= result 1)) (if (equal h h) 1 0))",
        "(data Wrap (Mk (xs (list i64)))) (def f ((w Wrap)) -> (i64 (= result 1)) (if (equal w w) 1 0))",
        "(struct (Box a) (val a)) (def f ((b (Box i64))) -> (i64 (= result 1)) (if (equal (box-val b) (box-val b)) 1 0))",
        "(data (Option a) (None) (Some (val a))) (def f ((o (Option i64))) -> (i64 (= result 1)) (match o ((None) 1) ((Some n) (if (equal n n) 1 0))))",
        "(def f ((v (vec i64))) -> (i64 (= result 1)) (if (= (vec-get-or v 0 0) (vec-get-or v 0 0)) 1 0))",
        "(def f ((v (vec i64))) -> (i64 (= result 1)) (let ((a (vec-get-or v 0 0)) (b (vec-get-or v 1 0))) (if (= (- (+ a b) b) a) 1 0)))",
        "(def f ((v (vec i64))) -> (i64 (= result 1)) (let ((a (vec-get-or v 0 0)) (b (vec-get-or v 1 0))) (if (= (+ a b) (+ b a)) 1 0)))",
        "(def f ((v (vec i64))) -> (i64 (= result 1)) (if (vec-get-or v 0 0) 1 0))",
        "(data (Option a) (None) (Some (val a))) (def (id a) ((x a)) -> a x) (def f ((o (Option i64))) -> (i64 (= result 1)) (match o ((Some n) (let ((m (id n))) (if (= m m) 1 0))) ((None) 1)))",
        "(data (Lst a) (Empty) (Link (h a) (tl (Lst a)))) (def (last-or a) ((xs (Lst a)) (d a)) -> a (match xs ((Empty) d) ((Link h tl) (match tl ((Empty) h) ((Link _ _) (last-or tl d)))))) (def g ((xs (Lst i64))) -> (i64 (= result 1)) (let ((r (last-or xs 0))) (if (= r r) 1 0)))",
        "(def (mk-e a) ((n i64)) -> (list a) (requires (>= n 0)) (decreases n) (if (= n 0) '() (mk-e (- n 1)))) (def gi () -> (list i64) (mk-e 0)) (def f () -> i64 (ensures (= result 1)) (if (equal (gi) (gi)) 1 0))",
        "(data Wrap7 (WLeaf (v i64)) (W1 (x Wrap7)) (W2 (x Wrap7))) (def f ((a Wrap7) (b Wrap7)) -> i64 (requires (equal a b)) (ensures (equal (W2 (W1 a)) (W2 (W1 b)))) 0)",
        "(def f ((v (vec i64))) -> (i64 (= result 0)) (if (> (vec-get-or v 0 0) 1152921504606846975) 1 0))",
        "(def f ((m (map str i64))) -> (i64 (= result 0)) (if (> (map-get-or m \"k\" 0) 1152921504606846975) 1 0))",
        "(def f ((m (map str i64))) -> (i64 (= result 0)) (if (> (get-or m \"k\" 0) 1152921504606846975) 1 0))",
        "(def f ((pv (pvec i64))) -> (i64 (= result 0)) (if (> (pvec-get-or pv 0 0) 1152921504606846975) 1 0))",
        "(def f ((xs (list i64))) -> (i64 (= result 0)) (if (> (list-head-or xs 0) 1152921504606846975) 1 0))",
        "(struct (Box a) (val a)) (def f ((b (Box i64))) -> (i64 (= result 0)) (if (> (box-val b) 1152921504606846975) 1 0))",
        "(data (Option a) (None) (Some (val a))) (def f ((o (Option i64))) -> (i64 (= result 0)) (match o ((None) 0) ((Some n) (if (> n 1152921504606846975) 1 0))))",
        "(def f ((v (vec i64))) -> i64 (fx+ (vec-get-or v 0 0) 1))",
        "(type result i64) (type (fail a) i64) (def fail ((xs (list i64))) -> bool nil) (def (bad z) ((x z)) -> (list (fail result)) nil)",
        "(type (result a) i64) (def result ((x i64)) -> bool nil) (def (bad a) ((a i64)) -> (list (result a)) nil)",
        "(def f ((a bool) (b bool)) -> (i64 (= result 1)) (if (equal a b) (if (eq a b) 1 0) 1))",
        "(def f ((b bool)) -> (i64 (= result 1)) (if (equal b b) 1 0))",
        "(def f ((b bool)) -> (i64 (= result 1)) (if (eq b t) 1 (if b 0 1)))",
        "(def f ((b bool)) -> bool b)",
        "(def f ((b bool)) -> bool (or b nil))",
        "(struct M (n i64) (flag bool)) (def f ((m M)) -> (i64 (= result 1)) (if (eq (m-flag m) t) 1 (if (m-flag m) 0 1)))",
        "(data (Option a) (None) (Some (val a))) (def f ((o (Option bool))) -> (i64 (= result 1)) (match o ((Some t) 1) ((Some _) 1) ((None) 1)))",
        "(struct Mixed (n i64) (tag str)) (def f ((m Mixed)) -> (i64 (= result 1)) (if (equal m m) 1 0))",
        "(data Tok (Num (n i64)) (NilTok)) (def f ((x Tok)) -> (i64 (= result 1)) (if (equal x x) 1 0))",
        "(data Tok (Num (n i64)) (NilTok)) (def f ((x Tok)) -> (i64 (= result 0)) (match x ((NilTok) 0) ((Num n) (if (> n 1152921504606846975) 1 0))))",
        "(data Tok2 (Num2 (n i64)) (Str2 (s str))) (def f ((x Tok2)) -> (i64 (= result 1)) (match x ((Num2 n) 1) ((Str2 s) (if (equal s s) 1 0))))",
        "(struct P2 (a i64) (b i64)) (def f ((p P2)) -> (i64 (= result 1)) (if (equal p p) 1 0))",
        "(data Lst (Empty) (Link (h i64) (tl Lst))) (def f ((x Lst)) -> (i64 (= result 1)) (match x ((Empty) 1) ((Link h tl) (match tl ((Empty) 1) (_ (match tl ((Link a b) 1) (_ 0)))))))",
        "(data Lst (Empty) (Link (h i64) (tl Lst))) (def f ((x Lst)) -> (i64 (= result 1)) (match x ((Empty) 1) ((Link h tl) (match tl ((Empty) 1) ((Link a b) 1) (_ 0)))))",
        "(data Lst (Empty) (Link (h i64) (tl Lst))) (def f ((x Lst)) -> (i64 (= result 1)) (match x ((Empty) 1) ((Link h (Empty)) 1) ((Link h (Link a b)) 1) ((Link h _) 0)))",
        "(data Flag (FA) (FB)) (data Wrap (Mk (fl Flag))) (def f ((w Wrap)) -> (i64 (= result 1)) (match w ((Mk (FA)) :when (= 1 1) 1) ((Mk (FB)) 1) ((Mk _) 0)))",
        "(struct (Cell a) (c a)) (def f ((x (Cell i64))) -> (i64 (= result 1)) (let ((v (cell-c x))) (match (- v v) (0 1) (_ 2))))",
        "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 1)) (match b ((Bx v) (match (- v v) (0 1) (_ 2)))))",
        "(struct (Cell a) (c a)) (def f ((x (Cell i64))) -> (i64 (= result 1)) (let ((v (cell-c x))) (match (- v v) ((or 0 1) 1) (_ 2))))",
        "(data (Box a) (Bx (v a))) (def f ((x (Box i64))) -> (i64 (= result 1)) (match x ((Bx v) (match (Bx (- v v)) ((Bx 0) 1) ((Bx _) 2)))))",
        "(def f ((v (vec i64))) -> (i64 (= result 1)) (let ((a (vec-get-or v 0 0))) (match (- a a) (0 1) (_ 2))))",
        "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 1)) (match b ((Bx v) (if (match (- v v) (0 t)) 1 2))))",
        "(data Tk (TNum (n i64)) (TStr (s str))) (def f ((x Tk)) -> (i64 (>= result 0)) (match x ((TNum n) 0) ((TStr \"a\") 1) ((TStr _) 2)))",
        "(def f ((v (vec i64))) -> (i64 (= result 0)) (let ((a (vec-get-or v 0 0))) (- a a)))",
        "(data (Box a) (Bx (v a))) (def f ((b (Box i64))) -> (i64 (= result 0)) (match b ((Bx v) (- v v))))",
        "(data P (Pr (a i64) (b i64))) (def f () -> (i64 (= result 1)) (match (Pr 1 9) ((or (Pr x _) (Pr _ x)) :when (> x 5) 1) (_ 2)))",
        "(data Q (QA (x i64) (y i64)) (QC)) (def f () -> (i64 (= result 1)) (match (QA 1 9) ((or (QA x _) (QA _ x)) :when (> x 5) 1) ((QA _ _) 2) ((QC) 3)))",
        "(struct Ps (a i64) (s str)) (struct (Cell a) (c a)) (def f ((x (Cell Ps))) -> (i64 (= result 1)) (if (match (cell-c x) ((Ps a s) t)) 1 2))",
        "(struct Ps (a i64) (s str)) (data (Box a) (Bx (v a))) (def f ((b (Box Ps))) -> (i64 (= result 1)) (match b ((Bx p) (if (match p ((Ps x y) t)) 1 2))))",
        "(struct Ps (a i64) (s str)) (struct Wrapper (inner Ps) (n i64)) (def f ((o Wrapper)) -> (i64 (= result 1)) (if (match o ((Wrapper (Ps a s) n) t)) 1 2))",
        "(def f ((x i64)) -> (i64 (= result x)) (decreases -1) x)",
        "(def f ((n i64)) -> (i64 (= result 0)) (decreases n) (if (<= n 0) 0 (f (- n 1))))",
        "(def f ((n i64)) -> i64 (requires (>= n 0)) (decreases (- n 10)) n)"
    ];
    let bad_r = xan_st_all_rejected(bad_srcs, 0);
    let ok = (if al_truthy(&(head(ok_r))) { head(bad_r) } else { None });
    xan_st_report("types-audit-v01-v10-soundness", ok, (if al_truthy(&(ok)) { concat(xan_st_vstats(tail(ok_r)), " ", xan_st_rej_count(bad_r, bad_srcs)) } else { (if head(ok_r).is_none() { concat("positive suite failed: ", tail(ok_r)) } else { tail(bad_r) }) }))
}

/// Neon-audit #5: a nested `else` match pattern binds like any variable (the old wildcard reading proved false
/// contracts), a bare top-level `else` head stays the catch-all, and asymmetric `or` alternatives fail closed.
// !caps: (!io !try)
pub fn xan_st_else_or_patterns() -> Val {
    let ok_src = concat("(data WrapE (WrapElse (item i64)))\n", "(def else-pat-id ((n i64)) -> i64 (ensures (= result n))\n", "  (let ((else 1)) (match (WrapElse n) ((WrapElse else) else))))\n", "(def else-top ((n i64)) -> i64 (ensures (= result 7)) (let ((else 7)) (match n (else else))))\n", "(def or-else-sym ((n i64)) -> i64 (ensures (= result n)) (let ((else 1)) (match n ((or else else) else))))\n", "(data W10 (A10 (x i64)) (B10 (x i64)) (C10))\n", "(def or-else-nested ((n i64)) -> i64 (ensures (= result n))\n", "  (let ((else 1)) (match (B10 n) ((or (A10 else) (B10 else)) else) (_ 0))))\n");
    let ok_r = xan_verify_source(ok_src);
    let bad_srcs = vec![
        "(data WrapE (WrapElse (item i64))) (def bad-else-pat ((w WrapE)) -> i64 (ensures (= result 1)) (let ((else 1)) (match w ((WrapElse else) else))))",
        "(data WrapE (WrapElse (item i64))) (def bad-else-id ((n i64)) -> i64 (ensures (= result 1)) (let ((else 1)) (match (WrapElse n) ((WrapElse else) else))))",
        "(data Col6 (Red6) (Blue6)) (def bad-or-else-asym ((c Col6)) -> i64 (let ((else 1)) (match c ((or Red6 else) else))))",
        "(data W7 (A7 (x i64)) (B7 (y i64))) (def bad-or-asym ((v W7)) -> i64 (let ((x 1)) (match v ((or (A7 x) (B7 y)) x))))",
        "(data W8 (A8 (x i64)) (B8 (y i64))) (data Wr8 (Wr8c (w W8))) (def bad-or-nested-asym ((v Wr8)) -> i64 (let ((else 1)) (match v ((Wr8c (or (A8 else) (B8 y))) else))))",
        "(data Pr9 (Pr9c (a i64) (b i64))) (def bad-guarded-or ((a i64) (b i64)) -> i64 (requires (and (>= a 0) (< a 100) (>= b 0) (< b 100))) (ensures (or (> result 0) (< b 1))) (match (Pr9c a b) ((or (Pr9c x _) (Pr9c _ x)) :when (>= x 1) x) (_ 0)))"
    ];
    let bad_r = xan_st_all_rejected(bad_srcs, 0);
    let ok = (if al_truthy(&(head(ok_r))) { head(bad_r) } else { None });
    xan_st_report("else-or-pattern-semantics", ok, (if al_truthy(&(ok)) { concat("nested else binds (true specs proved, false specs refused), top-level else catch-all, asymmetric or rejected=", tail(bad_r).to_string(), "/", xan_proper_list_len(bad_srcs).to_string()) } else { (if head(ok_r).is_none() { concat("valid else/or patterns failed: ", tail(ok_r).to_string()) } else { tail(bad_r) }) }))
}

/// Self-test table chunk 1/2 of xan-st-t7-types ok-src (source lines).
// local
fn xan_st_t7_types_ok_src_1() -> Val {
    concat("(type MaybeI (? i64))\n", "(type (OptA a) (? a))\n", "(def opt-val ((flag bool) (x i64)) -> (? i64) (if flag x nil))\n", "(def opt-nil () -> (? i64) nil)\n", "(def opt-col-direct ((x (? (? i64)))) -> (? i64) x)\n", "(def opt-col-alias ((x (? MaybeI))) -> (? i64) x)\n", "(def opt-col-param ((x (OptA (OptA i64)))) -> (? i64) x)\n", "(def opt-narrow-if ((x (? i64))) -> i64\n", "  (ensures (>= result 0))\n", "  (if (null x) 0 (if (>= x 0) x 0)))\n", "(def opt-narrow-not ((x (? i64))) -> i64\n", "  (ensures (>= result 0))\n", "  (if (not (null x)) (if (and (>= x 0) (< x 1000)) (+ x 1) 0) 0))\n", "(def opt-narrow-cond ((x (? i64))) -> i64\n", "  (ensures (>= result 0))\n", "  (cond ((null x) 0) ((>= x 0) x) (t 0)))\n", "(def opt-narrow-req ((x (? i64))) -> i64\n", "  (requires (not (null x)))\n", "  (ensures (>= result 0))\n", "  (if (>= x 0) x 0))\n", "(def opt-and-narrow ((x (? i64))) -> i64\n", "  (ensures (>= result 0))\n", "  (if (and (not (null x)) (> x 0)) x 0))\n", "(def opt-req-multi ((x (? i64))) -> i64\n", "  (requires (not (null x)) (>= x 0) (< x 100))\n", "  (ensures (= result (+ x 1)))\n", "  (+ x 1))\n", "(def io-case-shadow ((s sym)) -> i64 !io\n", "  (let ((lambda 1)) (case s (bind lambda) (else 0))))\n", "(def opt-bool-ok ((b (? bool))) -> (? bool)\n", "  (if (null b) nil (if b t nil)))\n", "(def opt-bool-truth ((b (? bool))) -> i64\n", "  (ensures (>= result 0))\n", "  (if (null b) 0 (if b 1 2)))\n", "(def one-val-ok ((x i64)) -> (values i64)\n", "  (requires (and (>= x 0) (< x 100)))\n", "  (ensures (= result (+ x 1)))\n", "  (values (+ x 1)))\n", "(def one-val-lam-ok () -> (fn (i64) (values i64))\n", "  (lambda ((x i64)) -> (values i64) (values x)))\n", "(type PairRet (values i64 str))\n", "(def pair-ret-alias ((x i64)) -> PairRet (values x \"a\"))\n", "(def use-pair-ret-alias ((x i64)) -> i64\n", "  (requires (and (>= x 0) (< x 100)))\n", "  (ensures (= result (+ x 1)))\n", "  (bind ((n i64) (s str)) (pair-ret-alias x) (+ n 1)))\n", "(def (poly-rec-opt a) ((n i64) (x a)) -> (? a)\n", "  (requires (>= n 0))\n", "  (decreases n)\n", "  (if (= n 0) x (poly-rec-opt (- n 1) x)))\n", "(struct SFutOk (f (future i64)))\n", "(data DFutOk (DFOkNone) (DFOkSome (f (future i64))))\n", "(def async-sfut ((s SFutOk)) -> SFutOk !actors s)\n", "(def async-dfut ((d DFutOk)) -> DFutOk !actors d)\n", "(module t7shadow\n", "  (export sh-eff)\n", "  (def sh-eff () -> i64 !io\n", "    (let ((lambda 1) (bind 2) (mv-let 3))\n", "      (+ lambda (+ bind mv-let)))))\n", "(def opt-call-narrow ((flag bool) (x i64)) -> i64\n", "  (requires (and (>= x 0) (< x 100)))\n", "  (ensures (>= result 0))\n", "  (let ((m (opt-val flag x))) (if (null m) 0 m)))\n", "(type IntStr (tuple i64 str))\n", "(def mk-tup ((x i64)) -> IntStr (vec x \"ok\"))\n", "(def mk-tup-lit () -> (tuple i64 str) #(10 \"hi\"))\n", "(def tup-len-vc ((tp (tuple i64 str))) -> i64\n", "  (ensures (= result 2))\n", "  (vec-len tp))\n", "(def tup-len-poly ((tp (tuple i64 str bool))) -> i64\n", "  (ensures (and (= result 3) (= (length tp) 3)))\n", "  (len tp))\n", "(def tup-ref-const ((x i64)) -> i64\n", "  (requires (and (>= x 0) (< x 100)))\n", "  (ensures (= result (+ x 1)))\n", "  (let ((tp (mk-tup x))) (+ (vec-ref tp 0) 1)))\n", "(def tup-ref-param ((tp (tuple i64 str))) -> i64\n", "  (requires (and (>= (vec-ref tp 0) 0) (< (vec-ref tp 0) 100)))\n", "  (ensures (>= result 1))\n", "  (+ (vec-ref tp 0) 1))\n", "(def tup-ref-str ((tp (tuple i64 str))) -> str (vec-ref tp 1))\n", "(def tup-homog-dyn ((tp (tuple i64 i64)) (i i64)) -> i64\n", "  (requires (and (>= i 0) (< i 2)))\n", "  (vec-ref tp i))\n", "(def tup-nested () -> (tuple i64 (tuple i64 str)) (vec 1 (vec 2 \"z\")))\n", "(def tup-opt-slot ((flag bool)) -> (tuple (? i64) str) (vec (if flag 5 nil) \"a\"))\n", "(type FutI (future i64))\n", "(def async-bare ((f future)) -> future !actors f)\n", "(def async-typed ((f (future i64))) -> FutI !actors f)\n", "(def fn-empty-eff ((g (fn (i64) i64 ()))) -> (fn (i64) i64) g)\n", "(def fn-pure-eff ((g (fn (i64) i64 !pure))) -> (fn (i64) i64 ()) g)\n", "(def fn-io-eff ((g (fn (i64) i64 !io))) -> (fn (i64) i64 !io) g)\n", "(def fn-pure-to-io ((g (fn (i64) i64))) -> (fn (i64) i64 !io) g)\n", "(def (id-eff a !e) ((g (fn (a) a !e))) -> (fn (a) a !e) g)\n", "(def- (eff-order !e) ((g (fn (i64) i64 (!e !io)))) -> (fn (i64) i64 (!io !e)) g)\n", "(defun (run-eff a !e) ((g (fn (a) a !e)) (x a)) -> a !e x)\n", "(defun-local (run-io-eff a !e) ((g (fn (a) a (!io !e))) (x a)) -> a (!io !e) (print x) x)\n", "(def mk-adder () -> (fn (i64) i64)\n", "  (lambda ((x i64)) -> i64 (if (and (>= x -1000) (< x 1000)) (+ x 1) 0)))\n", "(def mk-id-lam () -> (fn (i64) i64) (lambda ((x i64)) x))\n", "(def mk-mixed-lam () -> (fn (i64 str) i64) (lambda ((x i64) y) -> i64 x))\n", "(def use-mixed-let () -> i64 (ensures (= result 1)) (let ((g (lambda ((x i64) y) -> i64 x))) 1))\n", "(def mk-thread-lam () -> (fn (i64) i64)\n", "  (lambda ((x i64)) -> i64 (if (and (>= x 0) (< x 100)) (->> x (+ 1)) 0)))\n")
}

/// Self-test table chunk 2/2 of xan-st-t7-types ok-src (source lines).
// local
fn xan_st_t7_types_ok_src_2() -> Val {
    concat("(def pair-val ((x i64)) -> (values i64 str) (values x \"ok\"))\n", "(def use-bind-vc ((x i64)) -> i64\n", "  (requires (and (>= x 0) (< x 100)))\n", "  (ensures (= result (+ x 1)))\n", "  (bind ((n i64) (s str)) (pair-val x) (+ n 1)))\n", "(def use-mvlet-mixed ((x i64)) -> i64\n", "  (requires (and (>= x 0) (< x 100)))\n", "  (ensures (= result (+ x 2)))\n", "  (mv-let (n (s str)) (pair-val x) (->> n (+ 2))))\n", "(def divmod-v ((a i64) (b i64)) -> (values i64 i64)\n", "  (requires (and (> b 0) (>= a 0) (< a 1000)))\n", "  (values (/ a b) (mod a b)))\n", "(def use-divmod ((a i64) (b i64)) -> i64\n", "  (requires (and (> b 0) (< b 100) (>= a 0) (< a 1000)))\n", "  (ensures (= result a))\n", "  (bind ((q i64) (r i64)) (divmod-v a b) (+ (* q b) r)))\n", "(def bind-opt-slot () -> i64\n", "  (ensures (= result 10))\n", "  (bind ((a i64) (b (? i64))) (values 10 nil) (if (null b) a (+ a b))))\n", "(def cond-opt-fall ((x i64)) -> ((? i64) (or (null result) (> result 0)))\n", "  (cond ((> x 0) x)))\n", "(module t7m\n", "  (export NumM wrap-m)\n", "  (type NumM i64)\n", "  (def (eff-m !e) ((g (fn (NumM) NumM !e)) (x NumM)) -> NumM !e x)\n", "  (def wrap-m ((x NumM)) -> (tuple (? NumM) str)\n", "    (bind ((a NumM) (s str)) (values x \"m\")\n", "      (let ((f (lambda ((z NumM)) -> NumM z))) (vec a s)))))\n", "(import t7m :as m7)\n", "(def use-m7 ((x m7/NumM)) -> i64\n", "  (ensures (= result 2))\n", "  (vec-len (m7/wrap-m x)))\n", "(def id-sb-uniq ((sb !strbuf)) -> !strbuf sb)\n", "(def id-sb-bor ((sb &strbuf)) -> strbuf sb)\n", "(def id-eb ((eb ext-bytes)) -> ext-bytes eb)\n", "(def id-mb ((mb mut-bytes)) -> mut-bytes mb)\n", "(def sb-nonnull ((sb strbuf)) -> bool (ensures (not result)) (null sb))\n", "(def eb-nonnull ((eb ext-bytes)) -> bool (ensures (not result)) (null eb))\n", "(def mb-nonnull ((mb mut-bytes)) -> bool (ensures (not result)) (null mb))\n", "(def sb-pred-disjoint ((x (or strbuf i64))) -> i64 (ensures (= result (if (strbufp x) 1 0))) (if (strbufp x) 1 0))\n", "(def eb-pred-disjoint ((x (or ext-bytes str))) -> i64 (ensures (= result (if (ext-bytes-p x) 1 0))) (if (ext-bytes-p x) 1 0))\n", "(def mb-pred-disjoint ((x (or mut-bytes i64))) -> i64 (ensures (= result (if (mut-bytes-p x) 1 0))) (if (mut-bytes-p x) 1 0))\n")
}

/// Assemble the ok-src table of xan-st-t7-types from its ordered chunks.
// local
fn xan_st_t7_types_ok_src() -> Val {
    concat(xan_st_t7_types_ok_src_1(), xan_st_t7_types_ok_src_2())
}

/// Self-test table chunk 1/2 of xan-st-t7-types bad-srcs (list items).
// local
fn xan_st_t7_types_bad_srcs_1() -> Val {
    vec![
        "(def bad ((x ?)) -> i64 0)",
        "(def bad ((x (?))) -> i64 0)",
        "(def bad ((x (? i64 str))) -> i64 0)",
        "(def bad ((x (? !vec))) -> i64 0)",
        "(def bad ((x (? (!vec i64)))) -> i64 0)",
        "(type UV (!vec i64)) (def bad ((x (? UV))) -> i64 0)",
        "(type ? i64)",
        "(def bad ((x (? i64))) -> i64 (+ x 1))",
        "(def bad ((x (? i64))) -> bool (< x 10))",
        "(def bad ((x (? i64))) -> i64 x)",
        "(def bad ((b bool)) -> (? i64) b)",
        "(def bad ((x (? i64))) -> i64 (if (null x) (+ x 1) 0))",
        "(def bad ((x (? i64))) -> i64 (cond ((null x) (+ x 1)) (t 0)))",
        "(def bad ((v i64-vec) (i (? i64))) -> i64 (i64-vec-ref v i))",
        "(def bad ((v (? i64-vec))) -> i64 (i64-vec-len v))",
        "(def bad ((tp (? (tuple i64 str)))) -> i64 (vec-ref tp 0))",
        "(def bad () -> (? i64) (+ 1152921504606846975 1))",
        "(def bad ((tp tuple)) -> i64 0)",
        "(def bad ((tp (tuple))) -> i64 0)",
        "(def bad ((tp (tuple i64 !vec))) -> i64 0)",
        "(def bad ((tp (tuple (!vec i64)))) -> i64 0)",
        "(type UV (!vec i64)) (def bad ((tp (tuple i64 UV))) -> i64 0)",
        "(type tuple i64)",
        "(def bad ((tp (tuple i64 str))) -> i64 (vec-ref tp 2))",
        "(def bad ((tp (tuple i64 str))) -> i64 (vec-ref tp -1))",
        "(def bad ((tp (tuple i64 str)) (i i64)) -> i64 (requires (and (>= i 0) (< i 2))) (vec-ref tp i))",
        "(def bad ((tp (tuple i64 i64)) (i i64)) -> i64 (vec-ref tp i))",
        "(def bad () -> (tuple i64 str) (vec \"oops\" \"hi\"))",
        "(def bad () -> (tuple i64 str) #(\"oops\" \"hi\"))",
        "(def bad () -> (tuple i64 str) (vec 1))",
        "(def bad () -> (tuple i64 str) #(1 \"hi\" 3))",
        "(def bad ((tp (tuple i64 str))) -> i64 (ensures (= result 3)) (vec-len tp))",
        "(def bad () -> (tuple i64 str) (vec (+ 1152921504606846975 1) \"hi\"))",
        "(def bad-utd-tup ((v (vec i64))) -> (i64 (= result 0)) (bind ((tp (tuple i64 str))) (values (vec (vec-get-or v 0 0) \"hi\")) (if (> (vec-ref tp 0) 1152921504606846975) 1 0)))",
        "(def bad ((f future)) -> future f)",
        "(def bad ((f (future i64))) -> (future i64) f)",
        "(def bad ((f (? (future i64)))) -> i64 0)",
        "(def bad ((tp (tuple i64 (future str)))) -> i64 0)",
        "(def bad ((x i64)) -> i64 (force (future x)))",
        "(def bad ((x i64)) -> i64 (await (spawn-future x)))",
        "(def bad ((f (future))) -> i64 !actors 0)",
        "(def bad ((f (future i64 str))) -> i64 !actors 0)",
        "(def bad ((f (future !vec))) -> i64 !actors 0)",
        "(type UV (!vec i64)) (def bad ((f (future UV))) -> i64 !actors 0)",
        "(type future i64)",
        "(def bad ((g (fn (i64) i64 !e))) -> i64 0)",
        "(def bad ((g (fn (i64) i64 (!io !e)))) -> i64 0)",
        "(def bad ((x i64)) -> i64 !e x)",
        "(def (bad !e) ((g (fn (i64) i64 !other))) -> i64 0)",
        "(def (bad !e) ((x i64)) -> i64 !other x)",
        "(def bad ((g (fn (i64) i64 (!pure !io)))) -> i64 0)",
        "(def bad ((g (fn (i64) i64 (!pure)))) -> i64 0)",
        "(def bad ((g (fn (i64) i64 !vec))) -> i64 0)",
        "(def (bad !io) ((x i64)) -> i64 x)",
        "(def (bad !pure) ((x i64)) -> i64 x)",
        "(def (bad !vec) ((x i64)) -> i64 x)",
        "(def (bad !i64-vec) ((x i64)) -> i64 x)",
        "(def (bad !e !e) ((x i64)) -> i64 x)",
        "(def (bad !) ((x i64)) -> i64 x)",
        "(struct (S !io) (x i64))",
        "(data (D !vec) (Mk (x i64)))",
        "(type (Tz !e !e) (fn (i64) i64 !e))",
        "(def (bad !e) ((x !e)) -> !e x)",
        "(def bad ((g (fn (i64) i64 !io))) -> (fn (i64) i64) g)",
        "(def (bad !e) ((x i64)) -> i64 !e (ensures (= result x)) x)",
        "(def (ef !e) ((x i64)) -> i64 !e x) (def bad ((x i64)) -> i64 (ef x))",
        "(def bad () -> i64 (let ((g (lambda ((v !vec)) 0))) 0))",
        "(def bad () -> i64 (let ((g (lambda ((v (!vec i64))) -> i64 0))) 0))",
        "(type UV (!vec i64)) (def bad () -> i64 (let ((g (lambda ((v UV)) -> i64 0))) 0))",
        "(def bad () -> i64 !io (let ((g (lambda ((v !vec)) 0))) 0))",
        "(def bad () -> (fn (i64) str) (lambda ((x i64)) -> str x))",
        "(def bad () -> (fn (i64) i64) (lambda ((x i64)) -> i64 (+ x 1)))",
        "(def bad () -> (fn (i64) i64) (lambda ((x i64)) -> i64 (/ x 0)))",
        "(def bad () -> (fn (i64) i64) (lambda ((x i64) (x str)) -> i64 x))",
        "(def bad () -> (fn (i64) i64) (lambda ((x i64)) -> i64))",
        "(def bad () -> i64 (let ((g (lambda ((f (future i64))) -> i64 0))) 0))",
        "(def bad () -> i64 (let ((g (lambda ((h (fn (i64) i64 !e))) -> i64 0))) 0))",
        "(def bad () -> (values) 0)",
        "(def bad () -> i64 (values))",
        "(def bad () -> (values i64 !vec) (values 1 nil))",
        "(def bad () -> i64 (bind ((v !vec)) (values nil) 0))",
        "(def bad () -> i64 (mv-let ((v (!vec i64))) (values nil) 0))",
        "(type UV (!vec i64)) (def bad () -> i64 (bind ((v UV)) (values 1) 0))",
        "(def pair-v ((x i64)) -> (values i64 str) (values x \"ok\")) (def bad () -> i64 (bind ((a str) (b i64)) (pair-v 1) b))",
        "(def pair-v ((x i64)) -> (values i64 str) (values x \"ok\")) (def bad () -> i64 (bind ((a i64)) (pair-v 1) a))",
        "(def pair-v ((x i64)) -> (values i64 str) (values x \"ok\")) (def bad () -> i64 (bind ((a i64) (b str) (c i64)) (pair-v 1) a))",
        "(def pair-v ((x i64)) -> (values i64 str) (values x \"ok\")) (def bad () -> i64 (bind ((a i64) (a str)) (pair-v 1) 0))",
        "(def pair-v ((x i64)) -> (values i64 str) (values x \"ok\")) (def bad ((x i64)) -> i64 (requires (and (>= x 0) (< x 100))) (ensures (= result x)) (bind ((n i64) (s str)) (pair-v x) (+ n 1)))",
        "(def bad () -> (values i64 str) (values (+ 1152921504606846975 1) \"a\"))",
        "(def bad ((x (values i64 i64))) -> i64 0)",
        "(struct SVal (x (values i64 i64)))",
        "(data DVal (MkV (x (values i64 i64))))",
        "(def bad ((x (? (values i64 i64)))) -> i64 0)",
        "(def bad ((x (tuple (values i64 i64)))) -> i64 0)",
        "(def bad ((x (vec (values i64 i64)))) -> i64 0)",
        "(def bad () -> i64 (bind ((a (values i64 i64))) (values 1) 0))",
        "(def bad () -> i64 (let ((g (lambda ((x (values i64 i64))) 0))) 0))",
        "(type PR (values i64 i64)) (def bad ((x PR)) -> i64 0)",
        "(type PR (values i64 i64)) (struct SPR (x PR))",
        "(def bad () -> i64 (let ((p (values 1 42))) 0))",
        "(def pair-ii ((x i64)) -> (values i64 i64) (values x 42)) (def bad ((x i64)) -> i64 (let ((p (pair-ii x))) 0))",
        "(def (id a) ((x a)) -> a x) (def bad () -> i64 (bind (a b) (id (values 1 42)) a))"
    ]
}

/// Self-test table chunk 2/2 of xan-st-t7-types bad-srcs (list items).
// local
fn xan_st_t7_types_bad_srcs_2() -> Val {
    vec![
        "(def (id a) ((x a)) -> a x) (def pair-ii ((x i64)) -> (values i64 i64) (values x 42)) (def bad ((x i64)) -> i64 (bind (a b) (id (pair-ii x)) a))",
        "(def bad () -> i64 (match (values 1 42) (_ 0)))",
        "(def bad () -> i64 (case (values 1 42) (else 0)))",
        "(def pair-ii ((x i64)) -> (values i64 i64) (values x 42)) (def bad ((x i64)) -> i64 (bind ((a i64) (b i64)) (values (pair-ii x) 1) (+ a b)))",
        "(def pair-ii ((x i64)) -> (values i64 i64) (values x 42)) (def bad ((x i64)) -> (values i64 i64) (values (pair-ii x)))",
        "(def bad ((x i64)) -> (values i64 i64) (ensures (= 1 1)) (values x 42))",
        "(def c2-f1 ((tp (tuple i64 str))) -> (i64 (= result 0)) (if (> (vec-ref tp 0) 1152921504606846975) 1 0))",
        "(def c2-f2 ((tp (tuple i64 str))) -> (i64 (= result 1)) (if (equal (vec-ref tp 0) (vec-ref tp 0)) 1 0))",
        "(def c2-f3 ((tp (tuple i64 str))) -> i64 (fx+ (vec-ref tp 0) 0))",
        "(def c2-f4 ((tp (tuple (tuple i64 i64) str))) -> i64 (vec-len (vec-ref tp 0)))",
        "(def c2-f5 ((tp (tuple i64 i64)) (i i64)) -> (i64 (= result 0)) (requires (and (>= i 0) (< i 2))) (if (> (vec-ref tp i) 1152921504606846975) 1 0))",
        "(def take-t ((tp (tuple i64 str))) -> i64 (vec-len tp)) (def c2-ex-call ((v (vec i64))) -> i64 (take-t (vec (vec-get-or v 0 0) \"hi\")))",
        "(def c2-ex-ret ((v (vec i64))) -> (tuple i64 str) (vec (vec-get-or v 0 0) \"hi\"))",
        "(def c2-ex-ens ((tp (tuple i64 str))) -> (tuple i64 str) (ensures (equal (vec-ref result 0) (vec-ref result 0))) tp)",
        "(struct STup (tp (tuple i64 str))) (def c2-ex-struct-mk ((v (vec i64))) -> STup (make-STup (vec (vec-get-or v 0 0) \"hi\")))",
        "(struct STup (tp (tuple i64 str))) (def c2-ex-struct-get ((s STup)) -> i64 (vec-len (STup-tp s)))",
        "(def take-opt ((x (? i64))) -> i64 (if (null x) 0 x)) (def c3-ovf () -> i64 (take-opt (+ 1152921504606846975 1)))",
        "(def take-opt ((x (? i64))) -> i64 (if (null x) 0 x)) (def c3-utd-arg ((v (vec i64))) -> i64 (take-opt (vec-get-or v 0 0)))",
        "(def c3-utd-ret ((v (vec i64))) -> (? i64) (vec-get-or v 0 0))",
        "(def c3-utd-lam ((v (vec i64))) -> (fn () (? i64)) (lambda () -> (? i64) (vec-get-or v 0 0)))",
        "(struct SOpt (x (? i64))) (def c3-struct-ovf () -> SOpt (make-SOpt (+ 1152921504606846975 1)))",
        "(def c4-def () -> (values i64) (+ 1152921504606846975 1))",
        "(def c4-def-v () -> (values i64) (values (+ 1152921504606846975 1)))",
        "(def c4-lam () -> (fn () (values i64)) (lambda () -> (values i64) (+ 1152921504606846975 1)))",
        "(def c4-opt () -> (values (? i64)) (+ 1152921504606846975 1))",
        "(def c5-lam-exp () -> (fn () (values i64 str)) (lambda () -> (values i64 str) (values (+ 1152921504606846975 1) \"a\")))",
        "(def c5-lam-inf () -> i64 (let ((g (lambda () (values (+ 1152921504606846975 1) 0)))) 0))",
        "(def c5-lam-opt () -> (fn () (values (? i64) str)) (lambda () -> (values (? i64) str) (values (+ 1152921504606846975 1) \"a\")))",
        "(def (id-mv a) ((x a)) -> (values a i64) (values x 0)) (def c6-mv ((v (vec i64))) -> (i64 (= result 0)) (bind (m k) (id-mv (vec-get-or v 0 0)) (if (> m 1152921504606846975) 1 0)))",
        "(def (rmv a) ((n i64) (x a)) -> (values a i64) (requires (>= n 0)) (decreases n) (if (= n 0) (values x 0) (rmv (- n 1) x))) (def c6-rmv ((v (vec i64))) -> (i64 (= result 0)) (bind (m k) (rmv 1 (vec-get-or v 0 0)) (if (> m 1152921504606846975) 1 0)))",
        "(def (id-opt a) ((x a)) -> (? a) x) (def c6-opt ((v (vec i64))) -> (i64 (= result 0)) (let ((o (id-opt (vec-get-or v 0 0)))) (if (null o) 0 (if (> o 1152921504606846975) 1 0))))",
        "(def (ropt a) ((n i64) (x a)) -> (? a) (requires (>= n 0)) (decreases n) (if (= n 0) x (ropt (- n 1) x))) (def c6-ropt ((v (vec i64))) -> (i64 (= result 0)) (let ((o (ropt 1 (vec-get-or v 0 0)))) (if (null o) 0 (if (> o 1152921504606846975) 1 0))))",
        "(def (id-tup a) ((x a)) -> (tuple a i64) (vec x 0)) (def c6-tup ((v (vec i64))) -> (i64 (= result 0)) (let ((tp (id-tup (vec-get-or v 0 0)))) (if (> (vec-ref tp 0) 1152921504606846975) 1 0)))",
        "(def (rtup a) ((n i64) (x a)) -> (tuple a i64) (requires (>= n 0)) (decreases n) (if (= n 0) (vec x 0) (rtup (- n 1) x))) (def c6-rtup ((v (vec i64))) -> (i64 (= result 2)) (vec-len (rtup 1 (vec-get-or v 0 0))))",
        "(def h1-bool () -> i64 (let ((g (lambda ((b bool)) b))) 0))",
        "(def h1-int () -> i64 (let ((g (lambda ((v (vec i64))) (vec-get-or v 0 0)))) 0))",
        "(def h1-mv () -> i64 (let ((g (lambda ((v (vec i64))) (values (vec-get-or v 0 0) 0)))) 0))",
        "(def h2-ret ((b (? bool))) -> (? bool) b)",
        "(def h2-eq ((b (? bool))) -> (i64 (= result 1)) (if (null b) 1 (if (eq b t) 1 (if b 0 1))))",
        "(struct SB (flag (? bool))) (def h2-st-ret ((s SB)) -> (? bool) (SB-flag s))",
        "(struct SB (flag (? bool))) (def h2-st-eq ((s SB)) -> (i64 (= result 1)) (let ((f (SB-flag s))) (if (null f) 1 (if (eq f t) 1 (if f 0 1)))))",
        "(struct SFut (f (future i64))) (def h3-s ((s SFut)) -> SFut s)",
        "(struct SFut (f (future i64))) (struct OuterF (s SFut)) (def h3-nested ((o OuterF)) -> OuterF o)",
        "(data DFut (DFNone) (DFSome (f (future i64)))) (def h3-d ((d DFut)) -> DFut d)",
        "(data DFut (DFNone) (DFSome (f (future i64)))) (def h3-ctor () -> i64 (let ((d (DFNone))) 0))",
        "(module m2sh (def bad () -> i64 (let ((lambda 1)) (lambda 2))))",
        "(module m2sh2 (def bad () -> i64 (let ((bind 1)) (bind 2))))",
        "(def m3-pure-bare () -> i64 (let ((g (lambda ((x i64)) -> !vec x))) 0))",
        "(def m3-pure-param () -> i64 (let ((g (lambda ((x i64)) -> (!vec i64) x))) 0))",
        "(type UV (!vec i64)) (def m3-pure-alias () -> i64 (let ((g (lambda ((x i64)) -> UV x))) 0))",
        "(def m3-eff-bare () -> i64 !io (let ((g (lambda ((x i64)) -> !vec x))) 0))",
        "(def m3-eff-param () -> i64 !io (let ((g (lambda ((x i64)) -> (!vec i64) x))) 0))",
        "(type UV (!vec i64)) (def m3-eff-alias () -> i64 !io (let ((g (lambda ((x i64)) -> UV x))) 0))",
        "(def launder-v1 ((v (vec i64))) -> (values i64) (vec-get-or v 0 0)) (def bad-v1 ((v (vec i64))) -> (i64 (= result 0)) (if (> (launder-v1 v) 1152921504606846975) 1 0))",
        "(def launder-mv ((n i64) (v (vec i64))) -> (values i64 i64) (requires (>= n 0)) (decreases n) (if (= n 0) (values (vec-get-or v 0 0) 0) (launder-mv (- n 1) v))) (def bad-mv ((v (vec i64))) -> (i64 (= result 0)) (bind ((x i64) (y i64)) (launder-mv 0 v) (if (> x 1152921504606846975) 1 0)))",
        "(def bad-lam-unann-param () -> (fn (i64) i64) (lambda (x) -> i64 (if (> x 1152921504606846975) (/ 1 0) 0)))",
        "(def bad-lam-unann-ret ((v (vec i64))) -> (fn () i64) (lambda () (vec-get-or v 0 0)))",
        "(def bad-bang-eb ((x !ext-bytes)) -> !ext-bytes x)",
        "(def bad-bang-mb ((x !mut-bytes)) -> !mut-bytes x)",
        "(type strbuf i64)",
        "(type ext-bytes i64)",
        "(type mut-bytes i64)",
        "(def (bad-eff-sb !strbuf) ((x i64)) -> i64 x)",
        "(def bad-mb-mut ((m mut-bytes)) -> i64 (mut-bytes-set-u8! m 0 1))",
        "(def bad-eb-wrap ((h i64)) -> ext-bytes (ffi-ext-bytes-wrap h))",
        "(def bad-pat-eb ((v any)) -> i64 (match v ((: x ext-bytes) 1) (_ 0)))",
        "(def bad-pat-mb ((v any)) -> i64 (match v ((: x mut-bytes) 1) (_ 0)))"
    ]
}

/// Assemble the bad-srcs table of xan-st-t7-types from its ordered chunks.
// local
fn xan_st_t7_types_bad_srcs() -> Val {
    append(xan_st_t7_types_bad_srcs_1(), xan_st_t7_types_bad_srcs_2())
}

/// Test 14: T7 typing and effect parity ((? T), (tuple ...), future/(future T), 3-arg fn & !e, typed lambda, values + bind/mv-let).
// !caps: !io
pub fn xan_st_t7_types() -> Val {
    let ok_src = xan_st_t7_types_ok_src();
    let ok_r = xan_verify_source(ok_src);
    let bad_srcs = xan_st_t7_types_bad_srcs();
    let bad_r = xan_st_all_rejected(bad_srcs, 0);
    let eq_m1 = xan_verify_opt_equiv("(def opt-inc ((x (? i64))) -> i64 (requires (not (null x)) (>= x 0) (< x 100)) (fx* x 2))", "(def opt-inc ((x (? i64))) -> i64 (requires (not (null x)) (>= x 0) (< x 100)) (fxshl x 1))");
    let ok = if al_truthy(&(head(ok_r))) {
        (if al_truthy(&(head(bad_r))) { head(eq_m1) } else { None })
    } else {
        None
    };
    xan_st_report("t7-types-values-nullable-tuple-lambda-eff", ok, (if al_truthy(&(ok)) { concat(xan_st_vstats(tail(ok_r)), " ", xan_st_rej_count(bad_r, bad_srcs), " equiv_m1=ok") } else { (if head(ok_r).is_none() { concat("positive suite failed: ", tail(ok_r)) } else { (if head(eq_m1).is_none() { concat("M1 equiv failed: ", tail(eq_m1)) } else { tail(bad_r) }) }) }))
}

/// True for an exact borrow head name (lowercased), never a prefix: `&rest` and `&open` are not borrows.
pub fn xan_t18c_bor_head_p(s: Val) -> bool {
    (
        stringp(s) &&
        (
            (s == "&vec") ||
            (
                (s == "&map") ||
                (
                    (s == "&record") ||
                    (
                        (s == "&strbuf") ||
                        (
                            (s == "&i64-vec") ||
                            ((s == "&f64-vec") || ((s == "&f32-vec") || ((s == "&i32-vec") || (s == "&u8-vec"))))
                        )
                    )
                )
            )
        )
    )
}

/// The base type of a borrow type (`(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`); any other type unchanged.
pub fn xan_t18c_erase_type(ty: Val) -> Val {
    if (symbolp(ty) &&
        (!ty.is_none()) &&
        al_truthy(&(xan_t18c_bor_head_p(string_downcase(ty.to_string()))))) {
        string_to_symbol((&ty.to_string()[1..ty.to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if (pairp(ty) &&
        symbolp(head(ty)) &&
        (!head(ty).is_none()) &&
        al_truthy(&(xan_t18c_bor_head_p(string_downcase(head(ty).to_string()))))) {
        cons(
            string_to_symbol((&head(ty).to_string()[1..head(ty).to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
            tail(ty)
        )
    } else {
        ty
    }
}

/// Reverses `acc` in front of an (improper) tail.
pub fn xan_t18c_rev_tail(acc: Val, tail_2: Val) -> Val {
    if acc.is_none() {
        tail_2
    } else {
        xan_t18c_rev_tail(tail(acc), cons(head(acc), tail_2))
    }
}

/// A parameter list with the top-level type of every `(name Type ...)` parameter erased.
pub fn xan_t18c_erase_params(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        xan_t18c_rev_tail(acc, ps)
    } else {
        let p = head(ps);
        xan_t18c_erase_params(tail(ps), cons(
            if (pairp(p) && pairp(tail(p))) {
                cons(head(p), cons(xan_t18c_erase_type(head(tail(p))), tail(tail(p))))
            } else {
                p
            },
            acc
        ))
    }
}

/// One top-level form with borrow parameter types erased (`def` / `def-` and long forms; `module` bodies).
pub fn xan_t18c_erase_form(f: Val) -> Val {
    if (!(pairp(f) && symbolp(head(f)) && (!head(f).is_none()) && pairp(tail(f)))) {
        f
    } else {
        let h = string_downcase(head(f).to_string());
        if (((h == "def") || (h == "def-") || (h == "defun") || (h == "defun-local")) &&
            pairp(tail(tail(f)))) {
            cons(
                head(f),
                cons(head(tail(f)), cons(xan_t18c_erase_params(head(tail(tail(f))), None), tail(tail(tail(f)))))
            )
        } else if (h == "module") {
            cons(head(f), cons(head(tail(f)), xan_t18c_erase_forms(tail(tail(f)), None)))
        } else {
            f
        }
    }
}

/// Every top-level form with borrow parameter types erased.
pub fn xan_t18c_erase_forms(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        xan_t18c_rev_tail(acc, forms)
    } else {
        xan_t18c_erase_forms(tail(forms), cons(xan_t18c_erase_form(head(forms)), acc))
    }
}

/// Wave-T18 suite: a contract over `&` borrow parameters verifies with the same VC and certificate counts as its
/// base-type twin, the two are certified equivalent, and a borrow type outside a parameter fails closed.
// !caps: (!io !try)
pub fn xan_st_t18c_borrows() -> Val {
    let sb = "(def f ((v (&vec i64)) (m (&map str i64))) -> i64 (ensures (>= result 0)) (len v))";
    let sp = "(def f ((v (vec i64)) (m (map str i64))) -> i64 (ensures (>= result 0)) (len v))";
    let rb = xan_verify_source(sb);
    let rp = xan_verify_source(sp);
    let eq = xan_verify_opt_equiv(sb, sp);
    let rf = xan_verify_source("(struct S (a (&vec i64)))\n(def g ((s S)) -> i64 1)");
    let rl = xan_verify_source("(def h ((v (list (&vec i64)))) -> i64 1)");
    let ok = if al_truthy(&(head(rb))) {
        if al_truthy(&(head(rp))) {
            if (al_at(tail(rb), 3) == al_at(tail(rp), 3)) {
                if (al_at(tail(rb), 4) == al_at(tail(rp), 4)) {
                    (if al_truthy(&(head(eq))) { (head(rf).is_none() && head(rl).is_none()) } else { None })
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
    };
    xan_st_report("t18c-borrows", ok, (if (!al_truthy(&(head(rb)))) { concat("borrow positive failed: ", tail(rb).to_string()) } else { (if (!al_truthy(&(head(rp)))) { concat("base twin failed: ", tail(rp).to_string()) } else { (if (!al_truthy(&(head(eq)))) { concat("borrow erasure not certified equivalent: ", tail(eq).to_string()) } else { (if al_truthy(&(head(rf))) { "a borrow struct field was accepted" } else { (if al_truthy(&(head(rl))) { "a nested borrow type was accepted" } else { (if (!al_truthy(&(ok))) { "VC or certificate counts differ from the base-type twin" } else { concat("vcs=", (al_at(tail(rb), 3)).to_string(), " kernel_certs=", (al_at(tail(rb), 4)).to_string(), " equiv=1/1 rejected=2/2") }) }) }) }) }) }))
}

