// [Alien pure view (rust) | 91 fns, 0 structs | 43 effectful]
// Alien `int` is an exact integer; this Rust view spells it i128 (AlienInt): int arithmetic is checked and
// panics past the i128 range, and an integer literal outside it is a compile error.
pub type AlienInt = i128;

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

/// The monomorphization chain cap, shared with xa-tr-depth-cap in src/xa_comp_traits.aln.
pub fn xae_xat_depth_cap() -> Val {
    16
}

/// Adds the still unseen constrained generics one instance calls to the next breadth-first frontier.
pub fn xae_xat_expand_one(calls: Val, seen: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(calls)) {
        (acc, seen)
    } else {
        let nm = head(calls);
        if (seen.contains_key(nm) || (smap.get(string_to_symbol(concat("__xat_gcons:", nm)))).is_none()) {
            xae_xat_expand_one(tail(calls), seen, smap, acc)
        } else {
            xae_xat_expand_one(tail(calls), map_put(seen, nm, true), smap, cons(nm, acc))
        }
    }
}

/// Expands a whole frontier into the instances it newly requires.
pub fn xae_xat_expand(frontier: Val, seen: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(frontier)) {
        (acc, seen)
    } else {
        let (a2, s2) = xae_xat_expand_one(smap.get(string_to_symbol(concat("__xat_gcalls:", head(frontier)))), seen, smap, acc);
        xae_xat_expand(tail(frontier), s2, smap, a2)
    }
}

/// Walks the specialization chain breadth first, failing closed past the depth cap exactly as the compiler's
/// instantiation worklist does (an instance already queued is memoized and never deepens the chain).
pub fn xae_xat_bfs(frontier: Val, d: i64, seen: Val, smap: Val) -> Val {
    if (!pairp(frontier)) {
        true
    } else if (d > xae_xat_depth_cap()) {
        xae_raise(concat("Type error: trait specialization depth exceeded while instantiating ", head(frontier)))
    } else {
        let (nf, ns) = xae_xat_expand(frontier, seen, smap, None);
        xae_xat_bfs(nf, al_wrap((d + 1)), ns, smap)
    }
}

/// Seeds the chain walk with the instances one def requests directly, each at depth 1.
pub fn xae_xat_roots(calls: Val, seen: Val, smap: Val, acc: Val) -> Val {
    if (!pairp(calls)) {
        xae_xat_bfs(acc, 1, seen, smap)
    } else {
        let nm = head(calls);
        if (seen.contains_key(nm) || (smap.get(string_to_symbol(concat("__xat_gcons:", nm)))).is_none()) {
            xae_xat_roots(tail(calls), seen, smap, acc)
        } else {
            xae_xat_roots(tail(calls), map_put(seen, nm, true), smap, cons(nm, acc))
        }
    }
}

/// Stores one `__xat_` registry entry in the type metadata map.
pub fn xae_xat_put(smap: Val, k: String, v: Val) -> Val {
    map_put(smap, string_to_symbol(k), v)
}

/// Recognizes top-level declaration and progn forms that are audited by their own handlers rather than as bare expressions.
pub fn xae_xat_decl_head_p(f: Val) -> bool {
    if pairp(f) {
        if symbolp(head(f)) {
            {
                let hn = string_downcase(head(f).to_string());
                (
                    (hn == "defun") ||
                    (
                        (hn == "defun-local") ||
                        (
                            (hn == "def") ||
                            (
                                (hn == "def-") ||
                                (
                                    (hn == "struct") ||
                                    (
                                        (hn == "defstruct") ||
                                        (
                                            (hn == "data") ||
                                            (
                                                (hn == "type") ||
                                                (
                                                    (hn == "trait") ||
                                                    (
                                                        (hn == "impl") ||
                                                        (
                                                            (hn == "export") ||
                                                            (
                                                                (hn == "extern-c") ||
                                                                (
                                                                    (hn == "export-c") ||
                                                                    (
                                                                        (hn == "defmacro") ||
                                                                        ((hn == "progn") || ((hn == "__xa_mod_priv_meta") || (hn == "__xa_type_meta")))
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
}

/// Collects optional refinement predicates from a parameter list so load-time trait audits check them too.
pub fn xae_xat_param_preds(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        let p = head(ps);
        xae_xat_param_preds(tail(ps), (if (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) { cons(nth(2, p), acc) } else { acc }))
    }
}

/// Collects type-parameter names from a raw `(name a (b Trait) !e ...)` def header into a lowercase set.
pub fn xae_xat_hdr_tpset_loop(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        acc
    } else {
        let x = head(xs);
        xae_xat_hdr_tpset_loop(tail(xs), (if (symbolp(x) && (!x.is_none()) && (!al_truthy(&(xae_sym_bang_p(x))))) { map_put(acc, string_downcase(x.to_string()), true) } else { (if (pairp(x) &&
            symbolp(head(x)) &&
            (!head(x).is_none()) &&
            (!al_truthy(&(xae_sym_bang_p(head(x)))))) { map_put(acc, string_downcase(head(x).to_string()), true) } else { acc }) }))
    }
}

/// Prescans one top-level `def`/`def-`/`defun`/`defun-local` signature into `smap` before evaluation,
/// recording every user-defined function under `__xat_fn:<name>` (and `__xat_noret:<name>` when untyped)
/// so user defs shadowing builtins (including forward defs) never fall back to builtin return types.
pub fn xae_xat_prescan_def(f: Val, smap: Val) -> Val {
    if ((!pairp(tail(f))) || (!pairp(tail(tail(f)))) || (!pairp(tail(tail(tail(f)))))) {
        smap
    } else {
        let hdr = head(tail(f));
        let fname = (if (symbolp(hdr) && (!hdr.is_none())) { hdr } else { (if (pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none())) { head(hdr) } else { None }) });
        if fname.is_none() {
            smap
        } else {
            let low = string_downcase(fname.to_string());
            let tpset = if pairp(hdr) {
                xae_xat_hdr_tpset_loop(tail(hdr), HashMap::new())
            } else {
                xae_implicit_tpset(smap)
            };
            let after = tail(tail(tail(f)));
            let has_ret = (
                pairp(after) &&
                (
                    symbolp(head(after)) &&
                    (
                        (string_downcase(head(after).to_string()) == "->") &&
                        (pairp(tail(after)) && pairp(tail(tail(after))))
                    )
                )
            );
            let rty = if (al_truthy(&(has_ret)) &&
                    (symbolp(head(tail(after))) || al_truthy(&(xae_proper_list_p(head(tail(after))))))) {
                {
                    let rpair = xae_split_ret_refinement(head(tail(after)), smap, tpset);
                    xae_xat_decl_tyname(head(rpair), tpset, smap)
                }
            } else {
                ""
            };
            let s0 = xae_xat_put(smap, concat("__xat_fn:", low), rty);
            if al_truthy(&(has_ret)) {
                s0
            } else {
                xae_xat_put(s0, concat("__xat_noret:", low), true)
            }
        }
    }
}

/// Prescans all top-level user definitions (unwrapping `progn` and `__xa_mod_top`) before evaluation,
/// matching the compiler's `xa-tr-collect-sigs` pre-pass.
pub fn xae_xat_prescan_defs(forms: Val, smap: Val) -> Val {
    if (!pairp(forms)) {
        smap
    } else {
        let f = head(forms);
        if (!(pairp(f) && symbolp(head(f)))) {
            xae_xat_prescan_defs(tail(forms), smap)
        } else {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "defun") || (hn == "defun-local") || (hn == "def") || (hn == "def-")) {
                xae_xat_prescan_defs(tail(forms), xae_xat_prescan_def(f, smap))
            } else if ((hn == "extern-c") && pairp(tail(f)) && symbolp(head(tail(f))) && (!head(tail(f)).is_none())) {
                xae_xat_prescan_defs(tail(forms), xae_xat_put(smap, concat("__xat_fn:", string_downcase(head(tail(f)).to_string())), ""))
            } else if ((hn == "progn") && al_truthy(&(xae_proper_list_p(f)))) {
                xae_xat_prescan_defs(tail(forms), xae_xat_prescan_defs(tail(f), smap))
            } else if ((hn == "__xa_mod_top") && pairp(tail(f)) && pairp(tail(tail(f)))) {
                xae_xat_prescan_defs(tail(forms), xae_xat_prescan_defs(vec![nth(2, f)], smap))
            } else {
                xae_xat_prescan_defs(tail(forms), smap)
            }
        }
    }
}

/// Records the metadata both audits read (which defs are untyped, concrete return types, and the constraints,
/// parameters and call edges of each constrained generic) and runs static trait/generic audits over the def just added.
pub fn xae_xat_register_def(fname: Symbol, cns: Val, params: Val, tpset: Val, has_ret: bool, rawret: Val, reqs: Val, ens: Val, decs: Val, body: Val, genv: Val) -> Val {
    let low = string_downcase(fname.to_string());
    let smap = xae_genv_structs(genv);
    let gen = (!cns.is_none());
    let any_gen = (!smap.get(sym("__xat_any_gen")).is_none());
    let any_tr = (!smap.get(sym("__xat_any_trait")).is_none());
    let need = (if al_truthy(&(gen)) { gen } else { any_gen });
    let rty = (if al_truthy(&(has_ret)) { xae_xat_decl_tyname(rawret, tpset, smap) } else { "" });
    let heads = (if al_truthy(&(need)) { xae_xat_heads_all(body) } else { None });
    let _au = if (al_truthy(&(any_gen)) || al_truthy(&(any_tr))) {
        xae_xat_audit_def_parts(
            body,
            reqs,
            ens,
            decs,
            xae_xat_shadow_params(params, HashMap::new(), tpset, smap),
            rty,
            smap,
            None
        )
    } else {
        true
    };
    let _dc = (if al_truthy(&(need)) { xae_xat_roots(heads, HashMap::new(), smap, None) } else { true });
    let s0 = xae_xat_put(smap, concat("__xat_fn:", low), rty);
    let s1 = if al_truthy(&(has_ret)) {
        map_del(s0, string_to_symbol(concat("__xat_noret:", low)))
    } else {
        xae_xat_put(s0, concat("__xat_noret:", low), true)
    };
    let s2 = if (!al_truthy(&(gen))) {
        s1
    } else {
        xae_xat_put(xae_xat_put(xae_xat_put(map_put(s1, sym("__xat_any_gen"), true), concat("__xat_gcons:", low), cns), concat("__xat_gparams:", low), params), concat("__xat_gcalls:", low), heads)
    };
    if al_eq(s2, smap) {
        genv
    } else {
        xae_genv_with_structs(genv, s2)
    }
}

/// Audits one top-level `def`/`defun`/`def-`/`defun-local` form during the post-load whole-program pass.
pub fn xae_xat_audit_top_def(f: Val, smap: Val) -> Val {
    if ((!pairp(tail(f))) || (!pairp(tail(tail(f)))) || (!pairp(tail(tail(tail(f)))))) {
        true
    } else {
        let args = tail(f);
        let hinfo = xae_parse_fn_hdr(head(args));
        let tpset = (if pairp(head(args)) { al_at(hinfo, 2) } else { xae_implicit_tpset(smap) });
        let effset = al_at(hinfo, 4);
        let params = head(tail(args));
        let after = tail(tail(args));
        let has_ret = (
            pairp(after) &&
            (
                symbolp(head(after)) &&
                (
                    (string_downcase(head(after).to_string()) == "->") &&
                    (pairp(tail(after)) && pairp(tail(tail(after))))
                )
            )
        );
        let rpair = if al_truthy(&(has_ret)) {
            xae_split_ret_refinement(head(tail(after)), smap, tpset)
        } else {
            cons(None, None)
        };
        let rty = (if al_truthy(&(has_ret)) { xae_xat_decl_tyname(head(rpair), tpset, smap) } else { "" });
        let rpred = tail(rpair);
        let after1 = (if al_truthy(&(has_ret)) { tail(tail(after)) } else { after });
        let rem = xae_split_defun_cap(after1, effset);
        let cinfo = xae_split_contracts_loop(rem, None, None, None);
        let reqs = append(xae_xat_param_preds(params, None), al_at(cinfo, 0));
        let ens0 = al_at(cinfo, 1);
        let ens = (if rpred.is_none() { ens0 } else { cons(rpred, ens0) });
        let decs = al_at(cinfo, 2);
        let body = al_at(cinfo, 3);
        let sh0 = xae_xat_shadow_params(params, HashMap::new(), tpset, smap);
        if (al_vec_get_or(hinfo, 6, None)).is_none() {
            xae_tcall_chk_body(body, params, tpset, al_at(hinfo, 5), smap);
        } else {
            true;
        }
        xae_xat_audit_def_parts(body, reqs, ens, decs, sh0, rty, smap, true);
        if (!smap.get(sym("__xat_any_gen")).is_none()) {
            xae_xat_roots(xae_xat_heads_all(body), HashMap::new(), smap, None)
        } else {
            true
        }
    }
}

/// Audits the method bodies of one top-level `impl` form during the post-load whole-program pass.
pub fn xae_xat_audit_top_impl(dfs: Val, smap: Val) -> Val {
    if (!pairp(dfs)) {
        true
    } else {
        {
            let d = head(dfs);
            if (pairp(d) && al_truthy(&(xae_impl_def_head_p(head(d))))) {
                xae_xat_audit_top_def(d, smap);
            } else {
                true;
            }
        }
        xae_xat_audit_top_impl(tail(dfs), smap)
    }
}

/// Audits one top-level expanded form after all traits, impls, and constrained generics are registered.
pub fn xae_xat_audit_top_form(f: Val, smap: Val) -> Val {
    if (!(pairp(f) && symbolp(head(f)))) {
        xae_xat_audit_form(f, HashMap::new(), smap, true);
        true
    } else {
        let hn = string_downcase(head(f).to_string());
        if ((hn == "defun") || (hn == "defun-local") || (hn == "def") || (hn == "def-")) {
            xae_xat_audit_top_def(f, smap)
        } else if (hn == "impl") {
            xae_t18b_audit_top_impl(tail(f), smap)
        } else if (hn == "progn") {
            xae_xat_audit_program(tail(f), smap)
        } else if (hn == "__xa_mod_top") {
            if (pairp(tail(f)) && pairp(tail(tail(f)))) {
                xae_xat_audit_top_form(nth(2, f), smap)
            } else {
                true
            }
        } else if ((hn == "struct") ||
            (hn == "defstruct") ||
            (hn == "data") ||
            (hn == "type") ||
            (hn == "trait") ||
            (hn == "export") ||
            (hn == "extern-c") ||
            (hn == "export-c") ||
            (hn == "defmacro") ||
            (hn == "__xa_mod_priv_meta") ||
            (hn == "__xa_type_meta")) {
            true
        } else {
            xae_xat_audit_form(f, HashMap::new(), smap, true);
            true
        }
    }
}

/// Post-load static trait/generic audit over all top-level forms once every trait, impl, and generic is registered.
pub fn xae_xat_audit_program(forms: Val, smap: Val) -> Val {
    if (!pairp(forms)) {
        true
    } else {
        xae_xat_audit_top_form(head(forms), smap);
        xae_xat_audit_program(tail(forms), smap)
    }
}

/// Prepends the constraint check to a constrained generic's body so every call verifies its traits first.
pub fn xae_tcon_wrap_body(body: Val, tspec: Val) -> Val {
    if tspec.is_none() {
        body
    } else {
        cons(vec![sym("__xae_b_tcon_chk"), vec![sym("quote"), tspec]], body)
    }
}

/// Parses recv-match clauses and optional trailing ((:after ms) body...) timeout arm.
pub fn xae_parse_recv_clauses_loop(clauses: Val, seen_after: Val, pcls: Val, after_spec: Val) -> Val {
    if clauses.is_none() {
        if (pcls.is_none() && seen_after.is_none()) {
            xae_raise("recv-match: expected at least one clause")
        } else {
            vec![reverse(pcls), seen_after, after_spec]
        }
    } else {
        let cl = head(clauses);
        if (!pairp(cl)) {
            xae_raise("recv-match: invalid clause")
        } else if al_truthy(&(seen_after)) {
            xae_raise("recv-match: :after clause must be last")
        } else {
            let c0 = head(cl);
            if (symbolp(c0) && (string_downcase(c0.to_string()) == ":after")) {
                xae_raise("recv-match: :after clause must be ((:after timeout-ms) body...)")
            } else if (pairp(c0) && symbolp(head(c0)) && (string_downcase(head(c0).to_string()) == ":after")) {
                if ((!pairp(tail(c0))) || (!tail(tail(c0)).is_none())) {
                    xae_raise("recv-match: :after expects 1 timeout expression")
                } else {
                    xae_parse_recv_clauses_loop(tail(clauses), true, pcls, cons(head(tail(c0)), tail(cl)))
                }
            } else {
                let sc = xae_split_match_clause(cl);
                xae_parse_recv_clauses_loop(tail(clauses), None, cons(sc, pcls), after_spec)
            }
        }
    }
}

/// Detects whether any recv-match arm mentions an ADT variant to apply ADT pattern rules.
pub fn xae_recv_match_adt_p(pcls: Val, smap: Val) -> Val {
    if pcls.is_none() {
        None
    } else {
        let pat = al_at(head(pcls), 0);
        if al_truthy(&(xae_is_adt_match_p(vec![vec![pat]], smap))) {
            true
        } else {
            xae_recv_match_adt_p(tail(pcls), smap)
        }
    }
}

/// Checks all parsed recv-match clauses up front for duplicate pattern binders and asymmetric or-patterns.
pub fn xae_recv_check_pcls(pcls: Val, genv: Val, is_adt: Val) -> Val {
    if pcls.is_none() {
        true
    } else {
        let npat = xae_norm_top_pat(al_at(head(pcls), 0), is_adt);
        xae_pat_check_dups(npat, genv, HashMap::new());
        xae_pat_check_ors(npat, genv);
        xae_recv_check_pcls(tail(pcls), genv, is_adt)
    }
}

/// Walks the post-guard stash `cur` against the pre-guard FIFO envelopes `sf` (which end at the peeked envelope
/// `menv`) by envelope identity, returning `(sk-rev tail stolen)`: survivors of the skipped prefix stay tested.
pub fn xae_recv_reconcile_prefix(sf: Val, cur: Val, menv: Val, nsk: Val) -> Val {
    if (pairp(cur) && (!(al_eq(head(sf), menv)))) {
        if al_eq(head(cur), head(sf)) {
            xae_recv_reconcile_prefix(tail(sf), tail(cur), menv, cons(head(cur), nsk))
        } else {
            xae_recv_reconcile_prefix(tail(sf), cur, menv, nsk)
        }
    } else if (pairp(cur) && al_eq(head(cur), menv)) {
        (nsk, tail(cur), None)
    } else {
        (nsk, cur, true)
    }
}

/// Reconciles the post-guard host stash against the installed `saved` envelope list (O(1) when untouched), so
/// duplicate `eq`/`equal` messages are never confused across nested receives, rebuilds or unwinds.
pub fn xae_recv_reconcile(post: Val, saved: Val, menv: Val, sk_rev: Val, q: Val) -> Val {
    if al_eq(post, saved) {
        (sk_rev, q, None)
    } else {
        xae_recv_reconcile_prefix(saved, post, menv, None)
    }
}

/// Tries recv-match arms and their :when guards against one message (envelope `menv`) using unboxed depth `d`,
/// preserving the host TLS[65480] FIFO envelope stash across guard unwinds and threading genv updates.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_recv_match_first_arm_d(pcls: Val, msg: Val, menv: Val, lenv: Val, genv: Val, is_adt: Val, sk_rev: Val, q: Val, q0ok: Val, d: i64) -> Val {
    if pcls.is_none() {
        (None, genv, sk_rev, q, None, q0ok)
    } else {
        let sc = head(pcls);
        let pat = al_at(sc, 0);
        let hasg = al_at(sc, 1);
        let guard = al_at(sc, 2);
        let body = al_at(sc, 3);
        let res = xae_match_pat(xae_norm_top_pat(pat, is_adt), msg, lenv, genv);
        if res.is_none() {
            xae_recv_match_first_arm_d(tail(pcls), msg, menv, lenv, genv, is_adt, sk_rev, q, q0ok, d)
        } else {
            let (alenv, ng0) = xae_t18_finish_arm_d(tail(res), lenv, genv, d);
            let mg = if ((xae_genv_hot_redef(ng0) == 0) && al_truthy(&(xae_lenv_has_hot_bi_p(alenv, lenv)))) {
                map_put(ng0, 16, 1)
            } else {
                ng0
            };
            if (!al_truthy(&(hasg))) {
                (cons(alenv, body), mg, sk_rev, q, None, q0ok)
            } else {
                let saved = xae_rev_append(sk_rev, cons(menv, q));
                __xa_recv_stash_put(saved);
                let (gv, ng) = xae_eval_nt_d(guard, alenv, mg, d);
                let post = __xa_recv_stash_take();
                let nq0ok = (if al_eq(post, saved) { q0ok } else { None });
                let (nsk, nq, stolen) = xae_recv_reconcile(post, saved, menv, sk_rev, q);
                if al_truthy(&(gv)) {
                    (cons(alenv, body), ng, nsk, nq, stolen, nq0ok)
                } else if al_truthy(&(stolen)) {
                    (None, ng, nsk, nq, true, nq0ok)
                } else {
                    xae_recv_match_first_arm_d(tail(pcls), msg, menv, lenv, ng, is_adt, nsk, nq, nq0ok, d)
                }
            }
        }
    }
}

/// Scans host TLS[65480] stashed envelopes, then newly arriving mailbox messages (enveloped on arrival), with depth
/// `d`, reusing the untouched incoming stash list on MPSC matches and keeping FIFO order across guard unwinds.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_recv_match_loop_d(pcls: Val, is_adt: Val, deadline: Val, q: Val, sk_rev: Val, q0st: Val, has_after: Val, abody: Val, lenv: Val, genv: Val, d: i64) -> Val {
    let q0 = head(q0st);
    let q0ok = tail(q0st);
    if pairp(q) {
        let menv = head(q);
        let msg = head(menv);
        let nq = tail(q);
        let (hit, ng, nsk, nq2, stolen, nq0ok) = xae_recv_match_first_arm_d(pcls, msg, menv, lenv, genv, is_adt, sk_rev, nq, q0ok, d);
        if al_truthy(&(hit)) {
            __xa_recv_stash_put(xae_rev_append(nsk, nq2));
            if tail(hit).is_none() {
                (None, ng)
            } else {
                xae_eval_seq_d(tail(hit), head(hit), ng, d)
            }
        } else {
            let nq0st = (if al_eq(nq0ok, q0ok) { q0st } else { cons(q0, nq0ok) });
            xae_recv_match_loop_d(pcls, is_adt, deadline, nq2, (if al_truthy(&(stolen)) { nsk } else { cons(menv, nsk) }), nq0st, has_after, abody, lenv, ng, d)
        }
    } else {
        let (got, ng1) = xae_recv_mbox_until(deadline, genv);
        if got.is_none() {
            __xa_recv_stash_put((if al_truthy(&(q0ok)) { q0 } else { (if sk_rev.is_none() { None } else { reverse(sk_rev) }) }));
            if abody.is_none() {
                (None, ng1)
            } else {
                xae_eval_seq_d(abody, lenv, ng1, d)
            }
        } else {
            let msg = tail(got);
            let menv = cons(msg, None);
            let (hit, ng2, nsk, nq2, stolen, nq0ok) = xae_recv_match_first_arm_d(pcls, msg, menv, lenv, ng1, is_adt, sk_rev, None, q0ok, d);
            if al_truthy(&(hit)) {
                __xa_recv_stash_put((if al_truthy(&(nq0ok)) { q0 } else { xae_rev_append(nsk, nq2) }));
                if tail(hit).is_none() {
                    (None, ng2)
                } else {
                    xae_eval_seq_d(tail(hit), head(hit), ng2, d)
                }
            } else {
                let nq0st = (if q0ok.is_none() { q0st } else { cons(q0, None) });
                xae_recv_match_loop_d(pcls, is_adt, deadline, nq2, (if al_truthy(&(stolen)) { nsk } else { cons(menv, nsk) }), nq0st, has_after, abody, lenv, ng2, d)
            }
        }
    }
}

/// Evaluates selective actor receive (recv-match ...) with explicit depth `d`, host TLS[65480] stash
/// preservation across unwinds, fixnum :after timeout parity, and TCO for arm bodies.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_recv_match_d(clauses: Val, lenv: Val, genv: Val, d: i64) -> Val {
    let parsed = xae_parse_recv_clauses_loop(clauses, None, None, None);
    let pcls = al_at(parsed, 0);
    let has_after = al_at(parsed, 1);
    let aspec = al_at(parsed, 2);
    let is_adt = xae_recv_match_adt_p(pcls, xae_genv_structs(genv));
    xae_recv_check_pcls(pcls, genv, is_adt);
    let (ams, ng1) = if al_truthy(&(has_after)) {
    {
        let (av, ng0) = xae_eval_nt_d(head(aspec), lenv, genv, d);
        let iv = xae_expect_int(av, "recv-match :after");
        if al_truthy(&(xae_fix61p(iv))) {
            (iv, ng0)
        } else {
            xae_raise("Expected integer")
        }
    }
} else {
    (-1, genv)
};
    let deadline = (if (!al_truthy(&(has_after))) { -1 } else { (if (ams <= 0) { 0 } else { {
        let cms = (if (ams > 1000000000) { 1000000000 } else { ams });
        (sys_time_ns() + (cms * 1000000))
    } }) });
    let abody = (if al_truthy(&(has_after)) { tail(aspec) } else { None });
    let q = __xa_recv_stash_take();
    xae_recv_match_loop_d(pcls, is_adt, deadline, q, None, cons(q, true), has_after, abody, lenv, ng1, d)
}

/// Recognizes unshadowable control/effectful builtins that module macro templates shield via __xa_b_* aliases.
pub fn xae_mtp_shielded_bi_p(nm: String) -> bool {
    (
        (string_find(nm, "|", 0) < 0) &&
        (string_find(
            "|error|xa-try|read-file|mmap-file|write-file|append-file|bytes-write-file|sys-exec|proc-spawn|proc-write|proc-read-line|proc-wait|print|print-err|write-stdout|read-line|cli-args|sys-argv|sys-time-ns|sys-wall-seconds|sys-stat|sys-readdir|sys-lstat|sys-readlink|sys-getcwd|sys-mkdir|sys-rename|sys-unlink|make-pid|node-listen|node-connect|unix-listen|unix-accept|unix-connect|unix-read-line|unix-read-line-bounded|unix-write|unix-write-bounded|unix-close|spawn|self|send|recv|recv-timeout|monitor|pmap|xa-write-elf-raw|xa-jit-call|xa-jit-sandbox|xa-jit-sandbox-stats|xa-jit-sandbox-isolated|",
            concat("|", concat(nm, "|")),
            0
        ) >= 0)
    )
}

/// Extracts the canonical builtin name from a shielded __xa_b_* alias string, or nil when not a shielded alias.
pub fn xae_shielded_bi_alias_name(s: String) -> Val {
    if ((s.len() > 7) && (al_at(s, 0) == 95) && (al_at(s, 1) == 95)) {
        let low = string_downcase(s);
        if ((&low[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_b_") {
            let bn = (&low[7..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            if al_truthy(&(xae_mtp_shielded_bi_p(bn))) {
                bn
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

/// Standard symbol-head function call path (used when a hot builtin is shadowed, redefined, or called with non-fast arity).
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_call_slow(hd: Val, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    let s = hd.to_string();
    let bn = if ((s.len() > 7) && (al_at(s, 0) == 95) && (al_at(s, 1) == 95)) {
        xae_shielded_bi_alias_name(s)
    } else {
        None
    };
    if al_truthy(&(bn)) {
        if ((!(bn == "error")) && al_truthy(&(xae_genv_pure_p(genv)))) {
            xae_raise(concat("Undefined variable: ", s))
        } else {
            let (arg_vals, ng1) = xae_eval_args_d(args, lenv, genv, d);
            xae_dispatch_builtin_d(string_to_symbol(bn), arg_vals, ng1, d)
        }
    } else {
        xae_call_fn_direct_d(xae_env_lookup(hd, lenv, genv), args, lenv, genv, d)
    }
}

/// Inline check that no hot builtin has been globally redefined or lexically shadowed (slot 16 == 0).
// macro
pub fn xae_hot_unshadowed_p(genv: Val) -> Val {
    vec![sym("fx="), vec![sym("at"), genv, 16], 0]
}

/// Evaluates a single hot operand once, using the caller's binder only inside the fast expression.
// macro
pub fn xae_hot_unary(ctx: Val, arg: Val, expr: Val) -> Val {
    let args = nth(1, ctx);
    let lenv = nth(2, ctx);
    let genv = nth(3, ctx);
    let depth = nth(4, ctx);
    vec![sym("if"), vec![sym("and"), vec![sym("pairp"), args], vec![sym("null"), vec![sym("cdr"), args]], vec![sym("fx="), vec![sym("at"), genv, 16], 0]], vec![sym("bind"), vec![arg, sym("ng#")], vec![sym("xae-eval-nt-d"), vec![sym("car"), args], lenv, genv, depth], vec![sym("values"), expr, sym("ng#")]], vec![sym("xae-eval-call-slow"), unquote_splicing(ctx)]]
}

/// Binds two operands after shape validation, preserving operand order and the resulting environment.
// macro
pub fn xae_bind_evaluated_pair(ctx: Val, names: Val, body: Val) -> Val {
    let args = nth(1, ctx);
    let lenv = nth(2, ctx);
    let genv = nth(3, ctx);
    let depth = nth(4, ctx);
    vec![sym("bind"), vec![head(names), sym("ng#")], vec![sym("xae-eval-nt-d"), vec![sym("car"), args], lenv, genv, depth], vec![sym("bind"), vec![head(tail(names)), nth(2, names)], vec![sym("xae-eval-nt-d"), vec![sym("cadr"), args], lenv, sym("ng#"), depth], body]]
}

/// Chooses direct evaluation only for an unshadowed builtin with exactly two operands.
// macro
pub fn xae_hot_binary(ctx: Val, names: Val, body: Val) -> Val {
    let args = nth(1, ctx);
    let genv = nth(3, ctx);
    vec![sym("if"), vec![sym("and"), vec![sym("pairp"), args], vec![sym("pairp"), vec![sym("cdr"), args]], vec![sym("null"), vec![sym("cddr"), args]], vec![sym("fx="), vec![sym("at"), genv, 16], 0]], vec![sym("xae-bind-evaluated-pair"), ctx, names, body], vec![sym("xae-eval-call-slow"), unquote_splicing(ctx)]]
}

/// Keeps native numeric fast paths specialized and falls back to the original handler for type errors.
// macro
pub fn xae_hot_binop(ctx: Val, op: Val, kind: Val, fallback: Val) -> Val {
    let a = sym("lhs#");
    let b = sym("rhs#");
    let g = sym("ng#");
    let guard = {
        let __xar_case_k = kind;
        if __xar_case_k == sym("int") {
            vec![sym("and"), vec![sym("numberp"), a], vec![sym("numberp"), b]]
        } else if __xar_case_k == sym("float") {
            vec![sym("and"), vec![sym("f64p"), a], vec![sym("f64p"), b]]
        } else if __xar_case_k == sym("fix") {
            vec![sym("and"), vec![sym("fixnump"), a], vec![sym("fixnump"), b]]
        } else {
            panic!("{}", "xae-hot-binop: unknown operand kind");
        }
    };
    vec![sym("xae-hot-binary"), ctx, vec![a, b, g], vec![sym("if"), guard, vec![sym("values"), vec![op, a, b], g], vec![sym("values"), vec![fallback, vec![sym("list"), a, b], g], g]]]
}

/// Recognizes an explicit return annotation without consuming or normalizing its syntax.
// local
fn xae_return_arrow_p(forms: Val) -> bool {
    (pairp(forms) && (symbolp(head(forms)) && (string_downcase(head(forms).to_string()) == "->")))
}

/// Reads the type after an arrow while preserving the caller's missing-body diagnostic.
// local
fn xae_return_type_with_body(forms: Val, who: String) -> Val {
    if (pairp(tail(forms)) && pairp(tail(tail(forms)))) {
        head(tail(forms))
    } else {
        xae_raise(concat(who, " -> requires return type and body"))
    }
}

/// Builds a closure from a lambda, validating its parameter and return annotations in the lexical type scope.
// local
fn xae_eval_lambda_form(args: Val, lenv: Val, genv: Val) -> Val {
    if ((!pairp(args)) || (!pairp(tail(args)))) {
        xae_raise("lambda requires params and body")
    } else {
        let smap = xae_genv_structs(genv);
        let tsent = xae_lenv_find(sym("__xa_tscope"), lenv);
        let tpset = (if tsent.is_none() { HashMap::new() } else { head(tail(tsent)) });
        let effset = (if tsent.is_none() { HashMap::new() } else { tail(tail(tsent)) });
        let pinfo = xae_parse_lambda_params_rest(head(args), "lambda", smap, tpset, effset);
        let params = head(pinfo);
        let rest_idx = tail(pinfo);
        let after = tail(args);
        let has_ret = xae_return_arrow_p(after);
        let rawret = (if al_truthy(&(has_ret)) { xae_return_type_with_body(after, "lambda") } else { None });
        let rr = if al_truthy(&(has_ret)) {
            xae_t12e_split_lam_ret(rawret, smap, tpset)
        } else {
            cons(None, None)
        };
        let _rchk = if al_truthy(&(has_ret)) {
            xae_validate_ret_type_nobang(head(rr), smap, tpset, effset)
        } else {
            true
        };
        let _mvchk = (if al_truthy(&(has_ret)) { xae_check_ret_values_arity(head(rr), smap, tpset) } else { true });
        let body0 = (if al_truthy(&(has_ret)) { tail(tail(after)) } else { after });
        let body = xae_t12e_wrap_lam_body(head(args), tail(rr), body0, smap, tpset);
        let ptypes = xae_opt_pts(xae_params_ptypes(head(args), tpset, smap));
        let rt = (if al_truthy(&(has_ret)) { xae_lam_ret_marker(head(rr), tpset, smap) } else { None });
        (xae_make_lam_clo(params, body, lenv, genv, ptypes, rt, rest_idx), genv)
    }
}

/// Defines a global function with its validated signature, contracts, and trait constraints.
// local
fn xae_eval_def_form(args: Val, lenv: Val, genv: Val) -> Val {
    if ((!pairp(args)) || (!pairp(tail(args))) || (!pairp(tail(tail(args))))) {
        xae_raise("defun requires name, params, and body")
    } else {
        let hinfo = xae_parse_fn_hdr(head(args));
        let fname = al_at(hinfo, 0);
        let _reserved = xae_chk_reserved_name(fname);
        let smap = xae_genv_structs(genv);
        let _trm = xae_chk_not_trait_method(fname, smap);
        let cns = al_at(hinfo, 5);
        let wcons = al_vec_get_or(hinfo, 6, None);
        let _sh = xae_t18b_chk_hdr_shorthand(head(args), fname.to_string(), smap);
        let _cns = xae_validate_constraints(cns, fname.to_string(), smap);
        let _wcns = xae_t18b_validate_where_cons(wcons, fname.to_string(), al_at(hinfo, 2), al_at(hinfo, 4), smap);
        let tpset = (if pairp(head(args)) { al_at(hinfo, 2) } else { xae_implicit_tpset(smap) });
        let effset = al_at(hinfo, 4);
        let pinfo = xae_parse_params_with_reqs(head(tail(args)), "defun", smap, tpset, effset);
        let params = al_at(pinfo, 0);
        let preqs = al_at(pinfo, 1);
        let rest_idx = al_at(pinfo, 2);
        let after = tail(tail(args));
        let has_ret = xae_return_arrow_p(after);
        let rawret = (if al_truthy(&(has_ret)) { xae_return_type_with_body(after, "defun") } else { None });
        let rpair = if al_truthy(&(has_ret)) {
            xae_split_ret_refinement(rawret, smap, tpset)
        } else {
            cons(None, None)
        };
        let _retchk = if al_truthy(&(has_ret)) {
            xae_validate_and_expand_ret_type(head(rpair), smap, tpset, effset)
        } else {
            true
        };
        let rpred = tail(rpair);
        let after1 = (if al_truthy(&(has_ret)) { tail(tail(after)) } else { after });
        let rem = xae_split_defun_cap(after1, effset);
        let cinfo = xae_split_contracts_loop(rem, None, None, None);
        let reqs = append(preqs, al_at(cinfo, 0));
        let ens0 = al_at(cinfo, 1);
        let ens = (if rpred.is_none() { ens0 } else { cons(rpred, ens0) });
        let decs = al_at(cinfo, 2);
        let body = al_at(cinfo, 3);
        let _bchk = xae_validate_exprs_types(body, smap, tpset, effset);
        let _qchk = xae_validate_exprs_types(reqs, smap, tpset, effset);
        let _echk = xae_validate_exprs_types(ens, smap, tpset, effset);
        let _dchk = xae_validate_exprs_types(decs, smap, tpset, effset);
        let _tcall = if wcons.is_none() {
            xae_tcall_chk_body(body, head(tail(args)), tpset, cns, smap)
        } else {
            xae_t15_chk_def_hdr_and_body(
                fname.to_string(),
                al_at(hinfo, 1),
                cns,
                wcons,
                head(tail(args)),
                has_ret,
                head(rpair),
                body,
                smap
            )
        };
        let cbody = xae_tcon_wrap_body(body, xae_tcon_spec(cns, head(tail(args)), None));
        let clenv = if ((!(tpset.len() == 0)) || (!(effset.len() == 0))) {
            cons(cons(sym("__xa_tscope"), cons(tpset, effset)), lenv)
        } else {
            lenv
        };
        let ptypes = xae_opt_pts(xae_params_ptypes(head(tail(args)), tpset, smap));
        let rt = (if al_truthy(&(has_ret)) { xae_ret_marker(head(rpair), tpset, smap) } else { None });
        let _vlinchk = xae_t21_chk_sig_anchors(ptypes, rt);
        let clo = xae_make_clo_trc(
            params,
            cbody,
            clenv,
            genv,
            fname.to_string(),
            reqs,
            ens,
            decs,
            ptypes,
            rt,
            rest_idx,
            xae_caps_of_def(
                after1,
                effset,
                al_at(hinfo, 3),
                (if al_truthy(&(has_ret)) { has_ret } else { xae_caps_typed_params_p(head(tail(args))) }),
                head(tail(args)),
                wcons
            )
        );
        let ng0 = xae_env_define_global(fname, clo, genv);
        let ng = xae_xat_register_def(fname, cns, head(tail(args)), tpset, has_ret, head(rpair), reqs, ens, decs, body, ng0);
        (fname, ng)
    }
}

/// Recognizes a plain untyped let binding with exactly one initializer.
// macro
pub fn xae_simple_let_binding_p(binding: Val) -> Val {
    vec![sym("let"), vec![vec![sym("b#"), binding]], vec![sym("and"), vec![sym("pairp"), sym("b#")], vec![sym("symbolp"), vec![sym("car"), sym("b#")]], vec![sym("pairp"), vec![sym("cdr"), sym("b#")]], vec![sym("null"), vec![sym("cddr"), sym("b#")]]]]
}

/// Read a string byte directly when eligible; otherwise keep the builtin diagnostics.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_hot_byte_d(hd: Val, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    xae_hot_binary(hd(args, lenv, genv, d), a(b, ng), if (stringp(a) && numberp(b) && (b >= 0) && (b < a.len())) {
        (al_at(a, b), ng)
    } else {
        (xae_b_byte(vec![a, b], ng), ng)
    })
}

/// Evaluate only the selected if branch, preserving its tail position.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_if_d(args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if ((!pairp(args)) ||
        (!pairp(tail(args))) ||
        (pairp(tail(tail(args))) && (!tail(tail(tail(args))).is_none()))) {
        xae_raise("Malformed if")
    } else {
        let (cv, ng1) = xae_eval_nt_d(head(args), lenv, genv, d);
        if al_truthy(&(cv)) {
            xae_eval_raw_d(head(tail(args)), lenv, ng1, d)
        } else {
            let rest2 = tail(tail(args));
            if pairp(rest2) {
                xae_eval_raw_d(head(rest2), lenv, ng1, d)
            } else {
                (None, ng1)
            }
        }
    }
}

/// Fast-path unshadowed two- and three-argument addition in evaluation order.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_hot_add_d(hd: Val, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if (pairp(args) && pairp(tail(args)) && al_truthy(&(xae_hot_unshadowed_p(genv)))) {
        let r2 = tail(tail(args));
        if r2.is_none() {
            xae_bind_evaluated_pair(hd(args, lenv, genv, d), a(b, ng), (if (numberp(a) && numberp(b)) { ((a + b), ng) } else { (xae_b_add(vec![a, b], ng), ng) }))
        } else if (pairp(r2) && tail(r2).is_none()) {
            xae_bind_evaluated_pair(hd(args, lenv, genv, d), a(b, ng), {
                let (c, ng3) = xae_eval_nt_d(head(r2), lenv, ng, d);
                if (numberp(a) && numberp(b) && numberp(c)) {
                    (((a + b) + c), ng3)
                } else {
                    (xae_b_add(vec![a, b, c], ng3), ng3)
                }
            })
        } else {
            xae_eval_call_slow(hd, args, lenv, genv, d)
        }
    } else {
        xae_eval_call_slow(hd, args, lenv, genv, d)
    }
}

/// Fast-path numeric modulo without bypassing type or zero-divisor errors.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_hot_mod_d(hd: Val, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    xae_hot_binary(hd(args, lenv, genv, d), a(b, ng), if (numberp(a) && numberp(b) && (!(b == 0))) {
        (al_mod(a, b), ng)
    } else {
        (xae_b_mod(vec![a, b], ng), ng)
    })
}

/// Walk a list directly for eligible fixnum indices, retaining the general fallback.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_hot_nth_d(hd: Val, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    xae_hot_binary(hd(args, lenv, genv, d), idx(lst, ng), if (numberp(idx) && al_truthy(&(xae_fix61p(idx)))) {
        ((if (idx < 0) { None } else { xae_nth_walk(idx, lst) }), ng)
    } else {
        (xae_b_nth(vec![idx, lst], ng), ng)
    })
}

/// Compare common scalar values directly and respect the current map representation.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_hot_equal_d(hd: Val, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    xae_hot_binary(hd(args, lenv, genv, d), a(b, ng), (if (numberp(a) && numberp(b)) { ((a == b), ng) } else { (if (al_eq(a, b) && (a.is_none() || symbolp(a) || stringp(a))) { (true, ng) } else { (xae_equal_mode(a, b, xae_genv_plain_maps_p(ng)), ng) }) }))
}

/// Use the plain-map lookup fast path only for eligible maps and environments.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_hot_map_get_d(hd: Val, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    xae_hot_binary(hd(args, lenv, genv, d), m(k, ng), if (mapp(m) && (!al_truthy(&(xae_nan_map_p(m)))) && al_truthy(&(xae_genv_plain_maps_p(ng)))) {
        (al_map_get_or(m, k, None), ng)
    } else {
        (xae_map_get_mode(m, k, ng), ng)
    })
}

/// Use the plain-map update fast path without changing operand order or fallback.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_hot_map_put_d(hd: Val, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if (pairp(args) &&
        pairp(tail(args)) &&
        pairp(tail(tail(args))) &&
        tail(tail(tail(args))).is_none() &&
        al_truthy(&(xae_hot_unshadowed_p(genv)))) {
        let (m, ng1) = xae_eval_nt_d(head(args), lenv, genv, d);
        let (k, ng2) = xae_eval_nt_d(head(tail(args)), lenv, ng1, d);
        let (v, ng3) = xae_eval_nt_d(head(tail(tail(args))), lenv, ng2, d);
        if (mapp(m) &&
            (!al_truthy(&(xae_nan_map_p(m)))) &&
            al_truthy(&(xae_genv_plain_maps_p(ng3))) &&
            (stringp(k) || symbolp(k) || numberp(k)) &&
            (numberp(v) || stringp(v) || symbolp(v) || v.is_none())) {
            (map_put(m, k, v), ng3)
        } else {
            (xae_b_map_put(vec![m, k, v], ng3), ng3)
        }
    } else {
        xae_eval_call_slow(hd, args, lenv, genv, d)
    }
}

/// Tail-call an evaluated callable directly when funcall is unshadowed.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_hot_funcall_d(hd: Val, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if (pairp(args) && al_truthy(&(xae_hot_unshadowed_p(genv)))) {
        let (fn_, ng1) = xae_eval_nt_d(head(args), lenv, genv, d);
        xae_call_fn_direct_d(fn_, tail(args), lenv, ng1, d)
    } else {
        xae_eval_call_slow(hd, args, lenv, genv, d)
    }
}

/// Tail-apply a callable after validating and flattening the evaluated arguments.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_hot_apply_d(hd: Val, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if (pairp(args) && pairp(tail(args)) && al_truthy(&(xae_hot_unshadowed_p(genv)))) {
        let (fn_, ng1) = xae_eval_nt_d(head(args), lenv, genv, d);
        if tail(tail(args)).is_none() {
            let (last_l, ng2) = xae_eval_nt_d(head(tail(args)), lenv, ng1, d);
            let _tot = xae_walk_apply_tail(last_l, 0, fn_);
            xae_apply_tail_d(fn_, last_l, ng2, d)
        } else {
            let (rest_vals, ng2) = xae_eval_args_d(tail(args), lenv, ng1, d);
            xae_apply_tail_d(fn_, xae_flatten_apply_args(fn_, rest_vals, None, 0), ng2, d)
        }
    } else {
        xae_eval_call_slow(hd, args, lenv, genv, d)
    }
}

/// Reject execution of opaque static C callbacks in the interpreter.
// local
fn xae_eval_ffi_callback(args: Val) -> Val {
    xae_raise(concat("FFI error: cannot execute ffi-callback '", (if (pairp(args) && symbolp(head(args))) { head(args).to_string() } else { "?" }), "' in alien-eval interpreter (static C callbacks are an opaque !ffi effect; compile with --out-obj)"))
}

/// Fast-path one or two simple parallel bindings, keeping the body in tail position.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_let_d(args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if ((!pairp(args)) || (!pairp(tail(args)))) {
        xae_raise("Malformed let")
    } else {
        let bnds = head(args);
        if (pairp(bnds) && tail(bnds).is_none() && al_truthy(&(xae_simple_let_binding_p(head(bnds))))) {
            let b = head(bnds);
            let v1 = head(b);
            let (val1, ng1) = xae_eval_nt_d(head(tail(b)), lenv, genv, d);
            xae_eval_seq_d(tail(args), cons(cons(v1, val1), lenv), xae_genv_mark_hot_if(v1, ng1), d)
        } else if (pairp(bnds) &&
            pairp(tail(bnds)) &&
            tail(tail(bnds)).is_none() &&
            al_truthy(&(xae_simple_let_binding_p(head(bnds)))) &&
            al_truthy(&(xae_simple_let_binding_p(head(tail(bnds))))) &&
            (!(al_eq(head(head(bnds)), head(head(tail(bnds)))))) &&
            (!(string_downcase(head(head(bnds)).to_string()) == string_downcase(head(head(tail(bnds))).to_string())))) {
            let b1 = head(bnds);
            let v1 = head(b1);
            let b2 = head(tail(bnds));
            let v2 = head(b2);
            let (val1, ng1) = xae_eval_nt_d(head(tail(b1)), lenv, genv, d);
            let (val2, ng2) = xae_eval_nt_d(head(tail(b2)), lenv, ng1, d);
            let ng3 = xae_genv_mark_hot_if(v2, xae_genv_mark_hot_if(v1, ng2));
            xae_eval_seq_d(tail(args), cons(cons(v2, val2), cons(cons(v1, val1), lenv)), ng3, d)
        } else {
            let (body_env, ng1) = xae_eval_let_bnds_d(bnds, lenv, genv, d, lenv, None, "let");
            xae_eval_seq_d(tail(args), body_env, ng1, d)
        }
    }
}

/// Evaluate the parallel bindings before running their body in tail position.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_par_let_d(args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if ((!pairp(args)) || (!pairp(tail(args)))) {
        xae_raise("Malformed par-let")
    } else {
        let (body_env, ng1) = xae_eval_par_let_bnds_d(head(args), lenv, genv, d);
        xae_eval_seq_d(tail(args), body_env, ng1, d)
    }
}

/// Package evaluated arguments as zero, one, or multiple values.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_values_d(args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    let (vals, ng1) = xae_eval_args_d(args, lenv, genv, d);
    if vals.is_none() {
        (None, ng1)
    } else if tail(vals).is_none() {
        (head(vals), ng1)
    } else {
        (cons(xae_mv_sentinel, vals), ng1)
    }
}

/// Unpack the producer values and tail-evaluate the body with typed bindings in scope.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_bind_d(hd: Val, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if ((!pairp(args)) || (!pairp(tail(args))) || (!pairp(tail(tail(args))))) {
        xae_raise("mv-let requires vars, producer, and body")
    } else {
        let smap = xae_genv_structs(genv);
        let tsent = xae_lenv_find(sym("__xa_tscope"), lenv);
        let tpset = (if tsent.is_none() { HashMap::new() } else { head(tail(tsent)) });
        let effset = (if tsent.is_none() { HashMap::new() } else { tail(tail(tsent)) });
        let vars = xae_parse_lambda_bind_params(head(args), string_downcase(hd.to_string()), smap, tpset, effset);
        let prod_e = head(tail(args));
        let body = tail(tail(args));
        let (prod, ng1) = xae_eval_nt_raw_d(prod_e, lenv, genv, d);
        let mvals = (if al_truthy(&(xae_mvp(prod))) { tail(prod) } else { vec![prod] });
        let nlenv = xae_bind_mv_vars(vars, mvals, lenv);
        let ng2 = if ((xae_genv_hot_redef(ng1) == 0) && al_truthy(&(xae_any_hot_bi_p(vars)))) {
            map_put(ng1, 16, 1)
        } else {
            ng1
        };
        let (_ok, ng3) = xae_t12_check_bind_list(head(args), nlenv, ng2, string_downcase(hd.to_string()));
        xae_eval_seq_d(body, nlenv, ng3, d)
    }
}

/// Evaluate the key once, then dispatch to a matching clause in tail position.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_case_d(args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if (!pairp(args)) {
        xae_raise("case requires a key expression")
    } else {
        let (kv, ng1) = xae_eval_nt_d(head(args), lenv, genv, d);
        xae_eval_case_clauses_d(kv, tail(args), lenv, ng1, d)
    }
}

/// Extend the environment sequentially before tail-evaluating the body.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_letstar_d(args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if ((!pairp(args)) || (!pairp(tail(args)))) {
        xae_raise("let* requires bindings and body")
    } else {
        let (nlenv, ng1) = xae_eval_letstar_bnds_d(head(args), lenv, genv, d);
        xae_eval_seq_d(tail(args), nlenv, ng1, d)
    }
}

/// Allocate an evaluator cache identity and capture the deferred expression.
// local
fn xae_eval_future_form(args: Val, lenv: Val, genv: Val) -> Val {
    if (pairp(args) && tail(args).is_none()) {
        let fc = xae_genv_fcache(genv);
        let fid = head(fc);
        let ng = xae_genv_with_fcache(genv, cons(al_wrap((fid + 1)), tail(fc)));
        (xae_make_future_id(fid, xae_make_clo(None, vec![head(args)], lenv, genv, "<future>")), ng)
    } else {
        xae_raise("future expects 1 arg")
    }
}

/// Expand quasiquote with synchronized depth and restore the threaded depth afterwards.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_quasiquote_d(args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if (pairp(args) && tail(args).is_none()) {
        let g_sync = xae_sync_depth(genv, d);
        let (v, ng1) = xae_eval_qq(head(args), 0, lenv, g_sync);
        (v, xae_unsync_depth(genv, g_sync, ng1))
    } else {
        xae_raise("quasiquote expects 1 arg")
    }
}

/// Validate pipeline steps before evaluation and keep the final step in tail position.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_thread_d(args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if ((!pairp(args)) || (!al_truthy(&(xae_proper_list_p(args))))) {
        xae_raise("Syntax error: ->> requires at least 1 argument")
    } else if tail(args).is_none() {
        xae_eval_raw_d(head(args), lenv, genv, d)
    } else {
        let _chk = xae_thread_validate_steps(tail(args));
        let (v0, ng1) = xae_eval_nt_d(head(args), lenv, genv, d);
        xae_eval_thread_steps_d(tail(args), v0, lenv, ng1, d)
    }
}

/// Run the evaluator catch boundary with synchronized depth and restore it on return, together with the capability
/// context (a `return-val` may unwind out of a callee that narrowed it).
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_catch_return_d(args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    let g_sync = xae_sync_depth(genv, d);
    let (v, ng1) = xae_eval_catch(args, lenv, g_sync);
    (v, xae_genv_with_caps(xae_unsync_depth(genv, g_sync, ng1), xae_genv_caps(genv)))
}

/// Declare an extern-c binding whose body reports unsupported foreign execution. Every declaration of one binding must
/// name the same C symbol and parameter and return types (the compiler's `xa-ffi-validate-externs-loop` rule), recorded
/// under `__xae_ffi:<name>`, and may not take a generated newtype helper's name.
// local
fn xae_eval_extern_c(args: Val, genv: Val) -> Val {
    if (!(pairp(args) && symbolp(head(args)) && pairp(tail(args)) && stringp(head(tail(args))))) {
        xae_raise("FFI error: malformed extern-c form; expected (extern-c alien-name \"c_sym\" ((p ty) ...) -> ret)")
    } else {
        let aname = head(args);
        let csym = head(tail(args));
        let _rsv = xae_chk_reserved_name(aname);
        let _trm = xae_chk_not_trait_method(aname, xae_genv_structs(genv));
        let key = concat("__xae_ffi:", string_downcase(aname.to_string()));
        let tl = tail(tail(args));
        let sig = vec![
            csym,
            (if (pairp(tl) && pairp(tail(tl)) && pairp(tail(tail(tl)))) { nth(2, tl) } else { None }),
            xae_ffi_param_types((if pairp(tl) { head(tl) } else { None }), None)
        ];
        let prev = al_map_get_or(xae_genv_structs(genv), string_to_symbol(key), None);
        let _dup = if (prev.is_none() || (prev == sig)) {
            true
        } else {
            xae_raise(concat("FFI error: duplicate extern-c binding ", aname.to_string(), " with a different C symbol or signature"))
        };
        let _nth = xae_t21a_chk_extern_name(aname, xae_genv_structs(genv));
        let msg = concat("FFI error: cannot execute extern-c function '", aname.to_string(), "' (\"", csym, "\") in alien-eval interpreter (compile with --out-obj)");
        let clo = xae_make_clo_tr(
            vec![sym("_ffi_args")],
            vec![vec![sym("error"), msg]],
            None,
            genv,
            aname.to_string(),
            None,
            None,
            None,
            None,
            None,
            0
        );
        let ng = xae_env_define_global(aname, clo, genv);
        (aname, xae_genv_with_structs(ng, xae_xat_put(xae_genv_structs(ng), key, sig)))
    }
}

/// The types of an extern-c parameter list `((p ty) ...)`, in order (names do not take part in a signature).
pub fn xae_ffi_param_types(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        xae_ffi_param_types(tail(ps), cons(
            (if (pairp(head(ps)) && pairp(tail(head(ps)))) { head(tail(head(ps))) } else { head(ps) }),
            acc
        ))
    }
}

/// Validate the export-c shape without executing any foreign code.
// local
fn xae_eval_export_c(args: Val, genv: Val) -> Val {
    if (!(pairp(args) && stringp(head(args)) && pairp(tail(args)) && symbolp(head(tail(args))))) {
        xae_raise("FFI error: malformed export-c form; expected (export-c \"c_sym\" alien-fn ((p ty) ...) -> ret)")
    } else {
        (None, genv)
    }
}

/// Validate the constrained-generic check against the current environment.
// local
fn xae_eval_trait_check_form(args: Val, lenv: Val, genv: Val) -> Val {
    xae_tcon_check(
        if (pairp(args) && pairp(head(args)) && pairp(tail(head(args)))) {
            head(tail(head(args)))
        } else {
            None
        },
        lenv,
        genv
    );
    (true, genv)
}

/// Validate match clauses after evaluating the scrutinee and tail-dispatch to the selected arm.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_match_d(args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if (!pairp(args)) {
        xae_raise("match requires a scrutinee expression")
    } else {
        let (scrut, ng1) = xae_eval_nt_d(head(args), lenv, genv, d);
        let cls = tail(args);
        let smap = xae_genv_structs(ng1);
        let mode = if al_truthy(&(xae_t18_typed_match_p(cls, smap))) {
            sym("typed")
        } else {
            xae_is_adt_match_p(cls, smap)
        };
        xae_validate_match_clauses(cls, ng1, mode, xae_t18_lenv_tpset(lenv));
        xae_eval_match_clauses_d(scrut, cls, lenv, ng1, mode, d)
    }
}

/// Dispatch internal builtin names after evaluating operands in order.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_internal_builtin_d(hd: Val, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    let (arg_vals, ng1) = xae_eval_args_d(args, lenv, genv, d);
    let s = hd.to_string();
    xae_dispatch_builtin_d(
        string_to_symbol((&s[8..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
        arg_vals,
        ng1,
        d
    )
}

/// True iff `hd` is neither lexically shadowed in `lenv` nor globally redefined away from its builtin descriptor.
// local
fn xae_unshadowed_builtin_p(hd: Symbol, lenv: Val, genv: Val) -> bool {
    if (xae_lenv_find(hd, lenv)).is_none() {
        {
            let g = al_map_get_or(xae_genv_bindings(genv), hd, None);
            if al_truthy(&(functionp(g))) {
                {
                    let desc = g();
                    (
                        vecp(desc) &&
                        ((desc.len() >= 2) && (al_eq(al_at(desc, 0), sym("xae-builtin")) && al_eq(al_at(desc, 1), hd)))
                    )
                }
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Mask a literal BigInt shift count only when `hd` still resolves to the unshadowed builtin.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_literal_shift_d(hd: Val, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if (pairp(args) &&
        pairp(tail(args)) &&
        tail(tail(args)).is_none() &&
        numberp(head(tail(args))) &&
        (!al_truthy(&(xae_fix61p(head(tail(args)))))) &&
        al_truthy(&(xae_unshadowed_builtin_p(hd, lenv, genv)))) {
        xae_eval_raw_d(vec![hd, head(args), al_mod(head(tail(args)), 64)], lenv, genv, d)
    } else {
        xae_eval_call_slow(hd, args, lenv, genv, d)
    }
}

/// Dense integer jump-table dispatch (codes 1..65 from `genv` slot 19) for all secondary hot builtins and special forms.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_special_code_d(code: i64, hd: Val, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    match code {
        1 => {
            xae_eval_hot_byte_d(hd, args, lenv, genv, d)
        }
        2 => {
            xae_eval_hot_mod_d(hd, args, lenv, genv, d)
        }
        3 => {
            xae_hot_binop(hd(args, lenv, genv, d), _star_, int, xae_b_mul)
        }
        4 => {
            xae_hot_binop(hd(args, lenv, genv, d), _lt_, int, xae_b_lt)
        }
        5 => {
            xae_hot_binop(hd(args, lenv, genv, d), _gt_, int, xae_b_gt)
        }
        6 => {
            xae_hot_binop(hd(args, lenv, genv, d), _lt__eq_, int, xae_b_le)
        }
        7 => {
            xae_hot_binop(hd(args, lenv, genv, d), _gt__eq_, int, xae_b_ge)
        }
        8 => {
            xae_hot_unary(hd(args, lenv, genv, d), a, xae_safe_car(xae_safe_cdr(a, "cadr"), "cadr"))
        }
        9 => {
            xae_hot_unary(hd(args, lenv, genv, d), a, xae_safe_cdr(xae_safe_cdr(a, "cddr"), "cddr"))
        }
        10 => {
            xae_eval_hot_nth_d(hd, args, lenv, genv, d)
        }
        11 => {
            xae_hot_unary(hd(args, lenv, genv, d), a, numberp(a))
        }
        12 => {
            xae_hot_unary(hd(args, lenv, genv, d), a, symbolp(a))
        }
        13 => {
            xae_hot_unary(hd(args, lenv, genv, d), a, pairp(a))
        }
        14 => {
            xae_hot_unary(hd(args, lenv, genv, d), a, stringp(a))
        }
        15 => {
            xae_eval_hot_equal_d(hd, args, lenv, genv, d)
        }
        16 => {
            xae_eval_hot_map_get_d(hd, args, lenv, genv, d)
        }
        17 => {
            xae_eval_hot_map_put_d(hd, args, lenv, genv, d)
        }
        18 => {
            xae_hot_binop(hd(args, lenv, genv, d), fx_star_, fix, xae_b_fx_mul)
        }
        19 => {
            if al_truthy(&(xae_hot_unshadowed_p(genv))) {
                xae_eval_args_d(args, lenv, genv, d)
            } else {
                xae_eval_call_slow(hd, args, lenv, genv, d)
            }
        }
        20 => {
            xae_hot_unary(hd(args, lenv, genv, d), a, a.is_none())
        }
        21 => {
            xae_hot_binary(hd(args, lenv, genv, d), a(b, ng2), (al_eq(a, b), ng2))
        }
        22 => {
            xae_eval_hot_funcall_d(hd, args, lenv, genv, d)
        }
        23 => {
            xae_eval_hot_apply_d(hd, args, lenv, genv, d)
        }
        24 => {
            xae_hot_binop(hd(args, lenv, genv, d), f64_plus_, float, xae_b_f64_add)
        }
        25 => {
            xae_hot_binop(hd(args, lenv, genv, d), f64_, float, xae_b_f64_sub)
        }
        26 => {
            xae_hot_binop(hd(args, lenv, genv, d), fx_gt_, fix, xae_b_fx_gt)
        }
        27 => {
            xae_hot_binop(hd(args, lenv, genv, d), fx_lt__eq_, fix, xae_b_fx_le)
        }
        28 => {
            xae_hot_binop(hd(args, lenv, genv, d), fx_gt__eq_, fix, xae_b_fx_ge)
        }
        29 => {
            if (pairp(args) && tail(args).is_none()) {
                (head(args), genv)
            } else {
                xae_raise("quote expects 1 arg")
            }
        }
        30 => {
            xae_eval_ffi_callback(args)
        }
        31 => {
            xae_eval_par_let_d(args, lenv, genv, d)
        }
        32 => {
            xae_eval_values_d(args, lenv, genv, d)
        }
        33 => {
            xae_eval_bind_d(hd, args, lenv, genv, d)
        }
        34 => {
            xae_eval_seq_d(args, lenv, genv, d)
        }
        35 => {
            xae_eval_with_arena_d(args, lenv, genv, d)
        }
        36 => {
            xae_eval_and_d(args, lenv, genv, d)
        }
        37 => {
            xae_eval_or_d(args, lenv, genv, d)
        }
        38 => {
            xae_eval_cond_clauses_d(args, lenv, genv, d)
        }
        39 => {
            xae_eval_case_d(args, lenv, genv, d)
        }
        40 => {
            xae_eval_lambda_form(args, lenv, genv)
        }
        41 => {
            xae_eval_letstar_d(args, lenv, genv, d)
        }
        42 => {
            xae_eval_future_form(args, lenv, genv)
        }
        43 => {
            xae_eval_quasiquote_d(args, lenv, genv, d)
        }
        44 => {
            xae_raise("unquote (,) outside quasiquote")
        }
        45 => {
            xae_raise("unquote-splicing (,@) outside quasiquote")
        }
        46 => {
            xae_eval_thread_d(args, lenv, genv, d)
        }
        47 => {
            xae_raise(concat("Pure error: Alien is strictly pure; ", hd.to_string(), " is not supported"))
        }
        48 => {
            xae_eval_catch_return_d(args, lenv, genv, d)
        }
        49 => {
            let g_sync = xae_sync_depth(genv, d);
            let (v, ng1) = (if pairp(args) { xae_eval_raw(head(args), lenv, g_sync) } else { (None, g_sync) });
            if al_truthy(&(xae_genv_barrier(ng1))) {
                xae_raise("return-val outside catch-return")
            } else {
                return vec![xae_ret_sentinel, v, ng1];
            }
        }
        50 => {
            xae_check_sym_list(args, "export");
            (None, genv)
        }
        51 => {
            xae_eval_nontop_decl_d(hd, args, lenv, genv, d)
        }
        52 => {
            xae_t18b_eval_pack_dyn_d(args, lenv, genv, d)
        }
        53 => {
            xae_eval_trait_check_form(args, lenv, genv)
        }
        54 => {
            xae_t12e_eval_ref_all_d(args, lenv, genv, d)
        }
        55 => {
            xae_t21a_eval_nt_ok_p(args, lenv, genv, d)
        }
        56 => {
            if (al_truthy(&(xae_lenv_find(hd, lenv))) || (al_at(genv, 0)).contains_key(hd)) {
                xae_eval_call_slow(hd, args, lenv, genv, d)
            } else if (pairp(args) && pairp(tail(args))) {
                xae_raise("newtype: a newtype declaration is only allowed at top level or directly inside a module")
            } else {
                xae_eval_nontop_decl_d(hd, args, lenv, genv, d)
            }
        }
        57 => {
            xae_eval_match_d(args, lenv, genv, d)
        }
        58 => {
            xae_eval_recv_match_d(args, lenv, (if al_eq(al_at(genv, 17), sym("plain-maps")) { map_put(genv, 17, None) } else { genv }), d)
        }
        59 => {
            xae_t18_eval_some_d(string_downcase(hd.to_string()), args, lenv, genv, d)
        }
        60 => {
            xae_t18_eval_ifmatch_d(string_downcase(hd.to_string()), args, lenv, genv, d)
        }
        61 => {
            xae_raise("Module error: module must be at top level")
        }
        62 => {
            xae_raise("Module error: (import ...) is only allowed at top level or inside (module ...)")
        }
        63 => {
            (apply(vec, args), genv)
        }
        64 => {
            xae_eval_internal_builtin_d(hd, args, lenv, genv, d)
        }
        65 => {
            xae_eval_literal_shift_d(hd, args, lenv, genv, d)
        }
        _ => {
            xae_eval_call_slow(hd, args, lenv, genv, d)
        }
    }
}

/// Dispatches the top 12 hottest forms inline and routes all other symbols in O(1) via `genv` slot 19 jump table.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_special_d(hd: Val, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    let __xar_case_k = hd;
    if __xar_case_k == sym("if") {
        xae_eval_if_d(args, lenv, genv, d)
    } else if __xar_case_k == sym("=") {
        xae_hot_binop(hd(args, lenv, genv, d), _eq_, int, xae_b_num_eq)
    } else if __xar_case_k == sym("-") {
        xae_hot_binop(hd(args, lenv, genv, d), _wild, int, xae_b_sub)
    } else if __xar_case_k == sym("+") {
        xae_eval_hot_add_d(hd, args, lenv, genv, d)
    } else if __xar_case_k == sym("let") {
        xae_eval_let_d(args, lenv, genv, d)
    } else if __xar_case_k == sym("fx+") {
        xae_hot_binop(hd(args, lenv, genv, d), fx_plus_, fix, xae_b_fx_add)
    } else if __xar_case_k == sym("fx-") {
        xae_hot_binop(hd(args, lenv, genv, d), fx_, fix, xae_b_fx_sub)
    } else if __xar_case_k == sym("fx=") {
        xae_hot_binop(hd(args, lenv, genv, d), fx_eq_, fix, xae_b_fx_eq)
    } else if __xar_case_k == sym("fx<") {
        xae_hot_binop(hd(args, lenv, genv, d), fx_lt_, fix, xae_b_fx_lt)
    } else if __xar_case_k == sym("fx<=") {
        xae_hot_binop(hd(args, lenv, genv, d), fx_lt__eq_, fix, xae_b_fx_le)
    } else if __xar_case_k == sym("cons") {
        xae_hot_binary(hd(args, lenv, genv, d), a(b, ng2), (cons(a, b), ng2))
    } else if __xar_case_k == sym("car") {
        xae_hot_unary(hd(args, lenv, genv, d), a, xae_safe_car(a, "car"))
    } else if __xar_case_k == sym("cdr") {
        xae_hot_unary(hd(args, lenv, genv, d), a, xae_safe_cdr(a, "cdr"))
    } else {
        let code = al_map_get_or(al_at(genv, 19), hd, 0);
        if (code == 0) {
            xae_eval_call_slow(hd, args, lenv, genv, d)
        } else {
            xae_eval_special_code_d(code, hd, args, lenv, genv, d)
        }
    }
}

/// Short-circuiting logical conjunction threading unboxed depth `d` and preserving tail position on the final form.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_and_d(args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if args.is_none() {
        (true, genv)
    } else if tail(args).is_none() {
        xae_eval_raw_d(head(args), lenv, genv, d)
    } else {
        let (v, ng) = xae_eval_nt_d(head(args), lenv, genv, d);
        if v.is_none() {
            (None, ng)
        } else {
            xae_eval_and_d(tail(args), lenv, ng, d)
        }
    }
}

/// Short-circuiting logical disjunction threading unboxed depth `d` and preserving tail position on the final form.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_or_d(args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if args.is_none() {
        (None, genv)
    } else if tail(args).is_none() {
        xae_eval_raw_d(head(args), lenv, genv, d)
    } else {
        let (v, ng) = xae_eval_nt_d(head(args), lenv, genv, d);
        if al_truthy(&(v)) {
            (v, ng)
        } else {
            xae_eval_or_d(tail(args), lenv, ng, d)
        }
    }
}

/// Evaluates cond clauses sequentially with explicit unboxed depth `d` and tail-position body evaluation.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_cond_clauses_d(cls: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if cls.is_none() {
        (None, genv)
    } else if pairp(cls) {
        let cl = head(cls);
        if (!pairp(cl)) {
            xae_raise("Empty cond clause")
        } else {
            let tst = head(cl);
            let body = tail(cl);
            if (symbolp(tst) && al_truthy(&(xae_cond_default_p(tst, lenv, genv)))) {
                if body.is_none() {
                    (true, genv)
                } else {
                    xae_eval_seq_d(body, lenv, genv, d)
                }
            } else {
                let (cv, ng) = xae_eval_nt_d(tst, lenv, genv, d);
                if al_truthy(&(cv)) {
                    if body.is_none() {
                        (cv, ng)
                    } else {
                        xae_eval_seq_d(body, lenv, ng, d)
                    }
                } else {
                    xae_eval_cond_clauses_d(tail(cls), lenv, ng, d)
                }
            }
        }
    } else {
        xae_raise("Malformed cond clauses")
    }
}

/// Converts a parsed vector literal #(e0 ...) into a proper list of elements for AOT-parity case datum lists.
pub fn xae_vec_to_list(v: Vec<Val>, i: i64, n: i64, acc: Vec<Val>) -> Vec<Val> {
    if (i >= n) {
        reverse(acc)
    } else {
        xae_vec_to_list(v, al_wrap((i + 1)), n, cons(al_at(v, i), acc))
    }
}

/// Dispatches case clauses in order with explicit unboxed depth `d` and tail-position body evaluation.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_case_clauses_d(key: Val, cls: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if cls.is_none() {
        (None, genv)
    } else if pairp(cls) {
        let cl = head(cls);
        if (!pairp(cl)) {
            xae_raise("Empty or malformed case clause")
        } else {
            let chd0 = head(cl);
            let chd = if al_truthy(&(xae_vecp(chd0))) {
                cons(sym("__xa_vec_lit"), xae_vec_to_list(chd0, 0, chd0.len(), None))
            } else {
                chd0
            };
            let cbody = tail(cl);
            let hit = (if (al_eq(chd, sym("else")) || al_eq(chd, true)) { true } else { (if al_truthy(&(xae_case_float_key_p(chd))) { xae_raise("Float literal not allowed as a case key (case keys are symbols, integers and strings; compare floats with f64= in an if)") } else { (if pairp(chd) { xae_case_match_list(key, xae_case_check_datums(chd)) } else { (if chd.is_none() { None } else { xae_equal(key, chd) }) }) }) });
            if al_truthy(&(hit)) {
                if cbody.is_none() {
                    (None, genv)
                } else {
                    xae_eval_seq_d(cbody, lenv, genv, d)
                }
            } else {
                xae_eval_case_clauses_d(key, tail(cls), lenv, genv, d)
            }
        }
    } else {
        xae_raise("Malformed case clauses")
    }
}

/// Evaluates quasiquoted vector elements at nesting depth, handling ,@ splicing at depth 0.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_qq_vec_loop(v: Val, i: Val, n: Val, depth: Val, lenv: Val, genv: Val, acc: Val) -> Val {
    if (i >= n) {
        (apply(vec, reverse(acc)), genv)
    } else {
        let el = al_at(v, i);
        if ((depth == 0) && pairp(el) && al_eq(head(el), sym("unquote-splicing"))) {
            if (!(pairp(tail(el)) && tail(tail(el)).is_none())) {
                xae_raise("Malformed unquote-splicing: expects 1 argument")
            } else {
                let (sp, ng1) = xae_eval_nt(head(tail(el)), lenv, genv);
                xae_check_proper_list(sp, "unquote-splicing");
                xae_eval_qq_vec_loop(v, al_wrap((i + 1)), n, depth, lenv, ng1, append(reverse(sp), acc))
            }
        } else {
            let (ev, ng1) = xae_eval_qq(el, depth, lenv, genv);
            xae_eval_qq_vec_loop(v, al_wrap((i + 1)), n, depth, lenv, ng1, cons(ev, acc))
        }
    }
}

/// Evaluates quasiquoted __xa_vec_lit element list at nesting depth, handling ,@ splicing at depth 0.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_qq_veclit_loop(xs: Val, depth: Val, lenv: Val, genv: Val, acc: Val) -> Val {
    if xs.is_none() {
        (apply(vec, reverse(acc)), genv)
    } else if (!pairp(xs)) {
        xae_raise("Malformed vector literal")
    } else {
        let el = head(xs);
        let rest = tail(xs);
        if ((depth == 0) && pairp(el) && al_eq(head(el), sym("unquote-splicing"))) {
            if (!(pairp(tail(el)) && tail(tail(el)).is_none())) {
                xae_raise("Malformed unquote-splicing: expects 1 argument")
            } else {
                let (sp, ng1) = xae_eval_nt(head(tail(el)), lenv, genv);
                xae_check_proper_list(sp, "unquote-splicing");
                xae_eval_qq_veclit_loop(rest, depth, lenv, ng1, append(reverse(sp), acc))
            }
        } else {
            let (ev, ng1) = xae_eval_qq(el, depth, lenv, genv);
            xae_eval_qq_veclit_loop(rest, depth, lenv, ng1, cons(ev, acc))
        }
    }
}

/// Evaluates quasiquote templates tracking nesting depth for nested `, ,, and ,@ forms and vector literals.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_qq(form: Val, depth: Val, lenv: Val, genv: Val) -> Val {
    if vecp(form) {
        xae_eval_qq_vec_loop(form, 0, form.len(), depth, lenv, genv, None)
    } else if (!pairp(form)) {
        (form, genv)
    } else {
        let hd = head(form);
        let tl = tail(form);
        if al_eq(hd, sym("__xa_vec_lit")) {
            xae_eval_qq_veclit_loop(tl, depth, lenv, genv, None)
        } else if al_eq(hd, sym("unquote")) {
            if (!(pairp(tl) && tail(tl).is_none())) {
                xae_raise("Malformed unquote: expects 1 argument")
            } else if (depth == 0) {
                xae_eval_nt(head(tl), lenv, genv)
            } else {
                let (v, ng) = xae_eval_qq(head(tl), al_wrap((depth - 1)), lenv, genv);
                (vec![sym("unquote"), v], ng)
            }
        } else if al_eq(hd, sym("unquote-splicing")) {
            if (!(pairp(tl) && tail(tl).is_none())) {
                xae_raise("Malformed unquote-splicing: expects 1 argument")
            } else if (depth == 0) {
                xae_raise("unquote-splicing (,@) only valid inside list quasiquote")
            } else {
                let (v, ng) = xae_eval_qq(head(tl), al_wrap((depth - 1)), lenv, genv);
                (vec![sym("unquote-splicing"), v], ng)
            }
        } else if al_eq(hd, sym("quasiquote")) {
            if (!(pairp(tl) && tail(tl).is_none())) {
                xae_raise("Malformed quasiquote: expects 1 argument")
            } else {
                let (v, ng) = xae_eval_qq(head(tl), al_wrap((depth + 1)), lenv, genv);
                (vec![sym("quasiquote"), v], ng)
            }
        } else if ((depth == 0) && pairp(hd) && al_eq(head(hd), sym("unquote-splicing"))) {
            if (!(pairp(tail(hd)) && tail(tail(hd)).is_none())) {
                xae_raise("Malformed unquote-splicing: expects 1 argument")
            } else {
                let (sp, ng1) = xae_eval_nt(head(tail(hd)), lenv, genv);
                xae_check_proper_list(sp, "unquote-splicing");
                let (rest, ng2) = xae_eval_qq(tl, 0, lenv, ng1);
                (append(sp, rest), ng2)
            }
        } else {
            let (a, ng1) = xae_eval_qq(hd, depth, lenv, genv);
            let (d, ng2) = xae_eval_qq(tl, depth, lenv, ng1);
            (cons(a, d), ng2)
        }
    }
}

/// Returns true iff a value is nil or a nil-terminated pair chain.
pub fn xae_proper_list_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        xae_proper_list_p(tail(xs))
    } else {
        None
    }
}

/// Rejects special forms and reserved keywords as ->> thread-last step heads for compiler parity.
pub fn xae_thread_bad_head_p(hn: Val) -> Val {
    (
        (hn == "quote") ||
        (
            (hn == "quasiquote") ||
            (
                (hn == "unquote") ||
                (
                    (hn == "unquote-splicing") ||
                    (
                        (hn == "defmacro") ||
                        (
                            (hn == "__xa_vec_lit") ||
                            (
                                (hn == "if") ||
                                (
                                    (hn == "cond") ||
                                    (
                                        (hn == "case") ||
                                        (
                                            (hn == "match") ||
                                            (
                                                (hn == "recv-match") ||
                                                (
                                                    (hn == "if-some") ||
                                                    (
                                                        (hn == "when-some") ||
                                                        (
                                                            (hn == "if-match") ||
                                                            (
                                                                (hn == "when-match") ||
                                                                (
                                                                    (hn == "let") ||
                                                                    (
                                                                        (hn == "let*") ||
                                                                        (
                                                                            (hn == "par-let") ||
                                                                            (
                                                                                (hn == "mv-let") ||
                                                                                (
                                                                                    (hn == "bind") ||
                                                                                    (
                                                                                        (hn == "lambda") ||
                                                                                        (
                                                                                            (hn == "progn") ||
                                                                                            (
                                                                                                (hn == "and") ||
                                                                                                (
                                                                                                    (hn == "or") ||
                                                                                                    (
                                                                                                        (hn == "def") ||
                                                                                                        (
                                                                                                            (hn == "defun") ||
                                                                                                            (
                                                                                                                (hn == "def-") ||
                                                                                                                (
                                                                                                                    (hn == "defun-local") ||
                                                                                                                    (
                                                                                                                        (hn == "struct") ||
                                                                                                                        (
                                                                                                                            (hn == "defstruct") ||
                                                                                                                            (
                                                                                                                                (hn == "data") ||
                                                                                                                                (
                                                                                                                                    (hn == "newtype") ||
                                                                                                                                    (
                                                                                                                                        (hn == "module") ||
                                                                                                                                        (
                                                                                                                                            (hn == "trait") ||
                                                                                                                                            (
                                                                                                                                                (hn == "impl") ||
                                                                                                                                                (
                                                                                                                                                    (hn == "pack-dyn") ||
                                                                                                                                                    (
                                                                                                                                                        (hn == "import") ||
                                                                                                                                                        (
                                                                                                                                                            (hn == "export") ||
                                                                                                                                                            (
                                                                                                                                                                (hn == "setq") ||
                                                                                                                                                                (
                                                                                                                                                                    (hn == "defvar") ||
                                                                                                                                                                    (
                                                                                                                                                                        (hn == "while") ||
                                                                                                                                                                        (
                                                                                                                                                                            (hn == "with-arena") ||
                                                                                                                                                                            (
                                                                                                                                                                                (hn == "catch-return") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (hn == "return-val") ||
                                                                                                                                                                                    ((hn == "values") || ((hn == "future") || ((hn == "map") || (hn == "->>"))))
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

/// Validates that a single ->> pipeline step is a callable symbol or proper list with an allowed head.
pub fn xae_thread_validate_step(step: Val) -> Val {
    if symbolp(step) {
        if (step.is_none() || al_truthy(&(xae_thread_bad_head_p(string_downcase(step.to_string()))))) {
            xae_raise(concat("Invalid ->> step: ", xae_format_sexp(step)))
        } else {
            true
        }
    } else if (pairp(step) && al_truthy(&(xae_proper_list_p(step)))) {
        let shd = head(step);
        if (pairp(shd) ||
            (symbolp(shd) &&
                (!shd.is_none()) &&
                (!al_truthy(&(xae_thread_bad_head_p(string_downcase(shd.to_string()))))))) {
            true
        } else {
            xae_raise(concat("Invalid ->> step: ", xae_format_sexp(step)))
        }
    } else {
        xae_raise(concat("Invalid ->> step: ", xae_format_sexp(step)))
    }
}

/// Validates every step in a ->> pipeline before evaluating its seed expression.
pub fn xae_thread_validate_steps(steps: Val) -> Val {
    if steps.is_none() {
        true
    } else {
        xae_thread_validate_step(head(steps));
        xae_thread_validate_steps(tail(steps))
    }
}

/// Rewrites one ->> step by appending the quoted prior result as its final argument.
pub fn xae_thread_build_step(step: Val, val: Val) -> Val {
    let _chk = xae_thread_validate_step(step);
    let qval = vec![sym("quote"), val];
    if symbolp(step) {
        vec![step, qval]
    } else {
        append(step, vec![qval])
    }
}

/// Evaluates a ->> pipeline step-by-step with explicit unboxed depth `d`, preserving tail position on the final step.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_thread_steps_d(steps: Val, val: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if tail(steps).is_none() {
        xae_eval_raw_d(xae_thread_build_step(head(steps), val), lenv, genv, d)
    } else {
        let (nv, ng1) = xae_eval_nt_d(xae_thread_build_step(head(steps), val), lenv, genv, d);
        xae_eval_thread_steps_d(tail(steps), nv, lenv, ng1, d)
    }
}

/// Core tail-position expression evaluator threading unboxed depth `d` with inline 2-frame lexical hit fast path.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_raw_d(expr: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if symbolp(expr) {
        if (pairp(lenv) && al_eq(head(head(lenv)), expr)) {
            (tail(head(lenv)), genv)
        } else if (pairp(lenv) && pairp(tail(lenv)) && al_eq(head(head(tail(lenv))), expr)) {
            (tail(head(tail(lenv))), genv)
        } else {
            let v = xae_env_lookup(expr, lenv, genv);
            ((if al_truthy(&(functionp(v))) { xae_chk_not_trait_value(expr, v) } else { v }), genv)
        }
    } else if (!pairp(expr)) {
        (expr, genv)
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if symbolp(hd) {
            xae_eval_special_d(hd, args, lenv, genv, d)
        } else {
            let (fn_, ng1) = xae_eval_nt_d(hd, lenv, genv, d);
            let (arg_vals, ng2) = xae_eval_args_d(args, lenv, ng1, d);
            xae_apply_tail_d(fn_, arg_vals, ng2, d)
        }
    }
}

/// Core tail-position expression evaluator returning raw values (including multi-value envelopes) and updated genv.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_raw(expr: Val, lenv: Val, genv: Val) -> Val {
    xae_eval_raw_d(expr, lenv, genv, xae_genv_depth(genv))
}

/// Evaluates a top-level progn body sequentially, dispatching nested top-level type declarations via xae-eval.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_top_progn(forms: Val, genv: Val, last: Val) -> Val {
    if forms.is_none() {
        (last, genv)
    } else {
        let (v, ng) = xae_eval(head(forms), genv);
        xae_eval_top_progn(tail(forms), ng, v)
    }
}

/// Whether `hd` heads a definition, struct, data, trait, impl or FFI declaration, which only top level declares.
pub fn xae_top_decl_head_p(hd: Val) -> bool {
    let __xar_case_k = hd;
    if __xar_case_k == sym("defun") || __xar_case_k == sym("defun-local") || __xar_case_k == sym("def") || __xar_case_k == sym("def-") || __xar_case_k == sym("extern-c") || __xar_case_k == sym("export-c") || __xar_case_k == sym("defstruct") || __xar_case_k == sym("struct") || __xar_case_k == sym("data") || __xar_case_k == sym("trait") || __xar_case_k == sym("impl") {
        true
    } else {
        None
    }
}

/// Runs a top-level declaration (`xae-top-decl-head-p`) with its handler.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_top_decl(hd: Val, args: Val, genv: Val) -> Val {
    let __xar_case_k = hd;
    if __xar_case_k == sym("defun") || __xar_case_k == sym("defun-local") || __xar_case_k == sym("def") || __xar_case_k == sym("def-") {
        xae_eval_def_form(args, None, genv)
    } else if __xar_case_k == sym("extern-c") {
        xae_eval_extern_c(args, genv)
    } else if __xar_case_k == sym("export-c") {
        xae_eval_export_c(args, genv)
    } else if __xar_case_k == sym("defstruct") || __xar_case_k == sym("struct") {
        xae_eval_defstruct(args, genv)
    } else if __xar_case_k == sym("data") {
        xae_eval_data(args, genv)
    } else if __xar_case_k == sym("trait") {
        xae_eval_trait(args, genv)
    } else {
        xae_eval_impl(args, genv)
    }
}

/// A declaration head below top level declares nothing: the compiler reads the form as a call, so a local or global
/// function of that name is called and an unbound head raises the compiler's own diagnostic.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_nontop_decl_d(hd: Val, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if (al_truthy(&(xae_lenv_find(hd, lenv))) || xae_genv_bindings(genv).contains_key(hd)) {
        xae_eval_call_slow(hd, args, lenv, genv, d)
    } else {
        xae_raise(concat("Unbound variable: ", hd.to_string()))
    }
}

/// Top-level single-value expression evaluator in an empty lexical environment, dispatching top-level declarations.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval(expr: Val, genv: Val) -> Val {
    if (pairp(expr) && symbolp(head(expr)) && al_eq(head(expr), sym("type"))) {
        xae_eval_type(tail(expr), genv)
    } else if (pairp(expr) &&
        symbolp(head(expr)) &&
        al_eq(head(expr), sym("progn")) &&
        al_truthy(&(xae_proper_list_p(expr)))) {
        xae_eval_top_progn(tail(expr), genv, None)
    } else if (pairp(expr) && symbolp(head(expr)) && al_truthy(&(xae_top_decl_head_p(head(expr))))) {
        xae_eval_top_decl(head(expr), tail(expr), genv)
    } else {
        let smap = xae_genv_structs(genv);
        if ((!al_truthy(&(xae_xat_decl_head_p(expr)))) &&
            ((!smap.get(sym("__xat_any_gen")).is_none()) || (!smap.get(sym("__xat_any_trait")).is_none()))) {
            xae_xat_audit_form(expr, HashMap::new(), smap, None);
        } else {
            "";
        }
        xae_eval_nt(expr, None, genv)
    }
}

/// True for an exact borrow head name (lowercased), never a prefix: `&rest` and `&open` are not borrows.
pub fn xae_t18c_bor_head_p(s: String) -> bool {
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
}

/// The base type of a borrow type (`(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`); any other type unchanged.
pub fn xae_t18c_erase_type(ty: Val) -> Val {
    if (symbolp(ty) &&
        (!ty.is_none()) &&
        al_truthy(&(xae_t18c_bor_head_p(string_downcase(ty.to_string()))))) {
        string_to_symbol((&ty.to_string()[1..ty.to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if (pairp(ty) &&
        symbolp(head(ty)) &&
        (!head(ty).is_none()) &&
        al_truthy(&(xae_t18c_bor_head_p(string_downcase(head(ty).to_string()))))) {
        cons(
            string_to_symbol((&head(ty).to_string()[1..head(ty).to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
            tail(ty)
        )
    } else {
        ty
    }
}

/// A parameter list with the top-level type of every `(name Type ...)` parameter erased.
pub fn xae_t18c_erase_params(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        xae_rev_append_tail(acc, ps)
    } else {
        let p = head(ps);
        xae_t18c_erase_params(tail(ps), cons(
            if (pairp(p) && pairp(tail(p))) {
                cons(head(p), cons(xae_t18c_erase_type(head(tail(p))), tail(tail(p))))
            } else {
                p
            },
            acc
        ))
    }
}

/// Reverses `acc` in front of an (improper) tail.
pub fn xae_rev_append_tail(acc: Val, tail_2: Val) -> Val {
    if acc.is_none() {
        tail_2
    } else {
        xae_rev_append_tail(tail(acc), cons(head(acc), tail_2))
    }
}

/// One top-level form with borrow parameter types erased: a `def` / `def-` (or long-form alias) has its parameter list
/// rewritten, a `(module ...)` has its body rewritten, anything else is unchanged.
pub fn xae_t18c_erase_form(f: Val) -> Val {
    if (!(pairp(f) && symbolp(head(f)) && (!head(f).is_none()) && pairp(tail(f)))) {
        f
    } else {
        let h = string_downcase(head(f).to_string());
        if (((h == "def") || (h == "def-") || (h == "defun") || (h == "defun-local")) &&
            pairp(tail(tail(f)))) {
            cons(
                head(f),
                cons(head(tail(f)), cons(xae_t18c_erase_params(head(tail(tail(f))), None), tail(tail(tail(f)))))
            )
        } else if (h == "module") {
            cons(head(f), cons(head(tail(f)), xae_t18c_erase_forms(tail(tail(f)), None)))
        } else {
            f
        }
    }
}

/// Every top-level form with borrow parameter types erased (`xae-eval-program` runs it first).
pub fn xae_t18c_erase_forms(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        xae_rev_append_tail(acc, forms)
    } else {
        xae_t18c_erase_forms(tail(forms), cons(xae_t18c_erase_form(head(forms)), acc))
    }
}

/// Wave-T18 evaluator suite ("t18c"): `&` borrow parameters (top level, `def-`, inside a module, `&record`) are
/// validated, erased and evaluated with value semantics, including a lent value read after an update of its owner.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_test_t18c() -> Val {
    xae_assert_run(
        "t18c-borrow-params",
        "(def rd ((v (&vec i64)) (s &strbuf) (m (&map str i64)) (p &i64-vec)) -> i64\n         (+ (len v) (+ (strbuf-len s) (+ (map-get-or m \"k\" 0) (i64-vec-ref p 0)))))\n       (def- two ((a (&vec i64)) (b (&vec i64))) -> i64 (+ (len a) (len b)))\n       (module mb (export run) (def run ((r (&record (:a i64)))) -> i64 (get r ':a)))\n       (import mb :as m)\n       (let* ((v (vec 1 2 3)) (n (rd v (strbuf-push-str! (strbuf-new 4) \"ab\") (map \"k\" 5) (i64-vec-make 2 7)))\n              (w (vec-set v 0 9)))\n         (list n (two v w) (at v 0) (at w 0) (m/run (map ':a 4))))",
        vec![17, 6, 1, 9, 4],
        xae_make_env()
    )
}

