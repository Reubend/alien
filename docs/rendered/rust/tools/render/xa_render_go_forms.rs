// [Alien pure view (rust) | 70 fns, 0 structs | 0 effectful]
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

/// Emit a rendered Go expression as a `return` statement in return mode or a bare call / `_ =` statement in void mode.
pub fn xar_go_emit_ret_str(s: Val, mode: Val, lvl: Val, _multi_ret: Val) -> Val {
    let pad = xar_go_indent(lvl);
    let s2 = xar_indent_cont(s, pad);
    if (mode == "void") {
        if al_truthy(&(xar_go_call_stmt_p(s))) {
            concat(pad, s2, "\n")
        } else {
            concat(pad, "_ = ", s2, "\n")
        }
    } else {
        concat(pad, "return ", s2, "\n")
    }
}

/// Emit a fallback return statement for empty return-mode blocks, or empty text in void mode.
pub fn xar_go_emit_pass(mode: Val, lvl: Val, multi_ret: Val) -> Val {
    xar_go_emit_nil_fallback(mode, lvl, multi_ret)
}

/// Format a single Go local binding as `_ =`, typed `var`, or short `:=` declaration with optional `// !unique` marker.
pub fn xar_go_emit_let_line(nm: Val, rstr: Val, ty_s: Val, is_u: Val, pad: Val) -> Val {
    let r2 = xar_indent_cont(rstr, pad);
    let ucmt = (if al_truthy(&(is_u)) { " // !unique" } else { "" });
    if (nm == "_") {
        concat(pad, "_ = ", r2, ucmt, "\n")
    } else if (!ty_s.is_none()) {
        concat(pad, "var ", nm, " ", ty_s, " = ", r2, ucmt, "\n")
    } else {
        concat(pad, nm, " := ", r2, ucmt, "\n")
    }
}

/// Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh Go names for the LHS bindings.
pub fn xar_go_let_prep_loop(bnds: Val, outer_env: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if bnds.is_none() {
        (reverse(acc), env, stbl)
    } else {
        let b = head(bnds);
        let lhs = (if pairp(b) { head(b) } else { b });
        let rhs = (if (pairp(b) && pairp(tail(b))) { head(tail(b)) } else { None });
        let rstr = xar_go_render_expr(rhs, outer_env, stbl);
        let (sym_2, has_ty, ty) = xar_split_let_lhs(lhs);
        let (nm, env2) = xar_go_env_alloc_wild(sym_2, env);
        let ty_s = if al_truthy(&(has_ty)) {
            xar_go_render_type(ty, xar_env_kw(env), outer_env, stbl)
        } else {
            None
        };
        let ity = if ty_s.is_none() {
            al_or(
                xar_t18_go_let_type(sym_2, rhs, outer_env, stbl),
                || xar_t15_go_let_inferred_ty(rhs, outer_env, stbl)
            )
        } else {
            ty_s
        };
        let stbl2 = if ((!stbl.is_none()) && stringp(ity) && (!(nm == "_")) && (!(ity == "any"))) {
            map_put(stbl, concat("__go_ltype_", nm), ity)
        } else {
            stbl
        };
        let is_u = (if al_truthy(&(has_ty)) { xar_ty_is_unique_p(ty) } else { None });
        xar_go_let_prep_loop(tail(bnds), outer_env, env2, stbl2, cons(vec![nm, rstr, ty_s, is_u], acc))
    }
}

/// Emit prepared `let`/`par-let` variable declarations at the requested Go indentation level.
pub fn xar_go_emit_let_bnds(pbnds: Val, lvl: Val, acc: Val) -> Val {
    if pbnds.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let b = head(pbnds);
        let line = xar_go_emit_let_line(al_at(b, 0), al_at(b, 1), al_at(b, 2), al_at(b, 3), xar_go_indent(lvl));
        xar_go_emit_let_bnds(tail(pbnds), lvl, cons(line, acc))
    }
}

/// Emit sequential `let*` bindings in Go, extending the lexical scope after each binding so later RHS forms see earlier names.
pub fn xar_go_letstar_emit_loop(bnds: Val, lvl: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if bnds.is_none() {
        (env, stbl, bytes_concat(reverse(acc)))
    } else {
        let b = head(bnds);
        let lhs = (if pairp(b) { head(b) } else { b });
        let rhs = (if (pairp(b) && pairp(tail(b))) { head(tail(b)) } else { None });
        let rstr = xar_go_render_expr(rhs, env, stbl);
        let (sym_2, has_ty, ty) = xar_split_let_lhs(lhs);
        let ty_s = (if al_truthy(&(has_ty)) { xar_go_render_type(ty, xar_env_kw(env), env, stbl) } else { None });
        let is_u = (if al_truthy(&(has_ty)) { xar_ty_is_unique_p(ty) } else { None });
        let (nm, env2) = xar_go_env_alloc_wild(sym_2, env);
        let ity = (if ty_s.is_none() { xar_t15_go_let_inferred_ty(rhs, env, stbl) } else { ty_s });
        let stbl2 = if ((!stbl.is_none()) && stringp(ity) && (!(nm == "_")) && (!(ity == "any"))) {
            map_put(stbl, concat("__go_ltype_", nm), ity)
        } else {
            stbl
        };
        let line = xar_go_emit_let_line(nm, rstr, ty_s, is_u, xar_go_indent(lvl));
        xar_go_letstar_emit_loop(tail(bnds), lvl, env2, stbl2, cons(line, acc))
    }
}

/// Check whether raw symbol `sym` appears anywhere inside AST `x` so unused Go `bind` variables can emit `_`.
// local
fn xar_go_sym_in_body_p(sym_2: Val, x: Val) -> bool {
    if symbolp(x) {
        al_eq(x, sym_2)
    } else if pairp(x) {
        al_or(xar_go_sym_in_body_p(sym_2, head(x)), || xar_go_sym_in_body_p(sym_2, tail(x)))
    } else {
        None
    }
}

/// Allocate Go target variable names for `mv-let`/`bind` and track whether at least one non-blank variable requires `:=`.
pub fn xar_go_mvlet_bind_loop(vars: Val, body: Val, env: Val, acc: Val, has_nonwild: Val) -> Val {
    if vars.is_none() {
        (reverse(acc), env, has_nonwild)
    } else {
        let (sym_2, _ht, _ty) = xar_split_let_lhs(head(vars));
        let use_sym = if (symbolp(sym_2) &&
                (!(sym_2.to_string() == "_")) &&
                (!(al_truthy(&(xar_go_sym_in_body_p(sym_2, body)))))) {
            sym("_")
        } else {
            sym_2
        };
        let (nm, env2) = xar_go_env_alloc_wild(use_sym, env);
        xar_go_mvlet_bind_loop(tail(vars), body, env2, cons(nm, acc), (if al_truthy(&(has_nonwild)) { has_nonwild } else { (!(nm == "_")) }))
    }
}

/// Emit a Go multi-value destructuring assignment for `mv-let`/`bind`, unpacking direct `(values ...)` producers cleanly.
pub fn xar_go_emit_mvlet(vars: Val, prod: Val, body: Val, lvl: Val, env: Val, stbl: Val) -> Val {
    let pad = xar_go_indent(lvl);
    if (vars.is_none() || (!al_truthy(&(xar_proper_list_p(vars))))) {
        (env, xar_go_emit_ret_str(xar_go_render_expr(prod, env, stbl), "void", lvl, None))
    } else {
        let (nms, env2, has_nw) = xar_go_mvlet_bind_loop(vars, body, env, None, None);
        let op = (if al_truthy(&(has_nw)) { " := " } else { " = " });
        let rhs = if (pairp(prod) &&
                symbolp(head(prod)) &&
                al_eq(head(prod), sym("values")) &&
                (xar_proper_list_len(tail(prod)) == xar_proper_list_len(nms))) {
            string_join(xar_go_render_expr_list(tail(prod), env, stbl, None), ", ")
        } else {
            xar_go_render_expr(prod, env, stbl)
        };
        (env2, concat(pad, string_join(nms, ", "), op, rhs, "\n"))
    }
}

/// Tail-recursively render arbitrarily deep nested Go `if`/`cond` statements in O(1) stack and O(N) time.
// local
fn xar_go_ifcond_loop(work: Val, mode: Val, stbl: Val, multi_ret: Val, acc: Val) -> String {
    if work.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let fr = head(work);
        let rem = tail(work);
        let tag = al_at(fr, 0);
        if al_eq(tag, sym("raw")) {
            xar_go_ifcond_loop(rem, mode, stbl, multi_ret, cons(al_at(fr, 1), acc))
        } else if al_eq(tag, sym("stmts")) {
            xar_go_ifcond_loop(rem, mode, stbl, multi_ret, cons(
                xar_go_render_stmts(al_at(fr, 1), mode, al_at(fr, 2), al_at(fr, 3), stbl, multi_ret, None),
                acc
            ))
        } else if al_eq(tag, sym("stmt")) {
            let e = al_at(fr, 1);
            let lvl = al_at(fr, 2);
            let env = al_at(fr, 3);
            let ip = xar_if_parts(e);
            if (!ip.is_none()) {
                xar_go_ifcond_loop(cons(vec![sym("if-chain"), al_at(ip, 0), al_at(ip, 1), al_at(ip, 2), lvl, true, env], rem), mode, stbl, multi_ret, acc)
            } else if (pairp(e) && symbolp(head(e)) && al_eq(head(e), sym("cond"))) {
                xar_go_ifcond_loop(cons(vec![sym("cond-chain"), tail(e), lvl, true, env], rem), mode, stbl, multi_ret, acc)
            } else {
                xar_go_ifcond_loop(rem, mode, stbl, multi_ret, cons(xar_go_render_stmts(vec![e], mode, lvl, env, stbl, multi_ret, None), acc))
            }
        } else if al_eq(tag, sym("if-chain")) {
            let tst = al_at(fr, 1);
            let thn = al_at(fr, 2);
            let els = al_at(fr, 3);
            let lvl = al_at(fr, 4);
            let is_first = al_at(fr, 5);
            let env = al_at(fr, 6);
            let pad = xar_go_indent(lvl);
            let cstr = xar_indent_cont(xar_go_render_cond(tst, env, stbl), pad);
            let hdr = concat(pad, (if al_truthy(&(is_first)) { "if " } else { "} else if " }), cstr, " {\n");
            let eip = xar_if_parts(els);
            let after = (if (!eip.is_none()) { cons(vec![sym("if-chain"), al_at(eip, 0), al_at(eip, 1), al_at(eip, 2), lvl, None, env], rem) } else { (if (els.is_none() && (mode == "void")) { cons(vec![sym("raw"), concat(pad, "}\n")], rem) } else { (if (els.is_none() && (mode == "ret-typed")) { cons(
                vec![
                    sym("raw"),
                    concat(pad, "} else {\n", xar_go_emit_nil_fallback(mode, al_wrap((lvl + 1)), multi_ret), pad, "}\n")
                ],
                rem
            ) } else { cons(
                vec![sym("raw"), concat(pad, "} else {\n")],
                cons(
                    vec![sym("stmt"), els, al_wrap((lvl + 1)), env],
                    cons(vec![sym("raw"), concat(pad, "}\n")], rem)
                )
            ) }) }) });
            xar_go_ifcond_loop(cons(vec![sym("stmt"), thn, al_wrap((lvl + 1)), env], after), mode, stbl, multi_ret, cons(hdr, acc))
        } else {
            let clauses = al_at(fr, 1);
            let lvl = al_at(fr, 2);
            let is_first = al_at(fr, 3);
            let env = al_at(fr, 4);
            if (!pairp(clauses)) {
                let tail_2 = (if (!(mode == "void")) { {
                    let pad = xar_go_indent(lvl);
                    if al_truthy(&(is_first)) {
                        xar_go_emit_nil_fallback(mode, lvl, multi_ret)
                    } else {
                        concat(pad, "} else {\n", xar_go_emit_nil_fallback(mode, al_wrap((lvl + 1)), multi_ret), pad, "}\n")
                    }
                } } else { (if al_truthy(&(is_first)) { "" } else { concat(xar_go_indent(lvl), "}\n") }) });
                xar_go_ifcond_loop(rem, mode, stbl, multi_ret, (if (tail_2.len() == 0) { acc } else { cons(tail_2, acc) }))
            } else {
                let cl = head(clauses);
                let crem = tail(clauses);
                if (!pairp(cl)) {
                    xar_go_ifcond_loop(cons(vec![sym("cond-chain"), crem, lvl, is_first, env], rem), mode, stbl, multi_ret, acc)
                } else {
                    let tst = head(cl);
                    let no_body = tail(cl).is_none();
                    let body = (if al_truthy(&(no_body)) { vec![tst] } else { tail(cl) });
                    let is_else = (
                        (al_eq(tst, true) && xar_env_rmap(env).get("t").is_none()) ||
                        (pairp(tst) && (al_eq(head(tst), sym("quote")) && al_eq(head(tail(tst)), true)))
                    );
                    let pad = xar_go_indent(lvl);
                    let bfr = if (pairp(body) && tail(body).is_none()) {
                        vec![
                            sym("stmt"),
                            head(body),
                            (if (al_truthy(&(is_else)) && al_truthy(&(is_first))) { lvl } else { al_wrap((lvl + 1)) }),
                            env
                        ]
                    } else {
                        vec![
                            sym("stmts"),
                            body,
                            (if (al_truthy(&(is_else)) && al_truthy(&(is_first))) { lvl } else { al_wrap((lvl + 1)) }),
                            env
                        ]
                    };
                    if al_truthy(&(is_else)) {
                        if al_truthy(&(is_first)) {
                            xar_go_ifcond_loop(cons(bfr, rem), mode, stbl, multi_ret, acc)
                        } else {
                            xar_go_ifcond_loop(cons(bfr, cons(vec![sym("raw"), concat(pad, "}\n")], rem)), mode, stbl, multi_ret, cons(concat(pad, "} else {\n"), acc))
                        }
                    } else if al_truthy(&(no_body)) {
                        let (cv, env2) = xar_go_env_alloc(sym("__xar_cond"), env);
                        let tstr = xar_indent_cont(xar_go_render_expr(tst, env, stbl), pad);
                        let hdr = concat(pad, (if al_truthy(&(is_first)) { "if " } else { "} else if " }), cv, " := ", tstr, "; alTruthy(", cv, ") {\n");
                        let bstr = xar_go_emit_ret_str(cv, mode, al_wrap((lvl + 1)), multi_ret);
                        xar_go_ifcond_loop(cons(vec![sym("cond-chain"), crem, lvl, None, env2], rem), mode, stbl, multi_ret, cons(bstr, cons(hdr, acc)))
                    } else {
                        let cstr = xar_indent_cont(xar_go_render_cond(tst, env, stbl), pad);
                        let hdr = concat(pad, (if al_truthy(&(is_first)) { "if " } else { "} else if " }), cstr, " {\n");
                        xar_go_ifcond_loop(cons(bfr, cons(vec![sym("cond-chain"), crem, lvl, None, env], rem)), mode, stbl, multi_ret, cons(hdr, acc))
                    }
                }
            }
        }
    }
}

/// Render nested `(if ...)` trees as flat Go `if` / `else if` / `else` chains, omitting empty `else` blocks in void mode.
pub fn xar_go_render_if_chain(tst: Val, thn: Val, els: Val, mode: Val, lvl: Val, env: Val, stbl: Val, is_first: Val, multi_ret: Val, acc: Val) -> Val {
    xar_go_ifcond_loop(vec![vec![sym("if-chain"), tst, thn, els, lvl, is_first, env]], mode, stbl, multi_ret, acc)
}

/// Render `(cond ...)` clauses as Go `if` / `else if` / `else` statements, preserving single-eval test-only clauses.
pub fn xar_go_render_cond_chain(clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, is_first: Val, multi_ret: Val, acc: Val) -> Val {
    xar_go_ifcond_loop(vec![vec![sym("cond-chain"), clauses, lvl, is_first, env]], mode, stbl, multi_ret, acc)
}

/// Render a list of `(case ...)` datum keys as comma-separated Go `case` literal expressions.
pub fn xar_go_switch_keys_list(ks: Val, acc: Val) -> Val {
    if (!pairp(ks)) {
        string_join(reverse(acc), ", ")
    } else {
        xar_go_switch_keys_list(tail(ks), cons(xar_go_render_quote(head(ks)), acc))
    }
}

/// Emit Go `switch` `case`/`default` arms, dropping unreachable clauses after the first `t`/`else` default and filling missing returns.
pub fn xar_go_render_switch_clauses(clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, has_def: Val, multi_ret: Val, acc: Val) -> Val {
    if (!pairp(clauses)) {
        let acc2 = if ((!al_truthy(&(has_def))) && (!(mode == "void"))) {
            cons(
                concat(xar_go_indent(lvl), "default:\n", xar_go_emit_nil_fallback(mode, al_wrap((lvl + 1)), multi_ret)),
                acc
            )
        } else {
            acc
        };
        bytes_concat(reverse(acc2))
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_go_render_switch_clauses(rem, mode, lvl, env, stbl, has_def, multi_ret, acc)
        } else {
            let kpat = head(cl);
            let body = (if tail(cl).is_none() { vec![None] } else { tail(cl) });
            let is_else = xar_case_default_p(kpat);
            let pad = xar_go_indent(lvl);
            let keys = (if al_truthy(&(is_else)) { None } else { xar_case_keys(kpat) });
            if ((!al_truthy(&(is_else))) && keys.is_none()) {
                xar_go_render_switch_clauses(rem, mode, lvl, env, stbl, has_def, multi_ret, acc)
            } else if (al_truthy(&(is_else)) && al_truthy(&(has_def))) {
                xar_go_render_switch_clauses(None, mode, lvl, env, stbl, has_def, multi_ret, acc)
            } else {
                let lbl = if al_truthy(&(is_else)) {
                    concat(pad, "default:\n")
                } else {
                    concat(pad, "case ", xar_go_switch_keys_list(keys, None), ":\n")
                };
                let bstr = xar_go_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, multi_ret, None);
                xar_go_render_switch_clauses((if al_truthy(&(is_else)) { None } else { rem }), mode, lvl, env, stbl, (if al_truthy(&(has_def)) { has_def } else { is_else }), multi_ret, cons(bstr, cons(lbl, acc)))
            }
        }
    }
}

/// Render `(case ...)` as a Go `switch`, binding the key to a local variable first so composite literals cannot collide with `{`.
pub fn xar_go_render_case_stmt(key: Val, clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, multi_ret: Val) -> Val {
    let pad = xar_go_indent(lvl);
    let kstr = xar_indent_cont(xar_go_render_expr(key, env, stbl), pad);
    let (kv, env2) = xar_go_env_alloc(sym("__xar_case_k"), env);
    concat(pad, kv, " := ", kstr, "\n", pad, "switch ", kv, " {\n", xar_go_render_switch_clauses(clauses, mode, lvl, env2, stbl, None, multi_ret, None), pad, "}\n")
}

/// Render `(match ...)` in Go by binding the scrutinee once (widening direct ADT constructor
/// literals to `any` so Go type assertions stay valid), propagating any known local struct type,
/// and emitting the clause `if`/`else if` chain.
pub fn xar_go_render_match_stmt(scrut: Val, clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, multi_ret: Val) -> Val {
    let pad = xar_go_indent(lvl);
    let sstr = xar_indent_cont(xar_go_render_expr(scrut, env, stbl), pad);
    let is_adt = xar_match_adt_in_p(clauses, env, stbl);
    let is_adt_lit = al_or(
        if pairp(scrut) {
            if symbolp(head(scrut)) {
                xar_adt_ctor_head_p(head(scrut).to_string(), env, stbl)
            } else {
                None
            }
        } else {
            None
        },
        || if symbolp(scrut) {
            if xar_env_rmap(env).get(scrut.to_string()).is_none() {
                xar_adt_zero_field_in_p(scrut, env, stbl)
            } else {
                None
            }
        } else {
            None
        }
    );
    let (mv, env2) = xar_go_env_alloc(sym("__xar_m"), env);
    let slt = if (symbolp(scrut) && (!stbl.is_none())) {
        stbl.get(concat("__go_ltype_", sstr))
    } else {
        None
    };
    let stbl2 = (if stringp(slt) { map_put(stbl, concat("__go_ltype_", mv), slt) } else { stbl });
    let mstr = xar_go_render_match_clauses(mv, clauses, mode, lvl, env2, stbl2, true, is_adt, multi_ret, None);
    let bind_s = (if (!(al_truthy(&(xar_str_contains_p(mstr, mv))))) { concat(pad, "_ = ", sstr, "\n") } else { (if al_truthy(&(is_adt_lit)) { concat(pad, "var ", mv, " any = ", sstr, "\n") } else { concat(pad, mv, " := ", sstr, "\n") }) });
    concat(bind_s, mstr)
}

/// Render `(recv-match ...)` in Go using `alRecv()` or `alRecvTimeout(...)` with timeout and message-matching branches.
pub fn xar_go_render_recv_match_stmt(clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, multi_ret: Val) -> Val {
    let (pcls, has_after, to_e, abody) = xar_split_recv_clauses(clauses, None);
    let pad = xar_go_indent(lvl);
    let is_adt = xar_match_adt_in_p(pcls, env, stbl);
    if (!al_truthy(&(has_after))) {
        let (mv, env2) = xar_go_env_alloc(sym("__xar_msg"), env);
        concat(pad, mv, " := alRecv() // recv-match\n", if pcls.is_none() {
            xar_go_emit_pass(mode, lvl, multi_ret)
        } else {
            xar_go_render_match_clauses(mv, pcls, mode, lvl, env2, stbl, true, is_adt, multi_ret, None)
        })
    } else {
        let (msgv, env1) = xar_go_env_alloc(sym("__xar_msg"), env);
        let (mv, env2) = xar_go_env_alloc(sym("__xar_m"), env1);
        let tstr = xar_go_render_expr(to_e, env, stbl);
        let pad1 = xar_go_indent(al_wrap((lvl + 1)));
        let astr = xar_go_render_stmts(abody, mode, al_wrap((lvl + 1)), env1, stbl, multi_ret, None);
        let mstr = if pcls.is_none() {
            xar_go_emit_pass(mode, al_wrap((lvl + 1)), multi_ret)
        } else {
            xar_go_render_match_clauses(
                mv,
                pcls,
                mode,
                al_wrap((lvl + 1)),
                env2,
                stbl,
                true,
                is_adt,
                multi_ret,
                None
            )
        };
        concat(pad, msgv, " := alRecvTimeout(", tstr, ") // recv-match\n", pad, "if ", msgv, " == nil {\n", astr, pad, "} else {\n", (if pcls.is_none() { "" } else { concat(pad1, mv, " := alAt(", msgv, ", 1)\n") }), mstr, pad, "}\n")
    }
}

/// Render a sequence of Alien body forms into Go statements in either `ret` or `void` mode, wrapping
/// non-tail binding blocks in `{ ... }` so sequential `let`/`let*` bindings never redeclare Go locals.
pub fn xar_go_render_stmts(stmts: Val, mode: Val, lvl: Val, env: Val, stbl: Val, multi_ret: Val, acc: Val) -> Val {
    if (!pairp(stmts)) {
        bytes_concat(reverse(cons(xar_go_emit_pass(mode, lvl, multi_ret), acc)))
    } else {
        let cur = head(stmts);
        let rem = tail(stmts);
        if pairp(rem) {
            let s1 = if al_truthy(&(xar_stmt_needs_block_p(cur, true))) {
                {
                    let pad = xar_go_indent(lvl);
                    concat(pad, "{\n", xar_go_render_stmts(vec![cur], "void", al_wrap((lvl + 1)), env, stbl, None, None), pad, "}\n")
                }
            } else {
                xar_go_render_stmts(vec![cur], "void", lvl, env, stbl, None, None)
            };
            xar_go_render_stmts(rem, mode, lvl, env, stbl, multi_ret, cons(s1, acc))
        } else if (pairp(cur) && symbolp(head(cur))) {
            let hn = head(cur).to_string();
            let args = tail(cur);
            if (hn == "progn") {
                if args.is_none() {
                    bytes_concat(reverse(cons(xar_go_emit_pass(mode, lvl, multi_ret), acc)))
                } else {
                    xar_go_render_stmts(args, mode, lvl, env, stbl, multi_ret, acc)
                }
            } else if (hn == "with-arena") {
                let pad = xar_go_indent(lvl);
                let cbody = (if args.is_none() { vec![None] } else { args });
                bytes_concat(
                    reverse(
                        cons(
                            concat(pad, "// with-arena\n", xar_go_render_stmts(cbody, mode, lvl, env, stbl, multi_ret, None)),
                            acc
                        )
                    )
                )
            } else if (al_truthy(&(xar_str_eq2(hn, "let", "par-let"))) && pairp(args)) {
                let bnds = head(args);
                let body = (if tail(args).is_none() { vec![None] } else { tail(args) });
                let is_par = (hn == "par-let");
                let pad = xar_go_indent(lvl);
                if (!al_truthy(&(xar_proper_list_p(bnds)))) {
                    xar_go_render_stmts(body, mode, lvl, env, stbl, multi_ret, acc)
                } else {
                    let (pbnds, env2, stbl2) = xar_go_let_prep_loop(bnds, env, env, stbl, None);
                    let cmt = (if al_truthy(&(is_par)) { concat(pad, "// par-let\n") } else { "" });
                    let bstr = concat(cmt, xar_go_emit_let_bnds(pbnds, lvl, None));
                    xar_go_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, cons(bstr, acc))
                }
            } else if ((hn == "let*") && pairp(args)) {
                let bnds = head(args);
                let body = (if tail(args).is_none() { vec![None] } else { tail(args) });
                if (!al_truthy(&(xar_proper_list_p(bnds)))) {
                    xar_go_render_stmts(body, mode, lvl, env, stbl, multi_ret, acc)
                } else {
                    let (env2, stbl2, bstr) = xar_go_letstar_emit_loop(bnds, lvl, env, stbl, None);
                    xar_go_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, cons(bstr, acc))
                }
            } else if (al_truthy(&(xar_str_eq2(hn, "mv-let", "bind"))) && pairp(args) && pairp(tail(args))) {
                let vars = head(args);
                let prod = head(tail(args));
                let body = (if tail(tail(args)).is_none() { vec![None] } else { tail(tail(args)) });
                let (env2, bstr) = xar_go_emit_mvlet(vars, prod, body, lvl, env, stbl);
                xar_go_render_stmts(body, mode, lvl, env2, stbl, multi_ret, cons(bstr, acc))
            } else if (hn == "if") {
                let n = xar_proper_list_len(args);
                if (n < 2) {
                    bytes_concat(reverse(cons(xar_go_emit_pass(mode, lvl, multi_ret), acc)))
                } else {
                    let tst = head(args);
                    let thn = head(tail(args));
                    let els = (if (n >= 3) { head(tail(tail(args))) } else { None });
                    let s = xar_go_render_if_chain(tst, thn, els, mode, lvl, env, stbl, true, multi_ret, None);
                    bytes_concat(reverse(cons(s, acc)))
                }
            } else if (hn == "cond") {
                bytes_concat(reverse(cons(xar_go_render_cond_chain(args, mode, lvl, env, stbl, true, multi_ret, None), acc)))
            } else if (hn == "->>") {
                xar_go_render_stmts(vec![xar_desugar_thread(args, env)], mode, lvl, env, stbl, multi_ret, acc)
            } else if ((hn == "case") && pairp(args)) {
                bytes_concat(reverse(cons(xar_go_render_case_stmt(head(args), tail(args), mode, lvl, env, stbl, multi_ret), acc)))
            } else if ((hn == "match") && pairp(args)) {
                bytes_concat(reverse(cons(xar_go_render_match_stmt(head(args), tail(args), mode, lvl, env, stbl, multi_ret), acc)))
            } else if ((hn == "recv-match") && pairp(args)) {
                bytes_concat(reverse(cons(xar_go_render_recv_match_stmt(args, mode, lvl, env, stbl, multi_ret), acc)))
            } else if (hn == "error") {
                let pad = xar_go_indent(lvl);
                let vals = xar_go_render_expr_list(args, env, stbl, None);
                let arg_s = al_list_head_or(vals, "\"error\"");
                bytes_concat(reverse(cons(concat(pad, "panic(", arg_s, ")\n"), acc)))
            } else if ((hn == "setq") && (xar_proper_list_len(args) == 2) && symbolp(head(args))) {
                let pad = xar_go_indent(lvl);
                let vnm = xar_go_env_lookup(head(args).to_string(), env, stbl);
                let val = xar_indent_cont(xar_go_render_expr(head(tail(args)), env, stbl), pad);
                let asgn = concat(pad, vnm, " = ", val, "\n");
                let tail_2 = (if (mode == "void") { "" } else { concat(pad, "return ", vnm, "\n") });
                bytes_concat(reverse(cons(concat(asgn, tail_2), acc)))
            } else if ((hn == "while") && pairp(args)) {
                let pad = xar_go_indent(lvl);
                let cstr = xar_indent_cont(xar_go_render_cond(head(args), env, stbl), pad);
                let bstr = xar_go_render_stmts(tail(args), "void", al_wrap((lvl + 1)), env, stbl, None, None);
                let loop_s = concat(pad, "for ", cstr, " {\n", bstr, pad, "}\n");
                let tail_2 = (if (mode == "void") { "" } else { xar_go_emit_ret_str("nil", mode, lvl, multi_ret) });
                bytes_concat(reverse(cons(concat(loop_s, tail_2), acc)))
            } else if (hn == "catch-return") {
                let pad = xar_go_indent(lvl);
                let cbody = (if args.is_none() { vec![None] } else { args });
                let stbl_any = (if stbl.is_none() { None } else { map_put(stbl, "__go_cur_ret_ty", None) });
                let bstr = xar_go_render_stmts(cbody, "ret", al_wrap((lvl + 1)), env, stbl_any, None, None);
                let call = concat("alCatchReturn(func() any {\n", bstr, pad, "})");
                bytes_concat(reverse(cons(xar_go_emit_ret_str(call, mode, lvl, multi_ret), acc)))
            } else if (hn == "return-val") {
                let pad = xar_go_indent(lvl);
                let vstr = if args.is_none() {
                    "nil"
                } else {
                    xar_indent_cont(xar_go_render_expr(head(args), env, stbl), pad)
                };
                bytes_concat(reverse(cons(concat(pad, "alReturnVal(", vstr, ")\n"), acc)))
            } else if (hn == "values") {
                let vals = xar_go_render_expr_list(args, env, stbl, None);
                let n = xar_proper_list_len(vals);
                let pad = xar_go_indent(lvl);
                if (mode == "void") {
                    bytes_concat(reverse(cons(concat(pad, "_ = alValues(", xar_indent_cont(string_join(vals, ", "), pad), ")\n"), acc)))
                } else if (n == 0) {
                    bytes_concat(reverse(cons(concat(pad, "return nil\n"), acc)))
                } else if (n == 1) {
                    bytes_concat(reverse(cons(concat(pad, "return ", xar_indent_cont(head(vals), pad), "\n"), acc)))
                } else if al_truthy(&(multi_ret)) {
                    bytes_concat(reverse(cons(concat(pad, "return ", xar_indent_cont(string_join(vals, ", "), pad), "\n"), acc)))
                } else {
                    bytes_concat(reverse(cons(concat(pad, "return alValues(", xar_indent_cont(string_join(vals, ", "), pad), ")\n"), acc)))
                }
            } else {
                let estr = if (mode == "void") {
                    xar_go_render_expr(cur, env, stbl)
                } else {
                    xar_go_render_ret_expr(cur, env, stbl)
                };
                bytes_concat(reverse(cons(xar_go_emit_ret_str(estr, mode, lvl, multi_ret), acc)))
            }
        } else {
            let estr = if (mode == "void") {
                xar_go_render_expr(cur, env, stbl)
            } else {
                xar_go_render_ret_expr(cur, env, stbl)
            };
            bytes_concat(reverse(cons(xar_go_emit_ret_str(estr, mode, lvl, multi_ret), acc)))
        }
    }
}

/// Record rendered Go parameter types in the function-local symbol table so `match` can recognize
/// concrete 1-variant struct scrutinees.
pub fn xar_go_record_param_types(pnames: Val, ptypes: Val, stbl: Val) -> Val {
    if (pnames.is_none() || ptypes.is_none()) {
        stbl
    } else {
        let nm = head(pnames);
        let ty = head(ptypes);
        xar_go_record_param_types(tail(pnames), tail(ptypes), if (stringp(ty) && (!(ty == "any"))) {
            map_put(stbl, concat("__go_ltype_", nm), ty)
        } else {
            stbl
        })
    }
}

/// Format bound parameter names and Go types into a parameter list, emitting `...T` for variadic `&rest` parameters.
pub fn xar_go_fmt_params(pnames: Val, ptypes: Val, has_rest: Val, acc: Val) -> Val {
    if pnames.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        let nm = head(pnames);
        let ty = head(ptypes);
        let is_last = tail(pnames).is_none();
        let entry = if (al_truthy(&(has_rest)) && al_truthy(&(is_last))) {
            concat(nm, " ...", ty)
        } else {
            concat(nm, " ", ty)
        };
        xar_go_fmt_params(tail(pnames), tail(ptypes), has_rest, cons(entry, acc))
    }
}

/// Render a top-level or module `def`/`defun`/`def-`/`defmacro` as a Go `func` (with optional generic type params) or `var` constant.
pub fn xar_go_render_defun_env(form: Val, kind_tag: Val, env0: Val, stbl: Val) -> Val {
    let (_fn_sym, fn_raw, tparams0) = xar_split_fn_hdr(head(tail(form)));
    let (tparams_all, evars) = xar_partition_tparams(tparams0);
    let lenvs = xar_t12_len_tparams(form, tparams_all);
    let tparams = xar_t12_strip_len_tps(tparams_all, lenvs, None);
    let params = head(tail(tail(form)));
    let rest = tail(tail(tail(form)));
    let kw = xar_env_kw(env0);
    let cm = xar_env_curmod(env0);
    let base_fn = xar_go_sanitize_ident(fn_raw, kw);
    let fn_name = if ((!cm.is_none()) && (!(al_truthy(&(xar_go_sole_mod_p(cm, stbl)))))) {
        xar_go_fix_head(concat(xar_go_mod_flat_pfx(cm, kw), "__", base_fn), kw)
    } else {
        base_fn
    };
    let mod_ctx = xar_env_to_mod_ctx(env0);
    let (tvars0, tpset0) = xar_disambig_tparams(tparams, kw, true);
    let tpset = xar_t12_tpset_with_lens(tpset0, lenvs);
    let bounds = xar_tparam_bounds(tparams, xar_hdr_constraints(head(tail(form))), None);
    let evset = (if evars.is_none() { None } else { xar_tparam_strs_to_set(evars, HashMap::new()) });
    let stbl_tp0 = xar_stbl_with_evset(xar_stbl_with_tpset(stbl, tpset), evset);
    let (tvars, dnames, dtypes, stbl_tp) = xar_t15_go_defun_where(head(tail(form)), tvars0, tpset, env0, stbl_tp0);
    let tdecl = xar_go_fmt_tparams_decl(tvars, None);
    let req_note = if al_truthy(&(xar_any_bounds_p(bounds))) {
        concat("// requires: ", xar_sanitize_comment(xar_bounds_note(tvars0, bounds, stbl, kw, None), None), " (checked by Alien; Go reaches impls through the trait forwarders)\n")
    } else {
        ""
    };
    if (!(params.is_none() || pairp(params) || symbolp(params))) {
        concat("var ", fn_name, " = ", xar_go_render_expr(params, env0, stbl), "\n\n")
    } else {
        let (has_ret, raw_ret, has_cap, cap_spec, reqs0, ens0, decs, body) = xar_split_defun_parts_ev(rest, evset);
        let (ret_ty_expr, has_rpred, rpred) = if al_truthy(&(has_ret)) {
    xar_split_ret_refinement_tp(raw_ret, stbl_tp, tpset, mod_ctx)
} else {
    (None, None, None)
};
        let (pnames0, ptypes0, has_rest, param_reqs, uniq_ps, env1_raw) = xar_go_bind_params(params, (kind_tag == "macro"), env0, stbl_tp);
        let pnames = xar_append_fast(dnames, pnames0);
        let ptypes = xar_append_fast(dtypes, ptypes0);
        let env1 = xar_t15_go_bind_dicts_env(dnames, env1_raw);
        let stbl_fn0 = xar_go_record_param_types(pnames, ptypes, stbl_tp);
        let stbl_fn = xar_t15_go_record_param_atys(pnames0, params, stbl_fn0);
        let reqs = xar_append_fast(param_reqs, reqs0);
        let ens = (if al_truthy(&(has_rpred)) { cons(rpred, ens0) } else { ens0 });
        let inferred_mv = (if al_truthy(&(has_ret)) { 0 } else { xar_go_body_values_arity(body) });
        let multi_ret = al_or(
            (if al_truthy(&(has_ret)) { xar_go_multi_ret_ty_p(ret_ty_expr) } else { None }),
            || (inferred_mv >= 2)
        );
        let ret_ann = (if al_truthy(&(has_ret)) { xar_go_render_ret_type_tp(ret_ty_expr, kw, env1, stbl_fn, tpset) } else { (if (inferred_mv >= 2) { xar_go_any_tuple(inferred_mv, None) } else { "any" }) });
        let ret_mode = (if ((ret_ann == "any") || (ret_ann.len() == 0)) { "ret" } else { "ret-typed" });
        let stbl_body = if ((ret_mode == "ret-typed") && (!al_truthy(&(multi_ret)))) {
            map_put(stbl_fn, "__go_cur_ret_ty", ret_ann)
        } else {
            map_put(stbl_fn, "__go_cur_ret_ty", None)
        };
        let ret_sp = (if (ret_ann.len() == 0) { "" } else { concat(" ", ret_ann) });
        let uniq_all = if (al_truthy(&(has_ret)) && al_truthy(&(xar_ty_is_unique_p(ret_ty_expr)))) {
            xar_append_fast(uniq_ps, vec![concat("-> ", ret_ty_expr.to_string())])
        } else {
            uniq_ps
        };
        let cap_s = (if al_truthy(&(has_cap)) { xar_fmt_cap_spec(cap_spec) } else { (if (!evars.is_none()) { string_join(evars, " ") } else { None }) });
        let kind_cmt = (if (kind_tag == "local") { "// local\n" } else { (if (kind_tag == "macro") { "// macro\n" } else { "" }) });
        let cap_cmt = if cap_s.is_none() {
            ""
        } else {
            concat("// !caps: ", xar_sanitize_comment(cap_s, None), "\n")
        };
        let uniq_cmt = if uniq_all.is_none() {
            ""
        } else {
            concat("// !unique: ", xar_sanitize_comment(string_join(uniq_all, ", "), None), "\n")
        };
        let bor_cmt = xar_t21_bor_comment(params, pnames0, "// &borrow: ");
        let dec_s = xar_go_render_contract_comments(decs, "decreases", env1, stbl_fn, None);
        let req_s = xar_go_render_contract_asserts(reqs, "requires", env1, stbl_fn, None);
        let pstr = xar_go_fmt_params(pnames, ptypes, has_rest, None);
        let bstr = (if ens.is_none() { xar_go_render_stmts(body, ret_mode, 1, env1, stbl_body, multi_ret, None) } else { (if al_truthy(&(multi_ret)) { concat(xar_go_render_contract_comments(ens, "ensures", env1, stbl_fn, None), xar_go_render_stmts(body, ret_mode, 1, env1, stbl_body, multi_ret, None)) } else { {
            let (res_nm, env_ens) = xar_go_env_alloc(sym("result"), env1);
            let res_bind = if (tail(body).is_none() && (!al_truthy(&(xar_go_compound_form_p(head(body)))))) {
                concat("\t", res_nm, " := ", xar_go_render_ret_expr(head(body), env1, stbl_body), "\n")
            } else {
                concat("\t", res_nm, " := func()", ret_sp, " {\n", xar_go_render_stmts(body, ret_mode, 2, env1, stbl_body, None, None), "\t}()\n")
            };
            concat(res_bind, xar_go_render_contract_asserts(ens, "ensures", env_ens, stbl_fn, None), "\treturn ", res_nm, "\n")
        } }) });
        concat(kind_cmt, req_note, cap_cmt, uniq_cmt, bor_cmt, "func ", fn_name, tdecl, "(", pstr, ")", ret_sp, " {\n", dec_s, req_s, bstr, "}\n\n")
    }
}

/// Format Go generic type parameter declarations as `[T any, U any]` when non-empty.
pub fn xar_go_fmt_tparams_decl(tvars: Val, acc: Val) -> Val {
    if tvars.is_none() {
        if acc.is_none() {
            ""
        } else {
            concat("[", string_join(reverse(acc), ", "), "]")
        }
    } else {
        xar_go_fmt_tparams_decl(tail(tvars), cons(concat(head(tvars), " any"), acc))
    }
}

/// Exported Go name of a trait resolved in `env`, prefixing non-sole inline modules (`M__Ord`)
/// and honoring the declaration's own casing.
pub fn xar_go_trait_name_in(traw: String, env: Val, stbl: Val, kw: Val) -> String {
    let tkey = xar_resolve_trait_key_env(traw, env, stbl);
    let tmod = xar_trait_key_mod(tkey, stbl);
    let tbase = xar_trait_key_base(tkey, stbl);
    let pbase = xar_go_pascal_ident(al_map_get_or(stbl, concat("__trait_pascal_", tkey), tbase), kw);
    if ((!tmod.is_none()) && (!(al_truthy(&(xar_go_sole_mod_p(tmod, stbl)))))) {
        xar_go_fix_head(concat(xar_go_mod_pascal_pfx(tmod, kw), "__", pbase), kw)
    } else {
        pbase
    }
}

/// Format the `name Type` parameters of a Go trait method or generated forwarder.
pub fn xar_go_sig_params(params: Val, env: Val, stbl: Val, kw: Val, tpset: Val, acc: XarStrlist) -> String {
    if (!pairp(params)) {
        string_join(reverse(acc), ", ")
    } else {
        let (psym, has_ty, ty) = xar_split_typed_item(head(params));
        xar_go_sig_params(tail(params), env, stbl, kw, tpset, cons(
            concat(xar_go_sanitize_ident(psym.to_string(), kw), " ", (if al_truthy(&(has_ty)) { xar_go_render_type_tp(ty, kw, env, stbl, tpset) } else { "any" })),
            acc
        ))
    }
}

/// Argument list of a generated Go forwarder, the parameter names in declaration order.
pub fn xar_go_sig_args(params: Val, kw: Val, acc: XarStrlist) -> String {
    if (!pairp(params)) {
        string_join(reverse(acc), ", ")
    } else {
        let (psym, _ht, _ty) = xar_split_typed_item(head(params));
        xar_go_sig_args(tail(params), kw, cons(xar_go_sanitize_ident(psym.to_string(), kw), acc))
    }
}

/// Emit the method set of a Go trait interface.
pub fn xar_go_trait_methods(ms: Val, env: Val, stbl: Val, kw: Val, tpset: Val, acc: XarStrlist) -> String {
    if ms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let (mraw, params, has_ret, ret) = xar_trait_method_parts(head(ms));
        xar_go_trait_methods(tail(ms), env, stbl, kw, tpset, cons(
            concat("\t", xar_go_sanitize_ident(mraw, kw), "(", xar_go_sig_params(params, env, stbl, kw, tpset, None), ") ", if al_truthy(&(has_ret)) {
                xar_go_render_ret_type_tp(ret, kw, env, stbl, tpset)
            } else {
                "any"
            }, "\n"),
            acc
        ))
    }
}

/// Render a Wave-T9C trait as a Go constraint interface embedding its supertraits, plus the defaults
/// struct its impls embed.
pub fn xar_go_render_trait_env(f: Val, env: Val, stbl: Val) -> Val {
    if al_truthy(&(xar_t15_trait_p(f))) {
        concat(xar_t18b_trait_eff_comment(f, "// "), xar_t15_go_render_trait(f, env, stbl), xar_t18b_go_t15_dyn_iface(f, env, stbl))
    } else if al_truthy(&(xar_t18b_trait_is_dyn_p(f))) {
        xar_t18b_go_dyn_trait(f, env, stbl)
    } else {
        let (traw, tyvar) = xar_trait_hdr(f);
        let kw = xar_env_kw(env);
        let tname = xar_go_trait_name_in(traw, env, stbl, kw);
        let tv = (if (tyvar == "") { "" } else { xar_go_pascal_ident(tyvar, kw) });
        let tpset = (if (tyvar == "") { None } else { map_put(HashMap::new(), tyvar, tv) });
        let stbl_tp = xar_stbl_with_tpset(stbl, tpset);
        let body = xar_go_trait_methods(xar_trait_methods(f), env, stbl_tp, kw, tpset, None);
        let sups = xar_map_list(
            xar_trait_super_raws(f),
            (|r| {
                concat("\t", xar_go_trait_name_in(r, env, stbl, kw), (if (tv == "") { "" } else { concat("[", tv, "]") }), "\n")
            })
        );
        concat("// ", xar_sanitize_comment(xar_trait_note(tname), None), "\n", xar_t18b_trait_eff_comment(f, "// "), "type ", tname, (if (tv == "") { "" } else { concat("[", tv, " any]") }), " interface {\n", bytes_concat(sups), body, "}\n\n", xar_go_trait_defaults(f, tname, tv, env, stbl_tp, kw, tpset))
    }
}

/// Go spelling of the reference a trait's defaults struct makes to one default's shared function,
/// resolved through the scope like any call so a module-homed function gets its flattened name.
pub fn xar_go_default_ref(tf: Val, mlow: String, env: Val, stbl: Val, kw: Val) -> String {
    xar_go_render_expr(xar_trait_default_ref(tf, mlow), env, stbl)
}

/// Collision-free Go name of the struct carrying a trait's default methods (`OrdDefaults`).
pub fn xar_go_defaults_name(tname: String, stbl: Val) -> String {
    xar_t11_fresh(concat(tname, "Defaults"), stbl)
}

/// Emit a trait's Go default-method helper: an empty generic struct whose methods forward to the
/// shared default functions, which every impl struct embeds so an omitted method is promoted from it.
pub fn xar_go_trait_defaults(f: Val, tname: String, tv: String, env: Val, stbl: Val, kw: Val, tpset: Val) -> String {
    let ds = xar_filter(
        xar_trait_defaults(f),
        (|d| {
            (!(al_truthy(&(xar_default_mono_p(f, d)))))
        })
    );
    if ds.is_none() {
        ""
    } else {
        let (traw, _tyv) = xar_trait_hdr(f);
        let dn = xar_go_defaults_name(tname, stbl);
        let recv = (if (tv == "") { dn } else { concat(dn, "[", tv, "]") });
        let tlow = string_downcase(traw);
        concat("// ", dn, " supplies ", tname, "'s default methods: an impl struct embeds it and inherits each method it omits.\n", "type ", dn, (if (tv == "") { "" } else { concat("[", tv, " any]") }), " struct{}\n\n", bytes_concat(
            xar_map_list(
                ds,
                (|d| {
                    let (params, has_ret, ret, _body) = xar_default_parts(d);
                    concat("func (", recv, ") ", xar_go_sanitize_ident(head(tail(d)).to_string(), kw), "(", xar_go_sig_params(params, env, stbl, kw, tpset, None), ") ", if al_truthy(&(has_ret)) {
                        xar_go_render_ret_type_tp(ret, kw, env, stbl, tpset)
                    } else {
                        "any"
                    }, " {\n", "\treturn ", xar_go_default_ref(f, string_downcase(head(tail(d)).to_string()), env, stbl, kw), "(", xar_go_sig_args(params, kw, None), ")\n}\n\n")
                })
            )
        ))
    }
}

/// Resolve a per-impl or forwarder function name in Go for module `mod`, applying the flattened
/// inline-module prefix when `mod` is non-nil and not the sole package module.
pub fn xar_go_mod_fn_name_for(raw: String, mod_: Val, stbl: Val, kw: Val) -> String {
    let base = xar_go_sanitize_ident(raw, kw);
    if ((!mod_.is_none()) && (!(al_truthy(&(xar_go_sole_mod_p(mod_, stbl)))))) {
        xar_go_fix_head(concat(xar_go_mod_flat_pfx(mod_, kw), "__", base), kw)
    } else {
        base
    }
}

/// Resolve a per-impl function name in Go using the active scope's enclosing module.
pub fn xar_go_mod_fn_name(raw: String, env: Val, stbl: Val, kw: Val) -> String {
    xar_go_mod_fn_name_for(raw, xar_env_curmod(env), stbl, kw)
}

/// Emit the Go dictionary methods of one impl, each forwarding to the per-impl function that carries
/// the rendered body (instantiated explicitly with a parameterized impl's type parameters).
pub fn xar_go_impl_methods(ds: Val, recv: String, base: String, env: Val, stbl: Val, kw: Val, acc: XarStrlist) -> String {
    if ds.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let d = head(ds);
        let mlow = string_downcase(xar_impl_member_name(d));
        let lb = string_find(recv, "[", 0);
        let fn_ = concat(xar_go_mod_fn_name(concat(base, "-", mlow), env, stbl, kw), if (lb < 0) {
            ""
        } else {
            (&recv[lb..recv.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        });
        let (params, has_ret, ret) = xar_def_sig_parts(d);
        xar_go_impl_methods(tail(ds), recv, base, env, stbl, kw, cons(
            concat("func (", recv, ") ", xar_go_sanitize_ident(mlow, kw), "(", xar_go_sig_params(params, env, stbl, kw, None, None), ") ", (if al_truthy(&(has_ret)) { xar_go_render_ret_type(ret, kw, env, stbl) } else { "any" }), " {\n", "\treturn ", fn_, "(", xar_go_sig_args(params, kw, None), ")\n}\n\n"),
            acc
        ))
    }
}

/// Format the `x any, y any` parameter list a Go forwarder declares: one forwarder spans every impl
/// of the method, so its parameters stay dynamically typed and each clause asserts its own types.
pub fn xar_go_any_params(params: Val, kw: Val, acc: XarStrlist) -> String {
    if (!pairp(params)) {
        string_join(reverse(acc), ", ")
    } else {
        let (psym, _ht, _ty) = xar_split_typed_item(head(params));
        xar_go_any_params(tail(params), kw, cons(concat(xar_go_sanitize_ident(psym.to_string(), kw), " any"), acc))
    }
}

/// Format one impl clause's arguments using the forwarder's own parameter names `fnames`, asserting
/// each argument to the type that impl declares so impls with different parameter names stay valid.
pub fn xar_go_assert_args(fnames: XarStrlist, params: Val, env: Val, stbl: Val, kw: Val, acc: XarStrlist) -> String {
    if (fnames.is_none() || (!pairp(params))) {
        string_join(reverse(acc), ", ")
    } else {
        let (_psym, has_ty, ty) = xar_split_typed_item(head(params));
        let nm = head(fnames);
        xar_go_assert_args(tail(fnames), tail(params), env, stbl, kw, cons(
            if al_truthy(&(has_ty)) {
                concat(nm, ".(", xar_go_render_type(ty, kw, env, stbl), ")")
            } else {
                nm
            },
            acc
        ))
    }
}

/// Emit one type-asserted `if` clause per impl record in a Go multi-impl forwarder, resolving each
/// impl's helper function and target type in that impl's own module scope, adding a `len(...)` check
/// for a length-indexed vector impl, instantiating a parameterized impl's function at `any` explicitly
/// (Go cannot infer it through a generic interface ADT), and leaving the last impl unguarded.
pub fn xar_go_forwarder_clauses(recs: Val, tkey: String, mlow: String, fnames: XarStrlist, vn: String, env: Val, stbl: Val, kw: Val, acc: XarStrlist) -> String {
    if recs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let rec = head(recs);
        let f = xar_impl_rec_form(rec);
        let imod = xar_impl_rec_mod(rec);
        let ienv = xar_impl_rec_env(rec, env);
        let (_traw, ty) = xar_impl_hdr(f);
        let last = tail(recs).is_none();
        let d = head(xar_filter(
            xar_impl_members(f),
            (|m| {
                (string_downcase(xar_impl_member_name(m)) == mlow)
            })
        ));
        let cs = xar_impl_cons(f);
        let fn_ = concat(xar_go_mod_fn_name_for(concat(xar_impl_base_raw_in(tkey, imod, ty), "-", mlow), imod, stbl, kw), if cs.is_none() {
            ""
        } else {
            concat("[", string_join(
                xar_map_list(
                    cs,
                    (|_c| {
                        "any"
                    })
                ),
                ", "
            ), "]")
        });
        let stbl_a = xar_go_any_tparams_stbl(f, stbl);
        let gty = xar_go_render_type(ty, kw, ienv, stbl_a);
        let vlen = xar_ty_sized_len(ty);
        let lchk = (if (vlen >= 0) { concat(" && len(", vn, ".(", gty, ")) == ", vlen.to_string()) } else { "" });
        let (params, _hr, _rt) = xar_def_sig_parts(d);
        let pclause = xar_t18b_go_pstruct_fwd_clause(f, d, tkey, mlow, fnames, vn, last, ienv, stbl, kw);
        let call = concat(fn_, "(", xar_go_assert_args(fnames, params, ienv, stbl_a, kw, None), ")");
        xar_go_forwarder_clauses(tail(recs), tkey, mlow, fnames, vn, env, stbl, kw, cons(
            (if (!pclause.is_none()) { pclause } else { (if al_truthy(&(last)) { concat("\treturn ", call, "\n") } else { concat("\tif _, ok := ", vn, ".(", gty, "); ok", lchk, " {\n", "\t\treturn ", call, "\n\t}\n") }) }),
            acc
        ))
    }
}

/// Symbol table spelling a parameterized impl's type parameters as `any`, the element type a Go
/// forwarder asserts (`x.([]any)`) since a type switch cannot name a generic instantiation.
pub fn xar_go_any_tparams_stbl(impl_: Val, stbl: Val) -> Val {
    let cs = xar_impl_cons(impl_);
    if cs.is_none() {
        stbl
    } else {
        xar_stbl_with_tpset(
            stbl,
            xar_go_impl_tpset(cs, xar_map_list(
                cs,
                (|_c| {
                    "any"
                })
            ), HashMap::new())
        )
    }
}

/// Check whether every impl record in `recs` renders the same Go return type for `mlow`; return that
/// common type, or `"any"` when impls disagree (such as a method returning the trait's type parameter `a`).
pub fn xar_go_common_ret_type(recs: Val, mlow: String, cur: String, env: Val, stbl: Val, kw: Val) -> String {
    if recs.is_none() {
        cur
    } else {
        let rec = head(recs);
        let f = xar_impl_rec_form(rec);
        let ienv = xar_impl_rec_env(rec, env);
        let d = head(xar_filter(
            xar_impl_members(f),
            (|m| {
                (string_downcase(xar_impl_member_name(m)) == mlow)
            })
        ));
        let (_p, has_ret, ret) = xar_def_sig_parts(d);
        let rty = if al_truthy(&(has_ret)) {
            xar_go_render_ret_type(ret, kw, ienv, xar_go_any_tparams_stbl(f, stbl))
        } else {
            "any"
        };
        if (cur == "") {
            xar_go_common_ret_type(tail(recs), mlow, rty, env, stbl, kw)
        } else if (xar_strip_blk_cmts(cur) == xar_strip_blk_cmts(rty)) {
            xar_go_common_ret_type(tail(recs), mlow, cur, env, stbl, kw)
        } else {
            "any"
        }
    }
}

/// Emit the Go monomorphic forwarders of a trait: one package-level function per method (prefixed with
/// the trait's declaring module when non-sole), forwarding to the single impl or asserting types across several.
pub fn xar_go_trait_forwarders(mlows: Val, tkey: String, tf: Val, recs: Val, env: Val, stbl: Val, kw: Val, acc: XarStrlist) -> String {
    if mlows.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let mlow = head(mlows);
        let tmod = xar_trait_key_mod(tkey, stbl);
        let defs = xar_filter(
            recs,
            (|r| {
                xar_impl_has_member_p(xar_impl_rec_form(r), mlow)
            })
        );
        let skip = (defs.is_none() || (!(al_truthy(&(xar_trait_owns_method_p(tkey, mlow, stbl))))));
        xar_go_trait_forwarders(tail(mlows), tkey, tf, recs, env, stbl, kw, if al_truthy(&(skip)) {
            acc
        } else {
            {
                let r0 = head(defs);
                let f0 = xar_impl_rec_form(r0);
                let d = head(xar_filter(
                    xar_impl_members(f0),
                    (|m| {
                        (string_downcase(xar_impl_member_name(m)) == mlow)
                    })
                ));
                let (params, _has_ret, _ret) = xar_def_sig_parts(d);
                let didx = xar_trait_dispatch_idx(mlow, tf);
                let names = xar_map_list(
                    xar_param_syms(params, None),
                    (|ps| {
                        xar_go_sanitize_ident(ps.to_string(), kw)
                    })
                );
                let vn = (if ((didx < 0) || (didx >= xar_proper_list_len(names))) { "" } else { nth(didx, names) });
                let ordered = (if tail(defs).is_none() { defs } else { (if (vn == "") { vec![r0] } else { defs }) });
                let ret_s = xar_go_common_ret_type(ordered, mlow, "", env, stbl, kw);
                let fwd_nm = xar_go_mod_fn_name_for(mlow, tmod, stbl, kw);
                cons(
                    concat("// ", xar_sanitize_comment(
                        concat("Alien resolves trait method ", mlow, " statically; this view forwards to the impls."),
                        None
                    ), "\n", "func ", fwd_nm, "(", xar_go_any_params(params, kw, None), ") ", ret_s, " {\n", xar_go_forwarder_clauses(ordered, tkey, mlow, names, vn, env, stbl, kw, None), "}\n\n"),
                    acc
                )
            }
        })
    }
}

/// Flatten an impl target type into a Go label resolved in `env`/`stbl`, qualifying non-sole module
/// types (`m-pt` -> `MPt`, `n-pt` -> `NPt`) so Go impl dict types never collide across modules.
pub fn xar_go_impl_ty_label(ty: Val, env: Val, stbl: Val) -> String {
    if symbolp(ty) {
        let raw = ty.to_string();
        if (env.is_none() || stbl.is_none()) {
            string_downcase(raw)
        } else {
            let (tmod, mem) = xar_resolve_mod_sym(raw, true, env, stbl);
            if tmod.is_none() {
                string_downcase(raw)
            } else if al_truthy(&(xar_go_sole_mod_p(tmod, stbl))) {
                string_downcase(mem)
            } else {
                concat(xar_slash_to_dash(tmod), "-", string_downcase(mem))
            }
        }
    } else if ty.is_none() {
        "nil"
    } else if pairp(ty) {
        string_join(
            xar_map_list(
                ty,
                (|x| {
                    xar_go_impl_ty_label(x, env, stbl)
                })
            ),
            "-"
        )
    } else {
        string_downcase(ty.to_string())
    }
}

/// Render a Wave-T9C impl in Go: the per-impl functions, a dictionary type (generic for a parameterized
/// impl, embedding supertrait impls and inherited defaults) carrying the trait methods and prefixed by
/// the trait's and target type's modules when non-sole, a compile-time conformance check (concrete
/// impls of declared traits), and the monomorphic forwarders.
pub fn xar_go_render_impl_env(f: Val, env: Val, stbl: Val) -> Val {
    if al_truthy(&(xar_t15_impl_p(f, env, stbl))) {
        concat(xar_t15_go_render_impl(f, env, stbl), xar_t18b_go_dyn_impl_extra(f, env, stbl))
    } else {
        let (traw, ty) = xar_impl_hdr(f);
        let kw = xar_env_kw(env);
        let cm = xar_env_curmod(env);
        let tkey = xar_resolve_trait_key_env(traw, env, stbl);
        let tname = xar_go_trait_name_in(traw, env, stbl, kw);
        let base = xar_impl_base_raw_in(tkey, cm, ty);
        let cs = xar_impl_cons(f);
        let tvars = xar_map_list(
            cs,
            (|c| {
                xar_go_pascal_ident(string_downcase(head(c).to_string()), kw)
            })
        );
        let tpset = xar_go_impl_tpset(cs, tvars, HashMap::new());
        let stbl_ip = (if cs.is_none() { stbl } else { xar_stbl_with_tpset(stbl, tpset) });
        let recv0 = xar_go_impl_recv_in(f, env, stbl, kw);
        let recv = (if tvars.is_none() { recv0 } else { concat(recv0, "[", string_join(tvars, ", "), "]") });
        let ds = xar_filter(
            xar_impl_members(f),
            (|d| {
                if (!(al_truthy(&(xar_impl_member_stub_p(f, d))))) {
                    true
                } else {
                    xar_str_in_list_p(string_downcase(xar_impl_member_name(d)), xar_impl_mono_stub_lows(f))
                }
            })
        );
        let bodies = xar_go_render_impl_bodies(xar_impl_renamed_members_in(f, tkey, cm), env, stbl, None);
        let tf = xar_trait_form_of(tkey, stbl);
        let is_dyn = (if (!tf.is_none()) { xar_t18b_trait_is_dyn_p(tf) } else { None });
        let recs = xar_trait_impl_recs(tkey, stbl);
        let gen = if tf.is_none() {
            None
        } else {
            {
                let (_tr, tyv) = xar_trait_hdr(tf);
                (!(tyv == ""))
            }
        };
        let tystr = xar_go_render_type(ty, kw, env, stbl_ip);
        let embeds = if tf.is_none() {
            None
        } else {
            xar_go_impl_embeds(f, tf, ty, tystr, gen, tpset, env, stbl, kw)
        };
        let conf = if (tf.is_none() || (!cs.is_none()) || al_truthy(&(is_dyn))) {
            ""
        } else {
            concat("var _ ", tname, (if al_truthy(&(gen)) { concat("[", tystr, "]") } else { "" }), " = ", recv0, "{}\n\n")
        };
        let dyn_extra = (if al_truthy(&(is_dyn)) { xar_t18b_go_dyn_impl_extra(f, env, stbl) } else { "" });
        let pstruct_extra = xar_t18b_go_pstruct_methods(f, tkey, base, tvars, stbl_ip, env, stbl, kw);
        let fwd = if al_truthy(&(xar_impl_is_last_rec_p(f, cm, recs))) {
            xar_go_trait_forwarders(xar_trait_method_lows(tf, xar_trait_impls(tkey, stbl)), tkey, tf, recs, env, stbl, kw, None)
        } else {
            ""
        };
        concat(bodies, pstruct_extra, "// ", xar_sanitize_comment(concat("Alien impl (", tname, " ", xar_ty_expr_label(ty), ")"), None), "\n", if al_truthy(&(is_dyn)) {
            ""
        } else {
            concat("type ", recv0, if tvars.is_none() {
                ""
            } else {
                concat("[", string_join(
                    xar_map_list(
                        tvars,
                        (|v| {
                            concat(v, " any")
                        })
                    ),
                    ", "
                ), "]")
            }, if embeds.is_none() {
                " struct{}\n\n"
            } else {
                concat(" struct {\n", bytes_concat(
                    xar_map_list(
                        embeds,
                        (|e| {
                            concat("\t", e, "\n")
                        })
                    )
                ), "}\n\n")
            }, xar_go_impl_methods(ds, recv, base, env, stbl_ip, kw, None))
        }, conf, dyn_extra, fwd)
    }
}

/// Map each lowercased parameterized-impl type parameter to its Go name.
// local
fn xar_go_impl_tpset(cs: Val, tvars: Val, m: Val) -> Val {
    if (cs.is_none() || tvars.is_none()) {
        m
    } else {
        xar_go_impl_tpset(tail(cs), tail(tvars), map_put(m, string_downcase(head(head(cs)).to_string()), head(tvars)))
    }
}

/// Fields a Go impl struct embeds: the same type's impl structs of every supertrait (so the struct
/// satisfies the embedded interfaces) and the trait's defaults struct when the impl inherits a default.
pub fn xar_go_impl_embeds(f: Val, tf: Val, ty: Val, tystr: String, gen: Val, tpset: Val, env: Val, stbl: Val, kw: Val) -> Val {
    let lab = xar_ty_expr_label(ty);
    let sup_recs = xar_go_super_impl_recs(xar_trait_super_raws(tf), lab, env, stbl, None);
    let sup_fields = xar_map_list(
        sup_recs,
        (|r| {
            let i = xar_impl_rec_form(r);
            let ienv = xar_impl_rec_env(r, env);
            let cs = xar_impl_cons(i);
            concat(xar_go_impl_recv_in(i, ienv, stbl, kw), if cs.is_none() {
                ""
            } else {
                concat("[", string_join(
                    xar_map_list(
                        cs,
                        (|c| {
                            let v = string_downcase(head(c).to_string());
                            al_map_get_or(tpset, v, xar_go_pascal_ident(v, kw))
                        })
                    ),
                    ", "
                ), "]")
            })
        })
    );
    let dflt = if (xar_proper_list_len(xar_impl_default_stub_lows(f)) == xar_proper_list_len(xar_impl_mono_stub_lows(f))) {
        None
    } else {
        {
            let (traw, _tv) = xar_trait_hdr(tf);
            vec![concat(xar_go_defaults_name(xar_go_trait_name_in(traw, env, stbl, kw), stbl), (if al_truthy(&(gen)) { concat("[", tystr, "]") } else { "" }))]
        }
    };
    xar_append_fast(sup_fields, dflt)
}

/// For each supertrait, the impl record of it for the same type (matched by type label) resolved in
/// `env`, when one exists, so a module-scoped supertrait's impl is found under its canonical key.
// local
fn xar_go_super_impl_recs(raws: Val, lab: String, env: Val, stbl: Val, acc: Val) -> Val {
    if raws.is_none() {
        reverse(acc)
    } else {
        let hit = head(xar_filter(
            xar_trait_impl_recs(xar_resolve_trait_key_env(head(raws), env, stbl), stbl),
            (|r| {
                let (_t, ity) = xar_impl_hdr(xar_impl_rec_form(r));
                (xar_ty_expr_label(ity) == lab)
            })
        ));
        xar_go_super_impl_recs(tail(raws), lab, env, stbl, (if hit.is_none() { acc } else { cons(hit, acc) }))
    }
}

/// Collision-free Go name of an impl's dictionary struct resolved in `env` (`OrdI64`, `M__OrdPt`),
/// qualifying a non-sole module's trait and target type so dict types never collide across modules.
pub fn xar_go_impl_recv_in(impl_: Val, env: Val, stbl: Val, kw: Val) -> String {
    let (traw, ty) = xar_impl_hdr(impl_);
    xar_t11_fresh(
        xar_go_fix_head(
            concat(xar_go_trait_name_in(traw, env, stbl, kw), xar_go_pascal_ident(xar_go_impl_ty_label(ty, env, stbl), kw)),
            kw
        ),
        stbl
    )
}

/// Render the per-impl member functions of an impl with the ordinary Go function renderer.
pub fn xar_go_render_impl_bodies(ds: Val, env: Val, stbl: Val, acc: XarStrlist) -> String {
    if ds.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xar_go_render_impl_bodies(tail(ds), env, stbl, cons(xar_go_render_defun_env(head(ds), "pub", env, stbl), acc))
    }
}

/// Format Go generic type argument applications as `[T, U]` when non-empty.
pub fn xar_go_fmt_tparams_use(tvars: Val) -> Val {
    if tvars.is_none() {
        ""
    } else {
        concat("[", string_join(tvars, ", "), "]")
    }
}

/// Prepare deduplicated exported Go field names, constructor param names, and field types, adding `*` on direct self-recursive fields.
pub fn xar_go_prep_struct_fields(fields: Val, env: Val, stbl: Val, kw: Val, slow: Val, tpset: Val, acc_fn: Val, acc_pn: Val, acc_t: Val, seen_f: Val) -> Val {
    if (!pairp(fields)) {
        (reverse(acc_fn), reverse(acc_pn), reverse(acc_t))
    } else {
        let (fsym, has_ty, ty) = xar_split_typed_item(head(fields));
        let fbase = xar_go_field_name(fsym.to_string(), kw);
        let fnm = (if seen_f.contains_key(fbase) { xar_mangle_fresh(fbase, 2, seen_f, seen_f) } else { fbase });
        let pnm = xar_go_sanitize_ident(fsym.to_string(), kw);
        let fty0 = (if al_truthy(&(has_ty)) { xar_go_render_type_tp(ty, kw, env, stbl, tpset) } else { "any" });
        let is_self = if al_truthy(&(has_ty)) {
            (
                (!slow.is_none()) &&
                (
                    (symbolp(ty) && (string_downcase(ty.to_string()) == slow)) ||
                    (pairp(ty) && (symbolp(head(ty)) && (string_downcase(head(ty).to_string()) == slow)))
                )
            )
        } else {
            None
        };
        let fty = (if al_truthy(&(is_self)) { concat("*", fty0) } else { fty0 });
        xar_go_prep_struct_fields(tail(fields), env, stbl, kw, slow, tpset, cons(fnm, acc_fn), cons(pnm, acc_pn), cons(fty, acc_t), map_put(seen_f, fnm, true))
    }
}

/// Format Go struct field declarations as tab-indented `Field Type` lines.
pub fn xar_go_struct_field_lines(fnames: Val, ftypes: Val, acc: Val) -> Val {
    if fnames.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xar_go_struct_field_lines(tail(fnames), tail(ftypes), cons(concat("\t", head(fnames), " ", head(ftypes), "\n"), acc))
    }
}

/// Render `(struct ...)` / `(defstruct ...)` as a Go `type ... struct` declaration plus a `make*` constructor unless user-defined.
pub fn xar_go_render_defstruct_env(form: Val, env: Val, stbl: Val) -> Val {
    let (_ssym, sname_raw, tparams) = xar_split_type_hdr(head(tail(form)));
    let kw = xar_env_kw(env);
    let cm = xar_env_curmod(env);
    let slow = string_downcase(sname_raw);
    let cname = xar_go_lookup_pascal(sname_raw, env, stbl, kw);
    let (tvars, tpset) = xar_disambig_tparams(tparams, kw, true);
    let tdecl = xar_go_fmt_tparams_decl(tvars, None);
    let tuse = xar_go_fmt_tparams_use(tvars);
    let stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
    let fields = xar_struct_fields_ctx(
        form,
        stbl_tp,
        (if tpset.is_none() { HashMap::new() } else { tpset }),
        xar_env_to_mod_ctx(env)
    );
    let (fnames, pnames, ftypes) = xar_go_prep_struct_fields(fields, env, stbl_tp, kw, slow, tpset, None, None, None, HashMap::new());
    let tdef = if fnames.is_none() {
        concat("type ", cname, tdecl, " struct{}\n\n")
    } else {
        concat("type ", cname, tdecl, " struct {\n", xar_go_struct_field_lines(fnames, ftypes, None), "}\n\n")
    };
    let make_raw = concat("make-", sname_raw);
    let user_has_make = (!xar_env_rmap(env).get(make_raw).is_none());
    let make_base = xar_go_sanitize_ident(make_raw, kw);
    let make_fn = if ((!cm.is_none()) && (!(al_truthy(&(xar_go_sole_mod_p(cm, stbl)))))) {
        xar_go_fix_head(concat(xar_go_mod_flat_pfx(cm, kw), "__", make_base), kw)
    } else {
        make_base
    };
    let ctor = if al_truthy(&(user_has_make)) {
        ""
    } else {
        concat("func ", make_fn, tdecl, "(", xar_go_ctor_params(pnames, ftypes, None), ") ", cname, tuse, " {\n", "\treturn ", cname, tuse, "{", xar_fmt_rust_closure_params(fnames, pnames, None), "}\n", "}\n\n")
    };
    concat(tdef, ctor)
}

/// Render each `(data ...)` ADT variant as a Go struct type, omitting the marker method for 1-variant
/// same-name ADTs and disambiguating any colliding variant struct name in multi-variant ADTs.
pub fn xar_go_render_data_variants(variants: Val, env: Val, tname: Val, tvars: Val, tpset: Val, stbl: Val, kw: Val, omit_iface: Val, acc: Val) -> Val {
    if variants.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let v = head(variants);
        let vraw = (if pairp(v) { head(v).to_string() } else { v.to_string() });
        let vname0 = xar_go_lookup_pascal(vraw, env, stbl, kw);
        let vname = if ((!al_truthy(&(omit_iface))) && (vname0 == tname)) {
            concat(vname0, "Variant")
        } else {
            vname0
        };
        let fields = (if pairp(v) { tail(v) } else { None });
        let tdecl = xar_go_fmt_tparams_decl(tvars, None);
        let tuse = xar_go_fmt_tparams_use(tvars);
        let marker = concat("is", tname, "()");
        let (fnames, _pnames, ftypes) = xar_go_prep_struct_fields(fields, env, stbl, kw, None, tpset, None, None, None, HashMap::new());
        let mdef = if al_truthy(&(omit_iface)) {
            ""
        } else {
            concat("func (", vname, tuse, ") ", marker, " {}\n\n")
        };
        let vdef = if fnames.is_none() {
            concat("type ", vname, tdecl, " struct{}\n\n", mdef)
        } else {
            concat("type ", vname, tdecl, " struct {\n", xar_go_struct_field_lines(fnames, ftypes, None), "}\n\n", mdef)
        };
        xar_go_render_data_variants(tail(variants), env, tname, tvars, tpset, stbl, kw, omit_iface, cons(vdef, acc))
    }
}

/// Render an algebraic `(data ...)` type as a Go sealed marker interface followed by concrete variant
/// struct types, or directly as a concrete struct when a single variant shares the ADT's exact name.
pub fn xar_go_render_data_env(form: Val, env: Val, stbl: Val) -> Val {
    let (_tsym, tname_raw, tparams) = xar_split_type_hdr(head(tail(form)));
    let kw = xar_env_kw(env);
    let tname = xar_go_lookup_pascal(tname_raw, env, stbl, kw);
    let (tvars, tpset) = xar_disambig_tparams(tparams, kw, true);
    let stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
    let tdecl = xar_go_fmt_tparams_decl(tvars, None);
    let vs = tail(tail(form));
    let single_same = if pairp(vs) {
        if tail(vs).is_none() {
            {
                let v0 = head(vs);
                let vraw = (if pairp(v0) { head(v0).to_string() } else { v0.to_string() });
                (xar_go_lookup_pascal(vraw, env, stbl, kw) == tname)
            }
        } else {
            None
        }
    } else {
        None
    };
    let iface = if al_truthy(&(single_same)) {
        ""
    } else {
        concat("type ", tname, tdecl, " interface {\n\tis", tname, "()\n}\n\n")
    };
    let vdefs = xar_go_render_data_variants(vs, env, tname, tvars, tpset, stbl_tp, kw, single_same, None);
    concat(iface, vdefs)
}

/// Render a `(type Alias Target)` or generic `(type (Alias tp1 ...) Target)` declaration as a Go type alias.
pub fn xar_go_render_type_alias_env(form: Val, env: Val, stbl: Val) -> Val {
    let (_tsym, tname_raw, tparams) = xar_split_type_hdr(head(tail(form)));
    let kw = xar_env_kw(env);
    let cname = xar_go_lookup_pascal(tname_raw, env, stbl, kw);
    let (tvars, tpset) = xar_disambig_tparams(tparams, kw, true);
    let tdecl = xar_go_fmt_tparams_decl(tvars, None);
    let stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams);
    let rhs = xar_go_render_type_tp(head(tail(tail(form))), kw, env, stbl_tp, tpset);
    concat("type ", cname, tdecl, " = ", rhs, "\n\n")
}

/// Render external `(import ...)` forms as Go comments while eliding imports of inline modules defined in the same file.
pub fn xar_go_render_import(args: Val, stbl: Val) -> Val {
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
            concat("// import ", xar_sanitize_comment(concat(mraw, ap, op), None), "\n\n")
        }
    }
}

/// Render a `(module ...)` block in Go by seeding a module-scoped environment and emitting its comment header and flattened body.
pub fn xar_go_render_module_env(form: Val, env: Val, stbl: Val, annotate: Val, docmap: Val, doc_pfx: Val) -> Val {
    let mname = head(tail(form)).to_string();
    let mlow = string_downcase(mname);
    let body = tail(tail(form));
    let menv0 = xar_env_with_mod(
        xar_env_with_used(xar_go_env_empty(stbl), xar_env_used(env)),
        mlow,
        HashMap::new(),
        HashMap::new()
    );
    let menv = xar_go_env_seed_top_defs(body, menv0, stbl);
    let bstr = xar_go_render_top_loop(body, stbl, annotate, menv, docmap, doc_pfx, 0, None);
    concat("// module ", xar_sanitize_comment(mname, None), "\n\n", bstr)
}

/// Dispatch a top-level or module form to its Go renderer, wrapping bare expressions in `func init()` blocks.
pub fn xar_go_render_top_form(f: Val, env: Val, stbl: Val, annotate: Val, docmap: Val, doc_pfx: Val, idx: Val) -> Val {
    if (pairp(f) && symbolp(head(f))) {
        let hn = head(f).to_string();
        let flen = xar_proper_list_len(f);
        if ((flen >= 3) &&
            ((((hn == "defun") || (hn == "defun-local") || (hn == "def") || (hn == "def-")) &&
                    al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) ||
                ((hn == "defmacro") && symbolp(head(tail(f)))))) {
            let ktag = (if al_truthy(&(xar_str_eq2(hn, "defun-local", "def-"))) { "local" } else { (if (hn == "defmacro") { "macro" } else { "pub" }) });
            xar_go_render_defun_env(f, ktag, env, stbl)
        } else if (al_truthy(&(xar_str_eq2(hn, "defstruct", "struct"))) &&
            (flen >= 2) &&
            (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
            xar_go_render_defstruct_env(f, env, stbl)
        } else if ((hn == "data") &&
            (flen >= 2) &&
            (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
            xar_go_render_data_env(f, env, stbl)
        } else if (((hn == "type") || (hn == "newtype")) &&
            (flen >= 3) &&
            (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
            if (hn == "newtype") {
                xar_t21a_render_go_decl(f, env, stbl)
            } else {
                xar_go_render_type_alias_env(f, env, stbl)
            }
        } else if ((hn == "defvar") && (flen >= 2) && symbolp(head(tail(f)))) {
            let vnm = xar_go_sanitize_ident(head(tail(f)).to_string(), xar_env_kw(env));
            let vval = (if (flen >= 3) { xar_go_render_expr(head(tail(tail(f))), env, stbl) } else { "nil" });
            concat("var ", vnm, " = ", vval, "\n\n")
        } else if (hn == "export") {
            concat("// export: ", xar_sanitize_comment(string_join(xar_export_names(tail(f), None), ", "), None), "\n\n")
        } else if (hn == "extern-c") {
            xar_render_extern_c(f, env, "go")
        } else if (hn == "export-c") {
            xar_render_export_c(f, env, "go")
        } else if (hn == "import") {
            xar_go_render_import(tail(f), stbl)
        } else if ((hn == "module") && (flen >= 2) && symbolp(head(tail(f)))) {
            let cpfx = (if (doc_pfx == "t:") { concat("m:", idx.to_string(), ":") } else { "" });
            xar_go_render_module_env(f, env, stbl, annotate, docmap, cpfx)
        } else if al_truthy(&(xar_trait_form_p(f))) {
            xar_go_render_trait_env(f, env, stbl)
        } else if al_truthy(&(xar_impl_form_p(f))) {
            xar_go_render_impl_env(f, env, stbl)
        } else {
            concat("func init() {\n", xar_go_render_stmts(vec![f], "void", 1, env, stbl, None, None), "}\n\n")
        }
    } else {
        concat("func init() {\n", xar_go_render_stmts(vec![f], "void", 1, env, stbl, None, None), "}\n\n")
    }
}

/// Walk top-level or module forms in order, applying imports to the scope and prepending positional docblocks and optional `--annotate` lines.
pub fn xar_go_render_top_loop(forms: Val, stbl: Val, annotate: Val, env: Val, docmap: Val, doc_pfx: Val, idx: Val, acc: Val) -> Val {
    if forms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let f = head(forms);
        let is_imp = (pairp(f) && (symbolp(head(f)) && (head(f).to_string() == "import")));
        let env2 = (if al_truthy(&(is_imp)) { xar_go_env_apply_import(env, f, stbl) } else { env });
        let code = xar_go_render_top_form(f, env, stbl, annotate, docmap, doc_pfx, idx);
        if (al_truthy(&(is_imp)) && (code.len() == 0)) {
            xar_go_render_top_loop(tail(forms), stbl, annotate, env2, docmap, doc_pfx, al_wrap((idx + 1)), acc)
        } else {
            let ann = (if al_truthy(&(annotate)) { xar_annotate_line(f, "go") } else { "" });
            let doc = xar_render_docblock_for(f, docmap, doc_pfx, idx, "go");
            xar_go_render_top_loop(tail(forms), stbl, annotate, env2, docmap, doc_pfx, al_wrap((idx + 1)), cons(code, cons(doc, cons(ann, acc))))
        }
    }
}

/// ---- Selective Zero-Import Go Prelude ----
/// Emit Go value types, truthiness, equality and fixnum helpers.
// local
fn xar_go_prelude_values(used: HashMap<Val, Val>) -> String {
    xar_cge_m_prelude(
        used,
        "AlSym"("alSym")("type AlSym string\n\n"),
        "AlPid"("type AlPid[M any] any\n\n"),
        ("AlPair"("alCons", "alHead", "alTail", "alIsPair"))("type AlPair struct {\n\tHead any\n\tTail any\n}\n\n"),
        "alSym"("func alSym(s string) AlSym { return AlSym(s) }\n"),
        "alTruthy"("func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, \"\", [] are true)\n"),
        "alAnd"("func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }\n"),
        "alOr"("func alOr(a any, b func() any) any { if alTruthy(a) { return a }; return b() }\n"),
        "alEq"(
            "func alEq(a, b any) (eq bool) {\n",
            "\tswitch a.(type) {\n",
            "\tcase []any, map[any]any:\n",
            "\t\treturn false\n",
            "\t}\n",
            "\tdefer func() {\n",
            "\t\tif recover() != nil {\n",
            "\t\t\teq = false\n",
            "\t\t}\n",
            "\t}()\n",
            "\treturn a == b\n",
            "}\n"
        ),
        "alEqual"(
            "func alEqual(a, b any) bool { // structural equality\n",
            "\tswitch x := a.(type) {\n",
            "\tcase []any:\n",
            "\t\ty, ok := b.([]any)\n",
            "\t\tif !ok || len(x) != len(y) {\n",
            "\t\t\treturn false\n",
            "\t\t}\n",
            "\t\tfor i := range x {\n",
            "\t\t\tif !alEqual(x[i], y[i]) {\n",
            "\t\t\t\treturn false\n",
            "\t\t\t}\n",
            "\t\t}\n",
            "\t\treturn true\n",
            "\tcase map[any]any:\n",
            "\t\ty, ok := b.(map[any]any)\n",
            "\t\tif !ok || len(x) != len(y) {\n",
            "\t\t\treturn false\n",
            "\t\t}\n",
            "\t\tfor k, v := range x {\n",
            "\t\t\tyv, exists := y[k]\n",
            "\t\t\tif !exists || !alEqual(v, yv) {\n",
            "\t\t\t\treturn false\n",
            "\t\t\t}\n",
            "\t\t}\n",
            "\t\treturn true\n",
            "\tcase AlPair:\n",
            "\t\ty, ok := b.(AlPair)\n",
            "\t\treturn ok && alEqual(x.Head, y.Head) && alEqual(x.Tail, y.Tail)\n",
            "\tdefault:\n",
            "\t\treturn alEq(a, b)\n",
            "\t}\n",
            "}\n"
        ),
        "alDiv"("func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored\n"),
        "alMod"("func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored\n"),
        "alWrap"("func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap\n"),
        "alShl"("func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }\n"),
        "alShr"("func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }\n")
    )
}

/// Emit indexing and vector construction before vector operations.
// local
fn xar_go_prelude_vector_access(used: HashMap<Val, Val>) -> String {
    xar_cge_m_prelude(
        used,
        "alAt"(
            "func alAt(v any, i int64) any {\n",
            "\tswitch x := v.(type) {\n",
            "\tcase string:\n",
            "\t\tif i < 0 { i += int64(len(x)) }\n",
            "\t\treturn int64(x[i])\n",
            "\tcase []any:\n",
            "\t\tif i < 0 { i += int64(len(x)) }\n",
            "\t\treturn x[i]\n",
            "\tcase []float64:\n",
            "\t\tif i < 0 { i += int64(len(x)) }\n",
            "\t\treturn x[i]\n",
            "\tcase []int64:\n",
            "\t\tif i < 0 { i += int64(len(x)) }\n",
            "\t\treturn x[i]\n",
            "\tcase []float32:\n",
            "\t\tif i < 0 { i += int64(len(x)) }\n",
            "\t\treturn float64(x[i])\n",
            "\tcase []int32:\n",
            "\t\tif i < 0 { i += int64(len(x)) }\n",
            "\t\treturn int64(x[i])\n",
            "\tcase []uint8:\n",
            "\t\tif i < 0 { i += int64(len(x)) }\n",
            "\t\treturn int64(x[i])\n",
            "\tdefault:\n",
            "\t\treturn nil\n",
            "\t}\n",
            "}\n"
        ),
        "alVecRef"("func alVecRef(v any, i int64) any { return alAt(v, i) }\n"),
        "alVecFromList"(
            "func alVecFromList(xs any) []any {\n",
            "\tif s, ok := xs.([]any); ok {\n",
            "\t\tout := make([]any, len(s))\n",
            "\t\tcopy(out, s)\n",
            "\t\treturn out\n",
            "\t}\n",
            "\tvar out []any\n",
            "\tfor p, ok := xs.(AlPair); ok; p, ok = xs.(AlPair) {\n",
            "\t\tout = append(out, p.Head)\n",
            "\t\txs = p.Tail\n",
            "\t}\n",
            "\treturn out\n",
            "}\n"
        )
    )
}

/// Emit vector reduction, safe lookup, length and slicing helpers.
// local
fn xar_go_prelude_vector_ops(used: HashMap<Val, Val>) -> String {
    xar_cge_m_prelude(
        used,
        "alVecSum"(
            "func alVecSum(v any) any {\n",
            "\tswitch xs := v.(type) {\n",
            "\tcase []float64:\n",
            "\t\tvar s float64\n",
            "\t\tfor _, x := range xs {\n",
            "\t\t\ts += x\n",
            "\t\t}\n",
            "\t\treturn s\n",
            "\tcase []float32:\n",
            "\t\tvar s float64\n",
            "\t\tfor _, x := range xs {\n",
            "\t\t\ts += float64(x)\n",
            "\t\t}\n",
            "\t\treturn s\n",
            "\tcase []int64:\n",
            "\t\tvar s int64\n",
            "\t\tfor _, x := range xs {\n",
            "\t\t\ts += x\n",
            "\t\t}\n",
            "\t\treturn s\n",
            "\tcase []int32:\n",
            "\t\tvar s int64\n",
            "\t\tfor _, x := range xs {\n",
            "\t\t\ts += int64(x)\n",
            "\t\t}\n",
            "\t\treturn s\n",
            "\tcase []uint8:\n",
            "\t\tvar s int64\n",
            "\t\tfor _, x := range xs {\n",
            "\t\t\ts += int64(x)\n",
            "\t\t}\n",
            "\t\treturn s\n",
            "\tcase []any:\n",
            "\t\tvar sf float64\n",
            "\t\tvar si int64\n",
            "\t\tisF := false\n",
            "\t\tfor _, e := range xs {\n",
            "\t\t\tswitch n := e.(type) {\n",
            "\t\t\tcase float64:\n",
            "\t\t\t\tif !isF {\n",
            "\t\t\t\t\tsf = float64(si)\n",
            "\t\t\t\t\tisF = true\n",
            "\t\t\t\t}\n",
            "\t\t\t\tsf += n\n",
            "\t\t\tcase int64:\n",
            "\t\t\t\tif isF {\n",
            "\t\t\t\t\tsf += float64(n)\n",
            "\t\t\t\t} else {\n",
            "\t\t\t\t\tsi += n\n",
            "\t\t\t\t}\n",
            "\t\t\tcase int:\n",
            "\t\t\t\tif isF {\n",
            "\t\t\t\t\tsf += float64(n)\n",
            "\t\t\t\t} else {\n",
            "\t\t\t\t\tsi += int64(n)\n",
            "\t\t\t\t}\n",
            "\t\t\t}\n",
            "\t\t}\n",
            "\t\tif isF {\n",
            "\t\t\treturn sf\n",
            "\t\t}\n",
            "\t\treturn si\n",
            "\tdefault:\n",
            "\t\treturn int64(0)\n",
            "\t}\n",
            "}\n"
        ),
        "alVecGetOr"(
            "func alVecGetOr(v any, i any, d any) any {\n",
            "\txs, ok := v.([]any)\n",
            "\tif !ok {\n",
            "\t\tpanic(\"vec-get-or: expected vec\")\n",
            "\t}\n",
            "\tvar idx int64\n",
            "\tswitch iv := i.(type) {\n",
            "\tcase int64:\n",
            "\t\tidx = iv\n",
            "\tcase int:\n",
            "\t\tidx = int64(iv)\n",
            "\tdefault:\n",
            "\t\tpanic(\"vec-get-or: expected integer index\")\n",
            "\t}\n",
            "\tif idx < 0 {\n",
            "\t\tidx += int64(len(xs))\n",
            "\t}\n",
            "\tif idx < 0 || idx >= int64(len(xs)) {\n",
            "\t\treturn d\n",
            "\t}\n",
            "\treturn xs[idx]\n",
            "}\n"
        ),
        "alLen"(
            "func alLen(v any) int64 {\n",
            "\tswitch x := v.(type) {\n",
            "\tcase string:\n",
            "\t\treturn int64(len(x))\n",
            "\tcase []any:\n",
            "\t\treturn int64(len(x))\n",
            "\tcase []float64:\n",
            "\t\treturn int64(len(x))\n",
            "\tcase []int64:\n",
            "\t\treturn int64(len(x))\n",
            "\tcase []float32:\n",
            "\t\treturn int64(len(x))\n",
            "\tcase []int32:\n",
            "\t\treturn int64(len(x))\n",
            "\tcase []uint8:\n",
            "\t\treturn int64(len(x))\n",
            "\tcase map[any]any:\n",
            "\t\treturn int64(len(x))\n",
            "\tcase AlPair:\n",
            "\t\tvar n int64\n",
            "\t\tcur := v\n",
            "\t\tfor p, ok := cur.(AlPair); ok; p, ok = cur.(AlPair) {\n",
            "\t\t\tn++\n",
            "\t\t\tcur = p.Tail\n",
            "\t\t}\n",
            "\t\tif s, ok := cur.([]any); ok {\n",
            "\t\t\tn += int64(len(s))\n",
            "\t\t}\n",
            "\t\treturn n\n",
            "\tdefault:\n",
            "\t\treturn 0\n",
            "\t}\n",
            "}\n"
        ),
        "alSub"(
            "func alSub(s any, i, j int64) any {\n",
            "\tswitch x := s.(type) {\n",
            "\tcase string:\n",
            "\t\treturn x[i:j]\n",
            "\tcase []any:\n",
            "\t\treturn x[i:j]\n",
            "\tdefault:\n",
            "\t\treturn nil\n",
            "\t}\n",
            "}\n"
        )
    )
}

/// Emit conversions, list/map operations and control helpers.
// local
fn xar_go_prelude_runtime(used: HashMap<Val, Val>) -> String {
    xar_cge_m_prelude(
        used,
        "alInt"(
            "func alInt(x any) int64 {\n",
            "\tswitch v := x.(type) {\n",
            "\tcase int64:\n",
            "\t\treturn v\n",
            "\tcase int:\n",
            "\t\treturn int64(v)\n",
            "\tcase float64:\n",
            "\t\treturn int64(v)\n",
            "\tcase string:\n",
            "\t\tvar n int64\n",
            "\t\tneg := false\n",
            "\t\ti := 0\n",
            "\t\tif i < len(v) && v[i] == '-' { neg = true; i++ }\n",
            "\t\tfor ; i < len(v) && v[i] >= '0' && v[i] <= '9'; i++ { n = n*10 + int64(v[i]-'0') }\n",
            "\t\tif neg { return -n }\n",
            "\t\treturn n\n",
            "\tdefault:\n",
            "\t\treturn 0\n",
            "\t}\n",
            "}\n"
        ),
        "alStr"(
            "func alStr(x any) string {\n",
            "\tswitch v := x.(type) {\n",
            "\tcase string:\n",
            "\t\treturn v\n",
            "\tcase int64:\n",
            "\t\tif v == 0 { return \"0\" }\n",
            "\t\tneg := v < 0\n",
            "\t\tvar u uint64\n",
            "\t\tif neg { u = uint64(-v) } else { u = uint64(v) }\n",
            "\t\tvar buf [20]byte\n",
            "\t\ti := len(buf)\n",
            "\t\tfor u > 0 { i--; buf[i] = byte('0' + u%10); u /= 10 }\n",
            "\t\tif neg { i--; buf[i] = '-' }\n",
            "\t\treturn string(buf[i:])\n",
            "\tcase int:\n",
            "\t\treturn alStr(int64(v))\n",
            "\tcase bool:\n",
            "\t\tif v { return \"t\" }\n",
            "\t\treturn \"nil\"\n",
            "\tcase nil:\n",
            "\t\treturn \"nil\"\n",
            "\tdefault:\n",
            "\t\treturn \"\"\n",
            "\t}\n",
            "}\n"
        ),
        "alCat"("func alCat(parts ...any) string { out := \"\"; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }\n"),
        "alCons"("func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }\n"),
        "alHead"("func alHead(x any) any { return x.(AlPair).Head }\n"),
        "alListHeadOr"(
            "func alListHeadOr(xs any, d any) any {\n",
            "\tif xs == nil {\n",
            "\t\treturn d\n",
            "\t}\n",
            "\tswitch v := xs.(type) {\n",
            "\tcase AlPair:\n",
            "\t\treturn v.Head\n",
            "\tcase []any:\n",
            "\t\tif len(v) == 0 {\n",
            "\t\t\treturn d\n",
            "\t\t}\n",
            "\t\treturn v[0]\n",
            "\tdefault:\n",
            "\t\tpanic(\"list-head-or: expected list\")\n",
            "\t}\n",
            "}\n"
        ),
        "alTail"("func alTail(x any) any { return x.(AlPair).Tail }\n"),
        "alIsPair"("func alIsPair(x any) bool { _, ok := x.(AlPair); return ok }\n"),
        "alIsVec"("func alIsVec(x any) bool { _, ok := x.([]any); return ok }\n"),
        "alList"("func alList(xs ...any) []any { return xs }\n"),
        "alGet"("func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic(\"get: expected map[any]any\") }\n"),
        "alMapGetOr"(
            "func alMapGetOr(m any, k any, d any) any {\n",
            "\tmp, ok := m.(map[any]any)\n",
            "\tif !ok {\n",
            "\t\tpanic(\"map-get-or: expected map\")\n",
            "\t}\n",
            "\tif v, found := mp[k]; found {\n",
            "\t\treturn v\n",
            "\t}\n",
            "\treturn d\n",
            "}\n"
        ),
        "alMapFold"(
            "func alMapFold[A any, K comparable, V any](fn func(A, K, V) A, init A, m map[K]V) A {\n",
            "\tacc := init\n",
            "\tfor k, v := range m {\n",
            "\t\tacc = fn(acc, k, v)\n",
            "\t}\n",
            "\treturn acc\n",
            "}\n"
        ),
        "alPut"(
            "func alPut(m any, k, v any) any {\n",
            "\tif mp, ok := m.(map[any]any); ok {\n",
            "\t\tout := make(map[any]any, len(mp)+1)\n",
            "\t\tfor mk, mv := range mp { out[mk] = mv }\n",
            "\t\tout[k] = v\n",
            "\t\treturn out\n",
            "\t}\n",
            "\treturn m\n",
            "}\n"
        ),
        "alHas"("func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic(\"map-has: expected map\") }\n"),
        "alDel"(
            "func alDel(m any, k any) map[any]any {\n",
            "\tmp, ok := m.(map[any]any)\n",
            "\tif !ok { panic(\"map-del: expected map\") }\n",
            "\tout := make(map[any]any, len(mp))\n",
            "\tfor mk, mv := range mp { if mk != k { out[mk] = mv } }\n",
            "\treturn out\n",
            "}\n"
        ),
        "alApply"("func alApply(fn any, args any) any { _ = args; return fn }\n"),
        "alAssert"("func alAssert(ok bool, kind string) { if !ok { panic(kind + \" contract failed\") } }\n"),
        "alBigInt"("func alBigInt(s string) any { panic(\"Alien integer literal \" + s + \" exceeds the Go view's 64-bit range\") }\n"),
        "alNaN"("func alNaN() float64 { var z float64; return z / z }\n"),
        "alInf"("func alInf(sign float64) float64 { var z float64; return sign / z }\n"),
        "alNegZero"("func alNegZero() float64 { var z float64; return -z }\n"),
        "alCatchReturn"(
            "func alCatchReturn(fn func() any) (res any) {\n",
            "\tdefer func() {\n",
            "\t\tif r := recover(); r != nil {\n",
            "\t\t\tres = r\n",
            "\t\t}\n",
            "\t}()\n",
            "\treturn fn()\n",
            "}\n"
        ),
        "alReturnVal"("func alReturnVal(v any) any { panic(v) }\n"),
        "alFuture"("func alFuture(fn func() any) chan any { ch := make(chan any, 1); go func() { ch <- fn() }(); return ch }\n"),
        "alForce"("func alForce(ch chan any) any { return <-ch }\n"),
        "alRecv"("func alRecv() any { return nil }\n"),
        "alRecvTimeout"("func alRecvTimeout(ms int64) any { _ = ms; return nil }\n"),
        "alQuasiquote"("func alQuasiquote(x any) any { return x }\n"),
        "alUnquote"("func alUnquote(x any) any { return x }\n"),
        "alUnquoteSplice"("func alUnquoteSplice(x any) any { return x }\n"),
        "alValues"("func alValues(xs ...any) []any { return xs }\n")
    )
}

/// Emit selected Go helpers in declaration dependency order.
pub fn xar_go_prelude_code(used: Val) -> Val {
    concat(xar_go_prelude_values(used), xar_go_prelude_vector_access(used), xar_go_prelude_vector_ops(used), xar_go_prelude_runtime(used), xar_go_fpx_prelude(used), xar_t15_go_prelude_narrow(used))
}

/// Emit native binary64 FMA, exact binary32 FMA via round-to-odd, and binary16 bit converters.
// local
fn xar_go_fpx_prelude(used: HashMap<Val, Val>) -> String {
    xar_cge_m_prelude(
        used,
        "alF64Fma"("func alF64Fma(a, b, c float64) float64 { return alMath.FMA(a, b, c) }\n"),
        "alF64Floor"("func alF64Floor(x float64) float64 { return alMath.Floor(x) }\n"),
        "alF64Ceil"("func alF64Ceil(x float64) float64 { return alMath.Ceil(x) }\n"),
        "alF64Trunc"("func alF64Trunc(x float64) float64 { return alMath.Trunc(x) }\n"),
        "alF32Fma"(
            "func alF32Fma(a, b, c float64) float64 {\n",
            "\ta, b, c = float64(float32(a)), float64(float32(b)), float64(float32(c))\n",
            "\tp := a * b // The binary32 product is exact in binary64.\n",
            "\tif alMath.Abs(p) < alMath.Abs(c) { p, c = c, p }\n",
            "\ts := p + c\n",
            "\tif alMath.IsInf(s, 0) || alMath.IsNaN(s) { return s }\n",
            "\terr := c - (s - p) // FastTwoSum residual.\n",
            "\tif err != 0 && alMath.Float64bits(s)&1 == 0 { s = alMath.Nextafter(s, alMath.Copysign(alMath.Inf(1), err)) }\n",
            "\treturn float64(float32(s)) // Round-to-odd above prevents double rounding.\n}\n"
        ),
        "alF16Widen"(
            "func alF16Widen(h int64) float64 {\n",
            "\tsign, exp, frac := (uint64(h)&0x8000)<<48, (uint64(h)>>10)&31, uint64(h)&1023\n",
            "\tif exp == 0 { return alMath.Float64frombits(sign | alMath.Float64bits(float64(frac) * 0x1p-24)) }\n",
            "\tif exp == 31 {\n",
            "\t\texp = 2047\n",
            "\t\tif frac != 0 { frac |= 512 } // Quiet, preserving sign and payload.\n",
            "\t} else { exp += 1008 }\n",
            "\treturn alMath.Float64frombits(sign | exp<<52 | frac<<42)\n}\n"
        ),
        "alF16Narrow"(
            "func alF16Narrow(x float64) int64 {\n",
            "\tbits := alMath.Float32bits(float32(x))\n",
            "\tsign, exp, frac := (bits>>16)&0x8000, (bits>>23)&255, bits&0x7fffff\n",
            "\tif exp == 255 && frac != 0 { return 0x7e00 }\n",
            "\tif exp >= 143 { return int64(sign | 0x7c00) }\n",
            "\tif exp < 102 { return int64(sign) }\n",
            "\tvar base, shift, mant uint32 = 0, 126 - exp, frac | 0x800000\n",
            "\tif exp >= 113 { base, shift, mant = (exp-112)<<10, 13, frac }\n",
            "\t// Add half minus one, plus the retained bit for ties-to-even.\n",
            "\trounded := (mant + ((1<<(shift-1))-1) + ((mant>>shift)&1)) >> shift\n",
            "\treturn int64(sign | (base + rounded))\n}\n"
        )
    )
}

/// Scan rendered Go body text for referenced helpers and types before emitting the selective prelude.
pub fn xar_go_render_prelude(body: Val) -> Val {
    let names = xar_helpers_used_loop(xar_go_helper_names(), body, None);
    let u0 = xar_list_to_set(names);
    let u0b = if al_truthy(&(xar_str_contains_p(body, "alNarrow["))) {
        map_put(u0, "alNarrow", true)
    } else {
        u0
    };
    let u1 = if (u0b.contains_key("alAnd") || u0b.contains_key("alOr")) {
        map_put(u0b, "alTruthy", true)
    } else {
        u0b
    };
    let u2 = (if u1.contains_key("alVecRef") { map_put(u1, "alAt", true) } else { u1 });
    let u2b = (if u2.contains_key("alEqual") { map_put(u2, "alEq", true) } else { u2 });
    let u3 = if al_truthy(&(xar_str_contains_p(body, "AlSym"))) {
        map_put(u2b, "AlSym", true)
    } else {
        u2b
    };
    let u4 = (if al_truthy(&(xar_str_contains_p(body, "AlPid"))) { map_put(u3, "AlPid", true) } else { u3 });
    let u5 = if (al_truthy(&(xar_str_contains_p(body, "AlPair"))) ||
            u4.contains_key("alListHeadOr") ||
            u4.contains_key("alVecFromList") ||
            u4.contains_key("alLen") ||
            u4.contains_key("alEqual")) {
        map_put(u4, "AlPair", true)
    } else {
        u4
    };
    let t21 = xar_t21_go_prelude(body);
    if ((map_keys(u5).len() == 0) && (t21.len() == 0)) {
        ""
    } else {
        concat("// Alien semantics helpers used below\n", xar_go_prelude_code(u5), t21, "\n")
    }
}

/// Emit the Go view summary header comment, optional effect list, and `package <name>` declaration.
pub fn xar_go_render_banner(stats: Val, pkg_name: Val) -> Val {
    let df = al_at(stats, 0);
    let st = al_at(stats, 1);
    let ef = al_at(stats, 2);
    let head_2 = concat("// [Alien pure view (go) | ", df.to_string(), " fns, ", st.to_string(), " structs | ", ef.to_string(), " effectful]\n");
    let eff = xar_format_effects(stats);
    let eff_line = (if eff.is_none() { "" } else { concat("// effects: ", eff, "\n") });
    concat(head_2, eff_line, "package ", pkg_name, "\n\n")
}

/// Extract raw parameter type annotations (or nil for untyped params) from a Go function parameter list.
pub fn xar_go_extract_param_tys(ps: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else if (symbolp(head(ps)) && (string_downcase(head(ps).to_string()) == "&rest")) {
        if pairp(tail(ps)) {
            let (_sym, has_ty, ty, _hp, _pred) = xar_split_typed_param(head(tail(ps)));
            reverse(cons((if al_truthy(&(has_ty)) { xar_rest_elem_ty(ty, None, stbl) } else { None }), acc))
        } else {
            reverse(acc)
        }
    } else {
        let (_sym, has_ty, ty, _hp, _pred) = xar_split_typed_param(head(ps));
        xar_go_extract_param_tys(tail(ps), stbl, cons((if al_truthy(&(has_ty)) { ty } else { None }), acc))
    }
}

/// Record Go generic-ADT parent links and colliding multi-variant `<Name>Variant` renames for every
/// variant of a `(data ...)` declaration in `stbl`.
pub fn xar_go_prescan_data_variants(vs: Val, mod_pfx: Val, tlow: Val, tname: Val, is_multi: Val, is_gen: Val, menv: Val, kw: Val, stbl: Val) -> Val {
    if (!pairp(vs)) {
        stbl
    } else {
        let v = head(vs);
        let vraw = (if pairp(v) { head(v).to_string() } else { v.to_string() });
        let vlow = string_downcase(vraw);
        let vkey = (if mod_pfx.is_none() { vlow } else { concat(mod_pfx, "/", vlow) });
        let vname = xar_go_lookup_pascal(vraw, menv, stbl, kw);
        let same = ((tlow == vlow) || (tname == vname));
        let s1 = (if (al_truthy(&(same)) && (!al_truthy(&(is_multi)))) { map_put(stbl, concat("__go_single___adt_", vkey), true) } else { (if (al_truthy(&(same)) && al_truthy(&(is_multi))) { map_put(stbl, concat("__go_vrename___adt_", vkey), concat(vname, "Variant")) } else { stbl }) });
        let s2 = if al_truthy(&(is_gen)) {
            map_put(s1, concat("__go_vgeneric___adt_", vkey), tname)
        } else {
            s1
        };
        xar_go_prescan_data_variants(tail(vs), mod_pfx, tlow, tname, is_multi, is_gen, menv, kw, s2)
    }
}

/// Prescan Go single-variant and multi-variant same-name ADTs, generic ADT variant links, and function
/// parameter type lists into `stbl` so constructors and matches emit `go vet`-clean Go code.
pub fn xar_go_prescan_extras(forms: Val, mod_pfx: Val, kw: Val, stbl: Val) -> Val {
    if forms.is_none() {
        stbl
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (!(pairp(f) && symbolp(head(f)))) {
            xar_go_prescan_extras(rem, mod_pfx, kw, stbl)
        } else {
            let hn = head(f).to_string();
            let flen = xar_proper_list_len(f);
            if ((hn == "module") && (flen >= 2) && symbolp(head(tail(f)))) {
                let mpfx = string_downcase(head(tail(f)).to_string());
                let s1 = xar_go_prescan_extras(tail(tail(f)), mpfx, kw, stbl);
                xar_go_prescan_extras(rem, mod_pfx, kw, s1)
            } else if ((hn == "data") &&
                (flen >= 3) &&
                (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
                let (_tsym, traw, tps) = xar_split_type_hdr(head(tail(f)));
                let vs = tail(tail(f));
                let tlow = string_downcase(traw);
                let menv = xar_env_with_mod(xar_go_env_empty(stbl), mod_pfx, HashMap::new(), HashMap::new());
                let tname = xar_go_lookup_pascal(traw, menv, stbl, kw);
                let is_multi = (pairp(vs) && pairp(tail(vs)));
                let is_gen = (!tps.is_none());
                let s1 = xar_go_prescan_data_variants(vs, mod_pfx, tlow, tname, is_multi, is_gen, menv, kw, stbl);
                xar_go_prescan_extras(rem, mod_pfx, kw, s1)
            } else if ((flen >= 3) &&
                ((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) &&
                al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) {
                let (_fsym, fraw, _tps) = xar_split_fn_hdr(head(tail(f)));
                let params = head(tail(tail(f)));
                let ptys = (if pairp(params) { xar_go_extract_param_tys(params, stbl, None) } else { None });
                let flow = string_downcase(fraw);
                let fkey = (if mod_pfx.is_none() { flow } else { concat(mod_pfx, "/", flow) });
                let wcs = xar_t15_where(head(tail(f)));
                let s0 = (if ptys.is_none() { stbl } else { map_put(stbl, concat("__go_fn_ptys_", fkey), ptys) });
                let s1 = (if wcs.is_none() { s0 } else { map_put(s0, concat("__go_fn_where_", fkey), wcs) });
                xar_go_prescan_extras(rem, mod_pfx, kw, s1)
            } else {
                xar_go_prescan_extras(rem, mod_pfx, kw, stbl)
            }
        }
    }
}

/// Full Go rendering pipeline combining the Wave-T11 preparation, prescan, injective mangling, sole-module package
/// detection, selective prelude, the checked exact-numeric preamble, and UTF-8 sanitization.
pub fn xar_render_go_program_full(forms0: Val, annotate: Val, cases: Val, docs: Val) -> Val {
    let r = {
        let (forms, info) = xar_t11_prepare(forms0, "go");
        let stats = xar_prescan_with_cases(forms, cases);
        let kw = xar_go_build_mangle(forms, al_at(stats, 7));
        let sole_mod = xar_go_detect_sole_mod(forms);
        let pkg_name = xar_go_pkg_name(sole_mod, kw);
        let stbl0 = xar_t11_stbl(xar_fix_pascal_collisions(map_put(al_at(stats, 7), "__kw_go", kw)), info, "go");
        let stbl1 = (if sole_mod.is_none() { stbl0 } else { map_put(stbl0, "__go_sole_mod", sole_mod) });
        let stbl = xar_go_prescan_extras(forms, None, kw, stbl1);
        let banner = xar_go_render_banner(stats, pkg_name);
        let env0 = xar_go_env_seed_top_defs(forms, xar_go_env_empty(stbl), stbl);
        let body = xar_go_render_top_loop(forms, stbl, annotate, env0, docs, "t:", 0, None);
        let prelude = xar_go_render_prelude(body);
        let numpre = xar_t11_num_prelude("go", stbl);
        let out = xar_go_fix_utf8(
            if (body.len() == 0) {
                banner
            } else {
                concat(banner, if al_truthy(&(xar_str_contains_p(prelude, "alMath."))) {
                    "import alMath \"math\"\n\n"
                } else {
                    ""
                }, prelude, numpre, body)
            }
        );
        vec![out, al_at(stats, 0), al_at(stats, 1), al_at(stats, 2), xar_count_lines(out)]
    };
    (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3), al_at(r, 4))
}

/// Render an Alien file to Go using raw source text to preserve declaration casing and `;;` docblocks.
pub fn xar_render_go_program_src(src: Val, forms: Val, annotate: Val) -> Val {
    xar_render_go_program_full(forms, annotate, xar_scan_decl_cases(src), xar_scan_docblocks(src))
}

pub fn al_toplevel() {
    xar_cge_m_twin(
        def(
            xar_l_bind_params_loop,
            ps(is_macro, env, stbl, acc_n, acc_t, acc_p, acc_u),
            {
                let kw = xar_env_kw(env);
                if ps.is_none() {
                    (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)
                } else if (pairp(ps) && symbolp(head(ps)) && (string_downcase(head(ps).to_string()) == "&rest")) {
                    if pairp(tail(ps)) {
                        let (sym_2, has_ty, ty, has_pred, pred) = xar_split_typed_param(head(tail(ps)));
                        let (nm, env2) = xar_l_env_alloc_wild(sym_2, env);
                        let tys = if al_truthy(&(has_ty)) {
                            xar_l_render_type(xar_rest_elem_ty(ty, env, stbl), kw, env, stbl)
                        } else {
                            xar_l_pick("any", "AlVal")
                        };
                        let nacc_p = (if al_truthy(&(has_pred)) { cons(pred, acc_p) } else { acc_p });
                        (reverse(cons(nm, acc_n)), reverse(cons(tys, acc_t)), true, reverse(nacc_p), reverse(acc_u), env2)
                    } else {
                        (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)
                    }
                } else if pairp(ps) {
                    let (sym_2, has_ty, ty, has_pred, pred) = xar_split_typed_param(head(ps));
                    let (nm, env2) = xar_l_env_alloc_wild(sym_2, env);
                    let tys = if al_truthy(&(has_ty)) {
                        (xar_l_pick(xar_l_render_type, xar_l_render_param_type))(
                            xar_l_pick(xar_t21_bor_erase(ty), ty),
                            kw,
                            env,
                            stbl
                        )
                    } else {
                        xar_l_pick("any", "auto")
                    };
                    let nacc_p = (if al_truthy(&(has_pred)) { cons(pred, acc_p) } else { acc_p });
                    let nacc_u = if (al_truthy(&(has_ty)) && al_truthy(&(xar_ty_is_unique_p(ty)))) {
                        cons(concat(nm, ": ", ty.to_string()), acc_u)
                    } else {
                        acc_u
                    };
                    xar_l_bind_params_loop(
                        tail(ps),
                        is_macro,
                        env2,
                        stbl,
                        cons(nm, acc_n),
                        cons(tys, acc_t),
                        nacc_p,
                        nacc_u
                    )
                } else if symbolp(ps) {
                    let (nm, env2) = xar_l_env_alloc_wild(ps, env);
                    (reverse(cons(nm, acc_n)), reverse(cons(xar_l_pick("any", "auto"), acc_t)), is_macro, reverse(acc_p), reverse(acc_u), env2)
                } else {
                    (reverse(acc_n), reverse(acc_t), None, reverse(acc_p), reverse(acc_u), env)
                }
            }
        )
    );
    xar_cge_m_twin(
        def(
            xar_l_bind_params,
            params(is_macro, env0, stbl),
            {
                let top_used = xar_env_used(env0);
                let param_env0 = xar_env_with_used(env0, HashMap::new());
                let (pnames, ptypes, has_rest, preqs, uniq_ps, env1_raw) = xar_l_bind_params_loop(params, is_macro, param_env0, stbl, None, None, None, None);
                let env1 = xar_env_with_used(env1_raw, xar_merge_used_loop(map_keys(xar_env_used(env1_raw)), top_used));
                (pnames, ptypes, has_rest, preqs, uniq_ps, env1)
            }
        )
    );
    xar_cge_m_twin(
        def(
            xar_l_render_contract_asserts,
            exprs(kind, env, stbl, acc),
            if exprs.is_none() {
                bytes_concat(reverse(acc))
            } else {
                {
                    let es = xar_l_render_cond(head(exprs), env, stbl);
                    let line = concat(xar_l_pick("\talAssert(", "  al_assert("), es, ", \"", kind, xar_l_pick("\")\n", "\");\n"));
                    xar_l_render_contract_asserts(tail(exprs), kind, env, stbl, cons(line, acc))
                }
            }
        ),
        def(
            xar_l_render_contract_comments,
            exprs(kind, env, stbl, acc),
            if exprs.is_none() {
                bytes_concat(reverse(acc))
            } else {
                {
                    let es = (xar_l_pick(xar_sanitize_comment, xar_l_sanitize_comment))(
                        xar_l_render_expr(head(exprs), env, stbl),
                        None
                    );
                    let line = concat(xar_l_pick("\t// ", "  // "), kind, ": ", es, "\n");
                    xar_l_render_contract_comments(tail(exprs), kind, env, stbl, cons(line, acc))
                }
            }
        )
    );
    xar_cge_m_twin(
        def(
            xar_l_ctor_params,
            pnames(ftypes, acc),
            if pnames.is_none() {
                string_join(reverse(acc), ", ")
            } else {
                xar_l_ctor_params(
                    tail(pnames),
                    tail(ftypes),
                    cons(
                        xar_l_pick(concat(head(pnames), " ", head(ftypes)), concat(head(ftypes), " ", head(pnames))),
                        acc
                    )
                )
            }
        )
    );
}

