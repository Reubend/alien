// [Alien pure view (rust) | 108 fns, 0 structs | 0 effectful]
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

/// Return true when symbol `x` equals any of the listed quoted symbols (evaluating `x` once).
// macro
pub fn xar_cs_m_sym_in(x: Val, syms: Val) -> Val {
    let go = (|self_, v, xs, acc| {
        if xs.is_none() {
            reverse(acc)
        } else {
            self_(self_, v, tail(xs), cons(vec![sym("eq"), v, vec![sym("quote"), head(xs)]], acc))
        }
    });
    vec![sym("let"), vec![vec![sym("x#"), x]], vec![sym("or"), unquote_splicing(go(go, sym("x#"), syms, None))]]
}

/// Only aliases whose behaviour is identical for EVERY input (including ill-typed ones and
/// error messages) may be canonicalized: verified against the compiler.  The polymorphic
/// 1-token forms len/at/put/str/sym/int are NOT equivalent to the typed builtins
/// (string-length, vec-ref, vec-set, number-to-string, string-to-number, ...): the typed
/// ones raise on wrong types or differ on valid input (f64->str 5 = "5.0"), the polymorphic
/// ones silently accept, so rewriting one into the other would change behaviour.
pub fn xar_compact_rename_builtin(hn: Val) -> Val {
    xar_pjtr_m_str_case(
        hn,
        "string-append"(sym("cat")),
        "substring"(sym("sub")),
        "map-get"(sym("get")),
        "map-get-or"(sym("get-or")),
        "map-has"(sym("has")),
        "map-del"(sym("del")),
        else_(None)
    )
}

/// Record a non-wildcard bound symbol in the compact rewriter's lexical shadow set.
pub fn xar_compact_bind_sym(sym_2: Val, bound: Val) -> Val {
    if symbolp(sym_2) {
        let nm = sym_2.to_string();
        if (nm == "_") {
            bound
        } else {
            map_put(bound, nm, true)
        }
    } else {
        bound
    }
}

/// Extract the variable symbol from a possibly typed `let` binder and add it to the lexical shadow
/// set.
pub fn xar_compact_bind_lhs(lhs: Val, bound: Val) -> Val {
    let (sym_2, _ht, _ty) = xar_split_let_lhs(lhs);
    xar_compact_bind_sym(sym_2, bound)
}

/// Add all parameter symbols (including rest parameters) of a `def`/`lambda` to the compact rewriter's
/// shadow set.
pub fn xar_compact_bind_params(ps: Val, bound: Val) -> Val {
    if ps.is_none() {
        bound
    } else if pairp(ps) {
        let (sym_2, _ht, _ty) = xar_split_typed_item(head(ps));
        xar_compact_bind_params(tail(ps), xar_compact_bind_sym(sym_2, bound))
    } else if symbolp(ps) {
        xar_compact_bind_sym(ps, bound)
    } else {
        bound
    }
}

/// Recursively compact refinement predicates inside typed parameter declarations while leaving plain
/// parameters untouched.
pub fn xar_compact_params_list_ctx(ps: Val, bound: Val, stbl: Val, mod_ctx: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if pairp(ps) {
        let (sym_2, has_ty, ty, has_pred, pred) = xar_split_typed_param(head(ps));
        if al_truthy(&(has_pred)) {
            xar_compact_params_list_ctx(tail(ps), bound, stbl, mod_ctx, cons(vec![sym_2, ty, xar_compact_expr_ctx(pred, bound, stbl, mod_ctx)], acc))
        } else {
            xar_compact_params_list_ctx(tail(ps), bound, stbl, mod_ctx, cons(head(ps), acc))
        }
    } else {
        xar_rev_append(acc, ps)
    }
}

/// Add all destructured binder variables of an `mv-let`/`bind` form to the compact rewriter's shadow
/// set.
pub fn xar_compact_bind_var_list(vars: Val, bound: Val) -> Val {
    if vars.is_none() {
        bound
    } else if pairp(vars) {
        xar_compact_bind_var_list(tail(vars), xar_compact_bind_lhs(head(vars), bound))
    } else if symbolp(vars) {
        xar_compact_bind_sym(vars, bound)
    } else {
        bound
    }
}

/// Collect lexical binders introduced by a list of match sub-patterns for the compact rewriter.
pub fn xar_compact_pat_bind_list(pats: Val, bound: Val) -> Val {
    if pats.is_none() {
        bound
    } else if pairp(pats) {
        xar_compact_pat_bind_list(tail(pats), xar_compact_pat_bind(head(pats), bound))
    } else {
        xar_compact_pat_bind(pats, bound)
    }
}

/// Record bindings introduced by `(record (:k) (:k pat) (:k :opt pat [dflt]) (:k :default e) &open rest)` field specs.
// local
fn xar_compact_rec_pat_bind(fs: Val, bound: Val) -> Val {
    if (!pairp(fs)) {
        bound
    } else {
        let f = head(fs);
        xar_compact_rec_pat_bind(tail(fs), (if (pairp(f) && symbolp(head(f)) && (!head(f).is_none())) { {
            let ks = head(f).to_string();
            let is_kw = ((ks.len() > 1) && (al_at(ks, 0) == 58));
            let tail_2 = tail(f);
            let t0_low = if (pairp(tail_2) && symbolp(head(tail_2)) && (!head(tail_2).is_none())) {
                string_downcase(head(tail_2).to_string())
            } else {
                ""
            };
            if (al_truthy(&(is_kw)) && (tail_2.is_none() || (t0_low == ":default"))) {
                let pun = string_downcase((&ks[1..ks.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                if ((pun == "_") || (pun == "t") || (pun == "nil")) {
                    bound
                } else {
                    map_put(bound, pun, true)
                }
            } else if ((t0_low == ":opt") && pairp(tail(tail_2))) {
                xar_compact_pat_bind(head(tail(tail_2)), bound)
            } else if pairp(tail_2) {
                xar_compact_pat_bind(head(tail_2), bound)
            } else {
                bound
            }
        } } else { (if (symbolp(f) && (!f.is_none()) && (!(string_downcase(f.to_string()) == "&open"))) { xar_compact_pat_bind(f, bound) } else { bound }) }))
    }
}

/// Record variable symbols bound by a `match` pattern (skipping literals, quotes, `_`, `nil`, `t`) so
/// body rewrites respect shadowing.
pub fn xar_compact_pat_bind(pat: Val, bound: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
        bound
    } else if symbolp(pat) {
        let nm = pat.to_string();
        if ((nm == "_") || (nm == "nil") || (nm == "t")) {
            bound
        } else {
            map_put(bound, nm, true)
        }
    } else if (!pairp(pat)) {
        bound
    } else if (symbolp(head(pat)) &&
        (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
        bound
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("record"))) {
        xar_compact_rec_pat_bind(tail(pat), bound)
    } else if symbolp(head(pat)) {
        xar_compact_pat_bind_list(tail(pat), bound)
    } else {
        bound
    }
}

/// Apply semantics-preserving compact canonicalization to every expression in a list.
pub fn xar_compact_expr_list_ctx(xs: Val, bound: Val, stbl: Val, mod_ctx: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xar_compact_expr_list_ctx(tail(xs), bound, stbl, mod_ctx, cons(xar_compact_expr_ctx(head(xs), bound, stbl, mod_ctx), acc))
    }
}

/// Compact parallel `let`/`par-let` binding RHS expressions under the outer shadow set while
/// accumulating newly bound names.
pub fn xar_compact_let_bnds_ctx(bnds: Val, outer_bound: Val, cur_bound: Val, stbl: Val, mod_ctx: Val, acc: Val) -> Val {
    if bnds.is_none() {
        (reverse(acc), cur_bound)
    } else {
        let b = head(bnds);
        if (pairp(b) && pairp(tail(b))) {
            let lhs = head(b);
            let rhs2 = xar_compact_expr_ctx(head(tail(b)), outer_bound, stbl, mod_ctx);
            let nb = cons(lhs, cons(rhs2, tail(tail(b))));
            let nbound = xar_compact_bind_lhs(lhs, cur_bound);
            xar_compact_let_bnds_ctx(tail(bnds), outer_bound, nbound, stbl, mod_ctx, cons(nb, acc))
        } else {
            xar_compact_let_bnds_ctx(tail(bnds), outer_bound, xar_compact_bind_lhs(b, cur_bound), stbl, mod_ctx, cons(b, acc))
        }
    }
}

/// Compact sequential `let*` bindings, extending the lexical shadow set after each binding.
pub fn xar_compact_letstar_bnds_ctx(bnds: Val, bound: Val, stbl: Val, mod_ctx: Val, acc: Val) -> Val {
    if bnds.is_none() {
        (reverse(acc), bound)
    } else {
        let b = head(bnds);
        if (pairp(b) && pairp(tail(b))) {
            let lhs = head(b);
            let rhs2 = xar_compact_expr_ctx(head(tail(b)), bound, stbl, mod_ctx);
            let nb = cons(lhs, cons(rhs2, tail(tail(b))));
            let nbound = xar_compact_bind_lhs(lhs, bound);
            xar_compact_letstar_bnds_ctx(tail(bnds), nbound, stbl, mod_ctx, cons(nb, acc))
        } else {
            xar_compact_letstar_bnds_ctx(tail(bnds), xar_compact_bind_lhs(b, bound), stbl, mod_ctx, cons(b, acc))
        }
    }
}

/// Compact every test and body expression across all `(cond ...)` clauses.
pub fn xar_compact_cond_clauses_ctx(clauses: Val, bound: Val, stbl: Val, mod_ctx: Val, acc: Val) -> Val {
    if clauses.is_none() {
        reverse(acc)
    } else {
        let cl = head(clauses);
        if (pairp(cl) && al_truthy(&(xar_proper_list_p(cl)))) {
            xar_compact_cond_clauses_ctx(tail(clauses), bound, stbl, mod_ctx, cons(xar_compact_expr_list_ctx(cl, bound, stbl, mod_ctx, None), acc))
        } else {
            xar_compact_cond_clauses_ctx(tail(clauses), bound, stbl, mod_ctx, cons(cl, acc))
        }
    }
}

/// Compact `case` clause bodies while leaving the literal key patterns in clause heads untouched.
pub fn xar_compact_case_clauses_ctx(clauses: Val, bound: Val, stbl: Val, mod_ctx: Val, acc: Val) -> Val {
    if clauses.is_none() {
        reverse(acc)
    } else {
        let cl = head(clauses);
        if (pairp(cl) && al_truthy(&(xar_proper_list_p(cl)))) {
            let ncl = cons(head(cl), xar_compact_expr_list_ctx(tail(cl), bound, stbl, mod_ctx, None));
            xar_compact_case_clauses_ctx(tail(clauses), bound, stbl, mod_ctx, cons(ncl, acc))
        } else {
            xar_compact_case_clauses_ctx(tail(clauses), bound, stbl, mod_ctx, cons(cl, acc))
        }
    }
}

/// Compact `match` clause `:when` guards and bodies under each clause's pattern-extended shadow set.
pub fn xar_compact_match_clauses_ctx(clauses: Val, bound: Val, stbl: Val, mod_ctx: Val, acc: Val) -> Val {
    if clauses.is_none() {
        reverse(acc)
    } else {
        let cl = head(clauses);
        if (pairp(cl) && al_truthy(&(xar_proper_list_p(cl))) && pairp(tail(cl))) {
            let (pat, has_g, guard, body) = xar_split_match_clause(cl);
            let cbound = xar_compact_pat_bind(pat, bound);
            let body2 = xar_compact_expr_list_ctx(body, cbound, stbl, mod_ctx, None);
            let ncl = if al_truthy(&(has_g)) {
                cons(pat, cons(head(tail(cl)), cons(xar_compact_expr_ctx(guard, cbound, stbl, mod_ctx), body2)))
            } else {
                cons(pat, body2)
            };
            xar_compact_match_clauses_ctx(tail(clauses), bound, stbl, mod_ctx, cons(ncl, acc))
        } else {
            xar_compact_match_clauses_ctx(tail(clauses), bound, stbl, mod_ctx, cons(cl, acc))
        }
    }
}

/// Compact `recv-match` `:after` timeout clauses and pattern-guarded message clauses.
pub fn xar_compact_recv_clauses_ctx(clauses: Val, bound: Val, stbl: Val, mod_ctx: Val, acc: Val) -> Val {
    if clauses.is_none() {
        reverse(acc)
    } else {
        let cl = head(clauses);
        if (pairp(cl) && al_truthy(&(xar_proper_list_p(cl)))) {
            if (pairp(head(cl)) &&
                symbolp(head(head(cl))) &&
                (string_downcase(head(head(cl)).to_string()) == ":after")) {
                let a0 = head(cl);
                let na0 = if pairp(tail(a0)) {
                    cons(head(a0), cons(xar_compact_expr_ctx(head(tail(a0)), bound, stbl, mod_ctx), tail(tail(a0))))
                } else {
                    a0
                };
                let ncl = cons(na0, xar_compact_expr_list_ctx(tail(cl), bound, stbl, mod_ctx, None));
                xar_compact_recv_clauses_ctx(tail(clauses), bound, stbl, mod_ctx, cons(ncl, acc))
            } else {
                let (pat, has_g, guard, body) = xar_split_match_clause(cl);
                let cbound = xar_compact_pat_bind(pat, bound);
                let body2 = xar_compact_expr_list_ctx(body, cbound, stbl, mod_ctx, None);
                let ncl = if al_truthy(&(has_g)) {
                    cons(pat, cons(head(tail(cl)), cons(xar_compact_expr_ctx(guard, cbound, stbl, mod_ctx), body2)))
                } else {
                    cons(pat, body2)
                };
                xar_compact_recv_clauses_ctx(tail(clauses), bound, stbl, mod_ctx, cons(ncl, acc))
            }
        } else {
            xar_compact_recv_clauses_ctx(tail(clauses), bound, stbl, mod_ctx, cons(cl, acc))
        }
    }
}

/// Compact a function/lambda's optional return refinement predicate (with `result` bound and local
/// type parameters), capability/effect header, and body forms.
pub fn xar_compact_ret_rest_tp_ev(rest: Val, bound: Val, stbl: Val, tpset: Val, evset: Val, mod_ctx: Val) -> Val {
    let (has_ret, raw_ret, has_cap, cap_spec, reqs, ens, decs, body) = xar_split_defun_parts_ev(rest, evset);
    let after_ret_list = (if al_truthy(&(has_ret)) { {
        let r2 = tail(tail(rest));
        if al_truthy(&(has_cap)) {
            tail(r2)
        } else {
            r2
        }
    } } else { (if al_truthy(&(has_cap)) { tail(rest) } else { rest }) });
    let comp_rest = if (has_ret.is_none() && has_cap.is_none() && reqs.is_none() && ens.is_none() && decs.is_none()) {
        xar_compact_expr_list_ctx(rest, bound, stbl, mod_ctx, None)
    } else {
        xar_compact_expr_list_ctx(after_ret_list, bound, stbl, mod_ctx, None)
    };
    let with_cap = (if al_truthy(&(has_cap)) { cons(cap_spec, comp_rest) } else { comp_rest });
    if (!al_truthy(&(has_ret))) {
        with_cap
    } else {
        let (rbase, has_rp, rpred) = xar_split_ret_refinement_tp(raw_ret, stbl, tpset, mod_ctx);
        let nret = if al_truthy(&(has_rp)) {
            vec![rbase, xar_compact_expr_ctx(rpred, map_put(bound, "result", true), stbl, mod_ctx)]
        } else {
            raw_ret
        };
        cons(sym("->"), cons(nret, with_cap))
    }
}

/// Compact a function/lambda's optional return refinement predicate (with `result` bound and local
/// type parameters), static capability header, and body forms.
pub fn xar_compact_ret_rest_tp(rest: Val, bound: Val, stbl: Val, tpset: Val, mod_ctx: Val) -> Val {
    xar_compact_ret_rest_tp_ev(rest, bound, stbl, tpset, None, mod_ctx)
}

/// Compact a function/lambda's optional return refinement predicate (with `result` bound), capability
/// header, and body forms.
pub fn xar_compact_ret_rest_ctx(rest: Val, bound: Val, stbl: Val, mod_ctx: Val) -> Val {
    xar_compact_ret_rest_tp(rest, bound, stbl, None, mod_ctx)
}

/// Quasiquote depth-aware walker for AST compact rewriting (Sol-5):
/// never rewrites heads or keywords inside quasiquoted data; only rewrites active unquoted code at depth 1.
pub fn xar_compact_qq_ctx(expr: Val, depth: Val, bound: Val, stbl: Val, mod_ctx: Val) -> Val {
    if (!pairp(expr)) {
        expr
    } else if (symbolp(head(expr)) &&
        al_truthy(&(xar_proper_list_p(expr))) &&
        (xar_proper_list_len(expr) == 2)) {
        let hn = head(expr).to_string();
        if (hn == "quasiquote") {
            vec![head(expr), xar_compact_qq_ctx(head(tail(expr)), al_wrap((depth + 1)), bound, stbl, mod_ctx)]
        } else if ((hn == "unquote") || (hn == "unquote-splicing")) {
            if (depth == 1) {
                vec![head(expr), xar_compact_expr_ctx(head(tail(expr)), bound, stbl, mod_ctx)]
            } else {
                vec![head(expr), xar_compact_qq_ctx(head(tail(expr)), al_wrap((depth - 1)), bound, stbl, mod_ctx)]
            }
        } else {
            cons(
                xar_compact_qq_ctx(head(expr), depth, bound, stbl, mod_ctx),
                xar_compact_qq_ctx(tail(expr), depth, bound, stbl, mod_ctx)
            )
        }
    } else {
        cons(
            xar_compact_qq_ctx(head(expr), depth, bound, stbl, mod_ctx),
            xar_compact_qq_ctx(tail(expr), depth, bound, stbl, mod_ctx)
        )
    }
}

/// AST-level compact canonicalizer rewriting exact aliases (`mv-let`->`bind`, 0-arg `make-map`->`map`,
/// Strip any leading `mod/` prefix from a symbol name so qualified `lib/macros.aln` binders are recognized.
// local
fn xar_compact_base_name(s: String) -> String {
    let n = s.len();
    xar_compact_base_name_loop(s, al_wrap((n - 1)), n)
}

/// Tail-recursive backward scan for `/` in `xar-compact-base-name`.
// local
fn xar_compact_base_name_loop(s: String, i: i64, n: i64) -> String {
    if (i < 0) {
        s
    } else if (al_at(s, i) == 47) {
        (&s[al_wrap((i + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        xar_compact_base_name_loop(s, al_wrap((i - 1)), n)
    }
}

/// Rewrite `let-some` / `let-result` (both standard and 2-ctor forms) with sequential `let*` scoping.
// local
fn xar_compact_let_adt_ctx(hd: Val, args: Val, bound: Val, stbl: Val, mod_ctx: Val) -> Val {
    if (pairp(args) &&
        pairp(head(args)) &&
        pairp(head(head(args))) &&
        al_truthy(&(xar_proper_list_p(head(args))))) {
        let (bnds2, bound2) = xar_compact_letstar_bnds_ctx(head(args), bound, stbl, mod_ctx, None);
        cons(hd, cons(bnds2, xar_compact_expr_list_ctx(tail(args), bound2, stbl, mod_ctx, None)))
    } else if (pairp(args) && pairp(tail(args)) && al_truthy(&(xar_proper_list_p(head(tail(args)))))) {
        let (bnds2, bound2) = xar_compact_letstar_bnds_ctx(head(tail(args)), bound, stbl, mod_ctx, None);
        cons(
            hd,
            cons(
                head(args),
                cons(bnds2, xar_compact_expr_list_ctx(tail(tail(args)), bound2, stbl, mod_ctx, None))
            )
        )
    } else {
        cons(hd, xar_compact_expr_list_ctx(args, bound, stbl, mod_ctx, None))
    }
}

/// Compact single-binding `(x e)` or multi-binding `((x e) ((y T) e2) ...)` `if-some`/`when-some`/`if-let`/`when-let`.
// local
fn xar_compact_some_form_ctx(hd: Val, bhn: Val, args: Val, bound: Val, stbl: Val, mod_ctx: Val) -> Val {
    let bnds = head(args);
    let rest = tail(args);
    let is_if = ((bhn == "if-some") || (bhn == "if-let"));
    let (nbnds, bound2) = if (symbolp(head(bnds)) && pairp(tail(bnds))) {
    {
        let rhs2 = xar_compact_expr_ctx(head(tail(bnds)), bound, stbl, mod_ctx);
        (cons(head(bnds), cons(rhs2, tail(tail(bnds)))), xar_compact_bind_lhs(head(bnds), bound))
    }
} else {
    xar_compact_letstar_bnds_ctx(bnds, bound, stbl, mod_ctx, None)
};
    if (al_truthy(&(is_if)) && pairp(rest) && pairp(tail(rest))) {
        cons(
            hd,
            cons(
                nbnds,
                cons(
                    xar_compact_expr_ctx(head(rest), bound2, stbl, mod_ctx),
                    cons(
                        xar_compact_expr_ctx(head(tail(rest)), bound, stbl, mod_ctx),
                        xar_compact_expr_list_ctx(tail(tail(rest)), bound, stbl, mod_ctx, None)
                    )
                )
            )
        )
    } else {
        cons(hd, cons(nbnds, xar_compact_expr_list_ctx(rest, bound2, stbl, mod_ctx, None)))
    }
}

/// Canonicalize an expression AST by rewriting long-form builtins (`defun`->`def`, `mv-let`->`bind`,
/// `string-append`->`cat`, etc.) while respecting lexical shadowing.
pub fn xar_compact_expr_ctx(expr: Val, bound: Val, stbl: Val, mod_ctx: Val) -> Val {
    if ((!pairp(expr)) || (!al_truthy(&(xar_proper_list_p(expr))))) {
        expr
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if (!symbolp(hd)) {
            cons(
                xar_compact_expr_ctx(hd, bound, stbl, mod_ctx),
                xar_compact_expr_list_ctx(args, bound, stbl, mod_ctx, None)
            )
        } else {
            let hn = hd.to_string();
            let bhn = xar_compact_base_name(hn);
            if al_truthy(&(xar_str_eq2(hn, "quote", "__xa_vec_lit"))) {
                expr
            } else if ((hn == "quasiquote") && (xar_proper_list_len(args) == 1)) {
                vec![hd, xar_compact_qq_ctx(head(args), 1, bound, stbl, mod_ctx)]
            } else if (al_truthy(&(xar_str_eq2(hn, "mv-let", "bind"))) && pairp(args) && pairp(tail(args))) {
                let vars = head(args);
                let prod2 = xar_compact_expr_ctx(head(tail(args)), bound, stbl, mod_ctx);
                let bound2 = xar_compact_bind_var_list(vars, bound);
                let body2 = xar_compact_expr_list_ctx(tail(tail(args)), bound2, stbl, mod_ctx, None);
                cons(sym("bind"), cons(vars, cons(prod2, body2)))
            } else if (al_truthy(&(xar_str_eq2(hn, "let", "par-let"))) &&
                pairp(args) &&
                al_truthy(&(xar_proper_list_p(head(args))))) {
                let (bnds2, bound2) = xar_compact_let_bnds_ctx(head(args), bound, bound, stbl, mod_ctx, None);
                cons(
                    (if (hn == "par-let") { sym("par-let") } else { sym("let") }),
                    cons(bnds2, xar_compact_expr_list_ctx(tail(args), bound2, stbl, mod_ctx, None))
                )
            } else if (((hn == "let*") || (bhn == "let-ok") || (bhn == "and-let*")) &&
                pairp(args) &&
                al_truthy(&(xar_proper_list_p(head(args))))) {
                let (bnds2, bound2) = xar_compact_letstar_bnds_ctx(head(args), bound, stbl, mod_ctx, None);
                cons(hd, cons(bnds2, xar_compact_expr_list_ctx(tail(args), bound2, stbl, mod_ctx, None)))
            } else if ((bhn == "let-some") || (bhn == "let-result")) {
                xar_compact_let_adt_ctx(hd, args, bound, stbl, mod_ctx)
            } else if ((bhn == "do-with") &&
                pairp(args) &&
                pairp(tail(args)) &&
                al_truthy(&(xar_proper_list_p(head(tail(args)))))) {
                let bf2 = xar_compact_expr_ctx(head(args), bound, stbl, mod_ctx);
                let (bnds2, bound2) = xar_compact_letstar_bnds_ctx(head(tail(args)), bound, stbl, mod_ctx, None);
                cons(
                    hd,
                    cons(bf2, cons(bnds2, xar_compact_expr_list_ctx(tail(tail(args)), bound2, stbl, mod_ctx, None)))
                )
            } else if ((bhn == "as->") && pairp(args) && pairp(tail(args))) {
                let e2 = xar_compact_expr_ctx(head(args), bound, stbl, mod_ctx);
                let nm = head(tail(args));
                let bound2 = xar_compact_bind_lhs(nm, bound);
                cons(
                    hd,
                    cons(e2, cons(nm, xar_compact_expr_list_ctx(tail(tail(args)), bound2, stbl, mod_ctx, None)))
                )
            } else if ((hn == "lambda") && pairp(args)) {
                let params = head(args);
                let bound2 = xar_compact_bind_params(params, bound);
                let params2 = xar_compact_params_list_ctx(params, bound2, stbl, mod_ctx, None);
                let rest2 = xar_compact_ret_rest_ctx(tail(args), bound2, stbl, mod_ctx);
                cons(sym("lambda"), cons(params2, rest2))
            } else if (hn == "cond") {
                cons(sym("cond"), xar_compact_cond_clauses_ctx(args, bound, stbl, mod_ctx, None))
            } else if ((hn == "case") && pairp(args)) {
                cons(
                    sym("case"),
                    cons(
                        xar_compact_expr_ctx(head(args), bound, stbl, mod_ctx),
                        xar_compact_case_clauses_ctx(tail(args), bound, stbl, mod_ctx, None)
                    )
                )
            } else if ((hn == "match") && pairp(args)) {
                cons(
                    sym("match"),
                    cons(
                        xar_compact_expr_ctx(head(args), bound, stbl, mod_ctx),
                        xar_compact_match_clauses_ctx(tail(args), bound, stbl, mod_ctx, None)
                    )
                )
            } else if ((hn == "recv-match") && pairp(args)) {
                cons(sym("recv-match"), xar_compact_recv_clauses_ctx(args, bound, stbl, mod_ctx, None))
            } else if (((bhn == "if-some") || (bhn == "when-some") || (bhn == "if-let") || (bhn == "when-let")) &&
                pairp(args) &&
                pairp(head(args)) &&
                al_truthy(&(xar_proper_list_p(head(args))))) {
                xar_compact_some_form_ctx(hd, bhn, args, bound, stbl, mod_ctx)
            } else if (((hn == "if-match") || (hn == "when-match")) && pairp(args) && pairp(tail(args))) {
                let pat = head(args);
                let scrut2 = xar_compact_expr_ctx(head(tail(args)), bound, stbl, mod_ctx);
                let bound2 = xar_compact_pat_bind(pat, bound);
                let rest = tail(tail(args));
                if ((hn == "if-match") && pairp(rest) && pairp(tail(rest))) {
                    cons(
                        hd,
                        cons(
                            pat,
                            cons(
                                scrut2,
                                cons(
                                    xar_compact_expr_ctx(head(rest), bound2, stbl, mod_ctx),
                                    cons(
                                        xar_compact_expr_ctx(head(tail(rest)), bound, stbl, mod_ctx),
                                        xar_compact_expr_list_ctx(tail(tail(rest)), bound, stbl, mod_ctx, None)
                                    )
                                )
                            )
                        )
                    )
                } else {
                    cons(hd, cons(pat, cons(scrut2, xar_compact_expr_list_ctx(rest, bound2, stbl, mod_ctx, None))))
                }
            } else if ((hn == "pack-dyn") && pairp(args) && pairp(tail(args))) {
                cons(hd, cons(head(args), xar_compact_expr_list_ctx(tail(args), bound, stbl, mod_ctx, None)))
            } else if al_truthy(&(xar_str_eq2(hn, "with-arena", "->>"))) {
                cons(hd, xar_compact_expr_list_ctx(args, bound, stbl, mod_ctx, None))
            } else if ((hn == "make-map") && args.is_none()) {
                if (bound.contains_key("make-map") || bound.contains_key("map")) {
                    expr
                } else {
                    vec![sym("map")]
                }
            } else {
                let ren = (if bound.contains_key(hn) { None } else { xar_compact_rename_builtin(hn) });
                let nhd = (if ((!ren.is_none()) && (!bound.contains_key(ren.to_string()))) { ren } else { hd });
                cons(nhd, xar_compact_expr_list_ctx(args, bound, stbl, mod_ctx, None))
            }
        }
    }
}

/// Canonicalize top-level declarations (`defun`->`def`, `defun-local`->`def-`, `defstruct`->`struct`)
/// with top-level shadow bindings seeded in `top-bound`.
pub fn xar_compact_top_form_ctx_b(f: Val, top_bound: Val, stbl: Val, mod_ctx: Val) -> Val {
    if (!(pairp(f) && symbolp(head(f)) && al_truthy(&(xar_proper_list_p(f))))) {
        xar_compact_expr_ctx(f, top_bound, stbl, mod_ctx)
    } else {
        let hn = head(f).to_string();
        let flen = xar_proper_list_len(f);
        if (((hn == "defun") || (hn == "defun-local") || (hn == "def") || (hn == "def-")) &&
            (flen >= 3) &&
            al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) {
            let (_fsym, _fraw, tps0) = xar_split_fn_hdr(head(tail(f)));
            let (tps, evs) = xar_partition_tparams(tps0);
            let nhd = (if al_truthy(&(xar_str_eq2(hn, "defun", "def"))) { sym("def") } else { sym("def-") });
            let fname = head(tail(f));
            let tpset = (if tps.is_none() { None } else { xar_tparam_strs_to_set(tps, HashMap::new()) });
            let evset = (if evs.is_none() { None } else { xar_tparam_strs_to_set(evs, HashMap::new()) });
            let params = head(tail(tail(f)));
            let rest = tail(tail(tail(f)));
            let bound = xar_compact_bind_params(params, top_bound);
            let params2 = xar_compact_params_list_ctx(params, bound, stbl, mod_ctx, None);
            let rest2 = xar_compact_ret_rest_tp_ev(rest, bound, stbl, tpset, evset, mod_ctx);
            cons(nhd, cons(fname, cons(params2, rest2)))
        } else if al_truthy(&(xar_trait_form_p(f))) {
            f
        } else if al_truthy(&(xar_t15_assoc_p(f))) {
            f
        } else if (al_truthy(&(xar_impl_form_p(f))) && al_truthy(&(xar_impl_param_p(f)))) {
            cons(
                head(f),
                cons(
                    head(tail(f)),
                    cons(
                        head(tail(tail(f))),
                        xar_map_list(
                            tail(tail(tail(f))),
                            (|d| {
                                xar_compact_top_form_ctx_b(d, top_bound, stbl, mod_ctx)
                            })
                        )
                    )
                )
            )
        } else if al_truthy(&(xar_impl_form_p(f))) {
            cons(
                head(f),
                cons(
                    head(tail(f)),
                    xar_map_list(
                        tail(tail(f)),
                        (|d| {
                            xar_compact_top_form_ctx_b(d, top_bound, stbl, mod_ctx)
                        })
                    )
                )
            )
        } else if ((hn == "defmacro") && (flen >= 4) && symbolp(head(tail(f)))) {
            let params = head(tail(tail(f)));
            let body = tail(tail(tail(f)));
            let bound = xar_compact_bind_params(params, top_bound);
            cons(
                head(f),
                cons(head(tail(f)), cons(params, xar_compact_expr_list_ctx(body, bound, stbl, mod_ctx, None)))
            )
        } else if (al_truthy(&(xar_str_eq2(hn, "defstruct", "struct"))) &&
            (flen >= 2) &&
            (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
            cons(sym("struct"), tail(f))
        } else if ((hn == "data") &&
            (flen >= 2) &&
            (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
            f
        } else if ((hn == "type") &&
            (flen >= 3) &&
            (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))) {
            f
        } else if al_truthy(&(xar_t21a_newtype_form_p(f))) {
            f
        } else if al_truthy(&(xar_str_eq2(hn, "export", "import"))) {
            f
        } else if ((hn == "module") && (flen >= 2) && symbolp(head(tail(f)))) {
            let mpfx = string_downcase(head(tail(f)).to_string());
            cons(
                sym("module"),
                cons(
                    head(tail(f)),
                    xar_compact_forms_ctx_loop(tail(tail(f)), top_bound, stbl, xar_mod_ctx_empty(mpfx), None)
                )
            )
        } else {
            xar_compact_expr_ctx(f, top_bound, stbl, mod_ctx)
        }
    }
}

/// Canonicalize a top-level declaration without pre-seeded top-level shadow bindings.
pub fn xar_compact_top_form_ctx(f: Val, stbl: Val, mod_ctx: Val) -> Val {
    xar_compact_top_form_ctx_b(f, HashMap::new(), stbl, mod_ctx)
}

/// Inner loop for `xar-compact-forms-ctx` carrying top-level shadow bindings across forms.
pub fn xar_compact_forms_ctx_loop(forms: Val, top_bound: Val, stbl: Val, mod_ctx: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        let mctx2 = if (pairp(f) && symbolp(head(f)) && (head(f).to_string() == "import")) {
            xar_mod_ctx_apply_import(mod_ctx, f, stbl)
        } else {
            mod_ctx
        };
        xar_compact_forms_ctx_loop(tail(forms), top_bound, stbl, mctx2, cons(xar_compact_top_form_ctx_b(f, top_bound, stbl, mod_ctx), acc))
    }
}

/// Canonicalize a sequence of top-level forms while propagating `(import ...)` context and
/// top-level user definitions (`def`/`defmacro`/`data`/`struct`) for shadow-safe renaming.
pub fn xar_compact_forms_ctx(forms: Val, stbl: Val, mod_ctx: Val, acc: Val) -> Val {
    xar_compact_forms_ctx_loop(forms, xar_cs_collect_topfns(forms), stbl, mod_ctx, acc)
}

/// Tail-recursive flat formatter (handles strings with escapes, 'quote, #(vec), dotted pairs)
/// Split a cons chain into its reversed proper elements and dotted tail, stopping before
/// `__xa_vec_lit` tails.
pub fn xar_fmt_collect_list(cur: Val, acc: Val) -> Val {
    if (pairp(cur) && (!(symbolp(head(cur)) && al_eq(head(cur), sym("__xa_vec_lit"))))) {
        xar_fmt_collect_list(tail(cur), cons(head(cur), acc))
    } else {
        cons(acc, cur)
    }
}

/// Push reversed list elements separated by spaces onto the flat formatter's explicit work stack.
pub fn xar_fmt_push_rev_elems(relems: Val, stk: Val) -> Val {
    if relems.is_none() {
        stk
    } else {
        let nxt = tail(relems);
        let s1 = cons(cons(1, head(relems)), stk);
        let s2 = (if nxt.is_none() { s1 } else { cons(cons(0, " "), s1) });
        xar_fmt_push_rev_elems(nxt, s2)
    }
}

/// Tail-recursive stack machine serializing an S-expression onto a single line with escaped strings,
/// `'quote`, `#(vec)`, and dotted pairs.
pub fn xar_fmt_compact_flat_loop(stk: Val, out: Val) -> Val {
    if stk.is_none() {
        bytes_concat(reverse(out))
    } else {
        let top = head(stk);
        let rem = tail(stk);
        let tag = head(top);
        let item = tail(top);
        if (tag == 0) {
            xar_fmt_compact_flat_loop(rem, cons(item, out))
        } else if item.is_none() {
            xar_fmt_compact_flat_loop(rem, cons("nil", out))
        } else if al_eq(item, true) {
            xar_fmt_compact_flat_loop(rem, cons("t", out))
        } else if symbolp(item) {
            xar_fmt_compact_flat_loop(rem, cons(format_sexp(item), out))
        } else if numberp(item) {
            xar_fmt_compact_flat_loop(rem, cons(item.to_string(), out))
        } else if f64p(item) {
            xar_fmt_compact_flat_loop(rem, cons(item.to_string(), out))
        } else if stringp(item) {
            xar_fmt_compact_flat_loop(rem, cons(format_sexp(item), out))
        } else if vecp(item) {
            let relems = reverse(xar_vec_to_list(item));
            let s1 = cons(cons(0, ")"), rem);
            let s2 = xar_fmt_push_rev_elems(relems, s1);
            xar_fmt_compact_flat_loop(s2, cons("#(", out))
        } else if pairp(item) {
            if (symbolp(head(item)) &&
                al_eq(head(item), sym("quote")) &&
                pairp(tail(item)) &&
                tail(tail(item)).is_none()) {
                xar_fmt_compact_flat_loop(cons(cons(1, head(tail(item))), rem), cons("'", out))
            } else if (symbolp(head(item)) &&
                al_eq(head(item), sym("__xa_vec_lit")) &&
                al_truthy(&(xar_proper_list_p(tail(item))))) {
                let relems = reverse(tail(item));
                let s1 = cons(cons(0, ")"), rem);
                let s2 = xar_fmt_push_rev_elems(relems, s1);
                xar_fmt_compact_flat_loop(s2, cons("#(", out))
            } else if (symbolp(head(item)) &&
                (al_eq(head(item), sym("fn")) || al_eq(head(item), sym("function"))) &&
                pairp(tail(item)) &&
                head(tail(item)).is_none() &&
                pairp(tail(tail(item))) &&
                tail(tail(tail(item))).is_none()) {
                xar_fmt_compact_flat_loop(cons(
                    cons(0, concat("(", head(item).to_string(), " () ")),
                    cons(cons(1, head(tail(tail(item)))), cons(cons(0, ")"), rem))
                ), out)
            } else if (symbolp(head(item)) &&
                (al_eq(head(item), sym("fn")) || al_eq(head(item), sym("function"))) &&
                (xar_proper_list_len(item) == 4) &&
                al_truthy(&(xar_eff_spec_valid_p(nth(3, item)))) &&
                (head(tail(item)).is_none() || (nth(3, item)).is_none())) {
                let pitem = head(tail(item));
                let ritem = nth(2, item);
                let eitem = nth(3, item);
                let s_end = if eitem.is_none() {
                    cons(cons(0, " ())"), rem)
                } else {
                    cons(cons(0, " "), cons(cons(1, eitem), cons(cons(0, ")"), rem)))
                };
                let s_ret = cons(cons(0, " "), cons(cons(1, ritem), s_end));
                let s_par = if pitem.is_none() {
                    cons(cons(0, concat("(", head(item).to_string(), " ()")), s_ret)
                } else {
                    cons(cons(0, concat("(", head(item).to_string(), " ")), cons(cons(1, pitem), s_ret))
                };
                xar_fmt_compact_flat_loop(s_par, out)
            } else {
                let col = xar_fmt_collect_list(item, None);
                let relems = head(col);
                let tail_2 = tail(col);
                let s1 = cons(cons(0, ")"), rem);
                let s2 = (if tail_2.is_none() { s1 } else { cons(cons(0, " . "), cons(cons(1, tail_2), s1)) });
                let s3 = xar_fmt_push_rev_elems(relems, s2);
                xar_fmt_compact_flat_loop(s3, cons("(", out))
            }
        } else {
            xar_fmt_compact_flat_loop(rem, cons(format_sexp(item), out))
        }
    }
}

/// Format an S-expression as a single flat canonical line.
pub fn xar_fmt_compact_flat(val: Val) -> Val {
    xar_fmt_compact_flat_loop(vec![cons(1, val)], None)
}

/// Prevent single-line collapsing when an empty parameter/binding list (`nil`) must print as `()` via
/// multi-line formatting.
pub fn xar_fmt_compact_has_empty_bindlist_p(node: Val) -> Val {
    if (pairp(node) && symbolp(head(node))) {
        let hn = head(node).to_string();
        if ((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) {
            (pairp(tail(node)) && (pairp(tail(tail(node))) && head(tail(tail(node))).is_none()))
        } else if ((hn == "lambda") ||
            (hn == "let") ||
            (hn == "par-let") ||
            (hn == "let*") ||
            (hn == "bind") ||
            (hn == "mv-let")) {
            (pairp(tail(node)) && head(tail(node)).is_none())
        } else {
            None
        }
    } else {
        None
    }
}

/// Format a parameter or binder list, printing empty `nil` as `()` instead of `nil`.
pub fn xar_fmt_compact_params(ps: Val) -> Val {
    if ps.is_none() {
        "()"
    } else {
        xar_fmt_compact_flat(ps)
    }
}

/// Format a sequence of indented child forms separated by a precomputed newline-and-padding string.
pub fn xar_fmt_compact_items(items: Val, col: Val, sep: Val, acc: Val) -> Val {
    if items.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let s = xar_fmt_compact_node(head(items), col);
        xar_fmt_compact_items(tail(items), col, sep, cons(s, cons(sep, acc)))
    }
}

/// Pretty-print a `let`/`let*` binding pair on one line if it fits within column limits, or break
/// before its RHS.
pub fn xar_fmt_compact_binding(b: Val, bcol: Val) -> Val {
    let bflat = xar_fmt_compact_flat(b);
    if ((bflat.len() <= 72) && (al_wrap((bcol + bflat.len())) <= 96)) {
        bflat
    } else if (pairp(b) && al_truthy(&(xar_proper_list_p(b))) && (xar_proper_list_len(b) == 2)) {
        let lhs_s = xar_fmt_compact_flat(head(b));
        let rhs = head(tail(b));
        let rhs_col = al_wrap((bcol + al_wrap((lhs_s.len() + 2))));
        if (rhs_col <= 60) {
            concat("(", lhs_s, " ", xar_fmt_compact_node(rhs, rhs_col), ")")
        } else {
            concat("(", lhs_s, "\n", xar_spaces_loop(al_wrap((bcol + 2)), None), xar_fmt_compact_node(rhs, al_wrap((bcol + 2))), ")")
        }
    } else {
        bflat
    }
}

/// Pretty-print a `let`/`let*` binding list with each binding aligned at the opening binding column.
pub fn xar_fmt_compact_bindings(bnds: Val, bcol: Val, first: Val, acc: Val) -> Val {
    if bnds.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let bs = xar_fmt_compact_binding(head(bnds), bcol);
        let pfx = (if al_truthy(&(first)) { "" } else { concat("\n", xar_spaces_loop(bcol, None)) });
        xar_fmt_compact_bindings(tail(bnds), bcol, None, cons(bs, cons(pfx, acc)))
    }
}

/// Pretty-print a `cond`/`case`/`match` clause flat when short, or with indented body lines when long.
pub fn xar_fmt_compact_clause(cl: Val, col: Val) -> Val {
    let cflat = xar_fmt_compact_flat(cl);
    if ((cflat.len() <= 72) && (al_wrap((col + cflat.len())) <= 96)) {
        cflat
    } else if (pairp(cl) && al_truthy(&(xar_proper_list_p(cl)))) {
        let head_s = xar_fmt_compact_node(head(cl), al_wrap((col + 1)));
        let sep = concat("\n", xar_spaces_loop(al_wrap((col + 2)), None));
        let body_s = xar_fmt_compact_items(tail(cl), al_wrap((col + 2)), sep, None);
        concat("(", head_s, body_s, ")")
    } else {
        cflat
    }
}

/// Pretty-print a sequence of `cond`/`case`/`match` clauses separated by a newline and indentation.
pub fn xar_fmt_compact_clauses(clauses: Val, col: Val, sep: Val, acc: Val) -> Val {
    if clauses.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let cs = xar_fmt_compact_clause(head(clauses), col);
        xar_fmt_compact_clauses(tail(clauses), col, sep, cons(cs, cons(sep, acc)))
    }
}

/// Pretty-print `def`/`def-`/`defun`/`lambda` keeping name, params, optional `-> RetType`, and
/// capability/effect spec on the header line.
pub fn xar_fmt_compact_defun(hn: Val, node: Val, col: Val) -> Val {
    let is_lam = (hn == "lambda");
    let evset = if ((!al_truthy(&(is_lam))) && al_truthy(&(xar_fn_hdr_p(head(tail(node)))))) {
        {
            let (_fs, _fr, tps0) = xar_split_fn_hdr(head(tail(node)));
            let (_vt, evs) = xar_partition_tparams(tps0);
            if evs.is_none() {
                None
            } else {
                xar_tparam_strs_to_set(evs, HashMap::new())
            }
        }
    } else {
        None
    };
    let params = (if al_truthy(&(is_lam)) { head(tail(node)) } else { head(tail(tail(node))) });
    let pstr = xar_fmt_compact_params(params);
    let hdr0 = if al_truthy(&(is_lam)) {
        concat("(lambda ", pstr)
    } else {
        concat("(", hn, " ", xar_fmt_compact_flat(head(tail(node))), " ", pstr)
    };
    let rest = (if al_truthy(&(is_lam)) { tail(tail(node)) } else { tail(tail(tail(node))) });
    let has_ret = (
        pairp(rest) &&
        (
            symbolp(head(rest)) &&
            (al_eq(head(rest), sym("->")) && (pairp(tail(rest)) && pairp(tail(tail(rest)))))
        )
    );
    let hdr1 = if al_truthy(&(has_ret)) {
        concat(hdr0, " -> ", xar_fmt_compact_flat(head(tail(rest))))
    } else {
        hdr0
    };
    let rest1 = (if al_truthy(&(has_ret)) { tail(tail(rest)) } else { rest });
    let has_cap = if pairp(rest1) {
        if al_truthy(&(al_or(xar_cap_spec_valid_ev_p(head(rest1), evset), || xar_t18b_eff_arg_p(head(rest1))))) {
            pairp(tail(rest1))
        } else {
            None
        }
    } else {
        None
    };
    let hdr = if al_truthy(&(has_cap)) {
        concat(hdr1, " ", xar_fmt_compact_flat(head(rest1)))
    } else {
        hdr1
    };
    let body = (if al_truthy(&(has_cap)) { tail(rest1) } else { rest1 });
    let bcol = al_wrap((col + 2));
    let sep = concat("\n", xar_spaces_loop(bcol, None));
    concat(hdr, xar_fmt_compact_items(body, bcol, sep, None), ")")
}

/// Pretty-print `let`/`par-let`/`let*` with column-aligned bindings and 2-space indented body forms.
pub fn xar_fmt_compact_let(hn: Val, node: Val, col: Val) -> Val {
    let bnds = head(tail(node));
    let body = tail(tail(node));
    let bcol = al_wrap((col + (if (hn == "let") { 6 } else { (if (hn == "let*") { 7 } else { 10 }) })));
    let bnds_s = if bnds.is_none() {
        "()"
    } else {
        concat("(", xar_fmt_compact_bindings(bnds, bcol, true, None), ")")
    };
    let body_col = al_wrap((col + 2));
    let sep = concat("\n", xar_spaces_loop(body_col, None));
    concat("(", hn, " ", bnds_s, xar_fmt_compact_items(body, body_col, sep, None), ")")
}

/// Pretty-print `bind`/`mv-let`, keeping short producer expressions on the header line and wrapping
/// long ones.
pub fn xar_fmt_compact_bind(hn: Val, node: Val, col: Val) -> Val {
    let vars_s = xar_fmt_compact_params(head(tail(node)));
    let prod = head(tail(tail(node)));
    let body = tail(tail(tail(node)));
    let pflat = xar_fmt_compact_flat(prod);
    let bcol = al_wrap((col + 2));
    let sep = concat("\n", xar_spaces_loop(bcol, None));
    let pfx_len = al_wrap((hn.len() + al_wrap((vars_s.len() + 3))));
    let prod_s = if ((pflat.len() <= 64) && (al_wrap((col + al_wrap((pfx_len + pflat.len())))) <= 96)) {
        concat(" ", pflat)
    } else {
        concat(sep, xar_fmt_compact_node(prod, bcol))
    };
    concat("(", hn, " ", vars_s, prod_s, xar_fmt_compact_items(body, bcol, sep, None), ")")
}

/// Pretty-print `(if test then else)` with the test on the header line and branches indented by 2
/// spaces.
pub fn xar_fmt_compact_if(node: Val, col: Val) -> Val {
    let tst = head(tail(node));
    let thn = head(tail(tail(node)));
    let els_rest = tail(tail(tail(node)));
    let tflat = xar_fmt_compact_flat(tst);
    let tst_s = if (al_wrap((col + al_wrap((4 + tflat.len())))) <= 88) {
        tflat
    } else {
        xar_fmt_compact_node(tst, al_wrap((col + 4)))
    };
    let bcol = al_wrap((col + 2));
    let sep = concat("\n", xar_spaces_loop(bcol, None));
    let thn_s = concat(sep, xar_fmt_compact_node(thn, bcol));
    let els_s = (if els_rest.is_none() { "" } else { concat(sep, xar_fmt_compact_node(head(els_rest), bcol)) });
    concat("(if ", tst_s, thn_s, els_s, ")")
}

/// Break a `trait` or `impl` across lines while keeping its header flat on the first line: the trait
/// header with any `:super` operand, or the impl header with a parameterized impl's constraint list.
pub fn xar_fmt_compact_trait_impl(node: Val, col: Val) -> String {
    let is_trait = (head(node).to_string() == "trait");
    let nhead = (if (al_truthy(&(is_trait)) &&
        pairp(tail(tail(node))) &&
        symbolp(head(tail(tail(node)))) &&
        (string_downcase(head(tail(tail(node))).to_string()) == ":super") &&
        pairp(tail(tail(tail(node))))) { 4 } else { (if ((!al_truthy(&(is_trait))) && al_truthy(&(xar_impl_param_p(node)))) { 3 } else { 2 }) });
    let bcol = al_wrap((col + 2));
    let sep = concat("\n", xar_spaces_loop(bcol, None));
    concat("(", string_join(
        xar_map_list(
            xar_take_n(node, nhead, None),
            (|x| {
                xar_fmt_compact_flat(x)
            })
        ),
        " "
    ), xar_fmt_compact_items(xar_drop_n(node, nhead), bcol, sep, None), ")")
}

/// List remaining after dropping the first `n` elements.
// local
fn xar_drop_n(xs: Val, n: i64) -> Val {
    if ((n <= 0) || (!pairp(xs))) {
        xs
    } else {
        xar_drop_n(tail(xs), al_wrap((n - 1)))
    }
}

/// First `n` elements of a list, in order.
// local
fn xar_take_n(xs: Val, n: i64, acc: Val) -> Val {
    if ((n <= 0) || (!pairp(xs))) {
        reverse(acc)
    } else {
        xar_take_n(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))
    }
}

/// Pretty-print any compact S-expression node, keeping forms under 72 chars (and column 96) flat and
/// breaking special forms idiomatically.
pub fn xar_fmt_compact_node(node: Val, col: Val) -> Val {
    if ((!pairp(node)) || (!al_truthy(&(xar_proper_list_p(node))))) {
        xar_fmt_compact_flat(node)
    } else {
        let hd = head(node);
        if (symbolp(hd) &&
            ((al_eq(hd, sym("quote")) && pairp(tail(node)) && tail(tail(node)).is_none()) ||
                al_eq(hd, sym("__xa_vec_lit")))) {
            xar_fmt_compact_flat(node)
        } else {
            let flat = xar_fmt_compact_flat(node);
            let flen = flat.len();
            let short_ok = (
                (flen <= 72) &&
                ((al_wrap((col + flen)) <= 96) && (!al_truthy(&(xar_fmt_compact_has_empty_bindlist_p(node)))))
            );
            if al_truthy(&(short_ok)) {
                flat
            } else if symbolp(hd) {
                let hn = hd.to_string();
                let len_2 = xar_proper_list_len(node);
                if (((hn == "def") || (hn == "def-") || (hn == "defun") || (hn == "defun-local")) && (len_2 >= 3)) {
                    xar_fmt_compact_defun(hn, node, col)
                } else if ((hn == "lambda") && (len_2 >= 2)) {
                    xar_fmt_compact_defun(hn, node, col)
                } else if (((hn == "struct") || (hn == "defstruct") || (hn == "data") || (hn == "type")) && (len_2 >= 2)) {
                    let bcol = al_wrap((col + 2));
                    let sep = concat("\n", xar_spaces_loop(bcol, None));
                    concat("(", hn, " ", xar_fmt_compact_flat(head(tail(node))), xar_fmt_compact_items(tail(tail(node)), bcol, sep, None), ")")
                } else if (((hn == "trait") && al_truthy(&(xar_trait_form_p(node)))) ||
                    ((hn == "impl") && al_truthy(&(xar_impl_form_p(node))))) {
                    xar_fmt_compact_trait_impl(node, col)
                } else if al_truthy(&(xar_t15_record_p(node))) {
                    let bcol = al_wrap((col + 2));
                    let sep = concat("\n", xar_spaces_loop(bcol, None));
                    concat("(", hn, xar_t15_compact_record_items(tail(node), bcol, sep, None), ")")
                } else if (al_truthy(&(xar_str_eq2(hn, "fn", "function"))) &&
                    (((len_2 == 3) && head(tail(node)).is_none()) ||
                        ((len_2 == 4) &&
                            al_truthy(&(xar_eff_spec_valid_p(nth(3, node)))) &&
                            (head(tail(node)).is_none() || (nth(3, node)).is_none())))) {
                    let bcol = al_wrap((col + 2));
                    let sep = concat("\n", xar_spaces_loop(bcol, None));
                    let p_s = if head(tail(node)).is_none() {
                        " ()"
                    } else {
                        concat(sep, xar_fmt_compact_node(head(tail(node)), bcol))
                    };
                    let r_s = xar_fmt_compact_node(nth(2, node), bcol);
                    let e_s = if (len_2 == 4) {
                        concat(sep, (if (nth(3, node)).is_none() { "()" } else { xar_fmt_compact_node(nth(3, node), bcol) }))
                    } else {
                        ""
                    };
                    concat("(", hn, p_s, sep, r_s, e_s, ")")
                } else if (((hn == "let") || (hn == "par-let") || (hn == "let*")) &&
                    (len_2 >= 2) &&
                    al_truthy(&(xar_proper_list_p(head(tail(node)))))) {
                    xar_fmt_compact_let(hn, node, col)
                } else if (al_truthy(&(xar_str_eq2(hn, "bind", "mv-let"))) && (len_2 >= 3)) {
                    xar_fmt_compact_bind(hn, node, col)
                } else if ((hn == "if") && ((len_2 == 3) || (len_2 == 4))) {
                    xar_fmt_compact_if(node, col)
                } else if (hn == "cond") {
                    let bcol = al_wrap((col + 2));
                    let sep = concat("\n", xar_spaces_loop(bcol, None));
                    concat("(cond", xar_fmt_compact_clauses(tail(node), bcol, sep, None), ")")
                } else if (al_truthy(&(xar_str_eq2(hn, "case", "match"))) && (len_2 >= 2)) {
                    let scrut = head(tail(node));
                    let sflat = xar_fmt_compact_flat(scrut);
                    let scol = al_wrap((col + al_wrap((hn.len() + 2))));
                    let scrut_s = (if (al_wrap((scol + sflat.len())) <= 88) { sflat } else { xar_fmt_compact_node(scrut, scol) });
                    let bcol = al_wrap((col + 2));
                    let sep = concat("\n", xar_spaces_loop(bcol, None));
                    concat("(", hn, " ", scrut_s, xar_fmt_compact_clauses(tail(tail(node)), bcol, sep, None), ")")
                } else if (hn == "progn") {
                    let bcol = al_wrap((col + 2));
                    let sep = concat("\n", xar_spaces_loop(bcol, None));
                    concat("(progn", xar_fmt_compact_items(tail(node), bcol, sep, None), ")")
                } else if (hn == "with-arena") {
                    let bcol = al_wrap((col + 2));
                    let sep = concat("\n", xar_spaces_loop(bcol, None));
                    concat("(with-arena", xar_fmt_compact_items(tail(node), bcol, sep, None), ")")
                } else if ((hn == "recv-match") && (len_2 >= 1)) {
                    let bcol = al_wrap((col + 2));
                    let sep = concat("\n", xar_spaces_loop(bcol, None));
                    concat("(recv-match", xar_fmt_compact_clauses(tail(node), bcol, sep, None), ")")
                } else if ((hn == "module") && (len_2 >= 2)) {
                    let bcol = al_wrap((col + 2));
                    let sep = concat("\n", xar_spaces_loop(bcol, None));
                    concat("(module ", xar_fmt_compact_flat(head(tail(node))), xar_fmt_compact_items(tail(tail(node)), bcol, sep, None), ")")
                } else {
                    let args = tail(node);
                    let bcol = al_wrap((col + 2));
                    let sep = concat("\n", xar_spaces_loop(bcol, None));
                    if args.is_none() {
                        concat("(", hn, ")")
                    } else {
                        let a0flat = xar_fmt_compact_flat(head(args));
                        if (pairp(tail(args)) &&
                            (a0flat.len() <= 44) &&
                            (al_wrap((col + al_wrap((hn.len() + al_wrap((2 + a0flat.len())))))) <= 76)) {
                            concat("(", hn, " ", a0flat, xar_fmt_compact_items(tail(args), bcol, sep, None), ")")
                        } else {
                            concat("(", hn, xar_fmt_compact_items(args, bcol, sep, None), ")")
                        }
                    }
                }
            } else {
                let hd_s = xar_fmt_compact_node(hd, al_wrap((col + 1)));
                let bcol = al_wrap((col + 2));
                let sep = concat("\n", xar_spaces_loop(bcol, None));
                concat("(", hd_s, xar_fmt_compact_items(tail(node), bcol, sep, None), ")")
            }
        }
    }
}

/// Pretty-print all compacted top-level forms separated by blank lines with optional `; Alien:` source
/// annotations.
pub fn xar_fmt_compact_top_loop(raw_forms: Val, cmp_forms: Val, annotate: Val, acc: Val) -> Val {
    if cmp_forms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let rf = head(raw_forms);
        let cf = head(cmp_forms);
        let ann = (if al_truthy(&(annotate)) { xar_annotate_line(rf, "compact") } else { "" });
        let code = xar_fmt_compact_node(cf, 0);
        let tail_2 = (if tail(cmp_forms).is_none() { "\n" } else { "\n\n" });
        xar_fmt_compact_top_loop(tail(raw_forms), tail(cmp_forms), annotate, cons(tail_2, cons(code, cons(ann, acc))))
    }
}

/// Run AST-based compact canonicalization and pretty-printing (used when comments/layout do not need
/// to be preserved).
pub fn xar_render_compact(forms: Val, _path: Val, opts: Val) -> Val {
    let stats = xar_prescan(forms);
    let df = al_at(stats, 0);
    let st = al_at(stats, 1);
    let ef = al_at(stats, 2);
    let annotate = (if opts.is_none() { None } else { opts.get("annotate") });
    let cforms = xar_compact_forms_ctx(forms, al_at(stats, 7), HashMap::new(), None);
    let out = xar_fmt_compact_top_loop(forms, cforms, annotate, None);
    let lines = xar_count_lines(out);
    (out, df, st, ef, lines)
}

/// Source-preserving, comment-preserving, indentation-preserving lexical-scope-aware rewriter
/// Map exact 1:1 long builtin names to their short Alien aliases as strings for in-place source
/// rewriting.
pub fn xar_cs_rename_builtin(hn: Val) -> Val {
    if (hn == "string-append") {
        "cat"
    } else if (hn == "substring") {
        "sub"
    } else if (hn == "map-get") {
        "get"
    } else if (hn == "map-get-or") {
        "get-or"
    } else if (hn == "map-has") {
        "has"
    } else if (hn == "map-del") {
        "del"
    } else {
        None
    }
}

/// Collect top-level and inline-module user function names so the source rewriter never renames
/// shadowed builtins.
/// Record generated struct accessor (`S-field`) and updater (`S-with-field`) names in the top-level shadow map.
pub fn xar_cs_add_struct_fields(sn: Val, fnames: Val, acc: Val) -> Val {
    if fnames.is_none() {
        acc
    } else {
        let fn_ = string_downcase(head(fnames).to_string());
        xar_cs_add_struct_fields(sn, tail(fnames), map_put(map_put(acc, concat(sn, "-", fn_), true), concat(sn, "-with-", fn_), true))
    }
}

/// Record generated data variant field accessor (`V-field`) names in the top-level shadow map.
pub fn xar_cs_add_data_fields(vn: Val, fnames: Val, acc: Val) -> Val {
    if fnames.is_none() {
        acc
    } else {
        let fn_ = string_downcase(head(fnames).to_string());
        xar_cs_add_data_fields(vn, tail(fnames), map_put(acc, concat(vn, "-", fn_), true))
    }
}

/// Record generated data constructor, predicate (`V-p`), and field accessor names in the top-level shadow map.
pub fn xar_cs_add_data_variants(vs: Val, acc: Val) -> Val {
    if (!pairp(vs)) {
        acc
    } else {
        let v = head(vs);
        if symbolp(v) {
            let vn = string_downcase(v.to_string());
            xar_cs_add_data_variants(tail(vs), map_put(map_put(acc, vn, true), concat(vn, "-p"), true))
        } else if (pairp(v) && symbolp(head(v))) {
            let vn = string_downcase(head(v).to_string());
            let __th_1 = true;
            let __th_2 = map_put(map_put(acc, vn, true), concat(vn, "-p"), __th_1);
            let __th_3 = xar_cs_add_data_fields(vn, xar_field_names_loop(tail(v), None), __th_2);
            xar_cs_add_data_variants(tail(vs), __th_3)
        } else {
            xar_cs_add_data_variants(tail(vs), acc)
        }
    }
}

/// Record a list of imported symbol names in the top-level shadow map.
pub fn xar_cs_add_sym_list(syms: Val, acc: Val) -> Val {
    if (!pairp(syms)) {
        acc
    } else {
        let s = head(syms);
        xar_cs_add_sym_list(tail(syms), (if symbolp(s) { map_put(acc, string_downcase(s.to_string()), true) } else { acc }))
    }
}

/// Record a trait's method names as user definitions, so the compact rewriter never canonicalizes a
/// trait method that happens to share a name with a builtin alias.
pub fn xar_cs_add_trait_methods(ms: Val, acc: Val) -> Val {
    if ms.is_none() {
        acc
    } else {
        xar_cs_add_trait_methods(tail(ms), map_put(acc, string_downcase(head(head(ms)).to_string()), true))
    }
}

/// Record an impl's member names as user definitions for the same reason.
pub fn xar_cs_add_impl_members(ds: Val, acc: Val) -> Val {
    if ds.is_none() {
        acc
    } else {
        xar_cs_add_impl_members(tail(ds), map_put(acc, string_downcase(xar_impl_member_name(head(ds))), true))
    }
}

/// Collect all top-level and module-nested definition, macro, struct, data, and `:only`-imported names that shadow builtin aliases.
pub fn xar_cs_collect_topfns_loop(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (pairp(f) && symbolp(head(f))) {
            if ((al_eq(head(f), sym("defun")) ||
                    al_eq(head(f), sym("def")) ||
                    al_eq(head(f), sym("defun-local")) ||
                    al_eq(head(f), sym("def-"))) &&
                pairp(tail(f)) &&
                al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) {
                let (_fsym, fraw, _tps) = xar_split_fn_hdr(head(tail(f)));
                xar_cs_collect_topfns_loop(rem, map_put(acc, string_downcase(fraw), true))
            } else if (al_eq(head(f), sym("defmacro")) && pairp(tail(f)) && symbolp(head(tail(f)))) {
                xar_cs_collect_topfns_loop(rem, map_put(acc, string_downcase(head(tail(f)).to_string()), true))
            } else if ((al_eq(head(f), sym("struct")) || al_eq(head(f), sym("defstruct"))) && pairp(tail(f))) {
                let (_ssym, sraw, _tps) = xar_split_type_hdr(head(tail(f)));
                if (sraw.len() == 0) {
                    xar_cs_collect_topfns_loop(rem, acc)
                } else {
                    let sn = string_downcase(sraw);
                    let a1 = map_put(map_put(map_put(acc, concat("make-", sn), true), concat(sn, "-p"), true), concat(sn, "?"), true);
                    let fnames = xar_field_names_loop(xar_struct_fields(f, None), None);
                    let a2 = xar_cs_add_struct_fields(sn, fnames, a1);
                    xar_cs_collect_topfns_loop(rem, a2)
                }
            } else if al_truthy(&(xar_t21a_newtype_form_p(f))) {
                xar_cs_collect_topfns_loop(rem, xar_t21a_compact_add_topfns(f, acc))
            } else if (al_eq(head(f), sym("data")) && pairp(tail(f))) {
                let (_dsym, draw, _tps) = xar_split_type_hdr(head(tail(f)));
                if (draw.len() == 0) {
                    xar_cs_collect_topfns_loop(rem, acc)
                } else {
                    let dn = string_downcase(draw);
                    let __th_1 = true;
                    let __th_2 = map_put(acc, concat(dn, "-p"), __th_1);
                    let __th_3 = xar_cs_add_data_variants(tail(tail(f)), __th_2);
                    xar_cs_collect_topfns_loop(rem, __th_3)
                }
            } else if (al_eq(head(f), sym("import")) && pairp(tail(f))) {
                let (has_al, _alias, has_on, onlys) = xar_parse_import_opts(tail(tail(f)), None, None, None, None);
                let a1 = if ((!al_truthy(&(has_al))) && al_truthy(&(has_on)) && pairp(onlys)) {
                    xar_cs_add_sym_list(onlys, acc)
                } else {
                    acc
                };
                xar_cs_collect_topfns_loop(rem, a1)
            } else if (al_eq(head(f), sym("module")) && pairp(tail(f)) && pairp(tail(tail(f)))) {
                xar_cs_collect_topfns_loop(rem, xar_cs_collect_topfns_loop(tail(tail(f)), acc))
            } else if al_truthy(&(xar_trait_form_p(f))) {
                xar_cs_collect_topfns_loop(rem, xar_cs_add_trait_methods(xar_trait_methods(f), acc))
            } else if al_truthy(&(xar_impl_form_p(f))) {
                xar_cs_collect_topfns_loop(rem, xar_cs_collect_topfns_loop(xar_impl_members(f), xar_cs_add_impl_members(xar_impl_members(f), acc)))
            } else {
                xar_cs_collect_topfns_loop(rem, acc)
            }
        } else {
            xar_cs_collect_topfns_loop(rem, acc)
        }
    }
}

/// Build the set of user-defined top-level function names for shadowing checks in the
/// source-preserving compact rewriter.
pub fn xar_cs_collect_topfns(forms: Val) -> Val {
    xar_cs_collect_topfns_loop(forms, HashMap::new())
}

/// Advance past a backslash-escaped string literal during raw-source compact rewriting.
pub fn xar_cs_skip_str_esc(s: Val, idx: Val, n: Val) -> Val {
    if (idx >= n) {
        n
    } else {
        let cc = al_at(s, idx);
        if (cc == 34) {
            al_wrap((idx + 1))
        } else if ((cc == 92) && (al_wrap((idx + 1)) < n)) {
            xar_cs_skip_str_esc(s, al_wrap((idx + 2)), n)
        } else {
            xar_cs_skip_str_esc(s, al_wrap((idx + 1)), n)
        }
    }
}

/// Skip over a string literal verbatim so comments and text inside strings are never rewritten.
pub fn xar_cs_skip_str(s: Val, start: Val, n: Val) -> Val {
    let q = bytes_find_byte(s, start, 34);
    if (q < 0) {
        n
    } else {
        let bs = xar_find_bs_before(s, start, q);
        if (bs < 0) {
            al_wrap((q + 1))
        } else {
            xar_cs_skip_str_esc(s, bs, n)
        }
    }
}

/// Decode a |...| pipe-escaped symbol token using Alien's One Reader rules (\n, \t, \r, \x -> x)
pub fn xar_cs_bar_name_loop(s: Val, i: Val, end: Val, acc: Val) -> Val {
    if (i >= end) {
        bytes_concat(reverse(acc))
    } else if ((al_at(s, i) == 92) && (al_wrap((i + 1)) < end)) {
        let e = al_at(s, al_wrap((i + 1)));
        xar_cs_bar_name_loop(s, al_wrap((i + 2)), end, cons(
            (if (e == 110) { "\n" } else { (if (e == 116) { "\t" } else { (if (e == 114) { "\r" } else { (&s[al_wrap((i + 1))..al_wrap((i + 2))] /* approximate: byte-string sub, panics off a UTF-8 boundary */) }) }) }),
            acc
        ))
    } else {
        xar_cs_bar_name_loop(s, al_wrap((i + 1)), end, cons((&s[i..al_wrap((i + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    }
}

pub fn xar_cs_bar_tok_p(s: Val, i: Val, end: Val) -> Val {
    ((al_wrap((end - i)) >= 2) && ((al_at(s, i) == 124) && (al_at(s, al_wrap((end - 1))) == 124)))
}

pub fn xar_cs_decode_sym(s: Val, i: Val, end: Val) -> Val {
    if al_truthy(&(xar_cs_bar_tok_p(s, i, end))) {
        string_downcase(xar_cs_bar_name_loop(s, al_wrap((i + 1)), al_wrap((end - 1)), None))
    } else {
        string_downcase((&s[i..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    }
}

/// Return the lowercased identifier name if a raw token can introduce a lexical binding (rejecting
/// numbers, `#`, `.`, `_`, `nil`, `t`).
pub fn xar_cs_bindable_sym(s: Val, i: Val, end: Val) -> Val {
    let len_2 = al_wrap((end - i));
    if (len_2 <= 0) {
        None
    } else if al_truthy(&(xar_cs_bar_tok_p(s, i, end))) {
        let low = string_downcase(xar_cs_bar_name_loop(s, al_wrap((i + 1)), al_wrap((end - 1)), None));
        if (low == "_") {
            None
        } else if (low == "nil") {
            "|nil"
        } else {
            low
        }
    } else {
        let c0 = al_at(s, i);
        if ((c0 >= 48) && (c0 <= 57)) {
            None
        } else if (c0 == 35) {
            None
        } else if ((c0 == 45) &&
            (len_2 > 1) &&
            al_truthy(&({
                let c1 = al_at(s, al_wrap((i + 1)));
                ((c1 >= 48) && (c1 <= 57))
            }))) {
            None
        } else if ((len_2 == 1) && ((c0 == 46) || (c0 == 95))) {
            None
        } else {
            let low = string_downcase((&s[i..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            if al_truthy(&(xar_str_eq2(low, "nil", "t"))) {
                None
            } else {
                low
            }
        }
    }
}

/// Apply pending reader prefixes ('q, 'qq, 'uq) in source order to parent (fq, qq) -> (values nfq nqq)
pub fn xar_cs_apply_pending_loop(ops: Val, fq: Val, qq: Val) -> Val {
    if ops.is_none() {
        (fq, qq)
    } else {
        let op = head(ops);
        if (fq > 0) {
            (1, qq)
        } else if al_eq(op, sym("q")) {
            (1, qq)
        } else if al_eq(op, sym("qq")) {
            xar_cs_apply_pending_loop(tail(ops), 0, al_wrap((qq + 1)))
        } else if al_eq(op, sym("uq")) {
            xar_cs_apply_pending_loop(tail(ops), 0, (if (qq > 0) { al_wrap((qq - 1)) } else { 0 }))
        } else {
            xar_cs_apply_pending_loop(tail(ops), fq, qq)
        }
    }
}

pub fn xar_cs_apply_pending(pending: Val, fq: Val, qq: Val) -> Val {
    if pending.is_none() {
        (fq, qq)
    } else {
        xar_cs_apply_pending_loop(reverse(pending), fq, qq)
    }
}

/// Increment a parser-stack frame's element index and clear transient `ret-ty` state after consuming
/// one form, reusing the frame untouched once `expr` argument index >= 1 or in `raw` mode.
pub fn xar_cs_bump(fr: Val) -> Val {
    let fk = al_at(fr, 0);
    let fidx = al_at(fr, 1);
    let ctx = al_at(fr, 5);
    if (ctx.is_none() && (al_eq(fk, sym("raw")) || (al_eq(fk, sym("expr")) && (fidx >= 1)))) {
        fr
    } else {
        vec![
            fk,
            al_wrap((fidx + 1)),
            al_at(fr, 2),
            al_at(fr, 3),
            al_at(fr, 4),
            (if al_eq(ctx, sym("ret-ty")) { None } else { ctx }),
            al_at(fr, 6)
        ]
    }
}

/// Pop a completed S-expression frame in the source rewriter and propagate bound variables (`params`,
/// `bnds`, `pat`) into its parent.
pub fn xar_cs_close_frame(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let fr = head(stk);
        let rem = tail(stk);
        if rem.is_none() {
            None
        } else {
            let fk = al_at(fr, 0);
            let par = head(rem);
            let pk = al_at(par, 0);
            if (al_eq(pk, sym("expr")) &&
                (al_at(par, 1) >= 1) &&
                (al_at(par, 5)).is_none() &&
                (!(al_truthy(&(xar_cs_m_sym_in(fk, params, param_pair, bnd, bnds, bnds_star, some_bnds, pat, rec_field, rec_def)))))) {
                rem
            } else {
                let fextra0 = al_at(fr, 4);
                let fextra = if (al_eq(fk, sym("rec-field")) && stringp(al_at(fr, 5))) {
                    map_put(fextra0, al_at(fr, 5), true)
                } else {
                    fextra0
                };
                let pidx = al_wrap((al_at(par, 1) + 1));
                let pq = al_at(par, 2);
                let pbound = al_at(par, 3);
                let pextra = al_at(par, 4);
                let pctx = (if al_eq(al_at(par, 5), sym("ret-ty")) { None } else { (if (al_eq(pk, sym("rec-field")) && al_eq(fk, sym("pat"))) { None } else { (if (al_eq(pk, sym("let-adt")) &&
                    al_eq(fk, sym("bnds-star")) &&
                    al_eq(al_at(fr, 5), sym("atom-pair"))) { sym("need-bnds") } else { (if (al_eq(pk, sym("let-adt")) && al_eq(fk, sym("bnds-star"))) { None } else { al_at(par, 5) }) }) }) });
                let pqq = al_at(par, 6);
                let nb = (if (al_eq(fk, sym("params")) && (!(al_eq(pk, sym("bind"))))) { fextra } else { (if (al_eq(fk, sym("bnd")) && al_truthy(&(xar_cs_m_sym_in(pk, bnds_star, some_bnds)))) { fextra } else { (if (al_eq(fk, sym("bnds-star")) &&
                    al_eq(pk, sym("let-adt")) &&
                    al_eq(al_at(fr, 5), sym("atom-pair"))) { pbound } else { (if (al_truthy(&(xar_cs_m_sym_in(fk, bnds, bnds_star))) &&
                    al_truthy(&(xar_cs_m_sym_in(pk, let_, par_let, let_star_, let_adt, do_with)))) { fextra } else { (if (al_eq(fk, sym("pat")) && al_eq(pk, sym("match-cl"))) { fextra } else { pbound }) }) }) }) });
                let ne = (if (al_eq(fk, sym("params")) && al_eq(pk, sym("bind"))) { fextra } else { (if (al_eq(fk, sym("param-pair")) && al_truthy(&(xar_cs_m_sym_in(pk, params, bnd)))) { fextra } else { (if (al_eq(fk, sym("bnd")) && al_truthy(&(xar_cs_m_sym_in(pk, bnds, bnds_star, some_bnds)))) { fextra } else { (if (al_eq(fk, sym("some-bnds")) && al_truthy(&(xar_cs_m_sym_in(pk, if_some, when_some)))) { fextra } else { (if (al_eq(fk, sym("pat")) &&
                    al_truthy(&(xar_cs_m_sym_in(pk, pat, rec_field, if_match, when_match)))) { fextra } else { (if ((al_eq(fk, sym("rec-field")) || al_eq(fk, sym("rec-def"))) && al_eq(pk, sym("pat"))) { fextra } else { pextra }) }) }) }) }) });
                cons(vec![pk, pidx, pq, nb, ne, pctx, pqq], tail(rem))
            }
        }
    }
}

/// Push a context-typed frame (`expr`, `params`, `bnds`, `pat`, `raw`, etc.) on `(` to track lexical
/// scope and quote nesting.
pub fn xar_cs_push_open(stk: Val, pending: Val) -> Val {
    if stk.is_none() {
        let (nfq, nqq) = xar_cs_apply_pending(pending, 0, 0);
        cons(
            vec![(if (nfq > 0) { sym("raw") } else { sym("expr") }), 0, nfq, HashMap::new(), None, None, nqq],
            None
        )
    } else {
        let fr = head(stk);
        let fk = al_at(fr, 0);
        let fidx = al_at(fr, 1);
        let fq = al_at(fr, 2);
        let fbound = al_at(fr, 3);
        let fextra = al_at(fr, 4);
        let fctx = al_at(fr, 5);
        let fqq = al_at(fr, 6);
        let (nfq, nqq) = xar_cs_apply_pending(pending, fq, fqq);
        let child = (if ((!pending.is_none()) && (nfq > 0)) { vec![sym("raw"), 0, 1, fbound, None, None, 0] } else { (if (pending.is_none() && al_eq(fk, sym("params"))) { vec![sym("param-pair"), 0, 1, fbound, fextra, None, 0] } else { (if (pending.is_none() && (al_eq(fk, sym("bnds")) || al_eq(fk, sym("bnds-star")))) { vec![sym("bnd"), 0, 0, fbound, fextra, None, 0] } else { (if (pending.is_none() && al_eq(fk, sym("some-bnds")) && (!(al_eq(fctx, sym("single"))))) { vec![sym("bnd"), 0, 0, fbound, fextra, None, 0] } else { (if (pending.is_none() && al_eq(fk, sym("bnd")) && (fidx == 0)) { vec![sym("param-pair"), 0, 1, fbound, fextra, None, 0] } else { (if (pending.is_none() && al_eq(fk, sym("pat")) && al_eq(fctx, sym("rec-pat")) && (fidx >= 1)) { vec![sym("rec-field"), 0, 1, fbound, fextra, None, 0] } else { (if (pending.is_none() &&
            al_eq(fk, sym("rec-field")) &&
            ((fidx == 1) || ((fidx == 2) && al_eq(fctx, sym("opt"))))) { vec![sym("pat"), 0, 1, fbound, fextra, None, 0] } else { (if (pending.is_none() && al_eq(fk, sym("pat")) && (!(al_eq(fctx, sym("no-bind")))) && (fidx >= 1)) { vec![sym("pat"), 0, 1, fbound, fextra, None, 0] } else { (if (nfq > 0) { vec![sym("raw"), 0, 1, fbound, None, None, 0] } else { (if (nqq > 0) { vec![sym("expr"), 0, 0, fbound, None, None, nqq] } else { (if (al_eq(fk, sym("defun")) && (fidx == 1)) { vec![sym("raw"), 0, 1, fbound, None, None, 0] } else { (if (al_eq(fk, sym("pack-dyn")) && (fidx == 1)) { vec![sym("raw"), 0, 1, fbound, None, None, 0] } else { (if ((al_eq(fk, sym("defun")) && (fidx == 2)) ||
            (al_eq(fk, sym("lambda")) && (fidx == 1)) ||
            (al_eq(fk, sym("bind")) && (fidx == 1))) { vec![sym("params"), 0, 1, fbound, fbound, None, 0] } else { (if ((al_eq(fk, sym("defun")) || al_eq(fk, sym("lambda"))) && al_eq(fctx, sym("ret-ty"))) { vec![sym("raw"), 0, 1, fbound, None, None, 0] } else { (if ((al_eq(fk, sym("let")) || al_eq(fk, sym("par-let"))) && (fidx == 1)) { vec![sym("bnds"), 0, 1, fbound, fbound, None, 0] } else { (if (al_eq(fk, sym("let*")) && (fidx == 1)) { vec![sym("bnds-star"), 0, 1, fbound, fbound, None, 0] } else { (if (al_eq(fk, sym("let-adt")) && ((fidx == 1) || al_eq(fctx, sym("need-bnds")))) { vec![sym("bnds-star"), 0, 1, fbound, fbound, None, 0] } else { (if (al_eq(fk, sym("do-with")) && (fidx == 2)) { vec![sym("bnds-star"), 0, 1, fbound, fbound, None, 0] } else { (if ((al_eq(fk, sym("if-some")) || al_eq(fk, sym("when-some"))) && (fidx == 1)) { vec![sym("some-bnds"), 0, 0, fbound, fbound, None, 0] } else { (if ((al_eq(fk, sym("if-match")) || al_eq(fk, sym("when-match"))) && (fidx == 1)) { vec![sym("pat"), 0, 1, fbound, fbound, None, 0] } else { (if (al_eq(fk, sym("case")) && (fidx >= 2)) { vec![sym("case-cl"), 0, 0, fbound, None, None, 0] } else { (if (al_eq(fk, sym("case-cl")) && (fidx == 0)) { vec![sym("raw"), 0, 1, fbound, None, None, 0] } else { (if (al_eq(fk, sym("match")) && (fidx >= 2)) { vec![sym("match-cl"), 0, 0, fbound, None, None, 0] } else { (if (al_eq(fk, sym("recv-match")) && (fidx >= 1)) { vec![sym("match-cl"), 0, 0, fbound, None, None, 0] } else { (if (al_eq(fk, sym("match-cl")) && (fidx == 0)) { vec![sym("pat"), 0, 1, fbound, fbound, None, 0] } else { {
            let ebound = if ((al_eq(fk, sym("bind")) && (fidx >= 3)) ||
                    (al_eq(fk, sym("if-some")) && (fidx == 2)) ||
                    (al_eq(fk, sym("when-some")) && (fidx >= 2)) ||
                    (al_eq(fk, sym("if-match")) && (fidx == 3)) ||
                    (al_eq(fk, sym("when-match")) && (fidx >= 3))) {
                fextra
            } else {
                fbound
            };
            vec![sym("expr"), 0, 0, ebound, None, None, 0]
        } }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) }) });
        cons(child, stk)
    }
}

/// Update a `pat` or `rec-field` frame on one raw atom token (handling `:opt`, `:default`, and record field puns).
// local
fn xar_cs_step_pat_frame(src: Val, i: Val, end: Val, fr: Val) -> Val {
    let fk = al_at(fr, 0);
    let fidx = al_at(fr, 1);
    let fq = al_at(fr, 2);
    let fbound = al_at(fr, 3);
    let fextra = al_at(fr, 4);
    let fctx = al_at(fr, 5);
    let fqq = al_at(fr, 6);
    if al_eq(fk, sym("rec-field")) {
        if (fidx == 0) {
            let hn = xar_cs_decode_sym(src, i, end);
            let pun0 = if ((hn.len() > 1) && (al_at(hn, 0) == 58) && (!(hn == ":default")) && (!(hn == ":opt"))) {
                (&hn[1..hn.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            } else {
                None
            };
            let pun = if (pun0.is_none() || (pun0 == "_") || (pun0 == "t") || (pun0 == "nil")) {
                None
            } else {
                pun0
            };
            vec![fk, 1, fq, fbound, fextra, pun, fqq]
        } else if ((fidx == 1) && (xar_cs_decode_sym(src, i, end) == ":default")) {
            vec![
                sym("rec-def"),
                2,
                0,
                fbound,
                (if stringp(fctx) { map_put(fextra, fctx, true) } else { fextra }),
                None,
                0
            ]
        } else if ((fidx == 1) && (xar_cs_decode_sym(src, i, end) == ":opt")) {
            vec![fk, 2, fq, fbound, fextra, sym("opt"), fqq]
        } else if (fidx == 1) {
            let nm = xar_cs_bindable_sym(src, i, end);
            vec![fk, 2, fq, fbound, (if nm.is_none() { fextra } else { map_put(fextra, nm, true) }), None, fqq]
        } else if ((fidx == 2) && al_eq(fctx, sym("opt"))) {
            let nm = xar_cs_bindable_sym(src, i, end);
            vec![
                sym("rec-def"),
                3,
                0,
                fbound,
                (if nm.is_none() { fextra } else { map_put(fextra, nm, true) }),
                None,
                0
            ]
        } else if ((fidx == 2) && (xar_cs_decode_sym(src, i, end) == ":default")) {
            vec![sym("rec-def"), 3, 0, fbound, fextra, None, 0]
        } else {
            xar_cs_bump(fr)
        }
    } else if (fidx == 0) {
        let hn = xar_cs_decode_sym(src, i, end);
        let nctx = (if ((hn == "quote") || (hn == "__xa_vec_lit") || (hn == ":after")) { sym("no-bind") } else { (if (hn == "record") { sym("rec-pat") } else { fctx }) });
        vec![fk, 1, fq, fbound, fextra, nctx, fqq]
    } else if (!(al_eq(fctx, sym("no-bind")))) {
        let nm = xar_cs_bindable_sym(src, i, end);
        if (nm.is_none() || (al_eq(fctx, sym("rec-pat")) && (nm == "&open"))) {
            xar_cs_bump(fr)
        } else {
            vec![fk, al_wrap((fidx + 1)), fq, fbound, map_put(fextra, nm, true), fctx, fqq]
        }
    } else {
        xar_cs_bump(fr)
    }
}

/// Flush the unmodified raw-source slice up to the current token and append its canonical replacement.
pub fn xar_cs_emit(src: Val, span_start: Val, i: Val, rep: Val, out: Val) -> Val {
    let out1 = if (span_start < i) {
        cons((&src[span_start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), out)
    } else {
        out
    };
    cons(rep, out1)
}

/// Process one raw atom token: update binding frames, track `->` return types, and rewrite unshadowed
/// aliases (`defun`, `mv-let`, `string-append`, etc.).
pub fn xar_cs_handle_atom(src: Val, i: Val, end: Val, n: Val, topfns: Val, stk: Val, pending: Val, span_start: Val, out: Val) -> Val {
    if stk.is_none() {
        (None, span_start, out)
    } else {
        let fr = head(stk);
        let fk = al_at(fr, 0);
        let fidx = al_at(fr, 1);
        let fq = al_at(fr, 2);
        let fqq = al_at(fr, 6);
        if (pending.is_none() && al_eq(fk, sym("expr")) && (fidx >= 1) && (fq == 0) && (fqq == 0)) {
            (stk, span_start, out)
        } else {
            let rem = tail(stk);
            let fbound = al_at(fr, 3);
            let fextra = al_at(fr, 4);
            let fctx = al_at(fr, 5);
            let (afq, aqq) = xar_cs_apply_pending(pending, fq, fqq);
            if (!pending.is_none()) {
                (cons(xar_cs_bump(fr), rem), span_start, out)
            } else if (afq > 0) {
                if (al_eq(fk, sym("params")) || (al_eq(fk, sym("param-pair")) && (fidx == 0))) {
                    let nm = xar_cs_bindable_sym(src, i, end);
                    if nm.is_none() {
                        (cons(xar_cs_bump(fr), rem), span_start, out)
                    } else {
                        (cons(vec![fk, al_wrap((fidx + 1)), fq, fbound, map_put(fextra, nm, true), fctx, fqq], rem), span_start, out)
                    }
                } else if (al_eq(fk, sym("bnds")) || al_eq(fk, sym("bnds-star"))) {
                    let nm = xar_cs_bindable_sym(src, i, end);
                    if nm.is_none() {
                        (cons(xar_cs_bump(fr), rem), span_start, out)
                    } else {
                        let nextra = map_put(fextra, nm, true);
                        let nbound = (if al_eq(fk, sym("bnds-star")) { nextra } else { fbound });
                        (cons(vec![fk, al_wrap((fidx + 1)), fq, nbound, nextra, sym("atom-pair"), fqq], rem), span_start, out)
                    }
                } else if (al_eq(fk, sym("pat")) || al_eq(fk, sym("rec-field"))) {
                    (cons(xar_cs_step_pat_frame(src, i, end, fr), rem), span_start, out)
                } else {
                    (cons(xar_cs_bump(fr), rem), span_start, out)
                }
            } else if (aqq > 0) {
                if (al_eq(fk, sym("expr")) && (fidx == 0)) {
                    let hn = xar_cs_decode_sym(src, i, end);
                    if (hn == "quasiquote") {
                        (cons(vec![sym("qq"), 1, 0, fbound, fextra, None, al_wrap((fqq + 1))], rem), span_start, out)
                    } else if ((hn == "unquote") || (hn == "unquote-splicing")) {
                        (cons(vec![sym("uq"), 1, 0, fbound, fextra, None, al_wrap((fqq - 1))], rem), span_start, out)
                    } else {
                        (cons(xar_cs_bump(fr), rem), span_start, out)
                    }
                } else {
                    (cons(xar_cs_bump(fr), rem), span_start, out)
                }
            } else if ((al_eq(fk, sym("bnd")) || al_eq(fk, sym("some-bnds"))) && (fidx == 0)) {
                let nm = xar_cs_bindable_sym(src, i, end);
                let nctx = (if al_eq(fk, sym("some-bnds")) { sym("single") } else { fctx });
                if nm.is_none() {
                    (cons(vec![fk, 1, 0, fbound, fextra, nctx, 0], rem), span_start, out)
                } else {
                    (cons(vec![fk, 1, 0, fbound, map_put(fextra, nm, true), nctx, 0], rem), span_start, out)
                }
            } else if ((al_eq(fk, sym("if-match")) || al_eq(fk, sym("when-match"))) && (fidx == 1)) {
                let nm = xar_cs_bindable_sym(src, i, end);
                if nm.is_none() {
                    (cons(xar_cs_bump(fr), rem), span_start, out)
                } else {
                    (cons(vec![fk, 2, 0, fbound, map_put(fextra, nm, true), fctx, 0], rem), span_start, out)
                }
            } else if (al_eq(fk, sym("match-cl")) && (fidx == 0)) {
                let nm = xar_cs_bindable_sym(src, i, end);
                if nm.is_none() {
                    (cons(xar_cs_bump(fr), rem), span_start, out)
                } else {
                    (cons(vec![fk, 1, 0, map_put(fbound, nm, true), fextra, fctx, 0], rem), span_start, out)
                }
            } else if (al_eq(fk, sym("as-arrow")) && (fidx == 2)) {
                let nm = xar_cs_bindable_sym(src, i, end);
                if nm.is_none() {
                    (cons(xar_cs_bump(fr), rem), span_start, out)
                } else {
                    (cons(vec![fk, 3, 0, map_put(fbound, nm, true), fextra, fctx, 0], rem), span_start, out)
                }
            } else if (al_eq(fk, sym("case-cl")) && (fidx == 0)) {
                (cons(xar_cs_bump(fr), rem), span_start, out)
            } else if ((al_eq(fk, sym("defun")) || al_eq(fk, sym("lambda"))) && al_eq(fctx, sym("ret-ty"))) {
                (cons(vec![fk, al_wrap((fidx + 1)), 0, fbound, fextra, None, 0], rem), span_start, out)
            } else if ((al_eq(fk, sym("defun")) || al_eq(fk, sym("lambda"))) &&
                (fidx == (if al_eq(fk, sym("defun")) { 3 } else { 2 }))) {
                if (xar_cs_decode_sym(src, i, end) == "->") {
                    (cons(vec![fk, al_wrap((fidx + 1)), 0, fbound, fextra, sym("ret-ty"), 0], rem), span_start, out)
                } else {
                    (cons(xar_cs_bump(fr), rem), span_start, out)
                }
            } else if (al_eq(fk, sym("expr")) && (fidx == 0)) {
                let hn = xar_cs_decode_sym(src, i, end);
                let bhn = xar_compact_base_name(hn);
                let is_bar = xar_cs_bar_tok_p(src, i, end);
                if al_truthy(&(xar_pjtr_m_str_in(hn, "quote", "export", "import", ":type"))) {
                    (cons(vec![fk, 1, 1, fbound, fextra, None, 0], rem), span_start, out)
                } else if (hn == "pack-dyn") {
                    (cons(vec![sym("pack-dyn"), 1, 0, fbound, fextra, None, 0], rem), span_start, out)
                } else if (hn == "quasiquote") {
                    (cons(vec![sym("qq"), 1, 0, fbound, fextra, None, 1], rem), span_start, out)
                } else if (hn == "make-map") {
                    let nfr = vec![sym("expr"), 1, 0, fbound, fextra, None, 0];
                    if ((!al_truthy(&(is_bar))) &&
                        (!fbound.contains_key("make-map")) &&
                        (!topfns.contains_key("make-map")) &&
                        (!fbound.contains_key("map")) &&
                        (!topfns.contains_key("map")) &&
                        al_truthy(&({
                            let nxt = xar_skip_ws(src, end, n);
                            ((nxt < n) && (al_at(src, nxt) == 41))
                        }))) {
                        (cons(nfr, rem), end, xar_cs_emit(src, span_start, i, "map", out))
                    } else {
                        (cons(nfr, rem), span_start, out)
                    }
                } else if (al_truthy(&(xar_pjtr_m_str_in(
                        hn,
                        "defun",
                        "def",
                        "defun-local",
                        "def-",
                        "defmacro",
                        "lambda",
                        "let",
                        "par-let",
                        "let*",
                        "mv-let",
                        "bind",
                        "if-some",
                        "when-some",
                        "if-match",
                        "when-match",
                        "case",
                        "match",
                        "recv-match",
                        "defstruct",
                        "struct",
                        "data",
                        "type"
                    ))) ||
                    al_truthy(&(xar_pjtr_m_str_in(
                        bhn,
                        "if-let",
                        "when-let",
                        "let-ok",
                        "and-let*",
                        "let-some",
                        "let-result",
                        "do-with",
                        "as->"
                    )))) {
                    let nfr = xar_pjtr_m_str_case(
                        bhn,
                        "if-let"("if-some")(vec![sym("if-some"), 1, 0, fbound, fbound, None, 0]),
                        "when-let"("when-some")(vec![sym("when-some"), 1, 0, fbound, fbound, None, 0]),
                        ("let*"("let-ok", "and-let*"))(vec![sym("let*"), 1, 0, fbound, fextra, None, 0]),
                        "let-some"("let-result")(vec![sym("let-adt"), 1, 0, fbound, fextra, None, 0]),
                        "do-with"(vec![sym("do-with"), 1, 0, fbound, fextra, None, 0]),
                        "as->"(vec![sym("as-arrow"), 1, 0, fbound, fextra, None, 0]),
                        else_(
                            xar_pjtr_m_str_case(
                                hn,
                                ("defun"("def", "defun-local", "def-", "defmacro"))(vec![sym("defun"), 1, 0, fbound, fextra, None, 0]),
                                "lambda"(vec![sym("lambda"), 1, 0, fbound, fextra, None, 0]),
                                "let"(vec![sym("let"), 1, 0, fbound, fextra, None, 0]),
                                "par-let"(vec![sym("par-let"), 1, 0, fbound, fextra, None, 0]),
                                "mv-let"("bind")(vec![sym("bind"), 1, 0, fbound, fbound, None, 0]),
                                "if-match"(vec![sym("if-match"), 1, 0, fbound, fbound, None, 0]),
                                "when-match"(vec![sym("when-match"), 1, 0, fbound, fbound, None, 0]),
                                "case"(vec![sym("case"), 1, 0, fbound, fextra, None, 0]),
                                "match"(vec![sym("match"), 1, 0, fbound, fextra, None, 0]),
                                "recv-match"(vec![sym("recv-match"), 1, 0, fbound, fextra, None, 0]),
                                else_(vec![sym("struct"), 1, 1, fbound, fextra, None, 0])
                            )
                        )
                    );
                    let rep = if al_truthy(&(is_bar)) {
                        None
                    } else {
                        xar_pjtr_m_str_case(
                            hn,
                            "defun"("def"),
                            "defun-local"("def-"),
                            "mv-let"("bind"),
                            "defstruct"("struct"),
                            else_(None)
                        )
                    };
                    if rep.is_none() {
                        (cons(nfr, rem), span_start, out)
                    } else {
                        (cons(nfr, rem), end, xar_cs_emit(src, span_start, i, rep, out))
                    }
                } else {
                    let nfr = vec![sym("expr"), 1, 0, fbound, fextra, None, 0];
                    let rep = (if al_truthy(&(is_bar)) { None } else { xar_cs_rename_builtin(hn) });
                    if ((!rep.is_none()) &&
                        (!fbound.contains_key(hn)) &&
                        (!topfns.contains_key(hn)) &&
                        (!fbound.contains_key(rep)) &&
                        (!topfns.contains_key(rep))) {
                        (cons(nfr, rem), end, xar_cs_emit(src, span_start, i, rep, out))
                    } else {
                        (cons(nfr, rem), span_start, out)
                    }
                }
            } else {
                (cons(xar_cs_bump(fr), rem), span_start, out)
            }
        }
    }
}

/// Single-pass streaming source rewriter preserving comments, whitespace, and indentation while
/// canonicalizing exact aliases and optionally emitting `; Alien:` annotations before top-level forms.
pub fn xar_cs_loop_ann(src: Val, idx: Val, n: Val, topfns: Val, stk: Val, pending: Val, span_start: Val, out: Val, annotate: Val, rem_forms: Val) -> Val {
    let i = xar_skip_ws(src, idx, n);
    if (i >= n) {
        let final_out = if (span_start < n) {
            cons((&src[span_start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), out)
        } else {
            out
        };
        bytes_concat(reverse(final_out))
    } else {
        let cc = al_at(src, i);
        let need_ann = if al_truthy(&(annotate)) {
            (stk.is_none() && (pending.is_none() && (pairp(rem_forms) && (!(cc == 41)))))
        } else {
            None
        };
        let out0 = if al_truthy(&(need_ann)) {
            xar_cs_emit(src, span_start, i, xar_annotate_line(head(rem_forms), "compact"), out)
        } else {
            out
        };
        let span0 = (if al_truthy(&(need_ann)) { i } else { span_start });
        let rem0 = (if al_truthy(&(need_ann)) { tail(rem_forms) } else { rem_forms });
        if (cc == 39) {
            xar_cs_loop_ann(src, al_wrap((i + 1)), n, topfns, stk, cons(sym("q"), pending), span0, out0, annotate, rem0)
        } else if (cc == 96) {
            xar_cs_loop_ann(src, al_wrap((i + 1)), n, topfns, stk, cons(sym("qq"), pending), span0, out0, annotate, rem0)
        } else if (cc == 44) {
            let nxt = if ((al_wrap((i + 1)) < n) && (al_at(src, al_wrap((i + 1))) == 64)) {
                al_wrap((i + 2))
            } else {
                al_wrap((i + 1))
            };
            xar_cs_loop_ann(src, nxt, n, topfns, stk, cons(sym("uq"), pending), span0, out0, annotate, rem0)
        } else if (cc == 40) {
            xar_cs_loop_ann(src, al_wrap((i + 1)), n, topfns, xar_cs_push_open(stk, pending), None, span0, out0, annotate, rem0)
        } else if ((cc == 35) && (al_wrap((i + 1)) < n) && (al_at(src, al_wrap((i + 1))) == 40)) {
            let b = (if stk.is_none() { HashMap::new() } else { al_at(head(stk), 3) });
            xar_cs_loop_ann(src, al_wrap((i + 2)), n, topfns, cons(vec![sym("raw"), 0, 1, b, None, None, 0], stk), None, span0, out0, annotate, rem0)
        } else if (cc == 41) {
            xar_cs_loop_ann(src, al_wrap((i + 1)), n, topfns, xar_cs_close_frame(stk), None, span0, out0, annotate, rem0)
        } else if (cc == 34) {
            let nidx = xar_cs_skip_str(src, al_wrap((i + 1)), n);
            let nstk = (if stk.is_none() { None } else { cons(xar_cs_bump(head(stk)), tail(stk)) });
            xar_cs_loop_ann(src, nidx, n, topfns, nstk, None, span0, out0, annotate, rem0)
        } else {
            let end = xar_atom_end(src, i, n, al_wrap((i + 1)));
            let (nstk, nspan, nout) = xar_cs_handle_atom(src, i, end, n, topfns, stk, pending, span0, out0);
            xar_cs_loop_ann(src, end, n, topfns, nstk, None, nspan, nout, annotate, rem0)
        }
    }
}

/// Entry point rewriting raw Alien source text in place with lexical-scope-aware compact alias
/// canonicalization and optional `; Alien:` top-level form annotations.
pub fn xar_compact_src_rewrite_opts(src: Val, forms: Val, annotate: Val) -> Val {
    let n = src.len();
    xar_cs_loop_ann(src, xar_skip_shebang(src, n), n, xar_cs_collect_topfns(forms), None, None, 0, None, annotate, forms)
}

/// Entry point rewriting raw Alien source text in place with lexical-scope-aware compact alias
/// canonicalization.
pub fn xar_compact_src_rewrite(src: Val, forms: Val) -> Val {
    xar_compact_src_rewrite_opts(src, forms, None)
}

/// Render compact Alien by preserving original layout/comments via `xar-compact-src-rewrite-opts`
/// inside a temporary arena, honoring `--annotate`.
pub fn xar_render_compact_src(src: Val, forms: Val, opts: Val) -> Val {
    let annotate = (if (!opts.is_none()) { opts.get("annotate") } else { None });
    let r = {
        let stats = xar_prescan(forms);
        let out = xar_compact_src_rewrite_opts(src, forms, annotate);
        vec![out, al_at(stats, 0), al_at(stats, 1), al_at(stats, 2), xar_count_lines(out)]
    };
    (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3), al_at(r, 4))
}

/// Collects every declared ADT variant name (lowercased), descending into module bodies.
pub fn xar_mnorm_variants(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else if (pairp(head(forms)) &&
        symbolp(head(head(forms))) &&
        al_truthy(&(xar_proper_list_p(head(forms))))) {
        let f = head(forms);
        let hn = string_downcase(head(f).to_string());
        xar_mnorm_variants(tail(forms), (if ((hn == "data") && pairp(tail(f))) { xar_mnorm_variant_names(tail(tail(f)), acc) } else { (if ((hn == "module") && pairp(tail(f))) { xar_mnorm_variants(tail(tail(f)), acc) } else { acc }) }))
    } else {
        xar_mnorm_variants(tail(forms), acc)
    }
}

/// Adds the names of a `data` form's variant specs (bare symbols or `(Name fields...)`).
pub fn xar_mnorm_variant_names(vs: Val, acc: Val) -> Val {
    if (!pairp(vs)) {
        acc
    } else if (symbolp(head(vs)) && (!head(vs).is_none())) {
        xar_mnorm_variant_names(tail(vs), map_put(acc, string_downcase(head(vs).to_string()), true))
    } else if (pairp(head(vs)) && symbolp(head(head(vs))) && (!head(head(vs)).is_none())) {
        xar_mnorm_variant_names(tail(vs), map_put(acc, string_downcase(head(head(vs)).to_string()), true))
    } else {
        xar_mnorm_variant_names(tail(vs), acc)
    }
}

/// Collects the variables one `or` alternative binds (a nested `or` contributes its first alternative).
pub fn xar_mnorm_alt_vars(pat: Val, vars: Val, acc: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
        acc
    } else if symbolp(pat) {
        let nm = string_downcase(pat.to_string());
        if ((nm == "_") ||
            (nm == "nil") ||
            (nm == "t") ||
            vars.contains_key(nm) ||
            (string_find(nm, "/", 0) >= 0)) {
            acc
        } else {
            map_put(acc, nm, true)
        }
    } else if (pairp(pat) && al_truthy(&(xar_proper_list_p(pat))) && symbolp(head(pat))) {
        if (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit"))) {
            acc
        } else if al_eq(head(pat), sym("or")) {
            if pairp(tail(pat)) {
                xar_mnorm_alt_vars(head(tail(pat)), vars, acc)
            } else {
                acc
            }
        } else {
            xar_mnorm_alt_vars_list(tail(pat), vars, acc)
        }
    } else {
        acc
    }
}

/// Folds `xar-mnorm-alt-vars` over the sub-patterns of a compound pattern.
pub fn xar_mnorm_alt_vars_list(pats: Val, vars: Val, acc: Val) -> Val {
    if pairp(pats) {
        xar_mnorm_alt_vars_list(tail(pats), vars, xar_mnorm_alt_vars(head(pats), vars, acc))
    } else {
        acc
    }
}

/// Raises the compiler's error for an empty `or` or for `or` alternatives binding different variables, at any depth.
pub fn xar_mnorm_check_pat(pat: Val, vars: Val) -> Val {
    if (!(pairp(pat) && al_truthy(&(xar_proper_list_p(pat))) && symbolp(head(pat)))) {
        true
    } else if (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit"))) {
        true
    } else if al_eq(head(pat), sym("or")) {
        if tail(pat).is_none() {
            panic!("{}", "Match error: invalid or-pattern");
        } else {
            let ref_ = xar_mnorm_alt_vars(head(tail(pat)), vars, HashMap::new());
            xar_mnorm_check_alts(tail(tail(pat)), vars, ref_);
            xar_mnorm_check_pats(tail(pat), vars)
        }
    } else {
        xar_mnorm_check_pats(tail(pat), vars)
    }
}

/// Checks every sub-pattern of a compound pattern.
pub fn xar_mnorm_check_pats(pats: Val, vars: Val) -> Val {
    if pairp(pats) {
        xar_mnorm_check_pat(head(pats), vars);
        xar_mnorm_check_pats(tail(pats), vars)
    } else {
        true
    }
}

/// Compares each remaining `or` alternative's bound-variable set with the first alternative's.
pub fn xar_mnorm_check_alts(alts: Val, vars: Val, ref_: Val) -> Val {
    if alts.is_none() {
        true
    } else {
        let vs = xar_mnorm_alt_vars(head(alts), vars, HashMap::new());
        if ((vs.len() == ref_.len()) && al_truthy(&(xar_map_same_keys_loop(map_keys(vs), ref_)))) {
            xar_mnorm_check_alts(tail(alts), vars, ref_)
        } else {
            panic!("{}", "Match error: or-pattern alternatives must bind identical variables");
        }
    }
}

/// Returns the ADT constructor an alternative requires (a declared variant name), or nil.
pub fn xar_mnorm_ctor(pat: Val, vars: Val) -> Val {
    if (symbolp(pat) && (!pat.is_none()) && vars.contains_key(string_downcase(pat.to_string()))) {
        string_downcase(pat.to_string())
    } else if (pairp(pat) &&
        symbolp(head(pat)) &&
        (!head(pat).is_none()) &&
        vars.contains_key(string_downcase(head(pat).to_string()))) {
        string_downcase(head(pat).to_string())
    } else {
        None
    }
}

/// Proves two patterns can never match the same value (different constructors, literals or vector arities at some
/// common position); nil means they may overlap.
pub fn xar_mnorm_disjoint_p(p1: Val, p2: Val, vars: Val) -> Val {
    let c1 = xar_mnorm_ctor(p1, vars);
    let c2 = xar_mnorm_ctor(p2, vars);
    if ((!c1.is_none()) && (!c2.is_none())) {
        if (c1 == c2) {
            if pairp(p1) {
                (if pairp(p2) { xar_mnorm_disjoint_list_p(tail(p1), tail(p2), vars) } else { None })
            } else {
                None
            }
        } else {
            true
        }
    } else if (numberp(p1) && numberp(p2)) {
        (!(p1 == p2))
    } else if (stringp(p1) && stringp(p2)) {
        (!(p1 == p2))
    } else if ((p1.is_none() && al_eq(p2, true)) || (al_eq(p1, true) && p2.is_none())) {
        true
    } else if (pairp(p1) &&
        pairp(p2) &&
        al_eq(head(p1), sym("cons")) &&
        al_eq(head(p2), sym("cons")) &&
        (xar_proper_list_len(p1) == 3) &&
        (xar_proper_list_len(p2) == 3)) {
        xar_mnorm_disjoint_list_p(tail(p1), tail(p2), vars)
    } else if (pairp(p1) &&
        pairp(p2) &&
        al_eq(head(p1), sym("vec")) &&
        al_eq(head(p2), sym("vec")) &&
        al_truthy(&(xar_proper_list_p(p1))) &&
        al_truthy(&(xar_proper_list_p(p2)))) {
        if (xar_proper_list_len(p1) == xar_proper_list_len(p2)) {
            xar_mnorm_disjoint_list_p(tail(p1), tail(p2), vars)
        } else {
            true
        }
    } else if (pairp(p1) &&
        pairp(p2) &&
        al_eq(head(p1), sym("list")) &&
        al_eq(head(p2), sym("list")) &&
        al_truthy(&(xar_proper_list_p(p1))) &&
        al_truthy(&(xar_proper_list_p(p2)))) {
        if (xar_proper_list_len(p1) == xar_proper_list_len(p2)) {
            xar_mnorm_disjoint_list_p(tail(p1), tail(p2), vars)
        } else {
            true
        }
    } else if ((al_truthy(&(xar_mnorm_seq_kind_p(p1, sym("list")))) &&
            al_truthy(&(xar_mnorm_seq_kind_p(p2, sym("vec"))))) ||
        (al_truthy(&(xar_mnorm_seq_kind_p(p1, sym("vec")))) &&
            al_truthy(&(xar_mnorm_seq_kind_p(p2, sym("list")))))) {
        true
    } else {
        None
    }
}

/// Classifies a pattern as matching only lists (`cons`/`list`) or only vectors (`vec`), so the two never overlap.
pub fn xar_mnorm_seq_kind_p(p: Val, kind: Val) -> Val {
    if pairp(p) {
        if symbolp(head(p)) {
            if al_eq(kind, sym("vec")) {
                al_eq(head(p), sym("vec"))
            } else {
                (al_eq(head(p), sym("cons")) || al_eq(head(p), sym("list")))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Tests whether some pair of corresponding sub-patterns is disjoint.
pub fn xar_mnorm_disjoint_list_p(ps1: Val, ps2: Val, vars: Val) -> Val {
    if ((!pairp(ps1)) || (!pairp(ps2))) {
        None
    } else if al_truthy(&(xar_mnorm_disjoint_p(head(ps1), head(ps2), vars))) {
        true
    } else {
        xar_mnorm_disjoint_list_p(tail(ps1), tail(ps2), vars)
    }
}

/// Tests whether the alternatives of an `or` pattern are pairwise disjoint.
pub fn xar_mnorm_alts_disjoint_p(alts: Val, vars: Val) -> Val {
    if alts.is_none() {
        true
    } else if al_truthy(&(xar_mnorm_disjoint_all_p(head(alts), tail(alts), vars))) {
        xar_mnorm_alts_disjoint_p(tail(alts), vars)
    } else {
        None
    }
}

/// Tests whether an alternative is disjoint from every alternative in a list.
pub fn xar_mnorm_disjoint_all_p(p: Val, ps: Val, vars: Val) -> Val {
    if ps.is_none() {
        true
    } else if al_truthy(&(xar_mnorm_disjoint_p(p, head(ps), vars))) {
        xar_mnorm_disjoint_all_p(p, tail(ps), vars)
    } else {
        None
    }
}

/// Finds a variable-binding `or` the target cannot render faithfully: a guarded overlapping one in
/// Rust/Erlang (they re-run the guard per alternative, while Alien runs it only on the first match).
pub fn xar_mnorm_bad_or_p(pat: Val, vars: Val, lang: Val, hasg: Val) -> Val {
    if (!(pairp(pat) && al_truthy(&(xar_proper_list_p(pat))) && symbolp(head(pat)))) {
        None
    } else if (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit"))) {
        None
    } else if (al_eq(head(pat), sym("or")) &&
        ((xar_mnorm_alt_vars(pat, vars, HashMap::new())).len() > 0) &&
        al_truthy(&(hasg)) &&
        ((lang == "rust") || (lang == "erl")) &&
        (!(al_truthy(&(xar_mnorm_alts_disjoint_p(tail(pat), vars)))))) {
        true
    } else {
        xar_mnorm_bad_or_list_p(tail(pat), vars, lang, hasg)
    }
}

/// Tests whether any sub-pattern contains an unsupported binding `or`.
pub fn xar_mnorm_bad_or_list_p(pats: Val, vars: Val, lang: Val, hasg: Val) -> Val {
    if (!pairp(pats)) {
        None
    } else if al_truthy(&(xar_mnorm_bad_or_p(head(pats), vars, lang, hasg))) {
        true
    } else {
        xar_mnorm_bad_or_list_p(tail(pats), vars, lang, hasg)
    }
}

/// Normalizes and validates the clause patterns of a `match`/`recv-match` clause list (`:after` arms kept).
pub fn xar_mnorm_clauses(cls: Val, vars: Val, lang: Val, racc: Val) -> Val {
    if cls.is_none() {
        reverse(racc)
    } else if (!pairp(cls)) {
        xar_rev_append(racc, cls)
    } else if (!pairp(head(cls))) {
        xar_mnorm_clauses(tail(cls), vars, lang, cons(head(cls), racc))
    } else {
        let cl = head(cls);
        let pat = head(cl);
        let hasg = (
            pairp(tail(cl)) &&
            (
                symbolp(head(tail(cl))) &&
                ((!head(tail(cl)).is_none()) && (string_downcase(head(tail(cl)).to_string()) == ":when"))
            )
        );
        if (pairp(pat) && symbolp(head(pat)) && (string_downcase(head(pat).to_string()) == ":after")) {
            xar_mnorm_clauses(tail(cls), vars, lang, cons(cl, racc))
        } else if (symbolp(pat) && (!pat.is_none()) && (string_downcase(pat.to_string()) == "else")) {
            xar_mnorm_clauses(tail(cls), vars, lang, cons(cons(sym("_"), tail(cl)), racc))
        } else {
            xar_mnorm_check_pat(pat, vars);
            if al_truthy(&(xar_mnorm_bad_or_p(pat, vars, lang, hasg))) {
                panic!("{}", concat("Match error: ", lang, " rendering does not support a guarded variable-binding or-pattern", " with overlapping alternatives"));
            }
            xar_mnorm_clauses(tail(cls), vars, lang, cons(cl, racc))
        }
    }
}

/// Normalizes the clause patterns of one `match`/`recv-match` form.
pub fn xar_mnorm_match_form(e: Val, vars: Val, lang: Val) -> Val {
    if al_eq(head(e), sym("recv-match")) {
        cons(head(e), xar_mnorm_clauses(tail(e), vars, lang, None))
    } else if pairp(tail(e)) {
        cons(head(e), cons(head(tail(e)), xar_mnorm_clauses(tail(tail(e)), vars, lang, None)))
    } else {
        e
    }
}

/// Walk proper lists in depth-first order, retaining the original spine unless a descendant changed.
// local
fn xar_mnorm_eval(e: Val, vars: HashMap<Val, Val>, lang: String, kstk: Vec<Vec<Val>>) -> Val {
    if ((!pairp(e)) ||
        (!al_truthy(&(xar_proper_list_p(e)))) ||
        al_eq(head(e), sym("quote")) ||
        al_eq(head(e), sym("__xa_vec_lit")) ||
        al_eq(head(e), sym("quasiquote"))) {
        xar_mnorm_cont(e, vars, lang, kstk)
    } else {
        let forms = if (al_eq(head(e), sym("match")) || al_eq(head(e), sym("recv-match"))) {
            xar_mnorm_match_form(e, vars, lang)
        } else {
            e
        };
        xar_mnorm_items(forms, forms, None, vars, lang, kstk)
    }
}

/// Visit only compound children; atoms never need match normalization or a continuation frame.
// local
fn xar_mnorm_items(forms: Val, rest: Val, edits: Vec<(Val, Val)>, vars: HashMap<Val, Val>, lang: String, kstk: Vec<Vec<Val>>) -> Val {
    if rest.is_none() {
        xar_mnorm_cont((if edits.is_none() { forms } else { xar_mnorm_patch(forms, reverse(edits), None) }), vars, lang, kstk)
    } else if pairp(head(rest)) {
        xar_mnorm_eval(head(rest), vars, lang, cons(vec![forms, rest, edits], kstk))
    } else {
        xar_mnorm_items(forms, tail(rest), edits, vars, lang, kstk)
    }
}

/// Record just the changed child and the identity of its original list cell.
// local
fn xar_mnorm_cont(val: Val, vars: HashMap<Val, Val>, lang: String, kstk: Vec<Vec<Val>>) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let cell = al_at(fr, 1);
        let edits = al_at(fr, 2);
        let next = (if al_eq(val, head(cell)) { edits } else { cons(cons(cell, val), edits) });
        xar_mnorm_items(al_at(fr, 0), tail(cell), next, vars, lang, tail(kstk))
    }
}

/// Rebuild through the last edited cell, sharing the untouched suffix with the input.
// local
fn xar_mnorm_patch(forms: Val, edits: Vec<(Val, Val)>, acc: Vec<Val>) -> Val {
    if edits.is_none() {
        xar_rev_append(acc, forms)
    } else if al_eq(forms, caar(edits)) {
        xar_mnorm_patch(tail(forms), tail(edits), cons(cdar(edits), acc))
    } else {
        xar_mnorm_patch(tail(forms), edits, cons(head(forms), acc))
    }
}

/// Zero-allocation check whether an AST subtree contains any unquoted `match` or `recv-match` form.
// local
fn xar_mnorm_has_match_p(x: Val) -> bool {
    if (!pairp(x)) {
        None
    } else {
        let a = head(x);
        if (al_eq(a, sym("quote")) || al_eq(a, sym("__xa_vec_lit")) || al_eq(a, sym("quasiquote"))) {
            None
        } else if (al_eq(a, sym("match")) || al_eq(a, sym("recv-match"))) {
            true
        } else if (pairp(a) && al_truthy(&(xar_mnorm_has_match_p(a)))) {
            true
        } else {
            xar_mnorm_has_match_p(tail(x))
        }
    }
}

/// Normalize top-level forms, running the continuation-passing rewriter only on forms containing `match`/`recv-match`.
// local
fn xar_mnorm_top_loop(forms: Val, vars: Val, lang: Val, acc: Val, chg: Val) -> Val {
    if forms.is_none() {
        if al_truthy(&(chg)) {
            reverse(acc)
        } else {
            None
        }
    } else {
        let f = head(forms);
        let nf = (if al_truthy(&(xar_mnorm_has_match_p(f))) { xar_mnorm_eval(f, vars, lang, None) } else { f });
        xar_mnorm_top_loop(tail(forms), vars, lang, cons(nf, acc), (if al_truthy(&(chg)) { chg } else { (!(al_eq(nf, f))) }))
    }
}

/// Normalizes every match clause pattern of a program before rendering it in `lang`.
pub fn xar_mnorm_forms(forms: Val, lang: Val) -> Val {
    if (!al_truthy(&(xar_mnorm_has_match_p(forms)))) {
        forms
    } else {
        let vars = xar_mnorm_variants(forms, HashMap::new());
        let res = xar_mnorm_top_loop(forms, vars, lang, None, None);
        if res.is_none() {
            forms
        } else {
            res
        }
    }
}

/// Return true when every byte in `s[i..end)` is a Python ASCII identifier character (`[A-Za-z0-9_]`).
pub fn xar_py_ident_span_p(s: Val, i: Val, end: Val) -> Val {
    if (i >= end) {
        true
    } else {
        let b = al_at(s, i);
        if (((b >= 97) && (b <= 122)) || ((b >= 65) && (b <= 90)) || ((b >= 48) && (b <= 57)) || (b == 95)) {
            xar_py_ident_span_p(s, al_wrap((i + 1)), end)
        } else {
            None
        }
    }
}

/// Scan rendered Python lines for function parameter annotations (`def ...(...: ...):`) or top-level
/// annotated assignments (`ident: Type = ...`) that require `from __future__ import annotations`.
pub fn xar_py_has_param_ann_loop(body: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let nl = bytes_find_byte(body, i, 10);
        let eol = (if (nl < 0) { n } else { nl });
        let llen = al_wrap((eol - i));
        if ((llen >= 6) && al_truthy(&(string_eq_at(body, i, "def ")))) {
            let lp = bytes_find_byte(body, al_wrap((i + 4)), 40);
            if ((lp >= 0) && (lp < eol)) {
                let col = string_find(body, ": ", al_wrap((lp + 1)));
                if ((col >= 0) && (col < eol)) {
                    true
                } else {
                    xar_py_has_param_ann_loop(body, al_wrap((eol + 1)), n)
                }
            } else {
                xar_py_has_param_ann_loop(body, al_wrap((eol + 1)), n)
            }
        } else if ((llen >= 6) &&
            al_truthy(&({
                let c0 = al_at(body, i);
                (((c0 >= 97) && (c0 <= 122)) || (((c0 >= 65) && (c0 <= 90)) || (c0 == 95)))
            }))) {
            let col = string_find(body, ": ", i);
            if ((col > i) &&
                (col < eol) &&
                al_truthy(&(xar_py_ident_span_p(body, i, col))) &&
                al_truthy(&({
                    let eqp = string_find(body, " = ", al_wrap((col + 2)));
                    ((eqp >= 0) && (eqp < eol))
                }))) {
                true
            } else {
                xar_py_has_param_ann_loop(body, al_wrap((eol + 1)), n)
            }
        } else {
            xar_py_has_param_ann_loop(body, al_wrap((eol + 1)), n)
        }
    }
}

/// Detect whether rendered Python code references postponed annotations (`Any`, `Pid`, `Callable`,
/// type aliases, parameter/return annotations, or top-level annotated bindings) requiring
/// `from __future__ import annotations`.
pub fn xar_py_needs_future_ann_p(body: Val, stbl: Val) -> Val {
    if stbl.contains_key("__has_type_alias") {
        true
    } else {
        al_or(
            xar_str_contains_p(body, "Callable["),
            || al_or(
                xar_str_contains_p(body, "Future["),
                || al_or(
                    xar_str_contains_p(body, ": Any"),
                    || al_or(
                        xar_str_contains_p(body, "-> Any"),
                        || al_or(
                            xar_str_contains_p(body, "[Any"),
                            || al_or(
                                xar_str_contains_p(body, ", Any"),
                                || al_or(
                                    xar_str_contains_p(body, "Any |"),
                                    || al_or(
                                        xar_str_contains_p(body, ": Pid"),
                                        || al_or(
                                            xar_str_contains_p(body, "-> Pid"),
                                            || al_or(
                                                xar_str_contains_p(body, "[Pid"),
                                                || al_or(
                                                    xar_str_contains_p(body, ", Pid"),
                                                    || al_or(xar_str_contains_p(body, ") -> "), || xar_py_has_param_ann_loop(body, 0, body.len()))
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    }
}

/// Full rendering pipeline: match normalization, then per target the Wave-T11 preparation, pre-scan,
/// injective mangling, PascalCase collision fix, TS import disambiguation, banner, body, minimal
/// `al_*` prelude, and UTF-8 byte escaping.
pub fn xar_render_program_with_cases(forms0: Val, lang: Val, annotate: Val, cases: Val, docmap: Val) -> Val {
    let forms = if (lang == "compact") {
        forms0
    } else {
        xar_mnorm_forms(xar_ffi_cb_norm_forms(xar_t18_forms(forms0, lang)), lang)
    };
    xar_render_program_dispatch(forms, lang, annotate, cases, docmap)
}

/// Dispatches a (normalized) program to the compact, Go, Erlang, C++20, Swift, Kotlin, or shared py/js/ts/rust renderer.
pub fn xar_render_program_dispatch(forms: Val, lang: Val, annotate: Val, cases: Val, docmap: Val) -> Val {
    if (lang == "compact") {
        xar_render_compact(forms, "", if al_truthy(&(annotate)) {
            map_put(HashMap::new(), "annotate", true)
        } else {
            HashMap::new()
        })
    } else if (lang == "go") {
        xar_render_go_program_full(forms, annotate, cases, docmap)
    } else if (lang == "erl") {
        xar_render_erl_program_docs(forms, annotate, cases, docmap)
    } else if (lang == "cpp") {
        xar_render_cpp_program_full(forms, annotate, cases, docmap)
    } else if (lang == "swift") {
        xar_render_swift_program_full(forms, annotate, cases, docmap)
    } else if (lang == "kotlin") {
        xar_render_kotlin_program_full(forms, annotate, cases, docmap)
    } else {
        let r = {
            let (forms_2, info) = xar_t11_prepare(forms, lang);
            let stats = xar_prescan_with_cases(forms_2, cases);
            let stbl00 = xar_fix_pascal_collisions(map_put(al_at(stats, 7), concat("__kw_", lang), xar_build_mangle(forms_2, lang, al_at(stats, 7))));
            let stbl0 = xar_t11_stbl(stbl00, info, lang);
            let stbl1 = (if (lang == "ts") { xar_ts_prescan_imports(forms_2, stbl0) } else { stbl0 });
            let stbl = (if (lang == "rust") { xar_t21_prescan_borfns(forms_2, stbl1, None) } else { stbl1 });
            let banner0 = xar_render_banner(stats, lang);
            let body = xar_render_top_loop_env(
                forms_2,
                stbl,
                lang,
                annotate,
                xar_env_seed_top_defs_in(forms_2, xar_env_empty_s(lang, stbl), stbl, lang),
                docmap,
                "t:",
                0,
                None
            );
            let banner1 = if ((lang == "py") &&
                    (!(al_truthy(&(xar_str_contains_p(banner0, "from __future__ import annotations"))))) &&
                    al_truthy(&(xar_py_needs_future_ann_p(body, stbl)))) {
                concat(banner0, "from __future__ import annotations\n")
            } else {
                banner0
            };
            let banner = (if (lang == "py") { concat(banner1, xar_t21_py_bor_imports(body)) } else { banner1 });
            let prelude = concat(xar_t11_num_prelude(lang, stbl), xar_render_prelude(body, lang));
            let out = xar_fix_bytes((if (body.len() == 0) { banner } else { concat(banner, prelude, "\n", body) }), lang);
            vec![out, al_at(stats, 0), al_at(stats, 1), al_at(stats, 2), xar_count_lines(out)]
        };
        (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3), al_at(r, 4))
    }
}

/// Render a parsed program while scanning raw source text first to preserve original type/variant
/// casing and positional docblocks across all rendered target languages.
pub fn xar_render_program_src(src: Val, forms: Val, lang: Val, annotate: Val) -> Val {
    let docmap = (if (lang == "compact") { HashMap::new() } else { xar_scan_docblocks(src) });
    xar_render_program_with_cases(forms, lang, annotate, xar_scan_decl_cases(src), docmap)
}

/// Render a parsed program without raw source casing metadata.
pub fn xar_render_program(forms: Val, lang: Val, annotate: Val) -> Val {
    xar_render_program_with_cases(forms, lang, annotate, HashMap::new(), HashMap::new())
}

