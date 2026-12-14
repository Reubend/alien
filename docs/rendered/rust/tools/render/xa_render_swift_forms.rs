// [Alien pure view (rust) | 89 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Emit a rendered Swift expression as a `return` statement in return mode or a bare statement in void mode (eliding bare `nil`).
// local
fn xar_sw_emit_ret_str(s: String, mode: String, lvl: i64) -> String {
    let pad = xar_sw_indent(lvl);
    let s2 = xar_indent_cont(s, pad);
    if ((mode == "void") && (s == "nil")) {
        ""
    } else if (mode == "void") {
        concat(pad, s2, "\n")
    } else {
        concat(pad, "return ", s2, "\n")
    }
}

/// Ensure a Swift `case:` / `default:` arm body contains at least one executable statement (emitting `break` if empty).
// local
fn xar_sw_nonempty_case_body(bstr: String, lvl: i64) -> String {
    if (bstr.len() == 0) {
        concat(xar_sw_indent(lvl), "break\n")
    } else {
        bstr
    }
}

/// Emit a fallback statement for empty return-mode blocks (`return nil` or `fatalError`), or empty in void mode.
// local
fn xar_sw_emit_pass(mode: String, lvl: i64) -> String {
    if (mode == "void") {
        ""
    } else if (mode == "ret-typed") {
        concat(xar_sw_indent(lvl), "fatalError(\"non-exhaustive\")\n")
    } else {
        concat(xar_sw_indent(lvl), "return nil\n")
    }
}

/// Format a single Swift local `let` or mutable `var` binding line, using `_ =` for wildcards and optional `: Type`.
// local
fn xar_sw_emit_let_line(nm: String, rstr: String, ty_s: Val, is_mut: bool, is_u: bool, pad: String) -> String {
    let r2 = xar_indent_cont(rstr, pad);
    let kw = (if al_truthy(&(is_mut)) { "var " } else { "let " });
    let ucmt = (if al_truthy(&(is_u)) { " // !unique" } else { "" });
    if (nm == "_") {
        concat(pad, "_ = ", r2, ucmt, "\n")
    } else if (!ty_s.is_none()) {
        concat(pad, kw, nm, ": ", ty_s, " = ", r2, ucmt, "\n")
    } else {
        concat(pad, kw, nm, " = ", r2, ucmt, "\n")
    }
}

/// Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh Swift names.
// local
fn xar_sw_let_prep_loop(bnds: Val, body: Val, outer_env: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if bnds.is_none() {
        (reverse(acc), env, stbl)
    } else {
        let b = head(bnds);
        let lhs = (if pairp(b) { head(b) } else { b });
        let rhs = (if (pairp(b) && pairp(tail(b))) { head(tail(b)) } else { None });
        let rstr = xar_sw_render_expr(rhs, outer_env, stbl);
        let (sym_2, has_ty, ty) = xar_split_let_lhs(lhs);
        let (nm, env2) = xar_sw_env_alloc_wild(sym_2, env);
        let ty_s = if al_truthy(&(has_ty)) {
            xar_sw_render_type(ty, xar_env_kw(env), outer_env, stbl)
        } else {
            None
        };
        let is_mut = xar_sk_sym_mut_p(sym_2, body, "__sw_muts", stbl);
        let is_u = (if al_truthy(&(has_ty)) { xar_ty_is_unique_p(ty) } else { None });
        let stbl2 = xar_t15_sk_bind_var_ty(stbl, sym_2, has_ty, ty, rhs);
        xar_sw_let_prep_loop(tail(bnds), body, outer_env, env2, stbl2, cons(vec![nm, rstr, ty_s, is_mut, is_u], acc))
    }
}

/// Emit prepared Swift `let`/`var` declarations at the requested indentation level.
// local
fn xar_sw_emit_let_bnds(pbnds: Val, lvl: i64, acc: Val) -> String {
    if pbnds.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let b = head(pbnds);
        let line = xar_sw_emit_let_line(al_at(b, 0), al_at(b, 1), al_at(b, 2), al_at(b, 3), al_at(b, 4), xar_sw_indent(lvl));
        xar_sw_emit_let_bnds(tail(pbnds), lvl, cons(line, acc))
    }
}

/// Emit sequential `let*` bindings in Swift, extending scope after each binding.
// local
fn xar_sw_letstar_emit_loop(bnds: Val, body: Val, lvl: i64, env: Val, stbl: Val, acc: Val) -> Val {
    if bnds.is_none() {
        (env, stbl, bytes_concat(reverse(acc)))
    } else {
        let b = head(bnds);
        let lhs = (if pairp(b) { head(b) } else { b });
        let rhs = (if (pairp(b) && pairp(tail(b))) { head(tail(b)) } else { None });
        let rstr = xar_sw_render_expr(rhs, env, stbl);
        let (sym_2, has_ty, ty) = xar_split_let_lhs(lhs);
        let ty_s = (if al_truthy(&(has_ty)) { xar_sw_render_type(ty, xar_env_kw(env), env, stbl) } else { None });
        let is_mut = xar_sk_sym_mut_p(sym_2, cons(tail(bnds), body), "__sw_muts", stbl);
        let is_u = (if al_truthy(&(has_ty)) { xar_ty_is_unique_p(ty) } else { None });
        let stbl2 = xar_t15_sk_bind_var_ty(stbl, sym_2, has_ty, ty, rhs);
        let (nm, env2) = xar_sw_env_alloc_wild(sym_2, env);
        let line = xar_sw_emit_let_line(nm, rstr, ty_s, is_mut, is_u, xar_sw_indent(lvl));
        xar_sw_letstar_emit_loop(tail(bnds), body, lvl, env2, stbl2, cons(line, acc))
    }
}

/// Check whether any `mv-let`/`bind` target symbol is mutated by `setq` inside `body`.
// local
fn xar_sw_mvlet_any_mut_p(vars: Val, body: Val, stbl: Val) -> bool {
    if vars.is_none() {
        None
    } else {
        let (sym_2, _ht, _ty) = xar_split_let_lhs(head(vars));
        if al_truthy(&(xar_sk_sym_mut_p(sym_2, body, "__sw_muts", stbl))) {
            true
        } else {
            xar_sw_mvlet_any_mut_p(tail(vars), body, stbl)
        }
    }
}

/// Allocate Swift local variable names for `mv-let`/`bind` tuple destructuring.
// local
fn xar_sw_mvlet_bind_loop(vars: Val, env: Val, acc: Val) -> Val {
    if vars.is_none() {
        (reverse(acc), env)
    } else {
        let (sym_2, _ht, _ty) = xar_split_let_lhs(head(vars));
        let (nm, env2) = xar_sw_env_alloc_wild(sym_2, env);
        xar_sw_mvlet_bind_loop(tail(vars), env2, cons(nm, acc))
    }
}

/// Emit a Swift tuple destructuring `let (a, b) = ...` (or `var` when mutated) for `mv-let`/`bind`.
// local
fn xar_sw_emit_mvlet(vars: Val, prod: Val, body: Val, lvl: i64, env: Val, stbl: Val) -> Val {
    let pad = xar_sw_indent(lvl);
    if (vars.is_none() || (!al_truthy(&(xar_proper_list_p(vars))))) {
        (env, xar_sw_emit_ret_str(xar_sw_render_expr(prod, env, stbl), "void", lvl))
    } else {
        let (nms, env2) = xar_sw_mvlet_bind_loop(vars, env, None);
        let rhs = xar_indent_cont(xar_sw_render_expr(prod, env, stbl), pad);
        let kw = (if al_truthy(&(xar_sw_mvlet_any_mut_p(vars, body, stbl))) { "var " } else { "let " });
        let lhs = (if tail(nms).is_none() { head(nms) } else { concat("(", string_join(nms, ", "), ")") });
        (env2, concat(pad, kw, lhs, " = ", rhs, "\n"))
    }
}

/// Tail-recursively render arbitrarily deep nested Swift `if`/`cond` statements in O(1) stack and O(N) time.
// local
fn xar_sw_ifcond_loop(work: Val, mode: String, env: Val, stbl: Val, acc: Val) -> String {
    if work.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let fr = head(work);
        let rem = tail(work);
        let tag = al_at(fr, 0);
        if al_eq(tag, sym("raw")) {
            xar_sw_ifcond_loop(rem, mode, env, stbl, cons(al_at(fr, 1), acc))
        } else if al_eq(tag, sym("stmts")) {
            xar_sw_ifcond_loop(rem, mode, env, stbl, cons(xar_sw_render_stmts(al_at(fr, 1), mode, al_at(fr, 2), env, stbl, None), acc))
        } else if al_eq(tag, sym("stmt")) {
            let e = al_at(fr, 1);
            let lvl = al_at(fr, 2);
            let ip = xar_if_parts(e);
            if (!ip.is_none()) {
                xar_sw_ifcond_loop(cons(vec![sym("if-chain"), al_at(ip, 0), al_at(ip, 1), al_at(ip, 2), lvl, true], rem), mode, env, stbl, acc)
            } else if (pairp(e) && symbolp(head(e)) && al_eq(head(e), sym("cond"))) {
                xar_sw_ifcond_loop(cons(vec![sym("cond-chain"), tail(e), lvl, true], rem), mode, env, stbl, acc)
            } else {
                xar_sw_ifcond_loop(rem, mode, env, stbl, cons(xar_sw_render_stmts(vec![e], mode, lvl, env, stbl, None), acc))
            }
        } else if al_eq(tag, sym("if-chain")) {
            let tst = al_at(fr, 1);
            let thn = al_at(fr, 2);
            let els = al_at(fr, 3);
            let lvl = al_at(fr, 4);
            let is_first = al_at(fr, 5);
            let pad = xar_sw_indent(lvl);
            let cstr = xar_indent_cont(xar_sw_render_cond(tst, env, stbl), pad);
            let hdr = concat(pad, (if al_truthy(&(is_first)) { "if " } else { "} else if " }), cstr, " {\n");
            let eip = xar_if_parts(els);
            let after = (if (!eip.is_none()) { cons(vec![sym("if-chain"), al_at(eip, 0), al_at(eip, 1), al_at(eip, 2), lvl, None], rem) } else { (if (els.is_none() && (mode == "void")) { cons(vec![sym("raw"), concat(pad, "}\n")], rem) } else { cons(
                vec![sym("raw"), concat(pad, "} else {\n")],
                cons(vec![sym("stmt"), els, al_wrap((lvl + 1))], cons(vec![sym("raw"), concat(pad, "}\n")], rem))
            ) }) });
            xar_sw_ifcond_loop(cons(vec![sym("stmt"), thn, al_wrap((lvl + 1))], after), mode, env, stbl, cons(hdr, acc))
        } else {
            let clauses = al_at(fr, 1);
            let lvl = al_at(fr, 2);
            let is_first = al_at(fr, 3);
            if (!pairp(clauses)) {
                let tail_2 = (if (!(mode == "void")) { {
                    let pad = xar_sw_indent(lvl);
                    if al_truthy(&(is_first)) {
                        xar_sw_emit_pass(mode, lvl)
                    } else {
                        concat(pad, "} else {\n", xar_sw_emit_pass(mode, al_wrap((lvl + 1))), pad, "}\n")
                    }
                } } else { (if al_truthy(&(is_first)) { "" } else { concat(xar_sw_indent(lvl), "}\n") }) });
                xar_sw_ifcond_loop(rem, mode, env, stbl, (if (tail_2.len() == 0) { acc } else { cons(tail_2, acc) }))
            } else {
                let cl = head(clauses);
                let crem = tail(clauses);
                if (!pairp(cl)) {
                    xar_sw_ifcond_loop(cons(vec![sym("cond-chain"), crem, lvl, is_first], rem), mode, env, stbl, acc)
                } else {
                    let tst = head(cl);
                    let body = (if tail(cl).is_none() { vec![tst] } else { tail(cl) });
                    let is_else = (
                        (al_eq(tst, true) && xar_env_rmap(env).get("t").is_none()) ||
                        (pairp(tst) && (al_eq(head(tst), sym("quote")) && al_eq(head(tail(tst)), true)))
                    );
                    let pad = xar_sw_indent(lvl);
                    if al_truthy(&(is_else)) {
                        if al_truthy(&(is_first)) {
                            xar_sw_ifcond_loop(xar_ifcond_push_body(body, lvl, rem), mode, env, stbl, acc)
                        } else {
                            xar_sw_ifcond_loop(xar_ifcond_push_body(body, al_wrap((lvl + 1)), cons(vec![sym("raw"), concat(pad, "}\n")], rem)), mode, env, stbl, cons(concat(pad, "} else {\n"), acc))
                        }
                    } else {
                        let cstr = xar_indent_cont(xar_sw_render_cond(tst, env, stbl), pad);
                        let hdr = concat(pad, (if al_truthy(&(is_first)) { "if " } else { "} else if " }), cstr, " {\n");
                        xar_sw_ifcond_loop(xar_ifcond_push_body(body, al_wrap((lvl + 1)), cons(vec![sym("cond-chain"), crem, lvl, None], rem)), mode, env, stbl, cons(hdr, acc))
                    }
                }
            }
        }
    }
}

/// Render nested `(if ...)` trees as flat Swift `if` / `else if` / `else` chains.
// local
fn xar_sw_render_if_chain(tst: Val, thn: Val, els: Val, mode: String, lvl: i64, env: Val, stbl: Val, is_first: bool, acc: Val) -> String {
    xar_sw_ifcond_loop(vec![vec![sym("if-chain"), tst, thn, els, lvl, is_first]], mode, env, stbl, acc)
}

/// Render `(cond ...)` clauses as Swift `if` / `else if` / `else` statements.
// local
fn xar_sw_render_cond_chain(clauses: Val, mode: String, lvl: i64, env: Val, stbl: Val, is_first: bool, acc: Val) -> String {
    xar_sw_ifcond_loop(vec![vec![sym("cond-chain"), clauses, lvl, is_first]], mode, env, stbl, acc)
}

/// Render a list of `(case ...)` datum keys as comma-separated Swift `case` literals.
// local
fn xar_sw_case_keys_list(ks: Val, acc: Val) -> String {
    if (!pairp(ks)) {
        string_join(reverse(acc), ", ")
    } else {
        xar_sw_case_keys_list(tail(ks), cons(xar_sw_render_quote(head(ks)), acc))
    }
}

/// Emit Swift `switch` `case`/`default` arms for `(case ...)`, filling a `default:` arm for exhaustiveness.
// local
fn xar_sw_render_case_clauses(clauses: Val, mode: String, lvl: i64, env: Val, stbl: Val, has_def: bool, acc: Val) -> String {
    if (!pairp(clauses)) {
        let pad = xar_sw_indent(lvl);
        let acc2 = if al_truthy(&(has_def)) {
            acc
        } else {
            cons(
                concat(pad, "default:\n", if (mode == "void") {
                    concat(xar_sw_indent(al_wrap((lvl + 1))), "break\n")
                } else {
                    xar_sw_emit_pass(mode, al_wrap((lvl + 1)))
                }),
                acc
            )
        };
        bytes_concat(reverse(acc2))
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_sw_render_case_clauses(rem, mode, lvl, env, stbl, has_def, acc)
        } else {
            let kpat = head(cl);
            let body = (if tail(cl).is_none() { vec![None] } else { tail(cl) });
            let is_else = xar_case_default_p(kpat);
            let pad = xar_sw_indent(lvl);
            let keys = (if al_truthy(&(is_else)) { None } else { xar_case_keys(kpat) });
            if ((!al_truthy(&(is_else))) && keys.is_none()) {
                xar_sw_render_case_clauses(rem, mode, lvl, env, stbl, has_def, acc)
            } else if (al_truthy(&(is_else)) && al_truthy(&(has_def))) {
                xar_sw_render_case_clauses(None, mode, lvl, env, stbl, has_def, acc)
            } else {
                let lbl = if al_truthy(&(is_else)) {
                    concat(pad, "default:\n")
                } else {
                    concat(pad, "case ", xar_sw_case_keys_list(keys, None), ":\n")
                };
                let bstr = xar_sw_nonempty_case_body(xar_sw_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, None), al_wrap((lvl + 1)));
                xar_sw_render_case_clauses((if al_truthy(&(is_else)) { None } else { rem }), mode, lvl, env, stbl, (if al_truthy(&(has_def)) { has_def } else { is_else }), cons(bstr, cons(lbl, acc)))
            }
        }
    }
}

/// Render `(case key ...)` as a native Swift `switch key { ... }` statement.
// local
fn xar_sw_render_case_stmt(key: Val, clauses: Val, mode: String, lvl: i64, env: Val, stbl: Val) -> String {
    let pad = xar_sw_indent(lvl);
    let kstr = xar_indent_cont(xar_sw_render_expr(key, env, stbl), pad);
    concat(pad, "switch ", kstr, " {\n", xar_sw_render_case_clauses(clauses, mode, lvl, env, stbl, None, None), pad, "}\n")
}

/// Check whether a single pattern is valid inside a Swift `switch` `case` (`allow-or` permits top-level `or` only).
// local
fn xar_sw_switch_pat_p(pat: Val, env: Val, stbl: Val, allow_or: bool) -> bool {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
        true
    } else if symbolp(pat) {
        true
    } else if (!pairp(pat)) {
        None
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("quote"))) {
        true
    } else if (al_truthy(&(allow_or)) &&
        symbolp(head(pat)) &&
        al_eq(head(pat), sym("or")) &&
        al_truthy(&(xar_proper_list_p(tail(pat))))) {
        xar_all_p(
            tail(pat),
            (|p| {
                xar_sw_switch_pat_p(p, env, stbl, None)
            })
        )
    } else if (symbolp(head(pat)) &&
        al_truthy(&(xar_proper_list_p(tail(pat)))) &&
        (!((xar_sw_prescan_lookup("__sw_adts", head(pat).to_string(), env, stbl)).is_none()))) {
        xar_all_p(
            tail(pat),
            (|p| {
                xar_sw_switch_pat_p(p, env, stbl, None)
            })
        )
    } else {
        None
    }
}

/// Check whether every clause in a `(match ...)` is compatible with native Swift `switch` syntax.
// local
fn xar_sw_switch_clauses_p(clauses: Val, env: Val, stbl: Val) -> bool {
    if clauses.is_none() {
        true
    } else if (!pairp(clauses)) {
        None
    } else {
        let cl = head(clauses);
        if (!pairp(cl)) {
            xar_sw_switch_clauses_p(tail(clauses), env, stbl)
        } else {
            let (pat, _hg, _g, _b) = xar_split_match_clause(cl);
            if al_truthy(&(xar_sw_switch_pat_p(pat, env, stbl, true))) {
                xar_sw_switch_clauses_p(tail(clauses), env, stbl)
            } else {
                None
            }
        }
    }
}

/// Record unguarded ADT variants covered by one pattern (including `or` alternatives) using bare lowercase names.
// local
fn xar_sw_collect_pat_adt(pat: Val, env: Val, stbl: Val, owner_key: Val, seen: Val) -> Val {
    if (pairp(pat) && symbolp(head(pat)) && al_eq(head(pat), sym("or"))) {
        xar_sw_collect_pat_adt_list(tail(pat), env, stbl, owner_key, seen)
    } else {
        let vraw = (if symbolp(pat) { pat.to_string() } else { (if (pairp(pat) &&
            symbolp(head(pat)) &&
            al_truthy(&(xar_proper_list_p(tail(pat)))) &&
            al_truthy(&(xar_all_p(
                tail(pat),
                (|a| {
                    (
                        symbolp(a) &&
                        (
                            (!(a.to_string() == "nil")) &&
                            (
                                (!(a.to_string() == "t")) &&
                                (xar_sw_prescan_lookup("__sw_adts", a.to_string(), env, stbl)).is_none()
                            )
                        )
                    )
                })
            )))) { head(pat).to_string() } else { None }) });
        let vinfo = (if vraw.is_none() { None } else { xar_sw_prescan_lookup("__sw_adts", vraw, env, stbl) });
        if vinfo.is_none() {
            (owner_key, seen)
        } else {
            let ok2 = (if owner_key.is_none() { al_at(vinfo, 4) } else { owner_key });
            if (!(ok2 == al_at(vinfo, 4))) {
                (owner_key, seen)
            } else {
                let (_tm, mem) = xar_resolve_mod_sym(vraw, None, env, stbl);
                let bare = (if mem.is_none() { vraw } else { mem });
                (ok2, map_put(seen, string_downcase(bare), true))
            }
        }
    }
}

/// Fold `xar-sw-collect-pat-adt` across the alternatives of an unguarded `(or ...)` pattern.
// local
fn xar_sw_collect_pat_adt_list(pats: Val, env: Val, stbl: Val, owner_key: Val, seen: Val) -> Val {
    if (!pairp(pats)) {
        (owner_key, seen)
    } else {
        let (ok2, seen2) = xar_sw_collect_pat_adt(head(pats), env, stbl, owner_key, seen);
        xar_sw_collect_pat_adt_list(tail(pats), env, stbl, ok2, seen2)
    }
}

/// Collect unguarded ADT variant names covered by a `(match ...)` clause list to detect exhaustiveness.
// local
fn xar_sw_collect_adt_covered(clauses: Val, env: Val, stbl: Val, owner_key: Val, seen: Val) -> Val {
    if (!pairp(clauses)) {
        (owner_key, seen)
    } else {
        let cl = head(clauses);
        if (!pairp(cl)) {
            xar_sw_collect_adt_covered(tail(clauses), env, stbl, owner_key, seen)
        } else {
            let (pat, has_g, _g, _b) = xar_split_match_clause(cl);
            if al_truthy(&(has_g)) {
                xar_sw_collect_adt_covered(tail(clauses), env, stbl, owner_key, seen)
            } else {
                let (ok2, seen2) = xar_sw_collect_pat_adt(pat, env, stbl, owner_key, seen);
                xar_sw_collect_adt_covered(tail(clauses), env, stbl, ok2, seen2)
            }
        }
    }
}

/// Check whether all variants of the matched ADT are unconditionally covered (so no `default:` is needed).
// local
fn xar_sw_adt_exhaustive_p(clauses: Val, env: Val, stbl: Val) -> bool {
    let (okey, seen) = xar_sw_collect_adt_covered(clauses, env, stbl, None, HashMap::new());
    if (okey.is_none() || stbl.is_none()) {
        None
    } else {
        let vraws = stbl.get(concat("__adt_vraws_", okey));
        if pairp(vraws) {
            xar_all_p(
                vraws,
                (|vr| {
                    seen.contains_key(string_downcase(vr.to_string()))
                })
            )
        } else {
            None
        }
    }
}

/// Merge two Swift environments produced by sibling `(or ...)` pattern alternatives from a shared pre-`or` base.
// local
fn xar_sw_merge_or_env(env1: Val, env2: Val) -> Val {
    vec![
        xar_merge_map(xar_env_rmap(env1), xar_env_rmap(env2)),
        xar_merge_map(xar_env_used(env1), xar_env_used(env2)),
        xar_env_kw(env1),
        xar_env_curmod(env1),
        xar_env_aliases(env1),
        xar_env_unqual(env1)
    ]
}

/// Render each alternative of a Swift `switch` `(or ...)` pattern from the same pre-`or` `env` so shared binder names match.
// local
fn xar_sw_render_switch_or_pats(pats: Val, base_env: Val, env_acc: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(pats)) {
        (reverse(acc), (if env_acc.is_none() { base_env } else { env_acc }))
    } else {
        let (ps, env2) = xar_sw_render_switch_pat(head(pats), base_env, stbl);
        let next_env = (if env_acc.is_none() { env2 } else { xar_sw_merge_or_env(env_acc, env2) });
        xar_sw_render_switch_or_pats(tail(pats), base_env, next_env, stbl, cons(ps, acc))
    }
}

/// Render a list of Swift `switch` sub-patterns while accumulating newly bound pattern variables in `env`.
// local
fn xar_sw_render_switch_subpats(pats: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(pats)) {
        (string_join(reverse(acc), ", "), env)
    } else {
        let (ps, env2) = xar_sw_render_switch_pat(head(pats), env, stbl);
        xar_sw_render_switch_subpats(tail(pats), env2, stbl, cons(ps, acc))
    }
}

/// Render a single pattern into Swift `switch` pattern syntax (`.bar(let x)`, literals, `_`, or `,`-joined `or`).
// local
fn xar_sw_render_switch_pat(pat: Val, env: Val, stbl: Val) -> Val {
    if pat.is_none() {
        ("nil", env)
    } else if al_eq(pat, true) {
        ("true", env)
    } else if numberp(pat) {
        (xar_sw_int_lit(pat), env)
    } else if f64p(pat) {
        (xar_sw_f64_lit(pat), env)
    } else if stringp(pat) {
        (xar_sw_escape_str(pat), env)
    } else if symbolp(pat) {
        let nm = pat.to_string();
        if (nm == "_") {
            ("_", env)
        } else if (nm == "nil") {
            ("nil", env)
        } else if (nm == "t") {
            ("true", env)
        } else {
            let vinfo = xar_sw_prescan_lookup("__sw_adts", nm, env, stbl);
            if ((!vinfo.is_none()) && al_truthy(&(al_at(vinfo, 3)))) {
                (concat(".", al_at(vinfo, 2)), env)
            } else {
                let (vnm, env2) = xar_sw_env_alloc(pat, env);
                (concat("let ", vnm), env2)
            }
        }
    } else if (pairp(pat) && symbolp(head(pat)) && al_eq(head(pat), sym("quote"))) {
        (xar_sw_render_quote(head(tail(pat))), env)
    } else if (pairp(pat) && symbolp(head(pat)) && al_eq(head(pat), sym("or"))) {
        let (plist, env2) = xar_sw_render_switch_or_pats(tail(pat), env, None, stbl, None);
        (string_join(plist, ", "), env2)
    } else if (pairp(pat) && symbolp(head(pat))) {
        let vinfo = xar_sw_prescan_lookup("__sw_adts", head(pat).to_string(), env, stbl);
        if (!vinfo.is_none()) {
            let cname = al_at(vinfo, 2);
            if tail(pat).is_none() {
                (concat(".", cname), env)
            } else {
                let (args_s, env2) = xar_sw_render_switch_subpats(tail(pat), env, stbl, None);
                (concat(".", cname, "(", args_s, ")"), env2)
            }
        } else {
            ("_", env)
        }
    } else {
        ("_", env)
    }
}

/// Check whether a Swift switch pattern is an unconditional catch-all (`_` or bare variable `let x`).
// local
fn xar_sw_catchall_pat_p(pstr: String, has_g: bool) -> bool {
    if (!al_truthy(&(has_g))) {
        if (pstr == "_") {
            true
        } else {
            (if (pstr.len() > 4) { string_eq_at(pstr, 0, "let ") } else { None })
        }
    } else {
        None
    }
}

/// Format a Swift `case ...:` header, attaching `where <guard>` to each alternative of a guarded `(or ...)` pattern.
// local
fn xar_sw_fmt_switch_case_hdr(pat: Val, has_g: Val, guard: Val, pad: String, env: Val, stbl: Val) -> Val {
    if (al_truthy(&(has_g)) && pairp(pat) && symbolp(head(pat)) && al_eq(head(pat), sym("or"))) {
        let (plist, env2) = xar_sw_render_switch_or_pats(tail(pat), env, None, stbl, None);
        let gstr = xar_sw_render_cond(guard, env2, stbl);
        let items = xar_map_list(
            plist,
            (|p| {
                concat(p, " where ", gstr)
            })
        );
        (concat(pad, "case ", string_join(items, ", "), ":\n"), string_join(plist, ", "), env2)
    } else {
        let (pstr, env2) = xar_sw_render_switch_pat(pat, env, stbl);
        let gstr = if al_truthy(&(has_g)) {
            concat(" where ", xar_sw_render_cond(guard, env2, stbl))
        } else {
            ""
        };
        let hdr = if ((pstr == "_") && (!al_truthy(&(has_g)))) {
            concat(pad, "default:\n")
        } else {
            concat(pad, "case ", pstr, gstr, ":\n")
        };
        (hdr, pstr, env2)
    }
}

/// Emit Swift `switch` arms for a switch-compatible `(match ...)` with native `where` guards and exhaustiveness fallback.
// local
fn xar_sw_render_match_switch_clauses(clauses: Val, mode: String, lvl: i64, env: Val, stbl: Val, is_adt: bool, is_exh: bool, has_def: bool, acc: Val) -> String {
    if (!pairp(clauses)) {
        let pad = xar_sw_indent(lvl);
        let acc2 = if (al_truthy(&(has_def)) || al_truthy(&(is_exh))) {
            acc
        } else {
            cons(
                concat(pad, "default:\n", if (mode == "void") {
                    concat(xar_sw_indent(al_wrap((lvl + 1))), "break\n")
                } else {
                    xar_sw_emit_pass(mode, al_wrap((lvl + 1)))
                }),
                acc
            )
        };
        bytes_concat(reverse(acc2))
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_sw_render_match_switch_clauses(rem, mode, lvl, env, stbl, is_adt, is_exh, has_def, acc)
        } else {
            let (pat, has_g, guard, raw_body) = xar_split_match_clause(cl);
            let body = (if raw_body.is_none() { vec![None] } else { raw_body });
            let pad = xar_sw_indent(lvl);
            let is_wild = if (!al_truthy(&(has_g))) {
                if al_eq(pat, sym("_")) {
                    true
                } else {
                    (if al_truthy(&(is_adt)) { al_eq(pat, true) } else { None })
                }
            } else {
                None
            };
            if al_truthy(&(is_wild)) {
                let bstr = xar_sw_nonempty_case_body(xar_sw_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, None), al_wrap((lvl + 1)));
                bytes_concat(reverse(cons(bstr, cons(concat(pad, "default:\n"), acc))))
            } else {
                let (hdr, pstr, env2) = xar_sw_fmt_switch_case_hdr(pat, has_g, guard, pad, env, stbl);
                let bstr = xar_sw_nonempty_case_body(xar_sw_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl, None), al_wrap((lvl + 1)));
                let now_def = (if al_truthy(&(has_def)) { has_def } else { xar_sw_catchall_pat_p(pstr, has_g) });
                xar_sw_render_match_switch_clauses((if al_truthy(&(now_def)) { None } else { rem }), mode, lvl, env, stbl, is_adt, is_exh, now_def, cons(bstr, cons(hdr, acc)))
            }
        }
    }
}

/// Conjoin non-trivial Swift boolean predicates with ` && `, collapsing to `"true"` when empty.
// local
fn xar_sw_join_conds(cs: Val) -> String {
    let kept = xar_filter(
        cs,
        (|c| {
            (!(c == "true"))
        })
    );
    if kept.is_none() {
        "true"
    } else if tail(kept).is_none() {
        head(kept)
    } else {
        string_join(kept, " && ")
    }
}

/// Build element predicates for a `(list ...)` or `(vec ...)` pattern in Swift fallback matching.
// local
fn xar_sw_pat_idx_conds(pats: Val, idx: i64, scrut: String, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(pats)) {
        reverse(acc)
    } else {
        let c = xar_sw_pat_cond(head(pats), concat(scrut, "[", idx.to_string(), "]"), env, stbl);
        xar_sw_pat_idx_conds(tail(pats), al_wrap((idx + 1)), scrut, env, stbl, (if (c == "true") { acc } else { cons(c, acc) }))
    }
}

/// Build named field predicates for a struct pattern in Swift fallback matching.
// local
fn xar_sw_pat_field_conds(fields: Val, pats: Val, scrut: String, env: Val, stbl: Val, acc: Val) -> Val {
    if ((!pairp(fields)) || (!pairp(pats))) {
        reverse(acc)
    } else {
        let fnm = xar_sw_member_ident(head(fields).to_string(), xar_env_kw(env));
        let c = xar_sw_pat_cond(head(pats), concat(scrut, ".", fnm), env, stbl);
        xar_sw_pat_field_conds(tail(fields), tail(pats), scrut, env, stbl, (if (c == "true") { acc } else { cons(c, acc) }))
    }
}

/// Build binder names `let _p0, let _p1` and sub-pattern predicates for an ADT fallback match in Swift.
// local
fn xar_sw_pat_adt_cond_args(pats: Val, idx: i64, env: Val, stbl: Val, acc_b: Val, acc_c: Val) -> Val {
    if (!pairp(pats)) {
        (string_join(reverse(acc_b), ", "), xar_sw_join_conds(reverse(acc_c)))
    } else {
        let vn = concat("_p", idx.to_string());
        let c = xar_sw_pat_cond(head(pats), vn, env, stbl);
        xar_sw_pat_adt_cond_args(tail(pats), al_wrap((idx + 1)), env, stbl, cons(concat("let ", vn), acc_b), cons(c, acc_c))
    }
}

/// Compile a general non-switch match pattern (`cons`, `list`, `vec`, `or`, ADT, struct) to a Swift boolean check.
// local
fn xar_sw_pat_cond(pat: Val, scrut: String, env: Val, stbl: Val) -> String {
    let kw = xar_env_kw(env);
    if pat.is_none() {
        concat(scrut, " == nil")
    } else if al_eq(pat, true) {
        concat(scrut, " == true")
    } else if (numberp(pat) || f64p(pat) || stringp(pat)) {
        concat(scrut, " == ", xar_sw_render_expr(pat, env, stbl))
    } else if symbolp(pat) {
        let nm = pat.to_string();
        let vinfo = xar_sw_prescan_lookup("__sw_adts", pat.to_string(), env, stbl);
        if (nm == "nil") {
            concat(scrut, " == nil")
        } else if (nm == "t") {
            concat(scrut, " == true")
        } else if ((!vinfo.is_none()) && al_truthy(&(al_at(vinfo, 3)))) {
            concat("({ if case ", xar_sw_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, kw), ".", al_at(vinfo, 2), " = ", scrut, " { return true }; return false }())")
        } else {
            "true"
        }
    } else if (!pairp(pat)) {
        "true"
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("quote"))) {
        concat(scrut, " == ", xar_sw_render_quote(head(tail(pat))))
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("or"))) {
        concat("(", string_join(
            xar_map_list(
                xar_proper_prefix(tail(pat)),
                (|p| {
                    xar_sw_pat_cond(p, scrut, env, stbl)
                })
            ),
            " || "
        ), ")")
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("cons")) && (xar_proper_list_len(tail(pat)) == 2)) {
        xar_sw_join_conds(vec![
            xar_sw_pat_cond(head(tail(pat)), concat(scrut, ".0"), env, stbl),
            xar_sw_pat_cond(head(tail(tail(pat))), concat(scrut, ".1"), env, stbl)
        ])
    } else if (symbolp(head(pat)) && (al_eq(head(pat), sym("list")) || al_eq(head(pat), sym("vec")))) {
        xar_sw_join_conds(cons(
            concat(scrut, ".count == ", xar_proper_list_len(tail(pat)).to_string()),
            xar_sw_pat_idx_conds(tail(pat), 0, scrut, env, stbl, None)
        ))
    } else if symbolp(head(pat)) {
        let vinfo = xar_sw_prescan_lookup("__sw_adts", head(pat).to_string(), env, stbl);
        if (!vinfo.is_none()) {
            let qcase = concat(xar_sw_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, kw), ".", al_at(vinfo, 2));
            if tail(pat).is_none() {
                concat("({ if case ", qcase, " = ", scrut, " { return true }; return false }())")
            } else {
                let (bstr, cstr) = xar_sw_pat_adt_cond_args(tail(pat), 0, env, stbl, None, None);
                concat("({ if case ", qcase, "(", bstr, ") = ", scrut, " { return ", cstr, " }; return false }())")
            }
        } else if al_truthy(&(xar_stbl_has_in_p(head(pat).to_string(), env, stbl))) {
            xar_sw_join_conds(cons(
                concat(scrut, " is ", xar_sw_lookup_pascal(head(pat).to_string(), env, stbl, kw)),
                xar_sw_pat_field_conds(xar_stbl_get_fields_in(head(pat).to_string(), env, stbl), tail(pat), scrut, env, stbl, None)
            ))
        } else {
            "true"
        }
    } else {
        "true"
    }
}

/// Build Swift pattern-extraction IIFE for the `idx`-th payload element of an ADT case in fallback matching.
// local
fn xar_sw_adt_extract_expr(qcase: String, arity: i64, idx: i64, access: String, cur: i64, acc: Val) -> String {
    if (cur >= arity) {
        concat("({ if case ", qcase, "(", string_join(reverse(acc), ", "), ") = ", access, " { return _e }; fatalError(\"match\") }())")
    } else {
        xar_sw_adt_extract_expr(qcase, arity, idx, access, al_wrap((cur + 1)), cons((if (cur == idx) { "let _e" } else { "_" }), acc))
    }
}

/// Collect positional payload bindings for an ADT pattern in Swift fallback matching.
// local
fn xar_sw_pat_adt_binds(qcase: String, arity: i64, pats: Val, idx: i64, access: String, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(pats)) {
        acc
    } else {
        let ax = xar_sw_adt_extract_expr(qcase, arity, idx, access, 0, None);
        xar_sw_pat_adt_binds(qcase, arity, tail(pats), al_wrap((idx + 1)), access, env, stbl, xar_sw_pat_binds(head(pats), ax, env, stbl, acc))
    }
}

/// Collect `(sym . access-expr)` bindings from a general non-switch pattern for Swift fallback matching.
// local
fn xar_sw_pat_binds(pat: Val, access: String, env: Val, stbl: Val, acc: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
        acc
    } else if symbolp(pat) {
        let nm = pat.to_string();
        if ((nm == "_") ||
            (nm == "nil") ||
            (nm == "t") ||
            (!((xar_sw_prescan_lookup("__sw_adts", nm, env, stbl)).is_none()))) {
            acc
        } else {
            cons(cons(pat, access), acc)
        }
    } else if (!pairp(pat)) {
        acc
    } else if (symbolp(head(pat)) && (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("or")))) {
        acc
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("cons")) && (xar_proper_list_len(tail(pat)) == 2)) {
        xar_sw_pat_binds(head(tail(tail(pat))), concat(access, ".1"), env, stbl, xar_sw_pat_binds(head(tail(pat)), concat(access, ".0"), env, stbl, acc))
    } else if (symbolp(head(pat)) && (al_eq(head(pat), sym("list")) || al_eq(head(pat), sym("vec")))) {
        xar_sw_pat_idx_binds(tail(pat), 0, access, env, stbl, acc)
    } else if symbolp(head(pat)) {
        let vinfo = xar_sw_prescan_lookup("__sw_adts", head(pat).to_string(), env, stbl);
        if (!vinfo.is_none()) {
            let qcase = concat(xar_sw_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, xar_env_kw(env)), ".", al_at(vinfo, 2));
            xar_sw_pat_adt_binds(qcase, xar_proper_list_len(tail(pat)), tail(pat), 0, access, env, stbl, acc)
        } else if al_truthy(&(xar_stbl_has_in_p(head(pat).to_string(), env, stbl))) {
            xar_sw_pat_field_binds(xar_stbl_get_fields_in(head(pat).to_string(), env, stbl), tail(pat), access, env, stbl, acc)
        } else {
            acc
        }
    } else {
        acc
    }
}

/// Collect indexed element bindings for `(list ...)` / `(vec ...)` fallback patterns in Swift.
// local
fn xar_sw_pat_idx_binds(pats: Val, idx: i64, access: String, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(pats)) {
        acc
    } else {
        xar_sw_pat_idx_binds(tail(pats), al_wrap((idx + 1)), access, env, stbl, xar_sw_pat_binds(head(pats), concat(access, "[", idx.to_string(), "]"), env, stbl, acc))
    }
}

/// Collect named struct field bindings for fallback struct patterns in Swift.
// local
fn xar_sw_pat_field_binds(fields: Val, pats: Val, access: String, env: Val, stbl: Val, acc: Val) -> Val {
    if ((!pairp(fields)) || (!pairp(pats))) {
        acc
    } else {
        let fnm = xar_sw_member_ident(head(fields).to_string(), xar_env_kw(env));
        xar_sw_pat_field_binds(tail(fields), tail(pats), access, env, stbl, xar_sw_pat_binds(head(pats), concat(access, ".", fnm), env, stbl, acc))
    }
}

/// Emit Swift `let` statements for collected fallback pattern bindings.
// local
fn xar_sw_emit_pat_binds(bnds: Val, lvl: i64, env: Val, acc: Val) -> Val {
    if bnds.is_none() {
        (env, bytes_concat(reverse(acc)))
    } else {
        let (nm, env2) = xar_sw_env_alloc_wild(head(head(bnds)), env);
        let line = concat(xar_sw_indent(lvl), "let ", nm, " = ", tail(head(bnds)), "\n");
        xar_sw_emit_pat_binds(tail(bnds), lvl, env2, cons(line, acc))
    }
}

/// Map pattern variable symbols directly to their access expressions inside a Swift fallback `:when` guard.
// local
fn xar_sw_guard_env(bnds: Val, env: Val) -> Val {
    if bnds.is_none() {
        env
    } else {
        let sym_2 = head(head(bnds));
        let ax = tail(head(bnds));
        let rm = map_put(xar_env_rmap(env), sym_2.to_string(), ax);
        xar_sw_guard_env(tail(bnds), vec![
            rm,
            xar_env_used(env),
            xar_env_kw(env),
            xar_env_curmod(env),
            xar_env_aliases(env),
            xar_env_unqual(env)
        ])
    }
}

/// Check whether any pattern in `pats` binds a variable in Swift fallback matching.
// local
fn xar_sw_pats_any_bind_p(pats: Val, env: Val, stbl: Val) -> bool {
    if (!pairp(pats)) {
        None
    } else if al_truthy(&(xar_sw_pat_has_bind_p(head(pats), env, stbl))) {
        true
    } else {
        xar_sw_pats_any_bind_p(tail(pats), env, stbl)
    }
}

/// Return true when a Swift fallback pattern binds at least one variable (excluding wildcards, literals, and ADT constructors).
// local
fn xar_sw_pat_has_bind_p(pat: Val, env: Val, stbl: Val) -> bool {
    if symbolp(pat) {
        let nm = pat.to_string();
        (
            (!(nm == "_")) &&
            (
                (!(nm == "nil")) &&
                ((!(nm == "t")) && (xar_sw_prescan_lookup("__sw_adts", nm, env, stbl)).is_none())
            )
        )
    } else if (!pairp(pat)) {
        None
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("quote"))) {
        None
    } else {
        xar_sw_pats_any_bind_p(tail(pat), env, stbl)
    }
}

/// Flatten expanded alternatives of a binding `(or ...)` pattern for Swift fallback matching.
// local
fn xar_sw_expand_or_alts(alts: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(alts)) {
        reverse(acc)
    } else {
        xar_sw_expand_or_alts(tail(alts), env, stbl, xar_rev_prepend(xar_sw_expand_binding_or_pat(head(alts), env, stbl), acc))
    }
}

/// Prepend reversed elements of `xs` onto `acc` for tail-safe list concatenation.
// local
fn xar_rev_prepend(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xar_rev_prepend(tail(xs), cons(head(xs), acc))
    }
}

/// Form `(cons h tc)` combinations across `tail-combos` for one head pattern `h`.
// local
fn xar_sw_pat_prod_one(h: Val, tail_combos: Val, acc: Val) -> Val {
    if tail_combos.is_none() {
        acc
    } else {
        xar_sw_pat_prod_one(h, tail(tail_combos), cons(cons(h, head(tail_combos)), acc))
    }
}

/// Compute the Cartesian product of head pattern choices and tail argument combinations.
// local
fn xar_sw_pat_product(heads: Val, tail_combos: Val, acc: Val) -> Val {
    if heads.is_none() {
        reverse(acc)
    } else {
        xar_sw_pat_product(tail(heads), tail_combos, xar_sw_pat_prod_one(head(heads), tail_combos, acc))
    }
}

/// Expand each sub-pattern of a compound pattern into argument-list combinations.
// local
fn xar_sw_expand_pat_args(args: Val, env: Val, stbl: Val) -> Val {
    if (!pairp(args)) {
        vec![None]
    } else {
        let hs = xar_sw_expand_binding_or_pat(head(args), env, stbl);
        let tcs = xar_sw_expand_pat_args(tail(args), env, stbl);
        if (pairp(hs) && tail(hs).is_none() && pairp(tcs) && tail(tcs).is_none()) {
            vec![cons(head(hs), head(tcs))]
        } else {
            xar_sw_pat_product(hs, tcs, None)
        }
    }
}

/// Expand binding `(or ...)` patterns into per-alternative patterns while keeping non-binding `or` compact.
// local
fn xar_sw_expand_binding_or_pat(pat: Val, env: Val, stbl: Val) -> Val {
    if ((!pairp(pat)) || (!symbolp(head(pat))) || al_eq(head(pat), sym("quote"))) {
        vec![pat]
    } else if al_eq(head(pat), sym("or")) {
        if al_truthy(&(xar_sw_pats_any_bind_p(tail(pat), env, stbl))) {
            xar_sw_expand_or_alts(tail(pat), env, stbl, None)
        } else {
            vec![pat]
        }
    } else if (!(al_truthy(&(xar_sw_pats_any_bind_p(tail(pat), env, stbl))))) {
        vec![pat]
    } else {
        let combos = xar_sw_expand_pat_args(tail(pat), env, stbl);
        if (pairp(combos) && tail(combos).is_none()) {
            vec![pat]
        } else {
            xar_map_list(
                combos,
                (|as_| {
                    cons(head(pat), as_)
                })
            )
        }
    }
}

/// Prepend `(cons p tail)` for each expanded pattern `p` onto reversed clause accumulator `acc`.
// local
fn xar_sw_prepend_expanded(pats: Val, tail_2: Val, acc: Val) -> Val {
    if pats.is_none() {
        acc
    } else {
        xar_sw_prepend_expanded(tail(pats), tail_2, cons(cons(head(pats), tail_2), acc))
    }
}

/// Expand Swift fallback match clauses containing binding `(or ...)` patterns into per-alternative clauses.
// local
fn xar_sw_expand_match_clauses(clauses: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(clauses)) {
        reverse(acc)
    } else {
        let cl = head(clauses);
        if (!pairp(cl)) {
            xar_sw_expand_match_clauses(tail(clauses), env, stbl, cons(cl, acc))
        } else {
            let pats = xar_sw_expand_binding_or_pat(head(cl), env, stbl);
            xar_sw_expand_match_clauses(tail(clauses), env, stbl, xar_sw_prepend_expanded(pats, tail(cl), acc))
        }
    }
}

/// Emit `if`/`else if`/`else` fallback clauses for non-switch `(match ...)` forms in Swift.
// local
fn xar_sw_render_match_if_clauses(scrut: String, clauses: Val, mode: String, lvl: i64, env: Val, stbl: Val, first: bool, acc: Val) -> String {
    if (!pairp(clauses)) {
        let pad = xar_sw_indent(lvl);
        if (mode == "void") {
            bytes_concat(reverse((if al_truthy(&(first)) { acc } else { cons(concat(pad, "}\n"), acc) })))
        } else {
            let tail_2 = if al_truthy(&(first)) {
                xar_sw_emit_pass(mode, lvl)
            } else {
                concat(pad, "} else {\n", xar_sw_emit_pass(mode, al_wrap((lvl + 1))), pad, "}\n")
            };
            bytes_concat(reverse(cons(tail_2, acc)))
        }
    } else {
        let (pat, has_g, guard, raw_body) = xar_split_match_clause(head(clauses));
        let body = (if raw_body.is_none() { vec![None] } else { raw_body });
        let pad = xar_sw_indent(lvl);
        let is_wild = al_eq(pat, sym("_"));
        let cond_base = (if al_truthy(&(is_wild)) { "true" } else { xar_sw_pat_cond(pat, scrut, env, stbl) });
        let bnds = if al_truthy(&(is_wild)) {
            None
        } else {
            reverse(xar_sw_pat_binds(pat, scrut, env, stbl, None))
        };
        let is_else = ((!al_truthy(&(has_g))) && (cond_base == "true"));
        if (al_truthy(&(first)) && al_truthy(&(is_else))) {
            let (env2, bs) = xar_sw_emit_pat_binds(bnds, lvl, env, None);
            bytes_concat(reverse(cons(xar_sw_render_stmts(body, mode, lvl, env2, stbl, None), cons(bs, acc))))
        } else if al_truthy(&(is_else)) {
            let (env2, bs) = xar_sw_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None);
            let bstr = xar_sw_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl, None);
            bytes_concat(reverse(cons(concat(pad, "}\n"), cons(bstr, cons(bs, cons(concat(pad, "} else {\n"), acc))))))
        } else {
            let genv = (if al_truthy(&(has_g)) { xar_sw_guard_env(bnds, env) } else { env });
            let gstr = (if al_truthy(&(has_g)) { xar_sw_render_cond(guard, genv, stbl) } else { None });
            let cfull = (if (!al_truthy(&(has_g))) { cond_base } else { (if (cond_base == "true") { gstr } else { concat(cond_base, " && ", gstr) }) });
            let hdr = concat(pad, (if al_truthy(&(first)) { "if " } else { "} else if " }), cfull, " {\n");
            let (env2, bs) = xar_sw_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None);
            let bstr = xar_sw_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl, None);
            xar_sw_render_match_if_clauses(scrut, tail(clauses), mode, lvl, env, stbl, None, cons(bstr, cons(bs, cons(hdr, acc))))
        }
    }
}

/// Render `(match scrut ...)` in Swift as native `switch` when compatible or `if`/`else if` fallback otherwise.
// local
fn xar_sw_render_match_stmt(scrut: Val, clauses: Val, mode: String, lvl: i64, env: Val, stbl: Val) -> String {
    let pad = xar_sw_indent(lvl);
    let sstr = xar_indent_cont(xar_sw_render_expr(scrut, env, stbl), pad);
    let is_adt = xar_match_adt_in_p(clauses, env, stbl);
    if al_truthy(&(xar_sw_switch_clauses_p(clauses, env, stbl))) {
        let is_exh = (if al_truthy(&(is_adt)) { xar_sw_adt_exhaustive_p(clauses, env, stbl) } else { None });
        concat(pad, "switch ", sstr, " {\n", xar_sw_render_match_switch_clauses(clauses, mode, lvl, env, stbl, is_adt, is_exh, None, None), pad, "}\n")
    } else {
        let cls2 = xar_sw_expand_match_clauses(clauses, env, stbl, None);
        let (mv, env2) = xar_sw_env_alloc(sym("__match"), env);
        concat(pad, "let ", mv, " = ", sstr, "\n", xar_sw_render_match_if_clauses(mv, cls2, mode, lvl, env2, stbl, true, None))
    }
}

/// Render `(recv-match ...)` in Swift via `alRecv()` / `alRecvTimeout(...)` followed by pattern matching.
// local
fn xar_sw_render_recv_match_stmt(clauses: Val, mode: String, lvl: i64, env: Val, stbl: Val) -> String {
    let (pcls, has_after, to_e, abody) = xar_split_recv_clauses(clauses, None);
    let pad = xar_sw_indent(lvl);
    if (!al_truthy(&(has_after))) {
        let (mv, env2) = xar_sw_env_alloc(sym("__msg"), env);
        concat(pad, "let ", mv, " = alRecv() // recv-match\n", if pcls.is_none() {
            xar_sw_emit_pass(mode, lvl)
        } else {
            xar_sw_render_match_stmt(string_to_symbol(mv), pcls, mode, lvl, env2, stbl)
        })
    } else {
        let (mv, env2) = xar_sw_env_alloc(sym("__msg"), env);
        let tstr = xar_sw_render_expr(to_e, env, stbl);
        let astr = xar_sw_render_stmts(abody, mode, al_wrap((lvl + 1)), env2, stbl, None);
        let mstr = if pcls.is_none() {
            xar_sw_emit_pass(mode, al_wrap((lvl + 1)))
        } else {
            xar_sw_render_match_stmt(string_to_symbol(mv), pcls, mode, al_wrap((lvl + 1)), env2, stbl)
        };
        concat(pad, "let ", mv, " = alRecvTimeout(", tstr, ") // recv-match\n", pad, "if ", mv, " == nil {\n", astr, pad, "} else {\n", mstr, pad, "}\n")
    }
}

/// Render a single tail or void Swift statement form.
// local
fn xar_sw_render_one_stmt(cur: Val, mode: String, lvl: i64, env: Val, stbl: Val, acc: Val) -> String {
    if (!(pairp(cur) && symbolp(head(cur)))) {
        bytes_concat(reverse(cons(xar_sw_emit_ret_str(xar_sw_render_expr(cur, env, stbl), mode, lvl), acc)))
    } else {
        let hn = head(cur).to_string();
        let args = tail(cur);
        if (hn == "progn") {
            if args.is_none() {
                bytes_concat(reverse(cons(xar_sw_emit_pass(mode, lvl), acc)))
            } else {
                xar_sw_render_stmts(args, mode, lvl, env, stbl, acc)
            }
        } else if (hn == "with-arena") {
            let pad = xar_sw_indent(lvl);
            bytes_concat(
                reverse(
                    cons(
                        concat(pad, "// with-arena\n", xar_sw_render_stmts((if args.is_none() { vec![None] } else { args }), mode, lvl, env, stbl, None)),
                        acc
                    )
                )
            )
        } else if al_truthy(&(xar_str_eq2(hn, "let", "par-let"))) {
            if (!pairp(args)) {
                bytes_concat(reverse(cons(xar_sw_emit_pass(mode, lvl), acc)))
            } else {
                let bnds = head(args);
                let body = (if tail(args).is_none() { vec![None] } else { tail(args) });
                if (!al_truthy(&(xar_proper_list_p(bnds)))) {
                    xar_sw_render_stmts(body, mode, lvl, env, stbl, acc)
                } else {
                    let (pbnds, env2, stbl2) = xar_sw_let_prep_loop(bnds, body, env, env, stbl, None);
                    let cmt = (if (hn == "par-let") { concat(xar_sw_indent(lvl), "// par-let\n") } else { "" });
                    let bstr = concat(cmt, xar_sw_emit_let_bnds(pbnds, lvl, None));
                    xar_sw_render_stmts(body, mode, lvl, env2, stbl2, cons(bstr, acc))
                }
            }
        } else if (hn == "let*") {
            if (!pairp(args)) {
                bytes_concat(reverse(cons(xar_sw_emit_pass(mode, lvl), acc)))
            } else {
                let bnds = head(args);
                let body = (if tail(args).is_none() { vec![None] } else { tail(args) });
                if (!al_truthy(&(xar_proper_list_p(bnds)))) {
                    xar_sw_render_stmts(body, mode, lvl, env, stbl, acc)
                } else {
                    let (env2, stbl2, bstr) = xar_sw_letstar_emit_loop(bnds, body, lvl, env, stbl, None);
                    xar_sw_render_stmts(body, mode, lvl, env2, stbl2, cons(bstr, acc))
                }
            }
        } else if al_truthy(&(xar_str_eq2(hn, "mv-let", "bind"))) {
            if (!(pairp(args) && pairp(tail(args)))) {
                bytes_concat(reverse(cons(xar_sw_emit_pass(mode, lvl), acc)))
            } else {
                let body = (if tail(tail(args)).is_none() { vec![None] } else { tail(tail(args)) });
                let (env2, bstr) = xar_sw_emit_mvlet(head(args), head(tail(args)), body, lvl, env, stbl);
                xar_sw_render_stmts(body, mode, lvl, env2, stbl, cons(bstr, acc))
            }
        } else if ((hn == "if") && (xar_proper_list_len(args) >= 2)) {
            let els = (if pairp(tail(tail(args))) { head(tail(tail(args))) } else { None });
            bytes_concat(
                reverse(
                    cons(
                        xar_sw_render_if_chain(head(args), head(tail(args)), els, mode, lvl, env, stbl, true, None),
                        acc
                    )
                )
            )
        } else if (hn == "cond") {
            bytes_concat(reverse(cons(xar_sw_render_cond_chain(args, mode, lvl, env, stbl, true, None), acc)))
        } else if (hn == "->>") {
            xar_sw_render_stmts(vec![xar_desugar_thread(args, env)], mode, lvl, env, stbl, acc)
        } else if (hn == "case") {
            if (!pairp(args)) {
                bytes_concat(reverse(cons(xar_sw_emit_pass(mode, lvl), acc)))
            } else {
                bytes_concat(reverse(cons(xar_sw_render_case_stmt(head(args), tail(args), mode, lvl, env, stbl), acc)))
            }
        } else if (hn == "match") {
            if (!pairp(args)) {
                bytes_concat(reverse(cons(xar_sw_emit_pass(mode, lvl), acc)))
            } else {
                bytes_concat(reverse(cons(xar_sw_render_match_stmt(head(args), tail(args), mode, lvl, env, stbl), acc)))
            }
        } else if (hn == "recv-match") {
            bytes_concat(reverse(cons(xar_sw_render_recv_match_stmt(args, mode, lvl, env, stbl), acc)))
        } else if (hn == "error") {
            let vals = xar_sw_render_expr_list(args, env, stbl, None);
            bytes_concat(reverse(cons(concat(xar_sw_indent(lvl), "fatalError(", al_list_head_or(vals, "\"error\""), ")\n"), acc)))
        } else if (hn == "setq") {
            if (!((xar_proper_list_len(args) == 2) && symbolp(head(args)))) {
                bytes_concat(reverse(cons(xar_sw_emit_pass(mode, lvl), acc)))
            } else {
                let pad = xar_sw_indent(lvl);
                let vnm = xar_sw_env_lookup(head(args).to_string(), env, stbl);
                let val = xar_indent_cont(xar_sw_render_expr(head(tail(args)), env, stbl), pad);
                let tail_2 = (if (mode == "void") { "" } else { concat(pad, "return ", vnm, "\n") });
                bytes_concat(reverse(cons(concat(pad, vnm, " = ", val, "\n", tail_2), acc)))
            }
        } else if (hn == "while") {
            if (!pairp(args)) {
                bytes_concat(reverse(cons(xar_sw_emit_pass(mode, lvl), acc)))
            } else {
                let pad = xar_sw_indent(lvl);
                let cstr = xar_indent_cont(xar_sw_render_cond(head(args), env, stbl), pad);
                let bstr = xar_sw_render_stmts(tail(args), "void", al_wrap((lvl + 1)), env, stbl, None);
                let tail_2 = (if (mode == "void") { "" } else { xar_sw_emit_ret_str("nil", mode, lvl) });
                bytes_concat(reverse(cons(concat(pad, "while ", cstr, " {\n", bstr, pad, "}\n", tail_2), acc)))
            }
        } else {
            bytes_concat(reverse(cons(xar_sw_emit_ret_str(xar_sw_render_expr(cur, env, stbl), mode, lvl), acc)))
        }
    }
}

/// Render a sequence of Alien body forms into Swift statements in return or void mode.
pub fn xar_sw_render_stmts(stmts: Val, mode: String, lvl: i64, env: Val, stbl: Val, acc: Val) -> String {
    if (!pairp(stmts)) {
        bytes_concat(reverse(cons(xar_sw_emit_pass(mode, lvl), acc)))
    } else {
        let cur = head(stmts);
        let rem = tail(stmts);
        if pairp(rem) {
            let s1 = xar_sw_render_one_stmt(cur, "void", lvl, env, stbl, None);
            xar_sw_render_stmts(rem, mode, lvl, env, stbl, cons(s1, acc))
        } else {
            xar_sw_render_one_stmt(cur, mode, lvl, env, stbl, acc)
        }
    }
}

/// Bind function/closure parameters into Swift scope, collecting names, types, `&rest` flag, refinements, and `!unique`.
// local
fn xar_sw_bind_params_loop(ps: Val, is_macro: Val, env: Val, stbl: Val, acc_n: Val, acc_t: Val, acc_p: Val, acc_u: Val) -> Val {
    let kw = xar_env_kw(env);
    if ps.is_none() {
        (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)
    } else if (pairp(ps) && symbolp(head(ps)) && (string_downcase(head(ps).to_string()) == "&rest")) {
        if pairp(tail(ps)) {
            let (sym_2, has_ty, ty, has_pred, pred) = xar_split_typed_param(head(tail(ps)));
            let (nm, env2) = xar_sw_env_alloc_wild(sym_2, env);
            let tys = if al_truthy(&(has_ty)) {
                xar_sw_render_type(xar_rest_elem_ty(ty, env, stbl), kw, env, stbl)
            } else {
                "Any?"
            };
            let np = (if al_truthy(&(has_pred)) { cons(pred, acc_p) } else { acc_p });
            (reverse(cons(nm, acc_n)), reverse(cons(tys, acc_t)), true, reverse(np), reverse(acc_u), env2)
        } else {
            (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)
        }
    } else if pairp(ps) {
        let (sym_2, has_ty, ty, has_pred, pred) = xar_split_typed_param(head(ps));
        let (nm, env2) = xar_sw_env_alloc_wild(sym_2, env);
        let tys = if al_truthy(&(has_ty)) {
            xar_sw_render_type(xar_t21_bor_erase(ty), kw, env, stbl)
        } else {
            "Any?"
        };
        let np = (if al_truthy(&(has_pred)) { cons(pred, acc_p) } else { acc_p });
        let nu = if (al_truthy(&(has_ty)) && al_truthy(&(xar_ty_is_unique_p(ty)))) {
            cons(concat(nm, ": ", ty.to_string()), acc_u)
        } else {
            acc_u
        };
        xar_sw_bind_params_loop(tail(ps), is_macro, env2, stbl, cons(nm, acc_n), cons(tys, acc_t), np, nu)
    } else if symbolp(ps) {
        let (nm, env2) = xar_sw_env_alloc_wild(ps, env);
        (reverse(cons(nm, acc_n)), reverse(cons("Any?", acc_t)), is_macro, reverse(acc_p), reverse(acc_u), env2)
    } else {
        (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)
    }
}

/// Bind a parameter list in a fresh local used-set and merge bound names into the outer scope.
pub fn xar_sw_bind_params(params: Val, is_macro: Val, env0: Val, stbl: Val) -> Val {
    let top_used = xar_env_used(env0);
    let param_env0 = xar_env_with_used(env0, HashMap::new());
    let (pnames, ptypes, has_rest, preqs, uniq_ps, env1_raw) = xar_sw_bind_params_loop(params, is_macro, param_env0, stbl, None, None, None, None);
    let env1 = xar_env_with_used(env1_raw, xar_merge_used_loop(map_keys(xar_env_used(env1_raw)), top_used));
    (pnames, ptypes, has_rest, preqs, uniq_ps, env1)
}

/// Format Swift function parameter declarations using unlabeled `_ name: Type` (or `_: Type` for wildcards and `Type...` for `&rest`).
// local
fn xar_sw_fmt_fn_params(pnames: Val, ptypes: Val, has_rest: Val, acc: Val) -> String {
    if pnames.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        let nm = head(pnames);
        let ty = head(ptypes);
        let is_last = tail(pnames).is_none();
        let pname = (if (nm == "_") { "_" } else { concat("_ ", nm) });
        let entry = if (al_truthy(&(has_rest)) && al_truthy(&(is_last))) {
            concat(pname, ": ", ty, "...")
        } else {
            concat(pname, ": ", ty)
        };
        xar_sw_fmt_fn_params(tail(pnames), tail(ptypes), has_rest, cons(entry, acc))
    }
}

/// Emit Swift `precondition(...)` checks for `requires` or `ensures` contracts at indentation `lvl`.
// local
fn xar_sw_render_preconds(exprs: Val, kind: String, lvl: i64, env: Val, stbl: Val, acc: Val) -> String {
    if exprs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let es = xar_sw_render_cond(head(exprs), env, stbl);
        let line = concat(xar_sw_indent(lvl), "precondition(", es, ", \"", kind, " contract failed\")\n");
        xar_sw_render_preconds(tail(exprs), kind, lvl, env, stbl, cons(line, acc))
    }
}

/// Emit Swift `// decreases: ...` contract notes at indentation `lvl`.
// local
fn xar_sw_render_contract_cmts(exprs: Val, kind: String, lvl: i64, env: Val, stbl: Val, acc: Val) -> String {
    if exprs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let es = xar_sanitize_comment(xar_sw_render_expr(head(exprs), env, stbl), None);
        let line = concat(xar_sw_indent(lvl), "// ", kind, ": ", es, "\n");
        xar_sw_render_contract_cmts(tail(exprs), kind, lvl, env, stbl, cons(line, acc))
    }
}

/// Render a Swift function body, wrapping in a `let result = ...` check block when `ensures` contracts exist.
// local
fn xar_sw_render_fn_body(body: Val, ret_mode: String, ret_ann: String, lvl: i64, ens: Val, env1: Val, stbl: Val) -> String {
    if ens.is_none() {
        xar_sw_render_stmts(body, ret_mode, lvl, env1, stbl, None)
    } else {
        let (res_nm, env_ens) = xar_sw_env_alloc(sym("result"), env1);
        let pad = xar_sw_indent(lvl);
        let res_bind = if (tail(body).is_none() && (!al_truthy(&(xar_go_compound_form_p(head(body)))))) {
            concat(pad, "let ", res_nm, " = ", xar_sw_render_expr(head(body), env1, stbl), "\n")
        } else {
            concat(pad, "let ", res_nm, ": ", ret_ann, " = {\n", xar_sw_render_stmts(body, ret_mode, al_wrap((lvl + 1)), env1, stbl, None), pad, "}()\n")
        };
        concat(res_bind, xar_sw_render_preconds(ens, "ensures", lvl, env_ens, stbl, None), pad, "return ", res_nm, "\n")
    }
}

/// Record `Bool`-typed Swift parameters in `stbl["__sw_lbools"]` so conditions test them directly without `!= nil`.
// local
fn xar_sw_record_bool_params(pnames: Val, ptypes: Val, stbl: Val) -> Val {
    if (pnames.is_none() || ptypes.is_none()) {
        stbl
    } else {
        let s1 = if (head(ptypes) == "Bool") {
            xar_sw_put_in(stbl, "__sw_lbools", head(pnames), true)
        } else {
            stbl
        };
        xar_sw_record_bool_params(tail(pnames), tail(ptypes), s1)
    }
}

/// Render a `def`/`def-`/`defun`/`defmacro` form as an idiomatic Swift `func` or `private func` (or `static func` in a module).
// local
fn xar_sw_render_defun_env(form: Val, kind_tag: String, lvl: i64, in_mod: bool, env0: Val, stbl: Val) -> String {
    let (_fn_sym, fn_raw, tparams0) = xar_split_fn_hdr(head(tail(form)));
    let (tparams_all, evars) = xar_partition_tparams(tparams0);
    let lenvs = xar_t12_len_tparams(form, tparams_all);
    let tparams = xar_t12_strip_len_tps(tparams_all, lenvs, None);
    let params = head(tail(tail(form)));
    let rest = tail(tail(tail(form)));
    let kw = xar_env_kw(env0);
    let pad = xar_sw_indent(lvl);
    let fn_name = xar_sw_sanitize_ident(fn_raw, kw);
    let mod_ctx = xar_env_to_mod_ctx(env0);
    let (tvars, tpset0) = xar_disambig_tparams(tparams, kw, true);
    let tpset_own = xar_t12_tpset_with_lens(tpset0, lenvs);
    let tpset = xar_t15_sk_merge_tpset((if stbl.is_none() { None } else { stbl.get("__cur_tpset") }), tpset_own);
    let evset = (if evars.is_none() { None } else { xar_tparam_strs_to_set(evars, HashMap::new()) });
    let stbl_tp = xar_stbl_with_evset(xar_stbl_with_tpset(stbl, tpset), evset);
    let vis = (if ((kind_tag == "local") && al_truthy(&(in_mod))) { "private static " } else { (if (kind_tag == "local") { "private " } else { (if al_truthy(&(in_mod)) { "static " } else { "" }) }) });
    if (!(params.is_none() || pairp(params) || symbolp(params))) {
        concat(pad, vis, "let ", fn_name, " = ", xar_sw_render_expr(params, env0, stbl), "\n\n")
    } else {
        let (tvars_all, wparams, wstr, stbl_w) = xar_t15_sw_prep_where(xar_t15_where(head(tail(form))), tvars, params, tpset, env0, stbl_tp);
        let (has_ret, raw_ret, has_cap, cap_spec, reqs0, ens0, decs, body) = xar_split_defun_parts_ev(rest, evset);
        let (ret_ty_expr, has_rpred, rpred) = if al_truthy(&(has_ret)) {
    xar_split_ret_refinement_tp(raw_ret, stbl_w, tpset, mod_ctx)
} else {
    (None, None, None)
};
        let (pnames, ptypes, has_rest, param_reqs, uniq_ps, env1) = xar_sw_bind_params(params, (kind_tag == "macro"), env0, stbl_w);
        let tdecl = (if tvars_all.is_none() { "" } else { concat("<", string_join(tvars_all, ", "), ">") });
        let stbl_m = map_put(map_put(stbl_w, "__sw_lbools", HashMap::new()), "__sw_muts", xar_sk_collect_muts(body, HashMap::new()));
        let stbl_fn = xar_stbl_with_param_tys(xar_sw_record_bool_params(pnames, ptypes, stbl_m), params);
        let reqs = xar_append_fast(param_reqs, reqs0);
        let ens = (if al_truthy(&(has_rpred)) { cons(rpred, ens0) } else { ens0 });
        let ret_ann = if al_truthy(&(has_ret)) {
            xar_sw_render_type_tp(ret_ty_expr, kw, env1, stbl_fn, tpset)
        } else {
            "Any?"
        };
        let ret_mode = (if ((ret_ann == "Any?") || (ret_ann == "Any")) { "ret" } else { "ret-typed" });
        let cap_s = (if al_truthy(&(has_cap)) { xar_fmt_cap_spec(cap_spec) } else { (if (!evars.is_none()) { string_join(evars, " ") } else { None }) });
        let m_cmt = (if (kind_tag == "macro") { concat(pad, "// macro\n") } else { "" });
        let c_cmt = if cap_s.is_none() {
            ""
        } else {
            concat(pad, "// !caps: ", xar_sanitize_comment(cap_s, None), "\n")
        };
        let u_all = if (al_truthy(&(has_ret)) && al_truthy(&(xar_ty_is_unique_p(ret_ty_expr)))) {
            xar_append_fast(uniq_ps, vec![concat("-> ", ret_ty_expr.to_string())])
        } else {
            uniq_ps
        };
        let u_cmt = if u_all.is_none() {
            ""
        } else {
            concat(pad, "// !unique: ", xar_sanitize_comment(string_join(u_all, ", "), None), "\n")
        };
        let pstr = xar_t15_sk_join_params(wparams, xar_sw_fmt_fn_params(pnames, ptypes, has_rest, None));
        let blvl = al_wrap((lvl + 1));
        concat(m_cmt, c_cmt, u_cmt, pad, vis, "func ", fn_name, tdecl, "(", pstr, ") -> ", ret_ann, wstr, " {\n", xar_sw_render_contract_cmts(decs, "decreases", blvl, env1, stbl_fn, None), xar_sw_render_preconds(reqs, "requires", blvl, env1, stbl_fn, None), xar_sw_render_fn_body(body, ret_mode, ret_ann, blvl, ens, env1, stbl_fn), pad, "}\n\n")
    }
}

/// Format Swift `struct` field declarations (`let field: Type`) indented at `lvl`.
// local
fn xar_sw_struct_field_lines(fields: Val, lvl: i64, env: Val, stbl: Val, kw: Val, tpset: Val, acc: Val) -> String {
    if (!pairp(fields)) {
        bytes_concat(reverse(acc))
    } else {
        let (fsym, has_ty, ty) = xar_split_typed_item(head(fields));
        let fnm = xar_sw_member_ident(fsym.to_string(), kw);
        let fty = (if al_truthy(&(has_ty)) { xar_sw_render_type_tp(ty, kw, env, stbl, tpset) } else { "Any" });
        xar_sw_struct_field_lines(tail(fields), lvl, env, stbl, kw, tpset, cons(concat(xar_sw_indent(lvl), "let ", fnm, ": ", fty, "\n"), acc))
    }
}

/// Render `(struct ...)` / `(defstruct ...)` as a clean Swift `struct` declaration.
// local
fn xar_sw_render_struct_env(form: Val, lvl: i64, env: Val, stbl: Val) -> String {
    let (_ssym, sname_raw, tparams) = xar_split_type_hdr(head(tail(form)));
    let kw = xar_env_kw(env);
    let pad = xar_sw_indent(lvl);
    let cname = xar_sw_lookup_pascal(sname_raw, env, stbl, kw);
    let (tvars, tpset) = xar_disambig_tparams(tparams, kw, true);
    let tdecl = (if tvars.is_none() { "" } else { concat("<", string_join(tvars, ", "), ">") });
    let stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
    let fields = xar_struct_fields_ctx(
        form,
        stbl_tp,
        (if tpset.is_none() { HashMap::new() } else { tpset }),
        xar_env_to_mod_ctx(env)
    );
    if fields.is_none() {
        concat(pad, "struct ", cname, tdecl, " {}\n\n")
    } else {
        concat(pad, "struct ", cname, tdecl, " {\n", xar_sw_struct_field_lines(fields, al_wrap((lvl + 1)), env, stbl_tp, kw, tpset, None), pad, "}\n\n")
    }
}

/// Test whether a type expression mentions `tlow` directly or recursively (requiring Swift `indirect enum`).
// local
fn xar_sw_ty_mentions_p(ty: Val, tlow: String) -> bool {
    if symbolp(ty) {
        let (_b, nm) = xar_strip_bang(string_downcase(ty.to_string()));
        (nm == tlow)
    } else if pairp(ty) {
        al_or(xar_sw_ty_mentions_p(head(ty), tlow), || xar_sw_ty_mentions_p(tail(ty), tlow))
    } else {
        None
    }
}

/// Test whether any variant of a `(data ...)` declaration recursively references `tlow`.
// local
fn xar_sw_data_recursive_p(variants: Val, tlow: String) -> bool {
    if (!pairp(variants)) {
        None
    } else {
        let v = head(variants);
        if (pairp(v) && al_truthy(&(xar_sw_ty_mentions_p(tail(v), tlow)))) {
            true
        } else {
            xar_sw_data_recursive_p(tail(variants), tlow)
        }
    }
}

/// Format the associated-value types of a Swift `enum` `case` declaration.
// local
fn xar_sw_enum_case_types(fields: Val, env: Val, stbl: Val, kw: Val, tpset: Val, acc: Val) -> String {
    if (!pairp(fields)) {
        string_join(reverse(acc), ", ")
    } else {
        let (_fs, has_ty, ty) = xar_split_typed_item(head(fields));
        xar_sw_enum_case_types(tail(fields), env, stbl, kw, tpset, cons(
            (if al_truthy(&(has_ty)) { xar_sw_render_type_tp(ty, kw, env, stbl, tpset) } else { "Any" }),
            acc
        ))
    }
}

/// Render each variant of a `(data ...)` declaration as a Swift `case name(...)` line.
// local
fn xar_sw_render_data_cases(variants: Val, lvl: i64, env: Val, stbl: Val, kw: Val, tpset: Val, acc: Val) -> String {
    if (!pairp(variants)) {
        bytes_concat(reverse(acc))
    } else {
        let v = head(variants);
        let vraw = (if pairp(v) { head(v).to_string() } else { v.to_string() });
        let cname = xar_sw_member_ident(vraw, kw);
        let fields = (if pairp(v) { tail(v) } else { None });
        let pad = xar_sw_indent(lvl);
        let line = if fields.is_none() {
            concat(pad, "case ", cname, "\n")
        } else {
            concat(pad, "case ", cname, "(", xar_sw_enum_case_types(fields, env, stbl, kw, tpset, None), ")\n")
        };
        xar_sw_render_data_cases(tail(variants), lvl, env, stbl, kw, tpset, cons(line, acc))
    }
}

/// Render `(data ...)` as an idiomatic Swift `enum` (or `indirect enum` when self-recursive).
// local
fn xar_sw_render_data_env(form: Val, lvl: i64, env: Val, stbl: Val) -> String {
    let (_tsym, tname_raw, tparams) = xar_split_type_hdr(head(tail(form)));
    let kw = xar_env_kw(env);
    let pad = xar_sw_indent(lvl);
    let tname = xar_sw_lookup_pascal(tname_raw, env, stbl, kw);
    let vs = tail(tail(form));
    let is_rec = xar_sw_data_recursive_p(vs, string_downcase(tname_raw));
    let (tvars, tpset) = xar_disambig_tparams(tparams, kw, true);
    let tdecl = (if tvars.is_none() { "" } else { concat("<", string_join(tvars, ", "), ">") });
    let stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
    concat(pad, (if al_truthy(&(is_rec)) { "indirect enum " } else { "enum " }), tname, tdecl, " {\n", xar_sw_render_data_cases(vs, al_wrap((lvl + 1)), env, stbl_tp, kw, tpset, None), pad, "}\n\n")
}

/// Render `(type Alias Target)` as a Swift `typealias`.
// local
fn xar_sw_render_type_alias_env(form: Val, lvl: i64, env: Val, stbl: Val) -> String {
    let (_tsym, tname_raw, tparams) = xar_split_type_hdr(head(tail(form)));
    let kw = xar_env_kw(env);
    let pad = xar_sw_indent(lvl);
    let cname = xar_sw_lookup_pascal(tname_raw, env, stbl, kw);
    let (tvars, tpset) = xar_disambig_tparams(tparams, kw, true);
    let tdecl = (if tvars.is_none() { "" } else { concat("<", string_join(tvars, ", "), ">") });
    let stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
    let rhs = xar_sw_render_type_tp(head(tail(tail(form))), kw, env, stbl_tp, tpset);
    concat(pad, "typealias ", cname, tdecl, " = ", rhs, "\n\n")
}

/// Render a trait method requirement line inside a Swift `protocol`.
// local
fn xar_sw_trait_methods(ms: Val, lvl: i64, env: Val, stbl: Val, kw: Val, tpset: Val, acc: Val) -> String {
    if ms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let (mraw, params, has_ret, ret) = xar_trait_method_parts(head(ms));
        let (pn, pt, _hr, _pr, _uq, _e2) = xar_sw_bind_params(params, None, env, stbl);
        let rty = (if al_truthy(&(has_ret)) { xar_sw_render_type_tp(ret, kw, env, stbl, tpset) } else { "Any" });
        xar_sw_trait_methods(tail(ms), lvl, env, stbl, kw, tpset, cons(
            concat(xar_sw_indent(lvl), "func ", xar_sw_sanitize_ident(mraw, kw), "(", xar_sw_fmt_fn_params(pn, pt, None, None), ") -> ", rty, "\n"),
            acc
        ))
    }
}

/// Render a `(trait ...)` declaration as a Swift `protocol` (dispatching Wave-T15 traits to witness protocols).
// local
fn xar_sw_render_trait_env(f: Val, lvl: i64, env: Val, stbl: Val) -> String {
    if al_truthy(&(xar_t18b_trait_is_dyn_p(f))) {
        xar_t18b_sw_dyn_trait(f, lvl, env, stbl)
    } else if al_truthy(&(xar_t15_trait_p(f))) {
        concat(xar_t18b_trait_eff_comment(f, concat(xar_sw_indent(lvl), "// ")), xar_t15_sw_render_trait(f, lvl, env, stbl))
    } else {
        let (traw, tyvar) = xar_trait_hdr(f);
        let kw = xar_env_kw(env);
        let pad = xar_sw_indent(lvl);
        let tname = xar_sw_lookup_pascal(traw, env, stbl, kw);
        let tpset = (if (tyvar == "") { None } else { map_put(HashMap::new(), tyvar, "Self") });
        let stbl_tp = xar_stbl_with_tpset(stbl, tpset);
        concat(xar_t18b_trait_eff_comment(f, concat(pad, "// ")), pad, "protocol ", tname, " {\n", xar_sw_trait_methods(xar_trait_methods(f), al_wrap((lvl + 1)), env, stbl_tp, kw, tpset, None), pad, "}\n\n")
    }
}

/// Render an `(impl ...)` block in Swift (dispatching Wave-T15 impls to concrete `enum` or generic `struct` witnesses).
// local
fn xar_sw_render_impl_env(f: Val, lvl: i64, in_mod: bool, env: Val, stbl: Val) -> String {
    if al_truthy(&(xar_t15_impl_p(f, env, stbl))) {
        xar_t15_sw_render_impl(f, lvl, env, stbl)
    } else {
        let (traw, ty) = xar_impl_hdr(f);
        let pad = xar_sw_indent(lvl);
        let hdr = concat(pad, "// impl (", xar_sanitize_comment(concat(traw, " ", xar_ty_expr_label(ty)), None), ")\n");
        let ds = xar_impl_members(f);
        concat(hdr, xar_sw_render_impl_bodies(ds, lvl, in_mod, env, stbl, None))
    }
}

/// Render each method of an `(impl ...)` block as a Swift function.
// local
fn xar_sw_render_impl_bodies(ds: Val, lvl: i64, in_mod: bool, env: Val, stbl: Val, acc: Val) -> String {
    if ds.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xar_sw_render_impl_bodies(tail(ds), lvl, in_mod, env, stbl, cons(xar_sw_render_defun_env(head(ds), "pub", lvl, in_mod, env, stbl), acc))
    }
}

/// Render an external `(import ...)` form as a Swift comment while eliding inline module imports.
// local
fn xar_sw_render_import(args: Val, lvl: i64, stbl: Val) -> String {
    if (args.is_none() || (!symbolp(head(args)))) {
        ""
    } else {
        let mraw = head(args).to_string();
        let mlow = string_downcase(mraw);
        if al_truthy(&(xar_inline_mod_p(mlow, stbl))) {
            ""
        } else {
            let (has_al, alias, has_on, onlys) = xar_parse_import_opts(tail(args), None, None, None, None);
            let ap = (if al_truthy(&(has_al)) { concat(" as ", alias.to_string()) } else { "" });
            let op = if (al_truthy(&(has_on)) && al_truthy(&(xar_proper_list_p(onlys)))) {
                concat(" (", string_join(xar_export_names(onlys, None), ", "), ")")
            } else {
                ""
            };
            concat(xar_sw_indent(lvl), "// import ", xar_sanitize_comment(concat(mraw, ap, op), None), "\n\n")
        }
    }
}

/// Render an inline `(module M ...)` block as a Swift `enum ModName { ... }` namespace.
// local
fn xar_sw_render_module_env(form: Val, lvl: i64, env: Val, stbl: Val, annotate: Val, docmap: Val, doc_pfx: Val) -> String {
    let mname = head(tail(form)).to_string();
    let mlow = string_downcase(mname);
    let kw = xar_env_kw(env);
    let pad = xar_sw_indent(lvl);
    let ns = xar_sw_mod_ns(mlow, kw);
    let body = tail(tail(form));
    let menv0 = xar_env_with_mod(
        xar_env_with_used(xar_sw_env_empty(stbl), xar_env_used(env)),
        mlow,
        HashMap::new(),
        HashMap::new()
    );
    let menv = xar_sw_env_seed_top_defs(body, menv0, stbl);
    let bstr = xar_sw_render_top_loop(body, stbl, annotate, menv, docmap, doc_pfx, al_wrap((lvl + 1)), true, 0, None);
    concat(pad, "enum ", ns, " {\n", bstr, pad, "}\n\n")
}

/// Dispatch a top-level or module form to its Swift declaration renderer.
// local
fn xar_sw_render_top_form(f: Val, lvl: i64, in_mod: bool, env: Val, stbl: Val, annotate: Val, docmap: Val, doc_pfx: Val, idx: Val) -> String {
    if (pairp(f) && symbolp(head(f))) {
        let hn = head(f).to_string();
        let flen = xar_proper_list_len(f);
        let pad = xar_sw_indent(lvl);
        if ((flen >= 3) &&
            ((((hn == "defun") || (hn == "defun-local") || (hn == "def") || (hn == "def-")) &&
                    al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) ||
                ((hn == "defmacro") && symbolp(head(tail(f)))))) {
            let ktag = (if al_truthy(&(xar_str_eq2(hn, "defun-local", "def-"))) { "local" } else { (if (hn == "defmacro") { "macro" } else { "pub" }) });
            xar_sw_render_defun_env(f, ktag, lvl, in_mod, env, stbl)
        } else if (al_truthy(&(xar_str_eq2(hn, "defstruct", "struct"))) &&
            (flen >= 2) &&
            (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
            xar_sw_render_struct_env(f, lvl, env, stbl)
        } else if ((hn == "data") &&
            (flen >= 2) &&
            (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
            xar_sw_render_data_env(f, lvl, env, stbl)
        } else if ((hn == "type") &&
            (flen >= 3) &&
            (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
            xar_sw_render_type_alias_env(f, lvl, env, stbl)
        } else if al_truthy(&(xar_t21a_newtype_form_p(f))) {
            xar_t21a_render_sw_decl(f, lvl, env, stbl)
        } else if ((hn == "defvar") && (flen >= 2) && symbolp(head(tail(f)))) {
            let vnm = xar_sw_sanitize_ident(head(tail(f)).to_string(), xar_env_kw(env));
            let vval = (if (flen >= 3) { xar_sw_render_expr(head(tail(tail(f))), env, stbl) } else { "nil" });
            concat(pad, (if al_truthy(&(in_mod)) { "static " } else { "" }), "var ", vnm, " = ", vval, "\n\n")
        } else if (hn == "export") {
            concat(pad, "// export: ", xar_sanitize_comment(string_join(xar_export_names(tail(f), None), ", "), None), "\n\n")
        } else if (hn == "extern-c") {
            xar_sw_indent_block(xar_render_extern_c(f, env, "swift"), pad)
        } else if (hn == "export-c") {
            xar_sw_indent_block(xar_render_export_c(f, env, "swift"), pad)
        } else if (hn == "import") {
            xar_sw_render_import(tail(f), lvl, stbl)
        } else if ((hn == "module") && (flen >= 2) && symbolp(head(tail(f)))) {
            let cpfx = (if (doc_pfx == "t:") { concat("m:", idx.to_string(), ":") } else { "" });
            xar_sw_render_module_env(f, lvl, env, stbl, annotate, docmap, cpfx)
        } else if al_truthy(&(xar_trait_form_p(f))) {
            xar_sw_render_trait_env(f, lvl, env, stbl)
        } else if al_truthy(&(xar_impl_form_p(f))) {
            xar_sw_render_impl_env(f, lvl, in_mod, env, stbl)
        } else {
            xar_sw_render_bare_top(f, lvl, in_mod, idx, env, stbl)
        }
    } else {
        xar_sw_render_bare_top(f, lvl, in_mod, idx, env, stbl)
    }
}

/// Emit a bare top-level or module-level expression in Swift, wrapping inside `private static func` when inside a module enum.
// local
fn xar_sw_render_bare_top(f: Val, lvl: i64, in_mod: bool, idx: i64, env: Val, stbl: Val) -> String {
    if al_truthy(&(in_mod)) {
        let pad = xar_sw_indent(lvl);
        concat(pad, "private static func alInit", idx.to_string(), "() {\n", xar_sw_render_stmts(vec![f], "void", al_wrap((lvl + 1)), env, stbl, None), pad, "}\n\n")
    } else {
        xar_sw_render_stmts(vec![f], "void", lvl, env, stbl, None)
    }
}

/// Indent each line of a docblock or annotation comment block by `pad` when rendering inside a Swift module enum.
// local
fn xar_sw_indent_block(s: String, pad: String) -> String {
    if ((s.len() == 0) || (pad.len() == 0)) {
        s
    } else {
        concat(pad, xar_indent_cont(
            if (al_at(s, al_wrap((s.len() - 1))) == 10) {
                (&s[0..al_wrap((s.len() - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            } else {
                s
            },
            pad
        ), "\n")
    }
}

/// Walk top-level or module forms in order, applying imports and prepending docblocks and optional `--annotate` lines.
// local
fn xar_sw_render_top_loop(forms: Val, stbl: Val, annotate: Val, env: Val, docmap: Val, doc_pfx: Val, lvl: i64, in_mod: bool, idx: i64, acc: Val) -> String {
    if forms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let f = head(forms);
        let is_imp = (pairp(f) && (symbolp(head(f)) && (head(f).to_string() == "import")));
        let env2 = (if al_truthy(&(is_imp)) { xar_sw_env_apply_import(env, f, stbl) } else { env });
        let code = xar_sw_render_top_form(f, lvl, in_mod, env, stbl, annotate, docmap, doc_pfx, idx);
        if (al_truthy(&(is_imp)) && (code.len() == 0)) {
            xar_sw_render_top_loop(tail(forms), stbl, annotate, env2, docmap, doc_pfx, lvl, in_mod, al_wrap((idx + 1)), acc)
        } else {
            let pad = xar_sw_indent(lvl);
            let ann = if al_truthy(&(annotate)) {
                xar_sw_indent_block(xar_annotate_line(f, "swift"), pad)
            } else {
                ""
            };
            let doc = xar_sw_indent_block(xar_render_docblock_for(f, docmap, doc_pfx, idx, "swift"), pad);
            xar_sw_render_top_loop(tail(forms), stbl, annotate, env2, docmap, doc_pfx, lvl, in_mod, al_wrap((idx + 1)), cons(code, cons(doc, cons(ann, acc))))
        }
    }
}

/// Insert `key -> val` into nested prescan table `stbl[tbl]`.
// local
fn xar_sw_put_in(stbl: Val, tbl: String, key: String, val: Val) -> Val {
    let m0 = stbl.get(tbl);
    map_put(stbl, tbl, map_put((if m0.is_none() { HashMap::new() } else { m0 }), key, val))
}

/// Collect rendered Swift member field names from a struct field list.
// local
fn xar_sw_collect_field_names(fields: Val, kw: Val, acc: Val) -> Val {
    if (!pairp(fields)) {
        reverse(acc)
    } else {
        let (fsym, _ht, _ty) = xar_split_typed_item(head(fields));
        xar_sw_collect_field_names(tail(fields), kw, cons(xar_sw_member_ident(fsym.to_string(), kw), acc))
    }
}

/// Register Swift `<struct>-<field>` accessors and `<struct>-with-<field>` updaters in `stbl`.
// local
fn xar_sw_prescan_struct_fields(mod_pfx: Val, slow: String, sname: String, all_fnms: Val, fields: Val, kw: Val, stbl: Val) -> Val {
    if (!pairp(fields)) {
        stbl
    } else {
        let (fsym, _ht, _ty) = xar_split_typed_item(head(fields));
        let flow = string_downcase(fsym.to_string());
        let fnm = xar_sw_member_ident(fsym.to_string(), kw);
        let akey = if mod_pfx.is_none() {
            concat(slow, "-", flow)
        } else {
            concat(mod_pfx, "/", slow, "-", flow)
        };
        let ukey = if mod_pfx.is_none() {
            concat(slow, "-with-", flow)
        } else {
            concat(mod_pfx, "/", slow, "-with-", flow)
        };
        let s1 = xar_sw_put_in(stbl, "__sw_accs", akey, fnm);
        let s2 = xar_sw_put_in(s1, "__sw_upds", ukey, vec![mod_pfx, sname, all_fnms, fnm]);
        xar_sw_prescan_struct_fields(mod_pfx, slow, sname, all_fnms, tail(fields), kw, s2)
    }
}

/// Register Swift ADT variant constructors (`(vec mod owner case-name is-zero-field owner-key)`) in `stbl`.
// local
fn xar_sw_prescan_data_variants(vs: Val, mod_pfx: Val, tname: String, okey: String, kw: Val, stbl: Val) -> Val {
    if (!pairp(vs)) {
        stbl
    } else {
        let v = head(vs);
        let vraw = (if pairp(v) { head(v).to_string() } else { v.to_string() });
        let vlow = string_downcase(vraw);
        let vkey = (if mod_pfx.is_none() { vlow } else { concat(mod_pfx, "/", vlow) });
        let cname = xar_sw_member_ident(vraw, kw);
        let is_zero = ((!pairp(v)) || tail(v).is_none());
        let s1 = xar_sw_put_in(stbl, "__sw_adts", vkey, vec![mod_pfx, tname, cname, is_zero, okey]);
        xar_sw_prescan_data_variants(tail(vs), mod_pfx, tname, okey, kw, s1)
    }
}

/// Prescan structs, ADTs, and `-> bool` functions across top-level and inline module forms.
// local
fn xar_sw_prescan_extras(forms: Val, mod_pfx: Val, kw: Val, stbl: Val) -> Val {
    if forms.is_none() {
        stbl
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (!(pairp(f) && symbolp(head(f)))) {
            xar_sw_prescan_extras(rem, mod_pfx, kw, stbl)
        } else {
            let hn = head(f).to_string();
            let flen = xar_proper_list_len(f);
            if ((hn == "module") && (flen >= 2) && symbolp(head(tail(f)))) {
                let s1 = xar_sw_prescan_extras(tail(tail(f)), string_downcase(head(tail(f)).to_string()), kw, stbl);
                xar_sw_prescan_extras(rem, mod_pfx, kw, s1)
            } else if ((flen >= 3) &&
                ((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) &&
                al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) {
                let (_fsym, fraw, _tps) = xar_split_fn_hdr(head(tail(f)));
                let (has_ret, raw_ret, _hc, _cs, _rq, _en, _dc, _bd) = xar_split_defun_parts_ev(tail(tail(tail(f))), None);
                let is_b = if al_truthy(&(has_ret)) {
                    if symbolp(raw_ret) {
                        xar_str_eq2(string_downcase(raw_ret.to_string()), "bool", "boolean")
                    } else {
                        None
                    }
                } else {
                    None
                };
                let fkey = if mod_pfx.is_none() {
                    string_downcase(fraw)
                } else {
                    concat(mod_pfx, "/", string_downcase(fraw))
                };
                let s1 = (if al_truthy(&(is_b)) { xar_sw_put_in(stbl, "__sw_bfns", fkey, true) } else { stbl });
                let s2 = (if al_truthy(&(has_ret)) { map_put(s1, concat("__t15_ret_", fkey), raw_ret) } else { s1 });
                xar_sw_prescan_extras(rem, mod_pfx, kw, s2)
            } else if (al_truthy(&(xar_str_eq2(hn, "struct", "defstruct"))) &&
                (flen >= 2) &&
                (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
                let (_ssym, sraw, _tps) = xar_split_type_hdr(head(tail(f)));
                let slow = string_downcase(sraw);
                let menv = xar_env_with_mod(xar_sw_env_empty(stbl), mod_pfx, HashMap::new(), HashMap::new());
                let sname = xar_sw_lookup_pascal(sraw, menv, stbl, kw);
                let fields = xar_struct_fields_ctx(f, stbl, HashMap::new(), xar_env_to_mod_ctx(menv));
                let fnms = xar_sw_collect_field_names(fields, kw, None);
                let mkey = (if mod_pfx.is_none() { concat("make-", slow) } else { concat(mod_pfx, "/make-", slow) });
                let pkey = (if mod_pfx.is_none() { concat(slow, "-p") } else { concat(mod_pfx, "/", slow, "-p") });
                let s1 = xar_sw_put_in(stbl, "__sw_ctors", mkey, vec![mod_pfx, sname, fnms]);
                let __th_1 = sname;
                let __th_2 = vec![mod_pfx, __th_1];
                let __th_3 = xar_sw_put_in(s1, "__sw_preds", pkey, __th_2);
                let __th_4 = xar_sw_prescan_struct_fields(mod_pfx, slow, sname, fnms, fields, kw, __th_3);
                xar_sw_prescan_extras(rem, mod_pfx, kw, __th_4)
            } else if ((hn == "data") &&
                (flen >= 3) &&
                (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
                let (_tsym, traw, _tps) = xar_split_type_hdr(head(tail(f)));
                let menv = xar_env_with_mod(xar_sw_env_empty(stbl), mod_pfx, HashMap::new(), HashMap::new());
                let tname = xar_sw_lookup_pascal(traw, menv, stbl, kw);
                let tlow = string_downcase(traw);
                let okey = (if mod_pfx.is_none() { tlow } else { concat(mod_pfx, "/", tlow) });
                let s1 = xar_sw_prescan_data_variants(tail(tail(f)), mod_pfx, tname, okey, kw, stbl);
                xar_sw_prescan_extras(rem, mod_pfx, kw, s1)
            } else {
                xar_sw_prescan_extras(rem, mod_pfx, kw, stbl)
            }
        }
    }
}

/// Emit the Swift header banner comment with function/struct/effect counts.
// local
fn xar_sw_render_banner(stats: Val) -> String {
    let df = al_at(stats, 0);
    let st = al_at(stats, 1);
    let ef = al_at(stats, 2);
    let eff = xar_format_effects(stats);
    let eff_line = (if eff.is_none() { "" } else { concat("// effects: ", eff, "\n") });
    concat("// Generated by alien-render --lang swift\n", "// [Alien pure view (swift) | ", df.to_string(), " fns, ", st.to_string(), " structs | ", ef.to_string(), " effectful]\n", eff_line, "\n")
}

/// Full Swift rendering pipeline combining prescan, injective mangling, native struct/ADT lowering, and UTF-8 hygiene.
pub fn xar_render_swift_program_full(forms0: Val, annotate: Val, cases: Val, docs: Val) -> Val {
    let r = {
        let (forms, info) = xar_t11_prepare(forms0, "swift");
        let stats = xar_prescan_with_cases(forms, cases);
        let kw = xar_sw_build_mangle(forms, al_at(stats, 7));
        let stbl0 = xar_t11_stbl(xar_fix_pascal_collisions(map_put(al_at(stats, 7), "__kw_swift", kw)), info, "swift");
        let stbl = xar_sw_prescan_extras(forms, None, kw, stbl0);
        let env0 = xar_sw_env_seed_top_defs(forms, xar_sw_env_empty(stbl), stbl);
        let banner = xar_sw_render_banner(stats);
        let body = xar_sw_render_top_loop(forms, stbl, annotate, env0, docs, "t:", 0, None, 0, None);
        let out = xar_go_fix_utf8(concat(banner, xar_t18_swift_prelude(body), xar_t21_swift_prelude(body), body));
        vec![out, al_at(stats, 0), al_at(stats, 1), al_at(stats, 2), xar_count_lines(out)]
    };
    (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3), al_at(r, 4))
}

