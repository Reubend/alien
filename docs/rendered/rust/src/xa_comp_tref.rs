// [Alien pure view (rust) | 149 fns, 0 structs | 0 effectful]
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

/// Tests whether a lowercase effect token is the explicit empty effect set, which the effect normal form drops.
pub fn xa_tref_pure_tok_p(e: Val) -> Val {
    (e == "!pure")
}

/// Lowercase name (without `!`) of a symbol that is a valid effect variable, the def-header classifier's rule:
/// not `!pure`, `!unique`, a capability or an FBIP base; nil for anything else.
pub fn xa_tref_evar_name(x: Val) -> Val {
    if (symbolp(x) && (!x.is_none())) {
        let raw = x.to_string();
        if ((raw.len() < 2) || (al_at(raw, 0) == 33).is_none() || (string_find(raw, "/", 0) >= 0)) {
            None
        } else {
            let low = string_downcase((&raw[1..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            if ((low == "pure") ||
                (low == "unique") ||
                al_truthy(&(xa_cap_name_valid_p(low))) ||
                al_truthy(&(xa_type_fbip_base_p(low)))) {
                None
            } else {
                low
            }
        }
    } else {
        None
    }
}

/// Tests whether a datum is an effect token symbol: a capability, `!pure` or an effect variable (never an FBIP base).
pub fn xa_tref_efftok_p(x: Val) -> Val {
    (
        symbolp(x) &&
        (
            (!x.is_none()) &&
            ((!xa_eff_token_name(x).is_none()) && (string_downcase(x.to_string()) == "!unique").is_none())
        )
    )
}

/// Tests whether every element of a proper list is an effect token or a nested effect list.
pub fn xa_tref_efflist_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs).is_none() {
        None
    } else if al_truthy(&(xa_tref_efftok_p(head(xs)))) {
        xa_tref_efflist_p(tail(xs))
    } else if (pairp(head(xs)) && al_truthy(&(xa_tref_efflist_p1(head(xs))))) {
        xa_tref_efflist_p(tail(xs))
    } else {
        None
    }
}

/// Indirection keeping `xa-tref-efflist-p` free of non-tail direct self-recursion.
pub fn xa_tref_efflist_p1(xs: Val) -> Val {
    xa_tref_efflist_p(xs)
}

/// Tests whether a datum is an effect argument of an impl head or a constraint: an effect token, or a non-empty
/// list of them (`(!io !fs)`). A type target never qualifies (uniqueness-annotated types are not effect tokens).
pub fn xa_tref_effarg_p(x: Val) -> Val {
    if symbolp(x) {
        xa_tref_efftok_p(x)
    } else if pairp(x) {
        (if al_truthy(&(xa_asm_proper_list_p(x))) { xa_tref_efflist_p(x) } else { None })
    } else {
        None
    }
}

/// Splits trailing effect arguments off an application's argument list, returning `(types . effect-args)`.
pub fn xa_tref_split_args(xs: Val) -> Val {
    xa_tref_split_args_loop(reverse(xs), None)
}

/// Walk of `xa-tref-split-args` over the reversed list, collecting effect arguments from the end.
pub fn xa_tref_split_args_loop(rxs: Val, effs: Val) -> Val {
    if (pairp(rxs) && al_truthy(&(xa_tref_effarg_p(head(rxs))))) {
        xa_tref_split_args_loop(tail(rxs), cons(head(rxs), effs))
    } else {
        cons(reverse(rxs), effs)
    }
}

/// Tests whether string `a` sorts strictly before string `b` by byte value.
pub fn xa_tref_str_lt(a: Val, b: Val) -> Val {
    xa_tref_str_lt_loop(a, b, 0, a.len(), b.len())
}

/// Byte walk of `xa-tref-str-lt`.
pub fn xa_tref_str_lt_loop(a: Val, b: Val, i: Val, na: Val, nb: Val) -> Val {
    if (i >= nb) {
        None
    } else if (i >= na) {
        true
    } else if (al_at(a, i) < al_at(b, i)) {
        true
    } else if (al_at(a, i) > al_at(b, i)) {
        None
    } else {
        xa_tref_str_lt_loop(a, b, (i + 1), na, nb)
    }
}

/// Inserts one string into a sorted, duplicate-free list.
pub fn xa_tref_ins(s: Val, xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_obj_wasm_bs(acc, vec![s])
    } else if (s == head(xs)) {
        xa_obj_wasm_bs(acc, xs)
    } else if al_truthy(&(xa_tref_str_lt(s, head(xs)))) {
        xa_obj_wasm_bs(acc, cons(s, xs))
    } else {
        xa_tref_ins(s, tail(xs), cons(head(xs), acc))
    }
}

/// Normal form of a raw effect clause under the substitution `sigma` (an AVL from `"!e"` to a normal-form set):
/// symbols, strings and nested lists are flattened, each variable in `sigma` replaced by its (already normal) set,
/// which is never substituted again, `!pure` dropped, duplicates removed and the result sorted. A variable `sigma`
/// does not bind stays as its own `"!e"` atom.
pub fn xa_tref_norm(raw: Val, sigma: Val) -> Val {
    xa_tref_norm_loop(vec![raw], sigma, None)
}

/// Explicit-stack walk of `xa-tref-norm`.
pub fn xa_tref_norm_loop(stk: Val, sigma: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if x.is_none() {
            xa_tref_norm_loop(rem, sigma, acc)
        } else if pairp(x) {
            xa_tref_norm_loop(cons(head(x), cons(tail(x), rem)), sigma, acc)
        } else if (symbolp(x) || stringp(x)) {
            let s = string_downcase(x.to_string());
            let h = (if sigma.is_none() { None } else { xa_avl_get(s, sigma) });
            if al_truthy(&(xa_tref_pure_tok_p(s))) {
                xa_tref_norm_loop(rem, sigma, acc)
            } else if (!h.is_none()) {
                xa_tref_norm_loop(rem, sigma, xa_tref_union(tail(h), acc))
            } else {
                xa_tref_norm_loop(rem, sigma, xa_tref_ins(s, acc, None))
            }
        } else {
            xa_tref_norm_loop(rem, sigma, acc)
        }
    }
}

/// Union of two normal-form sets.
pub fn xa_tref_union(as_: Val, bs: Val) -> Val {
    if as_.is_none() {
        bs
    } else {
        xa_tref_union(tail(as_), xa_tref_ins(head(as_), bs, None))
    }
}

/// Tests whether two normal-form sets are equal.
pub fn xa_tref_set_eq_p(as_: Val, bs: Val) -> Val {
    (format_sexp(as_) == format_sexp(bs))
}

/// Display text of a normal-form set for diagnostics: `!pure`, `!fs` or `(!fs !io)`.
pub fn xa_tref_show(set_2: Val) -> Val {
    if set_2.is_none() {
        "!pure"
    } else if tail(set_2).is_none() {
        head(set_2)
    } else {
        concat("(", concat(xa_trmp_join(set_2, " ", ""), ")"))
    }
}

/// Tests whether a normal-form set satisfies a required set under a variance: subset (covariant), superset
/// (contravariant) or equality (invariant).
pub fn xa_tref_var_ok_p(var: Val, eff: Val, req: Val) -> Val {
    if (var == "co") {
        xa_tr_eff_subset_p(eff, req)
    } else if (var == "contra") {
        xa_tr_eff_subset_p(req, eff)
    } else {
        xa_tref_set_eq_p(eff, req)
    }
}

/// Diagnostic word of a variance string.
pub fn xa_tref_var_word(var: Val) -> Val {
    if (var == "co") {
        "covariant"
    } else if (var == "contra") {
        "contravariant"
    } else {
        "invariant"
    }
}

/// Effect parameters of a trait header `(T a ... !e ...)` as lowercase `"!e"` strings, validated: an effect
/// parameter carries no constraints, is a valid effect variable name and is declared once.
pub fn xa_tref_hdr_eps(xs: Val, disp: Val, seen: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        reverse(acc)
    } else if (pairp(head(xs)) && al_truthy(&(xa_sym_bang_p(head(head(xs)))))) {
        panic!("{}", concat("Trait error: effect parameter ", concat(head(head(xs)).to_string(), concat(" of trait ", concat(disp, " cannot carry trait constraints")))));
    } else if xa_sym_bang_p(head(xs)).is_none() {
        xa_tref_hdr_eps(tail(xs), disp, seen, acc)
    } else {
        let nm = xa_tref_evar_name(head(xs));
        let s = string_downcase(head(xs).to_string());
        if nm.is_none() {
            panic!("{}", concat("Trait error: invalid effect parameter ", concat(head(xs).to_string(), concat(" in the header of trait ", disp))));
        } else if al_truthy(&(xa_sb_has_p(s, seen))) {
            panic!("{}", concat("Trait error: trait ", concat(disp, concat(" declares effect parameter ", concat(head(xs).to_string(), " twice")))));
        } else {
            xa_tref_hdr_eps(tail(xs), disp, xa_avl_put(s, true, seen), cons(s, acc))
        }
    }
}

/// The header of a trait with its effect parameters removed (the type parameter part `xa-trmp-chk-tparams` reads).
pub fn xa_tref_hdr_types(xs: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_sym_bang_p(head(xs)))) {
        xa_tref_hdr_types(tail(xs), acc)
    } else if (pairp(head(xs)) && al_truthy(&(xa_sym_bang_p(head(head(xs)))))) {
        xa_tref_hdr_types(tail(xs), acc)
    } else {
        xa_tref_hdr_types(tail(xs), cons(head(xs), acc))
    }
}

/// Effect parameters `("!e" ...)` of a trait header read from the form alone (declaration-only: Pass A validates
/// them with `xa-tref-hdr-eps`), so a unit's interface instantiates them without the trait record.
pub fn xa_tref_hdr_evars(xs: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_tref_evar_name(head(xs)))) {
        xa_tref_hdr_evars(tail(xs), cons(string_downcase(head(xs).to_string()), acc))
    } else {
        xa_tref_hdr_evars(tail(xs), acc)
    }
}

/// Tests whether a normalized effect name is acceptable in a method clause: a capability, `!pure` or a declared
/// effect parameter of the trait.
pub fn xa_tref_eff_ok_p(e: Val, eps: Val) -> Val {
    al_or(
        xa_tref_pure_tok_p(e),
        || al_or(
            xa_str_in_list_p(e, eps),
            || if (e.len() > 1) {
                if (al_at(e, 0) == 33) {
                    xa_cap_name_valid_p((&e[1..e.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
                } else {
                    None
                }
            } else {
                None
            }
        )
    )
}

/// Rule 2: every entry of a method effect clause is a capability, `!pure` or a declared effect parameter.
pub fn xa_tref_chk_clause(effs: Val, eps: Val, mdisp: Val, tdisp: Val) -> Val {
    if pairp(effs).is_none() {
        true
    } else if al_truthy(&(xa_tref_eff_ok_p(head(effs), eps))) {
        xa_tref_chk_clause(tail(effs), eps, mdisp, tdisp)
    } else {
        panic!("{}", concat("Trait error: undeclared effect variable ", concat(head(effs), concat(" in method ", concat(mdisp, concat(" of trait ", tdisp))))));
    }
}

/// Rule 3 companion: every effect variable written inside a method signature type (a `fn` effect slot) is a
/// declared effect parameter of the trait.
pub fn xa_tref_chk_sig_vars(stk: Val, eps: Val, mdisp: Val, tdisp: Val) -> Val {
    if stk.is_none() {
        true
    } else if pairp(head(stk)) {
        xa_tref_chk_sig_vars(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), eps, mdisp, tdisp)
    } else if (al_truthy(&(xa_tref_evar_name(head(stk)))) &&
        (xa_str_in_list_p(string_downcase(head(stk).to_string()), eps)).is_none()) {
        panic!("{}", concat("Trait error: undeclared effect variable ", concat(string_downcase(head(stk).to_string()), concat(" in method ", concat(mdisp, concat(" of trait ", tdisp))))));
    } else {
        xa_tref_chk_sig_vars(tail(stk), eps, mdisp, tdisp)
    }
}

/// Polarity walk of rule 5 over `((type . polarity) ...)`: an effect parameter in a `fn` effect slot or a method
/// clause is recorded at the current polarity, a `fn` parameter flips it. Returns the AVL `"!e|+"` / `"!e|-"`.
pub fn xa_tref_occ_loop(stk: Val, eps: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let ty = head(head(stk));
        let pol = tail(head(stk));
        let rem = tail(stk);
        if ty.is_none() {
            xa_tref_occ_loop(rem, eps, acc)
        } else if (symbolp(ty) || stringp(ty)) {
            let s = string_downcase(ty.to_string());
            xa_tref_occ_loop(rem, eps, if al_truthy(&(xa_str_in_list_p(s, eps))) {
                xa_avl_put(concat(s, (if al_truthy(&(pol)) { "|+" } else { "|-" })), true, acc)
            } else {
                acc
            })
        } else if (pairp(ty) &&
            symbolp(head(ty)) &&
            (string_downcase(head(ty).to_string()) == "fn") &&
            pairp(tail(ty))) {
            xa_tref_occ_loop(xa_tref_occ_fn(ty, pol, rem), eps, acc)
        } else if (pairp(ty) &&
            (al_truthy(&(xa_tref_cov_head_p(head(ty)))) ||
                al_truthy(&(xa_tref_strs_p(ty))) ||
                al_truthy(&(xa_tref_efflist_p(ty))))) {
            xa_tref_occ_loop(xa_ffi_push_env_exprs(ty, pol, rem), eps, acc)
        } else if pairp(ty) {
            xa_tref_occ_loop(xa_ffi_push_env_exprs(tail(ty), pol, xa_ffi_push_env_exprs(tail(ty), (!al_truthy(&(pol))), rem)), eps, acc)
        } else {
            xa_tref_occ_loop(rem, eps, acc)
        }
    }
}

/// Tests whether a list holds only strings (a parsed method effect clause).
pub fn xa_tref_strs_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (pairp(xs) && stringp(head(xs))) {
        xa_tref_strs_p(tail(xs))
    } else {
        None
    }
}

/// Tests whether a type constructor head is a builtin container whose element types are read only (covariant
/// positions). Every other applied type, a user struct or data type or a dyn nominal whose own effect parameters
/// may be contravariant, counts its arguments at both polarities, so an effect parameter there is invariant.
pub fn xa_tref_cov_head_p(h: Val) -> Val {
    if symbolp(h) {
        if (!h.is_none()) {
            xa_str_in(
                string_downcase(h.to_string()),
                "list",
                "vec",
                "pvec",
                "?",
                "or",
                "tuple",
                "values",
                "map",
                "record",
                "future"
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Pushes the parts of a `(fn (A ...) R [E])` type: arguments at the flipped polarity, result and effect slot at
/// the current one.
pub fn xa_tref_occ_fn(ty: Val, pol: Val, rem: Val) -> Val {
    let args = nth(1, ty);
    let tail_2 = tail(tail(ty));
    xa_ffi_push_env_exprs(
        (if al_truthy(&(xa_asm_proper_list_p(args))) { args } else { vec![args] }),
        (!al_truthy(&(pol))),
        xa_ffi_push_env_exprs(tail_2, pol, rem)
    )
}

/// Seeds the polarity walk with each method: its clause and result positive, its parameters negative.
pub fn xa_tref_occ_seed(recs: Val, acc: Val) -> Val {
    if recs.is_none() {
        acc
    } else {
        let r = head(recs);
        xa_tref_occ_seed(tail(recs), cons(
            cons(nth(4, r), true),
            cons(cons(nth(3, r), true), xa_ffi_push_env_exprs(xa_trmp_pair_tys(nth(2, r), None), None, acc))
        ))
    }
}

/// Variance strings of each effect parameter from the polarity table, failing on a parameter no method uses.
pub fn xa_tref_variances(eps: Val, occ: Val, tdisp: Val, acc: Val) -> Val {
    if eps.is_none() {
        reverse(acc)
    } else {
        let e = head(eps);
        let p = xa_sb_has_p(concat(e, "|+"), occ);
        let n = xa_sb_has_p(concat(e, "|-"), occ);
        if (p.is_none() && n.is_none()) {
            panic!("{}", concat("Trait error: effect parameter ", concat(e, concat(" of trait ", concat(tdisp, " is not used by any method")))));
        } else {
            xa_tref_variances(tail(eps), occ, tdisp, cons(
                (if (al_truthy(&(p)) && al_truthy(&(n))) { "inv" } else { (if al_truthy(&(p)) { "co" } else { "contra" }) }),
                acc
            ))
        }
    }
}

/// Rules 2 to 5 over the parsed method records of one trait: validates every clause and signature effect variable
/// and returns the record slot `(eps variances)`, or nil for a trait without effect parameters.
pub fn xa_tref_chk_trait(recs: Val, eps: Val, tdisp: Val) -> Val {
    let _c = xa_tref_chk_recs(recs, eps, tdisp);
    if eps.is_none() {
        None
    } else {
        vec![
            eps,
            xa_tref_variances(eps, xa_tref_occ_loop(xa_tref_occ_seed(recs, None), eps, None), tdisp, None)
        ]
    }
}

/// Clause and signature checks of every method record.
pub fn xa_tref_chk_recs(recs: Val, eps: Val, tdisp: Val) -> Val {
    if recs.is_none() {
        true
    } else {
        let r = head(recs);
        let _c = xa_tref_chk_clause(nth(4, r), eps, nth(1, r), tdisp);
        let _s = xa_tref_chk_sig_vars(vec![xa_trmp_pair_tys(nth(2, r), None), nth(3, r)], eps, nth(1, r), tdisp);
        xa_tref_chk_recs(tail(recs), eps, tdisp)
    }
}

/// Effect slot `(eps variances)` of a trait record, or nil.
pub fn xa_tref_trec_eff(trec: Val) -> Val {
    xa_nth_safe(8, trec)
}

/// Effect parameters `("!e" ...)` of a trait record.
pub fn xa_tref_trec_eps(trec: Val) -> Val {
    let s = xa_tref_trec_eff(trec);
    if pairp(s) {
        head(s)
    } else {
        None
    }
}

/// Variances of a trait record's effect parameters, in header order.
pub fn xa_tref_trec_vars(trec: Val) -> Val {
    let s = xa_tref_trec_eff(trec);
    if pairp(s) {
        nth(1, s)
    } else {
        None
    }
}

/// A Wave-T15 trait record extended with its effect slot (slot 7 keeps the seeded defaulted list or nil).
pub fn xa_tref_trec_with_eff(rec: Val, eff: Val) -> Val {
    if eff.is_none() {
        rec
    } else {
        xa_append_fast(rec, (if (xa_list_len(rec) == 7) { vec![None, eff] } else { vec![eff] }))
    }
}

/// Substitutes the effect variables of `sigma` (an AVL `"!e"` -> normal-form set) inside a type or body: a bare
/// variable becomes its rendered set, an effect list mentioning one is re-normalized; quoted data is left alone.
pub fn xa_tref_subst(x: Val, sigma: Val) -> Val {
    if sigma.is_none() {
        x
    } else if x.is_none() {
        x
    } else if symbolp(x) {
        let h = xa_avl_get(string_downcase(x.to_string()), sigma);
        if (al_truthy(&(h)) && al_truthy(&(xa_sym_bang_p(x)))) {
            xa_tr_stub_caps(tail(h))
        } else {
            x
        }
    } else if pairp(x) {
        if (symbolp(head(x)) && (!head(x).is_none()) && (string_downcase(head(x).to_string()) == "quote")) {
            x
        } else if (al_truthy(&(xa_asm_proper_list_p(x))) &&
            al_truthy(&(xa_tref_efflist_p(x))) &&
            al_truthy(&(xa_tref_mentions_p(x, sigma)))) {
            xa_tr_stub_caps(xa_tref_norm(x, sigma))
        } else if (symbolp(head(x)) && (!head(x).is_none()) && (string_downcase(head(x).to_string()) == "lambda")) {
            xa_tref_drop_pure_clause(xa_tref_subst_elems(x, sigma, None), None)
        } else {
            xa_tref_subst_elems(x, sigma, None)
        }
    } else {
        x
    }
}

/// Substitutes inside each element of a list (an improper tail is kept as written), so only a whole list in an
/// element position is ever read as an effect list, never the tail of an enclosing one.
pub fn xa_tref_subst_elems(xs: Val, sigma: Val, acc: Val) -> Val {
    if pairp(xs) {
        xa_tref_subst_elems(tail(xs), sigma, cons(xa_tref_subst1(head(xs), sigma), acc))
    } else {
        xa_obj_wasm_bs(acc, xs)
    }
}

/// Tests whether a datum is the `!pure` symbol, which a definition or lambda clause may not spell out.
pub fn xa_tref_pure_sym_p(x: Val) -> Val {
    (symbolp(x) && ((!x.is_none()) && (string_downcase(x.to_string()) == "!pure")))
}

/// Removes a `!pure` clause written right after `-> R` in a lambda form (left there by substituting a pure set).
pub fn xa_tref_drop_pure_clause(xs: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        xa_obj_wasm_bs(acc, xs)
    } else if (symbolp(head(xs)) &&
        (head(xs).to_string() == "->") &&
        pairp(tail(xs)) &&
        pairp(tail(tail(xs))) &&
        al_truthy(&(xa_tref_pure_sym_p(nth(2, xs))))) {
        xa_obj_wasm_bs(acc, cons(head(xs), cons(nth(1, xs), tail(tail(tail(xs))))))
    } else {
        xa_tref_drop_pure_clause(tail(xs), cons(head(xs), acc))
    }
}

/// Indirection keeping `xa-tref-subst` free of non-tail direct self-recursion.
pub fn xa_tref_subst1(x: Val, sigma: Val) -> Val {
    xa_tref_subst(x, sigma)
}

/// Tests whether a flat or nested effect list names a variable bound by `sigma`.
pub fn xa_tref_mentions_p(x: Val, sigma: Val) -> Val {
    if x.is_none() {
        None
    } else if pairp(x) {
        al_or(xa_tref_mentions_p1(head(x), sigma), || xa_tref_mentions_p1(tail(x), sigma))
    } else if symbolp(x) {
        (!((xa_avl_get(string_downcase(x.to_string()), sigma)).is_none()))
    } else {
        None
    }
}

/// Indirection keeping `xa-tref-mentions-p` free of non-tail direct self-recursion.
pub fn xa_tref_mentions_p1(x: Val, sigma: Val) -> Val {
    xa_tref_mentions_p(x, sigma)
}

/// Substitutes `sigma` in the declared types of a parsed parameter list `((name . type) ...)`.
pub fn xa_tref_subst_ps(ps: Val, sigma: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else {
        xa_tref_subst_ps(tail(ps), sigma, cons(cons(head(head(ps)), xa_tref_subst(tail(head(ps)), sigma)), acc))
    }
}

/// Replaces element `i` of a list.
pub fn xa_tref_put_nth(xs: Val, i: Val, v: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        reverse(acc)
    } else if (i == 0) {
        xa_obj_wasm_bs(acc, cons(v, tail(xs)))
    } else {
        xa_tref_put_nth(tail(xs), (i - 1), v, cons(head(xs), acc))
    }
}

/// Trait method records instantiated at one impl's effect substitution (rules 8 and 15): parameter and result
/// types, the effect clause (in normal form) and a default body all see `sigma`.
pub fn xa_tref_sigma_recs(recs: Val, sigma: Val, acc: Val) -> Val {
    if recs.is_none() {
        reverse(acc)
    } else {
        let r = head(recs);
        let r2 = xa_tref_put_nth(r, 2, xa_tref_subst_ps(nth(2, r), sigma, None), None);
        let r3 = xa_tref_put_nth(r2, 3, xa_tref_subst(nth(3, r), sigma), None);
        let r4 = xa_tref_put_nth(r3, 4, xa_tref_norm(nth(4, r), sigma), None);
        let r7 = if (xa_nth_safe(7, r)).is_none() {
            r4
        } else {
            xa_tref_put_nth(r4, 7, xa_tref_subst(nth(7, r), sigma), None)
        };
        xa_tref_sigma_recs(tail(recs), sigma, cons(r7, acc))
    }
}

/// A `def` tail `(params [-> R] [clause] body ...)` instantiated at `sigma` as `xa-tref-sigma-recs` instantiates a
/// method record: parameter and result types substituted, the clause in normal form (a pure one dropped, as a `def`
/// may not spell `!pure`) and the body kept as written. A nil `sigma` keeps the tail unchanged.
pub fn xa_tref_sig_tail(tl: Val, sigma: Val) -> Val {
    if (sigma.is_none() || pairp(tl).is_none()) {
        tl
    } else {
        let sig = xa_split_defun_sig(tail(tl));
        let set_2 = (if al_truthy(&(nth(2, sig))) { xa_tref_norm(nth(3, sig), sigma) } else { None });
        let rest = (if set_2.is_none() { nth(4, sig) } else { cons(xa_tr_stub_caps(set_2), nth(4, sig)) });
        cons(
            xa_tref_subst(head(tl), sigma),
            if al_truthy(&(head(sig))) {
                cons(sym("->"), cons(xa_tref_subst(nth(1, sig), sigma), rest))
            } else {
                rest
            }
        )
    }
}

/// Builds the substitution AVL from parallel lists of effect parameter names and normal-form sets.
pub fn xa_tref_mk_sigma(eps: Val, sets: Val, acc: Val) -> Val {
    if eps.is_none() {
        acc
    } else {
        xa_tref_mk_sigma(tail(eps), (if pairp(sets) { tail(sets) } else { None }), xa_avl_put(head(eps), (if pairp(sets) { head(sets) } else { None }), acc))
    }
}

/// The trait application of an impl form exactly as written (effect arguments included).
pub fn xa_tref_impl_raw_hdr(f: Val) -> Val {
    if al_truthy(&(xa_trmp_pimpl_form_p(f))) {
        nth(2, f)
    } else if pairp(tail(f)) {
        nth(1, f)
    } else {
        None
    }
}

/// Strips trailing effect arguments from a trait application `(Trait T ... E ...)`.
pub fn xa_tref_strip_app(h: Val) -> Val {
    if (pairp(h) && pairp(tail(h))) {
        cons(head(h), head(xa_tref_split_args(tail(h))))
    } else {
        h
    }
}

/// Trailing effect arguments of an impl form's trait application.
pub fn xa_tref_impl_effargs(f: Val) -> Val {
    let h = xa_tref_impl_raw_hdr(f);
    if (pairp(h) && pairp(tail(h))) {
        tail(xa_tref_split_args(tail(h)))
    } else {
        None
    }
}

/// Tests whether a datum is the `:where` keyword.
pub fn xa_tref_where_kw_p(x: Val) -> Val {
    (symbolp(x) && ((!x.is_none()) && (string_downcase(x.to_string()) == ":where")))
}

/// Splits a parameterized impl's parameter list into `(type-params effect-params where-constraints)`, the effect
/// parameters as validated lowercase `"!e"` strings.
pub fn xa_tref_pimpl_split(xs: Val, tdisp: Val, tps: Val, eps: Val, seen: Val) -> Val {
    if pairp(xs).is_none() {
        vec![reverse(tps), reverse(eps), None]
    } else if al_truthy(&(xa_tref_where_kw_p(head(xs)))) {
        vec![reverse(tps), reverse(eps), tail(xs)]
    } else if al_truthy(&(xa_sym_bang_p(head(xs)))) {
        let nm = xa_tref_evar_name(head(xs));
        let s = string_downcase(head(xs).to_string());
        if (nm.is_none() || al_truthy(&(xa_sb_has_p(s, seen)))) {
            panic!("{}", concat("Impl error: invalid effect parameter ", concat(head(xs).to_string(), concat(" of impl of trait ", tdisp))));
        } else {
            xa_tref_pimpl_split(tail(xs), tdisp, tps, cons(s, eps), xa_avl_put(s, true, seen))
        }
    } else {
        xa_tref_pimpl_split(tail(xs), tdisp, cons(head(xs), tps), eps, seen)
    }
}

/// Normal form of one effect argument, every variable it names checked against the declared effect parameters
/// `ieps` (a concrete impl declares none, so any variable fails with the rule 7 message).
pub fn xa_tref_effarg_set(a: Val, ieps: Val, tdisp: Val, tydisp: Val, pimpl: Val) -> Val {
    let set_2 = xa_tref_norm(a, None);
    xa_tref_chk_set_vars(set_2, set_2, ieps, tdisp, tydisp, pimpl)
}

/// Variable check of `xa-tref-effarg-set`, returning the set.
pub fn xa_tref_chk_set_vars(xs: Val, set_2: Val, ieps: Val, tdisp: Val, tydisp: Val, pimpl: Val) -> Val {
    if xs.is_none() {
        set_2
    } else if (al_truthy(&(xa_tref_eff_ok_p(head(xs), None))) ||
        al_truthy(&(xa_str_in_list_p(head(xs), ieps)))) {
        xa_tref_chk_set_vars(tail(xs), set_2, ieps, tdisp, tydisp, pimpl)
    } else if pimpl.is_none() {
        panic!("{}", concat("Impl error: concrete impl of trait ", concat(tdisp, concat(" for ", concat(tydisp, concat(" cannot use effect variable ", head(xs)))))));
    } else {
        panic!("{}", concat("Impl error: impl of trait ", concat(tdisp, concat(" for ", concat(tydisp, concat(" uses undeclared effect variable ", head(xs)))))));
    }
}

/// Normal-form sets of a list of effect arguments.
pub fn xa_tref_effarg_sets(as_: Val, ieps: Val, tdisp: Val, tydisp: Val, pimpl: Val, acc: Val) -> Val {
    if pairp(as_).is_none() {
        reverse(acc)
    } else {
        xa_tref_effarg_sets(tail(as_), ieps, tdisp, tydisp, pimpl, cons(xa_tref_effarg_set(head(as_), ieps, tdisp, tydisp, pimpl), acc))
    }
}

/// Pads a list of sets with pure sets up to length n.
pub fn xa_tref_pad(sets: Val, n: Val, acc: Val) -> Val {
    if (n <= 0) {
        reverse(acc)
    } else if pairp(sets) {
        xa_tref_pad(tail(sets), (n - 1), cons(head(sets), acc))
    } else {
        xa_tref_pad(None, (n - 1), cons(None, acc))
    }
}

/// Parses the `:where` effect constraints of a parameterized impl or a generic header into
/// `((trait-low (type ...) (set ...)) ...)`; equality constraints are skipped and every variable a set names
/// must be one of `ieps`.
pub fn xa_tref_wcons(cs: Val, ieps: Val, ctxname: Val, ctx: Val, acc: Val) -> Val {
    if pairp(cs).is_none() {
        reverse(acc)
    } else if (pairp(head(cs)).is_none() ||
        al_truthy(&(xa_trmp_eq_con_p(head(cs)))) ||
        symbolp(head(head(cs))).is_none()) {
        xa_tref_wcons(tail(cs), ieps, ctxname, ctx, acc)
    } else {
        let c = head(cs);
        let tlow = string_downcase(head(c).to_string());
        let sp = xa_tref_split_args(tail(c));
        let trec = xa_trmp_trec(tlow, ctx);
        let n = xa_list_len(xa_tref_trec_eps(trec));
        let _n = if (xa_list_len(tail(sp)) > n) {
            panic!("{}", concat("Type error: constraint ", concat(format_sexp(c), concat(" in ", concat(ctxname, concat(" gives more effect arguments than trait ", concat(head(c).to_string(), " declares")))))))
        } else {
            true
        };
        let sets = xa_tref_pad(xa_tref_wc_sets(tail(sp), ieps, c, ctxname, None), n, None);
        xa_tref_wcons(tail(cs), ieps, ctxname, ctx, cons(vec![tlow, head(sp), sets], acc))
    }
}

/// Normal-form effect arguments of one constraint, variables checked against `ieps`.
pub fn xa_tref_wc_sets(as_: Val, ieps: Val, c: Val, ctxname: Val, acc: Val) -> Val {
    if pairp(as_).is_none() {
        reverse(acc)
    } else {
        let set_2 = xa_tref_norm(head(as_), None);
        let bad = xa_tref_first_undeclared(set_2, ieps);
        if al_truthy(&(bad)) {
            panic!("{}", concat("Type error: undeclared effect variable ", concat(bad, concat(" in constraint ", concat(format_sexp(c), concat(" of ", ctxname))))));
        } else {
            xa_tref_wc_sets(tail(as_), ieps, c, ctxname, cons(set_2, acc))
        }
    }
}

/// First entry of a set that is neither a capability nor one of `ieps`, or nil.
pub fn xa_tref_first_undeclared(set_2: Val, ieps: Val) -> Val {
    if set_2.is_none() {
        None
    } else if (al_truthy(&(xa_tref_eff_ok_p(head(set_2), None))) ||
        al_truthy(&(xa_str_in_list_p(head(set_2), ieps)))) {
        xa_tref_first_undeclared(tail(set_2), ieps)
    } else {
        head(set_2)
    }
}

/// Tests whether an effect parameter occurs in the effect position of a parsed constraint list.
pub fn xa_tref_determined_p(e: Val, wcons: Val) -> Val {
    if wcons.is_none() {
        None
    } else if al_truthy(&(xa_tref_in_sets_p(e, nth(2, head(wcons))))) {
        true
    } else {
        xa_tref_determined_p(e, tail(wcons))
    }
}

/// Tests whether a name occurs in any set of a list.
pub fn xa_tref_in_sets_p(e: Val, sets: Val) -> Val {
    if sets.is_none() {
        None
    } else if al_truthy(&(xa_str_in_list_p(e, head(sets)))) {
        true
    } else {
        xa_tref_in_sets_p(e, tail(sets))
    }
}

/// Rule 9: every effect parameter of a parameterized impl is determined by one of its `:where` constraints.
pub fn xa_tref_chk_determined(ieps: Val, wcons: Val, tdisp: Val) -> Val {
    if ieps.is_none() {
        true
    } else if al_truthy(&(xa_tref_determined_p(head(ieps), wcons))) {
        xa_tref_chk_determined(tail(ieps), wcons, tdisp)
    } else {
        panic!("{}", concat("Impl error: effect parameter ", concat(head(ieps), concat(" of impl of trait ", concat(tdisp, " is not determined by a :where constraint")))));
    }
}

/// Rule 10: a constraint shorthand `(a Trait)` naming an effect-parameterized trait is rejected.
pub fn xa_tref_chk_shorthand(cps: Val, ctxname: Val, ctx: Val) -> Val {
    if cps.is_none() {
        true
    } else {
        let _c = xa_tref_chk_short_1(head(head(cps)), tail(head(cps)), ctxname, ctx);
        xa_tref_chk_shorthand(tail(cps), ctxname, ctx)
    }
}

/// Checks the traits of one shorthand-constrained parameter.
pub fn xa_tref_chk_short_1(v: Val, ts: Val, ctxname: Val, ctx: Val) -> Val {
    if ts.is_none() {
        true
    } else if pairp(xa_tref_trec_eps(xa_trmp_trec(string_downcase(head(ts).to_string()), ctx))) {
        let tn = head(ts).to_string();
        panic!("{}", concat("Type error: constraint (", concat(v, concat(" ", concat(tn, concat(") in ", concat(ctxname, concat(" must give the effect arguments of trait ", concat(tn, concat("; write :where (", concat(tn, concat(" ", concat(v, " !e)")))))))))))));
    } else {
        xa_tref_chk_short_1(v, tail(ts), ctxname, ctx)
    }
}

/// Adds the traits of every unary `:where` constraint `(Trait v)` to the matching impl variable's bound list, so
/// instance selection checks them like shorthand bounds.
pub fn xa_tref_merge_ivars(ivars: Val, wcons: Val, acc: Val) -> Val {
    if ivars.is_none() {
        reverse(acc)
    } else {
        let v = head(ivars);
        xa_tref_merge_ivars(tail(ivars), wcons, cons(cons(head(v), xa_append_fast(tail(v), xa_tref_unary_traits(head(v), wcons, None))), acc))
    }
}

/// Trait names of the unary constraints naming one variable.
pub fn xa_tref_unary_traits(v: Val, wcons: Val, acc: Val) -> Val {
    if wcons.is_none() {
        reverse(acc)
    } else if ((tail(nth(1, head(wcons)))).is_none() &&
        symbolp(head(nth(1, head(wcons)))) &&
        (string_downcase((head(nth(1, head(wcons)))).to_string()) == v)) {
        xa_tref_unary_traits(v, tail(wcons), cons(head(head(wcons)), acc))
    } else {
        xa_tref_unary_traits(v, tail(wcons), acc)
    }
}

/// Effect analysis of one impl: validates its effect arguments, effect parameters and `:where` constraints and
/// returns `(sigma sets ieps wcons)`, `sigma` binding the trait's effect parameters to the impl's arguments.
pub fn xa_tref_impl_eff(f: Val, trec: Val, tdisp: Val, tydisp: Val, pimpl: Val, ieps: Val, wcs: Val, ctx: Val) -> Val {
    let teps = xa_tref_trec_eps(trec);
    let eargs = xa_tref_impl_effargs(f);
    let _k = if (xa_list_len(eargs) > xa_list_len(teps)) {
        panic!("{}", concat("Impl error: impl of trait ", concat(tdisp, concat(" for ", concat(tydisp, concat(" gives ", concat(xa_list_len(eargs).to_string(), concat(" effect arguments, but the trait declares ", concat(xa_list_len(teps).to_string(), " effect parameters")))))))))
    } else {
        true
    };
    let sets = xa_tref_pad(xa_tref_effarg_sets(eargs, ieps, tdisp, tydisp, pimpl, None), xa_list_len(teps), None);
    let wcons = xa_tref_wcons(wcs, ieps, concat("impl of trait ", tdisp), ctx, None);
    let _d = xa_tref_chk_determined(ieps, wcons, tdisp);
    vec![xa_tref_mk_sigma(teps, sets, None), sets, ieps, wcons]
}

/// Header symbols a parameterized impl's templates take: its type parameters (shorthand bounds kept), its effect
/// parameters and its `:where` tail, so Pass B checks the constraints like any constrained generic.
pub fn xa_tref_pimpl_hps(hps: Val, ieps: Val, wcs: Val) -> Val {
    xa_append_fast(
        hps,
        xa_append_fast(
            xa_mac_strs_to_syms(ieps, None),
            (if pairp(wcs) { cons(sym(":where"), wcs) } else { None })
        )
    )
}

/// Registers one impl's effect record: `ie:<trait>|<ident>` -> sets for a concrete impl, `pe:<trait>|<comp>` ->
/// `(ieps sets wcons)` for a parameterized one; an impl of a trait without effect parameters records nothing.
pub fn xa_tref_reg(tlow: Val, trec: Val, pimpl: Val, ident: Val, comp: Val, ie: Val, ctx: Val) -> Val {
    if xa_tref_trec_eps(trec).is_none() {
        ctx
    } else if al_truthy(&(pimpl)) {
        xa_avl_put(concat("pe:", xa_tr_k2(tlow, comp)), vec![nth(2, ie), nth(1, ie), nth(3, ie)], ctx)
    } else {
        xa_avl_put(concat("ie:", xa_tr_k2(tlow, ident)), nth(1, ie), ctx)
    }
}

/// Normal-form effect sets of the instance of a trait at a concrete tuple, one per effect parameter: a concrete
/// impl's recorded arguments, a parameterized impl's arguments with its determined parameters bound to the union
/// of their constraints' instance effects, and pure sets for an impl with no record (Wave-T11 seeding).
pub fn xa_tref_inst_effs(tlow: Val, tys: Val, ctx: Val, d: Val) -> Val {
    let trec = xa_trmp_trec(tlow, ctx);
    let n = xa_list_len(xa_tref_trec_eps(trec));
    let ident = xa_trmp_tuple_ident(tys);
    let ie = if (al_truthy(&(ident)) && (n > 0)) {
        xa_avl_get(concat("ie:", xa_tr_k2(tlow, ident)), ctx)
    } else {
        None
    };
    if (n == 0) {
        None
    } else if (!ie.is_none()) {
        tail(ie)
    } else if ((d > xa_tr_depth_cap()) ||
        (al_truthy(&(ident)) && al_truthy(&(xa_sb_has_p(concat("i:", xa_tr_k2(tlow, ident)), ctx))))) {
        xa_tref_pad(None, n, None)
    } else {
        xa_tref_pimpl_effs(tlow, tys, n, ctx, d)
    }
}

/// The parameterized-impl case of `xa-tref-inst-effs`.
pub fn xa_tref_pimpl_effs(tlow: Val, tys: Val, n: Val, ctx: Val, d: Val) -> Val {
    let pm = xa_trmp_match_pimpl(tys, xa_trmp_pp_of(tlow, ctx));
    let pe = if pm.is_none() {
        None
    } else {
        xa_avl_get(concat("pe:", xa_tr_k2(tlow, xa_trmp_patterns_comp(head(head(pm)), None))), ctx)
    };
    if pe.is_none() {
        xa_tref_pad(None, n, None)
    } else {
        let info = tail(pe);
        let sigma = xa_tref_det_sigma(nth(0, info), nth(2, info), tail(pm), ctx, d, None);
        xa_tref_pad(xa_tref_norm_sets(nth(1, info), sigma, None), n, None)
    }
}

/// Normal forms of a list of sets under a substitution.
pub fn xa_tref_norm_sets(sets: Val, sigma: Val, acc: Val) -> Val {
    if sets.is_none() {
        reverse(acc)
    } else {
        xa_tref_norm_sets(tail(sets), sigma, cons(xa_tref_norm(head(sets), sigma), acc))
    }
}

/// Binds each determined effect parameter to the union, over the constraints naming it, of the constraint
/// instance's effects at that position; `env` instantiates the constraints' type arguments.
pub fn xa_tref_det_sigma(eps: Val, wcons: Val, env: Val, ctx: Val, d: Val, acc: Val) -> Val {
    if eps.is_none() {
        acc
    } else {
        xa_tref_det_sigma(tail(eps), wcons, env, ctx, d, xa_avl_put(head(eps), xa_tref_det_union(head(eps), wcons, env, ctx, d, None), acc))
    }
}

/// Union of the instance effects at every constraint position naming one parameter.
pub fn xa_tref_det_union(e: Val, wcons: Val, env: Val, ctx: Val, d: Val, acc: Val) -> Val {
    if wcons.is_none() {
        acc
    } else {
        let w = head(wcons);
        let sets = nth(2, w);
        let hit = xa_tref_in_sets_p(e, sets);
        let inst = if al_truthy(&(hit)) {
            xa_tref_inst_effs1(head(w), xa_tref_subst_tys(nth(1, w), env, None), ctx, (d + 1))
        } else {
            None
        };
        xa_tref_det_union(e, tail(wcons), env, ctx, d, (if al_truthy(&(hit)) { xa_tref_union_at(e, sets, inst, acc) } else { acc }))
    }
}

/// Indirection keeping `xa-tref-inst-effs` free of direct self-recursion through the determination walk.
pub fn xa_tref_inst_effs1(tlow: Val, tys: Val, ctx: Val, d: Val) -> Val {
    xa_tref_inst_effs(tlow, tys, ctx, d)
}

/// Adds to `acc` the instance set of each position whose constraint set names `e`.
pub fn xa_tref_union_at(e: Val, sets: Val, inst: Val, acc: Val) -> Val {
    if sets.is_none() {
        acc
    } else if al_truthy(&(xa_str_in_list_p(e, head(sets)))) {
        xa_tref_union_at(e, tail(sets), (if pairp(inst) { tail(inst) } else { None }), xa_tref_union((if pairp(inst) { head(inst) } else { None }), acc))
    } else {
        xa_tref_union_at(e, tail(sets), (if pairp(inst) { tail(inst) } else { None }), acc)
    }
}

/// Instantiates a list of types at a substitution.
pub fn xa_tref_subst_tys(tys: Val, env: Val, acc: Val) -> Val {
    if pairp(tys).is_none() {
        reverse(acc)
    } else {
        xa_tref_subst_tys(tail(tys), env, cons(xa_tr_subst_env(head(tys), env), acc))
    }
}

/// `"!e"` strings of a list of bare effect parameter names (`xa-parse-fn-hdr` reports them without the `!`).
pub fn xa_tref_bang_names(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_tref_bang_names(tail(xs), cons(concat("!", head(xs)), acc))
    }
}

/// Bare names of the header effect parameters `effenv` does not determine (they stay in a specialized header).
pub fn xa_tref_undet(names: Val, effenv: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_sb_has_p(concat("!", head(names)), effenv))) {
        xa_tref_undet(tail(names), effenv, acc)
    } else {
        xa_tref_undet(tail(names), effenv, cons(head(names), acc))
    }
}

/// The determined effect parameters of one specialization (rule 13) as an AVL `"!e"` -> set, after checking every
/// effect constraint by variance (rule 12) at the specialization's types.
pub fn xa_tref_spec_effenv(econs: Val, eps: Val, tyenv: Val, fname: Val, ctx: Val) -> Val {
    if econs.is_none() {
        None
    } else {
        let det = xa_tref_det_sigma(xa_tref_det_only(eps, econs, None), econs, tyenv, ctx, 0, None);
        let _c = xa_tref_chk_econs(econs, tyenv, det, fname, ctx);
        det
    }
}

/// The effect parameters of a list that some constraint determines.
pub fn xa_tref_det_only(eps: Val, econs: Val, acc: Val) -> Val {
    if eps.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_tref_determined_p(head(eps), econs))) {
        xa_tref_det_only(tail(eps), econs, cons(head(eps), acc))
    } else {
        xa_tref_det_only(tail(eps), econs, acc)
    }
}

/// Rule 12 over every effect constraint of a specialization.
pub fn xa_tref_chk_econs(econs: Val, tyenv: Val, det: Val, fname: Val, ctx: Val) -> Val {
    if econs.is_none() {
        true
    } else {
        let w = head(econs);
        let tys = xa_tref_subst_tys(nth(1, w), tyenv, None);
        let trec = xa_trmp_trec(head(w), ctx);
        let inst = xa_tref_inst_effs(head(w), tys, ctx, 0);
        let _c = xa_tref_chk_positions(xa_tref_trec_eps(trec), xa_tref_trec_vars(trec), inst, nth(2, w), det, xa_tr_trait_disp(head(w), ctx), tys, fname);
        xa_tref_chk_econs(tail(econs), tyenv, det, fname, ctx)
    }
}

/// Variance check of each effect position of one constraint at its instance effects.
pub fn xa_tref_chk_positions(teps: Val, vars: Val, inst: Val, sets: Val, det: Val, tdisp: Val, tys: Val, fname: Val) -> Val {
    if (teps.is_none() || pairp(sets).is_none()) {
        true
    } else {
        let eff = (if pairp(inst) { head(inst) } else { None });
        let req = xa_tref_norm(head(sets), det);
        let var = (if pairp(vars) { head(vars) } else { "inv" });
        if al_truthy(&(xa_tref_var_ok_p(var, eff, req))) {
            xa_tref_chk_positions(tail(teps), (if pairp(vars) { tail(vars) } else { None }), (if pairp(inst) { tail(inst) } else { None }), tail(sets), det, tdisp, tys, fname)
        } else {
            panic!("{}", xa_ffi_join_strs(
    vec![
        "Type error: impl ",
        tdisp,
        " for ",
        (if tail(tys).is_none() { xa_tr_ty_show(head(tys)) } else { xa_trmp_tuple_show(tys) }),
        " has effects ",
        xa_tref_show(eff),
        " incompatible with ",
        xa_tref_show(req),
        " required by ",
        fname,
        " (",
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

/// Effect constraints `((trait (type ...) (set ...)) ...)` of a definition header's `:where` tail, the variables
/// checked against the header's own effect parameters.
pub fn xa_tref_hdr_econs(hdr: Val, eps: Val, fname: Val, ctx: Val) -> Val {
    let where_ = (if pairp(hdr) { xa_trmp_split_where(tail(hdr)) } else { None });
    if where_.is_none() {
        None
    } else {
        xa_tref_wcons(where_, xa_tref_bang_names(eps, None), fname, ctx, None)
    }
}

/// One specialization's pieces with the determined effects substituted: `(params ret-spec clause body)`.
pub fn xa_tref_spec_parts(g: Val, effenv: Val) -> Val {
    vec![
        xa_tref_subst(nth(2, g), effenv),
        xa_tref_subst(nth(4, g), effenv),
        xa_tref_subst(nth(6, g), effenv),
        xa_tref_subst_body(nth(7, g), effenv)
    ]
}

/// Substitutes determined effects inside a body's type positions only: lambda headers (parameter types, result
/// type and effect clause), `pack-dyn` specs, and typed `let`/`let*`/`par-let`/`bind`/`mv-let` binders.
/// Expressions are walked but never rewritten, so a variable that happens to be spelled `!e` keeps its name.
pub fn xa_tref_subst_body(x: Val, sigma: Val) -> Val {
    if (sigma.is_none() || pairp(x).is_none()) {
        x
    } else if al_truthy(&(xa_trdyn_head_p(x, "quote"))) {
        x
    } else if (al_truthy(&(xa_trdyn_head_p(x, "pack-dyn"))) &&
        pairp(tail(x)) &&
        al_truthy(&(xa_asm_proper_list_p(x)))) {
        cons(
            head(x),
            cons(xa_tref_subst(nth(1, x), sigma), xa_tref_subst_body_elems(tail(tail(x)), sigma, None))
        )
    } else if (al_truthy(&(xa_trdyn_head_p(x, "lambda"))) &&
        pairp(tail(x)) &&
        al_truthy(&(xa_asm_proper_list_p(x)))) {
        let body = nth(4, xa_parse_lambda_hdr(tail(x)));
        let nh = (xa_list_len(x) - xa_list_len(body));
        xa_tref_drop_pure_clause(xa_append_fast(
            xa_tref_subst(xa_list_head_n_acc(x, nh, None), sigma),
            xa_tref_subst_body_elems(body, sigma, None)
        ), None)
    } else if ((al_truthy(&(xa_trdyn_head_p(x, "let"))) ||
            al_truthy(&(xa_trdyn_head_p(x, "let*"))) ||
            al_truthy(&(xa_trdyn_head_p(x, "par-let")))) &&
        pairp(tail(x)) &&
        al_truthy(&(xa_asm_proper_list_p(nth(1, x))))) {
        cons(
            head(x),
            cons(
                xa_tref_subst_bnds(nth(1, x), sigma, None),
                xa_tref_subst_body_elems(tail(tail(x)), sigma, None)
            )
        )
    } else if ((al_truthy(&(xa_trdyn_head_p(x, "bind"))) || al_truthy(&(xa_trdyn_head_p(x, "mv-let")))) &&
        pairp(tail(x)) &&
        al_truthy(&(xa_asm_proper_list_p(nth(1, x))))) {
        cons(
            head(x),
            cons(
                xa_tref_subst_params(nth(1, x), sigma, None),
                xa_tref_subst_body_elems(tail(tail(x)), sigma, None)
            )
        )
    } else {
        xa_tref_subst_body_elems(x, sigma, None)
    }
}

/// Typed `bind` / `mv-let` parameter entries `(name T ...)` with `T` substituted and refinement predicates walked.
pub fn xa_tref_subst_params(ps: Val, sigma: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        xa_rev_prepend(acc, ps)
    } else {
        let p = head(ps);
        xa_tref_subst_params(tail(ps), sigma, cons(
            if (pairp(p) && pairp(tail(p))) {
                cons(
                    head(p),
                    cons(xa_tref_subst(nth(1, p), sigma), xa_tref_subst_body_elems(tail(tail(p)), sigma, None))
                )
            } else {
                p
            },
            acc
        ))
    }
}

/// `xa-tref-subst-body` over each element of a list (a dotted tail kept as written).
pub fn xa_tref_subst_body_elems(xs: Val, sigma: Val, acc: Val) -> Val {
    if pairp(xs) {
        xa_tref_subst_body_elems(tail(xs), sigma, cons(xa_tref_subst_body1(head(xs), sigma), acc))
    } else {
        xa_rev_prepend(acc, xs)
    }
}

/// Indirection keeping `xa-tref-subst-body` free of non-tail direct self-recursion.
pub fn xa_tref_subst_body1(x: Val, sigma: Val) -> Val {
    xa_tref_subst_body(x, sigma)
}

/// Typed `let` binders `((name T) init)` with `T` substituted; every init walked as a body.
pub fn xa_tref_subst_bnds(bs: Val, sigma: Val, acc: Val) -> Val {
    if pairp(bs).is_none() {
        xa_rev_prepend(acc, bs)
    } else {
        let b = head(bs);
        xa_tref_subst_bnds(tail(bs), sigma, cons(
            if (pairp(b) && pairp(tail(b))) {
                vec![
                    if (pairp(head(b)) && pairp(tail(head(b)))) {
                        vec![head(head(b)), xa_tref_subst(nth(1, head(b)), sigma)]
                    } else {
                        head(b)
                    },
                    xa_tref_subst_body1(nth(1, b), sigma)
                ]
            } else {
                b
            },
            acc
        ))
    }
}

/// Effect sets the in-scope constraint of the current template gives an effect-parameterized trait at a tuple
/// (rule 14), or `'none` when no constraint of the template matches it.
pub fn xa_tref_scope_sets(tlow: Val, tuple_2: Val, tps: Val, ctx: Val) -> Val {
    let g = xa_avl_get(concat("g:", xa_trmp_cur_fn(tps)), ctx);
    if g.is_none() {
        sym("none")
    } else {
        let keys = xa_trmp_keys(tuple_2, None);
        let econs = xa_nth_safe(14, tail(g));
        let r = xa_tref_find_econ(tlow, keys, econs);
        if al_eq(r, sym("none")) {
            xa_tref_super_scope(tlow, keys, econs, econs, ctx)
        } else {
            r
        }
    }
}

/// Sets of the first constraint of a list naming `tlow` at the type keys `keys`, or `'none`.
pub fn xa_tref_find_econ(tlow: Val, keys: Val, econs: Val) -> Val {
    if econs.is_none() {
        sym("none")
    } else if ((head(head(econs)) == tlow) && (keys == xa_trmp_keys(nth(1, head(econs)), None))) {
        nth(2, head(econs))
    } else {
        xa_tref_find_econ(tlow, keys, tail(econs))
    }
}

/// Stub of a trait call on an open tuple inside a check copy (rule 14), with the method's effects and signature
/// instantiated at the in-scope constraint's effect arguments, as `(form type state)`. The call goes to a generated
/// private polymorphic stub function (`xa-tref-stub-fn`), so a callback carrying the template's effect variable is
/// an effect-checked argument of a direct call. When no constraint matches, the trait's own variables stay and the
/// capability checker rejects them (fail closed).
pub fn xa_tref_stub(tlow: Val, trec: Val, mrec: Val, ptys: Val, rty: Val, args: Val, tuple_2: Val, tps: Val, ctx: Val, st: Val) -> Val {
    let teps = xa_tref_trec_eps(trec);
    let sets = (if teps.is_none() { sym("none") } else { xa_tref_scope_sets(tlow, tuple_2, tps, ctx) });
    if al_eq(sets, sym("none")) {
        vec![xa_trmp_stub_call(mrec, ptys, rty, args), rty, st]
    } else {
        let sigma = xa_tref_mk_sigma(teps, sets, None);
        let effs = xa_tref_norm(nth(4, mrec), sigma);
        let r = xa_tref_stub_fn(tlow, nth(1, mrec), xa_tref_subst(ptys, sigma), xa_tref_subst(rty, sigma), effs, tps, st);
        vec![
            xa_tref_wrap_charge(effs, cons(string_to_symbol(head(r)), args)),
            xa_tref_subst(rty, sigma),
            tail(r)
        ]
    }
}

/// Wraps a check-copy call so the copy is charged `effs` (rule 14): a zero-argument typed stub of type
/// `(fn () i64 effs)` is called first, so a template that does not declare the instantiated effect variables
/// fails the capability check however the wrapped call binds its own effect parameters.
pub fn xa_tref_wrap_charge(effs: Val, form: Val) -> Val {
    if effs.is_none() {
        form
    } else {
        let fty = vec![sym("fn"), None, sym("i64"), xa_tr_stub_caps(effs)];
        let lam = vec![sym("lambda"), None, sym("->"), sym("i64"), vec![sym("error"), "unreachable effect charge"]];
        vec![
            sym("progn"),
            vec![
                sym("let"),
                vec![vec![sym("__xat_stub"), vec![sym("__xa_uniq"), None, lam, vec![sym("quote"), fty]]]],
                vec![sym("funcall"), sym("__xat_stub")]
            ],
            form
        ]
    }
}

/// Effects a constrained generic call inside a check copy is charged (rule 14): the callee's declared clause with
/// each of its determined effect parameters mapped to the caller's in-scope constraint sets at the call's types;
/// parameters no in-scope constraint determines are left to the callee's own call-site binding.
pub fn xa_tref_gen_charge(g: Val, benv: Val, tps: Val, ctx: Val) -> Val {
    let econs = xa_nth_safe(14, g);
    let sigma = (if econs.is_none() { None } else { xa_tref_gen_sigma(econs, benv, tps, ctx, None) });
    if sigma.is_none() {
        None
    } else {
        xa_tref_norm(xa_tref_keep_mapped(xa_tref_norm(nth(6, g), None), xa_tref_bang_names(nth(11, g), None), sigma, None), sigma)
    }
}

/// Maps each callee effect parameter a constraint position names alone to the caller's set at that position.
pub fn xa_tref_gen_sigma(econs: Val, benv: Val, tps: Val, ctx: Val, acc: Val) -> Val {
    if econs.is_none() {
        acc
    } else {
        let w = head(econs);
        let tys = xa_tref_subst_tys(nth(1, w), benv, None);
        let sets = xa_tref_scope_sets(head(w), tys, tps, ctx);
        xa_tref_gen_sigma(tail(econs), benv, tps, ctx, (if al_eq(sets, sym("none")) { acc } else { xa_tref_pos_map(nth(2, w), sets, acc) }))
    }
}

/// Binds `"!e"` -> caller set for each position whose callee set is exactly one variable.
pub fn xa_tref_pos_map(csets: Val, sets: Val, acc: Val) -> Val {
    if (csets.is_none() || pairp(sets).is_none()) {
        acc
    } else if (pairp(head(csets)) &&
        tail(head(csets)).is_none() &&
        al_truthy(&(xa_tref_evar_name(string_to_symbol(head(head(csets))))))) {
        xa_tref_pos_map(tail(csets), tail(sets), xa_avl_put(
            head(head(csets)),
            xa_tref_union(head(sets), {
                let h = xa_avl_get(head(head(csets)), acc);
                if al_truthy(&(h)) {
                    tail(h)
                } else {
                    None
                }
            }),
            acc
        ))
    } else {
        xa_tref_pos_map(tail(csets), tail(sets), acc)
    }
}

/// Drops the callee's own effect parameters that `sigma` does not map from a set (before substitution, so a
/// caller variable spelled like a callee one is never dropped).
pub fn xa_tref_keep_mapped(set_2: Val, ceps: Val, sigma: Val, acc: Val) -> Val {
    if set_2.is_none() {
        reverse(acc)
    } else if (al_truthy(&(xa_str_in_list_p(head(set_2), ceps))) &&
        (xa_sb_has_p(head(set_2), sigma)).is_none()) {
        xa_tref_keep_mapped(tail(set_2), ceps, sigma, acc)
    } else {
        xa_tref_keep_mapped(tail(set_2), ceps, sigma, cons(head(set_2), acc))
    }
}

/// The private stub function for one instantiated method signature, built once per signature: header type
/// parameters are the template variables the signature mentions, header effect parameters its effect variables,
/// and its body never runs (check copies are dead code). Returns `(name . state)`.
pub fn xa_tref_stub_fn(tlow: Val, m: Val, ptys: Val, rty: Val, effs: Val, tps: Val, st: Val) -> Val {
    let key = concat("stb:", format_sexp(vec![tlow, m, ptys, rty, effs]));
    let hit = xa_avl_get(key, nth(0, st));
    if al_truthy(&(hit)) {
        cons(tail(hit), st)
    } else {
        let old = xa_avl_get(" ?dynths", nth(0, st));
        let name = concat("__xat_stub_", concat(xa_tr_zenc(tlow), concat("_", concat(xa_tr_zenc(xa_tr_base_name(m)), concat("_", (xa_list_len((if old.is_none() { None } else { tail(old) }))).to_string())))));
        let tvs = xa_tref_open_syms(vec![ptys, rty], tps, None);
        let evs = xa_tref_evar_syms(vec![ptys, rty, effs], None);
        let hdr = if (tvs.is_none() && evs.is_none()) {
            string_to_symbol(name)
        } else {
            cons(string_to_symbol(name), xa_append_fast(tvs, evs))
        };
        let body = vec![vec![sym("error"), concat("unreachable trait method stub ", m)]];
        let tail_2 = (if effs.is_none() { body } else { cons(xa_tr_stub_caps(effs), body) });
        let f = cons(
            sym("defun-local"),
            cons(hdr, cons(xa_tr_stub_params(ptys, 0, None), cons(sym("->"), cons(rty, tail_2))))
        );
        let s0 = xa_avl_put(key, name, nth(0, st));
        cons(
            name,
            vec![
                xa_avl_put(" ?dynths", cons(f, (if old.is_none() { None } else { tail(old) })), s0),
                nth(1, st),
                nth(2, st)
            ]
        )
    }
}

/// Template type-variable symbols (keys of the abstract mode map) a type list mentions, in first-seen order.
pub fn xa_tref_open_syms(stk: Val, tps: Val, acc: Val) -> Val {
    if stk.is_none() {
        reverse(acc)
    } else if pairp(head(stk)) {
        xa_tref_open_syms(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), tps, acc)
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        xa_sym_bang_p(head(stk)).is_none() &&
        al_truthy(&(xa_sb_has_p(string_downcase(head(stk).to_string()), tps))) &&
        (xa_str_in_list_p(string_downcase(head(stk).to_string()), xa_tref_sym_names(acc, None))).is_none()) {
        xa_tref_open_syms(tail(stk), tps, cons(string_to_symbol(string_downcase(head(stk).to_string())), acc))
    } else {
        xa_tref_open_syms(tail(stk), tps, acc)
    }
}

/// Lowercase names of a symbol list.
pub fn xa_tref_sym_names(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_tref_sym_names(tail(xs), cons(string_downcase(head(xs).to_string()), acc))
    }
}

/// Effect-variable symbols (`!e`, as symbols or strings) a list of types and sets mentions, without repeats.
pub fn xa_tref_evar_syms(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        reverse(acc)
    } else if pairp(head(stk)) {
        xa_tref_evar_syms(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), acc)
    } else if ((symbolp(head(stk)) || stringp(head(stk))) &&
        (!head(stk).is_none()) &&
        al_truthy(&(xa_tref_evar_name(string_to_symbol(head(stk).to_string())))) &&
        (xa_str_in_list_p(string_downcase(head(stk).to_string()), xa_tref_sym_names(acc, None))).is_none()) {
        xa_tref_evar_syms(tail(stk), cons(string_to_symbol(string_downcase(head(stk).to_string())), acc))
    } else {
        xa_tref_evar_syms(tail(stk), acc)
    }
}

/// Optional 9th element of a trait's `__xa_trait_meta2` record: `(:eff ("!e" ...) ("co" ...))`, nil without effects.
pub fn xa_tref_meta2_trait_slot(trec: Val) -> Val {
    let s = xa_tref_trec_eff(trec);
    if pairp(s) {
        vec![vec![sym(":eff"), head(s), nth(1, s)]]
    } else {
        None
    }
}

/// Constraint entries `("<trait>" "<tyarg>" ... (set ...) ...)` of a `:where` tail for an impl's meta2 record.
pub fn xa_tref_meta_wcons(cs: Val, acc: Val) -> Val {
    if pairp(cs).is_none() {
        reverse(acc)
    } else if (pairp(head(cs)).is_none() ||
        al_truthy(&(xa_trmp_eq_con_p(head(cs)))) ||
        symbolp(head(head(cs))).is_none()) {
        xa_tref_meta_wcons(tail(cs), acc)
    } else {
        let sp = xa_tref_split_args(tail(head(cs)));
        xa_tref_meta_wcons(tail(cs), cons(
            cons(
                string_downcase(head(head(cs)).to_string()),
                xa_append_fast(xa_tref_meta_tyargs(head(sp), None), xa_tref_meta_sets(tail(sp), None))
            ),
            acc
        ))
    }
}

/// Lowercase strings of constraint type arguments.
pub fn xa_tref_meta_tyargs(tys: Val, acc: Val) -> Val {
    if pairp(tys).is_none() {
        reverse(acc)
    } else {
        xa_tref_meta_tyargs(tail(tys), cons(
            if symbolp(head(tys)) {
                string_downcase(head(tys).to_string())
            } else {
                string_downcase(format_sexp(head(tys)))
            },
            acc
        ))
    }
}

/// Normal-form sets of raw effect arguments (declaration-only: no validation, that is Pass A's job).
pub fn xa_tref_meta_sets(as_: Val, acc: Val) -> Val {
    if pairp(as_).is_none() {
        reverse(acc)
    } else {
        xa_tref_meta_sets(tail(as_), cons(xa_tref_norm(head(as_), None), acc))
    }
}

/// Optional 7th element of an impl's `__xa_impl_meta2` record, read from the impl form alone:
/// `(:eff ("!e" ...) (set ...) (constraint ...))` when the impl declares an effect parameter or writes an effect
/// argument, else nil.
pub fn xa_tref_meta2_impl_slot(f: Val) -> Val {
    let pimpl = xa_trmp_pimpl_form_p(f);
    let ps = if al_truthy(&(pimpl)) {
        xa_tref_pimpl_split_raw(nth(1, f), None, None)
    } else {
        vec![None, None, None]
    };
    let eargs = xa_tref_impl_effargs(f);
    if ((nth(1, ps)).is_none() && eargs.is_none()) {
        None
    } else {
        vec![vec![sym(":eff"), nth(1, ps), xa_tref_meta_sets(eargs, None), xa_tref_meta_wcons(nth(2, ps), None)]]
    }
}

/// Declaration-only split of a parameterized impl's parameter list into `(type-params effect-params where-tail)`.
pub fn xa_tref_pimpl_split_raw(xs: Val, tps: Val, eps: Val) -> Val {
    if pairp(xs).is_none() {
        vec![reverse(tps), reverse(eps), None]
    } else if al_truthy(&(xa_tref_where_kw_p(head(xs)))) {
        vec![reverse(tps), reverse(eps), tail(xs)]
    } else if al_truthy(&(xa_sym_bang_p(head(xs)))) {
        xa_tref_pimpl_split_raw(tail(xs), tps, cons(string_downcase(head(xs).to_string()), eps))
    } else {
        xa_tref_pimpl_split_raw(tail(xs), cons(head(xs), tps), eps)
    }
}

/// Type-parameter part of a parameterized impl's parameter list (for slot 4 of its meta2 record).
pub fn xa_tref_pimpl_tparams(xs: Val) -> Val {
    head(xa_tref_pimpl_split_raw(xs, None, None))
}

/// Tests whether interface records need the `(__xa_xif_feat "t18")` marker: a meta2 record carrying an effect slot.
pub fn xa_tref_xif_t18_p(ms: Val) -> Val {
    if pairp(ms).is_none() {
        None
    } else if al_truthy(&(xa_tref_meta_eff_p(head(ms)))) {
        true
    } else {
        xa_tref_xif_t18_p(tail(ms))
    }
}

/// Tests whether one interface record is a meta2 record with its Wave-T18 effect slot.
pub fn xa_tref_meta_eff_p(m: Val) -> Val {
    (
        pairp(m) &&
        (
            symbolp(head(m)) &&
            (
                (!head(m).is_none()) &&
                (
                    ((string_downcase(head(m).to_string()) == "__xa_trait_meta2") && (xa_list_len(m) == 9)) ||
                    ((string_downcase(head(m).to_string()) == "__xa_impl_meta2") && (xa_list_len(m) == 7))
                )
            )
        )
    )
}

/// Tests whether a datum is the `:eff` keyword heading an effect slot.
pub fn xa_tref_eff_kw_p(x: Val) -> Val {
    (symbolp(x) && ((!x.is_none()) && (string_downcase(x.to_string()) == ":eff")))
}

/// Tests whether a string is a published effect parameter `"!name"` with a valid effect variable name.
pub fn xa_tref_meta_ep_p(s: Val) -> Val {
    (stringp(s) && (!xa_tref_evar_name(string_to_symbol(s)).is_none()))
}

/// Tests whether every element of a list satisfies `xa-tref-meta-ep-p`, without repeats.
pub fn xa_tref_meta_eps_p(xs: Val, seen: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs).is_none() {
        None
    } else if (al_truthy(&(xa_tref_meta_ep_p(head(xs)))) && (xa_sb_has_p(head(xs), seen)).is_none()) {
        xa_tref_meta_eps_p(tail(xs), xa_avl_put(head(xs), true, seen))
    } else {
        None
    }
}

/// Tests whether a list of variance strings is well formed and as long as the parameter list.
pub fn xa_tref_meta_vars_p(vs: Val, eps: Val) -> Val {
    if (vs.is_none() && eps.is_none()) {
        true
    } else if (pairp(vs).is_none() || pairp(eps).is_none()) {
        None
    } else if al_truthy(&(xa_str_in(head(vs), "co", "contra", "inv"))) {
        xa_tref_meta_vars_p(tail(vs), tail(eps))
    } else {
        None
    }
}

/// Validates the 9th element of a `__xa_trait_meta2` record and every method effect entry against it.
pub fn xa_tref_valid_trait_slot_p(m: Val) -> Val {
    if (xa_list_len(m) == 8) {
        xa_tref_valid_meth_effs_p(nth(4, m), None)
    } else {
        let s = nth(8, m);
        if pairp(s) {
            if al_truthy(&(xa_asm_proper_list_p(s))) {
                if (xa_list_len(s) == 3) {
                    if al_truthy(&(xa_tref_eff_kw_p(head(s)))) {
                        if pairp(nth(1, s)) {
                            if al_truthy(&(xa_tref_meta_eps_p(nth(1, s), None))) {
                                if al_truthy(&(xa_tref_meta_vars_p(nth(2, s), nth(1, s)))) {
                                    xa_tref_valid_meth_effs_p(nth(4, m), nth(1, s))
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
}

/// Tests whether every method tuple's effect list holds only capabilities, `"!pure"` and declared parameters.
pub fn xa_tref_valid_meth_effs_p(ms: Val, eps: Val) -> Val {
    if pairp(ms).is_none() {
        true
    } else if (pairp(head(ms)) && al_truthy(&(xa_tref_set_ok_p(xa_nth_safe(3, head(ms)), eps)))) {
        xa_tref_valid_meth_effs_p(tail(ms), eps)
    } else {
        None
    }
}

/// Tests whether a list of strings holds only capabilities, `"!pure"` and listed parameters.
pub fn xa_tref_set_ok_p(xs: Val, eps: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs).is_none() {
        None
    } else if (stringp(head(xs)) &&
        (head(xs) == string_downcase(head(xs))) &&
        al_truthy(&(xa_tref_eff_ok_p(head(xs), eps)))) {
        xa_tref_set_ok_p(tail(xs), eps)
    } else {
        None
    }
}

/// Tests whether one published effect argument is a capability list (listed parameters allowed) or a listed
/// parameter string.
pub fn xa_tref_meta_earg_p(e: Val, eps: Val) -> Val {
    if stringp(e) {
        xa_str_in_list_p(e, eps)
    } else {
        if al_truthy(&(xa_asm_proper_list_p(e))) {
            if al_truthy(&(xa_tref_set_ok_p(e, eps))) {
                if (xa_str_in_list_p("!pure", e)).is_none() {
                    xa_tref_set_eq_p(e, xa_tref_norm(e, None))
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
}

/// Tests whether every published effect argument of a list is well formed.
pub fn xa_tref_meta_eargs_p(es: Val, eps: Val) -> Val {
    if es.is_none() {
        true
    } else if pairp(es).is_none() {
        None
    } else if al_truthy(&(xa_tref_meta_earg_p(head(es), eps))) {
        xa_tref_meta_eargs_p(tail(es), eps)
    } else {
        None
    }
}

/// Tests whether one published constraint names a trait, then type-variable strings of slot 4, then effect args.
pub fn xa_tref_meta_wcon_p(c: Val, eps: Val, ivs: Val) -> Val {
    if pairp(c) {
        if al_truthy(&(xa_asm_proper_list_p(c))) {
            if al_truthy(&(xa_trmp_meta_name_p(head(c)))) {
                if pairp(tail(c)) {
                    if al_truthy(&(xa_tref_meta_tyarg_p(nth(1, c), ivs))) {
                        xa_tref_meta_wcon_args_p(tail(c), eps, ivs, None)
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

/// Tests whether a published constraint type argument is a slot-4 type variable name or a printed compound type
/// over them (a `"(ctor ...)"` string).
pub fn xa_tref_meta_tyarg_p(x: Val, ivs: Val) -> Val {
    if stringp(x) {
        if (x.len() > 0) {
            if (x == string_downcase(x)) {
                al_or(xa_str_in_list_p(x, ivs), || (al_at(x, 0) == 40))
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

/// Argument walk of `xa-tref-meta-wcon-p`: type arguments (slot-4 variables) then, once one effect argument is
/// seen, only effect arguments.
pub fn xa_tref_meta_wcon_args_p(xs: Val, eps: Val, ivs: Val, in_effs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (in_effs.is_none() && al_truthy(&(xa_tref_meta_tyarg_p(head(xs), ivs)))) {
        xa_tref_meta_wcon_args_p(tail(xs), eps, ivs, None)
    } else if al_truthy(&(xa_tref_meta_earg_p(head(xs), eps))) {
        xa_tref_meta_wcon_args_p(tail(xs), eps, ivs, true)
    } else {
        None
    }
}

/// Tests whether every listed effect parameter occurs in the effect position of at least one constraint.
pub fn xa_tref_meta_det_p(eps: Val, cs: Val) -> Val {
    if eps.is_none() {
        true
    } else if al_truthy(&(xa_tref_meta_named_p(head(eps), cs))) {
        xa_tref_meta_det_p(tail(eps), cs)
    } else {
        None
    }
}

/// Tests whether some constraint's effect argument names a parameter.
pub fn xa_tref_meta_named_p(e: Val, cs: Val) -> Val {
    if cs.is_none() {
        None
    } else if al_truthy(&(xa_tref_meta_arg_names_p(e, tail(head(cs))))) {
        true
    } else {
        xa_tref_meta_named_p(e, tail(cs))
    }
}

/// Tests whether one constraint's argument list names a parameter in an effect argument.
pub fn xa_tref_meta_arg_names_p(e: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (stringp(head(xs)) && (head(xs) == e)) {
        true
    } else if (pairp(head(xs)) && al_truthy(&(xa_str_in_list_p(e, head(xs))))) {
        true
    } else {
        xa_tref_meta_arg_names_p(e, tail(xs))
    }
}

/// Validates the optional 7th element of a `__xa_impl_meta2` record (slot 4 type variables `ivs`).
pub fn xa_tref_valid_impl_slot_p(m: Val, ivs: Val) -> Val {
    if (xa_list_len(m) == 6) {
        true
    } else {
        let s = nth(6, m);
        if pairp(s) {
            if al_truthy(&(xa_asm_proper_list_p(s))) {
                if (xa_list_len(s) == 4) {
                    if al_truthy(&(xa_tref_eff_kw_p(head(s)))) {
                        if al_truthy(&(xa_asm_proper_list_p(nth(1, s)))) {
                            if al_truthy(&(xa_tref_meta_eps_p(nth(1, s), None))) {
                                if (xa_tref_any_in_p(nth(1, s), ivs)).is_none() {
                                    if (pairp(nth(1, s)) || pairp(nth(2, s))) {
                                        if al_truthy(&(xa_asm_proper_list_p(nth(2, s)))) {
                                            if al_truthy(&(xa_tref_meta_eargs_p(nth(2, s), nth(1, s)))) {
                                                if al_truthy(&(xa_asm_proper_list_p(nth(3, s)))) {
                                                    if al_truthy(&(xa_tref_meta_wcons_p(nth(3, s), nth(1, s), ivs))) {
                                                        xa_tref_meta_det_p(nth(1, s), nth(3, s))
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
}

/// Tests whether every published constraint of a list is well formed.
pub fn xa_tref_meta_wcons_p(cs: Val, eps: Val, ivs: Val) -> Val {
    if cs.is_none() {
        true
    } else if pairp(cs).is_none() {
        None
    } else if al_truthy(&(xa_tref_meta_wcon_p(head(cs), eps, ivs))) {
        xa_tref_meta_wcons_p(tail(cs), eps, ivs)
    } else {
        None
    }
}

/// Tests whether any string of a list is in another.
pub fn xa_tref_any_in_p(xs: Val, ys: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(xa_str_in_list_p(head(xs), ys))) {
        true
    } else {
        xa_tref_any_in_p(tail(xs), ys)
    }
}

/// Tests whether slot 4 of an impl record names no effect parameter and no keyword.
pub fn xa_tref_ivars_clean_p(es: Val) -> Val {
    if pairp(es).is_none() {
        true
    } else if (pairp(head(es)) &&
        stringp(head(head(es))) &&
        (head(head(es)).len() > 0) &&
        (al_at(head(head(es)), 0) == 33).is_none() &&
        (al_at(head(head(es)), 0) == 58).is_none()) {
        xa_tref_ivars_clean_p(tail(es))
    } else {
        None
    }
}

/// Normal-form set of one published effect argument.
pub fn xa_tref_unpub_set(e: Val) -> Val {
    if stringp(e) {
        vec![e]
    } else {
        xa_tref_norm(e, None)
    }
}

/// Normal-form sets of published effect arguments.
pub fn xa_tref_unpub_sets(es: Val, acc: Val) -> Val {
    if pairp(es).is_none() {
        reverse(acc)
    } else {
        xa_tref_unpub_sets(tail(es), cons(xa_tref_unpub_set(head(es)), acc))
    }
}

/// Internal constraint `(trait (type-sym ...) (set ...))` of a published one.
pub fn xa_tref_unpub_wcon(c: Val) -> Val {
    xa_tref_unpub_wcon_loop(tail(c), head(c), None, None)
}

/// Argument walk of `xa-tref-unpub-wcon`.
pub fn xa_tref_unpub_wcon_loop(xs: Val, tlow: Val, tys: Val, sets: Val) -> Val {
    if xs.is_none() {
        vec![tlow, reverse(tys), reverse(sets)]
    } else if (stringp(head(xs)) && (al_at(head(xs), 0) == 40)) {
        xa_tref_unpub_wcon_loop(tail(xs), tlow, cons(xa_tref_read_type(head(xs)), tys), sets)
    } else if (stringp(head(xs)) && (al_at(head(xs), 0) == 33).is_none()) {
        xa_tref_unpub_wcon_loop(tail(xs), tlow, cons(string_to_symbol(head(xs)), tys), sets)
    } else {
        xa_tref_unpub_wcon_loop(tail(xs), tlow, tys, cons(xa_tref_unpub_set(head(xs)), sets))
    }
}

/// Internal constraints of a published constraint list.
pub fn xa_tref_unpub_wcons(cs: Val, acc: Val) -> Val {
    if pairp(cs).is_none() {
        reverse(acc)
    } else {
        xa_tref_unpub_wcons(tail(cs), cons(xa_tref_unpub_wcon(head(cs)), acc))
    }
}

/// Seeds a sibling impl's effect record from its meta2 slot 6 (absent: every effect parameter pure).
pub fn xa_tref_seed_impl(f: Val, tlow: Val, trec: Val, pats: Val, tys: Val, ctx: Val) -> Val {
    let s = xa_nth_safe(6, f);
    let n = xa_list_len(xa_tref_trec_eps(trec));
    if (pairp(s).is_none() || (n == 0)) {
        ctx
    } else if pairp(nth(4, f)) {
        xa_avl_put(
            concat("pe:", xa_tr_k2(tlow, xa_trmp_patterns_comp(pats, None))),
            vec![
                nth(1, s),
                xa_tref_pad(xa_tref_unpub_sets(nth(2, s), None), n, None),
                xa_tref_unpub_wcons(nth(3, s), None)
            ],
            ctx
        )
    } else {
        xa_avl_put(
            concat("ie:", xa_tr_k2(tlow, xa_trmp_tuple_ident(tys))),
            xa_tref_pad(xa_tref_unpub_sets(nth(2, s), None), n, None),
            ctx
        )
    }
}

/// Reads a published compound constraint type argument back into a type datum (nil when it does not parse).
pub fn xa_tref_read_type(s: Val) -> Val {
    let fs = xa_std_parse_lisp(s);
    if pairp(fs) {
        head(fs)
    } else {
        None
    }
}

/// Interface-wide Wave-T18 marker rule: interface items carrying a 9-element `__xa_trait_meta2` or 7-element
/// `__xa_impl_meta2` record must also carry `(__xa_xif_feat "t18")` (a pre-Wave-T18 producer never writes one).
pub fn xa_tref_chk_items_t18(items: Val, need: Val, have: Val) -> Val {
    if pairp(items).is_none() {
        if (al_truthy(&(need)) && have.is_none()) {
            panic!("{}", "Malformed XAO interface meta item");
        } else {
            true
        }
    } else {
        let it = head(items);
        let m = if (al_truthy(&(xa_xif_item_kind_p(it, "xif-meta"))) && pairp(tail(it))) {
            nth(1, it)
        } else {
            None
        };
        xa_tref_chk_items_t18(tail(items), (if al_truthy(&(need)) { need } else { xa_tref_meta_eff_p(m) }), if al_truthy(&(have)) {
            have
        } else {
            if al_truthy(&(xa_trdyn_head_p(m, "__xa_xif_feat"))) {
                (tail(m) == vec!["t18"])
            } else {
                None
            }
        })
    }
}

/// Effect arguments a trait's `:super` entries pass, `((super-low E ...) ...)` (entries without any omitted): each
/// argument is a capability set or one of the declaring trait's effect parameters, at most the supertrait's own
/// effect parameter count. A missing trailing argument is `!pure`.
pub fn xa_tref_super_effs(es: Val, eps: Val, disp: Val, ctx: Val, acc: Val) -> Val {
    if pairp(es).is_none() {
        reverse(acc)
    } else {
        let e = head(es);
        let effs = (if (pairp(e) && pairp(tail(e))) { tail(xa_tref_split_args(tail(e))) } else { None });
        if effs.is_none() {
            xa_tref_super_effs(tail(es), eps, disp, ctx, acc)
        } else {
            let slow = string_downcase(head(e).to_string());
            let srec = xa_trmp_trec(slow, ctx);
            let _n = if (xa_list_len(effs) > xa_list_len(xa_tref_trec_eps(srec))) {
                panic!("{}", xa_ffi_join_strs(
                    vec![
                        "Trait error: supertrait ",
                        slow,
                        " of trait ",
                        string_downcase(disp),
                        " gives more effect arguments than trait ",
                        slow,
                        " declares"
                    ],
                    ""
                ))
            } else {
                true
            };
            let _v = xa_tref_chk_super_args(effs, eps, disp);
            xa_tref_super_effs(tail(es), eps, disp, ctx, cons(cons(slow, effs), acc))
        }
    }
}

/// Fails unless every supertrait effect argument names only capabilities and the declaring trait's parameters.
pub fn xa_tref_chk_super_args(effs: Val, eps: Val, disp: Val) -> Val {
    if effs.is_none() {
        true
    } else if xa_tref_effarg_p(head(effs)).is_none() {
        panic!("{}", concat("Trait error: malformed supertrait effect argument in trait ", string_downcase(disp)));
    } else if (xa_tref_eff_ok_all_p((if pairp(head(effs)) { head(effs) } else { vec![head(effs)] }), eps)).is_none() {
        panic!("{}", concat("Trait error: supertrait effect argument names an undeclared effect variable in trait ", string_downcase(disp)));
    } else {
        xa_tref_chk_super_args(tail(effs), eps, disp)
    }
}

/// Tests whether every token of an effect list is a capability, `!pure` or one of `eps`.
pub fn xa_tref_eff_ok_all_p(xs: Val, eps: Val) -> Val {
    if xs.is_none() {
        true
    } else if al_truthy(&(xa_tref_eff_ok_p(string_downcase(head(xs).to_string()), eps))) {
        xa_tref_eff_ok_all_p(tail(xs), eps)
    } else {
        None
    }
}

/// The trait effect slot `(eps variances)` extended with its supertrait effect arguments: a parameter passed to
/// a supertrait becomes invariant (its variance there is the supertrait's, composed conservatively).
pub fn xa_tref_with_super_effs(eff: Val, seffs: Val) -> Val {
    if (eff.is_none() || seffs.is_none()) {
        eff
    } else {
        vec![head(eff), xa_tref_inv_mapped(head(eff), nth(1, eff), seffs, None), seffs]
    }
}

/// Variances with every parameter a supertrait entry mentions set to `inv`.
pub fn xa_tref_inv_mapped(eps: Val, vars: Val, seffs: Val, acc: Val) -> Val {
    if (eps.is_none() || vars.is_none()) {
        reverse(acc)
    } else {
        xa_tref_inv_mapped(tail(eps), tail(vars), seffs, cons(
            if al_truthy(&(xa_tref_seffs_mention_p(seffs, string_downcase(head(eps).to_string())))) {
                "inv"
            } else {
                head(vars)
            },
            acc
        ))
    }
}

/// Tests whether any supertrait effect argument mentions one parameter name.
pub fn xa_tref_seffs_mention_p(seffs: Val, nm: Val) -> Val {
    if seffs.is_none() {
        None
    } else if al_truthy(&(xa_tref_mentions_name_p(tail(head(seffs)), nm))) {
        true
    } else {
        xa_tref_seffs_mention_p(tail(seffs), nm)
    }
}

/// Tests whether a datum mentions a bang symbol or string spelled `nm`.
pub fn xa_tref_mentions_name_p(x: Val, nm: Val) -> Val {
    xa_str_in_list_p(nm, xa_tref_evar_syms(vec![x], None))
}

/// Supertrait effect arguments a trait record carries, `((super-low E ...) ...)`.
pub fn xa_tref_trec_seffs(trec: Val) -> Val {
    let s = xa_tref_trec_eff(trec);
    if (pairp(s) && pairp(tail(s))) {
        xa_nth_safe(2, s)
    } else {
        None
    }
}

/// Sets of a supertrait `tlow` at `keys` derived from an in-scope constraint on one of its subtraits (rule 15): the
/// subtrait's constraint sets substituted into the effect arguments its `:super` entry passes; `'none` when no
/// in-scope constraint reaches it.
pub fn xa_tref_super_scope(tlow: Val, keys: Val, econs: Val, all: Val, ctx: Val) -> Val {
    if econs.is_none() {
        sym("none")
    } else {
        let w = head(econs);
        let trec = xa_trmp_trec(head(w), ctx);
        let hit = (if trec.is_none() { None } else { xa_air_h2l_trap_find(tlow, xa_tref_trec_seffs(trec)) });
        let srec = (if al_truthy(&(hit)) { xa_trmp_trec(tlow, ctx) } else { None });
        let ok = if al_truthy(&(hit)) {
            (if al_truthy(&(srec)) { (keys == xa_trmp_keys(nth(1, w), None)) } else { None })
        } else {
            None
        };
        if al_truthy(&(ok)) {
            let sigma = xa_tref_mk_sigma(xa_tref_trec_eps(trec), nth(2, w), None);
            xa_tref_pad(xa_tref_effarg_sets_s(tail(hit), sigma, None), xa_list_len(xa_tref_trec_eps(srec)), None)
        } else {
            xa_tref_super_scope(tlow, keys, tail(econs), all, ctx)
        }
    }
}

/// Normal-form sets of raw effect arguments under `sigma`.
pub fn xa_tref_effarg_sets_s(es: Val, sigma: Val, acc: Val) -> Val {
    if es.is_none() {
        reverse(acc)
    } else {
        xa_tref_effarg_sets_s(tail(es), sigma, cons(xa_tref_norm((if pairp(head(es)) { head(es) } else { vec![head(es)] }), sigma), acc))
    }
}

