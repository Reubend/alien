// [Alien pure view (rust) | 37 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// True when `pat` is a `(record ...)` pattern form.
pub fn xao_t18_rec_pat_p(pat: Val) -> bool {
    if pairp(pat) {
        if al_truthy(&(xao_proper_list_p(pat))) {
            if al_truthy(&(xao_non_nil_sym_p(head(pat)))) {
                (string_downcase(head(pat).to_string()) == "record")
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

/// True when `pat` is a `(: ...)` type pattern form.
pub fn xao_t18_ty_pat_p(pat: Val) -> bool {
    if pairp(pat) {
        if al_truthy(&(xao_proper_list_p(pat))) {
            if al_truthy(&(xao_non_nil_sym_p(head(pat)))) {
                (string_downcase(head(pat).to_string()) == ":")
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

/// True when `x` is the keyword symbol `:opt` (case-insensitive).
pub fn xao_t18_opt_kw_p(x: Val) -> bool {
    if al_truthy(&(xao_non_nil_sym_p(x))) {
        (string_downcase(x.to_string()) == ":opt")
    } else {
        None
    }
}

/// True when `x` is a keyword symbol (`:foo`, length >= 2).
pub fn xao_t18_kw_sym_p(x: Val) -> bool {
    if al_truthy(&(xao_non_nil_sym_p(x))) {
        {
            let s = x.to_string();
            ((s.len() > 1) && (al_at(s, 0) == 58))
        }
    } else {
        None
    }
}

/// Extracts the bound variable symbol from a pun key `:host` -> `host`, or nil for `:_`/`:t`/`:nil`.
pub fn xao_t18_pun_sym(k: Val) -> Val {
    if (!al_truthy(&(xao_t18_kw_sym_p(k)))) {
        None
    } else {
        let ks = k.to_string();
        let bstr = (&ks[1..ks.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let blow = string_downcase(bstr);
        if ((blow == "_") || (blow == "t") || (blow == "nil")) {
            None
        } else {
            string_to_symbol(bstr)
        }
    }
}

/// True when `x` is a valid non-nil, non-t, non-keyword variable symbol for binding forms.
pub fn xao_t18_valid_var_sym_p(x: Val) -> bool {
    if ((!al_truthy(&(xao_non_nil_sym_p(x)))) || al_eq(x, true)) {
        None
    } else {
        let s = string_downcase(x.to_string());
        ((!(s == "nil")) && ((!(s == "t")) && (!al_truthy(&(xao_t18_kw_sym_p(x))))))
    }
}

/// Collects bound variables from `(record fpat ... [&open])` args: puns, sub-pattern binders, and default binders
/// (never keys, `:opt`, `&open`, or default expressions).
pub fn xao_t18_collect_rec_pat_vars(args: Val, acc: Val) -> Val {
    if (!pairp(args)) {
        acc
    } else {
        let el = head(args);
        xao_t18_collect_rec_pat_vars(tail(args), if (pairp(el) && al_truthy(&(xao_proper_list_p(el)))) {
            {
                let n = xao_proper_list_len(el);
                if (n == 1) {
                    let bs = xao_t18_pun_sym(head(el));
                    if bs.is_none() {
                        acc
                    } else {
                        cons(bs, acc)
                    }
                } else if ((n == 2) && (!al_truthy(&(xao_t18_opt_kw_p(head(tail(el))))))) {
                    xao_collect_match_subpat_vars(head(tail(el)), acc)
                } else if ((n == 3) && al_truthy(&(xao_t18_opt_kw_p(head(tail(el)))))) {
                    xao_collect_match_subpat_vars(nth(2, el), acc)
                } else if ((n == 4) &&
                    al_truthy(&(xao_t18_opt_kw_p(head(tail(el))))) &&
                    al_truthy(&(xao_non_nil_sym_p(nth(2, el))))) {
                    let bx = nth(2, el);
                    let blow = string_downcase(bx.to_string());
                    if ((blow == "_") || (blow == "t") || (blow == "nil")) {
                        acc
                    } else {
                        cons(bx, acc)
                    }
                } else {
                    acc
                }
            }
        } else {
            acc
        })
    }
}

/// Collects every record default expression nested inside `pat`, skipping quoted data, types in `(: p T)`, and keys.
pub fn xao_t18_collect_pat_dflts(pat: Val, acc: Val) -> Val {
    if (!(pairp(pat) &&
        al_truthy(&(xao_proper_list_p(pat))) &&
        al_truthy(&(xao_non_nil_sym_p(head(pat)))))) {
        acc
    } else if (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit"))) {
        acc
    } else if al_truthy(&(xao_t18_ty_pat_p(pat))) {
        if (pairp(tail(pat)) && pairp(tail(tail(pat)))) {
            xao_t18_collect_pat_dflts(head(tail(pat)), acc)
        } else {
            acc
        }
    } else if al_truthy(&(xao_t18_rec_pat_p(pat))) {
        xao_t18_collect_rec_dflts(tail(pat), acc)
    } else {
        xao_t18_collect_pats_dflts(tail(pat), acc)
    }
}

/// Helper collecting default expressions from record field patterns.
// local
fn xao_t18_collect_rec_dflts(args: Val, acc: Val) -> Val {
    if (!pairp(args)) {
        acc
    } else {
        let el = head(args);
        xao_t18_collect_rec_dflts(tail(args), if (pairp(el) && al_truthy(&(xao_proper_list_p(el)))) {
            {
                let n = xao_proper_list_len(el);
                if ((n == 2) && (!al_truthy(&(xao_t18_opt_kw_p(head(tail(el))))))) {
                    xao_t18_collect_pat_dflts(head(tail(el)), acc)
                } else if ((n == 3) && al_truthy(&(xao_t18_opt_kw_p(head(tail(el)))))) {
                    xao_t18_collect_pat_dflts(nth(2, el), acc)
                } else if ((n == 4) && al_truthy(&(xao_t18_opt_kw_p(head(tail(el)))))) {
                    cons(nth(3, el), acc)
                } else {
                    acc
                }
            }
        } else {
            acc
        })
    }
}

/// Helper collecting default expressions across a list of sub-patterns.
// local
fn xao_t18_collect_pats_dflts(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        acc
    } else {
        xao_t18_collect_pats_dflts(tail(ps), xao_t18_collect_pat_dflts(head(ps), acc))
    }
}

/// Verifies every binding in a multi-binding `if-some`/`when-some` list has a valid variable symbol.
// local
fn xao_t18_some_bnds_vars_ok_p(bnds: Val) -> bool {
    if bnds.is_none() {
        true
    } else {
        let b = head(bnds);
        let v = xao_bind_var_sym(b);
        if al_truthy(&(xao_t18_valid_var_sym_p(v))) {
            xao_t18_some_bnds_vars_ok_p(tail(bnds))
        } else {
            None
        }
    }
}

/// Parses `(if-some bnds then [else])` or `(when-some bnds body ...)` into
/// `#(is-single norm-bnds body-list has-else else-expr)`, or nil if malformed.
pub fn xao_t18_parse_some(expr: Val, tctx: Val) -> Val {
    if (!(pairp(expr) &&
        al_truthy(&(xao_proper_list_p(expr))) &&
        al_truthy(&(xao_non_nil_sym_p(head(expr)))))) {
        None
    } else {
        let hd = head(expr);
        let is_if = al_eq(hd, sym("if-some"));
        let is_wh = al_eq(hd, sym("when-some"));
        let args = tail(expr);
        let n = xao_proper_list_len(args);
        if (!(al_truthy(&(is_if)) || al_truthy(&(is_wh)))) {
            None
        } else if (al_truthy(&(is_if)) && ((n < 2) || (n > 3))) {
            None
        } else if (al_truthy(&(is_wh)) && (n < 2)) {
            None
        } else {
            let bnds = head(args);
            if (!(pairp(bnds) && al_truthy(&(xao_proper_list_p(bnds))))) {
                None
            } else {
                let nb = (if symbolp(head(bnds)) { if ((xao_proper_list_len(bnds) == 2) && al_truthy(&(xao_t18_valid_var_sym_p(head(bnds))))) {
                    cons(true, vec![vec![head(bnds), head(tail(bnds))]])
                } else {
                    None
                } } else { (if pairp(head(bnds)) { if (al_truthy(&(xao_valid_let_binds_with_p(bnds, None, tctx))) &&
                        al_truthy(&(xao_t18_some_bnds_vars_ok_p(bnds)))) {
                    cons(None, bnds)
                } else {
                    None
                } } else { None }) });
                if nb.is_none() {
                    None
                } else if al_truthy(&(is_if)) {
                    vec![
                        head(nb),
                        tail(nb),
                        vec![head(tail(args))],
                        (n == 3),
                        (if (n == 3) { nth(2, args) } else { None })
                    ]
                } else {
                    vec![head(nb), tail(nb), tail(args), None, None]
                }
            }
        }
    }
}

/// Parses `(if-match pat e then [else])` or `(when-match pat e body ...)` into
/// `#(pat e body-list has-else else-expr)`, or nil if malformed.
pub fn xao_t18_parse_ifmatch(expr: Val) -> Val {
    if (!(pairp(expr) &&
        al_truthy(&(xao_proper_list_p(expr))) &&
        al_truthy(&(xao_non_nil_sym_p(head(expr)))))) {
        None
    } else {
        let hd = head(expr);
        let is_if = al_eq(hd, sym("if-match"));
        let is_wh = al_eq(hd, sym("when-match"));
        let args = tail(expr);
        let n = xao_proper_list_len(args);
        if (!(al_truthy(&(is_if)) || al_truthy(&(is_wh)))) {
            None
        } else if (al_truthy(&(is_if)) && ((n < 3) || (n > 4))) {
            None
        } else if (al_truthy(&(is_wh)) && (n < 3)) {
            None
        } else if al_truthy(&(is_if)) {
            vec![
                head(args),
                head(tail(args)),
                vec![nth(2, args)],
                (n == 4),
                (if (n == 4) { nth(3, args) } else { None })
            ]
        } else {
            vec![head(args), head(tail(args)), tail(tail(args)), None, None]
        }
    }
}

/// Pushes record default expressions from `pat` onto `xao-improper-loop`'s worklist at depth 0.
pub fn xao_t18_improper_push_pat(pat: Val, stk: Val) -> Val {
    xao_improper_push(xao_t18_collect_pat_dflts(pat, None), 0, stk)
}

/// Validates `->>` steps inside record pattern default expressions of `pat`.
pub fn xao_t18_check_thread_pat(pat: Val, macros: Val) -> Val {
    xao_check_thread_list(xao_t18_collect_pat_dflts(pat, None), macros)
}

/// Validates `->>` steps across `if-some`/`when-some` initializers and branch bodies.
pub fn xao_t18_check_thread_some(args: Val, macros: Val) -> Val {
    if (!(pairp(args) && pairp(tail(args)))) {
        None
    } else {
        let bnds = head(args);
        let err = (if (!(pairp(bnds) && al_truthy(&(xao_proper_list_p(bnds))))) { None } else { (if symbolp(head(bnds)) { (if pairp(tail(bnds)) { xao_check_thread_expr(head(tail(bnds)), macros) } else { None }) } else { xao_check_thread_bnds(bnds, macros) }) });
        if err.is_none() {
            xao_check_thread_list(tail(args), macros)
        } else {
            err
        }
    }
}

/// Validates `->>` steps across `if-match`/`when-match` scrutinee, pattern defaults, and branch bodies.
pub fn xao_t18_check_thread_ifmatch(args: Val, macros: Val) -> Val {
    if (!(pairp(args) && pairp(tail(args)))) {
        None
    } else {
        let e0 = xao_t18_check_thread_pat(head(args), macros);
        if (!e0.is_none()) {
            e0
        } else {
            let e1 = xao_check_thread_expr(head(tail(args)), macros);
            if e1.is_none() {
                xao_check_thread_list(tail(tail(args)), macros)
            } else {
                e1
            }
        }
    }
}

/// Pushes record defaults inside `pat` paired with enclosing `sh` onto the purity worklist.
pub fn xao_t18_push_pat_dflts_sh(pat: Val, sh: Val, stk: Val) -> Val {
    xao_push_exprs_sh(xao_t18_collect_pat_dflts(pat, None), sh, stk)
}

/// Purity worklist expansion for `if-some`/`when-some` (sequential binders over then/body; enclosing `sh` for else).
pub fn xao_t18_push_some_sh(expr: Val, sh: Val, rem: Val, tctx: Val) -> Val {
    let sp = xao_t18_parse_some(expr, tctx);
    if sp.is_none() {
        None
    } else {
        let __th_1 = (if al_truthy(&(al_at(sp, 3))) { cons(cons(al_at(sp, 4), sh), rem) } else { rem });
        let __th_2 = xao_push_letstar_sh(al_at(sp, 1), sh, al_at(sp, 2), __th_1);
        cons(true, __th_2)
    }
}

/// Purity worklist expansion for `if-match`/`when-match` (pat binders over then/body; enclosing `sh` for e, defaults, else).
pub fn xao_t18_push_ifmatch_sh(expr: Val, sh: Val, rem: Val) -> Val {
    let sp = xao_t18_parse_ifmatch(expr);
    if sp.is_none() {
        None
    } else {
        let pat = al_at(sp, 0);
        let pvars = xao_collect_match_pat_vars(pat, None);
        let csh = xao_shadow_add_syms(pvars, sh);
        let __th_1 = (if al_truthy(&(al_at(sp, 3))) { cons(cons(al_at(sp, 4), sh), rem) } else { rem });
        let __th_2 = xao_push_exprs_sh(al_at(sp, 2), csh, __th_1);
        let __th_3 = xao_t18_push_pat_dflts_sh(pat, sh, __th_2);
        let __th_4 = cons(cons(al_at(sp, 1), sh), __th_3);
        cons(true, __th_4)
    }
}

/// Walks a `(record ...)` pattern in `xao-pat-walk`: puns and default binders taint as `'num`; sub-patterns walk with
/// unknown field type (fail-closed); keys and default expressions are never binders.
pub fn xao_t18_pat_walk_rec(args: Val, ctors: Val, aliases: Val, acc: Val) -> Val {
    if (!pairp(args)) {
        acc
    } else {
        let el = head(args);
        xao_t18_pat_walk_rec(tail(args), ctors, aliases, if (pairp(el) && al_truthy(&(xao_proper_list_p(el)))) {
            {
                let n = xao_proper_list_len(el);
                if (n == 1) {
                    let bs = xao_t18_pun_sym(head(el));
                    if bs.is_none() {
                        acc
                    } else {
                        xao_pat_acc_put(acc, bs, sym("num"))
                    }
                } else if ((n == 2) && (!al_truthy(&(xao_t18_opt_kw_p(head(tail(el))))))) {
                    xao_pat_walk(head(tail(el)), None, None, None, None, ctors, aliases, acc)
                } else if ((n == 3) && al_truthy(&(xao_t18_opt_kw_p(head(tail(el)))))) {
                    xao_pat_walk(nth(2, el), None, None, None, None, ctors, aliases, acc)
                } else if ((n == 4) &&
                    al_truthy(&(xao_t18_opt_kw_p(head(tail(el))))) &&
                    al_truthy(&(xao_non_nil_sym_p(nth(2, el))))) {
                    let bx = nth(2, el);
                    let blow = string_downcase(bx.to_string());
                    if ((blow == "_") || (blow == "t") || (blow == "nil")) {
                        acc
                    } else {
                        xao_pat_acc_put(acc, bx, sym("num"))
                    }
                } else {
                    acc
                }
            }
        } else {
            acc
        })
    }
}

/// Walks a `(: p T)` pattern in `xao-pat-walk`: only `p` is walked (under type `T`); `T` is never a binder.
pub fn xao_t18_pat_walk_ty(args: Val, ctors: Val, aliases: Val, acc: Val) -> Val {
    if (pairp(args) && pairp(tail(args)) && tail(tail(args)).is_none()) {
        xao_pat_walk(head(args), head(tail(args)), aliases, None, None, ctors, aliases, acc)
    } else {
        acc
    }
}

/// Pushes record defaults inside `pat` paired with enclosing `iv0` onto the taint worklist.
pub fn xao_t18_taint_push_pat_dflts(pat: Val, iv0: Val, stk: Val) -> Val {
    xao_taint_push_list(xao_t18_collect_pat_dflts(pat, None), iv0, stk)
}

/// Pushes `if-some`/`when-some` initializers, then/body, and optional else onto the taint worklist.
pub fn xao_t18_taint_push_some(e: Val, shadow: Val, iv: Val, tctx: Val, rem: Val) -> Val {
    let sp = xao_t18_parse_some(e, tctx);
    if sp.is_none() {
        cons(cons(head(e), iv), cons(cons(tail(e), iv), rem))
    } else {
        let bnds = al_at(sp, 1);
        let body = al_at(sp, 2);
        let all_es = (if al_truthy(&(al_at(sp, 3))) { cons(al_at(sp, 4), body) } else { body });
        let muts = xao_collect_setq_vars_list(all_es, xao_binds_rhs_setq_syms(bnds, None));
        let iv0 = xao_intvars_del_mut_syms(muts, iv);
        let stk0 = (if al_truthy(&(al_at(sp, 3))) { cons(cons(al_at(sp, 4), iv0), rem) } else { rem });
        xao_taint_push_letstar(bnds, body, shadow, iv0, muts, tctx, stk0)
    }
}

/// Pushes `if-match`/`when-match` scrutinee, defaults, then/body, and optional else onto the taint worklist.
pub fn xao_t18_taint_push_ifmatch(e: Val, shadow: Val, iv: Val, tctx: Val, rem: Val) -> Val {
    let sp = xao_t18_parse_ifmatch(e);
    if sp.is_none() {
        cons(cons(head(e), iv), cons(cons(tail(e), iv), rem))
    } else {
        let pat = al_at(sp, 0);
        let scrut = al_at(sp, 1);
        let scrut_k = xao_scrutinee_pvar_kind_ctx(
            scrut,
            xao_expr_may_be_non_int_ctx_p(scrut, shadow, iv, tctx),
            shadow,
            iv,
            tctx
        );
        let iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(scrut, None), iv);
        let civ = xao_match_clause_iv(pat, scrut, scrut_k, shadow, iv0, tctx);
        let __th_1 = (if al_truthy(&(al_at(sp, 3))) { cons(cons(al_at(sp, 4), iv0), rem) } else { rem });
        let __th_2 = xao_taint_push_list(al_at(sp, 2), civ, __th_1);
        let __th_3 = xao_t18_taint_push_pat_dflts(pat, iv0, __th_2);
        cons(cons(scrut, iv), __th_3)
    }
}

/// Non-int branch push for `if-some`/`when-some` (`when-some` and 2-arg `if-some` may return nil, hence non-int).
pub fn xao_t18_ni_push_some(e: Val, sh: Val, iv: Val, tctx: Val, rem: Val) -> Val {
    let sp = xao_t18_parse_some(e, tctx);
    if (sp.is_none() || (!(al_truthy(&(al_at(sp, 3)))))) {
        cons(None, None)
    } else {
        let bnds = al_at(sp, 1);
        let then_e = head(al_at(sp, 2));
        let else_e = al_at(sp, 4);
        let muts = xao_collect_setq_vars_list(vec![then_e, else_e], xao_binds_rhs_setq_syms(bnds, None));
        let iv0 = xao_intvars_del_mut_syms(muts, iv);
        let (bsh, biv) = xao_letstar_final_envs_ctx(bnds, sh, iv0, muts, tctx);
        cons(true, cons(vec![then_e, bsh, biv], cons(vec![else_e, sh, iv0], rem)))
    }
}

/// Non-int branch push for `if-match`/`when-match` (`when-match` and 3-arg `if-match` may return nil, hence non-int).
pub fn xao_t18_ni_push_ifmatch(e: Val, sh: Val, iv: Val, tctx: Val, rem: Val) -> Val {
    let sp = xao_t18_parse_ifmatch(e);
    if (sp.is_none() || (!(al_truthy(&(al_at(sp, 3)))))) {
        cons(None, None)
    } else {
        let pat = al_at(sp, 0);
        let scrut = al_at(sp, 1);
        let then_e = head(al_at(sp, 2));
        let else_e = al_at(sp, 4);
        let scrut_k = xao_scrutinee_pvar_kind_ctx(scrut, xao_expr_may_be_non_int_ctx_p(scrut, sh, iv, tctx), sh, iv, tctx);
        let iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(scrut, None), iv);
        let pvars = xao_collect_match_pat_vars(pat, None);
        let csh = xao_shadow_add_syms(pvars, sh);
        let civ = xao_match_clause_iv(pat, scrut, scrut_k, sh, iv0, tctx);
        cons(true, cons(vec![then_e, csh, civ], cons(vec![else_e, sh, iv0], rem)))
    }
}

/// Depth-bounded pattern default optimizer (capped at depth 256 so hostile deep patterns stay untouched without stack overflow).
pub fn xao_t18_opt_pat_d(pat: Val, laws: Val, max_iters: i64, node_cap: i64, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: bool, epset: Val, depth: i64) -> Val {
    if (depth >= 256) {
        (pat, true, None, None)
    } else if (!(pairp(pat) &&
        al_truthy(&(xao_proper_list_p(pat))) &&
        al_truthy(&(xao_non_nil_sym_p(head(pat)))))) {
        (pat, true, None, None)
    } else if (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit"))) {
        (pat, true, None, None)
    } else if al_truthy(&(xao_t18_ty_pat_p(pat))) {
        if (pairp(tail(pat)) && pairp(tail(tail(pat)))) {
            let (op, ok, chg, certs) = xao_t18_opt_pat_d(head(tail(pat)), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, al_wrap((depth + 1)));
            ((if al_truthy(&(chg)) { cons(head(pat), cons(op, tail(tail(pat)))) } else { pat }), ok, chg, certs)
        } else {
            (pat, true, None, None)
        }
    } else if al_truthy(&(xao_t18_rec_pat_p(pat))) {
        let (oflds, ok, chg, certs) = xao_t18_opt_rec_fields(tail(pat), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, al_wrap((depth + 1)), None, None, true, None);
        ((if al_truthy(&(chg)) { cons(head(pat), oflds) } else { pat }), ok, chg, certs)
    } else {
        let (osubs, ok, chg, certs) = xao_t18_opt_pat_list(tail(pat), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, al_wrap((depth + 1)), None, None, true, None);
        ((if al_truthy(&(chg)) { cons(head(pat), osubs) } else { pat }), ok, chg, certs)
    }
}

/// Optimizes ONLY default expressions `dflt` inside `(:k :opt x dflt)` anywhere in `pat`, using the enclosing
/// `shadow` and `int-vars`; never rewrites inside `T` of `(: p T)`, record keys, or binders.
pub fn xao_t18_opt_pat(pat: Val, laws: Val, max_iters: i64, node_cap: i64, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: bool, epset: Val) -> Val {
    xao_t18_opt_pat_d(pat, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, 0)
}

/// Helper optimizing default expressions and nested sub-patterns across `(record ...)` field patterns.
// local
fn xao_t18_opt_rec_fields(xs: Val, laws: Val, max_iters: i64, node_cap: i64, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: bool, epset: Val, depth: i64, acc: Val, certs: Val, all_ok: bool, any_chg: bool) -> Val {
    if xs.is_none() {
        (reverse(acc), all_ok, any_chg, certs)
    } else {
        let el = head(xs);
        let (nel, ok, chg, lcerts) = if (pairp(el) && al_truthy(&(xao_proper_list_p(el)))) {
    {
        let n = xao_proper_list_len(el);
        if ((n == 2) && (!al_truthy(&(xao_t18_opt_kw_p(head(tail(el))))))) {
            let (op, ok1, chg1, cs1) = xao_t18_opt_pat_d(head(tail(el)), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth);
            ((if al_truthy(&(chg1)) { vec![head(el), op] } else { el }), ok1, chg1, cs1)
        } else if ((n == 3) && al_truthy(&(xao_t18_opt_kw_p(head(tail(el)))))) {
            let (op, ok1, chg1, cs1) = xao_t18_opt_pat_d(nth(2, el), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth);
            ((if al_truthy(&(chg1)) { vec![head(el), head(tail(el)), op] } else { el }), ok1, chg1, cs1)
        } else if ((n == 4) && al_truthy(&(xao_t18_opt_kw_p(head(tail(el)))))) {
            let (od, _ds, ok1, chg1, pc1) = xao_optimize_expr_rec_d(
        nth(3, el),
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
            ((if al_truthy(&(chg1)) { vec![head(el), head(tail(el)), nth(2, el), od] } else { el }), ok1, chg1, (if al_truthy(&(chg1)) { vec![pc1] } else { None }))
        } else {
            (el, true, None, None)
        }
    }
} else {
    (el, true, None, None)
};
        xao_t18_opt_rec_fields(tail(xs), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, cons(nel, acc), xao_append_fast(lcerts, certs), (if al_truthy(&(all_ok)) { ok } else { None }), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
    }
}

/// Helper mapping `xao-t18-opt-pat-d` across sub-patterns of a compound pattern.
// local
fn xao_t18_opt_pat_list(xs: Val, laws: Val, max_iters: i64, node_cap: i64, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: bool, epset: Val, depth: i64, acc: Val, certs: Val, all_ok: bool, any_chg: bool) -> Val {
    if xs.is_none() {
        (reverse(acc), all_ok, any_chg, certs)
    } else {
        let (op, ok, chg, lcerts) = xao_t18_opt_pat_d(head(xs), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth);
        xao_t18_opt_pat_list(tail(xs), laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth, cons(op, acc), xao_append_fast(lcerts, certs), (if al_truthy(&(all_ok)) { ok } else { None }), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
    }
}

/// Optimizes `(if-some bnds then [else])` or `(when-some bnds body ...)` with sequential binder scoping.
pub fn xao_t18_opt_some(hd: Val, expr: Val, laws: Val, max_iters: i64, node_cap: i64, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: bool, epset: Val, depth: i64) -> Val {
    let sp = xao_t18_parse_some(expr, epset);
    if sp.is_none() {
        (expr, None, true, None, None)
    } else {
        let is_single = al_at(sp, 0);
        let bnds = al_at(sp, 1);
        let body = al_at(sp, 2);
        let has_else = al_at(sp, 3);
        let else_e = al_at(sp, 4);
        let all_es = (if al_truthy(&(has_else)) { cons(else_e, body) } else { body });
        let muts = if al_truthy(&(has_setq)) {
            xao_collect_setq_vars_list(all_es, xao_binds_rhs_setq_syms(bnds, None))
        } else {
            None
        };
        let iv0 = (if muts.is_none() { int_vars } else { xao_intvars_del_mut_syms(muts, int_vars) });
        let (obnds, bsh, biv, binfo) = xao_opt_letstar_bindings(
    bnds,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    shadow,
    iv0,
    has_setq,
    epset,
    muts,
    depth,
    None,
    None,
    true,
    None
);
        let ok1 = al_at(binfo, 0);
        let chg1 = al_at(binfo, 1);
        let bcerts = al_at(binfo, 2);
        let (obody, ok2, chg2, body_certs) = xao_opt_expr_list_d(
    body,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    bsh,
    biv,
    has_setq,
    epset,
    depth,
    None,
    None,
    true,
    None
);
        let (oelse, ok3, chg3, ecert) = if al_truthy(&(has_else)) {
    {
        let (oe, _es, okc, chgc, epc) = xao_optimize_expr_rec_d(
        else_e,
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        iv0,
        has_setq,
        epset,
        depth
    );
        (oe, okc, chgc, vec![epc])
    }
} else {
    (None, true, None, None)
};
        let anyc = (if al_truthy(&(chg1)) { chg1 } else { (if al_truthy(&(chg2)) { chg2 } else { chg3 }) });
        let rbnds = (if al_truthy(&(is_single)) { head(obnds) } else { obnds });
        let tail_2 = (if al_truthy(&(has_else)) { vec![head(obody), oelse] } else { obody });
        let out = (if al_truthy(&(anyc)) { cons(hd, cons(rbnds, tail_2)) } else { expr });
        let certs = xao_append_fast(xao_bcerts_pcerts(bcerts, None), xao_append_fast(body_certs, ecert));
        (out, None, (if al_truthy(&(ok1)) { (if al_truthy(&(ok2)) { ok3 } else { None }) } else { None }), anyc, (if al_truthy(&(anyc)) { vec![sym("opaque"), certs] } else { None }))
    }
}

/// Optimizes `(if-match pat e then [else])` or `(when-match pat e body ...)` with pattern scoping over then/body only.
pub fn xao_t18_opt_ifmatch(hd: Val, expr: Val, laws: Val, max_iters: i64, node_cap: i64, impure_fns: Val, shadow: Val, int_vars: Val, has_setq: bool, epset: Val, depth: i64) -> Val {
    let sp = xao_t18_parse_ifmatch(expr);
    if sp.is_none() {
        (expr, None, true, None, None)
    } else {
        let pat = al_at(sp, 0);
        let scrut = al_at(sp, 1);
        let body = al_at(sp, 2);
        let has_else = al_at(sp, 3);
        let else_e = al_at(sp, 4);
        let (oscrut, _ss, ok0, chg0, spc) = xao_optimize_expr_rec_d(
    scrut,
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
        let scrut_k = xao_scrutinee_pvar_kind_ctx(
            scrut,
            xao_expr_may_be_non_int_ctx_p(scrut, shadow, int_vars, epset),
            shadow,
            int_vars,
            epset
        );
        let iv0 = xao_drop_setq_iv(scrut, has_setq, int_vars);
        let (opat, ok1, chg1, pcerts) = xao_t18_opt_pat_d(pat, laws, max_iters, node_cap, impure_fns, shadow, iv0, has_setq, epset, depth);
        let iv1 = xao_drop_setq_iv_list(xao_t18_collect_pat_dflts(pat, None), has_setq, iv0);
        let pvars = xao_collect_match_pat_vars(pat, None);
        let csh = xao_shadow_add_syms(pvars, shadow);
        let civ = xao_match_clause_iv(pat, scrut, scrut_k, shadow, iv1, epset);
        let (obody, ok2, chg2, bcerts) = xao_opt_expr_list_d(
    body,
    laws,
    max_iters,
    node_cap,
    impure_fns,
    csh,
    civ,
    has_setq,
    epset,
    depth,
    None,
    None,
    true,
    None
);
        let (oelse, ok3, chg3, ecert) = if al_truthy(&(has_else)) {
    {
        let (oe, _es, okc, chgc, epc) = xao_optimize_expr_rec_d(
        else_e,
        laws,
        max_iters,
        node_cap,
        impure_fns,
        shadow,
        iv0,
        has_setq,
        epset,
        depth
    );
        (oe, okc, chgc, vec![epc])
    }
} else {
    (None, true, None, None)
};
        let anyc = if al_truthy(&(chg0)) {
            chg0
        } else {
            (if al_truthy(&(chg1)) { chg1 } else { (if al_truthy(&(chg2)) { chg2 } else { chg3 }) })
        };
        let tail_2 = (if al_truthy(&(has_else)) { vec![head(obody), oelse] } else { obody });
        let out = (if al_truthy(&(anyc)) { cons(hd, cons(opat, cons(oscrut, tail_2))) } else { expr });
        let certs = cons(spc, xao_append_fast(pcerts, xao_append_fast(bcerts, ecert)));
        (out, None, if al_truthy(&(ok0)) {
            (if al_truthy(&(ok1)) { (if al_truthy(&(ok2)) { ok3 } else { None }) } else { None })
        } else {
            None
        }, anyc, (if al_truthy(&(anyc)) { vec![sym("opaque"), certs] } else { None }))
    }
}

/// Verifies that two patterns `p1` and `p2` differ ONLY in one record default expression, justified in enclosing `shadow`/`int-vars`.
pub fn xao_t18_vstep_pat(p1: Val, p2: Val, rule_name: Val, dir: Val, law_map: Val, impure_fns: Val, shadow: Val, int_vars: Val, tctx: Val) -> bool {
    if (p1 == p2) {
        None
    } else if (!(pairp(p1) &&
        pairp(p2) &&
        al_truthy(&(xao_proper_list_p(p1))) &&
        al_truthy(&(xao_proper_list_p(p2))) &&
        al_truthy(&(xao_non_nil_sym_p(head(p1)))) &&
        al_eq(head(p1), head(p2)) &&
        al_truthy(&(xao_list_len_eq(p1, xao_proper_list_len(p2)))))) {
        None
    } else if (al_eq(head(p1), sym("quote")) || al_eq(head(p1), sym("__xa_vec_lit"))) {
        None
    } else if al_truthy(&(xao_t18_ty_pat_p(p1))) {
        if al_truthy(&(xao_list_len_eq(p1, 3))) {
            if (nth(2, p1) == nth(2, p2)) {
                xao_t18_vstep_pat(head(tail(p1)), head(tail(p2)), rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
            } else {
                None
            }
        } else {
            None
        }
    } else if al_truthy(&(xao_t18_rec_pat_p(p1))) {
        let d = xao_find_single_diff_loop(tail(p1), tail(p2), None);
        if (!d.is_none()) {
            xao_t18_vstep_rec_field(head(tail(d)), tail(tail(d)), rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        } else {
            None
        }
    } else {
        let d = xao_find_single_diff_loop(tail(p1), tail(p2), None);
        if (!d.is_none()) {
            xao_t18_vstep_pat(head(tail(d)), tail(tail(d)), rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        } else {
            None
        }
    }
}

/// Verifies a single-field difference in a `(record ...)` pattern: only sub-patterns or the default expression may differ
/// (keys, `:opt`, and binders must match verbatim).
// local
fn xao_t18_vstep_rec_field(f1: Val, f2: Val, rule_name: Val, dir: Val, law_map: Val, impure_fns: Val, shadow: Val, int_vars: Val, tctx: Val) -> bool {
    if (!(pairp(f1) &&
        pairp(f2) &&
        al_truthy(&(xao_proper_list_p(f1))) &&
        al_truthy(&(xao_proper_list_p(f2))) &&
        al_truthy(&(xao_list_len_eq(f1, xao_proper_list_len(f2)))) &&
        (head(f1) == head(f2)))) {
        None
    } else {
        let n = xao_proper_list_len(f1);
        if ((n == 2) && (!al_truthy(&(xao_t18_opt_kw_p(head(tail(f1))))))) {
            xao_t18_vstep_pat(head(tail(f1)), head(tail(f2)), rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        } else if ((n == 3) &&
            al_truthy(&(xao_t18_opt_kw_p(head(tail(f1))))) &&
            (head(tail(f1)) == head(tail(f2)))) {
            xao_t18_vstep_pat(nth(2, f1), nth(2, f2), rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        } else if ((n == 4) &&
            al_truthy(&(xao_t18_opt_kw_p(head(tail(f1))))) &&
            (head(tail(f1)) == head(tail(f2))) &&
            (nth(2, f1) == nth(2, f2))) {
            xao_verify_one_step_ctx_eff(
                nth(3, f1),
                nth(3, f2),
                rule_name,
                dir,
                law_map,
                impure_fns,
                shadow,
                int_vars,
                tctx
            )
        } else {
            None
        }
    }
}

/// Congruence step verifier for `if-some` and `when-some` (bindings sequentially, then/body under final envs, else under enclosing envs).
pub fn xao_t18_vstep_some(hd: Val, from: Val, to: Val, rule_name: Val, dir: Val, law_map: Val, impure_fns: Val, shadow: Val, int_vars: Val, tctx: Val) -> bool {
    let sp1 = xao_t18_parse_some(from, tctx);
    let sp2 = xao_t18_parse_some(to, tctx);
    if (sp1.is_none() ||
        sp2.is_none() ||
        (!(al_eq(al_at(sp1, 0), al_at(sp2, 0)))) ||
        (!(al_eq(al_at(sp1, 3), al_at(sp2, 3))))) {
        None
    } else {
        let b1 = al_at(sp1, 1);
        let b2 = al_at(sp2, 1);
        let bd1 = al_at(sp1, 2);
        let bd2 = al_at(sp2, 2);
        let has_else = al_at(sp1, 3);
        let el1 = al_at(sp1, 4);
        let el2 = al_at(sp2, 4);
        let all_es = (if al_truthy(&(has_else)) { cons(el1, bd1) } else { bd1 });
        let muts = xao_collect_setq_vars_list(all_es, xao_binds_rhs_setq_syms(b1, None));
        let iv0 = xao_intvars_del_mut_syms(muts, int_vars);
        if ((b1 == b2) && (bd1 == bd2) && al_truthy(&(has_else))) {
            xao_verify_one_step_ctx_eff(el1, el2, rule_name, dir, law_map, impure_fns, shadow, iv0, tctx)
        } else if ((b1 == b2) && (el1 == el2)) {
            let (bsh, biv) = xao_letstar_final_envs_ctx(b1, shadow, iv0, muts, tctx);
            let d = xao_find_single_diff_prefix(bd1, bd2, biv, None);
            if (!d.is_none()) {
                {
                    let rec = tail(d);
                    xao_verify_one_step_ctx_eff(
                        al_at(rec, 0),
                        al_at(rec, 1),
                        rule_name,
                        dir,
                        law_map,
                        impure_fns,
                        bsh,
                        al_at(rec, 2),
                        tctx
                    )
                }
            } else {
                None
            }
        } else if ((bd1 == bd2) && (el1 == el2)) {
            let d = xao_find_letstar_bind_diff_ctx(b1, b2, shadow, iv0, muts, None, tctx);
            if (!d.is_none()) {
                {
                    let rec = tail(d);
                    xao_verify_one_step_ctx_eff(
                        al_at(rec, 0),
                        al_at(rec, 1),
                        rule_name,
                        dir,
                        law_map,
                        impure_fns,
                        al_at(rec, 2),
                        al_at(rec, 3),
                        tctx
                    )
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Congruence step verifier for `if-match` and `when-match`.
pub fn xao_t18_vstep_ifmatch(hd: Val, from: Val, to: Val, rule_name: Val, dir: Val, law_map: Val, impure_fns: Val, shadow: Val, int_vars: Val, tctx: Val) -> bool {
    let sp1 = xao_t18_parse_ifmatch(from);
    let sp2 = xao_t18_parse_ifmatch(to);
    if (sp1.is_none() || sp2.is_none() || (!(al_eq(al_at(sp1, 3), al_at(sp2, 3))))) {
        None
    } else {
        let p1 = al_at(sp1, 0);
        let p2 = al_at(sp2, 0);
        let s1 = al_at(sp1, 1);
        let s2 = al_at(sp2, 1);
        let bd1 = al_at(sp1, 2);
        let bd2 = al_at(sp2, 2);
        let has_else = al_at(sp1, 3);
        let el1 = al_at(sp1, 4);
        let el2 = al_at(sp2, 4);
        let iv0 = xao_intvars_del_mut_syms(xao_collect_setq_vars(s1, None), int_vars);
        if ((p1 == p2) && (bd1 == bd2) && (el1 == el2)) {
            xao_verify_one_step_ctx_eff(s1, s2, rule_name, dir, law_map, impure_fns, shadow, int_vars, tctx)
        } else if ((s1 == s2) && (bd1 == bd2) && (el1 == el2)) {
            xao_t18_vstep_pat(p1, p2, rule_name, dir, law_map, impure_fns, shadow, iv0, tctx)
        } else if ((p1 == p2) && (s1 == s2) && (bd1 == bd2) && al_truthy(&(has_else))) {
            xao_verify_one_step_ctx_eff(el1, el2, rule_name, dir, law_map, impure_fns, shadow, iv0, tctx)
        } else if ((p1 == p2) && (s1 == s2) && (el1 == el2)) {
            let pvars = xao_collect_match_pat_vars(p1, None);
            let csh = xao_shadow_add_syms(pvars, shadow);
            let iv1 = xao_intvars_del_mut_syms(xao_collect_setq_vars_list(xao_t18_collect_pat_dflts(p1, None), None), iv0);
            let scrut_k = xao_scrutinee_pvar_kind_ctx(
                s1,
                xao_expr_may_be_non_int_ctx_p(s1, shadow, int_vars, tctx),
                shadow,
                int_vars,
                tctx
            );
            let civ = xao_match_clause_iv(p1, s1, scrut_k, shadow, iv1, tctx);
            let d = xao_find_single_diff_prefix(bd1, bd2, civ, None);
            if (!d.is_none()) {
                {
                    let rec = tail(d);
                    xao_verify_one_step_ctx_eff(
                        al_at(rec, 0),
                        al_at(rec, 1),
                        rule_name,
                        dir,
                        law_map,
                        impure_fns,
                        csh,
                        al_at(rec, 2),
                        tctx
                    )
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

