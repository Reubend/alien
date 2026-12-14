// [Alien pure view (rust) | 158 fns, 0 structs | 0 effectful]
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

/// Checks whether a variable name appears in a binder symbol list (`mv-let`/`lambda`) so shadowing stops search.
pub fn xa_euv_sym_in_list_p(syms: Val, vname: Val) -> Val {
    if syms.is_none() {
        None
    } else if (head(syms).to_string() == vname) {
        true
    } else {
        xa_euv_sym_in_list_p(tail(syms), vname)
    }
}

/// Checks whether a `let` binding list shadows `vname` in its body.
pub fn xa_euv_bnds_has_p(bnds: Val, vname: Val) -> Val {
    if bnds.is_none() {
        None
    } else {
        let b = head(bnds);
        if (pairp(b) && (xa_mac_bnd_var(b).to_string() == vname)) {
            true
        } else {
            xa_euv_bnds_has_p(tail(bnds), vname)
        }
    }
}

/// Queues `let*` initializer RHSs and body onto the variable-use stack, stopping once a binding shadows `vname`.
pub fn xa_euv_push_letstar(bnds: Val, body: Val, stk: Val, vname: Val) -> Val {
    if bnds.is_none() {
        xa_rev_prepend(body, stk)
    } else {
        let b = head(bnds);
        let s1 = cons(nth(1, b), stk);
        if (pairp(b) && (xa_mac_bnd_var(b).to_string() == vname)) {
            s1
        } else {
            xa_euv_push_letstar(tail(bnds), body, s1, vname)
        }
    }
}

/// Lexical-scope-aware explicit-stack scan testing whether `vname` occurs free in any queued expression.
pub fn xa_euv_loop(stk: Val, vname: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let expr = head(stk);
        let rem = tail(stk);
        if symbolp(expr) {
            if (expr.to_string() == vname) {
                true
            } else {
                xa_euv_loop(rem, vname)
            }
        } else if pairp(expr).is_none() {
            xa_euv_loop(rem, vname)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xa_euv_loop(xa_rev_prepend(expr, rem), vname)
            } else {
                let hn = hd.to_string();
                if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                    xa_euv_loop(rem, vname)
                } else if (hn == "let") {
                    let bnds = head(args);
                    let s1 = xa_push_mc_rhss(bnds, rem);
                    if al_truthy(&(xa_euv_bnds_has_p(bnds, vname))) {
                        xa_euv_loop(s1, vname)
                    } else {
                        xa_euv_loop(xa_rev_prepend(tail(args), s1), vname)
                    }
                } else if (hn == "let*") {
                    xa_euv_loop(xa_euv_push_letstar(head(args), tail(args), rem, vname), vname)
                } else if (hn == "mv-let") {
                    let s1 = cons(nth(1, args), rem);
                    if al_truthy(&(xa_euv_sym_in_list_p(head(args), vname))) {
                        xa_euv_loop(s1, vname)
                    } else {
                        xa_euv_loop(xa_rev_prepend(tail(tail(args)), s1), vname)
                    }
                } else if (hn == "lambda") {
                    if al_truthy(&(xa_euv_sym_in_list_p(head(args), vname))) {
                        xa_euv_loop(rem, vname)
                    } else {
                        xa_euv_loop(xa_rev_prepend(tail(args), rem), vname)
                    }
                } else if (hn == "case") {
                    xa_euv_loop(cons(head(args), xa_ref_scan_push_case(tail(args), rem)), vname)
                } else if (hn == "cond") {
                    xa_euv_loop(xa_leaf_cond_push(args, rem), vname)
                } else if (hn == "__xa_setq") {
                    if (head(args).to_string() == vname) {
                        true
                    } else {
                        xa_euv_loop(cons(nth(1, args), rem), vname)
                    }
                } else if (hn == "__xa_uniq") {
                    xa_euv_loop((if pairp(tail(args)) { cons(nth(1, args), rem) } else { rem }), vname)
                } else if ((hn == "if") ||
                    (hn == "and") ||
                    (hn == "or") ||
                    (hn == "progn") ||
                    (hn == "__xa_while") ||
                    (hn == "catch-return") ||
                    (hn == "return-val") ||
                    (hn == "values") ||
                    (hn == "with-arena")) {
                    xa_euv_loop(xa_rev_prepend(args, rem), vname)
                } else if (hn == vname) {
                    true
                } else {
                    xa_euv_loop(xa_rev_prepend(args, rem), vname)
                }
            }
        }
    }
}

/// Entry point testing whether `vname` is referenced free anywhere in an expression list (respecting shadowing).
pub fn xa_exprs_use_var_p(exprs: Val, vname: Val) -> Val {
    xa_euv_loop(exprs, vname)
}

/// Queues `let*` initializers with incrementally extended shadowing sets during parameter-use counting.
pub fn xa_o2_ord_push_letstar(bnds: Val, shad: Val, stk: Val) -> Val {
    if bnds.is_none() {
        cons(shad, stk)
    } else {
        let b = head(bnds);
        let s1 = cons(cons(nth(1, b), shad), stk);
        let nshad = (if pairp(b) { xa_avl_put(xa_mac_bnd_var(b).to_string(), true, shad) } else { shad });
        xa_o2_ord_push_letstar(tail(bnds), nshad, s1)
    }
}

/// Extracts the ordered list of initializer RHS expressions from a `let` binding list.
pub fn xa_o2_collect_rhss(bnds: Val, acc: Val) -> Val {
    if bnds.is_none() {
        reverse(acc)
    } else {
        xa_o2_collect_rhss(tail(bnds), cons(nth(1, head(bnds)), acc))
    }
}

/// Control-flow and dynamic-call heads (`lambda`, `__xa_setq`, `__xa_while`, `with-arena`, `catch-return`,
/// `funcall`) barred from `-O2` inlining.
pub fn xa_o2_inline_banned_head_p(hname: Val) -> Val {
    if ((hname == "lambda") ||
        (hname == "__xa_setq") ||
        (hname == "__xa_while") ||
        (hname == "with-arena")) {
        true
    } else {
        ((hname == "catch-return") || ((hname == "return-val") || (hname == "funcall")))
    }
}

/// Bounded explicit-stack analyzer counting AST nodes (<=95), self-calls, and user calls for `-O2` inline heuristics.
pub fn xa_o2_inline_ast_loop(stk: Val, fname: Val, funs: Val, nodes: Val, selfcnt: Val, ucnt: Val) -> Val {
    if (nodes > 95) {
        None
    } else if stk.is_none() {
        vec![nodes, selfcnt, ucnt]
    } else {
        let expr = head(stk);
        let rem = tail(stk);
        let nn = (nodes + 1);
        if (nn > 95) {
            None
        } else if symbolp(expr) {
            if (al_truthy(&(fname)) && (expr.to_string() == fname)) {
                None
            } else {
                xa_o2_inline_ast_loop(rem, fname, funs, nn, selfcnt, ucnt)
            }
        } else if pairp(expr).is_none() {
            xa_o2_inline_ast_loop(rem, fname, funs, nn, selfcnt, ucnt)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xa_o2_inline_ast_loop(xa_rev_prepend(expr, rem), fname, funs, nn, selfcnt, ucnt)
            } else {
                let hname = hd.to_string();
                if (al_truthy(&(fname)) && (hname == fname)) {
                    xa_o2_inline_ast_loop(xa_rev_prepend(args, rem), fname, funs, nn, (selfcnt + 1), ucnt)
                } else if (hname == "__xa_vec_lit") {
                    None
                } else if (hname == "quote") {
                    if al_truthy(&(xa_inline_compound_quote_p(args))) {
                        None
                    } else {
                        xa_o2_inline_ast_loop(rem, fname, funs, nn, selfcnt, ucnt)
                    }
                } else if al_truthy(&(xa_o2_inline_banned_head_p(hname))) {
                    None
                } else if (((hname == "let") || (hname == "let*")) &&
                    (xa_o2_inline_shadow_idx(head(args), fname, 0) >= 0)) {
                    xa_o2_inline_ast_shadow((hname == "let*"), args, rem, fname, funs, nn, selfcnt, ucnt)
                } else if ((hname == "let") || (hname == "let*")) {
                    let s1 = xa_push_mc_rhss(head(args), rem);
                    xa_o2_inline_ast_loop(xa_rev_prepend(tail(args), s1), fname, funs, nn, selfcnt, ucnt)
                } else if (hname == "case") {
                    xa_o2_inline_ast_loop(cons(head(args), xa_ref_scan_push_case(tail(args), rem)), fname, funs, nn, selfcnt, ucnt)
                } else if (hname == "mv-let") {
                    xa_o2_inline_ast_loop(xa_rev_prepend(tail(args), rem), fname, funs, nn, selfcnt, ucnt)
                } else if (hname == "cond") {
                    xa_o2_inline_ast_loop(xa_leaf_cond_push(args, rem), fname, funs, nn, selfcnt, ucnt)
                } else {
                    let nuc = (if (xa_sb_get(hname, funs)).is_none() { ucnt } else { (ucnt + 1) });
                    xa_o2_inline_ast_loop(xa_rev_prepend(args, rem), fname, funs, nn, selfcnt, nuc)
                }
            }
        }
    }
}

/// Index of the first `let`/`let*` binding of `bnds` from `i` whose variable is `fname`, or -1: a local that lexically
/// shadows the inlinee's own name, so references to it in its scope are neither self-calls nor self-references.
pub fn xa_o2_inline_shadow_idx(bnds: Val, fname: Val, i: i64) -> Val {
    if (!pairp(bnds)) {
        -1
    } else if (al_truthy(&(fname)) &&
        pairp(head(bnds)) &&
        symbolp(xa_mac_bnd_var(head(bnds))) &&
        (xa_mac_bnd_var(head(bnds)).to_string() == fname)) {
        i
    } else {
        xa_o2_inline_shadow_idx(tail(bnds), fname, al_wrap((i + 1)))
    }
}

/// xa-o2-inline-ast-loop step for a `let` (`seq` nil) or `let*` binding `fname` at xa-o2-inline-shadow-idx `k`: the
/// initializers outside the shadow's scope (all of a `let`'s, a `let*`'s up to its shadowing binding) are scanned
/// against `fname` with the rest of the stack, while the body and the later `let*` initializers are scanned first
/// with a nil name (matching no symbol, not even `||`), keeping the node, self-call and user-call budgets exact.
pub fn xa_o2_inline_ast_shadow(seq: Val, args: Val, rem: Val, fname: Val, funs: Val, nn: Val, selfcnt: Val, ucnt: Val) -> Val {
    let bnds = head(args);
    let sp = if al_truthy(&(seq)) {
        xa_be_a64_par_take_drop(bnds, al_wrap((xa_o2_inline_shadow_idx(bnds, fname, 0) + 1)), None)
    } else {
        cons(bnds, None)
    };
    let r = xa_o2_inline_ast_loop(xa_push_mc_rhss(tail(sp), tail(args)), None, funs, nn, selfcnt, ucnt);
    if r.is_none() {
        None
    } else {
        xa_o2_inline_ast_loop(xa_push_mc_rhss(head(sp), rem), fname, funs, nth(0, r), nth(1, r), nth(2, r))
    }
}

/// Increments a function's external (non-self) call-site count in the `-O2` inline cost table.
pub fn xa_o2_cc_inc(nm: Val, cnts: Val) -> Val {
    let hit = xa_sb_get_val(nm, cnts);
    xa_sb_put(nm, (if hit.is_none() { 1 } else { (hit + 1) }), cnts)
}

/// Reads a function's tallied external call-site count (defaulting to 0).
pub fn xa_o2_cc_get(nm: Val, cnts: Val) -> Val {
    let hit = xa_sb_get_val(nm, cnts);
    if hit.is_none() {
        0
    } else {
        hit
    }
}

/// Explicit-stack call-site counter tallying non-self direct calls to every user function for `-O2` inline budgeting.
pub fn xa_o2_cc_scan(stk: Val, curfn: Val, funs: Val, cnts: Val) -> Val {
    if stk.is_none() {
        cnts
    } else {
        let expr = head(stk);
        let rem = tail(stk);
        if pairp(expr).is_none() {
            xa_o2_cc_scan(rem, curfn, funs, cnts)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xa_o2_cc_scan(xa_rev_prepend(expr, rem), curfn, funs, cnts)
            } else {
                let hn = hd.to_string();
                if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                    xa_o2_cc_scan(rem, curfn, funs, cnts)
                } else if ((hn == "let") || (hn == "let*")) {
                    let s1 = xa_push_mc_rhss(head(args), rem);
                    xa_o2_cc_scan(xa_rev_prepend(tail(args), s1), curfn, funs, cnts)
                } else if (hn == "case") {
                    xa_o2_cc_scan(cons(head(args), xa_ref_scan_push_case(tail(args), rem)), curfn, funs, cnts)
                } else if (hn == "mv-let") {
                    xa_o2_cc_scan(xa_rev_prepend(tail(args), rem), curfn, funs, cnts)
                } else if (hn == "cond") {
                    xa_o2_cc_scan(xa_leaf_cond_push(args, rem), curfn, funs, cnts)
                } else if (hn == "lambda") {
                    xa_o2_cc_scan(xa_rev_prepend(tail(args), rem), curfn, funs, cnts)
                } else {
                    let ncnts = if ((!(hn == curfn)) && al_truthy(&(xa_sb_has_p(hn, funs)))) {
                        xa_o2_cc_inc(hn, cnts)
                    } else {
                        cnts
                    };
                    xa_o2_cc_scan(xa_rev_prepend(args, rem), curfn, funs, ncnts)
                }
            }
        }
    }
}

/// Aggregates external call-site counts across all functions in the module.
pub fn xa_o2_cc_defuns(names: Val, funs: Val, cnts: Val) -> Val {
    if names.is_none() {
        cnts
    } else {
        let fn_ = head(names);
        let frec = xa_sb_get_val(fn_, funs);
        let ncnts = xa_o2_cc_scan(nth(3, frec), fn_, funs, cnts);
        xa_o2_cc_defuns(tail(names), funs, ncnts)
    }
}

/// Predicate checking whether an AST node is a symbol matching `vname`.
pub fn xa_o2_is_var_p(expr: Val, vname: Val) -> Val {
    (symbolp(expr) && (expr.to_string() == vname))
}

/// Recognizes a 3-argument `(slice s i j)` call and returns its argument list for slice deforestation analysis.
pub fn xa_o2_slice_call_p(expr: Val) -> Val {
    if pairp(expr).is_none() {
        None
    } else {
        let hd = head(expr);
        if (symbolp(hd) && (hd.to_string() == "slice") && (xa_list_len(tail(expr)) == 3)) {
            tail(expr)
        } else {
            None
        }
    }
}

/// Verifies a slice operand is a number or an unmutated, non-global lexical variable safe to sink across code.
pub fn xa_o2_simple_imm_p(x: Val, slname: Val, mset: Val, globs: Val, lex: Val) -> Val {
    if numberp(x) {
        true
    } else if symbolp(x) {
        let nm = x.to_string();
        if ((nm == slname) || (nm == "t") || (nm == "nil")) {
            None
        } else {
            (
                ((xa_sb_has_p(nm, lex)).is_none()).is_none() &&
                ((xa_sb_has_p(nm, mset)).is_none() && (xa_sb_has_p(string_downcase(nm), globs)).is_none())
            )
        }
    } else {
        None
    }
}

/// Extracts the string name of a symbol operand (or nil for numeric immediates) for shadowing checks.
pub fn xa_o2_imm_name(x: Val) -> Val {
    if symbolp(x) {
        x.to_string()
    } else {
        None
    }
}

/// Tests whether any of the slice's base string or index variables `(sn in jn)` has been shadowed in `shad`.
pub fn xa_o2_any_shad_p(shad: Val, sn: Val, in_: Val, jn: Val) -> Val {
    if (al_truthy(&(sn)) && (!((xa_sb_has_p(sn, shad)).is_none()))) {
        true
    } else if (al_truthy(&(in_)) && (!((xa_sb_has_p(in_, shad)).is_none()))) {
        true
    } else {
        (if al_truthy(&(jn)) { (!((xa_sb_has_p(jn, shad)).is_none())) } else { None })
    }
}

/// Adds one newly bound variable name to both the immediate-shadow and op-shadow sets of slice escape analysis.
pub fn xa_o2_sc_add_one(nm: Val, shads: Val) -> Val {
    cons(xa_avl_put(nm, true, head(shads)), xa_avl_put(nm, true, tail(shads)))
}

/// Adds a list of bound variable symbols to both shadow sets of slice escape analysis.
pub fn xa_o2_sc_add_list(syms: Val, shads: Val) -> Val {
    cons(xa_sym_set_add_list(syms, head(shads)), xa_sym_set_add_list(syms, tail(shads)))
}

/// Verifies all elements of a binder list are bare symbols before slice escape traversal.
pub fn xa_o2_sc_all_syms_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if symbolp(head(xs)) {
        xa_o2_sc_all_syms_p(tail(xs))
    } else {
        None
    }
}

/// Verifies every `let` binding pair is well-formed with a symbol binder during slice escape analysis.
pub fn xa_o2_sc_let_bnds_ok_p(bnds: Val) -> Val {
    if bnds.is_none() {
        true
    } else {
        let b = head(bnds);
        if (pairp(b) && pairp(tail(b)) && symbolp(xa_mac_bnd_var(b))) {
            xa_o2_sc_let_bnds_ok_p(tail(bnds))
        } else {
            None
        }
    }
}

/// Sequentially combines two `(escape-count . must-check-mode)` results, rejecting if escaping uses exceed 1.
pub fn xa_o2_sc_seq_comb(r1: Val, r2: Val) -> Val {
    if (r1.is_none() || r2.is_none()) {
        None
    } else {
        let cnt = (head(r1) + head(r2));
        if (cnt > 1) {
            None
        } else {
            let m1 = tail(r1);
            cons(cnt, (if (m1 == 2) { 2 } else { (if (m1 == 1) { tail(r2) } else { 0 }) }))
        }
    }
}

/// Branch-joins two slice escape results taking max escape count and min must-check guarantee (`0`=may-skip,
/// `1`=not-checked, `2`=must-check).
pub fn xa_o2_sc_br_comb(r1: Val, r2: Val) -> Val {
    if (r1.is_none() || r2.is_none()) {
        None
    } else {
        let c1 = head(r1);
        let c2 = head(r2);
        let m1 = tail(r1);
        let m2 = tail(r2);
        cons((if (c1 > c2) { c1 } else { c2 }), (if (m1 < m2) { m1 } else { m2 }))
    }
}

/// Evaluates a sequence of subexpressions in slice escape analysis, downgrading must-check mode on non-trap-free calls.
pub fn xa_o2_sc_seq(xs: Val, acc: Val, shads: Val, in_lam: Val, is_call: Val, is_tf: Val, kstk: Val, slname: Val, sn: Val, in_: Val, jn: Val) -> Val {
    if xs.is_none() {
        let res = if al_truthy(&(is_call)) {
            cons(
                head(acc),
                (if (tail(acc) == 2) { 2 } else { (if ((tail(acc) == 1) && al_truthy(&(is_tf))) { 1 } else { 0 }) })
            )
        } else {
            acc
        };
        xa_o2_sc_cont(res, kstk, slname, sn, in_, jn)
    } else {
        xa_o2_sc_eval(head(xs), shads, in_lam, cons(vec![0, acc, tail(xs), shads, in_lam, is_call, is_tf], kstk), slname, sn, in_, jn)
    }
}

/// Slice escape analysis dispatcher for `cond`, tracking default-clause presence to preserve must-check soundness.
pub fn xa_o2_sc_cond(cls: Val, shads: Val, in_lam: Val, kstk: Val, slname: Val, sn: Val, in_: Val, jn: Val) -> Val {
    if cls.is_none() {
        xa_o2_sc_cont(cons(0, 1), kstk, slname, sn, in_, jn)
    } else {
        let cl0 = head(cls);
        if pairp(cl0).is_none() {
            None
        } else {
            let isdef = if tail(cls).is_none() {
                xa_cond_is_default_p(head(cl0), xa_avl_get("t", tail(shads)))
            } else {
                None
            };
            xa_o2_sc_eval(head(cl0), shads, in_lam, cons(vec![7, tail(cl0), tail(cls), isdef, shads, in_lam], kstk), slname, sn, in_, jn)
        }
    }
}

/// Joins slice escape results across `case` arms, combining with `(0 . 1)` when no default arm guarantees coverage.
pub fn xa_o2_sc_case_cls(cls: Val, acc: Val, hasdef: Val, shads: Val, in_lam: Val, kstk: Val, slname: Val, sn: Val, in_: Val, jn: Val) -> Val {
    if cls.is_none() {
        let res = (if acc.is_none() { cons(0, 1) } else { (if al_truthy(&(hasdef)) { acc } else { xa_o2_sc_br_comb(acc, cons(0, 1)) }) });
        xa_o2_sc_cont(res, kstk, slname, sn, in_, jn)
    } else {
        let cl0 = head(cls);
        if (pairp(cl0).is_none() || pairp(tail(cl0)).is_none()) {
            None
        } else {
            let nd = (if al_truthy(&(hasdef)) { hasdef } else { xa_case_is_def_head_p(head(cl0)) });
            xa_o2_sc_seq(tail(cl0), cons(0, 1), shads, in_lam, None, None, cons(vec![10, acc, tail(cls), nd, shads, in_lam], kstk), slname, sn, in_, jn)
        }
    }
}

/// Threads sequential binding shadowing and escape counts across `let*` bindings and body during slice analysis.
pub fn xa_o2_sc_letstar(acc: Val, bnds: Val, body: Val, shads: Val, in_lam: Val, kstk: Val, slname: Val, sn: Val, in_: Val, jn: Val) -> Val {
    if bnds.is_none() {
        xa_o2_sc_seq(body, cons(0, 1), shads, in_lam, None, None, cons(vec![4, acc], kstk), slname, sn, in_, jn)
    } else {
        let b0 = head(bnds);
        if (pairp(b0).is_none() || pairp(tail(b0)).is_none() || symbolp(xa_mac_bnd_var(b0)).is_none()) {
            None
        } else {
            let nshads = xa_o2_sc_add_one(xa_mac_bnd_var(b0).to_string(), shads);
            xa_o2_sc_eval(nth(1, b0), shads, in_lam, cons(vec![11, acc, tail(bnds), body, nshads, in_lam], kstk), slname, sn, in_, jn)
        }
    }
}

/// Recognizes deforestable slice consumers (`slice-to-symbol`, `slice-to-string`, `sym`, `str`,
/// `map-get`/`get` key, `slice-eq`).
pub fn xa_o2_sc_consumer_p(hn: Val, args: Val, slname: Val, imm_shad: Val, op_shad: Val) -> Val {
    if ((!((xa_o2_shadowed_p(hn, op_shad)).is_none())) ||
        (!((xa_sb_has_p(slname, imm_shad)).is_none()))) {
        None
    } else {
        let argc = xa_list_len(args);
        if ((argc == 1) &&
            ((hn == "slice-to-symbol") || (hn == "slice-to-string") || (hn == "sym") || (hn == "str"))) {
            xa_o2_is_var_p(head(args), slname)
        } else if ((argc == 2) && ((hn == "map-get") || (hn == "get"))) {
            xa_o2_is_var_p(nth(1, args), slname)
        } else if ((argc == 2) && (hn == "slice-eq")) {
            al_or(xa_o2_is_var_p(head(args), slname), || xa_o2_is_var_p(nth(1, args), slname))
        } else {
            None
        }
    }
}

/// Analyzes a deforestable slice consumer, ensuring `sn`/`in`/`jn` are unshadowed and marking guaranteed
/// bounds-check (`mode=2`).
pub fn xa_o2_sc_consumer(hn: Val, args: Val, shads: Val, in_lam: Val, kstk: Val, slname: Val, sn: Val, in_: Val, jn: Val) -> Val {
    let imm_shad = head(shads);
    if (al_truthy(&(in_lam)) || al_truthy(&(xa_o2_any_shad_p(imm_shad, sn, in_, jn)))) {
        None
    } else if ((hn == "slice-to-symbol") || (hn == "slice-to-string") || (hn == "sym") || (hn == "str")) {
        xa_o2_sc_cont(cons(0, 2), kstk, slname, sn, in_, jn)
    } else if ((hn == "map-get") || (hn == "get")) {
        xa_o2_sc_eval(head(args), shads, in_lam, cons(vec![12], kstk), slname, sn, in_, jn)
    } else if al_truthy(&(xa_o2_is_var_p(head(args), slname))) {
        xa_o2_sc_eval(nth(1, args), shads, in_lam, cons(vec![12], kstk), slname, sn, in_, jn)
    } else {
        xa_o2_sc_eval(head(args), shads, in_lam, cons(vec![12], kstk), slname, sn, in_, jn)
    }
}

/// Explicit-stack slice escape analyzer determining whether a `(slice s i j)` binding can be deforested or
/// sunk to <=1 escaping use.
pub fn xa_o2_sc_eval(expr: Val, shads: Val, in_lam: Val, kstk: Val, slname: Val, sn: Val, in_: Val, jn: Val) -> Val {
    let imm_shad = head(shads);
    let op_shad = tail(shads);
    if symbolp(expr) {
        if ((expr.to_string() == slname) && (xa_sb_has_p(slname, imm_shad)).is_none()) {
            if (al_truthy(&(in_lam)) ||
                al_truthy(&(xa_o2_any_shad_p(imm_shad, sn, in_, jn))) ||
                (!((xa_o2_shadowed_p("slice", op_shad)).is_none()))) {
                None
            } else {
                xa_o2_sc_cont(cons(1, 2), kstk, slname, sn, in_, jn)
            }
        } else {
            xa_o2_sc_cont(cons(0, 1), kstk, slname, sn, in_, jn)
        }
    } else if pairp(expr).is_none() {
        xa_o2_sc_cont(cons(0, 1), kstk, slname, sn, in_, jn)
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if symbolp(hd).is_none() {
            xa_o2_sc_seq(expr, cons(0, 1), shads, in_lam, true, None, kstk, slname, sn, in_, jn)
        } else {
            let hn = hd.to_string();
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xa_o2_sc_cont(cons(0, 1), kstk, slname, sn, in_, jn)
            } else if ((hn == slname) && (xa_sb_has_p(slname, imm_shad)).is_none()) {
                None
            } else if al_truthy(&(xa_o2_sc_consumer_p(hn, args, slname, imm_shad, op_shad))) {
                xa_o2_sc_consumer(hn, args, shads, in_lam, kstk, slname, sn, in_, jn)
            } else {
                xa_o2_sc_form(hn, args, shads, in_lam, kstk, slname, sn, in_, jn)
            }
        }
    }
}

/// Special-form dispatcher for `-O2` slice escape analysis across branches, `let*`, `mv-let`, `lambda`, and calls.
pub fn xa_o2_sc_form(hn: Val, args: Val, shads: Val, in_lam: Val, kstk: Val, slname: Val, sn: Val, in_: Val, jn: Val) -> Val {
    let imm_shad = head(shads);
    let op_shad = tail(shads);
    if (hn == "if") {
        let argc = xa_list_len(args);
        if (argc == 2) {
            xa_o2_sc_eval(head(args), shads, in_lam, cons(vec![1, nth(1, args), None, None, shads, in_lam], kstk), slname, sn, in_, jn)
        } else if (argc == 3) {
            xa_o2_sc_eval(head(args), shads, in_lam, cons(vec![1, nth(1, args), nth(2, args), true, shads, in_lam], kstk), slname, sn, in_, jn)
        } else {
            None
        }
    } else if (hn == "progn") {
        xa_o2_sc_seq(args, cons(0, 1), shads, in_lam, None, None, kstk, slname, sn, in_, jn)
    } else if ((hn == "and") || (hn == "or")) {
        if args.is_none() {
            xa_o2_sc_cont(cons(0, 1), kstk, slname, sn, in_, jn)
        } else if tail(args).is_none() {
            xa_o2_sc_eval(head(args), shads, in_lam, kstk, slname, sn, in_, jn)
        } else {
            xa_o2_sc_eval(head(args), shads, in_lam, cons(vec![6, cons(string_to_symbol(hn), tail(args)), shads, in_lam], kstk), slname, sn, in_, jn)
        }
    } else if (hn == "cond") {
        xa_o2_sc_cond(args, shads, in_lam, kstk, slname, sn, in_, jn)
    } else if (hn == "case") {
        if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
            None
        } else {
            xa_o2_sc_eval(head(args), shads, in_lam, cons(vec![9, tail(args), shads, in_lam], kstk), slname, sn, in_, jn)
        }
    } else if (hn == "let") {
        if (pairp(args).is_none() ||
            pairp(tail(args)).is_none() ||
            xa_o2_sc_let_bnds_ok_p(head(args)).is_none()) {
            None
        } else {
            let bnds = head(args);
            let nshads = xa_o2_sc_add_list(xa_cap_let_names(bnds, None), shads);
            xa_o2_sc_seq(xa_o2_collect_rhss(bnds, None), cons(0, 1), shads, in_lam, None, None, cons(vec![5, tail(args), nshads, in_lam], kstk), slname, sn, in_, jn)
        }
    } else if (hn == "let*") {
        if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
            None
        } else {
            xa_o2_sc_letstar(cons(0, 1), head(args), tail(args), shads, in_lam, kstk, slname, sn, in_, jn)
        }
    } else if (hn == "mv-let") {
        if (pairp(args).is_none() ||
            pairp(tail(args)).is_none() ||
            pairp(tail(tail(args))).is_none() ||
            xa_o2_sc_all_syms_p(head(args)).is_none()) {
            None
        } else {
            let nshads = xa_o2_sc_add_list(head(args), shads);
            xa_o2_sc_eval(nth(1, args), shads, in_lam, cons(vec![5, tail(tail(args)), nshads, in_lam], kstk), slname, sn, in_, jn)
        }
    } else if (hn == "lambda") {
        if (pairp(args).is_none() || xa_o2_sc_all_syms_p(head(args)).is_none()) {
            None
        } else {
            let nshads = xa_o2_sc_add_list(head(args), shads);
            xa_o2_sc_seq(tail(args), cons(0, 1), nshads, true, None, None, cons(vec![13], kstk), slname, sn, in_, jn)
        }
    } else if ((hn == "__xa_while") || (hn == "with-arena")) {
        None
    } else if (hn == "__xa_uniq") {
        if pairp(tail(args)) {
            xa_o2_sc_eval(nth(1, args), shads, in_lam, kstk, slname, sn, in_, jn)
        } else {
            None
        }
    } else if ((hn == "catch-return") || (hn == "return-val")) {
        if pairp(args).is_none() {
            None
        } else {
            xa_o2_sc_seq(tail(args), cons(0, 1), shads, true, None, None, cons(vec![14], kstk), slname, sn, in_, jn)
        }
    } else if (hn == "__xa_setq") {
        if (pairp(args).is_none() || symbolp(head(args)).is_none() || pairp(tail(args)).is_none()) {
            None
        } else if ((head(args).to_string() == slname) && (xa_sb_has_p(slname, imm_shad)).is_none()) {
            None
        } else {
            xa_o2_sc_seq(tail(args), cons(0, 1), shads, in_lam, true, None, kstk, slname, sn, in_, jn)
        }
    } else if (hn == "values") {
        xa_o2_sc_seq(args, cons(0, 1), shads, in_lam, true, true, kstk, slname, sn, in_, jn)
    } else {
        let istf = if (xa_o2_shadowed_p(hn, op_shad)).is_none() {
            xa_o2_trapfree_op_p(hn, xa_list_len(args))
        } else {
            None
        };
        xa_o2_sc_seq(args, cons(0, 1), shads, in_lam, true, istf, kstk, slname, sn, in_, jn)
    }
}

/// Continuation machine for `xa-o2-sc-eval` combining sequential and branch `(escape-count . must-check)` summaries.
pub fn xa_o2_sc_cont(val: Val, kstk: Val, slname: Val, sn: Val, in_: Val, jn: Val) -> Val {
    if val.is_none() {
        None
    } else if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            let nacc = xa_o2_sc_seq_comb(nth(1, fr), val);
            if nacc.is_none() {
                None
            } else {
                let todo = nth(2, fr);
                if todo.is_none() {
                    let res = if al_truthy(&(nth(5, fr))) {
                        cons(
                            head(nacc),
                            (if (tail(nacc) == 2) { 2 } else { (if ((tail(nacc) == 1) && al_truthy(&(nth(6, fr)))) { 1 } else { 0 }) })
                        )
                    } else {
                        nacc
                    };
                    xa_o2_sc_cont(res, rem, slname, sn, in_, jn)
                } else {
                    xa_o2_sc_eval(head(todo), nth(3, fr), nth(4, fr), cons(vec![0, nacc, tail(todo), nth(3, fr), nth(4, fr), nth(5, fr), nth(6, fr)], rem), slname, sn, in_, jn)
                }
            }
        } else if (kind == 1) {
            if (nth(3, fr)).is_none() {
                xa_o2_sc_eval(nth(1, fr), nth(4, fr), nth(5, fr), cons(vec![15, val], rem), slname, sn, in_, jn)
            } else {
                xa_o2_sc_eval(nth(1, fr), nth(4, fr), nth(5, fr), cons(vec![2, val, nth(2, fr), nth(4, fr), nth(5, fr)], rem), slname, sn, in_, jn)
            }
        } else if (kind == 2) {
            xa_o2_sc_eval(nth(2, fr), nth(3, fr), nth(4, fr), cons(vec![3, nth(1, fr), val], rem), slname, sn, in_, jn)
        } else if (kind == 3) {
            xa_o2_sc_cont(xa_o2_sc_seq_comb(nth(1, fr), xa_o2_sc_br_comb(nth(2, fr), val)), rem, slname, sn, in_, jn)
        } else if (kind == 4) {
            xa_o2_sc_cont(xa_o2_sc_seq_comb(nth(1, fr), val), rem, slname, sn, in_, jn)
        } else if (kind == 5) {
            xa_o2_sc_seq(nth(1, fr), cons(0, 1), nth(2, fr), nth(3, fr), None, None, cons(vec![4, val], rem), slname, sn, in_, jn)
        } else if (kind == 6) {
            xa_o2_sc_eval(nth(1, fr), nth(2, fr), nth(3, fr), cons(vec![15, val], rem), slname, sn, in_, jn)
        } else if (kind == 7) {
            if al_truthy(&(nth(3, fr))) {
                xa_o2_sc_seq(nth(1, fr), cons(0, 1), nth(4, fr), nth(5, fr), None, None, cons(vec![4, val], rem), slname, sn, in_, jn)
            } else {
                xa_o2_sc_seq(nth(1, fr), cons(0, 1), nth(4, fr), nth(5, fr), None, None, cons(vec![8, val, nth(2, fr), nth(4, fr), nth(5, fr)], rem), slname, sn, in_, jn)
            }
        } else if (kind == 8) {
            xa_o2_sc_cond(nth(2, fr), nth(3, fr), nth(4, fr), cons(vec![3, nth(1, fr), val], rem), slname, sn, in_, jn)
        } else if (kind == 9) {
            xa_o2_sc_case_cls(nth(1, fr), None, None, nth(2, fr), nth(3, fr), cons(vec![4, val], rem), slname, sn, in_, jn)
        } else if (kind == 10) {
            let nacc = (if (nth(1, fr)).is_none() { val } else { xa_o2_sc_br_comb(nth(1, fr), val) });
            if nacc.is_none() {
                None
            } else {
                xa_o2_sc_case_cls(nth(2, fr), nacc, nth(3, fr), nth(4, fr), nth(5, fr), rem, slname, sn, in_, jn)
            }
        } else if (kind == 11) {
            let nacc = xa_o2_sc_seq_comb(nth(1, fr), val);
            if nacc.is_none() {
                None
            } else {
                xa_o2_sc_letstar(nacc, nth(2, fr), nth(3, fr), nth(4, fr), nth(5, fr), rem, slname, sn, in_, jn)
            }
        } else if (kind == 12) {
            xa_o2_sc_cont(xa_o2_sc_seq_comb(val, cons(0, 2)), rem, slname, sn, in_, jn)
        } else if (kind == 13) {
            xa_o2_sc_cont(cons(head(val), 1), rem, slname, sn, in_, jn)
        } else if (kind == 14) {
            xa_o2_sc_cont(cons(head(val), 0), rem, slname, sn, in_, jn)
        } else {
            xa_o2_sc_cont(xa_o2_sc_seq_comb(nth(1, fr), xa_o2_sc_br_comb(val, cons(0, 1))), rem, slname, sn, in_, jn)
        }
    }
}

/// Explicit-stack list rewriter used during `-O2` slice deforestation and slice sinking.
pub fn xa_o2_srw_list(xs: Val, shads: Val, kstk: Val, slname: Val, s: Val, i: Val, j: Val) -> Val {
    if xs.is_none() {
        xa_o2_srw_cont(None, kstk, slname, s, i, j)
    } else {
        xa_o2_srw_eval(head(xs), shads, cons(vec![0, None, tail(xs), shads], kstk), slname, s, i, j)
    }
}

/// Explicit-stack rewriter substituting slice consumers across `case` clause bodies.
pub fn xa_o2_srw_clauses(cls: Val, shads: Val, kstk: Val, slname: Val, s: Val, i: Val, j: Val) -> Val {
    if cls.is_none() {
        xa_o2_srw_cont(None, kstk, slname, s, i, j)
    } else {
        let cl0 = head(cls);
        xa_o2_srw_list(tail(cl0), shads, cons(vec![4, None, tail(cls), head(cl0), shads], kstk), slname, s, i, j)
    }
}

/// Explicit-stack slice rewriter for `let*` threading sequential shadowing across bindings and body.
pub fn xa_o2_srw_letstar(bnds: Val, body: Val, shads: Val, kstk: Val, slname: Val, s: Val, i: Val, j: Val) -> Val {
    if bnds.is_none() {
        xa_o2_srw_list(body, shads, cons(vec![1, vec![sym("let*"), None]], kstk), slname, s, i, j)
    } else {
        let b0 = head(bnds);
        xa_o2_srw_eval(nth(1, b0), shads, cons(vec![2, sym("let*"), None, tail(bnds), body, head(b0), shads, true], kstk), slname, s, i, j)
    }
}

/// Explicit-stack `-O2` slice rewriter replacing escaping refs with `(slice s i j)` and consumers with
/// zero-alloc range ops.
pub fn xa_o2_srw_eval(expr: Val, shads: Val, kstk: Val, slname: Val, s: Val, i: Val, j: Val) -> Val {
    let imm_shad = head(shads);
    let op_shad = tail(shads);
    if symbolp(expr) {
        if ((expr.to_string() == slname) && (xa_sb_has_p(slname, imm_shad)).is_none()) {
            xa_o2_srw_cont(vec![sym("slice"), s, i, j], kstk, slname, s, i, j)
        } else {
            xa_o2_srw_cont(expr, kstk, slname, s, i, j)
        }
    } else if pairp(expr).is_none() {
        xa_o2_srw_cont(expr, kstk, slname, s, i, j)
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if symbolp(hd).is_none() {
            xa_o2_srw_list(expr, shads, kstk, slname, s, i, j)
        } else {
            let hn = hd.to_string();
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xa_o2_srw_cont(expr, kstk, slname, s, i, j)
            } else if al_truthy(&(xa_o2_sc_consumer_p(hn, args, slname, imm_shad, op_shad))) {
                xa_o2_srw_consumer(hn, args, shads, kstk, slname, s, i, j)
            } else {
                xa_o2_srw_form(hd, hn, args, shads, kstk, slname, s, i, j)
            }
        }
    }
}

/// Rewrites a deforestable slice consumer into `__xa_str_range_to_sym`, `__xa_str_range_to_str`,
/// `__xa_map_get_str_range`, or `__xa_str_range_eq`.
pub fn xa_o2_srw_consumer(hn: Val, args: Val, shads: Val, kstk: Val, slname: Val, s: Val, i: Val, j: Val) -> Val {
    if ((hn == "slice-to-symbol") || (hn == "sym")) {
        xa_o2_srw_cont(vec![sym("__xa_str_range_to_sym"), s, i, j], kstk, slname, s, i, j)
    } else if ((hn == "slice-to-string") || (hn == "str")) {
        xa_o2_srw_cont(vec![sym("__xa_str_range_to_str"), s, i, j], kstk, slname, s, i, j)
    } else if ((hn == "map-get") || (hn == "get")) {
        xa_o2_srw_eval(head(args), shads, cons(vec![6, s, i, j], kstk), slname, s, i, j)
    } else if al_truthy(&(xa_o2_is_var_p(head(args), slname))) {
        xa_o2_srw_eval(nth(1, args), shads, cons(vec![7, s, i, j], kstk), slname, s, i, j)
    } else {
        xa_o2_srw_eval(head(args), shads, cons(vec![7, s, i, j], kstk), slname, s, i, j)
    }
}

/// Special-form dispatcher for `-O2` slice sinking/deforestation preserving lexical shadowing across `let*`,
/// `mv-let`, and `lambda`.
pub fn xa_o2_srw_form(hd: Val, hn: Val, args: Val, shads: Val, kstk: Val, slname: Val, s: Val, i: Val, j: Val) -> Val {
    if (hn == "let") {
        let bnds = head(args);
        if bnds.is_none() {
            xa_o2_srw_list(tail(args), shads, cons(vec![1, vec![hd, None]], kstk), slname, s, i, j)
        } else {
            let b0 = head(bnds);
            xa_o2_srw_eval(nth(1, b0), shads, cons(vec![2, hd, None, tail(bnds), tail(args), head(b0), shads, None], kstk), slname, s, i, j)
        }
    } else if (hn == "let*") {
        xa_o2_srw_letstar(head(args), tail(args), shads, kstk, slname, s, i, j)
    } else if (hn == "cond") {
        if args.is_none() {
            xa_o2_srw_cont(vec![hd], kstk, slname, s, i, j)
        } else {
            xa_o2_srw_list(head(args), shads, cons(vec![3, None, tail(args), shads], cons(vec![1, vec![hd]], kstk)), slname, s, i, j)
        }
    } else if (hn == "case") {
        xa_o2_srw_eval(head(args), shads, cons(vec![5, hd, tail(args), shads], kstk), slname, s, i, j)
    } else if (hn == "mv-let") {
        let vars = head(args);
        let nshads = xa_o2_sc_add_list(vars, shads);
        xa_o2_srw_eval(nth(1, args), shads, cons(vec![8, vars, tail(tail(args)), nshads], kstk), slname, s, i, j)
    } else if (hn == "lambda") {
        let nshads = xa_o2_sc_add_list(head(args), shads);
        xa_o2_srw_list(tail(args), nshads, cons(vec![1, vec![hd, head(args)]], kstk), slname, s, i, j)
    } else if ((hn == "__xa_setq") || (hn == "__xa_uniq")) {
        xa_o2_srw_list(tail(args), shads, cons(vec![1, vec![hd, head(args)]], kstk), slname, s, i, j)
    } else {
        xa_o2_srw_list(args, shads, cons(vec![1, vec![hd]], kstk), slname, s, i, j)
    }
}

/// Continuation handler for `xa-o2-srw-eval` rebuilding rewritten forms and range-specialized
/// `map-get`/`slice-eq` calls.
pub fn xa_o2_srw_cont(val: Val, kstk: Val, slname: Val, s: Val, i: Val, j: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_o2_srw_cont(reverse(ndone), rem, slname, s, i, j)
            } else {
                xa_o2_srw_eval(head(todo), nth(3, fr), cons(vec![0, ndone, tail(todo), nth(3, fr)], rem), slname, s, i, j)
            }
        } else if (kind == 1) {
            xa_o2_srw_cont(xa_append_fast(nth(1, fr), val), rem, slname, s, i, j)
        } else if (kind == 2) {
            let hd = nth(1, fr);
            let vsym = nth(5, fr);
            let ndone = cons(vec![vsym, val], nth(2, fr));
            let btodo = nth(3, fr);
            let body = nth(4, fr);
            let cshads = nth(6, fr);
            let isstar = nth(7, fr);
            let bname = (xa_mac_bnd_var(vec![vsym, None])).to_string();
            let nshads = (if al_truthy(&(isstar)) { xa_o2_sc_add_one(bname, cshads) } else { cshads });
            if btodo.is_none() {
                let rbnds = reverse(ndone);
                let fshads = if al_truthy(&(isstar)) {
                    nshads
                } else {
                    xa_o2_sc_add_list(xa_cap_let_names(rbnds, None), cshads)
                };
                xa_o2_srw_list(body, fshads, cons(vec![1, vec![hd, rbnds]], rem), slname, s, i, j)
            } else {
                let bn = head(btodo);
                xa_o2_srw_eval(nth(1, bn), nshads, cons(vec![2, hd, ndone, tail(btodo), body, head(bn), nshads, isstar], rem), slname, s, i, j)
            }
        } else if (kind == 3) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_o2_srw_cont(reverse(ndone), rem, slname, s, i, j)
            } else {
                xa_o2_srw_list(head(todo), nth(3, fr), cons(vec![3, ndone, tail(todo), nth(3, fr)], rem), slname, s, i, j)
            }
        } else if (kind == 4) {
            let ncl = cons(nth(3, fr), val);
            let ndone = cons(ncl, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_o2_srw_cont(reverse(ndone), rem, slname, s, i, j)
            } else {
                let nxt = head(todo);
                xa_o2_srw_list(tail(nxt), nth(4, fr), cons(vec![4, ndone, tail(todo), head(nxt), nth(4, fr)], rem), slname, s, i, j)
            }
        } else if (kind == 5) {
            xa_o2_srw_clauses(nth(2, fr), nth(3, fr), cons(vec![1, vec![nth(1, fr), val]], rem), slname, s, i, j)
        } else if (kind == 6) {
            xa_o2_srw_cont(vec![sym("__xa_map_get_str_range"), val, nth(1, fr), nth(2, fr), nth(3, fr)], rem, slname, s, i, j)
        } else if (kind == 7) {
            xa_o2_srw_cont(vec![sym("__xa_str_range_eq"), nth(1, fr), nth(2, fr), nth(3, fr), val], rem, slname, s, i, j)
        } else {
            xa_o2_srw_list(nth(2, fr), nth(3, fr), cons(vec![1, vec![sym("mv-let"), nth(1, fr), val]], rem), slname, s, i, j)
        }
    }
}

/// Tests whether an AST expression is statically falsy (`nil` or `'nil`).
pub fn xa_o2_is_false_lit_p(x: Val) -> Val {
    if x.is_none() {
        true
    } else {
        (pairp(x) && (symbolp(head(x)) && ((head(x).to_string() == "quote") && (nth(1, x)).is_none())))
    }
}

/// Recognizes syntactically pure atomic expressions (literals, symbols, `quote`, and `__xa_vec_lit`).
pub fn xa_o2_pure_atom_p(e: Val) -> Val {
    (
        e.is_none() ||
        (
            numberp(e) ||
            (
                stringp(e) ||
                (
                    symbolp(e) ||
                    (
                        pairp(e) &&
                        (
                            symbolp(head(e)) &&
                            ((head(e).to_string() == "quote") || (head(e).to_string() == "__xa_vec_lit"))
                        )
                    )
                )
            )
        )
    )
}

/// Verifies an atomic expression is pure and (if a symbol) lexically bound or `t`, avoiding unbound-variable traps.
pub fn xa_o2_pure_atom_lex_p(e: Val, lex: Val) -> Val {
    if symbolp(e) {
        let nm = e.to_string();
        ((nm == "t") || (!((xa_sb_has_p(nm, lex)).is_none())))
    } else {
        xa_o2_pure_atom_p(e)
    }
}

/// Checks that every element in an argument list satisfies `xa-o2-pure-atom-lex-p`.
pub fn xa_o2_all_pure_lex_p(xs: Val, lex: Val) -> Val {
    if xs.is_none() {
        true
    } else if al_truthy(&(xa_o2_pure_atom_lex_p(head(xs), lex))) {
        xa_o2_all_pure_lex_p(tail(xs), lex)
    } else {
        None
    }
}

/// Tests whether an AST literal is an integer fitting in Alien's 61-bit tagged fixnum range.
pub fn xa_o2_fixnum_lit_p(x: Val) -> Val {
    (if numberp(x) { xa_fixnum_fits(x) } else { None })
}

/// Extracts the inner operand of an unshadowed 1-arg `(not x)` or `(null x)` call for `if` branch inversion.
pub fn xa_o2_not_call_arg(c: Val, shad: Val) -> Val {
    if (pairp(c) && symbolp(head(c)) && pairp(tail(c)) && tail(tail(c)).is_none()) {
        let hn = head(c).to_string();
        if (((hn == "not") || (hn == "null")) && (xa_o2_shadowed_p(hn, shad)).is_none()) {
            tail(c)
        } else {
            None
        }
    } else {
        None
    }
}

/// Tests whether an AST expression is statically truthy (unshadowed `t`, number, string, vector lit, or non-nil quote).
pub fn xa_o2_is_true_lit_p(x: Val, shad: Val) -> Val {
    if (((xa_sb_has_p("t", shad)).is_none() && al_eq(x, true)) || numberp(x) || stringp(x)) {
        true
    } else {
        (
            pairp(x) &&
            (
                symbolp(head(x)) &&
                (
                    (head(x).to_string() == "__xa_vec_lit") ||
                    ((head(x).to_string() == "quote") && (!((nth(1, x)).is_none())))
                )
            )
        )
    }
}

/// Bottom-up `-O2` `if` simplifier folding constant conditions and eliminating `(not ...)`/`(null ...)` by
/// swapping branches.
pub fn xa_o2_simplify_if(hd: Val, args: Val, argc: Val, shad: Val) -> Val {
    if (argc == 2) {
        let tst = head(args);
        let thn = nth(1, args);
        if al_truthy(&(xa_o2_is_true_lit_p(tst, shad))) {
            thn
        } else if al_truthy(&(xa_o2_is_false_lit_p(tst))) {
            None
        } else {
            let na = xa_o2_not_call_arg(tst, shad);
            if na.is_none() {
                cons(hd, args)
            } else {
                let x = head(na);
                if al_truthy(&(xa_o2_is_true_lit_p(x, shad))) {
                    None
                } else if al_truthy(&(xa_o2_is_false_lit_p(x))) {
                    thn
                } else {
                    vec![sym("if"), x, None, thn]
                }
            }
        }
    } else if (argc == 3) {
        let tst = head(args);
        let thn = nth(1, args);
        let els = nth(2, args);
        if al_truthy(&(xa_o2_is_true_lit_p(tst, shad))) {
            thn
        } else if al_truthy(&(xa_o2_is_false_lit_p(tst))) {
            els
        } else {
            let na = xa_o2_not_call_arg(tst, shad);
            if na.is_none() {
                cons(hd, args)
            } else {
                let x = head(na);
                if al_truthy(&(xa_o2_is_true_lit_p(x, shad))) {
                    els
                } else if al_truthy(&(xa_o2_is_false_lit_p(x))) {
                    thn
                } else {
                    vec![sym("if"), x, els, thn]
                }
            }
        }
    } else {
        cons(hd, args)
    }
}

/// Bottom-up `-O2` constant folder for 2-arg `fx*` arithmetic, comparisons, bitwise ops, and overflow-checked shifts.
pub fn xa_o2_simplify_fx2(hd: Val, hn: Val, a: Val, b: Val, shad: Val) -> Val {
    if ((hn == "fx+") || (hn == "fx-") || (hn == "fx*")) {
        if (al_truthy(&(xa_o2_fixnum_lit_p(a))) && al_truthy(&(xa_o2_fixnum_lit_p(b)))) {
            let r = (if (hn == "fx+") { (a + b) } else { (if (hn == "fx-") { (a - b) } else { (a * b) }) });
            if al_truthy(&(xa_fixnum_fits(r))) {
                r
            } else {
                vec![hd, a, b]
            }
        } else {
            vec![hd, a, b]
        }
    } else if ((hn == "fx<") || (hn == "fx>") || (hn == "fx<=") || (hn == "fx>=") || (hn == "fx=")) {
        if (al_truthy(&(xa_o2_fixnum_lit_p(a))) && al_truthy(&(xa_o2_fixnum_lit_p(b)))) {
            if (hn == "fx<") {
                if (a < b) {
                    vec![sym("quote"), true]
                } else {
                    None
                }
            } else if (hn == "fx>") {
                if (a > b) {
                    vec![sym("quote"), true]
                } else {
                    None
                }
            } else if (hn == "fx<=") {
                if (a <= b) {
                    vec![sym("quote"), true]
                } else {
                    None
                }
            } else if (hn == "fx>=") {
                if (a >= b) {
                    vec![sym("quote"), true]
                } else {
                    None
                }
            } else if (a == b) {
                vec![sym("quote"), true]
            } else {
                None
            }
        } else {
            vec![hd, a, b]
        }
    } else if ((hn == "fxand") || (hn == "fxor") || (hn == "fxxor")) {
        if (al_truthy(&(xa_o2_fixnum_lit_p(a))) && al_truthy(&(xa_o2_fixnum_lit_p(b)))) {
            let r = (if (hn == "fxand") { (a & b) } else { (if (hn == "fxor") { (a | b) } else { (a ^ b) }) });
            if al_truthy(&(xa_fixnum_fits(r))) {
                r
            } else {
                vec![hd, a, b]
            }
        } else {
            vec![hd, a, b]
        }
    } else if ((hn == "fxshl") || (hn == "fxshr")) {
        if (al_truthy(&(xa_o2_fixnum_lit_p(a))) &&
            al_truthy(&(xa_o2_fixnum_lit_p(b))) &&
            (b >= 0) &&
            (b <= 60)) {
            if (hn == "fxshl") {
                let r = al_wrap((a << (b & 63)));
                if (al_truthy(&(xa_fixnum_fits(r))) && ((r >> (b & 63)) == a)) {
                    r
                } else {
                    vec![hd, a, b]
                }
            } else {
                let r = (a >> (b & 63));
                if al_truthy(&(xa_fixnum_fits(r))) {
                    r
                } else {
                    vec![hd, a, b]
                }
            }
        } else {
            vec![hd, a, b]
        }
    } else {
        vec![hd, a, b]
    }
}

/// Bottom-up `-O2` scalar replacement (SRA): folds `car`/`cdr` of `cons`, `vec-ref`/`at`/raw-ref of
/// constructors, and `vec-len`/`len` when discarded args are pure.
pub fn xa_o2_simplify_sra(hd: Val, hn: Val, args: Val, argc: Val, shad: Val) -> Val {
    if ((argc == 1) && ((hn == "car") || (hn == "cdr"))) {
        let inner = head(args);
        if (pairp(inner) &&
            symbolp(head(inner)) &&
            (xa_o2_shadowed_p(head(inner).to_string(), shad)).is_none() &&
            (head(inner).to_string() == "cons") &&
            (xa_list_len(tail(inner)) == 2)) {
            let a = nth(1, inner);
            let b = nth(2, inner);
            if (hn == "car") {
                if al_truthy(&(xa_o2_pure_atom_lex_p(b, shad))) {
                    a
                } else {
                    cons(hd, args)
                }
            } else if al_truthy(&(xa_o2_pure_atom_lex_p(a, shad))) {
                b
            } else {
                cons(hd, args)
            }
        } else {
            cons(hd, args)
        }
    } else if ((argc == 2) &&
        ((hn == "vec-ref") || (hn == "at") || (hn == "__xa_raw_f64_ref") || (hn == "__xa_raw_i64_ref"))) {
        let varg = head(args);
        let idx = nth(1, args);
        if (pairp(varg) &&
            symbolp(head(varg)) &&
            (xa_o2_shadowed_p(head(varg).to_string(), shad)).is_none() &&
            al_truthy(&((if (hn == "__xa_raw_f64_ref") { (head(varg).to_string() == "__xa_raw_f64_struct") } else { (if (hn == "__xa_raw_i64_ref") { (head(varg).to_string() == "__xa_raw_i64_struct") } else { (head(varg).to_string() == "vec") }) })))) {
            let vargs = tail(varg);
            let minidx = (if ((hn == "__xa_raw_f64_ref") || (hn == "__xa_raw_i64_ref")) { 1 } else { 0 });
            if (numberp(idx) &&
                (idx >= minidx) &&
                (idx < xa_list_len(vargs)) &&
                al_truthy(&(xa_o2_all_pure_lex_p(vargs, shad)))) {
                nth(idx, vargs)
            } else {
                cons(hd, args)
            }
        } else {
            cons(hd, args)
        }
    } else if ((argc == 1) && ((hn == "vec-len") || (hn == "len"))) {
        let varg = head(args);
        if (pairp(varg) &&
            symbolp(head(varg)) &&
            (xa_o2_shadowed_p(head(varg).to_string(), shad)).is_none() &&
            ((head(varg).to_string() == "vec") ||
                (head(varg).to_string() == "__xa_raw_f64_struct") ||
                (head(varg).to_string() == "__xa_raw_i64_struct"))) {
            let vargs = tail(varg);
            if al_truthy(&(xa_o2_all_pure_lex_p(vargs, shad))) {
                xa_list_len(vargs)
            } else {
                cons(hd, args)
            }
        } else {
            cons(hd, args)
        }
    } else {
        cons(hd, args)
    }
}

/// Recognizes compile-time constant atomic expressions (nil, numbers, strings, `quote`, `__xa_vec_lit`).
pub fn xa_o2_const_atom_p(e: Val) -> Val {
    (
        e.is_none() ||
        (
            numberp(e) ||
            (
                stringp(e) ||
                (
                    pairp(e) &&
                    (
                        symbolp(head(e)) &&
                        ((head(e).to_string() == "quote") || (head(e).to_string() == "__xa_vec_lit"))
                    )
                )
            )
        )
    )
}

/// Checks whether a builtin/special name is shadowed either lexically (`hn`) or flow-insensitively (`" b:<hn>"`).
pub fn xa_o2_shadowed_p(hn: Val, shad: Val) -> Val {
    (
        (!((xa_sb_has_p(hn, shad)).is_none())) ||
        (!((xa_sb_has_p(concat(" b:", hn), shad)).is_none()))
    )
}

/// Builtin-name shadowing, flow-insensitive per function: every parameter / let / let* / mv-let / lambda binder
/// named like a builtin and every user function named like a builtin is recorded under " b:<name>", so no
/// -O2 rewrite or analysis keyed on a builtin name fires where a local or user definition wins (Lisp-1).
/// Marks a builtin name under `" b:<name>"` in the flow-insensitive shadow set if it matches an entry in
/// `xa-builtin-info`.
pub fn xa_o2_bshad_put(nm: Val, acc: Val) -> Val {
    if xa_builtin_info(nm).is_none() {
        acc
    } else {
        xa_avl_put(concat(" b:", nm), true, acc)
    }
}

/// Records any parameter or binder names that shadow builtins into the `" b:"` shadow set.
pub fn xa_o2_bshad_names(nms: Val, acc: Val) -> Val {
    if nms.is_none() {
        acc
    } else {
        let p = head(nms);
        xa_o2_bshad_names(tail(nms), xa_o2_bshad_put((if pairp(p) { head(p) } else { p }).to_string(), acc))
    }
}

/// Records any `let`/`let*` binding variable names that shadow builtins into the `" b:"` shadow set.
pub fn xa_o2_bshad_bnds(bnds: Val, acc: Val) -> Val {
    if bnds.is_none() {
        acc
    } else {
        xa_o2_bshad_bnds(tail(bnds), xa_o2_bshad_put(xa_mac_bnd_var(head(bnds)).to_string(), acc))
    }
}

/// Records all top-level user function names that shadow builtins into the `" b:"` shadow set.
pub fn xa_o2_bshad_fns(fnames: Val, acc: Val) -> Val {
    if fnames.is_none() {
        acc
    } else {
        xa_o2_bshad_fns(tail(fnames), xa_o2_bshad_put(head(fnames).to_string(), acc))
    }
}

/// Explicit-stack scan collecting every local binder in a function body that shadows a builtin name (Lisp-1 hygiene).
pub fn xa_o2_bshad_loop(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let expr = head(stk);
        let rem = tail(stk);
        if pairp(expr).is_none() {
            xa_o2_bshad_loop(rem, acc)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xa_o2_bshad_loop(xa_rev_prepend(expr, rem), acc)
            } else {
                let hn = hd.to_string();
                if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                    xa_o2_bshad_loop(rem, acc)
                } else if ((hn == "let") || (hn == "let*")) {
                    xa_o2_bshad_loop(xa_rev_prepend(tail(args), xa_push_mc_rhss(head(args), rem)), xa_o2_bshad_bnds(head(args), acc))
                } else if (hn == "mv-let") {
                    xa_o2_bshad_loop(cons(nth(1, args), xa_rev_prepend(tail(tail(args)), rem)), xa_o2_bshad_names(head(args), acc))
                } else if (hn == "lambda") {
                    xa_o2_bshad_loop(xa_rev_prepend(tail(args), rem), xa_o2_bshad_names(head(args), acc))
                } else if (hn == "cond") {
                    xa_o2_bshad_loop(xa_leaf_cond_push(args, rem), acc)
                } else if (hn == "case") {
                    xa_o2_bshad_loop(cons(head(args), xa_ref_scan_push_case(tail(args), rem)), acc)
                } else {
                    xa_o2_bshad_loop(xa_rev_prepend(args, rem), acc)
                }
            }
        }
    }
}

/// Matches a 3-arg `(slice s i j)` subexpression only when neither the consumer op nor `slice` is shadowed.
pub fn xa_o2_slice_call_sh(expr: Val, hn: Val, shad: Val) -> Val {
    if (al_truthy(&(xa_o2_shadowed_p(hn, shad))) || al_truthy(&(xa_o2_shadowed_p("slice", shad)))) {
        None
    } else {
        xa_o2_slice_call_p(expr)
    }
}

/// Fuses immediate `(consumer (slice s i j))` calls directly into zero-allocation `__xa_str_range_*` /
/// `__xa_map_get_str_range` ops.
pub fn xa_o2_simplify_slice_call(hd: Val, hn: Val, args: Val, argc: Val, shad: Val) -> Val {
    if ((argc == 1) && ((hn == "slice-to-symbol") || (hn == "sym"))) {
        let sl = xa_o2_slice_call_sh(head(args), hn, shad);
        if sl.is_none() {
            cons(hd, args)
        } else {
            cons(sym("__xa_str_range_to_sym"), sl)
        }
    } else if ((argc == 1) && ((hn == "slice-to-string") || (hn == "str"))) {
        let sl = xa_o2_slice_call_sh(head(args), hn, shad);
        if sl.is_none() {
            cons(hd, args)
        } else {
            cons(sym("__xa_str_range_to_str"), sl)
        }
    } else if ((argc == 2) && ((hn == "map-get") || (hn == "get"))) {
        let sl = xa_o2_slice_call_sh(nth(1, args), hn, shad);
        if sl.is_none() {
            cons(hd, args)
        } else {
            cons(sym("__xa_map_get_str_range"), cons(head(args), sl))
        }
    } else if ((argc == 2) && (hn == "slice-eq")) {
        let sl1 = xa_o2_slice_call_sh(head(args), hn, shad);
        if (sl1.is_none().is_none() && al_truthy(&(xa_o2_trapfree_pure_p(nth(1, args), shad)))) {
            xa_append_fast(cons(sym("__xa_str_range_eq"), sl1), vec![nth(1, args)])
        } else {
            let sl2 = xa_o2_slice_call_sh(nth(1, args), hn, shad);
            if (sl2.is_none().is_none() && al_truthy(&(xa_o2_const_atom_p(head(args))))) {
                xa_append_fast(cons(sym("__xa_str_range_eq"), sl2), vec![head(args)])
            } else {
                cons(hd, args)
            }
        }
    } else {
        cons(hd, args)
    }
}

/// Extracts the quoted symbol from a 1-arg `(quote sym)` expression, or nil otherwise.
pub fn xa_o2_eq_sym_q(e: Val) -> Val {
    if (pairp(e) &&
        symbolp(head(e)) &&
        (head(e).to_string() == "quote") &&
        pairp(tail(e)) &&
        tail(tail(e)).is_none() &&
        symbolp(nth(1, e))) {
        nth(1, e)
    } else {
        None
    }
}

/// Normalizes an `eq`-comparable constant (`nil`, unshadowed `t`, fixnum, or quoted nil/symbol/fixnum) into
/// a tagged key.
pub fn xa_o2_const_eq_key(e: Val, shad: Val) -> Val {
    if e.is_none() {
        cons(None, 0)
    } else if (al_eq(e, true) && (xa_sb_has_p("t", shad)).is_none()) {
        cons(sym("sym"), "t")
    } else if (numberp(e) && al_truthy(&(xa_fixnum_fits(e)))) {
        cons(sym("fix"), e)
    } else if (pairp(e) &&
        symbolp(head(e)) &&
        (head(e).to_string() == "quote") &&
        pairp(tail(e)) &&
        tail(tail(e)).is_none()) {
        let qv = nth(1, e);
        if qv.is_none() {
            cons(None, 0)
        } else if symbolp(qv) {
            cons(sym("sym"), string_downcase(qv.to_string()))
        } else if (numberp(qv) && al_truthy(&(xa_fixnum_fits(qv)))) {
            cons(sym("fix"), qv)
        } else {
            None
        }
    } else {
        None
    }
}

/// Constant-folds `(eq k1 k2)` when both operands normalize to constant `eq` keys.
pub fn xa_o2_simplify_eq(hd: Val, args: Val, argc: Val, shad: Val) -> Val {
    if (!(argc == 2)) {
        cons(hd, args)
    } else {
        let k1 = xa_o2_const_eq_key(head(args), shad);
        if k1.is_none() {
            cons(hd, args)
        } else {
            let k2 = xa_o2_const_eq_key(nth(1, args), shad);
            if k2.is_none() {
                cons(hd, args)
            } else if (k1 == k2) {
                vec![sym("quote"), true]
            } else {
                None
            }
        }
    }
}

/// Simplifies `and` operands by dropping constant truthy prefixes and truncating at the first constant `nil`.
pub fn xa_o2_simplify_and_loop(xs: Val, acc: Val, shad: Val) -> Val {
    if xs.is_none() {
        vec![sym("quote"), true]
    } else {
        let x = head(xs);
        if tail(xs).is_none() {
            if acc.is_none() {
                x
            } else {
                cons(sym("and"), reverse(cons(x, acc)))
            }
        } else if al_truthy(&(xa_o2_is_true_lit_p(x, shad))) {
            xa_o2_simplify_and_loop(tail(xs), acc, shad)
        } else if al_truthy(&(xa_o2_is_false_lit_p(x))) {
            if acc.is_none() {
                None
            } else {
                cons(sym("and"), reverse(cons(None, acc)))
            }
        } else {
            xa_o2_simplify_and_loop(tail(xs), cons(x, acc), shad)
        }
    }
}

/// Bottom-up `-O2` short-circuit simplifier for `(and ...)`.
pub fn xa_o2_simplify_and(args: Val, shad: Val) -> Val {
    xa_o2_simplify_and_loop(args, None, shad)
}

/// Simplifies `or` operands by dropping constant `nil` prefixes and truncating at the first constant truthy literal.
pub fn xa_o2_simplify_or_loop(xs: Val, acc: Val, shad: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let x = head(xs);
        if tail(xs).is_none() {
            if acc.is_none() {
                x
            } else {
                cons(sym("or"), reverse(cons(x, acc)))
            }
        } else if al_truthy(&(xa_o2_is_false_lit_p(x))) {
            xa_o2_simplify_or_loop(tail(xs), acc, shad)
        } else if al_truthy(&(xa_o2_is_true_lit_p(x, shad))) {
            if acc.is_none() {
                x
            } else {
                cons(sym("or"), reverse(cons(x, acc)))
            }
        } else {
            xa_o2_simplify_or_loop(tail(xs), cons(x, acc), shad)
        }
    }
}

/// Bottom-up `-O2` short-circuit simplifier for `(or ...)`.
pub fn xa_o2_simplify_or(args: Val, shad: Val) -> Val {
    xa_o2_simplify_or_loop(args, None, shad)
}

/// Encodes a `case` clause key datum (nil, fixnum, symbol) into the same tagged key space as `xa-o2-const-eq-key`.
pub fn xa_o2_case_datum_key(d: Val) -> Val {
    if d.is_none() {
        cons(None, 0)
    } else if (numberp(d) && al_truthy(&(xa_fixnum_fits(d)))) {
        cons(sym("fix"), d)
    } else if symbolp(d) {
        cons(sym("sym"), string_downcase(d.to_string()))
    } else {
        None
    }
}

/// Checks whether a constant scrutinee key matches any datum in a `case` arm's key list (bailing on unanalyzable keys).
pub fn xa_o2_case_datums_match(k: Val, ds: Val) -> Val {
    if ds.is_none() {
        cons(true, None)
    } else {
        let dk = xa_o2_case_datum_key(head(ds));
        if dk.is_none() {
            None
        } else if (k == dk) {
            cons(true, true)
        } else {
            xa_o2_case_datums_match(k, tail(ds))
        }
    }
}

/// Resolves a constant `case` scrutinee against clauses in order to select the matching arm or `else`/`t` default.
pub fn xa_o2_case_find_loop(k: Val, cls: Val) -> Val {
    if cls.is_none() {
        cons(true, vec![None])
    } else {
        let cl = head(cls);
        if (pairp(cl).is_none() || pairp(tail(cl)).is_none()) {
            None
        } else {
            let hd = head(cl);
            let body = tail(cl);
            if (symbolp(hd) && ((hd.to_string() == "else") || (hd.to_string() == "t"))) {
                cons(true, body)
            } else {
                let ds = (if hd.is_none() { None } else { (if pairp(hd) { hd } else { vec![hd] }) });
                let mr = xa_o2_case_datums_match(k, ds);
                if mr.is_none() {
                    None
                } else if al_truthy(&(tail(mr))) {
                    cons(true, body)
                } else {
                    xa_o2_case_find_loop(k, tail(cls))
                }
            }
        }
    }
}

/// Constant-folds `(case const-key ...)` into the selected clause body when `case` is unshadowed and keys
/// are analyzable.
pub fn xa_o2_simplify_case(hd: Val, keye: Val, cls: Val, shad: Val) -> Val {
    if (cls.is_none() || (!((xa_o2_shadowed_p("case", shad)).is_none()))) {
        cons(hd, cons(keye, cls))
    } else {
        let k = xa_o2_const_eq_key(keye, shad);
        if k.is_none() {
            cons(hd, cons(keye, cls))
        } else {
            let hit = xa_o2_case_find_loop(k, cls);
            if hit.is_none() {
                cons(hd, cons(keye, cls))
            } else {
                xa_mac_mk_progn(tail(hit))
            }
        }
    }
}

/// Entry point for `-O2` bottom-up call simplification, bypassing non-special calls when the head is shadowed.
pub fn xa_o2_simplify_call(hd: Val, args: Val, shad: Val) -> Val {
    let hn = hd.to_string();
    if ((hn == "if").is_none() &&
        (hn == "and").is_none() &&
        (hn == "or").is_none() &&
        al_truthy(&(xa_o2_shadowed_p(hn, shad)))) {
        cons(hd, args)
    } else {
        xa_o2_simplify_call_core(hd, args, shad)
    }
}

/// Dispatches bottom-up `-O2` simplifications across `if`, `and`, `or`, `eq`, `fx*` folding, SRA, and slice fusion.
pub fn xa_o2_simplify_call_core(hd: Val, args: Val, shad: Val) -> Val {
    let hn = hd.to_string();
    let argc = xa_list_len(args);
    if (hn == "if") {
        xa_o2_simplify_if(hd, args, argc, shad)
    } else if (hn == "and") {
        xa_o2_simplify_and(args, shad)
    } else if (hn == "or") {
        xa_o2_simplify_or(args, shad)
    } else if al_truthy(&(xa_avl_get(hn, shad))) {
        cons(hd, args)
    } else if (hn == "eq") {
        xa_o2_simplify_eq(hd, args, argc, shad)
    } else if ((argc == 2) &&
        ((hn == "fx+") ||
            (hn == "fx-") ||
            (hn == "fx*") ||
            (hn == "fx<") ||
            (hn == "fx>") ||
            (hn == "fx<=") ||
            (hn == "fx>=") ||
            (hn == "fx=") ||
            (hn == "fxand") ||
            (hn == "fxor") ||
            (hn == "fxxor") ||
            (hn == "fxshl") ||
            (hn == "fxshr"))) {
        xa_o2_simplify_fx2(hd, hn, head(args), nth(1, args), shad)
    } else if ((hn == "car") ||
        (hn == "cdr") ||
        (hn == "vec-ref") ||
        (hn == "at") ||
        (hn == "vec-len") ||
        (hn == "len") ||
        (hn == "__xa_raw_f64_ref") ||
        (hn == "__xa_raw_i64_ref")) {
        xa_o2_simplify_sra(hd, hn, args, argc, shad)
    } else {
        xa_o2_simplify_slice_call(hd, hn, args, argc, shad)
    }
}

/// Lowers `(mv-let (v1 ... vn) (values e1 ... en) body...)` with matching arity directly into a plain `let`.
pub fn xa_o2_simplify_mvlet(vars: Val, prod: Val, body: Val) -> Val {
    if (pairp(prod) && symbolp(head(prod)) && (head(prod).to_string() == "values")) {
        if (xa_list_len(vars) == xa_list_len(tail(prod))) {
            cons(sym("let"), cons(xa_air_l_ap_binds(vars, tail(prod), None), body))
        } else {
            cons(sym("mv-let"), cons(vars, cons(prod, body)))
        }
    } else {
        cons(sym("mv-let"), cons(vars, cons(prod, body)))
    }
}

/// Checks whether any sibling `let` binding other than index `idx` binds `nm` (guarding against
/// duplicate-binder hazards).
pub fn xa_o2_let_other_binds_p(bnds: Val, idx: Val, cur: Val, nm: Val) -> Val {
    if nm.is_none() {
        None
    } else if bnds.is_none() {
        None
    } else if (cur == idx) {
        xa_o2_let_other_binds_p(tail(bnds), idx, (cur + 1), nm)
    } else if (xa_mac_bnd_var(head(bnds)).to_string() == nm) {
        true
    } else {
        xa_o2_let_other_binds_p(tail(bnds), idx, (cur + 1), nm)
    }
}

/// Builtins (`list`, `vec`, `cons`, `eq`, type predicates) guaranteed never to raise a runtime error
/// regardless of operand values.
pub fn xa_o2_trapfree_op_p(hn: Val, argc: Val) -> Val {
    if al_truthy(&(xa_str_in(hn, "list", "vec"))) {
        true
    } else if (argc == 1) {
        xa_str_in(
            hn,
            "null",
            "not",
            "pairp",
            "symbolp",
            "stringp",
            "numberp",
            "vecp",
            "__xa_plain_vec_p",
            "mapp",
            "f64p",
            "slicep",
            "pidp",
            "futurep"
        )
    } else if (argc == 3) {
        xa_str_in(hn, "__xa_raw_f64_struct_p", "__xa_raw_i64_struct_p")
    } else {
        (if (argc == 2) { xa_str_in(hn, "cons", "eq") } else { None })
    }
}

/// Checks whether an expression is a trap-free pure atom or single-level trap-free builtin call over pure lexical atoms.
pub fn xa_o2_trapfree_pure_p(expr: Val, lex: Val) -> Val {
    if al_truthy(&(xa_o2_pure_atom_lex_p(expr, lex))) {
        true
    } else if (pairp(expr) && symbolp(head(expr))) {
        let hn = head(expr).to_string();
        let args = tail(expr);
        if (xa_o2_shadowed_p(hn, lex)).is_none() {
            if al_truthy(&(xa_o2_trapfree_op_p(hn, xa_list_len(args)))) {
                xa_o2_all_pure_lex_p(args, lex)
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

/// Shared user-function purity check (fid > 0, non-nil body, untraced, cmask = 0, no fncaps, not !dyn).
pub fn xa_o2_funs_pure_raw_p(fname: Val, funs: Val, fncaps: Val, globs: Val, tfn: Val) -> Val {
    if (fname.is_none() || (fname.len() == 0)) {
        None
    } else if al_truthy(&(xa_trace_matches_p(tfn, fname))) {
        None
    } else {
        let frec = xa_sb_get_val(fname, funs);
        if frec.is_none() {
            None
        } else if ((head(frec) <= 0) || (nth(3, frec)).is_none()) {
            None
        } else {
            let chit = xa_sb_get(fname, fncaps);
            let cspec = (if (chit.is_none() || tail(chit).is_none()) { None } else { tail(chit) });
            let dcaps = (if cspec.is_none() { None } else { head(cspec) });
            if (!dcaps.is_none()) {
                None
            } else {
                let xhit = (if globs.is_none() { None } else { xa_sb_get(concat(" ?xf ", string_downcase(fname)), globs) });
                if xhit.is_none() {
                    true
                } else {
                    (numberp(tail(xhit)) && (tail(xhit) == 0))
                }
            }
        }
    }
}

/// Verifies an inferred argument type satisfies a callee parameter type without risking a runtime type trap.
pub fn xa_o2_tf_typ_match_p(arg: Val, atyp: Val, pt: Val, stypes: Val) -> Val {
    if (pt.is_none() || (pt == 0) || (pt == "bool")) {
        true
    } else if (atyp == pt) {
        true
    } else if ((pt == "vec") &&
        al_truthy(&(xa_typ_is_struct_p(atyp))) &&
        (!((xa_typ_stypes_rec(atyp, stypes)).is_none()))) {
        true
    } else {
        ((pt == "list") && ((atyp == "pair") || arg.is_none()))
    }
}

/// Checks whether a type denotes a non-generic 1–6 field all-`i64` raw struct (whose fields can hold full
/// 64-bit ints, not just 61-bit fixnums).
pub fn xa_o2_raw_i64_struct_p(tp: Val, stypes: Val) -> Val {
    if (stringp(tp).is_none() || stypes.is_none() || al_truthy(&(xa_typ_stypes_generic_p(tp, stypes)))) {
        None
    } else {
        let rec = xa_typ_stypes_rec(tp, stypes);
        if (rec.is_none() || (head(rec) < 0)) {
            None
        } else {
            let nf = head(rec);
            if (nf >= 1) {
                (if (nf <= 6) { xa_typ_all_i64_fields_p(tail(rec)) } else { None })
            } else {
                None
            }
        }
    }
}

/// Detects pre-`-O2` generated constructors/updaters of raw-i64 structs whose `i64` parameters may legitimately
/// receive full 64-bit bigints.
pub fn xa_o2_raw_i64_ctor_body_p(fname: Val, body: Val, typtbl: Val) -> Val {
    if (typtbl.is_none() || (fname.len() == 0)) {
        None
    } else {
        let ftypes = head(typtbl);
        let stypes = head(tail(typtbl));
        let fhit = xa_sb_get_val(fname, ftypes);
        let rt = (if fhit.is_none() { 0 } else { tail(fhit) });
        if (!((xa_o2_raw_i64_struct_p(rt, stypes)).is_none())) {
            xa_typ_stypes_has_ri64_ctor_p(fname, body, stypes)
        } else {
            None
        }
    }
}

/// Seeds the strict-61-bit-fixnum environment (`sfenv`) from unmutated `i64` parameters (disabled for
/// raw-i64 struct ctors).
pub fn xa_o2_sfenv_init_params(params: Val, ptypes: Val, allowbig: Val, mset: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let pn = head(params).to_string();
        let pt = (if ptypes.is_none() { 0 } else { head(ptypes) });
        let rpt = (if ptypes.is_none() { None } else { tail(ptypes) });
        let ok = (allowbig.is_none() && ((xa_sb_has_p(pn, mset)).is_none() && (pt == 1)));
        xa_o2_sfenv_init_params(tail(params), rpt, allowbig, mset, xa_avl_put(pn, (if al_truthy(&(ok)) { true } else { None }), acc))
    }
}

/// Clears strict-fixnum knowledge for newly bound local variables (`mv-let`) in `sfenv`.
pub fn xa_o2_sfenv_shadow(syms: Val, sfenv: Val) -> Val {
    if (syms.is_none() || pairp(syms).is_none()) {
        sfenv
    } else {
        let s = head(syms);
        let nsf = (if symbolp(s) { xa_avl_put(s.to_string(), None, sfenv) } else { (if stringp(s) { xa_avl_put(s, None, sfenv) } else { sfenv }) });
        xa_o2_sfenv_shadow(tail(syms), nsf)
    }
}

/// Length builtins guaranteed to return a non-negative 61-bit fixnum whenever their argument has the
/// matching container type.
pub fn xa_o2_sf_len_op_p(hn: Val) -> Val {
    xa_str_in(
        hn,
        "len",
        "string-length",
        "vec-len",
        "map-len",
        "slice-len",
        "i64-vec-len",
        "f64-vec-len",
        "f32-vec-len",
        "i32-vec-len",
        "u8-vec-len"
    )
}

/// Fixnum arithmetic/bitwise ops whose outputs remain strict 61-bit fixnums when all operands are strict fixnums.
pub fn xa_o2_sf_fx_op_p(hn: Val, argc: Val) -> Val {
    if (hn == "fx-") {
        ((argc == 1) || (argc == 2))
    } else {
        if (argc == 2) {
            xa_str_in(hn, "fx+", "fx*", "fxand", "fxor", "fxxor", "fxshl", "fxshr", "fxmulhi")
        } else {
            None
        }
    }
}

/// Small-integer element/char-code builtins whose results always fit in a 61-bit tagged fixnum.
pub fn xa_o2_sf_small_int_bi_p(hn: Val, argc: Val) -> Val {
    if ((argc == 1) && (hn == "char-code")) {
        true
    } else {
        if (argc == 2) {
            al_or(
                xa_word_pure2_p(hn),
                || xa_str_in(hn, "i32-vec-ref", "u8-vec-ref", "char-code-at", "byte")
            )
        } else {
            None
        }
    }
}

/// Collects `cond` branch tails up to an unconditional default (`t`/`else`/`otherwise`) for strict-fixnum proof.
pub fn xa_o2_sf_cond_exprs(cls: Val, lex: Val, funs: Val, globs: Val, acc: Val) -> Val {
    if cls.is_none() {
        None
    } else {
        let cl = head(cls);
        if (pairp(cl).is_none() || xa_asm_proper_list_p(cl).is_none() || pairp(tail(cl)).is_none()) {
            None
        } else {
            let tst = head(cl);
            let nacc = cons(xa_typ_last_expr(tail(cl)), acc);
            if (al_truthy(&(xa_cond_is_default_p(tst, xa_avl_get("t", lex)))) ||
                al_truthy(&(xa_o2_tf_cond_kw_p(tst, lex, funs, globs)))) {
                reverse(nacc)
            } else {
                xa_o2_sf_cond_exprs(tail(cls), lex, funs, globs, nacc)
            }
        }
    }
}

/// Explicit-stack analyzer proving an expression is strictly a 61-bit fixnum (never a heap bigint), ensuring
/// `fx*` ops cannot trap.
pub fn xa_o2_sf_eval(expr: Val, sfenv: Val, lex: Val, tenv: Val, kstk: Val, sfctx: Val) -> Val {
    if numberp(expr) {
        xa_o2_sf_cont(xa_fixnum_fits(expr), kstk, sfctx)
    } else if (expr.is_none() || stringp(expr) || al_eq(expr, true)) {
        xa_o2_sf_cont(None, kstk, sfctx)
    } else if symbolp(expr) {
        let nm = expr.to_string();
        let mset = nth(3, nth(1, sfctx));
        xa_o2_sf_cont((if (xa_sb_has_p(nm, mset)).is_none() { xa_o2_bce_avl_true(nm, sfenv) } else { None }), kstk, sfctx)
    } else if (pairp(expr).is_none() || xa_asm_proper_list_p(expr).is_none() || symbolp(head(expr)).is_none()) {
        xa_o2_sf_cont(None, kstk, sfctx)
    } else {
        let hn = head(expr).to_string();
        let args = tail(expr);
        let argc = xa_list_len(args);
        if (hn == "quote") {
            xa_o2_sf_cont(if (argc == 1) {
                (if numberp(head(args)) { xa_fixnum_fits(head(args)) } else { None })
            } else {
                None
            }, kstk, sfctx)
        } else if ((hn == "progn") || (hn == "with-arena")) {
            if args.is_none() {
                xa_o2_sf_cont(None, kstk, sfctx)
            } else {
                xa_o2_sf_eval(xa_typ_last_expr(args), sfenv, lex, tenv, kstk, sfctx)
            }
        } else if (hn == "__xa_uniq") {
            if pairp(tail(args)) {
                xa_o2_sf_eval(nth(1, args), sfenv, lex, tenv, kstk, sfctx)
            } else {
                xa_o2_sf_cont(None, kstk, sfctx)
            }
        } else if (hn == "if") {
            if (argc == 3) {
                xa_o2_sf_eval(nth(1, args), sfenv, lex, tenv, cons(vec![0, vec![nth(2, args)], sfenv, lex, tenv], kstk), sfctx)
            } else {
                xa_o2_sf_cont(None, kstk, sfctx)
            }
        } else if (hn == "cond") {
            let tstate = nth(1, sfctx);
            let es = xa_o2_sf_cond_exprs(args, lex, nth(5, tstate), nth(2, sfctx), None);
            if es.is_none() {
                xa_o2_sf_cont(None, kstk, sfctx)
            } else {
                xa_o2_sf_eval(head(es), sfenv, lex, tenv, cons(vec![0, tail(es), sfenv, lex, tenv], kstk), sfctx)
            }
        } else if (hn == "case") {
            if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                xa_o2_sf_cont(None, kstk, sfctx)
            } else {
                let es = xa_typ_case_exprs(tail(args), None, None);
                if es.is_none() {
                    xa_o2_sf_cont(None, kstk, sfctx)
                } else {
                    xa_o2_sf_eval(head(es), sfenv, lex, tenv, cons(vec![0, tail(es), sfenv, lex, tenv], kstk), sfctx)
                }
            }
        } else if (hn == "let") {
            if (pairp(args).is_none() ||
                pairp(tail(args)).is_none() ||
                xa_o2_sc_let_bnds_ok_p(head(args)).is_none()) {
                xa_o2_sf_cont(None, kstk, sfctx)
            } else {
                let bnds = head(args);
                let lastb = xa_typ_last_expr(tail(args));
                if bnds.is_none() {
                    xa_o2_sf_eval(lastb, sfenv, lex, tenv, kstk, sfctx)
                } else {
                    let b0 = head(bnds);
                    let v0 = xa_mac_bnd_var(b0).to_string();
                    let rhs0 = nth(1, b0);
                    xa_o2_sf_eval(rhs0, sfenv, lex, tenv, cons(vec![1, v0, rhs0, tail(bnds), bnds, lastb, sfenv, lex, tenv, sfenv, lex, tenv], kstk), sfctx)
                }
            }
        } else if (hn == "let*") {
            if (pairp(args).is_none() ||
                pairp(tail(args)).is_none() ||
                xa_o2_sc_let_bnds_ok_p(head(args)).is_none()) {
                xa_o2_sf_cont(None, kstk, sfctx)
            } else {
                let bnds = head(args);
                let lastb = xa_typ_last_expr(tail(args));
                if bnds.is_none() {
                    xa_o2_sf_eval(lastb, sfenv, lex, tenv, kstk, sfctx)
                } else {
                    let b0 = head(bnds);
                    let v0 = xa_mac_bnd_var(b0).to_string();
                    let rhs0 = nth(1, b0);
                    xa_o2_sf_eval(rhs0, sfenv, lex, tenv, cons(vec![2, v0, rhs0, tail(bnds), lastb, sfenv, lex, tenv], kstk), sfctx)
                }
            }
        } else if (hn == "mv-let") {
            if (pairp(args).is_none() ||
                pairp(tail(args)).is_none() ||
                pairp(tail(tail(args))).is_none() ||
                xa_asm_proper_list_p(head(args)).is_none() ||
                xa_o2_sc_all_syms_p(head(args)).is_none()) {
                xa_o2_sf_cont(None, kstk, sfctx)
            } else {
                let vars = head(args);
                let nsf = xa_o2_sfenv_shadow(vars, sfenv);
                let nlex = xa_sym_set_add_list(vars, lex);
                let ntenv = xa_typ_env_shadow(vars, tenv);
                xa_o2_sf_eval(xa_typ_last_expr(tail(tail(args))), nsf, nlex, ntenv, kstk, sfctx)
            }
        } else if ((hn == "or") ||
            (al_truthy(&(xa_o2_sf_fx_op_p(hn, argc))) &&
                (xa_sb_has_p(hn, lex)).is_none() &&
                (xa_sb_has_p(hn, nth(5, nth(1, sfctx)))).is_none())) {
            if args.is_none() {
                xa_o2_sf_cont(None, kstk, sfctx)
            } else {
                xa_o2_sf_eval(head(args), sfenv, lex, tenv, cons(vec![0, tail(args), sfenv, lex, tenv], kstk), sfctx)
            }
        } else if (al_truthy(&(xa_o2_special_head_p(hn))) || (!((xa_sb_has_p(hn, lex)).is_none()))) {
            xa_o2_sf_cont(None, kstk, sfctx)
        } else {
            let totalset = nth(0, sfctx);
            let tstate = nth(1, sfctx);
            let funs = nth(5, tstate);
            let frec = xa_sb_get_val(hn, funs);
            if (!frec.is_none()) {
                let ftypes = nth(1, tstate);
                let fthit = xa_sb_get_val(hn, ftypes);
                let okfn = if (!totalset.is_none()) {
                    if (!(hn == head(tstate))) {
                        if al_truthy(&(xa_sb_has_p(hn, totalset))) {
                            ((argc == nth(1, frec)) && ((!fthit.is_none()) && (tail(fthit) == 1)))
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                };
                xa_o2_sf_cont(okfn, kstk, sfctx)
            } else if al_truthy(&(xa_o2_shadowed_p(hn, lex))) {
                xa_o2_sf_cont(None, kstk, sfctx)
            } else if ((argc == 1) && al_truthy(&(xa_o2_sf_len_op_p(hn)))) {
                xa_o2_sf_cont(xa_o2_tf_len_typ_p(hn, xa_typ_infer_val(head(args), tenv, tstate)), kstk, sfctx)
            } else {
                xa_o2_sf_cont(xa_o2_sf_small_int_bi_p(hn, argc), kstk, sfctx)
            }
        }
    }
}

/// Continuation handler for `xa-o2-sf-eval` conjoining branch fixnum proofs and tracking `let`/`let*` bindings.
pub fn xa_o2_sf_cont(val: Val, kstk: Val, sfctx: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            if val.is_none() {
                xa_o2_sf_cont(None, rem, sfctx)
            } else {
                let todo = nth(1, fr);
                if todo.is_none() {
                    xa_o2_sf_cont(true, rem, sfctx)
                } else {
                    xa_o2_sf_eval(head(todo), nth(2, fr), nth(3, fr), nth(4, fr), cons(vec![0, tail(todo), nth(2, fr), nth(3, fr), nth(4, fr)], rem), sfctx)
                }
            }
        } else {
            let tstate = nth(1, sfctx);
            let mset = nth(3, tstate);
            if (kind == 1) {
                let vn = nth(1, fr);
                let rhs = nth(2, fr);
                let btodo = nth(3, fr);
                let allb = nth(4, fr);
                let lastb = nth(5, fr);
                let osf = nth(6, fr);
                let olex = nth(7, fr);
                let otenv = nth(8, fr);
                let dupp = (xa_o2_bce_count_bnd(allb, vn, 0) > 1);
                let ismut = (!((xa_sb_has_p(vn, mset)).is_none()));
                let nsf = xa_avl_put(
                    vn,
                    (if (dupp.is_none() && ismut.is_none() && al_truthy(&(val))) { true } else { None }),
                    nth(9, fr)
                );
                let nlex = xa_avl_put(vn, true, nth(10, fr));
                let ntenv = xa_avl_put(
                    vn,
                    (if al_truthy(&(ismut)) { 0 } else { xa_typ_infer_val(rhs, otenv, tstate) }),
                    nth(11, fr)
                );
                if btodo.is_none() {
                    xa_o2_sf_eval(lastb, nsf, nlex, ntenv, rem, sfctx)
                } else {
                    let bn = head(btodo);
                    let nvn = xa_mac_bnd_var(bn).to_string();
                    let nrhs = nth(1, bn);
                    xa_o2_sf_eval(nrhs, osf, olex, otenv, cons(vec![1, nvn, nrhs, tail(btodo), allb, lastb, osf, olex, otenv, nsf, nlex, ntenv], rem), sfctx)
                }
            } else {
                let vn = nth(1, fr);
                let rhs = nth(2, fr);
                let btodo = nth(3, fr);
                let lastb = nth(4, fr);
                let ismut = (!((xa_sb_has_p(vn, mset)).is_none()));
                let nsf = xa_avl_put(vn, (if (ismut.is_none() && al_truthy(&(val))) { true } else { None }), nth(5, fr));
                let nlex = xa_avl_put(vn, true, nth(6, fr));
                let ntenv = xa_avl_put(
                    vn,
                    (if al_truthy(&(ismut)) { 0 } else { xa_typ_infer_val(rhs, nth(7, fr), tstate) }),
                    nth(7, fr)
                );
                if btodo.is_none() {
                    xa_o2_sf_eval(lastb, nsf, nlex, ntenv, rem, sfctx)
                } else {
                    let bn = head(btodo);
                    let nvn = xa_mac_bnd_var(bn).to_string();
                    let nrhs = nth(1, bn);
                    xa_o2_sf_eval(nrhs, nsf, nlex, ntenv, cons(vec![2, nvn, nrhs, tail(btodo), lastb, nsf, nlex, ntenv], rem), sfctx)
                }
            }
        }
    }
}

/// Entry point proving an expression evaluates to a strict 61-bit tagged fixnum under `sfenv`/`tenv`/`totalset`.
pub fn xa_o2_strict_fixnum_p(expr: Val, sfenv: Val, lex: Val, tenv: Val, tstate: Val, totalset: Val, globs: Val) -> Val {
    xa_o2_sf_eval(expr, sfenv, lex, tenv, None, vec![totalset, tstate, globs])
}

/// Verifies every call argument satisfies a total callee's parameter types (requiring strict 61-bit fixnum
/// for `i64` params).
pub fn xa_o2_tf_args_match_p(args: Val, ptypes: Val, sfenv: Val, lex: Val, tenv: Val, tstate: Val, totalset: Val, globs: Val) -> Val {
    if args.is_none() {
        true
    } else {
        let pt = (if ptypes.is_none() { 0 } else { head(ptypes) });
        let rpt = (if ptypes.is_none() { None } else { tail(ptypes) });
        let a0 = head(args);
        let ok = (if (pt.is_none() || (pt == 0) || (pt == "bool")) { true } else { (if (pt == 1) { xa_o2_strict_fixnum_p(a0, sfenv, lex, tenv, tstate, totalset, globs) } else { xa_o2_tf_typ_match_p(a0, xa_typ_infer_val(a0, tenv, tstate), pt, nth(2, tstate)) }) });
        if al_truthy(&(ok)) {
            xa_o2_tf_args_match_p(tail(args), rpt, sfenv, lex, tenv, tstate, totalset, globs)
        } else {
            None
        }
    }
}

/// Fixnum arithmetic, comparison, and bitwise ops that are trap-free when every operand is proven a strict
/// 61-bit fixnum.
pub fn xa_o2_tf_fx_op_p(hn: Val, argc: Val) -> Val {
    if (hn == "fx-") {
        ((argc == 1) || (argc == 2))
    } else {
        if (argc == 2) {
            xa_str_in(
                hn,
                "fx+",
                "fx*",
                "fx<",
                "fx>",
                "fx<=",
                "fx>=",
                "fx=",
                "fxand",
                "fxor",
                "fxxor",
                "fxshl",
                "fxshr",
                "fxmulhi"
            )
        } else {
            None
        }
    }
}

/// Matches each `*-len`/`len` builtin to the container types for which it is guaranteed never to raise a type error.
pub fn xa_o2_tf_len_typ_p(hn: Val, ty: Val) -> Val {
    xa_str_case(
        hn,
        "len"(xa_str_in(ty, "str", "vec", "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec", "map", "slice")),
        "string-length"((ty == "str")),
        "vec-len"((ty == "vec")),
        "map-len"((ty == "map")),
        "slice-len"((ty == "slice")),
        "i64-vec-len"((ty == "i64-vec")),
        "f64-vec-len"((ty == "f64-vec")),
        "f32-vec-len"((ty == "f32-vec")),
        "i32-vec-len"((ty == "i32-vec")),
        t(((hn == "u8-vec-len") && (ty == "u8-vec")))
    )
}

/// Structural equal may raise when it exceeds the comparison depth limit.
/// Checks whether a builtin call is statically trap-free given its argument types and strict-fixnum proofs
/// (excluding `equal`).
pub fn xa_o2_tf_safe_bi_p(hn: Val, args: Val, argc: Val, sfenv: Val, lex: Val, tenv: Val, tstate: Val, totalset: Val, globs: Val) -> Val {
    if al_truthy(&(xa_o2_trapfree_op_p(hn, argc))) {
        true
    } else if ((argc == 1) &&
        al_truthy(&(xa_str_in(hn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp", "functionp")))) {
        true
    } else if ((argc == 1) &&
        al_truthy(&(xa_o2_tf_len_typ_p(hn, xa_typ_infer_val(head(args), tenv, tstate))))) {
        true
    } else if al_truthy(&(xa_o2_tf_fx_op_p(hn, argc))) {
        xa_o2_tf_all_fixnum_p(args, sfenv, lex, tenv, tstate, totalset, globs)
    } else {
        None
    }
}

/// Verifies every argument in a list is proven a strict 61-bit fixnum via `xa-o2-strict-fixnum-p`.
pub fn xa_o2_tf_all_fixnum_p(args: Val, sfenv: Val, lex: Val, tenv: Val, tstate: Val, totalset: Val, globs: Val) -> Val {
    if args.is_none() {
        true
    } else if al_truthy(&(xa_o2_strict_fixnum_p(head(args), sfenv, lex, tenv, tstate, totalset, globs))) {
        xa_o2_tf_all_fixnum_p(tail(args), sfenv, lex, tenv, tstate, totalset, globs)
    } else {
        None
    }
}

/// Recognizes unshadowed `else`/`otherwise` default-clause keywords in `cond` during totality analysis.
pub fn xa_o2_tf_cond_kw_p(tst: Val, lex: Val, funs: Val, globs: Val) -> Val {
    if symbolp(tst) {
        {
            let nm = tst.to_string();
            (
                ((nm == "else") || (nm == "otherwise")) &&
                (
                    (xa_sb_has_p(nm, lex)).is_none() &&
                    ((xa_sb_has_p(nm, funs)).is_none() && (xa_sb_has_p(string_downcase(nm), globs)).is_none())
                )
            )
        }
    } else {
        None
    }
}

/// Pushes expressions paired with `(lex tenv sfenv)` onto the trap-free/totality analysis stack.
pub fn xa_o2_tf_push_xs(xs: Val, lex: Val, tenv: Val, sfenv: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else {
        xa_o2_tf_push_xs(tail(xs), lex, tenv, sfenv, cons(vec![head(xs), lex, tenv, sfenv], stk))
    }
}

/// Validates and pushes all `cond` test and body expressions onto the trap-free analysis stack.
pub fn xa_o2_tf_push_cond(cls: Val, lex: Val, tenv: Val, sfenv: Val, funs: Val, globs: Val, stk: Val) -> Val {
    if cls.is_none() {
        cons(true, stk)
    } else {
        let cl = head(cls);
        if (pairp(cl).is_none() || xa_asm_proper_list_p(cl).is_none()) {
            None
        } else {
            let s1 = if al_truthy(&(xa_o2_tf_cond_kw_p(head(cl), lex, funs, globs))) {
                xa_o2_tf_push_xs(tail(cl), lex, tenv, sfenv, stk)
            } else {
                xa_o2_tf_push_xs(cl, lex, tenv, sfenv, stk)
            };
            xa_o2_tf_push_cond(tail(cls), lex, tenv, sfenv, funs, globs, s1)
        }
    }
}

/// Validates and pushes all `case` clause bodies onto the trap-free analysis stack.
pub fn xa_o2_tf_push_case(cls: Val, lex: Val, tenv: Val, sfenv: Val, stk: Val) -> Val {
    if cls.is_none() {
        cons(true, stk)
    } else {
        let cl = head(cls);
        if (pairp(cl).is_none() || xa_asm_proper_list_p(cl).is_none()) {
            None
        } else {
            xa_o2_tf_push_case(tail(cls), lex, tenv, sfenv, xa_o2_tf_push_xs(tail(cl), lex, tenv, sfenv, stk))
        }
    }
}

/// Extends `(lex tenv sfenv)` across `let` bindings and queues initializers for trap-free verification.
pub fn xa_o2_tf_bind_let(bnds: Val, allb: Val, olex: Val, otenv: Val, osf: Val, nlex: Val, ntenv: Val, nsf: Val, tstate: Val, mset: Val, totalset: Val, globs: Val, stk: Val) -> Val {
    if bnds.is_none() {
        vec![true, nlex, ntenv, nsf, stk]
    } else {
        let b0 = head(bnds);
        if (pairp(b0).is_none() ||
            xa_asm_proper_list_p(b0).is_none() ||
            pairp(tail(b0)).is_none() ||
            (!tail(tail(b0)).is_none()) ||
            symbolp(xa_mac_bnd_var(b0)).is_none()) {
            None
        } else {
            let vn = xa_mac_bnd_var(b0).to_string();
            let rhs = nth(1, b0);
            let ismut = (!((xa_sb_has_p(vn, mset)).is_none()));
            let isdup = (xa_o2_bce_count_bnd(allb, vn, 0) > 1);
            let vt = (if al_truthy(&(ismut)) { 0 } else { xa_typ_infer_val(rhs, otenv, tstate) });
            let vsf = if (al_truthy(&(ismut)) || al_truthy(&(isdup))) {
                None
            } else {
                xa_o2_strict_fixnum_p(rhs, osf, olex, otenv, tstate, totalset, globs)
            };
            xa_o2_tf_bind_let(tail(bnds), allb, olex, otenv, osf, xa_avl_put(vn, true, nlex), xa_avl_put(vn, vt, ntenv), xa_avl_put(vn, (if al_truthy(&(vsf)) { true } else { None }), nsf), tstate, mset, totalset, globs, cons(vec![rhs, olex, otenv, osf], stk))
        }
    }
}

/// Sequentially extends `(lex tenv sfenv)` across `let*` bindings and queues initializers and body for
/// trap-free verification.
pub fn xa_o2_tf_push_letstar(bnds: Val, body: Val, lex: Val, tenv: Val, sfenv: Val, tstate: Val, mset: Val, totalset: Val, globs: Val, stk: Val) -> Val {
    if bnds.is_none() {
        cons(true, xa_o2_tf_push_xs(body, lex, tenv, sfenv, stk))
    } else {
        let b0 = head(bnds);
        if (pairp(b0).is_none() ||
            xa_asm_proper_list_p(b0).is_none() ||
            pairp(tail(b0)).is_none() ||
            (!tail(tail(b0)).is_none()) ||
            symbolp(xa_mac_bnd_var(b0)).is_none()) {
            None
        } else {
            let vn = xa_mac_bnd_var(b0).to_string();
            let rhs = nth(1, b0);
            let ismut = (!((xa_sb_has_p(vn, mset)).is_none()));
            let vt = (if al_truthy(&(ismut)) { 0 } else { xa_typ_infer_val(rhs, tenv, tstate) });
            let vsf = if al_truthy(&(ismut)) {
                None
            } else {
                xa_o2_strict_fixnum_p(rhs, sfenv, lex, tenv, tstate, totalset, globs)
            };
            xa_o2_tf_push_letstar(tail(bnds), body, xa_avl_put(vn, true, lex), xa_avl_put(vn, vt, tenv), xa_avl_put(vn, (if al_truthy(&(vsf)) { true } else { None }), sfenv), tstate, mset, totalset, globs, cons(vec![rhs, lex, tenv, sfenv], stk))
        }
    }
}

/// Explicit-stack totality/trap-free verifier proving an expression cannot raise runtime errors or perform side effects.
pub fn xa_o2_tf_loop(stk: Val, totalset: Val, tstate: Val, funs: Val, ftypes: Val, stypes: Val, globs: Val, mset: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let top = head(stk);
        let rem = tail(stk);
        let expr = nth(0, top);
        let lex = nth(1, top);
        let tenv = nth(2, top);
        let sfenv = nth(3, top);
        if (expr.is_none() || numberp(expr) || stringp(expr) || al_eq(expr, true)) {
            xa_o2_tf_loop(rem, totalset, tstate, funs, ftypes, stypes, globs, mset)
        } else if symbolp(expr) {
            let nm = expr.to_string();
            if ((nm == "t") || (nm == "nil") || (!((xa_sb_has_p(nm, lex)).is_none()))) {
                xa_o2_tf_loop(rem, totalset, tstate, funs, ftypes, stypes, globs, mset)
            } else {
                None
            }
        } else if (pairp(expr).is_none() || xa_asm_proper_list_p(expr).is_none() || symbolp(head(expr)).is_none()) {
            None
        } else {
            let hn = head(expr).to_string();
            let args = tail(expr);
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                if ((hn == "quote") && (pairp(args).is_none() || (!tail(args).is_none()))) {
                    None
                } else {
                    xa_o2_tf_loop(rem, totalset, tstate, funs, ftypes, stypes, globs, mset)
                }
            } else if ((hn == "progn") || (hn == "and") || (hn == "or") || (hn == "values")) {
                xa_o2_tf_loop(xa_o2_tf_push_xs(args, lex, tenv, sfenv, rem), totalset, tstate, funs, ftypes, stypes, globs, mset)
            } else if (hn == "if") {
                let argc = xa_list_len(args);
                if ((argc < 2) || (argc > 3)) {
                    None
                } else {
                    xa_o2_tf_loop(xa_o2_tf_push_xs(args, lex, tenv, sfenv, rem), totalset, tstate, funs, ftypes, stypes, globs, mset)
                }
            } else if (hn == "cond") {
                let cr = xa_o2_tf_push_cond(args, lex, tenv, sfenv, funs, globs, rem);
                if cr.is_none() {
                    None
                } else {
                    xa_o2_tf_loop(tail(cr), totalset, tstate, funs, ftypes, stypes, globs, mset)
                }
            } else if (hn == "case") {
                if pairp(args).is_none() {
                    None
                } else {
                    let cr = xa_o2_tf_push_case(tail(args), lex, tenv, sfenv, cons(vec![head(args), lex, tenv, sfenv], rem));
                    if cr.is_none() {
                        None
                    } else {
                        xa_o2_tf_loop(tail(cr), totalset, tstate, funs, ftypes, stypes, globs, mset)
                    }
                }
            } else if (hn == "let") {
                if (pairp(args).is_none() || xa_asm_proper_list_p(head(args)).is_none()) {
                    None
                } else {
                    let lr = xa_o2_tf_bind_let(head(args), head(args), lex, tenv, sfenv, lex, tenv, sfenv, tstate, mset, totalset, globs, rem);
                    if lr.is_none() {
                        None
                    } else {
                        xa_o2_tf_loop(xa_o2_tf_push_xs(tail(args), nth(1, lr), nth(2, lr), nth(3, lr), nth(4, lr)), totalset, tstate, funs, ftypes, stypes, globs, mset)
                    }
                }
            } else if (hn == "let*") {
                if (pairp(args).is_none() || xa_asm_proper_list_p(head(args)).is_none()) {
                    None
                } else {
                    let lr = xa_o2_tf_push_letstar(head(args), tail(args), lex, tenv, sfenv, tstate, mset, totalset, globs, rem);
                    if lr.is_none() {
                        None
                    } else {
                        xa_o2_tf_loop(tail(lr), totalset, tstate, funs, ftypes, stypes, globs, mset)
                    }
                }
            } else if (hn == "mv-let") {
                if (pairp(args).is_none() ||
                    pairp(tail(args)).is_none() ||
                    xa_asm_proper_list_p(head(args)).is_none() ||
                    xa_o2_sc_all_syms_p(head(args)).is_none()) {
                    None
                } else {
                    let vars = head(args);
                    let nlex = xa_sym_set_add_list(vars, lex);
                    let ntenv = xa_typ_env_shadow(vars, tenv);
                    let nsf = xa_o2_sfenv_shadow(vars, sfenv);
                    xa_o2_tf_loop(cons(
                        vec![nth(1, args), lex, tenv, sfenv],
                        xa_o2_tf_push_xs(tail(tail(args)), nlex, ntenv, nsf, rem)
                    ), totalset, tstate, funs, ftypes, stypes, globs, mset)
                }
            } else if ((hn == "lambda") ||
                (hn == "funcall") ||
                (hn == "apply") ||
                (hn == "catch-return") ||
                (hn == "return-val") ||
                (hn == "with-arena") ||
                (hn == "__xa_while") ||
                (hn == "__xa_setq") ||
                (hn == "__xa_uniq") ||
                al_truthy(&(xa_internal_op_name_p(hn)))) {
                None
            } else if (!((xa_sb_has_p(hn, lex)).is_none())) {
                None
            } else {
                let frec = xa_sb_get_val(hn, funs);
                let argc = xa_list_len(args);
                if (!frec.is_none()) {
                    if (totalset.is_none() ||
                        (hn == head(tstate)) ||
                        (xa_sb_has_p(hn, totalset)).is_none() ||
                        (!(argc == nth(1, frec)))) {
                        None
                    } else {
                        let fthit = xa_sb_get_val(hn, ftypes);
                        let ptypes = (if fthit.is_none() { None } else { head(fthit) });
                        if al_truthy(&(xa_o2_tf_args_match_p(args, ptypes, sfenv, lex, tenv, tstate, totalset, globs))) {
                            xa_o2_tf_loop(xa_o2_tf_push_xs(args, lex, tenv, sfenv, rem), totalset, tstate, funs, ftypes, stypes, globs, mset)
                        } else {
                            None
                        }
                    }
                } else if ((xa_o2_shadowed_p(hn, lex)).is_none() &&
                    al_truthy(&(xa_o2_tf_safe_bi_p(hn, args, argc, sfenv, lex, tenv, tstate, totalset, globs)))) {
                    xa_o2_tf_loop(xa_o2_tf_push_xs(args, lex, tenv, sfenv, rem), totalset, tstate, funs, ftypes, stypes, globs, mset)
                } else {
                    None
                }
            }
        }
    }
}

/// Entry point testing whether an expression is provably pure and trap-free (enabling DCE and CSE/LICM hoisting).
pub fn xa_o2_tf_pure_in_p(expr: Val, lex: Val, tenv: Val, sfenv: Val, mset: Val, ctxinfo: Val) -> Val {
    if ctxinfo.is_none() {
        xa_o2_trapfree_pure_p(expr, lex)
    } else {
        let curfn = nth(0, ctxinfo);
        let funs = nth(1, ctxinfo);
        let typtbl = nth(3, ctxinfo);
        let totalset = xa_nth_safe(4, ctxinfo);
        let globs = xa_nth_safe(7, ctxinfo);
        let ftypes = (if typtbl.is_none() { None } else { head(typtbl) });
        let stypes = (if typtbl.is_none() { None } else { head(tail(typtbl)) });
        let tstate = vec![curfn, ftypes, stypes, mset, sym("sound"), funs];
        xa_o2_tf_loop(vec![vec![expr, lex, tenv, sfenv]], totalset, tstate, funs, ftypes, stypes, globs, mset)
    }
}

/// Dominating Pure-Call & Pure-Read Common Subexpression Elimination (-O2 CSE)
/// Checks whether a type is a non-generic unboxed raw-f64 or raw-i64 struct (which cannot be read via
/// generic `vec-ref` CSE).
pub fn xa_o2_cse_raw_struct_p(tp: Val, typtbl: Val) -> Val {
    if (stringp(tp).is_none() || typtbl.is_none()) {
        None
    } else {
        let stypes = head(tail(typtbl));
        if (stypes.is_none() || al_truthy(&(xa_typ_stypes_generic_p(tp, stypes)))) {
            None
        } else {
            let rec = xa_typ_stypes_rec(tp, stypes);
            if (rec.is_none() || (head(rec) < 0)) {
                None
            } else {
                al_or(xa_typ_all_f64_fields_p(tail(rec)), || xa_typ_all_i64_fields_p(tail(rec)))
            }
        }
    }
}

/// Checks whether a type is a boxed struct or ADT whose `vec-ref`/`at` reads are pure and safe for `-O2` CSE.
pub fn xa_o2_cse_boxed_struct_or_adt_p(tp: Val, typtbl: Val) -> Val {
    if (stringp(tp).is_none() || typtbl.is_none()) {
        None
    } else {
        let stypes = head(tail(typtbl));
        if stypes.is_none() {
            None
        } else {
            let rec = xa_typ_stypes_rec(tp, stypes);
            if (!rec.is_none()) {
                if (head(rec) < 0) {
                    true
                } else {
                    (xa_o2_cse_raw_struct_p(tp, typtbl)).is_none()
                }
            } else {
                let low = string_downcase(tp);
                let dkey = (if ((low.len() >= 5) &&
                    ((&low[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "data:")) { low } else { (if ((low.len() >= 7) &&
                    ((&low[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "struct:")) { concat("data:", (&low[7..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) } else { concat("data:", low) }) });
                xa_sb_has_p(dkey, stypes)
            }
        }
    }
}

/// Queries slot 8 of `ctxinfo` for whether the module defines any raw unboxed structs (conservative `t` if absent).
pub fn xa_o2_ctx_hasraw_p(ctxinfo: Val) -> Val {
    if (xa_list_len(ctxinfo) < 9) {
        true
    } else {
        (!((xa_nth_safe(8, ctxinfo)).is_none()))
    }
}

/// Unary pure builtins (`*-len`, `car`/`cdr`, predicates, `fx-`) eligible for dominating `-O2` CSE.
pub fn xa_o2_cse_bi1_p(hn: Val) -> Val {
    xa_str_in(
        hn,
        "len",
        "string-length",
        "vec-len",
        "i64-vec-len",
        "f64-vec-len",
        "f32-vec-len",
        "i32-vec-len",
        "u8-vec-len",
        "slice-len",
        "map-len",
        "car",
        "cdr",
        "cadr",
        "cddr",
        "caar",
        "cdar",
        "null",
        "not",
        "pairp",
        "symbolp",
        "stringp",
        "numberp",
        "vecp",
        "__xa_plain_vec_p",
        "mapp",
        "f64p",
        "slicep",
        "pidp",
        "fx-",
        "i64-vecp",
        "f64-vecp",
        "f32-vecp",
        "i32-vecp",
        "u8-vecp",
        "functionp",
        "futurep"
    )
}

/// Binary pure builtins and container reads (`at`/`vec-ref` on boxed types, `map-get`, `fx*`, comparisons)
/// eligible for `-O2` CSE.
pub fn xa_o2_cse_bi2_p(hn: Val, args: Val, rtenv: Val, mset: Val, ctxinfo: Val) -> Val {
    if (hn == "at") {
        let t0 = xa_o2_rw_infer_typ(head(args), rtenv, mset, ctxinfo);
        let hasraw = xa_o2_ctx_hasraw_p(ctxinfo);
        al_or(
            xa_str_in(t0, "str", "slice", "i32-vec", "u8-vec", "map"),
            || if ((t0 == "vec") && hasraw.is_none()) {
                true
            } else {
                xa_o2_cse_boxed_struct_or_adt_p(t0, nth(3, ctxinfo))
            }
        )
    } else if (hn == "vec-ref") {
        let t0 = xa_o2_rw_infer_typ(head(args), rtenv, mset, ctxinfo);
        let hasraw = xa_o2_ctx_hasraw_p(ctxinfo);
        if ((t0 == "vec") && hasraw.is_none()) {
            true
        } else {
            xa_o2_cse_boxed_struct_or_adt_p(t0, nth(3, ctxinfo))
        }
    } else {
        al_or(
            xa_word_pure2_p(hn),
            || xa_str_in(
                hn,
                "char-code-at",
                "byte",
                "i32-vec-ref",
                "u8-vec-ref",
                "map-get",
                "get",
                "map-has",
                "has",
                "fx+",
                "fx-",
                "fx*",
                "fx/",
                "fxmod",
                "fx<",
                "fx>",
                "fx<=",
                "fx>=",
                "fx=",
                "fxand",
                "fxor",
                "fxxor",
                "fxshl",
                "fxshr",
                "eq",
                "equal",
                "<",
                ">",
                "<=",
                ">=",
                "=",
                "bytes-skip-ws",
                "bytes-scan-atom",
                "bytes-u32-at",
                "bytes-crc32c",
                "bytes-find-html-special"
            )
        )
    }
}

/// Limits `-O2` CSE to scalar, pure non-allocating calls so a temporary cannot drop secondary values.
pub fn xa_o2_cse_op_ok_p(opname: Val, args: Val, argc: Val, oshad: Val, rtenv: Val, mset: Val, ctxinfo: Val) -> Val {
    if (ctxinfo.is_none() ||
        al_truthy(&(xa_o2_special_head_p(opname))) ||
        al_truthy(&(xa_o2_noncall_head_p(opname))) ||
        (!((xa_sb_has_p(opname, oshad)).is_none()))) {
        None
    } else {
        let funs = nth(1, ctxinfo);
        let frec = xa_sb_get_val(opname, funs);
        if (!frec.is_none()) {
            if (!(argc == nth(1, frec))) {
                None
            } else if (xa_o2_funs_pure_raw_p(opname, funs, xa_nth_safe(6, ctxinfo), xa_nth_safe(7, ctxinfo), nth(2, ctxinfo))).is_none() {
                None
            } else {
                let noalloc0 = xa_nth_safe(5, ctxinfo);
                if al_truthy(&(xa_sb_has_p(opname, noalloc0))) {
                    xa_o2_function_single_ret_p(opname, funs, nth(7, ctxinfo), xa_nth_safe(9, ctxinfo))
                } else {
                    None
                }
            }
        } else if al_truthy(&(xa_o2_shadowed_p(opname, oshad))) {
            None
        } else {
            let binfo = xa_builtin_info(opname);
            if binfo.is_none() {
                None
            } else {
                let rng = xa_builtin_arity_range(opname, head(binfo));
                if ((argc < head(rng)) || ((tail(rng) >= 0) && (argc > tail(rng)))) {
                    None
                } else if (argc == 1) {
                    xa_o2_cse_bi1_p(opname)
                } else if (argc == 2) {
                    xa_o2_cse_bi2_p(opname, args, rtenv, mset, ctxinfo)
                } else {
                    ((argc == 3) && (opname == "bytes-find-byte"))
                }
            }
        }
    }
}

/// Validates that all arguments to a CSE candidate are unmutated lexical vars or simple literals and
/// collects watched names.
pub fn xa_o2_cse_args_info(args: Val, vname: Val, rtenv: Val, oshad: Val, mset: Val, globs: Val, watched: Val) -> Val {
    if args.is_none() {
        cons(true, watched)
    } else {
        let a = head(args);
        if (a.is_none() || stringp(a) || al_truthy(&(xa_o2_fixnum_lit_p(a)))) {
            let nw = if a.is_none() {
                (if (xa_sb_has_p("nil", oshad)).is_none() { cons("nil", watched) } else { None })
            } else {
                watched
            };
            if (a.is_none() && (!((xa_sb_has_p("nil", oshad)).is_none()))) {
                None
            } else {
                xa_o2_cse_args_info(tail(args), vname, rtenv, oshad, mset, globs, nw)
            }
        } else if symbolp(a) {
            let nm = a.to_string();
            if (nm == "t") {
                if (!((xa_sb_has_p("t", oshad)).is_none())) {
                    None
                } else {
                    xa_o2_cse_args_info(tail(args), vname, rtenv, oshad, mset, globs, cons("t", watched))
                }
            } else if (nm == "nil") {
                if (!((xa_sb_has_p("nil", oshad)).is_none())) {
                    None
                } else {
                    xa_o2_cse_args_info(tail(args), vname, rtenv, oshad, mset, globs, cons("nil", watched))
                }
            } else if ((nm == vname) ||
                al_truthy(&(xa_o2_special_head_p(nm))) ||
                al_truthy(&(xa_o2_noncall_head_p(nm))) ||
                (!((xa_sb_has_p(nm, mset)).is_none()))) {
                None
            } else if ((xa_sb_has_p(nm, rtenv)).is_none() || (!((xa_sb_get(string_downcase(nm), globs)).is_none()))) {
                None
            } else {
                xa_o2_cse_args_info(tail(args), vname, rtenv, oshad, mset, globs, cons(nm, watched))
            }
        } else if (pairp(a) &&
            symbolp(head(a)) &&
            (head(a).to_string() == "quote") &&
            pairp(tail(a)) &&
            tail(tail(a)).is_none()) {
            let qv = nth(1, a);
            if (qv.is_none() || symbolp(qv) || stringp(qv) || al_truthy(&(xa_o2_fixnum_lit_p(qv)))) {
                xa_o2_cse_args_info(tail(args), vname, rtenv, oshad, mset, globs, watched)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Checks whether any sibling parallel `let` binding shadows one of a CSE candidate's watched names.
pub fn xa_o2_cse_other_binds_p(watched: Val, allb: Val, idx: Val, cur: Val) -> Val {
    if watched.is_none() {
        None
    } else if al_truthy(&(xa_o2_let_other_binds_p(allb, idx, cur, head(watched)))) {
        true
    } else {
        xa_o2_cse_other_binds_p(tail(watched), allb, idx, cur)
    }
}

/// Tests whether any variable or operator name in a CSE candidate's watched list is shadowed in `shad`.
pub fn xa_o2_cse_any_shad_p(watched: Val, shad: Val) -> Val {
    if watched.is_none() {
        None
    } else if (!((xa_sb_has_p(head(watched), shad)).is_none())) {
        true
    } else {
        xa_o2_cse_any_shad_p(tail(watched), shad)
    }
}

/// Queues `let*` RHSs and body for CSE occurrence search, stopping once a sequential binding shadows a watched name.
pub fn xa_o2_cse_push_letstar(bnds: Val, body: Val, shad: Val, stk: Val, watched: Val) -> Val {
    if bnds.is_none() {
        xa_push_exprs_with(shad, stk, body)
    } else {
        let b0 = head(bnds);
        let s1 = cons(cons(nth(1, b0), shad), stk);
        let nshad = xa_avl_put(xa_mac_bnd_var(b0).to_string(), true, shad);
        if al_truthy(&(xa_o2_cse_any_shad_p(watched, nshad))) {
            s1
        } else {
            xa_o2_cse_push_letstar(tail(bnds), body, nshad, s1, watched)
        }
    }
}

/// Explicit-stack scan checking whether a dominating CSE RHS expression recurs unshadowed in its scope.
pub fn xa_o2_cse_occurs_loop(stk: Val, rhs: Val, watched: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let top = head(stk);
        let rem = tail(stk);
        let expr = head(top);
        let shad = tail(top);
        if (pairp(expr).is_none() || al_truthy(&(xa_o2_cse_any_shad_p(watched, shad)))) {
            xa_o2_cse_occurs_loop(rem, rhs, watched)
        } else if al_truthy(&(xa_ast_equal_p(expr, rhs))) {
            true
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xa_o2_cse_occurs_loop(xa_push_exprs_with(shad, rem, expr), rhs, watched)
            } else {
                let hn = hd.to_string();
                if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                    xa_o2_cse_occurs_loop(rem, rhs, watched)
                } else if (hn == "let") {
                    let bnds = head(args);
                    let nshad = xa_sym_set_add_list(xa_cap_let_names(bnds, None), shad);
                    let s1 = xa_push_let_rhss(bnds, shad, rem);
                    let s2 = if al_truthy(&(xa_o2_cse_any_shad_p(watched, nshad))) {
                        s1
                    } else {
                        xa_push_exprs_with(nshad, s1, tail(args))
                    };
                    xa_o2_cse_occurs_loop(s2, rhs, watched)
                } else if (hn == "let*") {
                    xa_o2_cse_occurs_loop(xa_o2_cse_push_letstar(head(args), tail(args), shad, rem, watched), rhs, watched)
                } else if (hn == "mv-let") {
                    let nshad = xa_sym_set_add_list(head(args), shad);
                    let s1 = cons(cons(nth(1, args), shad), rem);
                    let s2 = if al_truthy(&(xa_o2_cse_any_shad_p(watched, nshad))) {
                        s1
                    } else {
                        xa_push_exprs_with(nshad, s1, tail(tail(args)))
                    };
                    xa_o2_cse_occurs_loop(s2, rhs, watched)
                } else if (hn == "lambda") {
                    let nshad = xa_sym_set_add_list(head(args), shad);
                    let s1 = if al_truthy(&(xa_o2_cse_any_shad_p(watched, nshad))) {
                        rem
                    } else {
                        xa_push_exprs_with(nshad, rem, tail(args))
                    };
                    xa_o2_cse_occurs_loop(s1, rhs, watched)
                } else if (hn == "cond") {
                    xa_o2_cse_occurs_loop(xa_push_cond_clauses(args, shad, rem), rhs, watched)
                } else if (hn == "case") {
                    xa_o2_cse_occurs_loop(cons(cons(head(args), shad), xa_push_case_clauses(tail(args), shad, rem)), rhs, watched)
                } else if (hn == "__xa_setq") {
                    xa_o2_cse_occurs_loop((if pairp(tail(args)) { cons(cons(nth(1, args), shad), rem) } else { rem }), rhs, watched)
                } else {
                    xa_o2_cse_occurs_loop(xa_push_exprs_with(shad, rem, args), rhs, watched)
                }
            }
        }
    }
}

/// Explicit-stack CSE list rewriter replacing repeated pure expressions with their dominating binding variable.
pub fn xa_o2_cse_rw_list(xs: Val, shad: Val, kstk: Val, rhs: Val, repl: Val, watched: Val) -> Val {
    if xs.is_none() {
        xa_o2_cse_rw_cont(None, kstk, rhs, repl, watched)
    } else {
        xa_o2_cse_rw_eval(head(xs), shad, cons(vec![0, None, tail(xs), shad], kstk), rhs, repl, watched)
    }
}

/// Explicit-stack CSE rewriter processing `case` clause bodies while skipping datum keys.
pub fn xa_o2_cse_rw_clauses(cls: Val, shad: Val, kstk: Val, rhs: Val, repl: Val, watched: Val) -> Val {
    if cls.is_none() {
        xa_o2_cse_rw_cont(None, kstk, rhs, repl, watched)
    } else {
        let cl0 = head(cls);
        xa_o2_cse_rw_list(tail(cl0), shad, cons(vec![4, None, tail(cls), head(cl0), shad], kstk), rhs, repl, watched)
    }
}

/// Explicit-stack CSE rewriter for `let*` stopping substitution once any watched name is shadowed.
pub fn xa_o2_cse_rw_letstar(bnds: Val, body: Val, shad: Val, kstk: Val, rhs: Val, repl: Val, watched: Val) -> Val {
    if bnds.is_none() {
        if al_truthy(&(xa_o2_cse_any_shad_p(watched, shad))) {
            xa_o2_cse_rw_cont(cons(sym("let*"), cons(None, body)), kstk, rhs, repl, watched)
        } else {
            xa_o2_cse_rw_list(body, shad, cons(vec![1, vec![sym("let*"), None]], kstk), rhs, repl, watched)
        }
    } else {
        let b0 = head(bnds);
        xa_o2_cse_rw_eval(nth(1, b0), shad, cons(vec![2, sym("let*"), None, tail(bnds), body, head(b0), shad, true], kstk), rhs, repl, watched)
    }
}

/// Explicit-stack `-O2` CSE rewriter substituting matching unshadowed subexpressions with the dominating
/// variable `repl`.
pub fn xa_o2_cse_rw_eval(expr: Val, shad: Val, kstk: Val, rhs: Val, repl: Val, watched: Val) -> Val {
    if (pairp(expr).is_none() || al_truthy(&(xa_o2_cse_any_shad_p(watched, shad)))) {
        xa_o2_cse_rw_cont(expr, kstk, rhs, repl, watched)
    } else if al_truthy(&(xa_ast_equal_p(expr, rhs))) {
        xa_o2_cse_rw_cont(repl, kstk, rhs, repl, watched)
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if symbolp(hd).is_none() {
            xa_o2_cse_rw_list(expr, shad, kstk, rhs, repl, watched)
        } else {
            let hn = hd.to_string();
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xa_o2_cse_rw_cont(expr, kstk, rhs, repl, watched)
            } else {
                xa_o2_cse_rw_form(hd, hn, args, shad, kstk, rhs, repl, watched)
            }
        }
    }
}

/// Special-form dispatcher for `-O2` CSE rewriting maintaining shadow sets across `let*`, `mv-let`,
/// `lambda`, and `case`.
pub fn xa_o2_cse_rw_form(hd: Val, hn: Val, args: Val, shad: Val, kstk: Val, rhs: Val, repl: Val, watched: Val) -> Val {
    if (hn == "let") {
        let bnds = head(args);
        if bnds.is_none() {
            xa_o2_cse_rw_list(tail(args), shad, cons(vec![1, vec![hd, None]], kstk), rhs, repl, watched)
        } else {
            let b0 = head(bnds);
            xa_o2_cse_rw_eval(nth(1, b0), shad, cons(vec![2, hd, None, tail(bnds), tail(args), head(b0), shad, None], kstk), rhs, repl, watched)
        }
    } else if (hn == "let*") {
        xa_o2_cse_rw_letstar(head(args), tail(args), shad, kstk, rhs, repl, watched)
    } else if (hn == "cond") {
        if args.is_none() {
            xa_o2_cse_rw_cont(vec![hd], kstk, rhs, repl, watched)
        } else {
            xa_o2_cse_rw_list(head(args), shad, cons(vec![3, None, tail(args), shad], cons(vec![1, vec![hd]], kstk)), rhs, repl, watched)
        }
    } else if (hn == "case") {
        xa_o2_cse_rw_eval(head(args), shad, cons(vec![5, hd, tail(args), shad], kstk), rhs, repl, watched)
    } else if (hn == "mv-let") {
        let vars = head(args);
        let nshad = xa_sym_set_add_list(vars, shad);
        xa_o2_cse_rw_eval(nth(1, args), shad, cons(vec![8, vars, tail(tail(args)), nshad], kstk), rhs, repl, watched)
    } else if (hn == "lambda") {
        let nshad = xa_sym_set_add_list(head(args), shad);
        if al_truthy(&(xa_o2_cse_any_shad_p(watched, nshad))) {
            xa_o2_cse_rw_cont(cons(hd, args), kstk, rhs, repl, watched)
        } else {
            xa_o2_cse_rw_list(tail(args), nshad, cons(vec![1, vec![hd, head(args)]], kstk), rhs, repl, watched)
        }
    } else if (hn == "__xa_setq") {
        xa_o2_cse_rw_list(tail(args), shad, cons(vec![1, vec![hd, head(args)]], kstk), rhs, repl, watched)
    } else {
        xa_o2_cse_rw_list(args, shad, cons(vec![1, vec![hd]], kstk), rhs, repl, watched)
    }
}

/// Continuation machine for `xa-o2-cse-rw-eval` rebuilding rewritten ASTs after CSE substitution.
pub fn xa_o2_cse_rw_cont(val: Val, kstk: Val, rhs: Val, repl: Val, watched: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_o2_cse_rw_cont(reverse(ndone), rem, rhs, repl, watched)
            } else {
                xa_o2_cse_rw_eval(head(todo), nth(3, fr), cons(vec![0, ndone, tail(todo), nth(3, fr)], rem), rhs, repl, watched)
            }
        } else if (kind == 1) {
            xa_o2_cse_rw_cont(xa_append_fast(nth(1, fr), val), rem, rhs, repl, watched)
        } else if (kind == 2) {
            let hd = nth(1, fr);
            let vsym = nth(5, fr);
            let ndone = cons(vec![vsym, val], nth(2, fr));
            let btodo = nth(3, fr);
            let body = nth(4, fr);
            let cshad = nth(6, fr);
            let isstar = nth(7, fr);
            let nshad = if al_truthy(&(isstar)) {
                xa_avl_put((xa_mac_bnd_var(vec![vsym, None])).to_string(), true, cshad)
            } else {
                cshad
            };
            if btodo.is_none() {
                let rbnds = reverse(ndone);
                let fshad = if al_truthy(&(isstar)) {
                    nshad
                } else {
                    xa_sym_set_add_list(xa_cap_let_names(rbnds, None), cshad)
                };
                if al_truthy(&(xa_o2_cse_any_shad_p(watched, fshad))) {
                    xa_o2_cse_rw_cont(cons(hd, cons(rbnds, body)), rem, rhs, repl, watched)
                } else {
                    xa_o2_cse_rw_list(body, fshad, cons(vec![1, vec![hd, rbnds]], rem), rhs, repl, watched)
                }
            } else {
                let bn = head(btodo);
                xa_o2_cse_rw_eval(nth(1, bn), nshad, cons(vec![2, hd, ndone, tail(btodo), body, head(bn), nshad, isstar], rem), rhs, repl, watched)
            }
        } else if (kind == 3) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_o2_cse_rw_cont(reverse(ndone), rem, rhs, repl, watched)
            } else {
                xa_o2_cse_rw_list(head(todo), nth(3, fr), cons(vec![3, ndone, tail(todo), nth(3, fr)], rem), rhs, repl, watched)
            }
        } else if (kind == 4) {
            let ncl = cons(nth(3, fr), val);
            let ndone = cons(ncl, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_o2_cse_rw_cont(reverse(ndone), rem, rhs, repl, watched)
            } else {
                let nxt = head(todo);
                xa_o2_cse_rw_list(tail(nxt), nth(4, fr), cons(vec![4, ndone, tail(todo), head(nxt), nth(4, fr)], rem), rhs, repl, watched)
            }
        } else if (kind == 5) {
            xa_o2_cse_rw_clauses(nth(2, fr), nth(3, fr), cons(vec![1, vec![nth(1, fr), val]], rem), rhs, repl, watched)
        } else {
            let vars = nth(1, fr);
            let body = nth(2, fr);
            let nshad = nth(3, fr);
            if al_truthy(&(xa_o2_cse_any_shad_p(watched, nshad))) {
                xa_o2_cse_rw_cont(cons(sym("mv-let"), cons(vars, cons(val, body))), rem, rhs, repl, watched)
            } else {
                xa_o2_cse_rw_list(body, nshad, cons(vec![1, vec![sym("mv-let"), vars, val]], rem), rhs, repl, watched)
            }
        }
    }
}

/// Collect RHS expressions of binding list `bnds` (each `(var rhs)` or `((var : T) rhs)`), prepending onto `acc`.
// local
fn xa_o2_cse_bnd_rhses(bnds: Val, acc: Val) -> Val {
    if bnds.is_none() {
        acc
    } else {
        let b = head(bnds);
        xa_o2_cse_bnd_rhses(tail(bnds), (if (pairp(b) && pairp(tail(b))) { cons(nth(1, b), acc) } else { acc }))
    }
}

/// Collect RHS expressions of parallel-`let` sibling bindings evaluated strictly after index `idx`.
// local
fn xa_o2_cse_later_rhses(allb: Val, idx: Val, cur: Val, acc: Val) -> Val {
    if allb.is_none() {
        reverse(acc)
    } else {
        let b = head(allb);
        xa_o2_cse_later_rhses(tail(allb), idx, al_wrap((cur + 1)), (if ((cur > idx) && pairp(b) && pairp(tail(b))) { cons(nth(1, b), acc) } else { acc }))
    }
}

/// Collect expression lists from `cond` clauses onto `acc` without treating clause heads as call symbols.
// local
fn xa_o2_cse_cond_exprs(clauses: Val, acc: Val) -> Val {
    if clauses.is_none() {
        acc
    } else {
        let cl = head(clauses);
        xa_o2_cse_cond_exprs(tail(clauses), (if pairp(cl) { xa_rev_prepend(cl, acc) } else { acc }))
    }
}

/// Collect body expressions from `case` clauses onto `acc` without treating datum lists as calls.
// local
fn xa_o2_cse_case_exprs(clauses: Val, acc: Val) -> Val {
    if clauses.is_none() {
        acc
    } else {
        let cl = head(clauses);
        xa_o2_cse_case_exprs(tail(clauses), (if (pairp(cl) && pairp(tail(cl))) { xa_rev_prepend(tail(cl), acc) } else { acc }))
    }
}

/// Explicit-stack check returning `t` when `stk` contains any `!ffi`, `extern-c`, indirect, or impure user call that
/// could alter external host state (such as revoking an `ext-bytes` mapping), invalidating pure user-fn CSE.
// local
fn xa_o2_cse_scope_has_ffi_p(stk: Val, funs: Val, ctxinfo: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if pairp(x).is_none() {
            xa_o2_cse_scope_has_ffi_p(rem, funs, ctxinfo)
        } else if (symbolp(head(x)) &&
            ((head(x).to_string() == "quote") || (head(x).to_string() == "__xa_vec_lit"))) {
            xa_o2_cse_scope_has_ffi_p(rem, funs, ctxinfo)
        } else if symbolp(head(x)) {
            let hn = head(x).to_string();
            let cap = xa_op_required_cap(hn);
            let frec = xa_sb_get_val(hn, funs);
            if ((hn == "let") || (hn == "let*")) {
                let bnds = (if pairp(tail(x)) { nth(1, x) } else { None });
                let body = (if pairp(tail(x)) { tail(tail(x)) } else { None });
                xa_o2_cse_scope_has_ffi_p(xa_o2_cse_bnd_rhses(bnds, xa_rev_prepend(body, rem)), funs, ctxinfo)
            } else if (hn == "mv-let") {
                let rhs = (if (pairp(tail(x)) && pairp(tail(tail(x)))) { nth(2, x) } else { None });
                let body = (if (pairp(tail(x)) && pairp(tail(tail(x)))) { tail(tail(tail(x))) } else { None });
                xa_o2_cse_scope_has_ffi_p(cons(rhs, xa_rev_prepend(body, rem)), funs, ctxinfo)
            } else if (hn == "cond") {
                xa_o2_cse_scope_has_ffi_p(xa_o2_cse_cond_exprs(tail(x), rem), funs, ctxinfo)
            } else if (hn == "case") {
                let scr = (if pairp(tail(x)) { nth(1, x) } else { None });
                let cls = (if pairp(tail(x)) { tail(tail(x)) } else { None });
                xa_o2_cse_scope_has_ffi_p(cons(scr, xa_o2_cse_case_exprs(cls, rem)), funs, ctxinfo)
            } else if ((hn == "lambda") || (hn == "fn")) {
                let body = (if pairp(tail(x)) { tail(tail(x)) } else { None });
                xa_o2_cse_scope_has_ffi_p(xa_rev_prepend(body, rem), funs, ctxinfo)
            } else if (hn == "set!") {
                let val = (if (pairp(tail(x)) && pairp(tail(tail(x)))) { nth(2, x) } else { None });
                xa_o2_cse_scope_has_ffi_p(cons(val, rem), funs, ctxinfo)
            } else if ((hn == "funcall") || (hn == "apply")) {
                true
            } else if ((cap == "ffi") || (cap == "io+ffi")) {
                true
            } else if ((!frec.is_none()) &&
                (xa_o2_funs_pure_raw_p(hn, funs, xa_nth_safe(6, ctxinfo), xa_nth_safe(7, ctxinfo), nth(2, ctxinfo))).is_none()) {
                true
            } else if (frec.is_none() &&
                xa_o2_special_head_p(hn).is_none() &&
                xa_o2_noncall_head_p(hn).is_none() &&
                xa_builtin_info(hn).is_none()) {
                true
            } else {
                xa_o2_cse_scope_has_ffi_p(xa_rev_prepend(tail(x), rem), funs, ctxinfo)
            }
        } else {
            xa_o2_cse_scope_has_ffi_p(xa_rev_prepend(x, rem), funs, ctxinfo)
        }
    }
}

/// Attempts dominating CSE for one `let`/`let*` binding: checks eligibility, verifies recurrence, and
/// rewrites the scope.
pub fn xa_o2_try_cse_in(vname: Val, rhs: Val, scope: Val, allb: Val, idx: Val, isstar: Val, oshad: Val, rtenv: Val, mset: Val, globs: Val, ctxinfo: Val) -> Val {
    if ((vname == "nil") ||
        (vname == "t") ||
        (!((xa_sb_has_p(vname, mset)).is_none())) ||
        (!((xa_sb_get(string_downcase(vname), globs)).is_none()))) {
        None
    } else if (pairp(rhs).is_none() || symbolp(head(rhs)).is_none()) {
        None
    } else {
        let opname = head(rhs).to_string();
        let args = tail(rhs);
        let argc = xa_list_len(args);
        if ((opname == vname) ||
            (xa_o2_cse_op_ok_p(opname, args, argc, oshad, rtenv, mset, ctxinfo)).is_none()) {
            None
        } else {
            let ai = xa_o2_cse_args_info(args, vname, rtenv, oshad, mset, globs, vec![vname, opname]);
            if ai.is_none() {
                None
            } else {
                let watched = tail(ai);
                if (isstar.is_none() && al_truthy(&(xa_o2_cse_other_binds_p(watched, allb, idx, 0)))) {
                    None
                } else if ((!ctxinfo.is_none()) &&
                    (!((xa_sb_get_val(opname, nth(1, ctxinfo))).is_none())) &&
                    al_truthy(&({
                        let chk = if isstar.is_none() {
                            xa_append_fast(xa_o2_cse_later_rhses(allb, idx, 0, None), scope)
                        } else {
                            scope
                        };
                        xa_o2_cse_scope_has_ffi_p(chk, nth(1, ctxinfo), ctxinfo)
                    }))) {
                    None
                } else if al_truthy(&(xa_o2_cse_occurs_loop(xa_push_exprs_with(None, None, scope), rhs, watched))) {
                    xa_o2_cse_rw_list(scope, None, None, rhs, string_to_symbol(vname), watched)
                } else {
                    None
                }
            }
        }
    }
}

/// Tests whether a binding RHS is a cheap constant (nil, fixnum, quoted sym) or unmutated lexical var safe
/// for copy propagation.
pub fn xa_o2_copy_prop_rhs_p(rhs: Val, vname: Val, mset: Val, globs: Val, tshad: Val, lex: Val) -> Val {
    if rhs.is_none() {
        true
    } else if al_truthy(&(xa_o2_fixnum_lit_p(rhs))) {
        true
    } else if (pairp(rhs) &&
        symbolp(head(rhs)) &&
        (head(rhs).to_string() == "quote") &&
        pairp(tail(rhs)) &&
        tail(tail(rhs)).is_none() &&
        symbolp(nth(1, rhs))) {
        true
    } else if symbolp(rhs) {
        let yn = rhs.to_string();
        if ((yn == "nil") || ((yn == "t") && tshad.is_none())) {
            true
        } else if ((yn == vname) || al_truthy(&(xa_o2_special_head_p(yn)))) {
            None
        } else {
            (
                (xa_sb_has_p(yn, mset)).is_none() &&
                ((xa_sb_get(string_downcase(yn), globs)).is_none() && (!((xa_sb_has_p(yn, lex)).is_none())))
            )
        }
    } else {
        None
    }
}

/// Recognizes core special-form heads that cannot be treated as ordinary variables or call targets in `-O2` rewrites.
pub fn xa_o2_special_head_p(hn: Val) -> Val {
    xa_str_in(
        hn,
        "if",
        "and",
        "or",
        "progn",
        "__xa_while",
        "catch-return",
        "return-val",
        "values",
        "with-arena",
        "let",
        "let*",
        "cond",
        "case",
        "mv-let",
        "lambda",
        "__xa_setq",
        "quote",
        "__xa_vec_lit",
        "__xa_uniq"
    )
}

/// Extracts the variable name of a symbol copy-prop RHS (returning nil for `nil` or non-symbols) for capture checking.
pub fn xa_o2_copy_prop_sym_name(rhs: Val) -> Val {
    if symbolp(rhs) {
        let yn = rhs.to_string();
        if (yn == "nil") {
            None
        } else {
            yn
        }
    } else {
        None
    }
}

/// Names the `-O2` rewriter must never copy-propagate (ctxinfo slot 10): the function's `!T` parameters (from `utbl`)
/// and every `let`/`let*` binder initialized by a `(__xa_uniq base ...)` cast anywhere in its body (by name).
pub fn xa_o2_fn_uniq_names(fn_: Val, params: Val, body: Val, utbl: Val) -> Val {
    let uhit = (if utbl.is_none() { None } else { xa_uq_utbl_get(fn_, utbl) });
    let pu = (if (uhit.is_none() || tail(uhit).is_none()) { None } else { head(tail(uhit)) });
    xa_o2_uniq_binders_loop(vec![body], xa_o2_uniq_param_names(params, pu, None))
}

/// Adds every parameter whose `utbl` uniqueness slot is non-nil to the unique-name set.
pub fn xa_o2_uniq_param_names(params: Val, pu: Val, acc: Val) -> Val {
    if (params.is_none() || pu.is_none()) {
        acc
    } else {
        xa_o2_uniq_param_names(tail(params), tail(pu), (if head(pu).is_none() { acc } else { xa_avl_put(head(params).to_string(), true, acc) }))
    }
}

/// Recognize a compiler-internal `(__xa_uniq ...)` wrapper marking a uniquely owned FBIP value.
pub fn xa_uq_wrap_p(expr: Val) -> Val {
    (
        pairp(expr) &&
        (
            symbolp(head(expr)) &&
            ((head(expr).to_string() == "__xa_uniq") && (pairp(tail(expr)) && pairp(tail(tail(expr)))))
        )
    )
}

/// Adds the binders of a `let`/`let*` binding list whose initializer is a `(__xa_uniq <base> ...)` cast.
pub fn xa_o2_uniq_bnds_add(bnds: Val, acc: Val) -> Val {
    if pairp(bnds).is_none() {
        acc
    } else {
        let b = head(bnds);
        xa_o2_uniq_bnds_add(tail(bnds), if (pairp(b) &&
                pairp(tail(b)) &&
                al_truthy(&(xa_uq_wrap_p(nth(1, b)))) &&
                (!((nth(1, nth(1, b))).is_none()))) {
            xa_avl_put(xa_mac_bnd_var(b).to_string(), true, acc)
        } else {
            acc
        })
    }
}

/// Explicit-stack walk collecting every unique (`__xa_uniq`-initialized) `let`/`let*` binder in a function body.
pub fn xa_o2_uniq_binders_loop(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if pairp(x).is_none() {
            xa_o2_uniq_binders_loop(rem, acc)
        } else if (symbolp(head(x)) &&
            ((head(x).to_string() == "quote") || (head(x).to_string() == "__xa_vec_lit"))) {
            xa_o2_uniq_binders_loop(rem, acc)
        } else if (symbolp(head(x)) &&
            ((head(x).to_string() == "let") || (head(x).to_string() == "let*")) &&
            pairp(tail(x))) {
            xa_o2_uniq_binders_loop(cons(head(tail(x)), cons(tail(tail(x)), rem)), xa_o2_uniq_bnds_add(head(tail(x)), acc))
        } else {
            xa_o2_uniq_binders_loop(cons(head(x), cons(tail(x), rem)), acc)
        }
    }
}

/// Copy-propagating a unique variable would let every later use of its shared alias reach the consumed `!T`
/// value, which codegen still updates in place (`rt_fbip_*`), so such bindings are kept as real copies.
pub fn xa_o2_uniq_sym_p(rhs: Val, ctxinfo: Val) -> Val {
    if symbolp(rhs) {
        {
            let uset = xa_nth_safe(10, ctxinfo);
            ((!uset.is_none()) && (!((xa_sb_has_p(rhs.to_string(), uset)).is_none())))
        }
    } else {
        None
    }
}

/// Explicit-stack check ensuring a copy-propagated symbol `yn` is never shadowed or mutated inside the target scope.
pub fn xa_o2_var_not_bound_loop(stk: Val, yn: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let expr = head(stk);
        let rem = tail(stk);
        if pairp(expr).is_none() {
            xa_o2_var_not_bound_loop(rem, yn)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xa_o2_var_not_bound_loop(xa_rev_prepend(expr, rem), yn)
            } else {
                let hn = hd.to_string();
                if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                    xa_o2_var_not_bound_loop(rem, yn)
                } else if ((hn == "let") || (hn == "let*")) {
                    if al_truthy(&(xa_euv_bnds_has_p(head(args), yn))) {
                        None
                    } else {
                        xa_o2_var_not_bound_loop(xa_rev_prepend(tail(args), xa_push_mc_rhss(head(args), rem)), yn)
                    }
                } else if (hn == "mv-let") {
                    if al_truthy(&(xa_euv_sym_in_list_p(head(args), yn))) {
                        None
                    } else {
                        xa_o2_var_not_bound_loop(cons(nth(1, args), xa_rev_prepend(tail(tail(args)), rem)), yn)
                    }
                } else if (hn == "lambda") {
                    if al_truthy(&(xa_euv_sym_in_list_p(head(args), yn))) {
                        None
                    } else {
                        xa_o2_var_not_bound_loop(xa_rev_prepend(tail(args), rem), yn)
                    }
                } else if (hn == "cond") {
                    xa_o2_var_not_bound_loop(xa_leaf_cond_push(args, rem), yn)
                } else if (hn == "case") {
                    xa_o2_var_not_bound_loop(cons(head(args), xa_ref_scan_push_case(tail(args), rem)), yn)
                } else if (hn == "__xa_setq") {
                    if (pairp(args) && symbolp(head(args)) && (head(args).to_string() == yn)) {
                        None
                    } else {
                        xa_o2_var_not_bound_loop((if pairp(tail(args)) { cons(nth(1, args), rem) } else { rem }), yn)
                    }
                } else {
                    xa_o2_var_not_bound_loop(xa_rev_prepend(args, rem), yn)
                }
            }
        }
    }
}

/// Capture-avoidance guard verifying `yn` is neither rebound nor assigned anywhere in `exprs`.
pub fn xa_o2_var_not_bound_in_p(exprs: Val, yn: Val) -> Val {
    xa_o2_var_not_bound_loop(exprs, yn)
}

/// Explicit-stack list substitution helper for `-O2` copy propagation.
pub fn xa_o2_subst_list(xs: Val, shad: Val, kstk: Val, vname: Val, repl: Val) -> Val {
    if xs.is_none() {
        xa_o2_subst_cont(None, kstk, vname, repl)
    } else {
        xa_o2_subst_eval(head(xs), shad, cons(vec![0, None, tail(xs), shad], kstk), vname, repl)
    }
}

/// Explicit-stack substitution helper rewriting `case` clause bodies during `-O2` copy propagation.
pub fn xa_o2_subst_clauses(cls: Val, shad: Val, kstk: Val, vname: Val, repl: Val) -> Val {
    if cls.is_none() {
        xa_o2_subst_cont(None, kstk, vname, repl)
    } else {
        let cl0 = head(cls);
        xa_o2_subst_list(tail(cl0), shad, cons(vec![4, None, tail(cls), head(cl0), shad], kstk), vname, repl)
    }
}

/// Explicit-stack `let*` substitution helper tracking sequential shadowing during `-O2` copy propagation.
pub fn xa_o2_subst_letstar(bnds: Val, body: Val, shad: Val, kstk: Val, vname: Val, repl: Val) -> Val {
    if bnds.is_none() {
        xa_o2_subst_list(body, shad, cons(vec![1, vec![sym("let*"), None]], kstk), vname, repl)
    } else {
        let b0 = head(bnds);
        xa_o2_subst_eval(nth(1, b0), shad, cons(vec![2, sym("let*"), None, tail(bnds), body, head(b0), shad, true], kstk), vname, repl)
    }
}

/// Explicit-stack capture-avoiding variable substitution engine replacing unshadowed `vname` with `repl`.
pub fn xa_o2_subst_eval(expr: Val, shad: Val, kstk: Val, vname: Val, repl: Val) -> Val {
    if symbolp(expr) {
        if ((expr.to_string() == vname) && (xa_sb_has_p(vname, shad)).is_none()) {
            xa_o2_subst_cont(repl, kstk, vname, repl)
        } else {
            xa_o2_subst_cont(expr, kstk, vname, repl)
        }
    } else if pairp(expr).is_none() {
        xa_o2_subst_cont(expr, kstk, vname, repl)
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if symbolp(hd).is_none() {
            xa_o2_subst_list(expr, shad, kstk, vname, repl)
        } else {
            let hn = hd.to_string();
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xa_o2_subst_cont(expr, kstk, vname, repl)
            } else {
                xa_o2_subst_form(hd, hn, args, shad, kstk, vname, repl)
            }
        }
    }
}

/// Identifies control/internal heads (`if`, `progn`, `and`, `or`, `__xa_*`) that are never substituted as
/// call-position variables.
pub fn xa_o2_noncall_head_p(hn: Val) -> Val {
    al_or(
        xa_str_in(
            hn,
            "if",
            "progn",
            "and",
            "or",
            "__xa_while",
            "values",
            "with-arena",
            "catch-return",
            "return-val"
        ),
        || xa_internal_op_name_p(hn)
    )
}

/// Special-form dispatcher for `-O2` substitution; wraps call-head variable replacements in `(progn repl)`
/// to preserve call syntax.
pub fn xa_o2_subst_form(hd: Val, hn: Val, args: Val, shad: Val, kstk: Val, vname: Val, repl: Val) -> Val {
    if (hn == "let") {
        let bnds = head(args);
        if bnds.is_none() {
            xa_o2_subst_list(tail(args), shad, cons(vec![1, vec![hd, None]], kstk), vname, repl)
        } else {
            let b0 = head(bnds);
            xa_o2_subst_eval(nth(1, b0), shad, cons(vec![2, hd, None, tail(bnds), tail(args), head(b0), shad, None], kstk), vname, repl)
        }
    } else if (hn == "let*") {
        xa_o2_subst_letstar(head(args), tail(args), shad, kstk, vname, repl)
    } else if (hn == "cond") {
        if args.is_none() {
            xa_o2_subst_cont(vec![hd], kstk, vname, repl)
        } else {
            xa_o2_subst_list(head(args), shad, cons(vec![3, None, tail(args), shad], cons(vec![1, vec![hd]], kstk)), vname, repl)
        }
    } else if (hn == "case") {
        xa_o2_subst_eval(head(args), shad, cons(vec![5, hd, tail(args), shad], kstk), vname, repl)
    } else if (hn == "mv-let") {
        let vars = head(args);
        let nshad = xa_sym_set_add_list(vars, shad);
        xa_o2_subst_eval(nth(1, args), shad, cons(vec![8, vars, tail(tail(args)), nshad], kstk), vname, repl)
    } else if (hn == "lambda") {
        let nshad = xa_sym_set_add_list(head(args), shad);
        xa_o2_subst_list(tail(args), nshad, cons(vec![1, vec![hd, head(args)]], kstk), vname, repl)
    } else if (hn == "__xa_setq") {
        xa_o2_subst_list(tail(args), shad, cons(vec![1, vec![hd, head(args)]], kstk), vname, repl)
    } else {
        let operator = if ((hn == vname) &&
                (xa_sb_has_p(hn, shad)).is_none() &&
                xa_o2_special_head_p(hn).is_none() &&
                xa_o2_noncall_head_p(hn).is_none()) {
            vec![sym("progn"), repl]
        } else {
            hd
        };
        xa_o2_subst_list(args, shad, cons(vec![1, vec![operator]], kstk), vname, repl)
    }
}

/// Continuation handler for `xa-o2-subst-eval` rebuilding substituted lists, bindings, and clauses.
pub fn xa_o2_subst_cont(val: Val, kstk: Val, vname: Val, repl: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_o2_subst_cont(reverse(ndone), rem, vname, repl)
            } else {
                xa_o2_subst_eval(head(todo), nth(3, fr), cons(vec![0, ndone, tail(todo), nth(3, fr)], rem), vname, repl)
            }
        } else if (kind == 1) {
            xa_o2_subst_cont(xa_append_fast(nth(1, fr), val), rem, vname, repl)
        } else if (kind == 2) {
            let hd = nth(1, fr);
            let vsym = nth(5, fr);
            let ndone = cons(vec![vsym, val], nth(2, fr));
            let btodo = nth(3, fr);
            let body = nth(4, fr);
            let cshad = nth(6, fr);
            let isstar = nth(7, fr);
            let nshad = (if al_truthy(&(isstar)) { xa_avl_put(vsym.to_string(), true, cshad) } else { cshad });
            if btodo.is_none() {
                let rbnds = reverse(ndone);
                let fshad = if al_truthy(&(isstar)) {
                    nshad
                } else {
                    xa_sym_set_add_list(xa_let_bind_names(rbnds, None), cshad)
                };
                xa_o2_subst_list(body, fshad, cons(vec![1, vec![hd, rbnds]], rem), vname, repl)
            } else {
                let bn = head(btodo);
                xa_o2_subst_eval(nth(1, bn), nshad, cons(vec![2, hd, ndone, tail(btodo), body, head(bn), nshad, isstar], rem), vname, repl)
            }
        } else if (kind == 3) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_o2_subst_cont(reverse(ndone), rem, vname, repl)
            } else {
                xa_o2_subst_list(head(todo), nth(3, fr), cons(vec![3, ndone, tail(todo), nth(3, fr)], rem), vname, repl)
            }
        } else if (kind == 4) {
            let ncl = cons(nth(3, fr), val);
            let ndone = cons(ncl, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_o2_subst_cont(reverse(ndone), rem, vname, repl)
            } else {
                let nxt = head(todo);
                xa_o2_subst_list(tail(nxt), nth(4, fr), cons(vec![4, ndone, tail(todo), head(nxt), nth(4, fr)], rem), vname, repl)
            }
        } else if (kind == 5) {
            xa_o2_subst_clauses(nth(2, fr), nth(3, fr), cons(vec![1, vec![nth(1, fr), val]], rem), vname, repl)
        } else {
            xa_o2_subst_list(nth(2, fr), nth(3, fr), cons(vec![1, vec![sym("mv-let"), nth(1, fr), val]], rem), vname, repl)
        }
    }
}

/// Top-level entry point substituting `vname -> repl` across a list of expressions.
pub fn xa_o2_subst_exprs(exprs: Val, vname: Val, repl: Val) -> Val {
    xa_o2_subst_list(exprs, None, None, vname, repl)
}

/// Tests whether a binding list introduces a binding for `nm`.
pub fn xa_o2_bnd_names_has_p(bnds: Val, nm: Val) -> Val {
    if bnds.is_none() {
        None
    } else if (xa_mac_bnd_var(head(bnds)).to_string() == nm) {
        true
    } else {
        xa_o2_bnd_names_has_p(tail(bnds), nm)
    }
}

/// Attempts `-O2` copy/constant propagation for a single parallel `let` binding, respecting shadowing and mutation.
pub fn xa_o2_try_copy_prop_let(vname: Val, rhs: Val, allb: Val, idx: Val, body: Val, mset: Val, globs: Val, tshad: Val, lex: Val) -> Val {
    if ((!((xa_sb_has_p(vname, mset)).is_none())) ||
        al_truthy(&(xa_o2_let_other_binds_p(allb, idx, 0, vname)))) {
        None
    } else if (xa_o2_copy_prop_rhs_p(rhs, vname, mset, globs, tshad, lex)).is_none() {
        None
    } else {
        let yn = xa_o2_copy_prop_sym_name(rhs);
        if (yn.is_none() ||
            ((xa_o2_let_other_binds_p(allb, idx, 0, yn)).is_none() &&
                al_truthy(&(xa_o2_var_not_bound_in_p(body, yn))))) {
            cons(true, xa_o2_subst_exprs(body, vname, rhs))
        } else {
            None
        }
    }
}

/// Attempts `-O2` copy/constant propagation for a `let*` binding into its remaining bindings and body.
pub fn xa_o2_try_copy_prop_letstar(vname: Val, rhs: Val, scope: Val, mset: Val, globs: Val, tshad: Val, lex: Val) -> Val {
    if (!((xa_sb_has_p(vname, mset)).is_none())) {
        None
    } else if (xa_o2_copy_prop_rhs_p(rhs, vname, mset, globs, tshad, lex)).is_none() {
        None
    } else {
        let yn = xa_o2_copy_prop_sym_name(rhs);
        if (yn.is_none() || al_truthy(&(xa_o2_var_not_bound_in_p(scope, yn)))) {
            cons(true, xa_o2_subst_exprs(scope, vname, rhs))
        } else {
            None
        }
    }
}

/// Verifies every binding RHS in a list satisfies `xa-o2-trapfree-pure-p`.
pub fn xa_o2_all_trapfree_pure_rhss_p(bnds: Val, shad: Val) -> Val {
    if bnds.is_none() {
        true
    } else {
        let b = head(bnds);
        if (pairp(b) && pairp(tail(b)) && al_truthy(&(xa_o2_trapfree_pure_p(nth(1, b), shad)))) {
            xa_o2_all_trapfree_pure_rhss_p(tail(bnds), shad)
        } else {
            None
        }
    }
}

/// Attempts `-O2` slice deforestation/sinking for `(v (slice s i j))`, prepending `__xa_slice_chk` unless
/// all paths check bounds.
pub fn xa_o2_try_sink_slice(vname: Val, rhs: Val, scope: Val, mset: Val, globs: Val, rhs_shad: Val, body_shad: Val) -> Val {
    if (!((xa_o2_shadowed_p("slice", rhs_shad)).is_none())) {
        None
    } else {
        let sl = xa_o2_slice_call_p(rhs);
        if sl.is_none() {
            None
        } else {
            let s = nth(0, sl);
            let i = nth(1, sl);
            let j = nth(2, sl);
            if (al_truthy(&(xa_o2_simple_imm_p(s, vname, mset, globs, rhs_shad))) &&
                al_truthy(&(xa_o2_simple_imm_p(i, vname, mset, globs, rhs_shad))) &&
                al_truthy(&(xa_o2_simple_imm_p(j, vname, mset, globs, rhs_shad)))) {
                let sn = xa_o2_imm_name(s);
                let in_ = xa_o2_imm_name(i);
                let jn = xa_o2_imm_name(j);
                let shads = cons(None, xa_avl_put(vname, true, body_shad));
                let sc = xa_o2_sc_seq(scope, cons(0, 1), shads, None, None, None, None, vname, sn, in_, jn);
                if ((!sc.is_none()) && (head(sc) <= 1)) {
                    let rw = xa_o2_srw_list(scope, shads, None, vname, s, i, j);
                    if (tail(sc) == 2) {
                        rw
                    } else {
                        cons(vec![sym("__xa_slice_chk"), s, i, j], rw)
                    }
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// Lowercase constructor name of a parameterized impl's target `(C a ...)`, or nil when the target is not one.
pub fn xa_tr_bimpl_chead(ty: Val) -> Val {
    if (pairp(ty) &&
        al_truthy(&(xa_asm_proper_list_p(ty))) &&
        symbolp(head(ty)) &&
        (!head(ty).is_none())) {
        string_downcase(head(ty).to_string())
    } else {
        None
    }
}

/// Metadata record of one `(impl ...)` form for the unit's XIF1 interface: a concrete impl keys its record by the
/// target type, a parameterized one by the target constructor plus its own constraint slot, which is what lets the
/// linker reject two units implementing one trait for one whole constructor.
pub fn xa_tr_impl_any_meta(f: Val, hdr: Val) -> Val {
    if al_truthy(&(xa_tr_pimpl_form_p(f))) {
        let th = nth(2, f);
        xa_tr_impl_meta(
            f,
            string_downcase(head(th).to_string()),
            xa_tr_bimpl_chead((if pairp(tail(th)) { nth(1, th) } else { None })),
            nth(1, f)
        )
    } else if (pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none()) && pairp(tail(hdr))) {
        xa_tr_impl_meta(f, string_downcase(head(hdr).to_string()), xa_tr_tyname(nth(1, hdr)), None)
    } else {
        None
    }
}

/// Pass A fact a 1-argument numeric predicate yields about its argument along one branch: the proved scalar when it
/// holds (`numberp` proves `int` for a `num` local only), else `"!f64"` / `"!int"` for a failed `f64p` / `integerp`
/// or `numberp`, which split a `num` local exactly as they split `(or int f64)`; nil for every other builtin.
pub fn xa_typ_scalar_pred_fact(name: Val, truth: Val) -> Val {
    if al_truthy(&(truth)) {
        if (name == "numberp") {
            "#int"
        } else {
            xa_typ_scalar_pred_target(name)
        }
    } else if (name == "f64p") {
        "!f64"
    } else if ((name == "integerp") || (name == "numberp")) {
        "!int"
    } else {
        None
    }
}

/// Refined Pass A descriptor of a local under one predicate fact. The `num` facts of `xa-typ-scalar-pred-fact` only
/// ever narrow a `num` / `(? num)` local and leave any other type unchanged (never dead); the rest are proved scalars.
pub fn xa_typ_pred_refine_fact(tp: Val, tgt: Val) -> Val {
    if (tgt == "!f64") {
        if (tp == "num") {
            "int"
        } else if (tp == "opt:num") {
            "opt:int"
        } else {
            tp
        }
    } else if (tgt == "!int") {
        if (tp == "num") {
            "f64"
        } else if (tp == "opt:num") {
            "opt:f64"
        } else {
            tp
        }
    } else if (tgt == "#int") {
        if ((tp == "num") || (tp == "opt:num")) {
            "int"
        } else {
            tp
        }
    } else {
        xa_typ_pred_refine_one(tp, tgt)
    }
}

/// Generic-pass predicate narrowing that partitions a `num` (or `(? num)`) local like the union `(or int f64)` it
/// denotes: a failed `f64p` leaves `int`, a failed `numberp` / `integerp` leaves `f64`, and a held `numberp` proves the
/// exact `int`, as `integerp` already does. Every other type, closed unions included (`xa-gtyp-or-refine-mem` refines
/// their `num` members the same way), goes to `xa-gtyp-narrow-pred-type` in its `xa-gtyp-narrow-canon` form.
pub fn xa_gtyp_narrow_pred_num(bn: Val, cur0: Val, truth: Val, st0: Val) -> Val {
    let cur = xa_gtyp_narrow_canon(cur0, None);
    let isopt = (pairp(cur) && (head(cur) == "?"));
    let inner = (if al_truthy(&(isopt)) { nth(1, cur) } else { cur });
    if ((!(inner == "num")) || xa_gtyp_narrow_pred_bn_p(bn).is_none()) {
        xa_gtyp_narrow_pred_type(bn, cur, truth, st0)
    } else if truth.is_none() {
        xa_gtyp_narrow_or_pred(bn, vec!["int", "f64"], isopt, None, st0)
    } else if (bn == "numberp") {
        cons(true, "int")
    } else {
        xa_gtyp_narrow_pred_type(bn, cur, truth, st0)
    }
}

/// Canonical form of a local's type before predicate narrowing: a gradual `0` / `any` is the unknown `nil`, and nested
/// nullable wrappers collapse through `xa-gtyp-mk-opt`, so every spelling of a type narrows like its canonical form.
pub fn xa_gtyp_narrow_canon(cur: Val, opt: Val) -> Val {
    if (pairp(cur) && (head(cur) == "?") && pairp(tail(cur))) {
        xa_gtyp_narrow_canon(nth(1, cur), true)
    } else if ((cur == 0) || (cur == "any")) {
        None
    } else if al_truthy(&(opt)) {
        xa_gtyp_mk_opt(cur)
    } else {
        cur
    }
}

/// Classifies a held `f64p` on a local of generic type `tp0` for `xa-gtyp-f64-refine`: `'f64` refines it to `f64`,
/// `'keep` leaves it to `xa-gtyp-narrow-pred-num` (type parameters, unresolved variables, unions, newtypes, which it
/// reads through their erased base), and `'dead` prunes the branch, only for a type with no f64 value. `nil` is never
/// an f64, so a nullable `(? T)` is dead exactly when `T` is.
pub fn xa_gtyp_f64p_kind(tp0: Val, subst: Val) -> Val {
    let tp = xa_gtyp_deref(tp0, subst);
    let isopt = (pairp(tp) && (head(tp) == "?"));
    let in_ = (if al_truthy(&(isopt)) { xa_gtyp_deref(nth(1, tp), subst) } else { tp });
    if (al_truthy(&(isopt)) && pairp(in_) && (head(in_) == "?")) {
        xa_gtyp_f64p_kind(in_, subst)
    } else if al_truthy(&(xa_mty_nt_member_p(in_, xa_sb_get_val(" ?st0", subst)))) {
        sym("keep")
    } else if (in_.is_none() ||
        (in_ == 0) ||
        al_truthy(&(xa_str_in(in_, "f64", "float", "any", "__err__", "__unk__", "num")))) {
        sym("f64")
    } else if (pairp(in_) && (head(in_) == "uv")) {
        if al_truthy(&(isopt)) {
            sym("f64")
        } else {
            sym("keep")
        }
    } else if pairp(in_) {
        if al_truthy(&(xa_str_in(head(in_), "g", "fn", "h", "values"))) {
            sym("dead")
        } else {
            sym("keep")
        }
    } else {
        sym("dead")
    }
}

