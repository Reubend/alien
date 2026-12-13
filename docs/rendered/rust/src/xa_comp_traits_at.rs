// [Alien pure view (rust) | 115 fns, 0 structs | 0 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored

/// Prefix of every synthetic rigid parameter a projection over template variables becomes in a check copy.
pub fn xa_trat_skolem_pfx() -> Val {
    "__xat_at_"
}

/// Tests whether a type expression is a projection: a list headed by a declared associated type name.
pub fn xa_trat_proj_p(x: Val, ctx: Val) -> Val {
    if pairp(x) {
        if symbolp(head(x)) {
            if (!head(x).is_none()) {
                xa_sb_has_p(concat("at:", string_downcase(head(x).to_string())), ctx)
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

/// Owning trait of an associated type name, or nil.
pub fn xa_trat_owner(alow: Val, ctx: Val) -> Val {
    let h = xa_avl_get(concat("at:", alow), ctx);
    if h.is_none() {
        None
    } else {
        tail(h)
    }
}

/// Registers each associated type of a trait in the program-wide member namespace.
pub fn xa_trat_add_names(assocs: Val, tlow: Val, ctx: Val) -> Val {
    if pairp(assocs).is_none() {
        ctx
    } else {
        xa_trat_add_names(tail(assocs), tlow, xa_avl_put(" ?hasat", true, xa_avl_put(concat("at:", head(head(assocs))), tlow, ctx)))
    }
}

/// Validates the bounds of an associated type declaration: single-parameter traits already declared.
pub fn xa_trat_bounds(xs: Val, adisp: Val, disp: Val, ctx: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (
        pairp(xs) &&
        (symbolp(head(xs)) && ((!head(xs).is_none()) && xa_trmp_kw_p(head(xs)).is_none()))
    ).is_none() {
        panic!("{}", concat("Trait error: malformed bound of associated type ", concat(adisp, concat(" in trait ", disp))));
    } else {
        let blow = string_downcase(head(xs).to_string());
        let br = xa_trmp_trec(blow, ctx);
        if (br.is_none() && al_truthy(&(xa_sb_has_p(" ?iface", ctx)))) {
            xa_trat_bounds(tail(xs), adisp, disp, ctx, cons(blow, acc))
        } else if br.is_none() {
            panic!("{}", concat("Trait error: unknown trait ", concat(head(xs).to_string(), concat(" bounding associated type ", adisp))));
        } else {
            let _a = xa_trmp_chk_arity(head(xs).to_string(), xa_trmp_trec_n(br), 1);
            xa_trat_bounds(tail(xs), adisp, disp, ctx, cons(blow, acc))
        }
    }
}

/// Diagnostic for an associated type name that collides with another declaration.
pub fn xa_trat_collide(adisp: Val, disp: Val, what: Val) -> Val {
    panic!("{}", concat("Trait error: associated type ", concat(adisp, concat(" of trait ", concat(disp, concat(" collides with ", what))))));
}

/// Validates the name of one associated type against the Section 3.2 namespace rule.
pub fn xa_trat_chk_name(nm: Val, adisp: Val, disp: Val, tps: Val, ctx: Val, seen: Val) -> Val {
    let base = xa_tr_base_name(nm);
    let mh = xa_avl_get(concat("m:", nm), ctx);
    let ah = xa_avl_get(concat("at:", nm), ctx);
    if (xa_tr_qual_name_ok_p(nm).is_none() ||
        al_truthy(&(xa_tr_reserved_name_p(nm))) ||
        (al_at(adisp, 0) == 33)) {
        panic!("{}", concat("Trait error: invalid associated type name ", concat(adisp, concat(" in trait ", disp))));
    } else if (al_truthy(&(xa_prim_type_name_p(base))) || (base == "record")) {
        xa_trat_collide(adisp, disp, concat("builtin type ", base))
    } else if al_truthy(&(xa_str_in_list_p(nm, tps))) {
        xa_trat_collide(adisp, disp, concat("type parameter ", nm))
    } else if (al_truthy(&(xa_sb_has_p(concat("ty:", nm), ctx))) ||
        al_truthy(&(xa_sb_has_p(concat("tya:", nm), ctx)))) {
        xa_trat_collide(adisp, disp, concat("type ", nm))
    } else if (!mh.is_none()) {
        xa_trat_collide(adisp, disp, concat("trait ", tail(mh)))
    } else if (!ah.is_none()) {
        xa_trat_collide(adisp, disp, concat("trait ", tail(ah)))
    } else if al_truthy(&(xa_sb_has_p(nm, seen))) {
        panic!("{}", concat("Trait error: duplicate associated type ", concat(adisp, concat(" in trait ", disp))));
    } else {
        true
    }
}

/// Validates every `(:type Name Bound ...)` entry of a trait into `((name-low disp (bound-low ...)) ...)`.
pub fn xa_trat_parse_decls(es: Val, disp: Val, tlow: Val, tps: Val, ctx: Val, seen: Val, acc: Val) -> Val {
    if pairp(es).is_none() {
        reverse(acc)
    } else {
        let e = head(es);
        let _sh = if (al_truthy(&(xa_proper_list_p(e))) &&
                pairp(tail(e)) &&
                symbolp(nth(1, e)) &&
                (!((nth(1, e)).is_none())) &&
                (xa_trmp_kw_p(nth(1, e))).is_none() &&
                (xa_decl_name_bad_p(nth(1, e))).is_none()) {
            true
        } else {
            panic!("{}", concat("Trait error: malformed associated type declaration ", concat(format_sexp(e), concat(" in trait ", disp))))
        };
        let adisp = (nth(1, e)).to_string();
        let nm = string_downcase(adisp);
        let _n = xa_trat_chk_name(nm, adisp, disp, tps, ctx, seen);
        let bs = xa_trat_bounds(tail(tail(e)), adisp, disp, ctx, None);
        xa_trat_parse_decls(tail(es), disp, tlow, tps, ctx, xa_avl_put(nm, true, seen), cons(vec![nm, adisp, bs], acc))
    }
}

/// Replacement map of the bare associated type names of a trait (`elem` -> `(Elem a b)`) when `binds` is nil, or
/// of an impl's bindings (`elem` -> its bound type) otherwise.
pub fn xa_trat_bare_env(assocs: Val, tps: Val, binds: Val, acc: Val) -> Val {
    if pairp(assocs).is_none() {
        acc
    } else {
        let a = head(assocs);
        let rep = if binds.is_none() {
            cons(string_to_symbol(nth(1, a)), xa_tr_syms(tps, None))
        } else {
            xa_trat_bind_of(head(a), binds)
        };
        xa_trat_bare_env(tail(assocs), tps, binds, (if rep.is_none() { acc } else { xa_avl_put(head(a), rep, acc) }))
    }
}

/// Bound type of one associated type in an impl's `((name . type) ...)` bindings, or nil.
pub fn xa_trat_bind_of(nm: Val, binds: Val) -> Val {
    if pairp(binds).is_none() {
        None
    } else if (nm == head(head(binds))) {
        tail(head(binds))
    } else {
        xa_trat_bind_of(nm, tail(binds))
    }
}

/// Rewrites the bare associated type names of a type expression through `env`, leaving the head of an explicit
/// projection in place so `(Elem c)` stays a projection.
pub fn xa_trat_bare_ty(ty: Val, env: Val) -> Val {
    if ty.is_none() {
        ty
    } else if symbolp(ty) {
        let h = xa_avl_get(string_downcase(ty.to_string()), env);
        if h.is_none() {
            ty
        } else {
            tail(h)
        }
    } else if (pairp(ty) &&
        symbolp(head(ty)) &&
        (!head(ty).is_none()) &&
        al_truthy(&(xa_sb_has_p(string_downcase(head(ty).to_string()), env)))) {
        cons(head(ty), xa_trat_bare_list(tail(ty), env, None))
    } else if pairp(ty) {
        xa_trat_bare_list(ty, env, None)
    } else {
        ty
    }
}

/// Spine walk of `xa-trat-bare-ty`, preserving a dotted tail.
pub fn xa_trat_bare_list(xs: Val, env: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs).is_none() {
        xa_tr_rev_onto(acc, xa_trat_bare_ty1(xs, env))
    } else {
        xa_trat_bare_list(tail(xs), env, cons(xa_trat_bare_ty1(head(xs), env), acc))
    }
}

/// Indirection keeping `xa-trat-bare-ty` free of non-tail direct self-recursion.
pub fn xa_trat_bare_ty1(ty: Val, env: Val) -> Val {
    xa_trat_bare_ty(ty, env)
}

/// Rewrites bare associated type names inside the method entries of a trait (`binds` nil) or the method
/// definitions of an impl: signature types directly, and the type annotations of a default body through the
/// `xa-tr-dm-subst` walker in its environment mode.
pub fn xa_trat_expand_bare_ms(ms: Val, assocs: Val, tps: Val, binds: Val) -> Val {
    let env = xa_trat_bare_env(assocs, tps, binds, None);
    if env.is_none() {
        ms
    } else {
        xa_trat_bare_ms_loop(ms, env, None)
    }
}

/// Rewrites each method entry of `xa-trat-expand-bare-ms`.
pub fn xa_trat_bare_ms_loop(ms: Val, env: Val, acc: Val) -> Val {
    if pairp(ms).is_none() {
        reverse(acc)
    } else {
        xa_trat_bare_ms_loop(tail(ms), env, cons(xa_trat_bare_entry(head(ms), env), acc))
    }
}

/// Rewrites one method entry: `(def m params -> R body ...)` (default or impl method) or `(m params -> R ...)`.
pub fn xa_trat_bare_entry(m: Val, env: Val) -> Val {
    if (if pairp(m) {
        (if al_truthy(&(xa_proper_list_p(m))) { (symbolp(head(m)) && pairp(tail(m))) } else { None })
    } else {
        None
    }).is_none() {
        m
    } else if (al_truthy(&(xa_str_in(xa_tr_base_name(string_downcase(head(m).to_string())), "def", "defun"))) &&
        pairp(tail(tail(m)))) {
        cons(head(m), cons(nth(1, m), xa_trat_bare_sig(tail(tail(m)), env, true)))
    } else {
        cons(head(m), xa_trat_bare_sig(tail(m), env, None))
    }
}

/// Rewrites `(params -> R rest ...)`: parameter types, the return type and, with `body`, the rest through the
/// annotation walker; without it the rest (effects and contracts) is kept.
pub fn xa_trat_bare_sig(xs: Val, env: Val, body: Val) -> Val {
    let ps = head(xs);
    let nps = if al_truthy(&(xa_proper_list_p(ps))) {
        xa_tr_dm_binders(ps, None, xa_avl_put(" ?bare", env, None), None)
    } else {
        ps
    };
    let rest = tail(xs);
    if (pairp(rest) && symbolp(head(rest)) && (head(rest).to_string() == "->") && pairp(tail(rest))) {
        cons(
            nps,
            cons(
                head(rest),
                cons(
                    xa_trat_bare_ty(nth(1, rest), env),
                    if al_truthy(&(body)) {
                        xa_tr_dm_subst(tail(tail(rest)), None, xa_avl_put(" ?bare", env, None))
                    } else {
                        tail(tail(rest))
                    }
                )
            )
        )
    } else {
        cons(
            nps,
            if al_truthy(&(body)) {
                xa_tr_dm_subst(rest, None, xa_avl_put(" ?bare", env, None))
            } else {
                rest
            }
        )
    }
}

/// The declaration of the associated type a binding names (matched by base name, so a module-qualified trait's
/// `m/elem` and an impl's bare `Elem` agree), or nil.
pub fn xa_trat_find_decl(nm: Val, assocs: Val) -> Val {
    if assocs.is_none() {
        None
    } else if (xa_tr_base_name(head(head(assocs))) == xa_tr_base_name(nm)) {
        head(assocs)
    } else {
        xa_trat_find_decl(nm, tail(assocs))
    }
}

/// Validates every `(:type Name T)` entry of an impl into `((name-low . T) ...)`: each associated type of the trait
/// bound exactly once, by a closed type over the impl's own variables (Section 3.3).
pub fn xa_trat_parse_bindings(es: Val, trec: Val, tdisp: Val, tydisp: Val, ivs: Val, ctx: Val, acc: Val) -> Val {
    if pairp(es).is_none() {
        xa_trat_chk_all_bound(xa_trmp_trec_assocs(trec), acc, tdisp, tydisp)
    } else {
        let e = head(es);
        let _sh = if (al_truthy(&(xa_proper_list_p(e))) &&
                (xa_list_len(e) == 3) &&
                symbolp(nth(1, e)) &&
                (!((nth(1, e)).is_none()))) {
            true
        } else {
            panic!("{}", concat("Impl error: malformed associated type binding ", concat(format_sexp(e), concat(" in impl of trait ", concat(tdisp, concat(" for ", tydisp))))))
        };
        let d = xa_trat_find_decl(string_downcase((nth(1, e)).to_string()), xa_trmp_trec_assocs(trec));
        let _k = if d.is_none() {
            panic!("{}", concat("Impl error: trait ", concat(tdisp, concat(" has no associated type ", (nth(1, e)).to_string()))))
        } else {
            true
        };
        let _dup = if (xa_trat_bind_of(head(d), acc)).is_none() {
            true
        } else {
            panic!("{}", concat("Impl error: duplicate binding of associated type ", concat(nth(1, d), concat(" in impl of trait ", concat(tdisp, concat(" for ", tydisp))))))
        };
        let ty = xa_tr_exp_ty(nth(2, e), ivs, ctx);
        let _v = xa_trat_chk_binding(nth(2, e), nth(1, d), ivs, ctx);
        let _ve = xa_trat_chk_binding(ty, nth(1, d), ivs, ctx);
        xa_trat_parse_bindings(tail(es), trec, tdisp, tydisp, ivs, ctx, cons(cons(head(d), ty), acc))
    }
}

/// Fails when an impl leaves an associated type of its trait unbound.
pub fn xa_trat_chk_all_bound(assocs: Val, binds: Val, tdisp: Val, tydisp: Val) -> Val {
    if assocs.is_none() {
        reverse(binds)
    } else if (xa_trat_bind_of(head(head(assocs)), binds)).is_none() {
        panic!("{}", concat("Impl error: impl of trait ", concat(tdisp, concat(" for ", concat(tydisp, concat(" does not bind associated type ", nth(1, head(assocs))))))));
    } else {
        xa_trat_chk_all_bound(tail(assocs), binds, tdisp, tydisp)
    }
}

/// Tests whether a type alias name is a refinement alias `(type Port (i64 p pred))`.
pub fn xa_trat_refined_alias_p(nm: Val, ctx: Val) -> Val {
    let h = xa_avl_get(concat("tyar:", nm), ctx);
    (if al_truthy(&(h)) { tail(h) } else { None })
}

/// Validates the shape of one associated type binding: no uniqueness annotation, no effect, length or row
/// variable the impl does not declare (it declares none), and no refined alias.
pub fn xa_trat_chk_binding(ty: Val, adisp: Val, ivs: Val, ctx: Val) -> Val {
    xa_trat_chk_bind_loop(vec![ty], ty, adisp, ivs, ctx)
}

/// Diagnostic for a binding naming an undeclared variable.
pub fn xa_trat_undeclared(whole: Val, x: Val) -> Val {
    panic!("{}", concat("Type error: associated type binding ", concat(format_sexp(whole), concat(" names undeclared variable ", x.to_string()))));
}

/// Explicit-stack walk of `xa-trat-chk-binding` over the type positions of a binding.
pub fn xa_trat_chk_bind_loop(stk: Val, whole: Val, adisp: Val, ivs: Val, ctx: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (x.is_none() || numberp(x) || stringp(x)) {
            xa_trat_chk_bind_loop(rem, whole, adisp, ivs, ctx)
        } else if symbolp(x) {
            let _s = xa_trat_chk_bind_sym(x, whole, adisp, ivs, ctx);
            xa_trat_chk_bind_loop(rem, whole, adisp, ivs, ctx)
        } else if (if pairp(x) {
            if al_truthy(&(xa_proper_list_p(x))) {
                (symbolp(head(x)) && (!head(x).is_none()))
            } else {
                None
            }
        } else {
            None
        }).is_none() {
            xa_trat_undeclared(whole, format_sexp(x))
        } else {
            xa_trat_chk_bind_loop(xa_append_fast(xa_trat_bind_kids(x, whole, adisp, ivs, ctx), rem), whole, adisp, ivs, ctx)
        }
    }
}

/// Pushes the type positions of one compound binding type onto the walk stack, after checking its head.
pub fn xa_trat_bind_kids(x: Val, whole: Val, adisp: Val, ivs: Val, ctx: Val) -> Val {
    let h = string_downcase(head(x).to_string());
    if (al_at(h, 0) == 33) {
        panic!("{}", concat("Type error: associated type ", concat(adisp, " cannot be bound to a unique type")));
    } else if (h == "quote") {
        None
    } else if (h == "record") {
        xa_trat_bind_rec_kids(x, whole)
    } else if ((h == "dyn") && (xa_list_len(x) == 2)) {
        xa_trat_bind_dyn_kids(nth(1, x), whole, adisp, ctx)
    } else if al_truthy(&(xa_trdyn_name_p(h))) {
        xa_trat_dyn_eff_kids(tail(x), None)
    } else if (!xa_vecn_parse(x).is_none()) {
        let pr = xa_vecn_parse(x);
        if (xa_vecn_len_ok_p(nth(2, pr))).is_none() {
            xa_trat_undeclared(whole, nth(2, pr))
        } else if (nth(0, pr) == "vec") {
            vec![nth(1, pr)]
        } else {
            None
        }
    } else if ((h == "fn") && pairp(tail(x)) && al_truthy(&(xa_proper_list_p(nth(1, x))))) {
        xa_append_fast(nth(1, x), xa_trat_fn_tail(tail(tail(x))))
    } else if al_truthy(&(xa_trat_refined_alias_p(h, ctx))) {
        panic!("{}", concat("Type error: associated type ", concat(adisp, concat(" cannot be bound to the refined alias ", concat(head(x).to_string(), "; bind its base type")))));
    } else if (al_truthy(&(xa_builtin_type_ctor_p(h))) ||
        al_truthy(&(xa_sb_has_p(concat("ty:", h), ctx))) ||
        al_truthy(&(xa_sb_has_p(concat("tya:", h), ctx))) ||
        al_truthy(&(xa_sb_has_p(concat("at:", h), ctx)))) {
        tail(x)
    } else {
        xa_trat_undeclared(whole, format_sexp(head(x)))
    }
}

/// Wave-T15 A+B: type positions of a structural record binding `(record (:k T) ... [&open])`: its field types (the
/// field grammar checked by `xa-rec-parse`). A binding names no row variable (Section 3.3), not even an impl variable.
pub fn xa_trat_bind_rec_kids(x: Val, whole: Val) -> Val {
    let rv = xa_rec_p_row(xa_rec_parse(x));
    if (!rv.is_none()) {
        xa_trat_undeclared(whole, rv)
    } else {
        xa_rec_raw_field_types(x)
    }
}

/// Type positions of a `(dyn spec)` associated type binding: validates the spec's trait and collects its effect
/// arguments and associated-type binding values for the binding walk.
pub fn xa_trat_bind_dyn_kids(spec: Val, whole: Val, adisp: Val, ctx: Val) -> Val {
    let p = xa_trdyn_spec_parse(spec);
    let tlow = nth(0, p);
    let _k = if (xa_trmp_trec(tlow, ctx)).is_none() {
        panic!("{}", concat("Type error: unknown trait ", concat(tlow, " in a dyn type")))
    } else {
        true
    };
    xa_trat_dyn_eff_kids(nth(1, p), xa_trat_dyn_val_kids(nth(2, p), None))
}

/// Collects the value types of `(name . type)` associated-type bindings inside a `(dyn ...)` spec.
pub fn xa_trat_dyn_val_kids(bs: Val, acc: Val) -> Val {
    if bs.is_none() {
        acc
    } else {
        xa_trat_dyn_val_kids(tail(bs), cons(tail(head(bs)), acc))
    }
}

/// Flattens `(dyn ...)` effect arguments (bare `!cap` or `(!cap1 !cap2)`) onto `acc` for symbol validation.
pub fn xa_trat_dyn_eff_kids(es: Val, acc: Val) -> Val {
    if es.is_none() {
        acc
    } else if pairp(head(es)) {
        xa_trat_dyn_eff_kids(tail(es), xa_append_fast(head(es), acc))
    } else {
        xa_trat_dyn_eff_kids(tail(es), cons(head(es), acc))
    }
}

/// Type positions of a function type's tail `(R [effects])`: the return type, and each effect token of a
/// concrete effect list on its own (so `(!io !fs)` is read as effects, never as a unique type).
pub fn xa_trat_fn_tail(xs: Val) -> Val {
    if pairp(xs).is_none() {
        None
    } else if (pairp(tail(xs)) &&
        pairp(nth(1, xs)) &&
        al_truthy(&(xa_proper_list_p(nth(1, xs)))) &&
        symbolp(head(nth(1, xs))) &&
        al_truthy(&(xa_sym_bang_p(head(nth(1, xs)))))) {
        cons(head(xs), xa_append_fast(nth(1, xs), tail(tail(xs))))
    } else {
        xs
    }
}

/// Checks one symbol in a type position of a binding: a declared or builtin type, an impl variable, a projection
/// head or a concrete capability; a uniqueness annotation or any other name is rejected.
pub fn xa_trat_chk_bind_sym(x: Val, whole: Val, adisp: Val, ivs: Val, ctx: Val) -> Val {
    let raw = x.to_string();
    let low = string_downcase(raw);
    if (al_at(raw, 0) == 33) {
        let k = xa_eff_token_name(x);
        if al_eq(k, sym("cap")) {
            true
        } else if k.is_none() {
            panic!("{}", concat("Type error: associated type ", concat(adisp, " cannot be bound to a unique type")));
        } else {
            xa_trat_undeclared(whole, raw)
        }
    } else if al_truthy(&(xa_trat_refined_alias_p(low, ctx))) {
        panic!("{}", concat("Type error: associated type ", concat(adisp, concat(" cannot be bound to the refined alias ", concat(raw, "; bind its base type")))));
    } else if (al_truthy(&(xa_str_in_list_p(low, ivs))) ||
        al_truthy(&(xa_prim_type_name_p(low))) ||
        al_truthy(&(xa_sb_has_p(concat("ty:", low), ctx))) ||
        al_truthy(&(xa_sb_has_p(concat("tya:", low), ctx))) ||
        al_truthy(&(xa_sb_has_p(concat("at:", low), ctx))) ||
        al_truthy(&(xa_trdyn_name_p(low))) ||
        al_truthy(&(xa_str_in(low, "t", "nil")))) {
        true
    } else {
        xa_trat_undeclared(whole, raw)
    }
}

/// Records a `(type Name body)` alias name for the namespace checks (`tya:`), and `tyar:` when its body is a
/// refinement `(Base var pred)` or mentions any refined alias, which an associated type binding may not name.
pub fn xa_trat_note_alias(f: Val, disp: Val, ctx: Val) -> Val {
    let low = string_downcase(disp);
    let hdr = nth(1, f);
    let tps = (if pairp(hdr) { xa_str_list_to_avl(xa_tr_hdr_tvs(tail(hdr), None), None) } else { None });
    let b = (if pairp(tail(tail(f))) { nth(2, f) } else { None });
    let ref_ = if pairp(b) {
        if al_truthy(&(xa_proper_list_p(b))) {
            ((xa_list_len(b) == 3) && (symbolp(nth(1, b)) && pairp(nth(2, b))))
        } else {
            None
        }
    } else {
        None
    };
    xa_avl_put(
        concat("tyar:", low),
        if al_truthy(&(ref_)) {
            ref_
        } else {
            al_or(xa_trat_refined_alias_p(low, ctx), || xa_trat_ty_has_ref_p(vec![b], tps, None, ctx))
        },
        xa_avl_put(concat("tya:", low), disp, ctx)
    )
}

/// Diagnostic of an exhausted shared work budget.
pub fn xa_trat_budget_err(tlow: Val, ctx: Val) -> Val {
    panic!("{}", concat("Type error: trait resolution for ", concat(xa_tr_trait_disp(tlow, ctx), " exceeded its work budget")));
}

/// Normalizes every projection inside a type expression whose arguments select an impl: `self` (an impl's own
/// `(trait patterns bindings)` while it is being lowered) first, then the concrete `ab:` bindings and the
/// parameterized `pp:` records. A projection no impl selects is kept (abstract), with normalized arguments.
/// Returns the normalized type; the work budget and the active-path visited set fail closed on a cycle.
pub fn xa_trat_normalize(ty: Val, ctx: Val, self_: Val) -> Val {
    if (pairp(ty).is_none() || (xa_trat_has_proj_p(ty, ctx)).is_none()) {
        ty
    } else {
        head(xa_trat_norm(ty, ctx, self_, xa_trmp_budget(), None))
    }
}

/// Tests whether a type expression contains any projection.
pub fn xa_trat_has_proj_p(ty: Val, ctx: Val) -> Val {
    xa_trat_has_proj_loop(vec![ty], ctx)
}

/// Explicit-stack walk of `xa-trat-has-proj-p`.
pub fn xa_trat_has_proj_loop(stk: Val, ctx: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)).is_none() {
        xa_trat_has_proj_loop(tail(stk), ctx)
    } else if al_truthy(&(xa_trat_proj_p(head(stk), ctx))) {
        true
    } else {
        xa_trat_has_proj_loop(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), ctx)
    }
}

/// Normalizes one type under a budget and a visited path, returning `(type . budget)`.
pub fn xa_trat_norm(ty: Val, ctx: Val, self_: Val, bud: Val, path: Val) -> Val {
    if pairp(ty).is_none() {
        cons(ty, bud)
    } else if al_truthy(&(xa_trat_proj_p(ty, ctx))) {
        let ra = xa_trat_norm_list(tail(ty), ctx, self_, bud, path, None);
        xa_trat_norm_proj(cons(head(ty), head(ra)), ctx, self_, tail(ra), path)
    } else {
        let ra = xa_trat_norm_list(ty, ctx, self_, bud, path, None);
        cons(head(ra), tail(ra))
    }
}

/// Normalizes each element of a list, threading the budget; returns `(list . budget)` (a dotted tail is kept).
pub fn xa_trat_norm_list(xs: Val, ctx: Val, self_: Val, bud: Val, path: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(reverse(acc), bud)
    } else if pairp(xs).is_none() {
        cons(xa_tr_rev_onto(acc, xs), bud)
    } else {
        let r = xa_trat_norm1(head(xs), ctx, self_, bud, path);
        xa_trat_norm_list(tail(xs), ctx, self_, tail(r), path, cons(head(r), acc))
    }
}

/// Indirection keeping `xa-trat-norm` free of non-tail direct self-recursion.
pub fn xa_trat_norm1(ty: Val, ctx: Val, self_: Val, bud: Val, path: Val) -> Val {
    xa_trat_norm(ty, ctx, self_, bud, path)
}

/// Resolves one projection whose arguments are already normalized: the bound type of the impl its arguments
/// select, normalized in turn; the projection itself when no impl is selected.
pub fn xa_trat_norm_proj(p: Val, ctx: Val, self_: Val, bud: Val, path: Val) -> Val {
    let alow = string_downcase(head(p).to_string());
    let tlow = xa_trat_owner(alow, ctx);
    let trec = xa_trmp_trec(tlow, ctx);
    let _ar = xa_trmp_chk_arity(head(p).to_string(), xa_trmp_trec_n(trec), xa_list_len(tail(p)));
    let key = concat("normalize|", xa_tr_k3(tlow, format_sexp(xa_trmp_keys(tail(p), None)), alow));
    let _b = (if (bud <= 0) { xa_trat_budget_err(tlow, ctx) } else { true });
    let _c = if al_truthy(&(xa_str_in_list_p(key, path))) {
        panic!("{}", concat("Type error: trait resolution for ", concat(xa_tr_trait_disp(tlow, ctx), " is cyclic")))
    } else {
        true
    };
    let hit = xa_trat_lookup(alow, tlow, tail(p), ctx, self_);
    if hit.is_none() {
        cons(p, (bud - 1))
    } else {
        xa_trat_norm1(hit, ctx, self_, (bud - 1), cons(key, path))
    }
}

/// Bound type of associated type `alow` at the argument tuple `tys` of trait `tlow`, or nil when no impl matches.
pub fn xa_trat_lookup(alow: Val, tlow: Val, tys: Val, ctx: Val, self_: Val) -> Val {
    let sh = if (al_truthy(&(self_)) && (nth(0, self_) == tlow)) {
        xa_trmp_pats_match(nth(1, self_), tys, None)
    } else {
        sym("fail")
    };
    let ident = (if al_truthy(&(xa_trmp_closed_tuple_p(tys))) { xa_trmp_tuple_ident(tys) } else { None });
    let ab = (if ident.is_none() { None } else { xa_avl_get(concat("ab:", xa_tr_k2(tlow, ident)), ctx) });
    if (al_eq(sh, sym("fail"))).is_none() {
        xa_trat_bound_in(alow, nth(2, self_), sh)
    } else if (!ab.is_none()) {
        xa_trat_must_bind(alow, tlow, tys, xa_trat_bound_in(alow, tail(ab), None), ctx)
    } else if (al_truthy(&(ident)) && al_truthy(&(xa_sb_has_p(concat("i:", xa_tr_k2(tlow, ident)), ctx)))) {
        xa_trat_must_bind(alow, tlow, tys, None, ctx)
    } else {
        xa_trat_lookup_pp(alow, tys, xa_trmp_pp_of(tlow, ctx), ctx)
    }
}

/// A selected impl that lacks the binding (an impl seeded from a sibling unit whose own compile rejects it) fails
/// with the same diagnostic that compile reports, whichever unit is built first.
pub fn xa_trat_must_bind(alow: Val, tlow: Val, tys: Val, b: Val, ctx: Val) -> Val {
    if b.is_none() {
        panic!("{}", concat("Impl error: impl of trait ", concat(xa_tr_trait_disp(tlow, ctx), concat(" for ", concat((if tail(tys).is_none() { xa_tr_ty_show(head(tys)) } else { xa_trmp_tuple_show(tys) }), concat(" does not bind associated type ", alow))))));
    } else {
        b
    }
}

/// Searches the parameterized impls of a trait for one whose patterns match a tuple.
pub fn xa_trat_lookup_pp(alow: Val, tys: Val, pps: Val, ctx: Val) -> Val {
    if pps.is_none() {
        None
    } else {
        let env = xa_trmp_pats_match(head(head(pps)), tys, None);
        if al_eq(env, sym("fail")) {
            xa_trat_lookup_pp(alow, tys, tail(pps), ctx)
        } else if (al_truthy(&(xa_trmp_closed_tuple_p(tys))) &&
            (xa_tr_has_cps_p(nth(1, head(pps)), xa_tr_env_tys(nth(1, head(pps)), env, None), ctx, 1)).is_none()) {
            panic!("{}", concat("Type error: types ", concat(xa_trmp_tuple_show(tys), concat(" do not satisfy the element constraints of the impl that would bind associated type ", alow))));
        } else {
            xa_trat_bound_in(alow, nth(3, head(pps)), env)
        }
    }
}

/// One binding of an impl's bindings, instantiated at the pattern environment `env` (nil when none).
pub fn xa_trat_bound_in(alow: Val, binds: Val, env: Val) -> Val {
    let b = xa_trat_bind_of_base(alow, binds);
    if b.is_none() {
        None
    } else if env.is_none() {
        b
    } else {
        xa_tr_subst_env(b, env)
    }
}

/// One binding by base name.
pub fn xa_trat_bind_of_base(nm: Val, binds: Val) -> Val {
    if pairp(binds).is_none() {
        None
    } else if (xa_tr_base_name(head(head(binds))) == xa_tr_base_name(nm)) {
        tail(head(binds))
    } else {
        xa_trat_bind_of_base(nm, tail(binds))
    }
}

/// Normalizes the projections of a type the rewriter computed; inside a template's abstract check copy (`" ?abs"`)
/// a projection still open over the template's variables becomes its synthetic rigid parameter, or the type an
/// equality constraint (`" ?eqs"`) fixes it to. The identity when the program declares no associated type. The
/// type parameters still bound in `tps` are protected while impls are selected (`xa-trmp-norm-prot`).
pub fn xa_trat_fix_ty(ty: Val, tps: Val, ctx: Val) -> Val {
    if (pairp(ty).is_none() || (xa_sb_has_p(" ?hasat", ctx)).is_none()) {
        ty
    } else {
        let n = xa_trmp_norm_prot(ty, tps, ctx);
        if al_truthy(&(xa_tr_abs_p(tps))) {
            xa_trat_skolemize(n, tps, ctx)
        } else {
            n
        }
    }
}

/// Replaces every open projection of a normalized type by its equality-constrained type or synthetic parameter.
pub fn xa_trat_skolemize(ty: Val, tps: Val, ctx: Val) -> Val {
    if pairp(ty).is_none() {
        ty
    } else if (al_truthy(&(xa_trat_proj_p(ty, ctx))) && al_truthy(&(xa_tr_ty_open_p(ty, tps)))) {
        let eh = xa_avl_get(" ?eqs", tps);
        let hit = (if eh.is_none() { None } else { xa_trat_eq_lookup(xa_tr_ty_key(ty), tail(eh)) });
        if hit.is_none() {
            string_to_symbol(xa_trat_skolem_name(ty))
        } else if al_truthy(&(xa_avl_get(" ?eqv", tps))) {
            hit
        } else {
            xa_trat_skolemize1(hit, xa_avl_put(" ?eqv", true, tps), ctx)
        }
    } else {
        xa_trat_skolem_list(ty, tps, ctx, None)
    }
}

/// Spine walk of `xa-trat-skolemize`.
pub fn xa_trat_skolem_list(xs: Val, tps: Val, ctx: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs).is_none() {
        xa_tr_rev_onto(acc, xs)
    } else {
        xa_trat_skolem_list(tail(xs), tps, ctx, cons(xa_trat_skolemize1(head(xs), tps, ctx), acc))
    }
}

/// Indirection keeping `xa-trat-skolemize` free of non-tail direct self-recursion.
pub fn xa_trat_skolemize1(ty: Val, tps: Val, ctx: Val) -> Val {
    xa_trat_skolemize(ty, tps, ctx)
}

/// Type an equality constraint `((projection-key . T) ...)` fixes a projection to, or nil.
pub fn xa_trat_eq_lookup(k: Val, eqs: Val) -> Val {
    if eqs.is_none() {
        None
    } else if (k == head(head(eqs))) {
        tail(head(eqs))
    } else {
        xa_trat_eq_lookup(k, tail(eqs))
    }
}

/// Name of the synthetic rigid parameter of a projection: `__xat_at_<name>_<arg>...` (z-encoded components), so
/// equal projections share one name and no user name can take it (`__xat_` is reserved).
pub fn xa_trat_skolem_name(p: Val) -> Val {
    concat(xa_trat_skolem_pfx(), concat(xa_tr_zenc(head(p).to_string()), xa_trat_skolem_args(tail(p), "")))
}

/// Appends `_<component>` per projection argument.
pub fn xa_trat_skolem_args(xs: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        acc
    } else {
        let c = xa_tr_ty_comp(head(xs));
        xa_trat_skolem_args(tail(xs), concat(acc, concat("_", (if c.is_none() { xa_tr_zenc(format_sexp(head(xs))) } else { c }))))
    }
}

/// Open projections of a form (signature and body), deduplicated by key: the synthetic parameters a check copy
/// declares.
pub fn xa_trat_collect_projs(stk: Val, tps: Val, ctx: Val, seen: Val, acc: Val) -> Val {
    if stk.is_none() {
        reverse(acc)
    } else if pairp(head(stk)).is_none() {
        xa_trat_collect_projs(tail(stk), tps, ctx, seen, acc)
    } else if (al_truthy(&(xa_trat_proj_p(head(stk), ctx))) && al_truthy(&(xa_tr_ty_open_p(head(stk), tps)))) {
        let k = xa_tr_ty_key(head(stk));
        xa_trat_collect_projs(tail(stk), tps, ctx, xa_avl_put(k, true, seen), (if al_truthy(&(xa_sb_has_p(k, seen))) { acc } else { cons(head(stk), acc) }))
    } else if (symbolp(head(head(stk))) &&
        (string_downcase(head(head(stk)).to_string()) == "__xa_uniq") &&
        pairp(tail(head(stk))) &&
        pairp(tail(tail(head(stk)))) &&
        pairp(tail(tail(tail(head(stk)))))) {
        let q = nth(3, head(stk));
        xa_trat_collect_projs(cons(
            nth(2, head(stk)),
            if (pairp(q) &&
                    symbolp(head(q)) &&
                    (string_downcase(head(q).to_string()) == "quote") &&
                    pairp(tail(q))) {
                cons(nth(1, q), tail(stk))
            } else {
                tail(stk)
            }
        ), tps, ctx, seen, acc)
    } else if (symbolp(head(head(stk))) && (string_downcase(head(head(stk)).to_string()) == "quote")) {
        xa_trat_collect_projs(tail(stk), tps, ctx, seen, acc)
    } else {
        xa_trat_collect_projs(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), tps, ctx, seen, acc)
    }
}

/// Adds each synthetic parameter of `projs` (not fixed by an equality constraint) to the abstract mode map with the
/// bounds its associated type declares, returning `(mode-map . header-symbols)`. A projection that normalized to a
/// plain type (the binding of the parameterized impl a default method's check copy belongs to) needs none.
pub fn xa_trat_add_skolems(projs: Val, tps: Val, ctx: Val, hs: Val) -> Val {
    if projs.is_none() {
        cons(tps, reverse(hs))
    } else if pairp(head(projs)).is_none() {
        xa_trat_add_skolems(tail(projs), tps, ctx, hs)
    } else {
        xa_trat_add_skolems_1(projs, tps, ctx, hs)
    }
}

/// One projection of `xa-trat-add-skolems`.
pub fn xa_trat_add_skolems_1(projs: Val, tps: Val, ctx: Val, hs: Val) -> Val {
    let p = head(projs);
    let eh = xa_avl_get(" ?eqs", tps);
    let fixed = (if al_truthy(&(eh)) { xa_trat_eq_lookup(xa_tr_ty_key(p), tail(eh)) } else { None });
    let nm = xa_trat_skolem_name(p);
    let bs = xa_trat_assoc_bounds(string_downcase(head(p).to_string()), ctx);
    if (al_truthy(&(fixed)) || al_truthy(&(xa_str_in_list_p(nm, xa_trat_sym_names(hs, None))))) {
        xa_trat_add_skolems(tail(projs), tps, ctx, hs)
    } else {
        xa_trat_add_skolems(tail(projs), xa_avl_put(nm, bs, tps), ctx, cons(string_to_symbol(nm), hs))
    }
}

/// Lowercase names of a symbol list.
pub fn xa_trat_sym_names(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_trat_sym_names(tail(xs), cons(string_downcase(head(xs).to_string()), acc))
    }
}

/// Declared bounds of an associated type (lowercase trait names), from its owning trait's record.
pub fn xa_trat_assoc_bounds(alow: Val, ctx: Val) -> Val {
    let tlow = xa_trat_owner(alow, ctx);
    let trec = (if tlow.is_none() { None } else { xa_trmp_trec(tlow, ctx) });
    let d = (if trec.is_none() { None } else { xa_trat_find_decl(alow, xa_trmp_trec_assocs(trec)) });
    if d.is_none() {
        None
    } else {
        nth(2, d)
    }
}

/// Substitution through a specialization's or check copy's `" ?sub"` map, then projection fixing through its
/// `" ?fix"` entry `(ctx . mode-map)`: the instantiation of every local annotation of a rewritten body.
pub fn xa_trat_subst_sub(ty: Val, sub: Val) -> Val {
    let r = xa_tr_subst_env(ty, sub);
    let fx = xa_avl_get(" ?fix", sub);
    if fx.is_none() {
        r
    } else {
        xa_trat_fix_ty(r, tail(tail(fx)), head(tail(fx)))
    }
}

/// Pushes the field value types of a `(record ...)` / `(!record ...)` form onto `stk`, stopping at `&open` so a
/// row variable is never mistaken for a refined alias.
pub fn xa_trat_rec_ref_kids(items: Val, stk: Val) -> Val {
    if pairp(items).is_none() {
        stk
    } else if al_truthy(&(xa_rec_sym_is_p(head(items), "&open"))) {
        stk
    } else {
        let it = head(items);
        xa_trat_rec_ref_kids(tail(items), (if (pairp(it) && pairp(tail(it))).is_none() { stk } else { (if pairp(tail(tail(it))) { cons(nth(2, it), stk) } else { cons(nth(1, it), stk) }) }))
    }
}

/// Explicit-stack test of whether a type expression mentions any refined alias in `ctx` (outside `tps` and
/// quoted singleton symbols) or contains an inline refinement `(Base var pred)` when `tnames` is provided.
pub fn xa_trat_ty_has_ref_p(stk: Val, tps: Val, tnames: Val, ctx: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (x.is_none() || numberp(x) || stringp(x)) {
            xa_trat_ty_has_ref_p(rem, tps, tnames, ctx)
        } else if symbolp(x) {
            let low = string_downcase(x.to_string());
            if ((if al_truthy(&(tps)) { xa_sb_has_p(low, tps) } else { None }).is_none() &&
                al_truthy(&(xa_trat_refined_alias_p(low, ctx)))) {
                true
            } else {
                xa_trat_ty_has_ref_p(rem, tps, tnames, ctx)
            }
        } else if (if pairp(x) {
            if al_truthy(&(xa_proper_list_p(x))) {
                (symbolp(head(x)) && (!head(x).is_none()))
            } else {
                None
            }
        } else {
            None
        }).is_none() {
            xa_trat_ty_has_ref_p(rem, tps, tnames, ctx)
        } else {
            let h = string_downcase(head(x).to_string());
            if ((h == "quote") || (h == "struct")) {
                xa_trat_ty_has_ref_p(rem, tps, tnames, ctx)
            } else if (al_truthy(&(tnames)) && (xa_ref_spec_kind(x, tnames, tps) == 2)) {
                true
            } else if ((if al_truthy(&(tps)) { xa_sb_has_p(h, tps) } else { None }).is_none() &&
                al_truthy(&(xa_trat_refined_alias_p(h, ctx)))) {
                true
            } else if al_truthy(&(xa_rec_type_p(x))) {
                xa_trat_ty_has_ref_p(xa_trat_rec_ref_kids(tail(x), rem), tps, tnames, ctx)
            } else if ((h == "fn") && pairp(tail(x)) && al_truthy(&(xa_proper_list_p(nth(1, x))))) {
                xa_trat_ty_has_ref_p(xa_append_fast(nth(1, x), xa_append_fast(xa_trat_fn_tail(tail(tail(x))), rem)), tps, tnames, ctx)
            } else {
                xa_trat_ty_has_ref_p(xa_append_fast(tail(x), rem), tps, tnames, ctx)
            }
        }
    }
}

/// Collects `(name-low tpset body)` for every `(type ...)` and `__xa_type_meta` in `forms`, seeding `tyar:` for
/// any foreign `__xa_type_meta` already marked refined. Returns `(aliases . ctx)`.
pub fn xa_trat_ref_collect(forms: Val, acc: Val, ctx: Val) -> Val {
    if pairp(forms).is_none() {
        cons(acc, ctx)
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "type") &&
            al_truthy(&(xa_proper_list_p(f))) &&
            (xa_list_len(f) == 3)) {
            let disp = xa_tr_hdr_disp(nth(1, f));
            if disp.is_none() {
                xa_trat_ref_collect(tail(forms), acc, ctx)
            } else {
                let tps = if pairp(nth(1, f)) {
                    xa_str_list_to_avl(xa_tr_hdr_tvs(tail(nth(1, f)), None), None)
                } else {
                    None
                };
                xa_trat_ref_collect(tail(forms), cons(vec![string_downcase(disp), tps, nth(2, f)], acc), ctx)
            }
        } else if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "__xa_type_meta") &&
            al_truthy(&(xa_proper_list_p(f))) &&
            (xa_list_len(f) >= 5) &&
            stringp(nth(1, f))) {
            let low = string_downcase(nth(1, f));
            let tps = xa_str_list_to_avl(xa_tr_meta_tps(nth(3, f), None), None);
            let ctx1 = if ((xa_list_len(f) == 6) && (!((nth(5, f)).is_none()))) {
                xa_avl_put(concat("tyar:", low), true, ctx)
            } else {
                ctx
            };
            xa_trat_ref_collect(tail(forms), cons(vec![low, tps, nth(4, f)], acc), ctx1)
        } else {
            xa_trat_ref_collect(tail(forms), acc, ctx)
        }
    }
}

/// One pass of the `tyar:` fixed point over `aliases`, returning `(changed-p . ctx)`.
pub fn xa_trat_ref_step(aliases: Val, tnames: Val, ctx: Val, chg: Val) -> Val {
    if aliases.is_none() {
        cons(chg, ctx)
    } else {
        let a = head(aliases);
        let low = nth(0, a);
        if (al_truthy(&(xa_trat_refined_alias_p(low, ctx))) ||
            (xa_trat_ty_has_ref_p(vec![nth(2, a)], nth(1, a), tnames, ctx)).is_none()) {
            xa_trat_ref_step(tail(aliases), tnames, ctx, chg)
        } else {
            xa_trat_ref_step(tail(aliases), tnames, xa_avl_put(concat("tyar:", low), true, ctx), true)
        }
    }
}

/// Iterates `xa-trat-ref-step` until no new alias becomes refined, making `tyar:` independent of declaration order.
pub fn xa_trat_ref_fp(aliases: Val, tnames: Val, ctx: Val) -> Val {
    let r = xa_trat_ref_step(aliases, tnames, ctx, None);
    if al_truthy(&(head(r))) {
        xa_trat_ref_fp(aliases, tnames, tail(r))
    } else {
        tail(r)
    }
}

/// Seeds `ctx` with `tyar:` for every direct and transitive refined alias in `forms00` (and any seeded `ifm`
/// stashed under `" ?ifm"`), computed as a fixed point before `xa-ref-desugar` strips refinement predicates.
pub fn xa_trat_refined_seed_into(forms00: Val, ctx: Val) -> Val {
    let tnames = xa_ref_collect_tnames(forms00, None);
    let c0 = xa_trat_refined_put(xa_ref_refined_names(forms00), ctx);
    let ifmh = (if ctx.is_none() { None } else { xa_avl_get(" ?ifm", ctx) });
    let col0 = (if ifmh.is_none() { cons(None, c0) } else { xa_trat_ref_collect(tail(ifmh), None, c0) });
    let col = xa_trat_ref_collect(forms00, head(col0), tail(col0));
    if head(col).is_none() {
        tail(col)
    } else {
        xa_trat_ref_fp(head(col), tnames, tail(col))
    }
}

/// Seed context marking the program's refined aliases (`tyar:`), read from the forms before `xa-ref-desugar`
/// rewrites each into a plain alias, so Pass A can reject an associated type bound to one; nil when there is none.
pub fn xa_trat_refined_seed(forms00: Val) -> Val {
    xa_trat_refined_seed_into(forms00, None)
}

/// Puts `tyar:<name>` for each refined alias name.
pub fn xa_trat_refined_put(ns: Val, ctx: Val) -> Val {
    if ns.is_none() {
        ctx
    } else {
        xa_trat_refined_put(tail(ns), xa_avl_put(concat("tyar:", head(ns)), true, ctx))
    }
}

/// Collects `assoc-name -> trait-arity` from Pass A's context keys into an AVL map for macro-time validation.
pub fn xa_trat_mac_assoc_loop(ks: Val, ctx: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else if ((head(ks).len() > 3) &&
        ((&head(ks)[0..3] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "at:")) {
        let nm = (&head(ks)[3..head(ks).len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let tlow = tail(xa_avl_get(head(ks), ctx));
        let trec = xa_trmp_trec(tlow, ctx);
        let ar = (if trec.is_none() { 0 } else { xa_trmp_trec_n(trec) });
        xa_trat_mac_assoc_loop(tail(ks), ctx, xa_avl_put(nm, ar, acc))
    } else {
        xa_trat_mac_assoc_loop(tail(ks), ctx, acc)
    }
}

/// Attaches Pass A's declared associated types (`__assoc_types`) to macro table `stbl` so `let` binder
/// validation defers associated-type projections `(Assoc T ...)` until Pass B normalizes or skolemizes them.
pub fn xa_trat_mac_assoc_map(pa: Val, stbl: Val) -> Val {
    if (pa.is_none() || (xa_sb_has_p(" ?hasat", tail(pa))).is_none()) {
        stbl
    } else {
        let atmap = xa_trat_mac_assoc_loop(xa_avl_keys_stk(vec![tail(pa)], None), tail(pa), None);
        if atmap.is_none() {
            stbl
        } else {
            xa_avl_put("__assoc_types", atmap, stbl)
        }
    }
}

/// Adds the associated type names a module trait declares to the module's type scope (arity: the trait's own
/// parameter count), so a bare `Elem` or a projection `(Elem c)` written in the module or by an importer
/// resolves to the one member `m/elem`, as a module struct or alias name does.
pub fn xa_trat_mod_assoc_types(f: Val, typmap: Val) -> Val {
    let n = (if (pairp(tail(f)) && pairp(nth(1, f))) { xa_list_len(tail(nth(1, f))) } else { 0 });
    xa_trat_mod_assoc_loop((if pairp(tail(f)) { tail(tail(f)) } else { None }), n, typmap)
}

/// Walks the trait body entries of `xa-trat-mod-assoc-types`.
pub fn xa_trat_mod_assoc_loop(es: Val, n: Val, typmap: Val) -> Val {
    if pairp(es).is_none() {
        typmap
    } else if (al_truthy(&(xa_trmp_assoc_entry_p(head(es)))) &&
        pairp(tail(head(es))) &&
        symbolp(nth(1, head(es))) &&
        (!((nth(1, head(es))).is_none()))) {
        xa_trat_mod_assoc_loop(tail(es), n, xa_avl_put(string_downcase((nth(1, head(es))).to_string()), n, typmap))
    } else {
        xa_trat_mod_assoc_loop(tail(es), n, typmap)
    }
}

/// Fails closed when an associated type takes the name of a definition, macro or FFI import of this unit, exactly
/// as a trait method may not (`xa-tr-chk-collisions`).
pub fn xa_trat_chk_def_collisions(ks: Val, ctx: Val) -> Val {
    if ks.is_none() {
        true
    } else if ((head(ks).len() > 3) &&
        ((&head(ks)[0..3] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "at:")) {
        let nm = (&head(ks)[3..head(ks).len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if (al_truthy(&(xa_sb_has_p(concat("f:", nm), ctx))) ||
            al_truthy(&(xa_sb_has_p(concat("g:", nm), ctx))) ||
            al_truthy(&(xa_sb_has_p(concat("x:", nm), ctx)))) {
            panic!("{}", concat("Trait error: associated type ", concat(nm, concat(" of trait ", concat(tail(xa_avl_get(head(ks), ctx)), concat(" collides with the definition of ", concat(nm, " in this unit")))))));
        } else {
            xa_trat_chk_def_collisions(tail(ks), ctx)
        }
    } else {
        xa_trat_chk_def_collisions(tail(ks), ctx)
    }
}

/// Associated type names declared by the unit's own trait forms and by the meta2 records of its sibling interface,
/// as an AVL set: a projection over one of them in an `S` line is a template detail no sibling can resolve.
pub fn xa_trat_iface_names(forms: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        acc
    } else if (pairp(head(forms)) &&
        symbolp(head(head(forms))) &&
        (string_downcase(head(head(forms)).to_string()) == "trait")) {
        xa_trat_iface_names(tail(forms), xa_trat_iface_decl_names(tail(tail(head(forms))), acc))
    } else if (pairp(head(forms)) &&
        symbolp(head(head(forms))) &&
        (string_downcase(head(head(forms)).to_string()) == "__xa_trait_meta2")) {
        xa_trat_iface_names(tail(forms), xa_trat_iface_meta_names(xa_nth_safe(6, head(forms)), acc))
    } else {
        xa_trat_iface_names(tail(forms), acc)
    }
}

/// Names of the `(:type Name ...)` entries of a trait body.
pub fn xa_trat_iface_decl_names(es: Val, acc: Val) -> Val {
    if pairp(es).is_none() {
        acc
    } else if (al_truthy(&(xa_trmp_assoc_entry_p(head(es)))) &&
        pairp(tail(head(es))) &&
        symbolp(nth(1, head(es)))) {
        xa_trat_iface_decl_names(tail(es), xa_avl_put(string_downcase((nth(1, head(es))).to_string()), true, acc))
    } else {
        xa_trat_iface_decl_names(tail(es), acc)
    }
}

/// Names of the associated type slot of a meta2 record.
pub fn xa_trat_iface_meta_names(as_: Val, acc: Val) -> Val {
    if pairp(as_).is_none() {
        acc
    } else {
        xa_trat_iface_meta_names(tail(as_), xa_avl_put(string_downcase(head(head(as_))), true, acc))
    }
}

/// Tests whether a type mentions a projection over a name of `atset`. The left side of a dyn binding
/// `(= (Elem) T)` names an associated type, not a projection, so only its right side is scanned.
pub fn xa_trat_iface_proj_p(stk: Val, atset: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)).is_none() {
        xa_trat_iface_proj_p(tail(stk), atset)
    } else if (symbolp(head(head(stk))) &&
        (head(head(stk)).to_string() == "=") &&
        pairp(tail(head(stk))) &&
        pairp(tail(tail(head(stk))))) {
        xa_trat_iface_proj_p(cons(tail(tail(head(stk))), tail(stk)), atset)
    } else if (symbolp(head(head(stk))) &&
        (!head(head(stk)).is_none()) &&
        al_truthy(&(xa_sb_has_p(string_downcase(head(head(stk)).to_string()), atset)))) {
        true
    } else {
        xa_trat_iface_proj_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), atset)
    }
}

/// Drops every parameter or return annotation that mentions a projection from the definitions an interface
/// publishes `S` lines for (the parameter stays, untyped), so a sibling never meets an unresolvable type.
pub fn xa_trat_iface_strip(defs: Val, atset: Val, acc: Val) -> Val {
    if atset.is_none() {
        defs
    } else if pairp(defs).is_none() {
        reverse(acc)
    } else {
        xa_trat_iface_strip(tail(defs), atset, cons(xa_trat_strip_def(head(defs), atset), acc))
    }
}

/// One definition of `xa-trat-iface-strip`.
pub fn xa_trat_strip_def(f: Val, atset: Val) -> Val {
    if (if pairp(f) {
        if pairp(tail(f)) {
            (if pairp(tail(tail(f))) { xa_proper_list_p(nth(2, f)) } else { None })
        } else {
            None
        }
    } else {
        None
    }).is_none() {
        f
    } else {
        let ps = xa_trat_strip_params(nth(2, f), atset, None);
        let rest = tail(tail(tail(f)));
        let nrest = if (pairp(rest) &&
                symbolp(head(rest)) &&
                (head(rest).to_string() == "->") &&
                pairp(tail(rest)) &&
                al_truthy(&(xa_trat_iface_proj_p(vec![nth(1, rest)], atset)))) {
            tail(tail(rest))
        } else {
            rest
        };
        cons(head(f), cons(nth(1, f), cons(ps, nrest)))
    }
}

/// Parameters with projection-typed annotations reduced to bare names.
pub fn xa_trat_strip_params(ps: Val, atset: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        xa_trat_strip_params(tail(ps), atset, cons(
            if (pairp(p) && pairp(tail(p)) && al_truthy(&(xa_trat_iface_proj_p(vec![nth(1, p)], atset)))) {
                head(p)
            } else {
                p
            },
            acc
        ))
    }
}

/// Tests whether a list is a proper list of non-empty strings.
pub fn xa_trmp_strs_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs).is_none() {
        None
    } else if al_truthy(&(xa_tr_meta_str_p(head(xs)))) {
        xa_trmp_strs_p(tail(xs))
    } else {
        None
    }
}

/// Validates the method tuples of a meta2 trait record.
pub fn xa_trmp_valid_methods2_p(ms: Val) -> Val {
    if ms.is_none() {
        true
    } else if pairp(ms).is_none() {
        None
    } else if (pairp(head(ms)) &&
        al_truthy(&(xa_proper_list_p(head(ms)))) &&
        (xa_list_len(head(ms)) == 5) &&
        al_truthy(&(xa_tr_meta_str_p(nth(0, head(ms))))) &&
        al_truthy(&(xa_tr_valid_params_p(nth(1, head(ms))))) &&
        (!((nth(2, head(ms))).is_none())) &&
        al_truthy(&(xa_tr_valid_effs_p(nth(3, head(ms))))) &&
        al_truthy(&(xa_tr_valid_ctrs_p(nth(4, head(ms)))))) {
        xa_trmp_valid_methods2_p(tail(ms))
    } else {
        None
    }
}

/// Validates the `(("<super>" idx ...) ...)` slot against the trait's arity.
pub fn xa_trmp_valid_smaps_p(sm: Val, n: Val) -> Val {
    if sm.is_none() {
        true
    } else if pairp(sm).is_none() {
        None
    } else if (pairp(head(sm)) &&
        al_truthy(&(xa_proper_list_p(head(sm)))) &&
        al_truthy(&(xa_tr_meta_str_p(head(head(sm))))) &&
        pairp(tail(head(sm))) &&
        al_truthy(&(xa_trmp_idxs_p(tail(head(sm)), n)))) {
        xa_trmp_valid_smaps_p(tail(sm), n)
    } else {
        None
    }
}

/// Tests whether every element is a fixnum index below `n`.
pub fn xa_trmp_idxs_p(xs: Val, n: Val) -> Val {
    if xs.is_none() {
        true
    } else if (numberp(head(xs)) && f64p(head(xs)).is_none() && (head(xs) >= 0) && (head(xs) < n)) {
        xa_trmp_idxs_p(tail(xs), n)
    } else {
        None
    }
}

/// Validates the associated type slot `(("<assoc>" ("<bound>" ...)) ...)`.
pub fn xa_trmp_valid_assocs_p(as_: Val) -> Val {
    if as_.is_none() {
        true
    } else if pairp(as_).is_none() {
        None
    } else if (pairp(head(as_)) &&
        al_truthy(&(xa_proper_list_p(head(as_)))) &&
        (xa_list_len(head(as_)) == 2) &&
        al_truthy(&(xa_tr_meta_str_p(head(head(as_))))) &&
        al_truthy(&(xa_trmp_strs_p(nth(1, head(as_)))))) {
        xa_trmp_valid_assocs_p(tail(as_))
    } else {
        None
    }
}

/// Validates a `__xa_trait_meta2` record (mirrored by `xal-xif-valid-meta2-p` in the linker).
pub fn xa_trmp_valid_trait2_p(m: Val) -> Val {
    if al_truthy(&(xa_proper_list_p(m))) {
        if al_truthy(&(xa_str_in(xa_list_len(m).to_string(), "8", "9"))) {
            if al_truthy(&(xa_tref_valid_trait_slot_p(m))) {
                if al_truthy(&(xa_trmp_meta_name_p(nth(1, m)))) {
                    if al_truthy(&(xa_tr_meta_str_p(nth(2, m)))) {
                        if pairp(nth(3, m)) {
                            if al_truthy(&(xa_trmp_strs_p(nth(3, m)))) {
                                if al_truthy(&(xa_trmp_fresh_p(xa_trmp_lows_of(nth(3, m), None), None))) {
                                    if pairp(nth(4, m)) {
                                        if al_truthy(&(xa_trmp_valid_methods2_p(nth(4, m)))) {
                                            if al_truthy(&(xa_trmp_valid_smaps_p(nth(5, m), xa_list_len(nth(3, m))))) {
                                                if (xa_trmp_self_super_p(nth(5, m), nth(1, m))).is_none() {
                                                    (if al_truthy(&(xa_trmp_valid_assocs_p(nth(6, m)))) { xa_trmp_strs_p(nth(7, m)) } else { None })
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

/// A published template header's `:where` tail: the keyword is `:where` and at least one constraint follows,
/// each a proper list `(Trait T ...)` or `(= (Assoc T ...) T)` of type expressions (symbols and proper lists).
pub fn xa_trmp_tgx_where_p(kw: Val, cs: Val) -> Val {
    if (string_downcase(kw.to_string()) == ":where") {
        (if pairp(cs) { xa_trmp_tgx_cons_p(cs) } else { None })
    } else {
        None
    }
}

/// Each constraint of a published `:where` tail.
pub fn xa_trmp_tgx_cons_p(cs: Val) -> Val {
    if cs.is_none() {
        true
    } else if (pairp(cs) &&
        pairp(head(cs)) &&
        al_truthy(&(xa_proper_list_p(head(cs)))) &&
        symbolp(head(head(cs))) &&
        (!head(head(cs)).is_none()) &&
        pairp(tail(head(cs))) &&
        al_truthy(&(xa_trmp_tgx_tyx_p(vec![tail(head(cs))])))) {
        xa_trmp_tgx_cons_p(tail(cs))
    } else {
        None
    }
}

/// Explicit-stack test that a list of type expressions holds only non-nil symbols, non-negative integers and
/// proper lists (accepting length-indexed vector counts such as `(f64-vec 4)` in `:where` constraints).
pub fn xa_trmp_tgx_tyx_p(stk: Val) -> Val {
    if stk.is_none() {
        true
    } else if head(stk).is_none() {
        xa_trmp_tgx_tyx_p(tail(stk))
    } else if symbolp(head(stk)) {
        xa_trmp_tgx_tyx_p(tail(stk))
    } else if (numberp(head(stk)) && f64p(head(stk)).is_none() && (head(stk) >= 0)) {
        xa_trmp_tgx_tyx_p(tail(stk))
    } else if (pairp(head(stk)) && al_truthy(&(xa_proper_list_p(head(stk))))) {
        xa_trmp_tgx_tyx_p(xa_append_fast(head(stk), tail(stk)))
    } else {
        None
    }
}

/// A published trait name: a non-empty string that is neither space-led (reserved) nor a keyword.
pub fn xa_trmp_meta_name_p(s: Val) -> Val {
    if al_truthy(&(xa_tr_meta_str_p(s))) {
        ((al_at(s, 0) == 32).is_none() && (al_at(s, 0) == 58).is_none())
    } else {
        None
    }
}

/// Lowercase copies of a list of strings.
pub fn xa_trmp_lows_of(xs: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        reverse(acc)
    } else {
        xa_trmp_lows_of(tail(xs), cons(string_downcase(head(xs)), acc))
    }
}

/// Tests whether a supertrait slot names the trait itself.
pub fn xa_trmp_self_super_p(sm: Val, tlow: Val) -> Val {
    if pairp(sm).is_none() {
        None
    } else if (string_downcase(head(head(sm))) == string_downcase(tlow)) {
        true
    } else {
        xa_trmp_self_super_p(tail(sm), tlow)
    }
}

/// Tests whether every declared impl variable occurs in the published patterns.
pub fn xa_trmp_ivars_used_p(ivs: Val, pats: Val) -> Val {
    if ivs.is_none() {
        true
    } else if al_truthy(&(xa_trmp_ty_mentions_p(vec![pats], head(ivs)))) {
        xa_trmp_ivars_used_p(tail(ivs), pats)
    } else {
        None
    }
}

/// Validates one published pattern against the impl's variable names (each variable at most once overall).
pub fn xa_trmp_valid_pats_p(ps: Val, ivs: Val, seen: Val, anchored: Val) -> Val {
    if ps.is_none() {
        (if al_truthy(&(anchored)) { anchored } else { ivs.is_none() })
    } else if pairp(ps).is_none() {
        None
    } else if al_truthy(&(xa_tr_meta_str_p(head(ps)))) {
        xa_trmp_valid_pats_p(tail(ps), ivs, seen, true)
    } else if (symbolp(head(ps)) && (!head(ps).is_none())) {
        let v = string_downcase(head(ps).to_string());
        if al_truthy(&(xa_str_in_list_p(v, ivs))) {
            if (xa_sb_has_p(v, seen)).is_none() {
                xa_trmp_valid_pats_p(tail(ps), ivs, xa_avl_put(v, true, seen), anchored)
            } else {
                None
            }
        } else {
            None
        }
    } else if (pairp(head(ps)) &&
        al_truthy(&(xa_proper_list_p(head(ps)))) &&
        symbolp(head(head(ps))) &&
        pairp(tail(head(ps)))) {
        let vs = xa_tr_lows(tail(head(ps)), None);
        if (xa_list_len(vs) == xa_list_len(tail(head(ps)))) {
            if al_truthy(&(xa_trmp_all_in_p(vs, ivs))) {
                if al_truthy(&(xa_trmp_fresh_p(vs, seen))) {
                    xa_trmp_valid_pats_p(tail(ps), ivs, xa_str_list_to_avl(vs, seen), true)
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

/// Tests whether no name of a list is in `seen` and none repeats.
pub fn xa_trmp_fresh_p(vs: Val, seen: Val) -> Val {
    if vs.is_none() {
        true
    } else if al_truthy(&(xa_sb_has_p(head(vs), seen))) {
        None
    } else {
        xa_trmp_fresh_p(tail(vs), xa_avl_put(head(vs), true, seen))
    }
}

/// Validates a `__xa_impl_meta2` record: arity-free patterns that are linear and anchored, method pairs,
/// variable constraint lists and binding pairs.
pub fn xa_trmp_valid_impl2_p(m: Val) -> Val {
    if al_truthy(&(xa_proper_list_p(m))) {
        if al_truthy(&(xa_str_in(xa_list_len(m).to_string(), "6", "7"))) {
            if al_truthy(&(xa_trmp_meta_name_p(nth(1, m)))) {
                if pairp(nth(2, m)) {
                    if al_truthy(&(xa_proper_list_p(nth(2, m)))) {
                        if al_truthy(&(xa_proper_list_p(nth(4, m)))) {
                            if al_truthy(&(xa_trmp_valid_ivars_p(nth(4, m)))) {
                                if al_truthy(&(xa_tref_ivars_clean_p(nth(4, m)))) {
                                    if al_truthy(&(xa_tref_valid_impl_slot_p(m, xa_trmp_ivar_names(nth(4, m), None)))) {
                                        if al_truthy(&(xa_trmp_valid_pats_p(nth(2, m), xa_trmp_ivar_names(nth(4, m), None), None, None))) {
                                            if al_truthy(&(xa_trmp_ivars_used_p(xa_trmp_ivar_names(nth(4, m), None), nth(2, m)))) {
                                                if al_truthy(&(xa_proper_list_p(nth(3, m)))) {
                                                    if al_truthy(&(xa_tr_valid_impl_methods_p(nth(3, m)))) {
                                                        xa_trmp_valid_binds_p(nth(5, m))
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

/// Validates `(("<var>" "<trait>" ...) ...)`.
pub fn xa_trmp_valid_ivars_p(es: Val) -> Val {
    if es.is_none() {
        true
    } else if (pairp(head(es)) && al_truthy(&(xa_trmp_strs_p(head(es))))) {
        xa_trmp_valid_ivars_p(tail(es))
    } else {
        None
    }
}

/// Variable names of a validated variable list.
pub fn xa_trmp_ivar_names(es: Val, acc: Val) -> Val {
    if es.is_none() {
        reverse(acc)
    } else {
        xa_trmp_ivar_names(tail(es), cons(string_downcase(head(head(es))), acc))
    }
}

/// Validates `(("<assoc>" <type>) ...)`.
pub fn xa_trmp_valid_binds_p(bs: Val) -> Val {
    if bs.is_none() {
        true
    } else if pairp(bs).is_none() {
        None
    } else if (pairp(head(bs)) &&
        al_truthy(&(xa_proper_list_p(head(bs)))) &&
        (xa_list_len(head(bs)) == 2) &&
        al_truthy(&(xa_tr_meta_str_p(head(head(bs))))) &&
        (!((nth(1, head(bs))).is_none()))) {
        xa_trmp_valid_binds_p(tail(bs))
    } else {
        None
    }
}

/// Tests whether an interface record is a well-formed meta2 record or an accepted XIF1 feature marker.
pub fn xa_trmp_valid_meta_p(m: Val) -> Val {
    let h = string_downcase(head(m).to_string());
    if (h == "__xa_trait_meta2") {
        xa_trmp_valid_trait2_p(m)
    } else if (h == "__xa_impl_meta2") {
        xa_trmp_valid_impl2_p(m)
    } else if (h == "__xa_xif_feat") {
        if al_truthy(&(xa_proper_list_p(m))) {
            (if (xa_list_len(m) == 2) { xa_str_in(nth(1, m), "t15", "t18", "t21") } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Orders interface records so every trait record (and every other declaration) is seeded before any impl
/// record, whichever unit's records came first: an impl is registered against its trait's record.
pub fn xa_trmp_impls_last(forms: Val, pre: Val, post: Val) -> Val {
    if forms.is_none() {
        xa_append_fast(reverse(pre), reverse(post))
    } else if (pairp(head(forms)) &&
        symbolp(head(head(forms))) &&
        al_truthy(&(xa_str_in(string_downcase(head(head(forms)).to_string()), "__xa_impl_meta", "__xa_impl_meta2")))) {
        xa_trmp_impls_last(tail(forms), pre, cons(head(forms), post))
    } else {
        xa_trmp_impls_last(tail(forms), cons(head(forms), pre), post)
    }
}

/// Tests whether an impl form is lowered for the interface the Wave-T15 way: several target positions or an
/// associated type binding (a single-position impl without one keeps the Wave-T11 path byte for byte).
pub fn xa_trmp_iface_mp_impl_p(f: Val) -> Val {
    let h = xa_trmp_impl_hdr(f);
    if pairp(h) {
        if pairp(tail(h)) {
            if pairp(tail(tail(h))) {
                true
            } else {
                xa_trmp_has_assoc_p((if al_truthy(&(xa_trmp_pimpl_form_p(f))) { tail(tail(tail(f))) } else { tail(tail(f)) }))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Interface lowering of a Wave-T15 impl: a concrete impl's methods become `def`s of their shared-contract helper
/// names (the `S` stubs siblings link against); a parameterized impl publishes no callable helper.
pub fn xa_trmp_iface_lower_impl(f: Val) -> Val {
    let h = xa_trmp_impl_hdr(f);
    let tlow = (if symbolp(head(h)) { string_downcase(head(h).to_string()) } else { None });
    let comp = (if tlow.is_none() { None } else { xa_trmp_tuple_comp(tail(h), None) });
    if (comp.is_none() || al_truthy(&(xa_trmp_pimpl_form_p(f)))) {
        None
    } else {
        xa_trmp_iface_lower_ms(tail(tail(f)), tlow, comp, None)
    }
}

/// Rewrites each method definition of a concrete Wave-T15 impl to its helper name, skipping `(:type ...)` entries.
pub fn xa_trmp_iface_lower_ms(ds: Val, tlow: Val, comp: Val, acc: Val) -> Val {
    if pairp(ds).is_none() {
        reverse(acc)
    } else {
        let d = head(ds);
        let nm = if (pairp(d) &&
                symbolp(head(d)) &&
                al_truthy(&(xa_proper_list_p(d))) &&
                pairp(tail(d)) &&
                pairp(tail(tail(d))) &&
                al_truthy(&(xa_trm_def_head_p(string_downcase(head(d).to_string()))))) {
            xa_def_hdr_name(nth(1, d))
        } else {
            None
        };
        xa_trmp_iface_lower_ms(tail(ds), tlow, comp, if nm.is_none() {
            acc
        } else {
            cons(
                cons(
                    head(d),
                    cons(
                        string_to_symbol(xa_tr_impl_name_c(tlow, comp, xa_tr_base_name(string_downcase(nm.to_string())))),
                        tail(tail(d))
                    )
                ),
                acc
            )
        })
    }
}

/// Interface triggers of an impl's other target positions (the Wave-T11 path names only the first).
pub fn xa_trmp_iface_impl_trigs(f: Val, acc: Val) -> Val {
    let h = xa_trmp_impl_hdr(f);
    if (pairp(h) && pairp(tail(h))) {
        xa_trmp_trig_heads(tail(tail(h)), acc)
    } else {
        acc
    }
}

/// Lowercase head names of a list of target types.
pub fn xa_trmp_trig_heads(tys: Val, acc: Val) -> Val {
    if pairp(tys).is_none() {
        acc
    } else {
        let hd = xa_tr_ty_head(head(tys));
        xa_trmp_trig_heads(tail(tys), (if hd.is_none() { acc } else { cons(hd, acc) }))
    }
}

/// 28-bit FNV-1a style hash of a string's bytes from `h`, kept in fixnum range on every target.
pub fn xa_trmp_fnv(s: Val, i: Val, n: Val, h: Val) -> Val {
    if (i >= n) {
        h
    } else {
        xa_trmp_fnv(s, (i + 1), n, al_mod(((h ^ al_at(s, i)) * 16777619), 268435399))
    }
}

/// Generated-body identity of one compiled function: two independent hashes of its normalized definition record,
/// combined into one 56-bit value (never zero).
pub fn xa_trmp_gen_ident(txt: Val) -> Val {
    let n = txt.len();
    ((xa_trmp_fnv(txt, 0, n, 2166136261) * 268435456) ^ xa_trmp_fnv(txt, 0, n, 84696351))
}

/// `CAP_EXPORT __xat_gid:<fn> <identity>` object lines for every compiler-generated (`__xat_`) function of a unit:
/// the generated-body identity the linker requires to agree before it folds two units' definitions of one
/// generated symbol (carried in the CAP_EXPORT table under a name no function can take). `gctx` is the identity
/// context of `xa-trxu-gid-ctx`, which gives the members of a recursive generated group their group identity.
pub fn xa_trmp_fmt_gen_idents(names: Val, funs: Val, gctx: Val, objid: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let nm = head(names);
        let low = string_downcase(nm);
        let hit = (if (string_find(low, "__xat_", 0) >= 0) { xa_sb_get(nm, funs) } else { None });
        xa_trmp_fmt_gen_idents(tail(names), funs, gctx, objid, if hit.is_none() {
            acc
        } else {
            cons(
                xa_cat5(
                    "CAP_EXPORT ",
                    xa_xao_esc(concat("__xat_gid:", low)),
                    " ",
                    (xa_trxu_gid(nm, hit, gctx, objid)).to_string(),
                    "\n"
                ),
                acc
            )
        })
    }
}

/// Identity of one generated function: its arity, parameters and body, then its declared parameter and return
/// types (the instance signature, which drives its runtime guards), with the unit's own prefix removed.
pub fn xa_trmp_gid_of(nm: Val, hit: Val, sigs: Val, objid: Val) -> Val {
    let sh = (if sigs.is_none() { None } else { xa_sb_get(nm, sigs) });
    let txt = concat(format_sexp(xa_trmp_fn_body_rec(hit)), concat(" |sig ", (if sh.is_none() { "-" } else { format_sexp(tail(sh)) })));
    (1 | xa_trmp_gen_ident(xa_trmp_unprefix(txt, objid, 0, "")))
}

/// True for the head of a trait-system interface record a sibling interface may carry (Wave-T11 and Wave-T15).
pub fn xa_trmp_trait_meta_head_p(mh: Val) -> Val {
    xa_str_in(
        mh,
        "__xa_trait_meta",
        "__xa_impl_meta",
        "__xa_trait_meta2",
        "__xa_impl_meta2",
        "__xa_xif_feat"
    )
}

/// XAO1 CAP_EXPORT lines of a unit's public functions followed by its generated-body identities.
pub fn xa_trmp_fmt_cap_gid(pubs: Val, mod_: Val, objid: Val, acc: Val) -> Val {
    xa_trmp_fmt_gen_idents(xa_cmod_xcmfunord(mod_), xa_cmod_xcmfuns(mod_), xa_trxu_gid_ctx(xa_cmod_xcmfunord(mod_), xa_cmod_xcmfuns(mod_), xa_trmp_gid_sigs(mod_), objid), objid, xa_xao_fmt_cap_exports(pubs, mod_, acc))
}

/// Function signature table of a unit (`xa-cmod-typtbl`), whose parameter and return types join each identity.
pub fn xa_trmp_gid_sigs(mod_: Val) -> Val {
    let tt = xa_cmod_typtbl(mod_);
    if pairp(tt) {
        head(tt)
    } else {
        None
    }
}

/// XAO7 CAP_EXPORT map of a unit: its public functions' capability masks plus its generated-body identities.
pub fn xa_trmp_cexp_gid(pubs: Val, mod_: Val, objid: Val) -> Val {
    xa_trmp_gen_ident_put(xa_cmod_xcmfunord(mod_), xa_cmod_xcmfuns(mod_), xa_trxu_gid_ctx(xa_cmod_xcmfunord(mod_), xa_cmod_xcmfuns(mod_), xa_trmp_gid_sigs(mod_), objid), objid, xa_xao6_collect_cexp(pubs, mod_, HashMap::new()))
}

/// Puts the generated-body identity of every compiler-generated (`__xat_`) function of a unit into an XAO7
/// CAP_EXPORT map under `__xat_gid:<fn>` (the binary-object twin of `xa-trmp-fmt-gen-idents`).
pub fn xa_trmp_gen_ident_put(names: Val, funs: Val, gctx: Val, objid: Val, mp: Val) -> Val {
    if names.is_none() {
        mp
    } else {
        let nm = head(names);
        let low = string_downcase(nm);
        let hit = (if (string_find(low, "__xat_", 0) >= 0) { xa_sb_get(nm, funs) } else { None });
        xa_trmp_gen_ident_put(tail(names), funs, gctx, objid, if hit.is_none() {
            mp
        } else {
            map_put(mp, concat("__xat_gid:", low), xa_trxu_gid(nm, hit, gctx, objid))
        })
    }
}

/// The part of a compiled function record that describes the function itself: its arity, parameters and body,
/// without the unit-local function index that leads the record.
pub fn xa_trmp_fn_body_rec(hit: Val) -> Val {
    let r = tail(hit);
    if pairp(r) {
        tail(r)
    } else {
        r
    }
}

/// The definition text with every occurrence of the unit's own object id (the prefix of its unit-local symbols)
/// removed, so the identity of one generated body is the same in every unit that generates it.
pub fn xa_trmp_unprefix(s: Val, pfx: Val, i: Val, acc: Val) -> Val {
    let j = (if (pfx.len() == 0) { -1 } else { string_find(s, pfx, i) });
    if (j < 0) {
        concat(acc, (&s[i..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        xa_trmp_unprefix(s, pfx, (j + pfx.len()), concat(acc, (&s[i..j] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
    }
}

