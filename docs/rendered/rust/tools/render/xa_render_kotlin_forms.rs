// [Alien pure view (rust) | 99 fns, 0 structs | 0 effectful]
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

/// Remove one layer of wrapping parentheses around a Kotlin condition string when safe (string-aware balanced check).
// local
fn xar_kt_strip_outer_parens(s: String) -> String {
    if al_truthy(&(xar_balanced_wrap_p(s, 40, 41))) {
        (&s[1..al_wrap((s.len() - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        s
    }
}

/// Emit a rendered Kotlin expression as a `return` statement, a tail expression (in `run`/lambda), or a bare statement.
// local
fn xar_kt_emit_ret_str(s: String, mode: String, lvl: i64) -> String {
    let pad = xar_kt_indent(lvl);
    let s2 = xar_indent_cont(s, pad);
    if ((mode == "void") || (mode == "expr") || (mode == "expr-typed")) {
        concat(pad, s2, "\n")
    } else {
        concat(pad, "return ", s2, "\n")
    }
}

/// Emit a fallback statement for empty return/expression blocks, or empty text in void mode.
// local
fn xar_kt_emit_pass(mode: String, lvl: i64) -> String {
    if (mode == "void") {
        ""
    } else if (mode == "expr") {
        concat(xar_kt_indent(lvl), "null\n")
    } else if ((mode == "ret-typed") || (mode == "expr-typed")) {
        concat(xar_kt_indent(lvl), "error(\"non-exhaustive\")\n")
    } else {
        concat(xar_kt_indent(lvl), "return null\n")
    }
}

/// Format a single Kotlin local `val` or mutable `var` binding line, emitting a bare expression for `_` discards.
// local
fn xar_kt_emit_let_line(nm: String, rstr: String, ty_s: Val, is_mut: bool, is_u: bool, pad: String) -> String {
    let r2 = xar_indent_cont(rstr, pad);
    let kw = (if al_truthy(&(is_mut)) { "var " } else { "val " });
    let ucmt = (if al_truthy(&(is_u)) { " // !unique" } else { "" });
    if (nm == "_") {
        concat(pad, r2, ucmt, "\n")
    } else if (!ty_s.is_none()) {
        concat(pad, kw, nm, ": ", ty_s, " = ", r2, ucmt, "\n")
    } else {
        concat(pad, kw, nm, " = ", r2, ucmt, "\n")
    }
}

/// Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh Kotlin names.
// local
fn xar_kt_let_prep_loop(bnds: Val, body: Val, outer_env: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if bnds.is_none() {
        (reverse(acc), env, stbl)
    } else {
        let b = head(bnds);
        let lhs = (if pairp(b) { head(b) } else { b });
        let rhs = (if (pairp(b) && pairp(tail(b))) { head(tail(b)) } else { None });
        let rstr = xar_kt_render_expr(rhs, outer_env, stbl);
        let (sym_2, has_ty, ty) = xar_split_let_lhs(lhs);
        let (nm, env2) = xar_kt_env_alloc_wild(sym_2, env);
        let ty_s = if al_truthy(&(has_ty)) {
            xar_kt_render_type(ty, xar_env_kw(env), outer_env, stbl)
        } else {
            None
        };
        let is_mut = xar_sk_sym_mut_p(sym_2, body, "__kt_muts", stbl);
        let is_u = (if al_truthy(&(has_ty)) { xar_ty_is_unique_p(ty) } else { None });
        let is_str = if (!(nm == "_")) {
            if stringp(ty_s) {
                xar_kt_is_string_ty_p(ty_s)
            } else {
                xar_kt_str_expr_p(rhs, outer_env, stbl)
            }
        } else {
            None
        };
        let stbl2 = xar_t15_sk_bind_var_ty(
            (if al_truthy(&(is_str)) { xar_kt_put_in(stbl, "__kt_lstrs", nm, true) } else { stbl }),
            sym_2,
            has_ty,
            ty,
            rhs
        );
        xar_kt_let_prep_loop(tail(bnds), body, outer_env, env2, stbl2, cons(vec![nm, rstr, ty_s, is_mut, is_u], acc))
    }
}

/// Emit prepared Kotlin `val`/`var` declarations at the requested indentation level.
// local
fn xar_kt_emit_let_bnds(pbnds: Val, lvl: i64, acc: Val) -> String {
    if pbnds.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let b = head(pbnds);
        let line = xar_kt_emit_let_line(al_at(b, 0), al_at(b, 1), al_at(b, 2), al_at(b, 3), al_at(b, 4), xar_kt_indent(lvl));
        xar_kt_emit_let_bnds(tail(pbnds), lvl, cons(line, acc))
    }
}

/// Emit sequential `let*` bindings in Kotlin, extending lexical scope and string-type tracking after each binding.
// local
fn xar_kt_letstar_emit_loop(bnds: Val, body: Val, lvl: i64, env: Val, stbl: Val, acc: Val) -> Val {
    if bnds.is_none() {
        (env, stbl, bytes_concat(reverse(acc)))
    } else {
        let b = head(bnds);
        let lhs = (if pairp(b) { head(b) } else { b });
        let rhs = (if (pairp(b) && pairp(tail(b))) { head(tail(b)) } else { None });
        let rstr = xar_kt_render_expr(rhs, env, stbl);
        let (sym_2, has_ty, ty) = xar_split_let_lhs(lhs);
        let ty_s = (if al_truthy(&(has_ty)) { xar_kt_render_type(ty, xar_env_kw(env), env, stbl) } else { None });
        let is_mut = xar_sk_sym_mut_p(sym_2, cons(tail(bnds), body), "__kt_muts", stbl);
        let is_u = (if al_truthy(&(has_ty)) { xar_ty_is_unique_p(ty) } else { None });
        let (nm, env2) = xar_kt_env_alloc_wild(sym_2, env);
        let is_str = if (!(nm == "_")) {
            (if stringp(ty_s) { xar_kt_is_string_ty_p(ty_s) } else { xar_kt_str_expr_p(rhs, env, stbl) })
        } else {
            None
        };
        let stbl2 = xar_t15_sk_bind_var_ty(
            (if al_truthy(&(is_str)) { xar_kt_put_in(stbl, "__kt_lstrs", nm, true) } else { stbl }),
            sym_2,
            has_ty,
            ty,
            rhs
        );
        let line = xar_kt_emit_let_line(nm, rstr, ty_s, is_mut, is_u, xar_kt_indent(lvl));
        xar_kt_letstar_emit_loop(tail(bnds), body, lvl, env2, stbl2, cons(line, acc))
    }
}

/// Check whether any `mv-let`/`bind` target symbol is mutated by `setq` inside `body`.
// local
fn xar_kt_mvlet_any_mut_p(vars: Val, body: Val, stbl: Val) -> bool {
    if vars.is_none() {
        None
    } else {
        let (sym_2, _ht, _ty) = xar_split_let_lhs(head(vars));
        if al_truthy(&(xar_sk_sym_mut_p(sym_2, body, "__kt_muts", stbl))) {
            true
        } else {
            xar_kt_mvlet_any_mut_p(tail(vars), body, stbl)
        }
    }
}

/// Allocate Kotlin destructuring target variable names for `mv-let`/`bind`.
// local
fn xar_kt_mvlet_bind_loop(vars: Val, env: Val, acc: Val) -> Val {
    if vars.is_none() {
        (reverse(acc), env)
    } else {
        let (sym_2, _ht, _ty) = xar_split_let_lhs(head(vars));
        let (nm, env2) = xar_kt_env_alloc_wild(sym_2, env);
        xar_kt_mvlet_bind_loop(tail(vars), env2, cons(nm, acc))
    }
}

/// Emit a Kotlin destructuring `val (a, b) = ...` (or `var` when mutated) declaration for `mv-let`/`bind`.
// local
fn xar_kt_emit_mvlet(vars: Val, prod: Val, body: Val, lvl: i64, env: Val, stbl: Val) -> Val {
    let pad = xar_kt_indent(lvl);
    if (vars.is_none() || (!al_truthy(&(xar_proper_list_p(vars))))) {
        (env, xar_kt_emit_ret_str(xar_kt_render_expr(prod, env, stbl), "void", lvl))
    } else {
        let (nms, env2) = xar_kt_mvlet_bind_loop(vars, env, None);
        let rhs = xar_indent_cont(xar_kt_render_expr(prod, env, stbl), pad);
        let kw = (if al_truthy(&(xar_kt_mvlet_any_mut_p(vars, body, stbl))) { "var " } else { "val " });
        let lhs = (if tail(nms).is_none() { head(nms) } else { concat("(", string_join(nms, ", "), ")") });
        (env2, concat(pad, kw, lhs, " = ", rhs, "\n"))
    }
}

/// Tail-recursively render arbitrarily deep nested Kotlin `if`/`when` statements in O(1) stack and O(N) time.
// local
fn xar_kt_ifcond_loop(work: Val, mode: String, env: Val, stbl: Val, acc: Val) -> String {
    if work.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let fr = head(work);
        let rem = tail(work);
        let tag = al_at(fr, 0);
        if al_eq(tag, sym("raw")) {
            xar_kt_ifcond_loop(rem, mode, env, stbl, cons(al_at(fr, 1), acc))
        } else if al_eq(tag, sym("stmts")) {
            xar_kt_ifcond_loop(rem, mode, env, stbl, cons(xar_kt_render_stmts(al_at(fr, 1), mode, al_at(fr, 2), env, stbl, None), acc))
        } else if al_eq(tag, sym("stmt")) {
            let e = al_at(fr, 1);
            let lvl = al_at(fr, 2);
            let ip = xar_if_parts(e);
            if (!ip.is_none()) {
                xar_kt_ifcond_loop(cons(vec![sym("if-chain"), al_at(ip, 0), al_at(ip, 1), al_at(ip, 2), lvl, true], rem), mode, env, stbl, acc)
            } else if (pairp(e) && symbolp(head(e)) && al_eq(head(e), sym("cond"))) {
                let pad = xar_kt_indent(lvl);
                xar_kt_ifcond_loop(cons(
                    vec![sym("cond-br"), tail(e), al_wrap((lvl + 1)), None],
                    cons(vec![sym("raw"), concat(pad, "}\n")], rem)
                ), mode, env, stbl, cons(concat(pad, "when {\n"), acc))
            } else {
                xar_kt_ifcond_loop(rem, mode, env, stbl, cons(xar_kt_render_stmts(vec![e], mode, lvl, env, stbl, None), acc))
            }
        } else if al_eq(tag, sym("if-chain")) {
            let tst = al_at(fr, 1);
            let thn = al_at(fr, 2);
            let els = al_at(fr, 3);
            let lvl = al_at(fr, 4);
            let is_first = al_at(fr, 5);
            let pad = xar_kt_indent(lvl);
            let cstr = xar_indent_cont(xar_kt_strip_outer_parens(xar_kt_render_cond(tst, env, stbl)), pad);
            let hdr = concat(pad, (if al_truthy(&(is_first)) { "if (" } else { "} else if (" }), cstr, ") {\n");
            let eip = xar_if_parts(els);
            let after = (if (!eip.is_none()) { cons(vec![sym("if-chain"), al_at(eip, 0), al_at(eip, 1), al_at(eip, 2), lvl, None], rem) } else { (if (els.is_none() && (mode == "void")) { cons(vec![sym("raw"), concat(pad, "}\n")], rem) } else { cons(
                vec![sym("raw"), concat(pad, "} else {\n")],
                cons(vec![sym("stmt"), els, al_wrap((lvl + 1))], cons(vec![sym("raw"), concat(pad, "}\n")], rem))
            ) }) });
            xar_kt_ifcond_loop(cons(vec![sym("stmt"), thn, al_wrap((lvl + 1))], after), mode, env, stbl, cons(hdr, acc))
        } else {
            let clauses = al_at(fr, 1);
            let lvl = al_at(fr, 2);
            let has_def = al_at(fr, 3);
            if (!pairp(clauses)) {
                let acc2 = if (al_truthy(&(has_def)) || (mode == "void")) {
                    acc
                } else {
                    {
                        let pad = xar_kt_indent(lvl);
                        cons(concat(pad, "else -> {\n", xar_kt_emit_pass(mode, al_wrap((lvl + 1))), pad, "}\n"), acc)
                    }
                };
                xar_kt_ifcond_loop(rem, mode, env, stbl, acc2)
            } else {
                let cl = head(clauses);
                let crem = tail(clauses);
                if (!pairp(cl)) {
                    xar_kt_ifcond_loop(cons(vec![sym("cond-br"), crem, lvl, has_def], rem), mode, env, stbl, acc)
                } else {
                    let tst = head(cl);
                    let body = (if tail(cl).is_none() { vec![tst] } else { tail(cl) });
                    let is_else = (
                        (al_eq(tst, true) && xar_env_rmap(env).get("t").is_none()) ||
                        (pairp(tst) && (al_eq(head(tst), sym("quote")) && al_eq(head(tail(tst)), true)))
                    );
                    let pad = xar_kt_indent(lvl);
                    let lhs = if al_truthy(&(is_else)) {
                        "else"
                    } else {
                        xar_indent_cont(xar_kt_render_cond(tst, env, stbl), pad)
                    };
                    let next_br = vec![
                        sym("cond-br"),
                        (if al_truthy(&(is_else)) { None } else { crem }),
                        lvl,
                        (if al_truthy(&(has_def)) { has_def } else { is_else })
                    ];
                    xar_kt_ifcond_loop(xar_ifcond_push_body(
                        body,
                        al_wrap((lvl + 1)),
                        cons(vec![sym("raw"), concat(pad, "}\n")], cons(next_br, rem))
                    ), mode, env, stbl, cons(concat(pad, lhs, " -> {\n"), acc))
                }
            }
        }
    }
}

/// Render nested `(if ...)` trees as flat Kotlin `if (...) { ... } else if (...) { ... } else { ... }` chains.
// local
fn xar_kt_render_if_chain(tst: Val, thn: Val, els: Val, mode: String, lvl: i64, env: Val, stbl: Val, is_first: bool, acc: Val) -> String {
    xar_kt_ifcond_loop(vec![vec![sym("if-chain"), tst, thn, els, lvl, is_first]], mode, env, stbl, acc)
}

/// Render `(cond ...)` as an idiomatic Kotlin `when { ... }` block in O(1) stack and O(N) time.
// local
fn xar_kt_render_cond_stmt(clauses: Val, mode: String, lvl: i64, env: Val, stbl: Val) -> String {
    let pad = xar_kt_indent(lvl);
    xar_kt_ifcond_loop(vec![vec![sym("cond-br"), clauses, al_wrap((lvl + 1)), None], vec![sym("raw"), concat(pad, "}\n")]], mode, env, stbl, vec![concat(pad, "when {\n")])
}

/// Render a list of `(case ...)` datum keys as comma-separated Kotlin `when` branch keys.
// local
fn xar_kt_case_keys_list(ks: Val, acc: Val) -> String {
    if (!pairp(ks)) {
        string_join(reverse(acc), ", ")
    } else {
        xar_kt_case_keys_list(tail(ks), cons(xar_kt_render_quote(head(ks)), acc))
    }
}

/// Emit Kotlin `when (key)` arms for `(case ...)`, adding `else ->` when needed in value-returning modes.
// local
fn xar_kt_render_case_clauses(clauses: Val, mode: String, lvl: i64, env: Val, stbl: Val, has_def: bool, acc: Val) -> String {
    if (!pairp(clauses)) {
        let pad = xar_kt_indent(lvl);
        let acc2 = if (al_truthy(&(has_def)) || (mode == "void")) {
            acc
        } else {
            cons(concat(pad, "else -> {\n", xar_kt_emit_pass(mode, al_wrap((lvl + 1))), pad, "}\n"), acc)
        };
        bytes_concat(reverse(acc2))
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_kt_render_case_clauses(rem, mode, lvl, env, stbl, has_def, acc)
        } else {
            let kpat = head(cl);
            let body = (if tail(cl).is_none() { vec![None] } else { tail(cl) });
            let is_else = xar_case_default_p(kpat);
            let pad = xar_kt_indent(lvl);
            let keys = (if al_truthy(&(is_else)) { None } else { xar_case_keys(kpat) });
            if ((!al_truthy(&(is_else))) && keys.is_none()) {
                xar_kt_render_case_clauses(rem, mode, lvl, env, stbl, has_def, acc)
            } else if (al_truthy(&(is_else)) && al_truthy(&(has_def))) {
                xar_kt_render_case_clauses(None, mode, lvl, env, stbl, has_def, acc)
            } else {
                let lhs = (if al_truthy(&(is_else)) { "else" } else { xar_kt_case_keys_list(keys, None) });
                let bstr = xar_kt_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, None);
                xar_kt_render_case_clauses((if al_truthy(&(is_else)) { None } else { rem }), mode, lvl, env, stbl, (if al_truthy(&(has_def)) { has_def } else { is_else }), cons(concat(pad, lhs, " -> {\n", bstr, pad, "}\n"), acc))
            }
        }
    }
}

/// Render `(case key ...)` as a native Kotlin `when (key) { ... }` statement.
// local
fn xar_kt_render_case_stmt(key: Val, clauses: Val, mode: String, lvl: i64, env: Val, stbl: Val) -> String {
    let pad = xar_kt_indent(lvl);
    let kstr = xar_indent_cont(xar_kt_render_expr(key, env, stbl), pad);
    concat(pad, "when (", kstr, ") {\n", xar_kt_render_case_clauses(clauses, mode, al_wrap((lvl + 1)), env, stbl, None, None), pad, "}\n")
}

/// Test whether a pattern symbol is a plain variable/wildcard binder (not `nil`, `t`, or an ADT constructor).
// local
fn xar_kt_plain_var_pat_p(p: Val, env: Val, stbl: Val) -> bool {
    if symbolp(p) {
        {
            let nm = p.to_string();
            (
                (!(nm == "nil")) &&
                ((!(nm == "t")) && (xar_sw_prescan_lookup("__kt_adts", nm, env, stbl)).is_none())
            )
        }
    } else {
        None
    }
}

/// Check whether a single pattern can be used directly as a Kotlin `when (expr)` subject branch (no nested conditions).
// local
fn xar_kt_when_subj_pat_p(pat: Val, env: Val, stbl: Val) -> bool {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
        true
    } else if symbolp(pat) {
        true
    } else if (!pairp(pat)) {
        None
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("quote"))) {
        true
    } else if (symbolp(head(pat)) &&
        al_truthy(&(xar_proper_list_p(tail(pat)))) &&
        (!((xar_sw_prescan_lookup("__kt_adts", head(pat).to_string(), env, stbl)).is_none()))) {
        xar_all_p(
            tail(pat),
            (|p| {
                xar_kt_plain_var_pat_p(p, env, stbl)
            })
        )
    } else {
        None
    }
}

/// Record unguarded ADT variants covered by one pattern (including `or` alternatives) using bare lowercase names.
// local
fn xar_kt_collect_pat_adt(pat: Val, env: Val, stbl: Val, owner_key: Val, seen: Val) -> Val {
    if (pairp(pat) && symbolp(head(pat)) && al_eq(head(pat), sym("or"))) {
        xar_kt_collect_pat_adt_list(tail(pat), env, stbl, owner_key, seen)
    } else {
        let vraw = (if symbolp(pat) { pat.to_string() } else { (if (pairp(pat) &&
            symbolp(head(pat)) &&
            al_truthy(&(xar_proper_list_p(tail(pat)))) &&
            al_truthy(&(xar_all_p(
                tail(pat),
                (|a| {
                    xar_kt_plain_var_pat_p(a, env, stbl)
                })
            )))) { head(pat).to_string() } else { None }) });
        let vinfo = (if vraw.is_none() { None } else { xar_sw_prescan_lookup("__kt_adts", vraw, env, stbl) });
        if vinfo.is_none() {
            (owner_key, seen)
        } else {
            let ok2 = (if owner_key.is_none() { al_at(vinfo, 6) } else { owner_key });
            if (!(ok2 == al_at(vinfo, 6))) {
                (owner_key, seen)
            } else {
                let (_tm, mem) = xar_resolve_mod_sym(vraw, None, env, stbl);
                let bare = (if mem.is_none() { vraw } else { mem });
                (ok2, map_put(seen, string_downcase(bare), true))
            }
        }
    }
}

/// Fold `xar-kt-collect-pat-adt` across the alternatives of an unguarded `(or ...)` pattern.
// local
fn xar_kt_collect_pat_adt_list(pats: Val, env: Val, stbl: Val, owner_key: Val, seen: Val) -> Val {
    if (!pairp(pats)) {
        (owner_key, seen)
    } else {
        let (ok2, seen2) = xar_kt_collect_pat_adt(head(pats), env, stbl, owner_key, seen);
        xar_kt_collect_pat_adt_list(tail(pats), env, stbl, ok2, seen2)
    }
}

/// Collect unguarded ADT variant names covered by a `(match ...)` clause list to detect exhaustiveness.
// local
fn xar_kt_collect_adt_covered(clauses: Val, env: Val, stbl: Val, owner_key: Val, seen: Val) -> Val {
    if (!pairp(clauses)) {
        (owner_key, seen)
    } else {
        let cl = head(clauses);
        if (!pairp(cl)) {
            xar_kt_collect_adt_covered(tail(clauses), env, stbl, owner_key, seen)
        } else {
            let (pat, has_g, _g, _b) = xar_split_match_clause(cl);
            if al_truthy(&(has_g)) {
                xar_kt_collect_adt_covered(tail(clauses), env, stbl, owner_key, seen)
            } else {
                let (ok2, seen2) = xar_kt_collect_pat_adt(pat, env, stbl, owner_key, seen);
                xar_kt_collect_adt_covered(tail(clauses), env, stbl, ok2, seen2)
            }
        }
    }
}

/// Check whether all variants of the matched ADT are unconditionally covered (so no `else ->` is needed).
// local
fn xar_kt_adt_exhaustive_p(clauses: Val, env: Val, stbl: Val) -> bool {
    let (okey, seen) = xar_kt_collect_adt_covered(clauses, env, stbl, None, HashMap::new());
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

/// Extract a canonical deduplication key for a Kotlin `when (expr)` branch head (or nil if wildcard/default).
// local
fn xar_kt_pat_head_key(pat: Val, env: Val, stbl: Val) -> Val {
    let vraw = (if symbolp(pat) { pat.to_string() } else { (if (pairp(pat) && symbolp(head(pat))) { head(pat).to_string() } else { None }) });
    let vinfo = (if vraw.is_none() { None } else { xar_sw_prescan_lookup("__kt_adts", vraw, env, stbl) });
    if vinfo.is_none() {
        None
    } else {
        concat("adt:", al_at(vinfo, 6), ":", al_at(vinfo, 2))
    }
}

/// Verify that all `match` clauses are unguarded, subject-compatible, and have distinct ADT branch heads.
// local
fn xar_kt_when_subj_ok_p(clauses: Val, env: Val, stbl: Val, seen: Val) -> bool {
    if clauses.is_none() {
        true
    } else if (!pairp(clauses)) {
        None
    } else {
        let cl = head(clauses);
        if (!pairp(cl)) {
            xar_kt_when_subj_ok_p(tail(clauses), env, stbl, seen)
        } else {
            let (pat, has_g, _g, _b) = xar_split_match_clause(cl);
            if (al_truthy(&(has_g)) || (!(al_truthy(&(xar_kt_when_subj_pat_p(pat, env, stbl)))))) {
                None
            } else {
                let hk = xar_kt_pat_head_key(pat, env, stbl);
                if hk.is_none() {
                    xar_kt_when_subj_ok_p(tail(clauses), env, stbl, seen)
                } else if seen.contains_key(hk) {
                    None
                } else {
                    xar_kt_when_subj_ok_p(tail(clauses), env, stbl, map_put(seen, hk, true))
                }
            }
        }
    }
}

/// Collect Kotlin `val x = scrut.field` bindings for an ADT or struct pattern's positional arguments.
// local
fn xar_kt_pat_field_binds(fnames: Val, pats: Val, access: String, env: Val, stbl: Val, acc: Val) -> Val {
    if ((!pairp(fnames)) || (!pairp(pats))) {
        acc
    } else {
        xar_kt_pat_field_binds(tail(fnames), tail(pats), access, env, stbl, xar_kt_pat_binds(head(pats), concat(access, ".", head(fnames)), env, stbl, acc))
    }
}

/// Collect indexed element bindings for `(list ...)` / `(vec ...)` patterns in Kotlin.
// local
fn xar_kt_pat_idx_binds(pats: Val, idx: i64, access: String, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(pats)) {
        acc
    } else {
        xar_kt_pat_idx_binds(tail(pats), al_wrap((idx + 1)), access, env, stbl, xar_kt_pat_binds(head(pats), concat(access, "[", idx.to_string(), "]"), env, stbl, acc))
    }
}

/// Collect `(sym . access-expr)` bindings from any Alien `match` pattern for Kotlin.
// local
fn xar_kt_pat_binds(pat: Val, access: String, env: Val, stbl: Val, acc: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
        acc
    } else if symbolp(pat) {
        let nm = pat.to_string();
        if ((nm == "_") ||
            (nm == "nil") ||
            (nm == "t") ||
            (!((xar_sw_prescan_lookup("__kt_adts", nm, env, stbl)).is_none()))) {
            acc
        } else {
            cons(cons(pat, access), acc)
        }
    } else if (!pairp(pat)) {
        acc
    } else if (symbolp(head(pat)) && (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("or")))) {
        acc
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("cons")) && (xar_proper_list_len(tail(pat)) == 2)) {
        xar_kt_pat_binds(head(tail(tail(pat))), concat(access, ".second"), env, stbl, xar_kt_pat_binds(head(tail(pat)), concat(access, ".first"), env, stbl, acc))
    } else if (symbolp(head(pat)) && (al_eq(head(pat), sym("list")) || al_eq(head(pat), sym("vec")))) {
        xar_kt_pat_idx_binds(tail(pat), 0, access, env, stbl, acc)
    } else if symbolp(head(pat)) {
        let vinfo = xar_sw_prescan_lookup("__kt_adts", head(pat).to_string(), env, stbl);
        if (!vinfo.is_none()) {
            xar_kt_pat_field_binds(al_at(vinfo, 5), tail(pat), access, env, stbl, acc)
        } else if al_truthy(&(xar_stbl_has_in_p(head(pat).to_string(), env, stbl))) {
            let fnms = xar_kt_collect_field_names(xar_stbl_get_fields_in(head(pat).to_string(), env, stbl), xar_env_kw(env), None);
            xar_kt_pat_field_binds(fnms, tail(pat), access, env, stbl, acc)
        } else {
            acc
        }
    } else {
        acc
    }
}

/// Emit Kotlin `val x = expr` statements for collected pattern bindings.
// local
fn xar_kt_emit_pat_binds(bnds: Val, lvl: i64, env: Val, acc: Val) -> Val {
    if bnds.is_none() {
        (env, bytes_concat(reverse(acc)))
    } else {
        let (nm, env2) = xar_kt_env_alloc_wild(head(head(bnds)), env);
        let line = if (nm == "_") {
            ""
        } else {
            concat(xar_kt_indent(lvl), "val ", nm, " = ", tail(head(bnds)), "\n")
        };
        xar_kt_emit_pat_binds(tail(bnds), lvl, env2, cons(line, acc))
    }
}

/// Render the Kotlin `when (scrut)` branch header (`is Foo.Bar`, literal, or `else`) for a subject-compatible pattern.
// local
fn xar_kt_when_subj_lhs(pat: Val, env: Val, stbl: Val, is_adt: bool) -> String {
    let kw = xar_env_kw(env);
    if pat.is_none() {
        "null"
    } else if al_eq(pat, true) {
        if al_truthy(&(is_adt)) {
            "else"
        } else {
            "true"
        }
    } else if (numberp(pat) || f64p(pat) || stringp(pat)) {
        xar_kt_render_expr(pat, env, stbl)
    } else if symbolp(pat) {
        let nm = pat.to_string();
        let vinfo = xar_sw_prescan_lookup("__kt_adts", nm, env, stbl);
        if (!vinfo.is_none()) {
            concat("is ", xar_kt_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, kw), ".", al_at(vinfo, 2))
        } else if (nm == "nil") {
            "null"
        } else if (nm == "t") {
            if al_truthy(&(is_adt)) {
                "else"
            } else {
                "true"
            }
        } else {
            "else"
        }
    } else if (pairp(pat) && symbolp(head(pat)) && al_eq(head(pat), sym("quote"))) {
        xar_kt_render_quote(head(tail(pat)))
    } else if (pairp(pat) && symbolp(head(pat))) {
        let vinfo = xar_sw_prescan_lookup("__kt_adts", head(pat).to_string(), env, stbl);
        if (!vinfo.is_none()) {
            concat("is ", xar_kt_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, kw), ".", al_at(vinfo, 2))
        } else {
            "else"
        }
    } else {
        "else"
    }
}

/// Emit Kotlin `when (scrut)` branches for unguarded distinct ADT/literal `(match ...)` clauses.
// local
fn xar_kt_render_match_subj_clauses(scrut: String, clauses: Val, mode: String, lvl: i64, env: Val, stbl: Val, is_adt: bool, is_exh: bool, has_def: bool, acc: Val) -> String {
    if (!pairp(clauses)) {
        let pad = xar_kt_indent(lvl);
        let acc2 = if (al_truthy(&(has_def)) || al_truthy(&(is_exh)) || (mode == "void")) {
            acc
        } else {
            cons(concat(pad, "else -> {\n", xar_kt_emit_pass(mode, al_wrap((lvl + 1))), pad, "}\n"), acc)
        };
        bytes_concat(reverse(acc2))
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_kt_render_match_subj_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, is_exh, has_def, acc)
        } else {
            let (pat, _hg, _g, raw_body) = xar_split_match_clause(cl);
            let body = (if raw_body.is_none() { vec![None] } else { raw_body });
            let pad = xar_kt_indent(lvl);
            let lhs = xar_kt_when_subj_lhs(pat, env, stbl, is_adt);
            let is_else = (lhs == "else");
            let bnds = reverse(xar_kt_pat_binds(pat, scrut, env, stbl, None));
            let (env2, bs) = xar_kt_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None);
            let bstr = xar_kt_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl, None);
            xar_kt_render_match_subj_clauses(scrut, (if al_truthy(&(is_else)) { None } else { rem }), mode, lvl, env, stbl, is_adt, is_exh, (if al_truthy(&(has_def)) { has_def } else { is_else }), cons(concat(pad, lhs, " -> {\n", bs, bstr, pad, "}\n"), acc))
        }
    }
}

/// Conjoin non-trivial Kotlin boolean predicates with ` && `, collapsing to `"true"` when empty.
// local
fn xar_kt_join_conds(cs: Val) -> String {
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

/// Build element sub-pattern predicates for `(list ...)` / `(vec ...)` patterns in Kotlin.
// local
fn xar_kt_pat_idx_conds(pats: Val, idx: i64, scrut: String, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(pats)) {
        reverse(acc)
    } else {
        let c = xar_kt_pat_cond(head(pats), concat(scrut, "[", idx.to_string(), "]"), env, stbl);
        xar_kt_pat_idx_conds(tail(pats), al_wrap((idx + 1)), scrut, env, stbl, (if (c == "true") { acc } else { cons(c, acc) }))
    }
}

/// Build field sub-pattern predicates for ADT or struct patterns in Kotlin.
// local
fn xar_kt_pat_field_conds(fnames: Val, pats: Val, scrut: String, env: Val, stbl: Val, acc: Val) -> Val {
    if ((!pairp(fnames)) || (!pairp(pats))) {
        reverse(acc)
    } else {
        let c = xar_kt_pat_cond(head(pats), concat(scrut, ".", head(fnames)), env, stbl);
        xar_kt_pat_field_conds(tail(fnames), tail(pats), scrut, env, stbl, (if (c == "true") { acc } else { cons(c, acc) }))
    }
}

/// Compile any Alien `match` pattern (including nested sub-patterns) to a Kotlin boolean predicate over `scrut`.
// local
fn xar_kt_pat_cond(pat: Val, scrut: String, env: Val, stbl: Val) -> String {
    let kw = xar_env_kw(env);
    if pat.is_none() {
        concat(scrut, " == null")
    } else if al_eq(pat, true) {
        concat(scrut, " == true")
    } else if (numberp(pat) || f64p(pat) || stringp(pat)) {
        concat(scrut, " == ", xar_kt_render_expr(pat, env, stbl))
    } else if symbolp(pat) {
        let nm = pat.to_string();
        let vinfo = xar_sw_prescan_lookup("__kt_adts", nm, env, stbl);
        if (!vinfo.is_none()) {
            concat(scrut, " is ", xar_kt_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, kw), ".", al_at(vinfo, 2))
        } else if (nm == "nil") {
            concat(scrut, " == null")
        } else if (nm == "t") {
            concat(scrut, " == true")
        } else {
            "true"
        }
    } else if (!pairp(pat)) {
        "true"
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("quote"))) {
        concat(scrut, " == ", xar_kt_render_quote(head(tail(pat))))
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("or"))) {
        concat("(", string_join(
            xar_map_list(
                xar_proper_prefix(tail(pat)),
                (|p| {
                    xar_kt_pat_cond(p, scrut, env, stbl)
                })
            ),
            " || "
        ), ")")
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("cons")) && (xar_proper_list_len(tail(pat)) == 2)) {
        xar_kt_join_conds(vec![
            concat(scrut, " is Pair<*, *>"),
            xar_kt_pat_cond(head(tail(pat)), concat(scrut, ".first"), env, stbl),
            xar_kt_pat_cond(head(tail(tail(pat))), concat(scrut, ".second"), env, stbl)
        ])
    } else if (symbolp(head(pat)) && (al_eq(head(pat), sym("list")) || al_eq(head(pat), sym("vec")))) {
        xar_kt_join_conds(cons(
            concat(scrut, " is List<*> && ", scrut, ".size == ", xar_proper_list_len(tail(pat)).to_string()),
            xar_kt_pat_idx_conds(tail(pat), 0, scrut, env, stbl, None)
        ))
    } else if symbolp(head(pat)) {
        let vinfo = xar_sw_prescan_lookup("__kt_adts", head(pat).to_string(), env, stbl);
        if (!vinfo.is_none()) {
            xar_kt_join_conds(cons(
                concat(scrut, " is ", xar_kt_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, kw), ".", al_at(vinfo, 2)),
                xar_kt_pat_field_conds(al_at(vinfo, 5), tail(pat), scrut, env, stbl, None)
            ))
        } else if al_truthy(&(xar_stbl_has_in_p(head(pat).to_string(), env, stbl))) {
            let fnms = xar_kt_collect_field_names(xar_stbl_get_fields_in(head(pat).to_string(), env, stbl), kw, None);
            xar_kt_join_conds(cons(
                concat(scrut, " is ", xar_kt_lookup_pascal(head(pat).to_string(), env, stbl, kw)),
                xar_kt_pat_field_conds(fnms, tail(pat), scrut, env, stbl, None)
            ))
        } else {
            "true"
        }
    } else {
        "true"
    }
}

/// Emit Kotlin subjectless `when { ... }` branches for guarded or complex `(match ...)` clauses.
// local
fn xar_kt_render_match_when_clauses(scrut: String, clauses: Val, mode: String, lvl: i64, env: Val, stbl: Val, is_adt: bool, has_def: bool, acc: Val) -> String {
    if (!pairp(clauses)) {
        let pad = xar_kt_indent(lvl);
        let acc2 = if (al_truthy(&(has_def)) || (mode == "void")) {
            acc
        } else {
            cons(concat(pad, "else -> {\n", xar_kt_emit_pass(mode, al_wrap((lvl + 1))), pad, "}\n"), acc)
        };
        bytes_concat(reverse(acc2))
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_kt_render_match_when_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, has_def, acc)
        } else {
            let (pat, has_g, guard, raw_body) = xar_split_match_clause(cl);
            let body = (if raw_body.is_none() { vec![None] } else { raw_body });
            let pad = xar_kt_indent(lvl);
            let is_wild = if al_eq(pat, sym("_")) {
                true
            } else {
                (if al_truthy(&(is_adt)) { al_eq(pat, true) } else { None })
            };
            let cbase = (if al_truthy(&(is_wild)) { "true" } else { xar_kt_pat_cond(pat, scrut, env, stbl) });
            let bnds = if al_truthy(&(is_wild)) {
                None
            } else {
                reverse(xar_kt_pat_binds(pat, scrut, env, stbl, None))
            };
            let is_else = ((!al_truthy(&(has_g))) && (cbase == "true"));
            let genv = (if al_truthy(&(has_g)) { xar_sw_guard_env(bnds, env) } else { env });
            let gstr = (if al_truthy(&(has_g)) { xar_kt_render_cond(guard, genv, stbl) } else { None });
            let lhs = (if al_truthy(&(is_else)) { "else" } else { (if (!al_truthy(&(has_g))) { cbase } else { (if (cbase == "true") { gstr } else { concat(cbase, " && ", gstr) }) }) });
            let (env2, bs) = xar_kt_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None);
            let bstr = xar_kt_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl, None);
            xar_kt_render_match_when_clauses(scrut, (if al_truthy(&(is_else)) { None } else { rem }), mode, lvl, env, stbl, is_adt, (if al_truthy(&(has_def)) { has_def } else { is_else }), cons(concat(pad, lhs, " -> {\n", bs, bstr, pad, "}\n"), acc))
        }
    }
}

/// Check whether any pattern in `pats` binds a variable in Kotlin matching.
// local
fn xar_kt_pats_any_bind_p(pats: Val, env: Val, stbl: Val) -> bool {
    if (!pairp(pats)) {
        None
    } else if al_truthy(&(xar_kt_pat_has_bind_p(head(pats), env, stbl))) {
        true
    } else {
        xar_kt_pats_any_bind_p(tail(pats), env, stbl)
    }
}

/// Return true when a Kotlin match pattern binds at least one variable (excluding wildcards, literals, and ADT constructors).
// local
fn xar_kt_pat_has_bind_p(pat: Val, env: Val, stbl: Val) -> bool {
    if symbolp(pat) {
        let nm = pat.to_string();
        (
            (!(nm == "_")) &&
            (
                (!(nm == "nil")) &&
                ((!(nm == "t")) && (xar_sw_prescan_lookup("__kt_adts", nm, env, stbl)).is_none())
            )
        )
    } else if (!pairp(pat)) {
        None
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("quote"))) {
        None
    } else {
        xar_kt_pats_any_bind_p(tail(pat), env, stbl)
    }
}

/// Prepend reversed elements of `xs` onto `acc` for tail-safe list concatenation.
// local
fn xar_kt_rev_prepend(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xar_kt_rev_prepend(tail(xs), cons(head(xs), acc))
    }
}

/// Flatten expanded alternatives of a binding `(or ...)` pattern for Kotlin matching.
// local
fn xar_kt_expand_or_alts(alts: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(alts)) {
        reverse(acc)
    } else {
        xar_kt_expand_or_alts(tail(alts), env, stbl, xar_kt_rev_prepend(xar_kt_expand_binding_or_pat(head(alts), env, stbl), acc))
    }
}

/// Form `(cons h tc)` combinations across `tail-combos` for one head pattern `h`.
// local
fn xar_kt_pat_prod_one(h: Val, tail_combos: Val, acc: Val) -> Val {
    if tail_combos.is_none() {
        acc
    } else {
        xar_kt_pat_prod_one(h, tail(tail_combos), cons(cons(h, head(tail_combos)), acc))
    }
}

/// Compute the Cartesian product of head pattern choices and tail argument combinations.
// local
fn xar_kt_pat_product(heads: Val, tail_combos: Val, acc: Val) -> Val {
    if heads.is_none() {
        reverse(acc)
    } else {
        xar_kt_pat_product(tail(heads), tail_combos, xar_kt_pat_prod_one(head(heads), tail_combos, acc))
    }
}

/// Expand each sub-pattern of a compound pattern into argument-list combinations.
// local
fn xar_kt_expand_pat_args(args: Val, env: Val, stbl: Val) -> Val {
    if (!pairp(args)) {
        vec![None]
    } else {
        let hs = xar_kt_expand_binding_or_pat(head(args), env, stbl);
        let tcs = xar_kt_expand_pat_args(tail(args), env, stbl);
        if (pairp(hs) && tail(hs).is_none() && pairp(tcs) && tail(tcs).is_none()) {
            vec![cons(head(hs), head(tcs))]
        } else {
            xar_kt_pat_product(hs, tcs, None)
        }
    }
}

/// Expand binding `(or ...)` patterns into per-alternative patterns while keeping non-binding `or` compact.
// local
fn xar_kt_expand_binding_or_pat(pat: Val, env: Val, stbl: Val) -> Val {
    if ((!pairp(pat)) || (!symbolp(head(pat))) || al_eq(head(pat), sym("quote"))) {
        vec![pat]
    } else if al_eq(head(pat), sym("or")) {
        if al_truthy(&(xar_kt_pats_any_bind_p(tail(pat), env, stbl))) {
            xar_kt_expand_or_alts(tail(pat), env, stbl, None)
        } else {
            vec![pat]
        }
    } else if (!(al_truthy(&(xar_kt_pats_any_bind_p(tail(pat), env, stbl))))) {
        vec![pat]
    } else {
        let combos = xar_kt_expand_pat_args(tail(pat), env, stbl);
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
fn xar_kt_prepend_expanded(pats: Val, tail_2: Val, acc: Val) -> Val {
    if pats.is_none() {
        acc
    } else {
        xar_kt_prepend_expanded(tail(pats), tail_2, cons(cons(head(pats), tail_2), acc))
    }
}

/// Expand Kotlin match clauses containing binding `(or ...)` patterns into separate per-alternative clauses.
// local
fn xar_kt_expand_match_clauses(clauses: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(clauses)) {
        reverse(acc)
    } else {
        let cl = head(clauses);
        if (!pairp(cl)) {
            xar_kt_expand_match_clauses(tail(clauses), env, stbl, cons(cl, acc))
        } else {
            let pats = xar_kt_expand_binding_or_pat(head(cl), env, stbl);
            xar_kt_expand_match_clauses(tail(clauses), env, stbl, xar_kt_prepend_expanded(pats, tail(cl), acc))
        }
    }
}

/// Render `(match scrut ...)` as Kotlin `when (scrut)` when unguarded/distinct or `when { ... }` otherwise.
// local
fn xar_kt_render_match_stmt(scrut: Val, raw_clauses: Val, mode: String, lvl: i64, env: Val, stbl: Val) -> String {
    let clauses = xar_kt_expand_match_clauses(raw_clauses, env, stbl, None);
    let pad = xar_kt_indent(lvl);
    let sstr = xar_indent_cont(xar_kt_render_expr(scrut, env, stbl), pad);
    let is_adt = xar_match_adt_in_p(clauses, env, stbl);
    let is_simple_var = symbolp(scrut);
    let use_subj = xar_kt_when_subj_ok_p(clauses, env, stbl, HashMap::new());
    let is_exh = (if al_truthy(&(is_adt)) { xar_kt_adt_exhaustive_p(clauses, env, stbl) } else { None });
    if al_truthy(&(is_simple_var)) {
        if al_truthy(&(use_subj)) {
            concat(pad, "when (", sstr, ") {\n", xar_kt_render_match_subj_clauses(sstr, clauses, mode, al_wrap((lvl + 1)), env, stbl, is_adt, is_exh, None, None), pad, "}\n")
        } else {
            concat(pad, "when {\n", xar_kt_render_match_when_clauses(sstr, clauses, mode, al_wrap((lvl + 1)), env, stbl, is_adt, None, None), pad, "}\n")
        }
    } else {
        let (mv, env2) = xar_kt_env_alloc(sym("__match"), env);
        if al_truthy(&(use_subj)) {
            concat(pad, "val ", mv, " = ", sstr, "\n", pad, "when (", mv, ") {\n", xar_kt_render_match_subj_clauses(mv, clauses, mode, al_wrap((lvl + 1)), env2, stbl, is_adt, is_exh, None, None), pad, "}\n")
        } else {
            concat(pad, "val ", mv, " = ", sstr, "\n", pad, "when {\n", xar_kt_render_match_when_clauses(mv, clauses, mode, al_wrap((lvl + 1)), env2, stbl, is_adt, None, None), pad, "}\n")
        }
    }
}

/// Render `(recv-match ...)` in Kotlin via `alRecv()` / `alRecvTimeout(...)` followed by pattern matching.
// local
fn xar_kt_render_recv_match_stmt(clauses: Val, mode: String, lvl: i64, env: Val, stbl: Val) -> String {
    let (pcls, has_after, to_e, abody) = xar_split_recv_clauses(clauses, None);
    let pad = xar_kt_indent(lvl);
    if (!al_truthy(&(has_after))) {
        let (mv, env2) = xar_kt_env_alloc(sym("__msg"), env);
        concat(pad, "val ", mv, " = alRecv() // recv-match\n", if pcls.is_none() {
            xar_kt_emit_pass(mode, lvl)
        } else {
            xar_kt_render_match_stmt(string_to_symbol(mv), pcls, mode, lvl, env2, stbl)
        })
    } else {
        let (mv, env2) = xar_kt_env_alloc(sym("__msg"), env);
        let tstr = xar_kt_render_expr(to_e, env, stbl);
        let astr = xar_kt_render_stmts(abody, mode, al_wrap((lvl + 1)), env2, stbl, None);
        let mstr = if pcls.is_none() {
            xar_kt_emit_pass(mode, al_wrap((lvl + 1)))
        } else {
            xar_kt_render_match_stmt(string_to_symbol(mv), pcls, mode, al_wrap((lvl + 1)), env2, stbl)
        };
        concat(pad, "val ", mv, " = alRecvTimeout(", tstr, ") // recv-match\n", pad, "if (", mv, " == null) {\n", astr, pad, "} else {\n", mstr, pad, "}\n")
    }
}

/// Render a single tail, expression, or void Kotlin statement form.
// local
fn xar_kt_render_one_stmt(cur: Val, mode: String, lvl: i64, env: Val, stbl: Val, acc: Val) -> String {
    if (!(pairp(cur) && symbolp(head(cur)))) {
        bytes_concat(reverse(cons(xar_kt_emit_ret_str(xar_kt_render_expr(cur, env, stbl), mode, lvl), acc)))
    } else {
        let hn = head(cur).to_string();
        let args = tail(cur);
        if (hn == "progn") {
            if args.is_none() {
                bytes_concat(reverse(cons(xar_kt_emit_pass(mode, lvl), acc)))
            } else {
                xar_kt_render_stmts(args, mode, lvl, env, stbl, acc)
            }
        } else if (hn == "with-arena") {
            let pad = xar_kt_indent(lvl);
            bytes_concat(
                reverse(
                    cons(
                        concat(pad, "// with-arena\n", xar_kt_render_stmts((if args.is_none() { vec![None] } else { args }), mode, lvl, env, stbl, None)),
                        acc
                    )
                )
            )
        } else if al_truthy(&(xar_str_eq2(hn, "let", "par-let"))) {
            if (!pairp(args)) {
                bytes_concat(reverse(cons(xar_kt_emit_pass(mode, lvl), acc)))
            } else {
                let bnds = head(args);
                let body = (if tail(args).is_none() { vec![None] } else { tail(args) });
                if (!al_truthy(&(xar_proper_list_p(bnds)))) {
                    xar_kt_render_stmts(body, mode, lvl, env, stbl, acc)
                } else {
                    let (pbnds, env2, stbl2) = xar_kt_let_prep_loop(bnds, body, env, env, stbl, None);
                    let cmt = (if (hn == "par-let") { concat(xar_kt_indent(lvl), "// par-let\n") } else { "" });
                    let bstr = concat(cmt, xar_kt_emit_let_bnds(pbnds, lvl, None));
                    xar_kt_render_stmts(body, mode, lvl, env2, stbl2, cons(bstr, acc))
                }
            }
        } else if (hn == "let*") {
            if (!pairp(args)) {
                bytes_concat(reverse(cons(xar_kt_emit_pass(mode, lvl), acc)))
            } else {
                let bnds = head(args);
                let body = (if tail(args).is_none() { vec![None] } else { tail(args) });
                if (!al_truthy(&(xar_proper_list_p(bnds)))) {
                    xar_kt_render_stmts(body, mode, lvl, env, stbl, acc)
                } else {
                    let (env2, stbl2, bstr) = xar_kt_letstar_emit_loop(bnds, body, lvl, env, stbl, None);
                    xar_kt_render_stmts(body, mode, lvl, env2, stbl2, cons(bstr, acc))
                }
            }
        } else if al_truthy(&(xar_str_eq2(hn, "mv-let", "bind"))) {
            if (!(pairp(args) && pairp(tail(args)))) {
                bytes_concat(reverse(cons(xar_kt_emit_pass(mode, lvl), acc)))
            } else {
                let body = (if tail(tail(args)).is_none() { vec![None] } else { tail(tail(args)) });
                let (env2, bstr) = xar_kt_emit_mvlet(head(args), head(tail(args)), body, lvl, env, stbl);
                xar_kt_render_stmts(body, mode, lvl, env2, stbl, cons(bstr, acc))
            }
        } else if ((hn == "if") && (xar_proper_list_len(args) >= 2)) {
            let els = (if pairp(tail(tail(args))) { head(tail(tail(args))) } else { None });
            bytes_concat(
                reverse(
                    cons(
                        xar_kt_render_if_chain(head(args), head(tail(args)), els, mode, lvl, env, stbl, true, None),
                        acc
                    )
                )
            )
        } else if (hn == "cond") {
            bytes_concat(reverse(cons(xar_kt_render_cond_stmt(args, mode, lvl, env, stbl), acc)))
        } else if (hn == "->>") {
            xar_kt_render_stmts(vec![xar_desugar_thread(args, env)], mode, lvl, env, stbl, acc)
        } else if (hn == "case") {
            if (!pairp(args)) {
                bytes_concat(reverse(cons(xar_kt_emit_pass(mode, lvl), acc)))
            } else {
                bytes_concat(reverse(cons(xar_kt_render_case_stmt(head(args), tail(args), mode, lvl, env, stbl), acc)))
            }
        } else if (hn == "match") {
            if (!pairp(args)) {
                bytes_concat(reverse(cons(xar_kt_emit_pass(mode, lvl), acc)))
            } else {
                bytes_concat(reverse(cons(xar_kt_render_match_stmt(head(args), tail(args), mode, lvl, env, stbl), acc)))
            }
        } else if (hn == "recv-match") {
            bytes_concat(reverse(cons(xar_kt_render_recv_match_stmt(args, mode, lvl, env, stbl), acc)))
        } else if (hn == "error") {
            let vals = xar_kt_render_expr_list(args, env, stbl, None);
            bytes_concat(reverse(cons(concat(xar_kt_indent(lvl), "error(", al_list_head_or(vals, "\"error\""), ")\n"), acc)))
        } else if (hn == "setq") {
            if (!((xar_proper_list_len(args) == 2) && symbolp(head(args)))) {
                bytes_concat(reverse(cons(xar_kt_emit_pass(mode, lvl), acc)))
            } else {
                let pad = xar_kt_indent(lvl);
                let vnm = xar_kt_env_lookup(head(args).to_string(), env, stbl);
                let val = xar_indent_cont(xar_kt_render_expr(head(tail(args)), env, stbl), pad);
                let tail_2 = (if (mode == "void") { "" } else { xar_kt_emit_ret_str(vnm, mode, lvl) });
                bytes_concat(reverse(cons(concat(pad, vnm, " = ", val, "\n", tail_2), acc)))
            }
        } else if (hn == "while") {
            if (!pairp(args)) {
                bytes_concat(reverse(cons(xar_kt_emit_pass(mode, lvl), acc)))
            } else {
                let pad = xar_kt_indent(lvl);
                let cstr = xar_indent_cont(xar_kt_render_cond(head(args), env, stbl), pad);
                let bstr = xar_kt_render_stmts(tail(args), "void", al_wrap((lvl + 1)), env, stbl, None);
                let tail_2 = (if (mode == "void") { "" } else { xar_kt_emit_ret_str("null", mode, lvl) });
                bytes_concat(reverse(cons(concat(pad, "while (", cstr, ") {\n", bstr, pad, "}\n", tail_2), acc)))
            }
        } else {
            let es0 = xar_kt_render_expr(cur, env, stbl);
            let es = if (((mode == "ret-typed") || (mode == "expr-typed")) &&
                    (!stbl.is_none()) &&
                    al_truthy(&(stbl.get("__kt_ret_long"))) &&
                    al_truthy(&(xar_t15_kt_len_call_p(cur)))) {
                concat(es0, ".toLong()")
            } else {
                es0
            };
            bytes_concat(reverse(cons(xar_kt_emit_ret_str(es, mode, lvl), acc)))
        }
    }
}

/// Render a sequence of Alien body forms into Kotlin statements in return, expression, or void mode.
pub fn xar_kt_render_stmts(stmts: Val, mode: String, lvl: i64, env: Val, stbl: Val, acc: Val) -> String {
    if (!pairp(stmts)) {
        bytes_concat(reverse(cons(xar_kt_emit_pass(mode, lvl), acc)))
    } else {
        let cur = head(stmts);
        let rem = tail(stmts);
        if pairp(rem) {
            let s1 = xar_kt_render_one_stmt(cur, "void", lvl, env, stbl, None);
            xar_kt_render_stmts(rem, mode, lvl, env, stbl, cons(s1, acc))
        } else {
            xar_kt_render_one_stmt(cur, mode, lvl, env, stbl, acc)
        }
    }
}

/// Allocate a Kotlin function parameter name, renaming bare `_` to a valid identifier (`_unused`) since Kotlin forbids `fun f(_: T)`.
// local
fn xar_kt_alloc_fn_param(sym_2: Val, env: Val) -> Val {
    if (symbolp(sym_2) && (!(sym_2.to_string() == "_"))) {
        xar_kt_env_alloc(sym_2, env)
    } else {
        xar_kt_env_alloc(sym("_unused"), env)
    }
}

/// Bind function/lambda parameters into Kotlin scope, collecting names, types, `&rest` flag, refinements, and `!unique`.
// local
fn xar_kt_bind_params_loop(ps: Val, is_macro: Val, env: Val, stbl: Val, acc_n: Val, acc_t: Val, acc_p: Val, acc_u: Val) -> Val {
    let kw = xar_env_kw(env);
    if ps.is_none() {
        (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)
    } else if (pairp(ps) && symbolp(head(ps)) && (string_downcase(head(ps).to_string()) == "&rest")) {
        if pairp(tail(ps)) {
            let (sym_2, has_ty, ty, has_pred, pred) = xar_split_typed_param(head(tail(ps)));
            let (nm, env2) = xar_kt_alloc_fn_param(sym_2, env);
            let tys = if al_truthy(&(has_ty)) {
                xar_kt_render_type(xar_rest_elem_ty(ty, env, stbl), kw, env, stbl)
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
        let (nm, env2) = xar_kt_alloc_fn_param(sym_2, env);
        let tys = if al_truthy(&(has_ty)) {
            xar_kt_render_type(xar_t21_bor_erase(ty), kw, env, stbl)
        } else {
            "Any?"
        };
        let np = (if al_truthy(&(has_pred)) { cons(pred, acc_p) } else { acc_p });
        let nu = if (al_truthy(&(has_ty)) && al_truthy(&(xar_ty_is_unique_p(ty)))) {
            cons(concat(nm, ": ", ty.to_string()), acc_u)
        } else {
            acc_u
        };
        xar_kt_bind_params_loop(tail(ps), is_macro, env2, stbl, cons(nm, acc_n), cons(tys, acc_t), np, nu)
    } else if symbolp(ps) {
        let (nm, env2) = xar_kt_alloc_fn_param(ps, env);
        (reverse(cons(nm, acc_n)), reverse(cons("Any?", acc_t)), is_macro, reverse(acc_p), reverse(acc_u), env2)
    } else {
        (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)
    }
}

/// Bind a parameter list in a fresh local used-set and merge bound names into the outer scope.
pub fn xar_kt_bind_params(params: Val, is_macro: Val, env0: Val, stbl: Val) -> Val {
    let top_used = xar_env_used(env0);
    let param_env0 = xar_env_with_used(env0, HashMap::new());
    let (pnames, ptypes, has_rest, preqs, uniq_ps, env1_raw) = xar_kt_bind_params_loop(params, is_macro, param_env0, stbl, None, None, None, None);
    let env1 = xar_env_with_used(env1_raw, xar_merge_used_loop(map_keys(xar_env_used(env1_raw)), top_used));
    (pnames, ptypes, has_rest, preqs, uniq_ps, env1)
}

/// Format Kotlin function parameter declarations (`a: Long`, or `vararg rest: T` for `&rest`).
// local
fn xar_kt_fmt_fn_params(pnames: Val, ptypes: Val, has_rest: Val, acc: Val) -> String {
    if pnames.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        let nm = head(pnames);
        let ty = head(ptypes);
        let is_last = tail(pnames).is_none();
        let entry = if (al_truthy(&(has_rest)) && al_truthy(&(is_last))) {
            concat("vararg ", nm, ": ", ty)
        } else {
            concat(nm, ": ", ty)
        };
        xar_kt_fmt_fn_params(tail(pnames), tail(ptypes), has_rest, cons(entry, acc))
    }
}

/// Emit Kotlin `require(...)` or `check(...)` contract assertions at indentation `lvl`.
// local
fn xar_kt_render_contracts(exprs: Val, fn_nm: String, kind: String, lvl: i64, env: Val, stbl: Val, acc: Val) -> String {
    if exprs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let es = xar_kt_render_cond(head(exprs), env, stbl);
        let line = concat(xar_kt_indent(lvl), fn_nm, "(", es, ") { \"", kind, " contract failed\" }\n");
        xar_kt_render_contracts(tail(exprs), fn_nm, kind, lvl, env, stbl, cons(line, acc))
    }
}

/// Emit Kotlin `// decreases: ...` contract notes at indentation `lvl`.
// local
fn xar_kt_render_contract_cmts(exprs: Val, kind: String, lvl: i64, env: Val, stbl: Val, acc: Val) -> String {
    if exprs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let es = xar_sanitize_comment(xar_kt_render_expr(head(exprs), env, stbl), None);
        let line = concat(xar_kt_indent(lvl), "// ", kind, ": ", es, "\n");
        xar_kt_render_contract_cmts(tail(exprs), kind, lvl, env, stbl, cons(line, acc))
    }
}

/// Render a Kotlin function body, wrapping in a `val result = ...` check block when `ensures` contracts exist.
// local
fn xar_kt_render_fn_body(body: Val, ret_mode: String, ret_ann: String, lvl: i64, ens: Val, env1: Val, stbl: Val) -> String {
    if ens.is_none() {
        xar_kt_render_stmts(body, ret_mode, lvl, env1, stbl, None)
    } else {
        let (res_nm, env_ens) = xar_kt_env_alloc(sym("result"), env1);
        let pad = xar_kt_indent(lvl);
        let res_bind = if (tail(body).is_none() && (!al_truthy(&(xar_go_compound_form_p(head(body)))))) {
            concat(pad, "val ", res_nm, " = ", xar_kt_render_expr(head(body), env1, stbl), "\n")
        } else {
            concat(pad, "val ", res_nm, ": ", ret_ann, " = run {\n", xar_kt_render_stmts(body, (if (ret_mode == "ret-typed") { "expr-typed" } else { "expr" }), al_wrap((lvl + 1)), env1, stbl, None), pad, "}\n")
        };
        concat(res_bind, xar_kt_render_contracts(ens, "check", "ensures", lvl, env_ens, stbl, None), pad, "return ", res_nm, "\n")
    }
}

/// Record `Boolean` and `String`-typed Kotlin parameters in `stbl` so conditions and `len` lower natively.
pub fn xar_kt_record_param_types(pnames: Val, ptypes: Val, stbl: Val) -> Val {
    if (pnames.is_none() || ptypes.is_none()) {
        stbl
    } else {
        let nm = head(pnames);
        let ty = head(ptypes);
        let s1 = (if (ty == "Boolean") { xar_kt_put_in(stbl, "__kt_lbools", nm, true) } else { stbl });
        let s2 = if al_truthy(&(xar_kt_is_string_ty_p(ty))) {
            xar_kt_put_in(s1, "__kt_lstrs", nm, true)
        } else {
            s1
        };
        xar_kt_record_param_types(tail(pnames), tail(ptypes), s2)
    }
}

/// Render a `def`/`def-`/`defun`/`defmacro` form as an idiomatic Kotlin `fun` or `private fun`.
// local
fn xar_kt_render_defun_env(form: Val, kind_tag: String, lvl: i64, env0: Val, stbl: Val) -> String {
    let (_fn_sym, fn_raw, tparams0) = xar_split_fn_hdr(head(tail(form)));
    let (tparams_all, evars) = xar_partition_tparams(tparams0);
    let lenvs = xar_t12_len_tparams(form, tparams_all);
    let tparams = xar_t12_strip_len_tps(tparams_all, lenvs, None);
    let params = head(tail(tail(form)));
    let rest = tail(tail(tail(form)));
    let kw = xar_env_kw(env0);
    let pad = xar_kt_indent(lvl);
    let fn_name = xar_kt_sanitize_ident(fn_raw, kw);
    let mod_ctx = xar_env_to_mod_ctx(env0);
    let (tvars, tpset0) = xar_disambig_tparams(tparams, kw, true);
    let tpset_own = xar_t12_tpset_with_lens(tpset0, lenvs);
    let tpset = xar_t15_sk_merge_tpset((if stbl.is_none() { None } else { stbl.get("__cur_tpset") }), tpset_own);
    let evset = (if evars.is_none() { None } else { xar_tparam_strs_to_set(evars, HashMap::new()) });
    let stbl_tp = xar_stbl_with_evset(xar_stbl_with_tpset(stbl, tpset), evset);
    let vis = (if (kind_tag == "local") { "private " } else { (if (kind_tag == "override") { "override " } else { "" }) });
    if (!(params.is_none() || pairp(params) || symbolp(params))) {
        concat(pad, vis, "val ", fn_name, " = ", xar_kt_render_expr(params, env0, stbl), "\n\n")
    } else {
        let (tvars_all, wparams, stbl_w) = xar_t15_kt_prep_where(xar_t15_where(head(tail(form))), tvars, params, tpset, env0, stbl_tp);
        let (has_ret, raw_ret, has_cap, cap_spec, reqs0, ens0, decs, body) = xar_split_defun_parts_ev(rest, evset);
        let (ret_ty_expr, has_rpred, rpred) = if al_truthy(&(has_ret)) {
    xar_split_ret_refinement_tp(raw_ret, stbl_w, tpset, mod_ctx)
} else {
    (None, None, None)
};
        let (pnames, ptypes, has_rest, param_reqs, uniq_ps, env1) = xar_kt_bind_params(params, (kind_tag == "macro"), env0, stbl_w);
        let tdecl = (if tvars_all.is_none() { "" } else { concat("<", string_join(tvars_all, ", "), "> ") });
        let stbl_m = map_put(map_put(map_put(stbl_w, "__kt_lbools", HashMap::new()), "__kt_lstrs", HashMap::new()), "__kt_muts", xar_sk_collect_muts(body, HashMap::new()));
        let stbl_fn0 = xar_stbl_with_param_tys(xar_kt_record_param_types(pnames, ptypes, stbl_m), params);
        let reqs = xar_append_fast(param_reqs, reqs0);
        let ens = (if al_truthy(&(has_rpred)) { cons(rpred, ens0) } else { ens0 });
        let ret_ann = if al_truthy(&(has_ret)) {
            xar_kt_render_type_tp(ret_ty_expr, kw, env1, stbl_fn0, tpset)
        } else {
            "Any?"
        };
        let stbl_fn = (if (ret_ann == "Long") { map_put(stbl_fn0, "__kt_ret_long", true) } else { stbl_fn0 });
        let ret_mode = (if (ret_ann == "Any?") { "ret" } else { "ret-typed" });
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
        let pstr = xar_t15_sk_join_params(wparams, xar_kt_fmt_fn_params(pnames, ptypes, has_rest, None));
        let blvl = al_wrap((lvl + 1));
        concat(m_cmt, c_cmt, u_cmt, pad, vis, "fun ", tdecl, fn_name, "(", pstr, "): ", ret_ann, " {\n", xar_kt_render_contract_cmts(decs, "decreases", blvl, env1, stbl_fn, None), xar_kt_render_contracts(reqs, "require", "requires", blvl, env1, stbl_fn, None), xar_kt_render_fn_body(body, ret_mode, ret_ann, blvl, ens, env1, stbl_fn), pad, "}\n\n")
    }
}

/// Format Kotlin `data class` constructor properties (`val field: Type`).
// local
fn xar_kt_struct_prop_list(fields: Val, env: Val, stbl: Val, kw: Val, tpset: Val, idx: i64, acc: Val) -> Val {
    if (!pairp(fields)) {
        reverse(acc)
    } else {
        let (fsym, has_ty, ty) = xar_split_typed_item(head(fields));
        let fnm = if symbolp(fsym) {
            xar_kt_field_ident(fsym.to_string(), kw)
        } else {
            concat("v", idx.to_string())
        };
        let fty = (if al_truthy(&(has_ty)) { xar_kt_render_type_tp(ty, kw, env, stbl, tpset) } else { "Any?" });
        xar_kt_struct_prop_list(tail(fields), env, stbl, kw, tpset, al_wrap((idx + 1)), cons(concat("val ", fnm, ": ", fty), acc))
    }
}

/// Render `(struct ...)` / `(defstruct ...)` as a Kotlin `data class` (or `class` when empty).
// local
fn xar_kt_render_struct_env(form: Val, lvl: i64, env: Val, stbl: Val) -> String {
    let (_ssym, sname_raw, tparams) = xar_split_type_hdr(head(tail(form)));
    let kw = xar_env_kw(env);
    let pad = xar_kt_indent(lvl);
    let cname = xar_kt_lookup_pascal(sname_raw, env, stbl, kw);
    let (tvars, tpset) = xar_disambig_tparams(tparams, kw, true);
    let tdecl = (if tvars.is_none() { "" } else { concat("<", string_join(tvars, ", "), ">") });
    let stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
    let fields = xar_struct_fields_ctx(
        form,
        stbl_tp,
        (if tpset.is_none() { HashMap::new() } else { tpset }),
        xar_env_to_mod_ctx(env)
    );
    let props = xar_kt_struct_prop_list(fields, env, stbl_tp, kw, tpset, 0, None);
    if props.is_none() {
        concat(pad, "class ", cname, tdecl, "\n\n")
    } else if ((xar_proper_list_len(props) <= 2) && ((string_join(props, ", ")).len() <= 72)) {
        concat(pad, "data class ", cname, tdecl, "(", string_join(props, ", "), ")\n\n")
    } else {
        let pad1 = xar_kt_indent(al_wrap((lvl + 1)));
        concat(pad, "data class ", cname, tdecl, "(\n", pad1, string_join(props, concat(",\n", pad1)), "\n", pad, ")\n\n")
    }
}

/// Check whether a type expression places any declared type variable in a contravariant `(fn (args...) ...)` parameter position.
// local
fn xar_kt_contra_ty_p(ty: Val, tpset: Val) -> bool {
    if (!pairp(ty)) {
        None
    } else if (symbolp(head(ty)) &&
        al_truthy(&(xar_str_eq2(string_downcase(head(ty).to_string()), "fn", "function"))) &&
        pairp(tail(ty))) {
        al_or(
            xar_kt_mentions_any_tp_p(head(tail(ty)), tpset),
            || (if pairp(tail(tail(ty))) { xar_kt_contra_ty_p(head(tail(tail(ty))), tpset) } else { None })
        )
    } else {
        al_or(xar_kt_contra_ty_p(head(ty), tpset), || xar_kt_contra_ty_p(tail(ty), tpset))
    }
}

/// Check whether a type expression mentions any type parameter key in `tpset`.
// local
fn xar_kt_mentions_any_tp_p(ty: Val, tpset: Val) -> bool {
    if tpset.is_none() {
        None
    } else if symbolp(ty) {
        tpset.contains_key(string_downcase(ty.to_string()))
    } else if pairp(ty) {
        al_or(xar_kt_mentions_any_tp_p(head(ty), tpset), || xar_kt_mentions_any_tp_p(tail(ty), tpset))
    } else {
        None
    }
}

/// Build `<out A, out B>` or `<A, B>` type parameter header for a Kotlin `sealed interface`.
// local
fn xar_kt_fmt_sealed_tparams(tvars: Val, covar: bool) -> String {
    if tvars.is_none() {
        ""
    } else {
        concat("<", string_join(
            xar_map_list(
                tvars,
                (|v| {
                    if al_truthy(&(covar)) {
                        concat("out ", v)
                    } else {
                        v
                    }
                })
            ),
            ", "
        ), ">")
    }
}

/// Build `<Nothing, ...>` supertype arguments for a covariant Kotlin `data object` ADT variant.
// local
fn xar_kt_nothing_args(tvars: Val) -> String {
    if tvars.is_none() {
        ""
    } else {
        concat("<", string_join(
            xar_map_list(
                tvars,
                (|_v| {
                    "Nothing"
                })
            ),
            ", "
        ), ">")
    }
}

/// Render each variant of a `(data ...)` declaration inside a Kotlin `sealed interface`.
// local
fn xar_kt_render_data_variants(vs: Val, lvl: i64, tname: String, tvars: Val, covar: bool, env: Val, stbl: Val, kw: Val, tpset: Val, acc: Val) -> String {
    if (!pairp(vs)) {
        bytes_concat(reverse(acc))
    } else {
        let v = head(vs);
        let vraw = (if pairp(v) { head(v).to_string() } else { v.to_string() });
        let vcls = xar_kt_pascal_ident(vraw, kw);
        let fields = (if pairp(v) { tail(v) } else { None });
        let pad = xar_kt_indent(lvl);
        let tuse = (if tvars.is_none() { "" } else { concat("<", string_join(tvars, ", "), ">") });
        let tdecl = xar_kt_fmt_sealed_tparams(tvars, covar);
        let line = if fields.is_none() {
            if (tvars.is_none() || al_truthy(&(covar))) {
                concat(pad, "data object ", vcls, " : ", tname, xar_kt_nothing_args(tvars), "\n")
            } else {
                concat(pad, "class ", vcls, tdecl, " : ", tname, tuse, "\n")
            }
        } else {
            {
                let props = xar_kt_struct_prop_list(fields, env, stbl, kw, tpset, 0, None);
                concat(pad, "data class ", vcls, tdecl, "(", string_join(props, ", "), ") : ", tname, tuse, "\n")
            }
        };
        xar_kt_render_data_variants(tail(vs), lvl, tname, tvars, covar, env, stbl, kw, tpset, cons(line, acc))
    }
}

/// Render `(data ...)` as an idiomatic Kotlin `sealed interface` with nested `data class` / `data object` variants.
// local
fn xar_kt_render_data_env(form: Val, lvl: i64, env: Val, stbl: Val) -> String {
    let (_tsym, tname_raw, tparams) = xar_split_type_hdr(head(tail(form)));
    let kw = xar_env_kw(env);
    let pad = xar_kt_indent(lvl);
    let tname = xar_kt_lookup_pascal(tname_raw, env, stbl, kw);
    let vs = tail(tail(form));
    let (tvars, tpset) = xar_disambig_tparams(tparams, kw, true);
    let stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
    let covar = ((!tvars.is_none()) && (!(al_truthy(&(xar_kt_contra_ty_p(vs, tpset))))));
    let tdecl = xar_kt_fmt_sealed_tparams(tvars, covar);
    concat(pad, "sealed interface ", tname, tdecl, " {\n", xar_kt_render_data_variants(vs, al_wrap((lvl + 1)), tname, tvars, covar, env, stbl_tp, kw, tpset, None), pad, "}\n\n")
}

/// Render `(type Alias Target)` as a Kotlin `typealias`.
// local
fn xar_kt_render_type_alias_env(form: Val, lvl: i64, env: Val, stbl: Val) -> String {
    let (_tsym, tname_raw, tparams) = xar_split_type_hdr(head(tail(form)));
    let kw = xar_env_kw(env);
    let pad = xar_kt_indent(lvl);
    let cname = xar_kt_lookup_pascal(tname_raw, env, stbl, kw);
    let (tvars, tpset) = xar_disambig_tparams(tparams, kw, true);
    let tdecl = (if tvars.is_none() { "" } else { concat("<", string_join(tvars, ", "), ">") });
    let stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
    let rhs = xar_kt_render_type_tp(head(tail(tail(form))), kw, env, stbl_tp, tpset);
    concat(pad, "typealias ", cname, tdecl, " = ", rhs, "\n\n")
}

/// Render trait method signatures inside a Kotlin `interface`.
// local
fn xar_kt_trait_methods(ms: Val, lvl: i64, env: Val, stbl: Val, kw: Val, tpset: Val, acc: Val) -> String {
    if ms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let (mraw, params, has_ret, ret) = xar_trait_method_parts(head(ms));
        let (pn, pt, _hr, _pr, _uq, _e2) = xar_kt_bind_params(params, None, env, stbl);
        let rty = (if al_truthy(&(has_ret)) { xar_kt_render_type_tp(ret, kw, env, stbl, tpset) } else { "Any?" });
        xar_kt_trait_methods(tail(ms), lvl, env, stbl, kw, tpset, cons(
            concat(xar_kt_indent(lvl), "fun ", xar_kt_sanitize_ident(mraw, kw), "(", xar_kt_fmt_fn_params(pn, pt, None, None), "): ", rty, "\n"),
            acc
        ))
    }
}

/// Render a `(trait ...)` declaration as a Kotlin `interface` (dispatching Wave-T15 traits to multi-param/assoc interfaces).
// local
fn xar_kt_render_trait_env(f: Val, lvl: i64, env: Val, stbl: Val) -> String {
    if al_truthy(&(xar_t18b_trait_is_dyn_p(f))) {
        xar_t18b_kt_dyn_trait(f, lvl, env, stbl)
    } else if al_truthy(&(xar_t15_trait_p(f))) {
        concat(xar_t18b_trait_eff_comment(f, concat(xar_kt_indent(lvl), "// ")), xar_t15_kt_render_trait(f, lvl, env, stbl))
    } else {
        let (traw, tyvar) = xar_trait_hdr(f);
        let kw = xar_env_kw(env);
        let pad = xar_kt_indent(lvl);
        let tname = xar_kt_lookup_pascal(traw, env, stbl, kw);
        let tv = (if (tyvar == "") { "" } else { xar_kt_pascal_ident(tyvar, kw) });
        let tpset = (if (tyvar == "") { None } else { map_put(HashMap::new(), tyvar, tv) });
        let stbl_tp = xar_stbl_with_tpset(stbl, tpset);
        concat(xar_t18b_trait_eff_comment(f, concat(pad, "// ")), pad, "interface ", tname, (if (tv == "") { "" } else { concat("<", tv, ">") }), " {\n", xar_kt_trait_methods(xar_trait_methods(f), al_wrap((lvl + 1)), env, stbl_tp, kw, tpset, None), pad, "}\n\n")
    }
}

/// Extract bare type-parameter symbols from a parameterized impl's constraint list (`((s Store))` -> `(s)`).
// local
fn xar_kt_impl_tp_syms(cs: Val, acc: Val) -> Val {
    if (!pairp(cs)) {
        reverse(acc)
    } else {
        let c = head(cs);
        let s = (if pairp(c) { head(c) } else { c });
        xar_kt_impl_tp_syms(tail(cs), (if symbolp(s) { cons(s, acc) } else { acc }))
    }
}

/// Attach enclosing impl type-parameter symbols onto an impl member's `def` header when non-empty.
// local
fn xar_kt_impl_add_tparams(d: Val, tps: Val) -> Val {
    if tps.is_none() {
        d
    } else {
        let hdr = head(tail(d));
        if symbolp(hdr) {
            cons(head(d), cons(cons(hdr, tps), tail(tail(d))))
        } else if pairp(hdr) {
            cons(head(d), cons(cons(head(hdr), xar_append_fast(tps, tail(hdr))), tail(tail(d))))
        } else {
            d
        }
    }
}

/// Check whether raw Alien type expression `ty` mentions lowercased trait type variable `tyvar`.
// local
fn xar_kt_mentions_tyvar_p(ty: Val, tyvar: String) -> bool {
    if symbolp(ty) {
        (string_downcase(ty.to_string()) == tyvar)
    } else if pairp(ty) {
        al_or(xar_kt_mentions_tyvar_p(head(ty), tyvar), || xar_kt_mentions_tyvar_p(tail(ty), tyvar))
    } else {
        None
    }
}

/// Return the 0-based index of the first parameter whose raw type equals `tyvar`, or -1 if absent.
// local
fn xar_kt_find_tyvar_param(ps: Val, tyvar: String, idx: i64) -> i64 {
    if (!pairp(ps)) {
        -1
    } else {
        let (_psym, has_ty, ty) = xar_split_typed_item(head(ps));
        if (al_truthy(&(has_ty)) && symbolp(ty) && (string_downcase(ty.to_string()) == tyvar)) {
            idx
        } else {
            xar_kt_find_tyvar_param(tail(ps), tyvar, al_wrap((idx + 1)))
        }
    }
}

/// Count top-level commas at nesting depth 1 inside `<...>` of a Kotlin type string, or -1 if unbalanced.
// local
fn xar_kt_count_targs_loop(s: String, i: i64, end: i64, depth: i64, commas: i64) -> i64 {
    if (i >= end) {
        if (depth == 1) {
            commas
        } else {
            -1
        }
    } else {
        let c = al_at(s, i);
        if (c == 60) {
            xar_kt_count_targs_loop(s, al_wrap((i + 1)), end, al_wrap((depth + 1)), commas)
        } else if (c == 62) {
            if (depth <= 1) {
                -1
            } else {
                xar_kt_count_targs_loop(s, al_wrap((i + 1)), end, al_wrap((depth - 1)), commas)
            }
        } else if ((c == 44) && (depth == 1)) {
            xar_kt_count_targs_loop(s, al_wrap((i + 1)), end, depth, al_wrap((commas + 1)))
        } else {
            xar_kt_count_targs_loop(s, al_wrap((i + 1)), end, depth, commas)
        }
    }
}

/// Build `n` star-projection tokens joined by `", "` (`1` -> `"*"`, `2` -> `"*, *"`).
// local
fn xar_kt_stars(n: i64, acc: Val) -> String {
    if (n <= 0) {
        string_join(acc, ", ")
    } else {
        xar_kt_stars(al_wrap((n - 1)), cons("*", acc))
    }
}

/// Erase top-level Kotlin generic type arguments to star projections (`Wrap<S>` -> `Wrap<*>`); nil if invalid in `is`.
// local
fn xar_kt_erased_ty(raw: String) -> Val {
    let s = xar_trim(xar_strip_blk_cmts(raw));
    let n = s.len();
    if (n == 0) {
        None
    } else if ((s == "Any") || (s == "Any?")) {
        "Any?"
    } else if ((al_at(s, 0) == 40) || (al_at(s, al_wrap((n - 1))) == 63)) {
        None
    } else {
        let lt = bytes_find_byte(s, 0, 60);
        if (lt < 0) {
            s
        } else if (!(al_at(s, al_wrap((n - 1))) == 62)) {
            None
        } else {
            let commas = xar_kt_count_targs_loop(s, al_wrap((lt + 1)), al_wrap((n - 1)), 1, 0);
            if (commas < 0) {
                None
            } else {
                concat((&s[0..al_wrap((lt + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), xar_kt_stars(al_wrap((commas + 1)), None), ">")
            }
        }
    }
}

/// Check whether an impl form defines a member whose lowercased name equals `mlow`.
// local
fn xar_kt_impl_has_method_p(ifrm: Val, mlow: String) -> bool {
    (!((head(xar_filter(
        xar_impl_members(ifrm),
        (|d| {
            (string_downcase(xar_impl_member_name(d)) == mlow)
        })
    ))).is_none()))
}

/// Build argument expressions for one `when` branch of a Kotlin unary-trait fallback dispatcher.
// local
fn xar_kt_fwd_call_args(pnames: Val, raw_ps: Val, ridx: i64, tyvar: String, full_ty: String, erased: String, is_param: bool, idx: i64, acc: Val) -> Val {
    if ((!pairp(pnames)) || (!pairp(raw_ps))) {
        reverse(acc)
    } else {
        let pnm = head(pnames);
        let (_ps, has_ty, pty) = xar_split_typed_item(head(raw_ps));
        let arg = (if (idx == ridx) { if ((!al_truthy(&(is_param))) && (!(erased == full_ty))) {
            concat("(", pnm, " as ", full_ty, ")")
        } else {
            pnm
        } } else { (if (al_truthy(&(has_ty)) && symbolp(pty) && (string_downcase(pty.to_string()) == tyvar)) { concat("(", pnm, " as ", (if al_truthy(&(is_param)) { erased } else { full_ty }), ")") } else { pnm }) });
        xar_kt_fwd_call_args(tail(pnames), tail(raw_ps), ridx, tyvar, full_ty, erased, is_param, al_wrap((idx + 1)), cons(arg, acc))
    }
}

/// Build `is T -> method(...)` branches across all impl records for one unary trait method, or `'skip`.
// local
fn xar_kt_fwd_branches(recs: Val, mlow: String, mname: String, ridx: i64, tyvar: String, pnames: Val, raw_ps: Val, cm: Val, pad1: String, env: Val, stbl: Val, kw: Val, seen: Val, acc: Val) -> Val {
    if (!pairp(recs)) {
        reverse(acc)
    } else {
        let r = head(recs);
        let ifrm = xar_impl_rec_form(r);
        let imod = xar_impl_rec_mod(r);
        if (!(al_truthy(&(xar_kt_impl_has_method_p(ifrm, mlow))))) {
            xar_kt_fwd_branches(tail(recs), mlow, mname, ridx, tyvar, pnames, raw_ps, cm, pad1, env, stbl, kw, seen, acc)
        } else {
            let (_tr, ity) = xar_impl_hdr(ifrm);
            let cs = xar_impl_cons(ifrm);
            let is_param = pairp(cs);
            let raw_tps = if al_truthy(&(is_param)) {
                xar_tparam_strs(xar_kt_impl_tp_syms(cs, None), None)
            } else {
                None
            };
            let (_tvs, tpset) = xar_disambig_tparams(raw_tps, kw, true);
            let stbl_i = (if tpset.is_none() { stbl } else { xar_stbl_with_tpset(stbl, tpset) });
            let full_ty = xar_trim(xar_strip_blk_cmts(xar_kt_render_type_tp(ity, kw, env, stbl_i, tpset)));
            let erased = xar_kt_erased_ty(full_ty);
            if (erased.is_none() || (erased == "Any?")) {
                sym("skip")
            } else if seen.contains_key(erased) {
                xar_kt_fwd_branches(tail(recs), mlow, mname, ridx, tyvar, pnames, raw_ps, cm, pad1, env, stbl, kw, seen, acc)
            } else {
                let cpfx = (if (imod.is_none() || (imod == cm)) { "" } else { concat(xar_kt_mod_ns(imod, kw), ".") });
                let cargs = xar_kt_fwd_call_args(pnames, raw_ps, ridx, tyvar, full_ty, erased, is_param, 0, None);
                let line = concat(pad1, "is ", erased, " -> ", cpfx, mname, "(", string_join(cargs, ", "), ")\n");
                xar_kt_fwd_branches(tail(recs), mlow, mname, ridx, tyvar, pnames, raw_ps, cm, pad1, env, stbl, kw, map_put(seen, erased, true), cons(line, acc))
            }
        }
    }
}

/// Build parameter type strings for a Kotlin unary-trait fallback dispatcher (`Any?` wherever `tyvar` appears).
// local
fn xar_kt_fwd_param_tys(raw_ps: Val, tyvar: String, kw: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(raw_ps)) {
        reverse(acc)
    } else {
        let (_ps, has_ty, pty) = xar_split_typed_item(head(raw_ps));
        let tstr = (if (!al_truthy(&(has_ty))) { "Any?" } else { (if al_truthy(&(xar_kt_mentions_tyvar_p(pty, tyvar))) { "Any?" } else { xar_kt_render_type_tp(pty, kw, env, stbl, None) }) });
        xar_kt_fwd_param_tys(tail(raw_ps), tyvar, kw, env, stbl, cons(tstr, acc))
    }
}

/// Find the trait method declaration matching lowercased name `mlow` inside `ms`, or `nil`.
// local
fn xar_kt_find_trait_method(ms: Val, mlow: String) -> Val {
    if (!pairp(ms)) {
        None
    } else if (string_downcase(head(head(ms)).to_string()) == mlow) {
        head(ms)
    } else {
        xar_kt_find_trait_method(tail(ms), mlow)
    }
}

/// Emit `when`-based `Any?` fallback dispatchers for a unary trait's methods so generic callers resolve in Kotlin.
// local
fn xar_kt_trait_forwarders(mlows: Val, tf: Val, recs: Val, lvl: i64, env: Val, stbl: Val, kw: Val, acc: Val) -> String {
    if ((!pairp(mlows)) || tf.is_none()) {
        bytes_concat(reverse(acc))
    } else {
        let mlow = head(mlows);
        let md = xar_kt_find_trait_method(xar_trait_methods(tf), mlow);
        if md.is_none() {
            xar_kt_trait_forwarders(tail(mlows), tf, recs, lvl, env, stbl, kw, acc)
        } else {
            let (_tr, tyvar) = xar_trait_hdr(tf);
            let (mraw, params, has_ret, ret) = xar_trait_method_parts(md);
            let ridx = (if (tyvar == "") { -1 } else { xar_kt_find_tyvar_param(params, tyvar, 0) });
            if (ridx < 0) {
                xar_kt_trait_forwarders(tail(mlows), tf, recs, lvl, env, stbl, kw, acc)
            } else {
                let (pn, _pt, _hr, _pr, _uq, _e2) = xar_kt_bind_params(params, None, env, stbl);
                let mname = xar_kt_sanitize_ident(mraw, kw);
                let ptys = xar_kt_fwd_param_tys(params, tyvar, kw, env, stbl, None);
                let rty = (if (!al_truthy(&(has_ret))) { "Any?" } else { (if al_truthy(&(xar_kt_mentions_tyvar_p(ret, tyvar))) { "Any?" } else { xar_kt_render_type_tp(ret, kw, env, stbl, None) }) });
                let pad = xar_kt_indent(lvl);
                let pad1 = xar_kt_indent(al_wrap((lvl + 1)));
                let cm = xar_env_curmod(env);
                let rnm = nth(ridx, pn);
                let brs = xar_kt_fwd_branches(recs, mlow, mname, ridx, tyvar, pn, params, cm, pad1, env, stbl, kw, HashMap::new(), None);
                if (al_eq(brs, sym("skip")) || brs.is_none()) {
                    xar_kt_trait_forwarders(tail(mlows), tf, recs, lvl, env, stbl, kw, acc)
                } else {
                    let fn_s = concat(pad, "fun ", mname, "(", xar_kt_fmt_fn_params(pn, ptys, None, None), "): ", rty, " = when (", rnm, ") {\n", bytes_concat(brs), pad1, "else -> error(\"no impl for ", mname, "\")\n", pad, "}\n\n");
                    xar_kt_trait_forwarders(tail(mlows), tf, recs, lvl, env, stbl, kw, cons(fn_s, acc))
                }
            }
        }
    }
}

/// Render an `(impl ...)` block in Kotlin (dispatching Wave-T15 impls to witness `object` or generic `class` declarations).
// local
fn xar_kt_render_impl_env(f: Val, lvl: i64, env: Val, stbl: Val) -> String {
    if al_truthy(&(xar_t15_impl_p(f, env, stbl))) {
        let tkey = xar_resolve_trait_key_env(xar_t15_impl_trait(f).to_string(), env, stbl);
        let tf = xar_trait_form_of(tkey, stbl);
        if ((!tf.is_none()) && al_truthy(&(xar_t18b_trait_is_dyn_p(tf)))) {
            xar_t18b_kt_dyn_t15_impl(f, lvl, env, stbl)
        } else {
            xar_t15_kt_render_impl(f, lvl, env, stbl)
        }
    } else {
        let (traw, ty) = xar_impl_hdr(f);
        let kw = xar_env_kw(env);
        let cm = xar_env_curmod(env);
        let pad = xar_kt_indent(lvl);
        let tkey = xar_resolve_trait_key_env(traw, env, stbl);
        let tf = xar_trait_form_of(tkey, stbl);
        let recs = xar_trait_impl_recs(tkey, stbl);
        let tps = xar_kt_impl_tp_syms(xar_impl_cons(f), None);
        let hdr = concat(pad, "// impl (", xar_sanitize_comment(concat(traw, " ", xar_ty_expr_label(ty)), None), ")\n");
        let bodies = xar_kt_render_impl_bodies(xar_impl_members(f), tps, lvl, env, stbl, None);
        let fwd = if ((!tf.is_none()) && al_truthy(&(xar_impl_is_last_rec_p(f, cm, recs)))) {
            xar_kt_trait_forwarders(xar_trait_method_lows(tf, xar_trait_impls(tkey, stbl)), tf, recs, lvl, env, stbl, kw, None)
        } else {
            ""
        };
        concat(hdr, bodies, fwd)
    }
}

/// Render each method of an `(impl ...)` block as a Kotlin `fun`, carrying enclosing impl type parameters.
// local
fn xar_kt_render_impl_bodies(ds: Val, tps: Val, lvl: i64, env: Val, stbl: Val, acc: Val) -> String {
    if ds.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xar_kt_render_impl_bodies(tail(ds), tps, lvl, env, stbl, cons(xar_kt_render_defun_env(xar_kt_impl_add_tparams(head(ds), tps), "pub", lvl, env, stbl), acc))
    }
}

/// Render an external `(import ...)` form as a Kotlin comment while eliding inline module imports.
// local
fn xar_kt_render_import(args: Val, lvl: i64, stbl: Val) -> String {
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
            concat(xar_kt_indent(lvl), "// import ", xar_sanitize_comment(concat(mraw, ap, op), None), "\n\n")
        }
    }
}

/// Render an inline `(module M ...)` block as a Kotlin `object ModName { ... }` namespace.
// local
fn xar_kt_render_module_env(form: Val, lvl: i64, env: Val, stbl: Val, annotate: Val, docmap: Val, doc_pfx: Val) -> String {
    let mname = head(tail(form)).to_string();
    let mlow = string_downcase(mname);
    let kw = xar_env_kw(env);
    let pad = xar_kt_indent(lvl);
    let ns = xar_kt_mod_ns(mlow, kw);
    let body = tail(tail(form));
    let menv0 = xar_env_with_mod(
        xar_env_with_used(xar_kt_env_empty(stbl), xar_env_used(env)),
        mlow,
        HashMap::new(),
        HashMap::new()
    );
    let menv = xar_kt_env_seed_top_defs(body, menv0, stbl);
    let bstr = xar_kt_render_top_loop(body, stbl, annotate, menv, docmap, doc_pfx, al_wrap((lvl + 1)), 0, None);
    concat(pad, "object ", ns, " {\n", bstr, pad, "}\n\n")
}

/// Dispatch a top-level or module form to its Kotlin declaration renderer.
// local
fn xar_kt_render_top_form(f: Val, lvl: i64, env: Val, stbl: Val, annotate: Val, docmap: Val, doc_pfx: Val, idx: Val) -> String {
    if (pairp(f) && symbolp(head(f))) {
        let hn = head(f).to_string();
        let flen = xar_proper_list_len(f);
        let pad = xar_kt_indent(lvl);
        if ((flen >= 3) &&
            ((((hn == "defun") || (hn == "defun-local") || (hn == "def") || (hn == "def-")) &&
                    al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) ||
                ((hn == "defmacro") && symbolp(head(tail(f)))))) {
            let ktag = (if al_truthy(&(xar_str_eq2(hn, "defun-local", "def-"))) { "local" } else { (if (hn == "defmacro") { "macro" } else { "pub" }) });
            xar_kt_render_defun_env(f, ktag, lvl, env, stbl)
        } else if (al_truthy(&(xar_str_eq2(hn, "defstruct", "struct"))) &&
            (flen >= 2) &&
            (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
            xar_kt_render_struct_env(f, lvl, env, stbl)
        } else if ((hn == "data") &&
            (flen >= 2) &&
            (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
            xar_kt_render_data_env(f, lvl, env, stbl)
        } else if ((hn == "type") &&
            (flen >= 3) &&
            (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
            xar_kt_render_type_alias_env(f, lvl, env, stbl)
        } else if al_truthy(&(xar_t21a_newtype_form_p(f))) {
            xar_t21a_render_kt_decl(f, lvl, env, stbl)
        } else if ((hn == "defvar") && (flen >= 2) && symbolp(head(tail(f)))) {
            let vnm = xar_kt_sanitize_ident(head(tail(f)).to_string(), xar_env_kw(env));
            let vval = (if (flen >= 3) { xar_kt_render_expr(head(tail(tail(f))), env, stbl) } else { "null" });
            concat(pad, "var ", vnm, " = ", vval, "\n\n")
        } else if (hn == "export") {
            concat(pad, "// export: ", xar_sanitize_comment(string_join(xar_export_names(tail(f), None), ", "), None), "\n\n")
        } else if (hn == "extern-c") {
            xar_kt_indent_block(xar_render_extern_c(f, env, "kotlin"), pad)
        } else if (hn == "export-c") {
            xar_kt_indent_block(xar_render_export_c(f, env, "kotlin"), pad)
        } else if (hn == "import") {
            xar_kt_render_import(tail(f), lvl, stbl)
        } else if ((hn == "module") && (flen >= 2) && symbolp(head(tail(f)))) {
            let cpfx = (if (doc_pfx == "t:") { concat("m:", idx.to_string(), ":") } else { "" });
            xar_kt_render_module_env(f, lvl, env, stbl, annotate, docmap, cpfx)
        } else if al_truthy(&(xar_trait_form_p(f))) {
            xar_kt_render_trait_env(f, lvl, env, stbl)
        } else if al_truthy(&(xar_impl_form_p(f))) {
            xar_kt_render_impl_env(f, lvl, env, stbl)
        } else {
            xar_kt_render_bare_top(f, lvl, idx, env, stbl)
        }
    } else {
        xar_kt_render_bare_top(f, lvl, idx, env, stbl)
    }
}

/// Wrap a bare top-level or module-level expression in Kotlin (`init { ... }` inside an `object`, `private fun alInit<idx>()` at file top level).
// local
fn xar_kt_render_bare_top(f: Val, lvl: i64, idx: i64, env: Val, stbl: Val) -> String {
    let pad = xar_kt_indent(lvl);
    let hdr = (if (lvl > 0) { "init {\n" } else { concat("private fun alInit", idx.to_string(), "() {\n") });
    concat(pad, hdr, xar_kt_render_stmts(vec![f], "void", al_wrap((lvl + 1)), env, stbl, None), pad, "}\n\n")
}

/// Indent each line of a docblock or annotation comment block by `pad` when rendering inside a Kotlin module object.
// local
fn xar_kt_indent_block(s: String, pad: String) -> String {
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
fn xar_kt_render_top_loop(forms: Val, stbl: Val, annotate: Val, env: Val, docmap: Val, doc_pfx: Val, lvl: i64, idx: i64, acc: Val) -> String {
    if forms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let f = head(forms);
        let is_imp = (pairp(f) && (symbolp(head(f)) && (head(f).to_string() == "import")));
        let env2 = (if al_truthy(&(is_imp)) { xar_kt_env_apply_import(env, f, stbl) } else { env });
        let code = xar_kt_render_top_form(f, lvl, env, stbl, annotate, docmap, doc_pfx, idx);
        if (al_truthy(&(is_imp)) && (code.len() == 0)) {
            xar_kt_render_top_loop(tail(forms), stbl, annotate, env2, docmap, doc_pfx, lvl, al_wrap((idx + 1)), acc)
        } else {
            let pad = xar_kt_indent(lvl);
            let ann = if al_truthy(&(annotate)) {
                xar_kt_indent_block(xar_annotate_line(f, "kotlin"), pad)
            } else {
                ""
            };
            let doc = xar_kt_indent_block(xar_render_docblock_for(f, docmap, doc_pfx, idx, "kotlin"), pad);
            xar_kt_render_top_loop(tail(forms), stbl, annotate, env2, docmap, doc_pfx, lvl, al_wrap((idx + 1)), cons(code, cons(doc, cons(ann, acc))))
        }
    }
}

/// Insert `key -> val` into nested prescan table `stbl[tbl]`.
// local
fn xar_kt_put_in(stbl: Val, tbl: String, key: String, val: Val) -> Val {
    let m0 = stbl.get(tbl);
    map_put(stbl, tbl, map_put((if m0.is_none() { HashMap::new() } else { m0 }), key, val))
}

/// Collect rendered Kotlin property names from a struct or ADT variant field list.
pub fn xar_kt_collect_field_names(fields: Val, kw: Val, acc: Val) -> Val {
    if (!pairp(fields)) {
        reverse(acc)
    } else {
        let (fsym, _ht, _ty) = xar_split_typed_item(head(fields));
        let fnm = if symbolp(fsym) {
            xar_kt_field_ident(fsym.to_string(), kw)
        } else {
            concat("v", xar_proper_list_len(acc).to_string())
        };
        xar_kt_collect_field_names(tail(fields), kw, cons(fnm, acc))
    }
}

/// Check whether a raw Alien type expression denotes a `String` type (including refined `(str ...)` and `'sym`).
// local
fn xar_kt_alien_str_ty_p(ty: Val) -> bool {
    if symbolp(ty) {
        let (_b, nm) = xar_strip_bang(string_downcase(ty.to_string()));
        (
            (nm == "str") ||
            ((nm == "string") || ((nm == "slice") || ((nm == "sym") || (nm == "symbol"))))
        )
    } else if al_truthy(&(xar_t12_sym_lit_p(ty))) {
        true
    } else if (pairp(ty) && symbolp(head(ty))) {
        let hn = string_downcase(head(ty).to_string());
        if ((hn == "str") || (hn == "string") || (hn == "slice") || (hn == "sym") || (hn == "symbol")) {
            true
        } else if ((hn == "?") && pairp(tail(ty))) {
            xar_kt_alien_str_ty_p(head(tail(ty)))
        } else if (hn == "or") {
            (!xar_t12_sym_union_names(xar_flatten_or_args(tail(ty))).is_none())
        } else {
            None
        }
    } else {
        None
    }
}

/// Register Kotlin `<struct>-<field>` accessors, string-field markers, and `<struct>-with-<field>` `.copy(...)` updaters in `stbl`.
// local
fn xar_kt_prescan_struct_fields(mod_pfx: Val, slow: String, fields: Val, kw: Val, stbl: Val) -> Val {
    if (!pairp(fields)) {
        stbl
    } else {
        let (fsym, has_ty, ty) = xar_split_typed_item(head(fields));
        let flow = string_downcase(fsym.to_string());
        let fnm = xar_kt_field_ident(fsym.to_string(), kw);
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
        let s1 = xar_kt_put_in(stbl, "__kt_accs", akey, fnm);
        let s2 = xar_kt_put_in(s1, "__kt_upds", ukey, fnm);
        let s3 = if (al_truthy(&(has_ty)) && al_truthy(&(xar_kt_alien_str_ty_p(ty)))) {
            xar_kt_put_in(s2, "__kt_saccs", akey, true)
        } else {
            s2
        };
        xar_kt_prescan_struct_fields(mod_pfx, slow, tail(fields), kw, s3)
    }
}

/// Register Kotlin ADT variant constructors `(vec mod owner variant-class is-zero is-data-object field-names owner-key)` in `stbl`.
// local
fn xar_kt_prescan_data_variants(vs: Val, mod_pfx: Val, tname: String, okey: String, is_obj_ok: bool, kw: Val, stbl: Val) -> Val {
    if (!pairp(vs)) {
        stbl
    } else {
        let v = head(vs);
        let vraw = (if pairp(v) { head(v).to_string() } else { v.to_string() });
        let vlow = string_downcase(vraw);
        let vkey = (if mod_pfx.is_none() { vlow } else { concat(mod_pfx, "/", vlow) });
        let vcls = xar_kt_pascal_ident(vraw, kw);
        let fields = (if pairp(v) { tail(v) } else { None });
        let is_zero = fields.is_none();
        let fnms = xar_kt_collect_field_names(fields, kw, None);
        let s1 = xar_kt_put_in(stbl, "__kt_adts", vkey, vec![
            mod_pfx,
            tname,
            vcls,
            is_zero,
            (if al_truthy(&(is_zero)) { is_obj_ok } else { None }),
            fnms,
            okey
        ]);
        xar_kt_prescan_data_variants(tail(vs), mod_pfx, tname, okey, is_obj_ok, kw, s1)
    }
}

/// Register `-> bool` and `-> str` trait method signatures in `stbl` for Kotlin expression type tracking.
// local
fn xar_kt_prescan_trait_methods(ms: Val, mod_pfx: Val, stbl: Val) -> Val {
    if ms.is_none() {
        stbl
    } else {
        let (mraw, _ps, has_ret, ret) = xar_trait_method_parts(head(ms));
        let mkey = if mod_pfx.is_none() {
            string_downcase(mraw)
        } else {
            concat(mod_pfx, "/", string_downcase(mraw))
        };
        let is_b = if al_truthy(&(has_ret)) {
            if symbolp(ret) {
                xar_str_eq2(string_downcase(ret.to_string()), "bool", "boolean")
            } else {
                None
            }
        } else {
            None
        };
        let is_s = (if al_truthy(&(has_ret)) { xar_kt_alien_str_ty_p(ret) } else { None });
        let s1 = (if al_truthy(&(is_b)) { xar_kt_put_in(stbl, "__kt_bfns", mkey, true) } else { stbl });
        let s2 = (if al_truthy(&(is_s)) { xar_kt_put_in(s1, "__kt_sfns", mkey, true) } else { s1 });
        xar_kt_prescan_trait_methods(tail(ms), mod_pfx, s2)
    }
}

/// Prescan structs, ADTs, traits/impls, and `-> bool`/`-> str` functions across top-level and inline module forms.
// local
fn xar_kt_prescan_extras(forms: Val, mod_pfx: Val, kw: Val, stbl: Val) -> Val {
    if forms.is_none() {
        stbl
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (!(pairp(f) && symbolp(head(f)))) {
            xar_kt_prescan_extras(rem, mod_pfx, kw, stbl)
        } else {
            let hn = head(f).to_string();
            let flen = xar_proper_list_len(f);
            if ((hn == "module") && (flen >= 2) && symbolp(head(tail(f)))) {
                let s1 = xar_kt_prescan_extras(tail(tail(f)), string_downcase(head(tail(f)).to_string()), kw, stbl);
                xar_kt_prescan_extras(rem, mod_pfx, kw, s1)
            } else if al_truthy(&(xar_impl_form_p(f))) {
                let s1 = xar_kt_prescan_extras(xar_impl_members(f), mod_pfx, kw, stbl);
                xar_kt_prescan_extras(rem, mod_pfx, kw, s1)
            } else if al_truthy(&(xar_trait_form_p(f))) {
                let s1 = xar_kt_prescan_trait_methods(xar_trait_methods(f), mod_pfx, stbl);
                xar_kt_prescan_extras(rem, mod_pfx, kw, s1)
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
                let is_s = (if al_truthy(&(has_ret)) { xar_kt_alien_str_ty_p(raw_ret) } else { None });
                let fkey = if mod_pfx.is_none() {
                    string_downcase(fraw)
                } else {
                    concat(mod_pfx, "/", string_downcase(fraw))
                };
                let s1 = (if al_truthy(&(is_b)) { xar_kt_put_in(stbl, "__kt_bfns", fkey, true) } else { stbl });
                let s2 = (if al_truthy(&(is_s)) { xar_kt_put_in(s1, "__kt_sfns", fkey, true) } else { s1 });
                let s3 = (if al_truthy(&(has_ret)) { map_put(s2, concat("__t15_ret_", fkey), raw_ret) } else { s2 });
                xar_kt_prescan_extras(rem, mod_pfx, kw, s3)
            } else if (al_truthy(&(xar_str_eq2(hn, "struct", "defstruct"))) &&
                (flen >= 2) &&
                (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
                let (_ssym, sraw, _tps) = xar_split_type_hdr(head(tail(f)));
                let slow = string_downcase(sraw);
                let menv = xar_env_with_mod(xar_kt_env_empty(stbl), mod_pfx, HashMap::new(), HashMap::new());
                let sname = xar_kt_lookup_pascal(sraw, menv, stbl, kw);
                let fields = xar_struct_fields_ctx(f, stbl, HashMap::new(), xar_env_to_mod_ctx(menv));
                let mkey = (if mod_pfx.is_none() { concat("make-", slow) } else { concat(mod_pfx, "/make-", slow) });
                let pkey = (if mod_pfx.is_none() { concat(slow, "-p") } else { concat(mod_pfx, "/", slow, "-p") });
                let s1 = xar_kt_put_in(stbl, "__kt_ctors", mkey, vec![mod_pfx, sname]);
                let __th_1 = sname;
                let __th_2 = vec![mod_pfx, __th_1];
                let __th_3 = xar_kt_put_in(s1, "__kt_preds", pkey, __th_2);
                let __th_4 = xar_kt_prescan_struct_fields(mod_pfx, slow, fields, kw, __th_3);
                xar_kt_prescan_extras(rem, mod_pfx, kw, __th_4)
            } else if ((hn == "data") &&
                (flen >= 3) &&
                (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
                let (_tsym, traw, tparams) = xar_split_type_hdr(head(tail(f)));
                let (tvars, tpset) = xar_disambig_tparams(tparams, kw, true);
                let menv = xar_env_with_mod(xar_kt_env_empty(stbl), mod_pfx, HashMap::new(), HashMap::new());
                let tname = xar_kt_lookup_pascal(traw, menv, stbl, kw);
                let tlow = string_downcase(traw);
                let okey = (if mod_pfx.is_none() { tlow } else { concat(mod_pfx, "/", tlow) });
                let vs = tail(tail(f));
                let is_obj_ok = (tvars.is_none() || (!(al_truthy(&(xar_kt_contra_ty_p(vs, tpset))))));
                let s1 = xar_kt_prescan_data_variants(vs, mod_pfx, tname, okey, is_obj_ok, kw, stbl);
                xar_kt_prescan_extras(rem, mod_pfx, kw, s1)
            } else {
                xar_kt_prescan_extras(rem, mod_pfx, kw, stbl)
            }
        }
    }
}

/// Emit the Kotlin header banner comment with function/struct/effect counts.
// local
fn xar_kt_render_banner(stats: Val) -> String {
    let df = al_at(stats, 0);
    let st = al_at(stats, 1);
    let ef = al_at(stats, 2);
    let eff = xar_format_effects(stats);
    let eff_line = (if eff.is_none() { "" } else { concat("// effects: ", eff, "\n") });
    concat("// Generated by alien-render --lang kotlin\n", "// [Alien pure view (kotlin) | ", df.to_string(), " fns, ", st.to_string(), " structs | ", ef.to_string(), " effectful]\n", eff_line, "\n")
}

/// Full Kotlin rendering pipeline combining prescan, injective mangling, native struct/ADT lowering, and UTF-8 hygiene.
pub fn xar_render_kotlin_program_full(forms0: Val, annotate: Val, cases: Val, docs: Val) -> Val {
    let r = {
        let (forms, info) = xar_t11_prepare(forms0, "kotlin");
        let stats = xar_prescan_with_cases(forms, cases);
        let kw = xar_kt_build_mangle(forms, al_at(stats, 7));
        let stbl0 = xar_t11_stbl(xar_fix_pascal_collisions(map_put(al_at(stats, 7), "__kw_kotlin", kw)), info, "kotlin");
        let stbl = xar_kt_prescan_extras(forms, None, kw, stbl0);
        let env0 = xar_kt_env_seed_top_defs(forms, xar_kt_env_empty(stbl), stbl);
        let banner = xar_kt_render_banner(stats);
        let body = xar_kt_render_top_loop(forms, stbl, annotate, env0, docs, "t:", 0, 0, None);
        let out = xar_go_fix_utf8(concat(banner, xar_t21_kotlin_prelude(body), body));
        vec![out, al_at(stats, 0), al_at(stats, 1), al_at(stats, 2), xar_count_lines(out)]
    };
    (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3), al_at(r, 4))
}

