// [Alien pure view (rust) | 129 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Expands type aliases in one type expression with a shared step/node budget, rejecting cycles, arity errors, and DoS blowups.
pub fn xal_ta_expand_type_budget(ty: Val, taenv: Val, subst: Val, active: Val, depth: Val, budget: Val) -> Val {
    let amap = (if pairp(taenv) { head(taenv) } else { taenv });
    let tmap = (if pairp(taenv) { tail(taenv) } else { None });
    if (budget <= 0) {
        cons(None, "Type error: type alias expansion limit exceeded")
    } else if (depth <= 0) {
        cons(None, "Type error: type alias expansion depth exceeded")
    } else if ty.is_none() {
        cons(true, cons(None, al_wrap((budget - 1))))
    } else if symbolp(ty) {
        let b1 = al_wrap((budget - 1));
        if ((!subst.is_none()) && subst.contains_key(ty)) {
            let val = subst.get(ty);
            let b2 = xal_ta_charge_size(vec![val], b1);
            if (b2 < 0) {
                cons(None, "Type error: type alias expansion limit exceeded")
            } else {
                cons(true, cons(val, b2))
            }
        } else if ((!amap.is_none()) && amap.contains_key(ty)) {
            let arec = amap.get(ty);
            let atps = al_at(arec, 1);
            let atarget = al_at(arec, 2);
            if (!atps.is_none()) {
                cons(
                    None,
                    concat("Type error: type alias ", ty.to_string(), " expects ", xal_proper_list_len(atps).to_string(), " type arguments, got 0")
                )
            } else if active.contains_key(ty) {
                cons(None, concat("Type error: cyclic type alias involving ", ty.to_string()))
            } else {
                xal_ta_expand_type_budget(atarget, taenv, HashMap::new(), map_put(active, ty, true), al_wrap((depth - 1)), b1)
            }
        } else {
            cons(true, cons(ty, b1))
        }
    } else if (pairp(ty) &&
        al_truthy(&(xal_proper_list_p(ty))) &&
        symbolp(head(ty)) &&
        (!head(ty).is_none()) &&
        (!(al_truthy(&(xaln_tag_p(ty, true)))))) {
        let hd = head(ty);
        let args = tail(ty);
        let n = xal_proper_list_len(args);
        let s = xal_unbang_type_str(hd);
        let b1 = al_wrap((budget - 1));
        if (al_eq(hd, sym("quote")) || al_truthy(&(xal_t18_ctr_type_p(ty)))) {
            cons(true, cons(ty, b1))
        } else if al_truthy(&(xal_t14_ref_type_p(ty))) {
            xal_let_ok(
                (er(xal_ta_expand_type_budget(head(tail(ty)), taenv, subst, active, depth, b1)))(),
                cons(true, cons(cons(hd, cons(head(er), tail(tail(ty)))), tail(er)))
            )
        } else if (s == "?") {
            if (!(n == 1)) {
                cons(None, concat("Type error: nullable type ? expects 1 type argument, got ", n.to_string()))
            } else {
                xal_let_ok(
                    (er(xal_ta_expand_type_budget(head(args), taenv, subst, active, depth, b1)))(),
                    cons(true, cons(xal_ta_make_opt(head(er)), tail(er)))
                )
            }
        } else if (s == "pid") {
            if (!(n == 1)) {
                cons(None, concat("Type error: pid type expects 1 type argument, got ", n.to_string()))
            } else {
                xal_let_ok(
                    (er(xal_ta_expand_type_budget(head(args), taenv, subst, active, depth, b1)))(),
                    cons(true, cons(vec![sym("pid"), head(er)], tail(er)))
                )
            }
        } else if (s == "or") {
            if (n < 2) {
                cons(
                    None,
                    concat("Type error: union type or expects at least 2 type arguments, got ", n.to_string())
                )
            } else {
                xal_let_ok(
                    (eargs(xal_ta_expand_type_list_budget(args, taenv, subst, active, depth, b1, None)))(flat(xal_ta_flatten_or(head(eargs), None, None))),
                    {
                        let has_nil = head(flat);
                        let mems = tail(flat);
                        if mems.is_none() {
                            cons(None, "Type error: union type or cannot contain only nil")
                        } else if al_truthy(&(has_nil)) {
                            if tail(mems).is_none() {
                                cons(true, cons(xal_ta_make_opt(head(mems)), tail(eargs)))
                            } else {
                                cons(true, cons(vec![sym("?"), cons(sym("or"), mems)], tail(eargs)))
                            }
                        } else if tail(mems).is_none() {
                            cons(true, cons(head(mems), tail(eargs)))
                        } else {
                            cons(true, cons(cons(sym("or"), mems), tail(eargs)))
                        }
                    }
                )
            }
        } else if (s == "tuple") {
            if (n < 1) {
                cons(None, "Type error: tuple type expects at least 1 type argument")
            } else {
                xal_let_ok(
                    (eargs(xal_ta_expand_type_list_budget(args, taenv, subst, active, depth, b1, None)))(),
                    cons(true, cons(cons(hd, head(eargs)), tail(eargs)))
                )
            }
        } else if (s == "values") {
            if (n < 1) {
                cons(None, "Type error: values type expects at least 1 type argument")
            } else {
                xal_let_ok(
                    (eargs(xal_ta_expand_type_list_budget(args, taenv, subst, active, depth, b1, None)))(),
                    cons(true, cons(cons(hd, head(eargs)), tail(eargs)))
                )
            }
        } else if (s == "future") {
            if (!(n == 1)) {
                cons(None, concat("Type error: future type expects 1 type argument, got ", n.to_string()))
            } else {
                xal_let_ok(
                    (er(xal_ta_expand_type_budget(head(args), taenv, subst, active, depth, b1)))(),
                    cons(true, cons(vec![hd, head(er)], tail(er)))
                )
            }
        } else if ((s == "fn") || (s == "function")) {
            if (((n == 2) || (n == 3)) && al_truthy(&(xal_proper_list_p(head(args))))) {
                xal_let_ok(
                    (ep(xal_ta_expand_type_list_budget(head(args), taenv, subst, active, depth, b1, None)))(er(xal_ta_expand_type_budget(head(tail(args)), taenv, subst, active, depth, tail(ep)))),
                    if (n == 2) {
                        cons(true, cons(vec![hd, head(ep), head(er)], tail(er)))
                    } else {
                        {
                            let se = xal_ta_subst_eff(nth(2, args), subst);
                            let b2 = xal_ta_charge_size(vec![se], tail(er));
                            if (b2 < 0) {
                                cons(None, "Type error: type alias expansion limit exceeded")
                            } else {
                                cons(true, cons(vec![hd, head(ep), head(er), se], b2))
                            }
                        }
                    }
                )
            } else {
                cons(None, concat("Type error: malformed function type ", format_sexp(ty)))
            }
        } else if ((!subst.is_none()) && subst.contains_key(hd)) {
            cons(None, concat("Type error: type parameter ", hd.to_string(), " cannot take type arguments"))
        } else if ((!amap.is_none()) && amap.contains_key(hd)) {
            let arec = amap.get(hd);
            let atps = al_at(arec, 1);
            let atarget = al_at(arec, 2);
            let expected = xal_proper_list_len(atps);
            if (expected == 0) {
                cons(None, concat("Type error: type alias ", hd.to_string(), " takes no type arguments"))
            } else if (!(n == expected)) {
                cons(
                    None,
                    concat("Type error: type alias ", hd.to_string(), " expects ", expected.to_string(), " type arguments, got ", n.to_string())
                )
            } else if active.contains_key(hd) {
                cons(None, concat("Type error: cyclic type alias involving ", hd.to_string()))
            } else {
                xal_let_ok(
                    (eargs(
                        xal_ta_expand_app_args_budget(
                            args,
                            xal_tmap_entry_from_params(atps),
                            taenv,
                            subst,
                            active,
                            al_wrap((depth - 1)),
                            b1,
                            None
                        )
                    ))(),
                    {
                        let subst2 = xal_ta_bind_subst(atps, head(eargs), HashMap::new());
                        xal_ta_expand_type_budget(atarget, taenv, subst2, map_put(active, hd, true), al_wrap((depth - 1)), tail(eargs))
                    }
                )
            }
        } else {
            let ent = (if tmap.is_none() { None } else { tmap.get(hd) });
            if (pairp(ent) && (n == xal_proper_list_len(ent))) {
                xal_let_ok(
                    (eargs(xal_ta_expand_app_args_budget(args, ent, taenv, subst, active, depth, b1, None)))(),
                    cons(true, cons(cons(hd, xal_t14_store_adt_args(hd, head(eargs), amap)), tail(eargs)))
                )
            } else {
                xal_let_ok(
                    (eargs(xal_ta_expand_type_list_budget(args, taenv, subst, active, depth, b1, None)))(),
                    cons(true, cons(cons(hd, head(eargs)), tail(eargs)))
                )
            }
        }
    } else {
        cons(true, cons(ty, al_wrap((budget - 1))))
    }
}

/// Expands type aliases in one type expression under a fresh 4096-node expansion budget.
pub fn xal_ta_expand_type(ty: Val, amap: Val, subst: Val, active: Val, depth: Val) -> Val {
    xal_let_ok(
        (r(xal_ta_expand_type_budget(ty, amap, subst, active, depth, 4096)))(),
        cons(true, head(r))
    )
}

/// Expands type aliases across parameter annotations and refinement predicates of a function or lambda header.
pub fn xal_ta_expand_params(ps: Val, amap: Val, subst: Val, depth: Val, acc: Val) -> Val {
    if ps.is_none() {
        cons(true, reverse(acc))
    } else if (!pairp(ps)) {
        cons(true, xal_append_fast(reverse(acc), ps))
    } else {
        let p = head(ps);
        if (pairp(p) &&
            al_truthy(&(xal_proper_list_p(p))) &&
            (xal_proper_list_len(p) == 2) &&
            symbolp(head(p))) {
            xal_let_ok(
                (et(xal_ta_expand_type(head(tail(p)), amap, subst, HashMap::new(), depth)))(),
                xal_ta_expand_params(tail(ps), amap, subst, depth, cons(vec![head(p), et], acc))
            )
        } else if (pairp(p) &&
            al_truthy(&(xal_proper_list_p(p))) &&
            (xal_proper_list_len(p) == 3) &&
            symbolp(head(p))) {
            xal_let_ok(
                (et(xal_ta_expand_type(head(tail(p)), amap, subst, HashMap::new(), depth)))(ep(xal_ta_expand_expr(nth(2, p), amap, subst, depth))),
                xal_ta_expand_params(tail(ps), amap, subst, depth, cons(vec![head(p), et, ep], acc))
            )
        } else {
            xal_ta_expand_params(tail(ps), amap, subst, depth, cons(p, acc))
        }
    }
}

/// Expands type aliases inside typed `let`/`let*`/`par-let` bindings and their initializer expressions.
pub fn xal_ta_expand_let_binds(bnds: Val, amap: Val, subst: Val, depth: Val, acc: Val) -> Val {
    if bnds.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(bnds);
        if (pairp(b) && al_truthy(&(xal_proper_list_p(b))) && (xal_proper_list_len(b) == 2)) {
            let lhs = head(b);
            let rhs = head(tail(b));
            xal_let_ok(
                (elhs(
                    if (pairp(lhs) &&
                            al_truthy(&(xal_proper_list_p(lhs))) &&
                            (xal_proper_list_len(lhs) == 2) &&
                            symbolp(head(lhs))) {
                        xal_let_ok(
                            (et(xal_ta_expand_type(head(tail(lhs)), amap, subst, HashMap::new(), depth)))(),
                            cons(true, vec![head(lhs), et])
                        )
                    } else {
                        cons(true, lhs)
                    }
                ))(erhs(xal_ta_expand_expr(rhs, amap, subst, depth))),
                xal_ta_expand_let_binds(tail(bnds), amap, subst, depth, cons(vec![elhs, erhs], acc))
            )
        } else {
            xal_ta_expand_let_binds(tail(bnds), amap, subst, depth, cons(b, acc))
        }
    }
}

/// Expands type aliases inside typed `bind`/`mv-let` binder lists while leaving bare variable symbols intact.
pub fn xal_ta_expand_mv_binders(bnds: Val, amap: Val, subst: Val, depth: Val, acc: Val) -> Val {
    if bnds.is_none() {
        cons(true, reverse(acc))
    } else {
        let b = head(bnds);
        if (pairp(b) &&
            al_truthy(&(xal_proper_list_p(b))) &&
            (xal_proper_list_len(b) == 2) &&
            symbolp(head(b))) {
            xal_let_ok(
                (et(xal_ta_expand_type(head(tail(b)), amap, subst, HashMap::new(), depth)))(),
                xal_ta_expand_mv_binders(tail(bnds), amap, subst, depth, cons(vec![head(b), et], acc))
            )
        } else {
            xal_ta_expand_mv_binders(tail(bnds), amap, subst, depth, cons(b, acc))
        }
    }
}

/// Expands type annotations nested inside `cond` clause tests and bodies.
pub fn xal_ta_expand_cond_cls(cls: Val, amap: Val, subst: Val, depth: Val, acc: Val) -> Val {
    if cls.is_none() {
        cons(true, reverse(acc))
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xal_proper_list_p(cl)))) {
            xal_let_ok(
                (ecl(xal_ta_expand_expr_list(cl, amap, subst, depth, None)))(),
                xal_ta_expand_cond_cls(tail(cls), amap, subst, depth, cons(ecl, acc))
            )
        } else {
            xal_ta_expand_cond_cls(tail(cls), amap, subst, depth, cons(cl, acc))
        }
    }
}

/// Expands type annotations nested inside `case` clause bodies while leaving datum keys intact.
pub fn xal_ta_expand_case_cls(cls: Val, amap: Val, subst: Val, depth: Val, acc: Val) -> Val {
    if cls.is_none() {
        cons(true, reverse(acc))
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xal_proper_list_p(cl))) && pairp(tail(cl))) {
            xal_let_ok(
                (eb(xal_ta_expand_expr_list(tail(cl), amap, subst, depth, None)))(),
                xal_ta_expand_case_cls(tail(cls), amap, subst, depth, cons(cons(head(cl), eb), acc))
            )
        } else {
            xal_ta_expand_case_cls(tail(cls), amap, subst, depth, cons(cl, acc))
        }
    }
}

/// Expands type annotations nested inside `match` `:when` guards and arm bodies while preserving patterns.
pub fn xal_ta_expand_match_cls(cls: Val, amap: Val, subst: Val, depth: Val, acc: Val) -> Val {
    if cls.is_none() {
        cons(true, reverse(acc))
    } else {
        let cl = head(cls);
        let sr = xal_split_match_clause(cl);
        if (al_at(sr, 0)).is_none() {
            xal_ta_expand_match_cls(tail(cls), amap, subst, depth, cons(cl, acc))
        } else {
            let pat = al_at(sr, 1);
            let hasg = al_at(sr, 2);
            let guard = al_at(sr, 3);
            let body = al_at(sr, 4);
            xal_let_ok(
                (eg(
                    if al_truthy(&(hasg)) {
                        xal_ta_expand_expr(guard, amap, subst, depth)
                    } else {
                        cons(true, None)
                    }
                ))(eb(xal_ta_expand_expr_list(body, amap, subst, depth, None))),
                {
                    let ncl = (if al_truthy(&(hasg)) { cons(pat, cons(sym(":when"), cons(eg, eb))) } else { cons(pat, eb) });
                    xal_ta_expand_match_cls(tail(cls), amap, subst, depth, cons(ncl, acc))
                }
            )
        }
    }
}

/// Expands type aliases across a list of expressions.
pub fn xal_ta_expand_expr_list(xs: Val, amap: Val, subst: Val, depth: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(true, reverse(acc))
    } else {
        xal_let_ok(
            (ex(xal_ta_expand_expr(head(xs), amap, subst, depth)))(),
            xal_ta_expand_expr_list(tail(xs), amap, subst, depth, cons(ex, acc))
        )
    }
}

/// Recursively expands type aliases inside typed `let`/`lambda` annotations within an expression without altering quoted datums.
pub fn xal_ta_expand_expr(expr: Val, amap: Val, subst: Val, depth: Val) -> Val {
    if ((!pairp(expr)) || (!al_truthy(&(xal_proper_list_p(expr))))) {
        cons(true, expr)
    } else if (!symbolp(head(expr))) {
        xal_ta_expand_expr_list(expr, amap, subst, depth, None)
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit"))) {
            cons(true, expr)
        } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("let*")) || al_eq(hd, sym("par-let"))) &&
            pairp(args) &&
            al_truthy(&(xal_proper_list_p(head(args))))) {
            xal_let_ok(
                (eb(xal_ta_expand_let_binds(head(args), amap, subst, depth, None)))(ebd(xal_ta_expand_expr_list(tail(args), amap, subst, depth, None))),
                cons(true, cons(hd, cons(eb, ebd)))
            )
        } else if ((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) && pairp(args) && pairp(tail(args))) {
            xal_let_ok(
                (eb(
                    if al_truthy(&(xal_proper_list_p(head(args)))) {
                        xal_ta_expand_mv_binders(head(args), amap, subst, depth, None)
                    } else {
                        cons(true, head(args))
                    }
                ))(
                    ep(xal_ta_expand_expr(head(tail(args)), amap, subst, depth)),
                    ebd(xal_ta_expand_expr_list(tail(tail(args)), amap, subst, depth, None))
                ),
                cons(true, cons(hd, cons(eb, cons(ep, ebd))))
            )
        } else if (al_eq(hd, sym("lambda")) && pairp(args) && al_truthy(&(xal_proper_list_p(head(args))))) {
            xal_let_ok(
                (ep(xal_ta_expand_params(head(args), amap, subst, depth, None)))(),
                {
                    let rest = tail(args);
                    if (pairp(rest) &&
                        al_truthy(&(xal_arrow_sym_p(head(rest)))) &&
                        pairp(tail(rest)) &&
                        pairp(tail(tail(rest)))) {
                        xal_let_ok(
                            (ert(xal_ta_expand_type(head(tail(rest)), amap, subst, HashMap::new(), depth)))(ebd(xal_ta_expand_expr_list(tail(tail(rest)), amap, subst, depth, None))),
                            cons(true, cons(hd, cons(ep, cons(head(rest), cons(ert, ebd)))))
                        )
                    } else {
                        xal_let_ok(
                            (ebd(xal_ta_expand_expr_list(rest, amap, subst, depth, None)))(),
                            cons(true, cons(hd, cons(ep, ebd)))
                        )
                    }
                }
            )
        } else if al_eq(hd, sym("cond")) {
            xal_let_ok((ec(xal_ta_expand_cond_cls(args, amap, subst, depth, None)))(), cons(true, cons(hd, ec)))
        } else if (al_eq(hd, sym("case")) && pairp(args)) {
            xal_let_ok(
                (es(xal_ta_expand_expr(head(args), amap, subst, depth)))(ec(xal_ta_expand_case_cls(tail(args), amap, subst, depth, None))),
                cons(true, cons(hd, cons(es, ec)))
            )
        } else if (al_eq(hd, sym("match")) && pairp(args)) {
            xal_let_ok(
                (es(xal_ta_expand_expr(head(args), amap, subst, depth)))(ec(xal_ta_expand_match_cls(tail(args), amap, subst, depth, None))),
                cons(true, cons(hd, cons(es, ec)))
            )
        } else {
            xal_let_ok(
                (ea(xal_ta_expand_expr_list(args, amap, subst, depth, None)))(),
                cons(true, cons(hd, ea))
            )
        }
    }
}

/// Expands type aliases across field type annotations of a `struct` or `data` variant.
pub fn xal_ta_expand_struct_fields(fields: Val, amap: Val, subst: Val, depth: Val, acc: Val) -> Val {
    if fields.is_none() {
        cons(true, reverse(acc))
    } else {
        let fld = head(fields);
        if (pairp(fld) &&
            al_truthy(&(xal_proper_list_p(fld))) &&
            (xal_proper_list_len(fld) == 2) &&
            symbolp(head(fld))) {
            xal_let_ok(
                (et(xal_ta_expand_type(head(tail(fld)), amap, subst, HashMap::new(), depth)))(),
                xal_ta_expand_struct_fields(tail(fields), amap, subst, depth, cons(vec![head(fld), et], acc))
            )
        } else {
            xal_ta_expand_struct_fields(tail(fields), amap, subst, depth, cons(fld, acc))
        }
    }
}

/// Expands type aliases across all variant field types of a `data` declaration.
pub fn xal_ta_expand_data_vars(vs: Val, amap: Val, subst: Val, depth: Val, acc: Val) -> Val {
    if vs.is_none() {
        cons(true, reverse(acc))
    } else {
        let v = head(vs);
        if (pairp(v) && al_truthy(&(xal_proper_list_p(v))) && symbolp(head(v))) {
            xal_let_ok(
                (ef(xal_ta_expand_struct_fields(tail(v), amap, subst, depth, None)))(),
                xal_ta_expand_data_vars(tail(vs), amap, subst, depth, cons(cons(head(v), ef), acc))
            )
        } else {
            xal_ta_expand_data_vars(tail(vs), amap, subst, depth, cons(v, acc))
        }
    }
}

/// Pre-scans top-level forms to validate `def`/`type` headers and index type aliases, `struct`/`data` param kinds, and Wave 1 tparams.
pub fn xal_ta_collect_loop(forms: Val, amap: Val, aorder: Val, base_tmap: Val, all_tmap: Val, sd_tparams: Val) -> Val {
    if forms.is_none() {
        cons(
            true,
            vec![amap, reverse(aorder), base_tmap, all_tmap, xal_tmap_with_tparams(all_tmap, sd_tparams)]
        )
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && (!head(f).is_none())) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "type") {
                if (!(al_truthy(&(xal_proper_list_p(f))) && (xal_proper_list_len(f) == 3))) {
                    cons(
                        None,
                        "Type error: malformed type alias (expected (type Name Target) or (type (Name tp1 ...) Target))"
                    )
                } else {
                    xal_let_ok(
                        hr(xal_parse_type_alias_header_checked(head(tail(f))))(),
                        {
                            let aname = al_at(hr, 0);
                            let all_ps = al_at(hr, 1);
                            let vtps = al_at(hr, 2);
                            let eps = al_at(hr, 3);
                            let ar = xal_tmap_entry_from_params(all_ps);
                            if amap.contains_key(aname) {
                                cons(None, concat("Type error: duplicate type alias ", aname.to_string()))
                            } else if base_tmap.contains_key(aname) {
                                cons(None, concat("Type error: type alias ", aname.to_string(), " conflicts with type declaration"))
                            } else {
                                xal_ta_collect_loop(tail(forms), map_put(amap, aname, vec![aname, all_ps, nth(2, f), vtps, eps]), cons(aname, aorder), base_tmap, map_put(all_tmap, aname, ar), sd_tparams)
                            }
                        }
                    )
                }
            } else if ((hn == "struct") || (hn == "defstruct") || (hn == "data")) {
                if (al_truthy(&(xal_proper_list_p(f))) && (xal_proper_list_len(f) >= 2)) {
                    let hdr = xal_parse_type_header(head(tail(f)));
                    if hdr.is_none() {
                        cons(None, concat("Type error: invalid ", hn, " header ", format_sexp(head(tail(f)))))
                    } else {
                        let tn = al_at(hdr, 0);
                        let tps = al_at(hdr, 2);
                        let ar = xal_tmap_entry_from_params(al_at(hdr, 1));
                        if amap.contains_key(tn) {
                            cons(None, concat("Type error: type alias ", tn.to_string(), " conflicts with type declaration"))
                        } else {
                            xal_ta_collect_loop(tail(forms), amap, aorder, map_put(base_tmap, tn, ar), map_put(all_tmap, tn, ar), xal_rev_append(tps, sd_tparams))
                        }
                    }
                } else {
                    xal_ta_collect_loop(tail(forms), amap, aorder, base_tmap, all_tmap, sd_tparams)
                }
            } else if ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) {
                if (al_truthy(&(xal_proper_list_p(f))) && (xal_proper_list_len(f) >= 2)) {
                    xal_let_ok(
                        _hr(xal_parse_defun_header_checked(head(tail(f))))(),
                        xal_ta_collect_loop(tail(forms), amap, aorder, base_tmap, all_tmap, sd_tparams)
                    )
                } else {
                    xal_ta_collect_loop(tail(forms), amap, aorder, base_tmap, all_tmap, sd_tparams)
                }
            } else {
                xal_ta_collect_loop(tail(forms), amap, aorder, base_tmap, all_tmap, sd_tparams)
            }
        } else {
            xal_ta_collect_loop(tail(forms), amap, aorder, base_tmap, all_tmap, sd_tparams)
        }
    }
}

/// Validates every declared type alias for direct/mutual cycles, arity errors, undeclared effect vars, and well-formed expanded targets.
pub fn xal_ta_validate_all(aorder: Val, amap: Val, base_tmap: Val, all_tmap: Val) -> Val {
    if aorder.is_none() {
        cons(true, None)
    } else {
        let aname = head(aorder);
        let arec = amap.get(aname);
        let all_ps = al_at(arec, 1);
        let atarget = al_at(arec, 2);
        let vtps = al_at(arec, 3);
        let eps = al_at(arec, 4);
        let epset = (if eps.is_none() { None } else { xal_mod_str_list_to_map(eps, HashMap::new()) });
        let id_subst = xal_ta_id_subst(all_ps, HashMap::new());
        let taenv = cons(amap, all_tmap);
        xal_let_ok(
            (et(xal_ta_expand_type(atarget, taenv, id_subst, map_put(HashMap::new(), aname, true), 64)))(),
            if ((!et.is_none()) &&
                    (!(al_eq(et, true))) &&
                    (!(al_eq(et, sym("_")))) &&
                    al_truthy(&(xal_type_expr_p_with_eff(et, xal_tmap_with_tparams(base_tmap, vtps), epset, true, None)))) {
                xal_ta_validate_all(tail(aorder), amap, base_tmap, all_tmap)
            } else {
                cons(None, concat("Type error: invalid target type in type alias ", aname.to_string()))
            }
        )
    }
}

/// Rewrites all top-level declarations and expressions with type aliases expanded, dropping `(type ...)` forms.
pub fn xal_ta_rw_forms_loop(forms: Val, amap: Val, all_tmap: Val, wave1_tmap: Val, acc: Val) -> Val {
    if forms.is_none() {
        cons(true, reverse(acc))
    } else {
        let f = head(forms);
        let taenv = cons(amap, all_tmap);
        if (pairp(f) && al_truthy(&(xal_proper_list_p(f))) && symbolp(head(f)) && (!head(f).is_none())) {
            let hn = string_downcase(head(f).to_string());
            if (hn == "type") {
                xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, acc)
            } else if (hn == "export") {
                xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(f, acc))
            } else if ((hn == "struct") || (hn == "defstruct")) {
                let hdr = (if pairp(tail(f)) { xal_parse_type_header(head(tail(f))) } else { None });
                if hdr.is_none() {
                    xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(f, acc))
                } else {
                    let all_ps = al_at(hdr, 1);
                    let tparams = al_at(hdr, 2);
                    let subst = xal_ta_id_subst(all_ps, HashMap::new());
                    let fields = xal_defstruct_raw_fields_with(tail(tail(f)), all_tmap, tparams);
                    xal_let_ok(
                        (ef(xal_ta_expand_struct_fields(fields, taenv, subst, 64, None)))(),
                        {
                            let nf = if (pairp(ef) && tail(ef).is_none() && pairp(head(ef))) {
                                vec![head(f), head(tail(f)), ef]
                            } else {
                                cons(head(f), cons(head(tail(f)), ef))
                            };
                            xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(nf, acc))
                        }
                    )
                }
            } else if (hn == "data") {
                let hdr = (if pairp(tail(f)) { xal_parse_type_header(head(tail(f))) } else { None });
                if hdr.is_none() {
                    xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(f, acc))
                } else {
                    let subst = xal_ta_id_subst(al_at(hdr, 1), HashMap::new());
                    xal_let_ok(
                        (ev(xal_ta_expand_data_vars(tail(tail(f)), taenv, subst, 64, None)))(),
                        xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(cons(sym("data"), cons(head(tail(f)), ev)), acc))
                    )
                }
            } else if ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) {
                if ((xal_proper_list_len(f) < 4) || (!(al_truthy(&(xal_proper_list_p(nth(2, f))))))) {
                    xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(f, acc))
                } else {
                    xal_let_ok(
                        hr(xal_parse_defun_header_checked(head(tail(f))))(),
                        {
                            let tparams = al_at(hr, 1);
                            let eparams = al_at(hr, 2);
                            let epset = (if eparams.is_none() { None } else { xal_mod_str_list_to_map(eparams, HashMap::new()) });
                            let subst = xal_ta_id_subst(xal_append_fast(tparams, eparams), HashMap::new());
                            let tmap_fn = (if tparams.is_none() { wave1_tmap } else { xal_tmap_with_tparams(all_tmap, tparams) });
                            let res_is_tp = xal_tparams_has_name_p(tparams, "result");
                            xal_let_ok(
                                (ep(xal_ta_expand_params(nth(2, f), taenv, subst, 64, None)))(),
                                {
                                    let sig = xal_mod_split_defun_sig(tail(tail(tail(f))));
                                    let hasret = al_at(sig, 0);
                                    let hascap = al_at(sig, 2);
                                    let rawcap = al_at(sig, 3);
                                    xal_let_ok(
                                        (er(
                                            if al_truthy(&(hasret)) {
                                                {
                                                    let rr = xal_split_ret_refinement_in(al_at(sig, 1), tmap_fn, epset, res_is_tp);
                                                    let rt0 = head(rr);
                                                    let rp0 = tail(rr);
                                                    xal_let_ok(
                                                        (ert(xal_ta_expand_type(rt0, taenv, subst, HashMap::new(), 64)))(),
                                                        if rp0.is_none() {
                                                            cons(true, ert)
                                                        } else {
                                                            xal_let_ok((erp(xal_ta_expand_expr(rp0, taenv, subst, 64)))(), cons(true, vec![ert, erp]))
                                                        }
                                                    )
                                                }
                                            } else {
                                                cons(true, None)
                                            }
                                        ))(eb(xal_ta_expand_expr_list(al_at(sig, 4), taenv, subst, 64, None))),
                                        {
                                            let withcap = (if al_truthy(&(hascap)) { cons(rawcap, eb) } else { eb });
                                            let nrest = (if al_truthy(&(hasret)) { cons(sym("->"), cons(er, withcap)) } else { withcap });
                                            let nf = cons(head(f), cons(head(tail(f)), cons(ep, nrest)));
                                            xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(nf, acc))
                                        }
                                    )
                                }
                            )
                        }
                    )
                }
            } else if ((hn == "law") || (hn == "bidi-law") || (hn == "verify-theorem")) {
                if al_truthy(&(xal_law_form_valid_p(f))) {
                    xal_let_ok(
                        (el(xal_ta_expand_expr(nth(3, f), taenv, HashMap::new(), 64)))(er(xal_ta_expand_expr(nth(4, f), taenv, HashMap::new(), 64))),
                        xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(vec![head(f), head(tail(f)), nth(2, f), el, er], acc))
                    )
                } else {
                    xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(f, acc))
                }
            } else {
                xal_let_ok(
                    (ex(xal_ta_expand_expr(f, taenv, HashMap::new(), 64)))(),
                    xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(ex, acc))
                )
            }
        } else {
            xal_ta_rw_forms_loop(tail(forms), amap, all_tmap, wave1_tmap, cons(f, acc))
        }
    }
}

/// Fast worklist scan checking whether a target symbol appears anywhere in a parsed form list.
pub fn xal_has_sym_loop(stk: Val, target: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if al_eq(e, target) {
            true
        } else if pairp(e) {
            xal_has_sym_loop(cons(head(e), cons(tail(e), rem)), target)
        } else {
            xal_has_sym_loop(rem, target)
        }
    }
}

/// Fast worklist scan checking whether `?`, `or`, or `pid` (case-insensitively) appears anywhere in a parsed form list.
pub fn xal_has_norm_type_sym_loop(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if (al_eq(e, sym("?")) || al_eq(e, sym("or")) || al_eq(e, sym("pid"))) {
            true
        } else if (symbolp(e) && (!e.is_none()) && (!(al_eq(e, true)))) {
            let s = e.to_string();
            if ((s.len() <= 3) &&
                al_truthy(&({
                    let low = string_downcase(s);
                    ((low == "or") || (low == "pid"))
                }))) {
                true
            } else {
                xal_has_norm_type_sym_loop(rem)
            }
        } else if pairp(e) {
            xal_has_norm_type_sym_loop(cons(head(e), cons(tail(e), rem)))
        } else {
            xal_has_norm_type_sym_loop(rem)
        }
    }
}

/// Validates function type-parameter headers, expands `(type ...)` aliases, and normalizes `(? (? T))`, `(or ...)`, and `(pid M)` before purity/type checks.
pub fn xal_expand_type_aliases(forms: Val) -> Val {
    xal_let_ok(
        (col(xal_ta_collect_loop(forms, HashMap::new(), None, HashMap::new(), HashMap::new(), None)))(),
        {
            let amap = map_put(al_at(col, 0), 0, xal_t14_data_names(forms, HashMap::new()));
            let aorder = al_at(col, 1);
            let base_tmap = al_at(col, 2);
            let all_tmap = al_at(col, 3);
            let wave1_tmap = al_at(col, 4);
            if (aorder.is_none() && (!al_truthy(&(xal_has_norm_type_sym_loop(vec![forms]))))) {
                cons(true, forms)
            } else {
                xal_let_ok(
                    (_ok(xal_ta_validate_all(aorder, amap, base_tmap, all_tmap)))(),
                    xal_ta_rw_forms_loop(forms, amap, all_tmap, wave1_tmap, None)
                )
            }
        }
    )
}

/// Enforce Lean-extraction purity and type-annotation validity across pre-parsed `defun`, `struct`, `data`, laws, and top-level forms.
pub fn xal_verify_purity_with_parsed(parsed: Val, tmap: Val, fn_tmap: Val, allowed: Val, effects: Val, vmap: Val) -> Val {
    if parsed.is_none() {
        cons(true, None)
    } else {
        let it = head(parsed);
        let tag = al_at(it, 0);
        let f = al_at(it, 1);
        if al_eq(tag, sym("defun")) {
            let drec = al_at(it, 2);
            let ftps = al_at(drec, 12);
            let feps = al_at(drec, 13);
            let has_rest = al_at(drec, 14);
            let rest_name = al_at(drec, 15);
            let rest_ty = al_at(drec, 16);
            let epset = (if feps.is_none() { None } else { xal_mod_str_list_to_map(feps, HashMap::new()) });
            let local_fn_tmap = (if ftps.is_none() { fn_tmap } else { xal_tmap_with_tparams(tmap, ftps) });
            if (!((al_at(drec, 10)).is_none())) {
                cons(None, al_at(drec, 10))
            } else if (!(al_truthy(&(xal_check_opt_types_valid_eff_p(al_at(drec, 3), local_fn_tmap, epset, true, None))) &&
                ((al_at(drec, 4)).is_none() ||
                    al_truthy(&(xal_type_expr_p_with_eff(al_at(drec, 4), local_fn_tmap, epset, true, None)))))) {
                cons(None, concat("invalid type annotation in defun ", (al_at(drec, 0)).to_string()))
            } else if (al_truthy(&(has_rest)) &&
                al_truthy(&(xal_tparams_has_name_p(al_at(drec, 1), string_downcase(rest_name.to_string()))))) {
                cons(
                    None,
                    concat("Type error: duplicate &rest parameter ", rest_name.to_string(), " in defun ", (al_at(drec, 0)).to_string())
                )
            } else if (al_truthy(&(has_rest)) &&
                (!rest_ty.is_none()) &&
                (!(al_truthy(&(xal_rest_list_type_p(rest_ty, local_fn_tmap, epset)))))) {
                cons(
                    None,
                    concat("Type error: invalid &rest parameter type in defun ", (al_at(drec, 0)).to_string())
                )
            } else if al_eq(al_at(drec, 9), sym("effect")) {
                if ((!((al_at(drec, 6)).is_none())) ||
                    (!((al_at(drec, 7)).is_none())) ||
                    (!((al_at(drec, 8)).is_none()))) {
                    cons(
                        None,
                        concat("Lean verify error: effectful function ", (al_at(drec, 0)).to_string(), " cannot have requires/ensures/decreases contracts")
                    )
                } else {
                    xal_verify_purity_with_parsed(tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
                }
            } else if al_truthy(&(has_rest)) {
                cons(
                    None,
                    concat("Lean verify error: variadic &rest parameter in defun ", (al_at(drec, 0)).to_string(), " is unsupported in pure Lean extraction")
                )
            } else if (!(al_truthy(&(xal_opt_types_pure_ok_p(al_at(drec, 3)))) &&
                ((al_at(drec, 4)).is_none() || al_truthy(&(xal_type_pure_ok_p(al_at(drec, 4))))))) {
                cons(
                    None,
                    concat("purity violation in defun ", (al_at(drec, 0)).to_string(), ": impure concurrency or effectful function type is unsupported in pure Lean extraction")
                )
            } else {
                let fname = (al_at(drec, 0)).to_string();
                let bnd0 = xal_t18_pure_add_typed_params(al_at(drec, 1), al_at(drec, 3), HashMap::new());
                let ens_bnd = map_put(bnd0, sym("result"), true);
                let stk0 = xal_pure_push(reverse(al_at(drec, 2)), bnd0, None);
                let stk1 = xal_pure_push(reverse(al_at(drec, 8)), bnd0, stk0);
                let stk2 = xal_pure_push(reverse(al_at(drec, 7)), ens_bnd, stk1);
                let stk3 = xal_pure_push(reverse(al_at(drec, 6)), bnd0, stk2);
                xal_let_ok(
                    (res(
                        xal_check_expr_pure_loop(
                            stk3,
                            concat("defun ", fname),
                            allowed,
                            effects,
                            vmap,
                            local_fn_tmap,
                            epset
                        )
                    ))(),
                    xal_verify_purity_with_parsed(tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
                )
            }
        } else if al_eq(tag, sym("struct")) {
            let srec = al_at(it, 2);
            let tm2 = xal_tmap_with_tparams(tmap, al_at(srec, 4));
            let seps = (if (srec.len() >= 6) { al_at(srec, 5) } else { None });
            let sepset = (if seps.is_none() { None } else { xal_mod_str_list_to_map(seps, HashMap::new()) });
            if (!(al_truthy(&(xal_check_opt_types_valid_eff_p(al_at(srec, 2), tm2, sepset, None, None))))) {
                cons(None, concat("invalid type annotation in struct ", (al_at(srec, 0)).to_string()))
            } else if (!(al_truthy(&(xal_opt_types_pure_ok_p(al_at(srec, 2)))))) {
                cons(
                    None,
                    concat("purity violation in struct ", (al_at(srec, 0)).to_string(), ": impure concurrency or effectful function type is unsupported in pure Lean extraction")
                )
            } else {
                xal_verify_purity_with_parsed(tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
            }
        } else if al_eq(tag, sym("data")) {
            let darec = al_at(it, 2);
            let tm2 = xal_tmap_with_tparams(tmap, al_at(darec, 2));
            let deps = (if (darec.len() >= 4) { al_at(darec, 3) } else { None });
            let depset = (if deps.is_none() { None } else { xal_mod_str_list_to_map(deps, HashMap::new()) });
            if (!(al_truthy(&(xal_check_variants_types_valid_eff_p(al_at(darec, 1), tm2, depset))))) {
                cons(None, concat("invalid type annotation in data ", (al_at(darec, 0)).to_string()))
            } else if (!(al_truthy(&(xal_variants_types_pure_ok_p(al_at(darec, 1)))))) {
                cons(
                    None,
                    concat("purity violation in data ", (al_at(darec, 0)).to_string(), ": impure concurrency or effectful function type is unsupported in pure Lean extraction")
                )
            } else {
                xal_verify_purity_with_parsed(tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
            }
        } else if (!pairp(f)) {
            if (vecp(f) || symbolp(f)) {
                xal_let_ok(
                    (res(
                        xal_check_expr_pure_loop(
                            vec![cons(f, HashMap::new())],
                            "top-level",
                            allowed,
                            effects,
                            vmap,
                            tmap,
                            None
                        )
                    ))(),
                    xal_verify_purity_with_parsed(tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
                )
            } else {
                xal_verify_purity_with_parsed(tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
            }
        } else {
            let hd = head(f);
            if al_truthy(&(xal_impure_op_p(hd))) {
                cons(
                    None,
                    concat("purity violation at top level: forbidden impure form (", hd.to_string(), " ...)")
                )
            } else if (al_eq(hd, sym("export")) || al_eq(hd, sym("extern-c")) || al_eq(hd, sym("export-c"))) {
                xal_verify_purity_with_parsed(tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
            } else if (al_eq(hd, sym("law")) || al_eq(hd, sym("bidi-law")) || al_eq(hd, sym("verify-theorem"))) {
                if al_truthy(&(xal_law_form_valid_p(f))) {
                    let lname = head(tail(f)).to_string();
                    let lbnd = xal_pure_add_syms(nth(2, f), HashMap::new());
                    let stk0 = xal_pure_push(vec![nth(4, f), nth(3, f)], lbnd, None);
                    xal_let_ok(
                        (res(xal_check_expr_pure_loop(stk0, concat("law ", lname), allowed, effects, vmap, tmap, None)))(),
                        xal_verify_purity_with_parsed(tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
                    )
                } else {
                    xal_malformed_law(f)
                }
            } else {
                xal_let_ok(
                    (res(
                        xal_check_expr_pure_loop(
                            vec![cons(f, HashMap::new())],
                            "top-level",
                            allowed,
                            effects,
                            vmap,
                            tmap,
                            None
                        )
                    ))(),
                    xal_verify_purity_with_parsed(tail(parsed), tmap, fn_tmap, allowed, effects, vmap)
                )
            }
        }
    }
}

/// Detects top-level declarations that shadow a modeled builtin or special form, which would break soundness.
pub fn xal_modeled_name_conflict(names: Val) -> Val {
    if names.is_none() {
        None
    } else {
        let name = head(names);
        if (al_truthy(&(xal_pure_builtin_p(name))) ||
            al_truthy(&(xal_pure_special_p(name))) ||
            al_truthy(&(xal_unmodeled_bytes_p(name)))) {
            name
        } else {
            xal_modeled_name_conflict(tail(names))
        }
    }
}

/// Single-pass purity gate and top-level parser that expands type aliases, rejects shadowed modeled operators, verifies purity in a scratch arena, and returns parsed records.
pub fn xal_verify_purity_and_parse(forms0: Val) -> Val {
    xal_let_ok(
        t12forms(xal_t12_desugar_forms(forms0))(forms(xal_expand_type_aliases(t12forms))),
        {
            let tmap = xal_collect_type_names_loop(forms, HashMap::new());
            let ae = xal_collect_allowed_ops_loop(forms, tmap, HashMap::new(), HashMap::new(), None);
            let allowed = al_at(ae, 0);
            let effects = al_at(ae, 1);
            let parsed = al_at(ae, 2);
            let vmap = xal_collect_vmap_from_parsed(parsed, HashMap::new());
            let fn_tmap = xal_collect_all_tparams_tmap(parsed, tmap);
            let conflict = al_or(
                xal_modeled_name_conflict(map_keys(allowed)),
                || xal_modeled_name_conflict(map_keys(effects))
            );
            if conflict.is_none() {
                let ok_r = xal_verify_purity_with_parsed(parsed, tmap, fn_tmap, allowed, effects, vmap);
                if head(ok_r).is_none() {
                    ok_r
                } else {
                    cons(true, cons(tmap, parsed))
                }
            } else {
                cons(None, concat("Lean verify error: declaration shadows modeled operator ", conflict.to_string()))
            }
        }
    )
}

/// Top-level purity-verification pass: collects type/op tables, rejects builtin shadowing, and checks all forms.
pub fn xal_verify_purity_loop(forms: Val) -> Val {
    let r = xal_verify_purity_and_parse(forms);
    if head(r).is_none() {
        r
    } else {
        cons(true, None)
    }
}

/// Inserts each variant of a `data` declaration into the extractor's variant metadata map.
pub fn xal_reg_variants_loop(tname: Symbol, vs: Vec<Val>, tparams: XalSymlist, vmap: XalSymanyumap) -> XalSymanyumap {
    if vs.is_none() {
        vmap
    } else {
        let v = head(vs);
        let vname = al_at(v, 0);
        let fields = al_at(v, 1);
        let ftypes = al_at(v, 2);
        xal_reg_variants_loop(tname, tail(vs), tparams, map_put(vmap, vname, vec![tname, vname, fields, ftypes, tparams]))
    }
}

/// Registers typed struct field getters and functional updaters in the struct-op dispatch table.
pub fn xal_reg_struct_ops_fields(sn: Symbol, fields: XalSymlist, ftypes: Vec<Val>, tparams: XalSymlist, sop_map: XalSymanyumap) -> XalSymanyumap {
    if fields.is_none() {
        sop_map
    } else {
        let fn_ = head(fields);
        let ft = al_list_head_or(ftypes, None);
        let gsym = xal_struct_op_sym_get(sn, fn_);
        let ssym = xal_struct_op_sym_set(sn, fn_);
        let m1: XalSymanyumap = map_put(sop_map, gsym, vec![sym("get"), sn, fn_, ft, tparams]);
        let m2: XalSymanyumap = map_put(m1, ssym, vec![sym("set"), sn, fn_, ft, tparams]);
        xal_reg_struct_ops_fields(sn, tail(fields), (if pairp(ftypes) { tail(ftypes) } else { None }), tparams, m2)
    }
}

/// Registers constructor and field ops for typed structs so the typed Lean emitter can lower them directly.
pub fn xal_reg_struct_ops(srec: Vec<Val>, sop_map: XalSymanyumap) -> XalSymanyumap {
    if (al_at(srec, 3)).is_none() {
        sop_map
    } else {
        let sn = al_at(srec, 0);
        let fields = al_at(srec, 1);
        let ftypes = al_at(srec, 2);
        let tparams = al_at(srec, 4);
        let mksym = xal_struct_op_sym_make(sn);
        let m1: XalSymanyumap = map_put(sop_map, mksym, vec![sym("make"), sn, fields, ftypes, tparams]);
        xal_reg_struct_ops_fields(sn, fields, ftypes, tparams, m1)
    }
}

/// Partition pre-parsed top-level records into pure defuns, type declarations, laws, and other expressions while indexing def/struct/data/variant/struct-op maps.
pub fn xal_collect_parsed_loop(parsed: Vec<Val>, defuns: Vec<Val>, tdecls: Vec<Val>, laws: Vec<Val>, top_other: Vec<Val>, def_map: XalSymanyumap, struct_map: XalSymanyumap, data_map: XalSymanyumap, variant_map: XalSymanyumap, sop_map: XalSymanyumap) -> Val {
    if parsed.is_none() {
        (reverse(defuns), reverse(tdecls), reverse(laws), def_map, vec![struct_map, data_map, variant_map, sop_map], reverse(top_other))
    } else {
        let it = head(parsed);
        let tag = al_at(it, 0);
        let f = al_at(it, 1);
        if al_eq(tag, sym("defun")) {
            let drec = al_at(it, 2);
            if al_eq(al_at(drec, 9), sym("effect")) {
                xal_collect_parsed_loop(tail(parsed), defuns, tdecls, laws, top_other, def_map, struct_map, data_map, variant_map, sop_map)
            } else {
                let nm = al_at(drec, 0);
                xal_collect_parsed_loop(tail(parsed), cons(drec, defuns), tdecls, laws, top_other, map_put(def_map, nm, drec), struct_map, data_map, variant_map, sop_map)
            }
        } else if al_eq(tag, sym("struct")) {
            let srec = al_at(it, 2);
            let sn = al_at(srec, 0);
            xal_collect_parsed_loop(tail(parsed), defuns, cons(cons(sym("struct"), srec), tdecls), laws, top_other, def_map, map_put(struct_map, sn, srec), data_map, variant_map, xal_reg_struct_ops(srec, sop_map))
        } else if al_eq(tag, sym("data")) {
            let darec = al_at(it, 2);
            let tn = al_at(darec, 0);
            let vs = al_at(darec, 1);
            let tps = al_at(darec, 2);
            xal_collect_parsed_loop(tail(parsed), defuns, cons(cons(sym("data"), darec), tdecls), laws, top_other, def_map, struct_map, map_put(data_map, tn, darec), xal_reg_variants_loop(tn, vs, tps, variant_map), sop_map)
        } else if (pairp(f) &&
            (al_truthy(&(xaln_tag_p(f, sym("law")))) ||
                al_truthy(&(xaln_tag_p(f, sym("bidi-law")))) ||
                al_truthy(&(xaln_tag_p(f, sym("verify-theorem"))))) &&
            (xal_proper_list_len(f) >= 5) &&
            symbolp(head(tail(f)))) {
            xal_collect_parsed_loop(tail(parsed), defuns, tdecls, cons(f, laws), top_other, def_map, struct_map, data_map, variant_map, sop_map)
        } else if (pairp(f) &&
            (al_truthy(&(xaln_tag_p(f, sym("export")))) ||
                al_truthy(&(xaln_tag_p(f, sym("extern-c")))) ||
                al_truthy(&(xaln_tag_p(f, sym("export-c")))))) {
            xal_collect_parsed_loop(tail(parsed), defuns, tdecls, laws, top_other, def_map, struct_map, data_map, variant_map, sop_map)
        } else {
            xal_collect_parsed_loop(tail(parsed), defuns, tdecls, laws, cons(f, top_other), def_map, struct_map, data_map, variant_map, sop_map)
        }
    }
}

/// Prepends an element to a small list only if it is not already present.
pub fn xal_add_uniq<A>(x: A, xs: Vec<A>) -> Vec<A> {
    if al_truthy(&(member(x, xs))) {
        xs
    } else {
        cons(x, xs)
    }
}

/// Walks an expression worklist to collect all distinct user-defined functions called in a body.
pub fn xal_collect_calls_loop(stk: Val, def_map: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let expr = head(stk);
        let rem = tail(stk);
        if (!pairp(expr)) {
            xal_collect_calls_loop(rem, def_map, acc)
        } else {
            let hd = head(expr);
            if (!symbolp(hd)) {
                xal_collect_calls_loop(xal_rev_append(expr, rem), def_map, acc)
            } else if al_eq(hd, sym("quote")) {
                xal_collect_calls_loop(rem, def_map, acc)
            } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) &&
                pairp(tail(expr))) {
                let binds = head(tail(expr));
                let body = tail(tail(expr));
                let stk1 = xal_rev_append(body, rem);
                let stk2 = (if al_truthy(&(xal_proper_list_p(binds))) { xal_push_bind_vals(binds, stk1) } else { stk1 });
                xal_collect_calls_loop(stk2, def_map, acc)
            } else if ((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) &&
                pairp(tail(expr)) &&
                pairp(tail(tail(expr)))) {
                xal_collect_calls_loop(xal_rev_append(tail(tail(expr)), rem), def_map, acc)
            } else if (al_eq(hd, sym("lambda")) && pairp(tail(expr)) && pairp(tail(tail(expr)))) {
                let rest = tail(tail(expr));
                let body = if (pairp(rest) &&
                        al_truthy(&(xal_arrow_sym_p(head(rest)))) &&
                        pairp(tail(rest)) &&
                        pairp(tail(tail(rest)))) {
                    tail(tail(rest))
                } else {
                    rest
                };
                xal_collect_calls_loop(xal_rev_append(body, rem), def_map, acc)
            } else if al_eq(hd, sym("cond")) {
                xal_collect_calls_loop(xal_push_cond_clauses(tail(expr), rem), def_map, acc)
            } else if (al_eq(hd, sym("case")) && pairp(tail(expr))) {
                let scrut = head(tail(expr));
                let stk1 = xal_push_case_clauses(tail(tail(expr)), rem);
                xal_collect_calls_loop(cons(scrut, stk1), def_map, acc)
            } else if (al_eq(hd, sym("match")) && pairp(tail(expr))) {
                let scrut = head(tail(expr));
                let mr = xal_push_match_clauses(tail(tail(expr)), rem);
                let stk1 = (if al_truthy(&(head(mr))) { tail(mr) } else { xal_push_case_clauses(tail(tail(expr)), rem) });
                xal_collect_calls_loop(cons(scrut, stk1), def_map, acc)
            } else {
                let acc1 = (if def_map.contains_key(hd) { xal_add_uniq(hd, acc) } else { acc });
                if al_truthy(&(xal_proper_list_p(tail(expr)))) {
                    xal_collect_calls_loop(xal_rev_append(tail(expr), rem), def_map, acc1)
                } else {
                    xal_collect_calls_loop(rem, def_map, acc1)
                }
            }
        }
    }
}

/// Omit functions without callees so the SCC pass can skip terminal edges.
pub fn xal_build_callgraph_loop(defuns: Vec<Val>, def_map: Val, cg: XalSymlistumap) -> XalSymlistumap {
    if defuns.is_none() {
        cg
    } else {
        let d = head(defuns);
        let nm = al_at(d, 0);
        let body = al_at(d, 2);
        let callees = xal_collect_calls_loop(body, def_map, None);
        xal_build_callgraph_loop(tail(defuns), def_map, (if callees.is_none() { cg } else { map_put(cg, nm, callees) }))
    }
}

/// Strips direct self-edges from the call graph to isolate cross-function dependencies.
pub fn xal_build_noself_cg_loop(defuns: Val, cg: Val, acc: Val) -> Val {
    if defuns.is_none() {
        acc
    } else {
        let nm = al_at(head(defuns), 0);
        let callees = xal_remove_sym(nm, cg.get(nm), None);
        xal_build_noself_cg_loop(tail(defuns), cg, map_put(acc, nm, callees))
    }
}

/// Gabow's SCC walk keeps pending edge lists and symbol finish markers on
/// the DFS stack. Active vertices retain their preorder until their component
/// closes. Candidates contains the possible roots in descending preorder.
/// Pops Gabow SCC root candidates with higher preorder numbers when a back-edge merges components.
pub fn xal_scc_trim(candidates: Val, preorder: Val) -> Val {
    if (cdar(candidates) > preorder) {
        xal_scc_trim(tail(candidates), preorder)
    } else {
        candidates
    }
}

/// Pops vertices of a multi-node strongly connected component and marks every member as mutually recursive.
pub fn xal_scc_close(active: Val, root: Val, seen: Val, cyclic: Val) -> Val {
    let fn_ = caar(active);
    let rest = tail(active);
    let seen1 = map_put(seen, fn_, sym("done"));
    let cyclic1 = map_put(cyclic, fn_, sym("mutual"));
    if al_eq(fn_, root) {
        vec![rest, seen1, cyclic1]
    } else {
        xal_scc_close(rest, root, seen1, cyclic1)
    }
}

/// Tail-recursive Gabow DFS pass over the call graph identifying self-recursive and mutually recursive fns.
pub fn xal_scc_scan(stack: Val, cg: Val, seen: Val, active: Val, candidates: Val, preorder: Val, cyclic: Val) -> Val {
    let item = head(stack);
    let rest = tail(stack);
    if stack.is_none() {
        cons(seen, cyclic)
    } else if item.is_none() {
        xal_scc_scan(rest, cg, seen, active, candidates, preorder, cyclic)
    } else if symbolp(item) {
        if (!(al_eq(item, caar(candidates)))) {
            xal_scc_scan(rest, cg, seen, active, candidates, preorder, cyclic)
        } else if al_eq(item, caar(active)) {
            xal_scc_scan(rest, cg, map_put(seen, item, sym("done")), tail(active), tail(candidates), preorder, if al_truthy(&(member(item, cg.get(item)))) {
                map_put(cyclic, item, sym("self"))
            } else {
                cyclic
            })
        } else {
            let closed = xal_scc_close(active, item, seen, cyclic);
            xal_scc_scan(rest, cg, al_at(closed, 1), al_at(closed, 0), tail(candidates), preorder, al_at(closed, 2))
        }
    } else {
        let fn_ = head(item);
        let pending = (if tail(item).is_none() { rest } else { cons(tail(item), rest) });
        let index = seen.get(fn_);
        if numberp(index) {
            xal_scc_scan(pending, cg, seen, active, xal_scc_trim(candidates, index), preorder, cyclic)
        } else if index.is_none() {
            let outgoing = cg.get(fn_);
            if outgoing.is_none() {
                xal_scc_scan(pending, cg, seen, active, candidates, preorder, cyclic)
            } else {
                let entry = cons(fn_, preorder);
                xal_scc_scan(cons(outgoing, cons(fn_, pending)), cg, map_put(seen, fn_, preorder), cons(entry, active), cons(entry, candidates), al_wrap((preorder + 1)), cyclic)
            }
        } else {
            xal_scc_scan(pending, cg, seen, active, candidates, preorder, cyclic)
        }
    }
}

/// A root whose callees are all leaves cannot be in a component with a cycle.
pub fn xal_scc_nonterminal_edge_p(edges: Val, cg: Val) -> Val {
    if (!edges.is_none()) {
        (if cg.contains_key(head(edges)) { true } else { xal_scc_nonterminal_edge_p(tail(edges), cg) })
    } else {
        None
    }
}

/// Launches Gabow SCC scans from each unvisited function that has at least one non-leaf callee.
pub fn xal_find_cycles_loop(defuns: Val, cg: Val, seen: Val, cyclic: Val) -> Val {
    if defuns.is_none() {
        cyclic
    } else {
        let fn_ = al_at(head(defuns), 0);
        let outgoing = cg.get(fn_);
        if ((!seen.contains_key(fn_)) && al_truthy(&(xal_scc_nonterminal_edge_p(outgoing, cg)))) {
            let entry = cons(fn_, 1);
            let scan = xal_scc_scan(vec![outgoing, fn_], cg, map_put(seen, fn_, 1), vec![entry], vec![entry], 2, cyclic);
            xal_find_cycles_loop(tail(defuns), cg, head(scan), tail(scan))
        } else {
            xal_find_cycles_loop(tail(defuns), cg, seen, cyclic)
        }
    }
}

/// Computes the map of all self-recursive and mutually recursive functions requiring termination fuel or wf.
pub fn xal_find_cycles(defuns: Val, cg: Val) -> Val {
    xal_find_cycles_loop(defuns, cg, HashMap::new(), HashMap::new())
}

/// Add a caller to each callee's reverse edge list, used only when a recursive component exists.
// local
fn xal_add_caller(deps: XalSymlist, caller: Symbol, rev: XalSymlistumap) -> XalSymlistumap {
    if deps.is_none() {
        rev
    } else {
        let callee = head(deps);
        let callers = rev.get(callee);
        xal_add_caller(tail(deps), caller, map_put(rev, callee, cons(caller, callers)))
    }
}

/// Reverse the call graph so needs-fuel reaches callers without rescanning unrelated definitions.
// local
fn xal_reverse_callgraph(fns: XalSymlist, cg: Val, rev: XalSymlistumap) -> XalSymlistumap {
    if fns.is_none() {
        rev
    } else {
        let caller = head(fns);
        xal_reverse_callgraph(tail(fns), cg, xal_add_caller(cg.get(caller), caller, rev))
    }
}

/// Seed a reachability worklist with the neighbors of already-marked recursive definitions.
// local
fn xal_fuel_seed(roots: XalSymlist, edges: Val, work: XalSymlist) -> XalSymlist {
    if roots.is_none() {
        work
    } else {
        xal_fuel_seed(tail(roots), edges, xal_rev_append(edges.get(head(roots)), work))
    }
}

/// Visit each reached definition once; a non-nil domain limits the walk to fuel-taking functions.
// local
fn xal_fuel_reach(work: XalSymlist, edges: Val, domain: Val, marked: Val) -> Val {
    if work.is_none() {
        marked
    } else {
        let name = head(work);
        let rest = tail(work);
        if (marked.contains_key(name) || ((!domain.is_none()) && (!domain.contains_key(name)))) {
            xal_fuel_reach(rest, edges, domain, marked)
        } else {
            xal_fuel_reach(xal_rev_append(edges.get(name), rest), edges, domain, map_put(marked, name, true))
        }
    }
}

/// Partition defuns:
///  1) pure-nonfuel: not in nf (emitted in topological order, NO fuel arg)
///  2) mutual-fuel: in cyc-map OR (in nf and called by some mutual-fuel fn)
///  3) wrapper-fuel: in nf and not in mutual-fuel (emitted after mutual block)
/// Compute both fuel closures without changing function emission order or the SCC classification.
// local
fn xal_fuel_closures(cg: Val, cyc: Val) -> Val {
    if (cyc.len() == 0) {
        (cyc, cyc)
    } else {
        let roots = map_keys(cyc);
        let rev = xal_reverse_callgraph(map_keys(cg), cg, HashMap::new());
        let nf = xal_fuel_reach(xal_fuel_seed(roots, rev, None), rev, None, cyc);
        let mut_ = xal_fuel_reach(xal_fuel_seed(roots, cg, None), cg, nf, cyc);
        (nf, mut_)
    }
}

/// Topological sort for acyclic subsets of defuns
/// Checks whether all tracked dependencies of a function or type have already been emitted.
pub fn xal_deps_ready_p<K, V>(deps: Vec<K>, allowed: HashMap<K, V>, emitted: HashMap<K, V>) -> bool {
    if deps.is_none() {
        true
    } else {
        let d = head(deps);
        if (allowed.contains_key(d) && (!emitted.contains_key(d))) {
            None
        } else {
            xal_deps_ready_p(tail(deps), allowed, emitted)
        }
    }
}

/// Selects the first remaining function whose in-subset callees are already emitted, preserving source order.
pub fn xal_topo_pick(rem: Val, allowed: Val, emitted: Val, cg: Val, skipped: Val) -> Val {
    if rem.is_none() {
        cons(None, reverse(skipped))
    } else {
        let d = head(rem);
        let nm = al_at(d, 0);
        if al_truthy(&(xal_deps_ready_p(cg.get(nm), allowed, emitted))) {
            cons(d, xal_append_fast(reverse(skipped), tail(rem)))
        } else {
            xal_topo_pick(tail(rem), allowed, emitted, cg, cons(d, skipped))
        }
    }
}

/// Repeatedly picks ready definitions to topologically sort an acyclic subset of functions.
pub fn xal_topo_sort_loop(rem: Val, allowed: Val, emitted: Val, cg: Val, acc: Val) -> Val {
    if rem.is_none() {
        reverse(acc)
    } else {
        let d0 = head(rem);
        let nm0 = al_at(d0, 0);
        if al_truthy(&(xal_deps_ready_p(cg.get(nm0), allowed, emitted))) {
            xal_topo_sort_loop(tail(rem), allowed, map_put(emitted, nm0, true), cg, cons(d0, acc))
        } else {
            let pick = xal_topo_pick(tail(rem), allowed, emitted, cg, vec![d0]);
            if head(pick).is_none() {
                xal_append_fast(reverse(acc), rem)
            } else {
                let d = head(pick);
                let nm = al_at(d, 0);
                xal_topo_sort_loop(tail(pick), allowed, map_put(emitted, nm, true), cg, cons(d, acc))
            }
        }
    }
}

/// Indexes the names of a defun subset into a fast membership map for topological sorting.
pub fn xal_build_allowed_map(defuns: Vec<Val>, m: XalSymuset) -> XalSymuset {
    if defuns.is_none() {
        m
    } else {
        xal_build_allowed_map(tail(defuns), map_put(m, al_at(head(defuns), 0), true))
    }
}

/// Emits an acyclic list of functions in callee-before-caller order required by Lean 4.
pub fn xal_topo_sort(defuns: Val, cg: Val) -> Val {
    xal_topo_sort_loop(defuns, xal_build_allowed_map(defuns, HashMap::new()), HashMap::new(), cg, None)
}

/// Type Declaration Validation (duplicate variant / type names) & Dependency Topo-Sort
/// Rejects duplicate constructor names across `data` declarations to prevent ambiguous tag/pattern lowering.
pub fn xal_check_dup_variants_in_vs(tname: Val, vs: Val, seen: Val) -> Val {
    if vs.is_none() {
        cons(true, seen)
    } else {
        let vn = al_at(head(vs), 0);
        if seen.contains_key(vn) {
            cons(
                None,
                concat("duplicate data variant '", vn.to_string(), "' in data ", tname.to_string(), " (already declared in ", seen.get(vn).to_string(), ")")
            )
        } else {
            xal_check_dup_variants_in_vs(tname, tail(vs), map_put(seen, vn, tname))
        }
    }
}

/// Validates that all struct/data type names and ADT constructor names are globally unique.
pub fn xal_check_dup_tdecls_loop(tdecls: Val, seen_types: Val, seen_variants: Val) -> Val {
    if tdecls.is_none() {
        cons(true, None)
    } else {
        let td = head(tdecls);
        let kind = head(td);
        let rec = tail(td);
        let tname = al_at(rec, 0);
        if seen_types.contains_key(tname) {
            cons(None, concat("duplicate type declaration: ", tname.to_string()))
        } else {
            let st2 = map_put(seen_types, tname, true);
            if al_eq(kind, sym("data")) {
                xal_let_ok(
                    (vr(xal_check_dup_variants_in_vs(tname, al_at(rec, 1), seen_variants)))(),
                    xal_check_dup_tdecls_loop(tail(tdecls), st2, vr)
                )
            } else {
                xal_check_dup_tdecls_loop(tail(tdecls), st2, seen_variants)
            }
        }
    }
}

/// Extracts the declared type name from a tagged `(struct . rec)` or `(data . rec)` declaration.
pub fn xal_tdecl_name(td: Val) -> Val {
    al_at(tail(td), 0)
}

/// Maps every declared struct/data type name to t for type-dependency resolution.
pub fn xal_build_tdecl_name_map(tdecls: Vec<Val>, m: XalSymuset) -> XalSymuset {
    if tdecls.is_none() {
        m
    } else {
        xal_build_tdecl_name_map(tail(tdecls), map_put(m, xal_tdecl_name(head(tdecls)), true))
    }
}

/// Collects non-self references to user-declared types inside a single type expression.
pub fn xal_collect_ty_deps(ty: Val, self_name: Val, tmap: Val, acc: Val) -> Val {
    if symbolp(ty) {
        if ((!(al_eq(ty, self_name))) && tmap.contains_key(ty)) {
            xal_add_uniq(ty, acc)
        } else {
            acc
        }
    } else if (pairp(ty) && al_truthy(&(xal_proper_list_p(ty)))) {
        xal_collect_tylist_deps(ty, self_name, tmap, acc)
    } else {
        acc
    }
}

/// Collects user-type dependencies across a list of field or argument type expressions.
pub fn xal_collect_tylist_deps(tys: Val, self_name: Val, tmap: Val, acc: Val) -> Val {
    if tys.is_none() {
        acc
    } else {
        xal_collect_tylist_deps(tail(tys), self_name, tmap, xal_collect_ty_deps(head(tys), self_name, tmap, acc))
    }
}

/// Collects user-type dependencies referenced across all variants of a `data` declaration.
pub fn xal_collect_variants_deps(vs: Val, self_name: Val, tmap: Val, acc: Val) -> Val {
    if vs.is_none() {
        acc
    } else {
        xal_collect_variants_deps(tail(vs), self_name, tmap, xal_collect_tylist_deps(al_at(head(vs), 2), self_name, tmap, acc))
    }
}

/// Constructs the dependency graph among user-declared struct and data types for emission ordering.
pub fn xal_build_tdecl_deps(tdecls: Vec<Val>, tmap: XalSymset, depmap: XalSymlistumap) -> XalSymlistumap {
    if tdecls.is_none() {
        depmap
    } else {
        let td = head(tdecls);
        let kind = head(td);
        let rec = tail(td);
        let tn = al_at(rec, 0);
        let deps = if al_eq(kind, sym("data")) {
            xal_collect_variants_deps(al_at(rec, 1), tn, tmap, None)
        } else {
            xal_collect_tylist_deps(al_at(rec, 2), tn, tmap, None)
        };
        xal_build_tdecl_deps(tail(tdecls), tmap, map_put(depmap, tn, deps))
    }
}

/// Picks the next struct/data declaration whose referenced user types have already been emitted.
pub fn xal_tdecl_topo_pick(rem: Val, allowed: Val, emitted: Val, depmap: Val, skipped: Val) -> Val {
    if rem.is_none() {
        cons(None, reverse(skipped))
    } else {
        let td = head(rem);
        let tn = xal_tdecl_name(td);
        if al_truthy(&(xal_deps_ready_p(depmap.get(tn), allowed, emitted))) {
            cons(td, xal_append_fast(reverse(skipped), tail(rem)))
        } else {
            xal_tdecl_topo_pick(tail(rem), allowed, emitted, depmap, cons(td, skipped))
        }
    }
}

/// Topologically sorts type declarations and fails closed on cyclic mutual type dependencies.
pub fn xal_tdecl_topo_sort_loop(rem: Val, allowed: Val, emitted: Val, depmap: Val, acc: Val) -> Val {
    if rem.is_none() {
        cons(true, reverse(acc))
    } else {
        let pick = xal_tdecl_topo_pick(rem, allowed, emitted, depmap, None);
        if head(pick).is_none() {
            cons(None, concat("cyclic type dependency involving: ", xal_tdecl_name(head(rem)).to_string()))
        } else {
            let td = head(pick);
            let tn = xal_tdecl_name(td);
            xal_tdecl_topo_sort_loop(tail(pick), allowed, map_put(emitted, tn, true), depmap, cons(td, acc))
        }
    }
}

/// Orders struct and data declarations so Lean sees every referenced type before its dependents.
pub fn xal_topo_sort_tdecls(tdecls: Val) -> Val {
    let tmap = xal_build_tdecl_name_map(tdecls, HashMap::new());
    let depmap = xal_build_tdecl_deps(tdecls, tmap, HashMap::new());
    xal_tdecl_topo_sort_loop(tdecls, tmap, HashMap::new(), depmap, None)
}

/// Pure-Int Expression Detector (for optional unboxed Int -> Int sibling emission)
/// Returns the 61-bit fixnum wrap modulus 2^61 computed via bigints to avoid fixnum overflow.
pub fn xal_fx_mod_const() -> Val {
    ((1048576 * 1048576) * 2097152)
}

/// Returns the signed 61-bit fixnum half-range 2^60.
pub fn xal_fx_half_const() -> Val {
    ((1048576 * 1048576) * 1048576)
}

/// Recognizes division and modulo operators that require nonzero divisors for total Int companions.
pub fn xal_div_op_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("/") {
        true
    } else if __xar_case_k == sym("mod") {
        true
    } else if __xar_case_k == sym("fx/") {
        true
    } else if __xar_case_k == sym("fxmod") {
        true
    } else {
        None
    }
}

/// Distinguishes fixnum division/modulo (whose divisor wraps mod 2^61) from unbounded division.
pub fn xal_fx_div_op_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("fx/") {
        true
    } else if __xar_case_k == sym("fxmod") {
        true
    } else {
        None
    }
}

/// Tests whether a literal divisor evaluates to zero (including multiples of 2^61 for fixnum ops).
pub fn xal_zero_lit_p(expr: Val, is_fx: Val) -> Val {
    if numberp(expr) {
        (if al_truthy(&(is_fx)) { (al_mod(expr, xal_fx_mod_const()) == 0) } else { (expr == 0) })
    } else {
        None
    }
}

/// Confirms a divisor is a compile-time nonzero integer literal so unboxed Int lowering cannot divide by zero.
pub fn xal_nonzero_lit_p(expr: Val, is_fx: Val) -> Val {
    (numberp(expr) && (!(al_truthy(&(xal_zero_lit_p(expr, is_fx))))))
}

/// Recognizes integer arithmetic/bitwise operators that strictly accept two arguments.
pub fn xal_int_bin_only_op_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("/") {
        true
    } else if __xar_case_k == sym("mod") {
        true
    } else if __xar_case_k == sym("fx/") {
        true
    } else if __xar_case_k == sym("fxmod") {
        true
    } else if __xar_case_k == sym("fxand") {
        true
    } else if __xar_case_k == sym("fxor") {
        true
    } else if __xar_case_k == sym("fxxor") {
        true
    } else if __xar_case_k == sym("fxshl") {
        true
    } else if __xar_case_k == sym("fxshr") {
        true
    } else if __xar_case_k == sym("fxmulhi") {
        true
    } else {
        None
    }
}

/// Recognizes integer arithmetic and bitwise operators eligible for unboxed Lean `Int` companion emission.
pub fn xal_int_arith_op_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("+") {
        true
    } else if __xar_case_k == sym("-") {
        true
    } else if __xar_case_k == sym("*") {
        true
    } else if __xar_case_k == sym("/") {
        true
    } else if __xar_case_k == sym("mod") {
        true
    } else if __xar_case_k == sym("fx+") {
        true
    } else if __xar_case_k == sym("fx-") {
        true
    } else if __xar_case_k == sym("fx*") {
        true
    } else if __xar_case_k == sym("fx/") {
        true
    } else if __xar_case_k == sym("fxmod") {
        true
    } else if __xar_case_k == sym("fxand") {
        true
    } else if __xar_case_k == sym("fxor") {
        true
    } else if __xar_case_k == sym("fxxor") {
        true
    } else if __xar_case_k == sym("fxshl") {
        true
    } else if __xar_case_k == sym("fxshr") {
        true
    } else if __xar_case_k == sym("fxmulhi") {
        true
    } else {
        None
    }
}

/// Recognizes numeric comparison operators eligible as conditions inside unboxed `Int` expressions.
pub fn xal_int_cmp_op_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("<") {
        true
    } else if __xar_case_k == sym(">") {
        true
    } else if __xar_case_k == sym("<=") {
        true
    } else if __xar_case_k == sym(">=") {
        true
    } else if __xar_case_k == sym("=") {
        true
    } else if __xar_case_k == sym("fx<") {
        true
    } else if __xar_case_k == sym("fx>") {
        true
    } else if __xar_case_k == sym("fx<=") {
        true
    } else if __xar_case_k == sym("fx>=") {
        true
    } else if __xar_case_k == sym("fx=") {
        true
    } else {
        None
    }
}

/// Checks whether an `if` test is a binary integer comparison over pure-Int subexpressions.
pub fn xal_pure_int_cond_p(expr: Val, vars: Val) -> Val {
    if pairp(expr) {
        if symbolp(head(expr)) {
            if al_truthy(&(xal_int_cmp_op_p(head(expr)))) {
                if (xal_proper_list_len(expr) == 3) {
                    if al_truthy(&(xal_pure_int_expr_p(nth(1, expr), vars))) {
                        xal_pure_int_expr_p(nth(2, expr), vars)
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

/// Verifies that every argument expression in an integer operator call is pure-Int.
pub fn xal_pure_int_args_p(args: Val, vars: Val) -> Val {
    if args.is_none() {
        true
    } else if al_truthy(&(xal_pure_int_expr_p(head(args), vars))) {
        xal_pure_int_args_p(tail(args), vars)
    } else {
        None
    }
}

/// Checks that all let/let* bindings in a pure-Int function have integer-compatible types and values.
pub fn xal_pure_int_binds_p(binds: Val, vars: Val, seq_p: Val) -> Val {
    if binds.is_none() {
        cons(true, vars)
    } else {
        let b = head(binds);
        let lp = (if (pairp(b) && (xal_proper_list_len(b) == 2)) { xal_let_lhs_parts(head(b)) } else { None });
        if ((!lp.is_none()) &&
            ((al_at(lp, 1)).is_none() || al_eq(xal_scalar_kind(al_at(lp, 2)), sym("int"))) &&
            al_truthy(&(xal_pure_int_expr_p(head(tail(b)), vars)))) {
            xal_pure_int_binds_p(tail(binds), (if al_truthy(&(seq_p)) { cons(al_at(lp, 0), vars) } else { vars }), seq_p)
        } else {
            cons(None, None)
        }
    }
}

/// Extracts bound variable names from a let binding list to extend the pure-Int variable environment.
pub fn xal_bind_names(binds: Val, acc: Val) -> Val {
    if binds.is_none() {
        acc
    } else {
        let b = head(binds);
        let vsym = (if pairp(b) { xal_let_lhs_sym(head(b)) } else { None });
        xal_bind_names(tail(binds), (if vsym.is_none() { acc } else { cons(vsym, acc) }))
    }
}

/// Decides whether an expression stays strictly within total unboxed `Int` arithmetic for companion emission.
pub fn xal_pure_int_expr_p(expr: Val, vars: Val) -> Val {
    if numberp(expr) {
        true
    } else if symbolp(expr) {
        (!((member(expr, vars)).is_none()))
    } else if (!pairp(expr)) {
        None
    } else if (!symbolp(head(expr))) {
        None
    } else if (!al_truthy(&(xal_proper_list_p(expr)))) {
        None
    } else {
        let hd = head(expr);
        let len_2 = xal_proper_list_len(expr);
        if al_truthy(&(xal_div_op_p(hd))) {
            if (len_2 == 3) {
                if al_truthy(&(xal_nonzero_lit_p(nth(2, expr), xal_fx_div_op_p(hd)))) {
                    xal_pure_int_expr_p(nth(1, expr), vars)
                } else {
                    None
                }
            } else {
                None
            }
        } else if al_truthy(&(xal_int_bin_only_op_p(hd))) {
            (if (len_2 == 3) { xal_pure_int_args_p(tail(expr), vars) } else { None })
        } else if al_truthy(&(xal_int_arith_op_p(hd))) {
            (if (len_2 >= 2) { xal_pure_int_args_p(tail(expr), vars) } else { None })
        } else if (al_eq(hd, sym("if")) && (len_2 == 4)) {
            if al_truthy(&(xal_pure_int_cond_p(nth(1, expr), vars))) {
                if al_truthy(&(xal_pure_int_expr_p(nth(2, expr), vars))) {
                    xal_pure_int_expr_p(nth(3, expr), vars)
                } else {
                    None
                }
            } else {
                None
            }
        } else if ((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let"))) &&
            (len_2 == 3) &&
            al_truthy(&(xal_proper_list_p(head(tail(expr)))))) {
            if al_truthy(&(xal_let_binds_no_dup_p(head(tail(expr)), HashMap::new()))) {
                {
                    let rb = xal_pure_int_binds_p(head(tail(expr)), vars, None);
                    if al_truthy(&(head(rb))) {
                        xal_pure_int_expr_p(nth(2, expr), xal_bind_names(head(tail(expr)), vars))
                    } else {
                        None
                    }
                }
            } else {
                None
            }
        } else if (al_eq(hd, sym("let*")) && (len_2 == 3) && al_truthy(&(xal_proper_list_p(head(tail(expr)))))) {
            let rb = xal_pure_int_binds_p(head(tail(expr)), vars, true);
            (if al_truthy(&(head(rb))) { xal_pure_int_expr_p(nth(2, expr), tail(rb)) } else { None })
        } else {
            None
        }
    }
}

/// Tests whether a function has a single-expression pure-Int body eligible for an unboxed `_int` sibling.
pub fn xal_defun_pure_int_p(d: Val) -> Val {
    let params = al_at(d, 1);
    let body = al_at(d, 2);
    (if (xal_proper_list_len(body) == 1) { xal_pure_int_expr_p(head(body), params) } else { None })
}

/// Identifies Lean 4 reserved words, tactics, and kernel axioms that must be suffixed when sanitizing names.
pub fn xal_lean_keyword_p(s: Val) -> Val {
    let n = s.len();
    if ((n < 2) || (n > 13)) {
        None
    } else {
        match al_at(s, 0) {
            97 => {
                ((s == "abbrev") || ((s == "axiom") || ((s == "at") || ((s == "as") || (s == "admit")))))
            }
            98 => {
                (s == "by")
            }
            99 => {
                ((s == "class") || ((s == "calc") || (s == "casesOn")))
            }
            100 => {
                ((s == "def") || ((s == "do") || (s == "deriving")))
            }
            101 => {
                (
                    (s == "end") ||
                    (
                        (s == "else") ||
                        ((s == "example") || ((s == "extends") || ((s == "exists") || (s == "export"))))
                    )
                )
            }
            102 => {
                (
                    (s == "fun") ||
                    ((s == "for") || ((s == "from") || ((s == "fuel") || ((s == "false") || (s == "forall")))))
                )
            }
            104 => {
                ((s == "have") || (s == "hiding"))
            }
            105 => {
                (
                    (s == "if") ||
                    ((s == "in") || ((s == "import") || ((s == "inductive") || ((s == "instance") || (s == "is")))))
                )
            }
            108 => {
                ((s == "let") || (s == "lemma"))
            }
            109 => {
                ((s == "match") || ((s == "mutual") || (s == "macro")))
            }
            110 => {
                ((s == "namespace") || ((s == "noncomputable") || (s == "noConfusion")))
            }
            111 => {
                ((s == "open") || ((s == "opaque") || (s == "of")))
            }
            112 => {
                ((s == "partial") || ((s == "private") || ((s == "protected") || (s == "prop"))))
            }
            114 => {
                ((s == "return") || ((s == "rec") || (s == "renaming")))
            }
            115 => {
                (
                    (s == "structure") ||
                    (
                        (s == "section") ||
                        (
                            (s == "show") ||
                            ((s == "syntax") || ((s == "set_option") || ((s == "sorry") || (s == "sorryAx"))))
                        )
                    )
                )
            }
            116 => {
                (
                    (s == "then") ||
                    ((s == "theorem") || ((s == "try") || ((s == "true") || ((s == "type") || (s == "to")))))
                )
            }
            117 => {
                ((s == "universe") || (s == "using"))
            }
            118 => {
                (s == "variable")
            }
            119 => {
                ((s == "with") || (s == "where"))
            }
            _ => {
                None
            }
        }
    }
}

/// Checks whether a byte is an ASCII alphanumeric or underscore allowed directly in Lean identifiers.
pub fn xal_is_ident_char(c: Val) -> Val {
    (
        ((c >= 97) && (c <= 122)) ||
        (((c >= 65) && (c <= 90)) || (((c >= 48) && (c <= 57)) || (c == 95)))
    )
}

/// Translates Alien punctuation characters (`-`, `?`, `!`, `+`, etc.) into readable Lean identifier fragments.
pub fn xal_san_char(c: Val) -> Val {
    if (c == 45) {
        "_"
    } else if (c == 46) {
        "_"
    } else if (c == 47) {
        "_"
    } else if (c == 63) {
        "_p"
    } else if (c == 33) {
        "_bang"
    } else if (c == 43) {
        "_plus"
    } else if (c == 42) {
        "_star"
    } else if (c == 61) {
        "_eq"
    } else if (c == 60) {
        "_lt"
    } else if (c == 62) {
        "_gt"
    } else {
        concat("_c", c.to_string(), "_")
    }
}

/// Sanitizes each byte of a symbol name into a Lean-safe identifier string.
pub fn xal_san_loop(s: Val, i: Val, n: Val, start: Val, acc: Val) -> Val {
    if (i >= n) {
        if (acc.is_none() && (start == 0)) {
            s
        } else {
            let acc1 = if (start < n) {
                cons((&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            bytes_concat(reverse(acc1))
        }
    } else {
        let c = al_at(s, i);
        if al_truthy(&(xal_is_ident_char(c))) {
            xal_san_loop(s, al_wrap((i + 1)), n, start, acc)
        } else {
            let acc1 = if (i > start) {
                cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            xal_san_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xal_san_char(c), acc1))
        }
    }
}

/// Maps an Alien top-level or type symbol to a Lean 4 identifier while avoiding keywords and reserved prefixes.
pub fn xal_lean_ident(sym_2: Val) -> Val {
    let raw = (if symbolp(sym_2) { sym_2.to_string() } else { sym_2 });
    let san = xal_san_loop(raw, 0, raw.len(), 0, None);
    let san1 = (if (san.len() == 0) { "v_empty" } else { san });
    let c0 = al_at(san1, 0);
    let san2 = (if ((c0 >= 48) && (c0 <= 57)) { concat("v_", san1) } else { san1 });
    let san3 = if (al_at(san2, 0) == 95) {
        if (al_truthy(&(xal_str_starts_with_p(san2, "__xal_"))) ||
                al_truthy(&(xal_str_starts_with_p(san2, "_xa_result"))) ||
                al_truthy(&(xal_str_starts_with_p(san2, "_h_req"))) ||
                (san2 == "_h") ||
                (san2 == "_")) {
            concat("u", san2)
        } else {
            san2
        }
    } else {
        san2
    };
    if al_truthy(&(xal_lean_keyword_p(san3))) {
        concat(san3, "_v")
    } else {
        san3
    }
}

/// Encode lexical identifiers injectively in a namespace reserved by
/// xal-lean-ident. A local cannot capture a different local or an emitted helper.
pub fn xal_var_encode_loop(raw: Val, i: Val, n: Val, start: Val, acc: Val) -> Val {
    if (i >= n) {
        if (acc.is_none() && (start == 0)) {
            raw
        } else {
            let acc1 = if (start < n) {
                cons((&raw[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            bytes_concat(reverse(acc1))
        }
    } else {
        let byte = al_at(raw, i);
        if (al_truthy(&(xal_is_ident_char(byte))) && (!(byte == 95))) {
            xal_var_encode_loop(raw, al_wrap((i + 1)), n, start, acc)
        } else {
            let acc1 = if (i > start) {
                cons((&raw[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            xal_var_encode_loop(raw, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(concat("_", byte.to_string(), "_"), acc1))
        }
    }
}

/// Encodes a local variable name injectively into the `__xal_var_` namespace so locals cannot clash or shadow helpers.
pub fn xal_lean_var(sym_2: Val) -> Val {
    let raw = sym_2.to_string();
    concat("__xal_var_", xal_var_encode_loop(raw, 0, raw.len(), 0, None))
}

/// Escapes quotes, backslashes, and control characters for Lean 4 string literals.
pub fn xal_esc_loop(s: Val, i: Val, n: Val, start: Val, acc: Val) -> Val {
    if (i >= n) {
        if (acc.is_none() && (start == 0)) {
            s
        } else {
            let acc1 = if (start < n) {
                cons((&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            bytes_concat(reverse(acc1))
        }
    } else {
        let c = al_at(s, i);
        let esc = {
            match c {
                34 => {
                    "\\\""
                }
                92 => {
                    "\\\\"
                }
                10 => {
                    "\\n"
                }
                13 => {
                    "\\r"
                }
                9 => {
                    "\\t"
                }
                _ => {
                    None
                }
            }
        };
        if esc.is_none() {
            xal_esc_loop(s, al_wrap((i + 1)), n, start, acc)
        } else {
            let acc1 = if (i > start) {
                cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            xal_esc_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(esc, acc1))
        }
    }
}

/// Wraps an Alien string in escaped double quotes for Lean 4 source emission.
pub fn xal_lean_str(s: Val) -> Val {
    concat("\"", xal_esc_loop(s, 0, s.len(), 0, None), "\"")
}

/// Injective model tag of a data variant: the length-prefixed type name fixes the type/variant boundary, so
/// (data a_b (c)) and (data a (b_c)) get distinct tags (__data_3:a_b:c vs __data_1:a:b_c).  Only this prefix ever
/// starts a tag; every other AVal.err message is a short fixed word (type, div0, not-fixnum, ...).
pub fn xal_data_tag(ty: Val, variant: Val) -> Val {
    concat("__data_", ty.to_string().len().to_string(), ":", ty.to_string(), ":", variant.to_string())
}

/// Formats a Lean 4 integer literal, parenthesizing negative numbers to prevent application precedence bugs.
pub fn xal_lean_int(n: Val) -> Val {
    if (n < 0) {
        concat("(", n.to_string(), ")")
    } else {
        n.to_string()
    }
}

/// Lists wildcard patterns for every `AVal` constructor to auto-generate off-diagonal `decAVal` branches.
pub fn xal_aval_ctor_pats() -> Val {
    vec![
        ".nil",
        ".int _",
        ".float _",
        ".str _",
        ".sym _",
        ".pair _ _",
        ".vec _",
        ".rawStruct _ _ _",
        ".i64vec _",
        ".f64vec _",
        ".f32vec _",
        ".i32vec _",
        ".u8vec _",
        ".map _",
        ".err _",
        ".strbuf _"
    ]
}

/// Prebuild the two fixed fragments of each disequality clause, sharing them across the matrix.
pub fn xal_decaval_fragments(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        xal_decaval_fragments(tail(ps), cons(cons(concat("  | ", p, ", "), concat(p, " => isFalse (by intro h; cases h)\n")), acc))
    }
}

/// Emit the off-diagonal clauses in constructor order, omitting the shared diagonal entry.
pub fn xal_decaval_offdiag_inner(p1: Val, all: Val, acc: Val) -> Val {
    if all.is_none() {
        acc
    } else {
        let p2 = head(all);
        xal_decaval_offdiag_inner(p1, tail(all), (if al_eq(p1, p2) { acc } else { cons(tail(p2), cons(head(p1), acc)) }))
    }
}

/// Assemble the complete matrix in one final join to keep Lean branch order stable.
pub fn xal_decaval_offdiag_loop(ps: Val, all: Val, acc: Val) -> Val {
    if ps.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xal_decaval_offdiag_loop(tail(ps), all, xal_decaval_offdiag_inner(head(ps), all, acc))
    }
}

/// Generate every distinct constructor case so `DecidableEq AVal` needs no overlapping catch-all.
pub fn xal_emit_decaval_offdiag() -> Val {
    let ps = xal_decaval_fragments(xal_aval_ctor_pats(), None);
    xal_decaval_offdiag_loop(ps, ps, None)
}

/// Wave-T11 `fixnump` prelude chunk: `t` exactly for an exact integer inside Alien's 61-bit tagged-fixnum range
/// [-2^60, 2^60 - 1], so a wider BigInt, a float and every non-number are nil and a true `fixnump` test soundly
/// narrows an `int` or `num` value into the `i64` domain.
// local
fn xal_emit_prelude_fix61() -> String {
    bytes_concat(
        vec![
            "@[simp] def aIsFix61 : AVal -> AVal\n",
            "  | AVal.int n => if decide (-1152921504606846976 ≤ n ∧ n ≤ 1152921504606846975) then aTrue else AVal.nil\n",
            "  | _ => AVal.nil\n"
        ]
    )
}

/// Declare the boxed value type shared by the model and the generated definitions.
// local
fn xal_emit_prelude_aval() -> String {
    bytes_concat(
        vec![
            "set_option linter.unusedVariables false\n",
            "set_option linter.unusedSectionVars false\n\n",
            "inductive AVal where\n",
            "  | nil : AVal\n",
            "  | int : Int -> AVal\n",
            "  | float : UInt64 -> AVal\n",
            "  | str : List UInt8 -> AVal\n",
            "  | sym : String -> AVal\n",
            "  | pair : AVal -> AVal -> AVal\n",
            "  | vec : List AVal -> AVal\n",
            "  | rawStruct : Nat -> String -> List AVal -> AVal\n",
            "  | i64vec : List Int -> AVal\n",
            "  | f64vec : List UInt64 -> AVal\n",
            "  | f32vec : List UInt32 -> AVal\n",
            "  | i32vec : List Int -> AVal\n",
            "  | u8vec : List Int -> AVal\n",
            "  | map : List (AVal × AVal) -> AVal\n",
            "  | err : String -> AVal\n",
            "  | strbuf : List UInt8 -> AVal\n",
            "  deriving Repr, BEq\n\n"
        ]
    )
}

/// Emit structural DecidableEq for AVal separately from runtime value equality.
// local
fn xal_emit_prelude_decidable_equality() -> String {
    bytes_concat(
        vec![
            "mutual\n",
            "def decAVal : (a b : AVal) -> Decidable (a = b)\n",
            "  | .nil, .nil => isTrue rfl\n",
            "  | .int a, .int b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .float a, .float b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .str a, .str b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .sym a, .sym b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .pair a1 a2, .pair b1 b2 =>\n",
            "    match decAVal a1 b1, decAVal a2 b2 with\n",
            "    | isTrue h1, isTrue h2 => isTrue (by subst h1; subst h2; rfl)\n",
            "    | isFalse h1, _ => isFalse (by intro he; cases he; exact h1 rfl)\n",
            "    | _, isFalse h2 => isFalse (by intro he; cases he; exact h2 rfl)\n",
            "  | .vec xs, .vec ys =>\n",
            "    match decAValList xs ys with\n",
            "    | isTrue h => isTrue (by subst h; rfl)\n",
            "    | isFalse h => isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .rawStruct k1 t1 xs, .rawStruct k2 t2 ys =>\n",
            "    if hk : k1 = k2 then\n",
            "      if ht : t1 = t2 then\n",
            "        match decAValList xs ys with\n",
            "        | isTrue h => isTrue (by subst hk; subst ht; subst h; rfl)\n",
            "        | isFalse h => isFalse (by intro he; cases he; exact h rfl)\n",
            "      else isFalse (by intro he; cases he; exact ht rfl)\n",
            "    else isFalse (by intro he; cases he; exact hk rfl)\n",
            "  | .i64vec xs, .i64vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .f64vec xs, .f64vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .f32vec xs, .f32vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .i32vec xs, .i32vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .u8vec xs, .u8vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .map xs, .map ys =>\n",
            "    match decAValPairs xs ys with\n",
            "    | isTrue h => isTrue (by subst h; rfl)\n",
            "    | isFalse h => isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .err a, .err b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            "  | .strbuf a, .strbuf b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
            xal_emit_decaval_offdiag(),
            "def decAValList : (xs ys : List AVal) -> Decidable (xs = ys)\n",
            "  | [], [] => isTrue rfl\n",
            "  | x :: xs, y :: ys =>\n",
            "    match decAVal x y, decAValList xs ys with\n",
            "    | isTrue h1, isTrue h2 => isTrue (by subst h1; subst h2; rfl)\n",
            "    | isFalse h1, _ => isFalse (by intro he; cases he; exact h1 rfl)\n",
            "    | _, isFalse h2 => isFalse (by intro he; cases he; exact h2 rfl)\n",
            "  | [], _ :: _ | _ :: _, [] => isFalse (by intro h; cases h)\n",
            "def decAValPairs : (xs ys : List (AVal × AVal)) -> Decidable (xs = ys)\n",
            "  | [], [] => isTrue rfl\n",
            "  | (k1, v1) :: xs, (k2, v2) :: ys =>\n",
            "    match decAVal k1 k2, decAVal v1 v2, decAValPairs xs ys with\n",
            "    | isTrue hk, isTrue hv, isTrue hr => isTrue (by subst hk; subst hv; subst hr; rfl)\n",
            "    | isFalse hk, _, _ => isFalse (by intro he; cases he; exact hk rfl)\n",
            "    | _, isFalse hv, _ => isFalse (by intro he; cases he; exact hv rfl)\n",
            "    | _, _, isFalse hr => isFalse (by intro he; cases he; exact hr rfl)\n",
            "  | [], _ :: _ | _ :: _, [] => isFalse (by intro h; cases h)\n",
            "end\n\n",
            "instance : DecidableEq AVal := decAVal\n\n"
        ]
    )
}

/// Declare the abstract interpreter for unmodelled values and the basic truth predicates.
// local
fn xal_emit_prelude_interpretation() -> String {
    bytes_concat(
        vec![
            "instance : Inhabited AVal := ⟨AVal.nil⟩\n",
            "-- Unspecified operations take an explicit interpretation, with no global instance or default result.\n",
            "class AValModel where\n",
            "  unmodelled : String -> AVal -> AVal\n",
            "  isPid : AVal -> Bool\n",
            "  isUnmodelledTag : String -> AVal -> Bool\n\n",
            "variable [AValModel]\n\n",
            "def aUnmodelled (tag : String) (v : AVal) : AVal := AValModel.unmodelled tag v\n\n",
            "-- Arithmetic over two UNVALIDATED ints could operate on floats at runtime; leave its result unspecified.\n",
            "def aUtdInt (op : String) (a b : Int) : Int :=\n",
            "  match aUnmodelled op (AVal.pair (AVal.int a) (AVal.int b)) with\n",
            "  | AVal.int n => n\n",
            "  | _ => 0\n\n",
            "abbrev aTrue : AVal := AVal.sym \"t\"\n",
            "@[simp] def aBool (b : Bool) : AVal := if b then aTrue else AVal.nil\n",
            "@[simp] def aTruth : AVal -> Bool | AVal.nil => false | _ => true\n",
            "@[simp] def aIsErr : AVal -> Bool | AVal.err _ => true | _ => false\n",
            "@[simp] theorem aTruth_aBool (b : Bool) : aTruth (aBool b) = b := by cases b <;> rfl\n\n"
        ]
    )
}

/// Emit exact arithmetic, wrapped fixnum operations, and scalar comparisons.
// local
fn xal_emit_prelude_numbers() -> String {
    bytes_concat(
        vec![
            "@[simp] def aAdd : AVal -> AVal -> AVal | AVal.int a, AVal.int b => AVal.int (a + b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a + Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
            "@[simp] def aSub : AVal -> AVal -> AVal | AVal.int a, AVal.int b => AVal.int (a - b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a - Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
            "@[simp] def aMul : AVal -> AVal -> AVal | AVal.int a, AVal.int b => AVal.int (a * b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a * Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
            "@[simp] def aDiv : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if b == 0 then AVal.err \"div0\" else AVal.int (Int.fdiv a b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a / Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
            "@[simp] def aMod : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if b == 0 then AVal.err \"div0\" else AVal.int (Int.fmod a b) | _, _ => AVal.err \"type\"\n",
            "abbrev aFxModVal : Int := 2305843009213693952\n",
            "abbrev aFxHalf   : Int := 1152921504606846976\n",
            "@[simp] def aIsFix (n : Int) : Bool := decide (n >= -aFxHalf ∧ n < aFxHalf)\n",
            "@[simp] def aFxWrap (n : Int) : Int :=\n",
            "  let m := Int.emod n aFxModVal\n",
            "  if m >= aFxHalf then m - aFxModVal else m\n",
            "@[simp] def aFxAddInt (a b : Int) : Int := aFxWrap (aFxWrap a + aFxWrap b)\n",
            "@[simp] def aFxSubInt (a b : Int) : Int := aFxWrap (aFxWrap a - aFxWrap b)\n",
            "@[simp] def aFxMulInt (a b : Int) : Int := aFxWrap (aFxWrap a * aFxWrap b)\n",
            "-- rt_b_fxmulhi: floor(a * b / 2^60) of the exact product, wrapped like fx* (only -2^60 * -2^60 wraps).\n",
            "@[simp] def aFxMulHiInt (a b : Int) : Int := aFxWrap (Int.fdiv (aFxWrap a * aFxWrap b) aFxHalf)\n",
            "@[simp] def aFxDivInt (a b : Int) : Int :=\n",
            "  let b' := aFxWrap b\n",
            "  if b' == 0 then 0 else aFxWrap (Int.fdiv (aFxWrap a) b')\n",
            "private theorem aFxWrap_of_bounds {n : Int} (h1 : -aFxHalf ≤ n) (h2 : n < aFxHalf) : aFxWrap n = n := by\n",
            "  simp only [aFxWrap, aFxModVal, aFxHalf] at *\n",
            "  by_cases hn : 0 ≤ n\n",
            "  · have hm : Int.emod n 2305843009213693952 = n := Int.emod_eq_of_lt hn (by omega)\n",
            "    rw [hm]; split <;> omega\n",
            "  · have hm : Int.emod n 2305843009213693952 = n + 2305843009213693952 := by\n",
            "      have h1 : Int.emod (n + 2305843009213693952) 2305843009213693952 = Int.emod n 2305843009213693952 :=\n",
            "        Int.add_emod_right n 2305843009213693952\n",
            "      rw [← h1]; exact Int.emod_eq_of_lt (by omega) (by omega)\n",
            "    rw [hm]; split <;> omega\n",
            "private theorem aFxWrap_bound_lo (n : Int) : -aFxHalf ≤ aFxWrap n := by\n",
            "  simp only [aFxWrap, aFxModVal, aFxHalf]\n",
            "  have h0 : 0 ≤ Int.emod n 2305843009213693952 := Int.emod_nonneg n (by omega)\n",
            "  have h1 : Int.emod n 2305843009213693952 < 2305843009213693952 := Int.emod_lt_of_pos n (by omega)\n",
            "  split <;> omega\n",
            "private theorem aFxWrap_bound_hi (n : Int) : aFxWrap n < aFxHalf := by\n",
            "  simp only [aFxWrap, aFxModVal, aFxHalf]\n",
            "  have h0 : 0 ≤ Int.emod n 2305843009213693952 := Int.emod_nonneg n (by omega)\n",
            "  have h1 : Int.emod n 2305843009213693952 < 2305843009213693952 := Int.emod_lt_of_pos n (by omega)\n",
            "  split <;> omega\n",
            "private theorem aFxWrap_idem (n : Int) : aFxWrap (aFxWrap n) = aFxWrap n :=\n",
            "  aFxWrap_of_bounds (aFxWrap_bound_lo n) (aFxWrap_bound_hi n)\n",
            "private theorem aFxWrap_aFxAddInt (a b : Int) : aFxWrap (aFxAddInt a b) = aFxAddInt a b := aFxWrap_idem _\n",
            "private theorem aFxWrap_aFxSubInt (a b : Int) : aFxWrap (aFxSubInt a b) = aFxSubInt a b := aFxWrap_idem _\n",
            "private theorem aFxWrap_aFxMulInt (a b : Int) : aFxWrap (aFxMulInt a b) = aFxMulInt a b := aFxWrap_idem _\n",
            "private theorem aFxWrap_aFxDivInt (a b : Int) : aFxWrap (aFxDivInt a b) = aFxDivInt a b := by\n",
            "  simp only [aFxDivInt]; split\n",
            "  · exact aFxWrap_of_bounds (by simp only [aFxHalf]; omega) (by simp only [aFxHalf]; omega)\n",
            "  · exact aFxWrap_idem _\n",
            "private theorem aFxMulInt_of_small {a b : Int} (ha0 : -1000000000 ≤ a) (ha1 : a ≤ 1000000000) (hb0 : -1000000000 ≤ b) (hb1 : b ≤ 1000000000) : aFxMulInt a b = a * b := by\n",
            "  have hwa : aFxWrap a = a := aFxWrap_of_bounds (by simp only [aFxHalf]; omega) (by simp only [aFxHalf]; omega)\n",
            "  have hwb : aFxWrap b = b := aFxWrap_of_bounds (by simp only [aFxHalf]; omega) (by simp only [aFxHalf]; omega)\n",
            "  have h1 : 0 ≤ (1000000000 + a) * (1000000000 - b) := Int.mul_nonneg (by omega) (by omega)\n",
            "  have h2 : 0 ≤ (1000000000 - a) * (1000000000 + b) := Int.mul_nonneg (by omega) (by omega)\n",
            "  have h3 : (1000000000 + a) * (1000000000 - b) + (1000000000 - a) * (1000000000 + b) = 2000000000000000000 - 2 * (a * b) := by grind\n",
            "  have h4 : 0 ≤ (1000000000 + a) * (1000000000 + b) := Int.mul_nonneg (by omega) (by omega)\n",
            "  have h5 : 0 ≤ (1000000000 - a) * (1000000000 - b) := Int.mul_nonneg (by omega) (by omega)\n",
            "  have h6 : (1000000000 + a) * (1000000000 + b) + (1000000000 - a) * (1000000000 - b) = 2000000000000000000 + 2 * (a * b) := by grind\n",
            "  have hp1 : -aFxHalf ≤ a * b := by simp only [aFxHalf]; omega\n",
            "  have hp2 : a * b < aFxHalf := by simp only [aFxHalf]; omega\n",
            "  simp only [aFxMulInt, hwa, hwb, aFxWrap_of_bounds hp1 hp2]\n",
            "@[simp] def aFxModInt (a b : Int) : Int :=\n",
            "  let b' := aFxWrap b\n",
            "  if b' == 0 then 0 else aFxWrap (Int.fmod (aFxWrap a) b')\n",
            "@[simp] def aFxAndInt (a b : Int) : Int :=\n",
            "  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat &&& (Int.emod b aFxModVal).toNat))\n",
            "@[simp] def aFxOrInt (a b : Int) : Int :=\n",
            "  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat ||| (Int.emod b aFxModVal).toNat))\n",
            "@[simp] def aFxXorInt (a b : Int) : Int :=\n",
            "  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat ^^^ (Int.emod b aFxModVal).toNat))\n",
            "@[simp] def aFxShlInt (a b : Int) : Int :=\n",
            "  let s := (Int.emod (aFxWrap b) 64).toNat\n",
            "  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat <<< s))\n",
            "@[simp] def aFxShrInt (a b : Int) : Int :=\n",
            "  let s := (Int.emod (aFxWrap b) 64).toNat\n",
            "  aFxWrap (Int.fdiv (aFxWrap a) ((2 : Int) ^ s))\n",
            "@[simp] def aFxAdd : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxAddInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxSub : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxSubInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxMul : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxMulInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxMulHi : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxMulHiInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxDiv : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if !(aIsFix a && aIsFix b) then AVal.err \"not-fixnum\" else if b == 0 then AVal.err \"div0\" else AVal.int (aFxWrap (Int.fdiv a b)) | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxMod : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if !(aIsFix a && aIsFix b) then AVal.err \"not-fixnum\" else if b == 0 then AVal.err \"div0\" else AVal.int (aFxWrap (Int.fmod a b)) | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxAnd : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxAndInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxOr  : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxOrInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxXor : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxXorInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxShl : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxShlInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxShr : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxShrInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxShlLit : AVal -> Int -> AVal | AVal.int a, k => if aIsFix a then AVal.int (aFxShlInt a k) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxShrLit : AVal -> Int -> AVal | AVal.int a, k => if aIsFix a then AVal.int (aFxShrInt a k) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aLt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a < b)) | AVal.float a, AVal.float b => aBool (Float.ofBits a < Float.ofBits b) | _, _ => AVal.err \"type\"\n",
            "@[simp] def aGt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a > b)) | AVal.float a, AVal.float b => aBool (Float.ofBits b < Float.ofBits a) | _, _ => AVal.err \"type\"\n",
            "@[simp] def aLe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a <= b)) | _, _ => AVal.err \"type\"\n",
            "@[simp] def aGe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a >= b)) | _, _ => AVal.err \"type\"\n",
            "@[simp] def aNumEq : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a = b)) | AVal.float a, AVal.float b => aBool (Float.ofBits a == Float.ofBits b) | _, _ => AVal.err \"type\"\n",
            "@[simp] def aFxLt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a < b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxGt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a > b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxLe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a <= b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxGe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a >= b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aFxEq : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a = b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
            "@[simp] def aEq : AVal -> AVal -> AVal\n",
            "  | AVal.nil, AVal.nil => aTrue\n",
            "  | AVal.sym a, AVal.sym b => aBool (decide (a = b))\n",
            "  | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a = b)) else if aIsFix a || aIsFix b then AVal.nil else AVal.err \"eq-bigint\"\n",
            "  | AVal.nil, _ | _, AVal.nil | AVal.sym _, _ | _, AVal.sym _ => AVal.nil\n",
            "  | AVal.int a, _ => if aIsFix a then AVal.nil else AVal.err \"eq-bigint\"\n",
            "  | _, AVal.int b => if aIsFix b then AVal.nil else AVal.err \"eq-bigint\"\n",
            "  | _, _ => AVal.err \"eq-heap\"\n"
        ]
    )
}

/// Emit recursive value equality and the NaN scans used by equality and map operations.
// local
fn xal_emit_prelude_value_equality() -> String {
    bytes_concat(
        vec![
            "@[simp] def aPairListAny (p : AVal × AVal -> Bool) : List (AVal × AVal) -> Bool\n",
            "  | [] => false\n",
            "  | hd :: tl => p hd || aPairListAny p tl\n",
            "@[simp] def aPairListAll (p : AVal × AVal -> Bool) : List (AVal × AVal) -> Bool\n",
            "  | [] => true\n",
            "  | hd :: tl => p hd && aPairListAll p tl\n",
            "@[simp] def aF64ListEq : List UInt64 -> List UInt64 -> Bool\n",
            "  | [], [] => true\n",
            "  | x :: xs, y :: ys => (Float.ofBits x == Float.ofBits y) && aF64ListEq xs ys\n",
            "  | _, _ => false\n",
            "@[simp] def aF32ListEq : List UInt32 -> List UInt32 -> Bool\n",
            "  | [], [] => true\n",
            "  | x :: xs, y :: ys => ((Float32.ofBits x).toFloat == (Float32.ofBits y).toFloat) && aF32ListEq xs ys\n",
            "  | _, _ => false\n",
            "mutual\n",
            "@[simp] def aValEq : AVal -> AVal -> Bool\n",
            "  | .nil, .nil => true\n",
            "  | .int a, .int b => decide (a = b)\n",
            "  | .float a, .float b => Float.ofBits a == Float.ofBits b\n",
            "  | .str a, .str b => decide (a = b)\n",
            "  | .sym a, .sym b => decide (a = b)\n",
            "  | .pair a1 a2, .pair b1 b2 => aValEq a1 b1 && aValEq a2 b2\n",
            "  | .vec xs, .vec ys => aValListEq xs ys\n",
            "  | .rawStruct k1 t1 xs, .rawStruct k2 t2 ys => decide (k1 = k2 ∧ t1 = t2) && aValListEq xs ys\n",
            "  | .rawStruct _ t xs, .vec (.sym t' :: ys) => decide (t = t') && aValListEq xs ys\n",
            "  | .vec (.sym t' :: xs), .rawStruct _ t ys => decide (t' = t) && aValListEq xs ys\n",
            "  | .i64vec xs, .i64vec ys => decide (xs = ys)\n",
            "  | .f64vec xs, .f64vec ys => aF64ListEq xs ys\n",
            "  | .f32vec xs, .f32vec ys => aF32ListEq xs ys\n",
            "  | .i32vec xs, .i32vec ys => decide (xs = ys)\n",
            "  | .u8vec xs, .u8vec ys => decide (xs = ys)\n",
            "  | .map xs, .map ys => aMapFwdEq xs ys && aPairListAll (fun q => aMapMemEq xs q.1 q.2) ys\n",
            "  | .err a, .err b => decide (a = b)\n",
            "  | _, _ => false\n",
            "@[simp] def aValListEq : List AVal -> List AVal -> Bool\n",
            "  | [], [] => true\n",
            "  | x :: xs, y :: ys => aValEq x y && aValListEq xs ys\n",
            "  | _, _ => false\n",
            "@[simp] def aMapFwdEq : List (AVal × AVal) -> List (AVal × AVal) -> Bool\n",
            "  | [], _ => true\n",
            "  | (k, v) :: rest, ys => aPairListAny (fun q => aValEq k q.1 && aValEq v q.2) ys && aMapFwdEq rest ys\n",
            "@[simp] def aMapMemEq : List (AVal × AVal) -> AVal -> AVal -> Bool\n",
            "  | [], _, _ => false\n",
            "  | (k, v) :: rest, k', v' => (aValEq k k' && aValEq v v') || aMapMemEq rest k' v'\n",
            "end\n",
            "@[simp] def aF64IsNaN (b : UInt64) : Bool :=\n",
            "  ((b &&& (0x7FF0000000000000 : UInt64)) == (0x7FF0000000000000 : UInt64)) &&\n",
            "  ((b &&& (0x000FFFFFFFFFFFFF : UInt64)) != (0 : UInt64))\n",
            "@[simp] def aF32IsNaN (b : UInt32) : Bool :=\n",
            "  ((b &&& (0x7F800000 : UInt32)) == (0x7F800000 : UInt32)) &&\n",
            "  ((b &&& (0x007FFFFF : UInt32)) != (0 : UInt32))\n",
            "@[simp] def aF64ListHasNaN : List UInt64 -> Bool\n",
            "  | [] => false\n",
            "  | x :: xs => aF64IsNaN x || aF64ListHasNaN xs\n",
            "@[simp] def aF32ListHasNaN : List UInt32 -> Bool\n",
            "  | [] => false\n",
            "  | x :: xs => aF32IsNaN x || aF32ListHasNaN xs\n",
            "mutual\n",
            "-- A builder is also opaque here: runtime `equal` on a strbuf is unspecified, so every comparison with one\n",
            "-- (equal, case, assoc, member, map keys) stays model-dependent.\n",
            "@[simp] def aHasNaN : AVal -> Bool\n",
            "  | .float b => aF64IsNaN b\n",
            "  | .strbuf _ => true\n",
            "  | .f64vec xs => aF64ListHasNaN xs\n",
            "  | .f32vec xs => aF32ListHasNaN xs\n",
            "  | .pair a b => aHasNaN a || aHasNaN b\n",
            "  | .vec xs => aHasNaNList xs\n",
            "  | .rawStruct _ _ xs => aHasNaNList xs\n",
            "  | .map xs => aHasNaNPairs xs\n",
            "  | _ => false\n",
            "@[simp] def aHasNaNList : List AVal -> Bool\n",
            "  | [] => false\n",
            "  | x :: xs => aHasNaN x || aHasNaNList xs\n",
            "@[simp] def aHasNaNPairs : List (AVal × AVal) -> Bool\n",
            "  | [] => false\n",
            "  | (k, v) :: xs => aHasNaN k || aHasNaN v || aHasNaNPairs xs\n",
            "end\n"
        ]
    )
}

/// Recognize the length-prefixed marker used for runtime ADT tags.
// local
fn xal_emit_prelude_data_tag_marker() -> String {
    bytes_concat(
        vec![
            "@[simp] def aIsDataTagStr (s : String) : Bool :=\n",
            "  match s.toList with\n",
            "  | '_' :: '_' :: 'd' :: 'a' :: 't' :: 'a' :: '_' :: _ => true\n",
            "  | _ => false\n"
        ]
    )
}

/// Emit guarded equality, pattern matching, and basic pair and predicate operations.
// local
fn xal_emit_prelude_matching() -> String {
    bytes_concat(
        vec![
            "mutual\n",
            "@[simp] def aHasDataTagIntCmp : AVal -> AVal -> Bool\n",
            "  | .err s, .int _ => aIsDataTagStr s\n",
            "  | .int _, .err s => aIsDataTagStr s\n",
            "  | .pair a1 a2, .pair b1 b2 => aHasDataTagIntCmp a1 b1 || aHasDataTagIntCmp a2 b2\n",
            "  | .vec xs, .vec ys => decide (xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
            "  | .rawStruct _ t xs, .vec (.sym t' :: ys) => decide (t = t' ∧ xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
            "  | .vec (.sym t' :: xs), .rawStruct _ t ys => decide (t' = t ∧ xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
            "  | .rawStruct k1 t1 xs, .rawStruct k2 t2 ys => decide (k1 = k2 ∧ t1 = t2 ∧ xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
            "  | .map xs, .map ys => aHasDataTagIntCmpMap xs ys\n",
            "  | _, _ => false\n",
            "@[simp] def aHasDataTagIntCmpList : List AVal -> List AVal -> Bool\n",
            "  | [], [] => false\n",
            "  | x :: xs, y :: ys => aHasDataTagIntCmp x y || aHasDataTagIntCmpList xs ys\n",
            "  | _, _ => false\n",
            "@[simp] def aHasDataTagIntCmpMap : List (AVal × AVal) -> List (AVal × AVal) -> Bool\n",
            "  | [], _ => false\n",
            "  | (k, v) :: rest, ys => aPairListAny (fun q => aHasDataTagIntCmp k q.1 || aHasDataTagIntCmp v q.2) ys || aHasDataTagIntCmpMap rest ys\n",
            "end\n",
            "@[simp] def aEqual (a b : AVal) : AVal :=\n",
            "  if aHasNaN a || aHasNaN b then aUnmodelled \"equal-nan\" (AVal.pair a b)\n",
            "  else if aHasDataTagIntCmp a b then aUnmodelled \"equal-data-tag\" (AVal.pair a b)\n",
            "  else aBool (aValEq a b)\n",
            "-- An undecidable key comparison yields a marker over the scrutinee AND every remaining key: a 1-element list\n",
            "-- keeps the single-key \"case-opaque\" form expected by `alien-fuzz`'s `aCaseHit_int`, while multi-key lists use\n",
            "-- \"case-opaque-list\" over the remaining vector so neither later keys nor a 1-key vector can collide.\n",
            "@[simp] def aCaseHit (sc : AVal) : List AVal -> AVal\n",
            "  | [] => AVal.nil\n",
            "  | [k] =>\n",
            "    if aHasNaN sc || aHasNaN k || aHasDataTagIntCmp sc k then aUnmodelled \"case-opaque\" (AVal.pair sc k)\n",
            "    else if aValEq sc k then aTrue\n",
            "    else AVal.nil\n",
            "  | k :: k2 :: rest =>\n",
            "    if aHasNaN sc || aHasNaN k || aHasDataTagIntCmp sc k then aUnmodelled \"case-opaque-list\" (AVal.pair sc (AVal.vec (k :: k2 :: rest)))\n",
            "    else if aValEq sc k then aTrue\n",
            "    else aCaseHit sc (k2 :: rest)\n",
            "@[simp] def aPatEq (a b : AVal) : Option Bool :=\n",
            "  if aHasNaN a || aHasNaN b || aHasDataTagIntCmp a b then none else some (aValEq a b)\n",
            "@[simp] def aPatAnd : Option Bool -> Option Bool -> Option Bool\n",
            "  | some false, _ => some false\n",
            "  | some true, b => b\n",
            "  | none, some false => some false\n",
            "  | none, _ => none\n",
            "@[simp] def aPatOr : Option Bool -> Option Bool -> Option Bool\n",
            "  | some true, _ => some true\n",
            "  | some false, b => b\n",
            "  | none, _ => none\n",
            "-- Selects a `match` arm from its pattern test: a decided test picks the arm or the fallthrough outright, while\n",
            "-- an undecidable (none) test yields the model-dependent marker u, so BOTH the arm body and the fallthrough stay\n",
            "-- live under `if aTruth ...` and neither side's free variables can be discarded by the model.\n",
            "@[simp] def aPatTake : Option Bool -> AVal -> AVal\n",
            "  | some true, _ => aTrue\n",
            "  | some false, _ => AVal.nil\n",
            "  | none, u => u\n\n",
            "@[simp] def aCons (h t : AVal) : AVal := AVal.pair h t\n",
            "@[simp] def aCar : AVal -> AVal | AVal.pair h _ => h | _ => AVal.nil\n",
            "@[simp] def aListHeadOr : AVal -> AVal -> AVal | AVal.pair h _, _ => h | AVal.nil, d => d | _, _ => AVal.err \"list-head-or\"\n",
            "@[simp] def aCdr : AVal -> AVal | AVal.pair _ t => t | _ => AVal.nil\n",
            "@[simp] def aCadr (x : AVal) : AVal := aCar (aCdr x)\n",
            "@[simp] def aCddr (x : AVal) : AVal := aCdr (aCdr x)\n",
            "@[simp] def aCaar (x : AVal) : AVal := aCar (aCar x)\n",
            "@[simp] def aCdar (x : AVal) : AVal := aCdr (aCar x)\n",
            "@[simp] def aList : List AVal -> AVal | [] => AVal.nil | h :: t => AVal.pair h (aList t)\n",
            "@[simp] def aNull : AVal -> AVal | AVal.nil => aTrue | _ => AVal.nil\n",
            "@[simp] def aNot (x : AVal) : AVal := aBool (!aTruth x)\n",
            "@[simp] def aPairp : AVal -> AVal | AVal.pair _ _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aNumP : AVal -> AVal | AVal.int _ => aTrue | _ => AVal.nil\n",
            xal_emit_prelude_fix61(),
            "@[simp] def aSymP : AVal -> AVal | AVal.sym _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aStrP : AVal -> AVal | AVal.str _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aVecP : AVal -> AVal | AVal.vec _ => aTrue | AVal.rawStruct _ _ _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aI64VecP : AVal -> AVal | AVal.i64vec _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aF64VecP : AVal -> AVal | AVal.f64vec _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aF32VecP : AVal -> AVal | AVal.f32vec _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aI32VecP : AVal -> AVal | AVal.i32vec _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aU8VecP : AVal -> AVal | AVal.u8vec _ => aTrue | _ => AVal.nil\n",
            "@[simp] def aMapP : AVal -> AVal | AVal.map _ => aTrue | _ => AVal.nil\n\n"
        ]
    )
}

/// Emit map operations and the disjoint-key rewrite laws in the equality stage.
// local
fn xal_emit_prelude_maps() -> String {
    bytes_concat(
        vec![
            "-- Keep common scalar keys reducible in kernel computations. Compound keys use native structural equality.\n",
            "@[simp] def aKeyEq : AVal -> AVal -> Bool\n",
            "  | .sym x, .sym y => decide (x = y)\n",
            "  | .str x, .str y => decide (x = y)\n",
            "  | .int x, .int y => decide (x = y)\n",
            "  | .nil, .nil => true\n",
            "  | x, y => aValEq x y\n",
            "@[simp] def aMapEmpty : AVal := AVal.map []\n",
            "@[simp] def aMapAnyDataTagCmp (k : AVal) : List (AVal × AVal) -> Bool\n",
            "  | [] => false\n",
            "  | (k', _) :: rest => aHasDataTagIntCmp k k' || aMapAnyDataTagCmp k rest\n",
            "@[simp] theorem aMapAnyDataTagCmp_sym (s : String) (kvs : List (AVal × AVal)) :\n",
            "    aMapAnyDataTagCmp (AVal.sym s) kvs = false := by\n",
            "  induction kvs with | nil => rfl | cons hd tl ih => simp [aMapAnyDataTagCmp, aHasDataTagIntCmp, ih]\n",
            "@[simp] theorem aMapAnyDataTagCmp_str (s : List UInt8) (kvs : List (AVal × AVal)) :\n",
            "    aMapAnyDataTagCmp (AVal.str s) kvs = false := by\n",
            "  induction kvs with | nil => rfl | cons hd tl ih => simp [aMapAnyDataTagCmp, aHasDataTagIntCmp, ih]\n",
            "@[simp] theorem aMapAnyDataTagCmp_nil (kvs : List (AVal × AVal)) :\n",
            "    aMapAnyDataTagCmp AVal.nil kvs = false := by\n",
            "  induction kvs with | nil => rfl | cons hd tl ih => simp [aMapAnyDataTagCmp, aHasDataTagIntCmp, ih]\n",
            "@[simp] def aMapGetList (k : AVal) : List (AVal × AVal) -> AVal\n",
            "  | [] => AVal.nil\n",
            "  | (k', v') :: rest => if aKeyEq k k' then v' else aMapGetList k rest\n",
            "@[simp] def aMapGet : AVal -> AVal -> AVal\n",
            "  | AVal.map kvs, k => if aHasNaN k then aUnmodelled \"map-get-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-get-data-tag\" (AVal.pair (AVal.map kvs) k) else aMapGetList k kvs\n",
            "  | _, _ => AVal.nil\n",
            "@[simp] def aMapGetOrList (k d : AVal) : List (AVal × AVal) -> AVal\n",
            "  | [] => d\n",
            "  | (k', v') :: rest => if aKeyEq k k' then v' else aMapGetOrList k d rest\n",
            "-- Wave-T15: call-by-value `map-get-or` evaluates all three arguments, so an error in any of them propagates\n",
            "-- even when the key is present (a trapping default is never discarded).\n",
            "@[simp] def aMapGetOr : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.err e, _, _ => AVal.err e\n",
            "  | _, AVal.err e, _ => AVal.err e\n",
            "  | _, _, AVal.err e => AVal.err e\n",
            "  | AVal.map kvs, k, d => if aHasNaN k then aUnmodelled \"map-get-or-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-get-or-data-tag\" (AVal.pair (AVal.map kvs) k) else aMapGetOrList k d kvs\n",
            "  | _, _, _ => AVal.err \"map-get-or\"\n",
            "@[simp] def aMapRemoveList (k : AVal) : List (AVal × AVal) -> List (AVal × AVal)\n",
            "  | [] => []\n",
            "  | (k', v') :: rest => if aKeyEq k k' then aMapRemoveList k rest else (k', v') :: aMapRemoveList k rest\n",
            "@[simp] def aMapPut : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.map kvs, k, v => if aHasNaN k then aUnmodelled \"map-put-nan\" (AVal.pair (AVal.map kvs) (AVal.pair k v)) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-put-data-tag\" (AVal.pair (AVal.map kvs) (AVal.pair k v)) else AVal.map ((k, v) :: aMapRemoveList k kvs)\n",
            "  | m, k, v => if aHasNaN k then aUnmodelled \"map-put-nan\" (AVal.pair m (AVal.pair k v)) else AVal.map [(k, v)]\n",
            "@[simp] def aMapHasList (k : AVal) : List (AVal × AVal) -> Bool\n",
            "  | [] => false\n",
            "  | (k', _) :: rest => if aKeyEq k k' then true else aMapHasList k rest\n",
            "@[simp] def aMapHas : AVal -> AVal -> AVal\n",
            "  | AVal.map kvs, k => if aHasNaN k then aUnmodelled \"map-has-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-has-data-tag\" (AVal.pair (AVal.map kvs) k) else aBool (aMapHasList k kvs)\n",
            "  | _, _ => AVal.nil\n",
            "@[simp] def aMapDel : AVal -> AVal -> AVal\n",
            "  | AVal.map kvs, k => if aHasNaN k then aUnmodelled \"map-del-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-del-data-tag\" (AVal.pair (AVal.map kvs) k) else AVal.map (aMapRemoveList k kvs)\n",
            "  | _, _ => AVal.map []\n",
            "@[simp] def aMapLen : AVal -> AVal | AVal.map kvs => AVal.int kvs.length | _ => AVal.nil\n",
            "-- Wave-T15 record predicates: boolean presence, no duplicate keys, and the entry count as a Nat.\n",
            "@[simp] def aMapHasB : AVal -> AVal -> Bool | AVal.map kvs, k => aMapHasList k kvs | _, _ => false\n",
            "@[simp] def aMapNoDupList : List (AVal × AVal) -> Bool\n",
            "  | [] => true\n",
            "  | (k, _) :: rest => !(aMapHasList k rest) && aMapNoDupList rest\n",
            "@[simp] def aMapNoDup : AVal -> Bool | AVal.map kvs => aMapNoDupList kvs | _ => false\n",
            "@[simp] def aMapLenN : AVal -> Nat | AVal.map kvs => kvs.length | _ => 0\n",
            "-- Distinct key classes share no matching stored key.\n",
            "def aKeysDisjoint (k1 k2 : AVal) : Prop :=\n",
            "  aKeyEq k2 k1 = false ∧ ∀ key, aKeyEq k1 key = true → aKeyEq k2 key = false\n",
            "@[simp] theorem aMapGetList_remove_ne (k1 k2 : AVal) (kvs : List (AVal × AVal)) (h : aKeysDisjoint k1 k2) :\n",
            "    aMapGetList k2 (aMapRemoveList k1 kvs) = aMapGetList k2 kvs := by\n",
            "  induction kvs with\n",
            "  | nil => rfl\n",
            "  | cons hd tl ih =>\n",
            "    obtain ⟨k, v⟩ := hd\n",
            "    cases hk : aKeyEq k1 k with\n",
            "    | false => simp [-aKeyEq, aMapGetList, aMapRemoveList, hk, ih]\n",
            "    | true => simp [-aKeyEq, aMapGetList, aMapRemoveList, hk, h.2 k hk, ih]\n",
            "@[simp] theorem aMapGetOrList_remove_ne (k1 k2 d : AVal) (kvs : List (AVal × AVal)) (h : aKeysDisjoint k1 k2) :\n",
            "    aMapGetOrList k2 d (aMapRemoveList k1 kvs) = aMapGetOrList k2 d kvs := by\n",
            "  induction kvs with\n",
            "  | nil => rfl\n",
            "  | cons hd tl ih =>\n",
            "    obtain ⟨k, v⟩ := hd\n",
            "    cases hk : aKeyEq k1 k with\n",
            "    | false => simp [-aKeyEq, aMapGetOrList, aMapRemoveList, hk, ih]\n",
            "    | true => simp [-aKeyEq, aMapGetOrList, aMapRemoveList, hk, h.2 k hk, ih]\n",
            "@[simp] theorem aMapHasList_remove_ne (k1 k2 : AVal) (kvs : List (AVal × AVal)) (h : aKeysDisjoint k1 k2) :\n",
            "    aMapHasList k2 (aMapRemoveList k1 kvs) = aMapHasList k2 kvs := by\n",
            "  induction kvs with\n",
            "  | nil => rfl\n",
            "  | cons hd tl ih =>\n",
            "    obtain ⟨k, v⟩ := hd\n",
            "    cases hk : aKeyEq k1 k with\n",
            "    | false => simp [-aKeyEq, aMapHasList, aMapRemoveList, hk, ih]\n",
            "    | true => simp [-aKeyEq, aMapHasList, aMapRemoveList, hk, h.2 k hk, ih]\n"
        ]
    )
}

/// Emit vector reads and runtime shape guards for typed values.
// local
fn xal_emit_prelude_shapes() -> String {
    bytes_concat(
        vec![
            "-- aVecRaw: raw element read (used only by data-constructor tag tests). A data-constructor tag is a runtime-assigned\n",
            "-- numeric id (compilation dependent, printed as a number), modelled by the err marker `AVal.err tag`; aVecRef therefore\n",
            "-- returns the model-dependent aUnmodelled for any err element (a data tag, or the product of a trap).\n",
            "@[simp] def aVecRaw : AVal -> AVal -> AVal\n",
            "  | AVal.err e, _ => AVal.err e\n",
            "  | AVal.vec xs, AVal.int i =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil else (xs[ridx.toNat]?.getD AVal.nil)\n",
            "  | AVal.rawStruct _ tag fs, AVal.int i =>\n",
            "    let xs := AVal.sym tag :: fs\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil else (xs[ridx.toNat]?.getD AVal.nil)\n",
            "  | _, _ => AVal.nil\n",
            "@[simp] def aVecRef (v i : AVal) : AVal :=\n",
            "  match aVecRaw v i with\n",
            "  | AVal.err _ => aUnmodelled \"vec-ref-err\" (AVal.pair v i)\n",
            "  | x => x\n",
            "@[simp] def aPatDataTag (sv : AVal) (tag : String) : Option Bool :=\n",
            "  match aVecRaw sv (AVal.int 0) with\n",
            "  | AVal.err t => if aIsDataTagStr t then some (decide (t = tag)) else some false\n",
            "  | AVal.int _ => none\n",
            "  | _ => some false\n",
            "@[simp] def aVecGetOr (v i d : AVal) : AVal :=\n",
            "  match v, i with\n",
            "  | AVal.err _, _ => aUnmodelled \"vec-get-or-err\" (AVal.pair v i)\n",
            "  | AVal.vec xs, AVal.int idx =>\n",
            "    let ridx := if idx < 0 then idx + Int.ofNat xs.length else idx\n",
            "    if ridx < 0 then d\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | none => d\n",
            "      | some (AVal.err _) => aUnmodelled \"vec-get-or-err\" (AVal.pair v i)\n",
            "      | some x => x\n",
            "  | AVal.vec _, _ => AVal.err \"vec-get-or-index\"\n",
            "  | AVal.rawStruct _ tag fs, AVal.int idx =>\n",
            "    let xs := AVal.sym tag :: fs\n",
            "    let ridx := if idx < 0 then idx + Int.ofNat xs.length else idx\n",
            "    if ridx < 0 then d\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | none => d\n",
            "      | some (AVal.err _) => aUnmodelled \"vec-get-or-err\" (AVal.pair v i)\n",
            "      | some x => x\n",
            "  | AVal.rawStruct _ _ _, _ => AVal.err \"vec-get-or-index\"\n",
            "  | _, _ => AVal.err \"vec-get-or-vec\"\n",
            "@[simp] def aVecLen : AVal -> AVal\n",
            "  | AVal.vec xs => AVal.int xs.length\n",
            "  | AVal.rawStruct _ _ fs => AVal.int (fs.length + 1)\n",
            "  | _ => AVal.nil\n",
            "-- Typed i64 range guards (runtime: a typed i64 parameter / return / struct or data field outside the 61-bit fixnum range\n",
            "-- raises \"i64 overflow\"; all-i64 (raw) struct fields accept the full signed 64-bit range; a non-integer raises a type\n",
            "-- error).  A violated guard yields the unspecified-behaviour marker AVal.err or model-dependent aUnmodelled.\n",
            "@[simp] def aIn61 : AVal -> Bool\n",
            "  | AVal.int n => decide (-1152921504606846976 <= n ∧ n <= 1152921504606846975)\n",
            "  | _ => false\n",
            "@[simp] def aIn64 : AVal -> Bool\n",
            "  | AVal.int n => decide (-9223372036854775808 <= n ∧ n <= 9223372036854775807)\n",
            "  | _ => false\n",
            "-- Wave-T11 exact `int` and numeric `num`: an `int` is an arbitrary-precision mathematical integer with NO\n",
            "-- fix61 range (a typed `int` parameter / return / field only has to BE an integer at runtime), and a `num`\n",
            "-- is the numeric union i64 | int | f64.  Neither carries a 61-bit assumption, so no fx wrap/trap fact is\n",
            "-- ever available from them; the extractor fails closed on every fx op over `int` and on all arithmetic\n",
            "-- over `num` instead of modelling it.\n",
            "@[simp] def aIsInt : AVal -> Bool | AVal.int _ => true | _ => false\n",
            "@[simp] def aIsNum : AVal -> Bool | AVal.int _ => true | AVal.float _ => true | _ => false\n",
            "@[simp] def aGuard (ok : Bool) (v : AVal) : AVal := if ok then v else AVal.err \"i64-range\"\n",
            "@[simp] def aRet61 (v : AVal) : AVal := if aIn61 v then v else AVal.err \"i64-range\"\n",
            "@[simp] def aGuardTy (ok : Bool) (x v : AVal) : AVal := if ok then v else aUnmodelled \"type\" (AVal.pair x v)\n",
            "@[simp] def aGuardUnion (ok : Bool) (x v : AVal) : AVal := if ok then v else aUnmodelled \"union\" (AVal.pair x v)\n",
            "@[simp] def aGuardUnmodelled (tag : String) (x v : AVal) : AVal := aUnmodelled tag (AVal.pair x v)\n",
            "@[simp] def aGuardOptUnmodelled (tag : String) (x v : AVal) : AVal :=\n",
            "  match x with\n",
            "  | AVal.nil => v\n",
            "  | _ => aUnmodelled tag (AVal.pair x v)\n",
            "def aIsPid (v : AVal) : Bool := AValModel.isPid v\n"
        ]
    )
}

/// Connect the truth predicate to the canonical true and nil values.
// local
fn xal_emit_prelude_truth_if() -> String {
    bytes_concat(vec!["@[simp] theorem aTruth_if_true_nil (b : Bool) : (match (if b = true then aTrue else AVal.nil) with | AVal.nil => false | _ => true) = b := by cases b <;> rfl\n"])
}

/// Emit vector writes and the remaining typed container and data guards.
// local
fn xal_emit_prelude_shape_predicates() -> String {
    bytes_concat(
        vec![
            "def aIsUnmodelledTag (tag : String) (v : AVal) : Bool := AValModel.isUnmodelledTag tag v\n",
            "@[simp] def aIsBoolMember : AVal -> Bool\n",
            "  | AVal.nil => true\n",
            "  | AVal.sym \"t\" => true\n",
            "  | v => aIsUnmodelledTag \"bool\" v\n",
            "@[simp] def aIsUnion : List (AVal -> Bool) -> AVal -> Bool\n",
            "  | [], _ => false\n",
            "  | p :: ps, v => p v || aIsUnion ps v\n",
            "@[simp] def aIsFloat : AVal -> Bool | AVal.float _ => true | _ => false\n",
            "@[simp] def aVecSet : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.vec xs, AVal.int i, v =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.vec xs else AVal.vec (xs.set ridx.toNat v)\n",
            "  | AVal.rawStruct k tag fs, AVal.int i, v =>\n",
            "    let n := fs.length + 1\n",
            "    let ridx := if i < 0 then i + Int.ofNat n else i\n",
            "    if ridx < 0 || ridx >= Int.ofNat n then AVal.err \"oob\"\n",
            "    else if ridx == 0 then AVal.vec (v :: fs)\n",
            "    else\n",
            "      let fs' := fs.set (ridx - 1).toNat v\n",
            "      if k == 0 && aIn64 v then AVal.rawStruct 0 tag fs'\n",
            "      else if k == 1 && aIsFloat v then AVal.rawStruct 1 tag fs'\n",
            "      else AVal.vec (AVal.sym tag :: fs')\n",
            "  | AVal.rawStruct _ _ _, _, _ => AVal.err \"oob\"\n",
            "  | x, _, _ => x\n",
            "@[simp] def aIsStr : AVal -> Bool | AVal.str _ => true | _ => false\n",
            "@[simp] def aIsSym : AVal -> Bool | AVal.sym _ => true | _ => false\n",
            "@[simp] def aIsPair : AVal -> Bool | AVal.pair _ _ => true | _ => false\n",
            "@[simp] def aIsList : AVal -> Bool | AVal.nil => true | AVal.pair _ _ => true | _ => false\n",
            "@[simp] def aIsVec : AVal -> Bool | AVal.vec _ => true | AVal.rawStruct _ _ _ => true | _ => false\n",
            "@[simp] def aIsPvec : AVal -> Bool\n",
            "  | AVal.vec [AVal.sym \"__pvec\", AVal.int cnt, AVal.int sh, root, AVal.vec tail] =>\n",
            "    decide (0 <= cnt ∧ cnt <= 1152921504606846975 ∧ 5 <= sh ∧ sh <= 60 ∧ sh % 5 = 0 ∧ tail.length = 32) &&\n",
            "    (match root with | AVal.nil => true | AVal.vec r => decide (r.length = 32) | _ => false)\n",
            "  | _ => false\n",
            "@[simp] def aIsMap : AVal -> Bool | AVal.map _ => true | _ => false\n",
            "@[simp] def aIsI64Vec : AVal -> Bool | AVal.i64vec _ => true | _ => false\n",
            "@[simp] def aIsF64Vec : AVal -> Bool | AVal.f64vec _ => true | _ => false\n",
            "@[simp] def aIsF32Vec : AVal -> Bool | AVal.f32vec _ => true | _ => false\n",
            "@[simp] def aIsI32Vec : AVal -> Bool | AVal.i32vec _ => true | _ => false\n",
            "@[simp] def aIsU8Vec : AVal -> Bool | AVal.u8vec _ => true | _ => false\n",
            "@[simp] def aIsOpt (p : AVal -> Bool) : AVal -> Bool\n",
            "  | AVal.nil => true\n",
            "  | v => p v\n",
            "@[simp] def aIsTuple (n : Nat) : AVal -> Bool\n",
            "  | AVal.vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "-- Plain-vec length guard matching AOT's subtag-104 check (rejects rawStruct subtags 120/152;\n",
            "-- boxed structs are subtag-104 vectors of nf + 1 elements incl. their slot-0 tag, matching aIsTuple and vec-len).\n",
            "@[simp] def aIsVecLen (n : Nat) : AVal -> Bool\n",
            "  | AVal.vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "@[simp] def aIsI64VecLen (n : Nat) : AVal -> Bool\n",
            "  | AVal.i64vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "@[simp] def aIsI32VecLen (n : Nat) : AVal -> Bool\n",
            "  | AVal.i32vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "@[simp] def aIsU8VecLen (n : Nat) : AVal -> Bool\n",
            "  | AVal.u8vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "@[simp] def aIsF64VecLen (n : Nat) : AVal -> Bool\n",
            "  | AVal.f64vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "@[simp] def aIsF32VecLen (n : Nat) : AVal -> Bool\n",
            "  | AVal.f32vec xs => decide (xs.length = n)\n",
            "  | _ => false\n",
            "@[simp] def aIsRawStruct (kind : Nat) (tag : String) (nf : Nat) : AVal -> Bool\n",
            "  | AVal.rawStruct k t fs => decide (k = kind ∧ t = tag ∧ fs.length = nf)\n",
            "  | _ => false\n",
            "@[simp] def aIsBoxedStruct (tag : String) (nf : Nat) : AVal -> Bool\n",
            "  | AVal.vec (AVal.sym t :: fs) => decide (t = tag ∧ fs.length = nf)\n",
            "  | _ => false\n",
            "@[simp] def aIsDataTag (tag : String) : AVal -> Bool\n",
            "  | AVal.vec (AVal.err t :: _) => if aIsDataTagStr t then decide (t = tag) else false\n",
            "  | AVal.vec (AVal.int k :: rest) => aIsUnmodelledTag (\"data:\" ++ tag) (AVal.vec (AVal.int k :: rest))\n",
            "  | _ => false\n"
        ]
    )
}

/// Emit lane-specific vector models without changing the staged module boundary.
// local
fn xal_emit_prelude_vectors() -> String {
    bytes_concat(
        vec![
            "@[simp] def aI64VecMake : AVal -> AVal -> AVal\n",
            "  | AVal.int n, AVal.int v => if n < 0 then AVal.nil else AVal.i64vec (List.replicate n.toNat v)\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aPairListToInts : AVal -> List Int\n",
            "  | AVal.pair (AVal.int h) t => h :: aPairListToInts t\n",
            "  | AVal.pair _ t => 0 :: aPairListToInts t\n",
            "  | _ => []\n",
            "@[simp] def aI64VecFromList (xs : AVal) : AVal := AVal.i64vec (aPairListToInts xs)\n",
            "@[simp] def aI64VecLen : AVal -> AVal | AVal.i64vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
            "@[simp] def aI64VecRef : AVal -> AVal -> AVal\n",
            "  | AVal.i64vec xs, AVal.int i =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | some v => AVal.int v\n",
            "      | none => AVal.nil\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aI64VecSet : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.i64vec xs, AVal.int i, AVal.int v =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.i64vec xs else AVal.i64vec (xs.set ridx.toNat v)\n",
            "  | x, _, _ => x\n",
            "@[simp] def aSumInts : List Int -> Int\n",
            "  | [] => 0\n",
            "  | n :: rest => n + aSumInts rest\n",
            "@[simp] def aI64VecSum : AVal -> AVal | AVal.i64vec xs => AVal.int (aSumInts xs) | _ => AVal.err \"type\"\n",
            "@[simp] def aI64VecLenTyped (xs : List Int) : Int := Int.ofNat xs.length\n",
            "@[simp] def aI64VecMakeTyped (n v : Int) : List Int := if n < 0 then [] else List.replicate n.toNat v\n",
            "@[simp] def aI64VecRefTyped (xs : List Int) (i : Int) : Int :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then 0 else (xs[ridx.toNat]?.getD 0)\n",
            "@[simp] def aI64VecSetTyped (xs : List Int) (i v : Int) : List Int :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then xs else xs.set ridx.toNat v\n",
            "@[simp] theorem aI64VecLenTyped_set (xs : List Int) (i v : Int) :\n",
            "    aI64VecLenTyped (aI64VecSetTyped xs i v) = aI64VecLenTyped xs := by\n",
            "  unfold aI64VecLenTyped aI64VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
            "@[simp] def aValToFloat : AVal -> Float\n",
            "  | AVal.float bits => Float.ofBits bits\n",
            "  | AVal.int n => Int.toFloat n\n",
            "  | _ => 0.0\n",
            "@[simp] def aValToF64Bits (v : AVal) : UInt64 := (aValToFloat v).toBits\n",
            "@[simp] def aF64VecRef : AVal -> AVal -> AVal\n",
            "  | AVal.f64vec xs, AVal.int i =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | some b => AVal.float b\n",
            "      | none => AVal.nil\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aF64VecSet : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.f64vec xs, AVal.int i, v =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.f64vec xs else AVal.f64vec (xs.set ridx.toNat (aValToF64Bits v))\n",
            "  | x, _, _ => x\n",
            "-- Round an integer's magnitude directly to f32, using the significand's low bit for ties.\n",
            "@[simp] def aIntToF32Bits (n : Int) : UInt32 :=\n",
            "  let mag := n.natAbs\n",
            "  let e := mag.log2\n",
            "  let sign : Nat := if n < 0 then 2147483648 else 0\n",
            "  if mag = 0 then 0\n",
            "  else if e > 127 then UInt32.ofNat (sign + 2139095040)\n",
            "  else\n",
            "    let step := 2 ^ (e - 23)\n",
            "    let q := mag / step\n",
            "    let r := mag % step\n",
            "    let mant := if e < 23 then q * 2 ^ (23 - e)\n",
            "                else if 2 * r > step ∨ (2 * r = step ∧ q % 2 = 1) then q + 1 else q\n",
            "    UInt32.ofNat (sign + (e + 126) * 8388608 + mant)\n",
            "@[simp] def aIntToF32Float (n : Int) : Float := (Float32.ofBits (aIntToF32Bits n)).toFloat\n",
            "@[simp] def aValToF32Bits : AVal -> UInt32\n",
            "  | AVal.int n => aIntToF32Bits n\n",
            "  | v => (aValToFloat v).toFloat32.toBits\n",
            "@[simp] def aI32Wrap (n : Int) : Int :=\n",
            "  let m := n % 4294967296\n",
            "  if m >= 2147483648 then m - 4294967296 else m\n",
            "@[simp] def aU8Wrap (n : Int) : Int := n % 256\n",
            "@[simp] def aF32VecMake : AVal -> AVal -> AVal\n",
            "  | AVal.int n, v => if n < 0 then AVal.nil else AVal.f32vec (List.replicate n.toNat (aValToF32Bits v))\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aPairListToF32Bits : AVal -> List UInt32\n",
            "  | AVal.pair h t => aValToF32Bits h :: aPairListToF32Bits t\n",
            "  | _ => []\n",
            "@[simp] def aF32VecFromList (xs : AVal) : AVal := AVal.f32vec (aPairListToF32Bits xs)\n",
            "@[simp] def aF32VecLen : AVal -> AVal | AVal.f32vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
            "@[simp] def aF32VecRef : AVal -> AVal -> AVal\n",
            "  | AVal.f32vec xs, AVal.int i =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | some b => AVal.float (Float32.ofBits b).toFloat.toBits\n",
            "      | none => AVal.nil\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aF32VecSet : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.f32vec xs, AVal.int i, v =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.f32vec xs else AVal.f32vec (xs.set ridx.toNat (aValToF32Bits v))\n",
            "  | x, _, _ => x\n",
            "@[simp] def aF32VecAdd : AVal -> AVal -> AVal\n",
            "  | AVal.f32vec xs, AVal.f32vec ys =>\n",
            "    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
            "    else AVal.f32vec (List.zipWith (fun a b => (Float32.ofBits a + Float32.ofBits b).toBits) xs ys)\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aF32VecScale : AVal -> AVal -> AVal\n",
            "  | AVal.f32vec xs, s =>\n",
            "    let sb := aValToF32Bits s\n",
            "    AVal.f32vec (xs.map (fun a => (Float32.ofBits a * Float32.ofBits sb).toBits))\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aF32VecDot : AVal -> AVal -> AVal\n",
            "  | AVal.f32vec xs, AVal.f32vec ys =>\n",
            "    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
            "    else AVal.float (List.foldl (fun acc p => acc + (Float32.ofBits p.1).toFloat * (Float32.ofBits p.2).toFloat) 0.0 (xs.zip ys)).toBits\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aF32VecSum : AVal -> AVal\n",
            "  | AVal.f32vec xs => AVal.float (xs.foldl (fun acc b => acc + (Float32.ofBits b).toFloat) 0.0).toBits\n",
            "  | _ => AVal.err \"type\"\n"
        ]
    )
}

/// Emit narrow integer vectors and the typed lane helpers in their original order.
// local
fn xal_emit_prelude_small_vectors() -> String {
    bytes_concat(
        vec![
            "@[simp] def aI32VecMake : AVal -> AVal -> AVal\n",
            "  | AVal.int n, AVal.int v => if n < 0 then AVal.nil else AVal.i32vec (List.replicate n.toNat (aI32Wrap v))\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aPairListToI32s : AVal -> List Int\n",
            "  | AVal.pair (AVal.int h) t => aI32Wrap h :: aPairListToI32s t\n",
            "  | AVal.pair _ t => 0 :: aPairListToI32s t\n",
            "  | _ => []\n",
            "@[simp] def aI32VecFromList (xs : AVal) : AVal := AVal.i32vec (aPairListToI32s xs)\n",
            "@[simp] def aI32VecLen : AVal -> AVal | AVal.i32vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
            "@[simp] def aI32VecRef : AVal -> AVal -> AVal\n",
            "  | AVal.i32vec xs, AVal.int i =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | some v => AVal.int (aI32Wrap v)\n",
            "      | none => AVal.nil\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aI32VecSet : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.i32vec xs, AVal.int i, AVal.int v =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.i32vec xs else AVal.i32vec (xs.set ridx.toNat (aI32Wrap v))\n",
            "  | x, _, _ => x\n",
            "@[simp] def aI32VecAdd : AVal -> AVal -> AVal\n",
            "  | AVal.i32vec xs, AVal.i32vec ys =>\n",
            "    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
            "    else AVal.i32vec (List.zipWith (fun a b => aI32Wrap (a + b)) xs ys)\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aI32VecDot : AVal -> AVal -> AVal\n",
            "  | AVal.i32vec xs, AVal.i32vec ys =>\n",
            "    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
            "    else AVal.int (List.foldl (fun acc p => acc + aI32Wrap p.1 * aI32Wrap p.2) 0 (xs.zip ys))\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aI32VecSum : AVal -> AVal | AVal.i32vec xs => AVal.int (aSumInts (xs.map aI32Wrap)) | _ => AVal.err \"type\"\n",
            "@[simp] def aU8VecMake : AVal -> AVal -> AVal\n",
            "  | AVal.int n, AVal.int v => if n < 0 then AVal.nil else AVal.u8vec (List.replicate n.toNat (aU8Wrap v))\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aPairListToU8s : AVal -> List Int\n",
            "  | AVal.pair (AVal.int h) t => aU8Wrap h :: aPairListToU8s t\n",
            "  | AVal.pair _ t => 0 :: aPairListToU8s t\n",
            "  | _ => []\n",
            "@[simp] def aU8VecFromList (xs : AVal) : AVal := AVal.u8vec (aPairListToU8s xs)\n",
            "@[simp] def aU8VecLen : AVal -> AVal | AVal.u8vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
            "@[simp] def aU8VecRef : AVal -> AVal -> AVal\n",
            "  | AVal.u8vec xs, AVal.int i =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.nil\n",
            "    else match xs[ridx.toNat]? with\n",
            "      | some v => AVal.int (aU8Wrap v)\n",
            "      | none => AVal.nil\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aU8VecSet : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.u8vec xs, AVal.int i, AVal.int v =>\n",
            "    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "    if ridx < 0 then AVal.u8vec xs else AVal.u8vec (xs.set ridx.toNat (aU8Wrap v))\n",
            "  | x, _, _ => x\n",
            "@[simp] def aU8FindList (target : Int) (idx : Int) : List Int -> Int\n",
            "  | [] => -1\n",
            "  | x :: xs => if x == target then idx else aU8FindList target (idx + 1) xs\n",
            "@[simp] def aU8VecFind : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.u8vec xs, AVal.int ch, AVal.int start =>\n",
            "    if start < 0 || start > Int.ofNat xs.length then AVal.err \"oob\"\n",
            "    else AVal.int (aU8FindList (aU8Wrap ch) start (xs.drop start.toNat))\n",
            "  | _, _, _ => AVal.err \"type\"\n",
            "@[simp] def aU8VecSum : AVal -> AVal | AVal.u8vec xs => AVal.int (aSumInts (xs.map aU8Wrap)) | _ => AVal.err \"type\"\n",
            "@[simp] def aI32VecLenTyped (xs : List Int) : Int := Int.ofNat xs.length\n",
            "@[simp] def aI32VecMakeTyped (n v : Int) : List Int := if n < 0 then [] else List.replicate n.toNat (aI32Wrap v)\n",
            "@[simp] def aI32VecRefTyped (xs : List Int) (i : Int) : Int :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then 0 else aI32Wrap (xs[ridx.toNat]?.getD 0)\n",
            "@[simp] def aI32VecSetTyped (xs : List Int) (i v : Int) : List Int :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then xs else xs.set ridx.toNat (aI32Wrap v)\n",
            "@[simp] def aI32VecAddTyped (xs ys : List Int) : List Int := List.zipWith (fun a b => aI32Wrap (a + b)) xs ys\n",
            "@[simp] def aI32VecDotTyped (xs ys : List Int) : Int :=\n",
            "  List.foldl (fun acc p => acc + aI32Wrap p.1 * aI32Wrap p.2) 0 (xs.zip ys)\n",
            "@[simp] def aI32VecSumTyped (xs : List Int) : Int := aSumInts (xs.map aI32Wrap)\n",
            "@[simp] theorem aI32VecLenTyped_set (xs : List Int) (i v : Int) :\n",
            "    aI32VecLenTyped (aI32VecSetTyped xs i v) = aI32VecLenTyped xs := by\n",
            "  unfold aI32VecLenTyped aI32VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
            "@[simp] def aU8VecLenTyped (xs : List Int) : Int := Int.ofNat xs.length\n",
            "@[simp] def aU8VecMakeTyped (n v : Int) : List Int := if n < 0 then [] else List.replicate n.toNat (aU8Wrap v)\n",
            "@[simp] def aU8VecRefTyped (xs : List Int) (i : Int) : Int :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then 0 else aU8Wrap (xs[ridx.toNat]?.getD 0)\n",
            "@[simp] def aU8VecSetTyped (xs : List Int) (i v : Int) : List Int :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then xs else xs.set ridx.toNat (aU8Wrap v)\n",
            "@[simp] theorem aU8VecLenTyped_set (xs : List Int) (i v : Int) :\n",
            "    aU8VecLenTyped (aU8VecSetTyped xs i v) = aU8VecLenTyped xs := by\n",
            "  unfold aU8VecLenTyped aU8VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
            "@[simp] def aU8VecFindTyped (xs : List Int) (ch start : Int) : Int :=\n",
            "  if start < 0 || start >= Int.ofNat xs.length then -1\n",
            "  else aU8FindList (aU8Wrap ch) start (xs.drop start.toNat)\n",
            "@[simp] def aF32Cast (x : Float) : Float := x.toFloat32.toFloat\n",
            "@[simp] def aF32VecLenTyped (xs : List Float) : Int := Int.ofNat xs.length\n",
            "@[simp] def aF32VecMakeTyped (n : Int) (v : Float) : List Float := if n < 0 then [] else List.replicate n.toNat (aF32Cast v)\n",
            "@[simp] def aF32VecRefTyped (xs : List Float) (i : Int) : Float :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then 0.0 else aF32Cast (xs[ridx.toNat]?.getD 0.0)\n",
            "@[simp] def aF32VecSetTyped (xs : List Float) (i : Int) (v : Float) : List Float :=\n",
            "  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
            "  if ridx < 0 then xs else xs.set ridx.toNat (aF32Cast v)\n",
            "@[simp] theorem aF32VecLenTyped_set (xs : List Float) (i : Int) (v : Float) :\n",
            "    aF32VecLenTyped (aF32VecSetTyped xs i v) = aF32VecLenTyped xs := by\n",
            "  unfold aF32VecLenTyped aF32VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
            "@[simp] def aF32VecAddTyped (xs ys : List Float) : List Float :=\n",
            "  List.zipWith (fun a b => (a.toFloat32 + b.toFloat32).toFloat) xs ys\n",
            "@[simp] def aF32VecScaleTyped (xs : List Float) (s : Float) : List Float :=\n",
            "  let s32 := s.toFloat32\n",
            "  xs.map (fun a => (a.toFloat32 * s32).toFloat)\n",
            "@[simp] theorem aF32VecLenTyped_scale (xs : List Float) (s : Float) :\n",
            "    aF32VecLenTyped (aF32VecScaleTyped xs s) = aF32VecLenTyped xs := by\n",
            "  simp [aF32VecLenTyped, aF32VecScaleTyped]\n",
            "@[simp] def aF32VecDotTyped (xs ys : List Float) : Float :=\n",
            "  List.foldl (fun acc p => acc + (p.1.toFloat32.toFloat * p.2.toFloat32.toFloat)) 0.0 (xs.zip ys)\n",
            "@[simp] def aF32VecSumTyped (xs : List Float) : Float :=\n",
            "  xs.foldl (fun acc x => acc + x.toFloat32.toFloat) 0.0\n"
        ]
    )
}

/// Emit list access and the runtime equality semantics of association and membership.
// local
fn xal_emit_prelude_list_operations() -> String {
    bytes_concat(
        vec![
            "@[simp] def aAppend : AVal -> AVal -> AVal | AVal.pair h t, b => AVal.pair h (aAppend t b) | _, b => b\n",
            "@[simp] def aRevAcc : AVal -> AVal -> AVal | AVal.pair h t, acc => aRevAcc t (AVal.pair h acc) | _, acc => acc\n",
            "@[simp] def aReverse (xs : AVal) : AVal := aRevAcc xs AVal.nil\n",
            "@[simp] def aLenAcc : AVal -> Int -> Int | AVal.pair _ t, n => aLenAcc t (n + 1) | _, n => n\n",
            "-- runtime `length`: pair chain length; vector element count; string byte count; 0 for every other value (incl. typed vectors, maps, atoms)\n",
            "@[simp] def aLength : AVal -> AVal | AVal.vec xs => AVal.int xs.length | AVal.rawStruct _ _ fs => AVal.int (fs.length + 1) | AVal.str s => AVal.int (Int.ofNat s.length) | xs => AVal.int (aLenAcc xs 0)\n",
            "@[simp] def aNthNat : Nat -> AVal -> AVal\n",
            "  | 0, AVal.pair h _ => h\n",
            "  | n + 1, AVal.pair _ t => aNthNat n t\n",
            "  | _, _ => AVal.nil\n",
            "@[simp] def aNth : AVal -> AVal -> AVal\n",
            "  | AVal.int i, xs => if i < 0 then AVal.nil else aNthNat i.toNat xs\n",
            "  | _, _ => AVal.nil\n",
            "-- A key whose comparison with an element pairs a data-constructor tag with an integer (equal at runtime when the\n",
            "-- integer is the tag's numeric id) makes the rest of the search kernel-opaque, exactly like `equal` and `case`.\n",
            "@[simp] def aAssocList (k : AVal) : AVal -> AVal\n",
            "  | AVal.pair (AVal.pair k' v') rest =>\n",
            "    if aHasDataTagIntCmp k k' then aUnmodelled \"assoc-data-tag\" (AVal.pair k (AVal.pair (AVal.pair k' v') rest))\n",
            "    else if aKeyEq k k' then AVal.pair k' v' else aAssocList k rest\n",
            "  | AVal.pair _ rest => aAssocList k rest\n",
            "  | _ => AVal.nil\n",
            "@[simp] def aAssoc (k xs : AVal) : AVal :=\n",
            "  if aHasNaN k then aUnmodelled \"assoc-nan\" (AVal.pair k xs) else aAssocList k xs\n",
            "@[simp] def aMemberList (x : AVal) : AVal -> AVal\n",
            "  | AVal.pair h t =>\n",
            "    if aHasDataTagIntCmp x h then aUnmodelled \"member-data-tag\" (AVal.pair x (AVal.pair h t))\n",
            "    else if aKeyEq x h then AVal.pair h t else aMemberList x t\n",
            "  | _ => AVal.nil\n",
            "@[simp] def aMember (x xs : AVal) : AVal :=\n",
            "  if aHasNaN x then aUnmodelled \"member-nan\" (AVal.pair x xs) else aMemberList x xs\n"
        ]
    )
}

/// Emit byte-aware string access, symbol folding, and basic text conversions.
// local
fn xal_emit_prelude_strings() -> String {
    bytes_concat(
        vec![
            "@[simp] def aStrLen : AVal -> AVal | AVal.str s => AVal.int (Int.ofNat s.length) | _ => AVal.err \"not-str\"\n",
            "@[simp] def aStrAppend : AVal -> AVal -> AVal | AVal.str a, AVal.str b => AVal.str (a ++ b) | _, _ => AVal.err \"not-str\"\n",
            "-- Runtime interns symbols from strings with ASCII-only case folding (A-Z -> a-z; bytes >= 0x80 untouched).\n",
            "@[simp] def aFoldSym (s : String) : String := String.ofList (s.toList.map Char.toLower)\n",
            "-- A symbol name is text: interning a byte string that is not UTF-8 is model-dependent.\n",
            "@[simp] def aBytesToSym (bs : List UInt8) : AVal :=\n",
            "  match aDecodeUtf8 bs with\n",
            "  | some s => AVal.sym (aFoldSym s)\n",
            "  | none => aUnmodelled \"non-utf8-sym\" (AVal.str bs)\n",
            "@[simp] def aSymToStr : AVal -> AVal | AVal.sym s => AVal.str (aUtf8 s) | AVal.nil => AVal.str (aUtf8 \"nil\") | _ => AVal.err \"not-sym\"\n",
            "@[simp] def aStrToSym : AVal -> AVal | AVal.str s => aBytesToSym s | _ => AVal.err \"not-str\"\n",
            "@[simp] def aNumToStr : AVal -> AVal\n",
            "  | AVal.int n => AVal.str (aUtf8 (toString n))\n",
            "  | AVal.float b => aUnmodelled \"number-to-string-float\" (AVal.float b)\n",
            "  | _ => AVal.err \"not-num\"\n"
        ]
    )
}

/// Emit generic indexed operations after their specialized container models are available.
// local
fn xal_emit_prelude_indexed_containers() -> String {
    bytes_concat(
        vec![
            "@[simp] def aLen : AVal -> AVal\n",
            "  | AVal.str s => AVal.int (Int.ofNat s.length)\n",
            "  | AVal.vec xs => AVal.int xs.length\n",
            "  | AVal.rawStruct _ _ fs => AVal.int (fs.length + 1)\n",
            "  | AVal.i64vec xs => AVal.int xs.length\n",
            "  | AVal.f64vec xs => AVal.int xs.length\n",
            "  | AVal.f32vec xs => AVal.int xs.length\n",
            "  | AVal.i32vec xs => AVal.int xs.length\n",
            "  | AVal.u8vec xs => AVal.int xs.length\n",
            "  | AVal.map kvs => AVal.int kvs.length\n",
            "  | AVal.pair h t => AVal.int (aLenAcc (AVal.pair h t) 0)\n",
            "  | AVal.nil => AVal.int 0\n",
            "  | _ => AVal.err \"type\"\n",
            "@[simp] def aAt : AVal -> AVal -> AVal\n",
            "  | AVal.vec xs, AVal.int i => aVecRef (AVal.vec xs) (AVal.int i)\n",
            "  | AVal.rawStruct k tag fs, AVal.int i => aVecRef (AVal.rawStruct k tag fs) (AVal.int i)\n",
            "  | AVal.i64vec xs, AVal.int i => aI64VecRef (AVal.i64vec xs) (AVal.int i)\n",
            "  | AVal.f64vec xs, AVal.int i => aF64VecRef (AVal.f64vec xs) (AVal.int i)\n",
            "  | AVal.f32vec xs, AVal.int i => aF32VecRef (AVal.f32vec xs) (AVal.int i)\n",
            "  | AVal.i32vec xs, AVal.int i => aI32VecRef (AVal.i32vec xs) (AVal.int i)\n",
            "  | AVal.u8vec xs, AVal.int i => aU8VecRef (AVal.u8vec xs) (AVal.int i)\n",
            "  | AVal.str s, AVal.int i => aCharCodeAt (AVal.str s) (AVal.int i)\n",
            "  | AVal.pair h t, AVal.int i => aNth (AVal.int i) (AVal.pair h t)\n",
            "  | AVal.nil, AVal.int _ => AVal.nil\n",
            "-- Map indexing differs across runtimes. Preserve both operands in the model-dependent result.\n",
            "  | AVal.map kvs, k => aUnmodelled \"at-map\" (AVal.pair (AVal.map kvs) k)\n",
            "  | _, _ => AVal.err \"type\"\n",
            "@[simp] def aPut : AVal -> AVal -> AVal -> AVal\n",
            "  | AVal.map kvs, k, v => aMapPut (AVal.map kvs) k v\n",
            "  | AVal.vec xs, AVal.int i, v => aVecSet (AVal.vec xs) (AVal.int i) v\n",
            "  | AVal.rawStruct k tag fs, i, v => aVecSet (AVal.rawStruct k tag fs) i v\n",
            "  | AVal.i64vec xs, AVal.int i, v => aI64VecSet (AVal.i64vec xs) (AVal.int i) v\n",
            "  | AVal.f64vec xs, AVal.int i, v => aF64VecSet (AVal.f64vec xs) (AVal.int i) v\n",
            "  | AVal.f32vec xs, AVal.int i, v => aF32VecSet (AVal.f32vec xs) (AVal.int i) v\n",
            "  | AVal.i32vec xs, AVal.int i, v => aI32VecSet (AVal.i32vec xs) (AVal.int i) v\n",
            "  | AVal.u8vec xs, AVal.int i, v => aU8VecSet (AVal.u8vec xs) (AVal.int i) v\n",
            "  | _, k, v => AVal.map [(k, v)]\n"
        ]
    )
}

/// Emit the runtime printer, symbol escaping, and lenient integer parsing.
// local
fn xal_emit_prelude_printing() -> String {
    bytes_concat(
        vec![
            "-- Runtime printer (str of compound values). Escapes only \\t \\n \\r \" \\ inside strings; (quote x) prints as 'x;\n",
            "-- vectors print without a fixed depth cutoff (bounded by runtime stack trap); typed vectors / maps print as #<kind:N>.\n",
            "@[simp] def aEscList : List Char -> List Char\n",
            "  | [] => []\n",
            "  | c :: t => (if c = '\\n' then ['\\\\', 'n'] else if c = '\\t' then ['\\\\', 't'] else if c = '\\r' then ['\\\\', 'r'] else if c = '\"' then ['\\\\', '\"'] else if c = '\\\\' then ['\\\\', '\\\\'] else [c]) ++ aEscList t\n",
            "@[simp] def aIsQuoteSym : AVal -> Bool | AVal.sym s => decide (s = \"quote\") | _ => false\n",
            "-- Symbols print as their name unless the plain name would not read back (empty, nil, integer-like, \".\", leading #, ASCII A-Z, or any of whitespace ( ) ; ' \" ` , | \\): then |name| with | and \\ escaped.\n",
            "@[simp] def aSymBadChar (c : Char) : Bool := c = ' ' || c = '\\t' || c = '\\n' || c = '\\r' || c = '(' || c = ')' || c = ';' || c = '\\'' || c = '\"' || c = '`' || c = ',' || c = '|' || c = '\\\\' || (decide ('A' ≤ c) && decide (c ≤ 'Z'))\n",
            "@[simp] def aAllDigits : List Char -> Bool\n",
            "  | [] => true\n",
            "  | c :: t => decide ('0' ≤ c) && decide (c ≤ '9') && aAllDigits t\n",
            "@[simp] def aIntLike : List Char -> Bool\n",
            "  | [] => false\n",
            "  | c :: t => if c = '-' then (!t.isEmpty && aAllDigits t) else aAllDigits (c :: t)\n",
            "-- f64-literal-like names ([+-]? D+ (. D+)? ([eE] [+-]? D+)? with a fraction or exponent) also print as |name|: the readers turn them into floats.\n",
            "@[simp] def aSpanDig : List Char -> Nat × List Char\n",
            "  | [] => (0, [])\n",
            "  | c :: t => if decide ('0' ≤ c) && decide (c ≤ '9') then ((aSpanDig t).1 + 1, (aSpanDig t).2) else (0, c :: t)\n",
            "@[simp] def aSkipSign : List Char -> List Char\n",
            "  | [] => []\n",
            "  | c :: t => if c = '-' || c = '+' then t else c :: t\n",
            "@[simp] def aFloatTail (hasFrac : Bool) : List Char -> Bool\n",
            "  | [] => hasFrac\n",
            "  | c :: t => if c = 'e' || c = 'E' then (decide (0 < (aSpanDig (aSkipSign t)).1) && (aSpanDig (aSkipSign t)).2.isEmpty) else false\n",
            "@[simp] def aFloatFrac : List Char -> Bool\n",
            "  | '.' :: t => decide (0 < (aSpanDig t).1) && aFloatTail true (aSpanDig t).2\n",
            "  | l => aFloatTail false l\n",
            "@[simp] def aFloatLike (l : List Char) : Bool := decide (0 < (aSpanDig (aSkipSign l)).1) && aFloatFrac (aSpanDig (aSkipSign l)).2\n",
            "@[simp] def aSymNeedsBar (s : String) : Bool := s.isEmpty || decide (s = \"nil\") || decide (s = \".\") || decide (s.toList.head? = some '#') || aIntLike s.toList || aFloatLike s.toList || s.toList.any aSymBadChar\n",
            "@[simp] def aBarEsc : List Char -> List Char\n",
            "  | [] => []\n",
            "  | c :: t => (if c = '|' then ['\\\\', '|'] else if c = '\\\\' then ['\\\\', '\\\\'] else [c]) ++ aBarEsc t\n",
            "@[simp] def aSymRepr (s : String) : String := if aSymNeedsBar s then \"|\" ++ String.ofList (aBarEsc s.toList) ++ \"|\" else s\n",
            "mutual\n",
            "@[simp] def aHasUnprintable : AVal -> Bool\n",
            "  | .float _ => true\n",
            "  | .err _ => true\n",
            "  | .strbuf _ => true\n",
            "  | .str s => (aDecodeUtf8 s).isNone\n",
            "  | .pair a b => aHasUnprintable a || aHasUnprintable b\n",
            "  | .vec xs => aHasUnprintableList xs\n",
            "  | .rawStruct k _ xs => k == 1 || aHasUnprintableList xs\n",
            "  | _ => false\n",
            "@[simp] def aHasUnprintableList : List AVal -> Bool\n",
            "  | [] => false\n",
            "  | x :: xs => aHasUnprintable x || aHasUnprintableList xs\n",
            "end\n",
            "mutual\n",
            "@[simp] def aPrint : AVal -> String\n",
            "  | .nil => \"nil\"\n",
            "  | .int n => toString n\n",
            "  | .float _ => \"#<float>\"\n",
            "  | .str s => match aDecodeUtf8 s with | some t => \"\\\"\" ++ String.ofList (aEscList t.toList) ++ \"\\\"\" | none => \"#<bytes>\"\n",
            "  | .sym s => aSymRepr s\n",
            "  | .pair (.sym \"quote\") (.pair x .nil) => \"'\" ++ aPrint x\n",
            "  | .pair h t => \"(\" ++ aPrint h ++ aPrintTail t ++ \")\"\n",
            "  | .vec xs => \"#(\" ++ aPrintItems xs ++ \")\"\n",
            "  | .rawStruct _ tag xs => \"#(\" ++ aSymRepr tag ++ aPrintItemsTail xs ++ \")\"\n",
            "  | .i64vec xs => \"#<i64-vec:\" ++ toString xs.length ++ \">\"\n",
            "  | .f64vec xs => \"#<f64-vec:\" ++ toString xs.length ++ \">\"\n",
            "  | .f32vec xs => \"#<f32-vec:\" ++ toString xs.length ++ \">\"\n",
            "  | .i32vec xs => \"#<i32-vec:\" ++ toString xs.length ++ \">\"\n",
            "  | .u8vec xs => \"#<u8-vec:\" ++ toString xs.length ++ \">\"\n",
            "  | .map kvs => \"#<map:\" ++ toString kvs.length ++ \">\"\n",
            "  | .err _ => \"#<err>\"\n",
            "  | .strbuf _ => \"#<strbuf>\"\n",
            "@[simp] def aPrintTail : AVal -> String\n",
            "  | .nil => \"\"\n",
            "  | .pair h t => \" \" ++ aPrint h ++ aPrintTail t\n",
            "  | x => \" . \" ++ aPrint x\n",
            "@[simp] def aPrintItems : List AVal -> String\n",
            "  | [] => \"\"\n",
            "  | x :: xs => aPrint x ++ aPrintItemsTail xs\n",
            "@[simp] def aPrintItemsTail : List AVal -> String\n",
            "  | [] => \"\"\n",
            "  | x :: xs => \" \" ++ aPrint x ++ aPrintItemsTail xs\n",
            "end\n",
            "@[simp] def aStr : AVal -> AVal\n",
            "  | AVal.str s => AVal.str s\n",
            "  | AVal.sym s => AVal.str (aUtf8 s)\n",
            "  | AVal.int n => AVal.str (aUtf8 (toString n))\n",
            "  | AVal.nil => AVal.str (aUtf8 \"nil\")\n",
            "  | v => if aHasUnprintable v then aUnmodelled \"str\" v else AVal.str (aUtf8 (aPrint v))\n",
            "@[simp] def aSym : AVal -> AVal\n",
            "  | AVal.sym s => AVal.sym s\n",
            "  | AVal.str s => aBytesToSym s\n",
            "  | _ => AVal.err \"type\"\n",
            "-- Runtime integer parse (int / string-to-number on strings): skip leading ASCII blanks (9 10 13 32 only),\n",
            "-- optional single '+'/'-', then the maximal run of ASCII digits (value 0 if none); trailing text ignored; arbitrary precision.\n",
            "@[simp] def aSkipWs : List UInt8 -> List UInt8\n",
            "  | c :: t => if c = 32 || c = 10 || c = 13 || c = 9 then aSkipWs t else c :: t\n",
            "  | [] => []\n",
            "@[simp] def aDigitsAcc : List UInt8 -> Int -> Int\n",
            "  | c :: t, acc => if 48 <= c.toNat && c.toNat <= 57 then aDigitsAcc t (acc * 10 + Int.ofNat (c.toNat - 48)) else acc\n",
            "  | [], acc => acc\n",
            "@[simp] def aParseIntChars : List UInt8 -> Int\n",
            "  | 45 :: t => - aDigitsAcc t 0\n",
            "  | 43 :: t => aDigitsAcc t 0\n",
            "  | t => aDigitsAcc t 0\n",
            "@[simp] def aInt : AVal -> AVal\n",
            "  | AVal.int n => AVal.int n\n",
            "  | AVal.str s => AVal.int (aParseIntChars (aSkipWs s))\n",
            "  | AVal.float b => aUnmodelled \"int-float\" (AVal.float b)\n",
            "  | _ => AVal.err \"not-num\"\n",
            "\n"
        ]
    )
}

/// Generate one source of truth for standalone extraction and the self-test module build.
/// Chunks carry their self-test module suffix, but standalone extraction concatenates them in source order.
// local
fn xal_emit_prelude_parts() -> Vec<(String, String)> {
    vec![
        cons("Core", concat(xal_emit_prelude_aval(), xal_emit_prelude_bytes_core())),
        cons("Dec", xal_emit_prelude_decidable_equality()),
        cons("Core", xal_emit_prelude_interpretation()),
        cons("Numbers", xal_emit_prelude_numbers()),
        cons("Equality", xal_emit_prelude_value_equality()),
        cons("Core", xal_emit_prelude_data_tag_marker()),
        cons("Equality", concat(xal_emit_prelude_matching(), xal_emit_prelude_maps())),
        cons("Shape", xal_emit_prelude_shapes()),
        cons("Core", xal_emit_prelude_truth_if()),
        cons("Shape", xal_emit_prelude_shape_predicates()),
        cons("Vectors", concat(xal_emit_prelude_vectors(), xal_emit_prelude_small_vectors())),
        cons("Equality", xal_emit_prelude_list_operations()),
        cons("Text", xal_emit_prelude_strings()),
        cons("", concat(xal_emit_prelude_bytes(), xal_emit_prelude_indexed_containers())),
        cons("Text", xal_emit_prelude_printing()),
        cons("", xal_emit_prelude_t18()),
        cons("", xal_emit_prelude_t21c())
    ]
}

/// Emit the full prelude in its original declaration order for ordinary extraction.
pub fn xal_emit_prelude_body() -> String {
    bytes_concat(
        xal_list_map(
            (|p: (String, String)| -> String {
                tail(p)
            }),
            xal_emit_prelude_parts()
        )
    )
}

/// Alien's Minimal Formal Core Prelude (pure Lean 4 Init only, ZERO Mathlib, ZERO sorry, exact DecidableEq)
pub fn xal_emit_prelude(mod_name: Val) -> Val {
    bytes_concat(
        vec![
            "-- Mechanically extracted from pure Alien by alien-lean (Lean 4 Init only)\n",
            "namespace ",
            mod_name,
            "\n\n",
            xal_emit_prelude_body()
        ]
    )
}

/// Emits the standalone shared AlienPrelude.lean module compiled once and imported by extracted bridges.
pub fn xal_emit_prelude_standalone() -> String {
    concat(xal_emit_prelude("AlienPrelude"), "\nend AlienPrelude\n")
}

/// Emits a proof-gate-compliant header importing AlienPrelude without `export` (valid under run_verify.aln).
pub fn xal_emit_prelude_open(mod_name: Val) -> String {
    bytes_concat(
        vec![
            "-- Mechanically extracted from pure Alien by alien-lean (Lean 4 Init only)\n",
            "import AlienPrelude\n\n",
            "namespace ",
            mod_name,
            "\n\n",
            "set_option linter.unusedVariables false\n",
            "set_option linter.unusedSectionVars false\n\n",
            "open AlienPrelude\n",
            "variable [AValModel]\n\n"
        ]
    )
}

/// Returns the space-separated export list of all AlienPrelude declarations re-exported into each self-test namespace.
pub fn xal_emit_prelude_exports() -> Val {
    bytes_concat(
        vec![
            "AVal AValModel decAVal decAValList decAValPairs aUnmodelled aUtdInt aTrue aBool aTruth aIsErr aTruth_aBool ",
            "aAdd aSub aMul aDiv aMod aFxModVal aFxHalf aIsFix aFxWrap aFxAddInt ",
            "aFxSubInt aFxMulInt aFxMulHiInt aFxDivInt aFxModInt aFxAndInt aFxOrInt aFxXorInt aFxShlInt aFxShrInt aFxAdd ",
            "aFxSub aFxMul aFxMulHi aFxDiv aFxMod aFxAnd aFxOr aFxXor aFxShl aFxShr aFxShlLit ",
            "aFxShrLit aLt aGt aLe aGe aNumEq aFxLt aFxGt aFxLe aFxGe ",
            "aFxEq aEq aPairListAny aPairListAll aF64ListEq aF32ListEq aValEq aValListEq aMapFwdEq aMapMemEq ",
            "aF64IsNaN aF32IsNaN aF64ListHasNaN aF32ListHasNaN aHasNaN aHasNaNList aHasNaNPairs aIsDataTagStr aHasDataTagIntCmp aHasDataTagIntCmpList aHasDataTagIntCmpMap aEqual aCaseHit aPatEq aPatAnd aPatOr aPatTake aPatDataTag aCons ",
            "aCar aListHeadOr aCdr aCadr aCddr aCaar aCdar aList aNull aNot ",
            "aPairp aNumP aIsFix61 aSymP aStrP aVecP aI64VecP aF64VecP aF32VecP aI32VecP aU8VecP ",
            "aMapP aKeyEq aMapEmpty aMapAnyDataTagCmp aMapAnyDataTagCmp_sym aMapAnyDataTagCmp_str aMapAnyDataTagCmp_nil aMapGetList aMapGet aMapGetOrList aMapGetOr aMapRemoveList aMapPut aMapHasList ",
            "aMapHas aMapDel aMapLen aMapHasB aMapNoDupList aMapNoDup aMapLenN aKeysDisjoint aMapGetList_remove_ne aMapGetOrList_remove_ne aMapHasList_remove_ne aVecRaw aVecRef aVecGetOr ",
            "aVecSet aVecLen aIn61 aIn64 aIsInt aIsNum aGuard aRet61 aGuardTy aGuardUnion aGuardUnmodelled aGuardOptUnmodelled aIsPid aTruth_if_true_nil aIsUnmodelledTag aIsBoolMember aIsUnion aIsFloat aIsStr aIsSym aIsPair aIsList aIsVec aIsPvec aIsMap aIsI64Vec aIsF64Vec aIsF32Vec aIsI32Vec aIsU8Vec aIsOpt aIsTuple aIsVecLen aIsI64VecLen aIsI32VecLen aIsU8VecLen aIsF64VecLen aIsF32VecLen aIsRawStruct aIsBoxedStruct aIsDataTag aI64VecMake aPairListToInts aI64VecFromList aI64VecLen ",
            "aI64VecRef aI64VecSet aSumInts aI64VecSum aI64VecLenTyped aI64VecMakeTyped aI64VecRefTyped aI64VecSetTyped aI64VecLenTyped_set aValToFloat ",
            "aValToF64Bits aF64VecRef aF64VecSet aIntToF32Bits aIntToF32Float aValToF32Bits aI32Wrap aU8Wrap aF32VecMake aPairListToF32Bits ",
            "aF32VecFromList aF32VecLen aF32VecRef aF32VecSet aF32VecAdd aF32VecScale aF32VecDot aF32VecSum aI32VecMake aPairListToI32s ",
            "aI32VecFromList aI32VecLen aI32VecRef aI32VecSet aI32VecAdd aI32VecDot aI32VecSum aU8VecMake aPairListToU8s aU8VecFromList ",
            "aU8VecLen aU8VecRef aU8VecSet aU8FindList aU8VecFind aU8VecSum aI32VecLenTyped aI32VecMakeTyped aI32VecRefTyped aI32VecSetTyped ",
            "aI32VecAddTyped aI32VecDotTyped aI32VecSumTyped aI32VecLenTyped_set aU8VecLenTyped aU8VecMakeTyped aU8VecRefTyped aU8VecSetTyped aU8VecLenTyped_set aU8VecFindTyped ",
            "aF32Cast aF32VecLenTyped aF32VecMakeTyped aF32VecRefTyped aF32VecSetTyped aF32VecLenTyped_set aF32VecAddTyped aF32VecScaleTyped aF32VecLenTyped_scale aF32VecDotTyped ",
            "aF32VecSumTyped aAppend aRevAcc aReverse aLenAcc aLength aNthNat aNth aAssocList aAssoc ",
            "aMemberList aMember aStrLen aStrAppend aFoldSym aSymToStr aStrToSym aNumToStr aSubstring aCharCodeAt ",
            "aLen aAt aPut aEscList aIsQuoteSym aSymBadChar aAllDigits aIntLike aSpanDig aSkipSign ",
            "aFloatTail aFloatFrac aFloatLike aSymNeedsBar aBarEsc aSymRepr aHasUnprintable aHasUnprintableList aPrint aPrintTail ",
            "aPrintItems aPrintItemsTail aStr aSym aSkipWs aDigitsAcc aParseIntChars aInt aBytesToSym ",
            xal_emit_prelude_bytes_exports(),
            xal_emit_prelude_t18_exports(),
            xal_emit_prelude_t21c_exports()
        ]
    )
}

/// Emits a self-test header importing the precompiled AlienPrelude .olean and re-exporting all prelude names into mod-name.
pub fn xal_emit_prelude_import(mod_name: Val) -> Val {
    bytes_concat(
        vec![
            "-- Mechanically extracted from pure Alien by alien-lean (Lean 4 Init only)\n",
            "import AlienPrelude\n\n",
            "namespace ",
            mod_name,
            "\n\n",
            "set_option linter.unusedVariables false\n\n",
            "open AlienPrelude\n",
            "export AlienPrelude (",
            xal_emit_prelude_exports(),
            ")\n",
            "namespace AVal\n",
            "export AlienPrelude.AVal (nil int float str sym pair vec rawStruct i64vec f64vec f32vec i32vec u8vec map err strbuf)\n",
            "end AVal\n\n",
            "set_option linter.unusedSectionVars false\n",
            "variable [AValModel]\n\n"
        ]
    )
}

/// Extracts the struct-declaration map from the translator's 4-slot type environment vector.
pub fn xal_tenv_smap(tenv: Val) -> Val {
    if tenv.is_none() {
        None
    } else {
        al_at(tenv, 0)
    }
}

/// Extracts the `data` ADT declaration map from the translator's type environment vector.
pub fn xal_tenv_dmap(tenv: Val) -> Val {
    if tenv.is_none() {
        None
    } else {
        al_at(tenv, 1)
    }
}

/// Extracts the constructor-variant lookup map from the translator's type environment vector.
pub fn xal_tenv_vmap(tenv: Val) -> Val {
    if tenv.is_none() {
        None
    } else {
        al_at(tenv, 2)
    }
}

/// Extracts the typed struct-operation dispatch map from the translator's type environment vector.
pub fn xal_tenv_sop(tenv: Val) -> Val {
    if tenv.is_none() {
        None
    } else {
        al_at(tenv, 3)
    }
}

/// Extracts the Wave-T15 structural record shape registry from slot 5 of `tenv`, or nil when absent.
pub fn xal_tenv_rmap(tenv: Val) -> Val {
    if ((!tenv.is_none()) && (tenv.len() >= 6)) {
        al_at(tenv, 5)
    } else {
        None
    }
}

/// Returns a copy of `tenv` carrying the structural record shape registry `rmap` in slot 5.
pub fn xal_tenv_with_rmap(tenv: Val, rmap: Val) -> Val {
    if tenv.is_none() {
        None
    } else {
        vec![
            al_at(tenv, 0),
            al_at(tenv, 1),
            al_at(tenv, 2),
            al_at(tenv, 3),
            (if (tenv.len() >= 5) { al_at(tenv, 4) } else { None }),
            rmap
        ]
    }
}

/// Emits a list of quoted S-expression elements as Lean `AVal` datum expressions.
pub fn xal_emit_datum_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xal_emit_datum_list(tail(xs), cons(xal_emit_datum(head(xs)), acc))
    }
}

/// Translates a quoted Alien datum (scalar, symbol, vector literal, or pair tree) into a Lean `AVal` literal.
pub fn xal_emit_datum(d: Val) -> Val {
    if d.is_none() {
        "AVal.nil"
    } else if al_eq(d, true) {
        "aTrue"
    } else if numberp(d) {
        concat("(AVal.int ", xal_lean_int(d), ")")
    } else if stringp(d) {
        concat("(AVal.str ", xal_lean_bytes(d), ")")
    } else if symbolp(d) {
        concat("(AVal.sym ", xal_lean_str(d.to_string()), ")")
    } else if vecp(d) {
        concat("(AVal.vec [", xal_join(xal_emit_datum_list(xal_vec_to_list(d), None), ", "), "])")
    } else if (pairp(d) && al_eq(head(d), sym("__xa_vec_lit")) && al_truthy(&(xal_proper_list_p(tail(d))))) {
        concat("(AVal.vec [", xal_join(xal_emit_datum_list(tail(d), None), ", "), "])")
    } else if pairp(d) {
        concat("(AVal.pair ", xal_emit_datum(head(d)), " ", xal_emit_datum(tail(d)), ")")
    } else {
        "AVal.nil"
    }
}

/// Translates a list of argument expressions into Lean `AVal` expressions in source order.
pub fn xal_emit_expr_list(xs: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xal_emit_expr_list(tail(xs), nf, int_vars, tenv, bvars, cons(xal_emit_expr(head(xs), nf, int_vars, tenv, bvars), acc))
    }
}

/// Left-folds a binary Lean function name over emitted argument strings for variadic operators.
pub fn xal_fold_left(op: Val, items: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        xal_fold_left(op, tail(items), concat("(", op, " ", acc, " ", head(items), ")"))
    }
}

/// Right-folds a binary Lean function name (such as `aAppend`) over a reversed argument list.
pub fn xal_fold_right_rev(op: Val, ritems: Val, acc: Val) -> Val {
    if ritems.is_none() {
        acc
    } else {
        xal_fold_right_rev(op, tail(ritems), concat("(", op, " ", head(ritems), " ", acc, ")"))
    }
}

/// Emits sequential `progn`/`with-arena` expressions via chained Lean `let _ := ...;` bindings.
pub fn xal_emit_progn(exprs: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val) -> Val {
    if exprs.is_none() {
        "AVal.nil"
    } else if tail(exprs).is_none() {
        xal_emit_expr(head(exprs), nf, int_vars, tenv, bvars)
    } else {
        concat("(let _ := ", xal_emit_expr(head(exprs), nf, int_vars, tenv, bvars), "; ", xal_emit_progn(tail(exprs), nf, int_vars, tenv, bvars), ")")
    }
}

/// Emits short-circuiting `and` using `aTruth`, returning the final value or `AVal.nil`.
pub fn xal_emit_and(args: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val) -> Val {
    if args.is_none() {
        "aTrue"
    } else if tail(args).is_none() {
        xal_emit_expr(head(args), nf, int_vars, tenv, bvars)
    } else {
        concat("(if aTruth ", xal_emit_expr(head(args), nf, int_vars, tenv, bvars), " then ", xal_emit_and(tail(args), nf, int_vars, tenv, bvars), " else AVal.nil)")
    }
}

/// Emits short-circuiting `or`, binding each test to `__xal_or` so truthy operands evaluate once.
pub fn xal_emit_or(args: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val) -> Val {
    if args.is_none() {
        "AVal.nil"
    } else if tail(args).is_none() {
        xal_emit_expr(head(args), nf, int_vars, tenv, bvars)
    } else {
        concat("(let __xal_or := ", xal_emit_expr(head(args), nf, int_vars, tenv, bvars), "; if aTruth __xal_or then __xal_or else ", xal_emit_or(tail(args), nf, int_vars, tenv, bvars), ")")
    }
}

/// Recognizes an unshadowed `t` cond clause as an unconditional fallback branch.
pub fn xal_emit_cond_default_p(test: Val, int_vars: Val, tenv: Val, bvars: Val) -> Val {
    (
        al_eq(test, true) &&
        ((!(al_truthy(&(member(test, bvars))))) && (!(al_truthy(&(member(test, int_vars))))))
    )
}

/// Translates `cond` clauses into nested Lean `if aTruth ... then ... else ...` expressions.
pub fn xal_emit_cond(clauses: Val, nf: Val, int_vars: Val, tenv: Val, bvars: Val) -> Val {
    if clauses.is_none() {
        "AVal.nil"
    } else {
        let cl = head(clauses);
        let test = head(cl);
        let body = tail(cl);
        let is_def = xal_emit_cond_default_p(test, int_vars, tenv, bvars);
        let bstr = (if body.is_none() { (if al_truthy(&(is_def)) { "aTrue" } else { xal_emit_expr(test, nf, int_vars, tenv, bvars) }) } else { xal_emit_progn(body, nf, int_vars, tenv, bvars) });
        if al_truthy(&(is_def)) {
            bstr
        } else {
            concat("(if aTruth ", xal_emit_expr(test, nf, int_vars, tenv, bvars), " then ", bstr, " else ", xal_emit_cond(tail(clauses), nf, int_vars, tenv, bvars), ")")
        }
    }
}

