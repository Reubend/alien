// [Alien pure view (rust) | 51 fns, 0 structs | 0 effectful]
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

/// Declared parameter-type lists of plain defs and struct/data operations, keyed by lowercase name.
pub fn xan_t9c_gt_pmap(gt: Val) -> Val {
    al_at(gt, 10)
}

/// Insert every symbol in `syms` (lowercased) into map `acc` mapped to `val`.
pub fn xan_t9c_put_sym_keys(syms: Val, val: Val, acc: Val) -> Val {
    if (!pairp(syms)) {
        acc
    } else {
        xan_t9c_put_sym_keys(tail(syms), val, map_put(acc, xan_t9c_lc(head(syms)), val))
    }
}

/// True when any element of `xs` satisfies `xan-t9c-dynamic-ann-p`.
pub fn xan_t9c_any_list_p(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xan_t9c_dynamic_ann_p(head(xs)))) {
        true
    } else {
        xan_t9c_any_list_p(tail(xs))
    }
}

/// Identifies dynamic slots for the tag-only fallback. xat9-audit checks structural compatibility first.
pub fn xan_t9c_dynamic_ann_p(ann: Val) -> Val {
    if (symbolp(ann) && (!ann.is_none()) && (xan_t9c_lc(ann) == "any")) {
        true
    } else if (!(pairp(ann) &&
        al_truthy(&(xan_proper_list_p(ann))) &&
        symbolp(head(ann)) &&
        (!head(ann).is_none()))) {
        None
    } else {
        let h = xan_t9c_lc(head(ann));
        let n = xan_proper_list_len(ann);
        if ((n == 2) && ((h == "list") || (h == "vec") || (h == "pvec") || (h == "?"))) {
            xan_t9c_dynamic_ann_p(nth(1, ann))
        } else if ((n == 3) && (h == "vec") && numberp(nth(2, ann))) {
            xan_t9c_dynamic_ann_p(nth(1, ann))
        } else if ((n == 3) && ((h == "pair") || (h == "map"))) {
            if al_truthy(&(xan_t9c_dynamic_ann_p(nth(1, ann)))) {
                xan_t9c_dynamic_ann_p(nth(2, ann))
            } else {
                None
            }
        } else if ((n >= 3) && ((h == "fn") || (h == "function"))) {
            xan_t9c_dynamic_ann_p(nth(2, ann))
        } else if (h == "or") {
            xan_t9c_any_list_p(tail(ann))
        } else {
            None
        }
    }
}

/// True when every caller type variable in `tvs` appears in `allowed`.
pub fn xan_t9c_tvs_subset_p(tvs: Val, allowed: Val) -> Val {
    if tvs.is_none() {
        true
    } else if (!(al_truthy(&(xan_type_member_p(head(tvs), allowed))))) {
        None
    } else {
        xan_t9c_tvs_subset_p(tail(tvs), allowed)
    }
}

/// Lowercase name list of type-variable symbols `gtvs`.
pub fn xan_t9c_tvs_lc(gtvs: Val, acc: Val) -> Val {
    if (!pairp(gtvs)) {
        acc
    } else {
        xan_t9c_tvs_lc(tail(gtvs), cons(xan_t9c_lc(head(gtvs)), acc))
    }
}

/// True when symbol `s` matches one of the type-variable symbols in `gtvs` (case-insensitively).
pub fn xan_t9c_sym_mem_lc_p(s: Val, gtvs: Val) -> Val {
    xan_type_member_p(xan_t9c_lc(s), xan_t9c_tvs_lc(gtvs, None))
}

/// Checks a list of join-branch expressions `es`, returning `t` if they mix a caller-TV branch with a non-nil concrete branch.
pub fn xan_t9c_mixed_arms_p(es: Val, tvenv: Val, gt: Val, has_tv: Val, has_conc: Val) -> Val {
    if (al_truthy(&(has_tv)) && al_truthy(&(has_conc))) {
        true
    } else if (!pairp(es)) {
        None
    } else {
        let arm = head(es);
        if al_truthy(&(xan_t9c_mixed_join_p(arm, tvenv, gt))) {
            true
        } else {
            let tvs = xan_t9c_tvs_of(arm, tvenv, gt);
            let nt = (if al_truthy(&(has_tv)) { has_tv } else { (!tvs.is_none()) });
            let nc = (if al_truthy(&(has_conc)) { has_conc } else { (tvs.is_none() && (!arm.is_none())) });
            xan_t9c_mixed_arms_p(tail(es), tvenv, gt, nt, nc)
        }
    }
}

/// Extracts result expressions from `cond` clauses for gradual-join and return checks.
pub fn xan_t9c_cond_results(cls: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        reverse(acc)
    } else {
        let c = head(cls);
        let r = (if (pairp(c) && al_truthy(&(xan_proper_list_p(c)))) { xan_t9c_last_expr(c) } else { None });
        xan_t9c_cond_results(tail(cls), (if pairp(c) { cons(r, acc) } else { acc }))
    }
}

/// Extracts body result expressions from `case` clauses for gradual-join and return checks.
pub fn xan_t9c_case_results(cls: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        reverse(acc)
    } else {
        let c = head(cls);
        let r = if (pairp(c) && al_truthy(&(xan_proper_list_p(c))) && pairp(tail(c))) {
            xan_t9c_last_expr(tail(c))
        } else {
            None
        };
        xan_t9c_case_results(tail(cls), (if (pairp(c) && pairp(tail(c))) { cons(r, acc) } else { acc }))
    }
}

/// Detects a gradual match join using each arm's own pattern bindings.
pub fn xan_t9c_mixed_match_p(cls: Val, stags: Val, tvenv: Val, gt: Val, has_tv: Val, has_conc: Val) -> Val {
    if (al_truthy(&(has_tv)) && al_truthy(&(has_conc))) {
        true
    } else if (!pairp(cls)) {
        None
    } else {
        let c = head(cls);
        if (!(pairp(c) && pairp(tail(c)))) {
            xan_t9c_mixed_match_p(tail(cls), stags, tvenv, gt, has_tv, has_conc)
        } else {
            let ntv = xan_t9c_tag_pat(head(c), stags, tvenv);
            let r = xan_t9c_last_expr(tail(c));
            let tagged = (!((xan_t9c_tvs_of(r, ntv, gt)).is_none()));
            al_or(
                xan_t9c_mixed_join_p(r, ntv, gt),
                || xan_t9c_mixed_match_p(tail(cls), stags, tvenv, gt, (if al_truthy(&(has_tv)) { has_tv } else { tagged }), (if al_truthy(&(has_conc)) { has_conc } else { (!al_truthy(&(tagged))) }))
            )
        }
    }
}

/// True when a `cond` clause list includes a `t`, `else`, or `otherwise` catch-all arm.
pub fn xan_t9c_cond_has_def_p(cls: Val) -> Val {
    if (!pairp(cls)) {
        None
    } else {
        let c = head(cls);
        if (pairp(c) &&
            symbolp(head(c)) &&
            (al_eq(head(c), true) || al_eq(head(c), sym("else")) || al_eq(head(c), sym("otherwise")))) {
            true
        } else {
            xan_t9c_cond_has_def_p(tail(cls))
        }
    }
}

/// True when a `case` clause list includes an `else` or `t` default arm with a body.
pub fn xan_t9c_case_has_def_p(cls: Val) -> Val {
    if (!pairp(cls)) {
        None
    } else {
        let c = head(cls);
        if (pairp(c) &&
            pairp(tail(c)) &&
            symbolp(head(c)) &&
            (al_eq(head(c), sym("else")) || al_eq(head(c), true))) {
            true
        } else {
            xan_t9c_case_has_def_p(tail(cls))
        }
    }
}

/// True when expanded parameter annotation `epty` is a function type or nullable function type.
pub fn xan_t9c_fn_slot_p(epty: Val) -> Val {
    al_or(
        xat9_fn_type_p(epty),
        || if pairp(epty) {
            if al_eq(head(epty), sym("?")) {
                (if pairp(tail(epty)) { xat9_fn_type_p(head(tail(epty))) } else { None })
            } else {
                None
            }
        } else {
            None
        }
    )
}

/// True when `arg` is a gradual join that the compiler accepts at `epty` (never a tail-lambda join at a fn slot).
pub fn xan_t9c_arg_mixed_ok_p(epty: Val, arg: Val, tvenv: Val, gt: Val) -> Val {
    if al_truthy(&(xan_t9c_mixed_join_p(arg, tvenv, gt))) {
        (!(al_truthy(&(xan_t9c_fn_slot_p(epty))) && al_truthy(&(xat9_tail_lambda_p(arg)))))
    } else {
        None
    }
}

/// True when `xat9-type` infers a definite, caller-TV-free type for `e` under `xenv`.
pub fn xan_t9c_gradual_p(e: Val, xenv: Val, xctx: Val) -> Val {
    xat9_gradual_free_p(e, xenv, al_at(xctx, 1), al_at(xctx, 0))
}

/// True when `arg` is a gradual-join form (`if`, `cond`, `case`, `or`, nested `if`, or wrapper) mixing a caller-TV
/// branch with a non-nil concrete branch, so the compiler infers `any` at a plain callee parameter.
pub fn xan_t9c_mixed_join_p(arg: Val, tvenv: Val, gt: Val) -> Val {
    if (!(pairp(arg) &&
        al_truthy(&(xan_proper_list_p(arg))) &&
        symbolp(head(arg)) &&
        (!head(arg).is_none()))) {
        None
    } else {
        let hn = xan_t9c_lc(head(arg));
        let n = xan_proper_list_len(arg);
        if ((hn == "if") && (n == 4)) {
            let a = nth(2, arg);
            let b = nth(3, arg);
            if (a.is_none() || b.is_none()) {
                (!((xan_t9c_tvs_of((if al_truthy(&(a)) { a } else { b }), tvenv, gt)).is_none()))
            } else {
                xan_t9c_mixed_arms_p(vec![a, b], tvenv, gt, None, None)
            }
        } else if (hn == "cond") {
            if (!al_truthy(&(xan_t9c_cond_has_def_p(tail(arg))))) {
                true
            } else {
                xan_t9c_mixed_arms_p(xan_t9c_cond_results(tail(arg), None), tvenv, gt, None, None)
            }
        } else if ((hn == "case") && (n >= 2)) {
            if (!al_truthy(&(xan_t9c_case_has_def_p(tail(tail(arg)))))) {
                true
            } else {
                xan_t9c_mixed_arms_p(xan_t9c_case_results(tail(tail(arg)), None), tvenv, gt, None, None)
            }
        } else if ((hn == "match") && (n >= 2)) {
            xan_t9c_mixed_match_p(tail(tail(arg)), xan_t9c_tvs_of(head(tail(arg)), tvenv, gt), tvenv, gt, None, None)
        } else if (hn == "or") {
            xan_t9c_mixed_arms_p(tail(arg), tvenv, gt, None, None)
        } else if (((hn == "progn") || (hn == "with-arena")) && pairp(tail(arg))) {
            xan_t9c_mixed_join_p(xan_t9c_last_expr(tail(arg)), tvenv, gt)
        } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) &&
            (n >= 3) &&
            al_truthy(&(xan_proper_list_p(head(tail(arg)))))) {
            xan_t9c_mixed_join_p(xan_t9c_last_expr(tail(tail(arg))), xan_t9c_tvs_binds(head(tail(arg)), (hn == "let*"), tvenv, tvenv, gt), gt)
        } else {
            None
        }
    }
}

/// Builtins whose operands require a concrete numeric or string type and reject a caller type variable.
pub fn xan_t9c_operand_op_p(hlc: Val) -> Val {
    if (hlc == "fx+") {
        true
    } else {
        if (hlc == "fx-") {
            true
        } else {
            if (hlc == "fx*") {
                true
            } else {
                if (hlc == "fxand") {
                    true
                } else {
                    if (hlc == "fxor") {
                        true
                    } else {
                        if (hlc == "fxxor") {
                            true
                        } else {
                            if (hlc == "fxshl") {
                                true
                            } else {
                                if (hlc == "fxshr") {
                                    true
                                } else {
                                    if (hlc == "fx=") {
                                        true
                                    } else {
                                        if (hlc == "fx<") {
                                            true
                                        } else {
                                            if (hlc == "fx>") {
                                                true
                                            } else {
                                                if (hlc == "fx<=") {
                                                    true
                                                } else {
                                                    if (hlc == "fx>=") {
                                                        true
                                                    } else {
                                                        if (hlc == "+") {
                                                            true
                                                        } else {
                                                            if (hlc == "-") {
                                                                true
                                                            } else {
                                                                if (hlc == "*") {
                                                                    true
                                                                } else {
                                                                    if (hlc == "<") {
                                                                        true
                                                                    } else {
                                                                        if (hlc == ">") {
                                                                            true
                                                                        } else {
                                                                            if (hlc == "<=") {
                                                                                true
                                                                            } else {
                                                                                if (hlc == ">=") {
                                                                                    true
                                                                                } else {
                                                                                    if (hlc == "cat") {
                                                                                        true
                                                                                    } else {
                                                                                        if (hlc == "string-append") {
                                                                                            true
                                                                                        } else {
                                                                                            (if (hlc == "string-length") { true } else { xat9_numeric_op_p(hlc) })
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Parameter-type list of one plain def or struct/data field list, preserving each declared type (or nil if untyped).
pub fn xan_t9c_pmap_params(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        xan_t9c_pmap_params(tail(ps), cons(xan_t9c_param_type(head(ps)), acc))
    }
}

/// Record struct constructor/accessor/updater parameter types into `acc`.
pub fn xan_t9c_pmap_sfields(nlc: Val, self_: Val, fs: Val, acc: Val) -> Val {
    if (!pairp(fs)) {
        acc
    } else {
        let fd = head(fs);
        let ok = (pairp(fd) && (pairp(tail(fd)) && (symbolp(head(fd)) && (!head(fd).is_none()))));
        let fnm = (if al_truthy(&(ok)) { xan_t9c_lc(head(fd)) } else { "" });
        xan_t9c_pmap_sfields(nlc, self_, tail(fs), if (!al_truthy(&(ok))) {
            acc
        } else {
            map_put(map_put(acc, concat(nlc, "-", fnm), vec![self_]), concat(nlc, "-with-", fnm), vec![self_, nth(1, fd)])
        })
    }
}

/// Record data variant constructor and field-accessor parameter types into `acc`.
pub fn xan_t9c_pmap_vfields(vlc: Val, self_: Val, fs: Val, acc: Val) -> Val {
    if (!pairp(fs)) {
        acc
    } else {
        let fd = head(fs);
        let ok = (pairp(fd) && (pairp(tail(fd)) && (symbolp(head(fd)) && (!head(fd).is_none()))));
        xan_t9c_pmap_vfields(vlc, self_, tail(fs), if (!al_truthy(&(ok))) {
            acc
        } else {
            map_put(acc, concat(vlc, "-", xan_t9c_lc(head(fd))), vec![self_])
        })
    }
}

/// Walk all variants of a `data` declaration into the plain parameter-type table.
pub fn xan_t9c_pmap_vars(self_: Val, vars: Val, acc: Val) -> Val {
    if (!pairp(vars)) {
        acc
    } else {
        let v = head(vars);
        xan_t9c_pmap_vars(self_, tail(vars), if (pairp(v) && symbolp(head(v)) && (!head(v).is_none())) {
            {
                let vlc = xan_t9c_lc(head(v));
                xan_t9c_pmap_vfields(vlc, self_, tail(v), map_put(acc, vlc, xan_t9c_pmap_params(tail(v), None)))
            }
        } else {
            acc
        })
    }
}

/// Collect declared parameter-type lists of plain (non-parameterized) defs and struct/data operations (including
/// module-flattened `mod__make-S` constructors) so a generic body cannot pass a caller TV to a concrete parameter.
pub fn xan_t9c_pmap(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        let ok = if pairp(f) {
            (if al_truthy(&(xan_proper_list_p(f))) { (symbolp(head(f)) && pairp(tail(f))) } else { None })
        } else {
            None
        };
        let hd = (if al_truthy(&(ok)) { head(f) } else { None });
        let hdr = (if al_truthy(&(ok)) { head(tail(f)) } else { None });
        if (!al_truthy(&(ok))) {
            xan_t9c_pmap(tail(forms), acc)
        } else if (al_truthy(&(xan_def_head_p(hd))) &&
            symbolp(hdr) &&
            (!hdr.is_none()) &&
            (!(al_eq(hdr, true))) &&
            (xan_proper_list_len(f) >= 4) &&
            al_truthy(&(xan_proper_list_p(nth(2, f))))) {
            xan_t9c_pmap(tail(forms), map_put(acc, xan_t9c_lc(hdr), xan_t9c_pmap_params(nth(2, f), None)))
        } else if ((al_eq(hd, sym("struct")) || al_eq(hd, sym("defstruct"))) &&
            symbolp(hdr) &&
            (!hdr.is_none()) &&
            (!(al_eq(hdr, true)))) {
            let nlc = xan_t9c_lc(hdr);
            let fps = xan_t9c_pmap_params(tail(tail(f)), None);
            xan_t9c_pmap(tail(forms), xan_t9c_pmap_sfields(nlc, hdr, tail(tail(f)), xan_t9c_put_sym_keys(xan_struct_make_syms(hdr), fps, acc)))
        } else if (al_eq(hd, sym("data")) && symbolp(hdr) && (!hdr.is_none()) && (!(al_eq(hdr, true)))) {
            xan_t9c_pmap(tail(forms), xan_t9c_pmap_vars(hdr, tail(tail(f)), acc))
        } else {
            xan_t9c_pmap(tail(forms), acc)
        }
    }
}

/// Record lowercase local binder names from parameter list `ps` into `locs`.
pub fn xan_t9c_add_locals(ps: Val, locs: Val) -> Val {
    if (!pairp(ps)) {
        locs
    } else {
        let p = head(ps);
        let nm = (if (pairp(p) && symbolp(head(p)) && (!head(p).is_none())) { head(p) } else { (if (symbolp(p) && (!p.is_none())) { p } else { None }) });
        xan_t9c_add_locals(tail(ps), (if nm.is_none() { locs } else { map_put(locs, xan_t9c_lc(nm), true) }))
    }
}

/// Record lowercase symbol names from pattern tree `pat` into `locs`.
pub fn xan_t9c_add_pat_locals(pat: Val, locs: Val) -> Val {
    if (symbolp(pat) && (!pat.is_none()) && (!(al_eq(pat, true)))) {
        map_put(locs, xan_t9c_lc(pat), true)
    } else if pairp(pat) {
        xan_t9c_add_pat_locals(tail(pat), xan_t9c_add_pat_locals(head(pat), locs))
    } else {
        locs
    }
}

/// Remove pattern variable names in `pat` from map `env`.
pub fn xan_t9c_drop_pat_env(pat: Val, env: Val) -> Val {
    if (symbolp(pat) && (!pat.is_none()) && (!(al_eq(pat, true)))) {
        map_del(env, xan_t9c_lc(pat))
    } else if pairp(pat) {
        xan_t9c_drop_pat_env(tail(pat), xan_t9c_drop_pat_env(head(pat), env))
    } else {
        env
    }
}

/// Check arguments of a call to a plain def/lambda/struct/data op against concrete params.
pub fn xan_t9c_raw_check_pargs(hn: Val, ps: Val, args: Val, tvenv: Val, xenv: Val, xctx: Val, gt: Val, ctx: Val) -> Val {
    if (ps.is_none() || args.is_none()) {
        cons(true, None)
    } else {
        let epty = xat9_expand_ann(head(ps), al_at(gt, 11), HashMap::new());
        if al_eq(epty, sym("__xat9_budget_err")) {
            cons(None, "Type alias expansion size limit exceeded")
        } else if ((!head(ps).is_none()) &&
            (!al_truthy(&(xan_t9c_dynamic_ann_p(epty)))) &&
            (!((xan_t9c_tvs_of(head(args), tvenv, gt)).is_none())) &&
            (!(al_truthy(&(xat9_slot_ok_p(epty, head(args), xenv, al_at(xctx, 0)))) &&
                (!(al_truthy(&(xan_t9c_fn_slot_p(epty))) && al_truthy(&(xat9_tail_lambda_p(head(args)))))))) &&
            (!(al_truthy(&(xan_t9c_arg_mixed_ok_p(epty, head(args), tvenv, gt)))))) {
            cons(
                None,
                concat("Unconstrained caller type variable passed to concrete parameter of ", concat(hn, concat(" in ", ctx)))
            )
        } else {
            xan_t9c_raw_check_pargs(hn, tail(ps), tail(args), tvenv, xenv, xctx, gt, ctx)
        }
    }
}

/// Reject any operand carrying a caller type variable at an operand-typed numeric or string builtin.
pub fn xan_t9c_raw_check_op_args(hn: Val, args: Val, tvenv: Val, xenv: Val, xctx: Val, gt: Val, ctx: Val) -> Val {
    if args.is_none() {
        cons(true, None)
    } else if ((!((xan_t9c_tvs_of(head(args), tvenv, gt)).is_none())) &&
        (!(al_truthy(&(xan_t9c_gradual_p(head(args), xenv, xctx)))))) {
        cons(None, concat("Unconstrained caller type variable passed to ", concat(hn, concat(" in ", ctx))))
    } else {
        xan_t9c_raw_check_op_args(hn, tail(args), tvenv, xenv, xctx, gt, ctx)
    }
}

/// Check typed binders of `bind` / `mv-let` against their producer values, refusing concrete relabeling.
pub fn xan_t9c_raw_check_bind_ps(ps: Val, vs: Val, prod: Val, ptvs: Val, gtvs: Val, tvenv: Val, xenv: Val, xctx: Val, gt: Val, ctx: Val) -> Val {
    if (!pairp(ps)) {
        cons(true, None)
    } else {
        let p = head(ps);
        let typed = if pairp(p) {
            if al_truthy(&(xan_proper_list_p(p))) {
                ((xan_proper_list_len(p) == 2) && symbolp(head(p)))
            } else {
                None
            }
        } else {
            None
        };
        let dty = if al_truthy(&(typed)) {
            xat9_expand_ann(nth(1, p), al_at(gt, 11), al_at(xctx, 1))
        } else {
            None
        };
        let vexpr = (if pairp(vs) { head(vs) } else { prod });
        let itvs = (if vs.is_none() { ptvs } else { (if pairp(vs) { xan_t9c_tvs_of(head(vs), tvenv, gt) } else { None }) });
        if al_eq(dty, sym("__xat9_budget_err")) {
            cons(None, "Type alias expansion size limit exceeded")
        } else if (al_truthy(&(typed)) &&
            (!al_truthy(&(xan_t9c_dynamic_ann_p(dty)))) &&
            (!(al_truthy(&(xan_t9c_tvs_subset_p(itvs, xan_t9c_ty_tvs(dty, gtvs, None)))))) &&
            (!(al_truthy(&(xat9_slot_ok_p(dty, vexpr, xenv, al_at(xctx, 0)))) &&
                (!(al_truthy(&(xan_t9c_fn_slot_p(dty))) && al_truthy(&(xat9_tail_lambda_p(vexpr)))))))) {
            cons(None, concat("Unconstrained typed bind relabels caller type variable in ", ctx))
        } else {
            xan_t9c_raw_check_bind_ps(tail(ps), (if pairp(vs) { tail(vs) } else { None }), prod, ptvs, gtvs, tvenv, xenv, xctx, gt, ctx)
        }
    }
}

/// Walk raw (pre-substitution) let/let*/par-let bindings inside a constrained generic body, refusing typed binders
/// that relabel a caller type variable to an incompatible type.
pub fn xan_t9c_raw_check_binds(bs: Val, seq: Val, itv: Val, ctv: Val, iloc: Val, cloc: Val, ix: Val, cx: Val, xctx: Val, gtvs: Val, gt: Val, ctx: Val) -> Val {
    if bs.is_none() {
        cons(true, vec![ctv, cloc, cx])
    } else {
        let b = head(bs);
        let ut = (if al_truthy(&(seq)) { ctv } else { itv });
        let ul = (if al_truthy(&(seq)) { cloc } else { iloc });
        let ux = (if al_truthy(&(seq)) { cx } else { ix });
        if (!(pairp(b) && al_truthy(&(xan_proper_list_p(b))) && (xan_proper_list_len(b) == 2))) {
            xan_t9c_raw_check_binds(tail(bs), seq, itv, ctv, iloc, cloc, ix, cx, xctx, gtvs, gt, ctx)
        } else {
            let ir = xan_t9c_raw_check_expr(nth(1, b), ut, ul, ux, xctx, gtvs, gt, ctx);
            if head(ir).is_none() {
                ir
            } else {
                let bv = head(b);
                let typed = if pairp(bv) {
                    if al_truthy(&(xan_proper_list_p(bv))) {
                        ((xan_proper_list_len(bv) == 2) && symbolp(head(bv)))
                    } else {
                        None
                    }
                } else {
                    None
                };
                let nm = (if al_truthy(&(typed)) { head(bv) } else { bv });
                let dty = if al_truthy(&(typed)) {
                    xat9_expand_ann(nth(1, bv), al_at(gt, 11), al_at(xctx, 1))
                } else {
                    None
                };
                let itvs = xan_t9c_tvs_of(nth(1, b), ut, gt);
                if al_eq(dty, sym("__xat9_budget_err")) {
                    cons(None, "Type alias expansion size limit exceeded")
                } else if (al_truthy(&(typed)) &&
                    (!al_truthy(&(xan_t9c_dynamic_ann_p(dty)))) &&
                    (!(al_truthy(&(xan_t9c_tvs_subset_p(itvs, xan_t9c_ty_tvs(dty, gtvs, None)))))) &&
                    (!(al_truthy(&(xat9_slot_ok_p(dty, nth(1, b), ux, al_at(xctx, 0)))) &&
                        (!(al_truthy(&(xan_t9c_fn_slot_p(dty))) && al_truthy(&(xat9_tail_lambda_p(nth(1, b))))))))) {
                    cons(None, concat("Unconstrained typed let binding relabels caller type variable in ", ctx))
                } else {
                    let rty = xat9_type(nth(1, b), ux, al_at(xctx, 0));
                    if al_truthy(&(xat9_budget_err_msg(rty))) {
                        cons(None, xat9_budget_err_msg(rty))
                    } else {
                        let ntv = (if (!symbolp(nm)) { ctv } else { (if itvs.is_none() { map_del(ctv, xan_t9c_lc(nm)) } else { map_put(ctv, xan_t9c_lc(nm), itvs) }) });
                        let nloc = (if symbolp(nm) { map_put(cloc, xan_t9c_lc(nm), true) } else { cloc });
                        let nx = xat9_let_bind_one(bv, rty, cx, al_at(xctx, 0), al_at(xctx, 1));
                        xan_t9c_raw_check_binds(tail(bs), seq, itv, ntv, iloc, nloc, ix, nx, xctx, gtvs, gt, ctx)
                    }
                }
            }
        }
    }
}

/// Walk a list of raw expressions inside a constrained generic body.
pub fn xan_t9c_raw_check_items(es: Val, tvenv: Val, locs: Val, xenv: Val, xctx: Val, gtvs: Val, gt: Val, ctx: Val) -> Val {
    if es.is_none() {
        cons(true, None)
    } else {
        let r = xan_t9c_raw_check_expr(head(es), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
        if head(r).is_none() {
            r
        } else {
            xan_t9c_raw_check_items(tail(es), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
        }
    }
}

/// Walk raw match clauses inside a constrained generic body, tagging pattern binders with the scrutinee's TVs.
pub fn xan_t9c_raw_check_match(cls: Val, stags: Val, sty: Val, tvenv: Val, locs: Val, xenv: Val, xctx: Val, gtvs: Val, gt: Val, ctx: Val) -> Val {
    if cls.is_none() {
        cons(true, None)
    } else {
        let c = head(cls);
        if (!(pairp(c) && al_truthy(&(xan_proper_list_p(c))) && pairp(tail(c)))) {
            xan_t9c_raw_check_match(tail(cls), stags, sty, tvenv, locs, xenv, xctx, gtvs, gt, ctx)
        } else {
            let r = xan_t9c_raw_check_items(tail(c), xan_t9c_tag_pat(head(c), stags, tvenv), xan_t9c_add_pat_locals(head(c), locs), xat9_pattern_types(head(c), sty, xenv, al_at(xctx, 0)), xctx, gtvs, gt, ctx);
            if head(r).is_none() {
                r
            } else {
                xan_t9c_raw_check_match(tail(cls), stags, sty, tvenv, locs, xenv, xctx, gtvs, gt, ctx)
            }
        }
    }
}

/// Walk raw case clauses inside a constrained generic body, skipping literal keys.
pub fn xan_t9c_raw_check_case(cls: Val, tvenv: Val, locs: Val, xenv: Val, xctx: Val, gtvs: Val, gt: Val, ctx: Val) -> Val {
    if cls.is_none() {
        cons(true, None)
    } else {
        let c = head(cls);
        if (!(pairp(c) && al_truthy(&(xan_proper_list_p(c))) && pairp(tail(c)))) {
            xan_t9c_raw_check_case(tail(cls), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
        } else {
            let r = xan_t9c_raw_check_items(tail(c), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
            if head(r).is_none() {
                r
            } else {
                xan_t9c_raw_check_case(tail(cls), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
            }
        }
    }
}

/// Walk raw cond clauses while threading flow narrowing into `xenv`.
pub fn xan_t9c_raw_check_cond(cls: Val, tvenv: Val, locs: Val, xenv: Val, xctx: Val, gtvs: Val, gt: Val, ctx: Val) -> Val {
    if cls.is_none() {
        cons(true, None)
    } else {
        let c = head(cls);
        if (!(pairp(c) && al_truthy(&(xan_proper_list_p(c))))) {
            xan_t9c_raw_check_cond(tail(cls), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
        } else {
            let tr = xan_t9c_raw_check_expr(head(c), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
            if head(tr).is_none() {
                tr
            } else {
                let br = xan_t9c_raw_check_items(tail(c), tvenv, locs, xat9_narrow(head(c), true, xenv, al_at(xctx, 0)), xctx, gtvs, gt, ctx);
                if head(br).is_none() {
                    br
                } else {
                    xan_t9c_raw_check_cond(tail(cls), tvenv, locs, xat9_narrow(head(c), None, xenv, al_at(xctx, 0)), xctx, gtvs, gt, ctx)
                }
            }
        }
    }
}

/// Check a direct lambda call `((lambda ps ...) args...)` or ordinary non-symbol-headed form.
pub fn xan_t9c_raw_check_non_sym(e: Val, tvenv: Val, locs: Val, xenv: Val, xctx: Val, gtvs: Val, gt: Val, ctx: Val) -> Val {
    let hd = head(e);
    let is_lam = if pairp(hd) {
        if al_truthy(&(xan_proper_list_p(hd))) {
            if (xan_proper_list_len(hd) >= 3) {
                (if al_eq(head(hd), sym("lambda")) { xan_proper_list_p(head(tail(hd))) } else { None })
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let lr = if al_truthy(&(is_lam)) {
        xan_t9c_raw_check_pargs("lambda", xan_t9c_pmap_params(head(tail(hd)), None), tail(e), tvenv, xenv, xctx, gt, ctx)
    } else {
        cons(true, None)
    };
    if head(lr).is_none() {
        lr
    } else {
        xan_t9c_raw_check_items(e, tvenv, locs, xenv, xctx, gtvs, gt, ctx)
    }
}

/// Pre-substitution audit of one raw expression inside a constrained generic body: refuses typed let/bind
/// relabeling, operand-typed builtin misuse, and concrete-parameter calls on caller type variables.
pub fn xan_t9c_raw_check_expr(e: Val, tvenv: Val, locs: Val, xenv: Val, xctx: Val, gtvs: Val, gt: Val, ctx: Val) -> Val {
    if (!pairp(e)) {
        cons(true, None)
    } else if (!al_truthy(&(xan_proper_list_p(e)))) {
        cons(true, None)
    } else if (!symbolp(head(e))) {
        xan_t9c_raw_check_non_sym(e, tvenv, locs, xenv, xctx, gtvs, gt, ctx)
    } else if (al_eq(head(e), sym("quote")) ||
        al_eq(head(e), sym("__xa_vec_lit")) ||
        al_eq(head(e), sym("__xan_float"))) {
        cons(true, None)
    } else if (al_eq(head(e), sym("if")) && (xan_proper_list_len(e) >= 3)) {
        let cr = xan_t9c_raw_check_expr(head(tail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
        if head(cr).is_none() {
            cr
        } else {
            let tr = xan_t9c_raw_check_expr(nth(2, e), tvenv, locs, xat9_narrow(head(tail(e)), true, xenv, al_at(xctx, 0)), xctx, gtvs, gt, ctx);
            if (head(tr).is_none() || (xan_proper_list_len(e) < 4)) {
                tr
            } else {
                xan_t9c_raw_check_expr(nth(3, e), tvenv, locs, xat9_narrow(head(tail(e)), None, xenv, al_at(xctx, 0)), xctx, gtvs, gt, ctx)
            }
        }
    } else if ((al_eq(head(e), sym("when")) || al_eq(head(e), sym("unless"))) &&
        (xan_proper_list_len(e) >= 2)) {
        let cr = xan_t9c_raw_check_expr(head(tail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
        if head(cr).is_none() {
            cr
        } else {
            xan_t9c_raw_check_items(tail(tail(e)), tvenv, locs, xat9_narrow(head(tail(e)), al_eq(head(e), sym("when")), xenv, al_at(xctx, 0)), xctx, gtvs, gt, ctx)
        }
    } else if al_eq(head(e), sym("cond")) {
        xan_t9c_raw_check_cond(tail(e), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
    } else if ((al_eq(head(e), sym("let")) || al_eq(head(e), sym("let*")) || al_eq(head(e), sym("par-let"))) &&
        (xan_proper_list_len(e) >= 3) &&
        al_truthy(&(xan_proper_list_p(head(tail(e)))))) {
        let br = xan_t9c_raw_check_binds(head(tail(e)), al_eq(head(e), sym("let*")), tvenv, tvenv, locs, locs, xenv, xenv, xctx, gtvs, gt, ctx);
        if head(br).is_none() {
            br
        } else {
            xan_t9c_raw_check_items(tail(tail(e)), al_at(tail(br), 0), al_at(tail(br), 1), al_at(tail(br), 2), xctx, gtvs, gt, ctx)
        }
    } else if ((al_eq(head(e), sym("bind")) || al_eq(head(e), sym("mv-let"))) &&
        (xan_proper_list_len(e) >= 4) &&
        al_truthy(&(xan_proper_list_p(head(tail(e)))))) {
        let ps = head(tail(e));
        let prod = nth(2, e);
        let vs = if (pairp(prod) && al_truthy(&(xan_proper_list_p(prod))) && al_eq(head(prod), sym("values"))) {
            tail(prod)
        } else {
            None
        };
        let ptvs = xan_t9c_tvs_of(prod, tvenv, gt);
        let base = xan_t9c_drop_params(ps, tvenv);
        let ntv = if vs.is_none() {
            xan_t9c_tvs_bind_all(ps, ptvs, base)
        } else {
            xan_t9c_tvs_bind_vals(ps, vs, tvenv, base, gt)
        };
        let nloc = xan_t9c_add_locals(ps, locs);
        let vts = xat9_values_types(prod, xenv, al_at(xctx, 0));
        let pr = if al_truthy(&(xat9_budget_err_msg(vts))) {
            cons(None, xat9_budget_err_msg(vts))
        } else {
            xan_t9c_raw_check_expr(prod, tvenv, locs, xenv, xctx, gtvs, gt, ctx)
        };
        if head(pr).is_none() {
            pr
        } else {
            let cr = xan_t9c_raw_check_bind_ps(ps, vs, prod, ptvs, gtvs, tvenv, xenv, xctx, gt, ctx);
            if head(cr).is_none() {
                cr
            } else {
                xan_t9c_raw_check_items(tail(tail(tail(e))), ntv, nloc, xat9_bind_types(ps, vts, xenv, al_at(xctx, 0), al_at(xctx, 1)), xctx, gtvs, gt, ctx)
            }
        }
    } else if (al_eq(head(e), sym("lambda")) &&
        (xan_proper_list_len(e) >= 3) &&
        al_truthy(&(xan_proper_list_p(head(tail(e)))))) {
        xan_t9c_raw_check_items(tail(tail(e)), xan_t9c_drop_params(head(tail(e)), tvenv), xan_t9c_add_locals(head(tail(e)), locs), xat9_bind_types(head(tail(e)), None, xenv, al_at(xctx, 0), al_at(xctx, 1)), xctx, gtvs, gt, ctx)
    } else if ((al_eq(head(e), sym("match")) || al_eq(head(e), sym("recv-match"))) &&
        (xan_proper_list_len(e) >= 2)) {
        let sr = xan_t9c_raw_check_expr(head(tail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
        if head(sr).is_none() {
            sr
        } else {
            let sty = if al_eq(head(e), sym("match")) {
                xat9_type(head(tail(e)), xenv, al_at(xctx, 0))
            } else {
                None
            };
            if al_truthy(&(xat9_budget_err_msg(sty))) {
                cons(None, xat9_budget_err_msg(sty))
            } else {
                xan_t9c_raw_check_match(tail(tail(e)), (if al_eq(head(e), sym("match")) { xan_t9c_tvs_of(head(tail(e)), tvenv, gt) } else { None }), sty, tvenv, locs, xenv, xctx, gtvs, gt, ctx)
            }
        }
    } else if (al_eq(head(e), sym("case")) && (xan_proper_list_len(e) >= 2)) {
        let sr = xan_t9c_raw_check_expr(head(tail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx);
        if head(sr).is_none() {
            sr
        } else {
            xan_t9c_raw_check_case(tail(tail(e)), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
        }
    } else {
        let hlc = xan_t9c_lc(head(e));
        let pr = (if locs.contains_key(hlc) { cons(true, None) } else { (if xan_t9c_gt_pmap(gt).contains_key(hlc) { xan_t9c_raw_check_pargs(hlc, xan_t9c_gt_pmap(gt).get(hlc), tail(e), tvenv, xenv, xctx, gt, ctx) } else { (if al_truthy(&(xan_t9c_operand_op_p(hlc))) { xan_t9c_raw_check_op_args(hlc, tail(e), tvenv, xenv, xctx, gt, ctx) } else { cons(true, None) }) }) });
        if head(pr).is_none() {
            pr
        } else {
            xan_t9c_raw_check_items(tail(e), tvenv, locs, xenv, xctx, gtvs, gt, ctx)
        }
    }
}

/// Skip leading capability and contract clauses in a def tail to locate the body expression forms.
pub fn xan_t9c_body_exprs(es: Val) -> Val {
    if es.is_none() {
        None
    } else if al_truthy(&({
        let e = head(es);
        al_or(
            (if symbolp(e) { xan_sym_bang_p(e) } else { None }),
            || if pairp(e) {
                if al_truthy(&(xan_proper_list_p(e))) {
                    if symbolp(head(e)) {
                        al_or(
                            xan_sym_bang_p(head(e)),
                            || {
                                let h = xan_t9c_lc(head(e));
                                ((h == "requires") || ((h == "ensures") || (h == "decreases")))
                            }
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
        )
    })) {
        xan_t9c_body_exprs(tail(es))
    } else {
        es
    }
}

/// Seed known-concrete (non-TV, non-`any`) parameter names from generic parameter list `ps`.
pub fn xan_t9c_param_cenv(ps: Val, gtvs: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        acc
    } else {
        let p = head(ps);
        let nm = (if (pairp(p) && symbolp(head(p)) && (!head(p).is_none())) { head(p) } else { (if (symbolp(p) && (!p.is_none())) { p } else { None }) });
        let pty = xan_t9c_param_type(p);
        let conc = (
            (!nm.is_none()) &&
            (
                (!pty.is_none()) &&
                ((!al_truthy(&(xan_t9c_dynamic_ann_p(pty)))) && (xan_t9c_ty_tvs(pty, gtvs, None)).is_none())
            )
        );
        xan_t9c_param_cenv(tail(ps), gtvs, (if al_truthy(&(conc)) { map_put(acc, xan_t9c_lc(nm), true) } else { acc }))
    }
}

/// Classify a TV-mentioning return type as `'bare`, `'opt`, `'list`, `'vec`, or nil if concrete arms are permitted.
pub fn xan_t9c_ret_tv_kind(raw_ret: Val, gtvs: Val) -> Val {
    if (symbolp(raw_ret) && (!raw_ret.is_none()) && al_truthy(&(xan_t9c_sym_mem_lc_p(raw_ret, gtvs)))) {
        sym("bare")
    } else if (!(pairp(raw_ret) &&
        al_truthy(&(xan_proper_list_p(raw_ret))) &&
        symbolp(head(raw_ret)) &&
        (!head(raw_ret).is_none()))) {
        None
    } else {
        let h = xan_t9c_lc(head(raw_ret));
        let n = xan_proper_list_len(raw_ret);
        if ((n == 2) && (h == "?")) {
            if (!((xan_t9c_ret_tv_kind(nth(1, raw_ret), gtvs)).is_none())) {
                sym("opt")
            } else {
                None
            }
        } else if ((n == 2) && (h == "list")) {
            if (!((xan_t9c_ret_tv_kind(nth(1, raw_ret), gtvs)).is_none())) {
                sym("list")
            } else {
                None
            }
        } else if (((n == 2) || (n == 3)) && ((h == "vec") || (h == "pvec"))) {
            if (!((xan_t9c_ret_tv_kind(nth(1, raw_ret), gtvs)).is_none())) {
                sym("vec")
            } else {
                None
            }
        } else if ((n == 3) && (h == "pair")) {
            if ((!((xan_t9c_ret_tv_kind(nth(1, raw_ret), gtvs)).is_none())) ||
                (!((xan_t9c_ret_tv_kind(nth(2, raw_ret), gtvs)).is_none()))) {
                sym("bare")
            } else {
                None
            }
        } else if ((n == 2) && pairp(nth(1, raw_ret))) {
            xan_t9c_ret_tv_kind(head(raw_ret), gtvs)
        } else {
            None
        }
    }
}

/// True for builtins that always return a concrete scalar type (i64/bool/str), never `any` or a caller TV.
pub fn xan_t9c_conc_builtin_p(hlc: Val) -> Val {
    al_or(
        xan_t9c_poly_scalar_builtin_p(hlc),
        || al_or(
            xan_t9c_operand_op_p(hlc),
            || ((hlc == "/") || ((hlc == "mod") || ((hlc == "=") || (hlc == "char-code"))))
        )
    )
}

/// True when expression `e` (with no caller TVs) definitely has a concrete non-`any` static type.
pub fn xan_t9c_expr_concrete_p(e: Val, tvenv: Val, cenv: Val, locs: Val, gt: Val) -> Val {
    if e.is_none() {
        None
    } else if (numberp(e) || stringp(e) || al_eq(e, true)) {
        true
    } else if symbolp(e) {
        al_map_get_or(cenv, xan_t9c_lc(e), None)
    } else if (!(pairp(e) && al_truthy(&(xan_proper_list_p(e))) && symbolp(head(e)) && (!head(e).is_none()))) {
        None
    } else {
        let hlc = xan_t9c_lc(head(e));
        if ((hlc == "quote") || (hlc == "__xa_vec_lit") || (hlc == "__xan_float")) {
            true
        } else if ((hlc == "list") || (hlc == "vec")) {
            pairp(tail(e))
        } else if ((hlc == "cons") || (hlc == "tuple") || (hlc == "map") || (hlc == "make-map")) {
            true
        } else if (((hlc == "car") || (hlc == "cdr") || (hlc == "at") || (hlc == "vec-ref")) && pairp(tail(e))) {
            xan_t9c_expr_concrete_p(head(tail(e)), tvenv, cenv, locs, gt)
        } else if ((hlc == "nth") && pairp(tail(e)) && pairp(tail(tail(e)))) {
            xan_t9c_expr_concrete_p(nth(2, e), tvenv, cenv, locs, gt)
        } else if (((hlc == "progn") || (hlc == "with-arena")) && pairp(tail(e))) {
            xan_t9c_expr_concrete_p(xan_t9c_last_expr(tail(e)), tvenv, cenv, locs, gt)
        } else if locs.contains_key(hlc) {
            None
        } else if al_truthy(&(xan_t9c_conc_builtin_p(hlc))) {
            true
        } else if xan_t9c_gt_mmap(gt).contains_key(hlc) {
            let trec = xan_t9c_gt_traits(gt).get(xan_t9c_gt_mmap(gt).get(hlc));
            let mrec = xan_t9c_find_method(al_at(trec, 2), hlc);
            (
                (!mrec.is_none()) &&
                (
                    (!(al_truthy(&(xan_t9c_dynamic_ann_p(al_at(mrec, 2)))))) &&
                    (xan_t9c_ty_tvs(al_at(mrec, 2), vec![al_at(trec, 1)], None)).is_none()
                )
            )
        } else if xan_t9c_gt_gmap(gt).contains_key(hlc) {
            let g = xan_t9c_gt_gmap(gt).get(hlc);
            let gr = xan_t9c_gret(g, xan_t9c_gt_mts(gt));
            (
                (!gr.is_none()) &&
                (
                    (!al_truthy(&(xan_t9c_dynamic_ann_p(gr)))) &&
                    (xan_t9c_ty_tvs(gr, al_at(g, 2), None)).is_none()
                )
            )
        } else if xan_t9c_gt_rmap(gt).contains_key(hlc) {
            let rt = xan_t9c_gt_rmap(gt).get(hlc);
            ((!rt.is_none()) && (!al_truthy(&(xan_t9c_dynamic_ann_p(rt)))))
        } else {
            None
        }
    }
}

/// Thread `tvenv`, `cenv`, and `locs` through `let`/`let*`/`par-let` bindings for return-position checks.
pub fn xan_t9c_ret_binds(bs: Val, seq: Val, itv: Val, ctv: Val, ic: Val, cc: Val, iloc: Val, cloc: Val, gtvs: Val, gt: Val) -> Val {
    if (!pairp(bs)) {
        vec![ctv, cc, cloc]
    } else {
        let b = head(bs);
        let ut = (if al_truthy(&(seq)) { ctv } else { itv });
        let uc = (if al_truthy(&(seq)) { cc } else { ic });
        let ul = (if al_truthy(&(seq)) { cloc } else { iloc });
        if (!(pairp(b) && al_truthy(&(xan_proper_list_p(b))) && (xan_proper_list_len(b) == 2))) {
            xan_t9c_ret_binds(tail(bs), seq, itv, ctv, ic, cc, iloc, cloc, gtvs, gt)
        } else {
            let bv = head(b);
            let typed = if pairp(bv) {
                if al_truthy(&(xan_proper_list_p(bv))) {
                    ((xan_proper_list_len(bv) == 2) && symbolp(head(bv)))
                } else {
                    None
                }
            } else {
                None
            };
            let nm = (if al_truthy(&(typed)) { head(bv) } else { bv });
            let dty = if al_truthy(&(typed)) {
                xat9_expand_ann(nth(1, bv), al_at(gt, 11), xat9_vars(gtvs, HashMap::new()))
            } else {
                None
            };
            let itvs = xan_t9c_tvs_of(nth(1, b), ut, gt);
            let iconc = if (al_truthy(&(typed)) && (!dty.is_none()) && (!(al_eq(dty, sym("any"))))) {
                ((!al_truthy(&(xan_t9c_dynamic_ann_p(dty)))) && (xan_t9c_ty_tvs(dty, gtvs, None)).is_none())
            } else {
                (if itvs.is_none() { xan_t9c_expr_concrete_p(nth(1, b), ut, uc, ul, gt) } else { None })
            };
            let ntv = (if (!symbolp(nm)) { ctv } else { (if itvs.is_none() { map_del(ctv, xan_t9c_lc(nm)) } else { map_put(ctv, xan_t9c_lc(nm), itvs) }) });
            let nc = (if (!symbolp(nm)) { cc } else { (if al_truthy(&(iconc)) { map_put(cc, xan_t9c_lc(nm), true) } else { map_del(cc, xan_t9c_lc(nm)) }) });
            let nloc = (if symbolp(nm) { map_put(cloc, xan_t9c_lc(nm), true) } else { cloc });
            xan_t9c_ret_binds(tail(bs), seq, itv, ntv, ic, nc, iloc, nloc, gtvs, gt)
        }
    }
}

/// Check every expression in `es` at a TV-typed return position.
pub fn xan_t9c_check_ret_list(es: Val, rkind: Val, tvenv: Val, cenv: Val, locs: Val, gtvs: Val, gt: Val, ctx: Val) -> Val {
    if (!pairp(es)) {
        cons(true, None)
    } else {
        let r = xan_t9c_check_ret_tv(head(es), rkind, tvenv, cenv, locs, gtvs, gt, ctx);
        if head(r).is_none() {
            r
        } else {
            xan_t9c_check_ret_list(tail(es), rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        }
    }
}

/// Check every `match` clause body result at a TV-typed return position.
pub fn xan_t9c_check_ret_match(cls: Val, stags: Val, rkind: Val, tvenv: Val, cenv: Val, locs: Val, gtvs: Val, gt: Val, ctx: Val) -> Val {
    if (!pairp(cls)) {
        cons(true, None)
    } else {
        let c = head(cls);
        if ((!(pairp(c) && al_truthy(&(xan_proper_list_p(c))) && pairp(tail(c)))) ||
            al_eq(head(c), sym("__xt18a_end"))) {
            xan_t9c_check_ret_match(tail(cls), stags, rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        } else {
            let r = xan_t9c_check_ret_tv(xan_t9c_last_expr(tail(c)), rkind, xan_t9c_tag_pat(head(c), stags, tvenv), xan_t9c_drop_pat_env(head(c), cenv), xan_t9c_add_pat_locals(head(c), locs), gtvs, gt, ctx);
            if head(r).is_none() {
                r
            } else {
                xan_t9c_check_ret_match(tail(cls), stags, rkind, tvenv, cenv, locs, gtvs, gt, ctx)
            }
        }
    }
}

/// Walk every result position of `e` when a constrained generic declares a TV-typed return (`rkind`),
/// rejecting concrete values (and `nil` at non-nullable returns) that cannot inhabit the caller type variable.
pub fn xan_t9c_check_ret_tv(e: Val, rkind: Val, tvenv: Val, cenv: Val, locs: Val, gtvs: Val, gt: Val, ctx: Val) -> Val {
    let err = cons(None, concat("Unconstrained concrete return value at caller type variable in ", ctx));
    if e.is_none() {
        if (al_eq(rkind, sym("opt")) || al_eq(rkind, sym("list"))) {
            cons(true, None)
        } else {
            err
        }
    } else if (!(pairp(e) && al_truthy(&(xan_proper_list_p(e))) && symbolp(head(e)) && (!head(e).is_none()))) {
        let etvs = xan_t9c_tvs_of(e, tvenv, gt);
        if (etvs.is_none() && al_truthy(&(xan_t9c_expr_concrete_p(e, tvenv, cenv, locs, gt)))) {
            err
        } else {
            cons(true, None)
        }
    } else {
        let hlc = xan_t9c_lc(head(e));
        let n = xan_proper_list_len(e);
        if ((hlc == "list") && (n == 1)) {
            if al_eq(rkind, sym("list")) {
                cons(true, None)
            } else {
                err
            }
        } else if ((hlc == "vec") && (n == 1)) {
            if al_eq(rkind, sym("vec")) {
                cons(true, None)
            } else {
                err
            }
        } else if (((hlc == "progn") || (hlc == "with-arena")) && pairp(tail(e))) {
            xan_t9c_check_ret_tv(xan_t9c_last_expr(tail(e)), rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        } else if ((hlc == "if") && (n == 4)) {
            xan_t9c_check_ret_list(vec![nth(2, e), nth(3, e)], rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        } else if ((hlc == "if") && (n == 3)) {
            xan_t9c_check_ret_list(vec![nth(2, e), None], rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        } else if (((hlc == "when") || (hlc == "unless")) && pairp(tail(e))) {
            xan_t9c_check_ret_list(vec![xan_t9c_last_expr(tail(e)), None], rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        } else if (hlc == "cond") {
            xan_t9c_check_ret_list(xan_t9c_cond_results(tail(e), None), rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        } else if ((hlc == "case") && (n >= 2)) {
            xan_t9c_check_ret_list(xan_t9c_case_results(tail(tail(e)), None), rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        } else if (((hlc == "match") || (hlc == "recv-match")) && (n >= 2)) {
            xan_t9c_check_ret_match(tail(tail(e)), (if (hlc == "match") { xan_t9c_tvs_of(head(tail(e)), tvenv, gt) } else { None }), rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        } else if (hlc == "or") {
            if tail(e).is_none() {
                xan_t9c_check_ret_tv(None, rkind, tvenv, cenv, locs, gtvs, gt, ctx)
            } else if tail(tail(e)).is_none() {
                xan_t9c_check_ret_tv(head(tail(e)), rkind, tvenv, cenv, locs, gtvs, gt, ctx)
            } else {
                let etvs = xan_t9c_tvs_of(e, tvenv, gt);
                if (etvs.is_none() &&
                    al_truthy(&(xan_t9c_expr_concrete_p(xan_t9c_last_expr(tail(e)), tvenv, cenv, locs, gt)))) {
                    err
                } else {
                    cons(true, None)
                }
            }
        } else if ((hlc == "and") && pairp(tail(e))) {
            xan_t9c_check_ret_list((if (n > 2) { vec![xan_t9c_last_expr(tail(e)), None] } else { tail(e) }), rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        } else if (((hlc == "let") || (hlc == "let*") || (hlc == "par-let")) &&
            (n >= 3) &&
            al_truthy(&(xan_proper_list_p(head(tail(e)))))) {
            let br = xan_t9c_ret_binds(head(tail(e)), (hlc == "let*"), tvenv, tvenv, cenv, cenv, locs, locs, gtvs, gt);
            xan_t9c_check_ret_tv(xan_t9c_last_expr(tail(tail(e))), rkind, al_at(br, 0), al_at(br, 1), al_at(br, 2), gtvs, gt, ctx)
        } else if (((hlc == "bind") || (hlc == "mv-let")) &&
            (n >= 4) &&
            al_truthy(&(xan_proper_list_p(head(tail(e)))))) {
            let ps = head(tail(e));
            let prod = nth(2, e);
            let vs = if (pairp(prod) && al_truthy(&(xan_proper_list_p(prod))) && al_eq(head(prod), sym("values"))) {
                tail(prod)
            } else {
                None
            };
            let base = xan_t9c_drop_params(ps, tvenv);
            let ntv = if vs.is_none() {
                xan_t9c_tvs_bind_all(ps, xan_t9c_tvs_of(prod, tvenv, gt), base)
            } else {
                xan_t9c_tvs_bind_vals(ps, vs, tvenv, base, gt)
            };
            xan_t9c_check_ret_tv(xan_t9c_last_expr(tail(tail(tail(e)))), rkind, ntv, xan_t9c_drop_params(ps, cenv), xan_t9c_add_locals(ps, locs), gtvs, gt, ctx)
        } else {
            let etvs = xan_t9c_tvs_of(e, tvenv, gt);
            if (etvs.is_none() && al_truthy(&(xan_t9c_expr_concrete_p(e, tvenv, cenv, locs, gt)))) {
                err
            } else {
                cons(true, None)
            }
        }
    }
}

/// Caller TVs of a generic's return expression `e`: a call to a plain def whose declared return type in `rmap`
/// is concrete (not `any`) produces that concrete type (its arguments were already audited by `xan-t9c-raw-check-expr`).
pub fn xan_t9c_ret_tvs_of(e: Val, tvenv: Val, locs: Val, gt: Val) -> Val {
    if (pairp(e) && al_truthy(&(xan_proper_list_p(e))) && symbolp(head(e)) && (!head(e).is_none())) {
        let hlc = xan_t9c_lc(head(e));
        let rty = al_map_get_or(xan_t9c_gt_rmap(gt), hlc, None);
        if ((!locs.contains_key(hlc)) &&
            xan_t9c_gt_pmap(gt).contains_key(hlc) &&
            (!rty.is_none()) &&
            (!al_truthy(&(xan_t9c_dynamic_ann_p(rty))))) {
            None
        } else {
            xan_t9c_tvs_of(e, tvenv, gt)
        }
    } else {
        xan_t9c_tvs_of(e, tvenv, gt)
    }
}

/// Pre-substitution type-variable check of one constrained generic before monomorphization: refuses typed let/bind
/// relabeling, concrete-parameter plain calls, and return values incompatible with declared return types.
pub fn xan_t9c_check_generic_raw(g: Val, gt: Val) -> Val {
    let gtvs = al_at(g, 2);
    let tvenv = xan_t9c_param_tvenv(al_at(g, 5), gtvs, HashMap::new());
    let cenv = xan_t9c_param_cenv(al_at(g, 5), gtvs, HashMap::new());
    let locs = xan_t9c_add_locals(al_at(g, 5), HashMap::new());
    let tail_2 = al_at(g, 6);
    let has_ret = if pairp(tail_2) {
        (if al_truthy(&(xan_arrow_sym_p(head(tail_2)))) { pairp(tail(tail_2)) } else { None })
    } else {
        None
    };
    let raw_ret = (if al_truthy(&(has_ret)) { head(tail(tail_2)) } else { None });
    let rest = (if al_truthy(&(has_ret)) { tail(tail(tail_2)) } else { tail_2 });
    let bexprs = xan_t9c_body_exprs(rest);
    let blast = xan_t9c_last_expr(bexprs);
    let gret = xan_t9c_gret(g, xan_t9c_gt_mts(gt));
    let ret_tvs = xan_t9c_ty_tvs((if gret.is_none() { raw_ret } else { gret }), gtvs, None);
    let ctx = concat("constrained generic ", (al_at(g, 1)).to_string());
    let vars = xat9_vars(gtvs, HashMap::new());
    let esigs = map_put(al_at(gt, 11), sym("__xat9_vars"), vars);
    let xctx = vec![esigs, vars];
    let xenv = xat9_bind_types(al_at(g, 5), None, HashMap::new(), esigs, vars);
    let shape_error = xat9_audit((al_at(g, 1)).to_string(), vars, al_at(g, 5), bexprs, raw_ret, al_at(gt, 11));
    let br = if al_truthy(&(shape_error)) {
        cons(None, concat("Unconstrained caller type variable: ", shape_error))
    } else {
        xan_t9c_raw_check_items(bexprs, tvenv, locs, xenv, xctx, gtvs, gt, ctx)
    };
    if head(br).is_none() {
        br
    } else {
        let exp_ret = (if al_truthy(&(has_ret)) { xat9_expand_ann(raw_ret, al_at(gt, 11), vars) } else { None });
        let btvs = (if blast.is_none() { None } else { xan_t9c_ret_tvs_of(blast, tvenv, locs, gt) });
        let rkind = if (al_truthy(&(has_ret)) &&
                (!ret_tvs.is_none()) &&
                (!al_truthy(&(xan_t9c_dynamic_ann_p(exp_ret))))) {
            xan_t9c_ret_tv_kind(exp_ret, gtvs)
        } else {
            None
        };
        if al_eq(exp_ret, sym("__xat9_budget_err")) {
            cons(None, "Type alias expansion size limit exceeded")
        } else if (al_truthy(&(has_ret)) &&
            (!al_truthy(&(xan_t9c_dynamic_ann_p(exp_ret)))) &&
            (!blast.is_none()) &&
            (!(al_truthy(&(xan_t9c_tvs_subset_p(btvs, ret_tvs))))) &&
            (!(al_truthy(&(xat9_slot_ok_p(exp_ret, blast, xenv, al_at(xctx, 0)))) &&
                (!(al_truthy(&(xan_t9c_fn_slot_p(exp_ret))) && al_truthy(&(xat9_tail_lambda_p(blast)))))))) {
            cons(None, concat("Unconstrained return value of caller type variable in ", ctx))
        } else if ((!rkind.is_none()) && pairp(bexprs)) {
            xan_t9c_check_ret_tv(blast, rkind, tvenv, cenv, locs, gtvs, gt, ctx)
        } else {
            cons(true, None)
        }
    }
}

/// Round 53/55/57 T9C soundness negative cases for alien-verify self-test (kept in shard under file/fn ratchet caps).
pub fn xan_st_t9c_r55_launder_srcs(sink: Val) -> Val {
    vec![
        concat(sink, " (trait (Ord2 a) (cmp2 ((x a) (k i64)) -> i64))", " (impl (Ord2 i64) (def cmp2 ((x i64) (k i64)) -> i64 k))", " (def (bad (b Sh)) ((x b)) -> i64 (cmp2 1 x)) (def top () -> i64 (bad 5))"),
        concat(sink, " (def (gk (a Ord)) ((x a) (k i64)) -> i64 (cmp x x))", " (def (bad (b Sh)) ((x b)) -> i64 (gk 1 x)) (def top () -> i64 (bad 5))"),
        concat(sink, " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (h x))", " (def top () -> i64 (bad 5))"),
        concat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (let (((u i64) x)) u))", " (def top () -> i64 (bad 5))"),
        concat(sink, " (def (bad (b Sh)) ((x b)) -> i64 x) (def top () -> i64 (bad 5))"),
        concat(sink, " (def (bad (b Sh)) ((x b) (c bool)) -> i64 (if c x 0)) (def top () -> i64 (bad 5 t))"),
        concat(sink, " (def (bad (b Sh)) ((x b)) -> b 0) (def top () -> i64 (bad 5))"),
        concat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (if (fx< x 1) 1 0)) (def top () -> i64 (bad 5))"),
        concat(sink, " (def (bad (b Sh)) ((x b)) -> b (progn 0)) (def top () -> i64 (bad 5))"),
        concat(sink, " (def (bad (b Sh)) ((x b)) -> b (fx+ 0 0)) (def top () -> i64 (bad 5))"),
        concat(sink, " (def (bad (b Sh)) ((x b)) -> (list b) (list 0)) (def top () -> i64 (len (bad 5)))"),
        concat(sink, " (def (bad (b Sh)) ((x b) (c bool)) -> b (if c x 0)) (def top () -> i64 (bad 5 t))"),
        concat(sink, " (module mm (export h) (def h ((v i64)) -> i64 v)) (import mm)", " (def (bad (b Sh)) ((x b)) -> i64 (progn (mm/h x) 0)) (def top () -> i64 (bad 5))"),
        concat(sink, " (module mm (export Pt make-Pt Pt-x) (struct Pt (x i64))) (import mm)", " (def (bad (b Sh)) ((x b)) -> i64 (progn (mm/make-Pt x) 0)) (def top () -> i64 (bad 5))"),
        concat(sink, " (def hf ((f (fn () i64))) -> i64 0)", " (def (bad (b Sh)) ((x b) (c bool)) -> i64 (hf (if c (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5 t))"),
        concat(sink, " (def hf ((f (fn (i64) i64))) -> i64 0)", " (def (bad (b Sh)) ((x b) (c bool)) -> i64 (hf (if c (lambda ((y b)) 0) (lambda ((y i64)) 0)))) (def top () -> i64 (bad 5 t))"),
        concat(sink, " (def (bad (b Sh)) ((x b) (c bool)) -> (fn () b) (lambda () (if c x 0)))", " (def top () -> i64 (progn (bad 5 t) 0))"),
        concat(sink, " (def (bad (b Sh)) ((x b) (k i64)) -> b (case k (1 x))) (def top () -> i64 (bad 5 1))"),
        concat(sink, " (def (bad (b Sh)) ((x b)) -> i64 (progn (list-head-or x 0) 0)) (def top () -> i64 (bad 5))"),
        concat(sink, " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((u any) x)) (h u))) (def top () -> i64 (bad 5))"),
        concat(sink, " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((u (? any)) x)) (h u))) (def top () -> i64 (bad 5))"),
        concat(sink, " (type AnyT any) (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((u AnyT) x)) (h u))) (def top () -> i64 (bad 5))"),
        concat(sink, " (def (bad (b Sh)) ((x b)) -> b (let (((u any) 0)) u)) (def top () -> i64 (bad 5))"),
        concat(sink, " (def hlf ((fs (list (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hlf (list (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5))"),
        concat(sink, " (def hvf ((fs (vec (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hvf (vec (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5))"),
        concat(sink, " (def htf ((p (tuple (fn () i64) (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (htf (vec (lambda () x) (lambda () 0)))) (def top () -> i64 (bad 5))"),
        concat(sink, " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b) (m (map str any))) -> i64 (hli (append (list x) (get m \"k\")))) (def top ((m (map str any))) -> i64 (bad 5 m))"),
        concat(sink, " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b) (m (map str any))) -> i64 (hli (append (list 0) (get m \"k\") (list x)))) (def top ((m (map str any))) -> i64 (bad 5 m))"),
        concat(sink, " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b) (tp (tuple i64 str))) -> i64 (hli (list x (vec-ref tp 0)))) (def top ((tp (tuple i64 str))) -> i64 (bad 5 tp))"),
        concat(sink, " (def (bad (b Sh)) ((x b) (tp (tuple i64 str))) -> (list i64) (list x (vec-ref tp 0))) (def top ((tp (tuple i64 str))) -> i64 (len (bad 5 tp)))"),
        concat(sink, " (def hlf ((fs (list (fn () i64)))) -> i64 0) (def (bad (b Sh)) ((x b) (tp (tuple (fn () i64) str))) -> i64 (hlf (list (lambda () x) (vec-ref tp 0)))) (def top ((tp (tuple (fn () i64) str))) -> i64 (bad 5 tp))"),
        concat(sink, " (def hvi ((xs (vec i64))) -> i64 0) (def (bad (b Sh)) ((x b) (tp (tuple i64 str))) -> i64 (hvi (vec x (vec-ref tp 0)))) (def top ((tp (tuple i64 str))) -> i64 (bad 5 tp))"),
        concat(sink, " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hli (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (append (list x) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)) (list 0)))) (def top () -> i64 (bad 5))"),
        concat(sink, " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64 (let (((tp (tuple b i64)) (vec x 0))) (h (vec-get-or tp 0 0)))) (def top () -> i64 (bad 5))"),
        concat(sink, " (def hli ((xs (list i64))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (hli (cons ((lambda (z) z) x) (list 0)))) (def top () -> i64 (bad 5))"),
        concat(sink, " (def hm ((m (map str i64))) -> i64 0) (def (bad (b Sh)) ((x b)) -> i64 (let* ((m (map)) (m2 (put m \"k\" x))) (hm m))) (def top () -> i64 (bad 5))")
    ]
}

/// Round 63 (Opus R62 LOW-1) alias-bomb DoS test source for alien-verify self-test.
pub fn xan_st_t9c_r63_bomb_srcs(sink: Val) -> Val {
    vec![concat(sink, " (type (D0 a) (pair a a)) (type (D1 a) (D0 (D0 a))) (type (D2 a) (D1 (D1 a)))", " (type (D3 a) (D2 (D2 a))) (type (D4 a) (D3 (D3 a))) (type (D5 a) (D4 (D4 a)))", " (def (bad (b Sh)) ((x b) (y (D5 i64))) -> i64 0) (def top () -> i64 0)")]
}

/// Round 65 (Opus R64 LOW-1) nested generic call-substitution and let*-cons bomb DoS sources for alien-verify self-test.
pub fn xan_st_t9c_r65_callsub_bomb_srcs(sink: Val) -> Val {
    vec![
        concat(sink, " (def (dup a) ((v a)) -> (pair a a) (cons v v)) (def h ((v i64)) -> i64 v)", " (def (bad (b Sh)) ((x b)) -> i64 (h (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup 1)))))))))))))))) (def top () -> i64 0)"),
        concat(sink, " (def (dup a) ((v a)) -> (pair a a) (cons v v)) (def h ((v i64)) -> i64 v)", " (def (bad (b Sh)) ((x b)) -> i64 (h (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup (dup x)))))))))))))))) (def top () -> i64 0)"),
        concat(sink, " (def h ((v i64)) -> i64 v) (def (bad (b Sh)) ((x b)) -> i64", " (let* ((x0 x) (x1 (cons x0 x0)) (x2 (cons x1 x1)) (x3 (cons x2 x2)) (x4 (cons x3 x3))", " (x5 (cons x4 x4)) (x6 (cons x5 x5)) (x7 (cons x6 x6)) (x8 (cons x7 x7)) (x9 (cons x8 x8))", " (x10 (cons x9 x9)) (x11 (cons x10 x10)) (x12 (cons x11 x11))) (h x12))) (def top () -> i64 0)")
    ]
}

/// Round 55/57/63/65 T9C positive controls for alien-verify self-test (gradual joins, narrowing, T12 refinement alias).
pub fn xan_st_t9c_r55_ok_srcs(sink: Val) -> Val {
    vec![
        concat(sink, " (def h ((v i64)) -> i64 v)", " (def (good (b Sh)) ((x b) (c bool)) -> i64 (h (if c x 0))) (def top () -> i64 (good 5 t))"),
        concat(sink, " (def h ((v i64)) -> i64 v)", " (def (good (b Sh)) ((x b) (c bool)) -> i64 (h (cond (c x) (t 0)))) (def top () -> i64 (good 5 t))"),
        concat(sink, " (def h ((v i64)) -> i64 v)", " (def (good (b Sh)) ((x b) (k i64)) -> i64 (h (case k (1 x) (else 0)))) (def top () -> i64 (good 5 1))"),
        concat(sink, " (def h ((v i64)) -> i64 v)", " (def (good (b Sh)) ((x b) (c bool) (d bool)) -> i64 (h (if c x (if d x 0)))) (def top () -> i64 (good 5 t t))"),
        concat(sink, " (def hf ((f (fn () i64))) -> i64 0)", " (def (good (b Sh)) ((x b) (c bool)) -> i64 (let ((f (if c (lambda () x) (lambda () 0)))) (hf f))) (def top () -> i64 (good 5 t))"),
        concat(sink, " (def (good (b Sh)) ((x b) (c bool)) -> b (let (((u (or b str)) (if c x \"s\"))) (if (stringp u) x u)))", " (def top () -> i64 (good 5 t))"),
        concat(sink, " (type Pz (i64 b (> b 0))) (def h ((v Pz)) -> i64 v)", " (def (good (b Sh)) ((x b)) -> i64 (h 1)) (def top () -> i64 (good 5))"),
        concat(sink, " (def h ((v i64)) -> i64 v) (def (good (b Sh)) ((x b) (c bool)) -> i64 (let (((u any) (if c x 0))) (h u))) (def top () -> i64 (good 5 t))"),
        concat(sink, " (def (good (b Sh)) ((x b)) -> (list (list i64)) (list (list x) (list 0))) (def top () -> i64 (len (good 5)))"),
        concat(sink, " (def (good (b Sh)) ((x b) (c bool)) -> i64 (let (((f (fn () i64)) (with-arena (if c (lambda () x) (lambda () 0))))) 0)) (def top () -> i64 (good 5 t))"),
        concat(sink, " (def hli ((xs (list i64))) -> i64 0) (def (good (b Sh)) ((x b)) -> i64 (hli (list x (mod 5 2)))) (def top () -> i64 (good 5))")
    ]
}

