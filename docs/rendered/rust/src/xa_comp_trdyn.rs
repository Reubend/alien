// [Alien pure view (rust) | 177 fns, 0 structs | 0 effectful]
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

/// Tests whether a lowercase name is one of the two Wave-T18 dyn names a definition, macro or type may not take.
pub fn xa_trdyn_reserved_name_p(nm: Val) -> Val {
    xa_str_in(nm, "dyn", "pack-dyn")
}

/// Tests whether a datum is a list headed by the symbol named `nm` (case-insensitive).
pub fn xa_trdyn_head_p(x: Val, nm: Val) -> Val {
    (
        pairp(x) &&
        (symbolp(head(x)) && ((!head(x).is_none()) && (string_downcase(head(x).to_string()) == nm)))
    )
}

/// Tests whether a lowercase struct or type name is a dyn nominal (`" dyn:..."`).
pub fn xa_trdyn_name_p(nm: Val) -> Val {
    (
        stringp(nm) &&
        (
            (nm.len() > 5) &&
            ((&nm[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == " dyn:")
        )
    )
}

/// Name of the dyn nominal a raw type denotes (`| dyn:t|`, `(| dyn:t| E ...)` or the `(struct | dyn:t|)` reference
/// alias expansion writes for `(type A (dyn T))`), or nil.
pub fn xa_trdyn_ty_name(ty: Val) -> Val {
    let u = xa_trdyn_unref(ty);
    let h = (if symbolp(u) { u } else { (if (pairp(u) && symbolp(head(u))) { head(u) } else { None }) });
    if (al_truthy(&(h)) && al_truthy(&(xa_trdyn_name_p(string_downcase(h.to_string()))))) {
        string_downcase(h.to_string())
    } else {
        None
    }
}

/// Strips the `(struct X)` reference alias expansion wraps around a dyn nominal `X`, so an alias of a dyn type
/// dispatches, packs and stays opaque exactly as the spelled `(dyn T)`; any other type is returned unchanged.
pub fn xa_trdyn_unref(ty: Val) -> Val {
    if (al_truthy(&(xa_tr_struct_ref_p(ty))) &&
        al_truthy(&(xa_trdyn_name_p(string_downcase((nth(1, ty)).to_string()))))) {
        nth(1, ty)
    } else {
        ty
    }
}

/// Trait of a dyn nominal name (`xa-trdyn-nom-name` inverted): after `" dyn:"`, a `|<len>:` prefix gives the trait's
/// byte length; otherwise the trait runs up to an optional `|(...)` binding suffix (a plain trait name holds no `|(`,
/// and a binding list always starts with `(`).
pub fn xa_trdyn_name_trait(nm: Val) -> Val {
    if ((nm.len() > 6) && (al_at(nm, 5) == 124)) {
        let c = string_find(nm, ":", 6);
        let n = (if (c > 6) { xa_tr_k_num(nm, 6, c, 0) } else { -1 });
        let e = (c + (1 + n));
        if ((n < 0) || (e > nm.len())) {
            (&nm[5..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            (&nm[(c + 1)..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    } else {
        let bar = string_find(nm, "|(", 5);
        if (bar < 0) {
            (&nm[5..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            (&nm[5..bar] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }
}

/// Parses a dyn spec `T` or `(T E ... (= (A) Ty) ...)` into `(tlow effect-args bindings)`.
pub fn xa_trdyn_spec_parse(spec: Val) -> Val {
    if (symbolp(spec) && (!spec.is_none())) {
        vec![string_downcase(spec.to_string()), None, None]
    } else if (pairp(spec) &&
        al_truthy(&(xa_proper_list_p(spec))) &&
        symbolp(head(spec)) &&
        (!head(spec).is_none())) {
        xa_trdyn_spec_args(tail(spec), string_downcase(head(spec).to_string()), None, None)
    } else {
        panic!("{}", concat("Type error: malformed dyn type ", format_sexp(spec)));
    }
}

/// `xa-trdyn-spec-parse` with every binding's type expanded through the unit's type aliases, so a binding names
/// one nominal however the alias is spelled.
pub fn xa_trdyn_spec_parse_x(spec: Val, ctx: Val) -> Val {
    let p = xa_trdyn_spec_parse(spec);
    let _b = xa_trdyn_chk_no_borrow(vec![nth(2, p)]);
    vec![nth(0, p), nth(1, p), xa_trdyn_exp_binds(nth(2, p), ctx, None)]
}

/// Fails on a read-only borrow type anywhere inside a dyn spec's bindings (Wave-T18C allows `&` only at the top
/// level of a `def` parameter; a binding would otherwise erase it into the nominal's name).
pub fn xa_trdyn_chk_no_borrow(stk: Val) -> Val {
    if stk.is_none() {
        true
    } else if al_truthy(&(xa_bor_type_p(head(stk)))) {
        panic!("{}", xa_bor_pos_msg());
    } else if pairp(head(stk)) {
        xa_trdyn_chk_no_borrow(xa_trdyn_push_elems(head(stk), tail(stk)))
    } else {
        xa_trdyn_chk_no_borrow(tail(stk))
    }
}

/// Alias-expanded `(name . type)` bindings.
pub fn xa_trdyn_exp_binds(bs: Val, ctx: Val, acc: Val) -> Val {
    if bs.is_none() {
        reverse(acc)
    } else {
        xa_trdyn_exp_binds(tail(bs), ctx, cons(cons(head(head(bs)), xa_tr_exp_ty(tail(head(bs)), None, ctx)), acc))
    }
}

/// Argument walk of `xa-trdyn-spec-parse`: `(= (A) Ty)` entries are bindings, everything else an effect argument.
pub fn xa_trdyn_spec_args(xs: Val, tlow: Val, effs: Val, binds: Val) -> Val {
    if xs.is_none() {
        vec![tlow, reverse(effs), reverse(binds)]
    } else if al_truthy(&(xa_trmp_eq_con_p(head(xs)))) {
        let c = head(xs);
        if (al_truthy(&(xa_proper_list_p(c))) &&
            (xa_list_len(c) == 3) &&
            pairp(nth(1, c)) &&
            (tail(nth(1, c))).is_none() &&
            symbolp(head(nth(1, c))) &&
            (!((head(nth(1, c))).is_none()))) {
            let anm = string_downcase((head(nth(1, c))).to_string());
            if al_truthy(&(xa_trdyn_bind_of(xa_tr_base_name(anm), binds))) {
                panic!("{}", concat("Type error: duplicate associated type binding ", concat(anm, concat(" in (dyn ", concat(tlow, ")")))));
            } else {
                xa_trdyn_spec_args(tail(xs), tlow, effs, cons(cons(anm, nth(2, c)), binds))
            }
        } else {
            panic!("{}", concat("Type error: malformed associated type binding ", concat(format_sexp(c), " in a dyn type")));
        }
    } else if al_truthy(&(xa_tref_effarg_p(head(xs)))) {
        xa_trdyn_spec_args(tail(xs), tlow, cons(head(xs), effs), binds)
    } else {
        panic!("{}", concat("Type error: invalid argument ", concat(format_sexp(head(xs)), concat(" of (dyn ", concat(tlow, ")")))));
    }
}

/// Tests whether a raw effect argument names `!dyn`.
pub fn xa_trdyn_has_dyn_p(x: Val) -> Val {
    xa_str_in_list_p("!dyn", xa_tref_norm(x, None))
}

/// Normal-form effect sets of a spec's effect arguments, padded with pure sets to the trait's arity.
pub fn xa_trdyn_spec_sets(effs: Val, n: Val, tdisp: Val, acc: Val) -> Val {
    if effs.is_none() {
        xa_tref_pad(reverse(acc), n, None)
    } else if al_truthy(&(xa_trdyn_has_dyn_p(head(effs)))) {
        panic!("{}", concat("Type error: !dyn is not an effect argument of (dyn ", concat(tdisp, ")")));
    } else {
        xa_trdyn_spec_sets(tail(effs), n, tdisp, cons(xa_tref_norm(head(effs), None), acc))
    }
}

/// Canonical text of a binding list, sorted by associated type name (the struct-name suffix).
pub fn xa_trdyn_binds_key(binds: Val) -> Val {
    if binds.is_none() {
        ""
    } else {
        concat("|", string_downcase(format_sexp(xa_trdyn_sort_binds(binds, None))))
    }
}

/// Sorts `(name . type)` bindings by name.
pub fn xa_trdyn_sort_binds(bs: Val, acc: Val) -> Val {
    if bs.is_none() {
        acc
    } else {
        xa_trdyn_sort_binds(tail(bs), xa_trdyn_ins_bind(head(bs), acc, None))
    }
}

/// Inserts one binding into a name-sorted list.
pub fn xa_trdyn_ins_bind(b: Val, xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_tr_rev_onto(acc, vec![b])
    } else if al_truthy(&(xa_tref_str_lt(head(b), head(head(xs))))) {
        xa_tr_rev_onto(acc, cons(b, xs))
    } else {
        xa_trdyn_ins_bind(b, tail(xs), cons(head(xs), acc))
    }
}

/// Nominal struct name of a parsed spec, injective in (trait, bindings): `" dyn:<trait><bindings-key>"` for a plain
/// trait name, else `" dyn:|<len>:<trait><bindings-key>"`. A trait name may hold any bytes, so without the length
/// prefix trait `|tt\|(("a" . i64))|` spelled the nominal of `(dyn (TT (= (A) i64)))` and one dyn type packed or
/// dispatched as the other. The two forms never overlap: only the prefixed one has a `|` right after `" dyn:"`.
pub fn xa_trdyn_nom_name(tlow: Val, binds: Val) -> Val {
    if al_truthy(&(xa_trdyn_plain_trait_p(tlow))) {
        concat(" dyn:", concat(tlow, xa_trdyn_binds_key(binds)))
    } else {
        concat(" dyn:|", concat(xa_tr_klen(tlow), xa_trdyn_binds_key(binds)))
    }
}

/// Tests whether a trait name keeps the readable nominal spelling `xa-trdyn-name-trait` splits back at the first
/// `|(`: non-empty, not `|`-led and holding no `|(` (`a|b` qualifies, `a|(b` does not).
pub fn xa_trdyn_plain_trait_p(tlow: Val) -> Val {
    ((tlow.len() > 0) && ((!(al_at(tlow, 0) == 124)) && (string_find(tlow, "|(", 0) < 0)))
}

/// The nominal type of a struct name at effect arguments (rendered sets, or bare variable symbols).
pub fn xa_trdyn_nom_type(nm: Val, args: Val) -> Val {
    if args.is_none() {
        string_to_symbol(nm)
    } else {
        cons(string_to_symbol(nm), args)
    }
}

/// Rendered clauses of a list of normal-form sets.
pub fn xa_trdyn_render_all(sets: Val, acc: Val) -> Val {
    if sets.is_none() {
        reverse(acc)
    } else {
        xa_trdyn_render_all(tail(sets), cons(xa_tref_render(head(sets)), acc))
    }
}

/// Methods of a trait and its supertraits in depth-first pre-order with first-visit de-duplication, as
/// `((tlow . method-record) ...)`: the canonical vtable slot order every unit agrees on.
pub fn xa_trdyn_slot_order(tlow: Val, ctx: Val) -> Val {
    xa_trdyn_order_loop(vec![tlow], ctx, None, None, 0)
}

/// Explicit-stack walk of `xa-trdyn-slot-order` (supertraits pushed in reverse so the first is visited next).
pub fn xa_trdyn_order_loop(stk: Val, ctx: Val, seen: Val, acc: Val, n: Val) -> Val {
    if (stk.is_none() || (n > xa_tr_super_cap())) {
        reverse(acc)
    } else if al_truthy(&(xa_sb_has_p(head(stk), seen))) {
        xa_trdyn_order_loop(tail(stk), ctx, seen, acc, (n + 1))
    } else {
        let trec = xa_trmp_trec(head(stk), ctx);
        xa_trdyn_order_loop(xa_append_fast(reverse(xa_trmp_smap_names(xa_trmp_trec_smaps(trec), None)), tail(stk)), ctx, xa_avl_put(head(stk), true, seen), xa_trdyn_push_ms(head(stk), (if trec.is_none() { None } else { nth(2, trec) }), acc), (n + 1))
    }
}

/// Pushes `(tlow . rec)` for each method record onto a reversed list.
pub fn xa_trdyn_push_ms(tlow: Val, recs: Val, acc: Val) -> Val {
    if recs.is_none() {
        acc
    } else {
        xa_trdyn_push_ms(tlow, tail(recs), cons(cons(tlow, head(recs)), acc))
    }
}

/// Fails with the object-safety diagnostic of Section 4.2.
pub fn xa_trdyn_unsafe(tdisp: Val, why: Val) -> Val {
    panic!("{}", concat("Trait error: trait ", concat(tdisp, concat(" is not object safe: ", why))));
}

/// Tests whether a type mentions the symbol named `tp` at any depth.
pub fn xa_trdyn_mentions_p(stk: Val, tp: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)) {
        xa_trdyn_mentions_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), tp)
    } else if (symbolp(head(stk)) && (!head(stk).is_none()) && (string_downcase(head(stk).to_string()) == tp)) {
        true
    } else {
        xa_trdyn_mentions_p(tail(stk), tp)
    }
}

/// Tests whether a type mentions a dyn nominal (`| dyn:t|`) at any depth.
pub fn xa_trdyn_has_nom_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)) {
        xa_trdyn_has_nom_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        al_truthy(&(xa_trdyn_name_p(string_downcase(head(stk).to_string()))))) {
        true
    } else {
        xa_trdyn_has_nom_p(tail(stk))
    }
}

/// Rules O1 to O4 for one trait (supertraits included): one type parameter, every method dispatching on Self in
/// its first parameter, Self nowhere else once bound associated types are substituted, object-safe supertraits.
pub fn xa_trdyn_chk_safe(tlow: Val, binds: Val, ctx: Val, d: Val) -> Val {
    let trec = xa_trmp_trec(tlow, ctx);
    let tdisp = xa_tr_trait_disp(tlow, ctx);
    let _k = if trec.is_none() {
        panic!("{}", concat("Type error: unknown trait ", concat(tlow, " in a dyn type")))
    } else {
        true
    };
    let tps = xa_trmp_trec_tps(trec);
    let _o1 = if (xa_list_len(tps) == 1) {
        true
    } else {
        xa_trdyn_unsafe(tdisp, concat("it has ", concat(xa_list_len(tps).to_string(), " type parameters (dyn needs exactly one)")))
    };
    let _ms = xa_trdyn_chk_methods(nth(2, trec), head(tps), binds, tlow, tdisp, ctx);
    xa_trdyn_chk_supers(tail(xa_trmp_super_names_close(vec![tlow], ctx)), tdisp, binds, ctx, d)
}

/// O4: every supertrait, transitively, is object safe (and takes no effect parameters of its own this wave).
pub fn xa_trdyn_chk_supers(ss: Val, tdisp: Val, binds: Val, ctx: Val, d: Val) -> Val {
    if ss.is_none() {
        true
    } else if ((d > xa_tr_super_cap()) || pairp(xa_tref_trec_eps(xa_trmp_trec(head(ss), ctx)))) {
        xa_trdyn_unsafe(tdisp, concat("supertrait ", concat(xa_tr_trait_disp(head(ss), ctx), " is not object safe")))
    } else {
        let ok = xa_trdyn_safe_try(head(ss), binds, ctx, (d + 1));
        if al_truthy(&(ok)) {
            xa_trdyn_chk_supers(tail(ss), tdisp, binds, ctx, d)
        } else {
            xa_trdyn_unsafe(tdisp, concat("supertrait ", concat(xa_tr_trait_disp(head(ss), ctx), " is not object safe")))
        }
    }
}

/// Object safety of a supertrait as a boolean: one type parameter and every method passing O2 and O3.
pub fn xa_trdyn_safe_try(tlow: Val, binds: Val, ctx: Val, d: Val) -> Val {
    let trec = xa_trmp_trec(tlow, ctx);
    let tps = xa_trmp_trec_tps(trec);
    if al_truthy(&(trec)) {
        if (xa_list_len(tps) == 1) {
            xa_trdyn_methods_ok_p(nth(2, trec), head(tps), binds, tlow, ctx)
        } else {
            None
        }
    } else {
        None
    }
}

/// Boolean form of the O2 / O3 method checks.
pub fn xa_trdyn_methods_ok_p(recs: Val, tp: Val, binds: Val, tlow: Val, ctx: Val) -> Val {
    if recs.is_none() {
        true
    } else if (xa_trdyn_method_why(head(recs), tp, binds, tlow, ctx)).is_none() {
        xa_trdyn_methods_ok_p(tail(recs), tp, binds, tlow, ctx)
    } else {
        None
    }
}

/// O2 / O3 with the Section 4.2 reason for each method of a trait.
pub fn xa_trdyn_chk_methods(recs: Val, tp: Val, binds: Val, tlow: Val, tdisp: Val, ctx: Val) -> Val {
    if recs.is_none() {
        true
    } else {
        let why = xa_trdyn_method_why(head(recs), tp, binds, tlow, ctx);
        if why.is_none() {
            xa_trdyn_chk_methods(tail(recs), tp, binds, tlow, tdisp, ctx)
        } else {
            xa_trdyn_unsafe(tdisp, why)
        }
    }
}

/// Reason one method breaks O2 or O3, or nil.
pub fn xa_trdyn_method_why(r: Val, tp: Val, binds: Val, tlow: Val, ctx: Val) -> Val {
    let ps = nth(2, r);
    let p0 = (if pairp(ps) { tail(head(ps)) } else { None });
    if (pairp(ps) && (symbolp(p0) && ((!p0.is_none()) && (string_downcase(p0.to_string()) == tp)))).is_none() {
        concat("method ", concat(nth(1, r), " does not take Self as its first parameter"))
    } else if al_truthy(&(xa_trdyn_mentions_p(vec![
        xa_trdyn_bind_tys(xa_tref_ptys(tail(ps), None), binds, tp, None),
        xa_trdyn_bind_ty(nth(3, r), binds, tp)
    ], tp))) {
        concat("method ", concat(nth(1, r), " mentions Self outside its receiver"))
    } else {
        None
    }
}

/// Substitutes bound associated type projections `(A self)` in one type (unbound ones are left for the check).
pub fn xa_trdyn_bind_ty(ty: Val, binds: Val, tp: Val) -> Val {
    if binds.is_none() {
        ty
    } else if (pairp(ty) &&
        symbolp(head(ty)) &&
        (!head(ty).is_none()) &&
        pairp(tail(ty)) &&
        tail(tail(ty)).is_none() &&
        symbolp(nth(1, ty)) &&
        (string_downcase((nth(1, ty)).to_string()) == tp) &&
        al_truthy(&(xa_trdyn_bind_of(xa_tr_base_name(string_downcase(head(ty).to_string())), binds)))) {
        tail(xa_trdyn_bind_of(xa_tr_base_name(string_downcase(head(ty).to_string())), binds))
    } else if pairp(ty) {
        cons(xa_trdyn_bind_ty1(head(ty), binds, tp), xa_trdyn_bind_ty1(tail(ty), binds, tp))
    } else {
        ty
    }
}

/// Indirection keeping `xa-trdyn-bind-ty` free of non-tail direct self-recursion.
pub fn xa_trdyn_bind_ty1(ty: Val, binds: Val, tp: Val) -> Val {
    xa_trdyn_bind_ty(ty, binds, tp)
}

/// Substitutes bindings in each type of a list.
pub fn xa_trdyn_bind_tys(tys: Val, binds: Val, tp: Val, acc: Val) -> Val {
    if tys.is_none() {
        reverse(acc)
    } else {
        xa_trdyn_bind_tys(tail(tys), binds, tp, cons(xa_trdyn_bind_ty(head(tys), binds, tp), acc))
    }
}

/// The binding of one associated type name, or nil.
pub fn xa_trdyn_bind_of(nm: Val, binds: Val) -> Val {
    if binds.is_none() {
        None
    } else if (xa_tr_base_name(head(head(binds))) == nm) {
        head(binds)
    } else {
        xa_trdyn_bind_of(nm, tail(binds))
    }
}

/// First associated type projection over Self that a slot-order method uses and the spec leaves unbound, as
/// `(assoc . method)`, or nil.
pub fn xa_trdyn_unbound_assoc(order: Val, binds: Val, ctx: Val) -> Val {
    if order.is_none() {
        None
    } else {
        let tlow = head(head(order));
        let r = tail(head(order));
        let tp = head(xa_trmp_trec_tps(xa_trmp_trec(tlow, ctx)));
        let hit = xa_trdyn_proj_in(vec![xa_tref_ptys(nth(2, r), None), nth(3, r)], tp, xa_trmp_trec_assocs(xa_trmp_trec(tlow, ctx)), binds);
        if al_truthy(&(hit)) {
            cons(hit, nth(1, r))
        } else {
            xa_trdyn_unbound_assoc(tail(order), binds, ctx)
        }
    }
}

/// First projection `(A self)` in a type list naming a declared associated type with no binding, or nil.
pub fn xa_trdyn_proj_in(stk: Val, tp: Val, assocs: Val, binds: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)).is_none() {
        xa_trdyn_proj_in(tail(stk), tp, assocs, binds)
    } else if al_truthy(&({
        let ty = head(stk);
        if symbolp(head(ty)) {
            if (!head(ty).is_none()) {
                if pairp(tail(ty)) {
                    if tail(tail(ty)).is_none() {
                        if symbolp(nth(1, ty)) {
                            if (string_downcase((nth(1, ty)).to_string()) == tp) {
                                if al_truthy(&(xa_trdyn_assoc_declared_p(xa_tr_base_name(string_downcase(head(ty).to_string())), assocs))) {
                                    (xa_trdyn_bind_of(xa_tr_base_name(string_downcase(head(ty).to_string())), binds)).is_none()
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
    })) {
        head(head(stk)).to_string()
    } else {
        xa_trdyn_proj_in(xa_trdyn_push_elems(head(stk), tail(stk)), tp, assocs, binds)
    }
}

/// Tests whether an associated type name is declared by a trait record's assoc list.
pub fn xa_trdyn_assoc_declared_p(nm: Val, assocs: Val) -> Val {
    if assocs.is_none() {
        None
    } else if (xa_tr_base_name(head(head(assocs))) == nm) {
        true
    } else {
        xa_trdyn_assoc_declared_p(nm, tail(assocs))
    }
}

/// Tags every element of `xs` with walk mode `mode` onto stack `acc` (preserving order via reverse).
pub fn xa_trdyn_tag_mode(xs: Val, mode: Val, acc: Val) -> Val {
    if pairp(xs) {
        xa_trdyn_tag_mode(tail(xs), mode, cons(cons(head(xs), mode), acc))
    } else if xs.is_none() {
        reverse(acc)
    } else {
        reverse(cons(cons(xs, mode), acc))
    }
}

/// Prepends `(el . mode)` for every element of proper list `xs` (or car/cdr for dotted pair) onto `rem`.
pub fn xa_trdyn_push_mode(xs: Val, mode: Val, rem: Val) -> Val {
    if al_truthy(&(xa_proper_list_p(xs))) {
        xa_append_fast(xa_trdyn_tag_mode(xs, mode, None), rem)
    } else {
        cons(cons(head(xs), mode), cons(cons(tail(xs), mode), rem))
    }
}

/// Pushes typed parameter entries `((x T [pred...]) x ...)` onto the collect worklist (`T` as `'ty`, preds as `'expr`).
pub fn xa_trdyn_col_params(ps: Val, rem: Val) -> Val {
    if (!pairp(ps)) {
        rem
    } else {
        let p = head(ps);
        let r1 = if (pairp(p) && pairp(tail(p))) {
            cons(cons(nth(1, p), sym("ty")), xa_trdyn_push_mode(tail(tail(p)), sym("expr"), rem))
        } else {
            rem
        };
        xa_trdyn_col_params(tail(ps), r1)
    }
}

/// Pushes `let`/`let*`/`par-let` bindings onto the collect worklist (plain `(v rhs)` walks only `rhs` as `'expr`,
/// typed `((v T [pred...]) rhs)` walks `T` as `'ty` and preds/`rhs` as `'expr`).
pub fn xa_trdyn_col_bnds(bs: Val, rem: Val) -> Val {
    if (!pairp(bs)) {
        rem
    } else {
        let b = head(bs);
        let r1 = (if (pairp(b) && pairp(tail(b)) && tail(tail(b)).is_none()) { {
            let r0 = cons(cons(nth(1, b), sym("expr")), rem);
            if (pairp(head(b)) && pairp(tail(head(b)))) {
                cons(cons(nth(1, head(b)), sym("ty")), xa_trdyn_push_mode(tail(tail(head(b))), sym("expr"), r0))
            } else {
                r0
            }
        } } else { cons(cons(b, sym("expr")), rem) });
        xa_trdyn_col_bnds(tail(bs), r1)
    }
}

/// Pushes `if-some`/`when-some` binding spec (single `(v e)` / `((v T) e)` or list of bindings) onto `rem`.
pub fn xa_trdyn_col_some(spec: Val, rem: Val) -> Val {
    if (!pairp(spec)) {
        rem
    } else if symbolp(head(spec)) {
        xa_trdyn_col_bnds(vec![spec], rem)
    } else if (pairp(head(spec)) &&
        pairp(tail(spec)) &&
        tail(tail(spec)).is_none() &&
        symbolp(head(head(spec))) &&
        pairp(tail(head(spec))) &&
        tail(tail(head(spec))).is_none() &&
        (!(pairp(nth(1, spec)) && pairp(tail(nth(1, spec))) && (tail(tail(nth(1, spec)))).is_none()))) {
        xa_trdyn_col_bnds(vec![spec], rem)
    } else {
        xa_trdyn_col_bnds(spec, rem)
    }
}

/// Pushes `[-> ret] body...` tail of `def`/`lambda` onto `rem` (`ret` as `'ty`, rest as `'expr`).
pub fn xa_trdyn_col_sig_tail(xs: Val, rem: Val) -> Val {
    if (pairp(xs) &&
        symbolp(head(xs)) &&
        (!head(xs).is_none()) &&
        (head(xs).to_string() == "->") &&
        pairp(tail(xs))) {
        cons(cons(nth(1, xs), sym("ty")), xa_trdyn_push_mode(tail(tail(xs)), sym("expr"), rem))
    } else {
        xa_trdyn_push_mode(xs, sym("expr"), rem)
    }
}

/// Indirection keeping `xa-trdyn-col-sfields` free of non-tail direct self-recursion on wrapped field lists.
pub fn xa_trdyn_col_sfields1(fs: Val, rem: Val) -> Val {
    xa_trdyn_col_sfields(fs, rem)
}

/// Pushes `struct`/`defstruct` or `data`-variant field specs onto `rem` (`T` as `'ty`, preds as `'expr`).
pub fn xa_trdyn_col_sfields(fs: Val, rem: Val) -> Val {
    if (!pairp(fs)) {
        rem
    } else {
        let f = head(fs);
        let r1 = (if (!pairp(f)) { rem } else { (if pairp(head(f)) { xa_trdyn_col_sfields1(f, rem) } else { (if pairp(tail(f)) { cons(cons(nth(1, f), sym("ty")), xa_trdyn_push_mode(tail(tail(f)), sym("expr"), rem)) } else { rem }) }) });
        xa_trdyn_col_sfields(tail(fs), r1)
    }
}

/// Pushes `data` variant specs `(V field...)` onto `rem`.
pub fn xa_trdyn_col_dvars(vs: Val, rem: Val) -> Val {
    if (!pairp(vs)) {
        rem
    } else {
        let v = head(vs);
        xa_trdyn_col_dvars(tail(vs), (if pairp(v) { xa_trdyn_col_sfields(tail(v), rem) } else { rem }))
    }
}

/// Pushes `case` clause bodies onto `rem`, skipping every clause's literal datum key head.
pub fn xa_trdyn_col_case_cls(cls: Val, rem: Val) -> Val {
    if (!pairp(cls)) {
        rem
    } else {
        let cl = head(cls);
        xa_trdyn_col_case_cls(tail(cls), (if pairp(cl) { xa_trdyn_push_mode(tail(cl), sym("expr"), rem) } else { rem }))
    }
}

/// Pushes `match` (`recv-p` nil) or `recv-match` (`recv-p` t) clauses onto `rem`.
pub fn xa_trdyn_col_mcls(cls: Val, recv_p: Val, rem: Val) -> Val {
    if (!pairp(cls)) {
        rem
    } else {
        let cl = head(cls);
        let r1 = if pairp(cl) {
            {
                let pat = head(cl);
                let r0 = xa_trdyn_push_mode(tail(cl), sym("expr"), rem);
                if (al_truthy(&(recv_p)) && al_truthy(&(xa_trdyn_head_p(pat, ":after")))) {
                    xa_trdyn_push_mode(tail(pat), sym("expr"), r0)
                } else {
                    cons(cons(pat, sym("pat")), r0)
                }
            }
        } else {
            rem
        };
        xa_trdyn_col_mcls(tail(cls), recv_p, r1)
    }
}

/// Pushes `(record ...)` pattern field items onto `rem` (defaults as `'expr`, sub-patterns as `'pat`).
pub fn xa_trdyn_col_rec_items(its: Val, rem: Val) -> Val {
    if (!pairp(its)) {
        rem
    } else {
        let it = head(its);
        let r1 = if (!(pairp(it) && al_truthy(&(xa_proper_list_p(it))))) {
            rem
        } else {
            {
                let n = xa_list_len(it);
                if (n == 4) {
                    cons(cons(nth(3, it), sym("expr")), rem)
                } else if (n == 3) {
                    cons(cons(nth(2, it), sym("pat")), rem)
                } else if (n == 2) {
                    cons(cons(nth(1, it), sym("pat")), rem)
                } else {
                    rem
                }
            }
        };
        xa_trdyn_col_rec_items(tail(its), r1)
    }
}

/// Pushes `impl` body entries onto `rem`: `(:type A T)` walks `T` as `'ty`, method definitions as `'expr`.
pub fn xa_trdyn_col_impl(es: Val, rem: Val) -> Val {
    if (!pairp(es)) {
        rem
    } else {
        let e = head(es);
        let r1 = if (al_truthy(&(xa_trdyn_head_p(e, ":type"))) && pairp(tail(e)) && pairp(tail(tail(e)))) {
            cons(cons(nth(2, e), sym("ty")), rem)
        } else {
            cons(cons(e, sym("expr")), rem)
        };
        xa_trdyn_col_impl(tail(es), r1)
    }
}

/// Dispatches one expression/form node `x` for `xa-trdyn-collect-m` in `'expr` mode.
pub fn xa_trdyn_col_expr_step(x: Val, rem: Val, acc: Val, ctx: Val) -> Val {
    if (!(symbolp(head(x)) && (!head(x).is_none()))) {
        xa_trdyn_collect_m(xa_trdyn_push_mode(x, sym("expr"), rem), acc, ctx)
    } else {
        let hn = string_downcase(head(x).to_string());
        let args = tail(x);
        if ((hn == "quote") || (hn == "__xa_vec_lit")) {
            xa_trdyn_collect_m(rem, acc, ctx)
        } else if al_truthy(&(xa_trdyn_qq_form_p(x))) {
            xa_trdyn_collect_m(xa_trdyn_push_mode(xa_trdyn_qq_holes(x, None), sym("expr"), rem), acc, ctx)
        } else if al_truthy(&(xa_trdyn_pack_form_p(x))) {
            xa_trdyn_collect_m(xa_trdyn_push_mode(tail(args), sym("expr"), rem), (if al_truthy(&(xa_trdyn_ty_name(head(args)))) { acc } else { cons(head(args), acc) }), ctx)
        } else if ((hn == "case") && pairp(args)) {
            xa_trdyn_collect_m(cons(cons(head(args), sym("expr")), xa_trdyn_col_case_cls(tail(args), rem)), acc, ctx)
        } else if (al_truthy(&(xa_str_in(hn, "let", "let*", "par-let"))) && pairp(args)) {
            xa_trdyn_collect_m(xa_trdyn_col_bnds(head(args), xa_trdyn_push_mode(tail(args), sym("expr"), rem)), acc, ctx)
        } else if (al_truthy(&(xa_str_in(hn, "mv-let", "bind"))) && pairp(args)) {
            xa_trdyn_collect_m(xa_trdyn_col_params(head(args), xa_trdyn_push_mode(tail(args), sym("expr"), rem)), acc, ctx)
        } else if (al_truthy(&(xa_str_in(hn, "if-some", "when-some"))) && pairp(args)) {
            xa_trdyn_collect_m(xa_trdyn_col_some(head(args), xa_trdyn_push_mode(tail(args), sym("expr"), rem)), acc, ctx)
        } else if ((hn == "match") && pairp(args)) {
            xa_trdyn_collect_m(cons(cons(head(args), sym("expr")), xa_trdyn_col_mcls(tail(args), None, rem)), acc, ctx)
        } else if (hn == "recv-match") {
            xa_trdyn_collect_m(xa_trdyn_col_mcls(args, true, rem), acc, ctx)
        } else if (al_truthy(&(xa_str_in(hn, "if-match", "when-match"))) && pairp(args)) {
            xa_trdyn_collect_m(cons(cons(head(args), sym("pat")), xa_trdyn_push_mode(tail(args), sym("expr"), rem)), acc, ctx)
        } else if ((hn == "lambda") && pairp(args)) {
            xa_trdyn_collect_m(xa_trdyn_col_params(head(args), xa_trdyn_col_sig_tail(tail(args), rem)), acc, ctx)
        } else if (al_truthy(&(xa_str_in(hn, "def", "def-", "defun", "defun-local"))) &&
            pairp(args) &&
            pairp(tail(args))) {
            let r1 = xa_trdyn_col_params(nth(1, args), xa_trdyn_col_sig_tail(tail(tail(args)), rem));
            let r2 = (if pairp(head(args)) { xa_trdyn_push_mode(tail(head(args)), sym("ty"), r1) } else { r1 });
            xa_trdyn_collect_m(r2, acc, ctx)
        } else if (al_truthy(&(xa_str_in(hn, "struct", "defstruct"))) && pairp(args)) {
            xa_trdyn_collect_m(xa_trdyn_col_sfields(tail(args), rem), acc, ctx)
        } else if ((hn == "data") && pairp(args)) {
            xa_trdyn_collect_m(xa_trdyn_col_dvars(tail(args), rem), acc, ctx)
        } else if (al_truthy(&(xa_str_in(hn, "type", "newtype"))) && pairp(args) && pairp(tail(args))) {
            xa_trdyn_collect_m(cons(cons(nth(1, args), sym("ty")), rem), acc, ctx)
        } else if ((hn == "impl") && pairp(args)) {
            xa_trdyn_collect_m(xa_trdyn_col_impl(tail(args), rem), acc, ctx)
        } else if ((hn == "__xa_mod_top") && pairp(args) && pairp(tail(args))) {
            xa_trdyn_collect_m(cons(cons(nth(1, args), sym("expr")), rem), acc, ctx)
        } else if al_truthy(&(xa_str_in(
            hn,
            "__xa_struct_meta",
            "__xa_data_meta",
            "__xa_type_meta",
            "__xa_newtype_meta",
            "__xa_trait_meta",
            "__xa_trait_meta2"
        ))) {
            xa_trdyn_collect_m(xa_trdyn_push_mode(args, sym("ty"), rem), acc, ctx)
        } else if ((hn == "__xa_uniq") && pairp(args) && pairp(tail(args))) {
            let q = xa_nth_safe(2, args);
            let r1 = if (al_truthy(&(xa_trdyn_head_p(q, "quote"))) && pairp(tail(q))) {
                cons(cons(nth(1, q), sym("ty")), rem)
            } else {
                rem
            };
            xa_trdyn_collect_m(cons(cons(nth(1, args), sym("expr")), r1), acc, ctx)
        } else if (al_truthy(&(xa_str_in(hn, "law", "bidi-law", "verify-theorem"))) &&
            pairp(args) &&
            pairp(tail(args))) {
            xa_trdyn_collect_m(xa_trdyn_col_params(nth(1, args), xa_trdyn_push_mode(tail(tail(args)), sym("expr"), rem)), acc, ctx)
        } else {
            xa_trdyn_collect_m(xa_trdyn_push_mode(args, sym("expr"), rem), acc, ctx)
        }
    }
}

/// Mode-tagged collector of dyn specs: `'ty` recognizes `(dyn spec)` types, `'pat` walks pattern type/default slots,
/// and `'expr` walks declarations/expressions without treating local `(dyn ...)` calls, `let` bindings, or `case`
/// datum lists as dyn types.
pub fn xa_trdyn_collect_m(stk: Val, acc: Val, ctx: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let it = head(stk);
        let x = head(it);
        let mode = tail(it);
        let rem = tail(stk);
        if pairp(x).is_none() {
            xa_trdyn_collect_m(rem, acc, ctx)
        } else if al_eq(mode, sym("ty")) {
            if (al_truthy(&(xa_trdyn_head_p(x, "quote"))) || al_truthy(&(xa_trdyn_head_p(x, "__xa_vec_lit")))) {
                xa_trdyn_collect_m(rem, acc, ctx)
            } else if al_truthy(&(xa_trdyn_qq_form_p(x))) {
                xa_trdyn_collect_m(xa_trdyn_push_mode(xa_trdyn_qq_holes(x, None), sym("expr"), rem), acc, ctx)
            } else if al_truthy(&(xa_trdyn_dyn_ty_p(x, ctx))) {
                xa_trdyn_collect_m(rem, cons(nth(1, x), acc), ctx)
            } else if al_truthy(&(xa_trdyn_pack_form_p(x))) {
                xa_trdyn_collect_m(xa_trdyn_push_mode(tail(tail(x)), sym("expr"), rem), (if al_truthy(&(xa_trdyn_ty_name(nth(1, x)))) { acc } else { cons(nth(1, x), acc) }), ctx)
            } else {
                xa_trdyn_collect_m(xa_trdyn_push_mode(x, sym("ty"), rem), acc, ctx)
            }
        } else if al_eq(mode, sym("pat")) {
            if (al_truthy(&(xa_trdyn_head_p(x, "quote"))) || al_truthy(&(xa_trdyn_head_p(x, "__xa_vec_lit")))) {
                xa_trdyn_collect_m(rem, acc, ctx)
            } else if (al_truthy(&(xa_trdyn_head_p(x, ":"))) &&
                al_truthy(&(xa_proper_list_p(x))) &&
                (xa_list_len(x) == 3)) {
                xa_trdyn_collect_m(cons(cons(nth(1, x), sym("pat")), cons(cons(nth(2, x), sym("ty")), rem)), acc, ctx)
            } else if al_truthy(&(xa_trdyn_head_p(x, "record"))) {
                xa_trdyn_collect_m(xa_trdyn_col_rec_items(tail(x), rem), acc, ctx)
            } else {
                xa_trdyn_collect_m(xa_trdyn_push_mode(tail(x), sym("pat"), rem), acc, ctx)
            }
        } else {
            xa_trdyn_col_expr_step(x, rem, acc, ctx)
        }
    }
}

/// Every dyn spec written in type positions or `(pack-dyn spec e)` coercions of a form list, quoted data and
/// non-type positions (`let` bindings, `case` keys, expression calls) excluded.
pub fn xa_trdyn_collect(stk: Val, acc: Val, ctx: Val) -> Val {
    xa_trdyn_collect_m(xa_trdyn_tag_mode(stk, sym("expr"), None), acc, ctx)
}

/// Every dyn spec written inside a list of pure type expressions (e.g. trait record signatures).
pub fn xa_trdyn_collect_ty(stk: Val, acc: Val, ctx: Val) -> Val {
    xa_trdyn_collect_m(xa_trdyn_tag_mode(stk, sym("ty"), None), acc, ctx)
}

/// Tests whether a form is a `(dyn spec)` type: the spec names a declared or seeded trait (with `ctx` the symbol
/// `all`, any spec). A list headed by a variable named `dyn`, such as the binding `(dyn (if ...))`, names none.
pub fn xa_trdyn_dyn_ty_p(x: Val, ctx: Val) -> Val {
    if al_truthy(&(xa_trdyn_head_p(x, "dyn"))) {
        if pairp(tail(x)) {
            if tail(tail(x)).is_none() {
                if al_eq(ctx, sym("all")) {
                    true
                } else {
                    {
                        let sp = nth(1, x);
                        if (symbolp(sp) && (!sp.is_none())) {
                            (!((xa_trmp_trec(string_downcase(sp.to_string()), ctx)).is_none()))
                        } else if (pairp(sp) && symbolp(head(sp)) && (!head(sp).is_none())) {
                            (!((xa_trmp_trec(string_downcase(head(sp).to_string()), ctx)).is_none()))
                        } else {
                            None
                        }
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

/// Tests whether a form is a `(pack-dyn spec expr)` coercion: exactly two operands, so a `case` clause such as
/// `(pack-dyn t)` that merely names the symbol is never read as one.
pub fn xa_trdyn_pack_form_p(x: Val) -> Val {
    if al_truthy(&(xa_trdyn_head_p(x, "pack-dyn"))) {
        (pairp(tail(x)) && (pairp(tail(tail(x))) && tail(tail(tail(x))).is_none()))
    } else {
        None
    }
}

/// Tests whether a form is a one-operand `quasiquote` template: its body is data, and only its depth-0 `,` and `,@`
/// holes are code, so a macro emitting `(pack-dyn Trait ,e)` names no trait of the unit that defines the macro.
pub fn xa_trdyn_qq_form_p(x: Val) -> Val {
    if al_truthy(&(xa_trdyn_head_p(x, "quasiquote"))) {
        (pairp(tail(x)) && tail(tail(x)).is_none())
    } else {
        None
    }
}

/// Pushes the depth-0 hole expressions of a `quasiquote` template onto a walk stack (the template itself is data).
pub fn xa_trdyn_qq_holes(x: Val, rest: Val) -> Val {
    xa_append_fast(xa_chk_push_qq_unq_raw(vec![cons(nth(1, x), 0)], None), rest)
}

/// Pushes the elements of a list onto a walk stack (a list's tail is never itself treated as a form, so
/// `(f x dyn (g))` names no dyn type); a dotted tail is pushed as one item.
pub fn xa_trdyn_push_elems(x: Val, rest: Val) -> Val {
    if al_truthy(&(xa_proper_list_p(x))) {
        xa_append_fast(x, rest)
    } else {
        cons(head(x), cons(tail(x), rest))
    }
}

/// Fails on a quoted dyn struct tag written in source (`'|__struct_ dyn:t|`): dyn values are built only by
/// pack-dyn, whose lowering Pass B emits after this check; source naming a generated thunk or stub fails too.
pub fn xa_trdyn_chk_forge(stk: Val) -> Val {
    if stk.is_none() {
        true
    } else if pairp(head(stk)) {
        xa_trdyn_chk_forge(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        (head(stk).to_string().len() > 13) &&
        (string_downcase((&head(stk).to_string()[0..14] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) == "__struct_ dyn:")) {
        panic!("{}", "Type error: dyn values are built only by pack-dyn");
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        al_truthy(&(xa_trdyn_gen_name_p(string_downcase(head(stk).to_string()))))) {
        panic!("{}", concat("Type error: ", concat(head(stk).to_string(), " names a compiler-generated dyn thunk or stub")));
    } else {
        xa_trdyn_chk_forge(tail(stk))
    }
}

/// Tests whether a name is one Pass B generates for dyn thunks (`__xat_dyn_`) or check-copy stubs (`__xat_stub_`).
pub fn xa_trdyn_gen_name_p(nm: Val) -> Val {
    (
        (
            (nm.len() > 10) &&
            ((&nm[0..10] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xat_dyn_")
        ) ||
        (
            (nm.len() > 11) &&
            ((&nm[0..11] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xat_stub_")
        )
    )
}

/// Trait-pass gate (`xa-tr-needs-loop`): a form needs Pass A when it writes a `pack-dyn` or a forged dyn tag, so
/// a trait-free unit still gets the unknown-trait and forging diagnostics (a `(dyn T)` type with no trait in
/// scope is left to the type checker, as a list headed by a variable named `dyn` is not a type).
pub fn xa_trdyn_needs_p(stk: Val, n: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)) {
        if al_truthy(&(xa_trdyn_pack_form_p(head(stk)))) {
            true
        } else {
            xa_trdyn_needs_p(xa_trdyn_push_elems(head(stk), tail(stk)), (n + 1))
        }
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        (head(stk).to_string().len() > 13) &&
        (string_downcase((&head(stk).to_string()[0..14] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) == "__struct_ dyn:")) {
        true
    } else {
        xa_trdyn_needs_p(tail(stk), (n + 1))
    }
}

/// Tests whether a form list uses any dyn type or pack-dyn (Pass A's fast-path gate).
pub fn xa_trdyn_forms_use_p(forms: Val) -> Val {
    pairp(xa_trdyn_collect(vec![forms], None, sym("all")))
}

/// Nominal type of one dyn spec, validating its trait, effect arguments and bindings.
pub fn xa_trdyn_spec_type(spec: Val, ctx: Val) -> Val {
    let p = xa_trdyn_spec_parse_x(spec, ctx);
    let trec = xa_trmp_trec(nth(0, p), ctx);
    let tdisp = xa_tr_trait_disp(nth(0, p), ctx);
    let _k = if trec.is_none() {
        panic!("{}", concat("Type error: unknown trait ", concat(nth(0, p), " in a dyn type")))
    } else {
        true
    };
    let n = xa_list_len(xa_tref_trec_eps(trec));
    let _n = if (xa_list_len(nth(1, p)) > n) {
        panic!("{}", concat("Type error: (dyn ", concat(tdisp, concat(") gives more effect arguments than trait ", concat(tdisp, " declares")))))
    } else {
        true
    };
    let sets = xa_trdyn_spec_sets(nth(1, p), n, tdisp, None);
    xa_trdyn_nom_type(xa_trdyn_nom_name(nth(0, p), nth(2, p)), xa_trdyn_render_all(sets, None))
}

/// One metadata-only struct record per distinct dyn nominal the specs name, after the object-safety and binding
/// checks; returns `(names-avl . metas)`.
pub fn xa_trdyn_metas(specs: Val, ctx: Val, seen: Val, acc: Val) -> Val {
    if specs.is_none() {
        cons(seen, reverse(acc))
    } else {
        let p = xa_trdyn_spec_parse_x(head(specs), ctx);
        let nm = xa_trdyn_nom_name(nth(0, p), nth(2, p));
        if al_truthy(&(xa_sb_has_p(nm, seen))) {
            xa_trdyn_metas(tail(specs), ctx, seen, acc)
        } else {
            let _t = xa_trdyn_spec_type(head(specs), ctx);
            xa_trdyn_metas(tail(specs), ctx, xa_avl_put(nm, true, seen), cons(xa_trdyn_struct_meta(nth(0, p), nth(2, p), nm, ctx), acc))
        }
    }
}

/// The `(__xa_struct_meta " dyn:<t>" ...)` record of one nominal: slot 1 the receiver (`any`), then one field per
/// slot-order method typed `(fn (any A2 ...) R E)`, the trait's effect parameters its own. The thunk's own dyn
/// parameter is written `any` here so it adds no negative occurrence: the effect variance is the trait's.
pub fn xa_trdyn_struct_meta(tlow: Val, binds: Val, nm: Val, ctx: Val) -> Val {
    let trec = xa_trmp_trec(tlow, ctx);
    let tdisp = xa_tr_trait_disp(tlow, ctx);
    let order = xa_trdyn_slot_order(tlow, ctx);
    let ub = xa_trdyn_unbound_assoc(order, binds, ctx);
    let _ub = if ub.is_none() {
        true
    } else {
        panic!("{}", concat("Type error: (dyn ", concat(tdisp, concat(") must bind associated type ", concat(head(ub), concat(" used by method ", concat(tail(ub), concat("; write (dyn (", concat(tdisp, concat(" (= (", concat(head(ub), ") T)))")))))))))))
    };
    let _s = xa_trdyn_chk_safe(tlow, binds, ctx, 0);
    let eps = xa_tref_trec_eps(trec);
    let raws = cons(sym("any"), xa_trdyn_field_types(order, sym("any"), binds, ctx, None));
    vec![
        sym("__xa_struct_meta"),
        nm,
        xa_list_len(raws),
        cons("any", xa_trdyn_fn_kinds(tail(raws), None)),
        xa_list_len(eps),
        raws,
        eps
    ]
}

/// `"fn"` kind strings, one per thunk field.
pub fn xa_trdyn_fn_kinds(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_trdyn_fn_kinds(tail(xs), cons("fn", acc))
    }
}

/// Thunk field types of the slot-order methods.
pub fn xa_trdyn_field_types(order: Val, selft: Val, binds: Val, ctx: Val, acc: Val) -> Val {
    if order.is_none() {
        reverse(acc)
    } else {
        xa_trdyn_field_types(tail(order), selft, binds, ctx, cons(xa_trdyn_method_fty(head(order), selft, binds, ctx, None), acc))
    }
}

/// Function type of one slot's thunk: the dyn value, then the method's other parameters, its result and clause,
/// all with bound associated types substituted and the effect clause under `sigma` (nil keeps variables).
pub fn xa_trdyn_method_fty(ent: Val, selft: Val, binds: Val, ctx: Val, sigma: Val) -> Val {
    let r = tail(ent);
    let tp = head(xa_trmp_trec_tps(xa_trmp_trec(head(ent), ctx)));
    let ps = xa_tref_subst(xa_trdyn_bind_tys(xa_tref_ptys(tail(nth(2, r)), None), binds, tp, None), sigma);
    let ret = xa_tref_subst(xa_trdyn_bind_ty(nth(3, r), binds, tp), sigma);
    vec![sym("fn"), cons(selft, ps), ret, xa_tref_render(xa_tref_norm(nth(4, r), sigma))]
}

/// Rewrites `(dyn spec)` to its nominal type inside a pure type expression.
pub fn xa_trdyn_rw_ty(x: Val, ctx: Val) -> Val {
    if pairp(x).is_none() {
        x
    } else if (al_truthy(&(xa_trdyn_head_p(x, "quote"))) || al_truthy(&(xa_trdyn_head_p(x, "__xa_vec_lit")))) {
        x
    } else if al_truthy(&(xa_trdyn_qq_form_p(x))) {
        vec![head(x), xa_trdyn_rw_qq(nth(1, x), 0, ctx)]
    } else if al_truthy(&(xa_trdyn_dyn_ty_p(x, ctx))) {
        xa_trdyn_spec_type(nth(1, x), ctx)
    } else if al_truthy(&(xa_trdyn_pack_form_p(x))) {
        cons(head(x), cons(xa_trdyn_nominal(nth(1, x), ctx), xa_trdyn_rw_elems(tail(tail(x)), ctx, None)))
    } else {
        xa_trdyn_rw_ty_elems(x, ctx, None)
    }
}

/// Rewrites each element of a type list in `'ty` mode, preserving dotted tails.
pub fn xa_trdyn_rw_ty_elems(xs: Val, ctx: Val, acc: Val) -> Val {
    if pairp(xs) {
        xa_trdyn_rw_ty_elems(tail(xs), ctx, cons(xa_trdyn_rw_ty1(head(xs), ctx), acc))
    } else {
        xa_rev_prepend(acc, xs)
    }
}

/// Indirection keeping `xa-trdyn-rw-ty` free of non-tail direct self-recursion.
pub fn xa_trdyn_rw_ty1(x: Val, ctx: Val) -> Val {
    xa_trdyn_rw_ty(x, ctx)
}

/// Rewrites typed parameter entries `((x T [pred...]) x ...)` (`T` as type, preds as expr).
pub fn xa_trdyn_rw_params(ps: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        xa_rev_prepend(acc, ps)
    } else {
        let p = head(ps);
        let np = if (pairp(p) && pairp(tail(p))) {
            cons(head(p), cons(xa_trdyn_rw_ty1(nth(1, p), ctx), xa_trdyn_rw_elems(tail(tail(p)), ctx, None)))
        } else {
            p
        };
        xa_trdyn_rw_params(tail(ps), ctx, cons(np, acc))
    }
}

/// Rewrites `let`/`let*`/`par-let` bindings (plain `(v rhs)` keeps `v` verbatim; typed `((v T [pred...]) rhs)` rewrites `T`).
pub fn xa_trdyn_rw_bnds(bs: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(bs)) {
        xa_rev_prepend(acc, bs)
    } else {
        let b = head(bs);
        let nb = (if (pairp(b) && pairp(tail(b)) && tail(tail(b)).is_none()) { {
            let nlhs = if (pairp(head(b)) && pairp(tail(head(b)))) {
                cons(
                    head(head(b)),
                    cons(xa_trdyn_rw_ty1(nth(1, head(b)), ctx), xa_trdyn_rw_elems(tail(tail(head(b))), ctx, None))
                )
            } else {
                head(b)
            };
            vec![nlhs, xa_trdyn_rw1(nth(1, b), ctx)]
        } } else { xa_trdyn_rw1(b, ctx) });
        xa_trdyn_rw_bnds(tail(bs), ctx, cons(nb, acc))
    }
}

/// Rewrites `if-some`/`when-some` binding spec.
pub fn xa_trdyn_rw_some(spec: Val, ctx: Val) -> Val {
    if (!pairp(spec)) {
        spec
    } else if symbolp(head(spec)) {
        head(xa_trdyn_rw_bnds(vec![spec], ctx, None))
    } else if (pairp(head(spec)) &&
        pairp(tail(spec)) &&
        tail(tail(spec)).is_none() &&
        symbolp(head(head(spec))) &&
        pairp(tail(head(spec))) &&
        tail(tail(head(spec))).is_none() &&
        (!(pairp(nth(1, spec)) && pairp(tail(nth(1, spec))) && (tail(tail(nth(1, spec)))).is_none()))) {
        head(xa_trdyn_rw_bnds(vec![spec], ctx, None))
    } else {
        xa_trdyn_rw_bnds(spec, ctx, None)
    }
}

/// Rewrites `[-> ret] body...` tail of `def`/`lambda`.
pub fn xa_trdyn_rw_sig_tail(xs: Val, ctx: Val) -> Val {
    if (pairp(xs) &&
        symbolp(head(xs)) &&
        (!head(xs).is_none()) &&
        (head(xs).to_string() == "->") &&
        pairp(tail(xs))) {
        cons(head(xs), cons(xa_trdyn_rw_ty1(nth(1, xs), ctx), xa_trdyn_rw_elems(tail(tail(xs)), ctx, None)))
    } else {
        xa_trdyn_rw_elems(xs, ctx, None)
    }
}

/// Indirection keeping `xa-trdyn-rw-sfields` free of non-tail direct self-recursion on wrapped field lists.
pub fn xa_trdyn_rw_sfields1(fs: Val, ctx: Val) -> Val {
    xa_trdyn_rw_sfields(fs, ctx, None)
}

/// Rewrites `struct`/`defstruct` or `data`-variant field specs.
pub fn xa_trdyn_rw_sfields(fs: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(fs)) {
        xa_rev_prepend(acc, fs)
    } else {
        let f = head(fs);
        let nf = (if (!pairp(f)) { f } else { (if pairp(head(f)) { xa_trdyn_rw_sfields1(f, ctx) } else { (if pairp(tail(f)) { cons(head(f), cons(xa_trdyn_rw_ty1(nth(1, f), ctx), xa_trdyn_rw_elems(tail(tail(f)), ctx, None))) } else { f }) }) });
        xa_trdyn_rw_sfields(tail(fs), ctx, cons(nf, acc))
    }
}

/// Rewrites `data` variant specs `(V field...)`.
pub fn xa_trdyn_rw_dvars(vs: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(vs)) {
        xa_rev_prepend(acc, vs)
    } else {
        let v = head(vs);
        let nv = (if pairp(v) { cons(head(v), xa_trdyn_rw_sfields(tail(v), ctx, None)) } else { v });
        xa_trdyn_rw_dvars(tail(vs), ctx, cons(nv, acc))
    }
}

/// Rewrites `case` clause bodies while keeping each clause's literal datum key head verbatim.
pub fn xa_trdyn_rw_case_cls(cls: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        xa_rev_prepend(acc, cls)
    } else {
        let cl = head(cls);
        let ncl = (if pairp(cl) { cons(head(cl), xa_trdyn_rw_elems(tail(cl), ctx, None)) } else { cl });
        xa_trdyn_rw_case_cls(tail(cls), ctx, cons(ncl, acc))
    }
}

/// Rewrites a pattern: `(: inner T)` rewrites `T` as type, `(record ...)` defaults as expr, sub-patterns as pat.
pub fn xa_trdyn_rw_pat(p: Val, ctx: Val) -> Val {
    if (!pairp(p)) {
        p
    } else if (al_truthy(&(xa_trdyn_head_p(p, "quote"))) || al_truthy(&(xa_trdyn_head_p(p, "__xa_vec_lit")))) {
        p
    } else if (al_truthy(&(xa_trdyn_head_p(p, ":"))) &&
        al_truthy(&(xa_proper_list_p(p))) &&
        (xa_list_len(p) == 3)) {
        vec![head(p), xa_trdyn_rw_pat1(nth(1, p), ctx), xa_trdyn_rw_ty1(nth(2, p), ctx)]
    } else if al_truthy(&(xa_trdyn_head_p(p, "record"))) {
        cons(head(p), xa_trdyn_rw_rec_items(tail(p), ctx, None))
    } else {
        cons(head(p), xa_trdyn_rw_pat_elems(tail(p), ctx, None))
    }
}

/// Indirection keeping `xa-trdyn-rw-pat` free of non-tail direct self-recursion.
pub fn xa_trdyn_rw_pat1(p: Val, ctx: Val) -> Val {
    xa_trdyn_rw_pat(p, ctx)
}

/// Rewrites sub-pattern list elements in `'pat` mode.
pub fn xa_trdyn_rw_pat_elems(xs: Val, ctx: Val, acc: Val) -> Val {
    if pairp(xs) {
        xa_trdyn_rw_pat_elems(tail(xs), ctx, cons(xa_trdyn_rw_pat1(head(xs), ctx), acc))
    } else {
        xa_rev_prepend(acc, xs)
    }
}

/// Rewrites `(record ...)` pattern field items.
pub fn xa_trdyn_rw_rec_items(its: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(its)) {
        xa_rev_prepend(acc, its)
    } else {
        let it = head(its);
        let nit = if (!(pairp(it) && al_truthy(&(xa_proper_list_p(it))))) {
            it
        } else {
            {
                let n = xa_list_len(it);
                if (n == 4) {
                    vec![nth(0, it), nth(1, it), nth(2, it), xa_trdyn_rw1(nth(3, it), ctx)]
                } else if (n == 3) {
                    vec![nth(0, it), nth(1, it), xa_trdyn_rw_pat1(nth(2, it), ctx)]
                } else if (n == 2) {
                    vec![nth(0, it), xa_trdyn_rw_pat1(nth(1, it), ctx)]
                } else {
                    it
                }
            }
        };
        xa_trdyn_rw_rec_items(tail(its), ctx, cons(nit, acc))
    }
}

/// Rewrites `match` / `recv-match` clauses.
pub fn xa_trdyn_rw_mcls(cls: Val, recv_p: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        xa_rev_prepend(acc, cls)
    } else {
        let cl = head(cls);
        let ncl = if pairp(cl) {
            {
                let pat = head(cl);
                cons(
                    if (al_truthy(&(recv_p)) && al_truthy(&(xa_trdyn_head_p(pat, ":after")))) {
                        cons(head(pat), xa_trdyn_rw_elems(tail(pat), ctx, None))
                    } else {
                        xa_trdyn_rw_pat1(pat, ctx)
                    },
                    xa_trdyn_rw_elems(tail(cl), ctx, None)
                )
            }
        } else {
            cl
        };
        xa_trdyn_rw_mcls(tail(cls), recv_p, ctx, cons(ncl, acc))
    }
}

/// Rewrites `impl` body entries (`(:type A T)` rewrites `T` as type, methods as forms).
pub fn xa_trdyn_rw_impl(es: Val, ctx: Val, acc: Val) -> Val {
    if (!pairp(es)) {
        xa_rev_prepend(acc, es)
    } else {
        let e = head(es);
        let ne = if (al_truthy(&(xa_trdyn_head_p(e, ":type"))) && pairp(tail(e)) && pairp(tail(tail(e)))) {
            vec![nth(0, e), nth(1, e), xa_trdyn_rw_ty1(nth(2, e), ctx)]
        } else {
            xa_trdyn_rw1(e, ctx)
        };
        xa_trdyn_rw_impl(tail(es), ctx, cons(ne, acc))
    }
}

/// Rewrites `(dyn spec)` in type positions and `(pack-dyn spec e)` in expressions of a form/expression tree,
/// leaving quoted data, quasiquote templates (outside holes), `case` datum lists, `let` binder pairs, and
/// expression calls `(dyn ...)` untouched.
pub fn xa_trdyn_rw(x: Val, ctx: Val) -> Val {
    if pairp(x).is_none() {
        x
    } else if (!(symbolp(head(x)) && (!head(x).is_none()))) {
        xa_trdyn_rw_elems(x, ctx, None)
    } else {
        let hd = head(x);
        let hn = string_downcase(head(x).to_string());
        let args = tail(x);
        if ((hn == "quote") || (hn == "__xa_vec_lit")) {
            x
        } else if al_truthy(&(xa_trdyn_qq_form_p(x))) {
            vec![hd, xa_trdyn_rw_qq(head(args), 0, ctx)]
        } else if al_truthy(&(xa_trdyn_pack_form_p(x))) {
            cons(hd, cons(xa_trdyn_nominal(head(args), ctx), xa_trdyn_rw_elems(tail(args), ctx, None)))
        } else if ((hn == "case") && pairp(args)) {
            cons(hd, cons(xa_trdyn_rw1(head(args), ctx), xa_trdyn_rw_case_cls(tail(args), ctx, None)))
        } else if (al_truthy(&(xa_str_in(hn, "let", "let*", "par-let"))) && pairp(args)) {
            cons(hd, cons(xa_trdyn_rw_bnds(head(args), ctx, None), xa_trdyn_rw_elems(tail(args), ctx, None)))
        } else if (al_truthy(&(xa_str_in(hn, "mv-let", "bind"))) && pairp(args)) {
            cons(hd, cons(xa_trdyn_rw_params(head(args), ctx, None), xa_trdyn_rw_elems(tail(args), ctx, None)))
        } else if (al_truthy(&(xa_str_in(hn, "if-some", "when-some"))) && pairp(args)) {
            cons(hd, cons(xa_trdyn_rw_some(head(args), ctx), xa_trdyn_rw_elems(tail(args), ctx, None)))
        } else if ((hn == "match") && pairp(args)) {
            cons(hd, cons(xa_trdyn_rw1(head(args), ctx), xa_trdyn_rw_mcls(tail(args), None, ctx, None)))
        } else if (hn == "recv-match") {
            cons(hd, xa_trdyn_rw_mcls(args, true, ctx, None))
        } else if (al_truthy(&(xa_str_in(hn, "if-match", "when-match"))) && pairp(args)) {
            cons(hd, cons(xa_trdyn_rw_pat1(head(args), ctx), xa_trdyn_rw_elems(tail(args), ctx, None)))
        } else if ((hn == "lambda") && pairp(args)) {
            cons(hd, cons(xa_trdyn_rw_params(head(args), ctx, None), xa_trdyn_rw_sig_tail(tail(args), ctx)))
        } else if (al_truthy(&(xa_str_in(hn, "def", "def-", "defun", "defun-local"))) &&
            pairp(args) &&
            pairp(tail(args))) {
            let nhdr = if pairp(head(args)) {
                cons(head(head(args)), xa_trdyn_rw_ty_elems(tail(head(args)), ctx, None))
            } else {
                head(args)
            };
            cons(
                hd,
                cons(
                    nhdr,
                    cons(xa_trdyn_rw_params(nth(1, args), ctx, None), xa_trdyn_rw_sig_tail(tail(tail(args)), ctx))
                )
            )
        } else if (al_truthy(&(xa_str_in(hn, "struct", "defstruct"))) && pairp(args)) {
            cons(hd, cons(head(args), xa_trdyn_rw_sfields(tail(args), ctx, None)))
        } else if ((hn == "data") && pairp(args)) {
            cons(hd, cons(head(args), xa_trdyn_rw_dvars(tail(args), ctx, None)))
        } else if (al_truthy(&(xa_str_in(hn, "type", "newtype"))) && pairp(args) && pairp(tail(args))) {
            cons(hd, cons(head(args), cons(xa_trdyn_rw_ty1(nth(1, args), ctx), tail(tail(args)))))
        } else if ((hn == "impl") && pairp(args)) {
            cons(hd, cons(head(args), xa_trdyn_rw_impl(tail(args), ctx, None)))
        } else if ((hn == "__xa_mod_top") && pairp(args) && pairp(tail(args))) {
            vec![hd, head(args), xa_trdyn_rw1(nth(1, args), ctx)]
        } else if al_truthy(&(xa_str_in(
            hn,
            "__xa_struct_meta",
            "__xa_data_meta",
            "__xa_type_meta",
            "__xa_newtype_meta",
            "__xa_trait_meta",
            "__xa_trait_meta2"
        ))) {
            cons(hd, xa_trdyn_rw_ty_elems(args, ctx, None))
        } else if ((hn == "__xa_uniq") && pairp(args) && pairp(tail(args))) {
            let q = xa_nth_safe(2, args);
            let nq = if (al_truthy(&(xa_trdyn_head_p(q, "quote"))) && pairp(tail(q))) {
                vec![head(q), xa_trdyn_rw_ty1(nth(1, q), ctx)]
            } else {
                q
            };
            if pairp(tail(tail(args))) {
                cons(hd, cons(head(args), cons(xa_trdyn_rw1(nth(1, args), ctx), cons(nq, tail(tail(tail(args)))))))
            } else {
                vec![hd, head(args), xa_trdyn_rw1(nth(1, args), ctx)]
            }
        } else if (al_truthy(&(xa_str_in(hn, "law", "bidi-law", "verify-theorem"))) &&
            pairp(args) &&
            pairp(tail(args))) {
            cons(
                hd,
                cons(
                    head(args),
                    cons(xa_trdyn_rw_params(nth(1, args), ctx, None), xa_trdyn_rw_elems(tail(tail(args)), ctx, None))
                )
            )
        } else {
            cons(hd, xa_trdyn_rw_elems(args, ctx, None))
        }
    }
}

/// Rewrites each element of a list (never its tails as forms), keeping a dotted tail as written.
pub fn xa_trdyn_rw_elems(xs: Val, ctx: Val, acc: Val) -> Val {
    if pairp(xs) {
        xa_trdyn_rw_elems(tail(xs), ctx, cons(xa_trdyn_rw1(head(xs), ctx), acc))
    } else {
        xa_rev_prepend(acc, xs)
    }
}

/// Indirection keeping `xa-trdyn-rw` free of non-tail direct self-recursion.
pub fn xa_trdyn_rw1(x: Val, ctx: Val) -> Val {
    xa_trdyn_rw(x, ctx)
}

/// Rebuilds a quasiquote template at nesting `depth`, rewriting only its depth-0 `,` / `,@` holes as code; nested
/// templates step the depth exactly as `xa-chk-push-qq-unq-raw` does, and `__xa_vec_lit` elements stay elements.
pub fn xa_trdyn_rw_qq(x: Val, depth: Val, ctx: Val) -> Val {
    if pairp(x).is_none() {
        x
    } else if ((al_truthy(&(xa_trdyn_head_p(x, "unquote"))) ||
            al_truthy(&(xa_trdyn_head_p(x, "unquote-splicing")))) &&
        pairp(tail(x)) &&
        tail(tail(x)).is_none()) {
        vec![
            head(x),
            if (depth == 0) {
                xa_trdyn_rw1(nth(1, x), ctx)
            } else {
                xa_trdyn_rw_qq1(nth(1, x), (depth - 1), ctx)
            }
        ]
    } else if al_truthy(&(xa_trdyn_qq_form_p(x))) {
        vec![head(x), xa_trdyn_rw_qq1(nth(1, x), (depth + 1), ctx)]
    } else if al_truthy(&(xa_trdyn_head_p(x, "__xa_vec_lit"))) {
        cons(head(x), xa_trdyn_rw_qq_elems(tail(x), depth, ctx, None))
    } else {
        cons(xa_trdyn_rw_qq1(head(x), depth, ctx), xa_trdyn_rw_qq1(tail(x), depth, ctx))
    }
}

/// Rebuilds each element of a quasiquoted `__xa_vec_lit` element list, keeping a dotted tail as written.
pub fn xa_trdyn_rw_qq_elems(xs: Val, depth: Val, ctx: Val, acc: Val) -> Val {
    if pairp(xs) {
        xa_trdyn_rw_qq_elems(tail(xs), depth, ctx, cons(xa_trdyn_rw_qq1(head(xs), depth, ctx), acc))
    } else {
        xa_rev_prepend(acc, xs)
    }
}

/// Indirection keeping `xa-trdyn-rw-qq` free of non-tail direct self-recursion.
pub fn xa_trdyn_rw_qq1(x: Val, depth: Val, ctx: Val) -> Val {
    xa_trdyn_rw_qq(x, depth, ctx)
}

/// Pass A entry (Section 4.2): checks object safety for every trait a dyn type or pack-dyn names, prepends one
/// metadata-only struct record per nominal (no constructor, predicate or accessor) and rewrites dyn types; takes
/// and returns Pass A's `(forms . ctx)`, recording each nominal's spec in `ctx` for Pass B.
pub fn xa_trdyn_pass_a(forms0: Val, r: Val) -> Val {
    let forms = head(r);
    let ctx0 = tail(r);
    let _fg = xa_trdyn_chk_forge(vec![forms]);
    let tns = xa_trdyn_trait_names(forms0, {
        let h = xa_avl_get(" ?ifm", ctx0);
        if al_truthy(&(h)) {
            tail(h)
        } else {
            None
        }
    }, None);
    let notes = xa_trmp_notes(ctx0);
    let specs = xa_trdyn_collect(vec![forms], xa_trdyn_ab_specs(notes, ctx0, xa_trdyn_trec_specs(tns, ctx0, None)), ctx0);
    if specs.is_none() {
        r
    } else {
        let ctx = xa_trdyn_rw_ab_all(notes, ctx0, xa_trdyn_rw_trecs(tns, ctx0, ctx0));
        let mr = xa_trdyn_metas(reverse(specs), ctx, None, None);
        cons(xa_append_fast(tail(mr), xa_trdyn_rw(forms, ctx)), xa_trdyn_note_noms(specs, ctx))
    }
}

/// Lowercase names of the traits a unit declares (its `trait` forms) and seeds (sibling trait records).
pub fn xa_trdyn_trait_names(forms: Val, ifm: Val, acc: Val) -> Val {
    if pairp(forms) {
        let f = head(forms);
        let h = (if (al_truthy(&(xa_trdyn_head_p(f, "trait"))) && pairp(tail(f))) { nth(1, f) } else { None });
        let nm = (if (symbolp(h) && (!h.is_none())) { h } else { (if (pairp(h) && symbolp(head(h))) { head(h) } else { None }) });
        xa_trdyn_trait_names(tail(forms), ifm, (if al_truthy(&(nm)) { cons(string_downcase(nm.to_string()), acc) } else { acc }))
    } else if pairp(ifm) {
        let m = head(ifm);
        xa_trdyn_trait_names(None, tail(ifm), if ((al_truthy(&(xa_trdyn_head_p(m, "__xa_trait_meta2"))) ||
                    al_truthy(&(xa_trdyn_head_p(m, "__xa_trait_meta")))) &&
                pairp(tail(m)) &&
                stringp(nth(1, m))) {
            cons(string_downcase(nth(1, m)), acc)
        } else {
            acc
        })
    } else {
        acc
    }
}

/// Dyn specs written in the trait records' method signatures (Pass A lowers trait forms into records before
/// the dyn rewrite, so their dyn types need the nominal structs too).
pub fn xa_trdyn_trec_specs(tns: Val, ctx: Val, acc: Val) -> Val {
    if tns.is_none() {
        acc
    } else {
        xa_trdyn_trec_specs(tail(tns), ctx, xa_trdyn_collect_ty(xa_trdyn_trec_types(xa_trmp_trec(head(tns), ctx)), acc, ctx))
    }
}

/// Every method parameter and result type of a trait record (slot 2 holds the method records
/// `(_ name ((param . type) ...) ret ...)`).
pub fn xa_trdyn_trec_types(trec: Val) -> Val {
    xa_trdyn_mrec_types((if pairp(trec) { xa_nth_safe(2, trec) } else { None }), None)
}

/// Parameter and result types of a list of method records.
pub fn xa_trdyn_mrec_types(recs: Val, acc: Val) -> Val {
    if pairp(recs).is_none() {
        acc
    } else {
        let r = head(recs);
        xa_trdyn_mrec_types(tail(recs), if (pairp(r) && pairp(tail(r)) && pairp(tail(tail(r)))) {
            cons(xa_nth_safe(3, r), xa_trdyn_ptypes(nth(2, r), acc))
        } else {
            acc
        })
    }
}

/// Types of `(param . type)` pairs.
pub fn xa_trdyn_ptypes(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        acc
    } else {
        xa_trdyn_ptypes(tail(ps), (if pairp(head(ps)) { cons(tail(head(ps)), acc) } else { acc }))
    }
}

/// A trait record with the dyn types of its method parameters and results rewritten to nominals.
pub fn xa_trdyn_rw_trec(trec: Val, ctx: Val) -> Val {
    xa_tref_put_nth(trec, 2, xa_trdyn_rw_mrecs(nth(2, trec), ctx, None), None)
}

/// Method records with their parameter types and result rewritten.
pub fn xa_trdyn_rw_mrecs(recs: Val, ctx: Val, acc: Val) -> Val {
    if pairp(recs).is_none() {
        reverse(acc)
    } else {
        let r = head(recs);
        xa_trdyn_rw_mrecs(tail(recs), ctx, cons(
            if (pairp(r) && pairp(tail(r)) && pairp(tail(tail(r))) && pairp(tail(tail(tail(r))))) {
                xa_tref_put_nth(
                    xa_tref_put_nth(r, 2, xa_trdyn_rw_ps(nth(2, r), ctx, None), None),
                    3,
                    xa_trdyn_rw_ty(nth(3, r), ctx),
                    None
                )
            } else {
                r
            },
            acc
        ))
    }
}

/// `(param . type)` pairs with each type rewritten.
pub fn xa_trdyn_rw_ps(ps: Val, ctx: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else {
        xa_trdyn_rw_ps(tail(ps), ctx, cons(
            if pairp(head(ps)) {
                cons(head(head(ps)), xa_trdyn_rw_ty(tail(head(ps)), ctx))
            } else {
                head(ps)
            },
            acc
        ))
    }
}

/// Rewrites the dyn types inside every listed trait record that has one, so trait method signatures compare
/// against the nominal types callers use.
pub fn xa_trdyn_rw_trecs(tns: Val, ctx0: Val, ctx: Val) -> Val {
    if tns.is_none() {
        ctx
    } else {
        let tr = xa_trmp_trec(head(tns), ctx0);
        xa_trdyn_rw_trecs(tail(tns), ctx0, if (tr.is_none() || (xa_trdyn_collect_ty(xa_trdyn_trec_types(tr), None, ctx0)).is_none()) {
            ctx
        } else {
            xa_avl_put(concat("t:", head(tns)), xa_trdyn_rw_trec(tr, ctx0), ctx)
        })
    }
}

/// Collects dyn specs written in local impls' associated-type bindings (`(:type A (dyn T))`), which Pass A lowered
/// into `ctx` before `xa-trdyn-pass-a` ran.
pub fn xa_trdyn_ab_specs(notes: Val, ctx: Val, acc: Val) -> Val {
    if notes.is_none() {
        acc
    } else {
        xa_trdyn_ab_specs(tail(notes), ctx, xa_trdyn_ab_bind_specs(nth(6, head(notes)), ctx, acc))
    }
}

/// Collects dyn specs from one `(name . type)` associated-type binding list.
pub fn xa_trdyn_ab_bind_specs(bs: Val, ctx: Val, acc: Val) -> Val {
    if bs.is_none() {
        acc
    } else {
        xa_trdyn_ab_bind_specs(tail(bs), ctx, xa_trdyn_collect_ty(vec![tail(head(bs))], acc, ctx))
    }
}

/// Rewrites `(dyn ...)` inside a `(name . type)` associated-type binding list.
pub fn xa_trdyn_rw_ab_binds(bs: Val, ctx: Val, acc: Val) -> Val {
    if bs.is_none() {
        reverse(acc)
    } else {
        xa_trdyn_rw_ab_binds(tail(bs), ctx, cons(cons(head(head(bs)), xa_trdyn_rw_ty(tail(head(bs)), ctx)), acc))
    }
}

/// Rewrites associated-type bindings inside `pp:<trait>` parameterized impl records.
pub fn xa_trdyn_rw_pp_recs(recs: Val, ctx: Val, acc: Val) -> Val {
    if recs.is_none() {
        reverse(acc)
    } else {
        let rec = head(recs);
        xa_trdyn_rw_pp_recs(tail(recs), ctx, cons(
            if (nth(3, rec)).is_none() {
                rec
            } else {
                xa_tref_put_nth(rec, 3, xa_trdyn_rw_ab_binds(nth(3, rec), ctx, None), None)
            },
            acc
        ))
    }
}

/// Rewrites associated-type bindings inside `ab:`, `pp:`, `p:`, and ` ?mpimpls` entries of `ctx`.
pub fn xa_trdyn_rw_ab_all(notes: Val, ctx0: Val, ctx: Val) -> Val {
    if notes.is_none() {
        ctx
    } else {
        xa_trdyn_rw_ab_loop(notes, ctx0, ctx, None, None)
    }
}

/// Worker of `xa-trdyn-rw-ab-all` updating concrete `ab:`, parameterized `pp:`/`p:`, and ` ?mpimpls` notes.
pub fn xa_trdyn_rw_ab_loop(notes: Val, ctx0: Val, ctx: Val, ppseen: Val, nacc: Val) -> Val {
    if notes.is_none() {
        xa_avl_put(" ?mpimpls", reverse(nacc), ctx)
    } else {
        let info = head(notes);
        let bs = nth(6, info);
        if (bs.is_none() || (xa_trdyn_ab_bind_specs(bs, ctx0, None)).is_none()) {
            xa_trdyn_rw_ab_loop(tail(notes), ctx0, ctx, ppseen, cons(info, nacc))
        } else {
            let tlow = nth(0, info);
            let nbs = xa_trdyn_rw_ab_binds(bs, ctx0, None);
            let ninfo = xa_tref_put_nth(info, 6, nbs, None);
            let ivars = nth(5, info);
            if ivars.is_none() {
                let ident = xa_trmp_tuple_ident(nth(3, info));
                xa_trdyn_rw_ab_loop(tail(notes), ctx0, xa_avl_put(concat("ab:", xa_tr_k2(tlow, ident)), nbs, ctx), ppseen, cons(ninfo, nacc))
            } else {
                let p0 = head(nth(2, info));
                let ctx1 = if ((tail(nth(2, info))).is_none() && al_eq(head(p0), sym("k")) && al_truthy(&(nth(7, info)))) {
                    {
                        let pk = concat("p:", xa_tr_k2(tlow, nth(1, p0)));
                        let ph = xa_avl_get(pk, ctx);
                        if ph.is_none() {
                            ctx
                        } else {
                            xa_avl_put(pk, xa_tref_put_nth(tail(ph), 4, nbs, None), ctx)
                        }
                    }
                } else {
                    ctx
                };
                let ctx2 = if al_truthy(&(xa_sb_has_p(tlow, ppseen))) {
                    ctx1
                } else {
                    {
                        let pph = xa_avl_get(concat("pp:", tlow), ctx1);
                        if pph.is_none() {
                            ctx1
                        } else {
                            xa_avl_put(concat("pp:", tlow), xa_trdyn_rw_pp_recs(tail(pph), ctx0, None), ctx1)
                        }
                    }
                };
                xa_trdyn_rw_ab_loop(tail(notes), ctx0, ctx2, xa_avl_put(tlow, true, ppseen), cons(ninfo, nacc))
            }
        }
    }
}

/// Parsed spec `(tlow bindings)` of a dyn nominal name, recorded by Pass A under `dyn:<name>`.
pub fn xa_trdyn_nom_info(nm: Val, ctx: Val) -> Val {
    let h = xa_avl_get(concat("dyn:", nm), ctx);
    if h.is_none() {
        vec![xa_trdyn_name_trait(nm), None]
    } else {
        tail(h)
    }
}

/// Records the parsed spec of every nominal a spec list names, for Pass B.
pub fn xa_trdyn_note_noms(specs: Val, ctx: Val) -> Val {
    if specs.is_none() {
        ctx
    } else {
        let p = xa_trdyn_spec_parse_x(head(specs), ctx);
        xa_trdyn_note_noms(tail(specs), xa_avl_put(concat("dyn:", xa_trdyn_nom_name(nth(0, p), nth(2, p))), vec![nth(0, p), nth(2, p)], ctx))
    }
}

/// Effect sets a dyn nominal type carries (its effect arguments in normal form).
pub fn xa_trdyn_ty_sets(ty: Val) -> Val {
    if pairp(ty) {
        xa_tref_norm_sets(tail(ty), None, None)
    } else {
        None
    }
}

/// Display of a dyn nominal type as its source spec, `(source !fs)`.
pub fn xa_trdyn_show(ty: Val, ctx: Val) -> Val {
    let nm = xa_trdyn_ty_name(ty);
    concat("(", concat(xa_tr_trait_disp(xa_trdyn_name_trait(nm), ctx), concat(xa_trdyn_show_sets(xa_trdyn_ty_sets(ty), ""), concat(xa_trdyn_show_binds(nth(1, xa_trdyn_nom_info(nm, ctx)), ""), ")"))))
}

/// Space-led display of `(= (A) T)` bindings.
pub fn xa_trdyn_show_binds(bs: Val, acc: Val) -> Val {
    if bs.is_none() {
        acc
    } else {
        xa_trdyn_show_binds(tail(bs), concat(acc, concat(" (= (", concat(head(head(bs)), concat(") ", concat(xa_tr_ty_show(tail(head(bs))), ")"))))))
    }
}

/// Space-led display of a list of sets.
pub fn xa_trdyn_show_sets(sets: Val, acc: Val) -> Val {
    if sets.is_none() {
        acc
    } else {
        xa_trdyn_show_sets(tail(sets), concat(acc, concat(" ", xa_tref_show(head(sets)))))
    }
}

/// Tests whether an inferred receiver type is unusable for packing: unknown, `any`, open or itself dyn.
pub fn xa_trdyn_bad_recv_p(c: Val, tps: Val) -> Val {
    if c.is_none() {
        true
    } else {
        if (xa_tr_ty_key(c) == "any") {
            true
        } else {
            (if (!xa_trdyn_ty_name(c).is_none()) { true } else { xa_tr_ty_open_p(c, tps) })
        }
    }
}

/// Variance check of a pack's effect arguments against the receiver's instance effects (Section 4.4).
pub fn xa_trdyn_chk_pack_effs(teps: Val, vars: Val, eff: Val, req: Val, tdisp: Val, cshow: Val, spec: Val) -> Val {
    if (teps.is_none() || eff.is_none() || (pairp(eff).is_none() && pairp(req).is_none())) {
        true
    } else {
        let var = (if pairp(vars) { head(vars) } else { "inv" });
        let e = (if pairp(eff) { head(eff) } else { None });
        let r = (if pairp(req) { head(req) } else { None });
        if al_truthy(&(xa_tref_var_ok_p(var, e, r))) {
            xa_trdyn_chk_pack_effs(tail(teps), (if pairp(vars) { tail(vars) } else { None }), (if pairp(eff) { tail(eff) } else { None }), (if pairp(req) { tail(req) } else { None }), tdisp, cshow, spec)
        } else {
            panic!("{}", xa_tref_cat_all(
    vec![
        "Type error: pack-dyn: impl ",
        tdisp,
        " for ",
        cshow,
        " has effects ",
        xa_tref_show(e),
        " incompatible with (dyn ",
        spec,
        ") (",
        xa_tref_var_word(var),
        " effect parameter ",
        head(teps),
        ")"
    ],
    ""
));
        }
    }
}

/// Associated-type equality of a pack (Section 4.4): every binding of the spec equals the impl's own.
pub fn xa_trdyn_chk_pack_binds(binds: Val, tlow: Val, c: Val, tdisp: Val, cshow: Val, spec: Val, ctx: Val) -> Val {
    if binds.is_none() {
        true
    } else {
        let ident = xa_tr_ty_ident(c);
        let ab = (if ident.is_none() { None } else { xa_avl_get(concat("ab:", xa_tr_k2(tlow, ident)), ctx) });
        let hit0 = (if ab.is_none() { None } else { xa_trdyn_bind_of(head(head(binds)), tail(ab)) });
        let hit = (if al_truthy(&(hit0)) { hit0 } else { xa_trdyn_proj_bind(head(head(binds)), c, ctx) });
        let want = tail(head(binds));
        if (al_truthy(&(hit)) && (xa_tr_ty_key(tail(hit)) == xa_tr_ty_key(want))) {
            xa_trdyn_chk_pack_binds(tail(binds), tlow, c, tdisp, cshow, spec, ctx)
        } else {
            panic!("{}", xa_tref_cat_all(
    vec![
        "Type error: pack-dyn: impl ",
        tdisp,
        " for ",
        cshow,
        " binds ",
        head(head(binds)),
        " to ",
        (if al_truthy(&(hit)) { xa_tr_ty_show(tail(hit)) } else { "nothing" }),
        ", but (dyn ",
        spec,
        ") requires ",
        xa_tr_ty_show(want)
    ],
    ""
));
        }
    }
}

/// Binding of an associated type at receiver `c` that no concrete `ab:` record holds directly (a parameterized
/// impl's binding, or one an object-safe supertrait's impl makes): the projection `(A c)` normalized through
/// every impl, as `(name . type)`, or nil when no impl selects it.
pub fn xa_trdyn_proj_bind(aname: Val, c: Val, ctx: Val) -> Val {
    let proj = vec![string_to_symbol(aname), c];
    let nt = if al_truthy(&(xa_trat_proj_p(proj, ctx))) {
        xa_trat_normalize(proj, ctx, None)
    } else {
        proj
    };
    if (nt == proj) {
        None
    } else {
        cons(aname, nt)
    }
}

/// Name of the thunk serving slot method `m` of trait `tlow` in a pack of receiver component `comp` into nominal `nm`.
/// The thunk's first parameter has the nominal's type, so the name keys on it: the plain nominal of `tlow` keeps
/// `__xat_dyn_<t>_<c>_<m>`, and any other one (a subtrait's, or one binding associated types) is prefixed as
/// `__xat_dyn__<nominal>_<t>_<c>_<m>`. z-encoded components hold no `_` and are never empty, so the forms never meet.
pub fn xa_trdyn_thunk_name(nm: Val, tlow: Val, comp: Val, m: Val) -> Val {
    let tail_2 = concat(xa_tr_zenc(tlow), concat("_", concat(xa_tr_zenc(comp), concat("_", xa_tr_zenc(xa_tr_base_name(m))))));
    if (nm == xa_trdyn_nom_name(tlow, None)) {
        concat("__xat_dyn_", tail_2)
    } else {
        concat("__xat_dyn__", concat(xa_tr_zenc((&nm[5..nm.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)), concat("_", tail_2)))
    }
}

/// Typed thunk parameters `((p1 A1) ...)`.
pub fn xa_trdyn_thunk_ps(tys: Val, i: Val, acc: Val) -> Val {
    if tys.is_none() {
        reverse(acc)
    } else {
        xa_trdyn_thunk_ps(tail(tys), (i + 1), cons(vec![string_to_symbol(concat("__xa_dyn_p", i.to_string())), head(tys)], acc))
    }
}

/// Builds (once per unit and nominal) and rewrites the thunk of one slot: a private `def-` taking the dyn value and
/// the method's other parameters, declaring only the method's own effects under the receiver's impl, and calling the
/// receiver's impl through a `__xa_dynself` read of slot 1. A receiver the naming contract cannot spell (`xa-tr-ty-comp`
/// nil) is refused with `xa-tr-rw-bmethod`'s diagnostic instead of reaching the name encoder. `dth:<name>` records the
/// canonical key (`xa-tr-ty-key`) of the receiver the thunk was built for: two receivers whose components meet (a `_`
/// join, or a printed-form argument against a type name) would otherwise share one thunk, which calls the first
/// receiver's impl on the second one's value, so a different key fails closed as in `xa-tr-enqueue`. Returns
/// `(name . state)`.
pub fn xa_trdyn_thunk(ent: Val, c: Val, dt: Val, nm: Val, binds: Val, ctx: Val, st: Val) -> Val {
    let comp = xa_trmp_tuple_comp(vec![c], None);
    let _c = if comp.is_none() {
        panic!("{}", concat("Type error: type ", concat(xa_tr_ty_show(xa_trdyn_unmark(c)), concat(" cannot instantiate trait ", xa_tr_trait_disp(head(ent), ctx)))))
    } else {
        true
    };
    let name = xa_trdyn_thunk_name(nm, head(ent), comp, nth(0, tail(ent)));
    let key = concat("dth:", name);
    let okey = xa_tr_ty_key(c);
    let prev = xa_avl_get(key, nth(0, st));
    if ((!prev.is_none()) && (tail(prev) == okey)) {
        cons(name, st)
    } else if (!prev.is_none()) {
        panic!("{}", concat("Impl error: pack-dyn receivers ", concat(tail(prev), concat(" and ", concat(okey, concat(" both generate ", concat(name, "; rename one so the generated names stay distinct")))))));
    } else {
        let trec = xa_trmp_trec(head(ent), ctx);
        let sigma = xa_tref_mk_sigma(xa_tref_trec_eps(trec), xa_tref_inst_effs(head(ent), vec![c], ctx, 0), None);
        let fty = xa_trdyn_method_fty(ent, dt, binds, ctx, sigma);
        let ps = xa_trdyn_thunk_ps(tail(nth(1, fty)), 1, None);
        let recv = vec![
            sym("__xa_uniq"),
            None,
            vec![sym("__xa_b_vec-ref"), sym("__xa_dyn_d"), 1],
            None,
            vec![sym("quote"), vec![sym("__xa_dynself"), xa_trdyn_unmark(c), dt, c]]
        ];
        let body = cons(string_to_symbol(nth(1, tail(ent))), cons(recv, xa_tr_binder_syms(ps, None)));
        let eff = nth(3, fty);
        let tail_2 = (if al_truthy(&(xa_tref_pure_sym_p(eff))) { vec![body] } else { vec![eff, body] });
        let f = cons(
            sym("defun-local"),
            cons(
                string_to_symbol(name),
                cons(cons(vec![sym("__xa_dyn_d"), dt], ps), cons(sym("->"), cons(nth(2, fty), tail_2)))
            )
        );
        let r = xa_tr_rw_def(f, xa_parse_fn_hdr(string_to_symbol(name), "Function error"), ctx, st);
        let s0 = nth(0, nth(1, r));
        let old = xa_avl_get(" ?dynths", s0);
        cons(
            name,
            vec![
                xa_avl_put(
                    " ?dynths",
                    cons(nth(0, r), (if old.is_none() { None } else { tail(old) })),
                    xa_avl_put(key, okey, s0)
                ),
                nth(1, nth(1, r)),
                nth(2, nth(1, r))
            ]
        )
    }
}

/// Thunks of every slot-order method, returning `(names . state)`.
pub fn xa_trdyn_thunks(order: Val, c: Val, dt: Val, nm: Val, binds: Val, ctx: Val, st: Val, acc: Val) -> Val {
    if order.is_none() {
        cons(reverse(acc), st)
    } else {
        let r = xa_trdyn_thunk(head(order), c, dt, nm, binds, ctx, st);
        xa_trdyn_thunks(tail(order), c, dt, nm, binds, ctx, tail(r), cons(string_to_symbol(head(r)), acc))
    }
}

/// Every thunk definition built during Pass B, in creation order.
pub fn xa_trdyn_thunk_forms(seen: Val) -> Val {
    let h = xa_avl_get(" ?dynths", seen);
    if h.is_none() {
        None
    } else {
        reverse(tail(h))
    }
}

/// Rewrites `(pack-dyn <nominal> e)`: types the operand with Pass B's inferencer, checks the receiver's impl, its
/// effects by variance and its associated-type bindings, builds the slot thunks and lowers to
/// `(__xa_uniq nil (__xa_b_vec '|__struct_ dyn:t| e th ...) nil '(__xa_dynpack <nominal> C))`. Inside a
/// template's check copy the operand is only typed (`__xa_dynabs`); each specialization packs concretely.
pub fn xa_trdyn_rw_pack(args: Val, env: Val, tps: Val, ctx: Val, st: Val) -> Val {
    let nt = xa_trdyn_nominal(head(args), ctx);
    let nm = xa_trdyn_ty_name(nt);
    let info = xa_trdyn_nom_info(nm, ctx);
    let tlow = nth(0, info);
    let tdisp = xa_tr_trait_disp(tlow, ctx);
    let re = xa_tr_rw_expr(nth(1, args), env, xa_trmp_want_clear(tps), ctx, st);
    let c = nth(1, re);
    if (al_truthy(&(xa_tr_abs_p(tps))) && al_truthy(&(c)) && al_truthy(&(xa_tr_ty_open_p(c, tps)))) {
        let _e = xa_trmp_chk_entailed(tlow, tdisp, vec![c], tps, ctx);
        vec![
            vec![sym("__xa_uniq"), None, nth(0, re), None, vec![sym("quote"), vec![sym("__xa_dynabs"), nt]]],
            nt,
            nth(2, re)
        ]
    } else if al_truthy(&(xa_trdyn_erasable_p(c, nth(1, info), tlow, tps, ctx))) {
        xa_trdyn_rw_pack_c(nt, nm, info, tlow, tdisp, nth(0, re), xa_trdyn_mark(c), ctx, nth(2, re))
    } else if al_truthy(&(xa_trdyn_bad_recv_p(c, tps))) {
        panic!("{}", concat("Type error: pack-dyn needs a statically known receiver type for trait ", concat(tdisp, "; annotate the operand")));
    } else {
        xa_trdyn_rw_pack_c(nt, nm, info, tlow, tdisp, nth(0, re), c, ctx, nth(2, re))
    }
}

/// Tests whether a pack receiver that mentions type variables of an unconstrained generic may pack through the one
/// generic instance of a blanket impl (`xa-trdyn-mark`): outside a template's check copy, a structured receiver whose
/// trait and every supertrait resolve through a blanket impl of its constructor with no element constraint (so no
/// impl body or effect depends on its arguments), and no associated-type binding on the dyn spec (so no slot type
/// mentions them).
pub fn xa_trdyn_erasable_p(c: Val, binds: Val, tlow: Val, tps: Val, ctx: Val) -> Val {
    if al_truthy(&(c)) {
        if binds.is_none() {
            if xa_tr_abs_p(tps).is_none() {
                if pairp(c) {
                    if al_truthy(&(xa_proper_list_p(c))) {
                        if al_truthy(&(xa_tr_ty_open_p(c, tps))) {
                            if (!xa_tr_ty_head(c).is_none()) {
                                xa_trdyn_free_impls_p(cons(tlow, xa_tr_all_supers(tlow, ctx)), xa_tr_ty_head(c), ctx)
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

/// True when each trait has a blanket impl for constructor `head` whose element constraints are all empty.
pub fn xa_trdyn_free_impls_p(tls: Val, head_2: Val, ctx: Val) -> Val {
    if tls.is_none() {
        true
    } else {
        let pr = xa_avl_get(concat("p:", xa_tr_k2(head(tls), head_2)), ctx);
        if al_truthy(&(pr)) {
            if al_truthy(&(xa_trdyn_cps_free_p(nth(0, tail(pr))))) {
                xa_trdyn_free_impls_p(tail(tls), head_2, ctx)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when no `(tvar trait ...)` element constraint of a blanket impl names a trait or effect.
pub fn xa_trdyn_cps_free_p(cps: Val) -> Val {
    if cps.is_none() {
        true
    } else if (pairp(head(cps)) && tail(head(cps)).is_none()) {
        xa_trdyn_cps_free_p(tail(cps))
    } else {
        None
    }
}

/// The receiver of a free blanket impl's generic instance: every argument of the constructor application `c`
/// replaced by the marker `__xat_any`, so the instance (`xa-tr-make-spec`) keeps the impl's type variables as its
/// own header parameters instead of fixing them, and its name differs from every concrete instance.
pub fn xa_trdyn_mark(c: Val) -> Val {
    cons(head(c), xa_trdyn_marks(tail(c), None))
}

/// One `__xat_any` marker per element of a list.
pub fn xa_trdyn_marks(xs: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        acc
    } else {
        xa_trdyn_marks(tail(xs), cons(sym("__xat_any"), acc))
    }
}

/// Tests whether a type is the `__xat_any` marker.
pub fn xa_trdyn_mark_p(x: Val) -> Val {
    (symbolp(x) && ((!x.is_none()) && (string_downcase(x.to_string()) == "__xat_any")))
}

/// The checker's view of a marked receiver: each `__xat_any` argument read as gradual `any` (identity otherwise).
pub fn xa_trdyn_unmark(c: Val) -> Val {
    if (pairp(c) && al_truthy(&(xa_proper_list_p(c))) && al_truthy(&(xa_trdyn_some_mark_p(tail(c))))) {
        cons(head(c), xa_trdyn_unmarks(tail(c), None))
    } else {
        c
    }
}

/// Tests whether a list holds a `__xat_any` marker.
pub fn xa_trdyn_some_mark_p(xs: Val) -> Val {
    if pairp(xs).is_none() {
        None
    } else if al_truthy(&(xa_trdyn_mark_p(head(xs)))) {
        true
    } else {
        xa_trdyn_some_mark_p(tail(xs))
    }
}

/// Each marker of a list replaced by `any`.
pub fn xa_trdyn_unmarks(xs: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        reverse(acc)
    } else {
        xa_trdyn_unmarks(tail(xs), cons((if al_truthy(&(xa_trdyn_mark_p(head(xs)))) { sym("any") } else { head(xs) }), acc))
    }
}

/// The receiver a blanket-impl method call dispatches on: outside a check copy, a structured receiver open in
/// `tps` whose constructor's impl of `tlow` constrains no element goes to the impl's generic instance (marked);
/// any other receiver is returned unchanged.
pub fn xa_trdyn_disp_ty(dty: Val, tlow: Val, tps: Val, ctx: Val) -> Val {
    let pr = if (pairp(dty) &&
            al_truthy(&(xa_proper_list_p(dty))) &&
            xa_tr_abs_p(tps).is_none() &&
            al_truthy(&(xa_tr_ty_open_p(dty, tps))) &&
            (!xa_tr_ty_head(dty).is_none())) {
        xa_avl_get(concat("p:", xa_tr_k2(tlow, xa_tr_ty_head(dty))), ctx)
    } else {
        None
    };
    if (al_truthy(&(pr)) &&
        al_truthy(&(xa_trdyn_cps_free_p(nth(0, tail(pr))))) &&
        (xa_list_len(nth(1, tail(pr))) == xa_list_len(tail(dty)))) {
        xa_trdyn_mark(dty)
    } else {
        dty
    }
}

/// Type variables of a blanket-impl template that an instance binds to the marker (its generic header parameters).
pub fn xa_trdyn_marked_vars(tvs: Val, benv: Val, acc: Val) -> Val {
    if tvs.is_none() {
        reverse(acc)
    } else if al_truthy(&({
        let h = xa_avl_get(head(tvs), benv);
        (if al_truthy(&(h)) { xa_trdyn_mark_p(tail(h)) } else { None })
    })) {
        xa_trdyn_marked_vars(tail(tvs), benv, cons(head(tvs), acc))
    } else {
        xa_trdyn_marked_vars(tail(tvs), benv, acc)
    }
}

/// An instance substitution with each marker-bound type variable mapped to itself, so it stays generic.
pub fn xa_trdyn_unmark_env(tvs: Val, benv: Val) -> Val {
    if tvs.is_none() {
        benv
    } else if al_truthy(&({
        let h = xa_avl_get(head(tvs), benv);
        (if al_truthy(&(h)) { xa_trdyn_mark_p(tail(h)) } else { None })
    })) {
        xa_trdyn_unmark_env(tail(tvs), xa_avl_put(head(tvs), string_to_symbol(head(tvs)), benv))
    } else {
        xa_trdyn_unmark_env(tail(tvs), benv)
    }
}

/// The concrete-receiver half of `xa-trdyn-rw-pack`.
pub fn xa_trdyn_rw_pack_c(nt: Val, nm: Val, info: Val, tlow: Val, tdisp: Val, e: Val, c: Val, ctx: Val, st: Val) -> Val {
    let cshow = xa_tr_ty_show(xa_trdyn_unmark(c));
    let spec = (&(xa_trdyn_show(nt, ctx))[1..((xa_trdyn_show(nt, ctx)).len() - 1)] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    let _im = if al_truthy(&(xa_trmp_has_impl_p(tlow, vec![c], ctx, 0))) {
        true
    } else {
        xa_trmp_no_impl(tdisp, vec![c], ctx)
    };
    let trec = xa_trmp_trec(tlow, ctx);
    let eff = xa_tref_inst_effs(tlow, vec![c], ctx, 0);
    let _ef = xa_trdyn_chk_pack_effs(xa_tref_trec_eps(trec), xa_tref_trec_vars(trec), eff, xa_trdyn_ty_sets(nt), tdisp, cshow, spec);
    let _bd = xa_trdyn_chk_pack_binds(nth(1, info), tlow, c, tdisp, cshow, spec, ctx);
    let dt = xa_trdyn_nom_type(nm, xa_trdyn_render_all(eff, None));
    let tr = xa_trdyn_thunks(xa_trdyn_slot_order(tlow, ctx), c, dt, nm, nth(1, info), ctx, st, None);
    let vecf = cons(
        sym("__xa_b_vec"),
        cons(vec![sym("quote"), string_to_symbol(concat("__struct_", nm))], cons(e, head(tr)))
    );
    vec![
        vec![
            sym("__xa_uniq"),
            None,
            vecf,
            None,
            vec![
                sym("quote"),
                vec![
                    sym("__xa_dynpack"),
                    nt,
                    xa_trdyn_unmark(c),
                    (if al_truthy(&(xa_str_in_list_p("contra", xa_tref_trec_vars(trec)))) { None } else { dt })
                ]
            ]
        ],
        nt,
        tail(tr)
    ]
}

/// Index of a method in a slot order, or -1.
pub fn xa_trdyn_slot_of(m: Val, order: Val, i: Val) -> Val {
    if order.is_none() {
        -1
    } else if (nth(0, tail(head(order))) == m) {
        i
    } else {
        xa_trdyn_slot_of(m, tail(order), (i + 1))
    }
}

/// Tests whether a trait method call's receiver (its first argument type) is a dyn value.
pub fn xa_trdyn_recv_p(tys: Val) -> Val {
    if pairp(tys) {
        if (!xa_trdyn_ty_name(head(tys)).is_none()) {
            true
        } else {
            xa_trdyn_head_p(head(tys), "dyn")
        }
    } else {
        None
    }
}

/// The nominal type of a dyn spec or type, accepting both Pass A's nominal and a raw `(dyn spec)` / bare spec a
/// sibling's transported template still spells in source form.
pub fn xa_trdyn_nominal(x: Val, ctx: Val) -> Val {
    if (!xa_trdyn_ty_name(x).is_none()) {
        xa_trdyn_unref(x)
    } else if (al_truthy(&(xa_trdyn_head_p(x, "dyn"))) && pairp(tail(x))) {
        xa_trdyn_spec_type(nth(1, x), ctx)
    } else {
        xa_trdyn_spec_type(x, ctx)
    }
}

/// Rewrites a trait method call on a dyn receiver (Section 4.5):
///   (let ((__xa_dyn_r d)) (funcall (__xa_uniq nil (__xa_b_vec-ref __xa_dyn_r <2+i>) nil '(__xa_dynm <nominal> <fn-type>)) __xa_dyn_r x ...))
/// the `fn` type being the slot's method at the receiver's effect arguments. Returns `(form type state)`.
pub fn xa_trdyn_rw_call(hn: Val, args: Val, tys: Val, ctx: Val, st: Val) -> Val {
    let nt = xa_trdyn_nominal(head(tys), ctx);
    let nm = xa_trdyn_ty_name(nt);
    let info = xa_trdyn_nom_info(nm, ctx);
    let tlow = nth(0, info);
    let order = xa_trdyn_slot_order(tlow, ctx);
    let i = xa_trdyn_slot_of(hn, order, 0);
    let _i = if (i < 0) {
        panic!("{}", concat("Type error: trait method ", concat(hn, concat(" is not a method of (dyn ", concat(xa_tr_trait_disp(tlow, ctx), ")")))))
    } else {
        true
    };
    let ent = nth(i, order);
    let _ar = if (xa_list_len(args) == xa_list_len(nth(2, tail(ent)))) {
        true
    } else {
        panic!("{}", concat("Type error: trait method ", concat(hn, concat(" expects ", concat((xa_list_len(nth(2, tail(ent)))).to_string(), " arguments")))))
    };
    let sigma = if (head(ent) == tlow) {
        xa_tref_mk_sigma(xa_tref_trec_eps(xa_trmp_trec(tlow, ctx)), xa_trdyn_ty_sets(nt), None)
    } else {
        None
    };
    let fty = xa_trdyn_method_fty(ent, nt, nth(1, info), ctx, sigma);
    let callee = vec![
        sym("__xa_uniq"),
        None,
        vec![sym("__xa_b_vec-ref"), sym("__xa_dyn_r"), (i + 2)],
        None,
        vec![sym("quote"), vec![sym("__xa_dynm"), nt, fty]]
    ];
    vec![
        vec![
            sym("let"),
            vec![vec![sym("__xa_dyn_r"), head(args)]],
            cons(sym("funcall"), cons(callee, cons(sym("__xa_dyn_r"), tail(args))))
        ],
        nth(2, fty),
        st
    ]
}

/// Types a nullary variant of a generic ADT at its expected type (Wave-T20): the checker gives `(LNil)` the type
/// `(LSeq any)`, which no dyn element or claiming type parameter accepts, so a call `(C)` whose expected type is
/// `(Owner T ...)` mentioning a dyn nominal or an open type variable is wrapped in
/// `(__xa_uniq nil (C) nil '(__xa_dynnull (Owner T ...)))`. Sound because a nullary variant holds no value, so it
/// inhabits every instance. Otherwise returns the plain call's `(form type state)` built from the rewritten
/// arguments `r0`.
pub fn xa_trdyn_null_wrap(hn: Val, r0: Val, e: Val, env: Val, tps: Val, ctx: Val) -> Val {
    let r = vec![cons(head(e), nth(0, r0)), xa_tr_call_ty(hn, nth(1, r0), nth(0, r0), tps, ctx), nth(2, r0)];
    let vf = if (pairp(tail(e)) || al_truthy(&(xa_tr_env_has_p(hn, env)))) {
        None
    } else {
        xa_avl_get(concat("vf:", hn), ctx)
    };
    let w = (if vf.is_none() { None } else { xa_trmp_unopt(xa_trmp_want_get(tps)) });
    if (al_truthy(&(vf)) &&
        tail(tail(tail(vf))).is_none() &&
        pairp(head(tail(tail(vf)))) &&
        pairp(w) &&
        symbolp(head(w)) &&
        (string_downcase(head(w).to_string()) == head(tail(vf))) &&
        (xa_list_len(tail(w)) == xa_list_len(head(tail(tail(vf))))) &&
        (xa_trdyn_mentions_p(vec![w], "__xat_w")).is_none() &&
        (xa_trat_has_proj_p(w, ctx)).is_none() &&
        (al_truthy(&(xa_tr_ty_open_p(w, tps))) || al_truthy(&(xa_trdyn_has_nom_p(vec![w]))))) {
        vec![
            vec![sym("__xa_uniq"), None, nth(0, r), None, vec![sym("quote"), vec![sym("__xa_dynnull"), w]]],
            w,
            nth(2, r)
        ]
    } else {
        r
    }
}

/// The dyn marker spec `(__xa_dynpack ...)` / `(__xa_dynm ...)` / `(__xa_dynself ...)` / `(__xa_dynabs ...)` /
/// `(__xa_dynnull ...)` of a 4-slot `__xa_uniq` argument list `(nil X nil 'spec)`, or nil.
pub fn xa_trdyn_mspec(args: Val) -> Val {
    if (pairp(args) &&
        head(args).is_none() &&
        pairp(tail(args)) &&
        pairp(tail(tail(args))) &&
        (nth(2, args)).is_none() &&
        pairp(tail(tail(tail(args)))) &&
        tail(tail(tail(tail(args)))).is_none()) {
        let q = nth(3, args);
        if (al_truthy(&(xa_trdyn_head_p(q, "quote"))) &&
            pairp(tail(q)) &&
            pairp(nth(1, q)) &&
            symbolp(head(nth(1, q))) &&
            (!((head(nth(1, q))).is_none())) &&
            al_truthy(&(xa_str_in(
                string_downcase((head(nth(1, q))).to_string()),
                "__xa_dynpack",
                "__xa_dynm",
                "__xa_dynself",
                "__xa_dynabs",
                "__xa_dynnull"
            )))) {
            nth(1, q)
        } else {
            None
        }
    } else {
        None
    }
}

/// Lowercase kind of a marker spec (`"__xa_dynm"`, ...).
pub fn xa_trdyn_mkind(spec: Val) -> Val {
    string_downcase(head(spec).to_string())
}

/// Pass B's local type of a dyn marker form (the form itself is already lowered): the packed nominal, the slot's
/// `fn` type, the receiver type of a `__xa_dynself` read (its marked dispatch type when it records one), the abstract
/// nominal, or a nullary variant's expected type.
pub fn xa_trdyn_rw_marker(hd: Val, args: Val, st: Val) -> Val {
    let spec = xa_trdyn_mspec(args);
    let k = xa_trdyn_mkind(spec);
    vec![
        cons(hd, args),
        (if (k == "__xa_dynabs") { nth(1, spec) } else { (if (k == "__xa_dynm") { nth(2, spec) } else { (if ((k == "__xa_dynself") && pairp(tail(tail(tail(spec))))) { nth(3, spec) } else { nth(1, spec) }) }) }),
        st
    ]
}

/// Checker raw-type evaluation of a quoted type.
pub fn xa_trdyn_raw(rawt: Val, state: Val) -> Val {
    xa_gtyp_raw_eval(rawt, state[7], state[3], None)
}

/// Types a dyn marker in the generic checker (Section 4.5): the receiver of a pack is checked against `C` like
/// an argument (Pass B's inference is re-checked, never trusted) and the pack has its nominal type; a slot read
/// checks the dyn value against the marker's nominal and has the slot's `fn` type; a `__xa_dynself` read checks
/// the thunk's dyn parameter and has the receiver type; the wrapped vector operation itself is never evaluated.
pub fn xa_trdyn_eval_marker(args: Val, env: Val, kstk: Val, state: Val, dyn_: Val) -> Val {
    let spec = xa_trdyn_mspec(args);
    let k = xa_trdyn_mkind(spec);
    let rhs = nth(1, args);
    if (k == "__xa_dynpack") {
        xa_trdyn_eval_pack(spec, rhs, env, kstk, state, dyn_)
    } else if (k == "__xa_dynnull") {
        xa_trdyn_eval_null(spec, rhs, env, kstk, state, dyn_)
    } else if (k == "__xa_dynm") {
        xa_gtyp_cont(
            xa_trdyn_raw(nth(2, spec), state),
            env,
            kstk,
            state,
            xa_trdyn_chk_recv(nth(1, rhs), xa_trdyn_raw(nth(1, spec), state), env, state, dyn_)
        )
    } else if (k == "__xa_dynself") {
        xa_gtyp_cont(
            xa_trdyn_raw(nth(1, spec), state),
            env,
            kstk,
            state,
            xa_trdyn_chk_recv(nth(1, rhs), xa_trdyn_raw(nth(2, spec), state), env, state, dyn_)
        )
    } else {
        xa_gtyp_cont(
            xa_trdyn_raw(nth(1, spec), state),
            env,
            kstk,
            state,
            tail(xa_gtyp_eval(rhs, env, None, state, dyn_))
        )
    }
}

/// A pack in the checker: the receiver is checked against `C` in check mode (a possibly-`nil` or `any` operand is
/// refused exactly as at a typed return), and the impl's own dyn type (its instance effects) must flow into the
/// packed nominal through the metadata struct's effect variance (re-checking Pass B's variance check whenever the
/// checker can express it: it has no contravariance, so a trait with a contravariant parameter records no impl
/// type); the result is the packed nominal.
pub fn xa_trdyn_eval_pack(spec: Val, rhs: Val, env: Val, kstk: Val, state: Val, dyn_: Val) -> Val {
    let nt = xa_trdyn_raw(nth(1, spec), state);
    let d1 = xa_gtyp_chk_loop(vec![vec![nth(2, rhs), env, xa_trdyn_raw(nth(2, spec), state)]], state, dyn_);
    let dt = (if (xa_nth_safe(3, spec)).is_none() { nt } else { xa_trdyn_raw(nth(3, spec), state) });
    let ur = xa_gtyp_unify_one(dt, nt, d1);
    if al_truthy(&(head(ur))) {
        xa_gtyp_cont(nt, env, kstk, state, tail(ur))
    } else {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": pack-dyn: the receiver's dyn type ", concat(xa_gtyp_fmt_eval(dt, head(d1), None), concat(" does not flow into ", xa_gtyp_fmt_eval(nt, head(d1), None)))))));
    }
}

/// A `__xa_dynnull` marker in the checker: the call is typed as usual, then re-checked to be an unshadowed nullary
/// variant of the ADT the recorded type applies (`xa-trdyn-null-ok-p`); only then does it take the recorded type,
/// so a marker on anything else keeps the call's own type and the ordinary checks apply.
pub fn xa_trdyn_eval_null(spec: Val, rhs: Val, env: Val, kstk: Val, state: Val, dyn_: Val) -> Val {
    let r = xa_gtyp_eval(rhs, env, None, state, dyn_);
    let dt = xa_trdyn_raw(nth(1, spec), state);
    let ct = xa_gtyp_deref(head(r), head(tail(r)));
    xa_gtyp_cont(
        (if al_truthy(&(xa_trdyn_null_ok_p(rhs, ct, dt, env, state))) { dt } else { head(r) }),
        env,
        kstk,
        state,
        tail(r)
    )
}

/// Tests whether `rhs` is a call `(C)`, `C` not lexically bound, whose checker type `ct` and the recorded type `dt`
/// are instances of one ADT and whose callee is that ADT's generated nullary constructor: no parameters and the
/// single body form `(__xa_vec_lit k)` (a tag-only vector no source can spell), `k` a tag of the same ADT. A user
/// definition replacing the constructor's name never matches. With no local body for `C` (none, or the body-less record
/// of an extern), a sibling unit's constructor qualifies when its interface stub carried that generated body
/// (`" ?xnull:<C>"`, `xa-xif-record-xnull`).
pub fn xa_trdyn_null_ok_p(rhs: Val, ct: Val, dt: Val, env: Val, state: Val) -> Val {
    let tname = if (pairp(dt) && (head(dt) == "g") && pairp(tail(dt)) && stringp(nth(1, dt))) {
        nth(1, dt)
    } else {
        None
    };
    if al_truthy(&(tname)) {
        if pairp(rhs) {
            if symbolp(head(rhs)) {
                if (!head(rhs).is_none()) {
                    if tail(rhs).is_none() {
                        if (xa_avl_get(head(rhs).to_string(), head(env))).is_none() {
                            if ((ct == concat("struct:", tname)) || (pairp(ct) && (head(ct) == "g") && (nth(1, ct) == tname))) {
                                {
                                    let frec = (if state[1].is_none() { None } else { state[1].get(head(rhs).to_string()) });
                                    if (frec.is_none() || (pairp(frec) && (xa_list_len(frec) == 4) && (nth(3, frec)).is_none())) {
                                        xa_trdyn_null_xctor_p(head(rhs).to_string(), tname, state[3])
                                    } else {
                                        xa_trdyn_null_ctor_p(frec, tname, state[3])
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
        } else {
            None
        }
    } else {
        None
    }
}

/// Tests whether a sibling interface proved `nm` a generated nullary constructor whose tag belongs to ADT `tname`.
pub fn xa_trdyn_null_xctor_p(nm: Val, tname: Val, st0: Val) -> Val {
    let k = xa_sb_get_val(concat(" ?xnull:", string_downcase(nm)), st0);
    (
        numberp(k) &&
        (xa_sb_get_val(concat("datatag:", k.to_string()), st0) == concat("struct:", tname))
    )
}

/// Tests whether a function record `(idx n params body)` is a generated nullary constructor of ADT `tname`.
pub fn xa_trdyn_null_ctor_p(frec: Val, tname: Val, st0: Val) -> Val {
    let b = if (pairp(frec) &&
            (xa_list_len(frec) == 4) &&
            (nth(2, frec)).is_none() &&
            pairp(nth(3, frec)) &&
            (tail(nth(3, frec))).is_none()) {
        head(nth(3, frec))
    } else {
        None
    };
    (
        pairp(b) &&
        (
            symbolp(head(b)) &&
            (
                (head(b).to_string() == "__xa_vec_lit") &&
                (
                    pairp(tail(b)) &&
                    (
                        tail(tail(b)).is_none() &&
                        (
                            numberp(nth(1, b)) &&
                            (
                                (!(f64p(nth(1, b)))) &&
                                (xa_sb_get_val(concat("datatag:", (nth(1, b)).to_string()), st0) == concat("struct:", tname))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Checks a marker's receiver expression against the type the marker records, like an argument against a
/// parameter: its static type must unify with the expected one (an unknown type is absorbed). Returns the state.
pub fn xa_trdyn_chk_recv(e: Val, exp: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let r = xa_gtyp_eval(e, env, None, state, dyn_);
    let ur = xa_gtyp_unify_one(head(r), exp, tail(r));
    if al_truthy(&(head(ur))) {
        tail(ur)
    } else {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": expected ", concat(xa_gtyp_fmt_eval(exp, head(tail(r)), None), concat(", got ", xa_gtyp_fmt_eval(head(r), head(tail(r)), None)))))));
    }
}

/// Dyn nominal name of a checker type (`"struct: dyn:t"` or `("g" " dyn:t" ...)`), or nil.
pub fn xa_trdyn_cty_name(t0: Val) -> Val {
    if (stringp(t0) &&
        (t0.len() > 12) &&
        ((&t0[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "struct:") &&
        al_truthy(&(xa_trdyn_name_p((&t0[7..t0.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))) {
        (&t0[7..t0.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else if (pairp(t0) && (head(t0) == "g") && pairp(tail(t0)) && al_truthy(&(xa_trdyn_name_p(nth(1, t0))))) {
        nth(1, t0)
    } else {
        None
    }
}

/// Dyn nominal name inside a checker type, looking through closed unions `("or" (m ...))`, join unions
/// `("ja" (m ...))`, two-sided joins `("u" a b)` and optionals `("?" t)` (bounded walk), or nil.
pub fn xa_trdyn_cty_find(stk: Val, n: Val) -> Val {
    if (stk.is_none() || (n > 256)) {
        None
    } else if (!xa_trdyn_cty_name(head(stk)).is_none()) {
        xa_trdyn_cty_name(head(stk))
    } else if (pairp(head(stk)) &&
        al_truthy(&(xa_str_in(head(head(stk)), "or", "ja"))) &&
        pairp(tail(head(stk))) &&
        pairp(nth(1, head(stk)))) {
        xa_trdyn_cty_find(xa_append_fast(nth(1, head(stk)), tail(stk)), (n + 1))
    } else if (pairp(head(stk)) && al_truthy(&(xa_str_in(head(head(stk)), "u", "?")))) {
        xa_trdyn_cty_find(xa_append_fast(tail(head(stk)), tail(stk)), (n + 1))
    } else {
        xa_trdyn_cty_find(tail(stk), (n + 1))
    }
}

/// Opacity (Section 4.4): fails when a vector read, write or comparison receives a dyn value.
pub fn xa_trdyn_opaque_chk(hn: Val, t0: Val, state: Val) -> Val {
    let nm = xa_trdyn_cty_find(vec![t0], 0);
    if nm.is_none() {
        true
    } else {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": dyn values are opaque; call a trait method of ", xa_trdyn_name_trait(nm)))));
    }
}

/// Opacity over a builtin call (Section 4.4, Decision B11): structural readers, comparisons and hashing reject a
/// dyn value in any argument, keyed collection operations in their target or key position, and a `map` literal
/// in a key position; storing a dyn value (a list or vector element, a map value) and passing it stay legal.
pub fn xa_trdyn_bi_opaque(hn: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    if al_truthy(&(xa_str_in(
        hn,
        "at",
        "vec-ref",
        "elt",
        "nth",
        "len",
        "vec-len",
        "length",
        "equal",
        "eq",
        "=",
        "hash",
        "vec->list",
        "vec-slice",
        "vec-sub",
        "vec-append",
        "vec-take",
        "vec-drop",
        "vec-tail",
        "vec-copy",
        "vec-concat",
        "pvec-ref",
        "pvec-get",
        "pvec-get-or",
        "pvec-len",
        "slice",
        "sub",
        "car",
        "cdr",
        "first",
        "rest",
        "reverse",
        "string-length",
        "aref"
    ))) {
        xa_trdyn_opaque_args(hn, arg_vals, state, dyn_, 0, 1000)
    } else if al_truthy(&(xa_str_in(
        hn,
        "put",
        "get",
        "get-or",
        "map-get",
        "map-get-or",
        "map-put",
        "has",
        "map-has",
        "del",
        "map-del",
        "vec-set",
        "vec-get-or"
    ))) {
        xa_trdyn_opaque_args(hn, arg_vals, state, dyn_, 0, 2)
    } else if al_truthy(&(xa_str_in(hn, "vec-push", "pvec-push", "pvec-set"))) {
        xa_trdyn_opaque_args(hn, arg_vals, state, dyn_, 0, 1)
    } else if (hn == "pmap-vec") {
        if (pairp(arg_vals) && pairp(tail(arg_vals))) {
            xa_trdyn_opaque_chk(hn, xa_gtyp_deref_raw(nth(1, arg_vals), head(dyn_)), state)
        } else {
            true
        }
    } else if (hn == "pfold") {
        if (pairp(arg_vals) &&
            pairp(tail(arg_vals)) &&
            pairp(tail(tail(arg_vals))) &&
            pairp(tail(tail(tail(arg_vals))))) {
            xa_trdyn_opaque_chk(hn, xa_gtyp_deref_raw(nth(3, arg_vals), head(dyn_)), state)
        } else {
            true
        }
    } else if (hn == "map") {
        xa_trdyn_opaque_keys(hn, arg_vals, state, dyn_)
    } else {
        true
    }
}

/// Opacity check of argument positions `i` up to (not including) `lim`.
pub fn xa_trdyn_opaque_args(hn: Val, vals: Val, state: Val, dyn_: Val, i: Val, lim: Val) -> Val {
    if (pairp(vals).is_none() || (i >= lim)) {
        true
    } else {
        let _c = xa_trdyn_opaque_chk(hn, xa_gtyp_deref_raw(head(vals), head(dyn_)), state);
        xa_trdyn_opaque_args(hn, tail(vals), state, dyn_, (i + 1), lim)
    }
}

/// Opacity check of the key positions (even indices) of a `map` literal.
pub fn xa_trdyn_opaque_keys(hn: Val, vals: Val, state: Val, dyn_: Val) -> Val {
    if pairp(vals).is_none() {
        true
    } else {
        let _c = xa_trdyn_opaque_chk(hn, xa_gtyp_deref_raw(head(vals), head(dyn_)), state);
        xa_trdyn_opaque_keys(hn, (if pairp(tail(vals)) { tail(tail(vals)) } else { None }), state, dyn_)
    }
}

/// `equal` / `eq` over two argument types: fails on a dyn operand, else answers the builtin's `bool`.
pub fn xa_trdyn_eq_chk(arg_vals: Val, state: Val, res: Val) -> Val {
    let _a = xa_trdyn_opaque_chk("equal", head(arg_vals), state);
    let _b = xa_trdyn_opaque_chk("equal", nth(1, arg_vals), state);
    res
}

/// Tests whether an escaping function is a dyn thunk (Section 4.5): taken only by a pack, effect-tracked through
/// the dyn type, so it needs no `!dyn`; an effectful one still sets the module's escape flag.
pub fn xa_trdyn_thunk_fn_p(nm: Val) -> Val {
    (
        stringp(nm) &&
        (
            (nm.len() > 10) &&
            ((&nm[0..10] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xat_dyn_")
        )
    )
}

/// Escaping functions minus the dyn thunks: a pack does not inherit its thunks' effects (each dyn call is
/// charged them through the dyn type instead).
pub fn xa_trdyn_drop_thunks(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_trdyn_thunk_fn_p(head(xs)))) {
        xa_trdyn_drop_thunks(tail(xs), acc)
    } else {
        xa_trdyn_drop_thunks(tail(xs), cons(head(xs), acc))
    }
}

/// The dyn thunks among escaping function names.
pub fn xa_trdyn_keep_thunks(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_trdyn_thunk_fn_p(head(xs)))) {
        xa_trdyn_keep_thunks(tail(xs), cons(head(xs), acc))
    } else {
        xa_trdyn_keep_thunks(tail(xs), acc)
    }
}

/// Tests whether a dynamic call target is a `__xa_dynm` slot read (an effect-tracked call charged the method's
/// effects by the checker, never a pure indirect call).
pub fn xa_trdyn_dynm_callee_p(e: Val) -> Val {
    (
        pairp(e) &&
        (
            symbolp(head(e)) &&
            (
                (head(e).to_string() == "__xa_uniq") &&
                (
                    (!xa_trdyn_mspec(tail(e)).is_none()) &&
                    (xa_trdyn_mkind(xa_trdyn_mspec(tail(e))) == "__xa_dynm")
                )
            )
        )
    )
}

/// A sibling's signature stub with every dyn type rewritten to this unit's nominal, as `(stub . mod)`: the trait
/// comes from the sibling's seeded metadata, and a nominal this unit has not declared itself gets its
/// metadata-only struct registered here (the struct is never published, so each importer synthesizes its own;
/// layout and slot order depend only on the trait, so values cross units unchanged).
pub fn xa_trdyn_stub_fix(stub: Val, ifm: Val, mod_: Val) -> Val {
    if (xa_trdyn_collect(vec![stub], None, sym("all"))).is_none() {
        cons(stub, mod_)
    } else {
        let ctx = xa_tr_seed_ctx(ifm, None);
        let specs = xa_trdyn_collect(vec![stub], None, ctx);
        cons(xa_trdyn_rw(stub, ctx), xa_trdyn_reg_structs(specs, ctx, mod_))
    }
}

/// Registers the metadata-only struct of each spec's nominal unless the module's type table already has it.
pub fn xa_trdyn_reg_structs(specs: Val, ctx: Val, mod_: Val) -> Val {
    if specs.is_none() {
        mod_
    } else {
        let p = xa_trdyn_spec_parse_x(head(specs), ctx);
        let nm = xa_trdyn_nom_name(nth(0, p), nth(2, p));
        let tt = xa_cmod_typtbl(mod_);
        let st = (if tt.is_none() { None } else { head(tail(tt)) });
        let have = xa_sb_get_val(concat("struct:", nm), st);
        xa_trdyn_reg_structs(tail(specs), ctx, if al_truthy(&(have)) {
            mod_
        } else {
            xa_scan_pre_struct_meta(xa_trdyn_struct_meta(nth(0, p), nth(2, p), nm, ctx), mod_)
        })
    }
}

/// Rewrites the dyn types that expanding a sibling's type aliases exposed (Pass A ran before the seeded aliases
/// were expanded), prepending the metadata struct of every nominal the unit did not already declare.
pub fn xa_trdyn_post_alias(forms: Val, ctx: Val) -> Val {
    let specs = (if ctx.is_none() { None } else { xa_trdyn_collect(vec![forms], None, ctx) });
    if specs.is_none() {
        forms
    } else {
        let mr = xa_trdyn_metas(reverse(specs), ctx, xa_trdyn_declared(forms, None), None);
        xa_append_fast(tail(mr), xa_trdyn_rw(forms, ctx))
    }
}

/// Names of the dyn metadata structs a form list already declares, as an AVL set.
pub fn xa_trdyn_declared(forms: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        acc
    } else if (al_truthy(&(xa_trdyn_head_p(head(forms), "__xa_struct_meta"))) &&
        al_truthy(&(xa_trdyn_name_p(xa_nth_safe(1, head(forms)))))) {
        xa_trdyn_declared(tail(forms), xa_avl_put(nth(1, head(forms)), true, acc))
    } else {
        xa_trdyn_declared(tail(forms), acc)
    }
}

/// A published signature with every dyn type's effect arguments in normal form (sorted, de-duplicated capability
/// lists, `!pure` written explicitly), so equal dyn types print identically in XIF1 (Section 9.1).
pub fn xa_trdyn_canon(x: Val) -> Val {
    if pairp(x).is_none() {
        x
    } else if al_truthy(&(xa_trdyn_head_p(x, "quote"))) {
        x
    } else if (al_truthy(&(xa_trdyn_head_p(x, "dyn"))) &&
        pairp(tail(x)) &&
        tail(tail(x)).is_none() &&
        pairp(nth(1, x)) &&
        symbolp(head(nth(1, x)))) {
        vec![head(x), cons(head(nth(1, x)), xa_trdyn_canon_args(tail(nth(1, x)), None))]
    } else {
        xa_trdyn_canon_elems(x, None)
    }
}

/// `xa-trdyn-canon` over each element of a list.
pub fn xa_trdyn_canon_elems(xs: Val, acc: Val) -> Val {
    if pairp(xs) {
        xa_trdyn_canon_elems(tail(xs), cons(xa_trdyn_canon1(head(xs)), acc))
    } else {
        xa_rev_prepend(acc, xs)
    }
}

/// Indirection keeping `xa-trdyn-canon` free of non-tail direct self-recursion.
pub fn xa_trdyn_canon1(x: Val) -> Val {
    xa_trdyn_canon(x)
}

/// Normal-form effect arguments of a dyn spec (bindings kept as written).
pub fn xa_trdyn_canon_args(xs: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_tref_effarg_p(head(xs)))) {
        xa_trdyn_canon_args(tail(xs), cons(
            {
                let n = xa_tref_norm(head(xs), None);
                if n.is_none() {
                    sym("!pure")
                } else {
                    xa_tref_render(n)
                }
            },
            acc
        ))
    } else {
        xa_trdyn_canon_args(tail(xs), cons(head(xs), acc))
    }
}

/// Fails on a `(: x (dyn T))` type pattern: a dyn value's effect arguments are erased at run time, so no runtime
/// test can tell `(dyn (T !io))` from `(dyn (T !pure))`; dispatch through a trait method instead.
pub fn xa_trdyn_pat_untestable(nm: Val) -> Val {
    panic!("{}", concat("Match error: type pattern cannot test (dyn ", concat(xa_trdyn_name_trait(nm), "); call a trait method instead")));
}

/// Tests whether a typed-match pattern member would take a dyn scrutinee member apart as a vector (Section 4.4
/// opacity): a `vec` / `tuple` pattern against a dyn member.
pub fn xa_trdyn_mty_opaque_p(tm: Val, m: Val) -> Val {
    if (!((xa_trdyn_cty_find(vec![m], 0)).is_none())) {
        al_or(
            (if stringp(tm) { xa_str_in(tm, "vec", "tuple", "vector") } else { None }),
            || if pairp(tm) {
                (if (head(tm) == "g") { xa_str_in(nth(1, tm), "vec", "tuple", "vector") } else { None })
            } else {
                None
            }
        )
    } else {
        None
    }
}

/// Trait of the dyn nominal inside a checker member, for diagnostics.
pub fn xa_trdyn_mty_trait(m: Val) -> Val {
    let nm = xa_trdyn_cty_find(vec![m], 0);
    if nm.is_none() {
        "?"
    } else {
        xa_trdyn_name_trait(nm)
    }
}

