// [Alien pure view (rust) | 158 fns, 0 structs | 0 effectful]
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

/// Drop laws referencing any lexically shadowed symbol before proof verification.
pub fn xao_filter_unshadowed_laws_loop(laws: Val, shadow: Val, acc: Val) -> Val {
    if laws.is_none() {
        reverse(acc)
    } else {
        let law = head(laws);
        if (al_truthy(&(xao_pat_uses_shadow_p(xao_law_lhs(law), shadow))) ||
            al_truthy(&(xao_pat_uses_shadow_p(xao_law_rhs(law), shadow)))) {
            xao_filter_unshadowed_laws_loop(tail(laws), shadow, acc)
        } else {
            xao_filter_unshadowed_laws_loop(tail(laws), shadow, cons(law, acc))
        }
    }
}

/// Filter the law list to only unshadowed laws, short-circuiting when the shadow map is empty.
pub fn xao_filter_unshadowed_laws(laws: Val, shadow: Val) -> Val {
    if (shadow.is_none() || (shadow.len() == 0)) {
        laws
    } else {
        xao_filter_unshadowed_laws_loop(laws, shadow, None)
    }
}

/// Iterative pre-scan checking whether an expression calls any unshadowed law-indexed or constant-foldable operator so irrelevant expressions bypass e-graph building.
pub fn xao_expr_has_relevant_op_loop(stk: Val, rel_ops: Val, shadow: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let cur = head(stk);
        let rem = tail(stk);
        if ((!pairp(cur)) ||
            (!symbolp(head(cur))) ||
            (!al_truthy(&(xao_proper_list_p(cur)))) ||
            al_truthy(&(xao_special_opaque_head_p(head(cur)))) ||
            shadow.contains_key(head(cur))) {
            xao_expr_has_relevant_op_loop(rem, rel_ops, shadow)
        } else if rel_ops.contains_key(head(cur)) {
            true
        } else {
            xao_expr_has_relevant_op_loop(xao_rev_append(tail(cur), rem), rel_ops, shadow)
        }
    }
}

/// Root-to-lambda operator paths in pre-order (quoted data skipped), one reversed head list per literal lambda.
pub fn xao_lambda_paths_loop(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let it = head(stk);
        let e = head(it);
        let path = tail(it);
        let rem = tail(stk);
        if ((!pairp(e)) || al_truthy(&(xao_fl_form_p(e)))) {
            xao_lambda_paths_loop(rem, acc)
        } else if (al_eq(head(e), sym("quote")) || al_eq(head(e), sym("quasiquote"))) {
            xao_lambda_paths_loop(rem, acc)
        } else {
            let p2 = cons((if symbolp(head(e)) { head(e) } else { sym("xao-call") }), path);
            xao_lambda_paths_loop(xao_push_path_items(e, p2, rem), (if al_eq(head(e), sym("lambda")) { cons(path, acc) } else { acc }))
        }
    }
}

/// Push every element of a (possibly dotted) list with the same parent path onto the lambda-path worklist.
pub fn xao_push_path_items(xs: Val, path: Val, stk: Val) -> Val {
    if pairp(xs) {
        xao_push_path_items(tail(xs), path, cons(cons(head(xs), path), stk))
    } else if xs.is_none() {
        stk
    } else {
        cons(cons(xs, path), stk)
    }
}

/// A rewrite must not move, duplicate, drop or create a literal `(lambda ...)`: the compiler checks literal lambdas
/// statically in call heads, typed bindings and fn-typed arguments (and xa-try exempts them), so that can change compilation.
pub fn xao_lambda_moved_p(expr: Val, cand: Val) -> bool {
    (!(xao_lambda_paths_loop(vec![cons(expr, None)], None) == xao_lambda_paths_loop(vec![cons(cand, None)], None)))
}

/// Heads whose slot 0 the compiler reads as a constructor tag: a quoted '__pvec / '__struct_* symbol or an ADT tag
/// number there makes the call a pvec, struct or data value statically.
pub fn xao_vec_like_head_p(h: Val) -> bool {
    (
        al_eq(h, sym("vec")) ||
        (al_eq(h, sym("__xa_raw_f64_struct")) || al_eq(h, sym("__xa_raw_i64_struct")))
    )
}

/// Literal that may act as a constructor tag (number, string, float or quoted form); variables and calls never do.
pub fn xao_tag_lit_p(x: Val) -> bool {
    if pairp(x) {
        (if al_eq(head(x), sym("quote")) { true } else { xao_fl_form_p(x) })
    } else {
        (!symbolp(x))
    }
}

/// Printed keys of the literal slot-0 tags of every vec-like call (quoted data skipped), one per call.
pub fn xao_vec_tags_loop(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if ((!pairp(e)) || al_truthy(&(xao_fl_form_p(e)))) {
            xao_vec_tags_loop(rem, acc)
        } else if (al_eq(head(e), sym("quote")) || al_eq(head(e), sym("quasiquote"))) {
            xao_vec_tags_loop(rem, acc)
        } else {
            xao_vec_tags_loop(xao_push_vec_or_pair(e, rem), if (al_truthy(&(xao_vec_like_head_p(head(e)))) &&
                    pairp(tail(e)) &&
                    al_truthy(&(xao_tag_lit_p(head(tail(e)))))) {
                cons(format_sexp(head(tail(e))), acc)
            } else {
                acc
            })
        }
    }
}

/// Count how many times each key occurs in a list of strings.
pub fn xao_count_keys(ks: Val, m: HashMap<String, i64>) -> Val {
    if ks.is_none() {
        m
    } else {
        xao_count_keys(tail(ks), map_put(m, head(ks), al_wrap((al_map_get_or(m, head(ks), 0) + 1))))
    }
}

/// True when a rewrite puts a literal into the tag slot of more vec-like calls than before (F1: a folded '__pvec,
/// '__struct_* or ADT number would retype a plain (vec ...) and can break compilation).
pub fn xao_vec_tag_created_p(expr: Val, cand: Val) -> bool {
    let kc = xao_vec_tags_loop(vec![cand], None);
    if (!kc.is_none()) {
        {
            let me = xao_count_keys(xao_vec_tags_loop(vec![expr], None), HashMap::new());
            let mc = xao_count_keys(kc, HashMap::new());
            xao_some_key_grew_p(map_keys(mc), mc, me)
        }
    } else {
        None
    }
}

/// True when some key has a larger count in `mc` than in `me`.
pub fn xao_some_key_grew_p(ks: Val, mc: Val, me: Val) -> bool {
    if ks.is_none() {
        None
    } else if (mc.get(head(ks)) > al_map_get_or(me, head(ks), 0)) {
        true
    } else {
        xao_some_key_grew_p(tail(ks), mc, me)
    }
}

/// Keep a vec-like call's original slot-0 argument when its separate optimization produced a new literal (F1).
pub fn xao_keep_vec_tag(hd: Val, args: Val, oargs: Val) -> Val {
    if (al_truthy(&(xao_vec_like_head_p(hd))) &&
        pairp(args) &&
        pairp(oargs) &&
        al_truthy(&(xao_tag_lit_p(head(oargs)))) &&
        (!(head(oargs) == head(args)))) {
        cons(head(args), tail(oargs))
    } else {
        oargs
    }
}

/// Return the cheapest possible root member directly: only a leaf or zero-argument shift can cost 10.
/// The smallest node ID still wins ties, exactly as in extraction. All other candidates need relaxation.
// local
fn xao_cost10_member(nids: XaoIntList, raw: XaoRawTable, red: XaoIntSet, best: i64) -> i64 {
    if nids.is_none() {
        best
    } else {
        let nid = head(nids);
        if (((best >= 0) && (nid >= best)) || red.contains_key(nid)) {
            xao_cost10_member(tail(nids), raw, red, best)
        } else {
            let enode = xao_nd_enode(raw.get(nid));
            xao_cost10_member(tail(nids), raw, red, if (al_eq(head(enode), sym("leaf")) ||
                    (head(tail(tail(enode))).is_none() &&
                        (al_eq(head(tail(enode)), sym("fxshl")) || al_eq(head(tail(enode)), sym("fxshr"))))) {
                nid
            } else {
                best
            })
        }
    }
}

/// Resolve the known lower bound without a whole-graph table; otherwise use normal cycle-safe extraction.
// local
fn xao_extract_root(root_nid: i64, eg: Vec<Val>, impure_fns: Val, shadow: XaoShadowSet) -> (i64, Vec<Val>) {
    let cid = xao_find(root_nid, xao_eg_uf(eg));
    let best = xao_cost10_member(xao_eg_classes(eg).get(cid), xao_eg_raw(eg), xao_eg_reduced(eg), -1);
    if (best >= 0) {
        (best, eg)
    } else {
        xao_extract_best(cid, xao_compute_costs(eg), eg, HashMap::new(), impure_fns, shadow)
    }
}

/// Run proof-carrying e-graph saturation on a single expression (with opaque subforms already optimized)
/// Returns (values opt-expr steps verified-p changed-p)
pub fn xao_egraph_optimize_single(expr: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val) -> Val {
    xao_egraph_optimize_single_k(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, None)
}

/// E-graph optimization under root class `k` and effect/alias context `tctx`.
pub fn xao_egraph_optimize_single_k_ctx(expr: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, k: Val, tctx: Val) -> Val {
    if ((max_iters <= 0) ||
        (node_cap <= 0) ||
        (!pairp(expr)) ||
        (!symbolp(head(expr))) ||
        (!al_truthy(&(xao_proper_list_p(expr)))) ||
        al_truthy(&(xao_special_opaque_head_p(head(expr)))) ||
        shadow.contains_key(head(expr))) {
        (expr, None, true, None)
    } else {
        let law_idx = xao_ensure_law_index(laws);
        let lit_rules = al_at(law_idx, 2);
        let rel_ops = al_at(law_idx, 3);
        if (lit_rules.is_none() &&
            (!(al_truthy(&(xao_expr_has_relevant_op_loop(vec![expr], rel_ops, shadow)))))) {
            (expr, None, true, None)
        } else {
            let ares = {
                let (root_nid, eg1) = xao_add_expr(expr, xao_eg_empty(), impure_fns, shadow);
                let (_iters, eg2) = xao_sat_loop_ctx(
                eg1,
                root_nid,
                law_idx,
                0,
                max_iters,
                node_cap,
                impure_fns,
                shadow,
                int_vars,
                (if k.is_none() { None } else { cons(root_nid, k) }),
                tctx
            );
                if xao_eg_pedges(eg2).is_none() {
                    None
                } else {
                    let (best_nid, eg3) = xao_extract_root(root_nid, eg2, impure_fns, shadow);
                    let nd = xao_eg_raw(eg3).get(best_nid);
                    if nd.is_none() {
                        None
                    } else {
                        let cand = xao_nd_expr(nd);
                        if ((cand == expr) ||
                            al_truthy(&(xao_lambda_moved_p(expr, cand))) ||
                            al_truthy(&(xao_vec_tag_created_p(expr, cand)))) {
                            None
                        } else {
                            let steps = xao_explain(root_nid, best_nid, eg3);
                            let ok = if steps.is_none() {
                                (expr == cand)
                            } else {
                                xao_verify_chain_loop_k_ctx(
                                    expr,
                                    cand,
                                    steps,
                                    al_at(law_idx, 4),
                                    impure_fns,
                                    shadow,
                                    int_vars,
                                    k,
                                    tctx
                                )
                            };
                            if al_truthy(&(ok)) {
                                vec![cand, steps]
                            } else {
                                0
                            }
                        }
                    }
                }
            };
            if ares.is_none() {
                (expr, None, true, None)
            } else if vecp(ares) {
                (al_at(ares, 0), al_at(ares, 1), true, true)
            } else {
                (expr, None, None, None)
            }
        }
    }
}

/// E-graph optimization where k (nil or the declared return class) marks expr as a def body root for the root exception.
pub fn xao_egraph_optimize_single_k(expr: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, k: Val) -> Val {
    xao_egraph_optimize_single_k_ctx(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, k, None)
}

/// Recursive bottom-up optimizer preserving quote, let/let* bindings, lambda params,
/// mv-let vars, case keys, setq target, etc., while tracking lexical shadowing, types & proof certs.
/// Extract non-nil per-binding proof certificates from a list of let/let* binding cert records.
pub fn xao_bcerts_pcerts(bcerts: Val, acc: Val) -> Val {
    if bcerts.is_none() {
        reverse(acc)
    } else {
        let bc = head(bcerts);
        if ((!bc.is_none()) && (!((al_at(bc, 3)).is_none()))) {
            xao_bcerts_pcerts(tail(bcerts), cons(al_at(bc, 3), acc))
        } else {
            xao_bcerts_pcerts(tail(bcerts), acc)
        }
    }
}

/// Remove any variables mutated by `setq` inside `expr` from the known-integer-variable map (preserving `'non-int` guards).
pub fn xao_drop_setq_iv(expr: Val, has_setq: Val, iv: Val) -> Val {
    if (has_setq.is_none() || (iv.len() == 0)) {
        iv
    } else {
        xao_intvars_del_mut_syms(xao_collect_setq_vars(expr, None), iv)
    }
}

/// Remove variables mutated by `setq` across a list of expressions from the known-integer-variable map (preserving `'non-int` guards).
pub fn xao_drop_setq_iv_list(exprs: Val, has_setq: Val, iv: Val) -> Val {
    if (has_setq.is_none() || (iv.len() == 0)) {
        iv
    } else {
        xao_intvars_del_mut_syms(xao_collect_setq_vars_list(exprs, None), iv)
    }
}

/// Depth-bounded sequence optimizer invalidating type facts after any setq.
pub fn xao_opt_expr_list_d(exprs: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: Val, epset: Val, depth: i64, acc: Val, certs: Val, all_ok: Val, any_chg: Val) -> Val {
    if exprs.is_none() {
        (reverse(acc), all_ok, any_chg, reverse(certs))
    } else {
        let (oe, steps, ok, chg, pcert) = xao_optimize_expr_rec_d(head(exprs), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth);
        let iv1 = xao_drop_setq_iv(head(exprs), has_setq, int_vars);
        xao_opt_expr_list_d(tail(exprs), laws, max_iters, node_cap, impure_fns, shadow, iv1, has_setq, epset, depth, cons(oe, acc), cons(pcert, certs), (if al_truthy(&(all_ok)) { ok } else { None }), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
    }
}

/// Optimize a sequence of expressions in order while invalidating type facts after any setq.
pub fn xao_opt_expr_list(exprs: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: Val, epset: Val, acc: Val, certs: Val, all_ok: Val, any_chg: Val) -> Val {
    xao_opt_expr_list_d(exprs, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, 0, acc, certs, all_ok, any_chg)
}

/// Optimize parallel let/par-let binding RHS expressions and collect per-binding proof certs.
pub fn xao_opt_bindings(binds: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: Val, epset: Val, depth: i64, acc: Val, bcerts: Val, all_ok: Val, any_chg: Val) -> Val {
    if binds.is_none() {
        (reverse(acc), all_ok, any_chg, reverse(bcerts))
    } else {
        let b = head(binds);
        if (pairp(b) && al_truthy(&(xao_list_len_eq_fast(b, 2)))) {
            let (ov, steps, ok, chg, pcert) = xao_optimize_expr_rec_d(head(tail(b)), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth);
            let iv1 = xao_drop_setq_iv(head(tail(b)), has_setq, int_vars);
            let bc = vec![xao_bind_var_sym(b), head(tail(b)), ov, pcert, head(b)];
            xao_opt_bindings(tail(binds), laws, max_iters, node_cap, impure_fns, shadow, iv1, has_setq, epset, depth, cons(vec![head(b), ov], acc), cons(bc, bcerts), (if al_truthy(&(all_ok)) { ok } else { None }), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
        } else {
            xao_opt_bindings(tail(binds), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, cons(b, acc), cons(None, bcerts), all_ok, any_chg)
        }
    }
}

/// Optimize sequential let* binding RHSes while incrementally updating lexical shadow and type maps.
pub fn xao_opt_letstar_bindings(binds: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: Val, epset: Val, muts: Val, depth: i64, acc: Val, bcerts: Val, all_ok: Val, any_chg: Val) -> Val {
    if binds.is_none() {
        (reverse(acc), shadow, int_vars, vec![all_ok, any_chg, reverse(bcerts)])
    } else {
        let b = head(binds);
        if (pairp(b) && al_truthy(&(xao_list_len_eq_fast(b, 2)))) {
            let (ov, steps, ok, chg, pcert) = xao_optimize_expr_rec_d(head(tail(b)), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth);
            let nb = vec![head(b), ov];
            let vs = xao_bind_var_sym(nb);
            let sh1 = (if vs.is_none() { shadow } else { map_put(shadow, vs, true) });
            let iv0 = xao_drop_setq_iv(head(tail(b)), has_setq, int_vars);
            let iv1 = if muts.is_none() {
                xao_bind_update_intvars_ctx(nb, shadow, iv0, epset)
            } else {
                xao_intvars_del_mut_syms(muts, xao_bind_update_intvars_ctx(nb, shadow, iv0, epset))
            };
            let bc = vec![vs, head(tail(b)), ov, pcert, head(b)];
            xao_opt_letstar_bindings(tail(binds), laws, max_iters, node_cap, impure_fns, sh1, iv1, has_setq, epset, muts, depth, cons(nb, acc), cons(bc, bcerts), (if al_truthy(&(all_ok)) { ok } else { None }), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
        } else {
            xao_opt_letstar_bindings(tail(binds), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, muts, depth, cons(b, acc), cons(None, bcerts), all_ok, any_chg)
        }
    }
}

/// Symbols the compiler reads as a cond catch-all test (t, else, otherwise when not bound): a rewritten test must
/// never become one, since an unbound `else` is an error as an expression but a catch-all as a test.
pub fn xao_cond_marker_p(x: Val) -> bool {
    if symbolp(x) {
        {
            let s = string_downcase(x.to_string());
            ((s == "t") || ((s == "else") || (s == "otherwise")))
        }
    } else {
        None
    }
}

/// The match/recv-match guard marker (`:when`, compared case-insensitively like the compiler).
pub fn xao_when_kw_p(x: Val) -> bool {
    (symbolp(x) && (string_downcase(x.to_string()) == ":when"))
}

/// Guardless clause body after optimization: a first form rewritten into the `:when` marker would be re-read as a
/// guard, so the original first form (never `:when` in a valid guardless clause) is put back.
pub fn xao_guardless_body_fix(body: Val, obody: Val) -> Val {
    if (pairp(obody) &&
        al_truthy(&(xao_when_kw_p(head(obody)))) &&
        (!al_truthy(&(xao_when_kw_p(head(body)))))) {
        cons(head(body), tail(obody))
    } else {
        obody
    }
}

/// Optimize cond clause tests and bodies while preserving else/t markers and tracking setq mutations.
pub fn xao_opt_cond_clauses(clauses: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: Val, epset: Val, depth: i64, acc: Val, certs: Val, all_ok: Val, any_chg: Val) -> Val {
    if clauses.is_none() {
        (reverse(acc), all_ok, any_chg, vec![sym("opaque"), certs])
    } else {
        let cl = head(clauses);
        if (pairp(cl) && al_truthy(&(xao_proper_list_p(cl)))) {
            let iv1 = xao_drop_setq_iv_list(cl, has_setq, int_vars);
            if (pairp(tail(cl)) && (al_eq(head(cl), sym("else")) || al_eq(head(cl), true))) {
                let (obody, ok, chg, bcerts) = xao_opt_expr_list_d(tail(cl), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, None, None, true, None);
                xao_opt_cond_clauses(tail(clauses), laws, max_iters, node_cap, impure_fns, shadow, iv1, has_setq, epset, depth, cons(cons(head(cl), obody), acc), xao_append_fast(bcerts, certs), (if al_truthy(&(all_ok)) { ok } else { None }), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
            } else {
                let (ocl0, ok, chg0, ccerts) = xao_opt_expr_list_d(cl, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, None, None, true, None);
                let ocl = if ((!(head(ocl0) == head(cl))) && al_truthy(&(xao_cond_marker_p(head(ocl0))))) {
                    cons(head(cl), tail(ocl0))
                } else {
                    ocl0
                };
                let chg = (if al_truthy(&(chg0)) { (al_eq(ocl, ocl0) || (!(ocl == cl))) } else { None });
                let ccerts1 = (if al_eq(ocl, ocl0) { ccerts } else { cons(None, tail(ccerts)) });
                xao_opt_cond_clauses(tail(clauses), laws, max_iters, node_cap, impure_fns, shadow, iv1, has_setq, epset, depth, cons(ocl, acc), xao_append_fast(ccerts1, certs), (if al_truthy(&(all_ok)) { ok } else { None }), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
            }
        } else {
            xao_opt_cond_clauses(tail(clauses), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, cons(cl, acc), certs, all_ok, any_chg)
        }
    }
}

/// Optimize case branch bodies while keeping literal dispatch keys untouched.
pub fn xao_opt_case_clauses(clauses: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: Val, epset: Val, depth: i64, acc: Val, certs: Val, all_ok: Val, any_chg: Val) -> Val {
    if clauses.is_none() {
        (reverse(acc), all_ok, any_chg, vec![sym("opaque"), certs])
    } else {
        let cl = head(clauses);
        if (pairp(cl) && al_truthy(&(xao_proper_list_p(cl))) && pairp(tail(cl))) {
            let (obody, ok, chg, bcerts) = xao_opt_expr_list_d(tail(cl), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, None, None, true, None);
            xao_opt_case_clauses(tail(clauses), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, cons(cons(head(cl), obody), acc), xao_append_fast(bcerts, certs), (if al_truthy(&(all_ok)) { ok } else { None }), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
        } else {
            xao_opt_case_clauses(tail(clauses), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, cons(cl, acc), certs, all_ok, any_chg)
        }
    }
}

/// Optimize a pattern clause without leaking pattern bindings or guard mutations into adjacent clauses; `scrut` and
/// `scrut-k` supply the scrutinee expression and kind used to taint pattern binders against declared ADT/struct fields.
// local
fn xao_opt_pattern_clause(cl: Val, scrut: Val, laws: Val, max_iters: i64, node_cap: i64, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: bool, epset: Val, scrut_k: Val, depth: i64) -> Val {
    let (pat, has_g, guard, body, wkw) = xao_split_match_clause(cl);
    let (opat, ok0, chg_p, pcerts) = xao_t18_opt_pat_d(
    pat,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    shadow,
    int_vars,
    has_setq,
    epset,
    depth
);
    let iv_d = xao_drop_setq_iv_list(xao_t18_collect_pat_dflts(pat, None), has_setq, int_vars);
    let pvars = xao_collect_match_pat_vars(pat, None);
    let csh = xao_shadow_add_syms(pvars, shadow);
    let civ = xao_match_clause_iv(pat, scrut, scrut_k, shadow, iv_d, epset);
    if al_truthy(&(has_g)) {
        let (og, _gs, ok1, chg1, gpc) = xao_optimize_expr_rec_d(guard, laws, max_iters, node_cap, impure_fns, csh, civ, has_setq, epset, depth);
        let civ1 = xao_drop_setq_iv(guard, has_setq, civ);
        let (obody, ok2, chg2, bcerts) = xao_opt_expr_list_d(body, laws, max_iters, node_cap, impure_fns, csh, civ1, has_setq, epset, depth, None, None, true, None);
        (cons(opat, cons(wkw, cons(og, obody))), (if al_truthy(&(ok0)) { (if al_truthy(&(ok1)) { ok2 } else { None }) } else { None }), (if al_truthy(&(chg_p)) { chg_p } else { (if al_truthy(&(chg1)) { chg1 } else { chg2 }) }), xao_append_fast(pcerts, cons(gpc, bcerts)))
    } else {
        let (obody0, ok, chg0, bcerts) = xao_opt_expr_list_d(body, laws, max_iters, node_cap, impure_fns, csh, civ, has_setq, epset, depth, None, None, true, None);
        let obody = xao_guardless_body_fix(body, obody0);
        let chg_b = (if al_truthy(&(chg0)) { (al_eq(obody, obody0) || (!(obody == body))) } else { None });
        let bcerts1 = (if al_eq(obody, obody0) { bcerts } else { cons(None, tail(bcerts)) });
        (cons(opat, obody), (if al_truthy(&(ok0)) { ok } else { None }), (if al_truthy(&(chg_p)) { chg_p } else { chg_b }), xao_append_fast(pcerts, bcerts1))
    }
}

/// Optimize a receive timeout before its body so assignments in the timeout invalidate body type facts.
// local
fn xao_opt_timeout_clause(cl: Val, laws: Val, max_iters: i64, node_cap: i64, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: bool, epset: Val, depth: i64) -> Val {
    let a0 = head(cl);
    if pairp(tail(a0)) {
        let (oto, _ts, ok1, chg1, tpc) = xao_optimize_expr_rec_d(head(tail(a0)), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth);
        let iv1 = xao_drop_setq_iv(head(tail(a0)), has_setq, int_vars);
        let (obody, ok2, chg2, bcerts) = xao_opt_expr_list_d(tail(cl), laws, max_iters, node_cap, impure_fns, shadow, iv1, has_setq, epset, depth, None, None, true, None);
        (cons(cons(head(a0), cons(oto, tail(tail(a0)))), obody), (if al_truthy(&(ok1)) { ok2 } else { None }), (if al_truthy(&(chg1)) { chg1 } else { chg2 }), cons(tpc, bcerts))
    } else {
        let (obody, ok, chg, bcerts) = xao_opt_expr_list_d(tail(cl), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, None, None, true, None);
        (cons(a0, obody), ok, chg, bcerts)
    }
}

/// Traverse match and receive clauses in source order, keeping opaque certificate order and malformed clauses intact.
// local
fn xao_opt_pattern_clauses(clauses: Val, scrut: Val, laws: Val, max_iters: i64, node_cap: i64, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: bool, epset: Val, recv: bool, scrut_k: Val, depth: i64, acc: Val, certs: Val, all_ok: bool, any_chg: bool) -> Val {
    if clauses.is_none() {
        (reverse(acc), all_ok, any_chg, vec![sym("opaque"), certs])
    } else {
        let cl = head(clauses);
        let (out, ok, chg, local_certs) = (if (!(pairp(cl) && al_truthy(&(xao_proper_list_p(cl))))) { (cl, true, None, None) } else { (if (al_truthy(&(recv)) &&
    pairp(head(cl)) &&
    symbolp(head(head(cl))) &&
    (string_downcase(head(head(cl)).to_string()) == ":after")) { xao_opt_timeout_clause(cl, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth) } else { (if pairp(tail(cl)) { xao_opt_pattern_clause(cl, scrut, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, scrut_k, depth) } else { (cl, true, None, None) }) }) });
        xao_opt_pattern_clauses(tail(clauses), scrut, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, recv, scrut_k, depth, cons(out, acc), xao_append_fast(local_certs, certs), (if al_truthy(&(all_ok)) { ok } else { None }), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
    }
}

/// Match patterns inherit the caller's scrutinee expression and classification.
pub fn xao_opt_match_clauses(clauses: Val, scrut: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: Val, epset: Val, scrut_k: Val, depth: i64, acc: Val, certs: Val, all_ok: Val, any_chg: Val) -> Val {
    xao_opt_pattern_clauses(clauses, scrut, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, None, scrut_k, depth, acc, certs, all_ok, any_chg)
}

/// Actor messages may be any value including BigInts, and only receive allows an `:after` timeout clause.
pub fn xao_opt_recv_clauses(clauses: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: Val, epset: Val, depth: i64, acc: Val, certs: Val, all_ok: Val, any_chg: Val) -> Val {
    xao_opt_pattern_clauses(clauses, None, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, true, sym("num"), depth, acc, certs, all_ok, any_chg)
}

/// Single-pass classification of a regular call's subexpressions:
///   0 = no special/shadowed descendant AND no relevant law/const-fold op (skip completely!)
///   1 = no special/shadowed descendant, HAS relevant op (run e-graph directly)
///   2 = HAS special/shadowed descendant (optimize children bottom-up first)
pub fn xao_classify_expr_loop(stk: Val, rel_ops: Val, shadow: Val, has_rel: Val) -> Val {
    if stk.is_none() {
        if al_truthy(&(has_rel)) {
            1
        } else {
            0
        }
    } else {
        let cur = head(stk);
        let rem = tail(stk);
        if (!pairp(cur)) {
            xao_classify_expr_loop(rem, rel_ops, shadow, has_rel)
        } else {
            let hd = head(cur);
            if (!symbolp(hd)) {
                2
            } else if al_eq(hd, sym("quote")) {
                xao_classify_expr_loop(rem, rel_ops, shadow, has_rel)
            } else if (al_truthy(&(xao_special_opaque_head_p(hd))) || shadow.contains_key(hd)) {
                2
            } else if al_truthy(&(xao_proper_list_p(tail(cur)))) {
                xao_classify_expr_loop(xao_rev_append(tail(cur), rem), rel_ops, shadow, (if al_truthy(&(has_rel)) { has_rel } else { rel_ops.contains_key(hd) }))
            } else {
                2
            }
        }
    }
}

/// Depth-bounded bottom-up AST optimizer without root return-class exception.
pub fn xao_optimize_expr_rec_d(expr: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: Val, epset: Val, depth: i64) -> Val {
    xao_optimize_expr_rec_k_d(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, None, depth)
}

/// Bottom-up AST optimizer preserving special forms, lexical shadowing, setq invalidation, effect scope, and proof certs.
pub fn xao_optimize_expr_rec(expr: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: Val, epset: Val) -> Val {
    xao_optimize_expr_rec_k_d(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, None, 0)
}

/// xao-optimize-expr-rec where root-k (nil or a declared return class) applies the root exception to expr itself only;
/// every nested call goes through xao-optimize-expr-rec-d, so no subexpression can narrow.
pub fn xao_optimize_expr_rec_k(expr: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: Val, epset: Val, root_k: Val) -> Val {
    xao_optimize_expr_rec_k_d(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, root_k, 0)
}

/// Depth-bounded implementation of xao-optimize-expr-rec-k (leaves expressions past depth 256 verbatim without stack overflow).
pub fn xao_optimize_expr_rec_k_d(expr: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: Val, epset: Val, root_k: Val, depth: i64) -> Val {
    if ((depth >= 256) || (!pairp(expr)) || (!al_truthy(&(xao_proper_list_p(expr))))) {
        (expr, None, true, None, None)
    } else {
        let hd = head(expr);
        let nd = al_wrap((depth + 1));
        if (!symbolp(hd)) {
            let iv1 = xao_drop_setq_iv(hd, has_setq, int_vars);
            let (oargs, ok2, chg2, acerts) = xao_opt_expr_list_d(tail(expr), laws, max_iters, node_cap, impure_fns, shadow, iv1, has_setq, epset, nd, None, None, true, None);
            ((if al_truthy(&(chg2)) { cons(hd, oargs) } else { expr }), None, ok2, chg2, (if al_truthy(&(chg2)) { vec![sym("opaque"), cons(None, acerts)] } else { None }))
        } else if (al_eq(hd, sym("quote")) ||
            al_eq(hd, sym("quasiquote")) ||
            al_eq(hd, sym("unquote")) ||
            al_eq(hd, sym("unquote-splicing"))) {
            (expr, None, true, None, None)
        } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let"))) && (xao_proper_list_len(expr) >= 3)) {
            xao_opt_rec_let(hd, expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd)
        } else if al_eq(hd, sym("pack-dyn")) {
            xao_t18b_opt_pack_d(
                expr,
                laws,
                max_iters,
                node_cap,
                impure_fns,
                shadow,
                int_vars,
                has_setq,
                epset,
                nd
            )
        } else if al_eq(hd, sym("par-let")) {
            (expr, None, true, None, None)
        } else if (al_eq(hd, sym("future")) && al_truthy(&(xao_list_len_eq_fast(expr, 2)))) {
            let (obody, _fsteps, ok, chg, fpc) = xao_optimize_expr_rec_d(head(tail(expr)), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd);
            ((if al_truthy(&(chg)) { vec![sym("future"), obody] } else { expr }), None, ok, chg, (if al_truthy(&(chg)) { vec![sym("opaque"), vec![fpc]] } else { None }))
        } else if al_eq(hd, sym("future")) {
            (expr, None, true, None, None)
        } else if al_eq(hd, sym("->>")) {
            (expr, None, true, None, None)
        } else if (al_eq(hd, sym("let*")) && (xao_proper_list_len(expr) >= 3)) {
            xao_opt_rec_letstar(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd)
        } else if al_eq(hd, sym("lambda")) {
            xao_opt_rec_lambda(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd)
        } else if (al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) {
            if (!((xao_proper_list_len(expr) >= 4) &&
                al_truthy(&(xao_proper_list_p(head(tail(expr))))) &&
                al_truthy(&(xao_valid_typed_binders_with_p(head(tail(expr)), epset))))) {
                (expr, None, true, None, None)
            } else {
                let (orhs, rsteps, ok1, chg1, rpc) = xao_optimize_expr_rec_d(nth(2, expr), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd);
                let bsh = xao_shadow_add_params(head(tail(expr)), shadow);
                let iv0 = xao_drop_setq_iv(nth(2, expr), has_setq, int_vars);
                let biv = xao_bind_update_mv_intvars(head(tail(expr)), nth(2, expr), shadow, int_vars, iv0, epset);
                let (obody, ok2, chg2, bcerts) = xao_opt_expr_list_d(tail(tail(tail(expr))), laws, max_iters, node_cap, impure_fns, bsh, biv, has_setq, epset, nd, None, None, true, None);
                let anyc = (if al_truthy(&(chg1)) { chg1 } else { chg2 });
                ((if al_truthy(&(anyc)) { cons(hd, cons(head(tail(expr)), cons(orhs, obody))) } else { expr }), None, (if al_truthy(&(ok1)) { ok2 } else { None }), anyc, (if al_truthy(&(anyc)) { vec![sym("opaque"), cons(rpc, bcerts)] } else { None }))
            }
        } else if al_eq(hd, sym("cond")) {
            let (ocl, ok, chg, cpc) = xao_opt_cond_clauses(tail(expr), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd, None, None, true, None);
            ((if al_truthy(&(chg)) { cons(sym("cond"), ocl) } else { expr }), None, ok, chg, (if al_truthy(&(chg)) { cpc } else { None }))
        } else if (al_eq(hd, sym("case")) && (xao_proper_list_len(expr) >= 2)) {
            let (oscrut, ssteps, ok1, chg1, spc) = xao_optimize_expr_rec_d(head(tail(expr)), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd);
            let civ = xao_drop_setq_iv(head(tail(expr)), has_setq, int_vars);
            let (ocl, ok2, chg2, cpc) = xao_opt_case_clauses(tail(tail(expr)), laws, max_iters, node_cap, impure_fns, shadow, civ, has_setq, epset, nd, None, None, true, None);
            let anyc = (if al_truthy(&(chg1)) { chg1 } else { chg2 });
            ((if al_truthy(&(anyc)) { cons(sym("case"), cons(oscrut, ocl)) } else { expr }), None, (if al_truthy(&(ok1)) { ok2 } else { None }), anyc, (if al_truthy(&(anyc)) { vec![sym("opaque"), vec![spc, cpc]] } else { None }))
        } else if (al_eq(hd, sym("match")) && (xao_proper_list_len(expr) >= 2)) {
            let (oscrut, ssteps, ok1, chg1, spc) = xao_optimize_expr_rec_d(head(tail(expr)), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd);
            let scrut_k = xao_scrutinee_pvar_kind_ctx(
                head(tail(expr)),
                xao_expr_may_be_non_int_ctx_p(head(tail(expr)), shadow, int_vars, epset),
                shadow,
                int_vars,
                epset
            );
            let iv0 = xao_drop_setq_iv(head(tail(expr)), has_setq, int_vars);
            let (ocl, ok2, chg2, cpc) = xao_opt_match_clauses(tail(tail(expr)), head(tail(expr)), laws, max_iters, node_cap, impure_fns, shadow, iv0, has_setq, epset, scrut_k, nd, None, None, true, None);
            let anyc = (if al_truthy(&(chg1)) { chg1 } else { chg2 });
            ((if al_truthy(&(anyc)) { cons(sym("match"), cons(oscrut, ocl)) } else { expr }), None, (if al_truthy(&(ok1)) { ok2 } else { None }), anyc, (if al_truthy(&(anyc)) { vec![sym("opaque"), vec![spc, cpc]] } else { None }))
        } else if (al_eq(hd, sym("recv-match")) && (xao_proper_list_len(expr) >= 1)) {
            let (ocl, ok, chg, cpc) = xao_opt_recv_clauses(tail(expr), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd, None, None, true, None);
            ((if al_truthy(&(chg)) { cons(sym("recv-match"), ocl) } else { expr }), None, ok, chg, (if al_truthy(&(chg)) { cpc } else { None }))
        } else if (al_eq(hd, sym("if-some")) || al_eq(hd, sym("when-some"))) {
            xao_t18_opt_some(
                hd,
                expr,
                laws,
                max_iters,
                node_cap,
                impure_fns,
                shadow,
                int_vars,
                has_setq,
                epset,
                nd
            )
        } else if (al_eq(hd, sym("if-match")) || al_eq(hd, sym("when-match"))) {
            xao_t18_opt_ifmatch(
                hd,
                expr,
                laws,
                max_iters,
                node_cap,
                impure_fns,
                shadow,
                int_vars,
                has_setq,
                epset,
                nd
            )
        } else if (al_eq(hd, sym("module")) || al_eq(hd, sym("import"))) {
            (expr, None, true, None, None)
        } else if al_eq(hd, sym("while")) {
            let iv_w = xao_drop_setq_iv_list(tail(expr), has_setq, int_vars);
            let (oargs, ok, chg, certs) = xao_opt_expr_list_d(tail(expr), laws, max_iters, node_cap, impure_fns, shadow, iv_w, has_setq, epset, nd, None, None, true, None);
            ((if al_truthy(&(chg)) { cons(sym("while"), oargs) } else { expr }), None, ok, chg, (if al_truthy(&(chg)) { vec![sym("opaque"), certs] } else { None }))
        } else if (al_eq(hd, sym("progn")) ||
            al_eq(hd, sym("with-arena")) ||
            al_eq(hd, sym("catch-return")) ||
            al_eq(hd, sym("return-val"))) {
            let (oargs, ok, chg, certs) = xao_opt_expr_list_d(tail(expr), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd, None, None, true, None);
            ((if al_truthy(&(chg)) { cons(hd, oargs) } else { expr }), None, ok, chg, (if al_truthy(&(chg)) { vec![sym("opaque"), certs] } else { None }))
        } else if (al_eq(hd, sym("setq")) && al_truthy(&(xao_list_len_eq_fast(expr, 3)))) {
            let (ov, vsteps, ok, chg, vpc) = xao_optimize_expr_rec_d(nth(2, expr), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd);
            ((if al_truthy(&(chg)) { vec![sym("setq"), head(tail(expr)), ov] } else { expr }), None, ok, chg, (if al_truthy(&(chg)) { vec![sym("opaque"), vec![vpc]] } else { None }))
        } else if al_eq(hd, sym("defvar")) {
            (expr, None, true, None, None)
        } else if shadow.contains_key(hd) {
            let (oargs0, ok, chg0, certs0) = xao_opt_expr_list_d(tail(expr), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, nd, None, None, true, None);
            let oargs = xao_keep_vec_tag(hd, tail(expr), oargs0);
            let chg = (if al_truthy(&(chg0)) { (!(oargs == tail(expr))) } else { None });
            let certs = (if al_eq(oargs, oargs0) { certs0 } else { cons(None, tail(certs0)) });
            ((if al_truthy(&(chg)) { cons(hd, oargs) } else { expr }), None, ok, chg, (if al_truthy(&(chg)) { vec![sym("opaque"), certs] } else { None }))
        } else {
            xao_opt_rec_app(hd, expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, root_k, nd)
        }
    }
}

/// xao-optimize-expr-rec-k-d arm for let/par-let: optimizes the bindings and then the body under the parallel
/// binding envs, returning (values expr steps ok changed cert) with a let cert when the shape allows it.
pub fn xao_opt_rec_let(hd: Val, expr: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: Val, epset: Val, depth: i64) -> Val {
    if (!(al_truthy(&(xao_proper_list_p(head(tail(expr))))) &&
        al_truthy(&(xao_valid_let_binds_with_p(head(tail(expr)), None, epset))))) {
        (expr, None, true, None, None)
    } else {
        let muts = if al_truthy(&(has_setq)) {
            xao_collect_setq_vars_list(tail(tail(expr)), xao_binds_rhs_setq_syms(head(tail(expr)), None))
        } else {
            None
        };
        let iv0 = (if muts.is_none() { int_vars } else { xao_intvars_del_mut_syms(muts, int_vars) });
        let (obinds, ok1, chg1, bcerts) = xao_opt_bindings(head(tail(expr)), laws, max_iters, node_cap, impure_fns, shadow, iv0, has_setq, epset, depth, None, None, true, None);
        let (bsh, biv0) = xao_let_update_envs_ctx(obinds, shadow, iv0, shadow, iv0, epset);
        let biv = (if muts.is_none() { biv0 } else { xao_intvars_del_mut_syms(muts, biv0) });
        let (obody, ok2, chg2, body_certs) = xao_opt_expr_list_d(tail(tail(expr)), laws, max_iters, node_cap, impure_fns, bsh, biv, has_setq, epset, depth, None, None, true, None);
        let anyc = (if al_truthy(&(chg1)) { chg1 } else { chg2 });
        let pc = (if (!al_truthy(&(anyc))) { None } else { (if (al_eq(hd, sym("let")) &&
            al_truthy(&(xao_list_len_eq_fast(obody, 1))) &&
            al_truthy(&(xao_valid_let_binds_with_p(head(tail(expr)), None, epset)))) { vec![sym("let"), bcerts, head(body_certs)] } else { vec![sym("opaque"), xao_append_fast(xao_bcerts_pcerts(bcerts, None), body_certs)] }) });
        ((if al_truthy(&(anyc)) { cons(hd, cons(obinds, obody)) } else { expr }), None, (if al_truthy(&(ok1)) { ok2 } else { None }), anyc, pc)
    }
}

/// xao-optimize-expr-rec-k-d arm for let*: optimizes the bindings sequentially and the body under the final
/// envs, returning (values expr steps ok changed cert) with a let* cert when the shape allows it.
pub fn xao_opt_rec_letstar(expr: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: Val, epset: Val, depth: i64) -> Val {
    if (!(al_truthy(&(xao_proper_list_p(head(tail(expr))))) &&
        al_truthy(&(xao_valid_let_binds_with_p(head(tail(expr)), None, epset))))) {
        (expr, None, true, None, None)
    } else {
        let muts = if al_truthy(&(has_setq)) {
            xao_collect_setq_vars_list(tail(tail(expr)), xao_binds_rhs_setq_syms(head(tail(expr)), None))
        } else {
            None
        };
        let iv0 = (if muts.is_none() { int_vars } else { xao_intvars_del_mut_syms(muts, int_vars) });
        let (obinds, bsh, biv, binfo) = xao_opt_letstar_bindings(head(tail(expr)), laws, max_iters, node_cap, impure_fns, shadow, iv0, has_setq, epset, muts, depth, None, None, true, None);
        let ok1 = al_at(binfo, 0);
        let chg1 = al_at(binfo, 1);
        let bcerts = al_at(binfo, 2);
        let (obody, ok2, chg2, body_certs) = xao_opt_expr_list_d(tail(tail(expr)), laws, max_iters, node_cap, impure_fns, bsh, biv, has_setq, epset, depth, None, None, true, None);
        let anyc = (if al_truthy(&(chg1)) { chg1 } else { chg2 });
        let pc = (if (!al_truthy(&(anyc))) { None } else { (if (al_truthy(&(xao_list_len_eq_fast(obody, 1))) &&
            al_truthy(&(xao_valid_let_binds_with_p(head(tail(expr)), None, epset)))) { vec![sym("let*"), bcerts, head(body_certs)] } else { vec![sym("opaque"), xao_append_fast(xao_bcerts_pcerts(bcerts, None), body_certs)] }) });
        ((if al_truthy(&(anyc)) { cons(sym("let*"), cons(obinds, obody)) } else { expr }), None, (if al_truthy(&(ok1)) { ok2 } else { None }), anyc, pc)
    }
}

/// xao-optimize-expr-rec-k-d arm for lambda: optimizes the body under the param-shadowed envs and never lets a
/// rewritten first body form be re-read as a -> return annotation.
pub fn xao_opt_rec_lambda(expr: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: Val, epset: Val, depth: i64) -> Val {
    let (lok, params, rpre, body) = xao_split_lambda_parts_with(expr, epset);
    if lok.is_none() {
        (expr, None, true, None, None)
    } else {
        let psh = xao_shadow_add_params(params, shadow);
        let piv0 = xao_intvars_update_binder_params_al(params, int_vars, xao_tctx_caller_aliases(epset));
        let piv = xao_drop_setq_iv_list(body, has_setq, piv0);
        let (obody0, ok, chg0, certs0) = xao_opt_expr_list_d(body, laws, max_iters, node_cap, impure_fns, psh, piv, has_setq, epset, depth, None, None, true, None);
        let hijack = if al_truthy(&(chg0)) {
            (
                rpre.is_none() &&
                (
                    pairp(obody0) &&
                    (
                        symbolp(head(obody0)) &&
                        (
                            (string_downcase(head(obody0).to_string()) == "->") &&
                            (!(symbolp(head(body)) && (string_downcase(head(body).to_string()) == "->")))
                        )
                    )
                )
            )
        } else {
            None
        };
        let obody = (if al_truthy(&(hijack)) { cons(head(body), tail(obody0)) } else { obody0 });
        let chg = (if al_truthy(&(chg0)) { ((!al_truthy(&(hijack))) || (!(obody == body))) } else { None });
        let certs = if al_truthy(&(hijack)) {
            (if al_truthy(&(chg)) { cons(None, tail(certs0)) } else { None })
        } else {
            certs0
        };
        (if al_truthy(&(chg)) {
            cons(sym("lambda"), cons(params, xao_append_fast(rpre, obody)))
        } else {
            expr
        }, None, ok, chg, (if al_truthy(&(chg)) { vec![sym("opaque"), certs] } else { None }))
    }
}

/// True when list `xs` has strictly more than `lim` elements without computing its full length.
// local
fn xao_list_len_gt_p(xs: Val, lim: i64) -> bool {
    if (!pairp(xs)) {
        None
    } else if (lim <= 0) {
        true
    } else {
        xao_list_len_gt_p(tail(xs), al_wrap((lim - 1)))
    }
}

/// True when any directed rule in `drs` has a root pattern matching `arity` arguments.
// local
fn xao_dr_list_arity_p(drs: Vec<Vec<Val>>, arity: i64) -> bool {
    if drs.is_none() {
        None
    } else if al_truthy(&({
        let pat = al_at(head(drs), 2);
        if pairp(pat) {
            (if al_eq(head(pat), sym("papp")) { xao_list_len_eq(nth(2, pat), arity) } else { None })
        } else {
            None
        }
    })) {
        true
    } else {
        xao_dr_list_arity_p(tail(drs), arity)
    }
}

/// True when a call `(hd a1 ... aN)` can match any directed rule or root constant-fold pass at its own head.
// local
fn xao_root_can_match_p(hd: Val, arity: i64, law_idx: Val, root_k: Val) -> bool {
    al_or(
        if (arity == 2) {
            al_or(
                xao_const_fold_op_p(hd),
                || (
                    al_eq(root_k, sym("i64")) &&
                    (al_eq(hd, sym("+")) || (al_eq(hd, sym("-")) || al_eq(hd, sym("*"))))
                )
            )
        } else {
            None
        },
        || xao_dr_list_arity_p(al_map_get_or(al_at(law_idx, 1), hd, None), arity)
    )
}

/// xao-optimize-expr-rec-k-d arm for a regular call: classifies special descendants and relevant law ops, then
/// optimizes args and runs the e-graph on the rebuilt call (root-k applies to this root only).
pub fn xao_opt_rec_app(hd: Val, expr: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: Val, epset: Val, root_k: Val, depth: i64) -> Val {
    let law_idx = xao_ensure_law_index(laws);
    let lit_rules = al_at(law_idx, 2);
    let rel_ops = al_at(law_idx, 3);
    let cls = xao_classify_expr_loop(tail(expr), rel_ops, shadow, rel_ops.contains_key(hd));
    let wide_split = if (cls == 1) {
        if lit_rules.is_none() {
            if al_truthy(&(xao_list_len_gt_p(tail(expr), 8))) {
                (!(al_truthy(&(xao_root_can_match_p(hd, xao_proper_list_len(tail(expr)), law_idx, root_k)))))
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    if ((cls == 0) && lit_rules.is_none()) {
        (expr, None, true, None, None)
    } else if ((cls == 2) || al_truthy(&(wide_split))) {
        let (oargs0, ok1, chg10, arg_certs0) = xao_opt_expr_list_d(tail(expr), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, None, None, true, None);
        let oargs = xao_keep_vec_tag(hd, tail(expr), oargs0);
        let chg1 = (if al_truthy(&(chg10)) { (!(oargs == tail(expr))) } else { None });
        let arg_certs = (if al_eq(oargs, oargs0) { arg_certs0 } else { cons(None, tail(arg_certs0)) });
        let rebuilt = (if al_truthy(&(chg1)) { cons(hd, oargs) } else { expr });
        let iv_outer = xao_drop_setq_iv_list(oargs, has_setq, int_vars);
        if al_truthy(&(wide_split)) {
            (rebuilt, None, ok1, chg1, if al_truthy(&(chg1)) {
                vec![sym("app"), hd, tail(expr), oargs, arg_certs, None]
            } else {
                None
            })
        } else {
            let (opt2, steps2, ok2, chg2) = xao_egraph_optimize_single_k_ctx(rebuilt, law_idx, max_iters, node_cap, impure_fns, shadow, iv_outer, root_k, epset);
            let anyc = (if al_truthy(&(chg1)) { chg1 } else { chg2 });
            (opt2, steps2, (if al_truthy(&(ok1)) { ok2 } else { None }), anyc, if al_truthy(&(anyc)) {
                vec![sym("app"), hd, tail(expr), oargs, arg_certs, steps2]
            } else {
                None
            })
        }
    } else {
        let (opt1, steps1, ok1, chg1) = xao_egraph_optimize_single_k_ctx(expr, law_idx, max_iters, node_cap, impure_fns, shadow, int_vars, root_k, epset);
        (opt1, steps1, ok1, chg1, (if al_truthy(&(chg1)) { vec![sym("steps"), steps1] } else { None }))
    }
}

/// Public single-expression entry returning (values opt-expr steps verified-p)
pub fn xao_optimize_expr(expr: Val, laws: Val, max_iters: Val, node_cap: Val) -> Val {
    let law_idx = xao_ensure_law_index(laws);
    let has_setq = (!((xao_collect_setq_vars(expr, None)).is_none()));
    let (opt, steps, ok, chg, _pc) = xao_optimize_expr_rec(expr, law_idx, max_iters, node_cap, None, HashMap::new(), HashMap::new(), has_setq, None);
    (opt, steps, ok)
}

/// Insert both a symbol and its lowercased form into a linear top-level shadow map.
pub fn xao_put_sym_both(acc: XaoUniqShadowSet, s: Val) -> XaoUniqShadowSet {
    if (!symbolp(s)) {
        acc
    } else {
        let st = s.to_string();
        let low = string_downcase(st);
        map_put(map_put(acc, s, true), string_to_symbol(low), true)
    }
}

/// Insert a struct/ADT type name as a type-only shadow entry: it shadows the builtin op but names no runtime value,
/// so an existing value binding `t` (a def, defvar or variant of the same name) is never downgraded to `'type`.
pub fn xao_put_sym_type(acc: XaoUniqShadowSet, s: Val) -> XaoUniqShadowSet {
    if (!symbolp(s)) {
        acc
    } else {
        let low = string_to_symbol(string_downcase(s.to_string()));
        let sv = al_map_get_or(acc, s, None);
        let m1: XaoUniqShadowSet = (if al_eq(sv, true) { acc } else { map_put(acc, s, sym("type")) });
        let lv = al_map_get_or(m1, low, None);
        if al_eq(lv, true) {
            m1
        } else {
            map_put(m1, low, sym("type"))
        }
    }
}

/// Add auto-generated struct accessor (S-field) and updater (S-with-field) names to the top-level shadow map.
pub fn xao_shadow_struct_fields(sn: String, fields: Vec<Val>, acc: XaoUniqShadowSet) -> XaoUniqShadowSet {
    if fields.is_none() {
        acc
    } else {
        let fld = head(fields);
        let fsym = (if pairp(fld) { head(fld) } else { fld });
        if (!symbolp(fsym)) {
            xao_shadow_struct_fields(sn, tail(fields), acc)
        } else {
            let fstr = fsym.to_string();
            let m1: XaoUniqShadowSet = xao_put_sym_both(acc, string_to_symbol(concat(sn, "-", fstr)));
            let m2: XaoUniqShadowSet = xao_put_sym_both(m1, string_to_symbol(concat(sn, "-with-", fstr)));
            xao_shadow_struct_fields(sn, tail(fields), m2)
        }
    }
}

/// A one-field struct body `(S (a b))` is ambiguous when `b` is a bare symbol that names no recognized field type
/// and no type parameter: it reads either as one typed field `a : b` or as two untyped fields `a` and `b`. Returns
/// the second reading's extra field specs, whose generated names may not exist at runtime, or nil when the parse is
/// unambiguous.
// local
fn xao_struct_ambiguous_extra(r2: Val, tpset: XaoStrSet) -> Val {
    if (pairp(r2) && tail(r2).is_none() && pairp(head(r2)) && (!pairp(head(head(r2))))) {
        let f0 = head(r2);
        if (al_truthy(&(xao_list_len_eq(f0, 2))) &&
            al_truthy(&(xao_non_nil_sym_p(head(tail(f0))))) &&
            (!al_truthy(&(xao_known_field_type_p(head(tail(f0)))))) &&
            (!tpset.contains_key(string_downcase(head(tail(f0)).to_string())))) {
            tail(f0)
        } else {
            None
        }
    } else {
        None
    }
}

/// Register the accessor and updater names of an AMBIGUOUS struct field reading as shadow-only (`'type`) entries:
/// they still block a same-named builtin rewrite, but they never assert that the name is a defined total value, so
/// a reference to one is not treated as non-trapping and cannot be dropped by an `if-same` style rewrite.
// local
fn xao_shadow_struct_fields_uncertain(sn: String, fields: Vec<Val>, acc: XaoUniqShadowSet) -> XaoUniqShadowSet {
    if fields.is_none() {
        acc
    } else {
        let fld = head(fields);
        let fsym = (if pairp(fld) { head(fld) } else { fld });
        if (!symbolp(fsym)) {
            xao_shadow_struct_fields_uncertain(sn, tail(fields), acc)
        } else {
            let fstr = fsym.to_string();
            let m1: XaoUniqShadowSet = xao_put_sym_type(acc, string_to_symbol(concat(sn, "-", fstr)));
            let m2: XaoUniqShadowSet = xao_put_sym_type(m1, string_to_symbol(concat(sn, "-with-", fstr)));
            xao_shadow_struct_fields_uncertain(sn, tail(fields), m2)
        }
    }
}

/// Add auto-generated ADT variant field accessor (V-field) names to the top-level shadow map.
pub fn xao_shadow_data_var_fields(vn: String, fields: Vec<Val>, acc: XaoUniqShadowSet) -> XaoUniqShadowSet {
    if fields.is_none() {
        acc
    } else {
        let fld = head(fields);
        let fsym = (if pairp(fld) { head(fld) } else { fld });
        if (!symbolp(fsym)) {
            xao_shadow_data_var_fields(vn, tail(fields), acc)
        } else {
            xao_shadow_data_var_fields(vn, tail(fields), xao_put_sym_both(acc, string_to_symbol(concat(vn, "-", fsym.to_string()))))
        }
    }
}

/// Add ADT variant constructors, predicates (V-p), and field accessors to the top-level shadow map.
pub fn xao_shadow_data_variants(vs: Vec<Val>, acc: XaoUniqShadowSet) -> XaoUniqShadowSet {
    if vs.is_none() {
        acc
    } else {
        let v = head(vs);
        if symbolp(v) {
            let vstr = v.to_string();
            let m1: XaoUniqShadowSet = xao_put_sym_both(acc, v);
            let m2: XaoUniqShadowSet = xao_put_sym_both(m1, string_to_symbol(concat(vstr, "-p")));
            xao_shadow_data_variants(tail(vs), m2)
        } else if (pairp(v) && symbolp(head(v))) {
            let vstr = head(v).to_string();
            let m1: XaoUniqShadowSet = xao_put_sym_both(acc, head(v));
            let m2: XaoUniqShadowSet = xao_put_sym_both(m1, string_to_symbol(concat(vstr, "-p")));
            let m3: XaoUniqShadowSet = if al_truthy(&(xao_proper_list_p(tail(v)))) {
                xao_shadow_data_var_fields(vstr, tail(v), m2)
            } else {
                m2
            };
            xao_shadow_data_variants(tail(vs), m3)
        } else {
            xao_shadow_data_variants(tail(vs), acc)
        }
    }
}

/// Recognize built-in field type annotations to disambiguate single-field vs parenthesized struct definitions.
pub fn xao_known_field_type_p(x: Val) -> bool {
    al_or(
        xao_int_type_p(x),
        || al_or(
            xao_list_type_p(x),
            || al_or(
                xao_sym_bang_p(x),
                || al_or(
                    if symbolp(x) {
                        {
                            let s = string_downcase(x.to_string());
                            (
                                (s == "f64") ||
                                (
                                    (s == "float") ||
                                    (
                                        (s == "bool") ||
                                        (
                                            (s == "boolean") ||
                                            (
                                                (s == "num") ||
                                                (
                                                    (s == "number") ||
                                                    (
                                                        (s == "str") ||
                                                        (
                                                            (s == "string") ||
                                                            (
                                                                (s == "sym") ||
                                                                (
                                                                    (s == "symbol") ||
                                                                    (
                                                                        (s == "any") ||
                                                                        (
                                                                            (s == "val") ||
                                                                            (
                                                                                (s == "map") ||
                                                                                (
                                                                                    (s == "vec") ||
                                                                                    (
                                                                                        (s == "vector") ||
                                                                                        (
                                                                                            (s == "pvec") ||
                                                                                            (
                                                                                                (s == "i64-vec") ||
                                                                                                (
                                                                                                    (s == "f64-vec") ||
                                                                                                    (
                                                                                                        (s == "f32-vec") ||
                                                                                                        (
                                                                                                            (s == "i32-vec") ||
                                                                                                            (
                                                                                                                (s == "u8-vec") ||
                                                                                                                (
                                                                                                                    (s == "pid") ||
                                                                                                                    ((s == "slice") || ((s == "pair") || ((s == "future") || ((s == "fn") || (s == "function")))))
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
                                    )
                                )
                            )
                        }
                    } else {
                        None
                    },
                    || if pairp(x) {
                        if (!al_truthy(&(xao_fl_form_p(x)))) {
                            if al_truthy(&(xao_proper_list_p(x))) {
                                (symbolp(head(x)) && (!head(x).is_none()))
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                )
            )
        )
    )
}

/// Collect generic struct and function type parameter names into a lowercase set for field-list disambiguation and
/// typing; a constrained `(tyvar TraitName)` binder registers its tyvar, so it types exactly like a plain type param.
pub fn xao_tparams_set(tps: Vec<Val>, acc: XaoUniqStrSet) -> XaoUniqStrSet {
    if tps.is_none() {
        acc
    } else if symbolp(head(tps)) {
        xao_tparams_set(tail(tps), map_put(acc, string_downcase(head(tps).to_string()), true))
    } else if (pairp(head(tps)) && al_truthy(&(xao_non_nil_sym_p(head(head(tps)))))) {
        xao_tparams_set(tail(tps), map_put(acc, string_downcase(head(head(tps)).to_string()), true))
    } else {
        xao_tparams_set(tail(tps), acc)
    }
}

/// Collect function effect parameter names (!e) into a lowercase string set for cap and fn-effect validation.
pub fn xao_eparams_set(eps: Vec<Val>, acc: XaoUniqStrSet) -> XaoUniqStrSet {
    xao_tparams_set(eps, acc)
}

/// Extract the field specification list from either flat or parenthesized struct/defstruct syntax.
pub fn xao_extract_struct_fields_with(r2: Val, tpset: XaoStrSet) -> Val {
    if r2.is_none() {
        None
    } else if (tail(r2).is_none() && pairp(head(r2))) {
        let f0 = head(r2);
        if pairp(head(f0)) {
            f0
        } else if (al_truthy(&(xao_list_len_eq(f0, 2))) &&
            (al_truthy(&(xao_known_field_type_p(head(tail(f0))))) ||
                (symbolp(head(tail(f0))) && tpset.contains_key(string_downcase(head(tail(f0)).to_string()))))) {
            r2
        } else {
            f0
        }
    } else {
        r2
    }
}

/// Extract struct field specifications with an empty generic type-parameter set.
pub fn xao_extract_struct_fields(r2: Val) -> Val {
    xao_extract_struct_fields_with(r2, HashMap::new())
}

/// Recognize the Traits v2 `:super` header option keyword, whose following element lists supertraits rather than a
/// method spec, so neither contributes a dispatchable method name.
pub fn xao_trait_super_kw_p(x: Val) -> bool {
    if al_truthy(&(xao_non_nil_sym_p(x))) {
        (string_downcase(x.to_string()) == ":super")
    } else {
        None
    }
}

/// Fail-closed taint kind a declared type in a result position (a return type or a field type) forces on every call
/// site that reads it: `'ret-exact-int` for `int`/`integer` and `'ret-num` for `num`/`number`, else nil. A refined
/// type such as `(int (> result 0))` is classified by its base.
pub fn xao_decl_result_taint_kind(ty: Val) -> Val {
    let base = if (pairp(ty) && al_truthy(&(xao_proper_list_p(ty))) && pairp(tail(ty))) {
        head(ty)
    } else {
        ty
    };
    if al_truthy(&(xao_exact_int_type_p(base))) {
        sym("ret-exact-int")
    } else if al_truthy(&(xao_num_type_p(base))) {
        sym("ret-num")
    } else {
        None
    }
}

/// Alias-aware result taint: a declared `(type ...)` alias of `int` or `num`, plain, refined or generic, taints the
/// result exactly like the builtin spelling, so a call or field read through an alias can never reach a fixnum-only
/// or trusted custom rewrite as an untyped value.
pub fn xao_decl_result_taint_kind_al(ty: Val, aliases: Val) -> Val {
    let k = xao_decl_result_taint_kind(ty);
    if (!k.is_none()) {
        k
    } else {
        let rk = xao_declared_type_kind_al(ty, aliases);
        if al_eq(rk, sym("exact-int")) {
            sym("ret-exact-int")
        } else if al_eq(rk, sym("num")) {
            sym("ret-num")
        } else {
            None
        }
    }
}

/// Record a taint kind under both the exact and the lowercased spelling of a name, matching how shadow entries are
/// keyed, so a call site spelled either way is covered.
// local
fn xao_taints_put_sym(acc: XaoSymAnyMap, s: Val, k: Val) -> XaoSymAnyMap {
    if ((!symbolp(s)) || k.is_none()) {
        acc
    } else {
        map_put(map_put(acc, s, k), string_to_symbol(string_downcase(s.to_string())), k)
    }
}

/// Declared return type of a def form's tail, or nil: `->` is always the first prefix element (xao-prefix-ret-type).
// local
fn xao_defun_decl_ret_type(f: Val) -> Val {
    let rest = tail(tail(tail(f)));
    if (pairp(rest) &&
        symbolp(head(rest)) &&
        (!head(rest).is_none()) &&
        (string_downcase(head(rest).to_string()) == "->") &&
        pairp(tail(rest))) {
        head(tail(rest))
    } else {
        None
    }
}

/// Lowercased names of a type header's type parameters.
// local
fn xao_hdr_tparam_names(hdr: Val) -> Vec<String> {
    xao_tparam_names_loop(xao_type_hdr_tparams(hdr), None)
}

/// Lowercases each type parameter name, reading a constrained `(tyvar Trait)` binder as its tyvar.
// local
fn xao_tparam_names_loop(tps: Vec<Val>, acc: Vec<String>) -> Vec<String> {
    if (!pairp(tps)) {
        acc
    } else {
        let tp = (if pairp(head(tps)) { head(head(tps)) } else { head(tps) });
        xao_tparam_names_loop(tail(tps), (if symbolp(tp) { cons(string_downcase(tp.to_string()), acc) } else { acc }))
    }
}

/// Result taint of one field read: an exact `int` for a raw all-`i64` struct slot, a fail-closed `num` for a field
/// typed by a declaration type parameter (its instantiation is unknown at the call site), else the declared type's.
// local
fn xao_field_read_taint(fty: Val, tps: Vec<String>, raw: bool, aliases: Val) -> Val {
    if al_truthy(&(raw)) {
        sym("ret-exact-int")
    } else if (symbolp(fty) &&
        (!fty.is_none()) &&
        (!((member(string_downcase(fty.to_string()), tps)).is_none()))) {
        sym("ret-num")
    } else {
        xao_decl_result_taint_kind_al(fty, aliases)
    }
}

/// Record the `int`/`num` taint of every generated field accessor `<prefix>-<field>` of a struct or ADT variant.
/// The `<prefix>-with-<field>` updater returns the aggregate, not the field, so it is never tainted.
// local
fn xao_taints_fields(pfx: String, fields: Vec<Val>, acc: XaoSymAnyMap, aliases: Val, tps: Vec<String>, raw: bool) -> XaoSymAnyMap {
    if fields.is_none() {
        acc
    } else {
        let fld = head(fields);
        if (!(pairp(fld) && symbolp(head(fld)) && pairp(tail(fld)))) {
            xao_taints_fields(pfx, tail(fields), acc, aliases, tps, raw)
        } else {
            xao_taints_fields(pfx, tail(fields), xao_taints_put_sym(acc, string_to_symbol(concat(pfx, "-", head(fld).to_string())), xao_field_read_taint(head(tail(fld)), tps, raw, aliases)), aliases, tps, raw)
        }
    }
}

/// Record the field taints of every variant of an ADT declaration.
// local
fn xao_taints_data_variants(vs: Vec<Val>, acc: XaoSymAnyMap, aliases: Val, tps: Vec<String>) -> XaoSymAnyMap {
    if vs.is_none() {
        acc
    } else {
        let v = head(vs);
        if (pairp(v) && symbolp(head(v)) && al_truthy(&(xao_proper_list_p(tail(v))))) {
            xao_taints_data_variants(tail(vs), xao_taints_fields(head(v).to_string(), tail(v), acc, aliases, tps, None), aliases, tps)
        } else {
            xao_taints_data_variants(tail(vs), acc, aliases, tps)
        }
    }
}

/// True for a struct the compiler stores with raw 64-bit `i64` slots (monomorphic, 1..6 fields, all `i64`).
// local
fn xao_raw_i64_struct_fields_p(tps: Vec<String>, fields: Vec<Val>, aliases: Val) -> bool {
    if tps.is_none() {
        if al_truthy(&(xao_proper_list_p(fields))) {
            if al_truthy(&(xao_list_all_pairs_p(fields))) {
                xao_raw_i64_ftys_p(xao_field_types_loop(fields, None), aliases)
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

/// True when every element is a `(name type)` field spec.
// local
fn xao_list_all_pairs_p(xs: Vec<Val>) -> bool {
    if xs.is_none() {
        true
    } else if (pairp(head(xs)) && pairp(tail(head(xs)))) {
        xao_list_all_pairs_p(tail(xs))
    } else {
        None
    }
}

/// Declared types of a `(name type)` field-spec list, in order.
// local
fn xao_field_types_loop(fs: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if fs.is_none() {
        reverse(acc)
    } else {
        xao_field_types_loop(tail(fs), cons(head(tail(head(fs))), acc))
    }
}

/// Record the return taint of one trait member: a Traits v2 `(def m ... -> R ...)` default or declaration, or a
/// bodyless Wave-T9C spec `(m (params) -> R ...)`.
// local
fn xao_taints_trait_member(m: Val, acc: XaoSymAnyMap, aliases: Val) -> XaoSymAnyMap {
    if (!(pairp(m) && al_truthy(&(xao_proper_list_p(m))) && pairp(tail(m)))) {
        acc
    } else if al_truthy(&(xao_defun_head_p(head(m)))) {
        if (xao_proper_list_len(m) >= 4) {
            xao_taints_put_sym(acc, xao_fn_hdr_name(head(tail(m))), xao_decl_result_taint_kind_al(xao_defun_decl_ret_type(m), aliases))
        } else {
            acc
        }
    } else if al_truthy(&(xao_non_nil_sym_p(head(m)))) {
        let rest = tail(tail(m));
        if (pairp(rest) &&
            symbolp(head(rest)) &&
            (!head(rest).is_none()) &&
            (string_downcase(head(rest).to_string()) == "->") &&
            pairp(tail(rest))) {
            xao_taints_put_sym(acc, head(m), xao_decl_result_taint_kind_al(head(tail(rest)), aliases))
        } else {
            acc
        }
    } else {
        acc
    }
}

/// Record the return taints of every member of a trait or impl block.
// local
fn xao_taints_members(ms: Vec<Val>, acc: XaoSymAnyMap, aliases: Val) -> XaoSymAnyMap {
    if ms.is_none() {
        acc
    } else {
        xao_taints_members(tail(ms), xao_taints_trait_member(head(ms), acc, aliases), aliases)
    }
}

/// Add the module-qualified `m/name` spelling of every name a module body declares as tainted.
// local
fn xao_taints_prefix_all(ks: Vec<Val>, sub: XaoSymAnyMap, mpfx: String, acc: XaoSymAnyMap) -> XaoSymAnyMap {
    if ks.is_none() {
        acc
    } else {
        let s = head(ks);
        xao_taints_prefix_all(tail(ks), sub, mpfx, xao_taints_put_sym(acc, string_to_symbol(concat(mpfx, "/", string_downcase(s.to_string()))), sub.get(s)))
    }
}

/// Index every declared `int`/`num` result position a call site can read: def, impl and trait method return types
/// and struct/ADT field accessors, module-qualified names included. The optimizer keeps no type for a call result,
/// so without this index an `int` field or an `int`-returning callee would reach a fixnum-only or trusted custom
/// rewrite as an untyped value; with it, every such operand fails closed exactly like an `int` parameter.
pub fn xao_collect_taint_decls_al(forms: Vec<Val>, acc: XaoSymAnyMap, aliases: Val) -> XaoSymAnyMap {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        if (!(pairp(f) && symbolp(head(f)) && pairp(tail(f)) && al_truthy(&(xao_proper_list_p(f))))) {
            xao_collect_taint_decls_al(tail(forms), acc, aliases)
        } else {
            let hd = head(f);
            if (al_truthy(&(xao_defun_head_p(hd))) &&
                (xao_proper_list_len(f) >= 4) &&
                al_truthy(&(xao_fn_hdr_valid_p(head(tail(f)))))) {
                xao_collect_taint_decls_al(tail(forms), xao_taints_put_sym(acc, xao_fn_hdr_name(head(tail(f))), xao_decl_result_taint_kind_al(xao_defun_decl_ret_type(f), aliases)), aliases)
            } else if (al_eq(hd, sym("struct")) || al_eq(hd, sym("defstruct"))) {
                let sn_sym = xao_type_hdr_name(head(tail(f)));
                if sn_sym.is_none() {
                    xao_collect_taint_decls_al(tail(forms), acc, aliases)
                } else {
                    let tpset = xao_tparams_set(xao_type_hdr_tparams(head(tail(f))), HashMap::new());
                    let tps = xao_hdr_tparam_names(head(tail(f)));
                    let fields = xao_extract_struct_fields_with(tail(tail(f)), tpset);
                    let raw = xao_raw_i64_struct_fields_p(tps, fields, aliases);
                    let acc1 = if (xao_struct_ambiguous_extra(tail(tail(f)), tpset)).is_none() {
                        acc
                    } else {
                        xao_taints_fields(sn_sym.to_string(), tail(tail(f)), acc, aliases, tps, raw)
                    };
                    xao_collect_taint_decls_al(tail(forms), xao_taints_fields(sn_sym.to_string(), fields, acc1, aliases, tps, raw), aliases)
                }
            } else if al_eq(hd, sym("newtype")) {
                xao_collect_taint_decls_al(tail(forms), xao_t21a_taint_newtype(f, acc, aliases), aliases)
            } else if al_eq(hd, sym("data")) {
                if al_truthy(&(xao_proper_list_p(tail(tail(f))))) {
                    xao_collect_taint_decls_al(tail(forms), xao_taints_data_variants(tail(tail(f)), acc, aliases, xao_hdr_tparam_names(head(tail(f)))), aliases)
                } else {
                    xao_collect_taint_decls_al(tail(forms), acc, aliases)
                }
            } else if (al_eq(hd, sym("module")) && symbolp(head(tail(f)))) {
                let mpfx = string_downcase(head(tail(f)).to_string());
                let mal = xao_taint_module_aliases(tail(tail(f)), aliases);
                let sub = xao_collect_taint_decls_al(tail(tail(f)), HashMap::new(), mal);
                xao_collect_taint_decls_al(tail(forms), xao_taints_prefix_all(map_keys(sub), sub, mpfx, acc), aliases)
            } else if al_truthy(&(xao_opt_trait_form_p(f))) {
                xao_collect_taint_decls_al(tail(forms), xao_taints_members(tail(tail(f)), acc, aliases), aliases)
            } else if al_truthy(&(xao_opt_impl_form_p(f))) {
                xao_collect_taint_decls_al(tail(forms), xao_taints_members(tail(tail(f)), acc, aliases), aliases)
            } else if al_truthy(&(xao_opt_param_impl_form_p(f))) {
                xao_collect_taint_decls_al(tail(forms), xao_taints_members(tail(tail(tail(f))), acc, aliases), aliases)
            } else {
                xao_collect_taint_decls_al(tail(forms), acc, aliases)
            }
        }
    }
}

/// A module body's own `(type ...)` declarations are in scope for its taints, so collect them over the enclosing
/// scope; a malformed declaration set falls back to the enclosing aliases rather than dropping the scope.
// local
fn xao_taint_module_aliases(body: Vec<Val>, aliases: Val) -> Val {
    let r = xao_collect_type_aliases_loop(body, (if aliases.is_none() { HashMap::new() } else { aliases }));
    if al_truthy(&(head(r))) {
        tail(r)
    } else {
        aliases
    }
}

/// Index declared `int`/`num` result positions with no alias scope.
pub fn xao_collect_taint_decls(forms: Vec<Val>, acc: XaoSymAnyMap) -> XaoSymAnyMap {
    xao_collect_taint_decls_al(forms, acc, None)
}

/// Index the declared `int`/`num` result positions of a module body under both their plain and module-qualified
/// spellings, so a call inside the module and a qualified call outside it fail closed alike.
pub fn xao_collect_module_taints_al(body: Vec<Val>, mpfx: String, acc: XaoSymAnyMap, aliases: Val) -> XaoSymAnyMap {
    let sub = xao_collect_taint_decls_al(body, HashMap::new(), aliases);
    xao_taints_prefix_all(map_keys(sub), sub, mpfx, xao_taints_merge(map_keys(sub), sub, acc))
}

/// Index a module body's declared result positions with no alias scope.
pub fn xao_collect_module_taints(body: Vec<Val>, mpfx: String, acc: XaoSymAnyMap) -> XaoSymAnyMap {
    xao_collect_module_taints_al(body, mpfx, acc, None)
}

/// Merge one taint map into another, keeping every entry of both.
pub fn xao_taints_merge(ks: Vec<Val>, src: XaoSymAnyMap, dst: XaoSymAnyMap) -> XaoSymAnyMap {
    if ks.is_none() {
        dst
    } else {
        xao_taints_merge(tail(ks), src, map_put(dst, head(ks), src.get(head(ks))))
    }
}

/// A trait method name is callable wherever the trait is in scope and dispatches to an impl, so it shadows any
/// same-named builtin for the whole file; bodyless member specs contribute their head symbol, Traits v2 `(def m ...)`
/// default methods contribute the declared method name, and a `:super` option with its supertrait list contributes none.
pub fn xao_shadow_trait_members(ms: Vec<Val>, acc: XaoUniqShadowSet) -> XaoUniqShadowSet {
    if ms.is_none() {
        acc
    } else {
        let m = head(ms);
        if al_truthy(&(xao_trait_super_kw_p(m))) {
            xao_shadow_trait_members((if pairp(tail(ms)) { tail(tail(ms)) } else { None }), acc)
        } else if (pairp(m) && al_truthy(&(xao_defun_head_p(head(m)))) && pairp(tail(m))) {
            let mn = xao_fn_hdr_name(head(tail(m)));
            xao_shadow_trait_members(tail(ms), (if al_truthy(&(xao_non_nil_sym_p(mn))) { xao_put_sym_both(acc, mn) } else { acc }))
        } else if (pairp(m) && al_truthy(&(xao_non_nil_sym_p(head(m))))) {
            xao_shadow_trait_members(tail(ms), xao_put_sym_both(acc, head(m)))
        } else {
            xao_shadow_trait_members(tail(ms), acc)
        }
    }
}

/// Collect all top-level definitions (defuns, defvars, structs, ADTs, traits, and module-qualified names) that shadow builtins.
pub fn xao_collect_top_shadow(forms: Vec<Val>, acc: XaoUniqShadowSet) -> XaoUniqShadowSet {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        if (!(pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
            xao_collect_top_shadow(tail(forms), acc)
        } else {
            let hd = head(f);
            if (al_truthy(&(xao_defun_head_p(hd))) && al_truthy(&(xao_fn_hdr_valid_p(head(tail(f)))))) {
                xao_collect_top_shadow(tail(forms), xao_put_sym_both(acc, xao_fn_hdr_name(head(tail(f)))))
            } else if (al_truthy(&(xao_defun_head_p(hd))) &&
                pairp(head(tail(f))) &&
                al_truthy(&(xao_non_nil_sym_p(head(head(tail(f))))))) {
                xao_collect_top_shadow(tail(forms), xao_put_sym_both(acc, head(head(tail(f)))))
            } else if (al_truthy(&(xao_defun_head_p(hd))) && al_truthy(&(xao_non_nil_sym_p(head(tail(f)))))) {
                xao_collect_top_shadow(tail(forms), xao_put_sym_both(acc, head(tail(f))))
            } else if (al_eq(hd, sym("defvar")) && symbolp(head(tail(f)))) {
                xao_collect_top_shadow(tail(forms), xao_put_sym_both(acc, head(tail(f))))
            } else if (al_eq(hd, sym("defstruct")) || al_eq(hd, sym("struct"))) {
                let sn_sym = xao_type_hdr_name(head(tail(f)));
                if sn_sym.is_none() {
                    xao_collect_top_shadow(tail(forms), acc)
                } else {
                    let sn = sn_sym.to_string();
                    let tpset = xao_tparams_set(xao_type_hdr_tparams(head(tail(f))), HashMap::new());
                    let fields = xao_extract_struct_fields_with(tail(tail(f)), tpset);
                    let extra = xao_struct_ambiguous_extra(tail(tail(f)), tpset);
                    let m1: XaoUniqShadowSet = xao_put_sym_type(acc, sn_sym);
                    let m2: XaoUniqShadowSet = xao_put_sym_both(m1, string_to_symbol(concat("make-", sn)));
                    let m3: XaoUniqShadowSet = xao_put_sym_both(m2, string_to_symbol(concat(sn, "-p")));
                    let m4: XaoUniqShadowSet = if extra.is_none() {
                        xao_shadow_struct_fields(sn, fields, m3)
                    } else {
                        xao_shadow_struct_fields_uncertain(sn, extra, xao_shadow_struct_fields(sn, vec![head(fields)], m3))
                    };
                    xao_collect_top_shadow(tail(forms), m4)
                }
            } else if al_eq(hd, sym("newtype")) {
                xao_collect_top_shadow(tail(forms), xao_t21a_shadow_newtype(f, acc))
            } else if al_eq(hd, sym("data")) {
                let tn_sym = xao_type_hdr_name(head(tail(f)));
                if tn_sym.is_none() {
                    xao_collect_top_shadow(tail(forms), acc)
                } else {
                    let tn = tn_sym.to_string();
                    let m1: XaoUniqShadowSet = xao_put_sym_type(acc, tn_sym);
                    let m2: XaoUniqShadowSet = xao_put_sym_both(m1, string_to_symbol(concat(tn, "-p")));
                    let m3: XaoUniqShadowSet = if al_truthy(&(xao_proper_list_p(tail(tail(f))))) {
                        xao_shadow_data_variants(tail(tail(f)), m2)
                    } else {
                        m2
                    };
                    xao_collect_top_shadow(tail(forms), m3)
                }
            } else if (al_eq(hd, sym("module")) && symbolp(head(tail(f)))) {
                let mpfx = string_downcase(head(tail(f)).to_string());
                let sub = xao_collect_top_shadow(tail(tail(f)), HashMap::new());
                let acc1: XaoUniqShadowSet = xao_shadow_prefix_all(map_keys(sub), sub, mpfx, acc);
                xao_collect_top_shadow(tail(forms), acc1)
            } else if al_truthy(&(xao_opt_trait_form_p(f))) {
                xao_collect_top_shadow(tail(forms), xao_shadow_trait_members(tail(tail(f)), xao_put_sym_type(xao_t18b_shadow_trait(f, acc), head(head(tail(f))))))
            } else if al_truthy(&(xao_opt_impl_form_p(f))) {
                xao_collect_top_shadow(tail(forms), xao_collect_top_shadow(tail(tail(f)), acc))
            } else if al_truthy(&(xao_opt_param_impl_form_p(f))) {
                xao_collect_top_shadow(tail(forms), xao_collect_top_shadow(tail(tail(tail(f))), acc))
            } else {
                xao_collect_top_shadow(tail(forms), acc)
            }
        }
    }
}

/// Add module-qualified (mod/sym) shadow-only entries for every symbol defined inside a module.
/// Marked `'type` (non-`t`) so unexported/unimported qualified names block builtin rewrites without becoming droppable total values.
pub fn xao_shadow_prefix_all(ks: Vec<Val>, sub: Val, mpfx: String, acc: XaoUniqShadowSet) -> XaoUniqShadowSet {
    if ks.is_none() {
        acc
    } else {
        let s = head(ks);
        let q = string_to_symbol(concat(mpfx, "/", string_downcase(s.to_string())));
        xao_shadow_prefix_all(tail(ks), sub, mpfx, map_put(acc, q, sym("type")))
    }
}

/// Insert shadow-only (`'type`) entries from `ks` into `dst` without downgrading existing proven value bindings (`t`).
pub fn xao_shadow_merge_op_only_loop(ks: Vec<Val>, dst: XaoShadowSet) -> XaoShadowSet {
    if ks.is_none() {
        dst
    } else {
        let k = head(ks);
        xao_shadow_merge_op_only_loop(tail(ks), (if al_eq(al_map_get_or(dst, k, None), true) { dst } else { map_put(dst, k, sym("type")) }))
    }
}

/// Merge operator-shadowing entries from `extra` into `base` without claiming imported/external symbols are droppable values.
pub fn xao_shadow_merge_op_only(base: XaoShadowSet, extra: XaoShadowSet) -> XaoShadowSet {
    xao_shadow_merge_op_only_loop(map_keys(extra), base)
}

/// Insert entries from `src` into `dst`, setting `t` for value bindings and `'type` for shadow-only entries without downgrading existing `t` bindings.
pub fn xao_shadow_merge_preserve_loop(ks: Vec<Val>, src: XaoShadowSet, dst: XaoShadowSet) -> XaoShadowSet {
    if ks.is_none() {
        dst
    } else {
        let k = head(ks);
        let v = src.get(k);
        let ndst = (if al_eq(v, true) { map_put(dst, k, true) } else { (if al_eq(al_map_get_or(dst, k, None), true) { dst } else { map_put(dst, k, sym("type")) }) });
        xao_shadow_merge_preserve_loop(tail(ks), src, ndst)
    }
}

/// Merge shadow entries from `extra` into `base`, preserving existing `t` value bindings while keeping shadow-only `'type` entries non-`t`.
pub fn xao_shadow_merge_preserve_val(base: XaoShadowSet, extra: XaoShadowSet) -> XaoShadowSet {
    xao_shadow_merge_preserve_loop(map_keys(extra), extra, base)
}

/// Copy all entries from one map into another over an explicit key list.
pub fn xao_shadow_merge_loop<K, V>(ks: Vec<K>, src: HashMap<K, V>, dst: HashMap<K, V>) -> HashMap<K, V> {
    if ks.is_none() {
        dst
    } else {
        xao_shadow_merge_loop(tail(ks), src, map_put(dst, head(ks), src.get(head(ks))))
    }
}

/// Merge two maps without mutating either input (entries in `b` override `a`).
pub fn xao_shadow_merge<K, V>(a: HashMap<K, V>, b: HashMap<K, V>) -> HashMap<K, V> {
    xao_shadow_merge_loop(map_keys(b), b, a)
}

/// Check whether a rewritten defun can emit a complete Lean 4 soundness theorem with step-replay verification under `piv`/`law-map`/`tctx`.
// local
fn xao_defun_certifiable_p_ctx(params: Val, allow_big: Val, orig_body: Val, opt_body: Val, body_certs: Val, chg: Val, ok: Val, psh: Val, piv: Val, law_map: Val, bmap: Val, tctx: Val) -> Val {
    if (chg.is_none() ||
        ok.is_none() ||
        (!(al_truthy(&(xao_list_len_eq(orig_body, 1))))) ||
        (!(al_truthy(&(xao_list_len_eq(opt_body, 1))))) ||
        (!(al_truthy(&(xao_list_len_eq(body_certs, 1)))))) {
        None
    } else {
        let (pok, _binders, vmap, _pmap) = xao_build_param_cert_envs(params, allow_big, HashMap::new(), None, HashMap::new(), HashMap::new());
        if pok.is_none() {
            None
        } else {
            let e_orig = head(orig_body);
            let e_opt = head(opt_body);
            let pc = head(body_certs);
            if (!(e_orig == e_opt)) {
                xao_cert_pcert_ok_p_ctx(e_orig, e_opt, pc, vmap, psh, piv, law_map, bmap, tctx)
            } else {
                None
            }
        }
    }
}

/// Check whether a rewritten defun can emit a complete Lean 4 soundness theorem
pub fn xao_defun_certifiable_p(params: Val, allow_big: Val, orig_body: Val, opt_body: Val, body_certs: Val, chg: Val, ok: Val, psh: Val, bmap: Val) -> Val {
    xao_defun_certifiable_p_ctx(params, allow_big, orig_body, opt_body, body_certs, chg, ok, psh, None, None, bmap, None)
}

/// Gather explicitly exported symbol names from (export ...) forms inside a module body.
pub fn xao_collect_mod_body_exps(body: Vec<Val>, exps: XaoShadowSet, has_exp: bool) -> (bool, XaoShadowSet) {
    if body.is_none() {
        cons(has_exp, exps)
    } else {
        let f = head(body);
        if (pairp(f) && al_eq(head(f), sym("export")) && al_truthy(&(xao_proper_list_p(f)))) {
            xao_collect_mod_body_exps(tail(body), xao_append_syms_to_map(tail(f), exps), true)
        } else {
            xao_collect_mod_body_exps(tail(body), exps, has_exp)
        }
    }
}

/// Shared-map variant inserting both a symbol and its lowercased spelling into a shadow/export map.
pub fn xao_put_sym_both_shared(acc: XaoShadowSet, s: Val) -> XaoShadowSet {
    if (!symbolp(s)) {
        acc
    } else {
        let st = s.to_string();
        let low = string_downcase(st);
        map_put(map_put(acc, s, true), string_to_symbol(low), true)
    }
}

/// Insert a list of symbol names (both exact and lowercased) into a shared shadow/export map.
pub fn xao_append_syms_to_map(xs: Vec<Val>, acc: XaoShadowSet) -> XaoShadowSet {
    if xs.is_none() {
        acc
    } else if symbolp(head(xs)) {
        xao_append_syms_to_map(tail(xs), xao_put_sym_both_shared(acc, head(xs)))
    } else {
        xao_append_syms_to_map(tail(xs), acc)
    }
}

/// Re-kind one explicit export/import name against the defining module's own shadow map, returning `t` only for
/// genuine defined value bindings and `'type` (shadow-only) for types or missing names.
pub fn xao_export_kind(s: Val, own: Val) -> Val {
    if (al_eq(al_map_get_or(own, s, None), true) ||
        al_eq(al_map_get_or(own, string_to_symbol(string_downcase(s.to_string())), None), true)) {
        true
    } else {
        sym("type")
    }
}

/// Carry each key of an explicit (export ...) map over at the kind the module body actually defines it with.
pub fn xao_rekind_exports_loop(ks: Vec<Val>, own: Val, acc: XaoUniqShadowSet) -> XaoUniqShadowSet {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        xao_rekind_exports_loop(tail(ks), own, map_put(acc, k, xao_export_kind(k, own)))
    }
}

/// Project an explicit module export map onto the module body's definition kinds: an exported struct/ADT type name
/// names no runtime value, so importers must not treat it as a bound value.
pub fn xao_rekind_exports(exps: Val, own: Val) -> XaoShadowSet {
    xao_rekind_exports_loop(map_keys(exps), own, HashMap::new())
}

/// Insert an (import ... :only (...)) name list into a shadow map, marking a symbol as a bound value (`t`) only
/// when the module explicitly exports it as a value; otherwise adding a shadow-only `'type` entry.
pub fn xao_append_only_syms(xs: Vec<Val>, emap: Val, acc: XaoShadowSet) -> XaoShadowSet {
    if xs.is_none() {
        acc
    } else if symbolp(head(xs)) {
        let s = head(xs);
        let low = string_to_symbol(string_downcase(s.to_string()));
        let is_val = ((!emap.is_none()) && al_eq(xao_export_kind(s, emap), true));
        let a1 = (if al_truthy(&(is_val)) { map_put(acc, s, true) } else { (if al_eq(al_map_get_or(acc, s, None), true) { acc } else { map_put(acc, s, sym("type")) }) });
        let a2 = (if al_truthy(&(is_val)) { map_put(a1, low, true) } else { (if al_eq(al_map_get_or(a1, low, None), true) { a1 } else { map_put(a1, low, sym("type")) }) });
        xao_append_only_syms(tail(xs), emap, a2)
    } else {
        xao_append_only_syms(tail(xs), emap, acc)
    }
}

/// Collect per-module exported symbol sets while keeping exportless modules shadow-only (`'type`).
pub fn xao_collect_mod_exports_with_imps(forms: Vec<Val>, acc: XaoModExports) -> XaoModExports {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        if (pairp(f) &&
            al_eq(head(f), sym("module")) &&
            (xao_proper_list_len(f) >= 2) &&
            symbolp(head(tail(f)))) {
            let mname = string_downcase(head(tail(f)).to_string());
            let er = xao_collect_mod_body_exps(tail(tail(f)), HashMap::new(), None);
            let emap = if al_truthy(&(head(er))) {
                xao_rekind_exports(tail(er), xao_collect_top_shadow(tail(tail(f)), HashMap::new()))
            } else {
                xao_shadow_merge_op_only(HashMap::new(), xao_apply_imports_in_body(tail(tail(f)), acc, xao_collect_top_shadow(tail(tail(f)), HashMap::new())))
            };
            xao_collect_mod_exports_with_imps(tail(forms), map_put(acc, mname, emap))
        } else {
            xao_collect_mod_exports_with_imps(tail(forms), acc)
        }
    }
}

/// Return true if `forms` contains a top-level `(module <mname> ...)` matching `mname` case-insensitively.
pub fn xao_has_top_module_p(forms: Vec<Val>, mname: String) -> bool {
    if forms.is_none() {
        None
    } else if (pairp(head(forms)) &&
        al_eq(head(head(forms)), sym("module")) &&
        (xao_proper_list_len(head(forms)) >= 2) &&
        symbolp(head(tail(head(forms)))) &&
        (string_downcase(head(tail(head(forms))).to_string()) == mname)) {
        true
    } else {
        xao_has_top_module_p(tail(forms), mname)
    }
}

/// Merge exported symbol tables from an externally imported module file (wrapped or bare) into `mod-exps`.
pub fn xao_collect_ext_mod_exports(ext_forms: Vec<Val>, mname: String, mod_exps: XaoModExports) -> XaoModExports {
    let me0 = xao_collect_mod_exports(ext_forms, mod_exps);
    let me1 = xao_collect_mod_exports_with_imps(ext_forms, me0);
    if al_truthy(&(xao_has_top_module_p(ext_forms, mname))) {
        me1
    } else {
        let er = xao_collect_mod_body_exps(ext_forms, HashMap::new(), None);
        let emap = if al_truthy(&(head(er))) {
            xao_rekind_exports(tail(er), xao_collect_top_shadow(ext_forms, HashMap::new()))
        } else {
            xao_shadow_merge_op_only(HashMap::new(), xao_apply_imports_in_body(ext_forms, me1, xao_collect_top_shadow(ext_forms, HashMap::new())))
        };
        map_put(me1, mname, emap)
    }
}

/// Map each in-file module name to its exported symbol table (keeping exportless modules shadow-only `'type`).
pub fn xao_collect_mod_exports(forms: Vec<Val>, acc: XaoModExports) -> XaoModExports {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        if (pairp(f) &&
            al_eq(head(f), sym("module")) &&
            (xao_proper_list_len(f) >= 2) &&
            symbolp(head(tail(f)))) {
            let mname = string_downcase(head(tail(f)).to_string());
            let er = xao_collect_mod_body_exps(tail(tail(f)), HashMap::new(), None);
            let own = xao_collect_top_shadow(tail(tail(f)), HashMap::new());
            let emap = if al_truthy(&(head(er))) {
                xao_rekind_exports(tail(er), own)
            } else {
                xao_shadow_merge_op_only(HashMap::new(), own)
            };
            xao_collect_mod_exports(tail(forms), map_put(acc, mname, emap))
        } else {
            xao_collect_mod_exports(tail(forms), acc)
        }
    }
}

/// Check whether a byte is a valid leading character of a module or alias segment (ASCII letter or underscore).
pub fn xao_mod_seg_start_p(c: i64) -> bool {
    (((c >= 65) && (c <= 90)) || (((c >= 97) && (c <= 122)) || (c == 95)))
}

/// Check whether a byte is valid inside a module or alias segment (alphanumeric, underscore, or hyphen).
pub fn xao_mod_seg_char_p(c: i64) -> bool {
    al_or(xao_mod_seg_start_p(c), || (((c >= 48) && (c <= 57)) || (c == 45)))
}

/// Tail-recursively validate remaining bytes of a single module alias segment.
pub fn xao_valid_mod_seg_loop(s: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else if al_truthy(&(xao_mod_seg_char_p(al_at(s, i)))) {
        xao_valid_mod_seg_loop(s, al_wrap((i + 1)), n)
    } else {
        None
    }
}

/// Validate a single module alias segment (1..64 bytes, leading letter/underscore, rest alphanumeric/_/-).
pub fn xao_valid_mod_seg_p(s: String) -> bool {
    let n = s.len();
    if (n >= 1) {
        if (n <= 64) {
            if al_truthy(&(xao_mod_seg_start_p(al_at(s, 0)))) {
                xao_valid_mod_seg_loop(s, 1, n)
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

/// Tail-recursively validate 1..8 dot-separated module segments with safe identifier characters.
pub fn xao_valid_mod_name_loop(s: String, i: i64, n: i64, seg_len: i64, seg_cnt: i64) -> bool {
    if (i >= n) {
        ((seg_len > 0) && (seg_cnt <= 8))
    } else {
        let c = al_at(s, i);
        if (c == 46) {
            if ((seg_len == 0) || (seg_cnt >= 8)) {
                None
            } else {
                xao_valid_mod_name_loop(s, al_wrap((i + 1)), n, 0, al_wrap((seg_cnt + 1)))
            }
        } else if (seg_len == 0) {
            if al_truthy(&(xao_mod_seg_start_p(c))) {
                xao_valid_mod_name_loop(s, al_wrap((i + 1)), n, 1, seg_cnt)
            } else {
                None
            }
        } else if al_truthy(&(xao_mod_seg_char_p(c))) {
            xao_valid_mod_name_loop(s, al_wrap((i + 1)), n, al_wrap((seg_len + 1)), seg_cnt)
        } else {
            None
        }
    }
}

/// Enforce Alien module name syntax (1..64 bytes, 1..8 dotted identifier segments), blocking path traversal.
pub fn xao_valid_mod_name_p(s: String) -> bool {
    let n = s.len();
    if (n >= 1) {
        (if (n <= 64) { xao_valid_mod_name_loop(s, 0, n, 0, 1) } else { None })
    } else {
        None
    }
}

/// Tail-recursively split a validated dotted module name on '.' into relative path segments.
pub fn xao_split_mod_segs_loop(s: String, i: i64, n: i64, start: i64, acc: XaoStrList) -> XaoStrList {
    if (i >= n) {
        reverse(cons((&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else if (al_at(s, i) == 46) {
        xao_split_mod_segs_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else {
        xao_split_mod_segs_loop(s, al_wrap((i + 1)), n, start, acc)
    }
}

/// Map a validated dotted module name like "sub.evil" to its relative file path "sub/evil.aln".
pub fn xao_mod_name_to_relpath(name: String) -> String {
    concat(xao_join(xao_split_mod_segs_loop(name, 0, name.len(), 0, None), "/"), ".aln")
}

/// Return true if every element of an :only symbol list is a symbol without a '/' separator.
pub fn xao_all_syms_no_slash_p(xs: Vec<Val>) -> bool {
    if xs.is_none() {
        true
    } else if (symbolp(head(xs)) && (!al_truthy(&(xao_str_has_slash(head(xs).to_string()))))) {
        xao_all_syms_no_slash_p(tail(xs))
    } else {
        None
    }
}

/// Strictly parse Alien (import mod [:as alias] [:only (...)]) options, returning #(ok-p alias has-only only-list).
pub fn xao_parse_import_opts_strict(opts: Vec<Val>, alias: Val, has_only: bool, only_list: Vec<Val>) -> Vec<Val> {
    if opts.is_none() {
        vec![true, alias, has_only, only_list]
    } else {
        let k = head(opts);
        if (!symbolp(k)) {
            vec![None, None, None, None]
        } else {
            let ks = string_downcase(k.to_string());
            if (ks == ":as") {
                if ((!alias.is_none()) || (!pairp(tail(opts))) || (!symbolp(head(tail(opts))))) {
                    vec![None, None, None, None]
                } else {
                    let al = string_downcase(head(tail(opts)).to_string());
                    if al_truthy(&(xao_valid_mod_seg_p(al))) {
                        xao_parse_import_opts_strict(tail(tail(opts)), al, has_only, only_list)
                    } else {
                        vec![None, None, None, None]
                    }
                }
            } else if (ks == ":only") {
                if (al_truthy(&(has_only)) ||
                    (!pairp(tail(opts))) ||
                    (!al_truthy(&(xao_proper_list_p(head(tail(opts)))))) ||
                    (!al_truthy(&(xao_all_syms_no_slash_p(head(tail(opts))))))) {
                    vec![None, None, None, None]
                } else {
                    xao_parse_import_opts_strict(tail(tail(opts)), alias, true, head(tail(opts)))
                }
            } else {
                vec![None, None, None, None]
            }
        }
    }
}

/// Extend the lexical shadow map with any unqualified names brought into scope by an (import ...) form.
pub fn xao_apply_import_shadow(imp_form: Val, mod_exps: XaoModExports, shadow: XaoShadowSet) -> XaoShadowSet {
    if (!(pairp(imp_form) &&
        al_eq(head(imp_form), sym("import")) &&
        pairp(tail(imp_form)) &&
        symbolp(head(tail(imp_form))))) {
        shadow
    } else {
        let mname = string_downcase(head(tail(imp_form)).to_string());
        let opts = if al_truthy(&(xao_proper_list_p(tail(tail(imp_form))))) {
            xao_parse_import_opts_strict(tail(tail(imp_form)), None, None, None)
        } else {
            vec![None, None, None, None]
        };
        let opts_ok = al_at(opts, 0);
        let alias = al_at(opts, 1);
        let has_only = al_at(opts, 2);
        let only_list = al_at(opts, 3);
        if opts_ok.is_none() {
            shadow
        } else if (!alias.is_none()) {
            shadow
        } else if al_truthy(&(has_only)) {
            xao_append_only_syms(only_list, mod_exps.get(mname), shadow)
        } else {
            let emap = mod_exps.get(mname);
            if emap.is_none() {
                shadow
            } else {
                xao_shadow_merge_preserve_val(shadow, emap)
            }
        }
    }
}

/// Apply all (import ...) forms inside a module body to build its effective shadow map.
pub fn xao_apply_imports_in_body(body: Vec<Val>, mod_exps: XaoModExports, shadow: XaoShadowSet) -> XaoShadowSet {
    if body.is_none() {
        shadow
    } else {
        let f = head(body);
        if (pairp(f) && al_eq(head(f), sym("import"))) {
            xao_apply_imports_in_body(tail(body), mod_exps, xao_apply_import_shadow(f, mod_exps, shadow))
        } else {
            xao_apply_imports_in_body(tail(body), mod_exps, shadow)
        }
    }
}

/// True when some used step names a law that is not a built-in (user-supplied, unchecked).
/// Verified counts carry custom-law defuns as 1000000 each; decoded in xao-optimize-program-cert-ex.
pub fn xao_any_custom_name_p(names: XaoStrList, bmap: XaoSymSet) -> bool {
    if names.is_none() {
        None
    } else if (!bmap.contains_key(string_to_symbol(head(names)))) {
        true
    } else {
        xao_any_custom_name_p(tail(names), bmap)
    }
}

/// Return true if any proof certificate in a function's body used a non-built-in custom law.
pub fn xao_certs_use_custom_p(certs: Vec<Val>, bmap: XaoSymSet) -> bool {
    let (lnames, _snames) = xao_pcert_list_collect_rules(certs, None, None);
    xao_any_custom_name_p(lnames, bmap)
}

/// Filter a shadow map to ONLY symbols that Lean cert validation/proof emission can ever consult
/// (the 34 ops in xao-cert-op-info plus list/let/let*/t/__xa_nil_sym and any builtin/law ops).
/// Avoids copying O(N_defuns) top-shadow entries inside every cert record across pmap-vec workers!
pub fn xao_cert_shadow_keys() -> Vec<Val> {
    vec![
        sym("+"),
        sym("-"),
        sym("*"),
        sym("fx+"),
        sym("fx-"),
        sym("fx*"),
        sym("fxand"),
        sym("fxor"),
        sym("fxxor"),
        sym("fxshl"),
        sym("fxshr"),
        sym("fx<"),
        sym("fx>"),
        sym("fx<="),
        sym("fx>="),
        sym("fx="),
        sym("<"),
        sym(">"),
        sym("<="),
        sym(">="),
        sym("="),
        sym("equal"),
        sym("not"),
        sym("null"),
        sym("pairp"),
        sym("numberp"),
        sym("car"),
        sym("cdr"),
        sym("reverse"),
        sym("cons"),
        sym("append"),
        sym("and"),
        sym("or"),
        sym("if"),
        sym("list"),
        sym("let"),
        sym("let*"),
        true,
        sym("__xa_nil_sym"),
        sym("/"),
        sym("mod"),
        sym("eq"),
        sym("stringp"),
        sym("symbolp"),
        sym("vecp"),
        sym("mapp"),
        sym("pidp"),
        sym("f64p"),
        sym("f32-vecp"),
        sym("f64-vecp"),
        sym("i32-vecp"),
        sym("u8-vecp"),
        sym("len"),
        sym("length"),
        sym("string-length"),
        sym("vec-len"),
        sym("map-len"),
        sym("char-code"),
        sym("vec"),
        sym("quote"),
        sym("lambda"),
        sym("progn")
    ]
}

/// Retain only keys from `ks` that appear in shadow map `sh` when building a minimal certificate shadow map,
/// carrying each key's kind (`t` value binding vs `'type`) across unchanged.
pub fn xao_narrow_cert_shadow_loop(ks: Vec<Val>, sh: XaoShadowSet, acc: XaoUniqShadowSet) -> XaoUniqShadowSet {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        if sh.contains_key(k) {
            xao_narrow_cert_shadow_loop(tail(ks), sh, map_put(acc, k, al_map_get_or(sh, k, true)))
        } else {
            xao_narrow_cert_shadow_loop(tail(ks), sh, acc)
        }
    }
}

/// Project a scope's shadow map onto the fixed set of certificate-relevant operator names so Lean proof certificates stay compact.
pub fn xao_narrow_cert_shadow(sh: Val) -> XaoShadowSet {
    if (sh.is_none() || (sh.len() == 0)) {
        HashMap::new()
    } else {
        xao_narrow_cert_shadow_loop(xao_cert_shadow_keys(), sh, HashMap::new())
    }
}

/// Check whether an already-split return base type names a user-defined struct, ADT, or type parameter.
// local
fn xao_user_struct_base_with_p(base: Val, _tpset: Val) -> bool {
    if (base.is_none() || al_truthy(&(xao_fl_form_p(base)))) {
        None
    } else if al_truthy(&(xao_sym_bang_p(base))) {
        None
    } else if symbolp(base) {
        (!al_truthy(&(xao_builtin_type_name_p(string_downcase(base.to_string())))))
    } else if (pairp(base) && symbolp(head(base))) {
        let hs = string_downcase(head(base).to_string());
        ((hs == "struct") || (!al_truthy(&(xao_builtin_type_ctor_p(hs)))))
    } else {
        None
    }
}

/// Check whether an already-split return base type names a user-defined struct, ADT, or type parameter.
pub fn xao_user_struct_base_p(base: Val) -> bool {
    xao_user_struct_base_with_p(base, None)
}

/// Pure per-defun optimizer with `(type ...)` alias map `aliases`, returning (values opt-form dcnt rcnt vcnt crecs-list).
pub fn xao_opt_one_defun_form_a(f: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, top_shadow: Val, require_lean_cert: Val, bmap: Val, aliases: Val) -> Val {
    let kw = nth(0, f);
    let fhdr = nth(1, f);
    let fname = xao_fn_hdr_name(fhdr);
    let tpset = xao_tparams_set(xao_fn_hdr_tparams(fhdr), HashMap::new());
    let epset = xao_eparams_set(xao_fn_hdr_eparams(fhdr), HashMap::new());
    let tctx = xao_make_tctx_full_ctors(epset, xao_env_al(aliases), tpset, xao_env_ctors(aliases));
    let params = nth(2, f);
    let rest = tail(tail(tail(f)));
    let (pok, _fps, _rp) = xao_parse_params_with(params, true, true, tpset, tctx);
    if pok.is_none() {
        (f, 1, 0, 0, None)
    } else {
        let (prefix, body) = xao_split_def_parts_with(rest, epset);
        let rawret = xao_prefix_ret_type(prefix);
        let rbase = if rawret.is_none() {
            None
        } else {
            head(xao_split_ret_refinement_with_ctx(rawret, tpset, tctx, top_shadow))
        };
        let rok = if al_truthy(&(if rawret.is_none() {
                true
            } else {
                if (!(al_truthy(&(xao_inline_refine_type_p(rawret, tpset, tctx))))) {
                    xao_type_expr_p_with_eff(rbase, tpset, tctx, true)
                } else {
                    None
                }
            })) {
            (!(al_truthy(&(xao_def_length_clash_p(params, rawret, tpset, xao_env_al(aliases))))))
        } else {
            None
        };
        if rok.is_none() {
            (f, 1, 0, 0, None)
        } else {
            let allow_big = xao_user_struct_base_with_p(rbase, tpset);
            let (psh, piv0) = xao_split_param_info_al(
    params,
    top_shadow,
    xao_env_taints(aliases),
    allow_big,
    xao_aliases_without_tpset(xao_env_al(aliases), tpset)
);
            let setq_vars = xao_collect_setq_vars_list(body, None);
            let has_setq = (!setq_vars.is_none());
            let piv = (if al_truthy(&(has_setq)) { xao_intvars_del_mut_syms(setq_vars, piv0) } else { piv0 });
            let lg = if ((!al_truthy(&(has_setq))) && al_truthy(&(xao_t15_litget_on_p(require_lean_cert, bmap)))) {
                xao_t15_litget_body(body, psh, piv, impure_fns)
            } else {
                cons(body, 0)
            };
            let lg_chg = if (tail(lg) > 0) {
                xao_litget_verify_list(body, head(lg), psh, piv, impure_fns)
            } else {
                None
            };
            let body1 = (if al_truthy(&(lg_chg)) { head(lg) } else { body });
            let (obody00, ok, chg00, body_certs0) = {
    let root_k = xao_def_root_class(fhdr, prefix, body1);
    if root_k.is_none() {
        xao_opt_expr_list(body1, laws, max_iters, node_cap, impure_fns, psh, piv, has_setq, tctx, None, None, true, None)
    } else {
        xao_opt_root_body(
            head(body1),
            laws,
            max_iters,
            node_cap,
            impure_fns,
            psh,
            piv,
            has_setq,
            tctx,
            root_k
        )
    }
};
            let chg0 = (if al_truthy(&(chg00)) { chg00 } else { lg_chg });
            let obody0 = (if al_truthy(&(chg00)) { obody00 } else { body1 });
            let obody = (if al_truthy(&(chg0)) { xao_def_body_keep_header(prefix, body, obody0) } else { obody0 });
            let chg = (if al_truthy(&(chg0)) { (al_eq(obody, obody0) || (!(obody == body))) } else { None });
            let body_certs = (if al_eq(obody, obody0) { body_certs0 } else { (if al_eq(obody, body) { None } else { cons(None, tail(body_certs0)) }) });
            let cert_psh = if (al_truthy(&(require_lean_cert)) && al_truthy(&(chg))) {
                xao_narrow_cert_shadow(psh)
            } else {
                None
            };
            let law_map = if (al_truthy(&(require_lean_cert)) && al_truthy(&(chg))) {
                al_at(xao_ensure_law_index(laws), 4)
            } else {
                None
            };
            let revert_p = if al_truthy(&(require_lean_cert)) {
                if al_truthy(&(chg)) {
                    (!(al_truthy(&(xao_defun_certifiable_p_ctx(params, allow_big, body, obody, body_certs, chg, ok, cert_psh, piv, law_map, bmap, tctx)))))
                } else {
                    None
                }
            } else {
                None
            };
            let use_obody = (if al_truthy(&(revert_p)) { body } else { obody });
            let use_certs = (if al_truthy(&(revert_p)) { None } else { body_certs });
            let use_chg = (if al_truthy(&(revert_p)) { None } else { chg });
            let use_ok = (if al_truthy(&(revert_p)) { true } else { ok });
            let nf = if (al_truthy(&(revert_p)) || chg.is_none()) {
                f
            } else {
                cons(kw, cons(fhdr, cons(params, xao_append_fast(prefix, use_obody))))
            };
            let nrcnt = (if al_truthy(&(use_chg)) { 1 } else { 0 });
            let custom_p = if al_truthy(&(use_chg)) {
                (if al_truthy(&(use_ok)) { xao_certs_use_custom_p(body_certs, bmap) } else { None })
            } else {
                None
            };
            let nvcnt = (if (!(al_truthy(&(use_chg)) && al_truthy(&(use_ok)))) { 0 } else { (if al_truthy(&(custom_p)) { 1000000 } else { 1 }) });
            let crecs = if (al_truthy(&(require_lean_cert)) && al_truthy(&(use_chg)) && al_truthy(&(use_ok))) {
                vec![vec![fname, params, allow_big, body, use_obody, use_certs, use_chg, use_ok, cert_psh, piv, tctx]]
            } else {
                None
            };
            (nf, 1, nrcnt, nvcnt, crecs)
        }
    }
}

/// Pure per-defun optimizer without pre-collected aliases.
pub fn xao_opt_one_defun_form(f: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, top_shadow: Val, require_lean_cert: Val, bmap: Val) -> Val {
    xao_opt_one_defun_form_a(f, laws, max_iters, node_cap, impure_fns, top_shadow, require_lean_cert, bmap, None)
}

/// Optimize the `def` members of an `(impl (Trait Type) ...)` block with the per-defun optimizer, keeping every
/// non-def member verbatim, and accumulate defun/rewrite/verified counts and Lean certificate records in source order.
pub fn xao_opt_impl_members_loop(ms: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, top_shadow: Val, require_lean_cert: Val, bmap: Val, aliases: Val, acc: Val, crecs: Val, dcnt: Val, rcnt: Val, vcnt: Val) -> Val {
    if ms.is_none() {
        (reverse(acc), vec![dcnt, rcnt, vcnt], reverse(crecs))
    } else {
        let m = head(ms);
        if al_truthy(&(xao_opt_defun_form_p(m))) {
            let (nm, dd, dr, dv, mcrecs) = xao_opt_one_defun_form_a(m, laws, max_iters, node_cap, impure_fns, top_shadow, require_lean_cert, bmap, aliases);
            xao_opt_impl_members_loop(tail(ms), laws, max_iters, node_cap, impure_fns, top_shadow, require_lean_cert, bmap, aliases, cons(nm, acc), (if mcrecs.is_none() { crecs } else { xao_rev_append(mcrecs, crecs) }), al_wrap((dcnt + dd)), al_wrap((rcnt + dr)), al_wrap((vcnt + dv)))
        } else {
            xao_opt_impl_members_loop(tail(ms), laws, max_iters, node_cap, impure_fns, top_shadow, require_lean_cert, bmap, aliases, cons(m, acc), crecs, dcnt, rcnt, vcnt)
        }
    }
}

/// Pure per-form optimizer with alias map `aliases`, returning (values opt-form dcnt rcnt vcnt crecs-list).
pub fn xao_opt_one_top_form_a(f: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, top_shadow: Val, mod_exps: Val, require_lean_cert: Val, bmap: Val, allow_par: Val, aliases: Val) -> Val {
    if al_truthy(&(xao_opt_module_form_p(f))) {
        let mar = xao_collect_and_validate_aliases_with(tail(tail(f)), xao_env_al(aliases), xao_env_mt(aliases));
        if (al_at(mar, 0)).is_none() {
            (f, xao_count_defuns(tail(tail(f)), 0), 0, 0, None)
        } else {
            let mod_shadow = xao_shadow_merge(top_shadow, xao_collect_top_shadow(tail(tail(f)), HashMap::new()));
            let (mobody, mcnts, mcrecs) = xao_opt_program_loop_ex_a(tail(tail(f)), laws, max_iters, node_cap, impure_fns, mod_shadow, mod_exps, require_lean_cert, bmap, allow_par, xao_pack_tdecls(
    al_at(mar, 1),
    al_at(mar, 2),
    xao_collect_module_taints_al(tail(tail(f)), string_downcase(head(tail(f)).to_string()), xao_env_taints(aliases), al_at(mar, 1))
));
            (cons(sym("module"), cons(head(tail(f)), mobody)), al_at(mcnts, 0), al_at(mcnts, 1), al_at(mcnts, 2), mcrecs)
        }
    } else if al_truthy(&(xao_t18b_preserve_impl_p(f, top_shadow))) {
        (f, xao_count_defuns(xao_impl_member_forms(f), 0), 0, 0, None)
    } else if al_truthy(&(xao_opt_impl_form_p(f))) {
        let impl_shadow = xao_shadow_merge(top_shadow, xao_collect_top_shadow(tail(tail(f)), HashMap::new()));
        let (ibody, icnts, icrecs) = xao_opt_impl_members_loop(tail(tail(f)), laws, max_iters, node_cap, impure_fns, impl_shadow, require_lean_cert, bmap, aliases, None, None, 0, 0, 0);
        (cons(sym("impl"), cons(head(tail(f)), ibody)), al_at(icnts, 0), al_at(icnts, 1), al_at(icnts, 2), icrecs)
    } else if al_truthy(&(xao_opt_param_impl_form_p(f))) {
        let pms = tail(tail(tail(f)));
        let pimpl_shadow = xao_shadow_merge(top_shadow, xao_collect_top_shadow(pms, HashMap::new()));
        let (pbody, pcnts, pcrecs) = xao_opt_impl_members_loop(pms, laws, max_iters, node_cap, impure_fns, pimpl_shadow, require_lean_cert, bmap, aliases, None, None, 0, 0, 0);
        (cons(sym("impl"), cons(head(tail(f)), cons(nth(2, f), pbody))), al_at(pcnts, 0), al_at(pcnts, 1), al_at(pcnts, 2), pcrecs)
    } else if al_truthy(&(xao_opt_defun_form_p(f))) {
        xao_opt_one_defun_form_a(f, laws, max_iters, node_cap, impure_fns, top_shadow, require_lean_cert, bmap, aliases)
    } else {
        (f, 0, 0, 0, None)
    }
}

/// Pure per-form optimizer returning (values opt-form dcnt rcnt vcnt crecs-list)
pub fn xao_opt_one_top_form(f: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, top_shadow: Val, mod_exps: Val, require_lean_cert: Val, bmap: Val, allow_par: Val) -> Val {
    xao_opt_one_top_form_a(f, laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, allow_par, None)
}

/// Packed single-form task wrapper returning (vec opt-form dcnt rcnt vcnt crecs-list)
pub fn xao_opt_one_form_task(f: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, top_shadow: Val, require_lean_cert: Val, bmap: Val) -> Val {
    let (nf, dd, dr, dv, fcrecs) = xao_opt_one_top_form_a(f, laws, max_iters, node_cap, impure_fns, top_shadow, HashMap::new(), require_lean_cert, bmap, None, None);
    vec![nf, dd, dr, dv, fcrecs]
}

/// Sequential program loop with alias map `aliases`, returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs).
pub fn xao_opt_program_seq_loop_m_a(forms: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, top_shadow: Val, mod_exps: Val, require_lean_cert: Val, bmap: Val, allow_par: Val, aliases: Val, acc: Val, crecs: Val, dcnt: Val, rcnt: Val, vcnt: Val) -> Val {
    if forms.is_none() {
        (reverse(acc), vec![dcnt, rcnt, vcnt], reverse(crecs))
    } else {
        let f = head(forms);
        if (pairp(f) && al_eq(head(f), sym("import"))) {
            let nshadow = xao_apply_import_shadow(f, mod_exps, top_shadow);
            xao_opt_program_seq_loop_m_a(tail(forms), laws, max_iters, node_cap, impure_fns, nshadow, mod_exps, require_lean_cert, bmap, allow_par, aliases, cons(f, acc), crecs, dcnt, rcnt, vcnt)
        } else {
            let (nf, dd, dr, dv, fcrecs) = xao_opt_one_top_form_a(f, laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, allow_par, aliases);
            xao_opt_program_seq_loop_m_a(tail(forms), laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, allow_par, aliases, cons(nf, acc), (if fcrecs.is_none() { crecs } else { xao_rev_append(fcrecs, crecs) }), al_wrap((dcnt + dd)), al_wrap((rcnt + dr)), al_wrap((vcnt + dv)))
        }
    }
}

/// Sequential program loop returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs)
pub fn xao_opt_program_seq_loop_m(forms: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, top_shadow: Val, mod_exps: Val, require_lean_cert: Val, bmap: Val, allow_par: Val, acc: Val, crecs: Val, dcnt: Val, rcnt: Val, vcnt: Val) -> Val {
    xao_opt_program_seq_loop_m_a(forms, laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, allow_par, None, acc, crecs, dcnt, rcnt, vcnt)
}

/// Sequential whole-program optimization driver collecting in-file module exports and type declarations first.
pub fn xao_opt_program_seq_loop(forms: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, top_shadow: Val, require_lean_cert: Val, bmap: Val, allow_par: Val, acc: Val, crecs: Val, dcnt: Val, rcnt: Val, vcnt: Val) -> Val {
    let ar = xao_collect_and_validate_aliases_with(forms, HashMap::new(), HashMap::new());
    if (al_at(ar, 0)).is_none() {
        (forms, vec![xao_count_defuns(forms, 0), 0, 0], None)
    } else {
        xao_opt_program_seq_loop_m_a(forms, xao_ensure_law_index(laws), max_iters, node_cap, impure_fns, top_shadow, xao_collect_mod_exports(forms, HashMap::new()), require_lean_cert, bmap, allow_par, xao_pack_tdecls(
            al_at(ar, 1),
            al_at(ar, 2),
            xao_collect_taint_decls_al(forms, HashMap::new(), al_at(ar, 1))
        ), acc, crecs, dcnt, rcnt, vcnt)
    }
}

/// Pre-tag each top-level form with its effective shadow map across sequential (import ...) forms
pub fn xao_pair_forms_with_shadow(forms: Val, shadow: Val, mod_exps: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        if (pairp(f) && al_eq(head(f), sym("import"))) {
            let nshadow = xao_apply_import_shadow(f, mod_exps, shadow);
            xao_pair_forms_with_shadow(tail(forms), nshadow, mod_exps, cons(cons(shadow, f), acc))
        } else {
            xao_pair_forms_with_shadow(tail(forms), shadow, mod_exps, cons(cons(shadow, f), acc))
        }
    }
}

/// Optimize a chunk of shadow-tagged top-level forms sequentially under `aliases` and accumulate counts and proof records.
pub fn xao_opt_pforms_seq_loop_a(pforms: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, mod_exps: Val, require_lean_cert: Val, bmap: Val, aliases: Val, acc: Val, crecs: Val, dcnt: Val, rcnt: Val, vcnt: Val) -> Val {
    if pforms.is_none() {
        (reverse(acc), vec![dcnt, rcnt, vcnt], reverse(crecs))
    } else {
        let pf = head(pforms);
        let fshadow = head(pf);
        let f = tail(pf);
        let (nf, dd, dr, dv, fcrecs) = xao_opt_one_top_form_a(f, laws, max_iters, node_cap, impure_fns, fshadow, mod_exps, require_lean_cert, bmap, None, aliases);
        xao_opt_pforms_seq_loop_a(tail(pforms), laws, max_iters, node_cap, impure_fns, mod_exps, require_lean_cert, bmap, aliases, cons(nf, acc), (if fcrecs.is_none() { crecs } else { xao_rev_append(fcrecs, crecs) }), al_wrap((dcnt + dd)), al_wrap((rcnt + dr)), al_wrap((vcnt + dv)))
    }
}

/// Worker entrypoint optimizing one AST-weighted chunk of top-level forms under `aliases` for pmap-vec parallel execution.
pub fn xao_opt_program_chunk_a(pforms: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, mod_exps: Val, require_lean_cert: Val, bmap: Val, aliases: Val) -> Val {
    let (oforms, cnts, crecs) = xao_opt_pforms_seq_loop_a(pforms, laws, max_iters, node_cap, impure_fns, mod_exps, require_lean_cert, bmap, aliases, None, None, 0, 0, 0);
    vec![oforms, cnts, crecs]
}

/// Worker entrypoint optimizing one AST-weighted chunk of top-level forms without pre-collected aliases.
pub fn xao_opt_program_chunk(pforms: Val, laws: Val, max_iters: Val, node_cap: Val, impure_fns: Val, mod_exps: Val, require_lean_cert: Val, bmap: Val) -> Val {
    xao_opt_program_chunk_a(pforms, laws, max_iters, node_cap, impure_fns, mod_exps, require_lean_cert, bmap, None)
}

/// AST-weighted 4-chunk deterministic splitter for balanced 4-core pmap-vec dispatch
/// Estimate optimization work weight for a top-level form using its AST size (defuns, modules and impls weighted, others 1).
pub fn xao_form_opt_weight(f: Val) -> i64 {
    if (pairp(f) &&
        (al_truthy(&(xao_defun_head_p(head(f)))) ||
            al_eq(head(f), sym("module")) ||
            al_eq(head(f), sym("impl")))) {
        al_wrap((xao_ast_size(f) + 1))
    } else {
        1
    }
}

/// Annotate each item with its integer optimization weight using a checked weight function and sum the total weight.
pub fn xao_weigh_items_loop<A>(items: Vec<A>, weight_fn: impl Fn(A) -> i64, tot: i64, acc: Vec<(i64, A)>) -> (i64, Vec<(i64, A)>) {
    if items.is_none() {
        (tot, reverse(acc))
    } else {
        let it = head(items);
        let w = weight_fn(it);
        xao_weigh_items_loop(tail(items), weight_fn, al_wrap((tot + w)), cons(cons(w, it), acc))
    }
}

/// Strip weight prefixes from a list of weighted items.
pub fn xao_unwrap_wforms_loop<A, B>(wforms: Vec<(A, B)>, acc: Vec<B>) -> Vec<B> {
    if wforms.is_none() {
        reverse(acc)
    } else {
        xao_unwrap_wforms_loop(tail(wforms), cons(tail(head(wforms)), acc))
    }
}

/// Greedily slice a prefix of weighted items closest to a target weight budget.
pub fn xao_take_weight_chunk<A>(wforms: Vec<(i64, A)>, target: i64, cur_w: i64, acc: Vec<A>) -> (Vec<A>, Vec<(i64, A)>, i64) {
    if wforms.is_none() {
        (reverse(acc), None, cur_w)
    } else {
        let item = head(wforms);
        let w = head(item);
        let f = tail(item);
        let nw = al_wrap((cur_w + w));
        if ((!acc.is_none()) && (nw > target) && (al_wrap((nw - target)) > al_wrap((target - cur_w)))) {
            (reverse(acc), wforms, cur_w)
        } else {
            xao_take_weight_chunk(tail(wforms), target, nw, cons(f, acc))
        }
    }
}

/// Partition items into 4 weight-balanced deterministic chunks using a checked weight function.
pub fn xao_split_4_chunks_by<A>(items: Vec<A>, weight_fn: impl Fn(A) -> i64) -> Vec<Vec<A>> {
    let (tot, wforms0) = xao_weigh_items_loop(items, weight_fn, 0, None);
    let t0 = al_div(tot, 4);
    let (ch0, rem1, w0) = xao_take_weight_chunk(wforms0, t0, 0, None);
    let remw1 = al_wrap((tot - w0));
    let t1 = al_div(remw1, 3);
    let (ch1, rem2, w1) = xao_take_weight_chunk(rem1, t1, 0, None);
    let remw2 = al_wrap((remw1 - w1));
    let t2 = al_div(remw2, 2);
    let (ch2, rem3, _w2) = xao_take_weight_chunk(rem2, t2, 0, None);
    let ch3 = xao_unwrap_wforms_loop(rem3, None);
    vec![ch0, ch1, ch2, ch3]
}

/// Partition shadow-tagged top-level forms into 4 AST-balanced deterministic chunks for 4-core pmap-vec optimization.
pub fn xao_split_4_chunks(pforms: Vec<(XaoShadowSet, Val)>) -> Vec<Val> {
    let result = xao_split_4_chunks_by(pforms, (|pf| {
        xao_form_opt_weight(tail(pf))
    }));
    debug_assert!(al_truthy(&(vec![pair(xao_shadow_set, any)])));
    result
}

/// Run a checked worker function across a vector of work chunks in parallel via pmap-vec.
pub fn xao_pmap_chunks<A, B>(worker: impl Fn(A) -> B, chunks: Vec<A>) -> Vec<B> {
    pmap_vec(worker, chunks)
}

/// Reassemble optimized forms, rewrite/verification counts, and Lean cert records from 4 parallel chunks in exact order.
pub fn xao_merge_chunk_results(res: Vec<Vec<Val>>) -> (Vec<Val>, Vec<Val>, Vec<Vec<Val>>) {
    let r0 = al_at(res, 0);
    let r1 = al_at(res, 1);
    let r2 = al_at(res, 2);
    let r3 = al_at(res, 3);
    let c0 = al_at(r0, 1);
    let c1 = al_at(r1, 1);
    let c2 = al_at(r2, 1);
    let c3 = al_at(r3, 1);
    let dcnt = al_wrap((al_wrap((al_at(c0, 0) + al_at(c1, 0))) + al_wrap((al_at(c2, 0) + al_at(c3, 0)))));
    let rcnt = al_wrap((al_wrap((al_at(c0, 1) + al_at(c1, 1))) + al_wrap((al_at(c2, 1) + al_at(c3, 1)))));
    let vcnt = al_wrap((al_wrap((al_at(c0, 2) + al_at(c1, 2))) + al_wrap((al_at(c2, 2) + al_at(c3, 2)))));
    let oforms = xao_append_fast(
        al_at(r0, 0),
        xao_append_fast(al_at(r1, 0), xao_append_fast(al_at(r2, 0), al_at(r3, 0)))
    );
    let crecs = xao_append_fast(
        al_at(r0, 2),
        xao_append_fast(al_at(r1, 2), xao_append_fast(al_at(r2, 2), al_at(r3, 2)))
    );
    (oforms, vec![dcnt, rcnt, vcnt], crecs)
}

/// Detect whether a program contains any top-level `import` form so parallel chunking knows whether per-form import shadowing must be precomputed.
pub fn xao_has_top_import_p(forms: Vec<Val>) -> bool {
    if forms.is_none() {
        None
    } else if (pairp(head(forms)) && al_eq(head(head(forms)), sym("import"))) {
        true
    } else {
        xao_has_top_import_p(tail(forms))
    }
}

/// Optimize one chunk of top-level forms sharing a uniform `top-shadow` map and `aliases`.
pub fn xao_opt_forms_chunk_uniform_a(forms: Vec<Val>, laws: Val, max_iters: i64, node_cap: i64, impure_fns: Val, top_shadow: XaoShadowSet, mod_exps: XaoModExports, require_lean_cert: bool, bmap: XaoSymSet, aliases: Val) -> Vec<Val> {
    let (oforms, cnts, crecs) = xao_opt_program_seq_loop_m_a(forms, laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, None, aliases, None, None, 0, 0, 0);
    vec![oforms, cnts, crecs]
}

/// Optimize one chunk of top-level forms sharing a uniform `top-shadow` map without pre-collected aliases.
pub fn xao_opt_forms_chunk_uniform(forms: Vec<Val>, laws: Val, max_iters: i64, node_cap: i64, impure_fns: Val, top_shadow: XaoShadowSet, mod_exps: XaoModExports, require_lean_cert: bool, bmap: XaoSymSet) -> Vec<Val> {
    xao_opt_forms_chunk_uniform_a(forms, laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, None)
}

/// Partition plain top-level forms into 4 weight-balanced chunks for parallel optimization via `pmap-vec`.
pub fn xao_split_4_chunks_plain(forms: Vec<Val>) -> Vec<Vec<Val>> {
    xao_split_4_chunks_by(forms, xao_form_opt_weight)
}

/// Whole-program optimizer with alias map `aliases`, returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs).
pub fn xao_opt_program_loop_ex_a(forms: Vec<Val>, laws: Val, max_iters: i64, node_cap: i64, impure_fns: Val, top_shadow: XaoShadowSet, mod_exps: XaoModExports, require_lean_cert: bool, bmap: XaoSymSet, allow_par: bool, aliases: Val) -> Val {
    if (allow_par.is_none() || (xao_proper_list_len(forms) < 8)) {
        xao_opt_program_seq_loop_m_a(forms, laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, allow_par, aliases, None, None, 0, 0, 0)
    } else if al_truthy(&(xao_has_top_import_p(forms))) {
        let __th_1 = None;
        let __th_2 = xao_pair_forms_with_shadow(forms, top_shadow, mod_exps, __th_1);
        let __th_3 = xao_split_4_chunks(__th_2);
        let __th_4 = xao_pmap_chunks((|ch| {
            xao_opt_program_chunk_a(ch, laws, max_iters, node_cap, impure_fns, mod_exps, require_lean_cert, bmap, aliases)
        }), __th_3);
        xao_merge_chunk_results(__th_4)
    } else {
        let __th_1 = forms;
        let __th_2 = xao_split_4_chunks_plain(__th_1);
        let __th_3 = xao_pmap_chunks((|ch| {
            xao_opt_forms_chunk_uniform_a(ch, laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, aliases)
        }), __th_2);
        xao_merge_chunk_results(__th_3)
    }
}

/// Whole-program optimizer without pre-collected aliases, returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs).
pub fn xao_opt_program_loop_ex(forms: Vec<Val>, laws: Val, max_iters: i64, node_cap: i64, impure_fns: Val, top_shadow: XaoShadowSet, mod_exps: XaoModExports, require_lean_cert: bool, bmap: XaoSymSet, allow_par: bool) -> Val {
    xao_opt_program_loop_ex_a(forms, laws, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, allow_par, None)
}

/// Top-level program optimization loop with module-export and type-declaration resolution and parallel dispatch enabled.
pub fn xao_opt_program_loop(forms: Vec<Val>, laws: Val, max_iters: i64, node_cap: i64, impure_fns: Val, top_shadow: XaoShadowSet, require_lean_cert: bool, bmap: XaoSymSet) -> Val {
    let ar = xao_collect_and_validate_aliases_with(forms, HashMap::new(), HashMap::new());
    if (al_at(ar, 0)).is_none() {
        (forms, vec![xao_count_defuns(forms, 0), 0, 0], None)
    } else {
        xao_opt_program_loop_ex_a(forms, laws, max_iters, node_cap, impure_fns, top_shadow, xao_collect_mod_exports(forms, HashMap::new()), require_lean_cert, bmap, true, xao_pack_tdecls(
            al_at(ar, 1),
            al_at(ar, 2),
            xao_collect_taint_decls_al(forms, HashMap::new(), al_at(ar, 1))
        ))
    }
}

/// Optimize a whole program under an initial `top-shadow`, `mod-exps`, and pre-resolved external `mod-tdecls` table.
/// Wave-T15: `litget` enables the literal-get law (callers pass nil under `--equiv-orig`; it never runs under
/// `require-lean-cert` either way).
// local
fn xao_optimize_program_cert_with_shadow_ex_t(forms: Vec<Val>, laws: Val, max_iters: i64, node_cap: i64, require_lean_cert: bool, top_shadow: XaoShadowSet, mod_exps: XaoModExports, mod_tdecls: Val) -> Val {
    xao_optimize_program_cert_with_shadow_ex_tl(forms, laws, max_iters, node_cap, require_lean_cert, top_shadow, mod_exps, mod_tdecls, (!al_truthy(&(require_lean_cert))))
}

/// Optimize a whole program under an initial `top-shadow`, `mod-exps`, external `mod-tdecls` and the literal-get switch.
pub fn xao_optimize_program_cert_with_shadow_ex_tl(forms: Vec<Val>, laws: Val, max_iters: i64, node_cap: i64, require_lean_cert: bool, top_shadow: XaoShadowSet, mod_exps: XaoModExports, mod_tdecls: Val, litget: bool) -> Val {
    let orig_nodes = xao_prog_ast_size(forms);
    let ar = xao_collect_and_validate_aliases_with(
        forms,
        HashMap::new(),
        (if mod_tdecls.is_none() { HashMap::new() } else { mod_tdecls })
    );
    if (al_at(ar, 0)).is_none() {
        (forms, vec![xao_count_defuns(forms, 0), 0, 0, orig_nodes, orig_nodes, 0], None)
    } else {
        let aliases = xao_pack_tdecls(
            al_at(ar, 1),
            al_at(ar, 2),
            xao_collect_taint_decls_al(forms, HashMap::new(), al_at(ar, 1))
        );
        let impure_fns = xao_find_impure_defuns_with(forms, aliases);
        let law_idx = xao_ensure_law_index(laws);
        let bmap0 = xao_builtin_law_names_map();
        let bmap = if (al_truthy(&(litget)) && (!al_truthy(&(require_lean_cert)))) {
            map_put(bmap0, xao_t15_litget_flag(), true)
        } else {
            bmap0
        };
        let (oforms, cnts, crecs) = xao_opt_program_loop_ex_a(forms, law_idx, max_iters, node_cap, impure_fns, top_shadow, mod_exps, require_lean_cert, bmap, true, aliases);
        let rcnt = al_at(cnts, 1);
        let opt_nodes = (if (rcnt == 0) { orig_nodes } else { xao_prog_ast_size(oforms) });
        (oforms, vec![
            al_at(cnts, 0),
            rcnt,
            al_mod(al_at(cnts, 2), 1000000),
            orig_nodes,
            opt_nodes,
            al_div(al_at(cnts, 2), 1000000)
        ], crecs)
    }
}

/// Optimize a whole program under an initial `top-shadow` map and return rewritten forms, node/rewrite statistics, and Lean certificate records.
pub fn xao_optimize_program_cert_with_shadow_ex(forms: Vec<Val>, laws: Val, max_iters: i64, node_cap: i64, require_lean_cert: bool, top_shadow: XaoShadowSet, mod_exps: XaoModExports) -> Val {
    xao_optimize_program_cert_with_shadow_ex_t(forms, laws, max_iters, node_cap, require_lean_cert, top_shadow, mod_exps, HashMap::new())
}

/// Optimize a whole program under a given `top-shadow` map while computing in-file module exports on demand.
pub fn xao_optimize_program_cert_with_shadow(forms: Vec<Val>, laws: Val, max_iters: i64, node_cap: i64, require_lean_cert: bool, top_shadow: XaoShadowSet) -> Val {
    xao_optimize_program_cert_with_shadow_ex(forms, laws, max_iters, node_cap, require_lean_cert, top_shadow, xao_collect_mod_exports(forms, HashMap::new()))
}

/// Run whole-program optimization with impurity/shadow analysis, decoding verified vs unverified-custom rewrite counts.
pub fn xao_optimize_program_cert_ex(forms: Val, laws: Val, max_iters: Val, node_cap: Val, require_lean_cert: Val) -> Val {
    xao_optimize_program_cert_with_shadow(forms, laws, max_iters, node_cap, require_lean_cert, xao_collect_top_shadow(forms, HashMap::new()))
}

/// Optimize a program while enforcing Lean 4 certificateability (reverting uncertifiable rewrites).
pub fn xao_optimize_program_cert(forms: Val, laws: Val, max_iters: Val, node_cap: Val) -> Val {
    xao_optimize_program_cert_ex(forms, laws, max_iters, node_cap, true)
}

/// Optimize a program without requiring Lean 4 certificate emission, returning forms and summary counts.
pub fn xao_optimize_program(forms: Val, laws: Val, max_iters: Val, node_cap: Val) -> Val {
    let (oforms, sv, _crecs) = xao_optimize_program_cert_ex(forms, laws, max_iters, node_cap, None);
    (oforms, al_at(sv, 0), al_at(sv, 1), al_at(sv, 2), al_at(sv, 3), al_at(sv, 4))
}

