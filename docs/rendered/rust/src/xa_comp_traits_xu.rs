// [Alien pure view (rust) | 114 fns, 0 structs | 0 effectful]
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

/// Name of the template one default method of a trait is published under: the shared naming contract's z-encoded
/// trait and method base name, in the reserved `__xat_` namespace no source definition can take.
pub fn xa_trxu_tdef_name(tlow: Val, m: Val) -> Val {
    concat("__xat_tdef_", concat(xa_tr_zenc(tlow), concat("_", xa_tr_zenc(xa_tr_base_name(string_downcase(m))))))
}

/// Tests whether a lowered name is a default-method template.
pub fn xa_trxu_tdef_name_p(nm: Val) -> Val {
    (
        stringp(nm) &&
        (
            (nm.len() > 11) &&
            ((&nm[0..11] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xat_tdef_")
        )
    )
}

/// Tests whether a head names a parameterized-impl transport record or its refusal.
pub fn xa_trxu_pimpl_head_p(h: Val) -> Val {
    xa_str_in(h, "__xa_pimpl_meta", "__xa_pimpl_none")
}

/// Tests whether a head names a default-method transport record or its refusal.
pub fn xa_trxu_tdef_head_p(h: Val) -> Val {
    xa_str_in(h, "__xa_tdef_meta", "__xa_tdef_none")
}

/// Records the variant field types of a sibling ADT from its `__xa_data_meta` (`vf:` entries, as a local `data`
/// declaration does): slot 3 names each variant's fields, slot 6 keeps their raw types under the slot 5 type
/// parameters. Pass B then types a sibling's variant arguments and wraps its nullary `(C)` at an expected instance
/// (`xa-trdyn-null-wrap`); the checker still proves the callee a generated constructor. No `acc:` entry is added: a
/// sibling accessor's result is instantiated from its interface stub (`xa-trxu-xf-ty`), never read as an open `a`.
pub fn xa_trxu_seed_vfields(f: Val, tlow: Val, ctx: Val) -> Val {
    let vs = xa_nth_safe(3, f);
    let raws = xa_nth_safe(6, f);
    let tps = xa_nth_safe(5, f);
    if (pairp(vs).is_none() ||
        pairp(raws).is_none() ||
        xa_asm_proper_list_p(tps).is_none() ||
        xa_trxu_strs_p(tps).is_none()) {
        ctx
    } else {
        xa_trxu_note_vfields(tlow, xa_trxu_meta_vdecls(vs, raws, None), xa_tr_low_list(tps, None), ctx)
    }
}

/// `vf:<variant>` field records of rebuilt sibling variant declarations `(C (field T) ...)`.
pub fn xa_trxu_note_vfields(tlow: Val, vds: Val, tvs: Val, ctx: Val) -> Val {
    if vds.is_none() {
        ctx
    } else {
        xa_trxu_note_vfields(tlow, tail(vds), tvs, xa_trmp_note_fields(
            concat("vf:", string_downcase(head(head(vds)).to_string())),
            tlow,
            tvs,
            tail(head(vds)),
            ctx
        ))
    }
}

/// Variant declarations `(C (field T) ...)` rebuilt from a data meta's descriptors `("c" tag (field ...) ...)` and raw
/// variants `("c" T ...)`, pairing them by name; a variant whose field names and types disagree in count is skipped.
pub fn xa_trxu_meta_vdecls(vs: Val, raws: Val, acc: Val) -> Val {
    if (pairp(vs).is_none() || pairp(raws).is_none()) {
        reverse(acc)
    } else {
        let v = head(vs);
        let r = head(raws);
        let ok = if pairp(v) {
            if stringp(head(v)) {
                if pairp(tail(v)) {
                    if pairp(r) {
                        if stringp(head(r)) {
                            if (head(v) == head(r)) {
                                if al_truthy(&(xa_asm_proper_list_p(xa_nth_safe(2, v)))) {
                                    if al_truthy(&(xa_asm_proper_list_p(tail(r)))) {
                                        (xa_list_len(xa_nth_safe(2, v)) == xa_list_len(tail(r)))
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
        xa_trxu_meta_vdecls(tail(vs), tail(raws), if al_truthy(&(ok)) {
            cons(cons(string_to_symbol(head(v)), xa_trxu_zip_fields(xa_nth_safe(2, v), tail(r), None)), acc)
        } else {
            acc
        })
    }
}

/// `(name type)` field entries from parallel name and raw type lists.
pub fn xa_trxu_zip_fields(ns: Val, ts: Val, acc: Val) -> Val {
    if (ns.is_none() || ts.is_none()) {
        reverse(acc)
    } else {
        xa_trxu_zip_fields(tail(ns), tail(ts), cons(vec![head(ns), head(ts)], acc))
    }
}

/// Tests whether a metadata form is any Wave-T18E transport record.
pub fn xa_trxu_meta_p(m: Val) -> Val {
    let h = xa_mpat_hn(m);
    al_or(xa_trxu_pimpl_head_p(h), || xa_trxu_tdef_head_p(h))
}

/// Lowercase names of the traits a unit declares at its top level (module flattening already ran).
pub fn xa_trxu_own_traits(forms: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        reverse(acc)
    } else if (pairp(head(forms)) &&
        symbolp(head(head(forms))) &&
        (xa_mpat_hn(head(forms)) == "trait") &&
        pairp(tail(head(forms))) &&
        pairp(nth(1, head(forms))) &&
        symbolp(head(nth(1, head(forms)))) &&
        (!((head(nth(1, head(forms)))).is_none()))) {
        xa_trxu_own_traits(tail(forms), cons(string_downcase((head(nth(1, head(forms)))).to_string()), acc))
    } else {
        xa_trxu_own_traits(tail(forms), acc)
    }
}

/// Pass A result `(forms . ctx)` extended with one default-method template per defaulted method of every trait the
/// unit declares, and the `" ?tdefs"` list `((trait method template) ...)` the template planner reads back.
pub fn xa_trxu_pass_a_post(forms: Val, r: Val) -> Val {
    let ts = xa_trxu_own_traits(forms, None);
    if ts.is_none() {
        r
    } else {
        let tr = xa_trxu_tdef_traits(ts, tail(r), None, None);
        if head(tr).is_none() {
            r
        } else {
            cons(xa_append_fast(head(r), head(tr)), xa_avl_put(" ?tdefs", tail(tr), tail(r)))
        }
    }
}

/// Walks the declared traits: `(templates . infos)`.
pub fn xa_trxu_tdef_traits(ts: Val, ctx: Val, defs: Val, infos: Val) -> Val {
    if ts.is_none() {
        cons(reverse(defs), reverse(infos))
    } else {
        let trec = xa_trmp_trec(head(ts), ctx);
        let r = if trec.is_none() {
            cons(defs, infos)
        } else {
            xa_trxu_tdef_methods(nth(2, trec), head(ts), trec, defs, infos)
        };
        xa_trxu_tdef_traits(tail(ts), ctx, head(r), tail(r))
    }
}

/// Adds the template of each defaulted method record of one trait.
pub fn xa_trxu_tdef_methods(recs: Val, tlow: Val, trec: Val, defs: Val, infos: Val) -> Val {
    if recs.is_none() {
        cons(defs, infos)
    } else if (xa_nth_safe(7, head(recs))).is_none() {
        xa_trxu_tdef_methods(tail(recs), tlow, trec, defs, infos)
    } else {
        let m = xa_tr_base_name(nth(0, head(recs)));
        let nm = xa_trxu_tdef_name(tlow, m);
        xa_trxu_tdef_methods(tail(recs), tlow, trec, cons(xa_trxu_tdef_def(nm, tlow, trec, head(recs)), defs), cons(vec![tlow, m, nm], infos))
    }
}

/// The default-method template of one method record: a constrained generic over the trait's own parameters (`(a T)`
/// for one parameter, `a b :where (T a b)` for several or when the trait declares effect parameters, which then
/// follow its type parameters, `a !e :where (T a !e)`, as rule 10 requires), with the method's parameters, return
/// type, capability clause, `requires`/`ensures` clauses and body exactly as the trait declares them.
pub fn xa_trxu_tdef_def(nm: Val, tlow: Val, trec: Val, mrec: Val) -> Val {
    let tps = xa_trmp_trec_tps(trec);
    let eps = xa_tref_trec_eps(trec);
    let vs = xa_append_fast(xa_mac_strs_to_syms(tps, None), xa_mac_strs_to_syms(eps, None));
    let hdr = if (tail(tps).is_none() && eps.is_none()) {
        vec![string_to_symbol(nm), vec![string_to_symbol(head(tps)), string_to_symbol(tlow)]]
    } else {
        xa_append_fast(
            cons(string_to_symbol(nm), vs),
            vec![string_to_symbol(":where"), cons(string_to_symbol(tlow), vs)]
        )
    };
    let ps = xa_tr_default_params(nth(2, mrec), None, None, None);
    let cap = xa_tr_default_caps(nth(4, mrec));
    let body = xa_append_fast(xa_tr_carry_ctrs(xa_nth_safe(6, mrec), None, None), nth(7, mrec));
    let tail_2 = (if cap.is_none() { body } else { cons(cap, body) });
    cons(sym("defun"), cons(hdr, cons(ps, cons(sym("->"), cons(nth(3, mrec), tail_2)))))
}

/// Drops the default-method templates from a unit's forms before its own Pass B: they exist only to be published
/// (and planned), never compiled or checked in the declaring unit, whose impls inherit defaults through Pass A.
pub fn xa_trxu_drop_tdefs(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_trxu_tdef_name_p(xa_tgx_def_name(xa_tgx_unwrap(head(forms)))))) {
        xa_trxu_drop_tdefs(tail(forms), acc)
    } else {
        xa_trxu_drop_tdefs(tail(forms), cons(head(forms), acc))
    }
}

/// Tests whether any form of a list is a default-method template.
pub fn xa_trxu_has_tdefs_p(forms: Val) -> Val {
    if forms.is_none() {
        None
    } else if al_truthy(&(xa_trxu_tdef_name_p(xa_tgx_def_name(xa_tgx_unwrap(head(forms)))))) {
        true
    } else {
        xa_trxu_has_tdefs_p(tail(forms))
    }
}

/// Forms without default-method templates, sharing the input list when it holds none.
pub fn xa_trxu_strip_tdefs(forms: Val) -> Val {
    if al_truthy(&(xa_trxu_has_tdefs_p(forms))) {
        xa_trxu_drop_tdefs(forms, None)
    } else {
        forms
    }
}

/// Cheap gate extension of `xa-tgx-maybe-p`: a parameterized impl or a trait with a default method may need
/// publishing.
pub fn xa_trxu_maybe_form_p(hn: Val, f: Val) -> Val {
    if (hn == "impl") {
        xa_tr_pimpl_form_p(f)
    } else if (hn == "trait") {
        xa_trxu_any_dmethod_p(tail(tail(f)))
    } else {
        None
    }
}

/// Tests whether a trait body holds a default method entry.
pub fn xa_trxu_any_dmethod_p(ms: Val) -> Val {
    if pairp(ms).is_none() {
        None
    } else if al_truthy(&(xa_tr_dmethod_p(head(ms)))) {
        true
    } else {
        xa_trxu_any_dmethod_p(tail(ms))
    }
}

/// Every `__xat_bimpl_` and `__xat_tdef_` template of an expanded unit, by name.
pub fn xa_trxu_spec_table(forms: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        acc
    } else {
        let f = xa_tgx_unwrap(head(forms));
        let nm = xa_tgx_def_name(f);
        xa_trxu_spec_table(tail(forms), if (al_truthy(&(nm)) &&
                (al_truthy(&(xa_tr_bimpl_name_p(nm))) || al_truthy(&(xa_trxu_tdef_name_p(nm))))) {
            xa_avl_put(nm, f, acc)
        } else {
            acc
        })
    }
}

/// The parameterized impls the unit lowered itself, `((trait comp targets ivars) ...)`: Wave-T15 records with a
/// mangled component (seeded ones have none) and Wave-T11 `p:` records of single-parameter traits.
pub fn xa_trxu_local_pimpls(ks: Val, ctx: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let k = head(ks);
        xa_trxu_local_pimpls(tail(ks), ctx, (if ((k.len() > 3) &&
            ((&k[0..3] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "pp:")) { xa_trxu_pp_recs((&k[3..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), tail(xa_avl_get(k, ctx)), acc) } else { (if ((k.len() > 2) &&
            ((&k[0..2] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "p:")) { xa_trxu_p_rec(k, tail(xa_avl_get(k, ctx)), ctx, acc) } else { acc }) }))
    }
}

/// Adds the local records of one `pp:` entry.
pub fn xa_trxu_pp_recs(tlow: Val, recs: Val, acc: Val) -> Val {
    if pairp(recs).is_none() {
        acc
    } else if stringp(nth(4, head(recs))) {
        xa_trxu_pp_recs(tlow, tail(recs), cons(vec![tlow, nth(4, head(recs)), nth(5, head(recs)), nth(1, head(recs))], acc))
    } else {
        xa_trxu_pp_recs(tlow, tail(recs), acc)
    }
}

/// Adds one Wave-T11 `p:<xa-tr-k2 trait ctor>` record (a Wave-T15 trait's `p:` twin of a `pp:` record is skipped).
pub fn xa_trxu_p_rec(k: Val, rec: Val, ctx: Val, acc: Val) -> Val {
    let parts = xa_tr_k2_split(k, 2);
    let tlow = (if parts.is_none() { "" } else { head(parts) });
    let trec = xa_trmp_trec(tlow, ctx);
    if (parts.is_none() ||
        trec.is_none() ||
        al_truthy(&(xa_trmp_mp_trec_p(trec))) ||
        (pairp(nth(2, rec))).is_none()) {
        acc
    } else {
        cons(vec![tlow, xa_tr_zenc(tail(parts)), vec![nth(2, rec)], nth(0, rec)], acc)
    }
}

/// Lowercase, list-shaped impl variables `(("a" "ord") ...)` of a `((name . traits) ...)` declaration.
pub fn xa_trxu_pub_ivars(ivs: Val, acc: Val) -> Val {
    if pairp(ivs).is_none() {
        reverse(acc)
    } else {
        xa_trxu_pub_ivars(tail(ivs), cons(cons(string_downcase(head(head(ivs))), xa_tr_low_list(tail(head(ivs)), None)), acc))
    }
}

/// Looks up the templates of a list of names, skipping absent ones.
pub fn xa_trxu_pick_defs(names: Val, stab: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let hit = xa_avl_get(head(names), stab);
        xa_trxu_pick_defs(tail(names), stab, (if hit.is_none() { acc } else { cons(tail(hit), acc) }))
    }
}

/// Method template names of one parameterized impl: one per method of its trait.
pub fn xa_trxu_bimpl_names(recs: Val, tlow: Val, comp: Val, acc: Val) -> Val {
    if recs.is_none() {
        reverse(acc)
    } else {
        xa_trxu_bimpl_names(tail(recs), tlow, comp, cons(xa_tr_bimpl_name(tlow, comp, nth(0, head(recs))), acc))
    }
}

/// Template closure of several root templates: `(templates . functions)` as `xa-tgx-closure` returns it.
pub fn xa_trxu_roots_closure(defs: Val, dtab: Val, work: Val, fs: Val) -> Val {
    if defs.is_none() {
        xa_tgx_closure(work, dtab, None, fs)
    } else {
        let r = xa_tgx_classify(xa_tgx_def_syms(head(defs)), "", dtab, work, fs);
        xa_trxu_roots_closure(tail(defs), dtab, head(r), tail(r))
    }
}

/// Link list of a group of templates: one entry per ordinary unit function any of their bodies names.
pub fn xa_trxu_group_links(defs: Val, dtab: Val, privmap: Val) -> Val {
    xa_tgx_links(
        xa_avl_keys_stk(vec![xa_tgx_syms(xa_std_undeco_rev(defs, None), None)], None),
        "",
        dtab,
        privmap,
        None
    )
}

/// Sorted union of the free references of a group of templates.
pub fn xa_trxu_group_frees(defs: Val, dtab: Val, acc: Val) -> Val {
    if defs.is_none() {
        xa_avl_keys_stk(vec![acc], None)
    } else {
        xa_trxu_group_frees(tail(defs), dtab, xa_str_list_to_avl(xa_tgx_frees(head(defs), dtab), acc))
    }
}

/// Plans the parameterized impls of a unit: `(records templates functions)`, the transport (or refusal) records and
/// the template and function sets grown by the closures of the published ones.
pub fn xa_trxu_plan_pimpls(pis: Val, stab: Val, dtab: Val, privmap: Val, ctx: Val, ts: Val, fs: Val, acc: Val) -> Val {
    if pis.is_none() {
        vec![reverse(acc), ts, fs]
    } else {
        let pi = head(pis);
        let trec = xa_trmp_trec(nth(0, pi), ctx);
        let names = if trec.is_none() {
            None
        } else {
            xa_trxu_bimpl_names(nth(2, trec), nth(0, pi), nth(1, pi), None)
        };
        let defs = xa_trxu_pick_defs(names, stab, None);
        if defs.is_none() {
            xa_trxu_plan_pimpls(tail(pis), stab, dtab, privmap, ctx, ts, fs, acc)
        } else {
            let c = xa_trxu_roots_closure(defs, dtab, None, None);
            let fks = xa_avl_keys_stk(vec![tail(c)], None);
            let nk = xa_tgx_first_unlinkable(fks, dtab, privmap);
            let own = xa_avl_get(concat("io:", head(names)), ctx);
            xa_trxu_plan_pimpls(tail(pis), stab, dtab, privmap, ctx, (if nk.is_none() { xa_str_list_to_avl(xa_avl_keys_stk(vec![head(c)], None), ts) } else { ts }), (if nk.is_none() { xa_str_list_to_avl(fks, fs) } else { fs }), cons(
                (if (xa_trxu_pimpl_shape_ok_p(nth(1, pi), nth(2, pi), nth(3, pi))).is_none() { vec![sym("__xa_pimpl_none"), nth(0, pi), nth(1, pi), "its target types have no transportable shape"] } else { (if nk.is_none() { vec![
                    sym("__xa_pimpl_meta"),
                    nth(0, pi),
                    nth(1, pi),
                    nth(2, pi),
                    xa_trxu_pub_ivars(nth(3, pi), None),
                    (if own.is_none() { "" } else { tail(own) }),
                    defs,
                    xa_trxu_group_links(defs, dtab, privmap),
                    xa_trxu_group_frees(defs, dtab, None)
                ] } else { vec![sym("__xa_pimpl_none"), nth(0, pi), nth(1, pi), xa_trxu_refusal(nk)] }) }),
                acc
            ))
        }
    }
}

/// Reason a template cannot be published: the first function of its closure no sibling unit can link.
pub fn xa_trxu_refusal(nk: Val) -> Val {
    concat("it calls ", concat(nk, ", which no sibling unit can link (a private top-level helper, or a variadic or effect-polymorphic one)"))
}

/// Plans the default-method templates of a unit (`" ?tdefs"` infos): `(records templates functions)`.
pub fn xa_trxu_plan_tdefs(tds: Val, stab: Val, dtab: Val, privmap: Val, ts: Val, fs: Val, acc: Val) -> Val {
    if tds.is_none() {
        vec![reverse(acc), ts, fs]
    } else {
        let td = head(tds);
        let hit = xa_avl_get(nth(2, td), stab);
        if hit.is_none() {
            xa_trxu_plan_tdefs(tail(tds), stab, dtab, privmap, ts, fs, acc)
        } else {
            let defs = vec![tail(hit)];
            let c = xa_trxu_roots_closure(defs, dtab, None, None);
            let fks = xa_avl_keys_stk(vec![tail(c)], None);
            let nk = xa_tgx_first_unlinkable(fks, dtab, privmap);
            let own = xa_tr_name_mod(nth(0, td));
            xa_trxu_plan_tdefs(tail(tds), stab, dtab, privmap, (if nk.is_none() { xa_str_list_to_avl(xa_avl_keys_stk(vec![head(c)], None), ts) } else { ts }), (if nk.is_none() { xa_str_list_to_avl(fks, fs) } else { fs }), cons(
                if nk.is_none() {
                    vec![
                        sym("__xa_tdef_meta"),
                        nth(0, td),
                        nth(1, td),
                        (if own.is_none() { "" } else { own }),
                        tail(hit),
                        xa_trxu_group_links(defs, dtab, privmap),
                        xa_trxu_group_frees(defs, dtab, None)
                    ]
                } else {
                    vec![sym("__xa_tdef_none"), nth(0, td), nth(1, td), xa_trxu_refusal(nk)]
                },
                acc
            ))
        }
    }
}

/// Wave-T18E part of `xa-tgx-plan`: `(records templates functions)` for the unit's parameterized impls and default
/// methods, given the Wave-T14 template and function sets `ts` / `fs` (AVL name sets) it extends.
pub fn xa_trxu_plan_xu(forms: Val, dtab: Val, privmap: Val, ctx: Val, ts: Val, fs: Val) -> Val {
    if ctx.is_none() {
        vec![None, ts, fs]
    } else {
        let stab = xa_trxu_spec_table(forms, None);
        let pis = if stab.is_none() {
            None
        } else {
            xa_trxu_local_pimpls(xa_avl_keys_stk(vec![ctx], None), ctx, None)
        };
        let r1 = xa_trxu_plan_pimpls(pis, stab, dtab, privmap, ctx, ts, fs, None);
        let tdh = xa_avl_get(" ?tdefs", ctx);
        let r2 = xa_trxu_plan_tdefs((if (tdh.is_none() || stab.is_none()) { None } else { tail(tdh) }), stab, dtab, privmap, nth(1, r1), nth(2, r1), None);
        vec![xa_append_fast(nth(0, r1), nth(0, r2)), nth(1, r2), nth(2, r2)]
    }
}

/// Seeds one sibling default-method record into Pass A's trait table: `td:<trait>|<method>` -> `(template owner)`,
/// or for a refusal `tdn:<trait>|<method>` -> reason, read by `xa-trxu-inherit-x`.
pub fn xa_trxu_seed_tdef(f: Val, ctx: Val) -> Val {
    let k = xa_tr_k2(nth(1, f), nth(2, f));
    if (xa_mpat_hn(f) == "__xa_tdef_meta") {
        xa_avl_put(concat("td:", k), vec![xa_trxu_tdef_name(nth(1, f), nth(2, f)), nth(3, f)], ctx)
    } else {
        xa_avl_put(concat("tdn:", k), nth(3, f), ctx)
    }
}

/// Inherited definition of a defaulted method an impl omits, when its trait comes from a sibling unit: a forwarding
/// helper under the impl helper name whose body calls the sibling's published default template with the method's
/// own parameters, so Pass B instantiates the template at the impl's types and every instance is checked like local
/// code. A refused default and a defaulted method no record covers are errors.
pub fn xa_trxu_inherit_x(mrec: Val, tlow: Val, tp: Val, tdisp: Val, tycomp: Val, tydisp: Val, tysym: Val, hps: Val, ctx: Val) -> Val {
    let k = xa_tr_k2(tlow, xa_tr_base_name(nth(0, mrec)));
    let hit = xa_avl_get(concat("td:", k), ctx);
    let nh = (if hit.is_none() { xa_avl_get(concat("tdn:", k), ctx) } else { None });
    if al_truthy(&(hit)) {
        xa_tr_default_def(xa_trxu_fwd_mrec(mrec, nth(0, tail(hit))), tlow, tp, tycomp, tysym, hps, ctx)
    } else if al_truthy(&(nh)) {
        panic!("{}", concat("Impl error: default method ", concat(nth(1, mrec), concat(" of trait ", concat(tdisp, concat(" cannot be inherited from its separately compiled unit: ", concat(tail(nh), "; define it in this impl")))))));
    } else {
        panic!("{}", concat("Impl error: impl of trait ", concat(tdisp, concat(" for ", concat(tydisp, concat(" is missing method ", nth(1, mrec)))))));
    }
}

/// A method record whose default body is one call of the published template with the method's parameters.
pub fn xa_trxu_fwd_mrec(mrec: Val, tname: Val) -> Val {
    vec![
        nth(0, mrec),
        nth(1, mrec),
        nth(2, mrec),
        nth(3, mrec),
        nth(4, mrec),
        nth(5, mrec),
        None,
        vec![cons(string_to_symbol(tname), xa_trxu_param_syms(nth(2, mrec), None))]
    ]
}

/// Parameter name symbols of a `(name . type)` list.
pub fn xa_trxu_param_syms(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else {
        xa_trxu_param_syms(tail(ps), cons(string_to_symbol(head(head(ps))), acc))
    }
}

/// Tests whether a defaulted method of a seeded trait is covered by a sibling default-method record.
pub fn xa_trxu_tdef_known_p(tlow: Val, m: Val, ctx: Val) -> Val {
    xa_sb_has_p(concat("td:", xa_tr_k2(tlow, xa_tr_base_name(m))), ctx)
}

/// Rewrites a list of Wave-T14/T18E records into the Wave-T14 import shape `(__xa_tgen_meta <name> t <def> <links>
/// <frees>)`, one per transported template (the link list rides on a group's first template); refusals are dropped
/// (Pass B seeding turns them into diagnostics) and Wave-T14 records pass through.
pub fn xa_trxu_norm_recs(recs: Val, acc: Val) -> Val {
    if recs.is_none() {
        reverse(acc)
    } else {
        let r = head(recs);
        let h = xa_mpat_hn(r);
        xa_trxu_norm_recs(tail(recs), (if (h == "__xa_pimpl_meta") { xa_trxu_norm_defs(nth(6, r), nth(7, r), nth(8, r), acc) } else { (if (h == "__xa_tdef_meta") { cons(
            vec![sym("__xa_tgen_meta"), xa_tgx_def_name(nth(4, r)), true, nth(4, r), nth(5, r), nth(6, r)],
            acc
        ) } else { (if ((h == "__xa_pimpl_none") || (h == "__xa_tdef_none")) { acc } else { cons(r, acc) }) }) }))
    }
}

/// One import-shape record per template of a group.
pub fn xa_trxu_norm_defs(defs: Val, links: Val, frees: Val, acc: Val) -> Val {
    if pairp(defs).is_none() {
        acc
    } else {
        xa_trxu_norm_defs(tail(defs), None, frees, cons(vec![sym("__xa_tgen_meta"), xa_tgx_def_name(head(defs)), true, head(defs), links, frees], acc))
    }
}

/// Pass B trait table extended with a sibling's transported impls and defaults: each parameterized impl becomes
/// instantiable here (a Wave-T11 `p:` record, or the mangled component of the seeded Wave-T15 `pp:` record), its
/// refusal is kept for the diagnostic, and every transported template records its owning module (`io:`), so the
/// instances it yields keep that module's privacy.
pub fn xa_trxu_seed_b(recs: Val, ctx: Val) -> Val {
    if recs.is_none() {
        ctx
    } else {
        let r = head(recs);
        let h = xa_mpat_hn(r);
        xa_trxu_seed_b(tail(recs), (if (h == "__xa_pimpl_meta") { xa_trxu_owners(nth(6, r), nth(5, r), xa_trxu_seed_pimpl(r, ctx)) } else { (if (h == "__xa_pimpl_none") { xa_avl_put(concat("pn:", xa_tr_k2(nth(1, r), nth(2, r))), nth(3, r), ctx) } else { (if ((h == "__xa_tdef_meta") && ((nth(3, r)).len() > 0)) { xa_avl_put(concat("io:", xa_tgx_def_name(nth(4, r))), nth(3, r), ctx) } else { ctx }) }) }))
    }
}

/// Records the owning module of each template of a group (none for a top-level impl).
pub fn xa_trxu_owners(defs: Val, own: Val, ctx: Val) -> Val {
    if (pairp(defs).is_none() || (own == "")) {
        ctx
    } else {
        xa_trxu_owners(tail(defs), own, xa_avl_put(concat("io:", xa_tgx_def_name(head(defs))), own, ctx))
    }
}

/// Makes one sibling parameterized impl instantiable here.
pub fn xa_trxu_seed_pimpl(r: Val, ctx: Val) -> Val {
    let tlow = nth(1, r);
    let trec = xa_trmp_trec(tlow, ctx);
    if trec.is_none() {
        ctx
    } else if al_truthy(&(xa_trmp_mp_trec_p(trec))) {
        xa_trxu_seed_pp(tlow, r, ctx)
    } else {
        xa_trxu_seed_p1(tlow, nth(3, r), nth(4, r), ctx)
    }
}

/// Wave-T11 path: registers `p:<trait>|<ctor>` exactly as `xa-tr-lower-pimpl` would for a local impl.
pub fn xa_trxu_seed_p1(tlow: Val, targets: Val, ivars: Val, ctx: Val) -> Val {
    let tysym = head(targets);
    let chead = xa_tr_ty_head(tysym);
    let pkey = concat("p:", xa_tr_k2(tlow, (if chead.is_none() { "" } else { chead })));
    if (chead.is_none() ||
        pairp(tysym).is_none() ||
        xa_trxu_sym_list_p(tail(tysym)).is_none() ||
        (xa_list_len(tail(tysym)) == xa_list_len(ivars)).is_none()) {
        panic!("{}", concat("Impl error: malformed parameterized impl record of trait ", tlow));
    } else if al_truthy(&(xa_sb_has_p(pkey, ctx))) {
        panic!("{}", concat("Impl error: overlapping impls of trait ", concat(tlow, concat(" for ", concat(xa_tr_ty_show(tysym), " and for an impl of the same constructor in a separately compiled unit")))));
    } else {
        xa_avl_put(pkey, vec![ivars, xa_tr_lows(tail(tysym), None), tysym, xa_tr_ty_show(tysym)], ctx)
    }
}

/// Tests whether a list holds only non-nil symbols.
pub fn xa_trxu_sym_list_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (pairp(xs) && symbolp(head(xs)) && (!head(xs).is_none())) {
        xa_trxu_sym_list_p(tail(xs))
    } else {
        None
    }
}

/// Wave-T15 path: the seeded `pp:` record whose patterns mangle to the transport's component gets that component
/// (making it instantiable) and is re-registered through `xa-trmp-reg-pimpl`, so a single-parameter trait gets its `p:`
/// twin. A trait this unit declares itself seeds no sibling impl records (they are read before its own traits), so the
/// transport is left unused there. For a sibling trait, a pure impl its unit published as the 5-slot Wave-T11 record
/// seeds its record from the transport (`xa-trxu-seed-pp-old`); a transport without any impl record is malformed.
pub fn xa_trxu_seed_pp(tlow: Val, r: Val, ctx: Val) -> Val {
    let comp = nth(2, r);
    let old = xa_avl_get(concat("pp:", tlow), ctx);
    let sp = xa_trxu_split_pp((if old.is_none() { None } else { tail(old) }), comp, None, None);
    let ifm = xa_avl_get(" ?ifm", ctx);
    let ms = (if ifm.is_none() { None } else { tail(ifm) });
    if (head(sp).is_none() && (xa_trxu_find_trait_meta(tlow, ms)).is_none()) {
        ctx
    } else if (head(sp).is_none() &&
        al_truthy(&(xa_trxu_find_old_pimpl(tlow, xa_tr_bimpl_chead(head(nth(3, r))), ms)))) {
        xa_trxu_seed_pp_old(tlow, r, ctx)
    } else if head(sp).is_none() {
        panic!("{}", concat("Impl error: parameterized impl record of trait ", concat(tlow, " has no matching impl record")));
    } else {
        let rec = head(sp);
        xa_trmp_reg_pimpl(
            vec![tlow, tlow, nth(0, rec), nth(5, rec), nth(2, rec), nth(1, rec), nth(3, rec), comp],
            xa_avl_put(concat("pp:", tlow), tail(sp), ctx)
        )
    }
}

/// The 5-slot Wave-T11 `__xa_impl_meta` record a sibling published for a parameterized impl of `tlow` at the
/// constructor `chead`, among interface metas, or nil.
pub fn xa_trxu_find_old_pimpl(tlow: Val, chead: Val, ifm: Val) -> Val {
    if (chead.is_none() || pairp(ifm).is_none()) {
        None
    } else if ((xa_mpat_hn(head(ifm)) == "__xa_impl_meta") &&
        (xa_list_len(head(ifm)) == 5) &&
        (nth(1, head(ifm)) == tlow) &&
        (nth(2, head(ifm)) == chead)) {
        head(ifm)
    } else {
        xa_trxu_find_old_pimpl(tlow, chead, tail(ifm))
    }
}

/// Seeds the `pp:` record of a sibling's pure parameterized impl of a Wave-T15 trait, which its unit, not seeing the
/// trait, published as the effect-free 5-slot Wave-T11 record that `xa-tr-seed-impl` skips (`xa-trmp-seed-note-old`
/// covers the concrete case): the transport's one target `(C v ...)`, whose arguments must be exactly its impl
/// variables, becomes the `(k c v ...)` pattern a local impl yields, instantiable at the transport's component and
/// joined to the overlap check. No `pe:` record is written, so `xa-tref-inst-effs` reads every instance as pure.
pub fn xa_trxu_seed_pp_old(tlow: Val, r: Val, ctx: Val) -> Val {
    let targets = nth(3, r);
    let ty = head(targets);
    let ivars = nth(4, r);
    let vs = (if pairp(ty) { xa_tr_lows(tail(ty), None) } else { None });
    let pats = vec![cons(sym("k"), cons(xa_tr_bimpl_chead(ty), vs))];
    let tydisp = xa_tr_ty_show(ty);
    if (pairp(tail(targets)) ||
        vs.is_none() ||
        xa_trxu_sym_list_p(tail(ty)).is_none() ||
        (xa_list_len(vs) == xa_list_len(ivars)).is_none() ||
        (xa_trmp_all_in_p(xa_tr_binder_syms(ivars, None), vs)).is_none() ||
        (xa_trmp_patterns_comp(pats, None) == nth(2, r)).is_none()) {
        panic!("{}", concat("Impl error: malformed parameterized impl record of trait ", tlow));
    } else {
        let _ov = xa_trmp_chk_overlap(pats, tydisp, tlow, xa_trmp_ip_of(tlow, ctx));
        xa_trmp_reg_pimpl(
            vec![tlow, tlow, pats, targets, tydisp, ivars, None, nth(2, r)],
            xa_trmp_note_ip(tlow, pats, tydisp, ctx)
        )
    }
}

/// Splits a `pp:` list into `(matching-seeded-record . others)`.
pub fn xa_trxu_split_pp(recs: Val, comp: Val, hit: Val, acc: Val) -> Val {
    if pairp(recs).is_none() {
        cons(hit, reverse(acc))
    } else if (hit.is_none() &&
        (nth(4, head(recs))).is_none() &&
        (xa_trmp_patterns_comp(nth(0, head(recs)), None) == comp)) {
        xa_trxu_split_pp(tail(recs), comp, head(recs), acc)
    } else {
        xa_trxu_split_pp(tail(recs), comp, hit, cons(head(recs), acc))
    }
}

/// The refusal reason a sibling recorded for its parameterized impl of a trait at a component, or nil.
pub fn xa_trxu_pimpl_refusal(tlow: Val, comp: Val, ctx: Val) -> Val {
    let h = xa_avl_get(concat("pn:", xa_tr_k2(tlow, comp)), ctx);
    if h.is_none() {
        None
    } else {
        tail(h)
    }
}

/// Error for an instantiation of a sibling parameterized impl its unit could not publish.
pub fn xa_trxu_refused(tdisp: Val, tydisp: Val, reason: Val) -> Val {
    panic!("{}", concat("Type error: ", concat(tdisp, concat(" ", concat(tydisp, concat(" from a separately compiled unit cannot be instantiated across units: ", reason))))));
}

/// Owning module of a transported default-method template (Pass B worklist owner), or nil.
pub fn xa_trxu_gen_owner(hn: Val, ctx: Val) -> Val {
    if al_truthy(&(xa_trxu_tdef_name_p(hn))) {
        let h = xa_avl_get(concat("io:", hn), ctx);
        if h.is_none() {
            None
        } else {
            tail(h)
        }
    } else {
        None
    }
}

/// Validates a published trait name: a non-empty lowercase string, a plain or `mod/name` name outside `__xat_`.
pub fn xa_trxu_tname_p(s: Val) -> Val {
    if stringp(s) {
        if (s.len() > 0) {
            if (s == string_downcase(s)) {
                (if al_truthy(&(xa_tr_qual_name_ok_p(s))) { xa_tr_reserved_name_p(s).is_none() } else { None })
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

/// Validates a mangled component: a non-empty string of lowercase letters, digits and `_`.
pub fn xa_trxu_comp_p(s: Val) -> Val {
    if stringp(s) {
        (if (s.len() > 0) { xa_trxu_comp_loop(s, 0, s.len()) } else { None })
    } else {
        None
    }
}

/// Byte loop of `xa-trxu-comp-p`.
pub fn xa_trxu_comp_loop(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if (al_truthy(&(xa_tr_mangle_ok_p(al_at(s, i)))) || (al_at(s, i) == 95)) {
        xa_trxu_comp_loop(s, (i + 1), n)
    } else {
        None
    }
}

/// Validates an owner slot: "" or a valid module name.
pub fn xa_trxu_owner_p(s: Val) -> Val {
    (if stringp(s) { (if (s == "") { true } else { xa_mod_valid_name_p(s) }) } else { None })
}

/// Validates the impl variable slot: proper lists of non-empty lowercase strings, distinct variable names without a
/// module qualifier, each constraint a valid trait name.
pub fn xa_trxu_ivars_p(es: Val, seen: Val) -> Val {
    if es.is_none() {
        true
    } else if pairp(es).is_none() {
        None
    } else if (pairp(head(es)) &&
        al_truthy(&(xa_asm_proper_list_p(head(es)))) &&
        al_truthy(&(xa_trxu_strs_p(head(es)))) &&
        al_truthy(&(xa_trxu_meth_p(head(head(es))))) &&
        al_truthy(&(xa_trxu_tnames_p(tail(head(es))))) &&
        (xa_sb_has_p(head(head(es)), seen)).is_none()) {
        xa_trxu_ivars_p(tail(es), xa_avl_put(head(head(es)), true, seen))
    } else {
        None
    }
}

/// Tests whether a proper list holds only non-empty lowercase strings.
pub fn xa_trxu_strs_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (pairp(xs) &&
        stringp(head(xs)) &&
        (head(xs).len() > 0) &&
        (head(xs) == string_downcase(head(xs)))) {
        xa_trxu_strs_p(tail(xs))
    } else {
        None
    }
}

/// Validates the target slot: a non-empty proper list of type expressions.
pub fn xa_trxu_targets_p(ts: Val) -> Val {
    if pairp(ts) {
        (if al_truthy(&(xa_asm_proper_list_p(ts))) { xa_trmp_tgx_tyx_p(vec![ts]) } else { None })
    } else {
        None
    }
}

/// Validates one parameterized-impl method template: a proper definition whose header names a template of this
/// impl (`__xat_bimpl_<trait>_<comp>_<m>`) over valid generic parameters, with proper parameters and a body.
pub fn xa_trxu_bdef_p(f: Val, pfx: Val) -> Val {
    if pairp(f) {
        if al_truthy(&(xa_asm_proper_list_p(f))) {
            if (xa_list_len(f) >= 4) {
                if symbolp(head(f)) {
                    if (!head(f).is_none()) {
                        if al_truthy(&(xa_str_in(string_downcase(head(f).to_string()), "def", "def-", "defun", "defun-local"))) {
                            if pairp(nth(1, f)) {
                                if al_truthy(&(xa_asm_proper_list_p(nth(1, f)))) {
                                    if symbolp(head(nth(1, f))) {
                                        if (!((head(nth(1, f))).is_none())) {
                                            if al_truthy(&({
                                                    let nm = string_downcase((head(nth(1, f))).to_string());
                                                    if (nm.len() > pfx.len()) {
                                                        if ((&nm[0..pfx.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == pfx) {
                                                            xa_trxu_comp_p((&nm[pfx.len()..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                })) {
                                                if pairp(tail(nth(1, f))) {
                                                    if al_truthy(&(xa_tgx_valid_tps_p(tail(nth(1, f))))) {
                                                        if al_truthy(&(xa_asm_proper_list_p(nth(2, f)))) {
                                                            xa_tgx_has_body_p(tail(tail(tail(f))))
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

/// Validates every template of a group, with distinct names.
pub fn xa_trxu_bdefs_p(ds: Val, pfx: Val, seen: Val) -> Val {
    if ds.is_none() {
        true
    } else if pairp(ds).is_none() {
        None
    } else if (al_truthy(&(xa_trxu_bdef_p(head(ds), pfx))) &&
        (xa_sb_has_p(xa_tgx_def_name(head(ds)), seen)).is_none()) {
        xa_trxu_bdefs_p(tail(ds), pfx, xa_avl_put(xa_tgx_def_name(head(ds)), true, seen))
    } else {
        None
    }
}

/// Validates a transported group's link list: Wave-T14 entry shapes (`xa-tgx-valid-links-p` per entry, against the
/// entry's own module), and a private entry only for a module-qualified function of the owning module.
pub fn xa_trxu_links_p(ls: Val, own: Val) -> Val {
    if ls.is_none() {
        true
    } else if pairp(ls).is_none() {
        None
    } else if (pairp(head(ls)) &&
        al_truthy(&(xa_asm_proper_list_p(head(ls)))) &&
        (xa_list_len(head(ls)) == 6) &&
        al_truthy(&(xa_tgx_valid_name_p(nth(0, head(ls))))) &&
        al_truthy(&(xa_tgx_valid_links_p(vec![head(ls)], xa_tr_name_mod(nth(0, head(ls)))))) &&
        ((nth(4, head(ls)) == true) || ((own.len() > 0) && (xa_tr_name_mod(nth(0, head(ls))) == own)))) {
        xa_trxu_links_p(tail(ls), own)
    } else {
        None
    }
}

/// Validates a sibling's Wave-T18E record before it may seed this unit (`xa-xao-chk-ifitems`): every slot well
/// formed, and a transport's component exactly the one its targets mangle to, with every impl variable used in them
/// and constrained only by valid trait names. The linker's `xal-xu-valid-p` applies the same rules to the record text
/// (whose head spelling it also checks: this reader folds symbol case), and its `xal-xu-unit` ties each record to
/// the unit that publishes the trait or impl.
pub fn xa_trxu_valid_meta_p(m: Val) -> Val {
    let h = xa_mpat_hn(m);
    if al_truthy(&(xa_asm_proper_list_p(m))) {
        if al_truthy(&(xa_trxu_tname_p(nth(1, m)))) {
            (if (h == "__xa_pimpl_meta") { if (xa_list_len(m) == 9) {
                if al_truthy(&(xa_trxu_comp_p(nth(2, m)))) {
                    if al_truthy(&(xa_trxu_targets_p(nth(3, m)))) {
                        if al_truthy(&(xa_asm_proper_list_p(nth(4, m)))) {
                            if al_truthy(&(xa_trxu_ivars_p(nth(4, m), None))) {
                                if al_truthy(&(xa_trxu_owner_p(nth(5, m)))) {
                                    if al_truthy(&(xa_trxu_ivars_in_p(nth(4, m), nth(3, m)))) {
                                        if (xa_trxu_targets_comp(nth(3, m), xa_tr_binder_syms(nth(4, m), None), None) == nth(2, m)) {
                                            if pairp(nth(6, m)) {
                                                if al_truthy(&(xa_trxu_bdefs_p(nth(6, m), xa_tr_bimpl_name(nth(1, m), nth(2, m), ""), None))) {
                                                    if al_truthy(&(xa_trxu_links_p(nth(7, m), nth(5, m)))) {
                                                        xa_tgx_valid_frees_p(nth(8, m))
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
            } } else { (if (h == "__xa_tdef_meta") { if (xa_list_len(m) == 7) {
                if al_truthy(&(xa_trxu_meth_p(nth(2, m)))) {
                    if al_truthy(&(xa_trxu_owner_p(nth(3, m)))) {
                        if (nth(3, m) == {
                                let md = xa_tr_name_mod(nth(1, m));
                                if md.is_none() {
                                    ""
                                } else {
                                    md
                                }
                            }) {
                            if al_truthy(&(xa_tgx_valid_def_p(nth(4, m), xa_trxu_tdef_name(nth(1, m), nth(2, m))))) {
                                if al_truthy(&(xa_trxu_links_p(nth(5, m), nth(3, m)))) {
                                    xa_tgx_valid_frees_p(nth(6, m))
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
            } } else { (if (h == "__xa_pimpl_none") { if (xa_list_len(m) == 4) {
                if al_truthy(&(xa_trxu_comp_p(nth(2, m)))) {
                    (stringp(nth(3, m)) && ((nth(3, m)).len() > 0))
                } else {
                    None
                }
            } else {
                None
            } } else { (if (h == "__xa_tdef_none") { if (xa_list_len(m) == 4) {
                if al_truthy(&(xa_trxu_meth_p(nth(2, m)))) {
                    (stringp(nth(3, m)) && ((nth(3, m)).len() > 0))
                } else {
                    None
                }
            } else {
                None
            } } else { None }) }) }) })
        } else {
            None
        }
    } else {
        None
    }
}

/// Validates a published default-method name: a non-empty lowercase base name outside `__xat_`.
pub fn xa_trxu_meth_p(s: Val) -> Val {
    (
        stringp(s) &&
        (
            (s.len() > 0) &&
            (
                (s == string_downcase(s)) &&
                ((string_find(s, "/", 0) < 0) && xa_tr_reserved_name_p(s).is_none())
            )
        )
    )
}

/// Interface `def`s of a unit's impls extended with one `def` per default method a concrete impl inherits that no
/// earlier pass published: from a trait the unit declares itself (a single-parameter trait; `xa-trmp-inh-defs`
/// covers the Wave-T15 impls) or from a sibling trait whose default the sibling published (`__xa_tdef_meta` in
/// `ifm`), so a third unit calling the inherited method links against a published `S` stub.
pub fn xa_trxu_iface_inh(forms: Val, ifm: Val, defs: Val) -> Val {
    xa_trxu_inh_walk(forms, forms, ifm, defs)
}

/// Walk of `xa-trxu-iface-inh`.
pub fn xa_trxu_inh_walk(fs: Val, forms: Val, ifm: Val, acc: Val) -> Val {
    if pairp(fs).is_none() {
        acc
    } else {
        let f = head(fs);
        let ok = (if al_truthy(&(xa_trm_impl_form_p(f))) { xa_trmp_pimpl_form_p(f).is_none() } else { None });
        let h = (if al_truthy(&(ok)) { xa_trmp_impl_hdr(f) } else { None });
        let tlow = if (pairp(h) && symbolp(head(h)) && (!head(h).is_none()) && pairp(tail(h))) {
            string_downcase(head(h).to_string())
        } else {
            None
        };
        let tf = (if tlow.is_none() { None } else { xa_trmp_find_trait_form(tlow, forms) });
        xa_trxu_inh_walk(tail(fs), forms, ifm, (if tlow.is_none() { acc } else { (if al_truthy(&(tf)) { if al_truthy(&(xa_trmp_iface_mp_impl_p(f))) {
            acc
        } else {
            xa_append_fast(acc, xa_trmp_inh_stubs(f, h, tf))
        } } else { xa_append_fast(acc, xa_trxu_xinh_stubs(f, h, tlow, ifm)) }) }))
    }
}

/// The sibling trait record of `tlow` among interface metas, or nil.
pub fn xa_trxu_find_trait_meta(tlow: Val, ifm: Val) -> Val {
    if pairp(ifm).is_none() {
        None
    } else if (al_truthy(&(xa_str_in(xa_mpat_hn(head(ifm)), "__xa_trait_meta", "__xa_trait_meta2"))) &&
        (nth(1, head(ifm)) == tlow)) {
        head(ifm)
    } else {
        xa_trxu_find_trait_meta(tlow, tail(ifm))
    }
}

/// Method names whose defaults a sibling published for `tlow`.
pub fn xa_trxu_tdef_methods_of(tlow: Val, ifm: Val, acc: Val) -> Val {
    if pairp(ifm).is_none() {
        acc
    } else if ((xa_mpat_hn(head(ifm)) == "__xa_tdef_meta") && (nth(1, head(ifm)) == tlow)) {
        xa_trxu_tdef_methods_of(tlow, tail(ifm), cons(nth(2, head(ifm)), acc))
    } else {
        xa_trxu_tdef_methods_of(tlow, tail(ifm), acc)
    }
}

/// Stubs of the sibling defaults one concrete impl inherits: the trait's method signature with its parameters
/// instantiated at the impl's targets and its projections at the impl's associated type bindings. An impl whose
/// targets are not all named types is invalid (its compile reports why), so it publishes none.
pub fn xa_trxu_xinh_stubs(f: Val, h: Val, tlow: Val, ifm: Val) -> Val {
    let tm = if al_truthy(&(xa_trxu_sym_list_p(tail(h)))) {
        xa_trxu_find_trait_meta(tlow, ifm)
    } else {
        None
    };
    let dms = (if tm.is_none() { None } else { xa_trxu_tdef_methods_of(tlow, ifm, None) });
    if dms.is_none() {
        None
    } else {
        let mp = (xa_mpat_hn(tm) == "__xa_trait_meta2");
        let tps = (if al_truthy(&(mp)) { nth(3, tm) } else { vec![nth(3, tm)] });
        let env = xa_tr_bind_ty_args(xa_tr_low_list(tps, None), tail(h), None);
        let body = tail(tail(f));
        let bm = xa_trmp_iface_binds(head(xa_trmp_split_assocs(body, None, None)), None);
        let comp = if al_truthy(&(mp)) {
            xa_trmp_tuple_comp(tail(h), None)
        } else {
            xa_tr_zenc(xa_tr_tyname(nth(1, h)))
        };
        let have = xa_trmp_iface_methods(body, tlow, comp, None, None);
        let sg = xa_trxu_xinh_sigma(f, (if al_truthy(&(mp)) { xa_nth_safe(8, tm) } else { None }));
        if comp.is_none() {
            None
        } else {
            xa_trxu_xinh_loop(nth(4, tm), dms, have, tlow, comp, env, bm, sg, None)
        }
    }
}

/// Effect substitution of the inherited stubs of a concrete impl: each effect parameter of the trait's meta2 `:eff`
/// slot `s` bound to the impl's effect argument (pure when omitted), or nil for a trait without effect parameters.
pub fn xa_trxu_xinh_sigma(f: Val, s: Val) -> Val {
    xa_trxu_impl_sigma(f, (if pairp(s) { nth(1, s) } else { None }))
}

/// Effect substitution of a concrete impl `f` of a trait with the effect parameters `eps` (`"!e"` strings in header
/// order), read from the impl form alone: the substitution `xa-tref-impl-eff` builds in Pass A, nil without any.
pub fn xa_trxu_impl_sigma(f: Val, eps: Val) -> Val {
    if pairp(eps) {
        xa_tref_mk_sigma(
            eps,
            xa_tref_pad(xa_tref_meta_sets(xa_tref_impl_effargs(f), None), xa_list_len(eps), None),
            None
        )
    } else {
        None
    }
}

/// One stub per published default method the impl does not define.
pub fn xa_trxu_xinh_loop(ms: Val, dms: Val, have: Val, tlow: Val, comp: Val, env: Val, bm: Val, sg: Val, acc: Val) -> Val {
    if pairp(ms).is_none() {
        reverse(acc)
    } else {
        let nm = xa_tr_base_name(string_downcase(nth(0, head(ms))));
        xa_trxu_xinh_loop(tail(ms), dms, have, tlow, comp, env, bm, sg, if ((xa_str_in_list_p(nm, dms)).is_none() || al_truthy(&(xa_trmp_ms_has_p(nm, have)))) {
            acc
        } else {
            cons(
                xa_trxu_xinh_stub(head(ms), string_to_symbol(xa_tr_impl_name_c(tlow, comp, nm)), env, bm, sg),
                acc
            )
        })
    }
}

/// Body-less `def` of one inherited method from its trait metadata tuple `("<m>" (("<p>" T) ...) R (eff ...) ...)`,
/// the trait's effect parameters instantiated at the impl's effect arguments (`sg`) in its clause and in its parameter
/// and return types (a callback's `fn` effects, a `dyn` effect argument), as `xa-tref-sigma-recs` instantiates the
/// helper the impl's unit compiles.
pub fn xa_trxu_xinh_stub(mt: Val, nm: Val, env: Val, bm: Val, sg: Val) -> Val {
    let ps = xa_trxu_stub_params(nth(1, mt), env, bm, sg, None);
    let cap = xa_tr_default_caps((if sg.is_none() { nth(3, mt) } else { xa_tref_norm(nth(3, mt), sg) }));
    let tail_2 = (if cap.is_none() { vec![None] } else { vec![cap, None] });
    cons(
        sym("def"),
        cons(
            nm,
            cons(ps, cons(sym("->"), cons(xa_tref_subst(xa_trxu_subst(nth(2, mt), env, bm), sg), tail_2)))
        )
    )
}

/// Typed parameters `((x T) ...)` of a stub.
pub fn xa_trxu_stub_params(ps: Val, env: Val, bm: Val, sg: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else {
        xa_trxu_stub_params(tail(ps), env, bm, sg, cons(
            vec![
                string_to_symbol(nth(0, head(ps))),
                xa_tref_subst(xa_trxu_subst(nth(1, head(ps)), env, bm), sg)
            ],
            acc
        ))
    }
}

/// Substitutes trait parameters (`env`) and associated type projections (`bm`, `(("<assoc>" T) ...)` matched by
/// base name) inside a published type expression.
pub fn xa_trxu_subst(ty: Val, env: Val, bm: Val) -> Val {
    if ty.is_none() {
        ty
    } else if symbolp(ty) {
        let hit = xa_avl_get(string_downcase(ty.to_string()), env);
        if hit.is_none() {
            ty
        } else {
            tail(hit)
        }
    } else if (pairp(ty) &&
        symbolp(head(ty)) &&
        (!head(ty).is_none()) &&
        al_truthy(&(xa_trxu_bind_of(head(ty), bm)))) {
        nth(1, xa_trxu_bind_of(head(ty), bm))
    } else if pairp(ty) {
        cons(xa_trxu_subst1(head(ty), env, bm), xa_trxu_subst1(tail(ty), env, bm))
    } else {
        ty
    }
}

/// Indirection keeping `xa-trxu-subst` free of non-tail direct self-recursion.
pub fn xa_trxu_subst1(ty: Val, env: Val, bm: Val) -> Val {
    xa_trxu_subst(ty, env, bm)
}

/// Binding entry of an associated type name, matched by lowercase base name.
pub fn xa_trxu_bind_of(s: Val, bm: Val) -> Val {
    if pairp(bm).is_none() {
        None
    } else if (xa_tr_base_name(string_downcase(head(head(bm)))) == xa_tr_base_name(string_downcase(s.to_string()))) {
        head(bm)
    } else {
        xa_trxu_bind_of(s, tail(bm))
    }
}

/// A unit's trait and impl metadata records with each concrete impl record's method list extended by the default
/// methods it inherits (from a trait the unit declares or a sibling default published in `ifm`), so a sibling
/// seeding the impl dispatches those methods to helpers the unit publishes.
pub fn xa_trxu_metas_inh(metas: Val, forms: Val, ifm: Val, acc: Val) -> Val {
    if pairp(metas).is_none() {
        reverse(acc)
    } else {
        xa_trxu_metas_inh(tail(metas), forms, ifm, cons(xa_trxu_meta_inh(head(metas), forms, ifm), acc))
    }
}

/// One record of `xa-trxu-metas-inh`.
pub fn xa_trxu_meta_inh(m: Val, forms: Val, ifm: Val) -> Val {
    let h = xa_mpat_hn(m);
    let conc = (
        ((h == "__xa_impl_meta") && (xa_list_len(m) == 4)) ||
        ((h == "__xa_impl_meta2") && (nth(4, m)).is_none())
    );
    let ms = (if al_truthy(&(conc)) { nth(3, m) } else { None });
    let dms = (if pairp(ms) { xa_trxu_defaulted_of(nth(1, m), forms, ifm) } else { None });
    let pfx = (if dms.is_none() { None } else { xa_trxu_mangled_pfx(head(ms)) });
    if pfx.is_none() {
        m
    } else {
        let ms2 = xa_trxu_add_inh(dms, ms, pfx, ms);
        if (xa_list_len(ms2) == xa_list_len(ms)) {
            m
        } else {
            cons(nth(0, m), cons(nth(1, m), cons(nth(2, m), cons(ms2, tail(tail(tail(tail(m))))))))
        }
    }
}

/// Default method base names of a trait: from the unit's own trait form, else from sibling default records.
pub fn xa_trxu_defaulted_of(tlow: Val, forms: Val, ifm: Val) -> Val {
    let tf = xa_trmp_find_trait_form(tlow, forms);
    if al_truthy(&(tf)) {
        xa_trxu_form_defaults(tail(tail(tf)), None)
    } else {
        xa_trxu_tdef_methods_of(tlow, ifm, None)
    }
}

/// Base names of the default method entries of a trait body.
pub fn xa_trxu_form_defaults(ms: Val, acc: Val) -> Val {
    if pairp(ms).is_none() {
        acc
    } else if al_truthy(&(xa_tr_dmethod_p(head(ms)))) {
        xa_trxu_form_defaults(tail(ms), cons(xa_tr_base_name(string_downcase((nth(1, head(ms))).to_string())), acc))
    } else {
        xa_trxu_form_defaults(tail(ms), acc)
    }
}

/// Mangled-name prefix `__xat_impl_<trait>_<comp>_` of an impl record, from one `("<m>" "<mangled>")` entry.
pub fn xa_trxu_mangled_pfx(e: Val) -> Val {
    let m = xa_tr_zenc(xa_tr_base_name(nth(0, e)));
    let mg = nth(1, e);
    if (stringp(mg) &&
        (mg.len() > m.len()) &&
        ((&mg[(mg.len() - m.len())..mg.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == m)) {
        (&mg[0..(mg.len() - m.len())] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        None
    }
}

/// Appends `("<m>" "<prefix><m>")` for each defaulted method the list does not name.
pub fn xa_trxu_add_inh(dms: Val, ms: Val, pfx: Val, acc: Val) -> Val {
    if dms.is_none() {
        acc
    } else if al_truthy(&(xa_trmp_ms_has_p(head(dms), ms))) {
        xa_trxu_add_inh(tail(dms), ms, pfx, acc)
    } else {
        xa_trxu_add_inh(tail(dms), ms, pfx, xa_append_fast(acc, vec![vec![head(dms), concat(pfx, xa_tr_zenc(head(dms)))]]))
    }
}

/// Identity context of a unit's generated functions, `(sigs . table)`: `table` maps the lowercase name of every
/// member of a self- or mutually recursive group of generated (`__xat_`) functions to its group identity; any other
/// generated function keeps its own identity (`xa-trmp-gid-of`).
pub fn xa_trxu_gid_ctx(names: Val, funs: Val, sigs: Val, objid: Val) -> Val {
    let gen = xa_trxu_gen_list(names, funs, sigs, objid, None);
    let gset = xa_trxu_gen_set(gen, None);
    let rmap = xa_trxu_ref_map(gen, gset, None);
    cons(sigs, xa_trxu_group_loop(gen, rmap, None, None))
}

/// Generated identity of one function from an identity context.
pub fn xa_trxu_gid(nm: Val, hit: Val, gctx: Val, objid: Val) -> Val {
    let h = xa_avl_get(string_downcase(nm), tail(gctx));
    if h.is_none() {
        xa_trmp_gid_of(nm, hit, head(gctx), objid)
    } else {
        tail(h)
    }
}

/// `((low name text sig-text body) ...)` of every generated function of a unit, its text normalized as
/// `xa-trmp-gid-of` normalizes it.
pub fn xa_trxu_gen_list(names: Val, funs: Val, sigs: Val, objid: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let nm = head(names);
        let low = string_downcase(nm);
        let hit = (if (string_find(low, "__xat_", 0) >= 0) { xa_sb_get(nm, funs) } else { None });
        xa_trxu_gen_list(tail(names), funs, sigs, objid, if hit.is_none() {
            acc
        } else {
            {
                let sh = (if sigs.is_none() { None } else { xa_sb_get(nm, sigs) });
                let stx = (if sh.is_none() { "-" } else { format_sexp(tail(sh)) });
                let body = xa_trmp_fn_body_rec(hit);
                cons(vec![low, nm, xa_trmp_unprefix(format_sexp(body), objid, 0, ""), stx, body], acc)
            }
        })
    }
}

/// Lowercase name set of a generated list.
pub fn xa_trxu_gen_set(gen: Val, acc: Val) -> Val {
    if gen.is_none() {
        acc
    } else {
        xa_trxu_gen_set(tail(gen), xa_avl_put(nth(0, head(gen)), true, acc))
    }
}

/// Maps each generated function to the sorted generated names its body mentions.
pub fn xa_trxu_ref_map(gen: Val, gset: Val, acc: Val) -> Val {
    if gen.is_none() {
        acc
    } else {
        let ms = xa_trxu_mentions(vec![nth(4, head(gen))], gset, None);
        xa_trxu_ref_map(tail(gen), gset, xa_avl_put(nth(0, head(gen)), xa_avl_keys_stk(vec![ms], None), acc))
    }
}

/// Explicit-stack walk collecting the lowercase symbol and string atoms of a form that name generated functions.
pub fn xa_trxu_mentions(stk: Val, gset: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        if pairp(x) {
            xa_trxu_mentions(cons(head(x), cons(tail(x), tail(stk))), gset, acc)
        } else if ((symbolp(x) && (!x.is_none())) || stringp(x)) {
            let l = string_downcase(x.to_string());
            xa_trxu_mentions(tail(stk), gset, (if al_truthy(&(xa_sb_has_p(l, gset))) { xa_avl_put(l, true, acc) } else { acc }))
        } else {
            xa_trxu_mentions(tail(stk), gset, acc)
        }
    }
}

/// Names reachable from a worklist through at least one reference edge, as an AVL set.
pub fn xa_trxu_reach(work: Val, rmap: Val, seen: Val) -> Val {
    if work.is_none() {
        seen
    } else {
        let h = xa_avl_get(head(work), rmap);
        xa_trxu_reach(xa_trxu_push_new((if h.is_none() { None } else { tail(h) }), seen, tail(work)), rmap, xa_str_list_to_avl((if h.is_none() { None } else { tail(h) }), seen))
    }
}

/// Pushes the names of a list not yet in `seen` onto a worklist.
pub fn xa_trxu_push_new(xs: Val, seen: Val, work: Val) -> Val {
    if xs.is_none() {
        work
    } else if al_truthy(&(xa_sb_has_p(head(xs), seen))) {
        xa_trxu_push_new(tail(xs), seen, work)
    } else {
        xa_trxu_push_new(tail(xs), seen, cons(head(xs), work))
    }
}

/// Assigns the group identity of every recursive generated function not yet assigned.
pub fn xa_trxu_group_loop(gen: Val, rmap: Val, all: Val, tbl: Val) -> Val {
    if gen.is_none() {
        tbl
    } else if al_truthy(&(xa_sb_has_p(nth(0, head(gen)), tbl))) {
        xa_trxu_group_loop(tail(gen), rmap, all, tbl)
    } else {
        let v = nth(0, head(gen));
        let rv = xa_trxu_reach(vec![v], rmap, None);
        if (xa_sb_has_p(v, rv)).is_none() {
            xa_trxu_group_loop(tail(gen), rmap, (if all.is_none() { xa_trxu_all_gen(gen, None) } else { all }), tbl)
        } else {
            let full = (if all.is_none() { xa_trxu_all_gen(gen, None) } else { all });
            let mem = xa_trxu_scc_members(xa_avl_keys_stk(vec![rv], None), v, rmap, full, None);
            xa_trxu_group_loop(tail(gen), rmap, full, xa_trxu_group_put(mem, tbl))
        }
    }
}

/// Index `low -> entry` of the generated list (built once, at the first function it is needed for).
pub fn xa_trxu_all_gen(gen: Val, acc: Val) -> Val {
    if gen.is_none() {
        acc
    } else {
        xa_trxu_all_gen(tail(gen), xa_avl_put(nth(0, head(gen)), head(gen), acc))
    }
}

/// Entries of the strongly connected component of `v`: `v` and every name it reaches that reaches it back.
pub fn xa_trxu_scc_members(ks: Val, v: Val, rmap: Val, full: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else if ((head(ks) == v) || al_truthy(&(xa_sb_has_p(v, xa_trxu_reach(vec![head(ks)], rmap, None))))) {
        let h = xa_avl_get(head(ks), full);
        xa_trxu_scc_members(tail(ks), v, rmap, full, (if h.is_none() { acc } else { cons(tail(h), acc) }))
    } else {
        xa_trxu_scc_members(tail(ks), v, rmap, full, acc)
    }
}

/// Gives every member of one group its identity: members ordered by canonical signature, then by body text with
/// member references made anonymous, then by name; member references replaced by their local index; the group
/// text hashed with the member's own index, so two units' groups fold member by member exactly when the whole
/// groups agree.
pub fn xa_trxu_group_put(mem: Val, tbl: Val) -> Val {
    let ord = xa_trxu_order(mem);
    let txt = xa_trxu_group_text(ord, ord, 0, "");
    xa_trxu_group_assign(ord, txt, 0, tbl)
}

/// Members sorted by `(signature, anonymized body, name)`. Each key renders a member's text once per group member,
/// which is quadratic in the group size; trait instances form small groups.
pub fn xa_trxu_order(mem: Val) -> Val {
    let km = xa_trxu_order_keys(mem, mem, None);
    xa_trmp_env_vals(xa_avl_keys_stk(vec![km], None), km, None)
}

/// AVL map from each member's sort key to its entry.
pub fn xa_trxu_order_keys(ms: Val, all: Val, acc: Val) -> Val {
    if ms.is_none() {
        acc
    } else {
        let e = head(ms);
        xa_trxu_order_keys(tail(ms), all, xa_avl_put(
            concat(nth(3, e), concat(" |b ", concat(xa_trxu_anon(nth(2, e), all, "#<grp>"), concat(" |n ", nth(0, e))))),
            e,
            acc
        ))
    }
}

/// A text with every whole-token occurrence of each member's name replaced by `rep`.
pub fn xa_trxu_anon(s: Val, ms: Val, rep: Val) -> Val {
    if ms.is_none() {
        s
    } else {
        xa_trxu_anon(xa_trxu_replace(s, nth(1, head(ms)), rep, 0, ""), tail(ms), rep)
    }
}

/// Replaces every whole-token occurrence of `pat` in `s` (delimited by start, end, space, quote or a paren).
pub fn xa_trxu_replace(s: Val, pat: Val, rep: Val, i: Val, acc: Val) -> Val {
    let j = (if (pat.len() == 0) { -1 } else { string_find(s, pat, i) });
    if (j < 0) {
        concat(acc, (&s[i..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if (al_truthy(&(xa_trxu_delim_p(s, (j - 1)))) && al_truthy(&(xa_trxu_delim_p(s, (j + pat.len()))))) {
        xa_trxu_replace(s, pat, rep, (j + pat.len()), concat(acc, concat((&s[i..j] /* approximate: byte-string sub, panics off a UTF-8 boundary */), rep)))
    } else {
        xa_trxu_replace(s, pat, rep, (j + pat.len()), concat(acc, (&s[i..(j + pat.len())] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
    }
}

/// Tests whether position `k` of `s` is outside it or a token delimiter.
pub fn xa_trxu_delim_p(s: Val, k: Val) -> Val {
    if (k < 0) {
        true
    } else {
        if (k >= s.len()) {
            true
        } else {
            {
                let c = al_at(s, k);
                ((c == 32) || ((c == 34) || ((c == 40) || ((c == 41) || ((c == 10) || (c == 58))))))
            }
        }
    }
}

/// Canonical text of an ordered group: each member's name, signature and body with member references as local
/// indices. The names keep two groups whose bodies agree but whose members are different symbols (`{even, odd1}`
/// against `{even, odd2}`) apart; references outside the group stay spelled by name in the bodies.
pub fn xa_trxu_group_text(ord: Val, all: Val, i: Val, acc: Val) -> Val {
    if ord.is_none() {
        acc
    } else {
        xa_trxu_group_text(tail(ord), all, (i + 1), concat(acc, concat(" |m ", concat(nth(0, head(ord)), concat(" |s ", concat(nth(3, head(ord)), concat(" |b ", xa_trxu_index_refs(nth(2, head(ord)), all, 0))))))))
    }
}

/// A member text with each member name replaced by `#<grp:i>`, `i` its position in the order.
pub fn xa_trxu_index_refs(s: Val, all: Val, i: Val) -> Val {
    if all.is_none() {
        s
    } else {
        xa_trxu_index_refs(xa_trxu_replace(s, nth(1, head(all)), concat("#<grp:", concat(i.to_string(), ">")), 0, ""), tail(all), (i + 1))
    }
}

/// Records `low -> identity` for each ordered member.
pub fn xa_trxu_group_assign(ord: Val, txt: Val, i: Val, tbl: Val) -> Val {
    if ord.is_none() {
        tbl
    } else {
        xa_trxu_group_assign(tail(ord), txt, (i + 1), xa_avl_put(
            nth(0, head(ord)),
            (1 | xa_trmp_gen_ident(concat(txt, concat(" |self ", i.to_string())))),
            tbl
        ))
    }
}

/// Tests whether every string of a list is a valid published trait name.
pub fn xa_trxu_tnames_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if al_truthy(&(xa_trxu_tname_p(head(xs)))) {
        xa_trxu_tnames_p(tail(xs))
    } else {
        None
    }
}

/// Tests whether every impl variable of a slot occurs in the targets.
pub fn xa_trxu_ivars_in_p(es: Val, ts: Val) -> Val {
    if pairp(es).is_none() {
        true
    } else if al_truthy(&(xa_sb_has_p(head(head(es)), xa_tgx_syms(vec![ts], None)))) {
        xa_trxu_ivars_in_p(tail(es), ts)
    } else {
        None
    }
}

/// The mangled component a target list stands for under the parameterized-impl naming contract: per position `zv`
/// for an impl variable, the z-encoded name of a named type, the z-encoded head of a constructor pattern, joined by
/// `__`; nil for any other shape. It mirrors `xa-trmp-patterns-comp` (and `xa-tr-zenc` of the constructor for a
/// single-parameter trait), and the linker's `xal-xu-targets-comp`.
pub fn xa_trxu_targets_comp(ts: Val, ivs: Val, acc: Val) -> Val {
    if pairp(ts).is_none() {
        acc
    } else {
        let t0 = head(ts);
        let c = (if (symbolp(t0) &&
            (!t0.is_none()) &&
            al_truthy(&(xa_str_in_list_p(string_downcase(t0.to_string()), ivs)))) { "zv" } else { (if (symbolp(t0) && (!t0.is_none())) { xa_tr_zenc(t0.to_string()) } else { (if (pairp(t0) && symbolp(head(t0)) && (!head(t0).is_none())) { xa_tr_zenc(head(t0).to_string()) } else { None }) }) });
        if c.is_none() {
            None
        } else {
            xa_trxu_targets_comp(tail(ts), ivs, (if acc.is_none() { c } else { concat(acc, concat("__", c)) }))
        }
    }
}

/// Tests whether a parameterized impl can be transported: its targets mangle to its own component under
/// `xa-trxu-targets-comp` (an exotic target such as a record type is refused instead).
pub fn xa_trxu_pimpl_shape_ok_p(comp: Val, targets: Val, ivars: Val) -> Val {
    (xa_trxu_targets_comp(targets, xa_tr_low_list(xa_tr_binder_syms(ivars, None), None), None) == comp)
}

/// Drops the Wave-T18E records of traits a module keeps private, exactly as `xa-xif-pub-trait-metas` drops their
/// trait and impl records (the linker ties every such record to a published trait or impl record), keeping every
/// Wave-T14 record.
pub fn xa_trxu_pub_recs(recs: Val, privmap: Val, sig_types: Val, acc: Val) -> Val {
    if privmap.is_none() {
        recs
    } else if pairp(recs).is_none() {
        reverse(acc)
    } else if xa_trxu_meta_p(head(recs)).is_none() {
        xa_trxu_pub_recs(tail(recs), privmap, sig_types, cons(head(recs), acc))
    } else {
        let nm = string_downcase(nth(1, head(recs)));
        xa_trxu_pub_recs(tail(recs), privmap, sig_types, if ((xa_mod_priv_hit(nm, privmap)).is_none() || al_truthy(&(xa_sb_has_p(nm, sig_types)))) {
            cons(head(recs), acc)
        } else {
            acc
        })
    }
}

/// Rejects a link entry of an imported template that claims a module-qualified function public (`pub` = t) while
/// that module, as this unit sees its `__xa_mod_meta`, does not export it, or while this unit sees no such module:
/// a forged claim would let the instance link another module's private helper. A private entry is tied to the
/// record's own module by validation, and the linker checks the same claims against the publishing unit.
pub fn xa_trxu_chk_pub_link(nm: Val, pub_: Val, mods: Val) -> Val {
    let m = xa_tr_name_mod(nm);
    if (pub_.is_none() || m.is_none()) {
        true
    } else if al_truthy(&({
        let hit = xa_avl_get(m, mods);
        if al_truthy(&(hit)) {
            xa_sb_has_p(tail(xa_split_mod_prefix(nm)), nth(0, tail(hit)))
        } else {
            None
        }
    })) {
        true
    } else {
        panic!("{}", concat("Module error: ", concat(nm, " is linked as a public function by a template of a separately compiled unit, but its module does not export it")));
    }
}

/// Pass B call-result types of sibling functions (Wave-T20): each plain `xif-sig` stub, its aliases expanded and its
/// dyn types rewritten to this unit's nominals, is recorded as `xf:<name>`, a fallback `xa-tr-call-ty` reads only
/// when no local definition answers, so `(read-key (mk-mem) "k")` dispatches on a sibling's `(dyn Source)` result.
pub fn xa_trxu_seed_sigs(items: Val, ifm: Val, ctx: Val) -> Val {
    if items.is_none() {
        ctx
    } else {
        let it = head(items);
        xa_trxu_seed_sigs(tail(items), ifm, if (al_truthy(&(xa_xif_item_kind_p(it, "xif-sig"))) &&
                stringp(nth(1, it)) &&
                pairp(tail(tail(tail(it))))) {
            xa_trxu_seed_sig(nth(1, it), nth(3, it), ifm, ctx)
        } else {
            ctx
        })
    }
}

/// Records one sibling stub `(def hdr params -> ret ...)` under its interface name and its header name.
pub fn xa_trxu_seed_sig(nm: Val, stub0: Val, ifm: Val, ctx: Val) -> Val {
    let stub1 = if ifm.is_none() {
        stub0
    } else {
        {
            let ex = xa_expand_type_aliases_if(vec![stub0], ifm);
            if pairp(ex) {
                head(ex)
            } else {
                stub0
            }
        }
    };
    let specs = xa_trdyn_collect(vec![stub1], None, sym("all"));
    let ctx0 = if specs.is_none() {
        ctx
    } else {
        xa_trdyn_note_noms(xa_trdyn_collect(vec![stub1], None, ctx), ctx)
    };
    let stub = (if specs.is_none() { stub1 } else { xa_trdyn_rw(stub1, ctx0) });
    let hdr = (if (pairp(stub) && pairp(tail(stub))) { nth(1, stub) } else { None });
    let sig = if (pairp(hdr) && xa_trxu_plain_hdr_p(tail(hdr)).is_none()) {
        None
    } else {
        xa_trxu_stub_sig(stub, hdr)
    };
    if sig.is_none() {
        ctx0
    } else {
        let c1 = xa_avl_put(concat("xf:", string_downcase(nm)), sig, ctx0);
        let hn = xa_def_hdr_name(hdr);
        if (symbolp(hn) && (!hn.is_none())) {
            xa_avl_put(concat("xf:", string_downcase(hn.to_string())), sig, c1)
        } else {
            c1
        }
    }
}

/// `(params ret-or-nil tpset ret)` of a stub with a declared return, the `f:` record shape; nil otherwise.
pub fn xa_trxu_stub_sig(stub: Val, hdr: Val) -> Val {
    let sig = (if pairp(tail(tail(stub))) { xa_split_defun_sig(tail(tail(tail(stub)))) } else { None });
    let tpset = (if pairp(hdr) { xa_str_list_to_avl(xa_fev_sym_names(tail(hdr), None), None) } else { None });
    let ret = (if (al_truthy(&(sig)) && al_truthy(&(nth(0, sig)))) { nth(1, sig) } else { None });
    if ret.is_none() {
        None
    } else {
        vec![nth(2, stub), (if al_truthy(&(xa_tr_ty_open_p(ret, tpset))) { None } else { ret }), tpset, ret]
    }
}

/// True when a generic stub header lists only type and effect parameter names (no constraint, no keyword).
pub fn xa_trxu_plain_hdr_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (symbolp(head(xs)) && (!head(xs).is_none()) && (!(al_at(head(xs).to_string(), 0) == 58))) {
        xa_trxu_plain_hdr_p(tail(xs))
    } else {
        None
    }
}

/// `xa-tr-call-ty` fallback for a name no local definition, constructor or accessor answers: a sibling function's
/// recorded result (instantiated at the call's argument types when generic), else the builtin's type.
pub fn xa_trxu_xf_ty(hn0: Val, hn: Val, tys: Val, ctx: Val) -> Val {
    let xf = xa_avl_get(concat("xf:", hn0), ctx);
    if xf.is_none() {
        xa_tr_builtin_ty(hn, tys)
    } else if (nth(2, tail(xf))).is_none() {
        nth(1, tail(xf))
    } else {
        xa_tr_inst_ret(nth(3, tail(xf)), nth(0, tail(xf)), tys, nth(2, tail(xf)))
    }
}

