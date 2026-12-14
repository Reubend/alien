// [Alien pure view (rust) | 234 fns, 0 structs | 0 effectful]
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

/// Work budget shared by projection normalization, bound checking and parameterized-impl search per resolution.
pub fn xa_trmp_budget() -> Val {
    4096
}

/// Every type parameter of a trait record, in declaration order (a Wave-T11 record carries only the first).
pub fn xa_trmp_trec_tps(trec: Val) -> Val {
    let tps = xa_nth_safe(4, trec);
    if pairp(tps) {
        tps
    } else {
        vec![nth(1, trec)]
    }
}

/// Number of type parameters of a trait record.
pub fn xa_trmp_trec_n(trec: Val) -> Val {
    xa_list_len(xa_trmp_trec_tps(trec))
}

/// Supertraits of a trait record as `(super-low index ...)` entries; a Wave-T11 record maps its identity supers.
pub fn xa_trmp_trec_smaps(trec: Val) -> Val {
    let sm = xa_nth_safe(5, trec);
    if pairp(sm) {
        sm
    } else {
        xa_trmp_ident_smaps(xa_nth_safe(3, trec), None)
    }
}

/// Identity index maps `(s 0)` of the Wave-T11 supertrait names of a single-parameter trait.
pub fn xa_trmp_ident_smaps(ss: Val, acc: Val) -> Val {
    if pairp(ss).is_none() {
        reverse(acc)
    } else {
        xa_trmp_ident_smaps(tail(ss), cons(vec![head(ss), 0], acc))
    }
}

/// Associated type declarations of a trait record, `((name-low disp (bound-low ...)) ...)`.
pub fn xa_trmp_trec_assocs(trec: Val) -> Val {
    xa_nth_safe(6, trec)
}

/// Trait record of a lowercase trait name, or nil.
pub fn xa_trmp_trec(tlow: Val, ctx: Val) -> Val {
    let h = xa_avl_get(concat("t:", tlow), ctx);
    if h.is_none() {
        None
    } else {
        tail(h)
    }
}

/// Tests whether a trait takes the Wave-T15 path: several parameters, associated types or index-mapped supers.
pub fn xa_trmp_mp_trec_p(trec: Val) -> Val {
    pairp(xa_nth_safe(4, trec))
}

/// Tests whether a datum is a keyword symbol such as `:type` or `:where`.
pub fn xa_trmp_kw_p(x: Val) -> Val {
    (
        symbolp(x) &&
        ((!x.is_none()) && ((x.to_string().len() > 1) && (al_at(x.to_string(), 0) == 58)))
    )
}

/// Tests whether a datum is the `:type` keyword that heads an associated type entry.
pub fn xa_trmp_type_kw_p(x: Val) -> Val {
    (symbolp(x) && ((!x.is_none()) && (string_downcase(x.to_string()) == ":type")))
}

/// Tests whether a trait or impl body entry is an associated type entry `(:type ...)`.
pub fn xa_trmp_assoc_entry_p(e: Val) -> Val {
    (if pairp(e) { xa_trmp_type_kw_p(head(e)) } else { None })
}

/// Position of a string in a list, or -1.
pub fn xa_trmp_index_of(s: Val, xs: Val, i: Val) -> Val {
    if pairp(xs).is_none() {
        -1
    } else if (s == head(xs)) {
        i
    } else {
        xa_trmp_index_of(s, tail(xs), (i + 1))
    }
}

/// Elements of `xs` at each index of `is`, in index order (nil for an out-of-range index).
pub fn xa_trmp_pick(xs: Val, is: Val, acc: Val) -> Val {
    if pairp(is).is_none() {
        reverse(acc)
    } else {
        xa_trmp_pick(xs, tail(is), cons(xa_nth_safe(head(is), xs), acc))
    }
}

/// AVL substitution binding each name of `ns` to the element of `tys` in the same position.
pub fn xa_trmp_zip_avl(ns: Val, tys: Val, acc: Val) -> Val {
    if (pairp(ns).is_none() || pairp(tys).is_none()) {
        acc
    } else {
        xa_trmp_zip_avl(tail(ns), tail(tys), xa_avl_put(head(ns), head(tys), acc))
    }
}

/// Joins a list of strings with a separator.
pub fn xa_trmp_join(xs: Val, sep: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        acc
    } else if (acc == "") {
        xa_trmp_join(tail(xs), sep, head(xs))
    } else {
        xa_trmp_join(tail(xs), sep, concat(acc, concat(sep, head(xs))))
    }
}

/// Display form of a type tuple in diagnostics: `(i64 str)`.
pub fn xa_trmp_tuple_show(tys: Val) -> Val {
    format_sexp(tys)
}

/// Canonical identity of a concrete type tuple: the Wave-T11 identity for one position, else the printed list
/// of the per-position structural keys (printing is injective under the One Reader rule).
pub fn xa_trmp_tuple_ident(tys: Val) -> Val {
    if tail(tys).is_none() {
        xa_tr_ty_ident(head(tys))
    } else {
        format_sexp(xa_trmp_keys(tys, None))
    }
}

/// Structural keys of every type of a list.
pub fn xa_trmp_keys(tys: Val, acc: Val) -> Val {
    if pairp(tys).is_none() {
        reverse(acc)
    } else {
        xa_trmp_keys(tail(tys), cons(xa_tr_ty_key(head(tys)), acc))
    }
}

/// Mangled component of a type tuple: per-position components joined by `__`, or nil when one has none.
pub fn xa_trmp_tuple_comp(tys: Val, acc: Val) -> Val {
    if pairp(tys).is_none() {
        acc
    } else {
        let c = xa_tr_ty_comp(head(tys));
        if c.is_none() {
            None
        } else if acc.is_none() {
            xa_trmp_tuple_comp(tail(tys), c)
        } else {
            xa_trmp_tuple_comp(tail(tys), concat(acc, concat("__", c)))
        }
    }
}

/// Validates the type parameter list of a multi-parameter trait header into lowercase names.
pub fn xa_trmp_chk_tparams(xs: Val, disp: Val, seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs).is_none() {
        panic!("{}", concat("Trait error: malformed header of trait ", disp));
    } else {
        let p = head(xs);
        let raw = (if (symbolp(p) && (!p.is_none())) { p.to_string() } else { "" });
        let low = string_downcase(raw);
        if al_truthy(&(xa_trmp_kw_p(p))) {
            panic!("{}", concat("Type error: keyword ", concat(raw, " is not a type parameter")));
        } else if al_truthy(&(xa_sym_bang_p(p))) {
            panic!("{}", concat("Trait error: invalid effect parameter ", concat(raw, concat(" in the header of trait ", disp))));
        } else if ((raw == "") ||
            al_truthy(&(xa_prim_type_name_p(low))) ||
            (string_find(raw, "/", 0) >= 0) ||
            (al_at(raw, 0) == 32)) {
            panic!("{}", concat("Trait error: invalid type parameter ", concat((if (raw == "") { format_sexp(p) } else { raw }), concat(" in trait ", disp))));
        } else if al_truthy(&(xa_sb_has_p(low, seen))) {
            panic!("{}", concat("Trait error: trait ", concat(disp, concat(" declares type parameter ", concat(raw, " twice")))));
        } else {
            xa_trmp_chk_tparams(tail(xs), disp, xa_avl_put(low, true, seen), cons(low, acc))
        }
    }
}

/// Tests whether a trait declaration needs the Wave-T15 path: several header parameters, an associated type entry,
/// or a supertrait applied to anything but the trait's single parameter.
pub fn xa_trmp_trait_form_p(f: Val) -> Val {
    let hdr = (if pairp(tail(f)) { nth(1, f) } else { None });
    if pairp(hdr) {
        if al_truthy(&(xa_proper_list_p(hdr))) {
            if pairp(tail(hdr)) {
                if pairp(tail(tail(hdr))) {
                    true
                } else {
                    al_or(
                        xa_trmp_kw_p(nth(1, hdr)),
                        || al_or(
                            xa_decl_name_bad_p(head(hdr)),
                            || al_or(
                                xa_decl_name_bad_p(nth(1, hdr)),
                                || al_or(
                                    xa_trmp_has_assoc_p(tail(tail(f))),
                                    || xa_trmp_nonident_super_p(tail(tail(f)), nth(1, hdr))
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
}

/// Tests whether a trait body declares an associated type.
pub fn xa_trmp_has_assoc_p(xs: Val) -> Val {
    if pairp(xs).is_none() {
        None
    } else if al_truthy(&(xa_trmp_assoc_entry_p(head(xs)))) {
        true
    } else {
        xa_trmp_has_assoc_p(tail(xs))
    }
}

/// Tests whether a `:super` clause applies a supertrait to anything other than the single parameter `tp`.
pub fn xa_trmp_nonident_super_p(xs: Val, tp: Val) -> Val {
    if (if pairp(xs) {
        if al_truthy(&(xa_tr_super_kw_p(head(xs)))) {
            (pairp(tail(xs)) && pairp(nth(1, xs)))
        } else {
            None
        }
    } else {
        None
    }).is_none() {
        None
    } else {
        let spec = nth(1, xs);
        xa_trmp_nonident_loop((if symbolp(head(spec)) { vec![spec] } else { spec }), tp)
    }
}

/// Scans supertrait entries for one that is not a single-argument `(Super x)` (the Wave-T11 path validates those,
/// with its own diagnostics, when the declaring trait has one parameter).
pub fn xa_trmp_nonident_loop(es: Val, tp: Val) -> Val {
    if pairp(es).is_none() {
        None
    } else if (pairp(head(es)) && pairp(tail(head(es))) && tail(tail(head(es))).is_none()) {
        xa_trmp_nonident_loop(tail(es), tp)
    } else {
        true
    }
}

/// Validates one `(Super tpi ... [E ...])` supertrait entry of a Wave-T15 trait into `(super-low index ...)`: the
/// supertrait must be declared, applied at its own arity, to parameters of the declaring trait (trailing effect
/// arguments, Wave-T18 rule 15, are validated and recorded by `xa-tref-super-effs`).
pub fn xa_trmp_super_entry(e: Val, disp: Val, low: Val, tps: Val, ctx: Val) -> Val {
    let _sh = if (pairp(e) &&
            al_truthy(&(xa_proper_list_p(e))) &&
            symbolp(head(e)) &&
            (!head(e).is_none()) &&
            pairp(tail(e))) {
        true
    } else {
        panic!("{}", concat("Trait error: trait ", concat(disp, " has a malformed :super clause")))
    };
    let sdisp = head(e).to_string();
    let slow = string_downcase(sdisp);
    let _self = if (slow == low) {
        panic!("{}", concat("Trait error: trait ", concat(disp, " is its own supertrait")))
    } else {
        true
    };
    let srec = xa_trmp_trec(slow, ctx);
    let prov = (if srec.is_none() { xa_sb_has_p(" ?iface", ctx) } else { None });
    let _k = if (srec.is_none() && prov.is_none()) {
        panic!("{}", concat("Trait error: unknown supertrait ", concat(sdisp, concat(" of trait ", disp))))
    } else {
        true
    };
    let targs = tail(xa_tref_strip_app(e));
    let _ar = if al_truthy(&(prov)) {
        true
    } else {
        xa_trmp_chk_arity(sdisp, xa_trmp_trec_n(srec), xa_list_len(targs))
    };
    let idx = xa_trmp_super_idxs(targs, tps, sdisp, disp, None);
    let _cy = if al_truthy(&(xa_tr_eff_member_p(low, xa_trmp_super_names_close(vec![slow], ctx)))) {
        panic!("{}", concat("Trait error: supertrait cycle between ", concat(disp, concat(" and ", sdisp))))
    } else {
        true
    };
    cons(slow, idx)
}

/// Fails with the Section 2.9 arity diagnostic unless a trait application has the trait's own arity.
pub fn xa_trmp_chk_arity(tdisp: Val, want: Val, got: Val) -> Val {
    if (want == got) {
        true
    } else {
        panic!("{}", concat("Type error: trait ", concat(tdisp, concat(" expects ", concat(want.to_string(), concat((if (want == 1) { " type argument, got " } else { " type arguments, got " }), got.to_string()))))));
    }
}

/// Indices into the declaring trait's parameters of every argument of a supertrait entry.
pub fn xa_trmp_super_idxs(xs: Val, tps: Val, sdisp: Val, disp: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        reverse(acc)
    } else {
        let a = head(xs);
        let i = (if symbolp(a) { xa_trmp_index_of(string_downcase(a.to_string()), tps, 0) } else { -1 });
        if (i < 0) {
            panic!("{}", concat("Trait error: supertrait ", concat(sdisp, concat(" of trait ", concat(disp, concat(" must be applied to type parameters of ", disp))))));
        } else {
            xa_trmp_super_idxs(tail(xs), tps, sdisp, disp, cons(i, acc))
        }
    }
}

/// Transitive supertrait names of a work list (each visited once, the walk bounded), over index-mapped records.
pub fn xa_trmp_super_names_close(work: Val, ctx: Val) -> Val {
    xa_trmp_snc_loop(work, ctx, None, None, 0)
}

/// Breadth-first walk of `xa-trmp-super-names-close`.
pub fn xa_trmp_snc_loop(work: Val, ctx: Val, seen: Val, acc: Val, n: Val) -> Val {
    if (pairp(work).is_none() || (n > xa_tr_super_cap())) {
        reverse(acc)
    } else if al_truthy(&(xa_sb_has_p(head(work), seen))) {
        xa_trmp_snc_loop(tail(work), ctx, seen, acc, (n + 1))
    } else {
        let r = xa_trmp_trec(head(work), ctx);
        xa_trmp_snc_loop(xa_append_fast(
            tail(work),
            (if r.is_none() { None } else { xa_trmp_smap_names(xa_trmp_trec_smaps(r), None) })
        ), ctx, xa_avl_put(head(work), true, seen), cons(head(work), acc), (n + 1))
    }
}

/// Supertrait names of a list of index-mapped entries.
pub fn xa_trmp_smap_names(sm: Val, acc: Val) -> Val {
    if pairp(sm).is_none() {
        reverse(acc)
    } else {
        xa_trmp_smap_names(tail(sm), cons(head(head(sm)), acc))
    }
}

/// Validates every supertrait entry of a Wave-T15 trait, dropping an exact repeat.
pub fn xa_trmp_super_entries(es: Val, disp: Val, low: Val, tps: Val, ctx: Val, acc: Val) -> Val {
    if pairp(es).is_none() {
        reverse(acc)
    } else {
        let e = xa_trmp_super_entry(head(es), disp, low, tps, ctx);
        xa_trmp_super_entries(tail(es), disp, low, tps, ctx, (if al_truthy(&(xa_trmp_entry_member_p(e, acc))) { acc } else { cons(e, acc) }))
    }
}

/// Tests whether an index-mapped supertrait entry is already in a list.
pub fn xa_trmp_entry_member_p(e: Val, es: Val) -> Val {
    if pairp(es).is_none() {
        None
    } else if (format_sexp(e) == format_sexp(head(es))) {
        true
    } else {
        xa_trmp_entry_member_p(e, tail(es))
    }
}

/// Wave-T11 identity supertrait names of a single-parameter trait: entries applying a unary super to index 0.
pub fn xa_trmp_ident_names(sm: Val, n: Val, acc: Val) -> Val {
    if (pairp(sm).is_none() || (n > 1)) {
        reverse(acc)
    } else if ((xa_list_len(head(sm)) == 2) && (nth(1, head(sm)) == 0)) {
        xa_trmp_ident_names(tail(sm), n, cons(head(head(sm)), acc))
    } else {
        xa_trmp_ident_names(tail(sm), n, acc)
    }
}

/// Splits a trait body into `(assoc-entries . method-entries)`, keeping source order inside each.
pub fn xa_trmp_split_assocs(xs: Val, as_: Val, ms: Val) -> Val {
    if pairp(xs).is_none() {
        cons(reverse(as_), reverse(ms))
    } else if al_truthy(&(xa_trmp_assoc_entry_p(head(xs)))) {
        xa_trmp_split_assocs(tail(xs), cons(head(xs), as_), ms)
    } else {
        xa_trmp_split_assocs(tail(xs), as_, cons(head(xs), ms))
    }
}

/// Validates the Wave-T15 trait form `(trait (T a b ...) [:super ...] [(:type A ...)] method ...)` into the trait
/// table, with its methods (`m:`) and associated type names (`at:`) in the program-wide member namespace.
pub fn xa_trmp_add_trait(f: Val, ctx: Val) -> Val {
    let hdr = nth(1, f);
    let _sh = if (al_truthy(&(xa_proper_list_p(f))) &&
            pairp(hdr) &&
            al_truthy(&(xa_proper_list_p(hdr))) &&
            symbolp(head(hdr)) &&
            (!head(hdr).is_none())) {
        true
    } else {
        panic!("{}", "Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...)")
    };
    let disp = head(hdr).to_string();
    let low = string_downcase(disp);
    let _sp = xa_rec_chk_decl_name(disp);
    let _nmok = if (al_truthy(&(xa_builtin_type_name_p(xa_tr_base_name(low)))) ||
            xa_tr_qual_name_ok_p(low).is_none() ||
            al_truthy(&(xa_decl_name_bad_p(head(hdr))))) {
        panic!("{}", concat("Trait error: invalid trait name ", disp))
    } else {
        true
    };
    let eps = xa_tref_hdr_eps(tail(hdr), disp, None, None);
    let thdr = xa_tref_hdr_types(tail(hdr), None);
    let _np = if pairp(thdr) {
        true
    } else {
        panic!("{}", concat("Trait error: trait ", concat(disp, " expects at least 1 type parameter")))
    };
    let tps = xa_trmp_chk_tparams(thdr, disp, None, None);
    let _dup = if al_truthy(&(xa_sb_has_p(concat("t:", low), ctx))) {
        panic!("{}", concat("Trait error: duplicate trait ", disp))
    } else {
        true
    };
    let sp = xa_tr_split_super(tail(tail(f)), disp);
    let smaps = xa_trmp_super_entries(head(sp), disp, low, tps, ctx, None);
    let sa = xa_trmp_split_assocs(tail(sp), None, None);
    let assocs = xa_trat_parse_decls(head(sa), disp, low, tps, ctx, None, None);
    let ms = tail(sa);
    let _m0 = if pairp(ms) {
        true
    } else {
        panic!("{}", concat("Trait error: trait ", concat(disp, " declares no methods")))
    };
    let ms2 = xa_trat_expand_bare_ms(ms, assocs, tps, None);
    let tp1 = (if tail(tps).is_none() { head(tps) } else { None });
    let actx = xa_trat_add_names(assocs, low, ctx);
    let recs0 = xa_tr_exp_recs(xa_tr_parse_methods(ms2, disp, tp1, actx, None, None), tps, actx, None);
    let recs = xa_trmp_method_dets(recs0, tps, disp, actx, None);
    let _mm = xa_tr_chk_method_mods(recs, xa_tr_name_mod(low), disp);
    let eff = xa_tref_with_super_effs(
        xa_tref_chk_trait(recs, eps, disp),
        xa_tref_super_effs(head(sp), eps, disp, ctx, None)
    );
    let rec = xa_tref_trec_with_eff(
        vec![disp, head(tps), recs, xa_trmp_ident_names(smaps, xa_list_len(tps), None), tps, smaps, assocs],
        eff
    );
    let ctx1 = xa_avl_put(concat("t:", low), rec, actx);
    xa_tr_add_methods(recs, low, ctx1)
}

/// Determinacy and mention check of each method of a Wave-T15 trait: every trait parameter must occur in a
/// parameter type or the return type outside projection arguments. Slot 5 becomes the first-parameter dispatch
/// index of the first trait parameter (-1 when none) and slot 8 the record `((tp . arg-index-or-nil) ...)`.
pub fn xa_trmp_method_dets(recs: Val, tps: Val, disp: Val, ctx: Val, acc: Val) -> Val {
    if recs.is_none() {
        reverse(acc)
    } else {
        let r = head(recs);
        let dets = xa_trmp_dets_of(tps, nth(2, r), nth(3, r), nth(1, r), disp, ctx, None);
        let single = tail(tps).is_none();
        let idx = (if al_truthy(&(single)) { nth(5, r) } else { xa_tr_disp_idx(nth(2, r), head(tps), 0) });
        xa_trmp_method_dets(tail(recs), tps, disp, ctx, cons(
            vec![
                nth(0, r),
                nth(1, r),
                nth(2, r),
                nth(3, r),
                nth(4, r),
                idx,
                xa_nth_safe(6, r),
                xa_nth_safe(7, r),
                dets
            ],
            acc
        ))
    }
}

/// Determinacy entries of one method: the first parameter whose type mentions each trait parameter, nil when only
/// the return type mentions it, and the Section 2.9 diagnostic when neither does.
pub fn xa_trmp_dets_of(tps: Val, ps: Val, ret: Val, mdisp: Val, disp: Val, ctx: Val, acc: Val) -> Val {
    if tps.is_none() {
        reverse(acc)
    } else {
        let tp = head(tps);
        let i = xa_trmp_param_mention(ps, tp, 0, ctx);
        let _m = if ((i >= 0) || al_truthy(&(xa_trmp_mentions_p(ret, tp, ctx)))) {
            true
        } else {
            panic!("{}", concat("Trait error: method ", concat(mdisp, concat(" of trait ", concat(disp, concat(" does not mention type parameter ", tp))))))
        };
        xa_trmp_dets_of(tail(tps), ps, ret, mdisp, disp, ctx, cons(cons(tp, (if (i >= 0) { i } else { None })), acc))
    }
}

/// Index of the first `(name . type)` parameter whose type mentions `tp` outside projections, or -1.
pub fn xa_trmp_param_mention(ps: Val, tp: Val, i: Val, ctx: Val) -> Val {
    if pairp(ps).is_none() {
        -1
    } else if al_truthy(&(xa_trmp_mentions_p(tail(head(ps)), tp, ctx))) {
        i
    } else {
        xa_trmp_param_mention(tail(ps), tp, (i + 1), ctx)
    }
}

/// Tests whether a type expression mentions the type variable `tp` outside the arguments of a projection.
pub fn xa_trmp_mentions_p(ty: Val, tp: Val, ctx: Val) -> Val {
    xa_trmp_mentions_loop(vec![ty], tp, ctx)
}

/// Explicit-stack walk of `xa-trmp-mentions-p`.
pub fn xa_trmp_mentions_loop(stk: Val, tp: Val, ctx: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if x.is_none() {
            xa_trmp_mentions_loop(rem, tp, ctx)
        } else if symbolp(x) {
            if (string_downcase(x.to_string()) == tp) {
                true
            } else {
                xa_trmp_mentions_loop(rem, tp, ctx)
            }
        } else if (pairp(x) && al_truthy(&(xa_trat_proj_p(x, ctx)))) {
            xa_trmp_mentions_loop(rem, tp, ctx)
        } else if pairp(x) {
            xa_trmp_mentions_loop(cons(head(x), cons(tail(x), rem)), tp, ctx)
        } else {
            xa_trmp_mentions_loop(rem, tp, ctx)
        }
    }
}

/// Environment mode of `xa-tr-subst-tp` (a nil type parameter): with a `" ?bare"` entry the bare associated type
/// names of the map it holds are expanded, otherwise every trait parameter is substituted at once through the
/// AVL map `env`, which is how an impl of a multi-parameter trait instantiates its signatures and default bodies.
pub fn xa_trmp_subst_mode(ty: Val, env: Val) -> Val {
    let h = xa_avl_get(" ?bare", env);
    let nm = xa_avl_get(" ?norm", env);
    if (!h.is_none()) {
        xa_trat_bare_ty(ty, tail(h))
    } else if nm.is_none() {
        xa_tr_subst_env(ty, env)
    } else {
        let n = tail(nm);
        xa_trat_normalize(xa_tr_subst_env(ty, env), nth(0, n), vec![nth(1, n), nth(2, n), nth(3, n)])
    }
}

/// Tests whether an `(impl X Y ...)` form is parameterized: `Y` is a proper list headed by a symbol that is no
/// definition keyword (`def`, `defun`, `def-`, `defun-local`, by base name) and no keyword such as `:type`. Every
/// reader of impl headers shares this rule, so `(impl (T i64) (def- m ...))` is a concrete impl everywhere.
pub fn xa_trmp_pimpl_form_p(f: Val) -> Val {
    if pairp(tail(f)) {
        if pairp(tail(tail(f))) {
            if pairp(nth(1, f)) {
                if pairp(nth(2, f)) {
                    if al_truthy(&(xa_proper_list_p(nth(2, f)))) {
                        (
                            symbolp(head(nth(2, f))) &&
                            (
                                (!((head(nth(2, f))).is_none())) &&
                                (
                                    (xa_trmp_kw_p(head(nth(2, f)))).is_none() &&
                                    (xa_str_in(
                                        xa_tr_base_name(string_downcase((head(nth(2, f))).to_string())),
                                        "def",
                                        "defun",
                                        "def-",
                                        "defun-local"
                                    )).is_none()
                                )
                            )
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
    } else {
        None
    }
}

/// Trait application header of an impl form (`(Trait T ...)`), whichever of the two shapes it takes.
pub fn xa_trmp_impl_hdr(f: Val) -> Val {
    if al_truthy(&(xa_trmp_pimpl_form_p(f))) {
        xa_tref_strip_app(nth(2, f))
    } else if pairp(tail(f)) {
        xa_tref_strip_app(nth(1, f))
    } else {
        None
    }
}

/// Target types of an impl form, `(T1 ... Tn)`.
pub fn xa_trmp_impl_targets(f: Val) -> Val {
    let h = xa_trmp_impl_hdr(f);
    if pairp(h) {
        tail(h)
    } else {
        None
    }
}

/// Wave-T15 A+B: rejects an impl any of whose target positions is a structural record type, written directly or
/// through a type alias (impl variables shadow aliases of the same name). Records are not impl targets this wave.
pub fn xa_trmp_chk_rec_targets(f: Val, ctx: Val) -> Val {
    let ivs = (if al_truthy(&(xa_trmp_pimpl_form_p(f))) { xa_trmp_rec_ivars(nth(1, f), None) } else { None });
    xa_trmp_chk_rec_targets_loop(xa_trmp_impl_targets(f), ivs, ctx)
}

/// Walks the target positions of `xa-trmp-chk-rec-targets`, expanding aliases before the record test.
pub fn xa_trmp_chk_rec_targets_loop(tys: Val, ivs: Val, ctx: Val) -> Val {
    if pairp(tys).is_none() {
        true
    } else if (al_truthy(&(xa_rec_type_p(head(tys)))) ||
        (((symbolp(head(tys)) && (!head(tys).is_none())) ||
                (pairp(head(tys)) && al_truthy(&(xa_proper_list_p(head(tys)))) && symbolp(head(head(tys))))) &&
            al_truthy(&(xa_rec_type_p(xa_tr_exp_ty(head(tys), ivs, ctx)))))) {
        panic!("{}", "Impl error: a structural record type cannot be an impl target; wrap it in a struct");
    } else {
        xa_trmp_chk_rec_targets_loop(tail(tys), ivs, ctx)
    }
}

/// Lowercase names of a parameterized impl's variables, from `(a (b Trait ...) ...)`; malformed entries are skipped
/// here and reported by the impl's own validation.
pub fn xa_trmp_rec_ivars(xs: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        reverse(acc)
    } else if (symbolp(head(xs)) && (!head(xs).is_none())) {
        xa_trmp_rec_ivars(tail(xs), cons(string_downcase(head(xs).to_string()), acc))
    } else if (pairp(head(xs)) && symbolp(head(head(xs))) && (!head(head(xs)).is_none())) {
        xa_trmp_rec_ivars(tail(xs), cons(string_downcase(head(head(xs)).to_string()), acc))
    } else {
        xa_trmp_rec_ivars(tail(xs), acc)
    }
}

/// Tests whether an impl form takes the Wave-T15 lowering: its trait is a Wave-T15 trait, or its body binds an
/// associated type (rejected there when the trait declares none).
pub fn xa_trmp_impl_form_p(f: Val, ctx: Val) -> Val {
    let h = xa_trmp_impl_hdr(f);
    let trec = if (pairp(h) && symbolp(head(h)) && (!head(h).is_none())) {
        xa_trmp_trec(string_downcase(head(h).to_string()), ctx)
    } else {
        None
    };
    al_or(
        (if al_truthy(&(trec)) { xa_trmp_mp_trec_p(trec) } else { None }),
        || xa_trmp_has_assoc_p((if al_truthy(&(xa_trmp_pimpl_form_p(f))) { tail(tail(tail(f))) } else { tail(tail(f)) }))
    )
}

/// Parses one target position of an impl into its pattern; `ivs` names the impl's own variables.
pub fn xa_trmp_parse_pattern(ty: Val, ivs: Val, tdisp: Val, tydisp: Val, ctx: Val) -> Val {
    let nm = xa_tr_tyname(ty);
    if (al_truthy(&(nm)) && al_truthy(&(xa_str_in_list_p(nm, ivs)))) {
        vec![sym("v"), nm]
    } else if (al_truthy(&(nm)) &&
        (al_truthy(&(xa_tr_prim_type_p(nm))) || al_truthy(&(xa_sb_has_p(concat("ty:", nm), ctx))))) {
        vec![sym("c"), ty]
    } else if (pairp(ty) &&
        al_truthy(&(xa_proper_list_p(ty))) &&
        symbolp(head(ty)) &&
        (!head(ty).is_none()) &&
        pairp(tail(ty)) &&
        pairp(ivs)) {
        let h = string_downcase(head(ty).to_string());
        let vs = xa_tr_lows(tail(ty), None);
        let _ok = if ((xa_list_len(vs) == xa_list_len(tail(ty))) && al_truthy(&(xa_trmp_all_in_p(vs, ivs)))) {
            true
        } else {
            panic!("{}", concat("Impl error: target ", concat(tydisp, concat(" of trait ", concat(tdisp, " must apply each constructor to distinct impl variables")))))
        };
        let _ca = xa_tr_chk_ctor(h, xa_list_len(vs), tdisp, tydisp, ctx);
        cons(sym("k"), cons(h, vs))
    } else {
        panic!("{}", concat("Impl error: invalid target type ", concat(xa_tr_ty_show(ty), concat(" for trait ", concat(tdisp, if pairp(ivs) {
    ""
} else {
    "; a structured target is implemented by (impl ((a Trait) ...) (Trait (C a ...)) ...)"
})))));
    }
}

/// Tests whether every name of `xs` occurs in `ys`.
pub fn xa_trmp_all_in_p(xs: Val, ys: Val) -> Val {
    if xs.is_none() {
        true
    } else if al_truthy(&(xa_str_in_list_p(head(xs), ys))) {
        xa_trmp_all_in_p(tail(xs), ys)
    } else {
        None
    }
}

/// Parses every target position of an impl into patterns.
pub fn xa_trmp_parse_patterns(tys: Val, ivs: Val, tdisp: Val, tydisp: Val, ctx: Val, acc: Val) -> Val {
    if pairp(tys).is_none() {
        reverse(acc)
    } else {
        xa_trmp_parse_patterns(tail(tys), ivs, tdisp, tydisp, ctx, cons(xa_trmp_parse_pattern(head(tys), ivs, tdisp, tydisp, ctx), acc))
    }
}

/// Impl variables a list of patterns mentions, in order and with repeats.
pub fn xa_trmp_pattern_vars(pats: Val, acc: Val) -> Val {
    if pats.is_none() {
        reverse(acc)
    } else if al_eq(head(head(pats)), sym("v")) {
        xa_trmp_pattern_vars(tail(pats), cons(nth(1, head(pats)), acc))
    } else if al_eq(head(head(pats)), sym("k")) {
        xa_trmp_pattern_vars(tail(pats), xa_tr_rev_onto(reverse(tail(tail(head(pats)))), acc))
    } else {
        xa_trmp_pattern_vars(tail(pats), acc)
    }
}

/// Linearity: no impl variable occurs twice across the target positions.
pub fn xa_trmp_chk_linear(vs: Val, seen: Val, tdisp: Val) -> Val {
    if vs.is_none() {
        true
    } else if al_truthy(&(xa_sb_has_p(head(vs), seen))) {
        panic!("{}", concat("Impl error: impl variable ", concat(head(vs), concat(" occurs twice in the target of trait ", tdisp))));
    } else {
        xa_trmp_chk_linear(tail(vs), xa_avl_put(head(vs), true, seen), tdisp)
    }
}

/// Every declared impl variable must occur in the target, which is what binds it at an instance.
pub fn xa_trmp_chk_used(ivs: Val, vs: Val, tdisp: Val) -> Val {
    if ivs.is_none() {
        true
    } else if al_truthy(&(xa_str_in_list_p(head(ivs), vs))) {
        xa_trmp_chk_used(tail(ivs), vs, tdisp)
    } else {
        panic!("{}", concat("Impl error: impl variable ", concat(head(ivs), concat(" does not occur in the target of trait ", tdisp))));
    }
}

/// Anchoring: a parameterized impl needs at least one concrete or constructor position.
pub fn xa_trmp_chk_anchor(pats: Val, tdisp: Val) -> Val {
    if pats.is_none() {
        panic!("{}", concat("Impl error: impl of ", concat(tdisp, " must anchor at least one position")));
    } else if al_eq(head(head(pats)), sym("v")) {
        xa_trmp_chk_anchor(tail(pats), tdisp)
    } else {
        true
    }
}

/// Mangled component of one pattern: a concrete type's component, a constructor's z-encoded head, or `zv`.
pub fn xa_trmp_pattern_comp(p: Val) -> Val {
    if al_eq(head(p), sym("c")) {
        xa_tr_ty_comp(nth(1, p))
    } else if al_eq(head(p), sym("k")) {
        xa_tr_zenc(nth(1, p))
    } else {
        "zv"
    }
}

/// Component of a pattern tuple: per-position components joined by `__`.
pub fn xa_trmp_patterns_comp(pats: Val, acc: Val) -> Val {
    if pats.is_none() {
        acc
    } else {
        xa_trmp_patterns_comp(tail(pats), if acc.is_none() {
            xa_trmp_pattern_comp(head(pats))
        } else {
            concat(acc, concat("__", xa_trmp_pattern_comp(head(pats))))
        })
    }
}

/// Tests whether two target patterns unify: a variable unifies with anything, two concrete types iff equal, two
/// constructor patterns iff their heads (and arities) agree; a concrete named type never unifies with one.
pub fn xa_trmp_pat_overlap_p(p: Val, q: Val) -> Val {
    if (al_eq(head(p), sym("v")) || al_eq(head(q), sym("v"))) {
        true
    } else if (al_eq(head(p), sym("c")) && al_eq(head(q), sym("c"))) {
        (xa_tr_ty_key(nth(1, p)) == xa_tr_ty_key(nth(1, q)))
    } else if (al_eq(head(p), sym("k")) && al_eq(head(q), sym("k"))) {
        ((nth(1, p) == nth(1, q)) && (xa_list_len(p) == xa_list_len(q)))
    } else {
        None
    }
}

/// Tests whether two pattern tuples overlap position-wise (O(N)).
pub fn xa_trmp_overlap_p(ps: Val, qs: Val) -> Val {
    if (ps.is_none() || qs.is_none()) {
        true
    } else if al_truthy(&(xa_trmp_pat_overlap_p(head(ps), head(qs)))) {
        xa_trmp_overlap_p(tail(ps), tail(qs))
    } else {
        None
    }
}

/// Impl targets of one trait registered so far, `((patterns . tuple-display) ...)` (local and seeded).
pub fn xa_trmp_ip_of(tlow: Val, ctx: Val) -> Val {
    let h = xa_avl_get(concat("ip:", tlow), ctx);
    if h.is_none() {
        None
    } else {
        tail(h)
    }
}

/// Local coherence: rejects an impl whose target tuple unifies with one already registered for the trait.
pub fn xa_trmp_chk_overlap(pats: Val, tydisp: Val, tdisp: Val, ips: Val) -> Val {
    if ips.is_none() {
        true
    } else if al_truthy(&(xa_trmp_overlap_p(pats, head(head(ips))))) {
        panic!("{}", concat("Impl error: overlapping impls of trait ", concat(tdisp, concat(" for ", concat(tail(head(ips)), concat(" and ", tydisp))))));
    } else {
        xa_trmp_chk_overlap(pats, tydisp, tdisp, tail(ips))
    }
}

/// Registers one impl target for the overlap check.
pub fn xa_trmp_note_ip(tlow: Val, pats: Val, tydisp: Val, ctx: Val) -> Val {
    xa_avl_put(concat("ip:", tlow), cons(cons(pats, tydisp), xa_trmp_ip_of(tlow, ctx)), ctx)
}

/// Names of an impl's `((name trait ...) ...)` variable declarations.
pub fn xa_trmp_cars(xs: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        reverse(acc)
    } else {
        xa_trmp_cars(tail(xs), cons(head(head(xs)), acc))
    }
}

/// Substitution an impl of a Wave-T15 trait instantiates the trait's signatures with: every trait parameter
/// bound to its target type, plus the `" ?norm"` entry through which `xa-trmp-subst-mode` normalizes the
/// projections the substitution exposes (this impl's own bindings first, then every registered impl).
pub fn xa_trmp_impl_env(tps: Val, targets: Val, tlow: Val, pats: Val, binds: Val, ctx: Val) -> Val {
    xa_avl_put(" ?norm", vec![ctx, tlow, pats, binds], xa_trmp_zip_avl(tps, targets, None))
}

/// Validates and lowers one impl of a Wave-T15 trait, concrete `(impl (T A B) ...)` or parameterized
/// `(impl (a (b Show)) (T (pair a b) str) ...)`, returning `(lowered-defs . ctx)`.
pub fn xa_trmp_lower_impl(f: Val, ctx: Val) -> Val {
    let pimpl = xa_trmp_pimpl_form_p(f);
    let hdr = xa_trmp_impl_hdr(f);
    let _sh = if (al_truthy(&(xa_proper_list_p(f))) &&
            pairp(hdr) &&
            al_truthy(&(xa_proper_list_p(hdr))) &&
            symbolp(head(hdr)) &&
            (!head(hdr).is_none()) &&
            pairp(tail(hdr))) {
        true
    } else {
        panic!("{}", "Impl error: expected (impl (Trait T ...) (def method ((x T) ...) -> R body) ...)")
    };
    let tdisp = head(hdr).to_string();
    let tlow = string_downcase(tdisp);
    let trec = xa_trmp_trec(tlow, ctx);
    let _tk = (if trec.is_none() { panic!("{}", concat("Impl error: unknown trait ", tdisp)) } else { true });
    let targets = tail(hdr);
    let _ar = xa_trmp_chk_arity(tdisp, xa_trmp_trec_n(trec), xa_list_len(targets));
    let psplit = if al_truthy(&(pimpl)) {
        xa_tref_pimpl_split(nth(1, f), tdisp, None, None, None)
    } else {
        None
    };
    let ivars0 = (if al_truthy(&(pimpl)) { xa_tr_pimpl_tps(head(psplit), tdisp, None, None) } else { None });
    let _ct = xa_tr_chk_pimpl_tps(ivars0, tdisp, ctx);
    let _cs = xa_tref_chk_shorthand(ivars0, concat("impl of trait ", tdisp), ctx);
    let ivs = xa_trmp_cars(ivars0, None);
    let tydisp = if tail(targets).is_none() {
        xa_tr_ty_show(head(targets))
    } else {
        xa_trmp_tuple_show(targets)
    };
    let ie = xa_tref_impl_eff(f, trec, tdisp, tydisp, pimpl, nth(1, psplit), nth(2, psplit), ctx);
    let ivars = xa_tref_merge_ivars(ivars0, nth(3, ie), None);
    let srecs = if (nth(0, ie)).is_none() {
        nth(2, trec)
    } else {
        xa_tref_sigma_recs(nth(2, trec), nth(0, ie), None)
    };
    let pats = xa_trmp_parse_patterns(targets, ivs, tdisp, tydisp, ctx, None);
    let pvs = xa_trmp_pattern_vars(pats, None);
    let _ln = xa_trmp_chk_linear(pvs, None, tdisp);
    let _us = xa_trmp_chk_used(ivs, pvs, tdisp);
    let _an = (if al_truthy(&(pimpl)) { xa_trmp_chk_anchor(pats, tdisp) } else { true });
    let _ov = xa_trmp_chk_overlap(pats, tydisp, tdisp, xa_trmp_ip_of(tlow, ctx));
    let sa = xa_trmp_split_assocs((if al_truthy(&(pimpl)) { tail(tail(tail(f))) } else { tail(tail(f)) }), None, None);
    let binds = xa_trat_parse_bindings(head(sa), trec, tdisp, tydisp, ivs, ctx, None);
    let ds = xa_trat_expand_bare_ms(tail(sa), xa_trmp_trec_assocs(trec), None, binds);
    let env = xa_trmp_impl_env(xa_trmp_trec_tps(trec), targets, tlow, pats, binds, ctx);
    let tycomp = if al_truthy(&(pimpl)) {
        xa_trmp_patterns_comp(pats, None)
    } else {
        xa_trmp_tuple_comp(targets, None)
    };
    let hps = if al_truthy(&(pimpl)) {
        xa_tref_pimpl_hps(xa_tr_pimpl_hps(ivars0, None), nth(1, psplit), nth(2, psplit))
    } else {
        None
    };
    let lr = xa_tr_lower_methods(
        ds,
        vec![tdisp, None, srecs],
        tlow,
        tdisp,
        tycomp,
        tydisp,
        env,
        hps,
        None,
        None,
        ctx
    );
    let _sdf = xa_trmp_chk_seeded_defaults(xa_nth_safe(7, trec), tail(lr), tdisp, tlow, ctx);
    let inh = xa_tr_inherit_methods(srecs, tail(lr), tlow, None, tdisp, tycomp, tydisp, env, hps, ctx, None);
    let info = vec![tlow, tdisp, pats, targets, tydisp, ivars, binds, tycomp];
    cons(
        xa_append_fast(head(lr), inh),
        xa_trmp_note_dc(inh, xa_trmp_cons_of(cons(tlow, targets), ivars, ctx), xa_tr_note_inherited(
            inh,
            xa_tr_name_mod(tlow),
            xa_tref_reg(
                tlow,
                trec,
                pimpl,
                xa_trmp_tuple_ident(targets),
                tycomp,
                ie,
                xa_trmp_reg_impl(info, trec, ctx)
            )
        ))
    )
}

/// Registers one lowered Wave-T15 impl: its target for the overlap check, its concrete tuple (`i:`, `im:`,
/// `ab:`) or parameterized record (`pp:`, and `p:` for a single-parameter trait so Wave-T11 dispatch finds it),
/// and a note for the supertrait check that runs once the whole top level is lowered.
pub fn xa_trmp_reg_impl(info: Val, trec: Val, ctx: Val) -> Val {
    let tlow = nth(0, info);
    let pats = nth(2, info);
    let targets = nth(3, info);
    let tydisp = nth(4, info);
    let ivars = nth(5, info);
    let ctx1 = xa_avl_put(" ?mpimpls", cons(info, xa_trmp_notes(ctx)), xa_trmp_note_ip(tlow, pats, tydisp, ctx));
    if ivars.is_none() {
        let ident = xa_trmp_tuple_ident(targets);
        xa_avl_put(
            concat("ab:", xa_tr_k2(tlow, ident)),
            nth(6, info),
            xa_tr_reg_impl_methods(
                nth(2, trec),
                tlow,
                ident,
                nth(7, info),
                xa_avl_put(concat("i:", xa_tr_k2(tlow, ident)), tydisp, ctx1)
            )
        )
    } else {
        xa_trmp_reg_pimpl(info, ctx1)
    }
}

/// Registers a parameterized Wave-T15 impl under `pp:<trait>` as `(patterns ivars tydisp binds comp targets)`.
pub fn xa_trmp_reg_pimpl(info: Val, ctx: Val) -> Val {
    let tlow = nth(0, info);
    let pats = nth(2, info);
    let rec = vec![pats, nth(5, info), nth(4, info), nth(6, info), nth(7, info), nth(3, info)];
    let old = xa_avl_get(concat("pp:", tlow), ctx);
    let ctx1 = xa_avl_put(concat("pp:", tlow), cons(rec, (if old.is_none() { None } else { tail(old) })), ctx);
    let p0 = head(pats);
    if (tail(pats).is_none() && al_eq(head(p0), sym("k")) && al_truthy(&(nth(7, info)))) {
        xa_avl_put(
            concat("p:", xa_tr_k2(tlow, nth(1, p0))),
            vec![nth(5, info), tail(tail(p0)), head(nth(3, info)), nth(4, info), nth(6, info)],
            ctx1
        )
    } else {
        ctx1
    }
}

/// Wave-T15 impls noted for the supertrait check.
pub fn xa_trmp_notes(ctx: Val) -> Val {
    let h = xa_avl_get(" ?mpimpls", ctx);
    if h.is_none() {
        None
    } else {
        tail(h)
    }
}

/// Records the in-scope constraints of each inherited default method (`dc:<helper>`), which Section 2.6 step 3
/// resolves its still-undetermined trait calls against.
pub fn xa_trmp_note_dc(ds: Val, cl: Val, ctx: Val) -> Val {
    if ds.is_none() {
        ctx
    } else {
        let nm = xa_tr_def_name(head(ds));
        xa_trmp_note_dc(tail(ds), cl, (if nm.is_none() { ctx } else { xa_avl_put(concat("dc:", nm), cl, ctx) }))
    }
}

/// Closed constraint set of an impl: its own trait application, the unary bounds of its variables, and the
/// supertrait closure of both, as `((trait-low . args) ...)`.
pub fn xa_trmp_cons_of(self_: Val, ivars: Val, ctx: Val) -> Val {
    xa_trmp_close_cons(cons(self_, xa_trmp_unary_cons(ivars, None)), ctx)
}

/// Constraints `(trait-low var)` of `((var Trait ...) ...)` bound declarations.
pub fn xa_trmp_unary_cons(cps: Val, acc: Val) -> Val {
    if cps.is_none() {
        reverse(acc)
    } else {
        xa_trmp_unary_cons(tail(cps), xa_trmp_unary_cons_1(head(head(cps)), tail(head(cps)), acc))
    }
}

/// Pushes `(trait-low var)` for each trait of one variable's bound list.
pub fn xa_trmp_unary_cons_1(v: Val, ts: Val, acc: Val) -> Val {
    if ts.is_none() {
        acc
    } else {
        xa_trmp_unary_cons_1(v, tail(ts), cons(vec![string_downcase(head(ts)), string_to_symbol(v)], acc))
    }
}

/// Supertrait closure of a constraint list through the index maps, each constraint kept once and the walk
/// bounded by `xa-tr-super-cap`.
pub fn xa_trmp_close_cons(cs: Val, ctx: Val) -> Val {
    xa_trmp_close_loop(cs, ctx, None, None, 0)
}

/// Work-list walk of `xa-trmp-close-cons`.
pub fn xa_trmp_close_loop(work: Val, ctx: Val, seen: Val, acc: Val, n: Val) -> Val {
    if (work.is_none() || (n > xa_tr_super_cap())) {
        reverse(acc)
    } else if al_truthy(&(xa_sb_has_p(xa_trmp_con_key(head(work)), seen))) {
        xa_trmp_close_loop(tail(work), ctx, seen, acc, (n + 1))
    } else {
        let c = head(work);
        let r = xa_trmp_trec(head(c), ctx);
        let more = (if r.is_none() { None } else { xa_trmp_super_insts(xa_trmp_trec_smaps(r), tail(c), None) });
        xa_trmp_close_loop(xa_append_fast(tail(work), more), ctx, xa_avl_put(xa_trmp_con_key(c), true, seen), cons(c, acc), (n + 1))
    }
}

/// Key of one constraint: its trait and the structural keys of its arguments.
pub fn xa_trmp_con_key(c: Val) -> Val {
    xa_tr_k2(head(c), format_sexp(xa_trmp_keys(tail(c), None)))
}

/// The supertrait constraints one constraint's arguments induce through a trait's index maps.
pub fn xa_trmp_super_insts(sm: Val, args: Val, acc: Val) -> Val {
    if sm.is_none() {
        reverse(acc)
    } else {
        xa_trmp_super_insts(tail(sm), args, cons(cons(head(head(sm)), xa_trmp_pick(args, tail(head(sm)), None)), acc))
    }
}

/// Checks the supertrait obligations of every Wave-T15 impl the unit lowered, once the whole top level is lowered.
pub fn xa_trmp_chk_supers(notes: Val, ctx: Val) -> Val {
    if notes.is_none() {
        true
    } else {
        let info = head(notes);
        let trec = xa_trmp_trec(nth(0, info), ctx);
        let _c = xa_trmp_chk_super_list(xa_trmp_trec_smaps(trec), info, ctx);
        let _b = xa_trmp_chk_assoc_bounds(xa_trmp_trec_assocs(trec), info, ctx);
        xa_trmp_chk_supers(tail(notes), ctx)
    }
}

/// Section 3.3 item 5: the type an impl binds each associated type to implements every bound the trait declares
/// on it (a bare impl variable through the impl's own constraints), checked once every impl is registered.
pub fn xa_trmp_chk_assoc_bounds(assocs: Val, info: Val, ctx: Val) -> Val {
    if pairp(assocs).is_none() {
        true
    } else {
        let a = head(assocs);
        let b = xa_trat_bind_of_base(head(a), nth(6, info));
        let bad = (if b.is_none() { None } else { xa_trmp_first_unmet(nth(2, a), b, nth(5, info), ctx) });
        if bad.is_none() {
            xa_trmp_chk_assoc_bounds(tail(assocs), info, ctx)
        } else {
            panic!("{}", concat("Impl error: associated type ", concat(nth(1, a), concat(" of impl of trait ", concat(nth(1, info), concat(" for ", concat(nth(4, info), concat(" is bound to ", concat(xa_tr_ty_show(b), concat(", which does not implement its bound ", xa_tr_trait_disp(bad, ctx)))))))))));
        }
    }
}

/// The first trait of `trs` the type `ty` is not known to implement under the impl constraints `cps`, or nil.
pub fn xa_trmp_first_unmet(trs: Val, ty: Val, cps: Val, ctx: Val) -> Val {
    if pairp(trs).is_none() {
        None
    } else if al_truthy(&(xa_trmp_entail_ty(vec![head(trs)], ty, cps, ctx))) {
        xa_trmp_first_unmet(tail(trs), ty, cps, ctx)
    } else {
        head(trs)
    }
}

/// Supertrait obligation of one Wave-T15 impl: a concrete impl needs a real impl of the required tuple (element
/// constraints of a matching parameterized impl included); a parameterized impl needs an impl whose own element
/// constraints its bounds entail (Section 2.4, mirroring `xa-tr-psuper-ok-p`).
pub fn xa_trmp_super_ok_p(slow: Val, req: Val, info: Val, ctx: Val) -> Val {
    if (nth(5, info)).is_none() {
        xa_trmp_has_impl_p(slow, req, ctx, 0)
    } else if (al_truthy(&(xa_trmp_closed_tuple_p(req))) &&
        al_truthy(&(xa_sb_has_p(concat("i:", xa_tr_k2(slow, xa_trmp_tuple_ident(req))), ctx)))) {
        true
    } else {
        let pm = xa_trmp_match_pimpl(req, xa_trmp_pp_of(slow, ctx));
        if al_truthy(&(pm)) {
            xa_trmp_entail_pcps(nth(1, head(pm)), tail(pm), nth(5, info), ctx)
        } else {
            None
        }
    }
}

/// Tests that every element constraint `(var trait ...)` of a matched parameterized impl holds for the type its
/// variable is bound to, under the requiring impl's own constraints `cps`.
pub fn xa_trmp_entail_pcps(scps: Val, env: Val, cps: Val, ctx: Val) -> Val {
    if pairp(scps).is_none() {
        true
    } else if al_truthy(&(xa_trmp_entail_ty(tail(head(scps)), tail(xa_avl_get(head(head(scps)), env)), cps, ctx))) {
        xa_trmp_entail_pcps(tail(scps), env, cps, ctx)
    } else {
        None
    }
}

/// Tests that a type implements every trait of `need`: an impl variable through the bounds `cps` declares for it
/// (supertrait closure included), a closed type through a real impl; any other open type entails nothing.
pub fn xa_trmp_entail_ty(need: Val, ty: Val, cps: Val, ctx: Val) -> Val {
    let nm = (if (symbolp(ty) && (!ty.is_none())) { string_downcase(ty.to_string()) } else { None });
    if ty.is_none() {
        None
    } else if (al_truthy(&(nm)) && al_truthy(&(xa_tr_cp_assoc(nm, cps)))) {
        xa_tr_entail_one(need, ty, cps, ctx)
    } else if al_truthy(&(xa_trmp_mentions_cps_p(ty, cps))) {
        None
    } else {
        xa_tr_has_traits_p(need, ty, ctx, 0)
    }
}

/// Tests whether a type mentions a variable some constraint entry of `cps` declares.
pub fn xa_trmp_mentions_cps_p(ty: Val, cps: Val) -> Val {
    if pairp(cps).is_none() {
        None
    } else if al_truthy(&(xa_trmp_ty_mentions_p(vec![ty], head(head(cps))))) {
        true
    } else {
        xa_trmp_mentions_cps_p(ty, tail(cps))
    }
}

/// Explicit-stack test of whether a symbol named `nm` (lowercase) occurs in a list of types.
pub fn xa_trmp_ty_mentions_p(stk: Val, nm: Val) -> Val {
    if stk.is_none() {
        None
    } else if symbolp(head(stk)) {
        if (al_truthy(&(head(stk))) && (string_downcase(head(stk).to_string()) == nm)) {
            true
        } else {
            xa_trmp_ty_mentions_p(tail(stk), nm)
        }
    } else if pairp(head(stk)) {
        xa_trmp_ty_mentions_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), nm)
    } else {
        xa_trmp_ty_mentions_p(tail(stk), nm)
    }
}

/// Fails closed when one Wave-T15 impl's target tuple lacks an impl of one of its trait's direct supertraits.
pub fn xa_trmp_chk_super_list(sm: Val, info: Val, ctx: Val) -> Val {
    if sm.is_none() {
        true
    } else {
        let slow = head(head(sm));
        let req = xa_trmp_pick(nth(3, info), tail(head(sm)), None);
        let srec = xa_trmp_trec(slow, ctx);
        let ok = (if srec.is_none() { None } else { (if al_truthy(&(xa_trmp_mp_trec_p(srec))) { xa_trmp_super_ok_p(slow, req, info, ctx) } else { (if (nth(5, info)).is_none() { xa_tr_has_any_impl_p(slow, head(req), ctx) } else { xa_tr_psuper_ok_p(slow, head(req), nth(5, info), ctx) }) }) });
        if al_truthy(&(ok)) {
            xa_trmp_chk_super_list(tail(sm), info, ctx)
        } else {
            panic!("{}", concat("Impl error: ", concat((if tail(req).is_none() { "type " } else { "types " }), concat((if tail(req).is_none() { xa_tr_ty_show(head(req)) } else { xa_trmp_tuple_show(req) }), concat(" must implement supertrait ", concat(xa_tr_trait_disp(slow, ctx), concat(" required by ", nth(1, info))))))));
        }
    }
}

/// Parameterized impl records of a Wave-T15 trait, `((patterns ivars tydisp binds comp targets) ...)`.
pub fn xa_trmp_pp_of(tlow: Val, ctx: Val) -> Val {
    let h = xa_avl_get(concat("pp:", tlow), ctx);
    if h.is_none() {
        None
    } else {
        tail(h)
    }
}

/// Tests whether every type of a tuple has a canonical identity (no unknown position).
pub fn xa_trmp_closed_tuple_p(tys: Val) -> Val {
    if tys.is_none() {
        true
    } else if xa_tr_ty_ident(head(tys)).is_none() {
        None
    } else {
        xa_trmp_closed_tuple_p(tail(tys))
    }
}

/// Matches a pattern tuple against a type tuple, returning the AVL binding of the impl variables or `'fail`.
pub fn xa_trmp_pats_match(pats: Val, tys: Val, env: Val) -> Val {
    if (pats.is_none() && tys.is_none()) {
        env
    } else if (pats.is_none() || pairp(tys).is_none()) {
        sym("fail")
    } else {
        let p = head(pats);
        let ty = head(tys);
        let env1 = (if ty.is_none() { sym("fail") } else { (if al_eq(head(p), sym("v")) { xa_avl_put(nth(1, p), ty, env) } else { (if al_eq(head(p), sym("c")) { (if (xa_tr_ty_key(nth(1, p)) == xa_tr_ty_key(ty)) { env } else { sym("fail") }) } else { (if (pairp(ty) &&
            al_truthy(&(xa_proper_list_p(ty))) &&
            (xa_tr_ty_head(ty) == nth(1, p)) &&
            (xa_list_len(tail(ty)) == xa_list_len(tail(tail(p))))) { xa_trmp_zip_avl(tail(tail(p)), tail(ty), env) } else { sym("fail") }) }) }) });
        if al_eq(env1, sym("fail")) {
            sym("fail")
        } else {
            xa_trmp_pats_match(tail(pats), tail(tys), env1)
        }
    }
}

/// The unique parameterized impl of a trait whose patterns match a tuple, as `(record . env)`, or nil.
pub fn xa_trmp_match_pimpl(tys: Val, pps: Val) -> Val {
    if pps.is_none() {
        None
    } else {
        let env = xa_trmp_pats_match(head(head(pps)), tys, None);
        if al_eq(env, sym("fail")) {
            xa_trmp_match_pimpl(tys, tail(pps))
        } else {
            cons(head(pps), env)
        }
    }
}

/// Wildcard marker an expected type carries for a callee type variable it cannot fix (`" ?want"` hygiene).
pub fn xa_trmp_wild() -> Val {
    sym("__xat_w")
}

/// Expected type of the expression being rewritten, or nil.
pub fn xa_trmp_want_get(tps: Val) -> Val {
    let h = xa_avl_get(" ?want", tps);
    if h.is_none() {
        None
    } else {
        tail(h)
    }
}

/// The mode map with `w` as the expected type (unchanged when both are nil, so want-free code pays nothing).
pub fn xa_trmp_want_put(tps: Val, w: Val) -> Val {
    if (w.is_none() && xa_trmp_want_get(tps).is_none()) {
        tps
    } else {
        xa_avl_put(" ?want", w, tps)
    }
}

/// The mode map with the expected type cleared.
pub fn xa_trmp_want_clear(tps: Val) -> Val {
    xa_trmp_want_put(tps, None)
}

/// Replaces every callee type variable of `tpset` still free in an expected type by the wildcard, so a caller
/// variable can never be captured by a callee parameter of the same name.
pub fn xa_trmp_want_hyg(ty: Val, tpset: Val) -> Val {
    if ty.is_none() {
        ty
    } else if symbolp(ty) {
        if al_truthy(&(xa_sb_has_p(string_downcase(ty.to_string()), tpset))) {
            xa_trmp_wild()
        } else {
            ty
        }
    } else if pairp(ty) {
        cons(xa_trmp_want_hyg1(head(ty), tpset), xa_trmp_want_hyg1(tail(ty), tpset))
    } else {
        ty
    }
}

/// Indirection keeping `xa-trmp-want-hyg` free of non-tail direct self-recursion.
pub fn xa_trmp_want_hyg1(ty: Val, tpset: Val) -> Val {
    xa_trmp_want_hyg(ty, tpset)
}

/// Tests whether an inferred or expected type is imprecise and binds nothing: unknown, `any`, the wildcard, or a
/// bare container name.
pub fn xa_trmp_wild_p(ty: Val) -> Val {
    if ty.is_none() {
        true
    } else {
        if al_eq(ty, 0) {
            true
        } else {
            if symbolp(ty) {
                xa_str_in(string_downcase(ty.to_string()), "any", "__xat_w", "map", "vec", "list", "pvec")
            } else {
                None
            }
        }
    }
}

/// Declared parameter types of a `((x T) ...)` / `(x ...)` binder list, nil for an untyped one.
pub fn xa_trmp_ptys(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else {
        xa_trmp_ptys(tail(ps), cons((if (pairp(head(ps)) && pairp(tail(head(ps)))) { nth(1, head(ps)) } else { None }), acc))
    }
}

/// Expected types of the arguments of a constructor under the expected type `w` of the whole call (Section 2.6
/// table): `cons` / `list` / `vec` / `values` / `map` / `?` and struct or ADT constructors; nil when none.
pub fn xa_trmp_want_ctor(hn0: Val, n: Val, w0: Val, ctx: Val) -> Val {
    let hn = xa_bi_name(hn0);
    let w = xa_trmp_unopt(w0);
    let wh = (if (pairp(w) && symbolp(head(w))) { string_downcase(head(w).to_string()) } else { None });
    let wa = (if pairp(w) { tail(w) } else { None });
    if w.is_none() {
        None
    } else if (hn == "cons") {
        if (wh == "pair") {
            vec![nth(0, wa), xa_nth_safe(1, wa)]
        } else if (wh == "list") {
            vec![head(wa), w]
        } else {
            None
        }
    } else if al_truthy(&(xa_str_in(hn, "list", "vec"))) {
        if al_truthy(&(xa_str_in(wh, "list", "vec", "pvec"))) {
            xa_trmp_repeat(head(wa), n, None)
        } else if (wh == "tuple") {
            wa
        } else {
            None
        }
    } else if (hn == "values") {
        if (wh == "values") {
            wa
        } else {
            None
        }
    } else if (hn == "map") {
        if (wh == "map") {
            xa_trmp_map_wants(xa_nth_safe(1, wa), n, 0, None)
        } else {
            None
        }
    } else if (hn == "map-put") {
        if (wh == "map") {
            vec![w, None, xa_nth_safe(1, wa)]
        } else {
            None
        }
    } else {
        xa_trmp_want_fields(hn0, w, ctx)
    }
}

/// `n` copies of one expected type.
pub fn xa_trmp_repeat(x: Val, n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_trmp_repeat(x, (n - 1), cons(x, acc))
    }
}

/// Expected types of a `(map k v ...)` literal's arguments: nothing for each key, `v` for each value.
pub fn xa_trmp_map_wants(v: Val, n: Val, i: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_trmp_map_wants(v, n, (i + 1), cons((if ((i - (2 * al_div(i, 2))) == 1) { v } else { None }), acc))
    }
}

/// Expected types of the arguments of a struct constructor `make-T` or ADT variant: the declared field types,
/// with the owner's type parameters bound from the expected type and any other left as the wildcard.
pub fn xa_trmp_want_fields(hn: Val, w: Val, ctx: Val) -> Val {
    let h = al_or(xa_avl_get(concat("mkf:", hn), ctx), || xa_avl_get(concat("vf:", hn), ctx));
    if (h.is_none() || (xa_trmp_want_owner_p(head(tail(h)), w)).is_none()) {
        None
    } else {
        let tvs = head(tail(tail(h)));
        let env = xa_trmp_zip_avl(tvs, (if pairp(w) { tail(w) } else { None }), None);
        xa_trmp_want_hyg_list(tail(tail(tail(h))), env, xa_str_list_to_avl(tvs, None), None)
    }
}

/// Tests whether an expected type names the type a constructor builds (its head or bare name), so an unrelated
/// expected type (a union, another struct) never lends the constructor its arguments.
pub fn xa_trmp_want_owner_p(owner: Val, w: Val) -> Val {
    let wh = (if (symbolp(w) && (!w.is_none())) { w } else { (if (pairp(w) && symbolp(head(w)) && (!head(w).is_none())) { head(w) } else { None }) });
    (if al_truthy(&(wh)) { (string_downcase(wh.to_string()) == owner) } else { None })
}

/// The payload type of an optional `(? T)` expected type; any other type unchanged.
pub fn xa_trmp_unopt(w: Val) -> Val {
    if (pairp(w) && symbolp(head(w)) && (head(w).to_string() == "?") && pairp(tail(w))) {
        nth(1, w)
    } else {
        w
    }
}

/// Instantiates and sanitizes each declared field type of `xa-trmp-want-fields`.
pub fn xa_trmp_want_hyg_list(tys: Val, env: Val, tpset: Val, acc: Val) -> Val {
    if pairp(tys).is_none() {
        reverse(acc)
    } else {
        xa_trmp_want_hyg_list(tail(tys), env, tpset, cons(xa_trmp_want_hyg(xa_tr_subst_env(head(tys), env), tpset), acc))
    }
}

/// Records the ordered field types of a struct constructor or ADT variant (`mkf:` / `vf:`) for constructor wants.
pub fn xa_trmp_note_fields(key: Val, owner: Val, tvs: Val, fields: Val, ctx: Val) -> Val {
    xa_avl_put(
        key,
        cons(
            owner,
            cons(
                tvs,
                xa_trmp_field_tys(fields, tvs, ((&key[0..3] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "vf:"), ctx, None)
            )
        ),
        ctx
    )
}

/// Declared types of `(f T)` field entries, after alias expansion; nil for an untyped field. An ADT variant (`adt`)
/// may also list positional types.
pub fn xa_trmp_field_tys(fs: Val, tvs: Val, adt: Val, ctx: Val, acc: Val) -> Val {
    if pairp(fs).is_none() {
        reverse(acc)
    } else {
        let f = head(fs);
        xa_trmp_field_tys(tail(fs), tvs, adt, ctx, cons(
            (if (pairp(f) &&
                pairp(tail(f)) &&
                (adt.is_none() || (xa_trmp_field_ty_head_p(head(f), ctx)).is_none())) { xa_tr_exp_ty(xa_nt_strip_marker(nth(1, f)), tvs, ctx) } else { (if (pairp(f) && pairp(tail(f))) { xa_tr_exp_ty(f, tvs, ctx) } else { (if (al_truthy(&(adt)) &&
                symbolp(f) &&
                (!f.is_none()) &&
                (al_truthy(&(xa_prim_type_name_p(string_downcase(f.to_string())))) ||
                    al_truthy(&(xa_str_in_list_p(string_downcase(f.to_string()), tvs))) ||
                    al_truthy(&(xa_sb_has_p(concat("ty:", string_downcase(f.to_string())), ctx))))) { xa_tr_exp_ty(f, tvs, ctx) } else { None }) }) }),
            acc
        ))
    }
}

/// Tests whether the head of a field entry names a type constructor, so `(list i64)` is a positional ADT field type
/// rather than a field named `list`.
pub fn xa_trmp_field_ty_head_p(h: Val, ctx: Val) -> Val {
    if symbolp(h) {
        if (!h.is_none()) {
            al_or(
                xa_builtin_type_ctor_p(string_downcase(h.to_string())),
                || xa_sb_has_p(concat("ty:", string_downcase(h.to_string())), ctx)
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Rewrites call arguments left to right, giving argument `i` the expected type of declared type `i` instantiated
/// with the bindings the earlier arguments gave the callee's type variables `tpset` (best effort, never failing);
/// returns `(arguments types state)` like `xa-tr-rw-args`.
pub fn xa_trmp_rw_args_w(xs: Val, dts: Val, tpset: Val, ienv: Val, env: Val, tps: Val, ctx: Val, st: Val, acc: Val, tacc: Val) -> Val {
    if pairp(xs).is_none() {
        vec![reverse(acc), reverse(tacc), st]
    } else {
        let dt = (if pairp(dts) { head(dts) } else { None });
        let w = if dt.is_none() {
            None
        } else {
            xa_tr_subst_env(xa_trmp_want_hyg_unbound(dt, tpset, ienv), ienv)
        };
        let r = xa_tr_rw_expr(head(xs), env, xa_trmp_want_put(tps, w), ctx, st);
        let ienv1 = (if (dt.is_none() || tpset.is_none()) { ienv } else { xa_tr_unify(dt, nth(1, r), tpset, ienv) });
        xa_trmp_rw_args_w(tail(xs), (if pairp(dts) { tail(dts) } else { None }), tpset, ienv1, env, tps, ctx, nth(2, r), cons(nth(0, r), acc), cons(nth(1, r), tacc))
    }
}

/// Replaces each callee type variable of `tpset` that `ienv` does not bind yet by the wildcard, before the
/// bound ones are substituted, so a caller variable sharing a callee parameter's name is never wildcarded.
pub fn xa_trmp_want_hyg_unbound(ty: Val, tpset: Val, ienv: Val) -> Val {
    if ty.is_none() {
        ty
    } else if symbolp(ty) {
        let nm = string_downcase(ty.to_string());
        if (al_truthy(&(xa_sb_has_p(nm, tpset))) && (xa_avl_get(nm, ienv)).is_none()) {
            xa_trmp_wild()
        } else {
            ty
        }
    } else if pairp(ty) {
        cons(
            xa_trmp_want_hyg_unbound1(head(ty), tpset, ienv),
            xa_trmp_want_hyg_unbound1(tail(ty), tpset, ienv)
        )
    } else {
        ty
    }
}

/// Indirection keeping `xa-trmp-want-hyg-unbound` free of non-tail direct self-recursion.
pub fn xa_trmp_want_hyg_unbound1(ty: Val, tpset: Val, ienv: Val) -> Val {
    xa_trmp_want_hyg_unbound(ty, tpset, ienv)
}

/// Rewrites the arguments of one call with the expected types its callee gives them: an ordinary or plain generic
/// function's declared parameters, a trait method's parameters over the trait's type parameters, a constrained
/// generic's parameters, or a constructor's components under the call's own expected type.
pub fn xa_trmp_rw_call_args(hn: Val, xs: Val, env: Val, tps: Val, ctx: Val, st: Val) -> Val {
    let tc = xa_trmp_want_clear(tps);
    let w = xa_trmp_want_get(tps);
    let fh = (if al_truthy(&(xa_tr_env_has_p(hn, env))) { None } else { xa_avl_get(concat("f:", hn), ctx) });
    let mh = if (al_truthy(&(fh)) || al_truthy(&(xa_tr_env_has_p(hn, env)))) {
        None
    } else {
        xa_avl_get(concat("m:", hn), ctx)
    };
    let gh = if (al_truthy(&(fh)) || al_truthy(&(mh)) || al_truthy(&(xa_tr_env_has_p(hn, env)))) {
        None
    } else {
        xa_avl_get(concat("g:", hn), ctx)
    };
    if al_truthy(&(xa_tr_env_has_p(hn, env))) {
        xa_tr_rw_args(xs, env, tc, ctx, st, None, None)
    } else if (al_truthy(&(xa_sb_has_p(concat("mkf:", hn), ctx))) ||
        al_truthy(&(xa_sb_has_p(concat("vf:", hn), ctx)))) {
        xa_trmp_rw_args_w(xs, xa_trmp_want_fields(hn, xa_trmp_unopt(w), ctx), None, None, env, tc, ctx, st, None, None)
    } else if al_truthy(&(fh)) {
        xa_trmp_rw_args_w(xs, xa_trmp_ptys(nth(0, tail(fh)), None), nth(2, tail(fh)), None, env, tc, ctx, st, None, None)
    } else if al_truthy(&(mh)) {
        let trec = xa_trmp_trec(tail(mh), ctx);
        let mrec = xa_tr_find_method(nth(2, trec), hn);
        xa_trmp_rw_args_w(xs, xa_trmp_pair_tys(nth(2, mrec), None), xa_str_list_to_avl(xa_trmp_trec_tps(trec), None), None, env, tc, ctx, st, None, None)
    } else if al_truthy(&(gh)) {
        xa_trmp_rw_args_w(xs, xa_trmp_ptys(nth(2, tail(gh)), None), nth(9, tail(gh)), None, env, tc, ctx, st, None, None)
    } else {
        xa_trmp_rw_args_w(xs, xa_trmp_want_ctor(hn, xa_list_len(xs), w, ctx), None, None, env, tc, ctx, st, None, None)
    }
}

/// Declared types of a trait method's `(name . type)` parameter pairs.
pub fn xa_trmp_pair_tys(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else {
        xa_trmp_pair_tys(tail(ps), cons(tail(head(ps)), acc))
    }
}

/// Matches a declared type over the parameter set `tpset` against an inferred type. Unlike `xa-tr-unify` it fails
/// (returning `'fail`) on a constructor mismatch, an arity mismatch or a second binding of one parameter to a
/// different type key; imprecise inferred types are wildcards, and projections are skipped (matched last by the
/// caller once their arguments are bound). Returns the extended AVL environment.
pub fn xa_trmp_match(pat: Val, ty: Val, tpset: Val, env: Val, ctx: Val) -> Val {
    xa_trmp_match_loop(vec![cons(pat, ty)], tpset, env, ctx)
}

/// Explicit-stack loop of `xa-trmp-match` over `(pattern . type)` pairs.
pub fn xa_trmp_match_loop(stk: Val, tpset: Val, env: Val, ctx: Val) -> Val {
    if stk.is_none() {
        env
    } else {
        let pat = head(head(stk));
        let ty = tail(head(stk));
        let rem = tail(stk);
        if (pat.is_none() || al_truthy(&(xa_trmp_wild_p(ty)))) {
            xa_trmp_match_loop(rem, tpset, env, ctx)
        } else if (numberp(pat) && (pat == ty)) {
            xa_trmp_match_loop(rem, tpset, env, ctx)
        } else if (pairp(pat) && al_truthy(&(xa_trat_proj_p(pat, ctx)))) {
            xa_trmp_match_loop(rem, tpset, env, ctx)
        } else if al_truthy(&(xa_tref_effarg_p(pat))) {
            xa_trmp_match_loop(rem, tpset, env, ctx)
        } else if symbolp(pat) {
            xa_trmp_match_sym(pat, ty, rem, tpset, env, ctx)
        } else if al_truthy(&(xa_tr_struct_ref_p(pat))) {
            xa_trmp_match_loop(cons(cons(nth(1, pat), ty), rem), tpset, env, ctx)
        } else if (al_truthy(&(xa_rec_type_p(pat))) && al_truthy(&(xa_rec_type_p(ty)))) {
            let prs = xa_trmp_rec_pairs(pat, ty, true);
            if al_eq(prs, sym("fail")) {
                sym("fail")
            } else {
                xa_trmp_match_loop(xa_tr_rev_onto(prs, rem), tpset, env, ctx)
            }
        } else if (pairp(pat) &&
            pairp(ty) &&
            al_truthy(&(xa_proper_list_p(pat))) &&
            al_truthy(&(xa_proper_list_p(ty))) &&
            (xa_tr_ty_head(pat) == xa_tr_ty_head(ty)) &&
            (xa_list_len(pat) == xa_list_len(ty))) {
            xa_trmp_match_loop(xa_trmp_zip_pairs(tail(pat), tail(ty), rem), tpset, env, ctx)
        } else {
            sym("fail")
        }
    }
}

/// One symbol position of the checked matcher: binds or checks a parameter, or compares a concrete name.
pub fn xa_trmp_match_sym(pat: Val, ty: Val, rem: Val, tpset: Val, env: Val, ctx: Val) -> Val {
    let s = string_downcase(pat.to_string());
    let h = (if al_truthy(&(xa_sb_has_p(s, tpset))) { xa_avl_get(s, env) } else { None });
    if (al_truthy(&(xa_sb_has_p(s, tpset))) && h.is_none()) {
        xa_trmp_match_loop(rem, tpset, xa_avl_put(s, ty, env), ctx)
    } else if al_truthy(&(xa_sb_has_p(s, tpset))) {
        if (al_truthy(&(xa_trmp_wild_p(tail(h)))) || (xa_tr_ty_key(tail(h)) == xa_tr_ty_key(ty))) {
            xa_trmp_match_loop(rem, tpset, (if al_truthy(&(xa_trmp_wild_p(tail(h)))) { xa_avl_put(s, ty, env) } else { env }), ctx)
        } else {
            sym("fail")
        }
    } else if (s == xa_tr_ty_key(ty)) {
        xa_trmp_match_loop(rem, tpset, env, ctx)
    } else if (s == "any") {
        xa_trmp_match_loop(rem, tpset, env, ctx)
    } else {
        sym("fail")
    }
}

/// Pushes the position-wise `(pattern . type)` pairs of two argument lists onto the stack.
pub fn xa_trmp_zip_pairs(ps: Val, ts: Val, rem: Val) -> Val {
    if (pairp(ps).is_none() || pairp(ts).is_none()) {
        rem
    } else {
        xa_trmp_zip_pairs(tail(ps), tail(ts), cons(cons(head(ps), head(ts)), rem))
    }
}

/// Structural records are order-insensitive: the `(pattern-field-type . field-type)` pairs of two record types
/// aligned by key label. With `strict` (the checked matcher) it is `'fail` on a different head, a required pattern
/// field the type lacks, or a closed pattern the type has extra fields for; otherwise only shared labels pair.
pub fn xa_trmp_rec_pairs(pat: Val, ty: Val, strict: Val) -> Val {
    let pp = xa_rec_parse(pat);
    let tfs = xa_rec_p_fields(xa_rec_parse(ty));
    let r = xa_trmp_rec_pairs_loop(xa_rec_p_fields(pp), tfs, strict, 0, None);
    if strict.is_none() {
        tail(r)
    } else if (al_eq(head(r), sym("fail")) || (xa_rec_head_name(pat) == xa_rec_head_name(ty)).is_none()) {
        sym("fail")
    } else if (xa_rec_p_open(pp).is_none() && (head(r) < xa_list_len(tfs))) {
        sym("fail")
    } else {
        tail(r)
    }
}

/// Walk of `xa-trmp-rec-pairs` over the pattern's fields, returning `(matched-count . pairs)` or `('fail . nil)`.
pub fn xa_trmp_rec_pairs_loop(pfs: Val, tfs: Val, strict: Val, n: Val, acc: Val) -> Val {
    if pfs.is_none() {
        cons(n, reverse(acc))
    } else {
        let f = xa_rec_field_of(tfs, head(head(pfs)));
        if (!f.is_none()) {
            xa_trmp_rec_pairs_loop(tail(pfs), tfs, strict, (n + 1), cons(cons(nth(2, head(pfs)), nth(2, f)), acc))
        } else if (al_truthy(&(strict)) && al_truthy(&(nth(1, head(pfs))))) {
            cons(sym("fail"), None)
        } else {
            xa_trmp_rec_pairs_loop(tail(pfs), tfs, strict, n, acc)
        }
    }
}

/// Matches every argument of a call against its declared parameter type, failing at the first contradiction with
/// the Section 2.9 argument diagnostic; projection-typed parameters are checked afterwards.
pub fn xa_trmp_match_args(ps: Val, tys: Val, tpset: Val, env: Val, mdisp: Val, i: Val, ctx: Val) -> Val {
    if (pairp(ps).is_none() || pairp(tys).is_none()) {
        env
    } else {
        let env1 = xa_trmp_match(tail(head(ps)), head(tys), tpset, env, ctx);
        if al_eq(env1, sym("fail")) {
            panic!("{}", concat("Type error: argument ", concat((i + 1).to_string(), concat(" of trait method ", concat(mdisp, concat(" expects ", concat(xa_tr_ty_show(xa_tr_subst_env(tail(head(ps)), env)), concat(" but got ", xa_tr_ty_show(head(tys))))))))));
        } else {
            xa_trmp_match_args(tail(ps), tail(tys), tpset, env1, mdisp, (i + 1), ctx)
        }
    }
}

/// Step 2: binds still-unbound parameters from the expected type against the declared return type; a mismatch
/// binds nothing (the typechecker reports it).
pub fn xa_trmp_match_want(ret: Val, want: Val, tpset: Val, env: Val, ctx: Val) -> Val {
    if (want.is_none() || ret.is_none()) {
        env
    } else {
        let w = if (al_truthy(&(xa_trmp_opt_ty_p(want))) && xa_trmp_opt_ty_p(ret).is_none()) {
            nth(1, want)
        } else {
            want
        };
        let env1 = xa_trmp_match(ret, w, tpset, env, ctx);
        if al_eq(env1, sym("fail")) {
            env
        } else {
            env1
        }
    }
}

/// Tests whether a type is a `(? T)` nullable type: its value position expects `T` (Section 2.6 table).
pub fn xa_trmp_opt_ty_p(ty: Val) -> Val {
    (pairp(ty) && (symbolp(head(ty)) && ((head(ty).to_string() == "?") && pairp(tail(ty)))))
}

/// Names of the parameters of `tps` that `env` leaves unbound or bound only to a wildcard, in order.
pub fn xa_trmp_unbound(tps: Val, env: Val, acc: Val) -> Val {
    if tps.is_none() {
        reverse(acc)
    } else if al_truthy(&({
        let h = xa_avl_get(head(tps), env);
        (if h.is_none() { true } else { xa_trmp_wild_p(tail(h)) })
    })) {
        xa_trmp_unbound(tail(tps), env, cons(head(tps), acc))
    } else {
        xa_trmp_unbound(tail(tps), env, acc)
    }
}

/// Step 3: the unique in-scope constraint (`" ?cons"`) of trait `tlow` whose already-known positions match the
/// call binds the remaining parameters; zero or several matches leave them unbound.
pub fn xa_trmp_scope_resolve(tlow: Val, ttps: Val, env: Val, tps: Val) -> Val {
    let h = xa_avl_get(" ?cons", tps);
    if (h.is_none() || (xa_trmp_unbound(ttps, env, None)).is_none()) {
        env
    } else {
        let hits = xa_trmp_scope_hits(tlow, ttps, env, tail(h), None);
        if (pairp(hits) && tail(hits).is_none()) {
            xa_trmp_zip_avl(ttps, tail(head(hits)), env)
        } else {
            env
        }
    }
}

/// Constraints of trait `tlow` whose arguments agree with every bound parameter (distinct by key).
pub fn xa_trmp_scope_hits(tlow: Val, ttps: Val, env: Val, cs: Val, acc: Val) -> Val {
    if cs.is_none() {
        acc
    } else if ((head(head(cs)) == tlow) &&
        al_truthy(&(xa_trmp_agree_p(ttps, tail(head(cs)), env))) &&
        (xa_trmp_con_in_p(head(cs), acc)).is_none()) {
        xa_trmp_scope_hits(tlow, ttps, env, tail(cs), cons(head(cs), acc))
    } else {
        xa_trmp_scope_hits(tlow, ttps, env, tail(cs), acc)
    }
}

/// Tests whether a constraint (by key) is in a list.
pub fn xa_trmp_con_in_p(c: Val, cs: Val) -> Val {
    if cs.is_none() {
        None
    } else if (xa_trmp_con_key(c) == xa_trmp_con_key(head(cs))) {
        true
    } else {
        xa_trmp_con_in_p(c, tail(cs))
    }
}

/// Tests whether every parameter `env` binds agrees with the constraint argument in its position.
pub fn xa_trmp_agree_p(ttps: Val, args: Val, env: Val) -> Val {
    if ttps.is_none() {
        true
    } else if pairp(args).is_none() {
        None
    } else if al_truthy(&({
        let h = xa_avl_get(head(ttps), env);
        if h.is_none() {
            true
        } else {
            al_or(xa_trmp_wild_p(tail(h)), || (xa_tr_ty_key(tail(h)) == xa_tr_ty_key(head(args))))
        }
    })) {
        xa_trmp_agree_p(tail(ttps), tail(args), env)
    } else {
        None
    }
}

/// Step 4: the bound tuple of the trait's parameters, or the determinacy diagnostic for the first unbound one.
pub fn xa_trmp_tuple_of(ttps: Val, env: Val, tdisp: Val, mdisp: Val) -> Val {
    let ub = xa_trmp_unbound(ttps, env, None);
    if pairp(ub) {
        panic!("{}", concat("Type error: cannot determine type parameter ", concat(head(ub), concat(" of trait ", concat(tdisp, concat(" at call to ", concat(mdisp, "; annotate the expected result type")))))));
    } else {
        xa_trmp_env_vals(ttps, env, None)
    }
}

/// Values `env` binds for each name, in order.
pub fn xa_trmp_env_vals(ns: Val, env: Val, acc: Val) -> Val {
    if ns.is_none() {
        reverse(acc)
    } else {
        xa_trmp_env_vals(tail(ns), env, cons(tail(xa_avl_get(head(ns), env)), acc))
    }
}

/// Name of the definition being rewritten (diagnostics), from the mode map.
pub fn xa_trmp_cur_fn(tps: Val) -> Val {
    let h = xa_avl_get(" ?fn", tps);
    if h.is_none() {
        "this definition"
    } else {
        tail(h)
    }
}

/// Tests whether a type tuple mentions a type variable of the definition being rewritten.
pub fn xa_trmp_tuple_open_p(tys: Val, tps: Val) -> Val {
    if tys.is_none() {
        None
    } else if al_truthy(&(xa_tr_ty_open_p(head(tys), tps))) {
        true
    } else {
        xa_trmp_tuple_open_p(tail(tys), tps)
    }
}

/// Display of a constraint `(Trait T ...)`.
pub fn xa_trmp_con_show(tdisp: Val, tys: Val) -> Val {
    format_sexp(cons(string_to_symbol(tdisp), tys))
}

/// Entailment of an open constraint inside a template: an in-scope constraint with the same key, or a
/// parameterized impl whose patterns match it and whose element constraints are themselves entailed.
pub fn xa_trmp_chk_entailed(tlow: Val, tdisp: Val, tys: Val, tps: Val, ctx: Val) -> Val {
    if al_truthy(&(xa_trmp_entailed_p(tlow, tys, tps, ctx, 0))) {
        true
    } else {
        panic!("{}", concat("Type error: constraint ", concat(xa_trmp_con_show(tdisp, tys), concat(" is not entailed in ", xa_trmp_cur_fn(tps)))));
    }
}

/// Tests whether a constraint `(tlow tys ...)` holds inside a template: in scope, closed and implemented, or
/// matched by a parameterized impl of a Wave-T15 trait whose element constraints hold in turn (bounded depth).
pub fn xa_trmp_entailed_p(tlow: Val, tys: Val, tps: Val, ctx: Val, d: Val) -> Val {
    let h = xa_avl_get(" ?cons", tps);
    let trec = xa_trmp_trec(tlow, ctx);
    if (d > xa_tr_depth_cap()) {
        None
    } else if (al_truthy(&(h)) && al_truthy(&(xa_trmp_con_in_p(cons(tlow, tys), tail(h))))) {
        true
    } else if (xa_trmp_tuple_open_p(tys, tps)).is_none() {
        xa_trmp_has_impl_p(tlow, tys, ctx, 0)
    } else if (trec.is_none() || xa_trmp_mp_trec_p(trec).is_none()) {
        xa_trmp_entail_unary(tlow, head(tys), tps, ctx, (d + 1))
    } else {
        let pm = xa_trmp_match_pimpl(tys, xa_trmp_pp_of(tlow, ctx));
        if al_truthy(&(pm)) {
            xa_trmp_entail_tcps(nth(1, head(pm)), tail(pm), tps, ctx, (d + 1))
        } else {
            None
        }
    }
}

/// Each element constraint `(var trait ...)` of a matched parameterized impl, entailed at its bound type.
pub fn xa_trmp_entail_tcps(cps: Val, env: Val, tps: Val, ctx: Val, d: Val) -> Val {
    if pairp(cps).is_none() {
        true
    } else if al_truthy(&(xa_trmp_entail_traits(tail(head(cps)), tail(xa_avl_get(head(head(cps)), env)), tps, ctx, d))) {
        xa_trmp_entail_tcps(tail(cps), env, tps, ctx, d)
    } else {
        None
    }
}

/// Each trait of a list entailed for one type inside a template.
pub fn xa_trmp_entail_traits(trs: Val, ty: Val, tps: Val, ctx: Val, d: Val) -> Val {
    if pairp(trs).is_none() {
        true
    } else if al_truthy(&(xa_trmp_entailed_p1(string_downcase(head(trs)), vec![ty], tps, ctx, d))) {
        xa_trmp_entail_traits(tail(trs), ty, tps, ctx, d)
    } else {
        None
    }
}

/// Indirection keeping `xa-trmp-entailed-p` free of non-tail direct self-recursion.
pub fn xa_trmp_entailed_p1(tlow: Val, tys: Val, tps: Val, ctx: Val, d: Val) -> Val {
    xa_trmp_entailed_p(tlow, tys, tps, ctx, d)
}

/// Entailment of an open single-parameter (Wave-T11) constraint the scope does not list: the parameterized impl of
/// the type's constructor (`p:`), or a matching Wave-T15 parameterized impl, exists AND each of its element
/// constraints is entailed in turn at the type arguments it binds.
pub fn xa_trmp_entail_unary(tlow: Val, ty: Val, tps: Val, ctx: Val, d: Val) -> Val {
    let head_2 = (if (pairp(ty) && al_truthy(&(xa_proper_list_p(ty)))) { xa_tr_ty_head(ty) } else { None });
    let pr = (if head_2.is_none() { None } else { xa_avl_get(concat("p:", xa_tr_k2(tlow, head_2)), ctx) });
    let pm = (if pr.is_none() { xa_trmp_match_pimpl(vec![ty], xa_trmp_pp_of(tlow, ctx)) } else { None });
    if (!pr.is_none()) {
        if (xa_list_len(nth(1, tail(pr))) == xa_list_len(tail(ty))) {
            xa_trmp_entail_tcps(nth(0, tail(pr)), xa_trmp_zip_avl(nth(1, tail(pr)), tail(ty), None), tps, ctx, d)
        } else {
            None
        }
    } else if (!pm.is_none()) {
        xa_trmp_entail_tcps(nth(1, head(pm)), tail(pm), tps, ctx, d)
    } else {
        None
    }
}

/// Checks the projection-typed parameters of a resolved call once every trait parameter is bound.
pub fn xa_trmp_chk_proj_args(ps: Val, tys: Val, env: Val, tps: Val, ctx: Val, mdisp: Val, i: Val) -> Val {
    if (pairp(ps).is_none() || pairp(tys).is_none()) {
        true
    } else {
        let dt = tail(head(ps));
        let want = if al_truthy(&(xa_trat_has_proj_p(dt, ctx))) {
            xa_trat_fix_ty(xa_tr_subst_env(dt, env), tps, ctx)
        } else {
            None
        };
        let got = head(tys);
        if (al_truthy(&(want)) &&
            (xa_trat_has_proj_p(want, ctx)).is_none() &&
            xa_trmp_wild_p(got).is_none() &&
            (xa_tr_ty_key(want) == xa_tr_ty_key(got)).is_none()) {
            panic!("{}", concat("Type error: argument ", concat((i + 1).to_string(), concat(" of trait method ", concat(mdisp, concat(" expects ", concat(xa_tr_ty_show(want), concat(" but got ", xa_tr_ty_show(got)))))))));
        } else {
            xa_trmp_chk_proj_args(tail(ps), tail(tys), env, tps, ctx, mdisp, (i + 1))
        }
    }
}

/// Instantiates every declared parameter type of a method at the trait parameter binding `env`, projections fixed.
pub fn xa_trmp_inst_ptys(ps: Val, env: Val, tps: Val, ctx: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else {
        xa_trmp_inst_ptys(tail(ps), env, tps, ctx, cons(xa_trat_fix_ty(xa_tr_subst_env(tail(head(ps)), env), tps, ctx), acc))
    }
}

/// Resolves one call of a Wave-T15 trait method: checked matching of the arguments, the expected type, in-scope
/// constraints, then a concrete impl, the unique matching parameterized impl, or (inside a template, on an open
/// tuple) a typed stub. Returns `(form type state)` like `xa-tr-rw-method`.
pub fn xa_trmp_rw_method(hn: Val, args: Val, tys: Val, tps: Val, ctx: Val, st: Val) -> Val {
    let tlow = tail(xa_avl_get(concat("m:", hn), ctx));
    let trec = xa_trmp_trec(tlow, ctx);
    let tdisp = nth(0, trec);
    let ttps = xa_trmp_trec_tps(trec);
    let mrec = xa_tr_find_method(nth(2, trec), hn);
    let ps = nth(2, mrec);
    let mdisp = nth(1, mrec);
    let _ar = if (xa_list_len(args) == xa_list_len(ps)) {
        true
    } else {
        panic!("{}", concat("Type error: trait method ", concat(mdisp, concat(" expects ", concat(xa_list_len(ps).to_string(), " arguments")))))
    };
    let tpset = xa_str_list_to_avl(ttps, None);
    let env0 = xa_trmp_match_args(ps, tys, tpset, None, mdisp, 0, ctx);
    let env1 = xa_trmp_match_want(nth(3, mrec), xa_trmp_want_get(tps), tpset, env0, ctx);
    let env2 = xa_trmp_scope_resolve(tlow, ttps, env1, tps);
    let tuple_2 = xa_trmp_tuple_of(ttps, env2, tdisp, mdisp);
    let _pj = xa_trmp_chk_proj_args(ps, tys, env2, tps, ctx, mdisp, 0);
    let rty = xa_trat_fix_ty(xa_tr_subst_env(nth(3, mrec), env2), tps, ctx);
    if (xa_trmp_tuple_open_p(tuple_2, tps)).is_none() {
        xa_trmp_rw_conc(hn, args, tlow, tdisp, trec, tuple_2, rty, ctx, st)
    } else if al_truthy(&(xa_tr_abs_p(tps))) {
        let _e = xa_trmp_chk_entailed(tlow, tdisp, tuple_2, tps, ctx);
        xa_tref_stub(
            tlow,
            trec,
            mrec,
            xa_trmp_inst_ptys(ps, env2, tps, ctx, None),
            rty,
            args,
            tuple_2,
            tps,
            ctx,
            st
        )
    } else {
        xa_trmp_rw_open_live(hn, args, tlow, tdisp, trec, tuple_2, rty, tps, ctx, st, mdisp)
    }
}

/// An open tuple in live code (an unconstrained generic, a row-polymorphic function, or a specialization that keeps
/// a free parameter) is compiled once for every instantiation, so it must never become a runtime stub: it resolves
/// to the unique parameterized impl that covers every instantiation (instantiated with each impl variable bound to
/// an open type erased to `any`), or is rejected at compile time.
pub fn xa_trmp_rw_open_live(hn: Val, args: Val, tlow: Val, tdisp: Val, trec: Val, tuple_2: Val, rty: Val, tps: Val, ctx: Val, st: Val, mdisp: Val) -> Val {
    let pm = xa_trmp_match_pimpl(tuple_2, xa_trmp_pp_of(tlow, ctx));
    let env = if pm.is_none() {
        sym("fail")
    } else {
        xa_trmp_erase_env(head(head(pm)), nth(1, head(pm)), tuple_2, tail(pm), tps)
    };
    if al_eq(env, sym("fail")) {
        panic!("{}", concat("Type error: trait method ", concat(mdisp, concat(" cannot be resolved at open type ", concat(xa_trmp_con_show(tdisp, tuple_2), concat(" in ", concat(xa_trmp_cur_fn(tps), "; no impl covers every instantiation, so add a :where constraint")))))));
    } else {
        xa_trmp_rw_conc(hn, args, tlow, tdisp, trec, xa_trmp_pats_inst(head(head(pm)), env, None), rty, ctx, st)
    }
}

/// Checks that a parameterized impl matched against an open tuple holds for every instantiation of the open
/// variables (no concrete position meets an open type, no constrained impl variable is bound to one) and returns
/// its binding with every open-bound impl variable erased to `any`; `'fail` otherwise.
pub fn xa_trmp_erase_env(pats: Val, ivars: Val, tys: Val, env: Val, tps: Val) -> Val {
    if al_truthy(&(xa_trmp_open_c_p(pats, tys, tps))) {
        sym("fail")
    } else {
        xa_trmp_erase_loop(ivars, env, tps)
    }
}

/// Tests whether some concrete pattern position of a match meets an open type.
pub fn xa_trmp_open_c_p(pats: Val, tys: Val, tps: Val) -> Val {
    if (pats.is_none() || pairp(tys).is_none()) {
        None
    } else if (al_eq(head(head(pats)), sym("c")) && al_truthy(&(xa_tr_ty_open_p(head(tys), tps)))) {
        true
    } else {
        xa_trmp_open_c_p(tail(pats), tail(tys), tps)
    }
}

/// Erases each impl variable bound to an open type to `any`, failing when that variable carries element constraints.
pub fn xa_trmp_erase_loop(ivars: Val, env: Val, tps: Val) -> Val {
    if ivars.is_none() {
        env
    } else {
        let nm = head(head(ivars));
        let h = xa_avl_get(nm, env);
        if (h.is_none() || (xa_tr_ty_open_p(tail(h), tps)).is_none()) {
            xa_trmp_erase_loop(tail(ivars), env, tps)
        } else if pairp(tail(head(ivars))) {
            sym("fail")
        } else {
            xa_trmp_erase_loop(tail(ivars), xa_avl_put(nm, sym("any"), env), tps)
        }
    }
}

/// Concrete tuple a pattern tuple denotes at an impl-variable binding (constructor heads as lowercase symbols).
pub fn xa_trmp_pats_inst(pats: Val, env: Val, acc: Val) -> Val {
    if pats.is_none() {
        reverse(acc)
    } else {
        let p = head(pats);
        xa_trmp_pats_inst(tail(pats), env, cons(
            (if al_eq(head(p), sym("v")) { tail(xa_avl_get(nth(1, p), env)) } else { (if al_eq(head(p), sym("c")) { nth(1, p) } else { cons(string_to_symbol(nth(1, p)), xa_trmp_env_vals(tail(tail(p)), env, None)) }) }),
            acc
        ))
    }
}

/// Typed stub of a trait call on an open tuple inside a template's abstract check copy (`xa-tr-stub-call` with
/// the parameter types already instantiated).
pub fn xa_trmp_stub_call(mrec: Val, ptys: Val, rty: Val, args: Val) -> Val {
    let fty = vec![sym("fn"), ptys, rty, xa_tr_stub_caps(nth(4, mrec))];
    let lam = vec![
        sym("lambda"),
        xa_tr_stub_params(ptys, 0, None),
        sym("->"),
        rty,
        vec![sym("error"), concat("unreachable trait method stub ", nth(1, mrec))]
    ];
    let tmps = xa_tr_stub_tmps(args, 0, None);
    vec![
        sym("let"),
        tmps,
        vec![
            sym("let"),
            vec![vec![sym("__xat_stub"), vec![sym("__xa_uniq"), None, lam, vec![sym("quote"), fty]]]],
            cons(sym("funcall"), cons(sym("__xat_stub"), xa_tr_binder_syms(tmps, None)))
        ]
    ]
}

/// Concrete resolution of a fully bound tuple: the concrete impl helper, else an instance of the unique matching
/// parameterized impl (element constraints and supertrait obligations checked per instance).
pub fn xa_trmp_rw_conc(hn: Val, args: Val, tlow: Val, tdisp: Val, trec: Val, tuple_2: Val, rty: Val, ctx: Val, st: Val) -> Val {
    let ident = xa_trmp_tuple_ident(tuple_2);
    let im = (if ident.is_none() { None } else { xa_avl_get(concat("im:", xa_tr_k3(tlow, ident, hn)), ctx) });
    let pm = (if al_truthy(&(im)) { None } else { xa_trmp_match_pimpl(tuple_2, xa_trmp_pp_of(tlow, ctx)) });
    if (!im.is_none()) {
        vec![cons(string_to_symbol(tail(im)), args), rty, st]
    } else if pm.is_none() {
        xa_trmp_no_impl(tdisp, tuple_2, ctx)
    } else {
        let rec = head(pm);
        let _sd = xa_trmp_chk_not_seeded(rec, tdisp, tlow, ctx);
        let ivars = nth(1, rec);
        let itys = xa_tr_env_tys(ivars, tail(pm), None);
        let _el = xa_tr_chk_impls(ivars, itys, ctx);
        let _sp = xa_trmp_chk_conc_supers(xa_trmp_trec_smaps(trec), tuple_2, tdisp, ctx);
        let comp = xa_trmp_tuple_comp(tuple_2, None);
        let _c = if comp.is_none() {
            panic!("{}", concat("Type error: types ", concat(xa_trmp_tuple_show(tuple_2), concat(" cannot instantiate trait ", tdisp))))
        } else {
            true
        };
        let tmpl = xa_tr_bimpl_name(tlow, nth(4, rec), hn);
        let own = xa_avl_get(concat("io:", tmpl), ctx);
        let spec = xa_tr_impl_name_c(tlow, comp, hn);
        let st1 = xa_tr_enqueue(
            tmpl,
            spec,
            vec![ident],
            itys,
            tail(pm),
            (if own.is_none() { None } else { tail(own) }),
            st
        );
        vec![cons(string_to_symbol(spec), args), rty, st1]
    }
}

/// Section 2.9 missing-impl diagnostic.
pub fn xa_trmp_no_impl(tdisp: Val, tuple_2: Val, ctx: Val) -> Val {
    if tail(tuple_2).is_none() {
        panic!("{}", concat("Type error: type ", concat(xa_tr_ty_disp_of(head(tuple_2), ctx), concat(" does not implement trait ", tdisp))));
    } else {
        panic!("{}", concat("Type error: types ", concat(xa_trmp_tuple_show(tuple_2), concat(" do not implement trait ", tdisp))));
    }
}

/// Tests whether a concrete tuple implements a trait: a concrete impl, or the unique matching parameterized impl
/// whose element constraints hold in turn (the Wave-T11 test for a trait that is not a Wave-T15 trait).
pub fn xa_trmp_has_impl_p(tlow: Val, tys: Val, ctx: Val, d: Val) -> Val {
    let trec = xa_trmp_trec(tlow, ctx);
    if trec.is_none() {
        None
    } else if xa_trmp_mp_trec_p(trec).is_none() {
        (if tail(tys).is_none() { xa_tr_has_impl_p(tlow, head(tys), ctx, d) } else { None })
    } else if (d > xa_tr_depth_cap()) {
        None
    } else if al_truthy(&(xa_sb_has_p(concat("i:", xa_tr_k2(tlow, xa_trmp_tuple_ident(tys))), ctx))) {
        true
    } else {
        let pm = xa_trmp_match_pimpl(tys, xa_trmp_pp_of(tlow, ctx));
        if al_truthy(&(pm)) {
            xa_tr_has_cps_p(nth(1, head(pm)), xa_tr_env_tys(nth(1, head(pm)), tail(pm), None), ctx, (d + 1))
        } else {
            None
        }
    }
}

/// Re-checks the supertrait obligations of a trait at the concrete tuple one parameterized impl is instantiated at.
pub fn xa_trmp_chk_conc_supers(sm: Val, tuple_2: Val, tdisp: Val, ctx: Val) -> Val {
    if sm.is_none() {
        true
    } else {
        let req = xa_trmp_pick(tuple_2, tail(head(sm)), None);
        if al_truthy(&(xa_trmp_has_impl_p(head(head(sm)), req, ctx, 0))) {
            xa_trmp_chk_conc_supers(tail(sm), tuple_2, tdisp, ctx)
        } else {
            panic!("{}", concat("Type error: ", concat((if tail(req).is_none() { "type " } else { "types " }), concat((if tail(req).is_none() { xa_tr_ty_show(head(req)) } else { xa_trmp_tuple_show(req) }), concat(" must implement supertrait ", concat(xa_tr_trait_disp(head(head(sm)), ctx), concat(" required by ", tdisp)))))));
        }
    }
}

/// The constraint tail of a generic header after `:where`, or nil.
pub fn xa_trmp_split_where(ps: Val) -> Val {
    if pairp(ps).is_none() {
        None
    } else if (symbolp(head(ps)) &&
        (!head(ps).is_none()) &&
        (string_downcase(head(ps).to_string()) == ":where")) {
        tail(ps)
    } else {
        xa_trmp_split_where(tail(ps))
    }
}

/// Tests whether a constraint is an equality constraint `(= (Assoc T ...) T)`.
pub fn xa_trmp_eq_con_p(c: Val) -> Val {
    (pairp(c) && (symbolp(head(c)) && ((!head(c).is_none()) && (head(c).to_string() == "="))))
}

/// Parses the `:where` constraints of a header against the generic's type parameters `alltp`: returns
/// `(unary multi eqs)` where `unary` lists `(var trait-disp)` for a single-parameter constraint on a bare header
/// variable (the shorthand's meaning), `multi` every other trait constraint as `(trait-low . args)` and `eqs` the
/// equality constraints as `(projection . type)`.
pub fn xa_trmp_where_cons(cs: Val, fname: Val, alltp: Val, ctx: Val, un: Val, mu: Val, eqs: Val) -> Val {
    if pairp(cs).is_none() {
        vec![reverse(un), reverse(mu), reverse(eqs)]
    } else {
        let c = head(cs);
        if al_truthy(&(xa_trmp_eq_con_p(c))) {
            if (al_truthy(&(xa_proper_list_p(c))) &&
                (xa_list_len(c) == 3) &&
                al_truthy(&(xa_trat_proj_p(nth(1, c), ctx)))) {
                xa_trmp_where_cons(tail(cs), fname, alltp, ctx, un, mu, cons(cons(nth(1, c), nth(2, c)), eqs))
            } else {
                panic!("{}", concat("Type error: malformed equality constraint ", concat(format_sexp(c), concat(" in ", fname))));
            }
        } else if (if pairp(c) {
            if al_truthy(&(xa_proper_list_p(c))) {
                (symbolp(head(c)) && ((!head(c).is_none()) && pairp(tail(c))))
            } else {
                None
            }
        } else {
            None
        }).is_none() {
            panic!("{}", concat("Type error: invalid constraint ", concat(format_sexp(c), concat(" in ", fname))));
        } else {
            let c_2 = cons(head(c), head(xa_tref_split_args(tail(c))));
            let tdisp = head(c_2).to_string();
            let tlow = string_downcase(tdisp);
            let trec = xa_trmp_trec(tlow, ctx);
            let _k = if trec.is_none() {
                panic!("{}", concat("Type error: unknown trait ", concat(tdisp, concat(" in constraint of ", fname))))
            } else {
                true
            };
            let _a = xa_trmp_chk_arity(tdisp, xa_trmp_trec_n(trec), xa_list_len(tail(c_2)));
            let a1 = nth(1, c_2);
            let unary = if tail(tail(c_2)).is_none() {
                if symbolp(a1) {
                    (if (!a1.is_none()) { xa_str_in_list_p(string_downcase(a1.to_string()), alltp) } else { None })
                } else {
                    None
                }
            } else {
                None
            };
            if al_truthy(&(unary)) {
                xa_trmp_where_cons(tail(cs), fname, alltp, ctx, cons(vec![string_downcase(a1.to_string()), tdisp], un), mu, eqs)
            } else {
                xa_trmp_where_cons(tail(cs), fname, alltp, ctx, un, cons(cons(tlow, tail(c_2)), mu), eqs)
            }
        }
    }
}

/// Header type variables a constraint list mentions (anywhere in its arguments).
pub fn xa_trmp_cons_vars(cs: Val, alltp: Val, acc: Val) -> Val {
    if cs.is_none() {
        acc
    } else {
        xa_trmp_cons_vars(tail(cs), alltp, xa_trmp_vars_in(vec![tail(head(cs))], alltp, acc))
    }
}

/// Header type variables occurring in a list of type expressions, accumulated into `acc` (no duplicates).
pub fn xa_trmp_vars_in(stk: Val, alltp: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if symbolp(head(stk)) {
        let s = (if head(stk).is_none() { "" } else { string_downcase(head(stk).to_string()) });
        xa_trmp_vars_in(tail(stk), alltp, if (al_truthy(&(xa_str_in_list_p(s, alltp))) && (xa_str_in_list_p(s, acc)).is_none()) {
            cons(s, acc)
        } else {
            acc
        })
    } else if pairp(head(stk)) {
        xa_trmp_vars_in(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), alltp, acc)
    } else {
        xa_trmp_vars_in(tail(stk), alltp, acc)
    }
}

/// Merges the shorthand constraints, the unary `:where` constraints and the variables the other constraints
/// mention into one `((var trait-disp ...) ...)` list in header declaration order: the constrained parameters a
/// specialization is keyed by.
pub fn xa_trmp_merge_cps(alltp: Val, cps0: Val, un: Val, mvars: Val, acc: Val) -> Val {
    if alltp.is_none() {
        reverse(acc)
    } else {
        let v = head(alltp);
        let h = xa_tr_cp_assoc(v, cps0);
        let ts = xa_append_fast((if h.is_none() { None } else { tail(h) }), xa_trmp_un_traits(v, un, None));
        xa_trmp_merge_cps(tail(alltp), cps0, un, mvars, if (al_truthy(&(h)) || pairp(ts) || al_truthy(&(xa_str_in_list_p(v, mvars)))) {
            cons(cons(v, ts), acc)
        } else {
            acc
        })
    }
}

/// Trait names the unary `:where` constraints give one variable.
pub fn xa_trmp_un_traits(v: Val, un: Val, acc: Val) -> Val {
    if un.is_none() {
        reverse(acc)
    } else if (v == head(head(un))) {
        xa_trmp_un_traits(v, tail(un), cons(nth(1, head(un)), acc))
    } else {
        xa_trmp_un_traits(v, tail(un), acc)
    }
}

/// Header ambiguity check (Decision A10): every header type variable of a constrained generic must occur in a
/// parameter type or the return type outside projection arguments.
pub fn xa_trmp_chk_hdr_determined(alltp: Val, ptys: Val, ret: Val, fname: Val, ctx: Val) -> Val {
    if alltp.is_none() {
        true
    } else if (al_truthy(&(xa_trmp_mentions_p(ptys, head(alltp), ctx))) ||
        al_truthy(&(xa_trmp_mentions_p(ret, head(alltp), ctx)))) {
        xa_trmp_chk_hdr_determined(tail(alltp), ptys, ret, fname, ctx)
    } else {
        panic!("{}", concat("Type error: type parameter ", concat(head(alltp), concat(" of ", concat(fname, " is not determined by its parameters or result (it appears only in :where or inside projections)")))));
    }
}

/// Projection entailment of a signature: every projection over header variables needs a constraint (with its
/// supertrait closure) of the trait owning the associated type at the same arguments.
pub fn xa_trmp_chk_proj_entail(stk: Val, cl: Val, alltp: Val, ctx: Val) -> Val {
    if stk.is_none() {
        true
    } else if pairp(head(stk)).is_none() {
        xa_trmp_chk_proj_entail(tail(stk), cl, alltp, ctx)
    } else if (al_truthy(&(xa_trat_proj_p(head(stk), ctx))) &&
        pairp(xa_trmp_vars_in(vec![tail(head(stk))], alltp, None))) {
        let p = head(stk);
        let tlow = xa_trat_owner(string_downcase(head(p).to_string()), ctx);
        if al_truthy(&(xa_trmp_con_in_p(cons(tlow, tail(p)), cl))) {
            xa_trmp_chk_proj_entail(cons(tail(p), tail(stk)), cl, alltp, ctx)
        } else {
            panic!("{}", concat("Type error: projection ", concat(string_downcase(format_sexp(p)), concat(" requires a ", concat(xa_trmp_con_show(xa_tr_trait_disp(tlow, ctx), tail(p)), concat(" constraint on ", xa_tr_ty_show(nth(1, p))))))));
        }
    } else {
        xa_trmp_chk_proj_entail(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), cl, alltp, ctx)
    }
}

/// Rejects a projection in a signature outside a trait-constrained scope (a plain definition).
pub fn xa_trmp_chk_no_proj(ptys: Val, ret: Val, fname: Val, ctx: Val) -> Val {
    let p = xa_trmp_first_proj(vec![ptys, ret], ctx);
    if p.is_none() {
        true
    } else {
        panic!("{}", concat("Type error: projection ", concat(string_downcase(format_sexp(p)), " used outside a trait-constrained scope")));
    }
}

/// First projection inside a list of type expressions, or nil.
pub fn xa_trmp_first_proj(stk: Val, ctx: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)).is_none() {
        xa_trmp_first_proj(tail(stk), ctx)
    } else if al_truthy(&(xa_trat_proj_p(head(stk), ctx))) {
        head(stk)
    } else {
        xa_trmp_first_proj(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), ctx)
    }
}

/// Signature analysis of one constrained generic `(def (f a b :where ...) ...)`: returns `(cps multi eqs)` with
/// `cps` the merged constrained parameters, after the ambiguity and projection-entailment checks.
pub fn xa_trmp_generic_cons(hdr: Val, fname: Val, alltp: Val, cps0: Val, ps: Val, ret: Val, ctx: Val) -> Val {
    if ((xa_sb_has_p(" ?hasat", ctx)).is_none() &&
        (if pairp(hdr) { xa_trmp_split_where(tail(hdr)) } else { None }).is_none()) {
        let _hd = if cps0.is_none() {
            true
        } else {
            xa_trmp_chk_hdr_determined(alltp, xa_trmp_ptys(ps, None), ret, fname, ctx)
        };
        vec![cps0, None, None]
    } else {
        xa_trmp_generic_cons_1(hdr, fname, alltp, cps0, ps, ret, ctx)
    }
}

/// Full path of `xa-trmp-generic-cons` for a header with `:where` constraints or a program with associated types.
pub fn xa_trmp_generic_cons_1(hdr: Val, fname: Val, alltp: Val, cps0: Val, ps: Val, ret: Val, ctx: Val) -> Val {
    let wc = xa_trmp_where_cons((if pairp(hdr) { xa_trmp_split_where(tail(hdr)) } else { None }), fname, alltp, ctx, None, None, None);
    let mu = nth(1, wc);
    let eqs = nth(2, wc);
    let mvars = xa_trmp_vars_in(vec![xa_trmp_eq_types(eqs, None)], alltp, xa_trmp_cons_vars(mu, alltp, None));
    let cps = xa_trmp_merge_cps(alltp, cps0, nth(0, wc), mvars, None);
    let ptys = xa_trmp_ptys(ps, None);
    if cps.is_none() {
        let _np = xa_trmp_chk_no_proj(ptys, ret, fname, ctx);
        vec![None, None, None]
    } else {
        let _hd = xa_trmp_chk_hdr_determined(alltp, ptys, ret, fname, ctx);
        let cl = xa_trmp_close_cons(xa_append_fast(xa_trmp_unary_cons(cps, None), mu), ctx);
        let _pe = xa_trmp_chk_proj_entail(vec![ptys, ret, xa_trmp_eq_types(eqs, None)], cl, alltp, ctx);
        vec![cps, mu, eqs]
    }
}

/// Both sides of every equality constraint, as one list of types.
pub fn xa_trmp_eq_types(eqs: Val, acc: Val) -> Val {
    if eqs.is_none() {
        acc
    } else {
        xa_trmp_eq_types(tail(eqs), cons(head(head(eqs)), cons(tail(head(eqs)), acc)))
    }
}

/// Rewrites the arguments of an `if`: the test with no expected type, both branches with the form's own.
pub fn xa_trmp_rw_if_args(args: Val, env: Val, tps: Val, ctx: Val, st: Val) -> Val {
    if pairp(args).is_none() {
        vec![args, None, st]
    } else {
        let rt = xa_tr_rw_expr(head(args), env, xa_trmp_want_clear(tps), ctx, st);
        let rb = xa_trmp_rw_keep(tail(args), env, tps, ctx, nth(2, rt), None, None);
        vec![cons(nth(0, rt), nth(0, rb)), cons(nth(1, rt), nth(1, rb)), nth(2, rb)]
    }
}

/// Expected type of a `bind` / `mv-let` producer: `(values T1 ...)` when every binder is typed, else nil.
pub fn xa_trmp_values_want(bnds: Val) -> Val {
    let ts = (if al_truthy(&(xa_proper_list_p(bnds))) { xa_trmp_ptys(bnds, None) } else { None });
    if (pairp(ts) && (xa_str_in_list_p("nil", xa_trmp_nil_marks(ts, None))).is_none()) {
        cons(sym("values"), ts)
    } else {
        None
    }
}

/// Marks each element of a type list `"nil"` when absent, for the all-typed test.
pub fn xa_trmp_nil_marks(ts: Val, acc: Val) -> Val {
    if ts.is_none() {
        acc
    } else {
        xa_trmp_nil_marks(tail(ts), cons((if head(ts).is_none() { "nil" } else { "t" }), acc))
    }
}

/// Rewrites each expression of a list under the same mode map (expected type kept): the branches of an `if`.
pub fn xa_trmp_rw_keep(xs: Val, env: Val, tps: Val, ctx: Val, st: Val, acc: Val, tacc: Val) -> Val {
    if pairp(xs).is_none() {
        vec![reverse(acc), reverse(tacc), st]
    } else {
        let r = xa_tr_rw_expr(head(xs), env, tps, ctx, st);
        xa_trmp_rw_keep(tail(xs), env, tps, ctx, nth(2, r), cons(nth(0, r), acc), cons(nth(1, r), tacc))
    }
}

/// Checked matching of a constrained generic's arguments (used when it carries `:where` multi-parameter or
/// equality constraints), failing at the first contradiction.
pub fn xa_trmp_match_gargs(ps: Val, tys: Val, tpset: Val, env: Val, fname: Val, i: Val, ctx: Val) -> Val {
    if (pairp(ps).is_none() || pairp(tys).is_none()) {
        env
    } else {
        let dt = (if (pairp(head(ps)) && pairp(tail(head(ps)))) { nth(1, head(ps)) } else { None });
        let env1 = xa_trmp_match(dt, head(tys), tpset, env, ctx);
        if al_eq(env1, sym("fail")) {
            panic!("{}", concat("Type error: argument ", concat((i + 1).to_string(), concat(" of constrained generic ", concat(fname, concat(" expects ", concat(xa_tr_ty_show(xa_tr_subst_env(dt, env)), concat(" but got ", xa_tr_ty_show(head(tys))))))))));
        } else {
            xa_trmp_match_gargs(tail(ps), tail(tys), tpset, env1, fname, (i + 1), ctx)
        }
    }
}

/// Checks the multi-parameter and equality constraints of one constrained generic call at the binding `benv`:
/// inside a template an open constraint must be entailed, otherwise each must have an impl; each equality
/// constraint must hold after projection normalization.
pub fn xa_trmp_chk_gcons(mu: Val, eqs: Val, benv: Val, tps: Val, ctx: Val, fname: Val) -> Val {
    let _m = xa_trmp_chk_gcons_mu(mu, benv, tps, ctx);
    xa_trmp_chk_gcons_eq(eqs, benv, tps, ctx, fname)
}

/// Multi-parameter constraint loop of `xa-trmp-chk-gcons`.
pub fn xa_trmp_chk_gcons_mu(mu: Val, benv: Val, tps: Val, ctx: Val) -> Val {
    if mu.is_none() {
        true
    } else {
        let tlow = head(head(mu));
        let tdisp = xa_tr_trait_disp(tlow, ctx);
        let args = xa_trmp_fix_list(tail(head(mu)), benv, tps, ctx, None);
        let _c = (if al_truthy(&(xa_trmp_tuple_open_p(args, tps))) { xa_trmp_chk_entailed(tlow, tdisp, args, tps, ctx) } else { (if al_truthy(&(xa_trmp_has_impl_p(tlow, args, ctx, 0))) { true } else { xa_trmp_no_impl(tdisp, args, ctx) }) });
        xa_trmp_chk_gcons_mu(tail(mu), benv, tps, ctx)
    }
}

/// Instantiates each type of a list at `benv` and fixes its projections.
pub fn xa_trmp_fix_list(tys: Val, benv: Val, tps: Val, ctx: Val, acc: Val) -> Val {
    if pairp(tys).is_none() {
        reverse(acc)
    } else {
        xa_trmp_fix_list(tail(tys), benv, tps, ctx, cons(xa_trat_fix_ty(xa_tr_subst_env(head(tys), benv), tps, ctx), acc))
    }
}

/// Equality constraint loop of `xa-trmp-chk-gcons`.
pub fn xa_trmp_chk_gcons_eq(eqs: Val, benv: Val, tps: Val, ctx: Val, fname: Val) -> Val {
    if eqs.is_none() {
        true
    } else {
        let raw = xa_tr_subst_env(head(head(eqs)), benv);
        let lhs = xa_trat_fix_ty(raw, tps, ctx);
        let rhs = xa_trat_fix_ty(xa_tr_subst_env(tail(head(eqs)), benv), tps, ctx);
        if (xa_tr_ty_key(lhs) == xa_tr_ty_key(rhs)) {
            xa_trmp_chk_gcons_eq(tail(eqs), benv, tps, ctx, fname)
        } else {
            panic!("{}", concat("Type error: ", concat(xa_tr_ty_show(raw), concat(" is ", concat(xa_tr_ty_show(lhs), concat(", but ", concat(fname, concat(" requires ", xa_tr_ty_show(rhs)))))))));
        }
    }
}

/// True when every synthetic Skolem symbol `__xat_at_*` occurring inside `stk` is declared in caller mode map `tps`.
pub fn xa_trmp_skolems_bound_p(stk: Val, tps: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if x.is_none() {
            xa_trmp_skolems_bound_p(rem, tps)
        } else if symbolp(x) {
            let nm = string_downcase(x.to_string());
            if (al_truthy(&(string_eq_at(nm, 0, xa_trat_skolem_pfx()))) && (xa_sb_has_p(nm, tps)).is_none()) {
                None
            } else {
                xa_trmp_skolems_bound_p(rem, tps)
            }
        } else if pairp(x) {
            xa_trmp_skolems_bound_p(cons(head(x), cons(tail(x), rem)), tps)
        } else {
            xa_trmp_skolems_bound_p(rem, tps)
        }
    }
}

/// Resolves a call of a constrained generic to its monomorphized instance (or, inside a check copy, to the
/// callee's check copy): Wave-T11 unification, or checked matching when the generic carries `:where`
/// multi-parameter or equality constraints; then the expected type fixes still-unbound (return-only) parameters.
/// In abstract mode (`__xat__chk`), preserves associated-type and return-only return types via `__xa_uniq` so `gtyp`
/// never erases unbound callee Skolem or return-only parameters to gradual `any`.
pub fn xa_trmp_rw_generic(hn: Val, args: Val, tys: Val, tps: Val, ctx: Val, st: Val) -> Val {
    let g = tail(xa_avl_get(concat("g:", hn), ctx));
    let ps = nth(2, g);
    let cps = nth(8, g);
    let tpset = nth(9, g);
    let mu = xa_nth_safe(12, g);
    let eqs = xa_nth_safe(13, g);
    let _ar = if (xa_list_len(args) == xa_list_len(ps)) {
        true
    } else {
        panic!("{}", concat("Type error: constrained generic ", concat(hn, concat(" expects ", concat(xa_list_len(ps).to_string(), " arguments")))))
    };
    let tyenv0 = if (al_truthy(&(mu)) || al_truthy(&(eqs))) {
        xa_trmp_match_gargs(ps, tys, tpset, None, hn, 0, ctx)
    } else {
        xa_tr_unify_params(ps, tys, tpset, None)
    };
    let wset = if (al_truthy(&(mu)) || al_truthy(&(eqs))) {
        tpset
    } else {
        xa_trmp_ret_only_set(nth(10, g), xa_trmp_ptys(ps, None), ctx, None)
    };
    let tyenv = if (al_truthy(&(nth(3, g))) && al_truthy(&(wset))) {
        xa_trmp_match_want(nth(4, g), xa_trmp_want_get(tps), wset, tyenv0, ctx)
    } else {
        tyenv0
    };
    let tyargs = xa_tr_cp_types(cps, tyenv, hn, None);
    let rty = xa_trat_fix_ty(
        (if al_truthy(&(nth(3, g))) { xa_tr_inst_ty(nth(4, g), tyenv, tpset) } else { None }),
        tps,
        ctx
    );
    let benv = xa_tr_bind_cps(cps, tyargs, None);
    if al_truthy(&(xa_tr_abs_p(tps))) {
        let _en = xa_tr_chk_entail(cps, tyargs, tps, ctx, hn);
        let _mu = xa_trmp_chk_gcons(mu, eqs, benv, tps, ctx, hn);
        let econs = xa_nth_safe(14, g);
        let esig = (if econs.is_none() { None } else { xa_tref_gen_sigma(econs, benv, tps, ctx, None) });
        let rty1 = (if (rty.is_none() || esig.is_none()) { rty } else { xa_tref_subst(rty, esig) });
        let call = xa_tref_wrap_charge(
            xa_tref_gen_charge(g, benv, tps, ctx),
            cons(string_to_symbol(xa_tr_chk_name(hn)), args)
        );
        let need_ty = if al_truthy(&(rty1)) {
            if al_truthy(&(nth(3, g))) {
                if (!(pairp(rty1) && symbolp(head(rty1)) && (string_downcase(head(rty1).to_string()) == "values"))) {
                    if al_truthy(&(xa_trmp_skolems_bound_p(vec![rty1], tps))) {
                        al_or(
                            xa_trat_has_proj_p(nth(4, g), ctx),
                            || (!((xa_trmp_ret_only_set(nth(10, g), xa_trmp_ptys(ps, None), ctx, None)).is_none()))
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
        };
        vec![
            if al_truthy(&(need_ty)) {
                vec![sym("__xa_uniq"), None, call, vec![sym("quote"), rty1]]
            } else {
                call
            },
            rty1,
            st
        ]
    } else {
        let idents = xa_tr_cp_idents(tyargs, cps, hn, None);
        let _im = xa_tr_chk_impls(cps, tyargs, ctx);
        let _mu = xa_trmp_chk_gcons(mu, eqs, benv, tps, ctx, hn);
        let effenv = xa_tref_spec_effenv(
            xa_nth_safe(14, g),
            xa_tref_bang_names(nth(11, g), None),
            xa_trmp_spec_env(tyenv, ctx),
            hn,
            ctx
        );
        let rty1 = (if (rty.is_none() || effenv.is_none()) { rty } else { xa_tref_subst(rty, effenv) });
        let spec = xa_tr_spec_name(hn, xa_tr_cp_comps(tyargs, cps, hn, None));
        let st1 = xa_tr_enqueue(hn, spec, idents, tyargs, None, xa_trxu_gen_owner(hn, ctx), st);
        vec![cons(string_to_symbol(spec), args), rty1, st1]
    }
}

/// Type parameters no parameter type mentions (return-only), as an AVL set: the only ones the expected type may
/// fix for a generic whose constraints are all single-parameter (Section 2.6.1 N = 1 parity).
pub fn xa_trmp_ret_only_set(alltp: Val, ptys: Val, ctx: Val, acc: Val) -> Val {
    if alltp.is_none() {
        acc
    } else if al_truthy(&(xa_trmp_mentions_p(ptys, head(alltp), ctx))) {
        xa_trmp_ret_only_set(tail(alltp), ptys, ctx, acc)
    } else {
        xa_trmp_ret_only_set(tail(alltp), ptys, ctx, xa_avl_put(head(alltp), true, acc))
    }
}

/// Closed in-scope constraints of a template or default copy: its unary bounds, its multi-parameter constraints
/// and the `dc:` constraints Pass A recorded for an inherited default method, under the supertrait closure.
pub fn xa_trmp_scope_cons(fnlow: Val, g: Val, ctx: Val) -> Val {
    let dc = xa_avl_get(concat("dc:", fnlow), ctx);
    xa_trmp_close_cons(xa_append_fast(
        if g.is_none() {
            None
        } else {
            xa_append_fast(xa_trmp_unary_cons(nth(8, g), None), xa_nth_safe(12, g))
        },
        (if dc.is_none() { None } else { tail(dc) })
    ), ctx)
}

/// Puts one entry into a mode map only when its value is non-nil.
pub fn xa_trmp_put_some(k: Val, v: Val, tps: Val) -> Val {
    if v.is_none() {
        tps
    } else {
        xa_avl_put(k, v, tps)
    }
}

/// Mode map of an ordinary definition: its name for diagnostics and, for an inherited default method, the
/// in-scope constraints of its impl (Section 2.6 step 3).
pub fn xa_trmp_def_tps(fnlow: Val, tps: Val, ctx: Val) -> Val {
    let dc = xa_avl_get(concat("dc:", fnlow), ctx);
    xa_trmp_put_some(" ?cons", (if dc.is_none() { None } else { tail(dc) }), xa_avl_put(" ?fn", fnlow, tps))
}

/// Equality constraints as `((normalized-projection-key . type) ...)`, the shape `xa-trat-skolemize` reads.
pub fn xa_trmp_eq_keys(eqs: Val, tps: Val, ctx: Val, acc: Val) -> Val {
    if eqs.is_none() {
        reverse(acc)
    } else {
        xa_trmp_eq_keys(tail(eqs), tps, ctx, cons(cons(xa_tr_ty_key(xa_trmp_norm_prot(head(head(eqs)), tps, ctx)), tail(head(eqs))), acc))
    }
}

/// Mode map of a template's abstract check copy: diagnostics name, in-scope constraints, equality constraints,
/// the synthetic parameters of its open projections (with their bounds) and a `" ?sub"` whose `" ?fix"` entry
/// skolemizes local annotations. Returns `(mode-map . synthetic-header-symbols)`.
pub fn xa_trmp_chk_tps(fnlow: Val, g: Val, tps0: Val, ctx: Val) -> Val {
    let tps1 = xa_trmp_put_some(" ?cons", xa_trmp_scope_cons(fnlow, g, ctx), xa_avl_put(" ?fn", fnlow, tps0));
    if (xa_sb_has_p(" ?hasat", ctx)).is_none() {
        cons(tps1, None)
    } else {
        let tps2 = xa_trmp_put_some(" ?eqs", xa_trmp_eq_keys(xa_nth_safe(13, g), tps1, ctx, None), tps1);
        let projs = xa_trat_collect_projs(
            vec![
                nth(2, g),
                nth(4, g),
                nth(7, g),
                xa_trmp_cons_projs(tail(xa_avl_get(" ?cons", tps1)), ctx, None),
                xa_trmp_eq_rhs(xa_nth_safe(13, g), None)
            ],
            tps2,
            ctx,
            None,
            None
        );
        let sk = xa_trat_add_skolems(xa_trmp_norm_list(projs, tps2, ctx, None), tps2, ctx, None);
        cons(xa_avl_put(" ?sub", xa_avl_put(" ?fix", cons(ctx, head(sk)), None), head(sk)), tail(sk))
    }
}

/// Every projection `(Assoc T ...)` an in-scope constraint induces (one per associated type of its trait), so a
/// check copy declares a synthetic parameter for a projection a called method returns without the template ever
/// writing it.
pub fn xa_trmp_cons_projs(cs: Val, ctx: Val, acc: Val) -> Val {
    if pairp(cs).is_none() {
        acc
    } else {
        let r = xa_trmp_trec(head(head(cs)), ctx);
        xa_trmp_cons_projs(tail(cs), ctx, if r.is_none() {
            acc
        } else {
            xa_trmp_assoc_apps(xa_trmp_trec_assocs(r), tail(head(cs)), acc)
        })
    }
}

/// `(assoc . args)` for each associated type declaration of a list.
pub fn xa_trmp_assoc_apps(as_: Val, args: Val, acc: Val) -> Val {
    if pairp(as_).is_none() {
        acc
    } else {
        xa_trmp_assoc_apps(tail(as_), args, cons(cons(string_to_symbol(head(head(as_))), args), acc))
    }
}

/// Right-hand sides of equality constraints `((projection . T) ...)`.
pub fn xa_trmp_eq_rhs(eqs: Val, acc: Val) -> Val {
    if pairp(eqs).is_none() {
        acc
    } else {
        xa_trmp_eq_rhs(tail(eqs), cons(tail(head(eqs)), acc))
    }
}

/// Normalizes each type of a list, the type parameters of `tps` protected (`xa-trmp-norm-prot`).
pub fn xa_trmp_norm_list(tys: Val, tps: Val, ctx: Val, acc: Val) -> Val {
    if tys.is_none() {
        reverse(acc)
    } else {
        xa_trmp_norm_list(tail(tys), tps, ctx, cons(xa_trmp_norm_prot(head(tys), tps, ctx), acc))
    }
}

/// Normalizes a type's projections with every bound type parameter of `tps` protected: a parameter is hidden behind
/// a reserved placeholder while impls are selected, so `(Elem a)` over a generic `a` never resolves against the impl
/// of a declared type `A` (type names are case-insensitive), then restored.
pub fn xa_trmp_norm_prot(ty: Val, tps: Val, ctx: Val) -> Val {
    if al_truthy(&(xa_tr_ty_open_p(ty, tps))) {
        xa_trmp_tv_unhide(xa_trat_normalize(xa_trmp_tv_hide(ty, tps), ctx, None))
    } else {
        xa_trat_normalize(ty, ctx, None)
    }
}

/// Reserved placeholder prefix of a protected type parameter (`__xat_` names are reserved to the compiler).
pub fn xa_trmp_tv_pfx() -> Val {
    "__xat_tv_"
}

/// Replaces each type parameter of `tps` inside a type by its placeholder; a `(struct X)` reference names a
/// declared type and is kept.
pub fn xa_trmp_tv_hide(ty: Val, tps: Val) -> Val {
    if ty.is_none() {
        ty
    } else if symbolp(ty) {
        let s = ty.to_string();
        if ((s.len() > 0) &&
            (al_at(s, 0) == 32).is_none() &&
            al_truthy(&(xa_sb_has_p(string_downcase(s), tps)))) {
            string_to_symbol(concat(xa_trmp_tv_pfx(), s))
        } else {
            ty
        }
    } else if al_truthy(&(xa_tr_struct_ref_p(ty))) {
        ty
    } else if pairp(ty) {
        cons(xa_trmp_tv_hide1(head(ty), tps), xa_trmp_tv_hide1(tail(ty), tps))
    } else {
        ty
    }
}

/// Indirection keeping `xa-trmp-tv-hide` free of non-tail direct self-recursion.
pub fn xa_trmp_tv_hide1(ty: Val, tps: Val) -> Val {
    xa_trmp_tv_hide(ty, tps)
}

/// Restores every placeholder of `xa-trmp-tv-hide` to its type parameter.
pub fn xa_trmp_tv_unhide(ty: Val) -> Val {
    if ty.is_none() {
        ty
    } else if symbolp(ty) {
        let s = ty.to_string();
        let n = xa_trmp_tv_pfx().len();
        if ((s.len() > n) &&
            ((&s[0..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == xa_trmp_tv_pfx())) {
            string_to_symbol((&s[n..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            ty
        }
    } else if pairp(ty) {
        cons(xa_trmp_tv_unhide1(head(ty)), xa_trmp_tv_unhide1(tail(ty)))
    } else {
        ty
    }
}

/// Indirection keeping `xa-trmp-tv-unhide` free of non-tail direct self-recursion.
pub fn xa_trmp_tv_unhide1(ty: Val) -> Val {
    xa_trmp_tv_unhide(ty)
}

/// Fixes the projections of every declared parameter type of a binder list.
pub fn xa_trmp_fix_params(ps: Val, tps: Val, ctx: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        xa_trmp_fix_params(tail(ps), tps, ctx, cons(
            if (pairp(p) && pairp(tail(p))) {
                cons(head(p), cons(xa_trat_fix_ty(nth(1, p), tps, ctx), tail(tail(p))))
            } else {
                p
            },
            acc
        ))
    }
}

/// Substitution map of a specialization, with the `" ?fix"` entry normalizing the projections it exposes when
/// the program declares associated types.
pub fn xa_trmp_spec_env(tyenv: Val, ctx: Val) -> Val {
    if al_truthy(&(xa_sb_has_p(" ?hasat", ctx))) {
        xa_avl_put(" ?fix", cons(ctx, None), tyenv)
    } else {
        tyenv
    }
}

/// Mode map of a specialization's body: substitution, diagnostics name and in-scope constraints instantiated.
pub fn xa_trmp_spec_tps(fnlow: Val, g: Val, tyenv: Val, tps0: Val, ctx: Val) -> Val {
    xa_trmp_put_some(" ?cons", xa_trmp_subst_cons(xa_trmp_scope_cons(fnlow, g, ctx), tyenv, None), xa_avl_put(" ?fn", fnlow, xa_avl_put(" ?sub", tyenv, tps0)))
}

/// Instantiates the arguments of each constraint of a list at a substitution.
pub fn xa_trmp_subst_cons(cs: Val, env: Val, acc: Val) -> Val {
    if cs.is_none() {
        reverse(acc)
    } else {
        xa_trmp_subst_cons(tail(cs), env, cons(cons(head(head(cs)), xa_trmp_subst_all(tail(head(cs)), env, None)), acc))
    }
}

/// Substitutes every type of a list.
pub fn xa_trmp_subst_all(tys: Val, env: Val, acc: Val) -> Val {
    if pairp(tys).is_none() {
        reverse(acc)
    } else {
        xa_trmp_subst_all(tail(tys), env, cons(xa_trat_subst_sub(head(tys), env), acc))
    }
}

/// Metadata record of a Wave-T15 trait the unit declares, from its validated trait table record.
pub fn xa_trmp_meta2_trait(tlow: Val, trec: Val) -> Val {
    xa_append_fast(
        vec![
            sym("__xa_trait_meta2"),
            tlow,
            nth(0, trec),
            xa_trmp_trec_tps(trec),
            xa_trmp_meta2_methods(nth(2, trec), None),
            xa_trmp_trec_smaps(trec),
            xa_trmp_meta2_assocs(xa_trmp_trec_assocs(trec), None),
            xa_trmp_defaulted(nth(2, trec), None)
        ],
        xa_tref_meta2_trait_slot(trec)
    )
}

/// Method tuples of a meta2 trait record (the contract slot always present).
pub fn xa_trmp_meta2_methods(recs: Val, acc: Val) -> Val {
    if recs.is_none() {
        reverse(acc)
    } else {
        let r = head(recs);
        xa_trmp_meta2_methods(tail(recs), cons(
            vec![nth(1, r), xa_tr_meta_params(nth(2, r), None), nth(3, r), nth(4, r), xa_nth_safe(6, r)],
            acc
        ))
    }
}

/// Associated type tuples `("<assoc>" ("<bound>" ...))` of a meta2 trait record.
pub fn xa_trmp_meta2_assocs(as_: Val, acc: Val) -> Val {
    if as_.is_none() {
        reverse(acc)
    } else {
        xa_trmp_meta2_assocs(tail(as_), cons(vec![head(head(as_)), nth(2, head(as_))], acc))
    }
}

/// Names of the methods of a trait that carry a default body.
pub fn xa_trmp_defaulted(recs: Val, acc: Val) -> Val {
    if recs.is_none() {
        reverse(acc)
    } else if (xa_nth_safe(7, head(recs))).is_none() {
        xa_trmp_defaulted(tail(recs), acc)
    } else {
        xa_trmp_defaulted(tail(recs), cons(nth(0, head(recs)), acc))
    }
}

/// Tests whether an impl form publishes a meta2 record: several target positions, an associated type binding, a
/// bare-variable position, a Wave-T15 trait known to this unit, or a Wave-T18 effect slot. The last test reads the
/// impl form alone, so an effectful impl of a trait a sibling unit declares keeps its effects in the interface
/// instead of the effect-free Wave-T11 record, which importers would read as pure.
pub fn xa_trmp_meta2_impl_p(f: Val, ctx: Val) -> Val {
    let h = xa_trmp_impl_hdr(f);
    let trec = if (pairp(h) && symbolp(head(h)) && (!head(h).is_none())) {
        xa_trmp_trec(string_downcase(head(h).to_string()), ctx)
    } else {
        None
    };
    if pairp(h) {
        if pairp(tail(h)) {
            if pairp(tail(tail(h))) {
                true
            } else {
                al_or(
                    (if al_truthy(&(trec)) { xa_trmp_mp_trec_p(trec) } else { None }),
                    || al_or(
                        xa_trmp_has_assoc_p((if al_truthy(&(xa_trmp_pimpl_form_p(f))) { tail(tail(tail(f))) } else { tail(tail(f)) })),
                        || al_or(
                            (if al_truthy(&(xa_trmp_pimpl_form_p(f))) { symbolp(nth(1, h)) } else { None }),
                            || pairp(xa_tref_meta2_impl_slot(f))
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

/// Declaration-only discovery of one impl's record (`xa-xif-discover-traits-impls`): patterns, published method
/// names, variable constraints and associated type bindings, read from the impl form alone (no trait or type
/// reference is resolved, so a sibling's trait or type stays a plain name).
pub fn xa_trmp_meta2_impl(f: Val, ctx: Val) -> Val {
    let pimpl = xa_trmp_pimpl_form_p(f);
    let h = xa_trmp_impl_hdr(f);
    let tlow = string_downcase(head(h).to_string());
    let ivars = if al_truthy(&(pimpl)) {
        xa_trmp_iface_ivars(xa_tref_pimpl_tparams(nth(1, f)), None)
    } else {
        None
    };
    let ivs = xa_trmp_cars(ivars, None);
    let pats = xa_trmp_iface_pats(tail(h), ivs, None);
    let comp = if al_truthy(&(pimpl)) {
        xa_trmp_iface_pcomp(pats, None)
    } else {
        xa_trmp_tuple_comp(tail(h), None)
    };
    let body = (if al_truthy(&(pimpl)) { tail(tail(tail(f))) } else { tail(tail(f)) });
    let sa = xa_trmp_split_assocs(body, None, None);
    if comp.is_none() {
        None
    } else {
        xa_append_fast(
            vec![
                sym("__xa_impl_meta2"),
                tlow,
                pats,
                xa_trmp_iface_inh_methods(xa_trmp_iface_methods(tail(sa), tlow, comp, pimpl, None), tlow, comp, pimpl, ctx),
                ivars,
                xa_trmp_iface_binds(head(sa), None)
            ],
            xa_tref_meta2_impl_slot(f)
        )
    }
}

/// A concrete impl's published method list extended with the trait's defaulted methods the impl inherits (their
/// helpers are compiled in this unit too); a parameterized impl's inherited methods are per-instance templates.
pub fn xa_trmp_iface_inh_methods(ms: Val, tlow: Val, comp: Val, pimpl: Val, ctx: Val) -> Val {
    let r = (if al_truthy(&(pimpl)) { None } else { xa_trmp_trec(tlow, ctx) });
    if r.is_none() {
        ms
    } else {
        xa_trmp_inh_loop(xa_trmp_defaulted(nth(2, r), None), ms, tlow, comp, ms)
    }
}

/// Appends `(name helper)` for each defaulted method name the method list lacks.
pub fn xa_trmp_inh_loop(dfs: Val, ms: Val, tlow: Val, comp: Val, acc: Val) -> Val {
    if pairp(dfs).is_none() {
        acc
    } else if al_truthy(&(xa_trmp_ms_has_p(xa_tr_base_name(head(dfs)), ms))) {
        xa_trmp_inh_loop(tail(dfs), ms, tlow, comp, acc)
    } else {
        xa_trmp_inh_loop(tail(dfs), ms, tlow, comp, xa_append_fast(
            acc,
            vec![vec![xa_tr_base_name(head(dfs)), xa_tr_impl_name_c(tlow, comp, xa_tr_base_name(head(dfs)))]]
        ))
    }
}

/// Tests whether a published method list names a method.
pub fn xa_trmp_ms_has_p(nm: Val, ms: Val) -> Val {
    if pairp(ms).is_none() {
        None
    } else if (head(head(ms)) == nm) {
        true
    } else {
        xa_trmp_ms_has_p(nm, tail(ms))
    }
}

/// Interface `def`s of a unit's impls plus, for each concrete Wave-T15 impl of a trait declared in the same unit,
/// one `def` per defaulted method it inherits, at its helper name with the trait's parameters instantiated at the
/// impl's targets, so a sibling calling an inherited method links against a published `S` stub.
pub fn xa_trmp_iface_add_inherited(forms: Val, defs: Val) -> Val {
    xa_trmp_inh_defs(forms, forms, defs)
}

/// Walk of `xa-trmp-iface-add-inherited`.
pub fn xa_trmp_inh_defs(fs: Val, forms: Val, acc: Val) -> Val {
    if pairp(fs).is_none() {
        acc
    } else {
        let f = head(fs);
        let ok = if al_truthy(&(xa_trm_impl_form_p(f))) {
            if al_truthy(&(xa_trmp_iface_mp_impl_p(f))) {
                xa_trmp_pimpl_form_p(f).is_none()
            } else {
                None
            }
        } else {
            None
        };
        let h = (if al_truthy(&(ok)) { xa_trmp_impl_hdr(f) } else { None });
        let tf = if (al_truthy(&(h)) && symbolp(head(h))) {
            xa_trmp_find_trait_form(string_downcase(head(h).to_string()), forms)
        } else {
            None
        };
        xa_trmp_inh_defs(tail(fs), forms, (if tf.is_none() { acc } else { xa_append_fast(acc, xa_trmp_inh_stubs(f, h, tf)) }))
    }
}

/// The `(trait ...)` form of a unit declaring a trait, or nil.
pub fn xa_trmp_find_trait_form(tlow: Val, fs: Val) -> Val {
    if pairp(fs).is_none() {
        None
    } else if (pairp(head(fs)) &&
        symbolp(head(head(fs))) &&
        (string_downcase(head(head(fs)).to_string()) == "trait") &&
        pairp(tail(head(fs))) &&
        pairp(nth(1, head(fs))) &&
        symbolp(head(nth(1, head(fs)))) &&
        (string_downcase((head(nth(1, head(fs)))).to_string()) == tlow)) {
        head(fs)
    } else {
        xa_trmp_find_trait_form(tlow, tail(fs))
    }
}

/// Inherited-method `def`s of one concrete impl `f` (header `h`) of the trait form `tf`: the trait's parameters and
/// the impl's `(:type Assoc T)` bindings are both substituted, so a stub never names an associated type, and the
/// trait's effect parameters are instantiated at the impl's effect arguments (`xa-tref-sig-tail`).
pub fn xa_trmp_inh_stubs(f: Val, h: Val, tf: Val) -> Val {
    let tlow = string_downcase(head(h).to_string());
    let comp = xa_trmp_tuple_comp(tail(h), None);
    let env0 = xa_trmp_zip_avl(xa_tr_lows(xa_tref_hdr_types(tail(nth(1, tf)), None), None), tail(h), None);
    let env = xa_trmp_bind_env(xa_trmp_iface_binds(head(xa_trmp_split_assocs(tail(tail(f)), None, None)), None), env0);
    let have = xa_trmp_iface_methods(tail(tail(f)), tlow, comp, None, None);
    let sg = xa_trxu_impl_sigma(f, xa_tref_hdr_evars(tail(nth(1, tf)), None));
    if comp.is_none() {
        None
    } else {
        xa_trmp_inh_stub_loop(tail(tail(tf)), have, tlow, comp, env, sg, None)
    }
}

/// Adds each `("<assoc>" T)` binding to a substitution under its lowercase name and its unqualified base name.
pub fn xa_trmp_bind_env(bs: Val, env: Val) -> Val {
    if bs.is_none() {
        env
    } else {
        xa_trmp_bind_env(tail(bs), xa_avl_put(
            xa_tr_base_name(head(head(bs))),
            nth(1, head(bs)),
            xa_avl_put(head(head(bs)), nth(1, head(bs)), env)
        ))
    }
}

/// One `def` per default member of a trait body the impl does not define.
pub fn xa_trmp_inh_stub_loop(ms: Val, have: Val, tlow: Val, comp: Val, env: Val, sg: Val, acc: Val) -> Val {
    if pairp(ms).is_none() {
        reverse(acc)
    } else {
        let d = head(ms);
        let nm = if (pairp(d) &&
                symbolp(head(d)) &&
                al_truthy(&(xa_proper_list_p(d))) &&
                pairp(tail(d)) &&
                pairp(tail(tail(d))) &&
                al_truthy(&(xa_trm_def_head_p(string_downcase(head(d).to_string()))))) {
            xa_tr_base_name(string_downcase((xa_def_hdr_name(nth(1, d))).to_string()))
        } else {
            None
        };
        xa_trmp_inh_stub_loop(tail(ms), have, tlow, comp, env, sg, if (nm.is_none() || al_truthy(&(xa_trmp_ms_has_p(nm, have)))) {
            acc
        } else {
            cons(
                cons(
                    sym("def"),
                    cons(
                        string_to_symbol(xa_tr_impl_name_c(tlow, comp, nm)),
                        xa_tref_sig_tail(xa_tr_subst_env(tail(tail(d)), env), sg)
                    )
                ),
                acc
            )
        })
    }
}

/// `("<var>" "<trait>" ...)` entries of an impl's variable declarations, lowercased.
pub fn xa_trmp_iface_ivars(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else if (symbolp(head(ps)) && (!head(ps).is_none())) {
        xa_trmp_iface_ivars(tail(ps), cons(vec![string_downcase(head(ps).to_string())], acc))
    } else if (pairp(head(ps)) && al_truthy(&(xa_proper_list_p(head(ps)))) && symbolp(head(head(ps)))) {
        xa_trmp_iface_ivars(tail(ps), cons(xa_tr_lows(head(ps), None), acc))
    } else {
        xa_trmp_iface_ivars(tail(ps), acc)
    }
}

/// Published patterns of an impl's targets: a variable symbol, a `(ctor var ...)` list, or a concrete key string.
pub fn xa_trmp_iface_pats(tys: Val, ivs: Val, acc: Val) -> Val {
    if pairp(tys).is_none() {
        reverse(acc)
    } else {
        let ty = head(tys);
        let nm = xa_tr_tyname(ty);
        xa_trmp_iface_pats(tail(tys), ivs, cons(
            (if (al_truthy(&(nm)) && al_truthy(&(xa_str_in_list_p(nm, ivs)))) { string_to_symbol(nm) } else { (if (pairp(ty) && pairp(ivs) && symbolp(head(ty))) { xa_tr_syms(xa_tr_lows(ty, None), None) } else { xa_tr_ty_key(ty) }) }),
            acc
        ))
    }
}

/// Mangled component of published patterns, the parameterized-impl naming contract.
pub fn xa_trmp_iface_pcomp(pats: Val, acc: Val) -> Val {
    if pats.is_none() {
        acc
    } else {
        let p = head(pats);
        let c = (if stringp(p) { xa_tr_zenc(p) } else { (if pairp(p) { xa_tr_zenc(head(p).to_string()) } else { "zv" }) });
        xa_trmp_iface_pcomp(tail(pats), (if acc.is_none() { c } else { concat(acc, concat("__", c)) }))
    }
}

/// `("<method>" "<mangled>")` pairs of the methods an impl block defines.
pub fn xa_trmp_iface_methods(ds: Val, tlow: Val, comp: Val, pimpl: Val, acc: Val) -> Val {
    if pairp(ds).is_none() {
        reverse(acc)
    } else {
        let d = head(ds);
        let nm = if (pairp(d) &&
                symbolp(head(d)) &&
                pairp(tail(d)) &&
                symbolp(nth(1, d)) &&
                (!((nth(1, d)).is_none())) &&
                al_truthy(&(xa_trm_def_head_p(string_downcase(head(d).to_string()))))) {
            xa_tr_base_name(string_downcase((nth(1, d)).to_string()))
        } else {
            None
        };
        xa_trmp_iface_methods(tail(ds), tlow, comp, pimpl, if nm.is_none() {
            acc
        } else {
            cons(
                vec![
                    nm,
                    if al_truthy(&(pimpl)) {
                        xa_tr_bimpl_name(tlow, comp, nm)
                    } else {
                        xa_tr_impl_name_c(tlow, comp, nm)
                    }
                ],
                acc
            )
        })
    }
}

/// `("<assoc>" <type>)` pairs of an impl's associated type bindings.
pub fn xa_trmp_iface_binds(es: Val, acc: Val) -> Val {
    if es.is_none() {
        reverse(acc)
    } else if (al_truthy(&(xa_proper_list_p(head(es)))) &&
        (xa_list_len(head(es)) == 3) &&
        symbolp(nth(1, head(es)))) {
        xa_trmp_iface_binds(tail(es), cons(vec![string_downcase((nth(1, head(es))).to_string()), nth(2, head(es))], acc))
    } else {
        xa_trmp_iface_binds(tail(es), acc)
    }
}

/// Metadata record of one impl form: meta2 when it qualifies, else the Wave-T11 record.
pub fn xa_trmp_impl_meta_any(f: Val, hdr: Val, ctx: Val) -> Val {
    if al_truthy(&(xa_trmp_meta2_impl_p(f, ctx))) {
        xa_trmp_meta2_impl(f, ctx)
    } else {
        xa_tr_impl_any_meta(f, hdr)
    }
}

/// Metadata record of one trait the unit declares: meta2 for a Wave-T15 trait, else the Wave-T11 record.
pub fn xa_trmp_trait_meta_any(tlow: Val, ctx: Val) -> Val {
    let trec = xa_trmp_trec(tlow, ctx);
    if (al_truthy(&(trec)) && al_truthy(&(xa_trmp_mp_trec_p(trec)))) {
        xa_trmp_meta2_trait(tlow, trec)
    } else {
        xa_tr_trait_meta(tlow, ctx)
    }
}

/// Tests whether a metadata list carries a meta2 record.
pub fn xa_trmp_has_meta2_p(ms: Val) -> Val {
    if pairp(ms).is_none() {
        None
    } else if (pairp(head(ms)) &&
        symbolp(head(head(ms))) &&
        al_truthy(&(xa_str_in(string_downcase(head(head(ms)).to_string()), "__xa_trait_meta2", "__xa_impl_meta2")))) {
        true
    } else {
        xa_trmp_has_meta2_p(tail(ms))
    }
}

/// Rebuilds a Wave-T15 trait record (and its member names) from a sibling unit's `__xa_trait_meta2` record. The
/// defaulted-method list rides in slot 7: those bodies are unit-local, so an impl here must define each of them.
pub fn xa_trmp_seed_trait2(f: Val, ctx: Val) -> Val {
    let tlow = nth(1, f);
    let tps = nth(3, f);
    let recs = xa_trmp_seed_methods2(nth(4, f), tps, None);
    let smaps = nth(5, f);
    let assocs = xa_trmp_seed_assocs(nth(6, f), None);
    let rec = xa_tref_trec_with_eff(
        vec![
            nth(2, f),
            head(tps),
            recs,
            xa_trmp_ident_names(smaps, xa_list_len(tps), None),
            tps,
            smaps,
            assocs,
            nth(7, f)
        ],
        (if pairp(xa_nth_safe(8, f)) { tail(nth(8, f)) } else { None })
    );
    xa_trat_add_names(
        assocs,
        tlow,
        xa_tr_add_methods(recs, tlow, xa_avl_put(concat("t:", tlow), rec, ctx))
    )
}

/// Method records of a seeded meta2 trait.
pub fn xa_trmp_seed_methods2(ms: Val, tps: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        let m = head(ms);
        let ps = xa_tr_seed_params(nth(1, m), None);
        xa_trmp_seed_methods2(tail(ms), tps, cons(
            vec![
                string_downcase(nth(0, m)),
                nth(0, m),
                ps,
                nth(2, m),
                nth(3, m),
                xa_tr_disp_idx(ps, head(tps), 0),
                xa_nth_safe(4, m),
                None,
                None
            ],
            acc
        ))
    }
}

/// Associated type declarations of a seeded meta2 trait.
pub fn xa_trmp_seed_assocs(as_: Val, acc: Val) -> Val {
    if as_.is_none() {
        reverse(acc)
    } else {
        xa_trmp_seed_assocs(tail(as_), cons(vec![head(head(as_)), head(head(as_)), nth(1, head(as_))], acc))
    }
}

/// Internal pattern of one published pattern.
pub fn xa_trmp_unpub_pat(p: Val) -> Val {
    if stringp(p) {
        vec![sym("c"), string_to_symbol(p)]
    } else if pairp(p) {
        cons(sym("k"), xa_tr_lows(p, None))
    } else {
        vec![sym("v"), string_downcase(p.to_string())]
    }
}

/// Internal patterns of a published pattern list.
pub fn xa_trmp_unpub_pats(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_trmp_unpub_pats(tail(ps), cons(xa_trmp_unpub_pat(head(ps)), acc))
    }
}

/// Target type expression one published pattern stands for (display and component computation).
pub fn xa_trmp_pat_type(p: Val) -> Val {
    if stringp(p) {
        string_to_symbol(p)
    } else if pairp(p) {
        p
    } else {
        p
    }
}

/// Display tuple of published patterns.
pub fn xa_trmp_pat_types(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_trmp_pat_types(tail(ps), cons(xa_trmp_pat_type(head(ps)), acc))
    }
}

/// Registers a sibling unit's `__xa_impl_meta2` record: a concrete tuple dispatches like a local impl (its
/// helpers named by the shared contract), a parameterized one is recorded for coherence and rejected at
/// instantiation, since its templates are not published; both join the local overlap check.
pub fn xa_trmp_seed_impl2(f: Val, ctx: Val) -> Val {
    let tlow = nth(1, f);
    let trec = xa_trmp_trec(tlow, ctx);
    let pats = xa_trmp_unpub_pats(nth(2, f), None);
    let tys = xa_trmp_pat_types(nth(2, f), None);
    let tydisp = (if tail(tys).is_none() { xa_tr_ty_show(head(tys)) } else { xa_trmp_tuple_show(tys) });
    let binds = xa_trmp_seed_binds(nth(5, f), None);
    let ctx1 = xa_tref_seed_impl(f, tlow, trec, pats, tys, xa_trmp_note_ip(tlow, pats, tydisp, ctx));
    if trec.is_none() {
        ctx1
    } else if pairp(nth(4, f)) {
        xa_trmp_reg_pimpl(vec![tlow, nth(0, trec), pats, tys, tydisp, xa_trmp_seed_ivars(nth(4, f), None), binds, None], ctx1)
    } else {
        let ident = xa_trmp_tuple_ident(tys);
        xa_avl_put(
            concat("ab:", xa_tr_k2(tlow, ident)),
            binds,
            xa_tr_reg_impl_methods(
                nth(2, trec),
                tlow,
                ident,
                xa_trmp_tuple_comp(tys, None),
                xa_avl_put(concat("i:", xa_tr_k2(tlow, ident)), tydisp, ctx1)
            )
        )
    }
}

/// Lowercase supertrait names of one `:super` spec: a bare name, an applied `(Eq a)` header, or a list of applied
/// headers `((Convert a b) (Convert b a))`, prepended to `acc` (interface triggers).
pub fn xa_trmp_super_spec_names(sp: Val, acc: Val) -> Val {
    if (symbolp(sp) && (!sp.is_none())) {
        cons(string_downcase(sp.to_string()), acc)
    } else if (pairp(sp) && symbolp(head(sp)) && (!head(sp).is_none())) {
        cons(string_downcase(head(sp).to_string()), acc)
    } else if (pairp(sp) && pairp(head(sp))) {
        xa_trmp_super_spec_list(sp, acc)
    } else {
        acc
    }
}

/// Names of each applied header of a supertrait list.
pub fn xa_trmp_super_spec_list(es: Val, acc: Val) -> Val {
    if pairp(es).is_none() {
        acc
    } else if (pairp(head(es)) && symbolp(head(head(es))) && (!head(head(es)).is_none())) {
        xa_trmp_super_spec_list(tail(es), cons(string_downcase(head(head(es)).to_string()), acc))
    } else {
        xa_trmp_super_spec_list(tail(es), acc)
    }
}

/// An old-shape `__xa_impl_meta` record of a sibling (published before the sibling saw the trait's record) for a
/// Wave-T15 trait still joins that trait's overlap and supertrait target list.
pub fn xa_trmp_seed_note_old(f: Val, trec: Val, ctx: Val) -> Val {
    if al_truthy(&(xa_trmp_mp_trec_p(trec))) {
        xa_trmp_note_ip(nth(1, f), vec![vec![sym("c"), string_to_symbol(nth(2, f))]], nth(2, f), ctx)
    } else {
        ctx
    }
}

/// `((var trait-disp ...) ...)` declarations of a seeded parameterized impl.
pub fn xa_trmp_seed_ivars(es: Val, acc: Val) -> Val {
    if es.is_none() {
        reverse(acc)
    } else {
        xa_trmp_seed_ivars(tail(es), cons(cons(head(head(es)), tail(head(es))), acc))
    }
}

/// `((assoc . type) ...)` bindings of a seeded impl.
pub fn xa_trmp_seed_binds(es: Val, acc: Val) -> Val {
    if es.is_none() {
        reverse(acc)
    } else {
        xa_trmp_seed_binds(tail(es), cons(cons(head(head(es)), nth(1, head(es))), acc))
    }
}

/// Fails when a call would instantiate a parameterized impl seeded from a sibling unit that published no template
/// (`__xa_pimpl_meta`) for it, with the sibling's refusal reason when it recorded one.
pub fn xa_trmp_chk_not_seeded(rec: Val, tdisp: Val, tlow: Val, ctx: Val) -> Val {
    if (nth(4, rec)).is_none() {
        let why = xa_trxu_pimpl_refusal(tlow, xa_trmp_patterns_comp(nth(0, rec), None), ctx);
        if al_truthy(&(why)) {
            xa_trxu_refused(tdisp, nth(2, rec), why)
        } else {
            panic!("{}", concat("Type error: ", concat(tdisp, concat(" ", concat(nth(2, rec), " from a sibling unit is a template; instantiating it here needs template transport")))));
        }
    } else {
        true
    }
}

/// Cross-unit default rule: an impl of a seeded trait defines every defaulted method itself unless the trait's unit
/// published the default (`__xa_tdef_meta`, inherited through `xa-trxu-inherit-x`).
pub fn xa_trmp_chk_seeded_defaults(dl: Val, seen: Val, tdisp: Val, tlow: Val, ctx: Val) -> Val {
    if pairp(dl).is_none() {
        true
    } else if (al_truthy(&(xa_sb_has_p(head(dl), seen))) ||
        al_truthy(&(xa_trxu_tdef_known_p(tlow, head(dl), ctx))) ||
        al_truthy(&(xa_sb_has_p(concat("tdn:", xa_tr_k2(tlow, xa_tr_base_name(head(dl)))), ctx)))) {
        xa_trmp_chk_seeded_defaults(tail(dl), seen, tdisp, tlow, ctx)
    } else {
        panic!("{}", concat("Impl error: default method ", concat(head(dl), concat(" of trait ", concat(tdisp, " is defined in another unit; define it in this impl")))));
    }
}

