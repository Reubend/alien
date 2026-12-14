// [Alien pure view (rust) | 163 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Recognizes an applied packed vector head (`(f64-vec N)`, `(!u8-vec N)`), the only shape in which a packed
/// vector carries a compile-time length index and therefore needs its raw signature kept.
pub fn xa_vecn_packed_head_p(hs: Val) -> Val {
    if ((hs.len() > 1) && (al_at(hs, 0) == 33)) {
        xa_vecn_packed_kind_p((&hs[1..hs.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        xa_vecn_packed_kind_p(hs)
    }
}

/// Explicit-stack scan testing whether a raw type expression tree contains any parameterized container
/// constructor (`vec`, `list`, `pvec`, `map`, `pair`, `!vec`, `!map`) that requires `xa-gtyp-check-mod-lim`.
pub fn xa_raw_type_has_param_loop(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (pairp(x) && symbolp(head(x))) {
            let hs = string_downcase(head(x).to_string());
            if ((hs == "vec") ||
                (hs == "list") ||
                (hs == "pvec") ||
                (hs == "map") ||
                (hs == "pair") ||
                (hs == "!vec") ||
                (hs == "!map") ||
                (hs == "fn") ||
                (hs == "values") ||
                (hs == "?") ||
                (hs == "tuple") ||
                (hs == "pid") ||
                (hs == "or") ||
                (hs == "record") ||
                (hs == "!record") ||
                al_truthy(&(xa_vecn_packed_head_p(hs))) ||
                (hs == "future")) {
                true
            } else {
                xa_raw_type_has_param_loop(xa_ffi_push_any(tail(x), rem))
            }
        } else if pairp(x) {
            xa_raw_type_has_param_loop(cons(head(x), cons(tail(x), rem)))
        } else {
            xa_raw_type_has_param_loop(rem)
        }
    }
}

/// Predicate checking whether a single raw type expression mentions a parameterized container type.
pub fn xa_raw_type_has_param_p(rawt: Val) -> Val {
    xa_raw_type_has_param_loop(vec![rawt])
}

/// Checks whether any ADT variant's raw field type list uses a parameterized container type.
pub fn xa_raw_data_vars_has_param_p(rawvars: Val) -> Val {
    if rawvars.is_none() {
        None
    } else if (pairp(head(rawvars)) && al_truthy(&(xa_raw_type_has_param_loop(tail(head(rawvars)))))) {
        true
    } else {
        xa_raw_data_vars_has_param_p(tail(rawvars))
    }
}

/// Checks whether any parameter in a `defun` parameter list carries a parameterized container annotation.
pub fn xa_scan_pre_params_has_param_p(ps: Val) -> Val {
    if pairp(ps).is_none() {
        None
    } else {
        let p = head(ps);
        if (pairp(p) && pairp(tail(p)) && al_truthy(&(xa_raw_type_has_param_p(nth(1, p))))) {
            true
        } else {
            xa_scan_pre_params_has_param_p(tail(ps))
        }
    }
}

/// Checks whether a `defun`/`defun-local` signature uses function-level type parameters or any parameterized
/// container/function type so `" ?has_gen"` can be set before `xa-scan-top-raw` scans any function.
pub fn xa_scan_pre_defun_has_param_p(f: Val, stypes: Val) -> Val {
    if (!(pairp(tail(f)) && pairp(tail(tail(f))))) {
        None
    } else if pairp(nth(1, f)) {
        true
    } else if al_truthy(&(xa_scan_pre_params_has_param_p(nth(2, f)))) {
        true
    } else {
        let sig = xa_split_defun_sig(tail(tail(tail(f))));
        if (al_truthy(&(head(sig))) && pairp(nth(1, sig))) {
            let retsp = xa_split_ret_refinement_in(nth(1, sig), stypes, true);
            xa_raw_type_has_param_p(head(retsp))
        } else {
            None
        }
    }
}

/// Idempotently sets the `" ?has_gen"` flag in `mod`'s `stypes` table to enable `xa-gtyp-check-mod-lim`.
pub fn xa_scan_pre_mark_gen(mod_: Val) -> Val {
    let tt = xa_cmod_typtbl(mod_);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    if ((!st.is_none()) && al_truthy(&(xa_sb_has_p(" ?has_gen", st)))) {
        mod_
    } else {
        xa_cmod_set_typtbl(mod_, vec![ft, xa_sb_put(" ?has_gen", true, st)])
    }
}

/// Registers a `__xa_struct_meta` form into `xa-cmod`'s `stypes` table, interning its tag symbol and generic metadata.
pub fn xa_scan_pre_struct_meta(f: Val, mod_: Val) -> Val {
    let nstr = nth(1, f);
    let nf = nth(2, f);
    let ftypes = nth(3, f);
    let ntparams = (if (pairp(tail(tail(tail(tail(f))))) && numberp(nth(4, f))) { nth(4, f) } else { 0 });
    let rawftypes = (if pairp(tail(tail(tail(tail(tail(f)))))) { nth(5, f) } else { None });
    let tparams = (if pairp(tail(tail(tail(tail(tail(tail(f))))))) { nth(6, f) } else { None });
    let sname = concat("struct:", nstr);
    let sp = xa_cmod_intern_sym(concat("__struct_", nstr), mod_);
    let mod1 = tail(sp);
    let tt = xa_cmod_typtbl(mod1);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    let st1 = xa_sb_put(sname, cons(nf, ftypes), st);
    let _effok = xa_validate_tdecl_effs(rawftypes, xa_hdr_effparams_only(tparams, None));
    let hasgen = (if (ntparams > 0) { true } else { xa_raw_type_has_param_loop(rawftypes) });
    let st2a = xa_sb_put(concat(" ?typmeta:", nstr), vec![ntparams, tparams, rawftypes, None], st1);
    let st2 = (if al_truthy(&(hasgen)) { xa_sb_put(" ?has_gen", true, st2a) } else { st2a });
    let oldall = {
        let ah = xa_sb_get(" ?all_tparams", st2);
        if ah.is_none() {
            None
        } else {
            tail(ah)
        }
    };
    let newall = xa_str_list_to_avl(tparams, oldall);
    let st3 = xa_sb_put(" ?all_tparams", newall, st2);
    xa_cmod_set_typtbl(mod1, vec![ft, st3])
}

/// Flattens an ADT's `(VariantName FieldType ...)` list into one list of raw field type expressions.
pub fn xa_data_vars_raw_types(rawvars: Val, acc: Val) -> Val {
    if rawvars.is_none() {
        acc
    } else {
        xa_data_vars_raw_types(tail(rawvars), (if pairp(head(rawvars)) { xa_rev_prepend(tail(head(rawvars)), acc) } else { acc }))
    }
}

/// Registers a `__xa_data_meta` ADT into `stypes` (data record, negative-arity struct entry, variant tags,
/// and generic metadata).
pub fn xa_scan_pre_data_meta(f: Val, mod_: Val) -> Val {
    let tname = nth(1, f);
    let base = nth(2, f);
    let vmeta = nth(3, f);
    let ntparams = (if (pairp(tail(tail(tail(tail(f))))) && numberp(nth(4, f))) { nth(4, f) } else { 0 });
    let tparams = (if pairp(tail(tail(tail(tail(tail(f)))))) { nth(5, f) } else { None });
    let rawvars = (if pairp(tail(tail(tail(tail(tail(tail(f))))))) { nth(6, f) } else { None });
    let dkey = concat("data:", tname);
    let skey = concat("struct:", tname);
    let tt = xa_cmod_typtbl(mod_);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    let rec = vec![base, vmeta];
    let st1 = xa_sb_put(dkey, rec, st);
    let st2 = xa_sb_put(skey, cons(-1, rec), st1);
    let st3 = xa_scan_data_put_tags(vmeta, skey, st2);
    let _effok = xa_validate_tdecl_effs(xa_data_vars_raw_types(rawvars, None), xa_hdr_effparams_only(tparams, None));
    let hasgen = (if (ntparams > 0) { true } else { xa_raw_data_vars_has_param_p(rawvars) });
    let st4a = xa_sb_put(concat(" ?typmeta:", tname), vec![ntparams, tparams, rawvars, true], st3);
    let st4 = (if al_truthy(&(hasgen)) { xa_sb_put(" ?has_gen", true, st4a) } else { st4a });
    let oldall = {
        let ah = xa_sb_get(" ?all_tparams", st4);
        if ah.is_none() {
            None
        } else {
            tail(ah)
        }
    };
    let newall = xa_str_list_to_avl(tparams, oldall);
    let st5 = xa_sb_put(" ?all_tparams", newall, st4);
    xa_cmod_set_typtbl(mod_, vec![ft, st5])
}

/// Records that user code defined a function shadowing a public stdlib name so polymorphic stdlib typing
/// does not override the user's definition.
pub fn xa_scan_pre_mark_user_std(fname: Val, mod_: Val) -> Val {
    let tt = xa_cmod_typtbl(mod_);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    xa_cmod_set_typtbl(mod_, vec![ft, xa_sb_put(concat(" ?user_std:", fname), true, st)])
}

/// Explicit-stack scan testing whether any nested expression (e.g. inside `xa-try`) contains a typed
/// `lambda` or typed `mv-let` binder without triggering `has_ho` / `has_ho_strong` on untyped `xa-try` thunks.
pub fn xa_scan_pre_has_typed_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if pairp(e).is_none() {
            xa_scan_pre_has_typed_p(rem)
        } else {
            let hd = head(e);
            let args = tail(e);
            if symbolp(hd).is_none() {
                xa_scan_pre_has_typed_p(xa_rev_prepend(e, rem))
            } else {
                let hn = xa_bi_name(hd.to_string());
                if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                    xa_scan_pre_has_typed_p(rem)
                } else if al_truthy(&(xa_rec_kw_put_p(hn, args))) {
                    true
                } else if ((hn == "lambda") && pairp(args)) {
                    let lh = xa_parse_lambda_hdr(args);
                    if (al_truthy(&(xa_pure_typed_binder_p(nth(0, lh)))) || al_truthy(&(nth(2, lh)))) {
                        true
                    } else {
                        xa_scan_pre_has_typed_p(xa_rev_prepend(nth(4, lh), rem))
                    }
                } else if ((hn == "mv-let") && pairp(args) && pairp(tail(args))) {
                    if al_truthy(&(xa_pure_typed_binder_p(head(args)))) {
                        true
                    } else {
                        xa_scan_pre_has_typed_p(cons(nth(1, args), xa_rev_prepend(tail(tail(args)), rem)))
                    }
                } else {
                    xa_scan_pre_has_typed_p(xa_rev_prepend(args, rem))
                }
            }
        }
    }
}

/// Pushes reachable short-circuit operands of `and` (`stop-t` = `nil`) or `or` (`stop-t` = `t`) inside a refinement
/// predicate onto `rem`, returning `(t . nil)` if any pruned dead tail holds a typed binder or `(nil . new-stk)` else.
pub fn xa_scan_pre_ho_sc(args: Val, lex: Val, stop_t: Val, rem: Val) -> Val {
    if pairp(args).is_none() {
        cons(None, rem)
    } else {
        let a = head(args);
        let tl = tail(args);
        if al_truthy(&(if al_truthy(&(stop_t)) {
            ((a == true) && (xa_sb_has_p("t", lex)).is_none())
        } else {
            a.is_none()
        })) {
            if (pairp(tl) &&
                al_truthy(&(xa_asm_proper_list_p(tl))) &&
                al_truthy(&(xa_scan_pre_has_typed_p(tl)))) {
                cons(true, None)
            } else {
                cons(None, rem)
            }
        } else {
            xa_scan_pre_ho_sc(tl, lex, stop_t, cons(cons(a, lex), rem))
        }
    }
}

/// Explicit-stack scan classifying user higher-order constructs: `3` for typed lambda/mv-let, `2` for strong HO,
/// `1` for soft HO, `0` for none; keeps scanning past `2` so nested typed binders still trigger `" ?has_gen"`.
/// When `refp` is true (scanning refinement predicates), dead constant branches of `and`/`or`/`if` do not promote HO
/// while still scanning for nested typed binders that require annotation stripping.
pub fn xa_scan_pre_ho_loop(stk: Val, best: Val, refp: Val) -> Val {
    if stk.is_none() {
        best
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let e = head(it);
        let lex = tail(it);
        if pairp(e).is_none() {
            xa_scan_pre_ho_loop(rem, best, refp)
        } else {
            let hd = head(e);
            let args = tail(e);
            if symbolp(hd).is_none() {
                let nb = (if (pairp(hd) && symbolp(head(hd)) && (head(hd).to_string() == "lambda")) { (if (best < 2) { 2 } else { best }) } else { (if (best < 1) { 1 } else { best }) });
                xa_scan_pre_ho_loop(cons(cons(hd, lex), xa_nt_gref_push_pol(args, lex, rem)), nb, refp)
            } else {
                let hn = xa_bi_name(hd.to_string());
                if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                    xa_scan_pre_ho_loop(rem, best, refp)
                } else if al_truthy(&(xa_rec_kw_put_p(hn, args))) {
                    3
                } else if (hn == "xa-try") {
                    if al_truthy(&(xa_scan_pre_has_typed_p(args))) {
                        3
                    } else {
                        xa_scan_pre_ho_loop(rem, best, refp)
                    }
                } else if ((hn == "funcall") ||
                    (hn == "pfold") ||
                    (hn == "pmap") ||
                    (hn == "pmap-vec") ||
                    (hn == "map-fold")) {
                    xa_scan_pre_ho_loop(xa_nt_gref_push_pol(args, lex, rem), (if (best < 2) { 2 } else { best }), refp)
                } else if (!((xa_sb_has_p(hd.to_string(), lex)).is_none())) {
                    xa_scan_pre_ho_loop(xa_nt_gref_push_pol(args, lex, rem), (if (best < 2) { 2 } else { best }), refp)
                } else if (al_truthy(&(refp)) && ((hn == "and") || (hn == "or"))) {
                    let sr = xa_scan_pre_ho_sc(args, lex, (hn == "or"), rem);
                    if al_truthy(&(head(sr))) {
                        3
                    } else {
                        xa_scan_pre_ho_loop(tail(sr), best, refp)
                    }
                } else if (al_truthy(&(refp)) &&
                    (hn == "if") &&
                    pairp(args) &&
                    pairp(tail(args)) &&
                    (head(args).is_none() || ((head(args) == true) && (xa_sb_has_p("t", lex)).is_none()))) {
                    let has_els = pairp(tail(tail(args)));
                    let live = if head(args).is_none() {
                        (if al_truthy(&(has_els)) { nth(2, args) } else { None })
                    } else {
                        nth(1, args)
                    };
                    let dead = (if head(args).is_none() { nth(1, args) } else { (if al_truthy(&(has_els)) { nth(2, args) } else { None }) });
                    let has_dead = (if head(args).is_none() { true } else { has_els });
                    let nb = (if (has_els.is_none() && (best < 1)) { 1 } else { best });
                    if (al_truthy(&(has_dead)) && al_truthy(&(xa_scan_pre_has_typed_p(vec![dead])))) {
                        3
                    } else {
                        xa_scan_pre_ho_loop(if ((!head(args).is_none()) || al_truthy(&(has_els))) {
                            cons(cons(live, lex), rem)
                        } else {
                            rem
                        }, nb, refp)
                    }
                } else if (hn == "lambda") {
                    if pairp(args) {
                        let lh = xa_parse_lambda_hdr(args);
                        if (al_truthy(&(xa_pure_typed_binder_p(nth(0, lh)))) || al_truthy(&(nth(2, lh)))) {
                            3
                        } else {
                            let nlex = xa_scan_pre_add_syms(nth(1, lh), lex);
                            xa_scan_pre_ho_loop(xa_nt_gref_push_pol(nth(4, lh), nlex, rem), (if (best < 1) { 1 } else { best }), refp)
                        }
                    } else {
                        xa_scan_pre_ho_loop(rem, (if (best < 1) { 1 } else { best }), refp)
                    }
                } else if ((hn == "let") || (hn == "let*")) {
                    if pairp(args).is_none() {
                        xa_scan_pre_ho_loop(rem, best, refp)
                    } else {
                        xa_scan_pre_ho_let(head(args), (hn == "let*"), lex, lex, tail(args), rem, best, refp)
                    }
                } else if (hn == "mv-let") {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                        xa_scan_pre_ho_loop(rem, best, refp)
                    } else if al_truthy(&(xa_pure_typed_binder_p(head(args)))) {
                        3
                    } else {
                        let nlex = xa_scan_pre_add_syms(head(args), lex);
                        xa_scan_pre_ho_loop(cons(cons(nth(1, args), lex), xa_nt_gref_push_pol(tail(tail(args)), nlex, rem)), best, refp)
                    }
                } else if (hn == "case") {
                    if pairp(args).is_none() {
                        xa_scan_pre_ho_loop(rem, best, refp)
                    } else {
                        xa_scan_pre_ho_loop(cons(cons(head(args), lex), xa_scan_pre_push_case(tail(args), lex, rem)), best, refp)
                    }
                } else if (hn == "cond") {
                    xa_scan_pre_ho_loop(xa_scan_pre_push_cond(args, lex, rem), best, refp)
                } else if ((hn == "if") && pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none()) {
                    xa_scan_pre_ho_loop(xa_nt_gref_push_pol(args, lex, rem), (if (best < 1) { 1 } else { best }), refp)
                } else if (hn == "__xa_uniq") {
                    if pairp(tail(args)) {
                        xa_scan_pre_ho_loop(cons(cons(nth(1, args), lex), rem), best, refp)
                    } else {
                        xa_scan_pre_ho_loop(rem, best, refp)
                    }
                } else if (hn == "__xa_setq") {
                    if pairp(tail(args)) {
                        xa_scan_pre_ho_loop(cons(cons(nth(1, args), lex), rem), best, refp)
                    } else {
                        xa_scan_pre_ho_loop(rem, best, refp)
                    }
                } else {
                    xa_scan_pre_ho_loop(xa_nt_gref_push_pol(args, lex, rem), best, refp)
                }
            }
        }
    }
}

/// Adds bare or typed parameter names into an AVL lexical set for `xa-scan-pre-ho-loop`.
pub fn xa_scan_pre_add_syms(ps: Val, lex: Val) -> Val {
    if pairp(ps).is_none() {
        lex
    } else {
        let p = head(ps);
        let s = (if pairp(p) { head(p) } else { p });
        xa_scan_pre_add_syms(tail(ps), (if symbolp(s) { xa_avl_put(s.to_string(), true, lex) } else { lex }))
    }
}

/// Pushes `case` clause bodies (skipping key datums) onto the higher-order pre-scan stack.
pub fn xa_scan_pre_push_case(cls: Val, lex: Val, stk: Val) -> Val {
    if pairp(cls).is_none() {
        stk
    } else {
        let cl = head(cls);
        xa_scan_pre_push_case(tail(cls), lex, (if pairp(cl) { xa_nt_gref_push_pol(tail(cl), lex, stk) } else { stk }))
    }
}

/// Pushes `cond` clause tests and bodies onto the higher-order pre-scan stack.
pub fn xa_scan_pre_push_cond(cls: Val, lex: Val, stk: Val) -> Val {
    if pairp(cls).is_none() {
        stk
    } else {
        let cl = head(cls);
        xa_scan_pre_push_cond(tail(cls), lex, (if pairp(cl) { xa_nt_gref_push_pol(cl, lex, stk) } else { stk }))
    }
}

/// Pushes `let`/`let*` initializers and body onto the higher-order pre-scan stack with accurate local scoping.
pub fn xa_scan_pre_ho_let(bnds: Val, isstar: Val, olex: Val, clex: Val, body: Val, stk: Val, best: Val, refp: Val) -> Val {
    if pairp(bnds).is_none() {
        xa_scan_pre_ho_loop(xa_nt_gref_push_pol(body, clex, stk), best, refp)
    } else {
        let b = head(bnds);
        let vn = (if pairp(b) { xa_mac_bnd_var(b) } else { None });
        let nlex = (if symbolp(vn) { xa_avl_put(vn.to_string(), true, clex) } else { clex });
        let evallex = (if al_truthy(&(isstar)) { clex } else { olex });
        let nstk = (if (pairp(b) && pairp(tail(b))) { cons(cons(nth(1, b), evallex), stk) } else { stk });
        xa_scan_pre_ho_let(tail(bnds), isstar, olex, nlex, body, nstk, best, refp)
    }
}

/// Pushes 3-element inline parameter refinement predicates `(name T pred)` under `lex` onto `stk`.
pub fn xa_scan_pre_push_param_preds(ps: Val, lex: Val, stk: Val) -> Val {
    if pairp(ps).is_none() {
        stk
    } else {
        let p = head(ps);
        xa_scan_pre_push_param_preds(tail(ps), lex, if (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) {
            cons(cons(nth(2, p), lex), stk)
        } else {
            stk
        })
    }
}

/// Pushes an inline return refinement predicate `(T pred)` under `lex` + `result` onto `stk`.
pub fn xa_scan_pre_push_ret_pred(hdr: Val, sig: Val, st: Val, lex: Val, stk: Val) -> Val {
    if head(sig).is_none() {
        stk
    } else {
        let tps = (if pairp(hdr) { nth(2, xa_parse_fn_hdr(hdr, "Function error")) } else { None });
        let tpset = (if tps.is_none() { None } else { xa_str_list_to_avl(tps, None) });
        let sp = xa_split_ret_refinement_tp(nth(1, sig), st, true, tpset);
        if tail(sp).is_none() {
            stk
        } else {
            cons(cons(tail(sp), xa_avl_put("result", true, lex)), stk)
        }
    }
}

/// Classifies higher-order constructs inside a `defun`/`defun-local` body and (when `ccp` holds) its inline refinements.
pub fn xa_scan_pre_defun_ho_in(f: Val, st: Val, ccp: Val) -> Val {
    if (!(pairp(tail(f)) && pairp(tail(tail(f))) && pairp(tail(tail(tail(f)))))) {
        0
    } else {
        let sig = xa_split_defun_sig(tail(tail(tail(f))));
        let lex0 = xa_scan_pre_add_syms(nth(2, f), None);
        let b0 = xa_scan_pre_ho_loop(xa_nt_gref_push_pol(nth(4, sig), lex0, None), 0, None);
        if (ccp.is_none() || (b0 == 3)) {
            b0
        } else {
            let rstk = xa_scan_pre_push_ret_pred(nth(1, f), sig, st, lex0, xa_scan_pre_push_param_preds(nth(2, f), lex0, None));
            if rstk.is_none() {
                b0
            } else {
                xa_scan_pre_ho_loop(rstk, b0, true)
            }
        }
    }
}

/// Classifies higher-order constructs inside a `defun`/`defun-local` body (`2` strong, `1` soft, `0` none).
pub fn xa_scan_pre_defun_ho(f: Val) -> Val {
    xa_scan_pre_defun_ho_in(f, None, None)
}

/// Records `" ?has_ho"` in the module's struct table so typed modules with lambdas/non-sym calls run `xa-gtyp-check-mod-lim`.
pub fn xa_scan_pre_mark_ho(mod_: Val) -> Val {
    let tt = xa_cmod_typtbl(mod_);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    if ((!st.is_none()) &&
        (al_truthy(&(xa_sb_has_p(" ?has_gen", st))) || al_truthy(&(xa_sb_has_p(" ?has_ho", st))))) {
        mod_
    } else {
        xa_cmod_set_typtbl(mod_, vec![ft, xa_sb_put(" ?has_ho", true, st)])
    }
}

/// Records `" ?has_ho_strong"` (without setting `" ?has_gen"`) for modules using `funcall`, `pmap`, `pfold`, or local-var calls.
pub fn xa_scan_pre_mark_ho_strong(mod_: Val) -> Val {
    let tt = xa_cmod_typtbl(mod_);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    if ((!st.is_none()) &&
        (al_truthy(&(xa_sb_has_p(" ?has_gen", st))) || al_truthy(&(xa_sb_has_p(" ?has_ho_strong", st))))) {
        mod_
    } else {
        xa_cmod_set_typtbl(mod_, vec![ft, xa_sb_put(" ?has_ho_strong", true, st)])
    }
}

/// Records `" ?has_gen"` and `" ?has_let_ann"` in `stypes` so typed `lambda`/`bind`/`mv-let` always run generic checking and stripping.
pub fn xa_scan_pre_mark_let_ann(mod_: Val) -> Val {
    let tt = xa_cmod_typtbl(mod_);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    xa_cmod_set_typtbl(
        mod_,
        vec![ft, xa_sb_put(" ?has_let_ann", true, xa_sb_put(" ?has_gen", true, st))]
    )
}

/// Records one key->val metadata flag in `mod`'s `stypes` table during pre-scanning.
pub fn xa_scan_pre_st_put(k: Val, v: Val, mod_: Val) -> Val {
    let tt = xa_cmod_typtbl(mod_);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    xa_cmod_set_typtbl(mod_, vec![ft, xa_sb_put(k, v, st)])
}

/// Appends one entry onto a list-valued metadata key in `mod`'s `stypes` table.
pub fn xa_scan_pre_st_cons(k: Val, item: Val, mod_: Val) -> Val {
    let tt = xa_cmod_typtbl(mod_);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    let old = (if st.is_none() { None } else { xa_sb_get_val(k, st) });
    xa_cmod_set_typtbl(mod_, vec![ft, xa_sb_put(k, cons(item, old), st)])
}

/// Counts the total compiler-generated `defun`s emitted after a `__xa_data_meta` (type predicate plus per-variant ctors/preds/accessors).
pub fn xa_data_genfn_count(vmeta: Val, acc: Val) -> Val {
    if vmeta.is_none() {
        acc
    } else {
        xa_data_genfn_count(tail(vmeta), (acc + (2 + xa_list_len(nth(2, head(vmeta))))))
    }
}

/// Tail-recursive pre-pass registering `__xa_struct_meta`/`__xa_data_meta`/`__xa_type_meta`, tracking stdlib/generated defs
/// under `--strict-types`, and setting `" ?has_gen"` / `" ?has_let_ann"` / `" ?has_ho"` / `" ?has_ho_strong"`.
pub fn xa_scan_pre_metas_loop(forms: Val, mod_: Val, instd: Val, genleft: Val, strict_p: Val) -> Val {
    if forms.is_none() {
        mod_
    } else {
        let f0 = head(forms);
        let f = if (pairp(f0) && (head(f0) == sym("__xa_mod_top")) && pairp(tail(tail(f0)))) {
            nth(2, f0)
        } else {
            f0
        };
        if (pairp(f) && (head(f) == sym("__xa_std_begin"))) {
            xa_scan_pre_metas_loop(tail(forms), mod_, true, 0, strict_p)
        } else if (pairp(f) && (head(f) == sym("__xa_std_end"))) {
            xa_scan_pre_metas_loop(tail(forms), mod_, None, 0, strict_p)
        } else if (pairp(f) && (head(f) == sym("__xa_type_meta"))) {
            let m1 = if (al_truthy(&(strict_p)) && instd.is_none() && pairp(tail(tail(tail(tail(f)))))) {
                xa_scan_pre_st_cons(" ?user_taliases", cons(nth(1, f), nth(4, f)), mod_)
            } else {
                mod_
            };
            xa_scan_pre_metas_loop(tail(forms), m1, instd, 0, strict_p)
        } else if (pairp(f) && (head(f) == sym("__xa_struct_meta"))) {
            let m1 = xa_scan_pre_struct_meta(f, mod_);
            let m2 = if (al_truthy(&(strict_p)) && instd.is_none()) {
                xa_scan_pre_st_cons(" ?user_types", nth(1, f), m1)
            } else {
                m1
            };
            let nf = (if (pairp(tail(tail(f))) && numberp(nth(2, f))) { nth(2, f) } else { 0 });
            xa_scan_pre_metas_loop(tail(forms), m2, instd, (if al_truthy(&(strict_p)) { (2 + (2 * nf)) } else { 0 }), strict_p)
        } else if (pairp(f) && (head(f) == sym("__xa_newtype_meta"))) {
            let m2 = if (al_truthy(&(strict_p)) && instd.is_none()) {
                xa_scan_pre_st_cons(" ?user_types", nth(1, f), mod_)
            } else {
                mod_
            };
            xa_scan_pre_metas_loop(tail(forms), m2, instd, (if al_truthy(&(strict_p)) { xa_nt_genfn_count(f, mod_) } else { 0 }), strict_p)
        } else if (pairp(f) && (head(f) == sym("__xa_data_meta"))) {
            let m1 = xa_scan_pre_data_meta(f, mod_);
            let m2 = if (al_truthy(&(strict_p)) && instd.is_none()) {
                xa_scan_pre_st_cons(" ?user_types", nth(1, f), m1)
            } else {
                m1
            };
            let vm = (if pairp(tail(tail(tail(f)))) { nth(3, f) } else { None });
            xa_scan_pre_metas_loop(tail(forms), m2, instd, (if al_truthy(&(strict_p)) { (1 + xa_data_genfn_count(vm, 0)) } else { 0 }), strict_p)
        } else if (pairp(f) && ((head(f) == sym("defun")) || (head(f) == sym("defun-local")))) {
            let fn0 = (if pairp(tail(f)) { xa_def_hdr_name(nth(1, f)) } else { None });
            let mod0a = (if (al_truthy(&(strict_p)) && al_truthy(&(instd)) && (!fn0.is_none())) { xa_scan_pre_st_put(concat(" ?std_fn:", fn0.to_string()), true, mod_) } else { (if (al_truthy(&(strict_p)) && instd.is_none() && (genleft == 0) && (!fn0.is_none())) { xa_scan_pre_st_put(concat(" ?std_fn:", fn0.to_string()), None, mod_) } else { mod_ }) });
            let mod0b = (if (al_truthy(&(strict_p)) && (genleft > 0) && (!fn0.is_none())) { xa_scan_pre_st_put(concat(" ?genfn:", fn0.to_string()), true, mod0a) } else { (if (al_truthy(&(strict_p)) && instd.is_none() && (genleft == 0) && (!fn0.is_none())) { xa_scan_pre_st_put(concat(" ?genfn:", fn0.to_string()), None, mod0a) } else { mod0a }) });
            let ngl = (if (genleft > 0) { (genleft - 1) } else { 0 });
            let mod1 = if (instd.is_none() && (!fn0.is_none()) && al_truthy(&(xa_pub_std_name_p(fn0.to_string())))) {
                xa_scan_pre_mark_user_std(fn0.to_string(), mod0b)
            } else {
                mod0b
            };
            let tt = xa_cmod_typtbl(mod1);
            let st = (if tt.is_none() { None } else { head(tail(tt)) });
            let hasg = (if (!st.is_none()) { xa_sb_has_p(" ?has_gen", st) } else { None });
            let hasla = (if (!st.is_none()) { xa_sb_has_p(" ?has_let_ann", st) } else { None });
            if (al_truthy(&(hasg)) && al_truthy(&(hasla))) {
                xa_scan_pre_metas_loop(tail(forms), mod1, instd, ngl, strict_p)
            } else if (hasg.is_none() && al_truthy(&(xa_scan_pre_defun_has_param_p(f, st)))) {
                let mod2 = xa_scan_pre_mark_gen(mod1);
                let mod3 = if (instd.is_none() &&
                        hasla.is_none() &&
                        (xa_scan_pre_defun_ho_in(f, st, xa_cmod_contracts_p(mod1)) == 3)) {
                    xa_scan_pre_mark_let_ann(mod2)
                } else {
                    mod2
                };
                xa_scan_pre_metas_loop(tail(forms), mod3, instd, ngl, strict_p)
            } else if instd.is_none() {
                let hk = xa_scan_pre_defun_ho_in(f, st, xa_cmod_contracts_p(mod1));
                if (hk == 3) {
                    xa_scan_pre_metas_loop(tail(forms), xa_scan_pre_mark_let_ann(mod1), instd, ngl, strict_p)
                } else if al_truthy(&(hasg)) {
                    xa_scan_pre_metas_loop(tail(forms), mod1, instd, ngl, strict_p)
                } else if (hk == 2) {
                    xa_scan_pre_metas_loop(tail(forms), xa_scan_pre_mark_ho_strong(mod1), instd, ngl, strict_p)
                } else if (hk == 1) {
                    xa_scan_pre_metas_loop(tail(forms), xa_scan_pre_mark_ho(mod1), instd, ngl, strict_p)
                } else {
                    xa_scan_pre_metas_loop(tail(forms), mod1, instd, ngl, strict_p)
                }
            } else {
                xa_scan_pre_metas_loop(tail(forms), mod1, instd, ngl, strict_p)
            }
        } else {
            let tt = xa_cmod_typtbl(mod_);
            let st = (if tt.is_none() { None } else { head(tail(tt)) });
            let hasg = (if (!st.is_none()) { xa_sb_has_p(" ?has_gen", st) } else { None });
            let hasla = (if (!st.is_none()) { xa_sb_has_p(" ?has_let_ann", st) } else { None });
            if (instd.is_none() && (hasg.is_none() || hasla.is_none())) {
                let hk = xa_scan_pre_ho_loop(vec![cons(f, None)], 0, None);
                if (hk == 3) {
                    xa_scan_pre_metas_loop(tail(forms), xa_scan_pre_mark_let_ann(mod_), instd, 0, strict_p)
                } else if al_truthy(&(hasg)) {
                    xa_scan_pre_metas_loop(tail(forms), mod_, instd, 0, strict_p)
                } else if (hk == 2) {
                    xa_scan_pre_metas_loop(tail(forms), xa_scan_pre_mark_ho_strong(mod_), instd, 0, strict_p)
                } else if (hk == 1) {
                    xa_scan_pre_metas_loop(tail(forms), xa_scan_pre_mark_ho(mod_), instd, 0, strict_p)
                } else {
                    xa_scan_pre_metas_loop(tail(forms), mod_, instd, 0, strict_p)
                }
            } else {
                xa_scan_pre_metas_loop(tail(forms), mod_, instd, 0, strict_p)
            }
        }
    }
}

/// Pre-pass populating struct/data metas, user-shadowed stdlib names, and `" ?has_gen"` before scanning signatures; the
/// defmacro expander's scratch sandbox compile (`xa-macro-scratch-caps`) drops the host's `--strict-types`.
pub fn xa_scan_pre_metas(forms: Val, mod00: Val) -> Val {
    let _chk = xa_check_strict_notc_conflict(mod00);
    let cspec = xa_cmod_caps(mod00);
    let mod_ = if (al_truthy(&(xa_cmod_strict_types_p(mod00))) &&
            al_truthy(&(xa_cmod_sandbox_p(mod00))) &&
            pairp(cspec) &&
            al_eq(head(cspec), sym("xa-macro-scratch"))) {
        xa_cmod_set_cflags(mod00, xa_cflags_drop_strict(xa_cmod_cflags(mod00)))
    } else {
        mod00
    };
    let strict_p = xa_cmod_strict_types_p(mod_);
    let mod0 = (if al_truthy(&(strict_p)) { xa_scan_pre_mark_gen(mod_) } else { mod_ });
    xa_scan_pre_metas_loop(forms, xa_nt_scan_seed(forms, mod0), None, 0, strict_p)
}

/// Returns `cflags` with slot 8 (`strict-tc`) cleared, preserving slots 0..7 and slots 9..11 (`mt-opts`, `acr-preempt`, fp-contract key).
pub fn xa_cflags_drop_strict(cf: Val) -> Val {
    let mt = xa_nth_safe(9, cf);
    let acr = xa_nth_safe(10, cf);
    xa_cflags_keep11(
        (if (!acr.is_none()) { vec![
            xa_nth_safe(0, cf),
            xa_nth_safe(1, cf),
            xa_nth_safe(2, cf),
            xa_nth_safe(3, cf),
            xa_nth_safe(4, cf),
            xa_nth_safe(5, cf),
            xa_nth_safe(6, cf),
            xa_nth_safe(7, cf),
            None,
            mt,
            acr
        ] } else { (if (!mt.is_none()) { vec![
            xa_nth_safe(0, cf),
            xa_nth_safe(1, cf),
            xa_nth_safe(2, cf),
            xa_nth_safe(3, cf),
            xa_nth_safe(4, cf),
            xa_nth_safe(5, cf),
            xa_nth_safe(6, cf),
            xa_nth_safe(7, cf),
            None,
            mt
        ] } else { vec![
            xa_nth_safe(0, cf),
            xa_nth_safe(1, cf),
            xa_nth_safe(2, cf),
            xa_nth_safe(3, cf),
            xa_nth_safe(4, cf),
            xa_nth_safe(5, cf),
            xa_nth_safe(6, cf),
            xa_nth_safe(7, cf)
        ] }) }),
        cf
    )
}

/// Full compiler scan entry point running pure/module/seeded-macro expansion before collecting functions and metadata.
pub fn xa_scan_top_loop_if(forms: Val, mod_: Val, ifm: Val) -> Val {
    let _pchk = xa_check_pure_syntax(forms);
    let _nchk = xa_mod_chk_nested_modimp(forms);
    let mforms = (if al_truthy(&(xa_mod_has_forms_p(forms))) { xa_expand_modules_if(forms, ifm) } else { forms });
    let xforms = xa_expand_macros_seeded(mforms, ifm);
    xa_scan_top_raw(xforms, xa_scan_pre_metas(xforms, mod_))
}

/// Whole-program compiler scan entry point expanding modules/macros and building the `xa-cmod` symbol/function tables.
pub fn xa_scan_top_loop(forms: Val, mod_: Val) -> Val {
    xa_scan_top_loop_if(forms, mod_, None)
}

/// Fast entry when FORMS is already the exact output of xa-prep-forms-opts /
/// xa-prep-forms-with (pure-syntax, nested-modimp,
/// module expansion, and macro expansion have already run).
pub fn xa_scan_top_loop_pre(forms: Val, mod_: Val) -> Val {
    xa_scan_top_raw(forms, xa_scan_pre_metas(forms, mod_))
}

/// Walks already-expanded top-level forms to register functions, exports, FFI declarations, and top-level expressions in `xa-cmod`.
pub fn xa_scan_top_raw(forms: Val, mod_: Val) -> Val {
    if forms.is_none() {
        let v = tail(tail(tail(mod_)));
        let ffi0 = xa_cmod_ffi(mod_);
        let mod0 = xa_cmod_with_v(
            mod_,
            map_put(map_put(map_put(v, 1, reverse(al_at(v, 1))), 4, reverse(al_at(v, 4))), 16, reverse(al_at(v, 16)))
        );
        let mod1 = if pairp(ffi0) {
            xa_cmod_set_ffi(mod0, cons(reverse(head(ffi0)), reverse(tail(ffi0))))
        } else {
            mod0
        };
        xa_scan_finish_pending_contracts(mod1)
    } else {
        let rw = xa_scan_cb_rewrite_top(head(forms));
        if (!tail(rw).is_none()) {
            xa_scan_top_raw(cons(head(rw), tail(forms)), xa_scan_cb_note(tail(rw), mod_))
        } else {
            let f = head(forms);
            let rem = tail(forms);
            if (pairp(f) &&
                ((head(f) == sym("__xa_struct_meta")) ||
                    (head(f) == sym("__xa_type_meta")) ||
                    (head(f) == sym("__xa_mod_priv_meta")) ||
                    (head(f) == sym("__xa_std_begin")) ||
                    (head(f) == sym("__xa_std_end")) ||
                    (head(f) == sym("__xa_newtype_meta")))) {
                xa_scan_top_raw(rem, mod_)
            } else if (pairp(f) && (head(f) == sym("__xa_data_meta"))) {
                xa_scan_top_raw(rem, mod_)
            } else if (pairp(f) && (head(f) == sym("__xa_mod_top"))) {
                xa_scan_top_raw(cons(nth(2, f), rem), mod_)
            } else if (pairp(f) && (head(f) == sym("defun"))) {
                xa_scan_defun(f, None, rem, mod_)
            } else if (pairp(f) && (head(f) == sym("defun-local"))) {
                xa_scan_defun(f, true, rem, mod_)
            } else if (pairp(f) && (head(f) == sym("export"))) {
                xa_scan_export(tail(f), rem, mod_)
            } else if (pairp(f) && (head(f) == sym("extern-c"))) {
                xa_scan_extern_c(f, rem, mod_)
            } else if (pairp(f) && (head(f) == sym("export-c"))) {
                xa_scan_export_c(f, rem, mod_)
            } else if (pairp(f) && (head(f) == sym("defvar"))) {
                xa_scan_defvar(f, rem, mod_)
            } else {
                let f1 = xa_ref_lower_asserts(f, xa_cmod_contracts_p(mod_));
                let v = tail(tail(tail(mod_)));
                let mod2 = xa_cmod_with_v(mod_, map_put(v, 4, cons(f1, al_at(v, 4))));
                xa_scan_top_raw(rem, mod2)
            }
        }
    }
}

/// Zero-allocation spine-walking step for `xa-scan-has-ffi-cb-p`, pushing only nested compound subforms.
pub fn xa_scan_ffi_cb_spine(e: Val, stk: Val) -> Val {
    if pairp(e) {
        let a = head(e);
        xa_scan_ffi_cb_spine(tail(e), (if pairp(a) { cons(a, stk) } else { stk }))
    } else {
        xa_scan_has_ffi_cb_p(stk)
    }
}

/// Fast explicit-stack predicate testing whether any raw `(ffi-callback ...)` form occurs outside quoted data.
pub fn xa_scan_has_ffi_cb_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if pairp(e).is_none() {
            xa_scan_has_ffi_cb_p(rem)
        } else {
            let hd = head(e);
            if symbolp(hd) {
                if (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit"))) {
                    xa_scan_has_ffi_cb_p(rem)
                } else if al_eq(hd, sym("ffi-callback")) {
                    true
                } else {
                    let s = hd.to_string();
                    let n = s.len();
                    if ((n > 0) && al_truthy(&(xa_str_has_upper_p(s, 0, n)))) {
                        let low = string_downcase(s);
                        if ((low == "quote") || (low == "__xa_vec_lit")) {
                            xa_scan_has_ffi_cb_p(rem)
                        } else if (low == "ffi-callback") {
                            true
                        } else {
                            xa_scan_ffi_cb_spine(tail(e), rem)
                        }
                    } else {
                        xa_scan_ffi_cb_spine(tail(e), rem)
                    }
                }
            } else if pairp(hd) {
                xa_scan_ffi_cb_spine(tail(e), cons(hd, rem))
            } else {
                xa_scan_ffi_cb_spine(tail(e), rem)
            }
        }
    }
}

/// Rewrites raw `(ffi-callback ...)` forms in the code of top-level form `f` into opaque `__xa_ffi_cb` forms,
/// returning `(new-form . callback-target-names)` (names nil when nothing was rewritten).
pub fn xa_scan_cb_rewrite_top(f: Val) -> Val {
    if pairp(f).is_none() {
        cons(f, None)
    } else if ((al_eq(head(f), sym("defun")) || al_eq(head(f), sym("defun-local"))) &&
        pairp(tail(f)) &&
        pairp(tail(tail(f)))) {
        let bd = tail(tail(tail(f)));
        if xa_scan_has_ffi_cb_p(bd).is_none() {
            cons(f, None)
        } else {
            let r = xa_ffi_cb_rewrite_body(bd);
            if tail(r).is_none() {
                cons(f, None)
            } else {
                cons(cons(head(f), cons(nth(1, f), cons(nth(2, f), head(r)))), tail(r))
            }
        }
    } else if (al_eq(head(f), sym("extern-c")) ||
        al_eq(head(f), sym("export-c")) ||
        al_eq(head(f), sym("export")) ||
        al_eq(head(f), sym("__xa_struct_meta")) ||
        al_eq(head(f), sym("__xa_type_meta")) ||
        al_eq(head(f), sym("__xa_data_meta")) ||
        al_eq(head(f), sym("__xa_newtype_meta")) ||
        al_eq(head(f), sym("__xa_mod_priv_meta")) ||
        al_eq(head(f), sym("__xa_std_begin")) ||
        al_eq(head(f), sym("__xa_std_end"))) {
        cons(f, None)
    } else if al_eq(head(f), sym("__xa_mod_top")) {
        cons(f, None)
    } else {
        if xa_scan_has_ffi_cb_p(vec![f]).is_none() {
            cons(f, None)
        } else {
            let r = xa_ffi_cb_rewrite_body(vec![f]);
            if tail(r).is_none() {
                cons(f, None)
            } else {
                cons(head(head(r)), tail(r))
            }
        }
    }
}

/// Records callback target functions as export roots (kept by tree shaking, excluded from closed-world rewrites)
/// and sets the `" ?ffi_cb_used"` marker in `stypes` so callback collection can skip callback-free modules.
pub fn xa_scan_cb_note(afns: Val, mod_: Val) -> Val {
    let v = tail(tail(tail(mod_)));
    let mod1 = xa_cmod_with_v(mod_, map_put(v, 16, xa_rev_prepend(afns, al_at(v, 16))));
    let tt = xa_cmod_typtbl(mod1);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    xa_cmod_set_typtbl(mod1, vec![ft, xa_sb_put(" ?ffi_cb_used", true, st)])
}

/// Maps FFI parameter descriptors `((name . ffi-ty) ...)` into normalized gradual parameter types for `ftypes`.
pub fn xa_scan_ffi_param_norms(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_scan_ffi_param_norms(tail(ps), cons(xa_ffi_type_to_alien_norm(tail(head(ps))), acc))
    }
}

/// Parses and registers a top-level `(extern-c ...)` declaration in `xa-cmod`'s FFI list, `ftypes`, and `stypes`.
pub fn xa_scan_extern_c(f: Val, rem: Val, mod_: Val) -> Val {
    let decl = xa_ffi_parse_extern(f);
    let anm = xa_ffi_ext_alien_name(decl);
    let ps = xa_ffi_ext_params(decl);
    let rty = xa_ffi_ext_ret(decl);
    let ffi0 = xa_cmod_ffi(mod_);
    let exts0 = (if pairp(ffi0) { head(ffi0) } else { None });
    let exps0 = (if pairp(ffi0) { tail(ffi0) } else { None });
    let mod1 = xa_cmod_set_ffi(mod_, cons(cons(decl, exts0), exps0));
    let pnorms = xa_scan_ffi_param_norms(ps, None);
    let rnorm = xa_ffi_type_to_alien_norm(rty);
    let mod2 = xa_scan_record_fntype(anm, pnorms, rnorm, true, mod1);
    let tt = xa_cmod_typtbl(mod2);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let __th_1 = (if tt.is_none() { None } else { head(tail(tt)) });
    let __th_2 = xa_sb_put(" ?has_extern_c", true, __th_1);
    let __th_3 = xa_sb_put(concat(" ?extern_c:", anm), true, __th_2);
    let __th_4 = vec![ft, __th_3];
    let __th_5 = xa_cmod_set_typtbl(mod2, __th_4);
    xa_scan_top_raw(rem, __th_5)
}

/// Parses and registers a top-level `(export-c ...)` declaration in `xa-cmod`'s FFI list and export roots.
pub fn xa_scan_export_c(f: Val, rem: Val, mod_: Val) -> Val {
    let decl = xa_ffi_parse_export(f);
    let afn = xa_ffi_exp_alien_fn(decl);
    let ffi0 = xa_cmod_ffi(mod_);
    let exts0 = (if pairp(ffi0) { head(ffi0) } else { None });
    let exps0 = (if pairp(ffi0) { tail(ffi0) } else { None });
    let mod1 = xa_cmod_set_ffi(mod_, cons(exts0, cons(decl, exps0)));
    let v = tail(tail(tail(mod1)));
    let mod2 = xa_cmod_with_v(mod1, map_put(v, 16, cons(afn, al_at(v, 16))));
    xa_scan_top_raw(rem, mod2)
}

/// Maps each ADT variant's integer discriminant tag under `"datatag:<tag>"` in `stypes` for type inference.
pub fn xa_scan_data_put_tags(vmeta: Val, tkey: Val, st: Val) -> Val {
    if vmeta.is_none() {
        st
    } else {
        let tagk = nth(1, head(vmeta));
        xa_scan_data_put_tags(tail(vmeta), tkey, xa_sb_put(concat("datatag:", tagk.to_string()), tkey, st))
    }
}

/// Appends symbols from an `(export ...)` form into `xa-cmod`'s export list (slot 16).
pub fn xa_scan_export(syms: Val, rem: Val, mod_: Val) -> Val {
    if syms.is_none() {
        xa_scan_top_raw(rem, mod_)
    } else {
        let sname = head(syms).to_string();
        let v = tail(tail(tail(mod_)));
        let mod2 = xa_cmod_with_v(mod_, map_put(v, 16, cons(sname, al_at(v, 16))));
        xa_scan_export(tail(syms), rem, mod2)
    }
}

/// Parses bare, typed `(x T)`, and refined `(x T pred)` `defun` parameters under an optional function `tpset`
/// into names, normalized types, preds, and raw types.
pub fn xa_parse_typed_params_tp(ps: Val, stypes: Val, tpset: Val, nacc: Val, tacc: Val, reqacc: Val, rawacc: Val, hastyp: Val) -> Val {
    if ps.is_none() {
        vec![reverse(nacc), reverse(tacc), hastyp, reverse(reqacc), reverse(rawacc)]
    } else {
        let p = head(ps);
        if pairp(p) {
            if (xa_asm_proper_list_p(p).is_none() || symbolp(head(p)).is_none() || pairp(tail(p)).is_none()) {
                panic!("{}", "Invalid parameter specification");
            } else {
                let nm = head(p);
                let rawt = nth(1, p);
                let _vchk = xa_chk_not_values_type(rawt);
                let tp = xa_norm_type_val_in(rawt, stypes, true, tpset, true);
                let tl2 = tail(tail(p));
                if tl2.is_none() {
                    xa_parse_typed_params_tp(tail(ps), stypes, tpset, cons(nm, nacc), cons(tp, tacc), reqacc, cons(rawt, rawacc), (if al_truthy(&(hastyp)) { hastyp } else { (!(tp == 0)) }))
                } else if (pairp(tl2) && tail(tl2).is_none()) {
                    xa_parse_typed_params_tp(tail(ps), stypes, tpset, cons(nm, nacc), cons(tp, tacc), cons(head(tl2), reqacc), cons(rawt, rawacc), (if al_truthy(&(hastyp)) { hastyp } else { (!(tp == 0)) }))
                } else {
                    panic!("{}", "Invalid parameter specification");
                }
            }
        } else if al_truthy(&(xa_rest_marker_p(p))) {
            let _rok = xa_chk_rest_tail_type(tail(ps));
            xa_parse_typed_params_tp(tail(ps), stypes, tpset, nacc, tacc, reqacc, rawacc, hastyp)
        } else {
            xa_parse_typed_params_tp(tail(ps), stypes, tpset, cons(p, nacc), cons(0, tacc), reqacc, cons(None, rawacc), hastyp)
        }
    }
}

/// Stores or clears a function's normalized `(param-types . ret-type)` signature in `xa-cmod`'s gradual type table.
pub fn xa_scan_record_fntype(fname: Val, ptypes: Val, rtype: Val, hastyp: Val, mod_: Val) -> Val {
    let tt = xa_cmod_typtbl(mod_);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    if (al_truthy(&(hastyp)) || (!(rtype == 0))) {
        xa_cmod_set_typtbl(mod_, vec![xa_sb_put(fname, cons(ptypes, rtype), ft), st])
    } else if ((!ft.is_none()) && (!((xa_sb_get(fname, ft)).is_none()))) {
        xa_cmod_set_typtbl(mod_, vec![xa_sb_put(fname, cons(ptypes, 0), ft), st])
    } else {
        mod_
    }
}

/// Records the 0-based `&rest` marker position of a variadic function under `" ?rest:<name>"` and marks
/// `" ?has_gen"` so its raw signature is kept and the precise checker drives its call sites, plus
/// `" ?has_rest"` so `xa-rest-any-p` lets every later `&rest` lookup run. A later non-variadic
/// redefinition of the same name clears the entry instead of leaving the stale one behind, so the
/// redefinition's call sites stop packing a rest list the new parameter list has no slot for.
pub fn xa_scan_record_rest(fname: Val, rawps: Val, mod_: Val) -> Val {
    let ridx = xa_rest_marker_idx(rawps, 0);
    let tt = xa_cmod_typtbl(mod_);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    if (ridx >= 0) {
        let __th_1 = st;
        let __th_2 = xa_sb_put(concat(" ?rest:", fname), ridx, __th_1);
        let __th_3 = xa_sb_put(" ?has_gen", true, __th_2);
        let __th_4 = xa_sb_put(" ?has_rest", true, __th_3);
        let __th_5 = vec![ft, __th_4];
        xa_cmod_set_typtbl(mod_, __th_5)
    } else if (al_truthy(&(xa_rest_any_p(st))) && al_truthy(&(xa_sb_has_p(concat(" ?rest:", fname), st)))) {
        xa_cmod_set_typtbl(mod_, vec![ft, map_del(st, concat(" ?rest:", fname))])
    } else {
        mod_
    }
}

/// True when a module's struct table may hold a `" ?rest:<name>"` entry: the scanner recorded a variadic
/// definition (`" ?has_rest"`) or an imported variadic sibling was registered (`" ?rest_ext"`). Without either,
/// the `&rest` lookups are skipped, so a module without `&rest` builds no `" ?rest:"` key strings at all.
pub fn xa_rest_any_p(st: Val) -> Val {
    al_or(xa_sb_has_p(" ?has_rest", st), || xa_sb_has_p(" ?rest_ext", st))
}

/// Records un-erased raw parameter/return types under `" ?gfn:<name>"` when the module defines generic structs, ADTs, or functions.
pub fn xa_scan_record_raw_fntype(fname: Val, rawptypes: Val, rawrtype: Val, hasret: Val, mod_: Val) -> Val {
    let tt = xa_cmod_typtbl(mod_);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    if (st.is_none() || (xa_sb_get(" ?has_gen", st)).is_none()) {
        mod_
    } else {
        let nst = xa_sb_put(
            concat(" ?gfn:", fname),
            cons(rawptypes, (if al_truthy(&(hasret)) { rawrtype } else { None })),
            st
        );
        xa_cmod_set_typtbl(mod_, vec![ft, nst])
    }
}

/// Records explicit function-level type parameters under `" ?gfntp:<name>"` and marks `" ?has_gen"` in `stypes`.
pub fn xa_scan_record_fntparams(fname: Val, fntparams: Val, mod_: Val) -> Val {
    if fntparams.is_none() {
        mod_
    } else {
        let tt = xa_cmod_typtbl(mod_);
        let ft = (if tt.is_none() { None } else { head(tt) });
        let __th_1 = (if tt.is_none() { None } else { head(tail(tt)) });
        let __th_2 = xa_sb_put(concat(" ?gfntp:", fname), fntparams, __th_1);
        let __th_3 = xa_sb_put(" ?has_gen", true, __th_2);
        let __th_4 = vec![ft, __th_3];
        xa_cmod_set_typtbl(mod_, __th_4)
    }
}

/// Extracts per-parameter uniqueness slots from a `defun` parameter list for affine ownership checking: a base string
/// for `!T`, `(bor . base)` for a `&T` borrow (Wave-T18), else nil.
pub fn xa_parse_param_uniques(ps: Val, uacc: Val, hasu: Val) -> Val {
    if ps.is_none() {
        cons(reverse(uacc), hasu)
    } else {
        let p = head(ps);
        if (pairp(p) && pairp(tail(p))) {
            let rawt = nth(1, p);
            let slot = xa_bor_param_slot(rawt);
            xa_parse_param_uniques(tail(ps), cons(slot, uacc), (if al_truthy(&(hasu)) { hasu } else { (!slot.is_none()) }))
        } else {
            xa_parse_param_uniques(tail(ps), cons(None, uacc), hasu)
        }
    }
}

/// Records a function's uniqueness signature in `utbl` (marking `?has_uniq` when used) and its capability
/// spec in `fncaps`.
pub fn xa_scan_record_fnmeta(fname: Val, paramu: Val, runiq: Val, cspec: Val, mod_: Val) -> Val {
    let haspu = head(paramu);
    let hasu = (if al_truthy(&(haspu)) { haspu } else { (!runiq.is_none()) });
    let uval = (if al_truthy(&(hasu)) { cons(tail(paramu), runiq) } else { None });
    let ut0 = xa_sb_put(fname, uval, xa_cmod_utbl(mod_));
    let low = string_downcase(fname);
    let ut1 = (if (low == fname) { ut0 } else { xa_sb_put(low, uval, ut0) });
    let ut2 = if al_truthy(&(xa_sb_has_p(" ?saw_fnmeta", ut1))) {
        ut1
    } else {
        xa_sb_put(" ?saw_fnmeta", true, ut1)
    };
    let ut3 = if (al_truthy(&(hasu)) && (xa_sb_has_p(" ?has_uniq", ut2)).is_none()) {
        xa_sb_put(" ?has_uniq", true, ut2)
    } else {
        ut2
    };
    let ut4 = if al_truthy(&(haspu)) {
        xa_sb_put(" ?uq_pfns", cons(fname, xa_sb_get_val(" ?uq_pfns", ut3)), ut3)
    } else {
        ut3
    };
    let mod1 = xa_cmod_set_utbl(mod_, ut4);
    xa_cmod_set_fncaps(mod1, xa_sb_put(fname, cspec, xa_cmod_fncaps(mod1)))
}

/// The inferred type describes the primary value independently of its arity.
/// Returns the declared multi-value return count for a function from `cflags` slot 5, or nil if single/undeclared.
pub fn xa_cmod_declared_retcnt(fname: Val, mod_: Val) -> Val {
    xa_sb_get_val(fname, xa_nth_safe(5, xa_cmod_cflags(mod_)))
}

/// Explicit-stack validator checking that every `(fn (A ...) R eff)` and effect-list type argument inside `stk`
/// only references effect variables declared in `effset`.
pub fn xa_validate_fn_type_effs(stk: Val, effset: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (pairp(x) && al_truthy(&(xa_asm_proper_list_p(x))) && symbolp(head(x))) {
            let hs = string_downcase(head(x).to_string());
            let args = tail(x);
            if ((hs == "fn") && (xa_list_len(args) == 3) && al_truthy(&(xa_asm_proper_list_p(head(args))))) {
                let _eok = xa_parse_fn_type_eff(nth(2, args), effset, true);
                xa_validate_fn_type_effs(xa_rev_prepend(head(args), cons(nth(1, args), rem)), effset)
            } else if ((hs == "fn") && (xa_list_len(args) == 2) && al_truthy(&(xa_asm_proper_list_p(head(args))))) {
                xa_validate_fn_type_effs(xa_rev_prepend(head(args), cons(nth(1, args), rem)), effset)
            } else if al_truthy(&(xa_eff_list_targ_p(x))) {
                let _eok = xa_parse_fn_type_eff(x, effset, true);
                xa_validate_fn_type_effs(rem, effset)
            } else {
                xa_validate_fn_type_effs(xa_rev_prepend(args, rem), effset)
            }
        } else {
            let ev = xa_eff_token_name(x);
            if (stringp(ev) && (effset.is_none() || (xa_sb_has_p(ev, effset)).is_none())) {
                panic!("{}", concat("Capability error: undeclared effect variable !", ev));
            } else {
                xa_validate_fn_type_effs(rem, effset)
            }
        }
    }
}

/// Validates that a `struct`/`data`/`type` body only mentions effect variables its header declares,
/// rejecting a stray `!e` in a field, variant, or alias type with the same error a `def` signature raises.
pub fn xa_validate_tdecl_effs(rawts: Val, effparams: Val) -> Val {
    xa_validate_fn_type_effs(rawts, (if effparams.is_none() { None } else { xa_str_list_to_avl(effparams, None) }))
}

/// Records function-level effect parameters (` ?gfneff:`) and declared effect-var caps (` ?fneffdecl:`) in `stypes`.
pub fn xa_scan_record_fneff(fname: Val, fneffparams: Val, fneffdecl: Val, mod_: Val) -> Val {
    if (fneffparams.is_none() && fneffdecl.is_none()) {
        mod_
    } else {
        let tt = xa_cmod_typtbl(mod_);
        let ft = (if tt.is_none() { None } else { head(tt) });
        let st0 = (if tt.is_none() { None } else { head(tail(tt)) });
        let st1 = if fneffparams.is_none() {
            st0
        } else {
            xa_sb_put(" ?has_gen", true, xa_sb_put(concat(" ?gfneff:", fname), fneffparams, st0))
        };
        let st2 = if fneffdecl.is_none() {
            st1
        } else {
            xa_sb_put(" ?has_fneffdecl", true, xa_sb_put(concat(" ?fneffdecl:", fname), fneffdecl, st1))
        };
        xa_cmod_set_typtbl(mod_, vec![ft, st2])
    }
}

/// Records raw parameter and return type annotations under `" ?ffi_raw:<name>"` in `stypes` for exact `export-c` checking.
pub fn xa_scan_record_ffi_raw_fntype(fname: Val, rawptypes: Val, rawrtype: Val, hasret: Val, mod_: Val) -> Val {
    let tt = xa_cmod_typtbl(mod_);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let __th_1 = (if tt.is_none() { None } else { head(tail(tt)) });
    let __th_2 = xa_sb_put(
        concat(" ?ffi_raw:", fname),
        cons(rawptypes, (if al_truthy(&(hasret)) { rawrtype } else { None })),
        __th_1
    );
    let __th_3 = vec![ft, __th_2];
    xa_cmod_set_typtbl(mod_, __th_3)
}

/// Records a function's declared `values` return arity in `cflags` slot 5 while preserving slots 6..9 (`no-tc`, `pend`, `strict-tc`, `mt-opts`) and slot 11.
pub fn xa_scan_record_declared_retcnt(fname: Val, hasret: Val, rawret: Val, mod_: Val) -> Val {
    let cf = xa_cmod_cflags(mod_);
    let declared = xa_nth_safe(5, cf);
    let pend = xa_nth_safe(7, cf);
    let strict = xa_nth_safe(8, cf);
    let mt = xa_nth_safe(9, cf);
    if (hasret.is_none() && (!(al_truthy(&(xa_sb_has_p(fname, declared)))))) {
        mod_
    } else {
        let arity = (if al_truthy(&(hasret)) { xa_air_l_ret_count_from_type(rawret) } else { None });
        let updated = xa_sb_put(fname, arity, declared);
        let ncf = (if (!mt.is_none()) { vec![
            xa_nth_safe(0, cf),
            xa_nth_safe(1, cf),
            xa_nth_safe(2, cf),
            xa_nth_safe(3, cf),
            None,
            updated,
            xa_nth_safe(6, cf),
            pend,
            strict,
            mt
        ] } else { (if (!strict.is_none()) { vec![
            xa_nth_safe(0, cf),
            xa_nth_safe(1, cf),
            xa_nth_safe(2, cf),
            xa_nth_safe(3, cf),
            None,
            updated,
            xa_nth_safe(6, cf),
            pend,
            strict
        ] } else { (if (!pend.is_none()) { vec![
            xa_nth_safe(0, cf),
            xa_nth_safe(1, cf),
            xa_nth_safe(2, cf),
            xa_nth_safe(3, cf),
            None,
            updated,
            xa_nth_safe(6, cf),
            pend
        ] } else { vec![
            xa_nth_safe(0, cf),
            xa_nth_safe(1, cf),
            xa_nth_safe(2, cf),
            xa_nth_safe(3, cf),
            None,
            updated,
            xa_nth_safe(6, cf)
        ] }) }) });
        xa_cmod_set_cflags(mod_, xa_cflags_keep11(ncf, cf))
    }
}

/// Records or clears a deferred multi-value `ensures` contract spec in `cflags` slot 7 while preserving slots 8..9 (`strict-tc`, `mt-opts`) and slot 11.
pub fn xa_scan_record_pending_contract(fname: Val, spec: Val, mod_: Val) -> Val {
    let cf = xa_cmod_cflags(mod_);
    let pend = xa_nth_safe(7, cf);
    let strict = xa_nth_safe(8, cf);
    let mt = xa_nth_safe(9, cf);
    if (spec.is_none() && (pend.is_none() || (!(al_truthy(&(xa_sb_has_p(fname, pend))))))) {
        mod_
    } else {
        let updated = xa_sb_put(fname, spec, pend);
        xa_cmod_set_cflags(
            mod_,
            xa_cflags_keep11(
                (if (!mt.is_none()) { vec![
                    xa_nth_safe(0, cf),
                    xa_nth_safe(1, cf),
                    xa_nth_safe(2, cf),
                    xa_nth_safe(3, cf),
                    xa_nth_safe(4, cf),
                    xa_nth_safe(5, cf),
                    xa_nth_safe(6, cf),
                    updated,
                    strict,
                    mt
                ] } else { (if (!strict.is_none()) { vec![
                    xa_nth_safe(0, cf),
                    xa_nth_safe(1, cf),
                    xa_nth_safe(2, cf),
                    xa_nth_safe(3, cf),
                    xa_nth_safe(4, cf),
                    xa_nth_safe(5, cf),
                    xa_nth_safe(6, cf),
                    updated,
                    strict
                ] } else { vec![
                    xa_nth_safe(0, cf),
                    xa_nth_safe(1, cf),
                    xa_nth_safe(2, cf),
                    xa_nth_safe(3, cf),
                    xa_nth_safe(4, cf),
                    xa_nth_safe(5, cf),
                    xa_nth_safe(6, cf),
                    updated
                ] }) }),
                cf
            )
        )
    }
}

/// Builds AIR return-arity definition records from scanned module functions for deferred multi-value contract wrapping.
pub fn xa_contract_retcnt_defs(names: Val, funs: Val, declarations: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let name = head(names);
        let fn_ = xa_sb_get_val(name, funs);
        let body = nth(3, fn_);
        let extern_p = body.is_none();
        let params = xa_be_leaf_sp_ty_list(nth(2, fn_), None);
        let scalar_p = (xa_sb_get_val(name, declarations) == 1);
        let arity = (if (al_truthy(&(extern_p)) && (!al_truthy(&(scalar_p)))) { -1 } else { 1 });
        let item = vec![
            name,
            None,
            arity,
            0,
            body,
            None,
            None,
            None,
            (if al_truthy(&(extern_p)) { extern_p } else { scalar_p }),
            params
        ];
        xa_contract_retcnt_defs(tail(names), funs, declarations, cons(item, acc))
    }
}

/// Wrap deferred `ensures` after all ownership signatures and return counts are known.
pub fn xa_wrap_pending_contracts_loop(names: Val, pend: Val, counts: Val, declarations: Val, state: Val, funs: Val) -> Val {
    if names.is_none() {
        funs
    } else {
        let fname = head(names);
        let spec = xa_sb_get_val(fname, pend);
        if spec.is_none() {
            xa_wrap_pending_contracts_loop(tail(names), pend, counts, declarations, state, funs)
        } else {
            let frec = xa_sb_get_val(fname, funs);
            let params = nth(2, frec);
            let real_body = nth(3, frec);
            let decl = xa_sb_get_val(fname, declarations);
            let inf_rc = xa_air_l_retcnt_capacity(xa_air_l_infer_fn_retcnt(real_body, xa_be_leaf_sp_ty_list(params, None), counts));
            let retcnt = (if (decl == 1) { 1 } else { (if ((!decl.is_none()) && (decl > inf_rc)) { decl } else { inf_rc }) });
            let enss = nth(1, spec);
            let results = xa_contract_result_names((if (retcnt > 8) { 8 } else { retcnt }), 0, None);
            let copies = xa_cc_copy_binds(fname, params, nth(3, spec), enss, real_body, results, state);
            let wbody = xa_wrap_contracts_mv_uq(
                fname,
                nth(0, spec),
                enss,
                nth(2, spec),
                real_body,
                retcnt,
                copies,
                nth(4, spec)
            );
            let nfrec = vec![nth(0, frec), nth(1, frec), params, wbody];
            xa_wrap_pending_contracts_loop(tail(names), pend, counts, declarations, state, xa_sb_put(fname, nfrec, funs))
        }
    }
}

/// Wraps deferred `ensures` contracts once all module functions and return declarations are scanned, clearing slot 7 and preserving slot 8 (`strict-tc`) and slot 11.
pub fn xa_scan_finish_pending_contracts(mod_: Val) -> Val {
    let cf = xa_cmod_cflags(mod_);
    let pend = xa_nth_safe(7, cf);
    let strict = xa_nth_safe(8, cf);
    if pend.is_none() {
        mod_
    } else {
        let funs = xa_cmod_xcmfuns(mod_);
        let names = xa_cmod_xcmfunord(mod_);
        let declarations = xa_nth_safe(5, cf);
        let defs = xa_contract_retcnt_defs(names, funs, declarations, None);
        let seed = xa_air_l_fnsigs_to_retmap_defs(defs, HashMap::new());
        let counts = xa_air_l_retcnt_fp_loop(defs, seed, al_wrap((xa_list_len(defs) + 2)));
        let globs = xa_cmod_xcmglobs(mod_);
        let utbl = xa_uq_build_tbl(funs, xa_cmod_utbl(mod_), globs);
        let stypes = nth(1, xa_cmod_typtbl(mod_));
        let nfuns = xa_wrap_pending_contracts_loop(names, pend, counts, declarations, vec![funs, utbl, globs, stypes], funs);
        let v = tail(tail(tail(mod_)));
        let mod1 = xa_cmod_with_v(mod_, map_put(v, 0, nfuns));
        xa_cmod_set_cflags(
            mod1,
            xa_cflags_keep11(
                if (!strict.is_none()) {
                    vec![
                        xa_nth_safe(0, cf),
                        xa_nth_safe(1, cf),
                        xa_nth_safe(2, cf),
                        xa_nth_safe(3, cf),
                        xa_nth_safe(4, cf),
                        declarations,
                        xa_nth_safe(6, cf),
                        None,
                        strict
                    ]
                } else {
                    vec![
                        xa_nth_safe(0, cf),
                        xa_nth_safe(1, cf),
                        xa_nth_safe(2, cf),
                        xa_nth_safe(3, cf),
                        xa_nth_safe(4, cf),
                        declarations,
                        xa_nth_safe(6, cf)
                    ]
                },
                cf
            )
        )
    }
}

/// Records pre-`-O2` compiler-generated raw-i64 struct accessors and constructors/updaters in `stypes` so
/// downstream `-O2` body rewrites on user wrapper functions never drop 61-bit `i64` runtime guards.
pub fn xa_scan_record_raw_i64_fn(fname: Val, body: Val, rtype: Val, mod_: Val) -> Val {
    let isref = xa_typ_body_is_raw_i64_ref_p(body);
    let isctor = if (!al_truthy(&(isref))) {
        if al_truthy(&(xa_typ_struct_all_i64_p(rtype, mod_))) {
            xa_typ_body_is_raw_i64_ctor_p(body)
        } else {
            None
        }
    } else {
        None
    };
    let tt = xa_cmod_typtbl(mod_);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let st0 = (if tt.is_none() { None } else { head(tail(tt)) });
    let rk = concat(" ?ri64ref:", fname);
    let ck = concat(" ?ri64ctor:", fname);
    if (al_truthy(&(isref)) || al_truthy(&(isctor))) {
        let __th_1 = st0;
        let __th_2 = xa_sb_put(" ?ri64_tracked", true, __th_1);
        let __th_3 = xa_sb_put(rk, (if al_truthy(&(isref)) { true } else { None }), __th_2);
        let __th_4 = xa_sb_put(ck, (if al_truthy(&(isctor)) { true } else { None }), __th_3);
        let __th_5 = vec![ft, __th_4];
        xa_cmod_set_typtbl(mod_, __th_5)
    } else if ((!st0.is_none()) && (al_truthy(&(xa_sb_has_p(rk, st0))) || al_truthy(&(xa_sb_has_p(ck, st0))))) {
        let st1 = (if al_truthy(&(xa_sb_has_p(rk, st0))) { xa_sb_put(rk, None, st0) } else { st0 });
        let st2 = (if al_truthy(&(xa_sb_has_p(ck, st1))) { xa_sb_put(ck, None, st1) } else { st1 });
        xa_cmod_set_typtbl(mod_, vec![ft, st2])
    } else {
        mod_
    }
}

/// Register a function after validating its name, parameters, contracts, and capabilities.
pub fn xa_scan_defun(f: Val, isloc: Val, rem: Val, mod_: Val) -> Val {
    let hdr = nth(1, f);
    let isgenfn = pairp(hdr);
    let hinfo = (if al_truthy(&(isgenfn)) { xa_parse_fn_hdr(hdr, "Function error") } else { None });
    let fname = (if al_truthy(&(isgenfn)) { head(hdr).to_string() } else { hdr.to_string() });
    let _fok = if ((fname.len() == 12) && (string_downcase(fname) == "ffi-callback")) {
        panic!("{}", "Cannot define ffi-callback: it is a reserved form")
    } else {
        true
    };
    let fntparams = (if al_truthy(&(isgenfn)) { nth(2, hinfo) } else { None });
    let fneffparams = (if al_truthy(&(isgenfn)) { nth(3, hinfo) } else { None });
    let fntpset = (if fntparams.is_none() { None } else { xa_str_list_to_avl(fntparams, None) });
    let fneffset = (if fneffparams.is_none() { None } else { xa_str_list_to_avl(fneffparams, None) });
    let _sbok = if al_truthy(&(xa_cmod_sandbox_p(mod_))) {
        {
            let low = string_downcase(fname);
            if ((low.len() >= 5) &&
                ((&low[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_")) {
                panic!("{}", "Sandbox forbids redefining stdlib/internal functions");
            } else if ((low.len() >= 7) &&
                (((&low[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-std-") ||
                    ((low.len() >= 8) &&
                        ((&low[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-pvec-"))) &&
                (!((xa_sb_get(fname, xa_cmod_xcmfuns(mod_))).is_none()))) {
                panic!("{}", "Sandbox forbids redefining stdlib/internal functions");
            } else {
                true
            }
        }
    } else {
        true
    };
    let tt0 = xa_cmod_typtbl(mod_);
    let stypes = (if tt0.is_none() { None } else { head(tail(tt0)) });
    let pr = xa_parse_typed_params_tp(nth(2, f), stypes, fntpset, None, None, None, None, None);
    let pu = xa_parse_param_uniques(nth(2, f), None, None);
    let params = head(pr);
    let ptypes = nth(1, pr);
    let hastyp = nth(2, pr);
    let preqs = nth(3, pr);
    let rawptypes = nth(4, pr);
    let sig = xa_split_defun_sig(tail(tail(tail(f))));
    let retsp = if al_truthy(&(head(sig))) {
        xa_split_ret_refinement_tp(nth(1, sig), stypes, true, fntpset)
    } else {
        cons(None, None)
    };
    let rawret = head(retsp);
    let retpred = tail(retsp);
    let rtype = if al_truthy(&(head(sig))) {
        xa_norm_type_val_in(rawret, stypes, true, fntpset, true)
    } else {
        0
    };
    let _lin = xa_vlin_check_signature(params, ptypes, rtype, rawptypes, rawret);
    let _effok = if (al_truthy(&(hastyp)) ||
            al_truthy(&(head(sig))) ||
            al_truthy(&(xa_air_l_has_nonnil_p(rawptypes)))) {
        xa_validate_fn_type_effs((if al_truthy(&(head(sig))) { cons(rawret, rawptypes) } else { rawptypes }), fneffset)
    } else {
        true
    };
    let runiq = if (al_truthy(&(head(sig))) && al_truthy(&(xa_type_is_unique_p(rawret)))) {
        xa_type_unique_base(rawret)
    } else {
        None
    };
    let _bret = (if al_truthy(&(head(sig))) { xa_bor_chk_not_here(rawret) } else { true });
    let cres = (if al_truthy(&(nth(2, sig))) { xa_parse_fn_cap_spec_in(nth(3, sig), fneffset) } else { None });
    let cspec = (if cres.is_none() { None } else { nth(0, cres) });
    let fneffdecl = (if cres.is_none() { None } else { nth(1, cres) });
    let cr = xa_split_defun_contracts(nth(4, sig), None, None, None);
    let ccp = xa_cmod_contracts_p(mod_);
    let reqs = xa_ref_lower_assert_list(xa_append_fast(preqs, head(cr)), ccp, None);
    let enss = xa_ref_lower_assert_list(
        (if retpred.is_none() { nth(1, cr) } else { cons(retpred, nth(1, cr)) }),
        ccp,
        None
    );
    let decs = xa_ref_lower_assert_list(nth(2, cr), ccp, None);
    let real_body = xa_ref_lower_asserts(nth(3, cr), ccp);
    let hascon = ((!reqs.is_none()) || ((!enss.is_none()) || (!decs.is_none())));
    let decl_rc = (if al_truthy(&(head(sig))) { xa_air_l_ret_count_from_type(rawret) } else { None });
    let puniq = (if al_truthy(&(tail(pu))) { head(pu) } else { None });
    let defer_ens = if al_truthy(&(xa_cmod_contracts_p(mod_))) {
        if (!enss.is_none()) {
            (if al_truthy(&(puniq)) { puniq } else { (!(decl_rc == 1)) })
        } else {
            None
        }
    } else {
        None
    };
    let body = if (al_truthy(&(xa_cmod_contracts_p(mod_))) && al_truthy(&(hascon)) && defer_ens.is_none()) {
        xa_wrap_contracts_mv_uq(fname, reqs, enss, decs, real_body, 1, None, runiq)
    } else {
        real_body
    };
    let arity = (if (xa_rest_marker_idx(params, 0) < 0) { xa_list_len(params) } else { -1 });
    let v0 = tail(tail(tail(mod_)));
    let isnew = (xa_sb_get(fname, al_at(v0, 0))).is_none();
    let nlocs = xa_scan_defun_locflag(fname, isloc, al_at(v0, 15));
    let mod0a0 = xa_cmod_with_v(mod_, map_put(v0, 15, nlocs));
    let mod0a = if (isnew.is_none() || al_truthy(&(hastyp)) || (!(rtype == 0))) {
        xa_scan_record_fntype(fname, ptypes, rtype, hastyp, mod0a0)
    } else {
        mod0a0
    };
    let mod0r = if (al_truthy(&(isnew)) && (rtype == 0)) {
        mod0a
    } else {
        xa_scan_record_raw_i64_fn(fname, real_body, rtype, mod0a)
    };
    let mod0gt = if (al_truthy(&(isnew)) && fntparams.is_none()) {
        mod0r
    } else {
        xa_scan_record_fntparams(fname, fntparams, mod0r)
    };
    let mod0g = if (al_truthy(&(isnew)) && fneffparams.is_none() && fneffdecl.is_none()) {
        mod0gt
    } else {
        xa_scan_record_fneff(fname, fneffparams, fneffdecl, mod0gt)
    };
    let mod0gr = xa_scan_record_rest(fname, nth(2, f), mod0g);
    let mod0b = xa_scan_record_raw_fntype(fname, rawptypes, rawret, head(sig), mod0gr);
    let mod0f = if (al_truthy(&(hastyp)) || al_truthy(&(head(sig)))) {
        xa_scan_record_ffi_raw_fntype(fname, rawptypes, rawret, head(sig), mod0b)
    } else {
        mod0b
    };
    let mod0t = if (al_truthy(&(isnew)) && head(sig).is_none()) {
        mod0f
    } else {
        xa_scan_record_declared_retcnt(fname, head(sig), rawret, mod0f)
    };
    let mod0p = if (al_truthy(&(isnew)) && defer_ens.is_none()) {
        mod0t
    } else {
        xa_scan_record_pending_contract(fname, (if al_truthy(&(defer_ens)) { vec![reqs, enss, decs, puniq, runiq] } else { None }), mod0t)
    };
    let mod0 = xa_scan_record_fnmeta(fname, cons(tail(pu), head(pu)), runiq, cspec, mod0p);
    let hit = xa_sb_get(fname, xa_cmod_xcmfuns(mod0));
    if hit.is_none().is_none() {
        xa_scan_defun_update(fname, tail(hit), arity, params, body, rem, mod0)
    } else {
        let pair = xa_cmod_next_id(mod0);
        let fid = head(pair);
        let mod2 = tail(pair);
        let rec = vec![fid, arity, params, body];
        let v2 = tail(tail(tail(mod2)));
        let nfuns = xa_sb_put(fname, rec, al_at(v2, 0));
        let __th_1 = 1;
        let __th_2 = al_at(v2, __th_1);
        let __th_3 = cons(fname, __th_2);
        let __th_4 = map_put(map_put(v2, 0, nfuns), 1, __th_3);
        let __th_5 = xa_cmod_with_v(mod2, __th_4);
        xa_scan_top_raw(rem, __th_5)
    }
}

/// Updates the module's local-function visibility table (`xcmlocals`) for `defun` vs `defun-local`.
pub fn xa_scan_defun_locflag(fname: Val, isloc: Val, locs: Val) -> Val {
    if al_truthy(&(isloc)) {
        xa_sb_put(fname, true, locs)
    } else {
        xa_sb_put(fname, None, locs)
    }
}

/// Updates an already-registered function's arity, params, and body in place while preserving its assigned function id.
pub fn xa_scan_defun_update(fname: Val, oldrec: Val, arity: Val, params: Val, body: Val, rem: Val, mod_: Val) -> Val {
    let fid = head(oldrec);
    let rec = vec![fid, arity, params, body];
    let v = tail(tail(tail(mod_)));
    let __th_1 = 0;
    let __th_2 = al_at(v, __th_1);
    let __th_3 = xa_sb_put(fname, rec, __th_2);
    let __th_4 = map_put(v, 0, __th_3);
    let __th_5 = xa_cmod_with_v(mod_, __th_4);
    xa_scan_top_raw(rem, __th_5)
}

/// Rejects `defvar` during top-level scanning because Alien enforces strict purity.
pub fn xa_scan_defvar(f: Val, rem: Val, mod_: Val) -> Val {
    panic!("{}", "Pure error: Alien is strictly pure; defvar is not supported");
}

/// Inserts a list of symbols (by string name) into a lexical-binding AVL set.
pub fn xa_sym_set_add_list(syms: Val, set_2: Val) -> Val {
    if syms.is_none() {
        set_2
    } else {
        let nm = head(syms).to_string();
        xa_sym_set_add_list(tail(syms), xa_avl_put(nm, true, set_2))
    }
}

/// Extracts the ordered list of variable symbols from a `let`/`let*` binding list.
pub fn xa_let_bind_names(bnds: Val, acc: Val) -> Val {
    if bnds.is_none() {
        reverse(acc)
    } else {
        let b = head(bnds);
        xa_let_bind_names(tail(bnds), cons(head(b), acc))
    }
}

/// Pushes expressions paired with their active lexical bound-var set onto an explicit analysis stack.
pub fn xa_push_exprs_with(bnd: Val, stk: Val, xs: Val) -> Val {
    if xs.is_none() {
        stk
    } else {
        let item = cons(head(xs), bnd);
        xa_push_exprs_with(bnd, cons(item, stk), tail(xs))
    }
}

/// Pushes `let` initializer RHS expressions paired with the outer lexical scope onto an analysis stack.
pub fn xa_push_let_rhss(bnds: Val, bnd: Val, stk: Val) -> Val {
    if bnds.is_none() {
        stk
    } else {
        let b = head(bnds);
        let item = cons(nth(1, b), bnd);
        xa_push_let_rhss(tail(bnds), bnd, cons(item, stk))
    }
}

/// Pushes `let*` initializer RHSs with incrementally extended lexical scope and returns `(final-bnd . stack)`.
pub fn xa_push_letstar(bnds: Val, bnd: Val, stk: Val) -> Val {
    if bnds.is_none() {
        cons(bnd, stk)
    } else {
        let b = head(bnds);
        let item = cons(nth(1, b), bnd);
        let nbnd = xa_avl_put(head(b).to_string(), true, bnd);
        xa_push_letstar(tail(bnds), nbnd, cons(item, stk))
    }
}

/// Pushes all test and body expressions of `cond` clauses onto an analysis stack under `bnd`.
pub fn xa_push_cond_clauses(cls: Val, bnd: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let __th_1 = cls;
        let __th_2 = head(__th_1);
        let __th_3 = xa_push_exprs_with(bnd, stk, __th_2);
        xa_push_cond_clauses(tail(cls), bnd, __th_3)
    }
}

/// Explicit-stack free-variable collector returning `(free-set . ordered-free-names)` for closure capture analysis.
pub fn xa_free_vars_loop(stk: Val, outer: Val, fset: Val, forder: Val) -> Val {
    if stk.is_none() {
        cons(fset, reverse(forder))
    } else {
        let top = head(stk);
        let rem = tail(stk);
        let expr = head(top);
        let bnd = tail(top);
        if symbolp(expr) {
            xa_free_var_sym(expr.to_string(), bnd, rem, outer, fset, forder)
        } else if pairp(expr).is_none() {
            xa_free_vars_loop(rem, outer, fset, forder)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd) {
                xa_free_var_form(hd.to_string(), args, bnd, rem, outer, fset, forder)
            } else {
                let s1 = xa_push_exprs_with(bnd, rem, expr);
                xa_free_vars_loop(s1, outer, fset, forder)
            }
        }
    }
}

/// Records a symbol as free if unbound locally (ignoring unshadowed `t`/`nil` constants) and not yet collected.
pub fn xa_free_var_sym(nm: Val, bnd: Val, rem: Val, outer: Val, fset: Val, forder: Val) -> Val {
    if ((xa_sb_has_p(nm, bnd)).is_none()).is_none() {
        xa_free_vars_loop(rem, outer, fset, forder)
    } else if (((nm == "t") || (nm == "nil")) && (xa_sb_has_p(nm, outer)).is_none()) {
        xa_free_vars_loop(rem, outer, fset, forder)
    } else if ((xa_sb_has_p(nm, fset)).is_none()).is_none() {
        xa_free_vars_loop(rem, outer, fset, forder)
    } else {
        let nfset = xa_avl_put(nm, true, fset);
        xa_free_vars_loop(rem, outer, nfset, cons(nm, forder))
    }
}

/// Pushes `case` clause bodies onto the free-variable analysis stack while skipping literal keys.
pub fn xa_push_case_clauses(cls: Val, bnd: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let __th_1 = cls;
        let __th_2 = head(__th_1);
        let __th_3 = tail(__th_2);
        let __th_4 = xa_push_exprs_with(bnd, stk, __th_3);
        xa_push_case_clauses(tail(cls), bnd, __th_4)
    }
}

/// Special-form dispatcher for explicit-stack free-variable analysis across `let*`, `mv-let`, `lambda`,
/// `case`, and calls.
pub fn xa_free_var_form(hname: Val, args: Val, bnd: Val, rem: Val, outer: Val, fset: Val, forder: Val) -> Val {
    if ((hname == "quote") || (hname == "__xa_vec_lit")) {
        xa_free_vars_loop(rem, outer, fset, forder)
    } else if (hname == "let") {
        xa_free_var_let(args, bnd, rem, outer, fset, forder)
    } else if (hname == "let*") {
        xa_free_var_letstar(args, bnd, rem, outer, fset, forder)
    } else if (hname == "mv-let") {
        xa_free_var_mvlet(args, bnd, rem, outer, fset, forder)
    } else if (hname == "lambda") {
        xa_free_var_lambda(args, bnd, rem, outer, fset, forder)
    } else if (hname == "cond") {
        xa_free_vars_loop(xa_push_cond_clauses(args, bnd, rem), outer, fset, forder)
    } else if (hname == "case") {
        xa_free_var_case(args, bnd, rem, outer, fset, forder)
    } else if (hname == "__xa_setq") {
        xa_free_var_setq(args, bnd, rem, outer, fset, forder)
    } else if (hname == "__xa_uniq") {
        xa_free_vars_loop(xa_push_exprs_with(bnd, rem, (if pairp(tail(args)) { vec![nth(1, args)] } else { None })), outer, fset, forder)
    } else if ((hname == "if") ||
        (hname == "and") ||
        (hname == "or") ||
        (hname == "progn") ||
        (hname == "__xa_while") ||
        (hname == "catch-return") ||
        (hname == "return-val") ||
        (hname == "values") ||
        (hname == "with-arena")) {
        xa_free_vars_loop(xa_push_exprs_with(bnd, rem, args), outer, fset, forder)
    } else {
        let s1 = xa_push_exprs_with(bnd, rem, args);
        let hsym = string_to_symbol(hname);
        let hpair = cons(hsym, bnd);
        let s2 = cons(hpair, s1);
        xa_free_vars_loop(s2, outer, fset, forder)
    }
}

/// Free-variable step for `mv-let`: analyzes producer in outer scope and body with bound multi-value vars added.
pub fn xa_free_var_mvlet(args: Val, bnd: Val, rem: Val, outer: Val, fset: Val, forder: Val) -> Val {
    let vars = xa_pure_param_names(head(args), None);
    let prod = nth(1, args);
    let body = tail(tail(args));
    let s1 = cons(cons(prod, bnd), rem);
    let nbnd = xa_sym_set_add_list(vars, bnd);
    let s2 = xa_push_exprs_with(nbnd, s1, body);
    xa_free_vars_loop(s2, outer, fset, forder)
}

/// Free-variable step for `case`: queues scrutinee and all clause bodies under `bnd`.
pub fn xa_free_var_case(args: Val, bnd: Val, rem: Val, outer: Val, fset: Val, forder: Val) -> Val {
    let keye = head(args);
    let cls = tail(args);
    let s1 = cons(cons(keye, bnd), rem);
    let s2 = xa_push_case_clauses(cls, bnd, s1);
    xa_free_vars_loop(s2, outer, fset, forder)
}

/// Free-variable step for `let`: analyzes initializers in outer scope and body with all bound names added.
pub fn xa_free_var_let(args: Val, bnd: Val, rem: Val, outer: Val, fset: Val, forder: Val) -> Val {
    let bnds = head(args);
    let body = tail(args);
    let s1 = xa_push_let_rhss(bnds, bnd, rem);
    let bnames = xa_let_bind_names(bnds, None);
    let nbnd = xa_sym_set_add_list(bnames, bnd);
    let s2 = xa_push_exprs_with(nbnd, s1, body);
    xa_free_vars_loop(s2, outer, fset, forder)
}

/// Free-variable step for `let*`: analyzes initializers sequentially and body in the final extended scope.
pub fn xa_free_var_letstar(args: Val, bnd: Val, rem: Val, outer: Val, fset: Val, forder: Val) -> Val {
    let bnds = head(args);
    let body = tail(args);
    let res = xa_push_letstar(bnds, bnd, rem);
    let nbnd = head(res);
    let s1 = tail(res);
    let s2 = xa_push_exprs_with(nbnd, s1, body);
    xa_free_vars_loop(s2, outer, fset, forder)
}

/// Free-variable step for nested `lambda`: extends `bnd` with its parameters before queueing its body.
pub fn xa_free_var_lambda(args: Val, bnd: Val, rem: Val, outer: Val, fset: Val, forder: Val) -> Val {
    let lh = xa_parse_lambda_hdr(args);
    let ps = nth(1, lh);
    let body = nth(4, lh);
    let nbnd = xa_sym_set_add_list(ps, bnd);
    let s1 = xa_push_exprs_with(nbnd, rem, body);
    xa_free_vars_loop(s1, outer, fset, forder)
}

/// Free-variable step for `__xa_setq`: treats both target variable and RHS expression as variable references.
pub fn xa_free_var_setq(args: Val, bnd: Val, rem: Val, outer: Val, fset: Val, forder: Val) -> Val {
    let v = head(args);
    let rhs = nth(1, args);
    let s1 = cons(cons(rhs, bnd), rem);
    let s2 = cons(cons(v, bnd), s1);
    xa_free_vars_loop(s2, outer, fset, forder)
}

/// Explicit-stack scan collecting mutated (`__xa_setq`) and closure-captured variable sets within a function body.
pub fn xa_scan_mutcap_loop(stk: Val, mset: Val, cset: Val) -> Val {
    if stk.is_none() {
        cons(mset, cset)
    } else {
        let top = head(stk);
        let rem = tail(stk);
        let expr = head(top);
        let outer = tail(top);
        if pairp(expr).is_none() {
            xa_scan_mutcap_loop(rem, mset, cset)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xa_scan_mutcap_loop(xa_push_exprs_with(outer, rem, expr), mset, cset)
            } else {
                let __xar_case_k = hd;
                if __xar_case_k == sym("quote") {
                    xa_scan_mutcap_loop(rem, mset, cset)
                } else if __xar_case_k == sym("lambda") {
                    xa_scan_mc_lam(args, outer, rem, mset, cset)
                } else if __xar_case_k == sym("let") {
                    xa_scan_mc_let(args, outer, rem, mset, cset)
                } else if __xar_case_k == sym("let*") {
                    xa_scan_mc_letstar(args, outer, rem, mset, cset)
                } else if __xar_case_k == sym("mv-let") {
                    let nouter = xa_sym_set_add_list(xa_pure_param_names(head(args), None), outer);
                    let s1 = xa_push_exprs_with(nouter, rem, tail(tail(args)));
                    xa_scan_mutcap_loop(cons(cons(nth(1, args), outer), s1), mset, cset)
                } else if __xar_case_k == sym("cond") {
                    xa_scan_mc_cond(args, outer, rem, mset, cset)
                } else if __xar_case_k == sym("case") {
                    xa_scan_mc_case(args, outer, rem, mset, cset)
                } else {
                    let hname = hd.to_string();
                    if ((hname.len() > 0) && (al_at(hname, 0) == 95)) {
                        if (hname == "__xa_vec_lit") {
                            xa_scan_mutcap_loop(rem, mset, cset)
                        } else if (hname == "__xa_setq") {
                            xa_scan_mc_setq(args, outer, rem, mset, cset)
                        } else {
                            xa_scan_mutcap_loop(xa_push_exprs_with(outer, rem, args), mset, cset)
                        }
                    } else {
                        xa_scan_mutcap_loop(xa_push_exprs_with(outer, rem, args), mset, cset)
                    }
                }
            }
        }
    }
}

/// Mutated/captured scan step for `case`, queueing scrutinee and clause bodies.
pub fn xa_scan_mc_case(args: Val, outer: Val, rem: Val, mset: Val, cset: Val) -> Val {
    let s1 = cons(cons(head(args), outer), rem);
    xa_scan_mc_case_cls(tail(args), outer, s1, mset, cset)
}

/// Queues every `case` clause body onto the mutated/captured scan worklist.
pub fn xa_scan_mc_case_cls(cls: Val, outer: Val, rem: Val, mset: Val, cset: Val) -> Val {
    if cls.is_none() {
        xa_scan_mutcap_loop(rem, mset, cset)
    } else {
        let cl = head(cls);
        let s1 = xa_push_exprs_with(outer, rem, tail(cl));
        xa_scan_mc_case_cls(tail(cls), outer, s1, mset, cset)
    }
}

/// Records an `__xa_setq` target variable in the mutated-variables set and queues its RHS.
pub fn xa_scan_mc_setq(args: Val, outer: Val, rem: Val, mset: Val, cset: Val) -> Val {
    let vname = head(args).to_string();
    let nmset = xa_avl_put(vname, true, mset);
    xa_scan_mutcap_loop(cons(cons(nth(1, args), outer), rem), nmset, cset)
}

/// Records a nested `lambda`'s outer free variables in the captured set and continues scanning its body.
pub fn xa_scan_mc_lam(args: Val, outer: Val, rem: Val, mset: Val, cset: Val) -> Val {
    let lh = xa_parse_lambda_hdr(args);
    let ps = nth(1, lh);
    let body = nth(4, lh);
    let bnd = xa_sym_set_add_list(ps, None);
    let fstk = xa_push_exprs_with(bnd, None, body);
    let fres = xa_free_vars_loop(fstk, outer, None, None);
    let ncset = xa_str_list_to_avl(tail(fres), cset);
    let nouter = xa_sym_set_add_list(ps, outer);
    xa_scan_mutcap_loop(xa_push_exprs_with(nouter, rem, body), mset, ncset)
}

/// Mutated/captured scan step for `let` tracking outer lexical scope across RHSs and body.
pub fn xa_scan_mc_let(args: Val, outer: Val, rem: Val, mset: Val, cset: Val) -> Val {
    let bnds = head(args);
    let body = tail(args);
    let s1 = xa_push_let_rhss(bnds, outer, rem);
    let nouter = xa_sym_set_add_list(xa_let_bind_names(bnds, None), outer);
    xa_scan_mutcap_loop(xa_push_exprs_with(nouter, s1, body), mset, cset)
}

/// Mutated/captured scan step for `let*` extending outer scope sequentially across bindings.
pub fn xa_scan_mc_letstar(args: Val, outer: Val, rem: Val, mset: Val, cset: Val) -> Val {
    let bnds = head(args);
    let body = tail(args);
    let res = xa_push_letstar(bnds, outer, rem);
    xa_scan_mutcap_loop(xa_push_exprs_with(head(res), tail(res), body), mset, cset)
}

/// Pushes all binding RHS expressions of a well-formed `let` onto a flat analysis stack.
pub fn xa_push_mc_rhss(bnds: Val, stk: Val) -> Val {
    if bnds.is_none() {
        stk
    } else {
        let b = head(bnds);
        xa_push_mc_rhss(tail(bnds), cons(nth(1, b), stk))
    }
}

/// Malformed-tolerant helper pushing binding RHSs of `(var init)` pairs onto a flat analysis stack.
pub fn xa_push_mc_rhss_safe(bnds: Val, stk: Val) -> Val {
    if pairp(bnds).is_none() {
        stk
    } else {
        let b = head(bnds);
        let ns = (if (pairp(b) && pairp(tail(b))) { cons(nth(1, b), stk) } else { stk });
        xa_push_mc_rhss_safe(tail(bnds), ns)
    }
}

/// Queues all expressions in `cond` clauses onto the mutated/captured scan stack.
pub fn xa_scan_mc_cond(cls: Val, outer: Val, rem: Val, mset: Val, cset: Val) -> Val {
    if cls.is_none() {
        xa_scan_mutcap_loop(rem, mset, cset)
    } else {
        let cl = head(cls);
        let s1 = xa_push_exprs_with(outer, rem, cl);
        xa_scan_mc_cond(tail(cls), outer, s1, mset, cset)
    }
}

/// Computes the AVL intersection of a key list against a second AVL set (used to detect mutated captures).
pub fn xa_intersect_sets(names: Val, s2: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let nm = head(names);
        if ((xa_sb_has_p(nm, s2)).is_none()).is_none() {
            xa_intersect_sets(tail(names), s2, xa_avl_put(nm, true, acc))
        } else {
            xa_intersect_sets(tail(names), s2, acc)
        }
    }
}

/// Explicit-stack traversal collecting all keys from an AVL tree without recursion depth risk.
pub fn xa_avl_keys_stk(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let tr = head(stk);
        let rem = tail(stk);
        if tr.is_none() {
            xa_avl_keys_stk(rem, acc)
        } else {
            xa_avl_keys_stk(rem, xa_rev_prepend(map_keys(tr), acc))
        }
    }
}

/// Analyzes a function body for mutations and captures, rejecting any mutated-and-captured variable
/// (`TAG_CELL` forbidden).
pub fn xa_analyze_fn_body_with(params: Val, body: Val) -> Val {
    let outer0 = xa_sym_set_add_list(params, None);
    let res = xa_scan_mutcap_loop(xa_push_exprs_with(outer0, None, body), None, None);
    let mset = head(res);
    let cset = tail(res);
    if (mset.is_none() || cset.is_none()) {
        vec![None, cset, mset]
    } else {
        let ckeys = map_keys(cset);
        let boxed = xa_intersect_sets(ckeys, mset, None);
        if boxed.is_none() {
            vec![None, cset, mset]
        } else {
            panic!("{}", "Pure error: TAG_CELL mutable closure box is not supported");
        }
    }
}

/// Linear string membership test used by capability allowlists and stdlib shadow detection.
pub fn xa_str_in_list_p(s: String, xs: XaCompAnaStrList) -> bool {
    if xs.is_none() {
        None
    } else if (s == head(xs)) {
        true
    } else {
        xa_str_in_list_p(s, tail(xs))
    }
}

/// Maps a builtin (or `__xa_b_` alias) to its required static capability (`io`, `fs-ro`, `fs-rw`, `net`,
/// `exec`, `actors`, `jit`, `try`).
pub fn xa_op_required_cap(hname0: Val) -> Val {
    let nm = xa_bi_name(hname0);
    let n = nm.len();
    if (n < 4) {
        None
    } else {
        match al_at(nm, 0) {
            95 => {
                if ((nm == "__xa_recv_stash_take") ||
                    (nm == "__xa_recv_stash_put") ||
                    (nm == "__xa_recv_deadline") ||
                    (nm == "__xa_recv_mbox_raw")) {
                    "actors"
                } else if (nm == "__xa_ffi_cb") {
                    "ffi"
                } else {
                    None
                }
            }
            97 => {
                if (nm == "append-file") {
                    "fs-rw"
                } else {
                    None
                }
            }
            98 => {
                if (nm == "bytes-write-file") {
                    "fs-rw"
                } else {
                    None
                }
            }
            99 => {
                if (nm == "cli-args") {
                    "io"
                } else {
                    None
                }
            }
            102 => {
                if ((nm == "ffi-ptr-add") ||
                    (nm == "ffi-read-bytes") ||
                    (nm == "ffi-write-bytes") ||
                    (nm == "ffi-read-str") ||
                    (nm == "ffi-read-cstr") ||
                    (nm == "ffi-read-i64") ||
                    (nm == "ffi-read-i64-fx") ||
                    (nm == "ffi-write-i64") ||
                    (nm == "ffi-read-i32") ||
                    (nm == "ffi-read-u32") ||
                    (nm == "ffi-write-i32") ||
                    (nm == "ffi-read-f64") ||
                    (nm == "ffi-write-f64") ||
                    (nm == "ffi-read-f32") ||
                    (nm == "ffi-write-f32") ||
                    (nm == "ffi-read-u32-be") ||
                    (nm == "ffi-write-u32-be") ||
                    (nm == "ffi-read-u64-be") ||
                    (nm == "ffi-write-u64-be") ||
                    (nm == "ffi-alloc-buf") ||
                    (nm == "ffi-free-buf") ||
                    (nm == "ffi-read-u8") ||
                    (nm == "ffi-state-get") ||
                    (nm == "ffi-state-set") ||
                    (nm == "ffi-handle-new") ||
                    (nm == "ffi-handle-get") ||
                    (nm == "ffi-handle-set") ||
                    (nm == "ffi-handle-take") ||
                    (nm == "ffi-handle-put") ||
                    (nm == "ffi-handle-poison") ||
                    (nm == "ffi-handle-free") ||
                    (nm == "ffi-handle-valid-p") ||
                    (nm == "ffi-ext-bytes-wrap") ||
                    (nm == "ffi-secret-alloc") ||
                    (nm == "ffi-zeroize!") ||
                    (nm == "ffi-write-u8") ||
                    (nm == "ffi-memcpy") ||
                    (nm == "ffi-copy-at") ||
                    (nm == "ffi-memset") ||
                    (nm == "ffi-find-json-special") ||
                    (nm == "ffi-skip-json-ws") ||
                    (nm == "ffi-span-eq") ||
                    (nm == "ffi-memeq") ||
                    (nm == "ffi-scan-copy-json-str") ||
                    (nm == "ffi-parse-i64-to") ||
                    (nm == "ffi-parse-f64-to") ||
                    (nm == "ffi-read-leb128-to") ||
                    (nm == "ffi-read-zigzag-to") ||
                    (nm == "ffi-read-zigzag-array") ||
                    (nm == "ffi-write-leb128") ||
                    (nm == "ffi-write-zigzag") ||
                    (nm == "ffi-write-zigzag-from") ||
                    (nm == "ffi-write-zigzag-array") ||
                    (nm == "ffi-write-i64-dec") ||
                    (nm == "ffi-read-f64-vec") ||
                    (nm == "ffi-read-f64-vec-into!") ||
                    (nm == "ffi-write-f64-vec") ||
                    (nm == "ffi-read-i64-vec") ||
                    (nm == "ffi-write-i64-vec") ||
                    (nm == "ffi-f64-dot-ptr") ||
                    (nm == "ffi-f64-dot-norm-ptr")) {
                    "ffi"
                } else if ((nm == "fd-pread") ||
                    (nm == "fd-pread-u8") ||
                    (nm == "fd-size") ||
                    (nm == "fd-mmap-ro") ||
                    (nm == "fd-munmap") ||
                    (nm == "fd-mmap-len") ||
                    (nm == "fd-mmap-read-u8") ||
                    (nm == "fd-mmap-read-i64") ||
                    (nm == "fd-mmap-read-i64-vec") ||
                    (nm == "fd-mmap-read-f64-vec") ||
                    (nm == "fd-mmap-read-i32-vec") ||
                    (nm == "fd-mmap-read-f32-vec")) {
                    "fs-ro"
                } else if ((nm == "fd-open") ||
                    (nm == "fd-close") ||
                    (nm == "fd-pwrite") ||
                    (nm == "fd-write-append") ||
                    (nm == "fd-pwrite-u8") ||
                    (nm == "fd-pwrite-u8-slice") ||
                    (nm == "fd-fdatasync") ||
                    (nm == "fd-ftruncate") ||
                    (nm == "fd-fallocate") ||
                    (nm == "fd-fallocate-keep-size") ||
                    (nm == "fd-fsync-dir") ||
                    (nm == "fd-flock")) {
                    "fs-rw"
                } else {
                    None
                }
            }
            109 => {
                if (nm == "mmap-file") {
                    "fs-ro"
                } else if (nm == "make-pid") {
                    "net"
                } else if (nm == "monitor") {
                    "actors"
                } else {
                    None
                }
            }
            110 => {
                if ((nm == "node-listen") || (nm == "node-connect")) {
                    "net"
                } else {
                    None
                }
            }
            112 => {
                if ((nm == "print") || (nm == "print-err")) {
                    "io"
                } else if (nm == "pmap") {
                    "actors"
                } else if ((nm == "proc-spawn") ||
                    (nm == "proc-write") ||
                    (nm == "proc-read-line") ||
                    (nm == "proc-wait")) {
                    "exec"
                } else {
                    None
                }
            }
            114 => {
                if (nm == "read-line") {
                    "io"
                } else if (nm == "read-file") {
                    "fs-ro"
                } else if ((nm == "recv") || (nm == "recv-timeout")) {
                    "actors"
                } else {
                    None
                }
            }
            115 => {
                if ((nm == "sys-argv") || (nm == "sys-time-ns") || (nm == "sys-wall-seconds")) {
                    "io"
                } else if (nm == "sys-fd-read-bytes") {
                    "io+fs-ro"
                } else if (nm == "sys-fd-write-bytes") {
                    "io+fs-rw"
                } else if ((nm == "sys-fd-read-ptr") || (nm == "sys-fd-read-exact-ptr") || (nm == "sys-fd-write-ptr")) {
                    "io+ffi"
                } else if ((nm == "sys-stat") ||
                    (nm == "sys-readdir") ||
                    (nm == "sys-lstat") ||
                    (nm == "sys-readlink") ||
                    (nm == "sys-getcwd") ||
                    (nm == "sys-random-bytes") ||
                    (nm == "secret-slot-random")) {
                    "fs-ro"
                } else if (nm == "secret-slot-from-ffi") {
                    "ffi"
                } else if ((nm == "sys-mkdir") || (nm == "sys-rename") || (nm == "sys-unlink")) {
                    "fs-rw"
                } else if (nm == "sys-exec") {
                    "exec"
                } else if ((nm == "spawn") || (nm == "self") || (nm == "send")) {
                    "actors"
                } else if ((nm == "shm-ring-attach") || (nm == "shm-ring-call") || (nm == "shm-ring-close")) {
                    "net"
                } else {
                    None
                }
            }
            117 => {
                if ((nm == "unix-listen") ||
                    (nm == "unix-accept") ||
                    (nm == "unix-connect") ||
                    (nm == "unix-read-line") ||
                    (nm == "unix-read-line-bounded") ||
                    (nm == "unix-write") ||
                    (nm == "unix-write-bounded") ||
                    (nm == "unix-close")) {
                    "net"
                } else if ((nm == "uring-probe") ||
                    (nm == "uring-batch-pread-u8") ||
                    (nm == "uring-open") ||
                    (nm == "uring-close") ||
                    (nm == "uring-ring-pread-u8")) {
                    "fs-ro"
                } else if ((nm == "uring-batch-pwrite-sync") || (nm == "uring-ring-pwrite-sync")) {
                    "fs-rw"
                } else {
                    None
                }
            }
            119 => {
                if (nm == "write-file") {
                    "fs-rw"
                } else if (nm == "write-stdout") {
                    "io"
                } else {
                    None
                }
            }
            120 => {
                if (nm == "xa-try") {
                    "try"
                } else if (nm == "xa-write-elf-raw") {
                    "fs-rw"
                } else if ((nm == "xa-jit-call") ||
                    (nm == "xa-jit-sandbox") ||
                    (nm == "xa-jit-sandbox-stats") ||
                    (nm == "xa-jit-sandbox-isolated")) {
                    "jit"
                } else {
                    None
                }
            }
            _ => {
                None
            }
        }
    }
}

/// Literal stdio fd test for a raw-fd byte builtin call: the first argument is the fixnum 0, 1 or 2.
pub fn xa_op_stdio_fd_lit_p(args: Val) -> Val {
    if pairp(args) {
        {
            let a = head(args);
            (numberp(a) && ((!f64p(a)) && ((a == 0) || ((a == 1) || (a == 2)))))
        }
    } else {
        None
    }
}

/// Whether `(nm . args)` is a `sys-fd-read-bytes` / `sys-fd-write-bytes` call on a literal stdin, stdout or stderr fd.
pub fn xa_op_stdio_fd_call_p(nm: Val, args: Val) -> Val {
    if ((nm == "sys-fd-read-bytes") || (nm == "sys-fd-write-bytes")) {
        xa_op_stdio_fd_lit_p(args)
    } else {
        None
    }
}

/// Call-site capability of builtin `hname0` on `args`: a raw-fd byte call on a literal stdio fd needs only `io`; any other
/// call or first-class reference keeps `xa-op-required-cap` (`io+fs-ro` / `io+fs-rw` contain `io`, so -O2 only weakens it).
pub fn xa_op_call_required_cap(hname0: Val, args: Val) -> Val {
    if al_truthy(&(xa_op_stdio_fd_call_p(xa_bi_name(hname0), args))) {
        "io"
    } else {
        xa_op_required_cap(hname0)
    }
}

/// A sandbox can never be granted "jit" or "ffi" (both escape sandbox containment), nor an unknown or internal composite
/// token (`io+ffi`): only the single capability names the Tier-1 runtime parser (rt_sb_parse_cap_tok) grants survive.
pub fn xa_caps_drop_jit(xs: XaCompAnaStrList, acc: XaCompAnaStrList) -> XaCompAnaStrList {
    if xs.is_none() {
        reverse(acc)
    } else if ((head(xs) == "jit") || (head(xs) == "ffi") || (!al_truthy(&(xa_cap_name_valid_p(head(xs)))))) {
        xa_caps_drop_jit(tail(xs), acc)
    } else {
        xa_caps_drop_jit(tail(xs), cons(head(xs), acc))
    }
}

/// Checks whether a required capability is granted by an allowlist, including hierarchy rules (`fs` implies
/// `fs-ro`/`fs-rw`). A composite requirement (`io+ffi`, `io+fs-ro`, `io+fs-rw`) is always split into its parts first, so a
/// literal composite token in a caller-supplied allowlist (an `xa-jit-sandbox` caps string) never grants it.
pub fn xa_cap_allowed_p(reqcap: String, allowed_list: XaCompAnaStrList) -> bool {
    if (reqcap == "io+ffi") {
        if al_truthy(&(xa_str_in_list_p("io", allowed_list))) {
            xa_str_in_list_p("ffi", allowed_list)
        } else {
            None
        }
    } else if (reqcap == "io+fs-ro") {
        if al_truthy(&(xa_str_in_list_p("io", allowed_list))) {
            al_or(
                xa_str_in_list_p("fs-ro", allowed_list),
                || al_or(xa_str_in_list_p("fs", allowed_list), || xa_str_in_list_p("fs-rw", allowed_list))
            )
        } else {
            None
        }
    } else if (reqcap == "io+fs-rw") {
        if al_truthy(&(xa_str_in_list_p("io", allowed_list))) {
            al_or(xa_str_in_list_p("fs-rw", allowed_list), || xa_str_in_list_p("fs", allowed_list))
        } else {
            None
        }
    } else if al_truthy(&(xa_str_in_list_p(reqcap, allowed_list))) {
        true
    } else if (reqcap == "fs-ro") {
        al_or(xa_str_in_list_p("fs", allowed_list), || xa_str_in_list_p("fs-rw", allowed_list))
    } else if (reqcap == "fs-rw") {
        xa_str_in_list_p("fs", allowed_list)
    } else {
        if (reqcap == "fs") {
            if al_truthy(&(xa_str_in_list_p("fs-ro", allowed_list))) {
                xa_str_in_list_p("fs-rw", allowed_list)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Tail-recursive splitter breaking a comma-delimited `--caps` string into non-empty capability tokens.
pub fn xa_split_comma_loop(s: String, n: i64, start: i64, i: i64, acc: XaCompAnaStrList) -> XaCompAnaStrList {
    if (i >= n) {
        let part = (&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if (part.len() > 0) {
            reverse(cons(part, acc))
        } else {
            reverse(acc)
        }
    } else if (al_at(s, i) == 44) {
        let part = (&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let nacc = (if (part.len() > 0) { cons(part, acc) } else { acc });
        xa_split_comma_loop(s, n, (i + 1), (i + 1), nacc)
    } else {
        xa_split_comma_loop(s, n, start, (i + 1), acc)
    }
}

/// Splits a comma-separated capability specification string into a list of capability names.
pub fn xa_split_comma(s: String) -> XaCompAnaStrList {
    xa_split_comma_loop(s, s.len(), 0, 0, None)
}

/// Converts a list of capability symbols or strings into plain strings.
pub fn xa_caps_to_strs(xs: Val, acc: XaCompAnaStrList) -> XaCompAnaStrList {
    if xs.is_none() {
        reverse(acc)
    } else {
        let x = head(xs);
        let s = (if stringp(x) { x } else { x.to_string() });
        xa_caps_to_strs(tail(xs), cons(s, acc))
    }
}

/// Parses a `--caps` flag (`all`/`*` -> nil unchecked, `none`/`""` -> `(t)`, or allowlist `(t . caps)`).
pub fn xa_parse_caps_spec(caps: Val) -> Val {
    if caps.is_none() {
        cons(true, None)
    } else if (stringp(caps) || symbolp(caps)) {
        let s = (if stringp(caps) { caps } else { caps.to_string() });
        if ((s == "all") || (s == "*")) {
            None
        } else if ((s == "") || (s == "none")) {
            cons(true, None)
        } else {
            cons(true, xa_split_comma(s))
        }
    } else if pairp(caps) {
        let lst = xa_caps_to_strs(caps, None);
        if (pairp(lst) && tail(lst).is_none()) {
            let s0 = head(lst);
            if ((s0 == "all") || (s0 == "*")) {
                None
            } else if ((s0 == "") || (s0 == "none")) {
                cons(true, None)
            } else {
                cons(true, lst)
            }
        } else {
            cons(true, lst)
        }
    } else {
        cons(true, None)
    }
}

/// "all" / "*" parse to nil (= no static checks); for a sandbox they become an explicit allow-list that
/// still omits "jit", so the static check rejects xa-jit-call / xa-jit-sandbox(-stats) under every caps value.
/// The defmacro expander's `xa-macro-scratch-caps` also grants nothing but tags the spec (car `'xa-macro-scratch`).
pub fn xa_sandbox_caps_spec(caps: Val) -> Val {
    if al_truthy(&(xa_macro_scratch_caps_p(caps))) {
        vec![sym("xa-macro-scratch")]
    } else {
        let cspec = xa_parse_caps_spec(caps);
        if cspec.is_none() {
            cons(true, vec!["io", "fs-ro", "fs", "net", "exec", "actors", "try"])
        } else {
            cons(true, xa_caps_drop_jit(tail(cspec), None))
        }
    }
}

/// Unforgeable compiler-private sentinel closure for defmacro scratch sandbox compiles (never exported).
// local
fn xa_macro_scratch_sentinel() -> Val {
    None
}

/// Returns the unforgeable compiler-private sentinel closure for defmacro scratch sandboxes: the runtime treats
/// non-string/non-list caps as "none" (zero capabilities), and untrusted callers cannot forge `eq` identity with it.
pub fn xa_macro_scratch_caps() -> Val {
    xa_macro_scratch_sentinel
}

/// Recognizes `xa-macro-scratch-caps` by exact static closure pointer identity (`eq`).
pub fn xa_macro_scratch_caps_p(caps: Val) -> Val {
    al_eq(caps, xa_macro_scratch_sentinel)
}

/// Extracts bound variable symbols from `let` bindings for lexical shadowing during static capability checking.
pub fn xa_cap_let_names(bnds: Val, acc: Val) -> Val {
    if bnds.is_none() {
        reverse(acc)
    } else {
        xa_cap_let_names(tail(bnds), cons(xa_mac_bnd_var(head(bnds)), acc))
    }
}

/// Queues `let*` initializer RHSs with incrementally shadowed lexical scope for static capability checking.
pub fn xa_cap_push_letstar(bnds: Val, bnd: Val, stk: Val) -> Val {
    if bnds.is_none() {
        cons(bnd, stk)
    } else {
        let b = head(bnds);
        let item = cons(nth(1, b), bnd);
        let nbnd = xa_avl_put(xa_mac_bnd_var(b).to_string(), true, bnd);
        xa_cap_push_letstar(tail(bnds), nbnd, cons(item, stk))
    }
}

/// True when symbol `nm` is shadowed by a lexical binding, module function, or `extern-c` declaration.
/// Internal builtin aliases (`__xa_b_*`) are never shadowed and always check their underlying builtin capability.
// local
fn xa_cap_shadowed_p(nm: Val, bnd: Val, exts: Val, funs: Val) -> Val {
    (
        (!al_truthy(&(xa_bi_alias_p(nm)))) &&
        (
            (!((xa_sb_has_p(nm, bnd)).is_none())) ||
            ((!((xa_sb_has_p(nm, funs)).is_none())) || (!((xa_extern_c_p(nm, exts)).is_none())))
        )
    )
}

/// Static `--caps` checker step for `let`: checks RHSs in outer scope and body with bound names shadowing builtins.
pub fn xa_cap_check_let(args: Val, bnd: Val, rem: Val, allowed: Val, exts: Val, funs: Val, fnname: Val) -> Val {
    if pairp(args).is_none() {
        xa_cap_check_loop(rem, allowed, exts, funs, fnname)
    } else {
        let bnds = head(args);
        let body = tail(args);
        let s1 = xa_push_let_rhss(bnds, bnd, rem);
        let bnames = xa_cap_let_names(bnds, None);
        let nbnd = xa_sym_set_add_list(bnames, bnd);
        let s2 = xa_push_exprs_with(nbnd, s1, body);
        xa_cap_check_loop(s2, allowed, exts, funs, fnname)
    }
}

/// Static `--caps` checker step for `let*` propagating lexical shadowing across sequential bindings.
pub fn xa_cap_check_letstar(args: Val, bnd: Val, rem: Val, allowed: Val, exts: Val, funs: Val, fnname: Val) -> Val {
    if pairp(args).is_none() {
        xa_cap_check_loop(rem, allowed, exts, funs, fnname)
    } else {
        let bnds = head(args);
        let body = tail(args);
        let res = xa_cap_push_letstar(bnds, bnd, rem);
        let nbnd = head(res);
        let s1 = tail(res);
        let s2 = xa_push_exprs_with(nbnd, s1, body);
        xa_cap_check_loop(s2, allowed, exts, funs, fnname)
    }
}

/// Static `--caps` checker step for `mv-let`, shadowing bound variables inside the body.
pub fn xa_cap_check_mvlet(args: Val, bnd: Val, rem: Val, allowed: Val, exts: Val, funs: Val, fnname: Val) -> Val {
    if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
        xa_cap_check_loop(rem, allowed, exts, funs, fnname)
    } else {
        let vars = xa_pure_param_names(head(args), None);
        let prod = nth(1, args);
        let body = tail(tail(args));
        let s1 = cons(cons(prod, bnd), rem);
        let nbnd = xa_sym_set_add_list(vars, bnd);
        let s2 = xa_push_exprs_with(nbnd, s1, body);
        xa_cap_check_loop(s2, allowed, exts, funs, fnname)
    }
}

/// Static `--caps` checker step for `lambda`, shadowing parameter names inside the body.
pub fn xa_cap_check_lambda(args: Val, bnd: Val, rem: Val, allowed: Val, exts: Val, funs: Val, fnname: Val) -> Val {
    if pairp(args).is_none() {
        xa_cap_check_loop(rem, allowed, exts, funs, fnname)
    } else {
        let lh = xa_parse_lambda_hdr(args);
        let ps = nth(1, lh);
        let body = nth(4, lh);
        let nbnd = xa_sym_set_add_list(ps, bnd);
        let s1 = xa_push_exprs_with(nbnd, rem, body);
        xa_cap_check_loop(s1, allowed, exts, funs, fnname)
    }
}

/// Per-special-form dispatcher for static `--caps` verification; checks call heads as value/op references.
pub fn xa_cap_check_form(hd: Val, hname: Val, args: Val, bnd: Val, rem: Val, allowed: Val, exts: Val, funs: Val, fnname: Val) -> Val {
    if ((hname == "quote") || (hname == "__xa_vec_lit")) {
        xa_cap_check_loop(rem, allowed, exts, funs, fnname)
    } else if (hname == "let") {
        xa_cap_check_let(args, bnd, rem, allowed, exts, funs, fnname)
    } else if (hname == "let*") {
        xa_cap_check_letstar(args, bnd, rem, allowed, exts, funs, fnname)
    } else if (hname == "mv-let") {
        xa_cap_check_mvlet(args, bnd, rem, allowed, exts, funs, fnname)
    } else if (hname == "lambda") {
        xa_cap_check_lambda(args, bnd, rem, allowed, exts, funs, fnname)
    } else if (hname == "cond") {
        xa_cap_check_loop(xa_push_cond_clauses(args, bnd, rem), allowed, exts, funs, fnname)
    } else if (hname == "case") {
        if pairp(args).is_none() {
            xa_cap_check_loop(rem, allowed, exts, funs, fnname)
        } else {
            let s1 = cons(cons(head(args), bnd), rem);
            xa_cap_check_loop(xa_push_case_clauses(tail(args), bnd, s1), allowed, exts, funs, fnname)
        }
    } else if (hname == "__xa_setq") {
        if pairp(tail(args)) {
            xa_cap_check_loop(cons(cons(nth(1, args), bnd), rem), allowed, exts, funs, fnname)
        } else {
            xa_cap_check_loop(rem, allowed, exts, funs, fnname)
        }
    } else if (hname == "__xa_uniq") {
        xa_cap_check_loop(xa_push_exprs_with(bnd, rem, (if pairp(tail(args)) { vec![nth(1, args)] } else { None })), allowed, exts, funs, fnname)
    } else if ((hname == "if") ||
        (hname == "and") ||
        (hname == "or") ||
        (hname == "progn") ||
        (hname == "__xa_while") ||
        (hname == "catch-return") ||
        (hname == "return-val") ||
        (hname == "values") ||
        (hname == "with-arena")) {
        xa_cap_check_loop(xa_push_exprs_with(bnd, rem, args), allowed, exts, funs, fnname)
    } else if (al_truthy(&(xa_op_stdio_fd_call_p(xa_bi_name(hname), args))) &&
        (!(al_truthy(&(xa_cap_shadowed_p(hname, bnd, exts, funs)))))) {
        if al_truthy(&(xa_cap_allowed_p("io", allowed))) {
            xa_cap_check_loop(xa_push_exprs_with(bnd, rem, args), allowed, exts, funs, fnname)
        } else {
            panic!("{}", concat("Capability error in ", concat(fnname, concat(": ", concat(hname, " requires capability io")))));
        }
    } else {
        let s1 = xa_push_exprs_with(bnd, rem, args);
        xa_cap_check_loop(cons(cons(hd, bnd), s1), allowed, exts, funs, fnname)
    }
}

/// Explicit-stack static `--caps` verifier rejecting any unshadowed reference to a builtin lacking its capability.
/// A name bound by a lexical binding (`bnd`), a module function (`funs`), or an `(extern-c ...)` of this module (`exts`)
/// shadows the builtin of the same name (except `__xa_b_*` aliases): `xa-check-caps-mod` already gates `extern-c` on `ffi`.
pub fn xa_cap_check_loop(stk: Val, allowed: Val, exts: Val, funs: Val, fnname: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let top = head(stk);
        let rem = tail(stk);
        let expr = head(top);
        let bnd = tail(top);
        if symbolp(expr) {
            let nm = expr.to_string();
            if (!(al_truthy(&(xa_cap_shadowed_p(nm, bnd, exts, funs))))) {
                let rc = xa_op_required_cap(nm);
                if ((!rc.is_none()) && (xa_cap_allowed_p(rc, allowed)).is_none()) {
                    panic!("{}", concat("Capability error in ", concat(fnname, concat(": ", concat(nm, concat(" requires capability ", rc))))));
                } else {
                    xa_cap_check_loop(rem, allowed, exts, funs, fnname)
                }
            } else {
                xa_cap_check_loop(rem, allowed, exts, funs, fnname)
            }
        } else if pairp(expr).is_none() {
            xa_cap_check_loop(rem, allowed, exts, funs, fnname)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd) {
                xa_cap_check_form(hd, hd.to_string(), args, bnd, rem, allowed, exts, funs, fnname)
            } else {
                xa_cap_check_loop(xa_push_exprs_with(bnd, rem, expr), allowed, exts, funs, fnname)
            }
        }
    }
}

/// Runs static `--caps` verification across every compiled function body in the module.
pub fn xa_cap_check_funs(names: Val, funs: Val, allowed: Val, exts: Val) -> Val {
    if names.is_none() {
        true
    } else {
        let fname = head(names);
        let hit = xa_sb_get(fname, funs);
        if hit.is_none() {
            xa_cap_check_funs(tail(names), funs, allowed, exts)
        } else {
            let frec = tail(hit);
            let params = nth(2, frec);
            let body = nth(3, frec);
            let bnd0 = xa_sym_set_add_list(params, None);
            let stk0 = xa_push_exprs_with(bnd0, None, body);
            let ok = xa_cap_check_loop(stk0, allowed, exts, funs, fname);
            if al_truthy(&(ok)) {
                xa_cap_check_funs(tail(names), funs, allowed, exts)
            } else {
                None
            }
        }
    }
}

/// Compute an allowlist of all non-denied capabilities from a target `deny-mask` (10-bit mask 0..1023).
pub fn xa_caps_from_deny_mask(deny_mask: Val) -> Val {
    xa_mask_to_caps((1023 & (1023 ^ deny_mask)))
}

/// Return the target-level capability deny mask enforced on mod. Static zero-libc ELF builds allow PAL-backed
/// `!ffi` raw-buffer/FD builtins (while `extern-c` / `export-c` remain strictly gated on `--out-obj` / `--lib`).
pub fn xa_caps_eff_deny_mask(mod_: Val) -> Val {
    xa_tgt_caps_deny(xa_cmod_target_desc(mod_))
}

/// Module-level static `--caps`, target-denied capability, and FFI validation gate. Target denial walks every function
/// body and the top-level forms for builtin references the target denies: declared capabilities alone are not enough,
/// since a denied builtin passed as a value to a callee that never invokes it (an effect-polymorphic `!e` or typed
/// `!ffi` callback parameter) adds no capability to the caller yet still links its runtime closure.
pub fn xa_check_caps_mod(mod_: Val) -> Val {
    let _fok = xa_ffi_validate_mod(mod_);
    let eff_deny = xa_caps_eff_deny_mask(mod_);
    let tt0 = xa_cmod_typtbl(mod_);
    let exts = (if tt0.is_none() { None } else { head(tail(tt0)) });
    let _tok = if (eff_deny == 0) {
        true
    } else {
        {
            let tallow = xa_caps_from_deny_mask(eff_deny);
            let _t1 = xa_cap_check_funs(xa_cmod_xcmfunord(mod_), xa_cmod_xcmfuns(mod_), tallow, exts);
            let _t2 = xa_cap_check_loop(xa_push_exprs_with(None, None, xa_cmod_xcmtops(mod_)), tallow, exts, xa_cmod_xcmfuns(mod_), "<top-level>");
            true
        }
    };
    let cspec = xa_cmod_caps(mod_);
    if cspec.is_none() {
        mod_
    } else {
        let allowed = tail(cspec);
        let tfn = xa_cmod_trace_fn(mod_);
        let ffi = xa_cmod_ffi(mod_);
        let has_exts = (pairp(ffi) && (!head(ffi).is_none()));
        if ((!tfn.is_none()) && (xa_cap_allowed_p("io", allowed)).is_none()) {
            panic!("{}", "Capability error: --trace requires capability io");
        } else if (al_truthy(&(has_exts)) && (xa_cap_allowed_p("ffi", allowed)).is_none()) {
            panic!("{}", "Capability error: extern-c requires capability ffi");
        } else {
            let ok1 = xa_cap_check_funs(xa_cmod_xcmfunord(mod_), xa_cmod_xcmfuns(mod_), allowed, exts);
            let ok2 = xa_cap_check_loop(xa_push_exprs_with(None, None, xa_cmod_xcmtops(mod_)), allowed, exts, xa_cmod_xcmfuns(mod_), "<top-level>");
            if (al_truthy(&(ok1)) && al_truthy(&(ok2))) {
                mod_
            } else {
                mod_
            }
        }
    }
}

/// Pushes all test and body forms of `cond` clauses onto a flat analysis stack.
pub fn xa_leaf_cond_push(cls: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        xa_leaf_cond_push(tail(cls), xa_rev_prepend(cl, stk))
    }
}

/// Detects quoted pairs/vectors/maps whose static construction disqualifies a function from simple AST inlining.
pub fn xa_inline_compound_quote_p(args: Val) -> Val {
    (pairp(args) && (pairp(head(args)) || (vecp(head(args)) || mapp(head(args)))))
}

/// Pushes `case` clause bodies onto the reachability/reference scan stack while skipping datum keys.
pub fn xa_ref_scan_push_case(cls: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        xa_ref_scan_push_case(tail(cls), xa_rev_prepend(tail(cl), stk))
    }
}

/// Explicit-stack reachability scanner finding all defined functions referenced by an expression or function body.
pub fn xa_ref_scan_loop(stk: Val, funs: Val, vis: Val, work: Val) -> Val {
    if stk.is_none() {
        cons(vis, work)
    } else {
        let expr = head(stk);
        let rem = tail(stk);
        if symbolp(expr) {
            xa_ref_scan_sym(expr.to_string(), rem, funs, vis, work)
        } else if pairp(expr).is_none() {
            xa_ref_scan_loop(rem, funs, vis, work)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xa_ref_scan_loop(xa_rev_prepend(expr, rem), funs, vis, work)
            } else {
                let hname = hd.to_string();
                if ((hname == "quote") || (hname == "__xa_vec_lit")) {
                    xa_ref_scan_loop(rem, funs, vis, work)
                } else if ((hname == "__xa_ffi_cb") && pairp(args) && stringp(head(args))) {
                    xa_ref_scan_sym(head(args), rem, funs, vis, work)
                } else if (hname == "__xa_uniq") {
                    xa_ref_scan_loop((if pairp(tail(args)) { cons(nth(1, args), rem) } else { rem }), funs, vis, work)
                } else if (hname == "case") {
                    xa_ref_scan_loop(cons(head(args), xa_ref_scan_push_case(tail(args), rem)), funs, vis, work)
                } else if ((hname == "let") || (hname == "let*")) {
                    xa_ref_scan_let(args, rem, funs, vis, work)
                } else if (hname == "mv-let") {
                    xa_ref_scan_loop(xa_rev_prepend(tail(args), rem), funs, vis, work)
                } else if (hname == "lambda") {
                    xa_ref_scan_loop(xa_rev_prepend(nth(4, xa_parse_lambda_hdr(args)), rem), funs, vis, work)
                } else if (hname == "cond") {
                    xa_ref_scan_loop(xa_leaf_cond_push(args, rem), funs, vis, work)
                } else {
                    let s1 = xa_rev_prepend(args, rem);
                    xa_ref_scan_sym(hname, s1, funs, vis, work)
                }
            }
        }
    }
}

/// Queues `let`/`let*` RHSs and body forms during tree-shaking reference scanning.
pub fn xa_ref_scan_let(args: Val, rem: Val, funs: Val, vis: Val, work: Val) -> Val {
    let bnds = head(args);
    let body = tail(args);
    let s1 = xa_push_mc_rhss(bnds, rem);
    xa_ref_scan_loop(xa_rev_prepend(body, s1), funs, vis, work)
}

/// Marks a referenced defined function visited and enqueues it onto the tree-shaking BFS worklist.
pub fn xa_ref_scan_sym(nm: Val, rem: Val, funs: Val, vis: Val, work: Val) -> Val {
    if (xa_sb_has_p(nm, funs)).is_none() {
        xa_ref_scan_loop(rem, funs, vis, work)
    } else if al_truthy(&(xa_sb_has_p(nm, vis))) {
        xa_ref_scan_loop(rem, funs, vis, work)
    } else {
        let nvis = xa_sb_put(nm, true, vis);
        xa_ref_scan_loop(rem, funs, nvis, cons(nm, work))
    }
}

/// BFS reachability closure over the module call graph for dead-function elimination (tree shaking).
pub fn xa_shake_bfs_loop(work: Val, funs: Val, vis: Val) -> Val {
    if work.is_none() {
        vis
    } else {
        let fname = head(work);
        let rem = tail(work);
        let frec = xa_sb_get_val(fname, funs);
        if frec.is_none() {
            xa_shake_bfs_loop(rem, funs, vis)
        } else {
            let body = nth(3, frec);
            let res = xa_ref_scan_loop(body, funs, vis, rem);
            xa_shake_bfs_loop(tail(res), funs, head(res))
        }
    }
}

/// Seeds the tree-shaking visited set and BFS queue with root function names present in `funs`.
pub fn xa_shake_seed_names(names: Val, funs: Val, vis: Val, work: Val) -> Val {
    if names.is_none() {
        cons(vis, work)
    } else {
        let nm = head(names);
        if (xa_sb_has_p(nm, funs)).is_none() {
            xa_shake_seed_names(tail(names), funs, vis, work)
        } else if al_truthy(&(xa_sb_has_p(nm, vis))) {
            xa_shake_seed_names(tail(names), funs, vis, work)
        } else {
            let nvis = xa_sb_put(nm, true, vis);
            xa_shake_seed_names(tail(names), funs, nvis, cons(nm, work))
        }
    }
}

/// Collects all non-`defun-local` functions as default roots when no explicit `(export ...)` list is given.
pub fn xa_shake_collect_pub(names: Val, locs: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let nm = head(names);
        let hit = xa_sb_get(nm, locs);
        if (hit.is_none().is_none() && al_truthy(&(tail(hit)))) {
            xa_shake_collect_pub(tail(names), locs, acc)
        } else {
            xa_shake_collect_pub(tail(names), locs, cons(nm, acc))
        }
    }
}

/// Filters `xcmfunord` down to reachable functions while preserving original deterministic emission order.
pub fn xa_shake_filter_ord(names: Val, vis: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let nm = head(names);
        if al_truthy(&(xa_sb_has_p(nm, vis))) {
            xa_shake_filter_ord(tail(names), vis, cons(nm, acc))
        } else {
            xa_shake_filter_ord(tail(names), vis, acc)
        }
    }
}

/// Tree-shaking pass pruning unreachable functions from `xcmfunord` while keeping exports, top-levels, and
/// runtime/trace stdlib hooks.
pub fn xa_shake_mod_opts(mod_: Val, force_2: Val, include_std_roots: Val) -> Val {
    let exps = xa_cmod_xcmexports(mod_);
    if (exps.is_none() && force_2.is_none()) {
        mod_
    } else {
        let funs = xa_cmod_xcmfuns(mod_);
        let stds0 = if al_truthy(&(include_std_roots)) {
            vec![
                "xa-std-parse-lisp",
                "xa-std-format-sexp",
                "xa-std-format-program",
                "xa-std-sort-keys",
                "xa-std-f64-parse"
            ]
        } else {
            None
        };
        let tfn = xa_cmod_trace_fn(mod_);
        let stds1 = (if ((!tfn.is_none()) && (tfn.len() > 0)) { cons("xa-std-json-str", stds0) } else { stds0 });
        let stds = xa_append_fast(xa_tgx_keep(mod_), stds1);
        let r0 = xa_shake_seed_names(stds, funs, None, None);
        let roots = exps;
        if roots.is_none() {
            xa_shake_mod_pub(mod_, r0)
        } else {
            xa_shake_mod_finish(mod_, roots, r0)
        }
    }
}

/// Default tree-shaking entry point including mandatory stdlib runtime hooks (`parse-lisp`, `format-*`,
/// `sort-keys`, `f64-parse`).
pub fn xa_shake_mod(mod_: Val, force_2: Val) -> Val {
    xa_shake_mod_opts(mod_, force_2, true)
}

/// Finishes tree shaking using all public (non-local) functions as roots when no explicit exports exist.
pub fn xa_shake_mod_pub(mod_: Val, r0: Val) -> Val {
    let pubs = xa_shake_collect_pub(xa_cmod_xcmfunord(mod_), xa_cmod_xcmlocals(mod_), None);
    xa_shake_mod_finish(mod_, pubs, r0)
}

/// Runs BFS reachability from root names plus top-level forms and installs the pruned `xcmfunord` in `xa-cmod`.
pub fn xa_shake_mod_finish(mod_: Val, roots: Val, r0: Val) -> Val {
    let funs = xa_cmod_xcmfuns(mod_);
    let r1 = xa_shake_seed_names(roots, funs, head(r0), tail(r0));
    let r2 = xa_ref_scan_loop(xa_cmod_xcmtops(mod_), funs, head(r1), tail(r1));
    let vis = xa_shake_bfs_loop(tail(r2), funs, head(r2));
    let kept = xa_shake_filter_ord(xa_cmod_xcmfunord(mod_), vis, None);
    let v = tail(tail(tail(mod_)));
    xa_cmod_with_v(mod_, map_put(v, 1, kept))
}

/// Identifies expressions statically guaranteed to evaluate to a 61-bit tagged fixnum (literals and
/// unshadowed fixnum builtins).
pub fn xa_static_fix_expr_p(expr: Val, pfix: Val, funs: Val) -> Val {
    if numberp(expr) {
        xa_fixnum_fits(expr)
    } else if pairp(expr).is_none() {
        None
    } else {
        let hd = head(expr);
        if symbolp(hd).is_none() {
            None
        } else {
            let hn = hd.to_string();
            if ((!((xa_sb_has_p(hn, pfix)).is_none())) || al_truthy(&(xa_sb_has_p(hn, funs)))) {
                None
            } else {
                al_or(
                    xa_word_pure2_p(hn),
                    || xa_str_in(
                        hn,
                        "fx+",
                        "fx-",
                        "fx*",
                        "fx/",
                        "fxmod",
                        "fxand",
                        "fxor",
                        "fxxor",
                        "fxshl",
                        "fxshr",
                        "string-length",
                        "char-code",
                        "char-code-at",
                        "byte",
                        "length",
                        "len",
                        "vec-len",
                        "map-len",
                        "string-find",
                        "bytes-skip-ws",
                        "bytes-scan-atom",
                        "bytes-find-byte",
                        "bytes-crc32c",
                        "bytes-find-html-special",
                        "crc32c-str",
                        "crc32c-u8-vec",
                        "crc32-ieee-str",
                        "crc32-ieee-u8-vec",
                        "adler32-update",
                        "adler32-combine",
                        "slice-len",
                        "slice-ref",
                        "f64-vec-len",
                        "i64-vec-len",
                        "f32-vec-len",
                        "i64-popcnt",
                        "i64-ctz",
                        "i64-clz",
                        "i32-vec-len",
                        "i32-vec-ref",
                        "u8-vec-len",
                        "u8-vec-ref",
                        "u8-vec-sum"
                    )
                )
            }
        }
    }
}

/// Identifies runtime-invoked stdlib hook functions excluded from internal fixnum-parameter specialization.
pub fn xa_fp_std_hook_p(fn_: Val) -> Val {
    (
        (fn_ == "xa-std-parse-lisp") ||
        (
            (fn_ == "xa-std-format-sexp") ||
            (
                (fn_ == "xa-std-sort-keys") ||
                ((fn_ == "xa-std-format-program") || (fn_ == "xa-std-f64-parse"))
            )
        )
    )
}

/// Decides whether a function has closed call sites (local or unexported in whole-program build) eligible
/// for fixparam inference.
pub fn xa_fp_can_seed_p(fn_: Val, mod_: Val, hasexps: Val, expset: Val) -> Val {
    if (al_truthy(&(hasexps)) && ((xa_sb_has_p(fn_, expset)).is_none()).is_none()) {
        None
    } else {
        let lhit = xa_sb_get(fn_, xa_cmod_xcmlocals(mod_));
        if (lhit.is_none().is_none() && al_truthy(&(tail(lhit)))) {
            true
        } else if (al_truthy(&(hasexps)) && (xa_cmod_xcmobjpfx(mod_).len() == 0)) {
            if al_truthy(&(xa_fp_std_hook_p(fn_))) {
                None
            } else {
                true
            }
        } else {
            None
        }
    }
}

/// Seeds candidate internal functions into the fixparam table with initial per-parameter flags (1 if
/// unmutated, 0 if mutated).
pub fn xa_fp_seed_locals(names: Val, mod_: Val, hasexps: Val, expset: Val, tbl: Val) -> Val {
    if names.is_none() {
        tbl
    } else {
        let fn_ = head(names);
        if (xa_fp_can_seed_p(fn_, mod_, hasexps, expset)).is_none() {
            xa_fp_seed_locals(tail(names), mod_, hasexps, expset, tbl)
        } else {
            let frec = xa_sb_get_val(fn_, xa_cmod_xcmfuns(mod_));
            let arity = nth(1, frec);
            if (arity == 0) {
                xa_fp_seed_locals(tail(names), mod_, hasexps, expset, tbl)
            } else {
                let body = nth(3, frec);
                let mres = xa_analyze_fn_body_with(nth(2, frec), body);
                let mset = nth(2, mres);
                let flags = xa_fp_init_flags(nth(2, frec), mset, None);
                let ent = vec![0, 0, flags];
                xa_fp_seed_locals(tail(names), mod_, hasexps, expset, xa_sb_put(fn_, ent, tbl))
            }
        }
    }
}

/// Initializes per-parameter fixnum candidate flags to `1` for unmutated parameters and `0` for mutated ones.
pub fn xa_fp_init_flags(params: Val, mset: Val, acc: Val) -> Val {
    if params.is_none() {
        reverse(acc)
    } else {
        let pn = head(params).to_string();
        if (xa_sb_has_p(pn, mset)).is_none() {
            xa_fp_init_flags(tail(params), mset, cons(1, acc))
        } else {
            xa_fp_init_flags(tail(params), mset, cons(0, acc))
        }
    }
}

/// Checks whether a variable name is currently proven fixnum in the local `pfix` AVL map.
pub fn xa_fp_pfix_has_p(nm: Val, pfix: Val) -> Val {
    let hit = xa_avl_get(nm, pfix);
    (if hit.is_none().is_none() { tail(hit) } else { None })
}

/// Tests whether a call argument is statically a fixnum expression or a known fixnum local variable.
pub fn xa_fp_arg_fix_p(expr: Val, pfix: Val, funs: Val) -> Val {
    if al_truthy(&(xa_static_fix_expr_p(expr, pfix, funs))) {
        true
    } else if symbolp(expr) {
        xa_fp_pfix_has_p(expr.to_string(), pfix)
    } else {
        None
    }
}

/// Intersects a call site's argument fixnum-ness with the callee's parameter flags (preserving self-passing
/// params in self-recursion).
pub fn xa_fp_merge_args(args: Val, pnames: Val, flags: Val, isself: Val, pfix: Val, funs: Val, acc: Val) -> Val {
    if flags.is_none() {
        reverse(acc)
    } else {
        let flg = head(flags);
        if (flg == 0) {
            xa_fp_merge_args(tail(args), tail(pnames), tail(flags), isself, pfix, funs, cons(0, acc))
        } else {
            let a0 = head(args);
            let pn = head(pnames);
            if (al_truthy(&(isself)) && symbolp(a0) && (a0.to_string() == pn)) {
                xa_fp_merge_args(tail(args), tail(pnames), tail(flags), isself, pfix, funs, cons(1, acc))
            } else if al_truthy(&(xa_fp_arg_fix_p(a0, pfix, funs))) {
                xa_fp_merge_args(tail(args), tail(pnames), tail(flags), isself, pfix, funs, cons(1, acc))
            } else {
                xa_fp_merge_args(tail(args), tail(pnames), tail(flags), isself, pfix, funs, cons(0, acc))
            }
        }
    }
}

/// Marks a function as escaped (first-class value or arity mismatch) so none of its parameters are assumed fixnum.
pub fn xa_fp_mark_escape(nm: Val, tbl: Val) -> Val {
    let ent = xa_sb_get_val(nm, tbl);
    if ent.is_none() {
        tbl
    } else {
        let nent = vec![head(ent), 1, nth(2, ent)];
        xa_sb_put(nm, nent, tbl)
    }
}

/// Records a direct call site against the fixparam table, intersecting argument fixnum proofs or marking
/// escape on arity mismatch.
pub fn xa_fp_record_call(hname: Val, args: Val, curfn: Val, pfix: Val, mod_: Val, tbl: Val) -> Val {
    let ent = xa_sb_get_val(hname, tbl);
    if ent.is_none() {
        tbl
    } else if (nth(1, ent) == 1) {
        tbl
    } else {
        let funs = xa_cmod_xcmfuns(mod_);
        let frec = xa_sb_get_val(hname, funs);
        if (!(xa_list_len(args) == nth(1, frec))) {
            xa_fp_mark_escape(hname, tbl)
        } else {
            let pnames = xa_be_leaf_sp_ty_list(nth(2, frec), None);
            let isself = (hname == curfn);
            let nflags = xa_fp_merge_args(args, pnames, nth(2, ent), isself, pfix, funs, None);
            if ((head(ent) == 1) && (nflags == nth(2, ent))) {
                tbl
            } else {
                xa_sb_put(hname, vec![1, 0, nflags], tbl)
            }
        }
    }
}

/// Seeds a function's local `pfix` map from the previous pass's proven fixnum-parameter flags.
pub fn xa_fp_seed_pfix(params: Val, flags: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let pn = head(params).to_string();
        let is1 = (pairp(flags) && (head(flags) == 1));
        let rflags = (if pairp(flags) { tail(flags) } else { None });
        xa_fp_seed_pfix(tail(params), rflags, xa_avl_put(pn, is1, acc))
    }
}

/// Extends `pfix` for a `let` body with unmutated bindings whose RHS expressions are proven fixnums.
pub fn xa_fp_let_body_pfix(bnds: Val, outerpfix: Val, mset: Val, funs: Val, npfix: Val) -> Val {
    if bnds.is_none() {
        npfix
    } else {
        let b = head(bnds);
        let vn = head(b).to_string();
        let rhs = nth(1, b);
        if ((xa_sb_has_p(vn, mset)).is_none() && al_truthy(&(xa_fp_arg_fix_p(rhs, outerpfix, funs)))) {
            xa_fp_let_body_pfix(tail(bnds), outerpfix, mset, funs, xa_avl_put(vn, true, npfix))
        } else {
            xa_fp_let_body_pfix(tail(bnds), outerpfix, mset, funs, xa_avl_put(vn, None, npfix))
        }
    }
}

/// Queues `let*` RHSs and incrementally propagates proven fixnum bindings into `pfix`.
pub fn xa_fp_push_letstar(bnds: Val, curpfix: Val, mset: Val, funs: Val, stk: Val) -> Val {
    if bnds.is_none() {
        cons(curpfix, stk)
    } else {
        let b = head(bnds);
        let vn = head(b).to_string();
        let rhs = nth(1, b);
        let s1 = cons(cons(rhs, curpfix), stk);
        let npfix = if ((xa_sb_has_p(vn, mset)).is_none() && al_truthy(&(xa_fp_arg_fix_p(rhs, curpfix, funs)))) {
            xa_avl_put(vn, true, curpfix)
        } else {
            xa_avl_put(vn, None, curpfix)
        };
        xa_fp_push_letstar(tail(bnds), npfix, mset, funs, s1)
    }
}

/// Pushes only compound forms and symbols present in `tbl` paired with `pfix` onto the fixparam scan stack.
pub fn xa_fp_push_exprs_tbl(pfix: Val, tbl: Val, acc: Val, xs: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let x = head(xs);
        xa_fp_push_exprs_tbl(pfix, tbl, if (pairp(x) || (symbolp(x) && al_truthy(&(xa_sb_has_p(x.to_string(), tbl))))) {
            cons(cons(x, pfix), acc)
        } else {
            acc
        }, tail(xs))
    }
}

/// Explicit-stack call-site and escape scanner driving inter-procedural fixnum-parameter inference.
pub fn xa_fp_scan_loop(stk: Val, curfn: Val, mset: Val, mod_: Val, tbl: Val) -> Val {
    if stk.is_none() {
        tbl
    } else {
        let top = head(stk);
        let rem = tail(stk);
        let expr = head(top);
        let pfix = tail(top);
        if symbolp(expr) {
            let nm = expr.to_string();
            xa_fp_scan_loop(rem, curfn, mset, mod_, (if al_truthy(&(xa_sb_has_p(nm, tbl))) { xa_fp_mark_escape(nm, tbl) } else { tbl }))
        } else if pairp(expr).is_none() {
            xa_fp_scan_loop(rem, curfn, mset, mod_, tbl)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xa_fp_scan_loop(xa_fp_push_exprs_tbl(pfix, tbl, rem, expr), curfn, mset, mod_, tbl)
            } else {
                let __xar_case_k = hd;
                if __xar_case_k == sym("quote") {
                    xa_fp_scan_loop(rem, curfn, mset, mod_, tbl)
                } else if __xar_case_k == sym("case") {
                    xa_fp_scan_loop(cons(cons(head(args), pfix), xa_push_case_clauses(tail(args), pfix, rem)), curfn, mset, mod_, tbl)
                } else if __xar_case_k == sym("let") {
                    xa_fp_scan_let(args, pfix, rem, curfn, mset, mod_, tbl)
                } else if __xar_case_k == sym("let*") {
                    xa_fp_scan_letstar(args, pfix, rem, curfn, mset, mod_, tbl)
                } else if __xar_case_k == sym("mv-let") {
                    xa_fp_scan_mvlet(args, pfix, rem, curfn, mset, mod_, tbl)
                } else if __xar_case_k == sym("lambda") {
                    xa_fp_scan_lam(args, pfix, rem, curfn, mset, mod_, tbl)
                } else if __xar_case_k == sym("cond") {
                    xa_fp_scan_loop(xa_push_cond_clauses(args, pfix, rem), curfn, mset, mod_, tbl)
                } else {
                    let hname = hd.to_string();
                    if ((hname.len() > 0) && (al_at(hname, 0) == 95)) {
                        if (hname == "__xa_vec_lit") {
                            xa_fp_scan_loop(rem, curfn, mset, mod_, tbl)
                        } else if (hname == "__xa_uniq") {
                            xa_fp_scan_loop((if pairp(tail(args)) { cons(cons(nth(1, args), pfix), rem) } else { rem }), curfn, mset, mod_, tbl)
                        } else {
                            let tbl2 = if (al_truthy(&(xa_sb_has_p(hname, tbl))) && (xa_sb_has_p(hname, pfix)).is_none()) {
                                xa_fp_record_call(hname, args, curfn, pfix, mod_, tbl)
                            } else {
                                tbl
                            };
                            xa_fp_scan_loop(xa_fp_push_exprs_tbl(pfix, tbl2, rem, args), curfn, mset, mod_, tbl2)
                        }
                    } else {
                        let tbl2 = if (al_truthy(&(xa_sb_has_p(hname, tbl))) && (xa_sb_has_p(hname, pfix)).is_none()) {
                            xa_fp_record_call(hname, args, curfn, pfix, mod_, tbl)
                        } else {
                            tbl
                        };
                        xa_fp_scan_loop(xa_fp_push_exprs_tbl(pfix, tbl2, rem, args), curfn, mset, mod_, tbl2)
                    }
                }
            }
        }
    }
}

/// Fixparam scan step for `let`: scans RHSs in outer `pfix` and body with inferred fixnum bindings.
pub fn xa_fp_scan_let(args: Val, pfix: Val, rem: Val, curfn: Val, mset: Val, mod_: Val, tbl: Val) -> Val {
    let bnds = head(args);
    let body = tail(args);
    let s1 = xa_push_let_rhss(bnds, pfix, rem);
    let bpfix = xa_fp_let_body_pfix(bnds, pfix, mset, xa_cmod_xcmfuns(mod_), pfix);
    xa_fp_scan_loop(xa_push_exprs_with(bpfix, s1, body), curfn, mset, mod_, tbl)
}

/// Fixparam scan step for `let*` threading sequential fixnum binding facts through RHSs and body.
pub fn xa_fp_scan_letstar(args: Val, pfix: Val, rem: Val, curfn: Val, mset: Val, mod_: Val, tbl: Val) -> Val {
    let bnds = head(args);
    let body = tail(args);
    let res = xa_fp_push_letstar(bnds, pfix, mset, xa_cmod_xcmfuns(mod_), rem);
    xa_fp_scan_loop(xa_push_exprs_with(head(res), tail(res), body), curfn, mset, mod_, tbl)
}

/// Fixparam scan step for `mv-let`, shadowing multi-value bound names to unknown in the body.
pub fn xa_fp_scan_mvlet(args: Val, pfix: Val, rem: Val, curfn: Val, mset: Val, mod_: Val, tbl: Val) -> Val {
    let vars = xa_pure_param_names(head(args), None);
    let prod = nth(1, args);
    let body = tail(tail(args));
    let s1 = cons(cons(prod, pfix), rem);
    let npfix = xa_cc_mut_shadow_syms(vars, pfix);
    xa_fp_scan_loop(xa_push_exprs_with(npfix, s1, body), curfn, mset, mod_, tbl)
}

/// Fixparam scan step for `lambda`, shadowing parameter names to unknown in the body.
pub fn xa_fp_scan_lam(args: Val, pfix: Val, rem: Val, curfn: Val, mset: Val, mod_: Val, tbl: Val) -> Val {
    let lh = xa_parse_lambda_hdr(args);
    let ps = nth(1, lh);
    let body = nth(4, lh);
    let npfix = xa_cc_mut_shadow_syms(ps, pfix);
    xa_fp_scan_loop(xa_push_exprs_with(npfix, rem, body), curfn, mset, mod_, tbl)
}

/// Precomputes `(fn params body mset)` records for functions mentioning any candidate in `raw0`, reusing `mres-tbl`.
pub fn xa_fp_prepare_defuns_with(names: Val, funs: Val, raw0: Val, mres_tbl: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(names);
        let frec = xa_sb_get_val(fn_, funs);
        let body = nth(3, frec);
        if (body.is_none() || (xa_o2_body_mentions_tbl_loop(body, raw0)).is_none()) {
            xa_fp_prepare_defuns_with(tail(names), funs, raw0, mres_tbl, acc)
        } else {
            let params = nth(2, frec);
            let mhit = xa_sb_get_val(fn_, mres_tbl);
            let mset = (if (!mhit.is_none()) { nth(2, mhit) } else { nth(2, xa_analyze_fn_body_with(params, body)) });
            xa_fp_prepare_defuns_with(tail(names), funs, raw0, mres_tbl, cons(vec![fn_, params, body, mset], acc))
        }
    }
}

/// Scans all prepared function bodies using the current known fixparam table to refine callee parameter flags.
pub fn xa_fp_scan_defuns(defs: Val, known: Val, mod_: Val, tbl: Val) -> Val {
    if defs.is_none() {
        tbl
    } else {
        let rec = head(defs);
        let fn_ = head(rec);
        let params = nth(1, rec);
        let body = nth(2, rec);
        let mset = nth(3, rec);
        let pfix0 = xa_fp_seed_pfix(params, xa_sb_get_val(fn_, known), None);
        let stk0 = xa_push_exprs_with(pfix0, None, body);
        xa_fp_scan_defuns(tail(defs), known, mod_, xa_fp_scan_loop(stk0, fn_, mset, mod_, tbl))
    }
}

/// Extracts proven fixparam flag lists for non-escaped functions that were called at least once.
pub fn xa_fp_finalize(names: Val, rawtbl: Val, out: Val) -> Val {
    if names.is_none() {
        out
    } else {
        let fn_ = head(names);
        let ent = xa_sb_get_val(fn_, rawtbl);
        if ent.is_none() {
            xa_fp_finalize(tail(names), rawtbl, out)
        } else if ((head(ent) == 1) && (nth(1, ent) == 0)) {
            xa_fp_finalize(tail(names), rawtbl, xa_sb_put(fn_, nth(2, ent), out))
        } else {
            xa_fp_finalize(tail(names), rawtbl, out)
        }
    }
}

/// Executes one full fixparam analysis sweep over all functions and top-level forms and finalizes proven flags.
pub fn xa_fp_run_pass(names: Val, defs: Val, tops: Val, known: Val, mod_: Val, raw0: Val) -> Val {
    let r1 = xa_fp_scan_defuns(defs, known, mod_, raw0);
    let r2 = if (tops.is_none() || (xa_o2_body_mentions_tbl_loop(tops, r1)).is_none()) {
        r1
    } else {
        xa_fp_scan_loop(xa_push_exprs_with(None, None, tops), "", None, mod_, r1)
    };
    xa_fp_finalize(names, r2, None)
}

/// Up-to-3-pass inter-procedural fixnum-parameter inference reusing precomputed `mres-tbl` entries.
pub fn xa_infer_fixparams_with(mod_: Val, mres_tbl: Val) -> Val {
    let exps = xa_cmod_xcmexports(mod_);
    let hasexps = exps.is_none().is_none();
    let expset = xa_str_list_to_avl(exps, None);
    let names = xa_cmod_xcmfunord(mod_);
    let raw0 = xa_fp_seed_locals(names, mod_, hasexps, expset, None);
    if raw0.is_none() {
        mod_
    } else {
        let tops = xa_cmod_xcmtops(mod_);
        let defs = xa_fp_prepare_defuns_with(names, xa_cmod_xcmfuns(mod_), raw0, mres_tbl, None);
        let fix1 = xa_fp_run_pass(names, defs, tops, None, mod_, raw0);
        let fix2 = (if fix1.is_none() { None } else { xa_fp_run_pass(names, defs, tops, fix1, mod_, raw0) });
        let fix3 = (if (fix1 == fix2) { fix2 } else { xa_fp_run_pass(names, defs, tops, fix2, mod_, raw0) });
        let v = tail(tail(tail(mod_)));
        xa_cmod_with_v(mod_, map_put(v, 17, fix3))
    }
}

/// Up-to-3-pass inter-procedural fixnum-parameter inference populating `xcmfixparams` (slot 17) to skip
/// fixnum tag checks.
pub fn xa_infer_fixparams(mod_: Val) -> Val {
    xa_infer_fixparams_with(mod_, None)
}

